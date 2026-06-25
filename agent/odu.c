#include "common_header.h"
#include "agent_define.h"
#include "agent_common_header.h"
#include "agent.h"


/*////////////////////////////////////////////////////////////////////////////*/
/*////////////////////////////////////////////////////////////////////////////*/
/*////////////////////////////////////////////////////////////////////////////*/
/* -------------------------------------------------------------------------- */
/* Definition                                                                 */
#define LOCAL_AGENT_NAME  "ODU"
#define LOCAL_AGENT_INDEX AGENT_ODU
#define D_ITEM            D_ODU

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
int ODU_Start( ST_QUEUE ** ppQueue, ST_Function_Table ** fun_tbl )
{
	return Local_Start( ppQueue, fun_tbl );
}

int ODU_Stop( void )
{
	return Local_Stop( );
}

int ODU_Stop_Signal( void )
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
void OduReset(void);
INT8U ODUCommCtrlSendCheck(INT8U CommType, INT8U *dptr, ST_ProtocolPtr *nPtr);
void ODUQMROStsSend(INT8U *dptr, ST_ProtocolPtr *nPtr);
void ODU_Send_Check( INT8U CommType );
void ODU_Recv_Check( INT8U CommType );
INT8U ODU_WRCS_ComCheck(ST_ProtocolPtr * nPtr, ST_Node_Packet * node_packet );
INT8U IsItODUCommSent( INT8U CommType );
void IncODUCommSendCnt(INT8U CommType);
void DecODUCommSendCnt( INT8U CommType );
void ODUCommLinkFailRst( INT8U CommType );
void ODUCommLinkFailCheck( INT8U CommType );
void ODU_Status_Update(INT16U AID_Command, INT8U *AID_Value, INT8U Length, INT8U Ctrl, INT8U DtuType, int NodeType);
INT8U EthernetInitSet( INT8U* IpAddr, INT8U* Mac );
unsigned char ODUCommTransmitData(INT8U *Data, INT16U nCnt, INT8U Comm, ST_ProtocolPtr *nPtr);
INT16U EBERReturnVal(INT8U Index);
void RvsDigInPwrCheck(void);
void TPLCheckFunc(void);
void TotalPwrLimitCheck(INT8U AmpOnOff, INT8S *FwdPwr, INT8S *FwdOutLmt, INT8U *CurrFwdOutAttn, INT8U Path, INT8U FwdTplAttn);
void BipUpDate(void);
void BipAlarmCheck(INT8U BipInx, INT8U *AID_Value);

/* -------------------------------------------------------------------------- */
/* Local Variables Definition                                                 */
INT32U TimerTpl = 0;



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
	TimerTpl = get_tickcount();
	g_SysSts->OduSts.PayloadOnOff.Data[0] = 0x00;		//All On	//2014-08-20
	g_SysSts->OduSts.PayloadOnOff.Data[1] = 0x00;		//All On	//2014-08-20
	g_SysSts->OduSts.OduSendCnt = 100;											//2015-04-06
	g_SysSts->OduSts.OduRxTimeOutVal[COMM_SERIAL] = RECV_TIME_OVER;				//2015-04-06
	g_SysSts->OduSts.OduRxTimeOutVal[COMM_EHTERNET] = RECV_TIME_OVER;			
	g_SysSts->OduSts.OduRxTimeOutVal[COMM_EHTERNET_MIMO] = RECV_TIME_OVER;		

	g_SysSts->FpgaVerRecvFlag[DTU_SISO] = FALSE;	//2021-09-24 : 10-15
	g_SysSts->FpgaVerRecvFlag[DTU_MIMO] = FALSE;	//2021-09-24 : 10-15
	g_SysSts->DtuFwVerRecvFlag[DTU_SISO] = FALSE;	//2021-09-24 : 10-15
	g_SysSts->DtuFwVerRecvFlag[DTU_MIMO] = FALSE;	//2021-09-24 : 10-15

	//2021-09-24:11-25
	g_IRoSts->Rvs0DigInPwr.Wcdma[0] = 0xC4;		//-60dBm
	g_IRoSts->Rvs0DigInPwr.Lte21[0] = 0xC4;		//-60dBm
	g_IRoSts->Rvs0DigInPwr.Cdma[0] = 0xC4;		//-60dBm
	g_IRoSts->Rvs0DigInPwr.Lte08[0] = 0xC4;		//-60dBm
	g_IRoSts->Rvs0DigInPwr.Lte18[0] = 0xC4;		//-60dBm
	g_IRoSts->Rvs0DigInPwr.Lte26_20M[0] = 0xC4;		//-60dBm
	g_IRoSts->Rvs0DigInPwr.Lte26_10M[0] = 0xC4;		//-60dBm

	
	g_IRoSts->Rvs1DigInPwr.Wcdma[0] = 0xC4;		//-60dBm
	g_IRoSts->Rvs1DigInPwr.Lte21[0] = 0xC4;		//-60dBm
	g_IRoSts->Rvs1DigInPwr.Cdma[0] = 0xC4;		//-60dBm
	g_IRoSts->Rvs1DigInPwr.Lte08[0] = 0xC4;		//-60dBm
	g_IRoSts->Rvs1DigInPwr.Lte18[0] = 0xC4;		//-60dBm
	g_IRoSts->Rvs1DigInPwr.Lte26_20M[0] = 0xC4;		//-60dBm
	g_IRoSts->Rvs1DigInPwr.Lte26_10M[0] = 0xC4;		//-60dBm
}	

static void Local_Routine( void )
{

	//semgrep


	ODU_Recv_Check( COMM_SERIAL );	
	ODU_Send_Check( COMM_SERIAL );	

	TPLCheckFunc();
	//2016-11-16	Self_DL_DTUImageSendDownLoadFunc(DTU_SISO);



	//semgrep


}


void ODU_Send_Check( INT8U CommType )
{
	INT8U Data[6] = {0,};
	NODE_PACKET_TYPE SendNodePacket = 0;
	INT8U RemoteType = DTU_SISO;
	
	ST_ProtocolPtr 	*nPtr  = NULL;//ODUSer;
	ST_WRCSFrame 	*Send  = NULL;//nPtr->WRCSSend;
  	ST_BodyFrame 	*sBody = NULL;//&Send->BodyFrame[0];
  	
	switch(CommType)
	{
		case COMM_SERIAL:
			SendNodePacket = NP_SERIAL_DTU;
		break;
		case COMM_EHTERNET:
			SendNodePacket = NP_ADDON_DIGITAL;
			RemoteType = DTU_SISO;
		break;
		case COMM_EHTERNET_MIMO:
			SendNodePacket = NP_IRO_DIGITAL_MIMO;
			RemoteType = DTU_MIMO;
		break;
		default:
			fw_dbgf( D_PRO_CK, VT_RED "CommType Error\n" VT_END, CommType);
			return;
		break;
	}

	//Init
	nPtr = &g_OduPtr[CommType];
	Send  = &nPtr->WRCSSend;
  	sBody = &Send->BodyFrame[0];
	nPtr->SendNodeType = SendNodePacket;			//Send Node Type

	switch(CommType)
	{
		case COMM_SERIAL:
			nPtr->addr = 0;
		break;
		case COMM_EHTERNET:
		case COMM_EHTERNET_MIMO:
			nPtr->ip[0] = g_IRoSts->FpgaIP[RemoteType][0];
			nPtr->ip[1] = g_IRoSts->FpgaIP[RemoteType][1];
			nPtr->ip[2] = g_IRoSts->FpgaIP[RemoteType][2];
			nPtr->ip[3] = g_IRoSts->FpgaIP[RemoteType][3];
		break;		
	}
	

	if( getcalctimer(nPtr->tx_timer) >= ODU_SEND_POLL_TIME )
	{
		nPtr->tx_timer = get_tickcount();

		//for ( i = 0; i < 3; i++)sBody->SubID[i] = g_SysSts->SysSubID.Data[i];

		if (DebugCheckFunc(SendNodePacket, DEBUG_2ND_TX_ENABLE)) fw_dbgf( D_POLL, "Send ODU CommType[%d], SendNodeType[%d], IsItODUCommSent[%d]\n", CommType, nPtr->SendNodeType, IsItODUCommSent(CommType));

		if (IsItODUCommSent(CommType) == 0)
		{
			IncODUCommSendCnt(CommType);

			if (CommType == COMM_SERIAL)		//2016-07-21
			{
				if(g_SysSts->OduSts.AutoIDFrameIDSetFlag)
				{	
					g_SysSts->OduSts.AutoIDFrameIDSetFlag = FALSE;
					Data[0] = HIBYTE(Aid_IDSet);
					Data[1] = LOBYTE(Aid_IDSet);
					Data[2] = 0x03; 				//Length
					
					Data[3] = g_SysSts->OduSts.AutoIDFrameIDSet[0]; 
					Data[4] = g_SysSts->OduSts.AutoIDFrameIDSet[1]; 
					Data[5] = (g_SysSts->OduSts.AutoIDFrameIDSet[2] << 4) & 0xF0;		//상위 4Bit로 RO가 저장되어 있는 ID ODU로 전송.

					GenBodyFrame(g_SysSts->SysSubID.Data[0], g_SysSts->SysSubID.Data[1], g_SysSts->SysSubID.Data[2], Data, 6, ControlQue, nPtr, 0, SendNodePacket);
					if (DebugCheckFunc(SendNodePacket, DEBUG_2ND_TX_ENABLE)) nPtr->WRCSSend.debug_st = ON;
					WRCS_ProDataAckTx(nPtr);
				}
			}
			
			if(!ODUCommCtrlSendCheck(CommType, (INT8U *)sBody->SubData, nPtr))
			{						
				if (g_SysSts->OduSts.InventoryFirstRecvFlag[CommType] == FALSE)	//2015-04-06((g_SysSts->OduSts.InventoryFirstRecvFlag == FALSE) || (g_SysSts->OduSts.InventoryCnt > 20))
				{
					GenBodyFrame(g_SysSts->SysSubID.Data[0], g_SysSts->SysSubID.Data[1], g_SysSts->SysSubID.Data[2], NULL, 0, ModuleInformStsQue, nPtr, 0, SendNodePacket);
					if (DebugCheckFunc(SendNodePacket, DEBUG_2ND_TX_ENABLE)) nPtr->WRCSSend.debug_st = ON;
					WRCS_ProDataAckTx(nPtr);
					g_SysSts->OduSts.OduRxTimeOutVal[CommType] = INVENTORY_RECV_TIME_OVER;		//2015-04-06
//2015-04-06					g_SysSts->OduSts.InventoryCnt = 0;
					//fw_dbgf( D_POLL, "1 Send ODU CommType[%d]\n", CommType );
				}
				else
				{
					if (DebugCheckFunc(SendNodePacket, DEBUG_2ND_TX_ENABLE)) nPtr->WRCSSend.debug_st = ON;
					ODUQMROStsSend((INT8U *)sBody->SubData, nPtr);	
					g_SysSts->OduSts.OduRxTimeOutVal[CommType] = RECV_TIME_OVER;		//2015-04-06
//2015-04-06					g_SysSts->OduSts.InventoryCnt++;

					//fw_dbgf( D_POLL, "2 Send ODU CommType[%d], SendNodeType[%d]\n", CommType, nPtr->SendNodeType );
				}
			}	
			ODUCommLinkFailCheck(CommType);
		}

		
	}

}



void ODU_Recv_Check( INT8U CommType )
{
	INT32U Ret = 0;
	//INT16U i = 0;
	int nReturn = ERR_FAIL;
	NODE_PACKET_TYPE RecvNodePacket = 0;
	ST_Node_Packet  *recv_packet = NULL;
	ST_ProtocolPtr 	*nPtr  = NULL;

	switch(CommType)
	{
		case COMM_SERIAL:
			RecvNodePacket = NP_SERIAL_DTU;
		break;
		case COMM_EHTERNET:
			RecvNodePacket = NP_ADDON_DIGITAL;
		break;
		case COMM_EHTERNET_MIMO:
			RecvNodePacket = NP_IRO_DIGITAL_MIMO;
		break;
		default:
			fw_dbgf( D_PRO_CK, VT_RED "CommType Error\n" VT_END, CommType);
			return;
		break;
	}
	
	//Init
	nPtr = &g_OduPtr[CommType];
	//Send  = &nPtr->WRCSSend;
  	//sBody = &Send->BodyFrame[0];
	//nPtr->SendNodeType = SendNodePacket;			//Send Node Type

	//fw_dbgf( D_PRO_CK, VT_RED "CommType[%d]\n" VT_END, CommType);

	nReturn = transport_recv( &s_pQueue                 , 
					          RecvNodePacket            ,     
					          &recv_packet              );
					          
	if ( ERR_SUCCESS == nReturn )
	{
		if (DebugCheckFunc(RecvNodePacket, DEBUG_2ND_RX_ENABLE))
		{
			fw_dbgf( D_TH_CK, "Recv np_type[%s], Length[%d] \n", Node_type_str(recv_packet->node.np_type), recv_packet->packet->length);
			fw_dbghf( D_INFO, (BYTE*)&recv_packet->packet->buf[0], recv_packet->packet->length, 8, "" );
			fw_dbgf( D_TH_CK, "Recv Data End \n");
		}

		Ret = WRCS_ProtocolCheck( recv_packet->packet->length, (INT8U* )&recv_packet->packet->buf[0], nPtr);

		if (Ret == TRUE)
		{
			if (DebugCheckFunc(RecvNodePacket, DEBUG_2ND_RX_ENABLE)) fw_dbgf( D_COM_CK, "WRCS_ProtocolCheck[%d] \n", Ret);

			nPtr->SendNodeType = recv_packet->node.np_type;
			nPtr->addr = recv_packet->node.addr;

			if (ODU_WRCS_ComCheck(nPtr, recv_packet))
			{
				//Link Fail Count Reset
				//DecODUCommSendCnt();
				ODUCommLinkFailRst(CommType);

				g_SysSts->OduSts.OduSerFirstRecvFlag = TRUE;
				g_SysSts->OduSts.OduSerCommCheckCnt++;
				if (g_SysSts->OduSts.OduSerCommCheckCnt > 5) g_SysSts->OduSts.OduSerCommCheckCnt = 10;

				RvsDigInPwrCheck();

#ifdef NEVER
				if (g_SysSts->OduSts.DefaultFwdPathSelFlag == TRUE)
				{
					if (GetiRoRcuType() == __MiBOS_IRO_MIMO)
					{
						if (g_SysSts->AmpSts.DL_SW_UserCtrlVal_Lte08 == DL_SWITCHING)
						{
							g_OduCtrl[DTU_SISO].Lte08FwdPathSel = DL_SWITCHING;
							g_OduCtrl[DTU_MIMO].Lte08FwdPathSel = DL_SWITCHING;
						}
						else 
						{
							g_OduCtrl[DTU_SISO].Lte08FwdPathSel = NORMAL;
							g_OduCtrl[DTU_MIMO].Lte08FwdPathSel = NORMAL;
						}
						
						if (g_SysSts->AmpSts.DL_SW_UserCtrlVal_Lte18 == DL_SWITCHING)
						{
							g_OduCtrl[DTU_SISO].Lte18FwdPathSel = DL_SWITCHING;
							g_OduCtrl[DTU_MIMO].Lte18FwdPathSel = DL_SWITCHING;
						}
						else 
						{
							g_OduCtrl[DTU_SISO].Lte18FwdPathSel = NORMAL;
							g_OduCtrl[DTU_MIMO].Lte18FwdPathSel = NORMAL;
						}

						if (g_SysSts->AmpSts.DL_SW_UserCtrlVal_WLte21 == DL_SWITCHING)
						{
							g_OduCtrl[DTU_SISO].Lte21FwdPathSel = DL_SWITCHING;
							g_OduCtrl[DTU_MIMO].Lte21FwdPathSel = DL_SWITCHING;
						}
						else 
						{
							g_OduCtrl[DTU_SISO].Lte21FwdPathSel = NORMAL;
							g_OduCtrl[DTU_MIMO].Lte21FwdPathSel = NORMAL;
						}

						if (g_SysSts->AmpSts.DL_SW_UserCtrlVal_Lte26 == DL_SWITCHING)
						{
							g_OduCtrl[DTU_SISO].Lte26FwdPathSel = DL_SWITCHING;
							g_OduCtrl[DTU_MIMO].Lte26FwdPathSel = DL_SWITCHING;
						}
						else 
						{
							g_OduCtrl[DTU_SISO].Lte26FwdPathSel = NORMAL;
							g_OduCtrl[DTU_MIMO].Lte26FwdPathSel = NORMAL;
						}						
						
						g_OduCtrl[DTU_SISO].Flag.Lte08FwdPathSel = SET;
						g_OduCtrl[DTU_SISO].Flag.Lte18FwdPathSel = SET;
						g_OduCtrl[DTU_SISO].Flag.Lte21FwdPathSel = SET;
						g_OduCtrl[DTU_SISO].Flag.Lte26FwdPathSel = SET;

						g_OduCtrl[DTU_MIMO].Flag.Lte08FwdPathSel = SET;
						g_OduCtrl[DTU_MIMO].Flag.Lte18FwdPathSel = SET;
						g_OduCtrl[DTU_MIMO].Flag.Lte21FwdPathSel = SET;
						g_OduCtrl[DTU_MIMO].Flag.Lte26FwdPathSel = SET;
					}
					else	//SISO Type
					{
						g_OduCtrl[DTU_SISO].Lte08FwdPathSel = NORMAL;
						g_OduCtrl[DTU_SISO].Lte18FwdPathSel = NORMAL;
						g_OduCtrl[DTU_SISO].Lte21FwdPathSel = NORMAL;
						g_OduCtrl[DTU_SISO].Lte26FwdPathSel = NORMAL;
						
						g_OduCtrl[DTU_SISO].Flag.Lte08FwdPathSel = SET;
						g_OduCtrl[DTU_SISO].Flag.Lte18FwdPathSel = SET;
						g_OduCtrl[DTU_SISO].Flag.Lte21FwdPathSel = SET;
						g_OduCtrl[DTU_SISO].Flag.Lte26FwdPathSel = SET;
					}
						
					g_SysSts->OduSts.DefaultFwdPathSelFlag = FALSE;
				}			
#endif /* NEVER */
			}

			DecODUCommSendCnt(CommType);
			
			nPtr->stx_cnt = 0x00;
			nPtr->recv_step = STX_CHECK;

			Ret = FALSE;	
		}
		else
		{
			if (DebugCheckFunc(RecvNodePacket, DEBUG_2ND_RX_ENABLE)) fw_dbgf( D_COM_CK, "Ret %d : recv step %d \n", Ret, nPtr );

		}
		// Packet Free !!! Critical Operation !!! Mandatory

		Free_Packet( recv_packet );
	}
	else
	{
		// Packet Free !!! Critical Operation !!! Mandatory
		//fw_dbgf( D_INFO, VT_GREEN "NODE_PACKET_SERIAL_GUI Return [0x%x] rx_timer_check[%d]\n" VT_END, nReturn, nPtr->rx_timer_check );
		//2015-04-06	if( WRCS_ProtocolRxTimeOutCheck( nPtr, RECV_TIME_OVER ) == ERR_TIMEOUT )
		if( WRCS_ProtocolRxTimeOutCheck( nPtr, g_SysSts->OduSts.OduRxTimeOutVal[CommType] ) == ERR_TIMEOUT )
		{
			if (DebugCheckFunc(RecvNodePacket, DEBUG_2ND_RX_ENABLE)) 
				//if (CommType != COMM_EHTERNET_MIMO) 
				fw_dbgf( D_ERR, VT_RED " ODU[%d] Recv Time out... \n" VT_END, CommType);
			//ODUCommLinkFailRst();
			DecODUCommSendCnt(CommType);
			g_SysSts->OduSts.OduRxTimeOutVal[COMM_SERIAL] = RECV_TIME_OVER;
		}
		sys_sleep(1);
	}
}




