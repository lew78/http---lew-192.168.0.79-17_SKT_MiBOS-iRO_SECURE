#include "common_header.h"
#include "agent_define.h"
#include "agent_common_header.h"
#include "agent.h"
#include "libvfd.h"
#include "vfd.h"
/*////////////////////////////////////////////////////////////////////////////*/
/*////////////////////////////////////////////////////////////////////////////*/
/*////////////////////////////////////////////////////////////////////////////*/
/* -------------------------------------------------------------------------- */
/* Definition                                                                 */
#define LOCAL_AGENT_NAME  "VFD"
#define LOCAL_AGENT_INDEX AGENT_VFD
#define D_ITEM            D_VFD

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
int VFD_Start( ST_QUEUE ** ppQueue, ST_Function_Table ** fun_tbl )
{
	return Local_Start( ppQueue, fun_tbl );
}

int VFD_Stop( void )
{
	return Local_Stop( );
}

int VFD_Stop_Signal( void )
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

#define VFD_TIME_10MIN		3000L		// 10 Min		200mS * 3000  == 10Min
#define VFD_TIME_30MIN		9000L		// 30 Min		200mS * 9000  == 30Min		
#define VFD_TIME_1HOUR		18000L		// 1 Hour		200mS * 18000 == 1 Hour	

struct cLcdStr cLcdB =
{
	LcdInit,
	LcdWriting,
	Lcdprintf,
	Lcdsprintf,
	LcdClear,
	ReplaceStr,
	ReplaceOneStr
};
struct cLcdStr *cLcd = &cLcdB;


/* -------------------------------------------------------------------------- */
/* Local Variables Definition                                                 */
//extern struct cLcdStr *cLcd;
INT8U  EscKeyCnt = 0;
INT8U  currDoorOpen = 0xFF;
INT32U NoKeyInputCnt = FALSE;
INT32U RefreshMinCnt = FALSE;
INT32U RefreshHourCnt = FALSE;

/* -------------------------------------------------------------------------- */
/* Local Functions Definition                                                 */
////////////////////////////////////////////////////////


/* -------------------------------------------------------------------------- */
/* Notify : Command                                                           */
static int local_notify( ST_Notify_Info * notify )
{
	int nReturn = ERR_SUCCESS;


	TimerRegist(TimerNandRead, (Time1Min*10));		//2020-04-29 20pncr

	return nReturn;
}

/* -------------------------------------------------------------------------- */
/* Local Routine                                                              */
/* This is called before Local_Routine */
static void Local_Init( void )
{
	LcdInit(0, VFD_RS, VFD_EN, 16, 2, 0, (char *)HUBDefaultMsg);
}

static void Local_Routine( void )
{
#if 1
	ST_SubIDStr ID;
	INT8U 	BrInx = 0;
	INT8U	DigitString[8] = "16.00.00";
//	INT8U	ShiftCnt = 0;
	INT8U	DoorVal = 0;
//	INT32U  NoKeyInputCnt = 0;
	INT8U   tTestFlag = 0;

	while( THREAD_KILL_OFF == s_is_kill_Thread )
	{
		if(g_SysSts->VfdSts.FirstPrintf == 0)
		{
			g_SysSts->VfdSts.FirstPrintf = 1;
			Lcdprintf((char*)HUBDefaultMsg, BlinkON );

			memcpy((INT8U *)&ID,     (INT8U *)&g_SysSts->SysSubID, 3);
			SysSubid_Vaild_Check(&ID);

			//BR, RO Cascade ID

			if ((AmhsConnectionRo(&g_SysSts->SysSubID) == TRUE) )		//AMHS
			{
				if (ID.QSHS_QHUB == 0)		//QAMHS-RO, //QHUB-RO X
				{
					BrInx = ID.QSHS_QHUB_ID;
				}
				else if (((ID.QSHS_QHUB >= 0x01) && (ID.QSHS_QHUB <= 0x08)) && 
						 ( ((ID.QSHS_QHUB_ID >= 1) && (ID.QSHS_QHUB_ID <= 3)) ||
						   ((ID.QSHS_QHUB_ID >= 9) && (ID.QSHS_QHUB_ID <= 11)) ) ) 			//QASHS-RO
				{
				
						 if ((ID.QSHS_QHUB_ID >= 1) && (ID.QSHS_QHUB_ID <= 3)) BrInx = ID.QSHS_QHUB_ID - 1;
					else 													   BrInx = ID.QSHS_QHUB_ID - 9;
				}
			}
			else
			{
				if ((ID.QSHS_QHUB == 0) || ((ID.QSHS_QHUB >= 0x09) && (ID.QSHS_QHUB <= 0x0C)))// && //)		//QMHS-RO, //QHUB-RO
				{
					if ((ID.QSHS_QHUB >= 0x09) && (ID.QSHS_QHUB <= 0x0C)) ID.QMHS %= (QSHS_QHUB_MAX+1);		//HUB ID 
					BrInx = ID.QMHS;
					////////////////////////////////////////////////////////////////////////
				}
				else if (((ID.QSHS_QHUB >= 0x01) && (ID.QSHS_QHUB <= 0x08)) && 
						 ((ID.QSHS_QHUB_ID >= 0x01) && (ID.QSHS_QHUB_ID <= QSHS_QHUB_MAX))) 			//QSHS-RO
				{
					BrInx = ID.QSHS_QHUB;
				}
			}

			
			DigitString[0] = 0x30 | (BrInx % (QMHS_BR_MAX+1));
			DigitString[1] = '-';
			DigitString[2] = 0x30 | (g_SysSts->SysSubID.QRO % QRO_MAX);
			ReplaceOneStr( (char *)DigitString, 0 * LCDlineSIZE + 13, 3,FwdWrite);
			ReplaceOneStr( (char *)DigitString, 0 * LCDlineSIZE + 13, 3,BwdWrite);	
			
			//RCU Version
			DigitString[0] = 0x30 | (g_IRoSts->SwVer_Rcu[0] / 10);
			DigitString[1] = 0x30 | (g_IRoSts->SwVer_Rcu[0] % 10);
			DigitString[2] = '.';
			DigitString[3] = 0x30 | (g_IRoSts->SwVer_Rcu[1] / 10);
			DigitString[4] = 0x30 | (g_IRoSts->SwVer_Rcu[1] % 10);
			DigitString[5] = '.';
			DigitString[6] = 0x30 | (g_IRoSts->SwVer_Rcu[2] / 10);
			DigitString[7] = 0x30 | (g_IRoSts->SwVer_Rcu[2] % 10);
				

			ReplaceOneStr( (char *)DigitString, 1 * LCDlineSIZE + 5, 8, FwdWrite);
			ReplaceOneStr( (char *)DigitString, 1 * LCDlineSIZE + 5, 8, BwdWrite);
		}
#if 1
		else if (!tTestFlag)
		{
			DoorVal = DoorVfdCheck();

			//USART1Printf("1 VFDPwrOnOff[%d]\n",VFDPwrOnOff);
			
			if (currDoorOpen != DoorVal)
			{
				
				if (DoorVal)		//Open, VFD ON
				{
					//NoKeyInputCnt = 0;	
					g_SysSts->VfdSts.VFDPwrOnOff = ENABLE;
					sys_sleep(2000);
					
					g_SysSts->VfdSts.FirstPrintf = 0;		//		Version 표시

					//if(RcuDownloadFlag)DownloadDisplay();
				}
				else
				{
					if(RefreshHourCnt < 24)
					{
						g_SysSts->VfdSts.FirstPrintf = 1;
						//cLcd->Clear();				// VFD OFF
						g_SysSts->VfdSts.VFDPwrOnOff = DISABLE;		// VFD OFF

						sys_sleep(1000);
					}
				}

				currDoorOpen = DoorVal;
			}
		}
#endif


		if((g_SysSts->VfdSts.RcuDownloadFlag) && (DoorVal == TRUE))	//Door Open
		{
			if (g_SysSts->VfdSts.VFDPwrOnOff == DISABLE)
			{	
				g_SysSts->VfdSts.VFDPwrOnOff = ENABLE;
				sys_sleep(2000);
			}
			DownloadDisplay();
		}
		
		if(IsKey5Pushed(1))
		{
			INT8U tkval = ReadKey5Buffer();
			//fw_dbgf( D_INFO, LOCAL_AGENT_NAME " << tkval       : %d \n" , tkval);						

			if (g_SysSts->VfdSts.VFDPwrOnOff == DISABLE)
			{
				g_SysSts->VfdSts.VFDPwrOnOff = ENABLE;
				sys_sleep(2000);
			}

			if(tkval == keyMENU)
			{
				KeyPushBuffSet();
				SelectMenuDisplay();
				//NoKeyInputCnt = 0;
				EscKeyCnt = 0;

				//if(VfdDisplayFlag)
				{
					g_SysSts->VfdSts.FirstPrintf = 0;		
				}				
			}
			else if(tkval == keyENTR) {EscKeyCnt = 0;g_SysSts->VfdSts.FirstPrintf = 0;Key5BufferClear();}//{rval = TRUE;EscKeyCnt = 0;}NoKeyInputCnt = 0;
			else if(tkval == keyDOWN) {EscKeyCnt = 0;g_SysSts->VfdSts.FirstPrintf = 0;Key5BufferClear();}//{rval = TRUE;EscKeyCnt = 0;}NoKeyInputCnt = 0;
			else if(tkval == keyUP)   {EscKeyCnt = 0;g_SysSts->VfdSts.FirstPrintf = 0;Key5BufferClear();}//{rval = TRUE;EscKeyCnt = 0;}NoKeyInputCnt = 0;
			else if(tkval == keyESC)  
			{		
				//NoKeyInputCnt = 0;
				g_SysSts->VfdSts.FirstPrintf = 0;
				Key5BufferClear();
				
				EscKeyCnt++;
				if(EscKeyCnt >= 5)VerMenuDisplay();
			}
		}
		else EscKeyCnt = 0;


//2020-04-28 20pncr
		if (DebugCheckFunc(DEBUG_3TH_NAND_READ, DEBUG_2ND_TX_ENABLE)) 
		{
			TimerRegist(TimerNandRead, Time1Sec);
			g_SysSts->Debug[2] = 0xFF;		//Clear	
		}
		
		if (TimeOverCheck(TimerNandRead))
		{
			TimerRegist(TimerNandRead, (Time1Hour*24));
			//TimerRegist(TimerNandRead, Time1Min);
			
			fw_dbgf( D_ERR, VT_YELLOW "NAND Scan Start\n" VT_END);

			fw_dbgf( D_ERR, VT_YELLOW "BootStrp, U-Boot Scan Start\n" VT_END);
			mtd_read( MTD_UBOOT ); /* bootstrap, uboot */
			fw_dbgf( D_ERR, VT_YELLOW "BootStrp, U-Boot Scan End\n" VT_END);

			fw_dbgf( D_ERR, VT_YELLOW "Kernel Master Scan Start\n" VT_END);
			mtd_read( MTD_KERNEL_M ); /* Kernel Master */
			fw_dbgf( D_ERR, VT_YELLOW "Kernel Master Scan End\n" VT_END);

			fw_dbgf( D_ERR, VT_YELLOW "Kernel Slave Scan Start\n" VT_END);
			mtd_read( MTD_KERNEL_S ); /* Kernel Slave */
			fw_dbgf( D_ERR, VT_YELLOW "Kernel Slave Scan End\n" VT_END);

			if ( PARTITION_TYPE_MASTER == get_Parition_RFS( ) )
			{
				fw_dbgf( D_ERR, VT_YELLOW "RootFS Slave Scan Start\n" VT_END);
				mtd_read( MTD_RFS_S ); /* RootFS Master */
				fw_dbgf( D_ERR, VT_YELLOW "RootFS Slave Scan End\n" VT_END);
			}			
			else
			{
				fw_dbgf( D_ERR, VT_YELLOW "RootFS Master Scan Start\n" VT_END);
				mtd_read( MTD_RFS_M ); /* RootFS Master */
				fw_dbgf( D_ERR, VT_YELLOW "RootFS Master Scan End\n" VT_END);
			}			
			

			if ( PARTITION_TYPE_MASTER == get_Parition_APP( ) )
			{
				fw_dbgf( D_ERR, VT_YELLOW "Application Slave Scan Start\n" VT_END);
				mtd_read( MTD_APP_S ); /* Application Slave */
				fw_dbgf( D_ERR, VT_YELLOW "Application Slave Scan End\n" VT_END);
			}			
			else
			{
				fw_dbgf( D_ERR, VT_YELLOW "Application Master Scan Start\n" VT_END);
				mtd_read( MTD_APP_M ); /* Application Master */
				fw_dbgf( D_ERR, VT_YELLOW "Application Master Scan End\n" VT_END);
			}

			fw_dbgf( D_ERR, VT_YELLOW "Config Master Scan Start\n" VT_END);
			mtd_read( MTD_CONFIG_M ); /* Config Master */
			fw_dbgf( D_ERR, VT_YELLOW "Config Master Scan End\n" VT_END);

			fw_dbgf( D_ERR, VT_YELLOW "Config Slave Scan Start\n" VT_END);
			mtd_read( MTD_CONFIG_S ); /* Config Slave */
			fw_dbgf( D_ERR, VT_YELLOW "Config Slave Scan End\n" VT_END);

			fw_dbgf( D_ERR, VT_YELLOW "NAND Read End\n" VT_END);
		}
		

		sys_sleep(200);
	}
#endif /* NEVER */
}

#if 1

void VerMenuDisplay(void)
{
	INT8U	DigitString[15];
		
	//Menu = 0;
	g_SysSts->VfdSts.FirstPrintf = 0;
	EscKeyCnt = 0;
	g_SysSts->VfdSts.InitDisplayFlag = 0;

	Key5BufferClear();
	InitKeyVal();

	cLcd->Replace( (char *)MenuHiddenVerMSG, 0*LCDlineSIZE, 16);
	
	DigitString[0] = 0x30 | (__RCUAddVer >> 4);
	DigitString[1] = '.';
	DigitString[2] = 0x30 | (__RCUAddVer & 0x0F);
	
	cLcd->ReplaceOne( (char *)DigitString, 0 * LCDlineSIZE + 11, 3,FwdWrite);
	cLcd->ReplaceOne( (char *)DigitString, 0 * LCDlineSIZE + 11, 3,BwdWrite);
	
	cLcd->Replace( (char *)MenuCompDateMSG, 1*LCDlineSIZE, 16);

	snprintf((char *)DigitString, sizeof(DigitString), "%s", 	__DATE__);	//semgrep	sprintf((char *)DigitString, "%s", 	__DATE__);

	cLcd->Replace( (char *)DigitString, 1 * LCDlineSIZE, 7);

	cLcd->Replace( (char *)&DigitString[9], 1 * LCDlineSIZE+7, 2);
						
	
	snprintf((char *)DigitString, sizeof(DigitString), "%s",	__TIME__);	//semgrep	sprintf((char *)DigitString, "%s",	__TIME__);
	
	cLcd->Replace( (char *)DigitString, 1 * LCDlineSIZE+10, 5);

		
	while( THREAD_KILL_OFF == s_is_kill_Thread )
	{
	    if ( g_SysSts->VfdSts.InitDisplayFlag ) goto RINIT;
		
//		if(TimeOverCheck(TimerVFDOut) || !DoorVfdCheck())
		if(!DoorVfdCheck())
		{
RINIT:
			InitKeyVal();
			g_SysSts->VfdSts.FirstPrintf = 0;
			g_SysSts->VfdSts.IntINCKey = 1;

			g_SysSts->VfdSts.InitDisplayFlag = FALSE;				
			return;			//ESC while
		}
		if(IsKey5Pushed(1))
		{
			INT8U tkval = ReadKey5Buffer();

				 if(tkval == keyDOWN){ }
			else if(tkval == keyUP) {}

			else if(tkval == keyENTR)
			{
				
			}
			else if(tkval == keyMENU) {g_SysSts->VfdSts.InitDisplayFlag = TRUE; goto RINIT;}
			else if(tkval == keyESC) {}
		//////////////////////////////////////////////////////////////
		
		}

		
		if(g_SysSts->VfdSts.RcuDownloadFlag)DownloadDisplay();
		sys_sleep(200);
	}
}


INT8U DoorVfdCheck(void)
{
#ifdef NEVER
 	if(g_IRoSts->IRoAlm.DoorOpen)	return TRUE;	// VFD ON

 	return FALSE;
#endif /* NEVER */
	return TRUE;
}



void KeyPushBuffSet(void)
{
	TimerRegist(TimerVFDOut, TimeVfdEscTime);
	TimerRegist(TimerStsCheck, 600*Time1Sec);
}

extern INT16U TotFrame;
extern INT16U FrameCnt;


void DownloadDisplay(void)
{
	
	INT8U	DigitString[3];
	INT8U	DisPtr;

	g_SysSts->VfdSts.InitDisplayFlag = TRUE;
	g_SysSts->VfdSts.FirstPrintf = 0;
	
	cLcd->Replace( (char *)DownloadMSG,		0*LCDlineSIZE, 16);
	cLcd->Replace( (char *)BlinkMSG,		1*LCDlineSIZE, 16);
	DigitString[0] = '>';
	cLcd->Replace( (char *)DigitString, 1*LCDlineSIZE , 1);

	while((g_SysSts->VfdSts.RcuDownloadFlag) && ( THREAD_KILL_OFF == s_is_kill_Thread )) 
	{
		//if(!DoorVfdCheck())
		//{
		//	break;
		//}

		if(FrameCnt == 0xffff)DisPtr = 0;
		else
		{
			DisPtr = (FrameCnt * 15L)/TotFrame;
			if(DisPtr > 15)	DisPtr = 15;
		}	
		
		DigitString[0] = '>';
		cLcd->Replace( (char *)DigitString, 1*LCDlineSIZE+DisPtr , 1);
		
		//OSTimeDly(1000L);
		sys_sleep(500);
	}
}

