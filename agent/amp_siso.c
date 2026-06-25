#include "common_header.h"
#include "agent_define.h"
#include "agent_common_header.h"
#include "agent.h"


/*////////////////////////////////////////////////////////////////////////////*/
/*////////////////////////////////////////////////////////////////////////////*/
/*////////////////////////////////////////////////////////////////////////////*/
/* -------------------------------------------------------------------------- */
/* Definition                                                                 */
#define LOCAL_AGENT_NAME  "AMP_SISO"
#define LOCAL_AGENT_INDEX AGENT_AMP_SISO
#define D_ITEM            D_AMP_SISO

/* -------------------------------------------------------------------------- */
/* Local Function Define                                                      */
static int Local_Start( ST_QUEUE **, ST_Function_Table ** );
static int Local_Stop( void );
static int Local_Stop_Signal( void );

static int local_notify( ST_Notify_Info * );

static void Local_Init( void );
static void Local_Routine( void );
static void * Thread_Routine( void * );


/* -------------------------------------------------------------------------- */
/* External Function Define                                                   */
int AMP_SISO_Start( ST_QUEUE ** ppQueue, ST_Function_Table ** fun_tbl )
{
	return Local_Start( ppQueue, fun_tbl );
}

int AMP_SISO_Stop( void )
{
	return Local_Stop( );
}

int AMP_SISO_Stop_Signal( void )
{
	return Local_Stop_Signal( );
}


/* -------------------------------------------------------------------------- */
/* Debug                                                                      */
#define D_COM_CK   ( D_ITEM | D2_DEBUG | D1_L0     )
#define D_STS_UP   ( D_ITEM | D2_DEBUG | D1_L1     )
#define D_ANL_ID   ( D_ITEM | D2_DEBUG | D1_L2     )
#define D_TH_CK    ( D_ITEM | D2_DEBUG | D1_L3     )
#define D_SET_CTRL ( D_ITEM | D2_DEBUG | D1_L4     )
#define D_PRO_CK   ( D_ITEM | D2_DEBUG | D1_L5     )
#define D_DN_CK    ( D_ITEM | D2_DEBUG | D1_L6     )
#define D_POLL     ( D_ITEM | D2_DEBUG | D1_L7     )
#define D_TH_ALIVE ( D_ITEM | D2_DEBUG | D1_L13    )
#define D_TH       ( D_ITEM | D2_DEBUG | D1_THREAD )
#define D_INFO     ( D_ITEM | D2_INFO )
#define D_ERR      ( D_ITEM | D2_ERR  )
/*////////////////////////////////////////////////////////////////////////////*/
/*////////////////////////////////////////////////////////////////////////////*/
/*////////////////////////////////////////////////////////////////////////////*/


/*////////////////////////////////////////////////////////////////////////////*/
/* Local variables                                                            */
static ST_Function_Table   s_func_table ;
static ST_NOTIFY_FUNC    * s_arrnotify  = NULL;

/* Thread */
static int s_is_kill_Thread  = THREAD_KILL_OFF ;
static int s_is_alive_thread = THREAD_ALIVE_OFF;

static pthread_t thread_id;

/* Queue */
static ST_QUEUE * s_pQueue = NULL;

/* -------------------------------------------------------------------------- */
/* Callback Function                                                          */
/* -------------------------------------------------------------------------- */
/* Notify Callback */
static int callback_notify( void * notify )
{
	int nReturn = ERR_SUCCESS;

	nReturn = local_notify( notify );
	
	return nReturn;
}

/* -------------------------------------------------------------------------- */
/* Internal Functions                                                         */
/* -------------------------------------------------------------------------- */
static int Release( void )
{
	int nReturn = ERR_FAIL;
	
	TK_FREE( s_arrnotify );

	nReturn = ERR_SUCCESS;

	return nReturn;
}

