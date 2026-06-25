#include "common_header.h"
#include "agent_define.h"
#include "agent_common_header.h"
#include "agent.h"


/*////////////////////////////////////////////////////////////////////////////*/
/*////////////////////////////////////////////////////////////////////////////*/
/*////////////////////////////////////////////////////////////////////////////*/
/* -------------------------------------------------------------------------- */
/* Definition                                                                 */
#define LOCAL_AGENT_NAME  "UpNode"
#define LOCAL_AGENT_INDEX AGENT_UPNODE
#define D_ITEM            D_UPNODE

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
int UpNode_Start( ST_QUEUE ** ppQueue, ST_Function_Table ** fun_tbl )
{
	return Local_Start( ppQueue, fun_tbl );
}

int UpNode_Stop( void )
{
	return Local_Stop( );
}

int UpNode_Stop_Signal( void )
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

extern FILE_TYPE FileTpye;

extern void DequeInit(Deque * pdeq);
extern ST_StatsStsStr *DQGetFirst(Deque * pdeq);
extern ST_StatsStsStr *DQRemoveLast(Deque * pdeq);
/* -------------------------------------------------------------------------- */
/* Local Definition                                                           */



/* -------------------------------------------------------------------------- */
/* Local Variables Definition                                                 */
long time_reference = 0;


/* -------------------------------------------------------------------------- */
/* Local Functions Definition                                                 */
void UpNode_Recv_Check( void );
void UpNode_WRCS_ComCheck(ST_ProtocolPtr * nPtr, ST_Node_Packet * node_packet );
INT8U UpNode_AnalyzeAidData(ST_ProtocolPtr *nPtr, INT8U Ctrl);
void QEMHS_BroadcastStatus_Update(INT16U AID_Command, INT8U *AID_Value, INT8U Length, INT8U Ctrl);
void QMHS_BroadcastStatus_Update(INT16U AID_Command, INT8U *AID_Value, INT8U Length, INT8U Ctrl);
void QSHS_BroadcastStatus_Update(INT16U AID_Command, INT8U *AID_Value, INT8U Length, INT8U Ctrl, INT8U Type);
void QHUB_BroadcastStatus_Update(INT16U AID_Command, INT8U *AID_Value, INT8U Length, INT8U Ctrl, INT8U Type);
void QAEMHS_BroadcastStatus_Update(INT16U AID_Command, INT8U *AID_Value, INT8U Length, INT8U Ctrl);
void QAMHS_BroadcastStatus_Update(INT16U AID_Command, INT8U *AID_Value, INT8U Length, INT8U Ctrl);
void QASHS_BroadcastStatus_Update(INT16U AID_Command, INT8U *AID_Value, INT8U Length, INT8U Ctrl, INT8U Type);
void EthCommLinkFailRst(INT8U Node);
void EthCommLinkFailCheck(INT8U Node);
void AddOnEthCommLinkFailRst(INT8U Node);
void AddOnEthCommLinkFailCheck(INT8U Node);
void NodeTreeUpdate(ST_WRCSFrame * Recv);
void setTimeWatch (void);
void prnElapsedTime (const char *fmt, ...);
void IRo_BroadcastStatus_Update(INT8U NodeType, INT16U AID_Command, INT8U *AID_Value, INT8U Length, INT8U Ctrl);

extern INT16U GenRepAidStatsSts(INT8U PacketInx, INT8U *dptr, ST_StatsStsStr *Sts, ST_ProtocolPtr *nPtr);

extern INT8U AmpOffContinuReportChk(void);	//2021-09-24	//2021-03-23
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
	setTimeWatch();			//2016-04-20
}

static void Local_Routine( void )
{
	INT8U i = 0;
	UpNode_Recv_Check();

//	for ( i = QEMHS_RET; i < QHUB3_RET; i++) 	EthCommLinkFailCheck(i);
	for ( i = QAEMHS_RET; i < QASHS3_RET; i++) 	AddOnEthCommLinkFailCheck(i);
}


#if 1

void UpNode_Recv_Check( void )
{
	int nReturn = ERR_FAIL;
	INT32U Ret = 0;
	INT8U i = 0;
	//INT16U j = 0;
	
	NODE_PACKET_TYPE NodePacketIndex[NODE_UP_MAX] = {NP_ADDON_QEMHS_RCU, NP_ADDON_QMHS_RCU, NP_ADDON_QHUB1_RCU, NP_ADDON_QHUB2_RCU, NP_ADDON_QHUB3_RCU, 
													 NP_QEMHS_RCU, NP_QMHS_RCU, NP_QHUB1_RCU, NP_QHUB2_RCU, NP_QHUB3_RCU};
	ST_Node_Packet * recv_packet = NULL;
	
	for ( i = 0; i < NODE_UP_MAX; i++)
	{
		//fw_dbgf( D_ERR, VT_MAGENTA "i[%d]  NodePacketIndex[%d] \n" VT_END, i, NodePacketIndex[i]);
	
		nReturn = transport_recv( &s_pQueue             , 
						          NodePacketIndex[i]    , //NODE_PACKET_GUI,NODE_PACKET_GUI       ,//
						          &recv_packet          );

#ifdef NEVER
		if ( ERR_SUCCESS == nReturn )
		{
			fw_dbgf( D_INFO, "Free_Packet\n");
			Free_Packet( recv_packet );
		}
		else
		{
			fw_dbgf( D_INFO, "Not ERR_SUCCESS\n");
		}
#endif /* NEVER */

#if 1
		if ( ERR_SUCCESS == nReturn )
		{

			if (DebugCheckFunc(NodePacketIndex[i], DEBUG_2ND_RX_ENABLE))
			{
				//INT16U i = 0;
				fw_dbgf( D_TH_CK, "Recv np_type[%s], Length[%d] \n", Node_type_str(recv_packet->node.np_type), recv_packet->packet->length);
				//for(j=0; j < recv_packet->packet->length; j++) fw_dbg( D_TH_CK, "%02x ", (INT8U)recv_packet->packet->buf[j]);
				fw_dbghf( D_INFO, (BYTE*)&recv_packet->packet->buf[0], recv_packet->packet->length, 8, "" );
				fw_dbgf( D_TH_CK, "Recv Data End \n");
			}		
			
			Ret = WRCS_ProtocolCheck( recv_packet->packet->length, (INT8U* )&recv_packet->packet->buf[0], &g_UpNode[i]);

			if (Ret == TRUE)
			{
				g_UpNode[i].SendNodeType = recv_packet->node.np_type;
				g_UpNode[i].addr = recv_packet->node.addr;

				UpNode_WRCS_ComCheck(&g_UpNode[i], recv_packet);
				g_UpNode[i].stx_cnt = 0x00;
				g_UpNode[i].recv_step = STX_CHECK;

				if (DebugCheckFunc(NodePacketIndex[i], DEBUG_2ND_RX_ENABLE))
				{
					fw_dbgf( D_TH_CK, VT_GREEN "WRCS_ProtocolCheck[%d] \n" VT_END, Ret);
					fw_dbgf( D_ERR,   VT_GREEN " i[%d] recv_step[%d] \n" VT_END, i, g_UpNode[i].recv_step);
				}	

				Ret = FALSE;
			}
			else
			{
				if (DebugCheckFunc(NodePacketIndex[i], DEBUG_2ND_RX_ENABLE))
				{
					fw_dbgf( D_COM_CK, "Ret %d : recv step %d \n", Ret, g_UpNode[i].recv_step );
				}					
			}
			
			
			// Packet Free !!! Critical Operation !!! Mandatory
			//fw_dbgf( D_INFO, "Free_Packet\n");
			Free_Packet( recv_packet );
		}
		else
		{
			// Packet Free !!! Critical Operation !!! Mandatory
			// fw_dbgf( D_INFO, "NODE_PACKET_SERIAL_GUI Return [%d] \n", nReturn);
			if( WRCS_ProtocolRxTimeOutCheck( &g_UpNode[i], RECV_TIME_OVER ) == ERR_TIMEOUT )
			{
				if (DebugCheckFunc(NodePacketIndex[i], DEBUG_2ND_RX_ENABLE))
				{
					fw_dbgf( D_ERR, VT_RED " Upnode Recv Time out... \n" VT_END);
				}				
			}
			//sys_sleep(1);
		}
#endif /* NEVER */
	}
}