INT8U ODU_WRCS_ComCheck(ST_ProtocolPtr * nPtr, ST_Node_Packet * node_packet )
{
	ST_WRCSFrame * Recv = &nPtr->WRCSRecv;
//	ST_WRCSFrame * Send = &nPtr->WRCSSend;
	
    ST_BodyFrame *rBody = &Recv->BodyFrame[0];
//    ST_BodyFrame *sBody = &Send->BodyFrame[0];

    INT16U Comm = WRCS_WhatRxComm(Recv);
    
	INT8U id0 = rBody->SubID[0];
	INT8U id1 = rBody->SubID[1];
	INT8U id2 = rBody->SubID[2];
	

	INT8U Ret = TRUE;
	INT8U nullData = 0;
	INT8U i = 0;

	INT16U DtuSendFrameCnt = 0;
	INT16U DtuTotalFrame = 0;
	INT8U  DtuType = 0;
//lew	INT16U tmpFrame = 0;

	if (DebugCheckFunc(node_packet->node.np_type, DEBUG_2ND_RX_ENABLE)) fw_dbgf( D_COM_CK, "Comm[0x%x] \n", Comm);

	if ( (node_packet->node.np_type == NP_SERIAL_DTU) || (node_packet->node.np_type == NP_ADDON_DIGITAL))
	{
		DtuType = C_DL_MDL_DTU_SISO;
	}
	else
	{
		DtuType = C_DL_MDL_DTU_MIMO;
	}

	switch(Comm)
	{

		case FwUpdateQue:
			if ( (node_packet->node.np_type == NP_SERIAL_DTU) || (node_packet->node.np_type == NP_ADDON_DIGITAL))
			{
				g_SysSts->FwApplyNackVal[FW_APPLY_DTU_SISO_INX] = rBody->SubData[0];
				g_SysSts->FwApplyFlag[FW_APPLY_DTU_SISO_INX] = TRUE;
			}
			else
			{
				g_SysSts->FwApplyNackVal[FW_APPLY_DTU_MIMO_INX] = rBody->SubData[0];
				g_SysSts->FwApplyFlag[FW_APPLY_DTU_MIMO_INX] = TRUE;
			}
		break;
	
		case StatusQue:
		case ControlQue:
		{
			AnalyzeAidData(nPtr, node_packet, FALSE);

			if ( (node_packet->node.np_type == NP_SERIAL_DTU) || (node_packet->node.np_type == NP_ADDON_DIGITAL))
			{
				if (g_SysSts->OduSts.Odu_FirstRecive[DTU_SISO] == FALSE)
				{
					TimerRegist(TimerOpticAlarmSD_S, Time100mSec);
					g_SysSts->OduSts.Odu_FirstRecive[DTU_SISO] = TRUE;
					//fw_dbgf( D_COM_CK, VT_RED "Odu_FirstRecive DTU_SISO[%d] \n" VT_END, g_SysSts->OduSts.Odu_FirstRecive[DTU_SISO]);
				}

				//2016-09-09
				if (g_SysSts->OduSts.MdlCtrlFlag[COMM_SERIAL] == TRUE)   g_SysSts->OduSts.MdlCtrlFlag[COMM_SERIAL] = FALSE;		//2016-09-09
				if (g_SysSts->OduSts.MdlCtrlFlag[COMM_EHTERNET] == TRUE) g_SysSts->OduSts.MdlCtrlFlag[COMM_EHTERNET] = FALSE;	//2016-09-09
				
			}
			else if (node_packet->node.np_type == NP_IRO_DIGITAL_MIMO)
			{
				if (g_SysSts->OduSts.Odu_FirstRecive[DTU_MIMO] == FALSE)
				{
					//TimerRegist(TimerOpticAlarmSD_S, Time100mSec);
					TimerRegist(TimerOpticAlarmSD_M, Time100mSec);
					g_SysSts->OduSts.Odu_FirstRecive[DTU_MIMO] = TRUE;

					//fw_dbgf( D_COM_CK, VT_RED "Odu_FirstRecive DTU_MIMO[%d] \n" VT_END, g_SysSts->OduSts.Odu_FirstRecive[DTU_MIMO]);
				}			

				//2016-09-09
				if (g_SysSts->OduSts.MdlCtrlFlag[COMM_EHTERNET_MIMO] == TRUE) g_SysSts->OduSts.MdlCtrlFlag[COMM_EHTERNET_MIMO] = FALSE;	//2016-09-09
			}
			//fw_dbgf( D_COM_CK, VT_CYAN "Node[%s] Recv[%d][%d]\n" VT_END,  Node_type_str(node_packet->node.np_type), g_SysSts->OduSts.Odu_FirstRecive[DTU_SISO],g_SysSts->OduSts.Odu_FirstRecive[DTU_MIMO]);
		}
		break;
		
		case WaveGraphQue:
		{
			INT8U SendData[10] = {0,};
			INT8U RoCascadeID = 0;

			fft_main((ST_SPECTRUM_DATA_PACKET *)rBody->SubData, rBody->SubLength, (INT8U *)&g_WaveRsps->SpectrumData, (INT8U *)&g_WaveRsps->TotalPower[0]);

			if ((g_SysSts->OduSts.WaveDataFlag == TRUE))// && (g_SysSts->OduSts.WaveDataFlag == TRUE))
			{
				SendData[0] = g_SysSts->OduSts.WaveDataType;				//Type
				SendData[1] = ++g_SysSts->OduSts.WaveDataBlockID;			//Block ID

				if (g_SysSts->OduSts.WaveDataBlockID == 0x08)		// FFT Data 상위 응답(WRCS)
				{
					g_SysSts->OduSts.WaveDataFlag = FALSE;
					g_SysSts->OduSts.WaveDataBlockID = 0;
					//g_SysSts->OduSts.WaveDataFlag = FALSE;

					for ( i = 0; i < 2; i++)
					{	
						g_WaveRsps->StartPosition[i] = g_WaveSts->StartPosition[i];
						g_WaveRsps->EndPosition[i]   = g_WaveSts->EndPosition[i];
					}
					g_WaveRsps->RBW   = g_WaveSts->RBW;
					g_WaveRsps->VBW   = g_WaveSts->VBW;
					


					if (DigitalWaveTypeToWrcsWaveType(g_SysSts->OduSts.WaveDataType, (INT8U *)&g_WaveRsps->Type) == TRUE)
					{
						GenBodyFrame(g_SysSts->OduSts.WaveDatSubID[0], g_SysSts->OduSts.WaveDatSubID[1], g_SysSts->OduSts.WaveDatSubID[2], (INT8U *)&g_WaveRsps->Type, sizeof(ST_WaveGraph), DDRWaveGraphQue, nPtr, 0, nPtr->SendNodeType);	
						//nPtr->ip
						nPtr->SendNodeType = SetDirection(DIRECTION_DDR_GRAPH, nullData, TRUE);

						//if (nPtr->SendNodeType == NP_ADDON_RCU) 
						{
							for ( i = 0; i < 4; i++) nPtr->ip[i] = g_SysSts->SetDirect_GraphIp[i];
						}						
						if (DebugCheckFunc(node_packet->node.np_type, DEBUG_2ND_RX_ENABLE)) nPtr->WRCSSend.debug_st = ON;
						WRCS_ProDataAckTx(nPtr);
						//2016-09-06	nPtr->WRCSSend.debug_st = OFF;
					}
					if (DebugCheckFunc(node_packet->node.np_type, DEBUG_2ND_RX_ENABLE)) fw_dbgf( D_PRO_CK, VT_BLUE "Last Rsps\n" VT_END);
				}
				else	
				{
					//Type에 따라 QRO에 폴링.
					if (DebugCheckFunc(node_packet->node.np_type, DEBUG_2ND_RX_ENABLE)) fw_dbgf( D_PRO_CK, VT_GREEN "Type[%d] \n" VT_END, g_WaveSts->Type);

					//DigitalWaveTypeToWrcsWaveType(g_SysSts->OduSts.WaveDataType, (INT8U *)&g_WaveRsps->Type);
					
					//if (WaveGraphQRORqst(g_WaveSts->Type) == TRUE)		//QRO 
					{
						RoCascadeID = g_SysSts->SysSubID.QRO % QRO_MAX;
						if (DebugCheckFunc(node_packet->node.np_type, DEBUG_2ND_RX_ENABLE)) fw_dbgf( D_PRO_CK, VT_MAGENTA "RoCascadeID[%d] \n" VT_END, RoCascadeID);
						//IP 
						//memcpy((INT8U *)&g_QroRcu[RoCascadeID].ip[0], (INT8U *)&g_SysSts->IPSts.OwnIp.IpAddr[0], 3);
						for ( i = 0; i < 3; i++) g_AddOnDig[RoCascadeID].ip[i] = g_SysSts->IPSts.OwnIp.IpAddr[i];
						g_AddOnDig[RoCascadeID].ip[3] = g_SysSts->IPSts.OwnIp.IpAddr[3] + 50;
						
						GenBodyFrame((id0 & 0x3F), id1, id2, SendData, 2, WaveGraphQue, &g_AddOnDig[RoCascadeID], 0, NP_ADDON_RCU);
						if (DebugCheckFunc(node_packet->node.np_type, DEBUG_2ND_RX_ENABLE)) g_AddOnDig[RoCascadeID].WRCSSend.debug_st = ON;
						WRCS_ProDataAckTx(&g_AddOnDig[RoCascadeID]);	
						//2016-09-06	g_AddOnDig[RoCascadeID].WRCSSend.debug_st = OFF;

						
//						memcpy((INT8U *)&g_WaveSts->Type, (INT8U *)rBody->SubData, rBody->SubLength);		//Wrcs Protocol Data

						//g_SysSts->OduSts.WaveDatSubID[0] = id0;	
						//g_SysSts->OduSts.WaveDatSubID[1] = id1;	
						///g_SysSts->OduSts.WaveDatSubID[2] = id2;	
						//g_SysSts->OduSts.WaveDataStep = WAVE_GRAPH_DATA_1ST_RSPS;

						//fw_dbgf( D_PRO_CK, VT_YELLOW "QRO RSPS  -> Unit[%d], ip [%d][%d][%d][%d], Block ID[%d] \n" VT_END, NP_ADDON_RCU, g_AddOnDig[RoCascadeID].ip[0],g_AddOnDig[RoCascadeID].ip[1],g_AddOnDig[RoCascadeID].ip[2],g_AddOnDig[RoCascadeID].ip[3], g_SysSts->OduSts.WaveDataBlockID);
						
					}
				}
			}
			else
			{
				nPtr->SendNodeType = SetDirection(DIRECTION_GRAPH, nullData, TRUE);
//				fft_main((ST_SPECTRUM_DATA_PACKET *)rBody->SubData, rBody->SubLength);
				GenBodyFrame(id0, id1, id2, (INT8U *)rBody->SubData, rBody->SubLength, Comm, nPtr, 0, nPtr->SendNodeType);
				if (DebugCheckFunc(node_packet->node.np_type, DEBUG_2ND_RX_ENABLE)) nPtr->WRCSSend.debug_st = ON;
				WRCS_ProDataAckTx(nPtr);				
			}
		}
		break;


		case TableSetQue:		//ODU Rsps
		case TableStsQue:
		{
			nPtr->SendNodeType = SetDirection(DIRECTION_TABLE, nullData, TRUE);
#ifdef NEVER	//2016-08-17 
			if (nPtr->SendNodeType == NP_ADDON_RCU) 
			{
				for ( i = 0; i < 4; i++) nPtr->ip[i] = g_SysSts->SetDirect_TalbeIp[i];
				RcodeSetFunc(g_SysSts->SetDirect_TalbeRcode, 0, RESET, nPtr);		// Rsps -> PC : Rcode RCODE_MiBOS
			}
			else
			{
				RcodeSetFunc(RCODE_MiBOS, 0, RESET, nPtr);		// Rsps -> PC : Rcode RCODE_MiBOS
			}
#endif /* NEVER */

			for ( i = 0; i < 4; i++) nPtr->ip[i] = g_SysSts->SetDirect_TalbeIp[i];
			RcodeSetFunc(g_SysSts->SetDirect_TalbeRcode, 0, RESET, nPtr);			// Recv Rcode Send

			GenBodyFrame(id0, id1, id2, (INT8U *)rBody->SubData, rBody->SubLength, Comm, nPtr, 0, nPtr->SendNodeType);
			if (DebugCheckFunc(node_packet->node.np_type, DEBUG_2ND_RX_ENABLE)) 
			{
				nPtr->WRCSSend.debug_st = ON;
				fw_dbgf( D_INFO, "ODU -> Table  ODU  RSPS[%s] ip[%d.%d.%d.%d] Rcode[0x%X]\n",  Node_type_str(nPtr->SendNodeType),nPtr->ip[0],nPtr->ip[1],nPtr->ip[2],nPtr->ip[3], g_SysSts->SetDirect_TalbeRcode);
			}
			WRCS_ProDataAckTx(nPtr);		
			//2016-09-06	nPtr->WRCSSend.debug_st = OFF;			
		}
		break;



		case ModuleInformStsQue:	
		{
			//fw_dbgf( D_INFO, VT_RED "ModuleInformStsQue Len[%d]\n" VT_END, rBody->SubLength);
			
			//2016-08-29
			if ( (node_packet->node.np_type == NP_SERIAL_DTU) || (node_packet->node.np_type == NP_ADDON_DIGITAL))
			{
				memcpy((INT8U *)&g_OduInform[DTU_SISO].Kind, (INT8U *)&rBody->SubData[0], sizeof(ST_OduModuleInform));

				g_OduInform[DTU_SISO].Type[0] = g_ModuleInform->Type[0];	//RCU와 동일 
				g_OduInform[DTU_SISO].Type[1] = g_ModuleInform->Type[1];	//RCU와 동일 				

				g_OduInform[DTU_SISO].SfpMain_Type[0] = g_ModuleInform->Type[0];	//RCU와 동일 
				g_OduInform[DTU_SISO].SfpMain_Type[1] = g_ModuleInform->Type[1];	//RCU와 동일 				

				g_OduInform[DTU_SISO].SfpExt0_Type[0] = g_ModuleInform->Type[0];	//RCU와 동일 
				g_OduInform[DTU_SISO].SfpExt0_Type[1] = g_ModuleInform->Type[1];	//RCU와 동일 				

				g_SysSts->OduSts.InventoryFirstRecvFlag[COMM_SERIAL] = TRUE;
				g_SysSts->OduSts.InventoryFirstRecvFlag[COMM_EHTERNET] = TRUE;
			}
			else if (node_packet->node.np_type == NP_IRO_DIGITAL_MIMO)
			{
				memcpy((INT8U *)&g_OduInform[DTU_MIMO].Kind, (INT8U *)&rBody->SubData[0], sizeof(ST_OduModuleInform));

				g_OduInform[DTU_MIMO].Type[0] = g_ModuleInform->Type[0];	//RCU와 동일 
				g_OduInform[DTU_MIMO].Type[1] = g_ModuleInform->Type[1];	//RCU와 동일 				

				g_OduInform[DTU_MIMO].SfpMain_Type[0] = g_ModuleInform->Type[0];	//RCU와 동일 
				g_OduInform[DTU_MIMO].SfpMain_Type[1] = g_ModuleInform->Type[1];	//RCU와 동일 				

				g_OduInform[DTU_MIMO].SfpExt0_Type[0] = g_ModuleInform->Type[0];	//RCU와 동일 
				g_OduInform[DTU_MIMO].SfpExt0_Type[1] = g_ModuleInform->Type[1];	//RCU와 동일 		
				
				g_SysSts->OduSts.InventoryFirstRecvFlag[COMM_EHTERNET_MIMO] = TRUE;
			}
		}
		break;

		case ModuleInformSetQue:		//Control Rsps
		{
//			memcpy((INT8U *)&g_OduInform->Kind, (INT8U *)&rBody->SubData[0], sizeof(ST_OduModuleInform));//32);		//??????????????
			//2016-08-29
			if ( (node_packet->node.np_type == NP_SERIAL_DTU) || (node_packet->node.np_type == NP_ADDON_DIGITAL))
			{
				memcpy((INT8U *)&g_OduInform[DTU_SISO].Kind, (INT8U *)&rBody->SubData[0], sizeof(ST_OduModuleInform));

				g_OduInform[DTU_SISO].Type[0] = g_ModuleInform->Type[0];	//RCU와 동일 
				g_OduInform[DTU_SISO].Type[1] = g_ModuleInform->Type[1];	//RCU와 동일 				

				g_OduInform[DTU_SISO].SfpMain_Type[0] = g_ModuleInform->Type[0];	//RCU와 동일 
				g_OduInform[DTU_SISO].SfpMain_Type[1] = g_ModuleInform->Type[1];	//RCU와 동일 				

				g_OduInform[DTU_SISO].SfpExt0_Type[0] = g_ModuleInform->Type[0];	//RCU와 동일 
				g_OduInform[DTU_SISO].SfpExt0_Type[1] = g_ModuleInform->Type[1];	//RCU와 동일 				
				
			}
			else if (node_packet->node.np_type == NP_IRO_DIGITAL_MIMO)
			{
				memcpy((INT8U *)&g_OduInform[DTU_MIMO].Kind, (INT8U *)&rBody->SubData[0], sizeof(ST_OduModuleInform));

				g_OduInform[DTU_MIMO].Type[0] = g_ModuleInform->Type[0];	//RCU와 동일 
				g_OduInform[DTU_MIMO].Type[1] = g_ModuleInform->Type[1];	//RCU와 동일 				

				g_OduInform[DTU_MIMO].SfpMain_Type[0] = g_ModuleInform->Type[0];	//RCU와 동일 
				g_OduInform[DTU_MIMO].SfpMain_Type[1] = g_ModuleInform->Type[1];	//RCU와 동일 				

				g_OduInform[DTU_MIMO].SfpExt0_Type[0] = g_ModuleInform->Type[0];	//RCU와 동일 
				g_OduInform[DTU_MIMO].SfpExt0_Type[1] = g_ModuleInform->Type[1];	//RCU와 동일 				
			}
			g_SysSts->SecSts.InventoryCtrlFlag = FALSE;
			if (DebugCheckFunc(node_packet->node.np_type, DEBUG_2ND_RX_ENABLE)) fw_dbgf( D_INFO, VT_RED "ModuleInformSetQue Len[%d]\n" VT_END, rBody->SubLength);
		}
		break;

			
		case DownloadCMD_UpdateTime:
		case DownloadCMD:
			if (g_SysSts->DLSts.RCUZIP_Download[DtuType] == TRUE)
			{
				INT8U mdl_index = 0;
				INT8U dtu_type = 0;

				if (node_packet->node.np_type == NP_ADDON_DIGITAL)
				{
					mdl_index = C_DL_MDL_DTU_SISO;
					dtu_type = DTU_SISO;
				}
				else if (node_packet->node.np_type == NP_IRO_DIGITAL_MIMO)
				{
					mdl_index = C_DL_MDL_DTU_MIMO;
					dtu_type = DTU_MIMO;
				}

				if ((mdl_index != 0) && (rBody->SubData[0] == ACK))
				{
					g_Self_DL_Sts[mdl_index].SelfErrCnt = 0;
					
					if (g_Self_DL_Sts[mdl_index].SelfStep == SELF_DL_CMD2_SEND)
					{
						g_Self_DL_Sts[mdl_index].SelfStep = SELF_DL_DATA_SEND;
					}
					else
					{
						g_Self_DL_Sts[mdl_index].SelfStep = SELF_DL_CMD1_CONFIRM_SEND;
					}
					//g_Self_DL_Sts[nPtr->Index].SetTime = Time1mSec;				
					TimerRegist((TimerDtuSiso_SelfDownload + dtu_type), Time1mSec); 
					//USART1Printf("Recv AmpDownloadCMD [%d]\n",AmpImageSelfStep);
					if (DebugCheckFunc(DEBUG_3TH_COMPRESS_DOWNLOAD, DEBUG_2ND_RX_ENABLE))
						fw_dbgf( D_ERR, VT_GREEN "DtuDownloadCMD DtuType[%d] SelfStep[%d] \n" VT_END, dtu_type, g_Self_DL_Sts[mdl_index].SelfStep);
				}
			}
		break;

		case DownloadCMDConfirm:
			if (g_SysSts->DLSts.RCUZIP_Download[DtuType] == TRUE)
			{
				INT8U mdl_index = 0;
				INT8U dtu_type = 0;

				if (node_packet->node.np_type == NP_ADDON_DIGITAL)
				{
					mdl_index = C_DL_MDL_DTU_SISO;
					dtu_type = DTU_SISO;
				}
				else if (node_packet->node.np_type == NP_IRO_DIGITAL_MIMO)
				{
					mdl_index = C_DL_MDL_DTU_MIMO;
					dtu_type = DTU_MIMO;
				}

				if ((mdl_index != 0) && (rBody->SubData[0] == ACK))
				{
					g_Self_DL_Sts[mdl_index].SelfErrCnt = 0;
					g_Self_DL_Sts[mdl_index].SelfStep =  SELF_DL_CMD2_SEND;
					//g_Self_DL_Sts[nPtr->Index].SetTime = Time1mSec;				
					TimerRegist((TimerDtuSiso_SelfDownload + dtu_type), Time1mSec); 
					if (DebugCheckFunc(DEBUG_3TH_COMPRESS_DOWNLOAD, DEBUG_2ND_RX_ENABLE))
						fw_dbgf( D_ERR, VT_GREEN "DtuDownloadCMDConfirm AmpType[%d] SelfStep[%d] \n" VT_END, dtu_type, g_Self_DL_Sts[mdl_index].SelfStep);
				}
			}
		break;

		case DownLoadData:
			if (g_SysSts->DLSts.RCUZIP_Download[DtuType] == TRUE)
			{
				INT8U mdl_index = 0;
				INT8U dtu_type = 0;
				INT16U tmpFrame = 0;

				if (node_packet->node.np_type == NP_ADDON_DIGITAL)
				{
					mdl_index = C_DL_MDL_DTU_SISO;
					dtu_type = DTU_SISO;
				}
				else if (node_packet->node.np_type == NP_IRO_DIGITAL_MIMO)
				{
					mdl_index = C_DL_MDL_DTU_MIMO;
					dtu_type = DTU_MIMO;
				}

				tmpFrame  = rBody->SubData[1] << 8;
				tmpFrame |= rBody->SubData[2] << 0;
					
				if (mdl_index != 0)
				{
					if (rBody->SubData[0] == ACK)
					{
						if ((tmpFrame !=0) && (tmpFrame !=0xFFFF))
						{
							g_Self_DL_Sts[mdl_index].SendFrameCnt = tmpFrame;
						}

						g_Self_DL_Sts[mdl_index].SelfErrCnt = 0;
						
						DtuSendFrameCnt = g_Self_DL_Sts[mdl_index].SendFrameCnt;
						DtuSendFrameCnt++;
						g_Self_DL_Sts[mdl_index].SendFrameCnt = DtuSendFrameCnt;
						
						DtuTotalFrame = g_Self_DL_Sts[mdl_index].TotalFrame;
						
//						fw_dbgfl(D_INFO, VT_YELLOW "=========== Total[%d], Send[%d]\n" VT_END, DtuTotalFrame, DtuSendFrameCnt);
						if (DtuTotalFrame == DtuSendFrameCnt)
						{
							g_Self_DL_Sts[mdl_index].SelfStep = SELF_DL_DATA_CONFIRM_SEND;
						}
						else
						{
							g_Self_DL_Sts[mdl_index].SelfStep = SELF_DL_DATA_SEND;
						}				
						//g_Self_DL_Sts[nPtr->Index].SetTime = Time1mSec;		
						TimerRegist((TimerDtuSiso_SelfDownload + dtu_type), Time1mSec); 
						if (DebugCheckFunc(DEBUG_3TH_COMPRESS_DOWNLOAD, DEBUG_2ND_RX_ENABLE))
							fw_dbgf( D_ERR, VT_GREEN "DtuDownLoadData tmpFrame[%d] DtuType[%d] SelfStep[%d] \n" VT_END, tmpFrame, dtu_type, g_Self_DL_Sts[mdl_index].SelfStep);
					}
					else
					{
						if ((tmpFrame !=0)  && (tmpFrame !=0xFFFF))
						{
							g_Self_DL_Sts[mdl_index].SendFrameCnt = tmpFrame;
						}

						DtuSendFrameCnt = g_Self_DL_Sts[mdl_index].SendFrameCnt;
						DtuSendFrameCnt++;
						g_Self_DL_Sts[mdl_index].SendFrameCnt = DtuSendFrameCnt;
						
						DtuTotalFrame = g_Self_DL_Sts[mdl_index].TotalFrame;
						
						if (DtuTotalFrame == DtuSendFrameCnt)
						{
							g_Self_DL_Sts[mdl_index].SelfStep = SELF_DL_DATA_CONFIRM_SEND;
						}
						else
						{
							g_Self_DL_Sts[mdl_index].SelfStep = SELF_DL_DATA_SEND;
						}					
						//g_Self_DL_Sts[nPtr->Index].SetTime = Time1mSec;	
						TimerRegist((TimerDtuSiso_SelfDownload + dtu_type), Time1mSec); 
						if (DebugCheckFunc(DEBUG_3TH_COMPRESS_DOWNLOAD, DEBUG_2ND_RX_ENABLE))
							fw_dbgf( D_ERR, VT_RED "DtuDownLoadData DtuType[%d] tmpFrame[%d] \n" VT_END, dtu_type, tmpFrame);
					}
				}
			}

		break;

		case DownLoadDataConfirm:
			if (g_SysSts->DLSts.RCUZIP_Download[DtuType] == TRUE)
			{
				INT8U mdl_index = 0;
				INT8U dtu_type = 0;

				if (node_packet->node.np_type == NP_ADDON_DIGITAL)
				{
					mdl_index = C_DL_MDL_DTU_SISO;
					dtu_type = DTU_SISO;
				}
				else if (node_packet->node.np_type == NP_IRO_DIGITAL_MIMO)
				{
					mdl_index = C_DL_MDL_DTU_MIMO;
					dtu_type = DTU_MIMO;
				}

				if (mdl_index != 0)
				{
					if(rBody->SubData[0] == ACK)
					{
						if (DebugCheckFunc(DEBUG_3TH_COMPRESS_DOWNLOAD, DEBUG_2ND_RX_ENABLE))
							fw_dbgf( D_INFO, VT_RED"DTU %d Completed to Download [%d/%d]\n" VT_END, dtu_type, g_Self_DL_Sts[mdl_index].DownloadIndex, g_C_DL_DTU_File_List->count);
						g_Self_DL_Sts[mdl_index].DownloadIndex += 1;

						g_Self_DL_Sts[mdl_index].SelfErrCnt = 0;
						g_Self_DL_Sts[mdl_index].SendFrameCnt = 0;

						if (g_Self_DL_Sts[mdl_index].DownloadIndex < g_C_DL_DTU_File_List->count)
						{
							g_Self_DL_Sts[mdl_index].SelfStep = SELF_DL_CMD1_SEND;
						}
						else
						{
							g_Self_DL_Sts[mdl_index].SelfStep = SELF_DL_COMPLETE;
						}

					}
					else
					{
						if (DebugCheckFunc(DEBUG_3TH_COMPRESS_DOWNLOAD, DEBUG_2ND_RX_ENABLE))
							fw_dbgf( D_INFO, VT_RED"DTU %d NACK to Download\n" VT_END, dtu_type);
					}
				}
			}

		break;

		case Module_DownloadCMD:
		case Module_DownloadCMDConfirm:
		case Module_DownLoadData:
		case Module_DownLoadDataConfirm:
		case Module_DownloadCMD_UpdateTime:
		{
			INT8U DownloadSendData[1024] = {0,};

			if (rBody->SubLength >= (1024-3)) return FALSE;
			
			memcpy(DownloadSendData, (INT8U *)&g_SysSts->MdlDNSubID[0], 3);
			memcpy((INT8U *)&DownloadSendData[3], rBody->SubData, rBody->SubLength);

			nPtr->SendNodeType = SetDirection(DIRECTION_DOWNLOAD, nullData, TRUE);

			for ( i = 0; i < 4; i++) nPtr->ip[i] = g_SysSts->SetDirect_DownLoadIp[i];
			RcodeSetFunc(g_SysSts->SetDirect_DownLoadRcode, 0, RESET, nPtr);		// Recv Rsps 
			GenBodyFrame(id0, id1, id2, DownloadSendData, (rBody->SubLength + 3), rBody->Command, nPtr, 0, nPtr->SendNodeType);//NP_GUI);
			if (DebugCheckFunc(node_packet->node.np_type, DEBUG_2ND_RX_ENABLE))
			{
				nPtr->WRCSSend.debug_st = ON;
				//fw_dbgf( D_INFO, "ODU -> Mdl DL  ODU  RSPS[%s] ip[%d.%d.%d.%d] Rcode[0x%X]\n",  Node_type_str(nPtr->SendNodeType),nPtr->ip[0],nPtr->ip[1],nPtr->ip[2],nPtr->ip[3]);
			}
			WRCS_ProDataAckTx(nPtr);

			if (Comm == Module_DownLoadDataConfirm)	//	ODU 다운로드 후 Inventory 정보 갱신
			{
				for ( i = 0; i < NODE_ODU_MAX; i++) g_SysSts->OduSts.InventoryFirstRecvFlag[i] = FALSE;
				//g_SysSts->OduSts.InventoryFirstRecvFlag = FALSE;
				WRCS_DownLoadGiveupTimerRst();	//2015-10-14
				g_SysSts->CFnCCnt = 0;		//Fpga Live Time 30Sec??
			}	

		}
		
		break;
		
		case TcpIpConnectCMD:
		{
			RcodeSetFunc(g_SysSts->SetDirect_TcpRcode, 0, RESET, nPtr);			// Recv Rcode Send
#ifdef NEVER
			if ( (node_packet->node.np_type == NP_SERIAL_DTU) || (node_packet->node.np_type == NP_ADDON_DIGITAL))
			{
				nPtr->SendNodeType = SetDirection(DIRECTION_TCP_SISO, nullData, TRUE);
				for ( i = 0; i < 4; i++) nPtr->ip[i] = g_SysSts->SetDirect_TcpSisoIp[i];
			}
			else if (node_packet->node.np_type == NP_IRO_DIGITAL_MIMO)
			{
				nPtr->SendNodeType = SetDirection(DIRECTION_TCP_MIMO, nullData, TRUE);
				for ( i = 0; i < 4; i++) nPtr->ip[i] = g_SysSts->SetDirect_TcpMimoIp[i];
			}
#endif /* NEVER */
			nPtr->SendNodeType = SetDirection(DIRECTION_TCP, nullData, TRUE);
			for ( i = 0; i < 4; i++) nPtr->ip[i] = g_SysSts->SetDirect_TcpIp[i];


			GenBodyFrame(id0, id1, id2, (INT8U *)rBody->SubData, rBody->SubLength, Comm, nPtr, 0, nPtr->SendNodeType);
			if (DebugCheckFunc(node_packet->node.np_type, DEBUG_2ND_RX_ENABLE)) 
			{
				nPtr->WRCSSend.debug_st = ON;
				fw_dbgf( D_INFO, "ODU -> Tcp  ODU  RSPS[%s] ip[%d.%d.%d.%d] Rcode[0x%X]\n",  Node_type_str(nPtr->SendNodeType),nPtr->ip[0],nPtr->ip[1],nPtr->ip[2],nPtr->ip[3], g_SysSts->SetDirect_TcpRcode);
			}
			WRCS_ProDataAckTx(nPtr);		
			//2016-09-06	nPtr->WRCSSend.debug_st = OFF;			
		}		
		break;

		
		default:
			Ret = FALSE;
		break;
	}

	return Ret;
}

