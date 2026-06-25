#include "common_header.h"
#include "agent_define.h"
#include "agent_common_header.h"
#include "agent.h"


/*////////////////////////////////////////////////////////////////////////////*/
/*////////////////////////////////////////////////////////////////////////////*/
/*////////////////////////////////////////////////////////////////////////////*/
/* -------------------------------------------------------------------------- */
/* Definition                                                                 */
#define LOCAL_AGENT_NAME  "PSU"
#define LOCAL_AGENT_INDEX AGENT_PSU
#define D_ITEM            D_PSU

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
int PSU_Start( ST_QUEUE ** ppQueue, ST_Function_Table ** fun_tbl )
{
	return Local_Start( ppQueue, fun_tbl );
}

int PSU_Stop( void )
{
	return Local_Stop( );
}

int PSU_Stop_Signal( void )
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
#define PSU_LINK_FIAL_CNT	50		//2016-09-02	1Min	20
#define PSU_INIT_SET_TIME	(Time1Sec*5)
#define PSU_SEND_POLL_TIME  (Time100mSec*5)

//PSU Command
#define PSU_STATUS_CMD					0x0052		// 'R'
#define PSU_IN_VOLT1_SET_CMD			0x4931		// 'I''1'
#define PSU_IN_VOLT2_SET_CMD			0x4932		// 'I''2'
#define PSU_OUT_29_2_VOLT1_SET_CMD		0x4F31		// 'O''1'
#define PSU_OUT_5_6_VOLT2_SET_CMD		0x4F32		// 'O''2'
#define PSU_BATT_VOLT_CMD				0x0054		// 'T'
#define PSU_OUT_CURRENT_SET_CMD			0x5131		// 'Q''1'
#define PSU_OUT_CURRENT_ZERO_SET_CMD	0x5130		// 'Q''0'
#define PSU_OUT_5_6_RIP_VOLT_SET_CMD	0x004D		// 'M'
#define PSU_TIME_SET_CMD				0x004B		// 'K'
#define PSU_GREEN_MODE_ON_OFF_CMD		0x0047		// 'G'
#define PSU_POWER_INIT_CMD				0x004C		// 'L'
#define PSU_TEST_MODE_CMD				0x0054		// 'T'


/* -------------------------------------------------------------------------- */
/* Local Variables Definition                                                 */



/* -------------------------------------------------------------------------- */
/* Local Functions Definition                                                 */

void PSU_Send_Check( void );
void PSU_Recv_Check( void );
int PSU_ProtocolRxTimeOutCheck( ST_AmpProtocolPtr * nPtr, INT32U target_time );
INT8U PSU_WRCS_ComCheck(ST_AmpProtocolPtr * nPtr, ST_Node_Packet * node_packet );
void PsuIroStsSend(ST_AmpProtocolPtr *nPtr);
INT8U PSUCommCtrlSendCheck(ST_AmpProtocolPtr *nPtr);
INT8U IsItPSUCommSent(void);
void IncPSUCommSendCnt(void);
void DecPSUCommSendCnt(void);
void PSUCommLinkFailRst(void);
void PSUCommLinkFailCheck(void);
void PsuComCtrlDataCopy(ST_PSU_ASC_STATUS *Ptr);
INT8U PSUInfoDataCopy(ST_AmpProtocolPtr * nPtr);
void PsuFanCtrlCheck(void);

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
	g_PsuPtr->InitTimer  	= get_tickcount();
	g_PsuPtr->InitTimerLmt  = PSU_INIT_SET_TIME;

	g_PsuPtr->InitSetFlag   = FALSE;
	g_PsuPtr->InitSetCnt    = 0;			//2015-05-15

	g_SysSts->PsuSts.SendCnt = 100;						//2015-04-06
	g_SysSts->PsuSts.RxTimeOutVal = RECV_TIME_OVER;		//2015-04-06

	g_SysSts->PsuSts.InformationStatusRqstCnt = 20;

	g_SysSts->PsuGiroUse = _UNUSE;		//2020-05-27 20pncr  _USE = gIRO, _UNUSE = iro

}

static void Local_Routine( void )
{

	//semgrep

	if(g_SysSts->DLSts.DownloadFlag.Psu)	
	{
		PSU_Recv_Check();	
	}
	else	// No Download
	{
		PSU_Recv_Check();	
		PSU_Send_Check();	
	}

	//압축 DownLoad 
	Self_DL_AMPImageSendDownLoadFunc(C_DL_MDL_PSU_INX);
}


void PSU_Send_Check( void )
{
	ST_AmpProtocolPtr 	*nPtr  = g_PsuPtr;
	INT8U NullData = 0;

	nPtr->SendNodeType = NP_PSU;			//Send Node Type

	if( getcalctimer(nPtr->tx_timer) >= PSU_SEND_POLL_TIME )
	{
		nPtr->tx_timer = get_tickcount();

		if (DebugCheckFunc(NP_PSU, DEBUG_2ND_TX_ENABLE)) fw_dbgf( D_POLL, "Send PSU SendNodeType[%d], IsItPSUCommSent[%d]\n", nPtr->SendNodeType, IsItPSUCommSent());

		if (IsItPSUCommSent() == 0)
		{
			IncPSUCommSendCnt();
			
			if(!PSUCommCtrlSendCheck(nPtr))
			{		
				if((!g_SysSts->PsuSts.FirstReciveFlag) || (g_SysSts->PsuSts.InformationStatusRqstCnt == 20))	//2016-05-24	> 20))
				{
					if (DebugCheckFunc(NP_PSU, DEBUG_2ND_TX_ENABLE)) nPtr->AMPSend.debug_st = ON;
					AMP_ProDataAckTx(PSU_IRO_DST_ID, 0, &NullData, 0, PsuInformStsRQST, nPtr);
					//2016-09-06	nPtr->AMPSend.debug_st = OFF;	
					g_SysSts->PsuSts.InformationStatusRqstCnt = 0;
				}
				else
				{
					if (DebugCheckFunc(NP_PSU, DEBUG_2ND_TX_ENABLE)) nPtr->AMPSend.debug_st = ON;
					PsuIroStsSend(nPtr);
					//2016-09-06	nPtr->AMPSend.debug_st = OFF;
					g_SysSts->PsuSts.InformationStatusRqstCnt++;
				}
			}	
			PSUCommLinkFailCheck();
		}
	}
}