void SelectMenuDisplay(void)
{
	INT8U	DigitString[3];
	INT8U	MenuMaxNo;
	INT8S 	Menu = 0;
	INT8U 	pdisplayFlag = 0;
	//__BeaconStsStr *Sts = BeaconSts;
	
	Menu = 0;

	Key5BufferClear();
	InitKeyVal();
		
	MenuMaxNo = MenuEnvironmnet;

	while( THREAD_KILL_OFF == s_is_kill_Thread )
	{
	    if ( g_SysSts->VfdSts.InitDisplayFlag ) goto RINIT;
		
		if(TimeOverCheck(TimerVFDOut) || !DoorVfdCheck())
		{
RINIT:
			InitKeyVal();
			g_SysSts->VfdSts.FirstPrintf = 0;
			g_SysSts->VfdSts.IntINCKey = 1;
			g_SysSts->VfdSts.InitDisplayFlag = FALSE;
			return;			//ESC while
		}
		if(IsKey5Pushed(1) || !pdisplayFlag)
		{
			INT8U tkval = 0;
			
			//fw_dbgf( D_INFO, LOCAL_AGENT_NAME " << tkval = %d,  pdisplayFlag = %d\n", tkval, pdisplayFlag);
			if(pdisplayFlag){
				tkval = ReadKey5Buffer();
			}
			pdisplayFlag = TRUE;

			if(tkval == keyDOWN)	
			{ 
				if(++Menu > MenuMaxNo) Menu = MenuMaxNo;

				if (GetiRoRcuType() == __MiBOS_IRO_SISO)
				{
					if (Menu == MenuLte08_M_Sts) Menu = Menu2G_Lte08_S_Pau;
					if (Menu == MenuLte08_M_Pau) Menu = MenuEnvironmnet;
				}
			}
			else if(tkval == keyUP) 	
			{ 
				if(--Menu < 0)		 Menu = 0;		

				if (GetiRoRcuType() == __MiBOS_IRO_SISO)
				{
					if (Menu == MenuLte26_M_Sts) Menu = MenuLte26_S_Sts;
					if (Menu == MenuLte26_M_Pau) Menu = MenuLte26_S_Pau;
				}				
			}
			else if(tkval == keyENTR)
			{
				KeyPushBuffSet();

					 if(Menu == MenuOptSts)  		{if(MenuOptStsDisplay())    		goto RINIT;} 
					 
				else if(Menu == Menu2G_Lte08_S_Sts) {if(Menu2G_Lte08_S_StsDisplay())    goto RINIT;} 		
				else if(Menu == MenuLte18_S_Sts)  	{if(MenuLte18_S_StsDisplay()) 		goto RINIT;} 		
				else if(Menu == MenuWLte21_S_Sts)   {if(MenuWLte21_S_StsDisplay())     	goto RINIT;} 		
				else if(Menu == MenuLte26_S_Sts)  	{if(MenuLte26_S_StsDisplay()) 		goto RINIT;} 	
				
				else if(Menu == MenuLte08_M_Sts)  	{if(MenuLte08_M_StsDisplay())     	goto RINIT;} 		
				else if(Menu == MenuLte18_M_Sts)  	{if(MenuLte18_M_StsDisplay()) 		goto RINIT;} 		
				else if(Menu == MenuWLte21_M_Sts)   {if(MenuWLte21_M_StsDisplay())     	goto RINIT;} 		
				else if(Menu == MenuLte26_M_Sts)  	{if(MenuLte26_M_StsDisplay()) 		goto RINIT;} 	

				else if(Menu == Menu2G_Lte08_S_Pau) {if(Menu2G_Lte08_S_PauDisplay())    goto RINIT;} 		
				else if(Menu == MenuLte18_S_Pau)  	{if(MenuLte18_S_PauDisplay()) 		goto RINIT;} 		
				else if(Menu == MenuWLte21_S_Pau)   {if(MenuWLte21_S_PauDisplay())     	goto RINIT;} 		
				else if(Menu == MenuLte26_S_Pau)  	{if(MenuLte26_S_PauDisplay()) 		goto RINIT;} 	
				
				else if(Menu == MenuLte08_M_Pau)  	{if(MenuLte08_M_PauDisplay())     	goto RINIT;} 		
				else if(Menu == MenuLte18_M_Pau)  	{if(MenuLte18_M_PauDisplay()) 		goto RINIT;} 		
				else if(Menu == MenuWLte21_M_Pau)   {if(MenuWLte21_M_PauDisplay())     	goto RINIT;} 		
				else if(Menu == MenuLte26_M_Pau)  	{if(MenuLte26_M_PauDisplay()) 		goto RINIT;} 	
				
				else if(Menu == MenuEnvironmnet)	{if(MenuEnvStsDisplay())    		goto RINIT;}	
			}
			else if(tkval == keyMENU) {goto RINIT;}
			else if(tkval == keyESC)  {goto RINIT;}
			//////////////////////////////////////////////////////////////

#if 1
			switch(Menu)
			{	
				case MenuOptSts:	
					cLcd->Replace( (char *)MenuOptStsMSG,			0*LCDlineSIZE, 16);
					cLcd->Replace( (char *)Menu2G_Lte08_S_StsMSG, 	1*LCDlineSIZE, 16);
				break;
				case Menu2G_Lte08_S_Sts:	
					cLcd->Replace( (char *)Menu2G_Lte08_S_StsMSG,	0*LCDlineSIZE, 16);
					cLcd->Replace( (char *)MenuLte18_S_StsMSG, 		1*LCDlineSIZE, 16);
				break;
				case MenuLte18_S_Sts:	
					cLcd->Replace( (char *)MenuLte18_S_StsMSG,		0*LCDlineSIZE, 16);
					cLcd->Replace( (char *)MenuWLte21_S_StsMSG, 	1*LCDlineSIZE, 16);
				break;
				case MenuWLte21_S_Sts:	
					cLcd->Replace( (char *)MenuWLte21_S_StsMSG,		0*LCDlineSIZE, 16);
					cLcd->Replace( (char *)MenuLte26_S_StsMSG, 		1*LCDlineSIZE, 16);
				break;
				case MenuLte26_S_Sts:	
					cLcd->Replace( (char *)MenuLte26_S_StsMSG,		0*LCDlineSIZE, 16);
	
					if (GetiRoRcuType() == __MiBOS_IRO_MIMO)
						 cLcd->Replace( (char *)MenuLte08_M_StsMSG, 	1*LCDlineSIZE, 16);
					else cLcd->Replace( (char *)Menu2G_Lte08_S_PauMSG, 	1*LCDlineSIZE, 16);
				break;
				case MenuLte08_M_Sts:	
					cLcd->Replace( (char *)MenuLte08_M_StsMSG,		0*LCDlineSIZE, 16);
					cLcd->Replace( (char *)MenuLte18_M_StsMSG,	 	1*LCDlineSIZE, 16);
				break;
				case MenuLte18_M_Sts:	
					cLcd->Replace( (char *)MenuLte18_M_StsMSG,		0*LCDlineSIZE, 16);
					cLcd->Replace( (char *)MenuWLte21_M_StsMSG,	 	1*LCDlineSIZE, 16);
				break;
				case MenuWLte21_M_Sts:	
					cLcd->Replace( (char *)MenuWLte21_M_StsMSG,		0*LCDlineSIZE, 16);
					cLcd->Replace( (char *)MenuLte26_M_StsMSG,	 	1*LCDlineSIZE, 16);
				break;
				case MenuLte26_M_Sts:	
					cLcd->Replace( (char *)MenuLte26_M_StsMSG,		0*LCDlineSIZE, 16);
					cLcd->Replace( (char *)Menu2G_Lte08_S_PauMSG,	1*LCDlineSIZE, 16);
				break;
				case Menu2G_Lte08_S_Pau:	
					cLcd->Replace( (char *)Menu2G_Lte08_S_PauMSG,	0*LCDlineSIZE, 16);
					cLcd->Replace( (char *)MenuLte18_S_PauMSG,		1*LCDlineSIZE, 16);
				break;
				case MenuLte18_S_Pau:	
					cLcd->Replace( (char *)MenuLte18_S_PauMSG,		0*LCDlineSIZE, 16);
					cLcd->Replace( (char *)MenuWLte21_S_PauMSG,		1*LCDlineSIZE, 16);
				break;
				case MenuWLte21_S_Pau:	
					cLcd->Replace( (char *)MenuWLte21_S_PauMSG,		0*LCDlineSIZE, 16);
					cLcd->Replace( (char *)MenuLte26_S_PauMSG,		1*LCDlineSIZE, 16);
				break;				
				case MenuLte26_S_Pau:	
					cLcd->Replace( (char *)MenuLte26_S_PauMSG,		0*LCDlineSIZE, 16);
					if (GetiRoRcuType() == __MiBOS_IRO_MIMO)
						 cLcd->Replace( (char *)MenuLte08_M_PauMSG, 	1*LCDlineSIZE, 16);
					else cLcd->Replace( (char *)MenuEnvironmnetMSG, 	1*LCDlineSIZE, 16);
				break;		
				
				case MenuLte08_M_Pau:	
					cLcd->Replace( (char *)MenuLte08_M_PauMSG,		0*LCDlineSIZE, 16);
					cLcd->Replace( (char *)MenuLte18_M_PauMSG, 		1*LCDlineSIZE, 16);
				break;
				case MenuLte18_M_Pau:	
					cLcd->Replace( (char *)MenuLte18_M_PauMSG,		0*LCDlineSIZE, 16);
					cLcd->Replace( (char *)MenuWLte21_M_PauMSG, 	1*LCDlineSIZE, 16);
				break;				
				case MenuWLte21_M_Pau:	
					cLcd->Replace( (char *)MenuWLte21_M_StsMSG,		0*LCDlineSIZE, 16);
					cLcd->Replace( (char *)MenuLte26_M_StsMSG, 		1*LCDlineSIZE, 16);
				break;
				case MenuLte26_M_Pau:	
					cLcd->Replace( (char *)MenuLte26_M_StsMSG,		0*LCDlineSIZE, 16);
					cLcd->Replace( (char *)MenuEnvironmnetMSG, 		1*LCDlineSIZE, 16);
				break;
				case MenuEnvironmnet:	
					cLcd->Replace( (char *)MenuEnvironmnetMSG,		0*LCDlineSIZE, 16);
					cLcd->Replace( (char *)BlinkMSG, 				1*LCDlineSIZE, 16);
				break;
			}
#endif /* NEVER */



			
#ifdef NEVER
			switch(Menu)
			{	
				case MenuOptSts:	
					cLcd->Replace( (char *)MenuOptStsMSG,			0*LCDlineSIZE, 16);
					cLcd->Replace( (char *)Menu2G_Lte08_S_StsMSG, 	1*LCDlineSIZE, 16);
				break;
				case Menu2G_Lte08_S_Sts:	
					cLcd->Replace( (char *)Menu2G_Lte08_S_StsMSG,	0*LCDlineSIZE, 16);
					cLcd->Replace( (char *)MenuLte18_S_StsMSG, 		1*LCDlineSIZE, 16);
				break;
				case MenuLte18_S_Sts:	
					cLcd->Replace( (char *)MenuLte18_S_StsMSG,		0*LCDlineSIZE, 16);
					cLcd->Replace( (char *)MenuWLte21_S_StsMSG, 	1*LCDlineSIZE, 16);
				break;
				case MenuWLte21_S_Sts:	
					cLcd->Replace( (char *)MenuWLte21_S_StsMSG,		0*LCDlineSIZE, 16);
					cLcd->Replace( (char *)MenuLte26_S_StsMSG, 		1*LCDlineSIZE, 16);
				break;
				case MenuLte26_S_Sts:	
					cLcd->Replace( (char *)MenuLte26_S_StsMSG,		0*LCDlineSIZE, 16);
	
					if (GetiRoRcuType() == __MiBOS_IRO_MIMO)
						 cLcd->Replace( (char *)MenuLte08_M_StsMSG, 	1*LCDlineSIZE, 16);
					else cLcd->Replace( (char *)Menu2G_Lte08_S_PauMSG, 	1*LCDlineSIZE, 16);
				break;
				case MenuLte08_M_Sts:	
					cLcd->Replace( (char *)MenuLte08_M_StsMSG,		0*LCDlineSIZE, 16);
					cLcd->Replace( (char *)MenuLte18_M_StsMSG,	 	1*LCDlineSIZE, 16);
				break;
				case MenuLte18_M_Sts:	
					cLcd->Replace( (char *)MenuLte18_M_StsMSG,		0*LCDlineSIZE, 16);
					cLcd->Replace( (char *)MenuWLte21_M_StsMSG,	 	1*LCDlineSIZE, 16);
				break;
				case MenuWLte21_M_Sts:	
					cLcd->Replace( (char *)MenuWLte21_M_StsMSG,		0*LCDlineSIZE, 16);
					cLcd->Replace( (char *)MenuLte26_M_StsMSG,	 	1*LCDlineSIZE, 16);
				break;
				case MenuLte26_M_Sts:	
					cLcd->Replace( (char *)MenuLte26_M_StsMSG,		0*LCDlineSIZE, 16);
					cLcd->Replace( (char *)Menu2G_Lte08_S_PauMSG,	1*LCDlineSIZE, 16);
				break;
				case Menu2G_Lte08_S_Pau:	
					cLcd->Replace( (char *)Menu2G_Lte08_S_PauMSG,	0*LCDlineSIZE, 16);
					cLcd->Replace( (char *)MenuLte18_S_PauMSG,		1*LCDlineSIZE, 16);
				break;
				case MenuLte18_S_Pau:	
					cLcd->Replace( (char *)MenuLte18_S_PauMSG,		0*LCDlineSIZE, 16);
					cLcd->Replace( (char *)MenuWLte21_S_PauMSG,		1*LCDlineSIZE, 16);
				break;
				case MenuWLte21_S_Pau:	
					cLcd->Replace( (char *)MenuWLte21_S_PauMSG,		0*LCDlineSIZE, 16);
					cLcd->Replace( (char *)MenuLte26_S_PauMSG,		1*LCDlineSIZE, 16);
				break;				
				case MenuLte26_S_Pau:	
					cLcd->Replace( (char *)MenuLte26_S_PauMSG,		0*LCDlineSIZE, 16);
					if (GetiRoRcuType() == __MiBOS_IRO_MIMO)
						 cLcd->Replace( (char *)MenuLte08_M_PauMSG, 	1*LCDlineSIZE, 16);
					else cLcd->Replace( (char *)MenuEnvironmnetMSG, 	1*LCDlineSIZE, 16);
				break;		
				
				case MenuLte08_M_Pau:	
					cLcd->Replace( (char *)MenuLte08_M_PauMSG,		0*LCDlineSIZE, 16);
					cLcd->Replace( (char *)MenuLte18_M_PauMSG, 		1*LCDlineSIZE, 16);
				break;
				case MenuLte18_M_Pau:	
					cLcd->Replace( (char *)MenuLte18_M_PauMSG,		0*LCDlineSIZE, 16);
					cLcd->Replace( (char *)MenuWLte21_M_PauMSG, 	1*LCDlineSIZE, 16);
				break;				
				case MenuWLte21_M_Pau:	
					cLcd->Replace( (char *)MenuWLte21_M_StsMSG,		0*LCDlineSIZE, 16);
					cLcd->Replace( (char *)MenuLte26_M_StsMSG, 		1*LCDlineSIZE, 16);
				break;
				case MenuLte26_M_Pau:	
					cLcd->Replace( (char *)MenuLte26_M_StsMSG,		0*LCDlineSIZE, 16);
					cLcd->Replace( (char *)MenuEnvironmnetMSG, 		1*LCDlineSIZE, 16);
				break;
				case MenuEnvironmnet:	
					cLcd->Replace( (char *)MenuEnvironmnetMSG,		0*LCDlineSIZE, 16);
					cLcd->Replace( (char *)BlinkMSG, 				1*LCDlineSIZE, 16);
				break;
			}
#endif /* NEVER */
			
			DigitString[0] = 0x10;
			cLcd->Replace( (char *)DigitString, 0*LCDlineSIZE, 1);
			TimerRegist (TimerVFDOut, TimeVfdEscTime);
		}		
		if(g_SysSts->VfdSts.RcuDownloadFlag)DownloadDisplay();
		sys_sleep(200);
	}
}


INT8U MenuOptStsDisplay(void)
{
	INT32S MenuMaxBuff;
	INT8U rval = 0;
	INT8S SelectMenu = 0;
	
	Key5BufferClear();	
	InitKeyVal();

	MenuMaxBuff = MenuOptStsExtPD0Pwr;
	//MenuMaxBuff = MenuOptStsExtPD1Pwr;

	while( THREAD_KILL_OFF == s_is_kill_Thread )
	{
	    if ( g_SysSts->VfdSts.InitDisplayFlag ) goto RINIT;
		
		if(TimeOverCheck(TimerVFDOut) || !DoorVfdCheck())
		{
			rval = TRUE;
RINIT:
			InitKeyVal();
			g_SysSts->VfdSts.FirstPrintf = 0;
			g_SysSts->VfdSts.IntINCKey = 1;
			g_SysSts->VfdSts.InitDisplayFlag = FALSE;
			return rval; 		//ESC while
		}
		if(IsKey5Pushed(1))
		{
			INT8U tkval = ReadKey5Buffer();

			KeyPushBuffSet();

			if(tkval == keyDOWN)	
		 	{ 
				if (++SelectMenu > MenuMaxBuff) SelectMenu = 0;
			}
			else if(tkval == keyUP) 
			{
				if(--SelectMenu < 0) SelectMenu = MenuMaxBuff; 
			}

			else if(tkval == keyENTR)
			{
				
			}
			else if(tkval == keyMENU) {goto RINIT;}
			else if(tkval == keyESC)  {goto RINIT;}

		//////////////////////////////////////////////////////////////
			TimerRegist (TimerVFDOut, TimeVfdEscTime);
		}	

		switch(SelectMenu)
		{
			case MenuOptStsLD0Alm: 
				cLcd->Replace( (char *)MenuSelOptStsMSG,	0*LCDlineSIZE, 16);
				cLcd->Replace( (char *)MenuOptStsLD0AlmMSG, 1*LCDlineSIZE, 16);
				AlmNrmDisplay(g_IRoSts->IRoAlm.LD0Fail, 10);
			break;
			case MenuOptStsPD0Alm: 
				cLcd->Replace( (char *)MenuSelOptStsMSG,	0*LCDlineSIZE, 16);
				cLcd->Replace( (char *)MenuOptStsPD0AlmMSG, 1*LCDlineSIZE, 16);
				AlmNrmDisplay(g_IRoSts->IRoAlm.PD0Fail, 10);
			break;
			case MenuOptStsPD0Pwr: 
				cLcd->Replace( (char *)MenuSelOptStsMSG,	0*LCDlineSIZE, 16);
				cLcd->Replace( (char *)MenuOptStsPD0PwrMSG, 1*LCDlineSIZE, 16);
				OptPwrDisplay(g_IRoSts->PD0Pwr, BlinkOFF, 12);
			break;

			case MenuOptStsExtLD0Alm: 
				cLcd->Replace( (char *)MenuSelExtOptStsMSG,	0*LCDlineSIZE, 16);
				cLcd->Replace( (char *)MenuOptStsLD0AlmMSG, 1*LCDlineSIZE, 16);
				AlmNrmDisplay(g_IRoSts->IRoAlm.ExtLD0Fail, 10);
			break;
			case MenuOptStsExtPD0Alm: 
				cLcd->Replace( (char *)MenuSelExtOptStsMSG,	0*LCDlineSIZE, 16);
				cLcd->Replace( (char *)MenuOptStsPD0AlmMSG, 1*LCDlineSIZE, 16);
				AlmNrmDisplay(g_IRoSts->IRoAlm.ExtPD0Fail, 10);
			break;
			case MenuOptStsExtPD0Pwr: 
				cLcd->Replace( (char *)MenuSelExtOptStsMSG,	0*LCDlineSIZE, 16);
				cLcd->Replace( (char *)MenuOptStsPD0PwrMSG, 1*LCDlineSIZE, 16);
				OptPwrDisplay(g_IRoSts->ExtPD0Pwr, BlinkOFF, 12);
			break;

#ifdef NEVER
			case MenuOptStsExtLD1Alm: 
				cLcd->Replace( (char *)MenuSelExtOptStsMSG,	0*LCDlineSIZE, 16);
				cLcd->Replace( (char *)MenuOptStsLD1AlmMSG, 1*LCDlineSIZE, 16);
				AlmNrmDisplay(g_IRoSts->IRoAlm.ExtLD1Fail, 10);
			break;
			case MenuOptStsExtPD1Alm: 
				cLcd->Replace( (char *)MenuSelExtOptStsMSG,	0*LCDlineSIZE, 16);
				cLcd->Replace( (char *)MenuOptStsPD1AlmMSG, 1*LCDlineSIZE, 16);
				AlmNrmDisplay(g_IRoSts->IRoAlm.ExtPD1Fail, 10);
			break;
			case MenuOptStsExtPD1Pwr: 
				cLcd->Replace( (char *)MenuSelExtOptStsMSG,	0*LCDlineSIZE, 16);
				cLcd->Replace( (char *)MenuOptStsPD1PwrMSG, 1*LCDlineSIZE, 16);
				OptPwrDisplay(g_IRoSts->ExtPD1Pwr, BlinkOFF, 12);
			break;
#endif /* NEVER */
		}

		if(g_SysSts->VfdSts.RcuDownloadFlag)DownloadDisplay();
		
		sys_sleep(200);
	}
	return rval;
}


INT8U Menu2G_Lte08_S_StsDisplay(void)
{
	INT8U SetMode = FALSE;
	INT8U DisplayFlag = FALSE; 

	INT32S Max = 0, Min = 0;
	INT32S TempValue = 0;
	INT32S MenuMaxBuff = 0;
	INT8U rval = 0;
	INT8S SelectMenu = 0;
	
	Key5BufferClear();	
	InitKeyVal();

	MenuMaxBuff = Menu2G_Lte08_S_StsDelay;

	while( THREAD_KILL_OFF == s_is_kill_Thread )
	{
	    if ( g_SysSts->VfdSts.InitDisplayFlag ) goto RINIT;
		if(TimeOverCheck(TimerVFDOut) || !DoorVfdCheck())
		{
			rval = TRUE;
RINIT:
			InitKeyVal();
			g_SysSts->VfdSts.FirstPrintf = 0;
			g_SysSts->VfdSts.IntINCKey = 1;
			g_SysSts->VfdSts.InitDisplayFlag = FALSE;
			return rval; 		//ESC while
		}
		if(IsKey5Pushed(1))
		{
			INT8U tkval = ReadKey5Buffer();

			KeyPushBuffSet();

			if(tkval == keyDOWN)	
		 	{ 
				if (SetMode)
				{
					if(--TempValue < Min)TempValue = Min;
					DisplayFlag = TRUE; 
				}	
				else
				{
					if (++SelectMenu > MenuMaxBuff) SelectMenu = 0;
				}
			}
			else if(tkval == keyUP) 
			{
				if(SetMode)
				{
					if(++TempValue > Max)TempValue = Max;
					DisplayFlag = TRUE; 
				}
				else
				{
					if(--SelectMenu < 0) SelectMenu = MenuMaxBuff; 
				}
			}

			else if(tkval == keyENTR)
			{
				if(SetMode)
				{
					switch(SelectMenu)
					{
						case Menu2G_Lte08_S_StsFwdAtt:
						{
							INT8S tmp = TempValue;
							if (IROSetCtrlData(ControlQue, Aid_FwdOutAttn_2G_Lte08_S, (INT8U *)&tmp, 1, 0, NULL, NULL) == TRUE) LocalCtrlFunc();
							sys_sleep(500L);
						}
						break;						
					}
					SetMode = FALSE;
				}
				else
				{
					switch(SelectMenu)
					{
						case Menu2G_Lte08_S_StsFwdAtt:	
							TempValue = g_IRoSts->FwdOutAttn_2G_Lte08_S;
							Max = TPLMaxAttn; Min = 0;
							SetMode = TRUE;
							DisplayFlag = TRUE; 
						break;						
					}	
				}
			}
			else if(tkval == keyMENU) {goto RINIT;}
			else if(tkval == keyESC)  {goto RINIT;}

		//////////////////////////////////////////////////////////////
			TimerRegist (TimerVFDOut, TimeVfdEscTime);
		}	

		if (SetMode)
		{
			if (DisplayFlag)
			{
				switch(SelectMenu)
				{
					case Menu2G_Lte08_S_StsFwdAtt:
						AttnDisplay(TempValue, BlinkON, 11);
					break;
				}
				DisplayFlag = FALSE;
			}
		}
		else 	// STATUS
		{
			switch(SelectMenu)
			{
				case Menu2G_Lte08_S_StsFwdPwr: 
					cLcd->Replace( (char *)MenuSel2G_Lte08_S_FwdStsMSG,	0*LCDlineSIZE, 16);
					cLcd->Replace( (char *)MenuStsPwrMSG, 				1*LCDlineSIZE, 16);
					OutPwrDisplay((INT8S *)&g_IRoSts->FwdPwr_2G_Lte08_S[0], BlinkOFF, 12);
					OutPwrDisplay((INT8S *)&g_IRoSts->FwdPwr_2G_Lte08_S[0], BlinkOFF, 12);
				break;
				case Menu2G_Lte08_S_StsFwdAtt: 
					cLcd->Replace( (char *)MenuSel2G_Lte08_S_FwdStsMSG,	0*LCDlineSIZE, 16);
					cLcd->Replace( (char *)MenuStsAttMSG, 				1*LCDlineSIZE, 16);
					AttnDisplay(g_IRoSts->FwdOutAttn_2G_Lte08_S, BlinkOFF, 11);
				break;
				case Menu2G_Lte08_S_StsFwdHiLmtAlm: 
					cLcd->Replace( (char *)MenuSel2G_Lte08_S_FwdStsMSG,	0*LCDlineSIZE, 16);
					cLcd->Replace( (char *)MenuStsHiLmtAlmMSG, 			1*LCDlineSIZE, 16);
					AlmNrmDisplay(g_IRoSts->IRoAlm.FwdOutUpperLmt_2G_Lte08_S, 10);
				break;
				case Menu2G_Lte08_S_StsFwdLoLmtAlm: 
					cLcd->Replace( (char *)MenuSel2G_Lte08_S_FwdStsMSG,	0*LCDlineSIZE, 16);
					cLcd->Replace( (char *)MenuStsLoLmtAlmMSG, 			1*LCDlineSIZE, 16);
					AlmNrmDisplay(g_IRoSts->IRoAlm.FwdOutLowerLmt_2G_Lte08_S, 10);
				break;
#ifdef NEVER
				case Menu2G_Lte08_S_StsFwdAmpAlm: 
					cLcd->Replace( (char *)MenuSel2G_Lte08_S_FwdStsMSG,	0*LCDlineSIZE, 16);
					cLcd->Replace( (char *)MenuStsFwdAmpAlmMSG, 		1*LCDlineSIZE, 16);
					AlmNrmDisplay(g_IRoSts->IRoAlm.FwdAmpFail_2G_Lte08_S, 10);
				break;
#endif /* NEVER */
				case Menu2G_Lte08_S_StsRvsAmpAlm: 
					cLcd->Replace( (char *)MenuSel2G_Lte08_S_RvsStsMSG,	0*LCDlineSIZE, 16);
					cLcd->Replace( (char *)MenuStsRvsAmpAlmMSG, 		1*LCDlineSIZE, 16);
					AlmNrmDisplay(g_IRoSts->IRoAlm.RvsAmpFail_2G_Lte08_S, 10);
				break;
				case Menu2G_Lte08_S_StsLocalAlm: 
					cLcd->Replace( (char *)MenuSel2G_Lte08_S_RvsStsMSG,	0*LCDlineSIZE, 16);
					cLcd->Replace( (char *)MenuStsLocalAlmMSG, 			1*LCDlineSIZE, 16);
					AlmNrmDisplay(g_IRoSts->IRoAlm.LocalFail_2G_Lte08_S, 10);
				break;
				case Menu2G_Lte08_S_StsOverPwrAlm: 
					cLcd->Replace( (char *)MenuSel2G_Lte08_S_RvsStsMSG,	0*LCDlineSIZE, 16);
					cLcd->Replace( (char *)MenuStsOverPwrAlmMSG,		1*LCDlineSIZE, 16);
					AlmNrmDisplay(g_IRoSts->IRoAlm.RvsOverIn_2G_Lte08_S, 10);
				break;
				case Menu2G_Lte08_S_StsDelay: 
					cLcd->Replace( (char *)MenuSel2G_Lte08_S_DelayStsMSG,	0*LCDlineSIZE, 16);
					cLcd->Replace( (char *)MenuStsDelayMSG, 				1*LCDlineSIZE, 16);
					DelayDot2Display(((g_UpNodeSts->DelayMeasureVal.Lte08[0]<<8) | g_UpNodeSts->DelayMeasureVal.Lte08[1])/2, BlinkOFF, 10);
				break;
			}
		}
		if(g_SysSts->VfdSts.RcuDownloadFlag)DownloadDisplay();
		sys_sleep(200);
	}
	return rval;
}