static int Init( ST_QUEUE ** ppQueue )
{
	int nReturn = ERR_FAIL;	
	
	/* 1. Notify receive function : Optional */
	{
		s_arrnotify = TK_ALLOC( ST_NOTIFY_FUNC, 1 );

		if ( NULL == s_arrnotify ) goto __error_1;

		s_arrnotify[0].notify_type = NOTIFY_COMMAND;
		s_arrnotify[0].func_notify = callback_notify;
	}

	/* 2. Callback Function Table : Mandatory */
	{
		s_func_table.p_notify = &s_arrnotify;
		s_func_table.notify_count = 1;
	}

	/* 3. Queue : Mandatory */
	{
		s_pQueue = *ppQueue;
	}
	
	nReturn = ERR_SUCCESS;

__finally:
	return nReturn;

__error_1:
    fw_dbgf( D_ERR, "%s: " "TK_ALLOC failed \r\n", LOCAL_AGENT_NAME );		//semgrep		fw_dbgf( D_ERR, LOCAL_AGENT_NAME ": " "TK_ALLOC failed \n" );
    Release();
    goto __finally;
}

static int Set_Function_Table( ST_Function_Table ** fun_tbl )
{
	int nReturn = ERR_FAIL;

	if ( NULL == fun_tbl ) return nReturn;
	
	if ( NULL == s_func_table.p_notify ) return nReturn;

	fun_tbl[LOCAL_AGENT_INDEX] = &s_func_table;

	return ERR_SUCCESS;
}

/* -------------------------------------------------------------------------- */
/* External Functions                                                         */
/* -------------------------------------------------------------------------- */
int Local_Start( ST_QUEUE ** ppQueue, ST_Function_Table ** fun_tbl )
{
    int nReturn = ERR_FAIL;

    pthread_attr_t attr;
    
    /* Init */
    if ( ERR_FAIL == Init( ppQueue ) )
        goto __error_1;

    /* Register a functin table at framework */
    if ( ERR_FAIL == Set_Function_Table( fun_tbl ) )
        goto __error_2; 

    /* Create a thread */
    if( 0 != pthread_attr_init( &attr ) )
    {
        fw_dbgf( D_ERR, "%s: Failed to call pthread_attr_init \r\n", LOCAL_AGENT_NAME );	//semgrep	fw_dbgf( D_ERR, LOCAL_AGENT_NAME ": " "Failed to call pthread_attr_init \n" );

        goto __error_3; 
    }

    if( 0 != pthread_attr_setdetachstate( &attr, PTHREAD_CREATE_DETACHED ) ) 
    {
        fw_dbgf( D_ERR, "%s: Failed to call pthread_attr_setdetachstate \r\n", LOCAL_AGENT_NAME );	//semgrep	fw_dbgf( D_ERR, LOCAL_AGENT_NAME ": " "Failed to call pthread_attr_setdetachstate \n" );
        
        goto __error_4; 
    }

    if( 0 != pthread_create( &thread_id     , 
                             &attr          ,
                             &Thread_Routine,
                             NULL           ) )
    {
        fw_dbgf( D_ERR, "%s: Failed to call pthread_create for Thread_Routine thread. \r\n", LOCAL_AGENT_NAME );	//semgrep	fw_dbgf( D_ERR, LOCAL_AGENT_NAME ": " "Failed to call pthread_create for " "Thread_Routine thread. \n" );
        
        goto __error_4; 
    }

    pthread_attr_destroy( &attr );

    nReturn = ERR_SUCCESS;

__finally:
    return nReturn;

__error_4:
    pthread_attr_destroy( &attr );
    goto __clear;
__error_3:
__error_2:
    fw_dbgf( D_ERR, "%s: Failed to allocate a function tables. \r\n", LOCAL_AGENT_NAME );  	//semgrep	fw_dbgf( D_ERR, LOCAL_AGENT_NAME ": " "Failed to allocate a function tables. \n" );  
    goto __clear;
__error_1:
    fw_dbgf( D_ERR, "%s: Init Error. \r\n", LOCAL_AGENT_NAME ); 	//semgrep	fw_dbgf( D_ERR, LOCAL_AGENT_NAME ": " "Init Error. \n" );
__clear:
    Release();
    goto __finally;
}

