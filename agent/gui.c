#include "common_header.h"
#include "agent_define.h"
#include "agent_common_header.h"
#include "agent.h"


/*////////////////////////////////////////////////////////////////////////////*/
/*////////////////////////////////////////////////////////////////////////////*/
/*////////////////////////////////////////////////////////////////////////////*/
/* -------------------------------------------------------------------------- */
/* Definition                                                                 */
#define LOCAL_AGENT_NAME  "GUI"
#define LOCAL_AGENT_INDEX AGENT_GUI
#define D_ITEM            D_GUI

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
int GUI_Start( ST_QUEUE ** ppQueue, ST_Function_Table ** fun_tbl )
{
	return Local_Start( ppQueue, fun_tbl );
}

int GUI_Stop( void )
{
	return Local_Stop( );
}

int GUI_Stop_Signal( void )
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
void GUI_Recv_Check( void );
void GUI_WRCS_ComCheck(ST_ProtocolPtr * nPtr, ST_Node_Packet * node_packet );
void StsCheckConnectionSet( INT8U VfdControl );
void StsCheckConnectionRst( void );
void get_debug_options_from_console (void);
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
	//fw_dbgf( D_TH_CK, VT_RED "V01 \n" VT_END);


#if 0 /* Sample Code */
	/* ---------------------------------------- */
	/* Expander I2C Write */

	/* Write */
	Expander_Write( EPD_IO_0, EPD_MASK_LOW );
	Expander_Write( EPD_IO_1, EPD_MASK_LOW );
	Expander_Write( EPD_IO_2, EPD_MASK_LOW );
	Expander_Write( EPD_IO_3, EPD_MASK_LOW );

	/* Read : Check for Write operation */
	fw_dbgf ( D_INFO, "EPD R [%d]\n", Expander_Read( EPD_IO_0 ) );
	fw_dbgf ( D_INFO, "EPD R [%d]\n", Expander_Read( EPD_IO_1 ) );
	fw_dbgf ( D_INFO, "EPD R [%d]\n", Expander_Read( EPD_IO_2 ) );
	fw_dbgf ( D_INFO, "EPD R [%d]\n", Expander_Read( EPD_IO_3 ) );

#if 0
	/* Write */
	Expander_Write( EPD_IO_0, EPD_MASK_HIGH);
	Expander_Write( EPD_IO_1, EPD_MASK_HIGH);
	Expander_Write( EPD_IO_2, EPD_MASK_HIGH);
	Expander_Write( EPD_IO_3, EPD_MASK_HIGH);

	/* Read : Check for Write operation */
	fw_dbgf ( D_INFO, "EPD R [%d]\n", Expander_Read( EPD_IO_0 ) );
	fw_dbgf ( D_INFO, "EPD R [%d]\n", Expander_Read( EPD_IO_1 ) );
	fw_dbgf ( D_INFO, "EPD R [%d]\n", Expander_Read( EPD_IO_2 ) );
	fw_dbgf ( D_INFO, "EPD R [%d]\n", Expander_Read( EPD_IO_3 ) );
#endif /* NEVER */
	
	/* Read all */
	fw_dbgf ( D_TH_CK, "R [%02x]\n", Expander_Read_a( ) );

	int nReturn = ERR_FAIL;
	INT8U value = 0;

	/* Read to use a parameter */
	nReturn = Expander_Read_p( &value );
	fw_dbgf ( D_TH_CK, "R [%02x] return [%d]\n", value, nReturn );

	/* ---------------------------------------- */
	/* ADC */
	ST_ADC adc;
	command(COMMAND_ADC_GET, &adc);

	fw_dbgf( D_INFO, "ADC[0] = %d \n", adc.ADC[ADC_CH_TEMP ]);
	fw_dbgf( D_INFO, "ADC[1] = %d \n", adc.ADC[ADC_CH_3_3VD]);
	fw_dbgf( D_INFO, "ADC[2] = %d \n", adc.ADC[ADC_CH_1_0VD]);
	fw_dbgf( D_INFO, "ADC[3] = %d \n", adc.ADC[ADC_CH_5_6VA]);

#ifdef NEVER
	/* ---------------------------------------- */
	/* EEPROm */
	value = 0xCC;
	AT24_Write( 0x20, value );
	fw_dbgf( D_INFO, "AT24 Write 0X%02x \n", value );

	fw_dbgf( D_INFO, "AT24 Read  0X%02x \n", AT24_Read( 0x20 ));
#endif /* NEVER */
#endif


}

static void Local_Routine( void )
{
	GUI_Recv_Check();
	WRCS_DownLoadGiveupTimerChk();
	StsCheckConnectionRst();
	get_debug_options_from_console();



#if 0 /* Sample Code */
	int nReturn = ERR_SUCCESS;	
	ST_Node_Packet * recv_packet = NULL;

	nReturn = transport_recv( &s_pQueue    , 
					          NP_SERIAL_GUI,
					          &recv_packet );

	if ( ERR_SUCCESS == nReturn )
	{
	
		fw_dbgf ( D_INFO, "Recv Length[%d] \n", recv_packet->packet->length);
		fw_dbghf( D_INFO, (BYTE*)recv_packet->packet->buf,
						   recv_packet->packet->length   ,
						   8                             ,
						   "HEX "                        );

		if ( SRC_SERIAL == recv_packet->packet->source_type )
		{
			/* Echo for testing */
			transport_send( &s_pQueue             		         ,
							(INT8S *)&recv_packet->packet->buf[0],
							recv_packet->packet->length          ,
							/* NP_SERIAL_GUI */
							recv_packet->node.np_type            ,
							0                                    );
		}
		else if ( SRC_UDP == recv_packet->packet->source_type )
		{
			/* 
			 * This UDP packet is routed by the node table. 
			 *
			 * NP_UDP_UNDEFINE -> NP_SERIAL_GUI( Queue : FW_SQR_GUI )
			*/

			/* Echo for testing */
			transport_send( &s_pQueue             		         , 
							(INT8S *)&recv_packet->packet->buf[0], 
							recv_packet->packet->length          ,
							/* Must be return with NP_UDP_UNDEFINE */
							NP_UDP_UNDEFINE                      ,
							/* Destinatin IP Address */
							recv_packet->node.addr               );
		}
		else /* SRC_TCP or SRC_UNKNOWN */
		{
			/* Skip */
		}		

		/* !! Mandatory !! */
		Free_Packet( recv_packet );
	}

#endif


}