INT8U MenuLte08_M_StsDisplay(void)
{
	INT8U SetMode = FALSE;
	INT8U DisplayFlag = FALSE; 

	INT32S Max = 0, Min = 0;
	INT32S TempValue = 0;
	INT32S MenuMaxBuff = 0;
	INT8U rval = 0;
	INT8S SelectMenu = 0;
	
	Key5BufferClear();	
	InitKeyVal();

	MenuMaxBuff = MenuLte08_M_StsOverPwrAlm;

	while( THREAD_KILL_OFF == s_is_kill_Thread )
	{
	    if ( g_SysSts->VfdSts.InitDisplayFlag ) goto RINIT;
		if(TimeOverCheck(TimerVFDOut) || !DoorVfdCheck())
		{
			rval = TRUE;
RINIT:
			InitKeyVal();
			g_SysSts->VfdSts.FirstPrintf = 0;
			g_SysSts->VfdSts.IntINCKey = 1;
			g_SysSts->VfdSts.InitDisplayFlag = FALSE;
			return rval; 		//ESC while
		}
		if(IsKey5Pushed(1))
		{
			INT8U tkval = ReadKey5Buffer();

			KeyPushBuffSet();

			if(tkval == keyDOWN)	
		 	{ 
				if (SetMode)
				{
					if(--TempValue < Min)TempValue = Min;
					DisplayFlag = TRUE; 
				}	
				else
				{
					if (++SelectMenu > MenuMaxBuff) SelectMenu = 0;
				}
			}
			else if(tkval == keyUP) 
			{
				if(SetMode)
				{
					if(++TempValue > Max)TempValue = Max;
					DisplayFlag = TRUE; 
				}
				else
				{
					if(--SelectMenu < 0) SelectMenu = MenuMaxBuff; 
				}
			}

			else if(tkval == keyENTR)
			{
				if(SetMode)
				{
					switch(SelectMenu)
					{
						case MenuLte08_M_StsFwdAtt:
						{
							INT8S tmp = TempValue;
							if (IROSetCtrlData(ControlQue, Aid_FwdOutAttn_Lte08_M, (INT8U *)&tmp, 1, 0, NULL, NULL) == TRUE) LocalCtrlFunc();
							sys_sleep(500L);
						}
						break;						
					}
					SetMode = FALSE;
				}
				else
				{
					switch(SelectMenu)
					{
						case MenuLte08_M_StsFwdAtt:	
							TempValue = g_IRoSts->FwdOutAttn_Lte08_M;
							Max = TPLMaxAttn; Min = 0;
							SetMode = TRUE;
							DisplayFlag = TRUE; 
						break;						
					}	
				}
			}
			else if(tkval == keyMENU) {goto RINIT;}
			else if(tkval == keyESC)  {goto RINIT;}

		//////////////////////////////////////////////////////////////
			TimerRegist (TimerVFDOut, TimeVfdEscTime);
		}	

		if (SetMode)
		{
			if (DisplayFlag)
			{
				switch(SelectMenu)
				{
					case MenuLte08_M_StsFwdAtt:
						AttnDisplay(TempValue, BlinkON, 11);
					break;
				}
				DisplayFlag = FALSE;
			}
		}
		else 	// STATUS
		{
			switch(SelectMenu)
			{
				case MenuLte08_M_StsFwdPwr: 
					cLcd->Replace( (char *)MenuSelLte08_M_FwdStsMSG,	0*LCDlineSIZE, 16);
					cLcd->Replace( (char *)MenuStsPwrMSG, 				1*LCDlineSIZE, 16);
					OutPwrDisplay((INT8S *)&g_IRoSts->FwdPwr_Lte08_M[0], BlinkOFF, 12);
					OutPwrDisplay((INT8S *)&g_IRoSts->FwdPwr_Lte08_M[0], BlinkOFF, 12);
				break;
				case MenuLte08_M_StsFwdAtt: 
					cLcd->Replace( (char *)MenuSelLte08_M_FwdStsMSG,	0*LCDlineSIZE, 16);
					cLcd->Replace( (char *)MenuStsAttMSG, 				1*LCDlineSIZE, 16);
					AttnDisplay(g_IRoSts->FwdOutAttn_Lte08_M, BlinkOFF, 11);
				break;
				case MenuLte08_M_StsFwdHiLmtAlm: 
					cLcd->Replace( (char *)MenuSelLte08_M_FwdStsMSG,	0*LCDlineSIZE, 16);
					cLcd->Replace( (char *)MenuStsHiLmtAlmMSG, 			1*LCDlineSIZE, 16);
					AlmNrmDisplay(g_IRoSts->IRoAlm.FwdOutUpperLmt_Lte08_M, 10);
				break;
				case MenuLte08_M_StsFwdLoLmtAlm: 
					cLcd->Replace( (char *)MenuSelLte08_M_FwdStsMSG,	0*LCDlineSIZE, 16);
					cLcd->Replace( (char *)MenuStsLoLmtAlmMSG, 			1*LCDlineSIZE, 16);
					AlmNrmDisplay(g_IRoSts->IRoAlm.FwdOutLowerLmt_Lte08_M, 10);
				break;
#ifdef NEVER	//2016-11-15
				case MenuLte08_M_StsFwdAmpAlm: 
					cLcd->Replace( (char *)MenuSelLte08_M_FwdStsMSG,	0*LCDlineSIZE, 16);
					cLcd->Replace( (char *)MenuStsFwdAmpAlmMSG, 		1*LCDlineSIZE, 16);
					AlmNrmDisplay(g_IRoSts->IRoAlm.FwdAmpFail_Lte08_M, 10);
				break;
#endif /* NEVER */
				case MenuLte08_M_StsRvsAmpAlm: 
					cLcd->Replace( (char *)MenuSelLte08_M_RvsStsMSG,	0*LCDlineSIZE, 16);
					cLcd->Replace( (char *)MenuStsRvsAmpAlmMSG, 		1*LCDlineSIZE, 16);
					AlmNrmDisplay(g_IRoSts->IRoAlm.RvsAmpFail_Lte08_M, 10);
				break;
				case MenuLte08_M_StsLocalAlm: 
					cLcd->Replace( (char *)MenuSelLte08_M_RvsStsMSG,	0*LCDlineSIZE, 16);
					cLcd->Replace( (char *)MenuStsLocalAlmMSG, 			1*LCDlineSIZE, 16);
					AlmNrmDisplay(g_IRoSts->IRoAlm.LocalFail_Lte08_M, 10);
				break;
				case MenuLte08_M_StsOverPwrAlm: 
					cLcd->Replace( (char *)MenuSelLte08_M_RvsStsMSG,	0*LCDlineSIZE, 16);
					cLcd->Replace( (char *)MenuStsOverPwrAlmMSG,		1*LCDlineSIZE, 16);
					AlmNrmDisplay(g_IRoSts->IRoAlm.RvsOverIn_Lte08_M, 10);
				break;
			}
		}
		if(g_SysSts->VfdSts.RcuDownloadFlag)DownloadDisplay();
		sys_sleep(200);
	}
	return rval;
}


INT8U MenuLte18_S_StsDisplay(void)
{
	INT8U SetMode = FALSE;
	INT8U DisplayFlag = FALSE; 

	INT32S Max = 0, Min = 0;
	INT32S TempValue = 0;
	INT32S MenuMaxBuff = 0;
	INT8U rval = 0;
	INT8S SelectMenu = 0;
	
	Key5BufferClear();	
	InitKeyVal();

	MenuMaxBuff = MenuLte18_S_StsDelay;

	while( THREAD_KILL_OFF == s_is_kill_Thread )
	{
	    if ( g_SysSts->VfdSts.InitDisplayFlag ) goto RINIT;
		if(TimeOverCheck(TimerVFDOut) || !DoorVfdCheck())
		{
			rval = TRUE;
RINIT:
			InitKeyVal();
			g_SysSts->VfdSts.FirstPrintf = 0;
			g_SysSts->VfdSts.IntINCKey = 1;
			g_SysSts->VfdSts.InitDisplayFlag = FALSE;
			return rval; 		//ESC while
		}
		if(IsKey5Pushed(1))
		{
			INT8U tkval = ReadKey5Buffer();

			KeyPushBuffSet();

			if(tkval == keyDOWN)	
		 	{ 
				if (SetMode)
				{
					if(--TempValue < Min)TempValue = Min;
					DisplayFlag = TRUE; 
				}	
				else
				{
					if (++SelectMenu > MenuMaxBuff) SelectMenu = 0;
				}
			}
			else if(tkval == keyUP) 
			{
				if(SetMode)
				{
					if(++TempValue > Max)TempValue = Max;
					DisplayFlag = TRUE; 
				}
				else
				{
					if(--SelectMenu < 0) SelectMenu = MenuMaxBuff; 
				}
			}

			else if(tkval == keyENTR)
			{
				if(SetMode)
				{
					switch(SelectMenu)
					{
						case MenuLte18_S_StsFwdAtt:
						{
							INT8S tmp = TempValue;
							if (IROSetCtrlData(ControlQue, Aid_FwdOutAttn_Lte18_S, (INT8U *)&tmp, 1, 0, NULL, NULL) == TRUE) LocalCtrlFunc();
							sys_sleep(500L);
						}
						break;						
					}
					SetMode = FALSE;
				}
				else
				{
					switch(SelectMenu)
					{
						case MenuLte18_S_StsFwdAtt:	
							TempValue = g_IRoSts->FwdOutAttn_Lte18_S;
							Max = TPLMaxAttn; Min = 0;
							SetMode = TRUE;
							DisplayFlag = TRUE; 
						break;						
					}	
				}
			}
			else if(tkval == keyMENU) {goto RINIT;}
			else if(tkval == keyESC)  {goto RINIT;}

		//////////////////////////////////////////////////////////////
			TimerRegist (TimerVFDOut, TimeVfdEscTime);
		}	

		if (SetMode)
		{
			if (DisplayFlag)
			{
				switch(SelectMenu)
				{
					case MenuLte18_S_StsFwdAtt:
						AttnDisplay(TempValue, BlinkON, 11);
					break;
				}
				DisplayFlag = FALSE;
			}
		}
		else 	// STATUS
		{
			switch(SelectMenu)
			{
				case MenuLte18_S_StsFwdPwr: 
					cLcd->Replace( (char *)MenuSelLte18_S_FwdStsMSG,	0*LCDlineSIZE, 16);
					cLcd->Replace( (char *)MenuStsPwrMSG, 				1*LCDlineSIZE, 16);
					OutPwrDisplay((INT8S *)&g_IRoSts->FwdPwr_Lte18_S[0], BlinkOFF, 12);
					OutPwrDisplay((INT8S *)&g_IRoSts->FwdPwr_Lte18_S[0], BlinkOFF, 12);
				break;
				case MenuLte18_S_StsFwdAtt: 
					cLcd->Replace( (char *)MenuSelLte18_S_FwdStsMSG,	0*LCDlineSIZE, 16);
					cLcd->Replace( (char *)MenuStsAttMSG, 				1*LCDlineSIZE, 16);
					AttnDisplay(g_IRoSts->FwdOutAttn_Lte18_S, BlinkOFF, 11);
				break;
				case MenuLte18_S_StsFwdHiLmtAlm: 
					cLcd->Replace( (char *)MenuSelLte18_S_FwdStsMSG,	0*LCDlineSIZE, 16);
					cLcd->Replace( (char *)MenuStsHiLmtAlmMSG, 			1*LCDlineSIZE, 16);
					AlmNrmDisplay(g_IRoSts->IRoAlm.FwdOutUpperLmt_Lte18_S, 10);
				break;
				case MenuLte18_S_StsFwdLoLmtAlm: 
					cLcd->Replace( (char *)MenuSelLte18_S_FwdStsMSG,	0*LCDlineSIZE, 16);
					cLcd->Replace( (char *)MenuStsLoLmtAlmMSG, 			1*LCDlineSIZE, 16);
					AlmNrmDisplay(g_IRoSts->IRoAlm.FwdOutLowerLmt_Lte18_S, 10);
				break;
#ifdef NEVER//2016-11-15
				case MenuLte18_S_StsFwdAmpAlm: 
					cLcd->Replace( (char *)MenuSelLte18_S_FwdStsMSG,	0*LCDlineSIZE, 16);
					cLcd->Replace( (char *)MenuStsFwdAmpAlmMSG, 		1*LCDlineSIZE, 16);
					AlmNrmDisplay(g_IRoSts->IRoAlm.FwdAmpFail_Lte18_S, 10);
				break;
#endif /* NEVER */
				case MenuLte18_S_StsRvsAmpAlm: 
					cLcd->Replace( (char *)MenuSelLte18_S_RvsStsMSG,	0*LCDlineSIZE, 16);
					cLcd->Replace( (char *)MenuStsRvsAmpAlmMSG, 		1*LCDlineSIZE, 16);
					AlmNrmDisplay(g_IRoSts->IRoAlm.RvsAmpFail_Lte18_S, 10);
				break;
				case MenuLte18_S_StsLocalAlm: 
					cLcd->Replace( (char *)MenuSelLte18_S_RvsStsMSG,	0*LCDlineSIZE, 16);
					cLcd->Replace( (char *)MenuStsLocalAlmMSG, 			1*LCDlineSIZE, 16);
					AlmNrmDisplay(g_IRoSts->IRoAlm.LocalFail_Lte18_S, 10);
				break;
				case MenuLte18_S_StsOverPwrAlm: 
					cLcd->Replace( (char *)MenuSelLte18_S_RvsStsMSG,	0*LCDlineSIZE, 16);
					cLcd->Replace( (char *)MenuStsOverPwrAlmMSG,		1*LCDlineSIZE, 16);
					AlmNrmDisplay(g_IRoSts->IRoAlm.RvsOverIn_Lte18_S, 10);
				break;
				case MenuLte18_S_StsDelay: 
					cLcd->Replace( (char *)MenuSelLte18_S_DelayStsMSG,	0*LCDlineSIZE, 16);
					cLcd->Replace( (char *)MenuStsDelayMSG, 			1*LCDlineSIZE, 16);
					DelayDot2Display(((g_UpNodeSts->DelayMeasureVal.Lte18[0]<<8) | g_UpNodeSts->DelayMeasureVal.Lte18[1])/2, BlinkOFF, 10);
				break;
			}
		}
		if(g_SysSts->VfdSts.RcuDownloadFlag)DownloadDisplay();
		sys_sleep(200);
	}
	return rval;
}


INT8U MenuLte18_M_StsDisplay(void)
{
	INT8U SetMode = FALSE;
	INT8U DisplayFlag = FALSE; 

	INT32S Max = 0, Min = 0;
	INT32S TempValue = 0;
	INT32S MenuMaxBuff = 0;
	INT8U rval = 0;
	INT8S SelectMenu = 0;
	
	Key5BufferClear();	
	InitKeyVal();

	MenuMaxBuff = MenuLte18_M_StsOverPwrAlm;

	while( THREAD_KILL_OFF == s_is_kill_Thread )
	{
	    if ( g_SysSts->VfdSts.InitDisplayFlag ) goto RINIT;
		if(TimeOverCheck(TimerVFDOut) || !DoorVfdCheck())
		{
			rval = TRUE;
RINIT:
			InitKeyVal();
			g_SysSts->VfdSts.FirstPrintf = 0;
			g_SysSts->VfdSts.IntINCKey = 1;
			g_SysSts->VfdSts.InitDisplayFlag = FALSE;
			return rval; 		//ESC while
		}
		if(IsKey5Pushed(1))
		{
			INT8U tkval = ReadKey5Buffer();

			KeyPushBuffSet();

			if(tkval == keyDOWN)	
		 	{ 
				if (SetMode)
				{
					if(--TempValue < Min)TempValue = Min;
					DisplayFlag = TRUE; 
				}	
				else
				{
					if (++SelectMenu > MenuMaxBuff) SelectMenu = 0;
				}
			}
			else if(tkval == keyUP) 
			{
				if(SetMode)
				{
					if(++TempValue > Max)TempValue = Max;
					DisplayFlag = TRUE; 
				}
				else
				{
					if(--SelectMenu < 0) SelectMenu = MenuMaxBuff; 
				}
			}

			else if(tkval == keyENTR)
			{
				if(SetMode)
				{
					switch(SelectMenu)
					{
						case MenuLte18_M_StsFwdAtt:
						{
							INT8S tmp = TempValue;
							if (IROSetCtrlData(ControlQue, Aid_FwdOutAttn_Lte18_M, (INT8U *)&tmp, 1, 0, NULL, NULL) == TRUE) LocalCtrlFunc();
							sys_sleep(500L);
						}
						break;						
					}
					SetMode = FALSE;
				}
				else
				{
					switch(SelectMenu)
					{
						case MenuLte18_M_StsFwdAtt:	
							TempValue = g_IRoSts->FwdOutAttn_Lte18_M;
							Max = TPLMaxAttn; Min = 0;
							SetMode = TRUE;
							DisplayFlag = TRUE; 
						break;						
					}	
				}
			}
			else if(tkval == keyMENU) {goto RINIT;}
			else if(tkval == keyESC)  {goto RINIT;}

		//////////////////////////////////////////////////////////////
			TimerRegist (TimerVFDOut, TimeVfdEscTime);
		}	

		if (SetMode)
		{
			if (DisplayFlag)
			{
				switch(SelectMenu)
				{
					case MenuLte18_M_StsFwdAtt:
						AttnDisplay(TempValue, BlinkON, 11);
					break;
				}
				DisplayFlag = FALSE;
			}
		}
		else 	// STATUS
		{
			switch(SelectMenu)
			{
				case MenuLte18_M_StsFwdPwr: 
					cLcd->Replace( (char *)MenuSelLte18_M_FwdStsMSG,	0*LCDlineSIZE, 16);
					cLcd->Replace( (char *)MenuStsPwrMSG, 				1*LCDlineSIZE, 16);
					OutPwrDisplay((INT8S *)&g_IRoSts->FwdPwr_Lte18_M[0], BlinkOFF, 12);
					OutPwrDisplay((INT8S *)&g_IRoSts->FwdPwr_Lte18_M[0], BlinkOFF, 12);
				break;
				case MenuLte18_M_StsFwdAtt: 
					cLcd->Replace( (char *)MenuSelLte18_M_FwdStsMSG,	0*LCDlineSIZE, 16);
					cLcd->Replace( (char *)MenuStsAttMSG, 				1*LCDlineSIZE, 16);
					AttnDisplay(g_IRoSts->FwdOutAttn_Lte18_M, BlinkOFF, 11);
				break;
				case MenuLte18_M_StsFwdHiLmtAlm: 
					cLcd->Replace( (char *)MenuSelLte18_M_FwdStsMSG,	0*LCDlineSIZE, 16);
					cLcd->Replace( (char *)MenuStsHiLmtAlmMSG, 			1*LCDlineSIZE, 16);
					AlmNrmDisplay(g_IRoSts->IRoAlm.FwdOutUpperLmt_Lte18_M, 10);
				break;
				case MenuLte18_M_StsFwdLoLmtAlm: 
					cLcd->Replace( (char *)MenuSelLte18_M_FwdStsMSG,	0*LCDlineSIZE, 16);
					cLcd->Replace( (char *)MenuStsLoLmtAlmMSG, 			1*LCDlineSIZE, 16);
					AlmNrmDisplay(g_IRoSts->IRoAlm.FwdOutLowerLmt_Lte18_M, 10);
				break;
#ifdef NEVER	//2016-11-15
				case MenuLte18_M_StsFwdAmpAlm: 
					cLcd->Replace( (char *)MenuSelLte18_M_FwdStsMSG,	0*LCDlineSIZE, 16);
					cLcd->Replace( (char *)MenuStsFwdAmpAlmMSG, 		1*LCDlineSIZE, 16);
					AlmNrmDisplay(g_IRoSts->IRoAlm.FwdAmpFail_Lte18_M, 10);
				break;
#endif /* NEVER */
				case MenuLte18_M_StsRvsAmpAlm: 
					cLcd->Replace( (char *)MenuSelLte18_M_RvsStsMSG,	0*LCDlineSIZE, 16);
					cLcd->Replace( (char *)MenuStsRvsAmpAlmMSG, 		1*LCDlineSIZE, 16);
					AlmNrmDisplay(g_IRoSts->IRoAlm.RvsAmpFail_Lte18_M, 10);
				break;
				case MenuLte18_M_StsLocalAlm: 
					cLcd->Replace( (char *)MenuSelLte18_M_RvsStsMSG,	0*LCDlineSIZE, 16);
					cLcd->Replace( (char *)MenuStsLocalAlmMSG, 			1*LCDlineSIZE, 16);
					AlmNrmDisplay(g_IRoSts->IRoAlm.LocalFail_Lte18_M, 10);
				break;
				case MenuLte18_M_StsOverPwrAlm: 
					cLcd->Replace( (char *)MenuSelLte18_M_RvsStsMSG,	0*LCDlineSIZE, 16);
					cLcd->Replace( (char *)MenuStsOverPwrAlmMSG,		1*LCDlineSIZE, 16);
					AlmNrmDisplay(g_IRoSts->IRoAlm.RvsOverIn_Lte18_M, 10);
				break;
			}
		}
		if(g_SysSts->VfdSts.RcuDownloadFlag)DownloadDisplay();
		sys_sleep(200);
	}
	return rval;
}