void ODU_Alarm_Status_Update(ST_ODU_ALM *Ptr)
{
	if (g_IRoSts->CdmaUse == _USE)
	{
		if((BitRead(g_IRoSts->RssiFa[0], 6) == DISABLE) && 
  		   (BitRead(g_IRoSts->RssiFa[0], 5) == DISABLE) && 
  		   (BitRead(g_IRoSts->RssiFa[0], 4) == DISABLE) && 
  		   (BitRead(g_IRoSts->RssiFa[0], 3) == DISABLE))
		{
			g_IRoSts->IRoAlm.Pp2sSignalSts = NORMAL;
			g_IRoSts->IRoAlm.LbsLDOff = NORMAL;
		}
		else
		{
			g_IRoSts->IRoAlm.Pp2sSignalSts = g_IRoSts->Pp2sSignalSts;//(Ptr->IRoAlm.Pp2sSignalSts);
			if (g_IRoSts->LBSLDOffReason == 0x02) 	//사용자 제어시는 Normal 처리
			{
				g_IRoSts->IRoAlm.LbsLDOff = NORMAL;
			}
			else g_IRoSts->IRoAlm.LbsLDOff = g_IRoSts->LBSLDOff;//(Ptr->IRoAlm.LbsLDOff);
		}
	}
	else
	{
		g_IRoSts->IRoAlm.LbsLDOff = NORMAL;
		g_IRoSts->IRoAlm.Pp2sSignalSts = NORMAL;
	}

}
void ODU_Status_Update(INT16U AID_Command, INT8U *AID_Value, INT8U Length, INT8U Ctrl, INT8U DtuType, int NodeType)
{
#if 1
	ST_IROStsStr *Sts = g_IRoSts;
	INT8U i = 0;
	INT8U FpgaIp[4] = {0,};
	//g_SysSts->OduSts.Odu_FirstRecive = TRUE;

	//USART1Printf("ODU_Status_Update[%d]\n",Ctrl);

#ifdef NEVER
	fw_dbgf( D_COM_CK, "AID_Command[0x%x] Length[%d] Ctrl[%d] DtuType[%d]\n", AID_Command, Length, Ctrl, DtuType);
	for ( i = 0; i < Length; i++)
	{
		fw_dbgf( D_COM_CK, "AID_Data[0x%x] \n", AID_Value[i]);
	}
	//
#endif /* NEVER */
	
	if (DtuType >= DTU_MAX) return;
	
	switch(AID_Command)
	{
		////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////
		//ID 관련
		////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////
		case Aid_IDSet:
			if (Ctrl)	//Serial
			{
				memcpy((INT8U *)&Sts->IDSet, (INT8U *)AID_Value, 3);
				//2016-01-18
				if (AmhsSubIDValidCheck((ST_SubIDStr *)AID_Value) == TRUE) 										//AMHS
				{
					if ( (g_SysSts->SysSubID.Data[0] == AID_Value[0]) && 			//0xEF : AEMHS Mask
						 (g_SysSts->SysSubID.Data[1] == AID_Value[1]) )
					{
						if (g_SysSts->OduSts.IDSetStep == RCU_ID_SERIAL_SEND)
						{
							g_SysSts->OduSts.IDSetStep = RCU_ID_SERIAL_RECV;
						}
					}
				}

				//USART1Printf("Aid_IDSet [0x%x][0x%x][0x%x]\n",AID_Value[0],AID_Value[1],AID_Value[2]); 
			}
		break;

		case Aid_FpgaFrameID:
		{
			INT8U RecvRoID = 0x00;

			if (Ctrl)	//Serial
			{
				if (DtuType == DTU_SISO)
				{
					memcpy((INT8U *)&Sts->FpgaFrameID[DTU_SISO][0], (INT8U *)AID_Value, 3);
					//if (AutoIDSetFlag)

					if (DebugCheckFunc(DEBUG_3TH_FRAME_ID, DEBUG_2ND_TX_ENABLE))
					{
						fw_dbgf( D_COM_CK, VT_RED "AID_Value[0x%x][0x%x][0x%x]\n" VT_END, AID_Value[0], AID_Value[1], AID_Value[2]);
						fw_dbgf( D_COM_CK, VT_RED "Sys SubID[0x%x][0x%x][0x%x]\n" VT_END, g_SysSts->SysSubID.Data[0], g_SysSts->SysSubID.Data[1], g_SysSts->SysSubID.Data[2]);
					}

					//if (DebugMode[0] && (DebugMode[2] == 22))USART1Printf("[%d]TimerTestCnt [%d]\n",i, TimerTestCnt + i);

					if ((AID_Value[0] == 0xFF) && (AID_Value[1] == 0xFF) && (AID_Value[2] == 0xFF))
					{
						//상위 자동 ID 설정 명령 ODU는 5초 유지 3초정도 유지하면 처리 하면 될듯.
						g_SysSts->OduSts.UpNodeAutoIDSetCnt = TRUE;

						if (g_SysSts->OduSts.UpNodeAutoIDSetCnt)//++ > 2)
						{	
							g_SysSts->OduSts.UpNodeAutoIDSetCnt = 5;
							g_SysSts->OduSts.UpNodeAutoIDSetFlag = TRUE;
							memset((INT8U *)&g_SysSts->OduSts.IpConflictCheckIP[0], 0x00, 4);
						}
						else g_SysSts->OduSts.UpNodeAutoIDSetFlag = FALSE;
					}

					//2016-01-18
					else if ( (AmhsSubIDValidCheck((ST_SubIDStr *)AID_Value) == TRUE) &&
							  ((AID_Value[0] != 0xFF) && (AID_Value[1] != 0xFF) && (AID_Value[2] != 0xFF)) )							//AMHS
					{
						if (DebugCheckFunc(DEBUG_3TH_FRAME_ID, DEBUG_2ND_TX_ENABLE))
						{
							fw_dbgf( D_COM_CK, VT_BLUE "1 AID_Value[0x%x][0x%x][0x%x] UpNodeAutoIDSetFlag[%d]\n" VT_END, AID_Value[0], AID_Value[1], AID_Value[2],g_SysSts->OduSts.UpNodeAutoIDSetFlag);
						}

						if (g_SysSts->OduSts.UpNodeAutoIDSetFlag)//상위에서 자동 설정 명령 내려 오면 RO ID 갱신.
						{
							g_SysSts->OduSts.UpNodeAutoIDSetFlag = FALSE;
							g_SysSts->OduSts.UpNodeAutoIDSetCnt = 0;
							RecvRoID = AID_Value[2] & 0x0F;

							if (DebugCheckFunc(DEBUG_3TH_FRAME_ID, DEBUG_2ND_TX_ENABLE))
							{
								fw_dbgf( D_COM_CK, VT_BLUE "AID_Value[0x%x][0x%x][0x%x]\n" VT_END, AID_Value[0], AID_Value[1], AID_Value[2]);
							}

							//USART1Printf("RecvRoID [0x%x]\n",RecvRoID);
							if (RecvRoID < QRO_MAX)
							{
								//if (AmhsSubIDValidCheck((ST_SubIDStr *)AID_Value) == TRUE)				
								{
									RecvRoID &= 0x47;
									BitSet(RecvRoID, 6);		//0x40;								
									//2016-11-21	RecvRoID |= 0x40;			//AMHS ADD On	//2016-02-26
								}
							
								WriteEEprom(Bp_SysSubID + 2, RecvRoID);
								g_SysSts->SysSubID.Data[2] = RecvRoID;
								g_SysSts->OduSts.UpNodeAutoIDSetFlag = FALSE;
								g_SysSts->OduSts.UpNodeAutoIDSetCnt = 0;
								SubIDToOwnIpMacInformation(&g_SysSts->SysSubID, FALSE);
								EthernetInitSet((INT8U *)&g_SysSts->IPSts.OwnIp.IpAddr[0], (INT8U *)&g_SysSts->IPSts.OwnIp.MacAddr[0]); 
#ifdef NEVER	//2016-01-18
								if (SubIDToUpperNodeIpInformation(&g_SysSts->SysSubID) != FALSE)
								{
									//자기(RO) 바로위 상위 Node IP 갱신.
								}
#endif /* NEVER */
								//memcpy((INT8U *)&Sts->TreeSts.GuiNodeID, (INT8U *)&g_SysSts->SysSubID, 3);
								memcpy((INT8U *)&Sts->iTreeSts.GuiNodeID, (INT8U *)&g_SysSts->SysSubID, 3);

								memcpy((INT8U *)&g_SysSts->OduSts.AutoIDFrameIDSet[0], (INT8U *)&g_SysSts->SysSubID, 3);
								g_SysSts->OduSts.AutoIDFrameIDSetFlag = TRUE;
								g_SysSts->DelaySts.DelayUpNodeCascasdeRecvFlag = FALSE;
								g_SysSts->DelaySts.DelayRoCascasdeRecvFlag = FALSE;
								//2016-02-26	if (((Sts->FpgaFrameID[2] >> 4) & 0x0F) == g_SysSts->SysSubID.Data[2])	//case 1
								if (((Sts->FpgaFrameID[DTU_SISO][2] >> 4) & 0x07) == (g_SysSts->SysSubID.Data[2] & 0x07))	//case 1			//하위 3 Bit Check
								{
										Sts->IDStatus = NORMAL;
								}
								else 	Sts->IDStatus = ALARM;

								g_SysSts->VfdSts.FirstPrintf = 0; //VFD RO ID 갱신.
								
								
							}
							//UpNodeAutoIDSetFlag = FALSE;
							//UpNodeAutoIDSetCnt = 0;
						}
	//2016-01-18					else if (((g_SysSts->SysSubID.Data[0] & 0xEF) != AID_Value[0]) ||//2015-11-13	(((g_SysSts->SysSubID.Data[0] & 0xBF) != AID_Value[0]) ||
						else if ( (g_SysSts->SysSubID.Data[0] != AID_Value[0]) ||
								  (g_SysSts->SysSubID.Data[1] != AID_Value[1]) )// ||
							//(SysSubID.Data[2] != AID_Value[2]))
						{

							if (DebugCheckFunc(DEBUG_3TH_FRAME_ID, DEBUG_2ND_TX_ENABLE))
							{
								fw_dbgf( D_COM_CK, VT_YELLOW "0ODU Check [%d]\n" VT_END, g_SysSts->OduSts.FpgaFrameIDCnt);
							}

							if (g_SysSts->OduSts.FpgaFrameIDCnt++ > 4)
							{
								if (DebugCheckFunc(DEBUG_3TH_FRAME_ID, DEBUG_2ND_TX_ENABLE))
								{
									fw_dbgf( D_COM_CK, VT_YELLOW "AID_Value[0x%x][0x%x][0x%x]\n" VT_END, AID_Value[0], AID_Value[1], AID_Value[2]);
								}
							
								//if (DebugMode[0] && (DebugMode[2] == 1))USART1Printf("Frame ID Change[0x%x][0x%x][0x%x]\n",AID_Value[0],AID_Value[1],AID_Value[2]);
								if (AmhsSubIDValidCheck((ST_SubIDStr *)AID_Value) == TRUE)				
								{
	//2015-11-11								AID_Value[0] |= 0x40;			//ADD On
									memcpy((INT8U *)&g_SysSts->SysSubID.Data[0], (INT8U *)AID_Value, 2);
									WriteEEprom(Bp_SysSubID,	 AID_Value[0]);
									WriteEEprom(Bp_SysSubID + 1, AID_Value[1]);
									g_SysSts->OduSts.QroInitIdSetSetp = QRO_ID_INIT_SET_DEFAULT_IP_SET;
									g_SysSts->OduSts.FpgaFrameIDCnt = 0;
									g_SysSts->DelaySts.DelayUpNodeCascasdeRecvFlag = FALSE;
									g_SysSts->DelaySts.DelayRoCascasdeRecvFlag = FALSE;

									if (DebugCheckFunc(DEBUG_3TH_FRAME_ID, DEBUG_2ND_TX_ENABLE))
										fw_dbgf( D_COM_CK, VT_YELLOW "1ODU Check [%d]\n" VT_END, g_SysSts->OduSts.FpgaFrameIDCnt);
								
								}
								else
								{
									//if (DebugMode[0] && (DebugMode[2] == 1))USART1Printf("Frame ID Error[0x%x][0x%x][0x%x]\n",AID_Value[0],AID_Value[1],AID_Value[2]);
									g_SysSts->OduSts.FpgaFrameIDCnt = 5;

									if (DebugCheckFunc(DEBUG_3TH_FRAME_ID, DEBUG_2ND_TX_ENABLE))
										fw_dbgf( D_COM_CK, VT_YELLOW "2ODU Check [%d]\n" VT_END, g_SysSts->OduSts.FpgaFrameIDCnt);
								}
							}
						}	
						else g_SysSts->OduSts.FpgaFrameIDCnt = 0;

						if (DebugCheckFunc(DEBUG_3TH_FRAME_ID, DEBUG_2ND_TX_ENABLE))
							fw_dbgf( D_COM_CK, VT_YELLOW "FpgaFrameIDCnt[%d]\n" VT_END, g_SysSts->OduSts.FpgaFrameIDCnt);
						
					}
					else
					{
						g_SysSts->OduSts.UpNodeAutoIDSetCnt = 0;
						g_SysSts->OduSts.FpgaFrameIDCnt = 0;
					}
				}
				else if (DtuType == DTU_MIMO)
				{
					memcpy((INT8U *)&Sts->FpgaFrameID[DtuType][0], (INT8U *)&AID_Value[(DtuType*3)], 3);
				}
			}
			else
			{
				if (DtuType == DTU_MIMO)
				{
					memcpy((INT8U *)&Sts->FpgaFrameID[DtuType][0], (INT8U *)&AID_Value[(DtuType*3)], 3);
				}
			}
		}
		break;	
		case Aid_FpgaIP:
			memcpy((INT8U *)&Sts->FpgaIP[DtuType][0], (INT8U *)&AID_Value[(DtuType*4)], 4);
			memcpy((INT8U*)&g_SysSts->IPSts.ODUIp[DtuType].IpAddr[0], (INT8U *)&AID_Value[(DtuType*4)], 4);

			if (GetiRoRcuType() == __MiBOS_IRO_MIMO) 
			{
				memcpy(FpgaIp, (INT8U *)&Sts->FpgaIP[DTU_SISO][0], 3);
				FpgaIp[3] = Sts->FpgaIP[DTU_SISO][3] + 10;

				if(memcmp(FpgaIp, (char *)&Sts->FpgaIP[DTU_SISO][0], 4) != 0)
				{
					memcpy((INT8U *)&Sts->FpgaIP[DTU_MIMO][0], (INT8U *)&Sts->FpgaIP[DTU_SISO][0], 3);
					memcpy((INT8U*)&g_SysSts->IPSts.ODUIp[DTU_MIMO].IpAddr[0], (INT8U *)&Sts->FpgaIP[DTU_SISO][0], 3);

					Sts->FpgaIP[DTU_MIMO][3] = Sts->FpgaIP[DTU_SISO][3] + 10;
					g_SysSts->IPSts.ODUIp[DTU_MIMO].IpAddr[3] = Sts->FpgaIP[DTU_SISO][3] + 10;
				}
			}			
#ifdef NEVER
			if ((GetiRoRcuType() == __MiBOS_IRO_MIMO) && (g_SysSts->OduSts.Odu_FirstRecive[DTU_MIMO] == FALSE))
			{
				memcpy((INT8U *)&Sts->FpgaIP[DTU_MIMO][0], (INT8U *)&Sts->FpgaIP[DTU_SISO][0], 3);
				memcpy((INT8U*)&g_SysSts->IPSts.ODUIp[DTU_MIMO].IpAddr[0], (INT8U *)&Sts->FpgaIP[DTU_SISO][0], 3);

				Sts->FpgaIP[DTU_MIMO][3] = Sts->FpgaIP[DTU_SISO][3] + 10;
				g_SysSts->IPSts.ODUIp[DTU_MIMO].IpAddr[3] = Sts->FpgaIP[DTU_SISO][3] + 10;
			}
#endif /* NEVER */
			
		break;	
		case Aid_FpagMac:
			memcpy((INT8U *)&Sts->FpagMac[DtuType][0], (INT8U *)&AID_Value[(DtuType*6)], 6);
		break;	

		////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////
		//case Aid_RepeaterAlarm:					
		//	ODU_Alarm_Status_Update((ST_ODU_ALM *)&AID_Value[0]); 
		//break;		

		case Aid_DigtalBdVersion:	
				 if (DtuType == DTU_SISO) memcpy((INT8U *)&Sts->DigtalBdVersion[0], (INT8U *)AID_Value, 2);
			else if (DtuType == DTU_MIMO) memcpy((INT8U *)&Sts->ODUVer[0], (INT8U *)AID_Value, 2); 			
		break;
		case Aid_FpgaVersion1st:
				 if (DtuType == DTU_SISO) memcpy((INT8U *)&Sts->FpgaVersion1st[0], (INT8U *)AID_Value, 7);
			else if (DtuType == DTU_MIMO) memcpy((INT8U *)&Sts->FPGAVer[0], (INT8U *)&AID_Value[1], 2);			//0 : 사용 갯수, 1,2 : Version 			
		break;	
		
		case Aid_SwVer_Dtu:
			if (DtuType != DTU_SISO) return;
			memcpy((INT8U *)&Sts->SwVer_Dtu[0], (INT8U *)AID_Value, 3);
			g_SysSts->DtuFwVerRecvFlag[DTU_SISO] = TRUE;	//2021-09-24 : 10-15
		break;	
		case Aid_SwVer_Fpga1:
			if (DtuType != DTU_SISO) return;
			memcpy((INT8U *)&Sts->SwVer_Fpga1[0], (INT8U *)AID_Value, 3);
			g_SysSts->FpgaVerRecvFlag[DTU_SISO] = TRUE;		//2021-09-24 : 10-15
		break;	
		
		case Aid_SwVer_Dtu_M:
			if (DtuType != DTU_MIMO) return;
			memcpy((INT8U *)&Sts->SwVer_Dtu_M[0], (INT8U *)AID_Value, 3);
			g_SysSts->DtuFwVerRecvFlag[DTU_MIMO] = TRUE;	//2021-09-24 : 10-15
		break;	
		case Aid_SwVer_Fpga1_M:
			if (DtuType != DTU_MIMO) return;
			memcpy((INT8U *)&Sts->SwVer_Fpga1_M[0], (INT8U *)AID_Value, 3);
			g_SysSts->FpgaVerRecvFlag[DTU_MIMO] = TRUE;		//2021-09-24 : 10-15
		break;	

		case Aid_LDMod:					
			if (DtuType != DTU_SISO) return;
			Sts->LDMod = AID_Value[0];
		break;		
		case Aid_LDPnaOffset:					
			if (DtuType != DTU_SISO) return;
			Sts->LDPnaOffset = AID_Value[0];
		break;		
		case Aid_LDPnbOffset:					
			if (DtuType != DTU_SISO) return;
			Sts->LDPnbOffset = AID_Value[0];
		break;		
		case Aid_Pp2sSignalSts:					
			if (DtuType != DTU_SISO) return;
			Sts->Pp2sSignalSts = AID_Value[0];
		break;	
		case Aid_LBSLDOff:					
			if (DtuType != DTU_SISO) return;
			Sts->LBSLDOff = AID_Value[0];
		break;	
		case Aid_LBSLDOffReason:					
			if (DtuType != DTU_SISO) return;
			Sts->LBSLDOffReason = AID_Value[0];
#ifdef NEVER
			if (Sts->LBSLDOffReason == 0x02) 	//사용자 제어시는 Normal 처리
			{
				Sts->IRoAlm.LbsLDOff = NORMAL;
			}
#endif /* NEVER */
		break;		
		case Aid_LDEcIo:					
			if (DtuType != DTU_SISO) return;
			Sts->LDEcIo = AID_Value[0];
		break;		

		//case Aid_LBSLDOff:					
		//	Sts->LBSLDOff = AID_Value[0];
		//break;		

		case Aid_MainPathOnOff_2G:
			if (DtuType != DTU_SISO) return;
			Sts->MainPathOnOff_2G = AID_Value[0];
		break;	

		case Aid_SectorModeUse:					
			g_SysSts->OduSts.OduSectorModeUse.Data = AID_Value[0];
			//Sts->SectorModeUse.Data = AID_Value[0];
		break;			
#ifdef NEVER
		case Aid_AddOnSectorModeUse:					
			g_SysSts->OduSts.OduAddOnSectorModeUse.Data = AID_Value[0];
			//Sts->AddOnSectorModeUse.Data = AID_Value[0];
		break;			
#endif /* NEVER */

		case Aid_PD0Pwr:					//0.5 dB Step
			if (DtuType == DTU_SISO)
			{
				Sts->PD0Pwr = AID_Value[0];
			}
		break;		
		case Aid_ExtPD0Pwr:					//0.5 dB Step
			if (DtuType == DTU_SISO)
			{
				Sts->ExtPD0Pwr = AID_Value[0];
			}
		break;	

		case Aid_FwdOutDtuAttn_3G_S: 		
			if (DtuType != DTU_SISO) return;
			Sts->FwdOutDtuAttn_3G_S = AID_Value[0];
		break;
		case Aid_FwdOutDtuAttn_2G: 		
			if (DtuType != DTU_SISO) return;
			Sts->FwdOutDtuAttn_2G = AID_Value[0];
		break;
		case Aid_FwdOutDtuAttn_Lte08_S: 		
			if (DtuType != DTU_SISO) return;
			Sts->FwdOutDtuAttn_Lte08_S = AID_Value[0];
		break;
		
		case Aid_DigitalSleepModeOnOff:	
			//Sts->DigitalSleepModeOnOff = AID_Value[0];
		
			if (AID_Value[0] == ENABLE)
			{
				g_OduCtrl[DTU_SISO].DigitalSleepModeOnOff = DISABLE;
				g_OduCtrl[DTU_SISO].Flag.DigitalSleepModeOnOff = SET;

				if (GetiRoRcuType() == __MiBOS_IRO_MIMO)
				{
					g_OduCtrl[DTU_MIMO].DigitalSleepModeOnOff = DISABLE;
					g_OduCtrl[DTU_MIMO].Flag.DigitalSleepModeOnOff = SET;
				}
			}
		break;		

#if 1	//2016-08-23
		case Aid_Lte08FwdPathSel:					
			g_SysSts->OduSts.Lte08FwdPathSel = AID_Value[0];	//Sts->Lte08FwdPathSel = AID_Value[0];
		break;	
		case Aid_Lte18FwdPathSel:					
			g_SysSts->OduSts.Lte18FwdPathSel = AID_Value[0];	//Sts->Lte18FwdPathSel = AID_Value[0];
		break;	
		case Aid_Lte21FwdPathSel:					
			g_SysSts->OduSts.Lte21FwdPathSel = AID_Value[0];	//Sts->Lte21FwdPathSel = AID_Value[0];
		break;	
		case Aid_Lte26FwdPathSel:					
			g_SysSts->OduSts.Lte26FwdPathSel = AID_Value[0];	//Sts->Lte26FwdPathSel = AID_Value[0];
		break;	
#endif /* NEVER */
		
#ifdef NEVER	//2016-08-03 삭제 	
		case Aid_WcdmaRvsPathSel:					
			Sts->WcdmaRvsPathSel = AID_Value[0];

			if (g_SysSts->OduSts.CurrWcdmaRvsPathSel != AID_Value[0])
			{
//2016-07-21 check?				RvsDigPwrPayloadOffBufferClear(PAYLOAD_3G_S);
				g_SysSts->OduSts.CurrWcdmaRvsPathSel = AID_Value[0];
				BitRst(g_SysSts->OduSts.PayloadOnOff.Data[1], PAYLOAD_3G_S);
				BitRst(g_IRoSts->RvsSpuriousPayloadUse.PayLoadOff.Data[1], PAYLOAD_3G_S);
				
			}
		break;	
#endif /* NEVER */
		
		case Aid_SfpInsertMain:		
			if (DtuType != DTU_SISO) return;
			Sts->SfpInsertMain = AID_Value[0];
			
			if ((Sts->SfpInsertMain & 0xC0) != g_SysSts->OduSts.CurrSfpInsertMain)
			{
				g_SysSts->OduSts.CurrSfpInsertMain = Sts->SfpInsertMain & 0xC0;
				//g_SysSts->OduSts.InventoryFirstRecvFlag = FALSE;	//실장.
				for ( i = 0; i < NODE_ODU_MAX; i++) g_SysSts->OduSts.InventoryFirstRecvFlag[i] = FALSE;
				
			}			
		break;
	
		case Aid_SfpInsertExt0:	
			if (DtuType != DTU_SISO) return;
			Sts->SfpInsertExt0 = AID_Value[0];

			if ((Sts->SfpInsertExt0 & 0xC0) != g_SysSts->OduSts.CurrSfpInsertExt0)
			{
				g_SysSts->OduSts.CurrSfpInsertExt0 = Sts->SfpInsertExt0 & 0xC0 ;
				//g_SysSts->OduSts.InventoryFirstRecvFlag = FALSE;
				for ( i = 0; i < NODE_ODU_MAX; i++) g_SysSts->OduSts.InventoryFirstRecvFlag[i] = FALSE;
			}
		break;

		//2016-07-21
		case Aid_SfpLdWaveLengthInfo:
			if (DtuType != DTU_SISO) return;
			
			memcpy((INT8U *)&Sts->SfpLdWaveLengthInfo[0], (INT8U *)&AID_Value[0], 5);
			memset((INT8U *)&Sts->SfpLdWaveLengthInfo[5], 0xFF, 14);		//UnUse
		
#ifdef NEVER
			if (GetiRoRcuType() == __MiBOS_IRO_MIMO)
			{
				Sts->SfpLdWaveLengthInfo[0] = 4;		// 4 사용
				memset((INT8U *)&Sts->SfpLdWaveLengthInfo[9], 0xFF, 10);		//UnUse
				if (DtuType == DTU_SISO)
				{
					memcpy((INT8U *)&Sts->SfpLdWaveLengthInfo[1], (INT8U *)&AID_Value[1], 4);
				}
				else if (DtuType == DTU_MIMO)
				{
					memcpy((INT8U *)&Sts->SfpLdWaveLengthInfo[5], (INT8U *)&AID_Value[5], 4);	
				}
			}
			else
			{
				Sts->SfpLdWaveLengthInfo[0] = 2;		// 2 사용
				memset((INT8U *)&Sts->SfpLdWaveLengthInfo[5], 0xFF, 14);		//UnUse
				if (DtuType == DTU_SISO)
				{
					memcpy((INT8U *)&Sts->SfpLdWaveLengthInfo[1], (INT8U *)&AID_Value[1], 4);
				}
			}
			//memcpy((INT8U *)&Sts->SfpLdWaveLengthInfo, (INT8U *)AID_Value, 19);
#endif /* NEVER */
		break;

		case Aid_SfpBitRateBr0:
			if (DtuType != DTU_SISO) return;
			Sts->SfpBitRateBr0 = AID_Value[0];
		break;	
		case Aid_SfpBitRateExt0:
			if (DtuType != DTU_SISO) return;
			Sts->SfpBitRateExt0 = AID_Value[0];
		break;	

		case Aid_SpfTempBr0:
			if (DtuType != DTU_SISO) return;
			memcpy((INT8U *)&Sts->SpfTempBr0, (INT8U *)AID_Value, 2);
		break;	
		case Aid_SpfTempExt0:
			if (DtuType != DTU_SISO) return;
			memcpy((INT8U *)&Sts->SpfTempExt0, (INT8U *)AID_Value, 2);
		break;	

		case Aid_FwdOutDtuAttn_Lte26_20M_S: 		
			if (DtuType != DTU_SISO) return;
			Sts->FwdOutDtuAttn_Lte26_20M_S = AID_Value[0];
		break;
		case Aid_FwdOutDtuAttn_Lte26_20M_M: 		
			if (DtuType != DTU_MIMO) return;
			Sts->FwdOutDtuAttn_Lte26_20M_M = AID_Value[0];
		break;
		case Aid_FwdOutDtuAttn_Lte21_S: 		
			if (DtuType != DTU_SISO) return;
			Sts->FwdOutDtuAttn_Lte21_S = AID_Value[0];
		break;
		case Aid_FwdOutDtuAttn_Lte21_M: 		
			if (DtuType != DTU_MIMO) return;
			Sts->FwdOutDtuAttn_Lte21_M = AID_Value[0];
		break;
		case Aid_FwdOutDtuAttn_3G_M: 		
			if (DtuType != DTU_MIMO) return;
			Sts->FwdOutDtuAttn_3G_M = AID_Value[0];
		break;



		case Aid_MhsRoDtuFwDlState:
			if (DtuType != DTU_SISO) return;
			memcpy((INT8U *)&Sts->MhsRoDtuFwDlState[0], (INT8U *)AID_Value, 2);
		break;		
		case Aid_MhsRoDtuFpga1DlState:
			if (DtuType != DTU_SISO) return;
			memcpy((INT8U *)&Sts->MhsRoDtuFpga1DlState[0], (INT8U *)AID_Value, 2);
		break;		
		case Aid_MhsRoDtuFwDlState_M:
			if (DtuType != DTU_MIMO) return;
			memcpy((INT8U *)&Sts->MhsRoDtuFwDlState_M[0], (INT8U *)AID_Value, 2);
		break;		
		case Aid_MhsRoDtuFpga1DlState_M:
			if (DtuType != DTU_MIMO) return;
			memcpy((INT8U *)&Sts->MhsRoDtuFpga1DlState_M[0], (INT8U *)AID_Value, 2);
		break;		
		case Aid_SpfVccBr0:
			if (DtuType != DTU_SISO) return;
			memcpy((INT8U *)&Sts->SpfVccBr0, (INT8U *)AID_Value, 2);
		break;	
		case Aid_SpfVccExt0:
			if (DtuType != DTU_SISO) return;
			memcpy((INT8U *)&Sts->SpfVccExt0, (INT8U *)AID_Value, 2);
		break;	
		case Aid_SpfTxBiasBr0:
			if (DtuType != DTU_SISO) return;
			memcpy((INT8U *)&Sts->SpfTxBiasBr0, (INT8U *)AID_Value, 2);
		break;	
		case Aid_SpfTxBiasExt0:
			if (DtuType != DTU_SISO) return;
			memcpy((INT8U *)&Sts->SpfTxBiasExt0, (INT8U *)AID_Value, 2);
		break;	

		case Aid_FwdOutDtuAttn_Lte26_10M_S: 		
			if (DtuType != DTU_SISO) return;
			Sts->FwdOutDtuAttn_Lte26_10M_S = AID_Value[0];
		break;		
		case Aid_FwdOutDtuAttn_Lte26_10M_M: 		
			if (DtuType != DTU_MIMO) return;
			Sts->FwdOutDtuAttn_Lte26_10M_M = AID_Value[0];
		break;

		case Aid_FwdOutDtuAttn_Lte18_S: 		
			if (DtuType != DTU_SISO) return;
			Sts->FwdOutDtuAttn_Lte18_S = AID_Value[0];
		break;		
		case Aid_FwdOutDtuAttn_Lte18_M: 		
			if (DtuType != DTU_MIMO) return;
			Sts->FwdOutDtuAttn_Lte18_M = AID_Value[0];
		break;

		case Aid_FwdOutDtuAttn_Lte08_M: 		
			if (DtuType != DTU_MIMO) return;
			Sts->FwdOutDtuAttn_Lte08_M = AID_Value[0];
		break;

		case Aid_RvsSpuriousPayloadUse:
		{
			if (DtuType == DTU_SISO)
			{
				Sts->RvsSpuriousPayloadUse.PayLoadOff.Data[0] = AID_Value[0];
			}
			else if (DtuType == DTU_MIMO)
			{
				Sts->RvsSpuriousPayloadUse.PayLoadOff.Data[1] = AID_Value[1];
			}
#ifdef NEVER
			ST_PayLoadOff PayLoadOff;

			PayLoadOff.Data[0] = AID_Value[0];	
			PayLoadOff.Data[1] = AID_Value[1];	

			if (DtuType == DTU_SISO)
			{
				Sts->RvsSpuriousPayloadUse.PayLoadOff._3G_S			= PayLoadOff._3G_S;
				Sts->RvsSpuriousPayloadUse.PayLoadOff._2G			= PayLoadOff._2G;
				Sts->RvsSpuriousPayloadUse.PayLoadOff.Lte08_S 		= PayLoadOff.Lte08_S;
				Sts->RvsSpuriousPayloadUse.PayLoadOff.Lte18_S 		= PayLoadOff.Lte18_S;
				Sts->RvsSpuriousPayloadUse.PayLoadOff.Lte21_S 		= PayLoadOff.Lte21_S;
				Sts->RvsSpuriousPayloadUse.PayLoadOff.Lte26_20M_S 	= PayLoadOff.Lte26_20M_S;
				Sts->RvsSpuriousPayloadUse.PayLoadOff.Lte26_10M_S 	= PayLoadOff.Lte26_10M_S;
			}
			else if (DtuType == DTU_MIMO)
			{
				Sts->RvsSpuriousPayloadUse.PayLoadOff._3G_M			= PayLoadOff._3G_M;
				Sts->RvsSpuriousPayloadUse.PayLoadOff.Lte08_M 		= PayLoadOff.Lte08_M;
				Sts->RvsSpuriousPayloadUse.PayLoadOff.Lte18_M 		= PayLoadOff.Lte18_M;
				Sts->RvsSpuriousPayloadUse.PayLoadOff.Lte21_M 		= PayLoadOff.Lte21_M;
				Sts->RvsSpuriousPayloadUse.PayLoadOff.Lte26_20M_M 	= PayLoadOff.Lte26_20M_M;
				Sts->RvsSpuriousPayloadUse.PayLoadOff.Lte26_10M_M 	= PayLoadOff.Lte26_10M_M;
			}
			//Sts->RvsSpuriousPayloadUse.PayLoadOff.Data[0] = AID_Value[0];
			//Sts->RvsSpuriousPayloadUse.PayLoadOff.Data[1] = AID_Value[1];
#endif /* NEVER */
		}
		break;	
		////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////
		////////// Internal A_ID //////////////////
		////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////
		case Aid_TempCompOnOff:		
			if (DtuType == DTU_SISO)
			{
				for ( i = 0; i <= PAU_LTE26_S_INX; i++) Sts->TempCompOnOff[i] = AID_Value[i];
			}
			else if (DtuType == DTU_MIMO)
			{
				for ( i = PAU_WLTE21_M_INX; i <= PAU_LTE26_M_INX; i++) Sts->TempCompOnOff[i] = AID_Value[i];
			}				
		break;	

		case Aid_ApdDpdVer:									
			memcpy((INT8U *)&Sts->ApdDpdVer[DtuType][0], (INT8U *)&AID_Value[(DtuType*2)], 2);
		break;		

		case Aid_DigPwrVolt:	
		{
			INT16U VoltData = 0;		//2017-03-15 Dtu Volt 
			memcpy((INT8U *)&Sts->DigPwrVolt[DtuType], (INT8U *)&AID_Value[(DtuType*sizeof(ST_DigPwrVolt))], sizeof(ST_DigPwrVolt));

			if (DtuType == DTU_SISO)	//2017-03-15 Dtu
			{
				VoltData = ((Sts->DigPwrVolt[DTU_SISO]._5Dot6V[0] << 8) + Sts->DigPwrVolt[DTU_SISO]._5Dot6V[1]) /10;	//0.01->0.1V	//2017-03-15 Dtu Volt 5.6V ?
				Sts->DtuVolt.Siso[0] = HIBYTE(VoltData);			//2017-03-15 Dtu
				Sts->DtuVolt.Siso[1] = LOBYTE(VoltData);			//2017-03-15 Dtu 
			}
			else //if (DtuType == DTU_MIMO)
			{
				VoltData = ((Sts->DigPwrVolt[DTU_MIMO]._5Dot6V[0] << 8) + Sts->DigPwrVolt[DTU_MIMO]._5Dot6V[1]) /10;	//0.01->0.1V	//2017-03-15 Dtu Volt 5.6V ?
				Sts->DtuVolt.Mimo[0] = HIBYTE(VoltData);			//2017-03-15 Dtu
				Sts->DtuVolt.Mimo[1] = LOBYTE(VoltData);			//2017-03-15 Dtu 
			}
		}
		break;		

		case Aid_TypeMissmatch:		////2017-04-24 TypeMissmatch					
			g_SysSts->OduSts.TypeMissmatch[DtuType].Data = AID_Value[0];	//2017-04-24 TypeMissmatch		


			if (GetiRoRcuType() == __MiBOS_IRO_MIMO)
			{
				if ((g_SysSts->OduSts.TypeMissmatch[DTU_SISO].RoDtuFw == ALARM) ||	
					(g_SysSts->OduSts.TypeMissmatch[DTU_MIMO].RoDtuFw == ALARM) )
				{
					Sts->TypeMissmatch.RoDtuFw = ALARM;
				}
				else
				{
					Sts->TypeMissmatch.RoDtuFw = NORMAL;
				}

				if ((g_SysSts->OduSts.TypeMissmatch[DTU_SISO].RoDtuFpga == ALARM) ||	
					(g_SysSts->OduSts.TypeMissmatch[DTU_MIMO].RoDtuFpga == ALARM) )
				{
					Sts->TypeMissmatch.RoDtuFpga = ALARM;
				}
				else
				{
					Sts->TypeMissmatch.RoDtuFpga = NORMAL;
				}				
			}
			else
			{
				if (g_SysSts->OduSts.TypeMissmatch[DTU_SISO].RoDtuFw == ALARM)		Sts->TypeMissmatch.RoDtuFw = ALARM;
				else																Sts->TypeMissmatch.RoDtuFw = NORMAL;

				if (g_SysSts->OduSts.TypeMissmatch[DTU_SISO].RoDtuFpga == ALARM) 	Sts->TypeMissmatch.RoDtuFpga = ALARM;
				else																Sts->TypeMissmatch.RoDtuFpga = NORMAL;
			}
		break;	

		case Aid_DoorOpenFrontAlarm:	//SISO DTU에서만 받음.										
			if (DtuType != DTU_SISO) return;
			memcpy((INT8U *)&Sts->DoorOpenFrontAlarm[0], AID_Value, 2);
			//Sts->DoorOpenFrontAlarm[DtuType] = AID_Value[DtuType];
		break;	

		case Aid_FrameIdTxSend:
			memcpy((INT8U *)&Sts->FrameIdTxSend[DtuType][0], (INT8U *)&AID_Value[(DtuType*3)], 3);
		break;	
		case Aid_FrameIdRxRecv:
			memcpy((INT8U *)&Sts->FrameIdRxRecv[DtuType][0], (INT8U *)&AID_Value[(DtuType*3)], 3);
		break;	
		case Aid_FrameIdRxSend:
			memcpy((INT8U *)&Sts->FrameIdRxSend[DtuType][0], (INT8U *)&AID_Value[(DtuType*3)], 3);
		break;	
		//case Aid_DtuFanAlm: 		
		//	Sts->DtuFanAlm[DtuType] = AID_Value[DtuType];
		//break;

		case Aid_DtuCpuDutyCycle:									
			Sts->DtuCpuDutyCycle[DtuType] = AID_Value[DtuType];
		break;			

		case Aid_BIPError0Cnt:
		{
			//2016-11-16	if (NodeType != NP_SERIAL_DTU) return;
			if (NodeType != NP_ADDON_DIGITAL) return;
			BipAlarmCheck(BIP_INX_MAIN0, AID_Value);
		}
		break;	

		case Aid_ExtBIPError0Cnt:
		{
			//2016-11-16	if (NodeType != NP_SERIAL_DTU) return;
			if (NodeType != NP_ADDON_DIGITAL) return;
			BipAlarmCheck(BIP_INX_EXT0, AID_Value);
		}
		break;	

		case Aid_ExtBIPError1Cnt:
		{
			if (NodeType != NP_SERIAL_DTU) return;
			//2016-08-26 check? BipAlarmCheck(BIP_INX_EXT1, AID_Value);

			memcpy((INT8U *)&Sts->ExtBIPError1Cnt[0], (INT8U *)&AID_Value[0], 2);
		}
		break;	
		case Aid_ExtBIPError2Cnt:
		{
			if (DtuType != DTU_MIMO) return;
			//2016-08-26 check? BipAlarmCheck(BIP_INX_EXT2, AID_Value);
			memcpy((INT8U *)&Sts->ExtBIPError2Cnt[0], (INT8U *)&AID_Value[0], 2);
		}
		break;	
#ifdef NEVER
		case Aid_TS2ReturnOnOff: 						
			memcpy((INT8U *)&Sts->TS2ReturnOnOff[DtuType], (INT8U *)&AID_Value[(DtuType*3)], 3);
			//Sts->TS2ReturnOnOff[0] = AID_Value[0];
		break;	
#endif /* NEVER */

		case Aid_DPDOnOff_Lte18_S: 				
			if (DtuType != DTU_SISO) return;
			Sts->DPDOnOff_Lte18_S = AID_Value[0];
		break;	
		case Aid_DPDOnOff_Lte18_M: 	
			if (DtuType != DTU_MIMO) return;
			Sts->DPDOnOff_Lte18_M = AID_Value[0];
		break;	
		case Aid_DPDStatus_Lte18_S: 	
			if (DtuType != DTU_SISO) return;
			Sts->DPDStatus_Lte18_S = AID_Value[0];
		break;	
		case Aid_DPDStatus_Lte18_M: 	
			if (DtuType != DTU_MIMO) return;
			Sts->DPDStatus_Lte18_M = AID_Value[0];
		break;	
		case Aid_DPDErrStatus_Lte18_S: 	
			if (DtuType != DTU_SISO) return;
			memcpy((INT8U *)&Sts->DPDErrStatus_Lte18_S[0], (INT8U *)AID_Value, 2);
		break;	
		case Aid_DPDErrStatus_Lte18_M: 		
			if (DtuType != DTU_MIMO) return;
			memcpy((INT8U *)&Sts->DPDErrStatus_Lte18_M[0], (INT8U *)AID_Value, 2);
		break;	
#ifdef NEVER
		case Aid_DigFeedBackPwr_Lte18_S:
			if (DtuType != DTU_SISO) return;
			memcpy((INT8U *)&Sts->DigFeedBackPwr_Lte18_S[0], (INT8U *)AID_Value, 2);
		break;	
		case Aid_DigFeedBackPwr_Lte18_M:
			memcpy((INT8U *)&Sts->DigFeedBackPwr_Lte18_M[0], (INT8U *)AID_Value, 2);
		break;	
#endif /* NEVER */
		
		case Aid_DPDOnOff_Lte21_S: 		
			if (DtuType != DTU_SISO) return;
			Sts->DPDOnOff_Lte21_S = AID_Value[0];
		break;	
		case Aid_DPDOnOff_Lte21_M: 		
			if (DtuType != DTU_MIMO) return;
			Sts->DPDOnOff_Lte21_M = AID_Value[0];
		break;	
		case Aid_DPDOnOff_Lte26_S: 	
			if (DtuType != DTU_SISO) return;
			Sts->DPDOnOff_Lte26_S = AID_Value[0];
		break;	
		case Aid_DPDOnOff_Lte26_M: 	
			if (DtuType != DTU_MIMO) return;
			Sts->DPDOnOff_Lte26_M = AID_Value[0];
		break;	

		case Aid_DPDStatus_Lte21_S: 
			if (DtuType != DTU_SISO) return;
			Sts->DPDStatus_Lte21_S = AID_Value[0];
		break;	
		case Aid_DPDStatus_Lte21_M: 
			if (DtuType != DTU_MIMO) return;
			Sts->DPDStatus_Lte21_M = AID_Value[0];
		break;	
		case Aid_DPDStatus_Lte26_S: 	
			if (DtuType != DTU_SISO) return;
			Sts->DPDStatus_Lte26_S = AID_Value[0];
		break;	
		case Aid_DPDStatus_Lte26_M: 
			if (DtuType != DTU_MIMO) return;
			Sts->DPDStatus_Lte26_M = AID_Value[0];
		break;	
		
		case Aid_DPDErrStatus_Lte21_S: 	
			if (DtuType != DTU_SISO) return;
			memcpy((INT8U *)&Sts->DPDErrStatus_Lte21_S[0], (INT8U *)AID_Value, 2);
		break;	
		case Aid_DPDErrStatus_Lte21_M: 	
			if (DtuType != DTU_MIMO) return;
			memcpy((INT8U *)&Sts->DPDErrStatus_Lte21_M[0], (INT8U *)AID_Value, 2);
		break;	
		case Aid_DPDErrStatus_Lte26_S: 	
			if (DtuType != DTU_SISO) return;
			memcpy((INT8U *)&Sts->DPDErrStatus_Lte26_S[0], (INT8U *)AID_Value, 2);
		break;	
		case Aid_DPDErrStatus_Lte26_M: 		
			if (DtuType != DTU_MIMO) return;
			memcpy((INT8U *)&Sts->DPDErrStatus_Lte26_M[0], (INT8U *)AID_Value, 2);
		break;	

#ifdef NEVER
		case Aid_DigFeedBackPwr_Lte21_S:
			if (DtuType != DTU_SISO) return;
			memcpy((INT8U *)&Sts->DigFeedBackPwr_Lte21_S[0], (INT8U *)AID_Value, 2);
		break;	
		case Aid_DigFeedBackPwr_Lte21_M:
			if (DtuType != DTU_MIMO) return;
			memcpy((INT8U *)&Sts->DigFeedBackPwr_Lte21_M[0], (INT8U *)AID_Value, 2);
		break;	
		case Aid_DigFeedBackPwr_Lte26_S:
			if (DtuType != DTU_SISO) return;
			memcpy((INT8U *)&Sts->DigFeedBackPwr_Lte26_S[0], (INT8U *)AID_Value, 2);
		break;	
		case Aid_DigFeedBackPwr_Lte26_M:
			if (DtuType != DTU_MIMO) return;
			memcpy((INT8U *)&Sts->DigFeedBackPwr_Lte26_M[0], (INT8U *)AID_Value, 2);
		break;	
#endif /* NEVER */

		case Aid_FwdFPGADelaySet_Lte21_S:
			if (DtuType != DTU_SISO) return;
			memcpy((INT8U *)&Sts->FwdFPGADelaySet_Lte21_S[0], (INT8U *)AID_Value, 2);
		break;	
		case Aid_FwdFPGADelaySet_Lte21_M:
			if (DtuType != DTU_MIMO) return;
			memcpy((INT8U *)&Sts->FwdFPGADelaySet_Lte21_M[0], (INT8U *)AID_Value, 2);
		break;	
		case Aid_FwdFPGADelaySet_Lte26_20M_S:
			if (DtuType != DTU_SISO) return;
			memcpy((INT8U *)&Sts->FwdFPGADelaySet_Lte26_20M_S[0], (INT8U *)AID_Value, 2);
			//fw_dbgf( D_TH_CK, VT_CYAN "FwdFPGADelaySet_Lte26_20M_S[%d] \n" VT_END, WORD(Sts->FwdFPGADelaySet_Lte26_20M_S[0], Sts->FwdFPGADelaySet_Lte26_20M_S[1]));
		break;	
		case Aid_FwdFPGADelaySet_Lte26_20M_M:
			if (DtuType != DTU_MIMO) return;
			memcpy((INT8U *)&Sts->FwdFPGADelaySet_Lte26_20M_M[0], (INT8U *)AID_Value, 2);
		break;	

		case Aid_Rvs0FPGADelaySet_Lte21_S:
			if (DtuType != DTU_SISO) return;
			memcpy((INT8U *)&Sts->RvsFPGADelaySet_Lte21_S[0], (INT8U *)AID_Value, 2);
		break;	
		case Aid_Rvs1FPGADelaySet_Lte21_M:
			if (DtuType != DTU_MIMO) return;
			memcpy((INT8U *)&Sts->RvsFPGADelaySet_Lte21_M[0], (INT8U *)AID_Value, 2);
		break;	
		case Aid_Rvs0FPGADelaySet_Lte26_20M_S:
			if (DtuType != DTU_SISO) return;
			memcpy((INT8U *)&Sts->RvsFPGADelaySet_Lte26_20M_S[0], (INT8U *)AID_Value, 2);
		break;	
		case Aid_Rvs1FPGADelaySet_Lte26_20M_M:
			if (DtuType != DTU_MIMO) return;
			memcpy((INT8U *)&Sts->RvsFPGADelaySet_Lte26_20M_M[0], (INT8U *)AID_Value, 2);
		break;	

		case Aid_OptReset:			
			Sts->OptReset[DtuType] = AID_Value[DtuType];
		break;

		case Aid_Opt0Alarm:			
			if (DtuType != DTU_SISO) return;
			Sts->Opt0Alarm.Data = AID_Value[0];
		break;
		case Aid_ExtOpt0Alarm:
			if (DtuType != DTU_SISO) return;
			Sts->ExtOpt0Alarm.Data = AID_Value[0];
		break;	
		case Aid_ExtOpt1Alarm:
			if (DtuType != DTU_SISO) return;
			Sts->ExtOpt1Alarm.Data = AID_Value[0];
		break;	
		case Aid_ExtOpt2Alarm:
			if (DtuType != DTU_MIMO) return;
			Sts->ExtOpt2Alarm.Data = AID_Value[0];
		break;	

#ifdef NEVER
		case Aid_SerdesAlarm:
			memcpy((INT8U *)&Sts->SerdesAlarm, (INT8U *)AID_Value, 3);
		break;	

		case Aid_SfpTemp_5G:
			memcpy((INT8U *)&Sts->SfpTemp_5G, (INT8U *)AID_Value, 6);
		break;	
		case Aid_SfpVcc_5G:
			memcpy((INT8U *)&Sts->SfpVcc_5G, (INT8U *)AID_Value, 6);
		break;	
		case Aid_SfpTxBias_5G:
			memcpy((INT8U *)&Sts->SfpTxBias_5G, (INT8U *)AID_Value, 6);
		break;	

#endif /* NEVER */
		case Aid_SfpTxPwr_5G:
			memcpy((INT8U *)&Sts->SfpTxPwr_5G[DtuType], (INT8U *)&AID_Value[(DtuType*4)], 4);
		break;	
		case Aid_SfpAlarmFlag_5G:
			memcpy((INT8U *)&Sts->SfpAlarmFlag_5G[DtuType], (INT8U *)&AID_Value[(DtuType*4)], 4);
		break;	
		case Aid_SfpWarningFlag_5G:
			memcpy((INT8U *)&Sts->SfpWarningFlag_5G[DtuType], (INT8U *)&AID_Value[(DtuType*4)], 4);
		break;	
		
		case Aid_TempOdu:
			Sts->TempOdu[DtuType] = AID_Value[DtuType];
		break;	

#ifdef NEVER
		case Aid_DigLock_Pll10M:							
			Sts->DigLock_Pll10M[DtuType] = AID_Value[DtuType];
		break;	
		case Aid_DigLock_AD9516:							
			Sts->DigLock_AD9516[DtuType] = AID_Value[DtuType];
		break;	
#endif /* NEVER */
		case Aid_DigLock_FpgaDcmCore:							
			Sts->DigLock_FpgaDcmCore[DtuType] = AID_Value[DtuType];
		break;	
#ifdef NEVER
		case Aid_DigLock_Hmc1063:							
			Sts->DigLock_Hmc1063[DtuType] = AID_Value[DtuType];
		break;	
#endif /* NEVER */
		case Aid_Fwd0DigInPwr:			
			if (DtuType != DTU_SISO) return;
			memcpy((INT8U *)&Sts->Fwd0DigInPwr, AID_Value, sizeof(ST_MhsFwdDigIndex1Byte));
		break;	
		case Aid_Fwd1DigInPwr:							
			if (DtuType != DTU_MIMO) return;
			memcpy((INT8U *)&Sts->Fwd1DigInPwr, AID_Value, sizeof(ST_MhsFwdDigIndex1Byte));
		break;	

		case Aid_CasCadeDelayiRo:			
			if (GetiRoRcuType() == __MiBOS_IRO_MIMO)
			{
				if (DtuType == DTU_SISO) 
				{
					memcpy((INT8U *)&Sts->iRoCascaDelay.Fwd0, (INT8U *)&AID_Value[0], sizeof(ST_iMHS_CAS_DELAY_DATA));
					memcpy((INT8U *)&Sts->iRoCascaDelay.Rvs0, (INT8U *)&AID_Value[20], sizeof(ST_iMHS_CAS_DELAY_DATA));
				}
				else
				{
					memcpy((INT8U *)&Sts->iRoCascaDelay.Fwd1, (INT8U *)&AID_Value[10], sizeof(ST_iMHS_CAS_DELAY_DATA));
					memcpy((INT8U *)&Sts->iRoCascaDelay.Rvs1, (INT8U *)&AID_Value[30], sizeof(ST_iMHS_CAS_DELAY_DATA));
				}
			}
			else //iRO SISO TYPE 
			{
				if (DtuType == DTU_SISO) 
				{
					memcpy((INT8U *)&Sts->iRoCascaDelay, AID_Value, sizeof(ST_RoCascaDelay));
				}
			}
		break;	

		case Aid_Rvs0DtuTempAttn:
			     if (DtuType == DTU_SISO) memcpy((INT8U *)&Sts->Rvs0DtuTempAttn.WLte21_S, (INT8U *)&AID_Value[0], 4);
			else if (DtuType == DTU_MIMO) memcpy((INT8U *)&Sts->Rvs0DtuTempAttn.WLte21_M, (INT8U *)&AID_Value[4], 4);
		break;		

#ifdef NEVER
		case Aid_FwdDigPwr:
			memcpy((INT8U *)&Sts->FwdDigPwr, (INT8U *)AID_Value, 16);	//2016-04-27	12);
		break;		
#endif /* NEVER */

		case Aid_FwdOffsetAttn:
			//memcpy((INT8U *)&Sts->FwdOffsetAttn, (INT8U *)AID_Value, sizeof(ST_HiddenAmpFbIndex1Byte));
			     if (DtuType == DTU_SISO) memcpy((INT8U *)&Sts->FwdOffsetAttn.WLte21_S, (INT8U *)&AID_Value[0], 4);
			else if (DtuType == DTU_MIMO) memcpy((INT8U *)&Sts->FwdOffsetAttn.WLte21_M, (INT8U *)&AID_Value[4], 4);
			
		break;	
		case Aid_FwdDtuTempAttn:
			     if (DtuType == DTU_SISO) memcpy((INT8U *)&Sts->FwdDtuTempAttn.WLte21_S, (INT8U *)&AID_Value[0], 4);
			else if (DtuType == DTU_MIMO) memcpy((INT8U *)&Sts->FwdDtuTempAttn.WLte21_M, (INT8U *)&AID_Value[4], 4);
		break;	

		case Aid_FwdFPGADelaySet_Lte08_S:
			if (DtuType != DTU_SISO) return;
			memcpy((INT8U *)&Sts->FwdFPGADelaySet_Lte08_S[0], (INT8U *)AID_Value, 2);
		break;	
		case Aid_FwdFPGADelaySet_Lte08_M:
			if (DtuType != DTU_MIMO) return;
			memcpy((INT8U *)&Sts->FwdFPGADelaySet_Lte08_M[0], (INT8U *)AID_Value, 2);
		break;	

		case Aid_FwdFPGADelaySet_Lte18_S:
			if (DtuType != DTU_SISO) return;
			memcpy((INT8U *)&Sts->FwdFPGADelaySet_Lte18_S[0], (INT8U *)AID_Value, 2);
		break;	
		case Aid_FwdFPGADelaySet_Lte18_M:
			if (DtuType != DTU_MIMO) return;
			memcpy((INT8U *)&Sts->FwdFPGADelaySet_Lte18_M[0], (INT8U *)AID_Value, 2);
		break;	

		case Aid_RvsFPGADelaySet_Lte08_S:
			if (DtuType != DTU_SISO) return;
			memcpy((INT8U *)&Sts->RvsFPGADelaySet_Lte08_S[0], (INT8U *)AID_Value, 2);
		break;	
		case Aid_RvsFPGADelaySet_Lte08_M:
			if (DtuType != DTU_MIMO) return;
			memcpy((INT8U *)&Sts->RvsFPGADelaySet_Lte08_M[0], (INT8U *)AID_Value, 2);
		break;	

		case Aid_RvsFPGADelaySet_Lte18_S:
			if (DtuType != DTU_SISO) return;
			memcpy((INT8U *)&Sts->RvsFPGADelaySet_Lte18_S[0], (INT8U *)AID_Value, 2);
		break;	
		case Aid_RvsFPGADelaySet_Lte18_M:
			if (DtuType != DTU_MIMO) return;
			memcpy((INT8U *)&Sts->RvsFPGADelaySet_Lte18_M[0], (INT8U *)AID_Value, 2);
		break;	

		case Aid_DigFwdDelayOffset:
				 if (DtuType == DTU_SISO) memcpy((INT8U *)&Sts->DigFwdDelayOffset.WLte21_S[0], (INT8U *)&AID_Value[0], (2*4));
			else if (DtuType == DTU_MIMO) memcpy((INT8U *)&Sts->DigFwdDelayOffset.WLte21_M[0], (INT8U *)&AID_Value[8], (2*4));
		break;		
		case Aid_DigRvs0DelayOffset:
				 if (DtuType == DTU_SISO) memcpy((INT8U *)&Sts->DigRvs0DelayOffset.WLte21_S[0], (INT8U *)&AID_Value[0], (2*4));
			else if (DtuType == DTU_MIMO) memcpy((INT8U *)&Sts->DigRvs0DelayOffset.WLte21_M[0], (INT8U *)&AID_Value[8], (2*4));
		break;	
		case Aid_DigRvs1DelayOffset:
				 if (DtuType == DTU_SISO) memcpy((INT8U *)&Sts->DigRvs1DelayOffset.Lte26_10M_S[0], (INT8U *)&AID_Value[6], 2);
			else if (DtuType == DTU_MIMO) memcpy((INT8U *)&Sts->DigRvs1DelayOffset.Lte26_10M_M[0], (INT8U *)&AID_Value[8], 2);
		break;	

		case Aid_Rvs0DigInPwr:		
			if (DtuType != DTU_SISO) return;
			memcpy((INT8U *)&Sts->Rvs0DigInPwr.Wcdma[0], (INT8U *)AID_Value, 16);
		break;
		case Aid_Rvs1DigInPwr:		
			if (DtuType != DTU_MIMO) return;
			memcpy((INT8U *)&Sts->Rvs1DigInPwr.Wcdma[0], (INT8U *)AID_Value, 16);
		break;
#ifdef NEVER	//2017-06-21	
		case Aid_RemoteType:	
				 if (DtuType == DTU_SISO) 	Sts->RemoteType[RMT_TYPE_DTU_S_INX] = AID_Value[1];
			else if (DtuType == DTU_MIMO)	Sts->RemoteType[RMT_TYPE_DTU_M_INX] = AID_Value[2];
		break;
#endif /* NEVER */

#ifdef NEVER
		case Aid_Lte08FwdPathSel_Dtu:					
			Sts->Lte08FwdPathSel_Dtu = AID_Value[0];
		break;	
		case Aid_Lte18FwdPathSel_Dtu:					
			Sts->Lte18FwdPathSel_Dtu = AID_Value[0];
		break;	
#endif /* NEVER */

		case Aid_CFROnOff_WLte21_S:					
			if (DtuType != DTU_SISO) return;
			Sts->CFROnOff_WLte21_S = AID_Value[0];
		break;	
		case Aid_CFROnOff_WLte21_M:		
			if (DtuType != DTU_MIMO) return;
			Sts->CFROnOff_WLte21_M = AID_Value[0];
		break;	
		case Aid_CFROnOff_Lte26_S:			
			if (DtuType != DTU_SISO) return;
			Sts->CFROnOff_Lte26_S = AID_Value[0];
		break;	
		case Aid_CFROnOff_Lte26_M:
			if (DtuType != DTU_MIMO) return;
			Sts->CFROnOff_Lte26_M = AID_Value[0];
		break;	

		case Aid_CFRThreshold_WLte21_S:	
			if (DtuType != DTU_SISO) return;
			Sts->CFRThreshold_WLte21_S = AID_Value[0];
		break;	
		case Aid_CFRThreshold_WLte21_M:	
			if (DtuType != DTU_MIMO) return;
			Sts->CFRThreshold_WLte21_M = AID_Value[0];
		break;	
		case Aid_CFRThreshold_Lte26_S:	
			if (DtuType != DTU_SISO) return;
			Sts->CFRThreshold_Lte26_S = AID_Value[0];
		break;	
		case Aid_CFRThreshold_Lte26_M:
			if (DtuType != DTU_MIMO) return;
			Sts->CFRThreshold_Lte26_M = AID_Value[0];
		break;	

		case Aid_FwdDigPwr_DPD:	
				 if (DtuType == DTU_SISO) memcpy((INT8U *)&Sts->FwdDigPwr_DPD.WLte21_S[0], (INT8U *)&AID_Value[0], 8);
			else if (DtuType == DTU_MIMO) memcpy((INT8U *)&Sts->FwdDigPwr_DPD.WLte21_M[0], (INT8U *)&AID_Value[8], 8);
		break;
		case Aid_FeedBackPwr_DPD:	
				 if (DtuType == DTU_SISO) memcpy((INT8U *)&Sts->FeedBackPwr_DPD.WLte21_S[0], (INT8U *)&AID_Value[0], 8);
			else if (DtuType == DTU_MIMO) memcpy((INT8U *)&Sts->FeedBackPwr_DPD.WLte21_M[0], (INT8U *)&AID_Value[8], 8);
		break;
		case Aid_Counter_DPD:	
				 if (DtuType == DTU_SISO) memcpy((INT8U *)&Sts->Counter_DPD.WLte21_S[0], (INT8U *)&AID_Value[0], 16);
			else if (DtuType == DTU_MIMO) memcpy((INT8U *)&Sts->Counter_DPD.WLte21_M[0], (INT8U *)&AID_Value[16], 16);
		break;
		case Aid_Counter_DPDReset:
			memcpy((INT8U *)&Sts->Counter_DPDReset[DtuType][0], (INT8U *)&AID_Value[(DtuType*4)], (2*4));
		break;

#ifdef NEVER
		case Aid_DtuPayLoadOff:
				 if (DtuType == DTU_SISO) memcpy((INT8U *)&Sts->DtuPayLoadOff._3G_S, (INT8U *)&AID_Value[0], 6);
			else if (DtuType == DTU_MIMO) memcpy((INT8U *)&Sts->DtuPayLoadOff._3G_M, (INT8U *)&AID_Value[6], 6);
		break;	
#endif /* NEVER */

		case Aid_DelayMeasureRo:
			if (DtuType != DTU_SISO) return;
			memcpy((INT8U *)&Sts->DelayMeasureRo, (INT8U *)&AID_Value[0], 4);
		break;	
		case Aid_AroRingConnect:
			if (DtuType != DTU_SISO) return;
			Sts->AroRingConnect = AID_Value[0];
		break;	

		case Aid_DPDOnOff_Lte08_S: 						
			if (DtuType != DTU_SISO) return;
			Sts->DPDOnOff_Lte08_S = AID_Value[0];
		break;	
		case Aid_DPDOnOff_Lte08_M: 	
			if (DtuType != DTU_MIMO) return;
			Sts->DPDOnOff_Lte08_M = AID_Value[0];
		break;	
		case Aid_DPDStatus_Lte08_S: 						
			if (DtuType != DTU_SISO) return;
			Sts->DPDStatus_Lte08_S = AID_Value[0];
		break;	
		case Aid_DPDStatus_Lte08_M: 						
			if (DtuType != DTU_MIMO) return;
			Sts->DPDStatus_Lte08_M = AID_Value[0];
		break;			
		case Aid_DPDErrStatus_Lte08_S: 						
			if (DtuType != DTU_SISO) return;
			memcpy((INT8U *)&Sts->DPDErrStatus_Lte08_S[0], (INT8U *)AID_Value, 2);
		break;	
		case Aid_DPDErrStatus_Lte08_M: 						
			if (DtuType != DTU_MIMO) return;
			memcpy((INT8U *)&Sts->DPDErrStatus_Lte08_M[0], (INT8U *)AID_Value, 2);
		break;	
#ifdef NEVER
		case Aid_DigFeedBackPwr_Lte08_S:
			if (DtuType != DTU_SISO) return;
			memcpy((INT8U *)&Sts->DigFeedBackPwr_Lte08_S[0], (INT8U *)AID_Value, 2);
		break;	
		case Aid_DigFeedBackPwr_Lte08_M:
			if (DtuType != DTU_MIMO) return;
			memcpy((INT8U *)&Sts->DigFeedBackPwr_Lte08_M[0], (INT8U *)AID_Value, 2);
		break;		
#endif /* NEVER */

		case Aid_CFROnOff_Lte08_S:							
			if (DtuType != DTU_SISO) return;
			Sts->CFROnOff_Lte08_S = AID_Value[0];
		break;	
		case Aid_CFROnOff_Lte08_M:							
			if (DtuType != DTU_MIMO) return;
			Sts->CFROnOff_Lte08_M = AID_Value[0];
		break;	

		case Aid_CFROnOff_Lte18_S:							
			if (DtuType != DTU_SISO) return;
			Sts->CFROnOff_Lte18_S = AID_Value[0];
		break;	
		case Aid_CFROnOff_Lte18_M:							
			if (DtuType != DTU_MIMO) return;
			Sts->CFROnOff_Lte18_M = AID_Value[0];
		break;
		case Aid_CFRThreshold_Lte08_S:							
			if (DtuType != DTU_SISO) return;
			Sts->CFRThreshold_Lte08_S = AID_Value[0];
		break;	
		case Aid_CFRThreshold_Lte08_M:							
			if (DtuType != DTU_MIMO) return;
			Sts->CFRThreshold_Lte08_M = AID_Value[0];
		break;	
		case Aid_CFRThreshold_Lte18_S:							
			if (DtuType != DTU_SISO) return;
			Sts->CFRThreshold_Lte18_S = AID_Value[0];
		break;	
		case Aid_CFRThreshold_Lte18_M:							
			if (DtuType != DTU_MIMO) return;
			Sts->CFRThreshold_Lte18_M = AID_Value[0];
		break;	
		
		case Aid_TestPatternOnOff:									
			     if (DtuType == DTU_SISO) memcpy((INT8U *)&Sts->TestPatternOnOff[0], (INT8U *)&AID_Value[0], 4);
			else if (DtuType == DTU_MIMO) memcpy((INT8U *)&Sts->TestPatternOnOff[4], (INT8U *)&AID_Value[4], 4);
		break;		
		
		case Aid_TestPatternLoadingSts:									
			     if (DtuType == DTU_SISO) Sts->TestPatternLoadingSts[DTU_SISO] = AID_Value[0];
			else if (DtuType == DTU_MIMO) Sts->TestPatternLoadingSts[DTU_MIMO] = AID_Value[1];
		break;		
		
		case Aid_TestPatternMode:									
			     if (DtuType == DTU_SISO) Sts->TestPatternMode[DTU_SISO] = AID_Value[0];
			else if (DtuType == DTU_MIMO) Sts->TestPatternMode[DTU_MIMO] = AID_Value[1];
		break;		

		case Aid_DigFeedBackPwr:		
			     if (DtuType == DTU_SISO) memcpy((INT8U *)&Sts->DigFeedBackPwr.WLte21_S[0], (INT8U *)&AID_Value[0], (2*4));
			else if (DtuType == DTU_MIMO) memcpy((INT8U *)&Sts->DigFeedBackPwr.WLte21_M[0], (INT8U *)&AID_Value[8], (2*4));
		break;
		case Aid_DigRvs0Attn:		
			     if (DtuType == DTU_SISO) memcpy((INT8U *)&Sts->DigRvs0Attn.WLte21_S, (INT8U *)&AID_Value[0], 4);
			else if (DtuType == DTU_MIMO) memcpy((INT8U *)&Sts->DigRvs0Attn.WLte21_M, (INT8U *)&AID_Value[4], 4);
		break;

		case Aid_FwdFPGADelaySet_Lte26_10M_S:
			if (DtuType != DTU_SISO) return;
			memcpy((INT8U *)&Sts->FwdFPGADelaySet_Lte26_10M_S[0], (INT8U *)AID_Value, 2);
		break;
		case Aid_FwdFPGADelaySet_Lte26_10M_M:
			if (DtuType != DTU_MIMO) return;
			memcpy((INT8U *)&Sts->FwdFPGADelaySet_Lte26_10M_M[0], (INT8U *)AID_Value, 2);
		break;
		case Aid_Rvs0FPGADelaySet_Lte26_10M_S:
			if (DtuType != DTU_SISO) return;
			memcpy((INT8U *)&Sts->RvsFPGADelaySet_Lte26_10M_S[0], (INT8U *)AID_Value, 2);
		break;
		case Aid_Rvs1FPGADelaySet_Lte26_10M_M:
			if (DtuType != DTU_MIMO) return;
			memcpy((INT8U *)&Sts->RvsFPGADelaySet_Lte26_10M_M[0], (INT8U *)AID_Value, 2);
		break;

		case Aid_PauInsert:		
			     if (DtuType == DTU_SISO) memcpy((INT8U *)&Sts->PauInsert.WLte21_S, (INT8U *)&AID_Value[0], 4);
			else if (DtuType == DTU_MIMO) memcpy((INT8U *)&Sts->PauInsert.WLte21_M, (INT8U *)&AID_Value[4], 4);

			if (GetiRoRcuType() == __MiBOS_IRO_SISO)	//2025 pncr 25-12-03
			{
				if (Sts->PauInsert.WLte21_S == INSERT) 		Sts->AmpInsert.Lte21_S = _USE;
				else									  	Sts->AmpInsert.Lte21_S = _UNUSE;
				
				if (Sts->PauInsert.Lte18_S == INSERT) 		Sts->AmpInsert.Lte18_S = _USE;
				else									  	Sts->AmpInsert.Lte18_S = _UNUSE;
				
				if (Sts->PauInsert._2G_Lte08_S == INSERT) 	Sts->AmpInsert.Lte08_S = _USE;
				else									  	Sts->AmpInsert.Lte08_S = _UNUSE;
				
				if (Sts->PauInsert.Lte26_20M_S == INSERT) 	Sts->AmpInsert.Lte26_S = _USE;
				else									  	Sts->AmpInsert.Lte26_S = _UNUSE;

				//MIMO
				Sts->AmpInsert.Lte21_M = _UNUSE;
				Sts->AmpInsert.Lte18_M = _UNUSE;
				Sts->AmpInsert.Lte08_M = _UNUSE;
				Sts->AmpInsert.Lte26_M = _UNUSE;
				
			}
			else	//MIMO
			{
				if (Sts->PauInsert.WLte21_S == INSERT) 		Sts->AmpInsert.Lte21_S = _USE;
				else									  	Sts->AmpInsert.Lte21_S = _UNUSE;
				
				if (Sts->PauInsert.WLte21_M == INSERT) 		Sts->AmpInsert.Lte21_M = _USE;
				else									  	Sts->AmpInsert.Lte21_M = _UNUSE;

				if (Sts->PauInsert.Lte18_S == INSERT) 		Sts->AmpInsert.Lte18_S = _USE;
				else									  	Sts->AmpInsert.Lte18_S = _UNUSE;
				
				if (Sts->PauInsert.Lte18_M == INSERT) 		Sts->AmpInsert.Lte18_M = _USE;
				else									  	Sts->AmpInsert.Lte18_M = _UNUSE;

				if (Sts->PauInsert._2G_Lte08_S == INSERT) 	Sts->AmpInsert.Lte08_S = _USE;
				else									  	Sts->AmpInsert.Lte08_S = _UNUSE;
				
				if (Sts->PauInsert.Lte08_M == INSERT) 		Sts->AmpInsert.Lte08_M = _USE;
				else									  	Sts->AmpInsert.Lte08_M = _UNUSE;

				if (Sts->PauInsert.Lte26_20M_S == INSERT) 	Sts->AmpInsert.Lte26_S = _USE;
				else									  	Sts->AmpInsert.Lte26_S = _UNUSE;
				
				if (Sts->PauInsert.Lte26_20M_M == INSERT) 	Sts->AmpInsert.Lte26_M = _USE;
				else									  	Sts->AmpInsert.Lte26_M = _UNUSE;
			}
		break;

		case Aid_DownloadStateDTU:							
			Sts->DownloadDTU.State[DtuType]= AID_Value[DtuType];
		break;	
		case Aid_DownloadProgressDTU:			
			if (DtuType == DTU_SISO) 
			{
				Sts->DownloadDTU.Progress_CPU[DTU_SISO] = AID_Value[0];
				Sts->DownloadDTU.Progress_FPGA[DTU_SISO] = AID_Value[1];
			}
			else if (DtuType == DTU_MIMO)
			{
				Sts->DownloadDTU.Progress_CPU[DTU_MIMO] = AID_Value[2];
				Sts->DownloadDTU.Progress_FPGA[DTU_MIMO] = AID_Value[3];
			}			
		break;	

		case Aid_PsuReset:		
			//memcpy((INT8U *)&Sts->Rvs1DigInPwr, (INT8U *)AID_Value, 4);
			if (DebugCheckFunc(DEBUG_3TH_PSU_RESET, DEBUG_2ND_TX_ENABLE)) 
			{
				fw_dbgf(D_COM_CK, VT_RED "Aid_PsuReset Ctrl[%d] AID_Value[0x%x]\n" VT_END, Ctrl, AID_Value[0]);
			}				
						
			if (Ctrl)/// && (!WRCS_DownLoadGiveupTimerSet(C_DL_TOTAL_MDL_INX_RETURN))))	//Serial		//다운로드 중에는 아님.
			{
				if (AID_Value[0] == 1)		//PSU RESET 요청
				{
					if (g_SysSts->OduSts.QroPsuResetOduSendFlag == FALSE)
					{
						WriteEEprom(ResetCaseBp, PowerCtrlReset);
					}
					
					g_SysSts->OduSts.QroPsuResetOduSendFlag = TRUE;		//2Sec
/*					
					QroPsuResetCnt++;

					if (QroPsuResetCnt > 2)		//1Sec
					{
						QroPsuResetFlag = TRUE;

						if (QroPsuResetCnt > 6 )
						{
							QroPsuResetCnt = 10;
						}
					}
*/					
				}
				//else QroPsuResetCnt = 0;

#if 0
				if ((DebugMode[0]) && (DebugMode[2] == 12))
				{
					USART1Printf("PSU RESET Val[%d]\n", AID_Value[0]);
					USART1Printf("PSU RESET Cnt[%d]\n",QroPsuResetCnt);
				}
#endif
			}
			
		break;

#if 1	//2018-05-29 2018 PNCR		//2017-11-29
		case Aid_HardClippingCnt:
			if (DtuType == DTU_SISO) 
			{
				if (Sts->SwVer_Fpga1[0] < 0x12)		//2019-11-15
				{
					memset((INT8U *)&Sts->HardClippingCnt.WLte21_S[0], 0x00, 8);
				}
				else
				{
					memcpy((INT8U *)&Sts->HardClippingCnt.WLte21_S[0], (INT8U *)&AID_Value[0], 8);
				}	
			}
			else if (DtuType == DTU_MIMO) 
			{
				if (Sts->SwVer_Fpga1_M[0] < 0x12)		//2019-11-15
				{
					memset((INT8U *)&Sts->HardClippingCnt.WLte21_M[0], 0x00, 8);
				}
				else
				{
					memcpy((INT8U *)&Sts->HardClippingCnt.WLte21_M[0], (INT8U *)&AID_Value[8], 8);
				}			
			}
		
//2019-11-15			     if (DtuType == DTU_SISO) memcpy((INT8U *)&Sts->HardClippingCnt.WLte21_S[0], (INT8U *)&AID_Value[0], 8);
//2019-11-15			else if (DtuType == DTU_MIMO) memcpy((INT8U *)&Sts->HardClippingCnt.WLte21_M[0], (INT8U *)&AID_Value[8], 8);
		break;	
		case Aid_HardClippingLvl:
			     if (DtuType == DTU_SISO) memcpy((INT8U *)&Sts->HardClippingLvl[0], (INT8U *)&AID_Value[0], 4);
			else if (DtuType == DTU_MIMO) memcpy((INT8U *)&Sts->HardClippingLvl[4], (INT8U *)&AID_Value[4], 4);
		break;			
		case Aid_LofCnt:
			if (DtuType != DTU_SISO) return;		
			if (Sts->SwVer_Fpga1[0] < 0x12)		//2019-11-15
			{
				memset((INT8U *)&Sts->LofCnt, 0x00, 2);
			}
			else
			{
				memcpy((INT8U *)&Sts->LofCnt, (INT8U *)AID_Value, 2);
			}				
		break;	
		
		case Aid_LofCnt_M:
			if (DtuType != DTU_MIMO) return;		
			
			if (Sts->SwVer_Fpga1_M[0] < 0x12)		//2019-11-15
			{
				memset((INT8U *)&Sts->LofCnt_M, 0x00, 2);
			}
			else
			{
				memcpy((INT8U *)&Sts->LofCnt_M, (INT8U *)AID_Value, 2);
			}	
		break;	
#endif /* NEVER */

		
#ifdef NEVER
		case Aid_FAAlocation_3G:							
			Sts->FAAlocation_3G = AID_Value[0];
		break;	
#endif /* NEVER */

		//case Aid_DownloadStateCtrlDTU:							
		//	Sts->DownloadDTU.Ctrl = AID_Value[0];
		//break;	


		
	
#if 0
		case Aid_ExtFwdDelayOffset_dig:		
			memcpy((INT8U *)&Sts->ExtFwdDelayOffset_dig, (INT8U *)AID_Value, 14);
		break;

		case Aid_ExtRvs0DelayOffset_dig:		
			memcpy((INT8U *)&Sts->ExtRvs0DelayOffset_dig, (INT8U *)AID_Value, 10);
		break;
		case Aid_ExtRvs1DelayOffset_dig:		
			memcpy((INT8U *)&Sts->ExtRvs1DelayOffset_dig, (INT8U *)AID_Value, 10);
		break;
#endif


#if 0
		case Aid_FpgaDebug:		
			memcpy((INT8U *)&Sts->FpgaDebug, (INT8U *)AID_Value, 255);
		break;
		case Aid_DigDebug:		
			memcpy((INT8U *)&Sts->DigDebug, (INT8U *)AID_Value, 30);
		break;
#endif


		case Aid_FA_3G:		
			memcpy((INT8U *)&g_SysSts->OduSts.FA_3G[0], (INT8U *)AID_Value, 4);
		break;



#if 0
		case Aid_PayLoadOff:
		{
			INT8U Data = 0x00;
			
			Sts->PayLoadOff.Data = AID_Value[0];

			Data = AID_Value[0];

			Sts->RvsSpuriousPayloadUse.PayLoadOff.Data[2] = Data;
		}
		break;	
#endif




#ifdef NEVER



		case Aid_SectorSchRoLte08:  
			if (g_SysSts->SlimApply != TRUE)	//2016-05-24
			{
				memcpy((INT8U *)&Sts->SectorSchRoLte08, (INT8U *)AID_Value, 2);
				Sts->SectorSchLte08.Mode[0].NowBranchSectorMode = Sts->SectorSchRoLte08.Mode.BranchSectorMode;
			}
		break;	
		case Aid_SectorSchRoLte18:
			if (g_SysSts->SlimApply != TRUE)	//2016-05-24
			{
				memcpy((INT8U *)&Sts->SectorSchRoLte18, (INT8U *)AID_Value, 2);
				Sts->SectorSchLte18.Mode[0].NowBranchSectorMode = Sts->SectorSchRoLte18.Mode.BranchSectorMode;
			}
		break;	

		case Aid_SectorSchRoLte21:
			if (g_SysSts->SlimApply != TRUE)	//2016-05-24
			{
				memcpy((INT8U *)&Sts->SectorSchRoLte21, (INT8U *)AID_Value, 2);
				Sts->SectorSchLte21.Mode[0].NowBranchSectorMode = Sts->SectorSchRoLte21.Mode.BranchSectorMode;
			}
		break;	
		case Aid_SectorSchRoLte4th:
			if (g_SysSts->SlimApply != TRUE)	//2016-05-24
			{
				memcpy((INT8U *)&Sts->SectorSchRoLte4th, (INT8U *)AID_Value, 2);
				Sts->SectorSchLte4th.Mode[0].NowBranchSectorMode = Sts->SectorSchRoLte4th.Mode.BranchSectorMode;
			}
		break;	

#endif /* NEVER */

#ifdef NEVER





		case Aid_RmtCasAro_Mhs_In:
			memcpy((INT8U *)&Sts->RmtCasAro_Mhs_In, (INT8U *)AID_Value, (sizeof(ST_MHS_DELAY_DATA)*PATH_TYPE_MAX));
		break;	
		case Aid_RmtCasAro_Qro_Mhs_In:
			memcpy((INT8U *)&Sts->RmtCasAro_Qro_Mhs_In, (INT8U *)AID_Value, (sizeof(ST_MHS_DELAY_DATA)*PATH_TYPE_MAX));
		break;	

		case Aid_RmtCasAro_AMhs_In:
			memcpy((INT8U *)&Sts->RmtCasAro_AMhs_In, (INT8U *)AID_Value, (sizeof(ST_AMHS_DELAY_DATA)*PATH_TYPE_MAX));
		break;	
		case Aid_RmtCasAro_Qro_AMhs_In:
			memcpy((INT8U *)&Sts->RmtCasAro_Qro_AMhs_In, (INT8U *)AID_Value, (sizeof(ST_AMHS_DELAY_DATA)*PATH_TYPE_MAX));
		break;	


		case Aid_CasOffsetAro_Mhs_In:
			memcpy((INT8U *)&Sts->RmtCasOffsetAro_Mhs_In, (INT8U *)AID_Value, (sizeof(ST_MHS_CAS_DELAY_DATA)*PATH_TYPE_MAX));
		break;	
		case Aid_CasOffsetAro_Qro_Mhs_In:
			memcpy((INT8U *)&Sts->RmtCasOffsetAro_Qro_Mhs_In, (INT8U *)AID_Value, (sizeof(ST_MHS_CAS_DELAY_DATA)*PATH_TYPE_MAX));
		break;	

		case Aid_CasOffsetAro_AMhs_In:
			memcpy((INT8U *)&Sts->RmtCasOffsetAro_AMhs_In, (INT8U *)AID_Value, (sizeof(ST_AMHS_CAS_DELAY_DATA)*PATH_TYPE_MAX));
		break;	
		case Aid_CasOffsetAro_Qro_AMhs_In:
			memcpy((INT8U *)&Sts->RmtCasOffsetAro_Qro_AMhs_In, (INT8U *)AID_Value, (sizeof(ST_AMHS_CAS_DELAY_DATA)*PATH_TYPE_MAX));
		break;	


		case Aid_LoopBackTest:
			memcpy((INT8U *)&Sts->LoopBackTest, (INT8U *)AID_Value, 2);
		break;	

		case Aid_LoopBackErrCnt:
			memcpy((INT8U *)&Sts->LoopBackErrCnt, (INT8U *)AID_Value, 2);
		break;	

		//2016-05-24


	
#endif /* NEVER */
		//
		default:
		break;
	}

	//OSSemPost(ODUCommSem);
#endif
}