void GUI_Recv_Check( void )
{
#if 1
	int nReturn = ERR_FAIL;
	INT32U Ret = 0;
	INT8U i = 0;
	NODE_PACKET_TYPE NodePacketIndex[NODE_GUI_MAX] = {NP_SERIAL_GUI,NP_QSHS_GUI,NP_QRO1_GUI,NP_QRO2_GUI,NP_UDP_UNDEFINE};
	
	ST_Node_Packet * recv_packet = NULL;

	//NodePacketIndex[0] = NP_SERIAL_GUI;
	for ( i = 0; i < NODE_GUI_MAX; i++)
	//for ( i = 0; i < 1; i++)
	{
		nReturn = transport_recv( &s_pQueue             , 
						          NodePacketIndex[i]    ,
						          &recv_packet          );

		if ( ERR_SUCCESS == nReturn )
		{
			if (DebugCheckFunc(NodePacketIndex[i], DEBUG_2ND_RX_ENABLE))
			{
				fw_dbgf( D_TH_CK, "Recv np_type[%s], Length[%d] \n", Node_type_str(recv_packet->node.np_type), recv_packet->packet->length);
				fw_dbghf( D_INFO, (BYTE*)&recv_packet->packet->buf[0], recv_packet->packet->length, 8, "" );
				fw_dbgf( D_TH_CK, "Recv Data End \n");
			}

			Ret = WRCS_ProtocolCheck( recv_packet->packet->length, (INT8U* )&recv_packet->packet->buf[0], &g_GuiPtr[i]);

			if (Ret == TRUE)
			{

				g_GuiPtr[i].SendNodeType = recv_packet->node.np_type;
				g_GuiPtr[i].addr = recv_packet->node.addr;

				GUI_WRCS_ComCheck(&g_GuiPtr[i], recv_packet);
				g_GuiPtr[i].stx_cnt = 0x00;
				g_GuiPtr[i].recv_step = STX_CHECK;

				if (DebugCheckFunc(NodePacketIndex[i], DEBUG_2ND_RX_ENABLE)) 
				{
					fw_dbgf( D_TH_CK, "WRCS_ProtocolCheck[%d] \n", Ret);
					fw_dbgf( D_ERR, VT_GREEN " i[%d] recv_step[%d] \n" VT_END, i, g_GuiPtr[i].recv_step);
				}			

				Ret = FALSE;
				if (recv_packet->node.np_type == NP_SERIAL_GUI) StsCheckConnectionSet( FALSE );

				//StsCheckConnectionSet(recv_packet);
			}
			else
			{
				if (DebugCheckFunc(NodePacketIndex[i], DEBUG_2ND_RX_ENABLE)) 
				{
					fw_dbgf( D_COM_CK, "Ret %d : recv step %d \n", Ret, g_GuiPtr[i].recv_step );
				}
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
			if( WRCS_ProtocolRxTimeOutCheck( &g_GuiPtr[i], RECV_TIME_OVER ) == ERR_TIMEOUT )
			{
				if (DebugCheckFunc(NodePacketIndex[i], DEBUG_2ND_RX_ENABLE))
				{
					fw_dbgf( D_ERR, VT_RED " GUI Recv Time out... \n" VT_END);
				}
			}
			//sys_sleep(1);
		}
	}
#endif /* NEVER */
}


void GUI_WRCS_ComCheck(ST_ProtocolPtr * nPtr, ST_Node_Packet * node_packet )
{
	
	ST_WRCSFrame * Recv = &nPtr->WRCSRecv;
	ST_WRCSFrame * Send = &nPtr->WRCSSend;
	
    ST_BodyFrame *rBody = &Recv->BodyFrame[0];
    ST_BodyFrame *sBody = &Send->BodyFrame[0];

    INT16U Comm = WRCS_WhatRxComm(Recv);
 	INT8U id0 = rBody->SubID[0];
	INT8U id1 = rBody->SubID[1];
	INT8U id2 = rBody->SubID[2];

	INT8U i = 0;
	//INT8U RoCascadeID = 0;
	NODE_PACKET_TYPE NodePacket = 0;
	INT8U Ret = 0;
	INT8U DstIp[4] = {0, 0, 0, 0};
	INT16U tcnt = 0;

	INT8U ErrData = 0;
	INT8U AidType = 0;
	INT8U BarCodeData[1024] = {0,};
	INT16U BarCodeLen = 0;

	//INT8U ResetWaitCnt = 0;
	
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
		break;
#endif /* NEVER */

		case BarCodeQue:
		{
			Ret = SubIDToIpInformation((ST_SubIDStr *)&rBody->SubID, DstIp, COMM_SERIAL, &NodePacket); 
			
			if (Ret == OWN_QRO_RET) //PC RO 자기 요청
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
			else	 //PC 다른 장비 요청 
			{
				SetDirection(DIRECTION_BAR_CODE, nPtr->SendNodeType, FALSE);				//nPtr->SendNodeType Src Node

				for ( i = 0; i < 4; i++) nPtr->ip[i] = DstIp[i];

				if (nPtr->SendNodeType == NP_UDP_UNDEFINE)
				{
					for ( i = 0; i < 4; i++) g_SysSts->SetDirect_BarCodeIp[i] = node_packet->node.ip[i];				//Src IP Backup
				}
				else
				{
					for ( i = 0; i < 4; i++) g_SysSts->SetDirect_BarCodeIp[i] = 0x00;								// Serial GUI. 
					nPtr->SendNodeType = NP_SERIAL_GUI;
				}
				g_SysSts->SetDirect_BarCodeRcode = rBody->RCode.Data;
				
				RcodeSetFunc(RCODE_INT_TBD, RCODE_PD_GUI, SET, nPtr);
				GenBodyFrame(id0, id1, id2, (INT8U *)rBody->SubData, rBody->SubLength, Comm, nPtr, 0, NodePacket);	
				if (DebugCheckFunc(node_packet->node.np_type, DEBUG_2ND_RX_ENABLE)) nPtr->WRCSSend.debug_st = ON;
				WRCS_ProDataAckTx(nPtr);	

				//fw_dbgf( D_COM_CK, "PC -> ETC UNIT[%d] Status RQST IP[%d][%d][%d][%d]\n", Ret, g_SysSts->SetDirect_Src_StatusIp[0], g_SysSts->SetDirect_Src_StatusIp[1], g_SysSts->SetDirect_Src_StatusIp[2], g_SysSts->SetDirect_Src_StatusIp[3]);
			}
		}
		break;

		case FwUpdateQue:
		{
			Ret = SubIDToIpInformation((ST_SubIDStr *)&rBody->SubID, DstIp, COMM_SERIAL, &NodePacket); 
			
			if (Ret == OWN_QRO_RET) //PC RO 자기 요청
			{
				ErrData = FwApplyFunc((INT8U *)&rBody->SubData[0], nPtr);

				RcodeSetFunc(RCODE_MiBOS, 0, RESET, nPtr);		// Rsps -> PC : Rcode RCODE_MiBOS
				GenBodyFrame(id0, id1, id2, &ErrData, 1, FwUpdateQue, nPtr, 0, node_packet->node.np_type);//NodePacket);	
				if (DebugCheckFunc(node_packet->node.np_type, DEBUG_2ND_RX_ENABLE)) 
					nPtr->WRCSSend.debug_st = ON;
				WRCS_ProDataAckTx(nPtr);
			}
			else	 //PC 다른 장비 요청 
			{
				SetDirection(DIRECTION_FW_APPLY, nPtr->SendNodeType, FALSE);				//nPtr->SendNodeType Src Node

				for ( i = 0; i < 4; i++) nPtr->ip[i] = DstIp[i];

				if (nPtr->SendNodeType == NP_UDP_UNDEFINE)
				{
					for ( i = 0; i < 4; i++) g_SysSts->SetDirect_FwApplyIp[i] = node_packet->node.ip[i];				//Src IP Backup
				}
				else
				{
					for ( i = 0; i < 4; i++) g_SysSts->SetDirect_FwApplyIp[i] = 0x00;								// Serial GUI. 
					nPtr->SendNodeType = NP_SERIAL_GUI;
				}
				g_SysSts->SetDirect_FwApplyRcode = rBody->RCode.Data;
				
				RcodeSetFunc(RCODE_INT_TBD, RCODE_PD_GUI, SET, nPtr);
				GenBodyFrame(id0, id1, id2, (INT8U *)rBody->SubData, rBody->SubLength, Comm, nPtr, 0, NodePacket);	
				if (DebugCheckFunc(node_packet->node.np_type, DEBUG_2ND_RX_ENABLE)) nPtr->WRCSSend.debug_st = ON;
				WRCS_ProDataAckTx(nPtr);	

				//fw_dbgf( D_COM_CK, "PC -> ETC UNIT[%d] Status RQST IP[%d][%d][%d][%d]\n", Ret, g_SysSts->SetDirect_Src_StatusIp[0], g_SysSts->SetDirect_Src_StatusIp[1], g_SysSts->SetDirect_Src_StatusIp[2], g_SysSts->SetDirect_Src_StatusIp[3]);
			}
		}
		break;

	
#if 1	//2016-07-14
#ifdef NEVER
		case FwUpdateQue:
		{
			ErrData = FwApplyFunc((INT8U *)&rBody->SubData[0], nPtr);

			RcodeSetFunc(RCODE_MiBOS, 0, RESET, nPtr);		// Rsps -> PC : Rcode RCODE_MiBOS
			GenBodyFrame(id0, id1, id2, &ErrData, 1, FwUpdateQue, nPtr, 0, node_packet->node.np_type);//NodePacket);	
			if (DebugCheckFunc(node_packet->node.np_type, DEBUG_2ND_RX_ENABLE)) 
				nPtr->WRCSSend.debug_st = ON;
			WRCS_ProDataAckTx(nPtr);
			//2016-09-06	nPtr->WRCSSend.debug_st = OFF;

		}
#endif /* NEVER */
		break;		
		case Status2Que:
		case ConfigQue:
		case CtrlStatusQue:
		case PldCtrlQue:	//2015-11-20
		{
				 if (Comm == Status2Que) AidType = AID_TYPE_STATUS2_MEA;
			else if (Comm == ConfigQue)  AidType = AID_TYPE_CONFIG_NCTRL;
			else 						 AidType = AID_TYPE_CONFIG_CTRL;

			if (SubIDToEtcUnitIpInformation((ST_SubIDStr *)&rBody->SubID, COMM_EHTERNET, &NodePacket) == OWN_QRO_RET)	//다른 장비가 자신 RO 조회 요청Ethernet으로 조회 요청
			{
				if (((Comm == CtrlStatusQue) || (Comm == PldCtrlQue)) && (Recv->BodyFrame[0].SubLength !=0))	//제어 
				{
					AnalyzeAidData(nPtr, node_packet, TRUE);
					CwOnOffCtrl();								//2016-06-16
				}
				RcodeSetFunc(RCODE_MiBOS, 0, RESET, nPtr);		// Rsps -> PC : Rcode RCODE_MiBOS
				GenRepAidIRoSts(AidType,  node_packet->node.np_type, id0, id1, id2, Comm, (INT8U *)sBody->SubData, nPtr);

				//2016-06-16
				if (((Comm == CtrlStatusQue) || (Comm == PldCtrlQue)) && (Recv->BodyFrame[0].SubLength !=0))	//제어 
				{
					if (g_SysSts->DelaySts.RoDelaySetFlag)		//QRO에서 제어시 설??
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
						
						if (DebugCheckFunc(node_packet->node.np_type, DEBUG_2ND_RX_ENABLE)) nPtr->WRCSSend.debug_st = ON;
						GenBodyFrame(g_SysSts->SysSubID.Data[0], g_SysSts->SysSubID.Data[1], g_SysSts->SysSubID.Data[2], NULL, 0, DELAY_SET_CMD, nPtr, 0, nPtr->SendNodeType);
						WRCS_ProDataAckTx(nPtr);

						g_SysSts->DelaySts.RoDelaySetFlag = FALSE;//LEW2012_08_17 원복
						g_SysSts->DelaySts.RoDelayOduSetFlag = TRUE;			//	측정후 ODU Ctrl 하기 위해서 Flag SET
					}				
					if (g_SysSts->AlmSts.UpNodeCtrlLogFlag == FALSE) make_command_event_log(&nPtr->WRCSRecv);
				}
				//
			}
		}
		break;
	
#ifdef NEVER
		case PSU_RESET_CMD:
			Ret = SubIDToIpInformation((ST_SubIDStr *)&rBody->SubID, DstIp, COMM_SERIAL, &NodePacket); 

			//fw_dbgf( D_COM_CK, "Ret[%d]\n", Ret);
			
			if (Ret == OWN_QRO_RET)// || (Ret == QRO_RET))	//PC RO 자기 요청
			{
				GenRepAidQMROSts(AID_TYPE_ALL,  node_packet->node.np_type, g_SysSts->SysSubID.Data[0], g_SysSts->SysSubID.Data[1], g_SysSts->SysSubID.Data[2], Comm, (INT8U *)sBody->SubData, nPtr);

				WriteEEprom(ResetCaseBp, PowerCtrlReset);
				sys_sleep(1000);


				ExpioBitRst(PSU_RESET_H);
				ExpioBitSet(PSU_RESET_L);
			}		
		break;
#endif /* NEVER */

		case HiddenStatusQue:
			if (SubIDToIpInformation((ST_SubIDStr *)&rBody->SubID, DstIp, COMM_SERIAL, &NodePacket) == OWN_QRO_RET)	//다른 장비가 자신 RO 조회 요청Ethernet으로 조회 요청
			{
				RcodeSetFunc(RCODE_MiBOS, 0, RESET, nPtr);		// Rsps -> PC : Rcode RCODE_MiBOS
				GenRepAidIRoHiddenSts(node_packet->node.np_type, id0, id1, id2, Comm, (INT8U *)sBody->SubData, nPtr);
			}
		break;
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

			
			Ret = SubIDToIpInformation((ST_SubIDStr *)&rBody->SubID, DstIp, COMM_SERIAL, &NodePacket); 
			//Test GenRepAidQMROSts(AID_TYPE_ALL,  node_packet->node.np_type, id0, id1, id2, Comm, (INT8U *)sBody->SubData, nPtr);
			
			if (Ret == OWN_QRO_RET) //PC RO 자기 요청
			{
				if ((id0 == 0xFF) && (id1 == 0xFF) && (id2 == 0xFF))	
				{
					AnalyzeAidData(nPtr, node_packet, FALSE);

					if (g_SysSts->GuiIDPassWordFlag == TRUE)
					{
						RcodeSetFunc(RCODE_MiBOS, 0, RESET, nPtr);
						GenRepAidIRoSts(AID_TYPE_ALL,  node_packet->node.np_type, g_SysSts->SysSubID.Data[0], g_SysSts->SysSubID.Data[1], g_SysSts->SysSubID.Data[2], Comm, (INT8U *)sBody->SubData, nPtr);
						//GenRepAidIRoSts(AID_TYPE_ALL,  node_packet->node.np_type, id0, id1, id2, Comm, (INT8U *)sBody->SubData, nPtr);
					}
					else 
					{
						//2016-09-05
					    if (nPtr->SendNodeType == NP_SERIAL_GUI) 
					    {
							NodePacket = NP_SERIAL_GUI;
					    }
						else if (nPtr->SendNodeType == NP_UDP_UNDEFINE)
						{
							NodePacket = NP_UDP_UNDEFINE;
							for (i = 0; i < 4; i++)	nPtr->ip[i] = node_packet->node.ip[i];
						}
						//

						ErrData = ERR_GUI_ID_PW;
						RcodeSetFunc(RCODE_MiBOS, 0, RESET, nPtr);
						GenBodyFrame(g_SysSts->SysSubID.Data[0], g_SysSts->SysSubID.Data[1], g_SysSts->SysSubID.Data[2], &ErrData, 1, ErrorCmd, nPtr, 0, NodePacket);	
						//GenBodyFrame(id0, id1, id2, &ErrData, 1, ErrorCmd, nPtr, 0, node_packet->node.np_type);//NodePacket);	
						if (DebugCheckFunc(node_packet->node.np_type, DEBUG_2ND_RX_ENABLE)) nPtr->WRCSSend.debug_st = ON;
						WRCS_ProDataAckTx(nPtr);	
					}
				}
				else
				{
					if (g_SysSts->GuiIDPassWordFlag == TRUE)
					{
						//GenRepAidQMROSts(AID_TYPE_ALL,  node_packet->node.np_type, g_SysSts->SysSubID.Data[0], g_SysSts->SysSubID.Data[1], g_SysSts->SysSubID.Data[2], Comm, (INT8U *)sBody->SubData, nPtr);
						RcodeSetFunc(RCODE_MiBOS, 0, RESET, nPtr);
						GenRepAidIRoSts(AID_TYPE_ALL,  node_packet->node.np_type, id0, id1, id2, Comm, (INT8U *)sBody->SubData, nPtr);
					}
				}
			}
			else	 //PC 다른 장비 요청 
			{
				SetDirection(DIRECTION_STATUS, nPtr->SendNodeType, FALSE);				//nPtr->SendNodeType Src Node

				for ( i = 0; i < 4; i++) nPtr->ip[i] = DstIp[i];

				if (nPtr->SendNodeType == NP_UDP_UNDEFINE)
				{
					for ( i = 0; i < 4; i++) g_SysSts->SetDirect_Src_StatusIp[i] = node_packet->node.ip[i];				//Src IP Backup
				}
				else
				{
					for ( i = 0; i < 4; i++) g_SysSts->SetDirect_Src_StatusIp[i] = 0x00;								// Serial GUI. 
					nPtr->SendNodeType = NP_SERIAL_GUI;
				}
				g_SysSts->SetDirect_Src_StatusRcode = rBody->RCode.Data;
				
				RcodeSetFunc(RCODE_INT_TBD, RCODE_PD_GUI, SET, nPtr);
				//RcodeSetFunc(g_SysSts->SetDirect_Src_StatusRcode , 0, SET, nPtr);
				GenBodyFrame(id0, id1, id2, (INT8U *)rBody->SubData, rBody->SubLength, Comm, nPtr, 0, NodePacket);	
				if (DebugCheckFunc(node_packet->node.np_type, DEBUG_2ND_RX_ENABLE)) nPtr->WRCSSend.debug_st = ON;
				WRCS_ProDataAckTx(nPtr);	

				//fw_dbgf( D_COM_CK, "PC -> ETC UNIT[%d] Status RQST IP[%d][%d][%d][%d]\n", Ret, g_SysSts->SetDirect_Src_StatusIp[0], g_SysSts->SetDirect_Src_StatusIp[1], g_SysSts->SetDirect_Src_StatusIp[2], g_SysSts->SetDirect_Src_StatusIp[3]);
			}
		}
		break;
		
		case ControlQue:
		case HiddenCtrlQue:		//2017-07-03 Hidden Ctrl