INT8U MenuWLte21_S_StsDisplay(void)
{
	INT8U SetMode = FALSE;
	INT8U DisplayFlag = FALSE; 

	INT32S Max = 0, Min = 0;
	INT32S TempValue = 0;
	INT32S MenuMaxBuff = 0;
	INT8U rval = 0;
	INT8S SelectMenu = 0;
	
	Key5BufferClear();	
	InitKeyVal();

	MenuMaxBuff = MenuWLte21_S_StsDelay;

	while( THREAD_KILL_OFF == s_is_kill_Thread )
	{
	    if ( g_SysSts->VfdSts.InitDisplayFlag ) goto RINIT;
		if(TimeOverCheck(TimerVFDOut) || !DoorVfdCheck())
		{
			rval = TRUE;
RINIT:
			InitKeyVal();
			g_SysSts->VfdSts.FirstPrintf = 0;
			g_SysSts->VfdSts.IntINCKey = 1;
			g_SysSts->VfdSts.InitDisplayFlag = FALSE;
			return rval; 		//ESC while
		}
		if(IsKey5Pushed(1))
		{
			INT8U tkval = ReadKey5Buffer();

			KeyPushBuffSet();

			if(tkval == keyDOWN)	
		 	{ 
				if (SetMode)
				{
					if(--TempValue < Min)TempValue = Min;
					DisplayFlag = TRUE; 
				}	
				else
				{
					if (++SelectMenu > MenuMaxBuff) SelectMenu = 0;
				}
			}
			else if(tkval == keyUP) 
			{
				if(SetMode)
				{
					if(++TempValue > Max)TempValue = Max;
					DisplayFlag = TRUE; 
				}
				else
				{
					if(--SelectMenu < 0) SelectMenu = MenuMaxBuff; 
				}
			}

			else if(tkval == keyENTR)
			{
				if(SetMode)
				{
					switch(SelectMenu)
					{
						case MenuWLte21_S_StsFwdAtt:
						{
							INT8S tmp = TempValue;
							if (IROSetCtrlData(ControlQue, Aid_FwdOutAttn_WLte21_S, (INT8U *)&tmp, 1, 0, NULL, NULL) == TRUE) LocalCtrlFunc();
							sys_sleep(500L);
						}
						break;						
					}
					SetMode = FALSE;
				}
				else
				{
					switch(SelectMenu)
					{
						case MenuWLte21_S_StsFwdAtt:	
							TempValue = g_IRoSts->FwdOutAttn_WLte21_S;
							Max = TPLMaxAttn; Min = 0;
							SetMode = TRUE;
							DisplayFlag = TRUE; 
						break;						
					}	
				}
			}
			else if(tkval == keyMENU) {goto RINIT;}
			else if(tkval == keyESC)  {goto RINIT;}

		//////////////////////////////////////////////////////////////
			TimerRegist (TimerVFDOut, TimeVfdEscTime);
		}	

		if (SetMode)
		{
			if (DisplayFlag)
			{
				switch(SelectMenu)
				{
					case MenuWLte21_S_StsFwdAtt:
						AttnDisplay(TempValue, BlinkON, 11);
					break;
				}
				DisplayFlag = FALSE;
			}
		}
		else 	// STATUS
		{
			switch(SelectMenu)
			{
				case MenuWLte21_S_StsFwdPwr: 
					cLcd->Replace( (char *)MenuSelWLte21_SFwdStsMSG,	0*LCDlineSIZE, 16);
					cLcd->Replace( (char *)MenuStsPwrMSG, 				1*LCDlineSIZE, 16);
					OutPwrDisplay((INT8S *)&g_IRoSts->FwdPwr_WLte21_S[0], BlinkOFF, 12);
					OutPwrDisplay((INT8S *)&g_IRoSts->FwdPwr_WLte21_S[0], BlinkOFF, 12);
				break;
				case MenuWLte21_S_StsFwdAtt: 
					cLcd->Replace( (char *)MenuSelWLte21_SFwdStsMSG,	0*LCDlineSIZE, 16);
					cLcd->Replace( (char *)MenuStsAttMSG, 				1*LCDlineSIZE, 16);
					AttnDisplay(g_IRoSts->FwdOutAttn_WLte21_S, BlinkOFF, 11);
				break;
				case MenuWLte21_S_StsFwdHiLmtAlm: 
					cLcd->Replace( (char *)MenuSelWLte21_SFwdStsMSG,	0*LCDlineSIZE, 16);
					cLcd->Replace( (char *)MenuStsHiLmtAlmMSG, 			1*LCDlineSIZE, 16);
					AlmNrmDisplay(g_IRoSts->IRoAlm.FwdOutUpperLmt_WLte21_S, 10);
				break;
				case MenuWLte21_S_StsFwdLoLmtAlm: 
					cLcd->Replace( (char *)MenuSelWLte21_SFwdStsMSG,	0*LCDlineSIZE, 16);
					cLcd->Replace( (char *)MenuStsLoLmtAlmMSG, 			1*LCDlineSIZE, 16);
					AlmNrmDisplay(g_IRoSts->IRoAlm.FwdOutLowerLmt_WLte21_S, 10);
				break;
#ifdef NEVER	//2016-11-15
				case MenuWLte21_S_StsFwdAmpAlm: 
					cLcd->Replace( (char *)MenuSelWLte21_SFwdStsMSG,	0*LCDlineSIZE, 16);
					cLcd->Replace( (char *)MenuStsFwdAmpAlmMSG, 		1*LCDlineSIZE, 16);
					AlmNrmDisplay(g_IRoSts->IRoAlm.FwdAmpFail_WLte21_S, 10);
				break;
#endif /* NEVER */
				case MenuWLte21_S_StsRvsAmpAlm: 
					cLcd->Replace( (char *)MenuSelWLte21_SRvsStsMSG,	0*LCDlineSIZE, 16);
					cLcd->Replace( (char *)MenuStsRvsAmpAlmMSG, 		1*LCDlineSIZE, 16);
					AlmNrmDisplay(g_IRoSts->IRoAlm.RvsAmpFail_WLte21_S, 10);
				break;
				case MenuWLte21_S_StsLocalAlm: 
					cLcd->Replace( (char *)MenuSelWLte21_SRvsStsMSG,	0*LCDlineSIZE, 16);
					cLcd->Replace( (char *)MenuStsLocalAlmMSG, 			1*LCDlineSIZE, 16);
					AlmNrmDisplay(g_IRoSts->IRoAlm.LocalFail_WLte21_S, 10);
				break;
				case MenuWLte21_S_StsOverPwrAlm: 
					cLcd->Replace( (char *)MenuSelWLte21_SRvsStsMSG,	0*LCDlineSIZE, 16);
					cLcd->Replace( (char *)MenuStsOverPwrAlmMSG,		1*LCDlineSIZE, 16);
					AlmNrmDisplay(g_IRoSts->IRoAlm.RvsOverIn_WLte21_S, 10);
				break;
				case MenuWLte21_S_StsDelay: 
					cLcd->Replace( (char *)MenuSelWLte21_SDelayStsMSG,	0*LCDlineSIZE, 16);
					cLcd->Replace( (char *)MenuStsDelayMSG, 			1*LCDlineSIZE, 16);
					DelayDot2Display(((g_UpNodeSts->DelayMeasureVal.Lte21[0]<<8) | g_UpNodeSts->DelayMeasureVal.Lte21[1])/2, BlinkOFF, 10);
				break;
			}
		}
		if(g_SysSts->VfdSts.RcuDownloadFlag)DownloadDisplay();
		sys_sleep(200);
	}
	return rval;
}

INT8U MenuWLte21_M_StsDisplay(void)
{
	INT8U SetMode = FALSE;
	INT8U DisplayFlag = FALSE; 

	INT32S Max = 0, Min = 0;
	INT32S TempValue = 0;
	INT32S MenuMaxBuff = 0;
	INT8U rval = 0;
	INT8S SelectMenu = 0;
	
	Key5BufferClear();	
	InitKeyVal();

	MenuMaxBuff = MenuWLte21_M_StsOverPwrAlm;

	while( THREAD_KILL_OFF == s_is_kill_Thread )
	{
	    if ( g_SysSts->VfdSts.InitDisplayFlag ) goto RINIT;
		if(TimeOverCheck(TimerVFDOut) || !DoorVfdCheck())
		{
			rval = TRUE;
RINIT:
			InitKeyVal();
			g_SysSts->VfdSts.FirstPrintf = 0;
			g_SysSts->VfdSts.IntINCKey = 1;
			g_SysSts->VfdSts.InitDisplayFlag = FALSE;
			return rval; 		//ESC while
		}
		if(IsKey5Pushed(1))
		{
			INT8U tkval = ReadKey5Buffer();

			KeyPushBuffSet();

			if(tkval == keyDOWN)	
		 	{ 
				if (SetMode)
				{
					if(--TempValue < Min)TempValue = Min;
					DisplayFlag = TRUE; 
				}	
				else
				{
					if (++SelectMenu > MenuMaxBuff) SelectMenu = 0;
				}
			}
			else if(tkval == keyUP) 
			{
				if(SetMode)
				{
					if(++TempValue > Max)TempValue = Max;
					DisplayFlag = TRUE; 
				}
				else
				{
					if(--SelectMenu < 0) SelectMenu = MenuMaxBuff; 
				}
			}

			else if(tkval == keyENTR)
			{
				if(SetMode)
				{
					switch(SelectMenu)
					{
						case MenuWLte21_M_StsFwdAtt:
						{
							INT8S tmp = TempValue;
							if (IROSetCtrlData(ControlQue, Aid_FwdOutAttn_WLte21_M, (INT8U *)&tmp, 1, 0, NULL, NULL) == TRUE) LocalCtrlFunc();
							sys_sleep(500L);
						}
						break;						
					}
					SetMode = FALSE;
				}
				else
				{
					switch(SelectMenu)
					{
						case MenuWLte21_M_StsFwdAtt:	
							TempValue = g_IRoSts->FwdOutAttn_WLte21_M;
							Max = TPLMaxAttn; Min = 0;
							SetMode = TRUE;
							DisplayFlag = TRUE; 
						break;						
					}	
				}
			}
			else if(tkval == keyMENU) {goto RINIT;}
			else if(tkval == keyESC)  {goto RINIT;}

		//////////////////////////////////////////////////////////////
			TimerRegist (TimerVFDOut, TimeVfdEscTime);
		}	

		if (SetMode)
		{
			if (DisplayFlag)
			{
				switch(SelectMenu)
				{
					case MenuWLte21_M_StsFwdAtt:
						AttnDisplay(TempValue, BlinkON, 11);
					break;
				}
				DisplayFlag = FALSE;
			}
		}
		else 	// STATUS
		{
			switch(SelectMenu)
			{
				case MenuWLte21_M_StsFwdPwr: 
					cLcd->Replace( (char *)MenuSelWLte21_MFwdStsMSG,	0*LCDlineSIZE, 16);
					cLcd->Replace( (char *)MenuStsPwrMSG, 				1*LCDlineSIZE, 16);
					OutPwrDisplay((INT8S *)&g_IRoSts->FwdPwr_WLte21_M[0], BlinkOFF, 12);
					OutPwrDisplay((INT8S *)&g_IRoSts->FwdPwr_WLte21_M[0], BlinkOFF, 12);
				break;
				case MenuWLte21_M_StsFwdAtt: 
					cLcd->Replace( (char *)MenuSelWLte21_MFwdStsMSG,	0*LCDlineSIZE, 16);
					cLcd->Replace( (char *)MenuStsAttMSG, 				1*LCDlineSIZE, 16);
					AttnDisplay(g_IRoSts->FwdOutAttn_WLte21_M, BlinkOFF, 11);
				break;
				case MenuWLte21_M_StsFwdHiLmtAlm: 
					cLcd->Replace( (char *)MenuSelWLte21_MFwdStsMSG,	0*LCDlineSIZE, 16);
					cLcd->Replace( (char *)MenuStsHiLmtAlmMSG, 			1*LCDlineSIZE, 16);
					AlmNrmDisplay(g_IRoSts->IRoAlm.FwdOutUpperLmt_WLte21_M, 10);
				break;
				case MenuWLte21_M_StsFwdLoLmtAlm: 
					cLcd->Replace( (char *)MenuSelWLte21_MFwdStsMSG,	0*LCDlineSIZE, 16);
					cLcd->Replace( (char *)MenuStsLoLmtAlmMSG, 			1*LCDlineSIZE, 16);
					AlmNrmDisplay(g_IRoSts->IRoAlm.FwdOutLowerLmt_WLte21_M, 10);
				break;
#ifdef NEVER	//2016-11-15
				case MenuWLte21_M_StsFwdAmpAlm: 
					cLcd->Replace( (char *)MenuSelWLte21_MFwdStsMSG,	0*LCDlineSIZE, 16);
					cLcd->Replace( (char *)MenuStsFwdAmpAlmMSG, 		1*LCDlineSIZE, 16);
					AlmNrmDisplay(g_IRoSts->IRoAlm.FwdAmpFail_WLte21_M, 10);
				break;
#endif /* NEVER */
				case MenuWLte21_M_StsRvsAmpAlm: 
					cLcd->Replace( (char *)MenuSelWLte21_MRvsStsMSG,	0*LCDlineSIZE, 16);
					cLcd->Replace( (char *)MenuStsRvsAmpAlmMSG, 		1*LCDlineSIZE, 16);
					AlmNrmDisplay(g_IRoSts->IRoAlm.RvsAmpFail_WLte21_M, 10);
				break;
				case MenuWLte21_M_StsLocalAlm: 
					cLcd->Replace( (char *)MenuSelWLte21_MRvsStsMSG,	0*LCDlineSIZE, 16);
					cLcd->Replace( (char *)MenuStsLocalAlmMSG, 			1*LCDlineSIZE, 16);
					AlmNrmDisplay(g_IRoSts->IRoAlm.LocalFail_WLte21_M, 10);
				break;
				case MenuWLte21_M_StsOverPwrAlm: 
					cLcd->Replace( (char *)MenuSelWLte21_MRvsStsMSG,	0*LCDlineSIZE, 16);
					cLcd->Replace( (char *)MenuStsOverPwrAlmMSG,		1*LCDlineSIZE, 16);
					AlmNrmDisplay(g_IRoSts->IRoAlm.RvsOverIn_WLte21_M, 10);
				break;
			}
		}
		if(g_SysSts->VfdSts.RcuDownloadFlag)DownloadDisplay();
		sys_sleep(200);
	}
	return rval;
}


INT8U MenuLte26_S_StsDisplay(void)
{
	INT8U SetMode = FALSE;
	INT8U DisplayFlag = FALSE; 

	INT32S Max = 0, Min = 0;
	INT32S TempValue = 0;
	INT32S MenuMaxBuff = 0;
	INT8U rval = 0;
	INT8S SelectMenu = 0;
	
	Key5BufferClear();	
	InitKeyVal();

	MenuMaxBuff = MenuLte26_S_StsDelay;

	while( THREAD_KILL_OFF == s_is_kill_Thread )
	{
	    if ( g_SysSts->VfdSts.InitDisplayFlag ) goto RINIT;
		if(TimeOverCheck(TimerVFDOut) || !DoorVfdCheck())
		{
			rval = TRUE;
RINIT:
			InitKeyVal();
			g_SysSts->VfdSts.FirstPrintf = 0;
			g_SysSts->VfdSts.IntINCKey = 1;
			g_SysSts->VfdSts.InitDisplayFlag = FALSE;
			return rval; 		//ESC while
		}
		if(IsKey5Pushed(1))
		{
			INT8U tkval = ReadKey5Buffer();

			KeyPushBuffSet();

			if(tkval == keyDOWN)	
		 	{ 
				if (SetMode)
				{
					if(--TempValue < Min)TempValue = Min;
					DisplayFlag = TRUE; 
				}	
				else
				{
					if (++SelectMenu > MenuMaxBuff) SelectMenu = 0;
				}
			}
			else if(tkval == keyUP) 
			{
				if(SetMode)
				{
					if(++TempValue > Max)TempValue = Max;
					DisplayFlag = TRUE; 
				}
				else
				{
					if(--SelectMenu < 0) SelectMenu = MenuMaxBuff; 
				}
			}

			else if(tkval == keyENTR)
			{
				if(SetMode)
				{
					switch(SelectMenu)
					{
						case MenuLte26_S_StsFwdAtt:
						{
							INT8S tmp = TempValue;
							if (IROSetCtrlData(ControlQue, Aid_FwdOutAttn_Lte26_20M_10M_S, (INT8U *)&tmp, 1, 0, NULL, NULL) == TRUE) LocalCtrlFunc();		//2016-05-24
							sys_sleep(500L);
						}
						break;						
					}
					SetMode = FALSE;
				}
				else
				{
					switch(SelectMenu)
					{
						case MenuLte26_S_StsFwdAtt:	
							TempValue = g_IRoSts->FwdOutAttn_Lte26_20M_10M_S;	//2016-05-24
							Max = TPLMaxAttn; Min = 0;
							SetMode = TRUE;
							DisplayFlag = TRUE; 
						break;						
					}	
				}
			}
			else if(tkval == keyMENU) {goto RINIT;}
			else if(tkval == keyESC)  {goto RINIT;}

		//////////////////////////////////////////////////////////////
			TimerRegist (TimerVFDOut, TimeVfdEscTime);
		}	

		if (SetMode)
		{
			if (DisplayFlag)
			{
				switch(SelectMenu)
				{
					case MenuLte26_S_StsFwdAtt:
						AttnDisplay(TempValue, BlinkON, 11);
					break;
				}
				DisplayFlag = FALSE;
			}
		}
		else 	// STATUS
		{
			switch(SelectMenu)
			{
				case MenuLte26_S_StsFwdPwr: 
					cLcd->Replace( (char *)MenuSelLte26_SFwdStsMSG,	0*LCDlineSIZE, 16);
					cLcd->Replace( (char *)MenuStsPwrMSG, 				1*LCDlineSIZE, 16);
					OutPwrDisplay((INT8S *)&g_IRoSts->FwdPwr_Lte26_20M_10M_S[0], BlinkOFF, 12);	
					OutPwrDisplay((INT8S *)&g_IRoSts->FwdPwr_Lte26_20M_10M_S[0], BlinkOFF, 12);	
				break;
				case MenuLte26_S_StsFwdAtt: 
					cLcd->Replace( (char *)MenuSelLte26_SFwdStsMSG,	0*LCDlineSIZE, 16);
					cLcd->Replace( (char *)MenuStsAttMSG, 				1*LCDlineSIZE, 16);
					AttnDisplay(g_IRoSts->FwdOutAttn_Lte26_20M_10M_S, BlinkOFF, 11);				
				break;
				case MenuLte26_S_StsFwdHiLmtAlm: 
					cLcd->Replace( (char *)MenuSelLte26_SFwdStsMSG,	0*LCDlineSIZE, 16);
					cLcd->Replace( (char *)MenuStsHiLmtAlmMSG, 			1*LCDlineSIZE, 16);
					AlmNrmDisplay(g_IRoSts->IRoAlm.FwdOutUpperLmt_Lte26_20M_10M_S, 10);		
				break;
				case MenuLte26_S_StsFwdLoLmtAlm: 
					cLcd->Replace( (char *)MenuSelLte26_SFwdStsMSG,	0*LCDlineSIZE, 16);
					cLcd->Replace( (char *)MenuStsLoLmtAlmMSG, 			1*LCDlineSIZE, 16);
					AlmNrmDisplay(g_IRoSts->IRoAlm.FwdOutLowerLmt_Lte26_20M_10M_S, 10);		
				break;
#ifdef NEVER	//2016-11-15
				case MenuLte26_S_StsFwdAmpAlm: 
					cLcd->Replace( (char *)MenuSelLte26_SFwdStsMSG,	0*LCDlineSIZE, 16);
					cLcd->Replace( (char *)MenuStsFwdAmpAlmMSG, 		1*LCDlineSIZE, 16);
					AlmNrmDisplay(g_IRoSts->IRoAlm.FwdAmpFail_Lte26_20M_10M_S, 10);
				break;
#endif /* NEVER */
				case MenuLte26_S_StsRvs10AmpAlm: 
					cLcd->Replace( (char *)MenuSelLte26_SRvs10StsMSG,	0*LCDlineSIZE, 16);
					cLcd->Replace( (char *)MenuStsRvsAmpAlmMSG, 		1*LCDlineSIZE, 16);
					AlmNrmDisplay(g_IRoSts->IRoAlm.RvsAmpFail_Lte26_10M_S, 10);
				break;
				case MenuLte26_S_StsRvs20AmpAlm: 
					cLcd->Replace( (char *)MenuSelLte26_SRvs20StsMSG,	0*LCDlineSIZE, 16);
					cLcd->Replace( (char *)MenuStsRvsAmpAlmMSG, 		1*LCDlineSIZE, 16);
					AlmNrmDisplay(g_IRoSts->IRoAlm.RvsAmpFail_Lte26_20M_S, 10);
				break;
				case MenuLte26_S_StsLocal10Alm: 
					cLcd->Replace( (char *)MenuSelLte26_SRvs10StsMSG,	0*LCDlineSIZE, 16);
					cLcd->Replace( (char *)MenuStsLocalAlmMSG, 			1*LCDlineSIZE, 16);
					AlmNrmDisplay(g_IRoSts->IRoAlm.LocalFail_Lte26_10M_S, 10);
				break;
				case MenuLte26_S_StsLocal20Alm: 
					cLcd->Replace( (char *)MenuSelLte26_SRvs20StsMSG,	0*LCDlineSIZE, 16);
					cLcd->Replace( (char *)MenuStsLocalAlmMSG, 			1*LCDlineSIZE, 16);
					AlmNrmDisplay(g_IRoSts->IRoAlm.LocalFail_Lte26_20M_S, 10);
				break;
				case MenuLte26_S_StsOverPwr10Alm: 
					cLcd->Replace( (char *)MenuSelLte26_SRvs10StsMSG,	0*LCDlineSIZE, 16);
					cLcd->Replace( (char *)MenuStsOverPwrAlmMSG,		1*LCDlineSIZE, 16);
					AlmNrmDisplay(g_IRoSts->IRoAlm.RvsOverIn_Lte26_10M_S, 10);
				break;
				case MenuLte26_S_StsOverPwr20Alm: 
					cLcd->Replace( (char *)MenuSelLte26_SRvs20StsMSG,	0*LCDlineSIZE, 16);
					cLcd->Replace( (char *)MenuStsOverPwrAlmMSG,		1*LCDlineSIZE, 16);
					AlmNrmDisplay(g_IRoSts->IRoAlm.RvsOverIn_Lte26_20M_S, 10);
				break;
				case MenuLte26_S_StsDelay: 
					cLcd->Replace( (char *)MenuSelLte26_SDelayStsMSG,	0*LCDlineSIZE, 16);
					cLcd->Replace( (char *)MenuStsDelayMSG, 			1*LCDlineSIZE, 16);

					DelayDot2Display(((g_UpNodeSts->DelayMeasureVal.Lte26[0]<<8) | g_UpNodeSts->DelayMeasureVal.Lte26[1])/2, BlinkOFF, 10);
				break;
			}
		}
		if(g_SysSts->VfdSts.RcuDownloadFlag)DownloadDisplay();
		sys_sleep(200);
	}
	return rval;
}