int Local_Stop( void )
{
    int nReturn = ERR_FAIL;

	int nLoop = 100;

	/* Request to be killed */
    s_is_kill_Thread = THREAD_KILL_ON;

	nLoop = 100;

	do 
	{
		if ( THREAD_ALIVE_OFF == s_is_alive_thread )
			break;

		sys_sleep( 50 );
		
	} while ( --nLoop );
    
    if ( ERR_FAIL == ( nReturn = Release() ) )
        goto __error_1;
  
    nReturn = ERR_SUCCESS;

__finally:
    return nReturn;

__error_1:
    fw_dbgf( D_ERR, "%s: Failed to call the Release()\r\n", LOCAL_AGENT_NAME );		//semgrep	fw_dbgf( D_ERR, LOCAL_AGENT_NAME ": " "Failed to call the Release()\n" );
    goto __finally;
}

int Local_Stop_Signal( void )
{
	/* Request to be killed */
    s_is_kill_Thread = THREAD_KILL_ON;

    return ERR_SUCCESS;
}

/* -------------------------------------------------------------------------- */
/* Main Thread                                                                */
/* -------------------------------------------------------------------------- */
static void * Thread_Routine( void * arg )
{
	s_is_alive_thread = THREAD_ALIVE_ON;

    fw_dbgf( D_TH, "Thread Start << %s >> \r\n", LOCAL_AGENT_NAME );		//semgrep	    fw_dbgf( D_TH, "Thread Start << " LOCAL_AGENT_NAME " >> \n" );

	sys_sleep( 100 );

	Local_Init();	

    while ( THREAD_KILL_OFF == s_is_kill_Thread )
    {
    	/* Call Local Processing Function */
    	Local_Routine();
    	
		/* Sleep */
		sys_sleep( 10 ); /* 10 - 100 ms */
	}

	s_is_alive_thread = THREAD_ALIVE_OFF;

    fw_dbgf( D_TH, "Thread Closed << %s >> \r\n", LOCAL_AGENT_NAME ); 	//semgrep	fw_dbgf( D_TH, "Thread Closed << " LOCAL_AGENT_NAME " >> \n" );
    
    return NULL;
}

/*////////////////////////////////////////////////////////////////////////////*/
/*////////////////////////////////////////////////////////////////////////////*/
/* -------------------------------------------------------------------------- */
/* Implement                                                                  */
/* -------------------------------------------------------------------------- */
/*////////////////////////////////////////////////////////////////////////////*/
/*////////////////////////////////////////////////////////////////////////////*/

/* -------------------------------------------------------------------------- */
/* External Variables Definition                                              */
extern ST_Debug *g_Debug;

/* -------------------------------------------------------------------------- */
/* Local Definition                                                           */



/* -------------------------------------------------------------------------- */
/* Local Variables Definition                                                 */



/* -------------------------------------------------------------------------- */
/* Local Functions Definition                                                 */



/* -------------------------------------------------------------------------- */
/* Notify : Command                                                           */
static int local_notify( ST_Notify_Info * notify )
{
	int nReturn = ERR_SUCCESS;




	return nReturn;
}

/* -------------------------------------------------------------------------- */
/* Local Routine                                                              */
/* This is called before Local_Routine */
static void Local_Init( void )
{
	INT8U i = 0;

	for ( i = PAU_WLTE21_S_INX; i <= PAU_LTE26_S_INX; i++ )
	{
		g_AmpPtr[i].InitTimer   	= get_tickcount();
		g_AmpPtr[i].InitTimerLmt    = PAU_INIT_SET_TIME;
		g_AmpPtr[i].InitSetFlag 	= FALSE;
		g_AmpPtr[i].InitSetCnt 		= 0;		
		//fw_dbgf( D_POLL, VT_RED "i[%d], InitTimer[%d], InitTimerLmt[%d]\n" VT_END, i,g_AmpPtr[i].InitTimer,  g_AmpPtr[i].InitTimerLmt);

		g_SysSts->AmpSts.RxTimeOutVal[i] = RECV_TIME_OVER;

		g_SysSts->AmpSts.CurTplAttn[i] = 0xFF;

		g_SysSts->AmpSts.TplAttCtrlSetFlag[i] = FALSE;		//2020-04-16 20pncr
		
	}
}