//2015-11-20		case PldCtrlQue:
		{
			Ret = SubIDToIpInformation((ST_SubIDStr *)&rBody->SubID, DstIp, COMM_SERIAL, &NodePacket); 

			
			if (Ret == OWN_QRO_RET) //PC RO 자기 제어
			{
				AnalyzeAidData(nPtr, node_packet, TRUE);
				CwOnOffCtrl();
				//GenRepAidQMROSts(AID_TYPE_ALL,  node_packet->node.np_type, g_SysSts->SysSubID.Data[0], g_SysSts->SysSubID.Data[1], g_SysSts->SysSubID.Data[2], Comm, (INT8U *)sBody->SubData, nPtr);
				//2016-09-09	sys_sleep(500);
				MdlCtrlRspsCheck();		//2016-09-09
				
				RcodeSetFunc(RCODE_MiBOS, 0, RESET, nPtr);
				GenRepAidIRoSts(AID_TYPE_ALL,  node_packet->node.np_type, id0, id1, id2, Comm, (INT8U *)sBody->SubData, nPtr);

				if (g_SysSts->DelaySts.RoDelaySetFlag)		//QRO에서 제어시 설정.
				{
					AutoDelaySetValInit();		//자동 보정 Delay 설정 초기화.
#ifdef NEVER	//2016-08-04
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

					sys_sleep(500);
					//GenBodyFrame(g_SysSts->SysSubID.Data[0], g_SysSts->SysSubID.Data[1], g_SysSts->SysSubID.Data[2], NULL, 0, DELAY_SET_CMD, nPtr, 0, nPtr->SendNodeType);
					GenBodyFrame(id0, id1, id2, NULL, 0, DELAY_SET_CMD, nPtr, 0, nPtr->SendNodeType);
					if (DebugCheckFunc(node_packet->node.np_type, DEBUG_2ND_RX_ENABLE)) nPtr->WRCSSend.debug_st = ON;
					WRCS_ProDataAckTx(nPtr);
#endif /* NEVER */

					g_SysSts->DelaySts.RoDelaySetFlag = FALSE;//LEW2012_08_17 원복
					g_SysSts->DelaySts.RoDelayOduSetFlag = TRUE;			//	측정후 ODU Ctrl 하기 위해서 Flag SET
				}
				make_command_event_log(&nPtr->WRCSRecv);
			}
			else	 //PC 다른 장비 요청 
			{
				SetDirection(DIRECTION_CONTROL, nPtr->SendNodeType, FALSE);				//nPtr->SendNodeType Src Node

				for ( i = 0; i < 4; i++) nPtr->ip[i] = DstIp[i];

				if (nPtr->SendNodeType == NP_UDP_UNDEFINE)
				{
					for ( i = 0; i < 4; i++) g_SysSts->SetDirect_Src_ControlIp[i] = node_packet->node.ip[i];				//Src IP Backup
				}
				else
				{
					for ( i = 0; i < 4; i++) g_SysSts->SetDirect_Src_ControlIp[i] = 0x00;								// Serial GUI. 
					nPtr->SendNodeType = NP_SERIAL_GUI;
				}
				g_SysSts->SetDirect_Src_ControlRcode = rBody->RCode.Data;
				
				//RcodeSetFunc(g_SysSts->SetDirect_Src_ControlRcode, 0, SET, nPtr);
				RcodeSetFunc(RCODE_INT_TBD, RCODE_PD_GUI, SET, nPtr);
				GenBodyFrame(id0, id1, id2, (INT8U *)rBody->SubData, rBody->SubLength, Comm, nPtr, 0, NodePacket);	
				if (DebugCheckFunc(node_packet->node.np_type, DEBUG_2ND_RX_ENABLE)) nPtr->WRCSSend.debug_st = ON;
				WRCS_ProDataAckTx(nPtr);	

				//fw_dbgf( D_COM_CK, "PC -> ETC UNIT[%d] Control RQST IP[%d][%d][%d][%d]\n", Ret, g_SysSts->SetDirect_Src_ControlIp[0], g_SysSts->SetDirect_Src_ControlIp[1], g_SysSts->SetDirect_Src_ControlIp[2], g_SysSts->SetDirect_Src_ControlIp[3]);
			}
		}
		break;	

		case TableSetQue:
		case TableStsQue:
		{
			if (SubIDToIpInformation((ST_SubIDStr *)&rBody->SubID, DstIp, COMM_SERIAL, &NodePacket) == OWN_QRO_RET)	
			{
				SetDirection(DIRECTION_TABLE, nPtr->SendNodeType, FALSE);
				for ( i = 0; i < 4; i++) g_SysSts->SetDirect_TalbeIp[i] = node_packet->node.ip[i]; //Backup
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
#if 1		//2018-05-29 2018 PNCR		//2018-01-18 
				else if ((TableInxCheck(rBody->SubData[0]) == DTU_SISO_AMP_TBL) || (TableInxCheck(rBody->SubData[0]) == DTU_MIMO_AMP_TBL))
				{
					Response_Table(nPtr);
				}
#endif				
			}
			else	// Pc GUI에서 요청한 다른 Node Table 응답.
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
			Ret = SubIDToIpInformation((ST_SubIDStr *)&rBody->SubID, DstIp, COMM_SERIAL, &NodePacket); 

			SetDirection(DIRECTION_GRAPH, nPtr->SendNodeType, FALSE);
			if (Ret == OWN_QRO_RET)		//PC ODU WaveGraphQue 조회.
			{
				GenBodyFrame(id0, id1, id2, (INT8U *)rBody->SubData, rBody->SubLength, Comm, nPtr, 0, NP_SERIAL_DTU);		//ODU Serial Send
				if (DebugCheckFunc(node_packet->node.np_type, DEBUG_2ND_RX_ENABLE)) nPtr->WRCSSend.debug_st = ON;
				WRCS_ProDataAckTx(nPtr);				
			}
			else	//다른 node WaveGraphQue 조회. 자기 ID 아니면 계산된 IP 로 전송.						
			{
				for ( i = 0; i < 4; i++) nPtr->ip[i] = DstIp[i];
				GenBodyFrame(id0, id1, id2, (INT8U *)rBody->SubData, rBody->SubLength, Comm, nPtr, 0, NodePacket);	
				if (DebugCheckFunc(node_packet->node.np_type, DEBUG_2ND_RX_ENABLE)) nPtr->WRCSSend.debug_st = ON;
				WRCS_ProDataAckTx(nPtr);				
			}						
		}
		break;

		case DDRWaveGraphQue:
		{
			INT8U SendData[10] = {0,};
			INT8U RoCascadeID = 0;
			INT8U NullData = 0;
			INT8U ErrSts = 0x04;		//장치 없음
		
			Ret = SubIDToIpInformation((ST_SubIDStr *)&rBody->SubID, DstIp, COMM_SERIAL, &NodePacket); 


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
						g_SysSts->OduSts.WaveDataFlag = TRUE;		// DDR Wave Grapth 요청 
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
						for ( i = 0; i < 4; i++) g_AddOnDig[RoCascadeID].ip[i] = g_IRoSts->FpgaIP[DTU_SISO][i];

						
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
			else	//다른 node WaveGraphQue 조회. 자기 ID 아니면 계산된 IP 로 전송.						
			{
				for ( i = 0; i < 4; i++) nPtr->ip[i] = DstIp[i];
				GenBodyFrame(id0, id1, id2, (INT8U *)rBody->SubData, rBody->SubLength, Comm, nPtr, 0, NodePacket);	
				if (DebugCheckFunc(node_packet->node.np_type, DEBUG_2ND_RX_ENABLE)) nPtr->WRCSSend.debug_st = ON;
				WRCS_ProDataAckTx(nPtr);				
			}	
		}
		break;

		case AlarmMaskSetSCODE:
		{
			Ret = SubIDToIpInformation((ST_SubIDStr *)&rBody->SubID, DstIp, COMM_SERIAL, &NodePacket); 

			if (Ret == OWN_QRO_RET)
			{
				g_IRoSts->AlarmMask = rBody->SubData[0];
				RcodeSetFunc(RCODE_MiBOS, 0, RESET, nPtr);		// Rsps -> PC : Rcode RCODE_MiBOS
				GenBodyFrame(id0, id1, id2, (INT8U *)rBody->SubData, rBody->SubLength, Comm, nPtr, 0, nPtr->SendNodeType);
				if (DebugCheckFunc(node_packet->node.np_type, DEBUG_2ND_RX_ENABLE)) nPtr->WRCSSend.debug_st = ON;
				WRCS_ProDataAckTx(nPtr);

				WriteEEprom(Bp_AlarmMask, g_IRoSts->AlarmMask);
			}
		}
		break;


		case ModuleInformStsQue:	
		{
			Ret = SubIDToIpInformation((ST_SubIDStr *)&rBody->SubID, DstIp, COMM_SERIAL, &NodePacket); 

			if (DebugCheckFunc(node_packet->node.np_type, DEBUG_2ND_RX_ENABLE)) fw_dbgf( D_COM_CK, "ModuleInformStsQue [%d] SendNodeType[%d]\n", Ret, NodePacket);
			
			if (Ret == OWN_QRO_RET)
			{
				tcnt = GenModuleAutoInformSts(TRUE, sBody->SubData);
				RcodeSetFunc(RCODE_MiBOS, 0, RESET, nPtr);		// Rsps -> PC : Rcode RCODE_MiBOS
				GenBodyFrame(id0, id1, id2, (INT8U *)sBody->SubData, tcnt, Comm, nPtr, 0, nPtr->SendNodeType);//NodePacket);
				if (DebugCheckFunc(node_packet->node.np_type, DEBUG_2ND_RX_ENABLE)) nPtr->WRCSSend.debug_st = ON;
				WRCS_ProDataAckTx(nPtr);
				//2016-09-06	nPtr->WRCSSend.debug_st = OFF;
			}
			else		//자기 아니면 Ethernet으로 전송.
			{
				SetDirection(DIRECTION_INVENTORYSTS, nPtr->SendNodeType, FALSE);
				for ( i = 0; i < 4; i++) nPtr->ip[i] = DstIp[i];
				RcodeSetFunc(RCODE_INT_TBD, RCODE_PD_GUI, SET, nPtr);		//Internal, gui
				GenBodyFrame(id0, id1, id2, (INT8U *)rBody->SubData, rBody->SubLength, Comm, nPtr, 0, NodePacket);
				if (DebugCheckFunc(node_packet->node.np_type, DEBUG_2ND_RX_ENABLE)) nPtr->WRCSSend.debug_st = ON;
				WRCS_ProDataAckTx(nPtr);
			}
		}
		break;
		

		case ModuleInformSetQue:
		{
			ST_ModuleInformCtrlFlag *InventoryFlag = (ST_ModuleInformCtrlFlag *)&rBody->SubData[0];
			INT16U tcnt = 0;
			
			Ret = SubIDToIpInformation((ST_SubIDStr *)&rBody->SubID, DstIp, COMM_SERIAL, &NodePacket); 
			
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
				RcodeSetFunc(RCODE_MiBOS, 0, RESET, nPtr);		// Rsps -> PC : Rcode RCODE_MiBOS
				GenBodyFrame(id0, id1, id2, (INT8U *)sBody->SubData, tcnt, Comm, nPtr, 0, nPtr->SendNodeType);
				if (DebugCheckFunc(node_packet->node.np_type, DEBUG_2ND_RX_ENABLE)) nPtr->WRCSSend.debug_st = ON;
				WRCS_ProDataAckTx(nPtr);
				sys_sleep(100);
				
			}
			else		//자기 아니면 Ethernet으로 전송.
			{
				SetDirection(DIRECTION_INVENTORYSET, nPtr->SendNodeType, FALSE);
				for ( i = 0; i < 4; i++) nPtr->ip[i] = DstIp[i];
				RcodeSetFunc(RCODE_INT_TBD, RCODE_PD_GUI, SET, nPtr);		//Internal, gui
				GenBodyFrame(id0, id1, id2, (INT8U *)rBody->SubData, rBody->SubLength, Comm, nPtr, 0, NodePacket);
				if (DebugCheckFunc(node_packet->node.np_type, DEBUG_2ND_RX_ENABLE)) nPtr->WRCSSend.debug_st = ON;
				WRCS_ProDataAckTx(nPtr);
			}
		}
		break;

		case AutoIDSetQue:
		{
			Ret = SubIDToIpInformation((ST_SubIDStr *)&rBody->SubID, DstIp, COMM_SERIAL, &NodePacket); 
			
			if (Ret == OWN_QRO_RET) //PC RO 자기 요청
			{
				//없다
			}
			else	 //PC 다른 장비 요청 
			{
				SetDirection(DIRECTION_AUTO_ID_CTRL, nPtr->SendNodeType, FALSE);				//nPtr->SendNodeType Src Node

				for ( i = 0; i < 4; i++) nPtr->ip[i] = DstIp[i];

				if (nPtr->SendNodeType == NP_UDP_UNDEFINE)
				{
					for ( i = 0; i < 4; i++) g_SysSts->SetDirect_AutoIDCtrlIp[i] = node_packet->node.ip[i];				//Src IP Backup
				}
				else
				{
					for ( i = 0; i < 4; i++) g_SysSts->SetDirect_AutoIDCtrlIp[i] = 0x00;								// Serial GUI. 
					nPtr->SendNodeType = NP_SERIAL_GUI;
				}
				g_SysSts->SetDirect_AutoIDCtrlRcode = rBody->RCode.Data;
				
				RcodeSetFunc(rBody->RCode.Data, 0, RESET, nPtr);		// Recv Rsps
				GenBodyFrame(id0, id1, id2, (INT8U *)rBody->SubData, rBody->SubLength, Comm, nPtr, 0, NodePacket);	
				if (DebugCheckFunc(node_packet->node.np_type, DEBUG_2ND_RX_ENABLE)) nPtr->WRCSSend.debug_st = ON;
				WRCS_ProDataAckTx(nPtr);	

				//fw_dbgf( D_COM_CK, "PC -> ETC UNIT[%d] AutoIDSetQue RQST IP[%d][%d][%d][%d]\n", Ret, g_SysSts->SetDirect_AutoIDCtrlIp[0], g_SysSts->SetDirect_AutoIDCtrlIp[1], g_SysSts->SetDirect_AutoIDCtrlIp[2], g_SysSts->SetDirect_AutoIDCtrlIp[3]);
			}
		}
		break;