void UpNode_WRCS_ComCheck(ST_ProtocolPtr * nPtr, ST_Node_Packet * node_packet )
{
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
	INT8U DstIp[4] = {0,0,0,0};
	INT8U Ret = 0;
	INT8U i = 0;
	INT16U tcnt = 0;

	INT8U AidType = 0;
	INT8U ErrData = ACK;
	INT16U NodeNameLen = 0;

	INT8U BarCodeData[1024] = {0,};
	INT16U BarCodeLen = 0;
#if 0
	
	INT8U RoCascadeID = 0;
#endif
	NODE_PACKET_TYPE NodePacket = 0;    

	if (DebugCheckFunc(node_packet->node.np_type, DEBUG_2ND_RX_ENABLE))
	{
		fw_dbgf( D_COM_CK, VT_RED "Comm[0x%x] ID [0x%x][0x%x][0x%x],  Comm[0x%x] \n" VT_END, Comm, id0, id1, id2, Comm);
	}

	switch(Comm)
	{

#ifdef NEVER
		case BarCodeQue:

			if (DebugCheckFunc(DEBUG_3TH_BAR_CODE, DEBUG_2ND_RX_ENABLE))
			{
				fw_dbgf( D_COM_CK, VT_GREEN "Comm[0x%x] SubLength[%d], codeLen[%d]\n" VT_END, Comm, rBody->SubLength,  rBody->SubData[0]);
				if(rBody->SubLength != 0) 
				{
					for ( i = 0; i < rBody->SubData[0]; i ++)
						fw_dbgf( D_COM_CK, VT_GREEN "[%d] data[%d]\n" VT_END, i, rBody->SubData[(1+i)]);
				}
			}
		
			if (rBody->SubLength == 0)		//??? 
			{
				if (DebugCheckFunc(DEBUG_3TH_BAR_CODE, DEBUG_2ND_RX_ENABLE))
				{
					fw_dbgf( D_COM_CK, VT_BLUE "Barcode Sts\n" VT_END);
				}
			}
			else	//???? 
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
		break;
#endif /* NEVER */

		case BarCodeQue:
		{
			if (SubIDToEtcUnitIpInformation((ST_SubIDStr *)&rBody->SubID, COMM_EHTERNET, &NodePacket) == OWN_QRO_RET)	//???? ??? ??? RO ??? ??uEthernet???? ??? ??u
			{
				//IP?? ???? Return
				if (DebugCheckFunc(DEBUG_3TH_BAR_CODE, DEBUG_2ND_RX_ENABLE))
				{
					fw_dbgf( D_COM_CK, VT_GREEN "Comm[0x%x] SubLength[%d], codeLen[%d]\n" VT_END, Comm, rBody->SubLength,  rBody->SubData[0]);
					if(rBody->SubLength != 0) 
					{
						for ( i = 0; i < rBody->SubData[0]; i ++)
							fw_dbgf( D_COM_CK, VT_GREEN "[%d] data[%d]\n" VT_END, i, rBody->SubData[(1+i)]);
					}
				}
			
				if (rBody->SubLength == 0)		//??? 
				{
					if (DebugCheckFunc(DEBUG_3TH_BAR_CODE, DEBUG_2ND_RX_ENABLE))
					{
						fw_dbgf( D_COM_CK, VT_BLUE "Barcode Sts\n" VT_END);
					}
				}
				else	//???? 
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

				RcodeSetFunc(rBody->RCode.Data, 0, RESET, nPtr);		//Recv Rcode Send
				GenBodyFrame(id0, id1, id2, BarCodeData, BarCodeLen, BarCodeQue, nPtr, 0, node_packet->node.np_type);		
				if (DebugCheckFunc(node_packet->node.np_type, DEBUG_2ND_RX_ENABLE)) 
					nPtr->WRCSSend.debug_st = ON;
				WRCS_ProDataAckTx(nPtr);
				
			}
			else //PC???? ??? ??? ??? ??u?? ????
			{
				nPtr->SendNodeType = SetDirection(DIRECTION_BAR_CODE, nullData, TRUE);

				if (nPtr->SendNodeType == NP_UDP_UNDEFINE)	//UDP GUI ,  ????????? ???? ?ø? ????.
				{
					for ( i = 0; i < 4; i++) nPtr->ip[i] = g_SysSts->SetDirect_BarCodeIp[i];				//Src IP Backup
				}
				else 										//Serial GUI ,  ????????? ???? ?ø? ????.
				{
					for ( i = 0; i < 4; i++) nPtr->ip[i] = 0x00;								// Serial GUI. 
					nPtr->SendNodeType = NP_SERIAL_GUI;
				}

				if (DebugCheckFunc(node_packet->node.np_type, DEBUG_2ND_RX_ENABLE)) nPtr->WRCSSend.debug_st = ON;

				RcodeSetFunc(RCODE_MiBOS, 0, RESET, nPtr);		// Rsps -> PC : Rcode RCODE_MiBOS
				GenBodyFrame(id0, id1, id2, (INT8U *)rBody->SubData, rBody->SubLength, Comm, nPtr, 0, nPtr->SendNodeType);
				WRCS_ProDataAckTx(nPtr);				

				//fw_dbgf( D_COM_CK, VT_GREEN "StatusQue SendNodeType[%d], IP %d.%d.%d.%d \n" VT_END, nPtr->SendNodeType, nPtr->ip[0], nPtr->ip[1], nPtr->ip[2], nPtr->ip[3]);
			}
		}
		break;	
		
	
		case FwUpdateQue:
		{
			ErrData = FwApplyFunc((INT8U *)&rBody->SubData[0], nPtr);

			RcodeSetFunc(rBody->RCode.Data, 0, RESET, nPtr);		// Recv Rsps
			GenBodyFrame(id0, id1, id2, &ErrData, 1, FwUpdateQue, nPtr, 0, node_packet->node.np_type);//NodePacket);	
			if (DebugCheckFunc(node_packet->node.np_type, DEBUG_2ND_RX_ENABLE)) 
				nPtr->WRCSSend.debug_st = ON;
			WRCS_ProDataAckTx(nPtr);
			//2016-09-06	nPtr->WRCSSend.debug_st = OFF;		
		}
		break;	
//2015-03-26
		case StaticsQue:		//Rsps
			if ((rBody->SubData[0] == HIBYTE(Aid_PacketIndex)) && 
				(rBody->SubData[1] == LOBYTE(Aid_PacketIndex)) )
			{
				//rBody->SubData[2] : Length
				if (rBody->SubData[3] == STATS_PACKET_INX1)
				{
					//Second Packet
					GenRepAidStatsSts(STATS_PACKET_INX2, (INT8U *)sBody->SubData, (ST_StatsStsStr *)g_ReportStatsSts, nPtr);
				}
				else if ( (rBody->SubData[3] == STATS_PACKET_INX2) && (AmpOffContinuReportChk() == TRUE) )	//2021-09-24	//2021-03-23
				{
					//Second Packet
					GenRepAidStatsSts(STATS_PACKET_INX3, (INT8U *)sBody->SubData, (ST_StatsStsStr *)g_ReportStatsSts, nPtr);
				}
				else
				{
					goto STATS_END;
				}
			}
			else
			{

				if (g_SysSts->Stats_Sts.SendPacketInx == STATS_PACKET_INX1)		//2016-09-02
				{
					//Second Packet
					GenRepAidStatsSts(STATS_PACKET_INX2, (INT8U *)sBody->SubData, (ST_StatsStsStr *)g_ReportStatsSts, nPtr);
				}
				else if ( (g_SysSts->Stats_Sts.SendPacketInx == STATS_PACKET_INX2) && (AmpOffContinuReportChk() == TRUE) )	//2021-09-24		//2021-03-23
				{
					//Second Packet
					GenRepAidStatsSts(STATS_PACKET_INX3, (INT8U *)sBody->SubData, (ST_StatsStsStr *)g_ReportStatsSts, nPtr);
				}
				else
				{
STATS_END:				
					Agent_Lock();
					
					DQRemoveLast(&g_SysSts->Statsdeq);
					if (g_SysSts->StatsBuffCnt > 0) g_SysSts->StatsBuffCnt--;	

					if ( (g_SysSts->StatsBuffCnt > 0) && (NULL != (ST_StatsStsStr *)DQGetFirst(&g_SysSts->Statsdeq)) )
					{
						//??????? ??? Data ????.
						g_SysSts->Stats_Sts.Timer = 0;			//Auto Report ??? ????.
						g_SysSts->Stats_Sts.RetryCnt = 0;			//Auto Report Retry Count Init
						g_SysSts->Stats_Sts.AckFlag = FALSE;		//Auto Report ACK Init
						g_SysSts->Stats_Sts.LocalCtrlFlag = TRUE;	//Auto Report Send Flag
		//				USART1Printf("[%s]Re Send\n",__FUNCTION__);	
					}
					else
					{
						g_SysSts->Stats_Sts.AckFlag = TRUE;
						g_SysSts->Stats_Sts.LocalCtrlFlag = FALSE;
					}
					
					Agent_Unlock();
				}
			}
		break;	

		case ConfigAutoReportQue:	//Rsps
		case CtrlAutoReportQue:		//Rsps
			//2015-11-11
			if (rBody->SubLength > 0)	//2016-01-27
			{
				rBody->SubData[(NODE_NAME_LEN*2)] = 0x00;	//2017-03-28 NULL, AID 2Byte + Length 1Byte
				NodeNameLen = strlen((char *)rBody->SubData);

				//fw_dbgf( D_INFO, VT_RED "NodeNameLen[%d], rBody->SubLength[%d]\n" VT_END, NodeNameLen, rBody->SubLength);
				
				//2016-01-27 if ((NodeNameLen < rBody->SubLength) && (NodeNameLen < NODE_NAME_LEN))
				if ((NodeNameLen > 0) && (NodeNameLen < rBody->SubLength) && (NodeNameLen < NODE_NAME_LEN))
				{
					if(memcmp((char *)&g_IRoSts->NodeName[0], (char *)&rBody->SubData[0], NodeNameLen) != 0)
					{	
						WriteEEprom(Bp_NodeNameLen, (NodeNameLen+1));
						for ( i = 0; i < (NodeNameLen+1); i++)
						{
							WriteEEprom(Bp_NodeName + i, rBody->SubData[i]);
						}
					}
					memcpy((INT8U *)&g_IRoSts->NodeName[0], (INT8U *)&rBody->SubData[0], (NodeNameLen+1));		//+1 : NULL
				}
				//2016-01-27 else
				//2016-01-27 {
				//2016-01-27 	memset((INT8U *)&g_IRoSts->NodeName[0], 0x00, NODE_NAME_LEN);
				//2016-01-27 }
			}

			if (Comm == ConfigAutoReportQue)
			{
				g_SysSts->ConfigSts.AckFlag = TRUE;
				g_SysSts->ConfigSts.LocalCtrlFlag = FALSE;

			}
			else
			{
				g_SysSts->CtrlSts.AckFlag = TRUE;
				g_SysSts->CtrlSts.LocalCtrlFlag = FALSE;

				if (g_SysSts->RcuReset == TRUE) 
				{
					sys_sleep(500);
					g_SysSts->RcuReset = FALSE;
				}
			}
		break;
		
		case Status2Que:
		case ConfigQue:
		case CtrlStatusQue:
		case PldCtrlQue:	//2015-11-20
		{
				 if (Comm == Status2Que) AidType = AID_TYPE_STATUS2_MEA;
			else if (Comm == ConfigQue)  AidType = AID_TYPE_CONFIG_NCTRL;
			else 						 AidType = AID_TYPE_CONFIG_CTRL;

			if (SubIDToEtcUnitIpInformation((ST_SubIDStr *)&rBody->SubID, COMM_EHTERNET, &NodePacket) == OWN_QRO_RET)	//??? ??? ??? RO ??? ??uEthernet???? ??? ??u
			{
				if (((Comm == CtrlStatusQue) || (Comm == PldCtrlQue)) && (Recv->BodyFrame[0].SubLength !=0))	//???? 
				{
					g_SysSts->AlmSts.UpNodeCtrlLogFlag = FALSE;
					AnalyzeAidData(nPtr, node_packet, TRUE);
					CwOnOffCtrl();
					MdlCtrlRspsCheck();		//2016-09-09
				}
				RcodeSetFunc(rBody->RCode.Data, 0, RESET, nPtr);		// Recv Rsps
				GenRepAidIRoSts(AidType,  node_packet->node.np_type, id0, id1, id2, Comm, (INT8U *)sBody->SubData, nPtr);

				if (((Comm == CtrlStatusQue) || (Comm == PldCtrlQue)) && (Recv->BodyFrame[0].SubLength !=0))	//???? 
				{

#ifdef NEVER	//2016-08-17 check ????
					if (g_SysSts->DelaySts.RoDelaySetFlag)		//QRO???? ????? ????.
					{
						AutoDelaySetValInit();		//??? ???? Delay ???? ????.
						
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
						
						if (DebugCheckFunc(node_packet->node.np_type, DEBUG_2ND_RX_ENABLE)) nPtr->WRCSSend.debug_st = ON;
						GenBodyFrame(g_SysSts->SysSubID.Data[0], g_SysSts->SysSubID.Data[1], g_SysSts->SysSubID.Data[2], NULL, 0, DELAY_SET_CMD, nPtr, 0, nPtr->SendNodeType);
						WRCS_ProDataAckTx(nPtr);

						g_SysSts->DelaySts.RoDelaySetFlag = FALSE;//LEW2012_08_17 ????
						g_SysSts->DelaySts.RoDelayOduSetFlag = TRUE;			//	?????? ODU Ctrl ??? ????? Flag SET
					}
#endif /* NEVER */
				
					if (g_SysSts->AlmSts.UpNodeCtrlLogFlag == FALSE) make_command_event_log(&nPtr->WRCSRecv);
				}			
			}
		}
		break;
	
		case HiddenStatusQue:
			if (SubIDToEtcUnitIpInformation((ST_SubIDStr *)&rBody->SubID, COMM_EHTERNET, &NodePacket) == OWN_QRO_RET)	//??? ??? ??? RO ??? ??uEthernet???? ??? ??u
			{
				RcodeSetFunc(rBody->RCode.Data, 0, RESET, nPtr);		// Recv Rsps
				GenRepAidIRoHiddenSts(node_packet->node.np_type, id0, id1, id2, Comm, (INT8U *)sBody->SubData, nPtr);
			}
		break;
	
		case StatusQue:
		{
			if (SubIDToEtcUnitIpInformation((ST_SubIDStr *)&rBody->SubID, COMM_EHTERNET, &NodePacket) == OWN_QRO_RET)	//???? ??? ??? RO ??? ??uEthernet???? ??? ??u
			{
				//IP?? ???? Return
				RcodeSetFunc(rBody->RCode.Data, 0, RESET, nPtr);		//Recv Rcode Send
				GenRepAidIRoSts(AID_TYPE_ALL,  node_packet->node.np_type, id0, id1, id2, Comm, (INT8U *)sBody->SubData, nPtr);
			}
			else //PC???? ??? ??? ??? ??u?? ????
			{
				nPtr->SendNodeType = SetDirection(DIRECTION_STATUS, nullData, TRUE);

				if (nPtr->SendNodeType == NP_UDP_UNDEFINE)	//UDP GUI ,  ????????? ???? ?ø? ????.
				{
					for ( i = 0; i < 4; i++) nPtr->ip[i] = g_SysSts->SetDirect_Src_StatusIp[i];				//Src IP Backup
				}
				else 										//Serial GUI ,  ????????? ???? ?ø? ????.
				{
					for ( i = 0; i < 4; i++) nPtr->ip[i] = 0x00;								// Serial GUI. 
					nPtr->SendNodeType = NP_SERIAL_GUI;
				}

				//Tree Update
				NodeTreeUpdate(Recv);

				if (DebugCheckFunc(node_packet->node.np_type, DEBUG_2ND_RX_ENABLE)) nPtr->WRCSSend.debug_st = ON;

				RcodeSetFunc(RCODE_MiBOS, 0, RESET, nPtr);		// Rsps -> PC : Rcode RCODE_MiBOS
				GenBodyFrame(id0, id1, id2, (INT8U *)rBody->SubData, rBody->SubLength, Comm, nPtr, 0, nPtr->SendNodeType);
				WRCS_ProDataAckTx(nPtr);				

				//fw_dbgf( D_COM_CK, VT_GREEN "StatusQue SendNodeType[%d], IP %d.%d.%d.%d \n" VT_END, nPtr->SendNodeType, nPtr->ip[0], nPtr->ip[1], nPtr->ip[2], nPtr->ip[3]);
			}
		}
		break;

		case ControlQue:
		case HiddenCtrlQue:		//2017-07-03 Hidden Ctrl
//2015-11-20		case PldCtrlQue:
		{
			if (SubIDToEtcUnitIpInformation((ST_SubIDStr *)&rBody->SubID, COMM_EHTERNET, &NodePacket) == OWN_QRO_RET)	//??? ??? ??? RO ??? ??uEthernet???? ??? ??u
			{
				g_SysSts->AlmSts.UpNodeCtrlLogFlag = FALSE;
				AnalyzeAidData(nPtr, node_packet, TRUE);
				CwOnOffCtrl();
				//GenRepAidQMROSts(AID_TYPE_ALL,  node_packet->node.np_type, g_SysSts->SysSubID.Data[0], g_SysSts->SysSubID.Data[1], g_SysSts->SysSubID.Data[2], Comm, (INT8U *)sBody->SubData, nPtr);
				//2016-09-09	sys_sleep(500);
				MdlCtrlRspsCheck();		//2016-09-09
				RcodeSetFunc(rBody->RCode.Data, 0, RESET, nPtr);		//Recv Rcode Send
				GenRepAidIRoSts(AID_TYPE_ALL,  node_packet->node.np_type, id0, id1, id2, Comm, (INT8U *)sBody->SubData, nPtr);

				if (g_SysSts->DelaySts.RoDelaySetFlag)		//QRO???? ????? ????.
				{
					AutoDelaySetValInit();		//??? ???? Delay ???? ????.
						
#ifdef NEVER		//2016-08-04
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
					
					if (DebugCheckFunc(node_packet->node.np_type, DEBUG_2ND_RX_ENABLE)) nPtr->WRCSSend.debug_st = ON;
					GenBodyFrame(g_SysSts->SysSubID.Data[0], g_SysSts->SysSubID.Data[1], g_SysSts->SysSubID.Data[2], NULL, 0, DELAY_SET_CMD, nPtr, 0, nPtr->SendNodeType);
					WRCS_ProDataAckTx(nPtr);
#endif /* NEVER */

					g_SysSts->DelaySts.RoDelaySetFlag = FALSE;//LEW2012_08_17 ????
					g_SysSts->DelaySts.RoDelayOduSetFlag = TRUE;			//	?????? ODU Ctrl ??? ????? Flag SET
				}
				if (g_SysSts->AlmSts.UpNodeCtrlLogFlag == FALSE) make_command_event_log(&nPtr->WRCSRecv);
			}
			else //if (SetDirection(DIRECTION_RETURN, NULL) == PcSer)//PC???? ??? ??? ??? ??u?? ????
			{

				nPtr->SendNodeType = SetDirection(DIRECTION_CONTROL, nullData, TRUE);

				if (nPtr->SendNodeType == NP_UDP_UNDEFINE)	//UDP GUI ,  ????????? ???? ?ø? ????.
				{
					for ( i = 0; i < 4; i++) nPtr->ip[i] = g_SysSts->SetDirect_Src_ControlIp[i];				//Src IP Backup
				}
				else 																							//Serial GUI ,  ????????? ???? ?ø? ????.
				{
					for ( i = 0; i < 4; i++) nPtr->ip[i] = 0x00;												// Serial GUI. 
					nPtr->SendNodeType = NP_SERIAL_GUI;
				}

				//Tree Update
				NodeTreeUpdate(Recv);

				if (DebugCheckFunc(node_packet->node.np_type, DEBUG_2ND_RX_ENABLE)) nPtr->WRCSSend.debug_st = ON;
				RcodeSetFunc(RCODE_MiBOS, 0, RESET, nPtr);		// Rsps -> PC : Rcode RCODE_MiBOS
				GenBodyFrame(id0, id1, id2, (INT8U *)rBody->SubData, rBody->SubLength, Comm, nPtr, 0, nPtr->SendNodeType);
				WRCS_ProDataAckTx(nPtr);				

				//fw_dbgf( D_COM_CK, VT_GREEN "ControlQue SendNodeType[%d], IP %d.%d.%d.%d \n" VT_END, nPtr->SendNodeType, nPtr->ip[0], nPtr->ip[1], nPtr->ip[2], nPtr->ip[3]);

			
#if 0
				nPtr->SendNodeType = SetDirection(DIRECTION_CONTROL, nullData, TRUE);
			
				GenBodyFrame(id0, id1, id2, (INT8U *)rBody->SubData, rBody->SubLength, Comm, nPtr, 0, nPtr->SendNodeType);
				WRCS_ProDataAckTx(nPtr);				

				fw_dbgf( D_COM_CK, VT_GREEN "SendNodeType[%d] \n" VT_END, nPtr->SendNodeType);
#endif
			}
		}
		break;		

		case TableSetQue:
		case TableStsQue:
		{
			if (SubIDToIpInformation((ST_SubIDStr *)&rBody->SubID, DstIp, COMM_SERIAL, &NodePacket) == OWN_QRO_RET)	
			{
				SetDirection(DIRECTION_TABLE, nPtr->SendNodeType, FALSE);
				for ( i = 0; i < 4; i++) g_SysSts->SetDirect_TalbeIp[i] = node_packet->node.ip[i];		//Backup
				g_SysSts->SetDirect_TalbeRcode = rBody->RCode.Data;										//Backup

#ifdef NEVER
  				fw_dbgf( D_INFO, "iRO -> DTU Send[%s] ip[%d.%d.%d.%d] Rcode[0x%X]\n",  Node_type_str(nPtr->SendNodeType),
																  								g_SysSts->SetDirect_TalbeIp[0],
																  								g_SysSts->SetDirect_TalbeIp[1],
																  								g_SysSts->SetDirect_TalbeIp[2],
																  								g_SysSts->SetDirect_TalbeIp[3], 
																  								g_SysSts->SetDirect_TalbeRcode);
#endif /* NEVER */
				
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
#if 1	//2018-05-29 2018 PNCR		//2018-01-18 
				else if ((TableInxCheck(rBody->SubData[0]) == DTU_SISO_AMP_TBL) || (TableInxCheck(rBody->SubData[0]) == DTU_MIMO_AMP_TBL))
				{
					Response_Table(nPtr);
				}
#endif				
				

			}
			else	// Pc GUI???? ??u?? ??? Node Table ????.
			{
				RcodeSetFunc(RCODE_MiBOS, 0, RESET, nPtr);		// Rsps -> PC : Rcode RCODE_MiBOS
				GenBodyFrame(id0, id1, id2, (INT8U *)rBody->SubData, rBody->SubLength, Comm, nPtr, 0, NP_SERIAL_GUI);
				if (DebugCheckFunc(NP_ADDON_RCU, DEBUG_2ND_RX_ENABLE)) nPtr->WRCSSend.debug_st = ON;
				WRCS_ProDataAckTx(nPtr);	
			}
		}
		break;

		

		case WaveGraphQue:
		{
			if (SubIDToIpInformation((ST_SubIDStr *)&rBody->SubID, DstIp, COMM_EHTERNET, &NodePacket) == OWN_QRO_RET)		// Ethernet???? ???? CMD?? ??? ID?? ?????? WaveGraphQue ??u
			{
				SetDirection(DIRECTION_GRAPH, nPtr->SendNodeType, FALSE);

				if (DebugCheckFunc(node_packet->node.np_type, DEBUG_2ND_RX_ENABLE)) nPtr->WRCSSend.debug_st = ON;
				
				GenBodyFrame(id0, id1, id2, (INT8U *)rBody->SubData, rBody->SubLength, Comm, nPtr, 0, NP_SERIAL_DTU);
				WRCS_ProDataAckTx(nPtr);				
			}
			else	// Pc GUI???? ??u?? ??? Node WaveGraphQue ????.
			{
				if (DebugCheckFunc(node_packet->node.np_type, DEBUG_2ND_RX_ENABLE)) nPtr->WRCSSend.debug_st = ON;
				RcodeSetFunc(RCODE_MiBOS, 0, RESET, nPtr);		// Rsps -> PC : Rcode RCODE_MiBOS
				GenBodyFrame(id0, id1, id2, (INT8U *)rBody->SubData, rBody->SubLength, Comm, nPtr, 0, NP_SERIAL_GUI);
				WRCS_ProDataAckTx(nPtr);	
			}			
		}
		break;


		case DDRWaveGraphQue:
		{
			INT8U SendData[10] = {0,};
			INT8U RoCascadeID = 0;
			INT8U NullData = 0;
			INT8U ErrSts = 0x04;		//??? ????
		
			Ret = SubIDToIpInformation((ST_SubIDStr *)&rBody->SubID, DstIp, COMM_EHTERNET, &NodePacket); 


			if (WrcsWaveTypeToDigitalWaveType(rBody->SubData[0] , &NullData) == FALSE)
			{
				GenBodyFrame(id0, id1, id2, &ErrSts, 1, ErrorCmd, nPtr, 0, nPtr->SendNodeType);
				if (DebugCheckFunc(node_packet->node.np_type, DEBUG_2ND_RX_ENABLE)) nPtr->WRCSSend.debug_st = ON;
				WRCS_ProDataAckTx(nPtr);
			}

			SetDirection(DIRECTION_DDR_GRAPH, nPtr->SendNodeType, FALSE);
			
			if (Ret == OWN_QRO_RET)		
			{
				if (DebugCheckFunc(node_packet->node.np_type, DEBUG_2ND_RX_ENABLE)) fw_dbgf( D_PRO_CK, VT_MAGENTA "DDRWaveGraphQue Recv SubLength[%d] \n" VT_END, rBody->SubLength);
				for ( i = 0; i < 4; i++) g_SysSts->SetDirect_GraphIp[i] = node_packet->node.ip[i];
				if (DebugCheckFunc(node_packet->node.np_type, DEBUG_2ND_RX_ENABLE)) fw_dbgf( D_PRO_CK, VT_MAGENTA "SetDirect_GraphIp[%d][%d][%d][%d]\n" VT_END, g_SysSts->SetDirect_GraphIp[0], g_SysSts->SetDirect_GraphIp[1], g_SysSts->SetDirect_GraphIp[2], g_SysSts->SetDirect_GraphIp[3]);
			
				memcpy((INT8U *)&g_WaveSts->Type, (INT8U *)&rBody->SubData[0], rBody->SubLength);		//Wrcs Protocol Data

				if ( g_SysSts->OduSts.CurrWaveType != g_WaveSts->Type)
				{
					g_SysSts->OduSts.CurrWaveType = g_WaveSts->Type;
					clear_buffer();
				}

				//Type?? ???? QRO?? ????.
				if (WaveGraphQRORqst(g_WaveSts->Type) == TRUE)		//QRO 
				{
					if (WrcsWaveTypeToDigitalWaveType(rBody->SubData[0] , (INT8U *)&g_SysSts->OduSts.WaveDataType))
					{
						g_SysSts->OduSts.WaveDataFlag = TRUE;		// DDR Wave Grapth ??u 
						//Type
						SendData[0] = g_SysSts->OduSts.WaveDataType;		

						//Block ID
						g_SysSts->OduSts.WaveDataBlockID = 0x00;			//Clear
						SendData[1] = g_SysSts->OduSts.WaveDataBlockID;		


						RoCascadeID = g_SysSts->SysSubID.QRO % QRO_MAX;
						if (DebugCheckFunc(node_packet->node.np_type, DEBUG_2ND_RX_ENABLE)) fw_dbgf( D_PRO_CK, VT_MAGENTA "RoCascadeID[%d] \n" VT_END, RoCascadeID);
						//IP 
						//memcpy((INT8U *)&g_QroRcu[RoCascadeID].ip[0], (INT8U *)&g_SysSts->IPSts.OwnIp.IpAddr[0], 3);
						for ( i = 0; i < 3; i++) g_QroRcu[RoCascadeID].ip[i] = g_SysSts->IPSts.OwnIp.IpAddr[i];
						g_QroRcu[RoCascadeID].ip[3] = g_SysSts->IPSts.OwnIp.IpAddr[3] - 10;
						
						GenBodyFrame((id0 & 0x3F), id1, id2, SendData, 2, WaveGraphQue, &g_QroRcu[RoCascadeID], 0, NP_QRO_RCU);
						if (DebugCheckFunc(node_packet->node.np_type, DEBUG_2ND_RX_ENABLE)) g_QroRcu[RoCascadeID].WRCSSend.debug_st = ON;
						WRCS_ProDataAckTx(&g_QroRcu[RoCascadeID]);	
						//2016-09-06	g_QroRcu[RoCascadeID].WRCSSend.debug_st = OFF;

						
						//memcpy((INT8U *)&g_WaveSts->Type, (INT8U *)rBody->SubData, rBody->SubLength);		//Wrcs Protocol Data

						g_SysSts->OduSts.WaveDatSubID[0] = id0;	
						g_SysSts->OduSts.WaveDatSubID[1] = id1;	
						g_SysSts->OduSts.WaveDatSubID[2] = id2;	
						//g_SysSts->OduSts.WaveDataStep = WAVE_GRAPH_DATA_1ST_RSPS;

						if (DebugCheckFunc(node_packet->node.np_type, DEBUG_2ND_RX_ENABLE)) fw_dbgf( D_PRO_CK, VT_YELLOW "DDRWaveGraphQue RO -> Unit[%d], ip [%d][%d][%d][%d] \n" VT_END, NP_QRO_RCU, g_QroRcu[RoCascadeID].ip[0],g_QroRcu[RoCascadeID].ip[1],g_QroRcu[RoCascadeID].ip[2],g_QroRcu[RoCascadeID].ip[3]);
					}
					
				}
				else	//add on Digital
				{
					if (WrcsWaveTypeToDigitalWaveType(rBody->SubData[0] , (INT8U *)&g_SysSts->OduSts.WaveDataType))
					{
						g_SysSts->OduSts.WaveDataFlag = TRUE;		// DDR Wave Grapth ??u 
						//Type
						SendData[0] = g_SysSts->OduSts.WaveDataType;		

						//Block ID
						g_SysSts->OduSts.WaveDataBlockID = 0x00;			//Clear
						SendData[1] = g_SysSts->OduSts.WaveDataBlockID;		


						RoCascadeID = g_SysSts->SysSubID.QRO % QRO_MAX;
						if (DebugCheckFunc(node_packet->node.np_type, DEBUG_2ND_RX_ENABLE)) fw_dbgf( D_PRO_CK, VT_MAGENTA "RoCascadeID[%d] \n" VT_END, RoCascadeID);
						//IP 
						//memcpy((INT8U *)&g_QroRcu[RoCascadeID].ip[0], (INT8U *)&g_SysSts->IPSts.OwnIp.IpAddr[0], 3);
						
#if 0
						for ( i = 0; i < 3; i++) g_AddOnDig[RoCascadeID].ip[i] = g_SysSts->IPSts.OwnIp.IpAddr[i];
						g_AddOnDig[RoCascadeID].ip[3] = g_SysSts->IPSts.OwnIp.IpAddr[3] + 50;
#endif
						for ( i = 0; i < 4; i++) g_AddOnDig[RoCascadeID].ip[i] = g_IRoSts->FpgaIP[DTU_SISO][i];			//2016-07-25 check?
						
						GenBodyFrame((id0 & 0x3F), id1, id2, SendData, 2, WaveGraphQue, &g_AddOnDig[RoCascadeID], 0, NP_ADDON_DIGITAL);
						if (DebugCheckFunc(node_packet->node.np_type, DEBUG_2ND_RX_ENABLE)) g_AddOnDig[RoCascadeID].WRCSSend.debug_st = ON;
						WRCS_ProDataAckTx(&g_AddOnDig[RoCascadeID]);	
						//2016-09-06	g_AddOnDig[RoCascadeID].WRCSSend.debug_st = OFF;

						
						//memcpy((INT8U *)&g_WaveSts->Type, (INT8U *)rBody->SubData, rBody->SubLength);		//Wrcs Protocol Data

						g_SysSts->OduSts.WaveDatSubID[0] = id0;	
						g_SysSts->OduSts.WaveDatSubID[1] = id1;	
						g_SysSts->OduSts.WaveDatSubID[2] = id2;	
						//g_SysSts->OduSts.WaveDataStep = WAVE_GRAPH_DATA_1ST_RSPS;

						if (DebugCheckFunc(node_packet->node.np_type, DEBUG_2ND_RX_ENABLE)) fw_dbgf( D_PRO_CK, VT_YELLOW "DDRWaveGraphQue RO -> ADD ON DIG[%d], ip [%d][%d][%d][%d] \n" VT_END, NP_ADDON_DIGITAL, g_AddOnDig[RoCascadeID].ip[0],g_AddOnDig[RoCascadeID].ip[1],g_AddOnDig[RoCascadeID].ip[2],g_AddOnDig[RoCascadeID].ip[3]);
					}
				}
			}
			else	//??? node WaveGraphQue ???. ??? ID ???? ???? IP ?? ????.						
			{
				for ( i = 0; i < 4; i++) nPtr->ip[i] = DstIp[i];
				RcodeSetFunc(RCODE_MiBOS, 0, RESET, nPtr);		// Rsps -> PC : Rcode RCODE_MiBOS
				GenBodyFrame(id0, id1, id2, (INT8U *)rBody->SubData, rBody->SubLength, Comm, nPtr, 0, NodePacket);	
				if (DebugCheckFunc(node_packet->node.np_type, DEBUG_2ND_RX_ENABLE)) nPtr->WRCSSend.debug_st = ON;
				WRCS_ProDataAckTx(nPtr);				
			}	
		}
		break;
		
		case BROADCAST_CMD:
		{
			nPtr->BroadCastUnit = SubIDToBroadcastIpInformation((ST_SubIDStr *)&rBody->SubID);
			if (DebugCheckFunc(node_packet->node.np_type, DEBUG_2ND_RX_ENABLE)) fw_dbgf( D_COM_CK, "BroadCastUnit[%d] \n", nPtr->BroadCastUnit);
			
			if ( ((nPtr->BroadCastUnit >= QEMHS_RET) && (nPtr->BroadCastUnit <= QHUB3_RET)) ||
				 ((nPtr->BroadCastUnit >= QAEMHS_RET) && (nPtr->BroadCastUnit <= QASHS3_RET)) )
			{
				//2016-04-27	if (nPtr->BroadCastUnit >= QAMHS_RET)
				//2016-04-27	{
				//2016-04-27		prnElapsedTime("BroadCast Comm[0x%x] ID [0x%x][0x%x][0x%x]", Comm, id0, id1, id2);
				//2016-04-27		setTimeWatch();
				//2016-04-27	}

				UpNode_AnalyzeAidData(nPtr, FALSE);	//Data Update
			}
		}
		break;

		case BroadCastTopologyQue:
		{
			nPtr->BroadCastUnit = SubIDToBroadcastIpInformation((ST_SubIDStr *)&rBody->SubID);
			if (DebugCheckFunc(DEBUG_3TH_TOPOLOGY, DEBUG_2ND_RX_ENABLE)) 
				fw_dbgf( D_COM_CK, "BroadCastUnit[%d] node[%s]\n", nPtr->BroadCastUnit, Node_type_str(node_packet->node.np_type));
			
			
			if ( ((nPtr->BroadCastUnit >= QEMHS_RET) && (nPtr->BroadCastUnit <= QHUB3_RET)) || 
				 ((nPtr->BroadCastUnit >= QAEMHS_RET) && (nPtr->BroadCastUnit <= QASHS3_RET)) )
			{
				BroadCastTopologyFunc(nPtr);	//Topologe Data Update
			}
		}
		break;

        case BROADCAST_CTRL_CMD:
		{
			if (g_SysSts->SelfSts.RvsSelfTestStep == RVS_SELF_TEST_NO_CHECK)	//2014-08-19 Rvs ??? ????? ???? ???? ????.
			{
				CWAllOff();
			}
		}
		break;

		case RestartSCODE:
		{
			if (SubIDToIpInformation((ST_SubIDStr *)&rBody->SubID, DstIp, COMM_EHTERNET, &NodePacket) == OWN_QRO_RET)		// Ethernet???? ???? CMD?? ??? ID?? ?????? ODU Table ??u
			{
				RcodeSetFunc(RCODE_MiBOS, 0, RESET, nPtr);		// Rsps -> PC : Rcode RCODE_MiBOS
				GenBodyFrame(id0, id1, id2, (INT8U *)rBody->SubData, rBody->SubLength, Comm, nPtr, 0, nPtr->SendNodeType);
				if (DebugCheckFunc(node_packet->node.np_type, DEBUG_2ND_RX_ENABLE)) nPtr->WRCSSend.debug_st = ON;
				WRCS_ProDataAckTx(nPtr);	

				if (g_SysSts->FwUpdateMode == RESET)		//2015-10-04
				{
					ST_APP_Update update_info = {0,};	//2016-08-16

					//WriteEEprom(ResetCaseBp, FWDownReset);

					fw_dbgf( D_DN_CK, VT_RED "FileTpye[0x%x]\n" VT_END, FileTpye);

					if ( FILE_UBOOT_APP_ZIP == FileTpye )
					{
						ST_zip_Info Unzip_Info = { DOWNLOAD_UBOOT_UNZIP_PATH,
						                           DOWNLOAD_PATH            ,
						                           UBOOT_FIRMWARE_FILE      ,
						                           AGENT_COMPRESS_DOWNLOAD  };		

						fw_dbgf( D_DN_CK, VT_RED "FILE_UBOOT_APP_ZIP UNZIP\n" VT_END);
						command( COMMAND_UNZIP, &Unzip_Info );
					}
					else if ( FILE_ZIP == FileTpye )
					{
						ST_zip_Info Unzip_Info = { DOWNLOAD_UNZIP_PATH,
						                           DOWNLOAD_PATH      ,
						                           FIRMWARE_FILE      ,
						                           AGENT_COMPRESS_DOWNLOAD };		

						command( COMMAND_UNZIP, &Unzip_Info );
					}
					else if ( FILE_UBOOT == FileTpye )
					{
						CpuResetBuffSet(FWDownReset);

						snprintf(update_info.file_name[FILE_UBOOT ], PATH_NAME_SIZE_MAX, "%s", UBOOT_FILE);
						        update_info.file_name[FILE_KERNEL][0] = '\0';
						        update_info.file_name[FILE_RFS   ][0] = '\0';
						        update_info.file_name[FILE_APP   ][0] = '\0';

						fw_dbgf( D_INFO, "[ UBoot ] Firmware Download & Reboot \n");	
						//sys_sleep(1000);

						update_info.is_reboot = 1;
						g_SysSts->AliveSendFlag = FALSE;
						g_SysSts->IOCheckFlag = FALSE;

	//lew 2015-04-22					WriteEEprom(Bp_UBootUpdateCheck, 0xA5);
						
						command( COMMAND_FIRMWARE_UPDATE, &update_info );
					}
					else if ( FILE_KERNEL == FileTpye )
					{
						CpuResetBuffSet(FWDownReset);

						        update_info.file_name[FILE_UBOOT ][0] = '\0';			//lew 2015-04-22
						snprintf(update_info.file_name[FILE_KERNEL], PATH_NAME_SIZE_MAX, "%s", KERNEL_FILE);
						        update_info.file_name[FILE_RFS   ][0] = '\0';			//lew 2015-04-22
						        update_info.file_name[FILE_APP   ][0] = '\0';			//lew 2015-04-22

						fw_dbgf( D_INFO, "[ Kernel ] Firmware Download & Reboot \n");	
						//sys_sleep(1000);

						update_info.is_reboot = 1;
						g_SysSts->AliveSendFlag = FALSE;
						g_SysSts->IOCheckFlag = FALSE;
						command( COMMAND_FIRMWARE_UPDATE, &update_info );
					}
					else if ( FILE_RFS == FileTpye )
					{
						CpuResetBuffSet(FWDownReset);

						        update_info.file_name[FILE_UBOOT ][0] = '\0';	//lew 2015-04-22
	                            update_info.file_name[FILE_KERNEL][0] = '\0';	//lew 2015-04-22
						snprintf(update_info.file_name[FILE_RFS   ], PATH_NAME_SIZE_MAX, "%s", RFS_FILE);
	                            update_info.file_name[FILE_APP   ][0] = '\0';	//lew 2015-04-22

						fw_dbgf( D_INFO, "[ Rootfs ] Firmware Download & Reboot \n");	
						//sys_sleep(1000);

						update_info.is_reboot = 1;
						g_SysSts->AliveSendFlag = FALSE;
						g_SysSts->IOCheckFlag = FALSE;
						command( COMMAND_FIRMWARE_UPDATE, &update_info );				
					}
					else if ( FILE_APP == FileTpye )
					{
						CpuResetBuffSet(FWDownReset);

						        update_info.file_name[FILE_UBOOT ][0] = '\0';	//lew 2015-04-22
	                            update_info.file_name[FILE_KERNEL][0] = '\0';	//lew 2015-04-22
	                            update_info.file_name[FILE_RFS   ][0] = '\0';	//lew 2015-04-22
						snprintf(update_info.file_name[FILE_APP   ], PATH_NAME_SIZE_MAX, "%s", APP_FILE);

						fw_dbgf( D_INFO, "[ APP ] Firmware Download & Reboot \n");	
						//sys_sleep(1000);

						update_info.is_reboot = 1;

						
						g_SysSts->AliveSendFlag = FALSE;
						g_SysSts->IOCheckFlag = FALSE;
						command( COMMAND_FIRMWARE_UPDATE, &update_info );
					}
	// [E]

				}
				else	// User Reset
				{
					CpuResetBuffSet(UserReset);
					command( COMMAND_REBOOT_CONTROL, NULL );					
				}	

				
			}
		}	
		break;
#if 1

		case AlarmSCODE:
		{
			g_SysSts->AlmSts.AlarmCheckRetryCnt[ALM_TYPE_INX_CURR] = RESET;
			g_SysSts->AlmSts.chkDnrAlarmReport = RESET;
			g_SysSts->AlmSts.ResetAlarmFlag = TRUE;

			TimerRegist(TimerAlmReportRetry, Time1Sec*1L);	//2015-10-15
#ifdef NEVER
			if (CurrBuff[DataCnt++] == TRUE)
			{
				AlarmReportQueueDe();
				CurrBuff[DataCnt++] = FALSE;
			}
#endif /* NEVER */
			//printf("[%s] 50\n", __FUNCTION__);
			//if (DebugMode[0] && ((DebugMode[2] == 200) || (DebugMode[2] == 100)))USART1Printf("Alarm Rsps Recv\n");	

			if (g_IRoSts->IRoAlm.AmpStandbyModeEmergencyClearOnOff == ALARM)
				g_IRoSts->IRoAlm.AmpStandbyModeEmergencyClearOnOff = NORMAL;	//2019-05-26 AMP,Mimo Standby mode


			AutoResetDigitalBDResetCtrl();

			//printf("[%s] 51\n", __FUNCTION__);
			fw_dbgf( D_INFO, VT_RED "AlarmSCODE Recv\n" VT_END);
		}
		break;

		case SuppressionAlarmSCODE:
		{
			g_SysSts->AlmSts.AlarmCheckRetryCnt[ALM_TYPE_INX_SUP] = RESET;
			g_SysSts->AlmSts.chkDnrAlarmReport = RESET;
			g_SysSts->AlmSts.ResetAlarmFlag = TRUE;

			//if (DebugMode[0] && ((DebugMode[2] == 200) || (DebugMode[2] == 100)))USART1Printf("Sup Alarm Rsps Recv\n");	

		}
		break;
#endif /* NEVER */
		

		case AlarmMaskSetSCODE:
			if (SubIDToIpInformation((ST_SubIDStr *)&rBody->SubID, DstIp, COMM_EHTERNET, &NodePacket) == OWN_QRO_RET)		// Ethernet???? ???? CMD?? ??? ID?? ?????? ODU Table ??u
			{
				g_IRoSts->AlarmMask = rBody->SubData[0];

				RcodeSetFunc(rBody->RCode.Data, 0, RESET, nPtr);		// Recv Rsps	
				GenBodyFrame(id0, id1, id2, (INT8U *)rBody->SubData, rBody->SubLength, Comm, nPtr, 0, nPtr->SendNodeType);
				if (DebugCheckFunc(node_packet->node.np_type, DEBUG_2ND_RX_ENABLE)) nPtr->WRCSSend.debug_st = ON;
				WRCS_ProDataAckTx(nPtr);	

				WriteEEprom(Bp_AlarmMask, g_IRoSts->AlarmMask);
			}
		break;

#if 1

		case ModuleInformStsQue:	
		{
			Ret = SubIDToIpInformation((ST_SubIDStr *)&rBody->SubID, DstIp, COMM_EHTERNET, &NodePacket); 

			if (DebugCheckFunc(node_packet->node.np_type, DEBUG_2ND_RX_ENABLE)) fw_dbgf( D_COM_CK, "ModuleInformStsQue [%d] SendNodeType[%d]\n", Ret, NodePacket);
			
			if (Ret == OWN_QRO_RET)
			{
				tcnt = GenModuleAutoInformSts(TRUE, sBody->SubData);
				RcodeSetFunc(rBody->RCode.Data, 0, RESET, nPtr);		// Recv Rsps
				GenBodyFrame(id0, id1, id2, (INT8U *)sBody->SubData, tcnt, Comm, nPtr, 0, nPtr->SendNodeType);//NodePacket);
				if (DebugCheckFunc(node_packet->node.np_type, DEBUG_2ND_RX_ENABLE)) nPtr->WRCSSend.debug_st = ON;
				WRCS_ProDataAckTx(nPtr);
			}
			else		
			{
				nPtr->SendNodeType = SetDirection(DIRECTION_STATUS, nullData, TRUE);
				GenBodyFrame(id0, id1, id2, (INT8U *)rBody->SubData, rBody->SubLength, Comm, nPtr, 0, nPtr->SendNodeType);
				if (DebugCheckFunc(node_packet->node.np_type, DEBUG_2ND_RX_ENABLE)) nPtr->WRCSSend.debug_st = ON;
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
				if (DebugCheckFunc(node_packet->node.np_type, DEBUG_2ND_RX_ENABLE)) nPtr->WRCSSend.debug_st = ON;
				WRCS_ProDataAckTx(nPtr);
				sys_sleep(100);
				
			}
			else		//??? ???? Ethernet???? ????.
			{
				SetDirection(DIRECTION_INVENTORYSET, nPtr->SendNodeType, FALSE);
				GenBodyFrame(id0, id1, id2, (INT8U *)rBody->SubData, rBody->SubLength, Comm, nPtr, 0, NodePacket);
				if (DebugCheckFunc(node_packet->node.np_type, DEBUG_2ND_RX_ENABLE)) nPtr->WRCSSend.debug_st = ON;
				WRCS_ProDataAckTx(nPtr);
			}
		}
		break;
#endif /* NEVER */

		case AutoIDSetQue:
		{
			Ret = SubIDToIpInformation((ST_SubIDStr *)&rBody->SubID, DstIp, COMM_EHTERNET, &NodePacket); 
			
			if (Ret == OWN_QRO_RET) //PC RO ??? ??u
			{
				//????
			}
			else	 //PC ??? ??? ??u 
			{
				nPtr->SendNodeType = SetDirection(DIRECTION_AUTO_ID_CTRL, nullData, TRUE);

				if (nPtr->SendNodeType == NP_UDP_UNDEFINE)
				{
					for ( i = 0; i < 4; i++) nPtr->ip[i] = g_SysSts->SetDirect_AutoIDCtrlIp[i];	//Src IP Backup
				}
				else
				{
					for ( i = 0; i < 4; i++) nPtr->ip[i] = 0x00;								// Serial GUI. 
					nPtr->SendNodeType = NP_SERIAL_GUI;
				}
				
				RcodeSetFunc(rBody->RCode.Data, 0, RESET, nPtr);		// Recv Rsps
				GenBodyFrame(id0, id1, id2, (INT8U *)rBody->SubData, rBody->SubLength, Comm, nPtr, 0, nPtr->SendNodeType);	
				if (DebugCheckFunc(node_packet->node.np_type, DEBUG_2ND_RX_ENABLE)) nPtr->WRCSSend.debug_st = ON;
				WRCS_ProDataAckTx(nPtr);	

				//fw_dbgf( D_COM_CK, VT_GREEN "AutoIDSetQue SendNodeType[%d], IP %d.%d.%d.%d \n" VT_END, nPtr->SendNodeType, nPtr->ip[0], nPtr->ip[1], nPtr->ip[2], nPtr->ip[3]);
			}
		}
		break;

		case DownloadCMD:
		case DownloadCMDConfirm:
		case DownLoadData:
		case DownLoadDataConfirm:	
		case DownloadCMD_UpdateTime:		
		{
			if (DebugCheckFunc(node_packet->node.np_type, DEBUG_2ND_RX_ENABLE)) fw_dbgf( D_INFO, VT_GREEN "Download comm [0x%x], NodePacket[%d]" VT_END, Comm, nPtr->SendNodeType);

			if (SubIDToIpInformation((ST_SubIDStr *)&rBody->SubID, DstIp, COMM_EHTERNET, &NodePacket) == OWN_QRO_RET)		// Ethernet???? ???? CMD?? ??? ID?? ?????? ???ε?
			{
				WRCS_DownLoadGiveupTimerSet(C_DL_TOTAL_MDL_INX_MAX);	//Rcu Download all polling x		WRCS_DownLoadGiveupTimerSet(TRUE);
				//for ( i = 0; i < 4; i++) nPtr->ip[i] = DstIp[i];
				if (DebugCheckFunc(node_packet->node.np_type, DEBUG_2ND_RX_ENABLE)) nPtr->WRCSSend.debug_st = ON;
				WRCS_DownloadFunc(nPtr, node_packet);
			}
			else	// PC GUI???? ??u?? ??? Node Download ????.
			{
				GenBodyFrame(id0, id1, id2, (INT8U *)rBody->SubData, rBody->SubLength, Comm, nPtr, 0, NP_SERIAL_GUI);
				if (DebugCheckFunc(node_packet->node.np_type, DEBUG_2ND_RX_ENABLE)) nPtr->WRCSSend.debug_st = ON;
				WRCS_ProDataAckTx(nPtr);	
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
			INT8U UnitType = PAU_MAX;

			Ret = SubIDToIpInformation((ST_SubIDStr *)&rBody->SubID, DstIp, COMM_SERIAL, &NodePacket); 
			
			if (DebugCheckFunc(node_packet->node.np_type, DEBUG_2ND_RX_ENABLE)) fw_dbgf( D_INFO, VT_GREEN "SubData [0x%x][0x%x][0x%x]" VT_END, rBody->SubData[0],rBody->SubData[1],rBody->SubData[2] );

			if ( Ret == OWN_QRO_RET)	//PC RO ??? ID ??? ???ε?
			{		
				
				if ( (rBody->SubData[0] != 0x00) || ((rBody->SubData[1] != 0x01) && (rBody->SubData[1] != 0x02)) )// || (rBody->SubData[2] == 0x00))		//Module ID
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
				if (DebugCheckFunc(node_packet->node.np_type, DEBUG_2ND_RX_ENABLE)) fw_dbgf( D_INFO, VT_GREEN "Recv Download 0x%x Command" VT_END, Comm );

				SetDirection(DIRECTION_DOWNLOAD, nPtr->SendNodeType, FALSE);
				for ( i = 0; i < 4; i++) g_SysSts->SetDirect_DownLoadIp[i] = node_packet->node.ip[i];	//Return Backup
				g_SysSts->SetDirect_DownLoadRcode = rBody->RCode.Data;									//Return Backup

#ifdef NEVER	//2016-07-28
				if (Comm == Module_DownloadCMD_UpdateTime)	//2015-03-20
				{
					if (UnitType != 0xFF)
					{
						FwUpdateModeSetFunc(UnitType, rBody->SubData[6]);
					}
				}					
#endif /* NEVER */
				if (UnitType == UNIT_TYPE_DTU)	//DTU
				{
					nPtr->SendNodeType = SendNodeType;
					GenBodyFrame(id0, id1, id2, (INT8U *)&rBody->SubData[3], (rBody->SubLength - 3), Comm, nPtr, 0, nPtr->SendNodeType);	
					if (rBody->SubData[1] == 0x01)		//Siso Type
						for ( i = 0; i < 4; i++) nPtr->ip[i] = g_IRoSts->FpgaIP[DTU_SISO][i];//g_NodeMappingTable[SendNodeType].ip[i];
					else
						for ( i = 0; i < 4; i++) nPtr->ip[i] = g_IRoSts->FpgaIP[DTU_MIMO][i];
					//if (DebugCheckFunc(node_packet->node.np_type, DEBUG_2ND_RX_ENABLE)) 
					nPtr->WRCSSend.debug_st = ON;
					WRCS_ProDataAckTx(nPtr);
				}
				else if (UnitType == UNIT_TYPE_PSU)	//PSU
				{
					if (DebugCheckFunc(node_packet->node.np_type, DEBUG_2ND_RX_ENABLE)) g_PsuPtr->AMPSend.debug_st = ON;
					nPtr->SendNodeType = SendNodeType;
					AMP_ProDataAckTx(PSU_IRO_DST_ID, 0, (INT8U *)&rBody->SubData[3], (rBody->SubLength - 3), WrcsDlCmdToAmpDlCmd(Comm), g_PsuPtr);
//					g_PsuPtr->AMPSend.debug_st = OFF;
				}				
				else		//AMP
				{
					if (DebugCheckFunc(node_packet->node.np_type, DEBUG_2ND_RX_ENABLE)) g_AmpPtr[UnitType].AMPSend.debug_st = ON;
					//AMP_ProDataAckTx(PAU_DstID, 0, (INT8U *)&rBody->SubData[3], (rBody->SubLength - 3), (Comm - 0x70), &g_AmpPtr[UnitType]);
					//2015-10-30	AMP_ProDataAckTx(UnitType, 0, (INT8U *)&rBody->SubData[3], (rBody->SubLength - 3), (Comm - 0x70), &g_AmpPtr[UnitType]);
					AMP_ProDataAckTx(UnitType, 0, (INT8U *)&rBody->SubData[3], (rBody->SubLength - 3), WrcsDlCmdToAmpDlCmd(Comm), &g_AmpPtr[UnitType]);
					
					//2016-09-06	g_AmpPtr[UnitType].AMPSend.debug_st = OFF;
				}
			}
			else	// PC GUI???? ??u?? ??? Node Download ????.
			{
				RcodeSetFunc(RCODE_MiBOS, 0, RESET, nPtr);		// Rsps -> PC : Rcode RCODE_MiBOS
				GenBodyFrame(id0, id1, id2, (INT8U *)rBody->SubData, rBody->SubLength, Comm, nPtr, 0, NP_SERIAL_GUI);
				if (DebugCheckFunc(node_packet->node.np_type, DEBUG_2ND_RX_ENABLE)) nPtr->WRCSSend.debug_st = ON;
				WRCS_ProDataAckTx(nPtr);	
			}
		}
		break;
#endif
		
		case C_DownloadCMD:
		case C_DownloadCMDConfirm:
		case C_DownLoadData:
		case C_DownLoadDataConfirm:	
		{
//			Ret = SubIDToIpInformation((ST_SubIDStr *)&rBody->SubID, DstIp, COMM_SERIAL, &NodePacket);

//			fw_dbgf( D_INFO, VT_GREEN "CDL DownLoad SubData [0x%x][0x%x][0x%x]\n" VT_END, rBody->SubData[0],rBody->SubData[1],rBody->SubData[2] );
//			if (Ret == OWN_QRO_RET)
//			{
				WRCS_C_DownloadFunc(nPtr,node_packet);
//			}
		}
		break;


		case TopologyQue:	//????? ??? ???? -> PC
		{
			nPtr->SendNodeType = SetDirection(DIRECTION_TOPOLOGY, nullData, TRUE);

			if (nPtr->SendNodeType == NP_UDP_UNDEFINE)	//UDP GUI ,  ????????? ???? ?ø? ????.
			{
				for ( i = 0; i < 4; i++) nPtr->ip[i] = g_SysSts->SetDirect_Src_StatusIp[i];				//Src IP Backup
			}
			else 										//Serial GUI ,  ????????? ???? ?ø? ????.
			{
				for ( i = 0; i < 4; i++) nPtr->ip[i] = 0x00;								// Serial GUI. 
				nPtr->SendNodeType = NP_SERIAL_GUI;
			}

			if (DebugCheckFunc(node_packet->node.np_type, DEBUG_2ND_RX_ENABLE)) nPtr->WRCSSend.debug_st = ON;

			RcodeSetFunc(RCODE_MiBOS, 0, RESET, nPtr);		// Rsps -> PC : Rcode RCODE_MiBOS
			GenBodyFrame(id0, id1, id2, (INT8U *)rBody->SubData, rBody->SubLength, Comm, nPtr, 0, nPtr->SendNodeType);
			WRCS_ProDataAckTx(nPtr);				

			//fw_dbgf( D_COM_CK, VT_GREEN "StatusQue SendNodeType[%d], IP %d.%d.%d.%d \n" VT_END, nPtr->SendNodeType, nPtr->ip[0], nPtr->ip[1], nPtr->ip[2], nPtr->ip[3]);
		}
		break;


		case TcpIpConnectCMD:
		{
			if (SubIDToIpInformation((ST_SubIDStr *)&rBody->SubID, DstIp, COMM_SERIAL, &NodePacket) == OWN_QRO_RET)	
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
			else	// Pc GUI???? ??u?? ??? Node Table ????.
			{
				RcodeSetFunc(RCODE_MiBOS, 0, RESET, nPtr);		// Rsps -> PC : Rcode RCODE_MiBOS
				GenBodyFrame(id0, id1, id2, (INT8U *)rBody->SubData, rBody->SubLength, Comm, nPtr, 0, NP_SERIAL_GUI);
				if (DebugCheckFunc(NP_ADDON_RCU, DEBUG_2ND_RX_ENABLE)) nPtr->WRCSSend.debug_st = ON;
				WRCS_ProDataAckTx(nPtr);	
			}
		}
		break;


		case TestResultCMD:
			if (SubIDToIpInformation((ST_SubIDStr *)&rBody->SubID, DstIp, COMM_SERIAL, &NodePacket) == OWN_QRO_RET)		//??? RO
			{
				//RcodeSetFunc(RCODE_MiBOS, 0, RESET, nPtr);		// Rsps -> PC : Rcode RCODE_MiBOS
				RcodeSetFunc(rBody->RCode.Data, 0, RESET, nPtr);		// Recv Rsps
				GenBodyFrame(id0, id1, id2, (INT8U *)g_SimReportSts, (sizeof(ST_SimReport)*SIM_MAX), Comm, nPtr, 0, node_packet->node.np_type);		
				if (DebugCheckFunc(node_packet->node.np_type, DEBUG_2ND_RX_ENABLE)) nPtr->WRCSSend.debug_st = ON;
				WRCS_ProDataAckTx(nPtr);				
			}
			else	// Pc GUI???? ??u?? ??? Node Table ????.
			{
				RcodeSetFunc(RCODE_MiBOS, 0, RESET, nPtr);		// Rsps -> PC : Rcode RCODE_MiBOS
				GenBodyFrame(id0, id1, id2, (INT8U *)rBody->SubData, rBody->SubLength, Comm, nPtr, 0, NP_SERIAL_GUI);
				if (DebugCheckFunc(NP_ADDON_RCU, DEBUG_2ND_RX_ENABLE)) nPtr->WRCSSend.debug_st = ON;
				WRCS_ProDataAckTx(nPtr);	
			}			
		break;

		
		default:
		break;
	}

}




INT8U UpNode_AnalyzeAidData(ST_ProtocolPtr *nPtr, INT8U Ctrl)
{
	
	INT8U i = 0;
	INT8U A_ID[2];
	INT8U rAID_Value[255];
	INT8U Length = 0;

	INT16U Cnt = 0;
	INT16U AID_Command = 0x0000;
	
	ST_WRCSFrame *Recv = &nPtr->WRCSRecv;
	ST_BodyFrame *BodyFrame = &Recv->BodyFrame[0];//Recv->cBody%2];

	//INT8U rval = FALSE;
	
	if(Ctrl) g_SysSts->RcuReset = FALSE;
	
	while(BodyFrame->SubLength > Cnt)
	{
		A_ID[0] = (INT8U)(BodyFrame->SubData[Cnt++]);
		A_ID[1] = (INT8U)(BodyFrame->SubData[Cnt++]);

		AID_Command = ((INT16U)(A_ID[0] << 8)& 0xff00) | ((INT16U)(A_ID[1] & 0x00ff));
		Length = BodyFrame->SubData[Cnt++];
		if( Length >= sizeof(rAID_Value)) break;
		for (i = 0; i < Length; i++) rAID_Value[i] = (INT8U)(BodyFrame->SubData[Cnt++]);

		IRo_BroadcastStatus_Update(nPtr->BroadCastUnit, AID_Command, rAID_Value, Length, Ctrl);
#ifdef NEVER
			 if (nPtr->SendNodeType == NP_QEMHS_RCU)  QEMHS_BroadcastStatus_Update(AID_Command, rAID_Value, Length, Ctrl);
		else if (nPtr->SendNodeType == NP_QMHS_RCU)   QMHS_BroadcastStatus_Update(AID_Command, rAID_Value, Length, Ctrl);
		else if ( ((nPtr->SendNodeType == NP_QHUB1_RCU) && (nPtr->BroadCastUnit == QSHS1_RET)) ||
				  ((nPtr->SendNodeType == NP_QHUB2_RCU) && (nPtr->BroadCastUnit == QSHS2_RET)) ||
				  ((nPtr->SendNodeType == NP_QHUB3_RCU) && (nPtr->BroadCastUnit == QSHS3_RET)) )
		{
			QSHS_BroadcastStatus_Update(AID_Command, rAID_Value, Length, Ctrl, nPtr->BroadCastUnit);
		}
		else if ( ((nPtr->SendNodeType == NP_QHUB1_RCU) && (nPtr->BroadCastUnit == QHUB1_RET)) ||
				  ((nPtr->SendNodeType == NP_QHUB2_RCU) && (nPtr->BroadCastUnit == QHUB2_RET)) ||
				  ((nPtr->SendNodeType == NP_QHUB3_RCU) && (nPtr->BroadCastUnit == QHUB3_RET)) )
		{
			QHUB_BroadcastStatus_Update(AID_Command, rAID_Value, Length, Ctrl, nPtr->BroadCastUnit);
		}				  
		else if (nPtr->SendNodeType == NP_ADDON_QEMHS_RCU)  QAEMHS_BroadcastStatus_Update(AID_Command, rAID_Value, Length, Ctrl);
		else if (nPtr->SendNodeType == NP_ADDON_QMHS_RCU)   QAMHS_BroadcastStatus_Update(AID_Command, rAID_Value, Length, Ctrl);
		else if ( ((nPtr->SendNodeType == NP_ADDON_QHUB1_RCU) && (nPtr->BroadCastUnit == QASHS1_RET)) ||
				  ((nPtr->SendNodeType == NP_ADDON_QHUB2_RCU) && (nPtr->BroadCastUnit == QASHS2_RET)) ||
				  ((nPtr->SendNodeType == NP_ADDON_QHUB3_RCU) && (nPtr->BroadCastUnit == QASHS3_RET)) )
		{
			QASHS_BroadcastStatus_Update(AID_Command, rAID_Value, Length, Ctrl, nPtr->BroadCastUnit);
		}
#endif /* NEVER */
		if(Cnt >= BodyFrame->SubLength) break;
	}

#if 1
	//2015-11-02
	if (nPtr->SendNodeType == NP_QMHS_RCU)
	{
		if (g_SysSts->BroadSts.BroadcastDtuFirstFlag_QMHS == TRUE)
		{
			if (g_SysSts->BroadSts.BroadcastDtuCnt_QMHS++ > BROAD_DTU_CNT)
			{
				g_SysSts->BroadSts.BroadcastDtuCnt_QMHS	= BROAD_DTU_CNT + 1;
			}
			
		}
		else
		{
			g_SysSts->BroadSts.BroadcastDtuCnt_QMHS = 0;
		}

		if (DebugCheckFunc(DEBUG_3TH_CFNC, DEBUG_2ND_TX_ENABLE)) 
		{
			fw_dbgf( D_COM_CK, VT_GREEN "BroadcastDtuCnt_QMHS[%d]\n" VT_END,g_SysSts->BroadSts.BroadcastDtuCnt_QMHS);	
			fw_dbgf( D_COM_CK, VT_GREEN "BroadcastDtuFirstFlag_QMHS[%d]\n" VT_END,g_SysSts->BroadSts.BroadcastDtuFirstFlag_QMHS);	
		}
	}
#endif /* NEVER */



	nPtr->BroadCastUnit = 0x00; 	//???? ???? Data?? Broadcast Data?? ??? ??츦 ????? Clear

	return TRUE;
}

void IRo_BroadcastStatus_Update(INT8U NodeType, INT16U AID_Command, INT8U *AID_Value, INT8U Length, INT8U Ctrl)
{
#if 1
	INT8U i = 0;
	ST_UpnodeBroadStr *Sts = NULL;
	INT8U BrInx = 0;
	INT8U RoInx = 0;
//	INT8U NullData[4] = {0,};
//	INT8U TopNodeType = 0;
	INT8U Node = 0;
#ifdef NEVER
	if (DebugCheckFunc(NP_ADDON_QEMHS_RCU, DEBUG_2ND_RX_ENABLE)) fw_dbgf( D_COM_CK, VT_RED "BroadcastStatus_Update\n" VT_END);

	if (DebugCheckFunc(NP_ADDON_QHUB1_RCU, DEBUG_2ND_RX_ENABLE)) fw_dbgf( D_COM_CK, VT_RED "QASHS1 Broad[%d]\n" VT_END, Node);
	if (DebugCheckFunc(NP_ADDON_QHUB2_RCU, DEBUG_2ND_RX_ENABLE)) fw_dbgf( D_COM_CK, VT_RED "QASHS2 Broad[%d]\n" VT_END, Node);
	if (DebugCheckFunc(NP_ADDON_QHUB3_RCU, DEBUG_2ND_RX_ENABLE)) fw_dbgf( D_COM_CK, VT_RED "QASHS3 Broad[%d]\n" VT_END, Node);
#endif /* NEVER */
	
	switch(NodeType)
	{
		case QAEMHS_RET:
			Sts = g_QEiMHSBroadSts;
			g_SysSts->BroadSts.AddOnBroadcastFirstRecvFlag_QEMHS = TRUE;
			g_SysSts->BroadSts.AddOnBroadcastFirstRecvUpNodeFlag_QEMHS = TRUE;
		break;
		case QAMHS_RET:
			Sts = g_QiMHSBroadSts;
			g_SysSts->BroadSts.AddOnBroadcastFirstRecvFlag_QMHS = TRUE;
			g_SysSts->BroadSts.AddOnBroadcastFirstRecvUpNodeFlag_QMHS = TRUE;

		break;	
		case QASHS1_RET:
		case QASHS2_RET:
		case QASHS3_RET:
			Node = NodeType - QASHS1_RET;
			if (Node >= QSHS_QHUB_MAX) return;
			Sts = &g_QiSHSBroadSts[Node];
			g_SysSts->BroadSts.AddOnBroadcastFirstRecvFlag_QSHS[Node] = TRUE;
			g_SysSts->BroadSts.AddOnBroadcastFirstRecvUpNodeFlag_QSHS[Node] = TRUE;
		break;		
		default:
			return;
		break;
	}
	
	AddOnEthCommLinkFailRst(NodeType);
	
	switch(AID_Command)
	{
		case Aid_MCUSwVer://Aid_SystemVer:		//2015-04-06
			if ( (NodeType == QAEMHS_RET) || (NodeType == QAMHS_RET) )
			{
				g_SysSts->BroadSts.TopNodeVersionRecvFlag = TRUE;
			}
		break;
	
		case Aid_RepeaterAlarm: 	
			if (NodeType == QAEMHS_RET)
			{
				memcpy((INT8U *)&Sts->QEiMHSFlag, (INT8U *)AID_Value, sizeof(ST_QEiMHSAlarmDataStr) * 2);
			}		
			else if (NodeType == QAMHS_RET)
			{
				memcpy((INT8U *)&Sts->QiMHSFlag, (INT8U *)AID_Value, sizeof(ST_QiMHS_AiHSAlarmDataStr) * 2);
				//memcpy((INT8U *)&Sts->QiMHSAlm, (INT8U *)&AID_Value[sizeof(ST_QiMHS_AiHSAlarmDataStr)], sizeof(ST_QiMHS_AiHSAlarmDataStr));
				//fw_dbgf( D_COM_CK, VT_MAGENTA "Data [0x%X][0x%X][0x%X][0x%X] size[%d]\n" VT_END, Sts->QiMHSAlm.Data[14], Sts->QiMHSAlm.Data[15], Sts->QiMHSAlm.Data[16], Sts->QiMHSAlm.Data[17], sizeof(ST_QiMHS_AiHSAlarmDataStr));
			}				
			else if ( (NodeType >= QASHS1_RET) && (NodeType <= QASHS3_RET) )
			{
				memcpy((INT8U *)&Sts->QiSHSFlag, (INT8U *)AID_Value, sizeof(ST_QiMHS_AiHSAlarmDataStr) * 2);
			}			
		break;		
		
		case Aid_RepeaterType: 		//2016-05-24
			memcpy((INT8U *)&Sts->RepeaterType, (INT8U *)AID_Value, 2);
			if (NodeType == QAMHS_RET)
			{
				g_SysSts->BroadSts.BroadcastRptType_iMHS = TRUE;	//2017-04-24 TypeMissmatch
			}	
			else if ( (NodeType == QASHS1_RET) || (NodeType == QASHS2_RET) || (NodeType == QASHS3_RET) )
			{
				g_SysSts->BroadSts.BroadcastRptType_iSHS[Node] = TRUE;	//2017-06-01 TypeMissmatch
			}			
		break;		

		case Aid_EvdoFaLdOnOff:							
			memcpy((INT8U *)&Sts->EvdoFaLdOnOff, (INT8U *)AID_Value, 3);
		break;
		case Aid_CdmaFAPwr:							
			memcpy((INT8U *)&Sts->CdmaFAPwr, (INT8U *)AID_Value, 8);
		break;

		case Aid_BtsUse:
			memcpy((INT8U *)&Sts->BtsUse, (INT8U *)AID_Value, 2);
		break;		
		case Aid_FA_2G:							
			memcpy((INT8U *)&Sts->FA_2G, (INT8U *)AID_Value, 6);
		break;
		case Aid_FA_3G:							
			memcpy((INT8U *)&Sts->FA_3G, (INT8U *)AID_Value, 4);
		break;
		case Aid_FA_WiBro0:							
			memcpy((INT8U *)&Sts->FA_WiBro0, (INT8U *)AID_Value, 2);
		break;
		case Aid_FA_Ext3G:							
			memcpy((INT8U *)&Sts->FA_Ext3G, (INT8U *)AID_Value, 4);
		break;

		
		case Aid_NodeType:						
			Sts->NodeType = AID_Value[0];
		break;

		case Aid_iEmhsMhsShsHubSumAlarm: 						
			Sts->iEmhsMhsShsHubSumAlarm = AID_Value[0];
		break;
		
		case Aid_RefSignalType:							
			Sts->RefSignalType = AID_Value[0];
		break;


		case Aid_SeverIP:
			memcpy((INT8U *)&Sts->SeverIP, (INT8U *)AID_Value, 4);

			if (DebugCheckFunc(DEBUG_3TH_CFNC, DEBUG_2ND_TX_ENABLE)) 
			{
				fw_dbgf( D_COM_CK, VT_MAGENTA "Server IP[%d][%d][%d][%d]\n" VT_END, Sts->SeverIP[0], Sts->SeverIP[1], Sts->SeverIP[2], Sts->SeverIP[3]);
				fw_dbgf( D_COM_CK, VT_MAGENTA "Server IP[%d][%d][%d][%d]\n" VT_END, AID_Value[0], AID_Value[1], AID_Value[2], AID_Value[3]);
			}
		break;		

		case Aid_Pci_Lte08:
			memcpy((INT8U *)&Sts->Pci_Lte08, (INT8U *)AID_Value, 2);
		break;	
		case Aid_Pci_Lte18:
			memcpy((INT8U *)&Sts->Pci_Lte18, (INT8U *)AID_Value, 2);
		break;	
		case Aid_Pci_Lte21:
			memcpy((INT8U *)&Sts->Pci_Lte21, (INT8U *)AID_Value, 2);
		break;	
		case Aid_Psc_3G:
			memcpy((INT8U *)&Sts->Psc_3G, (INT8U *)AID_Value, 2);
		break;
		case Aid_Pci_Lte26_20M:							
			memcpy((INT8U *)&Sts->Pci_Lte26_20M, (INT8U *)AID_Value, 2);
		break;
		case Aid_Pci_Lte26_10M:							
			memcpy((INT8U *)&Sts->Pci_Lte26_10M, (INT8U *)AID_Value, 2);
		break;
		
		case Aid_BandSelect_Lte08:							
			Sts->BandSelect_Lte08 = AID_Value[0];
		break;
		case Aid_BandSelect_Lte18:							
			Sts->BandSelect_Lte18 = AID_Value[0];
		break;
		case Aid_BandSelect_Lte21:							
			Sts->BandSelect_Lte21 = AID_Value[0];
		break;
		case Aid_BandSelect_Lte26:							
			Sts->BandSelect_Lte26 = AID_Value[0];
		break;



		case Aid_Rvs0OutPwr_3G: 						
			memcpy((INT8U *)&Sts->Rvs0OutPwr_3G, (INT8U *)AID_Value, 2);
		break;
		case Aid_Rvs1OutPwr_3G: 						
			memcpy((INT8U *)&Sts->Rvs1OutPwr_3G, (INT8U *)AID_Value, 2);
		break;
		case Aid_Rvs0OutPwr_Ext3G:							
			memcpy((INT8U *)&Sts->Rvs0OutPwr_Ext3G, (INT8U *)AID_Value, 2);
		break;
		case Aid_Rvs1OutPwr_Ext3G:							
			memcpy((INT8U *)&Sts->Rvs1OutPwr_Ext3G, (INT8U *)AID_Value, 2);
		break;		
		
		case Aid_Rvs0OutPwr_2G: 						
			memcpy((INT8U *)&Sts->Rvs0OutPwr_2G, (INT8U *)AID_Value, 2);
		break;
		case Aid_Rvs1OutPwr_2G: 						
			memcpy((INT8U *)&Sts->Rvs1OutPwr_2G, (INT8U *)AID_Value, 2);
		break;
		
		case Aid_Rvs0OutPwr_Lte08:							
			memcpy((INT8U *)&Sts->Rvs0OutPwr_Lte08, (INT8U *)AID_Value, 2);
		break;
		case Aid_Rvs1OutPwr_Lte08:							
			memcpy((INT8U *)&Sts->Rvs1OutPwr_Lte08, (INT8U *)AID_Value, 2);
		break;

		case Aid_Rvs0OutPwr_Lte18:							
			memcpy((INT8U *)&Sts->Rvs0OutPwr_Lte18, (INT8U *)AID_Value, 2);
		break;
		case Aid_Rvs1OutPwr_Lte18:							
			memcpy((INT8U *)&Sts->Rvs1OutPwr_Lte18, (INT8U *)AID_Value, 2);
		break;
		
		case Aid_RvsOutPwr_Wibro0:							
			memcpy((INT8U *)&Sts->RvsOutPwr_Wibro0, (INT8U *)AID_Value, 2);
		break;
		case Aid_RvsOutPwr_Wibro1:							
			memcpy((INT8U *)&Sts->RvsOutPwr_Wibro1, (INT8U *)AID_Value, 2);
		break;

		case Aid_Rvs0OutPwr_Lte21:							
			memcpy((INT8U *)&Sts->Rvs0OutPwr_Lte21, (INT8U *)AID_Value, 2);
		break;
		case Aid_Rvs1OutPwr_Lte21:							
			memcpy((INT8U *)&Sts->Rvs1OutPwr_Lte21, (INT8U *)AID_Value, 2);
		break;
		case Aid_Rvs0OutPwr_Lte26_20M:							
			memcpy((INT8U *)&Sts->Rvs0OutPwr_Lte26_20M, (INT8U *)AID_Value, 2);
		break;
		case Aid_Rvs1OutPwr_Lte26_20M:							
			memcpy((INT8U *)&Sts->Rvs1OutPwr_Lte26_20M, (INT8U *)AID_Value, 2);
		break;

		case Aid_Rvs0OutPwr_Lte26_10M:							
			memcpy((INT8U *)&Sts->Rvs0OutPwr_Lte26_10M, (INT8U *)AID_Value, 2);
		break;
		case Aid_Rvs1OutPwr_Lte26_10M:						
			memcpy((INT8U *)&Sts->Rvs1OutPwr_Lte26_10M, (INT8U *)AID_Value, 2);
		break;


		case Aid_Rvs0Attn_3G:	
			Sts->Rvs0Attn_3G = AID_Value[0];
		break;
		case Aid_Rvs1Attn_3G:	
			Sts->Rvs1Attn_3G = AID_Value[0];
		break;
		case Aid_Rvs0Attn_Ext3G:	
			Sts->Rvs0Attn_Ext3G = AID_Value[0];
		break;
		case Aid_Rvs1Attn_Ext3G:	
			Sts->Rvs1Attn_Ext3G = AID_Value[0];
		break;
		
		case Aid_Rvs0Attn_2G:	
			Sts->Rvs0Attn_2G = AID_Value[0];
		break;
		case Aid_Rvs1Attn_2G:	
			Sts->Rvs1Attn_2G = AID_Value[0];
		break;

		case Aid_Rvs0Attn_WI:	
			Sts->Rvs0Attn_WI = AID_Value[0];
		break;
		case Aid_Rvs1Attn_WI:	
			Sts->Rvs1Attn_WI = AID_Value[0];
		break;

		case Aid_Rvs0Attn_Lte08:	
			Sts->Rvs0Attn_Lte08 = AID_Value[0];
		break;
		case Aid_Rvs1Attn_Lte08:	
			Sts->Rvs1Attn_Lte08 = AID_Value[0];
		break;

		case Aid_Rvs0Attn_Lte18:	
			Sts->Rvs0Attn_Lte18 = AID_Value[0];
		break;
		case Aid_Rvs1Attn_Lte18:	
			Sts->Rvs1Attn_Lte18 = AID_Value[0];
		break;
		
		case Aid_Rvs0Attn_Lte21:	
			Sts->Rvs0Attn_Lte21 = AID_Value[0];
		break;
		case Aid_Rvs1Attn_Lte21:	
			Sts->Rvs1Attn_Lte21 = AID_Value[0];
		break;		

		
		case Aid_Rvs0Attn_Lte26_10M:	
			Sts->Rvs0Attn_Lte26_10M = AID_Value[0];
		break;
		case Aid_Rvs1Attn_Lte26_10M:	
			Sts->Rvs1Attn_Lte26_10M = AID_Value[0];
		break;
		case Aid_Rvs0Attn_Lte26_20M:	
			Sts->Rvs0Attn_Lte26_20M = AID_Value[0];
		break;
		case Aid_Rvs1Attn_Lte26_20M:	
			Sts->Rvs1Attn_Lte26_20M = AID_Value[0];
		break;
		

		case Aid_Fwd0DigInPwr:							
			memcpy((INT8U *)&Sts->Fwd0DigInPwr, (INT8U *)AID_Value, 10);
		break;
		case Aid_Fwd1DigInPwr:							
			memcpy((INT8U *)&Sts->Fwd1DigInPwr, (INT8U *)AID_Value, 10);
		break;

		case Aid_Systemdatetime:
		{
			INT32U RecvTimeTick = 0;
			
			//TopNodeRptCheck(NullData, &TopNodeType);
			//if (TopNodeType != NP_ADDON_QEMHS_RCU) return;
			
			if ( (NodeType == QAEMHS_RET) || (NodeType == QAMHS_RET) )
			{
				memcpy((INT8U *)&Sts->Systemdatetime, 		(INT8U *)AID_Value, 6);
				memcpy((INT8U *)&g_IRoSts->Systemdatetime, 	(INT8U *)AID_Value, 3);		//??/??/??? ????

				RecvTimeTick = Sts->Systemdatetime.Hour * 3600L;
				RecvTimeTick += Sts->Systemdatetime.Minute * 60L;
				RecvTimeTick += Sts->Systemdatetime.Second ;
//2021-09-24	//2021-03-23				RecvTimeTick++;

				g_SysSts->TimeInforCnt = RecvTimeTick;
				g_SysSts->BroadSts.BroadcastTimeRecvFlag = TRUE;

				if (AID_Value[0] >= 16)		//2016
				{
					 g_SysSts->BroadSts.ValidBroadcastTimeRecvFlag = TRUE;
				}		
				//else g_SysSts->BroadSts.ValidBroadcastTimeRecvFlag = FALSE;		
			}			
		}
		break;

		case Aid_RoInstallCnt:		
			if ( (NodeType == QAEMHS_RET) || (NodeType == QAMHS_RET) )
			{
				Sts->RoInstallCnt = AID_Value[0];
				g_IRoSts->RoInstallCnt = AID_Value[0];
			}
		break;

		case Aid_Manufacture: 						
			Sts->Manufacture = AID_Value[0];
		break;


		case Aid_BipAlarmCnt: 		
			if ( (NodeType != QAEMHS_RET) && (NodeType != QAMHS_RET) ) return;
			if (Sts->BipAlarmCnt != AID_Value[0])
			{
				BipBufferClear();
				WriteEEprom(Bp_BipAlarmCnt, AID_Value[0]);
			}
			Sts->BipAlarmCnt = AID_Value[0];
		break;
		
		case Aid_BipSumTime: 	
			if ( (NodeType != QAEMHS_RET) && (NodeType != QAMHS_RET) ) return;

			if ((Sts->BipSumTime[0] != AID_Value[0]) || (Sts->BipSumTime[1] != AID_Value[1]))
			{
				BipBufferClear();

				for ( i = 0; i < BIP_INX_MAX; i++)
					g_SysSts->BipSts.BipSumTimeCnt[i] = (AID_Value[0] << 8) + AID_Value[1];
				
				WriteEEprom(Bp_BipSumTime, AID_Value[0]);
				WriteEEprom(Bp_BipSumTimeEnd, AID_Value[1]);
			}
			memcpy((INT8U *)&Sts->BipSumTime, (INT8U *)AID_Value, 2);
		break;
		
		case Aid_EBER: 						
			if ( (NodeType != QAEMHS_RET) && (NodeType != QAMHS_RET) ) return;
			
			if (Sts->EBER != AID_Value[0])
			{
				BipBufferClear();
				WriteEEprom(Bp_EBER, AID_Value[0]);
			}
			Sts->EBER = AID_Value[0];
		break;


		case Aid_FW_Update_Time:
			if ( (NodeType != QAEMHS_RET) && (NodeType != QAMHS_RET) ) return;
		
			memcpy((INT8U *)&Sts->FW_Update_Time, AID_Value, 5);	
			g_SysSts->BroadSts.FwUpDateTimeRecvFlag = TRUE;

		break;		

		case Aid_DownloadInformation:	
			if ( (NodeType != QAEMHS_RET) && (NodeType != QAMHS_RET) ) return;
			memcpy((INT8U *)&Sts->DownloadInformation, AID_Value, 4);			
		break;
		case Aid_DownloadStateTopNode:	
			if ( (NodeType != QAEMHS_RET) && (NodeType != QAMHS_RET) ) return;
			Sts->DownloadStateTopNode = AID_Value[0];
		break;
		case Aid_DownloadStateBr:	
			if ( (NodeType != QAEMHS_RET) && (NodeType != QAMHS_RET) ) return;
			memcpy((INT8U *)&Sts->DownloadStateBr, AID_Value, 9);
		break;		

		case Aid_GuiID:
			if ( (NodeType != QAEMHS_RET) && (NodeType != QAMHS_RET) ) return;
		
			if(memcmp((char *)&g_IRoSts->GuiID[0], (char *)&AID_Value[0], 11) != 0)	//0??? ???? ??.
			{	
				for ( i = 0; i < 11; i++) WriteEEprom(Bp_GuiID + i, AID_Value[i]);
			}			
			memcpy((INT8U *)&g_IRoSts->GuiID, (INT8U *)AID_Value, 11);
		break;	

		case Aid_GuiPassWord:
			if ( (NodeType != QAEMHS_RET) && (NodeType != QAMHS_RET) ) return;
		
			if(memcmp((char *)&g_IRoSts->GuiPassWord[0], (char *)&AID_Value[0], 11) != 0)	//0??? ???? ??.
			{	
				for ( i = 0; i < 11; i++) WriteEEprom(Bp_GuiPassWord + i, AID_Value[i]);
			}			
			memcpy((INT8U *)&g_IRoSts->GuiPassWord, (INT8U *)AID_Value, 11);
		break;	



		case Aid_StatsBasePeriod:
			//TopNodeRptCheck(NullData, &TopNodeType);
			//if (TopNodeType != NP_ADDON_QEMHS_RCU) return;
			if ( (NodeType != QAEMHS_RET) && (NodeType != QAMHS_RET) ) return;

			if (DebugCheckFunc(DEBUG_3TH_CFNC, DEBUG_2ND_TX_ENABLE)) 
			{
				fw_dbgf( D_COM_CK, VT_MAGENTA "StatsBasePeriod[%d][%d]\n" VT_END, g_IRoSts->StatsBasePeriod[0], g_IRoSts->StatsBasePeriod[1]);
				fw_dbgf( D_COM_CK, VT_MAGENTA "StatsBasePeriod[%d][%d]\n" VT_END, AID_Value[0], AID_Value[1]);
			}				
			if ( (g_IRoSts->StatsBasePeriod[0] != AID_Value[0]) || 
				 (g_IRoSts->StatsBasePeriod[1] != AID_Value[1]) )
			{
				memcpy((INT8U *)&g_IRoSts->StatsBasePeriod, (INT8U *)AID_Value, 2);

#ifdef NEVER
				g_SysSts->PastMin[AUTOPREPORT_INX_STATS_MEASURE] = 0;
				g_SysSts->PastSec[AUTOPREPORT_INX_STATS_MEASURE] = 0;
				g_SysSts->TimeElapse[AUTOPREPORT_INX_STATS_MEASURE] = 0;

				for ( i = 0; i < AUTOPREPORT_INX_MAX; i++)
				{
					g_SysSts->TimeStart[i] = SET;
				}
#endif /* NEVER */

				//2015-11-13for ( i = 0; i < AUTOPREPORT_INX_MAX; i++)
				//2015-11-13{
				//2015-11-13	g_SysSts->TimeStart[i] = SET;
				//2015-11-13}
				g_SysSts->TimeStart[AUTOPREPORT_INX_STATS] = SET;	//2015-11-13
				g_SysSts->TimeStart[AUTOPREPORT_INX_STATS_MEASURE] = SET;	//2015-11-13
				g_SysSts->StatFirstMeasCnt = 0;		//Init
				memset((INT8U *)&g_IRoSts->StatsStartTime, 	0x00, 6);
				DequeInit(&g_SysSts->Statsdeq);
				for ( i = 0; i < 2; i++) WriteEEprom(Bp_StatsBasePeriod + i, AID_Value[i]);
			}
		break;	

		case Aid_StatsReportPeriod:
			//TopNodeRptCheck(NullData, &TopNodeType);
			//if (TopNodeType != NP_ADDON_QEMHS_RCU) return;
			
			if ( (NodeType != QAEMHS_RET) && (NodeType != QAMHS_RET) ) return;
			
			if (DebugCheckFunc(DEBUG_3TH_CFNC, DEBUG_2ND_TX_ENABLE)) 
			{
				fw_dbgf( D_COM_CK, VT_MAGENTA "StatsReportPeriod[%d][%d]\n" VT_END, g_IRoSts->StatsReportPeriod);
				fw_dbgf( D_COM_CK, VT_MAGENTA "StatsReportPeriod[%d][%d]\n" VT_END, AID_Value[0]);
			}			
			if (g_IRoSts->StatsReportPeriod != AID_Value[0])
			{
				g_IRoSts->StatsReportPeriod = AID_Value[0];

#ifdef NEVER
				g_SysSts->PastMin[AUTOPREPORT_INX_STATS_MEASURE] = 0;
				g_SysSts->PastSec[AUTOPREPORT_INX_STATS_MEASURE] = 0;
				g_SysSts->TimeElapse[AUTOPREPORT_INX_STATS_MEASURE] = 0;

				for ( i = 0; i < AUTOPREPORT_INX_MAX; i++)
				{
					g_SysSts->PeriodStart[i] = SET;
				}
#endif /* NEVER */

				//2015-11-13for ( i = 0; i < AUTOPREPORT_INX_MAX; i++)
				//2015-11-13{
				//2015-11-13	g_SysSts->TimeStart[i] = SET;
				//2015-11-13}
				g_SysSts->TimeStart[AUTOPREPORT_INX_STATS] = SET;	//2015-11-13
				g_SysSts->TimeStart[AUTOPREPORT_INX_STATS_MEASURE] = SET;	//2015-11-13
				g_SysSts->StatFirstMeasCnt = 0;		//Init
				memset((INT8U *)&g_IRoSts->StatsStartTime, 	0x00, 6);
				DequeInit(&g_SysSts->Statsdeq);
				WriteEEprom(Bp_StatsReportPeriod, AID_Value[0]);
			}
		break;	
		
		//2015-11-13
		case Aid_AutoReportTime:
			//TopNodeRptCheck(NullData, &TopNodeType);
			//if (TopNodeType != NP_ADDON_QEMHS_RCU) return;
			if ( (NodeType != QAEMHS_RET) && (NodeType != QAMHS_RET) ) return;
			if ( (g_IRoSts->AutoReportTime[0] != AID_Value[0]) || 
				 (g_IRoSts->AutoReportTime[1] != AID_Value[1]) )
			{
				memcpy((INT8U *)&g_IRoSts->AutoReportTime, (INT8U *)AID_Value, 2);
				g_SysSts->TimeStart[AUTOPREPORT_INX_CONFIG] = SET;	//2015-11-13
				g_SysSts->TimeStart[AUTOPREPORT_INX_CONTROL] = SET;	//2015-11-13
				for ( i = 0; i < 2; i++) WriteEEprom(Bp_AutoReportTime + i, AID_Value[i]);
			}
		break;

		case Aid_iRoInstallInformation:		
		{
			INT8U Node = 0;
			
			if (NodeType == QAMHS_RET)
			{
				if (g_IRoSts->CurriRoInstallInformation.QEMHSInstall.Data != AID_Value[0])
				{
					g_IRoSts->CurriRoInstallInformation.QEMHSInstall.Data = AID_Value[0];
					g_IRoSts->iRoInstallInformation.QEMHSInstall.Data = AID_Value[0];
					Sts->iRoInstallInformation.QEMHSInstall.Data = AID_Value[0];						
					WriteEEprom(iRoInstallInformationBp, AID_Value[0]);
				}

				memcpy((INT8U *)&g_IRoSts->iRoInstallInformation.QMHSInstall.Data[0], (INT8U *)&AID_Value[1], 2);			//QMHS Install
				memcpy((INT8U *)&Sts->iRoInstallInformation.QMHSInstall.Data[0], (INT8U *)&AID_Value[1], 2);				//QMHS Install			
				if(memcmp((char *)&g_IRoSts->CurriRoInstallInformation.QMHSInstall.Data[0], 
						  (char *)&AID_Value[1],
						  2) != 0)	//0??? ???? ??.
				{	
					memcpy((INT8U *)&g_IRoSts->CurriRoInstallInformation.QMHSInstall.Data[0], (INT8U *)&AID_Value[1], 2);		//QMHS Install
					
					WriteEEprom(iRoInstallInformationBp + 1, AID_Value[1]);
					WriteEEprom(iRoInstallInformationBp + 2, AID_Value[2]);
				}
				
				memcpy((INT8U *)&g_IRoSts->iRoInstallInformation.QMHS_ROInstall[0].Data, (INT8U *)&AID_Value[30], QMHS_BR_MAX);			//QMHS-QRO Install
				memcpy((INT8U *)&Sts->iRoInstallInformation.QMHS_ROInstall[0].Data, (INT8U *)&AID_Value[30], QMHS_BR_MAX);			//QMHS-QRO Install				//2016-01-28
				if(memcmp((char *)&g_IRoSts->CurriRoInstallInformation.QMHS_ROInstall[0].Data, 
						  (char *)&AID_Value[30],
						  QMHS_BR_MAX) != 0)	//0??? ???? ??.
				{	
					memcpy((INT8U *)&g_IRoSts->CurriRoInstallInformation.QMHS_ROInstall[0].Data, (INT8U *)&AID_Value[30], QMHS_BR_MAX);		//QMHS-QRO Install
					
					for ( i = 0; i < QMHS_BR_MAX; i++) WriteEEprom(iRoInstallInformationBp + 30 + i, AID_Value[30+i]);
				}
			}
			else if ((NodeType == QASHS1_RET) || (NodeType == QASHS2_RET) || (NodeType == QASHS3_RET))
			{
				Node = NodeType - QASHS1_RET;
				memcpy ((INT8U *)&Sts->iRoInstallInformation, AID_Value, sizeof(ST_InstallStsStr));	//2016-03-03
				memcpy((INT8U *)&Sts->iRoInstallInformation.QSHS_QHUBInstall[Node].QSHS_QHUBBranch.Data, (INT8U *)&AID_Value[(3+(Node*9))], 9);		//SHS-HUB Install	//2016-01-28
				if(memcmp((char *)&g_IRoSts->CurriRoInstallInformation.QSHS_QHUBInstall[Node].QSHS_QHUBBranch.Data, 
						  (char *)&AID_Value[(3+(Node*9))],
						  9) != 0)	//0??? ???? ??.
				{	
					memcpy((INT8U *)&g_IRoSts->iRoInstallInformation.QSHS_QHUBInstall[Node].QSHS_QHUBBranch.Data, (INT8U *)&AID_Value[(3+(Node*9))], 9);		//SHS-HUB Install
					memcpy((INT8U *)&g_IRoSts->CurriRoInstallInformation.QSHS_QHUBInstall[Node].QSHS_QHUBBranch.Data, (INT8U *)&AID_Value[(3+(Node*9))], 9);	//SHS-HUB Install

					for ( i = 0; i < 9; i++) WriteEEprom(iRoInstallInformationBp + 3 + (Node*9) + i, AID_Value[(3+(Node*9))+i]);
				}
			}
		}
		break;
		
		case Aid_iRoLinkSts:							
			memcpy((INT8U *)&Sts->iRoLinkSts, (INT8U *)AID_Value, 17);
		break;

		case Aid_RvsPathSel_3G:
			//if (NodeType == QAEMHS_RET) return;
			memcpy((INT8U *)&Sts->RvsPathSel_3G.Data[0], (INT8U *)AID_Value, 2);
		break;
		case Aid_RvsPathSel_2G:	
			//if (NodeType == QAEMHS_RET) return;
			memcpy((INT8U *)&Sts->RvsPathSel_2G.Data[0], (INT8U *)AID_Value, 2);
		break;
		case Aid_RvsPathSel_WiBro:	
			//if (NodeType == QAEMHS_RET) return;
			memcpy((INT8U *)&Sts->RvsPathSel_WiBro.Data[0], (INT8U *)AID_Value, 2);
		break;
		case Aid_RvsPathSel_Lte08:	
			//if (NodeType == QAEMHS_RET) return;
			memcpy((INT8U *)&Sts->RvsPathSel_Lte08.Data[0], (INT8U *)AID_Value, 2);
		break;
		case Aid_RvsPathSel_Lte18:	
			//if (NodeType == QAEMHS_RET) return;
			memcpy((INT8U *)&Sts->RvsPathSel_Lte18.Data[0], (INT8U *)AID_Value, 2);
		break;
		case Aid_RvsPathSel_Lte21:	
			//if (NodeType == QAEMHS_RET) return;
			memcpy((INT8U *)&Sts->RvsPathSel_Lte21.Data[0], (INT8U *)AID_Value, 2);
		break;
		case Aid_RvsPathSel_Lte26_20M:	
			//if (NodeType == QAEMHS_RET) return;
			memcpy((INT8U *)&Sts->RvsPathSel_Lte26_20M.Data[0], (INT8U *)AID_Value, 2);
		break;
		case Aid_RvsPathSel_Lte26_10M:	
			//if (NodeType == QAEMHS_RET) return;
			memcpy((INT8U *)&Sts->RvsPathSel_Lte26_10M.Data[0], (INT8U *)AID_Value, 2);
		break;

		//AMHS Delay
		case Aid_DelayMeasureBr:	
			memcpy((INT8U *)&Sts->DelayMeasureBr, AID_Value, (QMHS_BR_MAX*2));

			if (DebugCheckFunc(DEBUG_3TH_BROADCAST_DELAY, DEBUG_2ND_RX_ENABLE))
			{
				fw_dbgf( D_COM_CK, VT_MAGENTA "QAEMHS Delay Measure Value(Branch) A_ID 0xAB5C\n" VT_END);
	 			fw_dbgf(D_COM_CK, VT_BLUE "BR [%05d][%05d][%05d][%05d][%05d][%05d][%05d][%05d]\n" VT_END,	
						 					WORD(Sts->DelayMeasureBr[0][0],Sts->DelayMeasureBr[0][1]),
						 					WORD(Sts->DelayMeasureBr[1][0],Sts->DelayMeasureBr[1][1]),
						 					WORD(Sts->DelayMeasureBr[2][0],Sts->DelayMeasureBr[2][1]),
						 					WORD(Sts->DelayMeasureBr[3][0],Sts->DelayMeasureBr[3][1]),
						 					WORD(Sts->DelayMeasureBr[4][0],Sts->DelayMeasureBr[4][1]),
						 					WORD(Sts->DelayMeasureBr[5][0],Sts->DelayMeasureBr[5][1]),
						 					WORD(Sts->DelayMeasureBr[6][0],Sts->DelayMeasureBr[6][1]),
						 					WORD(Sts->DelayMeasureBr[7][0],Sts->DelayMeasureBr[7][1]));
			}			
		break;			

		case Aid_DelayOffsetiMhs:	
			memcpy((INT8U *)&Sts->iMhsDelaySts.iMhs, AID_Value, (sizeof(ST_iMHS_DELAY_DATA)*PATH_TYPE_MAX));

			if (DebugCheckFunc(DEBUG_3TH_BROADCAST_DELAY, DEBUG_2ND_RX_ENABLE))
			{
				fw_dbgf( D_COM_CK, VT_MAGENTA "Delay Offset(iMHS) A_ID 0x%04X \n" VT_END, AID_Command);

	 			fw_dbgf(D_COM_CK, VT_BLUE "Lte08     [%05d][%05d][%05d][%05d]\n" VT_END,WORD(Sts->iMhsDelaySts.iMhs[PATH_TYPE_FWD0].Lte08[0], Sts->iMhsDelaySts.iMhs[PATH_TYPE_FWD0].Lte08[1]),
	 																					WORD(Sts->iMhsDelaySts.iMhs[PATH_TYPE_FWD1].Lte08[0], Sts->iMhsDelaySts.iMhs[PATH_TYPE_FWD1].Lte08[1]),
	 																					WORD(Sts->iMhsDelaySts.iMhs[PATH_TYPE_RVS0].Lte08[0], Sts->iMhsDelaySts.iMhs[PATH_TYPE_RVS0].Lte08[1]),
  	 																					WORD(Sts->iMhsDelaySts.iMhs[PATH_TYPE_RVS1].Lte08[0], Sts->iMhsDelaySts.iMhs[PATH_TYPE_RVS1].Lte08[1]) );
	 			fw_dbgf(D_COM_CK, VT_BLUE "Lte18     [%05d][%05d][%05d][%05d]\n" VT_END,WORD(Sts->iMhsDelaySts.iMhs[PATH_TYPE_FWD0].Lte18[0], Sts->iMhsDelaySts.iMhs[PATH_TYPE_FWD0].Lte18[1]),
	 																					WORD(Sts->iMhsDelaySts.iMhs[PATH_TYPE_FWD1].Lte18[0], Sts->iMhsDelaySts.iMhs[PATH_TYPE_FWD1].Lte18[1]),
	 																					WORD(Sts->iMhsDelaySts.iMhs[PATH_TYPE_RVS0].Lte18[0], Sts->iMhsDelaySts.iMhs[PATH_TYPE_RVS0].Lte18[1]),
  	 																					WORD(Sts->iMhsDelaySts.iMhs[PATH_TYPE_RVS1].Lte18[0], Sts->iMhsDelaySts.iMhs[PATH_TYPE_RVS1].Lte18[1]) );
	 			fw_dbgf(D_COM_CK, VT_BLUE "Lte21     [%05d][%05d][%05d][%05d]\n" VT_END,WORD(Sts->iMhsDelaySts.iMhs[PATH_TYPE_FWD0].Lte21[0], Sts->iMhsDelaySts.iMhs[PATH_TYPE_FWD0].Lte21[1]),
	 																					WORD(Sts->iMhsDelaySts.iMhs[PATH_TYPE_FWD1].Lte21[0], Sts->iMhsDelaySts.iMhs[PATH_TYPE_FWD1].Lte21[1]),
	 																					WORD(Sts->iMhsDelaySts.iMhs[PATH_TYPE_RVS0].Lte21[0], Sts->iMhsDelaySts.iMhs[PATH_TYPE_RVS0].Lte21[1]),
  	 																					WORD(Sts->iMhsDelaySts.iMhs[PATH_TYPE_RVS1].Lte21[0], Sts->iMhsDelaySts.iMhs[PATH_TYPE_RVS1].Lte21[1]) );
	 			fw_dbgf(D_COM_CK, VT_BLUE "Lte26_20M [%05d][%05d][%05d][%05d]\n" VT_END,WORD(Sts->iMhsDelaySts.iMhs[PATH_TYPE_FWD0].Lte26_20M[0], Sts->iMhsDelaySts.iMhs[PATH_TYPE_FWD0].Lte26_20M[1]),
	 																					WORD(Sts->iMhsDelaySts.iMhs[PATH_TYPE_FWD1].Lte26_20M[0], Sts->iMhsDelaySts.iMhs[PATH_TYPE_FWD1].Lte26_20M[1]),
	 																					WORD(Sts->iMhsDelaySts.iMhs[PATH_TYPE_RVS0].Lte26_20M[0], Sts->iMhsDelaySts.iMhs[PATH_TYPE_RVS0].Lte26_20M[1]),
  	 																					WORD(Sts->iMhsDelaySts.iMhs[PATH_TYPE_RVS1].Lte26_20M[0], Sts->iMhsDelaySts.iMhs[PATH_TYPE_RVS1].Lte26_20M[1]) );
	 			fw_dbgf(D_COM_CK, VT_BLUE "Lte26_10M [%05d][%05d][%05d][%05d]\n" VT_END,WORD(Sts->iMhsDelaySts.iMhs[PATH_TYPE_FWD0].Lte26_10M[0], Sts->iMhsDelaySts.iMhs[PATH_TYPE_FWD0].Lte26_10M[1]),
	 																					WORD(Sts->iMhsDelaySts.iMhs[PATH_TYPE_FWD1].Lte26_10M[0], Sts->iMhsDelaySts.iMhs[PATH_TYPE_FWD1].Lte26_10M[1]),
	 																					WORD(Sts->iMhsDelaySts.iMhs[PATH_TYPE_RVS0].Lte26_10M[0], Sts->iMhsDelaySts.iMhs[PATH_TYPE_RVS0].Lte26_10M[1]),
  	 																					WORD(Sts->iMhsDelaySts.iMhs[PATH_TYPE_RVS1].Lte26_10M[0], Sts->iMhsDelaySts.iMhs[PATH_TYPE_RVS1].Lte26_10M[1]) );
			}				
						
		break;			

		case Aid_CasCadeDelayiMhs:	
			memcpy((INT8U *)&Sts->iMhsDelaySts.iMhsCasOffset, AID_Value, (sizeof(ST_iMHS_CAS_DELAY_DATA)*PATH_TYPE_MAX));

			if (DebugCheckFunc(DEBUG_3TH_BROADCAST_DELAY, DEBUG_2ND_RX_ENABLE))
			{
				fw_dbgf( D_COM_CK, VT_MAGENTA "Cascade Delay(iMHS) A_ID 0x%04X \n" VT_END, AID_Command);

	 			fw_dbgf(D_COM_CK, VT_BLUE "Lte08     [%03d][%03d][%03d][%03d]\n" VT_END,Sts->iMhsDelaySts.iMhsCasOffset[PATH_TYPE_FWD0].Lte08,
	 																					Sts->iMhsDelaySts.iMhsCasOffset[PATH_TYPE_FWD1].Lte08,
	 																					Sts->iMhsDelaySts.iMhsCasOffset[PATH_TYPE_RVS0].Lte08,
  	 																					Sts->iMhsDelaySts.iMhsCasOffset[PATH_TYPE_RVS1].Lte08);
	 			fw_dbgf(D_COM_CK, VT_BLUE "Lte18     [%03d][%03d][%03d][%03d]\n" VT_END,Sts->iMhsDelaySts.iMhsCasOffset[PATH_TYPE_FWD0].Lte18,
	 																					Sts->iMhsDelaySts.iMhsCasOffset[PATH_TYPE_FWD1].Lte18,
	 																					Sts->iMhsDelaySts.iMhsCasOffset[PATH_TYPE_RVS0].Lte18,
  	 																					Sts->iMhsDelaySts.iMhsCasOffset[PATH_TYPE_RVS1].Lte18);
	 			fw_dbgf(D_COM_CK, VT_BLUE "Lte21     [%03d][%03d][%03d][%03d]\n" VT_END,Sts->iMhsDelaySts.iMhsCasOffset[PATH_TYPE_FWD0].Lte21,
	 																					Sts->iMhsDelaySts.iMhsCasOffset[PATH_TYPE_FWD1].Lte21,
	 																					Sts->iMhsDelaySts.iMhsCasOffset[PATH_TYPE_RVS0].Lte21,
  	 																					Sts->iMhsDelaySts.iMhsCasOffset[PATH_TYPE_RVS1].Lte21);
	 			fw_dbgf(D_COM_CK, VT_BLUE "Lte26_20M [%03d][%03d][%03d][%03d]\n" VT_END,Sts->iMhsDelaySts.iMhsCasOffset[PATH_TYPE_FWD0].Lte26_20M,
	 																					Sts->iMhsDelaySts.iMhsCasOffset[PATH_TYPE_FWD1].Lte26_20M,
	 																					Sts->iMhsDelaySts.iMhsCasOffset[PATH_TYPE_RVS0].Lte26_20M,
  	 																					Sts->iMhsDelaySts.iMhsCasOffset[PATH_TYPE_RVS1].Lte26_20M);
	 			fw_dbgf(D_COM_CK, VT_BLUE "Lte26_10M [%03d][%03d][%03d][%03d]\n" VT_END,Sts->iMhsDelaySts.iMhsCasOffset[PATH_TYPE_FWD0].Lte26_10M,
	 																					Sts->iMhsDelaySts.iMhsCasOffset[PATH_TYPE_FWD1].Lte26_10M,
	 																					Sts->iMhsDelaySts.iMhsCasOffset[PATH_TYPE_RVS0].Lte26_10M,
  	 																					Sts->iMhsDelaySts.iMhsCasOffset[PATH_TYPE_RVS1].Lte26_10M);
			}				
						
		break;		

		case Aid_CasCadeDelayiRo:	
			//AID_Value[0] 		//Branch
			//AID_Value[1] 		//Ro Cascade
			//AID_Value[2]~		//Data 40Byte (sizeof(ST_iMHS_CAS_DELAY_DATA)*PATH_TYPE_MAX)

			BrInx = AID_Value[0]-1;
			RoInx = AID_Value[1];
		
			memcpy((INT8U *)&Sts->iMhsDelaySts.iRoCasOffset[BrInx][RoInx], (INT8U *)&AID_Value[2], (sizeof(ST_iMHS_CAS_DELAY_DATA)*PATH_TYPE_MAX));

			if (DebugCheckFunc(DEBUG_3TH_BROADCAST_DELAY, DEBUG_2ND_RX_ENABLE))
			{
				fw_dbgf( D_COM_CK, VT_MAGENTA "Cascade Delay(iRO) A_ID 0x%04X \n" VT_END, AID_Command);

	 			fw_dbgf(D_COM_CK, VT_BLUE "Lte08     [%03d][%03d][%03d][%03d]\n" VT_END,Sts->iMhsDelaySts.iRoCasOffset[BrInx][RoInx][PATH_TYPE_FWD0].Lte08,
	 																					Sts->iMhsDelaySts.iRoCasOffset[BrInx][RoInx][PATH_TYPE_FWD1].Lte08,
	 																					Sts->iMhsDelaySts.iRoCasOffset[BrInx][RoInx][PATH_TYPE_RVS0].Lte08,
  	 																					Sts->iMhsDelaySts.iRoCasOffset[BrInx][RoInx][PATH_TYPE_RVS1].Lte08);
	 			fw_dbgf(D_COM_CK, VT_BLUE "Lte18     [%03d][%03d][%03d][%03d]\n" VT_END,Sts->iMhsDelaySts.iRoCasOffset[BrInx][RoInx][PATH_TYPE_FWD0].Lte18,
	 																					Sts->iMhsDelaySts.iRoCasOffset[BrInx][RoInx][PATH_TYPE_FWD1].Lte18,
	 																					Sts->iMhsDelaySts.iRoCasOffset[BrInx][RoInx][PATH_TYPE_RVS0].Lte18,
  	 																					Sts->iMhsDelaySts.iRoCasOffset[BrInx][RoInx][PATH_TYPE_RVS1].Lte18);
	 			fw_dbgf(D_COM_CK, VT_BLUE "Lte21     [%03d][%03d][%03d][%03d]\n" VT_END,Sts->iMhsDelaySts.iRoCasOffset[BrInx][RoInx][PATH_TYPE_FWD0].Lte21,
	 																					Sts->iMhsDelaySts.iRoCasOffset[BrInx][RoInx][PATH_TYPE_FWD1].Lte21,
	 																					Sts->iMhsDelaySts.iRoCasOffset[BrInx][RoInx][PATH_TYPE_RVS0].Lte21,
  	 																					Sts->iMhsDelaySts.iRoCasOffset[BrInx][RoInx][PATH_TYPE_RVS1].Lte21);
	 			fw_dbgf(D_COM_CK, VT_BLUE "Lte26_20M [%03d][%03d][%03d][%03d]\n" VT_END,Sts->iMhsDelaySts.iRoCasOffset[BrInx][RoInx][PATH_TYPE_FWD0].Lte26_20M,
	 																					Sts->iMhsDelaySts.iRoCasOffset[BrInx][RoInx][PATH_TYPE_FWD1].Lte26_20M,
	 																					Sts->iMhsDelaySts.iRoCasOffset[BrInx][RoInx][PATH_TYPE_RVS0].Lte26_20M,
  	 																					Sts->iMhsDelaySts.iRoCasOffset[BrInx][RoInx][PATH_TYPE_RVS1].Lte26_20M);
	 			fw_dbgf(D_COM_CK, VT_BLUE "Lte26_10M [%03d][%03d][%03d][%03d]\n" VT_END,Sts->iMhsDelaySts.iRoCasOffset[BrInx][RoInx][PATH_TYPE_FWD0].Lte26_10M,
	 																					Sts->iMhsDelaySts.iRoCasOffset[BrInx][RoInx][PATH_TYPE_FWD1].Lte26_10M,
	 																					Sts->iMhsDelaySts.iRoCasOffset[BrInx][RoInx][PATH_TYPE_RVS0].Lte26_10M,
  	 																					Sts->iMhsDelaySts.iRoCasOffset[BrInx][RoInx][PATH_TYPE_RVS1].Lte26_10M);
			}				
		break;				

		case Aid_DelayMeasureRo:
		{
			//AID_Value[0] 		//Branch
			//AID_Value[1] 		//Ro Cascade
			//AID_Value[2]~		//Data 4Byte 

			BrInx = AID_Value[0]-1;
			RoInx = AID_Value[1];
			memcpy((INT8U *)&Sts->iMhsDelaySts.DelayMeasureRo[BrInx][RoInx], (INT8U *)&AID_Value[2], 4);

			if (DebugCheckFunc(DEBUG_3TH_BROADCAST_DELAY, DEBUG_2ND_RX_ENABLE))
			{
				fw_dbgf( D_COM_CK, VT_MAGENTA "Delay Measure Value(RO Branch) A_ID 0xACB0 Br%d, Ro%d\n" VT_END, AID_Value[0], AID_Value[1]);

	 			fw_dbgf(D_COM_CK, VT_BLUE "Delay Measure Value Br Ext.0 (LowNode ARO) [%05d]\n" VT_END,	WORD(Sts->iMhsDelaySts.DelayMeasureRo[BrInx][RoInx][0][0], Sts->iMhsDelaySts.DelayMeasureRo[BrInx][RoInx][0][1]) );
	 			fw_dbgf(D_COM_CK, VT_BLUE "Delay Measure Value Br Ext.1 (LowNode QRO) [%05d]\n" VT_END,	WORD(Sts->iMhsDelaySts.DelayMeasureRo[BrInx][RoInx][1][0], Sts->iMhsDelaySts.DelayMeasureRo[BrInx][RoInx][1][1]) );
	 		}						
		}		
		break;	
		//
		case Aid_DelaySet_Lte08:							
			memcpy((INT8U *)&Sts->DelaySet_Lte08, (INT8U *)AID_Value, 2);
		break;
		case Aid_DelaySet_Lte18:							
			memcpy((INT8U *)&Sts->DelaySet_Lte18, (INT8U *)AID_Value, 2);
		break;
		case Aid_DelaySet_Lte21:							
			memcpy((INT8U *)&Sts->DelaySet_Lte21, (INT8U *)AID_Value, 2);
		break;
		case Aid_DelaySet_Lte26:							
			memcpy((INT8U *)&Sts->DelaySet_Lte26, (INT8U *)AID_Value, 2);
		break;
		
		default:	
		break;
	}
#endif /* NEVER */
}

void EthCommLinkFailRst(INT8U Node)
{
	switch(Node)
	{
		case QEMHS_RET:
			g_SysSts->TimerSts.TimerQEMHSLinkFail = get_tickcount();
		break;

		case QMHS_RET:
			g_SysSts->TimerSts.TimerQMHSLinkFail = get_tickcount();
		break;

		case QSHS1_RET:
		case QHUB1_RET:
			g_SysSts->TimerSts.TimerQSHS_EHB1LinkFail = get_tickcount();
		break;

		case QSHS2_RET:
		case QHUB2_RET:
			g_SysSts->TimerSts.TimerQSHS_EHB2LinkFail = get_tickcount();
		break;

		case QSHS3_RET:
		case QHUB3_RET:
			g_SysSts->TimerSts.TimerQSHS_EHB3LinkFail = get_tickcount();
		break;
	}

}

void EthCommLinkFailCheck(INT8U Node)
{

#ifdef NEVER
	switch(Node)
	{
		case QEMHS_RET:
			if( getcalctimer(g_SysSts->TimerSts.TimerQEMHSLinkFail) >= UPNODE_LINK_FIAL_TIME )
			{
				if (g_IRoSts->InstallInformation.QEMHSInstall.Data == _USE) 
				{
					g_IRoSts->TreeSts.QEMHSSts = TREE_LINKFAIL;	
					g_SysSts->BroadSts.BroadcastFirstRecvFlag_QEMHS = FALSE;
				}
			}
		break;

		case QMHS_RET:
			if( getcalctimer(g_SysSts->TimerSts.TimerQMHSLinkFail) >= UPNODE_LINK_FIAL_TIME )
			{
				g_IRoSts->TreeSts.QMHSSts = TREE_LINKFAIL;	
				g_SysSts->BroadSts.BroadcastFirstRecvFlag_QMHS = FALSE;
			}			 
		break;

		case QSHS1_RET:
			if( getcalctimer(g_SysSts->TimerSts.TimerQSHS_EHB1LinkFail) >= UPNODE_LINK_FIAL_TIME )
			{
				if (g_IRoSts->InstallInformation.QMHSInstall.BR1Info == _BR_QSHS_CON) 
				{
					g_IRoSts->TreeSts.QSHS_QHUBSts[0].QSHS_HUB.Sts = TREE_LINKFAIL;	

					g_SysSts->BroadSts.BroadcastFirstRecvFlag_QSHS[0] = FALSE;
					//g_SysSts->BroadSts.BroadcastFirstRecvFlag_QHUB[0] = FALSE;
				}
			}			 
		break;

		case QSHS2_RET:
			if( getcalctimer(g_SysSts->TimerSts.TimerQSHS_EHB2LinkFail) >= UPNODE_LINK_FIAL_TIME )
			{
				if (g_IRoSts->InstallInformation.QMHSInstall.BR2Info == _BR_QSHS_CON) 
				{
					g_IRoSts->TreeSts.QSHS_QHUBSts[1].QSHS_HUB.Sts = TREE_LINKFAIL;	

					g_SysSts->BroadSts.BroadcastFirstRecvFlag_QSHS[1] = FALSE;
					//g_SysSts->BroadSts.BroadcastFirstRecvFlag_QHUB[1] = FALSE;
				}
			}			
		break;

		case QSHS3_RET:
			if( getcalctimer(g_SysSts->TimerSts.TimerQSHS_EHB3LinkFail) >= UPNODE_LINK_FIAL_TIME )
			{
				if (g_IRoSts->InstallInformation.QMHSInstall.BR3Info == _BR_QSHS_CON)
				{
					g_IRoSts->TreeSts.QSHS_QHUBSts[2].QSHS_HUB.Sts = TREE_LINKFAIL;	


					//fw_dbgf( D_COM_CK, VT_RED "BroadcastFirstRecvFlag_QSHS\n" VT_END);
							
					g_SysSts->BroadSts.BroadcastFirstRecvFlag_QSHS[2] = FALSE;
					//g_SysSts->BroadSts.BroadcastFirstRecvFlag_QHUB[2] = FALSE;
				}
			}	
		break;

		case QHUB1_RET:
			if( getcalctimer(g_SysSts->TimerSts.TimerQSHS_EHB1LinkFail) >= UPNODE_LINK_FIAL_TIME )
			{
				if (g_IRoSts->InstallInformation.QMHSInstall.BR1Info == _BR_QHUB_CON)
				{
					g_IRoSts->TreeSts.QSHS_QHUBSts[0].QSHS_HUB.Sts = TREE_LINKFAIL;	

					//g_SysSts->BroadSts.BroadcastFirstRecvFlag_QSHS[0] = FALSE;
					g_SysSts->BroadSts.BroadcastFirstRecvFlag_QHUB[0] = FALSE;
				}
			}			 
		break;

		case QHUB2_RET:
			if( getcalctimer(g_SysSts->TimerSts.TimerQSHS_EHB2LinkFail) >= UPNODE_LINK_FIAL_TIME )
			{
				if (g_IRoSts->InstallInformation.QMHSInstall.BR2Info == _BR_QHUB_CON)
				{
					g_IRoSts->TreeSts.QSHS_QHUBSts[1].QSHS_HUB.Sts = TREE_LINKFAIL;	

					//g_SysSts->BroadSts.BroadcastFirstRecvFlag_QSHS[1] = FALSE;
					g_SysSts->BroadSts.BroadcastFirstRecvFlag_QHUB[1] = FALSE;
				}
			}			
		break;

		case QHUB3_RET:
			if( getcalctimer(g_SysSts->TimerSts.TimerQSHS_EHB3LinkFail) >= UPNODE_LINK_FIAL_TIME )
			{
				if (g_IRoSts->InstallInformation.QMHSInstall.BR3Info == _BR_QHUB_CON)
				{
					g_IRoSts->TreeSts.QSHS_QHUBSts[2].QSHS_HUB.Sts = TREE_LINKFAIL;	

					//g_SysSts->BroadSts.BroadcastFirstRecvFlag_QSHS[2] = FALSE;
					g_SysSts->BroadSts.BroadcastFirstRecvFlag_QHUB[2] = FALSE;
				}
			}	
		break;		
	}	
#endif /* NEVER */
}


void AddOnEthCommLinkFailRst(INT8U Node)
{
	switch(Node)
	{
		case QAEMHS_RET:	
			g_SysSts->TimerSts.TimerAddOnQEMHSLinkFail = get_tickcount();
		break;

		case QAMHS_RET:	
			g_SysSts->TimerSts.TimerAddOnQMHSLinkFail = get_tickcount();
		break;

		case QASHS1_RET:	
			g_SysSts->TimerSts.TimerAddOnQSHS_EHB1LinkFail = get_tickcount();
		break;

		case QASHS2_RET:	
			g_SysSts->TimerSts.TimerAddOnQSHS_EHB2LinkFail = get_tickcount();
		break;

		case QASHS3_RET:	
			g_SysSts->TimerSts.TimerAddOnQSHS_EHB3LinkFail = get_tickcount();
		break;
	}

}

void AddOnEthCommLinkFailCheck(INT8U Node)
{
	switch(Node)
	{
		case QAEMHS_RET:	
			if( getcalctimer(g_SysSts->TimerSts.TimerAddOnQEMHSLinkFail) >= UPNODE_LINK_FIAL_TIME )
			{
				if (g_IRoSts->iRoInstallInformation.QEMHSInstall.Data == _USE) 
				{
					g_IRoSts->iTreeSts.QEMHSSts = TREE_LINKFAIL;	
					g_SysSts->BroadSts.AddOnBroadcastFirstRecvFlag_QEMHS = FALSE;
				}
			}
		break;

		case QAMHS_RET:	
			if( getcalctimer(g_SysSts->TimerSts.TimerAddOnQMHSLinkFail) >= UPNODE_LINK_FIAL_TIME )
			{
				//if (g_IRoSts->iRoInstallInformation.QEMHSInstall.Data == _USE) 
				//{
				g_IRoSts->iTreeSts.QMHSSts = TREE_LINKFAIL;	
				g_SysSts->BroadSts.AddOnBroadcastFirstRecvFlag_QMHS = FALSE;
				//fw_dbgf( D_TH_CK, VT_RED "AddOnBroadcastFirstRecvFlag_QMHS[%d] \n" VT_END, g_SysSts->BroadSts.AddOnBroadcastFirstRecvFlag_QMHS);
				//}
			}			 
		break;

		case QASHS1_RET:
			if( getcalctimer(g_SysSts->TimerSts.TimerAddOnQSHS_EHB1LinkFail) >= UPNODE_LINK_FIAL_TIME )
			{
				if (g_IRoSts->iRoInstallInformation.QMHSInstall.BR1Info == _BR_QSHS_CON)
				{
					g_IRoSts->iTreeSts.QSHS_QHUBSts[0].QSHS_HUB.Sts = TREE_LINKFAIL;	

					g_SysSts->BroadSts.AddOnBroadcastFirstRecvFlag_QSHS[0] = FALSE;
					//g_SysSts->BroadSts.AddOnBroadcastFirstRecvFlag_QHUB[0] = FALSE;
				}
			}			 
		break;

		case QASHS2_RET:	
			if( getcalctimer(g_SysSts->TimerSts.TimerAddOnQSHS_EHB2LinkFail) >= UPNODE_LINK_FIAL_TIME )
			{
				if (g_IRoSts->iRoInstallInformation.QMHSInstall.BR2Info == _BR_QSHS_CON) 
				{
					g_IRoSts->iTreeSts.QSHS_QHUBSts[1].QSHS_HUB.Sts = TREE_LINKFAIL;	

					g_SysSts->BroadSts.AddOnBroadcastFirstRecvFlag_QSHS[1] = FALSE;
					//g_SysSts->BroadSts.AddOnBroadcastFirstRecvFlag_QHUB[1] = FALSE;
				}
			}			
		break;

		case QASHS3_RET:	
			if( getcalctimer(g_SysSts->TimerSts.TimerAddOnQSHS_EHB3LinkFail) >= UPNODE_LINK_FIAL_TIME )
			{
				if (g_IRoSts->iRoInstallInformation.QMHSInstall.BR3Info == _BR_QSHS_CON)
				{
					g_IRoSts->iTreeSts.QSHS_QHUBSts[2].QSHS_HUB.Sts = TREE_LINKFAIL;	

					g_SysSts->BroadSts.AddOnBroadcastFirstRecvFlag_QSHS[2] = FALSE;
					//g_SysSts->BroadSts.AddOnBroadcastFirstRecvFlag_QHUB[2] = FALSE;
				}
			}	
		break;

	}	
}



void NodeTreeUpdate(ST_WRCSFrame * Recv)
{
    ST_BodyFrame *rBody = &Recv->BodyFrame[0];
	INT16U DataCnt = 0;

	DataCnt = rBody->SubLength;

	//iQRO
	rBody->SubData[DataCnt++] = HIBYTE(Aid_iTreeSts);
	rBody->SubData[DataCnt++] = LOBYTE(Aid_iTreeSts);
	rBody->SubData[DataCnt++] = 72;					//Length
	memcpy((INT8U *)&rBody->SubData[DataCnt], (INT8U *)&g_IRoSts->iTreeSts, 72);
#ifdef NEVER
	DataCnt += 72;
	//ADD ON RO
	rBody->SubData[DataCnt++] = HIBYTE(Aid_AddOnTreeSts);
	rBody->SubData[DataCnt++] = LOBYTE(Aid_AddOnTreeSts);
	rBody->SubData[DataCnt++] = 72;					//Length
	memcpy((INT8U *)&rBody->SubData[DataCnt], (INT8U *)&g_IRoSts->AddOnTreeSts, 72);
	DataCnt += 72;

	//AMHS-QRO
	rBody->SubData[DataCnt++] = HIBYTE(Aid_AmhsQroTreeSts);
	rBody->SubData[DataCnt++] = LOBYTE(Aid_AmhsQroTreeSts);
	rBody->SubData[DataCnt++] = 72;					//Length
	memcpy((INT8U *)&rBody->SubData[DataCnt], (INT8U *)&g_IRoSts->AmhsQroTreeSts, 72);
	DataCnt += 72;
	//AMHS-ADD ON RO
	rBody->SubData[DataCnt++] = HIBYTE(Aid_AmhsAroTreeSts);
	rBody->SubData[DataCnt++] = LOBYTE(Aid_AmhsAroTreeSts);
	rBody->SubData[DataCnt++] = 72;					//Length
	memcpy((INT8U *)&rBody->SubData[DataCnt], (INT8U *)&g_IRoSts->AmhsAroTreeSts, 72);
#endif /* NEVER */

		

	rBody->SubLength += ((2 + 1 + 72) * 1); 		// 2: AID, 1: Length, 72:Data  * 4( QRO Tree, Add On Tree, AMHS-QRO Tree, AMHS-Add On Tree)

}

void setTimeWatch (void)
{
	struct timeval tv;
	gettimeofday(&tv, NULL);

	Agent_Lock();
	//time_reference = (long)(tv.tv_sec * 1000 + tv.tv_usec / 1000);
	tv.tv_sec = 0;
	tv.tv_usec = 0;
	settimeofday(&tv, NULL);
	time_reference = 0;
	Agent_Unlock();

	//fw_dbgfl(D_INFO, VT_BLUE "tv_sec[%ld], tv_usec[%ld]\n" VT_END, tv.tv_sec, tv.tv_usec);
	//prnElapsedTime("setTimeWatch [%ld]", time_reference);
	//prnElapsedTime("Download Start");
}

void prnElapsedTime (const char *fmt, ...)
{
	struct timeval tv;
	long cal_time = 0;
	uint8_t tmp = 0;
	uint8_t offset = 0;
	char buf[256];
	va_list args;

	memset(buf, 0, sizeof(buf));
	offset += snprintf((char *)(buf + offset), sizeof(buf) - offset, "[ ");

	va_start(args, fmt);
	offset += vsnprintf((char *)(buf + offset), sizeof(buf) - offset, fmt, args);	//semgrep	offset += vsprintf((char *)(buf + offset), fmt, args);
	va_end(args);

	offset += snprintf((char *)(buf + offset), sizeof(buf) - offset, " ] ");
	gettimeofday(&tv, NULL);

	//cal_time = (long)((tv.tv_sec * 1000 + tv.tv_sec / 1000) - time_reference);
	cal_time = (long)((tv.tv_sec * 1000 + tv.tv_usec / 1000) - time_reference);

	//fw_dbgf(D_INFO, VT_BLUE "tv_sec[%ld], tv_usec[%ld]\n" VT_END, tv.tv_sec, tv.tv_usec);
	//fw_dbgf(D_INFO, VT_BLUE "cal_time[%ld], time_reference[%ld]\n" VT_END, cal_time, time_reference);

	if ((tmp = (cal_time / 3600000)))                                                                            
		offset += snprintf((char *)(buf + offset), sizeof(buf) - offset, "%d hour ", tmp);                       

	if ((tmp = ((cal_time % 3600000) / 60000)))                                                                  
		offset += snprintf((char *)(buf + offset), sizeof(buf) - offset, "%d min ", tmp);                        

	if ((tmp = ((cal_time % 60000) / 1000)))                                                                     
		offset += snprintf((char *)(buf + offset), sizeof(buf) - offset, "%d sec ", tmp);                        

//	if ((tmp = (cal_time % 1000)))                                                                               
//		offset += snprintf((char *)(buf + offset), sizeof(buf) - offset, "%d ms", tmp);                          


	//fw_dbgf(D_INFO, VT_CYAN "%s (%ld)\n" VT_END, buf, cal_time);
	fw_dbg(D_INFO, VT_GREEN "%s\n" VT_END, buf);

}

#endif /* NEVER */


