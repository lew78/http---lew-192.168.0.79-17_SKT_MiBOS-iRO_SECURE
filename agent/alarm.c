#include "common_header.h"
#include "agent_define.h"
#include "agent_common_header.h"
#include "agent.h"


/*////////////////////////////////////////////////////////////////////////////*/
/*////////////////////////////////////////////////////////////////////////////*/
/*////////////////////////////////////////////////////////////////////////////*/
/* -------------------------------------------------------------------------- */
/* Definition                                                                 */
#define LOCAL_AGENT_NAME  "Alarm"
#define LOCAL_AGENT_INDEX AGENT_ALARM
#define D_ITEM            D_ALARM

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
int Alarm_Start( ST_QUEUE ** ppQueue, ST_Function_Table ** fun_tbl )
{
	return Local_Start( ppQueue, fun_tbl );
}

int Alarm_Stop( void )
{
	return Local_Stop( );
}

int Alarm_Stop_Signal( void )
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

/////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////
// Donor Information Update
////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////
extern void UpperNodeUseDataCheck(void);
extern void Lte08CwFreqCtrl(INT8U BandSel);	//2018-11-06 cw freq
extern void Lte21CwFreqCtrl(INT8U BandSel);
extern void UpNodeDataCopy_Lte08(INT8U UnitBrID, INT8U SrvNode, ST_UpnodeBroadStr *Sts);
extern void UpNodeDataCopy_Lte08_Clear(void);
extern void UpNodeDataCopy_Lte18(INT8U UnitBrID, INT8U SrvNode, ST_UpnodeBroadStr *Sts);
extern void UpNodeDataCopy_Lte18_Clear(void);
extern void UpNodeDataCopy_Lte26(INT8U UnitBrID, INT8U SrvNode, ST_UpnodeBroadStr *Sts);
extern void UpNodeDataCopy_Lte26_Clear(void);
extern void UpNodeDataCopy_Lte21(INT8U UnitBrID, INT8U SrvNode, ST_UpnodeBroadStr *Sts);
extern void UpNodeDataCopy_Lte21_Clear(void);
extern void UpNodeDataCopy_2G(INT8U UnitBrID, INT8U SrvNode, ST_UpnodeBroadStr *Sts);
extern void UpNodeDataCopy_2G_Clear(void);
extern void UpNodeDataCopy_3G(INT8U UnitBrID, INT8U SrvNode, ST_UpnodeBroadStr *Sts);
extern void UpNodeDataCopy_3G_Clear(void);
extern void UpNodeDataCopy_Ext3G(INT8U UnitBrID, INT8U SrvNode, ST_UpnodeBroadStr *Sts);
extern void UpNodeDataCopy_Ext3G_Clear(void);
extern INT8U RvsBrPathSel(ST_RVS_PATH_SEL *PathSel, INT8U BrID);
extern INT32S ConvLevelOneByte(INT8S *lvl);
extern void CWMeasureResultVal(INT8U OnOff, INT8U* CurrOnOff, INT8U Path, INT8S *RvsPwr, INT8U USE, INT8U RvsAttn);
extern void TimeTickCal(void);
/////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////

extern void ODU_Alarm_Status_Update(void);




/* -------------------------------------------------------------------------- */
/* Local Definition                                                           */
#define ALARM_REPORT_QUEUE_MAX		20
#define ALARM_BUF_MAX				1024		//Alarm 128개 *4 + a	1024


#define LOC_REMOTE				2

#define LOC_SERVICE_3G			1
#define LOC_SERVICE_2G			2
#define LOC_SERVICE_WI			3
#define LOC_SERVICE_LTE08		4
#define LOC_SERVICE_LTE18		5
#define LOC_SERVICE_LTE21		6
#define LOC_SERVICE_LTE4TH		7
#define LOC_SERVICE_TD_LTE		8
#define LOC_SERVICE_2G_LTE08	9
#define LOC_SERVICE_3G_LTE21	10		
#define LOC_SERVICE_LTE4TH_20M	11		//2016-06-23
#define LOC_SERVICE_LTE4TH_10M	12		//2016-06-23	
#define LOC_SERVICE_MDL			63

#define LOC_2ND_SERVICE_TX0_SISO		0
#define LOC_2ND_SERVICE_TX1_MIMO		1
#define LOC_2ND_SERVICE_RX0_SISO		8
#define LOC_2ND_SERVICE_RX1_MIMO		9

#define LOC_2ND_SERVICE_SERTOR0			0
#define LOC_2ND_SERVICE_SERTOR1			1
#define LOC_2ND_SERVICE_SERTOR2			2
	
#define LOC_2ND_MDL_RPT					0x0C
#define LOC_2ND_MDL_PSU					0x0D
#define LOC_2ND_MDL_RCU					0x0E
//#define LOC_2ND_MDL_DTU				0x0E
#define LOC_2ND_RMT_MDL_AMP_3G			0x81
#define LOC_2ND_RMT_MDL_AMP_2G			0x82
#define LOC_2ND_RMT_MDL_AMP_WI			0x83
#define LOC_2ND_RMT_MDL_AMP_LTE08		0x84
#define LOC_2ND_RMT_MDL_AMP_LTE18		0x85
#define LOC_2ND_RMT_MDL_AMP_LTE21		0x86
#define LOC_2ND_RMT_MDL_AMP_LTE4TH		0x87
#define LOC_2ND_RMT_MDL_AMP_TD_LTE		0x88
#define LOC_2ND_RMT_MDL_AMP_2G_LTE08	0x89
#define LOC_2ND_RMT_MDL_AMP_3G_LTE21	0x8A
#define LOC_2ND_RMT_MDL_RPT				0x8C
#define LOC_2ND_RMT_MDL_PSU				0x8D
#define LOC_2ND_RMT_MDL_RCU				0x8E
#define LOC_2ND_RMT_MDL_DTU_PORT0		0x90
#define LOC_2ND_RMT_MDL_DTU_PORT1		0x91
#define LOC_2ND_RMT_MDL_DTU_EXT_PORT0	0xA0
#define LOC_2ND_RMT_MDL_DTU_EXT_PORT1	0xA1
#define LOC_2ND_RMT_MDL_DTU_C0M			0xAF


#define RO_DIG_RVS_IN_LMT	(-400)		//-40dBm
#define MHS_AIR_RVS_OUT_LMT	(-200)		//-20dBm	//2016-06-27
#define MHS_INT_RVS_OUT_LMT	(-100)		//-10dBm

#define OUT_LOW_ALARM_5SEC  10	//2021-09-24

/* -------------------------------------------------------------------------- */
/* Local Variables Definition                                                 */

INT8U	DnrAlarmBuff[ALM_TYPE_INX_MAX][(ALARM_REPORT_QUEUE_MAX+1)][ALARM_BUF_MAX];
INT16U	DnrAlarmBuffCnt[ALM_TYPE_INX_MAX][(ALARM_REPORT_QUEUE_MAX+1)];// = {0,};
INT8U	DnrAlarmBuffFront[ALM_TYPE_INX_MAX];// = {0,};
INT8U	DnrAlarmBuffRear[ALM_TYPE_INX_MAX];// = {0,};


INT8U	AlarmReportBuff[ALM_TYPE_INX_MAX][ALARM_BUF_MAX];			//실제 전송 Data, Retry
INT16U	AlarmReportBuffCnt[ALM_TYPE_INX_MAX];// = {0,};			//실제 전송 Data 수 , Retry

const ST_OwnIPSubStr defaultip = { {192,168,0,150},
								   {255,255,0,0},
								   {192,168,0,1},
								   {0x00,0x00,0x00,0xF0,0xF0,0xF0}
								 };

INT32U TimerAcAlarm = 0;


INT16U TreeChkcnt = 0;
/* -------------------------------------------------------------------------- */
/* Local Functions Definition                                                 */

/////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////
//AUTO ID
////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////
void AutoIDChekcFunc(void);
int IpConflictCheckFunc(INT8U *dstip);
INT8U INIT_QRO_ID_SET(INT8U *Step);
INT8U QRO_ID_SET(INT8U *Step);
INT8U OwnIpROCascadeIDReturnFunc(INT8U OwnIp );
////AUTO ID End/////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////

/////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////
//Alarm
////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////
INT16S FwdPwrChange(INT8U *SrcData);
void FwdOutAlmChkFunc(INT8U AmpInx, INT8U *AlarmCnt);

void LimitAlarmCheck(void);
INT8U HighLimitCheck(INT16S DetLvl,INT16S LimitLvl,INT16S Offset, INT8U CurrentAlarm);
INT8U LowLimitCheck(INT16S DetLvl,INT16S LimitLvl,INT16S Offset, INT8U CurrentAlarm);
INT8U LimitAlarmUpdate( INT8U CurrAlarm, INT8U PreAlarm, INT16U AlarmIndex, INT16U AlarmCheckTime);	
INT8U RssiLimitAlarmUpdate( INT8U CurrAlarm, INT8U PreAlarm, INT16U AlarmIndex, INT16U AlarmCheckTime);	//2022-02-24
INT8U UPdateExpioAlarm(INT8U CurSts, INT8U PreSts, INT8U AlarmIndex, INT16U RefCheckCnt);
void StatusUpdate(void);
void AutoFanControl(void);

void SmsAlarm( void );
void ResetAlarmRptFunc (ST_ProtocolPtr *nPtr);
void AlarmReportFunc(void);
void AlarmStatusUpdate(void);
INT8U SuppressionAlmUpDate(INT8U DataInx, INT8U BitInx, INT8U *CurSts, INT8U *SupCurSts, INT16U *AlmContiTimer, INT16U *NormalContiTimer, INT8U *AlmCnt);
void SuppressionAlarmCheckUpdate(void);
INT8U UPdateAlarm(INT8U DataIndex, INT8U *CurSts, INT8U *PreSts, INT8U Bit, INT8U *ChangeFlag, INT8U Mask, INT8U *AlarmTimer, INT8U *OccuAlmCnt, INT8U OccuAlmCheckFlag);
INT32U DnrAlarmCheckUpdate(INT8U TotMask);
void SmsDnrAlarm_Check(void);
INT16U SmsDnrAlarmReport(INT8U AlmType, ST_IRO_AlmDataStr *CurAlarm, ST_IRO_AlmDataStr *ChangeAlarm, INT8U *CurrBuff, INT8U BuffPos);
INT8U Pd_Dig_Alm_Check(void);
INT8U Ref_Sig_10MHz_Alm_Check(void);
////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////

////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////
// DPD Alarm 
////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////
void DpdAlarmCheck(void);
void DpdReset(INT8U AmpIndex);
void DpdFbAlarmSet(INT8U AmpIndex, INT8U AlarmData);
void DpdErrAlarmSet(INT8U AmpIndex, INT8U AlarmData);
void DpdAlarm_Casue(INT8U AmpIndex);
void DpdFbBufferClear(INT8U AmpIndex, INT8U AttPairOnCtrlFlag);
void DpdErrBufferClear(INT8U AmpIndex);
void DpdFbAlarmCheck(INT8U AmpIndex, INT8U *Step);
void DpdErrorAlarmCheck(INT8U AmpIndex, INT8U *Step);
////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////

/////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////
// Alarm Log
/////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////
void AlarmLog_Routine (void);
void AlarmReportQueueInit(INT8U AlmType);
INT8U AlarmReportQueueEnPos(INT8U AlmType);
INT8S AlarmReportQueueDe(INT8U AlmType, INT8U SemCheckFlag);
INT8U AlarmReportQueueEmpty(INT8U AlmType);
INT8U AlarmReportQueueIsFull(INT8U AlmType);
void AlmReportDataMakeFunc(INT8U AlmFlag, INT8U AlmData, INT16U MainAid, INT8U MainLen, 
							INT8U LocUse, INT8U AlmReasonUse, INT8U AlmInformUse,
							INT8U LocType, INT8U LocService, INT8U HiLoc2nd, INT8U LoLoc2nd,
							INT16U AlmCauseAid, INT8U AlmCauseLen, INT8U *AlarmCauseData,
							INT16U AlmInfoAid, INT8U AlmInfoLen, INT8U *AlarmInfoData,
							INT16U *DataCntVal, INT8U *CurrBuff, INT8U *SysTimeVal);
/////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////


void FrontLEDStausOut(void);

/////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////
// Spurious
/////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////
void SpuriousAlarmCheckFunc(INT8U AmpUsePath, INT8U Path);		//Path : Air or Internal
void SpuriousSumAlarmCheckFunc(INT8U Path);		//Path : Air or Internal
/////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////


void RssiHighAlarmChk(INT8U AmpInx, INT8U *AlarmCnt);	//2021-09-24

void PayloadOffNotiCheck(INT8U *AlarmCnt);	//2025 pncr 25-12-03

extern void Little_to_Big_INT16U(INT8U *Dst, INT16U Src);	//2021-09-24:11-25
extern void _0dot1dB_16SToIntegerdotDecimal(INT16S SrcData, INT8U *DstData);	//2021-09-24:11-25
extern INT8U Get_EsgModeSts(INT8U AmpInx);		//2025 pncr 26-01-14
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

#define RSSI_DEFAULT_VALUE	0x9C	//-100		//2021-09-24:11-25

static void Local_Init( void )
{

	INT16U i = 0;
	

	for(i = 0; i < sizeof(ST_IRO_AlmDataStr); i++)
	{
		*((INT8U *)g_SmsDnrPreAlm + i) = 0;		// init
		*((INT8U *)g_SmsDnrAlmChange + i) = 0;	// init

		//2015-08-28
//2016-08-17			*((INT8U *)g_SuppressionAlarm + i) = 0;			// init			// 백업 할지 여부 ?
		*((INT8U *)g_SuppressionPreAlm + i) = 0;		// init
		*((INT8U *)g_SuppressionAlmChange + i) = 0;		// init

		g_IRoSts->SuppressionAlm.Data[i] = 0x00;	// init
	}
	
	for(i = 0; i < sizeof(ST_SmsDnrAlarmTimer); i++)
	{
		*((INT8U *)g_SmsDnrAlmTimer + i) = 0; 				// init

		*((INT8U *)g_SuppressionAlmTimer + i) = 0; 			// init
		*((INT8U *)g_SmsDnrOccuAlmCnt + i) = 0;				// init
		
		*((INT8U *)g_SuppressionOccuAlmTimer + i) = 0; 	// init
		*((INT8U *)g_SuppressionNormalTimer + i) = 0; 		// init		
	}
	//g_SysSts->AlmSts.DnrAlarmSndCnt = 0;	


//	printf("ST_SmsDnrAlarmTimer[%d] ST_SuppressionAlmTimer[%d]\n", sizeof(ST_SmsDnrAlarmTimer),sizeof(ST_SuppressionAlmTimer));

	//memset(DnrAlarmBuffFront, 0x00, ALM_TYPE_INX_MAX);
	//memset(DnrAlarmBuffRear, 0x00, ALM_TYPE_INX_MAX);

	memset(AlarmReportBuffCnt, 0x00, ALM_TYPE_INX_MAX);
	memset(DnrAlarmBuffCnt, 0x00, (ALM_TYPE_INX_MAX * (ALARM_REPORT_QUEUE_MAX+1)));

	AlarmReportQueueInit(ALM_TYPE_INX_CURR);		//2015-08-29
	AlarmReportQueueInit(ALM_TYPE_INX_SUP);			//2015-08-29
//2015-08-28	g_SysSts->TimerSts.TimerAlmReportRetry = get_tickcount();
//2015-08-28	g_SysSts->TimerSts.TimerAlmReportRetryLmt = (Time1Sec * 30L);	//2015-05-15	(Time1Sec * 10L);

	TimerRegist(TimerAlmReportRetry, (Time1Sec * 30L));		//2015-08-28
	TimerRegist(TimerSupAlmReportRetry, (Time1Sec * 30L));		//2015-08-28

	TimerRegist(TimerDpdAlarmCheck, (Time1Sec * 10L));

	TimerRegist(TimerFwdLowLmtAlarm, (Time1Sec * 5L));

	TimerRegist(TimerLmtAlmCheck, (Time1Sec * 3L));		//2015-10-16


	TimerRegist(TimerSysTick, Time1Sec);

	TimerRegist(TimerDpdAlarmCheck, Time1Sec*60);

	TimerAcAlarm	= get_tickcount();

	g_IRoSts->CurrExtFANOnOff = 0xFF;
	//g_IRoSts->CurrFAN2OnOff   = 0xFF;

	TreeChkcnt = 0;

	g_SysSts->OduSts.QroAutoIdSetSetp = QRO_ID_SET_NOT_USE;
	g_SysSts->OduSts.QroAutoIdSetErrorFlag = FALSE;


	for(i = 0; i < PAU_MAX; i++)
	{
		g_SysSts->AmpSts.FwdAmpOffCase[i] = 0x0f; // Unknown			//2016-12-06
	}


	//2021-09-24

	for(i = 0; i < PAU_PATH_INX_MAX; i++)
	{
		g_SysSts->CurrRssiHighAlm[i] = 0xFF; 
		g_SysSts->RssiPayLoadCtrlSts[i] = RSSI_PAYLOAD_RECOVERY_WAIT_TIME+1;
		g_SysSts->RssiAlmClearFlag[i] = FALSE;		//2021-12-20
	}

	//2021-09-24:11-25
	g_IRoSts->Rssi_Lte08_S[0] = RSSI_DEFAULT_VALUE;	//-100dbm 
	g_IRoSts->Rssi_Lte18_S[0] = RSSI_DEFAULT_VALUE;	//-100dbm 
	g_IRoSts->Rssi_3G_S[0] = RSSI_DEFAULT_VALUE;	//-100dbm 
	g_IRoSts->Rssi_Lte21_S[0] = RSSI_DEFAULT_VALUE;	//-100dbm 
	g_IRoSts->Rssi_Lte26_20M_S[0] = RSSI_DEFAULT_VALUE;	//-100dbm 
	g_IRoSts->Rssi_Lte26_10M_S[0] = RSSI_DEFAULT_VALUE;	//-100dbm 

	g_IRoSts->Rssi_Lte08_M[0] = RSSI_DEFAULT_VALUE;	//-100dbm 
	g_IRoSts->Rssi_Lte18_M[0] = RSSI_DEFAULT_VALUE;	//-100dbm 
	g_IRoSts->Rssi_3G_M[0] = RSSI_DEFAULT_VALUE;	//-100dbm 
	g_IRoSts->Rssi_Lte21_M[0] = RSSI_DEFAULT_VALUE;	//-100dbm 
	g_IRoSts->Rssi_Lte26_20M_M[0] = RSSI_DEFAULT_VALUE;	//-100dbm 
	g_IRoSts->Rssi_Lte26_10M_M[0] = RSSI_DEFAULT_VALUE;	//-100dbm 

	
}

static void Local_Routine( void )
{
	AutoIDChekcFunc();

	UpperNodeUseDataCheck();

	ODU_Alarm_Status_Update();
	LimitAlarmCheck();
	StatusUpdate();
	AutoFanControl();
	FrontLEDStausOut();

	TimeTickCal();
	DpdAlarmCheck();

	AlarmReportFunc();
	SmsAlarm();

	AlarmLog_Routine();


#ifdef NEVER	//
	fw_dbgf ( D_INFO, "EPD R2 [%d]\n", Expander_Read( EPD_IO_2 ) );
	fw_dbgf ( D_INFO, "EPD R3 [%d]\n", Expander_Read( EPD_IO_3 ) );

	/* ---------------------------------------- */
	/* ADC */
	ST_ADC adc;
	command(COMMAND_ADC_GET, &adc);

	fw_dbgf( D_INFO, "ADC[0] = %d \n", adc.ADC[ADC_CH_TEMP ]);
	fw_dbgf( D_INFO, "ADC[1] = %d \n", adc.ADC[ADC_CH_3_3VD]);
	fw_dbgf( D_INFO, "ADC[2] = %d \n", adc.ADC[ADC_CH_1_0VD]);
	fw_dbgf( D_INFO, "ADC[3] = %d \n", adc.ADC[ADC_CH_5_6VA]);


	Expander_Write( EPD_IO_0, EPD_MASK_LOW );
	sys_sleep(1500);
	Expander_Write( EPD_IO_0, EPD_MASK_HIGH );
	sys_sleep(1500);
#endif /* NEVER */
	
}



/////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////
//AUTO ID
////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////



int IpConflictCheckFunc(INT8U *dstip)
{

	//char dstip[8] = { 192, 0x2E, 168, 0x2E, 0, 0x2E, 50, 0x00};
	//char dstip[4] = { 192, 168, 0, 50};
	char Chardstip[20] = { 0,};
	int Ret = ERR_FAIL;
	memset(Chardstip, 0x00, 20);
	snprintf(Chardstip, sizeof(Chardstip), "%d.%d.%d.%d", dstip[0], dstip[1], dstip[2], dstip[3]);	//semgrep	sprintf(Chardstip, "%d.%d.%d.%d", dstip[0], dstip[1], dstip[2], dstip[3]);

	//fw_dbgf( D_PRO_CK, VT_RED "check_arp[%d][0x%x]\n" VT_END, check_arp(Chardstip), check_arp(Chardstip));
	Ret = check_arp(Chardstip);
	
	fw_dbgf( D_PRO_CK, VT_RED "check_arp IP[%d][%d][%d][%d] Ret[%d][0x%x]\n" VT_END, dstip[0],dstip[1],dstip[2],dstip[3], Ret, Ret);
	//check_arp(dstip);

	return Ret;
}

INT8U INIT_QRO_ID_SET(INT8U *Step)
{
	INT8U MaskFlag = 0xFF;	//2016-01-18

	switch(*Step)
	{
		case QRO_ID_INIT_SET_DEFAULT_IP_SET:		// Defult IP 설정.

			//Debug
			g_SysSts->Debug[0] = SET;
#ifdef NEVER	//2020-04-17
			g_SysSts->Debug[0] = SET;
			g_SysSts->Debug[1] = SET;
			g_SysSts->Debug[2] = DEBUG_3TH_ID_INIT_SET;
#endif /* NEVER */

			EthernetInitSet((INT8U *)&defaultip.IpAddr[0], (INT8U *)&defaultip.MacAddr[0]);
			memcpy((INT8U *)&g_SysSts->IPSts.OwnIp.IpAddr[0], (INT8U *)&defaultip.IpAddr[0], 4);
			memcpy((INT8U *)&g_SysSts->IPSts.OwnIp.MacAddr[0], (INT8U *)&defaultip.MacAddr[0], 6);
			*Step = QRO_ID_INIT_SET_RO_ID_CHECK;

			if (DebugCheckFunc(DEBUG_3TH_ID_INIT_SET, DEBUG_2ND_TX_ENABLE)) fw_dbgf( D_ERR, VT_GREEN "INIT Default IP SET/ Next Step[%d]\n" VT_END,*Step);
		break;
		
		case QRO_ID_INIT_SET_RO_ID_CHECK:
			//2016-02-26	if (((g_SysSts->SysSubID.Data[2] > 0x07) && (g_SysSts->SysSubID.Data[2] < 0xFF)) || (g_SysSts->SysSubID.Data[2] == 0xFF)) 	*Step = QRO_ID_INIT_SET_RO_ID_INIT;
			if ((((g_SysSts->SysSubID.Data[2]&0x0F) > 0x07) && (g_SysSts->SysSubID.Data[2] < 0xFF)) || (g_SysSts->SysSubID.Data[2] == 0xFF)) 	*Step = QRO_ID_INIT_SET_RO_ID_INIT;
			else																														*Step = QRO_ID_INIT_SET_OPT_CHECK;

			g_SysSts->OduSts.OptStsCheckCnt = 0;

			if (DebugCheckFunc(DEBUG_3TH_ID_INIT_SET, DEBUG_2ND_TX_ENABLE)) fw_dbgf( D_ERR, VT_GREEN "RO ID[2] Check/ Next Step[%d]\n" VT_END,*Step);
		break;

		case QRO_ID_INIT_SET_RO_ID_INIT:
			g_SysSts->SysInitSubID.Data[0] = 0xFF;
			g_SysSts->SysInitSubID.Data[1] = 0xFF;
			g_SysSts->SysInitSubID.Data[2] = 0xFF;
			*Step = QRO_ID_INIT_SET_OPT_CHECK;

			if (DebugCheckFunc(DEBUG_3TH_ID_INIT_SET, DEBUG_2ND_TX_ENABLE)) fw_dbgf( D_ERR, VT_GREEN "ID 0xFF Init Set/ Next Step[%d]\n" VT_END,*Step);
		break;

	
		case QRO_ID_INIT_SET_OPT_CHECK:
			//Odu 통신 되고 2초후 
			//g_SysSts->OduSts.OduSerFirstRecvFlag = TRUE; //Test;

			
			if ((g_SysSts->OduSts.OduSerFirstRecvFlag || g_SysSts->OduSts.OduEthFirstRecvFlag) && (g_SysSts->OduSts.OptStsCheckCnt++ > 90))//20))		//V1.6.00 2013-04-18, 초기 ID  광 알람 체크 시간 .//About ETH_OSTIMEDLY*100 = 2.5Sec
			{
				g_SysSts->OduSts.OptStsCheckCnt = 100;

				if (g_IRoSts->AroRingConnect == RING_SWITCHING)	//2016-05-11
				{
					//EXT0
					if ((g_IRoSts->IRoAlm.ExtLD0Fail == NORMAL) && (g_IRoSts->IRoAlm.ExtPD0Fail == NORMAL) && (g_IRoSts->IRoAlm.DigtalBDFail == NORMAL))
					{
						*Step = QRO_ID_INIT_SET_SYSSUBID_CHECK;
					}
				}
				else
				{
					if ((g_IRoSts->IRoAlm.LD0Fail == NORMAL) && (g_IRoSts->IRoAlm.PD0Fail == NORMAL) && (g_IRoSts->IRoAlm.DigtalBDFail == NORMAL))
					{
						*Step = QRO_ID_INIT_SET_SYSSUBID_CHECK;
					}
				}
				

			}

			if ((g_SysSts->OduSts.OduLinkFail[COMM_SERIAL] == ALARM))// && (QMROSts->QMROAlm.DigtalBDLinkFail == Alarm))
			{
				//Link Fail 시 
				//자기가 가지고 있던 값으로 Ethernet Init 하고 종료.

				// ID가 0xFF,0xFF,0xFF 때 처리???????????
				
				SubIDToOwnIpMacInformation(&g_SysSts->SysSubID, FALSE);
				EthernetInitSet((INT8U *)&g_SysSts->IPSts.OwnIp.IpAddr[0], (INT8U *)&g_SysSts->IPSts.OwnIp.MacAddr[0]); 

				*Step = QRO_ID_INIT_SET_COMPLETE;

				if (DebugCheckFunc(DEBUG_3TH_ID_INIT_SET, DEBUG_2ND_TX_ENABLE)) 
				{
					fw_dbgf( D_ERR, VT_RED "Optic Status Check SysSubID[0x%x][0x%x][0x%x], ip[%d][%d][%d][%d], mac[0x%x][0x%x][0x%x][0x%x][0x%x][0x%x]/ Next Step[%d]\n" VT_END, 
						g_SysSts->SysSubID.Data[0], g_SysSts->SysSubID.Data[1], g_SysSts->SysSubID.Data[2],
						g_SysSts->IPSts.OwnIp.IpAddr[0],g_SysSts->IPSts.OwnIp.IpAddr[1],g_SysSts->IPSts.OwnIp.IpAddr[2],g_SysSts->IPSts.OwnIp.IpAddr[3],
						g_SysSts->IPSts.OwnIp.MacAddr[0], g_SysSts->IPSts.OwnIp.MacAddr[1], g_SysSts->IPSts.OwnIp.MacAddr[2],
						g_SysSts->IPSts.OwnIp.MacAddr[3], g_SysSts->IPSts.OwnIp.MacAddr[4], g_SysSts->IPSts.OwnIp.MacAddr[5], *Step);
				}				
			}
			
	
			if (DebugCheckFunc(DEBUG_3TH_ID_INIT_SET, DEBUG_2ND_TX_ENABLE)) 
			{
				fw_dbgf( D_ERR, VT_GREEN "Optic Status Check OduSerFirstRecvFlag[%d], OduEthFirstRecvFlag[%d], OptStsCheckCnt[%d], Main LD,PD,DigAlm [%d][%d][%d],Ext0 LD,PD [%d][%d] OduSerLinkFail[%d]/ Next Step[%d]\n" VT_END, 
					g_SysSts->OduSts.OduSerFirstRecvFlag, g_SysSts->OduSts.OduEthFirstRecvFlag, g_SysSts->OduSts.OptStsCheckCnt,
					g_IRoSts->IRoAlm.LD0Fail, g_IRoSts->IRoAlm.PD0Fail, g_IRoSts->IRoAlm.DigtalBDFail, 
					g_IRoSts->IRoAlm.ExtLD0Fail, g_IRoSts->IRoAlm.ExtPD0Fail, g_SysSts->OduSts.OduLinkFail[COMM_SERIAL], *Step);
			}
			
		break;

		case QRO_ID_INIT_SET_SYSSUBID_CHECK:
			
			if ((g_SysSts->SysSubID.Data[0] == 0xFF) &&
				(g_SysSts->SysSubID.Data[1] == 0xFF) &&
				(g_SysSts->SysSubID.Data[2] == 0xFF))
			{
				//ID가 0xFF면 odu FrameID 정보로.
				*Step = QRO_ID_INIT_SET_DIGBD_ID_JOINT_RCU_ID_SEND;	
			}
			else
			{
				g_SysSts->OduSts.IpConflictCheckCnt = 0;		//2014-06-04
				g_SysSts->OduSts.IpConflictCheck = FALSE;		//2014-06-04
				g_SysSts->OduSts.ArpCheckCnt = 0;			    //2014-06-04

				*Step = QRO_ID_INIT_SET_IP_CONFLICT_RQST;
			}
			
			if (DebugCheckFunc(DEBUG_3TH_ID_INIT_SET, DEBUG_2ND_TX_ENABLE)) 
			{
				fw_dbgf( D_ERR, VT_GREEN "Sys ID Check[0x%x][0x%x][0x%x]/ Next Step[%d]\n" VT_END,g_SysSts->SysSubID.Data[0],g_SysSts->SysSubID.Data[1],g_SysSts->SysSubID.Data[2],*Step);
			}
		break;

		
		case QRO_ID_INIT_SET_IP_CONFLICT_RQST:
		{
			INT8U ArpChkCnt = 10;
			
			if (g_SysSts->OduSts.ArpCheckCnt == 0)
			{
				SubIDToOwnIpMacInformation(&g_SysSts->SysSubID, FALSE);		//Default IP로 설정된 상태에서 자신 IP로 상태 요청 IP 충돌 체크.
				memcpy((INT8U *)&g_SysSts->OduSts.IpConflictCheckIP[0], (INT8U *)&g_SysSts->IPSts.OwnIp.IpAddr[0], 4);
			}
			
			if (IpConflictCheckFunc((INT8U *)&g_SysSts->IPSts.OwnIp.IpAddr[0]) == ERR_SUCCESS) 	g_SysSts->OduSts.IpConflictCheck = TRUE;
			else 																				g_SysSts->OduSts.IpConflictCheck = FALSE;

			if ((g_SysSts->SimStep == SIM_AUTO_ID_SET) || (g_SysSts->SimStep == SIM_AUTO_ID_CHK))
			{
				ArpChkCnt = 3;
			}
			else
			{
				ArpChkCnt = 10;
			}

			if ((g_SysSts->OduSts.ArpCheckCnt++ > ArpChkCnt) || (g_SysSts->OduSts.IpConflictCheck == TRUE))//2016-11-03	if ((g_SysSts->OduSts.ArpCheckCnt++ > 10) || (g_SysSts->OduSts.IpConflictCheck == TRUE))
			{
				*Step = QRO_ID_INIT_SET_IP_CONFLICT_CHECK;
			}
			else
			{
				sys_sleep(500);	
			}

			if (DebugCheckFunc(DEBUG_3TH_ID_INIT_SET, DEBUG_2ND_TX_ENABLE)) 
			{
				fw_dbgf( D_ERR, VT_GREEN "Sys ID[0x%X][0x%X][0x%X]\n" VT_END,g_SysSts->SysSubID.Data[0],g_SysSts->SysSubID.Data[1],g_SysSts->SysSubID.Data[2]);
				fw_dbgf( D_ERR, VT_GREEN "QWN IP RQST[%d][%d][%d][%d]\n" VT_END	,g_SysSts->IPSts.OwnIp.IpAddr[0]
																			,g_SysSts->IPSts.OwnIp.IpAddr[1]
																			,g_SysSts->IPSts.OwnIp.IpAddr[2]
																			,g_SysSts->IPSts.OwnIp.IpAddr[3]);
				fw_dbgf( D_ERR, VT_GREEN "IP CONFLICT Statu RQST IpConflictCheck[%d], ArpCheckCnt[%d]/ NEXT Step[%d]\n" VT_END, g_SysSts->OduSts.IpConflictCheck, g_SysSts->OduSts.ArpCheckCnt, *Step);
			}
		}
		break;
		
		case QRO_ID_INIT_SET_IP_CONFLICT_CHECK:		//자신 IP로 응답이 있는지 체크
		{
			if (g_SysSts->OduSts.IpConflictCheck == TRUE) //IP 충돌
			{
				//중복 ID Alarm ??????????????????????
			
				EthernetInitSet((INT8U *)&defaultip.IpAddr[0], (INT8U *)&defaultip.MacAddr[0]);	

				g_SysSts->SysSubID.Data[0] = 0xFF; 			
				g_SysSts->SysSubID.Data[1] = 0xFF; 
				g_SysSts->SysSubID.Data[2] = 0xFF; 

				*Step = QRO_ID_INIT_SET_DEFAULT_IP_SET;

				//*Step = QRO_ID_INIT_SET_DIGBD_ID_JOINT_RCU_ID_SEND;

				if (DebugCheckFunc(DEBUG_3TH_ID_INIT_SET, DEBUG_2ND_TX_ENABLE)) 
				{
					fw_dbgf( D_ERR, VT_RED "IP CONFLICT OCCURRENCE\n" VT_END);
				}
			}

			if (g_SysSts->OduSts.IpConflictCheckCnt++ > 50) 	//About 2Sec, EthernetTask(20ms 시)	, 응답 없음.//IP 충돌없음
			{
				// 실제 응답이 없는 건지,  못 받아서 없는 건지 ?????????????????????
				SubIDToOwnIpMacInformation(&g_SysSts->SysSubID, FALSE);
				
				EthernetInitSet((INT8U *)&g_SysSts->IPSts.OwnIp.IpAddr[0], (INT8U *)&g_SysSts->IPSts.OwnIp.MacAddr[0]); 

				g_SysSts->OduSts.IpConflictCheckCnt = 0;
				*Step = QRO_ID_INIT_SET_DIGBD_ID_JOINT_RCU_ID_SEND;
				
				if (DebugCheckFunc(DEBUG_3TH_ID_INIT_SET, DEBUG_2ND_TX_ENABLE)) 
				{
					fw_dbgf( D_ERR, VT_YELLOW "NO IP CONFLICT OCCURRENCE\n" VT_END);
				}
			}
			else if (g_SysSts->OduSts.IpConflictCheckCnt == 25)
			{
				if (IpConflictCheckFunc((INT8U *)&g_SysSts->IPSts.OwnIp.IpAddr[0]) == ERR_SUCCESS)
				{
					g_SysSts->OduSts.IpConflictCheck = TRUE;
				}
				else
				{
					g_SysSts->OduSts.IpConflictCheck = FALSE;
				}



				if (DebugCheckFunc(DEBUG_3TH_ID_INIT_SET, DEBUG_2ND_TX_ENABLE)) 
				{
					fw_dbgf( D_ERR, VT_GREEN "NO IP CONFLICT OCCURRENCE Retry/ NEXT Step[%d]\n" VT_END,*Step);
				}
			}
			
			if (DebugCheckFunc(DEBUG_3TH_ID_INIT_SET, DEBUG_2ND_TX_ENABLE)) 
			{
				fw_dbgf( D_ERR, VT_RED "IP CONFLICT Rsps Check/ NEXT Step[%d]\n" VT_END,*Step);
			}
		}
		break;

		case QRO_ID_INIT_SET_DIGBD_ID_JOINT_RCU_ID_SEND: 	
		{
			INT8U Data[7] = {0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00};
			//INT8U Retry = 0;
			
			Data[0] = HIBYTE(Aid_IDSet);
			Data[1] = LOBYTE(Aid_IDSet);
			Data[2] = 0x03;					//Length

			//Data[3] = SysSubIDOduSend.Data[0]; 
			//Data[4] = SysSubIDOduSend.Data[1]; 
			//Data[5] = SysSubIDOduSend.Data[2]; 

			Data[3] = g_SysSts->SysSubID.Data[0]; 
			Data[4] = g_SysSts->SysSubID.Data[1]; 
			Data[5] = (g_SysSts->SysSubID.Data[2] << 4) & 0xF0; 		//상위 4Bit로 RO가 저장되어 있는 ID ODU로 전송.

			ODUCommTransmitData((INT8U *)Data, 6, ControlQue, &g_OduPtr[COMM_SERIAL]); //USART1Printf("ID Send[0x%x][0x%x][0x%x]\n",Data[3],Data[4],Data[5]);

			g_SysSts->OduSts.FramIDCheckCnt = 0;

			*Step = QRO_ID_INIT_SET_DIGBD_ID_JOINT_FRAME_ID_CHECK;

			if (DebugCheckFunc(DEBUG_3TH_ID_INIT_SET, DEBUG_2ND_TX_ENABLE)) 
			{
				fw_dbgf( D_ERR, VT_RED "ODU Ctrl ID[0x%x][0x%x][0x%x]/ NEXT Step[%d]\n" VT_END ,Data[3],Data[4],Data[5],*Step);
			}
		}
		break; 	
		
		case QRO_ID_INIT_SET_DIGBD_ID_JOINT_FRAME_ID_CHECK: 	
		{
			//Frame ID 가 0인경우
			
			
			if (g_SysSts->OduSts.OduSerFirstRecvFlag || g_SysSts->OduSts.OduEthFirstRecvFlag)
			{
				if (g_SysSts->OduSts.FramIDCheckCnt++ > 25) 	//About 500mSec, EthernetTask(20ms 시)	, 응답 없음. Fail
				//if (FramIDCheckCnt++ > 100) 	//About 2Sec, EthernetTask(20ms 시)	, 응답 없음. Fail
				{
					//2016-01-18
					if (AmhsSubIDValidCheck((ST_SubIDStr *)&g_IRoSts->FpgaFrameID[DTU_SISO][0]) == TRUE)
					{
						MaskFlag = 0xFF;	
					}
					else
					{
						MaskFlag = 0xBF;	
					}
					
					//2016-01-18	if ((g_IRoSts->FpgaFrameID[DTU_SISO][0] == g_SysSts->SysSubID.Data[0]) &&	//2015-11-11	삭제(g_SysSts->SysSubID.Data[0] & 0xBF)) &&				//2015-11-11 ADD On ID 
					if ((g_IRoSts->FpgaFrameID[DTU_SISO][0] == (g_SysSts->SysSubID.Data[0] & MaskFlag)) &&
					    (g_IRoSts->FpgaFrameID[DTU_SISO][1] == g_SysSts->SysSubID.Data[1]))
					{
						*Step = QRO_ID_INIT_SET_AUTO_ID_CHECK;

						if (DebugCheckFunc(DEBUG_3TH_ID_INIT_SET, DEBUG_2ND_TX_ENABLE)) 
						{
							fw_dbgf( D_ERR, VT_GREEN "Frame ID OK[0x%x][0x%x] \n" VT_END, g_IRoSts->FpgaFrameID[DTU_SISO][0], g_IRoSts->FpgaFrameID[DTU_SISO][1]);
						}
					}
					else
					{
						if (AmhsSubIDValidCheck((ST_SubIDStr *)&g_IRoSts->FpgaFrameID[DTU_SISO][0]) == TRUE)				
						{
							g_SysSts->SysSubID.Data[0] = g_IRoSts->FpgaFrameID[DTU_SISO][0];	//2015-11-11	삭제  | 0x40;		//2014-04-10 ADD On ID 
							g_SysSts->SysSubID.Data[1] = g_IRoSts->FpgaFrameID[DTU_SISO][1];
							g_SysSts->SysSubIDOduSend.Data[0] = g_SysSts->SysSubID.Data[0];
							g_SysSts->SysSubIDOduSend.Data[1] = g_SysSts->SysSubID.Data[1];
							WriteEEprom(Bp_SysSubID + 0, g_SysSts->SysSubID.Data[0]);
							WriteEEprom(Bp_SysSubID + 1, g_SysSts->SysSubID.Data[1]);

							//if ( (SysSubID.Data[2] == 0) || ((SysSubID.Data[2] >= 1) && (SysSubID.Data[2] <= QRO_MAX)))
							if (DebugCheckFunc(DEBUG_3TH_ID_INIT_SET, DEBUG_2ND_TX_ENABLE)) 
							{
								fw_dbgf( D_ERR, VT_GREEN "Frame ID OK[0x%x][0x%x][0x%x] \n" VT_END, g_IRoSts->FpgaFrameID[DTU_SISO][0], g_IRoSts->FpgaFrameID[DTU_SISO][1], g_IRoSts->FpgaFrameID[DTU_SISO][2]);
							}
							
							//2016-02-26	if ( (g_SysSts->SysSubID.Data[2] == 0) || ((g_SysSts->SysSubID.Data[2] >= 1) && (g_SysSts->SysSubID.Data[2] < QRO_MAX)))
							if ( (g_SysSts->SysSubID.Data[2] == 0) || ((g_SysSts->SysSubID.Data[2] >= 1) && ((g_SysSts->SysSubID.Data[2]&0x0F) < QRO_MAX)))
							{
								*Step = QRO_ID_INIT_SET_AUTO_FRAME_ID_CHECK;
							}
							else 
							{
								*Step = QRO_ID_INIT_SET_DEFAULT_IP_SET;
							}
						}
						else
						{
							//Frame ID가 이상할 경우자기가 가지고 있던 값으로 Ethernet Init 하고 종료.
							SubIDToOwnIpMacInformation(&g_SysSts->SysSubID, FALSE);
							EthernetInitSet((INT8U *)&g_SysSts->IPSts.OwnIp.IpAddr[0], (INT8U *)&g_SysSts->IPSts.OwnIp.MacAddr[0]); 
							*Step = QRO_ID_INIT_SET_COMPLETE;

							if (DebugCheckFunc(DEBUG_3TH_ID_INIT_SET, DEBUG_2ND_TX_ENABLE)) 
							{
								fw_dbgf( D_ERR, VT_RED "Frame ID Error[0x%x][0x%x][0x%x] \n" VT_END, g_IRoSts->FpgaFrameID[DTU_SISO][0], g_IRoSts->FpgaFrameID[DTU_SISO][1], g_IRoSts->FpgaFrameID[DTU_SISO][2]);
							}
						}
						//*Step = QRO_ID_INIT_SET_DEFAULT_IP_SET;
					}
				}
			}
	
			if (DebugCheckFunc(DEBUG_3TH_ID_INIT_SET, DEBUG_2ND_TX_ENABLE)) 
			{
				fw_dbgf( D_ERR, VT_GREEN "ODU CTRL ID Rsps FrameID[0x%x][0x%x][0x%x]/ NEXT Step[%d]\n" VT_END, g_IRoSts->FpgaFrameID[DTU_SISO][0], g_IRoSts->FpgaFrameID[DTU_SISO][1], g_IRoSts->FpgaFrameID[DTU_SISO][2], *Step);
			}
		}
		break;
		

		case QRO_ID_INIT_SET_AUTO_ID_CHECK: 	
		{
			//2016-02-26	if ((g_SysSts->SysSubID.Data[2] == 0) || ((g_SysSts->SysSubID.Data[2] > 0) && (g_SysSts->SysSubID.Data[2] < QRO_MAX)))
			if ((g_SysSts->SysSubID.Data[2] == 0) || ((g_SysSts->SysSubID.Data[2] > 0) && ((g_SysSts->SysSubID.Data[2]&0x0F) < QRO_MAX)))
			{
				*Step = QRO_ID_INIT_SET_FRAME_RO_ID_CHECK;
			}
			else
			{
				*Step = QRO_ID_INIT_SET_AUTO_FRAME_ID_CHECK;
			}
//			if (DebugMode[0] && (DebugMode[2] == 5)) USART1Printf("자동 설정 ID Check/ 다음 Step[%d]\n",*Step);

			if (DebugCheckFunc(DEBUG_3TH_ID_INIT_SET, DEBUG_2ND_TX_ENABLE)) 
			{
				fw_dbgf( D_ERR, VT_GREEN "AUTO ID Ctrl Check/ NEXT Step[%d]\n" VT_END, g_IRoSts->FpgaFrameID[DTU_SISO][0], g_IRoSts->FpgaFrameID[DTU_SISO][1], g_IRoSts->FpgaFrameID[DTU_SISO][2],*Step);
			}
		}
		break;		

		case QRO_ID_INIT_SET_AUTO_FRAME_ID_CHECK: 	
		{
			//2016-02-26	if (((g_IRoSts->FpgaFrameID[DTU_SISO][2] >> 4) & 0x0F) == (g_IRoSts->FpgaFrameID[DTU_SISO][2] & 0x0F))
			if (((g_IRoSts->FpgaFrameID[DTU_SISO][2] >> 4) & 0x07) == (g_IRoSts->FpgaFrameID[DTU_SISO][2] & 0x07))
			{
				g_SysSts->SysSubID.Data[2] = (g_IRoSts->FpgaFrameID[DTU_SISO][2] & 0x0F);

				g_SysSts->SysSubID.Data[2] &= 0x47;						//2016-11-21	
				BitSet(g_SysSts->SysSubID.Data[2], 6);		//0x40;		//2016-11-21	
				
				g_SysSts->SysSubIDOduSend.Data[2] = g_SysSts->SysSubID.Data[2];
				WriteEEprom(Bp_SysSubID + 2, g_SysSts->SysSubID.Data[2]);
				g_SysSts->OduSts.FramIDCheckCnt = 0;

				*Step = QRO_ID_INIT_SET_DEFAULT_IP_SET;//QRO_ID_INIT_SET_DIGBD_ID_JOINT_FRAME_ID_CHECK;
			}
			else
			{
				g_IRoSts->IDStatus = ALARM;
				//2016-02-26	g_SysSts->SysSubID.Data[2] = ((g_IRoSts->FpgaFrameID[DTU_SISO][2] >> 4) & 0x0F);
				g_SysSts->SysSubID.Data[2] = ((g_IRoSts->FpgaFrameID[DTU_SISO][2] >> 4) & 0x07);

				g_SysSts->SysSubID.Data[2] &= 0x47;						//2016-11-21	
				BitSet(g_SysSts->SysSubID.Data[2], 6);		//0x40;		//2016-11-21	


				g_SysSts->SysSubIDOduSend.Data[2] = g_SysSts->SysSubID.Data[2];
				WriteEEprom(Bp_SysSubID + 2, g_SysSts->SysSubID.Data[2]);
				g_SysSts->OduSts.FramIDCheckCnt = 0;

				*Step = QRO_ID_INIT_SET_DEFAULT_IP_SET;//QRO_ID_INIT_SET_DIGBD_ID_JOINT_FRAME_ID_CHECK;
			}

			if (DebugCheckFunc(DEBUG_3TH_ID_INIT_SET, DEBUG_2ND_TX_ENABLE)) 
			{
				fw_dbgf( D_ERR, VT_GREEN "Frame ID[2]=[0x%x]Check/ NEXT Step[%d]\n" VT_END, g_IRoSts->FpgaFrameID[DTU_SISO][2],*Step);
			}
		}
		break;	

		case QRO_ID_INIT_SET_FRAME_RO_ID_CHECK: 	
		{
			//2016-02-26	if (((g_IRoSts->FpgaFrameID[DTU_SISO][2] >> 4) & 0x0F) == (g_IRoSts->FpgaFrameID[DTU_SISO][2] & 0x0F))
			if (((g_IRoSts->FpgaFrameID[DTU_SISO][2] >> 4) & 0x07) == (g_IRoSts->FpgaFrameID[DTU_SISO][2] & 0x07))
			{
				//2016-02-26	if (((g_IRoSts->FpgaFrameID[DTU_SISO][2] >> 4) & 0x0F) == g_SysSts->SysSubID.Data[2])	//case 1
				if (((g_IRoSts->FpgaFrameID[DTU_SISO][2] >> 4) & 0x07) == (g_SysSts->SysSubID.Data[2] & 0x07))	//case 1
				{
					g_IRoSts->IDStatus = NORMAL;
					*Step = QRO_ID_INIT_SET_COMPLETE;

					if (DebugCheckFunc(DEBUG_3TH_ID_INIT_SET, DEBUG_2ND_TX_ENABLE)) 
					{					
						fw_dbgf( D_ERR, VT_GREEN "ID Ctrl Ok Case 1/ NEXT Step[%d]\n" VT_END ,*Step);
						fw_dbgf( D_ERR, VT_GREEN "Sys ID[0x%X][0x%X][0x%X]\n" VT_END ,g_SysSts->SysSubID.Data[0],g_SysSts->SysSubID.Data[1],g_SysSts->SysSubID.Data[2]);
					}
				}
				else		//case 2
				{
					g_IRoSts->IDStatus = ALARM;
					*Step = QRO_ID_INIT_SET_COMPLETE;
					if (DebugCheckFunc(DEBUG_3TH_ID_INIT_SET, DEBUG_2ND_TX_ENABLE)) 
					{					
						fw_dbgf( D_ERR, VT_GREEN "Error Case 2/ NEXT Step[%d]\n" VT_END ,*Step);
					}
				}
			}
			else
			{
				//2016-02-26	if (((g_IRoSts->FpgaFrameID[DTU_SISO][2] >> 4) & 0x0F) == g_SysSts->SysSubID.Data[2])	//case 3
				if (((g_IRoSts->FpgaFrameID[DTU_SISO][2] >> 4) & 0x07) == (g_SysSts->SysSubID.Data[2]&0x07))	//case 3
				{
					g_IRoSts->IDStatus = ALARM;
					*Step = QRO_ID_INIT_SET_COMPLETE;
					if (DebugCheckFunc(DEBUG_3TH_ID_INIT_SET, DEBUG_2ND_TX_ENABLE)) 
					{					
						fw_dbgf( D_ERR, VT_GREEN "Error Case 3/ NEXT Step[%d]\n" VT_END ,*Step);
					}					
				}
				else		//case 4
				{
					g_IRoSts->IDStatus = ALARM;
					*Step = QRO_ID_INIT_SET_COMPLETE;
					if (DebugCheckFunc(DEBUG_3TH_ID_INIT_SET, DEBUG_2ND_TX_ENABLE)) 
					{					
						fw_dbgf( D_ERR, VT_GREEN "Error Case 4/ NEXT Step[%d]\n" VT_END ,*Step);
					}					
				}
			}
			//if (DebugMode[0] && (DebugMode[2] == 5)) USART1Printf("Frame ID[2] 체크 Error/ 다음 Step[%d]\n",*Step);
		}
		break;		

		case QRO_ID_INIT_SET_COMPLETE: 	
		{
//			INT8U i;
//			for ( i = 0; i < UP_NODE_MAX; i++) EthCommLinkFailRst(i);



			
			//2016-08-18if (AmhsSubIDValidCheck((ST_SubIDStr *)&g_IRoSts->FpgaFrameID[DTU_SISO][0]) == TRUE)		//2016-01-18
			{
				g_SysSts->SysSubID.Data[2] &= 0x47;						//2016-11-21	
				BitSet(g_SysSts->SysSubID.Data[2], 6);		//0x40;		//2016-11-21	
				
				//2016-11-21	g_SysSts->SysSubID.Data[2] |= 0x40;		//2015-11-13
			}

			if (DebugCheckFunc(DEBUG_3TH_ID_INIT_SET, DEBUG_2ND_TX_ENABLE)) 
			{
				fw_dbgf( D_ERR, VT_GREEN "ID OK[0x%x][0x%x][0x%x] \n" VT_END, g_SysSts->SysSubID.Data[0], g_SysSts->SysSubID.Data[1], g_SysSts->SysSubID.Data[2]);
			}

			memcpy((INT8U *)&g_IRoSts->iTreeSts.GuiNodeID, (INT8U *)&g_SysSts->SysSubID, 3);
			//memcpy((INT8U *)&g_IRoSts->AddOnTreeSts.GuiNodeID, (INT8U *)&g_SysSts->SysSubID, 3);
			System_Init(FALSE);
//2015-11-10				if (SubIDToUpperNodeIpInformation(&g_SysSts->SysSubID) != FALSE)
//2015-11-10				{
//2015-11-10					//자기(RO) 바로위 상위 Node IP 갱신.
//2015-11-10				}
			//SubIDToOwnIpMacInformation(&SysSubID);
			SubIDToOwnIpMacInformation(&g_SysSts->SysSubID , TRUE);
			//EthernetInitSet(ETH0_CHANNEL, Sn_MR_UDP, TRUE, FALSE, IPSts->OwnIp.IpAddr, IPSts->OwnIp.MacAddr); 
			g_SysSts->VfdSts.FirstPrintf = 0;	//VFD 초기화
			g_SysSts->OduSts.ODUEthCommLinkFailCnt = 0;
/*
			//Test
			IPSts->OwnIp.IpAddr[0] = 192;
			IPSts->OwnIp.IpAddr[1] = 168;
			IPSts->OwnIp.IpAddr[2] = 127;
			IPSts->OwnIp.IpAddr[3] = 1;
			
			EthernetInitSet(ETH0_CHANNEL, Sn_MR_UDP, TRUE, FALSE, IPSts->OwnIp.IpAddr, IPSts->OwnIp.MacAddr); 
*/			
			g_SysSts->AliveSendFlag = TRUE;
			
//2014-05-27			WriteEEprom(ResetCaseBp, UserReset);
			*Step = QRO_ID_INIT_SET_END;

			if (DebugCheckFunc(DEBUG_3TH_ID_INIT_SET, DEBUG_2ND_TX_ENABLE)) 
			{
				fw_dbgf( D_ERR, VT_GREEN "ID Ctrl END / NEXT Step[%d]\n" VT_END ,*Step);
			}

			//fw_dbgf( D_ERR, VT_RED "APP Exit 0\n" VT_END);
			//exit(0);

			//Test 
			g_SysSts->Debug[0] = RESET;
			g_SysSts->Debug[1] = RESET;
			g_SysSts->Debug[2] = RESET;
		}
		break;		

		case QRO_ID_INIT_SET_END:	
		{
			memset((INT8U *)&g_SysSts->OduSts.IpConflictCheckIP[0], 0x00, 4);
		}
		break;	
	}

	return FALSE;
}


INT8U QRO_ID_SET(INT8U *Step)
{
	INT8U RoCascadeID = 0;
	INT8U i = 0;
	NODE_PACKET_TYPE NullData = 0;
	NODE_PACKET_TYPE BackupNodePacket = 0;

	switch(*Step)
	{ 
		case QRO_ID_SET_START:
			if ((g_SysSts->SysSubIDGuiSet.Data[0] == 0xFF) && 
				(g_SysSts->SysSubIDGuiSet.Data[1] == 0xFF) && 
				(g_SysSts->SysSubIDGuiSet.Data[2] == 0xFF)) //자동 설정 명령.
			{
				*Step = QRO_ID_SET_FRAMEID_CHECK;
				//if (DebugMode[0] && (DebugMode[2] == 5)) 
				fw_dbgf( D_ERR, VT_YELLOW "AUTO : Auto Ctrl Set/ Next Step[%d]\n" VT_END, *Step);
			}
			else	//Manual 설정 명령. //SUB ID 2만 설정 가능.
			{
				g_SysSts->SysSubIDGuiSet.Data[0] = g_SysSts->SysSubID.Data[0];
				g_SysSts->SysSubIDGuiSet.Data[1] = g_SysSts->SysSubID.Data[1];

				if (SubIDToIpInformation((ST_SubIDStr *)&g_SysSts->SysSubIDGuiSet.Data[0], (INT8U *)&g_SysSts->OduSts.IpConflictCheckIP[0], COMM_SERIAL, &NullData) != OWN_QRO_RET)
				{
					g_SysSts->OduSts.IpConflictCheck = FALSE;
					g_SysSts->OduSts.IpConflictCheckCnt = 0;
					
					if (IpConflictCheckFunc((INT8U *)&g_SysSts->IPSts.OwnIp.IpAddr[0]) == ERR_SUCCESS)
					{
						g_SysSts->OduSts.IpConflictCheck = TRUE;
					}
					else
					{
						g_SysSts->OduSts.IpConflictCheck = FALSE;
					}



					*Step = QRO_ID_SET_IP_CONFLICT_CHECK;

					//if (DebugMode[0] && (DebugMode[2] == 5))
					//{
						fw_dbgf( D_ERR, VT_YELLOW "AUTO : Manual Ctrl Set[0x%x][0x%x][0x%x]/ Next Step[%d]\n" VT_END, g_SysSts->SysSubIDGuiSet.Data[0],g_SysSts->SysSubIDGuiSet.Data[1],g_SysSts->SysSubIDGuiSet.Data[2],*Step);
						fw_dbgf( D_ERR, VT_YELLOW "IP RQST[%d][%d][%d][%d]\n" VT_END, g_SysSts->OduSts.IpConflictCheckIP[0],g_SysSts->OduSts.IpConflictCheckIP[1], g_SysSts->OduSts.IpConflictCheckIP[2], g_SysSts->OduSts.IpConflictCheckIP[3]);
					//}
				}
				else *Step = QRO_ID_SET_OWN_SAME_FAIL;
			}

			//USART1Printf("QRO_ID_SET_START\n");
		break;

		case QRO_ID_SET_FRAMEID_CHECK:
		{
			if (g_SysSts->OduSts.OduSerFirstRecvFlag || g_SysSts->OduSts.OduEthFirstRecvFlag)
			{
				if (AmhsSubIDValidCheck((ST_SubIDStr *)&g_IRoSts->FpgaFrameID[DTU_SISO][0]) == TRUE)				
				{
					g_SysSts->AutoSysSubID.Data[0] =  g_IRoSts->FpgaFrameID[DTU_SISO][0];		//2015-11-11 삭제	 | 0x40;		//2014-04-10 ADD On ID ;
					g_SysSts->AutoSysSubID.Data[1] =  g_IRoSts->FpgaFrameID[DTU_SISO][1];
					//2016-02-26 g_SysSts->AutoSysSubID.Data[2] = (g_IRoSts->FpgaFrameID[DTU_SISO][2] & 0x0F);
					g_SysSts->AutoSysSubID.Data[2] = (g_IRoSts->FpgaFrameID[DTU_SISO][2] & 0x07);

					if (SubIDToIpInformation((ST_SubIDStr *)&g_SysSts->AutoSysSubID.Data[0], (INT8U *)&g_SysSts->OduSts.IpConflictCheckIP[0], COMM_SERIAL, &NullData) != OWN_QRO_RET)
					{
						//IP 충돌 체크 전송.
						g_SysSts->OduSts.IpConflictCheck = FALSE;	//IP 충돌 체크	Flag 초기화 
						g_SysSts->OduSts.IpConflictCheckCnt = 0; 	//IP 충돌 체크	Cnt 초기화 
			


						if (IpConflictCheckFunc((INT8U *)&g_SysSts->IPSts.OwnIp.IpAddr[0]) == ERR_SUCCESS)
						{
							g_SysSts->OduSts.IpConflictCheck = TRUE;
						}
						else
						{
							g_SysSts->OduSts.IpConflictCheck = FALSE;
						}


						
						//if (DebugMode[0] && (DebugMode[2] == 5))
						{
							fw_dbgf( D_ERR, VT_YELLOW "AUTO : IP Conflict Sts Send[0x%x][0x%x][0x%x]/ next Step[%d]\n" VT_END,g_SysSts->AutoSysSubID.Data[0],g_SysSts->AutoSysSubID.Data[1],g_SysSts->AutoSysSubID.Data[2],*Step);
							fw_dbgf( D_ERR, VT_YELLOW "IP RQST[%d][%d][%d][%d]\n" VT_END,g_SysSts->OduSts.IpConflictCheckIP[0],g_SysSts->OduSts.IpConflictCheckIP[1],g_SysSts->OduSts.IpConflictCheckIP[2],g_SysSts->OduSts.IpConflictCheckIP[3]);
						}
						*Step = QRO_ID_SET_IP_CONFLICT_CHECK;
					}
					
					else *Step = QRO_ID_SET_OWN_SAME_FAIL;
					
/*			
					SysSubIDOduSend.Data[0] = SysSubID.Data[0];
					SysSubIDOduSend.Data[1] = SysSubID.Data[1];
					SysSubIDOduSend.Data[2] = SysSubID.Data[2];
					WriteEEprom(Bp_SysSubID + 0, SysSubID.Data[0]);
					WriteEEprom(Bp_SysSubID + 1, SysSubID.Data[1]);
*/
					//*Step = QRO_ID_INIT_SET_DEFAULT_IP_SET;
				}

				
				else *Step = QRO_ID_SET_FRAMEID_FAIL;
			}
			//if (DebugMode[0] && (DebugMode[2] == 5)) 
			fw_dbgf( D_ERR, VT_YELLOW "AUTO : FRAMID CHECK [0x%x][0x%x][0x%x]/ Next Step[%d]\n" VT_END,g_IRoSts->FpgaFrameID[DTU_SISO][0],g_IRoSts->FpgaFrameID[DTU_SISO][1],g_IRoSts->FpgaFrameID[DTU_SISO][2],*Step);
		}
		break;



		case QRO_ID_SET_IP_CONFLICT_CHECK:		//자신 IP로 응답이 있는지 체크
		{
			if (g_SysSts->OduSts.IpConflictCheck == TRUE) //IP 충돌
			{
				//중복 ID Alarm ??????????????????????


				//V1.6.00 2013-04-18, IDSerDirection 오류 삭제	if (IDSerDirection == WrcsSer)


				//BackupNodePacket = SetDirection(DIRECTION_DOWNLOAD, NullData, TRUE);
				BackupNodePacket = SetDirection(DIRECTION_ID, NullData, TRUE);
				
				RoCascadeID = OwnIpROCascadeIDReturnFunc(g_SysSts->IPSts.OwnIp.IpAddr[3]);
				
				for ( i = 0; i < 4; i++) g_AddOnRcu[RoCascadeID].ip[i] = g_SysSts->SetDirect_IDIp[i];
				
				GenBodyFrame(0xFF, 0xFF, 0xFF, NULL, 0x00, StatusQue, &g_AddOnRcu[RoCascadeID], 0, NP_ADDON_RCU);
				WRCS_ProDataAckTx(&g_AddOnRcu[RoCascadeID]);	

				if (BackupNodePacket == NP_SERIAL_GUI)	//1. RO PC에서 요청한 응답
				{
					for ( i = 0; i < 4; i++) g_AddOnRcu[RoCascadeID].ip[i] = 0x00;
				}		
				else //if (IDSetDirection(NULL) == WrcsSer)	//3. 상위에서 요청한 Data 인지.
				{
					for ( i = 0; i < 4; i++) g_AddOnRcu[RoCascadeID].ip[i] = g_SysSts->SetDirect_IDIp[i];
				}
				
				GenRepAidIRoSts(AID_TYPE_ALL, BackupNodePacket, g_SysSts->SysSubID.Data[0], g_SysSts->SysSubID.Data[1], g_SysSts->SysSubID.Data[2], ControlQue, 
									(INT8U *)&g_AddOnRcu[RoCascadeID].WRCSSend.BodyFrame[0].SubData[0], &g_AddOnRcu[RoCascadeID]);

				//g_IRoSts->IDStatus = ALARM;
				
				*Step = QRO_ID_SET_END;
				//if (DebugMode[0] && (DebugMode[2] == 5)) 
				fw_dbgf( D_ERR, VT_YELLOW "AUTO : IP IpConflict / Next Step[%d]\n" VT_END,*Step);
			}

			if (g_SysSts->OduSts.IpConflictCheckCnt++ > 50) 	//About 1Sec, EthernetTask(20ms 시)	, 응답 없음.//IP 충돌없음
			{
				// 실제 응답이 없는 건지,  못 받아서 없는 건지 ?????????????????????

				//GenRepAidQMROSts(AID_TYPE_ALL, NULL, SysSubID.Data[0], SysSubID.Data[1], SysSubID.Data[2], ControlQue,(INT8U *)IDSerDirection->WRCSSend->BodyFrame[0]->SubData, QMROSts, IDSetDirection(NULL));//
				g_SysSts->OduSts.IpConflictCheckCnt = 0;
				if ((g_SysSts->SysSubIDGuiSet.Data[0] == 0xFF) && 
					(g_SysSts->SysSubIDGuiSet.Data[1] == 0xFF) && 
					(g_SysSts->SysSubIDGuiSet.Data[2] == 0xFF)) //자동 설정 명령.
				{
					*Step = QRO_ID_SET_AUTO_NEW_IP_SET;
				}
				else
				{
					*Step = QRO_ID_SET_NEW_IP_SET;
				}				
				//if (DebugMode[0] && (DebugMode[2] == 5)) USART1Printf(
				fw_dbgf( D_ERR, VT_YELLOW "AUTO : IP IpConflict No Rsps/ Next Step[%d]\n",*Step);
			}
			else if (g_SysSts->OduSts.IpConflictCheckCnt == 30)
			{
			
				if (IpConflictCheckFunc((INT8U *)&g_SysSts->IPSts.OwnIp.IpAddr[0]) == ERR_SUCCESS)
				{
					g_SysSts->OduSts.IpConflictCheck = TRUE;
				}
				else
				{
					g_SysSts->OduSts.IpConflictCheck = FALSE;
				}


				//if (DebugMode[0] && (DebugMode[2] == 5)) USART1Printf(
				fw_dbgf( D_ERR, VT_YELLOW "AUTO : IP IpConflict Retry Send/ Next Step[%d]\n" VT_END,*Step);
			}
			
			//if (DebugMode[0] && (DebugMode[2] == 5))
			fw_dbgf( D_ERR, VT_YELLOW "AUTO : IP IpConflict Rsps Wait/ Next Step[%d]\n" VT_END,*Step);
		}
		break;

		case QRO_ID_SET_AUTO_NEW_IP_SET: 	
		{
			WriteEEprom(Bp_SysSubID + 0, g_SysSts->AutoSysSubID.Data[0]);
			WriteEEprom(Bp_SysSubID + 1, g_SysSts->AutoSysSubID.Data[1]);
			WriteEEprom(Bp_SysSubID + 2, g_SysSts->AutoSysSubID.Data[2]);
			
			g_SysSts->SysSubID.Data[0] = g_SysSts->AutoSysSubID.Data[0];
			g_SysSts->SysSubID.Data[1] = g_SysSts->AutoSysSubID.Data[1];
			g_SysSts->SysSubID.Data[2] = g_SysSts->AutoSysSubID.Data[2];

			g_SysSts->SysSubID.Data[2] &= 0x47;						//2016-11-21	
			BitSet(g_SysSts->SysSubID.Data[2], 6);		//0x40;		//2016-11-21	


			SubIDToOwnIpMacInformation(&g_SysSts->SysSubID, FALSE);
			
			EthernetInitSet((INT8U *)&g_SysSts->IPSts.OwnIp.IpAddr[0], (INT8U *)&g_SysSts->IPSts.OwnIp.MacAddr[0]); 
			
			*Step = QRO_ID_SET_OK_RSPS;
			//if (DebugMode[0] && (DebugMode[2] == 5)) 
			fw_dbgf( D_ERR, VT_YELLOW "AUTO : Auto ID Save / Next Step[%d]\n" VT_END,*Step);
		}
		break;	

		case QRO_ID_SET_NEW_IP_SET: 	
		{
			//2016-02-26	if (((g_IRoSts->FpgaFrameID[DTU_SISO][2] >> 4) & 0x0F) == (g_IRoSts->FpgaFrameID[DTU_SISO][2] & 0x0F))
			if (((g_IRoSts->FpgaFrameID[DTU_SISO][2] >> 4) & 0x07) == (g_IRoSts->FpgaFrameID[DTU_SISO][2] & 0x07))
			{
				//2016-02-26	if (((g_IRoSts->FpgaFrameID[DTU_SISO][2] >> 4) & 0x0F) == g_SysSts->SysSubIDGuiSet.Data[2])	//case 1
				if (((g_IRoSts->FpgaFrameID[DTU_SISO][2] >> 4) & 0x07) == (g_SysSts->SysSubIDGuiSet.Data[2]&0x07))	//case 1
				{	
					g_IRoSts->IDStatus = NORMAL;
					//WriteEEprom(Bp_SysSubID + 2, SysSubIDGuiSet.Data[2]);
					*Step = QRO_ID_SET_OK_RSPS;
					//if (DebugMode[0] && (DebugMode[2] == 5)) 
					fw_dbgf( D_ERR, VT_YELLOW "AUTO : Case 1 / Next Step[%d]\n" VT_END,*Step);
				}
				else	//case 2
				{
					g_IRoSts->IDStatus = ALARM;
					//WriteEEprom(Bp_SysSubID + 2, SysSubIDGuiSet.Data[2]);
					*Step = QRO_ID_SET_OK_RSPS;
					//if (DebugMode[0] && (DebugMode[2] == 5))
					fw_dbgf( D_ERR, VT_YELLOW "AUTO : Case 2 / Next Step[%d]\n" VT_END,*Step);
				}
			}
			else
			{
				//2016-02-26	if (((g_IRoSts->FpgaFrameID[DTU_SISO][2] >> 4) & 0x0F) == g_SysSts->SysSubIDGuiSet.Data[2])	//case 3
				if (((g_IRoSts->FpgaFrameID[DTU_SISO][2] >> 4) & 0x07) == (g_SysSts->SysSubIDGuiSet.Data[2]&0x07))	//case 3
				{
					g_IRoSts->IDStatus = ALARM;
					//WriteEEprom(Bp_SysSubID + 2, SysSubIDGuiSet.Data[2]);
					*Step = QRO_ID_SET_OK_RSPS;
					//if (DebugMode[0] && (DebugMode[2] == 5)) 
					fw_dbgf( D_ERR, VT_YELLOW "AUTO : Case 3 / Next Step[%d]\n" VT_END,*Step);
				}
				else		//case 4
				{
					g_IRoSts->IDStatus = ALARM;
					//WriteEEprom(Bp_SysSubID + 2, SysSubIDGuiSet.Data[2]);
					*Step = QRO_ID_SET_OK_RSPS;
					//if (DebugMode[0] && (DebugMode[2] == 5)) 
					fw_dbgf( D_ERR, VT_YELLOW "AUTO : Case 4 / Next Step[%d]\n" VT_END,*Step);
				}
			}

			g_SysSts->SysSubIDGuiSet.Data[2] &= 0x47;						//2016-11-21	
			BitSet(g_SysSts->SysSubIDGuiSet.Data[2], 6);		//0x40;		//2016-11-21	

			
			WriteEEprom(Bp_SysSubID + 2, g_SysSts->SysSubIDGuiSet.Data[2]);
			g_SysSts->SysSubID.Data[2] = g_SysSts->SysSubIDGuiSet.Data[2];
			//if (DebugMode[0] && (DebugMode[2] == 5)) 
			fw_dbgf( D_ERR, VT_YELLOW "AUTO : Manual ID save[0x%x] / Next Step[%d]\n" VT_END, g_SysSts->SysSubIDGuiSet.Data[2], *Step);
		}
		break;	

		case QRO_ID_SET_OK_RSPS: 	
		{
			//WriteEEprom(Bp_SysSubID + 3, SysSubID.Data[2]);

#if 0		//2012-09-11

			if (IDSetDirection(NULL) == WrcsSer)
			{
				//OSTimeDly(2000);
				udpSetAddr_BoardComm((INT8U*)&IDSerDirection->ReturnIP[0], ETH_GROUP_PORT);
				GenRepAidQMROSts(AID_TYPE_ALL, NULL, SysSubID.Data[0], SysSubID.Data[1], SysSubID.Data[2], ControlQue,(INT8U *)&WrcsSer->WRCSSend->BodyFrame[0].SubData, QMROSts, WrcsSer);//
			}
			else GenRepAidQMROSts(AID_TYPE_ALL, NULL, SysSubID.Data[0], SysSubID.Data[1], SysSubID.Data[2], ControlQue,(INT8U *)&PcSer->WRCSSend->BodyFrame[0].SubData, QMROSts, PcSer);//
			//GenRepAidQMROSts(AID_TYPE_ALL, NULL, SysSubID.Data[0], SysSubID.Data[1], SysSubID.Data[2], ControlQue,(INT8U *)&IDSerDirection->WRCSSend->BodyFrame[0].SubData, QMROSts, IDSetDirection(NULL));//
			//GenRepAidQMROSts(AID_TYPE_ALL, NULL, SysSubID.Data[0], SysSubID.Data[1], SysSubID.Data[2], ControlQue,(INT8U *)&IDSerDirection->WRCSSend->BodyFrame[0].SubData, QMROSts, IDSetDirection(NULL));//
			
			//2012-09-11 IDCtrlRspsFlag = FALSE;
#endif
			*Step = QRO_ID_SET_RCU_RESET;
			//if (DebugMode[0] && (DebugMode[2] == 5))
			{
				fw_dbgf( D_ERR, VT_YELLOW "AUTO : Control Rsps / Next Step[%d]\n" VT_END,*Step);
				//if (IDSetDirection(NULL) == WrcsSer)
				//{
				//	USART1Printf("IP RQST[%d][%d][%d][%d]\n",IDSerDirection->ReturnIP[0],IDSerDirection->ReturnIP[1],IDSerDirection->ReturnIP[2],IDSerDirection->ReturnIP[3]);
				//}
			}
		}
		break;	
			
        case QRO_ID_SET_RCU_RESET:
			WriteEEprom(ResetCaseBp, UserReset);
			//if (DebugMode[0] && (DebugMode[2] == 5)) 
			fw_dbgf( D_ERR, VT_YELLOW "AUTO : CPU RESET/ Next Step[%d]\n" VT_END,*Step);
			//2013-04-20 RCU Reset시 ODU Reset 삭제.OduReset();

#if 0
			g_SysSts->AliveSendFlag = FALSE;
			g_SysSts->IOCheckFlag = FALSE;
			
			WriteEEprom(ResetCaseBp, UserReset);
			
			sys_sleep(1000);
			
#endif
			CpuResetBuffSet(UserReset);
			command( COMMAND_REBOOT_CONTROL, NULL );
			
		break;

		case QRO_ID_SET_FRAMEID_FAIL:	
		case QRO_ID_SET_OWN_SAME_FAIL:	

#if 0	//2012-09-11		
			//2012-09-11 IDCtrlRspsFlag = FALSE;
			if (IDSetDirection(NULL) == WrcsSer)
			{
				//OSTimeDly(2000);
				udpSetAddr_BoardComm((INT8U*)&IDSerDirection->ReturnIP[0], ETH_GROUP_PORT);
				GenRepAidQMROSts(AID_TYPE_ALL, NULL, SysSubID.Data[0], SysSubID.Data[1], SysSubID.Data[2], ControlQue,(INT8U *)&WrcsSer->WRCSSend->BodyFrame[0].SubData, QMROSts, WrcsSer);//
			}
			else GenRepAidQMROSts(AID_TYPE_ALL, NULL, SysSubID.Data[0], SysSubID.Data[1], SysSubID.Data[2], ControlQue,(INT8U *)&PcSer->WRCSSend->BodyFrame[0].SubData, QMROSts, PcSer);//
			//2012-09-11 IDCtrlRspsFlag = FALSE
#endif			
			*Step = QRO_ID_SET_END;
		break;

		


		case QRO_ID_SET_END: 	
			*Step = QRO_ID_SET_NOT_USE;

			memset((INT8U *)&g_SysSts->OduSts.IpConflictCheckIP[0], 0x00, 4);
			//USART1Printf("QRO_ID_SET_END\n");
		break;			
	}

	return FALSE;
}
  

INT8U QRO_AUTO_ID_SET(INT8U *Step)
{
//	INT8U RoCascadeID = 0;
//	INT8U i = 0;
	NODE_PACKET_TYPE NullData = 0;
//	INT8U RoIdInx = 0;
	INT8U ReCheckFlag = FALSE;
//2016-11-21	NODE_PACKET_TYPE BackupNodePacket = 0;

	switch(*Step)
	{ 
		case QRO_AUTO_ID_SET_START:
			if ((g_SysSts->SysSubIDGuiSet.Data[0] == 0xFF) && 
				(g_SysSts->SysSubIDGuiSet.Data[1] == 0xFF) && 
				(g_SysSts->SysSubIDGuiSet.Data[2] == 0xFF)) //자동 설정 명령.
			{
				*Step = QRO_AUTO_ID_SET_FRAMEID_CHECK;
				g_IRoSts->IDStatus = NORMAL;

				g_SysSts->AutoSysSubID.Data[0] =  g_SysSts->SysSubID.Data[0];		//g_IRoSts->FpgaFrameID[DTU_SISO][0];		
				g_SysSts->AutoSysSubID.Data[1] =  g_SysSts->SysSubID.Data[1];		//g_IRoSts->FpgaFrameID[DTU_SISO][1];
				g_SysSts->AutoSysSubID.Data[2] =  g_SysSts->SysSubID.Data[2];		//(g_IRoSts->FpgaFrameID[DTU_SISO][2] & 0x07);
				g_SysSts->AutoSysSubID.Data[2] &= 0x47;						//2016-11-21	
				BitSet(g_SysSts->AutoSysSubID.Data[2], 6);					//2016-11-21	

				g_SysSts->OduSts.RoIdInx = 0;
				g_SysSts->OldSysSubID.Data[0] =  g_SysSts->AutoSysSubID.Data[0];		//g_IRoSts->FpgaFrameID[DTU_SISO][0];		
				g_SysSts->OldSysSubID.Data[1] =  g_SysSts->AutoSysSubID.Data[1];		//g_IRoSts->FpgaFrameID[DTU_SISO][1];
				g_SysSts->OldSysSubID.Data[2] =  g_SysSts->AutoSysSubID.Data[2];		//(g_IRoSts->FpgaFrameID[DTU_SISO][2] & 0x07);

				fw_dbgf( D_ERR, VT_GREEN "SIM AUTO : START ID[0x%x,0x%x,0x%x] O[0x%x][0x%x][0x%x] RoIdInx[%d]/ Next Step[%d]\n" VT_END, 
					g_SysSts->AutoSysSubID.Data[0],g_SysSts->AutoSysSubID.Data[1],g_SysSts->AutoSysSubID.Data[2],
					g_SysSts->OldSysSubID.Data[0],g_SysSts->OldSysSubID.Data[1],g_SysSts->OldSysSubID.Data[2], g_SysSts->OduSts.RoIdInx, *Step);
			}
		break;

		case QRO_AUTO_ID_SET_FRAMEID_CHECK:
		{
			if (g_SysSts->OduSts.OduSerFirstRecvFlag || g_SysSts->OduSts.OduEthFirstRecvFlag)
			{
				if (SubIDToIpInformation((ST_SubIDStr *)&g_SysSts->AutoSysSubID.Data[0], (INT8U *)&g_SysSts->OduSts.IpConflictCheckIP[0], COMM_SERIAL, &NullData) != OWN_QRO_RET)
				{
					//ID check
				
					//IP 충돌 체크 전송.
					g_SysSts->OduSts.IpConflictCheck = FALSE;	//IP 충돌 체크	Flag 초기화 
					g_SysSts->OduSts.IpConflictCheckCnt = 0; 	//IP 충돌 체크	Cnt 초기화 
		

					if(memcmp((char *)&g_SysSts->OduSts.IpConflictCheckIP[0], (char *)&g_IRoSts->RcuIP[0], 4) != 0)	//0이면 같은 값.
					{
						if (IpConflictCheckFunc((INT8U *)&g_SysSts->OduSts.IpConflictCheckIP[0]) == ERR_SUCCESS)
						{
							g_SysSts->OduSts.IpConflictCheck = TRUE;
							g_SysSts->OduSts.QroAutoIdSetErrorFlag = TRUE;
						}
						else
						{
							g_SysSts->OduSts.IpConflictCheck = FALSE;
							g_SysSts->OduSts.QroAutoIdSetErrorFlag = FALSE;
						}
					}
					else
					{
						g_SysSts->OduSts.IpConflictCheck = FALSE;
						g_SysSts->OduSts.QroAutoIdSetErrorFlag = FALSE;
					}						

					*Step = QRO_AUTO_ID_SET_IP_CONFLICT_CHECK;
					
					fw_dbgf( D_ERR, VT_YELLOW "SIM AUTO : IP Conflict Sts Send[0x%x][0x%x][0x%x],IP RQST[%d][%d][%d][%d] [%d], / next Step[%d]\n" VT_END,
						g_SysSts->AutoSysSubID.Data[0],g_SysSts->AutoSysSubID.Data[1],g_SysSts->AutoSysSubID.Data[2],
						g_SysSts->OduSts.IpConflictCheckIP[0],g_SysSts->OduSts.IpConflictCheckIP[1],
						g_SysSts->OduSts.IpConflictCheckIP[2],g_SysSts->OduSts.IpConflictCheckIP[3],g_SysSts->OduSts.QroAutoIdSetErrorFlag, *Step);
				}
				else
				{
					//마지막 Install ID Check
					// 현재 ID 앞에 UNINSTALL Check
					for ( ;  g_SysSts->OduSts.RoIdInx < (g_SysSts->AutoSysSubID.Data[2] & 0x07);  g_SysSts->OduSts.RoIdInx++)
					{	
						if (SimTreeOwnUnUseCheck(g_SysSts->OduSts.RoIdInx) == _UNUSE) 
						{
							g_SysSts->AutoSysSubID.Data[2] = g_SysSts->OduSts.RoIdInx;
							g_SysSts->AutoSysSubID.Data[2] &= 0x47;						//2016-11-21	
							BitSet(g_SysSts->AutoSysSubID.Data[2], 6);					//2016-11-21	
							
							ReCheckFlag = TRUE; 
							break;
						}
					}

					if (ReCheckFlag == FALSE) *Step = QRO_AUTO_ID_SET_OWN_SAME_END;
				}
			}

			fw_dbgf( D_ERR, VT_YELLOW "SIM AUTO : QRO_AUTO_ID_SET_FRAMEID_CHECK [0x%x][0x%x][0x%x] RoIdInx[%d]/ Next Step[%d]\n" VT_END,
				g_SysSts->AutoSysSubID.Data[0],g_SysSts->AutoSysSubID.Data[1],g_SysSts->AutoSysSubID.Data[2],g_SysSts->OduSts.RoIdInx, *Step);
		}
		break;

		case QRO_AUTO_ID_SET_IP_CONFLICT_CHECK:		//자신 IP로 응답이 있는지 체크
		{
			if ((g_SysSts->OduSts.IpConflictCheck == TRUE) || (g_SysSts->OduSts.QroAutoIdSetErrorFlag  == TRUE)) //IP 충돌
			{
#ifdef NEVER
				RoCascadeID = OwnIpROCascadeIDReturnFunc(g_SysSts->IPSts.OwnIp.IpAddr[3]);
				
				for ( i = 0; i < 4; i++) g_AddOnRcu[RoCascadeID].ip[i] = g_SysSts->SetDirect_IDIp[i];
				
				GenBodyFrame(0xFF, 0xFF, 0xFF, NULL, 0x00, StatusQue, &g_AddOnRcu[RoCascadeID], 0, NP_ADDON_RCU);
				WRCS_ProDataAckTx(&g_AddOnRcu[RoCascadeID]);	
#endif /* NEVER */


				g_IRoSts->IDStatus = ALARM;
				
				*Step = QRO_AUTO_ID_SET_IP_CONFLICT_NEXT_ID_CHECK;	//QRO_AUTO_ID_SET_END;
				//if (DebugMode[0] && (DebugMode[2] == 5)) 
				fw_dbgf( D_ERR, VT_MAGENTA "SIM AUTO : IP IpConflict / Next Step[%d]\n" VT_END,*Step);
			}

			if (g_SysSts->OduSts.IpConflictCheckCnt++ > 50) 	//About 1Sec, EthernetTask(20ms 시)	, 응답 없음.//IP 충돌없음
			{
				// 실제 응답이 없는 건지,  못 받아서 없는 건지 ?????????????????????

				g_SysSts->OduSts.IpConflictCheckCnt = 0;
				//if ((g_SysSts->SysSubIDGuiSet.Data[0] == 0xFF) && 
				//	(g_SysSts->SysSubIDGuiSet.Data[1] == 0xFF) && 
				//	(g_SysSts->SysSubIDGuiSet.Data[2] == 0xFF)) //자동 설정 명령.
				//{
					*Step = QRO_AUTO_ID_SET_AUTO_NEW_IP_SET;
				//}
				//else
				//{
				//	*Step = QRO_AUTO_ID_SET_NEW_IP_SET;
				//}				
				fw_dbgf( D_ERR, VT_YELLOW "SIM AUTO : IP IpConflict No Rsps/ Next Step[%d]\n",*Step);
			}
			else if (g_SysSts->OduSts.IpConflictCheckCnt == 30)		// 1번 더 체크  한 IP마다 2번 PING
			{
				SubIDToIpInformation((ST_SubIDStr *)&g_SysSts->AutoSysSubID.Data[0], (INT8U *)&g_SysSts->OduSts.IpConflictCheckIP[0], COMM_SERIAL, &NullData);
			
				if(memcmp((char *)&g_SysSts->OduSts.IpConflictCheckIP[0], (char *)&g_IRoSts->RcuIP[0], 4) != 0)	//0이면 같은 값.
				{
					if (IpConflictCheckFunc((INT8U *)&g_SysSts->OduSts.IpConflictCheckIP[0]) == ERR_SUCCESS)
					{
						g_SysSts->OduSts.IpConflictCheck = TRUE;
						g_SysSts->OduSts.QroAutoIdSetErrorFlag = TRUE;
					}
					else
					{
						g_SysSts->OduSts.IpConflictCheck = FALSE;
						g_SysSts->OduSts.QroAutoIdSetErrorFlag = FALSE;
					}
				}
				else
				{
					g_SysSts->OduSts.IpConflictCheck = FALSE;
					g_SysSts->OduSts.QroAutoIdSetErrorFlag = FALSE;
				}

				//if (DebugMode[0] && (DebugMode[2] == 5)) USART1Printf(
				fw_dbgf( D_ERR, VT_RED "SIM AUTO : IP IpConflict Retry Send QroAutoIdSetErrorFlag[%d,%d]/ Next Step[%d]\n" VT_END,
						g_SysSts->OduSts.IpConflictCheck, g_SysSts->OduSts.QroAutoIdSetErrorFlag, *Step);
			}
			
			//if (DebugMode[0] && (DebugMode[2] == 5))
			fw_dbgf( D_ERR, VT_YELLOW "SIM AUTO : IP IpConflict Rsps Wait/ Next Step[%d]\n" VT_END,*Step);
		}
		break;

		case QRO_AUTO_ID_SET_IP_CONFLICT_NEXT_ID_CHECK:
		{
			INT8U RoIdInx = 0;
			
			if (g_SysSts->OduSts.OduSerFirstRecvFlag || g_SysSts->OduSts.OduEthFirstRecvFlag)
			{
				if (AmhsSubIDValidCheck((ST_SubIDStr *)&g_IRoSts->FpgaFrameID[DTU_SISO][0]) == TRUE)				
				{
					//g_SysSts->AutoSysSubID.Data[0] =  g_IRoSts->FpgaFrameID[DTU_SISO][0];		
					//g_SysSts->AutoSysSubID.Data[1] =  g_IRoSts->FpgaFrameID[DTU_SISO][1];

					if ((g_SysSts->AutoSysSubID.Data[2] & 0x07) < (QRO_MAX- 1))
					{
						for (RoIdInx = (g_SysSts->AutoSysSubID.Data[2] & 0x07); RoIdInx < QRO_MAX; RoIdInx++)
						{
							g_SysSts->AutoSysSubID.Data[2]++;
							if (SimTreeOwnUnUseCheck(g_SysSts->AutoSysSubID.Data[2]) == _UNUSE) break; 
						}
					}

					g_SysSts->AutoSysSubID.Data[2] &= 0x47;						//2016-11-21	
					BitSet(g_SysSts->AutoSysSubID.Data[2], 6);					//2016-11-21	

					fw_dbgf( D_ERR, VT_CYAN "SIM NEXT ID : [0x%x][0x%x][0x%x]\n" VT_END, g_SysSts->AutoSysSubID.Data[0],g_SysSts->AutoSysSubID.Data[1],g_SysSts->AutoSysSubID.Data[2]);
						

					if (SubIDToIpInformation((ST_SubIDStr *)&g_SysSts->AutoSysSubID.Data[0], (INT8U *)&g_SysSts->OduSts.IpConflictCheckIP[0], COMM_SERIAL, &NullData) != OWN_QRO_RET)
					{
						//IP 충돌 체크 전송.
						g_SysSts->OduSts.IpConflictCheck = FALSE;	//IP 충돌 체크	Flag 초기화 
						g_SysSts->OduSts.IpConflictCheckCnt = 0; 	//IP 충돌 체크	Cnt 초기화 
			

						if(memcmp((char *)&g_SysSts->OduSts.IpConflictCheckIP[0], (char *)&g_IRoSts->RcuIP[0], 4) != 0)	//0이면 같은 값.
						{
							if (IpConflictCheckFunc((INT8U *)&g_SysSts->OduSts.IpConflictCheckIP[0]) == ERR_SUCCESS)
							{
								g_SysSts->OduSts.IpConflictCheck = TRUE;
								g_SysSts->OduSts.QroAutoIdSetErrorFlag = TRUE;
							}
							else
							{
								g_SysSts->OduSts.IpConflictCheck = FALSE;
								g_SysSts->OduSts.QroAutoIdSetErrorFlag = FALSE;
							}
						}
						else
						{
							g_SysSts->OduSts.IpConflictCheck = FALSE;
							g_SysSts->OduSts.QroAutoIdSetErrorFlag = FALSE;
						}						


						
						//if (DebugMode[0] && (DebugMode[2] == 5))
						{
							fw_dbgf( D_ERR, VT_YELLOW "SIM AUTO : IP Conflict Sts Send[0x%x][0x%x][0x%x] IP RQST[%d][%d][%d][%d] [%d]/ next Step[%d]\n" VT_END,
								g_SysSts->AutoSysSubID.Data[0],g_SysSts->AutoSysSubID.Data[1],g_SysSts->AutoSysSubID.Data[2],
								g_SysSts->OduSts.IpConflictCheckIP[0],g_SysSts->OduSts.IpConflictCheckIP[1],
								g_SysSts->OduSts.IpConflictCheckIP[2],g_SysSts->OduSts.IpConflictCheckIP[3],g_SysSts->OduSts.QroAutoIdSetErrorFlag,*Step);
						}
						*Step = QRO_AUTO_ID_SET_IP_CONFLICT_CHECK;
					}
					
					else *Step = QRO_AUTO_ID_SET_OWN_SAME_END;
					
				}

				
				else *Step = QRO_AUTO_ID_SET_FRAMEID_FAIL;	//QRO_AUTO_ID_SET_FRAMEID_FAIL;
			}
			//if (DebugMode[0] && (DebugMode[2] == 5)) 
			fw_dbgf( D_ERR, VT_YELLOW "AUTO : FRAMID CHECK [0x%x][0x%x][0x%x]/ Next Step[%d]\n" VT_END,g_IRoSts->FpgaFrameID[DTU_SISO][0],g_IRoSts->FpgaFrameID[DTU_SISO][1],g_IRoSts->FpgaFrameID[DTU_SISO][2],*Step);
		}
		break;	



		case QRO_AUTO_ID_SET_AUTO_NEW_IP_SET: 	
		{
			WriteEEprom(Bp_SysSubID + 0, g_SysSts->AutoSysSubID.Data[0]);
			WriteEEprom(Bp_SysSubID + 1, g_SysSts->AutoSysSubID.Data[1]);
			WriteEEprom(Bp_SysSubID + 2, g_SysSts->AutoSysSubID.Data[2]);
			
			g_SysSts->SysSubID.Data[0] = g_SysSts->AutoSysSubID.Data[0];
			g_SysSts->SysSubID.Data[1] = g_SysSts->AutoSysSubID.Data[1];
			g_SysSts->SysSubID.Data[2] = g_SysSts->AutoSysSubID.Data[2];

			g_SysSts->SysSubID.Data[2] &= 0x47;						//2016-11-21	
			BitSet(g_SysSts->SysSubID.Data[2], 6);					//2016-11-21	

			SubIDToOwnIpMacInformation(&g_SysSts->SysSubID, FALSE);
			EthernetInitSet((INT8U *)&g_SysSts->IPSts.OwnIp.IpAddr[0], (INT8U *)&g_SysSts->IPSts.OwnIp.MacAddr[0]); 
			
			*Step = QRO_AUTO_ID_SET_OK_RSPS;
			//if (DebugMode[0] && (DebugMode[2] == 5)) 
			fw_dbgf( D_ERR, VT_YELLOW "SIM AUTO : Auto ID Save / Next Step[%d]\n" VT_END,*Step);
		}
		break;	

/*
		case QRO_AUTO_ID_SET_NEW_IP_SET: 	
		{
			//2016-02-26	if (((g_IRoSts->FpgaFrameID[DTU_SISO][2] >> 4) & 0x0F) == (g_IRoSts->FpgaFrameID[DTU_SISO][2] & 0x0F))
			if (((g_IRoSts->FpgaFrameID[DTU_SISO][2] >> 4) & 0x07) == (g_IRoSts->FpgaFrameID[DTU_SISO][2] & 0x07))
			{
				//2016-02-26	if (((g_IRoSts->FpgaFrameID[DTU_SISO][2] >> 4) & 0x0F) == g_SysSts->SysSubIDGuiSet.Data[2])	//case 1
				if (((g_IRoSts->FpgaFrameID[DTU_SISO][2] >> 4) & 0x07) == (g_SysSts->SysSubIDGuiSet.Data[2]&0x07))	//case 1
				{	
					g_IRoSts->IDStatus = NORMAL;
					//WriteEEprom(Bp_SysSubID + 2, SysSubIDGuiSet.Data[2]);
					*Step = QRO_AUTO_ID_SET_OK_RSPS;
					//if (DebugMode[0] && (DebugMode[2] == 5)) 
					fw_dbgf( D_ERR, VT_YELLOW "SIM AUTO : Case 1 / Next Step[%d]\n" VT_END,*Step);
				}
				else	//case 2
				{
					g_IRoSts->IDStatus = ALARM;
					//WriteEEprom(Bp_SysSubID + 2, SysSubIDGuiSet.Data[2]);
					*Step = QRO_AUTO_ID_SET_OK_RSPS;
					//if (DebugMode[0] && (DebugMode[2] == 5))
					fw_dbgf( D_ERR, VT_YELLOW "SIM AUTO : Case 2 / Next Step[%d]\n" VT_END,*Step);
				}
			}
			else
			{
				//2016-02-26	if (((g_IRoSts->FpgaFrameID[DTU_SISO][2] >> 4) & 0x0F) == g_SysSts->SysSubIDGuiSet.Data[2])	//case 3
				if (((g_IRoSts->FpgaFrameID[DTU_SISO][2] >> 4) & 0x07) == (g_SysSts->SysSubIDGuiSet.Data[2]&0x07))	//case 3
				{
					g_IRoSts->IDStatus = ALARM;
					//WriteEEprom(Bp_SysSubID + 2, SysSubIDGuiSet.Data[2]);
					*Step = QRO_AUTO_ID_SET_OK_RSPS;
					//if (DebugMode[0] && (DebugMode[2] == 5)) 
					fw_dbgf( D_ERR, VT_YELLOW "SIM AUTO : Case 3 / Next Step[%d]\n" VT_END,*Step);
				}
				else		//case 4
				{
					g_IRoSts->IDStatus = ALARM;
					//WriteEEprom(Bp_SysSubID + 2, SysSubIDGuiSet.Data[2]);
					*Step = QRO_AUTO_ID_SET_OK_RSPS;
					//if (DebugMode[0] && (DebugMode[2] == 5)) 
					fw_dbgf( D_ERR, VT_YELLOW "SIM AUTO : Case 4 / Next Step[%d]\n" VT_END,*Step);
				}
			}

			g_SysSts->SysSubIDGuiSet.Data[2] &= 0x47;						//2016-11-21	
			BitSet(g_SysSts->SysSubIDGuiSet.Data[2], 6);		//0x40;		//2016-11-21	
			
			WriteEEprom(Bp_SysSubID + 2, g_SysSts->SysSubIDGuiSet.Data[2]);
			g_SysSts->SysSubID.Data[2] = g_SysSts->SysSubIDGuiSet.Data[2];
			//if (DebugMode[0] && (DebugMode[2] == 5)) 
			fw_dbgf( D_ERR, VT_YELLOW "SIM AUTO : Manual ID save[0x%x] / Next Step[%d]\n" VT_END, g_SysSts->SysSubIDGuiSet.Data[2], *Step);
		}
		break;	
 */

		case QRO_AUTO_ID_SET_OK_RSPS: 	
		{
			*Step = QRO_AUTO_ID_SET_RCU_RESET;
			fw_dbgf( D_ERR, VT_YELLOW "SIM AUTO : Control Rsps / Next Step[%d]\n" VT_END,*Step);
		}
		break;	
			
        case QRO_AUTO_ID_SET_RCU_RESET:
			fw_dbgf( D_ERR, VT_YELLOW "SIM AUTO : IP SET/ Next Step[%d]\n" VT_END,*Step);

			g_SysSts->SysSubID.Data[2] &= 0x47;						//2016-11-21	
			BitSet(g_SysSts->SysSubID.Data[2], 6);		//0x40;		//2016-11-21	
			fw_dbgf( D_ERR, VT_GREEN "SIM ID OK[0x%x][0x%x][0x%x] \n" VT_END, g_SysSts->SysSubID.Data[0], g_SysSts->SysSubID.Data[1], g_SysSts->SysSubID.Data[2]);
			memcpy((INT8U *)&g_IRoSts->iTreeSts.GuiNodeID, (INT8U *)&g_SysSts->SysSubID, 3);

			{
				INT8U Data[7] = {0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00};
				//INT8U Retry = 0;
				
				Data[0] = HIBYTE(Aid_IDSet);
				Data[1] = LOBYTE(Aid_IDSet);
				Data[2] = 0x03;					//Length

				//Data[3] = SysSubIDOduSend.Data[0]; 
				//Data[4] = SysSubIDOduSend.Data[1]; 
				//Data[5] = SysSubIDOduSend.Data[2]; 

				Data[3] = g_SysSts->SysSubID.Data[0]; 
				Data[4] = g_SysSts->SysSubID.Data[1]; 
				Data[5] = (g_SysSts->SysSubID.Data[2] << 4) & 0xF0; 		//상위 4Bit로 RO가 저장되어 있는 ID ODU로 전송.

				ODUCommTransmitData((INT8U *)Data, 6, ControlQue, &g_OduPtr[COMM_SERIAL]); //USART1Printf("ID Send[0x%x][0x%x][0x%x]\n",Data[3],Data[4],Data[5]);

				//g_SysSts->OduSts.FramIDCheckCnt = 0;

				//*Step = QRO_AUTO_ID_INIT_SET_DIGBD_ID_JOINT_FRAME_ID_CHECK;

				//if (DebugCheckFunc(DEBUG_3TH_ID_INIT_SET, DEBUG_2ND_TX_ENABLE)) 
				{
					fw_dbgf( D_ERR, VT_RED "SIM ODU Ctrl ID[0x%x][0x%x][0x%x]/ NEXT Step[%d]\n" VT_END ,Data[3],Data[4],Data[5],*Step);
				}
			}

			System_Init(FALSE);
			SubIDToOwnIpMacInformation(&g_SysSts->SysSubID , TRUE);
			g_SysSts->VfdSts.FirstPrintf = 0;	//VFD 초기화
			g_SysSts->OduSts.ODUEthCommLinkFailCnt = 0;
			EthernetInitSet((INT8U *)&g_SysSts->IPSts.OwnIp.IpAddr[0], (INT8U *)&g_SysSts->IPSts.OwnIp.MacAddr[0]); 

			g_SysSts->OduSts.OduWaitCnt = 0;
#ifdef NEVER
			//UNInstall
			fw_dbgf( D_ERR, VT_CYAN "SIM AUTO : UNINSTALL ID [0x%x,0x%x,0x%x]\n" VT_END, 
				g_SysSts->OldSysSubID.Data[0],g_SysSts->OldSysSubID.Data[1],g_SysSts->OldSysSubID.Data[2]);
			SimTreeOwnUnUseCtrl(&g_AddOnRcu[0]);
#endif /* NEVER */
			*Step = QRO_AUTO_ID_SET_UNINSTALL_WAIT;//QRO_AUTO_ID_SET_END;

			IpConflictCheckFunc((INT8U *)&g_NodeMappingTable[NP_ADDON_QMHS_RCU].ip[0]);
		break;

		case QRO_AUTO_ID_SET_UNINSTALL_WAIT:		
			if (g_SysSts->OduSts.OduWaitCnt++ >= 600)		//6Sec
			{
				//UNInstall
				IpConflictCheckFunc((INT8U *)&g_NodeMappingTable[NP_ADDON_QMHS_RCU].ip[0]);
				fw_dbgf( D_ERR, VT_CYAN "SIM AUTO : UNINSTALL ID [0x%x,0x%x,0x%x]\n" VT_END, 
					g_SysSts->OldSysSubID.Data[0],g_SysSts->OldSysSubID.Data[1],g_SysSts->OldSysSubID.Data[2]);
				SimTreeOwnUnUseCtrl(&g_AddOnRcu[0]);
				*Step = QRO_AUTO_ID_SET_END;
			}

			
		break;

		case QRO_AUTO_ID_SET_FRAMEID_FAIL:	
			g_SysSts->OduSts.QroAutoIdSetErrorFlag = TRUE;
			//g_SysSts->OduSts.IpConflictCheck = TRUE;
			*Step = QRO_AUTO_ID_SET_END;

			fw_dbgf( D_ERR, VT_RED "SIM AUTO : FRAME ID ERROR F[0x%x,0x%x,0x%x]S[0x%x,0x%x,0x%x]A[0x%x,0x%x,0x%x]/ Next Step[%d]\n" VT_END,
					g_IRoSts->FpgaFrameID[DTU_SISO][0],g_IRoSts->FpgaFrameID[DTU_SISO][1],g_IRoSts->FpgaFrameID[DTU_SISO][2],
					g_SysSts->SysSubID.Data[0],g_SysSts->SysSubID.Data[1],g_SysSts->SysSubID.Data[2],
					g_SysSts->AutoSysSubID.Data[0],g_SysSts->AutoSysSubID.Data[1],g_SysSts->AutoSysSubID.Data[2], *Step);
			
		break;
		
		case QRO_AUTO_ID_SET_OWN_SAME_END:	
			fw_dbgf( D_ERR, VT_BLUE "SIM AUTO : ID same, End F[0x%x,0x%x,0x%x]S[0x%x,0x%x,0x%x]A[0x%x,0x%x,0x%x]/ Next Step[%d]\n" VT_END,
					g_IRoSts->FpgaFrameID[DTU_SISO][0],g_IRoSts->FpgaFrameID[DTU_SISO][1],g_IRoSts->FpgaFrameID[DTU_SISO][2],
					g_SysSts->SysSubID.Data[0],g_SysSts->SysSubID.Data[1],g_SysSts->SysSubID.Data[2],
					g_SysSts->AutoSysSubID.Data[0],g_SysSts->AutoSysSubID.Data[1],g_SysSts->AutoSysSubID.Data[2], *Step);
			*Step = QRO_AUTO_ID_SET_END;
		break;

		case QRO_AUTO_ID_SET_END: 	
			*Step = QRO_AUTO_ID_SET_NOT_USE;

			if (((g_IRoSts->FpgaFrameID[DTU_SISO][2] >> 4) & 0x07) == (g_IRoSts->FpgaFrameID[DTU_SISO][2] & 0x07))
			{
				if (((g_IRoSts->FpgaFrameID[DTU_SISO][2] >> 4) & 0x07) == (g_SysSts->SysSubID.Data[2]&0x07))	//case 1
				{	
					g_IRoSts->IDStatus = NORMAL;
					//*Step = QRO_AUTO_ID_SET_OK_RSPS;
					fw_dbgf( D_ERR, VT_YELLOW "SIM AUTO : Case 1 / Next Step[%d]\n" VT_END,*Step);
				}
				else	//case 2
				{
					g_IRoSts->IDStatus = ALARM;
					//*Step = QRO_AUTO_ID_SET_OK_RSPS;
					fw_dbgf( D_ERR, VT_YELLOW "SIM AUTO : Case 2 / Next Step[%d]\n" VT_END,*Step);
				}
			}
			else
			{
				if (((g_IRoSts->FpgaFrameID[DTU_SISO][2] >> 4) & 0x07) == (g_SysSts->SysSubID.Data[2]&0x07))	//case 3
				{
					g_IRoSts->IDStatus = ALARM;
					//*Step = QRO_AUTO_ID_SET_OK_RSPS;
					fw_dbgf( D_ERR, VT_YELLOW "SIM AUTO : Case 3 / Next Step[%d]\n" VT_END,*Step);
				}
				else		//case 4
				{
					g_IRoSts->IDStatus = ALARM;
					//*Step = QRO_AUTO_ID_SET_OK_RSPS;
					fw_dbgf( D_ERR, VT_YELLOW "SIM AUTO : Case 4 / Next Step[%d]\n" VT_END,*Step);
				}
			}


			memset((INT8U *)&g_SysSts->OduSts.IpConflictCheckIP[0], 0x00, 4);
			//USART1Printf("QRO_AUTO_ID_SET_END\n");
		break;			
	}

	return FALSE;
}



//semgrep




INT8U OwnIpROCascadeIDReturnFunc(INT8U OwnIp )
{
	INT8U RetID = 0;
	
	switch(OwnIp)		//(N=0 ~7) , N+1+10
	{
		case 12: RetID = 1; break;
		case 13: RetID = 2; break;
		case 14: RetID = 3; break;
		case 15: RetID = 4; break;
		case 16: RetID = 5; break;
		case 17: RetID = 6; break;
		case 18: RetID = 7; break;
		case 11: 
		default:
			RetID = 0; 
		break;
	}
	
	return RetID;
}
void AutoIDChekcFunc(void)
{
	if (g_SysSts->OduSts.QroIdSetSetp == QRO_ID_SET_NOT_USE) INIT_QRO_ID_SET(&g_SysSts->OduSts.QroInitIdSetSetp);
	else 													 QRO_ID_SET(&g_SysSts->OduSts.QroIdSetSetp);

	QRO_AUTO_ID_SET(&g_SysSts->OduSts.QroAutoIdSetSetp);			//2016-11-21
}
////AUTO ID End/////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////


/////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////
//Alarm
////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////
#define LIMIT_ALARM_1SEC	2	//2016-06-27	2 * 500mSec = 1Sec


INT16S FwdPwrChange(INT8U *SrcData) 
{
	INT16S _0_1dB_Limit = 0;
	
	_0_1dB_Limit = (INT16S)SrcData[0] *10L;
	_0_1dB_Limit += (INT16S)SrcData[1];
	
	return _0_1dB_Limit;
}

void FwdOutAlmChkFunc(INT8U AmpInx, INT8U *AlarmCnt)
{
	INT8U  CurrentAlarm = 0;
	INT8U  RealAlarmChkVal = 0;		
	INT8U  FwdAmpOnOff = ENABLE;
	INT16S _0_1dB_Power = 0;
	INT16S _0_1dB_HighLmt = 0;
	INT16S _0_1dB_LowLmt = 0;
//	INT8S  MainAttVal = 0;
	INT8S  TplAttVal = 0;
	INT8U  HighLmtAlmVal = 0;
	INT8U  LowLmtAlmVal = 0;
	INT8U  PayLoadOnOff = ENABLE;		
	INT8U  UpNodeFwdInLowAlm = NORMAL;
	INT8U  RssiPayloaOff = NORMAL;	//2021-09-24

	switch(AmpInx)
	{
		case PAU_WLTE21_S_INX:
			_0_1dB_Power 	= FwdPwrChange((INT8U *)&g_IRoSts->FwdPwr_WLte21_S[0]);
			_0_1dB_HighLmt 	= FwdPwrChange((INT8U *)&g_IRoSts->FwdOutUpperLmt_WLte21_S[0]);
			_0_1dB_LowLmt 	= FwdPwrChange((INT8U *)&g_IRoSts->FwdOutLowerLmt_WLte21_S[0]);
//			MainAttVal 		= g_IRoSts->FwdOutAttn_WLte21_S;
			TplAttVal 		= g_SysSts->AmpSts.AlcTplAttn[AmpInx];	//2019-05-26 AMP,Mimo Standby mode  g_IRoSts->AmpStsTx0TplAttn.WLte21_S;
			HighLmtAlmVal 	= g_IRoSts->IRoAlm.FwdOutUpperLmt_WLte21_S;
			LowLmtAlmVal 	= g_IRoSts->IRoAlm.FwdOutLowerLmt_WLte21_S;
			FwdAmpOnOff		= g_IRoSts->IRoAlm.FwdAmpOnOff_WLte21_S;

			if ((g_IRoSts->WcdmaUse == _USE) && (g_IRoSts->Lte21SisoUse == _USE))
			{
				//2016-10-25	if (g_IRoSts->SectorModeUse._3G == _USE) UpNodeFwdInLowAlm = g_UpNodeSts->UpNodeInLowAlarm_Ext3G;
				//2016-10-25	else									 
				UpNodeFwdInLowAlm = g_UpNodeSts->UpNodeInLowAlarm_3G;

				if ((g_UpNodeSts->UpNodeInLowAlarm_Lte21_S == ALARM) && (UpNodeFwdInLowAlm == ALARM))
				{
					UpNodeFwdInLowAlm = ALARM;
				}
				else
				{
					UpNodeFwdInLowAlm = NORMAL;
				}

				if ( (g_IRoSts->RvsSpuriousPayloadUse.PayLoadOff._3G_S 	 == DISABLE) &&
					 (g_IRoSts->RvsSpuriousPayloadUse.PayLoadOff.Lte21_S == DISABLE) )
				{	
					PayLoadOnOff = DISABLE;
				}	
				else
				{
					PayLoadOnOff = ENABLE;
				}
				//2021-09-24:11-25
				if ( (g_SysSts->RssiPayLoadCtrlSts[PAU_3G_S_PATH_INX] < RSSI_PAYLOAD_RECOVERY_WAIT_TIME) && 
				     (g_SysSts->RssiPayLoadCtrlSts[PAU_LTE21_S_PATH_INX] < RSSI_PAYLOAD_RECOVERY_WAIT_TIME) )
				     RssiPayloaOff = ALARM;
				else
				     RssiPayloaOff = NORMAL;	
				
			}
			else if ((g_IRoSts->WcdmaUse == _USE) && (g_IRoSts->Lte21SisoUse == _UNUSE))
			{
				//2016-10-25	if (g_IRoSts->SectorModeUse._3G == _USE) UpNodeFwdInLowAlm = g_UpNodeSts->UpNodeInLowAlarm_Ext3G;
				//2016-10-25	else									 
				UpNodeFwdInLowAlm = g_UpNodeSts->UpNodeInLowAlarm_3G;

				PayLoadOnOff = g_IRoSts->RvsSpuriousPayloadUse.PayLoadOff._3G_S;
				//2021-09-24:11-25
				if (g_SysSts->RssiPayLoadCtrlSts[PAU_3G_S_PATH_INX] < RSSI_PAYLOAD_RECOVERY_WAIT_TIME)
				     RssiPayloaOff = ALARM;
				else
				     RssiPayloaOff = NORMAL;					
			}
			else if ((g_IRoSts->WcdmaUse == _UNUSE) && (g_IRoSts->Lte21SisoUse == _USE))
			{
				UpNodeFwdInLowAlm = g_UpNodeSts->UpNodeInLowAlarm_Lte21_S;
				PayLoadOnOff = g_IRoSts->RvsSpuriousPayloadUse.PayLoadOff.Lte21_S;
				//2021-09-24:11-25
				if (g_SysSts->RssiPayLoadCtrlSts[PAU_LTE21_S_PATH_INX] < RSSI_PAYLOAD_RECOVERY_WAIT_TIME)
				     RssiPayloaOff = ALARM;
				else
				     RssiPayloaOff = NORMAL;					
			}
			//2021-09-24
//2021-09-24:11-25			if (g_SysSts->RssiPayLoadCtrlSts[AmpInx] < RSSI_PAYLOAD_RECOVERY_WAIT_TIME) RssiPayloaOff = ALARM;
//2021-09-24:11-25			else																		RssiPayloaOff = NORMAL;
		break;
		case PAU_2G_LTE08_S_INX:
			_0_1dB_Power 		= FwdPwrChange((INT8U *)&g_IRoSts->FwdPwr_2G_Lte08_S[0]);
			_0_1dB_HighLmt 		= FwdPwrChange((INT8U *)&g_IRoSts->FwdOutUpperLmt_2G_Lte08_S[0]);
			_0_1dB_LowLmt 		= FwdPwrChange((INT8U *)&g_IRoSts->FwdOutLowerLmt_2G_Lte08_S[0]);
			//MainAttVal 			= g_IRoSts->FwdOutAttn_2G_Lte08_S;
			TplAttVal 			= g_SysSts->AmpSts.AlcTplAttn[AmpInx];	//2019-05-26 AMP,Mimo Standby mode  g_IRoSts->AmpStsTx0TplAttn._2G_Lte08_S;
			HighLmtAlmVal 		= g_IRoSts->IRoAlm.FwdOutUpperLmt_2G_Lte08_S;
			LowLmtAlmVal 		= g_IRoSts->IRoAlm.FwdOutLowerLmt_2G_Lte08_S;
			FwdAmpOnOff			= g_IRoSts->IRoAlm.FwdAmpOnOff_2G_Lte08_S;
			//PayLoadOnOff 		= g_IRoSts->RvsSpuriousPayloadUse.PayLoadOff._2G_Lte08_S;


			if ((g_IRoSts->CdmaUse == _USE) && (g_IRoSts->Lte08SisoUse == _USE))
			{
				if ((g_UpNodeSts->UpNodeInLowAlarm_2G_S == ALARM) && (g_UpNodeSts->UpNodeInLowAlarm_Lte08_S == ALARM))
				{
					UpNodeFwdInLowAlm = ALARM;
				}
				else
				{
					UpNodeFwdInLowAlm = NORMAL;
				}
				if ( (g_IRoSts->RvsSpuriousPayloadUse.PayLoadOff._2G_S 	 == DISABLE) &&
					 (g_IRoSts->RvsSpuriousPayloadUse.PayLoadOff.Lte08_S == DISABLE) )
				{	
					PayLoadOnOff = DISABLE;
				}	
				else
				{
					PayLoadOnOff = ENABLE;
				}
			
			}
			else if ((g_IRoSts->CdmaUse == _USE) && (g_IRoSts->Lte08SisoUse == _UNUSE))
			{
				UpNodeFwdInLowAlm = g_UpNodeSts->UpNodeInLowAlarm_2G_S;
				PayLoadOnOff = g_IRoSts->RvsSpuriousPayloadUse.PayLoadOff._2G_S;
			}
			else if ((g_IRoSts->CdmaUse == _UNUSE) && (g_IRoSts->Lte08SisoUse == _USE))
			{
				UpNodeFwdInLowAlm = g_UpNodeSts->UpNodeInLowAlarm_Lte08_S;
				PayLoadOnOff = g_IRoSts->RvsSpuriousPayloadUse.PayLoadOff.Lte08_S;
			}
			//2021-09-24
			if (g_SysSts->RssiPayLoadCtrlSts[AmpInx] < RSSI_PAYLOAD_RECOVERY_WAIT_TIME) RssiPayloaOff = ALARM;
			else																		RssiPayloaOff = NORMAL;
			
		break;
		case PAU_LTE18_S_INX:
			_0_1dB_Power 		= FwdPwrChange((INT8U *)&g_IRoSts->FwdPwr_Lte18_S[0]);
			_0_1dB_HighLmt 		= FwdPwrChange((INT8U *)&g_IRoSts->FwdOutUpperLmt_Lte18_S[0]);
			_0_1dB_LowLmt 		= FwdPwrChange((INT8U *)&g_IRoSts->FwdOutLowerLmt_Lte18_S[0]);
			//MainAttVal 			= g_IRoSts->FwdOutAttn_Lte18_S;
			TplAttVal 			= g_SysSts->AmpSts.AlcTplAttn[AmpInx];	//2019-05-26 AMP,Mimo Standby mode  g_IRoSts->AmpStsTx0TplAttn.Lte18_S;
			HighLmtAlmVal 		= g_IRoSts->IRoAlm.FwdOutUpperLmt_Lte18_S;
			LowLmtAlmVal 		= g_IRoSts->IRoAlm.FwdOutLowerLmt_Lte18_S;
			FwdAmpOnOff			= g_IRoSts->IRoAlm.FwdAmpOnOff_Lte18_S;
			UpNodeFwdInLowAlm 	= g_UpNodeSts->UpNodeInLowAlarm_Lte18_S;
			PayLoadOnOff 		= g_IRoSts->RvsSpuriousPayloadUse.PayLoadOff.Lte18_S;
			//2021-09-24
			if (g_SysSts->RssiPayLoadCtrlSts[AmpInx] < RSSI_PAYLOAD_RECOVERY_WAIT_TIME) RssiPayloaOff = ALARM;
			else																		RssiPayloaOff = NORMAL;
		break;		
		case PAU_LTE26_S_INX:
			_0_1dB_Power 		= FwdPwrChange((INT8U *)&g_IRoSts->FwdPwr_Lte26_20M_10M_S[0]);
			_0_1dB_HighLmt 		= FwdPwrChange((INT8U *)&g_IRoSts->FwdOutUpperLmt_Lte26_20M_10M_S[0]);
			_0_1dB_LowLmt 		= FwdPwrChange((INT8U *)&g_IRoSts->FwdOutLowerLmt_Lte26_20M_10M_S[0]);
			//MainAttVal 			= g_IRoSts->FwdOutAttn_Lte26_20M_10M_S;
			TplAttVal 			= g_SysSts->AmpSts.AlcTplAttn[AmpInx];	//2019-05-26 AMP,Mimo Standby mode  g_IRoSts->AmpStsTx0TplAttn.Lte26_20M_10M_S;
			HighLmtAlmVal 		= g_IRoSts->IRoAlm.FwdOutUpperLmt_Lte26_20M_10M_S;
			LowLmtAlmVal 		= g_IRoSts->IRoAlm.FwdOutLowerLmt_Lte26_20M_10M_S;
			FwdAmpOnOff			= g_IRoSts->IRoAlm.FwdAmpOnOff_Lte26_S;
			//UpNodeFwdInLowAlm 	= g_UpNodeSts->UpNodeInLowAlarm_Lte26_20M_S;
			//PayLoadOnOff 		= g_IRoSts->RvsSpuriousPayloadUse.PayLoadOff.Lte26_S;	
			if (g_IRoSts->BandSelect_Lte26 == LTE26_BANDSEL_20M_10M)
			{
				if ((g_UpNodeSts->UpNodeInLowAlarm_Lte26_20M_S == ALARM) && (g_UpNodeSts->UpNodeInLowAlarm_Lte26_10M_S == ALARM))
				{
					UpNodeFwdInLowAlm = ALARM;
				}
				else
				{
					UpNodeFwdInLowAlm = NORMAL;
				}

				if ( (g_IRoSts->RvsSpuriousPayloadUse.PayLoadOff.Lte26_20M_S == DISABLE) &&
					 (g_IRoSts->RvsSpuriousPayloadUse.PayLoadOff.Lte26_10M_S == DISABLE) )
				{	
					PayLoadOnOff = DISABLE;
				}	
				else
				{
					PayLoadOnOff = ENABLE;
				}
				//2021-09-24
				if ( (g_SysSts->RssiPayLoadCtrlSts[PAU_LTE26_S_INX] < RSSI_PAYLOAD_RECOVERY_WAIT_TIME) && 
				     (g_SysSts->RssiPayLoadCtrlSts[PAU_LTE26_10M_S_PATH_INX] < RSSI_PAYLOAD_RECOVERY_WAIT_TIME) )
				     RssiPayloaOff = ALARM;
				else
				     RssiPayloaOff = NORMAL;					
			}
			else if (g_IRoSts->BandSelect_Lte26 == LTE26_BANDSEL_20M)
			{
				UpNodeFwdInLowAlm 	= g_UpNodeSts->UpNodeInLowAlarm_Lte26_20M_S;
				PayLoadOnOff = g_IRoSts->RvsSpuriousPayloadUse.PayLoadOff.Lte26_20M_S;
				//2021-09-24
				if (g_SysSts->RssiPayLoadCtrlSts[PAU_LTE26_S_INX] < RSSI_PAYLOAD_RECOVERY_WAIT_TIME) RssiPayloaOff = ALARM;
				else																				 RssiPayloaOff = NORMAL;					
			}
			else if (g_IRoSts->BandSelect_Lte26 == LTE26_BANDSEL_10M)
			{	
				UpNodeFwdInLowAlm 	= g_UpNodeSts->UpNodeInLowAlarm_Lte26_10M_S;
				PayLoadOnOff = g_IRoSts->RvsSpuriousPayloadUse.PayLoadOff.Lte26_10M_S;
				//2021-09-24
				if (g_SysSts->RssiPayLoadCtrlSts[PAU_LTE26_10M_S_PATH_INX] < RSSI_PAYLOAD_RECOVERY_WAIT_TIME) RssiPayloaOff = ALARM;
				else																						  RssiPayloaOff = NORMAL;					
			}	
		break;
		case PAU_WLTE21_M_INX:
			_0_1dB_Power 	= FwdPwrChange((INT8U *)&g_IRoSts->FwdPwr_WLte21_M[0]);
			_0_1dB_HighLmt 	= FwdPwrChange((INT8U *)&g_IRoSts->FwdOutUpperLmt_WLte21_M[0]);
			_0_1dB_LowLmt 	= FwdPwrChange((INT8U *)&g_IRoSts->FwdOutLowerLmt_WLte21_M[0]);
			//MainAttVal 		= g_IRoSts->FwdOutAttn_WLte21_M;
			TplAttVal 		= g_SysSts->AmpSts.AlcTplAttn[AmpInx];	//2019-05-26 AMP,Mimo Standby mode  g_IRoSts->AmpStsTx0TplAttn.WLte21_M;
			HighLmtAlmVal 	= g_IRoSts->IRoAlm.FwdOutUpperLmt_WLte21_M;
			LowLmtAlmVal 	= g_IRoSts->IRoAlm.FwdOutLowerLmt_WLte21_M;
			FwdAmpOnOff		= g_IRoSts->IRoAlm.FwdAmpOnOff_WLte21_M;

			if ((g_SysSts->WcdmaMimoUse == _USE) && (g_IRoSts->Lte21MimoUse == _USE))
			{
				//2016-10-25	if (g_IRoSts->SectorModeUse._3G == _USE) UpNodeFwdInLowAlm = g_UpNodeSts->UpNodeInLowAlarm_Ext3G;
				//2016-10-25	else									
				UpNodeFwdInLowAlm = g_UpNodeSts->UpNodeInLowAlarm_3G;

				if ((g_UpNodeSts->UpNodeInLowAlarm_Lte21_M == ALARM) && (UpNodeFwdInLowAlm == ALARM))
				{
					UpNodeFwdInLowAlm = ALARM;
				}
				else
				{
					UpNodeFwdInLowAlm = NORMAL;
				}

				if ( (g_IRoSts->RvsSpuriousPayloadUse.PayLoadOff._3G_M 	 == DISABLE) &&
					 (g_IRoSts->RvsSpuriousPayloadUse.PayLoadOff.Lte21_M == DISABLE) )
				{	
					PayLoadOnOff = DISABLE;
				}	
				else
				{
					PayLoadOnOff = ENABLE;
				}

				//2021-09-24:11-25
				if ( (g_SysSts->RssiPayLoadCtrlSts[PAU_3G_M_PATH_INX] < RSSI_PAYLOAD_RECOVERY_WAIT_TIME) && 
				     (g_SysSts->RssiPayLoadCtrlSts[PAU_LTE21_M_PATH_INX] < RSSI_PAYLOAD_RECOVERY_WAIT_TIME) )
				     RssiPayloaOff = ALARM;
				else
				     RssiPayloaOff = NORMAL;						
			}
			else if ((g_SysSts->WcdmaMimoUse == _USE) && (g_IRoSts->Lte21MimoUse == _UNUSE))
			{
				//2016-10-25	if (g_IRoSts->SectorModeUse._3G == _USE) UpNodeFwdInLowAlm = g_UpNodeSts->UpNodeInLowAlarm_Ext3G;
				//2016-10-25	else									 
				UpNodeFwdInLowAlm = g_UpNodeSts->UpNodeInLowAlarm_3G;

				PayLoadOnOff = g_IRoSts->RvsSpuriousPayloadUse.PayLoadOff._3G_M;

				//2021-09-24:11-25
				if (g_SysSts->RssiPayLoadCtrlSts[PAU_3G_M_PATH_INX] < RSSI_PAYLOAD_RECOVERY_WAIT_TIME)
				     RssiPayloaOff = ALARM;
				else
				     RssiPayloaOff = NORMAL;						
			}
			else if ((g_SysSts->WcdmaMimoUse == _UNUSE) && (g_IRoSts->Lte21MimoUse == _USE))
			{
				UpNodeFwdInLowAlm = g_UpNodeSts->UpNodeInLowAlarm_Lte21_M;
				PayLoadOnOff = g_IRoSts->RvsSpuriousPayloadUse.PayLoadOff.Lte21_M;

				//2021-09-24:11-25
				if (g_SysSts->RssiPayLoadCtrlSts[PAU_LTE21_M_PATH_INX] < RSSI_PAYLOAD_RECOVERY_WAIT_TIME) 
				     RssiPayloaOff = ALARM;
				else
				     RssiPayloaOff = NORMAL;						
			}
			//2021-09-24
//2021-09-24:11-25			if (g_SysSts->RssiPayLoadCtrlSts[AmpInx] < RSSI_PAYLOAD_RECOVERY_WAIT_TIME) RssiPayloaOff = ALARM;
//2021-09-24:11-25			else																		RssiPayloaOff = NORMAL;
		break;
		case PAU_LTE08_M_INX:
			_0_1dB_Power 		= FwdPwrChange((INT8U *)&g_IRoSts->FwdPwr_Lte08_M[0]);
			_0_1dB_HighLmt 		= FwdPwrChange((INT8U *)&g_IRoSts->FwdOutUpperLmt_Lte08_M[0]);
			_0_1dB_LowLmt 		= FwdPwrChange((INT8U *)&g_IRoSts->FwdOutLowerLmt_Lte08_M[0]);
			//MainAttVal 			= g_IRoSts->FwdOutAttn_Lte08_M;
			TplAttVal 			= g_SysSts->AmpSts.AlcTplAttn[AmpInx];	//2019-05-26 AMP,Mimo Standby mode  g_IRoSts->AmpStsTx0TplAttn.Lte08_M;
			HighLmtAlmVal 		= g_IRoSts->IRoAlm.FwdOutUpperLmt_Lte08_M;
			LowLmtAlmVal 		= g_IRoSts->IRoAlm.FwdOutLowerLmt_Lte08_M;
			FwdAmpOnOff			= g_IRoSts->IRoAlm.FwdAmpOnOff_Lte08_M;
			UpNodeFwdInLowAlm 	= g_UpNodeSts->UpNodeInLowAlarm_Lte08_M;
			PayLoadOnOff 		= g_IRoSts->RvsSpuriousPayloadUse.PayLoadOff.Lte08_M;
			//2021-09-24
			if (g_SysSts->RssiPayLoadCtrlSts[AmpInx] < RSSI_PAYLOAD_RECOVERY_WAIT_TIME) RssiPayloaOff = ALARM;
			else																		RssiPayloaOff = NORMAL;
		break;
		case PAU_LTE18_M_INX:
			_0_1dB_Power 		= FwdPwrChange((INT8U *)&g_IRoSts->FwdPwr_Lte18_M[0]);
			_0_1dB_HighLmt 		= FwdPwrChange((INT8U *)&g_IRoSts->FwdOutUpperLmt_Lte18_M[0]);
			_0_1dB_LowLmt 		= FwdPwrChange((INT8U *)&g_IRoSts->FwdOutLowerLmt_Lte18_M[0]);
			//MainAttVal 			= g_IRoSts->FwdOutAttn_Lte18_M;
			TplAttVal 			= g_SysSts->AmpSts.AlcTplAttn[AmpInx];	//2019-05-26 AMP,Mimo Standby mode  g_IRoSts->AmpStsTx0TplAttn.Lte18_M;
			HighLmtAlmVal 		= g_IRoSts->IRoAlm.FwdOutUpperLmt_Lte18_M;
			LowLmtAlmVal 		= g_IRoSts->IRoAlm.FwdOutLowerLmt_Lte18_M;
			FwdAmpOnOff			= g_IRoSts->IRoAlm.FwdAmpOnOff_Lte18_M;
			UpNodeFwdInLowAlm 	= g_UpNodeSts->UpNodeInLowAlarm_Lte18_M;
			PayLoadOnOff 		= g_IRoSts->RvsSpuriousPayloadUse.PayLoadOff.Lte18_M;
			//2021-09-24
			if (g_SysSts->RssiPayLoadCtrlSts[AmpInx] < RSSI_PAYLOAD_RECOVERY_WAIT_TIME) RssiPayloaOff = ALARM;
			else																		RssiPayloaOff = NORMAL;
		break;		
		case PAU_LTE26_M_INX:
			_0_1dB_Power 		= FwdPwrChange((INT8U *)&g_IRoSts->FwdPwr_Lte26_20M_10M_M[0]);
			_0_1dB_HighLmt 		= FwdPwrChange((INT8U *)&g_IRoSts->FwdOutUpperLmt_Lte26_20M_10M_M[0]);
			_0_1dB_LowLmt 		= FwdPwrChange((INT8U *)&g_IRoSts->FwdOutLowerLmt_Lte26_20M_10M_M[0]);
			//MainAttVal 			= g_IRoSts->FwdOutAttn_Lte26_20M_10M_M;
			TplAttVal 			= g_SysSts->AmpSts.AlcTplAttn[AmpInx];	//2019-05-26 AMP,Mimo Standby mode  g_IRoSts->AmpStsTx0TplAttn.Lte26_20M_10M_M;
			HighLmtAlmVal 		= g_IRoSts->IRoAlm.FwdOutUpperLmt_Lte26_20M_10M_M;
			LowLmtAlmVal 		= g_IRoSts->IRoAlm.FwdOutLowerLmt_Lte26_20M_10M_M;
			FwdAmpOnOff			= g_IRoSts->IRoAlm.FwdAmpOnOff_Lte26_M;
			//UpNodeFwdInLowAlm 	= g_UpNodeSts->UpNodeInLowAlarm_Lte26_20M_M;
			//PayLoadOnOff 		= g_IRoSts->RvsSpuriousPayloadUse.PayLoadOff.Lte26_M;			
			if (g_IRoSts->BandSelect_Lte26 == LTE26_BANDSEL_20M_10M)
			{
				if ((g_UpNodeSts->UpNodeInLowAlarm_Lte26_20M_M == ALARM) && (g_UpNodeSts->UpNodeInLowAlarm_Lte26_10M_M == ALARM))
				{
					UpNodeFwdInLowAlm = ALARM;
				}
				else
				{
					UpNodeFwdInLowAlm = NORMAL;
				}
			
				if ( (g_IRoSts->RvsSpuriousPayloadUse.PayLoadOff.Lte26_20M_M == DISABLE) &&
					 (g_IRoSts->RvsSpuriousPayloadUse.PayLoadOff.Lte26_10M_M == DISABLE) )
				{	
					PayLoadOnOff = DISABLE;
				}	
				else
				{
					PayLoadOnOff = ENABLE;
				}
				//2021-09-24
				if ( (g_SysSts->RssiPayLoadCtrlSts[PAU_LTE26_M_INX] < RSSI_PAYLOAD_RECOVERY_WAIT_TIME) && 
				     (g_SysSts->RssiPayLoadCtrlSts[PAU_LTE26_10M_M_PATH_INX] < RSSI_PAYLOAD_RECOVERY_WAIT_TIME) )
				     RssiPayloaOff = ALARM;
				else
				     RssiPayloaOff = NORMAL;			
				
			}
			else if (g_IRoSts->BandSelect_Lte26 == LTE26_BANDSEL_20M)
			{
				UpNodeFwdInLowAlm 	= g_UpNodeSts->UpNodeInLowAlarm_Lte26_20M_M;
				PayLoadOnOff = g_IRoSts->RvsSpuriousPayloadUse.PayLoadOff.Lte26_20M_M;
				//2021-09-24
				if (g_SysSts->RssiPayLoadCtrlSts[PAU_LTE26_M_INX] < RSSI_PAYLOAD_RECOVERY_WAIT_TIME) RssiPayloaOff = ALARM;
				else																			     RssiPayloaOff = NORMAL;			
			}
			else if (g_IRoSts->BandSelect_Lte26 == LTE26_BANDSEL_10M)
			{
				UpNodeFwdInLowAlm 	= g_UpNodeSts->UpNodeInLowAlarm_Lte26_10M_M;
				PayLoadOnOff = g_IRoSts->RvsSpuriousPayloadUse.PayLoadOff.Lte26_10M_M;
				//2021-09-24
				if (g_SysSts->RssiPayLoadCtrlSts[PAU_LTE26_10M_M_PATH_INX] < RSSI_PAYLOAD_RECOVERY_WAIT_TIME) 	RssiPayloaOff = ALARM;
				else																			     			RssiPayloaOff = NORMAL;			
			}				
		break;
		
		default:
			return;	//2016-05-24
		break;

	}		
	
	if (AmpUseFlagReturnFunc(AmpInx))
	{
		//High Lmt Alarm Check
		if (DebugCheckFunc(DEBUG_3TH_LIMIT_ALARM, DEBUG_2ND_TX_ENABLE))
		{
			fw_dbgf( D_TH_CK, VT_GREEN	"PAU[%s]\n" VT_END,Amp_str(AmpInx));
			fw_dbgf( D_TH_CK, VT_YELLOW	"_0_1dB_Power[%d] H.Lmt[%d], L.Lmt[%d]\n" VT_END,  _0_1dB_Power, _0_1dB_HighLmt, _0_1dB_LowLmt);
			fw_dbgf( D_TH_CK, VT_YELLOW "TplAttVal[%d], H.Lmt[%d], L.Lmt[%d] FwdAmpOnOff[%d]\n" VT_END, TplAttVal, HighLmtAlmVal, LowLmtAlmVal, FwdAmpOnOff);
			//2021-09-24
			fw_dbgf( D_TH_CK, VT_YELLOW "PayLoadOnOff[%d,%d], UpNodeFwdInLowAlm[%d], PDorDig[%d] 10MHz[%d]\n" VT_END, PayLoadOnOff, RssiPayloaOff, UpNodeFwdInLowAlm, Pd_Dig_Alm_Check(), Ref_Sig_10MHz_Alm_Check() );
		}				 

		if((TplAttVal > 0) && (g_SysSts->AmpSts.TPL_StartFlag[AmpInx]))
	    {
			//2019-05-26 AMP,Mimo Standby mode
	    	if (TplAttVal >= ATTN_3DB)  g_SysSts->AmpSts.TplCurrentAlarm[AmpInx] = ALARM;
	    	else 						g_SysSts->AmpSts.TplCurrentAlarm[AmpInx] = NORMAL;	
#ifdef NEVER	//2019-05-26 AMP,Mimo Standby mode
				 if ((TplAttVal >= ATTN_3DB) && (g_SysSts->AmpSts.BattExtModeStep == BATT_AC_ALM_CHECK)) g_SysSts->AmpSts.TplCurrentAlarm[AmpInx] = ALARM;			
			else if ((TplAttVal >= ATTN_6DB) && (g_SysSts->AmpSts.BattExtModeStep != BATT_AC_ALM_CHECK)) g_SysSts->AmpSts.TplCurrentAlarm[AmpInx] = ALARM;			
			else if (TplAttVal == ATTN_0DB) g_SysSts->AmpSts.TplCurrentAlarm[AmpInx] = NORMAL;			
#endif /* NEVER */

			HighLmtAlmVal = LimitAlarmUpdate( g_SysSts->AmpSts.TplCurrentAlarm[AmpInx], HighLmtAlmVal, (*AlarmCnt)++, LIMIT_ALARM_1SEC);	
	   	}
		else
		{			
			_0_1dB_HighLmt += ATTN_3DB;		//2016-05-30		3dB
			CurrentAlarm = HighLimitCheck(_0_1dB_Power, _0_1dB_HighLmt, 0, HighLmtAlmVal);
			HighLmtAlmVal = LimitAlarmUpdate( CurrentAlarm, HighLmtAlmVal, (*AlarmCnt)++, LIMIT_ALARM_1SEC);	//2016-06-27
			g_SysSts->AmpSts.TplCurrentAlarm[AmpInx] = NORMAL;		//2016-07-01

		}
		
		//Low Lmt Alarm Check
		//2019-05-26 AMP,Mimo Standby mode
		//2019-05-26 AMP,Mimo Standby mode	if ((g_SysSts->AmpSts.BattExtAmpOnOffBp[AmpInx] == DISABLE) && (g_SysSts->AmpSts.AmdStandbyAmpOnOffBp[AmpInx] == DISABLE) && (g_SysSts->AmpSts.MimoStandbyAmpEnter[AmpInx] == DISABLE))		//Alarm Mask 처리.
		//2020-06-05 20pncr		
		//2021-09-24 RssiPayLoadCtrlSts
		if ( (g_SysSts->AmpSts.BattExtAmpOnOffBp[AmpInx] == DISABLE) && 
			 (g_SysSts->AmpSts.AmpStandbyModeEnterFlag[AmpInx] == FALSE) &&
			 (g_SysSts->AmpSts.MimoStandbyAmpEnter[AmpInx] == DISABLE) &&
			 (RssiPayloaOff == NORMAL) )	
			 //2020-04-16 20pncr	if ((g_SysSts->AmpSts.BattExtAmpOnOffBp[AmpInx] == DISABLE) && (g_SysSts->AmpSts.AmpStandbyModeEnterFlag[AmpInx] == FALSE) && (g_SysSts->AmpSts.MimoStandbyAmpEnter[AmpInx] == DISABLE))		//Alarm Mask 처리.
		{
			if ( (Pd_Dig_Alm_Check() == ALARM) 			|| 
				 (Ref_Sig_10MHz_Alm_Check() == ALARM) 	|| 
				 (PayLoadOnOff == DISABLE) 				|| 
				 (UpNodeFwdInLowAlm == ALARM) 			||
				 (FwdAmpOnOff == DISABLE)				||
				 (g_SysSts->AmpSts.CellSleepModeEnter[AmpInx] == ENABLE) )			//2020-04-16 20pncr
			{
				LowLmtAlmVal = NORMAL;								//Alarm Mask
				g_SysSts->AmpSts.FwdLowAlarmCnt[AmpInx] = 0;		//Clear
			}
			else
			{
				if (g_SysSts->AmpSts.FwdLowAlarmCnt[AmpInx] >= 10)
				{
					RealAlarmChkVal = LowLimitCheck(_0_1dB_Power, _0_1dB_LowLmt, 20, LowLmtAlmVal);
					if (RealAlarmChkVal == NORMAL)
					{
						LowLmtAlmVal = NORMAL;
						g_SysSts->AmpSts.OutPwrLowLmtAlarmCnt[AmpInx] = 0;	//Counter Clear
					}
					else	//Alarm
					{
						if (g_SysSts->AmpSts.AmdStandbyAmpEnter[AmpInx] == ENABLE)		//2016-10-12 AmpStandBy Mode
						{
							//No Check
							g_SysSts->AmpSts.OutPwrLowLmtAlarmCnt[AmpInx] = 0;
						}
						else
						{
							if (g_SysSts->AmpSts.OutPwrLowLmtAlarmCnt[AmpInx]++ > OUT_LOW_ALARM_5SEC)	//500mSec*10 = 5Sec	//2021-09-24	3)		// 1Sec		1.5sEC //2016-08-27
							{
								g_SysSts->AmpSts.OutPwrLowLmtAlarmCnt[AmpInx] = OUT_LOW_ALARM_5SEC+10;		//10	2021-09-24	10;		// 10 : Nothing
								LowLmtAlmVal = ALARM;
							}						
						}		
					}
				}

			}
		}
		else	//2021-09-24
		{
			LowLmtAlmVal = NORMAL;
			g_SysSts->AmpSts.FwdLowAlarmCnt[AmpInx] = 0;		//Clear
		}		
	}
	else
	{
		HighLmtAlmVal = NORMAL;
		LowLmtAlmVal = NORMAL;
	}

	switch(AmpInx)
	{
		case PAU_WLTE21_S_INX:
			g_IRoSts->IRoAlm.FwdOutUpperLmt_WLte21_S = HighLmtAlmVal;
			g_IRoSts->IRoAlm.FwdOutLowerLmt_WLte21_S = LowLmtAlmVal;
		break;
		case PAU_2G_LTE08_S_INX:
			g_IRoSts->IRoAlm.FwdOutUpperLmt_2G_Lte08_S = HighLmtAlmVal;
			g_IRoSts->IRoAlm.FwdOutLowerLmt_2G_Lte08_S = LowLmtAlmVal;
		break;
		case PAU_LTE18_S_INX:
			g_IRoSts->IRoAlm.FwdOutUpperLmt_Lte18_S = HighLmtAlmVal;
			g_IRoSts->IRoAlm.FwdOutLowerLmt_Lte18_S = LowLmtAlmVal;
		break;		
		case PAU_LTE26_S_INX:
			g_IRoSts->IRoAlm.FwdOutUpperLmt_Lte26_20M_10M_S = HighLmtAlmVal;
			g_IRoSts->IRoAlm.FwdOutLowerLmt_Lte26_20M_10M_S = LowLmtAlmVal;
		break;
		case PAU_WLTE21_M_INX:
			g_IRoSts->IRoAlm.FwdOutUpperLmt_WLte21_M = HighLmtAlmVal;
			g_IRoSts->IRoAlm.FwdOutLowerLmt_WLte21_M = LowLmtAlmVal;
		break;
		case PAU_LTE08_M_INX:
			g_IRoSts->IRoAlm.FwdOutUpperLmt_Lte08_M = HighLmtAlmVal;
			g_IRoSts->IRoAlm.FwdOutLowerLmt_Lte08_M = LowLmtAlmVal;
		break;
		case PAU_LTE18_M_INX:
			g_IRoSts->IRoAlm.FwdOutUpperLmt_Lte18_M = HighLmtAlmVal;
			g_IRoSts->IRoAlm.FwdOutLowerLmt_Lte18_M = LowLmtAlmVal;
		break;		
		case PAU_LTE26_M_INX:
			g_IRoSts->IRoAlm.FwdOutUpperLmt_Lte26_20M_10M_M = HighLmtAlmVal;
			g_IRoSts->IRoAlm.FwdOutLowerLmt_Lte26_20M_10M_M = LowLmtAlmVal;
		break;
	}		
	
}

void LimitAlarmCheck(void)
{
//	INT8U SumAlarm = 0;
	INT8U CurrentAlarm = 0;
	INT8U AlarmCnt = 0;
	//INT16S _0_1dB_Power = 0;
	//INT16S _0_1dB_Limit = 0;
	INT8U i = 0;
	//INT8U RealAlarmChkVal = 0;		//2016-07-01
	
	ST_IROStsStr *Sts = g_IRoSts;


	if (!TimeOverCheck(TimerLmtAlmCheck)) return;		//2015-10-16
		TimerRegist(TimerLmtAlmCheck, Time100mSec*5);		//2015-10-16

	if (TimeOverCheck(TimerFwdLowLmtAlarm))
	{
		TimerRegist(TimerFwdLowLmtAlarm, Time1Sec);

		for ( i = 0; i < PAU_MAX; i++)
		{
			if (AmpUseFlagReturnFunc(i) == SET)
			{
				g_SysSts->AmpSts.FwdLowAlarmCnt[i]++;
				if (g_SysSts->AmpSts.FwdLowAlarmCnt[i] > 10) g_SysSts->AmpSts.FwdLowAlarmCnt[i] = 11;
			}
			else g_SysSts->AmpSts.FwdLowAlarmCnt[i] = 0;
		}
	}


//Definition				Description	비고
//SISO Board	SFP0		상위 연동 : 10G(MAX)		Main
//				SFP1(EXT0)	Cascade 연동 : 10G(MAX)		EXT0
//				SFP2(EXT1)	MIMO DTU 연동 : 10G(MAX)	EXT1
			
//MIMO Board	SFP3		SISO DTU 연동 : 10G(MAX)	EXT2


	//PD 하한.EXT PD 하한.


	if (DebugCheckFunc(DEBUG_3TH_DIG_PD_ALM, DEBUG_2ND_RX_ENABLE)) 
	{
		fw_dbgf( D_COM_CK, VT_BLUE "SfpInsertMain[%d], SfpInsertExt0[%d]\n" VT_END, Sts->SfpInsertMain, Sts->SfpInsertExt0);
	}	

	if((BitRead(Sts->SfpInsertMain, 7) == 0) && (BitRead(Sts->SfpInsertMain, 6) == 0))		//실장
	{
		Sts->IRoAlm.PD0LowerLmt = LowLimitCheck(Sts->PD0Pwr, Sts->PD0PwrLowerLmt, 4, Sts->IRoAlm.PD0LowerLmt);		//2dB

		//LOS & LOF 동시 발생 시
		 if ((Sts->Opt0Alarm.Lof == ALARM)  && (Sts->Opt0Alarm.Los == ALARM))
		{
			Sts->IRoAlm.PD0Fail = ALARM;
			g_SysSts->AlmSts.SDPDAlarm = ALARM;
		}
		else if ((Sts->Opt0Alarm.Lof == NORMAL) && (Sts->Opt0Alarm.Los == NORMAL))
		{

			if (g_SysSts->SDSts.SdStep_PD != _ShutDown) Sts->IRoAlm.PD0Fail = NORMAL;
			g_SysSts->AlmSts.SDPDAlarm = NORMAL;
		}

		//LD Bias 알람 시 발생
		if (Sts->Opt0Alarm.LDBais) 	Sts->IRoAlm.LD0Fail = ALARM;
		else 						Sts->IRoAlm.LD0Fail = NORMAL;

#if 0
		fw_dbgf( D_PRO_CK, VT_RED "Opt0Alarm.Lof [%d]" VT_END, 		Sts->Opt0Alarm.Lof);
		fw_dbgf( D_PRO_CK, VT_RED "Opt0Alarm.Los [%d]" VT_END, 		Sts->Opt0Alarm.Los);
		fw_dbgf( D_PRO_CK, VT_RED "Opt0Alarm.LDBais [%d]" VT_END, 	Sts->Opt0Alarm.LDBais);
		
		fw_dbgf( D_PRO_CK, VT_RED "PD0Fail [%d]" VT_END, 	Sts->IRoAlm.PD0Fail);
		fw_dbgf( D_PRO_CK, VT_RED "LD0Fail [%d]" VT_END, 	Sts->IRoAlm.LD0Fail);
#endif
	}
	else	//탈장.
	{
		Sts->IRoAlm.PD0Fail = NORMAL;
		Sts->IRoAlm.LD0Fail = NORMAL;
		Sts->IRoAlm.PD0LowerLmt = NORMAL;
		//Sts->Opt0Alarm.Data = NORMAL;

		Sts->PD0Pwr = 0xB0;		// -40dBm
	}

	if((BitRead(Sts->SfpInsertExt0, 7) == 0) && (BitRead(Sts->SfpInsertExt0, 6) == 0))		//실장
	{
		Sts->IRoAlm.ExtPD0LowerLmt = LowLimitCheck(Sts->ExtPD0Pwr, Sts->ExtPD0PwrLowerLmt, 4, Sts->IRoAlm.ExtPD0LowerLmt);		//2dB

		//LOS & LOF 동시 발생 시
			 if ((Sts->ExtOpt0Alarm.Lof == ALARM)  && (Sts->ExtOpt0Alarm.Los == ALARM)) 	Sts->IRoAlm.ExtPD0Fail = ALARM;
		else if ((Sts->ExtOpt0Alarm.Lof == NORMAL) && (Sts->ExtOpt0Alarm.Los == NORMAL)) 	Sts->IRoAlm.ExtPD0Fail = NORMAL;

		//LD Bias 알람 시 발생
		if (Sts->ExtOpt0Alarm.LDBais) Sts->IRoAlm.ExtLD0Fail = ALARM;
		else 						  Sts->IRoAlm.ExtLD0Fail = NORMAL;
	}
	else	//탈장.
	{
		Sts->IRoAlm.ExtPD0Fail = NORMAL;
		Sts->IRoAlm.ExtLD0Fail = NORMAL;
		Sts->IRoAlm.ExtPD0LowerLmt = NORMAL;
		//Sts->ExtOpt0Alarm.Data = NORMAL;

		Sts->ExtPD0Pwr = 0xB0;		// -40dBm
	}


	//Digital Board Alarm Check
	
	//1) 알람 발생: Digital Optic 모듈에서 발생
	//가. Unlock시 발생(10MHz & 125MHz & 400MHz)
	//나. 단독 LOS/LOF 발생 시(PD 알람 시에는 마스크)
	//2) 알람 해제: 정상 동작 시 해제

#ifdef NEVER
	if (DebugCheckFunc(DEBUG_3TH_DIG_ALM_TEST, DEBUG_2ND_TX_ENABLE))
	{
		Sts->Opt0Alarm.Lof = ALARM;
	}
#endif /* NEVER */
		
	if ((Sts->IRoAlm.PD0Fail == ALARM) || (Sts->IRoAlm.ExtPD0Fail == ALARM))
	{
		//PD 알람 시에는 마스크
		
		if (g_SysSts->SDSts.SdStep_DigBD != _ShutDown) Sts->IRoAlm.DigtalBDFail = NORMAL;

		g_SysSts->AlmSts.SDDigitalBDAlarm = NORMAL;
	}
	else
	{
		if ((Sts->Opt0Alarm.Unlock_400Mhz) || (Sts->Opt0Alarm.Unlock_187Mhz) || (Sts->Opt0Alarm.Unlock_10Mhz) || (Sts->Opt0Alarm.DacClock) ||
			(Sts->DigLock_FpgaDcmCore[DTU_SISO] == ALARM) )
		{
			Sts->IRoAlm.DigtalBDFail = ALARM;
			g_SysSts->AlmSts.SDDigitalBDAlarm = ALARM;
		}
		else if (((Sts->Opt0Alarm.Lof == ALARM) && (Sts->Opt0Alarm.Los == ALARM)) || 
				 ((Sts->ExtOpt0Alarm.Lof == ALARM) && (Sts->ExtOpt0Alarm.Los == ALARM)) )
		{
			//ALARM 발생 아님.
		}
		else if (Sts->Opt0Alarm.Lof == ALARM)//((Sts->Opt0Alarm.Lof == ALARM))// || (Sts->ExtOpt0Alarm.Lof == ALARM))
		{
			Sts->IRoAlm.DigtalBDFail = ALARM;
			g_SysSts->AlmSts.SDDigitalBDAlarm = ALARM;
		}
		else if ((Sts->Opt0Alarm.Los == ALARM))// || (Sts->ExtOpt0Alarm.Los == ALARM))
		{
			Sts->IRoAlm.DigtalBDFail = ALARM;
			g_SysSts->AlmSts.SDDigitalBDAlarm = ALARM;
		}
		else
		{
			if (g_SysSts->SDSts.SdStep_DigBD != _ShutDown) Sts->IRoAlm.DigtalBDFail = NORMAL;

			g_SysSts->AlmSts.SDDigitalBDAlarm = NORMAL;
		}
	}

	if (DebugCheckFunc(DEBUG_3TH_DIG_PD_ALM, DEBUG_2ND_RX_ENABLE)) 
	{
		fw_dbgf( D_COM_CK, VT_BLUE "PD0Fail[%d], ExtPD0Fail[%d], DigtalBDFail[%d]\n" VT_END, Sts->IRoAlm.PD0Fail, Sts->IRoAlm.ExtPD0Fail, Sts->IRoAlm.DigtalBDFail);
		fw_dbgf( D_COM_CK, VT_BLUE "Opt0Alarm[0x%x], ExtOpt0Alarm[%d], DigLock_FpgaDcmCore[%d]\n" VT_END, Sts->Opt0Alarm.Data, Sts->ExtOpt0Alarm.Data, Sts->DigLock_FpgaDcmCore[DTU_SISO]);
		fw_dbgf( D_COM_CK, VT_BLUE "SdStep_DigBD[%d], SDDigitalBDAlarm[%d], DigtalBDFail[%d]\n" VT_END, g_SysSts->SDSts.SdStep_DigBD, g_SysSts->AlmSts.SDDigitalBDAlarm, Sts->IRoAlm.DigtalBDFail);
	}	

	// Temperature
	CurrentAlarm = HighLimitCheck(Sts->CurrentTemp, Sts->TempUpperLmt, 6, Sts->IRoAlm.TempUpperLmt);
	Sts->IRoAlm.TempUpperLmt = LimitAlarmUpdate( CurrentAlarm, Sts->IRoAlm.TempUpperLmt, AlarmCnt++, 0);	//2016-06-27

	// Amp Fwd Out High/Low Limit Alarm 
	for ( i = 0; i < PAU_MAX; i++)
	{
		FwdOutAlmChkFunc(i, &AlarmCnt);
	}	

	//BIP Alarm
	BipUpDate();
	
	//Bip Mask
	//Main
	if ((Sts->IRoAlm.PD0Fail == ALARM) || (Sts->IRoAlm.PD0LowerLmt == ALARM) || (Sts->IRoAlm.DigtalBDFail == ALARM) || 
	    ((Sts->SfpInsertMain & 0xC0) != 0x00) || (Sts->IRoAlm.DigtalBDLinkFail == ALARM))
	{
		Sts->IRoAlm.Bip0Alarm = NORMAL;
		g_SysSts->BipSts.BipAlarmMaskFlag[BIP_INX_MAIN0] = TRUE;
		memset((INT8U *)&Sts->Bip0SumCnt, 0x00, 4);
	}	
	else
	{
		g_SysSts->BipSts.BipAlarmMaskFlag[BIP_INX_MAIN0]  = FALSE;
	}

	//Ext0
	if ((Sts->IRoAlm.ExtPD0Fail == ALARM) || (Sts->IRoAlm.ExtPD0LowerLmt == ALARM) || (Sts->IRoAlm.DigtalBDFail == ALARM) || 
		((Sts->SfpInsertExt0 & 0xC0) != 0x00) || (Sts->IRoAlm.DigtalBDLinkFail == ALARM))
	{
		Sts->IRoAlm.ExtBip0Alarm = NORMAL;
		g_SysSts->BipSts.BipAlarmMaskFlag[BIP_INX_EXT0] = TRUE;
		memset((INT8U *)&Sts->ExtBip0SumCnt, 0x00, 4);
	}		
	else
	{
		g_SysSts->BipSts.BipAlarmMaskFlag[BIP_INX_EXT0] = FALSE;
	}
#ifdef NEVER	//2016-08-26 check?
	//Ext1
	if ((Sts->IRoAlm.ExtPD1Fail == ALARM) || (Sts->IRoAlm.ExtPD1LowerLmt == ALARM) || (Sts->IRoAlm.DigtalBDFail == ALARM) || 
		((Sts->SfpInsertExt1 & 0xC0) != 0x00) || (Sts->IRoAlm.DigtalBDLinkFail == ALARM))
	{
		Sts->IRoAlm.ExtBip1Alarm = NORMAL;
		g_SysSts->BipSts.BipAlarmMaskFlag[BIP_INX_EXT1] = TRUE;
		memset((INT8U *)&Sts->ExtBip1SumCnt, 0x00, 4);
	}		
	else
	{
		g_SysSts->BipSts.BipAlarmMaskFlag[BIP_INX_EXT1] = FALSE;
	}	
	//Ext2
	if ((Sts->IRoAlm.ExtPD2Fail == ALARM) || (Sts->IRoAlm.ExtPD2LowerLmt == ALARM) || (Sts->IRoAlm.DigtalBDFail == ALARM) || 
		((Sts->SfpInsertExt2 & 0xC0) != 0x00) || (Sts->IRoAlm.DigtalBDLinkFail_M == ALARM))
	{
		Sts->IRoAlm.ExtBip2Alarm = NORMAL;
		g_SysSts->BipSts.BipAlarmMaskFlag[BIP_INX_EXT2] = TRUE;
		memset((INT8U *)&Sts->ExtBip2SumCnt, 0x00, 4);
	}		
	else
	{
		g_SysSts->BipSts.BipAlarmMaskFlag[BIP_INX_EXT2] = FALSE;
	}
	
#endif /* NEVER */
	//Clear 시키고 처음부터 다시 체크
	//Main
	if (g_SysSts->BipSts.BipAlarmMaskFlag[BIP_INX_MAIN0] != g_SysSts->BipSts.CurrBipAlarmMaskFlag[BIP_INX_MAIN0])
	{
		//초기화	
		g_SysSts->BipSts.CurrBipAlarm[BIP_INX_MAIN0] = ~(g_SysSts->BipSts.BipAlarm[BIP_INX_MAIN0]);
		g_SysSts->BipSts.BipSumTimeCntSetFlag[BIP_INX_MAIN0] = FALSE;
	
		g_SysSts->BipSts.CurrBipAlarmMaskFlag[BIP_INX_MAIN0] = g_SysSts->BipSts.BipAlarmMaskFlag[BIP_INX_MAIN0];
		Sts->IRoAlm.Bip0Alarm = NORMAL;

		memset((INT8U *)&Sts->Bip0SumCnt, 0x00, 4);
	}
	//Ext0
	if (g_SysSts->BipSts.BipAlarmMaskFlag[BIP_INX_EXT0] != g_SysSts->BipSts.CurrBipAlarmMaskFlag[BIP_INX_EXT0])
	{
		//초기화	
		g_SysSts->BipSts.CurrBipAlarm[BIP_INX_EXT0] = ~(g_SysSts->BipSts.BipAlarm[BIP_INX_EXT0]);
		g_SysSts->BipSts.BipSumTimeCntSetFlag[BIP_INX_EXT0] = FALSE;

		g_SysSts->BipSts.CurrBipAlarmMaskFlag[BIP_INX_EXT0] = g_SysSts->BipSts.BipAlarmMaskFlag[BIP_INX_EXT0];
		Sts->IRoAlm.ExtBip0Alarm = NORMAL;

		memset((INT8U *)&Sts->ExtBip0SumCnt, 0x00, 4);
	}
#ifdef NEVER	//2016-08-26 check?
	//Ext1
	if (g_SysSts->BipSts.BipAlarmMaskFlag[BIP_INX_EXT1] != g_SysSts->BipSts.CurrBipAlarmMaskFlag[BIP_INX_EXT1])
	{
		//초기화	
		g_SysSts->BipSts.CurrBipAlarm[BIP_INX_EXT1] = ~(g_SysSts->BipSts.BipAlarm[BIP_INX_EXT1]);
		g_SysSts->BipSts.BipSumTimeCntSetFlag[BIP_INX_EXT1] = FALSE;

		g_SysSts->BipSts.CurrBipAlarmMaskFlag[BIP_INX_EXT1] = g_SysSts->BipSts.BipAlarmMaskFlag[BIP_INX_EXT1];
		Sts->IRoAlm.ExtBip1Alarm = NORMAL;

		memset((INT8U *)&Sts->ExtBip1SumCnt, 0x00, 4);
	}
	//Ext2
	if (g_SysSts->BipSts.BipAlarmMaskFlag[BIP_INX_EXT2] != g_SysSts->BipSts.CurrBipAlarmMaskFlag[BIP_INX_EXT2])
	{
		//초기화	
		g_SysSts->BipSts.CurrBipAlarm[BIP_INX_EXT2] = ~(g_SysSts->BipSts.BipAlarm[BIP_INX_EXT2]);
		g_SysSts->BipSts.BipSumTimeCntSetFlag[BIP_INX_EXT2] = FALSE;

		g_SysSts->BipSts.CurrBipAlarmMaskFlag[BIP_INX_EXT2] = g_SysSts->BipSts.BipAlarmMaskFlag[BIP_INX_EXT2];
		Sts->IRoAlm.ExtBip2Alarm = NORMAL;

		memset((INT8U *)&Sts->ExtBip2SumCnt, 0x00, 4);
	}
#endif /* NEVER */


		//2021-09-24
	// Rssi High Limit Alarm 
	for ( i = 0; i < PAU_MAX; i++)
	{
		RssiHighAlarmChk(i, &AlarmCnt);
	}	

	RssiHighAlarmChk(PAU_3G_S_PATH_INX, &AlarmCnt);	//2021-09-24:11-25
	RssiHighAlarmChk(PAU_3G_M_PATH_INX, &AlarmCnt);	//2021-09-24:11-25
	
	RssiHighAlarmChk(PAU_LTE26_10M_S_PATH_INX, &AlarmCnt);
	RssiHighAlarmChk(PAU_LTE26_10M_M_PATH_INX, &AlarmCnt);
	
	//2025 pncr 25-12-03
	PayloadOffNotiCheck(&AlarmCnt);

}


//2021-09-24
INT16S RvsPwrChange(INT8S *SrcData) 
{
	INT16S _0_1dB_Limit = 0;
	
	_0_1dB_Limit = (INT16S)SrcData[0] *10L;
	_0_1dB_Limit += (INT16S)SrcData[1];
	
	return _0_1dB_Limit;
}

#define UL_GAIN		400		//40.0 dB 0.1Step		//2021-09-24:11-25
//2021-09-24:11-25
#define RSSI_LOW_PWR	-850	//-85.0dBm	//2022-02-24
#define RSSI_REF_PWR	-1000	//-100.0dBm	//2022-02-24



void RssiHighAlarmChk(INT8U AmpInx, INT8U *AlarmCnt)
{
	INT8U  CurrentAlarm = 0;
	INT8U  HighLmtAlm  = NORMAL;
	INT8U  AmpUseInx  = 0;
	INT16S _0_1dB_Power = 0;
	INT16S _0_1dB_Limit = 0;
	INT16U ContinuTime = WORD(g_IRoSts->Rssi_High_ContinueTime[0], g_IRoSts->Rssi_High_ContinueTime[1])*2;	//*2 : 500mSec
	INT8U  AmpUse = _UNUSE;		//2022-02-24
	
	AmpUseInx = AmpInx;
	switch(AmpInx)
	{
		case PAU_3G_S_PATH_INX:
			if (RvsDigInPwrCal((INT8S *)&g_IRoSts->Rvs0DigInPwr.Wcdma[0]) <= RSSI_LOW_PWR) _0_1dB_Power = RSSI_REF_PWR;		//2022-02-24
			else _0_1dB_Power = RvsDigInPwrCal((INT8S *)&g_IRoSts->Rvs0DigInPwr.Wcdma[0]) - (UL_GAIN - (g_IRoSts->Rvs0Attn.WLte21_S*5) - (g_IRoSts->AmpStsRvs0AlcAttn.WLte21_S*5));		// *5 = 0.5 -> 0.1Step
			if (_0_1dB_Power <= RSSI_REF_PWR) _0_1dB_Power = RSSI_REF_PWR;							//2022-02-24
			_0dot1dB_16SToIntegerdotDecimal(_0_1dB_Power, (INT8U *)&g_IRoSts->Rssi_3G_S[0]);
			_0_1dB_Limit = RvsPwrChange((INT8S *)&g_IRoSts->Rssi_High_3G_S[0]);
			HighLmtAlm	 = g_IRoSts->IRoAlm.Rssi_High_3G_S;
			AmpUseInx = PAU_WLTE21_S_INX;
			AmpUse = g_IRoSts->WcdmaUse;	//2022-02-24
		break;	
		case PAU_LTE21_S_PATH_INX:
			if (RvsDigInPwrCal((INT8S *)&g_IRoSts->Rvs0DigInPwr.Lte21[0]) <= RSSI_LOW_PWR) _0_1dB_Power = RSSI_REF_PWR;		//2022-02-24
			else _0_1dB_Power = RvsDigInPwrCal((INT8S *)&g_IRoSts->Rvs0DigInPwr.Lte21[0]) - (UL_GAIN - (g_IRoSts->Rvs0Attn.WLte21_S*5) - (g_IRoSts->AmpStsRvs0AlcAttn.WLte21_S*5));		// *5 = 0.5 -> 0.1Step
			if (_0_1dB_Power <= RSSI_REF_PWR) _0_1dB_Power = RSSI_REF_PWR;							//2022-02-24
			_0dot1dB_16SToIntegerdotDecimal(_0_1dB_Power, (INT8U *)&g_IRoSts->Rssi_Lte21_S[0]);
			_0_1dB_Limit = RvsPwrChange((INT8S *)&g_IRoSts->Rssi_High_Lte21_S[0]);
			HighLmtAlm	 = g_IRoSts->IRoAlm.Rssi_High_Lte21_S;
			AmpUseInx = PAU_WLTE21_S_INX;
			AmpUse = g_IRoSts->Lte21SisoUse;	//2022-02-24
		break;
		case PAU_2G_LTE08_S_INX:
			if (RvsDigInPwrCal((INT8S *)&g_IRoSts->Rvs0DigInPwr.Lte08[0]) <= RSSI_LOW_PWR) _0_1dB_Power = RSSI_REF_PWR;		//2022-02-24
			else _0_1dB_Power = RvsDigInPwrCal((INT8S *)&g_IRoSts->Rvs0DigInPwr.Lte08[0]) - (UL_GAIN - (g_IRoSts->Rvs0Attn._2G_Lte08_S*5) - (g_IRoSts->AmpStsRvs0AlcAttn._2G_Lte08_S*5));		// *5 = 0.5 -> 0.1Step
			if (_0_1dB_Power <= RSSI_REF_PWR) _0_1dB_Power = RSSI_REF_PWR;							//2022-02-24
			_0dot1dB_16SToIntegerdotDecimal(_0_1dB_Power, (INT8U *)&g_IRoSts->Rssi_Lte08_S[0]);
			//_0_1dB_Power = RvsPwrChange((INT8S *)&g_IRoSts->Rssi_Lte08_S[0]);
			_0_1dB_Limit = RvsPwrChange((INT8S *)&g_IRoSts->Rssi_High_Lte08_S[0]);
			HighLmtAlm	 = g_IRoSts->IRoAlm.Rssi_High_Lte08_S;

			AmpUse = AmpUseFlagReturnFunc(AmpUseInx);	//2022-02-24
		break;
		case PAU_LTE18_S_INX:
			if (RvsDigInPwrCal((INT8S *)&g_IRoSts->Rvs0DigInPwr.Lte18[0]) <= RSSI_LOW_PWR) _0_1dB_Power = RSSI_REF_PWR;		//2022-02-24
			else _0_1dB_Power = RvsDigInPwrCal((INT8S *)&g_IRoSts->Rvs0DigInPwr.Lte18[0]) - (UL_GAIN - (g_IRoSts->Rvs0Attn.Lte18_S*5) - (g_IRoSts->AmpStsRvs0AlcAttn.Lte18_S*5));		// *5 = 0.5 -> 0.1Step
			if (_0_1dB_Power <= RSSI_REF_PWR) _0_1dB_Power = RSSI_REF_PWR;							//2022-02-24
			_0dot1dB_16SToIntegerdotDecimal(_0_1dB_Power, (INT8U *)&g_IRoSts->Rssi_Lte18_S[0]);
			//_0_1dB_Power = RvsPwrChange((INT8S *)&g_IRoSts->Rssi_Lte18_S[0]);
			_0_1dB_Limit = RvsPwrChange((INT8S *)&g_IRoSts->Rssi_High_Lte18_S[0]);
			HighLmtAlm	 = g_IRoSts->IRoAlm.Rssi_High_Lte18_S;
			AmpUse = AmpUseFlagReturnFunc(AmpUseInx);	//2022-02-24
		break;		
		case PAU_LTE26_S_INX:
			if (RvsDigInPwrCal((INT8S *)&g_IRoSts->Rvs0DigInPwr.Lte26_20M[0]) <= RSSI_LOW_PWR) _0_1dB_Power = RSSI_REF_PWR;		//2022-02-24
			else _0_1dB_Power = RvsDigInPwrCal((INT8S *)&g_IRoSts->Rvs0DigInPwr.Lte26_20M[0]) - (UL_GAIN - (g_IRoSts->Rvs0Attn.Lte26_20M_S*5) - (g_IRoSts->AmpStsRvs0AlcAttn.Lte26_20M_S*5));		// *5 = 0.5 -> 0.1Step
			if (_0_1dB_Power <= RSSI_REF_PWR) _0_1dB_Power = RSSI_REF_PWR;							//2022-02-24
			_0dot1dB_16SToIntegerdotDecimal(_0_1dB_Power, (INT8U *)&g_IRoSts->Rssi_Lte26_20M_S[0]);
			//_0_1dB_Power = RvsPwrChange((INT8S *)&g_IRoSts->Rssi_Lte26_20M_S[0]);
			_0_1dB_Limit = RvsPwrChange((INT8S *)&g_IRoSts->Rssi_High_Lte26_20M_S[0]);
			HighLmtAlm	 = g_IRoSts->IRoAlm.Rssi_High_Lte26_20M_S;
			AmpUse = AmpUseFlagReturnFunc(AmpUseInx);	//2022-02-24
		break;
		case PAU_LTE26_10M_S_PATH_INX:
			if (RvsDigInPwrCal((INT8S *)&g_IRoSts->Rvs0DigInPwr.Lte26_10M[0]) <= RSSI_LOW_PWR) _0_1dB_Power = RSSI_REF_PWR;		//2022-02-24
			else _0_1dB_Power = RvsDigInPwrCal((INT8S *)&g_IRoSts->Rvs0DigInPwr.Lte26_10M[0]) - (UL_GAIN - (g_IRoSts->Rvs1Attn.Lte26_10M_S*5) - (g_IRoSts->AmpStsRvs1AlcAttn.Lte26_10M_S*5));		// *5 = 0.5 -> 0.1Step
			if (_0_1dB_Power <= RSSI_REF_PWR) _0_1dB_Power = RSSI_REF_PWR;							//2022-02-24
			_0dot1dB_16SToIntegerdotDecimal(_0_1dB_Power, (INT8U *)&g_IRoSts->Rssi_Lte26_10M_S[0]);
			//_0_1dB_Power = RvsPwrChange((INT8S *)&g_IRoSts->Rssi_Lte26_10M_S[0]);
			_0_1dB_Limit = RvsPwrChange((INT8S *)&g_IRoSts->Rssi_High_Lte26_10M_S[0]);
			HighLmtAlm	 = g_IRoSts->IRoAlm.Rssi_High_Lte26_10M_S;
			AmpUseInx = PAU_LTE26_S_INX;
			AmpUse = AmpUseFlagReturnFunc(AmpUseInx);	//2022-02-24
		break;
		case PAU_3G_M_PATH_INX:
			if (RvsDigInPwrCal((INT8S *)&g_IRoSts->Rvs1DigInPwr.Wcdma[0]) <= RSSI_LOW_PWR) _0_1dB_Power = RSSI_REF_PWR;		//2022-02-24
			else _0_1dB_Power = RvsDigInPwrCal((INT8S *)&g_IRoSts->Rvs1DigInPwr.Wcdma[0]) - (UL_GAIN - (g_IRoSts->Rvs0Attn.WLte21_M*5) - (g_IRoSts->AmpStsRvs0AlcAttn.WLte21_M*5));		// *5 = 0.5 -> 0.1Step
			if (_0_1dB_Power <= RSSI_REF_PWR) _0_1dB_Power = RSSI_REF_PWR;							//2022-02-24
			_0dot1dB_16SToIntegerdotDecimal(_0_1dB_Power, (INT8U *)&g_IRoSts->Rssi_3G_M[0]);
			//_0_1dB_Power = RvsPwrChange((INT8S *)&g_IRoSts->Rssi_3G_M[0]);
			_0_1dB_Limit = RvsPwrChange((INT8S *)&g_IRoSts->Rssi_High_3G_M[0]);
			HighLmtAlm	 = g_IRoSts->IRoAlm.Rssi_High_3G_M;
			AmpUseInx = PAU_WLTE21_M_INX;
			
			AmpUse = g_IRoSts->WcdmaUse;	//2022-02-24
		break;			
		case PAU_LTE21_M_PATH_INX:
			if (RvsDigInPwrCal((INT8S *)&g_IRoSts->Rvs1DigInPwr.Lte21[0]) <= RSSI_LOW_PWR) _0_1dB_Power = RSSI_REF_PWR;		//2022-02-24
			else _0_1dB_Power = RvsDigInPwrCal((INT8S *)&g_IRoSts->Rvs1DigInPwr.Lte21[0]) - (UL_GAIN - (g_IRoSts->Rvs0Attn.WLte21_M*5) - (g_IRoSts->AmpStsRvs0AlcAttn.WLte21_M*5));		// *5 = 0.5 -> 0.1Step
			if (_0_1dB_Power <= RSSI_REF_PWR) _0_1dB_Power = RSSI_REF_PWR;							//2022-02-24
			_0dot1dB_16SToIntegerdotDecimal(_0_1dB_Power, (INT8U *)&g_IRoSts->Rssi_Lte21_M[0]);
			//_0_1dB_Power = RvsPwrChange((INT8S *)&g_IRoSts->Rssi_Lte21_M[0]);
			_0_1dB_Limit = RvsPwrChange((INT8S *)&g_IRoSts->Rssi_High_Lte21_M[0]);
			HighLmtAlm	 = g_IRoSts->IRoAlm.Rssi_High_Lte21_M;
			AmpUseInx = PAU_WLTE21_M_INX;
			AmpUse = AmpUseFlagReturnFunc(AmpUseInx);	//2022-02-24
		break;
		case PAU_LTE08_M_INX:
			if (RvsDigInPwrCal((INT8S *)&g_IRoSts->Rvs1DigInPwr.Lte08[0]) <= RSSI_LOW_PWR) _0_1dB_Power = RSSI_REF_PWR;		//2022-02-24
			else _0_1dB_Power = RvsDigInPwrCal((INT8S *)&g_IRoSts->Rvs1DigInPwr.Lte08[0]) - (UL_GAIN - (g_IRoSts->Rvs0Attn.Lte08_M*5) - (g_IRoSts->AmpStsRvs0AlcAttn.Lte08_M*5));		// *5 = 0.5 -> 0.1Step
			if (_0_1dB_Power <= RSSI_REF_PWR) _0_1dB_Power = RSSI_REF_PWR;							//2022-02-24
			_0dot1dB_16SToIntegerdotDecimal(_0_1dB_Power, (INT8U *)&g_IRoSts->Rssi_Lte08_M[0]);
			//_0_1dB_Power = RvsPwrChange((INT8S *)&g_IRoSts->Rssi_Lte08_M[0]);
			_0_1dB_Limit = RvsPwrChange((INT8S *)&g_IRoSts->Rssi_High_Lte08_M[0]);
			HighLmtAlm	 = g_IRoSts->IRoAlm.Rssi_High_Lte08_M;
			AmpUse = AmpUseFlagReturnFunc(AmpUseInx);	//2022-02-24
		break;
		case PAU_LTE18_M_INX:
			if (RvsDigInPwrCal((INT8S *)&g_IRoSts->Rvs1DigInPwr.Lte18[0]) <= RSSI_LOW_PWR) _0_1dB_Power = RSSI_REF_PWR;		//2022-02-24
			else _0_1dB_Power = RvsDigInPwrCal((INT8S *)&g_IRoSts->Rvs1DigInPwr.Lte18[0]) - (UL_GAIN - (g_IRoSts->Rvs0Attn.Lte18_M*5) - (g_IRoSts->AmpStsRvs0AlcAttn.Lte18_M*5));		// *5 = 0.5 -> 0.1Step
			if (_0_1dB_Power <= RSSI_REF_PWR) _0_1dB_Power = RSSI_REF_PWR;							//2022-02-24
			_0dot1dB_16SToIntegerdotDecimal(_0_1dB_Power, (INT8U *)&g_IRoSts->Rssi_Lte18_M[0]);
			//_0_1dB_Power = RvsPwrChange((INT8S *)&g_IRoSts->Rssi_Lte18_M[0]);
			_0_1dB_Limit = RvsPwrChange((INT8S *)&g_IRoSts->Rssi_High_Lte18_M[0]);
			HighLmtAlm	 = g_IRoSts->IRoAlm.Rssi_High_Lte18_M;
			AmpUse = AmpUseFlagReturnFunc(AmpUseInx);	//2022-02-24
		break;		
		case PAU_LTE26_M_INX:
			if (RvsDigInPwrCal((INT8S *)&g_IRoSts->Rvs1DigInPwr.Lte26_20M[0]) <= RSSI_LOW_PWR) _0_1dB_Power = RSSI_REF_PWR;		//2022-02-24
			else _0_1dB_Power = RvsDigInPwrCal((INT8S *)&g_IRoSts->Rvs1DigInPwr.Lte26_20M[0]) - (UL_GAIN - (g_IRoSts->Rvs0Attn.Lte26_20M_M*5) - (g_IRoSts->AmpStsRvs0AlcAttn.Lte26_20M_M*5));		// *5 = 0.5 -> 0.1Step
			if (_0_1dB_Power <= RSSI_REF_PWR) _0_1dB_Power = RSSI_REF_PWR;							//2022-02-24
			_0dot1dB_16SToIntegerdotDecimal(_0_1dB_Power, (INT8U *)&g_IRoSts->Rssi_Lte26_20M_M[0]);
			//_0_1dB_Power = RvsPwrChange((INT8S *)&g_IRoSts->Rssi_Lte26_20M_M[0]);
			_0_1dB_Limit = RvsPwrChange((INT8S *)&g_IRoSts->Rssi_High_Lte26_20M_M[0]);
			HighLmtAlm	 = g_IRoSts->IRoAlm.Rssi_High_Lte26_20M_M;
			AmpUse = AmpUseFlagReturnFunc(AmpUseInx);	//2022-02-24
		break;
		case PAU_LTE26_10M_M_PATH_INX:
			if (RvsDigInPwrCal((INT8S *)&g_IRoSts->Rvs1DigInPwr.Lte26_10M[0]) <= RSSI_LOW_PWR) _0_1dB_Power = RSSI_REF_PWR;		//2022-02-24
			else _0_1dB_Power = RvsDigInPwrCal((INT8S *)&g_IRoSts->Rvs1DigInPwr.Lte26_10M[0]) - (UL_GAIN - (g_IRoSts->Rvs1Attn.Lte26_10M_M*5) - (g_IRoSts->AmpStsRvs1AlcAttn.Lte26_10M_M*5));		// *5 = 0.5 -> 0.1Step
			if (_0_1dB_Power <= RSSI_REF_PWR) _0_1dB_Power = RSSI_REF_PWR;							//2022-02-24
			_0dot1dB_16SToIntegerdotDecimal(_0_1dB_Power, (INT8U *)&g_IRoSts->Rssi_Lte26_10M_M[0]);
			//_0_1dB_Power = RvsPwrChange((INT8S *)&g_IRoSts->Rssi_Lte26_10M_M[0]);
			_0_1dB_Limit = RvsPwrChange((INT8S *)&g_IRoSts->Rssi_High_Lte26_10M_M[0]);
			HighLmtAlm	 = g_IRoSts->IRoAlm.Rssi_High_Lte26_10M_M;
			AmpUseInx = PAU_LTE26_M_INX;
			AmpUse = AmpUseFlagReturnFunc(AmpUseInx);	//2022-02-24
		break;
		
		default:
			return;
		break;

	}		

	if (DebugCheckFunc(DEBUG_3TH_RSSI, DEBUG_2ND_TX_ENABLE))	//2022-02-24
	{
		fw_dbgf( D_TH_CK, VT_GREEN	"PAU[%d], UseInx[%d], ContinuTime[%d], AmpUse[%d]\n" VT_END, AmpInx, AmpUseInx, ContinuTime, AmpUse);
		fw_dbgf( D_TH_CK, VT_YELLOW	"_0_1dB_Power[%d] H.Lmt[%d] Claer[%d]\n" VT_END,  _0_1dB_Power, _0_1dB_Limit, g_SysSts->RssiAlmClearFlag[AmpInx]);
	}	
	
	if ( (AmpUse == _USE) && ( (g_IRoSts->Rssi_High_Mode == Alarm_Enable) || (g_IRoSts->Rssi_High_Mode == Reset_Enable) ) )		//2022-02-24
	{
		if (g_SysSts->AmpSts.Pau1stRecv[AmpUseInx] == TRUE)
		{
			//High Lmt Alarm Check
			CurrentAlarm = HighLimitCheck(_0_1dB_Power, _0_1dB_Limit, 20, HighLmtAlm);		//2021-09-24 : 10-15

			if (g_SysSts->RssiAlmClearFlag[AmpInx] == TRUE)			//2021-12-20 cs parksc			if (CurrentAlarm == NORMAL)	//2021-09-24 : 10-15
			{	
				HighLmtAlm = NORMAL; 
				g_SysSts->RssiAlmClearFlag[AmpInx] = FALSE; 		//2021-12-20 cs parksc		
				g_SysSts->RssiLimitAlarmCnt[AmpInx] = 0;	//clear		//2022-02-24
				g_SysSts->RssiPayLoadCtrlSts[AmpInx] = RSSI_PAYLOAD_RECOVERY_WAIT_TIME + 1;			//2022-03-10
				g_SysSts->CurrRssiHighAlm[AmpInx] = 0xFF; 									//2022-03-10
			}
			else if (HighLmtAlm == NORMAL)							//2021-12-20 cs parksc	
				HighLmtAlm = RssiLimitAlarmUpdate( CurrentAlarm, HighLmtAlm, AmpInx, ContinuTime);	//2022-02-24

			if (DebugCheckFunc(DEBUG_3TH_RSSI, DEBUG_2ND_TX_ENABLE))			//2022-02-24
				fw_dbgf( D_TH_CK, VT_CYAN	"CurrentAlarm[%d], HighLmtAlm[%d], AlmInx[%d], AlmCnt[%d]\n" VT_END, CurrentAlarm, HighLmtAlm, AmpInx, g_SysSts->RssiLimitAlarmCnt[AmpInx]);

			if (g_IRoSts->Rssi_High_Mode == Reset_Enable)
			{
				if (g_SysSts->CurrRssiHighAlm[AmpInx] != HighLmtAlm)
				{
					g_SysSts->CurrRssiHighAlm[AmpInx] = HighLmtAlm;

					if (HighLmtAlm == ALARM)  //Payload OFF
						g_SysSts->RssiPayLoadCtrlSts[AmpInx] = OFF;
					else
						g_SysSts->RssiPayLoadCtrlSts[AmpInx]++;// = ON;
						
					switch(AmpInx)		
					{
						case PAU_3G_S_PATH_INX:		
							if (HighLmtAlm == ALARM)	//Payload OFF
							{
								BitSet(g_SysSts->OduSts.PayloadOnOff.Data[0], PAYLOAD_3G_S);
								BitSet(g_IRoSts->RvsSpuriousPayloadUse.PayLoadOff.Data[0], PAYLOAD_3G_S);
							}
							else	//Payload ON
							{
								BitRst(g_SysSts->OduSts.PayloadOnOff.Data[0], PAYLOAD_3G_S);
								BitRst(g_IRoSts->RvsSpuriousPayloadUse.PayLoadOff.Data[0], PAYLOAD_3G_S);
							}
						break;					
						case PAU_LTE21_S_PATH_INX:		
							if (HighLmtAlm == ALARM)	//Payload OFF
							{
								//BitSet(g_SysSts->OduSts.PayloadOnOff.Data[0], PAYLOAD_3G_S);
								//BitSet(g_IRoSts->RvsSpuriousPayloadUse.PayLoadOff.Data[0], PAYLOAD_3G_S);
								BitSet(g_SysSts->OduSts.PayloadOnOff.Data[0], PAYLOAD_LTE21_S);
								BitSet(g_IRoSts->RvsSpuriousPayloadUse.PayLoadOff.Data[0], PAYLOAD_LTE21_S);
							}
							else	//Payload ON
							{
								//BitRst(g_SysSts->OduSts.PayloadOnOff.Data[0], PAYLOAD_3G_S);
								//BitRst(g_IRoSts->RvsSpuriousPayloadUse.PayLoadOff.Data[0], PAYLOAD_3G_S);
								BitRst(g_SysSts->OduSts.PayloadOnOff.Data[0], PAYLOAD_LTE21_S);
								BitRst(g_IRoSts->RvsSpuriousPayloadUse.PayLoadOff.Data[0], PAYLOAD_LTE21_S);
							}
						break;
						case PAU_LTE08_S_PATH_INX:		
							if (HighLmtAlm == ALARM)	//Payload OFF
							{
								BitSet(g_SysSts->OduSts.PayloadOnOff.Data[0], PAYLOAD_2G_S);
								BitSet(g_IRoSts->RvsSpuriousPayloadUse.PayLoadOff.Data[0], PAYLOAD_2G_S);
								BitSet(g_SysSts->OduSts.PayloadOnOff.Data[0], PAYLOAD_LTE08_S);
								BitSet(g_IRoSts->RvsSpuriousPayloadUse.PayLoadOff.Data[0], PAYLOAD_LTE08_S);
							}
							else	//Payload ON
							{
								BitRst(g_SysSts->OduSts.PayloadOnOff.Data[0], PAYLOAD_2G_S);
								BitRst(g_IRoSts->RvsSpuriousPayloadUse.PayLoadOff.Data[0], PAYLOAD_2G_S);
								BitRst(g_SysSts->OduSts.PayloadOnOff.Data[0], PAYLOAD_LTE08_S);
								BitRst(g_IRoSts->RvsSpuriousPayloadUse.PayLoadOff.Data[0], PAYLOAD_LTE08_S);
							}					
						break;
						case PAU_LTE18_S_PATH_INX:		
							if (HighLmtAlm == ALARM)	//Payload OFF
							{
								BitSet(g_SysSts->OduSts.PayloadOnOff.Data[0], PAYLOAD_LTE18_S);
								BitSet(g_IRoSts->RvsSpuriousPayloadUse.PayLoadOff.Data[0], PAYLOAD_LTE18_S);
							}
							else	//Payload ON
							{
								BitRst(g_SysSts->OduSts.PayloadOnOff.Data[0], PAYLOAD_LTE18_S);
								BitRst(g_IRoSts->RvsSpuriousPayloadUse.PayLoadOff.Data[0], PAYLOAD_LTE18_S);
							}					
						break;
						case PAU_LTE26_S_PATH_INX:		
							if (HighLmtAlm == ALARM)	//Payload OFF
							{
								BitSet(g_SysSts->OduSts.PayloadOnOff.Data[0], PAYLOAD_LTE26_20M_S);
								BitSet(g_IRoSts->RvsSpuriousPayloadUse.PayLoadOff.Data[0], PAYLOAD_LTE26_20M_S);
							}
							else	//Payload ON
							{
								BitRst(g_SysSts->OduSts.PayloadOnOff.Data[0], PAYLOAD_LTE26_20M_S);
								BitRst(g_IRoSts->RvsSpuriousPayloadUse.PayLoadOff.Data[0], PAYLOAD_LTE26_20M_S);
							}					
						break;
						case PAU_LTE26_10M_S_PATH_INX:		
							if (HighLmtAlm == ALARM)	//Payload OFF
							{
								BitSet(g_SysSts->OduSts.PayloadOnOff.Data[0], PAYLOAD_LTE26_10M_S);
								BitSet(g_IRoSts->RvsSpuriousPayloadUse.PayLoadOff.Data[0], PAYLOAD_LTE26_10M_S);
							}
							else	//Payload ON
							{
								BitRst(g_SysSts->OduSts.PayloadOnOff.Data[0], PAYLOAD_LTE26_10M_S);
								BitRst(g_IRoSts->RvsSpuriousPayloadUse.PayLoadOff.Data[0], PAYLOAD_LTE26_10M_S);
							}						
						break;
						case PAU_3G_M_PATH_INX:		
							if (HighLmtAlm == ALARM)	//Payload OFF
							{
								BitSet(g_SysSts->OduSts.PayloadOnOff.Data[1], PAYLOAD_3G_S);				//_S: OK
								BitSet(g_IRoSts->RvsSpuriousPayloadUse.PayLoadOff.Data[1], PAYLOAD_3G_S);
							}
							else	//Payload ON
							{
								BitRst(g_SysSts->OduSts.PayloadOnOff.Data[1], PAYLOAD_3G_S);
								BitRst(g_IRoSts->RvsSpuriousPayloadUse.PayLoadOff.Data[1], PAYLOAD_3G_S);
							}
						break;
						case PAU_LTE21_M_PATH_INX:		
							if (HighLmtAlm == ALARM)	//Payload OFF
							{
								//BitSet(g_SysSts->OduSts.PayloadOnOff.Data[1], PAYLOAD_3G_S);				//_S: OK
								//BitSet(g_IRoSts->RvsSpuriousPayloadUse.PayLoadOff.Data[1], PAYLOAD_3G_S);
								BitSet(g_SysSts->OduSts.PayloadOnOff.Data[1], PAYLOAD_LTE21_S);
								BitSet(g_IRoSts->RvsSpuriousPayloadUse.PayLoadOff.Data[1], PAYLOAD_LTE21_S);
							}
							else	//Payload ON
							{
								//BitRst(g_SysSts->OduSts.PayloadOnOff.Data[1], PAYLOAD_3G_S);
								//BitRst(g_IRoSts->RvsSpuriousPayloadUse.PayLoadOff.Data[1], PAYLOAD_3G_S);
								BitRst(g_SysSts->OduSts.PayloadOnOff.Data[1], PAYLOAD_LTE21_S);
								BitRst(g_IRoSts->RvsSpuriousPayloadUse.PayLoadOff.Data[1], PAYLOAD_LTE21_S);
							}
						break;
						case PAU_LTE08_M_PATH_INX:		
							if (HighLmtAlm == ALARM)	//Payload OFF
							{
								BitSet(g_SysSts->OduSts.PayloadOnOff.Data[1], PAYLOAD_LTE08_S);					//_S: OK
								BitSet(g_IRoSts->RvsSpuriousPayloadUse.PayLoadOff.Data[1], PAYLOAD_LTE08_S);
							}
							else	//Payload ON
							{
								BitRst(g_SysSts->OduSts.PayloadOnOff.Data[1], PAYLOAD_2G_S);
								BitRst(g_IRoSts->RvsSpuriousPayloadUse.PayLoadOff.Data[1], PAYLOAD_2G_S);	
								BitRst(g_SysSts->OduSts.PayloadOnOff.Data[1], PAYLOAD_LTE08_S);
								BitRst(g_IRoSts->RvsSpuriousPayloadUse.PayLoadOff.Data[1], PAYLOAD_LTE08_S);
							}					
						break;
						case PAU_LTE18_M_PATH_INX:		
							if (HighLmtAlm == ALARM)	//Payload OFF
							{
								BitSet(g_SysSts->OduSts.PayloadOnOff.Data[1], PAYLOAD_LTE18_S);					//_S: OK
								BitSet(g_IRoSts->RvsSpuriousPayloadUse.PayLoadOff.Data[1], PAYLOAD_LTE18_S);
							}
							else	//Payload ON
							{
								BitRst(g_SysSts->OduSts.PayloadOnOff.Data[1], PAYLOAD_LTE18_S);
								BitRst(g_IRoSts->RvsSpuriousPayloadUse.PayLoadOff.Data[1], PAYLOAD_LTE18_S);
							}					
						break;
						case PAU_LTE26_M_PATH_INX:		
							if (HighLmtAlm == ALARM)	//Payload OFF
							{
								BitSet(g_SysSts->OduSts.PayloadOnOff.Data[1], PAYLOAD_LTE26_20M_S);				//_S: OK
								BitSet(g_IRoSts->RvsSpuriousPayloadUse.PayLoadOff.Data[1], PAYLOAD_LTE26_20M_S);
							}
							else	//Payload ON
							{
								BitRst(g_SysSts->OduSts.PayloadOnOff.Data[1], PAYLOAD_LTE26_20M_S);
								BitRst(g_IRoSts->RvsSpuriousPayloadUse.PayLoadOff.Data[1], PAYLOAD_LTE26_20M_S);
							}					
						break;
						case PAU_LTE26_10M_M_PATH_INX:		
							if (HighLmtAlm == ALARM)	//Payload OFF
							{
								BitSet(g_SysSts->OduSts.PayloadOnOff.Data[1], PAYLOAD_LTE26_10M_S);				//_S: OK
								BitSet(g_IRoSts->RvsSpuriousPayloadUse.PayLoadOff.Data[1], PAYLOAD_LTE26_10M_S);
							}
							else	//Payload ON
							{
								BitRst(g_SysSts->OduSts.PayloadOnOff.Data[1], PAYLOAD_LTE26_10M_S);
								BitRst(g_IRoSts->RvsSpuriousPayloadUse.PayLoadOff.Data[1], PAYLOAD_LTE26_10M_S);
							}						
						break;
					}
				}

				if (HighLmtAlm != ALARM)  //Payload On
				{
					if (++g_SysSts->RssiPayLoadCtrlSts[AmpInx] >= RSSI_PAYLOAD_RECOVERY_WAIT_TIME)
					{
						g_SysSts->RssiPayLoadCtrlSts[AmpInx] = RSSI_PAYLOAD_RECOVERY_WAIT_TIME + 1;
					}
				}

				if (DebugCheckFunc(DEBUG_3TH_LIMIT_ALARM, DEBUG_2ND_TX_ENABLE))
				{
					fw_dbgf( D_TH_CK, VT_GREEN	"PAU[%s]\n" VT_END,Amp_str(AmpInx));
					fw_dbgf( D_TH_CK, VT_YELLOW	"_0_1dB_Power[%d] H.Lmt[%d]\n" VT_END,  _0_1dB_Power, _0_1dB_Limit);
					fw_dbgf( D_TH_CK, VT_YELLOW "PayLoadOnOff[%d], HighLmtAlm[%d,%d]\n" VT_END, g_SysSts->RssiPayLoadCtrlSts[AmpInx], HighLmtAlm, g_SysSts->CurrRssiHighAlm[AmpInx]);
				}	
			}
		}
		else
		{
			g_SysSts->CurrRssiHighAlm[AmpInx] = 0xFF; 
			g_SysSts->RssiPayLoadCtrlSts[AmpInx] = RSSI_PAYLOAD_RECOVERY_WAIT_TIME+1; 
		}
	}
	else
	{
		HighLmtAlm = NORMAL;
		g_SysSts->CurrRssiHighAlm[AmpInx] = 0xFF; 
		g_SysSts->RssiPayLoadCtrlSts[AmpInx] = RSSI_PAYLOAD_RECOVERY_WAIT_TIME+1;
		g_SysSts->RssiLimitAlarmCnt[AmpInx] = 0;	//clear		//2022-02-24
	}

	if (DebugCheckFunc(DEBUG_3TH_RSSI, DEBUG_2ND_TX_ENABLE))
		fw_dbgf( D_TH_CK, VT_MAGENTA "HighLmtAlm[%d]\n" VT_END, HighLmtAlm);	//2022-02-24

	switch(AmpInx)
	{
		case PAU_3G_S_PATH_INX:
			if (AmpPwrLimitAlarmCheck((INT8U *)&g_IRoSts->Rssi_3G_S[0], (INT8U *)&g_IRoSts->Rssi_High_3G_S[0], HighLmtAlm, TRUE) == ALARM)		//Upper Lmt Alarm 
				 memcpy((INT8U *)&g_IRoSts->A_Rssi_High_3G_S[0], (INT8U *)&g_IRoSts->Rssi_3G_S[0], 2);
			else memcpy((INT8U *)&g_IRoSts->N_Rssi_High_3G_S[0], (INT8U *)&g_IRoSts->Rssi_3G_S[0], 2);
		
			g_IRoSts->IRoAlm.Rssi_High_3G_S = HighLmtAlm;
		break;
		case PAU_LTE21_S_PATH_INX:
			if (AmpPwrLimitAlarmCheck((INT8U *)&g_IRoSts->Rssi_Lte21_S[0], (INT8U *)&g_IRoSts->Rssi_High_Lte21_S[0], HighLmtAlm, TRUE) == ALARM)		//Upper Lmt Alarm 
				 memcpy((INT8U *)&g_IRoSts->A_Rssi_High_Lte21_S[0], (INT8U *)&g_IRoSts->Rssi_Lte21_S[0], 2);
			else memcpy((INT8U *)&g_IRoSts->N_Rssi_High_Lte21_S[0], (INT8U *)&g_IRoSts->Rssi_Lte21_S[0], 2);
		
			g_IRoSts->IRoAlm.Rssi_High_Lte21_S = HighLmtAlm;
		break;
		case PAU_2G_LTE08_S_INX:
			if (AmpPwrLimitAlarmCheck((INT8U *)&g_IRoSts->Rssi_Lte08_S[0], (INT8U *)&g_IRoSts->Rssi_High_Lte08_S[0], HighLmtAlm, TRUE) == ALARM)		//Upper Lmt Alarm 
				 memcpy((INT8U *)&g_IRoSts->A_Rssi_High_Lte08_S[0], (INT8U *)&g_IRoSts->Rssi_Lte08_S[0], 2);
			else memcpy((INT8U *)&g_IRoSts->N_Rssi_High_Lte08_S[0], (INT8U *)&g_IRoSts->Rssi_Lte08_S[0], 2);
		
			g_IRoSts->IRoAlm.Rssi_High_Lte08_S = HighLmtAlm;
		break;
		case PAU_LTE18_S_INX:
			if (AmpPwrLimitAlarmCheck((INT8U *)&g_IRoSts->Rssi_Lte18_S[0], (INT8U *)&g_IRoSts->Rssi_High_Lte18_S[0], HighLmtAlm, TRUE) == ALARM)		//Upper Lmt Alarm 
				 memcpy((INT8U *)&g_IRoSts->A_Rssi_High_Lte18_S[0], (INT8U *)&g_IRoSts->Rssi_Lte18_S[0], 2);
			else memcpy((INT8U *)&g_IRoSts->N_Rssi_High_Lte18_S[0], (INT8U *)&g_IRoSts->Rssi_Lte18_S[0], 2);
		
			g_IRoSts->IRoAlm.Rssi_High_Lte18_S = HighLmtAlm;
		break;		
		case PAU_LTE26_S_INX:
			if (AmpPwrLimitAlarmCheck((INT8U *)&g_IRoSts->Rssi_Lte26_20M_S[0], (INT8U *)&g_IRoSts->Rssi_High_Lte26_20M_S[0], HighLmtAlm, TRUE) == ALARM)		//Upper Lmt Alarm 
				 memcpy((INT8U *)&g_IRoSts->A_Rssi_High_Lte26_20M_S[0], (INT8U *)&g_IRoSts->Rssi_Lte26_20M_S[0], 2);
			else memcpy((INT8U *)&g_IRoSts->N_Rssi_High_Lte26_20M_S[0], (INT8U *)&g_IRoSts->Rssi_Lte26_20M_S[0], 2);
		
			g_IRoSts->IRoAlm.Rssi_High_Lte26_20M_S = HighLmtAlm;
		break;
		case PAU_LTE26_10M_S_PATH_INX:
			if (AmpPwrLimitAlarmCheck((INT8U *)&g_IRoSts->Rssi_Lte26_10M_S[0], (INT8U *)&g_IRoSts->Rssi_High_Lte26_10M_S[0], HighLmtAlm, TRUE) == ALARM)		//Upper Lmt Alarm 
				 memcpy((INT8U *)&g_IRoSts->A_Rssi_High_Lte26_10M_S[0], (INT8U *)&g_IRoSts->Rssi_Lte26_10M_S[0], 2);
			else memcpy((INT8U *)&g_IRoSts->N_Rssi_High_Lte26_10M_S[0], (INT8U *)&g_IRoSts->Rssi_Lte26_10M_S[0], 2);
		
			g_IRoSts->IRoAlm.Rssi_High_Lte26_10M_S = HighLmtAlm;
		break;
		case PAU_3G_M_PATH_INX:
			if (AmpPwrLimitAlarmCheck((INT8U *)&g_IRoSts->Rssi_3G_M[0], (INT8U *)&g_IRoSts->Rssi_High_3G_M[0], HighLmtAlm, TRUE) == ALARM)		//Upper Lmt Alarm 
				 memcpy((INT8U *)&g_IRoSts->A_Rssi_High_3G_M[0], (INT8U *)&g_IRoSts->Rssi_3G_M[0], 2);
			else memcpy((INT8U *)&g_IRoSts->N_Rssi_High_3G_M[0], (INT8U *)&g_IRoSts->Rssi_3G_M[0], 2);
		
			g_IRoSts->IRoAlm.Rssi_High_3G_M = HighLmtAlm;
		break;
		case PAU_LTE21_M_PATH_INX:
			if (AmpPwrLimitAlarmCheck((INT8U *)&g_IRoSts->Rssi_Lte21_M[0], (INT8U *)&g_IRoSts->Rssi_High_Lte21_M[0], HighLmtAlm, TRUE) == ALARM)		//Upper Lmt Alarm 
				 memcpy((INT8U *)&g_IRoSts->A_Rssi_High_Lte21_M[0], (INT8U *)&g_IRoSts->Rssi_Lte21_M[0], 2);
			else memcpy((INT8U *)&g_IRoSts->N_Rssi_High_Lte21_M[0], (INT8U *)&g_IRoSts->Rssi_Lte21_M[0], 2);
			
			g_IRoSts->IRoAlm.Rssi_High_Lte21_M = HighLmtAlm;
		break;
		case PAU_LTE08_M_INX:
			if (AmpPwrLimitAlarmCheck((INT8U *)&g_IRoSts->Rssi_Lte08_M[0], (INT8U *)&g_IRoSts->Rssi_High_Lte08_M[0], HighLmtAlm, TRUE) == ALARM)		//Upper Lmt Alarm 
				 memcpy((INT8U *)&g_IRoSts->A_Rssi_High_Lte08_M[0], (INT8U *)&g_IRoSts->Rssi_Lte08_M[0], 2);
			else memcpy((INT8U *)&g_IRoSts->N_Rssi_High_Lte08_M[0], (INT8U *)&g_IRoSts->Rssi_Lte08_M[0], 2);

			g_IRoSts->IRoAlm.Rssi_High_Lte08_M = HighLmtAlm;
		break;
		case PAU_LTE18_M_INX:
			if (AmpPwrLimitAlarmCheck((INT8U *)&g_IRoSts->Rssi_Lte18_M[0], (INT8U *)&g_IRoSts->Rssi_High_Lte18_M[0], HighLmtAlm, TRUE) == ALARM)		//Upper Lmt Alarm 
				 memcpy((INT8U *)&g_IRoSts->A_Rssi_High_Lte18_M[0], (INT8U *)&g_IRoSts->Rssi_Lte18_M[0], 2);
			else memcpy((INT8U *)&g_IRoSts->N_Rssi_High_Lte18_M[0], (INT8U *)&g_IRoSts->Rssi_Lte18_M[0], 2);
		
			g_IRoSts->IRoAlm.Rssi_High_Lte18_M = HighLmtAlm;
		break;		
		case PAU_LTE26_M_INX:
			if (AmpPwrLimitAlarmCheck((INT8U *)&g_IRoSts->Rssi_Lte26_20M_M[0], (INT8U *)&g_IRoSts->Rssi_High_Lte26_20M_M[0], HighLmtAlm, TRUE) == ALARM)		//Upper Lmt Alarm 
				 memcpy((INT8U *)&g_IRoSts->A_Rssi_High_Lte26_20M_M[0], (INT8U *)&g_IRoSts->Rssi_Lte26_20M_M[0], 2);
			else memcpy((INT8U *)&g_IRoSts->N_Rssi_High_Lte26_20M_M[0], (INT8U *)&g_IRoSts->Rssi_Lte26_20M_M[0], 2);
		
			g_IRoSts->IRoAlm.Rssi_High_Lte26_20M_M = HighLmtAlm;
		break;
		case PAU_LTE26_10M_M_PATH_INX:
			if (AmpPwrLimitAlarmCheck((INT8U *)&g_IRoSts->Rssi_Lte26_10M_M[0], (INT8U *)&g_IRoSts->Rssi_High_Lte26_10M_M[0], HighLmtAlm, TRUE) == ALARM)		//Upper Lmt Alarm 
				 memcpy((INT8U *)&g_IRoSts->A_Rssi_High_Lte26_10M_M[0], (INT8U *)&g_IRoSts->Rssi_Lte26_10M_M[0], 2);
			else memcpy((INT8U *)&g_IRoSts->N_Rssi_High_Lte26_10M_M[0], (INT8U *)&g_IRoSts->Rssi_Lte26_10M_M[0], 2);
		
			g_IRoSts->IRoAlm.Rssi_High_Lte26_10M_M = HighLmtAlm;
		break;
	}		
}

void StatusUpdate(void)
{
	//INT8U AlarmCnt = 0;

	//INT8U AlmSts = 0;
	ST_IROStsStr *Sts = g_IRoSts;
	INT8U SumAlarm = NORMAL;
	INT8U SumMimoAlarm = NORMAL;	//2017-06-21 Fan
	INT8U AlarmCnt = 0;
	
	//WCDMA MIMO USE
	if (Sts->FAAlocation_3G == FA3G_LOC_4FA_MIMO)
	{
		if ((Sts->WcdmaUse == _USE) && (Sts->Lte21MimoUse == _USE))	g_SysSts->WcdmaMimoUse = _USE;
		else 					   									g_SysSts->WcdmaMimoUse = _UNUSE;
	}
	else
	{	
		g_SysSts->WcdmaMimoUse = _UNUSE;
	}

	if (DebugCheckFunc(DEBUG_3TH_WCDMA_MIMO_USE, DEBUG_2ND_TX_ENABLE))
	{
		fw_dbgf( D_TH, VT_BLUE "WcdmaMimoUse[%d]\n" VT_END, g_SysSts->WcdmaMimoUse);
		fw_dbgf( D_TH, VT_BLUE "WcdmaUse[%d]\n" VT_END, Sts->WcdmaUse);
		fw_dbgf( D_TH, VT_BLUE "BandSelect_Lte21[%d]\n" VT_END, Sts->BandSelect_Lte21);
		fw_dbgf( D_TH, VT_BLUE "FAAlocation_3G[%d]\n" VT_END, Sts->FAAlocation_3G);
		fw_dbgf( D_TH, VT_BLUE "Lte21FwdPathSel[%d]\n" VT_END, Sts->Lte21FwdPathSel);
	}
	
#if 0//2016-08-12 check?
	if ( (((Sts->BandSelect_Lte21 == LTE21_BANDSEL_10M_L) || (Sts->BandSelect_Lte21 == LTE21_BANDSEL_10M_R)) &&
		 ((Sts->FAAlocation_3G == FA3G_LOC_LEFT_MIMO) || (Sts->FAAlocation_3G == FA3G_LOC_RIGHT_MIMO) || (Sts->FAAlocation_3G == FA3G_LOC_4FA_MIMO))) ||

		(((Sts->BandSelect_Lte21 >= LTE21_BANDSEL_15M_L) || (Sts->BandSelect_Lte21 <= LTE21_BANDSEL_20M_R)) &&
		 (Sts->FAAlocation_3G == FA3G_LOC_4FA_MIMO)) )

	
//		 ((Sts->FAAlocation_3G == FA3G_LOC_LEFT_MIMO) || (Sts->FAAlocation_3G == FA3G_LOC_RIGHT_MIMO) || (Sts->FAAlocation_3G == FA3G_LOC_4FA_MIMO))) ||
//		 ((Sts->WcdmaUse == _USE) && (Sts->Lte21FwdPathSel == DL_SWITCHING) && (Sts->FAAlocation_3G != FA3G_LOC_4FA_SISO)) )
	{
		if ((Sts->WcdmaUse == _USE) && (Sts->Lte21MimoUse == _USE))	g_SysSts->WcdmaMimoUse = _USE;
		else 					   									g_SysSts->WcdmaMimoUse = _UNUSE;
	}
	else
	{
		g_SysSts->WcdmaMimoUse = _UNUSE;
	}


	if (DebugCheckFunc(DEBUG_3TH_WCDMA_MIMO_USE, DEBUG_2ND_TX_ENABLE))
	{
		fw_dbgf( D_TH, VT_BLUE "WcdmaMimoUse[%d]\n" VT_END, g_SysSts->WcdmaMimoUse);
		fw_dbgf( D_TH, VT_BLUE "WcdmaUse[%d]\n" VT_END, Sts->WcdmaUse);
		fw_dbgf( D_TH, VT_BLUE "BandSelect_Lte21[%d]\n" VT_END, Sts->BandSelect_Lte21);
		fw_dbgf( D_TH, VT_BLUE "FAAlocation_3G[%d]\n" VT_END, Sts->FAAlocation_3G);
		fw_dbgf( D_TH, VT_BLUE "Lte21FwdPathSel[%d]\n" VT_END, Sts->Lte21FwdPathSel);
	}
#endif


	////////// I/O ALARM ///////////////////

	//AC Alarm
	if ((Sts->UvAcAlarm == ALARM) || (Sts->OvAcAlarm == ALARM))	Sts->IRoAlm.ACFail = ALARM;
	else														Sts->IRoAlm.ACFail = NORMAL;


	if(Sts->IRoAlm.ACFail == NORMAL)
	{
		//DC Alarm
		SumAlarm = NORMAL;
		if (Sts->DcOvAlarm.Main50_2V == ALARM)	SumAlarm = ALARM;
		if (Sts->DcOvAlarm.Sub5_8V 	 == ALARM)	SumAlarm = ALARM;
//2016-11-11 삭제 		if (Sts->DcOvAlarm.Fan_24V 	 == ALARM)	SumAlarm = ALARM;

		if (Sts->DcUvAlarm.Main50_2V == ALARM) 	SumAlarm = ALARM;
		if (Sts->DcUvAlarm.Sub5_8V 	 == ALARM)	SumAlarm = ALARM;
//2016-11-11 삭제 		if (Sts->DcUvAlarm.Fan_24V 	 == ALARM)	SumAlarm = ALARM;

		if (Sts->DcOcAlarm.Main50_2V == ALARM) 	SumAlarm = ALARM;
		if (Sts->DcOcAlarm.Sub5_8V 	 == ALARM)	SumAlarm = ALARM;
//2016-11-11 삭제 		if (Sts->DcOcAlarm.Fan_24V 	 == ALARM)	SumAlarm = ALARM;

//2025 pncr 26-01-07		if (Sts->PsuRipple_5_6V		 == ALARM) SumAlarm = ALARM;		//2016-11-11

		if (SumAlarm)	Sts->IRoAlm.DC0Fail = ALARM;			
		else		 	Sts->IRoAlm.DC0Fail = NORMAL;

		Sts->IRoAlm.BatteryLow = RESET;
	}					
	else
	{
		if(Sts->BattInsert == 0x04)		//2016-08-12 check?		//내장 50V
		{
			if (g_SysSts->PsuSts.BatteryLowAlm == ALARM)	
			{ 
				Sts->IRoAlm.BatteryLow = SET; 
				Sts->IRoAlm.DC0Fail = SET;
			}
			else
			{ 
				Sts->IRoAlm.BatteryLow = RESET;
				Sts->IRoAlm.DC0Fail = RESET;
			}
		}
		else
		{
			Sts->IRoAlm.BatteryLow = RESET;
			Sts->IRoAlm.DC0Fail = RESET;
		}	
	}	
		
	//Door Alarm 
	SumAlarm = NORMAL;
	if (Sts->DoorOpenFrontAlarm[DTU_DOOR1] == ALARM) SumAlarm = ALARM;	
	if (Sts->DoorOpenFrontAlarm[DTU_DOOR2] == ALARM) SumAlarm = ALARM;	

	Sts->IRoAlm.DoorOpen = SumAlarm;	
#ifdef NEVER
	if (GetiRoRcuType() == __MiBOS_IRO_MIMO)
	{
		SumAlarm = NORMAL;
		if (Sts->DoorOpenFrontAlarm[DTU_SISO] == ALARM) SumAlarm = ALARM;	
		if (Sts->DoorOpenFrontAlarm[DTU_MIMO] == ALARM) SumAlarm = ALARM;	

		Sts->IRoAlm.DoorOpen = SumAlarm;
	}
	else	//Siso
	{
		Sts->IRoAlm.DoorOpen = Sts->DoorOpenFrontAlarm[DTU_SISO];	
	}
#endif /* NEVER */



	if( getcalctimer(TimerAcAlarm) >= Time100mSec )
	{
		TimerAcAlarm = get_tickcount();
		g_SysSts->AmpSts.AcAlarm = UPdateExpioAlarm(Sts->IRoAlm.ACFail,	g_SysSts->AmpSts.AcAlarm , AlarmCnt++, g_SysSts->AmpSts.AcAlarmCnt);	


		//FAN1 
		if (GetiRoRcuType() == __MiBOS_IRO_MIMO)
		{
			SumAlarm = NORMAL;
			if (Sts->DtuFanAlm[0] == ALARM) SumAlarm = ALARM;	// SISO Ext1
			if (Sts->DtuFanAlm[1] == ALARM) SumAlarm = ALARM;	// SISO Ext2
			if (Sts->DtuFanAlm[2] == ALARM) SumMimoAlarm = ALARM;	//2017-06-21 Fan	SumAlarm = ALARM;	// MIMO Ext1
			if (Sts->DtuFanAlm[3] == ALARM) SumMimoAlarm = ALARM;	//2017-06-21 Fan	SumAlarm = ALARM;	// MIMO Ext2

			//fw_dbgf( D_COM_CK, VT_BLUE "fan1 SumAlarm[%d]\n" VT_END, SumAlarm);
#ifdef NEVER	//2017-06-21 Fan	
			if (Sts->ExtFANOnOff == ENABLE)
			{
				 Sts->IRoAlm.Fan1Fail = UPdateExpioAlarm(SumAlarm, Sts->IRoAlm.Fan1Fail, AlarmCnt++, 50);	// 5Sec	
			}
			else Sts->IRoAlm.Fan1Fail = NORMAL;		
#endif /* NEVER */
		//2017-06-21 Fan	
			if (Sts->ExtFANOnOff == ENABLE)
			{
				 Sts->IRoAlm.ExtFanSisoAlm = UPdateExpioAlarm(SumAlarm, Sts->IRoAlm.ExtFanSisoAlm, AlarmCnt++, 50);	// 5Sec	
				 Sts->IRoAlm.ExtFanMimoAlm = UPdateExpioAlarm(SumMimoAlarm, Sts->IRoAlm.ExtFanMimoAlm, AlarmCnt++, 50);	// 5Sec	
			}
			else
			{
				Sts->IRoAlm.ExtFanSisoAlm = NORMAL;		
				Sts->IRoAlm.ExtFanMimoAlm = NORMAL;		
			}

			//fw_dbgf( D_COM_CK, VT_BLUE "fan1 Alarm[%d][%d]\n" VT_END, Sts->IRoAlm.Fan1Fail, SumAlarm);
		}
		else	//Siso
		{
			SumAlarm = NORMAL;
			if (Sts->DtuFanAlm[0] == ALARM) SumAlarm = ALARM;	// SISO Ext1
			if (Sts->DtuFanAlm[1] == ALARM) SumAlarm = ALARM;	// SISO Ext2

			//fw_dbgf( D_COM_CK, VT_BLUE "fan2 SumAlarm[%d]\n" VT_END, SumAlarm);
#ifdef NEVER	//2017-06-21 Fan
			if (Sts->ExtFANOnOff == ENABLE)
			{
				 Sts->IRoAlm.Fan1Fail = UPdateExpioAlarm(SumAlarm, Sts->IRoAlm.Fan1Fail, AlarmCnt++, 50);	// 5Sec	
			}
			else Sts->IRoAlm.Fan1Fail = NORMAL;		
#endif /* NEVER */
		//2017-06-21 Fan
			if (Sts->ExtFANOnOff == ENABLE)
			{
				 Sts->IRoAlm.ExtFanSisoAlm = UPdateExpioAlarm(SumAlarm, Sts->IRoAlm.ExtFanSisoAlm, AlarmCnt++, 50);	// 5Sec	
			}
			else Sts->IRoAlm.ExtFanSisoAlm = NORMAL;	
			Sts->IRoAlm.ExtFanMimoAlm = NORMAL;

			//fw_dbgf( D_COM_CK, VT_BLUE "fan1 Alarm[%d][%d]\n" VT_END, Sts->IRoAlm.Fan1Fail, SumAlarm);
		}
		//FAN2 
		SumAlarm = NORMAL;
		if (Sts->PsuFanAlm[0] == ALARM) SumAlarm = ALARM;	// PSU Int1
		if (Sts->PsuFanAlm[1] == ALARM) SumAlarm = ALARM;	// PSU Int2

		if (Sts->FAN2OnOff == ENABLE)
		{
			 Sts->IRoAlm.Fan2Fail = UPdateExpioAlarm(SumAlarm, Sts->IRoAlm.Fan2Fail, AlarmCnt++, 50);	// 5Sec	
		}
		else Sts->IRoAlm.Fan2Fail = NORMAL;		
			//fw_dbgf( D_COM_CK, VT_BLUE "fan2 Alarm[%d][%d]\n" VT_END, Sts->IRoAlm.Fan2Fail, SumAlarm);

	}




#ifdef NEVER
	if (DebugCheckFunc(DEBUG_3TH_STATUS_UPDATE, DEBUG_2ND_TX_ENABLE))
	{
		fw_dbgf( D_TH, VT_BLUE "Lte4thSisoUse[%d], Lte4thMimoUse[%d], Lte4thDcAlarm[%d]\n" VT_END, Sts->Lte4thSisoUse, Sts->Lte4thMimoUse, Lte4thDcAlarm);
		fw_dbgf( D_TH, VT_BLUE "BattInsert[%d]\n" VT_END, Sts->BattInsert);
		fw_dbgf( D_TH, VT_BLUE "ACFail[%d], DC0FailACFail[%d], BatteryLow[%d]\n" VT_END, Sts->AddOnRoAlm.ACFail, Sts->AddOnRoAlm.DC0Fail, Sts->AddOnRoAlm.BatteryLow);
		fw_dbgf( D_TH, VT_BLUE "DoorOpen[%d]\n" VT_END, Sts->AddOnRoAlm.DoorOpen);
		fw_dbgf( D_TH, VT_BLUE "FANOnOff[%d], Fan1Fail[%d]\n" VT_END, Sts->FANOnOff, Sts->AddOnRoAlm.Fan1Fail);
		fw_dbgf( D_TH, VT_BLUE "FAN2OnOff[%d],Fan2Fail[%d]\n" VT_END, Sts->FAN2OnOff, Sts->AddOnRoAlm.Fan2Fail);
		fw_dbgf( D_TH, VT_BLUE "OpticSw[%d]\n" VT_END, Sts->OpticSw);
		fw_dbgf( D_TH, VT_BLUE "g_SysSts->AmpSts.AcAlarm[%d]\n" VT_END, g_SysSts->AmpSts.AcAlarm);
		fw_dbgf( D_TH, VT_BLUE "BatteryChargeOnOff[%d]\n" VT_END, Sts->BatteryChargeOnOff);
	}
#endif /* NEVER */
}



INT8U HighLimitCheck(INT16S DetLvl,INT16S LimitLvl,INT16S Offset, INT8U CurrentAlarm)
{
	     if(DetLvl >= LimitLvl)				return ALARM;
	else if(DetLvl <= LimitLvl - Offset)	return NORMAL;

	return CurrentAlarm;
}

INT8U LowLimitCheck(INT16S DetLvl,INT16S LimitLvl,INT16S Offset, INT8U CurrentAlarm)
{
	     if(DetLvl <= LimitLvl)				return ALARM;
	else if(DetLvl >= LimitLvl + Offset)	return NORMAL;

	return CurrentAlarm;
}

INT8U LimitAlarmUpdate( INT8U CurrAlarm, INT8U PreAlarm, INT16U AlarmIndex, INT16U AlarmCheckTime)		//알람 유지 X
{
	//#define AlarmCheckTime		0//20L
	
	if(CurrAlarm != PreAlarm)
	{
		g_SysSts->AlmSts.LimitAlarmCnt[AlarmIndex]++;
		
		if(g_SysSts->AlmSts.LimitAlarmCnt[AlarmIndex] > AlarmCheckTime)//AlarmCheckTime)
		{
			g_SysSts->AlmSts.LimitAlarmCnt[AlarmIndex] = 0;
			
			return CurrAlarm;
		}
	}
	else g_SysSts->AlmSts.LimitAlarmCnt[AlarmIndex] = 0;
	
	return PreAlarm;
}


INT8U UPdateExpioAlarm(INT8U CurSts, INT8U PreSts, INT8U AlarmIndex, INT16U RefCheckCnt)		//2016-07-06
{
	if(CurSts != PreSts)
	{
		g_SysSts->AmpSts.ExpioAlarmCnt[AlarmIndex]++;
		if(g_SysSts->AmpSts.ExpioAlarmCnt[AlarmIndex] > RefCheckCnt)
		{
			g_SysSts->AmpSts.ExpioAlarmCnt[AlarmIndex] = 0;

			return CurSts;
		}
	}
	else g_SysSts->AmpSts.ExpioAlarmCnt[AlarmIndex] = 0;

	return PreSts;
}


INT8U RssiLimitAlarmUpdate( INT8U CurrAlarm, INT8U PreAlarm, INT16U AlarmIndex, INT16U AlarmCheckTime)				//2022-02-24
{
	//#define AlarmCheckTime		0//20L
	
	if(CurrAlarm != PreAlarm)
	{
		g_SysSts->RssiLimitAlarmCnt[AlarmIndex]++;
		
		if(g_SysSts->RssiLimitAlarmCnt[AlarmIndex] > AlarmCheckTime)	
		{
			g_SysSts->RssiLimitAlarmCnt[AlarmIndex] = 0;
			
			return CurrAlarm;
		}
	}
	else g_SysSts->RssiLimitAlarmCnt[AlarmIndex] = 0;
	
	return PreAlarm;
}


#define FAN_TEMP_USE

#ifdef FAN_TEMP_USE
INT8S AmpTempMaxValChk(void)
{
	INT8U AmpInx = 0;
	INT8S RetMaxVal = -128;

	for ( AmpInx = 0; AmpInx < PAU_TOTAL_INX_MAX; AmpInx++)
	{
		if (AmpUseFlagReturnFunc(AmpInx) == _USE)
		{
			if (RetMaxVal <= g_IRoSts->ModuleTemp[AmpInx])
			{	
				RetMaxVal = g_IRoSts->ModuleTemp[AmpInx];
			}
		}
	}

	return RetMaxVal;
}

void TempToRmpConverter(INT8S AmpTemp, INT8U *RpmVal)
{
	RpmVal[0] = 0;


#ifdef NEVER
	if (DebugCheckFunc(DEBUG_3TH_FAN_RPM, DEBUG_2ND_TX_ENABLE))
		fw_dbgf(D_INFO, VT_GREEN "AmpTemp[%d] RpmVal[%d][%d],PsuFanSpeed[%d][%d]  \n" VT_END, 
				AmpTemp, RpmVal[0], RpmVal[1], g_IRoSts->PsuFanSpeed[0], g_IRoSts->PsuFanSpeed[1]);	 
#endif /* NEVER */
	RpmVal[1] =	g_IRoSts->PsuFanSpeed[1];

	if (AmpTemp <= 30) 
	{
		RpmVal[1] = 0;
	}
	else if ((AmpTemp > 30) && (AmpTemp <= 40)) 
	{
		//if (RpmVal[1] != 40)			// 0%, 40%
		if (g_IRoSts->PsuFanSpeed[1] != 40)
		{
			RpmVal[1] = 0;		//0%, 김신제 
		}
		else
		{
			RpmVal[1] = 40;		//40%, 김신제 
		}

	}
	else if ((AmpTemp > 40) && (AmpTemp <= 50)) RpmVal[1] = 40;
	else if ((AmpTemp > 50) && (AmpTemp <= 70)) RpmVal[1] = 60;
	else if ((AmpTemp > 70) && (AmpTemp <= 80)) RpmVal[1] = 80;
	else if ((AmpTemp > 80) && (AmpTemp <= 90)) 
	{
		if ((g_IRoSts->PsuFanSpeed[1] != 80) && (g_IRoSts->PsuFanSpeed[1] != 100))			// 80%, 100%
		{
			RpmVal[1] = 80;	//80%, 김신제 
		}
	}
	else if (AmpTemp > 90) 					    RpmVal[1] = 100;
}
#endif

void AutoFanControl(void)
{
	ST_IROStsStr *Sts = g_IRoSts;
	INT8U FanRpmVal[2] = {0,};
	INT8S AmpTemp = 0;
	//fw_dbgf( D_COM_CK, VT_BLUE "ExtFANOnOff[%d]\n" VT_END,Sts->ExtFANOnOff);

	//2021-09-24
	if (g_SysSts->PeriodFanOnFlag == TRUE)		//20Min,40% Fan On
	{
		FanRpmVal[0] = 0x00;	
		FanRpmVal[1] = 0x28;	//40 %

		if ( (FanRpmVal[0] != Sts->PsuFanSpeed[0]) ||
			 (FanRpmVal[1] != Sts->PsuFanSpeed[1]) )
		{
			FanRpmConverter(FanRpmVal, (INT8U *)&g_PsuCtrl->FanRpm[0]);	
			g_PsuCtrl->Flag.FanRpm = SET;
			//fw_dbgf( D_COM_CK, VT_BLUE "Fan Rpm Ctrl\n" VT_END);
		}
#if 1	//2021-09-24 : 10-18
		Sts->CurrExtFANOnOff = 0xFF;		
		if ( (Sts->PsuFanSpeed[0] == 0) && (Sts->PsuFanSpeed[1] == 0) )	Sts->ExtFANOnOff = DISABLE;
		else															Sts->ExtFANOnOff = ENABLE;
#endif /* NEVER */
	}
	else
	{
		if (Sts->ExtFAN_Auto == _Auto)
		{
			AmpTemp = AmpTempMaxValChk();
			TempToRmpConverter(AmpTemp, FanRpmVal);	
		
			if ( (FanRpmVal[0] != Sts->PsuFanSpeed[0]) ||
				 (FanRpmVal[1] != Sts->PsuFanSpeed[1]) )
			{
				FanRpmConverter(FanRpmVal, (INT8U *)&g_PsuCtrl->FanRpm[0]);	
				g_PsuCtrl->Flag.FanRpm = SET;
				//fw_dbgf( D_COM_CK, VT_BLUE "Fan Rpm Ctrl\n" VT_END);
			}
			
			if ( (FanRpmVal[0] == 0) && (FanRpmVal[1] == 0) )	Sts->ExtFANOnOff = DISABLE;
			else												Sts->ExtFANOnOff = ENABLE;
		}
		else	//Manual
		{
			if(Sts->CurrExtFANOnOff != Sts->ExtFANOnOff)
			{
				Sts->CurrExtFANOnOff = Sts->ExtFANOnOff;
				if (Sts->ExtFANOnOff == DISABLE)
				{
					FanRpmVal[0] = 0x00;
					FanRpmVal[1] = 0x00;
				}
				else 	
				{
					FanRpmVal[0] = 0x00;
					FanRpmVal[1] = 0x41;	//65 %
				}
				FanRpmConverter(FanRpmVal, (INT8U *)&g_PsuCtrl->FanRpm[0]);	
				g_PsuCtrl->Flag.FanRpm = SET;
				//fw_dbgf( D_COM_CK, VT_BLUE "Fan Rpm Ctrl\n" VT_END);
			}
		}
	}
}	



void SmsAlarm( void )
{
//2016-01-18	INT8U i = 0;
//	INT16U Ret = 0;
//	INT8U err = 0;
	INT8U CurrSendFlag = FALSE;
	INT8U SupSendFlag = FALSE;
	ST_ProtocolPtr * AlmSendPtr = NULL;

	////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////
	//Current Alarm
	////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////

//	printf("[%s] SmsAlarm Start\n", __FUNCTION__);
	if (TimeOverCheck(TimerAlmReportRetry))
	{
		TimerRegist(TimerAlmReportRetry, Time1Sec*1L);

		//printf("[%s] AlarmCheckRetryCnt[%d] AlarmReportBuffCnt[%d]\n", __FUNCTION__, g_SysSts->AlmSts.AlarmCheckRetryCnt[ALM_TYPE_INX_CURR], AlarmReportBuffCnt[ALM_TYPE_INX_CURR]);
		//USART1Printf("chkDnrAlarmReport[%d]\n",chkDnrAlarmReport);

		//fw_dbgf( D_INFO, VT_BLUE "chkDnrAlarmReport[%d]\n" VT_END, g_SysSts->AlmSts.chkDnrAlarmReport);
#if 0

		fw_dbgf( D_INFO, VT_BLUE "AutoReset_DigitalBoard[%d]\n" VT_END, g_IRoSts->IRoAlm.AutoReset_DigitalBoard);
		fw_dbgf( D_INFO, VT_BLUE "AutoReset_PDAlarm[%d]\n" VT_END, 		g_IRoSts->IRoAlm.AutoReset_PDAlarm);
		fw_dbgf( D_INFO, VT_BLUE "AutoReset_LinkFail[%d]\n" VT_END, 	g_IRoSts->IRoAlm.AutoReset_LinkFail);
		fw_dbgf( D_INFO, VT_BLUE "SuppressionReset_DigitalBoard[%d]\n" VT_END, g_IRoSts->IRoAlm.SuppressionReset_DigitalBoard);
		fw_dbgf( D_INFO, VT_BLUE "SuppressionReset_PDAlarm[%d]\n" VT_END, g_IRoSts->IRoAlm.SuppressionReset_PDAlarm);
		fw_dbgf( D_INFO, VT_BLUE "SuppressionReset_LinkFail[%d]\n" VT_END, g_IRoSts->IRoAlm.SuppressionReset_LinkFail);
		fw_dbgf( D_INFO, VT_BLUE "AlarmCheckRetryCnt[%d]\n" VT_END, g_SysSts->AlmSts.AlarmCheckRetryCnt);
		
#endif
		if ( (g_IRoSts->IRoAlm.AutoReset_DigitalBoard == ALARM) ||
			 (g_IRoSts->IRoAlm.AutoReset_PDAlarm == ALARM) ||
			 (g_IRoSts->IRoAlm.AutoReset_LinkFail == ALARM) ||
			 (g_IRoSts->IRoAlm.SuppressionReset_DigitalBoard == ALARM) ||
			 (g_IRoSts->IRoAlm.SuppressionReset_PDAlarm == ALARM) ) //||
			// (g_IRoSts->IRoAlm.SuppressionReset_LinkFail == Alarm) 
		{
			g_SysSts->AlmSts.FirstAlarmReportFlag = FALSE;
		}

		if (g_SysSts->AlmSts.FirstAlarmReportFlag)
		{
			if (g_SysSts->BroadSts.ValidBroadcastTimeRecvFlag == FALSE) return; 		//2016-01-27
#ifdef NEVER
			if (g_SysSts->SysSubID.QEMHS == TOP_NODE_QEMHS)	//최상위단 Broadcast 받으면 Alarm 보고
			{
					if ((g_SysSts->BroadSts.BroadcastFirstRecvFlag_QEMHS == FALSE) || (g_SysSts->BroadSts.ValidBroadcastTimeRecvFlag == FALSE)) return; 		
			}
			else	if ((g_SysSts->BroadSts.BroadcastFirstRecvFlag_QMHS == FALSE) || (g_SysSts->BroadSts.ValidBroadcastTimeRecvFlag == FALSE)) return; 							
#endif /* NEVER */
		}
		
		g_SysSts->AlmSts.FirstAlarmReportFlag = FALSE;

		//if (g_SysSts->OduSts.QroInitIdSetSetp != QRO_ID_INIT_SET_END)  return; 		//2016-08-16 test


		//fw_dbgf( D_INFO, VT_BLUE "AlarmCheckRetryCnt[%d]\n" VT_END, g_SysSts->AlmSts.AlarmCheckRetryCnt[ALM_TYPE_INX_CURR]);

		if (g_SysSts->AlmSts.AlarmCheckRetryCnt[ALM_TYPE_INX_CURR] >= 4)
		{
	//		printf("[%s] 12\n", __FUNCTION__);
		
#if 0
			USART1PutChar('4');
			if (DebugMode[0] && (DebugMode[2] == 100))
			{
				USART1Printf("A.R[%d] Flag[%d][%d][%d]\n",
							AlarmCheckRetryCnt, AutoResetMode[0].AlarmReportFlag, AutoResetMode[1].AlarmReportFlag, AutoResetMode[2].AlarmReportFlag);
			}			
#endif
			TimerRegist(TimerAlmReportRetry, Time1Sec*1L);
			
			g_SysSts->AlmSts.chkDnrAlarmReport = RESET;
			g_SysSts->AlmSts.AlarmCheckRetryCnt[ALM_TYPE_INX_CURR] = 0;
			g_SysSts->AlmSts.ResetAlarmFlag = TRUE;
//2015-03-30			AlarmReportSendFlag = FALSE;
			if (g_IRoSts->IRoAlm.AmpStandbyModeEmergencyClearOnOff == ALARM)
				g_IRoSts->IRoAlm.AmpStandbyModeEmergencyClearOnOff = NORMAL;	//2019-05-26 AMP,Mimo Standby mode

			AutoResetDigitalBDResetCtrl();
		}	
		else if (g_SysSts->AlmSts.AlarmCheckRetryCnt[ALM_TYPE_INX_CURR] != 0)		//Retry
		{
			TimerRegist(TimerAlmReportRetry, Time1Sec*3L);

//			printf("[%s] 13\n", __FUNCTION__);
			
			if ( NULL == ( AlmSendPtr = TK_ALLOC( ST_ProtocolPtr, 1) ) )
			{
				if (DebugCheckFunc(DEBUG_3TH_ALARM_REPORT, DEBUG_2ND_TX_ENABLE))
				{
					fw_dbgf( D_INFO, VT_RED "AlmSendPtr not memalloc \n" VT_END);
				}
				return;
			}				
			
			//최상위 장비 IP Check 해야함.
#ifdef NEVER	//2016-01-18
			if (g_SysSts->SysSubID.QEMHS == TOP_NODE_QEMHS)
			{
				for (i = 0; i < 4; i++ ) AlmSendPtr->ip[i] = g_NodeMappingTable[NP_QEMHS_RCU].ip[i];
				AlmSendPtr->SendNodeType = NP_QEMHS_RCU;
			}
			else
			{
				for (i = 0; i < 4; i++ ) AlmSendPtr->ip[i] = g_NodeMappingTable[NP_QMHS_RCU].ip[i];
				AlmSendPtr->SendNodeType = NP_QMHS_RCU;
			}	
#endif /* NEVER */
			TopNodeRptCheck((INT8U *)&AlmSendPtr->ip[0], (INT8U *)&AlmSendPtr->SendNodeType);	//2016-01-18

			//fw_dbgf( D_INFO, VT_BLUE "AlarmReportBuffCnt[%d]\n" VT_END, AlarmReportBuffCnt[ALM_TYPE_INX_CURR]);

			
			if (AlarmReportBuffCnt[ALM_TYPE_INX_CURR] > 0)
			{
				//USART1Printf("curr Send2[%d]\n", AlarmReportBuffCnt[ALM_TYPE_INX_CURR]);
				//printf("[%s] 40\n", __FUNCTION__);
				RcodeSetFunc(RCODE_INT_REMS_REPORT, RCODE_PD_REMS, SET, AlmSendPtr);		//Server Report
				GenBodyFrame(g_SysSts->SysSubID.Data[0], g_SysSts->SysSubID.Data[1], g_SysSts->SysSubID.Data[2], AlarmReportBuff[ALM_TYPE_INX_CURR], AlarmReportBuffCnt[ALM_TYPE_INX_CURR], AlarmSCODE, AlmSendPtr, 0, AlmSendPtr->SendNodeType);

				if (DebugCheckFunc(DEBUG_3TH_ALARM_REPORT, DEBUG_2ND_TX_ENABLE)) AlmSendPtr->WRCSSend.debug_st = ON;
				WRCS_ProDataAckTx(AlmSendPtr);
				//AlmSendPtr->WRCSSend.debug_st = OFF;	

				TK_FREE(AlmSendPtr);

				//printf("[%s] 100\n", __FUNCTION__);
			}
			else
			{
				//printf("[%s] 41\n", __FUNCTION__);
				TK_FREE(AlmSendPtr);
			}
			//printf("[%s] 14\n", __FUNCTION__);
			
			g_SysSts->AlmSts.AlarmCheckRetryCnt[ALM_TYPE_INX_CURR]++;

			//printf("[%s] 14 AlarmCheckRetryCnt[%d]\n", __FUNCTION__, g_SysSts->AlmSts.AlarmCheckRetryCnt[ALM_TYPE_INX_CURR]);
		}


		if ((g_SysSts->AlmSts.ResetAlarmFlag == FALSE) && (g_SysSts->AlmSts.AlarmCheckRetryCnt[ALM_TYPE_INX_CURR] == 0))		//Reset Report 
		{
			TimerRegist(TimerAlmReportRetry, Time1Sec*3L);

			//printf("[%s] 15\n", __FUNCTION__);

			if ( NULL == ( AlmSendPtr = TK_ALLOC( ST_ProtocolPtr, 1) ) )
			{
				fw_dbg( D_INFO, VT_RED "AlmSendPtr not memalloc \n" VT_END);
				return;
			}
			
#ifdef NEVER	//2016-01-18
			if (g_SysSts->SysSubID.QEMHS == TOP_NODE_QEMHS)
			{
				for (i = 0; i < 4; i++ ) AlmSendPtr->ip[i] = g_NodeMappingTable[NP_QEMHS_RCU].ip[i];
				AlmSendPtr->SendNodeType = NP_QEMHS_RCU;
			}
			else
			{
				for (i = 0; i < 4; i++ ) AlmSendPtr->ip[i] = g_NodeMappingTable[NP_QMHS_RCU].ip[i];
				AlmSendPtr->SendNodeType = NP_QMHS_RCU;
			}	
#endif /* NEVER */
			TopNodeRptCheck((INT8U *)&AlmSendPtr->ip[0], (INT8U *)&AlmSendPtr->SendNodeType);	//2016-01-18

			ResetAlarmRptFunc(AlmSendPtr);

			TK_FREE(AlmSendPtr);
			
			g_SysSts->AlmSts.AlarmCheckRetryCnt[ALM_TYPE_INX_CURR]++;
			
			//		printf("[%s] 16\n", __FUNCTION__);

			//TimerRegist(TimerAlmReport, Time1Sec*1);//*10L);	//2015-03-03	test 원복해야 함.	50L);		//2016-08-17 check?
			TimerRegist(TimerAlmReport, (Time1Sec*30 + PAU_INIT_SET_TIME));	//2016-08-09 pncr

			fw_dbgf( D_INFO, VT_MAGENTA "ResetAlarmRptFunc AlarmCheckRetryCnt[%d]\n" VT_END, g_SysSts->AlmSts.AlarmCheckRetryCnt[ALM_TYPE_INX_CURR]);
		}
		else	//Alarm Report
		{
			//Ret = SmsDnrAlarmReport(WrcsSer);		
			//USART1Printf("Ret[%d] [%d]\n",Ret, AlarmCheckRetryCnt[ALM_TYPE_INX_CURR]);
			//printf("[%s] 17 AlarmCheckRetryCnt[%d]\n", __FUNCTION__, g_SysSts->AlmSts.AlarmCheckRetryCnt[ALM_TYPE_INX_CURR]);

			if (g_SysSts->AlmSts.AlarmCheckRetryCnt[ALM_TYPE_INX_CURR] == 0)
			{
			//		printf("[%s] 18\n", __FUNCTION__);

				///if (AlarmReportQueueEmpty() == FALSE)	//QUEUE에 Data 있는지 체크 
				Agent_Lock();	//OSSemPend(AlmSem, 0, &err);

				if(DnrAlarmBuffFront[ALM_TYPE_INX_CURR] != DnrAlarmBuffRear[ALM_TYPE_INX_CURR])	//QUEUE에 Data 있는지 체크
				{
					AlarmReportQueueDe(ALM_TYPE_INX_CURR, FALSE);
					//실제 전송 Data, Retry
					//memcpy(AlarmReportBuff[ALM_TYPE_INX_CURR], DnrAlarmBuff[ALM_TYPE_INX_CURR][DnrAlarmBuffFront[ALM_TYPE_INX_CURR]], DnrAlarmBuffCnt[ALM_TYPE_INX_CURR][DnrAlarmBuffFront[ALM_TYPE_INX_CURR]]);

					memcpy((INT8U *)&AlarmReportBuff[ALM_TYPE_INX_CURR][0], (INT8U *)&DnrAlarmBuff[ALM_TYPE_INX_CURR][DnrAlarmBuffFront[ALM_TYPE_INX_CURR]][0], DnrAlarmBuffCnt[ALM_TYPE_INX_CURR][DnrAlarmBuffFront[ALM_TYPE_INX_CURR]]);
					
					AlarmReportBuffCnt[ALM_TYPE_INX_CURR] = DnrAlarmBuffCnt[ALM_TYPE_INX_CURR][DnrAlarmBuffFront[ALM_TYPE_INX_CURR]];

					CurrSendFlag = TRUE;

					//USART1Printf("curr AlarmReportBuffCnt[%d]\n", AlarmReportBuffCnt[ALM_TYPE_INX_CURR]);
				}
				Agent_Unlock();	//OSSemPost(AlmSem);
				//printf("[%s] 19\n", __FUNCTION__);

				

				if (CurrSendFlag == TRUE)
				{
					TimerRegist(TimerAlmReportRetry, Time1Sec*3L);
					//printf("[%s] 20\n", __FUNCTION__);
					
					if (AlarmReportBuffCnt[ALM_TYPE_INX_CURR] > 0)
					{
						//USART1Printf("curr Send1[%d]\n", AlarmReportBuffCnt[ALM_TYPE_INX_CURR]);
						//printf("[%s] 201\n", __FUNCTION__);	
						if ( NULL == ( AlmSendPtr = TK_ALLOC( ST_ProtocolPtr, 1) ) )
						{
							if (DebugCheckFunc(DEBUG_3TH_ALARM_REPORT, DEBUG_2ND_TX_ENABLE))
							{
								fw_dbgf( D_INFO, VT_RED "AlmSendPtr not memalloc \n" VT_END);
							}
							return;
						}				
						
						//최상위 장비 IP Check 해야함.
#ifdef NEVER	//2016-01-18
						if (g_SysSts->SysSubID.QEMHS == TOP_NODE_QEMHS)
						{
							for (i = 0; i < 4; i++ ) AlmSendPtr->ip[i] = g_NodeMappingTable[NP_QEMHS_RCU].ip[i];
							AlmSendPtr->SendNodeType = NP_QEMHS_RCU;
						}
						else
						{
							for (i = 0; i < 4; i++ ) AlmSendPtr->ip[i] = g_NodeMappingTable[NP_QMHS_RCU].ip[i];
							AlmSendPtr->SendNodeType = NP_QMHS_RCU;
						}	
#endif /* NEVER */
						TopNodeRptCheck((INT8U *)&AlmSendPtr->ip[0], (INT8U *)&AlmSendPtr->SendNodeType);	//2016-01-18	
						
						RcodeSetFunc(RCODE_INT_REMS_REPORT, RCODE_PD_REMS, SET, AlmSendPtr);		//Server Report
						GenBodyFrame(g_SysSts->SysSubID.Data[0], g_SysSts->SysSubID.Data[1], g_SysSts->SysSubID.Data[2], AlarmReportBuff[ALM_TYPE_INX_CURR], AlarmReportBuffCnt[ALM_TYPE_INX_CURR], AlarmSCODE, AlmSendPtr, 0, AlmSendPtr->SendNodeType);

						if (DebugCheckFunc(DEBUG_3TH_ALARM_REPORT, DEBUG_2ND_TX_ENABLE)) AlmSendPtr->WRCSSend.debug_st = ON;
						WRCS_ProDataAckTx(AlmSendPtr);
						//AlmSendPtr->WRCSSend.debug_st = OFF;	

						TK_FREE(AlmSendPtr);

						//printf("[%s] 21\n", __FUNCTION__);
					
					}
					g_SysSts->AlmSts.AlarmCheckRetryCnt[ALM_TYPE_INX_CURR]++;
//2015-03-30					AlarmReportSendFlag = TRUE;
				}
								//printf("[%s] 30\n", __FUNCTION__);

			}


			//printf("[%s] 200\n", __FUNCTION__);
		}
	}
	////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////


	////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////
	//Suppression Alarm
	////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////
	if (TimeOverCheck(TimerSupAlmReportRetry))
	{
		TimerRegist(TimerSupAlmReportRetry, Time1Sec*1L);

		if (g_SysSts->AlmSts.FirstAlarmReportFlag)
		{
			if (g_SysSts->BroadSts.ValidBroadcastTimeRecvFlag == FALSE) return; 		//2016-01-27

		
#ifdef NEVER
			if (g_SysSts->SysSubID.QEMHS == TOP_NODE_QEMHS)	//최상위단 Broadcast 받으면 Alarm 보고
			{
					if (g_SysSts->BroadSts.AddOnBroadcastFirstRecvFlag_QEMHS == FALSE) return; 		
			}
			else	if (g_SysSts->BroadSts.AddOnBroadcastFirstRecvFlag_QMHS == FALSE) return; 							
#endif /* NEVER */
		}
		g_SysSts->AlmSts.FirstAlarmReportFlag = FALSE;


		if (g_SysSts->AlmSts.AlarmCheckRetryCnt[ALM_TYPE_INX_SUP] >= 4)
		{
			TimerRegist(TimerSupAlmReportRetry, Time1Sec*1L);
			
			g_SysSts->AlmSts.chkDnrAlarmReport = RESET;
			g_SysSts->AlmSts.AlarmCheckRetryCnt[ALM_TYPE_INX_SUP] = 0;
			g_SysSts->AlmSts.ResetAlarmFlag = TRUE;
//2015-03-30			AlarmReportSendFlag = FALSE;
		}	
		else if (g_SysSts->AlmSts.AlarmCheckRetryCnt[ALM_TYPE_INX_SUP] != 0)		//Retry
		{
			TimerRegist(TimerSupAlmReportRetry, Time1Sec*3L);

			if ( NULL == ( AlmSendPtr = TK_ALLOC( ST_ProtocolPtr, 1) ) )
			{
				if (DebugCheckFunc(DEBUG_3TH_ALARM_REPORT, DEBUG_2ND_TX_ENABLE))
				{
					fw_dbgf( D_INFO, VT_RED "AlmSendPtr not memalloc \n" VT_END);
				}
				return;
			}				
			
			//최상위 장비 IP Check 해야함.
#ifdef NEVER	//2016-01-18
			if (g_SysSts->SysSubID.QEMHS == TOP_NODE_QEMHS)
			{
				for (i = 0; i < 4; i++ ) AlmSendPtr->ip[i] = g_NodeMappingTable[NP_QEMHS_RCU].ip[i];
				AlmSendPtr->SendNodeType = NP_QEMHS_RCU;
			}
			else
			{
				for (i = 0; i < 4; i++ ) AlmSendPtr->ip[i] = g_NodeMappingTable[NP_QMHS_RCU].ip[i];
				AlmSendPtr->SendNodeType = NP_QMHS_RCU;
			}	
#endif /* NEVER */
			TopNodeRptCheck((INT8U *)&AlmSendPtr->ip[0], (INT8U *)&AlmSendPtr->SendNodeType);	//2016-01-18
			
			if (AlarmReportBuffCnt[ALM_TYPE_INX_SUP] > 0)
			{
				//USART1Printf("curr Send2[%d]\n", AlarmReportBuffCnt[ALM_TYPE_INX_CURR]);
				//printf("[%s] 40\n", __FUNCTION__);
				RcodeSetFunc(RCODE_INT_REMS_REPORT, RCODE_PD_REMS, SET, AlmSendPtr);		//Server Report
				GenBodyFrame(g_SysSts->SysSubID.Data[0], g_SysSts->SysSubID.Data[1], g_SysSts->SysSubID.Data[2], AlarmReportBuff[ALM_TYPE_INX_SUP], AlarmReportBuffCnt[ALM_TYPE_INX_SUP], SuppressionAlarmSCODE, AlmSendPtr, 0, AlmSendPtr->SendNodeType);

				if (DebugCheckFunc(DEBUG_3TH_ALARM_REPORT, DEBUG_2ND_TX_ENABLE)) AlmSendPtr->WRCSSend.debug_st = ON;
				WRCS_ProDataAckTx(AlmSendPtr);
				//AlmSendPtr->WRCSSend.debug_st = OFF;	

				TK_FREE(AlmSendPtr);
			}
			else
			{
				TK_FREE(AlmSendPtr);
			}
			
			g_SysSts->AlmSts.AlarmCheckRetryCnt[ALM_TYPE_INX_SUP]++;

			
//2015-03-30			AlarmReportSendFlag = TRUE;

		}
		else	//Alarm Report
		{
			//Ret = SmsDnrAlarmReport(WrcsSer);		
			//USART1Printf("Ret[%d] [%d]\n",Ret, AlarmCheckRetryCnt[ALM_TYPE_INX_SUP]);

			if (g_SysSts->AlmSts.AlarmCheckRetryCnt[ALM_TYPE_INX_SUP] == 0)
			{
				
				///if (AlarmReportQueueEmpty() == FALSE)	//QUEUE에 Data 있는지 체크 
				Agent_Lock();	//OSSemPend(AlmSem, 0, &err);

				if(DnrAlarmBuffFront[ALM_TYPE_INX_SUP] != DnrAlarmBuffRear[ALM_TYPE_INX_SUP])	//QUEUE에 Data 있는지 체크
				{
					AlarmReportQueueDe(ALM_TYPE_INX_SUP, FALSE);
					//실제 전송 Data, Retry
					//memcpy(AlarmReportBuff[ALM_TYPE_INX_SUP], DnrAlarmBuff[ALM_TYPE_INX_SUP][DnrAlarmBuffFront[ALM_TYPE_INX_SUP]], DnrAlarmBuffCnt[ALM_TYPE_INX_SUP][DnrAlarmBuffFront[ALM_TYPE_INX_SUP]]);
					memcpy((INT8U *)&AlarmReportBuff[ALM_TYPE_INX_SUP][0], (INT8U *)&DnrAlarmBuff[ALM_TYPE_INX_SUP][DnrAlarmBuffFront[ALM_TYPE_INX_SUP]][0], DnrAlarmBuffCnt[ALM_TYPE_INX_SUP][DnrAlarmBuffFront[ALM_TYPE_INX_SUP]]);
					AlarmReportBuffCnt[ALM_TYPE_INX_SUP] = DnrAlarmBuffCnt[ALM_TYPE_INX_SUP][DnrAlarmBuffFront[ALM_TYPE_INX_SUP]];

					SupSendFlag = TRUE;

					//USART1Printf("sup AlarmReportBuffCnt[%d]\n", AlarmReportBuffCnt[ALM_TYPE_INX_SUP]);
				}
				Agent_Unlock();	//OSSemPost(AlmSem);

				

				if (SupSendFlag == TRUE)
				{
					TimerRegist(TimerSupAlmReportRetry, Time1Sec*3L);
					if (AlarmReportBuffCnt[ALM_TYPE_INX_SUP] > 0)
					{
						if ( NULL == ( AlmSendPtr = TK_ALLOC( ST_ProtocolPtr, 1) ) )
						{
							if (DebugCheckFunc(DEBUG_3TH_ALARM_REPORT, DEBUG_2ND_TX_ENABLE))
							{
								fw_dbgf( D_INFO, VT_RED "AlmSendPtr not memalloc \n" VT_END);
							}
							return;
						}				
						
						//최상위 장비 IP Check 해야함.
#ifdef NEVER	//2016-01-18
						if (g_SysSts->SysSubID.QEMHS == TOP_NODE_QEMHS)
						{
							for (i = 0; i < 4; i++ ) AlmSendPtr->ip[i] = g_NodeMappingTable[NP_QEMHS_RCU].ip[i];
							AlmSendPtr->SendNodeType = NP_QEMHS_RCU;
						}
						else
						{
							for (i = 0; i < 4; i++ ) AlmSendPtr->ip[i] = g_NodeMappingTable[NP_QMHS_RCU].ip[i];
							AlmSendPtr->SendNodeType = NP_QMHS_RCU;
						}	
#endif /* NEVER */
						TopNodeRptCheck((INT8U *)&AlmSendPtr->ip[0], (INT8U *)&AlmSendPtr->SendNodeType);	//2016-01-18	
						
						RcodeSetFunc(RCODE_INT_REMS_REPORT, RCODE_PD_REMS, SET, AlmSendPtr);		//Server Report
						GenBodyFrame(g_SysSts->SysSubID.Data[0], g_SysSts->SysSubID.Data[1], g_SysSts->SysSubID.Data[2], AlarmReportBuff[ALM_TYPE_INX_SUP], AlarmReportBuffCnt[ALM_TYPE_INX_SUP], SuppressionAlarmSCODE, AlmSendPtr, 0, AlmSendPtr->SendNodeType);

						if (DebugCheckFunc(DEBUG_3TH_ALARM_REPORT, DEBUG_2ND_TX_ENABLE)) AlmSendPtr->WRCSSend.debug_st = ON;
						WRCS_ProDataAckTx(AlmSendPtr);
						//AlmSendPtr->WRCSSend.debug_st = OFF;	

						TK_FREE(AlmSendPtr);

					}
					g_SysSts->AlmSts.AlarmCheckRetryCnt[ALM_TYPE_INX_SUP]++;
//2015-03-30					AlarmReportSendFlag = TRUE;
				}

			}
		}



	}
	////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////
	
}

void ResetAlarmRptFunc (ST_ProtocolPtr *nPtr)
{

	INT8U BuffPos = 0;
	INT16U DataCnt = 0;

	Agent_Lock();	

	BuffPos = AlarmReportQueueEnPos(ALM_TYPE_INX_CURR);

   	AlmReportDataMakeFunc(SET, ALARM, Aid_RcuReset, 16, 
							_USE, _USE, _UNUSE,
							LOC_REMOTE, LOC_SERVICE_MDL,  hinibble(LOC_2ND_RMT_MDL_RCU), lonibble(LOC_2ND_RMT_MDL_RCU), 
							Aid_RcuReset, 	1, (INT8U *)&g_SysSts->AlmSts.ResetCause,
							0, 	0, 0,
							&DataCnt, (INT8U *)&DnrAlarmBuff[ALM_TYPE_INX_CURR][BuffPos][0], NULL);	

	DnrAlarmBuff[ALM_TYPE_INX_CURR][BuffPos][DataCnt++] = 0xFF;		//Time AID
	DnrAlarmBuff[ALM_TYPE_INX_CURR][BuffPos][DataCnt++] = 0xFE;		//Time AID
	DnrAlarmBuff[ALM_TYPE_INX_CURR][BuffPos][DataCnt++] = 6;			//Time Length
	DnrAlarmBuff[ALM_TYPE_INX_CURR][BuffPos][DataCnt++] = g_IRoSts->Systemdatetime.Year;
	DnrAlarmBuff[ALM_TYPE_INX_CURR][BuffPos][DataCnt++] = g_IRoSts->Systemdatetime.Month;
	DnrAlarmBuff[ALM_TYPE_INX_CURR][BuffPos][DataCnt++] = g_IRoSts->Systemdatetime.Day;
	DnrAlarmBuff[ALM_TYPE_INX_CURR][BuffPos][DataCnt++] = g_IRoSts->Systemdatetime.Hour;
	DnrAlarmBuff[ALM_TYPE_INX_CURR][BuffPos][DataCnt++] = g_IRoSts->Systemdatetime.Minute;
	DnrAlarmBuff[ALM_TYPE_INX_CURR][BuffPos][DataCnt++] = g_IRoSts->Systemdatetime.Second;

	DnrAlarmBuffCnt[ALM_TYPE_INX_CURR][BuffPos] = DataCnt;

		
	//실제 전송 Data, Retry
	//memcpy(AlarmReportBuff[ALM_TYPE_INX_CURR], DnrAlarmBuff[ALM_TYPE_INX_CURR], DataCnt);

	memcpy((INT8U *)&AlarmReportBuff[ALM_TYPE_INX_CURR][0], (INT8U *)&DnrAlarmBuff[ALM_TYPE_INX_CURR][BuffPos][0], DataCnt);
	
	AlarmReportBuffCnt[ALM_TYPE_INX_CURR] = DnrAlarmBuffCnt[ALM_TYPE_INX_CURR][BuffPos];

	Agent_Unlock();		

	AlarmReportQueueDe(ALM_TYPE_INX_CURR, TRUE);

	RcodeSetFunc(RCODE_INT_REMS_REPORT, RCODE_PD_REMS, SET, nPtr);
	GenBodyFrame(g_SysSts->SysSubID.Data[0], g_SysSts->SysSubID.Data[1], g_SysSts->SysSubID.Data[2], AlarmReportBuff[ALM_TYPE_INX_CURR], AlarmReportBuffCnt[ALM_TYPE_INX_CURR], AlarmSCODE, nPtr, 0, nPtr->SendNodeType);

	if (DebugCheckFunc(DEBUG_3TH_ALARM_REPORT, DEBUG_2ND_TX_ENABLE)) nPtr->WRCSSend.debug_st = ON;
	WRCS_ProDataAckTx(nPtr);
}

void AlarmReportFunc(void)
{
	INT16U i = 0;

	if(TimeOverCheck(TimerAlmReport))
	{
		//TimerRegist(TimerAlmReport, Time1Sec*1L);
		TimerRegist(TimerAlmReport, Time100mSec);	//2015-09-21
		

		g_SysSts->AlmSts.chkReport = SET;

		if((g_SysSts->AlmSts.chkReport == SET))
		{
			AlarmStatusUpdate();

			if(!g_SysSts->AlmSts.AlarmFirstCheckFlag)
			{
				fw_dbgf(D_INFO, VT_RED "TimerAlmReport\n" VT_END);	
				for(i = 0; i < sizeof(ST_IRO_AlmDataStr); i++)
				{
					*((INT8U *)g_SmsDnrPreAlm + i) = 0;		// init
				}

				if (g_SysSts->AlmSts.ResetCause == EtcReset)
				{
					//if (DebugMode[0] && (DebugMode[2] == 200))
//#ifdef CNPR_TEST_USE
					//USART1Printf("Auto Reset Link Fail Alarm Flag Set\n");
//#endif
					//

					if (DebugCheckFunc(DEBUG_3TH_UDA_AUTO_RESET, DEBUG_2ND_TX_ENABLE))
						fw_dbgf(D_INFO, VT_RED "Auto Reset Link Fail Alarm Flag Set\n" VT_END);	


					if (g_IRoSts->IRoAlm.AutoReset_LinkFail == ALARM) g_IRoSts->IRoAlm.AutoReset_LinkFail = NORMAL;
					g_SmsDnrPreAlm->AutoReset_LinkFail = SET;	
					if (ReadEEprom(Bp_AlarmModeCnt) >= AUTO_RESET_MODE_CNT)
					{
						g_SysSts->AmpSts.AutoResetMode[AUTO_RESET_INDEX_QRO_LINK_FAIL_ALARM].AutoResetSuppression = ENABLE;
						g_IRoSts->IRoAlm.SuppressionReset_LinkFail = ALARM;
						g_SmsDnrAlarm->SuppressionReset_LinkFail = SET;
						g_SmsDnrPreAlm->SuppressionReset_LinkFail = SET;
						g_SmsDnrAlmChange->SuppressionReset_LinkFail = RESET;
						
						g_SysSts->AmpSts.AutoResetMode[AUTO_RESET_INDEX_QRO_LINK_FAIL_ALARM].AlarmModeCnt = 0;

						WriteEEprom(Bp_AlarmModeCnt, 0x00);

						if (DebugCheckFunc(DEBUG_3TH_UDA_AUTO_RESET, DEBUG_2ND_TX_ENABLE))
							fw_dbgf(D_INFO, VT_RED "SuppressionReset_LinkFail Set\n" VT_END);	
						
						//USART1Printf("1 SuppressionReset_LinkFail Flag Set\n");
					}
					
				}
		
				g_SysSts->AlmSts.AlarmFirstCheckFlag = TRUE;
			}

			SmsDnrAlarm_Check();
		}				
	}

#if 0
	INT16U i = 0;

	if(TimeOverCheck(TimerAlmReport))
	{
		//TimerRegist(TimerAlmReport, Time1Sec*1L);
		TimerRegist(TimerAlmReport, Time100mSec);	//2015-09-21

		g_SysSts->AlmSts.chkReport = SET;

		if((g_SysSts->AlmSts.chkReport == SET))
		{
			AlarmStatusUpdate();

			if(!g_SysSts->AlmSts.AlarmFirstCheckFlag)
			{
				for(i = 0; i < sizeof(ST_IRO_AlmDataStr); i++)
				{
					*((INT8U *)g_SmsDnrPreAlm + i) = 0;		// init
				}

				if (g_SysSts->AlmSts.ResetCause == EtcReset)
				{
					//if (DebugMode[0] && (DebugMode[2] == 200))
//#ifdef CNPR_TEST_USE
					//USART1Printf("Auto Reset Link Fail Alarm Flag Set\n");
//#endif
					//

					if (DebugCheckFunc(DEBUG_3TH_UDA_AUTO_RESET, DEBUG_2ND_TX_ENABLE))
						fw_dbgf(D_INFO, VT_RED "Auto Reset Link Fail Alarm Flag Set\n" VT_END);	


					if (g_IRoSts->IRoAlm.AutoReset_LinkFail == ALARM) g_IRoSts->IRoAlm.AutoReset_LinkFail = NORMAL;
					g_SmsDnrPreAlm->AutoReset_LinkFail = SET;	
					if (ReadEEprom(Bp_AlarmModeCnt) >= AUTO_RESET_MODE_CNT)
					{
						g_SysSts->AmpSts.AutoResetMode[AUTO_RESET_INDEX_QRO_LINK_FAIL_ALARM].AutoResetSuppression = ENABLE;
						g_IRoSts->IRoAlm.SuppressionReset_LinkFail = ALARM;
						g_SmsDnrAlarm->SuppressionReset_LinkFail = SET;
						g_SmsDnrPreAlm->SuppressionReset_LinkFail = SET;
						g_SmsDnrAlmChange->SuppressionReset_LinkFail = RESET;
						
						g_SysSts->AmpSts.AutoResetMode[AUTO_RESET_INDEX_QRO_LINK_FAIL_ALARM].AlarmModeCnt = 0;

						WriteEEprom(Bp_AlarmModeCnt, 0x00);

						if (DebugCheckFunc(DEBUG_3TH_UDA_AUTO_RESET, DEBUG_2ND_TX_ENABLE))
							fw_dbgf(D_INFO, VT_RED "SuppressionReset_LinkFail Set\n" VT_END);	
						
						//USART1Printf("1 SuppressionReset_LinkFail Flag Set\n");
					}
					
				}
		
				g_SysSts->AlmSts.AlarmFirstCheckFlag = TRUE;
			}

			SmsDnrAlarm_Check();
		}				
	}
#endif /* NEVER */


}

void AlarmStatusUpdate(void)
{
	if (g_SysSts->AlarmReportTestMode == TRUE)
	{
		memcpy((INT8U *)&g_SmsDnrAlarm->Data , (INT8U *)&g_IRoSts->IRoAlmTest.Data[0], sizeof(ST_IRO_AlmDataStr));	
	}
	else
	{
		memcpy((INT8U *)&g_SmsDnrAlarm->Data[0] , (INT8U *)&g_IRoSts->IRoAlm.Data[0], sizeof(ST_IRO_AlmDataStr));	
	}


#ifdef NEVER
#if 1	//2016-06-24	test 원복 
	memcpy((INT8U *)&g_SmsDnrAlarm->Data[0] , (INT8U *)&g_IRoSts->IRoAlm.Data[0], sizeof(ST_IRO_AlmDataStr));		
//2016-08-17		g_SuppressionAlarm = &g_IRoSts->SuppressionAlm;	//segmentation fault???

#ifdef NEVER	//2015-08-28
	ST_IRO_AlmDataStr *CurAlarm = g_SmsDnrAlarm;
	
	if(g_SysSts->AlmSts.chkDnrAlarmReport == SET) return;

	memcpy((INT8U *)&CurAlarm->Data , (INT8U *)&g_IRoSts->IRoAlm.Data, sizeof(ST_IRO_AlmDataStr));		
#endif /* NEVER */
#endif /* NEVER */
	
#endif /* NEVER */

}

#define SUP_ALARM_CONITUNE_TIME			600		// 1 Min
#define SUP_NORMAL_CONITUNE_TIME		600		// 1 Min

#define SUP_ALARM_CNT					10		// 30회 


INT8U SuppressionAlmUpDate(INT8U DataInx, INT8U BitInx, INT8U *CurSts, INT8U *SupCurSts, INT16U *AlmContiTimer, INT16U *NormalContiTimer, INT8U *AlmCnt)
{
//	if ((CurSts == NULL) || (SupCurSts == NULL)) return FALSE;		//2016-08-17

	////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////
	//2015-11-20
	//UDA Alarm Mask
	if(DataInx == 30)
	{
		switch(BitInx)
		{
			case 0:				//SuppressionReset_DigitalBoard
			case 1:				//SuppressionReset_PDAlarm     
			case 2:				//SuppressionReset_LinkFail    
			case 4:				//AutoReset_DigitalBoard
			case 5:				//AutoReset_PDAlarm     
			case 6:				//AutoReset_LinkFail    
			case 7:				//RvsSpurious    
				BitRst(*SupCurSts, BitInx);		//Suppression Alarm Clear : Normal

				return FALSE;
			break;	
		}
	}
/*
	else if(DataInx == 21)
	{
		switch(BitInx)
		{
			case 1:				//AutoReset_DigitalBoard
			case 2:				//AutoReset_PDAlarm     
			case 3:				//AutoReset_LinkFail    
			case 4:				//RvsSpurious    
				BitRst(*SupCurSts, BitInx);		//Suppression Alarm Clear : Normal
				return FALSE;
			break;
		}
	}
 */
	////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////

	//////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////
	// Suppression 해제 체크 
	//////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////
	if (BitRead(*CurSts, BitInx) == NORMAL) (*NormalContiTimer)++;		//현재 알람 상태 Noraml 유지시  Noraml 유지 Counter 증가. 1Sec단위 
	else 									 *NormalContiTimer = 0;		//Clear


#if 0
	//if (DebugMode[0] && (DebugMode[2] == 110))	
	if ((DataInx == 0) && (BitInx == 6))	// Temp Lmt
	{
		USART1Printf("[%s] DataInx[%d] BitInx[%d]\n", __FUNCTION__, DataInx, BitInx);
		USART1Printf("[%s] CurSts Bit[%d], NormalContiTimer[%d]\n", __FUNCTION__, BitRead(*CurSts, BitInx), *NormalContiTimer);
		USART1Printf("\n");
	}
#endif /* NEVER */

	if (*NormalContiTimer >= SUP_NORMAL_CONITUNE_TIME)		//Normal Counter가 SUP_NORMAL_CONITUNE_TIME만큼 유지 되면 Suppression Alarm Clear
	{
		BitRst(*SupCurSts, BitInx);				//Suppression Alarm Clear : Normal


#if 0
		//if (DebugMode[0] && (DebugMode[2] == 110))	
		if ((DataInx == 0) && (BitInx == 6))	// Temp Lmt
		{
			USART1Printf("[%s] SupCurSts Bit[%d], NormalContiTimer[%d]\n", __FUNCTION__, BitRead(*SupCurSts, BitInx), *NormalContiTimer);
			USART1Printf("\n");
		}
#endif /* NEVER */

		//Init
		*AlmContiTimer = 0;				//Suppression Alarm Continue Timer Clear;
		*NormalContiTimer = 0;			//Suppression NormalTimer Continue Timer Clear;
		*AlmCnt = 0;					//Suppression Alarm Continue Counter Clear;

#if 0
		//if (DebugMode[0] && (DebugMode[2] == 110))	
		if ((DataInx == 0) && (BitInx == 6))	// Temp Lmt
		{
			USART1Printf("[%s] Sup Normal[0x%02X]\n", __FUNCTION__, *SupCurSts);
			USART1Printf("\n");
		}
#endif /* NEVER */

		return TRUE;		// Suppression Alarm Clear 발생.
	}
	//////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////

	//////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////
	// Suppression 알람 발생  체크 
	//////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////

	if (*AlmCnt > 0) (*AlmContiTimer)++;		// 알람 발생 Report 후 Counter 증가. 1Sec단위 
	else             *AlmContiTimer = 0;		// 알람 발생 Report 후 Counter 증가. 1Sec단위 

#if 0
	if ((DataInx == 0) && (BitInx == 6))	// Temp Lmt
	{
		USART1Printf("[%s] DataInx[%d] BitInx[%d]\n", __FUNCTION__, DataInx, BitInx);
		USART1Printf("[%s] CurSts Bit[%d], AlmCnt[%d], AlmContiTimer[%d]\n", __FUNCTION__, BitRead(*CurSts, BitInx), *AlmCnt, *AlmContiTimer);
		USART1Printf("\n");
	}
#endif /* NEVER */


	if (*AlmCnt >= SUP_ALARM_CNT)
	{
		BitSet(*SupCurSts, BitInx);			//Suppression Alarm 발생.

		*AlmContiTimer = (SUP_ALARM_CONITUNE_TIME + 1);			// Suppression Alarm Timer 재설정.

#if 0
		//if (DebugMode[0] && (DebugMode[2] == 110))	
		if ((DataInx == 0) && (BitInx == 6))	// Temp Lmt
		{
			USART1Printf("[%s] Sup Alarm[%d] [0x%02X]\n", __FUNCTION__, BitRead(*SupCurSts, BitInx), *SupCurSts);
			USART1Printf("\n");
		}
#endif /* NEVER */

		return TRUE;	// Suppression 알람 발생.
	}
	else
	{
		if (*AlmContiTimer >= SUP_ALARM_CONITUNE_TIME)		//알람 발생 Counter가 SUP_NORMAL_CONITUNE_TIME만큼 유지 되면 Suppressio Alarm Clear
		{
			*AlmContiTimer = 0;				//Suppression Alarm Continue Timer Clear;
			*NormalContiTimer = 0;			//Suppression NormalTimer Continue Timer Clear;
			*AlmCnt = 0;					//Suppression Alarm Continue Counter Clear;
		}
	}

	return FALSE;
	//////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////

}

void SuppressionAlarmCheckUpdate(void)
{
	INT8U 	DataInx = 0, BitInx = 0;

	INT8U 	*CurSts;
	INT8U 	*SupCurSts;

	INT16U 	*AlmTimer;
	INT16U 	*NormalTimer;

	INT8U 	*AlmCnt;
	
	INT8U 	DataLen = 0;

	CurSts 		= (INT8U *)g_SmsDnrAlarm;
	SupCurSts 	= (INT8U *)&g_IRoSts->SuppressionAlm;	//2016-08-17	SupCurSts 	= (INT8U *)g_SuppressionAlarm;			
	
	AlmCnt 		= (INT8U *)g_SmsDnrOccuAlmCnt;
	
	AlmTimer 	= (INT16U *)g_SuppressionOccuAlmTimer;
	NormalTimer = (INT16U *)g_SuppressionNormalTimer;
	
	DataLen = sizeof(ST_IRO_AlmDataStr);

	for(DataInx = 0; DataInx < DataLen; DataInx++)
	{
		 for(BitInx = 0; BitInx < 8; BitInx++)
		 {
			SuppressionAlmUpDate(DataInx, BitInx, (CurSts + DataInx), (SupCurSts + DataInx)
										, (AlmTimer + (DataInx*8) + BitInx)
										, (NormalTimer + (DataInx*8) + BitInx)
										, (AlmCnt + (DataInx*8) + BitInx));
		 }
	}
	
}



#define AlmTimerCnt 	1//10
#define AlmTimer1Sec	10	//10
#define AlmTimer1_5Sec	15	//10

INT8U UPdateAlarm(INT8U DataIndex, INT8U *CurSts, INT8U *PreSts, INT8U Bit, INT8U *ChangeFlag, INT8U Mask, INT8U *AlarmTimer, INT8U *OccuAlmCnt, INT8U OccuAlmCheckFlag)
{
//	if ((CurSts == NULL) || (PreSts == NULL)) return FALSE;		//2016-08-17

	if(BitRead(Mask, Bit))
	{
//		USART1Printf("[%s] Mask DataIndex[%d] Bit[%d]\n", __FUNCTION__, DataIndex, Bit);

		BitRst(*ChangeFlag, Bit);		
		return FALSE;	//2015-03-12, Suppression 알람 발생(1)시 Mask
	}

	BitRst(*ChangeFlag, Bit);

	// if(!BitRead(Mask, Bit)) return FALSE;

	if( BitRead(*CurSts, Bit) ==  BitRead(*PreSts, Bit))
	{
	 	if ( (DataIndex == 18) ||	// FwdAmpOnOff_WLte21_S
	 		 (DataIndex == 19) ||	// FwdAmpOnOff_WLte21_M
	 		 (DataIndex == 20) ||	// FwdAmpOnOff_2G_Lte08_S
	 		 (DataIndex == 21) ||	// FwdAmpOnOff_Lte08_M
			 (DataIndex == 22) ||	// FwdAmpOnOff_Lte18_S
	 		 (DataIndex == 23) ||	// FwdAmpOnOff_Lte18_M
	 		 (DataIndex == 24) ||	// FwdAmpOnOff_Lte26_S
	 		 (DataIndex == 25) )	// FwdAmpOnOff_Lte26_M	 		 
	 	{
			switch(Bit)
			{
				case 4:
					*AlarmTimer = AlmTimer1Sec;		// 100mSec * 10 	1Sec
				break;
				
				default:
					*AlarmTimer = AlmTimerCnt;
				break;
			}
	 	}
	 	//2016-06-13
	 	else if ( (DataIndex == 5) ||	// DrvRvsAmpOnOff_WLte21_M 		Bit1, 	DrvRvsAmpOnOff_WLte21_S 	Bit5
		 		  (DataIndex == 6) ||	// DrvRvsAmpOnOff_Lte08_M 		Bit1,  	DrvRvsAmpOnOff_2G_Lte08_S 	Bit5
		 		  (DataIndex == 7) ||	// DrvRvsAmpOnOff_Lte18_M 		Bit1,  	DrvRvsAmpOnOff_Lte18_S 		Bit5
		 		  (DataIndex == 8) ||	// DrvRvsAmpOnOff_Lte26_20M_M 	Bit1,  	DrvRvsAmpOnOff_Lte26_20M_S 	Bit5
		 		  (DataIndex == 9) )	// DrvRvsAmpOnOff_Lte26_10M_M 	Bit1,  	DrvRvsAmpOnOff_Lte26_10M_S 	Bit5
	 	{
			switch(Bit)
			{
				case 1:
					*AlarmTimer = AlmTimer1_5Sec;		// 100mSec * 10 	1Sec		MIMO
				break;
				case 5:
					*AlarmTimer = AlmTimer1_5Sec;		// 100mSec * 10 	1Sec		SISO
				break;				
				default:
					*AlarmTimer = AlmTimerCnt;
				break;
			}
	 	}	 	 	
		else if(DataIndex == 31)	//2018-05-29 2018 PNCR		//2018-04-18 Rvs Spurios Suppersion
		{
			switch(Bit)
			{
				case 5:				//SuppressionReset_RvsSpurious
					*AlarmTimer = 30;	//100mSec *3 = 3Sec		AlmTimer1Sec;		// 100mSec * 10 	1Sec
				break;
				
				default:
					*AlarmTimer = AlmTimerCnt;
				break;
			}
		}	 	
	 	else
	 	{
			*AlarmTimer = AlmTimerCnt;				//2015-10-16	즉시
	 	}
	
		//USART1Printf("AlarmTimer[%d],Bit[%d]\n",*AlarmTimer, Bit);
	}
	else
	{
		if(*AlarmTimer == 0)	//2015-10-16
		{
			if(BitRead(*CurSts, Bit))
			{
				BitSet(*PreSts, Bit);
				//BitSet(*SupAlmFlag, Bit);		//알람 발생 후 Sup 알람 시간 및 Counter 체크하기 위한 Flag

				if (OccuAlmCheckFlag == TRUE)
				{
					if (OccuAlmCnt != NULL)	//2016-0816
					{
						(*OccuAlmCnt)++;
					}
				}
			}
			else
			{
				BitRst(*PreSts, Bit);

				//BitSet(*SupNorFlag, Bit);		//Normal 발생 후 Sup 알람 시간 및 Counter 체크하기 위한 Flag
			}
			BitSet(*ChangeFlag, Bit);

			//USART1Printf("up [%d][0x%x]\n",DataIndex, Bit);

			//*AlarmTimer = AlmTimerCnt;		//2015-03-13

			return TRUE;
		}
		else	//2015-10-16
		{
			if (*AlarmTimer > 0) *AlarmTimer = *AlarmTimer - 1;
			else 				  *AlarmTimer = 0;
		}
#if 0
		if ((DataIndex == 0) && (Bit == 6))
		{
			USART1Printf("2 Time[%d] CurSts[0x%x]PreSts[0x%x]\n",*AlarmTimer, *CurSts, *PreSts);
		}
#endif

	}

#if 0
	if ((DataIndex == 0) && (Bit == 6))
	{
		USART1Printf("3 Time[%d] CurSts[0x%x]PreSts[0x%x]\n",*AlarmTimer, *CurSts, *PreSts);
	}
#endif
	return FALSE;
}

#ifdef NEVER	//2015-08-28

INT8U UPdateAlarm(INT8U DataIndex, INT8U *CurSts, INT8U *PreSts, INT8U Bit, INT8U *ChangeFlag, INT8U Mask, INT8U *AlarmTimer)
{

	BitRst(*ChangeFlag, Bit);

	// if(!BitRead(Mask, Bit)) return FALSE;

	if( BitRead(*CurSts, Bit) ==  BitRead(*PreSts, Bit))
	{
	 	if (DataIndex == 8) 	// SuppressionReset
	 	{
			switch(Bit)
			{
				case 7:
				case 6:
				case 5:
					*AlarmTimer = 1;		// 바로
				break;
				
				default:
					*AlarmTimer = 10;
				break;
			}
	 	}
	 	else if (DataIndex == 21)	//AutoReset
	 	{
			switch(Bit)
			{
				case 1:
				case 2:
				case 3:
					*AlarmTimer = 1;		// 바로
				break;
				
				default:
					*AlarmTimer = 10;
				break;
			}
	 	}
	 	else
	 	{
			*AlarmTimer = 10;
	 	}
	
		//2014-08-19 *AlarmTimer = 10;//AlmTimerCnt;
		//USART1Printf("AlarmTimer[%d],Bit[%d]\n",*AlarmTimer, Bit);
	}
	else
	{
		if(*AlarmTimer == 0)
		{
			if(BitRead(*CurSts, Bit))	 BitSet(*PreSts, Bit);
			else						 BitRst(*PreSts, Bit);
			BitSet(*ChangeFlag, Bit);
			return TRUE;
		}
		else *AlarmTimer = *AlarmTimer - 1;
	}
 
 return FALSE;
}
#endif /* NEVER */

INT32U DnrAlarmCheckUpdate(INT8U TotMask)
{

	INT8U i = 0, j = 0;
	
	INT8U *CurSts;
	INT8U *PreSts;  
	INT8U *ChangeFlag;
	INT8U *AlarmTimer;
	
	INT8U *SupCurSts;
	INT8U *SupPreSts;  
	INT8U *SupChangeFlag;
	INT8U *SupAlarmTimer;

	INT8U *OccuAlmCnt;

	INT8U DataLen = 0;

	INT32U  CurrtCnt = 0;
	INT32U  SupCnt = 0;
	
	CurSts = (INT8U *)g_SmsDnrAlarm;
	PreSts = (INT8U *)g_SmsDnrPreAlm;  
	ChangeFlag = (INT8U *)g_SmsDnrAlmChange;
	AlarmTimer = (INT8U *)g_SmsDnrAlmTimer;

	SupCurSts = (INT8U *)&g_IRoSts->SuppressionAlm;//2016-08-17	SupCurSts = (INT8U *)g_SuppressionAlarm;
	SupPreSts = (INT8U *)g_SuppressionPreAlm;  
	SupChangeFlag = (INT8U *)g_SuppressionAlmChange;
	SupAlarmTimer = (INT8U *)g_SuppressionAlmTimer;

	
	DataLen = sizeof(ST_IRO_AlmDataStr);

	//SupAlmStartFlag 	= (INT8U *)SuppressionOccuAlmStart;
	//SupNormalStartFlag 	= (INT8U *)SuppressionOccuNormalStart;
	OccuAlmCnt 			= (INT8U *)g_SmsDnrOccuAlmCnt;

	//Suppression Alarm Update
	SuppressionAlarmCheckUpdate();


	for(i = 0; i < DataLen; i++)
	{
		 for(j = 0; j < 8; j++)
		 {
			//Current Alarm Report Check
			CurrtCnt += UPdateAlarm(i, CurSts + i, PreSts + i, j
							, ChangeFlag + i, g_IRoSts->SuppressionAlm.Data[i]					
							, AlarmTimer + i*8 + j
							, (OccuAlmCnt + i*8 + j), TRUE);

			//Suppression Alarm Report Check
			SupCnt   += UPdateAlarm(i, SupCurSts + i, SupPreSts + i, j
							, SupChangeFlag + i, 0					
							, SupAlarmTimer + i*8 + j
							, 0, FALSE);
		 }
	}

	if(TotMask)
	{
		 for(i = 0; i < sizeof(ST_IRO_AlmDataStr); i++)
		 {
		 	*PreSts++ = *CurSts++;
		 	*SupPreSts++ = *SupCurSts++;
	 	}
		 return FALSE;	 // Mask 이면 check 하지 않는다.
	}
	
	if ((CurrtCnt != 0) || (SupCnt != 0)) return TRUE;
	
	return FALSE;
#ifdef NEVER	//2015-08-28
	INT8U	i = 0, j = 0;
	INT8U *CurSts;
	INT8U *PreSts;  
	INT8U *ChangeFlag;
	INT8U *AlarmTimer;
	INT8U DataLen;

	//INT8U *Mask = (INT8U *)&DnrMask;
	INT32U  tCnt = 0;
	
	CurSts = (INT8U *)g_SmsDnrAlarm;
	PreSts = (INT8U *)g_SmsDnrPreAlm;  
	ChangeFlag = (INT8U *)g_SmsDnrAlmChange;
	AlarmTimer = (INT8U *)g_SmsDnrAlmTimer;
	DataLen = sizeof(ST_IRO_AlmDataStr);
	
	for(i = 0; i < DataLen; i++)
	{
		 for(j = 0; j < 8; j++)
		 {

			tCnt += UPdateAlarm(i, CurSts + i,PreSts + i, j
							, ChangeFlag + i, 0	//NULL/* *(Mask + i)*/
							, AlarmTimer + i*8 + j);
		 }
	}

	if(TotMask)
	{
		 for(i = 0; i < sizeof(ST_IRO_AlmDataStr); i++) *PreSts++ = *CurSts++;
		 return FALSE;	 // Mask 이면 check 하지 않는다.
	}
	
	if(tCnt != 0) return TRUE;
	return FALSE;
#endif /* NEVER */
}

void SmsDnrAlarm_Check(void)
{
	//2015-08-28 
	INT8U  i = 0;
//	INT8U  err = 0;
	INT8U  ChangeFlag = FALSE;
	INT8U  BuffPos = 0;
	
//	printf("[%s] 1\n", __FUNCTION__);
	if( DnrAlarmCheckUpdate(g_IRoSts->AlarmMask) != 0)
	{
//		printf("[%s] 2\n", __FUNCTION__);
	
		g_SysSts->AlmSts.chkDnrAlarmReport = SET;
		//USART1Printf("[%s]Start\n", __FUNCTION__);
		//Curren Alarm
		for ( i = 0; i < sizeof(ST_IRO_AlmDataStr); i++)
		{
			if (g_SmsDnrAlmChange->Data[i] > 0)
			{
				ChangeFlag = TRUE;
//				USART1Printf("cur[%s] i[%d] = [0x%X]\n", __FUNCTION__, i, SmsDnrAlmChange->Data[i]);
				break;
			}
		}
		
		if (ChangeFlag == TRUE) 
		{
					//printf("[%s] 3\n", __FUNCTION__);

			Agent_Lock();	//OSSemPend(AlmSem, 0, &err);
		
			BuffPos = AlarmReportQueueEnPos(ALM_TYPE_INX_CURR);
			DnrAlarmBuffCnt[ALM_TYPE_INX_CURR][BuffPos] = SmsDnrAlarmReport(ALM_TYPE_INX_CURR, g_SmsDnrAlarm, g_SmsDnrAlmChange, (INT8U *)&DnrAlarmBuff[ALM_TYPE_INX_CURR][BuffPos][0], BuffPos);

			Agent_Unlock();	//OSSemPost(AlmSem);
					//printf("[%s] 4 BuffPos[%d]\n", __FUNCTION__, BuffPos);
		}

		//Suppression Alarm
		ChangeFlag = FALSE;
		for ( i = 0; i < sizeof(ST_IRO_AlmDataStr); i++)
		{
			if (g_SuppressionAlmChange->Data[i] > 0)
			{
				ChangeFlag = TRUE;
//				USART1Printf("sup[%s] i[%d] = [0x%X]\n", __FUNCTION__, i, SuppressionAlmChange->Data[i]);
				break;
			}
		}
		
		if (ChangeFlag == TRUE) 
		{
					printf("[%s] 5\n", __FUNCTION__);

			Agent_Lock();	//OSSemPend(AlmSem, 0, &err);
		
			BuffPos = AlarmReportQueueEnPos(ALM_TYPE_INX_SUP);
			//2016-08-17	DnrAlarmBuffCnt[ALM_TYPE_INX_SUP][BuffPos] = SmsDnrAlarmReport(ALM_TYPE_INX_SUP, g_SuppressionAlarm, g_SuppressionAlmChange,(INT8U *)&DnrAlarmBuff[ALM_TYPE_INX_SUP][BuffPos][0], BuffPos);

			DnrAlarmBuffCnt[ALM_TYPE_INX_SUP][BuffPos] = SmsDnrAlarmReport(ALM_TYPE_INX_SUP, &g_IRoSts->SuppressionAlm, g_SuppressionAlmChange,(INT8U *)&DnrAlarmBuff[ALM_TYPE_INX_SUP][BuffPos][0], BuffPos);


			Agent_Unlock();	//OSSemPost(AlmSem);
					printf("[%s] 6 BuffPos[%d]\n", __FUNCTION__, BuffPos);

		}
		//USART1Printf("[%s]End\n", __FUNCTION__);

//		printf("[%s] 7\n", __FUNCTION__);
		
	}
	//USART1Printf("QMROSts->AlarmMask[%d],chkDnrAlarmReport[%d]\n",QMROSts->AlarmMask,chkDnrAlarmReport);	

	
#ifdef NEVER		//2015-08-28
	if(g_SysSts->AlmSts.chkDnrAlarmReport == SET)return;

	if( DnrAlarmCheckUpdate(g_IRoSts->AlarmMask) != ENABLE) g_SysSts->AlmSts.chkDnrAlarmReport = SET;
	//USART1Printf("QMROSts->AlarmMask[%d],chkDnrAlarmReport[%d]\n",QMROSts->AlarmMask,chkDnrAlarmReport);	
#endif /* NEVER */
}


INT16U SmsDnrAlarmReport(INT8U AlmType, ST_IRO_AlmDataStr *CurAlarm, ST_IRO_AlmDataStr *ChangeAlarm, INT8U *CurrBuff, INT8U BuffPos)//__ProtocolPtr *nPtr )	//Alarm Report Data ?? ? QUEUE ??
{

	INT16U DataCnt = 0;
	INT16U nRet = 0;
	INT8U  i = 0;
	INT8U TimeVal[10] = {0x00,};	
	INT8U AlarmCauseDataVal[2] = {0,};		
//	INT16U RealDelay = 0;
//	INT8U  SendDelay[2] ={ 0, 0};
	
//	ST_IRO_AlmDataStr *CurAlarm = g_SmsDnrAlarm;

	memset(CurrBuff, 0x00, ALARM_BUF_MAX);
	TimeVal[0] = 0xFF;		//Time AID
	TimeVal[1] = 0xFE;		//Time AID
	TimeVal[2] = 6;			//Time Length
	TimeVal[3] = g_IRoSts->Systemdatetime.Year;
	TimeVal[4] = g_IRoSts->Systemdatetime.Month;
	TimeVal[5] = g_IRoSts->Systemdatetime.Day;
	TimeVal[6] = g_IRoSts->Systemdatetime.Hour;
	TimeVal[7] = g_IRoSts->Systemdatetime.Minute;
	TimeVal[8] = g_IRoSts->Systemdatetime.Second;

	/////////////////////////////////////////////////////////////////
	// 0. Env
	//BatteryLow
  	AlmReportDataMakeFunc(ChangeAlarm->BatteryLow, CurAlarm->BatteryLow, Aid_BatteryLow, 12, 
							_USE, _UNUSE, _UNUSE,
							LOC_REMOTE, LOC_SERVICE_MDL, hinibble(LOC_2ND_RMT_MDL_PSU), lonibble(LOC_2ND_RMT_MDL_PSU), 
							0, 	0, 0,
							0, 	0, 0,
							&DataCnt, CurrBuff, TimeVal);	
	//StsConFail
   	AlmReportDataMakeFunc(ChangeAlarm->StsConFail, CurAlarm->StsConFail, Aid_StsConFail, 12, 
							_USE, _UNUSE, _UNUSE,
							LOC_REMOTE, LOC_SERVICE_MDL, hinibble(LOC_2ND_RMT_MDL_RCU), lonibble(LOC_2ND_RMT_MDL_RCU), 
							0, 	0, 0,
							0, 	0, 0,
							&DataCnt, CurrBuff, TimeVal);
	//DCFail	
   	AlmReportDataMakeFunc(ChangeAlarm->DC0Fail, CurAlarm->DC0Fail, Aid_DCFail, 12, 
							_USE, _UNUSE, _UNUSE,
							LOC_REMOTE, LOC_SERVICE_MDL, hinibble(LOC_2ND_RMT_MDL_PSU), lonibble(LOC_2ND_RMT_MDL_PSU), 
							0, 	0, 0,
							0, 	0, 0,
							&DataCnt, CurrBuff, TimeVal);
	//ACFail	
   	AlmReportDataMakeFunc(ChangeAlarm->ACFail, CurAlarm->ACFail, Aid_ACFail, 12, 
							_USE, _UNUSE, _UNUSE,
							LOC_REMOTE, LOC_SERVICE_MDL, hinibble(LOC_2ND_RMT_MDL_PSU), lonibble(LOC_2ND_RMT_MDL_PSU),  
							0, 	0, 0,
							0, 	0, 0,
							&DataCnt, CurrBuff, TimeVal);
#ifdef NEVER	//2017-06-21 Fan
	//Fan1Fail
   	AlmReportDataMakeFunc(ChangeAlarm->Fan1Fail, CurAlarm->Fan1Fail, Aid_Fan1Fail, 12, 
							_USE, _UNUSE, _UNUSE,
							LOC_REMOTE, LOC_SERVICE_MDL, hinibble(LOC_2ND_RMT_MDL_RPT), lonibble(LOC_2ND_RMT_MDL_RPT),  
							0, 	0, 0,
							0, 	0, 0,
							&DataCnt, CurrBuff, TimeVal);
#endif /* NEVER */
	//Fan2Fail
   	AlmReportDataMakeFunc(ChangeAlarm->Fan2Fail, CurAlarm->Fan2Fail, Aid_Fan2Fail, 12, 
							_USE, _UNUSE, _UNUSE,
							LOC_REMOTE, LOC_SERVICE_MDL, hinibble(LOC_2ND_RMT_MDL_DTU_C0M), lonibble(LOC_2ND_RMT_MDL_DTU_C0M),  
							0, 	0, 0,
							0, 	0, 0,
							&DataCnt, CurrBuff, TimeVal);
	//TempUpperLmt
   	AlmReportDataMakeFunc(ChangeAlarm->TempUpperLmt, CurAlarm->TempUpperLmt, Aid_TempUpperLmt, 20, 
							_USE, _USE, _USE,
							LOC_REMOTE, LOC_SERVICE_MDL, hinibble(LOC_2ND_RMT_MDL_RPT), lonibble(LOC_2ND_RMT_MDL_RPT),  
							Aid_CurrentTemp, 	1, (INT8U *)&g_IRoSts->CurrentTemp,
							Aid_TempUpperLmt, 	1, (INT8U *)&g_IRoSts->TempUpperLmt,
							&DataCnt, CurrBuff, TimeVal);
	//DoorOpen
   	AlmReportDataMakeFunc(ChangeAlarm->DoorOpen, CurAlarm->DoorOpen, Aid_DoorOpen, 12, 
							_USE, _UNUSE, _UNUSE,
							LOC_REMOTE, LOC_SERVICE_MDL, hinibble(LOC_2ND_RMT_MDL_RPT), lonibble(LOC_2ND_RMT_MDL_RPT),  
							0, 	0, 0,
							0, 	0, 0,
							&DataCnt, CurrBuff, TimeVal);	
	/////////////////////////////////////////////////////////////////
	// 1
	//Dc1Ripple		//2025 pncr 25-12-03
   	AlmReportDataMakeFunc(ChangeAlarm->Dc1Ripple, CurAlarm->Dc1Ripple, Aid_Dc1Ripple, 12, 
							_USE, _UNUSE, _UNUSE,
							LOC_REMOTE, LOC_SERVICE_MDL, hinibble(LOC_2ND_RMT_MDL_PSU), lonibble(LOC_2ND_RMT_MDL_PSU),  
							0, 	0, 0,
							0, 	0, 0,
							&DataCnt, CurrBuff, TimeVal);
	//Dc1Fan		//2025 pncr 25-12-03
   	AlmReportDataMakeFunc(ChangeAlarm->Dc1Fan, CurAlarm->Dc1Fan, Aid_Dc1Fan, 12, 
							_USE, _UNUSE, _UNUSE,
							LOC_REMOTE, LOC_SERVICE_MDL, hinibble(LOC_2ND_RMT_MDL_PSU), lonibble(LOC_2ND_RMT_MDL_PSU),  
							0, 	0, 0,
							0, 	0, 0,
							&DataCnt, CurrBuff, TimeVal);
	//2017-06-21 Fan
	//ExtFanMimoAlm
   	AlmReportDataMakeFunc(ChangeAlarm->ExtFanMimoAlm, CurAlarm->ExtFanMimoAlm, Aid_ExtFanMimoAlm, 12, 
							_USE, _UNUSE, _UNUSE,
							LOC_REMOTE, LOC_SERVICE_MDL, hinibble(LOC_2ND_RMT_MDL_RPT), lonibble(LOC_2ND_RMT_MDL_RPT),  
							0, 	0, 0,
							0, 	0, 0,
							&DataCnt, CurrBuff, TimeVal);
	//ExtFanSisoAlm
   	AlmReportDataMakeFunc(ChangeAlarm->ExtFanSisoAlm, CurAlarm->ExtFanSisoAlm, Aid_ExtFanSisoAlm, 12, 
							_USE, _UNUSE, _UNUSE,
							LOC_REMOTE, LOC_SERVICE_MDL, hinibble(LOC_2ND_RMT_MDL_RPT), lonibble(LOC_2ND_RMT_MDL_RPT),  
							0, 	0, 0,
							0, 	0, 0,
							&DataCnt, CurrBuff, TimeVal);							


	
	//BatteryFail
   	AlmReportDataMakeFunc(ChangeAlarm->BatteryFail, CurAlarm->BatteryFail, Aid_BatteryFail, 12, 
							_USE, _UNUSE, _UNUSE,
							LOC_REMOTE, LOC_SERVICE_MDL, hinibble(LOC_2ND_RMT_MDL_PSU), lonibble(LOC_2ND_RMT_MDL_PSU),  
							0, 	0, 0,
							0, 	0, 0,
							&DataCnt, CurrBuff, TimeVal);
	//LbsLDOff	
   	AlmReportDataMakeFunc(ChangeAlarm->LbsLDOff, CurAlarm->LbsLDOff, Aid_LBSLDOff, 12, 
							_USE, _UNUSE, _UNUSE,
							LOC_REMOTE, LOC_SERVICE_MDL, hinibble(LOC_2ND_RMT_MDL_DTU_C0M), lonibble(LOC_2ND_RMT_MDL_DTU_C0M),  
							0, 	0, 0,
							0, 	0, 0,
							&DataCnt, CurrBuff, TimeVal);
	//Pp2sSignalSts	
   	AlmReportDataMakeFunc(ChangeAlarm->Pp2sSignalSts, CurAlarm->Pp2sSignalSts, Aid_Pp2sSignalSts, 12, 
							_USE, _UNUSE, _UNUSE,
							LOC_REMOTE, LOC_SERVICE_MDL, hinibble(LOC_2ND_RMT_MDL_DTU_C0M), lonibble(LOC_2ND_RMT_MDL_DTU_C0M), 
							0, 	0, 0,
							0, 	0, 0,
							&DataCnt, CurrBuff, TimeVal);
	/////////////////////////////////////////////////////////////////
	// 2. Optic
	//if (GetiRoRcuType() == __MiBOS_IRO_SISO)
	//{
		//ExtBip0Alarm
	   	AlmReportDataMakeFunc(ChangeAlarm->ExtBip0Alarm, CurAlarm->ExtBip0Alarm, Aid_ExtBip0Alarm, 23, 
								_USE, _USE, _USE,
								LOC_REMOTE, LOC_SERVICE_MDL, hinibble(LOC_2ND_RMT_MDL_DTU_EXT_PORT0), lonibble(LOC_2ND_RMT_MDL_DTU_EXT_PORT0), 
								Aid_ExtBip0SumCnt, 	4, (INT8U *)&g_IRoSts->ExtBip0SumCnt[0],
								Aid_EBER, 			1, (INT8U *)&g_IRoSts->EBER,				
								&DataCnt, CurrBuff, TimeVal);	
		//ExtPD0LowerLmt
	  	AlmReportDataMakeFunc(ChangeAlarm->ExtPD0LowerLmt, CurAlarm->ExtPD0LowerLmt, Aid_ExtPD0PwrLowerLmt, 20, 
								_USE, _USE, _USE,
								LOC_REMOTE, LOC_SERVICE_MDL, hinibble(LOC_2ND_RMT_MDL_DTU_EXT_PORT0), lonibble(LOC_2ND_RMT_MDL_DTU_EXT_PORT0), 
								Aid_ExtPD0Pwr, 			1, (INT8U *)&g_IRoSts->ExtPD0Pwr,
								Aid_ExtPD0PwrLowerLmt, 	1, (INT8U *)&g_IRoSts->ExtPD0PwrLowerLmt,
								&DataCnt, CurrBuff, TimeVal);
		//ExtPD0Fail	
	   	AlmReportDataMakeFunc(ChangeAlarm->ExtPD0Fail, CurAlarm->ExtPD0Fail, Aid_ExtPDFail, 20, 
								_USE, _USE, _USE,
								LOC_REMOTE, LOC_SERVICE_MDL, hinibble(LOC_2ND_RMT_MDL_DTU_EXT_PORT0), lonibble(LOC_2ND_RMT_MDL_DTU_EXT_PORT0), 
								Aid_ExtOpt0Alarm, 	1, (INT8U *)&g_IRoSts->ExtOpt0Alarm.Data,
								Aid_ExtPD0Pwr, 		1, (INT8U *)&g_IRoSts->ExtPD0Pwr,
								&DataCnt, CurrBuff, TimeVal);
		//ExtLD0Fail	
	   	AlmReportDataMakeFunc(ChangeAlarm->ExtLD0Fail, CurAlarm->ExtLD0Fail, Aid_ExtLDFail, 16, 
								_USE, _USE, _UNUSE,
								LOC_REMOTE, LOC_SERVICE_MDL, hinibble(LOC_2ND_RMT_MDL_DTU_EXT_PORT0), lonibble(LOC_2ND_RMT_MDL_DTU_EXT_PORT0), 
								Aid_ExtOpt0Alarm, 	1, (INT8U *)&g_IRoSts->ExtOpt0Alarm.Data,
								0, 	0, 0,
								&DataCnt, CurrBuff, TimeVal);
	//}
	//Bip0Alarm							
   	AlmReportDataMakeFunc(ChangeAlarm->Bip0Alarm, CurAlarm->Bip0Alarm, Aid_Bip0Alarm, 23, 
							_USE, _USE, _USE,
							LOC_REMOTE, LOC_SERVICE_MDL, hinibble(LOC_2ND_RMT_MDL_DTU_PORT0), lonibble(LOC_2ND_RMT_MDL_DTU_PORT0), 
							Aid_Bip0SumCnt, 	4, (INT8U *)&g_IRoSts->Bip0SumCnt[0],
							Aid_EBER, 			1, (INT8U *)&g_IRoSts->EBER,				
							&DataCnt, CurrBuff, TimeVal);	
	//PD0LowerLmt
  	AlmReportDataMakeFunc(ChangeAlarm->PD0LowerLmt, CurAlarm->PD0LowerLmt, Aid_PD0PwrLowerLmt, 20, 
							_USE, _USE, _USE,
							LOC_REMOTE, LOC_SERVICE_MDL, hinibble(LOC_2ND_RMT_MDL_DTU_PORT0), lonibble(LOC_2ND_RMT_MDL_DTU_PORT0), 
							Aid_PD0Pwr, 	1, (INT8U *)&g_IRoSts->PD0Pwr,
							Aid_PD0PwrLowerLmt, 	1, (INT8U *)&g_IRoSts->PD0PwrLowerLmt,
							&DataCnt, CurrBuff, TimeVal);
	//PD0Fail	
   	AlmReportDataMakeFunc(ChangeAlarm->PD0Fail, CurAlarm->PD0Fail, Aid_PD0Fail, 20, 
							_USE, _USE, _USE,
							LOC_REMOTE, LOC_SERVICE_MDL, hinibble(LOC_2ND_RMT_MDL_DTU_PORT0), lonibble(LOC_2ND_RMT_MDL_DTU_PORT0), 
							Aid_Opt0Alarm, 	1, (INT8U *)&g_IRoSts->Opt0Alarm.Data,
							Aid_PD0Pwr, 	1, (INT8U *)&g_IRoSts->PD0Pwr,
							&DataCnt, CurrBuff, TimeVal);
	//LD0Fail	
   	AlmReportDataMakeFunc(ChangeAlarm->LD0Fail, CurAlarm->LD0Fail, Aid_LD0Fail, 16, 
							_USE, _USE, _UNUSE,
							LOC_REMOTE, LOC_SERVICE_MDL, hinibble(LOC_2ND_RMT_MDL_DTU_PORT0), lonibble(LOC_2ND_RMT_MDL_DTU_PORT0), 
							Aid_Opt0Alarm, 	1, (INT8U *)&g_IRoSts->Opt0Alarm.Data,
							0, 	0, 0,
							&DataCnt, CurrBuff, TimeVal);
	/////////////////////////////////////////////////////////////////
	// 3
	/////////////////////////////////////////////////////////////////
	// 4
	/////////////////////////////////////////////////////////////////
	// 5. Drive Amp
	if (GetiRoRcuType() == __MiBOS_IRO_MIMO)
	{
		//DrvRvsAmpOnOff_WLte21_M
	   	AlmReportDataMakeFunc(ChangeAlarm->DrvRvsAmpOnOff_WLte21_M, CurAlarm->DrvRvsAmpOnOff_WLte21_M, Aid_DrvRvsAmpOnOff_WLte21_M, 12, 
								_USE, _UNUSE, _UNUSE,
								LOC_REMOTE, LOC_SERVICE_3G_LTE21, LOC_2ND_SERVICE_RX1_MIMO, LOC_2ND_SERVICE_SERTOR0,
								0, 	0, 0,
								0, 	0, 0,
								&DataCnt, CurrBuff, TimeVal);	
		//LocalFail_WLte21_M	
	   	AlmReportDataMakeFunc(ChangeAlarm->LocalFail_WLte21_M, CurAlarm->LocalFail_WLte21_M, Aid_LocalFail_WLte21_M, 12, 
								_USE, _UNUSE, _UNUSE,
								LOC_REMOTE, LOC_SERVICE_3G_LTE21, LOC_2ND_SERVICE_RX1_MIMO, LOC_2ND_SERVICE_SERTOR0,
								0, 	0, 0,
								0, 	0, 0,
								&DataCnt, CurrBuff, TimeVal);	
		//RvsAmpFail_WLte21_M
	   	AlmReportDataMakeFunc(ChangeAlarm->RvsAmpFail_WLte21_M, CurAlarm->RvsAmpFail_WLte21_M, Aid_RvsAmpFail_WLte21_M, 12, 
								_USE, _UNUSE, _UNUSE,
								LOC_REMOTE, LOC_SERVICE_3G_LTE21, LOC_2ND_SERVICE_RX1_MIMO, LOC_2ND_SERVICE_SERTOR0,
								0, 	0, 0,
								0, 	0, 0,
								&DataCnt, CurrBuff, TimeVal);	
#ifdef NEVER
		//FwdAmpFail_WLte21_M
	   	AlmReportDataMakeFunc(ChangeAlarm->FwdAmpFail_WLte21_M, CurAlarm->FwdAmpFail_WLte21_M, Aid_FwdAmpFail_WLte21_M, 12, 
								_USE, _UNUSE, _UNUSE,
								LOC_REMOTE, LOC_SERVICE_3G_LTE21, LOC_2ND_SERVICE_TX1_MIMO, LOC_2ND_SERVICE_SERTOR0,
								0, 	0, 0,
								0, 	0, 0,
								&DataCnt, CurrBuff, TimeVal);	
#endif /* NEVER */
	}

	//LocalFail_WLte21_S	
   	AlmReportDataMakeFunc(ChangeAlarm->LocalFail_WLte21_S, CurAlarm->LocalFail_WLte21_S, Aid_LocalFail_WLte21_S, 12, 
							_USE, _UNUSE, _UNUSE,
							LOC_REMOTE, LOC_SERVICE_3G_LTE21, LOC_2ND_SERVICE_RX0_SISO, LOC_2ND_SERVICE_SERTOR0,
							0, 	0, 0,
							0, 	0, 0,
							&DataCnt, CurrBuff, TimeVal);	
	//DrvRvsAmpOnOff_WLte21_S
   	AlmReportDataMakeFunc(ChangeAlarm->DrvRvsAmpOnOff_WLte21_S, CurAlarm->DrvRvsAmpOnOff_WLte21_S, Aid_DrvRvsAmpOnOff_WLte21_S, 12, 
							_USE, _UNUSE, _UNUSE,
							LOC_REMOTE, LOC_SERVICE_3G_LTE21, LOC_2ND_SERVICE_RX0_SISO, LOC_2ND_SERVICE_SERTOR0,
							0, 	0, 0,
							0, 	0, 0,
							&DataCnt, CurrBuff, TimeVal);	
	//RvsAmpFail_WLte21_S
   	AlmReportDataMakeFunc(ChangeAlarm->RvsAmpFail_WLte21_S, CurAlarm->RvsAmpFail_WLte21_S, Aid_RvsAmpFail_WLte21_S, 12, 
							_USE, _UNUSE, _UNUSE,
							LOC_REMOTE, LOC_SERVICE_3G_LTE21, LOC_2ND_SERVICE_RX0_SISO, LOC_2ND_SERVICE_SERTOR0,
							0, 	0, 0,
							0, 	0, 0,
							&DataCnt, CurrBuff, TimeVal);	
#ifdef NEVER
	//FwdAmpFail_WLte21_S
   	AlmReportDataMakeFunc(ChangeAlarm->FwdAmpFail_WLte21_S, CurAlarm->FwdAmpFail_WLte21_S, Aid_FwdAmpFail_WLte21_S, 12, 
							_USE, _UNUSE, _UNUSE,
							LOC_REMOTE, LOC_SERVICE_3G_LTE21, LOC_2ND_SERVICE_TX0_SISO, LOC_2ND_SERVICE_SERTOR0,
							0, 	0, 0,
							0, 	0, 0,
							&DataCnt, CurrBuff, TimeVal);	
#endif /* NEVER */
	/////////////////////////////////////////////////////////////////
	// 6
	if (GetiRoRcuType() == __MiBOS_IRO_MIMO)
	{
		//LocalFail_Lte08_M	
	   	AlmReportDataMakeFunc(ChangeAlarm->LocalFail_Lte08_M, CurAlarm->LocalFail_Lte08_M, Aid_LocalFail_Lte08_M, 12, 
								_USE, _UNUSE, _UNUSE,
								LOC_REMOTE, LOC_SERVICE_LTE08, LOC_2ND_SERVICE_RX1_MIMO, LOC_2ND_SERVICE_SERTOR0,
								0, 	0, 0,
								0, 	0, 0,
								&DataCnt, CurrBuff, TimeVal);	
		//DrvRvsAmpOnOff_Lte08_M
	   	AlmReportDataMakeFunc(ChangeAlarm->DrvRvsAmpOnOff_Lte08_M, CurAlarm->DrvRvsAmpOnOff_Lte08_M, Aid_DrvRvsAmpOnOff_Lte08_M, 12, 
								_USE, _UNUSE, _UNUSE,
								LOC_REMOTE, LOC_SERVICE_LTE08, LOC_2ND_SERVICE_RX1_MIMO, LOC_2ND_SERVICE_SERTOR0,
								0, 	0, 0,
								0, 	0, 0,
								&DataCnt, CurrBuff, TimeVal);	
		//RvsAmpFail_Lte08_M
	   	AlmReportDataMakeFunc(ChangeAlarm->RvsAmpFail_Lte08_M, CurAlarm->RvsAmpFail_Lte08_M, Aid_RvsAmpFail_Lte08_M, 12, 
								_USE, _UNUSE, _UNUSE,
								LOC_REMOTE, LOC_SERVICE_LTE08, LOC_2ND_SERVICE_RX1_MIMO, LOC_2ND_SERVICE_SERTOR0,
								0, 	0, 0,
								0, 	0, 0,
								&DataCnt, CurrBuff, TimeVal);	
#ifdef NEVER
		//FwdAmpFail_Lte08_M
	   	AlmReportDataMakeFunc(ChangeAlarm->FwdAmpFail_Lte08_M, CurAlarm->FwdAmpFail_Lte08_M, Aid_FwdAmpFail_Lte08_M, 12, 
								_USE, _UNUSE, _UNUSE,
								LOC_REMOTE, LOC_SERVICE_LTE08, LOC_2ND_SERVICE_TX1_MIMO, LOC_2ND_SERVICE_SERTOR0,
								0, 	0, 0,
								0, 	0, 0,
								&DataCnt, CurrBuff, TimeVal);		
#endif /* NEVER */
	}

	//LocalFail_2G_Lte08_S	
   	AlmReportDataMakeFunc(ChangeAlarm->LocalFail_2G_Lte08_S, CurAlarm->LocalFail_2G_Lte08_S, Aid_LocalFail_2G_Lte08_S, 12, 
							_USE, _UNUSE, _UNUSE,
							LOC_REMOTE, LOC_SERVICE_2G_LTE08, LOC_2ND_SERVICE_RX0_SISO, LOC_2ND_SERVICE_SERTOR0,
							0, 	0, 0,
							0, 	0, 0,
							&DataCnt, CurrBuff, TimeVal);	
	//DrvRvsAmpOnOff_2G_Lte08_S
   	AlmReportDataMakeFunc(ChangeAlarm->DrvRvsAmpOnOff_2G_Lte08_S, CurAlarm->DrvRvsAmpOnOff_2G_Lte08_S, Aid_DrvRvsAmpOnOff_2G_Lte08_S, 12, 
							_USE, _UNUSE, _UNUSE,
							LOC_REMOTE, LOC_SERVICE_2G_LTE08, LOC_2ND_SERVICE_RX0_SISO, LOC_2ND_SERVICE_SERTOR0,
							0, 	0, 0,
							0, 	0, 0,
							&DataCnt, CurrBuff, TimeVal);	
	//RvsAmpFail_2G_Lte08_S
   	AlmReportDataMakeFunc(ChangeAlarm->RvsAmpFail_2G_Lte08_S, CurAlarm->RvsAmpFail_2G_Lte08_S, Aid_RvsAmpFail_2G_Lte08_S, 12, 
							_USE, _UNUSE, _UNUSE,
							LOC_REMOTE, LOC_SERVICE_2G_LTE08, LOC_2ND_SERVICE_RX0_SISO, LOC_2ND_SERVICE_SERTOR0,
							0, 	0, 0,
							0, 	0, 0,
							&DataCnt, CurrBuff, TimeVal);	
#ifdef NEVER
	//FwdAmpFail_2G_Lte08_S
   	AlmReportDataMakeFunc(ChangeAlarm->FwdAmpFail_2G_Lte08_S, CurAlarm->FwdAmpFail_2G_Lte08_S, Aid_FwdAmpFail_2G_Lte08_S, 12, 
							_USE, _UNUSE, _UNUSE,
							LOC_REMOTE, LOC_SERVICE_2G_LTE08, LOC_2ND_SERVICE_TX0_SISO, LOC_2ND_SERVICE_SERTOR0,
							0, 	0, 0,
							0, 	0, 0,
							&DataCnt, CurrBuff, TimeVal);
#endif /* NEVER */
	/////////////////////////////////////////////////////////////////
	// 7
	if (GetiRoRcuType() == __MiBOS_IRO_MIMO)
	{
		//LocalFail_Lte18_M	
	   	AlmReportDataMakeFunc(ChangeAlarm->LocalFail_Lte18_M, CurAlarm->LocalFail_Lte18_M, Aid_LocalFail_Lte18_M, 12, 
								_USE, _UNUSE, _UNUSE,
								LOC_REMOTE, LOC_SERVICE_LTE18, LOC_2ND_SERVICE_RX1_MIMO, LOC_2ND_SERVICE_SERTOR0,
								0, 	0, 0,
								0, 	0, 0,
								&DataCnt, CurrBuff, TimeVal);	
		//DrvRvsAmpOnOff_Lte18_M
	   	AlmReportDataMakeFunc(ChangeAlarm->DrvRvsAmpOnOff_Lte18_M, CurAlarm->DrvRvsAmpOnOff_Lte18_M, Aid_DrvRvsAmpOnOff_Lte18_M, 12, 
								_USE, _UNUSE, _UNUSE,
								LOC_REMOTE, LOC_SERVICE_LTE18, LOC_2ND_SERVICE_RX1_MIMO, LOC_2ND_SERVICE_SERTOR0,
								0, 	0, 0,
								0, 	0, 0,
								&DataCnt, CurrBuff, TimeVal);	
		//RvsAmpFail_Lte18_M
	   	AlmReportDataMakeFunc(ChangeAlarm->RvsAmpFail_Lte18_M, CurAlarm->RvsAmpFail_Lte18_M, Aid_RvsAmpFail_Lte18_M, 12, 
								_USE, _UNUSE, _UNUSE,
								LOC_REMOTE, LOC_SERVICE_LTE18, LOC_2ND_SERVICE_RX1_MIMO, LOC_2ND_SERVICE_SERTOR0,
								0, 	0, 0,
								0, 	0, 0,
								&DataCnt, CurrBuff, TimeVal);	
#ifdef NEVER
		//FwdAmpFail_Lte18_M
	   	AlmReportDataMakeFunc(ChangeAlarm->FwdAmpFail_Lte18_M, CurAlarm->FwdAmpFail_Lte18_M, Aid_FwdAmpFail_Lte18_M, 12, 
								_USE, _UNUSE, _UNUSE,
								LOC_REMOTE, LOC_SERVICE_LTE18, LOC_2ND_SERVICE_TX1_MIMO, LOC_2ND_SERVICE_SERTOR0,
								0, 	0, 0,
								0, 	0, 0,
								&DataCnt, CurrBuff, TimeVal);		
#endif /* NEVER */
	}

	//LocalFail_Lte18_S	
   	AlmReportDataMakeFunc(ChangeAlarm->LocalFail_Lte18_S, CurAlarm->LocalFail_Lte18_S, Aid_LocalFail_Lte18_S, 12, 
							_USE, _UNUSE, _UNUSE,
							LOC_REMOTE, LOC_SERVICE_LTE18, LOC_2ND_SERVICE_RX0_SISO, LOC_2ND_SERVICE_SERTOR0,
							0, 	0, 0,
							0, 	0, 0,
							&DataCnt, CurrBuff, TimeVal);	
	//DrvRvsAmpOnOff_Lte18_S
   	AlmReportDataMakeFunc(ChangeAlarm->DrvRvsAmpOnOff_Lte18_S, CurAlarm->DrvRvsAmpOnOff_Lte18_S, Aid_DrvRvsAmpOnOff_Lte18_S, 12, 
							_USE, _UNUSE, _UNUSE,
							LOC_REMOTE, LOC_SERVICE_LTE18, LOC_2ND_SERVICE_RX0_SISO, LOC_2ND_SERVICE_SERTOR0,
							0, 	0, 0,
							0, 	0, 0,
							&DataCnt, CurrBuff, TimeVal);	
	//RvsAmpFail_Lte18_S
   	AlmReportDataMakeFunc(ChangeAlarm->RvsAmpFail_Lte18_S, CurAlarm->RvsAmpFail_Lte18_S, Aid_RvsAmpFail_Lte18_S, 12, 
							_USE, _UNUSE, _UNUSE,
							LOC_REMOTE, LOC_SERVICE_LTE18, LOC_2ND_SERVICE_RX0_SISO, LOC_2ND_SERVICE_SERTOR0,
							0, 	0, 0,
							0, 	0, 0,
							&DataCnt, CurrBuff, TimeVal);	
#ifdef NEVER
	//FwdAmpFail_Lte18_S
   	AlmReportDataMakeFunc(ChangeAlarm->FwdAmpFail_Lte18_S, CurAlarm->FwdAmpFail_Lte18_S, Aid_FwdAmpFail_Lte18_S, 12, 
							_USE, _UNUSE, _UNUSE,
							LOC_REMOTE, LOC_SERVICE_LTE18, LOC_2ND_SERVICE_TX0_SISO, LOC_2ND_SERVICE_SERTOR0,
							0, 	0, 0,
							0, 	0, 0,
							&DataCnt, CurrBuff, TimeVal);		
#endif /* NEVER */
	/////////////////////////////////////////////////////////////////
	// 8
	if (GetiRoRcuType() == __MiBOS_IRO_MIMO)
	{
		//LocalFail_Lte26_20M_M	
	   	AlmReportDataMakeFunc(ChangeAlarm->LocalFail_Lte26_20M_M, CurAlarm->LocalFail_Lte26_20M_M, Aid_LocalFail_Lte26_20M_M, 12, 
								_USE, _UNUSE, _UNUSE,
								LOC_REMOTE, LOC_SERVICE_LTE4TH_20M, LOC_2ND_SERVICE_RX1_MIMO, LOC_2ND_SERVICE_SERTOR0,
								0, 	0, 0,
								0, 	0, 0,
								&DataCnt, CurrBuff, TimeVal);	
		//DrvRvsAmpOnOff_Lte26_20M_M
	   	AlmReportDataMakeFunc(ChangeAlarm->DrvRvsAmpOnOff_Lte26_20M_M, CurAlarm->DrvRvsAmpOnOff_Lte26_20M_M, Aid_DrvRvsAmpOnOff_Lte26_20M_M, 12, 
								_USE, _UNUSE, _UNUSE,
								LOC_REMOTE, LOC_SERVICE_LTE4TH_20M, LOC_2ND_SERVICE_RX1_MIMO, LOC_2ND_SERVICE_SERTOR0,
								0, 	0, 0,
								0, 	0, 0,
								&DataCnt, CurrBuff, TimeVal);	
		//RvsAmpFail_Lte26_20M_M
	   	AlmReportDataMakeFunc(ChangeAlarm->RvsAmpFail_Lte26_20M_M, CurAlarm->RvsAmpFail_Lte26_20M_M, Aid_RvsAmpFail_Lte26_20M_M, 12, 
								_USE, _UNUSE, _UNUSE,
								LOC_REMOTE, LOC_SERVICE_LTE4TH_20M, LOC_2ND_SERVICE_RX1_MIMO, LOC_2ND_SERVICE_SERTOR0,
								0, 	0, 0,
								0, 	0, 0,
								&DataCnt, CurrBuff, TimeVal);	
	}

	//LocalFail_Lte26_20M_S	
   	AlmReportDataMakeFunc(ChangeAlarm->LocalFail_Lte26_20M_S, CurAlarm->LocalFail_Lte26_20M_S, Aid_LocalFail_Lte26_20M_S, 12, 
							_USE, _UNUSE, _UNUSE,
							LOC_REMOTE, LOC_SERVICE_LTE4TH_20M, LOC_2ND_SERVICE_RX0_SISO, LOC_2ND_SERVICE_SERTOR0,
							0, 	0, 0,
							0, 	0, 0,
							&DataCnt, CurrBuff, TimeVal);	
	//DrvRvsAmpOnOff_Lte26_20M_S
   	AlmReportDataMakeFunc(ChangeAlarm->DrvRvsAmpOnOff_Lte26_20M_S, CurAlarm->DrvRvsAmpOnOff_Lte26_20M_S, Aid_DrvRvsAmpOnOff_Lte26_20M_S, 12, 
							_USE, _UNUSE, _UNUSE,
							LOC_REMOTE, LOC_SERVICE_LTE4TH_20M, LOC_2ND_SERVICE_RX0_SISO, LOC_2ND_SERVICE_SERTOR0,
							0, 	0, 0,
							0, 	0, 0,
							&DataCnt, CurrBuff, TimeVal);	
	//RvsAmpFail_Lte26_20M_S
   	AlmReportDataMakeFunc(ChangeAlarm->RvsAmpFail_Lte26_20M_S, CurAlarm->RvsAmpFail_Lte26_20M_S, Aid_RvsAmpFail_Lte26_20M_S, 12, 
							_USE, _UNUSE, _UNUSE,
							LOC_REMOTE, LOC_SERVICE_LTE4TH_20M, LOC_2ND_SERVICE_RX0_SISO, LOC_2ND_SERVICE_SERTOR0,
							0, 	0, 0,
							0, 	0, 0,
							&DataCnt, CurrBuff, TimeVal);	
#ifdef NEVER
	//FwdAmpFail_Lte26_20M_10M_S	
   	AlmReportDataMakeFunc(ChangeAlarm->FwdAmpFail_Lte26_20M_10M_S, CurAlarm->FwdAmpFail_Lte26_20M_10M_S, Aid_FwdAmpFail_Lte26_20M_10M_S, 12, 
							_USE, _UNUSE, _UNUSE,
							LOC_REMOTE, LOC_SERVICE_LTE4TH_20M, LOC_2ND_SERVICE_TX0_SISO, LOC_2ND_SERVICE_SERTOR0,
							0, 	0, 0,
							0, 	0, 0,
							&DataCnt, CurrBuff, TimeVal);	
#endif /* NEVER */
	/////////////////////////////////////////////////////////////////
	// 9
	if (GetiRoRcuType() == __MiBOS_IRO_MIMO)
	{
		//LocalFail_Lte26_10M_M	
	   	AlmReportDataMakeFunc(ChangeAlarm->LocalFail_Lte26_10M_M, CurAlarm->LocalFail_Lte26_10M_M, Aid_LocalFail_Lte26_10M_M, 12, 
								_USE, _UNUSE, _UNUSE,
								LOC_REMOTE, LOC_SERVICE_LTE4TH_10M, LOC_2ND_SERVICE_RX1_MIMO, LOC_2ND_SERVICE_SERTOR0,
								0, 	0, 0,
								0, 	0, 0,
								&DataCnt, CurrBuff, TimeVal);	
		//DrvRvsAmpOnOff_Lte26_10M_M
	   	AlmReportDataMakeFunc(ChangeAlarm->DrvRvsAmpOnOff_Lte26_10M_M, CurAlarm->DrvRvsAmpOnOff_Lte26_10M_M, Aid_DrvRvsAmpOnOff_Lte26_10M_M, 12, 
								_USE, _UNUSE, _UNUSE,
								LOC_REMOTE, LOC_SERVICE_LTE4TH_10M, LOC_2ND_SERVICE_RX1_MIMO, LOC_2ND_SERVICE_SERTOR0,
								0, 	0, 0,
								0, 	0, 0,
								&DataCnt, CurrBuff, TimeVal);	
		//RvsAmpFail_Lte26_10M_M
	   	AlmReportDataMakeFunc(ChangeAlarm->RvsAmpFail_Lte26_10M_M, CurAlarm->RvsAmpFail_Lte26_10M_M, Aid_RvsAmpFail_Lte26_10M_M, 12, 
								_USE, _UNUSE, _UNUSE,
								LOC_REMOTE, LOC_SERVICE_LTE4TH_10M, LOC_2ND_SERVICE_RX1_MIMO, LOC_2ND_SERVICE_SERTOR0,
								0, 	0, 0,
								0, 	0, 0,
								&DataCnt, CurrBuff, TimeVal);	
	}

	//LocalFail_Lte26_10M_S	
   	AlmReportDataMakeFunc(ChangeAlarm->LocalFail_Lte26_10M_S, CurAlarm->LocalFail_Lte26_10M_S, Aid_LocalFail_Lte26_10M_S, 12, 
							_USE, _UNUSE, _UNUSE,
							LOC_REMOTE, LOC_SERVICE_LTE4TH_10M, LOC_2ND_SERVICE_RX0_SISO, LOC_2ND_SERVICE_SERTOR0,
							0, 	0, 0,
							0, 	0, 0,
							&DataCnt, CurrBuff, TimeVal);	
	//DrvRvsAmpOnOff_Lte26_10M_S
   	AlmReportDataMakeFunc(ChangeAlarm->DrvRvsAmpOnOff_Lte26_10M_S, CurAlarm->DrvRvsAmpOnOff_Lte26_10M_S, Aid_DrvRvsAmpOnOff_Lte26_10M_S, 12, 
							_USE, _UNUSE, _UNUSE,
							LOC_REMOTE, LOC_SERVICE_LTE4TH_10M, LOC_2ND_SERVICE_RX0_SISO, LOC_2ND_SERVICE_SERTOR0,
							0, 	0, 0,
							0, 	0, 0,
							&DataCnt, CurrBuff, TimeVal);	
	//RvsAmpFail_Lte26_10M_S
   	AlmReportDataMakeFunc(ChangeAlarm->RvsAmpFail_Lte26_10M_S, CurAlarm->RvsAmpFail_Lte26_10M_S, Aid_RvsAmpFail_Lte26_10M_S, 12, 
							_USE, _UNUSE, _UNUSE,
							LOC_REMOTE, LOC_SERVICE_LTE4TH_10M, LOC_2ND_SERVICE_RX0_SISO, LOC_2ND_SERVICE_SERTOR0,
							0, 	0, 0,
							0, 	0, 0,
							&DataCnt, CurrBuff, TimeVal);	

#ifdef NEVER
	if (GetiRoRcuType() == __MiBOS_IRO_MIMO)
	{
		//FwdAmpFail_Lte26_20M_10M_M	
	   	AlmReportDataMakeFunc(ChangeAlarm->FwdAmpFail_Lte26_20M_10M_M, CurAlarm->FwdAmpFail_Lte26_20M_10M_M, Aid_FwdAmpFail_Lte26_20M_10M_M, 12, 
								_USE, _UNUSE, _UNUSE,
								LOC_REMOTE, LOC_SERVICE_LTE4TH_10M, LOC_2ND_SERVICE_TX1_MIMO, LOC_2ND_SERVICE_SERTOR0,
								0, 	0, 0,
								0, 	0, 0,
								&DataCnt, CurrBuff, TimeVal);	
	}
#endif /* NEVER */
	/////////////////////////////////////////////////////////////////
	// 10
	/////////////////////////////////////////////////////////////////
	// 11
	/////////////////////////////////////////////////////////////////
	// 12. Forward
	if (GetiRoRcuType() == __MiBOS_IRO_MIMO)
	{
		//FwdOutLowerLmt_Lte08_M
		if (CurAlarm->FwdOutLowerLmt_Lte08_M == ALARM)
			memcpy(AlarmCauseDataVal, (INT8U *)&g_IRoSts->A_FwdOutLowerLmt[PAU_LTE08_M_INX][0], 2);
		else
			memcpy(AlarmCauseDataVal, (INT8U *)&g_IRoSts->N_FwdOutLowerLmt[PAU_LTE08_M_INX][0] , 2);
			
	   	AlmReportDataMakeFunc(ChangeAlarm->FwdOutLowerLmt_Lte08_M, CurAlarm->FwdOutLowerLmt_Lte08_M, Aid_FwdOutLowerLmt_Lte08_M, 22, 
								_USE, _USE, _USE,
								LOC_REMOTE, LOC_SERVICE_LTE08, LOC_2ND_SERVICE_TX1_MIMO, LOC_2ND_SERVICE_SERTOR0, 
								Aid_FwdPwr_Lte08_M, 			2, AlarmCauseDataVal,//(INT8U *)&g_IRoSts->FwdPwr_Lte08_M,
								Aid_FwdOutLowerLmt_Lte08_M, 	2, (INT8U *)&g_IRoSts->FwdOutLowerLmt_Lte08_M,
								&DataCnt, CurrBuff, TimeVal);
		//FwdOutUpperLmt_Lte08_M
		if (CurAlarm->FwdOutUpperLmt_Lte08_M == ALARM)
			memcpy(AlarmCauseDataVal, (INT8U *)&g_IRoSts->A_FwdOutUpperLmt[PAU_LTE08_M_INX][0], 2);
		else
			memcpy(AlarmCauseDataVal, (INT8U *)&g_IRoSts->N_FwdOutUpperLmt[PAU_LTE08_M_INX][0] , 2);
	   	AlmReportDataMakeFunc(ChangeAlarm->FwdOutUpperLmt_Lte08_M, CurAlarm->FwdOutUpperLmt_Lte08_M, Aid_FwdOutUpperLmt_Lte08_M, 22, 
								_USE, _USE, _USE,
								LOC_REMOTE, LOC_SERVICE_LTE08, LOC_2ND_SERVICE_TX1_MIMO, LOC_2ND_SERVICE_SERTOR0, 
								Aid_FwdPwr_Lte08_M, 			2, AlarmCauseDataVal,//(INT8U *)&g_IRoSts->FwdPwr_Lte08_M,
								Aid_FwdOutUpperLmt_Lte08_M, 	2, (INT8U *)&g_IRoSts->FwdOutUpperLmt_Lte08_M,
								&DataCnt, CurrBuff, TimeVal);
	}

	//FwdOutLowerLmt_2G_Lte08_S
	if (CurAlarm->FwdOutLowerLmt_2G_Lte08_S == ALARM)
		memcpy(AlarmCauseDataVal, (INT8U *)&g_IRoSts->A_FwdOutLowerLmt[PAU_2G_LTE08_S_INX][0], 2);
	else
		memcpy(AlarmCauseDataVal, (INT8U *)&g_IRoSts->N_FwdOutLowerLmt[PAU_2G_LTE08_S_INX][0] , 2);
		
   	AlmReportDataMakeFunc(ChangeAlarm->FwdOutLowerLmt_2G_Lte08_S, CurAlarm->FwdOutLowerLmt_2G_Lte08_S, Aid_FwdOutLowerLmt_2G_Lte08_S, 22, 
							_USE, _USE, _USE,
							LOC_REMOTE, LOC_SERVICE_2G_LTE08, LOC_2ND_SERVICE_TX0_SISO, LOC_2ND_SERVICE_SERTOR0, 
							Aid_FwdPwr_2G_Lte08_S, 			2, AlarmCauseDataVal,//(INT8U *)&g_IRoSts->FwdPwr_2G_Lte08_S,
							Aid_FwdOutLowerLmt_2G_Lte08_S, 	2, (INT8U *)&g_IRoSts->FwdOutLowerLmt_2G_Lte08_S,
							&DataCnt, CurrBuff, TimeVal);
	//FwdOutUpperLmt_2G_Lte08_S
	if (CurAlarm->FwdOutUpperLmt_2G_Lte08_S == ALARM)
		memcpy(AlarmCauseDataVal, (INT8U *)&g_IRoSts->A_FwdOutUpperLmt[PAU_2G_LTE08_S_INX][0], 2);
	else
		memcpy(AlarmCauseDataVal, (INT8U *)&g_IRoSts->N_FwdOutUpperLmt[PAU_2G_LTE08_S_INX][0] , 2);
   	AlmReportDataMakeFunc(ChangeAlarm->FwdOutUpperLmt_2G_Lte08_S, CurAlarm->FwdOutUpperLmt_2G_Lte08_S, Aid_FwdOutUpperLmt_2G_Lte08_S, 22, 
							_USE, _USE, _USE,
							LOC_REMOTE, LOC_SERVICE_2G_LTE08, LOC_2ND_SERVICE_TX0_SISO, LOC_2ND_SERVICE_SERTOR0, 
							Aid_FwdPwr_2G_Lte08_S, 			2, AlarmCauseDataVal,//(INT8U *)&g_IRoSts->FwdPwr_2G_Lte08_S,
							Aid_FwdOutUpperLmt_2G_Lte08_S, 	2, (INT8U *)&g_IRoSts->FwdOutUpperLmt_2G_Lte08_S,
							&DataCnt, CurrBuff, TimeVal);

	if (GetiRoRcuType() == __MiBOS_IRO_MIMO)
	{
		//FwdOutLowerLmt_WLte21_M
		if (CurAlarm->FwdOutLowerLmt_WLte21_M == ALARM)
			memcpy(AlarmCauseDataVal, (INT8U *)&g_IRoSts->A_FwdOutLowerLmt[PAU_WLTE21_M_INX][0], 2);
		else
			memcpy(AlarmCauseDataVal, (INT8U *)&g_IRoSts->N_FwdOutLowerLmt[PAU_WLTE21_M_INX][0] , 2);
	   	AlmReportDataMakeFunc(ChangeAlarm->FwdOutLowerLmt_WLte21_M, CurAlarm->FwdOutLowerLmt_WLte21_M, Aid_FwdOutLowerLmt_WLte21_M, 22, 
								_USE, _USE, _USE,
								LOC_REMOTE, LOC_SERVICE_3G_LTE21, LOC_2ND_SERVICE_TX1_MIMO, LOC_2ND_SERVICE_SERTOR0, 
								Aid_FwdPwr_WLte21_M, 			2, AlarmCauseDataVal,//(INT8U *)&g_IRoSts->FwdPwr_WLte21_M,
								Aid_FwdOutLowerLmt_WLte21_M, 	2, (INT8U *)&g_IRoSts->FwdOutLowerLmt_WLte21_M,
								&DataCnt, CurrBuff, TimeVal);
		//FwdOutUpperLmt_WLte21_M
		if (CurAlarm->FwdOutUpperLmt_WLte21_M == ALARM)
			memcpy(AlarmCauseDataVal, (INT8U *)&g_IRoSts->A_FwdOutUpperLmt[PAU_WLTE21_M_INX][0], 2);
		else
			memcpy(AlarmCauseDataVal, (INT8U *)&g_IRoSts->N_FwdOutUpperLmt[PAU_WLTE21_M_INX][0] , 2);
	   	AlmReportDataMakeFunc(ChangeAlarm->FwdOutUpperLmt_WLte21_M, CurAlarm->FwdOutUpperLmt_WLte21_M, Aid_FwdOutUpperLmt_WLte21_M, 22, 
								_USE, _USE, _USE,
								LOC_REMOTE, LOC_SERVICE_3G_LTE21, LOC_2ND_SERVICE_TX1_MIMO, LOC_2ND_SERVICE_SERTOR0, 
								Aid_FwdPwr_WLte21_M, 			2, AlarmCauseDataVal,//(INT8U *)&g_IRoSts->FwdPwr_WLte21_M,
								Aid_FwdOutUpperLmt_WLte21_M, 	2, (INT8U *)&g_IRoSts->FwdOutUpperLmt_WLte21_M,
								&DataCnt, CurrBuff, TimeVal);
	}

	//FwdOutLowerLmt_WLte21_S
 	if (CurAlarm->FwdOutLowerLmt_WLte21_S == ALARM)
		memcpy(AlarmCauseDataVal, (INT8U *)&g_IRoSts->A_FwdOutLowerLmt[PAU_WLTE21_S_INX][0], 2);
	else
		memcpy(AlarmCauseDataVal, (INT8U *)&g_IRoSts->N_FwdOutLowerLmt[PAU_WLTE21_S_INX][0] , 2);
   	AlmReportDataMakeFunc(ChangeAlarm->FwdOutLowerLmt_WLte21_S, CurAlarm->FwdOutLowerLmt_WLte21_S, Aid_FwdOutLowerLmt_WLte21_S, 22, 
							_USE, _USE, _USE,
							LOC_REMOTE, LOC_SERVICE_3G_LTE21, LOC_2ND_SERVICE_TX0_SISO, LOC_2ND_SERVICE_SERTOR0, 
							Aid_FwdPwr_WLte21_S, 			2, AlarmCauseDataVal,//(INT8U *)&g_IRoSts->FwdPwr_WLte21_S,
							Aid_FwdOutLowerLmt_WLte21_S, 	2, (INT8U *)&g_IRoSts->FwdOutLowerLmt_WLte21_S,
							&DataCnt, CurrBuff, TimeVal);
	//FwdOutUpperLmt_WLte21_S
 	if (CurAlarm->FwdOutUpperLmt_WLte21_S == ALARM)
		memcpy(AlarmCauseDataVal, (INT8U *)&g_IRoSts->A_FwdOutUpperLmt[PAU_WLTE21_S_INX][0], 2);
	else
		memcpy(AlarmCauseDataVal, (INT8U *)&g_IRoSts->N_FwdOutUpperLmt[PAU_WLTE21_S_INX][0] , 2);
   	AlmReportDataMakeFunc(ChangeAlarm->FwdOutUpperLmt_WLte21_S, CurAlarm->FwdOutUpperLmt_WLte21_S, Aid_FwdOutUpperLmt_WLte21_S, 22, 
							_USE, _USE, _USE,
							LOC_REMOTE, LOC_SERVICE_3G_LTE21, LOC_2ND_SERVICE_TX0_SISO, LOC_2ND_SERVICE_SERTOR0, 
							Aid_FwdPwr_WLte21_S, 			2, AlarmCauseDataVal,//(INT8U *)&g_IRoSts->FwdPwr_WLte21_S,
							Aid_FwdOutUpperLmt_WLte21_S, 	2, (INT8U *)&g_IRoSts->FwdOutUpperLmt_WLte21_S,
							&DataCnt, CurrBuff, TimeVal);
	/////////////////////////////////////////////////////////////////
	// 13
	if (GetiRoRcuType() == __MiBOS_IRO_MIMO)
	{
		//FwdOutLowerLmt_Lte26_20M_10M_M
	 	if (CurAlarm->FwdOutLowerLmt_Lte26_20M_10M_M == ALARM)
			memcpy(AlarmCauseDataVal, (INT8U *)&g_IRoSts->A_FwdOutLowerLmt[PAU_LTE26_M_INX][0], 2);
		else
			memcpy(AlarmCauseDataVal, (INT8U *)&g_IRoSts->N_FwdOutLowerLmt[PAU_LTE26_M_INX][0] , 2);
	   	AlmReportDataMakeFunc(ChangeAlarm->FwdOutLowerLmt_Lte26_20M_10M_M, CurAlarm->FwdOutLowerLmt_Lte26_20M_10M_M, Aid_FwdOutLowerLmt_Lte26_20M_10M_M, 22, 
								_USE, _USE, _USE,
								LOC_REMOTE, LOC_SERVICE_LTE4TH, LOC_2ND_SERVICE_TX1_MIMO, LOC_2ND_SERVICE_SERTOR0, 
								Aid_FwdPwr_Lte26_20M_10M_M, 			2, AlarmCauseDataVal,//(INT8U *)&g_IRoSts->FwdPwr_Lte26_20M_10M_M,
								Aid_FwdOutLowerLmt_Lte26_20M_10M_M, 	2, (INT8U *)&g_IRoSts->FwdOutLowerLmt_Lte26_20M_10M_M,
								&DataCnt, CurrBuff, TimeVal);
		//FwdOutUpperLmt_Lte26_20M_10M_M
	 	if (CurAlarm->FwdOutUpperLmt_Lte26_20M_10M_M == ALARM)
			memcpy(AlarmCauseDataVal, (INT8U *)&g_IRoSts->A_FwdOutLowerLmt[PAU_LTE26_M_INX][0], 2);
		else
			memcpy(AlarmCauseDataVal, (INT8U *)&g_IRoSts->N_FwdOutLowerLmt[PAU_LTE26_M_INX][0] , 2);
	   	AlmReportDataMakeFunc(ChangeAlarm->FwdOutUpperLmt_Lte26_20M_10M_M, CurAlarm->FwdOutUpperLmt_Lte26_20M_10M_M, Aid_FwdOutUpperLmt_Lte26_20M_10M_M, 22, 
								_USE, _USE, _USE,
								LOC_REMOTE, LOC_SERVICE_LTE4TH, LOC_2ND_SERVICE_TX1_MIMO, LOC_2ND_SERVICE_SERTOR0, 
								Aid_FwdPwr_Lte26_20M_10M_M, 			2, AlarmCauseDataVal,//(INT8U *)&g_IRoSts->FwdPwr_Lte26_20M_10M_M,
								Aid_FwdOutUpperLmt_Lte26_20M_10M_M, 	2, (INT8U *)&g_IRoSts->FwdOutUpperLmt_Lte26_20M_10M_M,
								&DataCnt, CurrBuff, TimeVal);
	}
	//FwdOutLowerLmt_Lte26_20M_10M_S
	 	if (CurAlarm->FwdOutLowerLmt_Lte26_20M_10M_S == ALARM)
		memcpy(AlarmCauseDataVal, (INT8U *)&g_IRoSts->A_FwdOutLowerLmt[PAU_LTE26_S_INX][0], 2);
	else
		memcpy(AlarmCauseDataVal, (INT8U *)&g_IRoSts->N_FwdOutLowerLmt[PAU_LTE26_S_INX][0] , 2);
  	AlmReportDataMakeFunc(ChangeAlarm->FwdOutLowerLmt_Lte26_20M_10M_S, CurAlarm->FwdOutLowerLmt_Lte26_20M_10M_S, Aid_FwdOutLowerLmt_Lte26_20M_10M_S, 22, 
							_USE, _USE, _USE,
							LOC_REMOTE, LOC_SERVICE_LTE4TH, LOC_2ND_SERVICE_TX0_SISO, LOC_2ND_SERVICE_SERTOR0, 
							Aid_FwdPwr_Lte26_20M_10M_S, 			2, AlarmCauseDataVal,//(INT8U *)&g_IRoSts->FwdPwr_Lte26_20M_10M_S,
							Aid_FwdOutLowerLmt_Lte26_20M_10M_S, 	2, (INT8U *)&g_IRoSts->FwdOutLowerLmt_Lte26_20M_10M_S,
							&DataCnt, CurrBuff, TimeVal);
	//FwdOutUpperLmt_Lte26_20M_10M_S
 	 if (CurAlarm->FwdOutUpperLmt_Lte26_20M_10M_S == ALARM)
		memcpy(AlarmCauseDataVal, (INT8U *)&g_IRoSts->A_FwdOutLowerLmt[PAU_LTE26_M_INX][0], 2);
	else
		memcpy(AlarmCauseDataVal, (INT8U *)&g_IRoSts->N_FwdOutLowerLmt[PAU_LTE26_M_INX][0] , 2);
  	AlmReportDataMakeFunc(ChangeAlarm->FwdOutUpperLmt_Lte26_20M_10M_S, CurAlarm->FwdOutUpperLmt_Lte26_20M_10M_S, Aid_FwdOutUpperLmt_Lte26_20M_10M_S, 22, 
							_USE, _USE, _USE,
							LOC_REMOTE, LOC_SERVICE_LTE4TH, LOC_2ND_SERVICE_TX0_SISO, LOC_2ND_SERVICE_SERTOR0, 
							Aid_FwdPwr_Lte26_20M_10M_S, 			2, AlarmCauseDataVal,//(INT8U *)&g_IRoSts->FwdPwr_Lte26_20M_10M_S,
							Aid_FwdOutUpperLmt_Lte26_20M_10M_S, 	2, (INT8U *)&g_IRoSts->FwdOutUpperLmt_Lte26_20M_10M_S,
							&DataCnt, CurrBuff, TimeVal);

	if (GetiRoRcuType() == __MiBOS_IRO_MIMO)
	{
		//FwdOutLowerLmt_Lte18_M
	   	AlmReportDataMakeFunc(ChangeAlarm->FwdOutLowerLmt_Lte18_M, CurAlarm->FwdOutLowerLmt_Lte18_M, Aid_FwdOutLowerLmt_Lte18_M, 22, 
								_USE, _USE, _USE,
								LOC_REMOTE, LOC_SERVICE_LTE18, LOC_2ND_SERVICE_TX1_MIMO, LOC_2ND_SERVICE_SERTOR0, 
								Aid_FwdPwr_Lte18_M, 			2, (INT8U *)&g_IRoSts->FwdPwr_Lte18_M,
								Aid_FwdOutLowerLmt_Lte18_M, 	2, (INT8U *)&g_IRoSts->FwdOutLowerLmt_Lte18_M,
								&DataCnt, CurrBuff, TimeVal);
		//FwdOutUpperLmt_Lte18_M
	   	AlmReportDataMakeFunc(ChangeAlarm->FwdOutUpperLmt_Lte18_M, CurAlarm->FwdOutUpperLmt_Lte18_M, Aid_FwdOutUpperLmt_Lte18_M, 22, 
								_USE, _USE, _USE,
								LOC_REMOTE, LOC_SERVICE_LTE18, LOC_2ND_SERVICE_TX1_MIMO, LOC_2ND_SERVICE_SERTOR0, 
								Aid_FwdPwr_Lte18_M, 			2, (INT8U *)&g_IRoSts->FwdPwr_Lte18_M,
								Aid_FwdOutUpperLmt_Lte18_M, 	2, (INT8U *)&g_IRoSts->FwdOutUpperLmt_Lte18_M,
								&DataCnt, CurrBuff, TimeVal);
	}
	//FwdOutLowerLmt_Lte18_S
   	AlmReportDataMakeFunc(ChangeAlarm->FwdOutLowerLmt_Lte18_S, CurAlarm->FwdOutLowerLmt_Lte18_S, Aid_FwdOutLowerLmt_Lte18_S, 22, 
							_USE, _USE, _USE,
							LOC_REMOTE, LOC_SERVICE_LTE18, LOC_2ND_SERVICE_TX0_SISO, LOC_2ND_SERVICE_SERTOR0, 
							Aid_FwdPwr_Lte18_S, 			2, (INT8U *)&g_IRoSts->FwdPwr_Lte18_S,
							Aid_FwdOutLowerLmt_Lte18_S, 	2, (INT8U *)&g_IRoSts->FwdOutLowerLmt_Lte18_S,
							&DataCnt, CurrBuff, TimeVal);
	//FwdOutUpperLmt_Lte18_S
   	AlmReportDataMakeFunc(ChangeAlarm->FwdOutUpperLmt_Lte18_S, CurAlarm->FwdOutUpperLmt_Lte18_S, Aid_FwdOutUpperLmt_Lte18_S, 22, 
							_USE, _USE, _USE,
							LOC_REMOTE, LOC_SERVICE_LTE18, LOC_2ND_SERVICE_TX0_SISO, LOC_2ND_SERVICE_SERTOR0, 
							Aid_FwdPwr_Lte18_S, 			2, (INT8U *)&g_IRoSts->FwdPwr_Lte18_S,
							Aid_FwdOutUpperLmt_Lte18_S, 	2, (INT8U *)&g_IRoSts->FwdOutUpperLmt_Lte18_S,
							&DataCnt, CurrBuff, TimeVal);
	/////////////////////////////////////////////////////////////////
	// 14
	/////////////////////////////////////////////////////////////////
	// 15. Reverse
	if (GetiRoRcuType() == __MiBOS_IRO_MIMO)
	{
		//RvsOverIn_Lte18_M		
	  	AlmReportDataMakeFunc(ChangeAlarm->RvsOverIn_Lte18_M, CurAlarm->RvsOverIn_Lte18_M, Aid_RvsOverIn_Lte18_M, 12, 
						_USE, _UNUSE, _UNUSE,
						LOC_REMOTE, LOC_SERVICE_LTE18, LOC_2ND_SERVICE_RX1_MIMO, LOC_2ND_SERVICE_SERTOR0, 
						0, 0, 0,
						0, 0, 0,
						&DataCnt, CurrBuff, TimeVal);
	}
	//RvsOverIn_Lte18_S		
  	AlmReportDataMakeFunc(ChangeAlarm->RvsOverIn_Lte18_S, CurAlarm->RvsOverIn_Lte18_S, Aid_RvsOverIn_Lte18_S, 12, 
					_USE, _UNUSE, _UNUSE,
					LOC_REMOTE, LOC_SERVICE_LTE18, LOC_2ND_SERVICE_RX0_SISO, LOC_2ND_SERVICE_SERTOR0, 
					0, 0, 0,
					0, 0, 0,
					&DataCnt, CurrBuff, TimeVal);

	if (GetiRoRcuType() == __MiBOS_IRO_MIMO)
	{
		//RvsOverIn_Lte08_M		
	  	AlmReportDataMakeFunc(ChangeAlarm->RvsOverIn_Lte08_M, CurAlarm->RvsOverIn_Lte08_M, Aid_RvsOverIn_Lte08_M, 12, 
						_USE, _UNUSE, _UNUSE,
						LOC_REMOTE, LOC_SERVICE_LTE08, LOC_2ND_SERVICE_RX1_MIMO, LOC_2ND_SERVICE_SERTOR0, 
						0, 0, 0,
						0, 0, 0,
						&DataCnt, CurrBuff, TimeVal);
	}
	//RvsOverIn_2G_Lte08_S		
  	AlmReportDataMakeFunc(ChangeAlarm->RvsOverIn_2G_Lte08_S, CurAlarm->RvsOverIn_2G_Lte08_S, Aid_RvsOverIn_2G_Lte08_S, 12, 
					_USE, _UNUSE, _UNUSE,
					LOC_REMOTE, LOC_SERVICE_2G_LTE08, LOC_2ND_SERVICE_RX0_SISO, LOC_2ND_SERVICE_SERTOR0, 
					0, 0, 0,
					0, 0, 0,
					&DataCnt, CurrBuff, TimeVal);

	if (GetiRoRcuType() == __MiBOS_IRO_MIMO)
	{
		//RvsOverIn_WLte21_M		
	  	AlmReportDataMakeFunc(ChangeAlarm->RvsOverIn_WLte21_M, CurAlarm->RvsOverIn_WLte21_M, Aid_RvsOverIn_WLte21_M, 12, 
						_USE, _UNUSE, _UNUSE,
						LOC_REMOTE, LOC_SERVICE_3G_LTE21, LOC_2ND_SERVICE_RX1_MIMO, LOC_2ND_SERVICE_SERTOR0, 
						0, 0, 0,
						0, 0, 0,
						&DataCnt, CurrBuff, TimeVal);
	}
	//RvsOverIn_WLte21_S		
  	AlmReportDataMakeFunc(ChangeAlarm->RvsOverIn_WLte21_S, CurAlarm->RvsOverIn_WLte21_S, Aid_RvsOverIn_WLte21_S, 12, 
					_USE, _UNUSE, _UNUSE,
					LOC_REMOTE, LOC_SERVICE_3G_LTE21, LOC_2ND_SERVICE_RX0_SISO, LOC_2ND_SERVICE_SERTOR0, 
					0, 0, 0,
					0, 0, 0,
					&DataCnt, CurrBuff, TimeVal);
	/////////////////////////////////////////////////////////////////
	// 16
	//2021-09-24 
	if (GetiRoRcuType() == __MiBOS_IRO_MIMO)
	{
		//Rssi_High_Lte08_M		
	 	if (CurAlarm->Rssi_High_Lte08_M == ALARM)
			memcpy(AlarmCauseDataVal, (INT8U *)&g_IRoSts->A_Rssi_High_Lte08_M[0], 2);
		else
			memcpy(AlarmCauseDataVal, (INT8U *)&g_IRoSts->N_Rssi_High_Lte08_M[0] , 2);
	   	AlmReportDataMakeFunc(ChangeAlarm->Rssi_High_Lte08_M, CurAlarm->Rssi_High_Lte08_M, Aid_Rssi_High_Lte08_M, 22, 
								_USE, _USE, _USE,
								LOC_REMOTE, LOC_SERVICE_LTE08, LOC_2ND_SERVICE_RX1_MIMO, LOC_2ND_SERVICE_SERTOR0, 
								Aid_Rssi_Lte08_M, 				2, AlarmCauseDataVal,//(INT8U *)&g_IRoSts->Rssi_Lte08_M,
								Aid_Rssi_High_Lte08_M, 			2, (INT8U *)&g_IRoSts->Rssi_High_Lte08_M,
								&DataCnt, CurrBuff, TimeVal);
	}

	//Rssi_High_Lte08_S		
 	if (CurAlarm->Rssi_High_Lte08_S == ALARM)
		memcpy(AlarmCauseDataVal, (INT8U *)&g_IRoSts->A_Rssi_High_Lte08_S[0], 2);
	else
		memcpy(AlarmCauseDataVal, (INT8U *)&g_IRoSts->N_Rssi_High_Lte08_S[0] , 2);
   	AlmReportDataMakeFunc(ChangeAlarm->Rssi_High_Lte08_S, CurAlarm->Rssi_High_Lte08_S, Aid_Rssi_High_Lte08_S, 22, 
							_USE, _USE, _USE,
							LOC_REMOTE, LOC_SERVICE_LTE08, LOC_2ND_SERVICE_RX0_SISO, LOC_2ND_SERVICE_SERTOR0, 
							Aid_Rssi_Lte08_S, 				2, AlarmCauseDataVal,//(INT8U *)&g_IRoSts->Rssi_Lte08_S,
							Aid_Rssi_High_Lte08_S, 			2, (INT8U *)&g_IRoSts->Rssi_High_Lte08_S,
							&DataCnt, CurrBuff, TimeVal);

	//2021-09-24:11-25
	if (GetiRoRcuType() == __MiBOS_IRO_MIMO)
	{
		//Rssi_High_WLte21_M		
	 	if (CurAlarm->Rssi_High_Lte21_M == ALARM)
			memcpy(AlarmCauseDataVal, (INT8U *)&g_IRoSts->A_Rssi_High_Lte21_M[0], 2);
		else
			memcpy(AlarmCauseDataVal, (INT8U *)&g_IRoSts->N_Rssi_High_Lte21_M[0] , 2);
	   	AlmReportDataMakeFunc(ChangeAlarm->Rssi_High_Lte21_M, CurAlarm->Rssi_High_Lte21_M, Aid_Rssi_High_Lte21_M, 22, 
								_USE, _USE, _USE,
								LOC_REMOTE, LOC_SERVICE_3G_LTE21, LOC_2ND_SERVICE_RX1_MIMO, LOC_2ND_SERVICE_SERTOR0, 
								Aid_Rssi_Lte21_M, 				2, AlarmCauseDataVal,//(INT8U *)&g_IRoSts->Rssi_WLte21_M,
								Aid_Rssi_High_Lte21_M, 			2, (INT8U *)&g_IRoSts->Rssi_High_Lte21_M,
								&DataCnt, CurrBuff, TimeVal);
	}
	//2021-09-24:11-25
	//Rssi_High_WLte21_S		
 	if (CurAlarm->Rssi_High_Lte21_S == ALARM)
		memcpy(AlarmCauseDataVal, (INT8U *)&g_IRoSts->A_Rssi_High_Lte21_S[0], 2);
	else
		memcpy(AlarmCauseDataVal, (INT8U *)&g_IRoSts->N_Rssi_High_Lte21_S[0] , 2);
   	AlmReportDataMakeFunc(ChangeAlarm->Rssi_High_Lte21_S, CurAlarm->Rssi_High_Lte21_S, Aid_Rssi_High_Lte21_S, 22, 
							_USE, _USE, _USE,
							LOC_REMOTE, LOC_SERVICE_3G_LTE21, LOC_2ND_SERVICE_RX0_SISO, LOC_2ND_SERVICE_SERTOR0, 
							Aid_Rssi_Lte21_S, 					2, AlarmCauseDataVal,//(INT8U *)&g_IRoSts->Rssi_Lte21_S,
							Aid_Rssi_High_Lte21_S, 				2, (INT8U *)&g_IRoSts->Rssi_High_Lte21_S,
							&DataCnt, CurrBuff, TimeVal);


	if (GetiRoRcuType() == __MiBOS_IRO_MIMO)
	{
		//RvsOverIn_Lte26_10M_M		
	  	AlmReportDataMakeFunc(ChangeAlarm->RvsOverIn_Lte26_10M_M, CurAlarm->RvsOverIn_Lte26_10M_M, Aid_RvsOverIn_Lte26_10M_M, 12, 
						_USE, _UNUSE, _UNUSE,
						LOC_REMOTE, LOC_SERVICE_LTE4TH_10M, LOC_2ND_SERVICE_RX1_MIMO, LOC_2ND_SERVICE_SERTOR0, 
						0, 0, 0,
						0, 0, 0,					
						&DataCnt, CurrBuff, TimeVal);
	}
	//RvsOverIn_Lte26_10M_S		
  	AlmReportDataMakeFunc(ChangeAlarm->RvsOverIn_Lte26_10M_S, CurAlarm->RvsOverIn_Lte26_10M_S, Aid_RvsOverIn_Lte26_10M_S, 12, 
					_USE, _UNUSE, _UNUSE,
					LOC_REMOTE, LOC_SERVICE_LTE4TH_10M, LOC_2ND_SERVICE_RX0_SISO, LOC_2ND_SERVICE_SERTOR0, 
					0, 0, 0,
					0, 0, 0,					
					&DataCnt, CurrBuff, TimeVal);
	if (GetiRoRcuType() == __MiBOS_IRO_MIMO)
	{
		//RvsOverIn_Lte26_20M_M		
	  	AlmReportDataMakeFunc(ChangeAlarm->RvsOverIn_Lte26_20M_M, CurAlarm->RvsOverIn_Lte26_20M_M, Aid_RvsOverIn_Lte26_20M_M, 12, 
						_USE, _UNUSE, _UNUSE,
						LOC_REMOTE, LOC_SERVICE_LTE4TH_20M, LOC_2ND_SERVICE_RX1_MIMO, LOC_2ND_SERVICE_SERTOR0, 
						0, 0, 0,
						0, 0, 0,
						&DataCnt, CurrBuff, TimeVal);
	}
	//RvsOverIn_Lte26_20M_S		
  	AlmReportDataMakeFunc(ChangeAlarm->RvsOverIn_Lte26_20M_S, CurAlarm->RvsOverIn_Lte26_20M_S, Aid_RvsOverIn_Lte26_20M_S, 12, 
					_USE, _UNUSE, _UNUSE,
					LOC_REMOTE, LOC_SERVICE_LTE4TH_20M, LOC_2ND_SERVICE_RX0_SISO, LOC_2ND_SERVICE_SERTOR0, 
					0, 0, 0,
					0, 0, 0,
					&DataCnt, CurrBuff, TimeVal);
	/////////////////////////////////////////////////////////////////
	// 17
	//2021-09-24
	if (GetiRoRcuType() == __MiBOS_IRO_MIMO)
	{
		//Rssi_High_Lte26_10M_M		
	 	if (CurAlarm->Rssi_High_Lte26_10M_M == ALARM)
			memcpy(AlarmCauseDataVal, (INT8U *)&g_IRoSts->A_Rssi_High_Lte26_10M_M[0], 2);
		else
			memcpy(AlarmCauseDataVal, (INT8U *)&g_IRoSts->N_Rssi_High_Lte26_10M_M[0] , 2);
	   	AlmReportDataMakeFunc(ChangeAlarm->Rssi_High_Lte26_10M_M, CurAlarm->Rssi_High_Lte26_10M_M, Aid_Rssi_High_Lte26_10M_M, 22, 
								_USE, _USE, _USE,
								LOC_REMOTE, LOC_SERVICE_LTE4TH_10M, LOC_2ND_SERVICE_RX1_MIMO, LOC_2ND_SERVICE_SERTOR0, 
								Aid_Rssi_Lte26_10M_M, 				2, AlarmCauseDataVal,//(INT8U *)&g_IRoSts->Rssi_Lte26_10M_M,
								Aid_Rssi_High_Lte26_10M_M, 			2, (INT8U *)&g_IRoSts->Rssi_High_Lte26_10M_M,
								&DataCnt, CurrBuff, TimeVal);
	}

	//Rssi_High_Lte26_10M_S		
 	if (CurAlarm->Rssi_High_Lte26_10M_S == ALARM)
		memcpy(AlarmCauseDataVal, (INT8U *)&g_IRoSts->A_Rssi_High_Lte26_10M_S[0], 2);
	else
		memcpy(AlarmCauseDataVal, (INT8U *)&g_IRoSts->N_Rssi_High_Lte26_10M_S[0] , 2);
   	AlmReportDataMakeFunc(ChangeAlarm->Rssi_High_Lte26_10M_S, CurAlarm->Rssi_High_Lte26_10M_S, Aid_Rssi_High_Lte26_10M_S, 22, 
							_USE, _USE, _USE,
							LOC_REMOTE, LOC_SERVICE_LTE4TH_10M, LOC_2ND_SERVICE_RX0_SISO, LOC_2ND_SERVICE_SERTOR0, 
							Aid_Rssi_Lte26_10M_S, 				2, AlarmCauseDataVal,//(INT8U *)&g_IRoSts->Rssi_Lte26_10M_S,
							Aid_Rssi_High_Lte26_10M_S, 			2, (INT8U *)&g_IRoSts->Rssi_High_Lte26_10M_S,
							&DataCnt, CurrBuff, TimeVal);

	if (GetiRoRcuType() == __MiBOS_IRO_MIMO)
	{
		//Rssi_High_Lte26_20M_M		
	 	if (CurAlarm->Rssi_High_Lte26_20M_M == ALARM)
			memcpy(AlarmCauseDataVal, (INT8U *)&g_IRoSts->A_Rssi_High_Lte26_20M_M[0], 2);
		else
			memcpy(AlarmCauseDataVal, (INT8U *)&g_IRoSts->N_Rssi_High_Lte26_20M_M[0] , 2);
	   	AlmReportDataMakeFunc(ChangeAlarm->Rssi_High_Lte26_20M_M, CurAlarm->Rssi_High_Lte26_20M_M, Aid_Rssi_High_Lte26_20M_M, 22, 
								_USE, _USE, _USE,
								LOC_REMOTE, LOC_SERVICE_LTE4TH_20M, LOC_2ND_SERVICE_RX1_MIMO, LOC_2ND_SERVICE_SERTOR0, 
								Aid_Rssi_Lte26_20M_M, 				2, AlarmCauseDataVal,//(INT8U *)&g_IRoSts->Rssi_Lte26_20M_M,
								Aid_Rssi_High_Lte26_20M_M, 		2, (INT8U *)&g_IRoSts->Rssi_High_Lte26_20M_M,
								&DataCnt, CurrBuff, TimeVal);
	}

	//Rssi_High_Lte26_20M_S		
 	if (CurAlarm->Rssi_High_Lte26_20M_S == ALARM)
		memcpy(AlarmCauseDataVal, (INT8U *)&g_IRoSts->A_Rssi_High_Lte26_20M_S[0], 2);
	else
		memcpy(AlarmCauseDataVal, (INT8U *)&g_IRoSts->N_Rssi_High_Lte26_20M_S[0] , 2);
   	AlmReportDataMakeFunc(ChangeAlarm->Rssi_High_Lte26_20M_S, CurAlarm->Rssi_High_Lte26_20M_S, Aid_Rssi_High_Lte26_20M_S, 22, 
							_USE, _USE, _USE,
							LOC_REMOTE, LOC_SERVICE_LTE4TH_20M, LOC_2ND_SERVICE_RX0_SISO, LOC_2ND_SERVICE_SERTOR0, 
							Aid_Rssi_Lte26_20M_S, 					2, AlarmCauseDataVal,//(INT8U *)&g_IRoSts->Rssi_Lte26_20M_S,
							Aid_Rssi_High_Lte26_20M_S, 			2, (INT8U *)&g_IRoSts->Rssi_High_Lte26_20M_S,
							&DataCnt, CurrBuff, TimeVal);

	//2021-09-24:11-25
	if (GetiRoRcuType() == __MiBOS_IRO_MIMO)
	{
		//Rssi_High_3G_M		
	 	if (CurAlarm->Rssi_High_3G_M == ALARM)
			memcpy(AlarmCauseDataVal, (INT8U *)&g_IRoSts->A_Rssi_High_3G_M[0], 2);
		else
			memcpy(AlarmCauseDataVal, (INT8U *)&g_IRoSts->N_Rssi_High_3G_M[0] , 2);
	   	AlmReportDataMakeFunc(ChangeAlarm->Rssi_High_3G_M, CurAlarm->Rssi_High_3G_M, Aid_Rssi_High_3G_M, 22, 
								_USE, _USE, _USE,
								LOC_REMOTE, LOC_SERVICE_3G, LOC_2ND_SERVICE_RX1_MIMO, LOC_2ND_SERVICE_SERTOR0, 
								Aid_Rssi_3G_M, 					2, AlarmCauseDataVal,//(INT8U *)&g_IRoSts->Rssi_3G_M,
								Aid_Rssi_High_3G_M, 			2, (INT8U *)&g_IRoSts->Rssi_High_3G_M,
								&DataCnt, CurrBuff, TimeVal);
	}
	//2021-09-24:11-25
	//Rssi_High_3G_S		
 	if (CurAlarm->Rssi_High_3G_S == ALARM)
		memcpy(AlarmCauseDataVal, (INT8U *)&g_IRoSts->A_Rssi_High_3G_S[0], 2);
	else
		memcpy(AlarmCauseDataVal, (INT8U *)&g_IRoSts->N_Rssi_High_3G_S[0] , 2);
   	AlmReportDataMakeFunc(ChangeAlarm->Rssi_High_3G_S, CurAlarm->Rssi_High_3G_S, Aid_Rssi_High_3G_S, 22, 
							_USE, _USE, _USE,
							LOC_REMOTE, LOC_SERVICE_3G, LOC_2ND_SERVICE_RX0_SISO, LOC_2ND_SERVICE_SERTOR0, 
							Aid_Rssi_3G_S, 					2, AlarmCauseDataVal,//(INT8U *)&g_IRoSts->Rssi_3G_S,
							Aid_Rssi_High_3G_S, 			2, (INT8U *)&g_IRoSts->Rssi_High_3G_S,
							&DataCnt, CurrBuff, TimeVal);

	if (GetiRoRcuType() == __MiBOS_IRO_MIMO)
	{
		//Rssi_High_Lte18_M		
	 	if (CurAlarm->Rssi_High_Lte18_M == ALARM)
			memcpy(AlarmCauseDataVal, (INT8U *)&g_IRoSts->A_Rssi_High_Lte18_M[0], 2);
		else
			memcpy(AlarmCauseDataVal, (INT8U *)&g_IRoSts->N_Rssi_High_Lte18_M[0] , 2);
	   	AlmReportDataMakeFunc(ChangeAlarm->Rssi_High_Lte18_M, CurAlarm->Rssi_High_Lte18_M, Aid_Rssi_High_Lte18_M, 22, 
								_USE, _USE, _USE,
								LOC_REMOTE, LOC_SERVICE_LTE18, LOC_2ND_SERVICE_RX1_MIMO, LOC_2ND_SERVICE_SERTOR0, 
								Aid_Rssi_Lte18_M, 				2, AlarmCauseDataVal,//(INT8U *)&g_IRoSts->Rssi_Lte18_M,
								Aid_Rssi_High_Lte18_M, 			2, (INT8U *)&g_IRoSts->Rssi_High_Lte18_M,
								&DataCnt, CurrBuff, TimeVal);
	}

	//Rssi_High_Lte18_S		
 	if (CurAlarm->Rssi_High_Lte18_S == ALARM)
		memcpy(AlarmCauseDataVal, (INT8U *)&g_IRoSts->A_Rssi_High_Lte18_S[0], 2);
	else
		memcpy(AlarmCauseDataVal, (INT8U *)&g_IRoSts->N_Rssi_High_Lte18_S[0] , 2);
   	AlmReportDataMakeFunc(ChangeAlarm->Rssi_High_Lte18_S, CurAlarm->Rssi_High_Lte18_S, Aid_Rssi_High_Lte18_S, 22, 
							_USE, _USE, _USE,
							LOC_REMOTE, LOC_SERVICE_LTE18, LOC_2ND_SERVICE_RX0_SISO, LOC_2ND_SERVICE_SERTOR0, 
							Aid_Rssi_Lte18_S, 				2, AlarmCauseDataVal,//(INT8U *)&g_IRoSts->Rssi_Lte18_S,
							Aid_Rssi_High_Lte18_S, 			2, (INT8U *)&g_IRoSts->Rssi_High_Lte18_S,
							&DataCnt, CurrBuff, TimeVal);


	
	/////////////////////////////////////////////////////////////////
	// 18. AMP
	//FwdAmpDeviceFail_WLte21_S		
  	AlmReportDataMakeFunc(ChangeAlarm->FwdAmpDeviceFail_WLte21_S, CurAlarm->FwdAmpDeviceFail_WLte21_S, Aid_FwdAmpDeviceFail_WLte21_S, 17, 
				_USE, _UNUSE, _USE,
				LOC_REMOTE, LOC_SERVICE_3G_LTE21, LOC_2ND_SERVICE_TX0_SISO, LOC_2ND_SERVICE_SERTOR0, 
				0, 	0, 0,	
				Aid_FwdPwr_WLte21_S, 		2, (INT8U *)&g_IRoSts->FwdPwr_WLte21_S[0],
				&DataCnt, CurrBuff, TimeVal);
	//FwdAmpDCFail_WLte21_S		
  	AlmReportDataMakeFunc(ChangeAlarm->FwdAmpDCFail_WLte21_S, CurAlarm->FwdAmpDCFail_WLte21_S, Aid_FwdAmpDCFail_WLte21_S, 12,	//27, 
				_USE, _UNUSE, _UNUSE,
				LOC_REMOTE, LOC_SERVICE_3G_LTE21, LOC_2ND_SERVICE_TX0_SISO, LOC_2ND_SERVICE_SERTOR0, 
				0, 	0, 0,	//Aid_AmpDcVolt, 			6, (INT8U *)&g_IRoSts->AmpDcVolt,				
				0, 	0, 0,	//Aid_DigPwrVolt, 			4, (INT8U *)&g_IRoSts->DigPwrVolt,
				&DataCnt, CurrBuff, TimeVal);
	//FwdAmpLinkFail_WLte21_S		
  	AlmReportDataMakeFunc(ChangeAlarm->FwdAmpLinkFail_WLte21_S, CurAlarm->FwdAmpLinkFail_WLte21_S, Aid_FwdAmpLinkFail_WLte21_S, 12, 
				_USE, _UNUSE, _UNUSE,
				LOC_REMOTE, LOC_SERVICE_3G_LTE21, LOC_2ND_SERVICE_TX0_SISO, LOC_2ND_SERVICE_SERTOR0, 
				0, 	0, 0,
				0, 	0, 0,
				&DataCnt, CurrBuff, TimeVal);
	//FwdAmpOnOff_WLte21_S		
	if (ChangeAlarm->FwdAmpOnOff_WLte21_S)	//2016-12-06	
	{	
		if (CurAlarm->FwdAmpOnOff_WLte21_S)
		{
			g_SysSts->AmpSts.FwdAmpOffCase[PAU_WLTE21_S_INX] = g_IRoSts->FwdAmpOffCase_WLte21_S;
		}
	}
  	AlmReportDataMakeFunc(ChangeAlarm->FwdAmpOnOff_WLte21_S, CurAlarm->FwdAmpOnOff_WLte21_S, Aid_FwdAmpOnOff_WLte21_S, 16, 
				_USE, _USE, _UNUSE,
				LOC_REMOTE, LOC_SERVICE_3G_LTE21, LOC_2ND_SERVICE_TX0_SISO, LOC_2ND_SERVICE_SERTOR0, 
				Aid_FwdAmpOffCase_WLte21_S, 	1, (INT8U *)&g_SysSts->AmpSts.FwdAmpOffCase[PAU_WLTE21_S_INX],	//2016-12-06		//g_IRoSts->FwdAmpOffCase_WLte21_S,				
				0, 	0, 0,
				&DataCnt, CurrBuff, TimeVal);
	//FwdAmpVSWRFail_WLte21_S		
  	AlmReportDataMakeFunc(ChangeAlarm->FwdAmpVSWRFail_WLte21_S, CurAlarm->FwdAmpVSWRFail_WLte21_S, Aid_FwdAmpVSWRFail_WLte21_S, 22, 
				_USE, _USE, _USE,
				LOC_REMOTE, LOC_SERVICE_3G_LTE21, LOC_2ND_SERVICE_TX0_SISO, LOC_2ND_SERVICE_SERTOR0, 
				Aid_FwdAmpVSWRFail_WLte21_S, 	2, (INT8U *)&g_IRoSts->FwdAmpVSWRFail_WLte21_S[0],			
				Aid_FwdPwr_WLte21_S, 			2, (INT8U *)&g_IRoSts->FwdPwr_WLte21_S[0],
				&DataCnt, CurrBuff, TimeVal);		
	//FwdAmpHighTempFail_WLte21_S		
  	AlmReportDataMakeFunc(ChangeAlarm->FwdAmpHighTempFail_WLte21_S, CurAlarm->FwdAmpHighTempFail_WLte21_S, Aid_FwdAmpHighTempFail_WLte21_S, 17, 
				_USE, _UNUSE, _USE,
				LOC_REMOTE, LOC_SERVICE_3G_LTE21, LOC_2ND_SERVICE_TX0_SISO, LOC_2ND_SERVICE_SERTOR0, 
				0, 	0, 0,					
				Aid_FwdPwr_WLte21_S, 			2, (INT8U *)&g_IRoSts->FwdPwr_WLte21_S[0],
				&DataCnt, CurrBuff, TimeVal);	
	//FwdAmpOvrPwrFail_WLte21_S		
  	AlmReportDataMakeFunc(ChangeAlarm->FwdAmpOvrPwrFail_WLte21_S, CurAlarm->FwdAmpOvrPwrFail_WLte21_S, Aid_FwdAmpOvrPwrFail_WLte21_S, 22, 
				_USE, _USE, _USE,
				LOC_REMOTE, LOC_SERVICE_3G_LTE21, LOC_2ND_SERVICE_TX0_SISO, LOC_2ND_SERVICE_SERTOR0, 
				Aid_FwdPwr_WLte21_S, 			2, (INT8U *)&g_IRoSts->FwdPwr_WLte21_S[0],
				Aid_FwdOutUpperLmt_WLte21_S, 	2, (INT8U *)&g_IRoSts->FwdOutUpperLmt_WLte21_S[0],				
				&DataCnt, CurrBuff, TimeVal);			
	/////////////////////////////////////////////////////////////////
	// 19
	if (GetiRoRcuType() == __MiBOS_IRO_MIMO)
	{
		//FwdAmpDeviceFail_WLte21_M		
	  	AlmReportDataMakeFunc(ChangeAlarm->FwdAmpDeviceFail_WLte21_M, CurAlarm->FwdAmpDeviceFail_WLte21_M, Aid_FwdAmpDeviceFail_WLte21_M, 17, 
					_USE, _UNUSE, _USE,
					LOC_REMOTE, LOC_SERVICE_3G_LTE21, LOC_2ND_SERVICE_TX1_MIMO, LOC_2ND_SERVICE_SERTOR0, 
					0, 	0, 0,
					Aid_FwdPwr_WLte21_M, 		2, (INT8U *)&g_IRoSts->FwdPwr_WLte21_M[0],
					&DataCnt, CurrBuff, TimeVal);
		//FwdAmpDCFail_WLte21_M		//SYSTEM DC Volt ARO -> Digital Power
	  	AlmReportDataMakeFunc(ChangeAlarm->FwdAmpDCFail_WLte21_M, CurAlarm->FwdAmpDCFail_WLte21_M, Aid_FwdAmpDCFail_WLte21_M, 12,	//27, 
					_USE, _UNUSE, _UNUSE,
					LOC_REMOTE, LOC_SERVICE_3G_LTE21, LOC_2ND_SERVICE_TX1_MIMO, LOC_2ND_SERVICE_SERTOR0, 
					0, 	0, 0,	//Aid_AmpDcVolt, 				6, (INT8U *)&g_IRoSts->AmpDcVolt,				
					0, 	0, 0,	//Aid_DigPwrVolt, 			4, (INT8U *)&g_IRoSts->DigPwrVolt,
					&DataCnt, CurrBuff, TimeVal);
		//FwdAmpLinkFail_WLte21_M		
	  	AlmReportDataMakeFunc(ChangeAlarm->FwdAmpLinkFail_WLte21_M, CurAlarm->FwdAmpLinkFail_WLte21_M, Aid_FwdAmpLinkFail_WLte21_M, 12, 
					_USE, _UNUSE, _UNUSE,
					LOC_REMOTE, LOC_SERVICE_3G_LTE21, LOC_2ND_SERVICE_TX1_MIMO, LOC_2ND_SERVICE_SERTOR0, 
					0, 	0, 0,
					0, 	0, 0,
					&DataCnt, CurrBuff, TimeVal);
		//FwdAmpOnOff_WLte21_M	
		if (ChangeAlarm->FwdAmpOnOff_WLte21_M)	//2016-12-06	
		{	
			if (CurAlarm->FwdAmpOnOff_WLte21_M)
			{
				g_SysSts->AmpSts.FwdAmpOffCase[PAU_WLTE21_M_INX] = g_IRoSts->FwdAmpOffCase_WLte21_M;
			}
		}
	  	AlmReportDataMakeFunc(ChangeAlarm->FwdAmpOnOff_WLte21_M, CurAlarm->FwdAmpOnOff_WLte21_M, Aid_FwdAmpOnOff_WLte21_M, 16, 
					_USE, _USE, _UNUSE,
					LOC_REMOTE, LOC_SERVICE_3G_LTE21, LOC_2ND_SERVICE_TX1_MIMO, LOC_2ND_SERVICE_SERTOR0, 
					Aid_FwdAmpOffCase_WLte21_M, 	1, (INT8U *)&g_SysSts->AmpSts.FwdAmpOffCase[PAU_WLTE21_M_INX],	//2016-12-06	g_IRoSts->FwdAmpOffCase_WLte21_M,				
					0, 	0, 0,
					&DataCnt, CurrBuff, TimeVal);
		//FwdAmpVSWRFail_WLte21_M		
	  	AlmReportDataMakeFunc(ChangeAlarm->FwdAmpVSWRFail_WLte21_M, CurAlarm->FwdAmpVSWRFail_WLte21_M, Aid_FwdAmpVSWRFail_WLte21_M, 22, 
					_USE, _USE, _USE,
					LOC_REMOTE, LOC_SERVICE_3G_LTE21, LOC_2ND_SERVICE_TX1_MIMO, LOC_2ND_SERVICE_SERTOR0, 
					Aid_FwdAmpVSWRFail_WLte21_M, 	2, (INT8U *)&g_IRoSts->FwdAmpVSWRFail_WLte21_M[0],			
					Aid_FwdPwr_WLte21_M, 			2, (INT8U *)&g_IRoSts->FwdPwr_WLte21_M[0],
					&DataCnt, CurrBuff, TimeVal);		
		//FwdAmpHighTempFail_WLte21_M	
	  	AlmReportDataMakeFunc(ChangeAlarm->FwdAmpHighTempFail_WLte21_M, CurAlarm->FwdAmpHighTempFail_WLte21_M, Aid_FwdAmpHighTempFail_WLte21_M, 17, 
					_USE, _UNUSE, _USE,
					LOC_REMOTE, LOC_SERVICE_3G_LTE21, LOC_2ND_SERVICE_TX1_MIMO, LOC_2ND_SERVICE_SERTOR0, 
					0, 	0, 0,
					Aid_FwdPwr_WLte21_M, 			2, (INT8U *)&g_IRoSts->FwdPwr_WLte21_M[0],
					&DataCnt, CurrBuff, TimeVal);		
		//FwdAmpOvrPwrFail_WLte21_M		
	  	AlmReportDataMakeFunc(ChangeAlarm->FwdAmpOvrPwrFail_WLte21_M, CurAlarm->FwdAmpOvrPwrFail_WLte21_M, Aid_FwdAmpOvrPwrFail_WLte21_M, 22, 
					_USE, _USE, _USE,
					LOC_REMOTE, LOC_SERVICE_3G_LTE21, LOC_2ND_SERVICE_TX1_MIMO, LOC_2ND_SERVICE_SERTOR0, 
					Aid_FwdPwr_WLte21_M, 			2, (INT8U *)&g_IRoSts->FwdPwr_WLte21_M[0],
					Aid_FwdOutUpperLmt_WLte21_M, 	2, (INT8U *)&g_IRoSts->FwdOutUpperLmt_WLte21_M[0],				
					&DataCnt, CurrBuff, TimeVal);	
	}
	/////////////////////////////////////////////////////////////////
	// 20
	//FwdAmpDeviceFail_2G_Lte08_S		
  	AlmReportDataMakeFunc(ChangeAlarm->FwdAmpDeviceFail_2G_Lte08_S, CurAlarm->FwdAmpDeviceFail_2G_Lte08_S, Aid_FwdAmpDeviceFail_2G_Lte08_S, 17, 
				_USE, _UNUSE, _USE,
				LOC_REMOTE, LOC_SERVICE_2G_LTE08, LOC_2ND_SERVICE_TX0_SISO, LOC_2ND_SERVICE_SERTOR0, 
				0, 	0, 0,	
				Aid_FwdPwr_2G_Lte08_S, 		2, (INT8U *)&g_IRoSts->FwdPwr_2G_Lte08_S[0],
				&DataCnt, CurrBuff, TimeVal);
	//FwdAmpDCFail_2G_Lte08_S		
  	AlmReportDataMakeFunc(ChangeAlarm->FwdAmpDCFail_2G_Lte08_S, CurAlarm->FwdAmpDCFail_2G_Lte08_S, Aid_FwdAmpDCFail_2G_Lte08_S, 12,	//27, 
				_USE, _UNUSE, _UNUSE,
				LOC_REMOTE, LOC_SERVICE_2G_LTE08, LOC_2ND_SERVICE_TX0_SISO, LOC_2ND_SERVICE_SERTOR0, 
				0, 	0, 0,	//Aid_AmpDcVolt, 			6, (INT8U *)&g_IRoSts->AmpDcVolt,				
				0, 	0, 0,	//Aid_DigPwrVolt, 			4, (INT8U *)&g_IRoSts->DigPwrVolt,
				&DataCnt, CurrBuff, TimeVal);
	//FwdAmpLinkFail_2G_Lte08_S		
  	AlmReportDataMakeFunc(ChangeAlarm->FwdAmpLinkFail_2G_Lte08_S, CurAlarm->FwdAmpLinkFail_2G_Lte08_S, Aid_FwdAmpLinkFail_2G_Lte08_S, 12, 
				_USE, _UNUSE, _UNUSE,
				LOC_REMOTE, LOC_SERVICE_2G_LTE08, LOC_2ND_SERVICE_TX0_SISO, LOC_2ND_SERVICE_SERTOR0, 
				0, 	0, 0,
				0, 	0, 0,
				&DataCnt, CurrBuff, TimeVal);
	//FwdAmpOnOff_2G_Lte08_S	
	if (ChangeAlarm->FwdAmpOnOff_2G_Lte08_S)	//2016-12-06	
	{	
		if (CurAlarm->FwdAmpOnOff_2G_Lte08_S)
		{
			g_SysSts->AmpSts.FwdAmpOffCase[PAU_2G_LTE08_S_INX] = g_IRoSts->FwdAmpOffCase_2G_Lte08_S;
		}
	}
  	AlmReportDataMakeFunc(ChangeAlarm->FwdAmpOnOff_2G_Lte08_S, CurAlarm->FwdAmpOnOff_2G_Lte08_S, Aid_FwdAmpOnOff_2G_Lte08_S, 16, 
				_USE, _USE, _UNUSE,
				LOC_REMOTE, LOC_SERVICE_2G_LTE08, LOC_2ND_SERVICE_TX0_SISO, LOC_2ND_SERVICE_SERTOR0, 
				Aid_FwdAmpOffCase_2G_Lte08_S, 	1, (INT8U *)&g_SysSts->AmpSts.FwdAmpOffCase[PAU_2G_LTE08_S_INX],	//2016-12-06	g_IRoSts->FwdAmpOffCase_2G_Lte08_S,				
				0, 	0, 0,
				&DataCnt, CurrBuff, TimeVal);
	//FwdAmpVSWRFail_2G_Lte08_S		
  	AlmReportDataMakeFunc(ChangeAlarm->FwdAmpVSWRFail_2G_Lte08_S, CurAlarm->FwdAmpVSWRFail_2G_Lte08_S, Aid_FwdAmpVSWRFail_2G_Lte08_S, 22, 
				_USE, _USE, _USE,
				LOC_REMOTE, LOC_SERVICE_2G_LTE08, LOC_2ND_SERVICE_TX0_SISO, LOC_2ND_SERVICE_SERTOR0, 
				Aid_FwdAmpVSWRFail_2G_Lte08_S, 	2, (INT8U *)&g_IRoSts->FwdAmpVSWRFail_2G_Lte08_S[0],			
				Aid_FwdPwr_2G_Lte08_S, 			2, (INT8U *)&g_IRoSts->FwdPwr_2G_Lte08_S[0],
				&DataCnt, CurrBuff, TimeVal);		
	//FwdAmpHighTempFail_2G_Lte08_S		
  	AlmReportDataMakeFunc(ChangeAlarm->FwdAmpHighTempFail_2G_Lte08_S, CurAlarm->FwdAmpHighTempFail_2G_Lte08_S, Aid_FwdAmpHighTempFail_2G_Lte08_S, 17, 
				_USE, _UNUSE, _USE,
				LOC_REMOTE, LOC_SERVICE_2G_LTE08, LOC_2ND_SERVICE_TX0_SISO, LOC_2ND_SERVICE_SERTOR0, 
				0, 	0, 0,					
				Aid_FwdPwr_2G_Lte08_S, 			2, (INT8U *)&g_IRoSts->FwdPwr_2G_Lte08_S[0],
				&DataCnt, CurrBuff, TimeVal);	
	//FwdAmpOvrPwrFail_2G_Lte08_S		
  	AlmReportDataMakeFunc(ChangeAlarm->FwdAmpOvrPwrFail_2G_Lte08_S, CurAlarm->FwdAmpOvrPwrFail_2G_Lte08_S, Aid_FwdAmpOvrPwrFail_2G_Lte08_S, 22, 
				_USE, _USE, _USE,
				LOC_REMOTE, LOC_SERVICE_2G_LTE08, LOC_2ND_SERVICE_TX0_SISO, LOC_2ND_SERVICE_SERTOR0, 
				Aid_FwdPwr_2G_Lte08_S, 			2, (INT8U *)&g_IRoSts->FwdPwr_2G_Lte08_S[0],
				Aid_FwdOutUpperLmt_2G_Lte08_S, 	2, (INT8U *)&g_IRoSts->FwdOutUpperLmt_2G_Lte08_S[0],				
				&DataCnt, CurrBuff, TimeVal);							
	/////////////////////////////////////////////////////////////////
	// 21
	if (GetiRoRcuType() == __MiBOS_IRO_MIMO)
	{
		//FwdAmpDeviceFail_Lte08_M		
	  	AlmReportDataMakeFunc(ChangeAlarm->FwdAmpDeviceFail_Lte08_M, CurAlarm->FwdAmpDeviceFail_Lte08_M, Aid_FwdAmpDeviceFail_Lte08_M, 17, 
					_USE, _UNUSE, _USE,
					LOC_REMOTE, LOC_SERVICE_LTE08, LOC_2ND_SERVICE_TX1_MIMO, LOC_2ND_SERVICE_SERTOR0, 
					0, 	0, 0,
					Aid_FwdPwr_Lte08_M, 		2, (INT8U *)&g_IRoSts->FwdPwr_Lte08_M[0],
					&DataCnt, CurrBuff, TimeVal);
		//FwdAmpDCFail_Lte08_M		//SYSTEM DC Volt ARO -> Digital Power
	  	AlmReportDataMakeFunc(ChangeAlarm->FwdAmpDCFail_Lte08_M, CurAlarm->FwdAmpDCFail_Lte08_M, Aid_FwdAmpDCFail_Lte08_M, 12,	//27, 
					_USE, _UNUSE, _UNUSE,
					LOC_REMOTE, LOC_SERVICE_LTE08, LOC_2ND_SERVICE_TX1_MIMO, LOC_2ND_SERVICE_SERTOR0, 
					0, 	0, 0,	//Aid_AmpDcVolt, 			6, (INT8U *)&g_IRoSts->AmpDcVolt,				
					0, 	0, 0,	//Aid_DigPwrVolt, 			4, (INT8U *)&g_IRoSts->DigPwrVolt,
					&DataCnt, CurrBuff, TimeVal);
		//FwdAmpLinkFail_Lte08_M		
	  	AlmReportDataMakeFunc(ChangeAlarm->FwdAmpLinkFail_Lte08_M, CurAlarm->FwdAmpLinkFail_Lte08_M, Aid_FwdAmpLinkFail_Lte08_M, 12, 
					_USE, _UNUSE, _UNUSE,
					LOC_REMOTE, LOC_SERVICE_LTE08, LOC_2ND_SERVICE_TX1_MIMO, LOC_2ND_SERVICE_SERTOR0, 
					0, 	0, 0,
					0, 	0, 0,
					&DataCnt, CurrBuff, TimeVal);
		//FwdAmpOnOff_Lte08_M	
		if (ChangeAlarm->FwdAmpOnOff_Lte08_M)	//2016-12-06	
		{	
			if (CurAlarm->FwdAmpOnOff_Lte08_M)
			{
				g_SysSts->AmpSts.FwdAmpOffCase[PAU_LTE08_M_INX] = g_IRoSts->FwdAmpOffCase_Lte08_M;
			}
		}		
	  	AlmReportDataMakeFunc(ChangeAlarm->FwdAmpOnOff_Lte08_M, CurAlarm->FwdAmpOnOff_Lte08_M, Aid_FwdAmpOnOff_Lte08_M, 16, 
					_USE, _USE, _UNUSE,
					LOC_REMOTE, LOC_SERVICE_LTE08, LOC_2ND_SERVICE_TX1_MIMO, LOC_2ND_SERVICE_SERTOR0, 
					Aid_FwdAmpOffCase_Lte08_M, 		1, (INT8U *)&g_SysSts->AmpSts.FwdAmpOffCase[PAU_LTE08_M_INX],	//2016-12-06	g_IRoSts->FwdAmpOffCase_Lte08_M,				
					0, 	0, 0,
					&DataCnt, CurrBuff, TimeVal);
		//FwdAmpVSWRFail_Lte08_M		
	  	AlmReportDataMakeFunc(ChangeAlarm->FwdAmpVSWRFail_Lte08_M, CurAlarm->FwdAmpVSWRFail_Lte08_M, Aid_FwdAmpVSWRFail_Lte08_M, 22, 
					_USE, _USE, _USE,
					LOC_REMOTE, LOC_SERVICE_LTE08, LOC_2ND_SERVICE_TX1_MIMO, LOC_2ND_SERVICE_SERTOR0, 
					Aid_FwdAmpVSWRFail_Lte08_M, 	2, (INT8U *)&g_IRoSts->FwdAmpVSWRFail_Lte08_M[0],			
					Aid_FwdPwr_Lte08_M, 			2, (INT8U *)&g_IRoSts->FwdPwr_Lte08_M[0],
					&DataCnt, CurrBuff, TimeVal);		
		//FwdAmpHighTempFail_Lte08_M	
	  	AlmReportDataMakeFunc(ChangeAlarm->FwdAmpHighTempFail_Lte08_M, CurAlarm->FwdAmpHighTempFail_Lte08_M, Aid_FwdAmpHighTempFail_Lte08_M, 17, 
					_USE, _UNUSE, _USE,
					LOC_REMOTE, LOC_SERVICE_LTE08, LOC_2ND_SERVICE_TX1_MIMO, LOC_2ND_SERVICE_SERTOR0, 
					0, 	0, 0,
					Aid_FwdPwr_Lte08_M, 			2, (INT8U *)&g_IRoSts->FwdPwr_Lte08_M[0],
					&DataCnt, CurrBuff, TimeVal);		
		//FwdAmpOvrPwrFail_Lte08_M		
	  	AlmReportDataMakeFunc(ChangeAlarm->FwdAmpOvrPwrFail_Lte08_M, CurAlarm->FwdAmpOvrPwrFail_Lte08_M, Aid_FwdAmpOvrPwrFail_Lte08_M, 22, 
					_USE, _USE, _USE,
					LOC_REMOTE, LOC_SERVICE_LTE08, LOC_2ND_SERVICE_TX1_MIMO, LOC_2ND_SERVICE_SERTOR0, 
					Aid_FwdPwr_Lte08_M, 			2, (INT8U *)&g_IRoSts->FwdPwr_Lte08_M[0],
					Aid_FwdOutUpperLmt_Lte08_M, 	2, (INT8U *)&g_IRoSts->FwdOutUpperLmt_Lte08_M[0],				
					&DataCnt, CurrBuff, TimeVal);	
	}
	/////////////////////////////////////////////////////////////////
	// 22
	//FwdAmpDeviceFail_Lte18_S		
  	AlmReportDataMakeFunc(ChangeAlarm->FwdAmpDeviceFail_Lte18_S, CurAlarm->FwdAmpDeviceFail_Lte18_S, Aid_FwdAmpDeviceFail_Lte18_S, 17, 
				_USE, _UNUSE, _USE,
				LOC_REMOTE, LOC_SERVICE_LTE18, LOC_2ND_SERVICE_TX0_SISO, LOC_2ND_SERVICE_SERTOR0, 
				0, 	0, 0,	
				Aid_FwdPwr_Lte18_S, 		2, (INT8U *)&g_IRoSts->FwdPwr_Lte18_S[0],
				&DataCnt, CurrBuff, TimeVal);
	//FwdAmpDCFail_Lte18_S		
  	AlmReportDataMakeFunc(ChangeAlarm->FwdAmpDCFail_Lte18_S, CurAlarm->FwdAmpDCFail_Lte18_S, Aid_FwdAmpDCFail_Lte18_S, 12,	//27, 
				_USE, _UNUSE, _UNUSE,
				LOC_REMOTE, LOC_SERVICE_LTE18, LOC_2ND_SERVICE_TX0_SISO, LOC_2ND_SERVICE_SERTOR0, 
				0, 	0, 0,	//Aid_AmpDcVolt, 			6, (INT8U *)&g_IRoSts->AmpDcVolt,				
				0, 	0, 0,	//Aid_DigPwrVolt, 			4, (INT8U *)&g_IRoSts->DigPwrVolt,
				&DataCnt, CurrBuff, TimeVal);
	//FwdAmpLinkFail_Lte18_S		
  	AlmReportDataMakeFunc(ChangeAlarm->FwdAmpLinkFail_Lte18_S, CurAlarm->FwdAmpLinkFail_Lte18_S, Aid_FwdAmpLinkFail_Lte18_S, 12, 
				_USE, _UNUSE, _UNUSE,
				LOC_REMOTE, LOC_SERVICE_LTE18, LOC_2ND_SERVICE_TX0_SISO, LOC_2ND_SERVICE_SERTOR0, 
				0, 	0, 0,
				0, 	0, 0,
				&DataCnt, CurrBuff, TimeVal);
	//FwdAmpOnOff_Lte18_S	
	if (ChangeAlarm->FwdAmpOnOff_Lte18_S)	//2016-12-06	
	{	
		if (CurAlarm->FwdAmpOnOff_Lte18_S)
		{
			g_SysSts->AmpSts.FwdAmpOffCase[PAU_LTE18_S_INX] = g_IRoSts->FwdAmpOffCase_Lte18_S;
		}
	}	
  	AlmReportDataMakeFunc(ChangeAlarm->FwdAmpOnOff_Lte18_S, CurAlarm->FwdAmpOnOff_Lte18_S, Aid_FwdAmpOnOff_Lte18_S, 16, 
				_USE, _USE, _UNUSE,
				LOC_REMOTE, LOC_SERVICE_LTE18, LOC_2ND_SERVICE_TX0_SISO, LOC_2ND_SERVICE_SERTOR0, 
				Aid_FwdAmpOffCase_Lte18_S, 	1, (INT8U *)&g_SysSts->AmpSts.FwdAmpOffCase[PAU_LTE18_S_INX],	//2016-12-06	g_IRoSts->FwdAmpOffCase_Lte18_S,				
				0, 	0, 0,
				&DataCnt, CurrBuff, TimeVal);
	//FwdAmpVSWRFail_Lte18_S		
  	AlmReportDataMakeFunc(ChangeAlarm->FwdAmpVSWRFail_Lte18_S, CurAlarm->FwdAmpVSWRFail_Lte18_S, Aid_FwdAmpVSWRFail_Lte18_S, 22, 
				_USE, _USE, _USE,
				LOC_REMOTE, LOC_SERVICE_LTE18, LOC_2ND_SERVICE_TX0_SISO, LOC_2ND_SERVICE_SERTOR0, 
				Aid_FwdAmpVSWRFail_Lte18_S, 	2, (INT8U *)&g_IRoSts->FwdAmpVSWRFail_Lte18_S[0],			
				Aid_FwdPwr_Lte18_S, 			2, (INT8U *)&g_IRoSts->FwdPwr_Lte18_S[0],
				&DataCnt, CurrBuff, TimeVal);		
	//FwdAmpHighTempFail_Lte18_S		
  	AlmReportDataMakeFunc(ChangeAlarm->FwdAmpHighTempFail_Lte18_S, CurAlarm->FwdAmpHighTempFail_Lte18_S, Aid_FwdAmpHighTempFail_Lte18_S, 17, 
				_USE, _UNUSE, _USE,
				LOC_REMOTE, LOC_SERVICE_LTE18, LOC_2ND_SERVICE_TX0_SISO, LOC_2ND_SERVICE_SERTOR0, 
				0, 	0, 0,					
				Aid_FwdPwr_Lte18_S, 			2, (INT8U *)&g_IRoSts->FwdPwr_Lte18_S[0],
				&DataCnt, CurrBuff, TimeVal);	
	//FwdAmpOvrPwrFail_Lte18_S		
  	AlmReportDataMakeFunc(ChangeAlarm->FwdAmpOvrPwrFail_Lte18_S, CurAlarm->FwdAmpOvrPwrFail_Lte18_S, Aid_FwdAmpOvrPwrFail_Lte18_S, 22, 
				_USE, _USE, _USE,
				LOC_REMOTE, LOC_SERVICE_LTE18, LOC_2ND_SERVICE_TX0_SISO, LOC_2ND_SERVICE_SERTOR0, 
				Aid_FwdPwr_Lte18_S, 			2, (INT8U *)&g_IRoSts->FwdPwr_Lte18_S[0],
				Aid_FwdOutUpperLmt_Lte18_S, 	2, (INT8U *)&g_IRoSts->FwdOutUpperLmt_Lte18_S[0],				
				&DataCnt, CurrBuff, TimeVal);							
	/////////////////////////////////////////////////////////////////
	// 23
	if (GetiRoRcuType() == __MiBOS_IRO_MIMO)
	{
		//FwdAmpDeviceFail_Lte18_M		
	  	AlmReportDataMakeFunc(ChangeAlarm->FwdAmpDeviceFail_Lte18_M, CurAlarm->FwdAmpDeviceFail_Lte18_M, Aid_FwdAmpDeviceFail_Lte18_M, 17, 
					_USE, _UNUSE, _USE,
					LOC_REMOTE, LOC_SERVICE_LTE18, LOC_2ND_SERVICE_TX1_MIMO, LOC_2ND_SERVICE_SERTOR0, 
					0, 	0, 0,
					Aid_FwdPwr_Lte18_M, 		2, (INT8U *)&g_IRoSts->FwdPwr_Lte18_M[0],
					&DataCnt, CurrBuff, TimeVal);
		//FwdAmpDCFail_Lte18_M		//SYSTEM DC Volt ARO -> Digital Power
	  	AlmReportDataMakeFunc(ChangeAlarm->FwdAmpDCFail_Lte18_M, CurAlarm->FwdAmpDCFail_Lte18_M, Aid_FwdAmpDCFail_Lte18_M, 12,	//27, 
					_USE, _UNUSE, _UNUSE,
					LOC_REMOTE, LOC_SERVICE_LTE18, LOC_2ND_SERVICE_TX1_MIMO, LOC_2ND_SERVICE_SERTOR0, 
					0, 	0, 0,	//Aid_AmpDcVolt, 			6, (INT8U *)&g_IRoSts->AmpDcVolt,				
					0, 	0, 0,	//Aid_DigPwrVolt, 			4, (INT8U *)&g_IRoSts->DigPwrVolt,
					&DataCnt, CurrBuff, TimeVal);
		//FwdAmpLinkFail_Lte18_M		
	  	AlmReportDataMakeFunc(ChangeAlarm->FwdAmpLinkFail_Lte18_M, CurAlarm->FwdAmpLinkFail_Lte18_M, Aid_FwdAmpLinkFail_Lte18_M, 12, 
					_USE, _UNUSE, _UNUSE,
					LOC_REMOTE, LOC_SERVICE_LTE18, LOC_2ND_SERVICE_TX1_MIMO, LOC_2ND_SERVICE_SERTOR0, 
					0, 	0, 0,
					0, 	0, 0,
					&DataCnt, CurrBuff, TimeVal);
		//FwdAmpOnOff_Lte18_M	
		if (ChangeAlarm->FwdAmpOnOff_Lte18_M)	//2016-12-06	
		{	
			if (CurAlarm->FwdAmpOnOff_Lte18_M)
			{
				g_SysSts->AmpSts.FwdAmpOffCase[PAU_LTE18_M_INX] = g_IRoSts->FwdAmpOffCase_Lte18_M;
			}
		}			
	  	AlmReportDataMakeFunc(ChangeAlarm->FwdAmpOnOff_Lte18_M, CurAlarm->FwdAmpOnOff_Lte18_M, Aid_FwdAmpOnOff_Lte18_M, 16, 
					_USE, _USE, _UNUSE,
					LOC_REMOTE, LOC_SERVICE_LTE18, LOC_2ND_SERVICE_TX1_MIMO, LOC_2ND_SERVICE_SERTOR0, 
					Aid_FwdAmpOffCase_Lte18_M, 		1, (INT8U *)&g_SysSts->AmpSts.FwdAmpOffCase[PAU_LTE18_M_INX],	//2016-12-06	g_IRoSts->FwdAmpOffCase_Lte18_M,				
					0, 	0, 0,
					&DataCnt, CurrBuff, TimeVal);
		//FwdAmpVSWRFail_Lte18_M		
	  	AlmReportDataMakeFunc(ChangeAlarm->FwdAmpVSWRFail_Lte18_M, CurAlarm->FwdAmpVSWRFail_Lte18_M, Aid_FwdAmpVSWRFail_Lte18_M, 22, 
					_USE, _USE, _USE,
					LOC_REMOTE, LOC_SERVICE_LTE18, LOC_2ND_SERVICE_TX1_MIMO, LOC_2ND_SERVICE_SERTOR0, 
					Aid_FwdAmpVSWRFail_Lte18_M, 	2, (INT8U *)&g_IRoSts->FwdAmpVSWRFail_Lte18_M[0],			
					Aid_FwdPwr_Lte18_M, 			2, (INT8U *)&g_IRoSts->FwdPwr_Lte18_M[0],
					&DataCnt, CurrBuff, TimeVal);		
		//FwdAmpHighTempFail_Lte18_M	
	  	AlmReportDataMakeFunc(ChangeAlarm->FwdAmpHighTempFail_Lte18_M, CurAlarm->FwdAmpHighTempFail_Lte18_M, Aid_FwdAmpHighTempFail_Lte18_M, 17, 
					_USE, _UNUSE, _USE,
					LOC_REMOTE, LOC_SERVICE_LTE18, LOC_2ND_SERVICE_TX1_MIMO, LOC_2ND_SERVICE_SERTOR0, 
					0, 	0, 0,
					Aid_FwdPwr_Lte18_M, 			2, (INT8U *)&g_IRoSts->FwdPwr_Lte18_M[0],
					&DataCnt, CurrBuff, TimeVal);		
		//FwdAmpOvrPwrFail_Lte18_M		
	  	AlmReportDataMakeFunc(ChangeAlarm->FwdAmpOvrPwrFail_Lte18_M, CurAlarm->FwdAmpOvrPwrFail_Lte18_M, Aid_FwdAmpOvrPwrFail_Lte18_M, 22, 
					_USE, _USE, _USE,
					LOC_REMOTE, LOC_SERVICE_LTE18, LOC_2ND_SERVICE_TX1_MIMO, LOC_2ND_SERVICE_SERTOR0, 
					Aid_FwdPwr_Lte18_M, 			2, (INT8U *)&g_IRoSts->FwdPwr_Lte18_M[0],
					Aid_FwdOutUpperLmt_Lte18_M, 	2, (INT8U *)&g_IRoSts->FwdOutUpperLmt_Lte18_M[0],				
					&DataCnt, CurrBuff, TimeVal);	
	}
	/////////////////////////////////////////////////////////////////
	// 24
	//FwdAmpDeviceFail_Lte26_S		
  	AlmReportDataMakeFunc(ChangeAlarm->FwdAmpDeviceFail_Lte26_S, CurAlarm->FwdAmpDeviceFail_Lte26_S, Aid_FwdAmpDeviceFail_Lte26_S, 17, 
				_USE, _UNUSE, _USE,
				LOC_REMOTE, LOC_SERVICE_LTE4TH, LOC_2ND_SERVICE_TX0_SISO, LOC_2ND_SERVICE_SERTOR0, 
				0, 	0, 0,	
				Aid_FwdPwr_Lte26_20M_10M_S, 		2, (INT8U *)&g_IRoSts->FwdPwr_Lte26_20M_10M_S[0],
				&DataCnt, CurrBuff, TimeVal);
	//FwdAmpDCFail_Lte26_S		
  	AlmReportDataMakeFunc(ChangeAlarm->FwdAmpDCFail_Lte26_S, CurAlarm->FwdAmpDCFail_Lte26_S, Aid_FwdAmpDCFail_Lte26_S, 12,	//27, 
				_USE, _UNUSE, _UNUSE,
				LOC_REMOTE, LOC_SERVICE_LTE4TH, LOC_2ND_SERVICE_TX0_SISO, LOC_2ND_SERVICE_SERTOR0, 
				0, 	0, 0,	//Aid_AmpDcVolt, 			6, (INT8U *)&g_IRoSts->AmpDcVolt,				
				0, 	0, 0,	//Aid_DigPwrVolt, 		4, (INT8U *)&g_IRoSts->DigPwrVolt,
				&DataCnt, CurrBuff, TimeVal);
	//FwdAmpLinkFail_Lte26_S			
  	AlmReportDataMakeFunc(ChangeAlarm->FwdAmpLinkFail_Lte26_S, CurAlarm->FwdAmpLinkFail_Lte26_S, Aid_FwdAmpLinkFail_Lte26_S, 12, 
				_USE, _UNUSE, _UNUSE,
				LOC_REMOTE, LOC_SERVICE_LTE4TH, LOC_2ND_SERVICE_TX0_SISO, LOC_2ND_SERVICE_SERTOR0, 
				0, 	0, 0,
				0, 	0, 0,
				&DataCnt, CurrBuff, TimeVal);
	//FwdAmpOnOff_Lte26_S	
	if (ChangeAlarm->FwdAmpOnOff_Lte26_S)	//2016-12-06	
	{	
		if (CurAlarm->FwdAmpOnOff_Lte26_S)
		{
			g_SysSts->AmpSts.FwdAmpOffCase[PAU_LTE26_S_INX] = g_IRoSts->FwdAmpOffCase_Lte26_S;
		}
	}	
  	AlmReportDataMakeFunc(ChangeAlarm->FwdAmpOnOff_Lte26_S, CurAlarm->FwdAmpOnOff_Lte26_S, Aid_FwdAmpOnOff_Lte26_S, 16, 
				_USE, _USE, _UNUSE,
				LOC_REMOTE, LOC_SERVICE_LTE4TH, LOC_2ND_SERVICE_TX0_SISO, LOC_2ND_SERVICE_SERTOR0, 
				Aid_FwdAmpOffCase_Lte26_S, 	1, (INT8U *)&g_SysSts->AmpSts.FwdAmpOffCase[PAU_LTE26_S_INX],	//2016-12-06	g_IRoSts->FwdAmpOffCase_Lte26_S,				
				0, 	0, 0,
				&DataCnt, CurrBuff, TimeVal);
	//FwdAmpVSWRFail_Lte26_S		
  	AlmReportDataMakeFunc(ChangeAlarm->FwdAmpVSWRFail_Lte26_S, CurAlarm->FwdAmpVSWRFail_Lte26_S, Aid_FwdAmpVSWRFail_Lte26_S, 22, 
				_USE, _USE, _USE,
				LOC_REMOTE, LOC_SERVICE_LTE4TH, LOC_2ND_SERVICE_TX0_SISO, LOC_2ND_SERVICE_SERTOR0, 
				Aid_FwdAmpVSWRFail_Lte26_S, 	2, (INT8U *)&g_IRoSts->FwdAmpVSWRFail_Lte26_S[0],			
				Aid_FwdPwr_Lte26_20M_10M_S, 	2, (INT8U *)&g_IRoSts->FwdPwr_Lte26_20M_10M_S[0],
				&DataCnt, CurrBuff, TimeVal);		
	//FwdAmpHighTempFail_Lte26_S	
  	AlmReportDataMakeFunc(ChangeAlarm->FwdAmpHighTempFail_Lte26_S, CurAlarm->FwdAmpHighTempFail_Lte26_S, Aid_FwdAmpHighTempFail_Lte26_S, 17, 
				_USE, _UNUSE, _USE,
				LOC_REMOTE, LOC_SERVICE_LTE4TH, LOC_2ND_SERVICE_TX0_SISO, LOC_2ND_SERVICE_SERTOR0, 
				0, 	0, 0,
				Aid_FwdPwr_Lte26_20M_10M_S, 	2, (INT8U *)&g_IRoSts->FwdPwr_Lte26_20M_10M_S[0],
				&DataCnt, CurrBuff, TimeVal);		
	//FwdAmpOvrPwrFail_Lte26_S		
  	AlmReportDataMakeFunc(ChangeAlarm->FwdAmpOvrPwrFail_Lte26_S, CurAlarm->FwdAmpOvrPwrFail_Lte26_S, Aid_FwdAmpOvrPwrFail_Lte26_S, 22, 
				_USE, _USE, _USE,
				LOC_REMOTE, LOC_SERVICE_LTE4TH, LOC_2ND_SERVICE_TX0_SISO, LOC_2ND_SERVICE_SERTOR0, 
				Aid_FwdPwr_Lte26_20M_10M_S, 			2, (INT8U *)&g_IRoSts->FwdPwr_Lte26_20M_10M_S[0],
				Aid_FwdOutUpperLmt_Lte26_20M_10M_S, 	2, (INT8U *)&g_IRoSts->FwdOutUpperLmt_Lte26_20M_10M_S[0],				
				&DataCnt, CurrBuff, TimeVal);			
	/////////////////////////////////////////////////////////////////
	// 25
	if (GetiRoRcuType() == __MiBOS_IRO_MIMO)
	{
		//FwdAmpDeviceFail_Lte26_M		//AMP MEAS. GAIN??????????
	 	AlmReportDataMakeFunc(ChangeAlarm->FwdAmpDeviceFail_Lte26_M, CurAlarm->FwdAmpDeviceFail_Lte26_M, Aid_FwdAmpDeviceFail_Lte26_M, 17, 
					_USE, _UNUSE, _USE,
					LOC_REMOTE, LOC_SERVICE_LTE4TH, LOC_2ND_SERVICE_TX1_MIMO, LOC_2ND_SERVICE_SERTOR0, 
					0, 	0, 0,
					Aid_FwdPwr_Lte26_20M_10M_M, 		2, (INT8U *)&g_IRoSts->FwdPwr_Lte26_20M_10M_M[0],
					&DataCnt, CurrBuff, TimeVal);
		//FwdAmpDCFail_Lte26_M		//SYSTEM DC Volt ARO -> Digital Power
	  	AlmReportDataMakeFunc(ChangeAlarm->FwdAmpDCFail_Lte26_M, CurAlarm->FwdAmpDCFail_Lte26_M, Aid_FwdAmpDCFail_Lte26_M, 12,//27, 
					_USE, _UNUSE, _UNUSE,
					LOC_REMOTE, LOC_SERVICE_LTE4TH, LOC_2ND_SERVICE_TX1_MIMO, LOC_2ND_SERVICE_SERTOR0, 
					0, 	0, 0,	//Aid_AmpDcVolt, 				6, (INT8U *)&g_IRoSts->AmpDcVolt,				
					0, 	0, 0,	//Aid_DigPwrVolt, 			4, (INT8U *)&g_IRoSts->DigPwrVolt,
					&DataCnt, CurrBuff, TimeVal);
		//FwdAmpLinkFail_Lte26_M		
	  	AlmReportDataMakeFunc(ChangeAlarm->FwdAmpLinkFail_Lte26_M, CurAlarm->FwdAmpLinkFail_Lte26_M, Aid_FwdAmpLinkFail_Lte26_M, 12, 
					_USE, _UNUSE, _UNUSE,
					LOC_REMOTE, LOC_SERVICE_LTE4TH, LOC_2ND_SERVICE_TX1_MIMO, LOC_2ND_SERVICE_SERTOR0, 
					0, 	0, 0,
					0, 	0, 0,
					&DataCnt, CurrBuff, TimeVal);
		//FwdAmpOnOff_Lte26_M		
		if (ChangeAlarm->FwdAmpOnOff_Lte26_M)	//2016-12-06	
		{	
			if (CurAlarm->FwdAmpOnOff_Lte26_M)
			{
				g_SysSts->AmpSts.FwdAmpOffCase[PAU_LTE26_M_INX] = g_IRoSts->FwdAmpOffCase_Lte26_M;
			}
		}		
	  	AlmReportDataMakeFunc(ChangeAlarm->FwdAmpOnOff_Lte26_M, CurAlarm->FwdAmpOnOff_Lte26_M, Aid_FwdAmpOnOff_Lte26_M, 16, 
					_USE, _USE, _UNUSE,
					LOC_REMOTE, LOC_SERVICE_LTE4TH, LOC_2ND_SERVICE_TX1_MIMO, LOC_2ND_SERVICE_SERTOR0, 
					Aid_FwdAmpOffCase_Lte26_M, 	1, (INT8U *)&g_SysSts->AmpSts.FwdAmpOffCase[PAU_LTE26_M_INX],	//2016-12-06	g_IRoSts->FwdAmpOffCase_Lte26_M,				
					0, 	0, 0,
					&DataCnt, CurrBuff, TimeVal);
		//FwdAmpVSWRFail_Lte26_M		
	  	AlmReportDataMakeFunc(ChangeAlarm->FwdAmpVSWRFail_Lte26_M, CurAlarm->FwdAmpVSWRFail_Lte26_M, Aid_FwdAmpVSWRFail_Lte26_M, 22, 
					_USE, _USE, _USE,
					LOC_REMOTE, LOC_SERVICE_LTE4TH, LOC_2ND_SERVICE_TX1_MIMO, LOC_2ND_SERVICE_SERTOR0, 
					Aid_FwdAmpVSWRFail_Lte26_M, 	2, (INT8U *)&g_IRoSts->FwdAmpVSWRFail_Lte26_M[0],			
					Aid_FwdPwr_Lte26_20M_10M_M, 	2, (INT8U *)&g_IRoSts->FwdPwr_Lte26_20M_10M_M[0],
					&DataCnt, CurrBuff, TimeVal);		
		//FwdAmpHighTempFail_Lte26_M	
	  	AlmReportDataMakeFunc(ChangeAlarm->FwdAmpHighTempFail_Lte26_M, CurAlarm->FwdAmpHighTempFail_Lte26_M, Aid_FwdAmpHighTempFail_Lte26_M, 17, 
					_USE, _UNUSE, _USE,
					LOC_REMOTE, LOC_SERVICE_LTE4TH, LOC_2ND_SERVICE_TX1_MIMO, LOC_2ND_SERVICE_SERTOR0, 
					0, 	0, 0,				
					Aid_FwdPwr_Lte26_20M_10M_M, 	2, (INT8U *)&g_IRoSts->FwdPwr_Lte26_20M_10M_M[0],
					&DataCnt, CurrBuff, TimeVal);		
		//FwdAmpOvrPwrFail_Lte26_M		
	  	AlmReportDataMakeFunc(ChangeAlarm->FwdAmpOvrPwrFail_Lte26_M, CurAlarm->FwdAmpOvrPwrFail_Lte26_M, Aid_FwdAmpOvrPwrFail_Lte26_M, 22, 
					_USE, _USE, _USE,
					LOC_REMOTE, LOC_SERVICE_LTE4TH, LOC_2ND_SERVICE_TX1_MIMO, LOC_2ND_SERVICE_SERTOR0, 
					Aid_FwdPwr_Lte26_20M_10M_M, 			2, (INT8U *)&g_IRoSts->FwdPwr_Lte26_20M_10M_M[0],
					Aid_FwdOutUpperLmt_Lte26_20M_10M_M, 	2, (INT8U *)&g_IRoSts->FwdOutUpperLmt_Lte26_20M_10M_M[0],				
					&DataCnt, CurrBuff, TimeVal);		
	}
	/////////////////////////////////////////////////////////////////
	// 26. DPD
	if (GetiRoRcuType() == __MiBOS_IRO_MIMO)
	{
		//DpdMdlAlm_Lte26_M
	   	AlmReportDataMakeFunc(ChangeAlarm->DpdMdlAlm_Lte26_M, CurAlarm->DpdMdlAlm_Lte26_M, Aid_DpdMdlAlm_Lte26_M, 16, 
								_USE, _USE, _UNUSE,
								LOC_REMOTE, LOC_SERVICE_MDL, hinibble(LOC_2ND_RMT_MDL_DTU_C0M), lonibble(LOC_2ND_RMT_MDL_DTU_C0M), 
								Aid_DpdMdlAlmReason_Lte26_M, 	1, (INT8U *)&g_IRoSts->DpdMdlAlmReason_Lte26_M,
								0, 	0, 0,
								&DataCnt, CurrBuff, TimeVal);	
	}
	//DpdMdlAlm_Lte26_S
   	AlmReportDataMakeFunc(ChangeAlarm->DpdMdlAlm_Lte26_S, CurAlarm->DpdMdlAlm_Lte26_S, Aid_DpdMdlAlm_Lte26_S, 16, 
							_USE, _USE, _UNUSE,
							LOC_REMOTE, LOC_SERVICE_MDL, hinibble(LOC_2ND_RMT_MDL_DTU_C0M), lonibble(LOC_2ND_RMT_MDL_DTU_C0M), 
							Aid_DpdMdlAlmReason_Lte26_S, 	1, (INT8U *)&g_IRoSts->DpdMdlAlmReason_Lte26_S,
							0, 	0, 0,
							&DataCnt, CurrBuff, TimeVal);	
	if (GetiRoRcuType() == __MiBOS_IRO_MIMO)
	{
		//DpdMdlAlm_Lte18_M
	   	AlmReportDataMakeFunc(ChangeAlarm->DpdMdlAlm_Lte18_M, CurAlarm->DpdMdlAlm_Lte18_M, Aid_DpdMdlAlm_Lte18_M, 16, 
								_USE, _USE, _UNUSE,
								LOC_REMOTE, LOC_SERVICE_MDL, hinibble(LOC_2ND_RMT_MDL_DTU_C0M), lonibble(LOC_2ND_RMT_MDL_DTU_C0M), 
								Aid_DpdMdlAlmReason_Lte18_M, 	1, (INT8U *)&g_IRoSts->DpdMdlAlmReason_Lte18_M,
								0, 	0, 0,
								&DataCnt, CurrBuff, TimeVal);
	}
	//DpdMdlAlm_Lte18_S
   	AlmReportDataMakeFunc(ChangeAlarm->DpdMdlAlm_Lte18_S, CurAlarm->DpdMdlAlm_Lte18_S, Aid_DpdMdlAlm_Lte18_S, 16, 
							_USE, _USE, _UNUSE,
							LOC_REMOTE, LOC_SERVICE_MDL, hinibble(LOC_2ND_RMT_MDL_DTU_C0M), lonibble(LOC_2ND_RMT_MDL_DTU_C0M), 
							Aid_DpdMdlAlmReason_Lte18_S, 	1, (INT8U *)&g_IRoSts->DpdMdlAlmReason_Lte18_S,
							0, 	0, 0,
							&DataCnt, CurrBuff, TimeVal);	
	if (GetiRoRcuType() == __MiBOS_IRO_MIMO)
	{
		//DpdMdlAlm_Lte08_M
	   	AlmReportDataMakeFunc(ChangeAlarm->DpdMdlAlm_Lte08_M, CurAlarm->DpdMdlAlm_Lte08_M, Aid_DpdMdlAlm_Lte08_M, 16, 
								_USE, _USE, _UNUSE,
								LOC_REMOTE, LOC_SERVICE_MDL, hinibble(LOC_2ND_RMT_MDL_DTU_C0M), lonibble(LOC_2ND_RMT_MDL_DTU_C0M), 
								Aid_DpdMdlAlmReason_Lte08_M, 	1, (INT8U *)&g_IRoSts->DpdMdlAlmReason_Lte08_M,
								0, 	0, 0,
								&DataCnt, CurrBuff, TimeVal);
	}
	//DpdMdlAlm_2G_Lte08_S
   	AlmReportDataMakeFunc(ChangeAlarm->DpdMdlAlm_2G_Lte08_S, CurAlarm->DpdMdlAlm_2G_Lte08_S, Aid_DpdMdlAlm_2G_Lte08_S, 16, 
							_USE, _USE, _UNUSE,
							LOC_REMOTE, LOC_SERVICE_MDL, hinibble(LOC_2ND_RMT_MDL_DTU_C0M), lonibble(LOC_2ND_RMT_MDL_DTU_C0M), 
							Aid_DpdMdlAlmReason_2G_Lte08_S, 	1, (INT8U *)&g_IRoSts->DpdMdlAlmReason_2G_Lte08_S,
							0, 	0, 0,
							&DataCnt, CurrBuff, TimeVal);	
	if (GetiRoRcuType() == __MiBOS_IRO_MIMO)
	{
		//DpdMdlAlm_WLte21_M
	   	AlmReportDataMakeFunc(ChangeAlarm->DpdMdlAlm_WLte21_M, CurAlarm->DpdMdlAlm_WLte21_M, Aid_DpdMdlAlm_WLte21_M, 16, 
								_USE, _USE, _UNUSE,
							LOC_REMOTE, LOC_SERVICE_MDL, hinibble(LOC_2ND_RMT_MDL_DTU_C0M), lonibble(LOC_2ND_RMT_MDL_DTU_C0M), 
								Aid_DpdMdlAlmReason_WLte21_M, 	1, (INT8U *)&g_IRoSts->DpdMdlAlmReason_WLte21_M,
								0, 	0, 0,
								&DataCnt, CurrBuff, TimeVal);	
	}
	//DpdMdlAlm_WLte21_S
   	AlmReportDataMakeFunc(ChangeAlarm->DpdMdlAlm_WLte21_S, CurAlarm->DpdMdlAlm_WLte21_S, Aid_DpdMdlAlm_WLte21_S, 16, 
							_USE, _USE, _UNUSE,
							LOC_REMOTE, LOC_SERVICE_MDL, hinibble(LOC_2ND_RMT_MDL_DTU_C0M), lonibble(LOC_2ND_RMT_MDL_DTU_C0M), 
							Aid_DpdMdlAlmReason_WLte21_S, 	1, (INT8U *)&g_IRoSts->DpdMdlAlmReason_WLte21_S,
							0, 	0, 0,
							&DataCnt, CurrBuff, TimeVal);	
	/////////////////////////////////////////////////////////////////
	// 27. Delay
	//DelayMeasreFail_Lte21_S
  	AlmReportDataMakeFunc(ChangeAlarm->DelayMeasreFail_Lte21_S, CurAlarm->DelayMeasreFail_Lte21_S, Aid_DelayMeasuredValue_Lte21, 17, 
							_USE, _USE, _UNUSE,
							LOC_REMOTE, LOC_SERVICE_LTE21, LOC_2ND_SERVICE_TX0_SISO, LOC_2ND_SERVICE_SERTOR0, 
							Aid_DelayMeasuredValue_Lte21, 	2, (INT8U *)&g_IRoSts->DelayMeasuredDistace_Lte21[0],		
							0, 	0, 0,			
							&DataCnt, CurrBuff, TimeVal);	
	//DelayMeasreFail_Lte26_S
  	AlmReportDataMakeFunc(ChangeAlarm->DelayMeasreFail_Lte26_S, CurAlarm->DelayMeasreFail_Lte26_S, Aid_DelayMeasuredValue_Lte26, 17, 
							_USE, _USE, _UNUSE,
							LOC_REMOTE, LOC_SERVICE_LTE4TH, LOC_2ND_SERVICE_TX0_SISO, LOC_2ND_SERVICE_SERTOR0, 
							Aid_DelayMeasuredValue_Lte26, 	2,  (INT8U *)&g_IRoSts->DelayMeasuredDistace_Lte26[0],	
							0, 	0, 0,
							&DataCnt, CurrBuff, TimeVal);	
	//DelayMeasreFail_Lte18_S
  	AlmReportDataMakeFunc(ChangeAlarm->DelayMeasreFail_Lte18_S, CurAlarm->DelayMeasreFail_Lte18_S, Aid_DelayMeasuredValue_Lte18, 17, 
							_USE, _USE, _UNUSE,
							LOC_REMOTE, LOC_SERVICE_LTE18, LOC_2ND_SERVICE_TX0_SISO, LOC_2ND_SERVICE_SERTOR0, 
							Aid_DelayMeasuredValue_Lte18, 	2, (INT8U *)&g_IRoSts->DelayMeasuredDistace_Lte18[0],		
							0, 	0, 0,			
							&DataCnt, CurrBuff, TimeVal);	
	//DelayMeasreFail_Lte08_S
  	AlmReportDataMakeFunc(ChangeAlarm->DelayMeasreFail_Lte08_S, CurAlarm->DelayMeasreFail_Lte08_S, Aid_DelayMeasuredValue_Lte08, 17, 
							_USE, _USE, _UNUSE,
							LOC_REMOTE, LOC_SERVICE_LTE08, LOC_2ND_SERVICE_TX0_SISO, LOC_2ND_SERVICE_SERTOR0, 
							Aid_DelayMeasuredValue_Lte08, 	2, (INT8U *)&g_IRoSts->DelayMeasuredDistace_Lte08[0],		
							0, 	0, 0,			
							&DataCnt, CurrBuff, TimeVal);	
	/////////////////////////////////////////////////////////////////
	// 29. ETC
	//PayloadOffNotiAlm		//2025 pncr 25-12-03
   	AlmReportDataMakeFunc(ChangeAlarm->PayloadOffNotiAlm, CurAlarm->PayloadOffNotiAlm, Aid_PayloadOffNotiAlm, 12, 
							_USE, _UNUSE, _UNUSE,
							LOC_REMOTE, LOC_SERVICE_MDL, hinibble(LOC_2ND_RMT_MDL_RCU), lonibble(LOC_2ND_RMT_MDL_RCU), 
							0, 	0, 0,
							0, 	0, 0,
							&DataCnt, CurrBuff, TimeVal);	
	//PsuLinkFail
   	AlmReportDataMakeFunc(ChangeAlarm->PsuLinkFail, CurAlarm->PsuLinkFail, Aid_PsuLinkFail, 12, 
							_USE, _UNUSE, _UNUSE,
							LOC_REMOTE, LOC_SERVICE_MDL, hinibble(LOC_2ND_RMT_MDL_PSU), lonibble(LOC_2ND_RMT_MDL_PSU), 
							0, 	0, 0,
							0, 	0, 0,
							&DataCnt, CurrBuff, TimeVal);
	if (GetiRoRcuType() == __MiBOS_IRO_MIMO)
	{
		//DigtalBDLinkFail_M
	   	AlmReportDataMakeFunc(ChangeAlarm->DigtalBDLinkFail_M, CurAlarm->DigtalBDLinkFail_M, Aid_DigtalBDLinkFail_M, 12, 
								_USE, _UNUSE, _UNUSE,
								LOC_REMOTE, LOC_SERVICE_MDL, hinibble(LOC_2ND_RMT_MDL_RCU), lonibble(LOC_2ND_RMT_MDL_RCU), 
								0, 	0, 0,
								0, 	0, 0,
								&DataCnt, CurrBuff, TimeVal);
	}
	//DigtalBDLinkFail
   	AlmReportDataMakeFunc(ChangeAlarm->DigtalBDLinkFail, CurAlarm->DigtalBDLinkFail, Aid_DigtalBD0LinkFail, 12, 
							_USE, _UNUSE, _UNUSE,
							LOC_REMOTE, LOC_SERVICE_MDL, hinibble(LOC_2ND_RMT_MDL_RCU), lonibble(LOC_2ND_RMT_MDL_RCU), 
							0, 	0, 0,
							0, 	0, 0,
							&DataCnt, CurrBuff, TimeVal);
	//DigtalBDFail
   	AlmReportDataMakeFunc(ChangeAlarm->DigtalBDFail, CurAlarm->DigtalBDFail, Aid_DigtalBD0Fail, 16, 
							_USE, _USE, _UNUSE,
							LOC_REMOTE, LOC_SERVICE_MDL, hinibble(LOC_2ND_RMT_MDL_DTU_C0M), lonibble(LOC_2ND_RMT_MDL_DTU_C0M), 
							Aid_Opt0Alarm, 	1, (INT8U *)&g_IRoSts->Opt0Alarm,
							0, 	0, 0,
							&DataCnt, CurrBuff, TimeVal);
	/////////////////////////////////////////////////////////////////
	// 30
	//SuppressionReset_DigitalBoard
   	AlmReportDataMakeFunc(ChangeAlarm->SuppressionReset_DigitalBoard, CurAlarm->SuppressionReset_DigitalBoard, Aid_SuppressionReset_DigitalBoard, 12, 
							_USE, _UNUSE, _UNUSE,
							LOC_REMOTE, LOC_SERVICE_MDL, hinibble(LOC_2ND_RMT_MDL_RCU), lonibble(LOC_2ND_RMT_MDL_RCU), 
							0, 	0, 0,
							0, 	0, 0,
							&DataCnt, CurrBuff, TimeVal);	
	//SuppressionReset_PDAlarm
   	AlmReportDataMakeFunc(ChangeAlarm->SuppressionReset_PDAlarm, CurAlarm->SuppressionReset_PDAlarm, Aid_SuppressionReset_PDAlarm, 12, 
							_USE, _UNUSE, _UNUSE,
							LOC_REMOTE, LOC_SERVICE_MDL, hinibble(LOC_2ND_RMT_MDL_RCU), lonibble(LOC_2ND_RMT_MDL_RCU), 
							0, 	0, 0,
							0, 	0, 0,
							&DataCnt, CurrBuff, TimeVal);	
	//SuppressionReset_LinkFail
   	AlmReportDataMakeFunc(ChangeAlarm->SuppressionReset_LinkFail, CurAlarm->SuppressionReset_LinkFail, Aid_SuppressionReset_LinkFail, 12, 
							_USE, _UNUSE, _UNUSE,
							LOC_REMOTE, LOC_SERVICE_MDL, hinibble(LOC_2ND_RMT_MDL_RCU), lonibble(LOC_2ND_RMT_MDL_RCU), 
							0, 	0, 0,
							0, 	0, 0,
							&DataCnt, CurrBuff, TimeVal);	
	//AutoReset_DigitalBoard
   	AlmReportDataMakeFunc(ChangeAlarm->AutoReset_DigitalBoard, CurAlarm->AutoReset_DigitalBoard, Aid_AutoReset_DigitalBoard, 12, 
							_USE, _UNUSE, _UNUSE,
							LOC_REMOTE, LOC_SERVICE_MDL, hinibble(LOC_2ND_RMT_MDL_RCU), lonibble(LOC_2ND_RMT_MDL_RCU), 
							0, 	0, 0,
							0, 	0, 0,
							&DataCnt, CurrBuff, TimeVal);
	//AutoReset_PDAlarm
   	AlmReportDataMakeFunc(ChangeAlarm->AutoReset_PDAlarm, CurAlarm->AutoReset_PDAlarm, Aid_AutoReset_PDAlarm, 12, 
							_USE, _UNUSE, _UNUSE,
							LOC_REMOTE, LOC_SERVICE_MDL, hinibble(LOC_2ND_RMT_MDL_RCU), lonibble(LOC_2ND_RMT_MDL_RCU), 
							0, 	0, 0,
							0, 	0, 0,
							&DataCnt, CurrBuff, TimeVal);
	//AutoReset_LinkFail
   	AlmReportDataMakeFunc(ChangeAlarm->AutoReset_LinkFail, CurAlarm->AutoReset_LinkFail, Aid_AutoReset_LinkFail, 12, 
							_USE, _UNUSE, _UNUSE,
							LOC_REMOTE, LOC_SERVICE_MDL, hinibble(LOC_2ND_RMT_MDL_RCU), lonibble(LOC_2ND_RMT_MDL_RCU), 
							0, 	0, 0,
							0, 	0, 0,
							&DataCnt, CurrBuff, TimeVal);
	//RvsSpurious
   	AlmReportDataMakeFunc(ChangeAlarm->RvsSpurious, CurAlarm->RvsSpurious, Aid_RvsSpurious, 12, 
							_USE, _UNUSE, _UNUSE,
							LOC_REMOTE, LOC_SERVICE_MDL, hinibble(LOC_2ND_RMT_MDL_RCU), lonibble(LOC_2ND_RMT_MDL_RCU), 
							0, 	0, 0,
							0, 	0, 0,
							&DataCnt, CurrBuff, TimeVal);	
	/////////////////////////////////////////////////////////////////
	// 31
	//IntSpurious
   	AlmReportDataMakeFunc(ChangeAlarm->IntSpurious, CurAlarm->IntSpurious, Aid_IntSpurious, 17, 
							_USE, _USE, _UNUSE,
							LOC_REMOTE, LOC_SERVICE_MDL, hinibble(LOC_2ND_RMT_MDL_RCU), lonibble(LOC_2ND_RMT_MDL_RCU),  
							Aid_IntSpuriousPath, 	2, (INT8U *)&g_IRoSts->IntSpuriousPath,
							0, 	0, 0,
							&DataCnt, CurrBuff, TimeVal);	
	//AirSpurious
   	AlmReportDataMakeFunc(ChangeAlarm->AirSpurious, CurAlarm->AirSpurious, Aid_AirSpurious, 17, 
							_USE, _USE, _UNUSE,
							LOC_REMOTE, LOC_SERVICE_MDL, hinibble(LOC_2ND_RMT_MDL_RCU), lonibble(LOC_2ND_RMT_MDL_RCU),  
							Aid_AirSpuriousPath, 	2, (INT8U *)&g_IRoSts->AirSpuriousPath,
							0, 	0, 0,
							&DataCnt, CurrBuff, TimeVal);	
							
	//TypeMissmatch		//2017-04-24 TypeMissmatch
   	AlmReportDataMakeFunc(ChangeAlarm->TypeMissmatch, CurAlarm->TypeMissmatch, Aid_TypeMissmatch, 16, 
							_USE, _USE, _UNUSE,
							LOC_REMOTE, LOC_SERVICE_MDL, hinibble(LOC_2ND_RMT_MDL_RCU), lonibble(LOC_2ND_RMT_MDL_RCU), 
							Aid_TypeMissmatch, 			1, (INT8U *)&g_IRoSts->TypeMissmatch.Data,	
							0, 	0, 0,
							&DataCnt, CurrBuff, TimeVal);	

	//2018-05-29 2018 PNCR		//2018-04-18 Rvs Spurios Suppersion
	//SuppressionReset_RvsSpurious
   	AlmReportDataMakeFunc(ChangeAlarm->SuppressionReset_RvsSpurious, CurAlarm->SuppressionReset_RvsSpurious, Aid_SuppressionReset_RvsSpurious, 17, 
							_USE, _UNUSE, _USE,
							LOC_REMOTE, LOC_SERVICE_MDL, hinibble(LOC_2ND_RMT_MDL_RCU), lonibble(LOC_2ND_RMT_MDL_RCU),  
							0, 	0, 0,				
							Aid_RvsSpuriousPayloadUse, 	2, (INT8U *)&g_IRoSts->RvsSpuriousPayloadUse,
							&DataCnt, CurrBuff, TimeVal);		

	//2019-09-24 AMP,Mimo Standby mode
	//Aid_AmpStandbyModeEmergencyClearOnOff		
   	AlmReportDataMakeFunc(ChangeAlarm->AmpStandbyModeEmergencyClearOnOff, CurAlarm->AmpStandbyModeEmergencyClearOnOff, Aid_AmpStandbyModeEmergencyClearOnOff, 17, 
							_USE, _USE, _UNUSE,
							LOC_REMOTE, LOC_SERVICE_MDL, hinibble(LOC_2ND_RMT_MDL_RCU), lonibble(LOC_2ND_RMT_MDL_RCU), 
							Aid_AmpStandbyModeEmergencyClearOnOff, 2, (INT8U *)&g_IRoSts->AmpStandbyModePath.Data[0],	
							0, 	0, 0,
							&DataCnt, CurrBuff, TimeVal);	


	//Time Info
	for ( i = 0; i < 9; i++)
	{
		CurrBuff[DataCnt++] = TimeVal[i];
	}


	DnrAlarmBuffCnt[AlmType][BuffPos] = DataCnt;

	nRet  = DataCnt;

	return nRet;
}


INT8U Pd_Dig_Alm_Check(void)
{
	INT8U Ret = NORMAL;
	if ((g_SysSts->SDSts.SdStep_DigBD == _ShutDown) ||
	    (g_SysSts->SDSts.SdStep_PD    == _ShutDown) ||		//2016-05-30	PD, Dig Alm시 하한 알람 Mask
		(g_IRoSts->IRoAlm.PD0Fail == ALARM) ||		//2016-07-01
		(g_IRoSts->IRoAlm.DigtalBDFail == ALARM) )	//2016-07-01
	{
		Ret = ALARM;
	}

	return Ret;
}
//

//2016-06-27
INT8U Ref_Sig_10MHz_Alm_Check(void)
{
	INT8U RefSignal_10MHz = NORMAL;
	INT8U NullData[4];
	INT8U TopNodeType;

	TopNodeRptCheck(NullData, &TopNodeType);

		 if (TopNodeType == NP_ADDON_QEMHS_RCU) RefSignal_10MHz = g_QEiMHSBroadSts->QEiMHSAlm.RefSignal_10MHz;	
	else if (TopNodeType != NP_ADDON_QMHS_RCU)  RefSignal_10MHz = g_QiMHSBroadSts->QiMHSAlm.RefSignal_10MHz;

	return RefSignal_10MHz;
}
////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////



////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////
// DPD Alarm 
////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////
#define DPD_ALARM_TIME 				150			// 1sec * 150 = 2Min 30Sec

#define DPD_3MIN_TIME 				210			// 1sec * 210 = 3 Min 30 Sec

#define DPD_1MIN_TIME 				60			// 1sec * 60 = 1 Min 

//#define DPD_30SEC_TIME 				30			// 1sec * 30 = 30 Sec 

#define DPD_10SEC_TIME 				10			// 1sec * 10 = 10 Sec 

#define DPD_1HOUR_TIME 				(3600 - DPD_ALARM_TIME - DPD_10SEC_TIME)		// 1sec * 3600 = 1 Hour 

#define DPD_FB_PWR_LOW_VAL			0x21    // 33
#define DPD_FB_PWR_LOW_VAL2			0x20	// 32
#define DPD_ERROR_VAL0				0		// ZERO
#define DPD_ERROR_VAL1				1		// INVALID_COMMAND
#define DPD_ERROR_VAL2				2		// SUCCESSFUL
#define DPD_ERROR_VAL255			255		// OVERDRIVE_DETECTED
#define DPD_ERR_PWR_VAL				(-240)	//2014-07-22
#define DPD_FB_PWR_VAL				(-150)	//	2016-11-23	(-200)	//2014-07-22
#define DPD_PWR_GAP					60
#define DPD_PWR_NOMAL_GAP			40

void DpdAlarmCheck(void)
{
	INT8U i = 0;
	INT8U PauEndInx = 0;
	if (!TimeOverCheck(TimerDpdAlarmCheck)) return;
	TimerRegist(TimerDpdAlarmCheck, Time1Sec);


	if (GetiRoRcuType() == __MiBOS_IRO_MIMO) PauEndInx = PAU_LTE26_M_INX;
	else 									 PauEndInx = PAU_LTE26_S_INX;

	for ( i = 0; i <= PauEndInx; i++)	
	{
		DpdFbAlarmCheck(i, &g_SysSts->AmpSts.DpdFbAlarmStep[i]);
		DpdErrorAlarmCheck(i, &g_SysSts->AmpSts.DpdErrAlarmStep[i]);
		DpdAlarm_Casue(i);
	}


}

void DpdReset(INT8U AmpIndex)
{
	switch(AmpIndex)
	{
		case PAU_WLTE21_S_INX:
			g_OduCtrl[DTU_SISO].DPDReset_Lte21_S = SET;
			g_OduCtrl[DTU_SISO].Flag.DPDReset_Lte21_S = SET;
		break;
		case PAU_2G_LTE08_S_INX:
			g_OduCtrl[DTU_SISO].DPDReset_Lte08_S = SET;
			g_OduCtrl[DTU_SISO].Flag.DPDReset_Lte08_S = SET;
		break;
		case PAU_LTE18_S_INX:
			g_OduCtrl[DTU_SISO].DPDReset_Lte18_S = SET;
			g_OduCtrl[DTU_SISO].Flag.DPDReset_Lte18_S = SET;
		break;
		case PAU_LTE26_S_INX:
			g_OduCtrl[DTU_SISO].DPDReset_Lte26_S = SET;
			g_OduCtrl[DTU_SISO].Flag.DPDReset_Lte26_S = SET;
		break;
		
		case PAU_WLTE21_M_INX:
			g_OduCtrl[DTU_MIMO].DPDReset_Lte21_M = SET;
			g_OduCtrl[DTU_MIMO].Flag.DPDReset_Lte21_M = SET;
		break;
		case PAU_LTE08_M_INX:
			g_OduCtrl[DTU_MIMO].DPDReset_Lte08_M = SET;
			g_OduCtrl[DTU_MIMO].Flag.DPDReset_Lte08_M = SET;
		break;
		case PAU_LTE18_M_INX:
			g_OduCtrl[DTU_MIMO].DPDReset_Lte18_M = SET;
			g_OduCtrl[DTU_MIMO].Flag.DPDReset_Lte18_M = SET;
		break;
		case PAU_LTE26_M_INX:
			g_OduCtrl[DTU_MIMO].DPDReset_Lte26_M = SET;
			g_OduCtrl[DTU_MIMO].Flag.DPDReset_Lte26_M = SET;
		break;
		
	}
}

void DpdFbAlarmSet(INT8U AmpIndex, INT8U AlarmData)
{
	g_SysSts->AmpSts.DpdFbAlarm[AmpIndex] = AlarmData;

	if (DebugCheckFunc(DEBUG_3TH_DPD_ALARM_CHECK, DEBUG_2ND_TX_ENABLE))
	{
		fw_dbgf( D_PRO_CK, VT_MAGENTA "Amp Index[%d] AlarmData[%d] \n" VT_END, AmpIndex, AlarmData);
	}				
}

void DpdErrAlarmSet(INT8U AmpIndex, INT8U AlarmData)
{
	g_SysSts->AmpSts.DpdErrAlarm[AmpIndex] = AlarmData;

	if (DebugCheckFunc(DEBUG_3TH_DPD_ALARM_CHECK, DEBUG_2ND_TX_ENABLE))
	{
		fw_dbgf( D_PRO_CK, VT_MAGENTA "Amp Index[%d] AlarmData[%d] \n" VT_END, AmpIndex, AlarmData);
	}				
}

void DpdAlarm_Casue(INT8U AmpIndex)
{
	INT8U AlarmVal = NORMAL;
	INT8U DpdMdlAlmReason = 0;
	if (DebugCheckFunc(DEBUG_3TH_DPD_ALARM_CHECK, DEBUG_2ND_TX_ENABLE))
	{
		fw_dbgf( D_PRO_CK, VT_MAGENTA "Amp Index[%d] DpdFbAlarm[%d] DpdErrAlarm[%d]\n" VT_END, AmpIndex, g_SysSts->AmpSts.DpdFbAlarm[AmpIndex], g_SysSts->AmpSts.DpdErrAlarm[AmpIndex]);
	}	

	switch(AmpIndex)
	{
		case PAU_WLTE21_S_INX:
			AlarmVal 		= g_IRoSts->IRoAlm.DpdMdlAlm_WLte21_S;
			DpdMdlAlmReason = g_IRoSts->DpdMdlAlmReason_WLte21_S;
		break;
		case PAU_2G_LTE08_S_INX:
			AlarmVal 		= g_IRoSts->IRoAlm.DpdMdlAlm_2G_Lte08_S;
			DpdMdlAlmReason = g_IRoSts->DpdMdlAlmReason_2G_Lte08_S;
		break;
		case PAU_LTE18_S_INX:
			AlarmVal 		= g_IRoSts->IRoAlm.DpdMdlAlm_Lte18_S;
			DpdMdlAlmReason = g_IRoSts->DpdMdlAlmReason_Lte18_S;
		break;
		case PAU_LTE26_S_INX:
			AlarmVal 		= g_IRoSts->IRoAlm.DpdMdlAlm_Lte26_S;	
			DpdMdlAlmReason = g_IRoSts->DpdMdlAlmReason_Lte26_S;
		break;
		case PAU_WLTE21_M_INX:
			AlarmVal 		= g_IRoSts->IRoAlm.DpdMdlAlm_WLte21_M;
			DpdMdlAlmReason = g_IRoSts->DpdMdlAlmReason_WLte21_M;
		break;
		case PAU_LTE08_M_INX:
			AlarmVal 		= g_IRoSts->IRoAlm.DpdMdlAlm_Lte08_M;
			DpdMdlAlmReason = g_IRoSts->DpdMdlAlmReason_Lte08_M;
		break;
		case PAU_LTE18_M_INX:
			AlarmVal 		= g_IRoSts->IRoAlm.DpdMdlAlm_Lte18_M;
			DpdMdlAlmReason = g_IRoSts->DpdMdlAlmReason_Lte18_M;
		break;
		case PAU_LTE26_M_INX:
			AlarmVal 		= g_IRoSts->IRoAlm.DpdMdlAlm_Lte26_M;
			DpdMdlAlmReason = g_IRoSts->DpdMdlAlmReason_Lte26_M;
		break;		
		default:
			return;
		break;
	}

	if ((g_SysSts->AmpSts.DpdFbAlarm[AmpIndex] == NORMAL) && (g_SysSts->AmpSts.DpdErrAlarm[AmpIndex] == NORMAL))
	{
		AlarmVal = NORMAL;
	}
	else
	{

		if (AlarmVal == NORMAL)
		{
			if (g_SysSts->AmpSts.DpdFbAlarm[AmpIndex] == ALARM)
			{
				DpdMdlAlmReason = DPD_FEEDBACK_ALM;
				AlarmVal = ALARM;
			}
			else if (g_SysSts->AmpSts.DpdErrAlarm[AmpIndex] == ALARM)
			{
				DpdMdlAlmReason = DPD_ERROR_ALM;
				AlarmVal = ALARM;
			}
		}
	}

	switch(AmpIndex)
	{
		case PAU_WLTE21_S_INX:
			g_IRoSts->IRoAlm.DpdMdlAlm_WLte21_S = AlarmVal;
			g_IRoSts->DpdMdlAlmReason_WLte21_S	= DpdMdlAlmReason;
		break;
		case PAU_2G_LTE08_S_INX:
			g_IRoSts->IRoAlm.DpdMdlAlm_2G_Lte08_S = AlarmVal;
			g_IRoSts->DpdMdlAlmReason_2G_Lte08_S  = DpdMdlAlmReason;
		break;
		case PAU_LTE18_S_INX:
			g_IRoSts->IRoAlm.DpdMdlAlm_Lte18_S 	= AlarmVal;
			g_IRoSts->DpdMdlAlmReason_Lte18_S	= DpdMdlAlmReason;
		break;
		case PAU_LTE26_S_INX:
			g_IRoSts->IRoAlm.DpdMdlAlm_Lte26_S 	= AlarmVal;	
			g_IRoSts->DpdMdlAlmReason_Lte26_S	= DpdMdlAlmReason;
		break;
		case PAU_WLTE21_M_INX:
			g_IRoSts->IRoAlm.DpdMdlAlm_WLte21_M = AlarmVal;
			g_IRoSts->DpdMdlAlmReason_WLte21_M	= DpdMdlAlmReason;
		break;
		case PAU_LTE08_M_INX:
			g_IRoSts->IRoAlm.DpdMdlAlm_Lte08_M 	= AlarmVal;
			g_IRoSts->DpdMdlAlmReason_Lte08_M	= DpdMdlAlmReason;
		break;
		case PAU_LTE18_M_INX:
			g_IRoSts->IRoAlm.DpdMdlAlm_Lte18_M 	= AlarmVal;
			g_IRoSts->DpdMdlAlmReason_Lte18_M	= DpdMdlAlmReason;
		break;
		case PAU_LTE26_M_INX:
			g_IRoSts->IRoAlm.DpdMdlAlm_Lte26_M 	= AlarmVal;
			g_IRoSts->DpdMdlAlmReason_Lte26_M	= DpdMdlAlmReason;
		break;		
	}
}

void DpdFbBufferClear(INT8U AmpIndex, INT8U AttPairOnCtrlFlag)
{
	g_SysSts->AmpSts.DpdFbAlarmCnt[AmpIndex] = 0;
	g_SysSts->AmpSts.DpdFbNormalCnt[AmpIndex] = 0;//(DPD_ALARM_TIME + 10);
	g_SysSts->AmpSts.DpdFb1HourCnt[AmpIndex] = 0;

	g_SysSts->AmpSts.DpdFbFirstAlmCheckFlag[AmpIndex] = TRUE;

	if (AttPairOnCtrlFlag == TRUE)
	{
		g_PauCtrl[AmpIndex].Amp_TRxPath.AttnPariOnOff 	   = ENABLE;
		g_PauCtrl[AmpIndex].Amp_TRxPath.Flag.AttnPariOnOff = SET;
	}
}


void DpdErrBufferClear(INT8U AmpIndex)
{
	g_SysSts->AmpSts.DpdErrAlarmCnt[AmpIndex] = 0;
	g_SysSts->AmpSts.DpdErrNormalCnt[AmpIndex] = 0;//(DPD_ALARM_TIME + 10);
	g_SysSts->AmpSts.DpdErr1HourCnt[AmpIndex] = 0;

	g_SysSts->AmpSts.DpdErrFirstAlmCheckFlag[AmpIndex] = TRUE;
}


	//2014-07-22 

void DpdFbAlarmCheck(INT8U AmpIndex, INT8U *Step)
{

	//INT8U  i = 0;
	INT8U  AmpEnable = DISABLE;
	INT8U  DpdStatus = 0x00;
	INT16S DpdPwr    = 0;
	INT8U  AmpAttn   = 0x00;
	INT8U  AttnPairOnOff = DISABLE;
	INT8U  FbOffsetAttn = 0x00;
	INT16S FeedBackPwr = 0;
	INT16S PwrGap = 0;

	switch(AmpIndex)
	{
		case PAU_WLTE21_S_INX:
			if (g_SysSts->AmpSts.PauRealAmpOnOff[PAU_WLTE21_S_INX] == ENABLE) 	AmpEnable = ENABLE;
			else 														 		AmpEnable = DISABLE;

			DpdStatus = g_IRoSts->DPDStatus_Lte21_S;
			DpdPwr  = ((INT16S)g_IRoSts->FwdDigPwr_DPD.WLte21_S[0] * 10) + (INT16S)g_IRoSts->FwdDigPwr_DPD.WLte21_S[1];
			FeedBackPwr = ((INT16S)g_IRoSts->DigFeedBackPwr.WLte21_S[0] * 10) + (INT16S)g_IRoSts->DigFeedBackPwr.WLte21_S[1];//(g_IRoSts->DigFeedBackPwr_Lte21_S[0] << 8) | g_IRoSts->DigFeedBackPwr_Lte21_S[1];

			AmpAttn = g_IRoSts->FwdOutAttn_WLte21_S;
			AttnPairOnOff = g_IRoSts->AmpAttPairOnOff.WLte21_S;
			FbOffsetAttn  = g_IRoSts->AmpFeedBackAttOffset.WLte21_S;
		break;
		case PAU_2G_LTE08_S_INX:
			if (g_SysSts->AmpSts.PauRealAmpOnOff[PAU_2G_LTE08_S_INX] == ENABLE) AmpEnable = ENABLE;
			else 														 		AmpEnable = DISABLE;

			DpdStatus = g_IRoSts->DPDStatus_Lte08_S;
			DpdPwr = (INT16S)(g_IRoSts->FwdDigPwr_DPD._2G_Lte08_S[0] * 10) + (INT16S)g_IRoSts->FwdDigPwr_DPD._2G_Lte08_S[1];
			FeedBackPwr = ((INT16S)g_IRoSts->DigFeedBackPwr._2G_Lte08_S[0] * 10) + (INT16S)g_IRoSts->DigFeedBackPwr._2G_Lte08_S[1];//(g_IRoSts->DigFeedBackPwr_Lte08_S[0] << 8) | g_IRoSts->DigFeedBackPwr_Lte08_S[1];

			AmpAttn = g_IRoSts->FwdOutAttn_2G_Lte08_S;
			AttnPairOnOff = g_IRoSts->AmpAttPairOnOff._2G_Lte08_S;
			FbOffsetAttn  = g_IRoSts->AmpFeedBackAttOffset._2G_Lte08_S;
		break;
		case PAU_LTE18_S_INX:
			if (g_SysSts->AmpSts.PauRealAmpOnOff[PAU_LTE18_S_INX] == ENABLE) 	AmpEnable = ENABLE;
			else 														 		AmpEnable = DISABLE;

			DpdStatus = g_IRoSts->DPDStatus_Lte18_S;
			DpdPwr = (INT16S)(g_IRoSts->FwdDigPwr_DPD.Lte18_S[0] * 10) + (INT16S)g_IRoSts->FwdDigPwr_DPD.Lte18_S[1];
			FeedBackPwr = ((INT16S)g_IRoSts->DigFeedBackPwr.Lte18_S[0] * 10) + (INT16S)g_IRoSts->DigFeedBackPwr.Lte18_S[1];//(g_IRoSts->DigFeedBackPwr_Lte18_S[0] << 8) | g_IRoSts->DigFeedBackPwr_Lte18_S[1];

			AmpAttn = g_IRoSts->FwdOutAttn_Lte18_S;
			AttnPairOnOff = g_IRoSts->AmpAttPairOnOff.Lte18_S;
			FbOffsetAttn  = g_IRoSts->AmpFeedBackAttOffset.Lte18_S;
		break;		
		case PAU_LTE26_S_INX:
			if (g_SysSts->AmpSts.PauRealAmpOnOff[PAU_LTE26_S_INX] == ENABLE) 	AmpEnable = ENABLE;
			else 														 		AmpEnable = DISABLE;

			DpdStatus = g_IRoSts->DPDStatus_Lte26_S;
			DpdPwr =((INT16S)g_IRoSts->FwdDigPwr_DPD.Lte26_20M_10M_S[0] * 10) + (INT16S)g_IRoSts->FwdDigPwr_DPD.Lte26_20M_10M_S[1];
			FeedBackPwr = ((INT16S)g_IRoSts->DigFeedBackPwr.Lte26_20M_10M_S[0] * 10) + (INT16S)g_IRoSts->DigFeedBackPwr.Lte26_20M_10M_S[1];//(g_IRoSts->DigFeedBackPwr_Lte26_S[0] << 8) | g_IRoSts->DigFeedBackPwr_Lte26_S[1];

			AmpAttn = g_IRoSts->FwdOutAttn_Lte26_20M_10M_S;
			AttnPairOnOff = g_IRoSts->AmpAttPairOnOff.Lte26_20M_10M_S;
			FbOffsetAttn  = g_IRoSts->AmpFeedBackAttOffset.Lte26_20M_10M_S;
		break;

		case PAU_WLTE21_M_INX:
			if (g_SysSts->AmpSts.PauRealAmpOnOff[PAU_WLTE21_M_INX] == ENABLE) 	AmpEnable = ENABLE;
			else 														 		AmpEnable = DISABLE;

			DpdStatus = g_IRoSts->DPDStatus_Lte21_M;
			DpdPwr = (INT16S)(g_IRoSts->FwdDigPwr_DPD.WLte21_M[0] * 10) + (INT16S)g_IRoSts->FwdDigPwr_DPD.WLte21_M[1];
			FeedBackPwr = ((INT16S)g_IRoSts->DigFeedBackPwr.WLte21_M[0] * 10) + (INT16S)g_IRoSts->DigFeedBackPwr.WLte21_M[1];//(g_IRoSts->DigFeedBackPwr_Lte21_M[0] << 8) | g_IRoSts->DigFeedBackPwr_Lte21_M[1];

			AmpAttn = g_IRoSts->FwdOutAttn_WLte21_M;
			AttnPairOnOff = g_IRoSts->AmpAttPairOnOff.WLte21_M;
			FbOffsetAttn  = g_IRoSts->AmpFeedBackAttOffset.WLte21_M;
		break;
		
		case PAU_LTE08_M_INX:
			if (g_SysSts->AmpSts.PauRealAmpOnOff[PAU_LTE08_M_INX] == ENABLE) 	AmpEnable = ENABLE;
			else 														 		AmpEnable = DISABLE;

			DpdStatus = g_IRoSts->DPDStatus_Lte08_M;
			DpdPwr = (INT16S)(g_IRoSts->FwdDigPwr_DPD.Lte08_M[0] * 10) + (INT16S)g_IRoSts->FwdDigPwr_DPD.Lte08_M[1];
			FeedBackPwr = ((INT16S)g_IRoSts->DigFeedBackPwr.Lte08_M[0] * 10) + (INT16S)g_IRoSts->DigFeedBackPwr.Lte08_M[1];//(g_IRoSts->DigFeedBackPwr_Lte08_M[0] << 8) | g_IRoSts->DigFeedBackPwr_Lte08_M[1];

			AmpAttn = g_IRoSts->FwdOutAttn_Lte08_M;
			AttnPairOnOff = g_IRoSts->AmpAttPairOnOff.Lte08_M;
			FbOffsetAttn  = g_IRoSts->AmpFeedBackAttOffset.Lte08_M;
		break;
		case PAU_LTE18_M_INX:
			if (g_SysSts->AmpSts.PauRealAmpOnOff[PAU_LTE18_M_INX] == ENABLE) 	AmpEnable = ENABLE;
			else 														 		AmpEnable = DISABLE;

			DpdStatus = g_IRoSts->DPDStatus_Lte18_M;
			DpdPwr = (INT16S)(g_IRoSts->FwdDigPwr_DPD.Lte18_M[0] * 10) + (INT16S)g_IRoSts->FwdDigPwr_DPD.Lte18_M[1];
			FeedBackPwr = ((INT16S)g_IRoSts->DigFeedBackPwr.Lte18_M[0] * 10) + (INT16S)g_IRoSts->DigFeedBackPwr.Lte18_M[1];//(g_IRoSts->DigFeedBackPwr_Lte18_M[0] << 8) | g_IRoSts->DigFeedBackPwr_Lte18_M[1];

			AmpAttn = g_IRoSts->FwdOutAttn_Lte18_M;
			AttnPairOnOff = g_IRoSts->AmpAttPairOnOff.Lte18_M;
			FbOffsetAttn  = g_IRoSts->AmpFeedBackAttOffset.Lte18_M;
		break;		
		case PAU_LTE26_M_INX:
			if (g_SysSts->AmpSts.PauRealAmpOnOff[PAU_LTE26_M_INX] == ENABLE) 	AmpEnable = ENABLE;
			else 														 		AmpEnable = DISABLE;

			DpdStatus = g_IRoSts->DPDStatus_Lte26_M;
			DpdPwr =((INT16S)g_IRoSts->FwdDigPwr_DPD.Lte26_20M_10M_M[0] * 10) + (INT16S)g_IRoSts->FwdDigPwr_DPD.Lte26_20M_10M_M[1];
			FeedBackPwr = ((INT16S)g_IRoSts->DigFeedBackPwr.Lte26_20M_10M_M[0] * 10) + (INT16S)g_IRoSts->DigFeedBackPwr.Lte26_20M_10M_M[1];//(g_IRoSts->DigFeedBackPwr_Lte26_M[0] << 8) | g_IRoSts->DigFeedBackPwr_Lte26_M[1];

			AmpAttn = g_IRoSts->FwdOutAttn_Lte26_20M_10M_M;
			AttnPairOnOff = g_IRoSts->AmpAttPairOnOff.Lte26_20M_10M_M;
			FbOffsetAttn  = g_IRoSts->AmpFeedBackAttOffset.Lte26_20M_10M_M;
		break;
		
		default:
			return;	//2016-05-24
		break;

	}		

	PwrGap = DpdPwr - FeedBackPwr;


	if (DebugCheckFunc(DEBUG_3TH_DPD_ALARM_CHECK, DEBUG_2ND_TX_ENABLE))
	{
		fw_dbgf( D_PRO_CK, VT_YELLOW "Amp Index[%d], AmpEnable[%d], DpdStatus[%d], DpdPwr[%d], FeedBackPwr[%d], PwrGap[%d], AmpUseFlagReturnFunc[%d], AmpAttn[%d], AttnPairOnOff[%d], FbOffsetAttn[%d]\n" VT_END, 
							AmpIndex, AmpEnable, DpdStatus, (INT16S)DpdPwr, (INT16S)FeedBackPwr, (INT16S)PwrGap, AmpUseFlagReturnFunc(AmpIndex), AmpAttn, AttnPairOnOff, FbOffsetAttn);
	}

	//Step Check.

	if (AmpUseFlagReturnFunc(AmpIndex) != SET)
	{
		DpdFbBufferClear(AmpIndex, FALSE);
		*Step = DPD_INIT_CHECK;		

		if (DebugCheckFunc(DEBUG_3TH_DPD_ALARM_CHECK, DEBUG_2ND_TX_ENABLE))
		{
			fw_dbgf( D_PRO_CK, VT_YELLOW "Amp Index[%d], AmpEnable[%d], AmpUseFlagReturnFunc[%d] UNUSE\n" VT_END, AmpIndex, AmpEnable, AmpUseFlagReturnFunc(AmpIndex));
		}
		
		return;
	}	

	
	switch(*Step)
	{
		case DPD_INIT_CHECK:
			if ((AmpEnable == ENABLE) && (DpdStatus == DPD_FB_PWR_LOW_VAL))
			{
				if( (DpdPwr >= DPD_FB_PWR_VAL) || ((DpdPwr < DPD_FB_PWR_VAL) && (PwrGap > DPD_PWR_GAP)) )		//6dB
				{
					//Alarm Check
					DpdFbBufferClear(AmpIndex, FALSE);
					*Step = DPD_2MIN_CHECK;
				}
				else if ((DpdPwr < DPD_FB_PWR_VAL) && (PwrGap < DPD_PWR_NOMAL_GAP))		//Normal
				{
					//Normal Check
					if (g_SysSts->AmpSts.DpdFbNormalCnt[AmpIndex]++ > DPD_1MIN_TIME) 
					{	
						g_SysSts->AmpSts.DpdFbNormalCnt[AmpIndex] = (DPD_1MIN_TIME + 10);
						g_SysSts->AmpSts.DpdFbAlarmCnt[AmpIndex] = 0;

						DpdFbAlarmSet(AmpIndex, NORMAL);
						
						if (DebugCheckFunc(DEBUG_3TH_DPD_ALARM_CHECK, DEBUG_2ND_TX_ENABLE))
						{
							fw_dbgf( D_PRO_CK, VT_YELLOW "DPD_INIT_CHECK : Amp Index[%d] Normal 1\n" VT_END, AmpIndex);
						}						
					}
					g_SysSts->AmpSts.DpdFbAlarmCnt[AmpIndex] = 0;	
				}	
				else
				{
					DpdFbBufferClear(AmpIndex, FALSE);
				}				
			}
			else if (((DpdStatus != DPD_FB_PWR_LOW_VAL) && (DpdStatus != DPD_FB_PWR_LOW_VAL2)) || ((DpdPwr < DPD_FB_PWR_VAL) && (PwrGap < DPD_PWR_NOMAL_GAP)))
			{
				//Normal Check
				if (g_SysSts->AmpSts.DpdFbNormalCnt[AmpIndex]++ > DPD_1MIN_TIME) 
				{	
					g_SysSts->AmpSts.DpdFbNormalCnt[AmpIndex] = (DPD_1MIN_TIME + 10);
					g_SysSts->AmpSts.DpdFbAlarmCnt[AmpIndex] = 0;

					DpdFbAlarmSet(AmpIndex, NORMAL);
					
					if (DebugCheckFunc(DEBUG_3TH_DPD_ALARM_CHECK, DEBUG_2ND_TX_ENABLE))
					{
						fw_dbgf( D_PRO_CK, VT_YELLOW "DPD_INIT_CHECK : Amp Index[%d] Normal 2\n" VT_END, AmpIndex);
					}						
				}
			}	
			else
			{
				DpdFbBufferClear(AmpIndex, FALSE);
			}
			
			if (DebugCheckFunc(DEBUG_3TH_DPD_ALARM_CHECK, DEBUG_2ND_TX_ENABLE))
			{
				fw_dbgf( D_PRO_CK, VT_YELLOW "DPD_INIT_CHECK : Amp Index[%d] DpdFbNormalCnt[%d]/ Next Step[%d]\n" VT_END, AmpIndex, g_SysSts->AmpSts.DpdFbNormalCnt[AmpIndex], *Step);
			}			
		break;

		case DPD_2MIN_CHECK:
			if ((AmpEnable == ENABLE) && (DpdStatus == DPD_FB_PWR_LOW_VAL))
			{
				if( (DpdPwr >= DPD_FB_PWR_VAL) || ((DpdPwr < DPD_FB_PWR_VAL) && (PwrGap > DPD_PWR_GAP)) )		//6dB
				{
					if (g_SysSts->AmpSts.DpdFbAlarmCnt[AmpIndex]++ > DPD_ALARM_TIME) 
					{	
						g_SysSts->AmpSts.DpdFbAlarmCnt[AmpIndex] = (DPD_ALARM_TIME + 10);
						g_SysSts->AmpSts.DpdFbNormalCnt[AmpIndex] = 0;
						*Step = DPD_ATT_PAIR_OFF_CTRL;
					}					
				}
				else 
				{
					DpdFbBufferClear(AmpIndex, FALSE);
					*Step = DPD_INIT_CHECK;
				}				
			}
			else 
			{
				DpdFbBufferClear(AmpIndex, FALSE);
				*Step = DPD_INIT_CHECK;
			}
			
			if (DebugCheckFunc(DEBUG_3TH_DPD_ALARM_CHECK, DEBUG_2ND_TX_ENABLE))
			{
				fw_dbgf( D_PRO_CK, VT_YELLOW "DPD_2MIN_CHECK : Amp Index[%d] DpdAlarmCnt[%d]/ Next Step[%d]\n" VT_END, AmpIndex, g_SysSts->AmpSts.DpdFbAlarmCnt[AmpIndex], *Step);
			}			
		break;

		case DPD_ATT_PAIR_OFF_CTRL:
			// ( (DpdStatus == DPD_FB_PWR_LOW_VAL) && (DpdPwr >= (DPD_PWR_VAL)))  
			{
				g_PauCtrl[AmpIndex].Amp_TRxPath.AttnPariOnOff 	   = DISABLE;
				g_PauCtrl[AmpIndex].Amp_TRxPath.Flag.AttnPariOnOff = SET;
				
				*Step = DPD_FB_ATT_CTRL;
			}
/*
			else 
			{
				DpdFbBufferClear(AmpIndex, FALSE);
				*Step = DPD_INIT_CHECK;
			}
*/
			
			if (DebugCheckFunc(DEBUG_3TH_DPD_ALARM_CHECK, DEBUG_2ND_TX_ENABLE))
			{
				fw_dbgf( D_PRO_CK, VT_YELLOW "DPD_ATT_PAIR_OFF_CTRL : Amp Index[%d] AttnPariOnOff[%d]/ Next Step[%d]\n" VT_END, AmpIndex, g_PauCtrl[AmpIndex].Amp_TRxPath.AttnPariOnOff, *Step);
			}			
		break;

		case DPD_FB_ATT_CTRL:
			// ( (DpdStatus == DPD_FB_PWR_LOW_VAL) && (DpdPwr >= (DPD_PWR_VAL)))  
			{
				if (AmpAttn < (25*2)) 	g_PauCtrl[AmpIndex].Amp_TRxPath.Fb0Attn = (25*2) - AmpAttn;
				else 					g_PauCtrl[AmpIndex].Amp_TRxPath.Fb0Attn = 0;
				g_PauCtrl[AmpIndex].Amp_TRxPath.Flag.Fb0Attn = SET;
				
				*Step = DPD_ATT_PAIR_ON_CTRL;//DPD_FB_OFFSETATT_CTRL;
			}
/*
			else 
			{
				DpdFbBufferClear(AmpIndex, TRUE);
				*Step = DPD_INIT_CHECK;
			}
*/
			
			if (DebugCheckFunc(DEBUG_3TH_DPD_ALARM_CHECK, DEBUG_2ND_TX_ENABLE))
			{
				fw_dbgf( D_PRO_CK, VT_YELLOW "DPD_FB_ATT_CTRL : Amp Index[%d] FbAttn[%d]/ Next Step[%d]\n" VT_END, AmpIndex, g_PauCtrl[AmpIndex].Amp_TRxPath.Fb0Attn, *Step);
			}			
		break;


		case DPD_ATT_PAIR_ON_CTRL:
			// ((DpdStatus == DPD_FB_PWR_LOW_VAL) && (DpdPwr >= (DPD_PWR_VAL)))  
			{
				g_PauCtrl[AmpIndex].Amp_TRxPath.AttnPariOnOff 	   = ENABLE;
				g_PauCtrl[AmpIndex].Amp_TRxPath.Flag.AttnPariOnOff = SET;
				
				*Step = DPD_FB_OFFSETATT_CTRL;
			}
/*
			else  
			{
				DpdFbBufferClear(AmpIndex, TRUE);
				*Step = DPD_INIT_CHECK;
			}
*/
			
			if (DebugCheckFunc(DEBUG_3TH_DPD_ALARM_CHECK, DEBUG_2ND_TX_ENABLE))
			{
				fw_dbgf( D_PRO_CK, VT_YELLOW "DPD_ATT_PAIR_ON_CTRL : Amp Index[%d] AttnPariOnOff[%d]/ Next Step[%d]\n" VT_END, AmpIndex, g_PauCtrl[AmpIndex].Amp_TRxPath.AttnPariOnOff, *Step);
			}			
		break;

		case DPD_FB_OFFSETATT_CTRL:
			// ( (DpdStatus == DPD_FB_PWR_LOW_VAL) && (DpdPwr >= (DPD_PWR_VAL)))  
			{
				if (FbOffsetAttn > (3*2)) 
				{
					g_PauCtrl[AmpIndex].Amp_TRxPath.Fb0OffsetAttn = (3*2);
					g_PauCtrl[AmpIndex].Amp_TRxPath.Flag.Fb0OffsetAttn = SET;
				}
				
				*Step = DPD_AMP_RESET_CTRL;
			}
/*
			else if (g_SysSts->AmpSts.DpdFbNormalCnt[AmpIndex]++ > 10)
			{
				DpdFbBufferClear(AmpIndex, TRUE);
				*Step = DPD_INIT_CHECK;
			}
			
*/
			if (DebugCheckFunc(DEBUG_3TH_DPD_ALARM_CHECK, DEBUG_2ND_TX_ENABLE))
			{
				fw_dbgf( D_PRO_CK, VT_YELLOW "DPD_FB_OFFSETATT_CTRL : Amp Index[%d] FbAttn[%d]/ Next Step[%d]\n" VT_END, AmpIndex, g_PauCtrl[AmpIndex].Amp_TRxPath.Fb0Attn, *Step);
			}			
		break;		

		case DPD_AMP_RESET_CTRL:
			// ( (DpdStatus == DPD_FB_PWR_LOW_VAL) && (DpdPwr >= (DPD_PWR_VAL)))  
			{
				WriteEEprom(Bp_FwdAmpOnOff_WLte21_S + AmpIndex, ENABLE);		//2013-11-18 Reset Last Backup ON
				g_PauCtrl[AmpIndex].Amp_Ctrl.Flag.AmpReset = SET;

				DpdReset(AmpIndex);

				DpdFbBufferClear(AmpIndex, FALSE);
				
				*Step = DPD_ALARM_CHECK_WAIT;//DPD_ALARM_CHECK;
			}
/*
			else if (g_SysSts->AmpSts.DpdFbNormalCnt[AmpIndex]++ > 10)
			{
				DpdFbBufferClear(AmpIndex, TRUE);
				*Step = DPD_INIT_CHECK;
			}
*/
			
			if (DebugCheckFunc(DEBUG_3TH_DPD_ALARM_CHECK, DEBUG_2ND_TX_ENABLE))
			{
				fw_dbgf( D_PRO_CK, VT_YELLOW "DPD_AMP_RESET_CTRL : Amp Index[%d] / Next Step[%d]\n" VT_END, AmpIndex, *Step);
			}			
		break;		

		case DPD_ALARM_CHECK_WAIT:
			if (g_SysSts->AmpSts.DpdFbNormalCnt[AmpIndex]++ > DPD_10SEC_TIME) 
			{	
				DpdFbBufferClear(AmpIndex, FALSE);
				*Step = DPD_ALARM_CHECK;
			}			
			
			if (DebugCheckFunc(DEBUG_3TH_DPD_ALARM_CHECK, DEBUG_2ND_TX_ENABLE))
			{
				fw_dbgf( D_PRO_CK, VT_YELLOW "DPD_ALARM_CHECK_WAIT : Amp Index[%d] DpdFbNormalCnt[%d]/ Next Step[%d]\n" VT_END, AmpIndex, g_SysSts->AmpSts.DpdFbNormalCnt[AmpIndex],*Step);
			}			
		break;	
		
		case DPD_ALARM_CHECK:
			if ((AmpEnable == ENABLE) && (DpdStatus == DPD_FB_PWR_LOW_VAL))
			{
				if( (DpdPwr >= DPD_FB_PWR_VAL) || ((DpdPwr < DPD_FB_PWR_VAL) && (PwrGap > DPD_PWR_GAP)) )		//6dB	//Alarm
				{
					if (g_SysSts->AmpSts.DpdFbAlarmCnt[AmpIndex]++ > DPD_1MIN_TIME)
					{	
						g_SysSts->AmpSts.DpdFbAlarmCnt[AmpIndex] = (DPD_1MIN_TIME + 10);
						g_SysSts->AmpSts.DpdFbNormalCnt[AmpIndex] = 0;
						g_SysSts->AmpSts.DpdFbFirstAlmCheckFlag[AmpIndex] = FALSE;
						DpdFbAlarmSet(AmpIndex, ALARM);
						if (DebugCheckFunc(DEBUG_3TH_DPD_ALARM_CHECK, DEBUG_2ND_TX_ENABLE))
						{
							fw_dbgf( D_PRO_CK, VT_YELLOW "DPD_ALARM_CHECK : Amp Index[%d] Alarm\n" VT_END, AmpIndex);
						}							
					}
					g_SysSts->AmpSts.DpdFbNormalCnt[AmpIndex] = 0;				
				}
				else if ((DpdPwr < DPD_FB_PWR_VAL) && (PwrGap < DPD_PWR_NOMAL_GAP))		//Normal
				{
					//Normal Check
					if (g_SysSts->AmpSts.DpdFbNormalCnt[AmpIndex]++ > DPD_1MIN_TIME) 
					{	
						g_SysSts->AmpSts.DpdFbNormalCnt[AmpIndex] = (DPD_1MIN_TIME + 10);
						g_SysSts->AmpSts.DpdFbAlarmCnt[AmpIndex] = 0;

						DpdFbAlarmSet(AmpIndex, NORMAL);
						
						if (DebugCheckFunc(DEBUG_3TH_DPD_ALARM_CHECK, DEBUG_2ND_TX_ENABLE))
						{
							fw_dbgf( D_PRO_CK, VT_YELLOW "DPD_ALARM_CHECK : Amp Index[%d] Normal 1\n" VT_END, AmpIndex);
						}						
					}
					g_SysSts->AmpSts.DpdFbAlarmCnt[AmpIndex] = 0;	
				}	
				else
				{
					g_SysSts->AmpSts.DpdFbAlarmCnt[AmpIndex] = 0;
					g_SysSts->AmpSts.DpdFbNormalCnt[AmpIndex] = 0;
					g_SysSts->AmpSts.DpdFbFirstAlmCheckFlag[AmpIndex] = TRUE;
					//DpdFbBufferClear(AmpIndex, FALSE);
				}				
			}	
			else if (((DpdStatus != DPD_FB_PWR_LOW_VAL) && (DpdStatus != DPD_FB_PWR_LOW_VAL2)) || ((DpdPwr < DPD_FB_PWR_VAL) && (PwrGap < DPD_PWR_NOMAL_GAP)))
			{
				//Normal Check
				if (g_SysSts->AmpSts.DpdFbNormalCnt[AmpIndex]++ > DPD_1MIN_TIME) 
				{	
					g_SysSts->AmpSts.DpdFbNormalCnt[AmpIndex] = (DPD_1MIN_TIME + 10);
					g_SysSts->AmpSts.DpdFbAlarmCnt[AmpIndex] = 0;

					DpdFbAlarmSet(AmpIndex, NORMAL);
					
					if (DebugCheckFunc(DEBUG_3TH_DPD_ALARM_CHECK, DEBUG_2ND_TX_ENABLE))
					{
						fw_dbgf( D_PRO_CK, VT_YELLOW "DPD_ALARM_CHECK : Amp Index[%d] Normal 2\n" VT_END, AmpIndex);
					}						
				}
				g_SysSts->AmpSts.DpdFbAlarmCnt[AmpIndex] = 0;	
			}	
			else
			{
				g_SysSts->AmpSts.DpdFbAlarmCnt[AmpIndex] = 0;
				g_SysSts->AmpSts.DpdFbNormalCnt[AmpIndex] = 0;
				g_SysSts->AmpSts.DpdFbFirstAlmCheckFlag[AmpIndex] = TRUE;
				//DpdFbBufferClear(AmpIndex, FALSE);
			}

			if (g_SysSts->AmpSts.DpdFb1HourCnt[AmpIndex]++ > DPD_1HOUR_TIME) 
			{
				DpdFbBufferClear(AmpIndex, FALSE);

				*Step = DPD_INIT_CHECK;
				if (DebugCheckFunc(DEBUG_3TH_DPD_ALARM_CHECK, DEBUG_2ND_TX_ENABLE))
				{
					fw_dbgf( D_PRO_CK, VT_YELLOW "DPD_ALARM_CHECK : Amp Index[%d] 1 Hour Over Recheck/ Next Step[%d]\n" VT_END, AmpIndex, *Step);
				}							
			}
			
			if (DebugCheckFunc(DEBUG_3TH_DPD_ALARM_CHECK, DEBUG_2ND_TX_ENABLE))
			{
				fw_dbgf( D_PRO_CK, VT_YELLOW "DPD_ALARM_CHECK : Amp Index[%d] DpdStatus[%d] DpdAlarmCnt[%d] DpdNormalCnt[%d], Dpd1HourCnt[%d]/ Next Step[%d]\n" VT_END, 
					AmpIndex, DpdStatus, g_SysSts->AmpSts.DpdFbAlarmCnt[AmpIndex], g_SysSts->AmpSts.DpdFbNormalCnt[AmpIndex], g_SysSts->AmpSts.DpdFb1HourCnt[AmpIndex],  *Step);
			}			
		break;	
	}	

	if (DebugCheckFunc(DEBUG_3TH_DPD_ALARM_CHECK, DEBUG_2ND_TX_ENABLE))
	{
		fw_dbgf( D_PRO_CK, "\n");
	}	


}


void DpdErrorAlarmCheck(INT8U AmpIndex, INT8U *Step)
{
//	INT8U  i = 0;
	INT8U  AmpEnable = DISABLE;
	INT16S DpdErrStatus = 0xFFFF;
	INT8U  DpdErrFlag = TRUE;
	INT16S DpdPwr    = 0;

	// 소스 수정시 Normal 은 30초로 변경 할 것. 
	// 1시간 주기 오류 수정 해야함.

	switch(AmpIndex)
	{
		case PAU_WLTE21_S_INX:
			if (g_SysSts->AmpSts.PauRealAmpOnOff[PAU_WLTE21_S_INX] == ENABLE) 	AmpEnable = ENABLE;
			else 														 		AmpEnable = DISABLE;
			DpdErrStatus = (g_IRoSts->DPDErrStatus_Lte21_S[0] << 8) | g_IRoSts->DPDErrStatus_Lte21_S[1];
			DpdPwr = ((INT16S)g_IRoSts->FwdDigPwr_DPD.WLte21_S[0] * 10) + (INT16S)g_IRoSts->FwdDigPwr_DPD.WLte21_S[1];
		break;
		case PAU_2G_LTE08_S_INX:
			if (g_SysSts->AmpSts.PauRealAmpOnOff[PAU_2G_LTE08_S_INX] == ENABLE) AmpEnable = ENABLE;
			else 														 		AmpEnable = DISABLE;
			DpdErrStatus = (g_IRoSts->DPDErrStatus_Lte08_S[0] << 8) | g_IRoSts->DPDErrStatus_Lte08_S[1];
			DpdPwr = ((INT16S)g_IRoSts->FwdDigPwr_DPD._2G_Lte08_S[0] * 10) + (INT16S)g_IRoSts->FwdDigPwr_DPD._2G_Lte08_S[1];
		break;
		case PAU_LTE18_S_INX:
			if (g_SysSts->AmpSts.PauRealAmpOnOff[PAU_LTE18_S_INX] == ENABLE) 	AmpEnable = ENABLE;
			else 														 		AmpEnable = DISABLE;
			DpdErrStatus = (g_IRoSts->DPDErrStatus_Lte18_S[0] << 8) | g_IRoSts->DPDErrStatus_Lte18_S[1];
			DpdPwr = ((INT16S)g_IRoSts->FwdDigPwr_DPD.Lte18_S[0] * 10) + (INT16S)g_IRoSts->FwdDigPwr_DPD.Lte18_S[1];
		break;
		case PAU_LTE26_S_INX:
			if (g_SysSts->AmpSts.PauRealAmpOnOff[PAU_LTE26_S_INX] == ENABLE) 	AmpEnable = ENABLE;
			else 														 		AmpEnable = DISABLE;
			DpdErrStatus = (g_IRoSts->DPDErrStatus_Lte26_S[0] << 8) | g_IRoSts->DPDErrStatus_Lte26_S[1];
			DpdPwr = ((INT16S)g_IRoSts->FwdDigPwr_DPD.Lte26_20M_10M_S[0] * 10) + (INT16S)g_IRoSts->FwdDigPwr_DPD.Lte26_20M_10M_S[1];
		break;
		case PAU_WLTE21_M_INX:
			if (g_SysSts->AmpSts.PauRealAmpOnOff[PAU_WLTE21_M_INX] == ENABLE) 	AmpEnable = ENABLE;
			else 														 		AmpEnable = DISABLE;
			DpdErrStatus = (g_IRoSts->DPDErrStatus_Lte21_M[0] << 8) | g_IRoSts->DPDErrStatus_Lte21_M[1];
			DpdPwr = ((INT16S)g_IRoSts->FwdDigPwr_DPD.WLte21_M[0] * 10) + (INT16S)g_IRoSts->FwdDigPwr_DPD.WLte21_M[1];
		break;
		case PAU_LTE08_M_INX:
			if (g_SysSts->AmpSts.PauRealAmpOnOff[PAU_LTE08_M_INX] == ENABLE) AmpEnable = ENABLE;
			else 														 		AmpEnable = DISABLE;
			DpdErrStatus = (g_IRoSts->DPDErrStatus_Lte08_M[0] << 8) | g_IRoSts->DPDErrStatus_Lte08_M[1];
			DpdPwr = ((INT16S)g_IRoSts->FwdDigPwr_DPD.Lte08_M[0] * 10) + (INT16S)g_IRoSts->FwdDigPwr_DPD.Lte08_M[1];
		break;
		case PAU_LTE18_M_INX:
			if (g_SysSts->AmpSts.PauRealAmpOnOff[PAU_LTE18_M_INX] == ENABLE) 	AmpEnable = ENABLE;
			else 														 		AmpEnable = DISABLE;
			DpdErrStatus = (g_IRoSts->DPDErrStatus_Lte18_M[0] << 8) | g_IRoSts->DPDErrStatus_Lte18_M[1];
			DpdPwr = ((INT16S)g_IRoSts->FwdDigPwr_DPD.Lte18_M[0] * 10) + (INT16S)g_IRoSts->FwdDigPwr_DPD.Lte18_M[1];
		break;
		case PAU_LTE26_M_INX:
			if (g_SysSts->AmpSts.PauRealAmpOnOff[PAU_LTE26_M_INX] == ENABLE) 	AmpEnable = ENABLE;
			else 														 		AmpEnable = DISABLE;
			DpdErrStatus = (g_IRoSts->DPDErrStatus_Lte26_M[0] << 8) | g_IRoSts->DPDErrStatus_Lte26_M[1];
			DpdPwr = ((INT16S)g_IRoSts->FwdDigPwr_DPD.Lte26_20M_10M_M[0] * 10) + (INT16S)g_IRoSts->FwdDigPwr_DPD.Lte26_20M_10M_M[1];
		break;

	}		

	//if ((DpdErrStatus != DPD_ERROR_VAL0) && (DpdErrStatus != DPD_ERROR_VAL1) && (DpdErrStatus != DPD_ERROR_VAL2) )
	if (((DpdErrStatus >= DPD_ERROR_VAL0) && (DpdErrStatus <= DPD_ERROR_VAL2)) || (DpdErrStatus == DPD_ERROR_VAL255))
	{
		 DpdErrFlag = TRUE;
	}
	else DpdErrFlag = FALSE;
	

	if (DebugCheckFunc(DEBUG_3TH_DPD_ALARM_CHECK, DEBUG_2ND_TX_ENABLE))
	{
		fw_dbgf( D_PRO_CK, VT_GREEN "Amp Index[%d], AmpEnable[%d], DpdErrStatus[%d], DpdPwr[%d], AmpUseFlagReturnFunc[%d], DpdErrFlag[%d]\n" VT_END, 
							AmpIndex, AmpEnable, DpdErrStatus, (INT16S)DpdPwr, AmpUseFlagReturnFunc(AmpIndex), DpdErrFlag);
	}

	if ((AmpUseFlagReturnFunc(AmpIndex) != SET))
	{
		DpdErrBufferClear(AmpIndex);
		*Step = DPD_INIT_CHECK;		

		if (DebugCheckFunc(DEBUG_3TH_DPD_ALARM_CHECK, DEBUG_2ND_TX_ENABLE))
		{
			fw_dbgf( D_PRO_CK, VT_GREEN "Amp Index[%d], AmpEnable[%d], AmpUseFlagReturnFunc[%d] UNUSE\n" VT_END, AmpIndex, AmpEnable, AmpUseFlagReturnFunc(AmpIndex));
		}
		
		return;
	}

	
	switch(*Step)
	{
		case DPD_INIT_CHECK:
			if ((AmpEnable == ENABLE) && (DpdErrFlag == FALSE) && (DpdPwr >= (DPD_ERR_PWR_VAL)))  
			{
				DpdErrBufferClear(AmpIndex);
				*Step = DPD_2MIN_CHECK;
			}
			else if ((AmpEnable == ENABLE) && (DpdErrFlag != FALSE) && (DpdPwr >= (DPD_ERR_PWR_VAL)))  
			{
				//Normal Check
				if (g_SysSts->AmpSts.DpdErrNormalCnt[AmpIndex]++ > DPD_1MIN_TIME) 
				{	
					g_SysSts->AmpSts.DpdErrNormalCnt[AmpIndex] = (DPD_1MIN_TIME + 10);
					g_SysSts->AmpSts.DpdErrAlarmCnt[AmpIndex] = 0;

					DpdErrAlarmSet(AmpIndex, NORMAL);

					if (DebugCheckFunc(DEBUG_3TH_DPD_ALARM_CHECK, DEBUG_2ND_TX_ENABLE))
					{
						fw_dbgf( D_PRO_CK, VT_GREEN "DPD_INIT_CHECK : Amp Index[%d] Normal\n" VT_END, AmpIndex);
					}						
				}
			}
			else
			{
				DpdErrBufferClear(AmpIndex);
			}
		
			if (DebugCheckFunc(DEBUG_3TH_DPD_ALARM_CHECK, DEBUG_2ND_TX_ENABLE))
			{
				fw_dbgf( D_PRO_CK, VT_YELLOW "DPD_INIT_CHECK : Amp Index[%d] DpdErrNormalCnt[%d]/ Next Step[%d]\n" VT_END, AmpIndex, g_SysSts->AmpSts.DpdErrNormalCnt[AmpIndex], *Step);
			}			
		break;

		case DPD_2MIN_CHECK:
			if ((AmpEnable == ENABLE) && (DpdErrFlag == FALSE) && (DpdPwr >= (DPD_ERR_PWR_VAL)))  
			{
				if (g_SysSts->AmpSts.DpdErrAlarmCnt[AmpIndex]++ > DPD_ALARM_TIME) 
				{	
					g_SysSts->AmpSts.DpdErrAlarmCnt[AmpIndex] = (DPD_ALARM_TIME + 10);
					g_SysSts->AmpSts.DpdErrNormalCnt[AmpIndex] = 0;
					*Step = DPD_AMP_RESET_CTRL;
				}
			}
			else 
			{
				DpdErrBufferClear(AmpIndex);
				*Step = DPD_INIT_CHECK;
			}
			
			if (DebugCheckFunc(DEBUG_3TH_DPD_ALARM_CHECK, DEBUG_2ND_TX_ENABLE))
			{	
				fw_dbgf( D_PRO_CK, VT_BLUE "DPD_2MIN_CHECK : Amp Index[%d] DpdAlarmCnt[%d]/ Next Step[%d]\n" VT_END, AmpIndex, g_SysSts->AmpSts.DpdErrAlarmCnt[AmpIndex], *Step);
			}			
		break;

		case DPD_AMP_RESET_CTRL:
			//if ((AmpEnable == ENABLE) && (DpdErrFlag == FALSE) && (DpdPwr >= (DPD_PWR_VAL)))  
			{
				if ( (AmpIndex >= PAU_WLTE21_S_INX) && (AmpIndex >= PAU_LTE26_S_INX) )
				{
					g_OduCtrl[DTU_SISO].DpdCoreReset = SET;
					g_OduCtrl[DTU_SISO].Flag.DpdCoreReset = SET;
				}
				else
				{
					g_OduCtrl[DTU_MIMO].DpdCoreReset = SET;
					g_OduCtrl[DTU_MIMO].Flag.DpdCoreReset = SET;
				}
			
				
				DpdErrBufferClear(AmpIndex);
				*Step = DPD_ALARM_CHECK_WAIT;//DPD_ALARM_CHECK;
			}
			//else  
			//{
			//	DpdErrBufferClear(AmpIndex);
			//	*Step = DPD_INIT_CHECK;
			//}
			
			if (DebugCheckFunc(DEBUG_3TH_DPD_ALARM_CHECK, DEBUG_2ND_TX_ENABLE))
			{
				fw_dbgf( D_PRO_CK, VT_MAGENTA "DPD_CORE_RESET_CTRL : Amp Index[%d] / Next Step[%d]\n" VT_END, AmpIndex, *Step);
			}			
		break;		

		case DPD_ALARM_CHECK_WAIT:
			if (g_SysSts->AmpSts.DpdErrNormalCnt[AmpIndex]++ > DPD_10SEC_TIME) 
			{	
				DpdErrBufferClear(AmpIndex);
				*Step = DPD_ALARM_CHECK;
			}			
			
			if (DebugCheckFunc(DEBUG_3TH_DPD_ALARM_CHECK, DEBUG_2ND_TX_ENABLE))
			{
				fw_dbgf( D_PRO_CK, VT_MAGENTA "DPD_ALARM_CHECK_WAIT : Amp Index[%d] DpdErrNormalCnt[%d]/ Next Step[%d]\n" VT_END, AmpIndex, g_SysSts->AmpSts.DpdErrNormalCnt[AmpIndex], *Step);
			}			
		break;		

		case DPD_ALARM_CHECK:
			if ((AmpEnable == ENABLE) && (DpdPwr >= (DPD_ERR_PWR_VAL)))
			{
				if (DpdErrFlag == FALSE) 		//Alarm Check
				{
					if ((g_SysSts->AmpSts.DpdErrAlarmCnt[AmpIndex]++ > DPD_1MIN_TIME))// && (g_SysSts->AmpSts.DpdErrFirstAlmCheckFlag[AmpIndex] == TRUE)) 
					{	
						g_SysSts->AmpSts.DpdErrAlarmCnt[AmpIndex] = (DPD_1MIN_TIME + 10);
						g_SysSts->AmpSts.DpdErrNormalCnt[AmpIndex] = 0;
						g_SysSts->AmpSts.DpdErrFirstAlmCheckFlag[AmpIndex] = FALSE;
						DpdErrAlarmSet(AmpIndex, ALARM);
					}

					g_SysSts->AmpSts.DpdErrNormalCnt[AmpIndex] = 0;
/*
					else if ((g_SysSts->AmpSts.DpdErrAlarmCnt[AmpIndex] > DPD_3MIN_TIME) && (g_SysSts->AmpSts.DpdErrFirstAlmCheckFlag[AmpIndex] == FALSE))
					{	
						g_SysSts->AmpSts.DpdErrAlarmCnt[AmpIndex] = (DPD_3MIN_TIME + 10);
						g_SysSts->AmpSts.DpdErrNormalCnt[AmpIndex] = 0;
						DpdErrAlarmSet(AmpIndex, ALARM);
					}					
*/
				}
				else	//Normal
				{
					if (g_SysSts->AmpSts.DpdErrNormalCnt[AmpIndex]++ > DPD_1MIN_TIME) 
					{	
						g_SysSts->AmpSts.DpdErrNormalCnt[AmpIndex] = (DPD_1MIN_TIME + 10);
						g_SysSts->AmpSts.DpdErrAlarmCnt[AmpIndex] = 0;
						DpdErrAlarmSet(AmpIndex, NORMAL);
					}
					g_SysSts->AmpSts.DpdErrAlarmCnt[AmpIndex] = 0;
				}	
			}
			else
			{
				//DpdErrBufferClear(AmpIndex);
				g_SysSts->AmpSts.DpdErrAlarmCnt[AmpIndex] = 0;
				g_SysSts->AmpSts.DpdErrNormalCnt[AmpIndex] = 0;//(DPD_ALARM_TIME + 10);

				g_SysSts->AmpSts.DpdErrFirstAlmCheckFlag[AmpIndex] = TRUE;				
			}
			
			if (g_SysSts->AmpSts.DpdErr1HourCnt[AmpIndex]++ > DPD_1HOUR_TIME) 
			{
				DpdErrBufferClear(AmpIndex);
				*Step = DPD_INIT_CHECK;
				
				if (DebugCheckFunc(DEBUG_3TH_DPD_ALARM_CHECK, DEBUG_2ND_TX_ENABLE))
				{
					fw_dbgf( D_PRO_CK, VT_RED "DPD_ALARM_CHECK : Amp Index[%d] 1 Hour Over Recheck/ Next Step[%d]\n" VT_END, AmpIndex, *Step);
				}							
			}
			
			if (DebugCheckFunc(DEBUG_3TH_DPD_ALARM_CHECK, DEBUG_2ND_TX_ENABLE))
			{
				fw_dbgf( D_PRO_CK, VT_BLUE "DPD_ALARM_CHECK : Amp Index[%d] DpdStatus[%d] DpdAlarmCnt[%d] DpdNormalCnt[%d], Dpd1HourCnt[%d]/ Next Step[%d]\n" VT_END, 

					AmpIndex, DpdErrStatus, g_SysSts->AmpSts.DpdErrAlarmCnt[AmpIndex], g_SysSts->AmpSts.DpdErrNormalCnt[AmpIndex], g_SysSts->AmpSts.DpdErr1HourCnt[AmpIndex],  *Step);
			}			
		break;	
	}	

	if (DebugCheckFunc(DEBUG_3TH_DPD_ALARM_CHECK, DEBUG_2ND_TX_ENABLE))
	{
		fw_dbgf( D_PRO_CK, "\n");
	}	


}


void AmpResetBufferClear(INT8U AmpInx)		//2016-08-29
{
	DpdFbBufferClear(AmpInx, FALSE);
	DpdErrBufferClear(AmpInx);

	DpdFbAlarmSet(AmpInx, NORMAL);
	DpdErrAlarmSet(AmpInx, NORMAL);

	g_SysSts->AmpSts.DpdFbAlarmStep[AmpInx] = DPD_INIT_CHECK;
	g_SysSts->AmpSts.DpdErrAlarmStep[AmpInx] = DPD_INIT_CHECK;
	
	sys_sleep(300);

	switch(AmpInx)
	{
		case PAU_WLTE21_S_INX:
			//FAAlocation_3G??
			g_SysSts->AmpSts.DL_SW_SisoAmpOffCnt_WLte21	= 0;		
			g_SysSts->AmpSts.DL_SW_Step_WLte21 = DL_SW_DEVICE_FAIL_CHECK;	
			g_IRoSts->IRoAlm.DpdMdlAlm_WLte21_S = NORMAL;
			
			g_OduCtrl[DTU_SISO].DPDReset_Lte21_S = SET;
			g_OduCtrl[DTU_SISO].Lte21FwdPathSel = NORMAL;
			
			g_OduCtrl[DTU_SISO].Flag.DPDReset_Lte21_S = SET;			
			g_OduCtrl[DTU_SISO].Flag.Lte21FwdPathSel = SET;
			
			g_SysSts->AmpSts.CurrDeviceAlarm_WLte21 = 0xFF;
			g_SysSts->AmpSts.DL_SW_Cnt_WLte21 = 0;			
		break;
		case PAU_2G_LTE08_S_INX:
			g_SysSts->AmpSts.DL_SW_SisoAmpOffCnt_Lte08	= 0;		
			g_SysSts->AmpSts.DL_SW_Step_Lte08 = DL_SW_DEVICE_FAIL_CHECK;	
			g_IRoSts->IRoAlm.DpdMdlAlm_2G_Lte08_S = NORMAL;
			
			g_OduCtrl[DTU_SISO].DPDReset_Lte08_S = SET;
			g_OduCtrl[DTU_SISO].Lte08FwdPathSel = NORMAL;
			
			g_OduCtrl[DTU_SISO].Flag.DPDReset_Lte08_S = SET;			
			g_OduCtrl[DTU_SISO].Flag.Lte08FwdPathSel = SET;
			
			g_SysSts->AmpSts.CurrDeviceAlarm_Lte08 = 0xFF;
			g_SysSts->AmpSts.DL_SW_Cnt_Lte08 = 0;					
		break;
		case PAU_LTE18_S_INX:
			g_SysSts->AmpSts.DL_SW_SisoAmpOffCnt_Lte18	= 0;		
			g_SysSts->AmpSts.DL_SW_Step_Lte18 = DL_SW_DEVICE_FAIL_CHECK;	
			g_IRoSts->IRoAlm.DpdMdlAlm_Lte18_S = NORMAL;
			
			g_OduCtrl[DTU_SISO].DPDReset_Lte18_S = SET;
			g_OduCtrl[DTU_SISO].Lte18FwdPathSel = NORMAL;
			
			g_OduCtrl[DTU_SISO].Flag.DPDReset_Lte18_S = SET;			
			g_OduCtrl[DTU_SISO].Flag.Lte18FwdPathSel = SET;
			
			g_SysSts->AmpSts.CurrDeviceAlarm_Lte18 = 0xFF;
			g_SysSts->AmpSts.DL_SW_Cnt_Lte18 = 0;		
		break;
		case PAU_LTE26_S_INX:
			g_SysSts->AmpSts.DL_SW_SisoAmpOffCnt_Lte26	= 0;		
			g_SysSts->AmpSts.DL_SW_Step_Lte26 = DL_SW_DEVICE_FAIL_CHECK;	
			g_IRoSts->IRoAlm.DpdMdlAlm_Lte26_S = NORMAL;
			
			g_OduCtrl[DTU_SISO].DPDReset_Lte26_S = SET;
			g_OduCtrl[DTU_SISO].Lte26FwdPathSel = NORMAL;
			
			g_OduCtrl[DTU_SISO].Flag.DPDReset_Lte26_S = SET;			
			g_OduCtrl[DTU_SISO].Flag.Lte26FwdPathSel = SET;
			
			g_SysSts->AmpSts.CurrDeviceAlarm_Lte26 = 0xFF;
			g_SysSts->AmpSts.DL_SW_Cnt_Lte26 = 0;			
		break;
		case PAU_WLTE21_M_INX:
			g_IRoSts->IRoAlm.DpdMdlAlm_WLte21_M = NORMAL;
			g_OduCtrl[DTU_MIMO].DPDReset_Lte21_M = SET;
			g_OduCtrl[DTU_MIMO].Flag.DPDReset_Lte21_M = SET;			
		break;
		case PAU_LTE08_M_INX:
			g_IRoSts->IRoAlm.DpdMdlAlm_Lte08_M = NORMAL;
			g_OduCtrl[DTU_MIMO].DPDReset_Lte08_M = SET;
			g_OduCtrl[DTU_MIMO].Flag.DPDReset_Lte08_M = SET;			
		break;
		case PAU_LTE18_M_INX:
			g_IRoSts->IRoAlm.DpdMdlAlm_Lte18_M = NORMAL;
			g_OduCtrl[DTU_MIMO].DPDReset_Lte18_M = SET;
			g_OduCtrl[DTU_MIMO].Flag.DPDReset_Lte18_M = SET;			
		break;
		case PAU_LTE26_M_INX:
			g_IRoSts->IRoAlm.DpdMdlAlm_Lte26_M = NORMAL;
			g_OduCtrl[DTU_MIMO].DPDReset_Lte26_M = SET;
			g_OduCtrl[DTU_MIMO].Flag.DPDReset_Lte26_M = SET;			
		break;
	}
}

void AmpOnOffBufferClear(INT8U AmpInx, INT8U AmpOnOff)		//2016-08-29
{
	if (AmpOnOff == DISABLE ) 
	{
		g_SysSts->AmpSts.BattExtAmpOnOffBp[AmpInx] = DISABLE;
		g_SysSts->AmpSts.AmdStandbyAmpOnOffBp[AmpInx] = DISABLE;
	}
	DigitalBD_SD_Clear();

	switch(AmpInx)
	{
		case PAU_WLTE21_S_INX:
			g_SysSts->AmpSts.DL_SW_SisoAmpOffCnt_WLte21	= 0;		
			PauAutoOffBufferClear(PAU_AUTO_INDEX_WLTE21, TRUE);		//Siso
		break;
		case PAU_2G_LTE08_S_INX:
			g_SysSts->AmpSts.DL_SW_SisoAmpOffCnt_Lte08	= 0;		
			PauAutoOffBufferClear(PAU_AUTO_INDEX_LTE08, TRUE);		//Siso
		break;
		case PAU_LTE18_S_INX:
			g_SysSts->AmpSts.DL_SW_SisoAmpOffCnt_Lte18	= 0;		
			PauAutoOffBufferClear(PAU_AUTO_INDEX_LTE18, TRUE);		//Siso
		break;
		case PAU_LTE26_S_INX:
			g_SysSts->AmpSts.DL_SW_SisoAmpOffCnt_Lte26	= 0;		
			PauAutoOffBufferClear(PAU_AUTO_INDEX_LTE26, TRUE);		//Siso
		break;
		case PAU_WLTE21_M_INX:
			PauAutoOffBufferClear(PAU_AUTO_INDEX_WLTE21, FALSE);	//Mimo
		break;
		case PAU_LTE08_M_INX:
			PauAutoOffBufferClear(PAU_AUTO_INDEX_LTE08, FALSE);		//Mimo
		break;
		case PAU_LTE18_M_INX:
			PauAutoOffBufferClear(PAU_AUTO_INDEX_LTE18, FALSE);		//Mimo
		break;
		case PAU_LTE26_M_INX:
			PauAutoOffBufferClear(PAU_AUTO_INDEX_LTE26, FALSE);		//Mimo
		break;
	}
}

////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////

/////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////
// Alarm Log
/////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////
void AlarmLog_Routine (void)
{
	ST_ProtocolPtr *nPtr = NULL;
	int res = 0;
	char file_name[PATH_NAME_SIZE_MAX] = {0,};
#if 0 //2014-07-23
	INT8U changed = FALSE;

	if (Is_Alarm_Status_Changed() == TRUE)
	{
		changed = TRUE;
	}
#endif 
	if (g_AlarmLogInfo->ignore_counter >= 0)
	{
		if (g_SysSts->BroadSts.BroadcastTimeRecvFlag == TRUE)
		{
			g_AlarmLogInfo->ignore_counter -= 1;

			if (DebugCheckFunc(DEBUG_3TH_ALARM_LOG, DEBUG_2ND_TX_ENABLE))
				fw_dbgf(D_INFO, VT_MAGENTA "[LOG IGNORE CNT] %d\n" VT_END, g_AlarmLogInfo->ignore_counter);

			if (g_AlarmLogInfo->ignore_counter == 0)
			{
				g_AlarmLogInfo->file_cnt = get_number_of_files_indir(LOG_PATH_NV_ALRM);
				g_AlarmLogInfo->evcmd_file_cnt = get_number_of_files_indir(LOG_PATH_NV_CMD_EVENT);
				g_IRoSts->AlarmLogCount = g_AlarmLogInfo->file_cnt;

				if (DebugCheckFunc(DEBUG_3TH_ALARM_LOG, DEBUG_2ND_TX_ENABLE))
				{
					fw_dbgf(D_INFO, VT_MAGENTA "[LOG COUNT] %d\n" VT_END, g_AlarmLogInfo->file_cnt);
					fw_dbgf(D_INFO, VT_MAGENTA "[EVCMD COUNT] %d\n" VT_END, g_AlarmLogInfo->evcmd_file_cnt);
				}

				make_reset_event_log();
			}
		}
		return;
	}

	// Logging
	if (g_IRoSts->AlarmLogOnOff == ENABLE)
	{
		// Remove all stored log files when begin logging.
		if (g_AlarmLogInfo->AlarmLogOnOff_Backup == DISABLE)
		{
			clear_alarm_log();
		}

		if (Is_Alarm_Status_Changed() == TRUE)	//2014-07-23 if (changed == TRUE)
		{
			if (DebugCheckFunc(DEBUG_3TH_ALARM_LOG, DEBUG_2ND_TX_ENABLE))
				fw_dbgf(D_INFO, VT_YELLOW "[Remains data count] %d\n" VT_END, g_AlarmLogInfo->remains_data_cnt);

			if ((g_AlarmLogInfo->save_started == TRUE) && (g_AlarmLogInfo->remains_data_cnt <= 0))
			{
				g_AlarmLogInfo->save_started = FALSE;
			}

			if (g_AlarmLogInfo->save_started == FALSE)
			{
				// Increase file counter.
				g_AlarmLogInfo->file_cnt += 1;

				// Check count of saved file.
				if (DebugCheckFunc(DEBUG_3TH_ALARM_LOG, DEBUG_2ND_TX_ENABLE))
					fw_dbgf(D_INFO, VT_GREEN "[file_cnt] %d\n" VT_END, g_AlarmLogInfo->file_cnt);

				if (g_AlarmLogInfo->file_cnt > ALRMLOG_NVFILE_CNT_MAX)
				{
					char strTemp[PATH_NAME_SIZE_MAX] = {0,};
					// Remove first file
//					if (get_oldest_file_name(LOG_PATH_NV_ALRM, (char *)file_name, LOG_TYPE_ALARM) == ERR_SUCCESS)
					if (get_oldest_file_name(LOG_PATH_NV_ALRM, (char *)file_name) == ERR_SUCCESS)
					{
						snprintf(strTemp, PATH_NAME_SIZE_MAX, "%s/%s", LOG_PATH_NV_ALRM, file_name);
					}

					if (DebugCheckFunc(DEBUG_3TH_ALARM_LOG, DEBUG_2ND_TX_ENABLE))
						fw_dbgf(D_INFO, VT_YELLOW "First file [%s]\n" VT_END, strTemp);

					if (access(strTemp, F_OK) == 0)
					{
						if (DebugCheckFunc(DEBUG_3TH_ALARM_LOG, DEBUG_2ND_TX_ENABLE))
							fw_dbgf(D_INFO, VT_YELLOW "Exist!!\n" VT_END);

						if (remove(strTemp) == -1)
						{
							// error
						}
					}

					g_AlarmLogInfo->file_cnt = ALRMLOG_NVFILE_CNT_MAX;
				}

				g_IRoSts->AlarmLogCount = g_AlarmLogInfo->file_cnt;

				snprintf(g_AlarmLogInfo->file_name, PATH_NAME_SIZE_MAX, LOG_FILE_NAME_FORMAT "[%05d]",
						g_IRoSts->Systemdatetime.Year, g_IRoSts->Systemdatetime.Month,
						g_IRoSts->Systemdatetime.Day, g_IRoSts->Systemdatetime.Hour,
						g_IRoSts->Systemdatetime.Minute, g_IRoSts->Systemdatetime.Second,
						g_AlarmLogInfo->alrmlog_chunk_size);

				if ((res = Generate_Init_File(g_AlarmLogInfo->index, g_AlarmLogInfo->data_cnt)) != ERR_FAIL)
				{
					g_AlarmLogInfo->remains_data_cnt = res;
					g_AlarmLogInfo->index = 1;
					g_AlarmLogInfo->tmp_file_cnt = 0;	//2014-08-28
					g_AlarmLogInfo->data_cnt = 0;

					g_AlarmLogInfo->save_started = TRUE;
				}
				else
				{
					if (DebugCheckFunc(DEBUG_3TH_ALARM_LOG, DEBUG_2ND_TX_ENABLE))
						fw_dbgf(D_INFO, VT_RED "[ERROR] \n" VT_END);
	//2014-07-24
					g_AlarmLogInfo->file_cnt -= 1;
					g_IRoSts->AlarmLogCount = g_AlarmLogInfo->file_cnt;
					return;
				}
			}
		}
	}
	else
	{
		if (g_AlarmLogInfo->remains_data_cnt != 0)
		{
			if (DebugCheckFunc(DEBUG_3TH_ALARM_LOG, DEBUG_2ND_TX_ENABLE))
				fw_dbgf(D_INFO, VT_YELLOW "[Remains:%d] %d\n" VT_END, __LINE__, g_AlarmLogInfo->remains_data_cnt);

			g_AlarmLogInfo->remains_data_cnt = 0;
			g_AlarmLogInfo->index = 1;
			g_AlarmLogInfo->data_cnt = 0;
			g_AlarmLogInfo->tmp_file_cnt = 0;
			g_AlarmLogInfo->save_started = FALSE;
			memset(g_AlarmLogInfo->file_name, 0, sizeof(g_AlarmLogInfo->file_name));
		}
	}

   //2014-07-24
	if (check_time(&g_AlarmLogInfo->tm_last_saved, LOG_SAVE_INTERVAL_TIME) == TRUE)
	{
		if ( NULL == ( nPtr = TK_ALLOC( ST_ProtocolPtr, 1) ) )
		{
			if (DebugCheckFunc(DEBUG_3TH_ALARM_LOG, DEBUG_2ND_TX_ENABLE))
				fw_dbg( D_INFO, VT_RED "AlmSendPtr not memalloc \n" VT_END);
			return;
		}

		nPtr->save_local = TRUE;
		GenRepAidIRoSts(AID_TYPE_ALL, NP_SERIAL_GUI, g_SysSts->SysSubID.Data[0], g_SysSts->SysSubID.Data[1], g_SysSts->SysSubID.Data[2], StatusQue, (INT8U *)nPtr->WRCSSend.BodyFrame[0].SubData, nPtr);
		nPtr->save_local = FALSE;

		res = AlarmLog_Make_Data(&nPtr->WRCSSend);
		if (g_AlarmLogInfo->alrmlog_chunk_size == 0)
		{
			g_AlarmLogInfo->alrmlog_chunk_size = (((res >> LOG_SIZE_INC_FACTOR) + 2) << LOG_SIZE_INC_FACTOR);
		}

		if (DebugCheckFunc(DEBUG_3TH_ALARM_LOG, DEBUG_2ND_TX_ENABLE))
			fw_dbgf(D_INFO, VT_CYAN "[Alarm Data Size] %d\n" VT_END, res);

		AlarmLog_AppendData2File((char *)&nPtr->WRCSSend, res, g_AlarmLogInfo->save_started);

		TK_FREE(nPtr);

		if (DebugCheckFunc(DEBUG_3TH_ALARM_LOG, DEBUG_2ND_TX_ENABLE))
			fw_dbgf(D_INFO, VT_GREEN "save_started = %d, remains = %d\n" VT_END, g_AlarmLogInfo->save_started, g_AlarmLogInfo->remains_data_cnt);

		if (g_AlarmLogInfo->save_started)
		{
			g_AlarmLogInfo->remains_data_cnt -= 1;

			if (g_AlarmLogInfo->remains_data_cnt <= 0)
			{
				g_AlarmLogInfo->save_started = FALSE;
				g_AlarmLogInfo->tmp_file_cnt = 0;
				g_AlarmLogInfo->index = 1;
				g_AlarmLogInfo->data_cnt = 0;
			}
		}
	}

	// Backup
	g_AlarmLogInfo->AlarmLogOnOff_Backup = g_IRoSts->AlarmLogOnOff;
}
/////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////

//2015-08-28 

void AlarmReportQueueInit(INT8U AlmType)
{
//	INT8U err = 0;

	Agent_Lock();	//OSSemPend(AlmSem, 0, &err);
	
	DnrAlarmBuffFront[AlmType] = 0;
	DnrAlarmBuffRear[AlmType] = 0;

	Agent_Unlock();	//OSSemPost(AlmSem);
}

//Insert
INT8U AlarmReportQueueEnPos(INT8U AlmType)
{
    INT8U position = 0;

    if (0 == AlarmReportQueueIsFull(AlmType)){
        // Rear 에 다음 인덱스의 값을 저장
        // 0 ~ 100 까지 증가한 후  100 에서 다시 0 으로 초기화
        DnrAlarmBuffRear[AlmType] = (DnrAlarmBuffRear[AlmType] + 1) % ALARM_REPORT_QUEUE_MAX;

        // 큐의 마지막에 데이터를 추가
        position = DnrAlarmBuffRear[AlmType];
    }
    else
    {
		position = 0;

    }
    // 값을 저장하지 못한 경우

    
//	USART1Printf("[%s] DnrAlarmBuffRear[%d], position[%d]\n", __FUNCTION__, DnrAlarmBuffRear, position);
	
	return position;//

}


INT8S AlarmReportQueueDe(INT8U AlmType, INT8U SemCheckFlag)
{
	INT8S position = -1;
//	INT8U err = 0;

	if (SemCheckFlag == TRUE)
	{
		Agent_Lock();	//OSSemPend(AlmSem, 0, &err);
	}

	if (AlarmReportQueueEmpty(AlmType) == TRUE)
	{
//		USART1Printf("Queue Empty\n");
	}
	else
	{
        // Front 값에 다음 인덱스를 저장 
        // 0 ~ 100 까지 증가한 후  100 에서 다시 0 으로 초기화
        DnrAlarmBuffFront[AlmType] = (DnrAlarmBuffFront[AlmType] + 1) % ALARM_REPORT_QUEUE_MAX;

        // 큐의 선두에 있는 자료를 parm_p_value 에 저장
       // *parm_p_value = m_queue_data[m_front];		
       position = DnrAlarmBuffFront[AlmType];
	}

	if (SemCheckFlag == TRUE)
	{
		Agent_Unlock();	//OSSemPost(AlmSem);
	}


//	USART1Printf("[%s] DnrAlarmBuffFront[%d], position[%d]\n", __FUNCTION__, DnrAlarmBuffFront, position);
	
	return position;

}

INT8U AlarmReportQueueEmpty(INT8U AlmType)
{
	INT8U Ret = FALSE;

	if(DnrAlarmBuffFront[AlmType] == DnrAlarmBuffRear[AlmType]) Ret = TRUE;
	
	return Ret;
}

INT8U AlarmReportQueueIsFull(INT8U AlmType)
{
	INT8U Ret = FALSE;
	
	if( ((DnrAlarmBuffRear[AlmType] + 1) % ALARM_REPORT_QUEUE_MAX) == DnrAlarmBuffFront[AlmType]) Ret = TRUE;
	
	return Ret;
}


void AlmReportDataMakeFunc(INT8U AlmFlag, INT8U AlmData, INT16U MainAid, INT8U MainLen, 
							INT8U LocUse, INT8U AlmReasonUse, INT8U AlmInformUse,
							INT8U LocType, INT8U LocService, INT8U HiLoc2nd, INT8U LoLoc2nd,
							INT16U AlmCauseAid, INT8U AlmCauseLen, INT8U *AlarmCauseData,
							INT16U AlmInfoAid, INT8U AlmInfoLen, INT8U *AlarmInfoData,
							INT16U *DataCntVal, INT8U *CurrBuff, INT8U *SysTimeVal)
							
{
	ST_AlmFlagStr FlagVal;
	ST_LocStr     LocVal;
	INT8U i = 0;

	if (AlmFlag)
	{
		FlagVal.Data = 0x00;							//Clear
		CurrBuff[(*DataCntVal)++] = HIBYTE(MainAid);
		CurrBuff[(*DataCntVal)++] = LOBYTE(MainAid);
		if(AlmData)	CurrBuff[(*DataCntVal)++] = ALARM;
		else		CurrBuff[(*DataCntVal)++] = NORMAL;
		CurrBuff[(*DataCntVal)++] = (MainLen-9);			//Length

		FlagVal.LocUse = LocUse;						//Flag, Loc Use
		FlagVal.AlmReasonUse = AlmReasonUse;			//Flag, AlmReason Use
		FlagVal.AlmInformUse = AlmInformUse;			//Flag, AlmInform Use
		CurrBuff[(*DataCntVal)++] = FlagVal.Data;

		//Loc
		if (FlagVal.LocUse == _USE)
		{
			//memset(LocVal.Data, 0x00, 2);					//Loc Clear
			LocVal.Data[0] = 0x00;
			LocVal.Data[1] = 0x00;			
			LocVal.Type 	= LocType;
			LocVal.Service 	= LocService;
			//LocVal._2nd 	= Loc2nd;
			LocVal.PortNum 	= HiLoc2nd;
			LocVal.SecNum 	= LoLoc2nd;
		
			CurrBuff[(*DataCntVal)++] = LocVal.Data[0];
			CurrBuff[(*DataCntVal)++] = LocVal.Data[1];
		}
		
		//Alarm Cause
		if ((FlagVal.AlmReasonUse == _USE) && (AlarmCauseData != NULL))	//2016-08-16
		{
			CurrBuff[(*DataCntVal)++] = HIBYTE(AlmCauseAid);	//AID
			CurrBuff[(*DataCntVal)++] = LOBYTE(AlmCauseAid);	//AID
			CurrBuff[(*DataCntVal)++] = AlmCauseLen;			//Length
			for ( i = 0; i < AlmCauseLen; i++ )					
			{
				CurrBuff[(*DataCntVal)++] = AlarmCauseData[i];	//Data 
			}	
		}
		
		//Almar Info
		if ((FlagVal.AlmInformUse == _USE) && (AlarmInfoData != NULL))	//2016-08-16
		{
			CurrBuff[(*DataCntVal)++] = HIBYTE(AlmInfoAid);	//AID
			CurrBuff[(*DataCntVal)++] = LOBYTE(AlmInfoAid);	//AID
			CurrBuff[(*DataCntVal)++] = AlmInfoLen;			//Length
			for ( i = 0; i < AlmInfoLen; i++ )					
			{
				CurrBuff[(*DataCntVal)++] = AlarmInfoData[i];			//Data 
			}				
		}
		
//2015-10-08		for ( i = 0; i < 9; i++ )								//Time Data 9Byte
//2015-10-08		{
//2015-10-08			CurrBuff[(*DataCntVal)++] = SysTimeVal[i];	 
//2015-10-08		}	
	}


}

////Alarm/////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////


#define RVS_PATH_SEL_BR1_EIMHS 		1
/////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////
// Donor Information Update
////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////
void UpperNodeUseDataCheck(void)
{
	INT8U i = 0;
	INT8U MhsInx = 0;	
	INT8U ShsInx = 0;
	ST_SubIDStr ID;
	
	memcpy((INT8U *)&ID,     (INT8U *)&g_SysSts->SysSubID, 3);
	SysSubid_Vaild_Check(&ID);

	//Sector Scheduling는 바로 상위 NODE의 Broad Data 사용 한다.

	g_SysSts->BroadSts.FaOffFlag_3G = TRUE;	

	
	if (ID.QSHS_QHUB == 0)		//QAMHS-RO, //QHUB-RO X
	{
		//1.iMHS의 Broadcast Data에서 사용할 Data 유무 체크
		//2.iEMHS의 Broadcast Data에서 사용할 Data 유무 체크
		MhsInx = ID.QSHS_QHUB_ID;
		////////////////////////////////////////////////////////////////////////
		//2G Data
			 if ((g_QiMHSBroadSts->BtsUse._2G == _USE)  && g_SysSts->BroadSts.AddOnBroadcastFirstRecvUpNodeFlag_QMHS)	UpNodeDataCopy_2G(MhsInx, SVC_NODE_QiMHS,  g_QiMHSBroadSts);
		else if ((g_QEiMHSBroadSts->BtsUse._2G == _USE) && g_SysSts->BroadSts.AddOnBroadcastFirstRecvUpNodeFlag_QEMHS) 	UpNodeDataCopy_2G(RVS_PATH_SEL_BR1_EIMHS, SVC_NODE_QEiMHS, g_QEiMHSBroadSts);
		else																											UpNodeDataCopy_2G_Clear();
		////////////////////////////////////////////////////////////////////////
		//3G Data
			 if ((g_QiMHSBroadSts->BtsUse._3G == _USE)  && g_SysSts->BroadSts.AddOnBroadcastFirstRecvUpNodeFlag_QMHS)	UpNodeDataCopy_3G(MhsInx, SVC_NODE_QiMHS,  g_QiMHSBroadSts);
		else if ((g_QEiMHSBroadSts->BtsUse._3G == _USE) && g_SysSts->BroadSts.AddOnBroadcastFirstRecvUpNodeFlag_QEMHS) 	UpNodeDataCopy_3G(RVS_PATH_SEL_BR1_EIMHS, SVC_NODE_QEiMHS, g_QEiMHSBroadSts);
		else																											UpNodeDataCopy_3G_Clear();
		////////////////////////////////////////////////////////////////////////
		////////////////////////////////////////////////////////////////////////
#ifdef NEVER	//2016-10-18	
		//Ext 3G Data
			 if ((g_QiMHSBroadSts->BtsUse.Ext3G == _USE)  && g_SysSts->BroadSts.AddOnBroadcastFirstRecvUpNodeFlag_QMHS)		UpNodeDataCopy_Ext3G(MhsInx, SVC_NODE_QiMHS,  g_QiMHSBroadSts);
		else if ((g_QEiMHSBroadSts->BtsUse.Ext3G == _USE) && g_SysSts->BroadSts.AddOnBroadcastFirstRecvUpNodeFlag_QEMHS) 	UpNodeDataCopy_Ext3G(MhsInx, SVC_NODE_QEiMHS, g_QEiMHSBroadSts);
		else																												UpNodeDataCopy_Ext3G_Clear();
		////////////////////////////////////////////////////////////////////////
#endif /* NEVER */
		////////////////////////////////////////////////////////////////////////
		//LTE 2.1 Data
			 if ((g_QiMHSBroadSts->BtsUse.Lte21 == _USE)  && g_SysSts->BroadSts.AddOnBroadcastFirstRecvUpNodeFlag_QMHS)		UpNodeDataCopy_Lte21(MhsInx, SVC_NODE_QiMHS,  g_QiMHSBroadSts);
		else if ((g_QEiMHSBroadSts->BtsUse.Lte21 == _USE) && g_SysSts->BroadSts.AddOnBroadcastFirstRecvUpNodeFlag_QEMHS) 	UpNodeDataCopy_Lte21(RVS_PATH_SEL_BR1_EIMHS, SVC_NODE_QEiMHS, g_QEiMHSBroadSts);
		else																												UpNodeDataCopy_Lte21_Clear();
		////////////////////////////////////////////////////////////////////////
		//LTE08
			 if ((g_QiMHSBroadSts->BtsUse.Lte08 == _USE)   	&& g_SysSts->BroadSts.AddOnBroadcastFirstRecvUpNodeFlag_QMHS)	UpNodeDataCopy_Lte08(MhsInx, SVC_NODE_QiMHS,  g_QiMHSBroadSts);
		else if ((g_QEiMHSBroadSts->BtsUse.Lte08 == _USE) 	&& g_SysSts->BroadSts.AddOnBroadcastFirstRecvUpNodeFlag_QEMHS) 	UpNodeDataCopy_Lte08(RVS_PATH_SEL_BR1_EIMHS, SVC_NODE_QEiMHS, g_QEiMHSBroadSts);
		else																												UpNodeDataCopy_Lte08_Clear();
		////////////////////////////////////////////////////////////////////////
		//LTE18
			 if ((g_QiMHSBroadSts->BtsUse.Lte18 == _USE)   	&& g_SysSts->BroadSts.AddOnBroadcastFirstRecvUpNodeFlag_QMHS)	UpNodeDataCopy_Lte18(MhsInx, SVC_NODE_QiMHS,  g_QiMHSBroadSts);
		else if ((g_QEiMHSBroadSts->BtsUse.Lte18 == _USE) 	&& g_SysSts->BroadSts.AddOnBroadcastFirstRecvUpNodeFlag_QEMHS)  UpNodeDataCopy_Lte18(RVS_PATH_SEL_BR1_EIMHS, SVC_NODE_QEiMHS, g_QEiMHSBroadSts);
		else												 																UpNodeDataCopy_Lte18_Clear();
		////////////////////////////////////////////////////////////////////////
		////////////////////////////////////////////////////////////////////////
		//LTE 26 Data
			 if ((g_QiMHSBroadSts->BtsUse.Lte26 == _USE)   	&& g_SysSts->BroadSts.AddOnBroadcastFirstRecvUpNodeFlag_QMHS)	UpNodeDataCopy_Lte26(MhsInx, SVC_NODE_QiMHS,  g_QiMHSBroadSts);
		else if ((g_QEiMHSBroadSts->BtsUse.Lte26 == _USE) 	&& g_SysSts->BroadSts.AddOnBroadcastFirstRecvUpNodeFlag_QEMHS)  UpNodeDataCopy_Lte26(RVS_PATH_SEL_BR1_EIMHS, SVC_NODE_QEiMHS, g_QEiMHSBroadSts);
		else																												UpNodeDataCopy_Lte26_Clear();
	}
	else if (((ID.QSHS_QHUB >= 0x01) && (ID.QSHS_QHUB <= 0x08)) && 
			 ( ((ID.QSHS_QHUB_ID >= 1) && (ID.QSHS_QHUB_ID <= 3)) ||
			   ((ID.QSHS_QHUB_ID >= 9) && (ID.QSHS_QHUB_ID <= 11)) ) ) 			//QASHS-RO
	{
	
		//1.iSHS의 Broadcast Data에서 사용할 Data 유무 체크
		//2.iMHS의 Broadcast Data에서 사용할 Data 유무 체크
		//3.iEMHS의 Broadcast Data에서 사용할 Data 유무 체크
		//if ((ID.QSHS_QHUB >= 0x01) && (ID.QSHS_QHUB <= 0x08)) ID.QMHS %= (QMHS_BR_MAX+1);		//SHS ID 
			 if ((ID.QSHS_QHUB_ID >= 1) && (ID.QSHS_QHUB_ID <= 3)) ShsInx = ID.QSHS_QHUB_ID - 1;
		else 													   ShsInx = ID.QSHS_QHUB_ID - 9;

		MhsInx = ID.QSHS_QHUB_ID;
		ShsInx %= QSHS_QHUB_MAX;	//2016-08-08
		////////////////////////////////////////////////////////////////////////
		//2G 
		if ((g_QiSHSBroadSts[ShsInx].BtsUse._2G == _USE) && g_SysSts->BroadSts.AddOnBroadcastFirstRecvUpNodeFlag_QSHS[ShsInx])	
		{
			UpNodeDataCopy_2G(ID.QSHS_QHUB, SVC_NODE_QiSHS, &g_QiSHSBroadSts[ShsInx]);
		}
		else if ((g_QiMHSBroadSts->BtsUse._2G == _USE) && g_SysSts->BroadSts.AddOnBroadcastFirstRecvUpNodeFlag_QMHS)	
		{
			UpNodeDataCopy_2G(MhsInx, SVC_NODE_QiMHS, g_QiMHSBroadSts); 
		}
		else if ((g_QEiMHSBroadSts->BtsUse._2G == _USE) && g_SysSts->BroadSts.AddOnBroadcastFirstRecvUpNodeFlag_QEMHS)	 
		{
			UpNodeDataCopy_2G(ID.QSHS_QHUB, SVC_NODE_QEiMHS, g_QEiMHSBroadSts); 
		}
		else
		{
			UpNodeDataCopy_2G_Clear();
		}
		////////////////////////////////////////////////////////////////////////

		////////////////////////////////////////////////////////////////////////
		//3G 
		if ((g_QiSHSBroadSts[ShsInx].BtsUse._3G == _USE) && g_SysSts->BroadSts.AddOnBroadcastFirstRecvUpNodeFlag_QSHS[ShsInx])	
		{
			UpNodeDataCopy_3G(ID.QSHS_QHUB, SVC_NODE_QiSHS, &g_QiSHSBroadSts[ShsInx]);
		}
		else if ((g_QiMHSBroadSts->BtsUse._3G == _USE) && g_SysSts->BroadSts.AddOnBroadcastFirstRecvUpNodeFlag_QMHS)	
		{
			UpNodeDataCopy_3G(MhsInx, SVC_NODE_QiMHS, g_QiMHSBroadSts); 
		}
		else if ((g_QEiMHSBroadSts->BtsUse._3G == _USE) && g_SysSts->BroadSts.AddOnBroadcastFirstRecvUpNodeFlag_QEMHS)	 
		{
			UpNodeDataCopy_3G(ID.QSHS_QHUB, SVC_NODE_QEiMHS, g_QEiMHSBroadSts); 
		}
		else
		{
			UpNodeDataCopy_3G_Clear();
		}
		////////////////////////////////////////////////////////////////////////
#ifdef NEVER	//2016-10-18	
		////////////////////////////////////////////////////////////////////////
		//ExtExt3G 
		if ((g_QiSHSBroadSts[ShsInx].BtsUse.Ext3G == _USE) && g_SysSts->BroadSts.AddOnBroadcastFirstRecvUpNodeFlag_QSHS[ShsInx])	
		{
			UpNodeDataCopy_Ext3G(ID.QSHS_QHUB, SVC_NODE_QiSHS, &g_QiSHSBroadSts[ShsInx]);
		}
		else if ((g_QiMHSBroadSts->BtsUse.Ext3G == _USE) && g_SysSts->BroadSts.AddOnBroadcastFirstRecvUpNodeFlag_QMHS) 	
		{
			UpNodeDataCopy_Ext3G(ID.QSHS_QHUB, SVC_NODE_QiMHS, g_QiMHSBroadSts); 
		}
		else if ((g_QEiMHSBroadSts->BtsUse.Ext3G == _USE) && g_SysSts->BroadSts.AddOnBroadcastFirstRecvUpNodeFlag_QEMHS)	 
		{
			UpNodeDataCopy_Ext3G(ID.QSHS_QHUB, SVC_NODE_QEiMHS, g_QEiMHSBroadSts);	
		}
		else
		{
			UpNodeDataCopy_Ext3G_Clear();
		}
#endif /* NEVER */
		////////////////////////////////////////////////////////////////////////
		//LTE 2.1 Data
		if ((g_QiSHSBroadSts[ShsInx].BtsUse.Lte21 == _USE) 	&& g_SysSts->BroadSts.AddOnBroadcastFirstRecvUpNodeFlag_QSHS[ShsInx])	UpNodeDataCopy_Lte21(ID.QSHS_QHUB, SVC_NODE_QiSHS, &g_QiSHSBroadSts[ShsInx]);
		else if ((g_QiMHSBroadSts->BtsUse.Lte21 == _USE)  	&& g_SysSts->BroadSts.AddOnBroadcastFirstRecvUpNodeFlag_QMHS) 			UpNodeDataCopy_Lte21(MhsInx, SVC_NODE_QiMHS,  g_QiMHSBroadSts); 
		else if ((g_QEiMHSBroadSts->BtsUse.Lte21 == _USE) 	&& g_SysSts->BroadSts.AddOnBroadcastFirstRecvUpNodeFlag_QEMHS)	 		UpNodeDataCopy_Lte21(RVS_PATH_SEL_BR1_EIMHS, SVC_NODE_QEiMHS, g_QEiMHSBroadSts);
		else																														UpNodeDataCopy_Lte21_Clear();
		////////////////////////////////////////////////////////////////////////
		//LTE08
			 if ((g_QiSHSBroadSts[ShsInx].BtsUse.Lte08 == _USE) && g_SysSts->BroadSts.AddOnBroadcastFirstRecvUpNodeFlag_QSHS[ShsInx])	UpNodeDataCopy_Lte08(ID.QSHS_QHUB, SVC_NODE_QiSHS, &g_QiSHSBroadSts[ShsInx]);
		else if ((g_QiMHSBroadSts->BtsUse.Lte08 == _USE)  		&& g_SysSts->BroadSts.AddOnBroadcastFirstRecvUpNodeFlag_QMHS) 			UpNodeDataCopy_Lte08(MhsInx, SVC_NODE_QiMHS,  g_QiMHSBroadSts); 
		else if ((g_QEiMHSBroadSts->BtsUse.Lte08 == _USE) 		&& g_SysSts->BroadSts.AddOnBroadcastFirstRecvUpNodeFlag_QEMHS) 			UpNodeDataCopy_Lte08(RVS_PATH_SEL_BR1_EIMHS, SVC_NODE_QEiMHS, g_QEiMHSBroadSts);
		else																															UpNodeDataCopy_Lte08_Clear();
		////////////////////////////////////////////////////////////////////////
		//LTE18
			 if ((g_QiSHSBroadSts[ShsInx].BtsUse.Lte18 == _USE) && g_SysSts->BroadSts.AddOnBroadcastFirstRecvUpNodeFlag_QSHS[ShsInx])	UpNodeDataCopy_Lte18(ID.QSHS_QHUB, SVC_NODE_QiSHS, &g_QiSHSBroadSts[ShsInx]);
		else if ((g_QiMHSBroadSts->BtsUse.Lte18 == _USE)  		&& g_SysSts->BroadSts.AddOnBroadcastFirstRecvUpNodeFlag_QMHS) 			UpNodeDataCopy_Lte18(MhsInx, SVC_NODE_QiMHS,  g_QiMHSBroadSts); 
		else if ((g_QEiMHSBroadSts->BtsUse.Lte18 == _USE) 		&& g_SysSts->BroadSts.AddOnBroadcastFirstRecvUpNodeFlag_QEMHS) 			UpNodeDataCopy_Lte18(RVS_PATH_SEL_BR1_EIMHS, SVC_NODE_QEiMHS, g_QEiMHSBroadSts);
		else																															UpNodeDataCopy_Lte18_Clear();
		////////////////////////////////////////////////////////////////////////
		//LTE 26 Dat
			 if ((g_QiSHSBroadSts[ShsInx].BtsUse.Lte26 == _USE) && g_SysSts->BroadSts.AddOnBroadcastFirstRecvUpNodeFlag_QSHS[ShsInx])	UpNodeDataCopy_Lte26(ID.QSHS_QHUB, SVC_NODE_QiSHS, &g_QiSHSBroadSts[ShsInx]);
		else if ((g_QiMHSBroadSts->BtsUse.Lte26 == _USE)  		&& g_SysSts->BroadSts.AddOnBroadcastFirstRecvUpNodeFlag_QMHS) 			UpNodeDataCopy_Lte26(MhsInx, SVC_NODE_QiMHS, g_QiMHSBroadSts);
		else if ((g_QEiMHSBroadSts->BtsUse.Lte26 == _USE) 		&& g_SysSts->BroadSts.AddOnBroadcastFirstRecvUpNodeFlag_QEMHS) 			UpNodeDataCopy_Lte26(RVS_PATH_SEL_BR1_EIMHS, SVC_NODE_QEiMHS, g_QEiMHSBroadSts);
		else																															UpNodeDataCopy_Lte26_Clear();
		////////////////////////////////////////////////////////////////////////
	}


	//상위 Data Copy

	//QRO에서 해당 Path 미사용일 경우 FA OFF 처리.
	//상위 장비의 Path가 미사용일 경우 FA OFF 처리


	if ((g_IRoSts->CdmaUse == _USE) && (g_SysSts->BroadSts.FaOffFlag_2G == FALSE))
	{	
		{
			INT8U FA_2GData[6];

			memcpy(FA_2GData, (INT8U *)&g_UpNodeSts->FA_2G[0], 6);

			FA_2GData[1] = 0xFF;	// 미사용인 부분 OFF로 표시
			FA_2GData[2] = 0xFF;
			FA_2GData[4] = 0xFF;
			FA_2GData[5] = 0xFF;

			BitSet(FA_2GData[0], 2);
			BitSet(FA_2GData[0], 1);
			BitSet(FA_2GData[0], 0);
			BitSet(FA_2GData[3], 2);
			BitSet(FA_2GData[3], 1);
			BitSet(FA_2GData[3], 0);

			memcpy((INT8U *)&g_IRoSts->FA_2G[0], FA_2GData, 6);
		}

		memcpy((INT8U *)&g_IRoSts->CdmaFAPwr,	(INT8U *)&g_UpNodeSts->CdmaFAPwr, 8); 


		
		{
			//On : 0, Off: 1
			INT8U RssiFaData[3];
			INT8U EvdoFaLdOffData = 0x00;
			INT8U RssiFa = g_UpNodeSts->FA_2G[3];
		
			memset(RssiFaData, 0xFF, 3);	//전부 OFF,
		
			EvdoFaLdOffData = ~(g_UpNodeSts->EvdoFaLdOnOff[0]);
		
			if ((BitRead(RssiFa, 6) == ENABLE) && (BitRead(EvdoFaLdOffData, 6) == ENABLE))	BitRst(RssiFaData[0], 6);	//FA1
			else																			BitSet(RssiFaData[0], 6);
			if ((BitRead(RssiFa, 5) == ENABLE) && (BitRead(EvdoFaLdOffData, 5) == ENABLE))	BitRst(RssiFaData[0], 5);	//FA2
			else																			BitSet(RssiFaData[0], 5);
			if ((BitRead(RssiFa, 4) == ENABLE) && (BitRead(EvdoFaLdOffData, 4) == ENABLE))	BitRst(RssiFaData[0], 4);	//FA3
			else																			BitSet(RssiFaData[0], 4);
			if ((BitRead(RssiFa, 3) == ENABLE) && (BitRead(EvdoFaLdOffData, 3) == ENABLE))	BitRst(RssiFaData[0], 3);	//FA4
			else																			BitSet(RssiFaData[0], 3);
		
			memcpy((INT8U *)&g_IRoSts->RssiFa[0], (INT8U *)&RssiFaData[0], 3); 
		}

#ifdef NEVER
		if(memcmp((char *)&g_IRoSts->CurrFA_2G, (char *)&g_IRoSts->FA_2G, 6) != 0)	//0이면 같은 값.
		{
			memcpy((INT8U *)&g_IRoSts->CurrFA_2G, (INT8U *)&g_IRoSts->FA_2G, 6);
			for(i = 0; i < 6; i++) WriteEEprom(Bp_FA_2G + i, g_IRoSts->CurrFA_2G[i]);
		}

		if(memcmp((char *)&g_IRoSts->CurrEvdoFaLdOnOff, (char *)&g_IRoSts->EvdoFaLdOnOff, 3) != 0)	//0이면 같은 값.
		{
			memcpy((INT8U *)&g_IRoSts->CurrEvdoFaLdOnOff, (INT8U *)&g_IRoSts->EvdoFaLdOnOff, 3);
			for(i = 0; i < 3; i++) WriteEEprom(Bp_EvdoFaLdOnOff + i, g_IRoSts->CurrEvdoFaLdOnOff[i]);
		}
#endif /* NEVER */

	}
	else
	{
		memset((INT8U *)&g_IRoSts->FA_2G[0], 0xFF, 6);
		memset((INT8U *)&g_IRoSts->EvdoFaLdOnOff[0], 0xFF, 3);
		memset((INT8U *)&g_IRoSts->RssiFa[0], 0xFF, 3); 
		g_IRoSts->CdmaFAPwr._1FA[0] = 0xD3;
		g_IRoSts->CdmaFAPwr._1FA[1] = 00;
		g_IRoSts->CdmaFAPwr._2FA[0] = 0xD3;
		g_IRoSts->CdmaFAPwr._2FA[1] = 00;
		g_IRoSts->CdmaFAPwr._3FA[0] = 0xD3;
		g_IRoSts->CdmaFAPwr._3FA[1] = 00;
		g_IRoSts->CdmaFAPwr._4FA[0] = 0xD3;
		g_IRoSts->CdmaFAPwr._4FA[1] = 00;
	}	

	
	if ((g_IRoSts->WcdmaUse == _USE) && (g_SysSts->BroadSts.FaOffFlag_3G == FALSE))
	{	
		//2016-10-25	if (g_IRoSts->SectorModeUse._3G == SECTOR_MODE_3G_USE)
		//2016-10-25	{
		//2016-10-25		memcpy((INT8U *)&g_IRoSts->FA_3G[0], 	(INT8U *)&g_UpNodeSts->FA_Ext3G[0], 4); 
		//2016-10-25	}
		//2016-10-25	else
		//2016-10-25	{
			memcpy((INT8U *)&g_IRoSts->FA_3G[0], 	(INT8U *)&g_UpNodeSts->FA_3G[0], 4); 
		//2016-10-25	}
	}
	else
	{
		memset((INT8U *)&g_IRoSts->FA_3G[0], 0xFF, 4); 
	}

	g_IRoSts->BandSelect_Lte08 = g_UpNodeSts->BandSelect_Lte08;
	g_IRoSts->BandSelect_Lte18 = g_UpNodeSts->BandSelect_Lte18;

	if (g_IRoSts->CurrBandSelect_Lte08 != g_IRoSts->BandSelect_Lte08)
	{
		g_IRoSts->CurrBandSelect_Lte08 = g_IRoSts->BandSelect_Lte08;

		WriteEEprom(Bp_BandSelect_Lte08, g_IRoSts->CurrBandSelect_Lte08);

		Lte08CwFreqCtrl(g_IRoSts->BandSelect_Lte08);		//2018-11-06
		//2016-07-25	BandSelectChange = TRUE;
	}

	if (g_IRoSts->CurrBandSelect_Lte18 != g_IRoSts->BandSelect_Lte18)
	{
		g_IRoSts->CurrBandSelect_Lte18 = g_IRoSts->BandSelect_Lte18;

#ifdef NEVER
		//0x00 : 20M R Only, 	1650000 KHz
		//0x04: 10M+20M R,		1650000 KHz	
		//0x01 : 20M L Only, 	1645000 KHz
		//0x02 : 10M Only,	 	1645000 KHz
		//0x03: 10M+20M L,	 	1645000 KHz

		if ((g_IRoSts->CurrBandSelect_Lte18 == LTE18_BANDSEL_20M_R) || (g_IRoSts->CurrBandSelect_Lte18 == LTE18_BANDSEL_10_20M_R) || (g_IRoSts->CurrBandSelect_Lte18 == LTE18_BANDSEL_10M_L))
		{
			g_IRoSts->CurrAmpStsRx1PllFreq.Lte0A[0] = (BAND_A_RX_PLL1 >> 24) & 0xFF;
			g_IRoSts->CurrAmpStsRx1PllFreq.Lte0A[1] = (BAND_A_RX_PLL1 >> 16) & 0xFF;
			g_IRoSts->CurrAmpStsRx1PllFreq.Lte0A[2] = (BAND_A_RX_PLL1 >> 8) 	& 0xFF;
			g_IRoSts->CurrAmpStsRx1PllFreq.Lte0A[3] = (BAND_A_RX_PLL1 ) 		& 0xFF;

			g_IRoSts->CurrAmpStsRx1PllFreq.Lte1A[0] = (BAND_A_RX_PLL1 >> 24) & 0xFF;
			g_IRoSts->CurrAmpStsRx1PllFreq.Lte1A[1] = (BAND_A_RX_PLL1 >> 16) & 0xFF;
			g_IRoSts->CurrAmpStsRx1PllFreq.Lte1A[2] = (BAND_A_RX_PLL1 >> 8) 	& 0xFF;
			g_IRoSts->CurrAmpStsRx1PllFreq.Lte1A[3] = (BAND_A_RX_PLL1 ) 		& 0xFF;
		}
		else
		{
			g_IRoSts->CurrAmpStsRx1PllFreq.Lte0A[0] = (BAND_A_RX_PLL2 >> 24) & 0xFF;
			g_IRoSts->CurrAmpStsRx1PllFreq.Lte0A[1] = (BAND_A_RX_PLL2 >> 16) & 0xFF;
			g_IRoSts->CurrAmpStsRx1PllFreq.Lte0A[2] = (BAND_A_RX_PLL2 >> 8) 	& 0xFF;
			g_IRoSts->CurrAmpStsRx1PllFreq.Lte0A[3] = (BAND_A_RX_PLL2 ) 		& 0xFF;

			g_IRoSts->CurrAmpStsRx1PllFreq.Lte1A[0] = (BAND_A_RX_PLL2 >> 24) & 0xFF;
			g_IRoSts->CurrAmpStsRx1PllFreq.Lte1A[1] = (BAND_A_RX_PLL2 >> 16) & 0xFF;
			g_IRoSts->CurrAmpStsRx1PllFreq.Lte1A[2] = (BAND_A_RX_PLL2 >> 8) 	& 0xFF;
			g_IRoSts->CurrAmpStsRx1PllFreq.Lte1A[3] = (BAND_A_RX_PLL2 ) 		& 0xFF;

		}
		
		if (g_IRoSts->CurrBandSelect_Lte18 == BANDSEL_10M_L)
		{
			Lte18CwFreq[0] = (BAND_A_CW_PLL_10M_L >> 24) & 0xFF;
			Lte18CwFreq[1] = (BAND_A_CW_PLL_10M_L >> 16) & 0xFF;
			Lte18CwFreq[2] = (BAND_A_CW_PLL_10M_L >> 8)  & 0xFF;
			Lte18CwFreq[3] = (BAND_A_CW_PLL_10M_L ) 	    & 0xFF;
		}
		else if (g_IRoSts->CurrBandSelect_Lte18 == BANDSEL_20M_R)
		{

			Lte18CwFreq[0] = (BAND_A_CW_PLL_20M_R >> 24) & 0xFF;
			Lte18CwFreq[1] = (BAND_A_CW_PLL_20M_R >> 16) & 0xFF;
			Lte18CwFreq[2] = (BAND_A_CW_PLL_20M_R >> 8)  & 0xFF;
			Lte18CwFreq[3] = (BAND_A_CW_PLL_20M_R ) 	    & 0xFF;
		}	
		else //if (g_IRoSts->CurrBandSelect_Lte18 == BANDSEL_10M_R)
		{

			Lte18CwFreq[0] = (BAND_A_CW_PLL_10M_R >> 24) & 0xFF;
			Lte18CwFreq[1] = (BAND_A_CW_PLL_10M_R >> 16) & 0xFF;
			Lte18CwFreq[2] = (BAND_A_CW_PLL_10M_R >> 8)  & 0xFF;
			Lte18CwFreq[3] = (BAND_A_CW_PLL_10M_R ) 	    & 0xFF;
		}	

		if (g_IRoSts->Lte18SisoUse == _USE)
		{
			memcpy((INT8U *)&PauCtrl[PAU_LTE_A_S_INDEX]->Amp_TRxPath.Rx1PllFreq, (INT8U *)&g_IRoSts->CurrAmpStsRx1PllFreq.Lte0A[0], 4);

			memcpy((INT8U *)&PauCtrl[PAU_LTE_A_S_INDEX]->Amp_TRxPath.Cw0PllFreq, Lte18CwFreq, 4);
			memcpy((INT8U *)&PauCtrl[PAU_LTE_A_S_INDEX]->Amp_TRxPath.Cw1PllFreq, Lte18CwFreq, 4);

			PauCtrl[PAU_LTE_A_S_INDEX]->Amp_TRxPath.Cw0OnOff = Disable;	 
			PauCtrl[PAU_LTE_A_S_INDEX]->Amp_TRxPath.Cw1OnOff = Disable;	 

			PauCtrl[PAU_LTE_A_S_INDEX]->Amp_TRxPath.Flag.Rx1PllFreq = SET;
			
			PauCtrl[PAU_LTE_A_S_INDEX]->Amp_TRxPath.Flag.Cw0PllFreq = SET;
			PauCtrl[PAU_LTE_A_S_INDEX]->Amp_TRxPath.Flag.Cw1PllFreq = SET;

			PauCtrl[PAU_LTE_A_S_INDEX]->Amp_TRxPath.Flag.Cw0OnOff = SET;
			PauCtrl[PAU_LTE_A_S_INDEX]->Amp_TRxPath.Flag.Cw1OnOff = SET;

			// 2014-06-17
	//2015-03-17			if ((g_IRoSts->BandSelect_Lte18 == BANDSEL_10M_L) || (g_IRoSts->BandSelect_Lte18 == BANDSEL_20M_R))
			{
				PauCtrl[PAU_LTE_A_S_INDEX]->Amp_TRxPath.Rx0PathEn = Disable;		//10M
				PauCtrl[PAU_LTE_A_S_INDEX]->Amp_TRxPath.Flag.Rx0PathEn = SET;
				PauCtrl[PAU_LTE_A_S_INDEX]->Amp_TRxPath.Rx1PathEn = Enable;			//20M
				PauCtrl[PAU_LTE_A_S_INDEX]->Amp_TRxPath.Flag.Rx1PathEn = SET;

				g_IRoSts->CurrDrvRvsAmpOnOff_Lte18 = Enable;		//2015-03-17
				WriteEEprom(Bp_DrvRvsAmpOnOff_Lte18, Enable);	//2015-03-17
			}			
/*	//2015-03-17
			else 
			{
				PauCtrl[PAU_LTE_A_S_INDEX]->Amp_TRxPath.Rx0PathEn = Enable;
				PauCtrl[PAU_LTE_A_S_INDEX]->Amp_TRxPath.Flag.Rx0PathEn = SET;
				PauCtrl[PAU_LTE_A_S_INDEX]->Amp_TRxPath.Rx1PathEn = Disable;
				PauCtrl[PAU_LTE_A_S_INDEX]->Amp_TRxPath.Flag.Rx1PathEn = SET;

				g_IRoSts->CurrDrvRvsAmpOnOff_Lte181 = Enable;
				WriteEEprom(Bp_DrvRvsAmpOnOff_Lte181, Enable);
			}			
*/
		}

		if (g_IRoSts->Lte18MimoUse == _USE)
		{
			memcpy((INT8U *)&PauCtrl[PAU_LTE_A_M_INDEX]->Amp_TRxPath.Rx1PllFreq, (INT8U *)&g_IRoSts->CurrAmpStsRx1PllFreq.Lte1A[0], 4);

			memcpy((INT8U *)&PauCtrl[PAU_LTE_A_M_INDEX]->Amp_TRxPath.Cw0PllFreq, Lte18CwFreq, 4);
			memcpy((INT8U *)&PauCtrl[PAU_LTE_A_M_INDEX]->Amp_TRxPath.Cw1PllFreq, Lte18CwFreq, 4);
			PauCtrl[PAU_LTE_A_M_INDEX]->Amp_TRxPath.Cw0OnOff = Disable;  
			PauCtrl[PAU_LTE_A_M_INDEX]->Amp_TRxPath.Cw1OnOff = Disable;  

			PauCtrl[PAU_LTE_A_M_INDEX]->Amp_TRxPath.Flag.Rx1PllFreq = SET;

			PauCtrl[PAU_LTE_A_M_INDEX]->Amp_TRxPath.Flag.Cw0PllFreq = SET;
			PauCtrl[PAU_LTE_A_M_INDEX]->Amp_TRxPath.Flag.Cw1PllFreq = SET;

			PauCtrl[PAU_LTE_A_M_INDEX]->Amp_TRxPath.Flag.Cw0OnOff = SET;
			PauCtrl[PAU_LTE_A_M_INDEX]->Amp_TRxPath.Flag.Cw1OnOff = SET;

			// 2014-06-17
				//2015-03-17if ((g_IRoSts->BandSelect_Lte18 == BANDSEL_10M_L) || (g_IRoSts->BandSelect_Lte18 == BANDSEL_20M_R))
			{
				PauCtrl[PAU_LTE_A_M_INDEX]->Amp_TRxPath.Rx0PathEn = Disable;
				PauCtrl[PAU_LTE_A_M_INDEX]->Amp_TRxPath.Flag.Rx0PathEn = SET;
				PauCtrl[PAU_LTE_A_M_INDEX]->Amp_TRxPath.Rx1PathEn = Enable;
				PauCtrl[PAU_LTE_A_M_INDEX]->Amp_TRxPath.Flag.Rx1PathEn = SET;

				g_IRoSts->CurrDrvRvsDivAmpOnOff_Lte18 = Enable;			//2015-03-17
				WriteEEprom(Bp_DrvRvsDivAmpOnOff_Lte18, Enable);			//2015-03-17
				
			}			
/*
			else 
			{
				PauCtrl[PAU_LTE_A_M_INDEX]->Amp_TRxPath.Rx0PathEn = Enable;
				PauCtrl[PAU_LTE_A_M_INDEX]->Amp_TRxPath.Flag.Rx0PathEn = SET;
				PauCtrl[PAU_LTE_A_M_INDEX]->Amp_TRxPath.Rx1PathEn = Disable;
				PauCtrl[PAU_LTE_A_M_INDEX]->Amp_TRxPath.Flag.Rx1PathEn = SET;

				g_IRoSts->CurrDrvRvsDivAmpOnOff_Lte181 = Enable;
				WriteEEprom(Bp_DrvRvsDivAmpOnOff_Lte181, Enable);

			}				
*/
		}

		for ( i = 0 ; i < 4; i++)
		{
			WriteEEprom(CurrAmpStsRx1PllFreqLte0ABp + i, g_IRoSts->CurrAmpStsRx1PllFreq.Lte0A[i]);
			WriteEEprom(CurrAmpStsRx1PllFreqLte1ABp + i, g_IRoSts->CurrAmpStsRx1PllFreq.Lte1A[i]);
		}
#endif 
		
		WriteEEprom(Bp_BandSelect_Lte18, g_IRoSts->CurrBandSelect_Lte18);
//2016-07-29		BandSelectChange = TRUE;

#if 0

		//LTE-A Band 변경시 Rvs 사전 진단 기능 LTE-A Alarm Clear
		g_IRoSts->RvsMDLSelfTestResult.Lte0A1 = Normal;
		g_IRoSts->RvsMDLSelfTestResult.Lte0A2 = Normal;
		g_IRoSts->RvsMDLSelfTestResult.Lte1A1 = Normal;
		g_IRoSts->RvsMDLSelfTestResult.Lte1A2 = Normal;

		WriteEEprom(Bp_RvsMDLSelfTestResult, g_IRoSts->RvsMDLSelfTestResult.Data);
		if (g_IRoSts->RvsMDLSelfTestResult.Data == 0x00)		//전부 Normal이면
		{
			g_IRoSts->RvsMDLSelfTestResult.Result = RVS_SELF_RESULT_COMPLETE;
			WriteEEprom(Bp_RvsMDLSelfTestResult+2, g_IRoSts->RvsMDLSelfTestResult.Result);
		}
#endif 
				
	}

	if (NewDtuVersion() == TRUE) //2021-09-24 : 10-15
		g_IRoSts->BandSelect_Lte21 = g_UpNodeSts->BandSelect_Lte21;

	if ( (g_IRoSts->CurrBandSelect_Lte21 != g_IRoSts->BandSelect_Lte21) && (NewDtuVersion() == TRUE) )	//2021-09-24 : 10-15
	{
		g_IRoSts->CurrBandSelect_Lte21 = g_IRoSts->BandSelect_Lte21;
		WriteEEprom(Bp_BandSelect_Lte21, g_IRoSts->BandSelect_Lte21);
//		BandSelectChange = TRUE;

		Lte21CwFreqCtrl(g_IRoSts->BandSelect_Lte21);

		CWAllOff();
#if 0	//2016-08-11

		if (g_IRoSts->Lte21FwdPathSel == DL_SWITCHING)
		{
			g_OduCtrl->FAAlocation_3G = FA3G_LOC_4FA_SISO;
		}
		else
		{
			g_OduCtrl->FAAlocation_3G = ReadEEprom(Bp_FAAlocation_3G);
						
			if ((g_IRoSts->BandSelect_Lte21 == LTE21_BANDSEL_10M_L) || (g_IRoSts->BandSelect_Lte21 == LTE21_BANDSEL_10M_R))
			{
				//x
			}
			else		//10M X
			{
				if ((g_OduCtrl->FAAlocation_3G == FA3G_LOC_4FA_SISO) || (g_OduCtrl->FAAlocation_3G == FA3G_LOC_4FA_MIMO))
				{
					//x
				}
				else
				{
					g_OduCtrl->FAAlocation_3G = FA3G_LOC_4FA_SISO;
					//g_OduCtrl->Flag.FAAlocation_3G = SET;
				}
			}
		}

		g_OduCtrl->Flag.FAAlocation_3G = SET;
#endif 
		
	}

	//fw_dbgf( D_COM_CK, "g_UpNodeSts->BandSelect_Lte26[%d]\n", g_UpNodeSts->BandSelect_Lte26);
	
	g_IRoSts->BandSelect_Lte26 = g_UpNodeSts->BandSelect_Lte26;

	if (g_IRoSts->CurrBandSelect_Lte26 != g_IRoSts->BandSelect_Lte26)
	{
		g_IRoSts->CurrBandSelect_Lte26 = g_IRoSts->BandSelect_Lte26;
		WriteEEprom(Bp_BandSelect_Lte26, g_IRoSts->BandSelect_Lte26);
//		BandSelectChange = TRUE;
		if (g_IRoSts->BandSelect_Lte26 == LTE26_BANDSEL_20M_10M)
		{
			g_SysSts->AmpSts.BandSelAmpEnter[PAU_LTE26_S_PATH_INX] = DISABLE;
			g_SysSts->AmpSts.BandSelAmpEnter[PAU_LTE26_M_PATH_INX] = DISABLE;
			g_SysSts->AmpSts.BandSelAmpEnter[PAU_LTE26_10M_S_PATH_INX] = DISABLE;
			g_SysSts->AmpSts.BandSelAmpEnter[PAU_LTE26_10M_M_PATH_INX] = DISABLE;
			sys_sleep(500);
			
			//20M ON
			if (Get_EsgModeSts(PAU_LTE26_S_INX) != TRUE)	//2025 pncr 26-01-14
			{
				g_PauCtrl[PAU_LTE26_S_INX].Amp_TRxPath.Rx0PathEn = AmpEepRomRead(Bp_DrvRvsAmpOnOff_Lte26_20M_S);	//2020-09-24		ReadEEprom(Bp_DrvRvsAmpOnOff_Lte26_20M_S);
				g_PauCtrl[PAU_LTE26_S_INX].Amp_TRxPath.Flag.Rx0PathEn = AmpUseFlagReturnFunc(PAU_LTE26_S_INX);
			}
			if (Get_EsgModeSts(PAU_LTE26_M_INX) != TRUE)	//2025 pncr 26-01-14
			{
				g_PauCtrl[PAU_LTE26_M_INX].Amp_TRxPath.Rx0PathEn = AmpEepRomRead(Bp_DrvRvsAmpOnOff_Lte26_20M_M);	//2020-09-24		ReadEEprom(Bp_DrvRvsAmpOnOff_Lte26_20M_M);
				g_PauCtrl[PAU_LTE26_M_INX].Amp_TRxPath.Flag.Rx0PathEn = AmpUseFlagReturnFunc(PAU_LTE26_M_INX);
			}
			
			//10M ON
			if (Get_EsgModeSts(PAU_LTE26_S_INX) != TRUE)	//2025 pncr 26-01-14
			{
				g_PauCtrl[PAU_LTE26_S_INX].Amp_TRxPath.Rx1PathEn = AmpEepRomRead(Bp_DrvRvsAmpOnOff_Lte26_10M_S);	//2020-09-24		ReadEEprom(Bp_DrvRvsAmpOnOff_Lte26_10M_S);
				g_PauCtrl[PAU_LTE26_S_INX].Amp_TRxPath.Flag.Rx1PathEn = AmpUseFlagReturnFunc(PAU_LTE26_S_INX);
			}	
			if (Get_EsgModeSts(PAU_LTE26_M_INX) != TRUE)	//2025 pncr 26-01-14
			{
				g_PauCtrl[PAU_LTE26_M_INX].Amp_TRxPath.Rx1PathEn = AmpEepRomRead(Bp_DrvRvsAmpOnOff_Lte26_10M_M);	//2020-09-24		ReadEEprom(Bp_DrvRvsAmpOnOff_Lte26_10M_M);
				g_PauCtrl[PAU_LTE26_M_INX].Amp_TRxPath.Flag.Rx1PathEn = AmpUseFlagReturnFunc(PAU_LTE26_M_INX);
			}
		}
		else if (g_IRoSts->BandSelect_Lte26 == LTE26_BANDSEL_20M)
		{
			g_SysSts->AmpSts.BandSelAmpEnter[PAU_LTE26_S_PATH_INX] = DISABLE;
			g_SysSts->AmpSts.BandSelAmpEnter[PAU_LTE26_M_PATH_INX] = DISABLE;
			g_SysSts->AmpSts.BandSelAmpEnter[PAU_LTE26_10M_S_PATH_INX] = ENABLE;
			g_SysSts->AmpSts.BandSelAmpEnter[PAU_LTE26_10M_M_PATH_INX] = ENABLE;
			sys_sleep(500);
			
			//20M ON
			if (Get_EsgModeSts(PAU_LTE26_S_INX) != TRUE)	//2025 pncr 26-01-14
			{
				g_PauCtrl[PAU_LTE26_S_INX].Amp_TRxPath.Rx0PathEn = AmpEepRomRead(Bp_DrvRvsAmpOnOff_Lte26_20M_S);	//2020-09-24		ReadEEprom(Bp_DrvRvsAmpOnOff_Lte26_20M_S);
				g_PauCtrl[PAU_LTE26_S_INX].Amp_TRxPath.Flag.Rx0PathEn = AmpUseFlagReturnFunc(PAU_LTE26_S_INX);
			}
			if (Get_EsgModeSts(PAU_LTE26_M_INX) != TRUE)	//2025 pncr 26-01-14
			{
				g_PauCtrl[PAU_LTE26_M_INX].Amp_TRxPath.Rx0PathEn = AmpEepRomRead(Bp_DrvRvsAmpOnOff_Lte26_20M_M);	//2020-09-24		ReadEEprom(Bp_DrvRvsAmpOnOff_Lte26_20M_M);
				g_PauCtrl[PAU_LTE26_M_INX].Amp_TRxPath.Flag.Rx0PathEn = AmpUseFlagReturnFunc(PAU_LTE26_M_INX);
			}			
			//10M OFF
			g_PauCtrl[PAU_LTE26_S_INX].Amp_TRxPath.Rx1PathEn = DISABLE;
			g_PauCtrl[PAU_LTE26_S_INX].Amp_TRxPath.Flag.Rx1PathEn = AmpUseFlagReturnFunc(PAU_LTE26_S_INX);
			g_PauCtrl[PAU_LTE26_M_INX].Amp_TRxPath.Rx1PathEn = DISABLE;
			g_PauCtrl[PAU_LTE26_M_INX].Amp_TRxPath.Flag.Rx1PathEn = AmpUseFlagReturnFunc(PAU_LTE26_M_INX);
		}
		else if (g_IRoSts->BandSelect_Lte26 == LTE26_BANDSEL_10M)
		{
			g_SysSts->AmpSts.BandSelAmpEnter[PAU_LTE26_S_PATH_INX] = ENABLE;
			g_SysSts->AmpSts.BandSelAmpEnter[PAU_LTE26_M_PATH_INX] = ENABLE;
			g_SysSts->AmpSts.BandSelAmpEnter[PAU_LTE26_10M_S_PATH_INX] = DISABLE;
			g_SysSts->AmpSts.BandSelAmpEnter[PAU_LTE26_10M_M_PATH_INX] = DISABLE;
			sys_sleep(500);
		
			//20M OFF
			g_PauCtrl[PAU_LTE26_S_INX].Amp_TRxPath.Rx0PathEn = DISABLE;
			g_PauCtrl[PAU_LTE26_S_INX].Amp_TRxPath.Flag.Rx0PathEn = AmpUseFlagReturnFunc(PAU_LTE26_S_INX);
			g_PauCtrl[PAU_LTE26_M_INX].Amp_TRxPath.Rx0PathEn = DISABLE;
			g_PauCtrl[PAU_LTE26_M_INX].Amp_TRxPath.Flag.Rx0PathEn = AmpUseFlagReturnFunc(PAU_LTE26_M_INX);
			//10M ON
			if (Get_EsgModeSts(PAU_LTE26_S_INX) != TRUE)	//2025 pncr 26-01-14
			{
				g_PauCtrl[PAU_LTE26_S_INX].Amp_TRxPath.Rx1PathEn = AmpEepRomRead(Bp_DrvRvsAmpOnOff_Lte26_10M_S);	//2020-09-24		ReadEEprom(Bp_DrvRvsAmpOnOff_Lte26_10M_S);
				g_PauCtrl[PAU_LTE26_S_INX].Amp_TRxPath.Flag.Rx1PathEn = AmpUseFlagReturnFunc(PAU_LTE26_S_INX);
			}	
			if (Get_EsgModeSts(PAU_LTE26_M_INX) != TRUE)	//2025 pncr 26-01-14
			{
				g_PauCtrl[PAU_LTE26_M_INX].Amp_TRxPath.Rx1PathEn = AmpEepRomRead(Bp_DrvRvsAmpOnOff_Lte26_10M_M);	//2020-09-24		ReadEEprom(Bp_DrvRvsAmpOnOff_Lte26_10M_M);
				g_PauCtrl[PAU_LTE26_M_INX].Amp_TRxPath.Flag.Rx1PathEn = AmpUseFlagReturnFunc(PAU_LTE26_M_INX);
			}		}

		
	}


	//PCI
	for (i = 0; i < 2; i++)
	{
		g_IRoSts->Pci_Lte08[i] 		= g_UpNodeSts->Pci_Lte08[i];
		g_IRoSts->Pci_Lte18[i] 		= g_UpNodeSts->Pci_Lte18[i];
		g_IRoSts->Pci_Lte21[i] 		= g_UpNodeSts->Pci_Lte21[i];

		//2016-10-25	if (g_IRoSts->SectorModeUse._3G == _USE) g_IRoSts->Psc_3G[i] = g_UpNodeSts->Psc_Ext3G[i];
		//2016-10-25	else 									 
		g_IRoSts->Psc_3G[i] = g_UpNodeSts->Psc_3G[i];
		

		g_IRoSts->Pci_Lte26_20M[i] 	= g_UpNodeSts->Pci_Lte26_20M[i];		
		g_IRoSts->Pci_Lte26_10M[i] 	= g_UpNodeSts->Pci_Lte26_10M[i];		
	}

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
			g_IRoSts->IRoAlm.Pp2sSignalSts = (g_IRoSts->Pp2sSignalSts);
			if (g_IRoSts->LBSLDOffReason == 0x02) 	//사용자 제어시는 Normal 처리
			{
				g_IRoSts->IRoAlm.LbsLDOff = NORMAL;
			}
			else g_IRoSts->IRoAlm.LbsLDOff = (g_IRoSts->LBSLDOff);
		}
	}
	else
	{
		g_IRoSts->IRoAlm.LbsLDOff = NORMAL;
		g_IRoSts->IRoAlm.Pp2sSignalSts = NORMAL;
	}


	//2017-03-13 Rvs Self Test Gain Amp Use Check
	if (AmpUseFlagReturnFunc(PAU_WLTE21_S_INX) != _USE)
	{
		g_IRoSts->RvsMDLSelfTestGainResult.WLte21_S = RVS_SELF_UNUSE; 
	}
	if (AmpUseFlagReturnFunc(PAU_2G_LTE08_S_INX) != _USE)
	{
		g_IRoSts->RvsMDLSelfTestGainResult._2G_Lte08_S = RVS_SELF_UNUSE; 
	}	
	if (AmpUseFlagReturnFunc(PAU_LTE18_S_INX) != _USE)
	{
		g_IRoSts->RvsMDLSelfTestGainResult.Lte18_S = RVS_SELF_UNUSE; 
	}	
	if (AmpUseFlagReturnFunc(PAU_LTE26_S_INX) != _USE)
	{
		g_IRoSts->RvsMDLSelfTestGainResult.Lte26_20M_S = RVS_SELF_UNUSE; 
		g_IRoSts->RvsMDLSelfTestGainResult.Lte26_10M_S = RVS_SELF_UNUSE; 
	}		
	
	if (AmpUseFlagReturnFunc(PAU_WLTE21_M_INX) != _USE)
	{
		g_IRoSts->RvsMDLSelfTestGainResult.WLte21_M = RVS_SELF_UNUSE; 
	}
	if (AmpUseFlagReturnFunc(PAU_LTE08_M_INX	) != _USE)
	{
		g_IRoSts->RvsMDLSelfTestGainResult.Lte08_M = RVS_SELF_UNUSE; 
	}	
	if (AmpUseFlagReturnFunc(PAU_LTE18_M_INX) != _USE)
	{
		g_IRoSts->RvsMDLSelfTestGainResult.Lte18_M = RVS_SELF_UNUSE; 
	}	
	if (AmpUseFlagReturnFunc(PAU_LTE26_M_INX) != _USE)
	{
		g_IRoSts->RvsMDLSelfTestGainResult.Lte26_20M_M = RVS_SELF_UNUSE; 
		g_IRoSts->RvsMDLSelfTestGainResult.Lte26_10M_M = RVS_SELF_UNUSE; 
	}	
	//

}

//2018-11-06 CW Freq

void Lte08CwFreqCtrl(INT8U BandSel)
{
	INT8U Lte08Freq[4] = {0x00, 0x00, 0x00, 0x00};
	INT8U CtrlFlag_Lte08 = FALSE;		
	INT8U i = 0;


	if (DebugCheckFunc(DEBUG_3TH_LTE21_CW_FREQ_CTRL, DEBUG_2ND_TX_ENABLE))
	{
		fw_dbgfl( D_INFO, VT_BLUE "BandSel[%d]\n" VT_END, BandSel);	
	}		
	
	switch(BandSel)
	{
		case LTE08_BANDSEL_15M:
			Lte08Freq[0] = (LTE08_CW_FREQ_831_5MHZ >> 24) & 0xFF;	
			Lte08Freq[1] = (LTE08_CW_FREQ_831_5MHZ >> 16) & 0xFF;	
			Lte08Freq[2] = (LTE08_CW_FREQ_831_5MHZ >>  8) & 0xFF;	
			Lte08Freq[3] = (LTE08_CW_FREQ_831_5MHZ      ) & 0xFF;	
			CtrlFlag_Lte08 = TRUE;
		break;

		case LTE08_BANDSEL_10M:
			Lte08Freq[0] = (LTE08_CW_FREQ_834MHZ >> 24) & 0xFF;	
			Lte08Freq[1] = (LTE08_CW_FREQ_834MHZ >> 16) & 0xFF;	
			Lte08Freq[2] = (LTE08_CW_FREQ_834MHZ >>  8) & 0xFF;	
			Lte08Freq[3] = (LTE08_CW_FREQ_834MHZ      ) & 0xFF;	
			CtrlFlag_Lte08 = TRUE;
		break;

		default:
			CtrlFlag_Lte08 = FALSE;	
		break;
	}



	if (CtrlFlag_Lte08 == TRUE)
	{
		if (DebugCheckFunc(DEBUG_3TH_LTE21_CW_FREQ_CTRL, DEBUG_2ND_TX_ENABLE))
		{
			fw_dbgfl( D_INFO, VT_BLUE "Lte08Freq[0x%x][0x%x][0x%x][0x%x]\n" VT_END, Lte08Freq[0], Lte08Freq[1], Lte08Freq[2], Lte08Freq[3]);
		}	

		if (CtrlFlag_Lte08 == TRUE)	
		{
			memcpy((INT8U *)&g_IRoSts->CWFreq_Lte08_S[0], (INT8U *)&Lte08Freq[0], 4);
			memcpy((INT8U *)&g_IRoSts->CWFreq_Lte08_M[0], (INT8U *)&Lte08Freq[0], 4);
		}

		for ( i = 0; i < 4; i++)
		{
			if (CtrlFlag_Lte08 == TRUE)	
			{
				WriteEEprom((Bp_CWFreq_Lte08_S + i), Lte08Freq[i]);
				WriteEEprom((Bp_CWFreq_Lte08_M + i), Lte08Freq[i]);
			}
		}
	}
}


void Lte21CwFreqCtrl(INT8U BandSel)
{
	INT8U Lte21Freq[4] = {0x00, 0x00, 0x00, 0x00};
	INT8U WcdmaFreq[4] = {0x00, 0x00, 0x00, 0x00};
	INT8U  CtrlFlag_Lte21 = FALSE;		//2017-04-25 CW Freq
	INT8U  CtrlFlag_3G = FALSE;			//2017-04-25 CW Freq 
	INT8U  i = 0;


	if (DebugCheckFunc(DEBUG_3TH_LTE21_CW_FREQ_CTRL, DEBUG_2ND_TX_ENABLE))
	{
		fw_dbgf( D_INFO, VT_BLUE "BandSel[%d]\n" VT_END, BandSel);	
	}		
	
	switch(BandSel)
	{
#ifdef NEVER	//2017-04-25 CW Freq	 
		case LTE21_BANDSEL_10M_L:
			Lte21Freq[0] = (LTE21_CW_FREQ_1935MHZ   >> 24) & 0xFF;
			Lte21Freq[1] = (LTE21_CW_FREQ_1935MHZ   >> 16) & 0xFF;
			Lte21Freq[2] = (LTE21_CW_FREQ_1935MHZ   >>  8) & 0xFF;
			Lte21Freq[3] = (LTE21_CW_FREQ_1935MHZ        ) & 0xFF;
			
			WcdmaFreq[0] = (WCDMA_CW_FREQ_1950_2MHZ >> 24) & 0xFF;
			WcdmaFreq[1] = (WCDMA_CW_FREQ_1950_2MHZ >> 16) & 0xFF;
			WcdmaFreq[2] = (WCDMA_CW_FREQ_1950_2MHZ >>  8) & 0xFF;
			WcdmaFreq[3] = (WCDMA_CW_FREQ_1950_2MHZ      ) & 0xFF;

			CtrlFlag = TRUE;
		break;

		case LTE21_BANDSEL_15M_L:
			Lte21Freq[0] = (LTE21_CW_FREQ_1937_5MHZ >> 24) & 0xFF;
			Lte21Freq[1] = (LTE21_CW_FREQ_1937_5MHZ >> 16) & 0xFF;
			Lte21Freq[2] = (LTE21_CW_FREQ_1937_5MHZ >>  8) & 0xFF;
			Lte21Freq[3] = (LTE21_CW_FREQ_1937_5MHZ      ) & 0xFF;
			
			WcdmaFreq[0] = (WCDMA_CW_FREQ_1950_2MHZ >> 24) & 0xFF;
			WcdmaFreq[1] = (WCDMA_CW_FREQ_1950_2MHZ >> 16) & 0xFF;
			WcdmaFreq[2] = (WCDMA_CW_FREQ_1950_2MHZ >>  8) & 0xFF;
			WcdmaFreq[3] = (WCDMA_CW_FREQ_1950_2MHZ      ) & 0xFF;

			CtrlFlag = TRUE;
		break;
#endif /* NEVER */

		case LTE21_BANDSEL_20M_L:
		case LTE21_BANDSEL_20M_R:	//2017-04-25 CW Freq
			Lte21Freq[0] = (LTE21_CW_FREQ_1950MHZ >> 24) & 0xFF;	//2017-04-25 CW Freq		(LTE21_CW_FREQ_1940MHZ >> 24) & 0xFF;
			Lte21Freq[1] = (LTE21_CW_FREQ_1950MHZ >> 16) & 0xFF;	//2017-04-25 CW Freq		(LTE21_CW_FREQ_1940MHZ >> 16) & 0xFF;
			Lte21Freq[2] = (LTE21_CW_FREQ_1950MHZ >>  8) & 0xFF;	//2017-04-25 CW Freq		(LTE21_CW_FREQ_1940MHZ >>  8) & 0xFF;
			Lte21Freq[3] = (LTE21_CW_FREQ_1950MHZ      ) & 0xFF;	//2017-04-25 CW Freq		(LTE21_CW_FREQ_1940MHZ      ) & 0xFF;
			
			//2017-04-25 CW Freq WCDMA UNUSE	WcdmaFreq[0] = (WCDMA_CW_FREQ_1955MHZ >> 24) & 0xFF;
			//2017-04-25 CW Freq WCDMA UNUSE	WcdmaFreq[1] = (WCDMA_CW_FREQ_1955MHZ >> 16) & 0xFF;
			//2017-04-25 CW Freq WCDMA UNUSE	WcdmaFreq[2] = (WCDMA_CW_FREQ_1955MHZ >>  8) & 0xFF;
			//2017-04-25 CW Freq WCDMA UNUSE	WcdmaFreq[3] = (WCDMA_CW_FREQ_1955MHZ      ) & 0xFF;

			CtrlFlag_Lte21 = TRUE;	//2017-04-25 CW Freq
			CtrlFlag_3G = FALSE;	//2017-04-25 CW Freq 
		break;

#if 1	//2016-08-27 
		case LTE21_BANDSEL_10M_R:
			Lte21Freq[0] = (LTE21_CW_FREQ_1945MHZ >> 24) & 0xFF;
			Lte21Freq[1] = (LTE21_CW_FREQ_1945MHZ >> 16) & 0xFF;
			Lte21Freq[2] = (LTE21_CW_FREQ_1945MHZ >>  8) & 0xFF;
			Lte21Freq[3] = (LTE21_CW_FREQ_1945MHZ      ) & 0xFF;
			
			WcdmaFreq[0] = (WCDMA_CW_FREQ_1955MHZ >> 24) & 0xFF;
			WcdmaFreq[1] = (WCDMA_CW_FREQ_1955MHZ >> 16) & 0xFF;
			WcdmaFreq[2] = (WCDMA_CW_FREQ_1955MHZ >>  8) & 0xFF;
			WcdmaFreq[3] = (WCDMA_CW_FREQ_1955MHZ      ) & 0xFF;

			CtrlFlag_Lte21 = TRUE;	//2017-04-25 CW Freq
			CtrlFlag_3G = TRUE;	//2017-04-25 CW Freq 
		break;
#endif /* NEVER */
#if 0	//2016-08-27 
		case LTE21_BANDSEL_10M_R:
			Lte21Freq[0] = (LTE21_CW_FREQ_1955MHZ   >> 24) & 0xFF;
			Lte21Freq[1] = (LTE21_CW_FREQ_1955MHZ   >> 16) & 0xFF;
			Lte21Freq[2] = (LTE21_CW_FREQ_1955MHZ   >>  8) & 0xFF;
			Lte21Freq[3] = (LTE21_CW_FREQ_1955MHZ        ) & 0xFF;
			
			WcdmaFreq[0] = (WCDMA_CW_FREQ_1940_3MHZ >> 24) & 0xFF;
			WcdmaFreq[1] = (WCDMA_CW_FREQ_1940_3MHZ >> 16) & 0xFF;
			WcdmaFreq[2] = (WCDMA_CW_FREQ_1940_3MHZ >>  8) & 0xFF;
			WcdmaFreq[3] = (WCDMA_CW_FREQ_1940_3MHZ      ) & 0xFF;

			CtrlFlag = TRUE;
		break;
#endif

#ifdef NEVER	//2017-04-25 CW Freq 
		case LTE21_BANDSEL_15M_R:
			Lte21Freq[0] = (LTE21_CW_FREQ_1952_5MHZ >> 24) & 0xFF;
			Lte21Freq[1] = (LTE21_CW_FREQ_1952_5MHZ >> 16) & 0xFF;
			Lte21Freq[2] = (LTE21_CW_FREQ_1952_5MHZ >>  8) & 0xFF;
			Lte21Freq[3] = (LTE21_CW_FREQ_1952_5MHZ      ) & 0xFF;
			
			WcdmaFreq[0] = (WCDMA_CW_FREQ_1940_3MHZ >> 24) & 0xFF;
			WcdmaFreq[1] = (WCDMA_CW_FREQ_1940_3MHZ >> 16) & 0xFF;
			WcdmaFreq[2] = (WCDMA_CW_FREQ_1940_3MHZ >>  8) & 0xFF;
			WcdmaFreq[3] = (WCDMA_CW_FREQ_1940_3MHZ      ) & 0xFF;

			CtrlFlag = TRUE;
		break;
#endif /* NEVER */

#ifdef NEVER	//2017-04-25 CW Freq 
		case LTE21_BANDSEL_20M_R:
			Lte21Freq[0] = (LTE21_CW_FREQ_1950MHZ   >> 24) & 0xFF;
			Lte21Freq[1] = (LTE21_CW_FREQ_1950MHZ   >> 16) & 0xFF;
			Lte21Freq[2] = (LTE21_CW_FREQ_1950MHZ   >>  8) & 0xFF;
			Lte21Freq[3] = (LTE21_CW_FREQ_1950MHZ        ) & 0xFF;
			
			WcdmaFreq[0] = (WCDMA_CW_FREQ_1935_3MHZ >> 24) & 0xFF;
			WcdmaFreq[1] = (WCDMA_CW_FREQ_1935_3MHZ >> 16) & 0xFF;
			WcdmaFreq[2] = (WCDMA_CW_FREQ_1935_3MHZ >>  8) & 0xFF;
			WcdmaFreq[3] = (WCDMA_CW_FREQ_1935_3MHZ      ) & 0xFF;

			CtrlFlag = TRUE;
		break;		
#endif /* NEVER */

		case LTE21_BANDSEL_15M:	//2017-04-25 CW Freq
			Lte21Freq[0] = (LTE21_CW_FREQ_1947_5MHZ >> 24) & 0xFF;		//2018-11-06	(LTE21_CW_FREQ_1947MHZ   >> 24) & 0xFF;
			Lte21Freq[1] = (LTE21_CW_FREQ_1947_5MHZ >> 16) & 0xFF;		//2018-11-06	(LTE21_CW_FREQ_1947MHZ   >> 16) & 0xFF;
			Lte21Freq[2] = (LTE21_CW_FREQ_1947_5MHZ >>  8) & 0xFF;		//2018-11-06	(LTE21_CW_FREQ_1947MHZ   >>  8) & 0xFF;
			Lte21Freq[3] = (LTE21_CW_FREQ_1947_5MHZ      ) & 0xFF;		//2018-11-06	(LTE21_CW_FREQ_1947MHZ        ) & 0xFF;
			
			WcdmaFreq[0] = (WCDMA_CW_FREQ_1957_4MHZ >> 24) & 0xFF;			
			WcdmaFreq[1] = (WCDMA_CW_FREQ_1957_4MHZ >> 16) & 0xFF;
			WcdmaFreq[2] = (WCDMA_CW_FREQ_1957_4MHZ >>  8) & 0xFF;
			WcdmaFreq[3] = (WCDMA_CW_FREQ_1957_4MHZ      ) & 0xFF;

			CtrlFlag_Lte21 = TRUE;	//2017-04-25 CW Freq
			CtrlFlag_3G = TRUE;		//2017-04-25 CW Freq
		break;				
#if 1	//2021-02-22 2.1G
		case LTE21_BANDSEL_5M_R_CASE_I:
			Lte21Freq[0] = (LTE21_CW_FREQ_1952_5MHZ >> 24) & 0xFF;
			Lte21Freq[1] = (LTE21_CW_FREQ_1952_5MHZ >> 16) & 0xFF;
			Lte21Freq[2] = (LTE21_CW_FREQ_1952_5MHZ >>  8) & 0xFF;
			Lte21Freq[3] = (LTE21_CW_FREQ_1952_5MHZ      ) & 0xFF;
			
			WcdmaFreq[0] = (WCDMA_CW_FREQ_1957_4MHZ >> 24) & 0xFF;			
			WcdmaFreq[1] = (WCDMA_CW_FREQ_1957_4MHZ >> 16) & 0xFF;
			WcdmaFreq[2] = (WCDMA_CW_FREQ_1957_4MHZ >>  8) & 0xFF;
			WcdmaFreq[3] = (WCDMA_CW_FREQ_1957_4MHZ      ) & 0xFF;

			CtrlFlag_Lte21 = TRUE;	
			CtrlFlag_3G = TRUE;	
		break;			

		case LTE21_BANDSEL_5M_L_CASE_II:
			Lte21Freq[0] = (LTE21_CW_FREQ_1942_5MHZ >> 24) & 0xFF;
			Lte21Freq[1] = (LTE21_CW_FREQ_1942_5MHZ >> 16) & 0xFF;
			Lte21Freq[2] = (LTE21_CW_FREQ_1942_5MHZ >>  8) & 0xFF;
			Lte21Freq[3] = (LTE21_CW_FREQ_1942_5MHZ      ) & 0xFF;
			
			WcdmaFreq[0] = (WCDMA_CW_FREQ_1947_8MHZ >> 24) & 0xFF;			
			WcdmaFreq[1] = (WCDMA_CW_FREQ_1947_8MHZ >> 16) & 0xFF;
			WcdmaFreq[2] = (WCDMA_CW_FREQ_1947_8MHZ >>  8) & 0xFF;
			WcdmaFreq[3] = (WCDMA_CW_FREQ_1947_8MHZ      ) & 0xFF;

			CtrlFlag_Lte21 = TRUE;	
			CtrlFlag_3G = TRUE;	
		break;	

		case LTE21_BANDSEL_10M_R_CASE_III:
			Lte21Freq[0] = (LTE21_CW_FREQ_1950MHZ   >> 24) & 0xFF;
			Lte21Freq[1] = (LTE21_CW_FREQ_1950MHZ   >> 16) & 0xFF;
			Lte21Freq[2] = (LTE21_CW_FREQ_1950MHZ   >>  8) & 0xFF;
			Lte21Freq[3] = (LTE21_CW_FREQ_1950MHZ        ) & 0xFF;
			
			WcdmaFreq[0] = (WCDMA_CW_FREQ_1957_4MHZ >> 24) & 0xFF;			
			WcdmaFreq[1] = (WCDMA_CW_FREQ_1957_4MHZ >> 16) & 0xFF;
			WcdmaFreq[2] = (WCDMA_CW_FREQ_1957_4MHZ >>  8) & 0xFF;
			WcdmaFreq[3] = (WCDMA_CW_FREQ_1957_4MHZ      ) & 0xFF;

			CtrlFlag_Lte21 = TRUE;	
			CtrlFlag_3G = TRUE;	
		break;			

		case LTE21_BANDSEL_10M_L_CASE_IV:
			Lte21Freq[0] = (LTE21_CW_FREQ_1945MHZ   >> 24) & 0xFF;
			Lte21Freq[1] = (LTE21_CW_FREQ_1945MHZ   >> 16) & 0xFF;
			Lte21Freq[2] = (LTE21_CW_FREQ_1945MHZ   >>  8) & 0xFF;
			Lte21Freq[3] = (LTE21_CW_FREQ_1945MHZ        ) & 0xFF;
			
			WcdmaFreq[0] = (WCDMA_CW_FREQ_1952_6MHZ >> 24) & 0xFF;			
			WcdmaFreq[1] = (WCDMA_CW_FREQ_1952_6MHZ >> 16) & 0xFF;
			WcdmaFreq[2] = (WCDMA_CW_FREQ_1952_6MHZ >>  8) & 0xFF;
			WcdmaFreq[3] = (WCDMA_CW_FREQ_1952_6MHZ      ) & 0xFF;

			CtrlFlag_Lte21 = TRUE;	
			CtrlFlag_3G = TRUE;	
		break;			
#endif /* NEVER */		
		
		default:
			CtrlFlag_Lte21 = FALSE;	//2017-04-25 CW Freq 
			CtrlFlag_3G = FALSE;	//2017-04-25 CW Freq 
		break;
	}



	if ((CtrlFlag_Lte21 == TRUE) || (CtrlFlag_3G == TRUE))	//2017-04-25 CW Freq
	{
		if (DebugCheckFunc(DEBUG_3TH_LTE21_CW_FREQ_CTRL, DEBUG_2ND_TX_ENABLE))
		{
			fw_dbgf( D_INFO, VT_BLUE "Lte21Freq[0x%x][0x%x][0x%x][0x%x]\n" VT_END, Lte21Freq[0], Lte21Freq[1], Lte21Freq[2], Lte21Freq[3]);
			fw_dbgf( D_INFO, VT_BLUE "WcdmaFreq[0x%x][0x%x][0x%x][0x%x]\n" VT_END, WcdmaFreq[0], WcdmaFreq[1], WcdmaFreq[2], WcdmaFreq[3]);
		}	

		if (CtrlFlag_Lte21 == TRUE)	//2017-04-25 CW Freq
		{
			memcpy((INT8U *)&g_IRoSts->CWFreq_Lte21_S[0], (INT8U *)&Lte21Freq[0], 4);
			memcpy((INT8U *)&g_IRoSts->CWFreq_Lte21_M[0], (INT8U *)&Lte21Freq[0], 4);
		}

		if (CtrlFlag_3G == TRUE)	//2017-04-25 CW Freq
		{
			memcpy((INT8U *)&g_IRoSts->CWFreq_3G_S[0], (INT8U *)&WcdmaFreq[0], 4);
			memcpy((INT8U *)&g_IRoSts->CWFreq_3G_M[0], (INT8U *)&WcdmaFreq[0], 4);
		}
	


		for ( i = 0; i < 4; i++)
		{
			if (CtrlFlag_Lte21 == TRUE)	//2017-04-25 CW Freq
			{
				WriteEEprom((Bp_CWFreq_Lte21_S + i), Lte21Freq[i]);//g_IRoSts->CW0Freq_Lte21_S[i]);
				WriteEEprom((Bp_CWFreq_Lte21_M + i), Lte21Freq[i]);//g_IRoSts->CW0Freq_Lte21_M[i]);
			}
			
			if (CtrlFlag_3G == TRUE)	//2017-04-25 CW Freq
			{
				WriteEEprom((Bp_CWFreq_3G_S + i), WcdmaFreq[i]);//g_IRoSts->CW0Freq_3G[i]);
				WriteEEprom((Bp_CWFreq_3G_M + i), WcdmaFreq[i]);//g_IRoSts->CW1Freq_3G[i]);
			}
		}
	}

}



void UpNodeDataCopy_Lte08(INT8U UnitBrID, INT8U SrvNode, ST_UpnodeBroadStr *Sts)
{
	g_UpNodeSts->BtsUse.Lte08 = _USE;
	g_SysSts->SvcNode_Lte08_Sec1 = SrvNode;

	memcpy((INT8U *)&g_UpNodeSts->DelaySet_Lte08[0], (INT8U *)&Sts->DelaySet_Lte08[0], 2);	 


	if (SrvNode == SVC_NODE_QEiMHS)
	{
		g_UpNodeSts->UpNodeInLowAlarm_Lte08_S 	= Sts->QEiMHSAlm.FwdInLowLmt_Lte08_S;	
		g_UpNodeSts->UpNodeInLowAlarm_Lte08_M 	= Sts->QEiMHSAlm.FwdInLowLmt_Lte08_M;	
		memcpy((INT8U *)&g_UpNodeSts->DelayMeasureVal.Lte08[0], (INT8U *)&g_IRoSts->DelayMeasureVal[0], 2);	 // 0 = EiMHS, Delay 
	}
	else if (SrvNode == SVC_NODE_QiMHS)
	{
		g_UpNodeSts->UpNodeInLowAlarm_Lte08_S 	= Sts->QiMHSAlm.FwdInLowLmt_Lte08_S;	
		g_UpNodeSts->UpNodeInLowAlarm_Lte08_M 	= Sts->QiMHSAlm.FwdInLowLmt_Lte08_M;	
		memcpy((INT8U *)&g_UpNodeSts->DelayMeasureVal.Lte08[0], (INT8U *)&g_IRoSts->DelayMeasureVal[2], 2);	 // 0 = iMHS, Delay 
	}
	else if (SrvNode == SVC_NODE_QiSHS)
	{
		g_UpNodeSts->UpNodeInLowAlarm_Lte08_S 	= Sts->QiSHSAlm.FwdInLowLmt_Lte08_S;	
		g_UpNodeSts->UpNodeInLowAlarm_Lte08_M 	= Sts->QiSHSAlm.FwdInLowLmt_Lte08_M;	
		memcpy((INT8U *)&g_UpNodeSts->DelayMeasureVal.Lte08[0], (INT8U *)&g_IRoSts->DelayMeasureVal[4], 2);	 // 0 = iSHS, Delay 
	}

//	g_UpNodeSts->FwdDigInPwr.Lte0_08 = Sts->FwdDigInPwr.Lte0_08;
//	g_UpNodeSts->FwdDigInPwr.Lte1_08 = Sts->FwdDigInPwr.Lte1_08;
	g_UpNodeSts->BandSelect_Lte08    = Sts->BandSelect_Lte08;	

	if ((g_IRoSts->CWOnOff_Lte08_S == ENABLE) || (g_IRoSts->CWOnOff_Lte08_M == ENABLE))
	{
		memcpy((INT8U *)&g_UpNodeSts->Rvs0OutPwr_Lte08[0], (INT8U *)&Sts->Rvs0OutPwr_Lte08[0], 2);
		memcpy((INT8U *)&g_UpNodeSts->Rvs1OutPwr_Lte08[0], (INT8U *)&Sts->Rvs1OutPwr_Lte08[0], 2);
	}

	
/*
	if (SrvNode == SVC_NODE_QEiMHS)
	{
		memcpy((INT8U *)&g_UpNodeSts->SpuriousRvs0OutPwr_Lte08[0], (INT8U *)&Sts->Rvs0OutPwr_Lte08[0], 2);
		memcpy((INT8U *)&g_UpNodeSts->SpuriousRvs1OutPwr_Lte08[0], (INT8U *)&Sts->Rvs1OutPwr_Lte08[0], 2);

		CWMeasureResultVal(g_IRoSts->CWOnOff_Lte08_S, (INT8U*)&g_IRoSts->CurrCWOnOff_Lte08_S, CW_RVS_LTE08_S, (INT8S *)&g_UpNodeSts->Rvs0OutPwr_Lte08[0], g_IRoSts->Lte08SisoUse, Sts->Rvs0Attn_Lte08);
		CWMeasureResultVal(g_IRoSts->CWOnOff_Lte08_M, (INT8U*)&g_IRoSts->CurrCWOnOff_Lte08_M, CW_RVS_LTE08_M, (INT8S *)&g_UpNodeSts->Rvs1OutPwr_Lte08[0], g_IRoSts->Lte08MimoUse, Sts->Rvs1Attn_Lte08);
	}
	else
*/
	{
		if (RvsBrPathSel((ST_RVS_PATH_SEL *)&Sts->RvsPathSel_Lte08.Data[0], UnitBrID) == 0) 	//main
		{
			memcpy((INT8U *)&g_UpNodeSts->SpuriousRvs0OutPwr_Lte08[0], (INT8U *)&Sts->Rvs0OutPwr_Lte08[0], 2);
			memcpy((INT8U *)&g_UpNodeSts->SpuriousRvs1OutPwr_Lte08[0], (INT8U *)&Sts->Rvs1OutPwr_Lte08[0], 2);

			CWMeasureResultVal(g_IRoSts->CWOnOff_Lte08_S, (INT8U*)&g_IRoSts->CurrCWOnOff_Lte08_S, CW_RVS_LTE08_S, (INT8S *)&g_UpNodeSts->Rvs0OutPwr_Lte08[0], g_IRoSts->Lte08SisoUse, Sts->Rvs0Attn_Lte08);
			CWMeasureResultVal(g_IRoSts->CWOnOff_Lte08_M, (INT8U*)&g_IRoSts->CurrCWOnOff_Lte08_M, CW_RVS_LTE08_M, (INT8S *)&g_UpNodeSts->Rvs1OutPwr_Lte08[0], g_IRoSts->Lte08MimoUse, Sts->Rvs1Attn_Lte08);
		}
		else
		{
			memcpy((INT8U *)&g_UpNodeSts->SpuriousRvs0OutPwr_Lte08[0], (INT8U *)&Sts->Rvs0OutPwr_Lte08[0], 2);
			memcpy((INT8U *)&g_UpNodeSts->SpuriousRvs1OutPwr_Lte08[0], (INT8U *)&Sts->Rvs1OutPwr_Lte08[0], 2);

			CWMeasureResultVal(g_IRoSts->CWOnOff_Lte08_S, (INT8U*)&g_IRoSts->CurrCWOnOff_Lte08_S, CW_RVS_LTE08_S, (INT8S *)&g_UpNodeSts->Rvs1OutPwr_Lte08[0], g_IRoSts->Lte08SisoUse, Sts->Rvs1Attn_Lte08);
			CWMeasureResultVal(g_IRoSts->CWOnOff_Lte08_M, (INT8U*)&g_IRoSts->CurrCWOnOff_Lte08_M, CW_RVS_LTE08_M, (INT8S *)&g_UpNodeSts->Rvs0OutPwr_Lte08[0], g_IRoSts->Lte08MimoUse, Sts->Rvs0Attn_Lte08);
		}
	}

	memcpy((INT8U *)&g_UpNodeSts->Pci_Lte08[0], (INT8U *)&Sts->Pci_Lte08[0], 2);	 // 

}

void UpNodeDataCopy_Lte08_Clear(void)
{
	g_UpNodeSts->BtsUse.Lte08 = _UNUSE;
	g_UpNodeSts->UpNodeInLowAlarm_Lte08_S 	= ALARM;	//NORMAL;
	g_UpNodeSts->UpNodeInLowAlarm_Lte08_M 	= ALARM;	//NORMAL;

#ifdef NEVER
	memset((INT8U *)&g_UpNodeSts->Delay.Fwd0.Lte08, 0xFF, 2);
	memset((INT8U *)&g_UpNodeSts->Delay.Rvs0.Lte08, 0xFF, 2);
#endif /* NEVER */

	memset((INT8U *)&g_UpNodeSts->DelayMeasureVal.Lte08, 0xFF, 2);

#ifdef NEVER
	g_UpNodeSts->LinkDelay.Fwd0_Lte08 = 0x00;	
	g_UpNodeSts->LinkDelay.Rvs0_Lte08 = 0x00;	
	
	g_UpNodeSts->LinkDelay.Fwd1_Lte08 = 0x00;	 
	g_UpNodeSts->LinkDelay.Rvs1_Lte08 = 0x00;	 
#endif /* NEVER */

	g_UpNodeSts->Rvs0OutPwr_Lte08[0] = 0xC4;	//-60
	g_UpNodeSts->Rvs0OutPwr_Lte08[1] = 0x00;	//-60
	
	g_UpNodeSts->Rvs1OutPwr_Lte08[0] = 0xC4;	//-60
	g_UpNodeSts->Rvs1OutPwr_Lte08[1] = 0x00;	//-60

	g_UpNodeSts->SpuriousRvs0OutPwr_Lte08[0] = 0xC4;	//-60
	g_UpNodeSts->SpuriousRvs0OutPwr_Lte08[1] = 0x00;	//-60
	
	g_UpNodeSts->SpuriousRvs1OutPwr_Lte08[0] = 0xC4;	//-60
	g_UpNodeSts->SpuriousRvs1OutPwr_Lte08[1] = 0x00;	//-60

	memset((INT8U *)&g_UpNodeSts->Pci_Lte08[0], 0xFF, 2);	 //PCI 

	g_UpNodeSts->DelaySet_Lte08[0] = 0xFF;
	g_UpNodeSts->DelaySet_Lte08[1] = 0xFF;
	
}

void UpNodeDataCopy_Lte18(INT8U UnitBrID, INT8U SrvNode, ST_UpnodeBroadStr *Sts)
{
	g_UpNodeSts->BtsUse.Lte18 = _USE;
	g_SysSts->SvcNode_Lte18_Sec1 = SrvNode;

	memcpy((INT8U *)&g_UpNodeSts->DelaySet_Lte18[0], (INT8U *)&Sts->DelaySet_Lte18[0], 2);	 

	if (SrvNode == SVC_NODE_QEiMHS)
	{
		g_UpNodeSts->UpNodeInLowAlarm_Lte18_S 	= Sts->QEiMHSAlm.FwdInLowLmt_Lte18_S;	
		g_UpNodeSts->UpNodeInLowAlarm_Lte18_M 	= Sts->QEiMHSAlm.FwdInLowLmt_Lte18_M;	
		memcpy((INT8U *)&g_UpNodeSts->DelayMeasureVal.Lte18[0], (INT8U *)&g_IRoSts->DelayMeasureVal[0], 2);	 // 0 = EiMHS, Delay 
	}
	else if (SrvNode == SVC_NODE_QiMHS)
	{
		g_UpNodeSts->UpNodeInLowAlarm_Lte18_S 	= Sts->QiMHSAlm.FwdInLowLmt_Lte18_S;	
		g_UpNodeSts->UpNodeInLowAlarm_Lte18_M 	= Sts->QiMHSAlm.FwdInLowLmt_Lte18_M;	
		memcpy((INT8U *)&g_UpNodeSts->DelayMeasureVal.Lte18[0], (INT8U *)&g_IRoSts->DelayMeasureVal[2], 2);	 // 0 = iMHS, Delay 
	}
	else if (SrvNode == SVC_NODE_QiSHS)
	{
		g_UpNodeSts->UpNodeInLowAlarm_Lte18_S 	= Sts->QiSHSAlm.FwdInLowLmt_Lte18_S;	
		g_UpNodeSts->UpNodeInLowAlarm_Lte18_M 	= Sts->QiSHSAlm.FwdInLowLmt_Lte18_M;	
		memcpy((INT8U *)&g_UpNodeSts->DelayMeasureVal.Lte18[0], (INT8U *)&g_IRoSts->DelayMeasureVal[4], 2);	 // 0 = iSHS, Delay 
	}

//	g_UpNodeSts->FwdDigInPwr.Lte0_18 = Sts->FwdDigInPwr.Lte0_18;
//	g_UpNodeSts->FwdDigInPwr.Lte1_18 = Sts->FwdDigInPwr.Lte1_18;
	g_UpNodeSts->BandSelect_Lte18    = Sts->BandSelect_Lte18;	

	if ((g_IRoSts->CWOnOff_Lte18_S == ENABLE) || (g_IRoSts->CWOnOff_Lte18_M == ENABLE))
	{
		memcpy((INT8U *)&g_UpNodeSts->Rvs0OutPwr_Lte18[0], (INT8U *)&Sts->Rvs0OutPwr_Lte18[0], 2);
		memcpy((INT8U *)&g_UpNodeSts->Rvs1OutPwr_Lte18[0], (INT8U *)&Sts->Rvs1OutPwr_Lte18[0], 2);
	}

/*
	if (SrvNode == SVC_NODE_QEiMHS)
	{
		memcpy((INT8U *)&g_UpNodeSts->SpuriousRvs0OutPwr_Lte18[0], (INT8U *)&Sts->Rvs0OutPwr_Lte18[0], 2);
		memcpy((INT8U *)&g_UpNodeSts->SpuriousRvs1OutPwr_Lte18[0], (INT8U *)&Sts->Rvs1OutPwr_Lte18[0], 2);

		CWMeasureResultVal(g_IRoSts->CWOnOff_Lte18_S, (INT8U*)&g_IRoSts->CurrCWOnOff_Lte18_S, CW_RVS_LTE18_S, (INT8S *)&g_UpNodeSts->Rvs0OutPwr_Lte18[0], g_IRoSts->Lte18SisoUse, Sts->Rvs0Attn_Lte18);
		CWMeasureResultVal(g_IRoSts->CWOnOff_Lte18_M, (INT8U*)&g_IRoSts->CurrCWOnOff_Lte18_M, CW_RVS_LTE18_M, (INT8S *)&g_UpNodeSts->Rvs1OutPwr_Lte18[0], g_IRoSts->Lte18MimoUse, Sts->Rvs1Attn_Lte18);
	}
	else
 */
	{
		if (RvsBrPathSel((ST_RVS_PATH_SEL *)&Sts->RvsPathSel_Lte18.Data[0], UnitBrID) == 0) 	//main
		{
			memcpy((INT8U *)&g_UpNodeSts->SpuriousRvs0OutPwr_Lte18[0], (INT8U *)&Sts->Rvs0OutPwr_Lte18[0], 2);
			memcpy((INT8U *)&g_UpNodeSts->SpuriousRvs1OutPwr_Lte18[0], (INT8U *)&Sts->Rvs1OutPwr_Lte18[0], 2);

			CWMeasureResultVal(g_IRoSts->CWOnOff_Lte18_S, (INT8U*)&g_IRoSts->CurrCWOnOff_Lte18_S, CW_RVS_LTE18_S, (INT8S *)&g_UpNodeSts->Rvs0OutPwr_Lte18[0], g_IRoSts->Lte18SisoUse, Sts->Rvs0Attn_Lte18);
			CWMeasureResultVal(g_IRoSts->CWOnOff_Lte18_M, (INT8U*)&g_IRoSts->CurrCWOnOff_Lte18_M, CW_RVS_LTE18_M, (INT8S *)&g_UpNodeSts->Rvs1OutPwr_Lte18[0], g_IRoSts->Lte18MimoUse, Sts->Rvs1Attn_Lte18);
		}
		else
		{
			memcpy((INT8U *)&g_UpNodeSts->SpuriousRvs0OutPwr_Lte18[0], (INT8U *)&Sts->Rvs1OutPwr_Lte18[0], 2);
			memcpy((INT8U *)&g_UpNodeSts->SpuriousRvs1OutPwr_Lte18[0], (INT8U *)&Sts->Rvs0OutPwr_Lte18[0], 2);

			CWMeasureResultVal(g_IRoSts->CWOnOff_Lte18_S, (INT8U*)&g_IRoSts->CurrCWOnOff_Lte18_S, CW_RVS_LTE18_S, (INT8S *)&g_UpNodeSts->Rvs1OutPwr_Lte18[0], g_IRoSts->Lte18SisoUse, Sts->Rvs1Attn_Lte18);
			CWMeasureResultVal(g_IRoSts->CWOnOff_Lte18_M, (INT8U*)&g_IRoSts->CurrCWOnOff_Lte18_M, CW_RVS_LTE18_M, (INT8S *)&g_UpNodeSts->Rvs0OutPwr_Lte18[0], g_IRoSts->Lte18MimoUse, Sts->Rvs0Attn_Lte18);
		}
	}

	memcpy((INT8U *)&g_UpNodeSts->Pci_Lte18[0], (INT8U *)&Sts->Pci_Lte18[0], 2);	 // 

}

void UpNodeDataCopy_Lte18_Clear(void)
{
	g_UpNodeSts->BtsUse.Lte18 = _UNUSE;
	g_UpNodeSts->UpNodeInLowAlarm_Lte18_S 	= ALARM;	//NORMAL;
	g_UpNodeSts->UpNodeInLowAlarm_Lte18_M 	= ALARM;	//NORMAL;

#ifdef NEVER
	memset((INT8U *)&g_UpNodeSts->Delay.Fwd0.Lte18, 0xFF, 2);
	memset((INT8U *)&g_UpNodeSts->Delay.Rvs0.Lte18, 0xFF, 2);
#endif /* NEVER */

	memset((INT8U *)&g_UpNodeSts->DelayMeasureVal.Lte18, 0xFF, 2);

#ifdef NEVER
	g_UpNodeSts->LinkDelay.Fwd0_Lte18 = 0x00;	
	g_UpNodeSts->LinkDelay.Rvs0_Lte18 = 0x00;	
	
	g_UpNodeSts->LinkDelay.Fwd1_Lte18 = 0x00;	 
	g_UpNodeSts->LinkDelay.Rvs1_Lte18 = 0x00;	 
#endif /* NEVER */

	g_UpNodeSts->Rvs0OutPwr_Lte18[0] = 0xC4;	//-60
	g_UpNodeSts->Rvs0OutPwr_Lte18[1] = 0x00;	//-60
	
	g_UpNodeSts->Rvs1OutPwr_Lte18[0] = 0xC4;	//-60
	g_UpNodeSts->Rvs1OutPwr_Lte18[1] = 0x00;	//-60

	g_UpNodeSts->SpuriousRvs0OutPwr_Lte18[0] = 0xC4;	//-60
	g_UpNodeSts->SpuriousRvs0OutPwr_Lte18[1] = 0x00;	//-60
	
	g_UpNodeSts->SpuriousRvs1OutPwr_Lte18[0] = 0xC4;	//-60
	g_UpNodeSts->SpuriousRvs1OutPwr_Lte18[1] = 0x00;	//-60

	memset((INT8U *)&g_UpNodeSts->Pci_Lte18[0], 0xFF, 2);	 //PCI 

	g_UpNodeSts->DelaySet_Lte18[0] = 0xFF;
	g_UpNodeSts->DelaySet_Lte18[1] = 0xFF;
	
}


void UpNodeDataCopy_Lte26(INT8U UnitBrID, INT8U SrvNode, ST_UpnodeBroadStr *Sts)
{
	g_UpNodeSts->BtsUse.Lte26 = _USE;
	g_SysSts->SvcNode_Lte26_Sec1 = SrvNode;

	memcpy((INT8U *)&g_UpNodeSts->DelaySet_Lte26[0], (INT8U *)&Sts->DelaySet_Lte26[0], 2);	 

	if (SrvNode == SVC_NODE_QEiMHS)
	{
		g_UpNodeSts->UpNodeInLowAlarm_Lte26_20M_S 	= Sts->QEiMHSAlm.FwdInLowLmt_Lte26_20M_S;	
		g_UpNodeSts->UpNodeInLowAlarm_Lte26_20M_M 	= Sts->QEiMHSAlm.FwdInLowLmt_Lte26_20M_M;	
		g_UpNodeSts->UpNodeInLowAlarm_Lte26_10M_S 	= Sts->QEiMHSAlm.FwdInLowLmt_Lte26_10M_S;	
		g_UpNodeSts->UpNodeInLowAlarm_Lte26_10M_M 	= Sts->QEiMHSAlm.FwdInLowLmt_Lte26_10M_M;	
		g_UpNodeSts->UpNodeLocalAlarm_Lte26_20M 	= Sts->QEiMHSAlm.LocalFail_Lte26_20M;		//2017-01-24 tnl
		memcpy((INT8U *)&g_UpNodeSts->DelayMeasureVal.Lte26[0], (INT8U *)&g_IRoSts->DelayMeasureVal[0], 2);	 // 0 = EiMHS, Delay 
	}
	else if (SrvNode == SVC_NODE_QiMHS)
	{
		g_UpNodeSts->UpNodeInLowAlarm_Lte26_20M_S 	= Sts->QiMHSAlm.FwdInLowLmt_Lte26_20M_S;	
		g_UpNodeSts->UpNodeInLowAlarm_Lte26_20M_M 	= Sts->QiMHSAlm.FwdInLowLmt_Lte26_20M_M;	
		g_UpNodeSts->UpNodeInLowAlarm_Lte26_10M_S 	= Sts->QiMHSAlm.FwdInLowLmt_Lte26_10M_S;	
		g_UpNodeSts->UpNodeInLowAlarm_Lte26_10M_M 	= Sts->QiMHSAlm.FwdInLowLmt_Lte26_10M_M;	
		g_UpNodeSts->UpNodeLocalAlarm_Lte26_20M 	= Sts->QiMHSAlm.LocalFail_Lte26_20M;		//2017-01-24 tnl
		memcpy((INT8U *)&g_UpNodeSts->DelayMeasureVal.Lte26[0], (INT8U *)&g_IRoSts->DelayMeasureVal[2], 2);	 // 0 = iMHS, Delay 
	}
	else if (SrvNode == SVC_NODE_QiSHS)
	{
		g_UpNodeSts->UpNodeInLowAlarm_Lte26_20M_S 	= Sts->QiSHSAlm.FwdInLowLmt_Lte26_20M_S;	
		g_UpNodeSts->UpNodeInLowAlarm_Lte26_20M_M 	= Sts->QiSHSAlm.FwdInLowLmt_Lte26_20M_M;	
		g_UpNodeSts->UpNodeInLowAlarm_Lte26_10M_S 	= Sts->QiSHSAlm.FwdInLowLmt_Lte26_10M_S;	
		g_UpNodeSts->UpNodeInLowAlarm_Lte26_10M_M 	= Sts->QiSHSAlm.FwdInLowLmt_Lte26_10M_M;	
		g_UpNodeSts->UpNodeLocalAlarm_Lte26_20M 	= Sts->QiSHSAlm.LocalFail_Lte26_20M;		//2017-01-24 tnl
		memcpy((INT8U *)&g_UpNodeSts->DelayMeasureVal.Lte26[0], (INT8U *)&g_IRoSts->DelayMeasureVal[4], 2);	 // 0 = iSHS, Delay 
	}

//	g_UpNodeSts->FwdDigInPwr.Lte0_26 = Sts->AMhsFwdDigInPwr.Lte26Tx0_Sec2;
//	g_UpNodeSts->FwdDigInPwr.Lte1_26 = Sts->AMhsFwdDigInPwr.Lte26Tx1_Sec2;
	g_UpNodeSts->BandSelect_Lte26    = Sts->BandSelect_Lte26;	

	if (g_UpNodeSts->BandSelect_Lte26 == LTE26_BANDSEL_10M)
		g_UpNodeSts->UpNodeLocalAlarm_Lte26_20M 	= NORMAL;		//2017-01-24 tnl


	if ((g_IRoSts->CWOnOff_Lte26_20M_S == ENABLE) || (g_IRoSts->CWOnOff_Lte26_20M_M == ENABLE))
	{
		memcpy((INT8U *)&g_UpNodeSts->Rvs0OutPwr_Lte26_20M[0], (INT8U *)&Sts->Rvs0OutPwr_Lte26_20M[0], 2);
		memcpy((INT8U *)&g_UpNodeSts->Rvs1OutPwr_Lte26_20M[0], (INT8U *)&Sts->Rvs1OutPwr_Lte26_20M[0], 2);
	}

	if ((g_IRoSts->CWOnOff_Lte26_10M_S == ENABLE) || (g_IRoSts->CWOnOff_Lte26_10M_M == ENABLE))
	{
		memcpy((INT8U *)&g_UpNodeSts->Rvs0OutPwr_Lte26_10M[0], (INT8U *)&Sts->Rvs0OutPwr_Lte26_10M[0], 2);
		memcpy((INT8U *)&g_UpNodeSts->Rvs1OutPwr_Lte26_10M[0], (INT8U *)&Sts->Rvs1OutPwr_Lte26_10M[0], 2);
	}
	


/*
	if (SrvNode == SVC_NODE_QEiMHS)
	{
		//20M
		memcpy((INT8U *)&g_UpNodeSts->SpuriousRvs0OutPwr_Lte26_20M[0], (INT8U *)&Sts->Rvs0OutPwr_Lte26_20M[0], 2);
		memcpy((INT8U *)&g_UpNodeSts->SpuriousRvs1OutPwr_Lte26_20M[0], (INT8U *)&Sts->Rvs1OutPwr_Lte26_20M[0], 2);

		CWMeasureResultVal(g_IRoSts->CWOnOff_Lte26_20M_S, (INT8U*)&g_IRoSts->CurrCWOnOff_Lte26_20M_S, CW_RVS_LTE26_20M_S, (INT8S *)&g_UpNodeSts->Rvs0OutPwr_Lte26_20M[0], g_IRoSts->Lte26SisoUse, Sts->Rvs0Attn_Lte26_20M);
		CWMeasureResultVal(g_IRoSts->CWOnOff_Lte26_20M_M, (INT8U*)&g_IRoSts->CurrCWOnOff_Lte26_20M_M, CW_RVS_LTE26_20M_M, (INT8S *)&g_UpNodeSts->Rvs1OutPwr_Lte26_20M[0], g_IRoSts->Lte26MimoUse, Sts->Rvs1Attn_Lte26_20M);

		//10M
		memcpy((INT8U *)&g_UpNodeSts->SpuriousRvs0OutPwr_Lte26_10M[0], (INT8U *)&Sts->Rvs0OutPwr_Lte26_10M[0], 2);
		memcpy((INT8U *)&g_UpNodeSts->SpuriousRvs1OutPwr_Lte26_10M[0], (INT8U *)&Sts->Rvs1OutPwr_Lte26_10M[0], 2);

		CWMeasureResultVal(g_IRoSts->CWOnOff_Lte26_10M_S, (INT8U*)&g_IRoSts->CurrCWOnOff_Lte26_10M_S, CW_RVS_LTE26_10M_S, (INT8S *)&g_UpNodeSts->Rvs0OutPwr_Lte26_10M[0], g_IRoSts->Lte26SisoUse, Sts->Rvs0Attn_Lte26_10M);
		CWMeasureResultVal(g_IRoSts->CWOnOff_Lte26_10M_M, (INT8U*)&g_IRoSts->CurrCWOnOff_Lte26_10M_M, CW_RVS_LTE26_10M_M, (INT8S *)&g_UpNodeSts->Rvs1OutPwr_Lte26_10M[0], g_IRoSts->Lte26MimoUse, Sts->Rvs1Attn_Lte26_10M);
	}
	else
*/
	{
		if (RvsBrPathSel((ST_RVS_PATH_SEL *)&Sts->RvsPathSel_Lte26_20M.Data[0], UnitBrID) == 0) 	//main
		{
			//20M
			memcpy((INT8U *)&g_UpNodeSts->SpuriousRvs0OutPwr_Lte26_20M[0], (INT8U *)&Sts->Rvs0OutPwr_Lte26_20M[0], 2);
			memcpy((INT8U *)&g_UpNodeSts->SpuriousRvs1OutPwr_Lte26_20M[0], (INT8U *)&Sts->Rvs1OutPwr_Lte26_20M[0], 2);

			CWMeasureResultVal(g_IRoSts->CWOnOff_Lte26_20M_S, (INT8U*)&g_IRoSts->CurrCWOnOff_Lte26_20M_S, CW_RVS_LTE26_20M_S, (INT8S *)&g_UpNodeSts->Rvs0OutPwr_Lte26_20M[0], g_IRoSts->Lte26SisoUse, Sts->Rvs0Attn_Lte26_20M);
			CWMeasureResultVal(g_IRoSts->CWOnOff_Lte26_20M_M, (INT8U*)&g_IRoSts->CurrCWOnOff_Lte26_20M_M, CW_RVS_LTE26_20M_M, (INT8S *)&g_UpNodeSts->Rvs1OutPwr_Lte26_20M[0], g_IRoSts->Lte26MimoUse, Sts->Rvs1Attn_Lte26_20M);
		}
		else
		{
			//20M
			memcpy((INT8U *)&g_UpNodeSts->SpuriousRvs0OutPwr_Lte26_20M[0], (INT8U *)&Sts->Rvs1OutPwr_Lte26_20M[0], 2);
			memcpy((INT8U *)&g_UpNodeSts->SpuriousRvs1OutPwr_Lte26_20M[0], (INT8U *)&Sts->Rvs0OutPwr_Lte26_20M[0], 2);

			CWMeasureResultVal(g_IRoSts->CWOnOff_Lte26_20M_S, (INT8U*)&g_IRoSts->CurrCWOnOff_Lte26_20M_S, CW_RVS_LTE26_20M_S, (INT8S *)&g_UpNodeSts->Rvs1OutPwr_Lte26_20M[0], g_IRoSts->Lte26SisoUse, Sts->Rvs1Attn_Lte26_20M);
			CWMeasureResultVal(g_IRoSts->CWOnOff_Lte26_20M_M, (INT8U*)&g_IRoSts->CurrCWOnOff_Lte26_20M_M, CW_RVS_LTE26_20M_M, (INT8S *)&g_UpNodeSts->Rvs0OutPwr_Lte26_20M[0], g_IRoSts->Lte26MimoUse, Sts->Rvs0Attn_Lte26_20M);
		}

		if (RvsBrPathSel((ST_RVS_PATH_SEL *)&Sts->RvsPathSel_Lte26_10M.Data[0], UnitBrID) == 0) 	//main
		{
			//10M
			memcpy((INT8U *)&g_UpNodeSts->SpuriousRvs0OutPwr_Lte26_10M[0], (INT8U *)&Sts->Rvs0OutPwr_Lte26_10M[0], 2);
			memcpy((INT8U *)&g_UpNodeSts->SpuriousRvs1OutPwr_Lte26_10M[0], (INT8U *)&Sts->Rvs1OutPwr_Lte26_10M[0], 2);

			CWMeasureResultVal(g_IRoSts->CWOnOff_Lte26_10M_S, (INT8U*)&g_IRoSts->CurrCWOnOff_Lte26_10M_S, CW_RVS_LTE26_10M_S, (INT8S *)&g_UpNodeSts->Rvs0OutPwr_Lte26_10M[0], g_IRoSts->Lte26SisoUse, Sts->Rvs0Attn_Lte26_10M);
			CWMeasureResultVal(g_IRoSts->CWOnOff_Lte26_10M_M, (INT8U*)&g_IRoSts->CurrCWOnOff_Lte26_10M_M, CW_RVS_LTE26_10M_M, (INT8S *)&g_UpNodeSts->Rvs1OutPwr_Lte26_10M[0], g_IRoSts->Lte26MimoUse, Sts->Rvs1Attn_Lte26_10M);
		}
		else
		{
			//10M
			memcpy((INT8U *)&g_UpNodeSts->SpuriousRvs0OutPwr_Lte26_10M[0], (INT8U *)&Sts->Rvs1OutPwr_Lte26_10M[0], 2);
			memcpy((INT8U *)&g_UpNodeSts->SpuriousRvs1OutPwr_Lte26_10M[0], (INT8U *)&Sts->Rvs0OutPwr_Lte26_10M[0], 2);

			CWMeasureResultVal(g_IRoSts->CWOnOff_Lte26_10M_S, (INT8U*)&g_IRoSts->CurrCWOnOff_Lte26_10M_S, CW_RVS_LTE26_10M_S, (INT8S *)&g_UpNodeSts->Rvs1OutPwr_Lte26_10M[0], g_IRoSts->Lte26SisoUse, Sts->Rvs1Attn_Lte26_10M);
			CWMeasureResultVal(g_IRoSts->CWOnOff_Lte26_10M_M, (INT8U*)&g_IRoSts->CurrCWOnOff_Lte26_10M_M, CW_RVS_LTE26_10M_M, (INT8S *)&g_UpNodeSts->Rvs0OutPwr_Lte26_10M[0], g_IRoSts->Lte26MimoUse, Sts->Rvs0Attn_Lte26_10M);
		}		
	}




	memcpy((INT8U *)&g_UpNodeSts->Pci_Lte26_20M[0], (INT8U *)&Sts->Pci_Lte26_20M[0], 2);	 // 
	memcpy((INT8U *)&g_UpNodeSts->Pci_Lte26_10M[0], (INT8U *)&Sts->Pci_Lte26_10M[0], 2);	 // 
}

void UpNodeDataCopy_Lte26_Clear(void)
{
	g_UpNodeSts->BtsUse.Lte26 = _UNUSE;
	g_UpNodeSts->UpNodeInLowAlarm_Lte26_20M_S = ALARM;	//NORMAL;
	g_UpNodeSts->UpNodeInLowAlarm_Lte26_20M_M = ALARM;	//NORMAL;

	g_UpNodeSts->UpNodeInLowAlarm_Lte26_10M_S = ALARM;	//NORMAL;
	g_UpNodeSts->UpNodeInLowAlarm_Lte26_10M_M = ALARM;	//NORMAL;

	memset((INT8U *)&g_UpNodeSts->DelayMeasureVal.Lte26, 0xFF, 2);

	memset((INT8U *)&g_UpNodeSts->Pci_Lte26_20M[0], 0xFF, 2);	 	
	memset((INT8U *)&g_UpNodeSts->Pci_Lte26_10M[0], 0xFF, 2);	 	

	g_UpNodeSts->Rvs0OutPwr_Lte26_20M[0] = 0xC4;	//-60dBm
	g_UpNodeSts->Rvs0OutPwr_Lte26_20M[1] = 0x00;	//-60dBm
	g_UpNodeSts->Rvs1OutPwr_Lte26_20M[0] = 0xC4;	//-60dBm
	g_UpNodeSts->Rvs1OutPwr_Lte26_20M[1] = 0x00;	//-60dBm
	
	g_UpNodeSts->Rvs0OutPwr_Lte26_10M[0] = 0xC4;	//-60dBm
	g_UpNodeSts->Rvs0OutPwr_Lte26_10M[1] = 0x00;	//-60dBm
	g_UpNodeSts->Rvs1OutPwr_Lte26_10M[0] = 0xC4;	//-60dBm
	g_UpNodeSts->Rvs1OutPwr_Lte26_10M[1] = 0x00;	//-60dBm

	g_UpNodeSts->SpuriousRvs0OutPwr_Lte26_20M[0] = 0xC4;	//-60dBm
	g_UpNodeSts->SpuriousRvs0OutPwr_Lte26_20M[1] = 0x00;	//-60dBm

	g_UpNodeSts->SpuriousRvs1OutPwr_Lte26_20M[0] = 0xC4;	//-60dBm
	g_UpNodeSts->SpuriousRvs1OutPwr_Lte26_20M[1] = 0x00;	//-60dBm
	
	g_UpNodeSts->SpuriousRvs0OutPwr_Lte26_10M[0] = 0xC4;	//-60dBm
	g_UpNodeSts->SpuriousRvs0OutPwr_Lte26_10M[1] = 0x00;	//-60dBm
	
	g_UpNodeSts->SpuriousRvs1OutPwr_Lte26_10M[0] = 0xC4;	//-60dBm
	g_UpNodeSts->SpuriousRvs1OutPwr_Lte26_10M[1] = 0x00;	//-60dBm

	g_UpNodeSts->DelaySet_Lte26[0] = 0xFF;
	g_UpNodeSts->DelaySet_Lte26[1] = 0xFF;

	g_UpNodeSts->UpNodeLocalAlarm_Lte26_20M 	= NORMAL;		//2017-01-24 tnl
	
}





void UpNodeDataCopy_Lte21(INT8U UnitBrID, INT8U SrvNode, ST_UpnodeBroadStr *Sts)
{
	g_UpNodeSts->BtsUse.Lte21 = _USE;
	g_SysSts->SvcNode_Lte21_Sec1 = SrvNode;

	memcpy((INT8U *)&g_UpNodeSts->DelaySet_Lte21[0], (INT8U *)&Sts->DelaySet_Lte21[0], 2);	 
	
	if (SrvNode == SVC_NODE_QEiMHS)
	{
		g_UpNodeSts->UpNodeInLowAlarm_Lte21_S 	= Sts->QEiMHSAlm.FwdInLowLmt_Lte21_S;	
		g_UpNodeSts->UpNodeInLowAlarm_Lte21_M 	= Sts->QEiMHSAlm.FwdInLowLmt_Lte21_M;	
		memcpy((INT8U *)&g_UpNodeSts->DelayMeasureVal.Lte21[0], (INT8U *)&g_IRoSts->DelayMeasureVal[0], 2);	 // 0 = EiMHS, Delay 
	}
	else if (SrvNode == SVC_NODE_QiMHS)
	{
		g_UpNodeSts->UpNodeInLowAlarm_Lte21_S 	= Sts->QiMHSAlm.FwdInLowLmt_Lte21_S;	
		g_UpNodeSts->UpNodeInLowAlarm_Lte21_M 	= Sts->QiMHSAlm.FwdInLowLmt_Lte21_M;	
		memcpy((INT8U *)&g_UpNodeSts->DelayMeasureVal.Lte21[0], (INT8U *)&g_IRoSts->DelayMeasureVal[2], 2);	 // 0 = iMHS, Delay 
	}
	else if (SrvNode == SVC_NODE_QiSHS)
	{
		g_UpNodeSts->UpNodeInLowAlarm_Lte21_S 	= Sts->QiSHSAlm.FwdInLowLmt_Lte21_S;	
		g_UpNodeSts->UpNodeInLowAlarm_Lte21_M 	= Sts->QiSHSAlm.FwdInLowLmt_Lte21_M;	
		memcpy((INT8U *)&g_UpNodeSts->DelayMeasureVal.Lte21[0], (INT8U *)&g_IRoSts->DelayMeasureVal[4], 2);	 // 0 = iSHS, Delay 
	}

//	g_UpNodeSts->FwdDigInPwr.Lte0_21 = Sts->FwdDigInPwr.Lte0_21;
//	g_UpNodeSts->FwdDigInPwr.Lte1_21 = Sts->FwdDigInPwr.Lte1_21;
	g_UpNodeSts->BandSelect_Lte21    = Sts->BandSelect_Lte21;	

	if ((g_IRoSts->CWOnOff_Lte21_S == ENABLE) || (g_IRoSts->CWOnOff_Lte21_M == ENABLE))
	{
		memcpy((INT8U *)&g_UpNodeSts->Rvs0OutPwr_Lte21[0], (INT8U *)&Sts->Rvs0OutPwr_Lte21[0], 2);
		memcpy((INT8U *)&g_UpNodeSts->Rvs1OutPwr_Lte21[0], (INT8U *)&Sts->Rvs1OutPwr_Lte21[0], 2);
	}

/*
	if (SrvNode == SVC_NODE_QEiMHS)
	{
		memcpy((INT8U *)&g_UpNodeSts->SpuriousRvs0OutPwr_Lte21[0], (INT8U *)&Sts->Rvs0OutPwr_Lte21[0], 2);
		memcpy((INT8U *)&g_UpNodeSts->SpuriousRvs1OutPwr_Lte21[0], (INT8U *)&Sts->Rvs1OutPwr_Lte21[0], 2);

		CWMeasureResultVal(g_IRoSts->CWOnOff_Lte21_S, (INT8U*)&g_IRoSts->CurrCWOnOff_Lte21_S, CW_RVS_LTE21_S, (INT8S *)&g_UpNodeSts->Rvs0OutPwr_Lte21[0], g_IRoSts->Lte21SisoUse, Sts->Rvs0Attn_Lte21);
		CWMeasureResultVal(g_IRoSts->CWOnOff_Lte21_M, (INT8U*)&g_IRoSts->CurrCWOnOff_Lte21_M, CW_RVS_LTE21_M, (INT8S *)&g_UpNodeSts->Rvs1OutPwr_Lte21[0], g_IRoSts->Lte21MimoUse, Sts->Rvs1Attn_Lte21);
	}
	else
 */
	{
		if (RvsBrPathSel((ST_RVS_PATH_SEL *)&Sts->RvsPathSel_Lte21.Data[0], UnitBrID) == 0) 	//main
		{
			memcpy((INT8U *)&g_UpNodeSts->SpuriousRvs0OutPwr_Lte21[0], (INT8U *)&Sts->Rvs0OutPwr_Lte21[0], 2);
			memcpy((INT8U *)&g_UpNodeSts->SpuriousRvs1OutPwr_Lte21[0], (INT8U *)&Sts->Rvs1OutPwr_Lte21[0], 2);

			CWMeasureResultVal(g_IRoSts->CWOnOff_Lte21_S, (INT8U*)&g_IRoSts->CurrCWOnOff_Lte21_S, CW_RVS_LTE21_S, (INT8S *)&g_UpNodeSts->Rvs0OutPwr_Lte21[0], g_IRoSts->Lte21SisoUse, Sts->Rvs0Attn_Lte21);
			CWMeasureResultVal(g_IRoSts->CWOnOff_Lte21_M, (INT8U*)&g_IRoSts->CurrCWOnOff_Lte21_M, CW_RVS_LTE21_M, (INT8S *)&g_UpNodeSts->Rvs1OutPwr_Lte21[0], g_IRoSts->Lte21MimoUse, Sts->Rvs1Attn_Lte21);
		}
		else
		{
			memcpy((INT8U *)&g_UpNodeSts->SpuriousRvs0OutPwr_Lte21[0], (INT8U *)&Sts->Rvs1OutPwr_Lte21[0], 2);
			memcpy((INT8U *)&g_UpNodeSts->SpuriousRvs1OutPwr_Lte21[0], (INT8U *)&Sts->Rvs0OutPwr_Lte21[0], 2);

			CWMeasureResultVal(g_IRoSts->CWOnOff_Lte21_S, (INT8U*)&g_IRoSts->CurrCWOnOff_Lte21_S, CW_RVS_LTE21_S, (INT8S *)&g_UpNodeSts->Rvs1OutPwr_Lte21[0], g_IRoSts->Lte21SisoUse, Sts->Rvs1Attn_Lte21);
			CWMeasureResultVal(g_IRoSts->CWOnOff_Lte21_M, (INT8U*)&g_IRoSts->CurrCWOnOff_Lte21_M, CW_RVS_LTE21_M, (INT8S *)&g_UpNodeSts->Rvs0OutPwr_Lte21[0], g_IRoSts->Lte21MimoUse, Sts->Rvs0Attn_Lte21);
		}
	}

	memcpy((INT8U *)&g_UpNodeSts->Pci_Lte21[0], (INT8U *)&Sts->Pci_Lte21[0], 2);	 // 

}

void UpNodeDataCopy_Lte21_Clear(void)
{
	g_UpNodeSts->BtsUse.Lte21 = _UNUSE;
	g_UpNodeSts->UpNodeInLowAlarm_Lte21_S 	= ALARM;	//NORMAL;
	g_UpNodeSts->UpNodeInLowAlarm_Lte21_M 	= ALARM;	//NORMAL;

	memset((INT8U *)&g_UpNodeSts->Delay.Fwd0.Lte21, 0xFF, 2);
	memset((INT8U *)&g_UpNodeSts->Delay.Rvs0.Lte21, 0xFF, 2);

	memset((INT8U *)&g_UpNodeSts->DelayMeasureVal.Lte21, 0xFF, 2);

	g_UpNodeSts->LinkDelay.Fwd0_Lte21 = 0x00;	
	g_UpNodeSts->LinkDelay.Rvs0_Lte21 = 0x00;	
	
	g_UpNodeSts->LinkDelay.Fwd1_Lte21 = 0x00;	 
	g_UpNodeSts->LinkDelay.Rvs1_Lte21 = 0x00;	 

	g_UpNodeSts->Rvs0OutPwr_Lte21[0] = 0xC4;	//-60
	g_UpNodeSts->Rvs0OutPwr_Lte21[1] = 0x00;	//-60
	
	g_UpNodeSts->Rvs1OutPwr_Lte21[0] = 0xC4;	//-60
	g_UpNodeSts->Rvs1OutPwr_Lte21[1] = 0x00;	//-60

	g_UpNodeSts->SpuriousRvs0OutPwr_Lte21[0] = 0xC4;	//-60
	g_UpNodeSts->SpuriousRvs0OutPwr_Lte21[1] = 0x00;	//-60
	
	g_UpNodeSts->SpuriousRvs1OutPwr_Lte21[0] = 0xC4;	//-60
	g_UpNodeSts->SpuriousRvs1OutPwr_Lte21[1] = 0x00;	//-60

	memset((INT8U *)&g_UpNodeSts->Pci_Lte21[0], 0xFF, 2);	 //PCI 

	g_UpNodeSts->DelaySet_Lte21[0] = 0xFF;
	g_UpNodeSts->DelaySet_Lte21[1] = 0xFF;
	
}


void UpNodeDataCopy_2G(INT8U UnitBrID, INT8U SrvNode, ST_UpnodeBroadStr *Sts)
{
	g_UpNodeSts->BtsUse._2G = _USE;
	g_SysSts->SvcNode_2G_Sec1 = SrvNode;

	if (SrvNode == SVC_NODE_QEiMHS)
	{
		g_UpNodeSts->UpNodeInLowAlarm_2G_S	= Sts->QEiMHSAlm.FwdInLowLmt_2G;	
		g_UpNodeSts->UpNodeLocalAlarm_2G 	= Sts->QEiMHSAlm.LocalFail_2G;		//2017-01-24 tnl
		//memcpy((INT8U *)&g_UpNodeSts->DelayMeasureVal._2G[0], (INT8U *)&g_IRoSts->DelayMeasureVal[0], 2);	 // 0 = EiMHS, Delay 
	}
	else if (SrvNode == SVC_NODE_QiMHS)
	{
		g_UpNodeSts->UpNodeInLowAlarm_2G_S 	= Sts->QiMHSAlm.FwdInLowLmt_2G;	
		g_UpNodeSts->UpNodeLocalAlarm_2G 	= Sts->QiMHSAlm.LocalFail_2G;		//2017-01-24 tnl
		//memcpy((INT8U *)&g_UpNodeSts->DelayMeasureVal._2G[0], (INT8U *)&g_IRoSts->DelayMeasureVal[2], 2);	 // 0 = iMHS, Delay 
	}
	else if (SrvNode == SVC_NODE_QiSHS)
	{
		g_UpNodeSts->UpNodeInLowAlarm_2G_S 	= Sts->QiSHSAlm.FwdInLowLmt_2G;	
		g_UpNodeSts->UpNodeLocalAlarm_2G 	= Sts->QiSHSAlm.LocalFail_2G;		//2017-01-24 tnl
		//memcpy((INT8U *)&g_UpNodeSts->DelayMeasureVal._2G[0], (INT8U *)&g_IRoSts->DelayMeasureVal[4], 2);	 // 0 = iSHS, Delay 
	}

//	g_UpNodeSts->FwdDigInPwr._2G = Sts->FwdDigInPwr._2G;
//	g_UpNodeSts->FwdDigInPwr._2G = Sts->FwdDigInPwr._2G;
	memcpy((INT8U *)&g_UpNodeSts->FA_2G, 	 (INT8U *)&Sts->FA_2G, 		6);
	memcpy((INT8U *)&g_UpNodeSts->CdmaFAPwr, (INT8U *)&Sts->CdmaFAPwr, 	8);
	//memcpy((INT8U *)&g_UpNodeSts->RssiFa[0], (INT8U *)&Sts->RssiFa[0], 3);
	memcpy((INT8U *)&g_UpNodeSts->EvdoFaLdOnOff[0], (INT8U *)&Sts->EvdoFaLdOnOff[0], 3);

	if ((g_IRoSts->CWOnOff_2G_S == ENABLE) || (g_IRoSts->CWOnOff_2G_M == ENABLE))
	{
		memcpy((INT8U *)&g_UpNodeSts->Rvs0OutPwr_2G[0], (INT8U *)&Sts->Rvs0OutPwr_2G[0], 2);
		memcpy((INT8U *)&g_UpNodeSts->Rvs1OutPwr_2G[0], (INT8U *)&Sts->Rvs1OutPwr_2G[0], 2);
	}

/*
	if (SrvNode == SVC_NODE_QEiMHS)
	{
		memcpy((INT8U *)&g_UpNodeSts->SpuriousRvsOutPwr_2G[0], (INT8U *)&Sts->Rvs0OutPwr_2G[0], 2);

		CWMeasureResultVal(g_IRoSts->CWOnOff_2G_S, (INT8U*)&g_IRoSts->CurrCWOnOff_2G_S, CW_RVS_2G_S, (INT8S *)&g_UpNodeSts->Rvs0OutPwr_2G[0], g_IRoSts->CdmaUse, Sts->Rvs0Attn_2G);
		CWMeasureResultVal(g_IRoSts->CWOnOff_2G_M, (INT8U*)&g_IRoSts->CurrCWOnOff_3G_M, CW_RVS_2G_M, (INT8S *)&g_UpNodeSts->Rvs1OutPwr_2G[0], g_IRoSts->CdmaUse, Sts->Rvs1Attn_2G);
	}
	else
 */
	{
		if (RvsBrPathSel((ST_RVS_PATH_SEL *)&Sts->RvsPathSel_2G.Data[0], UnitBrID) == 0) 	//main
		{
			CWMeasureResultVal(g_IRoSts->CWOnOff_2G_S, (INT8U*)&g_IRoSts->CurrCWOnOff_2G_S, CW_RVS_2G_S, (INT8S *)&g_UpNodeSts->Rvs0OutPwr_2G[0], g_IRoSts->CdmaUse, Sts->Rvs0Attn_2G);
			CWMeasureResultVal(g_IRoSts->CWOnOff_2G_M, (INT8U*)&g_IRoSts->CurrCWOnOff_2G_M, CW_RVS_2G_M, (INT8S *)&g_UpNodeSts->Rvs1OutPwr_2G[0], g_IRoSts->CdmaUse, Sts->Rvs1Attn_2G);
			memcpy((INT8U *)&g_UpNodeSts->SpuriousRvsOutPwr_2G[0], (INT8U *)&Sts->Rvs0OutPwr_2G[0], 2);
		}
		else
		{
			CWMeasureResultVal(g_IRoSts->CWOnOff_2G_S, (INT8U*)&g_IRoSts->CurrCWOnOff_2G_S, CW_RVS_2G_S, (INT8S *)&g_UpNodeSts->Rvs1OutPwr_2G[0], g_IRoSts->CdmaUse, Sts->Rvs1Attn_2G);
			CWMeasureResultVal(g_IRoSts->CWOnOff_2G_M, (INT8U*)&g_IRoSts->CurrCWOnOff_2G_M, CW_RVS_2G_M, (INT8S *)&g_UpNodeSts->Rvs0OutPwr_2G[0], g_IRoSts->CdmaUse, Sts->Rvs0Attn_2G);
			memcpy((INT8U *)&g_UpNodeSts->SpuriousRvsOutPwr_2G[0], (INT8U *)&Sts->Rvs1OutPwr_2G[0], 2);
		}
	}
		
	
	g_SysSts->BroadSts.FaOffFlag_2G = FALSE;	

}


void UpNodeDataCopy_2G_Clear(void)
{
	g_UpNodeSts->BtsUse._2G = _UNUSE;
	g_UpNodeSts->UpNodeInLowAlarm_2G_S = ALARM;	//NORMAL;

	g_UpNodeSts->Rvs0OutPwr_2G[0] = 0xC4;	// -60
	g_UpNodeSts->Rvs0OutPwr_2G[1] = 0x00;	// -60	

	g_UpNodeSts->Rvs1OutPwr_2G[0] = 0xC4;	// -60
	g_UpNodeSts->Rvs1OutPwr_2G[1] = 0x00;	//
	
	g_UpNodeSts->SpuriousRvsOutPwr_2G[0] = 0xC4;	// -60
	g_UpNodeSts->SpuriousRvsOutPwr_2G[1] = 0x00;	// -60	

	g_UpNodeSts->UpNodeLocalAlarm_2G 	= NORMAL;		//2017-01-24 tnl
	
}


void UpNodeDataCopy_3G(INT8U UnitBrID, INT8U SrvNode, ST_UpnodeBroadStr *Sts)
{
	g_UpNodeSts->BtsUse._3G = _USE;
	g_SysSts->SvcNode_3G_Sec1 = SrvNode;

	g_UpNodeSts->Manufacture = Sts->Manufacture;

	if (SrvNode == SVC_NODE_QEiMHS)
	{
		g_UpNodeSts->UpNodeInLowAlarm_3G 	= Sts->QEiMHSAlm.FwdInLowLmt_3G;	
		g_UpNodeSts->UpNodeLocalAlarm_3G 	= Sts->QEiMHSAlm.LocalFail_3G;		//2017-01-24 tnl
		memcpy((INT8U *)&g_UpNodeSts->DelayMeasureVal._3G[0], (INT8U *)&g_IRoSts->DelayMeasureVal[0], 2);	 // 0 = EiMHS, Delay 
	}
	else if (SrvNode == SVC_NODE_QiMHS)
	{
		g_UpNodeSts->UpNodeInLowAlarm_3G 	= Sts->QiMHSAlm.FwdInLowLmt_3G;	
		g_UpNodeSts->UpNodeLocalAlarm_3G 	= Sts->QiMHSAlm.LocalFail_3G;		//2017-01-24 tnl
		memcpy((INT8U *)&g_UpNodeSts->DelayMeasureVal._3G[0], (INT8U *)&g_IRoSts->DelayMeasureVal[2], 2);	 // 0 = iMHS, Delay 
	}
	else if (SrvNode == SVC_NODE_QiSHS)
	{
		g_UpNodeSts->UpNodeInLowAlarm_3G 	= Sts->QiSHSAlm.FwdInLowLmt_3G;	
		g_UpNodeSts->UpNodeLocalAlarm_3G 	= Sts->QiSHSAlm.LocalFail_3G;		//2017-01-24 tnl
		memcpy((INT8U *)&g_UpNodeSts->DelayMeasureVal._3G[0], (INT8U *)&g_IRoSts->DelayMeasureVal[4], 2);	 // 0 = iSHS, Delay 
	}

//	g_UpNodeSts->FwdDigInPwr._3G = Sts->FwdDigInPwr._3G;
//	g_UpNodeSts->FwdDigInPwr._3G = Sts->FwdDigInPwr._3G;
	memcpy((INT8U *)&g_UpNodeSts->FA_3G, 	(INT8U *)&Sts->FA_3G, 		4);
//2016-10-25		memcpy((INT8U *)&g_UpNodeSts->FA_Ext3G, (INT8U *)&Sts->FA_Ext3G, 	4);

	if ((g_IRoSts->CWOnOff_3G_S == ENABLE) || (g_IRoSts->CWOnOff_3G_M == ENABLE))
	{
		memcpy((INT8U *)&g_UpNodeSts->Rvs0OutPwr_3G[0], (INT8U *)&Sts->Rvs0OutPwr_3G[0], 2);
		memcpy((INT8U *)&g_UpNodeSts->Rvs1OutPwr_3G[0], (INT8U *)&Sts->Rvs1OutPwr_3G[0], 2);
	}

/*
	if (SrvNode == SVC_NODE_QEiMHS)
	{
		//2016-10-25	if (g_IRoSts->SectorModeUse._3G == _UNUSE)
		//2016-10-25	{
			memcpy((INT8U *)&g_UpNodeSts->SpuriousRvs0OutPwr_3G[0], (INT8U *)&Sts->Rvs0OutPwr_3G[0], 2);
			memcpy((INT8U *)&g_UpNodeSts->SpuriousRvs1OutPwr_3G[0], (INT8U *)&Sts->Rvs1OutPwr_3G[0], 2);

			CWMeasureResultVal(g_IRoSts->CWOnOff_3G_S, (INT8U*)&g_IRoSts->CurrCWOnOff_3G_S, CW_RVS_3G_S, (INT8S *)&g_UpNodeSts->Rvs0OutPwr_3G[0], g_IRoSts->WcdmaUse, Sts->Rvs0Attn_3G);
			CWMeasureResultVal(g_IRoSts->CWOnOff_3G_M, (INT8U*)&g_IRoSts->CurrCWOnOff_3G_M, CW_RVS_3G_M, (INT8S *)&g_UpNodeSts->Rvs1OutPwr_3G[0], g_IRoSts->WcdmaUse, Sts->Rvs1Attn_3G);
		//2016-10-25	}
	}
	else
 */
	{
		//2016-10-25	if (g_IRoSts->SectorModeUse._3G == _UNUSE)
		//2016-10-25	{
			if (RvsBrPathSel((ST_RVS_PATH_SEL *)&Sts->RvsPathSel_3G.Data[0], UnitBrID) == 0) 	//main
			{
				CWMeasureResultVal(g_IRoSts->CWOnOff_3G_S, (INT8U*)&g_IRoSts->CurrCWOnOff_3G_S, CW_RVS_3G_S, (INT8S *)&g_UpNodeSts->Rvs0OutPwr_3G[0], g_IRoSts->WcdmaUse, Sts->Rvs0Attn_3G);
				CWMeasureResultVal(g_IRoSts->CWOnOff_3G_M, (INT8U*)&g_IRoSts->CurrCWOnOff_3G_M, CW_RVS_3G_M, (INT8S *)&g_UpNodeSts->Rvs1OutPwr_3G[0], g_IRoSts->WcdmaUse, Sts->Rvs1Attn_3G);

				memcpy((INT8U *)&g_UpNodeSts->SpuriousRvs0OutPwr_3G[0], (INT8U *)&Sts->Rvs0OutPwr_3G[0], 2);
				memcpy((INT8U *)&g_UpNodeSts->SpuriousRvs1OutPwr_3G[0], (INT8U *)&Sts->Rvs1OutPwr_3G[0], 2);
			}
			else
			{
				CWMeasureResultVal(g_IRoSts->CWOnOff_3G_S, (INT8U*)&g_IRoSts->CurrCWOnOff_3G_S, CW_RVS_3G_S, (INT8S *)&g_UpNodeSts->Rvs1OutPwr_3G[0], g_IRoSts->WcdmaUse, Sts->Rvs1Attn_3G);
				CWMeasureResultVal(g_IRoSts->CWOnOff_3G_M, (INT8U*)&g_IRoSts->CurrCWOnOff_3G_M, CW_RVS_3G_M, (INT8S *)&g_UpNodeSts->Rvs0OutPwr_3G[0], g_IRoSts->WcdmaUse, Sts->Rvs0Attn_3G);

				memcpy((INT8U *)&g_UpNodeSts->SpuriousRvs0OutPwr_3G[0], (INT8U *)&Sts->Rvs1OutPwr_3G[0], 2);
				memcpy((INT8U *)&g_UpNodeSts->SpuriousRvs1OutPwr_3G[0], (INT8U *)&Sts->Rvs0OutPwr_3G[0], 2);
			}
		//2016-10-25	}
	}
		
	
	memcpy((INT8U *)&g_UpNodeSts->Psc_3G[0], (INT8U *)&Sts->Psc_3G[0], 2);	 	
	g_SysSts->BroadSts.FaOffFlag_3G = FALSE;	

}

void UpNodeDataCopy_3G_Clear(void)
{
	g_UpNodeSts->BtsUse._3G = _UNUSE;
	g_UpNodeSts->UpNodeInLowAlarm_3G = ALARM;	//NORMAL;

	g_UpNodeSts->Manufacture = 0x00;
	memset((INT8U *)&g_UpNodeSts->Delay.Fwd0._3G, 0xFF, 2);
	memset((INT8U *)&g_UpNodeSts->Delay.Rvs0._3G, 0xFF, 2);

	memset((INT8U *)&g_UpNodeSts->DelayMeasureVal._3G, 0xFF, 2);

	g_UpNodeSts->LinkDelay.Fwd_3G = 0x00;	
	g_UpNodeSts->LinkDelay.Rvs_3G = 0x00;	


	g_UpNodeSts->Rvs0OutPwr_3G[0] = 0xC4;	// -60
	g_UpNodeSts->Rvs0OutPwr_3G[1] = 0x00;	// -60	

	g_UpNodeSts->Rvs1OutPwr_3G[0] = 0xC4;	// -60
	g_UpNodeSts->Rvs1OutPwr_3G[1] = 0x00;	//
	
	g_UpNodeSts->SpuriousRvs0OutPwr_3G[0] = 0xC4;	// -60
	g_UpNodeSts->SpuriousRvs0OutPwr_3G[1] = 0x00;	// -60	

	g_UpNodeSts->SpuriousRvs1OutPwr_3G[0] = 0xC4;	// -60
	g_UpNodeSts->SpuriousRvs1OutPwr_3G[1] = 0x00;	// -60	

	memset((INT8U *)&g_UpNodeSts->Psc_3G[0], 0xFF, 2);	 //PSC 

	g_UpNodeSts->UpNodeLocalAlarm_3G 	= NORMAL;		//2017-01-24 tnl

}



#ifdef NEVER	//2016-10-18	
void UpNodeDataCopy_Ext3G(INT8U UnitBrID, INT8U SrvNode, ST_UpnodeBroadStr *Sts)
{
	g_UpNodeSts->BtsUse.Ext3G = _USE;
	g_SysSts->SvcNode_Ext3G_Sec1 = SrvNode;

	g_UpNodeSts->Manufacture = Sts->Manufacture;

	if (SrvNode == SVC_NODE_QEiMHS)
	{
		g_UpNodeSts->UpNodeInLowAlarm_Ext3G 	= Sts->QEiMHSAlm.FwdInLowLmt_Ext3G;	
		memcpy((INT8U *)&g_UpNodeSts->DelayMeasureVal.Ext3G[0], (INT8U *)&g_IRoSts->DelayMeasureVal[0], 2);	 // 0 = EiMHS, Delay 
	}
	else if (SrvNode == SVC_NODE_QiMHS)
	{
		g_UpNodeSts->UpNodeInLowAlarm_Ext3G 	= Sts->QiMHSAlm.FwdInLowLmt_Ext3G;	
		memcpy((INT8U *)&g_UpNodeSts->DelayMeasureVal.Ext3G[0], (INT8U *)&g_IRoSts->DelayMeasureVal[2], 2);	 // 0 = iMHS, Delay 
	}
	else if (SrvNode == SVC_NODE_QiSHS)
	{
		g_UpNodeSts->UpNodeInLowAlarm_Ext3G 	= Sts->QiSHSAlm.FwdInLowLmt_Ext3G;	
		memcpy((INT8U *)&g_UpNodeSts->DelayMeasureVal.Ext3G[0], (INT8U *)&g_IRoSts->DelayMeasureVal[4], 2);	 // 0 = iSHS, Delay 
	}

//	g_UpNodeSts->FwdDigInPwr.Ext3G = Sts->FwdDigInPwr._3G;
//	g_UpNodeSts->FwdDigInPwr.Ext3G = Sts->FwdDigInPwr._3G;
	memcpy((INT8U *)&g_UpNodeSts->FA_Ext3G, (INT8U *)&Sts->FA_Ext3G, 	4);

	if ((g_IRoSts->CWOnOff_3G_S == ENABLE) || (g_IRoSts->CWOnOff_3G_M == ENABLE))
	{
		memcpy((INT8U *)&g_UpNodeSts->Rvs0OutPwr_Ext3G[0], (INT8U *)&Sts->Rvs0OutPwr_Ext3G[0], 2);
		memcpy((INT8U *)&g_UpNodeSts->Rvs1OutPwr_Ext3G[0], (INT8U *)&Sts->Rvs1OutPwr_Ext3G[0], 2);
	}


	if (SrvNode == SVC_NODE_QEiMHS)
	{
		if (g_IRoSts->SectorModeUse._3G == _USE)
		{
			memcpy((INT8U *)&g_UpNodeSts->SpuriousRvs0OutPwr_Ext3G[0], (INT8U *)&Sts->Rvs0OutPwr_Ext3G[0], 2);
			memcpy((INT8U *)&g_UpNodeSts->SpuriousRvs1OutPwr_Ext3G[0], (INT8U *)&Sts->Rvs1OutPwr_Ext3G[0], 2);

			CWMeasureResultVal(g_IRoSts->CWOnOff_3G_S, (INT8U*)&g_IRoSts->CurrCWOnOff_3G_S, CW_RVS_3G_S, (INT8S *)&g_UpNodeSts->Rvs0OutPwr_Ext3G[0], g_IRoSts->WcdmaUse, Sts->Rvs0Attn_Ext3G);
			CWMeasureResultVal(g_IRoSts->CWOnOff_3G_M, (INT8U*)&g_IRoSts->CurrCWOnOff_3G_M, CW_RVS_3G_M, (INT8S *)&g_UpNodeSts->Rvs1OutPwr_Ext3G[0], g_IRoSts->WcdmaUse, Sts->Rvs1Attn_Ext3G);
		}
	}
	else
	{
		if (g_IRoSts->SectorModeUse._3G == _USE)
		{
			if (RvsBrPathSel((ST_RVS_PATH_SEL *)&Sts->RvsPathSel_3G.Data[0], UnitBrID) == 0) 	//main
			{
				CWMeasureResultVal(g_IRoSts->CWOnOff_3G_S, (INT8U*)&g_IRoSts->CurrCWOnOff_3G_S, CW_RVS_3G_S, (INT8S *)&g_UpNodeSts->Rvs0OutPwr_Ext3G[0], g_IRoSts->WcdmaUse, Sts->Rvs0Attn_Ext3G);
				CWMeasureResultVal(g_IRoSts->CWOnOff_3G_M, (INT8U*)&g_IRoSts->CurrCWOnOff_3G_M, CW_RVS_3G_M, (INT8S *)&g_UpNodeSts->Rvs0OutPwr_Ext3G[0], g_IRoSts->WcdmaUse, Sts->Rvs0Attn_Ext3G);

				memcpy((INT8U *)&g_UpNodeSts->SpuriousRvs0OutPwr_Ext3G[0], (INT8U *)&Sts->Rvs0OutPwr_Ext3G[0], 2);
				memcpy((INT8U *)&g_UpNodeSts->SpuriousRvs1OutPwr_Ext3G[0], (INT8U *)&Sts->Rvs0OutPwr_Ext3G[0], 2);
			}
			else
			{
				CWMeasureResultVal(g_IRoSts->CWOnOff_3G_S, (INT8U*)&g_IRoSts->CurrCWOnOff_3G_S, CW_RVS_3G_S, (INT8S *)&g_UpNodeSts->Rvs1OutPwr_Ext3G[0], g_IRoSts->WcdmaUse, Sts->Rvs1Attn_Ext3G);
				CWMeasureResultVal(g_IRoSts->CWOnOff_3G_M, (INT8U*)&g_IRoSts->CurrCWOnOff_3G_M, CW_RVS_3G_M, (INT8S *)&g_UpNodeSts->Rvs1OutPwr_Ext3G[0], g_IRoSts->WcdmaUse, Sts->Rvs1Attn_Ext3G);

				memcpy((INT8U *)&g_UpNodeSts->SpuriousRvs0OutPwr_3G[0], (INT8U *)&Sts->Rvs1OutPwr_Ext3G[0], 2);
				memcpy((INT8U *)&g_UpNodeSts->SpuriousRvs1OutPwr_3G[0], (INT8U *)&Sts->Rvs1OutPwr_Ext3G[0], 2);
			}
		}
	}
		
	
	memcpy((INT8U *)&g_UpNodeSts->Psc_Ext3G[0], (INT8U *)&Sts->Psc_3G[0], 2);	 	
	//g_SysSts->BroadSts.FaOffFlag_3G = FALSE;	

}

void UpNodeDataCopy_Ext3G_Clear(void)
{
	g_UpNodeSts->BtsUse.Ext3G = _UNUSE;
	g_UpNodeSts->UpNodeInLowAlarm_Ext3G = NORMAL;
		
	memset((INT8U *)&g_UpNodeSts->Delay.Fwd0.Ext3G, 0xFF, 2);
	memset((INT8U *)&g_UpNodeSts->Delay.Rvs0.Ext3G, 0xFF, 2);

	memset((INT8U *)&g_UpNodeSts->DelayMeasureVal.Ext3G, 0xFF, 2);

	g_UpNodeSts->LinkDelay.FwdExt3G = 0x00;
	g_UpNodeSts->LinkDelay.RvsExt3G = 0x00;

	
	g_UpNodeSts->Rvs0OutPwr_Ext3G[0] = 0xC4;	// -60
	g_UpNodeSts->Rvs0OutPwr_Ext3G[1] = 0x00;	// -60	

	g_UpNodeSts->Rvs1OutPwr_Ext3G[0] = 0xC4;	// -60
	g_UpNodeSts->Rvs1OutPwr_Ext3G[1] = 0x00;	// -60	

	g_UpNodeSts->SpuriousRvs0OutPwr_Ext3G[0] = 0xC4;	// -60
	g_UpNodeSts->SpuriousRvs0OutPwr_Ext3G[1] = 0x00;	// -60	

	g_UpNodeSts->SpuriousRvs1OutPwr_Ext3G[0] = 0xC4;	// -60
	g_UpNodeSts->SpuriousRvs1OutPwr_Ext3G[1] = 0x00;	// -60	

	memset((INT8U *)&g_UpNodeSts->Psc_Ext3G[0], 0xFF, 2);	 //PSC 

}
#endif /* NEVER */

INT8U RvsBrPathSel(ST_RVS_PATH_SEL *PathSel, INT8U BrID)
{
	INT8U Ret = 0; //0:Main, 1:Div

		 if (BrID == 1) Ret = PathSel->Br1;
	else if (BrID == 2) Ret = PathSel->Br2; 
	else if (BrID == 3) Ret = PathSel->Br3; 
	else if (BrID == 4) Ret = PathSel->Br4; 
	else if (BrID == 5) Ret = PathSel->Br5; 
	else if (BrID == 6) Ret = PathSel->Br6; 
	else if (BrID == 7) Ret = PathSel->Br7; 
	else if (BrID == 8) Ret = PathSel->Br8; 

	return Ret;
}

INT32S ConvLevelOneByte(INT8S *lvl)
{
	INT32S tmpPwr = lvl[1];

	     if(tmpPwr >  7) 	tmpPwr = 10;
	else if(tmpPwr >  2) 	tmpPwr = 5;
	else if(tmpPwr > -3)	tmpPwr = 0;
	else if(tmpPwr > -8)	tmpPwr = -5;
	else					tmpPwr = -10;

	tmpPwr = (lvl[0]*10 + tmpPwr);
	return (INT32S)((tmpPwr*2L)/10L);
}

void CWMeasureResultVal(INT8U OnOff, INT8U* CurrOnOff, INT8U Path, INT8S *RvsPwr, INT8U USE, INT8U RvsAttn)
{
	//Gain 25초과, 65 미만값 일 경우  한번만 Rvs Attn 적용. ATTN 못 받거나 범위 벗어나면 Gain 40으로 설정.

	INT32S curOutPwr = 0;
			
	if (USE != _USE) return;

	if (DebugCheckFunc(DEBUG_3TH_CW_MEASURE_RESULT, DEBUG_2ND_TX_ENABLE))
	{
		fw_dbgf( D_INFO, VT_BLUE "RvsSelfTestOnOff[%d]\n" VT_END, g_SysSts->SelfSts.RvsSelfTestOnOff);	
	}	

	if (g_SysSts->SelfSts.RvsSelfTestOnOff == ENABLE) return;		//2014-02-26 역뱡향 사전 진단 기능시 Rvs Gain Update 하지 않음.
	
	curOutPwr = ConvLevelOneByte(RvsPwr);


	if (DebugCheckFunc(DEBUG_3TH_CW_MEASURE_RESULT, DEBUG_2ND_TX_ENABLE))
	{
		fw_dbgf( D_COM_CK, VT_BLUE "Path[%d OnOff [%d], CurrOnOff[%d], curOutPwr[%d]\n" VT_END, Path, OnOff,*CurrOnOff, curOutPwr);
	}

	switch(Path)
	{
		case CW_RVS_2G_S :
			if (OnOff == ENABLE)
			{
					 if (curOutPwr <= (-60*2)) {}	//계산 안함. 
				else if ((curOutPwr + (50*2)) <= 0) 	g_IRoSts->RvsGain_2G_S = 0;
				else 								 	g_IRoSts->RvsGain_2G_S = (50*2) + curOutPwr;	
			}
			if (OnOff != *CurrOnOff)
			{
				*CurrOnOff = OnOff;
				if (OnOff == DISABLE) WriteEEprom(Bp_RvsGain_2G_S, g_IRoSts->RvsGain_2G_S);
			}
		break;	

		case CW_RVS_2G_M :
			if (OnOff == ENABLE)
			{
					 if (curOutPwr <= (-60*2)) {}	//계산 안함. 
				else if ((curOutPwr + (50*2)) <= 0) 	g_IRoSts->RvsGain_2G_M = 0;
				else 								 	g_IRoSts->RvsGain_2G_M = (50*2) + curOutPwr;	
			}
			if (OnOff != *CurrOnOff)
			{
				*CurrOnOff = OnOff;
				if (OnOff == DISABLE) WriteEEprom(Bp_RvsGain_2G_M, g_IRoSts->RvsGain_2G_M);
			}
		break;			
	
		case CW_RVS_3G_S :
			if (OnOff == ENABLE)
			{
					 if (curOutPwr <= (-60*2)) {}	//계산 안함. 
				else if ((curOutPwr + (50*2)) <= 0) 	g_IRoSts->RvsGain_3G_S = 0;
				else 								 	g_IRoSts->RvsGain_3G_S = (50*2) + curOutPwr;	
			}
			if (OnOff != *CurrOnOff)
			{
				*CurrOnOff = OnOff;
				if (OnOff == DISABLE) WriteEEprom(Bp_RvsGain_3G_S, g_IRoSts->RvsGain_3G_S);
			}
		break;	

		case CW_RVS_3G_M :
			if (OnOff == ENABLE)
			{
					 if (curOutPwr <= (-60*2)) {}	//계산 안함. 
				else if ((curOutPwr + (50*2)) <= 0) 	g_IRoSts->RvsGain_3G_M = 0;
				else 								 	g_IRoSts->RvsGain_3G_M = (50*2) + curOutPwr;	
			}
			if (OnOff != *CurrOnOff)
			{
				*CurrOnOff = OnOff;
				if (OnOff == DISABLE) WriteEEprom(Bp_RvsGain_3G_M, g_IRoSts->RvsGain_3G_M);
			}
		break;	

		case CW_RVS_LTE08_S :
			if (OnOff == ENABLE)
			{
					 if (curOutPwr <= (-60*2)) {}	//계산 안함. 
				else if ((curOutPwr + (50*2)) <= 0) 	g_IRoSts->RvsGain_Lte08_S = 0;
				else 								 	g_IRoSts->RvsGain_Lte08_S = (50*2) + curOutPwr;	
			}
			if (OnOff != *CurrOnOff)
			{
				*CurrOnOff = OnOff;
				if (OnOff == DISABLE) WriteEEprom(Bp_RvsGain_Lte08_S, g_IRoSts->RvsGain_Lte08_S);
			}
		break;	
		
		case CW_RVS_LTE08_M :
			if (OnOff == ENABLE)
			{
					 if (curOutPwr <= (-60*2)) {}	//계산 안함. 
				else if ((curOutPwr + (50*2)) <= 0) 	g_IRoSts->RvsGain_Lte08_M = 0;
				else 								 	g_IRoSts->RvsGain_Lte08_M = (50*2) + curOutPwr;	
			}
			if (OnOff != *CurrOnOff)
			{
				*CurrOnOff = OnOff;
				if (OnOff == DISABLE) WriteEEprom(Bp_RvsGain_Lte08_M, g_IRoSts->RvsGain_Lte08_M);
			}
		break;	

		case CW_RVS_LTE18_S :
			if (OnOff == ENABLE)
			{
					 if (curOutPwr <= (-60*2)) {}	//계산 안함. 
				else if ((curOutPwr + (50*2)) <= 0) 	g_IRoSts->RvsGain_Lte18_S = 0;
				else 								 	g_IRoSts->RvsGain_Lte18_S = (50*2) + curOutPwr;	
			}
			if (OnOff != *CurrOnOff)
			{
				*CurrOnOff = OnOff;
				if (OnOff == DISABLE) WriteEEprom(Bp_RvsGain_Lte18_S, g_IRoSts->RvsGain_Lte18_S);
			}
		break;	
		
		case CW_RVS_LTE18_M :
			if (OnOff == ENABLE)
			{
					 if (curOutPwr <= (-60*2)) {}	//계산 안함. 
				else if ((curOutPwr + (50*2)) <= 0) 	g_IRoSts->RvsGain_Lte18_M = 0;
				else 								 	g_IRoSts->RvsGain_Lte18_M = (50*2) + curOutPwr;	
			}
			if (OnOff != *CurrOnOff)
			{
				*CurrOnOff = OnOff;
				if (OnOff == DISABLE) WriteEEprom(Bp_RvsGain_Lte18_M, g_IRoSts->RvsGain_Lte18_M);
			}
		break;			
		case CW_RVS_LTE21_S :
			if (OnOff == ENABLE)
			{
					 if (curOutPwr <= (-60*2)) {}	//계산 안함. 
				else if ((curOutPwr + (50*2)) <= 0) 	g_IRoSts->RvsGain_Lte21_S = 0;
				else 								 	g_IRoSts->RvsGain_Lte21_S = (50*2) + curOutPwr;	
			}
			if (OnOff != *CurrOnOff)
			{
				*CurrOnOff = OnOff;
				if (OnOff == DISABLE) WriteEEprom(Bp_RvsGain_Lte21_S, g_IRoSts->RvsGain_Lte21_S);
			}
		break;	
		
		case CW_RVS_LTE21_M :
			if (OnOff == ENABLE)
			{
					 if (curOutPwr <= (-60*2)) {}	//계산 안함. 
				else if ((curOutPwr + (50*2)) <= 0) 	g_IRoSts->RvsGain_Lte21_M = 0;
				else 								 	g_IRoSts->RvsGain_Lte21_M = (50*2) + curOutPwr;	
			}
			if (OnOff != *CurrOnOff)
			{
				*CurrOnOff = OnOff;
				if (OnOff == DISABLE) WriteEEprom(Bp_RvsGain_Lte21_M, g_IRoSts->RvsGain_Lte21_M);
			}
		break;	
	
		case CW_RVS_LTE26_20M_S :
			if (OnOff == ENABLE)
			{
					 if (curOutPwr <= (-60*2)) {}	//계산 안함. 
				else if ((curOutPwr + (50*2)) <= 0) 	g_IRoSts->RvsGain_Lte26_20M_S = 0;
				else 								 	g_IRoSts->RvsGain_Lte26_20M_S = (50*2) + curOutPwr;	
			}
			if (OnOff != *CurrOnOff)
			{
				*CurrOnOff = OnOff;
				if (OnOff == DISABLE) WriteEEprom(Bp_RvsGain_Lte26_20M_S, g_IRoSts->RvsGain_Lte26_20M_S);
			}
		break;	
		
		case CW_RVS_LTE26_20M_M :
			if (OnOff == ENABLE)
			{
					 if (curOutPwr <= (-60*2)) {}	//계산 안함. 
				else if ((curOutPwr + (50*2)) <= 0) 	g_IRoSts->RvsGain_Lte26_20M_M = 0;
				else 								 	g_IRoSts->RvsGain_Lte26_20M_M = (50*2) + curOutPwr;	
			}
			if (OnOff != *CurrOnOff)
			{
				*CurrOnOff = OnOff;
				if (OnOff == DISABLE) WriteEEprom(Bp_RvsGain_Lte26_20M_M, g_IRoSts->RvsGain_Lte26_20M_M);
			}
		break;	
		case CW_RVS_LTE26_10M_S :
			if (OnOff == ENABLE)
			{
					 if (curOutPwr <= (-60*2)) {}	//계산 안함. 
				else if ((curOutPwr + (50*2)) <= 0) 	g_IRoSts->RvsGain_Lte26_10M_S = 0;
				else 								 	g_IRoSts->RvsGain_Lte26_10M_S = (50*2) + curOutPwr;	
			}
			if (OnOff != *CurrOnOff)
			{
				*CurrOnOff = OnOff;
				if (OnOff == DISABLE) WriteEEprom(Bp_RvsGain_Lte26_10M_S, g_IRoSts->RvsGain_Lte26_10M_S);
			}
		break;	
		
		case CW_RVS_LTE26_10M_M :
			if (OnOff == ENABLE)
			{
					 if (curOutPwr <= (-60*2)) {}	//계산 안함. 
				else if ((curOutPwr + (50*2)) <= 0) 	g_IRoSts->RvsGain_Lte26_10M_M = 0;
				else 								 	g_IRoSts->RvsGain_Lte26_10M_M = (50*2) + curOutPwr;	
			}
			if (OnOff != *CurrOnOff)
			{
				*CurrOnOff = OnOff;
				if (OnOff == DISABLE) WriteEEprom(Bp_RvsGain_Lte26_10M_M, g_IRoSts->RvsGain_Lte26_10M_M);
			}
		break;	
	}

	if (DebugCheckFunc(DEBUG_3TH_CW_MEASURE_RESULT, DEBUG_2ND_TX_ENABLE))
	{
		fw_dbgf( D_COM_CK, VT_BLUE "RvsGain_2G      [%d]\n" VT_END, g_IRoSts->RvsGain_2G_S);
		fw_dbgf( D_COM_CK, VT_BLUE "RvsGain_3G      [%d]\n" VT_END, g_IRoSts->RvsGain_3G_S);
		fw_dbgf( D_COM_CK, VT_BLUE "RvsGain_3G_M    [%d]\n" VT_END, g_IRoSts->RvsGain_3G_M);
		fw_dbgf( D_COM_CK, VT_BLUE "RvsGain_Lte08_S [%d]\n" VT_END, g_IRoSts->RvsGain_Lte08_S);
		fw_dbgf( D_COM_CK, VT_BLUE "RvsGain_Lte08_M [%d]\n" VT_END, g_IRoSts->RvsGain_Lte08_M);
		fw_dbgf( D_COM_CK, VT_BLUE "RvsGain_Lte18_S [%d]\n" VT_END, g_IRoSts->RvsGain_Lte18_S);
		fw_dbgf( D_COM_CK, VT_BLUE "RvsGain_Lte18_M [%d]\n" VT_END, g_IRoSts->RvsGain_Lte18_M);
		fw_dbgf( D_COM_CK, VT_BLUE "RvsGain_Lte21_S [%d]\n" VT_END, g_IRoSts->RvsGain_Lte21_S);
		fw_dbgf( D_COM_CK, VT_BLUE "RvsGain_Lte21_M [%d]\n" VT_END, g_IRoSts->RvsGain_Lte21_M);
		fw_dbgf( D_COM_CK, VT_BLUE "RvsGain_Lte26_20M_S[%d]\n" VT_END, g_IRoSts->RvsGain_Lte26_20M_S);
		fw_dbgf( D_COM_CK, VT_BLUE "RvsGain_Lte26_20M_M[%d]\n" VT_END, g_IRoSts->RvsGain_Lte26_20M_M);
		fw_dbgf( D_COM_CK, VT_BLUE "RvsGain_Lte26_10M_S[%d]\n" VT_END, g_IRoSts->RvsGain_Lte26_10M_S);	//2016-05-24
		fw_dbgf( D_COM_CK, VT_BLUE "RvsGain_Lte26_10M_M[%d]\n" VT_END, g_IRoSts->RvsGain_Lte26_10M_M);	//2016-05-24
	}	
}	
/////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////


/////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////
// Timetick
/////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////

void GetLocalDate(ST_SYSTIME *CurrTime, INT32U *TimeInforCnt)
{
//	INT8U Ret = FALSE;
	time_t Now_Time;
	struct tm  Now_sTime;
	struct tm *ptr_stime;

 //	double TimeGap = 0;


	Now_sTime.tm_year   = (2000 - 1900) + CurrTime->Year;	// 1900year start
	if (CurrTime->Month > 0)
		Now_sTime.tm_mon    = CurrTime->Month -1;         	// Month 0 Start
	else
		Now_sTime.tm_mon    = 0;    
	Now_sTime.tm_mday   = CurrTime->Day;
	Now_sTime.tm_hour   = 0;//CurrTime->Hour;
	Now_sTime.tm_min    = 0;//CurrTime->Minute;
	Now_sTime.tm_sec    = 0;//CurrTime->Second;
	Now_sTime.tm_isdst  = 0;			

	//2016-10-14 Now_Time = mktime(&Now_sTime) + (*TimeInforCnt);

	Now_Time = mktime(&Now_sTime) + ((*TimeInforCnt) % 86401);			//86400 -> 1Sec * 24 시
	if (DebugCheckFunc(DEBUG_3TH_AUTO_REPORT, DEBUG_2ND_TX_ENABLE))
		fw_dbgf(D_INFO, VT_GREEN "Now_Time[%d] TimeInforCnt[%d]\n" VT_END, Now_Time, *TimeInforCnt);
	
	// nosemgrep: kisa.kisa-c-null-dereference
	ptr_stime = localtime( &Now_Time );	//semgrep	ptr_stime = localtime( &Now_Time);
	if (ptr_stime == NULL)
	{
		memset(CurrTime, 0, sizeof(*CurrTime));
		return;
	}

	if (ptr_stime->tm_year < 100)
	{
		CurrTime->Year 		= 0;
		CurrTime->Month 	= 0;
	    CurrTime->Day 		= 0;
	    //CurrTime->Hour 		= 0;
	    //CurrTime->Minute 	= 0;
	    //CurrTime->Second 	= 0;
	}
	else
	{
		CurrTime->Year 		= ptr_stime->tm_year - 100;		//200-1900
	    CurrTime->Month 	= ptr_stime->tm_mon  + 1;
	    CurrTime->Day 		= ptr_stime->tm_mday;
	    //CurrTime->Hour 		= ptr_stime->tm_hour;
	    //CurrTime->Minute 	= ptr_stime->tm_min;
	    //CurrTime->Second 	= ptr_stime->tm_sec;
	}
	
    //CurrTime->Month 	= ptr_stime->tm_mon  + 1;
    //CurrTime->Day 		= ptr_stime->tm_mday;
    CurrTime->Hour 		= ptr_stime->tm_hour;
    CurrTime->Minute 	= ptr_stime->tm_min;
    CurrTime->Second 	= ptr_stime->tm_sec;

#ifdef NEVER
	CurrTime->Year 		= ptr_stime->tm_year - 100;		//200-1900
    CurrTime->Month 	= ptr_stime->tm_mon  + 1;
    CurrTime->Day 		= ptr_stime->tm_mday;
    CurrTime->Hour 		= ptr_stime->tm_hour;
    CurrTime->Minute 	= ptr_stime->tm_min;
    CurrTime->Second 	= ptr_stime->tm_sec;
#endif /* NEVER */

}

void TimeTickCal(void)
{
//	ST_IROStsStr *Sts = g_IRoSts;
	INT8U i = 0;
	INT32U TimeInforCnt = 0;	//2021-09-24		//2021-03-23
//	INT8U SchdulingModeFlag = SCHDULING_NOT_USE;


	if (!TimeOverCheck(TimerSysTick)) return ;
	TimerRegist(TimerSysTick, Time1Sec);
//2021-09-24		//2021-03-23	g_SysSts->TimeInforCnt++;
	if ( ++g_SysSts->TimeInforCnt >= 86400 )  	//2021-09-24		//2021-03-23
	{
		g_SysSts->TimeInforCnt = 0;//2021-09-24		//2021-03-23
		TimeInforCnt = 86400;
	}
	else TimeInforCnt = g_SysSts->TimeInforCnt;

	if (TimeOverCheck(TimerSysTick)) 
	{
		g_SysSts->AlarmReportTestMode = FALSE;
	}

	if (DebugCheckFunc(DEBUG_3TH_ALARM_REPORT, DEBUG_2ND_TX_ENABLE))
	{
		fw_dbgf( D_COM_CK, VT_RED "AlarmReportTestMode[%d]\n" VT_END, g_SysSts->AlarmReportTestMode);
	}		

	//2016-09-05
	if (GetiRoRcuType() != __MiBOS_IRO_MIMO)
	{
		g_IRoSts->Lte08MimoUse = _UNUSE;
		g_IRoSts->Lte18MimoUse = _UNUSE;
		g_IRoSts->Lte21MimoUse = _UNUSE;
		g_IRoSts->Lte26MimoUse = _UNUSE;
	}


	GetLocalDate((ST_SYSTIME *)&g_IRoSts->Systemdatetime, &TimeInforCnt);	//2021-09-24	//2021-03-23	g_SysSts->TimeInforCnt);



	if (g_SysSts->AmpSts.BattExtTimeCnt++ >= 300) 
	{	
		g_SysSts->AmpSts.BattExtTimeCnt = 400;		//300 = 5Min
	}	

#if 0	//2020-05-06 20pncr
	if (g_SysSts->AmpSts.MimoStandbyModeTimeCnt_Lte08++ >= 20) 	//20Sec
	{	
		g_SysSts->AmpSts.MimoStandbyModeTimeCnt_Lte08 = 30;		
	}

	if (g_SysSts->AmpSts.MimoStandbyModeTimeCnt_Lte18++ >= 20) 	//20Sec
	{	
		g_SysSts->AmpSts.MimoStandbyModeTimeCnt_Lte18 = 30;		
	}	

	if (g_SysSts->AmpSts.MimoStandbyModeTimeCnt_Lte21++ >= 20) 	//20Sec
	{	
		g_SysSts->AmpSts.MimoStandbyModeTimeCnt_Lte21 = 30;		
	}

	if (g_SysSts->AmpSts.MimoStandbyModeTimeCnt_Lte26++ >= 20) 	//20Sec
	{	
		g_SysSts->AmpSts.MimoStandbyModeTimeCnt_Lte26 = 30;		
	}	
#endif

	


	IRoTreeUpDate();
	TopologyInstallUpdate();
	
	if (DebugCheckFunc(DEBUG_3TH_TIME_TICK_CAL, DEBUG_2ND_TX_ENABLE))
	{
		fw_dbgf( D_TH, VT_BLUE "BattExtTimeCnt[%d]\n" VT_END, g_SysSts->AmpSts.BattExtTimeCnt);
		fw_dbgf( D_TH, VT_BLUE "MimoStandbyModeTimeCnt_Lte08[%d]\n" VT_END, g_SysSts->AmpSts.MimoStandbyModeTimeCnt_Lte08);
		fw_dbgf( D_TH, VT_BLUE "MimoStandbyModeTimeCnt_Lte18[%d]\n" VT_END, g_SysSts->AmpSts.MimoStandbyModeTimeCnt_Lte18);
		fw_dbgf( D_TH, VT_BLUE "MimoStandbyModeTimeCnt_Lte21[%d]\n" VT_END, g_SysSts->AmpSts.MimoStandbyModeTimeCnt_Lte21);
		fw_dbgf( D_TH, VT_BLUE "MimoStandbyModeTimeCnt_Lte26[%d]\n" VT_END, g_SysSts->AmpSts.MimoStandbyModeTimeCnt_Lte26);
	}

	if (DebugCheckFunc(DEBUG_3TH_ROOTFS_KERNEL_VERSION, DEBUG_2ND_TX_ENABLE))
	{



		fw_dbgf( D_TH, VT_BLUE "BootStrap Version %s \n" VT_END, get_version_bootstrap());
		fw_dbgf( D_TH, VT_BLUE "U-Boot    Version %s \n" VT_END, get_version_uboot());
		fw_dbgf( D_TH, VT_BLUE "Kernenl   Version %s \n" VT_END, get_version_kernel());
		fw_dbgf( D_TH, VT_BLUE "Rootfs    Version %s \n" VT_END, get_version_rootfs());

		fw_dbgf( D_TH, VT_RED  "DL[0x%X], [%d,%d,%d,%d  %d,%d,%d,%d %d %d,%d\n" VT_END, 
					g_SysSts->DLSts.DownloadFlag.Data,	
					g_SysSts->DLSts.DownloadFlag.Pau_WLte21_Siso,	
					g_SysSts->DLSts.DownloadFlag.Pau_2G_Lte08_Siso,
					g_SysSts->DLSts.DownloadFlag.Pau_Lte18_Siso,	
					g_SysSts->DLSts.DownloadFlag.Pau_Lte26_Siso,	
					g_SysSts->DLSts.DownloadFlag.Pau_WLte21_Mimo,	
					g_SysSts->DLSts.DownloadFlag.Pau_Lte08_Mimo,	
					g_SysSts->DLSts.DownloadFlag.Pau_Lte18_Mimo,	
					g_SysSts->DLSts.DownloadFlag.Pau_Lte26_Mimo,	
					g_SysSts->DLSts.DownloadFlag.Psu,	
					g_SysSts->DLSts.DownloadFlag.Dtu_Siso,	
					g_SysSts->DLSts.DownloadFlag.Dtu_Mimo);	
	}
	
	if (DebugCheckFunc(DEBUG_3TH_GUI_ID_PASSWORD, DEBUG_2ND_TX_ENABLE))
	{
		fw_dbgf( D_TH, VT_BLUE "GUI ID %s " VT_END, g_IRoSts->GuiID);
		for ( i = 0; i < 11; i++) fw_dbg( D_TH, VT_BLUE "[0x%x] " VT_END, g_IRoSts->GuiID[i]);
		fw_dbgf( D_TH, VT_BLUE "\n" VT_END);
		
		fw_dbgf( D_TH, VT_BLUE "GUI PW %s \n" VT_END, g_IRoSts->GuiPassWord);
		for ( i = 0; i < 11; i++) fw_dbg( D_TH, VT_BLUE "[0x%x] " VT_END, g_IRoSts->GuiPassWord[i]);
		fw_dbgf( D_TH, VT_BLUE "\n" VT_END);
	}
	if (DebugCheckFunc(DEBUG_3TH_UPNODE_IN_LOW_ALM, DEBUG_2ND_TX_ENABLE))
	{
		fw_dbgf( D_TH, VT_CYAN "QEiMHS Flag, Alm 2G      [%d][%d]\n" VT_END, g_QEiMHSBroadSts->QEiMHSFlag.FwdInLowLmt_2G , g_QEiMHSBroadSts->QEiMHSAlm.FwdInLowLmt_2G);
		fw_dbgf( D_TH, VT_CYAN "QiMHS  Flag, Alm 2G      [%d][%d]\n" VT_END, g_QiMHSBroadSts->QiMHSFlag.FwdInLowLmt_2G   , g_QiMHSBroadSts->QiMHSAlm.FwdInLowLmt_2G);
		fw_dbgf( D_TH, VT_CYAN "QiSHS1 Flag, Alm 2G      [%d][%d]\n" VT_END, g_QiSHSBroadSts[0].QiSHSFlag.FwdInLowLmt_2G , g_QiSHSBroadSts[0].QiSHSAlm.FwdInLowLmt_2G);
		fw_dbgf( D_TH, VT_CYAN "QiSHS2 Flag, Alm 2G      [%d][%d]\n" VT_END, g_QiSHSBroadSts[1].QiSHSFlag.FwdInLowLmt_2G , g_QiSHSBroadSts[1].QiSHSAlm.FwdInLowLmt_2G);
		fw_dbgf( D_TH, VT_CYAN "QiSHS3 Flag, Alm 2G      [%d][%d]\n" VT_END, g_QiSHSBroadSts[2].QiSHSFlag.FwdInLowLmt_2G , g_QiSHSBroadSts[2].QiSHSAlm.FwdInLowLmt_2G);
		fw_dbgf( D_TH, "\n");
		fw_dbgf( D_TH, VT_CYAN "QEiMHS Flag, Alm 3G      [%d][%d]\n" VT_END, g_QEiMHSBroadSts->QEiMHSFlag.FwdInLowLmt_3G , g_QEiMHSBroadSts->QEiMHSAlm.FwdInLowLmt_3G);
		fw_dbgf( D_TH, VT_CYAN "QiMHS  Flag, Alm 3G      [%d][%d]\n" VT_END, g_QiMHSBroadSts->QiMHSFlag.FwdInLowLmt_3G   , g_QiMHSBroadSts->QiMHSAlm.FwdInLowLmt_3G);
		fw_dbgf( D_TH, VT_CYAN "QiSHS1 Flag, Alm 3G      [%d][%d]\n" VT_END, g_QiSHSBroadSts[0].QiSHSFlag.FwdInLowLmt_3G , g_QiSHSBroadSts[0].QiSHSAlm.FwdInLowLmt_3G);
		fw_dbgf( D_TH, VT_CYAN "QiSHS2 Flag, Alm 3G      [%d][%d]\n" VT_END, g_QiSHSBroadSts[1].QiSHSFlag.FwdInLowLmt_3G , g_QiSHSBroadSts[1].QiSHSAlm.FwdInLowLmt_3G);
		fw_dbgf( D_TH, VT_CYAN "QiSHS3 Flag, Alm 3G      [%d][%d]\n" VT_END, g_QiSHSBroadSts[2].QiSHSFlag.FwdInLowLmt_3G , g_QiSHSBroadSts[2].QiSHSAlm.FwdInLowLmt_3G);
		fw_dbgf( D_TH, "\n");
		fw_dbgf( D_TH, VT_CYAN "QEiMHS Flag, Alm Ext_3G  [%d][%d]\n" VT_END, g_QEiMHSBroadSts->QEiMHSFlag.FwdInLowLmt_Ext3G , g_QEiMHSBroadSts->QEiMHSAlm.FwdInLowLmt_Ext3G);
		fw_dbgf( D_TH, VT_CYAN "QiMHS  Flag, Alm Ext_3G  [%d][%d]\n" VT_END, g_QiMHSBroadSts->QiMHSFlag.FwdInLowLmt_Ext3G   , g_QiMHSBroadSts->QiMHSAlm.FwdInLowLmt_Ext3G);
		fw_dbgf( D_TH, VT_CYAN "QiSHS1 Flag, Alm Ext_3G  [%d][%d]\n" VT_END, g_QiSHSBroadSts[0].QiSHSFlag.FwdInLowLmt_Ext3G , g_QiSHSBroadSts[0].QiSHSAlm.FwdInLowLmt_Ext3G);
		fw_dbgf( D_TH, VT_CYAN "QiSHS2 Flag, Alm Ext_3G  [%d][%d]\n" VT_END, g_QiSHSBroadSts[1].QiSHSFlag.FwdInLowLmt_Ext3G , g_QiSHSBroadSts[1].QiSHSAlm.FwdInLowLmt_Ext3G);
		fw_dbgf( D_TH, VT_CYAN "QiSHS3 Flag, Alm Ext_3G  [%d][%d]\n" VT_END, g_QiSHSBroadSts[2].QiSHSFlag.FwdInLowLmt_Ext3G , g_QiSHSBroadSts[2].QiSHSAlm.FwdInLowLmt_Ext3G);
		fw_dbgf( D_TH, "\n");
		fw_dbgf( D_TH, VT_CYAN "QEiMHS Flag, Alm Lte21_S [%d][%d]\n" VT_END, g_QEiMHSBroadSts->QEiMHSFlag.FwdInLowLmt_Lte21_S , g_QEiMHSBroadSts->QEiMHSAlm.FwdInLowLmt_Lte21_S);
		fw_dbgf( D_TH, VT_CYAN "QiMHS  Flag, Alm Lte21_S [%d][%d]\n" VT_END, g_QiMHSBroadSts->QiMHSFlag.FwdInLowLmt_Lte21_S   , g_QiMHSBroadSts->QiMHSAlm.FwdInLowLmt_Lte21_S);
		fw_dbgf( D_TH, VT_CYAN "QiSHS1 Flag, Alm Lte21_S [%d][%d]\n" VT_END, g_QiSHSBroadSts[0].QiSHSFlag.FwdInLowLmt_Lte21_S , g_QiSHSBroadSts[0].QiSHSAlm.FwdInLowLmt_Lte21_S);
		fw_dbgf( D_TH, VT_CYAN "QiSHS2 Flag, Alm Lte21_S [%d][%d]\n" VT_END, g_QiSHSBroadSts[1].QiSHSFlag.FwdInLowLmt_Lte21_S , g_QiSHSBroadSts[1].QiSHSAlm.FwdInLowLmt_Lte21_S);
		fw_dbgf( D_TH, VT_CYAN "QiSHS3 Flag, Alm Lte21_S [%d][%d]\n" VT_END, g_QiSHSBroadSts[2].QiSHSFlag.FwdInLowLmt_Lte21_S , g_QiSHSBroadSts[2].QiSHSAlm.FwdInLowLmt_Lte21_S);
		fw_dbgf( D_TH, "\n");
		fw_dbgf( D_TH, VT_CYAN "QEiMHS Flag, Alm Lte21_M [%d][%d]\n" VT_END, g_QEiMHSBroadSts->QEiMHSFlag.FwdInLowLmt_Lte21_M , g_QEiMHSBroadSts->QEiMHSAlm.FwdInLowLmt_Lte21_M);
		fw_dbgf( D_TH, VT_CYAN "QiMHS  Flag, Alm Lte21_M [%d][%d]\n" VT_END, g_QiMHSBroadSts->QiMHSFlag.FwdInLowLmt_Lte21_M   , g_QiMHSBroadSts->QiMHSAlm.FwdInLowLmt_Lte21_M);
		fw_dbgf( D_TH, VT_CYAN "QiSHS1 Flag, Alm Lte21_M [%d][%d]\n" VT_END, g_QiSHSBroadSts[0].QiSHSFlag.FwdInLowLmt_Lte21_M , g_QiSHSBroadSts[0].QiSHSAlm.FwdInLowLmt_Lte21_M);
		fw_dbgf( D_TH, VT_CYAN "QiSHS2 Flag, Alm Lte21_M [%d][%d]\n" VT_END, g_QiSHSBroadSts[1].QiSHSFlag.FwdInLowLmt_Lte21_M , g_QiSHSBroadSts[1].QiSHSAlm.FwdInLowLmt_Lte21_M);
		fw_dbgf( D_TH, VT_CYAN "QiSHS3 Flag, Alm Lte21_M [%d][%d]\n" VT_END, g_QiSHSBroadSts[2].QiSHSFlag.FwdInLowLmt_Lte21_M , g_QiSHSBroadSts[2].QiSHSAlm.FwdInLowLmt_Lte21_M);
		fw_dbgf( D_TH, "\n");
		fw_dbgf( D_TH, VT_CYAN "QEiMHS Flag, Alm Lte08_S [%d][%d]\n" VT_END, g_QEiMHSBroadSts->QEiMHSFlag.FwdInLowLmt_Lte08_S , g_QEiMHSBroadSts->QEiMHSAlm.FwdInLowLmt_Lte08_S);
		fw_dbgf( D_TH, VT_CYAN "QiMHS  Flag, Alm Lte08_S [%d][%d]\n" VT_END, g_QiMHSBroadSts->QiMHSFlag.FwdInLowLmt_Lte08_S   , g_QiMHSBroadSts->QiMHSAlm.FwdInLowLmt_Lte08_S);
		fw_dbgf( D_TH, VT_CYAN "QiSHS1 Flag, Alm Lte08_S [%d][%d]\n" VT_END, g_QiSHSBroadSts[0].QiSHSFlag.FwdInLowLmt_Lte08_S , g_QiSHSBroadSts[0].QiSHSAlm.FwdInLowLmt_Lte08_S);
		fw_dbgf( D_TH, VT_CYAN "QiSHS2 Flag, Alm Lte08_S [%d][%d]\n" VT_END, g_QiSHSBroadSts[1].QiSHSFlag.FwdInLowLmt_Lte08_S , g_QiSHSBroadSts[1].QiSHSAlm.FwdInLowLmt_Lte08_S);
		fw_dbgf( D_TH, VT_CYAN "QiSHS3 Flag, Alm Lte08_S [%d][%d]\n" VT_END, g_QiSHSBroadSts[2].QiSHSFlag.FwdInLowLmt_Lte08_S , g_QiSHSBroadSts[2].QiSHSAlm.FwdInLowLmt_Lte08_S);
		fw_dbgf( D_TH, "\n");
		fw_dbgf( D_TH, VT_CYAN "QEiMHS Flag, Alm Lte08_M [%d][%d]\n" VT_END, g_QEiMHSBroadSts->QEiMHSFlag.FwdInLowLmt_Lte08_M , g_QEiMHSBroadSts->QEiMHSAlm.FwdInLowLmt_Lte08_M);
		fw_dbgf( D_TH, VT_CYAN "QiMHS  Flag, Alm Lte08_M [%d][%d]\n" VT_END, g_QiMHSBroadSts->QiMHSFlag.FwdInLowLmt_Lte08_M   , g_QiMHSBroadSts->QiMHSAlm.FwdInLowLmt_Lte08_M);
		fw_dbgf( D_TH, VT_CYAN "QiSHS1 Flag, Alm Lte08_M [%d][%d]\n" VT_END, g_QiSHSBroadSts[0].QiSHSFlag.FwdInLowLmt_Lte08_M , g_QiSHSBroadSts[0].QiSHSAlm.FwdInLowLmt_Lte08_M);
		fw_dbgf( D_TH, VT_CYAN "QiSHS2 Flag, Alm Lte08_M [%d][%d]\n" VT_END, g_QiSHSBroadSts[1].QiSHSFlag.FwdInLowLmt_Lte08_M , g_QiSHSBroadSts[1].QiSHSAlm.FwdInLowLmt_Lte08_M);
		fw_dbgf( D_TH, VT_CYAN "QiSHS3 Flag, Alm Lte08_M [%d][%d]\n" VT_END, g_QiSHSBroadSts[2].QiSHSFlag.FwdInLowLmt_Lte08_M , g_QiSHSBroadSts[2].QiSHSAlm.FwdInLowLmt_Lte08_M);
		fw_dbgf( D_TH, "\n");
		fw_dbgf( D_TH, VT_CYAN "QEiMHS Flag, Alm Lte18_S [%d][%d]\n" VT_END, g_QEiMHSBroadSts->QEiMHSFlag.FwdInLowLmt_Lte18_S , g_QEiMHSBroadSts->QEiMHSAlm.FwdInLowLmt_Lte18_S);
		fw_dbgf( D_TH, VT_CYAN "QiMHS  Flag, Alm Lte18_S [%d][%d]\n" VT_END, g_QiMHSBroadSts->QiMHSFlag.FwdInLowLmt_Lte18_S   , g_QiMHSBroadSts->QiMHSAlm.FwdInLowLmt_Lte18_S);
		fw_dbgf( D_TH, VT_CYAN "QiSHS1 Flag, Alm Lte18_S [%d][%d]\n" VT_END, g_QiSHSBroadSts[0].QiSHSFlag.FwdInLowLmt_Lte18_S , g_QiSHSBroadSts[0].QiSHSAlm.FwdInLowLmt_Lte18_S);
		fw_dbgf( D_TH, VT_CYAN "QiSHS2 Flag, Alm Lte18_S [%d][%d]\n" VT_END, g_QiSHSBroadSts[1].QiSHSFlag.FwdInLowLmt_Lte18_S , g_QiSHSBroadSts[1].QiSHSAlm.FwdInLowLmt_Lte18_S);
		fw_dbgf( D_TH, VT_CYAN "QiSHS3 Flag, Alm Lte18_S [%d][%d]\n" VT_END, g_QiSHSBroadSts[2].QiSHSFlag.FwdInLowLmt_Lte18_S , g_QiSHSBroadSts[2].QiSHSAlm.FwdInLowLmt_Lte18_S);
		fw_dbgf( D_TH, "\n");
		fw_dbgf( D_TH, VT_CYAN "QEiMHS Flag, Alm Lte18_M [%d][%d]\n" VT_END, g_QEiMHSBroadSts->QEiMHSFlag.FwdInLowLmt_Lte18_M , g_QEiMHSBroadSts->QEiMHSAlm.FwdInLowLmt_Lte18_M);
		fw_dbgf( D_TH, VT_CYAN "QiMHS  Flag, Alm Lte18_M [%d][%d]\n" VT_END, g_QiMHSBroadSts->QiMHSFlag.FwdInLowLmt_Lte18_M   , g_QiMHSBroadSts->QiMHSAlm.FwdInLowLmt_Lte18_M);
		fw_dbgf( D_TH, VT_CYAN "QiSHS1 Flag, Alm Lte18_M [%d][%d]\n" VT_END, g_QiSHSBroadSts[0].QiSHSFlag.FwdInLowLmt_Lte18_M , g_QiSHSBroadSts[0].QiSHSAlm.FwdInLowLmt_Lte18_M);
		fw_dbgf( D_TH, VT_CYAN "QiSHS2 Flag, Alm Lte18_M [%d][%d]\n" VT_END, g_QiSHSBroadSts[1].QiSHSFlag.FwdInLowLmt_Lte18_M , g_QiSHSBroadSts[1].QiSHSAlm.FwdInLowLmt_Lte18_M);
		fw_dbgf( D_TH, VT_CYAN "QiSHS3 Flag, Alm Lte18_M [%d][%d]\n" VT_END, g_QiSHSBroadSts[2].QiSHSFlag.FwdInLowLmt_Lte18_M , g_QiSHSBroadSts[2].QiSHSAlm.FwdInLowLmt_Lte18_M);
		fw_dbgf( D_TH, "\n");
		fw_dbgf( D_TH, VT_CYAN "QEiMHS Flag, Alm Lte26_S [%d][%d]\n" VT_END, g_QEiMHSBroadSts->QEiMHSFlag.FwdInLowLmt_Lte26_20M_S , g_QEiMHSBroadSts->QEiMHSAlm.FwdInLowLmt_Lte26_20M_S);
		fw_dbgf( D_TH, VT_CYAN "QiMHS  Flag, Alm Lte26_S [%d][%d]\n" VT_END, g_QiMHSBroadSts->QiMHSFlag.FwdInLowLmt_Lte26_20M_S   , g_QiMHSBroadSts->QiMHSAlm.FwdInLowLmt_Lte26_20M_S);
		fw_dbgf( D_TH, VT_CYAN "QiSHS1 Flag, Alm Lte26_S [%d][%d]\n" VT_END, g_QiSHSBroadSts[0].QiSHSFlag.FwdInLowLmt_Lte26_20M_S , g_QiSHSBroadSts[0].QiSHSAlm.FwdInLowLmt_Lte26_20M_S);
		fw_dbgf( D_TH, VT_CYAN "QiSHS2 Flag, Alm Lte26_S [%d][%d]\n" VT_END, g_QiSHSBroadSts[1].QiSHSFlag.FwdInLowLmt_Lte26_20M_S , g_QiSHSBroadSts[1].QiSHSAlm.FwdInLowLmt_Lte26_20M_S);
		fw_dbgf( D_TH, VT_CYAN "QiSHS3 Flag, Alm Lte26_S [%d][%d]\n" VT_END, g_QiSHSBroadSts[2].QiSHSFlag.FwdInLowLmt_Lte26_20M_S , g_QiSHSBroadSts[2].QiSHSAlm.FwdInLowLmt_Lte26_20M_S);
		fw_dbgf( D_TH, "\n");
		fw_dbgf( D_TH, VT_CYAN "QEiMHS Flag, Alm Lte26_M [%d][%d]\n" VT_END, g_QEiMHSBroadSts->QEiMHSFlag.FwdInLowLmt_Lte26_20M_M , g_QEiMHSBroadSts->QEiMHSAlm.FwdInLowLmt_Lte26_20M_M);
		fw_dbgf( D_TH, VT_CYAN "QiMHS  Flag, Alm Lte26_M [%d][%d]\n" VT_END, g_QiMHSBroadSts->QiMHSFlag.FwdInLowLmt_Lte26_20M_M   , g_QiMHSBroadSts->QiMHSAlm.FwdInLowLmt_Lte26_20M_M);
		fw_dbgf( D_TH, VT_CYAN "QiSHS1 Flag, Alm Lte26_M [%d][%d]\n" VT_END, g_QiSHSBroadSts[0].QiSHSFlag.FwdInLowLmt_Lte26_20M_M , g_QiSHSBroadSts[0].QiSHSAlm.FwdInLowLmt_Lte26_20M_M);
		fw_dbgf( D_TH, VT_CYAN "QiSHS2 Flag, Alm Lte26_M [%d][%d]\n" VT_END, g_QiSHSBroadSts[1].QiSHSFlag.FwdInLowLmt_Lte26_20M_M , g_QiSHSBroadSts[1].QiSHSAlm.FwdInLowLmt_Lte26_20M_M);
		fw_dbgf( D_TH, VT_CYAN "QiSHS3 Flag, Alm Lte26_M [%d][%d]\n" VT_END, g_QiSHSBroadSts[2].QiSHSFlag.FwdInLowLmt_Lte26_20M_M , g_QiSHSBroadSts[2].QiSHSAlm.FwdInLowLmt_Lte26_20M_M);
		fw_dbgf( D_TH, "\n");
		fw_dbgf( D_TH, VT_CYAN "QEiMHS Flag, Alm Lte26_S [%d][%d]\n" VT_END, g_QEiMHSBroadSts->QEiMHSFlag.FwdInLowLmt_Lte26_10M_S , g_QEiMHSBroadSts->QEiMHSAlm.FwdInLowLmt_Lte26_10M_S);
		fw_dbgf( D_TH, VT_CYAN "QiMHS  Flag, Alm Lte26_S [%d][%d]\n" VT_END, g_QiMHSBroadSts->QiMHSFlag.FwdInLowLmt_Lte26_10M_S   , g_QiMHSBroadSts->QiMHSAlm.FwdInLowLmt_Lte26_10M_S);
		fw_dbgf( D_TH, VT_CYAN "QiSHS1 Flag, Alm Lte26_S [%d][%d]\n" VT_END, g_QiSHSBroadSts[0].QiSHSFlag.FwdInLowLmt_Lte26_10M_S , g_QiSHSBroadSts[0].QiSHSAlm.FwdInLowLmt_Lte26_10M_S);
		fw_dbgf( D_TH, VT_CYAN "QiSHS2 Flag, Alm Lte26_S [%d][%d]\n" VT_END, g_QiSHSBroadSts[1].QiSHSFlag.FwdInLowLmt_Lte26_10M_S , g_QiSHSBroadSts[1].QiSHSAlm.FwdInLowLmt_Lte26_10M_S);
		fw_dbgf( D_TH, VT_CYAN "QiSHS3 Flag, Alm Lte26_S [%d][%d]\n" VT_END, g_QiSHSBroadSts[2].QiSHSFlag.FwdInLowLmt_Lte26_10M_S , g_QiSHSBroadSts[2].QiSHSAlm.FwdInLowLmt_Lte26_10M_S);
		fw_dbgf( D_TH, "\n");
		fw_dbgf( D_TH, VT_CYAN "QEiMHS Flag, Alm Lte26_M [%d][%d]\n" VT_END, g_QEiMHSBroadSts->QEiMHSFlag.FwdInLowLmt_Lte26_10M_M , g_QEiMHSBroadSts->QEiMHSAlm.FwdInLowLmt_Lte26_10M_M);
		fw_dbgf( D_TH, VT_CYAN "QiMHS  Flag, Alm Lte26_M [%d][%d]\n" VT_END, g_QiMHSBroadSts->QiMHSFlag.FwdInLowLmt_Lte26_10M_M   , g_QiMHSBroadSts->QiMHSAlm.FwdInLowLmt_Lte26_10M_M);
		fw_dbgf( D_TH, VT_CYAN "QiSHS1 Flag, Alm Lte26_M [%d][%d]\n" VT_END, g_QiSHSBroadSts[0].QiSHSFlag.FwdInLowLmt_Lte26_10M_M , g_QiSHSBroadSts[0].QiSHSAlm.FwdInLowLmt_Lte26_10M_M);
		fw_dbgf( D_TH, VT_CYAN "QiSHS2 Flag, Alm Lte26_M [%d][%d]\n" VT_END, g_QiSHSBroadSts[1].QiSHSFlag.FwdInLowLmt_Lte26_10M_M , g_QiSHSBroadSts[1].QiSHSAlm.FwdInLowLmt_Lte26_10M_M);
		fw_dbgf( D_TH, VT_CYAN "QiSHS3 Flag, Alm Lte26_M [%d][%d]\n" VT_END, g_QiSHSBroadSts[2].QiSHSFlag.FwdInLowLmt_Lte26_10M_M , g_QiSHSBroadSts[2].QiSHSAlm.FwdInLowLmt_Lte26_10M_M);
		fw_dbgf( D_TH, "\n");
		fw_dbgf( D_TH, VT_BLUE "UpNodeInLowAlarm_2G_S   [%d]\n" VT_END, g_UpNodeSts->UpNodeInLowAlarm_2G_S);
		fw_dbgf( D_TH, VT_BLUE "UpNodeInLowAlarm_3G     [%d]\n" VT_END, g_UpNodeSts->UpNodeInLowAlarm_3G);
//2016-10-25			fw_dbgf( D_TH, VT_BLUE "UpNodeInLowAlarm_Ext3G  [%d]\n" VT_END, g_UpNodeSts->UpNodeInLowAlarm_Ext3G);
		fw_dbgf( D_TH, VT_BLUE "UpNodeInLowAlarm_Lte21_S[%d]\n" VT_END, g_UpNodeSts->UpNodeInLowAlarm_Lte21_S);
		fw_dbgf( D_TH, VT_BLUE "UpNodeInLowAlarm_Lte21_M[%d]\n" VT_END, g_UpNodeSts->UpNodeInLowAlarm_Lte21_M);
		fw_dbgf( D_TH, VT_BLUE "UpNodeInLowAlarm_Lte08_S[%d]\n" VT_END, g_UpNodeSts->UpNodeInLowAlarm_Lte08_S);
		fw_dbgf( D_TH, VT_BLUE "UpNodeInLowAlarm_Lte08_M[%d]\n" VT_END, g_UpNodeSts->UpNodeInLowAlarm_Lte08_M);
		fw_dbgf( D_TH, VT_BLUE "UpNodeInLowAlarm_Lte18_S[%d]\n" VT_END, g_UpNodeSts->UpNodeInLowAlarm_Lte18_S);
		fw_dbgf( D_TH, VT_BLUE "UpNodeInLowAlarm_Lte18_M[%d]\n" VT_END, g_UpNodeSts->UpNodeInLowAlarm_Lte18_M);
		fw_dbgf( D_TH, VT_BLUE "UpNodeInLowAlarm_Lte26_S[%d]\n" VT_END, g_UpNodeSts->UpNodeInLowAlarm_Lte26_20M_S);
		fw_dbgf( D_TH, VT_BLUE "UpNodeInLowAlarm_Lte26_M[%d]\n" VT_END, g_UpNodeSts->UpNodeInLowAlarm_Lte26_20M_M);
		fw_dbgf( D_TH, VT_BLUE "UpNodeInLowAlarm_Lte26_S[%d]\n" VT_END, g_UpNodeSts->UpNodeInLowAlarm_Lte26_10M_S);
		fw_dbgf( D_TH, VT_BLUE "UpNodeInLowAlarm_Lte26_M[%d]\n" VT_END, g_UpNodeSts->UpNodeInLowAlarm_Lte26_10M_M);
		fw_dbgf( D_TH, "\n");
	}

	//Debug Mode Auto Off
	if (g_SysSts->Debug[0] == SET)
	{
		g_Debug->Enable = SET;

		if (g_SysSts->DebugOffCnt++ > 7200)
		{
			g_SysSts->DebugOffCnt = 0;
			g_SysSts->Debug[0] = RESET;
			g_SysSts->AlarmReportTestMode = FALSE;
		}
	}
	else 
	{
		g_Debug->Enable = RESET;
		g_SysSts->DebugOffCnt = 0;
	}

	for ( i = 0; i < PAU_MAX; i++)
	{
		if (g_AmpPtr[i].InitSetFlag == TRUE)
		{
			if (g_AmpPtr[i].InitSetCnt++ >= 10)
			{
				g_AmpPtr[i].InitSetCnt = 11;
			}
		}
		else
		{
			g_AmpPtr[i].InitSetCnt = 0;
		}
	}

	if (GetRoRcuFwState() == DL_STATE_RESET_WAIT)
	{
		if (g_SysSts->FwUpdateSts.Delay > 0) g_SysSts->FwUpdateSts.Delay--;
		g_IRoSts->MhsRoRcuDlState[1] = g_SysSts->FwUpdateSts.Delay;			//Sec
	}

	if (g_SysSts->CFnCCnt++ > 30)
	{
		g_SysSts->CFnCCnt = 40;
		if (AidCFnCStsCheck() == TRUE) 
		{
			//2015-11-01	if (g_SysSts->ConfigSts.LocalCtrlFlag == FALSE)
			{
				g_SysSts->ConfigSts.Timer = 0;	//2015-11-02	;				//Control Auto Report 바로 전송.
				g_SysSts->ConfigSts.RetryCnt = 0;			//Control Auto Report Retry Count Init
				g_SysSts->ConfigSts.AckFlag = FALSE;		//Control Auto Report ACK Init
				g_SysSts->ConfigSts.LocalCtrlFlag = TRUE;	//Control Auto Report Send Flag

				//fw_dbgf( D_COM_CK, VT_YELLOW "1ConfigAutoReportFunc\n" VT_END);	
			}
			//fw_dbgf( D_COM_CK, VT_YELLOW "2ConfigAutoReportFunc\n" VT_END);	

			if (DebugCheckFunc(DEBUG_3TH_CFNC, DEBUG_2ND_TX_ENABLE)) 
			{
				fw_dbgf( D_COM_CK, VT_YELLOW "AidCFnCStsCheck\n" VT_END);
				fw_dbgf( D_COM_CK, VT_YELLOW "ConfigSts[%d][%d][%d][%d]\n" VT_END, g_SysSts->ConfigSts.Timer, g_SysSts->ConfigSts.RetryCnt, g_SysSts->ConfigSts.AckFlag, g_SysSts->ConfigSts.LocalCtrlFlag);
				fw_dbgf( D_COM_CK, VT_YELLOW "subid[0x%x][0x%x][0x%x]\n" VT_END, g_SysSts->SysSubID.Data[0], g_SysSts->SysSubID.Data[1], g_SysSts->SysSubID.Data[2]);
			}		
					
		}

		if ((g_SysSts->CFCFirstSendFlag == FALSE) && (g_SysSts->BroadSts.ValidBroadcastTimeRecvFlag == TRUE))
		{
			memcpy(g_IRoCFCSts, g_IRoSts, sizeof(ST_IROStsStr));	//2016-01-05	
			g_SysSts->CtrlSts.Timer = 0;	//2015-11-02	;				//Control Auto Report 바로 전송.
			g_SysSts->CtrlSts.RetryCnt = 0;			//Control Auto Report Retry Count Init
			g_SysSts->CtrlSts.AckFlag = FALSE;		//Control Auto Report ACK Init
			g_SysSts->CtrlSts.LocalCtrlFlag = TRUE;	//Control Auto Report Send Flag
			
			g_SysSts->CFCFirstSendFlag = TRUE;
		}

		//2016-01-05	
		if ((AidCFCStsCheck() == TRUE) && (g_SysSts->CFCFirstSendFlag == TRUE))
		{
			g_SysSts->CtrlSts.Timer = 0;				//2015-11-02	1;				//Control Auto Report 바로 전송.
			g_SysSts->CtrlSts.RetryCnt = 0;			//Control Auto Report Retry Count Init
			g_SysSts->CtrlSts.AckFlag = FALSE;		//Control Auto Report ACK Init
			g_SysSts->CtrlSts.LocalCtrlFlag = TRUE;	//Control Auto Report Send Flag
		}	
	}

	//2015-11-05
	//AMP Fw Apply
	for ( i = 0; i < PAU_MAX; i++)
	{
		if (g_SysSts->FwUpdateSts.AmpApplyFlag[i] == TRUE)
		{
			if (g_SysSts->FwUpdateSts.AmpApplyTimeSec[i] != 0) 
			{
				g_SysSts->FwUpdateSts.AmpApplyTimeSec[i]--;
			}
			else
			{
				AmpResetRspsSet(i);
				g_SysSts->FwUpdateSts.AmpApplyFlag[i] = FALSE;
			}
		}

	}	

	//spurious
	for ( i = 0; i < PAU_PATH_INX_MAX; i++)
	{
		SpuriousAlarmCheckFunc(i, SPURIOUS_AIR_INX);
		SpuriousAlarmCheckFunc(i, SPURIOUS_INT_INX);
	}	
	SpuriousSumAlarmCheckFunc(SPURIOUS_AIR_INX);
	SpuriousSumAlarmCheckFunc(SPURIOUS_INT_INX);
	//
	

	DelayAutoSetFunc(FALSE);

	if (TreeChkcnt++ > 30)
	{
		if(memcmp( (char *)&g_IRoSts->CurriRoInstallInformation.QMHSInstall.Data[0], 
		           (char *)&g_IRoSts->iRoInstallInformation.QMHSInstall.Data[0], 2) != 0)
		{
			for ( i = 0; i < 2; i++) g_IRoSts->CurriRoInstallInformation.QMHSInstall.Data[i] = g_IRoSts->iRoInstallInformation.QMHSInstall.Data[i];
		}

		TreeChkcnt = 0;
	}


	if (((g_IRoSts->FpgaFrameID[DTU_SISO][2] >> 4) & 0x07) == (g_IRoSts->FpgaFrameID[DTU_SISO][2] & 0x07))
	{
		if (((g_IRoSts->FpgaFrameID[DTU_SISO][2] >> 4) & 0x07) == (g_SysSts->SysSubID.Data[2]&0x07))	//case 1
		{	
			g_IRoSts->IDStatus = NORMAL;
			if (DebugCheckFunc(DEBUG_3TH_SIM, DEBUG_2ND_TX_ENABLE)) 			
				fw_dbgf( D_ERR, VT_YELLOW "SIM AUTO : Case 1\n" VT_END);
		}
		else	//case 2
		{
			g_IRoSts->IDStatus = ALARM;
			if (DebugCheckFunc(DEBUG_3TH_SIM, DEBUG_2ND_TX_ENABLE)) 			
				fw_dbgf( D_ERR, VT_YELLOW "SIM AUTO : Case 2\n" VT_END);
		}
	}
	else
	{
		if (((g_IRoSts->FpgaFrameID[DTU_SISO][2] >> 4) & 0x07) == (g_SysSts->SysSubID.Data[2]&0x07))	//case 3
		{
			g_IRoSts->IDStatus = ALARM;
			if (DebugCheckFunc(DEBUG_3TH_SIM, DEBUG_2ND_TX_ENABLE)) 			
				fw_dbgf( D_ERR, VT_YELLOW "SIM AUTO : Case 3\n" VT_END);
		}
		else		//case 4
		{
			g_IRoSts->IDStatus = ALARM;
			if (DebugCheckFunc(DEBUG_3TH_SIM, DEBUG_2ND_TX_ENABLE)) 			
				fw_dbgf( D_ERR, VT_YELLOW "SIM AUTO : Case 4\n" VT_END);
		}
	}


	TypeMissMatchCheck();	//2017-04-24 TypeMissmatch



	

}
/////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////


void FrontLEDStausOut(void)
{
	INT16U rval = 0;	//2017-06-21 Fan
	ST_IROStsStr *Sts = g_IRoSts;

	/////////////////////////////////////////////////////////////////
	// 0. Env
	rval += Sts->IRoAlm.BatteryLow							;	//0x020B
//		rval += Sts->IRoAlm.StsConFail							;	//0x020A
	rval += Sts->IRoAlm.DC0Fail								;	//0x0209
	rval += Sts->IRoAlm.ACFail								;	//0x0208

	rval += Sts->IRoAlm.Fan2Fail							;	//0x0205	Int DTU Fan
//2017-06-21 Fan	rval += Sts->IRoAlm.Fan1Fail							;	//0x0204	Ext Fan
	rval += Sts->IRoAlm.TempUpperLmt						;	//0x0202
	rval += Sts->IRoAlm.DoorOpen							;	//0x0200		//2016-11-16
	/////////////////////////////////////////////////////////////////
	// 1
	rval += Sts->IRoAlm.Dc1Ripple							; 	//0x020C	//2025 pncr 25-12-03
	rval += Sts->IRoAlm.Dc1Fan								; 	//0x020D	//2025 pncr 25-12-03
	rval += Sts->IRoAlm.ExtFanMimoAlm						;	//0x1E77
	rval += Sts->IRoAlm.ExtFanSisoAlm						;	//0x1E76	

	rval += Sts->IRoAlm.BatteryFail							;	//0x1E1A
	rval += Sts->IRoAlm.LbsLDOff							;	//0x0255 
	rval += Sts->IRoAlm.Pp2sSignalSts						;	//0x0253	
	/////////////////////////////////////////////////////////////////
	// 2. Optic
	rval += Sts->IRoAlm.ExtBip0Alarm						; //0x113F
	rval += Sts->IRoAlm.ExtPD0LowerLmt						;	//0x0329
	rval += Sts->IRoAlm.ExtPD0Fail							; //0x0326
	rval += Sts->IRoAlm.ExtLD0Fail							;	//0x0320
	
	rval += Sts->IRoAlm.Bip0Alarm							; //0x1148
	rval += Sts->IRoAlm.PD0LowerLmt							;	//0x030F
	rval += Sts->IRoAlm.PD0Fail								; //0x030C
	rval += Sts->IRoAlm.LD0Fail								;	//0x0300
	/////////////////////////////////////////////////////////////////
	// 3
	/////////////////////////////////////////////////////////////////
	// 4
	/////////////////////////////////////////////////////////////////
	// 5. Drive Amp
	rval += Sts->IRoAlm.DrvRvsAmpOnOff_WLte21_M			;	//0x2159, Mimo Type Only
	rval += Sts->IRoAlm.LocalFail_WLte21_M				;	//0x2155, Mimo Type Only	
	rval += Sts->IRoAlm.RvsAmpFail_WLte21_M				;	//0x2153, Mimo Type Only	
//2016-11-15	rval += Sts->IRoAlm.FwdAmpFail_WLte21_M				;	//0x2149, Mimo Type Only	
	
	rval += Sts->IRoAlm.LocalFail_WLte21_S				;	//0x2154	
	rval += Sts->IRoAlm.DrvRvsAmpOnOff_WLte21_S			;	//0x2158	
	rval += Sts->IRoAlm.RvsAmpFail_WLte21_S				;	//0x2152	
//2016-11-15	rval += Sts->IRoAlm.FwdAmpFail_WLte21_S				;	//0x2148	
	/////////////////////////////////////////////////////////////////
	// 6
	rval += Sts->IRoAlm.LocalFail_Lte08_M					; //0x0439, Mimo Type Only
	rval += Sts->IRoAlm.DrvRvsAmpOnOff_Lte08_M			; //0x0453, Mimo Type Only	
	rval += Sts->IRoAlm.RvsAmpFail_Lte08_M				; //0x0449, Mimo Type Only	
//2016-11-15	rval += Sts->IRoAlm.FwdAmpFail_Lte08_M				; //0x0448, Mimo Type Only	
	
	rval += Sts->IRoAlm.LocalFail_2G_Lte08_S				; //0x0436
	rval += Sts->IRoAlm.DrvRvsAmpOnOff_2G_Lte08_S			; //0x0432
	rval += Sts->IRoAlm.RvsAmpFail_2G_Lte08_S				; //0x047D
//2016-11-15	rval += Sts->IRoAlm.FwdAmpFail_2G_Lte08_S				; //0x047A
	/////////////////////////////////////////////////////////////////
	// 7
	rval += Sts->IRoAlm.LocalFail_Lte18_M					; //0x2166, Mimo Type Only
	rval += Sts->IRoAlm.DrvRvsAmpOnOff_Lte18_M			; //0x2168, Mimo Type Only	
	rval += Sts->IRoAlm.RvsAmpFail_Lte18_M				; //0x2137, Mimo Type Only	
//2016-11-15	rval += Sts->IRoAlm.FwdAmpFail_Lte18_M				; //0x047C, Mimo Type Only	
	
	rval += Sts->IRoAlm.LocalFail_Lte18_S					; //0x215C
	rval += Sts->IRoAlm.DrvRvsAmpOnOff_Lte18_S			; //0x2167
	rval += Sts->IRoAlm.RvsAmpFail_Lte18_S				; //0x2123
//2016-11-15	rval += Sts->IRoAlm.FwdAmpFail_Lte18_S				; //0x047B
	/////////////////////////////////////////////////////////////////
	// 8
	rval += Sts->IRoAlm.LocalFail_Lte26_20M_M				; //0x2157, Mimo Type Only
	rval += Sts->IRoAlm.DrvRvsAmpOnOff_Lte26_20M_M		; //0x215B, Mimo Type Only
	rval += Sts->IRoAlm.RvsAmpFail_Lte26_20M_M			; //0x214F, Mimo Type Only
	
	rval += Sts->IRoAlm.LocalFail_Lte26_20M_S				; //0x2156
	rval += Sts->IRoAlm.DrvRvsAmpOnOff_Lte26_20M_S		; //0x215A
	rval += Sts->IRoAlm.RvsAmpFail_Lte26_20M_S			; //0x214E
//2016-11-15	rval += Sts->IRoAlm.FwdAmpFail_Lte26_20M_10M_S		;	//0x2177, Mimo Type Only	
	/////////////////////////////////////////////////////////////////
	// 9
	rval += Sts->IRoAlm.LocalFail_Lte26_10M_M				; //0x2174, Mimo Type Only
	rval += Sts->IRoAlm.DrvRvsAmpOnOff_Lte26_10M_M		; //0x2172, Mimo Type Only
	rval += Sts->IRoAlm.RvsAmpFail_Lte26_10M_M			; //0x216E, Mimo Type Only
	
	rval += Sts->IRoAlm.LocalFail_Lte26_10M_S				; //0x2173
	rval += Sts->IRoAlm.DrvRvsAmpOnOff_Lte26_10M_S		; //0x2171
	rval += Sts->IRoAlm.RvsAmpFail_Lte26_10M_S			; //0x216D
//2016-11-15	rval += Sts->IRoAlm.FwdAmpFail_Lte26_20M_10M_M		;	//0x2178, Mimo Type Only	
	/////////////////////////////////////////////////////////////////
	// 10
	/////////////////////////////////////////////////////////////////
	// 11
	/////////////////////////////////////////////////////////////////
	// 12. Forward
	rval += Sts->IRoAlm.FwdOutLowerLmt_Lte08_M			;	//0x1B02, Mimo Type Only
	rval += Sts->IRoAlm.FwdOutUpperLmt_Lte08_M			;	//0x1B01, Mimo Type Only
	rval += Sts->IRoAlm.FwdOutLowerLmt_2G_Lte08_S			;	//0x1B3C
	rval += Sts->IRoAlm.FwdOutUpperLmt_2G_Lte08_S			;	//0x0574
	rval += Sts->IRoAlm.FwdOutLowerLmt_WLte21_M			;	//0x2256, Mimo Type Only 
	rval += Sts->IRoAlm.FwdOutUpperLmt_WLte21_M			;	//0x2255, Mimo Type Only 
	rval += Sts->IRoAlm.FwdOutLowerLmt_WLte21_S			;	//0x2252 
	rval += Sts->IRoAlm.FwdOutUpperLmt_WLte21_S			;	//0x2251 
	/////////////////////////////////////////////////////////////////
	// 13
	rval += Sts->IRoAlm.FwdOutLowerLmt_Lte26_20M_10M_M	;	//0x2E22, Mimo Type Only
	rval += Sts->IRoAlm.FwdOutUpperLmt_Lte26_20M_10M_M	;	//0x2E21, Mimo Type Only
	rval += Sts->IRoAlm.FwdOutLowerLmt_Lte26_20M_10M_S	;	//0x2E1E
	rval += Sts->IRoAlm.FwdOutUpperLmt_Lte26_20M_10M_S	;	//0x2E1D
	rval += Sts->IRoAlm.FwdOutLowerLmt_Lte18_M			;	//0x1B47, Mimo Type Only 
	rval += Sts->IRoAlm.FwdOutUpperLmt_Lte18_M			;	//0x1B46, Mimo Type Only
	rval += Sts->IRoAlm.FwdOutLowerLmt_Lte18_S			;	//0x056E 
	rval += Sts->IRoAlm.FwdOutUpperLmt_Lte18_S			;	//0x056D 
	/////////////////////////////////////////////////////////////////
	// 14
	/////////////////////////////////////////////////////////////////
	// 15. Rvserse
	rval += Sts->IRoAlm.RvsOverIn_Lte18_M					;	//0x2872, Mimo Type Only
	rval += Sts->IRoAlm.RvsOverIn_Lte18_S					;	//0x2871

	rval += Sts->IRoAlm.RvsOverIn_Lte08_M					;	//0x1C21, Mimo Type Only
	rval += Sts->IRoAlm.RvsOverIn_2G_Lte08_S				;	//0x066C
	rval += Sts->IRoAlm.RvsOverIn_WLte21_M				;	//0x2822, Mimo Type Only
	rval += Sts->IRoAlm.RvsOverIn_WLte21_S				;	//0x2821
	/////////////////////////////////////////////////////////////////
	// 16
	rval += Sts->IRoAlm.Rssi_High_Lte08_M					;	// 0x2D41	//2021-09-24	
	rval += Sts->IRoAlm.Rssi_High_Lte08_S					;	// 0x2D3B	//2021-09-24
	rval += Sts->IRoAlm.Rssi_High_Lte21_M					;	// 0x2D43	//2021-09-24	//2021-09-24:11-25
	rval += Sts->IRoAlm.Rssi_High_Lte21_S					;	// 0x2D3E	//2021-09-24	//2021-09-24:11-25
	
	rval += Sts->IRoAlm.RvsOverIn_Lte26_10M_M				;	//0x287F, Mimo Type Only
	rval += Sts->IRoAlm.RvsOverIn_Lte26_10M_S				;	//0x287E
	rval += Sts->IRoAlm.RvsOverIn_Lte26_20M_M				;	//0x2824, Mimo Type Only
	rval += Sts->IRoAlm.RvsOverIn_Lte26_20M_S				;	//0x2823
	/////////////////////////////////////////////////////////////////
	// 17
	rval += Sts->IRoAlm.Rssi_High_Lte26_10M_M				;	// 0x2D45	//2021-09-24
	rval += Sts->IRoAlm.Rssi_High_Lte26_10M_S				;	// 0x2D40	//2021-09-24
	rval += Sts->IRoAlm.Rssi_High_Lte26_20M_M				;	// 0x2D44	//2021-09-24
	rval += Sts->IRoAlm.Rssi_High_Lte26_20M_S				;	// 0x2D3F	//2021-09-24

	rval += Sts->IRoAlm.Rssi_High_3G_M						;	// 0x2D49	//2021-09-24:11-25	
	rval += Sts->IRoAlm.Rssi_High_3G_S						;	// 0x2D3D	//2021-09-24:11-25	
	rval += Sts->IRoAlm.Rssi_High_Lte18_M					;	// 0x2D42	//2021-09-24
	rval += Sts->IRoAlm.Rssi_High_Lte18_S					;	// 0x2D3C	//2021-09-24
	/////////////////////////////////////////////////////////////////
	// 18. AMP
	rval += Sts->IRoAlm.FwdAmpDeviceFail_WLte21_S			;	//0x1F49
	rval += Sts->IRoAlm.FwdAmpDCFail_WLte21_S				;	//0x1F4C
	rval += Sts->IRoAlm.FwdAmpLinkFail_WLte21_S			;	//0x1F4B

	rval += Sts->IRoAlm.FwdAmpOnOff_WLte21_S				;	//0x1F44
	rval += Sts->IRoAlm.FwdAmpVSWRFail_WLte21_S			;	//0x1F42
	rval += Sts->IRoAlm.FwdAmpHighTempFail_WLte21_S		;	//0x1F41
	rval += Sts->IRoAlm.FwdAmpOvrPwrFail_WLte21_S			;	//0x1F40
	/////////////////////////////////////////////////////////////////
	// 19
	rval += Sts->IRoAlm.FwdAmpDeviceFail_WLte21_M			;	//0x1F59, Mimo Type Only
	rval += Sts->IRoAlm.FwdAmpDCFail_WLte21_M				;	//0x1F5C, Mimo Type Only
	rval += Sts->IRoAlm.FwdAmpLinkFail_WLte21_M			;	//0x1F5B, Mimo Type Only

	rval += Sts->IRoAlm.FwdAmpOnOff_WLte21_M				;	//0x1F54, Mimo Type Only
	rval += Sts->IRoAlm.FwdAmpVSWRFail_WLte21_M			;	//0x1F52, Mimo Type Only
	rval += Sts->IRoAlm.FwdAmpHighTempFail_WLte21_M		;	//0x1F51, Mimo Type Only
	rval += Sts->IRoAlm.FwdAmpOvrPwrFail_WLte21_M			;	//0x1F50, Mimo Type Only
	/////////////////////////////////////////////////////////////////
	// 20
	rval += Sts->IRoAlm.FwdAmpDeviceFail_2G_Lte08_S		;	//0x0779
	rval += Sts->IRoAlm.FwdAmpDCFail_2G_Lte08_S			;	//0x077C
	rval += Sts->IRoAlm.FwdAmpLinkFail_2G_Lte08_S			;	//0x077B

	rval += Sts->IRoAlm.FwdAmpOnOff_2G_Lte08_S			;	//0x0774
	rval += Sts->IRoAlm.FwdAmpVSWRFail_2G_Lte08_S			;	//0x0772
	rval += Sts->IRoAlm.FwdAmpHighTempFail_2G_Lte08_S		;	//0x0771
	rval += Sts->IRoAlm.FwdAmpOvrPwrFail_2G_Lte08_S		;	//0x0770
	/////////////////////////////////////////////////////////////////
	// 21
	rval += Sts->IRoAlm.FwdAmpDeviceFail_Lte08_M			;	//0x1F09, Mimo Type Only
	rval += Sts->IRoAlm.FwdAmpDCFail_Lte08_M				;	//0x1F0C, Mimo Type Only
	rval += Sts->IRoAlm.FwdAmpLinkFail_Lte08_M			;	//0x1F0B, Mimo Type Only

	rval += Sts->IRoAlm.FwdAmpOnOff_Lte08_M				;	//0x1F04, Mimo Type Only
	rval += Sts->IRoAlm.FwdAmpVSWRFail_Lte08_M			;	//0x1F02, Mimo Type Only
	rval += Sts->IRoAlm.FwdAmpHighTempFail_Lte08_M		;	//0x1F01, Mimo Type Only
	rval += Sts->IRoAlm.FwdAmpOvrPwrFail_Lte08_M			;	//0x1F00, Mimo Type Only
	/////////////////////////////////////////////////////////////////
	// 22
	rval += Sts->IRoAlm.FwdAmpDeviceFail_Lte18_S			;	//0x076A
	rval += Sts->IRoAlm.FwdAmpDCFail_Lte18_S				;	//0x076D
	rval += Sts->IRoAlm.FwdAmpLinkFail_Lte18_S			;	//0x076C

	rval += Sts->IRoAlm.FwdAmpOnOff_Lte18_S				;	//0x0765
	rval += Sts->IRoAlm.FwdAmpVSWRFail_Lte18_S			;	//0x0763
	rval += Sts->IRoAlm.FwdAmpHighTempFail_Lte18_S		;	//0x0762
	rval += Sts->IRoAlm.FwdAmpOvrPwrFail_Lte18_S			;	//0x0761
	/////////////////////////////////////////////////////////////////
	// 23
	rval += Sts->IRoAlm.FwdAmpDeviceFail_Lte18_M			;	//0x1F19, Mimo Type Only
	rval += Sts->IRoAlm.FwdAmpDCFail_Lte18_M				;	//0x1F1C, Mimo Type Only
	rval += Sts->IRoAlm.FwdAmpLinkFail_Lte18_M			;	//0x1F1B, Mimo Type Only

	rval += Sts->IRoAlm.FwdAmpOnOff_Lte18_M				;	//0x1F14, Mimo Type Only
	rval += Sts->IRoAlm.FwdAmpVSWRFail_Lte18_M			;	//0x1F12, Mimo Type Only
	rval += Sts->IRoAlm.FwdAmpHighTempFail_Lte18_M		;	//0x1F11, Mimo Type Only
	rval += Sts->IRoAlm.FwdAmpOvrPwrFail_Lte18_M			;	//0x1F10, Mimo Type Only
	/////////////////////////////////////////////////////////////////
	// 24
	rval += Sts->IRoAlm.FwdAmpDeviceFail_Lte26_S			;	//0x1F69
	rval += Sts->IRoAlm.FwdAmpDCFail_Lte26_S				;	//0x1F6C
	rval += Sts->IRoAlm.FwdAmpLinkFail_Lte26_S			;	//0x1F6B
	
	rval += Sts->IRoAlm.FwdAmpOnOff_Lte26_S				;	//0x1F64
	rval += Sts->IRoAlm.FwdAmpVSWRFail_Lte26_S			;	//0x1F62
	rval += Sts->IRoAlm.FwdAmpHighTempFail_Lte26_S		;	//0x1F61
	rval += Sts->IRoAlm.FwdAmpOvrPwrFail_Lte26_S			;	//0x1F60
	/////////////////////////////////////////////////////////////////
	// 25
	rval += Sts->IRoAlm.FwdAmpDeviceFail_Lte26_M			;	//0x1F79, Mimo Type Only
	rval += Sts->IRoAlm.FwdAmpDCFail_Lte26_M				;	//0x1F7C, Mimo Type Only
	rval += Sts->IRoAlm.FwdAmpLinkFail_Lte26_M			;	//0x1F7B, Mimo Type Only
	
	rval += Sts->IRoAlm.FwdAmpOnOff_Lte26_M				;	//0x1F74, Mimo Type Only
	rval += Sts->IRoAlm.FwdAmpVSWRFail_Lte26_M			;	//0x1F72, Mimo Type Only
	rval += Sts->IRoAlm.FwdAmpHighTempFail_Lte26_M		;	//0x1F71, Mimo Type Only
	rval += Sts->IRoAlm.FwdAmpOvrPwrFail_Lte26_M			;	//0x1F70, Mimo Type Only
	/////////////////////////////////////////////////////////////////
	// 26. DPD
	rval += Sts->IRoAlm.DpdMdlAlm_Lte26_M					;	//0x1D74, Mimo Type Only	
	rval += Sts->IRoAlm.DpdMdlAlm_Lte26_S					;	//0x1D73	
	rval += Sts->IRoAlm.DpdMdlAlm_Lte18_M					;	//0x1D1A, Mimo Type Only	
	rval += Sts->IRoAlm.DpdMdlAlm_Lte18_S					;	//0x1D19	

	rval += Sts->IRoAlm.DpdMdlAlm_Lte08_M					;	//0x1D18, Mimo Type Only	
	rval += Sts->IRoAlm.DpdMdlAlm_2G_Lte08_S				;	//0x1D17	
	rval += Sts->IRoAlm.DpdMdlAlm_WLte21_M				;	//0x1D72, Mimo Type Only	
	rval += Sts->IRoAlm.DpdMdlAlm_WLte21_S				;	//0x1D71
	/////////////////////////////////////////////////////////////////
	// 27. Delay
	rval += Sts->IRoAlm.DelayMeasreFail_Lte21_S			;	//0x2021
	rval += Sts->IRoAlm.DelayMeasreFail_Lte26_S			;	//0x2022
	rval += Sts->IRoAlm.DelayMeasreFail_Lte18_S			;	//0x201D
	rval += Sts->IRoAlm.DelayMeasreFail_Lte08_S			;	//0x0D44
	/////////////////////////////////////////////////////////////////
	// 28
	/////////////////////////////////////////////////////////////////
	// 29. ETC
	rval += Sts->IRoAlm.PayloadOffNotiAlm				;	//0x2B62	//2025 pncr 25-12-03
	rval += Sts->IRoAlm.PsuLinkFail						;	//0x1E61

	rval += Sts->IRoAlm.DigtalBDLinkFail_M				; //0x1E62
	rval += Sts->IRoAlm.DigtalBDLinkFail 					;	//0x1D3B
	rval += Sts->IRoAlm.DigtalBDFail						;	//0x0929
	rval += Sts->IRoAlm.LinkFail							;	//0x0900
	/////////////////////////////////////////////////////////////////
	// 30
	rval += Sts->IRoAlm.SuppressionReset_DigitalBoard     ;	//0x2336
	rval += Sts->IRoAlm.SuppressionReset_PDAlarm          ;	//0x2335
	rval += Sts->IRoAlm.SuppressionReset_LinkFail         ;	//0x2334

	rval += Sts->IRoAlm.AutoReset_DigitalBoard            ;	//0x2330	
	rval += Sts->IRoAlm.AutoReset_PDAlarm                 ;	//0x232F
	rval += Sts->IRoAlm.AutoReset_LinkFail                ;	//0x232E
	rval += Sts->IRoAlm.RvsSpurious                       ; //0x232D	
	/////////////////////////////////////////////////////////////////
	// 31
	rval += Sts->IRoAlm.IntSpurious						;	//0x2D0E
	rval += Sts->IRoAlm.AirSpurious						;	//0x2D0C
	rval += Sts->IRoAlm.TypeMissmatch					;	//0x1E65 //2017-04-24 TypeMissmatch
	rval += Sts->IRoAlm.AmpStandbyModeEmergencyClearOnOff;	//2019-10-14
	rval += Sts->IRoAlm.SuppressionReset_RvsSpurious	;	//0x2B61		//2021-09-24
	/////////////////////////////////////////////////////////////////

	//rval += Sts->AddOnRoAlm.DoorOpen;	//0x0200

	if (rval > 0)	Sts->LoweriRoSts = ALARM;
	else			Sts->LoweriRoSts = NORMAL;			
}

/////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////
// Spurious
/////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////
void SpuriousAlarmCheckFunc(INT8U AmpUsePath, INT8U Path)		//Path : Air or Internal
{
	INT16S RoRvsDigPwr = -600;		
	INT16S MhsRvsPwr   = -600;
	INT8U  ConditionAlmFlag = FALSE;		//Alarm조건 만족 Flag
	INT8U  AmpUse      = _UNUSE;


	switch(AmpUsePath)
	{
		case PAU_3G_S_PATH_INX:
			RoRvsDigPwr = RvsDigInPwrCal((INT8S *)&g_IRoSts->Rvs0DigInPwr.Wcdma[0]);
			//2016-10-25	if (g_IRoSts->SectorModeUse._3G == _USE)
			//2016-10-25		MhsRvsPwr   = RvsDigInPwrCal((INT8S *)&g_UpNodeSts->SpuriousRvs0OutPwr_Ext3G[0]);
			//2016-10-25	else
			MhsRvsPwr   = RvsDigInPwrCal((INT8S *)&g_UpNodeSts->SpuriousRvs0OutPwr_3G[0]);
		break;	
		case PAU_LTE21_S_PATH_INX:
			RoRvsDigPwr = RvsDigInPwrCal((INT8S *)&g_IRoSts->Rvs0DigInPwr.Lte21[0]);
			MhsRvsPwr   = RvsDigInPwrCal((INT8S *)&g_UpNodeSts->SpuriousRvs0OutPwr_Lte21[0]);
		break;
		case PAU_2G_PATH_INX:
			RoRvsDigPwr = RvsDigInPwrCal((INT8S *)&g_IRoSts->Rvs0DigInPwr.Cdma[0]);
			MhsRvsPwr   = RvsDigInPwrCal((INT8S *)&g_UpNodeSts->SpuriousRvsOutPwr_2G[0]);
		break;		
		case PAU_LTE08_S_PATH_INX:
			RoRvsDigPwr = RvsDigInPwrCal((INT8S *)&g_IRoSts->Rvs0DigInPwr.Lte08[0]);
			MhsRvsPwr   = RvsDigInPwrCal((INT8S *)&g_UpNodeSts->SpuriousRvs0OutPwr_Lte08[0]);
		break;
		case PAU_LTE18_S_PATH_INX:
			RoRvsDigPwr = RvsDigInPwrCal((INT8S *)&g_IRoSts->Rvs0DigInPwr.Lte18[0]);
			MhsRvsPwr   = RvsDigInPwrCal((INT8S *)&g_UpNodeSts->SpuriousRvs0OutPwr_Lte18[0]);
		break;
		case PAU_LTE26_S_PATH_INX:
			RoRvsDigPwr = RvsDigInPwrCal((INT8S *)&g_IRoSts->Rvs0DigInPwr.Lte26_20M[0]);
			MhsRvsPwr   = RvsDigInPwrCal((INT8S *)&g_UpNodeSts->SpuriousRvs0OutPwr_Lte26_20M[0]);
		break;
		case PAU_LTE26_10M_S_PATH_INX:
			RoRvsDigPwr = RvsDigInPwrCal((INT8S *)&g_IRoSts->Rvs0DigInPwr.Lte26_10M[0]);
			MhsRvsPwr   = RvsDigInPwrCal((INT8S *)&g_UpNodeSts->SpuriousRvs0OutPwr_Lte26_10M[0]);
		break;

		case PAU_3G_M_PATH_INX:
			RoRvsDigPwr = RvsDigInPwrCal((INT8S *)&g_IRoSts->Rvs1DigInPwr.Wcdma[0]);
			//2016-10-25	if (g_IRoSts->SectorModeUse._3G == _USE)
			//2016-10-25		MhsRvsPwr   = RvsDigInPwrCal((INT8S *)&g_UpNodeSts->SpuriousRvs1OutPwr_Ext3G[0]);
			//2016-10-25	else
			MhsRvsPwr   = RvsDigInPwrCal((INT8S *)&g_UpNodeSts->SpuriousRvs1OutPwr_3G[0]);
		break;		
		case PAU_LTE21_M_PATH_INX:
			RoRvsDigPwr = RvsDigInPwrCal((INT8S *)&g_IRoSts->Rvs1DigInPwr.Lte21[0]);
			MhsRvsPwr   = RvsDigInPwrCal((INT8S *)&g_UpNodeSts->SpuriousRvs1OutPwr_Lte21[0]);
		break;
		case PAU_LTE08_M_PATH_INX:
			RoRvsDigPwr = RvsDigInPwrCal((INT8S *)&g_IRoSts->Rvs1DigInPwr.Lte08[0]);
			MhsRvsPwr   = RvsDigInPwrCal((INT8S *)&g_UpNodeSts->SpuriousRvs1OutPwr_Lte08[0]);
		break;
		case PAU_LTE18_M_PATH_INX:
			RoRvsDigPwr = RvsDigInPwrCal((INT8S *)&g_IRoSts->Rvs1DigInPwr.Lte18[0]);
			MhsRvsPwr   = RvsDigInPwrCal((INT8S *)&g_UpNodeSts->SpuriousRvs1OutPwr_Lte18[0]);
		break;
		case PAU_LTE26_M_PATH_INX:
			RoRvsDigPwr = RvsDigInPwrCal((INT8S *)&g_IRoSts->Rvs1DigInPwr.Lte26_20M[0]);
			MhsRvsPwr   = RvsDigInPwrCal((INT8S *)&g_UpNodeSts->SpuriousRvs1OutPwr_Lte26_20M[0]);
		break;
		case PAU_LTE26_10M_M_PATH_INX:
			RoRvsDigPwr = RvsDigInPwrCal((INT8S *)&g_IRoSts->Rvs1DigInPwr.Lte26_10M[0]);
			MhsRvsPwr   = RvsDigInPwrCal((INT8S *)&g_UpNodeSts->SpuriousRvs1OutPwr_Lte26_10M[0]);
		break;
	
		default:
			return;
		break;
	
	}



	if (Path == SPURIOUS_AIR_INX)
	{
		if ( (RoRvsDigPwr > RO_DIG_RVS_IN_LMT) &&
		     (MhsRvsPwr   > MHS_AIR_RVS_OUT_LMT) )
		{
			ConditionAlmFlag = TRUE;
		}
		else
		{
			ConditionAlmFlag = FALSE;
		}
	}  
	else	//Internal
	{
		if ( (RoRvsDigPwr < RO_DIG_RVS_IN_LMT) &&
		     (MhsRvsPwr   > MHS_INT_RVS_OUT_LMT) )
		{
			ConditionAlmFlag = TRUE;
		}
		else
		{
			ConditionAlmFlag = FALSE;
		}
	}  

	AmpUse = SpuriousAmpUseFlagReturnFunc(AmpUsePath);

	if (AmpUse == _UNUSE)	//Alarm Normal
	{
		g_SysSts->SpuriousAlmCnt[AmpUsePath][Path] = 0;
		g_SysSts->SpuriousNormalCnt[AmpUsePath][Path] = SPURIOUS_30MIN;
		g_SysSts->SpuriousAlm[AmpUsePath][Path] = NORMAL;	
	}

	if (DebugCheckFunc(DEBUG_3TH_SPURIOUS_ALARM, DEBUG_2ND_TX_ENABLE))
	{
		fw_dbgf(D_INFO, VT_MAGENTA "PAU[%d] RoRvsDigPwr[%d], MhsRvsPwr[%d], Path[%d], AmpUse[%d], AlmCnt[%d], NorCnt[%d], Alm[%d]\n" VT_END, 
				AmpUsePath, RoRvsDigPwr, MhsRvsPwr, Path, AmpUse, g_SysSts->SpuriousAlmCnt[AmpUsePath][Path], g_SysSts->SpuriousNormalCnt[AmpUsePath][Path], g_SysSts->SpuriousAlm[AmpUsePath][Path]);	 
	}

	if (ConditionAlmFlag == TRUE)		//Alarm
	{
		g_SysSts->SpuriousNormalCnt[AmpUsePath][Path] = 0;		//Clear
		if (g_SysSts->SpuriousAlmCnt[AmpUsePath][Path]++ > SPURIOUS_30MIN) g_SysSts->SpuriousAlmCnt[AmpUsePath][Path] = SPURIOUS_30MIN;
	}
	else	//Normal
	{
		g_SysSts->SpuriousAlmCnt[AmpUsePath][Path] = 0;		//Clear
		if (g_SysSts->SpuriousNormalCnt[AmpUsePath][Path]++ > SPURIOUS_30MIN) g_SysSts->SpuriousNormalCnt[AmpUsePath][Path] = SPURIOUS_30MIN;
	}


	if (g_SysSts->SpuriousAlmCnt[AmpUsePath][Path] >= SPURIOUS_30MIN)		//Alarm
	{
		g_SysSts->SpuriousAlm[AmpUsePath][Path] = ALARM;	
	}
	else if (g_SysSts->SpuriousNormalCnt[AmpUsePath][Path] >= SPURIOUS_30MIN)	//Normal
	{
		g_SysSts->SpuriousAlm[AmpUsePath][Path] = NORMAL;	
	}
}
//

//2016-05-30
void SpuriousSumAlarmCheckFunc(INT8U Path)		//Path : Air or Internal
{
	INT8U i = 0;
	INT8U SumAlarm = NORMAL;

	for ( i = 0; i < PAU_PATH_INX_MAX; i++)
	{
		if (g_SysSts->SpuriousAlm[i][Path] == ALARM)
		{	
			SumAlarm = ALARM;
			if (DebugCheckFunc(DEBUG_3TH_SPURIOUS_ALARM, DEBUG_2ND_TX_ENABLE))
			{
				fw_dbgf(D_INFO, VT_CYAN "PAU[%d] SpuriousAlm[%d] Alm[%d]\n" VT_END, i, Path, g_SysSts->SpuriousAlm[i][Path]);	
			}			
			break;			
		}
	}


	if (Path == SPURIOUS_AIR_INX)	//Spurious Alarm
	{

#ifdef NEVER	//2016-09-07	System_Init Init
		if (GetiRoRcuType() == __MiBOS_IRO_MIMO)
		{
			g_IRoSts->AirSpuriousPath.Data[0] &= 0x6A;	//2016-09-06	0x56;		//UNUSE Mask
			g_IRoSts->AirSpuriousPath.Data[1] &= 0x3F;	//2016-09-06	0xFC;		//UNUSE Mask
		}
		else	//Siso
		{
			g_IRoSts->AirSpuriousPath.Data[0] &= 0x48;	//2016-09-06	0x12;		//UNUSE Mask
			g_IRoSts->AirSpuriousPath.Data[1] &= 0x15;	//2016-09-06	0xA8;		//UNUSE Mask
		}
#endif /* NEVER */
		
		if ( (g_SysSts->SpuriousAlm[PAU_3G_S_PATH_INX][Path] == ALARM) ||
			 (g_SysSts->SpuriousAlm[PAU_LTE21_S_PATH_INX][Path] == ALARM) )
		{
			g_IRoSts->AirSpuriousPath.WLte21_S = ALARM;
		}
		else
		{
			g_IRoSts->AirSpuriousPath.WLte21_S = NORMAL;
		}

		if ( (g_SysSts->SpuriousAlm[PAU_2G_PATH_INX][Path] == ALARM) ||
			 (g_SysSts->SpuriousAlm[PAU_LTE08_S_PATH_INX][Path] == ALARM) )
		{
			g_IRoSts->AirSpuriousPath._2G_Lte08_S = ALARM;
		}
		else
		{
			g_IRoSts->AirSpuriousPath._2G_Lte08_S = NORMAL;
		}

		if (g_SysSts->SpuriousAlm[PAU_LTE18_S_PATH_INX][Path] == ALARM)
		{
			g_IRoSts->AirSpuriousPath.Lte18_S = ALARM;
		}
		else
		{
			g_IRoSts->AirSpuriousPath.Lte18_S = NORMAL;
		}	

		if (g_SysSts->SpuriousAlm[PAU_LTE26_S_PATH_INX][Path] == ALARM)
		{
			g_IRoSts->AirSpuriousPath.Lte26_20M_S = ALARM;
		}
		else
		{
			g_IRoSts->AirSpuriousPath.Lte26_20M_S = NORMAL;
		}	
		if (g_SysSts->SpuriousAlm[PAU_LTE26_10M_S_PATH_INX][Path] == ALARM)
		{
			g_IRoSts->AirSpuriousPath.Lte26_10M_S = ALARM;
		}
		else
		{
			g_IRoSts->AirSpuriousPath.Lte26_10M_S = NORMAL;
		}	

		if (GetiRoRcuType() == __MiBOS_IRO_MIMO)
		{
			if ( (g_SysSts->SpuriousAlm[PAU_3G_M_PATH_INX][Path] == ALARM) ||
				 (g_SysSts->SpuriousAlm[PAU_LTE21_M_PATH_INX][Path] == ALARM) )
			{
				g_IRoSts->AirSpuriousPath.WLte21_M = ALARM;
			}
			else
			{
				g_IRoSts->AirSpuriousPath.WLte21_M = NORMAL;
			}

			if (g_SysSts->SpuriousAlm[PAU_LTE08_M_PATH_INX][Path] == ALARM)
			{
				g_IRoSts->AirSpuriousPath.Lte08_M = ALARM;
			}
			else
			{
				g_IRoSts->AirSpuriousPath.Lte08_M = NORMAL;
			}

			if (g_SysSts->SpuriousAlm[PAU_LTE18_M_PATH_INX][Path] == ALARM)
			{
				g_IRoSts->AirSpuriousPath.Lte18_M = ALARM;
			}
			else
			{
				g_IRoSts->AirSpuriousPath.Lte18_M = NORMAL;
			}	

			if (g_SysSts->SpuriousAlm[PAU_LTE26_M_PATH_INX][Path] == ALARM)
			{
				g_IRoSts->AirSpuriousPath.Lte26_20M_M = ALARM;
			}
			else
			{
				g_IRoSts->AirSpuriousPath.Lte26_20M_M = NORMAL;
			}	
			if (g_SysSts->SpuriousAlm[PAU_LTE26_10M_M_PATH_INX][Path] == ALARM)
			{
				g_IRoSts->AirSpuriousPath.Lte26_10M_M = ALARM;
			}
			else
			{
				g_IRoSts->AirSpuriousPath.Lte26_10M_M = NORMAL;
			}	
		}
		else	//UnUse Normal Clear
		{
			g_IRoSts->AirSpuriousPath.WLte21_M = NORMAL;
			g_IRoSts->AirSpuriousPath.Lte08_M = NORMAL;
			g_IRoSts->AirSpuriousPath.Lte18_M = NORMAL;
			g_IRoSts->AirSpuriousPath.Lte26_20M_M = NORMAL;
			g_IRoSts->AirSpuriousPath.Lte26_10M_M = NORMAL;
		}


		if ( SumAlarm == ALARM )
		{
			g_IRoSts->IRoAlm.AirSpurious = ALARM;
		}
		else
		{
			g_IRoSts->IRoAlm.AirSpurious = NORMAL;
		}
	}  
	else	//Internal
	{
#ifdef NEVER	//2016-09-07	System_Init Init
		if (GetiRoRcuType() == __MiBOS_IRO_MIMO)
		{
			g_IRoSts->IntSpuriousPath.Data[0] &= 0x6A;	//2016-09-06	0x56;		//UNUSE Mask
			g_IRoSts->IntSpuriousPath.Data[1] &= 0x3F;	//2016-09-06	0xFC;		//UNUSE Mask
		}
		else	//Siso
		{
			g_IRoSts->IntSpuriousPath.Data[0] &= 0x48;	//2016-09-06	0x12;		//UNUSE Mask
			g_IRoSts->IntSpuriousPath.Data[1] &= 0x15;	//2016-09-06	0xA8;		//UNUSE Mask
		}	
#endif /* NEVER */

		
		if ( (g_SysSts->SpuriousAlm[PAU_3G_S_PATH_INX][Path] == ALARM) ||
			 (g_SysSts->SpuriousAlm[PAU_LTE21_S_PATH_INX][Path] == ALARM) )
		{
			g_IRoSts->IntSpuriousPath.WLte21_S = ALARM;
		}
		else
		{
			g_IRoSts->IntSpuriousPath.WLte21_S = NORMAL;
		}


		if ( (g_SysSts->SpuriousAlm[PAU_2G_PATH_INX][Path] == ALARM) ||
			 (g_SysSts->SpuriousAlm[PAU_LTE08_S_PATH_INX][Path] == ALARM) )
		{
			g_IRoSts->IntSpuriousPath._2G_Lte08_S = ALARM;
		}
		else
		{
			g_IRoSts->IntSpuriousPath._2G_Lte08_S = NORMAL;
		}

		if (g_SysSts->SpuriousAlm[PAU_LTE18_S_PATH_INX][Path] == ALARM)
		{
			g_IRoSts->IntSpuriousPath.Lte18_S = ALARM;
		}
		else
		{
			g_IRoSts->IntSpuriousPath.Lte18_S = NORMAL;
		}	

		if (g_SysSts->SpuriousAlm[PAU_LTE26_S_PATH_INX][Path] == ALARM)
		{
			g_IRoSts->IntSpuriousPath.Lte26_20M_S = ALARM;
		}
		else
		{
			g_IRoSts->IntSpuriousPath.Lte26_20M_S = NORMAL;
		}	
		if (g_SysSts->SpuriousAlm[PAU_LTE26_10M_S_PATH_INX][Path] == ALARM)
		{
			g_IRoSts->IntSpuriousPath.Lte26_10M_S = ALARM;
		}
		else
		{
			g_IRoSts->IntSpuriousPath.Lte26_10M_S = NORMAL;
		}	

		if (GetiRoRcuType() == __MiBOS_IRO_MIMO)
		{
			if ( (g_SysSts->SpuriousAlm[PAU_3G_M_PATH_INX][Path] == ALARM) ||
				 (g_SysSts->SpuriousAlm[PAU_LTE21_M_PATH_INX][Path] == ALARM) )
			{
				g_IRoSts->IntSpuriousPath.WLte21_M = ALARM;
			}
			else
			{
				g_IRoSts->IntSpuriousPath.WLte21_M = NORMAL;
			}

			if (g_SysSts->SpuriousAlm[PAU_LTE08_M_PATH_INX][Path] == ALARM)
			{
				g_IRoSts->IntSpuriousPath.Lte08_M = ALARM;
			}
			else
			{
				g_IRoSts->IntSpuriousPath.Lte08_M = NORMAL;
			}

			if (g_SysSts->SpuriousAlm[PAU_LTE18_M_PATH_INX][Path] == ALARM)
			{
				g_IRoSts->IntSpuriousPath.Lte18_M = ALARM;
			}
			else
			{
				g_IRoSts->IntSpuriousPath.Lte18_M = NORMAL;
			}	

			if (g_SysSts->SpuriousAlm[PAU_LTE26_M_PATH_INX][Path] == ALARM)
			{
				g_IRoSts->IntSpuriousPath.Lte26_20M_M = ALARM;
			}
			else
			{
				g_IRoSts->IntSpuriousPath.Lte26_20M_M = NORMAL;
			}	
			if (g_SysSts->SpuriousAlm[PAU_LTE26_10M_M_PATH_INX][Path] == ALARM)
			{
				g_IRoSts->IntSpuriousPath.Lte26_10M_M = ALARM;
			}
			else
			{
				g_IRoSts->IntSpuriousPath.Lte26_10M_M = NORMAL;
			}	
		}
		else	//UnUse Normal Clear
		{
			g_IRoSts->IntSpuriousPath.WLte21_M = NORMAL;
			g_IRoSts->IntSpuriousPath.Lte08_M = NORMAL;
			g_IRoSts->IntSpuriousPath.Lte18_M = NORMAL;
			g_IRoSts->IntSpuriousPath.Lte26_20M_M = NORMAL;
			g_IRoSts->IntSpuriousPath.Lte26_10M_M = NORMAL;
		}

		if ( SumAlarm == ALARM )
		{
			g_IRoSts->IRoAlm.IntSpurious = ALARM;
		}
		else
		{
			g_IRoSts->IRoAlm.IntSpurious = NORMAL;
		}
	}  
}

/////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////

//2025 pncr 25-12-03
#define LIMIT_ALARM_1_5SEC	3
void PayloadOffNotiCheck(INT8U *AlarmCnt)
{
	INT8U AlmVal = NORMAL;

	if ((g_IRoSts->WcdmaUse == _USE)     && (g_IRoSts->RvsSpuriousPayloadUse.PayLoadOff._3G_S   == DISABLE)) AlmVal = ALARM;
	if ((g_IRoSts->Lte21SisoUse == _USE) && (g_IRoSts->RvsSpuriousPayloadUse.PayLoadOff.Lte21_S == DISABLE)) AlmVal = ALARM;
//2025 pncr 26-01-07	if ((g_IRoSts->WcdmaUse == _USE)     && (g_IRoSts->RvsSpuriousPayloadUse.PayLoadOff._3G_M   == DISABLE)) AlmVal = ALARM;
	if ((g_IRoSts->Lte21MimoUse == _USE) && (g_IRoSts->RvsSpuriousPayloadUse.PayLoadOff.Lte21_M == DISABLE)) AlmVal = ALARM;

	if ((g_IRoSts->Lte08SisoUse == _USE) && (g_IRoSts->RvsSpuriousPayloadUse.PayLoadOff.Lte08_S == DISABLE)) AlmVal = ALARM;
	if ((g_IRoSts->Lte08MimoUse == _USE) && (g_IRoSts->RvsSpuriousPayloadUse.PayLoadOff.Lte08_M == DISABLE)) AlmVal = ALARM;

	if ((g_IRoSts->Lte18SisoUse == _USE) && (g_IRoSts->RvsSpuriousPayloadUse.PayLoadOff.Lte18_S == DISABLE)) AlmVal = ALARM;
	if ((g_IRoSts->Lte18MimoUse == _USE) && (g_IRoSts->RvsSpuriousPayloadUse.PayLoadOff.Lte18_M == DISABLE)) AlmVal = ALARM;

	if (g_IRoSts->Lte26SisoUse == _USE) 
	{
		//20M
		if ( ((g_IRoSts->BandSelect_Lte26 == LTE26_BANDSEL_20M_10M) || (g_IRoSts->BandSelect_Lte26 == LTE26_BANDSEL_20M)) && 
			 (g_IRoSts->RvsSpuriousPayloadUse.PayLoadOff.Lte26_20M_S == DISABLE) ) AlmVal = ALARM; 							

		//10M
		if ( ((g_IRoSts->BandSelect_Lte26 == LTE26_BANDSEL_20M_10M) || (g_IRoSts->BandSelect_Lte26 == LTE26_BANDSEL_10M)) && 
			 (g_IRoSts->RvsSpuriousPayloadUse.PayLoadOff.Lte26_10M_S == DISABLE) ) AlmVal = ALARM; 							
	}

	if (g_IRoSts->Lte26MimoUse == _USE) 
	{
		//20M
		if ( ((g_IRoSts->BandSelect_Lte26 == LTE26_BANDSEL_20M_10M) || (g_IRoSts->BandSelect_Lte26 == LTE26_BANDSEL_20M)) && 
			 (g_IRoSts->RvsSpuriousPayloadUse.PayLoadOff.Lte26_20M_M == DISABLE) ) AlmVal = ALARM; 							

		//10M
		if ( ((g_IRoSts->BandSelect_Lte26 == LTE26_BANDSEL_20M_10M) || (g_IRoSts->BandSelect_Lte26 == LTE26_BANDSEL_10M)) && 
			 (g_IRoSts->RvsSpuriousPayloadUse.PayLoadOff.Lte26_10M_M == DISABLE) ) AlmVal = ALARM; 							
	}	

	g_IRoSts->IRoAlm.PayloadOffNotiAlm  = LimitAlarmUpdate( AlmVal, g_IRoSts->IRoAlm.PayloadOffNotiAlm , (*AlarmCnt)++, LIMIT_ALARM_1_5SEC);
	
}

//