#endif /* NEVER */

		case DownloadCMD:
		case DownloadCMDConfirm:
		case DownLoadData:
		case DownLoadDataConfirm:	
		case DownloadCMD_UpdateTime: 	//2015-10-04		
		{
			Ret = SubIDToIpInformation((ST_SubIDStr *)&rBody->SubID, DstIp, COMM_SERIAL, &NodePacket); 
			
			if (Ret == OWN_QRO_RET)		//PC RO 자기 ID 바로 다운로드
			{
				WRCS_DownLoadGiveupTimerSet(C_DL_TOTAL_MDL_INX_MAX);	//Rcu Download all Stop	TRUE);
				//for ( i = 0; i < 4; i++) nPtr->ip[i] = DstIp[i];
				if (DebugCheckFunc(node_packet->node.np_type, DEBUG_2ND_RX_ENABLE)) nPtr->WRCSSend.debug_st = ON;
				WRCS_DownloadFunc(nPtr,node_packet);
			}
			else	//자기 ID 아니면 계산된 IP 로 전송.						
			{
//2016-11-08 다른 장비일 땐 폴링 함.				WRCS_DownLoadGiveupTimerSet(TRUE);
				SetDirection(DIRECTION_DOWNLOAD, NodePacket, FALSE);
				
				for ( i = 0; i < 4; i++) nPtr->ip[i] = DstIp[i];
				//WRCS_DownloadFunc(nPtr,node_packet);				
				RcodeSetFunc(RCODE_INT_TBD, RCODE_PD_GUI, SET, nPtr);		//Internal, gui
				GenBodyFrame(id0, id1, id2, (INT8U *)rBody->SubData, rBody->SubLength, Comm, nPtr, 0, NodePacket);
				if (DebugCheckFunc(node_packet->node.np_type, DEBUG_2ND_RX_ENABLE)) nPtr->WRCSSend.debug_st = ON;
				WRCS_ProDataAckTx(nPtr);

				//fw_dbgf( D_COM_CK, "PC -> ETC UNIT[%d] Download RQST IP[%d][%d][%d][%d] SendNodeType[%d]\n", Ret, nPtr->ip[0], nPtr->ip[1], nPtr->ip[2], nPtr->ip[3], NodePacket);

				//ETHCommTransmitData((INT8U *)rBody->SubData, rBody->SubLength, Comm, nPtr);
			}			
		}
		/////////////////////////		  
		break;