void OduReset(void)
{
#ifdef NEVER	//2016-07-20
	ExpioBitSet(ODU_RESET);
	ExpioBitRst(ODU_RESET);
	sys_sleep(1000L);
	//USART1Printf("ODU RESET\n");
	ExpioBitSet(ODU_RESET);
#endif /* NEVER */
}


void ODUQMROStsSend(INT8U *dptr, ST_ProtocolPtr *nPtr)
{
	INT16U rlen = 0;
	INT8U Data = 2;		//PSU Reset Rsps Rcu RESET 준비 완료;
	INT8U RptType[2] = {0x02, 0x83};
	ST_IROStsStr *Sts = g_IRoSts;

	rlen += GenAidData(Aid_BandSelect_Lte08, 	(INT8U *)&dptr[rlen], (INT8U *)&(Sts->BandSelect_Lte08), 			1);	
	rlen += GenAidData(Aid_BandSelect_Lte18, 	(INT8U *)&dptr[rlen], (INT8U *)&(Sts->BandSelect_Lte18), 			1);	
	rlen += GenAidData(Aid_BandSelect_Lte21, 	(INT8U *)&dptr[rlen], (INT8U *)&(Sts->BandSelect_Lte21), 			1);	
	rlen += GenAidData(Aid_BandSelect_Lte26, 	(INT8U *)&dptr[rlen], (INT8U *)&(Sts->BandSelect_Lte26), 			1);	

	rlen += GenAidData(Aid_CdmaUse, 			(INT8U *)&dptr[rlen], (INT8U *)&(Sts->CdmaUse), 					1);
	rlen += GenAidData(Aid_WcdmaUse, 			(INT8U *)&dptr[rlen], (INT8U *)&(Sts->WcdmaUse), 					1);
	rlen += GenAidData(Aid_Lte08SisoUse, 		(INT8U *)&dptr[rlen], (INT8U *)&(Sts->Lte08SisoUse), 				1);
	rlen += GenAidData(Aid_Lte08MimoUse, 		(INT8U *)&dptr[rlen], (INT8U *)&(Sts->Lte08MimoUse), 				1);
	rlen += GenAidData(Aid_Lte18SisoUse, 		(INT8U *)&dptr[rlen], (INT8U *)&(Sts->Lte18SisoUse), 				1);
	rlen += GenAidData(Aid_Lte18MimoUse, 		(INT8U *)&dptr[rlen], (INT8U *)&(Sts->Lte18MimoUse), 				1);
	rlen += GenAidData(Aid_Lte21SisoUse, 		(INT8U *)&dptr[rlen], (INT8U *)&(Sts->Lte21SisoUse), 				1);
	rlen += GenAidData(Aid_Lte21MimoUse, 		(INT8U *)&dptr[rlen], (INT8U *)&(Sts->Lte21MimoUse), 				1);
	rlen += GenAidData(Aid_Lte26SisoUse, 		(INT8U *)&dptr[rlen], (INT8U *)&(Sts->Lte26SisoUse), 				1);
	rlen += GenAidData(Aid_Lte26MimoUse, 		(INT8U *)&dptr[rlen], (INT8U *)&(Sts->Lte26MimoUse), 				1);

	rlen += GenAidData(Aid_FA_3G, 				(INT8U *)&dptr[rlen], (INT8U *)&(Sts->FA_3G[0]), 					4);
	rlen += GenAidData(Aid_FA_2G, 				(INT8U *)&dptr[rlen], (INT8U *)&(Sts->FA_2G[0]), 					6);
	rlen += GenAidData(Aid_RssiFa, 				(INT8U *)&dptr[rlen], (INT8U *)&(Sts->RssiFa[0]), 					3);
	rlen += GenAidData(Aid_CdmaFAPwr,			(INT8U *)&dptr[rlen], (INT8U *)&(Sts->CdmaFAPwr),					8);

	rlen += GenAidData(Aid_Manufacture, 		(INT8U *)&dptr[rlen], (INT8U *)&(g_UpNodeSts->Manufacture), 		1);

	rlen += GenAidData(Aid_RemoteType, 			(INT8U *)&dptr[rlen], (INT8U *)&(Sts->RemoteType),					1);	//2017-06-21	[RMT_TYPE_RCU_INX]),	3); 

	rlen += GenAidData(Aid_Lte08FwdPathSel,		(INT8U *)&dptr[rlen], (INT8U *)&(Sts->Lte08FwdPathSel),				1);
	rlen += GenAidData(Aid_Lte18FwdPathSel,		(INT8U *)&dptr[rlen], (INT8U *)&(Sts->Lte18FwdPathSel),				1);
	rlen += GenAidData(Aid_Lte21FwdPathSel,		(INT8U *)&dptr[rlen], (INT8U *)&(Sts->Lte21FwdPathSel),				1);
	rlen += GenAidData(Aid_Lte26FwdPathSel,		(INT8U *)&dptr[rlen], (INT8U *)&(Sts->Lte26FwdPathSel),				1);


	if (g_SysSts->OduSts.QroPsuResetOduSendFlag)rlen += GenAidData(Aid_PsuReset,	(INT8U *)&dptr[rlen], &Data,	1); 
#if 0


	if (QroPsuResetOduSendFlag)rlen += GenAidData(Aid_PsuReset,	(INT8U *)&dptr[rlen], &Data,	1); 
#endif
	rlen += GenAidData(Aid_DownloadStateCtrlDTU,		(INT8U *)&dptr[rlen], (INT8U *)&(Sts->DownloadDTU.Ctrl),		1); 

//	rlen += GenAidData(Aid_PayLoadOff,			(INT8U *)&dptr[rlen], (INT8U *)&(g_SysSts->OduSts.PayloadOnOff.Data),	1); 
	rlen += GenAidData(Aid_RvsSpuriousPayloadUse,		(INT8U *)&dptr[rlen], (INT8U *)&(g_SysSts->OduSts.PayloadOnOff.Data[0]),	2); 

	if ( (Sts->RepeaterType[0] == 0x02) && (Sts->RepeaterType[1] == 0x9E) )	//2022-03-14 skts park && (Sts->SwVer_Dtu[0] < 21) )	//giro	//2022-03-11
	{
		rlen += GenAidData(Aid_RepeaterType, 			(INT8U *)&dptr[rlen], RptType,	2); 	//IRO SISO
	}
	else
	{
		rlen += GenAidData(Aid_RepeaterType, 			(INT8U *)&dptr[rlen], (INT8U *)&(Sts->RepeaterType[0]),	2); 	//2017-04-24 TypeMissmatch
	}
	

	GenBodyFrame(g_SysSts->SysSubID.Data[0], g_SysSts->SysSubID.Data[1], g_SysSts->SysSubID.Data[2], (INT8U *)dptr, rlen, StatusQue, nPtr, 0, nPtr->SendNodeType);
	//nPtr->WRCSSend.debug_st = ON;
	WRCS_ProDataAckTx(nPtr);
	//nPtr->WRCSSend.debug_st = OFF;
}