INT8U MenuLte26_M_StsDisplay(void)
{
	INT8U SetMode = FALSE;
	INT8U DisplayFlag = FALSE; 

	INT32S Max = 0, Min = 0;
	INT32S TempValue = 0;
	INT32S MenuMaxBuff = 0;
	INT8U rval = 0;
	INT8S SelectMenu = 0;
	
	Key5BufferClear();	
	InitKeyVal();

	MenuMaxBuff = MenuLte26_M_StsOverPwr20Alm;

	while( THREAD_KILL_OFF == s_is_kill_Thread )
	{
	    if ( g_SysSts->VfdSts.InitDisplayFlag ) goto RINIT;
		if(TimeOverCheck(TimerVFDOut) || !DoorVfdCheck())
		{
			rval = TRUE;
RINIT:
			InitKeyVal();
			g_SysSts->VfdSts.FirstPrintf = 0;
			g_SysSts->VfdSts.IntINCKey = 1;
			g_SysSts->VfdSts.InitDisplayFlag = FALSE;
			return rval; 		//ESC while
		}
		if(IsKey5Pushed(1))
		{
			INT8U tkval = ReadKey5Buffer();

			KeyPushBuffSet();

			if(tkval == keyDOWN)	
		 	{ 
				if (SetMode)
				{
					if(--TempValue < Min)TempValue = Min;
					DisplayFlag = TRUE; 
				}	
				else
				{
					if (++SelectMenu > MenuMaxBuff) SelectMenu = 0;
				}
			}
			else if(tkval == keyUP) 
			{
				if(SetMode)
				{
					if(++TempValue > Max)TempValue = Max;
					DisplayFlag = TRUE; 
				}
				else
				{
					if(--SelectMenu < 0) SelectMenu = MenuMaxBuff; 
				}
			}

			else if(tkval == keyENTR)
			{
				if(SetMode)
				{
					switch(SelectMenu)
					{
						case MenuLte26_M_StsFwdAtt:
						{
							INT8S tmp = TempValue;
							if (IROSetCtrlData(ControlQue, Aid_FwdOutAttn_Lte26_20M_10M_M, (INT8U *)&tmp, 1, 0, NULL, NULL) == TRUE) LocalCtrlFunc();		//2016-05-24
							sys_sleep(500L);
						}
						break;						
					}
					SetMode = FALSE;
				}
				else
				{
					switch(SelectMenu)
					{
						case MenuLte26_M_StsFwdAtt:	
							TempValue = g_IRoSts->FwdOutAttn_Lte26_20M_10M_M;			//2016-05-24
							Max = TPLMaxAttn; Min = 0;
							SetMode = TRUE;
							DisplayFlag = TRUE; 
						break;						
					}	
				}
			}
			else if(tkval == keyMENU) {goto RINIT;}
			else if(tkval == keyESC)  {goto RINIT;}

		//////////////////////////////////////////////////////////////
			TimerRegist (TimerVFDOut, TimeVfdEscTime);
		}	

		if (SetMode)
		{
			if (DisplayFlag)
			{
				switch(SelectMenu)
				{
					case MenuLte26_M_StsFwdAtt:
						AttnDisplay(TempValue, BlinkON, 11);
					break;
				}
				DisplayFlag = FALSE;
			}
		}
		else 	// STATUS
		{
			switch(SelectMenu)
			{
				case MenuLte26_M_StsFwdPwr: 
					cLcd->Replace( (char *)MenuSelLte26_MFwdStsMSG,	0*LCDlineSIZE, 16);
					cLcd->Replace( (char *)MenuStsPwrMSG, 				1*LCDlineSIZE, 16);
					OutPwrDisplay((INT8S *)&g_IRoSts->FwdPwr_Lte26_20M_10M_M[0], BlinkOFF, 12);		//2016-05-24	
					OutPwrDisplay((INT8S *)&g_IRoSts->FwdPwr_Lte26_20M_10M_M[0], BlinkOFF, 12);		//2016-05-24
				break;
				case MenuLte26_M_StsFwdAtt: 
					cLcd->Replace( (char *)MenuSelLte26_MFwdStsMSG,	0*LCDlineSIZE, 16);
					cLcd->Replace( (char *)MenuStsAttMSG, 				1*LCDlineSIZE, 16);
					AttnDisplay(g_IRoSts->FwdOutAttn_Lte26_20M_10M_M, BlinkOFF, 11);		//2016-05-24
				break;
				case MenuLte26_M_StsFwdHiLmtAlm: 
					cLcd->Replace( (char *)MenuSelLte26_MFwdStsMSG,	0*LCDlineSIZE, 16);
					cLcd->Replace( (char *)MenuStsHiLmtAlmMSG, 			1*LCDlineSIZE, 16);
					AlmNrmDisplay(g_IRoSts->IRoAlm.FwdOutUpperLmt_Lte26_20M_10M_M, 10);		//2016-05-24
				break;
				case MenuLte26_M_StsFwdLoLmtAlm: 
					cLcd->Replace( (char *)MenuSelLte26_MFwdStsMSG,	0*LCDlineSIZE, 16);
					cLcd->Replace( (char *)MenuStsLoLmtAlmMSG, 			1*LCDlineSIZE, 16);
					AlmNrmDisplay(g_IRoSts->IRoAlm.FwdOutLowerLmt_Lte26_20M_10M_M, 10);		//2016-05-24
				break;
#ifdef NEVER	//2016-11-15
				case MenuLte26_M_StsFwdAmpAlm: 
					cLcd->Replace( (char *)MenuSelLte26_MFwdStsMSG,	0*LCDlineSIZE, 16);
					cLcd->Replace( (char *)MenuStsFwdAmpAlmMSG, 		1*LCDlineSIZE, 16);
					AlmNrmDisplay(g_IRoSts->IRoAlm.FwdAmpFail_Lte26_20M_10M_M, 10);
				break;
#endif /* NEVER */
				case MenuLte26_M_StsRvs10AmpAlm: 
					cLcd->Replace( (char *)MenuSelLte26_MRvs10StsMSG,	0*LCDlineSIZE, 16);
					cLcd->Replace( (char *)MenuStsRvsAmpAlmMSG, 		1*LCDlineSIZE, 16);
					AlmNrmDisplay(g_IRoSts->IRoAlm.RvsAmpFail_Lte26_10M_M, 10);
				break;
				case MenuLte26_M_StsRvs20AmpAlm: 
					cLcd->Replace( (char *)MenuSelLte26_MRvs20StsMSG,	0*LCDlineSIZE, 16);
					cLcd->Replace( (char *)MenuStsRvsAmpAlmMSG, 		1*LCDlineSIZE, 16);
					AlmNrmDisplay(g_IRoSts->IRoAlm.RvsAmpFail_Lte26_20M_M, 10);
				break;				
				case MenuLte26_M_StsLocal10Alm: 
					cLcd->Replace( (char *)MenuSelLte26_MRvs10StsMSG,	0*LCDlineSIZE, 16);
					cLcd->Replace( (char *)MenuStsLocalAlmMSG, 			1*LCDlineSIZE, 16);
					AlmNrmDisplay(g_IRoSts->IRoAlm.LocalFail_Lte26_10M_M, 10);
				break;
				case MenuLte26_M_StsLocal20Alm: 
					cLcd->Replace( (char *)MenuSelLte26_MRvs20StsMSG,	0*LCDlineSIZE, 16);
					cLcd->Replace( (char *)MenuStsLocalAlmMSG, 			1*LCDlineSIZE, 16);
					AlmNrmDisplay(g_IRoSts->IRoAlm.LocalFail_Lte26_20M_M, 10);
				break;
				case MenuLte26_M_StsOverPwr10Alm: 
					cLcd->Replace( (char *)MenuSelLte26_MRvs10StsMSG,	0*LCDlineSIZE, 16);
					cLcd->Replace( (char *)MenuStsOverPwrAlmMSG,		1*LCDlineSIZE, 16);
					AlmNrmDisplay(g_IRoSts->IRoAlm.RvsOverIn_Lte26_10M_M, 10);
				break;
				case MenuLte26_M_StsOverPwr20Alm: 
					cLcd->Replace( (char *)MenuSelLte26_MRvs20StsMSG,	0*LCDlineSIZE, 16);
					cLcd->Replace( (char *)MenuStsOverPwrAlmMSG,		1*LCDlineSIZE, 16);
					AlmNrmDisplay(g_IRoSts->IRoAlm.RvsOverIn_Lte26_20M_M, 10);
				break;
			}
		}
		if(g_SysSts->VfdSts.RcuDownloadFlag)DownloadDisplay();
		sys_sleep(200);
	}
	return rval;
}


INT8U Menu2G_Lte08_S_PauDisplay(void)
{
	INT8U SetMode = FALSE;
	INT8U DisplayFlag = FALSE; 

	INT32S Max = 0, Min = 0;
	INT32S TempValue = 0;
	INT32S MenuMaxBuff = 0;
	INT8U rval = 0;
	INT8S SelectMenu = 0;
	//INT8U isitbackup = 0;
	
	Key5BufferClear();	
	InitKeyVal();

	MenuMaxBuff = Menu2G_Lte08_S_PauLinkAlm;

	while( THREAD_KILL_OFF == s_is_kill_Thread )
	{
	    if ( g_SysSts->VfdSts.InitDisplayFlag ) goto RINIT;
		if(TimeOverCheck(TimerVFDOut) || !DoorVfdCheck())
		{
			rval = TRUE;
RINIT:
			InitKeyVal();
			g_SysSts->VfdSts.FirstPrintf = 0;
			g_SysSts->VfdSts.IntINCKey = 1;
			g_SysSts->VfdSts.InitDisplayFlag = FALSE;
			return rval; 		//ESC while
		}
		if(IsKey5Pushed(1))
		{
			INT8U tkval = ReadKey5Buffer();

			KeyPushBuffSet();

			if(tkval == keyDOWN)	
		 	{ 
				if (SetMode)
				{
					if(--TempValue < Min)TempValue = Min;
					DisplayFlag = TRUE; 
				}	
				else
				{
					if (++SelectMenu > MenuMaxBuff) SelectMenu = 0;
				}
			}
			else if(tkval == keyUP) 
			{
				if(SetMode)
				{
					if(++TempValue > Max)TempValue = Max;
					DisplayFlag = TRUE; 
				}
				else
				{
					if(--SelectMenu < 0) SelectMenu = MenuMaxBuff; 
				}
			}

			else if(tkval == keyENTR)
			{
				if(SetMode)
				{
					switch(SelectMenu)
					{
						case Menu2G_Lte08_S_PauAmpUse_2G:
						{
							INT8S tmp = TempValue;
							if (IROSetCtrlData(ControlQue, Aid_CdmaUse, (INT8U *)&tmp, 1, 0, NULL, NULL) == TRUE) LocalCtrlFunc();
						}
						break;							
						case Menu2G_Lte08_S_PauAmpUse_Lte:
						{
							INT8S tmp = TempValue;
							if (IROSetCtrlData(ControlQue, Aid_Lte08SisoUse, (INT8U *)&tmp, 1, 0, NULL, NULL) == TRUE) LocalCtrlFunc();
						}
						break;		
						case Menu2G_Lte08_S_PauAmpOnOff:
						{
							INT8S tmp = TempValue;
							if (IROSetCtrlData(ControlQue, Aid_FwdAmpOnOff_2G_Lte08_S, (INT8U *)&tmp, 1, 0, NULL, NULL) == TRUE) LocalCtrlFunc();
							sys_sleep(500L);
						}
						break;		
					}
					SetMode = FALSE;
					
				}
				else
				{
					switch(SelectMenu)
					{
						case Menu2G_Lte08_S_PauAmpUse_2G:	
							TempValue = g_IRoSts->CdmaUse;
							Max = _USE; Min = _UNUSE;
							SetMode = TRUE;
							DisplayFlag = TRUE; 
						break;		
						case Menu2G_Lte08_S_PauAmpUse_Lte:	
							TempValue = g_IRoSts->Lte08SisoUse;
							Max = _USE; Min = _UNUSE;
							SetMode = TRUE;
							DisplayFlag = TRUE; 
						break;						
						case Menu2G_Lte08_S_PauAmpOnOff:
							TempValue = g_IRoSts->IRoAlm.FwdAmpOnOff_2G_Lte08_S;
							Max = DISABLE; Min = ENABLE;
							SetMode = TRUE;
							DisplayFlag = TRUE; 
						break;						
					}	
				}
			}
			else if(tkval == keyMENU) {goto RINIT;}
			else if(tkval == keyESC)  {goto RINIT;}

		//////////////////////////////////////////////////////////////
			TimerRegist (TimerVFDOut, TimeVfdEscTime);
		}	
#if 0

		if ((g_IRoSts->WcdmaUse == _USE) || (g_IRoSts->Lte21SisoUse == _USE))
		{
			MenuMaxBuff = Menu2G_Lte08_S_PauLinkAlm;
		}
		else
		{
			MenuMaxBuff = Menu2G_Lte08_S_PauAmpUse_Lte;
		}
#endif

		

		if (SetMode)
		{
			if (DisplayFlag)
			{
				switch(SelectMenu)
				{
					case Menu2G_Lte08_S_PauAmpUse_2G:
						UseDisplay(TempValue, BlinkON, 7);
					break;
					case Menu2G_Lte08_S_PauAmpUse_Lte:
						UseDisplay(TempValue, BlinkON, 7);
					break;
					case Menu2G_Lte08_S_PauAmpOnOff:
						OnOffDisplay(TempValue, BlinkON, 11);
					break;
				}
				DisplayFlag = FALSE;
			}
		}
		else 	// STATUS
		{
			cLcd->Replace( (char *)MenuSel2G_Lte08_S_PauMSG,	0*LCDlineSIZE, 16);
			switch(SelectMenu)
			{
				case Menu2G_Lte08_S_PauAmpUse_2G: 
					cLcd->Replace( (char *)MenuPauAmpUse_2GMSG, 	1*LCDlineSIZE, 16);
					UseDisplay(g_IRoSts->CdmaUse, BlinkOFF, 7);
				break;
				case Menu2G_Lte08_S_PauAmpUse_Lte: 
					cLcd->Replace( (char *)MenuPauAmpUse_LteMSG, 	1*LCDlineSIZE, 16);
					UseDisplay(g_IRoSts->Lte08SisoUse, BlinkOFF, 7);
				break;
				case Menu2G_Lte08_S_PauAmpOnOff:
					cLcd->Replace( (char *)MenuPauAmpOnOffMSG, 		1*LCDlineSIZE, 16);
					OnOffDisplay(g_IRoSts->IRoAlm.FwdAmpOnOff_2G_Lte08_S, BlinkOFF, 11);
				break;
				case Menu2G_Lte08_S_PauOverPwrAlm: 
					cLcd->Replace( (char *)MenuPauOverPwrAlmMSG, 	1*LCDlineSIZE, 16);
					AlmNrmDisplay(g_IRoSts->IRoAlm.FwdAmpOvrPwrFail_2G_Lte08_S, 10);
				break;
				case Menu2G_Lte08_S_PauHighTempAlm: 
					cLcd->Replace( (char *)MenuPauHighTempAlmMSG, 	1*LCDlineSIZE, 16);
					AlmNrmDisplay(g_IRoSts->IRoAlm.FwdAmpHighTempFail_2G_Lte08_S, 10);
				break;
				case Menu2G_Lte08_S_PauVswrAlm: 
					cLcd->Replace( (char *)MenuPauVswrAlmMSG, 		1*LCDlineSIZE, 16);
					AlmNrmDisplay(g_IRoSts->IRoAlm.FwdAmpVSWRFail_2G_Lte08_S, 10);
				break;
				case Menu2G_Lte08_S_PauDeviceAlm: 
					cLcd->Replace( (char *)MenuPauDeviceAlmMSG, 	1*LCDlineSIZE, 16);
					AlmNrmDisplay(g_IRoSts->IRoAlm.FwdAmpDeviceFail_2G_Lte08_S, 10);
				break;
				case Menu2G_Lte08_S_PauDcAlm: 
					cLcd->Replace( (char *)MenuPauDcAlmMSG, 		1*LCDlineSIZE, 16);
					AlmNrmDisplay(g_IRoSts->IRoAlm.FwdAmpDCFail_2G_Lte08_S, 10);
				break;
				case Menu2G_Lte08_S_PauLinkAlm: 
					cLcd->Replace( (char *)MenuPauLinkAlmMSG, 		1*LCDlineSIZE, 16);
					AlmNrmDisplay(g_IRoSts->IRoAlm.FwdAmpLinkFail_2G_Lte08_S, 10);
				break;
			}
		}
		if(g_SysSts->VfdSts.RcuDownloadFlag)DownloadDisplay();
		sys_sleep(200);
	}
	return rval;
}


INT8U MenuLte08_M_PauDisplay(void)
{
	INT8U SetMode = FALSE;
	INT8U DisplayFlag = FALSE; 

	INT32S Max = 0, Min = 0;
	INT32S TempValue = 0;
	INT32S MenuMaxBuff = 0;
	INT8U rval = 0;
	INT8S SelectMenu = 0;
	//INT8U isitbackup = 0;
	
	Key5BufferClear();	
	InitKeyVal();

	MenuMaxBuff = MenuLte08_M_PauLinkAlm;

	while( THREAD_KILL_OFF == s_is_kill_Thread )
	{
	    if ( g_SysSts->VfdSts.InitDisplayFlag ) goto RINIT;
		if(TimeOverCheck(TimerVFDOut) || !DoorVfdCheck())
		{
			rval = TRUE;
RINIT:
			InitKeyVal();
			g_SysSts->VfdSts.FirstPrintf = 0;
			g_SysSts->VfdSts.IntINCKey = 1;
			g_SysSts->VfdSts.InitDisplayFlag = FALSE;
			return rval; 		//ESC while
		}
		if(IsKey5Pushed(1))
		{
			INT8U tkval = ReadKey5Buffer();

			KeyPushBuffSet();

			if(tkval == keyDOWN)	
		 	{ 
				if (SetMode)
				{
					if(--TempValue < Min)TempValue = Min;
					DisplayFlag = TRUE; 
				}	
				else
				{
					if (++SelectMenu > MenuMaxBuff) SelectMenu = 0;
				}
			}
			else if(tkval == keyUP) 
			{
				if(SetMode)
				{
					if(++TempValue > Max)TempValue = Max;
					DisplayFlag = TRUE; 
				}
				else
				{
					if(--SelectMenu < 0) SelectMenu = MenuMaxBuff; 
				}
			}

			else if(tkval == keyENTR)
			{
				if(SetMode)
				{
					switch(SelectMenu)
					{
						case MenuLte08_M_PauAmpUse:
						{
							INT8S tmp = TempValue;
							if (IROSetCtrlData(ControlQue, Aid_Lte08MimoUse, (INT8U *)&tmp, 1, 0, NULL, NULL) == TRUE) LocalCtrlFunc();
						}
						break;		
						case MenuLte08_M_PauAmpOnOff:
						{
							INT8S tmp = TempValue;
							if (IROSetCtrlData(ControlQue, Aid_FwdAmpOnOff_Lte08_M, (INT8U *)&tmp, 1, 0, NULL, NULL) == TRUE) LocalCtrlFunc();
							sys_sleep(500L);
						}
						break;		
					}
					SetMode = FALSE;
					
				}
				else
				{
					switch(SelectMenu)
					{
						case MenuLte08_M_PauAmpUse:	
							TempValue = g_IRoSts->Lte08MimoUse;
							Max = _USE; Min = _UNUSE;
							SetMode = TRUE;
							DisplayFlag = TRUE; 
						break;						
						case MenuLte08_M_PauAmpOnOff:
							TempValue = g_IRoSts->IRoAlm.FwdAmpOnOff_Lte08_M;
							Max = DISABLE; Min = ENABLE;
							SetMode = TRUE;
							DisplayFlag = TRUE; 
						break;						
					}	
				}
			}
			else if(tkval == keyMENU) {goto RINIT;}
			else if(tkval == keyESC)  {goto RINIT;}

		//////////////////////////////////////////////////////////////
			TimerRegist (TimerVFDOut, TimeVfdEscTime);
		}	

		if (SetMode)
		{
			if (DisplayFlag)
			{
				switch(SelectMenu)
				{
					case MenuLte08_M_PauAmpUse:
						UseDisplay(TempValue, BlinkON, 7);
					break;
					case MenuLte08_M_PauAmpOnOff:
						OnOffDisplay(TempValue, BlinkON, 11);
					break;
				}
				DisplayFlag = FALSE;
			}
		}
		else 	// STATUS
		{
			cLcd->Replace( (char *)MenuSelLte08_M_PauMSG,	0*LCDlineSIZE, 16);
			switch(SelectMenu)
			{
				case MenuLte08_M_PauAmpUse: 
					cLcd->Replace( (char *)MenuPauAmpUseMSG, 		1*LCDlineSIZE, 16);
					UseDisplay(g_IRoSts->Lte08MimoUse, BlinkOFF, 7);
				break;
				case MenuLte08_M_PauAmpOnOff:
					cLcd->Replace( (char *)MenuPauAmpOnOffMSG, 		1*LCDlineSIZE, 16);
					OnOffDisplay(g_IRoSts->IRoAlm.FwdAmpOnOff_Lte08_M, BlinkOFF, 11);
				break;
				case MenuLte08_M_PauOverPwrAlm: 
					cLcd->Replace( (char *)MenuPauOverPwrAlmMSG, 	1*LCDlineSIZE, 16);
					AlmNrmDisplay(g_IRoSts->IRoAlm.FwdAmpOvrPwrFail_Lte08_M, 10);
				break;
				case MenuLte08_M_PauHighTempAlm: 
					cLcd->Replace( (char *)MenuPauHighTempAlmMSG, 	1*LCDlineSIZE, 16);
					AlmNrmDisplay(g_IRoSts->IRoAlm.FwdAmpHighTempFail_Lte08_M, 10);
				break;
				case MenuLte08_M_PauVswrAlm: 
					cLcd->Replace( (char *)MenuPauVswrAlmMSG, 		1*LCDlineSIZE, 16);
					AlmNrmDisplay(g_IRoSts->IRoAlm.FwdAmpVSWRFail_Lte08_M, 10);
				break;
				case MenuLte08_M_PauDeviceAlm: 
					cLcd->Replace( (char *)MenuPauDeviceAlmMSG, 	1*LCDlineSIZE, 16);
					AlmNrmDisplay(g_IRoSts->IRoAlm.FwdAmpDeviceFail_Lte08_M, 10);
				break;
				case MenuLte08_M_PauDcAlm: 
					cLcd->Replace( (char *)MenuPauDcAlmMSG, 		1*LCDlineSIZE, 16);
					AlmNrmDisplay(g_IRoSts->IRoAlm.FwdAmpDCFail_Lte08_M, 10);
				break;
				case MenuLte08_M_PauLinkAlm: 
					cLcd->Replace( (char *)MenuPauLinkAlmMSG, 		1*LCDlineSIZE, 16);
					AlmNrmDisplay(g_IRoSts->IRoAlm.FwdAmpLinkFail_Lte08_M, 10);
				break;
			}
		}
		if(g_SysSts->VfdSts.RcuDownloadFlag)DownloadDisplay();
		sys_sleep(200);
	}
	return rval;
}