#if 1

		case Module_DownloadCMD:
		case Module_DownloadCMDConfirm:
		case Module_DownLoadData:
		case Module_DownLoadDataConfirm:
		case Module_DownloadCMD_UpdateTime: 	//2015-10-04
		{
			NODE_PACKET_TYPE SendNodeType = 0;
			INT8U UnitType = UNIT_TYPE_DTU; 	//0xFF : DTU, 0xEF : PSU


			Ret = SubIDToIpInformation((ST_SubIDStr *)&rBody->SubID, DstIp, COMM_SERIAL, &NodePacket); 
	
		
			if (DebugCheckFunc(node_packet->node.np_type, DEBUG_2ND_RX_ENABLE)) fw_dbgf( D_INFO, VT_GREEN "MDL DownLoad SubData [0x%x][0x%x][0x%x]" VT_END, rBody->SubData[0],rBody->SubData[1],rBody->SubData[2] );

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
				if (DebugCheckFunc(node_packet->node.np_type, DEBUG_2ND_RX_ENABLE)) fw_dbgf( D_INFO, VT_GREEN "Recv Download 0x%x Command" VT_END, Comm );

				SetDirection(DIRECTION_DOWNLOAD, nPtr->SendNodeType, FALSE);
				for ( i = 0; i < 4; i++) g_SysSts->SetDirect_DownLoadIp[i] = node_packet->node.ip[i];	//Return Backup
				g_SysSts->SetDirect_DownLoadRcode = rBody->RCode.Data;									//Return Backup

#ifdef NEVER	//2016-07-28 unuse
				if (Comm == Module_DownloadCMD_UpdateTime)	//2015-03-20
				{
					if (UnitType != 0xFF)
					{
						FwUpdateModeSetFunc(UnitType, rBody->SubData[6]);
					}
				}		
#endif /* NEVER */

				//fw_dbgf( D_COM_CK, VT_BLUE "UnitType[0x%x], Send Node %s\n" VT_END, UnitType, Node_type_str(SendNodeType));
				
				if (UnitType == UNIT_TYPE_DTU)	//DTU
				{
					nPtr->SendNodeType = SendNodeType;
					GenBodyFrame(id0, id1, id2, (INT8U *)&rBody->SubData[3], (rBody->SubLength - 3), Comm, nPtr, 0, nPtr->SendNodeType);	
					if (rBody->SubData[1] == 0x01)		//Siso Type
						for ( i = 0; i < 4; i++) nPtr->ip[i] = g_IRoSts->FpgaIP[DTU_SISO][i];//g_NodeMappingTable[SendNodeType].ip[i];
					else
						for ( i = 0; i < 4; i++) nPtr->ip[i] = g_IRoSts->FpgaIP[DTU_MIMO][i];
					if (DebugCheckFunc(node_packet->node.np_type, DEBUG_2ND_RX_ENABLE)) nPtr->WRCSSend.debug_st = ON;
					WRCS_ProDataAckTx(nPtr);
				}
				else if (UnitType == UNIT_TYPE_PSU)	//PSU
				{
					if (DebugCheckFunc(node_packet->node.np_type, DEBUG_2ND_RX_ENABLE)) g_PsuPtr->AMPSend.debug_st = ON;
					nPtr->SendNodeType = SendNodeType;
					AMP_ProDataAckTx(PSU_IRO_DST_ID, 0, (INT8U *)&rBody->SubData[3], (rBody->SubLength - 3), WrcsDlCmdToAmpDlCmd(Comm), g_PsuPtr);
					//2016-09-06	g_PsuPtr->AMPSend.debug_st = OFF;
				}
				else //AMP
				{
					//if (DebugCheckFunc(node_packet->node.np_type, DEBUG_2ND_RX_ENABLE)) 
					g_AmpPtr[UnitType].AMPSend.debug_st = ON;
					nPtr->SendNodeType = SendNodeType;
					AMP_ProDataAckTx(UnitType, 0, (INT8U *)&rBody->SubData[3], (rBody->SubLength - 3), WrcsDlCmdToAmpDlCmd(Comm), &g_AmpPtr[UnitType]);
					//2016-09-06	g_AmpPtr[UnitType].AMPSend.debug_st = OFF;
				}
			}
			else
			{
//2016-11-08 다른 장비 다운로드 폴링 함.				WRCS_DownLoadGiveupTimerSet(TRUE);
				SetDirection(DIRECTION_DOWNLOAD, NodePacket, FALSE);
				g_SysSts->SetDirect_DownLoadRcode = rBody->RCode.Data;									//Return Backup
				
				for ( i = 0; i < 4; i++) nPtr->ip[i] = DstIp[i];
				//WRCS_DownloadFunc(nPtr,node_packet);			
				RcodeSetFunc(RCODE_INT_TBD, RCODE_PD_GUI, SET, nPtr);		//Internal, gui
				GenBodyFrame(id0, id1, id2, (INT8U *)rBody->SubData, rBody->SubLength, Comm, nPtr, 0, NodePacket);
				if (DebugCheckFunc(node_packet->node.np_type, DEBUG_2ND_RX_ENABLE)) nPtr->WRCSSend.debug_st = ON;
				WRCS_ProDataAckTx(nPtr);

				//if (DebugCheckFunc(node_packet->node.np_type, DEBUG_2ND_RX_ENABLE)) fw_dbgf( D_COM_CK, "PC -> ETC UNIT[%d] MDL Download RQST IP[%d][%d][%d][%d] SendNodeType[%d]\n", Ret, nPtr->ip[0], nPtr->ip[1], nPtr->ip[2], nPtr->ip[3], NodePacket);

				//ETHCommTransmitData((INT8U *)rBody->SubData, rBody->SubLength, Comm, nPtr);
			}
		}
		break;


		case C_DownloadCMD:
		case C_DownloadCMDConfirm:
		case C_DownLoadData:
		case C_DownLoadDataConfirm:	
		{
//			Ret = SubIDToIpInformation((ST_SubIDStr *)&rBody->SubID, DstIp, COMM_SERIAL, &NodePacket);

//			fw_dbgf( D_INFO, VT_GREEN "CDL DownLoad SubData [0x%x][0x%x][0x%x]\n" VT_END, rBody->SubData[0],rBody->SubData[1],rBody->SubData[2] );
//			if (Ret == OWN_QRO_RET)
			{
				WRCS_C_DownloadFunc(nPtr,node_packet);
			}
		}
		break;
