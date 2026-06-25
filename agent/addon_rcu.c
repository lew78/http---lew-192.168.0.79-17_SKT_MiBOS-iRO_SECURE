#include "common_header.h"
#include "agent_define.h"
#include "agent_common_header.h"
#include "agent.h"


/*////////////////////////////////////////////////////////////////////////////*/
/*////////////////////////////////////////////////////////////////////////////*/
/*////////////////////////////////////////////////////////////////////////////*/
/* -------------------------------------------------------------------------- */
/* Definition                                                                 */
#define LOCAL_AGENT_NAME  "AddOn_RCU"
#define LOCAL_AGENT_INDEX AGENT_ADDON_RCU
#define D_ITEM            D_ADDON_RCU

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
int AddOn_RCU_Start( ST_QUEUE ** ppQueue, ST_Function_Table ** fun_tbl )
{
	return Local_Start( ppQueue, fun_tbl );
}

int AddOn_RCU_Stop( void )
{
	return Local_Stop( );
}

int AddOn_RCU_Stop_Signal( void )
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
#define TREE_OWN_CNT	33			//Broad 3Sec * 10  = 30 Sec


/* -------------------------------------------------------------------------- */
/* Local Variables Definition                                                 */
INT32U TimerAliveSend = 0;


/* -------------------------------------------------------------------------- */
/* Local Functions Definition                                                 */

void AutoInventoryReport(void);
void AddOnRcu_Recv_Check( void );
void AddOnRcu_WRCS_ComCheck(ST_ProtocolPtr * nPtr, ST_Node_Packet * node_packet );

void QroAliveMsgSend(ST_ProtocolPtr *nPtr);
void QROAliveStsSend(INT8U *dptr, ST_ProtocolPtr *nPtr);

void StatsCheckFun(void);
void ConfigAutoReportFunc(ST_ProtocolPtr *nPtr);
void CtrlAutoReportFunc(ST_ProtocolPtr *nPtr);
void StatsAutoReportFunc(ST_ProtocolPtr *nPtr);

INT8U GetTimeCheck(ST_SYSTIME *CurrTime, ST_SYSTIME * PastTime);
INT8U AutoRptChk ( INT8U TypeInx );

double AutoReportGetTimeCheck(ST_SYSTIME *CurrTime, ST_SYSTIME * PastTime);		//2017-04-04 Auto Report
INT8U AutoReportChk ( INT8U TypeInx );		//2017-04-04 Auto Report

INT32U StatsReportTimeCheck( void );
#if 1
////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////
//Statistics
////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////
void StatsInit(void);
void SimStatsInit(void);
INT8U StatsDebugCheck(INT8U DebugNum);
void StatsFunc(void);
void SimStatsFunc(void);
void CumulativeAvgFunc(INT8U Type, void *SrcValue, void *StatsAvgValue, void *StatsMaxValue, void *StatsMinValue, float *Average, INT8U DebugOn, char *TypeStr);
void SimCumulativeAvgFunc(INT8U Type, void *SrcValue, void *StatsAvgValue, void *StatsMaxValue, void *StatsMinValue, float *Average, INT8U DebugOn, char *TypeStr);

void* CreateMemory(int size);
INT8U DeleteMemory(void *ptr);	
void DequeInit(Deque * pdeq);
int DQIsEmpty(Deque * pdeq);
INT8U DQAddFirst(Deque * pdeq, ST_StatsStsStr *data);
INT8U DQAddLast(Deque * pdeq, ST_StatsStsStr *data);
ST_StatsStsStr *DQRemoveFirst(Deque * pdeq);
ST_StatsStsStr *DQRemoveLast(Deque * pdeq);
ST_StatsStsStr *DQGetFirst(Deque * pdeq);
ST_StatsStsStr *DQGetLast(Deque * pdeq);
////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////

#if 1
////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////
// Auto Install
////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////
void TreeOwnUnUseAmhsCtrl(ST_SubIDStr * ID, INT8U *dptr, ST_ProtocolPtr *nPtr, INT8U NodeType, INT8U MhsBrInx, INT8U RoIns);
void TreeOwnUnUseAshsCtrl(ST_SubIDStr * ID, INT8U *dptr, ST_ProtocolPtr *nPtr);
INT8U TreeOwnUnUseCheck(ST_ProtocolPtr *nPtr);
INT8U SimTreeOwnUnUseCheck(INT8U RoID);
INT8U SimTreeOwnUnUseCtrl(ST_ProtocolPtr *nPtr);
////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////
#endif /* NEVER */


#endif /* NEVER */

extern INT16U GenRepAidStatsSts(INT8U PacketInx, INT8U *dptr, ST_StatsStsStr *Sts, ST_ProtocolPtr *nPtr);

#if 1	//2021-09-24	//2021-03-23
extern void AmpOffContinuCntStatsUpdate_Msm(void);
extern void AmpOffContinuCntStatsUpdate_Asm(void);
extern void AmpOffContinuCntStatsUpdate_Csm(void);

extern void AmpOffContinuCntClear_Msm(void);	//2021-09-24:10-27
extern void AmpOffContinuCntClear_Asm(void);	//2021-09-24:10-27
extern void AmpOffContinuCntClear_Csm(void);	//2021-09-24:10-27
#endif /* NEVER */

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
	TimerAliveSend = get_tickcount();

	TimerRegist(TimerAutoInventory, Time1Min);
	TimerRegist(TimerStats, Time1Sec*10);
	TimerRegist(TimerTreeOwnUnUse, Time1Sec*30);

	//g_AddOnRoSts->StatsBasePeriod[0] = 1;
	//g_AddOnRoSts->StatsBasePeriod[1] = 3;
	//g_AddOnRoSts->StatsReportPeriod = 1;
	
	StatsInit();
	DequeInit(&g_SysSts->Statsdeq);


	g_SysSts->AmpOffContinueCntUpdateFlag = TRUE;//2021-09-24		//2021-03-23
}

static void Local_Routine( void )
{
	QroAliveMsgSend(&g_AddOnRcu[0]);

	AddOnRcu_Recv_Check();

	AutoInventoryReport();

	StatsCheckFun();

	ConfigAutoReportFunc(&g_AddOnRcu[0]);
	CtrlAutoReportFunc(&g_AddOnRcu[0]);
	StatsAutoReportFunc(&g_AddOnRcu[0]);

	TreeOwnUnUseCheck(&g_AddOnRcu[0]);
}


void AutoInventoryReport(void)
{
	INT16U tcnt = 0;
//2016-01-18	INT8U  i = 0;
	ST_ProtocolPtr * InventoryPtr = NULL;
	ST_WRCSFrame * Send = NULL;//&nPtr->WRCSSend;
    ST_BodyFrame *sBody = NULL;//&Send->BodyFrame[0];


	//2016-11-01	if (g_SysSts->OduSts.InventoryFirstRecvFlag == TRUE)		// ODU Inventory 정보 받으면 //2015-04-06

	if ( ((GetiRoRcuType() == __MiBOS_IRO_SISO) && ((g_SysSts->OduSts.InventoryFirstRecvFlag[COMM_SERIAL] == TRUE) || (g_SysSts->OduSts.InventoryFirstRecvFlag[COMM_EHTERNET] == TRUE))) ||
	     ((GetiRoRcuType() == __MiBOS_IRO_MIMO) && ((g_SysSts->OduSts.InventoryFirstRecvFlag[COMM_SERIAL] == TRUE) || (g_SysSts->OduSts.InventoryFirstRecvFlag[COMM_EHTERNET] == TRUE)) && (g_SysSts->OduSts.InventoryFirstRecvFlag[COMM_EHTERNET_MIMO] == TRUE)) ) 
	{
		if (TimeOverCheck(TimerAutoInventory))
		{
			TimerCancel(TimerAutoInventory);

			if ( NULL == ( InventoryPtr = TK_ALLOC( ST_ProtocolPtr, 1) ) )
			{
				fw_dbg( D_INFO, VT_RED "InventoryPtr not memalloc \n" VT_END);
				return;
			}
	 	
		 	Send  = &InventoryPtr->WRCSSend;
	    	sBody = &Send->BodyFrame[0];
		
			tcnt = GenModuleAutoInformSts(TRUE, sBody->SubData);

			TopNodeRptCheck((INT8U *)&InventoryPtr->ip[0], (INT8U *)&InventoryPtr->SendNodeType);	

			RcodeSetFunc(RCODE_INT_REMS_REPORT, RCODE_PD_REMS, SET, InventoryPtr);
			GenBodyFrame(g_SysSts->SysSubID.Data[0], g_SysSts->SysSubID.Data[1], g_SysSts->SysSubID.Data[2], (INT8U *)sBody->SubData, tcnt, AutoModuleInformQue, InventoryPtr, 0, InventoryPtr->SendNodeType);

			if (DebugCheckFunc(DEBUG_3TH_AUTO_INVENTORY, DEBUG_2ND_RX_ENABLE)) InventoryPtr->WRCSSend.debug_st = ON;
			WRCS_ProDataAckTx(InventoryPtr);
			//InventoryPtr->WRCSSend.debug_st = OFF;
		
			TK_FREE(InventoryPtr);
		}
	}
}

void AddOnRcu_Recv_Check( void )
{
	int nReturn = ERR_FAIL;
	INT32U Ret = 0;
	INT8U i = 0;
	//INT16U j = 0;
	
	ST_Node_Packet * recv_packet = NULL;
	
	nReturn = transport_recv( &s_pQueue             , 
					          NP_ADDON_RCU          , ///NodePacketIndex[i]    , //NODE_PACKET_GUI,NODE_PACKET_GUI       ,//
					          &recv_packet          );

	if ( ERR_SUCCESS == nReturn )
	{
		if (DebugCheckFunc(NP_ADDON_RCU, DEBUG_2ND_RX_ENABLE))
		{
			fw_dbgf( D_TH_CK, "Recv np_type[%s], Length[%d] \n", Node_type_str(recv_packet->node.np_type), recv_packet->packet->length);
			//for(j=0; j < recv_packet->packet->length; j++) fw_dbg( D_TH_CK, "%02x ", (INT8U)recv_packet->packet->buf[j]);
			fw_dbghf( D_INFO, (BYTE*)&recv_packet->packet->buf[0], recv_packet->packet->length, 8, "" );
			fw_dbgf( D_TH_CK, "Recv Data End \n");
		}
		
		Ret = WRCS_ProtocolCheck( recv_packet->packet->length, (INT8U* )&recv_packet->packet->buf[0], &g_AddOnRcu[i]);

		if (Ret == TRUE)
		{
			g_AddOnRcu[i].SendNodeType = recv_packet->node.np_type;
			g_AddOnRcu[i].addr = recv_packet->node.addr;

			AddOnRcu_WRCS_ComCheck(&g_AddOnRcu[i], recv_packet);
			g_AddOnRcu[i].stx_cnt = 0x00;
			g_AddOnRcu[i].recv_step = STX_CHECK;

			if (DebugCheckFunc(NP_ADDON_RCU, DEBUG_2ND_RX_ENABLE))
			{
				fw_dbgf( D_TH_CK, "WRCS_ProtocolCheck[%d] \n", Ret);
				fw_dbgf( D_ERR, VT_GREEN " i[%d] recv_step[%d] \n" VT_END, i, g_UpNode[i].recv_step);
			}

			Ret = FALSE;
		}
		else
		{
			if (DebugCheckFunc(NP_ADDON_RCU, DEBUG_2ND_RX_ENABLE)) fw_dbgf( D_COM_CK, "i[%d] Ret %d : recv step %d \n", Ret, i, g_UpNode[i].recv_step );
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
		if( WRCS_ProtocolRxTimeOutCheck( &g_AddOnRcu[i], RECV_TIME_OVER ) == ERR_TIMEOUT )
		{
			if (DebugCheckFunc(NP_ADDON_RCU, DEBUG_2ND_RX_ENABLE)) fw_dbgf( D_ERR, VT_RED "[%d] GUI Recv Time out... \n" VT_END, i);
		}
		sys_sleep(1);
	}
}



void AddOnRcu_WRCS_ComCheck(ST_ProtocolPtr * nPtr, ST_Node_Packet * node_packet )
{
#if 1
//	INT8U DebugOn = TRUE;
	
	ST_WRCSFrame * Recv = &nPtr->WRCSRecv;
	ST_WRCSFrame * Send = &nPtr->WRCSSend;
	
    ST_BodyFrame *rBody = &Recv->BodyFrame[0];
    ST_BodyFrame *sBody = &Send->BodyFrame[0];

    INT16U Comm = WRCS_WhatRxComm(Recv);

	INT8U id0 = rBody->SubID[0];
	INT8U id1 = rBody->SubID[1];
	INT8U id2 = rBody->SubID[2];

	INT8U nullData = 0;
	NODE_PACKET_TYPE NodePacket = 0;
	INT8U Ret = 0;
	INT8U DstIp[4] = {0, 0, 0, 0};
	INT8U i = 0;
	INT16U tcnt = 0;
	INT8U ErrData = ACK;
	INT8U BarCodeData[1024] = {0,};
	INT16U BarCodeLen = 0;
	
#if 0
	INT8U i = 0;
	INT8U RoCascadeID = 0;
#endif
//	NODE_PACKET_TYPE NodePacket = 0;    


	if (DebugCheckFunc(NP_ADDON_RCU, DEBUG_2ND_RX_ENABLE)) 
	{
		fw_dbgf( D_COM_CK, VT_RED "Comm[0x%x] ID [0x%x][0x%x][0x%x],  Comm[0x%x] \n" VT_END, Comm, id0, id1, id2, Comm);
	}

	switch(Comm)
	{
		case BarCodeQue:
		{
			
			if (SubIDToEtcUnitIpInformation((ST_SubIDStr *)&rBody->SubID, COMM_EHTERNET, &NodePacket) == OWN_QRO_RET)	//다른 장비가 자신 RO 조회 요청Ethernet으로 조회 요청
			{	
	
				if (DebugCheckFunc(DEBUG_3TH_BAR_CODE, DEBUG_2ND_RX_ENABLE))
				{
					fw_dbgf( D_COM_CK, VT_GREEN "Comm[0x%x] SubLength[%d], codeLen[%d]\n" VT_END, Comm, rBody->SubLength,  rBody->SubData[0]);
					if(rBody->SubLength != 0) 
					{
						for ( i = 0; i < rBody->SubData[0]; i ++)
							fw_dbgf( D_COM_CK, VT_GREEN "[%d] data[%d]\n" VT_END, i, rBody->SubData[(1+i)]);
					}
				}
			
				if (rBody->SubLength == 0)		//조회 
				{
					if (DebugCheckFunc(DEBUG_3TH_BAR_CODE, DEBUG_2ND_RX_ENABLE))
					{
						fw_dbgf( D_COM_CK, VT_BLUE "Barcode Sts\n" VT_END);
					}
				}
				else	//설정 
				{
					if (DebugCheckFunc(DEBUG_3TH_BAR_CODE, DEBUG_2ND_RX_ENABLE))
					{
						fw_dbgf( D_COM_CK, VT_YELLOW "Barcode Set\n" VT_END);
					}
				
					if (rBody->SubData[0] > NODE_NAME_LEN) rBody->SubData[0] = NODE_NAME_LEN;
					memcpy((INT8U *)&g_IRoSts->SystemBarCode[0], (INT8U *)&rBody->SubData[1], rBody->SubData[0]);
					g_IRoSts->SystemBarCodeLen = rBody->SubData[0];
					WriteEEprom(Bp_SystemBarCodeLen, rBody->SubData[0]);
					for ( i = 0 ; (i < rBody->SubData[0]) && (i < NODE_NAME_LEN); i++)
					{
						WriteEEprom(Bp_SystemBarCode + i, rBody->SubData[(1+i)]);
					}
				}

				BarCodeRspsFunc(BarCodeData, &BarCodeLen);
				RcodeSetFunc(rBody->RCode.Data, 0, RESET, nPtr);		// Recv Rsps
				GenBodyFrame(id0, id1, id2, BarCodeData, BarCodeLen, BarCodeQue, nPtr, 0, node_packet->node.np_type);		
				if (DebugCheckFunc(node_packet->node.np_type, DEBUG_2ND_RX_ENABLE)) 
					nPtr->WRCSSend.debug_st = ON;
				WRCS_ProDataAckTx(nPtr);

			}
			else //if (SetDirection(DIRECTION_RETURN, NULL) == PcSer)//PC에서 다른 장비 조회 요청한 응답
			{
				nPtr->SendNodeType = SetDirection(DIRECTION_BAR_CODE, nullData, TRUE);

				if (nPtr->SendNodeType == NP_UDP_UNDEFINE)	//UDP GUI ,  다른곳에서 응답 올릴 없음.
				{
					for ( i = 0; i < 4; i++) nPtr->ip[i] = g_SysSts->SetDirect_BarCodeIp[i];				//Src IP Backup
				}
				else 										//Serial GUI ,  다른곳에서 응답 올릴 없음.
				{
					for ( i = 0; i < 4; i++) nPtr->ip[i] = 0x00;								// Serial GUI. 
					nPtr->SendNodeType = NP_SERIAL_GUI;
				}
				
				RcodeSetFunc(g_SysSts->SetDirect_BarCodeRcode, 0, RESET, nPtr);		// Recv Rsps
				GenBodyFrame(id0, id1, id2, (INT8U *)rBody->SubData, rBody->SubLength, Comm, nPtr, 0, nPtr->SendNodeType);
				if (DebugCheckFunc(NP_ADDON_RCU, DEBUG_2ND_RX_ENABLE)) nPtr->WRCSSend.debug_st = ON;
				WRCS_ProDataAckTx(nPtr);				

				//fw_dbgf( D_COM_CK, VT_GREEN "SendNodeType[%d] \n" VT_END, nPtr->SendNodeType);
			}
		}
		break;

		case FwUpdateQue:
		{
			
			if (SubIDToEtcUnitIpInformation((ST_SubIDStr *)&rBody->SubID, COMM_EHTERNET, &NodePacket) == OWN_QRO_RET)	//다른 장비가 자신 RO 조회 요청Ethernet으로 조회 요청
			{	
	
				ErrData = FwApplyFunc((INT8U *)&rBody->SubData[0], nPtr);

				RcodeSetFunc(rBody->RCode.Data, 0, RESET, nPtr);		// Recv Rsps
				GenBodyFrame(id0, id1, id2, &ErrData, 1, FwUpdateQue, nPtr, 0, node_packet->node.np_type);//NodePacket);	
				if (DebugCheckFunc(node_packet->node.np_type, DEBUG_2ND_RX_ENABLE)) nPtr->WRCSSend.debug_st = ON; 
				WRCS_ProDataAckTx(nPtr);
				//nPtr->WRCSSend.debug_st = OFF;	

			}
			else //if (SetDirection(DIRECTION_RETURN, NULL) == PcSer)//PC에서 다른 장비 조회 요청한 응답
			{
				nPtr->SendNodeType = SetDirection(DIRECTION_FW_APPLY, nullData, TRUE);

				if (nPtr->SendNodeType == NP_UDP_UNDEFINE)	//UDP GUI ,  다른곳에서 응답 올릴 없음.
				{
					for ( i = 0; i < 4; i++) nPtr->ip[i] = g_SysSts->SetDirect_FwApplyIp[i];				//Src IP Backup
				}
				else 										//Serial GUI ,  다른곳에서 응답 올릴 없음.
				{
					for ( i = 0; i < 4; i++) nPtr->ip[i] = 0x00;								// Serial GUI. 
					nPtr->SendNodeType = NP_SERIAL_GUI;
				}
				
				RcodeSetFunc(g_SysSts->SetDirect_FwApplyRcode, 0, RESET, nPtr);		// Recv Rsps
				GenBodyFrame(id0, id1, id2, (INT8U *)rBody->SubData, rBody->SubLength, Comm, nPtr, 0, nPtr->SendNodeType);
				if (DebugCheckFunc(NP_ADDON_RCU, DEBUG_2ND_RX_ENABLE)) nPtr->WRCSSend.debug_st = ON;
				WRCS_ProDataAckTx(nPtr);				

				//fw_dbgf( D_COM_CK, VT_GREEN "SendNodeType[%d] \n" VT_END, nPtr->SendNodeType);
			}
		}
		break;
	
#ifdef NEVER
		case FwUpdateQue:
		{
			ErrData = FwApplyFunc((INT8U *)&rBody->SubData[0], nPtr);

			RcodeSetFunc(rBody->RCode.Data, 0, RESET, nPtr);		// Recv Rsps
			GenBodyFrame(id0, id1, id2, &ErrData, 1, FwUpdateQue, nPtr, 0, node_packet->node.np_type);//NodePacket);	
			if (DebugCheckFunc(node_packet->node.np_type, DEBUG_2ND_RX_ENABLE)) nPtr->WRCSSend.debug_st = ON; 
			WRCS_ProDataAckTx(nPtr);
			//nPtr->WRCSSend.debug_st = OFF;		
		}
		break;	
#endif /* NEVER */
		case StatusQue:
		{
#if 0
			if (IPCompare((const char *)&g_SysSts->OduSts.IpConflictCheckIP[0], (const char *)&node_packet->node.ip[0]))	
			{
				g_SysSts->OduSts.IpConflictCheck = TRUE;

				//if (DebugCheckFunc(DEBUG_3TH_ID_INIT_SET, DEBUG_2ND_TX_ENABLE))
				{
					fw_dbgf( D_COM_CK, VT_RED "IP Conflct Rsps Check IP[%d][%d][%d][%d] Recv IP[%d][%d][%d][%d]\n" VT_END, 
											g_SysSts->OduSts.IpConflictCheckIP[0], g_SysSts->OduSts.IpConflictCheckIP[1],
											g_SysSts->OduSts.IpConflictCheckIP[2], g_SysSts->OduSts.IpConflictCheckIP[3],
											node_packet->node.ip[0], node_packet->node.ip[1],
											node_packet->node.ip[2], node_packet->node.ip[3]);
				}
			}	
#endif
			
			if (SubIDToEtcUnitIpInformation((ST_SubIDStr *)&rBody->SubID, COMM_EHTERNET, &NodePacket) == OWN_QRO_RET)	//다른 장비가 자신 RO 조회 요청Ethernet으로 조회 요청
			{	
				RcodeSetFunc(rBody->RCode.Data, 0, RESET, nPtr);		// Recv Rsps
				GenRepAidIRoSts(AID_TYPE_ALL, node_packet->node.np_type, id0, id1, id2, Comm, (INT8U *)sBody->SubData, nPtr);
			}
			else //if (SetDirection(DIRECTION_RETURN, NULL) == PcSer)//PC에서 다른 장비 조회 요청한 응답
			{
				nPtr->SendNodeType = SetDirection(DIRECTION_STATUS, nullData, TRUE);

				if (nPtr->SendNodeType == NP_UDP_UNDEFINE)	//UDP GUI ,  다른곳에서 응답 올릴 없음.
				{
					for ( i = 0; i < 4; i++) nPtr->ip[i] = g_SysSts->SetDirect_Src_StatusIp[i];				//Src IP Backup
				}
				else 										//Serial GUI ,  다른곳에서 응답 올릴 없음.
				{
					for ( i = 0; i < 4; i++) nPtr->ip[i] = 0x00;								// Serial GUI. 
					nPtr->SendNodeType = NP_SERIAL_GUI;
				}
				
				//Tree Update
				NodeTreeUpdate(Recv);
				RcodeSetFunc(g_SysSts->SetDirect_Src_StatusRcode, 0, RESET, nPtr);		// Recv Rsps
				GenBodyFrame(id0, id1, id2, (INT8U *)rBody->SubData, rBody->SubLength, Comm, nPtr, 0, nPtr->SendNodeType);
				if (DebugCheckFunc(NP_ADDON_RCU, DEBUG_2ND_RX_ENABLE)) nPtr->WRCSSend.debug_st = ON;
				WRCS_ProDataAckTx(nPtr);				

				//fw_dbgf( D_COM_CK, VT_GREEN "SendNodeType[%d] \n" VT_END, nPtr->SendNodeType);
			}

		}
		break;
		
		case ControlQue:
		case HiddenCtrlQue:		//2017-07-03 Hidden Ctrl
//		case PldCtrlQue:
		{
			// QRO Control Rsps

			if (SubIDToEtcUnitIpInformation((ST_SubIDStr *)&rBody->SubID, COMM_EHTERNET, &NodePacket) == OWN_QRO_RET)	//다른 장비가 자신 RO 조회 요청Ethernet으로 조회 요청
			{
				AnalyzeAidData(nPtr, node_packet, TRUE);
				CwOnOffCtrl();
				//GenRepAidQMROSts(AID_TYPE_ALL,  node_packet->node.np_type, g_SysSts->SysSubID.Data[0], g_SysSts->SysSubID.Data[1], g_SysSts->SysSubID.Data[2], Comm, (INT8U *)sBody->SubData, nPtr);
				//2016-09-09	sys_sleep(500);
				MdlCtrlRspsCheck();		//2016-09-09

				RcodeSetFunc(rBody->RCode.Data, 0, RESET, nPtr);		// Recv Rsps
				GenRepAidIRoSts(AID_TYPE_ALL,  node_packet->node.np_type, id0, id1, id2, Comm, (INT8U *)sBody->SubData, nPtr);

#ifdef NEVER	//2016-08-17 check 삭제
				if (g_SysSts->DelaySts.RoDelaySetFlag)		//QRO에서 제어시 설정.
				{
					AutoDelaySetValInit();		//자동 보정 Delay 설정 초기화.

					if (DebugCheckFunc(DEBUG_3TH_DELAY, DEBUG_2ND_TX_ENABLE)) 
					{
						fw_dbgf( D_INFO, VT_MAGENTA "AutoDelaySetValInit\n" VT_END);
					}
//2015-05-28					TimerRegist(TimerDelayAlarm, Time1Sec*10L);
					
					if (g_SysSts->SysSubID.QEMHS == TOP_NODE_QEMHS)
					{
						for (i = 0; i < 4; i++ ) nPtr->ip[i] = g_NodeMappingTable[NP_QEMHS_RCU].ip[i];
						nPtr->SendNodeType = NP_QEMHS_RCU;
					}
					else
					{
						for (i = 0; i < 4; i++ ) nPtr->ip[i] = g_NodeMappingTable[NP_QMHS_RCU].ip[i];
						nPtr->SendNodeType = NP_QMHS_RCU;
					}
					GenBodyFrame(g_SysSts->SysSubID.Data[0], g_SysSts->SysSubID.Data[1], g_SysSts->SysSubID.Data[2], NULL, 0, DELAY_SET_CMD, nPtr, 0, nPtr->SendNodeType);
					if (DebugCheckFunc(NP_ADDON_RCU, DEBUG_2ND_RX_ENABLE)) nPtr->WRCSSend.debug_st = ON;
					WRCS_ProDataAckTx(nPtr);

					g_SysSts->DelaySts.RoDelaySetFlag = FALSE;//LEW2012_08_17 원복
					g_SysSts->DelaySts.RoDelayOduSetFlag = TRUE;			//	측정후 ODU Ctrl 하기 위해서 Flag SET
				}
#endif /* NEVER */
				make_command_event_log(&nPtr->WRCSRecv);
			}
			else //if (SetDirection(DIRECTION_RETURN, NULL) == PcSer)//PC에서 다른 장비 조회 요청한 응답
			{
				nPtr->SendNodeType = SetDirection(DIRECTION_CONTROL, nullData, TRUE);

				if (nPtr->SendNodeType == NP_UDP_UNDEFINE)	//UDP GUI ,  다른곳에서 응답 올릴 없음.
				{
					for ( i = 0; i < 4; i++) nPtr->ip[i] = g_SysSts->SetDirect_Src_ControlIp[i];				//Src IP Backup
				}
				else 																							//Serial GUI ,  다른곳에서 응답 올릴 없음.
				{
					for ( i = 0; i < 4; i++) nPtr->ip[i] = 0x00;												// Serial GUI. 
					nPtr->SendNodeType = NP_SERIAL_GUI;
				}
				
				//Tree Update
				NodeTreeUpdate(Recv);
				RcodeSetFunc(g_SysSts->SetDirect_Src_ControlRcode, 0, RESET, nPtr);		// Recv Rsps
				GenBodyFrame(id0, id1, id2, (INT8U *)rBody->SubData, rBody->SubLength, Comm, nPtr, 0, nPtr->SendNodeType);
				if (DebugCheckFunc(NP_ADDON_RCU, DEBUG_2ND_RX_ENABLE)) nPtr->WRCSSend.debug_st = ON;
				WRCS_ProDataAckTx(nPtr);				

				//fw_dbgf( D_COM_CK, VT_GREEN "SendNodeType[%d] \n" VT_END, nPtr->SendNodeType);
			}
		}
		break;		


		case TableSetQue:
		case TableStsQue:
		{
			if (SubIDToIpInformation((ST_SubIDStr *)&rBody->SubID, DstIp, COMM_SERIAL, &NodePacket) == OWN_QRO_RET)	
			{
				SetDirection(DIRECTION_TABLE, nPtr->SendNodeType, FALSE);
				for ( i = 0; i < 4; i++) g_SysSts->SetDirect_TalbeIp[i] = node_packet->node.ip[i];
				g_SysSts->SetDirect_TalbeRcode = rBody->RCode.Data;										//Backup
				if (TableInxCheck(rBody->SubData[0]) == DTU_SISO)
				{
					for ( i = 0; i < 4; i++) nPtr->ip[i] = g_IRoSts->FpgaIP[DTU_SISO][i];
					GenBodyFrame(id0, id1, id2, (INT8U *)rBody->SubData, rBody->SubLength, Comm, nPtr, 0, NP_ADDON_DIGITAL);		//SISO ODU
					if (DebugCheckFunc(node_packet->node.np_type, DEBUG_2ND_RX_ENABLE)) nPtr->WRCSSend.debug_st = ON;
					WRCS_ProDataAckTx(nPtr);				
				}
				else if (TableInxCheck(rBody->SubData[0]) == DTU_MIMO)
				{
					for ( i = 0; i < 4; i++) nPtr->ip[i] = g_IRoSts->FpgaIP[DTU_MIMO][i];
					GenBodyFrame(id0, id1, id2, (INT8U *)rBody->SubData, rBody->SubLength, Comm, nPtr, 0, NP_IRO_DIGITAL_MIMO);		//MIMO ODU
					if (DebugCheckFunc(node_packet->node.np_type, DEBUG_2ND_RX_ENABLE)) nPtr->WRCSSend.debug_st = ON;
					WRCS_ProDataAckTx(nPtr);				
				}
#if 1	//2018-05-29 2018 PNCR	//2018-01-18 
				else if ((TableInxCheck(rBody->SubData[0]) == DTU_SISO_AMP_TBL) || (TableInxCheck(rBody->SubData[0]) == DTU_MIMO_AMP_TBL))
				{
					Response_Table(nPtr);
				}
#endif				

			}
			//2016-08-17 check 삭제  iRO에서 다른 iRO 요청할 일 없다 

			//semgrep

		}
		break;
		
		case WaveGraphQue:
		{
			nPtr->SendNodeType = SetDirection(DIRECTION_GRAPH, nullData, TRUE);
			GenBodyFrame(id0, id1, id2, (INT8U *)rBody->SubData, rBody->SubLength, Comm, nPtr, 0, nPtr->SendNodeType);
			if (DebugCheckFunc(NP_ADDON_RCU, DEBUG_2ND_RX_ENABLE)) nPtr->WRCSSend.debug_st = ON;
			WRCS_ProDataAckTx(nPtr);	
			
		}
		break;

		case DDRWaveGraphQue:
		{
			INT8U SendData[10] = {0,};
			INT8U RoCascadeID = 0;
			INT8U NullData = 0;
			INT8U ErrSts = 0x04;		//장치 없음
			
			Ret = SubIDToIpInformation((ST_SubIDStr *)&rBody->SubID, DstIp, COMM_EHTERNET, &NodePacket); 

			if (WrcsWaveTypeToDigitalWaveType(rBody->SubData[0] , &NullData) == FALSE)
			{
				GenBodyFrame(id0, id1, id2, &ErrSts, 1, ErrorCmd, nPtr, 0, nPtr->SendNodeType);
				if (DebugCheckFunc(NP_ADDON_RCU, DEBUG_2ND_RX_ENABLE)) nPtr->WRCSSend.debug_st = ON;
				WRCS_ProDataAckTx(nPtr);
			}
			SetDirection(DIRECTION_DDR_GRAPH, nPtr->SendNodeType, FALSE);
			
			
			if (Ret == OWN_QRO_RET)		
			{
				if (DebugCheckFunc(NP_ADDON_RCU, DEBUG_2ND_RX_ENABLE)) fw_dbgf( D_PRO_CK, VT_MAGENTA "DDRWaveGraphQue Recv SubLength[%d] \n" VT_END, rBody->SubLength);
				for ( i = 0; i < 4; i++) g_SysSts->SetDirect_GraphIp[i] = node_packet->node.ip[i];
				if (DebugCheckFunc(NP_ADDON_RCU, DEBUG_2ND_RX_ENABLE)) fw_dbgf( D_PRO_CK, VT_MAGENTA "SetDirect_GraphIp[%d][%d][%d][%d]\n" VT_END, g_SysSts->SetDirect_GraphIp[0], g_SysSts->SetDirect_GraphIp[1], g_SysSts->SetDirect_GraphIp[2], g_SysSts->SetDirect_GraphIp[3]);
			
				memcpy((INT8U *)&g_WaveSts->Type, (INT8U *)&rBody->SubData[0], rBody->SubLength);		//Wrcs Protocol Data

				if ( g_SysSts->OduSts.CurrWaveType != g_WaveSts->Type)
				{
					g_SysSts->OduSts.CurrWaveType = g_WaveSts->Type;
					clear_buffer();
				}

				//Type에 따라 QRO에 폴링.
				if (WaveGraphQRORqst(g_WaveSts->Type) == TRUE)		//QRO 
				{
					if (WrcsWaveTypeToDigitalWaveType(rBody->SubData[0] , (INT8U *)&g_SysSts->OduSts.WaveDataType))
					{
						g_SysSts->OduSts.WaveDataFlag = TRUE;		// DDR Wave Grapth 요청 
						//Type
						SendData[0] = g_SysSts->OduSts.WaveDataType;		

						//Block ID
						g_SysSts->OduSts.WaveDataBlockID = 0x00;			//Clear
						SendData[1] = g_SysSts->OduSts.WaveDataBlockID;		


						RoCascadeID = g_SysSts->SysSubID.QRO % QRO_MAX;
						if (DebugCheckFunc(NP_ADDON_RCU, DEBUG_2ND_RX_ENABLE)) fw_dbgf( D_PRO_CK, VT_MAGENTA "RoCascadeID[%d] \n" VT_END, RoCascadeID);
						//IP 
						//memcpy((INT8U *)&g_QroRcu[RoCascadeID].ip[0], (INT8U *)&g_SysSts->IPSts.OwnIp.IpAddr[0], 3);
						for ( i = 0; i < 3; i++) g_QroRcu[RoCascadeID].ip[i] = g_SysSts->IPSts.OwnIp.IpAddr[i];
						g_QroRcu[RoCascadeID].ip[3] = g_SysSts->IPSts.OwnIp.IpAddr[3] - 10;
						
						GenBodyFrame((id0 & 0x3F), id1, id2, SendData, 2, WaveGraphQue, &g_QroRcu[RoCascadeID], 0, NP_QRO_RCU);
						if (DebugCheckFunc(NP_ADDON_RCU, DEBUG_2ND_RX_ENABLE)) g_QroRcu[RoCascadeID].WRCSSend.debug_st = ON;
						WRCS_ProDataAckTx(&g_QroRcu[RoCascadeID]);	
						//2016-09-06	g_QroRcu[RoCascadeID].WRCSSend.debug_st = OFF;

						
						//memcpy((INT8U *)&g_WaveSts->Type, (INT8U *)rBody->SubData, rBody->SubLength);		//Wrcs Protocol Data

						g_SysSts->OduSts.WaveDatSubID[0] = id0;	
						g_SysSts->OduSts.WaveDatSubID[1] = id1;	
						g_SysSts->OduSts.WaveDatSubID[2] = id2;	
						//g_SysSts->OduSts.WaveDataStep = WAVE_GRAPH_DATA_1ST_RSPS;

						if (DebugCheckFunc(NP_ADDON_RCU, DEBUG_2ND_RX_ENABLE)) fw_dbgf( D_PRO_CK, VT_YELLOW "DDRWaveGraphQue RO -> Unit[%d], ip [%d][%d][%d][%d] \n" VT_END, NP_QRO_RCU, g_QroRcu[RoCascadeID].ip[0],g_QroRcu[RoCascadeID].ip[1],g_QroRcu[RoCascadeID].ip[2],g_QroRcu[RoCascadeID].ip[3]);
					}
					
				}
				else	//add on Digital
				{
					if (WrcsWaveTypeToDigitalWaveType(rBody->SubData[0] , (INT8U *)&g_SysSts->OduSts.WaveDataType))
					{
						g_SysSts->OduSts.WaveDataFlag = TRUE;		// DDR Wave Grapth 요청 
						//Type
						SendData[0] = g_SysSts->OduSts.WaveDataType;		

						//Block ID
						g_SysSts->OduSts.WaveDataBlockID = 0x00;			//Clear
						SendData[1] = g_SysSts->OduSts.WaveDataBlockID;		


						RoCascadeID = g_SysSts->SysSubID.QRO % QRO_MAX;
						if (DebugCheckFunc(NP_ADDON_RCU, DEBUG_2ND_RX_ENABLE)) fw_dbgf( D_PRO_CK, VT_MAGENTA "RoCascadeID[%d] \n" VT_END, RoCascadeID);
						//IP 
						//memcpy((INT8U *)&g_QroRcu[RoCascadeID].ip[0], (INT8U *)&g_SysSts->IPSts.OwnIp.IpAddr[0], 3);
#if 0
						for ( i = 0; i < 3; i++) g_AddOnDig[RoCascadeID].ip[i] = g_SysSts->IPSts.OwnIp.IpAddr[i];
						g_AddOnDig[RoCascadeID].ip[3] = g_SysSts->IPSts.OwnIp.IpAddr[3] + 50;
#endif
						for ( i = 0; i < 4; i++) g_AddOnDig[RoCascadeID].ip[i] = g_IRoSts->FpgaIP[DTU_SISO][i];
						
						GenBodyFrame((id0 & 0x3F), id1, id2, SendData, 2, WaveGraphQue, &g_AddOnDig[RoCascadeID], 0, NP_ADDON_DIGITAL);
						if (DebugCheckFunc(NP_ADDON_RCU, DEBUG_2ND_RX_ENABLE)) g_AddOnDig[RoCascadeID].WRCSSend.debug_st = ON;
						WRCS_ProDataAckTx(&g_AddOnDig[RoCascadeID]);	
						//2016-09-06	g_AddOnDig[RoCascadeID].WRCSSend.debug_st = OFF;

						
						//memcpy((INT8U *)&g_WaveSts->Type, (INT8U *)rBody->SubData, rBody->SubLength);		//Wrcs Protocol Data

						g_SysSts->OduSts.WaveDatSubID[0] = id0;	
						g_SysSts->OduSts.WaveDatSubID[1] = id1;	
						g_SysSts->OduSts.WaveDatSubID[2] = id2;	
						//g_SysSts->OduSts.WaveDataStep = WAVE_GRAPH_DATA_1ST_RSPS;

						if (DebugCheckFunc(NP_ADDON_RCU, DEBUG_2ND_RX_ENABLE)) fw_dbgf( D_PRO_CK, VT_YELLOW "DDRWaveGraphQue RO -> ADD ON DIG[%d], ip [%d][%d][%d][%d] \n" VT_END, NP_ADDON_DIGITAL, g_AddOnDig[RoCascadeID].ip[0],g_AddOnDig[RoCascadeID].ip[1],g_AddOnDig[RoCascadeID].ip[2],g_AddOnDig[RoCascadeID].ip[3]);
					}
				}
			}
			else	//다른 node WaveGraphQue 조회. 자기 ID 아니면 계산된 IP 로 전송.						
			{
				GenBodyFrame(id0, id1, id2, (INT8U *)rBody->SubData, rBody->SubLength, Comm, nPtr, 0, NP_SERIAL_GUI);
				if (DebugCheckFunc(NP_ADDON_RCU, DEBUG_2ND_RX_ENABLE)) nPtr->WRCSSend.debug_st = ON;
				WRCS_ProDataAckTx(nPtr);	

			}	
		}		
		break;

		case ModuleInformStsQue:	
		{
			Ret = SubIDToIpInformation((ST_SubIDStr *)&rBody->SubID, DstIp, COMM_EHTERNET, &NodePacket); 

			if (DebugCheckFunc(NP_ADDON_RCU, DEBUG_2ND_RX_ENABLE)) fw_dbgf( D_COM_CK, "ModuleInformStsQue [%d] SendNodeType[%d]\n", Ret, NodePacket);
			
			if (Ret == OWN_QRO_RET)
			{
				tcnt = GenModuleAutoInformSts(TRUE, sBody->SubData);
				RcodeSetFunc(rBody->RCode.Data, 0, RESET, nPtr);		// Recv Rsps
				GenBodyFrame(id0, id1, id2, (INT8U *)sBody->SubData, tcnt, Comm, nPtr, 0, nPtr->SendNodeType);//NodePacket);
				nPtr->WRCSSend.debug_st = ON;
				WRCS_ProDataAckTx(nPtr);
				//2016-09-06	nPtr->WRCSSend.debug_st = OFF;
			}
			else		
			{
				RcodeSetFunc(RCODE_MiBOS, 0, RESET, nPtr);		// Rsps -> PC : Rcode RCODE_MiBOS
				GenBodyFrame(id0, id1, id2, (INT8U *)rBody->SubData, rBody->SubLength, Comm, nPtr, 0, NP_SERIAL_GUI);
				if (DebugCheckFunc(NP_ADDON_RCU, DEBUG_2ND_RX_ENABLE)) nPtr->WRCSSend.debug_st = ON;
				WRCS_ProDataAckTx(nPtr);	
			}
		}
		break;
			
		case ModuleInformSetQue:
		{
			ST_ModuleInformCtrlFlag *InventoryFlag = (ST_ModuleInformCtrlFlag *)&rBody->SubData[0];
			INT16U tcnt = 0;
			
			Ret = SubIDToIpInformation((ST_SubIDStr *)&rBody->SubID, DstIp, COMM_EHTERNET, &NodePacket); 
			
			if (Ret == OWN_QRO_RET)
			{
				if (InventoryFlag->RCU)
				{
					Inform_CtrlDataCopy((ST_ModuleInformCtrl *)&rBody->SubData[2]);
				}
				else if (InventoryFlag->DTU_S)
				{
					memcpy((INT8U *)&g_OduCtrl[DTU_SISO].Inventory, (INT8U *)&rBody->SubData[2], sizeof(ST_ModuleInformCtrl)); 
					g_OduCtrl[DTU_SISO].Flag.Inventory = SET;
					MdlCtrlWaitFunc(&g_SysSts->OduSts.OduRxTimeOutVal[COMM_SERIAL], &g_SysSts->SecSts.InventoryCtrlFlag, TimerInventoryDtuSisoCtrl);
				}
				else if (InventoryFlag->DTU_M)
				{
					memcpy((INT8U *)&g_OduCtrl[DTU_MIMO].Inventory, (INT8U *)&rBody->SubData[2], sizeof(ST_ModuleInformCtrl)); 
					g_OduCtrl[DTU_MIMO].Flag.Inventory = SET;
					MdlCtrlWaitFunc(&g_SysSts->OduSts.OduRxTimeOutVal[DTU_MIMO], &g_SysSts->SecSts.InventoryCtrlFlag, TimerInventoryDtuMimoCtrl);
				}					
#ifdef NEVER
				else if (InventoryFlag->DTU_S)
				{
					if ((ODUCommTransmitData((INT8U *)&rBody->SubData[2], sizeof(ST_ModuleInformCtrl), ModuleInformSetQue, nPtr)) == TRUE)
					{
						MdlCtrlWaitFunc(&g_SysSts->OduSts.OduRxTimeOutVal[COMM_SERIAL], &g_SysSts->SecSts.InventoryCtrlFlag, TimerInventoryDtuSisoCtrl);
					}
				}
				else if (InventoryFlag->DTU_M)
				{
					if ((ODUCommTransmitData((INT8U *)&rBody->SubData[2], sizeof(ST_ModuleInformCtrl), ModuleInformSetQue, nPtr)) == TRUE)
					{
						MdlCtrlWaitFunc(&g_SysSts->OduSts.OduRxTimeOutVal[DTU_MIMO], &g_SysSts->SecSts.InventoryCtrlFlag, TimerInventoryDtuMimoCtrl);
					}
				}				
#endif /* NEVER */
				else if (InventoryFlag->PSU)
				{
					memcpy((INT8U *)&g_PsuCtrl->InventoryData, (INT8U *)&rBody->SubData[2], sizeof(ST_ModuleInformCtrl)); 
					g_PsuCtrl->Flag.InventoryData = SET;
					MdlCtrlWaitFunc(&g_SysSts->PsuSts.RxTimeOutVal, &g_SysSts->PsuSts.InventoryCtrlFlag, TimerInventoryPsuCtrl);
				}
				else if (InventoryFlag->PAU_WLTE21_S)
				{
					memcpy((INT8U *)&g_PauCtrl[PAU_WLTE21_S_INX].Amp_Ctrl.InventoryData, (INT8U *)&rBody->SubData[2], sizeof(ST_ModuleInformCtrl)); 
					g_PauCtrl[PAU_WLTE21_S_INX].Amp_Ctrl.Flag.InventoryData = SET;
					MdlCtrlWaitFunc(&g_SysSts->AmpSts.RxTimeOutVal[PAU_WLTE21_S_INX], &g_SysSts->AmpSts.InventoryCtrlFlag[PAU_WLTE21_S_INX], TimerInventoryPau_WLte21_SCtrl);
				}
				else if (InventoryFlag->PAU_2G_LTE08_S)
				{
					memcpy((INT8U *)&g_PauCtrl[PAU_2G_LTE08_S_INX].Amp_Ctrl.InventoryData, (INT8U *)&rBody->SubData[2], sizeof(ST_ModuleInformCtrl)); 
					g_PauCtrl[PAU_2G_LTE08_S_INX].Amp_Ctrl.Flag.InventoryData = SET;
					MdlCtrlWaitFunc(&g_SysSts->AmpSts.RxTimeOutVal[PAU_2G_LTE08_S_INX], &g_SysSts->AmpSts.InventoryCtrlFlag[PAU_2G_LTE08_S_INX], TimerInventoryPau_2G_Lte08_SCtrl);
				}
				else if (InventoryFlag->PAU_LTE18_S)
				{
					memcpy((INT8U *)&g_PauCtrl[PAU_LTE18_S_INX].Amp_Ctrl.InventoryData, (INT8U *)&rBody->SubData[2], sizeof(ST_ModuleInformCtrl)); 
					g_PauCtrl[PAU_LTE18_S_INX].Amp_Ctrl.Flag.InventoryData = SET;
					MdlCtrlWaitFunc(&g_SysSts->AmpSts.RxTimeOutVal[PAU_LTE18_S_INX], &g_SysSts->AmpSts.InventoryCtrlFlag[PAU_LTE18_S_INX], TimerInventoryPau_Lte18_SCtrl);
				}
				else if (InventoryFlag->PAU_LTE26_S)
				{
					memcpy((INT8U *)&g_PauCtrl[PAU_LTE26_S_INX].Amp_Ctrl.InventoryData, (INT8U *)&rBody->SubData[2], sizeof(ST_ModuleInformCtrl)); 
					g_PauCtrl[PAU_LTE26_S_INX].Amp_Ctrl.Flag.InventoryData = SET;
					MdlCtrlWaitFunc(&g_SysSts->AmpSts.RxTimeOutVal[PAU_LTE26_S_INX], &g_SysSts->AmpSts.InventoryCtrlFlag[PAU_LTE26_S_INX], TimerInventoryPau_Lte26_SCtrl);
				}
				else if (InventoryFlag->PAU_WLTE21_M)
				{
					memcpy((INT8U *)&g_PauCtrl[PAU_WLTE21_M_INX].Amp_Ctrl.InventoryData, (INT8U *)&rBody->SubData[2], sizeof(ST_ModuleInformCtrl)); 
					g_PauCtrl[PAU_WLTE21_M_INX].Amp_Ctrl.Flag.InventoryData = SET;
					MdlCtrlWaitFunc(&g_SysSts->AmpSts.RxTimeOutVal[PAU_WLTE21_M_INX], &g_SysSts->AmpSts.InventoryCtrlFlag[PAU_WLTE21_M_INX], TimerInventoryPau_WLte21_MCtrl);
				}
				else if (InventoryFlag->PAU_LTE08_M)
				{
					memcpy((INT8U *)&g_PauCtrl[PAU_LTE08_M_INX].Amp_Ctrl.InventoryData, (INT8U *)&rBody->SubData[2], sizeof(ST_ModuleInformCtrl)); 
					g_PauCtrl[PAU_LTE08_M_INX].Amp_Ctrl.Flag.InventoryData = SET;
					MdlCtrlWaitFunc(&g_SysSts->AmpSts.RxTimeOutVal[PAU_LTE08_M_INX], &g_SysSts->AmpSts.InventoryCtrlFlag[PAU_LTE08_M_INX], TimerInventoryPau_Lte08_MCtrl);
				}
				else if (InventoryFlag->PAU_LTE18_M)
				{
					memcpy((INT8U *)&g_PauCtrl[PAU_LTE18_M_INX].Amp_Ctrl.InventoryData, (INT8U *)&rBody->SubData[2], sizeof(ST_ModuleInformCtrl)); 
					g_PauCtrl[PAU_LTE18_M_INX].Amp_Ctrl.Flag.InventoryData = SET;
					MdlCtrlWaitFunc(&g_SysSts->AmpSts.RxTimeOutVal[PAU_LTE18_M_INX], &g_SysSts->AmpSts.InventoryCtrlFlag[PAU_LTE18_M_INX], TimerInventoryPau_Lte18_MCtrl);
				}
				else if (InventoryFlag->PAU_LTE26_M)
				{
					memcpy((INT8U *)&g_PauCtrl[PAU_LTE26_M_INX].Amp_Ctrl.InventoryData, (INT8U *)&rBody->SubData[2], sizeof(ST_ModuleInformCtrl)); 
					g_PauCtrl[PAU_LTE26_M_INX].Amp_Ctrl.Flag.InventoryData = SET;
					MdlCtrlWaitFunc(&g_SysSts->AmpSts.RxTimeOutVal[PAU_LTE26_M_INX], &g_SysSts->AmpSts.InventoryCtrlFlag[PAU_LTE26_M_INX], TimerInventoryPau_Lte26_MCtrl);
				}

				tcnt = GenModuleAutoInformSts(FALSE, sBody->SubData);
				RcodeSetFunc(rBody->RCode.Data, 0, RESET, nPtr);		// Recv Rsps
				GenBodyFrame(id0, id1, id2, (INT8U *)sBody->SubData, tcnt, Comm, nPtr, 0, nPtr->SendNodeType);
				if (DebugCheckFunc(NP_ADDON_RCU, DEBUG_2ND_RX_ENABLE)) nPtr->WRCSSend.debug_st = ON;
				WRCS_ProDataAckTx(nPtr);
				sys_sleep(100);
				
			}
			else		//자기 아니면 Ethernet으로 전송.
			{
				RcodeSetFunc(RCODE_MiBOS, 0, RESET, nPtr);		// Rsps -> PC : Rcode RCODE_MiBOS
				GenBodyFrame(id0, id1, id2, (INT8U *)rBody->SubData, rBody->SubLength, Comm, nPtr, 0, NP_SERIAL_GUI);
				if (DebugCheckFunc(NP_ADDON_RCU, DEBUG_2ND_RX_ENABLE)) nPtr->WRCSSend.debug_st = ON;
				WRCS_ProDataAckTx(nPtr);	

			}
		}
		break;

		case DownloadCMD:
		case DownloadCMDConfirm:
		case DownLoadData:
		case DownLoadDataConfirm:	
		case DownloadCMD_UpdateTime:	
		{
			Ret = SubIDToIpInformation((ST_SubIDStr *)&rBody->SubID, DstIp, COMM_SERIAL, &NodePacket); 
			
			if (Ret == OWN_QRO_RET)		//PC RO 자기 ID 바로 다운로드
			{
				WRCS_DownLoadGiveupTimerSet(C_DL_TOTAL_MDL_INX_MAX);	//Rcu Download all Stop	TRUE);
				if (DebugCheckFunc(NP_ADDON_RCU, DEBUG_2ND_RX_ENABLE)) nPtr->WRCSSend.debug_st = ON;
				WRCS_DownloadFunc(nPtr,node_packet);
			}			
			else	//자기 ID 아니면 계산된 IP 로 전송.						
			{
				//nPtr->SendNodeType = SetDirection(DIRECTION_DOWNLOAD, nullData, TRUE);
				RcodeSetFunc(RCODE_MiBOS, 0, RESET, nPtr);		// Rsps -> PC : Rcode RCODE_MiBOS
				GenBodyFrame(id0, id1, id2, (INT8U *)rBody->SubData, rBody->SubLength, Comm, nPtr, 0, NP_SERIAL_GUI);//nPtr->SendNodeType);
				if (DebugCheckFunc(NP_ADDON_RCU, DEBUG_2ND_RX_ENABLE)) nPtr->WRCSSend.debug_st = ON;
				WRCS_ProDataAckTx(nPtr);				

				//fw_dbgf( D_COM_CK, VT_GREEN "SendNodeType[%d] \n" VT_END, nPtr->SendNodeType);
			}			
		}
		/////////////////////////		  
		break;

#if 1

		case Module_DownloadCMD:
		case Module_DownloadCMDConfirm:
		case Module_DownLoadData:
		case Module_DownLoadDataConfirm:
		case Module_DownloadCMD_UpdateTime:
		{
			NODE_PACKET_TYPE SendNodeType = 0;
			INT8U UnitType = UNIT_TYPE_DTU; 	//0xFF : DTU, 0xEF : PSU

			Ret = SubIDToIpInformation((ST_SubIDStr *)&rBody->SubID, DstIp, COMM_SERIAL, &NodePacket); 
	
			if (DebugCheckFunc(NP_ADDON_RCU, DEBUG_2ND_RX_ENABLE)) fw_dbgf( D_INFO, VT_GREEN "MDL DownLoad SubData [0x%x][0x%x][0x%x]" VT_END, rBody->SubData[0],rBody->SubData[1],rBody->SubData[2] );

			if ( Ret == OWN_QRO_RET)	//PC RO 자기 ID 바로 다운로드
			{
			
				if ( (rBody->SubData[0] != 0x00) || ((rBody->SubData[1] != 0x01) && (rBody->SubData[1] != 0x02)) )		//Module ID
				{
					return;
				}
				else 
				{
					if (rBody->SubData[1] == 0x01)		//Siso Type
					{
							 if (rBody->SubData[2] == MDL_DN_SUBID_DTU)				{UnitType = UNIT_TYPE_DTU;		SendNodeType = NP_ADDON_DIGITAL;}	
						else if (rBody->SubData[2] == MDL_DN_SUBID_PAU_WLTE21) 		{UnitType = PAU_WLTE21_S_INX;	SendNodeType = NP_AMP_SISO;}	
						else if (rBody->SubData[2] == MDL_DN_SUBID_PAU_2G_LTE08) 	{UnitType = PAU_2G_LTE08_S_INX;	SendNodeType = NP_AMP_SISO;}	
						else if (rBody->SubData[2] == MDL_DN_SUBID_PAU_LTE18) 		{UnitType = PAU_LTE18_S_INX;	SendNodeType = NP_AMP_SISO;}	
						else if (rBody->SubData[2] == MDL_DN_SUBID_PAU_LTE26) 		{UnitType = PAU_LTE26_S_INX;	SendNodeType = NP_AMP_SISO;}	
						else if (rBody->SubData[2] == MDL_DN_SUBID_PSU) 			{UnitType = UNIT_TYPE_PSU;		SendNodeType = NP_PSU;}	
						else return ;
					}
					else //Mimo Type
					{
							 if (rBody->SubData[2] == MDL_DN_SUBID_DTU)				{UnitType = UNIT_TYPE_DTU;		SendNodeType = NP_IRO_DIGITAL_MIMO;}	
						else if (rBody->SubData[2] == MDL_DN_SUBID_PAU_WLTE21) 		{UnitType = PAU_WLTE21_M_INX;	SendNodeType = NP_AMP_MIMO;}	
						else if (rBody->SubData[2] == MDL_DN_SUBID_PAU_2G_LTE08) 	{UnitType = PAU_LTE08_M_INX;	SendNodeType = NP_AMP_MIMO;}	
						else if (rBody->SubData[2] == MDL_DN_SUBID_PAU_LTE18) 		{UnitType = PAU_LTE18_M_INX;	SendNodeType = NP_AMP_MIMO;}	
						else if (rBody->SubData[2] == MDL_DN_SUBID_PAU_LTE26) 		{UnitType = PAU_LTE26_M_INX;	SendNodeType = NP_AMP_MIMO;}	
						else return ;
					}
				}
				
				if (rBody->SubData[1] == 0x01)	//Siso Type
				{
						 if (UnitType == UNIT_TYPE_DTU) WRCS_DownLoadGiveupTimerSet(C_DL_MDL_DTU_SISO);
					else if (UnitType == UNIT_TYPE_PSU) WRCS_DownLoadGiveupTimerSet(C_DL_MDL_PSU_INX);
					else 	//Pau
					{
						WRCS_DownLoadGiveupTimerSet(UnitType);
					}
				}
				else							//Mimo Type
				{
						 if (UnitType == UNIT_TYPE_DTU) WRCS_DownLoadGiveupTimerSet(C_DL_MDL_DTU_MIMO);
					else if (UnitType == UNIT_TYPE_PSU) WRCS_DownLoadGiveupTimerSet(C_DL_MDL_PSU_INX);
					else 	//Pau
					{
						WRCS_DownLoadGiveupTimerSet(UnitType);
					}
				}
				
				g_SysSts->MdlDNSubID[0] = rBody->SubData[0];
				g_SysSts->MdlDNSubID[1] = rBody->SubData[1];
				g_SysSts->MdlDNSubID[2] = rBody->SubData[2];
				
				g_SysSts->DnSubID0 = id0;
				g_SysSts->DnSubID1 = id1;
				g_SysSts->DnSubID2 = id2;
				g_SysSts->DnComm = Comm;

				//Ret = SubIDToEtcUnitIpInformation((ST_SubIDStr *)&rBody->SubID, COMM_SERIAL, &NodePacket); 
				if (DebugCheckFunc(NP_ADDON_RCU, DEBUG_2ND_RX_ENABLE)) fw_dbgf( D_INFO, VT_GREEN "Recv Download 0x%x Command" VT_END, Comm );

				SetDirection(DIRECTION_DOWNLOAD, nPtr->SendNodeType, FALSE);
				for ( i = 0; i < 4; i++) g_SysSts->SetDirect_DownLoadIp[i] = node_packet->node.ip[i];
				g_SysSts->SetDirect_DownLoadRcode = rBody->RCode.Data;									//Return Backup
#ifdef NEVER	//2016-07-28 unuse
				if (Comm == Module_DownloadCMD_UpdateTime)	//2015-03-20
				{
					if (UnitType != 0xFF)
					{
						FwUpdateModeSetFunc(UnitType, rBody->SubData[6]);
					}
				}	
#endif				
				
				if (UnitType == UNIT_TYPE_DTU)	//DTU
				{
					nPtr->SendNodeType = SendNodeType;
					GenBodyFrame(id0, id1, id2, (INT8U *)&rBody->SubData[3], (rBody->SubLength - 3), Comm, nPtr, 0, nPtr->SendNodeType);	
					if (rBody->SubData[1] == 0x01)		//Siso Type
						for ( i = 0; i < 4; i++) nPtr->ip[i] = g_IRoSts->FpgaIP[DTU_SISO][i];//g_NodeMappingTable[SendNodeType].ip[i];
					else
						for ( i = 0; i < 4; i++) nPtr->ip[i] = g_IRoSts->FpgaIP[DTU_MIMO][i];
					if (DebugCheckFunc(NP_ADDON_RCU, DEBUG_2ND_RX_ENABLE)) nPtr->WRCSSend.debug_st = ON;
					WRCS_ProDataAckTx(nPtr);
				}
				else if (UnitType == UNIT_TYPE_PSU)	//PSU
				{
					if (DebugCheckFunc(NP_ADDON_RCU, DEBUG_2ND_RX_ENABLE)) g_PsuPtr->AMPSend.debug_st = ON;
					nPtr->SendNodeType = SendNodeType;
					AMP_ProDataAckTx(PSU_IRO_DST_ID, 0, (INT8U *)&rBody->SubData[3], (rBody->SubLength - 3), WrcsDlCmdToAmpDlCmd(Comm), g_PsuPtr);
					//2016-09-06	g_PsuPtr->AMPSend.debug_st = OFF;
				}				
				else
				{
					if (DebugCheckFunc(NP_ADDON_RCU, DEBUG_2ND_RX_ENABLE)) g_AmpPtr[UnitType].AMPSend.debug_st = ON;
					AMP_ProDataAckTx(UnitType, 0, (INT8U *)&rBody->SubData[3], (rBody->SubLength - 3), WrcsDlCmdToAmpDlCmd(Comm), &g_AmpPtr[UnitType]);
					//2016-09-06	g_AmpPtr[UnitType].AMPSend.debug_st = OFF;
				}
			}
			else
			{
				//nPtr->SendNodeType = SetDirection(DIRECTION_DOWNLOAD, nullData, TRUE);
				RcodeSetFunc(RCODE_MiBOS, 0, RESET, nPtr);		// Rsps -> PC : Rcode RCODE_MiBOS
				GenBodyFrame(id0, id1, id2, (INT8U *)rBody->SubData, rBody->SubLength, Comm, nPtr, 0, NP_SERIAL_GUI);//nPtr->SendNodeType);
				if (DebugCheckFunc(NP_ADDON_RCU, DEBUG_2ND_RX_ENABLE)) nPtr->WRCSSend.debug_st = ON;
				WRCS_ProDataAckTx(nPtr);				

				//fw_dbgf( D_COM_CK, VT_GREEN "SendNodeType[%d] \n" VT_END, nPtr->SendNodeType);
			}
		}
		break;
#endif
		case TcpIpConnectCMD:
		{
			
			if (SubIDToEtcUnitIpInformation((ST_SubIDStr *)&rBody->SubID, COMM_EHTERNET, &NodePacket) == OWN_QRO_RET)	//다른 장비가 자신 RO 조회 요청Ethernet으로 조회 요청
			{	
				g_SysSts->SetDirect_TcpRcode = rBody->RCode.Data;										//Backup

				SetDirection(DIRECTION_TCP, nPtr->SendNodeType, FALSE);
				for ( i = 0; i < 4; i++) g_SysSts->SetDirect_TcpIp[i] = node_packet->node.ip[i]; //Backup
				
				for ( i = 0; i < 4; i++) nPtr->ip[i] = g_IRoSts->FpgaIP[DTU_SISO][i];
				GenBodyFrame(id0, id1, id2, (INT8U *)rBody->SubData, rBody->SubLength, Comm, nPtr, 0, NP_ADDON_DIGITAL);		//SISO ODU
				if (DebugCheckFunc(node_packet->node.np_type, DEBUG_2ND_RX_ENABLE)) nPtr->WRCSSend.debug_st = ON;
				WRCS_ProDataAckTx(nPtr);				

				for ( i = 0; i < 4; i++) nPtr->ip[i] = g_IRoSts->FpgaIP[DTU_MIMO][i];
				GenBodyFrame(id0, id1, id2, (INT8U *)rBody->SubData, rBody->SubLength, Comm, nPtr, 0, NP_IRO_DIGITAL_MIMO);		//MIMO ODU
				if (DebugCheckFunc(node_packet->node.np_type, DEBUG_2ND_RX_ENABLE)) nPtr->WRCSSend.debug_st = ON;
				WRCS_ProDataAckTx(nPtr);	
			}
		}
		break;
		case TestResultCMD:

			if (SubIDToEtcUnitIpInformation((ST_SubIDStr *)&rBody->SubID, COMM_EHTERNET, &NodePacket) == OWN_QRO_RET)	//다른 장비가 자신 RO 조회 요청Ethernet으로 조회 요청
			{	
				RcodeSetFunc(rBody->RCode.Data, 0, RESET, nPtr);		// Recv Rsps
				GenBodyFrame(id0, id1, id2, (INT8U *)g_SimReportSts, (sizeof(ST_SimReport)*SIM_MAX), Comm, nPtr, 0, node_packet->node.np_type);		
				if (DebugCheckFunc(node_packet->node.np_type, DEBUG_2ND_RX_ENABLE)) nPtr->WRCSSend.debug_st = ON;
				WRCS_ProDataAckTx(nPtr);				
			}
			else //if (SetDirection(DIRECTION_RETURN, NULL) == PcSer)//PC에서 다른 장비 조회 요청한 응답
			{
				nPtr->SendNodeType = SetDirection(DIRECTION_SIM_REPORT, nullData, TRUE);

				if (nPtr->SendNodeType == NP_UDP_UNDEFINE)	//UDP GUI ,  다른곳에서 응답 올릴 없음.
				{
					for ( i = 0; i < 4; i++) nPtr->ip[i] = g_SysSts->SetDirect_SimReportIp[i];				//Src IP Backup
				}
				else 										//Serial GUI ,  다른곳에서 응답 올릴 없음.
				{
					for ( i = 0; i < 4; i++) nPtr->ip[i] = 0x00;								// Serial GUI. 
					nPtr->SendNodeType = NP_SERIAL_GUI;
				}
				
				RcodeSetFunc(g_SysSts->SetDirect_SimReportRcode, 0, RESET, nPtr);		// Recv Rsps
				GenBodyFrame(id0, id1, id2, (INT8U *)rBody->SubData, rBody->SubLength, Comm, nPtr, 0, nPtr->SendNodeType);
				if (DebugCheckFunc(NP_ADDON_RCU, DEBUG_2ND_RX_ENABLE)) nPtr->WRCSSend.debug_st = ON;
				WRCS_ProDataAckTx(nPtr);				

			}
		break;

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
		break;
	}
#endif /* NEVER */

}

void QroAliveMsgSend(ST_ProtocolPtr *nPtr)
{
	ST_WRCSFrame *Send  = &nPtr->WRCSSend;
    ST_BodyFrame *sBody = &Send->BodyFrame[0];

	if( getcalctimer(nPtr->tx_timer) >= ALIVE_SEND_POLL_TIME )
	{
		nPtr->tx_timer = get_tickcount();
		QROAliveStsSend((INT8U *)sBody->SubData, nPtr); 	
	}
}


void QROAliveStsSend(INT8U *dptr, ST_ProtocolPtr *nPtr)
{
	INT16U rlen = 0;
	INT16U i = 0;
	ST_SubIDStr ID;
	INT8U RecvFlag = FALSE;
	
	ST_IROStsStr *Sts = g_IRoSts;
	NODE_PACKET_TYPE NodePacket = NP_QMHS_RCU;
	INT8U RoLinkInform[200] = {0,};
	INT8U RoLinkInformCnt = 0;
	INT8U ShsInx = 0;
	INT8U NullData[3] = {0x00, 0x00, 0x00};
	
	if (g_SysSts->AliveSendFlag != TRUE) return;

	
	dptr[rlen++] = (Aid_RepeaterAlarm >> 8) & 0xff;
	dptr[rlen++] = (Aid_RepeaterAlarm >> 0) & 0xff;
	dptr[rlen++] = 2 *(sizeof(ST_IRO_AlmDataStr));
	for(i = 0; i < (sizeof(ST_IRO_AlmDataStr)); i++)	dptr[rlen++] = *((INT8U *)&(Sts->SuppressionAlm) + i);
	for(i = 0; i < (sizeof(ST_IRO_AlmDataStr)); i++)	dptr[rlen++] = *((INT8U *)&(Sts->IRoAlm) + i);

	rlen += GenAidData(Aid_CdmaUse, 		(INT8U *)&dptr[rlen], (INT8U *)&(Sts->CdmaUse), 			1);
	rlen += GenAidData(Aid_WcdmaUse, 		(INT8U *)&dptr[rlen], (INT8U *)&(Sts->WcdmaUse), 			1);
	rlen += GenAidData(Aid_Lte08SisoUse, 	(INT8U *)&dptr[rlen], (INT8U *)&(Sts->Lte08SisoUse), 		1);
	rlen += GenAidData(Aid_Lte08MimoUse, 	(INT8U *)&dptr[rlen], (INT8U *)&(Sts->Lte08MimoUse), 		1);
	rlen += GenAidData(Aid_Lte18SisoUse, 	(INT8U *)&dptr[rlen], (INT8U *)&(Sts->Lte18SisoUse), 		1);
	rlen += GenAidData(Aid_Lte18MimoUse, 	(INT8U *)&dptr[rlen], (INT8U *)&(Sts->Lte18MimoUse), 		1);
	rlen += GenAidData(Aid_Lte21SisoUse, 	(INT8U *)&dptr[rlen], (INT8U *)&(Sts->Lte21SisoUse), 		1);
	rlen += GenAidData(Aid_Lte21MimoUse, 	(INT8U *)&dptr[rlen], (INT8U *)&(Sts->Lte21MimoUse), 		1);
	rlen += GenAidData(Aid_Lte26SisoUse, 	(INT8U *)&dptr[rlen], (INT8U *)&(Sts->Lte26SisoUse), 		1);
	rlen += GenAidData(Aid_Lte26MimoUse, 	(INT8U *)&dptr[rlen], (INT8U *)&(Sts->Lte26MimoUse), 		1);
	//rlen += GenAidData(Aid_SectorModeUse, 	(INT8U *)&dptr[rlen], (INT8U *)&(Sts->SectorModeUse.Data),	1);

	//V1.6.00 2013-04-18, Alive Message LTE 사용 일때 AMP 출력값-> LTE 연산값으로 수정.
	if (Sts->WcdmaUse == _USE)				rlen += GenAidData(Aid_FwdCalPwr_3G_S, 		(INT8U *)&dptr[rlen], (INT8U *)&(Sts->FwdCalPwr_3G_S[0]),		2);
	if (Sts->Lte08SisoUse == _USE)			rlen += GenAidData(Aid_FwdCalPwr_Lte08_S, 	(INT8U *)&dptr[rlen], (INT8U *)&(Sts->FwdCalPwr_Lte08_S[0]),	2);
	if (Sts->Lte08MimoUse == _USE) 			rlen += GenAidData(Aid_FwdPwr_Lte08_M, 		(INT8U *)&dptr[rlen], (INT8U *)&(Sts->FwdPwr_Lte18_M[0]),		2);
	if (Sts->Lte18SisoUse == _USE)			rlen += GenAidData(Aid_FwdPwr_Lte18_S, 		(INT8U *)&dptr[rlen], (INT8U *)&(Sts->FwdPwr_Lte18_S[0]),		2);
	if (Sts->Lte18MimoUse == _USE) 			rlen += GenAidData(Aid_FwdPwr_Lte18_M, 		(INT8U *)&dptr[rlen], (INT8U *)&(Sts->FwdPwr_Lte18_M[0]),		2);
	if (Sts->Lte21SisoUse == _USE)			rlen += GenAidData(Aid_FwdCalPwr_Lte21_S, 	(INT8U *)&dptr[rlen], (INT8U *)&(Sts->FwdCalPwr_Lte21_S[0]),	2);
	if (Sts->Lte21MimoUse == _USE) 			rlen += GenAidData(Aid_FwdCalPwr_Lte21_M, 	(INT8U *)&dptr[rlen], (INT8U *)&(Sts->FwdCalPwr_Lte21_M[0]),	2);
	if (Sts->Lte26SisoUse == _USE) 
	{
		rlen += GenAidData(Aid_FwdCalPwr_Lte26_20M_S,	(INT8U *)&dptr[rlen], (INT8U *)&(Sts->FwdCalPwr_Lte26_20M_S[0]),	2);
		rlen += GenAidData(Aid_FwdCalPwr_Lte26_10M_S,	(INT8U *)&dptr[rlen], (INT8U *)&(Sts->FwdCalPwr_Lte26_10M_S[0]),	2);
	}
	if (Sts->Lte26MimoUse == _USE) 
	{
		rlen += GenAidData(Aid_FwdCalPwr_Lte26_20M_M,	(INT8U *)&dptr[rlen], (INT8U *)&(Sts->FwdCalPwr_Lte26_20M_M[0]),	2);
		rlen += GenAidData(Aid_FwdCalPwr_Lte26_10M_M,	(INT8U *)&dptr[rlen], (INT8U *)&(Sts->FwdCalPwr_Lte26_10M_M[0]),	2);
	}


	memcpy((INT8U *)&ID, (INT8U *)&g_SysSts->SysSubID, 3);
	SysSubid_Vaild_Check(&ID);

	//iMHS-RO
	if (AmhsConnectionRo((ST_SubIDStr *)&g_SysSts->SysSubID) == TRUE)
	{
		if (ID.QSHS_QHUB == 0)		//QMHS-RO
		{
			RecvFlag = g_SysSts->BroadSts.AddOnBroadcastFirstRecvFlag_QMHS;
			NodePacket = NP_ADDON_QMHS_RCU;
			for (i = 0; i < 4; i++ ) nPtr->ip[i] = g_NodeMappingTable[NodePacket].ip[i];
		}
		else if ( ((ID.QSHS_QHUB >= 0x01) && (ID.QSHS_QHUB <= 0x08)) && 
				  ( ((ID.QSHS_QHUB_ID >= 0x01) && (ID.QSHS_QHUB_ID <= QSHS_QHUB_MAX)) ||
				    ((ID.QSHS_QHUB_ID >= 0x09) && (ID.QSHS_QHUB_ID <= (0x09 + QSHS_QHUB_MAX))) ) )	//QASHS-RO
		{
			if ((ID.QSHS_QHUB_ID >= 0x01) && (ID.QSHS_QHUB_ID <= QSHS_QHUB_MAX))
			{
				ShsInx = ID.QSHS_QHUB_ID - 1;
			}
			else if ((ID.QSHS_QHUB_ID >= 0x09) && (ID.QSHS_QHUB_ID <= (0x09 + QSHS_QHUB_MAX)))
			{
				ShsInx = ID.QSHS_QHUB_ID - 0x09;
			}	

			RecvFlag = g_SysSts->BroadSts.AddOnBroadcastFirstRecvFlag_QSHS[ShsInx];
			NodePacket = NP_ADDON_QHUB1_RCU + (ShsInx * 2);
			for (i = 0; i < 4; i++ ) nPtr->ip[i] = g_NodeMappingTable[NodePacket].ip[i];
		}
	}
	


	if (Sts->IRoAlm.LD0Fail || Sts->IRoAlm.PD0Fail || Sts->IRoAlm.DigtalBDFail) 
	{
		g_SysSts->AlmSts.OptErrorFlag = TRUE;
		g_SysSts->AlmSts.OptErrorCnt = 0;
	}


	if ((g_SysSts->AlmSts.PwrErrorFlag) && RecvFlag)
	{
		//Sts->LinkFailCasue = LINK_FAIL_CAUSE_PWR_ERROR;
		g_SysSts->AlmSts.LinkFailCause = LINK_FAIL_CAUSE_PWR_ERROR;

		if (g_SysSts->AlmSts.PwrErrorCnt++ > 10)
		{
			g_SysSts->AlmSts.PwrErrorCnt = 0;
			g_SysSts->AlmSts.PwrErrorFlag = FALSE;
		}
	}
	else if (((g_SysSts->AlmSts.OptErrorFlag) && RecvFlag) &&
		     ((Sts->IRoAlm.LD0Fail == NORMAL) &&
		     (Sts->IRoAlm.PD0Fail == NORMAL)  && 
		     (Sts->IRoAlm.DigtalBDFail == NORMAL)))
	{
		g_SysSts->AlmSts.LinkFailCause = LINK_FAIL_CAUSE_OPT_ERROR;

		if (g_SysSts->AlmSts.OptErrorCnt++ > 10)
		{
			g_SysSts->AlmSts.OptErrorCnt = 0;
			g_SysSts->AlmSts.OptErrorFlag = FALSE;
		}
	}
	else g_SysSts->AlmSts.LinkFailCause = LINK_FAIL_CAUSE_ETC;

	rlen += GenAidData(Aid_LinkFail,		(INT8U *)&dptr[rlen], (INT8U *)&(g_SysSts->AlmSts.LinkFailCause),		1);
	rlen += GenAidData(Aid_LoweriRoSts,		(INT8U *)&dptr[rlen], (INT8U *)&(Sts->LoweriRoSts),						1);

	rlen += GenAidData(Aid_CasCadeDelayiRo,	(INT8U *)&dptr[rlen], (INT8U *)&(Sts->iRoCascaDelay),			  	  	(sizeof(ST_iMHS_CAS_DELAY_DATA)*PATH_TYPE_MAX));			//8: Svc Path, 4:Fwd0,Fwd1,Rvs0,Rvs1
	rlen += GenAidData(Aid_FpgaFrameID,		(INT8U *)&dptr[rlen], (INT8U *)&(Sts->FpgaFrameID[0]),					(3*DTU_MAX));


	rlen += GenAidData(Aid_DownloadStateRO,		(INT8U *)&dptr[rlen], (INT8U *)&(Sts->DownloadStateRO),  			 1);


	//2015-11-11

	//RO ID
	RoLinkInform[RoLinkInformCnt++] = g_SysSts->SysSubID.Data[0];
	RoLinkInform[RoLinkInformCnt++] = g_SysSts->SysSubID.Data[1];
	RoLinkInform[RoLinkInformCnt++] = g_SysSts->SysSubID.Data[2];

	//RO Frame ID
	RoLinkInform[RoLinkInformCnt++] = Sts->FpgaFrameID[DTU_SISO][0];
	RoLinkInform[RoLinkInformCnt++] = Sts->FpgaFrameID[DTU_SISO][1];
	RoLinkInform[RoLinkInformCnt++] = Sts->FpgaFrameID[DTU_SISO][2];

	//RO Up Node Frame ID
	RoLinkInform[RoLinkInformCnt++] = Sts->FpgaFrameID[DTU_SISO][0];
	RoLinkInform[RoLinkInformCnt++] = Sts->FpgaFrameID[DTU_SISO][1];
	if ((Sts->FpgaFrameID[DTU_SISO][2] & 0x0F) == 0x00)	RoLinkInform[RoLinkInformCnt++] = 0xFF;		//상위 장비가 MSH or SHS
	else 												RoLinkInform[RoLinkInformCnt++] = Sts->FpgaFrameID[DTU_SISO][2] - 0x01;

	//RO Down Node Frame ID
	if (memcmp( (char *)&g_IRoSts->FrameIdRxRecv[DTU_SISO][0], (char *)&NullData[0], 3) == 0)	//하위 Node Frame ID 0x00, 0x00, 0x00
	{
		RoLinkInform[RoLinkInformCnt++] = 0x00;		
		RoLinkInform[RoLinkInformCnt++] = 0x00;		
		RoLinkInform[RoLinkInformCnt++] = 0x00;		
	}    
	else
	{
		if (memcmp( (char *)&g_IRoSts->FrameIdRxRecv[DTU_SISO][0], (char *)&g_IRoSts->FrameIdTxSend[DTU_SISO][0], 3) == 0)
		{
			RoLinkInform[RoLinkInformCnt++] = Sts->FrameIdRxRecv[DTU_SISO][0];
			RoLinkInform[RoLinkInformCnt++] = Sts->FrameIdRxRecv[DTU_SISO][1];
			RoLinkInform[RoLinkInformCnt++] = Sts->FrameIdRxRecv[DTU_SISO][2];
		}
		else
		{
			RoLinkInform[RoLinkInformCnt++] = Sts->FrameIdRxRecv[DTU_SISO][0];
			RoLinkInform[RoLinkInformCnt++] = Sts->FrameIdRxRecv[DTU_SISO][1];
			RoLinkInform[RoLinkInformCnt++] = Sts->FrameIdRxRecv[DTU_SISO][2] - 0x01;
		}
	}
	

	
	//RO Down Node Conection Inform
	//  - 0x00: 하위 Node 존재 안함
    //	- 0x01: 하위 Node 존재(정상 Cascade)
    //	- 0x02: 하위 Node 존재(RING 연결)	

	if (g_IRoSts->AroRingConnect == RING_SWITCHING)
	{
		RoLinkInform[RoLinkInformCnt++] = TOPOLOGY_CONNECT_RING;		//하위 Node 존재(RING 연결)
	}
	else
	{
		if (memcmp( (char *)&g_IRoSts->FrameIdRxRecv[DTU_SISO][0], (char *)&g_IRoSts->FrameIdTxSend[DTU_SISO][0], 3) == 0)
		{
			RoLinkInform[RoLinkInformCnt++] = TOPOLOGY_CONNECT_NORMAL;		//하위 Node 정상 Cascade
		}    
		else
		{
			if (memcmp( (char *)&g_IRoSts->FrameIdRxRecv[DTU_SISO][0], (char *)&NullData[0], 3) == 0)	//하위 Node Frame ID 0x00, 0x00, 0x00
			{
				RoLinkInform[RoLinkInformCnt++] = TOPOLOGY_CONNECT_NOTHING;		//하위 Node 존재 안함.
			}
			else
			{
				RoLinkInform[RoLinkInformCnt++] = TOPOLOGY_CONNECT_RING;		//하위 Node 존재(RING 연결)
			}
		}
	}
    



	//임시 테스트 지워야 함.
#ifdef NEVER
	memset((INT8U *)&g_AddOnRoSts->NodeName[0], 0x00, NODE_NAME_LEN);//memset((INT8U *)&g_SysSts->NodeName[0], 0x00, NODE_NAME_LEN);
	g_SysSts->NodeName[0] = 'A';
	g_SysSts->NodeName[1] = 'R';
	g_SysSts->NodeName[2] = 'O';
	g_SysSts->NodeName[3] = (g_SysSts->SysSubID.QRO & 0x0F)+'0';
	
#endif /* NEVER */
	// Node Name 길이
	RoLinkInform[RoLinkInformCnt++] = strlen((char *)g_IRoSts->NodeName)+1;	//+1 : NULL

	// Ndoe Name
	memcpy((INT8U *)&RoLinkInform[RoLinkInformCnt], (INT8U *)&g_IRoSts->NodeName[0], (strlen((char *)g_IRoSts->NodeName)+1));
	RoLinkInformCnt += strlen((char *)g_IRoSts->NodeName)+1;	//+1 : NULL
			
	rlen += GenAidData(Aid_RoLinkInform_iRo,	(INT8U *)&dptr[rlen], RoLinkInform,  RoLinkInformCnt);


	//2015-12-02
	rlen += GenAidData(Aid_DelayMeasureRo,			(INT8U *)&dptr[rlen], (INT8U *)&(Sts->DelayMeasureRo),   		4);

	//rlen = 300;
	//Rcode
	RcodeSetFunc(RCODE_INT_ALIVE_MSG, RCODE_PD_OWN_ALGORISM, SET, nPtr);
	GenBodyFrame(g_SysSts->SysSubID.Data[0], g_SysSts->SysSubID.Data[1], g_SysSts->SysSubID.Data[2], (INT8U *)dptr, rlen, QRO_ALIVE_STATUS_CMD, nPtr, 0, NodePacket);
	if (DebugCheckFunc(NP_ADDON_RCU, DEBUG_2ND_TX_ENABLE)) 	nPtr->WRCSSend.debug_st = ON;
	WRCS_ProDataAckTx(nPtr);
}
#if 1

void StatsCheckFun(void)
{
	ST_StatsStsStr *SendData = NULL;


#ifdef NEVER
	INT16U tcnt = 0;
	INT8U  i = 0;

	ST_ProtocolPtr * InventoryPtr = NULL;
	ST_WRCSFrame * Send = NULL;//&nPtr->WRCSSend;
    ST_BodyFrame *sBody = NULL;//&Send->BodyFrame[0];
#endif /* NEVER */

	if (TimeOverCheck(TimerStats))
	{
		TimerRegist(TimerStats, Time1Sec);

	//	fw_dbgf( D_INFO, VT_RED "Check \n" VT_END);

#if 1

		if (g_SysSts->Stats_Sts.Timer > 0) 	g_SysSts->Stats_Sts.Timer--;
		if (g_SysSts->ConfigSts.Timer > 0) 	g_SysSts->ConfigSts.Timer--;
		if (g_SysSts->CtrlSts.Timer > 0)	g_SysSts->CtrlSts.Timer--;

		if ( (g_SysSts->BroadSts.BroadcastTimeRecvFlag == TRUE) &&
			 (g_SysSts->BroadSts.ValidBroadcastTimeRecvFlag == TRUE) &&
		     (g_SysSts->AlmSts.FirstAlarmReportFlag == FALSE) )//&&
			 //(AmpInitSetTask1Flag == FALSE)  &&		//AmpInit Complete
			 //(AmpInitSetTask2Flag == FALSE)  )
		{


			if(AutoRptChk(AUTOPREPORT_INX_STATS_MEASURE))
			{
				Agent_Lock();

				if (g_SysSts->StatFirstMeasCnt++ >= 1)		//2015-09-21
				{
					//USART1Printf("[%s]StatsBuffCnt[%d]\n",__FUNCTION__,StatsBuffCnt);
					if (DebugCheckFunc(DEBUG_3TH_AUTO_REPORT, DEBUG_2ND_RX_ENABLE))
					{
						fw_dbgf( D_TH_CK, VT_RED "StatsBuffCnt[%d]\n" VT_END, g_SysSts->StatsBuffCnt);
					}			
					
					if (g_SysSts->StatsBuffCnt >= STATS_MAX)
					{
						DQRemoveLast(&g_SysSts->Statsdeq);
						if (g_SysSts->StatsBuffCnt > 0) g_SysSts->StatsBuffCnt--;
					}
					
					if (DQAddFirst(&g_SysSts->Statsdeq, g_CurrStatsSts) == TRUE)
					{
						g_SysSts->StatsBuffCnt++;
					}
					else	//2015-10-13
					{
						DQRemoveLast(&g_SysSts->Statsdeq);
						if (g_SysSts->StatsBuffCnt > 0) g_SysSts->StatsBuffCnt--;

						//USART1Printf("[%s]Retry2[%d]\n",__FUNCTION__,StatsBuffCnt);
						if (DQAddFirst(&g_SysSts->Statsdeq, g_CurrStatsSts) == TRUE)
						{
							g_SysSts->StatsBuffCnt++;
						}						
					}
					
					g_SysSts->StatFirstMeasCnt = 2;		//2015-09-21
				}

				//Stats Init 
				StatsInit();
				
				if (DebugCheckFunc(DEBUG_3TH_AUTO_REPORT, DEBUG_2ND_RX_ENABLE))
				{
					fw_dbgf( D_TH_CK, VT_RED "2 StatsBuffCnt[%d]\n" VT_END, g_SysSts->StatsBuffCnt);
				}					
				
				Agent_Unlock();

			}

			if(AutoRptChk(AUTOPREPORT_INX_STATS))
			{
				Agent_Lock();

				if (g_SysSts->StatFirstMeasCnt >= 2)	//2015-09-21
				{
					SendData = (ST_StatsStsStr *)DQGetLast(&g_SysSts->Statsdeq);	//DQGetFirst(&Statsdeq);

					if (SendData == NULL)		// 처음 부팅 시 통계 측정한 Data 올림.
					{

						if (DebugCheckFunc(DEBUG_3TH_AUTO_REPORT, DEBUG_2ND_RX_ENABLE))
						{
							fw_dbgf( D_TH_CK, VT_RED "3 StatsBuffCnt[%d]\n" VT_END, g_SysSts->StatsBuffCnt);
						}		
						
						if (g_SysSts->StatsBuffCnt >= STATS_MAX)
						{
							DQRemoveLast(&g_SysSts->Statsdeq);
							if (g_SysSts->StatsBuffCnt > 0) g_SysSts->StatsBuffCnt--;
						}
						
						if (DQAddFirst(&g_SysSts->Statsdeq, g_CurrStatsSts) == TRUE)
						{
							g_SysSts->StatsBuffCnt++;
						}
						else	//2015-10-13
						{
							DQRemoveLast(&g_SysSts->Statsdeq);
							if (g_SysSts->StatsBuffCnt > 0) g_SysSts->StatsBuffCnt--;

							//USART1Printf("[%s]Retry2[%d]\n",__FUNCTION__,StatsBuffCnt);
							if (DQAddFirst(&g_SysSts->Statsdeq, g_CurrStatsSts) == TRUE)
							{
								g_SysSts->StatsBuffCnt++;
							}						
						}			

						if (DebugCheckFunc(DEBUG_3TH_AUTO_REPORT, DEBUG_2ND_RX_ENABLE))
						{
							fw_dbgf( D_TH_CK, VT_RED "4 StatsBuffCnt[%d]\n" VT_END, g_SysSts->StatsBuffCnt);
						}							
					}
					else
					{
						g_SysSts->Stats_Sts.Timer = 0;			//Auto Report 바로 전송.
						g_SysSts->Stats_Sts.RetryCnt = 0;			//Auto Report Retry Count Init
						g_SysSts->Stats_Sts.AckFlag = FALSE;		//Auto Report ACK Init
						g_SysSts->Stats_Sts.LocalCtrlFlag = TRUE;	//Auto Report Send Flag
						if (DebugCheckFunc(DEBUG_3TH_AUTO_REPORT, DEBUG_2ND_RX_ENABLE))
						{
							fw_dbgf( D_TH_CK, VT_RED "5 StatsBuffCnt[%d]\n" VT_END, g_SysSts->StatsBuffCnt);
						}							
					}
				}
				Agent_Unlock();

			}

			if (g_SysSts->StatFirstMeasCnt >= 1)		//2015-11-20
			{
				//if (g_SysSts->StatFirstMeasCnt >=2) g_SysSts->StatFirstMeasCnt = 2;
				StatsFunc();
			}

			if(AutoReportChk(AUTOPREPORT_INX_CONFIG))	//2017-04-04 Auto Report	if(AutoRptChk(AUTOPREPORT_INX_CONFIG))
			{
				g_SysSts->ConfigSts.Timer = 0;			//Auto Report 바로 전송.
				g_SysSts->ConfigSts.RetryCnt = 0;			//Auto Report Retry Count Init
				g_SysSts->ConfigSts.AckFlag = FALSE;		//Auto Report ACK Init
				g_SysSts->ConfigSts.LocalCtrlFlag = TRUE;	//Auto Report Send Flag
			}			

			if(AutoReportChk(AUTOPREPORT_INX_CONTROL))	//2017-04-04 Auto Report	if(AutoRptChk(AUTOPREPORT_INX_CONTROL))
			{
				g_SysSts->CtrlSts.Timer = 0;				//Auto Report 바로 전송.
				g_SysSts->CtrlSts.RetryCnt = 0;			//Auto Report Retry Count Init
				g_SysSts->CtrlSts.AckFlag = FALSE;		//Auto Report ACK Init
				g_SysSts->CtrlSts.LocalCtrlFlag = TRUE;	//Auto Report Send Flag
			}			
			
		}
		
#endif /* NEVER */






	}
}


void ConfigAutoReportFunc(ST_ProtocolPtr *nPtr)
{
//2016-01-18	INT8U i = 0;
	ST_WRCSFrame *Send = &nPtr->WRCSSend;
    ST_BodyFrame *sBody = &Send->BodyFrame[0];

#ifdef NEVER
	if (SysSubID.QEMSH == TOP_NODE_QEMHS)					//최상위단 Broadcast 받으면 Alarm 보고
	{
			if (BroadcastFirstRecvFlag_QEMHS == FALSE) return; 		
	}
	else	if (BroadcastFirstRecvFlag_QMHS == FALSE) return; 							
#endif /* NEVER */

	if ( (g_SysSts->ConfigSts.LocalCtrlFlag == TRUE) && (g_SysSts->ConfigSts.Timer == 0) && (g_SysSts->ConfigSts.RetryCnt <= 2))		//Config Auto Report
	{
#ifdef NEVER	//2016-01-18
		if (g_SysSts->SysSubID.QEMHS == TOP_NODE_QEMHS)
		{
			for (i = 0; i < 4; i++ ) nPtr->ip[i] = g_NodeMappingTable[NP_QEMHS_RCU].ip[i];
			nPtr->SendNodeType = NP_QEMHS_RCU;
		}
		else
		{
			for (i = 0; i < 4; i++ ) nPtr->ip[i] = g_NodeMappingTable[NP_QMHS_RCU].ip[i];
			nPtr->SendNodeType = NP_QMHS_RCU;
		}
#endif /* NEVER */
		TopNodeRptCheck((INT8U *)&nPtr->ip[0], (INT8U *)&nPtr->SendNodeType);	//2016-01-18

		RcodeSetFunc(RCODE_INT_REMS_REPORT, RCODE_PD_REMS, SET, nPtr);		//Server Report
		GenRepAidIRoSts(AID_TYPE_CONFIG_NCTRL, nPtr->SendNodeType, g_SysSts->SysSubID.Data[0], g_SysSts->SysSubID.Data[1], g_SysSts->SysSubID.Data[2], ConfigAutoReportQue, (INT8U *)sBody->SubData, nPtr);

		if (DebugCheckFunc(DEBUG_3TH_AUTO_REPORT, DEBUG_2ND_RX_ENABLE))
			fw_dbgf( D_TH_CK, VT_GREEN "Send Cnt[%d]\n" VT_END, g_SysSts->ConfigSts.RetryCnt);

		g_SysSts->ConfigSts.Timer = 5;
		g_SysSts->ConfigSts.RetryCnt++;
		//USART1Printf("[%s] Send Cnt[%d]\n", __FUNCTION__, ConfigSts.RetryCnt);
	}
}

void CtrlAutoReportFunc(ST_ProtocolPtr *nPtr)
{
//2016-01-18	INT8U i = 0;
	ST_WRCSFrame *Send = &nPtr->WRCSSend;
    ST_BodyFrame *sBody = &Send->BodyFrame[0];

#ifdef NEVER
	if (SysSubID.QEMSH == TOP_NODE_QEMHS)					//최상위단 Broadcast 받으면 Alarm 보고
	{
			if (BroadcastFirstRecvFlag_QEMHS == FALSE) return; 		
	}
	else	if (BroadcastFirstRecvFlag_QMHS == FALSE) return; 							
#endif /* NEVER */

#ifdef NEVER
	fw_dbgf( D_COM_CK, VT_RED "LocalCtrlFlag[%d]Timer[%d]RetryCnt[%d]\n" VT_END, 
							g_SysSts->CtrlSts.LocalCtrlFlag,
							g_SysSts->CtrlSts.Timer,
							g_SysSts->CtrlSts.RetryCnt);

#endif /* NEVER */

	if ( (g_SysSts->CtrlSts.LocalCtrlFlag == TRUE) && (g_SysSts->CtrlSts.Timer == 0) && (g_SysSts->CtrlSts.RetryCnt <= 2))		//Control Auto Report
	{
#ifdef NEVER	//2016-01-18
		if (g_SysSts->SysSubID.QEMHS == TOP_NODE_QEMHS)
		{
			for (i = 0; i < 4; i++ ) nPtr->ip[i] = g_NodeMappingTable[NP_QEMHS_RCU].ip[i];
			nPtr->SendNodeType = NP_QEMHS_RCU;
		}
		else
		{
			for (i = 0; i < 4; i++ ) nPtr->ip[i] = g_NodeMappingTable[NP_QMHS_RCU].ip[i];
			nPtr->SendNodeType = NP_QMHS_RCU;
		}
#endif /* NEVER */
		TopNodeRptCheck((INT8U *)&nPtr->ip[0], (INT8U *)&nPtr->SendNodeType);	//2016-01-18

		RcodeSetFunc(RCODE_INT_REMS_REPORT, RCODE_PD_REMS, SET, nPtr);
		GenRepAidIRoSts(AID_TYPE_CONFIG_CTRL, nPtr->SendNodeType, g_SysSts->SysSubID.Data[0], g_SysSts->SysSubID.Data[1], g_SysSts->SysSubID.Data[2], CtrlAutoReportQue, (INT8U *)sBody->SubData, nPtr);

		if (DebugCheckFunc(DEBUG_3TH_AUTO_REPORT, DEBUG_2ND_RX_ENABLE))
			fw_dbgf( D_TH_CK, VT_GREEN "Send Cnt[%d]\n" VT_END, g_SysSts->CtrlSts.RetryCnt);

	
		g_SysSts->CtrlSts.Timer = 5;
		g_SysSts->CtrlSts.RetryCnt++;
		//USART1Printf("[%s] Send Cnt[%d]\n", __FUNCTION__, CtrlSts.RetryCnt);
	}
	
}

void StatsAutoReportFunc(ST_ProtocolPtr *nPtr)
{
	ST_WRCSFrame *Send = &nPtr->WRCSSend;
    ST_BodyFrame *sBody = &Send->BodyFrame[0];
    
	//2016-08-29	ST_StatsStsStr *SendData = NULL;
	
#ifdef NEVER
	if (SysSubID.QEMSH == TOP_NODE_QEMHS)					//최상위단 Broadcast 받으면 Alarm 보고
	{
			if (BroadcastFirstRecvFlag_QEMHS == FALSE) return; 		
	}
	else	if (BroadcastFirstRecvFlag_QMHS == FALSE) return; 							
	
#endif /* NEVER */

	if ( (g_SysSts->Stats_Sts.LocalCtrlFlag == TRUE) && (g_SysSts->Stats_Sts.Timer == 0) && (g_SysSts->Stats_Sts.RetryCnt <= 2))		//Stats Auto Report
	{
		Agent_Lock();
		//2016-08-29	SendData = (ST_StatsStsStr *)DQGetLast(&g_SysSts->Statsdeq);	//DQGetFirst(&Statsdeq);
		g_ReportStatsSts = (ST_StatsStsStr *)DQGetLast(&g_SysSts->Statsdeq);
		Agent_Unlock();

		if (g_ReportStatsSts != NULL)//2016-08-29	if (SendData != NULL)
		{
			//2016-08-29	//GenRepAidStatsSts(STATS_PACKET_INX1, (INT8U *)sBody->SubData, (ST_StatsStsStr *)SendData, nPtr);
			GenRepAidStatsSts(STATS_PACKET_INX1, (INT8U *)sBody->SubData, (ST_StatsStsStr *)g_ReportStatsSts, nPtr);
			if (DebugCheckFunc(DEBUG_3TH_AUTO_REPORT, DEBUG_2ND_RX_ENABLE))
				fw_dbgf( D_TH_CK, VT_GREEN "Send Cnt[%d]\n" VT_END, g_SysSts->Stats_Sts.RetryCnt);
				
		}
		else
		{
			DQRemoveLast(&g_SysSts->Statsdeq);
			if (g_SysSts->StatsBuffCnt > 0) g_SysSts->StatsBuffCnt--;
		}

		g_SysSts->Stats_Sts.Timer = 5;
		g_SysSts->Stats_Sts.RetryCnt++;
	}
	else if ( (g_SysSts->Stats_Sts.LocalCtrlFlag == TRUE) && (g_SysSts->Stats_Sts.Timer == 0) && (g_SysSts->Stats_Sts.RetryCnt >= 2))	//2015-10-11
	{
		DQRemoveLast(&g_SysSts->Statsdeq);
		if (g_SysSts->StatsBuffCnt > 0) g_SysSts->StatsBuffCnt--;	

		if (DebugCheckFunc(DEBUG_3TH_AUTO_REPORT, DEBUG_2ND_RX_ENABLE))
			fw_dbgf( D_TH_CK, VT_GREEN "Retry StatsBuffCnt Dq[%d]\n" VT_END, g_SysSts->StatsBuffCnt);

		g_SysSts->Stats_Sts.LocalCtrlFlag = FALSE;
	}	
	

	
}
 
 #if 1

INT8U GetTimeCheck(ST_SYSTIME *CurrTime, ST_SYSTIME * PastTime)
{
	INT8U Ret = FALSE;
	time_t Update_Time, Now_Time;
	struct tm  Update_sTime;
	struct tm  Now_sTime;
 	double TimeGap = 0;

	Update_sTime.tm_year   = (2000 - 1900) + PastTime->Year;	// 1900year start
	if (CurrTime->Month > 0)
		Update_sTime.tm_mon    = PastTime->Month -1;			// Month 0 Start
	else
		Update_sTime.tm_mon    = 0;    
	Update_sTime.tm_mday   = PastTime->Day;
	Update_sTime.tm_hour   = PastTime->Hour;
	Update_sTime.tm_min    = PastTime->Minute;
	Update_sTime.tm_sec    = PastTime->Second;
	Update_sTime.tm_isdst  = 0;							// Summer Timer Not Use

	Now_sTime.tm_year   = (2000 - 1900) + CurrTime->Year;	// 1900year start
	if (CurrTime->Month > 0)
		Now_sTime.tm_mon    = CurrTime->Month -1;         	// Month 0 Start
	else
		Now_sTime.tm_mon    = 0;    
	Now_sTime.tm_mday   = CurrTime->Day;
	Now_sTime.tm_hour   = CurrTime->Hour;
	Now_sTime.tm_min    = CurrTime->Minute;
	Now_sTime.tm_sec    = CurrTime->Second;
	Now_sTime.tm_isdst  = 0;											// Summer Timer Not Use

	Update_Time = mktime(&Update_sTime);
	Now_Time = mktime(&Now_sTime);
	TimeGap  = difftime(Now_Time, Update_Time);

	if (DebugCheckFunc(DEBUG_3TH_AUTO_REPORT, DEBUG_2ND_TX_ENABLE))
		fw_dbgf(D_INFO, VT_GREEN "TimeGap[%f]\n" VT_END, TimeGap);

	if (TimeGap >= 0) 	Ret = TRUE;
	else 				Ret = FALSE;
	
//	if (DebugCheckFunc(DEBUG_3TH_COMPRESS_DOWNLOAD, DEBUG_2ND_TX_ENABLE))
//		fw_dbgf(D_INFO, VT_GREEN "Ret[%d]\n" VT_END, Ret);

	return Ret;
}

INT8U AutoRptChk ( INT8U TypeInx )
{
	INT8U   Ret = FALSE;
	INT8U 	Temp=0;
	long	Period = 0, Present = 0, Base=0;
	INT32U  PresentHour = 60*60*g_IRoSts->Systemdatetime.Hour;
	INT32U  PresentMin  = 60*g_IRoSts->Systemdatetime.Minute;
	INT32U  PresentSec  = g_IRoSts->Systemdatetime.Second;
	INT8U   TimeValid = FALSE;
	
	Temp 	= g_IRoSts->StatsReportPeriod;

	Present = PresentHour + PresentMin + PresentSec;	//현재 시간	


	if (DebugCheckFunc(DEBUG_3TH_AUTO_REPORT, DEBUG_2ND_RX_ENABLE))
	{
		fw_dbgf( D_TH_CK, "[%d] Present Time[%d][%d][%d]\n", PresentHour, PresentMin, PresentSec);
		fw_dbgf( D_TH_CK, "[%d] Current Time[%d][%d][%d]\n", g_IRoSts->Systemdatetime.Hour, g_IRoSts->Systemdatetime.Minute, g_IRoSts->Systemdatetime.Second);
	}


	switch(TypeInx)
	{
		case AUTOPREPORT_INX_STATS:
			Base = (60*60*g_IRoSts->StatsBasePeriod[0]) +  (60*g_IRoSts->StatsBasePeriod[1]) + StatsReportTimeCheck();		//기준시 	
		break;

#ifdef NEVER	//2015-11-13	
		case AUTOPREPORT_INX_CONFIG:
			Base = (60*60*g_IRoSts->StatsBasePeriod[0]) +  (60*g_IRoSts->StatsBasePeriod[1]) + StatsReportTimeCheck() + 20;		//기준시 	
		break;

		case AUTOPREPORT_INX_CONTROL:
			Base = (60*60*g_IRoSts->StatsBasePeriod[0]) +  (60*g_IRoSts->StatsBasePeriod[1]) + StatsReportTimeCheck() + 40;		//기준시
		break;
#endif /* NEVER */
#if 1
		case AUTOPREPORT_INX_CONFIG:
		case AUTOPREPORT_INX_CONTROL:
			Base = (60*60*g_IRoSts->AutoReportTime[0]) +  (60*g_IRoSts->AutoReportTime[1]) + StatsReportTimeCheck();		//기준시 	
		break;
#endif /* NEVER */

		//통계 계산 기준시는 0시 0분임.
		case AUTOPREPORT_INX_STATS_MEASURE:
			Base = 0;		//통계 계산기준시 	
		break;
		default:
			return FALSE;
		break;
		
	}
	

	if ( (g_SysSts->BroadSts.BroadcastTimeRecvFlag == TRUE) &&
		 (g_SysSts->BroadSts.ValidBroadcastTimeRecvFlag == TRUE) &&
	     (g_SysSts->AlmSts.FirstAlarmReportFlag == FALSE) )//&&
		// (AmpInitSetTask1Flag == FALSE)  &&		//AmpInit Complete
		// (AmpInitSetTask2Flag == FALSE)  )
	{

	}
	else
	{
		if (DebugCheckFunc(DEBUG_3TH_AUTO_REPORT, DEBUG_2ND_RX_ENABLE))
		{
			fw_dbgf( D_TH_CK, "Flag[%d][%d][%d]\n", g_SysSts->BroadSts.BroadcastTimeRecvFlag , g_SysSts->BroadSts.ValidBroadcastTimeRecvFlag, g_SysSts->AlmSts.FirstAlarmReportFlag );
		}
		return FALSE;
	}

	if ( (TypeInx == AUTOPREPORT_INX_STATS) || (TypeInx == AUTOPREPORT_INX_STATS_MEASURE) )
	{
		/* Period 기호 -> 분 */


		
		//Temp = 0x01; //2016-09-02 test 지워야 함.
		
		switch(Temp)
		{
			case 0x01:		//5Min
				Period = (5*60);	//5*60Sec
			break;
			case 0x02:		//15Min
				Period = (15*60);	//15*60Sec
			break;
			case 0x03:		//30Min
				Period = (30*60);	//30*60Sec
			break;
			case 0x04:		//60Min
				Period = (60*60);	//60*60Sec
			break;

			case 0:		//통계 보고 안함.
			default:
				return FALSE;
			break;
		}
	}
	else
	{
		Period = (24*60*60);		// 1Day
	}
	
	if 		( (g_SysSts->PastMin[TypeInx] + g_SysSts->PastSec[TypeInx]) < (PresentMin + PresentSec) ) g_SysSts->TimeElapse[TypeInx] += (        (PresentMin + PresentSec)-(g_SysSts->PastMin[TypeInx]+g_SysSts->PastSec[TypeInx]));
	//else if ( (g_SysSts->PastMin[TypeInx] + g_SysSts->PastSec[TypeInx]) > (PresentMin + PresentSec) ) g_SysSts->TimeElapse[TypeInx] += ((60*60)+(PresentMin + PresentSec)-(g_SysSts->PastMin[TypeInx]+g_SysSts->PastSec[TypeInx]));
	else if ( (g_SysSts->PastMin[TypeInx] + g_SysSts->PastSec[TypeInx]) > (PresentMin + PresentSec) ) 
	{
		TimeValid = GetTimeCheck((ST_SYSTIME *)&g_IRoSts->Systemdatetime, (ST_SYSTIME *)&g_SysSts->PastDate[TypeInx]);

		if (TimeValid == TRUE)
		{
			g_SysSts->TimeElapse[TypeInx] += ((60*60)+(PresentMin + PresentSec)-(g_SysSts->PastMin[TypeInx]+g_SysSts->PastSec[TypeInx]));
			
		}
		else	//시간 보정. 
		{
			if ( Present >= Base )	g_SysSts->TimeElapse[TypeInx] = (Present-Base)%Period;
			else					g_SysSts->TimeElapse[TypeInx] = (24*60*60+Present-Base)%Period;
		}
	}

	g_SysSts->PastMin[TypeInx]  = PresentMin;
	g_SysSts->PastSec[TypeInx]  = PresentSec;

	TimeValid = GetTimeCheck((ST_SYSTIME *)&g_IRoSts->Systemdatetime, (ST_SYSTIME *)&g_SysSts->PastDate[TypeInx]);	//정상인 경우 
	
	memcpy((INT8U *)&g_SysSts->PastDate[TypeInx], (INT8U *)&g_IRoSts->Systemdatetime, 6);


	if (DebugCheckFunc(DEBUG_3TH_AUTO_REPORT, DEBUG_2ND_RX_ENABLE))
	{
		fw_dbgf( D_TH_CK, "[%d] Temp[%d], Present[%d], Base[%d]\n", TypeInx, Temp, Present, Base);
		fw_dbgf( D_TH_CK, "[%d] TimeElapsee[%d], Period[%d]\n",  TypeInx, g_SysSts->TimeElapse[TypeInx], Period);
		fw_dbgf( D_TH_CK, "[%d] %d-%d-%d %d:%d:%d TimeValid[%d]\n",  TypeInx, g_SysSts->PastDate[TypeInx].Year, g_SysSts->PastDate[TypeInx].Month, g_SysSts->PastDate[TypeInx].Day, 
																				g_SysSts->PastDate[TypeInx].Hour, g_SysSts->PastDate[TypeInx].Minute, g_SysSts->PastDate[TypeInx].Second, TimeValid);
		
	}

	


	/*  제어설정후 기준시각 체크  */
	if ( g_SysSts->TimeStart[TypeInx] == SET  )
	{
		g_SysSts->TimeStart[TypeInx] = RESET;
		//TimeElapse = 0;
		
		if ( Present >= Base )	g_SysSts->TimeElapse[TypeInx] = (Present-Base)%Period;
		else					g_SysSts->TimeElapse[TypeInx] = (24*60*60+Present-Base)%Period;

		memcpy((INT8U *)&g_SysSts->PastDate[TypeInx], (INT8U *)&g_IRoSts->Systemdatetime, 6);
		return FALSE;
	}

	// New Period Check //
	if ( g_SysSts->PeriodStart[TypeInx] == SET )
	{
		g_SysSts->PeriodStart[TypeInx] = RESET;
		if ( Present >= Base )	g_SysSts->TimeElapse[TypeInx] = (Present-Base)%Period;
		else					g_SysSts->TimeElapse[TypeInx] = (24*60*60+Present-Base)%Period;

		memcpy((INT8U *)&g_SysSts->PastDate[TypeInx], (INT8U *)&g_IRoSts->Systemdatetime, 6);

		return FALSE;
	}

	// Elapsed Time Over Check //
	if ( g_SysSts->TimeElapse[TypeInx] >= Period )
	{
		if (DebugCheckFunc(DEBUG_3TH_AUTO_REPORT, DEBUG_2ND_RX_ENABLE))
			fw_dbgf( D_TH_CK, "[%d] Time Over1 TimeElapsee[%d], Period[%d]\n",  TypeInx, g_SysSts->TimeElapse[TypeInx], Period);
	
		g_SysSts->TimeElapse[TypeInx] = (g_SysSts->TimeElapse[TypeInx]%Period);

		if (DebugCheckFunc(DEBUG_3TH_AUTO_REPORT, DEBUG_2ND_RX_ENABLE))
			fw_dbgf( D_TH_CK, "[%d] Time Over2 TimeElapsee[%d], Period[%d]\n",  TypeInx, g_SysSts->TimeElapse[TypeInx], Period);

		if (TimeValid == TRUE)
		{
			if (TypeInx == AUTOPREPORT_INX_STATS_MEASURE)
			{
				if(memcmp((char *)&g_IRoSts->StatsStartTime, (char *)&g_SysSts->PastDate[AUTOPREPORT_INX_STATS_MEASURE], 5) == 0)	//0이면 같은 값.
				{
					Ret = FALSE;
			
					DQRemoveLast(&g_SysSts->Statsdeq);
					if (g_SysSts->StatsBuffCnt > 0) g_SysSts->StatsBuffCnt--;	

					if (DebugCheckFunc(DEBUG_3TH_AUTO_REPORT, DEBUG_2ND_RX_ENABLE))
					{
						fw_dbgf( D_TH_CK, "[%d] StatsBuffCnt Dq[%d]\n", g_SysSts->StatsBuffCnt);		//semgrep	fw_dbgf( D_TH_CK, "[%d] StatsBuffCnt Dq[%d]\n" VT_END, g_SysSts->StatsBuffCnt);
					}
					
				}
				else
				{
					Ret = TRUE;
				}
			}
			else
			{
				Ret = TRUE;
			}		
		}
		else
		{
			Ret = FALSE;
		}

		if (DebugCheckFunc(DEBUG_3TH_AUTO_REPORT, DEBUG_2ND_RX_ENABLE))
			fw_dbgf( D_TH_CK, VT_YELLOW "[%d] Ret[%d]\n" VT_END,  TypeInx, Ret);

		//2015-12-14	return TRUE;
		return Ret;
	}
	
	return FALSE;
}
#endif /* NEVER */
#if 1		//2017-04-04 Auto Report
#define AUTO_REPORT_1DAY	86400

double AutoReportGetTimeCheck(ST_SYSTIME *CurrTime, ST_SYSTIME * PastTime)
{
//	INT8U Ret = FALSE;
	time_t Update_Time, Now_Time;
	struct tm  Update_sTime;
	struct tm  Now_sTime;
 	double TimeGap = 0;

	Update_sTime.tm_year   = (2000 - 1900) + PastTime->Year;	// 1900year start
	if (CurrTime->Month > 0)
		Update_sTime.tm_mon    = PastTime->Month -1;			// Month 0 Start
	else
		Update_sTime.tm_mon    = 0;    
	Update_sTime.tm_mday   = PastTime->Day;
	Update_sTime.tm_hour   = PastTime->Hour;
	Update_sTime.tm_min    = PastTime->Minute;
	Update_sTime.tm_sec    = PastTime->Second;
	Update_sTime.tm_isdst  = 0;							// Summer Timer Not Use

	Now_sTime.tm_year   = (2000 - 1900) + CurrTime->Year;	// 1900year start
	if (CurrTime->Month > 0)
		Now_sTime.tm_mon    = CurrTime->Month -1;         	// Month 0 Start
	else
		Now_sTime.tm_mon    = 0;    
	Now_sTime.tm_mday   = CurrTime->Day;
	Now_sTime.tm_hour   = CurrTime->Hour;
	Now_sTime.tm_min    = CurrTime->Minute;
	Now_sTime.tm_sec    = CurrTime->Second;
	Now_sTime.tm_isdst  = 0;											// Summer Timer Not Use

	Update_Time = mktime(&Update_sTime);
	Now_Time = mktime(&Now_sTime);
	TimeGap  = difftime(Now_Time, Update_Time);

	if (DebugCheckFunc(DEBUG_3TH_AUTO_REPORT, DEBUG_2ND_TX_ENABLE))
		fw_dbgf(D_INFO, VT_YELLOW "TimeGap[%f]\n" VT_END, TimeGap);

//	if (TimeGap >= 0) 	Ret = TRUE;
//	else 				Ret = FALSE;
	
//	if (DebugCheckFunc(DEBUG_3TH_COMPRESS_DOWNLOAD, DEBUG_2ND_TX_ENABLE))
//		fw_dbgf(D_INFO, VT_GREEN "Ret[%d]\n" VT_END, Ret);

	return TimeGap;
}

INT8U AutoReportChk ( INT8U TypeInx )
{
	INT8U   Ret = FALSE;
	INT8U 	Temp=0;
	long	Period = 0, Present = 0, Base=0;
	INT32U  PresentHour = 60*60*g_IRoSts->Systemdatetime.Hour;
	INT32U  PresentMin  = 60*g_IRoSts->Systemdatetime.Minute;
	INT32U  PresentSec  = g_IRoSts->Systemdatetime.Second;
	double   TimeValid = FALSE;
	
	Temp 	= g_IRoSts->StatsReportPeriod;

	Present = PresentHour + PresentMin + PresentSec;	//현재 시간	


	if (DebugCheckFunc(DEBUG_3TH_AUTO_REPORT, DEBUG_2ND_RX_ENABLE))
	{
		fw_dbgf( D_TH_CK, "[%d] Present Time[%d][%d][%d]\n", PresentHour, PresentMin, PresentSec);
		fw_dbgf( D_TH_CK, "[%d] Current Time[%d][%d][%d]\n", g_IRoSts->Systemdatetime.Hour, g_IRoSts->Systemdatetime.Minute, g_IRoSts->Systemdatetime.Second);
	}


	if ( (g_SysSts->BroadSts.BroadcastTimeRecvFlag == TRUE) &&
		 (g_SysSts->BroadSts.ValidBroadcastTimeRecvFlag == TRUE) &&
	     (g_SysSts->AlmSts.FirstAlarmReportFlag == FALSE) )
	{

	}
	else
	{
		if (DebugCheckFunc(DEBUG_3TH_AUTO_REPORT, DEBUG_2ND_RX_ENABLE))
		{
			fw_dbgf( D_TH_CK, "Flag[%d][%d][%d]\n", g_SysSts->BroadSts.BroadcastTimeRecvFlag , g_SysSts->BroadSts.ValidBroadcastTimeRecvFlag, g_SysSts->AlmSts.FirstAlarmReportFlag );
		}
		return FALSE;
	}
	
	Base = (60*60*g_IRoSts->AutoReportTime[0]) +  (60*g_IRoSts->AutoReportTime[1]) + StatsReportTimeCheck();		//기준시 	
	Period = AUTO_REPORT_1DAY;	//(24*60*60);		// 1Day


	TimeValid = AutoReportGetTimeCheck((ST_SYSTIME *)&g_IRoSts->Systemdatetime, (ST_SYSTIME *)&g_SysSts->PastDate[TypeInx]);
	memcpy((INT8U *)&g_SysSts->PastDate[TypeInx], (INT8U *)&g_IRoSts->Systemdatetime, 6);

	g_SysSts->TimeElapse[TypeInx] += TimeValid;
		
#ifdef NEVER

	if 		( (g_SysSts->PastMin[TypeInx] + g_SysSts->PastSec[TypeInx]) < (PresentMin + PresentSec) ) g_SysSts->TimeElapse[TypeInx] += (        (PresentMin + PresentSec)-(g_SysSts->PastMin[TypeInx]+g_SysSts->PastSec[TypeInx]));
	//else if ( (g_SysSts->PastMin[TypeInx] + g_SysSts->PastSec[TypeInx]) > (PresentMin + PresentSec) ) g_SysSts->TimeElapse[TypeInx] += ((60*60)+(PresentMin + PresentSec)-(g_SysSts->PastMin[TypeInx]+g_SysSts->PastSec[TypeInx]));
	else if ( (g_SysSts->PastMin[TypeInx] + g_SysSts->PastSec[TypeInx]) > (PresentMin + PresentSec) ) 
	{

		if (TimeValid == TRUE)
		{
			g_SysSts->TimeElapse[TypeInx] += ((60*60)+(PresentMin + PresentSec)-(g_SysSts->PastMin[TypeInx]+g_SysSts->PastSec[TypeInx]));
			
		}
		else	//시간 보정. 
		{
			if ( Present >= Base )	g_SysSts->TimeElapse[TypeInx] = (Present-Base)%Period;
			else					g_SysSts->TimeElapse[TypeInx] = (24*60+Present-Base)%Period;
		}
	}

	g_SysSts->PastMin[TypeInx]  = PresentMin;
	g_SysSts->PastSec[TypeInx]  = PresentSec;

	TimeValid = GetTimeCheck((ST_SYSTIME *)&g_IRoSts->Systemdatetime, (ST_SYSTIME *)&g_SysSts->PastDate[TypeInx]);	//정상인 경우 

	g_SysSts->TimeElapse[TypeInx] += TimeValid;

	
	
	memcpy((INT8U *)&g_SysSts->PastDate[TypeInx], (INT8U *)&g_IRoSts->Systemdatetime, 6);
#endif /* NEVER */


	if (DebugCheckFunc(DEBUG_3TH_AUTO_REPORT, DEBUG_2ND_RX_ENABLE))
	{
		fw_dbgf( D_TH_CK, "[%d] Temp[%d], Present[%d], Base[%d]\n", TypeInx, Temp, Present, Base);
		fw_dbgf( D_TH_CK, "[%d] TimeElapsee[%d], Period[%d]\n",  TypeInx, g_SysSts->TimeElapse[TypeInx], Period);
		fw_dbgf( D_TH_CK, "[%d] %d-%d-%d %d:%d:%d TimeValid[%d]\n",  TypeInx, g_SysSts->PastDate[TypeInx].Year, g_SysSts->PastDate[TypeInx].Month, g_SysSts->PastDate[TypeInx].Day, 
																				g_SysSts->PastDate[TypeInx].Hour, g_SysSts->PastDate[TypeInx].Minute, g_SysSts->PastDate[TypeInx].Second, TimeValid);
		
	}

	


	/*  제어설정후 기준시각 체크  */
	if ( g_SysSts->TimeStart[TypeInx] == SET  )
	{
		g_SysSts->TimeStart[TypeInx] = RESET;
		//TimeElapse = 0;
		
		if ( Present >= Base )	g_SysSts->TimeElapse[TypeInx] = (Present-Base)%Period;
		else					g_SysSts->TimeElapse[TypeInx] = (24*60*60+Present-Base)%Period;

		memcpy((INT8U *)&g_SysSts->PastDate[TypeInx], (INT8U *)&g_IRoSts->Systemdatetime, 6);
		return FALSE;
	}

	// New Period Check //
	if ( g_SysSts->PeriodStart[TypeInx] == SET )
	{
		g_SysSts->PeriodStart[TypeInx] = RESET;
		if ( Present >= Base )	g_SysSts->TimeElapse[TypeInx] = (Present-Base)%Period;
		else					g_SysSts->TimeElapse[TypeInx] = (24*60*60+Present-Base)%Period;

		memcpy((INT8U *)&g_SysSts->PastDate[TypeInx], (INT8U *)&g_IRoSts->Systemdatetime, 6);
		return FALSE;
	}

	// Elapsed Time Over Check //
	if ( g_SysSts->TimeElapse[TypeInx] >= Period )
	{
		if (DebugCheckFunc(DEBUG_3TH_AUTO_REPORT, DEBUG_2ND_RX_ENABLE))
			fw_dbgf( D_TH_CK, "[%d] Time Over1 TimeElapsee[%d], Period[%d]\n",  TypeInx, g_SysSts->TimeElapse[TypeInx], Period);
	
		g_SysSts->TimeElapse[TypeInx] = (g_SysSts->TimeElapse[TypeInx]%Period);

		if (DebugCheckFunc(DEBUG_3TH_AUTO_REPORT, DEBUG_2ND_RX_ENABLE))
			fw_dbgf( D_TH_CK, "[%d] Time Over2 TimeElapsee[%d], Period[%d]\n",  TypeInx, g_SysSts->TimeElapse[TypeInx], Period);

	
		//semgrep

		Ret = TRUE;

		if (DebugCheckFunc(DEBUG_3TH_AUTO_REPORT, DEBUG_2ND_RX_ENABLE))
			fw_dbgf( D_TH_CK, VT_YELLOW "[%d] Ret[%d]\n" VT_END,  TypeInx, Ret);

		//2015-12-14	return TRUE;
		return Ret;
	}
	
	return FALSE;
}
#endif /* NEVER */


INT32U StatsReportTimeCheck( void )
{
	INT32U Ret = 0;
	//MHS Branch ID*RO ID*10초 + (MHS/SHS Branch ID+1) + 보고 기준시
	INT8U BrInx = 0;	//2017-04-04 Auto Report
	ST_SubIDStr ID;

#ifdef NEVER	//2017-04-04 Auto Report
	memcpy((INT8U *)&ID, (INT8U *)&g_SysSts->SysSubID, 3);

	ID.QEMHS %= 2;		// 최대 1
	ID.QMHS %= (QMHS_BR_MAX+1);
	ID.QSHS_QHUB %= (0x0C+1);
	ID.QSHS_QHUB_ID %= (QSHS_QHUB_MAX+1);
	ID.QRO %= QRO_MAX;

#ifdef NEVER
	if (ID.QSHS_QHUB == 0)	//MHS
	{
		Ret = (ID.QMHS*(ID.QRO+1) * 10L) + ID.QMHS;
	}
	else //HUB or SHS
	{
		Ret = (ID.QMHS*(ID.QRO+1) * 10L) + ID.QSHS_QHUB_ID;
	}
#endif /* NEVER */
	//2015-10-13
	if (ID.QSHS_QHUB == 0)	//MHS
	{
		Ret = ((ID.QRO+1) * 16L) + (ID.QMHS * 3);
	}
	else //HUB or SHS
	{
		Ret = ((ID.QRO+1) * 16L) + (ID.QSHS_QHUB_ID * 3);
	}
	
	//Ret = 0;
	//USART1Printf("[%s] [%d]Sec\n", __FUNCTION__, Ret);
#endif /* NEVER */
#if 1	//2017-04-04 Auto Report

	memcpy((INT8U *)&ID,     (INT8U *)&g_SysSts->SysSubID, 3);
	SysSubid_Vaild_Check(&ID);

	//BR, RO Cascade ID

	//if ((AmhsConnectionRo(&g_SysSts->SysSubID) == TRUE) )		//AMHS
	//{
		if (ID.QSHS_QHUB == 0)		//QAMHS-RO, //QHUB-RO X
		{
			BrInx = ID.QSHS_QHUB_ID;
		}
		else if (((ID.QSHS_QHUB >= 0x01) && (ID.QSHS_QHUB <= 0x08)) && 
				 ( ((ID.QSHS_QHUB_ID >= 1) && (ID.QSHS_QHUB_ID <= 3)) ||
				   ((ID.QSHS_QHUB_ID >= 9) && (ID.QSHS_QHUB_ID <= 11)) ) ) 			//QASHS-RO		//2016-08-12
		{
		
				 if ((ID.QSHS_QHUB_ID >= 1) && (ID.QSHS_QHUB_ID <= 3)) BrInx = ID.QSHS_QHUB_ID - 1;
			else 													   BrInx = ID.QSHS_QHUB_ID - 9;
		}
	//}


//semgrep


	Ret = ((ID.QRO+1) * 16L) + (BrInx * 3);
	
	if (DebugCheckFunc(DEBUG_3TH_AUTO_REPORT, DEBUG_2ND_RX_ENABLE))
		fw_dbgf( D_TH_CK, VT_MAGENTA "Ret[%d]\n" VT_END, Ret);

#endif /* NEVER */

	return Ret;

}
#endif

#if 1
////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////
//Statistics
////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////
typedef enum
{
	VALUE_TYPE_INT8U_1BYTE  = 0x00,
	VALUE_TYPE_INT8S_1BYTE        ,
	VALUE_TYPE_INT8U_2BYTE        ,
	VALUE_TYPE_INT8S_2BYTE        ,
	VALUE_TYPE_INT16U             ,
	VALUE_TYPE_INT16S             ,
	VALUE_TYPE_INT32U             ,
} VALUE_TYPE;

#define VALUE_INIT_INT8U_1BYTE_MAX       0x00		//	0
#define VALUE_INIT_INT8U_1BYTE_MIN       0xFF		//	255
	
#define VALUE_INIT_INT8S_1BYTE_MAX       0x80		// -128
#define VALUE_INIT_INT8S_1BYTE_MIN       0x7F		//	127

// 정수부. 소수부 
#define VALUE_INIT_INT8U_2BYTE_HIGH_MAX  0x00		//  0
#define VALUE_INIT_INT8U_2BYTE_LOW_MAX   0x00		//	0
	
#define VALUE_INIT_INT8U_2BYTE_HIGH_MIN  0xFF		//  255
#define VALUE_INIT_INT8U_2BYTE_LOW_MIN   0x00		//	0

#define VALUE_INIT_INT8S_2BYTE_HIGH_MAX  0x80		// -128
#define VALUE_INIT_INT8S_2BYTE_LOW_MAX   0x00		//	0
	
#define VALUE_INIT_INT8S_2BYTE_HIGH_MIN  0x7F		//  127
#define VALUE_INIT_INT8S_2BYTE_LOW_MIN   0x00		//	0


void StatsInit(void)
{
	memset(g_CurrStatsSts, 0, sizeof(ST_StatsStsStr));
	g_SysSts->StatsAvgCnt = 1;	//Init 1

//	fw_dbgf( D_TH_CK, VT_RED "\n" VT_END);	//2021-09-24	//2021-03-23
}

void SimStatsInit(void)
{
	memset(g_CurrSimStatsSts, 0, sizeof(ST_SimStatsStsStr));
	g_CurrSimStatsSts->StatsAvgCnt = 1;	//Init 1
}
#ifdef NEVER

typedef enum
{
	STATS_DEBUG_CurrentTemp  		   = 150,
	STATS_DEBUG_PD0Pwr             			,
	STATS_DEBUG_ExtPD0Pwr             		,
	STATS_DEBUG_FwdCalPwr_3G_S             	,
	STATS_DEBUG_FwdOutDtuAttn_3G_S         	,
	STATS_DEBUG_FwdCalPwr_2G_S              ,
	STATS_DEBUG_FwdOutDtuAttn_2G            ,
	STATS_DEBUG_FwdCalPwr_Lte08_S           ,
	STATS_DEBUG_FwdOutDtuAttn_Lte08_S       ,
	STATS_DEBUG_FwdPwr_Lte18_S              ,
	STATS_DEBUG_FwdOutAttn_Lte18_S          ,

  
	
	STATS_DEBUG_DelayMeasuredValue_Lte21    ,
	STATS_DEBUG_DelayMeasuredValue_Lte4th   ,
	STATS_DEBUG_FwdPwr_WLte21_S             ,
	STATS_DEBUG_FwdOutAttn_WLte21_S         ,
	STATS_DEBUG_FwdPwr_WLte21_M             ,
	STATS_DEBUG_FwdOutAttn_WLte21_M         ,
	STATS_DEBUG_FwdPwr_Lte4th_20M_S         ,
	STATS_DEBUG_FwdOutAttn_Lte4th_20M_S     ,
	STATS_DEBUG_FwdPwr_Lte4th_20M_M         ,
	STATS_DEBUG_FwdOutAttn_Lte4th_20M_M     ,
	STATS_DEBUG_FwdCalPwr_Lte21_S           ,
	STATS_DEBUG_FwdCalPwr_Lte21_M         	,
	STATS_DEBUG_FwdCalPwr_3G_M             	,
	STATS_DEBUG_FwdOutAttn_Lte21_S          ,
	STATS_DEBUG_FwdOutAttn_Lte21_M          ,
	STATS_DEBUG_FwdOutAttn_3G_M             ,
	STATS_DEBUG_ModuleTemp     				,
	STATS_DEBUG_DelayMeasureVal             ,
	STATS_DEBUG_BIPError0Cnt             	,
	STATS_DEBUG_ExtBIPError0Cnt             ,
	STATS_DEBUG_ExtBIPError1Cnt				,
	STATS_DEBUG_Rvs0InPwr             		,		//175
	STATS_DEBUG_Rvs1InPwr             		,
	STATS_DEBUG_Rvs0AlcAttn             	,
	STATS_DEBUG_Rvs1AlcAttn             	,
	STATS_DEBUG_AmpStsRetrunLoss            ,
	STATS_DEBUG_AmpVswr             		,		//180

	//2015-09-21
	STATS_DEBUG_FwdAmpVSWRFail_WLte21_S     ,
	STATS_DEBUG_FwdAmpVSWRFail_WLte21_M     ,
	STATS_DEBUG_FwdAmpVSWRFail_Lte4th_S     ,
	STATS_DEBUG_FwdAmpVSWRFail_Lte4th_M     ,

	STATS_DEBUG_AmpFeedBackAtt              ,
	STATS_DEBUG_AmpFeedBackAttOffset        ,
	
	STATS_DEBUG_Opt0Alarm        			,
	STATS_DEBUG_ExtOpt0Alarm        		,
	STATS_DEBUG_ExtOpt1Alarm       		 	,

	STATS_DEBUG_Bip0SumCnt       		 	,
	STATS_DEBUG_ExtBip0SumCnt       		,
	STATS_DEBUG_ExtBip1SumCnt       		,


	STATS_DEBUG_Rvs0Attn       				,
	STATS_DEBUG_Rvs0OffsetAttn       		,
	STATS_DEBUG_FwdOffsetAttn       		,


	STATS_DEBUG_AmpFwdOffsetAttn       		,
	STATS_DEBUG_DigRvsAttn       			,
	//2015-11-23
	STATS_DEBUG_SpfVccBr0                   ,
	STATS_DEBUG_SpfTxBiasBr0                ,
	STATS_DEBUG_SpfVccExt0                  ,
	STATS_DEBUG_SpfTxBiasExt0               ,
	STATS_DEBUG_SpfVccExt1                  ,
	STATS_DEBUG_SpfTxBiasExt1               ,
	STATS_DEBUG_SpfTempBr0                  ,
	STATS_DEBUG_SpfTempExt0                 ,
	STATS_DEBUG_SpfTempExt1                 ,
//2016-05-24
	STATS_DEBUG_FwdPwr_Lte4th_10M_S         ,
	STATS_DEBUG_FwdOutAttn_Lte4th_10M_S     ,
	STATS_DEBUG_FwdPwr_Lte4th_20M_10M_S     ,
	STATS_DEBUG_FwdOutAttn_Lte4th_20M_10M_S ,
	STATS_DEBUG_FwdPwr_Lte4th_10M_M         ,
	STATS_DEBUG_FwdOutAttn_Lte4th_10M_M     ,
	STATS_DEBUG_FwdPwr_Lte4th_20M_10M_M     ,
	STATS_DEBUG_FwdOutAttn_Lte4th_20M_10M_M ,
	STATS_DEBUG_DelayMeasureRo              ,	//2016-05-25
		
	STATS_DEBUG_RvsDigInPwr       			,		//2016-07-06


	STATS_DEBUG_FwdOutPwr            	 	,
	STATS_DEBUG_FwdOutAttn         			,


	//

} STATS_DEBUG;
#endif /* NEVER */

INT8U StatsDebugCheck(INT8U DebugNum)
{
//	USART1Printf("[%s] [%d][%d][%d]\n", __FUNCTION__, DebugMode[0], DebugMode[2], DebugNum);


#ifdef NEVER
	if ( ( DebugMode[0] && (DebugMode[2] >= 150) && (DebugMode[2] == DebugNum) ) ||
	     ( DebugMode[0] && (DebugMode[1] == 3) && (DebugMode[2] >= 150)) )
	{
		return DebugNum;
	}	
#endif /* NEVER */

	return DebugNum;//FALSE;
}


void StatsFunc(void)
{
#if 1
	INT16U StatCalAvgCnt = 0;		//float g_SysSts->StatCalAvgVal[STATS_AVG_MAX] 반드시 확인 할 것.
	INT16U RealDelay = 0;
	INT8U  SendDelay[2] ={ 0, 0};

	Agent_Lock();

//	fw_dbgf(D_INFO,"StatsAvgCnt[%d]\n", g_SysSts->StatsAvgCnt);

	if (g_SysSts->StatsAvgCnt == 1)		//통계 시작 시간 갱신
	{
		g_CurrStatsSts->StatsReportPeriod = g_IRoSts->StatsReportPeriod;
		
		memcpy((INT8U *)&g_CurrStatsSts->StatsStartTime, 	(INT8U *)&g_IRoSts->Systemdatetime, 6);	
		if (g_CurrStatsSts->StatsStartTime.Second == 1) 	g_CurrStatsSts->StatsStartTime.Second = 0;
		memcpy((INT8U *)&g_IRoSts->StatsStartTime, 		(INT8U *)&g_CurrStatsSts->StatsStartTime, 6);	
		
#if 1	//2021-09-24	//2021-03-23
/*
		//if (g_SysSts->AmpOffContinueCntUpdateFlag == FALSE) g_SysSts->AmpOffContinueCntUpdateFlag = TRUE;
			fw_dbgf(D_INFO, VT_RED "StatsStartTime 20%d-%d-%d %d:%d:%d, %d\n" VT_END, g_CurrStatsSts->StatsStartTime.Year
																				, g_CurrStatsSts->StatsStartTime.Month
																				, g_CurrStatsSts->StatsStartTime.Day
																				, g_CurrStatsSts->StatsStartTime.Hour
																				, g_CurrStatsSts->StatsStartTime.Minute
																				, g_CurrStatsSts->StatsStartTime.Second, g_SysSts->AmpOffContinueCntUpdateFlag);
*/		
		if ( (g_CurrStatsSts->StatsStartTime.Hour == 0x00) &&
			 (g_CurrStatsSts->StatsStartTime.Minute == 0x00) )
		{
			if (g_SysSts->AmpOffContinueCntUpdateFlag == TRUE)
			{
//2025 pncr 25-12-03				AmpOffContinuCntStatsUpdate_Msm();
//2025 pncr 25-12-03				AmpOffContinuCntStatsUpdate_Asm();
//2025 pncr 25-12-03				AmpOffContinuCntStatsUpdate_Csm();

				AmpOffContinuCntClear_Msm();	//2021-09-24:10-27
				AmpOffContinuCntClear_Asm();	//2021-09-24:10-27
				AmpOffContinuCntClear_Csm();	//2021-09-24:10-27
				fw_dbgf(D_INFO, VT_YELLOW "StatsUppdate \n" VT_END);

				g_SysSts->AmpOffContinueCntUpdateFlag = FALSE;
			}
		}
		else
		{		
			g_SysSts->AmpOffContinueCntUpdateFlag = TRUE;
//2025 pncr 25-12-03			AmpOffContinuCntStatsUpdate_Msm();//2021-09-24:10-27
//2025 pncr 25-12-03			AmpOffContinuCntStatsUpdate_Asm();//2021-09-24:10-27
//2025 pncr 25-12-03			AmpOffContinuCntStatsUpdate_Csm();//2021-09-24:10-27
		}
#endif /* NEVER */

		if (DebugCheckFunc(DEBUG_3TH_AUTO_REPORT, DEBUG_2ND_RX_ENABLE))
		{
			fw_dbgf(D_INFO, VT_RED "StatsStartTime 20%d-%d-%d %d:%d:%d\n" VT_END, g_CurrStatsSts->StatsStartTime.Year
																				, g_CurrStatsSts->StatsStartTime.Month
																				, g_CurrStatsSts->StatsStartTime.Day
																				, g_CurrStatsSts->StatsStartTime.Hour
																				, g_CurrStatsSts->StatsStartTime.Minute
																				, g_CurrStatsSts->StatsStartTime.Second);
		}
	}

#ifdef CNPR_TEST_USE	//2018-11-16
#ifdef STATS_TEST

	if (g_IRoSts->TempUpperLmt == 100)
	{
		g_IRoSts->CurrentTemp = 85;

		g_IRoSts->PD0Pwr = -20;
		g_IRoSts->ExtPD0Pwr = -20;

		g_IRoSts->FwdCalPwr_3G_S[0] = 41;
		g_IRoSts->FwdCalPwr_3G_S[1] = 1;
		g_IRoSts->FwdOutDtuAttn_3G_S = 1;

		g_IRoSts->FwdCalPwr_2G[0] = 42;
		g_IRoSts->FwdCalPwr_2G[1] = 2;
		g_IRoSts->FwdOutDtuAttn_2G = 2;

		g_IRoSts->FwdCalPwr_Lte08_S[0] = 43;
		g_IRoSts->FwdCalPwr_Lte08_S[1] = 3;
		g_IRoSts->FwdOutDtuAttn_Lte08_S = 3;

		g_IRoSts->FwdPwr_Lte18_S[0] = 44;
		g_IRoSts->FwdPwr_Lte18_S[1] = 4;
		g_IRoSts->FwdOutAttn_Lte18_S = 4;

		g_IRoSts->FwdPwr_2G_Lte08_S[0] = 45;
		g_IRoSts->FwdPwr_2G_Lte08_S[1] = 5;
		g_IRoSts->FwdOutAttn_2G_Lte08_S = 5;

		g_IRoSts->FwdAmpVSWRFail_Lte18_S[0] = 1;
		g_IRoSts->FwdAmpVSWRFail_Lte18_S[1] = 1;

		g_IRoSts->FwdAmpVSWRFail_2G_Lte08_S[0] = 2;
		g_IRoSts->FwdAmpVSWRFail_2G_Lte08_S[1] = 2;

		g_IRoSts->DelayMeasuredDistace_Lte08[0] = 1;
		g_IRoSts->DelayMeasuredDistace_Lte08[1] = 1;

		g_IRoSts->SpfTempBr0[0] = 1;
		g_IRoSts->SpfTempBr0[1] = 1;

		g_IRoSts->SpfTempExt0[0] = 2;
		g_IRoSts->SpfTempExt0[1] = 2;

		g_IRoSts->FwdPwr_Lte08_M[0] = 46;
		g_IRoSts->FwdPwr_Lte08_M[1] = 6;
		g_IRoSts->FwdOutAttn_Lte08_M = 6;

		g_IRoSts->FwdPwr_Lte18_M[0] = 47;
		g_IRoSts->FwdPwr_Lte18_M[1] = 7;
		g_IRoSts->FwdOutAttn_Lte18_M = 7;

		g_IRoSts->DtuVolt.Siso[0] = 1;
		g_IRoSts->DtuVolt.Siso[1] = 1;
		g_IRoSts->DtuVolt.Mimo[0] = 2;
		g_IRoSts->DtuVolt.Mimo[1] = 2;

		g_IRoSts->FwdAmpVSWRFail_Lte08_M[0] = 3;
		g_IRoSts->FwdAmpVSWRFail_Lte08_M[1] = 3;
		g_IRoSts->FwdAmpVSWRFail_Lte18_M[0] = 4;
		g_IRoSts->FwdAmpVSWRFail_Lte18_M[1] = 4;
		g_IRoSts->FwdAmpVSWRFail_WLte21_S[0] = 5;
		g_IRoSts->FwdAmpVSWRFail_WLte21_S[1] = 5;
		g_IRoSts->FwdAmpVSWRFail_WLte21_M[0] = 6;
		g_IRoSts->FwdAmpVSWRFail_WLte21_M[1] = 6;
		g_IRoSts->FwdAmpVSWRFail_Lte26_S[0] = 7;
		g_IRoSts->FwdAmpVSWRFail_Lte26_S[1] = 7;
		g_IRoSts->FwdAmpVSWRFail_Lte26_M[0] = 8;
		g_IRoSts->FwdAmpVSWRFail_Lte26_M[1] = 8;

		g_IRoSts->DelayMeasuredDistace_Lte18[0] = 2;
		g_IRoSts->DelayMeasuredDistace_Lte18[1] = 2;
		g_IRoSts->DelayMeasuredDistace_Lte21[0] = 3;
		g_IRoSts->DelayMeasuredDistace_Lte21[1] = 3;
		g_IRoSts->DelayMeasuredDistace_Lte26[0] = 4;
		g_IRoSts->DelayMeasuredDistace_Lte26[1] = 4;

		g_IRoSts->FwdPwr_WLte21_S[0] = 47;
		g_IRoSts->FwdPwr_WLte21_S[1] = 7;
		g_IRoSts->FwdOutAttn_WLte21_S = 7;

		g_IRoSts->FwdPwr_WLte21_M[0] = 48;
		g_IRoSts->FwdPwr_WLte21_M[1] = 8;
		g_IRoSts->FwdOutAttn_WLte21_M = 8;

		g_IRoSts->FwdCalPwr_Lte26_20M_S[0] = 49;
		g_IRoSts->FwdCalPwr_Lte26_20M_S[1] = 9;
		g_IRoSts->FwdOutDtuAttn_Lte26_20M_S = 9;

		g_IRoSts->FwdCalPwr_Lte26_20M_M[0] = 51;
		g_IRoSts->FwdCalPwr_Lte26_20M_M[1] = 1;
		g_IRoSts->FwdOutDtuAttn_Lte26_20M_M = 11;

		g_IRoSts->FwdCalPwr_Lte21_S[0] = 52;
		g_IRoSts->FwdCalPwr_Lte21_S[1] = 2;
		
		g_IRoSts->FwdCalPwr_Lte21_M[0] = 53;
		g_IRoSts->FwdCalPwr_Lte21_M[1] = 3;

		g_IRoSts->FwdCalPwr_3G_M[0] = 54;
		g_IRoSts->FwdCalPwr_3G_M[1] = 4;

		g_IRoSts->FwdOutDtuAttn_Lte21_S = 12;
		g_IRoSts->FwdOutDtuAttn_Lte21_M = 13;
		g_IRoSts->FwdOutDtuAttn_3G_M = 14;

		g_IRoSts->SpfVccBr0[0] = 1;
		g_IRoSts->SpfVccBr0[1] = 1;
		g_IRoSts->SpfVccExt0[0] = 2;
		g_IRoSts->SpfVccExt0[1] = 2;
		g_IRoSts->SpfTxBiasBr0[0] = 3;
		g_IRoSts->SpfTxBiasBr0[1] = 3;
		g_IRoSts->SpfTxBiasExt0[0] = 4;
		g_IRoSts->SpfTxBiasExt0[1] = 4;

		g_IRoSts->FwdCalPwr_Lte26_10M_S[0] = 52;
		g_IRoSts->FwdCalPwr_Lte26_10M_S[1] = 2;
		g_IRoSts->FwdOutDtuAttn_Lte26_10M_S = 12;
		g_IRoSts->FwdCalPwr_Lte26_10M_M[0] = 53;
		g_IRoSts->FwdCalPwr_Lte26_10M_M[1] = 3;
		g_IRoSts->FwdOutDtuAttn_Lte26_10M_M = 13;


		g_IRoSts->FwdPwr_Lte26_20M_10M_S[0] = 54;
		g_IRoSts->FwdPwr_Lte26_20M_10M_S[1] = 4;
		g_IRoSts->FwdOutAttn_Lte26_20M_10M_S = 14;
		g_IRoSts->FwdPwr_Lte26_20M_10M_M[0] = 55;
		g_IRoSts->FwdPwr_Lte26_20M_10M_M[1] = 5;
		g_IRoSts->FwdOutAttn_Lte26_20M_10M_M = 15;

		g_IRoSts->FwdOutDtuAttn_Lte18_S = 16;
		g_IRoSts->FwdOutDtuAttn_Lte18_M = 17;

		g_IRoSts->FwdOutVariAttn_WLte21_S = 1;
		g_IRoSts->FwdOutVariAttn_WLte21_M = 2;
		g_IRoSts->FwdOutVariAttn_2G_Lte08_S = 3;
		g_IRoSts->FwdOutVariAttn_Lte08_M = 4;
		g_IRoSts->FwdOutVariAttn_Lte18_S = 5;
		g_IRoSts->FwdOutVariAttn_Lte18_M = 6;
		g_IRoSts->FwdOutVariAttn_Lte26_20M_10M_S = 7;
		g_IRoSts->FwdOutVariAttn_Lte26_20M_10M_M = 8;

		g_IRoSts->FwdOutDtuAttn_Lte08_M = 19;
	
		g_IRoSts->ModuleTemp[PAU_WLTE21_S_INX] = 30;
		g_IRoSts->ModuleTemp[PAU_2G_LTE08_S_INX] = 31;
		g_IRoSts->ModuleTemp[PAU_LTE18_S_INX] = 32;
		g_IRoSts->ModuleTemp[PAU_LTE26_S_INX] = 33;
		g_IRoSts->ModuleTemp[PAU_WLTE21_M_INX] = 34;
		g_IRoSts->ModuleTemp[PAU_LTE08_M_INX] = 35;
		g_IRoSts->ModuleTemp[PAU_LTE18_M_INX] = 36;
		g_IRoSts->ModuleTemp[PAU_LTE26_M_INX] = 37;

		g_IRoSts->PsuTemp = 40;
	
		g_IRoSts->BIPError0Cnt[0] = 1;
		g_IRoSts->BIPError0Cnt[1] = 2;
		g_IRoSts->ExtBIPError0Cnt[0] = 2;
		g_IRoSts->ExtBIPError0Cnt[1] = 3;
		g_IRoSts->ExtBIPError1Cnt[0] = 4;
		g_IRoSts->ExtBIPError1Cnt[1] = 5;
		g_IRoSts->ExtBIPError2Cnt[0] = 6;
		g_IRoSts->ExtBIPError2Cnt[1] = 7;
	

		g_IRoSts->Rvs0InPwr.WLte21_S[0] = -41;
		g_IRoSts->Rvs0InPwr.WLte21_S[1] = -1;
		g_IRoSts->Rvs0InPwr._2G_Lte08_S[0] = -42;
		g_IRoSts->Rvs0InPwr._2G_Lte08_S[1] = -2;
		g_IRoSts->Rvs0InPwr.Lte18_S[0] = -43;
		g_IRoSts->Rvs0InPwr.Lte18_S[1] = -3;
		g_IRoSts->Rvs0InPwr.Lte26_20M_S[0] = -44;
		g_IRoSts->Rvs0InPwr.Lte26_20M_S[1] = -4;
		g_IRoSts->Rvs0InPwr.WLte21_M[0] = -45;
		g_IRoSts->Rvs0InPwr.WLte21_M[1] = -5;
		g_IRoSts->Rvs0InPwr.Lte08_M[0] = -46;
		g_IRoSts->Rvs0InPwr.Lte08_M[1] = -6;
		g_IRoSts->Rvs0InPwr.Lte18_M[0] = -47;
		g_IRoSts->Rvs0InPwr.Lte18_M[1] = -7;
		g_IRoSts->Rvs0InPwr.Lte26_20M_M[0] = -48;
		g_IRoSts->Rvs0InPwr.Lte26_20M_M[1] = -8;

		g_IRoSts->AmpStsRvs0AlcAttn.WLte21_S = 10;
		g_IRoSts->AmpStsRvs0AlcAttn._2G_Lte08_S = 11;
		g_IRoSts->AmpStsRvs0AlcAttn.Lte18_S = 12;
		g_IRoSts->AmpStsRvs0AlcAttn.Lte26_20M_S = 13;
		g_IRoSts->AmpStsRvs0AlcAttn.WLte21_M = 14;
		g_IRoSts->AmpStsRvs0AlcAttn.Lte08_M = 15;
		g_IRoSts->AmpStsRvs0AlcAttn.Lte18_M = 16;
		g_IRoSts->AmpStsRvs0AlcAttn.Lte26_20M_M = 17;

		g_IRoSts->Rvs1InPwr.Lte26_10M_S[0] = -49;
		g_IRoSts->Rvs1InPwr.Lte26_10M_S[1] = -9;
		g_IRoSts->Rvs1InPwr.Lte26_10M_M[0] = -51;
		g_IRoSts->Rvs1InPwr.Lte26_10M_M[1] = -1;

		g_IRoSts->AmpStsRvs1AlcAttn.Lte26_10M_S = 18;
		g_IRoSts->AmpStsRvs1AlcAttn.Lte26_10M_M = 19;

		g_IRoSts->AmpStsRetrunLoss.WLte21_S[0] = 41;
		g_IRoSts->AmpStsRetrunLoss.WLte21_S[1] = 1;
		g_IRoSts->AmpStsRetrunLoss._2G_Lte08_S[0] = 42;
		g_IRoSts->AmpStsRetrunLoss._2G_Lte08_S[1] = 2;
		g_IRoSts->AmpStsRetrunLoss.Lte18_S[0] = 43;
		g_IRoSts->AmpStsRetrunLoss.Lte18_S[1] = 3;
		g_IRoSts->AmpStsRetrunLoss.Lte26_20M_10M_S[0] = 44;
		g_IRoSts->AmpStsRetrunLoss.Lte26_20M_10M_S[1] = 4;
		g_IRoSts->AmpStsRetrunLoss.WLte21_M[0] = 45;
		g_IRoSts->AmpStsRetrunLoss.WLte21_M[1] = 5;
		g_IRoSts->AmpStsRetrunLoss.Lte08_M[0] = 46;
		g_IRoSts->AmpStsRetrunLoss.Lte08_M[1] = 6;
		g_IRoSts->AmpStsRetrunLoss.Lte18_M[0] = 47;
		g_IRoSts->AmpStsRetrunLoss.Lte18_M[1] = 7;
		g_IRoSts->AmpStsRetrunLoss.Lte26_20M_10M_M[0] = 48;
		g_IRoSts->AmpStsRetrunLoss.Lte26_20M_10M_M[1] = 8;

		g_IRoSts->DelayMeasureRo.Ext0_iRo[0] = 1;
		g_IRoSts->DelayMeasureRo.Ext0_iRo[1] = 1;
		g_IRoSts->DelayMeasureRo.Reserved[0] = 2;
		g_IRoSts->DelayMeasureRo.Reserved[1] = 2;


		g_IRoSts->Rvs0DigInPwr.Wcdma[0] = -51;
		g_IRoSts->Rvs0DigInPwr.Wcdma[1] = -1;
		g_IRoSts->Rvs0DigInPwr.Lte21[0] = -52;
		g_IRoSts->Rvs0DigInPwr.Lte21[1] = -2;
		g_IRoSts->Rvs0DigInPwr.Cdma[0] = -53;
		g_IRoSts->Rvs0DigInPwr.Cdma[1] = -3;
		g_IRoSts->Rvs0DigInPwr.Lte08[0] = -54;
		g_IRoSts->Rvs0DigInPwr.Lte08[1] = -4;
		g_IRoSts->Rvs0DigInPwr.Lte18[0] = -55;
		g_IRoSts->Rvs0DigInPwr.Lte18[1] = -5;
		g_IRoSts->Rvs0DigInPwr.Lte26_20M[0] = -56;
		g_IRoSts->Rvs0DigInPwr.Lte26_20M[1] = -6;
		g_IRoSts->Rvs0DigInPwr.Lte26_10M[0] = -57;
		g_IRoSts->Rvs0DigInPwr.Lte26_10M[1] = -7;
		g_IRoSts->Rvs0DigInPwr.Reserved[0] = -58;
		g_IRoSts->Rvs0DigInPwr.Reserved[1] = -8;

		g_IRoSts->Rvs1DigInPwr.Wcdma[0] = -61;
		g_IRoSts->Rvs1DigInPwr.Wcdma[1] = -1;
		g_IRoSts->Rvs1DigInPwr.Lte21[0] = -62;
		g_IRoSts->Rvs1DigInPwr.Lte21[1] = -2;
		g_IRoSts->Rvs1DigInPwr.Cdma[0] = -63;
		g_IRoSts->Rvs1DigInPwr.Cdma[1] = -3;
		g_IRoSts->Rvs1DigInPwr.Lte08[0] = -64;
		g_IRoSts->Rvs1DigInPwr.Lte08[1] = -4;
		g_IRoSts->Rvs1DigInPwr.Lte18[0] = -65;
		g_IRoSts->Rvs1DigInPwr.Lte18[1] = -5;
		g_IRoSts->Rvs1DigInPwr.Lte26_20M[0] = -66;
		g_IRoSts->Rvs1DigInPwr.Lte26_20M[1] = -6;
		g_IRoSts->Rvs1DigInPwr.Lte26_10M[0] = -67;
		g_IRoSts->Rvs1DigInPwr.Lte26_10M[1] = -7;
		g_IRoSts->Rvs1DigInPwr.Reserved[0] = -68;
		g_IRoSts->Rvs1DigInPwr.Reserved[1] = -8;


		g_IRoSts->AcInVolt[0] = 0x8;		//2201
		g_IRoSts->AcInVolt[1] = 0x99;

		g_IRoSts->DcOutVolt._50_2V[0] = 0x1;
		g_IRoSts->DcOutVolt._50_2V[1] = 0xF6;
		g_IRoSts->DcOutVolt._5_8V[0] = 0x00;
		g_IRoSts->DcOutVolt._5_8V[1] = 0x3A;
		g_IRoSts->DcOutVolt._24V[0] = 0x00;
		g_IRoSts->DcOutVolt._24V[1] = 0xF0;

		g_IRoSts->BatteryVolt[0] = 0x2;		//60.1
		g_IRoSts->BatteryVolt[1] = 0x9;
		
		g_IRoSts->LoadCurrent._50_2V[0] = 0x3;		//1001
		g_IRoSts->LoadCurrent._50_2V[1] = 0xe9;
		g_IRoSts->LoadCurrent._5_8V[0] = 0x3;		//1002
		g_IRoSts->LoadCurrent._5_8V[1] = 0xeA;
		g_IRoSts->LoadCurrent._24V[0] = 0x3;		//1003
		g_IRoSts->LoadCurrent._24V[1] = 0xeb;

		g_IRoSts->RcuCpuDutyCycle = 0x3c;		//60
		g_IRoSts->DtuCpuDutyCycle[DTU_SISO] = 0x3d;		//61
		g_IRoSts->DtuCpuDutyCycle[DTU_MIMO] = 0x3e;		//62


		g_IRoSts->AmpFeedBackTempAtt.WLte21_S = 20;
		g_IRoSts->AmpFeedBackTempAtt._2G_Lte08_S = 21;
		g_IRoSts->AmpFeedBackTempAtt.Lte18_S = 22;
		g_IRoSts->AmpFeedBackTempAtt.Lte26_20M_10M_S = 23;
		g_IRoSts->AmpFeedBackTempAtt.WLte21_M = 24;
		g_IRoSts->AmpFeedBackTempAtt.Lte08_M = 25;
		g_IRoSts->AmpFeedBackTempAtt.Lte18_M = 26;
		g_IRoSts->AmpFeedBackTempAtt.Lte26_20M_10M_M = 27;

		g_IRoSts->AmpFeedBackPwr.WLte21_S[0] = 41;
		g_IRoSts->AmpFeedBackPwr.WLte21_S[1] = 1;
		g_IRoSts->AmpFeedBackPwr._2G_Lte08_S[0] = 42;
		g_IRoSts->AmpFeedBackPwr._2G_Lte08_S[1] = 2;
		g_IRoSts->AmpFeedBackPwr.Lte18_S[0] = 43;
		g_IRoSts->AmpFeedBackPwr.Lte18_S[1] = 3;
		g_IRoSts->AmpFeedBackPwr.Lte26_20M_10M_S[0] = 44;
		g_IRoSts->AmpFeedBackPwr.Lte26_20M_10M_S[1] = 4;
		g_IRoSts->AmpFeedBackPwr.WLte21_M[0] = 45;
		g_IRoSts->AmpFeedBackPwr.WLte21_M[1] = 5;
		g_IRoSts->AmpFeedBackPwr.Lte08_M[0] = 46;
		g_IRoSts->AmpFeedBackPwr.Lte08_M[1] = 6;
		g_IRoSts->AmpFeedBackPwr.Lte18_M[0] = 47;
		g_IRoSts->AmpFeedBackPwr.Lte18_M[1] = 7;
		g_IRoSts->AmpFeedBackPwr.Lte26_20M_10M_M[0] = 48;
		g_IRoSts->AmpFeedBackPwr.Lte26_20M_10M_M[1] = 8;

		g_IRoSts->SfpTxPwr_5G[DTU_SISO].Main[0] = 241;
		g_IRoSts->SfpTxPwr_5G[DTU_SISO].Main[1] = 1;
		g_IRoSts->SfpTxPwr_5G[DTU_SISO].Ext0[0] = 242;
		g_IRoSts->SfpTxPwr_5G[DTU_SISO].Ext0[1] = 2;
		g_IRoSts->SfpTxPwr_5G[DTU_MIMO].Main[0] = 243;
		g_IRoSts->SfpTxPwr_5G[DTU_MIMO].Main[1] = 3;
		g_IRoSts->SfpTxPwr_5G[DTU_MIMO].Ext0[0] = 244;
		g_IRoSts->SfpTxPwr_5G[DTU_MIMO].Ext0[1] = 4;

		g_IRoSts->TempOdu[DTU_SISO] = 0x3D;		//61
		g_IRoSts->TempOdu[DTU_MIMO] = 0x3e;		//62

		g_IRoSts->Fwd0DigInPwr.Wcdma = 0xE2;
		g_IRoSts->Fwd0DigInPwr.Cdma = 0xE3;
		g_IRoSts->Fwd0DigInPwr.Lte08 = 0xE4;
		g_IRoSts->Fwd0DigInPwr.Lte18 = 0xE5;
		g_IRoSts->Fwd0DigInPwr.Lte21 = 0xE6;
		g_IRoSts->Fwd0DigInPwr.Lte26_20M = 0xE7;
		g_IRoSts->Fwd0DigInPwr.Lte26_10M = 0xE8;
		g_IRoSts->Fwd0DigInPwr.WiBro = 0xE9;
		g_IRoSts->Fwd0DigInPwr.WcdmaSec2 = 0xEA;
		g_IRoSts->Fwd0DigInPwr.Rs = 0xEB;

		g_IRoSts->Fwd1DigInPwr.Wcdma = 0xD2;
		g_IRoSts->Fwd1DigInPwr.Cdma = 0xD3;
		g_IRoSts->Fwd1DigInPwr.Lte08 = 0xD4;
		g_IRoSts->Fwd1DigInPwr.Lte18 = 0xD5;
		g_IRoSts->Fwd1DigInPwr.Lte21 = 0xD6;
		g_IRoSts->Fwd1DigInPwr.Lte26_20M = 0xD7;
		g_IRoSts->Fwd1DigInPwr.Lte26_10M = 0xD8;
		g_IRoSts->Fwd1DigInPwr.WiBro = 0xD9;
		g_IRoSts->Fwd1DigInPwr.WcdmaSec2 = 0xDA;
		g_IRoSts->Fwd1DigInPwr.Rs = 0xDB;

		g_IRoSts->AmpStsRx0DetVolt.WLte21_S[0] = 41;
		g_IRoSts->AmpStsRx0DetVolt.WLte21_S[1] = 1;
		g_IRoSts->AmpStsRx0DetVolt._2G_Lte08_S[0] = 42;
		g_IRoSts->AmpStsRx0DetVolt._2G_Lte08_S[1] = 2;
		g_IRoSts->AmpStsRx0DetVolt.Lte18_S[0] = 43;
		g_IRoSts->AmpStsRx0DetVolt.Lte18_S[1] = 3;
		g_IRoSts->AmpStsRx0DetVolt.Lte26_20M_S[0] = 44;
		g_IRoSts->AmpStsRx0DetVolt.Lte26_20M_S[1] = 4;
		g_IRoSts->AmpStsRx0DetVolt.WLte21_M[0] = 45;
		g_IRoSts->AmpStsRx0DetVolt.WLte21_M[1] = 5;
		g_IRoSts->AmpStsRx0DetVolt.Lte08_M[0] = 46;
		g_IRoSts->AmpStsRx0DetVolt.Lte08_M[1] = 6;
		g_IRoSts->AmpStsRx0DetVolt.Lte18_M[0] = 47;
		g_IRoSts->AmpStsRx0DetVolt.Lte18_M[1] = 7;
		g_IRoSts->AmpStsRx0DetVolt.Lte26_20M_M[0] = 48;
		g_IRoSts->AmpStsRx0DetVolt.Lte26_20M_M[1] = 8;

		g_IRoSts->AmpStsRx1DetVolt.Lte26_10M_S[0] = 44;
		g_IRoSts->AmpStsRx1DetVolt.Lte26_10M_S[1] = 4;
		g_IRoSts->AmpStsRx1DetVolt.Lte26_10M_M[0] = 48;
		g_IRoSts->AmpStsRx1DetVolt.Lte26_10M_M[1] = 8;

		g_IRoSts->Rvs0OutPwr.WLte21_S[0] = -11;
		g_IRoSts->Rvs0OutPwr.WLte21_S[1] = -1;
		g_IRoSts->Rvs0OutPwr._2G_Lte08_S[0] = -12;
		g_IRoSts->Rvs0OutPwr._2G_Lte08_S[1] = -2;
		g_IRoSts->Rvs0OutPwr.Lte18_S[0] = -13;
		g_IRoSts->Rvs0OutPwr.Lte18_S[1] = -3;
		g_IRoSts->Rvs0OutPwr.Lte26_20M_S[0] = -14;
		g_IRoSts->Rvs0OutPwr.Lte26_20M_S[1] = -4;
		g_IRoSts->Rvs0OutPwr.WLte21_M[0] = -15;
		g_IRoSts->Rvs0OutPwr.WLte21_M[1] = -5;
		g_IRoSts->Rvs0OutPwr.Lte08_M[0] = -16;
		g_IRoSts->Rvs0OutPwr.Lte08_M[1] = -6;
		g_IRoSts->Rvs0OutPwr.Lte18_M[0] = -17;
		g_IRoSts->Rvs0OutPwr.Lte18_M[1] = -7;
		g_IRoSts->Rvs0OutPwr.Lte26_20M_M[0] = -18;
		g_IRoSts->Rvs0OutPwr.Lte26_20M_M[1] = -8;

		g_IRoSts->Rvs1OutPwr.Lte26_10M_S[0] = -19;
		g_IRoSts->Rvs1OutPwr.Lte26_10M_S[1] = -9;
		g_IRoSts->Rvs1OutPwr.Lte26_10M_M[0] = -21;
		g_IRoSts->Rvs1OutPwr.Lte26_10M_M[1] = -1;


		g_IRoSts->FwdDigPwr_DPD.WLte21_S[0] = -31;
		g_IRoSts->FwdDigPwr_DPD.WLte21_S[1] = -1;
		g_IRoSts->FwdDigPwr_DPD._2G_Lte08_S[0] = -32;
		g_IRoSts->FwdDigPwr_DPD._2G_Lte08_S[1] = -2;
		g_IRoSts->FwdDigPwr_DPD.Lte18_S[0] = -33;
		g_IRoSts->FwdDigPwr_DPD.Lte18_S[1] = -3;
		g_IRoSts->FwdDigPwr_DPD.Lte26_20M_10M_S[0] = -34;
		g_IRoSts->FwdDigPwr_DPD.Lte26_20M_10M_S[1] = -4;
		g_IRoSts->FwdDigPwr_DPD.WLte21_M[0] = -35;
		g_IRoSts->FwdDigPwr_DPD.WLte21_M[1] = -5;
		g_IRoSts->FwdDigPwr_DPD.Lte08_M[0] = -36;
		g_IRoSts->FwdDigPwr_DPD.Lte08_M[1] = -6;
		g_IRoSts->FwdDigPwr_DPD.Lte18_M[0] = -37;
		g_IRoSts->FwdDigPwr_DPD.Lte18_M[1] = -7;
		g_IRoSts->FwdDigPwr_DPD.Lte26_20M_10M_M[0] = -38;
		g_IRoSts->FwdDigPwr_DPD.Lte26_20M_10M_M[1] = -8;	


		g_IRoSts->FeedBackPwr_DPD.WLte21_S[0] = 0x0e;	//-401
		g_IRoSts->FeedBackPwr_DPD.WLte21_S[1] = 0x6f;
		g_IRoSts->FeedBackPwr_DPD._2G_Lte08_S[0] = 0x0e;
		g_IRoSts->FeedBackPwr_DPD._2G_Lte08_S[1] = 0x70;
		g_IRoSts->FeedBackPwr_DPD.Lte18_S[0] = 0x0e;
		g_IRoSts->FeedBackPwr_DPD.Lte18_S[1] = 0x71;
		g_IRoSts->FeedBackPwr_DPD.Lte26_20M_10M_S[0] = 0x0e;
		g_IRoSts->FeedBackPwr_DPD.Lte26_20M_10M_S[1] = 0x72;
		g_IRoSts->FeedBackPwr_DPD.WLte21_M[0] = 0x0e;
		g_IRoSts->FeedBackPwr_DPD.WLte21_M[1] = 0x73;
		g_IRoSts->FeedBackPwr_DPD.Lte08_M[0] = 0x0e;
		g_IRoSts->FeedBackPwr_DPD.Lte08_M[1] = 0x74;
		g_IRoSts->FeedBackPwr_DPD.Lte18_M[0] = 0x0e;
		g_IRoSts->FeedBackPwr_DPD.Lte18_M[1] = 0x75;
		g_IRoSts->FeedBackPwr_DPD.Lte26_20M_10M_M[0] = 0x0e;
		g_IRoSts->FeedBackPwr_DPD.Lte26_20M_10M_M[1] = 0x76;	

		g_IRoSts->DigFeedBackPwr.WLte21_S[0] = 0x0e;	//-501
		g_IRoSts->DigFeedBackPwr.WLte21_S[1] = 0x0b;
		g_IRoSts->DigFeedBackPwr._2G_Lte08_S[0] = 0x0e;
		g_IRoSts->DigFeedBackPwr._2G_Lte08_S[1] = 0x0c;
		g_IRoSts->DigFeedBackPwr.Lte18_S[0] = 0x0e;
		g_IRoSts->DigFeedBackPwr.Lte18_S[1] = 0x0d;
		g_IRoSts->DigFeedBackPwr.Lte26_20M_10M_S[0] = 0x0e;
		g_IRoSts->DigFeedBackPwr.Lte26_20M_10M_S[1] = 0x0e;
		g_IRoSts->DigFeedBackPwr.WLte21_M[0] = 0x0e;
		g_IRoSts->DigFeedBackPwr.WLte21_M[1] = 0x0f;
		g_IRoSts->DigFeedBackPwr.Lte08_M[0] = 0x0e;
		g_IRoSts->DigFeedBackPwr.Lte08_M[1] = 0x10;
		g_IRoSts->DigFeedBackPwr.Lte18_M[0] = 0x0e;
		g_IRoSts->DigFeedBackPwr.Lte18_M[1] = 0x11;
		g_IRoSts->DigFeedBackPwr.Lte26_20M_10M_M[0] = 0x0e;
		g_IRoSts->DigFeedBackPwr.Lte26_20M_10M_M[1] = 0x12;	

		g_IRoSts->AmpDcVolt.WLte21_S[0] = 0x0C;	//3301
		g_IRoSts->AmpDcVolt.WLte21_S[1] = 0x5e;
		g_IRoSts->AmpDcVolt._2G_Lte08_S[0] = 0x0C;
		g_IRoSts->AmpDcVolt._2G_Lte08_S[1] = 0x5F;
		g_IRoSts->AmpDcVolt.Lte18_S[0] = 0x0C;
		g_IRoSts->AmpDcVolt.Lte18_S[1] = 0x60;
		g_IRoSts->AmpDcVolt.Lte26_20M_10M_S[0] = 0x0C;
		g_IRoSts->AmpDcVolt.Lte26_20M_10M_S[1] = 0x61;
		g_IRoSts->AmpDcVolt.WLte21_M[0] = 0x0C;
		g_IRoSts->AmpDcVolt.WLte21_M[1] = 0x62;
		g_IRoSts->AmpDcVolt.Lte08_M[0] = 0x0C;
		g_IRoSts->AmpDcVolt.Lte08_M[1] = 0x63;
		g_IRoSts->AmpDcVolt.Lte18_M[0] = 0x0C;
		g_IRoSts->AmpDcVolt.Lte18_M[1] = 0x64;
		g_IRoSts->AmpDcVolt.Lte26_20M_10M_M[0] = 0x0C;
		g_IRoSts->AmpDcVolt.Lte26_20M_10M_M[1] = 0x65;	

		g_IRoSts->Rvs0Attn.WLte21_S = 10;
		g_IRoSts->Rvs0Attn._2G_Lte08_S = 11;
		g_IRoSts->Rvs0Attn.Lte18_S = 12;
		g_IRoSts->Rvs0Attn.Lte26_20M_S = 13;
		g_IRoSts->Rvs0Attn.WLte21_M = 14;
		g_IRoSts->Rvs0Attn.Lte08_M = 15;
		g_IRoSts->Rvs0Attn.Lte18_M = 16;
		g_IRoSts->Rvs0Attn.Lte26_20M_M = 17;

		g_IRoSts->Rvs1Attn.Lte26_10M_S = 18;
		g_IRoSts->Rvs1Attn.Lte26_10M_M = 19;

		g_IRoSts->Rvs0DtuTempAttn.WLte21_S = 1;	
		g_IRoSts->Rvs0DtuTempAttn._2G_Lte08_S = 2;
		g_IRoSts->Rvs0DtuTempAttn.Lte18_S = 3;
		g_IRoSts->Rvs0DtuTempAttn.Lte26_20M_S = 4;
		g_IRoSts->Rvs0DtuTempAttn.WLte21_M = 5;
		g_IRoSts->Rvs0DtuTempAttn.Lte08_M = 6;
		g_IRoSts->Rvs0DtuTempAttn.Lte18_M = 7;
		g_IRoSts->Rvs0DtuTempAttn.Lte26_20M_M = 8;

		g_IRoSts->FwdDtuTempAttn.WLte21_S = 11;	
		g_IRoSts->FwdDtuTempAttn._2G_Lte08_S = 12;
		g_IRoSts->FwdDtuTempAttn.Lte18_S = 13;
		g_IRoSts->FwdDtuTempAttn.Lte26_20M_10M_S = 14;
		g_IRoSts->FwdDtuTempAttn.WLte21_M = 15;
		g_IRoSts->FwdDtuTempAttn.Lte08_M = 16;
		g_IRoSts->FwdDtuTempAttn.Lte18_M = 17;
		g_IRoSts->FwdDtuTempAttn.Lte26_20M_10M_M = 18;		

		g_IRoSts->Counter_DPD.WLte21_S[0] = 0x01;	//16909060
		g_IRoSts->Counter_DPD.WLte21_S[1] = 0x02;
		g_IRoSts->Counter_DPD.WLte21_S[2] = 0x03;	
		g_IRoSts->Counter_DPD.WLte21_S[3] = 0x04;
		g_IRoSts->Counter_DPD._2G_Lte08_S[0] = 0x01;	//16909061
		g_IRoSts->Counter_DPD._2G_Lte08_S[1] = 0x02;
		g_IRoSts->Counter_DPD._2G_Lte08_S[2] = 0x03;	
		g_IRoSts->Counter_DPD._2G_Lte08_S[3] = 0x05;
		g_IRoSts->Counter_DPD.Lte18_S[0] = 0x01;	//16909062
		g_IRoSts->Counter_DPD.Lte18_S[1] = 0x02;
		g_IRoSts->Counter_DPD.Lte18_S[2] = 0x03;	
		g_IRoSts->Counter_DPD.Lte18_S[3] = 0x06;
		g_IRoSts->Counter_DPD.Lte26_20M_10M_S[0] = 0x01;	//16909063
		g_IRoSts->Counter_DPD.Lte26_20M_10M_S[1] = 0x02;
		g_IRoSts->Counter_DPD.Lte26_20M_10M_S[2] = 0x03;	
		g_IRoSts->Counter_DPD.Lte26_20M_10M_S[3] = 0x07;
		g_IRoSts->Counter_DPD.WLte21_M[0] = 0x01;			//16909064
		g_IRoSts->Counter_DPD.WLte21_M[1] = 0x02;
		g_IRoSts->Counter_DPD.WLte21_M[2] = 0x03;	
		g_IRoSts->Counter_DPD.WLte21_M[3] = 0x08;
		g_IRoSts->Counter_DPD.Lte08_M[0] = 0x01;			//16909065
		g_IRoSts->Counter_DPD.Lte08_M[1] = 0x02;
		g_IRoSts->Counter_DPD.Lte08_M[2] = 0x03;	
		g_IRoSts->Counter_DPD.Lte08_M[3] = 0x09;
		g_IRoSts->Counter_DPD.Lte18_M[0] = 0x01;			//16909066
		g_IRoSts->Counter_DPD.Lte18_M[1] = 0x02;
		g_IRoSts->Counter_DPD.Lte18_M[2] = 0x03;	
		g_IRoSts->Counter_DPD.Lte18_M[3] = 0x0a;
		g_IRoSts->Counter_DPD.Lte26_20M_10M_M[0] = 0x01;			//16909067
		g_IRoSts->Counter_DPD.Lte26_20M_10M_M[1] = 0x02;
		g_IRoSts->Counter_DPD.Lte26_20M_10M_M[2] = 0x03;	
		g_IRoSts->Counter_DPD.Lte26_20M_10M_M[3] = 0x0b;

		g_IRoSts->Counter_DPDReset[DTU_SISO][0] = 0x3;	//1001
		g_IRoSts->Counter_DPDReset[DTU_SISO][1] = 0xe9;
		g_IRoSts->Counter_DPDReset[DTU_SISO][2] = 0x3;	//1002
		g_IRoSts->Counter_DPDReset[DTU_SISO][3] = 0xea;
		g_IRoSts->Counter_DPDReset[DTU_MIMO][0] = 0x7;	//2001
		g_IRoSts->Counter_DPDReset[DTU_MIMO][1] = 0xd1;
		g_IRoSts->Counter_DPDReset[DTU_MIMO][2] = 0x7;	//2002
		g_IRoSts->Counter_DPDReset[DTU_MIMO][3] = 0xd2;
	
		g_IRoSts->DigRvs0Attn.WLte21_S = 21;	
		g_IRoSts->DigRvs0Attn._2G_Lte08_S = 22;
		g_IRoSts->DigRvs0Attn.Lte18_S = 23;
		g_IRoSts->DigRvs0Attn.Lte26_20M_S = 24;
		g_IRoSts->DigRvs0Attn.WLte21_M = 25;
		g_IRoSts->DigRvs0Attn.Lte08_M = 26;
		g_IRoSts->DigRvs0Attn.Lte18_M = 27;
		g_IRoSts->DigRvs0Attn.Lte26_20M_M = 28;				

		g_IRoSts->HardClippingCnt.WLte21_S[0] = 0x0C;	//3301
		g_IRoSts->HardClippingCnt.WLte21_S[1] = 0x5e;
		g_IRoSts->HardClippingCnt._2G_Lte08_S[0] = 0x0C;
		g_IRoSts->HardClippingCnt._2G_Lte08_S[1] = 0x5F;
		g_IRoSts->HardClippingCnt.Lte18_S[0] = 0x0C;
		g_IRoSts->HardClippingCnt.Lte18_S[1] = 0x60;
		g_IRoSts->HardClippingCnt.Lte26_20M_10M_S[0] = 0x0C;
		g_IRoSts->HardClippingCnt.Lte26_20M_10M_S[1] = 0x61;
		g_IRoSts->HardClippingCnt.WLte21_M[0] = 0x0C;
		g_IRoSts->HardClippingCnt.WLte21_M[1] = 0x62;
		g_IRoSts->HardClippingCnt.Lte08_M[0] = 0x0C;
		g_IRoSts->HardClippingCnt.Lte08_M[1] = 0x63;
		g_IRoSts->HardClippingCnt.Lte18_M[0] = 0x0C;
		g_IRoSts->HardClippingCnt.Lte18_M[1] = 0x64;
		g_IRoSts->HardClippingCnt.Lte26_20M_10M_M[0] = 0x0C;
		g_IRoSts->HardClippingCnt.Lte26_20M_10M_M[1] = 0x65;	

		g_IRoSts->LofCnt[0] = 0x1;	
		g_IRoSts->LofCnt[1] = 0x2;

		g_IRoSts->LofCnt_M[0] = 0x3;	
		g_IRoSts->LofCnt_M[1] = 0x4;

	}
	else
	{
		g_IRoSts->CurrentTemp = 1;

		g_IRoSts->PD0Pwr = -40;
		g_IRoSts->ExtPD0Pwr = -30;

		g_IRoSts->FwdCalPwr_3G_S[0] = 21;
		g_IRoSts->FwdCalPwr_3G_S[1] = 1;
		g_IRoSts->FwdOutDtuAttn_3G_S = 0;

		g_IRoSts->FwdCalPwr_2G[0] = 22;
		g_IRoSts->FwdCalPwr_2G[1] = 2;
		g_IRoSts->FwdOutDtuAttn_2G = 0;

		g_IRoSts->FwdCalPwr_Lte08_S[0] = 23;
		g_IRoSts->FwdCalPwr_Lte08_S[1] = 3;
		g_IRoSts->FwdOutDtuAttn_Lte08_S = 0;

		g_IRoSts->FwdPwr_Lte18_S[0] = 24;
		g_IRoSts->FwdPwr_Lte18_S[1] = 4;
		g_IRoSts->FwdOutAttn_Lte18_S = 0;

		g_IRoSts->FwdPwr_2G_Lte08_S[0] = 25;
		g_IRoSts->FwdPwr_2G_Lte08_S[1] = 5;
		g_IRoSts->FwdOutAttn_2G_Lte08_S = 0;

		g_IRoSts->FwdAmpVSWRFail_Lte18_S[0] = 0;
		g_IRoSts->FwdAmpVSWRFail_Lte18_S[1] = 1;

		g_IRoSts->FwdAmpVSWRFail_2G_Lte08_S[0] = 0;
		g_IRoSts->FwdAmpVSWRFail_2G_Lte08_S[1] = 2;

		g_IRoSts->DelayMeasuredDistace_Lte08[0] = 0;
		g_IRoSts->DelayMeasuredDistace_Lte08[1] = 1;

		g_IRoSts->SpfTempBr0[0] = 0;
		g_IRoSts->SpfTempBr0[1] = 1;

		g_IRoSts->SpfTempExt0[0] = 0;
		g_IRoSts->SpfTempExt0[1] = 2;

		g_IRoSts->FwdPwr_Lte08_M[0] = 26;
		g_IRoSts->FwdPwr_Lte08_M[1] = 6;
		g_IRoSts->FwdOutAttn_Lte08_M = 0;

		g_IRoSts->FwdPwr_Lte18_M[0] = 27;
		g_IRoSts->FwdPwr_Lte18_M[1] = 7;
		g_IRoSts->FwdOutAttn_Lte18_M = 0;

		g_IRoSts->DtuVolt.Siso[0] = 0;
		g_IRoSts->DtuVolt.Siso[1] = 1;
		g_IRoSts->DtuVolt.Mimo[0] = 0;
		g_IRoSts->DtuVolt.Mimo[1] = 2;

		g_IRoSts->FwdAmpVSWRFail_Lte08_M[0] = 0;
		g_IRoSts->FwdAmpVSWRFail_Lte08_M[1] = 3;
		g_IRoSts->FwdAmpVSWRFail_Lte18_M[0] = 0;
		g_IRoSts->FwdAmpVSWRFail_Lte18_M[1] = 4;
		g_IRoSts->FwdAmpVSWRFail_WLte21_S[0] = 0;
		g_IRoSts->FwdAmpVSWRFail_WLte21_S[1] = 5;
		g_IRoSts->FwdAmpVSWRFail_WLte21_M[0] = 0;
		g_IRoSts->FwdAmpVSWRFail_WLte21_M[1] = 6;
		g_IRoSts->FwdAmpVSWRFail_Lte26_S[0] = 0;
		g_IRoSts->FwdAmpVSWRFail_Lte26_S[1] = 7;
		g_IRoSts->FwdAmpVSWRFail_Lte26_M[0] = 0;
		g_IRoSts->FwdAmpVSWRFail_Lte26_M[1] = 8;

		g_IRoSts->DelayMeasuredDistace_Lte18[0] = 0;
		g_IRoSts->DelayMeasuredDistace_Lte18[1] = 2;
		g_IRoSts->DelayMeasuredDistace_Lte21[0] = 0;
		g_IRoSts->DelayMeasuredDistace_Lte21[1] = 3;
		g_IRoSts->DelayMeasuredDistace_Lte26[0] = 0;
		g_IRoSts->DelayMeasuredDistace_Lte26[1] = 4;

		g_IRoSts->FwdPwr_WLte21_S[0] = 27;
		g_IRoSts->FwdPwr_WLte21_S[1] = 7;
		g_IRoSts->FwdOutAttn_WLte21_S = 0;

		g_IRoSts->FwdPwr_WLte21_M[0] = 28;
		g_IRoSts->FwdPwr_WLte21_M[1] = 8;
		g_IRoSts->FwdOutAttn_WLte21_M = 0;

		g_IRoSts->FwdCalPwr_Lte26_20M_S[0] = 29;
		g_IRoSts->FwdCalPwr_Lte26_20M_S[1] = 9;
		g_IRoSts->FwdOutDtuAttn_Lte26_20M_S = 0;

		g_IRoSts->FwdCalPwr_Lte26_20M_M[0] = 21;
		g_IRoSts->FwdCalPwr_Lte26_20M_M[1] = 1;
		g_IRoSts->FwdOutDtuAttn_Lte26_20M_M = 0;

		g_IRoSts->FwdCalPwr_Lte21_S[0] = 22;
		g_IRoSts->FwdCalPwr_Lte21_S[1] = 2;
		
		g_IRoSts->FwdCalPwr_Lte21_M[0] = 23;
		g_IRoSts->FwdCalPwr_Lte21_M[1] = 3;

		g_IRoSts->FwdCalPwr_3G_M[0] = 24;
		g_IRoSts->FwdCalPwr_3G_M[1] = 4;

		g_IRoSts->FwdOutDtuAttn_Lte21_S = 0;
		g_IRoSts->FwdOutDtuAttn_Lte21_M = 0;
		g_IRoSts->FwdOutDtuAttn_3G_M = 0;

		g_IRoSts->SpfVccBr0[0] = 0;
		g_IRoSts->SpfVccBr0[1] = 1;
		g_IRoSts->SpfVccExt0[0] = 0;
		g_IRoSts->SpfVccExt0[1] = 2;
		g_IRoSts->SpfTxBiasBr0[0] = 0;
		g_IRoSts->SpfTxBiasBr0[1] = 3;
		g_IRoSts->SpfTxBiasExt0[0] = 0;
		g_IRoSts->SpfTxBiasExt0[1] = 4;

		g_IRoSts->FwdCalPwr_Lte26_10M_S[0] = 22;
		g_IRoSts->FwdCalPwr_Lte26_10M_S[1] = 2;
		g_IRoSts->FwdOutDtuAttn_Lte26_10M_S = 0;
		g_IRoSts->FwdCalPwr_Lte26_10M_M[0] = 23;
		g_IRoSts->FwdCalPwr_Lte26_10M_M[1] = 3;
		g_IRoSts->FwdOutDtuAttn_Lte26_10M_M = 0;


		g_IRoSts->FwdPwr_Lte26_20M_10M_S[0] = 24;
		g_IRoSts->FwdPwr_Lte26_20M_10M_S[1] = 4;
		g_IRoSts->FwdOutAttn_Lte26_20M_10M_S = 0;
		g_IRoSts->FwdPwr_Lte26_20M_10M_M[0] = 25;
		g_IRoSts->FwdPwr_Lte26_20M_10M_M[1] = 5;
		g_IRoSts->FwdOutAttn_Lte26_20M_10M_M = 0;

		g_IRoSts->FwdOutDtuAttn_Lte18_S = 0;
		g_IRoSts->FwdOutDtuAttn_Lte18_M = 0;

		g_IRoSts->FwdOutVariAttn_WLte21_S = 0;
		g_IRoSts->FwdOutVariAttn_WLte21_M = 0;
		g_IRoSts->FwdOutVariAttn_2G_Lte08_S = 0;
		g_IRoSts->FwdOutVariAttn_Lte08_M = 0;
		g_IRoSts->FwdOutVariAttn_Lte18_S = 0;
		g_IRoSts->FwdOutVariAttn_Lte18_M = 0;
		g_IRoSts->FwdOutVariAttn_Lte26_20M_10M_S = 0;
		g_IRoSts->FwdOutVariAttn_Lte26_20M_10M_M = 0;

		g_IRoSts->FwdOutDtuAttn_Lte08_M = 0;
	
		g_IRoSts->ModuleTemp[PAU_WLTE21_S_INX] = 10;
		g_IRoSts->ModuleTemp[PAU_2G_LTE08_S_INX] = 11;
		g_IRoSts->ModuleTemp[PAU_LTE18_S_INX] = 12;
		g_IRoSts->ModuleTemp[PAU_LTE26_S_INX] = 13;
		g_IRoSts->ModuleTemp[PAU_WLTE21_M_INX] = 14;
		g_IRoSts->ModuleTemp[PAU_LTE08_M_INX] = 15;
		g_IRoSts->ModuleTemp[PAU_LTE18_M_INX] = 16;
		g_IRoSts->ModuleTemp[PAU_LTE26_M_INX] = 17;

		g_IRoSts->PsuTemp = -40;
	
		g_IRoSts->BIPError0Cnt[0] = 0;
		g_IRoSts->BIPError0Cnt[1] = 2;
		g_IRoSts->ExtBIPError0Cnt[0] = 0;
		g_IRoSts->ExtBIPError0Cnt[1] = 3;
		g_IRoSts->ExtBIPError1Cnt[0] = 0;
		g_IRoSts->ExtBIPError1Cnt[1] = 5;
		g_IRoSts->ExtBIPError2Cnt[0] = 0;
		g_IRoSts->ExtBIPError2Cnt[1] = 7;
	

		g_IRoSts->Rvs0InPwr.WLte21_S[0] = -71;
		g_IRoSts->Rvs0InPwr.WLte21_S[1] = -1;
		g_IRoSts->Rvs0InPwr._2G_Lte08_S[0] = -72;
		g_IRoSts->Rvs0InPwr._2G_Lte08_S[1] = -2;
		g_IRoSts->Rvs0InPwr.Lte18_S[0] = -73;
		g_IRoSts->Rvs0InPwr.Lte18_S[1] = -3;
		g_IRoSts->Rvs0InPwr.Lte26_20M_S[0] = -74;
		g_IRoSts->Rvs0InPwr.Lte26_20M_S[1] = -4;
		g_IRoSts->Rvs0InPwr.WLte21_M[0] = -75;
		g_IRoSts->Rvs0InPwr.WLte21_M[1] = -5;
		g_IRoSts->Rvs0InPwr.Lte08_M[0] = -76;
		g_IRoSts->Rvs0InPwr.Lte08_M[1] = -6;
		g_IRoSts->Rvs0InPwr.Lte18_M[0] = -77;
		g_IRoSts->Rvs0InPwr.Lte18_M[1] = -7;
		g_IRoSts->Rvs0InPwr.Lte26_20M_M[0] = -78;
		g_IRoSts->Rvs0InPwr.Lte26_20M_M[1] = -8;

		g_IRoSts->AmpStsRvs0AlcAttn.WLte21_S = 0;
		g_IRoSts->AmpStsRvs0AlcAttn._2G_Lte08_S = 0;
		g_IRoSts->AmpStsRvs0AlcAttn.Lte18_S = 0;
		g_IRoSts->AmpStsRvs0AlcAttn.Lte26_20M_S = 0;
		g_IRoSts->AmpStsRvs0AlcAttn.WLte21_M = 0;
		g_IRoSts->AmpStsRvs0AlcAttn.Lte08_M = 0;
		g_IRoSts->AmpStsRvs0AlcAttn.Lte18_M = 0;
		g_IRoSts->AmpStsRvs0AlcAttn.Lte26_20M_M = 0;

		g_IRoSts->Rvs1InPwr.Lte26_10M_S[0] = -84;
		g_IRoSts->Rvs1InPwr.Lte26_10M_S[1] = -4;
		g_IRoSts->Rvs1InPwr.Lte26_10M_M[0] = -88;
		g_IRoSts->Rvs1InPwr.Lte26_10M_M[1] = -8;

		g_IRoSts->AmpStsRvs1AlcAttn.Lte26_10M_S = 0;
		g_IRoSts->AmpStsRvs1AlcAttn.Lte26_10M_M = 0;

		g_IRoSts->AmpStsRetrunLoss.WLte21_S[0] = 11;
		g_IRoSts->AmpStsRetrunLoss.WLte21_S[1] = 1;
		g_IRoSts->AmpStsRetrunLoss._2G_Lte08_S[0] = 12;
		g_IRoSts->AmpStsRetrunLoss._2G_Lte08_S[1] = 2;
		g_IRoSts->AmpStsRetrunLoss.Lte18_S[0] = 13;
		g_IRoSts->AmpStsRetrunLoss.Lte18_S[1] = 3;
		g_IRoSts->AmpStsRetrunLoss.Lte26_20M_10M_S[0] = 14;
		g_IRoSts->AmpStsRetrunLoss.Lte26_20M_10M_S[1] = 4;
		g_IRoSts->AmpStsRetrunLoss.WLte21_M[0] = 15;
		g_IRoSts->AmpStsRetrunLoss.WLte21_M[1] = 5;
		g_IRoSts->AmpStsRetrunLoss.Lte08_M[0] = 16;
		g_IRoSts->AmpStsRetrunLoss.Lte08_M[1] = 6;
		g_IRoSts->AmpStsRetrunLoss.Lte18_M[0] = 17;
		g_IRoSts->AmpStsRetrunLoss.Lte18_M[1] = 7;
		g_IRoSts->AmpStsRetrunLoss.Lte26_20M_10M_M[0] = 18;
		g_IRoSts->AmpStsRetrunLoss.Lte26_20M_10M_M[1] = 8;

		g_IRoSts->DelayMeasureRo.Ext0_iRo[0] = 0;
		g_IRoSts->DelayMeasureRo.Ext0_iRo[1] = 1;
		g_IRoSts->DelayMeasureRo.Reserved[0] = 0;
		g_IRoSts->DelayMeasureRo.Reserved[1] = 2;


		g_IRoSts->Rvs0DigInPwr.Wcdma[0] = -91;
		g_IRoSts->Rvs0DigInPwr.Wcdma[1] = -1;
		g_IRoSts->Rvs0DigInPwr.Lte21[0] = -92;
		g_IRoSts->Rvs0DigInPwr.Lte21[1] = -2;
		g_IRoSts->Rvs0DigInPwr.Cdma[0] = -93;
		g_IRoSts->Rvs0DigInPwr.Cdma[1] = -3;
		g_IRoSts->Rvs0DigInPwr.Lte08[0] = -94;
		g_IRoSts->Rvs0DigInPwr.Lte08[1] = -4;
		g_IRoSts->Rvs0DigInPwr.Lte18[0] = -95;
		g_IRoSts->Rvs0DigInPwr.Lte18[1] = -5;
		g_IRoSts->Rvs0DigInPwr.Lte26_20M[0] = -96;
		g_IRoSts->Rvs0DigInPwr.Lte26_20M[1] = -6;
		g_IRoSts->Rvs0DigInPwr.Lte26_10M[0] = -97;
		g_IRoSts->Rvs0DigInPwr.Lte26_10M[1] = -7;
		g_IRoSts->Rvs0DigInPwr.Reserved[0] = -98;
		g_IRoSts->Rvs0DigInPwr.Reserved[1] = -8;

		g_IRoSts->Rvs1DigInPwr.Wcdma[0] = -81;
		g_IRoSts->Rvs1DigInPwr.Wcdma[1] = -1;
		g_IRoSts->Rvs1DigInPwr.Lte21[0] = -82;
		g_IRoSts->Rvs1DigInPwr.Lte21[1] = -2;
		g_IRoSts->Rvs1DigInPwr.Cdma[0] = -83;
		g_IRoSts->Rvs1DigInPwr.Cdma[1] = -3;
		g_IRoSts->Rvs1DigInPwr.Lte08[0] = -84;
		g_IRoSts->Rvs1DigInPwr.Lte08[1] = -4;
		g_IRoSts->Rvs1DigInPwr.Lte18[0] = -85;
		g_IRoSts->Rvs1DigInPwr.Lte18[1] = -5;
		g_IRoSts->Rvs1DigInPwr.Lte26_20M[0] = -86;
		g_IRoSts->Rvs1DigInPwr.Lte26_20M[1] = -6;
		g_IRoSts->Rvs1DigInPwr.Lte26_10M[0] = -87;
		g_IRoSts->Rvs1DigInPwr.Lte26_10M[1] = -7;
		g_IRoSts->Rvs1DigInPwr.Reserved[0] = -88;
		g_IRoSts->Rvs1DigInPwr.Reserved[1] = -8;


		g_IRoSts->AcInVolt[0] = 0;		//2201
		g_IRoSts->AcInVolt[1] = 0x99;

		g_IRoSts->DcOutVolt._50_2V[0] = 0;
		g_IRoSts->DcOutVolt._50_2V[1] = 0xF6;
		g_IRoSts->DcOutVolt._5_8V[0] = 0x00;
		g_IRoSts->DcOutVolt._5_8V[1] = 0;
		g_IRoSts->DcOutVolt._24V[0] = 0x00;
		g_IRoSts->DcOutVolt._24V[1] = 0;

		g_IRoSts->BatteryVolt[0] = 0;		//60.1
		g_IRoSts->BatteryVolt[1] = 0x9;
		
		g_IRoSts->LoadCurrent._50_2V[0] = 0;		//1001
		g_IRoSts->LoadCurrent._50_2V[1] = 0xe9;
		g_IRoSts->LoadCurrent._5_8V[0] = 0;		//1002
		g_IRoSts->LoadCurrent._5_8V[1] = 0xeA;
		g_IRoSts->LoadCurrent._24V[0] = 0;		//1003
		g_IRoSts->LoadCurrent._24V[1] = 0xeb;

		g_IRoSts->RcuCpuDutyCycle = 1;		//60
		g_IRoSts->DtuCpuDutyCycle[DTU_SISO] = 2;		//61
		g_IRoSts->DtuCpuDutyCycle[DTU_MIMO] = 3;		//62


		g_IRoSts->AmpFeedBackTempAtt.WLte21_S = 0;
		g_IRoSts->AmpFeedBackTempAtt._2G_Lte08_S = 0;
		g_IRoSts->AmpFeedBackTempAtt.Lte18_S = 0;
		g_IRoSts->AmpFeedBackTempAtt.Lte26_20M_10M_S = 0;
		g_IRoSts->AmpFeedBackTempAtt.WLte21_M = 0;
		g_IRoSts->AmpFeedBackTempAtt.Lte08_M = 0;
		g_IRoSts->AmpFeedBackTempAtt.Lte18_M = 0;
		g_IRoSts->AmpFeedBackTempAtt.Lte26_20M_10M_M = 0;

		g_IRoSts->AmpFeedBackPwr.WLte21_S[0] = 21;
		g_IRoSts->AmpFeedBackPwr.WLte21_S[1] = 1;
		g_IRoSts->AmpFeedBackPwr._2G_Lte08_S[0] = 22;
		g_IRoSts->AmpFeedBackPwr._2G_Lte08_S[1] = 2;
		g_IRoSts->AmpFeedBackPwr.Lte18_S[0] = 23;
		g_IRoSts->AmpFeedBackPwr.Lte18_S[1] = 3;
		g_IRoSts->AmpFeedBackPwr.Lte26_20M_10M_S[0] = 24;
		g_IRoSts->AmpFeedBackPwr.Lte26_20M_10M_S[1] = 4;
		g_IRoSts->AmpFeedBackPwr.WLte21_M[0] = 25;
		g_IRoSts->AmpFeedBackPwr.WLte21_M[1] = 5;
		g_IRoSts->AmpFeedBackPwr.Lte08_M[0] = 26;
		g_IRoSts->AmpFeedBackPwr.Lte08_M[1] = 6;
		g_IRoSts->AmpFeedBackPwr.Lte18_M[0] = 27;
		g_IRoSts->AmpFeedBackPwr.Lte18_M[1] = 7;
		g_IRoSts->AmpFeedBackPwr.Lte26_20M_10M_M[0] = 28;
		g_IRoSts->AmpFeedBackPwr.Lte26_20M_10M_M[1] = 8;

		g_IRoSts->SfpTxPwr_5G[DTU_SISO].Main[0] = 0;
		g_IRoSts->SfpTxPwr_5G[DTU_SISO].Main[1] = 1;
		g_IRoSts->SfpTxPwr_5G[DTU_SISO].Ext0[0] = 0;
		g_IRoSts->SfpTxPwr_5G[DTU_SISO].Ext0[1] = 2;
		g_IRoSts->SfpTxPwr_5G[DTU_MIMO].Main[0] = 0;
		g_IRoSts->SfpTxPwr_5G[DTU_MIMO].Main[1] = 3;
		g_IRoSts->SfpTxPwr_5G[DTU_MIMO].Ext0[0] = 0;
		g_IRoSts->SfpTxPwr_5G[DTU_MIMO].Ext0[1] = 4;

		g_IRoSts->TempOdu[DTU_SISO] = 0x8D;		//61
		g_IRoSts->TempOdu[DTU_MIMO] = 0x8e;		//62

		g_IRoSts->Fwd0DigInPwr.Wcdma = -100;
		g_IRoSts->Fwd0DigInPwr.Cdma = -101;
		g_IRoSts->Fwd0DigInPwr.Lte08 = -102;
		g_IRoSts->Fwd0DigInPwr.Lte18 = -103;
		g_IRoSts->Fwd0DigInPwr.Lte21 = -104;
		g_IRoSts->Fwd0DigInPwr.Lte26_20M = -105;
		g_IRoSts->Fwd0DigInPwr.Lte26_10M = -106;
		g_IRoSts->Fwd0DigInPwr.WiBro = -107;
		g_IRoSts->Fwd0DigInPwr.WcdmaSec2 = -108;
		g_IRoSts->Fwd0DigInPwr.Rs = -109;

		g_IRoSts->Fwd1DigInPwr.Wcdma = -90;
		g_IRoSts->Fwd1DigInPwr.Cdma = -91;
		g_IRoSts->Fwd1DigInPwr.Lte08 = -92;
		g_IRoSts->Fwd1DigInPwr.Lte18 = -93;
		g_IRoSts->Fwd1DigInPwr.Lte21 = -94;
		g_IRoSts->Fwd1DigInPwr.Lte26_20M = -95;
		g_IRoSts->Fwd1DigInPwr.Lte26_10M = -96;
		g_IRoSts->Fwd1DigInPwr.WiBro = -97;
		g_IRoSts->Fwd1DigInPwr.WcdmaSec2 = -98;
		g_IRoSts->Fwd1DigInPwr.Rs = -99;

		g_IRoSts->AmpStsRx0DetVolt.WLte21_S[0] = 0;
		g_IRoSts->AmpStsRx0DetVolt.WLte21_S[1] = 1;
		g_IRoSts->AmpStsRx0DetVolt._2G_Lte08_S[0] = 0;
		g_IRoSts->AmpStsRx0DetVolt._2G_Lte08_S[1] = 2;
		g_IRoSts->AmpStsRx0DetVolt.Lte18_S[0] = 0;
		g_IRoSts->AmpStsRx0DetVolt.Lte18_S[1] = 3;
		g_IRoSts->AmpStsRx0DetVolt.Lte26_20M_S[0] = 0;
		g_IRoSts->AmpStsRx0DetVolt.Lte26_20M_S[1] = 4;
		g_IRoSts->AmpStsRx0DetVolt.WLte21_M[0] = 0;
		g_IRoSts->AmpStsRx0DetVolt.WLte21_M[1] = 5;
		g_IRoSts->AmpStsRx0DetVolt.Lte08_M[0] = 0;
		g_IRoSts->AmpStsRx0DetVolt.Lte08_M[1] = 6;
		g_IRoSts->AmpStsRx0DetVolt.Lte18_M[0] = 0;
		g_IRoSts->AmpStsRx0DetVolt.Lte18_M[1] = 7;
		g_IRoSts->AmpStsRx0DetVolt.Lte26_20M_M[0] = 0;
		g_IRoSts->AmpStsRx0DetVolt.Lte26_20M_M[1] = 8;

		g_IRoSts->AmpStsRx1DetVolt.Lte26_10M_S[0] = 0;
		g_IRoSts->AmpStsRx1DetVolt.Lte26_10M_S[1] = 4;
		g_IRoSts->AmpStsRx1DetVolt.Lte26_10M_M[0] = 0;
		g_IRoSts->AmpStsRx1DetVolt.Lte26_10M_M[1] = 8;

		g_IRoSts->Rvs0OutPwr.WLte21_S[0] = -91;
		g_IRoSts->Rvs0OutPwr.WLte21_S[1] = -1;
		g_IRoSts->Rvs0OutPwr._2G_Lte08_S[0] = -92;
		g_IRoSts->Rvs0OutPwr._2G_Lte08_S[1] = -2;
		g_IRoSts->Rvs0OutPwr.Lte18_S[0] = -93;
		g_IRoSts->Rvs0OutPwr.Lte18_S[1] = -3;
		g_IRoSts->Rvs0OutPwr.Lte26_20M_S[0] = -94;
		g_IRoSts->Rvs0OutPwr.Lte26_20M_S[1] = -4;
		g_IRoSts->Rvs0OutPwr.WLte21_M[0] = -95;
		g_IRoSts->Rvs0OutPwr.WLte21_M[1] = -5;
		g_IRoSts->Rvs0OutPwr.Lte08_M[0] = -96;
		g_IRoSts->Rvs0OutPwr.Lte08_M[1] = -6;
		g_IRoSts->Rvs0OutPwr.Lte18_M[0] = -97;
		g_IRoSts->Rvs0OutPwr.Lte18_M[1] = -7;
		g_IRoSts->Rvs0OutPwr.Lte26_20M_M[0] = -98;
		g_IRoSts->Rvs0OutPwr.Lte26_20M_M[1] = -8;

		g_IRoSts->Rvs1OutPwr.Lte26_10M_S[0] = -99;
		g_IRoSts->Rvs1OutPwr.Lte26_10M_S[1] = -9;
		g_IRoSts->Rvs1OutPwr.Lte26_10M_M[0] = -91;
		g_IRoSts->Rvs1OutPwr.Lte26_10M_M[1] = -1;


		g_IRoSts->FwdDigPwr_DPD.WLte21_S[0] = -91;
		g_IRoSts->FwdDigPwr_DPD.WLte21_S[1] = -1;
		g_IRoSts->FwdDigPwr_DPD._2G_Lte08_S[0] = -92;
		g_IRoSts->FwdDigPwr_DPD._2G_Lte08_S[1] = -2;
		g_IRoSts->FwdDigPwr_DPD.Lte18_S[0] = -93;
		g_IRoSts->FwdDigPwr_DPD.Lte18_S[1] = -3;
		g_IRoSts->FwdDigPwr_DPD.Lte26_20M_10M_S[0] = -94;
		g_IRoSts->FwdDigPwr_DPD.Lte26_20M_10M_S[1] = -4;
		g_IRoSts->FwdDigPwr_DPD.WLte21_M[0] = -95;
		g_IRoSts->FwdDigPwr_DPD.WLte21_M[1] = -5;
		g_IRoSts->FwdDigPwr_DPD.Lte08_M[0] = -96;
		g_IRoSts->FwdDigPwr_DPD.Lte08_M[1] = -6;
		g_IRoSts->FwdDigPwr_DPD.Lte18_M[0] = -97;
		g_IRoSts->FwdDigPwr_DPD.Lte18_M[1] = -7;
		g_IRoSts->FwdDigPwr_DPD.Lte26_20M_10M_M[0] = -98;
		g_IRoSts->FwdDigPwr_DPD.Lte26_20M_10M_M[1] = -8;	


		g_IRoSts->FeedBackPwr_DPD.WLte21_S[0] = 0;	//-401
		g_IRoSts->FeedBackPwr_DPD.WLte21_S[1] = 0x6f;
		g_IRoSts->FeedBackPwr_DPD._2G_Lte08_S[0] = 0;
		g_IRoSts->FeedBackPwr_DPD._2G_Lte08_S[1] = 0x70;
		g_IRoSts->FeedBackPwr_DPD.Lte18_S[0] = 0;
		g_IRoSts->FeedBackPwr_DPD.Lte18_S[1] = 0x71;
		g_IRoSts->FeedBackPwr_DPD.Lte26_20M_10M_S[0] = 0;
		g_IRoSts->FeedBackPwr_DPD.Lte26_20M_10M_S[1] = 0x72;
		g_IRoSts->FeedBackPwr_DPD.WLte21_M[0] = 0;
		g_IRoSts->FeedBackPwr_DPD.WLte21_M[1] = 0x73;
		g_IRoSts->FeedBackPwr_DPD.Lte08_M[0] = 0;
		g_IRoSts->FeedBackPwr_DPD.Lte08_M[1] = 0x74;
		g_IRoSts->FeedBackPwr_DPD.Lte18_M[0] = 0;
		g_IRoSts->FeedBackPwr_DPD.Lte18_M[1] = 0x75;
		g_IRoSts->FeedBackPwr_DPD.Lte26_20M_10M_M[0] = 0;
		g_IRoSts->FeedBackPwr_DPD.Lte26_20M_10M_M[1] = 0x76;	

		g_IRoSts->DigFeedBackPwr.WLte21_S[0] = 0;	//-501
		g_IRoSts->DigFeedBackPwr.WLte21_S[1] = 0x0b;
		g_IRoSts->DigFeedBackPwr._2G_Lte08_S[0] = 0;
		g_IRoSts->DigFeedBackPwr._2G_Lte08_S[1] = 0x0c;
		g_IRoSts->DigFeedBackPwr.Lte18_S[0] = 0;
		g_IRoSts->DigFeedBackPwr.Lte18_S[1] = 0x0d;
		g_IRoSts->DigFeedBackPwr.Lte26_20M_10M_S[0] = 0;
		g_IRoSts->DigFeedBackPwr.Lte26_20M_10M_S[1] = 0;
		g_IRoSts->DigFeedBackPwr.WLte21_M[0] = 0;
		g_IRoSts->DigFeedBackPwr.WLte21_M[1] = 0x0f;
		g_IRoSts->DigFeedBackPwr.Lte08_M[0] = 0;
		g_IRoSts->DigFeedBackPwr.Lte08_M[1] = 0x10;
		g_IRoSts->DigFeedBackPwr.Lte18_M[0] = 0;
		g_IRoSts->DigFeedBackPwr.Lte18_M[1] = 0x11;
		g_IRoSts->DigFeedBackPwr.Lte26_20M_10M_M[0] = 0;
		g_IRoSts->DigFeedBackPwr.Lte26_20M_10M_M[1] = 0x12;	

		g_IRoSts->AmpDcVolt.WLte21_S[0] = 0;	//3301
		g_IRoSts->AmpDcVolt.WLte21_S[1] = 0x5e;
		g_IRoSts->AmpDcVolt._2G_Lte08_S[0] = 0;
		g_IRoSts->AmpDcVolt._2G_Lte08_S[1] = 0x5F;
		g_IRoSts->AmpDcVolt.Lte18_S[0] = 0;
		g_IRoSts->AmpDcVolt.Lte18_S[1] = 0x60;
		g_IRoSts->AmpDcVolt.Lte26_20M_10M_S[0] = 0;
		g_IRoSts->AmpDcVolt.Lte26_20M_10M_S[1] = 0x61;
		g_IRoSts->AmpDcVolt.WLte21_M[0] = 0;
		g_IRoSts->AmpDcVolt.WLte21_M[1] = 0x62;
		g_IRoSts->AmpDcVolt.Lte08_M[0] = 0;
		g_IRoSts->AmpDcVolt.Lte08_M[1] = 0x63;
		g_IRoSts->AmpDcVolt.Lte18_M[0] = 0;
		g_IRoSts->AmpDcVolt.Lte18_M[1] = 0x64;
		g_IRoSts->AmpDcVolt.Lte26_20M_10M_M[0] = 0;
		g_IRoSts->AmpDcVolt.Lte26_20M_10M_M[1] = 0x65;	

		g_IRoSts->Rvs0Attn.WLte21_S = 0;
		g_IRoSts->Rvs0Attn._2G_Lte08_S = 0;
		g_IRoSts->Rvs0Attn.Lte18_S = 0;
		g_IRoSts->Rvs0Attn.Lte26_20M_S = 0;
		g_IRoSts->Rvs0Attn.WLte21_M = 0;
		g_IRoSts->Rvs0Attn.Lte08_M = 0;
		g_IRoSts->Rvs0Attn.Lte18_M = 0;
		g_IRoSts->Rvs0Attn.Lte26_20M_M = 0;

		g_IRoSts->Rvs1Attn.Lte26_10M_S = 0;
		g_IRoSts->Rvs1Attn.Lte26_10M_M = 0;

		g_IRoSts->Rvs0DtuTempAttn.WLte21_S = 0;	
		g_IRoSts->Rvs0DtuTempAttn._2G_Lte08_S = 0;
		g_IRoSts->Rvs0DtuTempAttn.Lte18_S = 0;
		g_IRoSts->Rvs0DtuTempAttn.Lte26_20M_S = 0;
		g_IRoSts->Rvs0DtuTempAttn.WLte21_M = 0;
		g_IRoSts->Rvs0DtuTempAttn.Lte08_M = 0;
		g_IRoSts->Rvs0DtuTempAttn.Lte18_M = 0;
		g_IRoSts->Rvs0DtuTempAttn.Lte26_20M_M = 0;

		g_IRoSts->FwdDtuTempAttn.WLte21_S = 0;	
		g_IRoSts->FwdDtuTempAttn._2G_Lte08_S = 0;
		g_IRoSts->FwdDtuTempAttn.Lte18_S = 0;
		g_IRoSts->FwdDtuTempAttn.Lte26_20M_10M_S = 0;
		g_IRoSts->FwdDtuTempAttn.WLte21_M = 0;
		g_IRoSts->FwdDtuTempAttn.Lte08_M = 0;
		g_IRoSts->FwdDtuTempAttn.Lte18_M = 0;
		g_IRoSts->FwdDtuTempAttn.Lte26_20M_10M_M = 0;		

		g_IRoSts->Counter_DPD.WLte21_S[0] = 0x00;	//80001
		g_IRoSts->Counter_DPD.WLte21_S[1] = 0;
		g_IRoSts->Counter_DPD.WLte21_S[2] = 0x38;	
		g_IRoSts->Counter_DPD.WLte21_S[3] = 0x81;
		g_IRoSts->Counter_DPD._2G_Lte08_S[0] = 0x00;	//80002
		g_IRoSts->Counter_DPD._2G_Lte08_S[1] = 0;
		g_IRoSts->Counter_DPD._2G_Lte08_S[2] = 0x38;	
		g_IRoSts->Counter_DPD._2G_Lte08_S[3] = 0x82;
		g_IRoSts->Counter_DPD.Lte18_S[0] = 0x00;	//80003
		g_IRoSts->Counter_DPD.Lte18_S[1] = 0;
		g_IRoSts->Counter_DPD.Lte18_S[2] = 0x38;	
		g_IRoSts->Counter_DPD.Lte18_S[3] = 0x83;
		g_IRoSts->Counter_DPD.Lte26_20M_10M_S[0] = 0x00;	//80004
		g_IRoSts->Counter_DPD.Lte26_20M_10M_S[1] = 0;
		g_IRoSts->Counter_DPD.Lte26_20M_10M_S[2] = 0x38;	
		g_IRoSts->Counter_DPD.Lte26_20M_10M_S[3] = 0x84;
		g_IRoSts->Counter_DPD.WLte21_M[0] = 0x00;			//80005
		g_IRoSts->Counter_DPD.WLte21_M[1] = 0;
		g_IRoSts->Counter_DPD.WLte21_M[2] = 0x38;	
		g_IRoSts->Counter_DPD.WLte21_M[3] = 0x85;
		g_IRoSts->Counter_DPD.Lte08_M[0] = 0x00;			//80006
		g_IRoSts->Counter_DPD.Lte08_M[1] = 0;
		g_IRoSts->Counter_DPD.Lte08_M[2] = 0x38;	
		g_IRoSts->Counter_DPD.Lte08_M[3] = 0x86;
		g_IRoSts->Counter_DPD.Lte18_M[0] = 0x00;			//80007
		g_IRoSts->Counter_DPD.Lte18_M[1] = 0;
		g_IRoSts->Counter_DPD.Lte18_M[2] = 0x38;	
		g_IRoSts->Counter_DPD.Lte18_M[3] = 0x87;
		g_IRoSts->Counter_DPD.Lte26_20M_10M_M[0] = 0x00;			//80008
		g_IRoSts->Counter_DPD.Lte26_20M_10M_M[1] = 0;
		g_IRoSts->Counter_DPD.Lte26_20M_10M_M[2] = 0x38;	
		g_IRoSts->Counter_DPD.Lte26_20M_10M_M[3] = 0x88;

		g_IRoSts->Counter_DPDReset[DTU_SISO][0] = 0;	//1001
		g_IRoSts->Counter_DPDReset[DTU_SISO][1] = 0xe9;
		g_IRoSts->Counter_DPDReset[DTU_SISO][2] = 0;	//1002
		g_IRoSts->Counter_DPDReset[DTU_SISO][3] = 0xea;
		g_IRoSts->Counter_DPDReset[DTU_MIMO][0] = 0;	//2001
		g_IRoSts->Counter_DPDReset[DTU_MIMO][1] = 0xd1;
		g_IRoSts->Counter_DPDReset[DTU_MIMO][2] = 0;	//2002
		g_IRoSts->Counter_DPDReset[DTU_MIMO][3] = 0xd2;
	
		g_IRoSts->DigRvs0Attn.WLte21_S = 0;	
		g_IRoSts->DigRvs0Attn._2G_Lte08_S = 0;
		g_IRoSts->DigRvs0Attn.Lte18_S = 0;
		g_IRoSts->DigRvs0Attn.Lte26_20M_S = 0;
		g_IRoSts->DigRvs0Attn.WLte21_M = 0;
		g_IRoSts->DigRvs0Attn.Lte08_M = 0;
		g_IRoSts->DigRvs0Attn.Lte18_M = 0;
		g_IRoSts->DigRvs0Attn.Lte26_20M_M = 0;				

		g_IRoSts->HardClippingCnt.WLte21_S[0] = 0;	//3301
		g_IRoSts->HardClippingCnt.WLte21_S[1] = 0x5e;
		g_IRoSts->HardClippingCnt._2G_Lte08_S[0] = 0;
		g_IRoSts->HardClippingCnt._2G_Lte08_S[1] = 0x5F;
		g_IRoSts->HardClippingCnt.Lte18_S[0] = 0;
		g_IRoSts->HardClippingCnt.Lte18_S[1] = 0x60;
		g_IRoSts->HardClippingCnt.Lte26_20M_10M_S[0] = 0;
		g_IRoSts->HardClippingCnt.Lte26_20M_10M_S[1] = 0x61;
		g_IRoSts->HardClippingCnt.WLte21_M[0] = 0;
		g_IRoSts->HardClippingCnt.WLte21_M[1] = 0x62;
		g_IRoSts->HardClippingCnt.Lte08_M[0] = 0;
		g_IRoSts->HardClippingCnt.Lte08_M[1] = 0x63;
		g_IRoSts->HardClippingCnt.Lte18_M[0] = 0;
		g_IRoSts->HardClippingCnt.Lte18_M[1] = 0x64;
		g_IRoSts->HardClippingCnt.Lte26_20M_10M_M[0] = 0;
		g_IRoSts->HardClippingCnt.Lte26_20M_10M_M[1] = 0x65;	

		g_IRoSts->LofCnt[0] = 0;	
		g_IRoSts->LofCnt[1] = 0x2;

		g_IRoSts->LofCnt_M[0] = 0;	
		g_IRoSts->LofCnt_M[1] = 0x4;

	}
#endif
#endif
	CumulativeAvgFunc(VALUE_TYPE_INT8S_1BYTE,    &g_IRoSts->CurrentTemp                              		, &g_CurrStatsSts->CurrentTemp.Data.AvgVal, 
												 &g_CurrStatsSts->CurrentTemp.Data.MaxVal					, &g_CurrStatsSts->CurrentTemp.Data.MinVal,
											     &g_SysSts->StatCalAvgVal[StatCalAvgCnt++]         			, (StatsDebugCheck(STATS_DEBUG_CurrentTemp) == STATS_DEBUG_CurrentTemp) ? STATS_DEBUG_CurrentTemp : FALSE, "CurrentTemp");


	if((BitRead(g_IRoSts->SfpInsertMain, 7) == 0) && (BitRead(g_IRoSts->SfpInsertMain, 6) == 0))		//실장	
	{
		CumulativeAvgFunc(VALUE_TYPE_INT8S_1BYTE,    &g_IRoSts->PD0Pwr                           	    	, &g_CurrStatsSts->PD0Pwr.Data.AvgVal, 
													 &g_CurrStatsSts->PD0Pwr.Data.MaxVal					, &g_CurrStatsSts->PD0Pwr.Data.MinVal,
												     &g_SysSts->StatCalAvgVal[StatCalAvgCnt++]         		, (StatsDebugCheck(STATS_DEBUG_PD0Pwr) == STATS_DEBUG_PD0Pwr) ? STATS_DEBUG_PD0Pwr : FALSE, "PD0Pwr");
	}

	if((BitRead(g_IRoSts->SfpInsertExt0, 7) == 0) && (BitRead(g_IRoSts->SfpInsertExt0, 6) == 0))		//실장	
	{
		CumulativeAvgFunc(VALUE_TYPE_INT8S_1BYTE,    &g_IRoSts->ExtPD0Pwr                           	    , &g_CurrStatsSts->ExtPD0Pwr.Data.AvgVal, 
													 &g_CurrStatsSts->ExtPD0Pwr.Data.MaxVal					, &g_CurrStatsSts->ExtPD0Pwr.Data.MinVal,
												     &g_SysSts->StatCalAvgVal[StatCalAvgCnt++]         		, (StatsDebugCheck(STATS_DEBUG_ExtPD0Pwr) == STATS_DEBUG_ExtPD0Pwr) ? STATS_DEBUG_ExtPD0Pwr : FALSE, "ExtPD0Pwr");
	}

	
	if ((g_IRoSts->Lte21SisoUse == _USE) || (g_IRoSts->WcdmaUse == _USE) )
	{

		CumulativeAvgFunc(VALUE_TYPE_INT8S_2BYTE,    &g_IRoSts->FwdCalPwr_3G_S                          	, &g_CurrStatsSts->FwdCalPwr_3G_S.Data.AvgVal, 
													 &g_CurrStatsSts->FwdCalPwr_3G_S.Data.MaxVal			, &g_CurrStatsSts->FwdCalPwr_3G_S.Data.MinVal,
												     &g_SysSts->StatCalAvgVal[StatCalAvgCnt++]         		, (StatsDebugCheck(STATS_DEBUG_FwdCalPwr_3G_S) == STATS_DEBUG_FwdCalPwr_3G_S) ? STATS_DEBUG_FwdCalPwr_3G_S : FALSE, "FwdCalPwr_3G_S");

		CumulativeAvgFunc(VALUE_TYPE_INT8S_1BYTE,    &g_IRoSts->FwdOutDtuAttn_3G_S                          , &g_CurrStatsSts->FwdOutDtuAttn_3G_S.Data.AvgVal, 
													 &g_CurrStatsSts->FwdOutDtuAttn_3G_S.Data.MaxVal		, &g_CurrStatsSts->FwdOutDtuAttn_3G_S.Data.MinVal,
												     &g_SysSts->StatCalAvgVal[StatCalAvgCnt++]         		, (StatsDebugCheck(STATS_DEBUG_FwdOutDtuAttn_3G_S) == STATS_DEBUG_FwdOutDtuAttn_3G_S) ? STATS_DEBUG_FwdOutDtuAttn_3G_S : FALSE, "FwdOutDtuAttn_3G_S");
	}

	if (g_IRoSts->CdmaUse == _USE) 
	{

		CumulativeAvgFunc(VALUE_TYPE_INT8S_2BYTE,    &g_IRoSts->FwdCalPwr_2G                          		, &g_CurrStatsSts->FwdCalPwr_2G.Data.AvgVal, 
													 &g_CurrStatsSts->FwdCalPwr_2G.Data.MaxVal				, &g_CurrStatsSts->FwdCalPwr_2G.Data.MinVal,
												     &g_SysSts->StatCalAvgVal[StatCalAvgCnt++]         		, (StatsDebugCheck(STATS_DEBUG_FwdCalPwr_2G) == STATS_DEBUG_FwdCalPwr_2G) ? STATS_DEBUG_FwdCalPwr_2G : FALSE, "FwdCalPwr_2G");

		CumulativeAvgFunc(VALUE_TYPE_INT8S_1BYTE,    &g_IRoSts->FwdOutDtuAttn_2G                         	, &g_CurrStatsSts->FwdOutDtuAttn_2G.Data.AvgVal, 
													 &g_CurrStatsSts->FwdOutDtuAttn_2G.Data.MaxVal			, &g_CurrStatsSts->FwdOutDtuAttn_2G.Data.MinVal,
												     &g_SysSts->StatCalAvgVal[StatCalAvgCnt++]         		, (StatsDebugCheck(STATS_DEBUG_FwdOutDtuAttn_2G) == STATS_DEBUG_FwdOutDtuAttn_2G) ? STATS_DEBUG_FwdOutDtuAttn_2G : FALSE, "FwdOutDtuAttn_2G");
	}

	if (g_IRoSts->Lte08SisoUse == _USE) 
	{

		CumulativeAvgFunc(VALUE_TYPE_INT8S_2BYTE,    &g_IRoSts->FwdCalPwr_Lte08_S                          	, &g_CurrStatsSts->FwdCalPwr_Lte08_S.Data.AvgVal, 
													 &g_CurrStatsSts->FwdCalPwr_Lte08_S.Data.MaxVal			, &g_CurrStatsSts->FwdCalPwr_Lte08_S.Data.MinVal,
												     &g_SysSts->StatCalAvgVal[StatCalAvgCnt++]         		, (StatsDebugCheck(STATS_DEBUG_FwdCalPwr_Lte08_S) == STATS_DEBUG_FwdCalPwr_Lte08_S) ? STATS_DEBUG_FwdCalPwr_Lte08_S : FALSE, "FwdCalPwr_Lte08_S");

		CumulativeAvgFunc(VALUE_TYPE_INT8S_1BYTE,    &g_IRoSts->FwdOutDtuAttn_Lte08_S                       , &g_CurrStatsSts->FwdOutDtuAttn_Lte08_S.Data.AvgVal, 
													 &g_CurrStatsSts->FwdOutDtuAttn_Lte08_S.Data.MaxVal		, &g_CurrStatsSts->FwdOutDtuAttn_Lte08_S.Data.MinVal,
												     &g_SysSts->StatCalAvgVal[StatCalAvgCnt++]         		, (StatsDebugCheck(STATS_DEBUG_FwdOutDtuAttn_Lte08_S) == STATS_DEBUG_FwdOutDtuAttn_Lte08_S) ? STATS_DEBUG_FwdOutDtuAttn_Lte08_S : FALSE, "FwdOutDtuAttn_Lte08_S");
	}

	if (g_IRoSts->Lte18SisoUse == _USE) 
	{
		CumulativeAvgFunc(VALUE_TYPE_INT8S_2BYTE,    &g_IRoSts->FwdPwr_Lte18_S                          	, &g_CurrStatsSts->FwdPwr_Lte18_S.Data.AvgVal, 
													 &g_CurrStatsSts->FwdPwr_Lte18_S.Data.MaxVal			, &g_CurrStatsSts->FwdPwr_Lte18_S.Data.MinVal,
												     &g_SysSts->StatCalAvgVal[StatCalAvgCnt++]         		, (StatsDebugCheck(STATS_DEBUG_FwdPwr_Lte18_S) == STATS_DEBUG_FwdPwr_Lte18_S) ? STATS_DEBUG_FwdPwr_Lte18_S : FALSE, "FwdPwr_Lte18_S");

		CumulativeAvgFunc(VALUE_TYPE_INT8S_1BYTE,    &g_IRoSts->FwdOutAttn_Lte18_S                       	, &g_CurrStatsSts->FwdOutAttn_Lte18_S.Data.AvgVal, 
													 &g_CurrStatsSts->FwdOutAttn_Lte18_S.Data.MaxVal		, &g_CurrStatsSts->FwdOutAttn_Lte18_S.Data.MinVal,
												     &g_SysSts->StatCalAvgVal[StatCalAvgCnt++]         		, (StatsDebugCheck(STATS_DEBUG_FwdOutAttn_Lte18_S) == STATS_DEBUG_FwdOutAttn_Lte18_S) ? STATS_DEBUG_FwdOutAttn_Lte18_S : FALSE, "FwdOutAttn_Lte18_S");
	}


	if ( (g_IRoSts->CdmaUse == _USE) || (g_IRoSts->Lte08SisoUse == _USE))
	{
		CumulativeAvgFunc(VALUE_TYPE_INT8S_1BYTE,    &g_IRoSts->FwdOutAttn_2G_Lte08_S                       , &g_CurrStatsSts->FwdOutAttn_2G_Lte08_S.Data.AvgVal, 
													 &g_CurrStatsSts->FwdOutAttn_2G_Lte08_S.Data.MaxVal		, &g_CurrStatsSts->FwdOutAttn_2G_Lte08_S.Data.MinVal,
												     &g_SysSts->StatCalAvgVal[StatCalAvgCnt++]         		, (StatsDebugCheck(STATS_DEBUG_FwdOutAttn_2G_Lte08_S) == STATS_DEBUG_FwdOutAttn_2G_Lte08_S) ? STATS_DEBUG_FwdOutAttn_2G_Lte08_S : FALSE, "FwdOutAttn_2G_Lte08_S");

		CumulativeAvgFunc(VALUE_TYPE_INT8S_2BYTE,    &g_IRoSts->FwdPwr_2G_Lte08_S                          	, &g_CurrStatsSts->FwdPwr_2G_Lte08_S.Data.AvgVal, 
													 &g_CurrStatsSts->FwdPwr_2G_Lte08_S.Data.MaxVal			, &g_CurrStatsSts->FwdPwr_2G_Lte08_S.Data.MinVal,
												     &g_SysSts->StatCalAvgVal[StatCalAvgCnt++]         		, (StatsDebugCheck(STATS_DEBUG_FwdPwr_2G_Lte08_S) == STATS_DEBUG_FwdPwr_2G_Lte08_S) ? STATS_DEBUG_FwdPwr_2G_Lte08_S : FALSE, "FwdPwr_2G_Lte08_S");
	}
	
	if (g_IRoSts->Lte18SisoUse == _USE)
	{
		CumulativeAvgFunc(VALUE_TYPE_INT16U,    	 &g_IRoSts->FwdAmpVSWRFail_Lte18_S                      , &g_CurrStatsSts->FwdAmpVSWRFail_Lte18_S.Data.AvgVal, 
													 &g_CurrStatsSts->FwdAmpVSWRFail_Lte18_S.Data.MaxVal	, &g_CurrStatsSts->FwdAmpVSWRFail_Lte18_S.Data.MinVal,
												     &g_SysSts->StatCalAvgVal[StatCalAvgCnt++]         		, (StatsDebugCheck(STATS_DEBUG_FwdAmpVSWRFail_Lte18_S) == STATS_DEBUG_FwdAmpVSWRFail_Lte18_S) ? STATS_DEBUG_FwdAmpVSWRFail_Lte18_S : FALSE, "FwdAmpVSWRFail_Lte18_S");
	}

	if ( (g_IRoSts->CdmaUse == _USE) || (g_IRoSts->Lte08SisoUse == _USE) )
	{
		CumulativeAvgFunc(VALUE_TYPE_INT16U,    	 &g_IRoSts->FwdAmpVSWRFail_2G_Lte08_S                   , &g_CurrStatsSts->FwdAmpVSWRFail_2G_Lte08_S.Data.AvgVal, 
													 &g_CurrStatsSts->FwdAmpVSWRFail_2G_Lte08_S.Data.MaxVal	, &g_CurrStatsSts->FwdAmpVSWRFail_2G_Lte08_S.Data.MinVal,
												     &g_SysSts->StatCalAvgVal[StatCalAvgCnt++]         		, (StatsDebugCheck(STATS_DEBUG_FwdAmpVSWRFail_2G_Lte08_S) == STATS_DEBUG_FwdAmpVSWRFail_2G_Lte08_S) ? STATS_DEBUG_FwdAmpVSWRFail_2G_Lte08_S : FALSE, "FwdAmpVSWRFail_2G_Lte08_S");
	}

	if ( (g_IRoSts->Lte08SisoUse == _USE) || (g_IRoSts->Lte08MimoUse == _USE) )
	{
		RealDelay = ((g_IRoSts->DelayMeasuredDistace_Lte08[0] << 8) + g_IRoSts->DelayMeasuredDistace_Lte08[1]);	
		SendDelay[0] = HIBYTE(RealDelay);
		SendDelay[1] = LOBYTE(RealDelay);
		CumulativeAvgFunc(VALUE_TYPE_INT16U,    	 &SendDelay                                                     , &g_CurrStatsSts->DelayMeasuredValue_Lte08.Data.AvgVal, 
													 &g_CurrStatsSts->DelayMeasuredValue_Lte08.Data.MaxVal			, &g_CurrStatsSts->DelayMeasuredValue_Lte08.Data.MinVal,
												     &g_SysSts->StatCalAvgVal[StatCalAvgCnt++]         				, (StatsDebugCheck(STATS_DEBUG_DelayMeasuredValue_Lte08) == STATS_DEBUG_DelayMeasuredValue_Lte08) ? STATS_DEBUG_DelayMeasuredValue_Lte08 : FALSE, "DelayMeasuredValue_Lte08");
	}

	if((BitRead(g_IRoSts->SfpInsertMain, 7) == 0) && (BitRead(g_IRoSts->SfpInsertMain, 6) == 0))		
	{
		CumulativeAvgFunc(VALUE_TYPE_INT16U,    	 &g_IRoSts->SpfTempBr0[0]								, &g_CurrStatsSts->SpfTempBr0.Data.AvgVal, 
													 &g_CurrStatsSts->SpfTempBr0.Data.MaxVal				, &g_CurrStatsSts->SpfTempBr0.Data.MinVal,
												     &g_SysSts->StatCalAvgVal[StatCalAvgCnt++]         		, (StatsDebugCheck(STATS_DEBUG_SpfTempBr0) == STATS_DEBUG_SpfTempBr0) ? STATS_DEBUG_SpfTempBr0 : FALSE, "SpfTempBr0");
	}
	if((BitRead(g_IRoSts->SfpInsertExt0, 7) == 0) && (BitRead(g_IRoSts->SfpInsertExt0, 6) == 0))		
	{
		CumulativeAvgFunc(VALUE_TYPE_INT16U,    	 &g_IRoSts->SpfTempExt0[0]								, &g_CurrStatsSts->SpfTempExt0.Data.AvgVal, 
													 &g_CurrStatsSts->SpfTempExt0.Data.MaxVal				, &g_CurrStatsSts->SpfTempExt0.Data.MinVal,
												     &g_SysSts->StatCalAvgVal[StatCalAvgCnt++]         		, (StatsDebugCheck(STATS_DEBUG_SpfTempExt0) == STATS_DEBUG_SpfTempExt0) ? STATS_DEBUG_SpfTempExt0 : FALSE, "SpfTempExt0");
	}

	if (g_IRoSts->Lte08MimoUse == _USE)
	{
		CumulativeAvgFunc(VALUE_TYPE_INT8S_2BYTE,    &g_IRoSts->FwdPwr_Lte08_M                          	, &g_CurrStatsSts->FwdPwr_Lte08_M.Data.AvgVal, 
													 &g_CurrStatsSts->FwdPwr_Lte08_M.Data.MaxVal			, &g_CurrStatsSts->FwdPwr_Lte08_M.Data.MinVal,
												     &g_SysSts->StatCalAvgVal[StatCalAvgCnt++]         		, (StatsDebugCheck(STATS_DEBUG_FwdPwr_Lte08_M) == STATS_DEBUG_FwdPwr_Lte08_M) ? STATS_DEBUG_FwdPwr_Lte08_M : FALSE, "FwdPwr_Lte08_M");

		CumulativeAvgFunc(VALUE_TYPE_INT8S_1BYTE,    &g_IRoSts->FwdOutAttn_Lte08_M                       	, &g_CurrStatsSts->FwdOutAttn_Lte08_M.Data.AvgVal, 
													 &g_CurrStatsSts->FwdOutAttn_Lte08_M.Data.MaxVal		, &g_CurrStatsSts->FwdOutAttn_Lte08_M.Data.MinVal,
												     &g_SysSts->StatCalAvgVal[StatCalAvgCnt++]         		, (StatsDebugCheck(STATS_DEBUG_FwdOutAttn_Lte08_M) == STATS_DEBUG_FwdOutAttn_Lte08_M) ? STATS_DEBUG_FwdOutAttn_Lte08_M : FALSE, "FwdOutAttn_Lte08_M");
	}

	if (g_IRoSts->Lte18MimoUse == _USE)
	{
		CumulativeAvgFunc(VALUE_TYPE_INT8S_2BYTE,    &g_IRoSts->FwdPwr_Lte18_M                          	, &g_CurrStatsSts->FwdPwr_Lte18_M.Data.AvgVal, 
													 &g_CurrStatsSts->FwdPwr_Lte18_M.Data.MaxVal			, &g_CurrStatsSts->FwdPwr_Lte18_M.Data.MinVal,
												     &g_SysSts->StatCalAvgVal[StatCalAvgCnt++]         		, (StatsDebugCheck(STATS_DEBUG_FwdPwr_Lte18_M) == STATS_DEBUG_FwdPwr_Lte18_M) ? STATS_DEBUG_FwdPwr_Lte18_M : FALSE, "FwdPwr_Lte18_M");

		CumulativeAvgFunc(VALUE_TYPE_INT8S_1BYTE,    &g_IRoSts->FwdOutAttn_Lte18_M                       	, &g_CurrStatsSts->FwdOutAttn_Lte18_M.Data.AvgVal, 
													 &g_CurrStatsSts->FwdOutAttn_Lte18_M.Data.MaxVal		, &g_CurrStatsSts->FwdOutAttn_Lte18_M.Data.MinVal,
												     &g_SysSts->StatCalAvgVal[StatCalAvgCnt++]         		, (StatsDebugCheck(STATS_DEBUG_FwdOutAttn_Lte18_M) == STATS_DEBUG_FwdOutAttn_Lte18_M) ? STATS_DEBUG_FwdOutAttn_Lte18_M : FALSE, "FwdOutAttn_Lte18_M");
	}

	if (g_IRoSts->Lte08MimoUse == _USE)
	{
		CumulativeAvgFunc(VALUE_TYPE_INT16U,    	 &g_IRoSts->FwdAmpVSWRFail_Lte08_M                      , &g_CurrStatsSts->FwdAmpVSWRFail_Lte08_M.Data.AvgVal, 
													 &g_CurrStatsSts->FwdAmpVSWRFail_Lte08_M.Data.MaxVal	, &g_CurrStatsSts->FwdAmpVSWRFail_Lte08_M.Data.MinVal,
												     &g_SysSts->StatCalAvgVal[StatCalAvgCnt++]         		, (StatsDebugCheck(STATS_DEBUG_FwdAmpVSWRFail_Lte08_M) == STATS_DEBUG_FwdAmpVSWRFail_Lte08_M) ? STATS_DEBUG_FwdAmpVSWRFail_Lte08_M : FALSE, "FwdAmpVSWRFail_Lte08_M");
	}
	
	if (g_IRoSts->Lte18MimoUse == _USE)
	{
		CumulativeAvgFunc(VALUE_TYPE_INT16U,    	 &g_IRoSts->FwdAmpVSWRFail_Lte18_M                      , &g_CurrStatsSts->FwdAmpVSWRFail_Lte18_M.Data.AvgVal, 
													 &g_CurrStatsSts->FwdAmpVSWRFail_Lte18_M.Data.MaxVal	, &g_CurrStatsSts->FwdAmpVSWRFail_Lte18_M.Data.MinVal,
												     &g_SysSts->StatCalAvgVal[StatCalAvgCnt++]         		, (StatsDebugCheck(STATS_DEBUG_FwdAmpVSWRFail_Lte18_M) == STATS_DEBUG_FwdAmpVSWRFail_Lte18_M) ? STATS_DEBUG_FwdAmpVSWRFail_Lte18_M : FALSE, "FwdAmpVSWRFail_Lte18_M");
	}

	if ((g_IRoSts->Lte21SisoUse == _USE) || (g_IRoSts->WcdmaUse == _USE) )
	{
		CumulativeAvgFunc(VALUE_TYPE_INT16U,    	 &g_IRoSts->FwdAmpVSWRFail_WLte21_S                     , &g_CurrStatsSts->FwdAmpVSWRFail_WLte21_S.Data.AvgVal, 
													 &g_CurrStatsSts->FwdAmpVSWRFail_WLte21_S.Data.MaxVal	, &g_CurrStatsSts->FwdAmpVSWRFail_WLte21_S.Data.MinVal,
												     &g_SysSts->StatCalAvgVal[StatCalAvgCnt++]         		, (StatsDebugCheck(STATS_DEBUG_FwdAmpVSWRFail_WLte21_S) == STATS_DEBUG_FwdAmpVSWRFail_WLte21_S) ? STATS_DEBUG_FwdAmpVSWRFail_WLte21_S : FALSE, "FwdAmpVSWRFail_WLte21_S");
	}
	
	if (g_IRoSts->Lte21MimoUse == _USE)
	{
		CumulativeAvgFunc(VALUE_TYPE_INT16U,    	 &g_IRoSts->FwdAmpVSWRFail_WLte21_M                     , &g_CurrStatsSts->FwdAmpVSWRFail_WLte21_M.Data.AvgVal, 
													 &g_CurrStatsSts->FwdAmpVSWRFail_WLte21_M.Data.MaxVal	, &g_CurrStatsSts->FwdAmpVSWRFail_WLte21_M.Data.MinVal,
												     &g_SysSts->StatCalAvgVal[StatCalAvgCnt++]         		, (StatsDebugCheck(STATS_DEBUG_FwdAmpVSWRFail_WLte21_M) == STATS_DEBUG_FwdAmpVSWRFail_WLte21_M) ? STATS_DEBUG_FwdAmpVSWRFail_WLte21_M : FALSE, "FwdAmpVSWRFail_WLte21_M");
	}
	
	if (g_IRoSts->Lte26SisoUse == _USE)
	{
		CumulativeAvgFunc(VALUE_TYPE_INT16U,    	 &g_IRoSts->FwdAmpVSWRFail_Lte26_S                      , &g_CurrStatsSts->FwdAmpVSWRFail_Lte26_S.Data.AvgVal, 
													 &g_CurrStatsSts->FwdAmpVSWRFail_Lte26_S.Data.MaxVal	, &g_CurrStatsSts->FwdAmpVSWRFail_Lte26_S.Data.MinVal,
												     &g_SysSts->StatCalAvgVal[StatCalAvgCnt++]         		, (StatsDebugCheck(STATS_DEBUG_FwdAmpVSWRFail_Lte26_S) == STATS_DEBUG_FwdAmpVSWRFail_Lte26_S) ? STATS_DEBUG_FwdAmpVSWRFail_Lte26_S : FALSE, "FwdAmpVSWRFail_Lte26_S");
	}

	if (g_IRoSts->Lte26MimoUse == _USE)
	{
		CumulativeAvgFunc(VALUE_TYPE_INT16U,    	 &g_IRoSts->FwdAmpVSWRFail_Lte26_M                      , &g_CurrStatsSts->FwdAmpVSWRFail_Lte26_M.Data.AvgVal, 
													 &g_CurrStatsSts->FwdAmpVSWRFail_Lte26_M.Data.MaxVal	, &g_CurrStatsSts->FwdAmpVSWRFail_Lte26_M.Data.MinVal,
												     &g_SysSts->StatCalAvgVal[StatCalAvgCnt++]         		, (StatsDebugCheck(STATS_DEBUG_FwdAmpVSWRFail_Lte26_M) == STATS_DEBUG_FwdAmpVSWRFail_Lte26_M) ? STATS_DEBUG_FwdAmpVSWRFail_Lte26_M : FALSE, "FwdAmpVSWRFail_Lte26_M");
	}


	if ( (g_IRoSts->Lte18SisoUse == _USE) || (g_IRoSts->Lte18MimoUse == _USE) )
	{
		RealDelay = ((g_IRoSts->DelayMeasuredDistace_Lte18[0] << 8) + g_IRoSts->DelayMeasuredDistace_Lte18[1]);	
		SendDelay[0] = HIBYTE(RealDelay);
		SendDelay[1] = LOBYTE(RealDelay);
		CumulativeAvgFunc(VALUE_TYPE_INT16U,    	 &SendDelay                                                     , &g_CurrStatsSts->DelayMeasuredValue_Lte18.Data.AvgVal, 
													 &g_CurrStatsSts->DelayMeasuredValue_Lte18.Data.MaxVal			, &g_CurrStatsSts->DelayMeasuredValue_Lte18.Data.MinVal,
												     &g_SysSts->StatCalAvgVal[StatCalAvgCnt++]         				, (StatsDebugCheck(STATS_DEBUG_DelayMeasuredValue_Lte18) == STATS_DEBUG_DelayMeasuredValue_Lte18) ? STATS_DEBUG_DelayMeasuredValue_Lte18 : FALSE, "DelayMeasuredValue_Lte18");
	}

	if ( (g_IRoSts->Lte21SisoUse == _USE) || (g_IRoSts->Lte21MimoUse == _USE) )
	{
		RealDelay = ((g_IRoSts->DelayMeasuredDistace_Lte21[0] << 8) + g_IRoSts->DelayMeasuredDistace_Lte21[1]);	
		SendDelay[0] = HIBYTE(RealDelay);
		SendDelay[1] = LOBYTE(RealDelay);
		CumulativeAvgFunc(VALUE_TYPE_INT16U,    	 &SendDelay                                                     , &g_CurrStatsSts->DelayMeasuredValue_Lte21.Data.AvgVal, 
													 &g_CurrStatsSts->DelayMeasuredValue_Lte21.Data.MaxVal			, &g_CurrStatsSts->DelayMeasuredValue_Lte21.Data.MinVal,
												     &g_SysSts->StatCalAvgVal[StatCalAvgCnt++]         				, (StatsDebugCheck(STATS_DEBUG_DelayMeasuredValue_Lte21) == STATS_DEBUG_DelayMeasuredValue_Lte21) ? STATS_DEBUG_DelayMeasuredValue_Lte21 : FALSE, "DelayMeasuredValue_Lte2.1");
	}

	if ( (g_IRoSts->Lte26SisoUse == _USE) || (g_IRoSts->Lte26MimoUse == _USE) )//2020-04-16 20pncr	if ( (g_IRoSts->Lte21SisoUse == _USE) || (g_IRoSts->Lte21MimoUse == _USE) )
	{
		RealDelay = ((g_IRoSts->DelayMeasuredDistace_Lte26[0] << 8) + g_IRoSts->DelayMeasuredDistace_Lte26[1]);	
		SendDelay[0] = HIBYTE(RealDelay);
		SendDelay[1] = LOBYTE(RealDelay);
		CumulativeAvgFunc(VALUE_TYPE_INT16U,    	 &SendDelay                                                     , &g_CurrStatsSts->DelayMeasuredValue_Lte26.Data.AvgVal, 
													 &g_CurrStatsSts->DelayMeasuredValue_Lte26.Data.MaxVal			, &g_CurrStatsSts->DelayMeasuredValue_Lte26.Data.MinVal,
												     &g_SysSts->StatCalAvgVal[StatCalAvgCnt++]         				, (StatsDebugCheck(STATS_DEBUG_DelayMeasuredValue_Lte26) == STATS_DEBUG_DelayMeasuredValue_Lte26) ? STATS_DEBUG_DelayMeasuredValue_Lte26 : FALSE, "DelayMeasuredValue_26");
	}

	if (g_IRoSts->Lte21SisoUse == _USE)
	{
		CumulativeAvgFunc(VALUE_TYPE_INT8S_2BYTE,    &g_IRoSts->FwdPwr_WLte21_S                           	    	, &g_CurrStatsSts->FwdPwr_WLte21_S.Data.AvgVal, 
													 &g_CurrStatsSts->FwdPwr_WLte21_S.Data.MaxVal					, &g_CurrStatsSts->FwdPwr_WLte21_S.Data.MinVal,
												     &g_SysSts->StatCalAvgVal[StatCalAvgCnt++]         				, (StatsDebugCheck(STATS_DEBUG_FwdPwr_WLte21_S) == STATS_DEBUG_FwdPwr_WLte21_S) ? STATS_DEBUG_FwdPwr_WLte21_S : FALSE, "FwdPwr_WLte21_S");

		CumulativeAvgFunc(VALUE_TYPE_INT8S_1BYTE,    &g_IRoSts->FwdOutAttn_WLte21_S                           		, &g_CurrStatsSts->FwdOutAttn_WLte21_S.Data.AvgVal, 
													 &g_CurrStatsSts->FwdOutAttn_WLte21_S.Data.MaxVal				, &g_CurrStatsSts->FwdOutAttn_WLte21_S.Data.MinVal,
												     &g_SysSts->StatCalAvgVal[StatCalAvgCnt++]         				, (StatsDebugCheck(STATS_DEBUG_FwdOutAttn_WLte21_S) == STATS_DEBUG_FwdOutAttn_WLte21_S) ? STATS_DEBUG_FwdOutAttn_WLte21_S : FALSE, "FwdOutAttn_WLte21_S");
	}

	if (g_IRoSts->Lte21MimoUse == _USE)
	{
		CumulativeAvgFunc(VALUE_TYPE_INT8S_2BYTE,    &g_IRoSts->FwdPwr_WLte21_M                           	   	 	, &g_CurrStatsSts->FwdPwr_WLte21_M.Data.AvgVal, 
													 &g_CurrStatsSts->FwdPwr_WLte21_M.Data.MaxVal					, &g_CurrStatsSts->FwdPwr_WLte21_M.Data.MinVal,
												     &g_SysSts->StatCalAvgVal[StatCalAvgCnt++]         				, (StatsDebugCheck(STATS_DEBUG_FwdPwr_WLte21_M) == STATS_DEBUG_FwdPwr_WLte21_M) ? STATS_DEBUG_FwdPwr_WLte21_M : FALSE, "FwdPwr_WLte21_M");

		CumulativeAvgFunc(VALUE_TYPE_INT8S_1BYTE,    &g_IRoSts->FwdOutAttn_WLte21_M                           		, &g_CurrStatsSts->FwdOutAttn_WLte21_M.Data.AvgVal, 
													 &g_CurrStatsSts->FwdOutAttn_WLte21_M.Data.MaxVal				, &g_CurrStatsSts->FwdOutAttn_WLte21_M.Data.MinVal,
												     &g_SysSts->StatCalAvgVal[StatCalAvgCnt++]         				, (StatsDebugCheck(STATS_DEBUG_FwdOutAttn_WLte21_M) == STATS_DEBUG_FwdOutAttn_WLte21_M) ? STATS_DEBUG_FwdOutAttn_WLte21_M : FALSE, "FwdOutAttn_WLte21_M");
	}

	if (g_IRoSts->Lte26SisoUse == _USE)
	{	
		CumulativeAvgFunc(VALUE_TYPE_INT8S_2BYTE,    &g_IRoSts->FwdCalPwr_Lte26_20M_S                           	, &g_CurrStatsSts->FwdCalPwr_Lte26_20M_S.Data.AvgVal, 
													 &g_CurrStatsSts->FwdCalPwr_Lte26_20M_S.Data.MaxVal				, &g_CurrStatsSts->FwdCalPwr_Lte26_20M_S.Data.MinVal,
												     &g_SysSts->StatCalAvgVal[StatCalAvgCnt++]         				, (StatsDebugCheck(STATS_DEBUG_FwdCalPwr_Lte26_20M_S) == STATS_DEBUG_FwdCalPwr_Lte26_20M_S) ? STATS_DEBUG_FwdCalPwr_Lte26_20M_S : FALSE, "FwdCalPwr_Lte26_20M_S");

		CumulativeAvgFunc(VALUE_TYPE_INT8S_1BYTE,    &g_IRoSts->FwdOutDtuAttn_Lte26_20M_S                           , &g_CurrStatsSts->FwdOutDtuAttn_Lte26_20M_S.Data.AvgVal, 
													 &g_CurrStatsSts->FwdOutDtuAttn_Lte26_20M_S.Data.MaxVal			, &g_CurrStatsSts->FwdOutDtuAttn_Lte26_20M_S.Data.MinVal,
												     &g_SysSts->StatCalAvgVal[StatCalAvgCnt++]         				, (StatsDebugCheck(STATS_DEBUG_FwdOutDtuAttn_Lte26_20M_S) == STATS_DEBUG_FwdOutDtuAttn_Lte26_20M_S) ? STATS_DEBUG_FwdOutDtuAttn_Lte26_20M_S : FALSE, "FwdOutDtuAttn_Lte26_20M_S");
	}

	if (g_IRoSts->Lte26MimoUse == _USE)
	{
		CumulativeAvgFunc(VALUE_TYPE_INT8S_2BYTE,    &g_IRoSts->FwdCalPwr_Lte26_20M_M                           	, &g_CurrStatsSts->FwdCalPwr_Lte26_20M_M.Data.AvgVal, 
													 &g_CurrStatsSts->FwdCalPwr_Lte26_20M_M.Data.MaxVal				, &g_CurrStatsSts->FwdCalPwr_Lte26_20M_M.Data.MinVal,
												     &g_SysSts->StatCalAvgVal[StatCalAvgCnt++]         				, (StatsDebugCheck(STATS_DEBUG_FwdCalPwr_Lte26_20M_M) == STATS_DEBUG_FwdCalPwr_Lte26_20M_M) ? STATS_DEBUG_FwdCalPwr_Lte26_20M_M : FALSE, "FwdCalPwr_Lte26_20M_M");

		CumulativeAvgFunc(VALUE_TYPE_INT8S_1BYTE,    &g_IRoSts->FwdOutDtuAttn_Lte26_20M_M                           , &g_CurrStatsSts->FwdOutDtuAttn_Lte26_20M_M.Data.AvgVal, 
													 &g_CurrStatsSts->FwdOutDtuAttn_Lte26_20M_M.Data.MaxVal			, &g_CurrStatsSts->FwdOutDtuAttn_Lte26_20M_M.Data.MinVal,
												     &g_SysSts->StatCalAvgVal[StatCalAvgCnt++]         				, (StatsDebugCheck(STATS_DEBUG_FwdOutDtuAttn_Lte26_20M_M) == STATS_DEBUG_FwdOutDtuAttn_Lte26_20M_M) ? STATS_DEBUG_FwdOutDtuAttn_Lte26_20M_M : FALSE, "FwdOutDtuAttn_Lte26_20M_M");
	}


	if (g_IRoSts->Lte21SisoUse == _USE)
	{
		CumulativeAvgFunc(VALUE_TYPE_INT8S_2BYTE,    &g_IRoSts->FwdCalPwr_Lte21_S                           		, &g_CurrStatsSts->FwdCalPwr_Lte21_S.Data.AvgVal, 
													 &g_CurrStatsSts->FwdCalPwr_Lte21_S.Data.MaxVal					, &g_CurrStatsSts->FwdCalPwr_Lte21_S.Data.MinVal,
												     &g_SysSts->StatCalAvgVal[StatCalAvgCnt++]         				, (StatsDebugCheck(STATS_DEBUG_FwdCalPwr_Lte21_S) == STATS_DEBUG_FwdCalPwr_Lte21_S) ? STATS_DEBUG_FwdCalPwr_Lte21_S : FALSE, "FwdCalPwr_Lte21_S");
	}

	if (g_IRoSts->Lte21MimoUse == _USE)
	{
		CumulativeAvgFunc(VALUE_TYPE_INT8S_2BYTE,    &g_IRoSts->FwdCalPwr_Lte21_M                           		, &g_CurrStatsSts->FwdCalPwr_Lte21_M.Data.AvgVal, 
													 &g_CurrStatsSts->FwdCalPwr_Lte21_M.Data.MaxVal					, &g_CurrStatsSts->FwdCalPwr_Lte21_M.Data.MinVal,
												     &g_SysSts->StatCalAvgVal[StatCalAvgCnt++]         				, (StatsDebugCheck(STATS_DEBUG_FwdCalPwr_Lte21_M) == STATS_DEBUG_FwdCalPwr_Lte21_M) ? STATS_DEBUG_FwdCalPwr_Lte21_M : FALSE, "FwdCalPwr_Lte21_M");
	}

	if (g_IRoSts->Lte21MimoUse == _USE)
	{
		//2019-05-26 AMP,Mimo Standby mode	VALUE_TYPE_INT8S_1BYTE -> VALUE_TYPE_INT8S_2BYTE
		CumulativeAvgFunc(VALUE_TYPE_INT8S_2BYTE,    &g_IRoSts->FwdCalPwr_3G_M                           			, &g_CurrStatsSts->FwdCalPwr_3G_M.Data.AvgVal, 
													 &g_CurrStatsSts->FwdCalPwr_3G_M.Data.MaxVal					, &g_CurrStatsSts->FwdCalPwr_3G_M.Data.MinVal,
												     &g_SysSts->StatCalAvgVal[StatCalAvgCnt++]         				, (StatsDebugCheck(STATS_DEBUG_FwdCalPwr_3G_M) == STATS_DEBUG_FwdCalPwr_3G_M) ? STATS_DEBUG_FwdCalPwr_3G_M : FALSE, "FwdCalPwr_3G_M");
	}

	if (g_IRoSts->Lte21SisoUse == _USE)
	{
		CumulativeAvgFunc(VALUE_TYPE_INT8S_1BYTE,    &g_IRoSts->FwdOutDtuAttn_Lte21_S                         	  	, &g_CurrStatsSts->FwdOutDtuAttn_Lte21_S.Data.AvgVal, 
													 &g_CurrStatsSts->FwdOutDtuAttn_Lte21_S.Data.MaxVal				, &g_CurrStatsSts->FwdOutDtuAttn_Lte21_S.Data.MinVal,
												     &g_SysSts->StatCalAvgVal[StatCalAvgCnt++]         				, (StatsDebugCheck(STATS_DEBUG_FwdOutDtuAttn_Lte21_S) == STATS_DEBUG_FwdOutDtuAttn_Lte21_S) ? STATS_DEBUG_FwdOutDtuAttn_Lte21_S : FALSE, "FwdOutDtuAttn_Lte21_S");
	}

	if (g_IRoSts->Lte21MimoUse == _USE)
	{
		CumulativeAvgFunc(VALUE_TYPE_INT8S_1BYTE,    &g_IRoSts->FwdOutDtuAttn_Lte21_M                         	    , &g_CurrStatsSts->FwdOutDtuAttn_Lte21_M.Data.AvgVal, 
													 &g_CurrStatsSts->FwdOutDtuAttn_Lte21_M.Data.MaxVal				, &g_CurrStatsSts->FwdOutDtuAttn_Lte21_M.Data.MinVal,
												     &g_SysSts->StatCalAvgVal[StatCalAvgCnt++]         				, (StatsDebugCheck(STATS_DEBUG_FwdOutDtuAttn_Lte21_M) == STATS_DEBUG_FwdOutDtuAttn_Lte21_M) ? STATS_DEBUG_FwdOutDtuAttn_Lte21_M : FALSE, "FwdOutDtuAttn_Lte21_M");

		CumulativeAvgFunc(VALUE_TYPE_INT8S_1BYTE,    &g_IRoSts->FwdOutDtuAttn_3G_M                          		, &g_CurrStatsSts->FwdOutDtuAttn_3G_M.Data.AvgVal, 
													 &g_CurrStatsSts->FwdOutDtuAttn_3G_M.Data.MaxVal				, &g_CurrStatsSts->FwdOutDtuAttn_3G_M.Data.MinVal,
												     &g_SysSts->StatCalAvgVal[StatCalAvgCnt++]         				, (StatsDebugCheck(STATS_DEBUG_FwdOutDtuAttn_3G_M) == STATS_DEBUG_FwdOutDtuAttn_3G_M) ? STATS_DEBUG_FwdOutDtuAttn_3G_M : FALSE, "FwdOutDtuAttn_3G_M");
	}


	//2017-03-15 Dtu Volt
	//2018-10-08
	CumulativeAvgFunc(VALUE_TYPE_INT16U,    		&g_IRoSts->DtuVolt.Siso											, &g_CurrStatsSts->DtuVolt.Siso.AvgVal, 
												 	&g_CurrStatsSts->DtuVolt.Siso.MaxVal							, &g_CurrStatsSts->DtuVolt.Siso.MinVal,
											     	&g_SysSts->StatCalAvgVal[StatCalAvgCnt++]         				, (StatsDebugCheck(STATS_DEBUG_RvsDigInPwr) == STATS_DEBUG_RvsDigInPwr) ? STATS_DEBUG_RvsDigInPwr : FALSE, "DtuVolt Siso");

	if (GetiRoRcuType() == __MiBOS_IRO_MIMO)
	{
		//2018-10-08
		CumulativeAvgFunc(VALUE_TYPE_INT16U,    	&g_IRoSts->DtuVolt.Mimo											, &g_CurrStatsSts->DtuVolt.Mimo.AvgVal, 
													 	&g_CurrStatsSts->DtuVolt.Mimo.MaxVal							, &g_CurrStatsSts->DtuVolt.Mimo.MinVal,
												     	&g_SysSts->StatCalAvgVal[StatCalAvgCnt++]         				, (StatsDebugCheck(STATS_DEBUG_RvsDigInPwr) == STATS_DEBUG_RvsDigInPwr) ? STATS_DEBUG_RvsDigInPwr : FALSE, "DtuVolt Mimo");
	}
	
	if((BitRead(g_IRoSts->SfpInsertMain, 7) == 0) && (BitRead(g_IRoSts->SfpInsertMain, 6) == 0))		//실장	//2015-10-07
	{
		//Aid_SpfVccBr0
		CumulativeAvgFunc(VALUE_TYPE_INT16U,    	 &g_IRoSts->SpfVccBr0[0]										, &g_CurrStatsSts->SpfVccBr0.Data.AvgVal, 
													 &g_CurrStatsSts->SpfVccBr0.Data.MaxVal							, &g_CurrStatsSts->SpfVccBr0.Data.MinVal,
												     &g_SysSts->StatCalAvgVal[StatCalAvgCnt++]         				, (StatsDebugCheck(STATS_DEBUG_SpfVccBr0) == STATS_DEBUG_SpfVccBr0) ? STATS_DEBUG_SpfVccBr0 : FALSE, "SpfVccBr0");
		//Aid_SpfTxBiasBr0
		CumulativeAvgFunc(VALUE_TYPE_INT16U,    	 &g_IRoSts->SpfTxBiasBr0[0]										, &g_CurrStatsSts->SpfTxBiasBr0.Data.AvgVal, 
													 &g_CurrStatsSts->SpfTxBiasBr0.Data.MaxVal						, &g_CurrStatsSts->SpfTxBiasBr0.Data.MinVal,
												     &g_SysSts->StatCalAvgVal[StatCalAvgCnt++]         				, (StatsDebugCheck(STATS_DEBUG_SpfTxBiasBr0) == STATS_DEBUG_SpfTxBiasBr0) ? STATS_DEBUG_SpfTxBiasBr0 : FALSE, "SpfTxBiasBr0");
	}
	if((BitRead(g_IRoSts->SfpInsertExt0, 7) == 0) && (BitRead(g_IRoSts->SfpInsertExt0, 6) == 0))		//실장	//2015-10-07
	{
		//Aid_SpfVccExt0
		CumulativeAvgFunc(VALUE_TYPE_INT16U,    	 &g_IRoSts->SpfVccExt0[0]										, &g_CurrStatsSts->SpfVccExt0.Data.AvgVal, 
													 &g_CurrStatsSts->SpfVccExt0.Data.MaxVal						, &g_CurrStatsSts->SpfVccExt0.Data.MinVal,
												     &g_SysSts->StatCalAvgVal[StatCalAvgCnt++]         				, (StatsDebugCheck(STATS_DEBUG_SpfVccExt0) == STATS_DEBUG_SpfVccExt0) ? STATS_DEBUG_SpfVccExt0 : FALSE, "SpfVccExt0");
		//Aid_SpfTxBiasExt0
		CumulativeAvgFunc(VALUE_TYPE_INT16U,    	 &g_IRoSts->SpfTxBiasExt0[0]									, &g_CurrStatsSts->SpfTxBiasExt0.Data.AvgVal, 
													 &g_CurrStatsSts->SpfTxBiasExt0.Data.MaxVal						, &g_CurrStatsSts->SpfTxBiasExt0.Data.MinVal,
												     &g_SysSts->StatCalAvgVal[StatCalAvgCnt++]         				, (StatsDebugCheck(STATS_DEBUG_SpfTxBiasExt0) == STATS_DEBUG_SpfTxBiasExt0) ? STATS_DEBUG_SpfTxBiasExt0 : FALSE, "SpfTxBiasExt0");
	}


#if 1	//2021-09-24
	if (g_IRoSts->Lte08SisoUse == _USE)
	{
		CumulativeAvgFunc(VALUE_TYPE_INT8S_2BYTE,    &g_IRoSts->Rssi_Lte08_S                      	, &g_CurrStatsSts->Rssi_Lte08_S.Data.AvgVal, 
													 &g_CurrStatsSts->Rssi_Lte08_S.Data.MaxVal		, &g_CurrStatsSts->Rssi_Lte08_S.Data.MinVal,
												     &g_SysSts->StatCalAvgVal[StatCalAvgCnt++]    	, (StatsDebugCheck(STATS_DEBUG_CurrentTemp) == STATS_DEBUG_CurrentTemp) ? STATS_DEBUG_CurrentTemp : FALSE, "Rssi_Lte08_S");
	}
	
	if (AmpUseFlagReturnFunc(PAU_LTE18_S_INX) == _USE)
	{
		CumulativeAvgFunc(VALUE_TYPE_INT8S_2BYTE,    &g_IRoSts->Rssi_Lte18_S                      	, &g_CurrStatsSts->Rssi_Lte18_S.Data.AvgVal, 
													 &g_CurrStatsSts->Rssi_Lte18_S.Data.MaxVal		, &g_CurrStatsSts->Rssi_Lte18_S.Data.MinVal,
												     &g_SysSts->StatCalAvgVal[StatCalAvgCnt++]    	, (StatsDebugCheck(STATS_DEBUG_CurrentTemp) == STATS_DEBUG_CurrentTemp) ? STATS_DEBUG_CurrentTemp : FALSE, "Rssi_Lte18_S");
	}

	if (g_IRoSts->WcdmaUse == _USE)						//2021-09-24:11-25
	{
		CumulativeAvgFunc(VALUE_TYPE_INT8S_2BYTE,    &g_IRoSts->Rssi_3G_S                      		, &g_CurrStatsSts->Rssi_3G_S.Data.AvgVal, 
													 &g_CurrStatsSts->Rssi_3G_S.Data.MaxVal			, &g_CurrStatsSts->Rssi_3G_S.Data.MinVal,
												     &g_SysSts->StatCalAvgVal[StatCalAvgCnt++]    	, (StatsDebugCheck(STATS_DEBUG_CurrentTemp) == STATS_DEBUG_CurrentTemp) ? STATS_DEBUG_CurrentTemp : FALSE, "Rssi_3G_S");
	}
	if (AmpUseFlagReturnFunc(PAU_WLTE21_S_INX) == _USE)	//2021-09-24:11-25
	{
		CumulativeAvgFunc(VALUE_TYPE_INT8S_2BYTE,    &g_IRoSts->Rssi_Lte21_S                      	, &g_CurrStatsSts->Rssi_Lte21_S.Data.AvgVal, 
													 &g_CurrStatsSts->Rssi_Lte21_S.Data.MaxVal		, &g_CurrStatsSts->Rssi_Lte21_S.Data.MinVal,
												     &g_SysSts->StatCalAvgVal[StatCalAvgCnt++]    	, (StatsDebugCheck(STATS_DEBUG_CurrentTemp) == STATS_DEBUG_CurrentTemp) ? STATS_DEBUG_CurrentTemp : FALSE, "Rssi_Lte21_S");
	}

	if (AmpUseFlagReturnFunc(PAU_LTE26_S_INX) == _USE)
	{
		CumulativeAvgFunc(VALUE_TYPE_INT8S_2BYTE,    &g_IRoSts->Rssi_Lte26_20M_S                    , &g_CurrStatsSts->Rssi_Lte26_20M_S.Data.AvgVal, 
													 &g_CurrStatsSts->Rssi_Lte26_20M_S.Data.MaxVal	, &g_CurrStatsSts->Rssi_Lte26_20M_S.Data.MinVal,
												     &g_SysSts->StatCalAvgVal[StatCalAvgCnt++]    	, (StatsDebugCheck(STATS_DEBUG_CurrentTemp) == STATS_DEBUG_CurrentTemp) ? STATS_DEBUG_CurrentTemp : FALSE, "Rssi_Lte26_20M_S");
	}

	if (AmpUseFlagReturnFunc(PAU_LTE26_S_INX) == _USE)
	{
		CumulativeAvgFunc(VALUE_TYPE_INT8S_2BYTE,    &g_IRoSts->Rssi_Lte26_10M_S                    , &g_CurrStatsSts->Rssi_Lte26_10M_S.Data.AvgVal, 
													 &g_CurrStatsSts->Rssi_Lte26_10M_S.Data.MaxVal	, &g_CurrStatsSts->Rssi_Lte26_10M_S.Data.MinVal,
												     &g_SysSts->StatCalAvgVal[StatCalAvgCnt++]    	, (StatsDebugCheck(STATS_DEBUG_CurrentTemp) == STATS_DEBUG_CurrentTemp) ? STATS_DEBUG_CurrentTemp : FALSE, "Rssi_Lte26_10M_S");
	}

	if (AmpUseFlagReturnFunc(PAU_LTE08_M_INX) == _USE)
	{
		CumulativeAvgFunc(VALUE_TYPE_INT8S_2BYTE,    &g_IRoSts->Rssi_Lte08_M                      	, &g_CurrStatsSts->Rssi_Lte08_M.Data.AvgVal, 
													 &g_CurrStatsSts->Rssi_Lte08_M.Data.MaxVal		, &g_CurrStatsSts->Rssi_Lte08_M.Data.MinVal,
												     &g_SysSts->StatCalAvgVal[StatCalAvgCnt++]    	, (StatsDebugCheck(STATS_DEBUG_CurrentTemp) == STATS_DEBUG_CurrentTemp) ? STATS_DEBUG_CurrentTemp : FALSE, "Rssi_Lte08_M");
	}

	if (AmpUseFlagReturnFunc(PAU_LTE18_M_INX) == _USE)
	{
		CumulativeAvgFunc(VALUE_TYPE_INT8S_2BYTE,    &g_IRoSts->Rssi_Lte18_M                      	, &g_CurrStatsSts->Rssi_Lte18_M.Data.AvgVal, 
													 &g_CurrStatsSts->Rssi_Lte18_M.Data.MaxVal		, &g_CurrStatsSts->Rssi_Lte18_M.Data.MinVal,
												     &g_SysSts->StatCalAvgVal[StatCalAvgCnt++]    	, (StatsDebugCheck(STATS_DEBUG_CurrentTemp) == STATS_DEBUG_CurrentTemp) ? STATS_DEBUG_CurrentTemp : FALSE, "Rssi_Lte18_M");
	}

	if (g_IRoSts->WcdmaUse == _USE)						//2021-09-24:11-25
	{
		CumulativeAvgFunc(VALUE_TYPE_INT8S_2BYTE,    &g_IRoSts->Rssi_3G_M                      		, &g_CurrStatsSts->Rssi_3G_M.Data.AvgVal, 
													 &g_CurrStatsSts->Rssi_3G_M.Data.MaxVal			, &g_CurrStatsSts->Rssi_3G_M.Data.MinVal,
												     &g_SysSts->StatCalAvgVal[StatCalAvgCnt++]    	, (StatsDebugCheck(STATS_DEBUG_CurrentTemp) == STATS_DEBUG_CurrentTemp) ? STATS_DEBUG_CurrentTemp : FALSE, "Rssi_3G_M");
	}

	if (AmpUseFlagReturnFunc(PAU_WLTE21_M_INX) == _USE)	//2021-09-24:11-25
	{
		CumulativeAvgFunc(VALUE_TYPE_INT8S_2BYTE,    &g_IRoSts->Rssi_Lte21_M                      	, &g_CurrStatsSts->Rssi_Lte21_M.Data.AvgVal, 
													 &g_CurrStatsSts->Rssi_Lte21_M.Data.MaxVal		, &g_CurrStatsSts->Rssi_Lte21_M.Data.MinVal,
												     &g_SysSts->StatCalAvgVal[StatCalAvgCnt++]    	, (StatsDebugCheck(STATS_DEBUG_CurrentTemp) == STATS_DEBUG_CurrentTemp) ? STATS_DEBUG_CurrentTemp : FALSE, "Rssi_Lte21_M");
	}

	if (AmpUseFlagReturnFunc(PAU_LTE26_M_INX) == _USE)
	{
		CumulativeAvgFunc(VALUE_TYPE_INT8S_2BYTE,    &g_IRoSts->Rssi_Lte26_20M_M                    , &g_CurrStatsSts->Rssi_Lte26_20M_M.Data.AvgVal, 
													 &g_CurrStatsSts->Rssi_Lte26_20M_M.Data.MaxVal	, &g_CurrStatsSts->Rssi_Lte26_20M_M.Data.MinVal,
												     &g_SysSts->StatCalAvgVal[StatCalAvgCnt++]    	, (StatsDebugCheck(STATS_DEBUG_CurrentTemp) == STATS_DEBUG_CurrentTemp) ? STATS_DEBUG_CurrentTemp : FALSE, "Rssi_Lte26_20M_M");
	}

	if (AmpUseFlagReturnFunc(PAU_LTE26_M_INX) == _USE)
	{
		CumulativeAvgFunc(VALUE_TYPE_INT8S_2BYTE,    &g_IRoSts->Rssi_Lte26_10M_M                    , &g_CurrStatsSts->Rssi_Lte26_10M_M.Data.AvgVal, 
													 &g_CurrStatsSts->Rssi_Lte26_10M_M.Data.MaxVal	, &g_CurrStatsSts->Rssi_Lte26_10M_M.Data.MinVal,
												     &g_SysSts->StatCalAvgVal[StatCalAvgCnt++]    	, (StatsDebugCheck(STATS_DEBUG_CurrentTemp) == STATS_DEBUG_CurrentTemp) ? STATS_DEBUG_CurrentTemp : FALSE, "Rssi_Lte26_10M_M");
	}

#endif /* NEVER */


	if (g_IRoSts->Lte26SisoUse == _USE)
	{
		CumulativeAvgFunc(VALUE_TYPE_INT8S_2BYTE,    &g_IRoSts->FwdCalPwr_Lte26_10M_S                           	, &g_CurrStatsSts->FwdCalPwr_Lte26_10M_S.Data.AvgVal, 
													 &g_CurrStatsSts->FwdCalPwr_Lte26_10M_S.Data.MaxVal				, &g_CurrStatsSts->FwdCalPwr_Lte26_10M_S.Data.MinVal,
												     &g_SysSts->StatCalAvgVal[StatCalAvgCnt++]         				, (StatsDebugCheck(STATS_DEBUG_FwdCalPwr_Lte26_10M_S) == STATS_DEBUG_FwdCalPwr_Lte26_10M_S) ? STATS_DEBUG_FwdCalPwr_Lte26_10M_S : FALSE, "FwdCalPwr_Lte26_10M_S");

		CumulativeAvgFunc(VALUE_TYPE_INT8S_1BYTE,    &g_IRoSts->FwdOutDtuAttn_Lte26_10M_S                           , &g_CurrStatsSts->FwdOutDtuAttn_Lte26_10M_S.Data.AvgVal, 
													 &g_CurrStatsSts->FwdOutDtuAttn_Lte26_10M_S.Data.MaxVal			, &g_CurrStatsSts->FwdOutDtuAttn_Lte26_10M_S.Data.MinVal,
												     &g_SysSts->StatCalAvgVal[StatCalAvgCnt++]         				, (StatsDebugCheck(STATS_DEBUG_FwdOutDtuAttn_Lte26_10M_S) == STATS_DEBUG_FwdOutDtuAttn_Lte26_10M_S) ? STATS_DEBUG_FwdOutDtuAttn_Lte26_10M_S : FALSE, "FwdOutDtuAttn_Lte26_10M_S");
	}

	if (g_IRoSts->Lte26MimoUse == _USE)
	{
		CumulativeAvgFunc(VALUE_TYPE_INT8S_2BYTE,    &g_IRoSts->FwdCalPwr_Lte26_10M_M                           	, &g_CurrStatsSts->FwdCalPwr_Lte26_10M_M.Data.AvgVal, 
													 &g_CurrStatsSts->FwdCalPwr_Lte26_10M_M.Data.MaxVal				, &g_CurrStatsSts->FwdCalPwr_Lte26_10M_M.Data.MinVal,
												     &g_SysSts->StatCalAvgVal[StatCalAvgCnt++]         				, (StatsDebugCheck(STATS_DEBUG_FwdCalPwr_Lte26_10M_M) == STATS_DEBUG_FwdCalPwr_Lte26_10M_M) ? STATS_DEBUG_FwdCalPwr_Lte26_10M_M : FALSE, "FwdCalPwr_Lte26_10M_M");

		CumulativeAvgFunc(VALUE_TYPE_INT8S_1BYTE,    &g_IRoSts->FwdOutDtuAttn_Lte26_10M_M                           , &g_CurrStatsSts->FwdOutDtuAttn_Lte26_10M_M.Data.AvgVal, 
													 &g_CurrStatsSts->FwdOutDtuAttn_Lte26_10M_M.Data.MaxVal			, &g_CurrStatsSts->FwdOutDtuAttn_Lte26_10M_M.Data.MinVal,
												     &g_SysSts->StatCalAvgVal[StatCalAvgCnt++]         				, (StatsDebugCheck(STATS_DEBUG_FwdOutDtuAttn_Lte26_10M_M) == STATS_DEBUG_FwdOutDtuAttn_Lte26_10M_M) ? STATS_DEBUG_FwdOutDtuAttn_Lte26_10M_M : FALSE, "FwdOutDtuAttn_Lte26_10M_M");
	}
	
	if (g_IRoSts->Lte26SisoUse == _USE)
	{
		CumulativeAvgFunc(VALUE_TYPE_INT8S_2BYTE,    &g_IRoSts->FwdPwr_Lte26_20M_10M_S                           	, &g_CurrStatsSts->FwdPwr_Lte26_20M_10M_S.Data.AvgVal, 
													 &g_CurrStatsSts->FwdPwr_Lte26_20M_10M_S.Data.MaxVal			, &g_CurrStatsSts->FwdPwr_Lte26_20M_10M_S.Data.MinVal,
												     &g_SysSts->StatCalAvgVal[StatCalAvgCnt++]         				, (StatsDebugCheck(STATS_DEBUG_FwdPwr_Lte26_20M_10M_S) == STATS_DEBUG_FwdPwr_Lte26_20M_10M_S) ? STATS_DEBUG_FwdPwr_Lte26_20M_10M_S : FALSE, "FwdPwr_Lte26_20M_10M_S");

		CumulativeAvgFunc(VALUE_TYPE_INT8S_1BYTE,    &g_IRoSts->FwdOutAttn_Lte26_20M_10M_S                          , &g_CurrStatsSts->FwdOutAttn_Lte26_20M_10M_S.Data.AvgVal, 
													 &g_CurrStatsSts->FwdOutAttn_Lte26_20M_10M_S.Data.MaxVal		, &g_CurrStatsSts->FwdOutAttn_Lte26_20M_10M_S.Data.MinVal,
												     &g_SysSts->StatCalAvgVal[StatCalAvgCnt++]         				, (StatsDebugCheck(STATS_DEBUG_FwdOutAttn_Lte26_20M_10M_S) == STATS_DEBUG_FwdOutAttn_Lte26_20M_10M_S) ? STATS_DEBUG_FwdOutAttn_Lte26_20M_10M_S : FALSE, "FwdOutAttn_Lte26_20M_10M_S");
	}

	if (g_IRoSts->Lte26MimoUse == _USE)
	{
		CumulativeAvgFunc(VALUE_TYPE_INT8S_2BYTE,    &g_IRoSts->FwdPwr_Lte26_20M_10M_M                           	, &g_CurrStatsSts->FwdPwr_Lte26_20M_10M_M.Data.AvgVal, 
													 &g_CurrStatsSts->FwdPwr_Lte26_20M_10M_M.Data.MaxVal			, &g_CurrStatsSts->FwdPwr_Lte26_20M_10M_M.Data.MinVal,
												     &g_SysSts->StatCalAvgVal[StatCalAvgCnt++]         				, (StatsDebugCheck(STATS_DEBUG_FwdPwr_Lte26_20M_10M_M) == STATS_DEBUG_FwdPwr_Lte26_20M_10M_M) ? STATS_DEBUG_FwdPwr_Lte26_20M_10M_M : FALSE, "FwdPwr_Lte26_20M_10M_M");

		CumulativeAvgFunc(VALUE_TYPE_INT8S_1BYTE,    &g_IRoSts->FwdOutAttn_Lte26_20M_10M_M                          , &g_CurrStatsSts->FwdOutAttn_Lte26_20M_10M_M.Data.AvgVal, 
													 &g_CurrStatsSts->FwdOutAttn_Lte26_20M_10M_M.Data.MaxVal		, &g_CurrStatsSts->FwdOutAttn_Lte26_20M_10M_M.Data.MinVal,
												     &g_SysSts->StatCalAvgVal[StatCalAvgCnt++]         				, (StatsDebugCheck(STATS_DEBUG_FwdOutAttn_Lte26_20M_10M_M) == STATS_DEBUG_FwdOutAttn_Lte26_20M_10M_M) ? STATS_DEBUG_FwdOutAttn_Lte26_20M_10M_M : FALSE, "FwdOutAttn_Lte26_20M_10M_M");
	}

	
	if (g_IRoSts->Lte18SisoUse == _USE)
	{
		CumulativeAvgFunc(VALUE_TYPE_INT8S_1BYTE,    &g_IRoSts->FwdOutDtuAttn_Lte18_S                          		, &g_CurrStatsSts->FwdOutDtuAttn_Lte18_S.Data.AvgVal, 
													 &g_CurrStatsSts->FwdOutDtuAttn_Lte18_S.Data.MaxVal				, &g_CurrStatsSts->FwdOutDtuAttn_Lte18_S.Data.MinVal,
												     &g_SysSts->StatCalAvgVal[StatCalAvgCnt++]         				, (StatsDebugCheck(STATS_DEBUG_FwdOutDtuAttn_Lte18_S) == STATS_DEBUG_FwdOutDtuAttn_Lte18_S) ? STATS_DEBUG_FwdOutDtuAttn_Lte18_S : FALSE, "FwdOutDtuAttn_Lte18_S");
	}
	if (g_IRoSts->Lte18MimoUse == _USE)
	{
		CumulativeAvgFunc(VALUE_TYPE_INT8S_1BYTE,    &g_IRoSts->FwdOutDtuAttn_Lte18_M                          		, &g_CurrStatsSts->FwdOutDtuAttn_Lte18_M.Data.AvgVal, 
													 &g_CurrStatsSts->FwdOutDtuAttn_Lte18_M.Data.MaxVal				, &g_CurrStatsSts->FwdOutDtuAttn_Lte18_M.Data.MinVal,
												     &g_SysSts->StatCalAvgVal[StatCalAvgCnt++]         				, (StatsDebugCheck(STATS_DEBUG_FwdOutDtuAttn_Lte18_M) == STATS_DEBUG_FwdOutDtuAttn_Lte18_M) ? STATS_DEBUG_FwdOutDtuAttn_Lte18_M : FALSE, "FwdOutDtuAttn_Lte18_M");
	}

	if ((g_IRoSts->Lte21SisoUse == _USE) || (g_IRoSts->WcdmaUse == _USE))
	{
		CumulativeAvgFunc(VALUE_TYPE_INT8S_1BYTE,    &g_IRoSts->FwdOutVariAttn_WLte21_S                          	, &g_CurrStatsSts->FwdOutVariAttn_WLte21_S.Data.AvgVal, 
													 &g_CurrStatsSts->FwdOutVariAttn_WLte21_S.Data.MaxVal			, &g_CurrStatsSts->FwdOutVariAttn_WLte21_S.Data.MinVal,
												     &g_SysSts->StatCalAvgVal[StatCalAvgCnt++]         				, (StatsDebugCheck(STATS_DEBUG_FwdOutVariAttn_WLte21_S) == STATS_DEBUG_FwdOutVariAttn_WLte21_S) ? STATS_DEBUG_FwdOutVariAttn_WLte21_S : FALSE, "FwdOutVariAttn_WLte21_S");
	}
	if (g_IRoSts->Lte21MimoUse == _USE)
	{
		CumulativeAvgFunc(VALUE_TYPE_INT8S_1BYTE,    &g_IRoSts->FwdOutVariAttn_WLte21_M                          	, &g_CurrStatsSts->FwdOutVariAttn_WLte21_M.Data.AvgVal, 
													 &g_CurrStatsSts->FwdOutVariAttn_WLte21_M.Data.MaxVal			, &g_CurrStatsSts->FwdOutVariAttn_WLte21_M.Data.MinVal,
												     &g_SysSts->StatCalAvgVal[StatCalAvgCnt++]         				, (StatsDebugCheck(STATS_DEBUG_FwdOutVariAttn_WLte21_M) == STATS_DEBUG_FwdOutVariAttn_WLte21_M) ? STATS_DEBUG_FwdOutVariAttn_WLte21_M : FALSE, "FwdOutVariAttn_WLte21_M");
	}

	if ((g_IRoSts->Lte08SisoUse == _USE) || (g_IRoSts->CdmaUse == _USE))
	{
		CumulativeAvgFunc(VALUE_TYPE_INT8S_1BYTE,    &g_IRoSts->FwdOutVariAttn_2G_Lte08_S                          	, &g_CurrStatsSts->FwdOutVariAttn_2G_Lte08_S.Data.AvgVal, 
													 &g_CurrStatsSts->FwdOutVariAttn_2G_Lte08_S.Data.MaxVal			, &g_CurrStatsSts->FwdOutVariAttn_2G_Lte08_S.Data.MinVal,
												     &g_SysSts->StatCalAvgVal[StatCalAvgCnt++]         				, (StatsDebugCheck(STATS_DEBUG_FwdOutVariAttn_2G_Lte08_S) == STATS_DEBUG_FwdOutVariAttn_2G_Lte08_S) ? STATS_DEBUG_FwdOutVariAttn_2G_Lte08_S : FALSE, "FwdOutVariAttn_2G_Lte08_S");
	}
	if (g_IRoSts->Lte08MimoUse == _USE)
	{
		CumulativeAvgFunc(VALUE_TYPE_INT8S_1BYTE,    &g_IRoSts->FwdOutVariAttn_Lte08_M                          	, &g_CurrStatsSts->FwdOutVariAttn_Lte08_M.Data.AvgVal, 
													 &g_CurrStatsSts->FwdOutVariAttn_Lte08_M.Data.MaxVal			, &g_CurrStatsSts->FwdOutVariAttn_Lte08_M.Data.MinVal,
												     &g_SysSts->StatCalAvgVal[StatCalAvgCnt++]         				, (StatsDebugCheck(STATS_DEBUG_FwdOutVariAttn_Lte08_M) == STATS_DEBUG_FwdOutVariAttn_Lte08_M) ? STATS_DEBUG_FwdOutVariAttn_Lte08_M : FALSE, "FwdOutVariAttn_Lte08_M");
	}

	if (g_IRoSts->Lte18SisoUse == _USE)
	{
		CumulativeAvgFunc(VALUE_TYPE_INT8S_1BYTE,    &g_IRoSts->FwdOutVariAttn_Lte18_S                          	, &g_CurrStatsSts->FwdOutVariAttn_Lte18_S.Data.AvgVal, 
													 &g_CurrStatsSts->FwdOutVariAttn_Lte18_S.Data.MaxVal			, &g_CurrStatsSts->FwdOutVariAttn_Lte18_S.Data.MinVal,
												     &g_SysSts->StatCalAvgVal[StatCalAvgCnt++]         				, (StatsDebugCheck(STATS_DEBUG_FwdOutVariAttn_Lte18_S) == STATS_DEBUG_FwdOutVariAttn_Lte18_S) ? STATS_DEBUG_FwdOutVariAttn_Lte18_S : FALSE, "FwdOutVariAttn_Lte18_S");
	}
	if (g_IRoSts->Lte18MimoUse == _USE)
	{
		CumulativeAvgFunc(VALUE_TYPE_INT8S_1BYTE,    &g_IRoSts->FwdOutVariAttn_Lte18_M                          	, &g_CurrStatsSts->FwdOutVariAttn_Lte18_M.Data.AvgVal, 
													 &g_CurrStatsSts->FwdOutVariAttn_Lte18_M.Data.MaxVal			, &g_CurrStatsSts->FwdOutVariAttn_Lte18_M.Data.MinVal,
												     &g_SysSts->StatCalAvgVal[StatCalAvgCnt++]         				, (StatsDebugCheck(STATS_DEBUG_FwdOutVariAttn_Lte18_M) == STATS_DEBUG_FwdOutVariAttn_Lte18_M) ? STATS_DEBUG_FwdOutVariAttn_Lte18_M : FALSE, "FwdOutVariAttn_Lte18_M");
	}

	if (g_IRoSts->Lte26SisoUse == _USE)
	{
		CumulativeAvgFunc(VALUE_TYPE_INT8S_1BYTE,    &g_IRoSts->FwdOutVariAttn_Lte26_20M_10M_S                      , &g_CurrStatsSts->FwdOutVariAttn_Lte26_20M_10M_S.Data.AvgVal, 
													 &g_CurrStatsSts->FwdOutVariAttn_Lte26_20M_10M_S.Data.MaxVal	, &g_CurrStatsSts->FwdOutVariAttn_Lte26_20M_10M_S.Data.MinVal,
												     &g_SysSts->StatCalAvgVal[StatCalAvgCnt++]         				, (StatsDebugCheck(STATS_DEBUG_FwdOutVariAttn_Lte26_20M_10M_S) == STATS_DEBUG_FwdOutVariAttn_Lte26_20M_10M_S) ? STATS_DEBUG_FwdOutVariAttn_Lte26_20M_10M_S : FALSE, "FwdOutVariAttn_Lte26_20M_10M_S");
	}
	if (g_IRoSts->Lte26MimoUse == _USE)
	{
		CumulativeAvgFunc(VALUE_TYPE_INT8S_1BYTE,    &g_IRoSts->FwdOutVariAttn_Lte26_20M_10M_M                      , &g_CurrStatsSts->FwdOutVariAttn_Lte26_20M_10M_M.Data.AvgVal, 
													 &g_CurrStatsSts->FwdOutVariAttn_Lte26_20M_10M_M.Data.MaxVal	, &g_CurrStatsSts->FwdOutVariAttn_Lte26_20M_10M_M.Data.MinVal,
												     &g_SysSts->StatCalAvgVal[StatCalAvgCnt++]         				, (StatsDebugCheck(STATS_DEBUG_FwdOutVariAttn_Lte26_20M_10M_M) == STATS_DEBUG_FwdOutVariAttn_Lte26_20M_10M_M) ? STATS_DEBUG_FwdOutVariAttn_Lte26_20M_10M_M : FALSE, "FwdOutVariAttn_Lte26_20M_10M_M");
	}

	if (g_IRoSts->Lte08MimoUse == _USE)
	{
		CumulativeAvgFunc(VALUE_TYPE_INT8S_1BYTE,    &g_IRoSts->FwdOutDtuAttn_Lte08_M                          		, &g_CurrStatsSts->FwdOutDtuAttn_Lte08_M.Data.AvgVal, 
													 &g_CurrStatsSts->FwdOutDtuAttn_Lte08_M.Data.MaxVal				, &g_CurrStatsSts->FwdOutDtuAttn_Lte08_M.Data.MinVal,
												     &g_SysSts->StatCalAvgVal[StatCalAvgCnt++]         				, (StatsDebugCheck(STATS_DEBUG_FwdOutDtuAttn_Lte08_M) == STATS_DEBUG_FwdOutDtuAttn_Lte08_M) ? STATS_DEBUG_FwdOutDtuAttn_Lte08_M : FALSE, "FwdOutDtuAttn_Lte08_M");
	}


	////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////
	//Internal
	////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////
	//Module Temp
	if (AmpUseFlagReturnFunc(PAU_WLTE21_S_INX) == _USE)
	{
		CumulativeAvgFunc(VALUE_TYPE_INT8S_1BYTE,    &g_IRoSts->ModuleTemp[PAU_WLTE21_S_INX]						, &g_CurrStatsSts->ModuleTemp.WLte21_S.AvgVal, 
													 &g_CurrStatsSts->ModuleTemp.WLte21_S.MaxVal					, &g_CurrStatsSts->ModuleTemp.WLte21_S.MinVal,
												     &g_SysSts->StatCalAvgVal[StatCalAvgCnt++]         				, (StatsDebugCheck(STATS_DEBUG_ModuleTemp) == STATS_DEBUG_ModuleTemp) ? STATS_DEBUG_ModuleTemp : FALSE, "MdlTemp WLte21_S");
	}
	if (AmpUseFlagReturnFunc(PAU_2G_LTE08_S_INX) == _USE)
	{
		CumulativeAvgFunc(VALUE_TYPE_INT8S_1BYTE,    &g_IRoSts->ModuleTemp[PAU_2G_LTE08_S_INX]						, &g_CurrStatsSts->ModuleTemp._2G_Lte08_S.AvgVal, 
													 &g_CurrStatsSts->ModuleTemp._2G_Lte08_S.MaxVal					, &g_CurrStatsSts->ModuleTemp._2G_Lte08_S.MinVal,
												     &g_SysSts->StatCalAvgVal[StatCalAvgCnt++]         				, (StatsDebugCheck(STATS_DEBUG_ModuleTemp) == STATS_DEBUG_ModuleTemp) ? STATS_DEBUG_ModuleTemp : FALSE, "MdlTemp _2G_Lte08_S");
	}
	if (AmpUseFlagReturnFunc(PAU_LTE18_S_INX) == _USE)
	{
		CumulativeAvgFunc(VALUE_TYPE_INT8S_1BYTE,    &g_IRoSts->ModuleTemp[PAU_LTE18_S_INX]							, &g_CurrStatsSts->ModuleTemp.Lte18_S.AvgVal, 
													 &g_CurrStatsSts->ModuleTemp.Lte18_S.MaxVal						, &g_CurrStatsSts->ModuleTemp.Lte18_S.MinVal,
												     &g_SysSts->StatCalAvgVal[StatCalAvgCnt++]         				, (StatsDebugCheck(STATS_DEBUG_ModuleTemp) == STATS_DEBUG_ModuleTemp) ? STATS_DEBUG_ModuleTemp : FALSE, "MdlTemp Lte18_S");
	}
	if (AmpUseFlagReturnFunc(PAU_LTE26_S_INX) == _USE)
	{
		CumulativeAvgFunc(VALUE_TYPE_INT8S_1BYTE,    &g_IRoSts->ModuleTemp[PAU_LTE26_S_INX]							, &g_CurrStatsSts->ModuleTemp.Lte26_20M_10M_S.AvgVal, 
													 &g_CurrStatsSts->ModuleTemp.Lte26_20M_10M_S.MaxVal				, &g_CurrStatsSts->ModuleTemp.Lte26_20M_10M_S.MinVal,
												     &g_SysSts->StatCalAvgVal[StatCalAvgCnt++]         				, (StatsDebugCheck(STATS_DEBUG_ModuleTemp) == STATS_DEBUG_ModuleTemp) ? STATS_DEBUG_ModuleTemp : FALSE, "MdlTemp Lte26_20M_10M_S");
	}
	if (AmpUseFlagReturnFunc(PAU_WLTE21_M_INX) == _USE)
	{
		CumulativeAvgFunc(VALUE_TYPE_INT8S_1BYTE,    &g_IRoSts->ModuleTemp[PAU_WLTE21_M_INX]						, &g_CurrStatsSts->ModuleTemp.WLte21_M.AvgVal, 
													 &g_CurrStatsSts->ModuleTemp.WLte21_M.MaxVal					, &g_CurrStatsSts->ModuleTemp.WLte21_M.MinVal,
												     &g_SysSts->StatCalAvgVal[StatCalAvgCnt++]         				, (StatsDebugCheck(STATS_DEBUG_ModuleTemp) == STATS_DEBUG_ModuleTemp) ? STATS_DEBUG_ModuleTemp : FALSE, "MdlTemp WLte21_M");
	}
	if (AmpUseFlagReturnFunc(PAU_LTE08_M_INX) == _USE)
	{
		CumulativeAvgFunc(VALUE_TYPE_INT8S_1BYTE,    &g_IRoSts->ModuleTemp[PAU_LTE08_M_INX]							, &g_CurrStatsSts->ModuleTemp.Lte08_M.AvgVal, 
													 &g_CurrStatsSts->ModuleTemp.Lte08_M.MaxVal						, &g_CurrStatsSts->ModuleTemp.Lte08_M.MinVal,
												     &g_SysSts->StatCalAvgVal[StatCalAvgCnt++]         				, (StatsDebugCheck(STATS_DEBUG_ModuleTemp) == STATS_DEBUG_ModuleTemp) ? STATS_DEBUG_ModuleTemp : FALSE, "MdlTemp Lte08_M");
	}
	if (AmpUseFlagReturnFunc(PAU_LTE18_M_INX) == _USE)
	{
		CumulativeAvgFunc(VALUE_TYPE_INT8S_1BYTE,    &g_IRoSts->ModuleTemp[PAU_LTE18_M_INX]							, &g_CurrStatsSts->ModuleTemp.Lte18_M.AvgVal, 
													 &g_CurrStatsSts->ModuleTemp.Lte18_M.MaxVal						, &g_CurrStatsSts->ModuleTemp.Lte18_M.MinVal,
												     &g_SysSts->StatCalAvgVal[StatCalAvgCnt++]         				, (StatsDebugCheck(STATS_DEBUG_ModuleTemp) == STATS_DEBUG_ModuleTemp) ? STATS_DEBUG_ModuleTemp : FALSE, "MdlTemp Lte18_M");
	}
	if (AmpUseFlagReturnFunc(PAU_LTE26_M_INX) == _USE)
	{
		CumulativeAvgFunc(VALUE_TYPE_INT8S_1BYTE,    &g_IRoSts->ModuleTemp[PAU_LTE26_M_INX]							, &g_CurrStatsSts->ModuleTemp.Lte26_20M_10M_M.AvgVal, 
													 &g_CurrStatsSts->ModuleTemp.Lte26_20M_10M_M.MaxVal				, &g_CurrStatsSts->ModuleTemp.Lte26_20M_10M_M.MinVal,
												     &g_SysSts->StatCalAvgVal[StatCalAvgCnt++]         				, (StatsDebugCheck(STATS_DEBUG_ModuleTemp) == STATS_DEBUG_ModuleTemp) ? STATS_DEBUG_ModuleTemp : FALSE, "MdlTemp Lte26_20M_10M_M");
	}
	//PsuTemp
	CumulativeAvgFunc(VALUE_TYPE_INT8S_1BYTE,    	 &g_IRoSts->PsuTemp                          					, &g_CurrStatsSts->PsuTemp.Data.AvgVal, 
												 	 &g_CurrStatsSts->PsuTemp.Data.MaxVal							, &g_CurrStatsSts->PsuTemp.Data.MinVal,
											    	 &g_SysSts->StatCalAvgVal[StatCalAvgCnt++]         				, (StatsDebugCheck(STATS_DEBUG_PsuTemp) == STATS_DEBUG_PsuTemp) ? STATS_DEBUG_PsuTemp : FALSE, "PsuTemp");
	
	if((BitRead(g_IRoSts->SfpInsertMain, 7) == 0) && (BitRead(g_IRoSts->SfpInsertMain, 6) == 0))		
	{
		//Aid_BIPError0Cnt
		CumulativeAvgFunc(VALUE_TYPE_INT16U,    	 &g_IRoSts->BIPError0Cnt[0]										, &g_CurrStatsSts->BIPError0Cnt.Data.AvgVal, 
													 &g_CurrStatsSts->BIPError0Cnt.Data.MaxVal						, &g_CurrStatsSts->BIPError0Cnt.Data.MinVal,
												     &g_SysSts->StatCalAvgVal[StatCalAvgCnt++]         				, (StatsDebugCheck(STATS_DEBUG_BIPError0Cnt) == STATS_DEBUG_BIPError0Cnt) ? STATS_DEBUG_BIPError0Cnt : FALSE, "BIPError0Cnt");
	}
	if((BitRead(g_IRoSts->SfpInsertExt0, 7) == 0) && (BitRead(g_IRoSts->SfpInsertExt0, 6) == 0))		
	{
		//Aid_ExtBIPError0Cnt
		CumulativeAvgFunc(VALUE_TYPE_INT16U,   		 &g_IRoSts->ExtBIPError0Cnt[0]									, &g_CurrStatsSts->ExtBIPError0Cnt.Data.AvgVal, 
													 &g_CurrStatsSts->ExtBIPError0Cnt.Data.MaxVal					, &g_CurrStatsSts->ExtBIPError0Cnt.Data.MinVal,
												     &g_SysSts->StatCalAvgVal[StatCalAvgCnt++]         				, (StatsDebugCheck(STATS_DEBUG_ExtBIPError0Cnt) == STATS_DEBUG_ExtBIPError0Cnt) ? STATS_DEBUG_ExtBIPError0Cnt : FALSE, "ExtBIPError0Cnt");
	}

	if (GetiRoRcuType() == __MiBOS_IRO_MIMO)
	{
		//2016-08-26 check?		if((BitRead(g_IRoSts->SfpInsertExt1, 7) == 0) && (BitRead(g_IRoSts->SfpInsertExt1, 6) == 0))		
		{
			//Aid_ExtBIPError1Cnt
			CumulativeAvgFunc(VALUE_TYPE_INT16U,   		 &g_IRoSts->ExtBIPError1Cnt[0]								, &g_CurrStatsSts->ExtBIPError1Cnt.Data.AvgVal, 
														 &g_CurrStatsSts->ExtBIPError1Cnt.Data.MaxVal				, &g_CurrStatsSts->ExtBIPError1Cnt.Data.MinVal,
													     &g_SysSts->StatCalAvgVal[StatCalAvgCnt++]         			, (StatsDebugCheck(STATS_DEBUG_ExtBIPError1Cnt) == STATS_DEBUG_ExtBIPError1Cnt) ? STATS_DEBUG_ExtBIPError1Cnt : FALSE, "ExtBIPError1Cnt");
		}
		//2016-08-26 check?		if((BitRead(g_IRoSts->SfpInsertExt2, 7) == 0) && (BitRead(g_IRoSts->SfpInsertExt2, 6) == 0))		
		{
			//Aid_ExtBIPError2Cnt
			CumulativeAvgFunc(VALUE_TYPE_INT16U,   		 &g_IRoSts->ExtBIPError2Cnt[0]								, &g_CurrStatsSts->ExtBIPError2Cnt.Data.AvgVal, 
														 &g_CurrStatsSts->ExtBIPError2Cnt.Data.MaxVal				, &g_CurrStatsSts->ExtBIPError2Cnt.Data.MinVal,
													     &g_SysSts->StatCalAvgVal[StatCalAvgCnt++]         			, (StatsDebugCheck(STATS_DEBUG_ExtBIPError2Cnt) == STATS_DEBUG_ExtBIPError2Cnt) ? STATS_DEBUG_ExtBIPError2Cnt : FALSE, "ExtBIPError2Cnt");
		}
	}
	//Rvs0InPwr
	if (AmpUseFlagReturnFunc(PAU_WLTE21_S_INX) == _USE)
	{
		CumulativeAvgFunc(VALUE_TYPE_INT8S_2BYTE,    &g_IRoSts->Rvs0InPwr.WLte21_S									, &g_CurrStatsSts->Rvs0InPwr.WLte21_S.AvgVal, 
													 &g_CurrStatsSts->Rvs0InPwr.WLte21_S.MaxVal						, &g_CurrStatsSts->Rvs0InPwr.WLte21_S.MinVal,
												     &g_SysSts->StatCalAvgVal[StatCalAvgCnt++]         				, (StatsDebugCheck(STATS_DEBUG_Rvs0InPwr) == STATS_DEBUG_Rvs0InPwr) ? STATS_DEBUG_Rvs0InPwr : FALSE, "Rvs0InPwr WLte21_S");
	}
	if (AmpUseFlagReturnFunc(PAU_2G_LTE08_S_INX) == _USE)
	{
		CumulativeAvgFunc(VALUE_TYPE_INT8S_2BYTE,    &g_IRoSts->Rvs0InPwr._2G_Lte08_S								, &g_CurrStatsSts->Rvs0InPwr._2G_Lte08_S.AvgVal, 
													 &g_CurrStatsSts->Rvs0InPwr._2G_Lte08_S.MaxVal					, &g_CurrStatsSts->Rvs0InPwr._2G_Lte08_S.MinVal,
												     &g_SysSts->StatCalAvgVal[StatCalAvgCnt++]         				, (StatsDebugCheck(STATS_DEBUG_Rvs0InPwr) == STATS_DEBUG_Rvs0InPwr) ? STATS_DEBUG_Rvs0InPwr : FALSE, "Rvs0InPwr _2G_Lte08_S");
	}
	if (AmpUseFlagReturnFunc(PAU_LTE18_S_INX) == _USE)
	{
		CumulativeAvgFunc(VALUE_TYPE_INT8S_2BYTE,    &g_IRoSts->Rvs0InPwr.Lte18_S									, &g_CurrStatsSts->Rvs0InPwr.Lte18_S.AvgVal, 
													 &g_CurrStatsSts->Rvs0InPwr.Lte18_S.MaxVal						, &g_CurrStatsSts->Rvs0InPwr.Lte18_S.MinVal,
												     &g_SysSts->StatCalAvgVal[StatCalAvgCnt++]         				, (StatsDebugCheck(STATS_DEBUG_Rvs0InPwr) == STATS_DEBUG_Rvs0InPwr) ? STATS_DEBUG_Rvs0InPwr : FALSE, "Rvs0InPwr Lte18_S");
	}
	if (AmpUseFlagReturnFunc(PAU_LTE26_S_INX) == _USE)	//2018-11-16
	{
		CumulativeAvgFunc(VALUE_TYPE_INT8S_2BYTE,    &g_IRoSts->Rvs0InPwr.Lte26_20M_S								, &g_CurrStatsSts->Rvs0InPwr.Lte26_20M_S.AvgVal, 
													 &g_CurrStatsSts->Rvs0InPwr.Lte26_20M_S.MaxVal					, &g_CurrStatsSts->Rvs0InPwr.Lte26_20M_S.MinVal,
												     &g_SysSts->StatCalAvgVal[StatCalAvgCnt++]         				, (StatsDebugCheck(STATS_DEBUG_Rvs0InPwr) == STATS_DEBUG_Rvs0InPwr) ? STATS_DEBUG_Rvs0InPwr : FALSE, "Rvs0InPwr Lte26_20M_S");
	}
	if (AmpUseFlagReturnFunc(PAU_WLTE21_M_INX) == _USE)
	{
		CumulativeAvgFunc(VALUE_TYPE_INT8S_2BYTE,    &g_IRoSts->Rvs0InPwr.WLte21_M									, &g_CurrStatsSts->Rvs0InPwr.WLte21_M.AvgVal, 
													 &g_CurrStatsSts->Rvs0InPwr.WLte21_M.MaxVal						, &g_CurrStatsSts->Rvs0InPwr.WLte21_M.MinVal,
												     &g_SysSts->StatCalAvgVal[StatCalAvgCnt++]         				, (StatsDebugCheck(STATS_DEBUG_Rvs0InPwr) == STATS_DEBUG_Rvs0InPwr) ? STATS_DEBUG_Rvs0InPwr : FALSE, "Rvs0InPwr WLte21_M");
	}
	if (AmpUseFlagReturnFunc(PAU_LTE08_M_INX) == _USE)
	{
		CumulativeAvgFunc(VALUE_TYPE_INT8S_2BYTE,    &g_IRoSts->Rvs0InPwr.Lte08_M									, &g_CurrStatsSts->Rvs0InPwr.Lte08_M.AvgVal, 
													 &g_CurrStatsSts->Rvs0InPwr.Lte08_M.MaxVal						, &g_CurrStatsSts->Rvs0InPwr.Lte08_M.MinVal,
												     &g_SysSts->StatCalAvgVal[StatCalAvgCnt++]         				, (StatsDebugCheck(STATS_DEBUG_Rvs0InPwr) == STATS_DEBUG_Rvs0InPwr) ? STATS_DEBUG_Rvs0InPwr : FALSE, "Rvs0InPwr Lte08_M");
	}
	if (AmpUseFlagReturnFunc(PAU_LTE18_M_INX) == _USE)	//2018-11-16
	{
		CumulativeAvgFunc(VALUE_TYPE_INT8S_2BYTE,    &g_IRoSts->Rvs0InPwr.Lte18_M									, &g_CurrStatsSts->Rvs0InPwr.Lte18_M.AvgVal, 
													 &g_CurrStatsSts->Rvs0InPwr.Lte18_M.MaxVal						, &g_CurrStatsSts->Rvs0InPwr.Lte18_M.MinVal,
												     &g_SysSts->StatCalAvgVal[StatCalAvgCnt++]         				, (StatsDebugCheck(STATS_DEBUG_Rvs0InPwr) == STATS_DEBUG_Rvs0InPwr) ? STATS_DEBUG_Rvs0InPwr : FALSE, "Rvs0InPwr Lte18_M");
	}
	if (AmpUseFlagReturnFunc(PAU_LTE26_M_INX) == _USE)
	{
		CumulativeAvgFunc(VALUE_TYPE_INT8S_2BYTE,    &g_IRoSts->Rvs0InPwr.Lte26_20M_M								, &g_CurrStatsSts->Rvs0InPwr.Lte26_20M_M.AvgVal, 
													 &g_CurrStatsSts->Rvs0InPwr.Lte26_20M_M.MaxVal					, &g_CurrStatsSts->Rvs0InPwr.Lte26_20M_M.MinVal,
												     &g_SysSts->StatCalAvgVal[StatCalAvgCnt++]         				, (StatsDebugCheck(STATS_DEBUG_Rvs0InPwr) == STATS_DEBUG_Rvs0InPwr) ? STATS_DEBUG_Rvs0InPwr : FALSE, "Rvs0InPwr Lte26_20M_M");
	}
	//Aid_Rvs0AlcAttn 
	if (AmpUseFlagReturnFunc(PAU_WLTE21_S_INX) == _USE)
	{
		CumulativeAvgFunc(VALUE_TYPE_INT8U_1BYTE,    &g_IRoSts->AmpStsRvs0AlcAttn.WLte21_S							, &g_CurrStatsSts->Rvs0AlcAttn.WLte21_S.AvgVal, 
													 &g_CurrStatsSts->Rvs0AlcAttn.WLte21_S.MaxVal					, &g_CurrStatsSts->Rvs0AlcAttn.WLte21_S.MinVal,
												     &g_SysSts->StatCalAvgVal[StatCalAvgCnt++]         				, (StatsDebugCheck(STATS_DEBUG_Rvs0AlcAttn) == STATS_DEBUG_Rvs0AlcAttn) ? STATS_DEBUG_Rvs0AlcAttn : FALSE, "Rvs0AlcAttn WLte21_S");
	}
	if (AmpUseFlagReturnFunc(PAU_2G_LTE08_S_INX) == _USE)
	{
		CumulativeAvgFunc(VALUE_TYPE_INT8U_1BYTE,    &g_IRoSts->AmpStsRvs0AlcAttn._2G_Lte08_S						, &g_CurrStatsSts->Rvs0AlcAttn._2G_Lte08_S.AvgVal, 
													 &g_CurrStatsSts->Rvs0AlcAttn._2G_Lte08_S.MaxVal				, &g_CurrStatsSts->Rvs0AlcAttn._2G_Lte08_S.MinVal,
												     &g_SysSts->StatCalAvgVal[StatCalAvgCnt++]         				, (StatsDebugCheck(STATS_DEBUG_Rvs0AlcAttn) == STATS_DEBUG_Rvs0AlcAttn) ? STATS_DEBUG_Rvs0AlcAttn : FALSE, "Rvs0AlcAttn _2G_Lte08_S");
	}
	if (AmpUseFlagReturnFunc(PAU_LTE18_S_INX) == _USE)
	{
		CumulativeAvgFunc(VALUE_TYPE_INT8U_1BYTE,    &g_IRoSts->AmpStsRvs0AlcAttn.Lte18_S							, &g_CurrStatsSts->Rvs0AlcAttn.Lte18_S.AvgVal, 
													 &g_CurrStatsSts->Rvs0AlcAttn.Lte18_S.MaxVal					, &g_CurrStatsSts->Rvs0AlcAttn.Lte18_S.MinVal,
												     &g_SysSts->StatCalAvgVal[StatCalAvgCnt++]         				, (StatsDebugCheck(STATS_DEBUG_Rvs0AlcAttn) == STATS_DEBUG_Rvs0AlcAttn) ? STATS_DEBUG_Rvs0AlcAttn : FALSE, "Rvs0AlcAttn Lte18_S");
	}
	if (AmpUseFlagReturnFunc(PAU_LTE26_S_INX) == _USE)
	{
		CumulativeAvgFunc(VALUE_TYPE_INT8U_1BYTE,    &g_IRoSts->AmpStsRvs0AlcAttn.Lte26_20M_S						, &g_CurrStatsSts->Rvs0AlcAttn.Lte26_20M_S.AvgVal, 
													 &g_CurrStatsSts->Rvs0AlcAttn.Lte26_20M_S.MaxVal				, &g_CurrStatsSts->Rvs0AlcAttn.Lte26_20M_S.MinVal,
												     &g_SysSts->StatCalAvgVal[StatCalAvgCnt++]         				, (StatsDebugCheck(STATS_DEBUG_Rvs0AlcAttn) == STATS_DEBUG_Rvs0AlcAttn) ? STATS_DEBUG_Rvs0AlcAttn : FALSE, "Rvs0AlcAttn Lte26_20M_S");
	}
	if (AmpUseFlagReturnFunc(PAU_WLTE21_M_INX) == _USE)
	{
		CumulativeAvgFunc(VALUE_TYPE_INT8U_1BYTE,    &g_IRoSts->AmpStsRvs0AlcAttn.WLte21_M							, &g_CurrStatsSts->Rvs0AlcAttn.WLte21_M.AvgVal, 
													 &g_CurrStatsSts->Rvs0AlcAttn.WLte21_M.MaxVal					, &g_CurrStatsSts->Rvs0AlcAttn.WLte21_M.MinVal,
												     &g_SysSts->StatCalAvgVal[StatCalAvgCnt++]         				, (StatsDebugCheck(STATS_DEBUG_Rvs0AlcAttn) == STATS_DEBUG_Rvs0AlcAttn) ? STATS_DEBUG_Rvs0AlcAttn : FALSE, "Rvs0AlcAttn WLte21_M");
	}
	if (AmpUseFlagReturnFunc(PAU_LTE08_M_INX) == _USE)
	{
		CumulativeAvgFunc(VALUE_TYPE_INT8U_1BYTE,    &g_IRoSts->AmpStsRvs0AlcAttn.Lte08_M							, &g_CurrStatsSts->Rvs0AlcAttn.Lte08_M.AvgVal, 
													 &g_CurrStatsSts->Rvs0AlcAttn.Lte08_M.MaxVal					, &g_CurrStatsSts->Rvs0AlcAttn.Lte08_M.MinVal,
												     &g_SysSts->StatCalAvgVal[StatCalAvgCnt++]         				, (StatsDebugCheck(STATS_DEBUG_Rvs0AlcAttn) == STATS_DEBUG_Rvs0AlcAttn) ? STATS_DEBUG_Rvs0AlcAttn : FALSE, "Rvs0AlcAttn Lte08_M");
	}
	if (AmpUseFlagReturnFunc(PAU_LTE18_M_INX) == _USE)
	{
		CumulativeAvgFunc(VALUE_TYPE_INT8U_1BYTE,    &g_IRoSts->AmpStsRvs0AlcAttn.Lte18_M							, &g_CurrStatsSts->Rvs0AlcAttn.Lte18_M.AvgVal, 
													 &g_CurrStatsSts->Rvs0AlcAttn.Lte18_M.MaxVal					, &g_CurrStatsSts->Rvs0AlcAttn.Lte18_M.MinVal,
												     &g_SysSts->StatCalAvgVal[StatCalAvgCnt++]         				, (StatsDebugCheck(STATS_DEBUG_Rvs0AlcAttn) == STATS_DEBUG_Rvs0AlcAttn) ? STATS_DEBUG_Rvs0AlcAttn : FALSE, "Rvs0AlcAttn Lte18_M");
	}
	if (AmpUseFlagReturnFunc(PAU_LTE26_M_INX) == _USE)
	{
		CumulativeAvgFunc(VALUE_TYPE_INT8U_1BYTE,    &g_IRoSts->AmpStsRvs0AlcAttn.Lte26_20M_M						, &g_CurrStatsSts->Rvs0AlcAttn.Lte26_20M_M.AvgVal, 
													 &g_CurrStatsSts->Rvs0AlcAttn.Lte26_20M_M.MaxVal				, &g_CurrStatsSts->Rvs0AlcAttn.Lte26_20M_M.MinVal,
												     &g_SysSts->StatCalAvgVal[StatCalAvgCnt++]         				, (StatsDebugCheck(STATS_DEBUG_Rvs0AlcAttn) == STATS_DEBUG_Rvs0AlcAttn) ? STATS_DEBUG_Rvs0AlcAttn : FALSE, "Rvs0AlcAttn Lte26_20M_M");
	}



	//Rvs1InPwr
	if (AmpUseFlagReturnFunc(PAU_LTE26_S_INX) == _USE)
	{
		CumulativeAvgFunc(VALUE_TYPE_INT8S_2BYTE,    &g_IRoSts->Rvs1InPwr.Lte26_10M_S								, &g_CurrStatsSts->Rvs1InPwr.Lte26_10M_S.AvgVal, 
													 &g_CurrStatsSts->Rvs1InPwr.Lte26_10M_S.MaxVal					, &g_CurrStatsSts->Rvs1InPwr.Lte26_10M_S.MinVal,
												     &g_SysSts->StatCalAvgVal[StatCalAvgCnt++]         				, (StatsDebugCheck(STATS_DEBUG_Rvs1InPwr) == STATS_DEBUG_Rvs1InPwr) ? STATS_DEBUG_Rvs1InPwr : FALSE, "Rvs1InPwr Lte26_10M_S");
	}
	if (AmpUseFlagReturnFunc(PAU_LTE26_M_INX) == _USE)
	{
		CumulativeAvgFunc(VALUE_TYPE_INT8S_2BYTE,    &g_IRoSts->Rvs1InPwr.Lte26_10M_M								, &g_CurrStatsSts->Rvs1InPwr.Lte26_10M_M.AvgVal, 
													 &g_CurrStatsSts->Rvs1InPwr.Lte26_10M_M.MaxVal					, &g_CurrStatsSts->Rvs1InPwr.Lte26_10M_M.MinVal,
												     &g_SysSts->StatCalAvgVal[StatCalAvgCnt++]         				, (StatsDebugCheck(STATS_DEBUG_Rvs1InPwr) == STATS_DEBUG_Rvs1InPwr) ? STATS_DEBUG_Rvs1InPwr : FALSE, "Rvs1InPwr Lte26_10M_M");
	}
	//Rvs1AlcAttn 
	if (AmpUseFlagReturnFunc(PAU_LTE26_S_INX) == _USE)
	{
		CumulativeAvgFunc(VALUE_TYPE_INT8U_1BYTE,    &g_IRoSts->AmpStsRvs1AlcAttn.Lte26_10M_S						, &g_CurrStatsSts->Rvs1AlcAttn.Lte26_10M_S.AvgVal, 
													 &g_CurrStatsSts->Rvs1AlcAttn.Lte26_10M_S.MaxVal				, &g_CurrStatsSts->Rvs1AlcAttn.Lte26_10M_S.MinVal,
												     &g_SysSts->StatCalAvgVal[StatCalAvgCnt++]         				, (StatsDebugCheck(STATS_DEBUG_Rvs1AlcAttn) == STATS_DEBUG_Rvs1AlcAttn) ? STATS_DEBUG_Rvs1AlcAttn : FALSE, "Rvs1AlcAttn Lte26_10M_S");
	}
	if (AmpUseFlagReturnFunc(PAU_LTE26_M_INX) == _USE)
	{
		CumulativeAvgFunc(VALUE_TYPE_INT8U_1BYTE,    &g_IRoSts->AmpStsRvs1AlcAttn.Lte26_10M_M						, &g_CurrStatsSts->Rvs1AlcAttn.Lte26_10M_M.AvgVal, 
													 &g_CurrStatsSts->Rvs1AlcAttn.Lte26_10M_M.MaxVal				, &g_CurrStatsSts->Rvs1AlcAttn.Lte26_10M_M.MinVal,
												     &g_SysSts->StatCalAvgVal[StatCalAvgCnt++]         				, (StatsDebugCheck(STATS_DEBUG_Rvs1AlcAttn) == STATS_DEBUG_Rvs1AlcAttn) ? STATS_DEBUG_Rvs1AlcAttn : FALSE, "Rvs1AlcAttn Lte26_10M_M");
	}

	//Aid_AmpStsRetrunLoss 
	if (AmpUseFlagReturnFunc(PAU_WLTE21_S_INX) == _USE)
	{
		CumulativeAvgFunc(VALUE_TYPE_INT8S_2BYTE,    &g_IRoSts->AmpStsRetrunLoss.WLte21_S							, &g_CurrStatsSts->AmpStsRetrunLoss.WLte21_S.AvgVal, 
													 &g_CurrStatsSts->AmpStsRetrunLoss.WLte21_S.MaxVal				, &g_CurrStatsSts->AmpStsRetrunLoss.WLte21_S.MinVal,
												     &g_SysSts->StatCalAvgVal[StatCalAvgCnt++]         				, (StatsDebugCheck(STATS_DEBUG_AmpStsRetrunLoss) == STATS_DEBUG_AmpStsRetrunLoss) ? STATS_DEBUG_AmpStsRetrunLoss : FALSE, "AmpStsRetrunLoss WLte21_S");
    }
	if (AmpUseFlagReturnFunc(PAU_2G_LTE08_S_INX) == _USE)
	{
		CumulativeAvgFunc(VALUE_TYPE_INT8S_2BYTE,    &g_IRoSts->AmpStsRetrunLoss._2G_Lte08_S						, &g_CurrStatsSts->AmpStsRetrunLoss._2G_Lte08_S.AvgVal, 
													 &g_CurrStatsSts->AmpStsRetrunLoss._2G_Lte08_S.MaxVal			, &g_CurrStatsSts->AmpStsRetrunLoss._2G_Lte08_S.MinVal,
												     &g_SysSts->StatCalAvgVal[StatCalAvgCnt++]         				, (StatsDebugCheck(STATS_DEBUG_AmpStsRetrunLoss) == STATS_DEBUG_AmpStsRetrunLoss) ? STATS_DEBUG_AmpStsRetrunLoss : FALSE, "AmpStsRetrunLoss _2G_Lte08_S");
    }
	if (AmpUseFlagReturnFunc(PAU_LTE18_S_INX) == _USE)
	{
		CumulativeAvgFunc(VALUE_TYPE_INT8S_2BYTE,    &g_IRoSts->AmpStsRetrunLoss.Lte18_S							, &g_CurrStatsSts->AmpStsRetrunLoss.Lte18_S.AvgVal, 
													 &g_CurrStatsSts->AmpStsRetrunLoss.Lte18_S.MaxVal				, &g_CurrStatsSts->AmpStsRetrunLoss.Lte18_S.MinVal,
												     &g_SysSts->StatCalAvgVal[StatCalAvgCnt++]         				, (StatsDebugCheck(STATS_DEBUG_AmpStsRetrunLoss) == STATS_DEBUG_AmpStsRetrunLoss) ? STATS_DEBUG_AmpStsRetrunLoss : FALSE, "AmpStsRetrunLoss Lte18_S");
	}
	if (AmpUseFlagReturnFunc(PAU_LTE26_S_INX) == _USE)
	{
		CumulativeAvgFunc(VALUE_TYPE_INT8S_2BYTE,    &g_IRoSts->AmpStsRetrunLoss.Lte26_20M_10M_S					, &g_CurrStatsSts->AmpStsRetrunLoss.Lte26_20M_10M_S.AvgVal, 
													 &g_CurrStatsSts->AmpStsRetrunLoss.Lte26_20M_10M_S.MaxVal		, &g_CurrStatsSts->AmpStsRetrunLoss.Lte26_20M_10M_S.MinVal,
												     &g_SysSts->StatCalAvgVal[StatCalAvgCnt++]         				, (StatsDebugCheck(STATS_DEBUG_AmpStsRetrunLoss) == STATS_DEBUG_AmpStsRetrunLoss) ? STATS_DEBUG_AmpStsRetrunLoss : FALSE, "AmpStsRetrunLoss Lte26_20M_10M_S");
	}
	if (AmpUseFlagReturnFunc(PAU_WLTE21_M_INX) == _USE)
	{
		CumulativeAvgFunc(VALUE_TYPE_INT8S_2BYTE,    &g_IRoSts->AmpStsRetrunLoss.WLte21_M							, &g_CurrStatsSts->AmpStsRetrunLoss.WLte21_M.AvgVal, 
													 &g_CurrStatsSts->AmpStsRetrunLoss.WLte21_M.MaxVal				, &g_CurrStatsSts->AmpStsRetrunLoss.WLte21_M.MinVal,
												     &g_SysSts->StatCalAvgVal[StatCalAvgCnt++]         				, (StatsDebugCheck(STATS_DEBUG_AmpStsRetrunLoss) == STATS_DEBUG_AmpStsRetrunLoss) ? STATS_DEBUG_AmpStsRetrunLoss : FALSE, "AmpStsRetrunLoss WLte21_M");
    }
	if (AmpUseFlagReturnFunc(PAU_LTE08_M_INX) == _USE)
	{
		CumulativeAvgFunc(VALUE_TYPE_INT8S_2BYTE,    &g_IRoSts->AmpStsRetrunLoss.Lte08_M							, &g_CurrStatsSts->AmpStsRetrunLoss.Lte08_M.AvgVal, 
													 &g_CurrStatsSts->AmpStsRetrunLoss.Lte08_M.MaxVal				, &g_CurrStatsSts->AmpStsRetrunLoss.Lte08_M.MinVal,
												     &g_SysSts->StatCalAvgVal[StatCalAvgCnt++]         				, (StatsDebugCheck(STATS_DEBUG_AmpStsRetrunLoss) == STATS_DEBUG_AmpStsRetrunLoss) ? STATS_DEBUG_AmpStsRetrunLoss : FALSE, "AmpStsRetrunLoss Lte08_M");
    }
	if (AmpUseFlagReturnFunc(PAU_LTE18_M_INX) == _USE)
	{
		CumulativeAvgFunc(VALUE_TYPE_INT8S_2BYTE,    &g_IRoSts->AmpStsRetrunLoss.Lte18_M							, &g_CurrStatsSts->AmpStsRetrunLoss.Lte18_M.AvgVal, 
													 &g_CurrStatsSts->AmpStsRetrunLoss.Lte18_M.MaxVal				, &g_CurrStatsSts->AmpStsRetrunLoss.Lte18_M.MinVal,
												     &g_SysSts->StatCalAvgVal[StatCalAvgCnt++]         				, (StatsDebugCheck(STATS_DEBUG_AmpStsRetrunLoss) == STATS_DEBUG_AmpStsRetrunLoss) ? STATS_DEBUG_AmpStsRetrunLoss : FALSE, "AmpStsRetrunLoss Lte18_M");
	}
	if (AmpUseFlagReturnFunc(PAU_LTE26_M_INX) == _USE)
	{
		CumulativeAvgFunc(VALUE_TYPE_INT8S_2BYTE,    &g_IRoSts->AmpStsRetrunLoss.Lte26_20M_10M_M					, &g_CurrStatsSts->AmpStsRetrunLoss.Lte26_20M_10M_M.AvgVal, 
													 &g_CurrStatsSts->AmpStsRetrunLoss.Lte26_20M_10M_M.MaxVal		, &g_CurrStatsSts->AmpStsRetrunLoss.Lte26_20M_10M_M.MinVal,
												     &g_SysSts->StatCalAvgVal[StatCalAvgCnt++]         				, (StatsDebugCheck(STATS_DEBUG_AmpStsRetrunLoss) == STATS_DEBUG_AmpStsRetrunLoss) ? STATS_DEBUG_AmpStsRetrunLoss : FALSE, "AmpStsRetrunLoss Lte26_20M_10M_M");
	}


	if((BitRead(g_IRoSts->SfpInsertExt0, 7) == 0) && (BitRead(g_IRoSts->SfpInsertExt0, 6) == 0))		
	{
		//DelayMeasureRo
		CumulativeAvgFunc(VALUE_TYPE_INT8U_2BYTE,    &g_IRoSts->DelayMeasureRo.Ext0_iRo								, &g_CurrStatsSts->DelayMeasureRo.Ext0_iRo.AvgVal, 
													 &g_CurrStatsSts->DelayMeasureRo.Ext0_iRo.MaxVal				, &g_CurrStatsSts->DelayMeasureRo.Ext0_iRo.MinVal,
												     &g_SysSts->StatCalAvgVal[StatCalAvgCnt++]         				, (StatsDebugCheck(STATS_DEBUG_DelayMeasureRo) == STATS_DEBUG_DelayMeasureRo) ? STATS_DEBUG_DelayMeasureRo : FALSE, "DelayMeasureRo Ext0_iRo");

		CumulativeAvgFunc(VALUE_TYPE_INT8U_2BYTE,    &g_IRoSts->DelayMeasureRo.Reserved								, &g_CurrStatsSts->DelayMeasureRo.Reserved.AvgVal, 
													 &g_CurrStatsSts->DelayMeasureRo.Reserved.MaxVal				, &g_CurrStatsSts->DelayMeasureRo.Reserved.MinVal,
												     &g_SysSts->StatCalAvgVal[StatCalAvgCnt++]         				, (StatsDebugCheck(STATS_DEBUG_DelayMeasureRo) == STATS_DEBUG_DelayMeasureRo) ? STATS_DEBUG_DelayMeasureRo : FALSE, "DelayMeasureRo Reserved");
	}

	//Rvs0DigInPwr 
	if (g_IRoSts->WcdmaUse == _USE)
		CumulativeAvgFunc(VALUE_TYPE_INT8S_2BYTE,    &g_IRoSts->Rvs0DigInPwr.Wcdma									, &g_CurrStatsSts->Rvs0DigInPwr.Wcdma.AvgVal, 
													 &g_CurrStatsSts->Rvs0DigInPwr.Wcdma.MaxVal						, &g_CurrStatsSts->Rvs0DigInPwr.Wcdma.MinVal,
												     &g_SysSts->StatCalAvgVal[StatCalAvgCnt++]         				, (StatsDebugCheck(STATS_DEBUG_RvsDigInPwr) == STATS_DEBUG_RvsDigInPwr) ? STATS_DEBUG_RvsDigInPwr : FALSE, "Rvs0DigInPwr Wcdma_S");
	if (g_IRoSts->Lte21SisoUse == _USE) 
		CumulativeAvgFunc(VALUE_TYPE_INT8S_2BYTE,    &g_IRoSts->Rvs0DigInPwr.Lte21									, &g_CurrStatsSts->Rvs0DigInPwr.Lte21.AvgVal, 
													 &g_CurrStatsSts->Rvs0DigInPwr.Lte21.MaxVal						, &g_CurrStatsSts->Rvs0DigInPwr.Lte21.MinVal,
												     &g_SysSts->StatCalAvgVal[StatCalAvgCnt++]         				, (StatsDebugCheck(STATS_DEBUG_RvsDigInPwr) == STATS_DEBUG_RvsDigInPwr) ? STATS_DEBUG_RvsDigInPwr : FALSE, "Rvs0DigInPwr Lte21_S");
	if (g_IRoSts->CdmaUse == _USE)
		CumulativeAvgFunc(VALUE_TYPE_INT8S_2BYTE,    &g_IRoSts->Rvs0DigInPwr.Cdma									, &g_CurrStatsSts->Rvs0DigInPwr.Cdma.AvgVal, 
													 &g_CurrStatsSts->Rvs0DigInPwr.Cdma.MaxVal						, &g_CurrStatsSts->Rvs0DigInPwr.Cdma.MinVal,
												     &g_SysSts->StatCalAvgVal[StatCalAvgCnt++]         				, (StatsDebugCheck(STATS_DEBUG_RvsDigInPwr) == STATS_DEBUG_RvsDigInPwr) ? STATS_DEBUG_RvsDigInPwr : FALSE, "Rvs0DigInPwr Cdma_S");
	if (g_IRoSts->Lte08SisoUse == _USE)
		CumulativeAvgFunc(VALUE_TYPE_INT8S_2BYTE,    &g_IRoSts->Rvs0DigInPwr.Lte08									, &g_CurrStatsSts->Rvs0DigInPwr.Lte08.AvgVal, 
													 &g_CurrStatsSts->Rvs0DigInPwr.Lte08.MaxVal						, &g_CurrStatsSts->Rvs0DigInPwr.Lte08.MinVal,
												     &g_SysSts->StatCalAvgVal[StatCalAvgCnt++]         				, (StatsDebugCheck(STATS_DEBUG_RvsDigInPwr) == STATS_DEBUG_RvsDigInPwr) ? STATS_DEBUG_RvsDigInPwr : FALSE, "Rvs0DigInPwr Lte08_S");
	if (g_IRoSts->Lte18SisoUse == _USE)
		CumulativeAvgFunc(VALUE_TYPE_INT8S_2BYTE,    &g_IRoSts->Rvs0DigInPwr.Lte18									, &g_CurrStatsSts->Rvs0DigInPwr.Lte18.AvgVal, 
													 &g_CurrStatsSts->Rvs0DigInPwr.Lte18.MaxVal						, &g_CurrStatsSts->Rvs0DigInPwr.Lte18.MinVal,
												     &g_SysSts->StatCalAvgVal[StatCalAvgCnt++]         				, (StatsDebugCheck(STATS_DEBUG_RvsDigInPwr) == STATS_DEBUG_RvsDigInPwr) ? STATS_DEBUG_RvsDigInPwr : FALSE, "Rvs0DigInPwr Lte18_S");
	if (g_IRoSts->Lte26SisoUse == _USE)
		CumulativeAvgFunc(VALUE_TYPE_INT8S_2BYTE,    &g_IRoSts->Rvs0DigInPwr.Lte26_20M								, &g_CurrStatsSts->Rvs0DigInPwr.Lte26_20M.AvgVal, 
													 &g_CurrStatsSts->Rvs0DigInPwr.Lte26_20M.MaxVal					, &g_CurrStatsSts->Rvs0DigInPwr.Lte26_20M.MinVal,
												     &g_SysSts->StatCalAvgVal[StatCalAvgCnt++]         				, (StatsDebugCheck(STATS_DEBUG_RvsDigInPwr) == STATS_DEBUG_RvsDigInPwr) ? STATS_DEBUG_RvsDigInPwr : FALSE, "Rvs0DigInPwr Lte26_20M_S");
	if (g_IRoSts->Lte26SisoUse == _USE)
		CumulativeAvgFunc(VALUE_TYPE_INT8S_2BYTE,    &g_IRoSts->Rvs0DigInPwr.Lte26_10M								, &g_CurrStatsSts->Rvs0DigInPwr.Lte26_10M.AvgVal, 
													 &g_CurrStatsSts->Rvs0DigInPwr.Lte26_10M.MaxVal					, &g_CurrStatsSts->Rvs0DigInPwr.Lte26_10M.MinVal,
												     &g_SysSts->StatCalAvgVal[StatCalAvgCnt++]         				, (StatsDebugCheck(STATS_DEBUG_RvsDigInPwr) == STATS_DEBUG_RvsDigInPwr) ? STATS_DEBUG_RvsDigInPwr : FALSE, "Rvs0DigInPwr Lte26_10M_S");
	//Rvs1DigInPwr 
	if (g_IRoSts->WcdmaUse == _USE)
		CumulativeAvgFunc(VALUE_TYPE_INT8S_2BYTE,    &g_IRoSts->Rvs1DigInPwr.Wcdma									, &g_CurrStatsSts->Rvs1DigInPwr.Wcdma.AvgVal, 
													 &g_CurrStatsSts->Rvs1DigInPwr.Wcdma.MaxVal						, &g_CurrStatsSts->Rvs1DigInPwr.Wcdma.MinVal,
												     &g_SysSts->StatCalAvgVal[StatCalAvgCnt++]         				, (StatsDebugCheck(STATS_DEBUG_RvsDigInPwr) == STATS_DEBUG_RvsDigInPwr) ? STATS_DEBUG_RvsDigInPwr : FALSE, "Rvs1DigInPwr Wcdma_M");
	if (g_IRoSts->CdmaUse == _USE)	//2018-11-16
		CumulativeAvgFunc(VALUE_TYPE_INT8S_2BYTE,    &g_IRoSts->Rvs1DigInPwr.Cdma									, &g_CurrStatsSts->Rvs1DigInPwr.Cdma.AvgVal, 
													 &g_CurrStatsSts->Rvs1DigInPwr.Cdma.MaxVal						, &g_CurrStatsSts->Rvs1DigInPwr.Cdma.MinVal,
												     &g_SysSts->StatCalAvgVal[StatCalAvgCnt++]         				, (StatsDebugCheck(STATS_DEBUG_RvsDigInPwr) == STATS_DEBUG_RvsDigInPwr) ? STATS_DEBUG_RvsDigInPwr : FALSE, "Rvs1DigInPwr Cdma_M");
	if (g_IRoSts->Lte21MimoUse == _USE) 
		CumulativeAvgFunc(VALUE_TYPE_INT8S_2BYTE,    &g_IRoSts->Rvs1DigInPwr.Lte21									, &g_CurrStatsSts->Rvs1DigInPwr.Lte21.AvgVal, 
													 &g_CurrStatsSts->Rvs1DigInPwr.Lte21.MaxVal						, &g_CurrStatsSts->Rvs1DigInPwr.Lte21.MinVal,
												     &g_SysSts->StatCalAvgVal[StatCalAvgCnt++]         				, (StatsDebugCheck(STATS_DEBUG_RvsDigInPwr) == STATS_DEBUG_RvsDigInPwr) ? STATS_DEBUG_RvsDigInPwr : FALSE, "Rvs1DigInPwr Lte21_M");
	if (g_IRoSts->Lte08MimoUse == _USE)
		CumulativeAvgFunc(VALUE_TYPE_INT8S_2BYTE,    &g_IRoSts->Rvs1DigInPwr.Lte08									, &g_CurrStatsSts->Rvs1DigInPwr.Lte08.AvgVal, 
													 &g_CurrStatsSts->Rvs1DigInPwr.Lte08.MaxVal						, &g_CurrStatsSts->Rvs1DigInPwr.Lte08.MinVal,
												     &g_SysSts->StatCalAvgVal[StatCalAvgCnt++]         				, (StatsDebugCheck(STATS_DEBUG_RvsDigInPwr) == STATS_DEBUG_RvsDigInPwr) ? STATS_DEBUG_RvsDigInPwr : FALSE, "Rvs1DigInPwr Lte08_M");
	if (g_IRoSts->Lte18MimoUse == _USE)
		CumulativeAvgFunc(VALUE_TYPE_INT8S_2BYTE,    &g_IRoSts->Rvs1DigInPwr.Lte18									, &g_CurrStatsSts->Rvs1DigInPwr.Lte18.AvgVal, 
													 &g_CurrStatsSts->Rvs1DigInPwr.Lte18.MaxVal						, &g_CurrStatsSts->Rvs1DigInPwr.Lte18.MinVal,
												     &g_SysSts->StatCalAvgVal[StatCalAvgCnt++]         				, (StatsDebugCheck(STATS_DEBUG_RvsDigInPwr) == STATS_DEBUG_RvsDigInPwr) ? STATS_DEBUG_RvsDigInPwr : FALSE, "Rvs1DigInPwr Lte18_M");
	if (g_IRoSts->Lte26MimoUse == _USE)
		CumulativeAvgFunc(VALUE_TYPE_INT8S_2BYTE,    &g_IRoSts->Rvs1DigInPwr.Lte26_20M								, &g_CurrStatsSts->Rvs1DigInPwr.Lte26_20M.AvgVal, 
													 &g_CurrStatsSts->Rvs1DigInPwr.Lte26_20M.MaxVal					, &g_CurrStatsSts->Rvs1DigInPwr.Lte26_20M.MinVal,
												     &g_SysSts->StatCalAvgVal[StatCalAvgCnt++]         				, (StatsDebugCheck(STATS_DEBUG_RvsDigInPwr) == STATS_DEBUG_RvsDigInPwr) ? STATS_DEBUG_RvsDigInPwr : FALSE, "Rvs1DigInPwr Lte26_20M_M");
	if (g_IRoSts->Lte26MimoUse == _USE)
		CumulativeAvgFunc(VALUE_TYPE_INT8S_2BYTE,    &g_IRoSts->Rvs1DigInPwr.Lte26_10M								, &g_CurrStatsSts->Rvs1DigInPwr.Lte26_10M.AvgVal, 
													 &g_CurrStatsSts->Rvs1DigInPwr.Lte26_10M.MaxVal					, &g_CurrStatsSts->Rvs1DigInPwr.Lte26_10M.MinVal,
												     &g_SysSts->StatCalAvgVal[StatCalAvgCnt++]         				, (StatsDebugCheck(STATS_DEBUG_RvsDigInPwr) == STATS_DEBUG_RvsDigInPwr) ? STATS_DEBUG_RvsDigInPwr : FALSE, "Rvs1DigInPwr Lte26_10M_M");


#if 1	//2018-05-29 2018 PNCR		//2017-11-29
	//Aid_HardClippingCnt 
	CumulativeAvgFunc(VALUE_TYPE_INT16U,    	 &g_IRoSts->HardClippingCnt.WLte21_S								, &g_CurrStatsSts->HardClippingCnt.WLte21_S.AvgVal, 
												 &g_CurrStatsSts->HardClippingCnt.WLte21_S.MaxVal					, &g_CurrStatsSts->HardClippingCnt.WLte21_S.MinVal,
											     &g_SysSts->StatCalAvgVal[StatCalAvgCnt++]         					, (StatsDebugCheck(STATS_DEBUG_CurrentTemp) == STATS_DEBUG_CurrentTemp) ? STATS_DEBUG_CurrentTemp : FALSE, "HardClippingCnt WLte21_S");

	CumulativeAvgFunc(VALUE_TYPE_INT16U,    	 &g_IRoSts->HardClippingCnt._2G_Lte08_S								, &g_CurrStatsSts->HardClippingCnt._2G_Lte08_S.AvgVal, 
												 &g_CurrStatsSts->HardClippingCnt._2G_Lte08_S.MaxVal				, &g_CurrStatsSts->HardClippingCnt._2G_Lte08_S.MinVal,
											     &g_SysSts->StatCalAvgVal[StatCalAvgCnt++]         					, (StatsDebugCheck(STATS_DEBUG_CurrentTemp) == STATS_DEBUG_CurrentTemp) ? STATS_DEBUG_CurrentTemp : FALSE, "HardClippingCnt _2G_Lte08_S");

	CumulativeAvgFunc(VALUE_TYPE_INT16U,    	 &g_IRoSts->HardClippingCnt.Lte18_S									, &g_CurrStatsSts->HardClippingCnt.Lte18_S.AvgVal, 
												 &g_CurrStatsSts->HardClippingCnt.Lte18_S.MaxVal					, &g_CurrStatsSts->HardClippingCnt.Lte18_S.MinVal,
											     &g_SysSts->StatCalAvgVal[StatCalAvgCnt++]         					, (StatsDebugCheck(STATS_DEBUG_CurrentTemp) == STATS_DEBUG_CurrentTemp) ? STATS_DEBUG_CurrentTemp : FALSE, "HardClippingCnt Lte18_S");

	CumulativeAvgFunc(VALUE_TYPE_INT16U,    	 &g_IRoSts->HardClippingCnt.Lte26_20M_10M_S							, &g_CurrStatsSts->HardClippingCnt.Lte26_20M_10M_S.AvgVal, 
												 &g_CurrStatsSts->HardClippingCnt.Lte26_20M_10M_S.MaxVal			, &g_CurrStatsSts->HardClippingCnt.Lte26_20M_10M_S.MinVal,
											     &g_SysSts->StatCalAvgVal[StatCalAvgCnt++]         					, (StatsDebugCheck(STATS_DEBUG_CurrentTemp) == STATS_DEBUG_CurrentTemp) ? STATS_DEBUG_CurrentTemp : FALSE, "HardClippingCnt Lte26_20M_10M_S");

	CumulativeAvgFunc(VALUE_TYPE_INT16U,   		 &g_IRoSts->HardClippingCnt.WLte21_M								, &g_CurrStatsSts->HardClippingCnt.WLte21_M.AvgVal, 
												 &g_CurrStatsSts->HardClippingCnt.WLte21_M.MaxVal					, &g_CurrStatsSts->HardClippingCnt.WLte21_M.MinVal,
											     &g_SysSts->StatCalAvgVal[StatCalAvgCnt++]         					, (StatsDebugCheck(STATS_DEBUG_CurrentTemp) == STATS_DEBUG_CurrentTemp) ? STATS_DEBUG_CurrentTemp : FALSE, "HardClippingCnt WLte21_M");

	CumulativeAvgFunc(VALUE_TYPE_INT16U,    	 &g_IRoSts->HardClippingCnt.Lte08_M									, &g_CurrStatsSts->HardClippingCnt.Lte08_M.AvgVal, 
												 &g_CurrStatsSts->HardClippingCnt.Lte08_M.MaxVal					, &g_CurrStatsSts->HardClippingCnt.Lte08_M.MinVal,
											     &g_SysSts->StatCalAvgVal[StatCalAvgCnt++]         					, (StatsDebugCheck(STATS_DEBUG_CurrentTemp) == STATS_DEBUG_CurrentTemp) ? STATS_DEBUG_CurrentTemp : FALSE, "HardClippingCnt Lte08_M");

	CumulativeAvgFunc(VALUE_TYPE_INT16U,    	 &g_IRoSts->HardClippingCnt.Lte18_M									, &g_CurrStatsSts->HardClippingCnt.Lte18_M.AvgVal, 
												 &g_CurrStatsSts->HardClippingCnt.Lte18_M.MaxVal					, &g_CurrStatsSts->HardClippingCnt.Lte18_M.MinVal,
											     &g_SysSts->StatCalAvgVal[StatCalAvgCnt++]         					, (StatsDebugCheck(STATS_DEBUG_CurrentTemp) == STATS_DEBUG_CurrentTemp) ? STATS_DEBUG_CurrentTemp : FALSE, "HardClippingCnt Lte18_M");

	CumulativeAvgFunc(VALUE_TYPE_INT16U,    	 &g_IRoSts->HardClippingCnt.Lte26_20M_10M_M							, &g_CurrStatsSts->HardClippingCnt.Lte26_20M_10M_M.AvgVal, 
												 &g_CurrStatsSts->HardClippingCnt.Lte26_20M_10M_M.MaxVal			, &g_CurrStatsSts->HardClippingCnt.Lte26_20M_10M_M.MinVal,
											     &g_SysSts->StatCalAvgVal[StatCalAvgCnt++]         					, (StatsDebugCheck(STATS_DEBUG_CurrentTemp) == STATS_DEBUG_CurrentTemp) ? STATS_DEBUG_CurrentTemp : FALSE, "HardClippingCnt Lte26_20M_10M_M");
	//Aid_LofCnt 
	CumulativeAvgFunc(VALUE_TYPE_INT16U,   	 	 &g_IRoSts->LofCnt                           						, &g_CurrStatsSts->LofCnt.Data.AvgVal, 
												 &g_CurrStatsSts->LofCnt.Data.MaxVal								, &g_CurrStatsSts->LofCnt.Data.MinVal,
											     &g_SysSts->StatCalAvgVal[StatCalAvgCnt++]         					, (StatsDebugCheck(STATS_DEBUG_CurrentTemp) == STATS_DEBUG_CurrentTemp) ? STATS_DEBUG_CurrentTemp : FALSE, "LofCnt");
	//Aid_LofCnt_M 
	CumulativeAvgFunc(VALUE_TYPE_INT16U,    	 &g_IRoSts->LofCnt_M                           						, &g_CurrStatsSts->LofCnt_M.Data.AvgVal, 
												 &g_CurrStatsSts->LofCnt_M.Data.MaxVal								, &g_CurrStatsSts->LofCnt_M.Data.MinVal,
											     &g_SysSts->StatCalAvgVal[StatCalAvgCnt++]         					, (StatsDebugCheck(STATS_DEBUG_CurrentTemp) == STATS_DEBUG_CurrentTemp) ? STATS_DEBUG_CurrentTemp : FALSE, "LofCnt_M");

#endif /* NEVER */


#if 1 	//2018-11-05
	//Aid_Fwd0DigInPwr
	CumulativeAvgFunc(VALUE_TYPE_INT8S_1BYTE,    &g_IRoSts->Fwd0DigInPwr.Wcdma							, &g_CurrStatsSts->Fwd0DigInPwr.Wcdma.AvgVal, 
												 &g_CurrStatsSts->Fwd0DigInPwr.Wcdma.MaxVal				, &g_CurrStatsSts->Fwd0DigInPwr.Wcdma.MinVal,
											     &g_SysSts->StatCalAvgVal[StatCalAvgCnt++]         		, (StatsDebugCheck(STATS_DEBUG_PsuTemp) == STATS_DEBUG_PsuTemp) ? STATS_DEBUG_PsuTemp : FALSE, "Fwd0DigInPwr Wcdma");
	CumulativeAvgFunc(VALUE_TYPE_INT8S_1BYTE,    &g_IRoSts->Fwd0DigInPwr.Cdma							, &g_CurrStatsSts->Fwd0DigInPwr.Cdma.AvgVal, 
												 &g_CurrStatsSts->Fwd0DigInPwr.Cdma.MaxVal				, &g_CurrStatsSts->Fwd0DigInPwr.Cdma.MinVal,
											     &g_SysSts->StatCalAvgVal[StatCalAvgCnt++]         		, (StatsDebugCheck(STATS_DEBUG_PsuTemp) == STATS_DEBUG_PsuTemp) ? STATS_DEBUG_PsuTemp : FALSE, "Fwd0DigInPwr Cdma");
	CumulativeAvgFunc(VALUE_TYPE_INT8S_1BYTE,    &g_IRoSts->Fwd0DigInPwr.Lte08							, &g_CurrStatsSts->Fwd0DigInPwr.Lte08.AvgVal, 
												 &g_CurrStatsSts->Fwd0DigInPwr.Lte08.MaxVal				, &g_CurrStatsSts->Fwd0DigInPwr.Lte08.MinVal,
											     &g_SysSts->StatCalAvgVal[StatCalAvgCnt++]         		, (StatsDebugCheck(STATS_DEBUG_PsuTemp) == STATS_DEBUG_PsuTemp) ? STATS_DEBUG_PsuTemp : FALSE, "Fwd0DigInPwr Lte08");
	CumulativeAvgFunc(VALUE_TYPE_INT8S_1BYTE,    &g_IRoSts->Fwd0DigInPwr.Lte18							, &g_CurrStatsSts->Fwd0DigInPwr.Lte18.AvgVal, 
												 &g_CurrStatsSts->Fwd0DigInPwr.Lte18.MaxVal				, &g_CurrStatsSts->Fwd0DigInPwr.Lte18.MinVal,
											     &g_SysSts->StatCalAvgVal[StatCalAvgCnt++]         		, (StatsDebugCheck(STATS_DEBUG_PsuTemp) == STATS_DEBUG_PsuTemp) ? STATS_DEBUG_PsuTemp : FALSE, "Fwd0DigInPwr Lte18");
	CumulativeAvgFunc(VALUE_TYPE_INT8S_1BYTE,    &g_IRoSts->Fwd0DigInPwr.Lte21							, &g_CurrStatsSts->Fwd0DigInPwr.Lte21.AvgVal, 
												 &g_CurrStatsSts->Fwd0DigInPwr.Lte21.MaxVal				, &g_CurrStatsSts->Fwd0DigInPwr.Lte21.MinVal,
											     &g_SysSts->StatCalAvgVal[StatCalAvgCnt++]         		, (StatsDebugCheck(STATS_DEBUG_PsuTemp) == STATS_DEBUG_PsuTemp) ? STATS_DEBUG_PsuTemp : FALSE, "Fwd0DigInPwr Lte21");
	CumulativeAvgFunc(VALUE_TYPE_INT8S_1BYTE,    &g_IRoSts->Fwd0DigInPwr.Lte26_20M						, &g_CurrStatsSts->Fwd0DigInPwr.Lte26_20M.AvgVal, 
												 &g_CurrStatsSts->Fwd0DigInPwr.Lte26_20M.MaxVal			, &g_CurrStatsSts->Fwd0DigInPwr.Lte26_20M.MinVal,
											     &g_SysSts->StatCalAvgVal[StatCalAvgCnt++]         		, (StatsDebugCheck(STATS_DEBUG_PsuTemp) == STATS_DEBUG_PsuTemp) ? STATS_DEBUG_PsuTemp : FALSE, "Fwd0DigInPwr Lte26_20M");
	CumulativeAvgFunc(VALUE_TYPE_INT8S_1BYTE,    &g_IRoSts->Fwd0DigInPwr.Lte26_10M						, &g_CurrStatsSts->Fwd0DigInPwr.Lte26_10M.AvgVal, 
												 &g_CurrStatsSts->Fwd0DigInPwr.Lte26_10M.MaxVal			, &g_CurrStatsSts->Fwd0DigInPwr.Lte26_10M.MinVal,
											     &g_SysSts->StatCalAvgVal[StatCalAvgCnt++]         		, (StatsDebugCheck(STATS_DEBUG_PsuTemp) == STATS_DEBUG_PsuTemp) ? STATS_DEBUG_PsuTemp : FALSE, "Fwd0DigInPwr Lte26_10M");
	//Aid_Fwd1DigInPwr
	CumulativeAvgFunc(VALUE_TYPE_INT8S_1BYTE,    &g_IRoSts->Fwd1DigInPwr.Wcdma							, &g_CurrStatsSts->Fwd1DigInPwr.Wcdma.AvgVal, 
												 &g_CurrStatsSts->Fwd1DigInPwr.Wcdma.MaxVal				, &g_CurrStatsSts->Fwd1DigInPwr.Wcdma.MinVal,
											     &g_SysSts->StatCalAvgVal[StatCalAvgCnt++]         		, (StatsDebugCheck(STATS_DEBUG_PsuTemp) == STATS_DEBUG_PsuTemp) ? STATS_DEBUG_PsuTemp : FALSE, "Fwd1DigInPwr Wcdma");
	CumulativeAvgFunc(VALUE_TYPE_INT8S_1BYTE,    &g_IRoSts->Fwd1DigInPwr.Cdma							, &g_CurrStatsSts->Fwd1DigInPwr.Cdma.AvgVal, 
												 &g_CurrStatsSts->Fwd1DigInPwr.Cdma.MaxVal				, &g_CurrStatsSts->Fwd1DigInPwr.Cdma.MinVal,
											     &g_SysSts->StatCalAvgVal[StatCalAvgCnt++]         		, (StatsDebugCheck(STATS_DEBUG_PsuTemp) == STATS_DEBUG_PsuTemp) ? STATS_DEBUG_PsuTemp : FALSE, "Fwd1DigInPwr Cdma");
	CumulativeAvgFunc(VALUE_TYPE_INT8S_1BYTE,    &g_IRoSts->Fwd1DigInPwr.Lte08							, &g_CurrStatsSts->Fwd1DigInPwr.Lte08.AvgVal, 
												 &g_CurrStatsSts->Fwd1DigInPwr.Lte08.MaxVal				, &g_CurrStatsSts->Fwd1DigInPwr.Lte08.MinVal,
											     &g_SysSts->StatCalAvgVal[StatCalAvgCnt++]         		, (StatsDebugCheck(STATS_DEBUG_PsuTemp) == STATS_DEBUG_PsuTemp) ? STATS_DEBUG_PsuTemp : FALSE, "Fwd1DigInPwr Lte08");
	CumulativeAvgFunc(VALUE_TYPE_INT8S_1BYTE,    &g_IRoSts->Fwd1DigInPwr.Lte18							, &g_CurrStatsSts->Fwd1DigInPwr.Lte18.AvgVal, 
												 &g_CurrStatsSts->Fwd1DigInPwr.Lte18.MaxVal				, &g_CurrStatsSts->Fwd1DigInPwr.Lte18.MinVal,
											     &g_SysSts->StatCalAvgVal[StatCalAvgCnt++]         		, (StatsDebugCheck(STATS_DEBUG_PsuTemp) == STATS_DEBUG_PsuTemp) ? STATS_DEBUG_PsuTemp : FALSE, "Fwd1DigInPwr Lte18");
	CumulativeAvgFunc(VALUE_TYPE_INT8S_1BYTE,    &g_IRoSts->Fwd1DigInPwr.Lte21							, &g_CurrStatsSts->Fwd1DigInPwr.Lte21.AvgVal, 
												 &g_CurrStatsSts->Fwd1DigInPwr.Lte21.MaxVal				, &g_CurrStatsSts->Fwd1DigInPwr.Lte21.MinVal,
											     &g_SysSts->StatCalAvgVal[StatCalAvgCnt++]         		, (StatsDebugCheck(STATS_DEBUG_PsuTemp) == STATS_DEBUG_PsuTemp) ? STATS_DEBUG_PsuTemp : FALSE, "Fwd1DigInPwr Lte21");
	CumulativeAvgFunc(VALUE_TYPE_INT8S_1BYTE,    &g_IRoSts->Fwd1DigInPwr.Lte26_20M						, &g_CurrStatsSts->Fwd1DigInPwr.Lte26_20M.AvgVal, 
												 &g_CurrStatsSts->Fwd1DigInPwr.Lte26_20M.MaxVal			, &g_CurrStatsSts->Fwd1DigInPwr.Lte26_20M.MinVal,
											     &g_SysSts->StatCalAvgVal[StatCalAvgCnt++]         		, (StatsDebugCheck(STATS_DEBUG_PsuTemp) == STATS_DEBUG_PsuTemp) ? STATS_DEBUG_PsuTemp : FALSE, "Fwd1DigInPwr Lte26_20M");
	CumulativeAvgFunc(VALUE_TYPE_INT8S_1BYTE,    &g_IRoSts->Fwd1DigInPwr.Lte26_10M						, &g_CurrStatsSts->Fwd1DigInPwr.Lte26_10M.AvgVal, 
												 &g_CurrStatsSts->Fwd1DigInPwr.Lte26_10M.MaxVal			, &g_CurrStatsSts->Fwd1DigInPwr.Lte26_10M.MinVal,
											     &g_SysSts->StatCalAvgVal[StatCalAvgCnt++]         		, (StatsDebugCheck(STATS_DEBUG_PsuTemp) == STATS_DEBUG_PsuTemp) ? STATS_DEBUG_PsuTemp : FALSE, "Fwd1DigInPwr Lte26_10M");

#endif

//	AmpOffContinuCntStatsUpdate_Msm();	//2021-09-24:10-27					
//	AmpOffContinuCntStatsUpdate_Asm();	//2021-09-24:10-27					
//	AmpOffContinuCntStatsUpdate_Csm();	//2021-09-24:10-27					

	AmpOffContinuCntStatsUpdate_Msm();		//2025 pncr 25-12-03
	AmpOffContinuCntStatsUpdate_Asm();		//2025 pncr 25-12-03
	AmpOffContinuCntStatsUpdate_Csm();		//2025 pncr 25-12-03

#ifdef NEVER




	ST_StatsRvsDigInPwr    	Rvs0DigInPwr;				// 0xAC4F		//정수부 : Signed Char, 소수부 : Signed Char,					
	ST_StatsRvsDigInPwr    	Rvs1DigInPwr;				// 0xAC50		//정수부 : Signed Char, 소수부 : Signed Char,					




	//Aid_DelayMeasureVal
	CumulativeAvgFunc(VALUE_TYPE_INT16U,   		 &g_IRoSts->DelayMeasureVal[0]								, &g_CurrStatsSts->DelayMeasureVal.Emhs.AvgVal, 
												 &g_CurrStatsSts->DelayMeasureVal.Emhs.MaxVal					, &g_CurrStatsSts->DelayMeasureVal.Emhs.MinVal,
											     &g_SysSts->StatCalAvgVal[StatCalAvgCnt++]         				, (StatsDebugCheck(STATS_DEBUG_DelayMeasureVal) == STATS_DEBUG_DelayMeasureVal) ? STATS_DEBUG_DelayMeasureVal : FALSE, "DelayMeasureVal Emhs");
	CumulativeAvgFunc(VALUE_TYPE_INT16U,   		 &g_IRoSts->DelayMeasureVal[2]								, &g_CurrStatsSts->DelayMeasureVal.Mhs.AvgVal, 
												 &g_CurrStatsSts->DelayMeasureVal.Mhs.MaxVal					, &g_CurrStatsSts->DelayMeasureVal.Mhs.MinVal,
											     &g_SysSts->StatCalAvgVal[StatCalAvgCnt++]         				, (StatsDebugCheck(STATS_DEBUG_DelayMeasureVal) == STATS_DEBUG_DelayMeasureVal) ? STATS_DEBUG_DelayMeasureVal : FALSE, "DelayMeasureVal Mhs");
	CumulativeAvgFunc(VALUE_TYPE_INT16U,   		 &g_IRoSts->DelayMeasureVal[4]								, &g_CurrStatsSts->DelayMeasureVal.Shs.AvgVal, 
												 &g_CurrStatsSts->DelayMeasureVal.Shs.MaxVal					, &g_CurrStatsSts->DelayMeasureVal.Shs.MinVal,
											     &g_SysSts->StatCalAvgVal[StatCalAvgCnt++]         				, (StatsDebugCheck(STATS_DEBUG_DelayMeasureVal) == STATS_DEBUG_DelayMeasureVal) ? STATS_DEBUG_DelayMeasureVal : FALSE, "DelayMeasureVal Shs");





	//2015-09-21
	//Aid_AmpFeedBackAtt
	if (g_IRoSts->Lte21SisoUse == _USE)
	{
		CumulativeAvgFunc(VALUE_TYPE_INT8S_1BYTE,    &g_IRoSts->AmpFeedBackAtt									, &g_CurrStatsSts->AmpFeedBackAtt.WLte21_S.AvgVal, 
													 &g_CurrStatsSts->AmpFeedBackAtt.WLte21_S.MaxVal				, &g_CurrStatsSts->AmpFeedBackAtt.WLte21_S.MinVal,
												     &g_SysSts->StatCalAvgVal[StatCalAvgCnt++]         				, (StatsDebugCheck(STATS_DEBUG_AmpFeedBackAtt) == STATS_DEBUG_AmpFeedBackAtt) ? STATS_DEBUG_AmpFeedBackAtt : FALSE, "AmpFeedBackAtt WLte21_S");
	}
	if (g_IRoSts->Lte21MimoUse == _USE)
	{
		CumulativeAvgFunc(VALUE_TYPE_INT8S_1BYTE,    &g_IRoSts->AmpFeedBackAtt									, &g_CurrStatsSts->AmpFeedBackAtt.WLte21_M.AvgVal, 
													 &g_CurrStatsSts->AmpFeedBackAtt.WLte21_M.MaxVal				, &g_CurrStatsSts->AmpFeedBackAtt.WLte21_M.MinVal,
												     &g_SysSts->StatCalAvgVal[StatCalAvgCnt++]         				, (StatsDebugCheck(STATS_DEBUG_AmpFeedBackAtt) == STATS_DEBUG_AmpFeedBackAtt) ? STATS_DEBUG_AmpFeedBackAtt : FALSE, "AmpFeedBackAtt WLte21_M");
	}
	if (g_IRoSts->Lte4thSisoUse == _USE)
	{
		CumulativeAvgFunc(VALUE_TYPE_INT8S_1BYTE,    &g_IRoSts->AmpFeedBackAtt									, &g_CurrStatsSts->AmpFeedBackAtt.Lte4th_S.AvgVal, 
													 &g_CurrStatsSts->AmpFeedBackAtt.Lte4th_S.MaxVal				, &g_CurrStatsSts->AmpFeedBackAtt.Lte4th_S.MinVal,
												     &g_SysSts->StatCalAvgVal[StatCalAvgCnt++]         				, (StatsDebugCheck(STATS_DEBUG_AmpFeedBackAtt) == STATS_DEBUG_AmpFeedBackAtt) ? STATS_DEBUG_AmpFeedBackAtt : FALSE, "AmpFeedBackAtt Lte4th_S");
	}
	if (g_IRoSts->Lte4thMimoUse == _USE)
	{
		CumulativeAvgFunc(VALUE_TYPE_INT8S_1BYTE,    &g_IRoSts->AmpFeedBackAtt									, &g_CurrStatsSts->AmpFeedBackAtt.Lte4th_M.AvgVal, 
													 &g_CurrStatsSts->AmpFeedBackAtt.Lte4th_M.MaxVal				, &g_CurrStatsSts->AmpFeedBackAtt.Lte4th_M.MinVal,
												     &g_SysSts->StatCalAvgVal[StatCalAvgCnt++]         				, (StatsDebugCheck(STATS_DEBUG_AmpFeedBackAtt) == STATS_DEBUG_AmpFeedBackAtt) ? STATS_DEBUG_AmpFeedBackAtt : FALSE, "AmpFeedBackAtt Lte4th_M");	
	}
	

	//Aid_AmpFeedBackAttOffset
	if (g_IRoSts->Lte21SisoUse == _USE)
	{
		CumulativeAvgFunc(VALUE_TYPE_INT8S_1BYTE,    &g_IRoSts->AmpFeedBackAttOffset							, &g_CurrStatsSts->AmpFeedBackAttOffset.WLte21_S.AvgVal, 
													 &g_CurrStatsSts->AmpFeedBackAttOffset.WLte21_S.MaxVal			, &g_CurrStatsSts->AmpFeedBackAttOffset.WLte21_S.MinVal,
												     &g_SysSts->StatCalAvgVal[StatCalAvgCnt++]         				, (StatsDebugCheck(STATS_DEBUG_AmpFeedBackAttOffset) == STATS_DEBUG_AmpFeedBackAttOffset) ? STATS_DEBUG_AmpFeedBackAttOffset : FALSE, "AmpFeedBackAttOffset WLte21_S");
	}
	if (g_IRoSts->Lte21MimoUse == _USE)
	{
		CumulativeAvgFunc(VALUE_TYPE_INT8S_1BYTE,    &g_IRoSts->AmpFeedBackAttOffset							, &g_CurrStatsSts->AmpFeedBackAttOffset.WLte21_M.AvgVal, 
													 &g_CurrStatsSts->AmpFeedBackAttOffset.WLte21_M.MaxVal			, &g_CurrStatsSts->AmpFeedBackAttOffset.WLte21_M.MinVal,
												     &g_SysSts->StatCalAvgVal[StatCalAvgCnt++]         				, (StatsDebugCheck(STATS_DEBUG_AmpFeedBackAttOffset) == STATS_DEBUG_AmpFeedBackAttOffset) ? STATS_DEBUG_AmpFeedBackAttOffset : FALSE, "AmpFeedBackAttOffset WLte21_M");
	}
	if (g_IRoSts->Lte4thSisoUse == _USE)
	{
		CumulativeAvgFunc(VALUE_TYPE_INT8S_1BYTE,    &g_IRoSts->AmpFeedBackAttOffset							, &g_CurrStatsSts->AmpFeedBackAttOffset.Lte4th_S.AvgVal, 
													 &g_CurrStatsSts->AmpFeedBackAttOffset.Lte4th_S.MaxVal			, &g_CurrStatsSts->AmpFeedBackAttOffset.Lte4th_S.MinVal,
												     &g_SysSts->StatCalAvgVal[StatCalAvgCnt++]         				, (StatsDebugCheck(STATS_DEBUG_AmpFeedBackAttOffset) == STATS_DEBUG_AmpFeedBackAttOffset) ? STATS_DEBUG_AmpFeedBackAttOffset : FALSE, "AmpFeedBackAttOffset Lte4th_S");
	}
	if (g_IRoSts->Lte4thMimoUse == _USE)
	{
		CumulativeAvgFunc(VALUE_TYPE_INT8S_1BYTE,    &g_IRoSts->AmpFeedBackAttOffset							, &g_CurrStatsSts->AmpFeedBackAttOffset.Lte4th_M.AvgVal, 
													 &g_CurrStatsSts->AmpFeedBackAttOffset.Lte4th_M.MaxVal			, &g_CurrStatsSts->AmpFeedBackAttOffset.Lte4th_M.MinVal,
												     &g_SysSts->StatCalAvgVal[StatCalAvgCnt++]         				, (StatsDebugCheck(STATS_DEBUG_AmpFeedBackAttOffset) == STATS_DEBUG_AmpFeedBackAttOffset) ? STATS_DEBUG_AmpFeedBackAttOffset : FALSE, "AmpFeedBackAttOffset Lte4th_M");	
	}	

	//Aid_Opt0Alarm
	CumulativeAvgFunc(VALUE_TYPE_INT8U_1BYTE,    &g_IRoSts->Opt0Alarm                            	  		, &g_CurrStatsSts->Opt0Alarm.Data.AvgVal, 
												 &g_CurrStatsSts->Opt0Alarm.Data.MaxVal							, &g_CurrStatsSts->Opt0Alarm.Data.MinVal,
											     &g_SysSts->StatCalAvgVal[StatCalAvgCnt++]         				, (StatsDebugCheck(STATS_DEBUG_Opt0Alarm) == STATS_DEBUG_Opt0Alarm) ? STATS_DEBUG_Opt0Alarm : FALSE, "Opt0Alarm");
	//Aid_ExtOpt0Alarm
	CumulativeAvgFunc(VALUE_TYPE_INT8U_1BYTE,    &g_IRoSts->ExtOpt0Alarm                            	  	, &g_CurrStatsSts->ExtOpt0Alarm.Data.AvgVal, 
												 &g_CurrStatsSts->ExtOpt0Alarm.Data.MaxVal						, &g_CurrStatsSts->ExtOpt0Alarm.Data.MinVal,
											     &g_SysSts->StatCalAvgVal[StatCalAvgCnt++]         				, (StatsDebugCheck(STATS_DEBUG_ExtOpt0Alarm) == STATS_DEBUG_ExtOpt0Alarm) ? STATS_DEBUG_ExtOpt0Alarm : FALSE, "ExtOpt0Alarm");
	//Aid_ExtOpt1Alarm
	CumulativeAvgFunc(VALUE_TYPE_INT8U_1BYTE,    &g_IRoSts->ExtOpt1Alarm                            	  	, &g_CurrStatsSts->ExtOpt1Alarm.Data.AvgVal, 
												 &g_CurrStatsSts->ExtOpt1Alarm.Data.MaxVal						, &g_CurrStatsSts->ExtOpt1Alarm.Data.MinVal,
											     &g_SysSts->StatCalAvgVal[StatCalAvgCnt++]         				, (StatsDebugCheck(STATS_DEBUG_ExtOpt1Alarm) == STATS_DEBUG_ExtOpt1Alarm) ? STATS_DEBUG_ExtOpt1Alarm : FALSE, "ExtOpt1Alarm");


	if((BitRead(g_IRoSts->SfpInsertMain, 7) == 0) && (BitRead(g_IRoSts->SfpInsertMain, 6) == 0))		//실장	//2015-10-07
	{
		//Aid_Bip0SumCnt
		CumulativeAvgFunc(VALUE_TYPE_INT32U,    	 &g_IRoSts->Bip0SumCnt                            	  		, &g_CurrStatsSts->Bip0SumCnt.Data.AvgVal, 
													 &g_CurrStatsSts->Bip0SumCnt.Data.MaxVal						, &g_CurrStatsSts->Bip0SumCnt.Data.MinVal,
												     &g_SysSts->StatCalAvgVal[StatCalAvgCnt++]         				, (StatsDebugCheck(STATS_DEBUG_Bip0SumCnt) == STATS_DEBUG_Bip0SumCnt) ? STATS_DEBUG_Bip0SumCnt : FALSE, "Bip0SumCnt");
	}

	if((BitRead(g_IRoSts->SfpInsertExt0, 7) == 0) && (BitRead(g_IRoSts->SfpInsertExt0, 6) == 0))		//실장	//2015-10-07
	{
		//Aid_ExtBip0SumCnt
		CumulativeAvgFunc(VALUE_TYPE_INT32U,         &g_IRoSts->ExtBip0SumCnt                            	  	, &g_CurrStatsSts->ExtBip0SumCnt.Data.AvgVal, 
													 &g_CurrStatsSts->ExtBip0SumCnt.Data.MaxVal						, &g_CurrStatsSts->ExtBip0SumCnt.Data.MinVal,
												     &g_SysSts->StatCalAvgVal[StatCalAvgCnt++]         				, (StatsDebugCheck(STATS_DEBUG_ExtBip0SumCnt) == STATS_DEBUG_ExtBip0SumCnt) ? STATS_DEBUG_ExtBip0SumCnt : FALSE, "ExtBip0SumCnt");
	}

#ifdef NEVER	//2016-04-27
	if((BitRead(g_IRoSts->SfpInsertExt1, 7) == 0) && (BitRead(g_IRoSts->SfpInsertExt1, 6) == 0))		//실장	//2015-10-07
	{
		//Aid_ExtBip1SumCnt
		CumulativeAvgFunc(VALUE_TYPE_INT32U,    	 &g_IRoSts->ExtBip1SumCnt                            	  	, &g_CurrStatsSts->ExtBip1SumCnt.Data.AvgVal, 
													 &g_CurrStatsSts->ExtBip1SumCnt.Data.MaxVal						, &g_CurrStatsSts->ExtBip1SumCnt.Data.MinVal,
												     &g_SysSts->StatCalAvgVal[StatCalAvgCnt++]         				, (StatsDebugCheck(STATS_DEBUG_ExtBip1SumCnt) == STATS_DEBUG_ExtBip1SumCnt) ? STATS_DEBUG_ExtBip1SumCnt : FALSE, "ExtBip1SumCnt");
	}
#endif /* NEVER */

	//
	

	//Aid_Rvs0InPwr 
#ifdef NEVER
	g_IRoSts->Rvs0InPwr._3G[0] = 0xC4;	//-60
	g_IRoSts->Rvs0InPwr._3G[1] = 0xF8;	//-8

	if ((StatsAvgCnt % 10) == 0)
	{
		g_IRoSts->Rvs0InPwr._3G[0] = 0xA6;	//-90
		g_IRoSts->Rvs0InPwr._3G[1] = 0xFF;	//-1

	}
#endif /* NEVER */


	//2015-09-21
	//Aid_Rvs0Attn 
	if (g_IRoSts->Lte21SisoUse == _USE)
		CumulativeAvgFunc(VALUE_TYPE_INT8S_1BYTE,    &g_IRoSts->Rvs0Attn.WLte21_S								, &g_CurrStatsSts->Rvs0Attn.WLte21_S.AvgVal, 
													 &g_CurrStatsSts->Rvs0Attn.WLte21_S.MaxVal						, &g_CurrStatsSts->Rvs0Attn.WLte21_S.MinVal,
												     &g_SysSts->StatCalAvgVal[StatCalAvgCnt++]         				, (StatsDebugCheck(STATS_DEBUG_Rvs0Attn) == STATS_DEBUG_Rvs0Attn) ? STATS_DEBUG_Rvs0Attn : FALSE, "Rvs0Attn WLte21_S");
	if (g_IRoSts->Lte21MimoUse == _USE)
		CumulativeAvgFunc(VALUE_TYPE_INT8S_1BYTE,    &g_IRoSts->Rvs0Attn.WLte21_M								, &g_CurrStatsSts->Rvs0Attn.WLte21_M.AvgVal, 
													 &g_CurrStatsSts->Rvs0Attn.WLte21_M.MaxVal						, &g_CurrStatsSts->Rvs0Attn.WLte21_M.MinVal,
												     &g_SysSts->StatCalAvgVal[StatCalAvgCnt++]         				, (StatsDebugCheck(STATS_DEBUG_Rvs0Attn) == STATS_DEBUG_Rvs0Attn) ? STATS_DEBUG_Rvs0Attn : FALSE, "Rvs0Attn WLte21_M");
	if (g_IRoSts->Lte4thSisoUse == _USE)
		CumulativeAvgFunc(VALUE_TYPE_INT8S_1BYTE,    &g_IRoSts->Rvs0Attn.Lte4th_S								, &g_CurrStatsSts->Rvs0Attn.Lte4th_S.AvgVal, 
													 &g_CurrStatsSts->Rvs0Attn.Lte4th_S.MaxVal						, &g_CurrStatsSts->Rvs0Attn.Lte4th_S.MinVal,
												     &g_SysSts->StatCalAvgVal[StatCalAvgCnt++]         				, (StatsDebugCheck(STATS_DEBUG_Rvs0Attn) == STATS_DEBUG_Rvs0Attn) ? STATS_DEBUG_Rvs0Attn : FALSE, "Rvs0Attn Lte4th_S");
	if (g_IRoSts->Lte4thMimoUse == _USE)
		CumulativeAvgFunc(VALUE_TYPE_INT8S_1BYTE,    &g_IRoSts->Rvs0Attn.Lte4th_M								, &g_CurrStatsSts->Rvs0Attn.Lte4th_M.AvgVal, 
													 &g_CurrStatsSts->Rvs0Attn.Lte4th_M.MaxVal						, &g_CurrStatsSts->Rvs0Attn.Lte4th_M.MinVal,
												     &g_SysSts->StatCalAvgVal[StatCalAvgCnt++]         				, (StatsDebugCheck(STATS_DEBUG_Rvs0Attn) == STATS_DEBUG_Rvs0Attn) ? STATS_DEBUG_Rvs0Attn : FALSE, "Rvs0Attn Lte4th_M");

	//Aid_Rvs0OffsetAttn 
	if (g_IRoSts->Lte21SisoUse == _USE)
		CumulativeAvgFunc(VALUE_TYPE_INT8S_1BYTE,    &g_IRoSts->Rvs0OffsetAttn.WLte21_S							, &g_CurrStatsSts->Rvs0OffsetAttn.WLte21_S.AvgVal, 
													 &g_CurrStatsSts->Rvs0OffsetAttn.WLte21_S.MaxVal				, &g_CurrStatsSts->Rvs0OffsetAttn.WLte21_S.MinVal,
												     &g_SysSts->StatCalAvgVal[StatCalAvgCnt++]         				, (StatsDebugCheck(STATS_DEBUG_Rvs0OffsetAttn) == STATS_DEBUG_Rvs0OffsetAttn) ? STATS_DEBUG_Rvs0OffsetAttn : FALSE, "Rvs0OffsetAttn WLte21_S");
	if (g_IRoSts->Lte21MimoUse == _USE)
		CumulativeAvgFunc(VALUE_TYPE_INT8S_1BYTE,    &g_IRoSts->Rvs0OffsetAttn.WLte21_M							, &g_CurrStatsSts->Rvs0OffsetAttn.WLte21_M.AvgVal, 
													 &g_CurrStatsSts->Rvs0OffsetAttn.WLte21_M.MaxVal				, &g_CurrStatsSts->Rvs0OffsetAttn.WLte21_M.MinVal,
												     &g_SysSts->StatCalAvgVal[StatCalAvgCnt++]         				, (StatsDebugCheck(STATS_DEBUG_Rvs0OffsetAttn) == STATS_DEBUG_Rvs0OffsetAttn) ? STATS_DEBUG_Rvs0OffsetAttn : FALSE, "Rvs0OffsetAttn WLte21_M");
	if (g_IRoSts->Lte4thSisoUse == _USE)
		CumulativeAvgFunc(VALUE_TYPE_INT8S_1BYTE,    &g_IRoSts->Rvs0OffsetAttn.Lte4th_S							, &g_CurrStatsSts->Rvs0OffsetAttn.Lte4th_S.AvgVal, 
													 &g_CurrStatsSts->Rvs0OffsetAttn.Lte4th_S.MaxVal				, &g_CurrStatsSts->Rvs0OffsetAttn.Lte4th_S.MinVal,
												     &g_SysSts->StatCalAvgVal[StatCalAvgCnt++]         				, (StatsDebugCheck(STATS_DEBUG_Rvs0OffsetAttn) == STATS_DEBUG_Rvs0OffsetAttn) ? STATS_DEBUG_Rvs0OffsetAttn : FALSE, "Rvs0OffsetAttn Lte4th_S");
	if (g_IRoSts->Lte4thMimoUse == _USE)
		CumulativeAvgFunc(VALUE_TYPE_INT8S_1BYTE,    &g_IRoSts->Rvs0OffsetAttn.Lte4th_M							, &g_CurrStatsSts->Rvs0OffsetAttn.Lte4th_M.AvgVal, 
													 &g_CurrStatsSts->Rvs0OffsetAttn.Lte4th_M.MaxVal				, &g_CurrStatsSts->Rvs0OffsetAttn.Lte4th_M.MinVal,
												     &g_SysSts->StatCalAvgVal[StatCalAvgCnt++]         				, (StatsDebugCheck(STATS_DEBUG_Rvs0OffsetAttn) == STATS_DEBUG_Rvs0OffsetAttn) ? STATS_DEBUG_Rvs0OffsetAttn : FALSE, "Rvs0OffsetAttn Lte4th_M");

#ifdef NEVER
	//Aid_FwdOffsetAttn 
	CumulativeAvgFunc(VALUE_TYPE_INT8S_1BYTE,    &g_IRoSts->FwdOffsetAttn.Wcdma_S							, &g_CurrStatsSts->FwdOffsetAttn.Wcdma_S.AvgVal, 
												 &g_CurrStatsSts->FwdOffsetAttn.Wcdma_S.MaxVal					, &g_CurrStatsSts->FwdOffsetAttn.Wcdma_S.MinVal,
											     &g_SysSts->StatCalAvgVal[StatCalAvgCnt++]         				, (StatsDebugCheck(STATS_DEBUG_FwdOffsetAttn) == STATS_DEBUG_FwdOffsetAttn) ? STATS_DEBUG_FwdOffsetAttn : FALSE, "FwdOffsetAttn Wcdma_S");
	CumulativeAvgFunc(VALUE_TYPE_INT8S_1BYTE,    &g_IRoSts->FwdOffsetAttn.Lte21_S							, &g_CurrStatsSts->FwdOffsetAttn.Lte21_S.AvgVal, 
												 &g_CurrStatsSts->FwdOffsetAttn.Lte21_S.MaxVal					, &g_CurrStatsSts->FwdOffsetAttn.Lte21_S.MinVal,
											     &g_SysSts->StatCalAvgVal[StatCalAvgCnt++]         				, (StatsDebugCheck(STATS_DEBUG_FwdOffsetAttn) == STATS_DEBUG_FwdOffsetAttn) ? STATS_DEBUG_FwdOffsetAttn : FALSE, "FwdOffsetAttn Lte21_S");
	CumulativeAvgFunc(VALUE_TYPE_INT8S_1BYTE,    &g_IRoSts->FwdOffsetAttn.Wcdma_M							, &g_CurrStatsSts->FwdOffsetAttn.Wcdma_M.AvgVal, 
												 &g_CurrStatsSts->FwdOffsetAttn.Wcdma_M.MaxVal					, &g_CurrStatsSts->FwdOffsetAttn.Wcdma_M.MinVal,
											     &g_SysSts->StatCalAvgVal[StatCalAvgCnt++]         				, (StatsDebugCheck(STATS_DEBUG_FwdOffsetAttn) == STATS_DEBUG_FwdOffsetAttn) ? STATS_DEBUG_FwdOffsetAttn : FALSE, "FwdOffsetAttn Wcdma_M");
	CumulativeAvgFunc(VALUE_TYPE_INT8S_1BYTE,    &g_IRoSts->FwdOffsetAttn.Lte21_M							, &g_CurrStatsSts->FwdOffsetAttn.Lte21_M.AvgVal, 
												 &g_CurrStatsSts->FwdOffsetAttn.Lte21_M.MaxVal					, &g_CurrStatsSts->FwdOffsetAttn.Lte21_M.MinVal,
											     &g_SysSts->StatCalAvgVal[StatCalAvgCnt++]         				, (StatsDebugCheck(STATS_DEBUG_FwdOffsetAttn) == STATS_DEBUG_FwdOffsetAttn) ? STATS_DEBUG_FwdOffsetAttn : FALSE, "FwdOffsetAttn Lte21_M");
	CumulativeAvgFunc(VALUE_TYPE_INT8S_1BYTE,    &g_IRoSts->FwdOffsetAttn.Lte4th_S							, &g_CurrStatsSts->FwdOffsetAttn.Lte4th_S.AvgVal, 
												 &g_CurrStatsSts->FwdOffsetAttn.Lte4th_S.MaxVal					, &g_CurrStatsSts->FwdOffsetAttn.Lte4th_S.MinVal,
											     &g_SysSts->StatCalAvgVal[StatCalAvgCnt++]         				, (StatsDebugCheck(STATS_DEBUG_FwdOffsetAttn) == STATS_DEBUG_FwdOffsetAttn) ? STATS_DEBUG_FwdOffsetAttn : FALSE, "FwdOffsetAttn Lte4th_S");
	CumulativeAvgFunc(VALUE_TYPE_INT8S_1BYTE,    &g_IRoSts->FwdOffsetAttn.Lte4th_M							, &g_CurrStatsSts->FwdOffsetAttn.Lte4th_M.AvgVal, 
												 &g_CurrStatsSts->FwdOffsetAttn.Lte4th_M.MaxVal					, &g_CurrStatsSts->FwdOffsetAttn.Lte4th_M.MinVal,
											     &g_SysSts->StatCalAvgVal[StatCalAvgCnt++]         				, (StatsDebugCheck(STATS_DEBUG_FwdOffsetAttn) == STATS_DEBUG_FwdOffsetAttn) ? STATS_DEBUG_FwdOffsetAttn : FALSE, "FwdOffsetAttn Lte4th_M");
	//
#endif /* NEVER */



	//Aid_AmpVswr 
	//1000
#ifdef NEVER
	g_IRoSts->AmpVswr._3G[0] = 0x03;	
	g_IRoSts->AmpVswr._3G[1] = 0xe8;	

	if ((StatsAvgCnt % 10) == 0)
	{
		//199
		g_IRoSts->AmpVswr._3G[0] = 0x00;	
		g_IRoSts->AmpVswr._3G[1] = 0xC7;	

	}
#endif /* NEVER */
	if (g_IRoSts->Lte21SisoUse == _USE)
		CumulativeAvgFunc(VALUE_TYPE_INT8S_2BYTE,    &g_IRoSts->AmpVswr.WLte21_S								, &g_CurrStatsSts->AmpVswr.WLte21_S.AvgVal, 
													 &g_CurrStatsSts->AmpVswr.WLte21_S.MaxVal						, &g_CurrStatsSts->AmpVswr.WLte21_S.MinVal,
												     &g_SysSts->StatCalAvgVal[StatCalAvgCnt++]         				, (StatsDebugCheck(STATS_DEBUG_AmpVswr) == STATS_DEBUG_AmpVswr) ? STATS_DEBUG_AmpVswr : FALSE, "AmpVswr WLte21_S");
	if (g_IRoSts->Lte21MimoUse == _USE)
		CumulativeAvgFunc(VALUE_TYPE_INT8S_2BYTE,    &g_IRoSts->AmpVswr.WLte21_M								, &g_CurrStatsSts->AmpVswr.WLte21_M.AvgVal, 
													 &g_CurrStatsSts->AmpVswr.WLte21_M.MaxVal						, &g_CurrStatsSts->AmpVswr.WLte21_M.MinVal,
												     &g_SysSts->StatCalAvgVal[StatCalAvgCnt++]         				, (StatsDebugCheck(STATS_DEBUG_AmpVswr) == STATS_DEBUG_AmpVswr) ? STATS_DEBUG_AmpVswr : FALSE, "AmpVswr WLte21_M");
	if (g_IRoSts->Lte4thSisoUse == _USE)
		CumulativeAvgFunc(VALUE_TYPE_INT8S_2BYTE,    &g_IRoSts->AmpVswr.Lte4th_S								, &g_CurrStatsSts->AmpVswr.Lte4th_S.AvgVal, 
													 &g_CurrStatsSts->AmpVswr.Lte4th_S.MaxVal						, &g_CurrStatsSts->AmpVswr.Lte4th_S.MinVal,
												     &g_SysSts->StatCalAvgVal[StatCalAvgCnt++]         				, (StatsDebugCheck(STATS_DEBUG_AmpVswr) == STATS_DEBUG_AmpVswr) ? STATS_DEBUG_AmpVswr : FALSE, "AmpVswr Lte4th_S");
	if (g_IRoSts->Lte4thMimoUse == _USE)
		CumulativeAvgFunc(VALUE_TYPE_INT8S_2BYTE,    &g_IRoSts->AmpVswr.Lte4th_M								, &g_CurrStatsSts->AmpVswr.Lte4th_M.AvgVal, 
													 &g_CurrStatsSts->AmpVswr.Lte4th_M.MaxVal						, &g_CurrStatsSts->AmpVswr.Lte4th_M.MinVal,
												     &g_SysSts->StatCalAvgVal[StatCalAvgCnt++]         				, (StatsDebugCheck(STATS_DEBUG_AmpVswr) == STATS_DEBUG_AmpVswr) ? STATS_DEBUG_AmpVswr : FALSE, "AmpVswr Lte4th_M");



	//2015-09-21
	//Aid_Rvs0Attn 
	if (g_IRoSts->Lte21SisoUse == _USE)
		CumulativeAvgFunc(VALUE_TYPE_INT8S_1BYTE,    &g_IRoSts->Rvs0Attn.WLte21_S								, &g_CurrStatsSts->Rvs0Attn.WLte21_S.AvgVal, 
													 &g_CurrStatsSts->Rvs0Attn.WLte21_S.MaxVal						, &g_CurrStatsSts->Rvs0Attn.WLte21_S.MinVal,
												     &g_SysSts->StatCalAvgVal[StatCalAvgCnt++]         				, (StatsDebugCheck(STATS_DEBUG_Rvs0Attn) == STATS_DEBUG_Rvs0Attn) ? STATS_DEBUG_Rvs0Attn : FALSE, "Rvs0Attn WLte21_S");
	if (g_IRoSts->Lte21MimoUse == _USE)
		CumulativeAvgFunc(VALUE_TYPE_INT8S_1BYTE,    &g_IRoSts->Rvs0Attn.WLte21_M								, &g_CurrStatsSts->Rvs0Attn.WLte21_M.AvgVal, 
													 &g_CurrStatsSts->Rvs0Attn.WLte21_M.MaxVal						, &g_CurrStatsSts->Rvs0Attn.WLte21_M.MinVal,
												     &g_SysSts->StatCalAvgVal[StatCalAvgCnt++]         				, (StatsDebugCheck(STATS_DEBUG_Rvs0Attn) == STATS_DEBUG_Rvs0Attn) ? STATS_DEBUG_Rvs0Attn : FALSE, "Rvs0Attn WLte21_M");
	if (g_IRoSts->Lte4thSisoUse == _USE)
		CumulativeAvgFunc(VALUE_TYPE_INT8S_1BYTE,    &g_IRoSts->Rvs0Attn.Lte4th_S								, &g_CurrStatsSts->Rvs0Attn.Lte4th_S.AvgVal, 
													 &g_CurrStatsSts->Rvs0Attn.Lte4th_S.MaxVal						, &g_CurrStatsSts->Rvs0Attn.Lte4th_S.MinVal,
												     &g_SysSts->StatCalAvgVal[StatCalAvgCnt++]         				, (StatsDebugCheck(STATS_DEBUG_Rvs0Attn) == STATS_DEBUG_Rvs0Attn) ? STATS_DEBUG_Rvs0Attn : FALSE, "Rvs0Attn Lte4th_S");
	if (g_IRoSts->Lte4thMimoUse == _USE)
		CumulativeAvgFunc(VALUE_TYPE_INT8S_1BYTE,    &g_IRoSts->Rvs0Attn.Lte4th_M								, &g_CurrStatsSts->Rvs0Attn.Lte4th_M.AvgVal, 
													 &g_CurrStatsSts->Rvs0Attn.Lte4th_M.MaxVal						, &g_CurrStatsSts->Rvs0Attn.Lte4th_M.MinVal,
												     &g_SysSts->StatCalAvgVal[StatCalAvgCnt++]         				, (StatsDebugCheck(STATS_DEBUG_Rvs0Attn) == STATS_DEBUG_Rvs0Attn) ? STATS_DEBUG_Rvs0Attn : FALSE, "Rvs0Attn Lte4th_M");
	
	//Aid_AmpFwdOffsetAttn 
	if (g_IRoSts->Lte21SisoUse == _USE)
		CumulativeAvgFunc(VALUE_TYPE_INT8U_1BYTE,    &g_IRoSts->AmpFwdOffsetAttn.WLte21_S						, &g_CurrStatsSts->AmpFwdOffsetAttn.WLte21_S.AvgVal, 
													 &g_CurrStatsSts->AmpFwdOffsetAttn.WLte21_S.MaxVal				, &g_CurrStatsSts->AmpFwdOffsetAttn.WLte21_S.MinVal,
												     &g_SysSts->StatCalAvgVal[StatCalAvgCnt++]         				, (StatsDebugCheck(STATS_DEBUG_AmpFwdOffsetAttn) == STATS_DEBUG_AmpFwdOffsetAttn) ? STATS_DEBUG_AmpFwdOffsetAttn : FALSE, "AmpFwdOffsetAttn WLte21_S");
	if (g_IRoSts->Lte21MimoUse == _USE)
		CumulativeAvgFunc(VALUE_TYPE_INT8U_1BYTE,    &g_IRoSts->AmpFwdOffsetAttn.WLte21_M						, &g_CurrStatsSts->AmpFwdOffsetAttn.WLte21_M.AvgVal, 
													 &g_CurrStatsSts->AmpFwdOffsetAttn.WLte21_M.MaxVal				, &g_CurrStatsSts->AmpFwdOffsetAttn.WLte21_M.MinVal,
												     &g_SysSts->StatCalAvgVal[StatCalAvgCnt++]         				, (StatsDebugCheck(STATS_DEBUG_AmpFwdOffsetAttn) == STATS_DEBUG_AmpFwdOffsetAttn) ? STATS_DEBUG_AmpFwdOffsetAttn : FALSE, "AmpFwdOffsetAttn WLte21_M");
	if (g_IRoSts->Lte4thSisoUse == _USE)
		CumulativeAvgFunc(VALUE_TYPE_INT8U_1BYTE,    &g_IRoSts->AmpFwdOffsetAttn.Lte4th_S						, &g_CurrStatsSts->AmpFwdOffsetAttn.Lte4th_S.AvgVal, 
													 &g_CurrStatsSts->AmpFwdOffsetAttn.Lte4th_S.MaxVal				, &g_CurrStatsSts->AmpFwdOffsetAttn.Lte4th_S.MinVal,
												     &g_SysSts->StatCalAvgVal[StatCalAvgCnt++]         				, (StatsDebugCheck(STATS_DEBUG_AmpFwdOffsetAttn) == STATS_DEBUG_AmpFwdOffsetAttn) ? STATS_DEBUG_AmpFwdOffsetAttn : FALSE, "AmpFwdOffsetAttn Lte4th_S");
	if (g_IRoSts->Lte4thMimoUse == _USE)
		CumulativeAvgFunc(VALUE_TYPE_INT8U_1BYTE,    &g_IRoSts->AmpFwdOffsetAttn.Lte4th_M						, &g_CurrStatsSts->AmpFwdOffsetAttn.Lte4th_M.AvgVal, 
													 &g_CurrStatsSts->AmpFwdOffsetAttn.Lte4th_M.MaxVal				, &g_CurrStatsSts->AmpFwdOffsetAttn.Lte4th_M.MinVal,
												     &g_SysSts->StatCalAvgVal[StatCalAvgCnt++]         				, (StatsDebugCheck(STATS_DEBUG_AmpFwdOffsetAttn) == STATS_DEBUG_AmpFwdOffsetAttn) ? STATS_DEBUG_AmpFwdOffsetAttn : FALSE, "AmpFwdOffsetAttn Lte4th_M");

#ifdef NEVER
	//Aid_DigRvsAttn 
	CumulativeAvgFunc(VALUE_TYPE_INT8S_1BYTE,    &g_IRoSts->DigRvsAttn.Wcdma_S								, &g_CurrStatsSts->DigRvsAttn.Wcdma_S.AvgVal, 
												 &g_CurrStatsSts->DigRvsAttn.Wcdma_S.MaxVal						, &g_CurrStatsSts->DigRvsAttn.Wcdma_S.MinVal,
											     &g_SysSts->StatCalAvgVal[StatCalAvgCnt++]         				, (StatsDebugCheck(STATS_DEBUG_DigRvsAttn) == STATS_DEBUG_DigRvsAttn) ? STATS_DEBUG_DigRvsAttn : FALSE, "DigRvsAttn Wcdma_S");
	CumulativeAvgFunc(VALUE_TYPE_INT8S_1BYTE,    &g_IRoSts->DigRvsAttn.Lte21_S								, &g_CurrStatsSts->DigRvsAttn.Lte21_S.AvgVal, 
												 &g_CurrStatsSts->DigRvsAttn.Lte21_S.MaxVal						, &g_CurrStatsSts->DigRvsAttn.Lte21_S.MinVal,
											     &g_SysSts->StatCalAvgVal[StatCalAvgCnt++]         				, (StatsDebugCheck(STATS_DEBUG_DigRvsAttn) == STATS_DEBUG_DigRvsAttn) ? STATS_DEBUG_DigRvsAttn : FALSE, "DigRvsAttn Lte21_S");
	CumulativeAvgFunc(VALUE_TYPE_INT8S_1BYTE,    &g_IRoSts->DigRvsAttn.Wcdma_M								, &g_CurrStatsSts->DigRvsAttn.Wcdma_M.AvgVal, 
												 &g_CurrStatsSts->DigRvsAttn.Wcdma_M.MaxVal						, &g_CurrStatsSts->DigRvsAttn.Wcdma_M.MinVal,
											     &g_SysSts->StatCalAvgVal[StatCalAvgCnt++]         				, (StatsDebugCheck(STATS_DEBUG_DigRvsAttn) == STATS_DEBUG_DigRvsAttn) ? STATS_DEBUG_DigRvsAttn : FALSE, "DigRvsAttn Wcdma_M");
	CumulativeAvgFunc(VALUE_TYPE_INT8S_1BYTE,    &g_IRoSts->DigRvsAttn.Lte21_M								, &g_CurrStatsSts->DigRvsAttn.Lte21_M.AvgVal, 
												 &g_CurrStatsSts->DigRvsAttn.Lte21_M.MaxVal						, &g_CurrStatsSts->DigRvsAttn.Lte21_M.MinVal,
											     &g_SysSts->StatCalAvgVal[StatCalAvgCnt++]         				, (StatsDebugCheck(STATS_DEBUG_DigRvsAttn) == STATS_DEBUG_DigRvsAttn) ? STATS_DEBUG_DigRvsAttn : FALSE, "DigRvsAttn Lte21_M");
	CumulativeAvgFunc(VALUE_TYPE_INT8S_1BYTE,    &g_IRoSts->DigRvsAttn.Lte4th_S								, &g_CurrStatsSts->DigRvsAttn.Lte4th_S.AvgVal, 
												 &g_CurrStatsSts->DigRvsAttn.Lte4th_S.MaxVal					, &g_CurrStatsSts->DigRvsAttn.Lte4th_S.MinVal,
											     &g_SysSts->StatCalAvgVal[StatCalAvgCnt++]         				, (StatsDebugCheck(STATS_DEBUG_DigRvsAttn) == STATS_DEBUG_DigRvsAttn) ? STATS_DEBUG_DigRvsAttn : FALSE, "DigRvsAttn Lte4th_S");
	CumulativeAvgFunc(VALUE_TYPE_INT8S_1BYTE,    &g_IRoSts->DigRvsAttn.Lte4th_M								, &g_CurrStatsSts->DigRvsAttn.Lte4th_M.AvgVal, 
												 &g_CurrStatsSts->DigRvsAttn.Lte4th_M.MaxVal					, &g_CurrStatsSts->DigRvsAttn.Lte4th_M.MinVal,
											     &g_SysSts->StatCalAvgVal[StatCalAvgCnt++]         				, (StatsDebugCheck(STATS_DEBUG_DigRvsAttn) == STATS_DEBUG_DigRvsAttn) ? STATS_DEBUG_DigRvsAttn : FALSE, "DigRvsAttn Lte4th_M");
	//
#endif /* NEVER */
	


	//2016-05-25

	//


#if 1		//PN/CR시 적용

	//2016-07-15
#endif /* NEVER */
#endif /* NEVER */

	g_SysSts->StatsAvgCnt++;

	Agent_Unlock();

//	USART1Printf("[%s] nCnt[%d], StatCalAvgCnt[%d]\n", __FUNCTION__, StatsAvgCnt, StatCalAvgCnt);
#endif /* NEVER */
	
}


void SimStatsFunc(void)
{
	INT16U StatCalAvgCnt = 0;		//float g_SysSts->StatCalAvgVal[STATS_AVG_MAX] 반드시 확인 할 것.
//	INT16U RealDelay = 0;
//	INT8U  SendDelay[2] ={ 0, 0};

	//fw_dbgf( D_COM_CK, VT_RED "SimStatsFunc\n" VT_END);


	Agent_Lock();

	SimCumulativeAvgFunc(VALUE_TYPE_INT8S_2BYTE,    &g_IRoSts->FwdPwr_Lte18_S                          	, &g_CurrSimStatsSts->FwdPwr_Lte18_S.Data.AvgVal, 
												 &g_CurrSimStatsSts->FwdPwr_Lte18_S.Data.MaxVal			, &g_CurrSimStatsSts->FwdPwr_Lte18_S.Data.MinVal,
											     &g_SysSts->SimStatCalAvgVal[StatCalAvgCnt++]     , FALSE, "Dummy");

	SimCumulativeAvgFunc(VALUE_TYPE_INT8S_2BYTE,    &g_IRoSts->FwdPwr_2G_Lte08_S                          	, &g_CurrSimStatsSts->FwdPwr_2G_Lte08_S.Data.AvgVal, 
												 &g_CurrSimStatsSts->FwdPwr_2G_Lte08_S.Data.MaxVal		, &g_CurrSimStatsSts->FwdPwr_2G_Lte08_S.Data.MinVal,
											     &g_SysSts->SimStatCalAvgVal[StatCalAvgCnt++]     , FALSE, "Dummy");

	SimCumulativeAvgFunc(VALUE_TYPE_INT16U,    	 &g_IRoSts->FwdAmpVSWRFail_Lte18_S                      , &g_CurrSimStatsSts->FwdAmpVSWRFail_Lte18_S.Data.AvgVal, 
												 &g_CurrSimStatsSts->FwdAmpVSWRFail_Lte18_S.Data.MaxVal	, &g_CurrSimStatsSts->FwdAmpVSWRFail_Lte18_S.Data.MinVal,
											     &g_SysSts->SimStatCalAvgVal[StatCalAvgCnt++]     , FALSE, "Dummy");

	SimCumulativeAvgFunc(VALUE_TYPE_INT16U,    	 &g_IRoSts->FwdAmpVSWRFail_2G_Lte08_S                   , &g_CurrSimStatsSts->FwdAmpVSWRFail_2G_Lte08_S.Data.AvgVal, 
												 &g_CurrSimStatsSts->FwdAmpVSWRFail_2G_Lte08_S.Data.MaxVal	, &g_CurrSimStatsSts->FwdAmpVSWRFail_2G_Lte08_S.Data.MinVal,
											     &g_SysSts->SimStatCalAvgVal[StatCalAvgCnt++]     , FALSE, "Dummy");

	SimCumulativeAvgFunc(VALUE_TYPE_INT8S_2BYTE,    &g_IRoSts->FwdPwr_Lte08_M                          	, &g_CurrSimStatsSts->FwdPwr_Lte08_M.Data.AvgVal, 
												 &g_CurrSimStatsSts->FwdPwr_Lte08_M.Data.MaxVal			, &g_CurrSimStatsSts->FwdPwr_Lte08_M.Data.MinVal,
											     &g_SysSts->SimStatCalAvgVal[StatCalAvgCnt++]     , FALSE, "Dummy");

	SimCumulativeAvgFunc(VALUE_TYPE_INT8S_2BYTE,    &g_IRoSts->FwdPwr_Lte18_M                          	, &g_CurrSimStatsSts->FwdPwr_Lte18_M.Data.AvgVal, 
												 &g_CurrSimStatsSts->FwdPwr_Lte18_M.Data.MaxVal			, &g_CurrSimStatsSts->FwdPwr_Lte18_M.Data.MinVal,
											     &g_SysSts->SimStatCalAvgVal[StatCalAvgCnt++]     , FALSE, "Dummy");

	SimCumulativeAvgFunc(VALUE_TYPE_INT16U,    	 &g_IRoSts->FwdAmpVSWRFail_Lte08_M                      , &g_CurrSimStatsSts->FwdAmpVSWRFail_Lte08_M.Data.AvgVal, 
												 &g_CurrSimStatsSts->FwdAmpVSWRFail_Lte08_M.Data.MaxVal	, &g_CurrSimStatsSts->FwdAmpVSWRFail_Lte08_M.Data.MinVal,
											     &g_SysSts->SimStatCalAvgVal[StatCalAvgCnt++]     , FALSE, "Dummy");
	
	SimCumulativeAvgFunc(VALUE_TYPE_INT16U,    	 &g_IRoSts->FwdAmpVSWRFail_Lte18_M                      , &g_CurrSimStatsSts->FwdAmpVSWRFail_Lte18_M.Data.AvgVal, 
												 &g_CurrSimStatsSts->FwdAmpVSWRFail_Lte18_M.Data.MaxVal	, &g_CurrSimStatsSts->FwdAmpVSWRFail_Lte18_M.Data.MinVal,
											     &g_SysSts->SimStatCalAvgVal[StatCalAvgCnt++]     , FALSE, "Dummy");

	SimCumulativeAvgFunc(VALUE_TYPE_INT16U,    	 &g_IRoSts->FwdAmpVSWRFail_WLte21_S                     , &g_CurrSimStatsSts->FwdAmpVSWRFail_WLte21_S.Data.AvgVal, 
												 &g_CurrSimStatsSts->FwdAmpVSWRFail_WLte21_S.Data.MaxVal, &g_CurrSimStatsSts->FwdAmpVSWRFail_WLte21_S.Data.MinVal,
											     &g_SysSts->SimStatCalAvgVal[StatCalAvgCnt++]     , FALSE, "Dummy");

	SimCumulativeAvgFunc(VALUE_TYPE_INT16U,    	 &g_IRoSts->FwdAmpVSWRFail_WLte21_M                     , &g_CurrSimStatsSts->FwdAmpVSWRFail_WLte21_M.Data.AvgVal, 
												 &g_CurrSimStatsSts->FwdAmpVSWRFail_WLte21_M.Data.MaxVal, &g_CurrSimStatsSts->FwdAmpVSWRFail_WLte21_M.Data.MinVal,
											     &g_SysSts->SimStatCalAvgVal[StatCalAvgCnt++]     , FALSE, "Dummy");

	SimCumulativeAvgFunc(VALUE_TYPE_INT16U,    	 &g_IRoSts->FwdAmpVSWRFail_Lte26_S                      , &g_CurrSimStatsSts->FwdAmpVSWRFail_Lte26_S.Data.AvgVal, 
												 &g_CurrSimStatsSts->FwdAmpVSWRFail_Lte26_S.Data.MaxVal	, &g_CurrSimStatsSts->FwdAmpVSWRFail_Lte26_S.Data.MinVal,
											     &g_SysSts->SimStatCalAvgVal[StatCalAvgCnt++]     , FALSE, "Dummy");

	SimCumulativeAvgFunc(VALUE_TYPE_INT16U,    	 &g_IRoSts->FwdAmpVSWRFail_Lte26_M                      , &g_CurrSimStatsSts->FwdAmpVSWRFail_Lte26_M.Data.AvgVal, 
												 &g_CurrSimStatsSts->FwdAmpVSWRFail_Lte26_M.Data.MaxVal	, &g_CurrSimStatsSts->FwdAmpVSWRFail_Lte26_M.Data.MinVal,
											     &g_SysSts->SimStatCalAvgVal[StatCalAvgCnt++]     , FALSE, "Dummy");

	SimCumulativeAvgFunc(VALUE_TYPE_INT8S_2BYTE,    &g_IRoSts->FwdPwr_WLte21_S                           	, &g_CurrSimStatsSts->FwdPwr_WLte21_S.Data.AvgVal, 
												 &g_CurrSimStatsSts->FwdPwr_WLte21_S.Data.MaxVal		, &g_CurrSimStatsSts->FwdPwr_WLte21_S.Data.MinVal,
											     &g_SysSts->SimStatCalAvgVal[StatCalAvgCnt++]     , FALSE, "Dummy");

	SimCumulativeAvgFunc(VALUE_TYPE_INT8S_2BYTE,    &g_IRoSts->FwdPwr_WLte21_M                           	, &g_CurrSimStatsSts->FwdPwr_WLte21_M.Data.AvgVal, 
												 &g_CurrSimStatsSts->FwdPwr_WLte21_M.Data.MaxVal		, &g_CurrSimStatsSts->FwdPwr_WLte21_M.Data.MinVal,
											     &g_SysSts->SimStatCalAvgVal[StatCalAvgCnt++]     , FALSE, "Dummy");

	SimCumulativeAvgFunc(VALUE_TYPE_INT8S_2BYTE,    &g_IRoSts->FwdPwr_Lte26_20M_10M_S                      , &g_CurrSimStatsSts->FwdPwr_Lte26_20M_10M_S.Data.AvgVal, 
												 &g_CurrSimStatsSts->FwdPwr_Lte26_20M_10M_S.Data.MaxVal	, &g_CurrSimStatsSts->FwdPwr_Lte26_20M_10M_S.Data.MinVal,
											     &g_SysSts->SimStatCalAvgVal[StatCalAvgCnt++]     , FALSE, "Dummy");


	SimCumulativeAvgFunc(VALUE_TYPE_INT8S_2BYTE,    &g_IRoSts->FwdPwr_Lte26_20M_10M_M                      , &g_CurrSimStatsSts->FwdPwr_Lte26_20M_10M_M.Data.AvgVal, 
												 &g_CurrSimStatsSts->FwdPwr_Lte26_20M_10M_M.Data.MaxVal	, &g_CurrSimStatsSts->FwdPwr_Lte26_20M_10M_M.Data.MinVal,
											     &g_SysSts->SimStatCalAvgVal[StatCalAvgCnt++]     , FALSE, "Dummy");


	////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////
	//Internal
	////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////
	SimCumulativeAvgFunc(VALUE_TYPE_INT16U,    	 &g_IRoSts->AcInVolt                      				, &g_CurrSimStatsSts->AcInVolt.Data.AvgVal, 
												 &g_CurrSimStatsSts->AcInVolt.Data.MaxVal				, &g_CurrSimStatsSts->AcInVolt.Data.MinVal,
											     &g_SysSts->SimStatCalAvgVal[StatCalAvgCnt++]     , FALSE, "Dummy");

	SimCumulativeAvgFunc(VALUE_TYPE_INT16U,    	 &g_IRoSts->DcOutVolt._50_2V                      		, &g_CurrSimStatsSts->DcOutVolt_50_2V.Data.AvgVal, 
												 &g_CurrSimStatsSts->DcOutVolt_50_2V.Data.MaxVal		, &g_CurrSimStatsSts->DcOutVolt_50_2V.Data.MinVal,
											     &g_SysSts->SimStatCalAvgVal[StatCalAvgCnt++]     , FALSE, "Dummy");

	SimCumulativeAvgFunc(VALUE_TYPE_INT16U,    	 &g_IRoSts->DcOutVolt._5_8V                      		, &g_CurrSimStatsSts->DcOutVolt_5_8V.Data.AvgVal, 
												 &g_CurrSimStatsSts->DcOutVolt_5_8V.Data.MaxVal			, &g_CurrSimStatsSts->DcOutVolt_5_8V.Data.MinVal,
											     &g_SysSts->SimStatCalAvgVal[StatCalAvgCnt++]     , FALSE, "Dummy");

	SimCumulativeAvgFunc(VALUE_TYPE_INT16U,    	 &g_IRoSts->DcOutVolt._24V                   	  		, &g_CurrSimStatsSts->DcOutVolt_24V.Data.AvgVal, 
												 &g_CurrSimStatsSts->DcOutVolt_24V.Data.MaxVal			, &g_CurrSimStatsSts->DcOutVolt_24V.Data.MinVal,
											     &g_SysSts->SimStatCalAvgVal[StatCalAvgCnt++]     , FALSE, "Dummy");

	SimCumulativeAvgFunc(VALUE_TYPE_INT16U,    	 &g_IRoSts->LoadCurrent._50_2V                      	, &g_CurrSimStatsSts->LoadCurrent.Data.AvgVal, 
												 &g_CurrSimStatsSts->LoadCurrent.Data.MaxVal			, &g_CurrSimStatsSts->LoadCurrent.Data.MinVal,
											     &g_SysSts->SimStatCalAvgVal[StatCalAvgCnt++]     , FALSE, "Dummy");

	SimCumulativeAvgFunc(VALUE_TYPE_INT16U,    	 &g_IRoSts->RealPwr                      				, &g_CurrSimStatsSts->RealPwr.Data.AvgVal, 
												 &g_CurrSimStatsSts->RealPwr.Data.MaxVal				, &g_CurrSimStatsSts->RealPwr.Data.MinVal,
											     &g_SysSts->SimStatCalAvgVal[StatCalAvgCnt++]     , FALSE, "Dummy");

	g_CurrSimStatsSts->StatsAvgCnt++;
	//fw_dbgf( D_COM_CK, VT_RED "SimStatsFunc[%d]\n" VT_END, g_CurrSimStatsSts->StatsAvgCnt);

	Agent_Unlock();
}


void CumulativeAvgFunc(INT8U Type, void *SrcValue, void *StatsAvgValue, void *StatsMaxValue, void *StatsMinValue, float *Average, INT8U DebugOn, char *TypeStr)
{
	INT16U UCovertSrcData = 0;
	INT16U UCovertMaxData = 0;
	INT16U UCovertMinData = 0;
	INT16S SCovertSrcData = 0;
	INT16S SCovertMaxData = 0;
	INT16S SCovertMinData = 0;
	INT32U U32CovertSrcData = 0;	//2018-11-16
	INT32U U32CovertMaxData = 0;	//2018-11-16
	INT32U U32CovertMinData = 0;	//2018-11-16

	DebugOn = FALSE;
	//Average dobule X Board Reset
	switch(Type)
	{
		case VALUE_TYPE_INT8U_1BYTE:
			*Average = ( (float)((g_SysSts->StatsAvgCnt - 1) * *Average) + (float)(*((INT8U *)SrcValue)) ) / (float)(g_SysSts->StatsAvgCnt);
			*((INT8U *)StatsAvgValue ) = (INT8U)(*Average);

			if (g_SysSts->StatsAvgCnt == 1)	//First Max, Min Value Update
			{
				*((INT8U *)StatsMaxValue) = *((INT8U *)SrcValue);	//Max
				*((INT8U *)StatsMinValue) = *((INT8U *)SrcValue);	//Min
			}	
			else
			{
					 if ( *((INT8U *)SrcValue) > *((INT8U *)StatsMaxValue) ) *((INT8U *)StatsMaxValue) = *((INT8U *)SrcValue);	//Max
				else if ( *((INT8U *)SrcValue) < *((INT8U *)StatsMinValue) ) *((INT8U *)StatsMinValue) = *((INT8U *)SrcValue);	//Min
			}			
			if (DebugOn != FALSE)
			{

				fw_dbg(D_INFO,",[%-30s], Inx:%04d, CUR %d, AVG %d, MAX %d, MIN %d\n", TypeStr, g_SysSts->StatsAvgCnt, *((INT8U *)SrcValue), *((INT8U *)StatsAvgValue), *((INT8U *)StatsMaxValue), *((INT8U *)StatsMinValue));
#ifdef NEVER
				USART1Printf("[%s] VALUE_TYPE_INT8U_1BYTE SrcValue[%d]\n", __FUNCTION__, *((INT8U *)SrcValue));
				USART1Printf("[%s] VALUE_TYPE_INT8U_1BYTE Average[%f]\n", __FUNCTION__, (float)(*Average));
				
				USART1Printf("[%s] VALUE_TYPE_INT8U_1BYTE StatsAvgValue[%d]\n", __FUNCTION__, *((INT8U *)StatsAvgValue ));
				USART1Printf("[%s] VALUE_TYPE_INT8U_1BYTE StatsMaxValue[%d]\n", __FUNCTION__, *((INT8U *)StatsMaxValue ));
				USART1Printf("[%s] VALUE_TYPE_INT8U_1BYTE StatsMinValue[%d]\n", __FUNCTION__, *((INT8U *)StatsMinValue ));
#endif /* NEVER */
			}			
			//USART1Printf("[%s] VALUE_TYPE_INT8U_1BYTE StatsValue[%d]\n", __FUNCTION__, *((INT8U *)SrcValue));
			//USART1Printf("[%s] VALUE_TYPE_INT8U_1BYTE Average[%d]\n", __FUNCTION__, (float)(*Average));
			//USART1Printf("[%s] VALUE_TYPE_INT8U_1BYTE Ret[%d]\n", __FUNCTION__, *((INT8U *)StatsAvgValue ));
		break;

		case VALUE_TYPE_INT8S_1BYTE:
			*Average = ( (float)((g_SysSts->StatsAvgCnt - 1) * *Average) + (float)(*((INT8S *)SrcValue)) ) / (float)(g_SysSts->StatsAvgCnt);
			*((INT8S *)StatsAvgValue ) = (INT8S)(*Average);

			if (g_SysSts->StatsAvgCnt == 1)	//First Max, Min Value Update
			{
				*((INT8S *)StatsMaxValue) = *((INT8S *)SrcValue);//(INT8S)(*Average);	//Max
				*((INT8S *)StatsMinValue) = *((INT8S *)SrcValue);//(INT8S)(*Average);	//Min
			}	
			else
			{
					 if ( *((INT8S *)SrcValue) > *((INT8S *)StatsMaxValue) ) *((INT8S *)StatsMaxValue) = *((INT8S *)SrcValue);//(INT8S)(*Average);	//Max
				else if ( *((INT8S *)SrcValue) < *((INT8S *)StatsMinValue) ) *((INT8S *)StatsMinValue) = *((INT8S *)SrcValue);//(INT8S)(*Average);	//Min
			}
			
			if (DebugOn != FALSE)
			{
				fw_dbg(D_INFO,",[%-30s], Inx:%04d, CUR %d, AVG %d, MAX %d, MIN %d\n", TypeStr, g_SysSts->StatsAvgCnt, *((INT8S *)SrcValue), *((INT8S *)StatsAvgValue), *((INT8S *)StatsMaxValue), *((INT8S *)StatsMinValue));
#ifdef NEVER
				USART1Printf("[%s] VALUE_TYPE_INT8S_1BYTE SrcValue[%d]\n", __FUNCTION__, *((INT8S *)SrcValue));
				USART1Printf("[%s] VALUE_TYPE_INT8S_1BYTE Average[%f]\n", __FUNCTION__, (float)(*Average));
				
				USART1Printf("[%s] VALUE_TYPE_INT8S_1BYTE StatsAvgValue[%d]\n", __FUNCTION__, *((INT8S *)StatsAvgValue ));
				USART1Printf("[%s] VALUE_TYPE_INT8S_1BYTE StatsMaxValue[%d]\n", __FUNCTION__, *((INT8S *)StatsMaxValue ));
				USART1Printf("[%s] VALUE_TYPE_INT8S_1BYTE StatsMinValue[%d]\n", __FUNCTION__, *((INT8S *)StatsMinValue ));
#endif /* NEVER */
			}
		break;
		
		case VALUE_TYPE_INT8U_2BYTE:		//정수부, 소수부 
			//Src
			UCovertSrcData = (INT8U)(*((INT8U *)SrcValue));
			UCovertSrcData = UCovertSrcData * 10L;
			UCovertSrcData = UCovertSrcData + (INT8U)(*((INT8U *)SrcValue+1));
			//MAX
			UCovertMaxData = (INT8U)(*((INT8U *)StatsMaxValue));
			UCovertMaxData = UCovertMaxData * 10L;
			UCovertMaxData = UCovertMaxData + (INT8U)(*((INT8U *)StatsMaxValue+1));
			//MIN
			UCovertMinData = (INT8U)(*((INT8U *)StatsMinValue));
			UCovertMinData = UCovertMinData * 10L;
			UCovertMinData = UCovertMinData + (INT8U)(*((INT8U *)StatsMinValue+1));
			
			*Average = ( (float)((g_SysSts->StatsAvgCnt - 1) * *Average) + (float)UCovertSrcData ) / (float)(g_SysSts->StatsAvgCnt);

			if (g_SysSts->StatsAvgCnt == 1)	//First Max, Min Value Update
			{	
				//Max
				*((INT8U *)StatsMaxValue + 0) = (INT8U)(UCovertSrcData / 10L);	//(UCovertSrcData >> 8);
				*((INT8U *)StatsMaxValue + 1) = (INT8U)(UCovertSrcData % 10L);	//UCovertSrcData;

				//Min
				*((INT8U *)StatsMinValue + 0) = (INT8U)(UCovertSrcData / 10L);	//(UCovertSrcData >> 8);
				*((INT8U *)StatsMinValue + 1) = (INT8U)(UCovertSrcData % 10L);	//UCovertSrcData;
			}	
			else
			{
				//Max
				if ( UCovertSrcData > UCovertMaxData )
				{
					//MAX
					*((INT8U *)StatsMaxValue + 0) = (INT8U)(UCovertSrcData / 10L);	//(UCovertSrcData >> 8);
					*((INT8U *)StatsMaxValue + 1) = (INT8U)(UCovertSrcData % 10L);	//UCovertSrcData;
				}
				else if ( UCovertSrcData < UCovertMinData )
				{
					//MAX
					*((INT8U *)StatsMinValue + 0) = (INT8U)(UCovertSrcData / 10L);	//(UCovertSrcData >> 8);
					*((INT8U *)StatsMinValue + 1) = (INT8U)(UCovertSrcData % 10L);	//UCovertSrcData;
				}
			}

			//AVG
			*((INT8U *)StatsAvgValue + 0) = (INT8U)((INT16U)(*Average) / 10L);	//((INT16U)(*Average) >> 8);
			*((INT8U *)StatsAvgValue + 1) = (INT8U)((INT16U)(*Average) % 10L);	//((INT16U)(*Average));

			
			if (DebugOn != FALSE)
			{
				fw_dbg(D_INFO,",[%-30s], Inx:%04d, CUR %d, AVG %d, MAX %d, MIN %d\n", TypeStr, g_SysSts->StatsAvgCnt, UCovertSrcData, 
					(INT16U)((*((INT8U *)StatsAvgValue + 0) * 10L) | *((INT8U *)StatsAvgValue + 1)),
					(INT16U)((*((INT8U *)StatsMaxValue + 0) * 10L) | *((INT8U *)StatsMaxValue + 1)), 
					(INT16U)((*((INT8U *)StatsMinValue + 0) * 10L) | *((INT8U *)StatsMinValue + 1)));
#ifdef NEVER
				USART1Printf("[%s] VALUE_TYPE_INT8U_2BYTE SrcValue[%d.%d], [%d]\n", __FUNCTION__, *((INT8U *)SrcValue + 0), *((INT8U *)SrcValue + 1), UCovertSrcData);
				USART1Printf("[%s] VALUE_TYPE_INT8U_2BYTE Average[%f]\n", __FUNCTION__, (float)(*Average));
				USART1Printf("[%s] VALUE_TYPE_INT8U_2BYTE StatsAvgValue[0x%02x][0x%02x] [%d]\n", __FUNCTION__, *((INT8U *)StatsAvgValue + 0), *((INT8U *)StatsAvgValue + 1), (INT16U)((*((INT8U *)StatsAvgValue + 0) * 10L) | *((INT8U *)StatsAvgValue + 1)) );
				USART1Printf("[%s] VALUE_TYPE_INT8U_2BYTE StatsMaxValue[0x%02x][0x%02x] [%d]\n", __FUNCTION__, *((INT8U *)StatsMaxValue + 0), *((INT8U *)StatsMaxValue + 1), (INT16U)((*((INT8U *)StatsMaxValue + 0) * 10L) | *((INT8U *)StatsMaxValue + 1)) );
				USART1Printf("[%s] VALUE_TYPE_INT8U_2BYTE StatsMinValue[0x%02x][0x%02x] [%d]\n", __FUNCTION__, *((INT8U *)StatsMinValue + 0), *((INT8U *)StatsMinValue + 1), (INT16U)((*((INT8U *)StatsMinValue + 0) * 10L) | *((INT8U *)StatsMinValue + 1)) );
#endif /* NEVER */
			}			
		break;
#if 1
		case VALUE_TYPE_INT8S_2BYTE:		//정수부, 소수부 
			//Src
			SCovertSrcData = (INT8S)(*((INT8S *)SrcValue));
			SCovertSrcData = SCovertSrcData * 10L;
			SCovertSrcData = SCovertSrcData + (INT8S)(*((INT8S *)SrcValue+1));
			//MAX
			SCovertMaxData = (INT8S)(*((INT8S *)StatsMaxValue));
			SCovertMaxData = SCovertMaxData * 10L;
			SCovertMaxData = SCovertMaxData + (INT8S)(*((INT8S *)StatsMaxValue+1));
			//MIN
			SCovertMinData = (INT8S)(*((INT8S *)StatsMinValue));
			SCovertMinData = SCovertMinData * 10L;
			SCovertMinData = SCovertMinData + (INT8S)(*((INT8S *)StatsMinValue+1));
			
			*Average = ( (float)((g_SysSts->StatsAvgCnt - 1) * *Average) + (float)SCovertSrcData ) / (float)(g_SysSts->StatsAvgCnt);

			if (g_SysSts->StatsAvgCnt == 1)	//First Max, Min Value Update
			{	
				//Max
				*((INT8S *)StatsMaxValue + 0) = (INT8S)(SCovertSrcData / 10L);
				*((INT8S *)StatsMaxValue + 1) = (INT8S)(SCovertSrcData % 10L);

				//Min
				*((INT8S *)StatsMinValue + 0) = (INT8S)(SCovertSrcData / 10L);
				*((INT8S *)StatsMinValue + 1) = (INT8S)(SCovertSrcData % 10L);
			}	
			else
			{
				//Max
				if ( SCovertSrcData > SCovertMaxData )
				{
					//MAX
					*((INT8S *)StatsMaxValue + 0) = (INT8S)(SCovertSrcData / 10L);
					*((INT8S *)StatsMaxValue + 1) = (INT8S)(SCovertSrcData % 10L);
				}
				else if ( SCovertSrcData < SCovertMinData )
				{
					//MAX
					*((INT8S *)StatsMinValue + 0) = (INT8S)(SCovertSrcData / 10L);	
					*((INT8S *)StatsMinValue + 1) = (INT8S)(SCovertSrcData % 10L);
				}
			}

			//AVG
			*((INT8S *)StatsAvgValue + 0) = (INT8S)((INT16S)(*Average) / 10L);
			*((INT8S *)StatsAvgValue + 1) = (INT8S)((INT16S)(*Average) % 10L);

			
			if (DebugOn != FALSE)
			{
				fw_dbg(D_INFO,",[%-30s], Inx:%04d, CUR %d, AVG %d, MAX %d, MIN %d\n", TypeStr, g_SysSts->StatsAvgCnt, SCovertSrcData, 
					(INT16S)(((INT16S)(*((INT8S *)StatsAvgValue + 0)) * 10L) + (INT16S)(*((INT8S *)StatsAvgValue + 1))),
					(INT16S)(((INT16S)(*((INT8S *)StatsMaxValue + 0)) * 10L) + (INT16S)(*((INT8S *)StatsMaxValue + 1))), 
					(INT16S)(((INT16S)(*((INT8S *)StatsMinValue + 0)) * 10L) + (INT16S)(*((INT8S *)StatsMinValue + 1))));
#ifdef NEVER
				USART1Printf("[%s] VALUE_TYPE_INT8S_2BYTE SrcValue[%d.%d], [%d]\n", __FUNCTION__, *((INT8S *)SrcValue + 0), *((INT8S *)SrcValue + 1), SCovertSrcData);
				USART1Printf("[%s] VALUE_TYPE_INT8S_2BYTE Average[%f]\n", __FUNCTION__, (float)(*Average));
				USART1Printf("[%s] VALUE_TYPE_INT8S_2BYTE StatsAvgValue[0x%02x][0x%02x] [%d]\n", __FUNCTION__, *((INT8S *)StatsAvgValue + 0), *((INT8S *)StatsAvgValue + 1), (INT16S)((*((INT8U *)StatsAvgValue + 0) * 10L) | *((INT8U *)StatsAvgValue + 1)) );
				USART1Printf("[%s] VALUE_TYPE_INT8S_2BYTE StatsMaxValue[0x%02x][0x%02x] [%d]\n", __FUNCTION__, *((INT8S *)StatsMaxValue + 0), *((INT8S *)StatsMaxValue + 1), (INT16S)((*((INT8U *)StatsMaxValue + 0) * 10L) | *((INT8U *)StatsMaxValue + 1)) );
				USART1Printf("[%s] VALUE_TYPE_INT8S_2BYTE StatsMinValue[0x%02x][0x%02x] [%d]\n", __FUNCTION__, *((INT8S *)StatsMinValue + 0), *((INT8S *)StatsMinValue + 1), (INT16S)((*((INT8U *)StatsMinValue + 0) * 10L) | *((INT8U *)StatsMinValue + 1)) );
#endif /* NEVER */
			}
		break;
#endif /* NEVER */

		case VALUE_TYPE_INT16U:		//
			//Src
			UCovertSrcData = (INT16U)( (*((INT8U *)SrcValue) << 8) | (*((INT8U *)SrcValue+1)) );
			//MAX
			UCovertMaxData = (INT16U)( (*((INT8U *)StatsMaxValue) << 8) | (*((INT8U *)StatsMaxValue+1)) );
			//MIN
			UCovertMinData = (INT16U)( (*((INT8U *)StatsMinValue) << 8) | (*((INT8U *)StatsMinValue+1)) );
			
			*Average = ( (float)((g_SysSts->StatsAvgCnt - 1) * *Average) + (float)UCovertSrcData ) / (float)(g_SysSts->StatsAvgCnt);

			if (g_SysSts->StatsAvgCnt == 1)	//First Max, Min Value Update
			{	
				//Max
				*((INT8U *)StatsMaxValue + 0) = (UCovertSrcData >> 8);
				*((INT8U *)StatsMaxValue + 1) = UCovertSrcData;

				//Min
				*((INT8U *)StatsMinValue + 0) = (UCovertSrcData >> 8);
				*((INT8U *)StatsMinValue + 1) = UCovertSrcData;
			}	
			else
			{
				//Max
				if ( UCovertSrcData > UCovertMaxData )
				{
					//MAX
					*((INT8U *)StatsMaxValue + 0) = (UCovertSrcData >> 8);
					*((INT8U *)StatsMaxValue + 1) = UCovertSrcData;
				}
				else if ( UCovertSrcData < UCovertMinData )
				{
					//MAX
					*((INT8U *)StatsMinValue + 0) = (UCovertSrcData >> 8);
					*((INT8U *)StatsMinValue + 1) = UCovertSrcData;
				}
			}

			//AVG
			*((INT8U *)StatsAvgValue + 0) = ((INT16U)(*Average) >> 8);
			*((INT8U *)StatsAvgValue + 1) = ((INT16U)(*Average));

			
			if (DebugOn != FALSE)
			{
				fw_dbg(D_INFO,",[%-30s], Inx:%04d, CUR %d, AVG %d, MAX %d, MIN %d\n", TypeStr, g_SysSts->StatsAvgCnt, UCovertSrcData, 
					(INT16U)(((INT16U)(*((INT8U *)StatsAvgValue + 0)) << 8) + (INT16U)(*((INT8U *)StatsAvgValue + 1))),
					(INT16U)(((INT16U)(*((INT8U *)StatsMaxValue + 0)) << 8) + (INT16U)(*((INT8U *)StatsMaxValue + 1))), 
					(INT16U)(((INT16U)(*((INT8U *)StatsMinValue + 0)) << 8) + (INT16U)(*((INT8U *)StatsMinValue + 1))));
#ifdef NEVER
				USART1Printf("[%s] VALUE_TYPE_INT8U_2BYTE SrcValue[0x%02x][0x%02x], [%d]\n", __FUNCTION__, *((INT8U *)SrcValue + 0), *((INT8U *)SrcValue + 1), UCovertSrcData);
				USART1Printf("[%s] VALUE_TYPE_INT8U_2BYTE Average[%f]\n", __FUNCTION__, (float)(*Average));
				USART1Printf("[%s] VALUE_TYPE_INT8U_2BYTE StatsAvgValue[0x%02x][0x%02x] [%d]\n", __FUNCTION__, *((INT8U *)StatsAvgValue + 0), *((INT8U *)StatsAvgValue + 1), (INT16U)((*((INT8U *)StatsAvgValue + 0) << 8) | *((INT8U *)StatsAvgValue + 1)) );
				USART1Printf("[%s] VALUE_TYPE_INT8U_2BYTE StatsMaxValue[0x%02x][0x%02x] [%d]\n", __FUNCTION__, *((INT8U *)StatsMaxValue + 0), *((INT8U *)StatsMaxValue + 1), (INT16U)((*((INT8U *)StatsMaxValue + 0) << 8) | *((INT8U *)StatsMaxValue + 1)) );
				USART1Printf("[%s] VALUE_TYPE_INT8U_2BYTE StatsMinValue[0x%02x][0x%02x] [%d]\n", __FUNCTION__, *((INT8U *)StatsMinValue + 0), *((INT8U *)StatsMinValue + 1), (INT16U)((*((INT8U *)StatsMinValue + 0) << 8) | *((INT8U *)StatsMinValue + 1)) );
#endif /* NEVER */
			}			
		break;

		case VALUE_TYPE_INT16S:		//
			//Src
			SCovertSrcData = (INT16S)( (*((INT8S *)SrcValue) << 8) | (*((INT8S *)SrcValue+1)) );
			//MAX
			SCovertMaxData = (INT16S)( (*((INT8S *)StatsMaxValue) << 8) | (*((INT8S *)StatsMaxValue+1)) );
			//MIN
			SCovertMinData = (INT16S)( (*((INT8S *)StatsMinValue) << 8) | (*((INT8S *)StatsMinValue+1)) );
			
			*Average = ( (float)((g_SysSts->StatsAvgCnt - 1) * *Average) + (float)SCovertSrcData ) / (float)(g_SysSts->StatsAvgCnt);

			if (g_SysSts->StatsAvgCnt == 1)	//First Max, Min Value Update
			{	
				//Max
				*((INT8S *)StatsMaxValue + 0) = (SCovertSrcData >> 8);
				*((INT8S *)StatsMaxValue + 1) = SCovertSrcData;

				//Min
				*((INT8S *)StatsMinValue + 0) = (SCovertSrcData >> 8);
				*((INT8S *)StatsMinValue + 1) = SCovertSrcData;
			}	
			else
			{
				//Max
				if ( SCovertSrcData > SCovertMaxData )
				{
					//MAX
					*((INT8S *)StatsMaxValue + 0) = (SCovertSrcData >> 8);
					*((INT8S *)StatsMaxValue + 1) = SCovertSrcData;
				}
				else if ( SCovertSrcData < SCovertMinData )
				{
					//MAX
					*((INT8S *)StatsMinValue + 0) = (SCovertSrcData >> 8);
					*((INT8S *)StatsMinValue + 1) = SCovertSrcData;
				}
			}

			//AVG
			*((INT8S *)StatsAvgValue + 0) = ((INT16S)(*Average) >> 8);
			*((INT8S *)StatsAvgValue + 1) = ((INT16S)(*Average));

			
			if (DebugOn != FALSE)
			{
				fw_dbg(D_INFO,",[%-30s], Inx:%04d, CUR %d, AVG %d, MAX %d, MIN %d\n", TypeStr, g_SysSts->StatsAvgCnt, SCovertSrcData, 
					(INT16S)((*((INT8U *)StatsAvgValue + 0) << 8) | *((INT8U *)StatsAvgValue + 1)),
					(INT16S)((*((INT8U *)StatsMaxValue + 0) << 8) | *((INT8U *)StatsMaxValue + 1)), 
					(INT16S)((*((INT8U *)StatsMinValue + 0) << 8) | *((INT8U *)StatsMinValue + 1)));
#ifdef NEVER
				USART1Printf("[%s] VALUE_TYPE_INT8U_2BYTE SrcValue[0x%02x][0x%02x], [%d]\n", __FUNCTION__, *((INT8S *)SrcValue + 0), *((INT8S *)SrcValue + 1), SCovertSrcData);
				USART1Printf("[%s] VALUE_TYPE_INT8U_2BYTE Average[%f]\n", __FUNCTION__, (float)(*Average));
				USART1Printf("[%s] VALUE_TYPE_INT8U_2BYTE StatsAvgValue[0x%02x][0x%02x] [%d]\n", __FUNCTION__, *((INT8S *)StatsAvgValue + 0), *((INT8S *)StatsAvgValue + 1), (INT16S)((*((INT8U *)StatsAvgValue + 0) << 8) | *((INT8U *)StatsAvgValue + 1)) );
				USART1Printf("[%s] VALUE_TYPE_INT8U_2BYTE StatsMaxValue[0x%02x][0x%02x] [%d]\n", __FUNCTION__, *((INT8S *)StatsMaxValue + 0), *((INT8S *)StatsMaxValue + 1), (INT16S)((*((INT8U *)StatsMaxValue + 0) << 8) | *((INT8U *)StatsMaxValue + 1)) );
				USART1Printf("[%s] VALUE_TYPE_INT8U_2BYTE StatsMinValue[0x%02x][0x%02x] [%d]\n", __FUNCTION__, *((INT8S *)StatsMinValue + 0), *((INT8S *)StatsMinValue + 1), (INT16S)((*((INT8U *)StatsMinValue + 0) << 8) | *((INT8U *)StatsMinValue + 1)) );
#endif /* NEVER */
			}			
		break;		

		case VALUE_TYPE_INT32U:			//2018-11-16
			//Src
			U32CovertSrcData = (INT32U)( (*((INT8U *)SrcValue) << 24) | (*((INT8U *)SrcValue+1) << 16) | (*((INT8U *)SrcValue+2) << 8) | (*((INT8U *)SrcValue+3)) );
			//MAX
			U32CovertMaxData = (INT32U)( (*((INT8U *)StatsMaxValue) << 24) | (*((INT8U *)StatsMaxValue+1) << 16) | (*((INT8U *)StatsMaxValue+2) << 8) | (*((INT8U *)StatsMaxValue+3)) );
			//MIN
			U32CovertMinData = (INT32U)( (*((INT8U *)StatsMinValue) << 24) | (*((INT8U *)StatsMinValue+1) << 16) | (*((INT8U *)StatsMinValue+2) << 8) | (*((INT8U *)StatsMinValue+3)) );
			
			*Average = ( (float)((g_SysSts->StatsAvgCnt - 1) * *Average) + (float)U32CovertSrcData ) / (float)(g_SysSts->StatsAvgCnt);

			if (g_SysSts->StatsAvgCnt == 1)	//First Max, Min Value Update
			{	
				//Max
				*((INT8U *)StatsMaxValue + 0) = (U32CovertSrcData >> 24);
				*((INT8U *)StatsMaxValue + 1) = (U32CovertSrcData >> 16);
				*((INT8U *)StatsMaxValue + 2) = (U32CovertSrcData >> 8);
				*((INT8U *)StatsMaxValue + 3) = U32CovertSrcData;

				//Min
				*((INT8U *)StatsMinValue + 0) = (U32CovertSrcData >> 24);
				*((INT8U *)StatsMinValue + 1) = (U32CovertSrcData >> 16);
				*((INT8U *)StatsMinValue + 2) = (U32CovertSrcData >> 8);
				*((INT8U *)StatsMinValue + 3) = U32CovertSrcData;
			}	
			else
			{
				//Max
				if ( U32CovertSrcData > U32CovertMaxData )
				{
					//MAX
					*((INT8U *)StatsMaxValue + 0) = (U32CovertSrcData >> 24);
					*((INT8U *)StatsMaxValue + 1) = (U32CovertSrcData >> 16);
					*((INT8U *)StatsMaxValue + 2) = (U32CovertSrcData >> 8);
					*((INT8U *)StatsMaxValue + 3) = U32CovertSrcData;
				}
				else if ( U32CovertSrcData < U32CovertMinData )
				{
					//MAX
					*((INT8U *)StatsMinValue + 0) = (U32CovertSrcData >> 24);
					*((INT8U *)StatsMinValue + 1) = (U32CovertSrcData >> 16);
					*((INT8U *)StatsMinValue + 2) = (U32CovertSrcData >> 8);
					*((INT8U *)StatsMinValue + 3) = U32CovertSrcData;
				}
			}

			//AVG
			*((INT8U *)StatsAvgValue + 0) = ((INT32U)(*Average) >> 24);
			*((INT8U *)StatsAvgValue + 1) = ((INT32U)(*Average) >> 16);
			*((INT8U *)StatsAvgValue + 2) = ((INT32U)(*Average) >> 8);
			*((INT8U *)StatsAvgValue + 3) = ((INT32U)(*Average));

			
			if (DebugOn != FALSE)
			{
				fw_dbg(D_INFO,",[%-30s], Inx:%04d, CUR %d, AVG %d, MAX %d, MIN %d\n", TypeStr, g_SysSts->StatsAvgCnt, U32CovertSrcData, 
					(INT32U)( ((INT32U)(*((INT8U *)StatsAvgValue + 0)) << 24) + ((INT32U)(*((INT8U *)StatsAvgValue + 0)) << 16) + ((INT32U)(*((INT8U *)StatsAvgValue + 0)) << 8) + (INT32U)(*((INT8U *)StatsAvgValue + 1))),
					(INT32U)( ((INT32U)(*((INT8U *)StatsMaxValue + 0)) << 24) + ((INT32U)(*((INT8U *)StatsMaxValue + 0)) << 16) + ((INT32U)(*((INT8U *)StatsMaxValue + 0)) << 8) + (INT32U)(*((INT8U *)StatsMaxValue + 1))), 
					(INT32U)( ((INT32U)(*((INT8U *)StatsMinValue + 0)) << 24) + ((INT32U)(*((INT8U *)StatsMinValue + 0)) << 16) + ((INT32U)(*((INT8U *)StatsMinValue + 0)) << 8) + (INT32U)(*((INT8U *)StatsMinValue + 1))));

#ifdef NEVER
				USART1Printf("[%s] VALUE_TYPE_INT8U_2BYTE SrcValue[0x%02x][0x%02x], [%d]\n", __FUNCTION__, *((INT8U *)SrcValue + 0), *((INT8U *)SrcValue + 1), U32CovertSrcData);
				USART1Printf("[%s] VALUE_TYPE_INT8U_2BYTE Average[%f]\n", __FUNCTION__, (float)(*Average));
				USART1Printf("[%s] VALUE_TYPE_INT8U_2BYTE StatsAvgValue[0x%02x][0x%02x] [%d]\n", __FUNCTION__, *((INT8U *)StatsAvgValue + 0), *((INT8U *)StatsAvgValue + 1), (INT16U)((*((INT8U *)StatsAvgValue + 0) << 8) | *((INT8U *)StatsAvgValue + 1)) );
				USART1Printf("[%s] VALUE_TYPE_INT8U_2BYTE StatsMaxValue[0x%02x][0x%02x] [%d]\n", __FUNCTION__, *((INT8U *)StatsMaxValue + 0), *((INT8U *)StatsMaxValue + 1), (INT16U)((*((INT8U *)StatsMaxValue + 0) << 8) | *((INT8U *)StatsMaxValue + 1)) );
				USART1Printf("[%s] VALUE_TYPE_INT8U_2BYTE StatsMinValue[0x%02x][0x%02x] [%d]\n", __FUNCTION__, *((INT8U *)StatsMinValue + 0), *((INT8U *)StatsMinValue + 1), (INT16U)((*((INT8U *)StatsMinValue + 0) << 8) | *((INT8U *)StatsMinValue + 1)) );
#endif /* NEVER */
			}			
		break;

		default:
		 return;
	}
}

void SimCumulativeAvgFunc(INT8U Type, void *SrcValue, void *StatsAvgValue, void *StatsMaxValue, void *StatsMinValue, float *Average, INT8U DebugOn, char *TypeStr)
{
	INT16U UCovertSrcData = 0;
	INT16U UCovertMaxData = 0;
	INT16U UCovertMinData = 0;
	INT16S SCovertSrcData = 0;
	INT16S SCovertMaxData = 0;
	INT16S SCovertMinData = 0;
	INT32U U32CovertSrcData = 0;	//2018-11-16
	INT32U U32CovertMaxData = 0;	//2018-11-16
	INT32U U32CovertMinData = 0;	//2018-11-16

	DebugOn = FALSE;
	//Average dobule X Board Reset
	switch(Type)
	{
		case VALUE_TYPE_INT8U_1BYTE:
			*Average = ( (float)((g_CurrSimStatsSts->StatsAvgCnt - 1) * *Average) + (float)(*((INT8U *)SrcValue)) ) / (float)(g_CurrSimStatsSts->StatsAvgCnt);
			*((INT8U *)StatsAvgValue ) = (INT8U)(*Average);

			if (g_CurrSimStatsSts->StatsAvgCnt == 1)	//First Max, Min Value Update
			{
				*((INT8U *)StatsMaxValue) = *((INT8U *)SrcValue);	//Max
				*((INT8U *)StatsMinValue) = *((INT8U *)SrcValue);	//Min
			}	
			else
			{
					 if ( *((INT8U *)SrcValue) > *((INT8U *)StatsMaxValue) ) *((INT8U *)StatsMaxValue) = *((INT8U *)SrcValue);	//Max
				else if ( *((INT8U *)SrcValue) < *((INT8U *)StatsMinValue) ) *((INT8U *)StatsMinValue) = *((INT8U *)SrcValue);	//Min
			}			
			if (DebugOn != FALSE)
			{

				fw_dbg(D_INFO,",[%-30s], Inx:%04d, CUR %d, AVG %d, MAX %d, MIN %d\n", TypeStr, g_CurrSimStatsSts->StatsAvgCnt, *((INT8U *)SrcValue), *((INT8U *)StatsAvgValue), *((INT8U *)StatsMaxValue), *((INT8U *)StatsMinValue));
#ifdef NEVER
				USART1Printf("[%s] VALUE_TYPE_INT8U_1BYTE SrcValue[%d]\n", __FUNCTION__, *((INT8U *)SrcValue));
				USART1Printf("[%s] VALUE_TYPE_INT8U_1BYTE Average[%f]\n", __FUNCTION__, (float)(*Average));
				
				USART1Printf("[%s] VALUE_TYPE_INT8U_1BYTE StatsAvgValue[%d]\n", __FUNCTION__, *((INT8U *)StatsAvgValue ));
				USART1Printf("[%s] VALUE_TYPE_INT8U_1BYTE StatsMaxValue[%d]\n", __FUNCTION__, *((INT8U *)StatsMaxValue ));
				USART1Printf("[%s] VALUE_TYPE_INT8U_1BYTE StatsMinValue[%d]\n", __FUNCTION__, *((INT8U *)StatsMinValue ));
#endif /* NEVER */
			}			
			//USART1Printf("[%s] VALUE_TYPE_INT8U_1BYTE StatsValue[%d]\n", __FUNCTION__, *((INT8U *)SrcValue));
			//USART1Printf("[%s] VALUE_TYPE_INT8U_1BYTE Average[%d]\n", __FUNCTION__, (float)(*Average));
			//USART1Printf("[%s] VALUE_TYPE_INT8U_1BYTE Ret[%d]\n", __FUNCTION__, *((INT8U *)StatsAvgValue ));
		break;

		case VALUE_TYPE_INT8S_1BYTE:
			*Average = ( (float)((g_CurrSimStatsSts->StatsAvgCnt - 1) * *Average) + (float)(*((INT8S *)SrcValue)) ) / (float)(g_CurrSimStatsSts->StatsAvgCnt);
			*((INT8S *)StatsAvgValue ) = (INT8S)(*Average);

			if (g_CurrSimStatsSts->StatsAvgCnt == 1)	//First Max, Min Value Update
			{
				*((INT8S *)StatsMaxValue) = *((INT8S *)SrcValue);//(INT8S)(*Average);	//Max
				*((INT8S *)StatsMinValue) = *((INT8S *)SrcValue);//(INT8S)(*Average);	//Min
			}	
			else
			{
					 if ( *((INT8S *)SrcValue) > *((INT8S *)StatsMaxValue) ) *((INT8S *)StatsMaxValue) = *((INT8S *)SrcValue);//(INT8S)(*Average);	//Max
				else if ( *((INT8S *)SrcValue) < *((INT8S *)StatsMinValue) ) *((INT8S *)StatsMinValue) = *((INT8S *)SrcValue);//(INT8S)(*Average);	//Min
			}
			
			if (DebugOn != FALSE)
			{
				fw_dbg(D_INFO,",[%-30s], Inx:%04d, CUR %d, AVG %d, MAX %d, MIN %d\n", TypeStr, g_CurrSimStatsSts->StatsAvgCnt, *((INT8S *)SrcValue), *((INT8S *)StatsAvgValue), *((INT8S *)StatsMaxValue), *((INT8S *)StatsMinValue));
#ifdef NEVER
				USART1Printf("[%s] VALUE_TYPE_INT8S_1BYTE SrcValue[%d]\n", __FUNCTION__, *((INT8S *)SrcValue));
				USART1Printf("[%s] VALUE_TYPE_INT8S_1BYTE Average[%f]\n", __FUNCTION__, (float)(*Average));
				
				USART1Printf("[%s] VALUE_TYPE_INT8S_1BYTE StatsAvgValue[%d]\n", __FUNCTION__, *((INT8S *)StatsAvgValue ));
				USART1Printf("[%s] VALUE_TYPE_INT8S_1BYTE StatsMaxValue[%d]\n", __FUNCTION__, *((INT8S *)StatsMaxValue ));
				USART1Printf("[%s] VALUE_TYPE_INT8S_1BYTE StatsMinValue[%d]\n", __FUNCTION__, *((INT8S *)StatsMinValue ));
#endif /* NEVER */
			}
		break;
		
		case VALUE_TYPE_INT8U_2BYTE:		//정수부, 소수부 
			//Src
			UCovertSrcData = (INT8U)(*((INT8U *)SrcValue));
			UCovertSrcData = UCovertSrcData * 10L;
			UCovertSrcData = UCovertSrcData + (INT8U)(*((INT8U *)SrcValue+1));
			//MAX
			UCovertMaxData = (INT8U)(*((INT8U *)StatsMaxValue));
			UCovertMaxData = UCovertMaxData * 10L;
			UCovertMaxData = UCovertMaxData + (INT8U)(*((INT8U *)StatsMaxValue+1));
			//MIN
			UCovertMinData = (INT8U)(*((INT8U *)StatsMinValue));
			UCovertMinData = UCovertMinData * 10L;
			UCovertMinData = UCovertMinData + (INT8U)(*((INT8U *)StatsMinValue+1));
			
			*Average = ( (float)((g_CurrSimStatsSts->StatsAvgCnt - 1) * *Average) + (float)UCovertSrcData ) / (float)(g_CurrSimStatsSts->StatsAvgCnt);

			if (g_CurrSimStatsSts->StatsAvgCnt == 1)	//First Max, Min Value Update
			{	
				//Max
				*((INT8U *)StatsMaxValue + 0) = (INT8U)(UCovertSrcData / 10L);	//(UCovertSrcData >> 8);
				*((INT8U *)StatsMaxValue + 1) = (INT8U)(UCovertSrcData % 10L);	//UCovertSrcData;

				//Min
				*((INT8U *)StatsMinValue + 0) = (INT8U)(UCovertSrcData / 10L);	//(UCovertSrcData >> 8);
				*((INT8U *)StatsMinValue + 1) = (INT8U)(UCovertSrcData % 10L);	//UCovertSrcData;
			}	
			else
			{
				//Max
				if ( UCovertSrcData > UCovertMaxData )
				{
					//MAX
					*((INT8U *)StatsMaxValue + 0) = (INT8U)(UCovertSrcData / 10L);	//(UCovertSrcData >> 8);
					*((INT8U *)StatsMaxValue + 1) = (INT8U)(UCovertSrcData % 10L);	//UCovertSrcData;
				}
				else if ( UCovertSrcData < UCovertMinData )
				{
					//MAX
					*((INT8U *)StatsMinValue + 0) = (INT8U)(UCovertSrcData / 10L);	//(UCovertSrcData >> 8);
					*((INT8U *)StatsMinValue + 1) = (INT8U)(UCovertSrcData % 10L);	//UCovertSrcData;
				}
			}

			//AVG
			*((INT8U *)StatsAvgValue + 0) = (INT8U)((INT16U)(*Average) / 10L);	//((INT16U)(*Average) >> 8);
			*((INT8U *)StatsAvgValue + 1) = (INT8U)((INT16U)(*Average) % 10L);	//((INT16U)(*Average));

			
			if (DebugOn != FALSE)
			{
				fw_dbg(D_INFO,",[%-30s], Inx:%04d, CUR %d, AVG %d, MAX %d, MIN %d\n", TypeStr, g_CurrSimStatsSts->StatsAvgCnt, UCovertSrcData, 
					(INT16U)((*((INT8U *)StatsAvgValue + 0) * 10L) | *((INT8U *)StatsAvgValue + 1)),
					(INT16U)((*((INT8U *)StatsMaxValue + 0) * 10L) | *((INT8U *)StatsMaxValue + 1)), 
					(INT16U)((*((INT8U *)StatsMinValue + 0) * 10L) | *((INT8U *)StatsMinValue + 1)));
#ifdef NEVER
				USART1Printf("[%s] VALUE_TYPE_INT8U_2BYTE SrcValue[%d.%d], [%d]\n", __FUNCTION__, *((INT8U *)SrcValue + 0), *((INT8U *)SrcValue + 1), UCovertSrcData);
				USART1Printf("[%s] VALUE_TYPE_INT8U_2BYTE Average[%f]\n", __FUNCTION__, (float)(*Average));
				USART1Printf("[%s] VALUE_TYPE_INT8U_2BYTE StatsAvgValue[0x%02x][0x%02x] [%d]\n", __FUNCTION__, *((INT8U *)StatsAvgValue + 0), *((INT8U *)StatsAvgValue + 1), (INT16U)((*((INT8U *)StatsAvgValue + 0) * 10L) | *((INT8U *)StatsAvgValue + 1)) );
				USART1Printf("[%s] VALUE_TYPE_INT8U_2BYTE StatsMaxValue[0x%02x][0x%02x] [%d]\n", __FUNCTION__, *((INT8U *)StatsMaxValue + 0), *((INT8U *)StatsMaxValue + 1), (INT16U)((*((INT8U *)StatsMaxValue + 0) * 10L) | *((INT8U *)StatsMaxValue + 1)) );
				USART1Printf("[%s] VALUE_TYPE_INT8U_2BYTE StatsMinValue[0x%02x][0x%02x] [%d]\n", __FUNCTION__, *((INT8U *)StatsMinValue + 0), *((INT8U *)StatsMinValue + 1), (INT16U)((*((INT8U *)StatsMinValue + 0) * 10L) | *((INT8U *)StatsMinValue + 1)) );
#endif /* NEVER */
			}			
		break;
#if 1
		case VALUE_TYPE_INT8S_2BYTE:		//정수부, 소수부 
			//Src
			SCovertSrcData = (INT8S)(*((INT8S *)SrcValue));
			SCovertSrcData = SCovertSrcData * 10L;
			SCovertSrcData = SCovertSrcData + (INT8S)(*((INT8S *)SrcValue+1));
			//MAX
			SCovertMaxData = (INT8S)(*((INT8S *)StatsMaxValue));
			SCovertMaxData = SCovertMaxData * 10L;
			SCovertMaxData = SCovertMaxData + (INT8S)(*((INT8S *)StatsMaxValue+1));
			//MIN
			SCovertMinData = (INT8S)(*((INT8S *)StatsMinValue));
			SCovertMinData = SCovertMinData * 10L;
			SCovertMinData = SCovertMinData + (INT8S)(*((INT8S *)StatsMinValue+1));
			
			*Average = ( (float)((g_CurrSimStatsSts->StatsAvgCnt - 1) * *Average) + (float)SCovertSrcData ) / (float)(g_CurrSimStatsSts->StatsAvgCnt);

			if (g_CurrSimStatsSts->StatsAvgCnt == 1)	//First Max, Min Value Update
			{	
				//Max
				*((INT8S *)StatsMaxValue + 0) = (INT8S)(SCovertSrcData / 10L);
				*((INT8S *)StatsMaxValue + 1) = (INT8S)(SCovertSrcData % 10L);

				//Min
				*((INT8S *)StatsMinValue + 0) = (INT8S)(SCovertSrcData / 10L);
				*((INT8S *)StatsMinValue + 1) = (INT8S)(SCovertSrcData % 10L);
			}	
			else
			{
				//Max
				if ( SCovertSrcData > SCovertMaxData )
				{
					//MAX
					*((INT8S *)StatsMaxValue + 0) = (INT8S)(SCovertSrcData / 10L);
					*((INT8S *)StatsMaxValue + 1) = (INT8S)(SCovertSrcData % 10L);
				}
				else if ( SCovertSrcData < SCovertMinData )
				{
					//MAX
					*((INT8S *)StatsMinValue + 0) = (INT8S)(SCovertSrcData / 10L);	
					*((INT8S *)StatsMinValue + 1) = (INT8S)(SCovertSrcData % 10L);
				}
			}

			//AVG
			*((INT8S *)StatsAvgValue + 0) = (INT8S)((INT16S)(*Average) / 10L);
			*((INT8S *)StatsAvgValue + 1) = (INT8S)((INT16S)(*Average) % 10L);

			
			if (DebugOn != FALSE)
			{
				fw_dbg(D_INFO,",[%-30s], Inx:%04d, CUR %d, AVG %d, MAX %d, MIN %d\n", TypeStr, g_CurrSimStatsSts->StatsAvgCnt, SCovertSrcData, 
					(INT16S)(((INT16S)(*((INT8S *)StatsAvgValue + 0)) * 10L) + (INT16S)(*((INT8S *)StatsAvgValue + 1))),
					(INT16S)(((INT16S)(*((INT8S *)StatsMaxValue + 0)) * 10L) + (INT16S)(*((INT8S *)StatsMaxValue + 1))), 
					(INT16S)(((INT16S)(*((INT8S *)StatsMinValue + 0)) * 10L) + (INT16S)(*((INT8S *)StatsMinValue + 1))));
#ifdef NEVER
				USART1Printf("[%s] VALUE_TYPE_INT8S_2BYTE SrcValue[%d.%d], [%d]\n", __FUNCTION__, *((INT8S *)SrcValue + 0), *((INT8S *)SrcValue + 1), SCovertSrcData);
				USART1Printf("[%s] VALUE_TYPE_INT8S_2BYTE Average[%f]\n", __FUNCTION__, (float)(*Average));
				USART1Printf("[%s] VALUE_TYPE_INT8S_2BYTE StatsAvgValue[0x%02x][0x%02x] [%d]\n", __FUNCTION__, *((INT8S *)StatsAvgValue + 0), *((INT8S *)StatsAvgValue + 1), (INT16S)((*((INT8U *)StatsAvgValue + 0) * 10L) | *((INT8U *)StatsAvgValue + 1)) );
				USART1Printf("[%s] VALUE_TYPE_INT8S_2BYTE StatsMaxValue[0x%02x][0x%02x] [%d]\n", __FUNCTION__, *((INT8S *)StatsMaxValue + 0), *((INT8S *)StatsMaxValue + 1), (INT16S)((*((INT8U *)StatsMaxValue + 0) * 10L) | *((INT8U *)StatsMaxValue + 1)) );
				USART1Printf("[%s] VALUE_TYPE_INT8S_2BYTE StatsMinValue[0x%02x][0x%02x] [%d]\n", __FUNCTION__, *((INT8S *)StatsMinValue + 0), *((INT8S *)StatsMinValue + 1), (INT16S)((*((INT8U *)StatsMinValue + 0) * 10L) | *((INT8U *)StatsMinValue + 1)) );
#endif /* NEVER */
			}
		break;
#endif /* NEVER */

		case VALUE_TYPE_INT16U:		//
			//Src
			UCovertSrcData = (INT16U)( (*((INT8U *)SrcValue) << 8) | (*((INT8U *)SrcValue+1)) );
			//MAX
			UCovertMaxData = (INT16U)( (*((INT8U *)StatsMaxValue) << 8) | (*((INT8U *)StatsMaxValue+1)) );
			//MIN
			UCovertMinData = (INT16U)( (*((INT8U *)StatsMinValue) << 8) | (*((INT8U *)StatsMinValue+1)) );
			
			*Average = ( (float)((g_CurrSimStatsSts->StatsAvgCnt - 1) * *Average) + (float)UCovertSrcData ) / (float)(g_CurrSimStatsSts->StatsAvgCnt);

			if (g_CurrSimStatsSts->StatsAvgCnt == 1)	//First Max, Min Value Update
			{	
				//Max
				*((INT8U *)StatsMaxValue + 0) = (UCovertSrcData >> 8);
				*((INT8U *)StatsMaxValue + 1) = UCovertSrcData;

				//Min
				*((INT8U *)StatsMinValue + 0) = (UCovertSrcData >> 8);
				*((INT8U *)StatsMinValue + 1) = UCovertSrcData;
			}	
			else
			{
				//Max
				if ( UCovertSrcData > UCovertMaxData )
				{
					//MAX
					*((INT8U *)StatsMaxValue + 0) = (UCovertSrcData >> 8);
					*((INT8U *)StatsMaxValue + 1) = UCovertSrcData;
				}
				else if ( UCovertSrcData < UCovertMinData )
				{
					//MAX
					*((INT8U *)StatsMinValue + 0) = (UCovertSrcData >> 8);
					*((INT8U *)StatsMinValue + 1) = UCovertSrcData;
				}
			}

			//AVG
			*((INT8U *)StatsAvgValue + 0) = ((INT16U)(*Average) >> 8);
			*((INT8U *)StatsAvgValue + 1) = ((INT16U)(*Average));

			
			if (DebugOn != FALSE)
			{
				fw_dbg(D_INFO,",[%-30s], Inx:%04d, CUR %d, AVG %d, MAX %d, MIN %d\n", TypeStr, g_CurrSimStatsSts->StatsAvgCnt, UCovertSrcData, 
					(INT16U)(((INT16U)(*((INT8U *)StatsAvgValue + 0)) << 8) + (INT16U)(*((INT8U *)StatsAvgValue + 1))),
					(INT16U)(((INT16U)(*((INT8U *)StatsMaxValue + 0)) << 8) + (INT16U)(*((INT8U *)StatsMaxValue + 1))), 
					(INT16U)(((INT16U)(*((INT8U *)StatsMinValue + 0)) << 8) + (INT16U)(*((INT8U *)StatsMinValue + 1))));
#ifdef NEVER
				USART1Printf("[%s] VALUE_TYPE_INT8U_2BYTE SrcValue[0x%02x][0x%02x], [%d]\n", __FUNCTION__, *((INT8U *)SrcValue + 0), *((INT8U *)SrcValue + 1), UCovertSrcData);
				USART1Printf("[%s] VALUE_TYPE_INT8U_2BYTE Average[%f]\n", __FUNCTION__, (float)(*Average));
				USART1Printf("[%s] VALUE_TYPE_INT8U_2BYTE StatsAvgValue[0x%02x][0x%02x] [%d]\n", __FUNCTION__, *((INT8U *)StatsAvgValue + 0), *((INT8U *)StatsAvgValue + 1), (INT16U)((*((INT8U *)StatsAvgValue + 0) << 8) | *((INT8U *)StatsAvgValue + 1)) );
				USART1Printf("[%s] VALUE_TYPE_INT8U_2BYTE StatsMaxValue[0x%02x][0x%02x] [%d]\n", __FUNCTION__, *((INT8U *)StatsMaxValue + 0), *((INT8U *)StatsMaxValue + 1), (INT16U)((*((INT8U *)StatsMaxValue + 0) << 8) | *((INT8U *)StatsMaxValue + 1)) );
				USART1Printf("[%s] VALUE_TYPE_INT8U_2BYTE StatsMinValue[0x%02x][0x%02x] [%d]\n", __FUNCTION__, *((INT8U *)StatsMinValue + 0), *((INT8U *)StatsMinValue + 1), (INT16U)((*((INT8U *)StatsMinValue + 0) << 8) | *((INT8U *)StatsMinValue + 1)) );
#endif /* NEVER */
			}			
		break;

		case VALUE_TYPE_INT16S:		//
			//Src
			SCovertSrcData = (INT16S)( (*((INT8S *)SrcValue) << 8) | (*((INT8S *)SrcValue+1)) );
			//MAX
			SCovertMaxData = (INT16S)( (*((INT8S *)StatsMaxValue) << 8) | (*((INT8S *)StatsMaxValue+1)) );
			//MIN
			SCovertMinData = (INT16S)( (*((INT8S *)StatsMinValue) << 8) | (*((INT8S *)StatsMinValue+1)) );
			
			*Average = ( (float)((g_CurrSimStatsSts->StatsAvgCnt - 1) * *Average) + (float)SCovertSrcData ) / (float)(g_CurrSimStatsSts->StatsAvgCnt);

			if (g_CurrSimStatsSts->StatsAvgCnt == 1)	//First Max, Min Value Update
			{	
				//Max
				*((INT8S *)StatsMaxValue + 0) = (SCovertSrcData >> 8);
				*((INT8S *)StatsMaxValue + 1) = SCovertSrcData;

				//Min
				*((INT8S *)StatsMinValue + 0) = (SCovertSrcData >> 8);
				*((INT8S *)StatsMinValue + 1) = SCovertSrcData;
			}	
			else
			{
				//Max
				if ( SCovertSrcData > SCovertMaxData )
				{
					//MAX
					*((INT8S *)StatsMaxValue + 0) = (SCovertSrcData >> 8);
					*((INT8S *)StatsMaxValue + 1) = SCovertSrcData;
				}
				else if ( SCovertSrcData < SCovertMinData )
				{
					//MAX
					*((INT8S *)StatsMinValue + 0) = (SCovertSrcData >> 8);
					*((INT8S *)StatsMinValue + 1) = SCovertSrcData;
				}
			}

			//AVG
			*((INT8S *)StatsAvgValue + 0) = ((INT16S)(*Average) >> 8);
			*((INT8S *)StatsAvgValue + 1) = ((INT16S)(*Average));

			
			if (DebugOn != FALSE)
			{
				fw_dbg(D_INFO,",[%-30s], Inx:%04d, CUR %d, AVG %d, MAX %d, MIN %d\n", TypeStr, g_CurrSimStatsSts->StatsAvgCnt, SCovertSrcData, 
					(INT16S)((*((INT8U *)StatsAvgValue + 0) << 8) | *((INT8U *)StatsAvgValue + 1)),
					(INT16S)((*((INT8U *)StatsMaxValue + 0) << 8) | *((INT8U *)StatsMaxValue + 1)), 
					(INT16S)((*((INT8U *)StatsMinValue + 0) << 8) | *((INT8U *)StatsMinValue + 1)));
#ifdef NEVER
				USART1Printf("[%s] VALUE_TYPE_INT8U_2BYTE SrcValue[0x%02x][0x%02x], [%d]\n", __FUNCTION__, *((INT8S *)SrcValue + 0), *((INT8S *)SrcValue + 1), SCovertSrcData);
				USART1Printf("[%s] VALUE_TYPE_INT8U_2BYTE Average[%f]\n", __FUNCTION__, (float)(*Average));
				USART1Printf("[%s] VALUE_TYPE_INT8U_2BYTE StatsAvgValue[0x%02x][0x%02x] [%d]\n", __FUNCTION__, *((INT8S *)StatsAvgValue + 0), *((INT8S *)StatsAvgValue + 1), (INT16S)((*((INT8U *)StatsAvgValue + 0) << 8) | *((INT8U *)StatsAvgValue + 1)) );
				USART1Printf("[%s] VALUE_TYPE_INT8U_2BYTE StatsMaxValue[0x%02x][0x%02x] [%d]\n", __FUNCTION__, *((INT8S *)StatsMaxValue + 0), *((INT8S *)StatsMaxValue + 1), (INT16S)((*((INT8U *)StatsMaxValue + 0) << 8) | *((INT8U *)StatsMaxValue + 1)) );
				USART1Printf("[%s] VALUE_TYPE_INT8U_2BYTE StatsMinValue[0x%02x][0x%02x] [%d]\n", __FUNCTION__, *((INT8S *)StatsMinValue + 0), *((INT8S *)StatsMinValue + 1), (INT16S)((*((INT8U *)StatsMinValue + 0) << 8) | *((INT8U *)StatsMinValue + 1)) );
#endif /* NEVER */
			}			
		break;		

		case VALUE_TYPE_INT32U:			//2018-11-16
			//Src
			U32CovertSrcData = (INT32U)( (*((INT8U *)SrcValue) << 24) | (*((INT8U *)SrcValue) << 16) | (*((INT8U *)SrcValue) << 8) | (*((INT8U *)SrcValue+1)) );
			//MAX
			U32CovertMaxData = (INT32U)( (*((INT8U *)StatsMaxValue) << 24) | (*((INT8U *)StatsMaxValue) << 16) | (*((INT8U *)StatsMaxValue) << 8) | (*((INT8U *)StatsMaxValue+1)) );
			//MIN
			U32CovertMinData = (INT32U)( (*((INT8U *)StatsMinValue) << 24) | (*((INT8U *)StatsMinValue) << 16) | (*((INT8U *)StatsMinValue) << 8) | (*((INT8U *)StatsMinValue+1)) );
			
			*Average = ( (float)((g_CurrSimStatsSts->StatsAvgCnt - 1) * *Average) + (float)U32CovertSrcData ) / (float)(g_CurrSimStatsSts->StatsAvgCnt);

			if (g_CurrSimStatsSts->StatsAvgCnt == 1)	//First Max, Min Value Update
			{	
				//Max
				*((INT8U *)StatsMaxValue + 0) = (U32CovertSrcData >> 24);
				*((INT8U *)StatsMaxValue + 1) = (U32CovertSrcData >> 16);
				*((INT8U *)StatsMaxValue + 2) = (U32CovertSrcData >> 8);
				*((INT8U *)StatsMaxValue + 3) = U32CovertSrcData;

				//Min
				*((INT8U *)StatsMinValue + 0) = (U32CovertSrcData >> 24);
				*((INT8U *)StatsMinValue + 1) = (U32CovertSrcData >> 16);
				*((INT8U *)StatsMinValue + 2) = (U32CovertSrcData >> 8);
				*((INT8U *)StatsMinValue + 3) = U32CovertSrcData;
			}	
			else
			{
				//Max
				if ( U32CovertSrcData > U32CovertMaxData )
				{
					//MAX
					*((INT8U *)StatsMaxValue + 0) = (U32CovertSrcData >> 24);
					*((INT8U *)StatsMaxValue + 1) = (U32CovertSrcData >> 16);
					*((INT8U *)StatsMaxValue + 2) = (U32CovertSrcData >> 8);
					*((INT8U *)StatsMaxValue + 3) = U32CovertSrcData;
				}
				else if ( U32CovertSrcData < U32CovertMinData )
				{
					//MAX
					*((INT8U *)StatsMinValue + 0) = (U32CovertSrcData >> 24);
					*((INT8U *)StatsMinValue + 1) = (U32CovertSrcData >> 16);
					*((INT8U *)StatsMinValue + 2) = (U32CovertSrcData >> 8);
					*((INT8U *)StatsMinValue + 3) = U32CovertSrcData;
				}
			}

			//AVG
			*((INT8U *)StatsAvgValue + 0) = ((INT32U)(*Average) >> 24);
			*((INT8U *)StatsAvgValue + 1) = ((INT32U)(*Average) >> 16);
			*((INT8U *)StatsAvgValue + 2) = ((INT32U)(*Average) >> 8);
			*((INT8U *)StatsAvgValue + 3) = ((INT32U)(*Average));

			
			if (DebugOn != FALSE)
			{
				fw_dbg(D_INFO,",[%-30s], Inx:%04d, CUR %d, AVG %d, MAX %d, MIN %d\n", TypeStr, g_CurrSimStatsSts->StatsAvgCnt, U32CovertSrcData, 
					(INT32U)( ((INT32U)(*((INT8U *)StatsAvgValue + 0)) << 24) + ((INT32U)(*((INT8U *)StatsAvgValue + 0)) << 16) + ((INT32U)(*((INT8U *)StatsAvgValue + 0)) << 8) + (INT32U)(*((INT8U *)StatsAvgValue + 1))),
					(INT32U)( ((INT32U)(*((INT8U *)StatsMaxValue + 0)) << 24) + ((INT32U)(*((INT8U *)StatsMaxValue + 0)) << 16) + ((INT32U)(*((INT8U *)StatsMaxValue + 0)) << 8) + (INT32U)(*((INT8U *)StatsMaxValue + 1))), 
					(INT32U)( ((INT32U)(*((INT8U *)StatsMinValue + 0)) << 24) + ((INT32U)(*((INT8U *)StatsMinValue + 0)) << 16) + ((INT32U)(*((INT8U *)StatsMinValue + 0)) << 8) + (INT32U)(*((INT8U *)StatsMinValue + 1))));

#ifdef NEVER
				USART1Printf("[%s] VALUE_TYPE_INT8U_2BYTE SrcValue[0x%02x][0x%02x], [%d]\n", __FUNCTION__, *((INT8U *)SrcValue + 0), *((INT8U *)SrcValue + 1), U32CovertSrcData);
				USART1Printf("[%s] VALUE_TYPE_INT8U_2BYTE Average[%f]\n", __FUNCTION__, (float)(*Average));
				USART1Printf("[%s] VALUE_TYPE_INT8U_2BYTE StatsAvgValue[0x%02x][0x%02x] [%d]\n", __FUNCTION__, *((INT8U *)StatsAvgValue + 0), *((INT8U *)StatsAvgValue + 1), (INT16U)((*((INT8U *)StatsAvgValue + 0) << 8) | *((INT8U *)StatsAvgValue + 1)) );
				USART1Printf("[%s] VALUE_TYPE_INT8U_2BYTE StatsMaxValue[0x%02x][0x%02x] [%d]\n", __FUNCTION__, *((INT8U *)StatsMaxValue + 0), *((INT8U *)StatsMaxValue + 1), (INT16U)((*((INT8U *)StatsMaxValue + 0) << 8) | *((INT8U *)StatsMaxValue + 1)) );
				USART1Printf("[%s] VALUE_TYPE_INT8U_2BYTE StatsMinValue[0x%02x][0x%02x] [%d]\n", __FUNCTION__, *((INT8U *)StatsMinValue + 0), *((INT8U *)StatsMinValue + 1), (INT16U)((*((INT8U *)StatsMinValue + 0) << 8) | *((INT8U *)StatsMinValue + 1)) );
#endif /* NEVER */
			}			
		break;

		default:
		 return;
	}
}


//통계 
void* CreateMemory(int size)
{
	/* 빈공간을 확인 */
	int nCount=0;
	while(nCount < STATS_BLOCK){
        if(g_SysSts->MemorySize[nCount] == 0) break;
        nCount++;
	}

	if(nCount >= STATS_BLOCK)
	{
		if (DebugCheckFunc(DEBUG_3TH_AUTO_REPORT, DEBUG_2ND_RX_ENABLE))
		{
			fw_dbgf( D_TH_CK, VT_RED "CreateMemory nCount [%d] err \n" VT_END, nCount);
		}		
		for ( nCount = 0; nCount < STATS_BLOCK; nCount++)
		{
			fw_dbgf( D_TH_CK, VT_RED "[%d] MemorySize[%d] err\n" VT_END, nCount, g_SysSts->MemorySize[nCount]);
		}	
		
		return 0;
    }

	/* 빈공간을 찾았을 경우 할당시작*/
	memset(g_SysSts->PreAllocMemory[nCount],0,size);
	g_SysSts->MemorySize[nCount] = size;
	return g_SysSts->PreAllocMemory[nCount];
}

INT8U DeleteMemory(void *ptr)	//2016-06-29
{
	/* 현재 삭제할 메모리 블럭 검색 */
	int nCount=0;
	while(nCount < STATS_BLOCK){
        if(ptr == g_SysSts->PreAllocMemory[nCount]) break;
        nCount++;
	}

	if(nCount >= STATS_BLOCK)
	{
		if (DebugCheckFunc(DEBUG_3TH_AUTO_REPORT, DEBUG_2ND_RX_ENABLE))
		{
			fw_dbgf( D_TH_CK, VT_RED "DeleteMemory nCount [%d] err\n" VT_END, nCount);
		}		
		
		return 0;
    }
	
	/* 서비스&매너의 멤셋0 */
	memset(ptr,0,g_SysSts->MemorySize[nCount]);

	/* 해당 블럭의 MemorySize를 0으로 */
	g_SysSts->MemorySize[nCount] = 0;

	return TRUE;
} 

void DequeInit(Deque * pdeq)
{
	INT8U i = 0;	
	pdeq->head = NULL;
	pdeq->tail = NULL;

	//2016-06-29
	for ( i = 0; i < STATS_BLOCK; i++)
	{
		memset((INT8U *)&g_SysSts->PreAllocMemory[i][0], 0x00, STATS_MSIZE);
		g_SysSts->MemorySize[i] = 0;
	}
	g_SysSts->StatsBuffCnt = 0;
	//2016-07-01	g_SysSts->StatFirstMeasCnt = 0;

	if (DebugCheckFunc(DEBUG_3TH_AUTO_REPORT, DEBUG_2ND_RX_ENABLE))
	{
		fw_dbgf( D_TH_CK, "DequeInit\n");
	}	
	//
}

int DQIsEmpty(Deque * pdeq)
{
	if(pdeq->head == NULL)
		return TRUE;
	else
		return FALSE;
}

INT8U DQAddFirst(Deque * pdeq, ST_StatsStsStr *data)
{
	ST_Stats_Node * newNode = NULL;
	//if ( NULL == (newNode = (ST_Stats_Node*)malloc(sizeof(ST_Stats_Node))) )
	if ( NULL == (newNode = (ST_Stats_Node*)CreateMemory(sizeof(ST_Stats_Node))) )
	{
		if (DebugCheckFunc(DEBUG_3TH_AUTO_REPORT, DEBUG_2ND_RX_ENABLE))
		{
			fw_dbgf( D_TH_CK, VT_RED "malloc Error size[%d]\n" VT_END, sizeof(ST_Stats_Node));
		}	
		DequeInit(&g_SysSts->Statsdeq);	//2016-06-29
		return FALSE;
	}
//	USART1Printf("[%s] newNode[0x%x]\n",__FUNCTION__,newNode);
	newNode->data = *((ST_StatsStsStr *)data);
//	USART1Printf("[%s]2\n",__FUNCTION__);

	newNode->next = pdeq->head;
//	USART1Printf("[%s]3\n",__FUNCTION__);

	if(DQIsEmpty(pdeq))
		pdeq->tail = newNode;
	else
		pdeq->head->prev = newNode;
//	USART1Printf("[%s]4\n",__FUNCTION__);

	newNode->prev = NULL;
	pdeq->head = newNode;
	
//	USART1Printf("[%s]\n",__FUNCTION__);

	return TRUE;
}

INT8U DQAddLast(Deque * pdeq, ST_StatsStsStr *data)
{
	//ST_Stats_Node * newNode = (Node*)malloc(sizeof(Node));

	ST_Stats_Node * newNode = NULL;
	//if ( NULL == (newNode = (ST_Stats_Node*)malloc(sizeof(ST_Stats_Node))) )
	if ( NULL == (newNode = (ST_Stats_Node*)CreateMemory(sizeof(ST_Stats_Node))) )
	{
		if (DebugCheckFunc(DEBUG_3TH_AUTO_REPORT, DEBUG_2ND_RX_ENABLE))
		{
			fw_dbgf( D_TH_CK, VT_RED "malloc Error size[%d]\n" VT_END, sizeof(ST_Stats_Node));
		}	
		DequeInit(&g_SysSts->Statsdeq);	//2016-06-29
		return FALSE;
	}
	
	newNode->data = *((ST_StatsStsStr *)data);

	newNode->prev = pdeq->tail;

	if(DQIsEmpty(pdeq))
		pdeq->head = newNode;		
	else
		pdeq->tail->next = newNode;		

	newNode->next = NULL;
	pdeq->tail = newNode;

	return TRUE;
}

ST_StatsStsStr *DQRemoveFirst(Deque * pdeq)
{
	ST_Stats_Node * rnode = pdeq->head;

	if(DQIsEmpty(pdeq))
	{
		if (DebugCheckFunc(DEBUG_3TH_AUTO_REPORT, DEBUG_2ND_RX_ENABLE))
		{
			fw_dbgf( D_TH_CK, VT_RED "Deque Memory Error\n" VT_END);
		}	
		DequeInit(&g_SysSts->Statsdeq);	//2016-06-29
		return NULL;//exit(-1);
	}

	pdeq->head = pdeq->head->next;
	//free(rnode);

	if (DeleteMemory(rnode) == TRUE)//2016-06-29	DeleteMemory(rnode);
	{
		if(pdeq->head == NULL)
			pdeq->tail = NULL;
		else
			pdeq->head->prev = NULL;

	//	USART1Printf("[%s]\n",__FUNCTION__);
		return &pdeq->head->data;
	}
	else
	{
		if (DebugCheckFunc(DEBUG_3TH_AUTO_REPORT, DEBUG_2ND_RX_ENABLE))
		{
			fw_dbgf( D_TH_CK, VT_RED "DeleteMemory Error\n" VT_END);
		}	
		DequeInit(&g_SysSts->Statsdeq);		//2016-06-28
		return NULL;//exit(-1);
	}
	
//	USART1Printf("[%s]\n",__FUNCTION__);

	
}

ST_StatsStsStr *DQRemoveLast(Deque * pdeq)
{
	ST_Stats_Node * rnode = pdeq->tail;

	if(DQIsEmpty(pdeq))
	{
		if (DebugCheckFunc(DEBUG_3TH_AUTO_REPORT, DEBUG_2ND_RX_ENABLE))
		{
			fw_dbgf( D_TH_CK, VT_RED "Deque Memory Error\n" VT_END);
		}	
		DequeInit(&g_SysSts->Statsdeq);	//2016-06-29
		return NULL;//exit(-1);
	}

	pdeq->tail = pdeq->tail->prev;
	//free(rnode);

	if (DeleteMemory(rnode) == TRUE)//2016-06-29	DeleteMemory(rnode);
	{
		if(pdeq->tail == NULL)
			pdeq->head = NULL;
		else
			pdeq->tail->next = NULL;

	//	USART1Printf("[%s]\n",__FUNCTION__);
		return &pdeq->tail->data;
	}
	else
	{
		if (DebugCheckFunc(DEBUG_3TH_AUTO_REPORT, DEBUG_2ND_RX_ENABLE))
		{
			fw_dbgf( D_TH_CK, VT_RED "DeleteMemory Error\n" VT_END);
		}	
		DequeInit(&g_SysSts->Statsdeq);		//2016-06-28
		return NULL;//exit(-1);
	}
	//

//	USART1Printf("[%s]\n",__FUNCTION__);
	return &pdeq->tail->data;
}

ST_StatsStsStr *DQGetFirst(Deque * pdeq)
{
	if(DQIsEmpty(pdeq))
	{
//		USART1Printf("[%s]Deque Memory Error!\n",__FUNCTION__);
		if (DebugCheckFunc(DEBUG_3TH_AUTO_REPORT, DEBUG_2ND_RX_ENABLE))
		{
			fw_dbgf( D_TH_CK, VT_RED "Deque Memory Error\n" VT_END);
		}	
		return NULL;//exit(-1);
	}
//	USART1Printf("[%s]\n",__FUNCTION__);

	return &pdeq->head->data;
}

ST_StatsStsStr *DQGetLast(Deque * pdeq)
{
	if(DQIsEmpty(pdeq))
	{
//		USART1Printf("[%s]Deque Memory Error!\n",__FUNCTION__);
		if (DebugCheckFunc(DEBUG_3TH_AUTO_REPORT, DEBUG_2ND_RX_ENABLE))
		{
			fw_dbgf( D_TH_CK, VT_RED "DeleteMemory Error\n" VT_END);
		}	
		DequeInit(&g_SysSts->Statsdeq);		//2016-06-28
		return NULL;//exit(-1);
	}

//	USART1Printf("[%s]\n",__FUNCTION__);
	return &pdeq->tail->data;
}


////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////
#endif /* NEVER */
#if 1
////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////
// Auto Install
////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////
void TreeOwnUnUseAmhsCtrl(ST_SubIDStr * ID, INT8U *dptr, ST_ProtocolPtr *nPtr, INT8U NodeType, INT8U MhsBrInx, INT8U RoIns)
{
	INT8U i = 0;
	INT16U rlen = 0;
	ST_InstallStsStr iMhsiRoInsSts;

	memcpy((INT8U *)&iMhsiRoInsSts, (INT8U *)&g_QiMHSBroadSts->iRoInstallInformation, sizeof(ST_InstallStsStr));

	for (i = 0; i < 4; i++ ) nPtr->ip[i] = g_NodeMappingTable[NP_ADDON_QMHS_RCU].ip[i];

	if (DebugCheckFunc(DEBUG_3TH_AUTO_INSTALL, DEBUG_2ND_TX_ENABLE)) 
	{
		fw_dbgf( D_ERR, VT_MAGENTA "MhsBrInx[%d] NodeType[%d]\n" VT_END, MhsBrInx, NodeType);
		fw_dbgf( D_ERR, VT_GREEN   "iRoInstallInformation S\n" VT_END);
		for ( i = 0; i < sizeof(ST_InstallStsStr); i++)
		{
			fw_dbg( D_ERR, VT_BLUE  "%02X" VT_END, *((INT8U *)&(g_QiMHSBroadSts->iRoInstallInformation) + i));
		}
		fw_dbgf( D_ERR, VT_YELLOW "iRoInstallInformation E\n" VT_END);
	}
	//iMHS iRO Type Ctrl
		 if (MhsBrInx == 1) iMhsiRoInsSts.QMHSInstall.BR1Info = NodeType;
	else if (MhsBrInx == 2) iMhsiRoInsSts.QMHSInstall.BR2Info = NodeType; 
	else if (MhsBrInx == 3) iMhsiRoInsSts.QMHSInstall.BR3Info = NodeType; 
	else if (MhsBrInx == 4) iMhsiRoInsSts.QMHSInstall.BR4Info = NodeType; 
	else if (MhsBrInx == 5) iMhsiRoInsSts.QMHSInstall.BR5Info = NodeType; 
	else if (MhsBrInx == 6) iMhsiRoInsSts.QMHSInstall.BR6Info = NodeType; 
	else if (MhsBrInx == 7) iMhsiRoInsSts.QMHSInstall.BR7Info = NodeType; 
	else if (MhsBrInx == 8) iMhsiRoInsSts.QMHSInstall.BR8Info = NodeType; 

	rlen += GenAidData(Aid_iRoInstallInformation, (INT8U *)&dptr[rlen], (INT8U *)&iMhsiRoInsSts,	sizeof(ST_InstallStsStr));


	if (DebugCheckFunc(DEBUG_3TH_AUTO_INSTALL, DEBUG_2ND_TX_ENABLE)) 
	{
		fw_dbgf( D_ERR, VT_GREEN "2iMhsiRoInstallInformation S\n" VT_END);
		for ( i = 0; i < sizeof(ST_InstallStsStr); i++)
		{
			fw_dbg( D_ERR, VT_BLUE  "%02X" VT_END, *((INT8U *)&(g_QiMHSBroadSts->iRoInstallInformation) + i));
		}
		fw_dbgf( D_ERR, VT_YELLOW "2iMhsiRoInstallInformation E\n" VT_END);
	}

	if (MhsBrInx < 1) return;
	//AMHS ARO Use Ctrl
	if (RoIns == _USE)
	{
		BitSet(iMhsiRoInsSts.QMHS_ROInstall[(MhsBrInx-1)].Data, (7-(ID->QRO & 0x07)));
		rlen += GenAidData(Aid_iRoInstallInformation, (INT8U *)&dptr[rlen], (INT8U *)&iMhsiRoInsSts,	sizeof(ST_InstallStsStr));
	}
	RcodeSetFunc(RCODE_INT_TBD, RCODE_PD_OWN_ALGORISM, SET, nPtr);	
	GenBodyFrame(g_SysSts->SysSubID.Data[0], 0xFF, 0xFF, (INT8U *)dptr, rlen, ControlQue, nPtr, 0, NP_ADDON_QMHS_RCU);
	//if (DebugCheckFunc(NP_ADDON_RCU, DEBUG_2ND_TX_ENABLE)) 	
	nPtr->WRCSSend.debug_st = ON;
	WRCS_ProDataAckTx(nPtr);
}

void TreeOwnUnUseAshsCtrl(ST_SubIDStr * ID, INT8U *dptr, ST_ProtocolPtr *nPtr)
{
	INT8U i = 0;
	INT8U ShsInx = 0;
	INT8U ShsBrIndex = 0;
	INT8U ShsSubID = 0x00;
	NODE_PACKET_TYPE NodePacket = NP_QMHS_RCU;
	//INT8U RecvFlag = FALSE;
	INT16U rlen = 0;
	ST_InstallStsStr iMhsiRoInsSts;

	if ( ((ID->QSHS_QHUB >= 0x01) && (ID->QSHS_QHUB <= 0x08)) && 
			  ( ((ID->QSHS_QHUB_ID >= 0x01) && (ID->QSHS_QHUB_ID <= QSHS_QHUB_MAX)) ||
			    ((ID->QSHS_QHUB_ID >= 0x09) && (ID->QSHS_QHUB_ID <= (0x09 + QSHS_QHUB_MAX))) ) )	//QASHS-RO
	{
		if ((ID->QSHS_QHUB_ID >= 0x01) && (ID->QSHS_QHUB_ID <= QSHS_QHUB_MAX))
		{
			ShsInx = ID->QSHS_QHUB_ID - 1;
		}
		else if ((ID->QSHS_QHUB_ID >= 0x09) && (ID->QSHS_QHUB_ID <= (0x09 + QSHS_QHUB_MAX)))
		{
			ShsInx = ID->QSHS_QHUB_ID - 0x09;
		}	
		
		memcpy((INT8U *)&iMhsiRoInsSts, (INT8U *)&g_QiSHSBroadSts[ShsInx].iRoInstallInformation, sizeof(ST_InstallStsStr));	

		NodePacket = NP_ADDON_QHUB1_RCU + (ShsInx * 2);
		for (i = 0; i < 4; i++ ) nPtr->ip[i] = g_NodeMappingTable[NodePacket].ip[i];

		ShsBrIndex = ID->QSHS_QHUB - 1;
		//iSHS Type USE Ctrl
		BitSet(iMhsiRoInsSts.QSHS_QHUBInstall[ShsInx].QSHS_QHUBBranch.Data, (7 - ShsBrIndex));

		//iMHS-iSHS iRO Use Ctrl
		BitSet(iMhsiRoInsSts.QSHS_QHUBInstall[ShsInx].ROInstall[ShsBrIndex].Data, (7-(ID->QRO & 0x07)));
		
	}
			
	rlen += GenAidData(Aid_iRoInstallInformation, (INT8U *)&dptr[rlen], (INT8U *)&iMhsiRoInsSts,	sizeof(ST_InstallStsStr));

	//ASHS ID
	ShsSubID = (ID->QSHS_QHUB_ID << 4) + 0x0F;
	RcodeSetFunc(RCODE_INT_TBD, RCODE_PD_OWN_ALGORISM, SET, nPtr);	
	GenBodyFrame(g_SysSts->SysSubID.Data[0], ShsSubID, 0xFF, (INT8U *)dptr, rlen, ControlQue, nPtr, 0, NodePacket);
	//if (DebugCheckFunc(NP_ADDON_RCU, DEBUG_2ND_TX_ENABLE)) 	
	nPtr->WRCSSend.debug_st = ON;
	WRCS_ProDataAckTx(nPtr);

	
}

INT8U TreeOwnUnUseCheck(ST_ProtocolPtr *nPtr)
{
	//Return Value 
	//Link Fail = Alarm;
	//Alarm or Normal or UnUse = Normal;
	INT8U Ret = _USE;
	INT8U MhsInx = 0;
	INT8U ShsInx = 0;
	INT8U InstallChkCnt = TREE_OWN_CNT;
	
	ST_SubIDStr ID;	
	
	ST_WRCSFrame *Send = &nPtr->WRCSSend;
    ST_BodyFrame *sBody = &Send->BodyFrame[0];


	if (!TimeOverCheck(TimerTreeOwnUnUse)) return _USE;
		
	TimerRegist(TimerTreeOwnUnUse, Time1Sec);
	memcpy((INT8U *)&ID.Data[0], (INT8U *)&g_SysSts->SysSubID.Data[0], 3);

	SysSubid_Vaild_Check(&ID);

	
	
	if (DebugCheckFunc(DEBUG_3TH_AUTO_INSTALL, DEBUG_2ND_TX_ENABLE)) 
		fw_dbgf( D_ERR, VT_GREEN "TreeOwnUnUseCnt[%d]\n" VT_END, g_SysSts->TreeOwnUnUseCnt);

	if (g_SysSts->OduSts.QroInitIdSetSetp < QRO_ID_INIT_SET_DIGBD_ID_JOINT_RCU_ID_SEND)
	{
		g_SysSts->TreeOwnUnUseCnt = 0;
		return _USE;
	}


	if (DebugCheckFunc(DEBUG_3TH_AUTO_INSTALL, DEBUG_2ND_TX_ENABLE)) 
	{
		fw_dbgf( D_ERR, VT_GREEN "QSHS_QHUB[%d]\n" VT_END, ID.QSHS_QHUB);
		fw_dbgf( D_ERR, VT_GREEN "QSHS_QHUB_ID[%d]\n" VT_END, ID.QSHS_QHUB_ID);
		fw_dbgf( D_ERR, VT_GREEN "QRO[%d]\n" VT_END, ID.QRO);
	}

	if ((g_SysSts->SimStep == SIM_AUTO_INSTALL_SET) || (g_SysSts->SimStep == SIM_AUTO_INSTALL_CHK))
	//if (g_SysSts->SimStep == SIM_AUTO_INSTALL_CHK)
	{
		InstallChkCnt = 10;
	}
	else
	{
		InstallChkCnt = TREE_OWN_CNT;
	}


	if (AmhsConnectionRo((ST_SubIDStr *)&g_SysSts->SysSubID) == TRUE)	//2016-01-28
	{
		if (ID.QSHS_QHUB == 0)			//QAMHS-RO
		{
			if ( (( BitRead(g_QiMHSBroadSts->iRoLinkSts.QROSts[0][(ID.QSHS_QHUB_ID - 0x01)].Data, ((QRO_MAX-1) - ID.QRO)) == 0 )  &&
				  ( BitRead(g_QiMHSBroadSts->iRoLinkSts.QROSts[1][(ID.QSHS_QHUB_ID - 0x01)].Data, ((QRO_MAX-1) - ID.QRO)) == 0 )) && (g_SysSts->BroadSts.AddOnBroadcastFirstRecvFlag_QMHS == TRUE) )	//UNUSE
			{
				Ret = _UNUSE;

				if (g_SysSts->TreeOwnUnUseCnt > InstallChkCnt)	//TREE_OWN_CNT)		//QAMHS Install Ctrl
				{

					TreeOwnUnUseAmhsCtrl(&ID, (INT8U *)sBody->SubData, nPtr, _BR_QRO_CON, ID.QSHS_QHUB_ID, _USE);
					g_SysSts->TreeOwnUnUseCnt = 0;	//Clear
				}			
			}		
		}
		else if ( ((ID.QSHS_QHUB >= 0x01) && (ID.QSHS_QHUB <= QSHS_BR_MAX)) &&	//QASHS-RO
		          ( ((ID.QSHS_QHUB_ID >= 0x01) && (ID.QSHS_QHUB_ID <= QSHS_QHUB_MAX)) || 
		            ((ID.QSHS_QHUB_ID >= 0x09) && (ID.QSHS_QHUB_ID <= (0x09 + QSHS_QHUB_MAX))) ) )
		{
			if ((ID.QSHS_QHUB_ID >= 0x01) && (ID.QSHS_QHUB_ID <= QSHS_QHUB_MAX))
			{
				MhsInx = ID.QSHS_QHUB_ID - 1;		// 0~2
				ShsInx = ID.QSHS_QHUB - 1;			// 0~7
			}
			else if ((ID.QSHS_QHUB_ID >= 0x09) && (ID.QSHS_QHUB_ID <= (0x09 + QSHS_QHUB_MAX)))
			{
				MhsInx = ID.QSHS_QHUB_ID - 0x09;	// 0~2
				ShsInx = ID.QSHS_QHUB - 1;			// 0~7
			}		
			

			if ( (( BitRead(g_QiSHSBroadSts[MhsInx].iRoLinkSts.QROSts[0][ShsInx].Data, ((QRO_MAX-1) - ID.QRO)) == 0 )  &&
				  ( BitRead(g_QiSHSBroadSts[MhsInx].iRoLinkSts.QROSts[1][ShsInx].Data, ((QRO_MAX-1) - ID.QRO)) == 0 )) && (g_SysSts->BroadSts.AddOnBroadcastFirstRecvFlag_QSHS[MhsInx] == TRUE) )	//UNUSE
			{
				Ret = _UNUSE;

				if (g_SysSts->TreeOwnUnUseCnt > InstallChkCnt)	//TREE_OWN_CNT)		//QAMHS, QASHS Install Ctrl
				{
					TreeOwnUnUseAmhsCtrl(&ID, (INT8U *)sBody->SubData, nPtr, _BR_QSHS_CON, (MhsInx+1), _UNUSE);
					//sys_sleep(10000);
					TreeOwnUnUseAshsCtrl(&ID, (INT8U *)sBody->SubData, nPtr);
					g_SysSts->TreeOwnUnUseCnt = 0;	//Clear
				}	
				
			}	
		}

		if (Ret == _UNUSE)
		{
			g_SysSts->TreeOwnUnUseCnt++;

			if (g_SysSts->TreeOwnUnUseCnt > InstallChkCnt)	//TREE_OWN_CNT)
			{
				g_SysSts->TreeOwnUnUseCnt = InstallChkCnt+1;	//TREE_OWN_CNT+1;
			}

			g_SysSts->SimAutoInstall = _UNUSE;
		}
		else
		{
			g_SysSts->TreeOwnUnUseCnt = 0;	//Clear
			g_SysSts->SimAutoInstall = _USE;
		}

	}


	return Ret;
}



INT8U SimTreeOwnUnUseCheck(INT8U RoID)
{
	//Return Value 
	//Link Fail = Alarm;
	//Alarm or Normal or UnUse = Normal;
	INT8U Ret = _USE;
	INT8U MhsInx = 0;
	INT8U ShsInx = 0;
//	INT8U InstallChkCnt = TREE_OWN_CNT;
	
	ST_SubIDStr ID;	
	
	memcpy((INT8U *)&ID.Data[0], (INT8U *)&g_SysSts->AutoSysSubID.Data[0], 3);
	ID.Data[2] = RoID;
	SysSubid_Vaild_Check(&ID);
	


	if (DebugCheckFunc(DEBUG_3TH_SIM, DEBUG_2ND_TX_ENABLE)) 
	{
		fw_dbgf( D_ERR, VT_GREEN "QSHS_QHUB[%d]\n" VT_END, ID.QSHS_QHUB);
		fw_dbgf( D_ERR, VT_GREEN "QSHS_QHUB_ID[%d]\n" VT_END, ID.QSHS_QHUB_ID);
		fw_dbgf( D_ERR, VT_GREEN "QRO[%d]\n" VT_END, ID.QRO);
	}



	if (AmhsConnectionRo((ST_SubIDStr *)&g_SysSts->AutoSysSubID) == TRUE)	//2016-01-28
	{
		if (ID.QSHS_QHUB == 0)			//QAMHS-RO
		{
			if ( (( BitRead(g_QiMHSBroadSts->iRoLinkSts.QROSts[0][(ID.QSHS_QHUB_ID - 0x01)].Data, ((QRO_MAX-1) - ID.QRO)) == 0 )  &&
				  ( BitRead(g_QiMHSBroadSts->iRoLinkSts.QROSts[1][(ID.QSHS_QHUB_ID - 0x01)].Data, ((QRO_MAX-1) - ID.QRO)) == 0 )) && (g_SysSts->BroadSts.AddOnBroadcastFirstRecvFlag_QMHS == TRUE) )	//UNUSE
			{
				Ret = _UNUSE;
			}		
		}
		else if ( ((ID.QSHS_QHUB >= 0x01) && (ID.QSHS_QHUB <= QSHS_BR_MAX)) &&	//QASHS-RO
		          ( ((ID.QSHS_QHUB_ID >= 0x01) && (ID.QSHS_QHUB_ID <= QSHS_QHUB_MAX)) || 
		            ((ID.QSHS_QHUB_ID >= 0x09) && (ID.QSHS_QHUB_ID <= (0x09 + QSHS_QHUB_MAX))) ) )
		{
			if ((ID.QSHS_QHUB_ID >= 0x01) && (ID.QSHS_QHUB_ID <= QSHS_QHUB_MAX))
			{
				MhsInx = ID.QSHS_QHUB_ID - 1;		// 0~2
				ShsInx = ID.QSHS_QHUB - 1;			// 0~7
			}
			else if ((ID.QSHS_QHUB_ID >= 0x09) && (ID.QSHS_QHUB_ID <= (0x09 + QSHS_QHUB_MAX)))
			{
				MhsInx = ID.QSHS_QHUB_ID - 0x09;	// 0~2
				ShsInx = ID.QSHS_QHUB - 1;			// 0~7
			}		
			

			if ( (( BitRead(g_QiSHSBroadSts[MhsInx].iRoLinkSts.QROSts[0][ShsInx].Data, ((QRO_MAX-1) - ID.QRO)) == 0 )  &&
				  ( BitRead(g_QiSHSBroadSts[MhsInx].iRoLinkSts.QROSts[1][ShsInx].Data, ((QRO_MAX-1) - ID.QRO)) == 0 )) && (g_SysSts->BroadSts.AddOnBroadcastFirstRecvFlag_QSHS[MhsInx] == TRUE) )	//UNUSE
			{
				Ret = _UNUSE;
			}	
		}

	}


	return Ret;
}

void SimTreeOwnUnUseAmhsCtrl(ST_SubIDStr * ID, INT8U *dptr, ST_ProtocolPtr *nPtr, INT8U NodeType, INT8U MhsBrInx, INT8U RoIns)
{
	INT8U i = 0;
	INT16U rlen = 0;
	ST_InstallStsStr iMhsiRoInsSts;

	memcpy((INT8U *)&iMhsiRoInsSts, (INT8U *)&g_QiMHSBroadSts->iRoInstallInformation, sizeof(ST_InstallStsStr));

	for (i = 0; i < 4; i++ ) nPtr->ip[i] = g_NodeMappingTable[NP_ADDON_QMHS_RCU].ip[i];

	if (DebugCheckFunc(DEBUG_3TH_SIM, DEBUG_2ND_TX_ENABLE)) 
	{
		fw_dbgf( D_ERR, VT_MAGENTA "MhsBrInx[%d] NodeType[%d]\n" VT_END, MhsBrInx, NodeType);
		fw_dbgf( D_ERR, VT_GREEN   "iRoInstallInformation S\n" VT_END);
		for ( i = 0; i < sizeof(ST_InstallStsStr); i++)
		{
			fw_dbg( D_ERR, VT_BLUE  "%02X" VT_END, *((INT8U *)&(g_QiMHSBroadSts->iRoInstallInformation) + i));
		}
		fw_dbgf( D_ERR, VT_YELLOW "iRoInstallInformation E\n" VT_END);
	}
#ifdef NEVER	// No Ctrl
	//iMHS iRO Type Ctrl
		 if (MhsBrInx == 1) iMhsiRoInsSts.QMHSInstall.BR1Info = NodeType;
	else if (MhsBrInx == 2) iMhsiRoInsSts.QMHSInstall.BR2Info = NodeType; 
	else if (MhsBrInx == 3) iMhsiRoInsSts.QMHSInstall.BR3Info = NodeType; 
	else if (MhsBrInx == 4) iMhsiRoInsSts.QMHSInstall.BR4Info = NodeType; 
	else if (MhsBrInx == 5) iMhsiRoInsSts.QMHSInstall.BR5Info = NodeType; 
	else if (MhsBrInx == 6) iMhsiRoInsSts.QMHSInstall.BR6Info = NodeType; 
	else if (MhsBrInx == 7) iMhsiRoInsSts.QMHSInstall.BR7Info = NodeType; 
	else if (MhsBrInx == 8) iMhsiRoInsSts.QMHSInstall.BR8Info = NodeType; 
#endif /* NEVER */

	rlen += GenAidData(Aid_iRoInstallInformation, (INT8U *)&dptr[rlen], (INT8U *)&iMhsiRoInsSts,	sizeof(ST_InstallStsStr));


	if (DebugCheckFunc(DEBUG_3TH_SIM, DEBUG_2ND_TX_ENABLE)) 
	{
		fw_dbgf( D_ERR, VT_GREEN "2iMhsiRoInstallInformation S\n" VT_END);
		for ( i = 0; i < sizeof(ST_InstallStsStr); i++)
		{
			fw_dbg( D_ERR, VT_BLUE  "%02X" VT_END, *((INT8U *)&(g_QiMHSBroadSts->iRoInstallInformation) + i));
		}
		fw_dbgf( D_ERR, VT_YELLOW "2iMhsiRoInstallInformation E\n" VT_END);
	}

	if (MhsBrInx < 1) return;
	//AMHS ARO Use Ctrl
	if (RoIns == _UNUSE)
	{
		BitRst(iMhsiRoInsSts.QMHS_ROInstall[(MhsBrInx-1)].Data, (7-(ID->QRO & 0x07)));		//UNUSE
		rlen += GenAidData(Aid_iRoInstallInformation, (INT8U *)&dptr[rlen], (INT8U *)&iMhsiRoInsSts,	sizeof(ST_InstallStsStr));
	}
	RcodeSetFunc(RCODE_INT_TBD, RCODE_PD_OWN_ALGORISM, SET, nPtr);	
	GenBodyFrame(g_SysSts->SysSubID.Data[0], 0xFF, 0xFF, (INT8U *)dptr, rlen, ControlQue, nPtr, 0, NP_ADDON_QMHS_RCU);
	//if (DebugCheckFunc(NP_ADDON_RCU, DEBUG_2ND_TX_ENABLE)) 	
	nPtr->WRCSSend.debug_st = ON;
	WRCS_ProDataAckTx(nPtr);
}

void SimTreeOwnUnUseAshsCtrl(ST_SubIDStr * ID, INT8U *dptr, ST_ProtocolPtr *nPtr)
{
	INT8U i = 0;
	INT8U ShsInx = 0;
	INT8U ShsBrIndex = 0;
	INT8U ShsSubID = 0x00;
	NODE_PACKET_TYPE NodePacket = NP_QMHS_RCU;
	//INT8U RecvFlag = FALSE;
	INT16U rlen = 0;
	ST_InstallStsStr iMhsiRoInsSts;

	if ( ((ID->QSHS_QHUB >= 0x01) && (ID->QSHS_QHUB <= 0x08)) && 
			  ( ((ID->QSHS_QHUB_ID >= 0x01) && (ID->QSHS_QHUB_ID <= QSHS_QHUB_MAX)) ||
			    ((ID->QSHS_QHUB_ID >= 0x09) && (ID->QSHS_QHUB_ID <= (0x09 + QSHS_QHUB_MAX))) ) )	//QASHS-RO
	{
		if ((ID->QSHS_QHUB_ID >= 0x01) && (ID->QSHS_QHUB_ID <= QSHS_QHUB_MAX))
		{
			ShsInx = ID->QSHS_QHUB_ID - 1;
		}
		else if ((ID->QSHS_QHUB_ID >= 0x09) && (ID->QSHS_QHUB_ID <= (0x09 + QSHS_QHUB_MAX)))
		{
			ShsInx = ID->QSHS_QHUB_ID - 0x09;
		}	
		
		memcpy((INT8U *)&iMhsiRoInsSts, (INT8U *)&g_QiSHSBroadSts[ShsInx].iRoInstallInformation, sizeof(ST_InstallStsStr));	

		NodePacket = NP_ADDON_QHUB1_RCU + (ShsInx * 2);
		for (i = 0; i < 4; i++ ) nPtr->ip[i] = g_NodeMappingTable[NodePacket].ip[i];

		ShsBrIndex = ID->QSHS_QHUB - 1;
		//iSHS Type USE Ctrl
		//BitSet(iMhsiRoInsSts.QSHS_QHUBInstall[ShsInx].QSHS_QHUBBranch.Data, (7 - ShsBrIndex));

		//iMHS-iSHS iRO Use Ctrl
		BitRst(iMhsiRoInsSts.QSHS_QHUBInstall[ShsInx].ROInstall[ShsBrIndex].Data, (7-(ID->QRO & 0x07)));
		
	}
			
	rlen += GenAidData(Aid_iRoInstallInformation, (INT8U *)&dptr[rlen], (INT8U *)&iMhsiRoInsSts,	sizeof(ST_InstallStsStr));

	//ASHS ID
	ShsSubID = (ID->QSHS_QHUB_ID << 4) + 0x0F;
	RcodeSetFunc(RCODE_INT_TBD, RCODE_PD_OWN_ALGORISM, SET, nPtr);	
	GenBodyFrame(g_SysSts->SysSubID.Data[0], ShsSubID, 0xFF, (INT8U *)dptr, rlen, ControlQue, nPtr, 0, NodePacket);
	//if (DebugCheckFunc(NP_ADDON_RCU, DEBUG_2ND_TX_ENABLE)) 	
	nPtr->WRCSSend.debug_st = ON;
	WRCS_ProDataAckTx(nPtr);

	
}

INT8U SimTreeOwnUnUseCtrl(ST_ProtocolPtr *nPtr)
{
	//Return Value 
	//Link Fail = Alarm;
	//Alarm or Normal or UnUse = Normal;
	INT8U Ret = _USE;
	INT8U MhsInx = 0;
	INT8U ShsInx = 0;
//	INT8U InstallChkCnt = TREE_OWN_CNT;
	
	ST_SubIDStr ID;	
	
	ST_WRCSFrame *Send = &nPtr->WRCSSend;
    ST_BodyFrame *sBody = &Send->BodyFrame[0];

	memcpy((INT8U *)&ID.Data[0], (INT8U *)&g_SysSts->OldSysSubID.Data[0], 3);
	SysSubid_Vaild_Check(&ID);

	if (DebugCheckFunc(DEBUG_3TH_SIM, DEBUG_2ND_TX_ENABLE)) 
		fw_dbgf( D_ERR, VT_GREEN "TreeOwnUnUseCnt[%d]\n" VT_END, g_SysSts->TreeOwnUnUseCnt);

	if (DebugCheckFunc(DEBUG_3TH_SIM, DEBUG_2ND_TX_ENABLE)) 
	{
		fw_dbgf( D_ERR, VT_GREEN "QSHS_QHUB[%d]\n" VT_END, ID.QSHS_QHUB);
		fw_dbgf( D_ERR, VT_GREEN "QSHS_QHUB_ID[%d]\n" VT_END, ID.QSHS_QHUB_ID);
		fw_dbgf( D_ERR, VT_GREEN "QRO[%d]\n" VT_END, ID.QRO);
	}

	if (AmhsConnectionRo((ST_SubIDStr *)&g_SysSts->OldSysSubID) == TRUE)	//2016-01-28
	{
		if (ID.QSHS_QHUB == 0)			//QAMHS-RO
		{

			if (DebugCheckFunc(DEBUG_3TH_SIM, DEBUG_2ND_TX_ENABLE)) 
			{
				fw_dbgf( D_ERR, VT_GREEN "iMHS RO[%d][%d] broad[%d]\n" VT_END, 
					( BitRead(g_QiMHSBroadSts->iRoLinkSts.QROSts[0][(ID.QSHS_QHUB_ID - 0x01)].Data, ((QRO_MAX-1) - ID.QRO)) == 0 ),
					( BitRead(g_QiMHSBroadSts->iRoLinkSts.QROSts[1][(ID.QSHS_QHUB_ID - 0x01)].Data, ((QRO_MAX-1) - ID.QRO)) == 0 ),
					g_SysSts->BroadSts.AddOnBroadcastFirstRecvFlag_QMHS);
			}
		
			if ( (( BitRead(g_QiMHSBroadSts->iRoLinkSts.QROSts[0][(ID.QSHS_QHUB_ID - 0x01)].Data, ((QRO_MAX-1) - ID.QRO)) == 0 )  &&
				  ( BitRead(g_QiMHSBroadSts->iRoLinkSts.QROSts[1][(ID.QSHS_QHUB_ID - 0x01)].Data, ((QRO_MAX-1) - ID.QRO)) == 0 )) && (g_SysSts->BroadSts.AddOnBroadcastFirstRecvFlag_QMHS == TRUE) )	//UNUSE
			{
				Ret = _UNUSE;
			}		
			else //if (g_SysSts->BroadSts.AddOnBroadcastFirstRecvFlag_QMHS == TRUE)		//Install
			{
				SimTreeOwnUnUseAmhsCtrl(&ID, (INT8U *)sBody->SubData, nPtr, _BR_QRO_CON, ID.QSHS_QHUB_ID, _UNUSE);
			}
		}
		else if ( ((ID.QSHS_QHUB >= 0x01) && (ID.QSHS_QHUB <= QSHS_BR_MAX)) &&	//QASHS-RO
		          ( ((ID.QSHS_QHUB_ID >= 0x01) && (ID.QSHS_QHUB_ID <= QSHS_QHUB_MAX)) || 
		            ((ID.QSHS_QHUB_ID >= 0x09) && (ID.QSHS_QHUB_ID <= (0x09 + QSHS_QHUB_MAX))) ) )
		{
			if ((ID.QSHS_QHUB_ID >= 0x01) && (ID.QSHS_QHUB_ID <= QSHS_QHUB_MAX))
			{
				MhsInx = ID.QSHS_QHUB_ID - 1;		// 0~2
				ShsInx = ID.QSHS_QHUB - 1;			// 0~7
			}
			else if ((ID.QSHS_QHUB_ID >= 0x09) && (ID.QSHS_QHUB_ID <= (0x09 + QSHS_QHUB_MAX)))
			{
				MhsInx = ID.QSHS_QHUB_ID - 0x09;	// 0~2
				ShsInx = ID.QSHS_QHUB - 1;			// 0~7
			}		
			

			if (DebugCheckFunc(DEBUG_3TH_SIM, DEBUG_2ND_TX_ENABLE)) 
			{
				fw_dbgf( D_ERR, VT_GREEN "iSHS[%d] RO[%d][%d] broad[%d]\n" VT_END, MhsInx, 
					( BitRead(g_QiSHSBroadSts[MhsInx].iRoLinkSts.QROSts[0][ShsInx].Data, ((QRO_MAX-1) - ID.QRO)) == 0 ),
					( BitRead(g_QiSHSBroadSts[MhsInx].iRoLinkSts.QROSts[1][ShsInx].Data, ((QRO_MAX-1) - ID.QRO)) == 0 ),
					g_SysSts->BroadSts.AddOnBroadcastFirstRecvFlag_QSHS[MhsInx]);
			}

			if ( (( BitRead(g_QiSHSBroadSts[MhsInx].iRoLinkSts.QROSts[0][ShsInx].Data, ((QRO_MAX-1) - ID.QRO)) == 0 )  &&
				  ( BitRead(g_QiSHSBroadSts[MhsInx].iRoLinkSts.QROSts[1][ShsInx].Data, ((QRO_MAX-1) - ID.QRO)) == 0 )) && (g_SysSts->BroadSts.AddOnBroadcastFirstRecvFlag_QSHS[MhsInx] == TRUE) )	//UNUSE
			{
				Ret = _UNUSE;

			}	
			else //if (g_SysSts->BroadSts.AddOnBroadcastFirstRecvFlag_QSHS[MhsInx] == TRUE)
			{
				//SimTreeOwnUnUseAmhsCtrl(&ID, (INT8U *)sBody->SubData, nPtr, _BR_QSHS_CON, (MhsInx+1), _UNUSE);
				//sys_sleep(10000);
				SimTreeOwnUnUseAshsCtrl(&ID, (INT8U *)sBody->SubData, nPtr);
			}
		}


	}


	return Ret;
}


////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////

#endif /* NEVER */