void PSU_Recv_Check( void )
{
	INT32U Ret = 0;
	//INT16U i = 0;
	int nReturn = ERR_FAIL;
	NODE_PACKET_TYPE RecvNodePacket = NP_PSU;
	ST_Node_Packet  *recv_packet = NULL;
	ST_AmpProtocolPtr 	*nPtr  = g_PsuPtr;

	
	nReturn = transport_recv( &s_pQueue                 , 
					          RecvNodePacket            ,     
					          &recv_packet              );
					          
	if ( ERR_SUCCESS == nReturn )
	{
		if (DebugCheckFunc(NP_PSU, DEBUG_2ND_RX_ENABLE))
		{
			//fw_dbgf( D_TH_CK, "nodetype[%d], Length[%d] \n", recv_packet->node.np_type, recv_packet->packet->length);
			fw_dbgf( D_TH_CK, "Recv np_type[%s], Length[%d] \n", Node_type_str(recv_packet->node.np_type), recv_packet->packet->length);
			//for(i=0; i < recv_packet->packet->length; i++) fw_dbg( D_TH_CK, "%02x ", (INT8U)recv_packet->packet->buf[i]);
			fw_dbghf( D_INFO, (BYTE*)&recv_packet->packet->buf[0], recv_packet->packet->length, 8, "" );
			fw_dbgf( D_TH_CK, "Recv Data End \n");
		}

		Ret = AMP_ProtocolCheck( recv_packet->packet->length, (INT8U* )&recv_packet->packet->buf[0], nPtr);

		if (Ret == TRUE)
		{
			if (DebugCheckFunc(RecvNodePacket, DEBUG_2ND_RX_ENABLE)) fw_dbgf( D_COM_CK, "PSU_ProtocolCheck[%d] \n", Ret);

			nPtr->SendNodeType = recv_packet->node.np_type;
			nPtr->addr = recv_packet->node.addr;

			if (PSU_WRCS_ComCheck(nPtr, recv_packet))
			{
				//PSUCommLinkFailCheck();
				//2016-08-12	g_SysSts->PsuSts.FirstReciveFlag = TRUE;
				PSUCommLinkFailRst();
				
			}
			DecPSUCommSendCnt();
			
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
		// fw_dbgf( D_INFO, "NODE_PACKET_SERIAL_GUI Return [%d] \n", nReturn);
		if( PSU_ProtocolRxTimeOutCheck( nPtr, g_SysSts->PsuSts.RxTimeOutVal ) == ERR_TIMEOUT )
		{
			if (DebugCheckFunc(RecvNodePacket, DEBUG_2ND_RX_ENABLE)) fw_dbgf( D_ERR, VT_RED" PSU Recv Time out... \n"VT_END);
			DecPSUCommSendCnt();
		}
		sys_sleep(1);
	}
}

int PSU_ProtocolRxTimeOutCheck( ST_AmpProtocolPtr * nPtr, INT32U target_time )
{
	if(nPtr->rx_timer_check == TRUE)
	{
		if(getcalctimer(nPtr->rx_timer) >= target_time)
		{
			nPtr->rx_timer_check = FALSE;
			nPtr->stx_cnt = 0;
			nPtr->recv_step = AMP_STX_CHECK;
			return ERR_TIMEOUT;
		}		
	}
	return ERR_SUCCESS;
}

INT8U PSU_WRCS_ComCheck(ST_AmpProtocolPtr * nPtr, ST_Node_Packet * node_packet )
{
	INT8U Ret = TRUE;
	INT16U AmpSendFrameCnt = 0;
	INT16U AmpTotalFrame = 0;
	INT8U  reComm = 0;
	INT16U tmpFrame = 0;
	
	g_SysSts->PsuSts.FirstReciveFlag = TRUE;
	ST_PAUFrame * Recv = &nPtr->AMPRecv;
	
    //ST_BodyFrame *rBody = &Recv->BodyFrame[0];

    INT16U Comm = AMP_WhatRxComm(Recv);

	if (DebugCheckFunc(NP_PSU, DEBUG_2ND_RX_ENABLE)) fw_dbgf( D_COM_CK, "Comm[0x%x] \n", Comm);

	switch(Recv->SrcID)
	{
		case PSU_IRO_DST_ID:
			//SrcID OK
		break;
		
		default:
			if (DebugCheckFunc(NP_PSU, DEBUG_2ND_RX_ENABLE))fw_dbgf( D_ERR, "Recv Src ID Error[%d]\n", Recv->SrcID);
			return FALSE;
		break;
	}

	switch(Comm)
	{
		case PsuStatusRSPS:
		case GreenModeCtrlRSPS:
		case FanRpmCtrlRSPS:
		case PsuPwrInitRSPS:	
		case PsuFanCtlRQST:	
			PsuComCtrlDataCopy((ST_PSU_ASC_STATUS *)&Recv->Data[0]);
			g_SysSts->PsuSts.FirstReciveFlag = TRUE;

			if (g_SysSts->PsuSts.MdlCtrlFlag == TRUE) g_SysSts->PsuSts.MdlCtrlFlag = FALSE;	//2016-09-09
		break;

		case PsuInformStsRSPS:
		case PsuInformCtrlRSPS:
			if (Comm == PsuInformCtrlRSPS) 	g_SysSts->PsuSts.InventoryCtrlFlag = FALSE;
			PSUInfoDataCopy(nPtr);
		break;	
	
		case FwUpdateQue:
			g_SysSts->FwApplyNackVal[FW_APPLY_PSU_INX] = Recv->Data[0];
			g_SysSts->FwApplyFlag[FW_APPLY_PSU_INX] = TRUE;
		break;
			//2014-02-21 Self Download Test

		//2015-10-30
		case AmpFwUpdateQue:
			g_SysSts->FwApplyNackVal[FW_APPLY_PSU_INX] = Recv->Data[0];
			g_SysSts->FwApplyFlag[FW_APPLY_PSU_INX] = TRUE;

			if (g_SysSts->FwApplyNackVal[FW_APPLY_PSU_INX] == ACK)
			{
				g_SysSts->FwUpdateSts.AmpApplyTimeSec[FW_APPLY_PSU_INX] = (g_SysSts->FwUpdateSts.TimeRecvVal * 60) + 10;		//60 : 1Min, 10 : 10Sec
				g_SysSts->FwUpdateSts.AmpApplyFlag[FW_APPLY_PSU_INX] = TRUE;
			}
			else
			{
				g_SysSts->FwUpdateSts.AmpApplyFlag[FW_APPLY_PSU_INX] = FALSE;
				g_SysSts->FwUpdateSts.AmpApplyTimeSec[FW_APPLY_PSU_INX] = 0xFF;
			}


			if (DebugCheckFunc(NP_PSU, DEBUG_2ND_RX_ENABLE))
			{
				fw_dbgf( D_ERR, VT_GREEN "Amp FwApplyNackVal = [%d]\n" VT_END,  g_SysSts->FwApplyNackVal[FW_APPLY_PSU_INX]);
				fw_dbgf( D_ERR, VT_GREEN "Amp FwApplyFlag = [%d]\n" VT_END,  g_SysSts->FwApplyFlag[FW_APPLY_PSU_INX]);
			}
			
		break;

		case AmpDownloadCMD_UpdateTime:	
		case AmpDownloadCMD:
		{
			if (DebugCheckFunc(nPtr->RecvNodeType, DEBUG_2ND_RX_ENABLE)) fw_dbgf( D_ERR, VT_GREEN "AmpDownloadCMD Psu DownloadStateRO[%d]\n" VT_END, g_IRoSts->DownloadStateRO);


	//semgrep


			if (g_SysSts->DLSts.RCUZIP_Download[C_DL_MDL_PSU_INX] != TRUE)
			{
				//2015-10-30	///reComm = Recv->Command + 0x70; 

				if (Comm == AmpDownloadCMD_UpdateTime)
				{
					if (nPtr->AMPRecv.Data[0] == 0x00)	
					{
						g_SysSts->PsuSts.FwApplyCmdRecvFlag = TRUE;
					}
					else	//Auto Reset
					{
						g_SysSts->PsuSts.FwApplyCmdRecvFlag = FALSE;
					}
				}
				else
				{
					g_SysSts->PsuSts.FwApplyCmdRecvFlag = FALSE;
				}

				
				reComm = AmpDlCmdToWrcsDlCmd(Recv->Command); 
				de_CONV_PAU_ProDataAckTx( &nPtr->AMPRecv, reComm, SetDirection(DIRECTION_DOWNLOAD, 0, TRUE));
			}
			else //C_DL
			{
				g_SysSts->AmpSts.FwApplyCmdRecvFlag[C_DL_MDL_PSU_INX] = FALSE;
				if (Recv->Data[0] == ACK)
				{
					g_Self_DL_Sts[C_DL_MDL_PSU_INX].SelfErrCnt = 0;
					
					if (g_Self_DL_Sts[C_DL_MDL_PSU_INX].SelfStep == SELF_DL_CMD2_SEND)
					{
						g_Self_DL_Sts[C_DL_MDL_PSU_INX].SelfStep = SELF_DL_DATA_SEND;
					}
					else
					{
						g_Self_DL_Sts[C_DL_MDL_PSU_INX].SelfStep = SELF_DL_CMD1_CONFIRM_SEND;
					}
					//g_Self_DL_Sts[C_DL_MDL_PSU_INX].SetTime = Time1mSec;				
					TimerRegist(TimerPsu_SelfDownload, Time1mSec); 
					//USART1Printf("Recv AmpDownloadCMD [%d]\n",AmpImageSelfStep);
					if (DebugCheckFunc(DEBUG_3TH_COMPRESS_DOWNLOAD, DEBUG_2ND_RX_ENABLE)) fw_dbgf( D_ERR, VT_GREEN "AmpDownloadCMD Psu SelfStep[%d] \n" VT_END,  g_Self_DL_Sts[C_DL_MDL_PSU_INX].SelfStep);
				}
			}
		}
		break;		
		
		case AmpDownloadCMDConfirm:
		{
			if (DebugCheckFunc(nPtr->RecvNodeType, DEBUG_2ND_RX_ENABLE)) fw_dbgf( D_ERR, VT_GREEN "AmpDownloadCMDConfirm Psu DownloadStateRO[%d]\n" VT_END,  g_IRoSts->DownloadStateRO);


	//semgrep


			if (g_SysSts->DLSts.RCUZIP_Download[C_DL_MDL_PSU_INX] != TRUE)
			{
				//2015-10-30	reComm = Recv->Command + 0x70;
				reComm = AmpDlCmdToWrcsDlCmd(Recv->Command); 

				de_CONV_PAU_ProDataAckTx( &nPtr->AMPRecv, reComm, SetDirection(DIRECTION_DOWNLOAD, 0, TRUE));
			}
			else //C_DL
			{
				if (Recv->Data[0] == ACK)
				{
					g_Self_DL_Sts[C_DL_MDL_PSU_INX].SelfErrCnt = 0;
					g_Self_DL_Sts[C_DL_MDL_PSU_INX].SelfStep =  SELF_DL_CMD2_SEND;
					//g_Self_DL_Sts[C_DL_MDL_PSU_INX].SetTime = Time1mSec;				
					TimerRegist(TimerPsu_SelfDownload, Time1mSec); 
					if (DebugCheckFunc(DEBUG_3TH_COMPRESS_DOWNLOAD, DEBUG_2ND_RX_ENABLE)) fw_dbgf( D_ERR, VT_GREEN "AmpDownloadCMDConfirm Psu SelfStep[%d] \n" VT_END, g_Self_DL_Sts[C_DL_MDL_PSU_INX].SelfStep);
				}	
			}
		}
		break;

		case AmpDownLoadData:	
		{
			if (DebugCheckFunc(nPtr->RecvNodeType, DEBUG_2ND_RX_ENABLE)) fw_dbgf( D_ERR, VT_GREEN "AmpDownLoadData Psu DownloadStateRO[%d]\n" VT_END, g_IRoSts->DownloadStateRO);


	//semgrep


			if (g_SysSts->DLSts.RCUZIP_Download[C_DL_MDL_PSU_INX] != TRUE)
			{
				//2015-10-30reComm = Recv->Command + 0x70;
				reComm = AmpDlCmdToWrcsDlCmd(Recv->Command); 
				
				de_CONV_PAU_ProDataAckTx( &nPtr->AMPRecv, reComm, SetDirection(DIRECTION_DOWNLOAD, 0, TRUE));
			}
			else //C_DL
			{
				//INT16U tmpFrame = 0;
				
				tmpFrame  = Recv->Data[1] << 8;
				tmpFrame |= Recv->Data[2] << 0;
					
				if(Recv->Data[0] == ACK)
				{
					if ((tmpFrame !=0) && (tmpFrame !=0xFFFF))
					{
						g_Self_DL_Sts[C_DL_MDL_PSU_INX].SendFrameCnt = tmpFrame;
					}

					g_Self_DL_Sts[C_DL_MDL_PSU_INX].SelfErrCnt = 0;
					
					AmpSendFrameCnt = g_Self_DL_Sts[C_DL_MDL_PSU_INX].SendFrameCnt;
					AmpSendFrameCnt++;
					g_Self_DL_Sts[C_DL_MDL_PSU_INX].SendFrameCnt = AmpSendFrameCnt;
					
					AmpTotalFrame = g_Self_DL_Sts[C_DL_MDL_PSU_INX].TotalFrame;
					
					if (AmpTotalFrame == AmpSendFrameCnt)
					{
						g_Self_DL_Sts[C_DL_MDL_PSU_INX].SelfStep = SELF_DL_DATA_CONFIRM_SEND;
					}
					else
					{
						g_Self_DL_Sts[C_DL_MDL_PSU_INX].SelfStep = SELF_DL_DATA_SEND;
					}				
					//g_Self_DL_Sts[C_DL_MDL_PSU_INX].SetTime = Time1mSec;		
					TimerRegist(TimerPsu_SelfDownload, Time1mSec); 
					if (DebugCheckFunc(DEBUG_3TH_COMPRESS_DOWNLOAD, DEBUG_2ND_RX_ENABLE)) fw_dbgf( D_ERR, VT_GREEN "AmpDownLoadData tmpFrame[%d] Psu SelfStep[%d] \n" VT_END, tmpFrame, g_Self_DL_Sts[C_DL_MDL_PSU_INX].SelfStep);
				}
				else
				{
					if ((tmpFrame !=0)  && (tmpFrame !=0xFFFF))
					{
						g_Self_DL_Sts[C_DL_MDL_PSU_INX].SendFrameCnt = tmpFrame;
					}

					AmpSendFrameCnt = g_Self_DL_Sts[C_DL_MDL_PSU_INX].SendFrameCnt;
					AmpSendFrameCnt++;
					g_Self_DL_Sts[C_DL_MDL_PSU_INX].SendFrameCnt = AmpSendFrameCnt;
					
					AmpTotalFrame = g_Self_DL_Sts[C_DL_MDL_PSU_INX].TotalFrame;
					
					if (AmpTotalFrame == AmpSendFrameCnt)
					{
						g_Self_DL_Sts[C_DL_MDL_PSU_INX].SelfStep = SELF_DL_DATA_CONFIRM_SEND;
					}
					else
					{
						g_Self_DL_Sts[C_DL_MDL_PSU_INX].SelfStep = SELF_DL_DATA_SEND;
					}					
					//g_Self_DL_Sts[C_DL_MDL_PSU_INX].SetTime = Time1mSec;	
					TimerRegist(TimerPsu_SelfDownload, Time1mSec); 
					if (DebugCheckFunc(DEBUG_3TH_COMPRESS_DOWNLOAD, DEBUG_2ND_RX_ENABLE)) fw_dbgf( D_ERR, VT_RED "AmpDownLoadData Psu tmpFrame[%d] \n" VT_END, C_DL_MDL_PSU_INX, tmpFrame);
				}
			}
		}
		break;

		case AmpDownLoadDataConfirm:
		{
			if (DebugCheckFunc(nPtr->RecvNodeType, DEBUG_2ND_RX_ENABLE)) fw_dbgf( D_ERR, VT_GREEN "AmpDownLoadDataConfirm Psu DownloadStateRO[%d]\n" VT_END, g_IRoSts->DownloadStateRO);


	//semgrep


			if (g_SysSts->DLSts.RCUZIP_Download[C_DL_MDL_PSU_INX] != TRUE)
			{
				//2015-10-30	reComm = Recv->Command + 0x70;
				reComm = AmpDlCmdToWrcsDlCmd(Recv->Command); 
				de_CONV_PAU_ProDataAckTx( &nPtr->AMPRecv, reComm, SetDirection(DIRECTION_DOWNLOAD, 0, TRUE));

				if( Comm == AmpDownLoadDataConfirm )
				{
					if (g_SysSts->AmpSts.FwApplyCmdRecvFlag[C_DL_MDL_PSU_INX] != TRUE)
					{
						sys_sleep(2000);
						g_SysSts->PsuSts.FirstReciveFlag = FALSE;
					}
					
					WRCS_DownLoadGiveupTimerRst();	//2015-10-14
					//fw_dbg( D_INFO, "AMP %d Completed to Download\n", AmpIndex);
				}				
			}
			else //C_DL
			{
				//INT8U AmpIndex = 0;
				
				if(Recv->Data[0] == ACK)
				{
					//USART1Printf("Recv AmpDownLoadDataConfirm [%d]\n",AmpImageSelfStep);

					g_Self_DL_Sts[C_DL_MDL_PSU_INX].SelfErrCnt = 0;
					g_Self_DL_Sts[C_DL_MDL_PSU_INX].SelfStep = SELF_DL_COMPLETE;
					g_Self_DL_Sts[C_DL_MDL_PSU_INX].SendFrameCnt = 0;

					//2016-11-16	sys_sleep(2000);	
					//2016-11-16	g_SysSts->PsuSts.FirstReciveFlag = FALSE;
					WRCS_DownLoadGiveupTimerRst();	//2015-10-14
					
					if (DebugCheckFunc(DEBUG_3TH_COMPRESS_DOWNLOAD, DEBUG_2ND_RX_ENABLE)) fw_dbgf( D_INFO, VT_RED"PSU Completed to Download\n" VT_END);
				}
				else
				{
					if (DebugCheckFunc(DEBUG_3TH_COMPRESS_DOWNLOAD, DEBUG_2ND_RX_ENABLE)) fw_dbgf( D_INFO, VT_RED"PSU NACK to Download\n" VT_END);
				}
			}
		}	
		
		break;	

		default:
			Ret = FALSE;
		break;
	}

	return Ret;
}


void PsuIroStsSend(ST_AmpProtocolPtr *nPtr)
{
	INT8U SendData[50] = {0,};
	INT8U Ptr[10] = {0,};
	INT16U i = 0;
	char  FanData[10] = {0,};
	char  FanAscData[10] = {0,};

	size_t len = 0;

	//Time
	for(i = 0; i < 6; i++)
	{
		snprintf((char *)Ptr, sizeof(Ptr), "%02d", *((INT8U *)&(g_IRoSts->Systemdatetime.Year) + i));	//semgrep	sprintf((char *)Ptr, "%02d", *((INT8U *)&(g_IRoSts->Systemdatetime.Year) + i));
		//semgrep		strcat((char *)SendData, (const char *)Ptr);
		len = strlen((char *)SendData);        		//semgrep
		snprintf((char *)SendData + len, sizeof(SendData) - len, "%s",  Ptr);  		//semgrep
	}
	//Rcu Remote Type
	//2017-02-20	sprintf(FanData, "%02X", g_IRoSts->RemoteType[RMT_TYPE_RCU_INX]);

	snprintf(FanData, sizeof(FanData), "%02X", GetiRoRcuType());	//semgrep	sprintf(FanData, "%02X", GetiRoRcuType());	//2017-02-20	Mimo Filter Type은 MIMO TYPE(0x08)로 전송 
	
	snprintf(FanAscData, sizeof(FanAscData), "%s", FanData);	//semgrep	sprintf(FanAscData, "%s", FanData);
	//semgrep	strcat((char *)SendData, (const char *)FanAscData);
	len = strlen((char *)SendData);      		//semgrep
	snprintf((char *)SendData + len, sizeof(SendData) - len, "%s", FanAscData);  		//semgrep

	
	if (DebugCheckFunc(NP_PSU, DEBUG_2ND_TX_ENABLE)) g_PsuPtr->AMPSend.debug_st = ON;
	AMP_ProDataAckTx(PSU_IRO_DST_ID, 0, SendData, 14, PsuStatusRQST, g_PsuPtr);
	//2016-09-06	g_PsuPtr->AMPSend.debug_st = OFF;
}


INT8U PSUCommCtrlSendCheck(ST_AmpProtocolPtr *nPtr)
{
 	INT8U ret = FALSE;
	INT8U NullData = 0;
	
	if(g_PsuCtrl->Flag.PsuReset)
	{
		Agent_Lock();
		g_PsuCtrl->Flag.PsuReset = RESET;
		Agent_Unlock();
		g_SysSts->PsuSts.FirstReciveFlag = FALSE;
		
		if (DebugCheckFunc(NP_PSU, DEBUG_2ND_TX_ENABLE)) nPtr->AMPSend.debug_st = ON;
		AMP_ProDataAckTx(PSU_IRO_DST_ID, 0, &NullData, 0, PsuResetRQST, nPtr);
		//2016-09-06	nPtr->AMPSend.debug_st = OFF;

		if (DebugCheckFunc(NP_PSU, DEBUG_2ND_TX_ENABLE)) fw_dbgf( D_TH_CK, VT_BLUE "PSU Reset\n" VT_END);
		return TRUE;
	}

	if (g_SysSts->PsuSts.FirstReciveFlag != TRUE)
	{
		if (DebugCheckFunc(NP_PSU, DEBUG_2ND_TX_ENABLE)) fw_dbgf( D_TH_CK, VT_RED "FirstReciveFlag[%d]\n" VT_END, g_SysSts->PsuSts.FirstReciveFlag);
		return FALSE;
	}

	if (g_SysSts->OduSts.QroInitIdSetSetp != QRO_ID_INIT_SET_END)		//ID 설정 완료 후 제어 
	{
			if (DebugCheckFunc(NP_PSU, DEBUG_2ND_TX_ENABLE)) fw_dbgf( D_TH_CK, VT_RED "QroInitIdSetSetp [%d]\n" VT_END, g_SysSts->OduSts.QroInitIdSetSetp);
		return FALSE;
	}

	//2W Apply
	if(g_PsuCtrl->Flag.FwApply)
	{
		g_PsuCtrl->Flag.FwApply = RESET;

		if (DebugCheckFunc(NP_PSU, DEBUG_2ND_TX_ENABLE)) nPtr->AMPSend.debug_st = ON;
		AMP_ProDataAckTx(nPtr->Index, 0, (INT8U *)&g_PsuCtrl->FwApply[0] , 2, AmpFwUpdateQue, nPtr);
	
		if (DebugCheckFunc(DEBUG_3TH_AMP_ETC, DEBUG_2ND_TX_ENABLE)) fw_dbgf( D_TH_CK, VT_BLUE "Amp[%d] Amp_FwApply\n" VT_END, nPtr->Index);
		return TRUE;
	}
	

	if(g_PsuCtrl->Flag.GreedMode)
	{
		g_PsuCtrl->Flag.GreedMode = RESET;
		if (DebugCheckFunc(NP_PSU, DEBUG_2ND_TX_ENABLE)) nPtr->AMPSend.debug_st = ON;
		AMP_ProDataAckTx(PSU_IRO_DST_ID, 0, (INT8U *)&g_PsuCtrl->GreedMode, 1, GreenModeCtrlRQST, nPtr);
		//2016-09-06	nPtr->AMPSend.debug_st = OFF;
		
		if (DebugCheckFunc(NP_PSU, DEBUG_2ND_TX_ENABLE)) fw_dbgf( D_TH_CK, VT_BLUE "GreedMode[%d]\n" VT_END, g_PsuCtrl->GreedMode);
		return TRUE;
	}
	
	if(g_PsuCtrl->Flag.FanRpm)
	{
		g_PsuCtrl->Flag.FanRpm = RESET;
		if (DebugCheckFunc(NP_PSU, DEBUG_2ND_TX_ENABLE)) nPtr->AMPSend.debug_st = ON;
		AMP_ProDataAckTx(PSU_IRO_DST_ID, 0, (INT8U *)&g_PsuCtrl->FanRpm[0], 4, FanRpmCtrlRQST, nPtr);
		//2016-09-06	nPtr->AMPSend.debug_st = OFF;
		
		if (DebugCheckFunc(NP_PSU, DEBUG_2ND_TX_ENABLE)) fw_dbgf( D_TH_CK, VT_BLUE "FanRpm[0x0%x 0x0%x 0x0%x 0x0%x]\n" VT_END, g_PsuCtrl->FanRpm[0], g_PsuCtrl->FanRpm[1], g_PsuCtrl->FanRpm[2], g_PsuCtrl->FanRpm[3]);
		return TRUE;
	}

	if(g_PsuCtrl->Flag.PwrInit)
	{
		g_PsuCtrl->Flag.PwrInit = RESET;
		
		if (DebugCheckFunc(NP_PSU, DEBUG_2ND_TX_ENABLE)) nPtr->AMPSend.debug_st = ON;
		AMP_ProDataAckTx(PSU_IRO_DST_ID, 0, &NullData, 0, PsuPwrInitRQST, nPtr);
		//2016-09-06	nPtr->AMPSend.debug_st = OFF;
		
		if (DebugCheckFunc(NP_PSU, DEBUG_2ND_TX_ENABLE)) fw_dbgf( D_TH_CK, VT_BLUE "Pwr Init\n" VT_END);
		return TRUE;
	}
	if(g_PsuCtrl->Flag.BattChargeOnOff)
	{
		g_PsuCtrl->Flag.BattChargeOnOff = RESET;
		
		if (DebugCheckFunc(NP_PSU, DEBUG_2ND_TX_ENABLE)) nPtr->AMPSend.debug_st = ON;
		AMP_ProDataAckTx(PSU_IRO_DST_ID, 0, (INT8U *)&g_PsuCtrl->BattChargeOnOff, 1, PsuBattChargeOnOffRQST, nPtr);
		nPtr->AMPSend.debug_st = OFF;
		
		if (DebugCheckFunc(NP_PSU, DEBUG_2ND_TX_ENABLE)) fw_dbgf( D_TH_CK, VT_BLUE "Battery Chargy OnOff[0x%x]\n" VT_END, g_PsuCtrl->BattChargeOnOff);
		return TRUE;
	}

	if(g_PsuCtrl->Flag.InventoryData)
	{
		g_PsuCtrl->Flag.InventoryData = RESET;
		
		if (DebugCheckFunc(NP_PSU, DEBUG_2ND_TX_ENABLE)) nPtr->AMPSend.debug_st = ON;
		AMP_ProDataAckTx(PSU_IRO_DST_ID, 0, (INT8U *)&g_PsuCtrl->InventoryData, sizeof(ST_ModuleInformCtrl), PsuInformCtrlRQST, nPtr);
		//2016-09-06	nPtr->AMPSend.debug_st = OFF;
		
		if (DebugCheckFunc(NP_PSU, DEBUG_2ND_TX_ENABLE)) fw_dbgf( D_TH_CK, VT_BLUE "Inventory Ctrl\n" VT_END);
		return TRUE;
	}

	if(g_PsuCtrl->Flag.PsuFanCtrl)
	{
		g_PsuCtrl->Flag.PsuFanCtrl = RESET;
		
		if (DebugCheckFunc(NP_PSU, DEBUG_2ND_TX_ENABLE)) nPtr->AMPSend.debug_st = ON;
		AMP_ProDataAckTx(PSU_IRO_DST_ID, 0, (INT8U *)&g_PsuCtrl->PsuFanOnAction[0], 6, PsuFanCtlRQST, nPtr);
		//2016-09-06	nPtr->AMPSend.debug_st = OFF;
		
		if (DebugCheckFunc(NP_PSU, DEBUG_2ND_TX_ENABLE)) fw_dbgf( D_TH_CK, VT_BLUE "Fan Ctrl\n" VT_END);
		return TRUE;
	}

	return ret;
        
}

INT8U IsItPSUCommSent(void)
{
	return g_SysSts->PsuSts.CommTx;
}

void IncPSUCommSendCnt(void)
{
	g_SysSts->PsuSts.CommTx = SET;

	g_PsuPtr->rx_timer = get_tickcount();
	g_PsuPtr->rx_timer_check = SET;	
}

void DecPSUCommSendCnt(void)
{
	g_SysSts->PsuSts.CommTx = RESET;
}

void PSUCommLinkFailRst(void)
{
	g_SysSts->PsuSts.LinkFailCnt = 0;
}

void PSUCommLinkFailCheck(void)
{
	//fw_dbgf( D_INFO, VT_RED "ODUCommLinkFailCnt[%d]\n" VT_END, g_SysSts->OduSts.ODUCommLinkFailCnt);
	if(++g_SysSts->PsuSts.LinkFailCnt > PSU_LINK_FIAL_CNT)
	{
		g_SysSts->PsuSts.LinkFailCnt = PSU_LINK_FIAL_CNT+1;
		g_SysSts->PsuSts.LinkFail = ALARM;
		g_IRoSts->IRoAlm.PsuLinkFail = ALARM;
		//2016-09-09 Link Fail Rsps No Check
		g_SysSts->PsuSts.MdlCtrlFlag = FALSE;

	}
	else
	{
		g_SysSts->PsuSts.LinkFail = NORMAL;
		g_IRoSts->IRoAlm.PsuLinkFail = NORMAL;
	}
}



void PsuComCtrlDataCopy(ST_PSU_ASC_STATUS *Ptr)
{
	INT32U Data_U4Byte = 0;
	INT16U Data_U2Byte = 0;
	INT16S Data_S2Byte = 0;
	INT8U i = 0;
	ST_IROStsStr *Sts = g_IRoSts;

	//A_ID 순서 

	//if (DebugCheckFunc(NP_PSU, DEBUG_2ND_RX_ENABLE)) fw_dbgf( D_COM_CK, VT_BLUE "GreenModeSts[%d] \n" VT_END, Ptr->Psu_Alarm.GreenModeSts);

	g_SysSts->PsuSts.PsuGreenModeOnOff = Ptr->Psu_Alarm.GreenModeSts;

	if (DebugCheckFunc(DEBUG_3TH_GREEN_MODE, DEBUG_2ND_TX_ENABLE)) 
	{
		fw_dbgf( D_PRO_CK, VT_RED "PSU GreenMode Sts[%d]\n" VT_END, g_SysSts->PsuSts.PsuGreenModeOnOff);
	}
	
	//Alarm
	//Sts->IRoAlm.BatteryLow  = Ptr->Psu_Alarm.BattLow;
	g_SysSts->PsuSts.BatteryLowAlm = Ptr->Psu_Alarm.BattLow;

	//2016-08-12 check? BatteryInsert 추가 
	//Sts->BattInsert = Ptr->Psu_Alarm.BattLow;

	Sts->PsuDlState[0] = Ptr->PsuFwDlState[0];
	Sts->PsuDlState[1] = Ptr->PsuFwDlState[1];

	//PSU Fan Speed A_ID 0xA062
	Data_U2Byte = AtoHex4(Ptr->FanRpm) / 10;		//0.1Ste->1Step
	Sts->PsuFanSpeed[0] = hibyte(Data_U2Byte);
	Sts->PsuFanSpeed[1] = lobyte(Data_U2Byte);

	//PAU Power Switch A_ID 0xA065
	if (g_SysSts->PsuGiroUse == _USE)		//2020-05-27 20pncr
	{
		if (g_IRoSts->RemoteType == __MiBOS_IRO_MIMO_FILTER)			
		{
			Sts->PauSwSts.WLte21_S 			= Ptr->Psu_Alarm.PauSw4OnOff;
			Sts->PauSwSts._2G_Lte08_S 		= Ptr->Psu_Alarm.PauSw3OnOff;		
			Sts->PauSwSts.Lte18_S 			= Ptr->Psu_Alarm.PauSw1OnOff;	
			Sts->PauSwSts.Lte26_S 			= Ptr->Psu_Alarm.PauSw2OnOff;		

			Sts->PauSwSts.WLte21_M 			= Ptr->Psu_Alarm.PauSw8OnOff;		
			Sts->PauSwSts.Lte08_M 			= Ptr->Psu_Alarm.PauSw7OnOff; 		
			Sts->PauSwSts.Lte18_M 			= Ptr->Psu_Alarm.PauSw5OnOff;		
			Sts->PauSwSts.Lte26_M 			= Ptr->Psu_Alarm.PauSw6OnOff;		
		}
		else	//SISO, MIMO
		{
			Sts->PauSwSts.WLte21_S 			= Ptr->Psu_Alarm.PauSw4OnOff;	//Ptr->Psu_Alarm.PauSw1OnOff;
			Sts->PauSwSts._2G_Lte08_S 		= Ptr->Psu_Alarm.PauSw2OnOff;
			Sts->PauSwSts.Lte18_S 			= Ptr->Psu_Alarm.PauSw3OnOff;
			Sts->PauSwSts.Lte26_S 			= Ptr->Psu_Alarm.PauSw1OnOff;	//Ptr->Psu_Alarm.PauSw4OnOff;

			Sts->PauSwSts.WLte21_M 			= Ptr->Psu_Alarm.PauSw5OnOff;
			Sts->PauSwSts.Lte08_M 			= Ptr->Psu_Alarm.PauSw6OnOff;
			Sts->PauSwSts.Lte18_M 			= Ptr->Psu_Alarm.PauSw7OnOff;
			Sts->PauSwSts.Lte26_M 			= Ptr->Psu_Alarm.PauSw8OnOff;
		}
	}
	else
	{
		if (g_IRoSts->RemoteType == __MiBOS_IRO_MIMO_FILTER)		//2017-02-20	Mimo Filter type은 rcu sw 처리 ,	//2017-06-21	
		{
			Sts->PauSwSts.WLte21_S 			= Ptr->Psu_Alarm.PauSw4OnOff;
			Sts->PauSwSts._2G_Lte08_S 		= Ptr->Psu_Alarm.PauSw3OnOff;		
			Sts->PauSwSts.Lte18_S 			= Ptr->Psu_Alarm.PauSw1OnOff;	
			Sts->PauSwSts.Lte26_S 			= Ptr->Psu_Alarm.PauSw2OnOff;		

			Sts->PauSwSts.WLte21_M 			= Ptr->Psu_Alarm.PauSw8OnOff;		
			Sts->PauSwSts.Lte08_M 			= Ptr->Psu_Alarm.PauSw7OnOff; 		
			Sts->PauSwSts.Lte18_M 			= Ptr->Psu_Alarm.PauSw5OnOff;		
			Sts->PauSwSts.Lte26_M 			= Ptr->Psu_Alarm.PauSw6OnOff;		
		}
		else	//SISO, MIMO
		{
			Sts->PauSwSts.WLte21_S 			= Ptr->Psu_Alarm.PauSw1OnOff;
			Sts->PauSwSts._2G_Lte08_S 		= Ptr->Psu_Alarm.PauSw2OnOff;
			Sts->PauSwSts.Lte18_S 			= Ptr->Psu_Alarm.PauSw3OnOff;
			Sts->PauSwSts.Lte26_S 			= Ptr->Psu_Alarm.PauSw4OnOff;

			Sts->PauSwSts.WLte21_M 			= Ptr->Psu_Alarm.PauSw5OnOff;
			Sts->PauSwSts.Lte08_M 			= Ptr->Psu_Alarm.PauSw6OnOff;
			Sts->PauSwSts.Lte18_M 			= Ptr->Psu_Alarm.PauSw7OnOff;
			Sts->PauSwSts.Lte26_M 			= Ptr->Psu_Alarm.PauSw8OnOff;
		}
	}
	//PSU Fan Alarm A_ID 0xA067
	Sts->PsuFanAlm[0] = Ptr->Psu_Alarm.FanAlm5;	// PSU Int1
	Sts->PsuFanAlm[1] = Ptr->Psu_Alarm.FanAlm6;	// PSU Int2

	//AC In Volt A_ID 0xA071
	Data_U2Byte = AtoHex4(Ptr->InVolt);				
	Sts->AcInVolt[0] = hibyte(Data_U2Byte);
	Sts->AcInVolt[1] = lobyte(Data_U2Byte);

	//Dc Out Volt A_ID 0xA072
	Data_U2Byte = AtoHex4(Ptr->OutVolt_50_2V);				
	Sts->DcOutVolt._50_2V[0] = hibyte(Data_U2Byte);
	Sts->DcOutVolt._50_2V[1] = lobyte(Data_U2Byte);
	
	Data_U2Byte = AtoHex4(Ptr->OutVolt_5_8V);				
	Sts->DcOutVolt._5_8V[0] = hibyte(Data_U2Byte);
	Sts->DcOutVolt._5_8V[1] = lobyte(Data_U2Byte);
	
	Data_U2Byte = AtoHex4(Ptr->OutVolt_24V);				
	Sts->DcOutVolt._24V[0] = hibyte(Data_U2Byte);
	Sts->DcOutVolt._24V[1] = lobyte(Data_U2Byte);

	//Battery Volt A_ID 0xA073
	Data_U2Byte = AtoHex4(Ptr->BattVolt);				
	Sts->BatteryVolt[0] = hibyte(Data_U2Byte);
	Sts->BatteryVolt[1] = lobyte(Data_U2Byte);

	//Load Current A_ID 0xA074
	Data_U2Byte = AtoHex4(Ptr->OutCurrent_50_2V);				
	Sts->LoadCurrent._50_2V[0] = hibyte(Data_U2Byte);	
	Sts->LoadCurrent._50_2V[1] = lobyte(Data_U2Byte);
	
	Data_U2Byte = 0;//AtoHex4(Ptr->OutCurrent_5_8V);				
	Sts->LoadCurrent._5_8V[0] = hibyte(Data_U2Byte);	
	Sts->LoadCurrent._5_8V[1] = lobyte(Data_U2Byte);
	
	Data_U2Byte = 0;//AtoHex4(Ptr->OutCurrent_24V);				
	Sts->LoadCurrent._24V[0] = hibyte(Data_U2Byte);	
	Sts->LoadCurrent._24V[1] = lobyte(Data_U2Byte);

	//AC Alarm A_ID 0xA076
	Sts->OvAcAlarm = Ptr->Psu_Alarm.Ac_OverVolt;
	Sts->UvAcAlarm = Ptr->Psu_Alarm.Ac_UnderVolt;

	//DC OV Alarm A_ID 0xA077
	Sts->DcOvAlarm.Main50_2V 	= Ptr->Psu_Alarm.Dc_OverVolt_50_2V;
	Sts->DcOvAlarm.Sub5_8V 		= Ptr->Psu_Alarm.Dc_OverVolt_5_8V;
	Sts->DcOvAlarm.Fan_24V 		= Ptr->Psu_Alarm.Dc_OverVolt_24V;

	//DC UV Alarm A_ID 0xA078
	Sts->DcUvAlarm.Main50_2V 	= Ptr->Psu_Alarm.Dc_UnderVolt_50_2V;
	Sts->DcUvAlarm.Sub5_8V 		= Ptr->Psu_Alarm.Dc_UnderVolt_5_8V;
	Sts->DcUvAlarm.Fan_24V 		= Ptr->Psu_Alarm.Dc_UnderVolt_24V;

	//DC OC Alarm A_ID 0xA079
	Sts->DcOcAlarm.Main50_2V 	= Ptr->Psu_Alarm.Dc_OverCurrent_50_2V;
	Sts->DcOcAlarm.Sub5_8V 		= Ptr->Psu_Alarm.Dc_OverCurrent_5_8V;
	Sts->DcOcAlarm.Fan_24V 		= Ptr->Psu_Alarm.Dc_OverCurrent_24V;

	//DTU Fan Alarm A_ID 0xA091
	Sts->DtuFanAlm[0] = Ptr->Psu_Alarm.FanAlm1;	// SISO Ext1
	Sts->DtuFanAlm[1] = Ptr->Psu_Alarm.FanAlm2;	// SISO Ext2
	Sts->DtuFanAlm[2] = Ptr->Psu_Alarm.FanAlm3;	// MIMO Ext1
	Sts->DtuFanAlm[3] = Ptr->Psu_Alarm.FanAlm4;	// MIMO Ext2

	//전력량(총누적) A_ID 0xA092
	Data_U4Byte = AtoHex8(Ptr->TotalSumPwr);				
	Sts->TotalSumPwr[0] = ((INT32U)((Data_U4Byte) >> 24));
	Sts->TotalSumPwr[1] = ((INT32U)((Data_U4Byte) >> 16));
	Sts->TotalSumPwr[2] = ((INT32U)((Data_U4Byte) >> 8 ));
	Sts->TotalSumPwr[3] = ((INT32U)((Data_U4Byte)      ));
	//전력량(실시간) A_ID 0xA093
	Data_U2Byte = AtoHex4(Ptr->RealPwr);				
	Sts->RealPwr[0] = hibyte(Data_U2Byte);	
	Sts->RealPwr[1] = lobyte(Data_U2Byte);
	//전력량(1시간 평균) A_ID 0xA094
	Data_U2Byte = AtoHex4(Ptr->OneHourAvgPwr);				
	Sts->OneHourAvgPwr[0] = hibyte(Data_U2Byte);	
	Sts->OneHourAvgPwr[1] = lobyte(Data_U2Byte);
	//전력량(1일 평균) A_ID 0xA095
	Data_U2Byte = AtoHex4(Ptr->OneDayAvgPwr);				
	Sts->OneDayAvgPwr[0] = hibyte(Data_U2Byte);	
	Sts->OneDayAvgPwr[1] = lobyte(Data_U2Byte);
	//전력량(1주 평균) A_ID 0xA096
	Data_U2Byte = AtoHex4(Ptr->OneWeekAvgPwr);				
	Sts->OneWeekAvgPwr[0] = hibyte(Data_U2Byte);	
	Sts->OneWeekAvgPwr[1] = lobyte(Data_U2Byte);
	//전력량(월) A_ID 0xA097
	for ( i = 0; i < 12; i++)	// i = 12Month
	{
		Data_U2Byte = AtoHex4(Ptr->MonthAvgPwr[i]);				
		Sts->MonthAvgPwr[i][0] = hibyte(Data_U2Byte);	
		Sts->MonthAvgPwr[i][1] = lobyte(Data_U2Byte);
	}

	//PsuTemp A_ID 0xA099
	Data_S2Byte = AtoHex4(Ptr->PsuTemp) / 10;			//0.1Step->1Step	
	Sts->PsuTemp = (INT8S)(Data_S2Byte);

	//High Temp.(PSU) 0xA09A
	Sts->PsuHighTempAlm = Ptr->Psu_Alarm.PsuHighTemp;
	//High Temp. Shutdown(PSU) 0xA09D
	Sts->PsuHighTempSdAlm = Ptr->Psu_Alarm.PsuHighTempSd;
	//Ripple Alarm(5.6v) 0xA09E
	Sts->PsuRipple_5_6V = Ptr->Psu_Alarm.Ripple_5_6V;
	//AC Alarm(OV) 0xA09F
	Sts->OvAcAlarm = Ptr->Psu_Alarm.Ac_OverVolt;
	
	//Battery 충전 On/Off A_ID 0xAC9D
	if (Ptr->Psu_Alarm.BattChargOnOff == ENABLE) Sts->BatteryChargeOnOff = ENABLE;
	else										 Sts->BatteryChargeOnOff = DISABLE;


	if (Sts->RcuBatteryChargeOnOff != Sts->BatteryChargeOnOff)
	{
		if (g_IRoSts->RcuBatteryChargeOnOff == ENABLE) 	g_PsuCtrl->BattChargeOnOff = ASC_ENABLE;
		else 											g_PsuCtrl->BattChargeOnOff = ASC_DISABLE;
		g_PsuCtrl->Flag.BattChargeOnOff = SET;
	}


#ifdef NEVER
	ReCtrl = FALSE;
	if (g_IRoSts->RcuBatteryChargeOnOff == ENABLE)
	{
		if (Sts->BatteryChargeOnOff == ASC_ENABLE)	ReCtrl = FALSE;
		else										ReCtrl = TRUE;
	}
	else // OFF
	{
		if (Sts->BatteryChargeOnOff == ASC_DISABLE)	ReCtrl = FALSE;
		else										ReCtrl = TRUE;
	}

	if (ReCtrl == TRUE)
	{
		if (g_IRoSts->RcuBatteryChargeOnOff == ENABLE) 	g_PsuCtrl->BattChargeOnOff = ASC_ENABLE;
		else 											g_PsuCtrl->BattChargeOnOff = ASC_DISABLE;
		g_PsuCtrl->Flag.BattChargeOnOff = SET;
	}
#endif /* NEVER */

	//FAN
	Sts->FAN2OnAction  = AtoHex2(Ptr->PsuFanOnAction);		
	Sts->FAN2OffAction = AtoHex2(Ptr->PsuFanOffAction);		

	if (Ptr->PsuFanOnOff == ASC_ENABLE) Sts->FAN2OnOff = ENABLE;
	else 								Sts->FAN2OnOff = DISABLE;

	if (Ptr->PsuFanAuto == ASC_ENABLE)  Sts->FAN2_Auto = ENABLE;
	else 								Sts->FAN2_Auto = DISABLE;


	Sts->IRoAlm.Dc1Ripple = Ptr->Psu_Alarm.Ripple_5_6V; 	//2025 pncr 25-12-03

	//2025 pncr 25-12-03
	if ( (Ptr->Psu_Alarm.Dc_OverCurrent_24V == ALARM) || 
	   	 (Ptr->Psu_Alarm.Dc_OverVolt_24V == ALARM) || 
	   	 (Ptr->Psu_Alarm.Dc_UnderVolt_24V == ALARM) )
	{
		Sts->IRoAlm.Dc1Fan = ALARM;
	}
	else
	{
		Sts->IRoAlm.Dc1Fan = NORMAL;
	}
	
}


INT8U PSUInfoDataCopy(ST_AmpProtocolPtr * nPtr)
{
	//ST_IROStsStr *Sts = g_IRoSts;
	ST_PAU_INFO_STATUS *Ptr = (ST_PAU_INFO_STATUS *)&nPtr->AMPRecv.Data[0];
	ST_PAUFrame *Recv = &nPtr->AMPRecv;
	//INT16U RecvLen = nPtr->AMPRecv.SubLength;

	//fw_dbgf( D_TH_CK, VT_RED "nPtr->Index[%d]\n" VT_END, nPtr->Index);

	if (Recv->SrcID != PSU_IRO_DST_ID)
	{
		if (DebugCheckFunc(DEBUG_3TH_AMP_ETC, DEBUG_2ND_TX_ENABLE)) fw_dbgf( D_TH_CK, VT_RED "Psu SrcID[%d] != [%d] Error\n" VT_END, PSU_IRO_DST_ID, Recv->SrcID);
		return FALSE;
	}
	
#ifdef NEVER
	Sts->FwdAmpManufacture_WLte21_S = Ptr->AmpManufacture;
	memcpy((INT8U*)&Sts->FwdAmpSerial_WLte21_S[0], (INT8U*)&Ptr->Amp_SerialNum[0], sizeof(Ptr->Amp_SerialNum));
	Sts->FwdAmpSwVer_WLte21_S = Ptr->Amp_VER;
	memcpy((INT8U*)&Sts->SwVer_Amp_WLte21_S[0], (INT8U*)&Ptr->Amp_Ver2[0], 3);
#endif /* NEVER */

	//Inventory
	//if (nPtr->Index < PAU_TOTAL_INX_MAX)
	//{
		g_PsuInform->Kind 		= Ptr->AmpKind;

		g_PsuInform->Type[0]		= g_ModuleInform->Type[0];	//RCU와 동일 Ptr->AmpType[0];
		g_PsuInform->Type[1]		= g_ModuleInform->Type[1];	//RCU와 동일 Ptr->AmpType[1];

		g_PsuInform->Supplier 		= Ptr->AmpSupplier;
		g_PsuInform->Manufacture	= Ptr->AmpManufacture;
		g_PsuInform->SW_Verion		= Ptr->Amp_VER;

		memcpy((INT8U *)&g_IRoSts->SwVer_Psu[0], Ptr->Amp_Ver2, 3);
		
		memcpy(g_PsuInform->SerialNo			, Ptr->Amp_SerialNum		, sizeof(Ptr->Amp_SerialNum));
		memcpy(g_PsuInform->Manufacture_Date	, Ptr->Amp_ManufactureTime	, sizeof(Ptr->Amp_ManufactureTime));
		memcpy(g_PsuInform->ERP_Code			, Ptr->Amp_ERP_Code			, sizeof(Ptr->Amp_ERP_Code));
		memcpy(g_PsuInform->Manufacture_Mode	, Ptr->Amp_ManufactureMode	, sizeof(Ptr->Amp_ManufactureMode));
	//}

	//2020-05-27 20pncr gIRO-Sub S/W , 0xEC = EGTRONICS
	if ( (g_PsuInform->Manufacture == 0xEC) &&
		 ((g_PsuInform->Manufacture_Mode[0] == 'g') || (g_PsuInform->Manufacture_Mode[0] == 'G')) && 
		 ((g_PsuInform->Manufacture_Mode[1] == 'I') || (g_PsuInform->Manufacture_Mode[1] == 'i')) && 
		 ((g_PsuInform->Manufacture_Mode[2] == 'R') || (g_PsuInform->Manufacture_Mode[2] == 'r')) && 
		 ((g_PsuInform->Manufacture_Mode[3] == 'O') || (g_PsuInform->Manufacture_Mode[3] == 'o')) )
	{
		g_SysSts->PsuGiroUse = _USE;

		//2021-09-24	//2021-03-23
		g_IRoSts->RepeaterType[0] = HIBYTE(__TYPE_MiBOS_GIRO);
		g_IRoSts->RepeaterType[1] = LOBYTE(__TYPE_MiBOS_GIRO);
		g_ModuleInform->Type[0] = g_IRoSts->RepeaterType[0];
		g_ModuleInform->Type[1] = g_IRoSts->RepeaterType[1];
		
	}
	else
	{
		g_SysSts->PsuGiroUse = _UNUSE;
	}
	return TRUE;
}


INT8U PsuManufactureAIDChange(INT8U SrcData)
{
	INT8U Ret = 0x00;

	if ((SrcData >=  0x01) && (SrcData <=  0x0d))

	{
		Ret = SrcData + 0xD0;
	}
	else if (SrcData ==  0x10)
	{
		Ret = 0xD0;	//KRF
	}
	else if (SrcData ==  0x11)	//2015-04-22
	{
		Ret = 0xCF;	//NewWave
	}	
	else	//2015-04-22
	{
		Ret = 0x7E;	//Unkown
	}
	
	return Ret;
}


void PsuFanCtrlCheck(void)
{	
	char FanData[10] = {0,};
	char FanAscData[10] = {0,};
	//PSU Fan Ctrl Check

	if ( (g_PsuCtrl->Flag.PsuFanOnAction  == SET) ||
		 (g_PsuCtrl->Flag.PsuFanOffAction == SET) ||
		 (g_PsuCtrl->Flag.PsuFanOnOff     == SET) ||
		 (g_PsuCtrl->Flag.PsuFanAuto      == SET) )
	{

		if (g_PsuCtrl->Flag.PsuFanOnAction  != SET)
		{
			snprintf(FanData, sizeof(FanData), "%02X", g_IRoSts->FAN2OnAction);	//semgrep	sprintf(FanData, "%02X", g_IRoSts->FAN2OnAction);
			snprintf(FanAscData, sizeof(FanAscData), "%s", FanData);	//semgrep	sprintf(FanAscData, "%s", FanData);
			g_PsuCtrl->PsuFanOnAction[0] = FanAscData[0];
			g_PsuCtrl->PsuFanOnAction[1] = FanAscData[1];
		}
		if (g_PsuCtrl->Flag.PsuFanOffAction  != SET)
		{
			snprintf(FanData, sizeof(FanData), "%02X", g_IRoSts->FAN2OffAction);	//semgrep	sprintf(FanData, "%02X", g_IRoSts->FAN2OffAction);
			snprintf(FanAscData, sizeof(FanAscData), "%s", FanData);	//semgrep	sprintf(FanAscData, "%s", FanData);
			g_PsuCtrl->PsuFanOffAction[0] = FanAscData[0];
			g_PsuCtrl->PsuFanOffAction[1] = FanAscData[1];
		}
		if (g_PsuCtrl->Flag.PsuFanOnOff  != SET)
		{
			if (g_IRoSts->FAN2OnOff == ENABLE) 	g_PsuCtrl->PsuFanOnOff = ASC_ENABLE;
			else								g_PsuCtrl->PsuFanOnOff = ASC_DISABLE;
		}
		if (g_PsuCtrl->Flag.PsuFanAuto  != SET)
		{
			if (g_IRoSts->FAN2_Auto == ENABLE) 	g_PsuCtrl->PsuFanAuto = ASC_ENABLE;
			else								g_PsuCtrl->PsuFanAuto = ASC_DISABLE;
		}
		g_PsuCtrl->Flag.PsuFanOnAction  = RESET;
		g_PsuCtrl->Flag.PsuFanOffAction = RESET;
		g_PsuCtrl->Flag.PsuFanOnOff     = RESET;
		g_PsuCtrl->Flag.PsuFanAuto      = RESET;

		g_PsuCtrl->Flag.PsuFanCtrl = SET;
	}
}