INT8U MenuLte18_S_PauDisplay(void)
{
	INT8U SetMode = FALSE;
	INT8U DisplayFlag = FALSE; 

	INT32S Max = 0, Min = 0;
	INT32S TempValue = 0;
	INT32S MenuMaxBuff = 0;
	INT8U rval = 0;
	INT8S SelectMenu = 0;
	//INT8U isitbackup = 0;
	
	Key5BufferClear();	
	InitKeyVal();

	MenuMaxBuff = MenuLte18_S_PauLinkAlm;

	while( THREAD_KILL_OFF == s_is_kill_Thread )
	{
	    if ( g_SysSts->VfdSts.InitDisplayFlag ) goto RINIT;
		if(TimeOverCheck(TimerVFDOut) || !DoorVfdCheck())
		{
			rval = TRUE;
RINIT:
			InitKeyVal();
			g_SysSts->VfdSts.FirstPrintf = 0;
			g_SysSts->VfdSts.IntINCKey = 1;
			g_SysSts->VfdSts.InitDisplayFlag = FALSE;
			return rval; 		//ESC while
		}
		if(IsKey5Pushed(1))
		{
			INT8U tkval = ReadKey5Buffer();

			KeyPushBuffSet();

			if(tkval == keyDOWN)	
		 	{ 
				if (SetMode)
				{
					if(--TempValue < Min)TempValue = Min;
					DisplayFlag = TRUE; 
				}	
				else
				{
					if (++SelectMenu > MenuMaxBuff) SelectMenu = 0;
				}
			}
			else if(tkval == keyUP) 
			{
				if(SetMode)
				{
					if(++TempValue > Max)TempValue = Max;
					DisplayFlag = TRUE; 
				}
				else
				{
					if(--SelectMenu < 0) SelectMenu = MenuMaxBuff; 
				}
			}

			else if(tkval == keyENTR)
			{
				if(SetMode)
				{
					switch(SelectMenu)
					{
						case MenuLte18_S_PauAmpUse_Lte:
						{
							INT8S tmp = TempValue;
							if (IROSetCtrlData(ControlQue, Aid_Lte18SisoUse, (INT8U *)&tmp, 1, 0, NULL, NULL) == TRUE) LocalCtrlFunc();
						}
						break;		
						case MenuLte18_S_PauAmpOnOff:
						{
							INT8S tmp = TempValue;
							if (IROSetCtrlData(ControlQue, Aid_FwdAmpOnOff_Lte18_S, (INT8U *)&tmp, 1, 0, NULL, NULL) == TRUE) LocalCtrlFunc();
							sys_sleep(500L);
						}
						break;		
					}
					SetMode = FALSE;
					
				}
				else
				{
					switch(SelectMenu)
					{
						case MenuLte18_S_PauAmpUse_Lte:	
							TempValue = g_IRoSts->Lte18SisoUse;
							Max = _USE; Min = _UNUSE;
							SetMode = TRUE;
							DisplayFlag = TRUE; 
						break;						
						case MenuLte18_S_PauAmpOnOff:
							TempValue = g_IRoSts->IRoAlm.FwdAmpOnOff_Lte18_S;
							Max = DISABLE; Min = ENABLE;
							SetMode = TRUE;
							DisplayFlag = TRUE; 
						break;						
					}	
				}
			}
			else if(tkval == keyMENU) {goto RINIT;}
			else if(tkval == keyESC)  {goto RINIT;}

		//////////////////////////////////////////////////////////////
			TimerRegist (TimerVFDOut, TimeVfdEscTime);
		}	
#if 0

		if ((g_IRoSts->WcdmaUse == _USE) || (g_IRoSts->Lte21SisoUse == _USE))
		{
			MenuMaxBuff = MenuLte18_S_PauLinkAlm;
		}
		else
		{
			MenuMaxBuff = MenuLte18_S_PauAmpUse_Lte;
		}
#endif

		

		if (SetMode)
		{
			if (DisplayFlag)
			{
				switch(SelectMenu)
				{
					case MenuLte18_S_PauAmpUse_Lte:
						UseDisplay(TempValue, BlinkON, 7);
					break;
					case MenuLte18_S_PauAmpOnOff:
						OnOffDisplay(TempValue, BlinkON, 11);
					break;
				}
				DisplayFlag = FALSE;
			}
		}
		else 	// STATUS
		{
			cLcd->Replace( (char *)MenuSelLte18_S_PauMSG,	0*LCDlineSIZE, 16);
			switch(SelectMenu)
			{
				case MenuLte18_S_PauAmpUse_Lte: 
					cLcd->Replace( (char *)MenuPauAmpUse_LteMSG, 	1*LCDlineSIZE, 16);
					UseDisplay(g_IRoSts->Lte18SisoUse, BlinkOFF, 7);
				break;
				case MenuLte18_S_PauAmpOnOff:
					cLcd->Replace( (char *)MenuPauAmpOnOffMSG, 		1*LCDlineSIZE, 16);
					OnOffDisplay(g_IRoSts->IRoAlm.FwdAmpOnOff_Lte18_S, BlinkOFF, 11);
				break;
				case MenuLte18_S_PauOverPwrAlm: 
					cLcd->Replace( (char *)MenuPauOverPwrAlmMSG, 	1*LCDlineSIZE, 16);
					AlmNrmDisplay(g_IRoSts->IRoAlm.FwdAmpOvrPwrFail_Lte18_S, 10);
				break;
				case MenuLte18_S_PauHighTempAlm: 
					cLcd->Replace( (char *)MenuPauHighTempAlmMSG, 	1*LCDlineSIZE, 16);
					AlmNrmDisplay(g_IRoSts->IRoAlm.FwdAmpHighTempFail_Lte18_S, 10);
				break;
				case MenuLte18_S_PauVswrAlm: 
					cLcd->Replace( (char *)MenuPauVswrAlmMSG, 		1*LCDlineSIZE, 16);
					AlmNrmDisplay(g_IRoSts->IRoAlm.FwdAmpVSWRFail_Lte18_S, 10);
				break;
				case MenuLte18_S_PauDeviceAlm: 
					cLcd->Replace( (char *)MenuPauDeviceAlmMSG, 	1*LCDlineSIZE, 16);
					AlmNrmDisplay(g_IRoSts->IRoAlm.FwdAmpDeviceFail_Lte18_S, 10);
				break;
				case MenuLte18_S_PauDcAlm: 
					cLcd->Replace( (char *)MenuPauDcAlmMSG, 		1*LCDlineSIZE, 16);
					AlmNrmDisplay(g_IRoSts->IRoAlm.FwdAmpDCFail_Lte18_S, 10);
				break;
				case MenuLte18_S_PauLinkAlm: 
					cLcd->Replace( (char *)MenuPauLinkAlmMSG, 		1*LCDlineSIZE, 16);
					AlmNrmDisplay(g_IRoSts->IRoAlm.FwdAmpLinkFail_Lte18_S, 10);
				break;
			}
		}
		if(g_SysSts->VfdSts.RcuDownloadFlag)DownloadDisplay();
		sys_sleep(200);
	}
	return rval;
}


INT8U MenuLte18_M_PauDisplay(void)
{
	INT8U SetMode = FALSE;
	INT8U DisplayFlag = FALSE; 

	INT32S Max = 0, Min = 0;
	INT32S TempValue = 0;
	INT32S MenuMaxBuff = 0;
	INT8U rval = 0;
	INT8S SelectMenu = 0;
	//INT8U isitbackup = 0;
	
	Key5BufferClear();	
	InitKeyVal();

	MenuMaxBuff = MenuLte18_M_PauLinkAlm;

	while( THREAD_KILL_OFF == s_is_kill_Thread )
	{
	    if ( g_SysSts->VfdSts.InitDisplayFlag ) goto RINIT;
		if(TimeOverCheck(TimerVFDOut) || !DoorVfdCheck())
		{
			rval = TRUE;
RINIT:
			InitKeyVal();
			g_SysSts->VfdSts.FirstPrintf = 0;
			g_SysSts->VfdSts.IntINCKey = 1;
			g_SysSts->VfdSts.InitDisplayFlag = FALSE;
			return rval; 		//ESC while
		}
		if(IsKey5Pushed(1))
		{
			INT8U tkval = ReadKey5Buffer();

			KeyPushBuffSet();

			if(tkval == keyDOWN)	
		 	{ 
				if (SetMode)
				{
					if(--TempValue < Min)TempValue = Min;
					DisplayFlag = TRUE; 
				}	
				else
				{
					if (++SelectMenu > MenuMaxBuff) SelectMenu = 0;
				}
			}
			else if(tkval == keyUP) 
			{
				if(SetMode)
				{
					if(++TempValue > Max)TempValue = Max;
					DisplayFlag = TRUE; 
				}
				else
				{
					if(--SelectMenu < 0) SelectMenu = MenuMaxBuff; 
				}
			}

			else if(tkval == keyENTR)
			{
				if(SetMode)
				{
					switch(SelectMenu)
					{
						case MenuLte18_M_PauAmpUse:
						{
							INT8S tmp = TempValue;
							if (IROSetCtrlData(ControlQue, Aid_Lte18MimoUse, (INT8U *)&tmp, 1, 0, NULL, NULL) == TRUE) LocalCtrlFunc();
						}
						break;		
						case MenuLte18_M_PauAmpOnOff:
						{
							INT8S tmp = TempValue;
							if (IROSetCtrlData(ControlQue, Aid_FwdAmpOnOff_Lte18_M, (INT8U *)&tmp, 1, 0, NULL, NULL) == TRUE) LocalCtrlFunc();
							sys_sleep(500L);
						}
						break;		
					}
					SetMode = FALSE;
					
				}
				else
				{
					switch(SelectMenu)
					{
						case MenuLte18_M_PauAmpUse:	
							TempValue = g_IRoSts->Lte18MimoUse;
							Max = _USE; Min = _UNUSE;
							SetMode = TRUE;
							DisplayFlag = TRUE; 
						break;						
						case MenuLte18_M_PauAmpOnOff:
							TempValue = g_IRoSts->IRoAlm.FwdAmpOnOff_Lte18_M;
							Max = DISABLE; Min = ENABLE;
							SetMode = TRUE;
							DisplayFlag = TRUE; 
						break;						
					}	
				}
			}
			else if(tkval == keyMENU) {goto RINIT;}
			else if(tkval == keyESC)  {goto RINIT;}

		//////////////////////////////////////////////////////////////
			TimerRegist (TimerVFDOut, TimeVfdEscTime);
		}	

		if (SetMode)
		{
			if (DisplayFlag)
			{
				switch(SelectMenu)
				{
					case MenuLte18_M_PauAmpUse:
						UseDisplay(TempValue, BlinkON, 7);
					break;
					case MenuLte18_M_PauAmpOnOff:
						OnOffDisplay(TempValue, BlinkON, 11);
					break;
				}
				DisplayFlag = FALSE;
			}
		}
		else 	// STATUS
		{
			cLcd->Replace( (char *)MenuSelLte18_M_PauMSG,	0*LCDlineSIZE, 16);
			switch(SelectMenu)
			{
				case MenuLte18_M_PauAmpUse: 
					cLcd->Replace( (char *)MenuPauAmpUseMSG, 		1*LCDlineSIZE, 16);
					UseDisplay(g_IRoSts->Lte18MimoUse, BlinkOFF, 7);
				break;
				case MenuLte18_M_PauAmpOnOff:
					cLcd->Replace( (char *)MenuPauAmpOnOffMSG, 		1*LCDlineSIZE, 16);
					OnOffDisplay(g_IRoSts->IRoAlm.FwdAmpOnOff_Lte18_M, BlinkOFF, 11);
				break;
				case MenuLte18_M_PauOverPwrAlm: 
					cLcd->Replace( (char *)MenuPauOverPwrAlmMSG, 	1*LCDlineSIZE, 16);
					AlmNrmDisplay(g_IRoSts->IRoAlm.FwdAmpOvrPwrFail_Lte18_M, 10);
				break;
				case MenuLte18_M_PauHighTempAlm: 
					cLcd->Replace( (char *)MenuPauHighTempAlmMSG, 	1*LCDlineSIZE, 16);
					AlmNrmDisplay(g_IRoSts->IRoAlm.FwdAmpHighTempFail_Lte18_M, 10);
				break;
				case MenuLte18_M_PauVswrAlm: 
					cLcd->Replace( (char *)MenuPauVswrAlmMSG, 		1*LCDlineSIZE, 16);
					AlmNrmDisplay(g_IRoSts->IRoAlm.FwdAmpVSWRFail_Lte18_M, 10);
				break;
				case MenuLte18_M_PauDeviceAlm: 
					cLcd->Replace( (char *)MenuPauDeviceAlmMSG, 	1*LCDlineSIZE, 16);
					AlmNrmDisplay(g_IRoSts->IRoAlm.FwdAmpDeviceFail_Lte18_M, 10);
				break;
				case MenuLte18_M_PauDcAlm: 
					cLcd->Replace( (char *)MenuPauDcAlmMSG, 		1*LCDlineSIZE, 16);
					AlmNrmDisplay(g_IRoSts->IRoAlm.FwdAmpDCFail_Lte18_M, 10);
				break;
				case MenuLte18_M_PauLinkAlm: 
					cLcd->Replace( (char *)MenuPauLinkAlmMSG, 		1*LCDlineSIZE, 16);
					AlmNrmDisplay(g_IRoSts->IRoAlm.FwdAmpLinkFail_Lte18_M, 10);
				break;
			}
		}
		if(g_SysSts->VfdSts.RcuDownloadFlag)DownloadDisplay();
		sys_sleep(200);
	}
	return rval;
}


INT8U MenuWLte21_S_PauDisplay(void)
{
	INT8U SetMode = FALSE;
	INT8U DisplayFlag = FALSE; 

	INT32S Max = 0, Min = 0;
	INT32S TempValue = 0;
	INT32S MenuMaxBuff = 0;
	INT8U rval = 0;
	INT8S SelectMenu = 0;
	//INT8U isitbackup = 0;
	
	Key5BufferClear();	
	InitKeyVal();

	MenuMaxBuff = MenuWLte21_S_PauLinkAlm;

	while( THREAD_KILL_OFF == s_is_kill_Thread )
	{
	    if ( g_SysSts->VfdSts.InitDisplayFlag ) goto RINIT;
		if(TimeOverCheck(TimerVFDOut) || !DoorVfdCheck())
		{
			rval = TRUE;
RINIT:
			InitKeyVal();
			g_SysSts->VfdSts.FirstPrintf = 0;
			g_SysSts->VfdSts.IntINCKey = 1;
			g_SysSts->VfdSts.InitDisplayFlag = FALSE;
			return rval; 		//ESC while
		}
		if(IsKey5Pushed(1))
		{
			INT8U tkval = ReadKey5Buffer();

			KeyPushBuffSet();

			if(tkval == keyDOWN)	
		 	{ 
				if (SetMode)
				{
					if(--TempValue < Min)TempValue = Min;
					DisplayFlag = TRUE; 
				}	
				else
				{
					if (++SelectMenu > MenuMaxBuff) SelectMenu = 0;
				}
			}
			else if(tkval == keyUP) 
			{
				if(SetMode)
				{
					if(++TempValue > Max)TempValue = Max;
					DisplayFlag = TRUE; 
				}
				else
				{
					if(--SelectMenu < 0) SelectMenu = MenuMaxBuff; 
				}
			}

			else if(tkval == keyENTR)
			{
				if(SetMode)
				{
					switch(SelectMenu)
					{
						case MenuWLte21_S_PauAmpUse_3G:
						{
							INT8S tmp = TempValue;
							if (IROSetCtrlData(ControlQue, Aid_WcdmaUse, (INT8U *)&tmp, 1, 0, NULL, NULL) == TRUE) LocalCtrlFunc();
						}
						break;							
						case MenuWLte21_S_PauAmpUse_Lte:
						{
							INT8S tmp = TempValue;
							if (IROSetCtrlData(ControlQue, Aid_Lte21SisoUse, (INT8U *)&tmp, 1, 0, NULL, NULL) == TRUE) LocalCtrlFunc();
						}
						break;		
						case MenuWLte21_S_PauAmpOnOff:
						{
							INT8S tmp = TempValue;
							if (IROSetCtrlData(ControlQue, Aid_FwdAmpOnOff_WLte21_S, (INT8U *)&tmp, 1, 0, NULL, NULL) == TRUE) LocalCtrlFunc();
							sys_sleep(500L);
						}
						break;		
					}
					SetMode = FALSE;
					
				}
				else
				{
					switch(SelectMenu)
					{
						case MenuWLte21_S_PauAmpUse_3G:	
							TempValue = g_IRoSts->WcdmaUse;
							Max = _USE; Min = _UNUSE;
							SetMode = TRUE;
							DisplayFlag = TRUE; 
						break;		
						case MenuWLte21_S_PauAmpUse_Lte:	
							TempValue = g_IRoSts->Lte21SisoUse;
							Max = _USE; Min = _UNUSE;
							SetMode = TRUE;
							DisplayFlag = TRUE; 
						break;						
						case MenuWLte21_S_PauAmpOnOff:
							TempValue = g_IRoSts->IRoAlm.FwdAmpOnOff_WLte21_S;
							Max = DISABLE; Min = ENABLE;
							SetMode = TRUE;
							DisplayFlag = TRUE; 
						break;						
					}	
				}
			}
			else if(tkval == keyMENU) {goto RINIT;}
			else if(tkval == keyESC)  {goto RINIT;}

		//////////////////////////////////////////////////////////////
			TimerRegist (TimerVFDOut, TimeVfdEscTime);
		}	
#if 0

		if ((g_IRoSts->WcdmaUse == _USE) || (g_IRoSts->Lte21SisoUse == _USE))
		{
			MenuMaxBuff = MenuWLte21_S_PauLinkAlm;
		}
		else
		{
			MenuMaxBuff = MenuWLte21_S_PauAmpUse_Lte;
		}
#endif

		

		if (SetMode)
		{
			if (DisplayFlag)
			{
				switch(SelectMenu)
				{
					case MenuWLte21_S_PauAmpUse_3G:
						UseDisplay(TempValue, BlinkON, 7);
					break;
					case MenuWLte21_S_PauAmpUse_Lte:
						UseDisplay(TempValue, BlinkON, 7);
					break;
					case MenuWLte21_S_PauAmpOnOff:
						OnOffDisplay(TempValue, BlinkON, 11);
					break;
				}
				DisplayFlag = FALSE;
			}
		}
		else 	// STATUS
		{
			cLcd->Replace( (char *)MenuSelWLte21_S_PauMSG,	0*LCDlineSIZE, 16);
			switch(SelectMenu)
			{
				case MenuWLte21_S_PauAmpUse_3G: 
					cLcd->Replace( (char *)MenuPauAmpUse_3GMSG, 	1*LCDlineSIZE, 16);
					UseDisplay(g_IRoSts->WcdmaUse, BlinkOFF, 7);
				break;
				case MenuWLte21_S_PauAmpUse_Lte: 
					cLcd->Replace( (char *)MenuPauAmpUse_LteMSG, 	1*LCDlineSIZE, 16);
					UseDisplay(g_IRoSts->Lte21SisoUse, BlinkOFF, 7);
				break;
				case MenuWLte21_S_PauAmpOnOff:
					cLcd->Replace( (char *)MenuPauAmpOnOffMSG, 		1*LCDlineSIZE, 16);
					OnOffDisplay(g_IRoSts->IRoAlm.FwdAmpOnOff_WLte21_S, BlinkOFF, 11);
				break;
				case MenuWLte21_S_PauOverPwrAlm: 
					cLcd->Replace( (char *)MenuPauOverPwrAlmMSG, 	1*LCDlineSIZE, 16);
					AlmNrmDisplay(g_IRoSts->IRoAlm.FwdAmpOvrPwrFail_WLte21_S, 10);
				break;
				case MenuWLte21_S_PauHighTempAlm: 
					cLcd->Replace( (char *)MenuPauHighTempAlmMSG, 	1*LCDlineSIZE, 16);
					AlmNrmDisplay(g_IRoSts->IRoAlm.FwdAmpHighTempFail_WLte21_S, 10);
				break;
				case MenuWLte21_S_PauVswrAlm: 
					cLcd->Replace( (char *)MenuPauVswrAlmMSG, 		1*LCDlineSIZE, 16);
					AlmNrmDisplay(g_IRoSts->IRoAlm.FwdAmpVSWRFail_WLte21_S, 10);
				break;
				case MenuWLte21_S_PauDeviceAlm: 
					cLcd->Replace( (char *)MenuPauDeviceAlmMSG, 	1*LCDlineSIZE, 16);
					AlmNrmDisplay(g_IRoSts->IRoAlm.FwdAmpDeviceFail_WLte21_S, 10);
				break;
				case MenuWLte21_S_PauDcAlm: 
					cLcd->Replace( (char *)MenuPauDcAlmMSG, 		1*LCDlineSIZE, 16);
					AlmNrmDisplay(g_IRoSts->IRoAlm.FwdAmpDCFail_WLte21_S, 10);
				break;
				case MenuWLte21_S_PauLinkAlm: 
					cLcd->Replace( (char *)MenuPauLinkAlmMSG, 		1*LCDlineSIZE, 16);
					AlmNrmDisplay(g_IRoSts->IRoAlm.FwdAmpLinkFail_WLte21_S, 10);
				break;
			}
		}
		if(g_SysSts->VfdSts.RcuDownloadFlag)DownloadDisplay();
		sys_sleep(200);
	}
	return rval;
}