#endif

		case DebugModeSetQue:
		{
			memcpy((INT8U *)&g_SysSts->Debug[0], (INT8U *)&rBody->SubData[0], 3);
			RcodeSetFunc(RCODE_MiBOS, 0, RESET, nPtr);		// Rsps -> PC : Rcode RCODE_MiBOS
			GenBodyFrame(id0, id1, id2, (INT8U *)rBody->SubData, rBody->SubLength, Comm, nPtr, 0, nPtr->SendNodeType);	
			if (DebugCheckFunc(node_packet->node.np_type, DEBUG_2ND_RX_ENABLE)) nPtr->WRCSSend.debug_st = ON;
			WRCS_ProDataAckTx(nPtr);			

			g_SysSts->DebugOffCnt = 0;

			if ( (g_SysSts->Debug[0] == DEBUG_1ST_ENABLE) &&
				 (g_SysSts->Debug[1] == DEBUG_2ND_ALL_ENABLE) &&
				 (g_SysSts->Debug[2] == DEBUG_3TH_ALARM_REPORT) )
			{
				if( rBody->SubLength >= (sizeof(ST_IRO_AlmDataStr) + 3) )		//ALARM Test Mode
				{
					memcpy((INT8U *)&g_IRoSts->IRoAlmTest.Data[0], (INT8U *)&rBody->SubData[3], sizeof(ST_IRO_AlmDataStr));
					g_SysSts->AlarmReportTestMode = TRUE;

					TimerRegist(TimerAlarmReportTest, Time1Min*10);
				}
				else
				{
					g_SysSts->AlarmReportTestMode = FALSE;
				}
			}
			else
			{
				g_SysSts->AlarmReportTestMode = FALSE;
			}
		}
		break;

		case TopologyQue:	//PC -> 최상위 장비 요청 
		{
			GuiRspsTopologyFunc();	//2015-01-07

			if (DebugCheckFunc(DEBUG_3TH_TOPOLOGY, DEBUG_2ND_RX_ENABLE)) 
			{
				fw_dbgf( D_COM_CK, VT_BLUE "TopologSendTotalPacketCnt[%d]\n" VT_END, g_SysSts->TopologSendTotalPacketCnt);
			}
			//if (SubIDToEtcUnitIpInformation((ST_SubIDStr *)&rBody->SubID, COMM_EHTERNET, &NodePacket) == OWN_QRO_RET)
			{
				
				for ( i = 0; (i < g_SysSts->TopologSendTotalPacketCnt) && ( i < TOPOLOG_PACKET_CNT ); i++)
				{
					RcodeSetFunc(RCODE_MiBOS, 0, RESET, nPtr);		// Rsps -> PC : Rcode RCODE_MiBOS
					GenBodyFrame(id0, id1, id2, (INT8U *)&g_TopologeBroadSts[i].SendData, g_TopologeBroadSts[i].SendLen, Comm, nPtr, 0, node_packet->node.np_type);	
					if (DebugCheckFunc(DEBUG_3TH_TOPOLOGY, DEBUG_2ND_RX_ENABLE)) 
						nPtr->WRCSSend.debug_st = ON;
					WRCS_ProDataAckTx(nPtr);	
					sys_sleep(10);
				}
			}
		}
		break;

		case TcpIpConnectCMD:

			if (SubIDToIpInformation((ST_SubIDStr *)&rBody->SubID, DstIp, COMM_SERIAL, &NodePacket) == OWN_QRO_RET)		//자기 RO
			{
				g_SysSts->SetDirect_TcpRcode = rBody->RCode.Data;										//Backup

				SetDirection(DIRECTION_TCP, nPtr->SendNodeType, FALSE);
				for ( i = 0; i < 4; i++) g_SysSts->SetDirect_TcpIp[i] = node_packet->node.ip[i]; //Backup

				
				for ( i = 0; i < 4; i++) nPtr->ip[i] = g_IRoSts->FpgaIP[DTU_SISO][i];
				GenBodyFrame(id0, id1, id2, (INT8U *)rBody->SubData, rBody->SubLength, Comm, nPtr, 0, NP_ADDON_DIGITAL);		//SISO ODU
				if (DebugCheckFunc(node_packet->node.np_type, DEBUG_2ND_RX_ENABLE)) nPtr->WRCSSend.debug_st = ON;
				WRCS_ProDataAckTx(nPtr);				

				//SetDirection(DIRECTION_TCP_MIMO, nPtr->SendNodeType, FALSE);
				//for ( i = 0; i < 4; i++) g_SysSts->SetDirect_TcpMimoIp[i] = node_packet->node.ip[i]; //Backup
				for ( i = 0; i < 4; i++) nPtr->ip[i] = g_IRoSts->FpgaIP[DTU_MIMO][i];
				GenBodyFrame(id0, id1, id2, (INT8U *)rBody->SubData, rBody->SubLength, Comm, nPtr, 0, NP_IRO_DIGITAL_MIMO);		//MIMO ODU
				if (DebugCheckFunc(node_packet->node.np_type, DEBUG_2ND_RX_ENABLE)) nPtr->WRCSSend.debug_st = ON;
				WRCS_ProDataAckTx(nPtr);				
			}
			else	 //PC 다른 장비 요청 
			{
				SetDirection(DIRECTION_TCP, nPtr->SendNodeType, FALSE);				//nPtr->SendNodeType Src Node
				for ( i = 0; i < 4; i++) nPtr->ip[i] = DstIp[i];

				if (nPtr->SendNodeType == NP_UDP_UNDEFINE)
				{
					for ( i = 0; i < 4; i++) g_SysSts->SetDirect_TcpIp[i] = node_packet->node.ip[i];				//Src IP Backup
				}
				else
				{
					for ( i = 0; i < 4; i++) g_SysSts->SetDirect_TcpIp[i] = 0x00;								// Serial GUI. 
					nPtr->SendNodeType = NP_SERIAL_GUI;
				}
				g_SysSts->SetDirect_TcpRcode = rBody->RCode.Data;
				
				RcodeSetFunc(RCODE_INT_TBD, RCODE_PD_GUI, SET, nPtr);
				GenBodyFrame(id0, id1, id2, (INT8U *)rBody->SubData, rBody->SubLength, Comm, nPtr, 0, NodePacket);	
				if (DebugCheckFunc(node_packet->node.np_type, DEBUG_2ND_RX_ENABLE)) nPtr->WRCSSend.debug_st = ON;
				WRCS_ProDataAckTx(nPtr);	

				//fw_dbgf( D_COM_CK, "PC -> ETC UNIT[%d] Status RQST IP[%d][%d][%d][%d]\n", Ret, g_SysSts->SetDirect_Src_StatusIp[0], g_SysSts->SetDirect_Src_StatusIp[1], g_SysSts->SetDirect_Src_StatusIp[2], g_SysSts->SetDirect_Src_StatusIp[3]);
			}
		break;

		case TestResultCMD:
			if (SubIDToIpInformation((ST_SubIDStr *)&rBody->SubID, DstIp, COMM_SERIAL, &NodePacket) == OWN_QRO_RET)		//자기 RO
			{
				RcodeSetFunc(RCODE_MiBOS, 0, RESET, nPtr);		// Rsps -> PC : Rcode RCODE_MiBOS
				GenBodyFrame(id0, id1, id2, (INT8U *)g_SimReportSts, (sizeof(ST_SimReport)*SIM_MAX), Comm, nPtr, 0, node_packet->node.np_type);		
				if (DebugCheckFunc(node_packet->node.np_type, DEBUG_2ND_RX_ENABLE)) nPtr->WRCSSend.debug_st = ON;
				WRCS_ProDataAckTx(nPtr);				
			}
			else	 //PC 다른 장비 요청 
			{
				SetDirection(DIRECTION_SIM_REPORT, nPtr->SendNodeType, FALSE);				//nPtr->SendNodeType Src Node

				for ( i = 0; i < 4; i++) nPtr->ip[i] = DstIp[i];

				if (nPtr->SendNodeType == NP_UDP_UNDEFINE)
				{
					for ( i = 0; i < 4; i++) g_SysSts->SetDirect_SimReportIp[i] = node_packet->node.ip[i];				//Src IP Backup
				}
				else
				{
					for ( i = 0; i < 4; i++) g_SysSts->SetDirect_SimReportIp[i] = 0x00;								// Serial GUI. 
					nPtr->SendNodeType = NP_SERIAL_GUI;
				}
				g_SysSts->SetDirect_SimReportRcode = rBody->RCode.Data;
				
				RcodeSetFunc(RCODE_INT_TBD, RCODE_PD_GUI, SET, nPtr);
				GenBodyFrame(id0, id1, id2, (INT8U *)rBody->SubData, rBody->SubLength, Comm, nPtr, 0, NodePacket);	
				if (DebugCheckFunc(node_packet->node.np_type, DEBUG_2ND_RX_ENABLE)) nPtr->WRCSSend.debug_st = ON;
				WRCS_ProDataAckTx(nPtr);	

				//fw_dbgf( D_COM_CK, "PC -> ETC UNIT[%d] Status RQST IP[%d][%d][%d][%d]\n", Ret, g_SysSts->SetDirect_Src_StatusIp[0], g_SysSts->SetDirect_Src_StatusIp[1], g_SysSts->SetDirect_Src_StatusIp[2], g_SysSts->SetDirect_Src_StatusIp[3]);
			}
		break;
		default:
		break;
	}
}