INT8U ODUCommCtrlSendCheck(INT8U CommType, INT8U *dptr, ST_ProtocolPtr *nPtr)
{
	INT8U ret = FALSE;
	INT16U rlen = 0;
	INT8U ResetVal = 0x01;	//Reset
	INT8U DtuType = DTU_SISO;
//	INT8U i = 0;
	NODE_PACKET_TYPE SendNodePacket = NP_SERIAL_DTU;
//	ST_IROStsStr *Sts = g_IRoSts;
	
	//
	
#ifdef NEVER	//2016-07-21, Command
	if (g_OduCtrl->Flag.OptReset)
	{
		g_SysSts->OduSts.Odu_FirstRecive = FALSE;
		g_OduCtrl->Flag.OptReset = FALSE;
		OduReset();
	}
#endif /* NEVER */

	switch(CommType)
	{
		case COMM_SERIAL:
			SendNodePacket = NP_SERIAL_DTU;
			DtuType = DTU_SISO;
		break;
		case COMM_EHTERNET:
			SendNodePacket = NP_ADDON_DIGITAL;
			DtuType = DTU_SISO;
		break;
		case COMM_EHTERNET_MIMO:
			SendNodePacket = NP_IRO_DIGITAL_MIMO;
			DtuType = DTU_MIMO;
		break;	
		default:
			fw_dbgf( D_PRO_CK, VT_RED "CommType Error\n" VT_END, CommType);
		return FALSE;

	}

	nPtr->SendNodeType = SendNodePacket;

	//fw_dbgf( D_PRO_CK, VT_BLUE "OduSerLinkFail[%d],DigtalBDLinkFail[%d]\n" VT_END,g_SysSts->OduSts.OduSerLinkFail, Sts->AddOnRoAlm.DigtalBDLinkFail);
	//LinkFail
#ifdef NEVER	//2016-07-21
	if (Sts->IRoAlm.DigtalBDLinkFail)
	{
		if (DebugCheckFunc(SendNodePacket, DEBUG_2ND_TX_ENABLE))
		{
			fw_dbgf( D_PRO_CK, VT_BLUE "1 DigtalBDLinkFail[%d] return\n" VT_END, Sts->IRoAlm.DigtalBDLinkFail);
		}
		return FALSE;

	}
#endif /* NEVER */
	
	if (g_SysSts->OduSts.OduLinkFail[CommType])
	{
		if (DebugCheckFunc(SendNodePacket, DEBUG_2ND_TX_ENABLE))
		{
			fw_dbgf( D_PRO_CK, VT_BLUE "CommType[%d] OduLinkFail[%d] return\n" VT_END, CommType, g_SysSts->OduSts.OduLinkFail[CommType]);
		}		
		return FALSE;
	}

#if 1
	if (g_SysSts->OduSts.QroInitIdSetSetp != QRO_ID_INIT_SET_END)		//ID 설정 완료 후 제어 
	{
			if (DebugCheckFunc(SendNodePacket, DEBUG_2ND_TX_ENABLE)) fw_dbgf( D_TH_CK, VT_RED "QroInitIdSetSetp [%d]\n" VT_END, g_SysSts->OduSts.QroInitIdSetSetp);
		return FALSE;
	}
#endif /* NEVER */

	//fw_dbgf( D_PRO_CK, VT_BLUE "Odu_FirstRecive[%d]\n" VT_END,g_SysSts->OduSts.Odu_FirstRecive);
	
	if (g_SysSts->OduSts.Odu_FirstRecive[DtuType])
	{
		if(g_OduCtrl[DtuType].Flag.FwApply)
		{
			GenBodyFrame(g_SysSts->SysSubID.Data[0], g_SysSts->SysSubID.Data[1], g_SysSts->SysSubID.Data[2], (INT8U *)&g_OduCtrl[DtuType].FwApply[0], 2, FwUpdateQue, nPtr, 0, SendNodePacket);	
			if (DebugCheckFunc(SendNodePacket, DEBUG_2ND_TX_ENABLE)) nPtr->WRCSSend.debug_st = ON;
			WRCS_ProDataAckTx(nPtr);
			//2016-09-06	nPtr->WRCSSend.debug_st = OFF;

			g_OduCtrl[DtuType].Flag.FwApply = RESET;
			return TRUE;
		}


#if 1
		//0//////////////////////////////////////////////////////////////
		if (g_OduCtrl[DtuType].Flag.OptReset)
		{
			g_SysSts->OduSts.Odu_FirstRecive[DtuType] = FALSE;
			//g_OduCtrl[DtuType].Flag.OptReset = FALSE;
			if(g_OduCtrl[DtuType].Flag.OptReset) 		rlen += GenAidData(Aid_OptReset, 						(INT8U *)&dptr[rlen], (INT8U *)&(g_OduCtrl[DtuType].OptReset[0]), 					2);
		}
		if(g_OduCtrl[DtuType].Flag.SectorModeUse) 			rlen += GenAidData(Aid_SectorModeUse, 				(INT8U *)&dptr[rlen], (INT8U *)&(g_OduCtrl[DtuType].SectorModeUse.Data), 			1);
		if(g_OduCtrl[DtuType].Flag.AddOnSectorModeUse)		rlen += GenAidData(Aid_AddOnSectorModeUse, 			(INT8U *)&dptr[rlen], (INT8U *)&(g_OduCtrl[DtuType].AddOnSectorModeUse.Data), 		1);
		if(g_OduCtrl[DtuType].Flag.DigitalSleepModeOnOff)	rlen += GenAidData(Aid_DigitalSleepModeOnOff, 		(INT8U *)&dptr[rlen], (INT8U *)&(g_OduCtrl[DtuType].DigitalSleepModeOnOff), 		1);

		if(g_OduCtrl[DtuType].Flag.DelayOffsetSet_Lte21)	rlen += GenAidData(Aid_DelayOffsetSet_Lte21, 		(INT8U *)&dptr[rlen], (INT8U *)&(g_OduCtrl[DtuType].DelayOffsetSet_Lte21), 			1);
		if(g_OduCtrl[DtuType].Flag.DelayOffsetSet_Lte26)	rlen += GenAidData(Aid_DelayOffsetSet_Lte26, 		(INT8U *)&dptr[rlen], (INT8U *)&(g_OduCtrl[DtuType].DelayOffsetSet_Lte26), 			1);
		if(g_OduCtrl[DtuType].Flag.Lte21FwdPathSel)			rlen += GenAidData(Aid_Lte21FwdPathSel, 			(INT8U *)&dptr[rlen], (INT8U *)&(g_OduCtrl[DtuType].Lte21FwdPathSel), 				1);
		if(g_OduCtrl[DtuType].Flag.Lte26FwdPathSel)			rlen += GenAidData(Aid_Lte26FwdPathSel, 			(INT8U *)&dptr[rlen], (INT8U *)&(g_OduCtrl[DtuType].Lte26FwdPathSel), 				1);
		//1//////////////////////////////////////////////////////////////
		if(g_OduCtrl[DtuType].Flag.DPDOnOff_Lte21_S)		rlen += GenAidData(Aid_DPDOnOff_Lte21_S, 			(INT8U *)&dptr[rlen], (INT8U *)&(g_OduCtrl[DtuType].DPDOnOff_Lte21_S), 				1);
		if(g_OduCtrl[DtuType].Flag.DPDOnOff_Lte21_M)		rlen += GenAidData(Aid_DPDOnOff_Lte21_M, 			(INT8U *)&dptr[rlen], (INT8U *)&(g_OduCtrl[DtuType].DPDOnOff_Lte21_M), 				1);
		if(g_OduCtrl[DtuType].Flag.DPDOnOff_Lte26_S)		rlen += GenAidData(Aid_DPDOnOff_Lte26_S, 			(INT8U *)&dptr[rlen], (INT8U *)&(g_OduCtrl[DtuType].DPDOnOff_Lte26_S), 				1);
		if(g_OduCtrl[DtuType].Flag.DPDOnOff_Lte26_M)		rlen += GenAidData(Aid_DPDOnOff_Lte26_M, 			(INT8U *)&dptr[rlen], (INT8U *)&(g_OduCtrl[DtuType].DPDOnOff_Lte26_M), 				1);
		
		if(g_OduCtrl[DtuType].Flag.FwdFPGADelaySet_Lte21_S)		rlen += GenAidData(Aid_FwdFPGADelaySet_Lte21_S, 	(INT8U *)&dptr[rlen], (INT8U *)&(g_OduCtrl[DtuType].FwdFPGADelaySet_Lte21_S[0]), 		2);
		if(g_OduCtrl[DtuType].Flag.FwdFPGADelaySet_Lte21_M)		rlen += GenAidData(Aid_FwdFPGADelaySet_Lte21_M, 	(INT8U *)&dptr[rlen], (INT8U *)&(g_OduCtrl[DtuType].FwdFPGADelaySet_Lte21_M[0]), 		2);
		if(g_OduCtrl[DtuType].Flag.FwdFPGADelaySet_Lte26_20M_S)	rlen += GenAidData(Aid_FwdFPGADelaySet_Lte26_20M_S, (INT8U *)&dptr[rlen], (INT8U *)&(g_OduCtrl[DtuType].FwdFPGADelaySet_Lte26_20M_S[0]), 	2);
		if(g_OduCtrl[DtuType].Flag.FwdFPGADelaySet_Lte26_20M_M)	rlen += GenAidData(Aid_FwdFPGADelaySet_Lte26_20M_M, (INT8U *)&dptr[rlen], (INT8U *)&(g_OduCtrl[DtuType].FwdFPGADelaySet_Lte26_20M_M[0]), 	2);
		//2//////////////////////////////////////////////////////////////
		if(g_OduCtrl[DtuType].Flag.RvsFPGADelaySet_Lte21_S)		rlen += GenAidData(Aid_Rvs0FPGADelaySet_Lte21_S, 	(INT8U *)&dptr[rlen], (INT8U *)&(g_OduCtrl[DtuType].RvsFPGADelaySet_Lte21_S[0]), 	2);
		if(g_OduCtrl[DtuType].Flag.RvsFPGADelaySet_Lte21_M)		rlen += GenAidData(Aid_Rvs1FPGADelaySet_Lte21_M, 	(INT8U *)&dptr[rlen], (INT8U *)&(g_OduCtrl[DtuType].RvsFPGADelaySet_Lte21_M[0]), 	2);
		if(g_OduCtrl[DtuType].Flag.RvsFPGADelaySet_Lte26_20M_S)	rlen += GenAidData(Aid_Rvs0FPGADelaySet_Lte26_20M_S,(INT8U *)&dptr[rlen], (INT8U *)&(g_OduCtrl[DtuType].RvsFPGADelaySet_Lte26_20M_S[0]), 	2);
		if(g_OduCtrl[DtuType].Flag.RvsFPGADelaySet_Lte26_20M_M)	rlen += GenAidData(Aid_Rvs1FPGADelaySet_Lte26_20M_M,(INT8U *)&dptr[rlen], (INT8U *)&(g_OduCtrl[DtuType].RvsFPGADelaySet_Lte26_20M_M[0]), 	2);

		if(g_OduCtrl[DtuType].Flag.DigFwdDelayOffset)			rlen += GenAidData(Aid_DigFwdDelayOffset, 			(INT8U *)&dptr[rlen], (INT8U *)&(g_OduCtrl[DtuType].DigFwdDelayOffset), 		   16);	//2016-05-24	12);
		if(g_OduCtrl[DtuType].Flag.DigRvs0DelayOffset)			rlen += GenAidData(Aid_DigRvs0DelayOffset, 			(INT8U *)&dptr[rlen], (INT8U *)&(g_OduCtrl[DtuType].DigRvs0DelayOffset), 		   16);
		if(g_OduCtrl[DtuType].Flag.DigRvs1DelayOffset)			rlen += GenAidData(Aid_DigRvs1DelayOffset, 			(INT8U *)&dptr[rlen], (INT8U *)&(g_OduCtrl[DtuType].DigRvs1DelayOffset), 		   12);		//2016-05-24
		if(g_OduCtrl[DtuType].Flag.TestPatternOnOff)			rlen += GenAidData(Aid_TestPatternOnOff, 			(INT8U *)&dptr[rlen], (INT8U *)&(g_OduCtrl[DtuType].TestPatternOnOff[0]), 		  	8);		
		//3//////////////////////////////////////////////////////////////
		if(g_OduCtrl[DtuType].Flag.CFROnOff_WLte21_S)			rlen += GenAidData(Aid_CFROnOff_WLte21_S, 			(INT8U *)&dptr[rlen], (INT8U *)&(g_OduCtrl[DtuType].CFROnOff_WLte21_S), 			1);
		if(g_OduCtrl[DtuType].Flag.CFROnOff_WLte21_M)			rlen += GenAidData(Aid_CFROnOff_WLte21_M, 			(INT8U *)&dptr[rlen], (INT8U *)&(g_OduCtrl[DtuType].CFROnOff_WLte21_M), 			1);
		if(g_OduCtrl[DtuType].Flag.CFROnOff_Lte26_S)			rlen += GenAidData(Aid_CFROnOff_Lte26_S, 			(INT8U *)&dptr[rlen], (INT8U *)&(g_OduCtrl[DtuType].CFROnOff_Lte26_S), 				1);
		if(g_OduCtrl[DtuType].Flag.CFROnOff_Lte26_M)			rlen += GenAidData(Aid_CFROnOff_Lte26_M, 			(INT8U *)&dptr[rlen], (INT8U *)&(g_OduCtrl[DtuType].CFROnOff_Lte26_M), 				1);

		if(g_OduCtrl[DtuType].Flag.CFRThreshold_WLte21_S)		rlen += GenAidData(Aid_CFRThreshold_WLte21_S, 		(INT8U *)&dptr[rlen], (INT8U *)&(g_OduCtrl[DtuType].CFRThreshold_WLte21_S), 		1);
		if(g_OduCtrl[DtuType].Flag.CFRThreshold_WLte21_M)		rlen += GenAidData(Aid_CFRThreshold_WLte21_M, 		(INT8U *)&dptr[rlen], (INT8U *)&(g_OduCtrl[DtuType].CFRThreshold_WLte21_M), 		1);
		if(g_OduCtrl[DtuType].Flag.CFRThreshold_Lte26_S)		rlen += GenAidData(Aid_CFRThreshold_Lte26_S, 		(INT8U *)&dptr[rlen], (INT8U *)&(g_OduCtrl[DtuType].CFRThreshold_Lte26_S), 			1);
		if(g_OduCtrl[DtuType].Flag.CFRThreshold_Lte26_M)		rlen += GenAidData(Aid_CFRThreshold_Lte26_M, 		(INT8U *)&dptr[rlen], (INT8U *)&(g_OduCtrl[DtuType].CFRThreshold_Lte26_M), 			1);
		//4//////////////////////////////////////////////////////////////
		if(g_OduCtrl[DtuType].Flag.DPDReset_Lte21_S)			rlen += GenAidData(Aid_DPDReset_Lte21_S, 			(INT8U *)&dptr[rlen], (INT8U *)&(g_OduCtrl[DtuType].DPDReset_Lte21_S), 				1);
		if(g_OduCtrl[DtuType].Flag.DPDReset_Lte21_M)			rlen += GenAidData(Aid_DPDReset_Lte21_M, 			(INT8U *)&dptr[rlen], (INT8U *)&(g_OduCtrl[DtuType].DPDReset_Lte21_M), 				1);
		if(g_OduCtrl[DtuType].Flag.DPDReset_Lte26_S)			rlen += GenAidData(Aid_DPDReset_Lte26_S, 			(INT8U *)&dptr[rlen], (INT8U *)&(g_OduCtrl[DtuType].DPDReset_Lte26_S), 				1);
		if(g_OduCtrl[DtuType].Flag.DPDReset_Lte26_M)			rlen += GenAidData(Aid_DPDReset_Lte26_M, 			(INT8U *)&dptr[rlen], (INT8U *)&(g_OduCtrl[DtuType].DPDReset_Lte26_M), 				1);
			
		if(g_OduCtrl[DtuType].Flag.L2Reset)						rlen += GenAidData(Aid_L2Reset, 					(INT8U *)&dptr[rlen], &ResetVal, 													1);
		if(g_OduCtrl[DtuType].Flag.FwdOffsetAttn)				rlen += GenAidData(Aid_FwdOffsetAttn, 				(INT8U *)&dptr[rlen], (INT8U *)&(g_OduCtrl[DtuType].FwdOffsetAttn), 				sizeof(ST_HiddenAmpFbIndex1Byte));
		if(g_OduCtrl[DtuType].Flag.FAAlocation_3G)				rlen += GenAidData(Aid_FAAlocation_3G, 				(INT8U *)&dptr[rlen], (INT8U *)&(g_OduCtrl[DtuType].FAAlocation_3G), 				1);
		if(g_OduCtrl[DtuType].Flag.DigRvs0Attn)					rlen += GenAidData(Aid_DigRvs0Attn, 				(INT8U *)&dptr[rlen], (INT8U *)&(g_OduCtrl[DtuType].DigRvs0Attn), 					sizeof(ST_HiddenAmpIndex1Byte));
		//5//////////////////////////////////////////////////////////////
		if(g_OduCtrl[DtuType].Flag.FwdOutDtuAttn_Lte26_20M_S)	rlen += GenAidData(Aid_FwdOutDtuAttn_Lte26_20M_S, 	(INT8U *)&dptr[rlen], (INT8U *)&(g_OduCtrl[DtuType].FwdOutDtuAttn_Lte26_20M_S), 	1);
		if(g_OduCtrl[DtuType].Flag.FwdOutDtuAttn_Lte26_20M_M)	rlen += GenAidData(Aid_FwdOutDtuAttn_Lte26_20M_M, 	(INT8U *)&dptr[rlen], (INT8U *)&(g_OduCtrl[DtuType].FwdOutDtuAttn_Lte26_20M_M), 	1);
		if(g_OduCtrl[DtuType].Flag.FwdOutDtuAttn_Lte21_S)		rlen += GenAidData(Aid_FwdOutDtuAttn_Lte21_S, 		(INT8U *)&dptr[rlen], (INT8U *)&(g_OduCtrl[DtuType].FwdOutDtuAttn_Lte21_S), 		1);
		if(g_OduCtrl[DtuType].Flag.FwdOutDtuAttn_Lte21_M)		rlen += GenAidData(Aid_FwdOutDtuAttn_Lte21_M, 		(INT8U *)&dptr[rlen], (INT8U *)&(g_OduCtrl[DtuType].FwdOutDtuAttn_Lte21_M), 		1);

		if(g_OduCtrl[DtuType].Flag.FwdOutDtuAttn_Lte18_S)		rlen += GenAidData(Aid_FwdOutDtuAttn_Lte18_S, 		(INT8U *)&dptr[rlen], (INT8U *)&(g_OduCtrl[DtuType].FwdOutDtuAttn_Lte18_S), 		1);
		if(g_OduCtrl[DtuType].Flag.FwdOutDtuAttn_Lte18_M)		rlen += GenAidData(Aid_FwdOutDtuAttn_Lte18_M, 		(INT8U *)&dptr[rlen], (INT8U *)&(g_OduCtrl[DtuType].FwdOutDtuAttn_Lte18_M), 		1);
		if(g_OduCtrl[DtuType].Flag.TS2ReturnOnOff)				rlen += GenAidData(Aid_TS2ReturnOnOff, 				(INT8U *)&dptr[rlen], (INT8U *)&(g_OduCtrl[DtuType].TS2ReturnOnOff), 				3);
		//6//////////////////////////////////////////////////////////////
		if(g_OduCtrl[DtuType].Flag.BandSelect_Lte21)			rlen += GenAidData(Aid_BandSelect_Lte21, 			(INT8U *)&dptr[rlen], (INT8U *)&(g_OduCtrl[DtuType].BandSelect_Lte21), 				1);
		if(g_OduCtrl[DtuType].Flag.BandSelect_Lte26)			rlen += GenAidData(Aid_BandSelect_Lte26, 			(INT8U *)&dptr[rlen], (INT8U *)&(g_OduCtrl[DtuType].BandSelect_Lte26), 				1);
		if(g_OduCtrl[DtuType].Flag.FwdOutDtuAttn_3G_M)			rlen += GenAidData(Aid_FwdOutDtuAttn_3G_M, 			(INT8U *)&dptr[rlen], (INT8U *)&(g_OduCtrl[DtuType].FwdOutDtuAttn_3G_M), 			1);
		if(g_OduCtrl[DtuType].Flag.FwdOutDtuAttn_3G_S)			rlen += GenAidData(Aid_FwdOutDtuAttn_3G_S, 			(INT8U *)&dptr[rlen], (INT8U *)&(g_OduCtrl[DtuType].FwdOutDtuAttn_3G_S), 			1);

		if(g_OduCtrl[DtuType].Flag.TempCompOnOff)				rlen += GenAidData(Aid_TempCompOnOff, 				(INT8U *)&dptr[rlen], (INT8U *)&(g_OduCtrl[DtuType].TempCompOnOff[0]), 				8);
		if(g_OduCtrl[DtuType].Flag.DpdCoreReset)				rlen += GenAidData(Aid_DpdCoreReset, 				(INT8U *)&dptr[rlen], (INT8U *)&(g_OduCtrl[DtuType].DpdCoreReset), 					1);
//2016-08-03 삭제 			if(g_OduCtrl[DtuType].Flag.WcdmaRvsPathSel)				rlen += GenAidData(Aid_WcdmaRvsPathSel, 			(INT8U *)&dptr[rlen], (INT8U *)&(g_OduCtrl[DtuType].WcdmaRvsPathSel), 				1);
		//7//////////////////////////////////////////////////////////////
		if(g_OduCtrl[DtuType].Flag.LDMod)						rlen += GenAidData(Aid_LDMod, 						(INT8U *)&dptr[rlen], (INT8U *)&(g_OduCtrl[DtuType].LDMod), 						1);
		if(g_OduCtrl[DtuType].Flag.LDPnaOffset)					rlen += GenAidData(Aid_LDPnaOffset, 				(INT8U *)&dptr[rlen], (INT8U *)&(g_OduCtrl[DtuType].LDPnaOffset), 					1);
		if(g_OduCtrl[DtuType].Flag.LDPnbOffset)					rlen += GenAidData(Aid_LDPnbOffset, 				(INT8U *)&dptr[rlen], (INT8U *)&(g_OduCtrl[DtuType].LDPnbOffset), 					1);
		if(g_OduCtrl[DtuType].Flag.LDEcIo)						rlen += GenAidData(Aid_LDEcIo, 						(INT8U *)&dptr[rlen], (INT8U *)&(g_OduCtrl[DtuType].LDEcIo), 						1);

		if(g_OduCtrl[DtuType].Flag.MainPathOnOff_2G)			rlen += GenAidData(Aid_MainPathOnOff_2G, 			(INT8U *)&dptr[rlen], (INT8U *)&(g_OduCtrl[DtuType].MainPathOnOff_2G), 				1);
		if(g_OduCtrl[DtuType].Flag.Lte08FwdPathSel)				rlen += GenAidData(Aid_Lte08FwdPathSel, 			(INT8U *)&dptr[rlen], (INT8U *)&(g_OduCtrl[DtuType].Lte08FwdPathSel), 				1);
		if(g_OduCtrl[DtuType].Flag.Lte18FwdPathSel)				rlen += GenAidData(Aid_Lte18FwdPathSel, 			(INT8U *)&dptr[rlen], (INT8U *)&(g_OduCtrl[DtuType].Lte18FwdPathSel), 				1);
		//8//////////////////////////////////////////////////////////////
		if(g_OduCtrl[DtuType].Flag.FA_2G)						rlen += GenAidData(Aid_FA_2G, 						(INT8U *)&dptr[rlen], (INT8U *)&(g_OduCtrl[DtuType].FA_2G[0]), 						6);
		if(g_OduCtrl[DtuType].Flag.FA_3G)						rlen += GenAidData(Aid_FA_3G, 						(INT8U *)&dptr[rlen], (INT8U *)&(g_OduCtrl[DtuType].FA_3G[0]), 						4);
		if(g_OduCtrl[DtuType].Flag.BandSelect_Lte08)			rlen += GenAidData(Aid_BandSelect_Lte08, 			(INT8U *)&dptr[rlen], (INT8U *)&(g_OduCtrl[DtuType].BandSelect_Lte08), 				1);
		if(g_OduCtrl[DtuType].Flag.BandSelect_Lte18)			rlen += GenAidData(Aid_BandSelect_Lte18, 			(INT8U *)&dptr[rlen], (INT8U *)&(g_OduCtrl[DtuType].BandSelect_Lte18), 				1);

		if(g_OduCtrl[DtuType].Flag.FwdOutDtuAttn_Lte26_10M_S)	rlen += GenAidData(Aid_FwdOutDtuAttn_Lte26_10M_S, 	(INT8U *)&dptr[rlen], (INT8U *)&(g_OduCtrl[DtuType].FwdOutDtuAttn_Lte26_10M_S), 	1);
		if(g_OduCtrl[DtuType].Flag.FwdOutDtuAttn_Lte26_10M_M)	rlen += GenAidData(Aid_FwdOutDtuAttn_Lte26_10M_M, 	(INT8U *)&dptr[rlen], (INT8U *)&(g_OduCtrl[DtuType].FwdOutDtuAttn_Lte26_10M_M), 	1);
		if(g_OduCtrl[DtuType].Flag.FwdOutDtuAttn_2G			)	rlen += GenAidData(Aid_FwdOutDtuAttn_2G			, 	(INT8U *)&dptr[rlen], (INT8U *)&(g_OduCtrl[DtuType].FwdOutDtuAttn_2G		 ), 	1);
		if(g_OduCtrl[DtuType].Flag.FwdOutDtuAttn_Lte08_S	)	rlen += GenAidData(Aid_FwdOutDtuAttn_Lte08_S	, 	(INT8U *)&dptr[rlen], (INT8U *)&(g_OduCtrl[DtuType].FwdOutDtuAttn_Lte08_S	 ), 	1);
		//9//////////////////////////////////////////////////////////////
		if(g_OduCtrl[DtuType].Flag.CFRThreshold_Lte08_S)		rlen += GenAidData(Aid_CFRThreshold_Lte08_S, 		(INT8U *)&dptr[rlen], (INT8U *)&(g_OduCtrl[DtuType].CFRThreshold_Lte08_S), 			1);
		if(g_OduCtrl[DtuType].Flag.CFRThreshold_Lte08_M)		rlen += GenAidData(Aid_CFRThreshold_Lte08_M, 		(INT8U *)&dptr[rlen], (INT8U *)&(g_OduCtrl[DtuType].CFRThreshold_Lte08_M), 			1);
		if(g_OduCtrl[DtuType].Flag.CFRThreshold_Lte18_S)		rlen += GenAidData(Aid_CFRThreshold_Lte18_S, 		(INT8U *)&dptr[rlen], (INT8U *)&(g_OduCtrl[DtuType].CFRThreshold_Lte18_S), 			1);
		if(g_OduCtrl[DtuType].Flag.CFRThreshold_Lte18_M)		rlen += GenAidData(Aid_CFRThreshold_Lte18_M, 		(INT8U *)&dptr[rlen], (INT8U *)&(g_OduCtrl[DtuType].CFRThreshold_Lte18_M), 			1);

		if(g_OduCtrl[DtuType].Flag.FwdFPGADelaySet_Lte26_10M_S	)	rlen += GenAidData(Aid_FwdFPGADelaySet_Lte26_10M_S , (INT8U *)&dptr[rlen], (INT8U *)&(g_OduCtrl[DtuType].FwdFPGADelaySet_Lte26_10M_S[0]), 	2);
		if(g_OduCtrl[DtuType].Flag.FwdFPGADelaySet_Lte26_10M_M	)	rlen += GenAidData(Aid_FwdFPGADelaySet_Lte26_10M_M , (INT8U *)&dptr[rlen], (INT8U *)&(g_OduCtrl[DtuType].FwdFPGADelaySet_Lte26_10M_M[0]), 	2);
		if(g_OduCtrl[DtuType].Flag.RvsFPGADelaySet_Lte26_10M_S)	rlen += GenAidData(Aid_Rvs0FPGADelaySet_Lte26_10M_S, 	(INT8U *)&dptr[rlen], (INT8U *)&(g_OduCtrl[DtuType].RvsFPGADelaySet_Lte26_10M_S[0]), 	2);
		if(g_OduCtrl[DtuType].Flag.RvsFPGADelaySet_Lte26_10M_M)	rlen += GenAidData(Aid_Rvs1FPGADelaySet_Lte26_10M_M, 	(INT8U *)&dptr[rlen], (INT8U *)&(g_OduCtrl[DtuType].RvsFPGADelaySet_Lte26_10M_M[0]), 	2);
		//10//////////////////////////////////////////////////////////////
		if(g_OduCtrl[DtuType].Flag.DPDOnOff_Lte18_S)			rlen += GenAidData(Aid_DPDOnOff_Lte18_S, 			(INT8U *)&dptr[rlen], (INT8U *)&(g_OduCtrl[DtuType].DPDOnOff_Lte18_S), 				1);
		if(g_OduCtrl[DtuType].Flag.DPDReset_Lte18_S)			rlen += GenAidData(Aid_DPDReset_Lte18_S, 			(INT8U *)&dptr[rlen], (INT8U *)&(g_OduCtrl[DtuType].DPDReset_Lte18_S), 				1);
		if(g_OduCtrl[DtuType].Flag.DPDOnOff_Lte18_M)			rlen += GenAidData(Aid_DPDOnOff_Lte18_M, 			(INT8U *)&dptr[rlen], (INT8U *)&(g_OduCtrl[DtuType].DPDOnOff_Lte18_M), 				1);
		if(g_OduCtrl[DtuType].Flag.DPDReset_Lte18_M)			rlen += GenAidData(Aid_DPDReset_Lte18_M, 			(INT8U *)&dptr[rlen], (INT8U *)&(g_OduCtrl[DtuType].DPDReset_Lte18_M), 				1);

		if(g_OduCtrl[DtuType].Flag.RemoteType)					rlen += GenAidData(Aid_RemoteType, 					(INT8U *)&dptr[rlen], (INT8U *)&(g_OduCtrl[DtuType].RemoteType), 					1);
#ifdef NEVER
		if(g_OduCtrl[DtuType].Flag.Lte08FwdPathSel_Dtu)			rlen += GenAidData(Aid_Lte08FwdPathSel_Dtu, 		(INT8U *)&dptr[rlen], (INT8U *)&(g_OduCtrl[DtuType].Lte08FwdPathSel_Dtu), 			1);
		if(g_OduCtrl[DtuType].Flag.Lte18FwdPathSel_Dtu)			rlen += GenAidData(Aid_Lte18FwdPathSel_Dtu, 		(INT8U *)&dptr[rlen], (INT8U *)&(g_OduCtrl[DtuType].Lte18FwdPathSel_Dtu), 			1);
#endif /* NEVER */
		//11//////////////////////////////////////////////////////////////
		if(g_OduCtrl[DtuType].Flag.FwdFPGADelaySet_Lte08_S)		rlen += GenAidData(Aid_FwdFPGADelaySet_Lte08_S, 	(INT8U *)&dptr[rlen], (INT8U *)&(g_OduCtrl[DtuType].FwdFPGADelaySet_Lte08_S), 		2);
		if(g_OduCtrl[DtuType].Flag.FwdFPGADelaySet_Lte08_M)		rlen += GenAidData(Aid_FwdFPGADelaySet_Lte08_M, 	(INT8U *)&dptr[rlen], (INT8U *)&(g_OduCtrl[DtuType].FwdFPGADelaySet_Lte08_M), 		2);
		if(g_OduCtrl[DtuType].Flag.FwdFPGADelaySet_Lte18_S)		rlen += GenAidData(Aid_FwdFPGADelaySet_Lte18_S, 	(INT8U *)&dptr[rlen], (INT8U *)&(g_OduCtrl[DtuType].FwdFPGADelaySet_Lte18_S), 		2);
		if(g_OduCtrl[DtuType].Flag.FwdFPGADelaySet_Lte18_M)		rlen += GenAidData(Aid_FwdFPGADelaySet_Lte18_M, 	(INT8U *)&dptr[rlen], (INT8U *)&(g_OduCtrl[DtuType].FwdFPGADelaySet_Lte18_M), 		2);

		if(g_OduCtrl[DtuType].Flag.RvsFPGADelaySet_Lte08_S)		rlen += GenAidData(Aid_RvsFPGADelaySet_Lte08_S, 	(INT8U *)&dptr[rlen], (INT8U *)&(g_OduCtrl[DtuType].RvsFPGADelaySet_Lte08_S), 		2);
		if(g_OduCtrl[DtuType].Flag.RvsFPGADelaySet_Lte08_M)		rlen += GenAidData(Aid_RvsFPGADelaySet_Lte08_M, 	(INT8U *)&dptr[rlen], (INT8U *)&(g_OduCtrl[DtuType].RvsFPGADelaySet_Lte08_M), 		2);
		if(g_OduCtrl[DtuType].Flag.RvsFPGADelaySet_Lte18_S)		rlen += GenAidData(Aid_RvsFPGADelaySet_Lte18_S, 	(INT8U *)&dptr[rlen], (INT8U *)&(g_OduCtrl[DtuType].RvsFPGADelaySet_Lte18_S), 		2);
		if(g_OduCtrl[DtuType].Flag.RvsFPGADelaySet_Lte18_M)		rlen += GenAidData(Aid_RvsFPGADelaySet_Lte18_M, 	(INT8U *)&dptr[rlen], (INT8U *)&(g_OduCtrl[DtuType].RvsFPGADelaySet_Lte18_M), 		2);
		//12//////////////////////////////////////////////////////////////
		if(g_OduCtrl[DtuType].Flag.DPDOnOff_Lte08_S)			rlen += GenAidData(Aid_DPDOnOff_Lte08_S, 			(INT8U *)&dptr[rlen], (INT8U *)&(g_OduCtrl[DtuType].DPDOnOff_Lte08_S), 				1);
		if(g_OduCtrl[DtuType].Flag.DPDOnOff_Lte08_M)			rlen += GenAidData(Aid_DPDOnOff_Lte08_M, 			(INT8U *)&dptr[rlen], (INT8U *)&(g_OduCtrl[DtuType].DPDOnOff_Lte08_M), 				1);
		if(g_OduCtrl[DtuType].Flag.DPDReset_Lte08_S)			rlen += GenAidData(Aid_DPDReset_Lte08_S, 			(INT8U *)&dptr[rlen], (INT8U *)&(g_OduCtrl[DtuType].DPDReset_Lte08_S), 				1);
		if(g_OduCtrl[DtuType].Flag.DPDReset_Lte08_M)			rlen += GenAidData(Aid_DPDReset_Lte08_M, 			(INT8U *)&dptr[rlen], (INT8U *)&(g_OduCtrl[DtuType].DPDReset_Lte08_M), 				1);

		if(g_OduCtrl[DtuType].Flag.CFROnOff_Lte08_S)			rlen += GenAidData(Aid_CFROnOff_Lte08_S, 			(INT8U *)&dptr[rlen], (INT8U *)&(g_OduCtrl[DtuType].CFROnOff_Lte08_S), 				1);
		if(g_OduCtrl[DtuType].Flag.CFROnOff_Lte08_M)			rlen += GenAidData(Aid_CFROnOff_Lte08_M, 			(INT8U *)&dptr[rlen], (INT8U *)&(g_OduCtrl[DtuType].CFROnOff_Lte08_M), 				1);
		if(g_OduCtrl[DtuType].Flag.CFROnOff_Lte18_S)			rlen += GenAidData(Aid_CFROnOff_Lte18_S, 			(INT8U *)&dptr[rlen], (INT8U *)&(g_OduCtrl[DtuType].CFROnOff_Lte18_S), 				1);
		if(g_OduCtrl[DtuType].Flag.CFROnOff_Lte18_M)			rlen += GenAidData(Aid_CFROnOff_Lte18_M, 			(INT8U *)&dptr[rlen], (INT8U *)&(g_OduCtrl[DtuType].CFROnOff_Lte18_M), 				1);

		if(g_OduCtrl[DtuType].Flag.OpticSw)						rlen += GenAidData(Aid_OpticSw, 					(INT8U *)&dptr[rlen], (INT8U *)&(g_OduCtrl[DtuType].OpticSw), 						1);

		if(g_OduCtrl[DtuType].Flag.FwdOutDtuAttn_Lte08_M)		rlen += GenAidData(Aid_FwdOutDtuAttn_Lte08_M, 		(INT8U *)&dptr[rlen], (INT8U *)&(g_OduCtrl[DtuType].FwdOutDtuAttn_Lte08_M), 		1);

		//13//////////////////////////////////////////////////////////////
		if(g_OduCtrl[DtuType].Flag.TestPatternMode)				rlen += GenAidData(Aid_TestPatternMode, 			(INT8U *)&dptr[rlen], (INT8U *)&(g_OduCtrl[DtuType].TestPatternMode), 				1);

#if 1	//2018-05-29 2018 PNCR		//2017-11-29
		if(g_OduCtrl[DtuType].Flag.HardClippingCntInit)			rlen += GenAidData(Aid_HardClippingCntInit, 		(INT8U *)&dptr[rlen], (INT8U *)&(g_OduCtrl->HardClippingCntInit), 	1); 
		if(g_OduCtrl[DtuType].Flag.LofCntInit)					rlen += GenAidData(Aid_LofCntInit, 					(INT8U *)&dptr[rlen], (INT8U *)&(g_OduCtrl->LofCntInit), 			1); 
		if(g_OduCtrl[DtuType].Flag.HardClippingLvl) 			rlen += GenAidData(Aid_HardClippingLvl, 			(INT8U *)&dptr[rlen], (INT8U *)&(g_OduCtrl->HardClippingLvl[0]), 	8);
#endif /* NEVER */

		//
#endif /* NEVER */

		if (rlen > 0)
		{
#if 0
			if (CommType == COMM_SERIAL) ODUCommTransmitData((INT8U *)OduSendData, rlen, ControlQue, nPtr);
			else 						 ODUEthCommTransmitData((INT8U *)OduSendData, rlen, ControlQue, nPtr);
#endif
			Agent_Lock();		//2016-07-21
			memset((INT8U *)&g_OduCtrl[DtuType].Flag.Data[0], 0x00, OduFlagCnt);
			Agent_Unlock();		//2016-07-21

			GenBodyFrame(g_SysSts->SysSubID.Data[0], g_SysSts->SysSubID.Data[1], g_SysSts->SysSubID.Data[2], (INT8U *)dptr, rlen, ControlQue, nPtr, 0, SendNodePacket);	
						 
			//fw_dbgf( D_PRO_CK, VT_BLUE "Odu Ctrl\n" VT_END);
			//if((get_AidDebug_OnOff_Check() == SEND_HUB_STAS))
			//{
			//	nPtr->WRCSSend.debug_st = ON;
			//}
			if (DebugCheckFunc(SendNodePacket, DEBUG_2ND_TX_ENABLE)) nPtr->WRCSSend.debug_st = ON;
			WRCS_ProDataAckTx(nPtr);
			//2016-09-06	nPtr->WRCSSend.debug_st = OFF;
		
		// fw_dbgf( D_INFO, "NodeType[%d], rlen[%d] Send\n", NodeType,  rlen);

			ret = TRUE;
		}

		//Inventory Check
		if(g_OduCtrl[DtuType].Flag.Inventory)	
		{
			g_OduCtrl[DtuType].Flag.Inventory = RESET; //Clear
			GenBodyFrame(g_SysSts->SysSubID.Data[0], g_SysSts->SysSubID.Data[1], g_SysSts->SysSubID.Data[2], (INT8U *)&g_OduCtrl[DtuType].Inventory, sizeof(ST_ModuleInformCtrl), ModuleInformSetQue, nPtr, 0, SendNodePacket);	
			if (DebugCheckFunc(SendNodePacket, DEBUG_2ND_TX_ENABLE)) nPtr->WRCSSend.debug_st = ON;
			WRCS_ProDataAckTx(nPtr);

			ret = TRUE;
		}
	
	}
	
	return ret;
        
}

