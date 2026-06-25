#include "common_header.h"
#include "agent_define.h"
#include "agent_common_header.h"
#include "agent.h"


/*////////////////////////////////////////////////////////////////////////////*/
/*////////////////////////////////////////////////////////////////////////////*/
/*////////////////////////////////////////////////////////////////////////////*/
/* -------------------------------------------------------------------------- */
/* Definition                                                                 */
#define LOCAL_AGENT_NAME  "QRO_RCU"
#define LOCAL_AGENT_INDEX AGENT_QRO_RCU
#define D_ITEM            D_QRO_RCU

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
int QRO_RCU_Start( ST_QUEUE ** ppQueue, ST_Function_Table ** fun_tbl )
{
	return Local_Start( ppQueue, fun_tbl );
}

int QRO_RCU_Stop( void )
{
	return Local_Stop( );
}

int QRO_RCU_Stop_Signal( void )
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
void QroRcu_Recv_Check( void );				//2018-08-21 	QRO
void QroRcu_WRCS_ComCheck(ST_ProtocolPtr * nPtr, ST_Node_Packet * node_packet );	//2018-08-21 	QRO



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


}

static void Local_Routine( void )
{
	QroRcu_Recv_Check();	//2018-08-21 	QRO
}

#if 1	//2018-08-21 	QRO

void QroRcu_Recv_Check( void )
{
	int nReturn = ERR_FAIL;
	INT32U Ret = 0;
	INT8U i = 0;
	INT16U j = 0;
	
	ST_Node_Packet * recv_packet = NULL;
	
	nReturn = transport_recv( &s_pQueue             , 
					          NP_QRO_RCU            , 
					          &recv_packet          );

	if ( ERR_SUCCESS == nReturn )
	{
		if (DebugCheckFunc(NP_QRO_RCU, DEBUG_2ND_RX_ENABLE))
		{
			fw_dbgf( D_TH_CK, "Recv np_type[%s], Length[%d] \n", Node_type_str(recv_packet->node.np_type), recv_packet->packet->length);
			for(j=0; j < recv_packet->packet->length; j++) fw_dbg( D_TH_CK, "%02x ", (INT8U)recv_packet->packet->buf[j]);
			fw_dbgf( D_TH_CK, "Recv Data End \n");
		}
			
		Ret = WRCS_ProtocolCheck( recv_packet->packet->length, (INT8U* )&recv_packet->packet->buf[0], &g_QroRcu[i]);

		if (Ret == TRUE)
		{
			g_QroRcu[i].SendNodeType = recv_packet->node.np_type;
			g_QroRcu[i].addr = recv_packet->node.addr;

			QroRcu_WRCS_ComCheck(&g_QroRcu[i], recv_packet);
			g_QroRcu[i].stx_cnt = 0x00;
			g_QroRcu[i].recv_step = STX_CHECK;

			if (DebugCheckFunc(NP_QRO_RCU, DEBUG_2ND_RX_ENABLE))
			{
				fw_dbgf( D_TH_CK, "WRCS_ProtocolCheck[%d] \n", Ret);
				fw_dbgf( D_ERR, VT_GREEN " i[%d] recv_step[%d] \n" VT_END, i, g_UpNode[i].recv_step);
			}
			
			Ret = FALSE;
		}
		else
		{
			if (DebugCheckFunc(NP_QRO_RCU, DEBUG_2ND_RX_ENABLE)) fw_dbgf( D_COM_CK, "i[%d] Ret %d : recv step %d \n", Ret, i, g_UpNode[i].recv_step );
		}
		
		//}	
		//else RecvCheckTest = 250;
		
		// Packet Free !!! Critical Operation !!! Mandatory
		//fw_dbgf( D_INFO, "Free_Packet\n");
		Free_Packet( recv_packet );
	}
	else
	{
		// Packet Free !!! Critical Operation !!! Mandatory
		// fw_dbgf( D_INFO, "NODE_PACKET_SERIAL_GUI Return [%d] \n", nReturn);
		if( WRCS_ProtocolRxTimeOutCheck( &g_QroRcu[i], RECV_TIME_OVER ) == ERR_TIMEOUT )
		{
			if (DebugCheckFunc(NP_QRO_RCU, DEBUG_2ND_RX_ENABLE)) fw_dbgf( D_ERR, VT_RED "[%d] GUI Recv Time out... \n" VT_END, i);
		}
		sys_sleep(1);
	}
}



void QroRcu_WRCS_ComCheck(ST_ProtocolPtr * nPtr, ST_Node_Packet * node_packet )
{
//	INT8U DebugOn = TRUE;
	
	ST_WRCSFrame * Recv = &nPtr->WRCSRecv;
//	ST_WRCSFrame * Send = &nPtr->WRCSSend;
	
    ST_BodyFrame *rBody = &Recv->BodyFrame[0];
 //   ST_BodyFrame *sBody = &Send->BodyFrame[0];

    INT16U Comm = WRCS_WhatRxComm(Recv);


	INT8U id0 = rBody->SubID[0];
	INT8U id1 = rBody->SubID[1];
	INT8U id2 = rBody->SubID[2];
#ifdef NEVER
	INT8U nullData = 0;

	INT8U i = 0;

	INT8U ErrData = ACK;
	NODE_PACKET_TYPE NodePacket = 0;

	INT8U BarCodeData[1024] = {0,};		//2017-03-10		//2017-05-11 QRO->ARO
	INT16U BarCodeLen = 0;				//2017-03-10		//2017-05-11 QRO->ARO
	INT8U Ret = 0;							//2017-05-11 QRO->ARO
	INT8U DstIp[4] = {0, 0, 0, 0};			//2017-05-11 QRO->ARO
	INT16U tcnt = 0;						//2017-05-11 QRO->ARO

#endif /* NEVER */

	if (DebugCheckFunc(NP_QRO_RCU, DEBUG_2ND_RX_ENABLE)) 
	{
		fw_dbgf( D_COM_CK, VT_RED "Comm[0x%x] ID [0x%x][0x%x][0x%x],  Comm[0x%x] \n" VT_END, Comm, id0, id1, id2, Comm);
	}

	switch(Comm)
	{
#if 1	//2018-08-21	CW Broadcast Ctrl
       case BROADCAST_CTRL_CMD:
		{
			if (g_SysSts->SelfSts.RvsSelfTestStep == RVS_SELF_TEST_NO_CHECK)	//2014-08-19 Rvs 자가 진단시 제어 하지 않음.
			{
				CWAllOff();
			}
		}
		break;
#endif /* NEVER */

		default:
			fw_dbgf( D_COM_CK, VT_BLUE "default comm[0x%x] \n" VT_END, Comm);
		break;
	}

}
#endif /* NEVER */