void StsCheckConnectionSet( INT8U VfdControl )
{
	if (VfdControl) TimerRegist(TimerStsCheck, (Time1Min * 3L));			//VFD
	else            TimerRegist(TimerStsCheck, Time1Min);					//GUI

	g_IRoSts->IRoAlm.StsConFail = ALARM;
}

void StsCheckConnectionRst( void )
{	
	if(TimeOverCheck(TimerStsCheck)) 
	{
     	g_IRoSts->IRoAlm.StsConFail = NORMAL;
		TimerCancel(TimerStsCheck);
	}	
}

#define DEBUG_OPTIONS_FILE_NAME			"/tmp/dbgopt"
//semgrep	#define STR_DEBUG_OPTIONS_CONSOLE_WARN	"[ERR] Too few arguments. [$ echo [VAL1] [VAL2] [VAL3] > /tmp/dbgopt\n"
void get_debug_options_from_console (void)
{
	char buf[256] = {0,};
	if (access(DEBUG_OPTIONS_FILE_NAME, F_OK) == 0)
	{
		int fd = -1;
		int rd_size = 0;
		//int value = 0;
		int i = 0;
		int pos = 0;
		unsigned char dat[2] = {0,};
		if ((fd = open(DEBUG_OPTIONS_FILE_NAME, O_RDONLY)) >= 0)
		{
			if ((rd_size = read(fd, buf, 256)) > 0)
			{
				fw_dbgf(D_INFO, "[BUF] %s\n", buf);
				for (i=0; i<rd_size; i++)
				{
					if (isdigit(buf[i]) == 0)
					{
						buf[i] = '\0';
						break;
					}
				}
				dat[0] = BOUND(0, atoi(buf), 255);
				pos = i + 1;
				if (pos < rd_size)
				{
					for (i=pos; i<rd_size; i++)
					{
						if (isdigit(buf[i]) == 0)
						{
							buf[i] = '\0';
							break;
						}
					}
					dat[1] = BOUND(0, atoi(buf+pos), 255);
					pos = i + 1;
					if (pos < rd_size)
					{
						for (i=pos; i<rd_size; i++)
						{
							if (isdigit(buf[i]) == 0)
							{
								buf[i] = '\0';
								break;
							}
						}
						g_SysSts->Debug[2] = BOUND(0, atoi(buf+pos), 255);
						g_SysSts->Debug[0] = dat[0];
						g_SysSts->Debug[1] = dat[1];
						g_SysSts->DebugOffCnt = 0;
					}
					else
					{
						fw_dbgf(D_INFO, VT_RED "[ERR] Too few arguments. [$ echo [VAL1] [VAL2] [VAL3] > /tmp/dbgopt\n" VT_END);	//semgrep	fw_dbgf(D_INFO, VT_RED STR_DEBUG_OPTIONS_CONSOLE_WARN VT_END);
					}
				}
				else
				{
					fw_dbgf(D_INFO, VT_RED "[ERR] Too few arguments. [$ echo [VAL1] [VAL2] [VAL3] > /tmp/dbgopt\n" VT_END);	//semgrep	fw_dbgf(D_INFO, VT_RED STR_DEBUG_OPTIONS_CONSOLE_WARN VT_END);
				}
			}
			close(fd);
			remove(DEBUG_OPTIONS_FILE_NAME);
		}
	}
}