INT8U IsItODUCommSent( INT8U CommType )
{
#if 1
	if (++g_SysSts->OduSts.ODUSendCnt[CommType] >= 6)		//2017-03-01	500mSec * 6 = 3Sec
	{
		DecODUCommSendCnt(CommType);						//2017-03-01	
		g_SysSts->OduSts.ODUSendCnt[CommType] = 0;				//2017-03-01
	}
#endif /* NEVER */
	
	return g_SysSts->OduSts.ODUCommTx[CommType];
}

void IncODUCommSendCnt( INT8U CommType )
{
	if (CommType > COMM_EHTERNET_MIMO) return;
	g_SysSts->OduSts.ODUCommTx[CommType] = SET;
	g_OduPtr[CommType].rx_timer = get_tickcount();
	g_OduPtr[CommType].rx_timer_check = SET;	
	//2017-03-01
	g_SysSts->OduSts.ODUSendCnt[CommType] = 0;				//2017-03-01

}

void DecODUCommSendCnt( INT8U CommType )
{
	//if(ODUCommTx) ODUCommTx--;
	g_SysSts->OduSts.ODUCommTx[CommType] = RESET;
}

void ODUCommLinkFailRst( INT8U CommType )
{
	g_SysSts->OduSts.ODUCommLinkFailCnt[CommType] = 0;
	//g_SysSts->OduSts.ODUCommTx = RESET;
}

void ODUCommLinkFailCheck( INT8U CommType )
{
	//수정해야함.
	//__QMROStsStr  *Sts = QMROSts;

	//fw_dbgf( D_INFO, VT_RED "ODUCommLinkFailCnt[%d]\n" VT_END, g_SysSts->OduSts.ODUCommLinkFailCnt);
	if(++g_SysSts->OduSts.ODUCommLinkFailCnt[CommType] > ODU_LINK_FIAL_CNT)	//2016-09-02	10)
	{
		g_SysSts->OduSts.ODUCommLinkFailCnt[CommType] = ODU_LINK_FIAL_CNT+1;		//2016-09-02	12;
		
		g_SysSts->OduSts.OduLinkFail[CommType] = ALARM;
		//g_IRoSts->IRoAlm.DigtalBDLinkFail = ALARM;
	}
	else
	{
		g_SysSts->OduSts.OduLinkFail[CommType] = NORMAL;
		//g_IRoSts->IRoAlm.DigtalBDLinkFail = NORMAL;
		//g_SysSts->OduSts.ODUCommLinkFailCnt = 0;
	}
	//else Sts->QMROAlm.LinkFail = Normal;	

	if (GetiRoRcuType() == __MiBOS_IRO_MIMO)
	{
		if( (g_SysSts->OduSts.OduLinkFail[COMM_SERIAL] == ALARM) && (g_SysSts->OduSts.OduLinkFail[COMM_EHTERNET] == ALARM) ) 
	    {
			g_IRoSts->IRoAlm.DigtalBDLinkFail = ALARM;
			//2016-09-09 Link Fail Rsps No Check
			g_SysSts->OduSts.MdlCtrlFlag[COMM_SERIAL] = FALSE;
			g_SysSts->OduSts.MdlCtrlFlag[COMM_EHTERNET] = FALSE;
	    }
	    else
	    {
			g_IRoSts->IRoAlm.DigtalBDLinkFail = NORMAL;
	    }

		if(g_SysSts->OduSts.OduLinkFail[COMM_EHTERNET_MIMO] == ALARM)
	    {
			g_IRoSts->IRoAlm.DigtalBDLinkFail_M = ALARM;
			//2016-09-09 Link Fail Rsps No Check
			g_SysSts->OduSts.MdlCtrlFlag[COMM_EHTERNET_MIMO] = FALSE;
			
	    }
	    else
	    {
			g_IRoSts->IRoAlm.DigtalBDLinkFail_M = NORMAL;
	    }	    
	}
	else
	{
		if( (g_SysSts->OduSts.OduLinkFail[COMM_SERIAL] == ALARM) && (g_SysSts->OduSts.OduLinkFail[COMM_EHTERNET] == ALARM) )
	    {
			g_IRoSts->IRoAlm.DigtalBDLinkFail = ALARM;
			//2016-09-09 Link Fail Rsps No Check
			g_SysSts->OduSts.MdlCtrlFlag[COMM_SERIAL] = FALSE;
			g_SysSts->OduSts.MdlCtrlFlag[COMM_EHTERNET] = FALSE;
	    }
	    else
	    {
			g_IRoSts->IRoAlm.DigtalBDLinkFail = NORMAL;
	    }

		//Mimo Clear
	    g_SysSts->OduSts.ODUCommLinkFailCnt[COMM_EHTERNET_MIMO] = 0;
	    g_SysSts->OduSts.OduLinkFail[COMM_EHTERNET_MIMO] = NORMAL;
	    g_IRoSts->IRoAlm.DigtalBDLinkFail_M = NORMAL;
	    g_SysSts->OduSts.MdlCtrlFlag[COMM_EHTERNET_MIMO] = FALSE;
	    
	}
	
}

INT8U EthernetInitSet( INT8U* IpAddr, INT8U* Mac )
{
	ST_NetConf Network_Set ;

	///////////////////////////////////////////////////////////////////////////////////////////
	//Default
	Network_Set.GW[0] = 192;
	Network_Set.GW[1] = 168;
	Network_Set.GW[2] = 0  ;
	Network_Set.GW[3] = 1  ;

	Network_Set.IP[0] = 192;
	Network_Set.IP[1] = 168;

	Network_Set.SM[0] = 255;
	Network_Set.SM[1] = 255;
	Network_Set.SM[2] = 0;
	Network_Set.SM[3] = 0;
	///////////////////////////////////////////////////////////////////////////////////////////

	
	Network_Set.IP[2] = IpAddr[2];
	Network_Set.IP[3] = IpAddr[3];

	Network_Set.MAC[0] = Mac[0];
	Network_Set.MAC[1] = Mac[1];
	Network_Set.MAC[2] = Mac[2];
	Network_Set.MAC[3] = Mac[3];
	Network_Set.MAC[4] = Mac[4];
	Network_Set.MAC[5] = Mac[5];

#if 0
	if (HUBType == mHUB_Index)
	{
		Network_Set = { {192,168,30,253}               ,		
         			   {0x00,0x00,0x00,0xE1,0x00,0xCC},		
          			   {0x00,0x1F,0xFF}               };		
	}
	else if (HUBType == sHUB_Index)
	{
		Network_Set = { {192,168,46,253}               ,		
		             			   {0x00,0x00,0x00,0xE2,0x00,0xCC},		
		              			   {0x00,0x2F,0xFF}               };		
	}
	else if (HUBType == eHUB0_Index)
	{
		Network_Set = { {192,168,62,253}               ,		
         			   {0x00,0x00,0x00,0xE3,0x00,0xCC},		
          			   {0x00,0x3F,0xFF}               };		
	}
	else if (HUBType == eHUB1_Index)
	{
		Network_Set = { {192,168,78,253}               ,		
         			   {0x00,0x00,0x00,0xE4,0x00,0xCC},		
          			   {0x00,0x4F,0xFF}               };		
	}
	else
	{
		return FALSE;
		
	}
#endif
		
	command( COMMAND_NET_CONF_SET, &Network_Set );		//IP, MAC, FRAME ID SET
				
	{
		ST_NetConf Network_Get;
		command( COMMAND_NET_CONF_GET, &Network_Get );

		fw_dbg( D_INFO, "\n[IP/MAC Get] ip [%d.%d.%d.%d] MAC [%02x:%02x:%02x:%02x:%02x:%02x]\n\n", 
			Network_Get.IP[0], Network_Get.IP[1], Network_Get.IP[2], Network_Get.IP[3],
			Network_Get.MAC[0], Network_Get.MAC[1], Network_Get.MAC[2], Network_Get.MAC[3],
			Network_Get.MAC[4], Network_Get.MAC[5] );		
	}

	return TRUE;

}

unsigned char ODUCommTransmitData(INT8U *Data, INT16U nCnt, INT8U Comm, ST_ProtocolPtr *nPtr)
{
#if 1
	//SUB_ID, RCODE 무시
	
	//INT8U err = 0;
//	ST_WRCSFrame *Recv = &nPtr->WRCSRecv;
//	ST_BodyFrame *rBody = &Recv->BodyFrame[0];
	INT32U TimerWait = get_tickcount();
	
	while(IsItODUCommSent(COMM_SERIAL)) // waiting until finish current job		//2016-07-21 check?
	{
		if( getcalctimer(TimerWait) >= (Time1Sec * 3L) ) return  FALSE;
		sys_sleep(1);
	}
	IncODUCommSendCnt(COMM_SERIAL);

	//USART1Printf("TimerODUCommTx\n");
	//GenFrameOneDataTx(0x00, 0x00, 0x00, Data, nCnt, Comm, ODUCommSer, ODUCommSer);

	
	//GenBodyFrame(g_SysSts->SysSubID.Data[0], g_SysSts->SysSubID.Data[1], g_SysSts->SysSubID.Data[2], Data, nCnt, Comm, nPtr, 0, NP_ODU);	
	//WRCS_ProDataAckTx(nPtr);
	GenBodyFrame(g_SysSts->SysSubID.Data[0], g_SysSts->SysSubID.Data[1], g_SysSts->SysSubID.Data[2], Data, nCnt, Comm, &g_OduPtr[COMM_SERIAL], 0, NP_SERIAL_DTU);

	if ((DebugCheckFunc(DEBUG_3TH_ODU_SERIAL, DEBUG_2ND_TX_ENABLE)) ||
		(DebugCheckFunc(DEBUG_3TH_ODU_ETHERNET, DEBUG_2ND_TX_ENABLE)) )
	{
		g_OduPtr[COMM_SERIAL].WRCSSend.debug_st = ON;
	}
	WRCS_ProDataAckTx(&g_OduPtr[COMM_SERIAL]);

#if 0
	if (DebugMode[0] && (DebugMode[2] == 1))
	{
		if ((Data[0] == hibyte(Aid_TS2ReturnOnOff)) &&
			(Data[1] == lobyte(Aid_TS2ReturnOnOff)))USART1Printf("Ser OUD Send ID[0x%x][0x%x][0x%x] Val[%d]\n",rBody->SubID[0],rBody->SubID[1],rBody->SubID[2], Data[3]);
	}
#endif
#endif /* NEVER */

	return TRUE;//err;
}



INT16U EBERReturnVal(INT8U Index)
{
	INT16U Ret = 0;

	switch(Index)
	{
		case 0x05:
			Ret = 50000;
		break;
		case 0x04:
			Ret = 5000;
		break;
		case 0x03:
			Ret = 500;
		break;
		case 0x02:
			Ret = 50;
		break;
		case 0x01:
			Ret = 5;
		break;

		default:		//0x00 사용안함.
			Ret = 0;
		break;
	}
	
	return Ret;
}