INT8U MenuWLte21_M_PauDisplay(void)
{
	INT8U SetMode = FALSE;
	INT8U DisplayFlag = FALSE; 

	INT32S Max = 0, Min = 0;
	INT32S TempValue = 0;
	INT32S MenuMaxBuff = 0;
	INT8U rval = 0;
	INT8S SelectMenu = 0;
	//INT8U isitbackup = 0;
	
	Key5BufferClear();	
	InitKeyVal();

	MenuMaxBuff = MenuWLte21_M_PauLinkAlm;

	while( THREAD_KILL_OFF == s_is_kill_Thread )
	{
	    if ( g_SysSts->VfdSts.InitDisplayFlag ) goto RINIT;
		if(TimeOverCheck(TimerVFDOut) || !DoorVfdCheck())
		{
			rval = TRUE;
RINIT:
			InitKeyVal();
			g_SysSts->VfdSts.FirstPrintf = 0;
			g_SysSts->VfdSts.IntINCKey = 1;
			g_SysSts->VfdSts.InitDisplayFlag = FALSE;
			return rval; 		//ESC while
		}
		if(IsKey5Pushed(1))
		{
			INT8U tkval = ReadKey5Buffer();

			KeyPushBuffSet();

			if(tkval == keyDOWN)	
		 	{ 
				if (SetMode)
				{
					if(--TempValue < Min)TempValue = Min;
					DisplayFlag = TRUE; 
				}	
				else
				{
					if (++SelectMenu > MenuMaxBuff) SelectMenu = 0;
				}
			}
			else if(tkval == keyUP) 
			{
				if(SetMode)
				{
					if(++TempValue > Max)TempValue = Max;
					DisplayFlag = TRUE; 
				}
				else
				{
					if(--SelectMenu < 0) SelectMenu = MenuMaxBuff; 
				}
			}

			else if(tkval == keyENTR)
			{
				if(SetMode)
				{
					switch(SelectMenu)
					{
						case MenuWLte21_M_PauAmpUse:
						{
							INT8S tmp = TempValue;
							if (IROSetCtrlData(ControlQue, Aid_Lte21MimoUse, (INT8U *)&tmp, 1, 0, NULL, NULL) == TRUE) LocalCtrlFunc();
						}
						break;		
						case MenuWLte21_M_PauAmpOnOff:
						{
							INT8S tmp = TempValue;
							if (IROSetCtrlData(ControlQue, Aid_FwdAmpOnOff_WLte21_M, (INT8U *)&tmp, 1, 0, NULL, NULL) == TRUE) LocalCtrlFunc();
							sys_sleep(500L);
						}
						break;		
					}
					SetMode = FALSE;
					
				}
				else
				{
					switch(SelectMenu)
					{
						case MenuWLte21_M_PauAmpUse:	
							TempValue = g_IRoSts->Lte21MimoUse;
							Max = _USE; Min = _UNUSE;
							SetMode = TRUE;
							DisplayFlag = TRUE; 
						break;						
						case MenuWLte21_M_PauAmpOnOff:
							TempValue = g_IRoSts->IRoAlm.FwdAmpOnOff_WLte21_M;
							Max = DISABLE; Min = ENABLE;
							SetMode = TRUE;
							DisplayFlag = TRUE; 
						break;						
					}	
				}
			}
			else if(tkval == keyMENU) {goto RINIT;}
			else if(tkval == keyESC)  {goto RINIT;}

		//////////////////////////////////////////////////////////////
			TimerRegist (TimerVFDOut, TimeVfdEscTime);
		}	

		if (SetMode)
		{
			if (DisplayFlag)
			{
				switch(SelectMenu)
				{
					case MenuWLte21_M_PauAmpUse:
						UseDisplay(TempValue, BlinkON, 7);
					break;
					case MenuWLte21_M_PauAmpOnOff:
						OnOffDisplay(TempValue, BlinkON, 11);
					break;
				}
				DisplayFlag = FALSE;
			}
		}
		else 	// STATUS
		{
			cLcd->Replace( (char *)MenuSelWLte21_M_PauMSG,	0*LCDlineSIZE, 16);
			switch(SelectMenu)
			{
				case MenuWLte21_M_PauAmpUse: 
					cLcd->Replace( (char *)MenuPauAmpUseMSG, 		1*LCDlineSIZE, 16);
					UseDisplay(g_IRoSts->Lte21MimoUse, BlinkOFF, 7);
				break;
				case MenuWLte21_M_PauAmpOnOff:
					cLcd->Replace( (char *)MenuPauAmpOnOffMSG, 		1*LCDlineSIZE, 16);
					OnOffDisplay(g_IRoSts->IRoAlm.FwdAmpOnOff_WLte21_M, BlinkOFF, 11);
				break;
				case MenuWLte21_M_PauOverPwrAlm: 
					cLcd->Replace( (char *)MenuPauOverPwrAlmMSG, 	1*LCDlineSIZE, 16);
					AlmNrmDisplay(g_IRoSts->IRoAlm.FwdAmpOvrPwrFail_WLte21_M, 10);
				break;
				case MenuWLte21_M_PauHighTempAlm: 
					cLcd->Replace( (char *)MenuPauHighTempAlmMSG, 	1*LCDlineSIZE, 16);
					AlmNrmDisplay(g_IRoSts->IRoAlm.FwdAmpHighTempFail_WLte21_M, 10);
				break;
				case MenuWLte21_M_PauVswrAlm: 
					cLcd->Replace( (char *)MenuPauVswrAlmMSG, 		1*LCDlineSIZE, 16);
					AlmNrmDisplay(g_IRoSts->IRoAlm.FwdAmpVSWRFail_WLte21_M, 10);
				break;
				case MenuWLte21_M_PauDeviceAlm: 
					cLcd->Replace( (char *)MenuPauDeviceAlmMSG, 	1*LCDlineSIZE, 16);
					AlmNrmDisplay(g_IRoSts->IRoAlm.FwdAmpDeviceFail_WLte21_M, 10);
				break;
				case MenuWLte21_M_PauDcAlm: 
					cLcd->Replace( (char *)MenuPauDcAlmMSG, 		1*LCDlineSIZE, 16);
					AlmNrmDisplay(g_IRoSts->IRoAlm.FwdAmpDCFail_WLte21_M, 10);
				break;
				case MenuWLte21_M_PauLinkAlm: 
					cLcd->Replace( (char *)MenuPauLinkAlmMSG, 		1*LCDlineSIZE, 16);
					AlmNrmDisplay(g_IRoSts->IRoAlm.FwdAmpLinkFail_WLte21_M, 10);
				break;
			}
		}
		if(g_SysSts->VfdSts.RcuDownloadFlag)DownloadDisplay();
		sys_sleep(200);
	}
	return rval;
}

INT8U MenuLte26_S_PauDisplay(void)
{
	INT8U SetMode = FALSE;
	INT8U DisplayFlag = FALSE; 

	INT32S Max = 0, Min = 0;
	INT32S TempValue = 0;
	INT32S MenuMaxBuff = 0;
	INT8U rval = 0;
	INT8S SelectMenu = 0;
	//INT8U isitbackup = 0;
	
	Key5BufferClear();	
	InitKeyVal();

	MenuMaxBuff = MenuLte26_S_PauLinkAlm;

	while( THREAD_KILL_OFF == s_is_kill_Thread )
	{
	    if ( g_SysSts->VfdSts.InitDisplayFlag ) goto RINIT;
		if(TimeOverCheck(TimerVFDOut) || !DoorVfdCheck())
		{
			rval = TRUE;
RINIT:
			InitKeyVal();
			g_SysSts->VfdSts.FirstPrintf = 0;
			g_SysSts->VfdSts.IntINCKey = 1;
			g_SysSts->VfdSts.InitDisplayFlag = FALSE;
			return rval; 		//ESC while
		}
		if(IsKey5Pushed(1))
		{
			INT8U tkval = ReadKey5Buffer();

			KeyPushBuffSet();

			if(tkval == keyDOWN)	
		 	{ 
				if (SetMode)
				{
					if(--TempValue < Min)TempValue = Min;
					DisplayFlag = TRUE; 
				}	
				else
				{
					if (++SelectMenu > MenuMaxBuff) SelectMenu = 0;
				}
			}
			else if(tkval == keyUP) 
			{
				if(SetMode)
				{
					if(++TempValue > Max)TempValue = Max;
					DisplayFlag = TRUE; 
				}
				else
				{
					if(--SelectMenu < 0) SelectMenu = MenuMaxBuff; 
				}
			}

			else if(tkval == keyENTR)
			{
				if(SetMode)
				{
					switch(SelectMenu)
					{
						case MenuLte26_S_PauAmpUse:
						{
							INT8S tmp = TempValue;
							if (IROSetCtrlData(ControlQue, Aid_Lte26SisoUse, (INT8U *)&tmp, 1, 0, NULL, NULL) == TRUE) LocalCtrlFunc();
						}
						break;		
						case MenuLte26_S_PauAmpOnOff:
						{
							INT8S tmp = TempValue;
							if (IROSetCtrlData(ControlQue, Aid_FwdAmpOnOff_Lte26_S, (INT8U *)&tmp, 1, 0, NULL, NULL) == TRUE) LocalCtrlFunc();
							sys_sleep(500L);
						}
						break;		
					}
					SetMode = FALSE;
					
				}
				else
				{
					switch(SelectMenu)
					{
						case MenuLte26_S_PauAmpUse:	
							TempValue = g_IRoSts->Lte26SisoUse;
							Max = _USE; Min = _UNUSE;
							SetMode = TRUE;
							DisplayFlag = TRUE; 
						break;						
						case MenuLte26_S_PauAmpOnOff:
							TempValue = g_IRoSts->IRoAlm.FwdAmpOnOff_Lte26_S;
							Max = DISABLE; Min = ENABLE;
							SetMode = TRUE;
							DisplayFlag = TRUE; 
						break;						
					}	
				}
			}
			else if(tkval == keyMENU) {goto RINIT;}
			else if(tkval == keyESC)  {goto RINIT;}

		//////////////////////////////////////////////////////////////
			TimerRegist (TimerVFDOut, TimeVfdEscTime);
		}	

		if (SetMode)
		{
			if (DisplayFlag)
			{
				switch(SelectMenu)
				{
					case MenuLte26_S_PauAmpUse:
						UseDisplay(TempValue, BlinkON, 7);
					break;
					case MenuLte26_S_PauAmpOnOff:
						OnOffDisplay(TempValue, BlinkON, 11);
					break;
				}
				DisplayFlag = FALSE;
			}
		}
		else 	// STATUS
		{
			cLcd->Replace( (char *)MenuSelLte26_S_PauMSG,	0*LCDlineSIZE, 16);
			switch(SelectMenu)
			{
				case MenuLte26_S_PauAmpUse: 
					cLcd->Replace( (char *)MenuPauAmpUseMSG, 		1*LCDlineSIZE, 16);
					UseDisplay(g_IRoSts->Lte26SisoUse, BlinkOFF, 7);
				break;
				case MenuLte26_S_PauAmpOnOff:
					cLcd->Replace( (char *)MenuPauAmpOnOffMSG, 		1*LCDlineSIZE, 16);
					OnOffDisplay(g_IRoSts->IRoAlm.FwdAmpOnOff_Lte26_S, BlinkOFF, 11);
				break;
				case MenuLte26_S_PauOverPwrAlm: 
					cLcd->Replace( (char *)MenuPauOverPwrAlmMSG, 	1*LCDlineSIZE, 16);
					AlmNrmDisplay(g_IRoSts->IRoAlm.FwdAmpOvrPwrFail_Lte26_S, 10);
				break;
				case MenuLte26_S_PauHighTempAlm: 
					cLcd->Replace( (char *)MenuPauHighTempAlmMSG, 	1*LCDlineSIZE, 16);
					AlmNrmDisplay(g_IRoSts->IRoAlm.FwdAmpHighTempFail_Lte26_S, 10);
				break;
				case MenuLte26_S_PauVswrAlm: 
					cLcd->Replace( (char *)MenuPauVswrAlmMSG, 		1*LCDlineSIZE, 16);
					AlmNrmDisplay(g_IRoSts->IRoAlm.FwdAmpVSWRFail_Lte26_S, 10);
				break;
				case MenuLte26_S_PauDeviceAlm: 
					cLcd->Replace( (char *)MenuPauDeviceAlmMSG, 	1*LCDlineSIZE, 16);
					AlmNrmDisplay(g_IRoSts->IRoAlm.FwdAmpDeviceFail_Lte26_S, 10);
				break;
				case MenuLte26_S_PauDcAlm: 
					cLcd->Replace( (char *)MenuPauDcAlmMSG, 		1*LCDlineSIZE, 16);
					AlmNrmDisplay(g_IRoSts->IRoAlm.FwdAmpDCFail_Lte26_S, 10);
				break;
				case MenuLte26_S_PauLinkAlm: 
					cLcd->Replace( (char *)MenuPauLinkAlmMSG, 		1*LCDlineSIZE, 16);
					AlmNrmDisplay(g_IRoSts->IRoAlm.FwdAmpLinkFail_Lte26_S, 10);
				break;
			}
		}
		if(g_SysSts->VfdSts.RcuDownloadFlag)DownloadDisplay();
		sys_sleep(200);
	}
	return rval;
}


INT8U MenuLte26_M_PauDisplay(void)
{
	INT8U SetMode = FALSE;
	INT8U DisplayFlag = FALSE; 

	INT32S Max = 0, Min = 0;
	INT32S TempValue = 0;
	INT32S MenuMaxBuff = 0;
	INT8U rval = 0;
	INT8S SelectMenu = 0;
	//INT8U isitbackup = 0;
	
	Key5BufferClear();	
	InitKeyVal();

	MenuMaxBuff = MenuLte26_M_PauLinkAlm;

	while( THREAD_KILL_OFF == s_is_kill_Thread )
	{
	    if ( g_SysSts->VfdSts.InitDisplayFlag ) goto RINIT;
		if(TimeOverCheck(TimerVFDOut) || !DoorVfdCheck())
		{
			rval = TRUE;
RINIT:
			InitKeyVal();
			g_SysSts->VfdSts.FirstPrintf = 0;
			g_SysSts->VfdSts.IntINCKey = 1;
			g_SysSts->VfdSts.InitDisplayFlag = FALSE;
			return rval; 		//ESC while
		}
		if(IsKey5Pushed(1))
		{
			INT8U tkval = ReadKey5Buffer();

			KeyPushBuffSet();

			if(tkval == keyDOWN)	
		 	{ 
				if (SetMode)
				{
					if(--TempValue < Min)TempValue = Min;
					DisplayFlag = TRUE; 
				}	
				else
				{
					if (++SelectMenu > MenuMaxBuff) SelectMenu = 0;
				}
			}
			else if(tkval == keyUP) 
			{
				if(SetMode)
				{
					if(++TempValue > Max)TempValue = Max;
					DisplayFlag = TRUE; 
				}
				else
				{
					if(--SelectMenu < 0) SelectMenu = MenuMaxBuff; 
				}
			}

			else if(tkval == keyENTR)
			{
				if(SetMode)
				{
					switch(SelectMenu)
					{
						case MenuLte26_M_PauAmpUse:
						{
							INT8S tmp = TempValue;
							if (IROSetCtrlData(ControlQue, Aid_Lte26MimoUse, (INT8U *)&tmp, 1, 0, NULL, NULL) == TRUE) LocalCtrlFunc();
						}
						break;		
						case MenuLte26_M_PauAmpOnOff:
						{
							INT8S tmp = TempValue;
							if (IROSetCtrlData(ControlQue, Aid_FwdAmpOnOff_Lte26_M, (INT8U *)&tmp, 1, 0, NULL, NULL) == TRUE) LocalCtrlFunc();
							sys_sleep(500L);
						}
						break;		
					}
					SetMode = FALSE;
					
				}
				else
				{
					switch(SelectMenu)
					{
						case MenuLte26_M_PauAmpUse:	
							TempValue = g_IRoSts->Lte26MimoUse;
							Max = _USE; Min = _UNUSE;
							SetMode = TRUE;
							DisplayFlag = TRUE; 
						break;						
						case MenuLte26_M_PauAmpOnOff:
							TempValue = g_IRoSts->IRoAlm.FwdAmpOnOff_Lte26_M;
							Max = DISABLE; Min = ENABLE;
							SetMode = TRUE;
							DisplayFlag = TRUE; 
						break;						
					}	
				}
			}
			else if(tkval == keyMENU) {goto RINIT;}
			else if(tkval == keyESC)  {goto RINIT;}

		//////////////////////////////////////////////////////////////
			TimerRegist (TimerVFDOut, TimeVfdEscTime);
		}	

		if (SetMode)
		{
			if (DisplayFlag)
			{
				switch(SelectMenu)
				{
					case MenuLte26_M_PauAmpUse:
						UseDisplay(TempValue, BlinkON, 7);
					break;
					case MenuLte26_M_PauAmpOnOff:
						OnOffDisplay(TempValue, BlinkON, 11);
					break;
				}
				DisplayFlag = FALSE;
			}
		}
		else 	// STATUS
		{
			cLcd->Replace( (char *)MenuSelLte26_M_PauMSG,	0*LCDlineSIZE, 16);
			switch(SelectMenu)
			{
				case MenuLte26_M_PauAmpUse: 
					cLcd->Replace( (char *)MenuPauAmpUseMSG, 		1*LCDlineSIZE, 16);
					UseDisplay(g_IRoSts->Lte26MimoUse, BlinkOFF, 7);
				break;
				case MenuLte26_M_PauAmpOnOff:
					cLcd->Replace( (char *)MenuPauAmpOnOffMSG, 		1*LCDlineSIZE, 16);
					OnOffDisplay(g_IRoSts->IRoAlm.FwdAmpOnOff_Lte26_M, BlinkOFF, 11);
				break;
				case MenuLte26_M_PauOverPwrAlm: 
					cLcd->Replace( (char *)MenuPauOverPwrAlmMSG, 	1*LCDlineSIZE, 16);
					AlmNrmDisplay(g_IRoSts->IRoAlm.FwdAmpOvrPwrFail_Lte26_M, 10);
				break;
				case MenuLte26_M_PauHighTempAlm: 
					cLcd->Replace( (char *)MenuPauHighTempAlmMSG, 	1*LCDlineSIZE, 16);
					AlmNrmDisplay(g_IRoSts->IRoAlm.FwdAmpHighTempFail_Lte26_M, 10);
				break;
				case MenuLte26_M_PauVswrAlm: 
					cLcd->Replace( (char *)MenuPauVswrAlmMSG, 		1*LCDlineSIZE, 16);
					AlmNrmDisplay(g_IRoSts->IRoAlm.FwdAmpVSWRFail_Lte26_M, 10);
				break;
				case MenuLte26_M_PauDeviceAlm: 
					cLcd->Replace( (char *)MenuPauDeviceAlmMSG, 	1*LCDlineSIZE, 16);
					AlmNrmDisplay(g_IRoSts->IRoAlm.FwdAmpDeviceFail_Lte26_M, 10);
				break;
				case MenuLte26_M_PauDcAlm: 
					cLcd->Replace( (char *)MenuPauDcAlmMSG, 		1*LCDlineSIZE, 16);
					AlmNrmDisplay(g_IRoSts->IRoAlm.FwdAmpDCFail_Lte26_M, 10);
				break;
				case MenuLte26_M_PauLinkAlm: 
					cLcd->Replace( (char *)MenuPauLinkAlmMSG, 		1*LCDlineSIZE, 16);
					AlmNrmDisplay(g_IRoSts->IRoAlm.FwdAmpLinkFail_Lte26_M, 10);
				break;
			}
		}
		if(g_SysSts->VfdSts.RcuDownloadFlag)DownloadDisplay();
		sys_sleep(200);
	}
	return rval;
}


INT8U MenuEnvStsDisplay(void)
{
	INT32S MenuMaxBuff = 0;
	INT8U rval = 0;
	INT8S SelectMenu = 0;
	
	Key5BufferClear();	
	InitKeyVal();

	MenuMaxBuff = MenuEnvFanAlm;

	while( THREAD_KILL_OFF == s_is_kill_Thread )
	{
		
	    if ( g_SysSts->VfdSts.InitDisplayFlag ) goto RINIT;
		if(TimeOverCheck(TimerVFDOut) || !DoorVfdCheck())
		{
			rval = TRUE;
RINIT:
			InitKeyVal();
			g_SysSts->VfdSts.FirstPrintf = 0;
			g_SysSts->VfdSts.IntINCKey = 1;
			g_SysSts->VfdSts.InitDisplayFlag = FALSE;
			return rval; 		//ESC while
		}
		if(IsKey5Pushed(1))
		{
			INT8U tkval = ReadKey5Buffer();

			KeyPushBuffSet();

			if(tkval == keyDOWN)	
		 	{ 
				if (++SelectMenu > MenuMaxBuff) SelectMenu = 0;
			}
			else if(tkval == keyUP) 
			{
				if(--SelectMenu < 0) SelectMenu = MenuMaxBuff; 
			}

			else if(tkval == keyENTR)
			{
				
			}
			else if(tkval == keyMENU) {goto RINIT;}
			else if(tkval == keyESC)  {goto RINIT;}

		//////////////////////////////////////////////////////////////
			TimerRegist (TimerVFDOut, TimeVfdEscTime);
		}	

		switch(SelectMenu)
		{
			case MenuEnvDigBdStsAlm: 
				cLcd->Replace( (char *)MenuSelEnvDigBdStsMSG,	0*LCDlineSIZE, 16);
				cLcd->Replace( (char *)BlinkMSG, 				1*LCDlineSIZE, 16);
				AlmNrmDisplay(g_IRoSts->IRoAlm.DigtalBDFail, 10);
			break;
			case MenuEnvTemp: 
				cLcd->Replace( (char *)MenuSelEnvironmetMSG,	0*LCDlineSIZE, 16);
				cLcd->Replace( (char *)MenuEnvTempMSG, 			1*LCDlineSIZE, 16);
				//QMROSts->CurrentTemp = -121;
				TempDisplay(g_IRoSts->CurrentTemp, BlinkOFF, 14);
			break;
				
			case MenuEnvHiTemp: 
				cLcd->Replace( (char *)MenuSelEnvironmetMSG,	0*LCDlineSIZE, 16);
				cLcd->Replace( (char *)MenuEnvHiTempMSG, 		1*LCDlineSIZE, 16);
				AlmNrmDisplay(g_IRoSts->IRoAlm.TempUpperLmt, 10);
			break;
			case MenuEnvAcAlm: 
				cLcd->Replace( (char *)MenuSelEnvironmetMSG,	0*LCDlineSIZE, 16);
				cLcd->Replace( (char *)MenuEnvAcAlmMSG, 		1*LCDlineSIZE, 16);
				AlmNrmDisplay(g_IRoSts->IRoAlm.ACFail, 10);
			break;
			
			case MenuEnvDcAlm: 
				cLcd->Replace( (char *)MenuSelEnvironmetMSG,	0*LCDlineSIZE, 16);
				cLcd->Replace( (char *)MenuEnvDcAlmMSG,	 		1*LCDlineSIZE, 16);
				AlmNrmDisplay(g_IRoSts->IRoAlm.DC0Fail, 10);
			break;
			case MenuEnvBattLowAlm: 
				cLcd->Replace( (char *)MenuSelEnvironmetMSG,	0*LCDlineSIZE, 16);
				cLcd->Replace( (char *)MenuEnvBattLowAlmMsg, 	1*LCDlineSIZE, 16);
				AlmNrmDisplay(g_IRoSts->IRoAlm.BatteryLow, 10);
			break;
			case MenuEnvFanAlm: 
				cLcd->Replace( (char *)MenuSelEnvironmetMSG,	0*LCDlineSIZE, 16);
				cLcd->Replace( (char *)MenuEnvFanAlmMSG, 		1*LCDlineSIZE, 16);
				//2017-06-21 Fan	AlmNrmDisplay((g_IRoSts->IRoAlm.Fan1Fail | g_IRoSts->IRoAlm.Fan2Fail), 10);
				AlmNrmDisplay((g_IRoSts->IRoAlm.ExtFanSisoAlm | g_IRoSts->IRoAlm.ExtFanMimoAlm | g_IRoSts->IRoAlm.Fan2Fail), 10);	//2017-06-21 Fan
			break;
		}
		if(g_SysSts->VfdSts.RcuDownloadFlag)DownloadDisplay();
		
		sys_sleep(200);
	}

	return rval;
}