static void Local_Routine( void )
{
#if 1
	INT8U AmpInx = PAU_WLTE21_S_INX;
	INT8U DownLoadFlag = FALSE;

	for ( AmpInx = PAU_WLTE21_S_INX; AmpInx <= PAU_LTE26_S_INX; AmpInx++)
	{
		switch(AmpInx)
		{
			case PAU_WLTE21_S_INX:
				DownLoadFlag = g_SysSts->DLSts.DownloadFlag.Pau_WLte21_Siso;
			break;
			case PAU_2G_LTE08_S_INX:
				DownLoadFlag = g_SysSts->DLSts.DownloadFlag.Pau_2G_Lte08_Siso;
			break;
			case PAU_LTE18_S_INX:
				DownLoadFlag = g_SysSts->DLSts.DownloadFlag.Pau_Lte18_Siso;
			break;
			case PAU_LTE26_S_INX:
				DownLoadFlag = g_SysSts->DLSts.DownloadFlag.Pau_Lte26_Siso;
			break;
		}	
	
		if(DownLoadFlag)
		{
			AMP_Recv_Check( AmpInx );	
		}
		else	// No Download
		{
			AMP_Recv_Check( AmpInx );	
			AMP_Send_Check( AmpInx );	
		}
		
		//æ–√‡ DownLoad 
		Self_DL_AMPImageSendDownLoadFunc(AmpInx);
	}
#endif /* NEVER */

#if 0

	fw_dbgf ( D_TH_CK, "GPIO_KEY_MENU  [%d]\n", Get_GPIO(GPIO_KEY_MENU) );
	fw_dbgf ( D_TH_CK, "GPIO_KEY_UP    [%d]\n", Get_GPIO(GPIO_KEY_UP) );
	fw_dbgf ( D_TH_CK, "GPIO_KEY_DOWN  [%d]\n", Get_GPIO(GPIO_KEY_DOWN) );
	fw_dbgf ( D_TH_CK, "GPIO_KEY_ESC   [%d]\n", Get_GPIO(GPIO_KEY_ESC) );
	fw_dbgf ( D_TH_CK, "GPIO_KEY_ENTER [%d]\n", Get_GPIO(GPIO_KEY_ENTER) );
	fw_dbgf ( D_TH_CK, "SIM_KEY        [%d]\n", Get_GPIO(SIM_KEY) );

	Expander_Write( EPD_IO_0, EPD_MASK_LOW );
	sys_sleep(500);
	Expander_Write( EPD_IO_0, EPD_MASK_HIGH);
	sys_sleep(500);
#endif /* NEVER */


#if 0 //test
	fw_dbgf ( D_TH_CK, "VFD_INSERT     [%d]\n", Get_GPIO(VFD_INSERT) );
	fw_dbgf ( D_TH_CK, "GPIO_KEY_MENU  [%d]\n", Get_GPIO(GPIO_KEY_MENU) );
	fw_dbgf ( D_TH_CK, "GPIO_KEY_UP    [%d]\n", Get_GPIO(GPIO_KEY_UP) );
	fw_dbgf ( D_TH_CK, "GPIO_KEY_DOWN  [%d]\n", Get_GPIO(GPIO_KEY_DOWN) );
	fw_dbgf ( D_TH_CK, "GPIO_KEY_ESC   [%d]\n", Get_GPIO(GPIO_KEY_ESC) );
	fw_dbgf ( D_TH_CK, "GPIO_KEY_ENTER [%d]\n", Get_GPIO(GPIO_KEY_ENTER) );
	fw_dbgf ( D_TH_CK, "SIM_KEY        [%d]\n", Get_GPIO(SIM_KEY) );
	Set_GPIO(VFD_PWR_EN, IO_HIGH);
	sys_sleep(1000);


	Set_GPIO(CPU_ON, IO_HIGH );
	

	fw_dbgf ( D_TH_CK, "VFD_DATA0  HIGH \n", Set_GPIO(VFD_DATA0, IO_HIGH) );
	Test_Gpio_All_low();
	fw_dbgf ( D_TH_CK, "VFD_DATA1  HIGH \n", Set_GPIO(VFD_DATA1, IO_HIGH) );
	Test_Gpio_All_low();
	fw_dbgf ( D_TH_CK, "VFD_DATA2  HIGH \n", Set_GPIO(VFD_DATA2, IO_HIGH) );
	Test_Gpio_All_low();
	fw_dbgf ( D_TH_CK, "VFD_DATA3  HIGH \n", Set_GPIO(VFD_DATA3, IO_HIGH) );
	Test_Gpio_All_low();
	fw_dbgf ( D_TH_CK, "VFD_DATA4  HIGH \n", Set_GPIO(VFD_DATA4, IO_HIGH) );
	Test_Gpio_All_low();
	fw_dbgf ( D_TH_CK, "VFD_DATA5  HIGH \n", Set_GPIO(VFD_DATA5, IO_HIGH) );
	Test_Gpio_All_low();
	fw_dbgf ( D_TH_CK, "VFD_DATA6  HIGH \n", Set_GPIO(VFD_DATA6, IO_HIGH) );
	Test_Gpio_All_low();
	fw_dbgf ( D_TH_CK, "VFD_DATA7  HIGH \n", Set_GPIO(VFD_DATA7, IO_HIGH) );
	Test_Gpio_All_low();
//	fw_dbgf ( D_TH_CK, "VFD_PWR_EN HIGH \n", Set_GPIO(VFD_PWR_EN, IO_HIGH) );
//	Test_Gpio_All_low();
	fw_dbgf ( D_TH_CK, "SIM_LED    HIGH \n", Set_GPIO(SIM_LED, IO_HIGH) );
	Test_Gpio_All_low();
	fw_dbgf ( D_TH_CK, "RUN_LED    HIGH \n", Set_GPIO(RUN_LED, IO_HIGH) );
	Test_Gpio_All_low();
	fw_dbgf ( D_TH_CK, "VFD_EN     HIGH \n", Set_GPIO(VFD_EN, IO_HIGH) );
	Test_Gpio_All_low();
	fw_dbgf ( D_TH_CK, "VFD_RS     HIGH \n", Set_GPIO(VFD_RS, IO_HIGH) );
	Test_Gpio_All_low();

	fw_dbgf ( D_TH_CK, "                \n");

#endif /* NEVER */


}
#ifdef NEVER

void Test_Gpio_All_low(void)
{
	sys_sleep(500);
	Set_GPIO(VFD_DATA0, IO_LOW);
	Set_GPIO(VFD_DATA1, IO_LOW);
	Set_GPIO(VFD_DATA2, IO_LOW);
	Set_GPIO(VFD_DATA3, IO_LOW);
	Set_GPIO(VFD_DATA4, IO_LOW);
	Set_GPIO(VFD_DATA5, IO_LOW);
	Set_GPIO(VFD_DATA6, IO_LOW);
	Set_GPIO(VFD_DATA7, IO_LOW);

//	Set_GPIO(VFD_PWR_EN, IO_LOW);
	Set_GPIO(SIM_LED, IO_LOW);
	Set_GPIO(RUN_LED, IO_LOW);
	Set_GPIO(VFD_EN, IO_LOW);
	Set_GPIO(VFD_RS, IO_LOW);
	
	sys_sleep(500);
}
#endif /* NEVER */