void RvsDigInPwrCheck(void)
{
		
#if 1
	INT16S PwrValue = 0;

	INT8U  RvsDigInPwrOverCheckFlag = FALSE;

	INT8U  RvsDigInPwrAttnAddFlag_08G = FALSE;
	INT8U  RvsDigInPwrAttnAddFlag_18G = FALSE;
	INT8U  RvsDigInPwrAttnAddFlag_21G = FALSE;
	INT8U  RvsDigInPwrAttnAddFlag_26G = FALSE;


	if( getcalctimer(g_SysSts->TimerSts.TimerRxAttnCtrl) >= g_SysSts->TimerSts.TimerRxAttnCtrlLmt )
	{
		g_SysSts->TimerSts.TimerRxAttnCtrl = get_tickcount();
		g_SysSts->TimerSts.TimerRxAttnCtrlLmt = Time10mSec;

	}
	else return;

	if (g_SysSts->OduSts.Odu_FirstRecive[DTU_SISO] == FALSE) return;

	if (GetiRoRcuType() == __MiBOS_IRO_MIMO)
	{
		if (g_SysSts->OduSts.Odu_FirstRecive[DTU_MIMO] == FALSE) return;
	}

	if (g_IRoSts->DigitalSleepModeOnOff == ENABLE)
	{
		if (g_SysSts->OduSts.CurrDigitalSleepModeOnOff != g_IRoSts->DigitalSleepModeOnOff)
		{
			g_SysSts->OduSts.CurrDigitalSleepModeOnOff = g_IRoSts->DigitalSleepModeOnOff;
			g_SysSts->OduSts.PauAttnCheckCnt = 0;
			g_SysSts->OduSts.PauAttn0dBCtrlFlag = FALSE;
			g_SysSts->OduSts.PauAttn10dBCtrlFlag = FALSE;			
		}

		if (DebugCheckFunc(DEBUG_3TH_SLEEP_MODE, DEBUG_2ND_TX_ENABLE))
		{
			fw_dbgf( D_COM_CK, VT_YELLOW "Dig LTE08[%d/%d] LTE18[%d/%d] LTE21[%d/%d] LTE26 [%d,%d/%d,%d]\n" VT_END, 
					RvsDigInPwrCal((INT8S *)&g_IRoSts->Rvs0DigInPwr.Lte08[0]), RvsDigInPwrCal((INT8S *)&g_IRoSts->Rvs1DigInPwr.Lte08[0]),
					RvsDigInPwrCal((INT8S *)&g_IRoSts->Rvs0DigInPwr.Lte18[0]), RvsDigInPwrCal((INT8S *)&g_IRoSts->Rvs1DigInPwr.Lte18[0]),
					RvsDigInPwrCal((INT8S *)&g_IRoSts->Rvs0DigInPwr.Lte21[0]), RvsDigInPwrCal((INT8S *)&g_IRoSts->Rvs1DigInPwr.Lte21[0]),
					RvsDigInPwrCal((INT8S *)&g_IRoSts->Rvs0DigInPwr.Lte26_20M[0]), RvsDigInPwrCal((INT8S *)&g_IRoSts->Rvs0DigInPwr.Lte26_10M[0]),
					RvsDigInPwrCal((INT8S *)&g_IRoSts->Rvs1DigInPwr.Lte26_20M[0]), RvsDigInPwrCal((INT8S *)&g_IRoSts->Rvs1DigInPwr.Lte26_10M[0]));
		}
		//LTE 0.8
		if (g_IRoSts->Lte08SisoUse == _USE) 
		{
			PwrValue = RvsDigInPwrCal((INT8S *)&g_IRoSts->Rvs0DigInPwr.Lte08[0]);
			if (PwrValue >= RVS_DIG_IN_PWR_HIGH_LMT) RvsDigInPwrOverCheckFlag = TRUE;
		}
		//LTE 1.8
		if (g_IRoSts->Lte18SisoUse == _USE) 
		{
			PwrValue = RvsDigInPwrCal((INT8S *)&g_IRoSts->Rvs0DigInPwr.Lte18[0]);
			if (PwrValue >= RVS_DIG_IN_PWR_HIGH_LMT) RvsDigInPwrOverCheckFlag = TRUE;
		}
		//LTE 2.1
		if (g_IRoSts->Lte21SisoUse == _USE) 
		{
			PwrValue = RvsDigInPwrCal((INT8S *)&g_IRoSts->Rvs0DigInPwr.Lte21[0]);
			if (PwrValue >= RVS_DIG_IN_PWR_HIGH_LMT) RvsDigInPwrOverCheckFlag = TRUE;
		}
		//LTE 2.6
		if (g_IRoSts->Lte26SisoUse == _USE) 
		{
			PwrValue = RvsDigInPwrCal((INT8S *)&g_IRoSts->Rvs0DigInPwr.Lte26_20M[0]);	
			if (PwrValue >= RVS_DIG_IN_PWR_HIGH_LMT) RvsDigInPwrOverCheckFlag = TRUE;
		}
		if (g_IRoSts->Lte26SisoUse == _USE) 
		{
			PwrValue = RvsDigInPwrCal((INT8S *)&g_IRoSts->Rvs0DigInPwr.Lte26_10M[0]);	
			if (PwrValue >= RVS_DIG_IN_PWR_HIGH_LMT) RvsDigInPwrOverCheckFlag = TRUE;
		}		
		
		if (GetiRoRcuType() == __MiBOS_IRO_MIMO)
		{
			//LTE 0.8
			if (g_IRoSts->Lte08MimoUse == _USE) 
			{
				PwrValue = RvsDigInPwrCal((INT8S *)&g_IRoSts->Rvs1DigInPwr.Lte08[0]);
				if (PwrValue >= RVS_DIG_IN_PWR_HIGH_LMT) RvsDigInPwrOverCheckFlag = TRUE;
			}
			//LTE 1.8
			if (g_IRoSts->Lte18MimoUse == _USE) 
			{
				PwrValue = RvsDigInPwrCal((INT8S *)&g_IRoSts->Rvs1DigInPwr.Lte18[0]);
				if (PwrValue >= RVS_DIG_IN_PWR_HIGH_LMT) RvsDigInPwrOverCheckFlag = TRUE;
			}	
			//LTE 2.1
			if (g_IRoSts->Lte21MimoUse == _USE) 
			{
				PwrValue = RvsDigInPwrCal((INT8S *)&g_IRoSts->Rvs1DigInPwr.Lte21[0]);
				if (PwrValue >= RVS_DIG_IN_PWR_HIGH_LMT) RvsDigInPwrOverCheckFlag = TRUE;
			}
			//LTE 2.6
			if (g_IRoSts->Lte26MimoUse == _USE) 
			{
				PwrValue = RvsDigInPwrCal((INT8S *)&g_IRoSts->Rvs1DigInPwr.Lte26_20M[0]);	
				if (PwrValue >= RVS_DIG_IN_PWR_HIGH_LMT) RvsDigInPwrOverCheckFlag = TRUE;
			}
			if (g_IRoSts->Lte26MimoUse == _USE) 
			{
				PwrValue = RvsDigInPwrCal((INT8S *)&g_IRoSts->Rvs1DigInPwr.Lte26_10M[0]);	
				if (PwrValue >= RVS_DIG_IN_PWR_HIGH_LMT) RvsDigInPwrOverCheckFlag = TRUE;
			}
		}
		

		if (RvsDigInPwrOverCheckFlag)
		{
			if (g_SysSts->OduSts.PauAttn0dBCtrlFlag == FALSE)
			{
				g_SysSts->TimerSts.TimerRxAttnCtrl = get_tickcount();
				g_SysSts->TimerSts.TimerRxAttnCtrlLmt = (Time1Sec*10L);// 10Sec 유지.

				g_PauCtrl[PAU_WLTE21_S_INX].Amp_TRxPath.Rx0Attn 	= 0;			//0dB
				g_PauCtrl[PAU_2G_LTE08_S_INX].Amp_TRxPath.Rx0Attn 	= 0;			//0dB
				g_PauCtrl[PAU_LTE18_S_INX].Amp_TRxPath.Rx0Attn 		= 0;			//0dB
				g_PauCtrl[PAU_LTE26_S_INX].Amp_TRxPath.Rx0Attn 		= 0;			//0dB
				g_PauCtrl[PAU_LTE26_S_INX].Amp_TRxPath.Rx1Attn 		= 0;			//0dB

				g_PauCtrl[PAU_WLTE21_S_INX].Amp_TRxPath.Flag.Rx0Attn 	= AmpUseFlagReturnFunc(PAU_WLTE21_S_INX);		
				g_PauCtrl[PAU_2G_LTE08_S_INX].Amp_TRxPath.Flag.Rx0Attn 	= AmpUseFlagReturnFunc(PAU_2G_LTE08_S_INX);	
				g_PauCtrl[PAU_LTE18_S_INX].Amp_TRxPath.Flag.Rx0Attn 	= AmpUseFlagReturnFunc(PAU_LTE18_S_INX);	
				g_PauCtrl[PAU_LTE26_S_INX].Amp_TRxPath.Flag.Rx0Attn  	= AmpUseFlagReturnFunc(PAU_LTE26_S_INX);		
				g_PauCtrl[PAU_LTE26_S_INX].Amp_TRxPath.Flag.Rx1Attn  	= AmpUseFlagReturnFunc(PAU_LTE26_S_INX);		

				if (GetiRoRcuType() == __MiBOS_IRO_MIMO)
				{
					g_PauCtrl[PAU_WLTE21_M_INX].Amp_TRxPath.Rx0Attn = 0;			//0dB
					g_PauCtrl[PAU_LTE08_M_INX].Amp_TRxPath.Rx0Attn 	= 0;			//0dB
					g_PauCtrl[PAU_LTE18_M_INX].Amp_TRxPath.Rx0Attn 	= 0;			//0dB
					g_PauCtrl[PAU_LTE26_M_INX].Amp_TRxPath.Rx0Attn 	= 0;			//0dB
					g_PauCtrl[PAU_LTE26_M_INX].Amp_TRxPath.Rx1Attn 	= 0;			//0dB
					
					g_PauCtrl[PAU_WLTE21_M_INX].Amp_TRxPath.Flag.Rx0Attn 	= AmpUseFlagReturnFunc(PAU_WLTE21_M_INX);	
					g_PauCtrl[PAU_LTE08_M_INX].Amp_TRxPath.Flag.Rx0Attn 	= AmpUseFlagReturnFunc(PAU_LTE08_M_INX);	
					g_PauCtrl[PAU_LTE18_M_INX].Amp_TRxPath.Flag.Rx0Attn 	= AmpUseFlagReturnFunc(PAU_LTE18_M_INX);	
					g_PauCtrl[PAU_LTE26_M_INX].Amp_TRxPath.Flag.Rx0Attn  	= AmpUseFlagReturnFunc(PAU_LTE26_M_INX);		
					g_PauCtrl[PAU_LTE26_M_INX].Amp_TRxPath.Flag.Rx1Attn  	= AmpUseFlagReturnFunc(PAU_LTE26_M_INX);	
				}		
				
				g_SysSts->OduSts.PauAttn0dBCtrlFlag = TRUE;
				g_SysSts->OduSts.PauAttn10dBCtrlFlag = FALSE;

				if (DebugCheckFunc(DEBUG_3TH_SLEEP_MODE, DEBUG_2ND_TX_ENABLE))
				{
					fw_dbgf( D_COM_CK, VT_MAGENTA "ATT 0 Ctrl\n" VT_END);
				}
					
			}

			g_SysSts->OduSts.PauAttnCheckCnt = 0;
		}
		else
		{
			//LTE0.8
			RvsDigInPwrAttnAddFlag_08G = FALSE;
			if (g_IRoSts->Lte08SisoUse == _USE) 
			{
				PwrValue = RvsDigInPwrCal((INT8S *)&g_IRoSts->Rvs0DigInPwr.Lte08[0]);
				if (PwrValue <= RVS_DIG_IN_PWR_LOW_LMT) RvsDigInPwrAttnAddFlag_08G = TRUE;
			}
			if (GetiRoRcuType() == __MiBOS_IRO_MIMO)
			{
				if (g_IRoSts->Lte08MimoUse == _USE) 
				{
					PwrValue = RvsDigInPwrCal((INT8S *)&g_IRoSts->Rvs1DigInPwr.Lte08[0]);
					if (PwrValue <= RVS_DIG_IN_PWR_LOW_LMT) RvsDigInPwrAttnAddFlag_08G = TRUE;
				}

				if ((g_IRoSts->Lte08SisoUse == _UNUSE) && (g_IRoSts->Lte08MimoUse == _UNUSE))
				{
					RvsDigInPwrAttnAddFlag_08G = TRUE;
				}				
			}
			else
			{
				if (g_IRoSts->Lte08SisoUse == _UNUSE)
				{
					RvsDigInPwrAttnAddFlag_08G = TRUE;
				}	
			}
			//LTE1.8
			RvsDigInPwrAttnAddFlag_18G = FALSE;
			if (g_IRoSts->Lte18SisoUse == _USE) 
			{
				PwrValue = RvsDigInPwrCal((INT8S *)&g_IRoSts->Rvs0DigInPwr.Lte18[0]);
				if (PwrValue <= RVS_DIG_IN_PWR_LOW_LMT) RvsDigInPwrAttnAddFlag_18G = TRUE;
			}
			if (GetiRoRcuType() == __MiBOS_IRO_MIMO)
			{
				if (g_IRoSts->Lte18MimoUse == _USE) 
				{
					PwrValue = RvsDigInPwrCal((INT8S *)&g_IRoSts->Rvs1DigInPwr.Lte18[0]);
					if (PwrValue <= RVS_DIG_IN_PWR_LOW_LMT) RvsDigInPwrAttnAddFlag_18G = TRUE;
				}

				if ((g_IRoSts->Lte18SisoUse == _UNUSE) && (g_IRoSts->Lte18MimoUse == _UNUSE))
				{
					RvsDigInPwrAttnAddFlag_18G = TRUE;
				}				
			}
			else
			{
				if (g_IRoSts->Lte18SisoUse == _UNUSE)
				{
					RvsDigInPwrAttnAddFlag_18G = TRUE;
				}	
			}			
			//LTE2.1
			RvsDigInPwrAttnAddFlag_21G = FALSE;
			if (g_IRoSts->Lte21SisoUse == _USE) 
			{
				PwrValue = RvsDigInPwrCal((INT8S *)&g_IRoSts->Rvs0DigInPwr.Lte21[0]);
				if (PwrValue <= RVS_DIG_IN_PWR_LOW_LMT) RvsDigInPwrAttnAddFlag_21G = TRUE;
			}
			if (GetiRoRcuType() == __MiBOS_IRO_MIMO)
			{
				if (g_IRoSts->Lte21MimoUse == _USE) 
				{
					PwrValue = RvsDigInPwrCal((INT8S *)&g_IRoSts->Rvs1DigInPwr.Lte21[0]);
					if (PwrValue <= RVS_DIG_IN_PWR_LOW_LMT) RvsDigInPwrAttnAddFlag_21G = TRUE;
				}

				if ((g_IRoSts->Lte21SisoUse == _UNUSE) && (g_IRoSts->Lte21MimoUse == _UNUSE))
				{
					RvsDigInPwrAttnAddFlag_21G = TRUE;
				}				
			}
			else
			{
				if (g_IRoSts->Lte21SisoUse == _UNUSE)
				{
					RvsDigInPwrAttnAddFlag_21G = TRUE;
				}	
			}
			//LTE0.8
			RvsDigInPwrAttnAddFlag_26G = FALSE;
			if (g_IRoSts->Lte26SisoUse == _USE) 
			{
				PwrValue = RvsDigInPwrCal((INT8S *)&g_IRoSts->Rvs0DigInPwr.Lte26_20M[0]);
				if (PwrValue <= RVS_DIG_IN_PWR_LOW_LMT) RvsDigInPwrAttnAddFlag_26G = TRUE;
				
				PwrValue = RvsDigInPwrCal((INT8S *)&g_IRoSts->Rvs0DigInPwr.Lte26_10M[0]);
				if (PwrValue <= RVS_DIG_IN_PWR_LOW_LMT) RvsDigInPwrAttnAddFlag_26G = TRUE;
			}
			if (GetiRoRcuType() == __MiBOS_IRO_MIMO)
			{
				if (g_IRoSts->Lte26MimoUse == _USE) 
				{
					PwrValue = RvsDigInPwrCal((INT8S *)&g_IRoSts->Rvs1DigInPwr.Lte26_20M[0]);
					if (PwrValue <= RVS_DIG_IN_PWR_LOW_LMT) RvsDigInPwrAttnAddFlag_26G = TRUE;

					PwrValue = RvsDigInPwrCal((INT8S *)&g_IRoSts->Rvs1DigInPwr.Lte26_10M[0]);
					if (PwrValue <= RVS_DIG_IN_PWR_LOW_LMT) RvsDigInPwrAttnAddFlag_26G = TRUE;
				}

				if ((g_IRoSts->Lte26SisoUse == _UNUSE) && (g_IRoSts->Lte26MimoUse == _UNUSE))
				{
					RvsDigInPwrAttnAddFlag_26G = TRUE;
				}				
			}
			else
			{
				if (g_IRoSts->Lte26SisoUse == _UNUSE)
				{
					RvsDigInPwrAttnAddFlag_26G = TRUE;
				}	
			}

			if ( (RvsDigInPwrAttnAddFlag_08G == TRUE) && (RvsDigInPwrAttnAddFlag_18G == TRUE) &&
				 (RvsDigInPwrAttnAddFlag_21G == TRUE) && (RvsDigInPwrAttnAddFlag_26G == TRUE) )
			{
				if (g_SysSts->OduSts.PauAttnCheckCnt++ >= 3)
				{
					g_SysSts->OduSts.PauAttnCheckCnt = 5;

					if (g_SysSts->OduSts.PauAttn10dBCtrlFlag == FALSE)
					{	
						g_PauCtrl[PAU_WLTE21_S_INX].Amp_TRxPath.Rx0Attn 	= RVS_IN_PWR_ATT;				//5dB
						g_PauCtrl[PAU_2G_LTE08_S_INX].Amp_TRxPath.Rx0Attn 	= RVS_IN_PWR_ATT;				//5dB
						g_PauCtrl[PAU_LTE18_S_INX].Amp_TRxPath.Rx0Attn 		= RVS_IN_PWR_ATT;				//5dB
						g_PauCtrl[PAU_LTE26_S_INX].Amp_TRxPath.Rx0Attn 		= RVS_IN_PWR_ATT;				//5dB
						g_PauCtrl[PAU_LTE26_S_INX].Amp_TRxPath.Rx1Attn 		= RVS_IN_PWR_ATT;				//5dB

						g_PauCtrl[PAU_WLTE21_S_INX].Amp_TRxPath.Flag.Rx0Attn 	= AmpUseFlagReturnFunc(PAU_WLTE21_S_INX);		
						g_PauCtrl[PAU_2G_LTE08_S_INX].Amp_TRxPath.Flag.Rx0Attn 	= AmpUseFlagReturnFunc(PAU_2G_LTE08_S_INX);	
						g_PauCtrl[PAU_LTE18_S_INX].Amp_TRxPath.Flag.Rx0Attn 	= AmpUseFlagReturnFunc(PAU_LTE18_S_INX);	
						g_PauCtrl[PAU_LTE26_S_INX].Amp_TRxPath.Flag.Rx0Attn  	= AmpUseFlagReturnFunc(PAU_LTE26_S_INX);		
						g_PauCtrl[PAU_LTE26_S_INX].Amp_TRxPath.Flag.Rx1Attn  	= AmpUseFlagReturnFunc(PAU_LTE26_S_INX);		

						if (GetiRoRcuType() == __MiBOS_IRO_MIMO)
						{
							g_PauCtrl[PAU_WLTE21_M_INX].Amp_TRxPath.Rx0Attn = RVS_IN_PWR_ATT;				//5dB
							g_PauCtrl[PAU_LTE08_M_INX].Amp_TRxPath.Rx0Attn 	= RVS_IN_PWR_ATT;				//5dB
							g_PauCtrl[PAU_LTE18_M_INX].Amp_TRxPath.Rx0Attn 	= RVS_IN_PWR_ATT;				//5dB
							g_PauCtrl[PAU_LTE26_M_INX].Amp_TRxPath.Rx0Attn 	= RVS_IN_PWR_ATT;				//5dB
							g_PauCtrl[PAU_LTE26_M_INX].Amp_TRxPath.Rx1Attn 	= RVS_IN_PWR_ATT;				//5dB
							
							g_PauCtrl[PAU_WLTE21_M_INX].Amp_TRxPath.Flag.Rx0Attn 	= AmpUseFlagReturnFunc(PAU_WLTE21_M_INX);	
							g_PauCtrl[PAU_LTE08_M_INX].Amp_TRxPath.Flag.Rx0Attn 	= AmpUseFlagReturnFunc(PAU_LTE08_M_INX);	
							g_PauCtrl[PAU_LTE18_M_INX].Amp_TRxPath.Flag.Rx0Attn 	= AmpUseFlagReturnFunc(PAU_LTE18_M_INX);	
							g_PauCtrl[PAU_LTE26_M_INX].Amp_TRxPath.Flag.Rx0Attn  	= AmpUseFlagReturnFunc(PAU_LTE26_M_INX);		
							g_PauCtrl[PAU_LTE26_M_INX].Amp_TRxPath.Flag.Rx1Attn  	= AmpUseFlagReturnFunc(PAU_LTE26_M_INX);	
						}		
					
						g_SysSts->OduSts.PauAttn10dBCtrlFlag = TRUE;
						g_SysSts->OduSts.PauAttn0dBCtrlFlag = FALSE;

						if (DebugCheckFunc(DEBUG_3TH_SLEEP_MODE, DEBUG_2ND_TX_ENABLE))
						{
							fw_dbgf( D_COM_CK, VT_CYAN "ATT 5 Ctrl\n" VT_END);
						}						
					}
				}
			}
		}

	}
	else
	{
		if (g_SysSts->OduSts.CurrDigitalSleepModeOnOff != g_IRoSts->DigitalSleepModeOnOff)
		{
			g_SysSts->OduSts.CurrDigitalSleepModeOnOff = g_IRoSts->DigitalSleepModeOnOff;
		
			g_PauCtrl[PAU_WLTE21_S_INX].Amp_TRxPath.Rx0Attn 	= 0;			//0dB
			g_PauCtrl[PAU_2G_LTE08_S_INX].Amp_TRxPath.Rx0Attn 	= 0;			//0dB
			g_PauCtrl[PAU_LTE18_S_INX].Amp_TRxPath.Rx0Attn 		= 0;			//0dB
			g_PauCtrl[PAU_LTE26_S_INX].Amp_TRxPath.Rx0Attn 		= 0;			//0dB
			g_PauCtrl[PAU_LTE26_S_INX].Amp_TRxPath.Rx1Attn 		= 0;			//0dB

			g_PauCtrl[PAU_WLTE21_S_INX].Amp_TRxPath.Flag.Rx0Attn 	= AmpUseFlagReturnFunc(PAU_WLTE21_S_INX);		
			g_PauCtrl[PAU_2G_LTE08_S_INX].Amp_TRxPath.Flag.Rx0Attn 	= AmpUseFlagReturnFunc(PAU_2G_LTE08_S_INX);	
			g_PauCtrl[PAU_LTE18_S_INX].Amp_TRxPath.Flag.Rx0Attn 	= AmpUseFlagReturnFunc(PAU_LTE18_S_INX);	
			g_PauCtrl[PAU_LTE26_S_INX].Amp_TRxPath.Flag.Rx0Attn  	= AmpUseFlagReturnFunc(PAU_LTE26_S_INX);		
			g_PauCtrl[PAU_LTE26_S_INX].Amp_TRxPath.Flag.Rx1Attn  	= AmpUseFlagReturnFunc(PAU_LTE26_S_INX);		

			if (GetiRoRcuType() == __MiBOS_IRO_MIMO)
			{
				g_PauCtrl[PAU_WLTE21_M_INX].Amp_TRxPath.Rx0Attn = 0;			//0dB
				g_PauCtrl[PAU_LTE08_M_INX].Amp_TRxPath.Rx0Attn 	= 0;			//0dB
				g_PauCtrl[PAU_LTE18_M_INX].Amp_TRxPath.Rx0Attn 	= 0;			//0dB
				g_PauCtrl[PAU_LTE26_M_INX].Amp_TRxPath.Rx0Attn 	= 0;			//0dB
				g_PauCtrl[PAU_LTE26_M_INX].Amp_TRxPath.Rx1Attn 	= 0;			//0dB
				
				g_PauCtrl[PAU_WLTE21_M_INX].Amp_TRxPath.Flag.Rx0Attn 	= AmpUseFlagReturnFunc(PAU_WLTE21_M_INX);	
				g_PauCtrl[PAU_LTE08_M_INX].Amp_TRxPath.Flag.Rx0Attn 	= AmpUseFlagReturnFunc(PAU_LTE08_M_INX);	
				g_PauCtrl[PAU_LTE18_M_INX].Amp_TRxPath.Flag.Rx0Attn 	= AmpUseFlagReturnFunc(PAU_LTE18_M_INX);	
				g_PauCtrl[PAU_LTE26_M_INX].Amp_TRxPath.Flag.Rx0Attn  	= AmpUseFlagReturnFunc(PAU_LTE26_M_INX);		
				g_PauCtrl[PAU_LTE26_M_INX].Amp_TRxPath.Flag.Rx1Attn  	= AmpUseFlagReturnFunc(PAU_LTE26_M_INX);	
			}		
			
			//Buffer Init
			g_SysSts->OduSts.PauAttnCheckCnt = 0;
			g_SysSts->OduSts.PauAttn0dBCtrlFlag = FALSE;
			g_SysSts->OduSts.PauAttn10dBCtrlFlag = FALSE;

		}
	}
#endif /* NEVER */
}

void TPLCheckFunc(void)	 	//Amp Attn Control
{
#if 1
	ST_IROStsStr *Sts = g_IRoSts;

//	if( getcalctimer(TimerTpl) >= TPL_TIME )
	{
//		TimerTpl = get_tickcount();

		if (DebugCheckFunc(DEBUG_3TH_TPL, DEBUG_2ND_TX_ENABLE)) 
			fw_dbgf( D_TH_CK, VT_GREEN "Odu_FirstRecive[%d][%d] RoType[%d] return \n" VT_END, 
				g_SysSts->OduSts.Odu_FirstRecive[DTU_SISO], g_SysSts->OduSts.Odu_FirstRecive[DTU_MIMO], GetiRoRcuType());

		if (g_SysSts->OduSts.Odu_FirstRecive[DTU_SISO] == TRUE)
		{
			TotalPwrLimitCheck(	Sts->IRoAlm.FwdAmpOnOff_WLte21_S, 			(INT8S *)&Sts->FwdPwr_WLte21_S[0], 	 			(INT8S *)&Sts->FwdOutUpperLmt_WLte21_S[0], 	
								(INT8U *) &Sts->CurrFwdOutAttn_WLte21_S, 		PAU_WLTE21_S_INX,  		g_SysSts->AmpSts.AlcTplAttn[PAU_WLTE21_S_INX]);	//2019-05-26 AMP,Mimo Standby mode  Sts->AmpStsTx0TplAttn.WLte21_S);

			TotalPwrLimitCheck(	Sts->IRoAlm.FwdAmpOnOff_2G_Lte08_S, 		(INT8S *)&Sts->FwdPwr_2G_Lte08_S[0], 			(INT8S *)&Sts->FwdOutUpperLmt_2G_Lte08_S[0], 	
								(INT8U *) &Sts->CurrFwdOutAttn_2G_Lte08_S, 		PAU_2G_LTE08_S_INX,  	g_SysSts->AmpSts.AlcTplAttn[PAU_2G_LTE08_S_INX]);	//2019-05-26 AMP,Mimo Standby mode  Sts->AmpStsTx0TplAttn._2G_Lte08_S);

			TotalPwrLimitCheck	(Sts->IRoAlm.FwdAmpOnOff_Lte18_S, 			(INT8S *)&Sts->FwdPwr_Lte18_S[0], 	 			(INT8S *)&Sts->FwdOutUpperLmt_Lte18_S[0], 	
								(INT8U *) &Sts->CurrFwdOutAttn_Lte18_S, 		PAU_LTE18_S_INX,  		g_SysSts->AmpSts.AlcTplAttn[PAU_LTE18_S_INX]);	//2019-05-26 AMP,Mimo Standby mode  Sts->AmpStsTx0TplAttn.Lte18_S);

			TotalPwrLimitCheck	(Sts->IRoAlm.FwdAmpOnOff_Lte26_S, 			(INT8S *)&Sts->FwdPwr_Lte26_20M_10M_S[0], 		(INT8S *)&Sts->FwdOutUpperLmt_Lte26_20M_10M_S[0], 	
								(INT8U *) &Sts->CurrFwdOutAttn_Lte26_20M_10M_S, PAU_LTE26_S_INX,  		g_SysSts->AmpSts.AlcTplAttn[PAU_LTE26_S_INX]);	//2019-05-26 AMP,Mimo Standby mode  Sts->AmpStsTx0TplAttn.Lte26_20M_10M_S);
		}

		if (g_SysSts->OduSts.Odu_FirstRecive[DTU_MIMO] == TRUE)
		{
			if (GetiRoRcuType() == __MiBOS_IRO_MIMO)
			{
				TotalPwrLimitCheck(	Sts->IRoAlm.FwdAmpOnOff_WLte21_M, 			(INT8S *)&Sts->FwdPwr_WLte21_M[0], 	 			(INT8S *)&Sts->FwdOutUpperLmt_WLte21_M[0], 	
									(INT8U *) &Sts->CurrFwdOutAttn_WLte21_M, 		PAU_WLTE21_M_INX,  		g_SysSts->AmpSts.AlcTplAttn[PAU_WLTE21_M_INX]);	//2019-05-26 AMP,Mimo Standby mode  Sts->AmpStsTx0TplAttn.WLte21_M);

				TotalPwrLimitCheck(	Sts->IRoAlm.FwdAmpOnOff_Lte08_M, 			(INT8S *)&Sts->FwdPwr_Lte08_M[0], 				(INT8S *)&Sts->FwdOutUpperLmt_Lte08_M[0], 	
									(INT8U *) &Sts->CurrFwdOutAttn_Lte08_M, 		PAU_LTE08_M_INX,  		g_SysSts->AmpSts.AlcTplAttn[PAU_LTE08_M_INX]);	//2019-05-26 AMP,Mimo Standby mode  Sts->AmpStsTx0TplAttn.Lte08_M);

				TotalPwrLimitCheck	(Sts->IRoAlm.FwdAmpOnOff_Lte18_M, 			(INT8S *)&Sts->FwdPwr_Lte18_M[0], 	 			(INT8S *)&Sts->FwdOutUpperLmt_Lte18_M[0], 	
									(INT8U *) &Sts->CurrFwdOutAttn_Lte18_M, 		PAU_LTE18_M_INX,  		g_SysSts->AmpSts.AlcTplAttn[PAU_LTE18_M_INX]);	//2019-05-26 AMP,Mimo Standby mode  Sts->AmpStsTx0TplAttn.Lte18_M);

				TotalPwrLimitCheck	(Sts->IRoAlm.FwdAmpOnOff_Lte26_M, 			(INT8S *)&Sts->FwdPwr_Lte26_20M_10M_M[0], 		(INT8S *)&Sts->FwdOutUpperLmt_Lte26_20M_10M_M[0], 	
									(INT8U *) &Sts->CurrFwdOutAttn_Lte26_20M_10M_M, PAU_LTE26_M_INX,  		g_SysSts->AmpSts.AlcTplAttn[PAU_LTE26_M_INX]);	//2019-05-26 AMP,Mimo Standby mode  Sts->AmpStsTx0TplAttn.Lte26_20M_10M_M);
			}
		}
	}
#endif /* NEVER */
}