#if 0

void TddDisplay(INT8U vaule, INT8U Blink, INT8U DisPtr)
{
	if(Blink == BlinkON)
	{
			 if(vaule == 1)	ReplaceString( (char *)AutoMSG,		(char *)BlinkMSG, 	1 * LCDlineSIZE + DisPtr, strlen(AutoMSG));
		else if(vaule == 2) ReplaceString( (char *)DlMSG,  		(char *)BlinkMSG,	1 * LCDlineSIZE + DisPtr, strlen(DlMSG));
		else if(vaule == 3) ReplaceString( (char *)UlMSG,		(char *)BlinkMSG, 	1 * LCDlineSIZE + DisPtr, strlen(UlMSG));
		else                ReplaceString( (char *)UnknownMSG,	(char *)BlinkMSG, 	1 * LCDlineSIZE + DisPtr, strlen(UnknownMSG));
	}
	else
	{
			 if(vaule == 1)	ReplaceString( (char *)AutoMSG,		(char *)AutoMSG, 	1 * LCDlineSIZE + DisPtr, strlen(AutoMSG));
		else if(vaule == 2) ReplaceString( (char *)DlMSG,  		(char *)DlMSG,	1 * LCDlineSIZE + DisPtr, strlen(DlMSG));
		else if(vaule == 3) ReplaceString( (char *)UlMSG,		(char *)UlMSG, 	1 * LCDlineSIZE + DisPtr, strlen(UlMSG));
		else                ReplaceString( (char *)UnknownMSG,	(char *)UnknownMSG, 	1 * LCDlineSIZE + DisPtr, strlen(UnknownMSG));
	}
}
#endif

void UseDisplay(INT8U vaule, INT8U Blink, INT8U DisPtr)
{
	if(Blink == BlinkON)
	{
		if(vaule == 0)	ReplaceString( (char *)NotUseMSG,(char *)BlinkMSG, 	1 * LCDlineSIZE + DisPtr, strlen(NotUseMSG));
		else  		  	ReplaceString( (char *)UseMSG,	(char *)BlinkMSG, 	1 * LCDlineSIZE + DisPtr, strlen(UseMSG));
	}
	else
	{
	  	if(vaule == 0)	ReplaceString( (char *)NotUseMSG,(char *)NotUseMSG, 1 * LCDlineSIZE + DisPtr, strlen(NotUseMSG));
		else 			ReplaceString( (char *)UseMSG,	(char *)UseMSG, 	1 * LCDlineSIZE + DisPtr, strlen(UseMSG));
	}
}

void OnOffDisplay(INT8U value, INT8U Blink, INT8U DisPtr)
{
	if(Blink == BlinkON)
	{
		if(value == ENABLE)	ReplaceString( (char *)OnMSG,(char *)BlinkMSG, 1 * LCDlineSIZE + DisPtr, strlen(OnMSG));
		else	 			ReplaceString( (char *)OffMSG,(char *)BlinkMSG, 1 * LCDlineSIZE + DisPtr, strlen(OffMSG));
	}
	else
	{
		if(value == ENABLE) ReplaceString( (char *)OnMSG,(char *)OnMSG, 1 * LCDlineSIZE + DisPtr, strlen(OnMSG));
		else	 			ReplaceString( (char *)OffMSG,(char *)OffMSG, 1 * LCDlineSIZE + DisPtr, strlen(OffMSG));
	}
}
//V1.6.00 2013-04-18, VFD Delay 표시 오류 수정.

#if 0
void DelayDisplay(INT32S value, INT8U Blink,INT8U EndPtr)
{
	INT8U	DigitString[6] = {0x30, 0x30, 0x30, 0x30, 0x30, 0x30};
	INT8U	DisCnt = 0;

	//if(value < 0) // 음수 값
	//{	
	//	value = 0;
	//	DigitString[DisCnt++] = ' ';
	//	DigitString[DisCnt++] = ' ';
	//	DigitString[DisCnt++] = ' ';
	//	DigitString[DisCnt++] = '0';
	//	DigitString[DisCnt++] = '.';
	//	DigitString[DisCnt++] = '0';
	//}
	//else
	{
		if(value >= 10000) {
			DigitString[DisCnt++] = (value / 10000)+0x30;
			if(!(value = (value % 10000))) {DisCnt += 3; goto RINIT;}
		}
		
		if(value >= 1000) {
			DigitString[DisCnt++] = (value / 1000)+0x30;
			if(!(value = (value % 1000))) {DisCnt += 2; goto RINIT;}
		}
		
		if(value >= 100)
		{
			DigitString[DisCnt++] = (value / 100)+0x30;
			value = (value % 100);
			if(!(value = (value % 100 ))) {DisCnt += 1; goto RINIT;}
		}

		if(value >= 10)
		{
			DigitString[DisCnt++] = (value / 10)+0x30;
			value = (value % 10);
			if(!(value = (value % 10  ))) {DisCnt += 0; goto RINIT;}
		}
		else DigitString[DisCnt++] = '0';
	}		

RINIT:
	DigitString[DisCnt++] = '.';
	DigitString[DisCnt++] = value + 0x30;
	
	if(Blink == BlinkON)
		 ReplaceString( (char *)DigitString,(char *)BlinkMSG,	(1 * LCDlineSIZE + (EndPtr-(DisCnt-1))), DisCnt);	
	else ReplaceString( (char *)DigitString,(char *)DigitString,(1 * LCDlineSIZE + (EndPtr-(DisCnt-1))), DisCnt);	
}



void DelayDot2Display(INT32S value, INT8U Blink,INT8U EndPtr)
{
	INT8U	DigitString[6] = {0x30, 0x30, 0x30, 0x30, 0x30, 0x30};
	INT8U	DisCnt = 0;

	//if(value < 0) // 음수 값
	//{	
	//	value = 0;
	//	DigitString[DisCnt++] = ' ';
	//	DigitString[DisCnt++] = ' ';
	//	DigitString[DisCnt++] = ' ';
	//	DigitString[DisCnt++] = '0';
	//	DigitString[DisCnt++] = '.';
	//	DigitString[DisCnt++] = '0';
	//}
	//else
	{
		if(value >= 10000) {
			DigitString[DisCnt++] = (value / 10000)+0x30;
			if(!(value = (value % 10000))) {DisCnt += 2; goto RINIT;}
		}
		
		if(value >= 1000) {
			DigitString[DisCnt++] = (value / 1000)+0x30;
			if(!(value = (value % 1000))) {DisCnt += 1; goto RINIT;}
		}
		
		if(value >= 100)
		{
			DigitString[DisCnt++] = (value / 100)+0x30;
			value = (value % 100);
			if(!(value = (value % 100 ))) {DisCnt += 0; goto RINIT;}
		}


	}		

RINIT:
	DigitString[DisCnt++] = '.';

	if(value >= 10)
	{
		DigitString[DisCnt++] = (value / 10)+0x30;
		value = (value % 10);
		//if(!(value = (value % 10  ))) {DisCnt += 0; goto RINIT;}
	}
	else DigitString[DisCnt++] = '0';
	
	DigitString[DisCnt++] = value + 0x30;
	
	if(Blink == BlinkON)
		 ReplaceString( (char *)DigitString,(char *)BlinkMSG,	(1 * LCDlineSIZE + (EndPtr-(DisCnt-1))), DisCnt);	
	else ReplaceString( (char *)DigitString,(char *)DigitString,(1 * LCDlineSIZE + (EndPtr-(DisCnt-1))), DisCnt);	
}
#else
void DelayDisplay(INT32S value, INT8U Blink,INT8U EndPtr)
{
	INT8U	DigitString[10] = {0x30, 0x30, 0x30, 0x30, 0x30, 0x30};
	INT8U	DisCnt = 0;//, i;
	INT8U     MsbFlag = FALSE;
	
	//최대  600.00uSec

	if(value >= 10000)
	{
		DigitString[DisCnt++] = (value / (INT32S)10000)+0x30;
		value = (value % (INT32S)10000);
		MsbFlag = TRUE;
	}
	else
	{
		DigitString[DisCnt++] = ' ';
	}	

	if(value >= 1000)
	{
		DigitString[DisCnt++] = (value / (INT32S)1000)+0x30;
		value = (value % (INT32S)1000);
		MsbFlag = TRUE;
	}
	else
	{
		if (MsbFlag) 	DigitString[DisCnt++] = '0';
		else 		DigitString[DisCnt++] = ' ';
	}	

	if(value >= 100)
	{
		DigitString[DisCnt++] = (value / (INT32S)100)+0x30;
		value = (value % (INT32S)100);
		MsbFlag = TRUE;
	}
	else
	{
		if (MsbFlag) 	DigitString[DisCnt++] = '0';
		else 		DigitString[DisCnt++] = ' ';
	}	
	
	if(value >= 10)
	{
		DigitString[DisCnt++] = (value / (INT32S)10)+0x30;
		value = (value % (INT32S)10);
		MsbFlag = TRUE;
	}
	else
	{
		DigitString[DisCnt++] = '0';
	}	
	
	DigitString[DisCnt++] = '.';

	DigitString[DisCnt++] = value+0x30;

	if(Blink == BlinkON)
		 ReplaceString( (char *)DigitString,(char *)BlinkMSG,	(1 * LCDlineSIZE + (EndPtr-(DisCnt-1))), DisCnt);	
	else ReplaceString( (char *)DigitString,(char *)DigitString,(1 * LCDlineSIZE + (EndPtr-(DisCnt-1))), DisCnt);	
}


void DelayDot2Display(INT32S value, INT8U Blink,INT8U EndPtr)
{
	INT8U	DigitString[10] = {0x30, 0x30, 0x30, 0x30, 0x30, 0x30};
	INT8U	DisCnt = 0;//, i;
	INT8U     MsbFlag = FALSE;
	
	//최대  600.00uSec

	if(value >= 10000)
	{
		DigitString[DisCnt++] = (value / (INT32S)10000)+0x30;
		value = (value % (INT32S)10000);
		MsbFlag = TRUE;
	}
	else
	{
		DigitString[DisCnt++] = ' ';
	}	

	if(value >= 1000)
	{
		DigitString[DisCnt++] = (value / (INT32S)1000)+0x30;
		value = (value % (INT32S)1000);
		MsbFlag = TRUE;
	}
	else
	{
		if (MsbFlag) 	DigitString[DisCnt++] = '0';
		else 		DigitString[DisCnt++] = ' ';
	}	

	if(value >= 100)
	{
		DigitString[DisCnt++] = (value / (INT32S)100)+0x30;
		value = (value % (INT32S)100);
		MsbFlag = TRUE;
	}
	else
	{
		DigitString[DisCnt++] = '0';
	}	

	DigitString[DisCnt++] = '.';

	
	if(value >= 10)
	{
		DigitString[DisCnt++] = (value / (INT32S)10)+0x30;
		value = (value % (INT32S)10);
	}
	else
	{
		DigitString[DisCnt++] = '0';
	}	

	DigitString[DisCnt++] = value+0x30;

	
	if(Blink == BlinkON)
		 ReplaceString( (char *)DigitString,(char *)BlinkMSG,	(1 * LCDlineSIZE + (EndPtr-(DisCnt-1))), DisCnt);	
	else ReplaceString( (char *)DigitString,(char *)DigitString,(1 * LCDlineSIZE + (EndPtr-(DisCnt-1))), DisCnt);	
}
#endif

void TempDisplay(INT32S value, INT8U Blink,INT8U EndPtr)
{
	INT8U	DigitString[6] = {0x30, 0x30, 0x30, 0x30, 0x30, 0x30};
	INT8U	DisCnt = 0;

	if(value < 0) // 음수 값
	{	
		value *= -1;
		DigitString[DisCnt++] = '-';
	}
	else DigitString[DisCnt++] = ' ';

	if(value >= 100) {
		DigitString[DisCnt++] = (value / 100)+0x30;
		if(!(value = (value % 100))) {DisCnt += 2; goto RINIT;}
	}
	
	if(value >= 10)
	{
		DigitString[DisCnt++] = (value / 10)+0x30;
		value = (value % 10);
		if(!(value = (value % 10 ))) {DisCnt += 1; goto RINIT;}
	}
	
	DigitString[DisCnt++] = value + 0x30;

RINIT:
	if(Blink == BlinkON)
		 ReplaceString( (char *)DigitString,(char *)BlinkMSG,	(1 * LCDlineSIZE + (EndPtr-(DisCnt-1))), DisCnt);	
	else ReplaceString( (char *)DigitString,(char *)DigitString,(1 * LCDlineSIZE + (EndPtr-(DisCnt-1))), DisCnt);	
}

void VauleDisplay(INT32S value, INT8U Blink,INT8U EndPtr)
{
	INT8U	DigitString[6] = {0x30, 0x30, 0x30, 0x30, 0x30, 0x30};
	INT8U	DisCnt = 0;

	if(value < 0) // 음수 값
	{	
		value *= -1;
		DigitString[DisCnt++] = '-';
	}
	else DigitString[DisCnt++] = ' ';

	if(value >= 1000) {
		DigitString[DisCnt++] = (value / 1000)+0x30;
		if(!(value = (value % 1000))) {DisCnt += 3; goto RINIT;}
	}
	
	if(value >= 100)
	{
		DigitString[DisCnt++] = (value / 100)+0x30;
		value = (value % 100);
		if(!(value = (value % 100 ))) {DisCnt += 2; goto RINIT;}
	}

	if(value >= 10)
	{
		DigitString[DisCnt++] = (value / 10)+0x30;
		value = (value % 10);
		if(!(value = (value % 10  ))) {DisCnt += 1; goto RINIT;}
	}
	
	DigitString[DisCnt++] = value + 0x30;

RINIT:
	if(Blink == BlinkON)
		 ReplaceString( (char *)DigitString,(char *)BlinkMSG,	(1 * LCDlineSIZE + (EndPtr-(DisCnt-1))), DisCnt);	
	else ReplaceString( (char *)DigitString,(char *)DigitString,(1 * LCDlineSIZE + (EndPtr-(DisCnt-1))), DisCnt);	
}


void TddVauleDisplay(INT32S value, INT8U Blink,INT8U EndPtr)
{
	INT8U	DigitString[6] = {0x30, 0x30, 0x30, 0x30, 0x30, 0x30};
	INT8U	DisCnt = 0;

	if(value < 0) // 음수 값
	{	
		value *= -1;
		DigitString[DisCnt++] = '-';
	}
	else
	{
		if (value == 0) DigitString[DisCnt++] = '0';
		else 			DigitString[DisCnt++] = ' ';
		
	}

	if(value >= 1000) 
	{
		DigitString[DisCnt++] = (value / 1000)+0x30;
		if(!(value = (value % 1000))) {DisCnt += 2; goto RINIT;}
	}
	
	if(value >= 100)
	{
		DigitString[DisCnt++] = (value / 100)+0x30;
		value = (value % 100);
		if(!(value = (value % 100 ))) {DisCnt += 1; goto RINIT;}
	}

	if(value >= 10)
	{
		DigitString[DisCnt++] = (value / 10)+0x30;
		value = (value % 10);
		if(!(value = (value % 10  ))) {DisCnt += 0; goto RINIT;}
	}
	//else DigitString[DisCnt++] = '0';
RINIT:
	DigitString[DisCnt++] = '.';
	DigitString[DisCnt++] = value + 0x30;
	
	if(Blink == BlinkON)
		 ReplaceString( (char *)DigitString,(char *)BlinkMSG,	(1 * LCDlineSIZE + (EndPtr-(DisCnt-1))), DisCnt);	
	else ReplaceString( (char *)DigitString,(char *)DigitString,(1 * LCDlineSIZE + (EndPtr-(DisCnt-1))), DisCnt);	
}

void SetDisplay(INT8U value, INT8U Blink, INT8U DisPtr)
{
	if(Blink == BlinkON)
	{
		ReplaceString( (char *)SetMSG,(char *)BlinkMSG, 1 * LCDlineSIZE + DisPtr, strlen(SetMSG));
	}
	else
	{
		ReplaceString( (char *)SetMSG,(char *)SetMSG, 1 * LCDlineSIZE + DisPtr, strlen(SetMSG));
	}
}

void OutPwrDisplay(INT8S *vaule, INT8U Blink, INT8U EndPtr) // 정수, 소수 2Byte처리
{
	INT8U	DigitString[8];
	INT8U	DisCnt = 0;
	INT8S	Dec = vaule[0], Sq = vaule[1];

	if(Dec < 0) // 음수 값
	{	
		Dec *= (INT16S)-1;
		DigitString[DisCnt++] = '-';
	}
	else DigitString[DisCnt++] = ' ';
	

	if(Dec >= 100)Dec = (Dec % (INT16S)100);


	if(Dec >= 10)
	{
		DigitString[DisCnt++] = (Dec / (INT16S)10)+0x30;
		Dec = (Dec % 10);

	}
	else	DigitString[DisCnt++] = 0x20;
		
	DigitString[DisCnt++] = Dec + 0x30;
	
	DigitString[DisCnt++] = '.';

	if(Sq < 0)Sq *= (INT16S)-1;
	DigitString[DisCnt++] = Sq + 0x30;

	/*if(Blink == BlinkON)
		 ReplaceString( (char *)DigitString,(char *)BlinkMSG,(1 * LCDlineSIZE + (EndPtr-(DisCnt-1))), DisCnt);	
	else*/ ReplaceString( (char *)DigitString,(char *)DigitString,(1 * LCDlineSIZE + (EndPtr-(DisCnt-1))), DisCnt);	

}
/*
void AttnDisplay(INT32S vaule,INT8U Blink, INT8U EndPtr)
{
	INT32S	AttnConvData;
	
	AttnConvData = ((INT32S)vaule * 10L)/2L;
	DoubleDisplay(AttnConvData, Blink,  EndPtr);
}
*/
void OptPwrDisplay(INT32S vaule,INT8U Blink, INT8U EndPtr)
{
	INT32S	AttnConvData;
	
	AttnConvData = ((INT32S)vaule * 10L)/2L;
	DoubleDisplay(AttnConvData, Blink,  EndPtr);
}


void AttnDisplay(INT32S vaule, INT8U Blink, INT8U EndPtr)
{
	INT8U	DigitString[5];
	INT8U	DisCnt = 0;
	INT32S	AttnConvData;
	
	AttnConvData = ((INT32S)vaule * 10L)/2L;


	if(AttnConvData >= 100)
	{
		DigitString[DisCnt++] = (AttnConvData / (INT16S)100)+0x30;

		AttnConvData = (AttnConvData % (INT16S)100);
	}
	else
	{
		if(AttnConvData > 0)DigitString[DisCnt++] = 0x20;
	}	
		
	DigitString[DisCnt++] = (AttnConvData / 10)+0x30;
	AttnConvData = (AttnConvData % 10);
	
	DigitString[DisCnt++] = '.';
	DigitString[DisCnt++] = AttnConvData + 0x30;

	if(Blink == BlinkON)
		 ReplaceString( (char *)DigitString,(char *)BlinkMSG,(1 * LCDlineSIZE + (EndPtr-(DisCnt-1))), DisCnt);	
	else ReplaceString( (char *)DigitString,(char *)DigitString,(1 * LCDlineSIZE + (EndPtr-(DisCnt-1))), DisCnt);	

}

void DoubleDisplay(INT32S vaule, INT8U Blink, INT8U EndPtr)
{
	INT8U	DigitString[5];
	INT8U	DisCnt = 0;

	if(vaule < 0) // 음수 값
	{	
		vaule *= (INT32S)-1;
		DigitString[DisCnt++] = '-';
	}
	else DigitString[DisCnt++] = ' ';
	

	if(vaule >= 100)
	{
		DigitString[DisCnt++] = (vaule / (INT16S)100)+0x30;

		vaule = (vaule % (INT16S)100);
	}
	else
	{
		if(vaule > 0)DigitString[DisCnt++] = 0x20;
	}	
		
	DigitString[DisCnt++] = (vaule / 10)+0x30;
	vaule = (vaule % 10);
	
	DigitString[DisCnt++] = '.';
	DigitString[DisCnt++] = vaule + 0x30;

	if(Blink == BlinkON)
		 ReplaceString( (char *)DigitString,(char *)BlinkMSG,(1 * LCDlineSIZE + (EndPtr-(DisCnt-1))), DisCnt);	
	else ReplaceString( (char *)DigitString,(char *)DigitString,(1 * LCDlineSIZE + (EndPtr-(DisCnt-1))), DisCnt);	
}

void AlmNrmDisplay(INT8U vaule, INT8U DisPtr)
{
	if(vaule) ReplaceString( (char *)AlarmMSG,(char *)AlarmMSG, 1 * LCDlineSIZE + DisPtr, strlen(AlarmMSG));
	else 	  ReplaceString( (char *)NormalMSG,(char *)NormalMSG, 1 * LCDlineSIZE + DisPtr, strlen(NormalMSG));	
	
}


void ReplaceString (char * FwdMsg, char * BwdMsg, INT16U Addr, INT16U Cnt)
{
	cLcd->ReplaceOne( (char *)FwdMsg, Addr, Cnt, FwdWrite);
	cLcd->ReplaceOne( (char *)BwdMsg, Addr, Cnt, BwdWrite);
}

void InitKeyVal(void)
{
	g_SysSts->VfdSts.IntINCKey = 0;
	g_SysSts->VfdSts.IntDECKey = 0;
	g_SysSts->VfdSts.IntMNUKey = 0;
	g_SysSts->VfdSts.IntESCKey = 0;
	g_SysSts->VfdSts.IntENTKey = 0;

	TimerRegist (TimerVFDOut, TimeVfdEscTime);
}


#endif