void TotalPwrLimitCheck(INT8U AmpOnOff, INT8S *FwdPwr, INT8S *FwdOutLmt, INT8U *CurrFwdOutAttn, INT8U Path, INT8U FwdTplAttn)
{
	INT16S _0_5dB_Power = 0;
	INT16S _0_5dB_TPLimit = 0;
	INT16S OutPowerHighLimitLvl = 0;
	INT16S OutPowerLowLimitLvl = 0;
	INT16S AttnGap = 0;
	INT16S tAttn = FwdTplAttn;	//	2016-08-23	*FwdOutAttn;//INT8S tAttn = FwdTplAttn;	//	2016-08-23	*FwdOutAttn;
	INT16S AttCal = 0;
		
	if (g_SysSts->AmpSts.Pau1stAttnRecv[Path] == FALSE) 
	{
		if (DebugCheckFunc(DEBUG_3TH_TPL, DEBUG_2ND_TX_ENABLE)) 
			fw_dbgf( D_TH_CK, VT_RED "Path[%s] Pau1stAttnRecv[%d] return \n" VT_END, Amp_str(Path), g_SysSts->AmpSts.Pau1stAttnRecv[Path]);
		return;
	}

	//2019-09-24 AMP,Mimo Standby mode	if (FwdTplAttn > g_SysSts->AmpSts.BattExtRefTplAttn[Path]) g_SysSts->AmpSts.TPL_StartFlag[Path] = TRUE;
	if (FwdTplAttn > 0) g_SysSts->AmpSts.TPL_StartFlag[Path] = TRUE;

	if (DebugCheckFunc(DEBUG_3TH_TPL, DEBUG_2ND_TX_ENABLE)) 
		fw_dbgf( D_TH_CK, VT_YELLOW "Path[%s] AmpOnOff[%d] ATT[%d,%d,%d] Pwr[0x%x 0x%x, 0x%x 0x%x] StartFlag[%d] PauComCheckCnt[%d]\n" VT_END, Amp_str(Path), 
			AmpOnOff, *CurrFwdOutAttn, FwdTplAttn, g_SysSts->AmpSts.BattExtRefTplAttn[Path], FwdPwr[0], FwdPwr[1], FwdOutLmt[0], FwdOutLmt[1], g_SysSts->AmpSts.TPL_StartFlag[Path], g_SysSts->AmpSts.PauComCheckCnt[Path]);

	if (AmpOnOff == ENABLE)
	{
		if(g_SysSts->AmpSts.TPLCheckFalg[Path] == TRUE)
		{
			_0_5dB_Power = FwdPwr[0]*2;
			if(FwdPwr[1] / 5)_0_5dB_Power++;
			
			_0_5dB_TPLimit = FwdOutLmt[0]*2;
			if(FwdOutLmt[1] >= 5)_0_5dB_TPLimit++;
			
			OutPowerHighLimitLvl = _0_5dB_TPLimit- 2;
			OutPowerLowLimitLvl = _0_5dB_TPLimit - 4;

	///// ATTN INC 
			if(FwdTplAttn == 0)		//0dB
			{
				if(_0_5dB_Power >= _0_5dB_TPLimit)
				{
					AttnGap = _0_5dB_Power - OutPowerHighLimitLvl;
					AttnGap++;
					if (AttnGap < 0 ) AttnGap = 0;

					AttCal = (tAttn + AttnGap);
					if(AttCal > TPLMaxAttn)	tAttn = TPLMaxAttn;		//if((tAttn + AttnGap) > TPLMaxAttn)tAttn = TPLMaxAttn;
					else	tAttn += AttnGap;

					g_SysSts->AmpSts.TPL_DecStep[Path] = FALSE;
					g_SysSts->AmpSts.TPL_StartFlag[Path] = TRUE;
					*CurrFwdOutAttn = 0xFF;
				}	
			}
			else
			{
				if(_0_5dB_Power >= OutPowerHighLimitLvl)
				{
					AttnGap = _0_5dB_Power - OutPowerHighLimitLvl;
					AttnGap++;

					if (AttnGap < 0 ) AttnGap = 0;

					AttCal = (tAttn + AttnGap);			
					if(AttCal > TPLMaxAttn) tAttn = TPLMaxAttn;		//if((tAttn + AttnGap) > TPLMaxAttn)tAttn = TPLMaxAttn;
					else	tAttn += AttnGap;

					*CurrFwdOutAttn = 0xFF;
					g_SysSts->AmpSts.TPL_DecStep[Path] = FALSE;
					g_SysSts->AmpSts.TPL_StartFlag[Path] = TRUE;
				}	
			}

			if(tAttn > TPLMaxAttn)tAttn = TPLMaxAttn;

			if (DebugCheckFunc(DEBUG_3TH_TPL, DEBUG_2ND_TX_ENABLE)) 
			{
				fw_dbgf( D_TH_CK, VT_CYAN "Path[%s] CurrFwdOutAttn[%d],AttnGap[%d], tAttn[%d], Flag[%d,%d]\n" VT_END, Amp_str(Path), *CurrFwdOutAttn, AttnGap, tAttn, g_SysSts->AmpSts.TPL_DecStep[Path], g_SysSts->AmpSts.TPL_StartFlag[Path]); 
				fw_dbgf( D_TH_CK, VT_CYAN "Path[%s] _0_5dB_Power[%d],_0_5dB_TPLimit[%d]\n" VT_END,  Amp_str(Path), _0_5dB_Power, _0_5dB_TPLimit);
				fw_dbgf( D_TH_CK, VT_CYAN "Path[%s] OutPowerHighLimitLvl[%d],OutPowerLowLimitLvl[%d]\n" VT_END,  Amp_str(Path), OutPowerHighLimitLvl, OutPowerLowLimitLvl);
			}
			
			
	////// ATTN DEC
			if (g_SysSts->AmpSts.TPL_StartFlag[Path])
			{
				if((_0_5dB_Power <= OutPowerLowLimitLvl-2)&&(g_SysSts->AmpSts.TPL_DecStep[Path] == FALSE))
				{
					if((_0_5dB_Power == (OutPowerLowLimitLvl-2))&&(FwdPwr[1] % 5)){}
					else
					{
						//2016-08-23 if( (tAttn > 0) && (*FwdOutAttn > g_SysSts->AmpSts.BattExtRefTplAttn[Path]) )tAttn = tAttn-1;
						//2019-09-24 AMP,Mimo Standby mode	if( (tAttn > 0) && (FwdTplAttn > g_SysSts->AmpSts.BattExtRefTplAttn[Path]) )tAttn = tAttn-1;
						if(tAttn > 0) tAttn = tAttn-1;
						else g_SysSts->AmpSts.TPL_StartFlag[Path] = FALSE;
						g_SysSts->AmpSts.TPL_DecStep[Path] = TRUE;
						*CurrFwdOutAttn = 0xFF;
					}	
				}
				else if((_0_5dB_Power < OutPowerLowLimitLvl)&&(g_SysSts->AmpSts.TPL_DecStep[Path] == TRUE))
				{
					//2019-09-24 AMP,Mimo Standby mode	if( (tAttn > 0) && (FwdTplAttn > g_SysSts->AmpSts.BattExtRefTplAttn[Path]) )tAttn = tAttn-1;
					if(tAttn > 0) tAttn = tAttn-1;
					else g_SysSts->AmpSts.TPL_StartFlag[Path] = FALSE;
					g_SysSts->AmpSts.TPL_DecStep[Path] = TRUE; 
					*CurrFwdOutAttn = 0xFF;
				}

				if (DebugCheckFunc(DEBUG_3TH_TPL, DEBUG_2ND_TX_ENABLE)) 
				{
					fw_dbgf( D_TH_CK, VT_BLUE "Path[%s] CurrFwdOutAttn[%d],AttnGap[%d], tAttn[%d], FwdTplAttn[%d], Flag[%d,%d]\n" VT_END, Amp_str(Path), 
							*CurrFwdOutAttn, AttnGap, tAttn, FwdTplAttn, g_SysSts->AmpSts.TPL_DecStep[Path], g_SysSts->AmpSts.TPL_StartFlag[Path]); 
					fw_dbgf( D_TH_CK, VT_BLUE "Path[%s] _0_5dB_Power[%d],_0_5dB_TPLimit[%d]\n" VT_END,  Amp_str(Path), _0_5dB_Power, _0_5dB_TPLimit);
					fw_dbgf( D_TH_CK, VT_BLUE "Path[%s] OutPowerHighLimitLvl[%d],OutPowerLowLimitLvl[%d]\n" VT_END,  Amp_str(Path), OutPowerHighLimitLvl, OutPowerLowLimitLvl);
				}				

				if (*CurrFwdOutAttn != tAttn)
				{
					*CurrFwdOutAttn = tAttn;
					
#if 1	//2019-05-26 AMP,Mimo Standby mode
					g_SysSts->AmpSts.AlcTplAttn[Path] = tAttn;
#endif /* NEVER */
#ifdef NEVER	//2019-05-26 AMP,Mimo Standby mode
					if ((tAttn - g_SysSts->AmpSts.BattExtRefTplAttn[Path]) >= 0) 
					{
						g_PauCtrl[Path].Amp_TRxPath.Tx0TplAttn = tAttn;
					}
					else 																								
					{
						g_PauCtrl[Path].Amp_TRxPath.Tx0TplAttn = g_SysSts->AmpSts.BattExtRefTplAttn[Path];
					}
					g_PauCtrl[Path].Amp_TRxPath.Flag.Tx0TplAttn = AmpUseFlagReturnFunc(Path);//SET;	
#endif /* NEVER */					

					if (DebugCheckFunc(DEBUG_3TH_TPL, DEBUG_2ND_TX_ENABLE)) 
					{
						fw_dbgf( D_TH_CK, VT_MAGENTA "Path[%s] CurrFwdOutAttn[%d],AttnGap[%d], tAttn[%d], BattExtRefTplAttn[%d]\n" VT_END, Amp_str(Path), 
								*CurrFwdOutAttn, AttnGap, tAttn, g_SysSts->AmpSts.BattExtRefTplAttn[Path]); 
#if 1	//2019-05-26 AMP,Mimo Standby mode
						fw_dbgf( D_TH_CK, VT_MAGENTA "Path[%s] Tx0TplAttn Ctrl[%d], Flag[%d], AlcTplAttn[%d]\n" VT_END,  
							Amp_str(Path), g_PauCtrl[Path].Amp_TRxPath.Tx0TplAttn, g_PauCtrl[Path].Amp_TRxPath.Flag.Tx0TplAttn, g_SysSts->AmpSts.AlcTplAttn[Path]);
#endif /* NEVER */

#ifdef NEVER	//2019-05-26 AMP,Mimo Standby mode
						fw_dbgf( D_TH_CK, VT_MAGENTA "Path[%s] Tx0TplAttn Ctrl[%d], Flag[%d]\n" VT_END,  Amp_str(Path), g_PauCtrl[Path].Amp_TRxPath.Tx0TplAttn, g_PauCtrl[Path].Amp_TRxPath.Flag.Tx0TplAttn);
#endif /* NEVER */
					}	
				}
			}
			
			g_SysSts->AmpSts.TPLCheckFalg[Path] = FALSE;
			g_SysSts->AmpSts.PauComCheckCnt[Path] = 0x00;
		}
	}	
	else	//Amp Off시 유저 Attn까지 풀고 TPL 종료
	{

		if (DebugCheckFunc(DEBUG_3TH_TPL, DEBUG_2ND_TX_ENABLE)) 
		{
			fw_dbgf( D_TH_CK, VT_CYAN "1Off Path[%s] CurrFwdOutAttn[%d], tAttn[%d], BattExtRefTplAttn[%d], Flag[%d,%d]\n" VT_END, Amp_str(Path), 
				*CurrFwdOutAttn, tAttn, g_SysSts->AmpSts.BattExtRefTplAttn[Path], g_SysSts->AmpSts.TPLCheckFalg[Path], g_SysSts->AmpSts.TPL_StartFlag[Path]); 
		}		
		
		if(g_SysSts->AmpSts.TPLCheckFalg[Path] == TRUE)
		{	
			if (g_SysSts->AmpSts.TPL_StartFlag[Path])
			{
				//2019-09-24 AMP,Mimo Standby mode	if( (tAttn > 0) && (FwdTplAttn > g_SysSts->AmpSts.BattExtRefTplAttn[Path]) )tAttn = tAttn-1;
				if(tAttn > 0) tAttn = tAttn-1;
				else g_SysSts->AmpSts.TPL_StartFlag[Path] = FALSE;

				if (DebugCheckFunc(DEBUG_3TH_TPL, DEBUG_2ND_TX_ENABLE)) 
				{
					fw_dbgf( D_TH_CK, VT_CYAN "2Off Path[%s] CurrFwdOutAttn[%d], tAttn[%d], BattExtRefTplAttn[%d], Flag[%d,%d]\n" VT_END, Amp_str(Path), 
						*CurrFwdOutAttn, tAttn, g_SysSts->AmpSts.BattExtRefTplAttn[Path], g_SysSts->AmpSts.TPLCheckFalg[Path], g_SysSts->AmpSts.TPL_StartFlag[Path]); 
				}

				if (*CurrFwdOutAttn != tAttn)
				{
					*CurrFwdOutAttn = tAttn;
					//AttnCtrlFlag = FALSE;

#if 1	//2019-05-26 AMP,Mimo Standby mode
					g_SysSts->AmpSts.AlcTplAttn[Path] = tAttn;
#endif /* NEVER */
#ifdef NEVER	//2019-05-26 AMP,Mimo Standby mode
					if ((tAttn -g_SysSts->AmpSts.BattExtRefTplAttn[Path]) >= 0)  
					{
						g_PauCtrl[Path].Amp_TRxPath.Tx0TplAttn = tAttn; 
					}
					else 																								
					{
						g_PauCtrl[Path].Amp_TRxPath.Tx0TplAttn = g_SysSts->AmpSts.BattExtRefTplAttn[Path];
					}
					g_PauCtrl[Path].Amp_TRxPath.Flag.Tx0TplAttn = AmpUseFlagReturnFunc(Path);//SET;	
#endif /* NEVER */

					if (DebugCheckFunc(DEBUG_3TH_TPL, DEBUG_2ND_TX_ENABLE)) 
					{
						fw_dbgf( D_TH_CK, VT_CYAN "3Off Path[%s] CurrFwdOutAttn[%d], tAttn[%d], BattExtRefTplAttn[%d]\n" VT_END, Amp_str(Path), 
							*CurrFwdOutAttn, tAttn, g_SysSts->AmpSts.BattExtRefTplAttn[Path]); 
#if 1	//2019-05-26 AMP,Mimo Standby mode
						fw_dbgf( D_TH_CK, VT_CYAN "3Off Path[%s] Tx0TplAttn Ctrl[%d], Flag[%d], AlcTplAttn[%d]\n" VT_END,  Amp_str(Path), 
							g_PauCtrl[Path].Amp_TRxPath.Tx0TplAttn, g_PauCtrl[Path].Amp_TRxPath.Flag.Tx0TplAttn, g_SysSts->AmpSts.AlcTplAttn[Path]);
#endif /* NEVER */
							
#ifdef NEVER	//2019-05-26 AMP,Mimo Standby mode
						fw_dbgf( D_TH_CK, VT_CYAN "3Off Path[%s] Tx0TplAttn Ctrl[%d], Flag[%d]\n" VT_END,  Amp_str(Path), 
							g_PauCtrl[Path].Amp_TRxPath.Tx0TplAttn, g_PauCtrl[Path].Amp_TRxPath.Flag.Tx0TplAttn);
#endif /* NEVER */
					}						
				}
			}
			
			g_SysSts->AmpSts.TPLCheckFalg[Path] = FALSE;
			g_SysSts->AmpSts.PauComCheckCnt[Path] = 0x00;
			
		}
	}

	//2016-08-23	//*FwdOutAttn = tAttn;
}

void BipUpDate(void)
{
	INT8U  TopNodeType;
	INT8U  NullData[4];
	
	TopNodeRptCheck(NullData, &TopNodeType);
	
	if (TopNodeType == NP_ADDON_QEMHS_RCU) 
	{
		if (g_SysSts->BroadSts.AddOnBroadcastFirstRecvFlag_QEMHS == FALSE)		//상위 정보 받으면
		{
			//12-12-06 BroadcastCheckFlag = FALSE;
		}
		else
		{
			g_IRoSts->BipAlarmCnt   = g_QEiMHSBroadSts->BipAlarmCnt;
			g_IRoSts->BipSumTime[0] = g_QEiMHSBroadSts->BipSumTime[0];
			g_IRoSts->BipSumTime[1] = g_QEiMHSBroadSts->BipSumTime[1];
			g_IRoSts->EBER 		    = g_QEiMHSBroadSts->EBER;
			//12-12-06 BroadcastCheckFlag = TRUE;
		}
	}
	else if (TopNodeType == NP_ADDON_QMHS_RCU) 
	{
		if (g_SysSts->BroadSts.AddOnBroadcastFirstRecvFlag_QMHS == FALSE)
		{
			//12-12-06 BroadcastCheckFlag = FALSE;						
		}
		else
		{
			g_IRoSts->BipAlarmCnt   = g_QiMHSBroadSts->BipAlarmCnt;
			g_IRoSts->BipSumTime[0] = g_QiMHSBroadSts->BipSumTime[0];
			g_IRoSts->BipSumTime[1] = g_QiMHSBroadSts->BipSumTime[1];
			g_IRoSts->EBER 	  	    = g_QiMHSBroadSts->EBER;
			//12-12-06 BroadcastCheckFlag = TRUE;
		}
	}
}


void BipAlarmCheck(INT8U BipInx, INT8U *AID_Value)
{
	INT32U BipSumCntVal = 0;
	INT16U BipSumTimeCntVal = 0;
	INT32U BipCalVal = 0;
	INT16U EBERVal = FALSE;

	INT8U *BIPErrorCnt = NULL;
	INT8U *BipSumCnt = NULL;

	INT8U  BipAlm = NORMAL;
	INT8U  PdAlm = NORMAL;
	INT8U  PdLowLmtAlm = NORMAL;
	INT8U  SfpInsert = NORMAL;
	INT8U  DigtalBDLinkFail = NORMAL;

	if (DebugCheckFunc(DEBUG_3TH_BIP, DEBUG_2ND_TX_ENABLE))
	{
		fw_dbgf( D_TH_CK, VT_RED "[%s] BipSumTimeCntSetFlag[%d] \n" VT_END, 	Bip_Inx_str(BipInx), g_SysSts->BipSts.BipSumTimeCntSetFlag[BipInx]);
		fw_dbgf( D_TH_CK, VT_RED "[%s] BipSumTimeCnt[%d] \n" VT_END, 			Bip_Inx_str(BipInx), g_SysSts->BipSts.BipSumTimeCnt[BipInx]);
		fw_dbgf( D_TH_CK, VT_RED "[%s] BipSumCnt[%d] \n" VT_END, 				Bip_Inx_str(BipInx), g_SysSts->BipSts.BipSumCnt[BipInx]);
	}

	if (BipInx >= BIP_INX_MAX) return;

	switch(BipInx)
	{
		case BIP_INX_MAIN0:
			BIPErrorCnt 		= g_IRoSts->BIPError0Cnt;
			BipSumCnt   		= g_IRoSts->Bip0SumCnt;
			BipAlm 				= g_IRoSts->IRoAlm.Bip0Alarm;
			PdAlm 				= g_IRoSts->IRoAlm.PD0Fail;
			PdLowLmtAlm 		= g_IRoSts->IRoAlm.PD0LowerLmt;
			SfpInsert 			= g_IRoSts->SfpInsertMain;		
			DigtalBDLinkFail 	= g_IRoSts->IRoAlm.DigtalBDLinkFail;
		break;
		case BIP_INX_EXT0:
			BIPErrorCnt 		= g_IRoSts->ExtBIPError0Cnt;
			BipSumCnt   		= g_IRoSts->ExtBip0SumCnt;
			BipAlm 				= g_IRoSts->IRoAlm.ExtBip0Alarm;
			PdAlm 				= g_IRoSts->IRoAlm.ExtPD0Fail;
			PdLowLmtAlm 		= g_IRoSts->IRoAlm.ExtPD0LowerLmt;
			SfpInsert 			= g_IRoSts->SfpInsertExt0;					
			DigtalBDLinkFail 	= g_IRoSts->IRoAlm.DigtalBDLinkFail;
		break;
#ifdef NEVER	//2016-08-26 check?
		case BIP_INX_EXT1:
			BIPErrorCnt 		= g_IRoSts->ExtBIPError1Cnt;
			BipSumCnt   		= g_IRoSts->ExtBip1SumCnt;
			BipAlm 				= g_IRoSts->IRoAlm.ExtBip1Alarm;
			PdAlm 				= g_IRoSts->IRoAlm.ExtPD1Fail;
			PdLowLmtAlm 		= g_IRoSts->IRoAlm.ExtPD1LowerLmt;
			SfpInsert 			= (g_IRoSts->SfpInsertExt1 & 0xC0);					
			DigtalBDLinkFail 	= g_IRoSts->IRoAlm.DigtalBDLinkFail;
		break;
		case BIP_INX_EXT2:
			BIPErrorCnt 		= g_IRoSts->ExtBIPError2Cnt;
			BipSumCnt   		= g_IRoSts->ExtBip2SumCnt;
			BipAlm 				= g_IRoSts->IRoAlm.ExtBip2Alarm;
			PdAlm 				= g_IRoSts->IRoAlm.ExtPD2Fail;
			PdLowLmtAlm 		= g_IRoSts->IRoAlm.ExtPD2LowerLmt;
			SfpInsert 			= (g_IRoSts->SfpInsertExt2 & 0xC0);					
			DigtalBDLinkFail 	= g_IRoSts->IRoAlm.DigtalBDLinkFail_M;
		break;
#endif /* NEVER */

		default:
			return;
		break;

	}

	if ( (BIPErrorCnt == NULL) || (BipSumCnt == NULL) ) return ;


	if (g_SysSts->BipSts.BipSumTimeCntSetFlag[BipInx] == FALSE)
	{
		BipUpDate();
		
		g_SysSts->BipSts.BipSumTimeCnt[BipInx] = ((g_IRoSts->BipSumTime[0]<< 8) + g_IRoSts->BipSumTime[1])*2;		//500mS, Common 
		g_SysSts->BipSts.BipSumCnt[BipInx] = 0;

		//USART1Printf("Init BipSumTimeCnt[%d],BipSumTimeCntSetFlag[%d]\n",BipSumTimeCnt,BipSumTimeCntSetFlag);
		if (DebugCheckFunc(DEBUG_3TH_BIP, DEBUG_2ND_TX_ENABLE))
		{
			fw_dbgf( D_TH_CK, VT_GREEN "[%s] Init BipSumTimeCnt[%d],BipSumTimeCntSetFlag[%d]\n", VT_END, 
				Bip_Inx_str(BipInx), g_SysSts->BipSts.BipSumTimeCnt[BipInx], g_SysSts->BipSts.BipSumTimeCntSetFlag[BipInx]);
		}

		if (g_SysSts->BipSts.BipSumTimeCnt[BipInx] == 0)
		{
			g_SysSts->BipSts.BipSumTimeCnt[BipInx] = 1;
		}

		g_SysSts->BipSts.BipSumTimeCntSetFlag[BipInx] = TRUE;
	}

	
	memcpy(BIPErrorCnt, AID_Value, 2);
	BipSumCntVal = ((BIPErrorCnt[0]<< 8) + BIPErrorCnt[1]);

	if (DebugCheckFunc(DEBUG_3TH_BIP, DEBUG_2ND_TX_ENABLE))
	{
		fw_dbgf( D_TH_CK, VT_MAGENTA "[%s] AID_Value[0x%X][0x%X]\n" VT_END, 	Bip_Inx_str(BipInx), AID_Value[0], AID_Value[1]);
		fw_dbgf( D_TH_CK, VT_MAGENTA "[%s] BipSumCntVal[%d] \n" VT_END, 		Bip_Inx_str(BipInx), BipSumCntVal);
	}

	if (g_SysSts->BipSts.BipSumTimeCnt[BipInx] > 0)
	{
		g_SysSts->BipSts.BipSumTimeCnt[BipInx]--;
		g_SysSts->BipSts.BipSumCnt[BipInx] += BipSumCntVal;
	}

	if (DebugCheckFunc(DEBUG_3TH_BIP, DEBUG_2ND_TX_ENABLE))
	{
		fw_dbgf( D_TH_CK, VT_MAGENTA "[%s] BipSumTimeCnt[%d] \n" VT_END, 	Bip_Inx_str(BipInx), g_SysSts->BipSts.BipSumTimeCnt[BipInx]);
		fw_dbgf( D_TH_CK, VT_MAGENTA "[%s] BipSumCnt[%d] \n" VT_END, 		Bip_Inx_str(BipInx), g_SysSts->BipSts.BipSumCnt[BipInx]);
		fw_dbgf( D_TH_CK, VT_MAGENTA "[%s] EBER[%d] \n" VT_END, 			Bip_Inx_str(BipInx), g_IRoSts->EBER);
	}			

	//카운터 종료, Alarm 체크 여부
	{
		if (g_SysSts->BipSts.BipSumTimeCnt[BipInx] == 0)
		{
			BipSumTimeCntVal = ((g_IRoSts->BipSumTime[0]<< 8) + g_IRoSts->BipSumTime[1]);//*2;		//500mS 

			BipCalVal = g_SysSts->BipSts.BipSumCnt[BipInx];
			
			EBERVal = EBERReturnVal(g_IRoSts->EBER);

			if (DebugCheckFunc(DEBUG_3TH_BIP, DEBUG_2ND_TX_ENABLE))
			{
				fw_dbgf( D_TH_CK, VT_YELLOW "[%s] BipSumTimeCntVal[%d] \n" VT_END, 	Bip_Inx_str(BipInx), BipSumTimeCntVal);
				fw_dbgf( D_TH_CK, VT_YELLOW "[%s] BipCalVal[%d] \n" VT_END, 		Bip_Inx_str(BipInx), BipCalVal);
				fw_dbgf( D_TH_CK, VT_YELLOW "[%s] EBERVal[%d] \n" VT_END, 			Bip_Inx_str(BipInx), EBERVal);
			}		

			if (EBERVal == _UNUSE)		//Clear
			{
				BipAlm = NORMAL;
				g_SysSts->BipSts.CurrBipAlarm[BipInx] = g_SysSts->BipSts.BipAlarm[BipInx];
				g_SysSts->BipSts.BipSumTimeCntSetFlag[BipInx] = FALSE;
				memset(BipSumCnt, 0x00, 4);		
			}
			else
			{
				BipSumCnt[0] = (BipCalVal >> 24);
				BipSumCnt[1] = (BipCalVal >> 16);
				BipSumCnt[2] = (BipCalVal >> 8);
				BipSumCnt[3] = BipCalVal;

				if (DebugCheckFunc(DEBUG_3TH_BIP, DEBUG_2ND_TX_ENABLE))
				{
					fw_dbgf( D_TH_CK, VT_BLUE "[%s] BipCalVal[%d] \n" VT_END, 		 Bip_Inx_str(BipInx), BipCalVal);
					fw_dbgf( D_TH_CK, VT_BLUE "[%s] PDFail[%d] \n" VT_END, 			 Bip_Inx_str(BipInx), PdAlm );
					fw_dbgf( D_TH_CK, VT_BLUE "[%s] PDLowerLmt[%d] \n" VT_END, 		 Bip_Inx_str(BipInx), PdLowLmtAlm );
					fw_dbgf( D_TH_CK, VT_BLUE "[%s] SfpInsert[0x%X] \n" VT_END, 	 Bip_Inx_str(BipInx), SfpInsert );
					fw_dbgf( D_TH_CK, VT_BLUE "[%s] DigtalBDFail[%d] \n" VT_END, 	 Bip_Inx_str(BipInx), g_IRoSts->IRoAlm.DigtalBDFail);
					fw_dbgf( D_TH_CK, VT_BLUE "[%s] DigtalBDLinkFail[%d] \n" VT_END, Bip_Inx_str(BipInx), g_IRoSts->IRoAlm.DigtalBDLinkFail);
				}	
						
				if ((g_SysSts->BipSts.BipSumCnt[BipInx] / BipSumTimeCntVal) >= EBERVal)
				{
					if ((PdAlm == ALARM) || (PdLowLmtAlm == ALARM) || (g_IRoSts->IRoAlm.DigtalBDFail == ALARM) || 
						((SfpInsert & 0xC0) != 0x00) || (DigtalBDLinkFail == ALARM))
					{
						BipAlm = NORMAL;
						g_SysSts->BipSts.BipAlarm[BipInx] = NORMAL;
					}	
					else g_SysSts->BipSts.BipAlarm[BipInx] = ALARM;
				}
				else 
				{
					g_SysSts->BipSts.BipAlarm[BipInx] = NORMAL;
				}	
				
				g_SysSts->BipSts.BipSumTimeCntSetFlag[BipInx] = FALSE;

				if (DebugCheckFunc(DEBUG_3TH_BIP, DEBUG_2ND_TX_ENABLE))
				{
					fw_dbgf( D_TH_CK, VT_BLUE "[%s] BipSumTimeCntSetFlag[%d] \n" VT_END, Bip_Inx_str(BipInx), g_SysSts->BipSts.BipSumTimeCntSetFlag[BipInx]);
					fw_dbgf( D_TH_CK, VT_BLUE "[%s] BipAlarmCnt[%d] \n" VT_END, 		 Bip_Inx_str(BipInx), g_IRoSts->BipAlarmCnt);
				}	

				
				if (g_IRoSts->BipAlarmCnt == 1)
				{
					if ((PdAlm == ALARM) || (PdLowLmtAlm == ALARM) || (g_IRoSts->IRoAlm.DigtalBDFail == ALARM) || 
						((SfpInsert & 0xC0) != 0x00) || (DigtalBDLinkFail == ALARM))
					{
						BipAlm = NORMAL;
						g_SysSts->BipSts.BipAlarm[BipInx] = NORMAL;
					}						
					else BipAlm = g_SysSts->BipSts.BipAlarm[BipInx];
					
					g_SysSts->BipSts.CurrBipAlarm[BipInx] = g_SysSts->BipSts.BipAlarm[BipInx];


					if (DebugCheckFunc(DEBUG_3TH_BIP, DEBUG_2ND_TX_ENABLE))
					{
						fw_dbgf( D_TH_CK, VT_BLUE "[%s] 1Bip0Alarm[%d] \n" VT_END, Bip_Inx_str(BipInx), g_SysSts->BipSts.BipAlarm[BipInx]);
					}								
				}
				else
				{
					if (g_SysSts->BipSts.BipAlarm[BipInx] == NORMAL)
					{
						BipAlm = NORMAL;
						g_SysSts->BipSts.BipSumAlarmCnt[BipInx] = 0;	//Clear
					}
					else 
					{
						if (DebugCheckFunc(DEBUG_3TH_BIP, DEBUG_2ND_TX_ENABLE))
						{
							fw_dbgf( D_TH_CK, VT_BLUE "[%s] CurrBip0Alarm[%d] \n" VT_END, Bip_Inx_str(BipInx), g_SysSts->BipSts.CurrBipAlarm[BipInx]);
							fw_dbgf( D_TH_CK, VT_BLUE "[%s] 2Bip0Alarm[%d] \n" VT_END, 	  Bip_Inx_str(BipInx), g_SysSts->BipSts.BipAlarm[BipInx]);
						}	
					
						if(g_SysSts->BipSts.CurrBipAlarm[BipInx] == g_SysSts->BipSts.BipAlarm[BipInx])		//카운터 체크 틀리면.
						{
							g_SysSts->BipSts.BipSumAlarmCnt[BipInx]++;

							if (DebugCheckFunc(DEBUG_3TH_BIP, DEBUG_2ND_TX_ENABLE))
							{
								fw_dbgf( D_TH_CK, VT_BLUE "[%s] BipSumAlarmCnt[%d] \n" VT_END, 	Bip_Inx_str(BipInx), g_SysSts->BipSts.BipSumAlarmCnt[BipInx]);
								fw_dbgf( D_TH_CK, VT_BLUE "[%s] BipAlarmCnt[%d] \n" VT_END, 	Bip_Inx_str(BipInx), g_IRoSts->BipAlarmCnt);
							}			
							
							if(g_SysSts->BipSts.BipSumAlarmCnt[BipInx] >= (g_IRoSts->BipAlarmCnt-1))
							{
								g_SysSts->BipSts.BipSumAlarmCnt[BipInx] = 0;

								if ((PdAlm == ALARM) || (PdLowLmtAlm == ALARM) || (g_IRoSts->IRoAlm.DigtalBDFail == ALARM) || 
									((SfpInsert & 0xC0) != 0x00) || (DigtalBDLinkFail == ALARM))
								{
									BipAlm = NORMAL;
									g_SysSts->BipSts.BipAlarm[BipInx] = NORMAL;
								}						
								else BipAlm = g_SysSts->BipSts.BipAlarm[BipInx];
							}
						}
						else
						{
							g_SysSts->BipSts.BipSumAlarmCnt[BipInx] = 0;
						}
					}
				}
				g_SysSts->BipSts.CurrBipAlarm[BipInx] = g_SysSts->BipSts.BipAlarm[BipInx];		
			}
		}


		if (DebugCheckFunc(DEBUG_3TH_BIP, DEBUG_2ND_TX_ENABLE))
		{
			fw_dbgf( D_TH_CK, VT_CYAN "[%s] PDFail[%d] \n" VT_END, 			 Bip_Inx_str(BipInx), PdAlm );
			fw_dbgf( D_TH_CK, VT_CYAN "[%s] PDLowerLmt[%d] \n" VT_END, 		 Bip_Inx_str(BipInx), PdLowLmtAlm );
			fw_dbgf( D_TH_CK, VT_CYAN "[%s] SfpInsert[0x%X] \n" VT_END, 	 Bip_Inx_str(BipInx), SfpInsert );
			fw_dbgf( D_TH_CK, VT_CYAN "[%s] DigtalBDFail[%d] \n" VT_END, 	 Bip_Inx_str(BipInx), g_IRoSts->IRoAlm.DigtalBDFail);
			fw_dbgf( D_TH_CK, VT_CYAN "[%s] DigtalBDLinkFail[%d] \n" VT_END, Bip_Inx_str(BipInx), g_IRoSts->IRoAlm.DigtalBDLinkFail);
		}		
				

		if ((PdAlm == ALARM) || (PdLowLmtAlm == ALARM) || (g_IRoSts->IRoAlm.DigtalBDFail == ALARM) || 
			((SfpInsert & 0xC0) != 0x00) || (DigtalBDLinkFail == ALARM))
		{
			BipAlm = NORMAL;
			memset(BipSumCnt, 0x00, 4);
		}				
	}

	switch(BipInx)
	{
		case BIP_INX_MAIN0:
			g_IRoSts->IRoAlm.Bip0Alarm = BipAlm;
		break;
		case BIP_INX_EXT0:
			g_IRoSts->IRoAlm.ExtBip0Alarm = BipAlm;
		break;
#ifdef NEVER	//2016-08-26 check?
		case BIP_INX_EXT1:
			g_IRoSts->IRoAlm.ExtBip1Alarm = BipAlm;
		break;
		case BIP_INX_EXT2:
			g_IRoSts->IRoAlm.ExtBip2Alarm = BipAlm;
		break;
#endif /* NEVER */
	}
}

