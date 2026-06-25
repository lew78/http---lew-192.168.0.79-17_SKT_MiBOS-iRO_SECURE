#include "common_header.h"
#include "agent_define.h"
#include "agent_common_header.h"
#include "agent.h"


/*////////////////////////////////////////////////////////////////////////////*/
/*////////////////////////////////////////////////////////////////////////////*/
/*////////////////////////////////////////////////////////////////////////////*/
/* -------------------------------------------------------------------------- */
/* Definition                                                                 */
#define LOCAL_AGENT_NAME  "System"
#define LOCAL_AGENT_INDEX AGENT_SYSTEM
#define D_ITEM            D_SYSTEM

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
int System_Start( ST_QUEUE ** ppQueue, ST_Function_Table ** fun_tbl )
{
	return Local_Start( ppQueue, fun_tbl );
}

int System_Stop( void )
{
	return Local_Stop( );
}

int System_Stop_Signal( void )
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

///////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////
//GREEN MODE POWER LEVEL
///////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////
//WCDMA+LTE21 : FAAlocation_3G Siso : 46dBm
//WCDMA+LTE21 : FAAlocation_3G Mimo : LTE2.1만 사용시와 동일 43dBm
//LTE21 : FAAlocation_3G X : 43dBm
//WCDMA : FAAlocation_3G X : 43dBm

//WCDM+LTE2.1G
#define PAU_GREENMODE_LEVEL_WLTE21_3G_FA_SISO			460
#define PAU_GREENMODE_LEVEL_WLTE21_3G_FA_MIMO			430
//WCDMA Only
#define PAU_GREENMODE_LEVEL_WCDMA						430
//LTE2.1G Only
#define PAU_GREENMODE_LEVEL_LTE21						430

//2G, LTE 0.8G
#define PAU_GREENMODE_LEVEL_CDMA_LTE08					440
#define PAU_GREENMODE_LEVEL_CDMA						370
#define PAU_GREENMODE_LEVEL_LTE08       				430

//LTE 1.8G 
#define PAU_GREENMODE_LEVEL_LTE18						460
//LTE 2.6G
#define PAU_GREENMODE_LEVEL_LTE26						478

///////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////

/* -------------------------------------------------------------------------- */
/* Local Variables Definition                                                 */
INT32U TimerMimoStandbyMode[PAU_MAX] = {0,};
INT32U TimerSectorMode = 0;
INT8U  SimLed = 1;


/* -------------------------------------------------------------------------- */
/* Local Functions Definition                                                 */

#if 1
///////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////
// GREEN MODE
///////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////
INT8U GreenModeAmpPowerCheck(void);
void GreenMode(void);
///////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////
#endif

#if 1
///////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////
// MIMO STANDBY MODE , Battery Mode
///////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////
void BattExtModeAttCtrl(INT8U Path, INT8S *FwdOutAttn, INT8U AmpUse1, INT8U AmpUse2, INT8U AttnBpFlag);
void BattExtModeAttRecovery(INT8U Path, INT8S *FwdOutAttn, INT8U AmpUse1, INT8U AmpUse2);
void BattExtModeAmpCtrl(INT8U Path, INT8U SisoAmpOnOff, INT8U NowMimoAmpOnOff, INT8U *CurrAmpOnOff, INT8U AmpSiSoUse1, INT8U AmpSiSoUse2, 
						INT8U AmpMimoUse1, INT8U AmpMimoUse2, INT8U *OffCause, INT8U SisoAmpOffCheckFlag, INT8U MimoStandbyMode);		//2020-05-08 20pncr			//Amp Off
void BattExtModeAmpRecovery(INT8U Path, INT8U *CurrAmpOnOff, INT8U AmpSiSoUse1, INT8U AmpSiSoUse2, INT8U AmpMimoUse1, INT8U AmpMimoUse2);	
void BattExtensionMode(INT8U *Step);
void MimoStandbyMode(INT8U Path, INT8U *Step);
INT8U MimoStandbymodeAmpPowerCheck(INT8U Path, INT8U OnOffLevelFlag);
//2020-06-05 20pncr INT16U AsmSchEnterPwrAvgFunc(INT8U AmpInx, void *SrcValue, void *StatsAvgValue, float *Average, INT8U EnterFlag);		//2020-04-16 20pncr
///////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////
#endif

#if 1
//////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////
// AMP STANDBY MODE
//////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////
INT8U AmpStandbyModeTimeCheck(void);
void AmpStandByModeEnterChk(INT8U AmpInx, INT8U *EnterModeFlag);
void AmpStandByModeRecoveryChk(INT8U AmpInx, INT8U TimeOverChk);	//2020-06-05 20pncr		, INT8U AsmSchMod);			//2020-04-29 20pncr		
void AmpStandbyMode(INT8U *Step);
INT8U AmpRecoverySumAlarmCheck(INT8U EnterChkFlag, INT8U EmergencyAlmChk);	//2020-06-05 20pncr		, INT8U AsmSchMode);			//2020-04-29 20pncr				//2019-10-07 AMP,Mimo Standby mode	
//////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////
#endif /* NEVER */
#if 1
//////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////
// WCDMA Sector Mode
//////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////
void SectorMode_Ext3G(INT8U *Step);
void UpNodeSectorMode_Ext3G(INT8U *Step);
void SectorModeCheckFunc(void);
//////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////
#endif
#if 1
///////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////
// 역방향 사전 진단 기능
///////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////
void RvsSelfTestFunc(INT8U *Step);
///////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////
#endif /* NEVER */

#if 1
////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////
//iMHS Delay
////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////
void iMHS_DelayCheck(void);
INT8U AroRingConnectCheckFunc(ST_SubIDStr *ID);
void DonorCascadeFunc(ST_iMHS_DELAY_STR *DelaySts, ST_DELAY_OFFSET *CasDelayOffetSts, int SvcPath);
void RmtDigAmpDelayOffsetFunc(ST_DELAY_OFFSET *CasDelayOffetSts, int SvcPath);
void RemoteCascadeFunc(ST_iMHS_DELAY_STR *DelaySts, ST_DELAY_OFFSET *CasDelayOffetSts, int SvcPath, INT8U BrInx, INT8U RoInx);
void AutoDelayMeasureFunc(ST_iMHS_DELAY_STR *EimhsDelaySts, ST_iMHS_DELAY_STR *iMhsDelaySts, ST_iMHS_DELAY_STR *iShsDelaySts, int SvcPath, int SvcNode,
								ST_SubIDStr * ID, ST_SubIDStr * SrcID,	INT8U RingConnect);	
void FpgaDelayFlagSetFunc(int SvcPath, INT8U DtuType);
INT8U AutoDelayCtrlFunc(int SisoInx, int SvcPath, INT32U DelaySet, INT32U OpticDistance,
						INT32U FwdOduCtrlVal,       INT32U RvsOduCtrlVal,   	INT32U FwdOduCtrlVal_10M,  	 	INT32U RvsOduCtrlVal_10M, 
						INT32U FwdTotalDelayVal,	INT32U RvsTotalDelayVal, 	INT32U FwdTotalDelayVal_10M, 	INT32U RvsTotalDelayVal_10M);
void DelayAlarmCheck(INT8U SvcPath);
////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////
#endif /* NEVER */

#if 1
////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////
// OSM ChangeOver
////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////
void OSMChangeOverFunc(void);
void OSMCtrlFunc(void);
////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////
#endif /* NEVER */

#if 1
///////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////
//Battery Fail Check Func
///////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////
void BatteryChargeCheckFunc(INT8U *Step);
void BatteryInsertCheckFunc(INT8U *Step);
///////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////
#endif /* NEVER */
#if 1
////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////
// Digital, PD Shutdown
////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////
void DigPdShutdownChk(void);
void DigitalBD_SD_Clear(void);
void DigitalBoardAlarmShutDownCheck(void);
void PDAlarmShutDownCheck(void);
///////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////
#endif /* NEVER */
#if 1
////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////
// RCU Reset
////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////
void RcuResetCheck(void);
///////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////
#endif /* NEVER */
#if 1
///////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////
// DL Switch 
///////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////
void DL_Switch_Check_Func(INT8U Path, INT8U *Step);
///////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////
#endif /* NEVER */

#if 1
////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////
//MiBOS V6.7 성능개선 기능
////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////
void MiBOS_Function(void);
////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////

#endif /* NEVER */

#if 1
///////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////
// SIM
///////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////
void SimLedDisplay(void);
INT8U Sim_EnvValue_chk(INT8U *SimResult, INT8U SimAttn);
void Sim_Check_Func(INT8U *Step);
///////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////
#endif /* NEVER */

#if 1
///////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////
//AUTO DELAY SET
void DelayAutoSetFunc(INT8U SimResultChk);
///////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////
#endif /* NEVER */

INT16U AmpStandbyModePwrAvgFunc(INT8U AmpInx, INT8U *SrcValue);	//2020-06-05 20pncr		, void *StatsAvgValue, float *Average);

#if 1	//2020-04-16 20pncr
///////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////
// Cell Sleep Mode
///////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////
INT8U AsmModeOn(void);	//2021-09-24
INT8U MsmModeOn(void);	//2021-09-24
void CellSleepModeChk(void);
INT8U ServiceUpNodeLinkFial(INT8U SvcNode);
void CellSleepModeBufferClear(INT8U AmpInx);
void CellSleepModeFunc(INT8U AmpInx, INT8U *Step);
///////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////
#endif /* NEVER */

#if 1	//2020-04-16 20pncr
///////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////
// AMP STANDBY SCHEDUING MODE
///////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////
INT8U Get_Week(void);
INT32U OneDayToSecFunc( INT8U * Time );
INT32U AsmSchYesterDayTimeCheck ( void );
INT8U AsmSchRunTimeCheck ( void );
//2020-06-05 20pncr INT16U AsmSchEnterPwrAvgFunc(INT8U AmpInx, void *SrcValue, void *StatsAvgValue, float *Average, INT8U EnterFlag);
void AsmSchMode(INT8U *Step);
///////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////
#endif /* NEVER */

#if 1	//2021-09-24	//2021-03-23
///////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////
// Little, Big Endian
///////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////
INT16U Big_to_Little_INT16U(INT8U *Src);
void Little_to_Big_INT16U(INT8U *Dst, INT16U Src);
INT32U Big_to_Little_INT32U(INT8U *Src);
void Little_to_Big_INT32U(INT8U *Dst, INT32U Src);
///////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////

///////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////
// AMP OFF Continu Cnt
///////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////
void ModeTimeSecToMin(INT8U *MinData, INT32U SecData);	//2021-09-24
void AmpOffContinuCntUpdate_Msm(INT8U PathInx);
void AmpOffContinuCntUpdate_Asm(void);
void AmpOffContinuCntUpdate_Csm(INT8U PathInx);

void AmpOffContinuCntStatsUpdate_Msm(void);
void AmpOffContinuCntStatsUpdate_Asm(void);
void AmpOffContinuCntStatsUpdate_Csm(void);

void AmpOffContinuCntClear_Msm(void);
void AmpOffContinuCntClear_Asm(void);
void AmpOffContinuCntClear_Csm(void);

INT8U AmpOffContinuReportChk(void);
///////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////

void PeriodFanCheck(void);	//2021-09-24
void PeriodBufferClear(void);	//2021-09-24

void RvsAmpOnOffCheckCtrl(INT8U AmpInx);	//2025 pncr 25-12-03

extern INT8U Get_EsgModeSts(INT8U AmpInx);		//2025 pncr 26-01-14

#endif /* NEVER */

/* -------------------------------------------------------------------------- */
/* Notify : Command                                                           */
static int local_notify( ST_Notify_Info * notify )
{
	int nReturn = ERR_SUCCESS;
	
#if 0 /* Sample Code */
/* LFTP GET */
ST_LFTP_Info stLFTPGet = { NOTIFY_COMMAND_LFTPGET,
	                       "prj"          ,
	                       "123qwe"       ,
				           "200.251.0.61" ,
				           0              ,
				           ""             ,
				           "Test_file.zip",
				           DOWNLOAD_PATH  ,
				           FIRMWARE_FILE  ,
				           AGENT_SYSTEM   };

command( COMMAND_LFTPGET, &stLFTPGet );

/* LFTP PUT */
ST_LFTP_Info stLFTPPut = { NOTIFY_COMMAND_LFTPPUT,
	                       "prj"          ,
	                       "123qwe"       ,
				           "200.251.0.61" ,
				           0              ,
					       "/FEM_test"    ,
					       "01_POD.zip"   ,
					       DOWNLOAD_PATH  ,
					       "05_POD.zip"   ,
					       AGENT_SYSTEM   };

command( COMMAND_LFTPPUT, &stLFTPPut );

/* FTP GET */
ST_FTPGet_Info FTPGet_Info = { "192.168.0.100", 
                               DOWNLOAD_PATH  ,
                               FIRMWARE_FILE  ,
                               REMOTE_ZIP_PATH,
                               FIRMWARE_FILE  ,
                               AGENT_SYSTEM   };
command( COMMAND_FTPGET, &FTPGet_Info );

/* ZIP */
ST_zip_Info zip_Info = { DOWNLOAD_UNZIP_PATH,
						 DOWNLOAD_PATH      ,
						 FIRMWARE_FILE      ,
						 AGENT_SYSTEM       };
						 
command( COMMAND_ZIP, &zip_Info );

/* UNZIP */	
ST_zip_Info Unzip_Info = { DOWNLOAD_UNZIP_PATH,
						   DOWNLOAD_PATH      ,
						   FIRMWARE_FILE      ,
						   AGENT_SYSTEM       };

command( COMMAND_UNZIP, &Unzip_Info );

#endif

#if 0 /* Sample Code */
	int notify_type = 0;
	int err_type    = 0;

	ST_Notify_Info * notify_info = ( ST_Notify_Info *)notify;

	if ( NULL == notify_info ) 
		return ERR_FAIL;
		
	notify_type = notify_info->status & NOTIFY_COMMAND_MASK;
	err_type    = notify_info->status & ERR_MASK           ;	

	if ( NOTIFY_COMMAND_LFTPGET == notify_type )
	{
		if ( ERR_FTPGET_PROCESS == err_type )
		{
			INT8U percentage = (INT8U)(((double)notify_info->received_size / 
			                   (double)notify_info->total_size) * 100.);

			fw_dbgfl( D_ERR, VT_RED "LFTPGet : %lu / %lu (%d %%) \n" VT_END,
									notify_info->received_size,
									notify_info->total_size   ,
									percentage                );
		}
		else if ( ERR_NOT_FOUND_HOST == err_type )
		{
			fw_dbgfl( D_ERR, VT_RED "LFTPGet : No route to host. \n" VT_END );
		}
		else if ( ERR_NOT_FOUND_FILE == err_type )
		{
			fw_dbgfl( D_ERR, VT_RED "LFTPGet : Not found a File or disconnected while the file is transmitted. \n" VT_END );
		}
		else if ( ERR_NOT_SERVICE == err_type )
		{
			fw_dbgfl( D_ERR, VT_RED "FTPGet : Host is alive but FTP is not service. \n" VT_END );
		}
		else if ( ERR_TIMEOUT == err_type )
		{
			fw_dbgfl( D_ERR, VT_RED "LFTPGet : Timeout \n" VT_END );
		}
		else if ( ERR_FAIL == err_type )
		{
			fw_dbgfl( D_ERR, VT_RED "LFTPGet : Unknown FTP Status \n" VT_END );
		}
		else if ( ERR_NOT_OPEN == err_type )
		{
			fw_dbgf( D_ERR, VT_RED "LFTPGet : Class is not Open \n" VT_END );
		}
		else if ( ERR_NOT_CONNECTED== err_type )
		{
			fw_dbgf( D_ERR, VT_RED "LFTPGet : Not connected \n" VT_END );
		}
		else if ( ERR_FATAL == err_type )
		{
			fw_dbgf( D_ERR, VT_RED "LFTPGet : Fatal error \n" VT_END );
		}
		else if ( ERR_STORE_FAILED == err_type )
		{
			fw_dbgf( D_ERR, VT_RED "LFTPGet : Store failed \n" VT_END );
		}
		else if ( ERR_LOGIN_FAILED == err_type )
		{
			fw_dbgf( D_ERR, VT_RED "LFTPGet : Login failedd \n" VT_END );
		}
		else if ( ERR_NOT_SUPP == err_type )
		{
			fw_dbgf( D_ERR, VT_RED "LFTPGet : Operation not supported \n" VT_END );
		}
		else if ( ERR_FILE_MOVED == err_type )
		{
			fw_dbgf( D_ERR, VT_RED "LFTPGet : File moved \n" VT_END );
		}
		else if ( INITIAL_STATE == err_type )
		{
			fw_dbgfl( D_INFO, VT_YELLOW "LFTP get Initail \n" VT_END );
		}
		else if ( CONNECTING_STATE == err_type )
		{
			fw_dbgfl( D_INFO, VT_YELLOW "LFTP get Connecting... \n" VT_END );
		}
		else if ( CONNECTED_STATE == err_type )
		{
			fw_dbgfl( D_INFO, VT_YELLOW "LFTP get Connected!! \n" VT_END );
		}
		else if ( WAITING_STATE == err_type )
		{
			fw_dbgfl( D_INFO, VT_YELLOW "LFTP get Waitting... \n" VT_END );
		}
		else if ( DATA_OPEN_STATE == err_type )
		{
			fw_dbgfl( D_INFO, VT_YELLOW "LFTP get Data CH Open \n" VT_END );
		}
		else if ( CWD_CWD_WAITING_STATE == err_type )
		{
			fw_dbgfl( D_INFO, VT_YELLOW "LFTP get CWD response waitting... \n" VT_END );
		}
		else if ( USER_RESP_WAITING_STATE == err_type )
		{
			fw_dbgfl( D_INFO, VT_YELLOW "LFTP get User response waitting... \n" VT_END );
		}
		else if ( DATASOCKET_CONNECTING_STATE == err_type )
		{
			fw_dbgfl( D_INFO, VT_YELLOW "LFTP get Data CH Connecting... \n" VT_END );
		}
		else if( ERR_SUCCESS == err_type ) /* Success */
		{
			fw_dbgfl( D_INFO, VT_GREEN "Success FTP Get... \n" VT_END );
		}
		else /* Unknown */
		{
			fw_dbgfl( D_INFO, VT_GREEN "unknown %08X... \n" VT_END, 
									   notify_info->status );
		}
	}
	else if ( NOTIFY_COMMAND_LFTPPUT == notify_type )
	{
		if ( ERR_FTPGET_PROCESS == err_type )
		{
			fw_dbgf( D_ERR, VT_RED "LFTPPut : %lu / %lu (%d %%) \n" VT_END, 
								   notify_info->received_size,
								   notify_info->total_size   ,
								   notify_info->percentage   );
		}
		else if ( ERR_NOT_FOUND_HOST == err_type )
		{
			fw_dbgf( D_ERR, VT_RED "LFTPPut : No route to host. \n" VT_END );
		}
		else if ( ERR_NOT_FOUND_FILE == err_type )
		{
			fw_dbgf( D_ERR, VT_RED "LFTPPut : No such file or directory or Access failed \n" VT_END );
		}
		else if ( ERR_NOT_SERVICE == err_type )
		{
			fw_dbgf( D_ERR, VT_RED "LFTPPut : Connection refused \n" VT_END );
		}
		else if ( ERR_NOT_OPEN == err_type )
		{
			fw_dbgf( D_ERR, VT_RED "LFTPPut : Class is not Open \n" VT_END );
		}
		else if ( ERR_NOT_OPEN == err_type )
		{
			fw_dbgf( D_ERR, VT_RED "LFTPPut : Class is not Open \n" VT_END );
		}
		else if ( ERR_NOT_CONNECTED == err_type )
		{
			fw_dbgf( D_ERR, VT_RED "LFTPPut : Not connected \n" VT_END );
		}
		else if ( ERR_FATAL == err_type )
		{
			fw_dbgf( D_ERR, VT_RED "LFTPPut : Fatal error \n" VT_END );
		}
		else if ( ERR_STORE_FAILED == err_type )
		{
			fw_dbgf( D_ERR, VT_RED "LFTPPut : Store failed \n" VT_END );
		}
		else if ( ERR_LOGIN_FAILED == err_type )
		{
			fw_dbgf( D_ERR, VT_RED "LFTPPut : Login failedd \n" VT_END );
		}
		else if ( ERR_NOT_SUPP == err_type )
		{
			fw_dbgf( D_ERR, VT_RED "LFTPPut : Operation not supported \n" VT_END );
		}
		else if ( ERR_FILE_MOVED == err_type )
		{
			fw_dbgf( D_ERR, VT_RED "LFTPPut : File moved \n" VT_END );
		}	
		else if ( ERR_SUCCESS == err_type ) /* Success */
		{
			if(notify_info->total_size == notify_info->received_total_size)
			{
				fw_dbgf( D_INFO, VT_GREEN "Success LFTP Put... \n" VT_END );
			}
		}
		else /* Unknown */
		{
			fw_dbgfl( D_INFO, VT_GREEN "unknown %08X... \n" VT_END, 
									   notify_info->status );
		}
		
	}
	else if ( NOTIFY_COMMAND_FTPGET == notify_type )
	{
		if ( ERR_FTPGET_PROCESS == err_type )
		{
			INT8U percentage = (INT8U)(((double)notify_info->received_size / 
			                   (double)notify_info->total_size) * 100.);
			fw_dbgfl( D_ERR, VT_RED "FTPGet : %lu / %lu (%d %%) \n" VT_END, 
									notify_info->received_size,
									notify_info->total_size   ,
									percentage                );
		}
		else if ( ERR_NOT_FOUND_HOST == err_type )
		{
			fw_dbgfl( D_ERR, VT_RED "FTPGet : FTP Service is not alive. \n" VT_END );
		}
		else if ( ERR_NOT_FOUND_FILE == err_type )
		{
			fw_dbgfl( D_ERR, VT_RED "FTPGet : Not found a File or disconnected while the file is transmitted. \n" VT_END );
		}
		else if ( ERR_NOT_SERVICE == err_type )
		{
			fw_dbgfl( D_ERR, VT_RED "FTPGet : Host is alive but FTP is not service. \n" VT_END );
		}
		else if ( ERR_TIMEOUT == err_type )
		{
			fw_dbgfl( D_ERR, VT_RED "FTPGet : Timeout \n" VT_END );
		}
		else if ( ERR_FAIL == err_type )
		{
			fw_dbgfl( D_ERR, VT_RED "FTPGet : Unknown FTP Status \n" VT_END );
		}
		else /* Success */
		{
			fw_dbgfl( D_INFO, VT_GREEN "Success FTP Get... \n" VT_END );
		}
	}
	else if ( NOTIFY_COMMAND_ZIP == notify_type )
	{
		if ( ERR_FAIL_CRC == err_type )
		{
			fw_dbgf( D_ERR, VT_RED "Zip : CRC Error. \n" VT_END );
		}
		else if ( ERR_NOT_FOUND_FILE == err_type )
		{
			fw_dbgf( D_ERR, VT_RED "Zip  : Not found a File \n" VT_END );
		}
		else if ( ERR_INVALID_TYPE == err_type )
		{
			fw_dbgf( D_ERR, VT_RED "Zip  : Unknown File Type \n" VT_END );
		}		
		else if ( ERR_FAIL == err_type )
		{
			fw_dbgf( D_ERR, VT_RED "Zip  : Unknown Error \n" VT_END );
		}
		else if ( ERR_INCOMPLETE == err_type )
		{
			fw_dbgf( D_ERR, VT_RED "Zip  : Incomplete \n" VT_END );
		}
		else if ( ERR_NOT_SERVICE == err_type )
		{
			fw_dbgf( D_ERR, VT_RED "Zip  : Not Service \n" VT_END );
		}
		else /* Success */
		{
			fw_dbgf( D_ERR, VT_RED "Zip  : Success...\n" VT_END );
		}
	}
	else if ( NOTIFY_COMMAND_UNZIP == notify_type )
	{
		if ( ERR_FAIL_CRC == err_type )
		{
			fw_dbgf( D_ERR, VT_RED "Unzip : CRC Error. \n" VT_END );
		}
		else if ( ERR_NOT_FOUND_FILE == err_type )
		{
			fw_dbgf( D_ERR, VT_RED "Unzip : Not found a File \n" VT_END );
		}
		else if ( ERR_INVALID_TYPE == err_type )
		{
			fw_dbgf( D_ERR, VT_RED "Unzip : Unknown File Type \n" VT_END );
		}		
		else if ( ERR_FAIL == err_type )
		{
			fw_dbgf( D_ERR, VT_RED "Unzip : Unknown Error \n" VT_END );
		}
		else if ( ERR_INCOMPLETE == err_type )
		{
			fw_dbgf( D_ERR, VT_RED "Unzip : Incomplete \n" VT_END );
		}
		else if ( ERR_NOT_SERVICE == err_type )
		{
			fw_dbgf( D_ERR, VT_RED "Unzip : Not Service \n" VT_END );
		}
		else /* Success */
		{
			fw_dbgf( D_ERR, VT_RED "Unzip : Success...\n" VT_END );
		}
	}
	/* Network Monitor
	 * agent / include / agent_define.h
	 * ex ) #define NOTIFY_NETMON_AGENT AGENT_SYSTEM
	 */
	else if ( NOTIFY_COMMAND_IP == notify_type )
	{
		fw_dbgf( D_INFO, VT_GREEN "Network IP changed\n" VT_END );
	}
	else if ( NOTIFY_COMMAND_GW == notify_type )
	{
		fw_dbgf( D_INFO, VT_GREEN "Network Gateway changed\n" VT_END );
	}
	else if ( NOTIFY_COMMAND_LINK == notify_type )
	{
		fw_dbgf( D_INFO, VT_GREEN "Network Link has been plugged or pulled\n" VT_END );
	}
#endif


	return nReturn;
}

/* -------------------------------------------------------------------------- */
/* Local Routine                                                              */
/* This is called before Local_Routine */
static void Local_Init( void )
{
	INT8U i = 0;
	INT8U AmpInx = 0;		//2017-03-08
	
	KeyBuzInit();
	SimKeyBuzInit();

	//TimerLEDBlink 	= get_tickcount();
	//TimerADCRead  	= get_tickcount();
	//TimerSysTick	= get_tickcount();
	//TimerAcAlarm	= get_tickcount();
	for ( i = 0; i < PAU_MAX; i++)
	{
		TimerMimoStandbyMode[i] = get_tickcount();		//2016-06-20
	}	
	TimerSectorMode	= get_tickcount();
	//TimerAutoDelaySetCheck = get_tickcount();
	
	g_SysSts->TimerSts.TimerAmpStandByMode	= get_tickcount();
	g_SysSts->TimerSts.TimerAsmSchMode	= get_tickcount();			//2020-04-16 20pncr

	for ( i = 0; i < PAU_MAX; i++)
	{
		g_SysSts->TimerSts.TimerMimoStandByMode[i]	= get_tickcount();
	}
	
	g_SysSts->TimerSts.TimerRvsSelfTest 	= get_tickcount();
	g_SysSts->TimerSts.TimerSectorModeCtrl	= get_tickcount();

	//TimerRegist(TimerTS2ReturnOnOff, Time1Sec);
	TimerRegist(TimerFwdPwrCal, Time1Sec*3);
	TimerRegist(TimerOpticAlarmROIDCheck, (Time1Sec*20L));
	TimerRegist(TimeriMhsDelay, Time1Sec*30);

#ifdef NEVER	//2017-01-24
	DelayAlarmCheck(iMHS_DELAY_TYPE_LTE21_SEC1);
	DelayAlarmCheck(iMHS_DELAY_TYPE_LTE08_SEC1);
	DelayAlarmCheck(iMHS_DELAY_TYPE_LTE18_SEC1);
	DelayAlarmCheck(iMHS_DELAY_TYPE_LTE26_SEC1);
#endif /* NEVER */
#if 1		//2017-01-24
	DelayAlarmCheck(_Lte21_S_Delay);
	DelayAlarmCheck(_Lte26_S_Delay);
	DelayAlarmCheck(_Lte08_S_Delay);
	DelayAlarmCheck(_Lte18_S_Delay);
#endif /* NEVER */

	TimerRegist(TimerADCRead, Time1Sec);
	TimerRegist(TimerVfdWriting, Time100mSec);	
	TimerRegist(TimerLed, Time100mSec*5L);
	TimerRegist(TimerKeyDet, Time100mSec);	


#ifdef NEVER
	fw_dbgf( D_TH, VT_RED "Bp_DelayMeasuredValue_Lte21[%d] \n" VT_END, Bp_DelayMeasuredValue_Lte21); 
	fw_dbgf( D_TH, VT_RED "Bp_DelayMeasuredValue_Lte26[%d] \n" VT_END, Bp_DelayMeasuredValue_Lte26); 
	fw_dbgf( D_TH, VT_RED "Bp_DelayMeasuredValue_Lte08[%d] \n" VT_END, Bp_DelayMeasuredValue_Lte08); 
	fw_dbgf( D_TH, VT_RED "Bp_DelayMeasuredValue_Lte18[%d] \n" VT_END, Bp_DelayMeasuredValue_Lte18); 
#endif /* NEVER */

	for ( i = 0; i < AUTO_RESET_TYPE_CNT; i++)
	{
		AutoResetbufferInit(&g_SysSts->AmpSts.AutoResetMode[i], NORMAL);
		//2014-07-15	AutoResetAlarmTotalTimeCnt = 0;
		//2014-07-15	AutoResetAlarmModeCnt = 0;
	}

	if (g_SysSts->AlmSts.ResetCause == EtcReset)
	{
		g_SysSts->AmpSts.AutoResetMode[AUTO_RESET_INDEX_QRO_LINK_FAIL_ALARM].AlarmModeCnt 	    = ReadEEprom(Bp_AlarmModeCnt);
		g_SysSts->AmpSts.AutoResetMode[AUTO_RESET_INDEX_QRO_LINK_FAIL_ALARM].AlarmTotalTimeCnt  = ReadEEprom(Bp_AlarmTotalTimeCnt) << 8;
		g_SysSts->AmpSts.AutoResetMode[AUTO_RESET_INDEX_QRO_LINK_FAIL_ALARM].AlarmTotalTimeCnt += ReadEEprom(Bp_AlarmTotalTimeCntEnd);

		g_IRoSts->IRoAlm.AutoReset_LinkFail = ALARM;

		if (DebugCheckFunc(DEBUG_3TH_UDA_AUTO_RESET, DEBUG_2ND_TX_ENABLE))
			fw_dbgf(D_INFO, VT_RED "Auto Reset Link Fail Alarm Flag Set\n" VT_END);	


		if (g_SysSts->AmpSts.AutoResetMode[AUTO_RESET_INDEX_QRO_LINK_FAIL_ALARM].AlarmModeCnt >= AUTO_RESET_MODE_CNT)
		{
			g_SysSts->AmpSts.AutoResetMode[AUTO_RESET_INDEX_QRO_LINK_FAIL_ALARM].AutoResetSuppression = ENABLE;
			g_IRoSts->IRoAlm.SuppressionReset_LinkFail = ALARM;
			
			g_SmsDnrAlarm->SuppressionReset_LinkFail = SET;
			g_SmsDnrPreAlm->SuppressionReset_LinkFail = SET;
			g_SmsDnrAlmChange->SuppressionReset_LinkFail = RESET;

			//USART1Printf("2 SuppressionReset_LinkFail Flag Set[%d] \n",AutoResetAlarmModeCnt);
			g_SysSts->AmpSts.AutoResetMode[AUTO_RESET_INDEX_QRO_LINK_FAIL_ALARM].AlarmModeCnt = 0;
			//WriteEEprom(Bp_AlarmModeCnt, 0x00);
			//QMROSts->AutoResetSuppression = Enable;

			if (DebugCheckFunc(DEBUG_3TH_UDA_AUTO_RESET, DEBUG_2ND_TX_ENABLE))
				fw_dbgf(D_INFO, VT_RED "SuppressionReset_LinkFail Set\n" VT_END);	
			
		}
	}
	
//2014-07-15	QMROSts->AutoResetSuppression = Disable;
	

	for ( i = 0; i < PAYLOAD_PATH_MAX; i++)
	{
		RvsDigPwrPayloadOffBufferClear(i);
	}
	
	for ( i = 0; i < PAU_AUTO_MODE_CNT; i++)
	{
		PauAutoOffBufferClear(i, TRUE);		//Siso
		PauAutoOffBufferClear(i, FALSE);	//Mimo
	}

	//2016-08-09	pncr	RVS AmpStandby
	for ( i = 0; i < PAU_PATH_INX_MAX; i++)
	{
		g_SysSts->AmpSts.AmpStandbyModeRvsAmpBpVal[i] = ENABLE;
	}
	//

	TimerRegist(TimerSTCheck, Time1Sec*5);
	TimerRegist(TimerMiBOS, Time1Sec*5);


	TimerRegist(TimerFanAlmPayLoadOffCtrl_S, Time1Sec);//Time1Min);		//check?
	TimerRegist(TimerFanAlmPayLoadOffCtrl_M, Time1Sec);//Time1Min);		//check?


	TimerRegist(TimerSimCheck, Time1Sec*5);
	TimerRegist(TimerSimLed, Time1Sec*5);
	g_SysSts->SimLedTimeLmt = Time100mSec*5;

	TimerRegist(TimerBatteryInsertUserCtrl, Time1Sec*5);	
	for ( AmpInx = 0; AmpInx < PAU_MAX; AmpInx++)	//2017-03-08
	{
		//PauInsertCheckAmpUnUseCtrl_Clear(AmpInx);
		DeviceFailAlarm_SD_Clear(AmpInx);	//2017-01-24 tnl
	}

	TimerRegist(TimerCellSleepMode, Time1Sec*30);		//2020-04-16 20pncr

#if 1	//2021-09-24	//2021-03-23
	AmpOffContinuCntClear_Msm();
	AmpOffContinuCntClear_Asm();
	AmpOffContinuCntClear_Csm();

	PeriodBufferClear();
#endif /* NEVER */

	for ( AmpInx = 0; AmpInx < PAU_MAX; AmpInx++)	//2017-03-08
	{
		g_SysSts->AmpSts.CellSleepModeEnter[AmpInx] = DISABLE;		//2025 pncr 26-01-14	
	}
	

}

static void Local_Routine( void )
{
	AdcReadFunc();
	VfdInsertCheck();
	RunLedDisplay();

	CwOn3MinCheck();
		
	GreenMode();
	BattExtensionMode(&g_SysSts->AmpSts.BattExtModeStep);
	
	MimoStandbyMode(PAU_LTE08_M_INX,  &g_SysSts->AmpSts.MimoStandbyModeLte08Step);
	MimoStandbyMode(PAU_LTE18_M_INX,  &g_SysSts->AmpSts.MimoStandbyModeLte18Step);
	MimoStandbyMode(PAU_WLTE21_M_INX, &g_SysSts->AmpSts.MimoStandbyModeLte21Step);
	MimoStandbyMode(PAU_LTE26_M_INX,  &g_SysSts->AmpSts.MimoStandbyModeLte26Step);

	AmpStandbyMode(&g_SysSts->AmpSts.AmdStandbyModeStep);
	RvsSelfTestFunc(&g_SysSts->SelfSts.RvsSelfTestStep);

//2016-10-18	SectorModeCheckFunc();

	iMHS_DelayCheck();

	BatteryChargeCheckFunc(&g_SysSts->AlmSts.BatteryFailStep);
	BatteryInsertCheckFunc(&g_SysSts->AlmSts.BatteryInsertStep);
	
	DigPdShutdownChk();

#if 1
	if (GetiRoRcuType() == __MiBOS_IRO_MIMO)
	{
		DL_Switch_Check_Func(PAU_WLTE21_S_INX, &g_SysSts->AmpSts.DL_SW_Step_WLte21);
		DL_Switch_Check_Func(PAU_2G_LTE08_S_INX, &g_SysSts->AmpSts.DL_SW_Step_Lte08);
		DL_Switch_Check_Func(PAU_LTE18_S_INX, &g_SysSts->AmpSts.DL_SW_Step_Lte18);
		DL_Switch_Check_Func(PAU_LTE26_S_INX, &g_SysSts->AmpSts.DL_SW_Step_Lte26);
	}
#endif /* NEVER */

	//FA_3G_Mode_Func(&g_SysSts->AmpSts.FA_3G_Step);
	//UL_Switch_Check_Func(&g_SysSts->AmpSts.UL_SW_Step_WLte21);

	OSMCtrlFunc();
	OSMChangeOverFunc();

	MiBOS_Function();

	FanAlmPayLoadOffCtrlFunc(DTU_SISO, (INT8U *)&g_SysSts->AlmSts.FanAlmPayloadStep[DTU_SISO]);
	FanAlmPayLoadOffCtrlFunc(DTU_MIMO, (INT8U *)&g_SysSts->AlmSts.FanAlmPayloadStep[DTU_MIMO]);
	
	RcuResetCheck();
	RcuFwApplyCheck();
	
	SimLedDisplay();
	Sim_Check_Func(&g_SysSts->SimStep);

	CellSleepModeChk();		//2020-04-16 20pncr

	NewDtuVersion();//2021-09-24 : 10-15
}



INT8U GetiRoRcuType(void)
{
	INT8U Ret = __MiBOS_IRO_SISO;
	//__MiBOS_IRO_SISO
	//__MiBOS_IRO_MIMO
	//__MiBOS_IRO_MIMO_FILTER

	// 함수 수정 시 PsuIroStsSend 체크 
	// 이 함수는 __MiBOS_IRO_MIMO_FILTER시 __MiBOS_IRO_MIMO으로 Return 함.

	//2017-06-21	
	if ( (g_IRoSts->RemoteType == __MiBOS_IRO_MIMO) || 
		 (g_IRoSts->RemoteType == __MiBOS_IRO_MIMO_FILTER)) 		//2017-02-20
	{
		Ret = __MiBOS_IRO_MIMO;
	}

	return Ret;
	
	//2017-02-20	return g_IRoSts->RemoteType[RMT_TYPE_RCU_INX];
}


void FanRpmConverter(INT8U *GuiRpmVal, INT8U *ConFanRpm)
{
	INT16U FanRpm = 0;
	char  FanData[10] = {0,};
	char  FanAscData[10] = {0,};

	//1Step -> 0.1Step Ascii
	FanRpm = WORD(GuiRpmVal[0], GuiRpmVal[1]) * 10;		// 1Step-> 0.1Step
	//printf("FanRpm %d\n",FanRpm);
	//printf("FanRpm %04X\n",FanRpm);
	snprintf(FanData, sizeof(FanData), "%04X", FanRpm);	//semgrep	sprintf(FanData, "%04X", FanRpm);
	//printf("FanData %02X %02X %02X %02X \n",FanData[0],FanData[1],FanData[2],FanData[3]);
	snprintf(FanAscData, sizeof(FanAscData), "%s", FanData);	//semgrep	sprintf(FanAscData, "%s", FanData);
	//printf("FanAscData %02X %02X %02X %02X \n",FanAscData[0],FanAscData[1],FanAscData[2],FanAscData[3]);
	
	ConFanRpm[0] = FanAscData[0];
	ConFanRpm[1] = FanAscData[1];
	ConFanRpm[2] = FanAscData[2];
	ConFanRpm[3] = FanAscData[3];
}



#if 1
///////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////
// GREEN MODE
///////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////
INT8U GreenModeAmpPowerCheck(void)
{
	INT16S AmpPwr = 0, PwrLmt = 0;//PAU_GREENMODE_LEVEL_WLTE21;
	INT8U  GreenModeRet[PAU_MAX] = {0,};
	INT8U  i = 0;

	for ( i = 0; i < PAU_MAX; i++) GreenModeRet[i] = DISABLE;

#if 1	//2016-08-08 check?

	//////////WCDMA / LTE 21 SISO///////////////////////////////////////////////////////////////////////////////////////
	AmpPwr =  (INT16S)g_IRoSts->FwdPwr_WLte21_S[0] *10L;
	AmpPwr += (INT16S)g_IRoSts->FwdPwr_WLte21_S[1];

	//WCDMA+LTE21 : FAAlocation_3G Siso : 46dBm
	//WCDMA+LTE21 : FAAlocation_3G Mimo : LTE2.1만 사용시와 동일 43dBm
	//LTE21 : FAAlocation_3G X : 43dBm
	//WCDMA : FAAlocation_3G X : 43dBm

	if ((g_IRoSts->WcdmaUse == _USE) && (g_IRoSts->Lte21SisoUse == _USE))
	{
		switch(g_IRoSts->FAAlocation_3G)
		{
			case FA3G_LOC_4FA_SISO:
				PwrLmt = PAU_GREENMODE_LEVEL_WLTE21_3G_FA_SISO;
			break;

			case FA3G_LOC_4FA_MIMO:
				PwrLmt = PAU_GREENMODE_LEVEL_WLTE21_3G_FA_MIMO;
			break;

			default:
				goto TX0_END;		//미체크 
			break;
		}	
		
		if (g_SysSts->AmpSts.GreenModeOnOff[PAU_WLTE21_S_INX] == ENABLE)		//Green Mode 진입 상태
		{
			if (AmpPwr >= (PwrLmt - 50 )) 
			{
				g_SysSts->AmpSts.GreenModeOnOff[PAU_WLTE21_S_INX] = DISABLE;	//Green Mode 해제 Level
				GreenModeRet[PAU_WLTE21_S_INX] = DISABLE;
			}
			else  GreenModeRet[PAU_WLTE21_S_INX] = ENABLE;
		}
		else														//Green Mode 미진입 상태
		{	
			if (AmpPwr <= (PwrLmt - 100))
			{
				g_SysSts->AmpSts.GreenModeOnOff[PAU_WLTE21_S_INX] = ENABLE;	//Green Mode 진입 Level
				GreenModeRet[PAU_WLTE21_S_INX] = ENABLE;
			}
		}
	}
	else if (g_IRoSts->WcdmaUse == _USE)
	{
		switch(g_IRoSts->FAAlocation_3G)
		{
			case FA3G_LOC_4FA_SISO:
				PwrLmt = PAU_GREENMODE_LEVEL_WCDMA;
			break;

			case FA3G_LOC_4FA_MIMO:
				goto TX0_END;				//미체크
			break;
			
			default:
				goto TX0_END;				//미체크
			break;
		}

		if (g_SysSts->AmpSts.GreenModeOnOff[PAU_WLTE21_S_INX] == ENABLE)		//Green Mode 진입 상태
		{
			if (AmpPwr >= (PwrLmt - 50 )) 
			{
				g_SysSts->AmpSts.GreenModeOnOff[PAU_WLTE21_S_INX] = DISABLE;	//Green Mode 해제 Level
				GreenModeRet[PAU_WLTE21_S_INX] = DISABLE;
			}
			else  GreenModeRet[PAU_WLTE21_S_INX] = ENABLE;
		}
		else												//Green Mode 미진입 상태
		{	
			if (AmpPwr <= (PwrLmt - 100))
			{
				g_SysSts->AmpSts.GreenModeOnOff[PAU_WLTE21_S_INX] = ENABLE;	//Green Mode 진입 Level
				GreenModeRet[PAU_WLTE21_S_INX] = ENABLE;
			}
		}	

	}
	else if (g_IRoSts->Lte21SisoUse == _USE)
	{
		PwrLmt = PAU_GREENMODE_LEVEL_LTE21;
	
		if (g_SysSts->AmpSts.GreenModeOnOff[PAU_WLTE21_S_INX] == ENABLE)		//Green Mode 진입 상태
		{
			if (AmpPwr >= (PwrLmt - 50 )) 
			{
				g_SysSts->AmpSts.GreenModeOnOff[PAU_WLTE21_S_INX] = DISABLE;	//Green Mode 해제 Level
				GreenModeRet[PAU_WLTE21_S_INX] = DISABLE;
			}
			else  GreenModeRet[PAU_WLTE21_S_INX] = ENABLE;
		}
		else												//Green Mode 미진입 상태
		{	
			if (AmpPwr <= (PwrLmt - 100))
			{
				g_SysSts->AmpSts.GreenModeOnOff[PAU_WLTE21_S_INX] = ENABLE;	//Green Mode 진입 Level
				GreenModeRet[PAU_WLTE21_S_INX] = ENABLE;
			}
		}
	}
	else
	{
TX0_END:	
		GreenModeRet[PAU_WLTE21_S_INX] = ENABLE;
		g_SysSts->AmpSts.GreenModeOnOff[PAU_WLTE21_S_INX] = DISABLE;
	}


	if (DebugCheckFunc(DEBUG_3TH_GREEN_MODE, DEBUG_2ND_TX_ENABLE)) 
	{
		fw_dbgf( D_PRO_CK, VT_GREEN "LTE2.1 TX0 : AmpPwr[%d], PwrLmt[%d], WcdmaUse[%d], Lte21SisoUse[%d], FAAlocation_3G[%d], BandSelect_Lte21[%d]\n" VT_END, 
				AmpPwr, PwrLmt, g_IRoSts->WcdmaUse, g_IRoSts->Lte21SisoUse, g_IRoSts->FAAlocation_3G, g_IRoSts->BandSelect_Lte21);
		fw_dbgf( D_PRO_CK, VT_GREEN "LTE2.1 TX0 : GreenModeRet[%d], GreenModeOnOff[%d]\n" VT_END, GreenModeRet[PAU_WLTE21_S_INX], g_SysSts->AmpSts.GreenModeOnOff[PAU_WLTE21_S_INX] ); 
	}

	
//////////WCDMA / LTE 21 Mimo///////////////////////////////////////////////////////////////////////////////////////
	if (GetiRoRcuType() == __MiBOS_IRO_MIMO)
	{
		AmpPwr =  (INT16S)g_IRoSts->FwdPwr_WLte21_M[0] *10L;
		AmpPwr += (INT16S)g_IRoSts->FwdPwr_WLte21_M[1];

		if ((g_SysSts->WcdmaMimoUse == _USE) && (g_IRoSts->Lte21MimoUse == _USE))
		{
			switch(g_IRoSts->FAAlocation_3G)
			{
				case FA3G_LOC_4FA_SISO:
					PwrLmt = PAU_GREENMODE_LEVEL_WLTE21_3G_FA_MIMO;
				break;

				case FA3G_LOC_4FA_MIMO:
					PwrLmt = PAU_GREENMODE_LEVEL_WLTE21_3G_FA_SISO;
				break;

				default:
					goto TX1_END;		//미체크 
				break;
			}	
			
			if (g_SysSts->AmpSts.GreenModeOnOff[PAU_WLTE21_M_INX] == ENABLE)		//Green Mode 진입 상태
			{
				if (AmpPwr >= (PwrLmt - 50 )) 
				{
					g_SysSts->AmpSts.GreenModeOnOff[PAU_WLTE21_M_INX] = DISABLE;	//Green Mode 해제 Level
					GreenModeRet[PAU_WLTE21_M_INX] = DISABLE;
				}
				else  GreenModeRet[PAU_WLTE21_M_INX] = ENABLE;
			}
			else												//Green Mode 미진입 상태
			{	
				if (AmpPwr <= (PwrLmt - 100))
				{
					g_SysSts->AmpSts.GreenModeOnOff[PAU_WLTE21_M_INX] = ENABLE;	//Green Mode 진입 Level
					GreenModeRet[PAU_WLTE21_M_INX] = ENABLE;
				}
			}
		}
		else if (g_SysSts->WcdmaMimoUse == _USE)
		{
			switch(g_IRoSts->FAAlocation_3G)
			{
				case FA3G_LOC_4FA_SISO:
					goto TX1_END;		//미체크 
				break;

				case FA3G_LOC_4FA_MIMO:
					PwrLmt = PAU_GREENMODE_LEVEL_WCDMA;
				break;

				default:
					goto TX1_END;		//미체크 
				break;
			}

			if (g_SysSts->AmpSts.GreenModeOnOff[PAU_WLTE21_M_INX] == ENABLE)		//Green Mode 진입 상태
			{
				if (AmpPwr >= (PwrLmt - 50 )) 
				{
					g_SysSts->AmpSts.GreenModeOnOff[PAU_WLTE21_M_INX] = DISABLE;	//Green Mode 해제 Level
					GreenModeRet[PAU_WLTE21_M_INX] = DISABLE;
				}
				else  GreenModeRet[PAU_WLTE21_M_INX] = ENABLE;
			}
			else												//Green Mode 미진입 상태
			{	
				if (AmpPwr <= (PwrLmt - 100))
				{
					g_SysSts->AmpSts.GreenModeOnOff[PAU_WLTE21_M_INX] = ENABLE;	//Green Mode 진입 Level
					GreenModeRet[PAU_WLTE21_M_INX] = ENABLE;
				}
			}	

		}
		else if (g_IRoSts->Lte21MimoUse == _USE)
		{
			PwrLmt = PAU_GREENMODE_LEVEL_LTE21;
		
			if (g_SysSts->AmpSts.GreenModeOnOff[PAU_WLTE21_M_INX] == ENABLE)		//Green Mode 진입 상태
			{
				if (AmpPwr >= (PwrLmt - 50 )) 
				{
					g_SysSts->AmpSts.GreenModeOnOff[PAU_WLTE21_M_INX] = DISABLE;	//Green Mode 해제 Level
					GreenModeRet[PAU_WLTE21_M_INX] = DISABLE;
				}
				else  GreenModeRet[PAU_WLTE21_M_INX] = ENABLE;
			}
			else												//Green Mode 미진입 상태
			{	
				if (AmpPwr <= (PwrLmt - 100))
				{
					g_SysSts->AmpSts.GreenModeOnOff[PAU_WLTE21_M_INX] = ENABLE;	//Green Mode 진입 Level
					GreenModeRet[PAU_WLTE21_M_INX] = ENABLE;
				}
			}
		}
		else
		{
	TX1_END:	
			GreenModeRet[PAU_WLTE21_M_INX] = ENABLE;
			g_SysSts->AmpSts.GreenModeOnOff[PAU_WLTE21_M_INX] = DISABLE;
		}

		if (DebugCheckFunc(DEBUG_3TH_GREEN_MODE, DEBUG_2ND_TX_ENABLE)) 
		{
			fw_dbgf( D_PRO_CK, VT_YELLOW "LTE2.1 TX1 : AmpPwr[%d], PwrLmt[%d], WcdmaUse[%d], Lte21MimoUse[%d], FAAlocation_3G[%d], BandSelect_Lte21[%d]\n" VT_END, 
					AmpPwr, PwrLmt, g_SysSts->WcdmaMimoUse, g_IRoSts->Lte21MimoUse, g_IRoSts->FAAlocation_3G, g_IRoSts->BandSelect_Lte21);
			fw_dbgf( D_PRO_CK, VT_YELLOW "LTE2.1 TX1 : GreenModeRet[%d], GreenModeOnOff[%d]\n" VT_END, GreenModeRet[PAU_WLTE21_M_INX], g_SysSts->AmpSts.GreenModeOnOff[PAU_WLTE21_M_INX] ); 
		}
	}

#endif


#if 1 //check?
	//////////CDMA / LTE 800 SISO///////////////////////////////////////////////////////////////////////////////////////
	if (AmpUseFlagReturnFunc(PAU_2G_LTE08_S_INX) == _USE) 
	{
		AmpPwr =  (INT16S)g_IRoSts->FwdPwr_2G_Lte08_S[0] *10L;
		AmpPwr += (INT16S)g_IRoSts->FwdPwr_2G_Lte08_S[1];

		if ((g_IRoSts->CdmaUse == _USE) && (g_IRoSts->Lte08SisoUse == _USE))
		{
			PwrLmt = PAU_GREENMODE_LEVEL_CDMA_LTE08;
		}
		else if ((g_IRoSts->CdmaUse == _USE) && (g_IRoSts->Lte08SisoUse == _UNUSE))
		{
			PwrLmt = PAU_GREENMODE_LEVEL_CDMA;
		}				
		else if ((g_IRoSts->CdmaUse == _UNUSE) && (g_IRoSts->Lte08SisoUse == _USE))
		{
			PwrLmt = PAU_GREENMODE_LEVEL_LTE08;
		}
		
		if (g_SysSts->AmpSts.GreenModeOnOff[PAU_2G_LTE08_S_INX] == ENABLE)		//Green Mode 진입 상태
		{
			if (AmpPwr >= (PwrLmt - 50 )) 
			{
				g_SysSts->AmpSts.GreenModeOnOff[PAU_2G_LTE08_S_INX] = DISABLE;	//Green Mode 해제 Level
				GreenModeRet[PAU_2G_LTE08_S_INX] = DISABLE;
			}
			else  GreenModeRet[PAU_2G_LTE08_S_INX] = ENABLE;
		}
		else												//Green Mode 미진입 상태
		{	
			if (AmpPwr <= (PwrLmt - 100))
			{
				g_SysSts->AmpSts.GreenModeOnOff[PAU_2G_LTE08_S_INX] = ENABLE;	//Green Mode 진입 Level
				GreenModeRet[PAU_2G_LTE08_S_INX] = ENABLE;
			}
		}
	}
	else
	{
		GreenModeRet[PAU_2G_LTE08_S_INX] = ENABLE;
		g_SysSts->AmpSts.GreenModeOnOff[PAU_2G_LTE08_S_INX] = DISABLE;
	}
	if (DebugCheckFunc(DEBUG_3TH_GREEN_MODE, DEBUG_2ND_TX_ENABLE)) 
	{
		fw_dbgf( D_PRO_CK, VT_YELLOW "LTE0.8 TX0 : AmpPwr[%d], PwrLmt[%d], Lte08SisoUse[%d]\n" VT_END, AmpPwr, PwrLmt, g_IRoSts->Lte08SisoUse);
		fw_dbgf( D_PRO_CK, VT_YELLOW "LTE0.8 TX0 : GreenModeRet[%d], GreenModeOnOff[%d]\n" VT_END, GreenModeRet[PAU_2G_LTE08_S_INX], g_SysSts->AmpSts.GreenModeOnOff[PAU_2G_LTE08_S_INX] ); 
	}
	
	//////////LTE 800 MIMO///////////////////////////////////////////////////////////////////////////////////////
	if (GetiRoRcuType() == __MiBOS_IRO_MIMO)
	{
		if (g_IRoSts->Lte08MimoUse == _USE)
		{
			AmpPwr =  (INT16S)g_IRoSts->FwdPwr_Lte08_M[0] *10L;
			AmpPwr += (INT16S)g_IRoSts->FwdPwr_Lte08_M[1];

			PwrLmt = PAU_GREENMODE_LEVEL_LTE08;

			if (g_SysSts->AmpSts.GreenModeOnOff[PAU_LTE08_M_INX] == ENABLE)		//Green Mode 진입 상태
			{
				if (AmpPwr >= (PwrLmt - 50 ))	
				{
					g_SysSts->AmpSts.GreenModeOnOff[PAU_LTE08_M_INX] = DISABLE;	//Green Mode 해제 Level
					GreenModeRet[PAU_LTE08_M_INX] = DISABLE;
				}
				else  GreenModeRet[PAU_LTE08_M_INX] = ENABLE;
			}
			else												//Green Mode 미진입	상태
			{	
				if (AmpPwr <= (PwrLmt - 100))
				{
					g_SysSts->AmpSts.GreenModeOnOff[PAU_LTE08_M_INX] = ENABLE;	//Green Mode 진입 Level
					GreenModeRet[PAU_LTE08_M_INX] = ENABLE;
				}
			}
		}
		else
		{
			GreenModeRet[PAU_LTE08_M_INX] = ENABLE;
			g_SysSts->AmpSts.GreenModeOnOff[PAU_LTE08_M_INX] = DISABLE;
		}
	}
#endif /* NEVER */
	if (DebugCheckFunc(DEBUG_3TH_GREEN_MODE, DEBUG_2ND_TX_ENABLE)) 
	{
		fw_dbgf( D_PRO_CK, VT_YELLOW "LTE0.8 TX1 : AmpPwr[%d], PwrLmt[%d], Lte08MimoUse[%d]\n" VT_END, AmpPwr, PwrLmt, g_IRoSts->Lte08MimoUse);
		fw_dbgf( D_PRO_CK, VT_YELLOW "LTE0.8 TX1 : GreenModeRet[%d], GreenModeOnOff[%d]\n" VT_END, GreenModeRet[PAU_LTE08_M_INX], g_SysSts->AmpSts.GreenModeOnOff[PAU_LTE08_M_INX] ); 
	}
	//////////LTE 1.8G SISO///////////////////////////////////////////////////////////////////////////////////////
	if (g_IRoSts->Lte18SisoUse == _USE) 
	{
		AmpPwr =  (INT16S)g_IRoSts->FwdPwr_Lte18_S[0] *10L;
		AmpPwr += (INT16S)g_IRoSts->FwdPwr_Lte18_S[1];

		PwrLmt = PAU_GREENMODE_LEVEL_LTE18; 

		if (g_SysSts->AmpSts.GreenModeOnOff[PAU_LTE18_S_INX] == ENABLE)		//Green Mode 진입 상태
		{
			if (AmpPwr >= (PwrLmt - 50 )) 
			{
				g_SysSts->AmpSts.GreenModeOnOff[PAU_LTE18_S_INX] = DISABLE;	//Green Mode 해제 Level
				GreenModeRet[PAU_LTE18_S_INX] = DISABLE;
			}
			else  GreenModeRet[PAU_LTE18_S_INX] = ENABLE;
		}
		else												//Green Mode 미진입 상태
		{	
			if (AmpPwr <= (PwrLmt - 100))
			{
				g_SysSts->AmpSts.GreenModeOnOff[PAU_LTE18_S_INX] = ENABLE;	//Green Mode 진입 Level
				GreenModeRet[PAU_LTE18_S_INX] = ENABLE;
			}
		}
	}
	else
	{
		GreenModeRet[PAU_LTE18_S_INX] = ENABLE;
		g_SysSts->AmpSts.GreenModeOnOff[PAU_LTE18_S_INX] = DISABLE;
	}
	if (DebugCheckFunc(DEBUG_3TH_GREEN_MODE, DEBUG_2ND_TX_ENABLE)) 
	{
		fw_dbgf( D_PRO_CK, VT_YELLOW "LTE1.8 TX0 : AmpPwr[%d], PwrLmt[%d], Lte18MimoUse[%d]\n" VT_END, AmpPwr, PwrLmt, g_IRoSts->Lte18SisoUse);
		fw_dbgf( D_PRO_CK, VT_YELLOW "LTE1.8 TX0 : GreenModeRet[%d], GreenModeOnOff[%d]\n" VT_END, GreenModeRet[PAU_LTE18_S_INX], g_SysSts->AmpSts.GreenModeOnOff[PAU_LTE18_S_INX] ); 
	}
	//////////LTE 1.8G MIMO///////////////////////////////////////////////////////////////////////////////////////
	if (GetiRoRcuType() == __MiBOS_IRO_MIMO)
	{
		if (g_IRoSts->Lte18MimoUse == _USE) 	//2013-03-28
		{
			AmpPwr =  (INT16S)g_IRoSts->FwdPwr_Lte18_M[0] *10L;
			AmpPwr += (INT16S)g_IRoSts->FwdPwr_Lte18_M[1];

			PwrLmt = PAU_GREENMODE_LEVEL_LTE18;

			if (g_SysSts->AmpSts.GreenModeOnOff[PAU_LTE18_M_INX] == ENABLE)		//Green Mode 진입 상태
			{
				if (AmpPwr >= (PwrLmt - 50 )) 
				{
					g_SysSts->AmpSts.GreenModeOnOff[PAU_LTE18_M_INX] = DISABLE;	//Green Mode 해제 Level
					GreenModeRet[PAU_LTE18_M_INX] = DISABLE;
				}
				else  GreenModeRet[PAU_LTE18_M_INX] = ENABLE;
			}
			else												//Green Mode 미진입 상태
			{	
				if (AmpPwr <= (PwrLmt - 100))
				{
					g_SysSts->AmpSts.GreenModeOnOff[PAU_LTE18_M_INX] = ENABLE;	//Green Mode 진입 Level
					GreenModeRet[PAU_LTE18_M_INX] = ENABLE;
				}
			}
		}
		else
		{
			GreenModeRet[PAU_LTE18_M_INX] = ENABLE;
			g_SysSts->AmpSts.GreenModeOnOff[PAU_LTE18_M_INX] = DISABLE;
		}
	}

	if (DebugCheckFunc(DEBUG_3TH_GREEN_MODE, DEBUG_2ND_TX_ENABLE)) 
	{
		fw_dbgf( D_PRO_CK, VT_YELLOW "LTE1.8 TX1 : AmpPwr[%d], PwrLmt[%d], Lte18MimoUse[%d]\n" VT_END, AmpPwr, PwrLmt, g_IRoSts->Lte18MimoUse);
		fw_dbgf( D_PRO_CK, VT_YELLOW "LTE1.8 TX1 : GreenModeRet[%d], GreenModeOnOff[%d]\n" VT_END, GreenModeRet[PAU_LTE18_M_INX], g_SysSts->AmpSts.GreenModeOnOff[PAU_LTE18_M_INX] ); 
	}

	//////////LTE 2.6G siso///////////////////////////////////////////////////////////////////////////////////////
	if (g_IRoSts->Lte26SisoUse == _USE)
	{
		AmpPwr =  (INT16S)g_IRoSts->FwdPwr_Lte26_20M_10M_S[0] *10L;
		AmpPwr += (INT16S)g_IRoSts->FwdPwr_Lte26_20M_10M_S[1];

		if (g_SysSts->AmpSts.GreenModeOnOff[PAU_LTE26_S_INX] == ENABLE)		//Green Mode 진입 상태
		{
			if (AmpPwr >= (PAU_GREENMODE_LEVEL_LTE26 - 50 ))	
			{
				g_SysSts->AmpSts.GreenModeOnOff[PAU_LTE26_S_INX] = DISABLE;	//Green Mode 해제 Level
				GreenModeRet[PAU_LTE26_S_INX] = DISABLE;
			}
			else  GreenModeRet[PAU_LTE26_S_INX] = ENABLE;
		}
		else												//Green Mode 미진입	상태
		{	
			if (AmpPwr <= (PAU_GREENMODE_LEVEL_LTE26 - 100))
			{
				g_SysSts->AmpSts.GreenModeOnOff[PAU_LTE26_S_INX] = ENABLE;	//Green Mode 진입 Level
				GreenModeRet[PAU_LTE26_S_INX] = ENABLE;
			}
		}
	}
	else 
	{
		GreenModeRet[PAU_LTE26_S_INX] = ENABLE;
		g_SysSts->AmpSts.GreenModeOnOff[PAU_LTE26_S_INX] = DISABLE;
	}

	if (DebugCheckFunc(DEBUG_3TH_GREEN_MODE, DEBUG_2ND_TX_ENABLE)) 
	{
		fw_dbgf( D_PRO_CK, VT_YELLOW "LTE2.6 TX0 : AmpPwr[%d], PwrLmt[%d], Lte26SisoUse[%d]\n" VT_END, AmpPwr, PAU_GREENMODE_LEVEL_LTE26, g_IRoSts->Lte26SisoUse);
		fw_dbgf( D_PRO_CK, VT_YELLOW "LTE2.6 TX0 : GreenModeRet[%d], GreenModeOnOff[%d]\n" VT_END, GreenModeRet[PAU_LTE26_S_INX], g_SysSts->AmpSts.GreenModeOnOff[PAU_LTE26_S_INX] ); 
	}

	//////////LTE 2.6G mimo///////////////////////////////////////////////////////////////////////////////////////
	if (GetiRoRcuType() == __MiBOS_IRO_MIMO)
	{
		if (g_IRoSts->Lte26MimoUse == _USE)
		{
			AmpPwr =  (INT16S)g_IRoSts->FwdPwr_Lte26_20M_10M_M[0] *10L;
			AmpPwr += (INT16S)g_IRoSts->FwdPwr_Lte26_20M_10M_M[1];

			if (g_SysSts->AmpSts.GreenModeOnOff[PAU_LTE26_M_INX] == ENABLE)		//Green Mode 진입 상태
			{
				if (AmpPwr >= (PAU_GREENMODE_LEVEL_LTE26 - 50 ))	
				{
					g_SysSts->AmpSts.GreenModeOnOff[PAU_LTE26_M_INX] = DISABLE;	//Green Mode 해제 Level
					GreenModeRet[PAU_LTE26_M_INX] = DISABLE;
				}
				else  GreenModeRet[PAU_LTE26_M_INX] = ENABLE;
			}
			else												//Green Mode 미진입	상태
			{	
				if (AmpPwr <= (PAU_GREENMODE_LEVEL_LTE26 - 100))
				{
					g_SysSts->AmpSts.GreenModeOnOff[PAU_LTE26_M_INX] = ENABLE;	//Green Mode 진입 Level
					GreenModeRet[PAU_LTE26_M_INX] = ENABLE;
				}
			}
		}
		else 
		{
			GreenModeRet[PAU_LTE26_M_INX] = ENABLE;
			g_SysSts->AmpSts.GreenModeOnOff[PAU_LTE26_M_INX] = DISABLE;
		}
	}

	if (DebugCheckFunc(DEBUG_3TH_GREEN_MODE, DEBUG_2ND_TX_ENABLE)) 
	{
		fw_dbgf( D_PRO_CK, VT_YELLOW "LTE2.6 TX1 : AmpPwr[%d], PwrLmt[%d], Lte26MimoUse[%d]\n" VT_END, AmpPwr, PAU_GREENMODE_LEVEL_LTE26, g_IRoSts->Lte26MimoUse);
		fw_dbgf( D_PRO_CK, VT_YELLOW "LTE2.6 TX1 : GreenModeRet[%d], GreenModeOnOff[%d]\n" VT_END, GreenModeRet[PAU_LTE26_M_INX], g_SysSts->AmpSts.GreenModeOnOff[PAU_LTE26_M_INX] ); 
	}


	if (GetiRoRcuType() == __MiBOS_IRO_MIMO)
	{
		if ((GreenModeRet[PAU_WLTE21_S_INX] 	== ENABLE) &&
			(GreenModeRet[PAU_2G_LTE08_S_INX] 	== ENABLE) &&
			(GreenModeRet[PAU_LTE18_S_INX] 		== ENABLE) &&
			(GreenModeRet[PAU_LTE26_S_INX] 		== ENABLE) &&
		    (GreenModeRet[PAU_WLTE21_M_INX] 	== ENABLE) &&
			(GreenModeRet[PAU_LTE08_M_INX] 		== ENABLE) &&
			(GreenModeRet[PAU_LTE18_M_INX] 		== ENABLE) &&
			(GreenModeRet[PAU_LTE26_M_INX] 		== ENABLE) )
		{
			return ENABLE;
		}

	}
	else //Siso
	{
		if ((GreenModeRet[PAU_WLTE21_S_INX] 	== ENABLE) &&
			(GreenModeRet[PAU_2G_LTE08_S_INX] 	== ENABLE) &&
			(GreenModeRet[PAU_LTE18_S_INX] 		== ENABLE) &&
			(GreenModeRet[PAU_LTE26_S_INX] 		== ENABLE) )
		{
			return ENABLE;
		}
	}



	return DISABLE;

}


void GreenMode(void)
{
	INT32U StartTimeInforCnt = 0;
	INT32U EndTimeInforCnt = 0;
	INT8U i = 0;
	//INT8U AmpPwr = GreenModePowerCheck();
	INT8U GreenModeRet = GreenModeAmpPowerCheck();

	//USART1Printf("GreenModeRet[%d]\n",GreenModeRet);

	//2013-07-09 Broadcast 받아야 동작 되도록 수정.
	if (DebugCheckFunc(DEBUG_3TH_GREEN_MODE, DEBUG_2ND_TX_ENABLE)) 
	{
		fw_dbgf( D_PRO_CK, VT_YELLOW "GreenModeRet[%d]\n" VT_END, GreenModeRet);
		fw_dbgf( D_PRO_CK, VT_YELLOW "GreenModeUse[%d] AC[%d] DC[%d] Time Recv[%d,%d], PathSw[%d,%d,%d,%d]\n" VT_END, 
			g_IRoSts->GreenModeUse, g_IRoSts->IRoAlm.ACFail, g_IRoSts->IRoAlm.DC0Fail,
			g_SysSts->BroadSts.BroadcastTimeRecvFlag, g_SysSts->BroadSts.ValidBroadcastTimeRecvFlag, 
			g_IRoSts->Lte08FwdPathSel, g_IRoSts->Lte18FwdPathSel, g_IRoSts->Lte21FwdPathSel, g_IRoSts->Lte26FwdPathSel);
	}

	if ((g_IRoSts->GreenModeUse == ENABLE) && (g_IRoSts->IRoAlm.ACFail != ALARM) && (g_SysSts->BroadSts.BroadcastTimeRecvFlag == TRUE) && 
		(g_SysSts->BroadSts.ValidBroadcastTimeRecvFlag == TRUE) && (g_IRoSts->IRoAlm.DC0Fail != ALARM) &&
		(g_IRoSts->Lte08FwdPathSel == NORMAL) && (g_IRoSts->Lte18FwdPathSel == NORMAL) &&
		(g_IRoSts->Lte21FwdPathSel == NORMAL) && (g_IRoSts->Lte26FwdPathSel == NORMAL) )
	{
		StartTimeInforCnt  = g_IRoSts->GreenModeStartTime[0] * 3600L; //시
		StartTimeInforCnt += g_IRoSts->GreenModeStartTime[1] * 60L;	//분

		EndTimeInforCnt  = g_IRoSts->GreenModeStopTime[0] * 3600L;	//시
		EndTimeInforCnt += g_IRoSts->GreenModeStopTime[1] * 60L; 	//분

		if (StartTimeInforCnt < EndTimeInforCnt)
		{
			if ((StartTimeInforCnt <= g_SysSts->TimeInforCnt) &&
				(EndTimeInforCnt   >  g_SysSts->TimeInforCnt))
			{
				g_IRoSts->GreenModeOnOff = GreenModeRet;
			}
			else	//GREEN MODE OFF
			{
				g_IRoSts->GreenModeOnOff = DISABLE;	
			}
		}
		else if (StartTimeInforCnt > EndTimeInforCnt)
		{
			if ((StartTimeInforCnt <= g_SysSts->TimeInforCnt) ||
				(EndTimeInforCnt   >  g_SysSts->TimeInforCnt))
			{
				g_IRoSts->GreenModeOnOff = GreenModeRet;
			}
			else	//GREEN MODE OFF
			{
				g_IRoSts->GreenModeOnOff = DISABLE;	
			}
		}
		else		//GREEN MODE OFF	// 시작 시 분과 정지 시분이 같을 경우. 
		{
			g_IRoSts->GreenModeOnOff = DISABLE;
		}
	}
	else
	{
		g_IRoSts->GreenModeOnOff = DISABLE; //GREEN MODE OFF

		for (i = 0; i < PAU_MAX; i++) g_SysSts->AmpSts.GreenModeOnOff[i] = DISABLE;
	}

	if (g_IRoSts->GreenModeOnOff != g_SysSts->PsuSts.PsuGreenModeOnOff)
	{

		if (g_IRoSts->GreenModeOnOff == ENABLE) g_PsuCtrl->GreedMode = ASC_ENABLE;
		else									g_PsuCtrl->GreedMode = ASC_DISABLE;
		g_PsuCtrl->Flag.GreedMode = SET;
	}

	if (DebugCheckFunc(DEBUG_3TH_GREEN_MODE, DEBUG_2ND_TX_ENABLE)) 
	{
		fw_dbgf( D_PRO_CK, VT_YELLOW "GreenModeOnOff[%d]\n" VT_END, g_IRoSts->GreenModeOnOff);
	}
	

#ifdef NEVER
	if (g_IRoSts->GreenModeOnOff == ENABLE)
	{
		ExpioBitSet(GREEN_MODE0);		//On
		ExpioBitSet(GREEN_MODE1);		//On
	}
	else							  			
	{
		ExpioBitRst(GREEN_MODE0);		//Off
		ExpioBitRst(GREEN_MODE1);		//Off
	}
#endif /* NEVER */
}
///////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////
#endif


#if 1

///////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////
// MIMO STANDBY MODE , Battery Mode
///////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////


void BattExtModeAttCtrl(INT8U Path, INT8S *FwdOutAttn, INT8U AmpUse1, INT8U AmpUse2, INT8U AttnBpFlag)
{
	if ((AmpUse1 == _USE) || (AmpUse2 == _USE))
	{
		if (AttnBpFlag == TRUE)
		{
			g_SysSts->AmpSts.BattExtAttnBp[Path] = *FwdOutAttn;
		}
		
#ifdef NEVER	//2019-05-26 AMP,Mimo Standby mode
		if(((*FwdOutAttn) + 6) > TPLMaxAttn)		//3dB
		{
			//*FwdOutAttn = TPLMaxAttn;
			g_PauCtrl[Path].Amp_TRxPath.Tx0TplAttn = TPLMaxAttn - g_SysSts->AmpSts.TPLRefAttn[Path] ;
			
			g_SysSts->AmpSts.TPLCheckFalg[Path] = FALSE;
			g_SysSts->AmpSts.PauComCheckCnt[Path] = 0x00;
		}
		else
		{
			//*FwdOutAttn += 6;					//3dB
			g_PauCtrl[Path].Amp_TRxPath.Tx0TplAttn += 6;

			g_SysSts->AmpSts.TPLCheckFalg[Path] = FALSE;
			g_SysSts->AmpSts.PauComCheckCnt[Path] = 0x00;
		}

		g_SysSts->AmpSts.BattExtRefTplAttn[Path] = 6	;//+= 6;
		g_PauCtrl[Path].Amp_TRxPath.Flag.Tx0TplAttn = AmpUseFlagReturnFunc(Path);
#endif /* NEVER */

	g_SysSts->AmpSts.BattExtRefTplAttn[Path] = ATTN_3DB;			//2019-05-26 AMP,Mimo Standby mode
		
	}
}



void BattExtModeAttRecovery(INT8U Path, INT8S *FwdOutAttn, INT8U AmpUse1, INT8U AmpUse2)
{
//	if (Path == PAU_LTE_A_M_INDEX)
//	{
//		USART1Printf("Rec BattExtAttnBp[%d]\n",BattExtAttnBp[Path]);
//	}
	//2019-05-26 AMP,Mimo Standby mode		INT8S AttnVal = 0;

	if ((AmpUse1 == _USE) || (AmpUse2 == _USE))
	{

#ifdef NEVER	//2016-11-11
		if(g_SysSts->AmpSts.BattExtAttnBp[Path] >= TPLMaxAttn)		
		{
			//*FwdOutAttn = TPLMaxAttn;
			g_SysSts->AmpSts.BattExtAttnBp[Path] = TPLMaxAttn;
		}
		else
		{
			//*FwdOutAttn = BattExtAttnBp[Path];	
//2016-11-11			AttnVal = g_SysSts->AmpSts.BattExtAttnBp[Path]  - g_SysSts->AmpSts.TPLRefAttn[Path] ;
			

			if ( AttnVal < 0) AttnVal = 0;
		}
#endif /* NEVER */

#ifdef NEVER	//2019-05-26 AMP,Mimo Standby mode
		switch(Path)
		{
			case PAU_WLTE21_S_INX:
				if (g_IRoSts->AmpStsTx0TplAttn.WLte21_S >= ATTN_3DB ) AttnVal = g_IRoSts->AmpStsTx0TplAttn.WLte21_S - ATTN_3DB;
				else 												  AttnVal = ATTN_0DB;
			break;
			case PAU_2G_LTE08_S_INX:
				if (g_IRoSts->AmpStsTx0TplAttn._2G_Lte08_S >= ATTN_3DB ) AttnVal = g_IRoSts->AmpStsTx0TplAttn._2G_Lte08_S - ATTN_3DB;
				else 												  AttnVal = ATTN_0DB;
			break;
			case PAU_LTE18_S_INX:
				if (g_IRoSts->AmpStsTx0TplAttn.Lte18_S >= ATTN_3DB ) AttnVal = g_IRoSts->AmpStsTx0TplAttn.Lte18_S - ATTN_3DB;
				else 												  AttnVal = ATTN_0DB;
			break;
			case PAU_LTE26_S_INX:
				if (g_IRoSts->AmpStsTx0TplAttn.Lte26_20M_10M_S >= ATTN_3DB ) AttnVal = g_IRoSts->AmpStsTx0TplAttn.Lte26_20M_10M_S - ATTN_3DB;
				else 												  AttnVal = ATTN_0DB;
			break;
			case PAU_WLTE21_M_INX:
				if (g_IRoSts->AmpStsTx0TplAttn.WLte21_M >= ATTN_3DB ) AttnVal = g_IRoSts->AmpStsTx0TplAttn.WLte21_M - ATTN_3DB;
				else 												  AttnVal = ATTN_0DB;
			break;
			case PAU_LTE08_M_INX:
				if (g_IRoSts->AmpStsTx0TplAttn.Lte08_M >= ATTN_3DB ) AttnVal = g_IRoSts->AmpStsTx0TplAttn.Lte08_M - ATTN_3DB;
				else 												  AttnVal = ATTN_0DB;
			break;
			case PAU_LTE18_M_INX:
				if (g_IRoSts->AmpStsTx0TplAttn.Lte18_M >= ATTN_3DB ) AttnVal = g_IRoSts->AmpStsTx0TplAttn.Lte18_M - ATTN_3DB;
				else 												  AttnVal = ATTN_0DB;
			break;
			case PAU_LTE26_M_INX:
				if (g_IRoSts->AmpStsTx0TplAttn.Lte26_20M_10M_M >= ATTN_3DB ) AttnVal = g_IRoSts->AmpStsTx0TplAttn.Lte26_20M_10M_M - ATTN_3DB;
				else 												  AttnVal = ATTN_0DB;
			break;

		}



		g_PauCtrl[Path].Amp_TRxPath.Tx0TplAttn = AttnVal;//BattExtAttnBp[Path]  - TPLRefAttn[Path] ;
		g_PauCtrl[Path].Amp_TRxPath.Flag.Tx0TplAttn = AmpUseFlagReturnFunc(Path);//SET;
#endif /* NEVER */

		//sys_sleep(400);
	
		g_SysSts->AmpSts.BattExtRefTplAttn[Path] = ATTN_0DB;	//2019-05-26 AMP,Mimo Standby mode	0;

	//	if (PauCtrl[Path]->Amp_TRxPath.Tx0TplAttn > 0)  TPL_StartFlag[Path] = TRUE;
	}

}

void BattExtModeAmpCtrl(INT8U Path, INT8U SisoAmpOnOff, INT8U NowMimoAmpOnOff, INT8U *CurrAmpOnOff, INT8U AmpSiSoUse1, INT8U AmpSiSoUse2, 
						INT8U AmpMimoUse1, INT8U AmpMimoUse2, INT8U *OffCause, INT8U SisoAmpOffCheckFlag, INT8U MimoStandbyMode)		//2020-05-08 20pncr			//Amp Off
{

	if (DebugCheckFunc(DEBUG_3TH_BATT_EXTENSION, DEBUG_2ND_TX_ENABLE)) //2020-03-27
		fw_dbgfl( D_ERR, VT_YELLOW "[%s] AmpOnOff[%d,%d], USE[%d,%d,%d,%d], Flag[%d]\n" VT_END, 
							Amp_str(Path), 
							SisoAmpOnOff, NowMimoAmpOnOff,
							AmpSiSoUse1, AmpSiSoUse2,
                            AmpMimoUse1, AmpMimoUse2, SisoAmpOffCheckFlag);


	if ((AmpSiSoUse1 == _UNUSE) && (AmpSiSoUse2 == _UNUSE))	return;

	if (MimoStandbyMode == FALSE)	//Battery Extension Mode
	{
		if (g_SysSts->AmpSts.PauRealAmpOnOff[Path] == ALARM) return;	//2020-06-05 20pncr
	}

	if (SisoAmpOffCheckFlag)
	{
		if (SisoAmpOnOff == DISABLE) return;
	}
	
	if ((AmpMimoUse1 == _USE) || (AmpMimoUse2 == _USE))
	{
		g_SysSts->AmpSts.BattExtAmpOnOffBp[Path] = NowMimoAmpOnOff;

		if (NowMimoAmpOnOff == ENABLE)
		{
			g_PauCtrl[Path].Amp_Ctrl.FwdAmpOnOff = DISABLE;
			g_PauCtrl[Path].Amp_Ctrl.Flag.FwdAmpOnOff = SET;
			//*CurrAmpOnOff = Disable;			//사용자 제어.

			if (DebugCheckFunc(DEBUG_3TH_BATT_EXTENSION, DEBUG_2ND_TX_ENABLE)) 	//2020-03-27
				fw_dbgfl( D_ERR, VT_MAGENTA "[%s] AMP Disable CTRL\n" VT_END, Amp_str(Path));

			if (MimoStandbyMode == TRUE)
				*OffCause = PauMimoStandbyMode;		//2020-05-11 20pncr
			else
				*OffCause = PauSleepMode;			//2020-05-19 20pncr		PauSleepMode;		//Sleep Mode
			
		}
	}
}

void BattExtModeAmpRecovery(INT8U Path, INT8U *CurrAmpOnOff, INT8U AmpSiSoUse1, INT8U AmpSiSoUse2, INT8U AmpMimoUse1, INT8U AmpMimoUse2)	
{
	if ((AmpSiSoUse1 == _UNUSE) && (AmpSiSoUse2 == _UNUSE))	return;
	
	if ((AmpMimoUse1 == _USE) || (AmpMimoUse2 == _USE))
	{
		if (g_SysSts->AmpSts.BattExtAmpOnOffBp[Path] == ENABLE)		//2020-06-05 20pncr Battery/MIMO STD Mode AMP Recovery : When entering mode
		{
			g_PauCtrl[Path].Amp_Ctrl.FwdAmpOnOff = ENABLE;
			g_PauCtrl[Path].Amp_Ctrl.Flag.FwdAmpOnOff = SET;
			//*CurrAmpOnOff = Enable;			//User control

			g_SysSts->AmpSts.BattExtAmpOnOffBp[Path] = DISABLE;
		}
	}
}
#if 1

void BattExtensionMode(INT8U *Step)
{
	//Battery Mode 진입 체크시 DL Switch 상태이면 Mimo Amp 대신 Siso Amp를 Off 한다. 
	//진입 후에는 DL Switch 체크를 안하므로 고려 대상 아님.
	
	INT8U i = 0;

	if (DebugCheckFunc(DEBUG_3TH_BATT_EXTENSION, DEBUG_2ND_TX_ENABLE)) 	//2020-03-27
		fw_dbgfl( D_ERR, VT_GREEN "Step[%d] Mode[%d,%d,%d,%d] AC[%d,%d] BattExtTimeCnt[%d]\n" VT_END, 
							*Step,
							g_SysSts->AmpSts.MimoStandbyModeLte08Step, g_SysSts->AmpSts.MimoStandbyModeLte18Step,
							g_SysSts->AmpSts.MimoStandbyModeLte21Step, g_SysSts->AmpSts.MimoStandbyModeLte26Step,
                            g_SysSts->AmpSts.AcAlarm, g_SysSts->AmpSts.AcAlarmCnt, g_SysSts->AmpSts.BattExtTimeCnt);
	
	switch(*Step)
	{
		case BATT_AC_ALM_CHECK:
		{
			if (( g_SysSts->AmpSts.MimoStandbyModeLte08Step != MIMO_STANDBY_MODE_INIT_CHECK) ||
				( g_SysSts->AmpSts.MimoStandbyModeLte18Step != MIMO_STANDBY_MODE_INIT_CHECK) ||
				( g_SysSts->AmpSts.MimoStandbyModeLte21Step != MIMO_STANDBY_MODE_INIT_CHECK) ||
				( g_SysSts->AmpSts.MimoStandbyModeLte26Step != MIMO_STANDBY_MODE_INIT_CHECK) )
			{
				g_SysSts->AmpSts.AcAlarmCnt = AC_ALARM_TIME_20SEC;//		20Sec			
			}
			else 
			{
				g_SysSts->AmpSts.AcAlarmCnt = AC_ALARM_TIME_30SEC;//		30Sec			
			}
			
			if (g_SysSts->AmpSts.AcAlarm == ALARM)
			{
				//for ( i = 0; i < PAU_MAX; i++)
				//{
				//	BattExtAmpOnOffBp[i] = Disable;
				//}

				g_SysSts->AmpSts.BattExtTimeCnt = 0; //5분 Check Counter 초기화
				*Step = BATT_LTE_MIMO_AMP_OFF;//BATT_PIM_2NDHARMONIC_CHECK;
//2020-05-14 20pncr				g_IRoSts->MimoStandbyModeSts = ENABLE;
			}
			//2013-11-11	}
		}
		break;

		case BATT_LTE_MIMO_AMP_OFF:
		{
			g_SysSts->AmpSts.AcAlarmCnt = 1;		// 바로 체크

			if (g_SysSts->AmpSts.AcAlarm == ALARM) // && (BattExtTimeCnt >= 13))		//13 Sec , Mimo StandbyMode or Pim2nd 체크 종료 대기.
			{
				if ( (g_SysSts->AmpSts.MimoStandbyModeLte08Step == MIMO_STANDBY_MODE_INIT_CHECK) &&
					 (g_SysSts->AmpSts.MimoStandbyModeLte18Step == MIMO_STANDBY_MODE_INIT_CHECK) &&
					 (g_SysSts->AmpSts.MimoStandbyModeLte21Step == MIMO_STANDBY_MODE_INIT_CHECK) &&
					 (g_SysSts->AmpSts.MimoStandbyModeLte26Step == MIMO_STANDBY_MODE_INIT_CHECK))
				{
					*Step = BATT_3RD_5MIN_DELAY_AMP_OFF;
//					*Step = BATT_RECOVERY_CHECK;

					for ( i = 0; i < PAU_MAX; i++)
					{
						g_SysSts->AmpSts.BattExtAmpOnOffBp[i] = DISABLE;
					}

					if (GetiRoRcuType() == __MiBOS_IRO_MIMO)
					{
						//LTE21 Mimo Amp OFF
						if (g_IRoSts->Lte21FwdPathSel == NORMAL)	
						{
							BattExtModeAmpCtrl(PAU_WLTE21_M_INX, g_IRoSts->IRoAlm.FwdAmpOnOff_WLte21_S, g_IRoSts->IRoAlm.FwdAmpOnOff_WLte21_M, 
												NULL, g_IRoSts->WcdmaUse, g_IRoSts->Lte21SisoUse, g_SysSts->WcdmaMimoUse, g_IRoSts->Lte21MimoUse, &g_IRoSts->FwdAmpOffCase_WLte21_M, TRUE, FALSE); //2020-05-11 20pncr
						}
						else	//LTE 21 Siso Amp OFF
						{
							BattExtModeAmpCtrl(PAU_WLTE21_S_INX, g_IRoSts->IRoAlm.FwdAmpOnOff_WLte21_M, g_IRoSts->IRoAlm.FwdAmpOnOff_WLte21_S, 
												NULL, g_IRoSts->WcdmaUse, g_IRoSts->Lte21SisoUse, g_SysSts->WcdmaMimoUse, g_IRoSts->Lte21MimoUse, &g_IRoSts->FwdAmpOffCase_WLte21_S, TRUE, FALSE); //2020-05-11 20pncr);
						}
						//LTE08 Mimo Amp OFF
						if (g_IRoSts->Lte08FwdPathSel == NORMAL)	
						{
							BattExtModeAmpCtrl(PAU_LTE08_M_INX, g_IRoSts->IRoAlm.FwdAmpOnOff_2G_Lte08_S, g_IRoSts->IRoAlm.FwdAmpOnOff_Lte08_M, 
												NULL, g_IRoSts->CdmaUse, g_IRoSts->Lte08SisoUse, g_IRoSts->Lte08MimoUse, g_IRoSts->Lte08MimoUse, &g_IRoSts->FwdAmpOffCase_Lte08_M, TRUE, FALSE); //2020-05-11 20pncr);
						}
						else	//LTE08 Siso Amp OFF
						{
							BattExtModeAmpCtrl(PAU_2G_LTE08_S_INX, g_IRoSts->IRoAlm.FwdAmpOnOff_Lte08_M, g_IRoSts->IRoAlm.FwdAmpOnOff_2G_Lte08_S, 
												NULL, g_IRoSts->CdmaUse, g_IRoSts->Lte08SisoUse, g_IRoSts->Lte08MimoUse, g_IRoSts->Lte08MimoUse, &g_IRoSts->FwdAmpOffCase_2G_Lte08_S, TRUE, FALSE); //2020-05-11 20pncr);
						}
						//LTE18 Mimo Amp OFF
						if (g_IRoSts->Lte18FwdPathSel == NORMAL)	
						{
							BattExtModeAmpCtrl(PAU_LTE18_M_INX, g_IRoSts->IRoAlm.FwdAmpOnOff_Lte18_S, g_IRoSts->IRoAlm.FwdAmpOnOff_Lte18_M, 
												NULL, g_IRoSts->Lte18SisoUse, g_IRoSts->Lte18SisoUse, g_IRoSts->Lte18MimoUse, g_IRoSts->Lte18MimoUse, &g_IRoSts->FwdAmpOffCase_Lte18_M, TRUE, FALSE); //2020-05-11 20pncr);
						}
						else	//LTE18 Siso Amp OFF
						{
							BattExtModeAmpCtrl(PAU_LTE18_S_INX, g_IRoSts->IRoAlm.FwdAmpOnOff_Lte18_M, g_IRoSts->IRoAlm.FwdAmpOnOff_Lte18_S, 
												NULL, g_IRoSts->Lte18SisoUse, g_IRoSts->Lte18SisoUse, g_IRoSts->Lte18MimoUse, g_IRoSts->Lte18MimoUse, &g_IRoSts->FwdAmpOffCase_Lte18_S, TRUE, FALSE); //2020-05-11 20pncr);
						}
						//LTE26 Mimo Amp OFF
						if (g_IRoSts->Lte26FwdPathSel == NORMAL)	
						{
							BattExtModeAmpCtrl(PAU_LTE26_M_INX, g_IRoSts->IRoAlm.FwdAmpOnOff_Lte26_S, g_IRoSts->IRoAlm.FwdAmpOnOff_Lte26_M, 
												NULL, g_IRoSts->Lte26SisoUse, g_IRoSts->Lte26SisoUse, g_IRoSts->Lte26MimoUse, g_IRoSts->Lte26MimoUse, &g_IRoSts->FwdAmpOffCase_Lte26_M, TRUE, FALSE); //2020-05-11 20pncr);
						}
						else	//LTE 26 Siso Amp OFF
						{
							BattExtModeAmpCtrl(PAU_LTE26_S_INX, g_IRoSts->IRoAlm.FwdAmpOnOff_Lte26_M, g_IRoSts->IRoAlm.FwdAmpOnOff_Lte26_S, 
												NULL, g_IRoSts->Lte26SisoUse, g_IRoSts->Lte26SisoUse, g_IRoSts->Lte26MimoUse, g_IRoSts->Lte26MimoUse,&g_IRoSts->FwdAmpOffCase_Lte26_S, TRUE, FALSE); //2020-05-11 20pncr);
						}
					}
					else	//2016-09-09	Siso Type
					{
						//AMP OFF X
					}
		
				
					//전체 출력 3dB 낮춤.
					BattExtModeAttCtrl(PAU_WLTE21_S_INX, 	&g_IRoSts->FwdOutAttn_WLte21_S, 		g_IRoSts->WcdmaUse,   		g_IRoSts->Lte21SisoUse, TRUE);	
					BattExtModeAttCtrl(PAU_2G_LTE08_S_INX, 	&g_IRoSts->FwdOutAttn_2G_Lte08_S, 		g_IRoSts->CdmaUse,   		g_IRoSts->Lte08SisoUse, TRUE);	
					BattExtModeAttCtrl(PAU_LTE18_S_INX, 	&g_IRoSts->FwdOutAttn_Lte18_S, 			g_IRoSts->Lte18SisoUse, 	g_IRoSts->Lte18SisoUse, TRUE);	
					BattExtModeAttCtrl(PAU_LTE26_S_INX, 	&g_IRoSts->FwdOutAttn_Lte26_20M_10M_S, 	g_IRoSts->Lte26SisoUse, 	g_IRoSts->Lte26SisoUse, TRUE);	

					if (GetiRoRcuType() == __MiBOS_IRO_MIMO)
					{
						BattExtModeAttCtrl(PAU_WLTE21_M_INX, 	&g_IRoSts->FwdOutAttn_WLte21_M, 		g_SysSts->WcdmaMimoUse, 	g_IRoSts->Lte21MimoUse, TRUE); 
						BattExtModeAttCtrl(PAU_LTE08_M_INX, 	&g_IRoSts->FwdOutAttn_Lte08_M, 			g_IRoSts->Lte08MimoUse,   	g_IRoSts->Lte08MimoUse, TRUE);	
						BattExtModeAttCtrl(PAU_LTE18_M_INX, 	&g_IRoSts->FwdOutAttn_Lte18_M, 			g_IRoSts->Lte18MimoUse,   	g_IRoSts->Lte18MimoUse, TRUE);	
						BattExtModeAttCtrl(PAU_LTE26_M_INX, 	&g_IRoSts->FwdOutAttn_Lte26_20M_10M_M, 	g_IRoSts->Lte26MimoUse, 	g_IRoSts->Lte26MimoUse, TRUE);	
					}
					
					g_SysSts->AmpSts.BattExtTimeCnt = 0; //5분 Check Counter 초기화
				}

				if (g_SysSts->AmpSts.BattExtTimeCnt > 30)	//Time OUT
				{
					*Step = BATT_AC_ALM_CHECK;
//2020-05-14 20pncr					g_IRoSts->MimoStandbyModeSts = DISABLE;
				}	
				
			}
			else		//아직 미제어 상태.
			{	
				if (g_SysSts->AmpSts.AcAlarm == NORMAL)
				{
					g_SysSts->AmpSts.BattExtTimeCnt = 0; //초기화
					g_SysSts->AmpSts.AcAlarmCnt = AC_ALARM_TIME_30SEC;
					*Step = BATT_AC_ALM_CHECK;
//2020-05-14 20pncr					g_IRoSts->MimoStandbyModeSts = DISABLE;
				}

			}
		}
		break;
#if 1

		case BATT_3RD_5MIN_DELAY_AMP_OFF:
		{ 
			g_SysSts->AmpSts.AcAlarmCnt = 1;	// 바로 복구
			if (g_SysSts->AmpSts.BattExtTimeCnt >= 250)	//   250)	//30)//250)	//4분30초 경과
			{
				if (GetiRoRcuType() == __MiBOS_IRO_MIMO)	
				{
					//LTE18 Siso Amp OFF
					BattExtModeAmpCtrl(PAU_LTE18_S_INX, g_IRoSts->IRoAlm.FwdAmpOnOff_Lte18_M, g_IRoSts->IRoAlm.FwdAmpOnOff_Lte18_S, 
										NULL, g_IRoSts->Lte18SisoUse, g_IRoSts->Lte18SisoUse, g_IRoSts->Lte18MimoUse, g_IRoSts->Lte18MimoUse, &g_IRoSts->FwdAmpOffCase_Lte18_S, FALSE, FALSE); //2020-05-11 20pncr);
					//LTE 26 Siso Amp OFF
					BattExtModeAmpCtrl(PAU_LTE26_S_INX, g_IRoSts->IRoAlm.FwdAmpOnOff_Lte26_M, g_IRoSts->IRoAlm.FwdAmpOnOff_Lte26_S, 
										NULL, g_IRoSts->Lte26SisoUse, g_IRoSts->Lte26SisoUse, g_IRoSts->Lte26MimoUse, g_IRoSts->Lte26MimoUse, &g_IRoSts->FwdAmpOffCase_Lte26_S, FALSE, FALSE); //2020-05-11 20pncr);
				}
				else	//2020-03-27
				{
					//LTE18 Siso Amp OFF
					BattExtModeAmpCtrl(PAU_LTE18_S_INX, g_IRoSts->IRoAlm.FwdAmpOnOff_Lte18_S, g_IRoSts->IRoAlm.FwdAmpOnOff_Lte18_S, 
										NULL, g_IRoSts->Lte18SisoUse, g_IRoSts->Lte18SisoUse, g_IRoSts->Lte18SisoUse, g_IRoSts->Lte18SisoUse, &g_IRoSts->FwdAmpOffCase_Lte18_S, FALSE, FALSE); //2020-05-11 20pncr);
					//LTE 26 Siso Amp OFF
					BattExtModeAmpCtrl(PAU_LTE26_S_INX, g_IRoSts->IRoAlm.FwdAmpOnOff_Lte26_S, g_IRoSts->IRoAlm.FwdAmpOnOff_Lte26_S, 
										NULL, g_IRoSts->Lte26SisoUse, g_IRoSts->Lte26SisoUse, g_IRoSts->Lte26SisoUse, g_IRoSts->Lte26SisoUse, &g_IRoSts->FwdAmpOffCase_Lte26_S, FALSE, FALSE); //2020-05-11 20pncr);
				}
				
				g_SysSts->AmpSts.BattExtTimeCnt = 0;	//5분 Check Counter 초기화
				*Step = BATT_RECOVERY_CHECK;
			} 
			else
			{
				if (g_SysSts->AmpSts.AcAlarm == NORMAL)//if (g_IRoSts->IRoAlm.ACFail == Normal)	//복구
				{
					*Step = BATT_RECOVERY_CHECK;
				}
			}
		}
		break;
#endif

		case BATT_RECOVERY_CHECK:
		{
			g_SysSts->AmpSts.AcAlarmCnt = 1;	// 바로 복구
			if (g_SysSts->AmpSts.AcAlarm == NORMAL)//if (g_IRoSts->IRoAlm.ACFail == Normal)	//복구
			{		

#if 1	//2016-11-11
				//ATT 복구
				BattExtModeAttRecovery(PAU_WLTE21_S_INX, 	&g_IRoSts->FwdOutAttn_WLte21_S, 		g_IRoSts->WcdmaUse,   		g_IRoSts->Lte21SisoUse);	
				BattExtModeAttRecovery(PAU_2G_LTE08_S_INX, 	&g_IRoSts->FwdOutAttn_2G_Lte08_S, 		g_IRoSts->CdmaUse,   		g_IRoSts->Lte08SisoUse);	
				BattExtModeAttRecovery(PAU_LTE18_S_INX, 	&g_IRoSts->FwdOutAttn_Lte18_S, 			g_IRoSts->Lte18SisoUse, 	g_IRoSts->Lte18SisoUse);	
				BattExtModeAttRecovery(PAU_LTE26_S_INX, 	&g_IRoSts->FwdOutAttn_Lte26_20M_10M_S, 	g_IRoSts->Lte26SisoUse, 	g_IRoSts->Lte26SisoUse);	

				if (GetiRoRcuType() == __MiBOS_IRO_MIMO)
				{
					BattExtModeAttRecovery(PAU_WLTE21_M_INX, 	&g_IRoSts->FwdOutAttn_WLte21_M, 		g_SysSts->WcdmaMimoUse, 	g_IRoSts->Lte21MimoUse); 
					BattExtModeAttRecovery(PAU_LTE08_M_INX, 	&g_IRoSts->FwdOutAttn_Lte08_M, 			g_IRoSts->Lte08MimoUse,   	g_IRoSts->Lte08MimoUse);	
					BattExtModeAttRecovery(PAU_LTE18_M_INX, 	&g_IRoSts->FwdOutAttn_Lte18_M, 			g_IRoSts->Lte18MimoUse,   	g_IRoSts->Lte18MimoUse);	
					BattExtModeAttRecovery(PAU_LTE26_M_INX, 	&g_IRoSts->FwdOutAttn_Lte26_20M_10M_M, 	g_IRoSts->Lte26MimoUse, 	g_IRoSts->Lte26MimoUse);	
				}
#endif /* NEVER */
				//sys_sleep(1000);
			
				//LTE21 Mimo Amp 복구
				//if (g_IRoSts->Lte21FwdPathSel == NORMAL)	
				{
					BattExtModeAmpRecovery(PAU_WLTE21_M_INX, NULL, g_IRoSts->WcdmaUse, g_IRoSts->Lte21SisoUse, g_SysSts->WcdmaMimoUse, g_IRoSts->Lte21MimoUse);
				}
				//else	//LTE 21 Siso Amp 복구
				{
					BattExtModeAmpRecovery(PAU_WLTE21_S_INX, NULL, g_IRoSts->WcdmaUse, g_IRoSts->Lte21SisoUse, g_SysSts->WcdmaMimoUse, g_IRoSts->Lte21MimoUse);
				}
				//LTE08 Mimo Amp 복구
				//if (g_IRoSts->Lte08FwdPathSel == NORMAL)	
				{
					BattExtModeAmpRecovery(PAU_LTE08_M_INX, NULL, g_IRoSts->CdmaUse, g_IRoSts->Lte08SisoUse, g_IRoSts->Lte08MimoUse, g_IRoSts->Lte08MimoUse);
				}
				//else	//LTE08 Siso Amp 복구
				{
					BattExtModeAmpRecovery(PAU_2G_LTE08_S_INX, NULL, g_IRoSts->CdmaUse, g_IRoSts->Lte08SisoUse, g_IRoSts->Lte08MimoUse, g_IRoSts->Lte08MimoUse);
				}
				//LTE18 Mimo Amp 복구
				//if (g_IRoSts->Lte18FwdPathSel == NORMAL)	
				{
					BattExtModeAmpRecovery(PAU_LTE18_M_INX, NULL, g_IRoSts->Lte18SisoUse, g_IRoSts->Lte18SisoUse, g_IRoSts->Lte18MimoUse, g_IRoSts->Lte18MimoUse);
				}
				//else	//LTE18 Siso Amp 복구
				{
					BattExtModeAmpRecovery(PAU_LTE18_S_INX, NULL, g_IRoSts->Lte18SisoUse, g_IRoSts->Lte18SisoUse, g_IRoSts->Lte18MimoUse, g_IRoSts->Lte18MimoUse);
				}
				//LTE26 Mimo Amp 복구
				//if (g_IRoSts->Lte26FwdPathSel == NORMAL)	
				{
					BattExtModeAmpRecovery(PAU_LTE26_M_INX, NULL, g_IRoSts->Lte26SisoUse, g_IRoSts->Lte26SisoUse, g_IRoSts->Lte26MimoUse, g_IRoSts->Lte26MimoUse);
				}
				//else	//LTE 26 Siso Amp 복구
				{
					BattExtModeAmpRecovery(PAU_LTE26_S_INX, NULL, g_IRoSts->Lte26SisoUse, g_IRoSts->Lte26SisoUse, g_IRoSts->Lte26MimoUse, g_IRoSts->Lte26MimoUse);
				}

				
#ifdef NEVER	//2016-11-11
				//ATT 복구
				BattExtModeAttRecovery(PAU_WLTE21_S_INX, 	&g_IRoSts->FwdOutAttn_WLte21_S, 		g_IRoSts->WcdmaUse,   		g_IRoSts->Lte21SisoUse);	
				BattExtModeAttRecovery(PAU_2G_LTE08_S_INX, 	&g_IRoSts->FwdOutAttn_2G_Lte08_S, 		g_IRoSts->CdmaUse,   		g_IRoSts->Lte08SisoUse);	
				BattExtModeAttRecovery(PAU_LTE18_S_INX, 	&g_IRoSts->FwdOutAttn_Lte18_S, 			g_IRoSts->Lte18SisoUse, 	g_IRoSts->Lte18SisoUse);	
				BattExtModeAttRecovery(PAU_LTE26_S_INX, 	&g_IRoSts->FwdOutAttn_Lte26_20M_10M_S, 	g_IRoSts->Lte26SisoUse, 	g_IRoSts->Lte26SisoUse);	

				if (GetiRoRcuType() == __MiBOS_IRO_MIMO)
				{
					BattExtModeAttRecovery(PAU_WLTE21_M_INX, 	&g_IRoSts->FwdOutAttn_WLte21_M, 		g_SysSts->WcdmaMimoUse, 	g_IRoSts->Lte21MimoUse); 
					BattExtModeAttRecovery(PAU_LTE08_M_INX, 	&g_IRoSts->FwdOutAttn_Lte08_M, 			g_IRoSts->Lte08MimoUse,   	g_IRoSts->Lte08MimoUse);	
					BattExtModeAttRecovery(PAU_LTE18_M_INX, 	&g_IRoSts->FwdOutAttn_Lte18_M, 			g_IRoSts->Lte18MimoUse,   	g_IRoSts->Lte18MimoUse);	
					BattExtModeAttRecovery(PAU_LTE26_M_INX, 	&g_IRoSts->FwdOutAttn_Lte26_20M_10M_M, 	g_IRoSts->Lte26MimoUse, 	g_IRoSts->Lte26MimoUse);	
				}
#endif /* NEVER */
				*Step = BATT_RECOVERY_WAIT_CHECK;

				g_SysSts->AmpSts.BattExtTimeCnt = 0; //초기화
#if 0
				OSTimeDly(10000);
	
				g_SysSts->AmpSts.AcAlarmCnt = AC_ALARM_TIME_30SEC;
				*Step = BATT_RECOVERY_WAIT_CHECK;	//BATT_AC_ALM_CHECK;
				g_IRoSts->MimoStandbyModeSts = DISABLE;
#endif
			}

			// AC 복구가 안되면 장비는 배터리 방전 후 OFF 될것임.
		}
		break;	

		case BATT_RECOVERY_WAIT_CHECK:
		{
			if (g_SysSts->AmpSts.BattExtTimeCnt > 10)
			{
				g_SysSts->AmpSts.BattExtTimeCnt = 0;
				g_SysSts->AmpSts.AcAlarmCnt = AC_ALARM_TIME_30SEC;
				*Step = BATT_AC_ALM_CHECK;
//2020-05-14 20pncr				g_IRoSts->MimoStandbyModeSts = DISABLE;
			}
		}
		break;

	}
}
#endif /* NEVER */

void MimoStandbyMode(INT8U Path, INT8U *Step)
{
	INT32U StartTimeInforCnt = 0;
	INT32U EndTimeInforCnt = 0;
	INT16U *MimoStandbyModeTimeCnt = 0;	//2020-05-06 20pncr		INT8U *MimoStandbyModeTimeCnt = 0;
	INT8U PauSisoIndex = 0, PauMimoIndex = Path;
	INT8U FwdMimoAmpOnOff = 0;
	INT8U FwdSisoAmpOnOff = 0;
	INT8U FwdSisoLowerAlarm = 0;			
	INT8U FwdSisoVswrAlarm = 0;				
	INT8U FwdSisoDeviceFailAlarm = 0;		
	INT8U FwdSisoUpperAlarm = 0;			
	INT8U AmpSisoUse1 = 0, AmpSisoUse2 = 0;
	INT8U AmpMimoUse1 = 0, AmpMimoUse2 = 0;
	INT8U *OffCause = NULL;
	INT8U FwdSisoRealAmpOnOff = 0;				//2020-06-05 20pncr
	INT8U FwdMimoRealAmpOnOff = 0;				//2017-03-28 MimoStandby
	INT16U *MimoStandbyModeAmpOnCnt = NULL;		///2020-05-06 20pncr		INT8U *MimoStandbyModeAmpOnCnt = NULL;		//2017-03-28 MimoStandby
//	INT8U i = 0;	
	INT8U MainAtt = 0;	//2019-05-26 AMP,Mimo Standby mode
//	INT8U EnterFlag = 0;	//2020-04-16 20pncr
	INT16U EnterContinueTime = WORD(g_IRoSts->MimoStandbyEnterContinueTime[0], g_IRoSts->MimoStandbyEnterContinueTime[1]);	//2020-04-16 20pncr	
	INT16U ExitContinueTime = WORD(g_IRoSts->MimoStandbyExitContinueTime[0], g_IRoSts->MimoStandbyExitContinueTime[1]);		//2020-04-16 20pncr
	INT8U ModeOff = DISABLE;		//2020-06-05 20pncr
	INT8U RunTime = DISABLE;		//2020-06-05 20pncr

	//AMP 초기 제어 후
	if (GetiRoRcuType() == __MiBOS_IRO_MIMO)
	{
		if ( (g_AmpPtr[PAU_WLTE21_S_INX].InitSetCnt < 10)   || (g_AmpPtr[PAU_WLTE21_M_INX].InitSetCnt < 10) ||			//10Sec
			 (g_AmpPtr[PAU_2G_LTE08_S_INX].InitSetCnt < 10) || (g_AmpPtr[PAU_LTE08_M_INX].InitSetCnt < 10)  ||
			 (g_AmpPtr[PAU_LTE18_S_INX].InitSetCnt < 10)    || (g_AmpPtr[PAU_LTE18_M_INX].InitSetCnt < 10)  ||
			 (g_AmpPtr[PAU_LTE26_S_INX].InitSetCnt < 10)    || (g_AmpPtr[PAU_LTE26_M_INX].InitSetCnt < 10)  )
		{
			return;
		}
	}
	else	//Siso
	{
		if ( (g_AmpPtr[PAU_WLTE21_S_INX].InitSetCnt < 10)   ||			//10Sec
			 (g_AmpPtr[PAU_2G_LTE08_S_INX].InitSetCnt < 10) ||
			 (g_AmpPtr[PAU_LTE18_S_INX].InitSetCnt < 10)    ||
			 (g_AmpPtr[PAU_LTE26_S_INX].InitSetCnt < 10)    )
		{
			return;
		}
	}



//					OSTimeDly(10000);
	if ( (g_SysSts->AmpSts.MimoStandbyModeEndFlag[Path] == TRUE) &&
		 ( getcalctimer(g_SysSts->TimerSts.TimerMimoStandByMode[Path]) >= (Time1Sec*10L)) )
	{
		if (DebugCheckFunc(DEBUG_3TH_MIMO_STANDBY_MODE, DEBUG_2ND_TX_ENABLE)) 
		{
			fw_dbgf(D_COM_CK, VT_BLUE "MimoStandbyModeEndFlag[%d]\n" VT_END , g_SysSts->AmpSts.MimoStandbyModeEndFlag[Path]);	
		}

		if (Path == PAU_WLTE21_M_INX)
		{
			g_SysSts->AmpSts.MimoStandbyModeTimeCnt_Lte21 = 0;
			g_SysSts->AmpSts.MimoStandbyModeLte21Step = MIMO_STANDBY_MODE_INIT_CHECK;
		}
		else if (Path == PAU_LTE08_M_INX)
		{
			g_SysSts->AmpSts.MimoStandbyModeTimeCnt_Lte08 = 0;
			g_SysSts->AmpSts.MimoStandbyModeLte08Step = MIMO_STANDBY_MODE_INIT_CHECK;
		}
		else if (Path == PAU_LTE18_M_INX)
		{
			g_SysSts->AmpSts.MimoStandbyModeTimeCnt_Lte18 = 0;
			g_SysSts->AmpSts.MimoStandbyModeLte18Step = MIMO_STANDBY_MODE_INIT_CHECK;
		}
		else
		{
			g_SysSts->AmpSts.MimoStandbyModeTimeCnt_Lte26 = 0;
			g_SysSts->AmpSts.MimoStandbyModeLte26Step = MIMO_STANDBY_MODE_INIT_CHECK;	
		}
	
		g_SysSts->AmpSts.MimoStandbyModeEndFlag[Path] = FALSE;
	}
	//g_SysSts->TimerSts.TimerMimoStandByMode = get_tickcount();
	

	if ( getcalctimer(TimerMimoStandbyMode[Path]) >= Time1Sec)		//2016-06-20
	{
		TimerMimoStandbyMode[Path] = get_tickcount();	 
	}
	else return;


	if (DebugCheckFunc(DEBUG_3TH_MIMO_STANDBY_MODE, DEBUG_2ND_TX_ENABLE)) 
	{
		fw_dbgf(D_COM_CK, VT_BLUE "BroadcastTimeRecvFlag[%d]\n" VT_END , g_SysSts->BroadSts.BroadcastTimeRecvFlag);	
	}

	if (g_SysSts->BroadSts.BroadcastTimeRecvFlag != TRUE)	return;		// 한번이라도 시간 정보 받아야함.
	if (g_SysSts->BroadSts.ValidBroadcastTimeRecvFlag != TRUE)	return;		// 한번이라도 시간 정보 받아야함.
	

	switch(Path)
	{
		case PAU_WLTE21_M_INX:
			MimoStandbyModeTimeCnt 	= &g_SysSts->AmpSts.MimoStandbyModeTimeCnt_Lte21;
			PauSisoIndex 			= PAU_WLTE21_S_INX;
			FwdSisoAmpOnOff			= g_IRoSts->IRoAlm.FwdAmpOnOff_WLte21_S;
			FwdMimoAmpOnOff 		= g_IRoSts->IRoAlm.FwdAmpOnOff_WLte21_M;
			AmpSisoUse1 			= g_IRoSts->WcdmaUse;
			AmpSisoUse2				= g_IRoSts->Lte21SisoUse;
			AmpMimoUse1 			= g_SysSts->WcdmaMimoUse;
			AmpMimoUse2				= g_IRoSts->Lte21MimoUse;
			OffCause				= &g_IRoSts->FwdAmpOffCase_WLte21_M;

			FwdSisoLowerAlarm		= g_IRoSts->IRoAlm.FwdOutLowerLmt_WLte21_S;			
			FwdSisoVswrAlarm		= g_IRoSts->IRoAlm.FwdAmpVSWRFail_WLte21_S;			
			FwdSisoDeviceFailAlarm	= g_IRoSts->IRoAlm.FwdAmpDeviceFail_WLte21_S;		
			FwdSisoUpperAlarm		= g_IRoSts->IRoAlm.FwdOutUpperLmt_WLte21_S;			

			FwdSisoRealAmpOnOff 	= g_SysSts->AmpSts.PauRealAmpOnOff[PAU_WLTE21_S_INX];		//2020-06-05 20pncr
			FwdMimoRealAmpOnOff 	= g_SysSts->AmpSts.PauRealAmpOnOff[PAU_WLTE21_M_INX];		//2017-03-28 MimoStandby
			MimoStandbyModeAmpOnCnt = &g_SysSts->AmpSts.MimoStandbyModeAmpOnCnt_Lte21;			//2017-03-28 MimoStandby
		break;

		case PAU_LTE08_M_INX:
			MimoStandbyModeTimeCnt 	= &g_SysSts->AmpSts.MimoStandbyModeTimeCnt_Lte08;
			PauSisoIndex 			= PAU_2G_LTE08_S_INX;
			FwdSisoAmpOnOff			= g_IRoSts->IRoAlm.FwdAmpOnOff_2G_Lte08_S;
			FwdMimoAmpOnOff 		= g_IRoSts->IRoAlm.FwdAmpOnOff_Lte08_M;
			AmpSisoUse1 			= g_IRoSts->CdmaUse;
			AmpSisoUse2				= g_IRoSts->Lte08SisoUse;
			AmpMimoUse1 			= g_IRoSts->Lte08MimoUse;
			AmpMimoUse2				= g_IRoSts->Lte08MimoUse;
			OffCause				= &g_IRoSts->FwdAmpOffCase_Lte08_M;

			FwdSisoLowerAlarm		= g_IRoSts->IRoAlm.FwdOutLowerLmt_2G_Lte08_S;			
			FwdSisoVswrAlarm		= g_IRoSts->IRoAlm.FwdAmpVSWRFail_2G_Lte08_S;			
			FwdSisoDeviceFailAlarm	= g_IRoSts->IRoAlm.FwdAmpDeviceFail_2G_Lte08_S;		
			FwdSisoUpperAlarm		= g_IRoSts->IRoAlm.FwdOutUpperLmt_2G_Lte08_S;	

			FwdSisoRealAmpOnOff 	= g_SysSts->AmpSts.PauRealAmpOnOff[PAU_2G_LTE08_S_INX];		//2020-06-05 20pncr
			FwdMimoRealAmpOnOff 	= g_SysSts->AmpSts.PauRealAmpOnOff[PAU_LTE08_M_INX];		//2017-03-28 MimoStandby
			MimoStandbyModeAmpOnCnt = &g_SysSts->AmpSts.MimoStandbyModeAmpOnCnt_Lte08;			//2017-03-28 MimoStandby
		break;	
		case PAU_LTE18_M_INX:
			MimoStandbyModeTimeCnt 	= &g_SysSts->AmpSts.MimoStandbyModeTimeCnt_Lte18;
			PauSisoIndex 			= PAU_LTE18_S_INX;
			FwdSisoAmpOnOff			= g_IRoSts->IRoAlm.FwdAmpOnOff_Lte18_S;
			FwdMimoAmpOnOff 		= g_IRoSts->IRoAlm.FwdAmpOnOff_Lte18_M;
			AmpSisoUse1 			= g_IRoSts->Lte18SisoUse;
			AmpSisoUse2				= g_IRoSts->Lte18SisoUse;
			AmpMimoUse1 			= g_IRoSts->Lte18MimoUse;
			AmpMimoUse2				= g_IRoSts->Lte18MimoUse;
			OffCause				= &g_IRoSts->FwdAmpOffCase_Lte18_M;

			FwdSisoLowerAlarm		= g_IRoSts->IRoAlm.FwdOutLowerLmt_Lte18_S;			
			FwdSisoVswrAlarm		= g_IRoSts->IRoAlm.FwdAmpVSWRFail_Lte18_S;			
			FwdSisoDeviceFailAlarm	= g_IRoSts->IRoAlm.FwdAmpDeviceFail_Lte18_S;		
			FwdSisoUpperAlarm		= g_IRoSts->IRoAlm.FwdOutUpperLmt_Lte18_S;	

			FwdSisoRealAmpOnOff 	= g_SysSts->AmpSts.PauRealAmpOnOff[PAU_LTE18_S_INX];		//2020-06-05 20pncr
			FwdMimoRealAmpOnOff 	= g_SysSts->AmpSts.PauRealAmpOnOff[PAU_LTE18_M_INX];		//2017-03-28 MimoStandby
			MimoStandbyModeAmpOnCnt = &g_SysSts->AmpSts.MimoStandbyModeAmpOnCnt_Lte18;			//2017-03-28 MimoStandby
		break;		
		case PAU_LTE26_M_INX:
			MimoStandbyModeTimeCnt 	= &g_SysSts->AmpSts.MimoStandbyModeTimeCnt_Lte26;
			PauSisoIndex 			= PAU_LTE26_S_INX;
			FwdSisoAmpOnOff			= g_IRoSts->IRoAlm.FwdAmpOnOff_Lte26_S;
			FwdMimoAmpOnOff 		= g_IRoSts->IRoAlm.FwdAmpOnOff_Lte26_M;
			AmpSisoUse1 			= g_IRoSts->Lte26SisoUse;
			AmpSisoUse2				= g_IRoSts->Lte26SisoUse;
			AmpMimoUse1 			= g_IRoSts->Lte26MimoUse;
			AmpMimoUse2				= g_IRoSts->Lte26MimoUse;
			OffCause				= &g_IRoSts->FwdAmpOffCase_Lte26_M;

			FwdSisoLowerAlarm		= g_IRoSts->IRoAlm.FwdOutLowerLmt_Lte26_20M_10M_S;			
			FwdSisoVswrAlarm		= g_IRoSts->IRoAlm.FwdAmpVSWRFail_Lte26_S;			
			FwdSisoDeviceFailAlarm	= g_IRoSts->IRoAlm.FwdAmpDeviceFail_Lte26_S;		
			FwdSisoUpperAlarm		= g_IRoSts->IRoAlm.FwdOutUpperLmt_Lte26_20M_10M_S;			

			FwdSisoRealAmpOnOff 	= g_SysSts->AmpSts.PauRealAmpOnOff[PAU_LTE26_S_INX];		//2020-06-05 20pncr
			FwdMimoRealAmpOnOff 	= g_SysSts->AmpSts.PauRealAmpOnOff[PAU_LTE26_M_INX];		//2017-03-28 MimoStandby
			MimoStandbyModeAmpOnCnt = &g_SysSts->AmpSts.MimoStandbyModeAmpOnCnt_Lte26;			//2017-03-28 MimoStandby
		break;
	
		default:
			if (DebugCheckFunc(DEBUG_3TH_AMP_ETC, DEBUG_2ND_TX_ENABLE)) fw_dbgf( D_PRO_CK, VT_RED "Path [%d] Error\n" VT_END, Path);	
		break;
	}
	
	if (g_IRoSts->MimoStandbyModeOnOff == ENABLE)
	{
#if 0	//2020-04-16 20pncr


		if (*Step == MIMO_STANDBY_MODE_INIT_CHECK) EnterFlag = TRUE;		//Enter Power
		else									   EnterFlag = FALSE;		//Exit Power


		g_SysSts->AmpSts.AsmSchModeAvgPwr[PAU_WLTE21_S_INX]
			= AsmSchEnterPwrAvgFunc(PAU_WLTE21_S_INX, &g_IRoSts->FwdCalPwr_Lte21_S, &g_SysSts->AmpSts.AsmSchModePwrAvg[PAU_WLTE21_S_INX][0], &g_SysSts->AmpSts.AsmSchModePwrAvgVal[PAU_WLTE21_S_INX], EnterFlag);
											   

		g_SysSts->AmpSts.AsmSchModeAvgPwr[PAU_LTE26_S_INX]
			= AsmSchEnterPwrAvgFunc(PAU_LTE26_S_INX, &g_IRoSts->FwdPwr_Lte26_20M_10M_S, &g_SysSts->AmpSts.AsmSchModePwrAvg[PAU_LTE26_S_INX][0], &g_SysSts->AmpSts.AsmSchModePwrAvgVal[PAU_LTE26_S_INX], EnterFlag);
											   
		
		g_SysSts->AmpSts.AsmSchModeAvgPwr[PAU_2G_LTE08_S_INX]
			= AsmSchEnterPwrAvgFunc(PAU_2G_LTE08_S_INX, &g_IRoSts->FwdCalPwr_Lte08_S, &g_SysSts->AmpSts.AsmSchModePwrAvg[PAU_2G_LTE08_S_INX][0], &g_SysSts->AmpSts.AsmSchModePwrAvgVal[PAU_2G_LTE08_S_INX], EnterFlag);
											   
		
		g_SysSts->AmpSts.AsmSchModeAvgPwr[PAU_LTE18_S_INX]
			= AsmSchEnterPwrAvgFunc(PAU_LTE18_S_INX, &g_IRoSts->FwdPwr_Lte18_S, &g_SysSts->AmpSts.AsmSchModePwrAvg[PAU_LTE18_S_INX][0], &g_SysSts->AmpSts.AsmSchModePwrAvgVal[PAU_LTE18_S_INX], EnterFlag);

		if (GetiRoRcuType() == __MiBOS_IRO_MIMO)
		{
			g_SysSts->AmpSts.AsmSchModeAvgPwr[PAU_WLTE21_M_INX]
				= AsmSchEnterPwrAvgFunc(PAU_WLTE21_M_INX, &g_IRoSts->FwdCalPwr_Lte21_M, &g_SysSts->AmpSts.AsmSchModePwrAvg[PAU_WLTE21_M_INX][0], &g_SysSts->AmpSts.AsmSchModePwrAvgVal[PAU_WLTE21_M_INX], EnterFlag);
												   

			g_SysSts->AmpSts.AsmSchModeAvgPwr[PAU_LTE26_M_INX]
				= AsmSchEnterPwrAvgFunc(PAU_LTE26_M_INX, &g_IRoSts->FwdPwr_Lte26_20M_10M_M, &g_SysSts->AmpSts.AsmSchModePwrAvg[PAU_LTE26_M_INX][0], &g_SysSts->AmpSts.AsmSchModePwrAvgVal[PAU_LTE26_M_INX], EnterFlag);
												   
			
			g_SysSts->AmpSts.AsmSchModeAvgPwr[PAU_LTE08_M_INX]
				= AsmSchEnterPwrAvgFunc(PAU_LTE08_M_INX, &g_IRoSts->FwdPwr_Lte08_M, &g_SysSts->AmpSts.AsmSchModePwrAvg[PAU_LTE08_M_INX][0], &g_SysSts->AmpSts.AsmSchModePwrAvgVal[PAU_LTE08_M_INX], EnterFlag);
												   
			
			g_SysSts->AmpSts.AsmSchModeAvgPwr[PAU_LTE18_M_INX]
				= AsmSchEnterPwrAvgFunc(PAU_LTE18_M_INX, &g_IRoSts->FwdPwr_Lte18_M, &g_SysSts->AmpSts.AsmSchModePwrAvg[PAU_LTE18_M_INX][0],  &g_SysSts->AmpSts.AsmSchModePwrAvgVal[PAU_LTE18_M_INX], EnterFlag);
		}

#endif /* NEVER */
		if (DebugCheckFunc(DEBUG_3TH_MIMO_STANDBY_MODE, DEBUG_2ND_TX_ENABLE))	//2020-04-16 20pncr
		{
			fw_dbgfl( D_COM_CK, VT_MAGENTA "MimoStandbyModeTplAttn[%d,%d,%d,%d,%d,%d,%d,%d] Continue Cnt[%d]	\n" VT_END, 
									g_SysSts->AmpSts.MimoStandbyModeTplAttn[PAU_WLTE21_S_INX], g_SysSts->AmpSts.MimoStandbyModeTplAttn[PAU_2G_LTE08_S_INX], 
									g_SysSts->AmpSts.MimoStandbyModeTplAttn[PAU_LTE18_S_INX],  g_SysSts->AmpSts.MimoStandbyModeTplAttn[PAU_LTE26_S_INX], 
									g_SysSts->AmpSts.MimoStandbyModeTplAttn[PAU_WLTE21_M_INX], g_SysSts->AmpSts.MimoStandbyModeTplAttn[PAU_LTE08_M_INX], 
									g_SysSts->AmpSts.MimoStandbyModeTplAttn[PAU_LTE18_M_INX],  g_SysSts->AmpSts.MimoStandbyModeTplAttn[PAU_LTE26_M_INX], *MimoStandbyModeTimeCnt);
		}

		if (g_SysSts->AmpSts.currMimoStandbyModeOnOff != g_IRoSts->MimoStandbyModeOnOff)
		{
			g_SysSts->AmpSts.currMimoStandbyModeOnOff = g_IRoSts->MimoStandbyModeOnOff;
		}

#if 1	//2019-05-26 AMP,Mimo Standby mode
		StartTimeInforCnt  = g_IRoSts->MimoStandbyModeStartTime[0] * 3600L; //시
		StartTimeInforCnt += g_IRoSts->MimoStandbyModeStartTime[1] * 60L;	//분

		EndTimeInforCnt  = g_IRoSts->MimoStandbyModeEndTime[0] * 3600L;	//시
		EndTimeInforCnt += g_IRoSts->MimoStandbyModeEndTime[1] * 60L; 	//분
#endif /* NEVER */
			
#ifdef NEVER	//2019-05-26 AMP,Mimo Standby mode
		StartTimeInforCnt  = g_IRoSts->GreenModeStartTime[0] * 3600L; //시
		StartTimeInforCnt += g_IRoSts->GreenModeStartTime[1] * 60L;	//분

		EndTimeInforCnt  = g_IRoSts->GreenModeStopTime[0] * 3600L;	//시
		EndTimeInforCnt += g_IRoSts->GreenModeStopTime[1] * 60L; 	//분
#endif /* NEVER */

		if (StartTimeInforCnt < EndTimeInforCnt)
		{
			if ((StartTimeInforCnt <= g_SysSts->TimeInforCnt) &&
				(EndTimeInforCnt   >  g_SysSts->TimeInforCnt))
			{
				g_SysSts->AmpSts.SleepModeCheck = ENABLE;
			}
			else	//SLEEP MODE OFF
			{
				g_SysSts->AmpSts.SleepModeCheck = DISABLE;	
			}
		}
		else if (StartTimeInforCnt > EndTimeInforCnt)
		{
			if ((StartTimeInforCnt <= g_SysSts->TimeInforCnt) ||
				(EndTimeInforCnt   >  g_SysSts->TimeInforCnt))
			{
				g_SysSts->AmpSts.SleepModeCheck = ENABLE;
			}
			else	//SLEEP MODE OFF
			{
				g_SysSts->AmpSts.SleepModeCheck = DISABLE;	
			}
		}
		
		else		//SLEEP MODE OFF	// 시작 시 분과 정지 시분이 같을 경우. 
		{
			g_SysSts->AmpSts.SleepModeCheck = DISABLE;
		}

		//2020-06-05 20pncr AMP Standby Mode Time Check

#if 1	//2020-06-05 20pncr
		if (g_IRoSts->AmpStandbyModeOnOff == ENABLE)		
		{
			ModeOff = ENABLE;
			RunTime = AmpStandbyModeTimeCheck();
		}
		else if (g_IRoSts->AsmMultiSch.ModeOnOff == ENABLE) 		
		{
			ModeOff = ENABLE;
			RunTime = AsmSchRunTimeCheck();
		}
		else
		{
			ModeOff = DISABLE;
			RunTime = DISABLE;
		}
#endif /* NEVER */

		if ( (ModeOff == ENABLE) && (RunTime == ENABLE) && (g_SysSts->AmpSts.AmpStandbyModeOneTimeEnterFlag == TRUE) )
			g_SysSts->AmpSts.SleepModeCheck = DISABLE;	



		if (*Step == MIMO_STANDBY_MODE_ON_LEVEL_CHECK)		// Sleep Mode 시간 종료.  -> 종료 후 다시 체크시 종료 10초 체크 후 mode 진입 오류 수정.
		{
			if (g_SysSts->AmpSts.SleepModeCheck == DISABLE)
			{
				*Step = MIMO_STANDBY_MODE_RECOVERY;
			}
		}

//2019-10-22 AMP,Mimo Standby mode			if (g_SysSts->AmpSts.BattExtModeStep == BATT_AC_ALM_CHECK)
//2019-10-22 AMP,Mimo Standby mode			{
//2019-10-22 AMP,Mimo Standby mode				if (g_SysSts->AmpSts.SleepModeCheck == ENABLE) 	g_IRoSts->MimoStandbyModeSts = ENABLE;
//2019-10-22 AMP,Mimo Standby mode				else 											g_IRoSts->MimoStandbyModeSts = DISABLE;
			//2019-10-22 AMP,Mimo Standby mode	
#ifdef NEVER
			if (g_SysSts->AmpSts.SleepModeCheck == ENABLE) 	
			{
				// x
			}
			else 
			{
				g_IRoSts->MimoStandbyModeSts = DISABLE;
			}
#endif /* NEVER */
//2019-10-22 AMP,Mimo Standby mode			}

		if (DebugCheckFunc(DEBUG_3TH_MIMO_STANDBY_MODE, DEBUG_2ND_TX_ENABLE)) 
		{
			fw_dbgf(D_COM_CK, VT_BLUE "[%s] BattExtModeStep[%d], AmdStandbyModeStep[%d], MimoStandbyModeTimeCnt[%d], SleepModeCheck[%d], MimoStandbyModeSts[%d], RealAmpSts[%d,%d], Step[%d]\n" VT_END 
						,Amp_str(Path), g_SysSts->AmpSts.BattExtModeStep, g_SysSts->AmpSts.AmdStandbyModeStep, *MimoStandbyModeTimeCnt, g_SysSts->AmpSts.SleepModeCheck, g_IRoSts->MimoStandbyModeSts, FwdSisoRealAmpOnOff, FwdMimoRealAmpOnOff, *Step);	
			fw_dbgf(D_COM_CK, VT_YELLOW "ModeOff[%d], RunTime[%d], AmpStandbyModeOneTimeEnterFlag[%d]\n" VT_END 
						,ModeOff, RunTime, g_SysSts->AmpSts.AmpStandbyModeOneTimeEnterFlag);	
		}

		switch(*Step)
		{
			case MIMO_STANDBY_MODE_INIT_CHECK:
			{
				if ((g_SysSts->AmpSts.BattExtModeStep != BATT_AC_ALM_CHECK) || (g_SysSts->AmpSts.AmdStandbyModeStep != AMP_STANDBY_MODE_INIT_CHECK) )	//2020-06-05 20pncr			|| (g_SysSts->AmpSts.AsmSchModeStep != ASM_SCH_MODE_INIT_CHECK) )		//2020-04-16 20pncr
				{
					*MimoStandbyModeTimeCnt = 0;
				}
				else
				{
					//if (MimoStandbymodeAmpPowerCheck(PauSisoIndex, DISABLE))// && MimoStandbymodeAmpPowerCheck(PauMimoIndex, DISABLE)) 		//Siso, Mimo Level이 정격 -10dB이하로 낮아진 경우
					if ( (MimoStandbymodeAmpPowerCheck(PauSisoIndex, DISABLE)) && (g_SysSts->AmpSts.SleepModeCheck == ENABLE) &&
					     ((FwdSisoAmpOnOff == ENABLE) && (FwdMimoAmpOnOff == ENABLE) && (FwdSisoLowerAlarm == NORMAL) && 
					      (FwdSisoVswrAlarm == NORMAL) && (FwdSisoDeviceFailAlarm == NORMAL) && (FwdSisoUpperAlarm == NORMAL) ) && (FwdMimoRealAmpOnOff == ENABLE))	//2020-06-05 20pncr	(FwdSisoRealAmpOnOff == ENABLE))	//2020-06-05 20pncr	//2016-08-08 check?		&& (g_AddOnRoSts->FAAlocation_3G == FA3G_LOC_4FA_SISO) )) 
					{
						if ( ++(*MimoStandbyModeTimeCnt) >= EnterContinueTime)	//2020-05-06 20pncr	if (*MimoStandbyModeTimeCnt >= EnterContinueTime)	//2020-04-16 20pncr		5)		//2019-10-11 AMP,Mimo Standby mode	
						{
							*MimoStandbyModeTimeCnt = 0;
							sys_sleep(1);
							*MimoStandbyModeTimeCnt = 0;
							g_SysSts->AmpSts.MimoStandbyModeEmergencyClearTplAtt[Path] = ATTN_0DB;	//2019-05-26 AMP,Mimo Standby mode	
							*Step = MIMO_STANDBY_MODE_TPL_ATT_INC_CTRL;	//2019-05-26 AMP,Mimo Standby mode	MIMO_STANDBY_MODE_AMP_OFF;
							*MimoStandbyModeAmpOnCnt = 0;	//2017-03-28 MimoStandby
							//2013-07-25 10초유지로 변경//20초 유지시 AMP OFF
						}
					}
					else
					{
						*MimoStandbyModeTimeCnt = 0;	//2019-10-11 AMP,Mimo Standby mode	
					}					
				}
				//2020-06-02 20pncr
					 if (g_SysSts->AmpSts.MimoStandbyModeTplAttn[Path] >= ATTN_1DB) g_SysSts->AmpSts.MimoStandbyModeTplAttn[Path] -= ATTN_1DB;
				else if (g_SysSts->AmpSts.MimoStandbyModeTplAttn[Path] >  ATTN_0DB) g_SysSts->AmpSts.MimoStandbyModeTplAttn[Path]--;		//0.5
				
			}
			break;

#if 1	//2019-05-26 AMP,Mimo Standby mode
			case MIMO_STANDBY_MODE_TPL_ATT_INC_CTRL:
				g_SysSts->AmpSts.MimoStandbyAmpEnter[Path] = ENABLE;		//2019-05-26 AMP,Mimo Standby mode	
				switch(Path)
				{
					case PAU_WLTE21_S_INX:		MainAtt = g_IRoSts->FwdOutAttn_WLte21_S;		break;
					case PAU_2G_LTE08_S_INX:	MainAtt = g_IRoSts->FwdOutAttn_2G_Lte08_S;		break;
					case PAU_LTE18_S_INX:		MainAtt = g_IRoSts->FwdOutAttn_Lte18_S;			break;
					case PAU_LTE26_S_INX:		MainAtt = g_IRoSts->FwdOutAttn_Lte26_20M_10M_S;	break;

					case PAU_WLTE21_M_INX:		MainAtt = g_IRoSts->FwdOutAttn_WLte21_M;		break;
					case PAU_LTE08_M_INX:		MainAtt = g_IRoSts->FwdOutAttn_Lte08_M;			break;
					case PAU_LTE18_M_INX:		MainAtt = g_IRoSts->FwdOutAttn_Lte18_M;			break;
					case PAU_LTE26_M_INX:		MainAtt = g_IRoSts->FwdOutAttn_Lte26_20M_10M_M;	break;
				}

				if (CompAttnConvData(MainAtt, g_SysSts->AmpSts.MimoStandbyModeEmergencyClearTplAtt[Path], 0, ATTN_20DB) < ATTN_20DB)
				{
					g_SysSts->AmpSts.MimoStandbyModeTplAttn[Path] = g_SysSts->AmpSts.MimoStandbyModeEmergencyClearTplAtt[Path];
				}
				else
				{
					*Step = MIMO_STANDBY_MODE_AMP_OFF;
					//2020-06-02 20pncr	g_SysSts->AmpSts.MimoStandbyModeTplAttn[Path] = g_SysSts->AmpSts.MimoStandbyModeEmergencyClearTplAtt[Path];
					if (CompAttnConvData(MainAtt, g_SysSts->AmpSts.MimoStandbyModeEmergencyClearTplAtt[Path], 0, ATTN_20DB) >= ATTN_20DB)		//2020-06-02 20pncr
					{
						if (MainAtt <= ATTN_20DB) g_SysSts->AmpSts.MimoStandbyModeTplAttn[Path] = ATTN_20DB - MainAtt;
						else 					  g_SysSts->AmpSts.MimoStandbyModeTplAttn[Path] = ATTN_0DB;
					}	
					else
						g_SysSts->AmpSts.MimoStandbyModeTplAttn[Path] = g_SysSts->AmpSts.MimoStandbyModeEmergencyClearTplAtt[Path];
				}
							
				g_SysSts->AmpSts.MimoStandbyModeEmergencyClearTplAtt[Path] += ATTN_1DB;

				//2020-06-02 20pncr	if (g_SysSts->AmpSts.MimoStandbyModeEmergencyClearTplAtt[Path] >= ATTN_20DB)	g_SysSts->AmpSts.MimoStandbyModeEmergencyClearTplAtt[Path] = ATTN_20DB;	//2020-04-16 20pncr77
				if (g_SysSts->AmpSts.MimoStandbyModeEmergencyClearTplAtt[Path] >= ATTN_21DB)	//2020-06-02 20pncr	
				{
					*Step = MIMO_STANDBY_MODE_AMP_OFF;				
					if (CompAttnConvData(MainAtt, g_SysSts->AmpSts.MimoStandbyModeTplAttn[Path], 0, ATTN_20DB) >= ATTN_20DB)	
					{
						if (MainAtt <= ATTN_20DB) g_SysSts->AmpSts.MimoStandbyModeTplAttn[Path] = ATTN_20DB - MainAtt;
						else 					  g_SysSts->AmpSts.MimoStandbyModeTplAttn[Path] = ATTN_0DB;
					}
				}	

				if (DebugCheckFunc(DEBUG_3TH_MIMO_STANDBY_MODE, DEBUG_2ND_TX_ENABLE)) 	//2021-09-24
				{
					fw_dbgf(D_COM_CK, VT_CYAN "[%s]MainAtt[%d], TplAtt[%d, %d], Step[%d]\n" VT_END ,Amp_str(Path), MainAtt, g_SysSts->AmpSts.MimoStandbyModeEmergencyClearTplAtt[Path],g_SysSts->AmpSts.MimoStandbyModeTplAttn[Path], *Step);	
				}				
			break;	
			
#endif /* NEVER */

			case MIMO_STANDBY_MODE_AMP_OFF:
			{
				if (DebugCheckFunc(DEBUG_3TH_MIMO_STANDBY_MODE, DEBUG_2ND_TX_ENABLE)) 
				{
					fw_dbgf(D_COM_CK, VT_BLUE "[%s]BattExtModeStep[%d], AmdStandbyModeStep[%d], Step[%d]\n" VT_END ,Amp_str(Path), g_SysSts->AmpSts.BattExtModeStep, g_SysSts->AmpSts.AmdStandbyModeStep, *Step);	
					fw_dbgf(D_COM_CK, VT_BLUE "[%s]MimoStandbymodeAmpPowerCheck[%d], Step[%d]\n" VT_END ,Amp_str(Path), (MimoStandbymodeAmpPowerCheck(PauSisoIndex, DISABLE)), *Step);	
					fw_dbgf(D_COM_CK, VT_BLUE "[%s]SleepModeCheck[%d], Step[%d]\n" VT_END ,Amp_str(Path), g_SysSts->AmpSts.SleepModeCheck, *Step);	
				}
			
				if ((g_SysSts->AmpSts.BattExtModeStep != BATT_AC_ALM_CHECK) || (g_SysSts->AmpSts.AmdStandbyModeStep != AMP_STANDBY_MODE_INIT_CHECK)) 	//자동 주기 //사용자 일괄 측정.
				{
					//PIM, 2ND Harmonic 자동 측정 및 일괄 측정 중에는 하지 않는다.
					BattExtModeAmpRecovery(PauMimoIndex, NULL, AmpSisoUse1, AmpSisoUse2, AmpMimoUse1, AmpMimoUse2); 	//AMP 복구.

					//RVS AMP ON Ctrl	//2025 pncr 25-12-03
					if (Path == PAU_LTE26_M_INX) //2025 pncr 25-12-03
					{
						//20M
						if ( (g_IRoSts->BandSelect_Lte26 == LTE26_BANDSEL_20M_10M) || (g_IRoSts->BandSelect_Lte26 == LTE26_BANDSEL_20M) )
						{
							g_PauCtrl[Path].Amp_TRxPath.Rx0PathEn = ENABLE;
							g_PauCtrl[Path].Amp_TRxPath.Flag.Rx0PathEn = AmpUseFlagReturnFunc(Path);
						}		
						//10M
						if ( (g_IRoSts->BandSelect_Lte26 == LTE26_BANDSEL_20M_10M) || (g_IRoSts->BandSelect_Lte26 == LTE26_BANDSEL_10M) )
						{
							g_PauCtrl[Path].Amp_TRxPath.Rx1PathEn = ENABLE;
							g_PauCtrl[Path].Amp_TRxPath.Flag.Rx1PathEn = AmpUseFlagReturnFunc(Path);
						}
					}
					else
					{
						g_PauCtrl[Path].Amp_TRxPath.Rx0PathEn = ENABLE;	
						g_PauCtrl[Path].Amp_TRxPath.Flag.Rx0PathEn = AmpUseFlagReturnFunc(Path);
					}
				
					*MimoStandbyModeTimeCnt = 0;
					sys_sleep(1);
					*MimoStandbyModeTimeCnt = 0;

					
					//BattExtAmpOnOffBp[PauMimoIndex] = DISABLE;
					*Step = MIMO_STANDBY_MODE_RECOVERY_WAIT;//MIMO_STANDBY_MODE_INIT_CHECK;
				}	
				else
				{
					//if (MimoStandbymodeAmpPowerCheck(PauSisoIndex, DISABLE))// && MimoStandbymodeAmpPowerCheck(PauMimoIndex, DISABLE))			//Siso, Mimo Level이 정격 -10dB이하로 낮아진 경우
					if ( (MimoStandbymodeAmpPowerCheck(PauSisoIndex, DISABLE)) && (g_SysSts->AmpSts.SleepModeCheck == ENABLE) &&
					     ((FwdSisoAmpOnOff == ENABLE) && (FwdMimoAmpOnOff == ENABLE) && (FwdSisoLowerAlarm == NORMAL) && 
					      (FwdSisoVswrAlarm == NORMAL) && (FwdSisoDeviceFailAlarm == NORMAL) && (FwdSisoUpperAlarm == NORMAL)))	//2016-08-08 check? && (g_AddOnRoSts->FAAlocation_3G == FA3G_LOC_4FA_SISO) )) 
					{
						//2019-10-11 AMP,Mimo Standby mode	if (*MimoStandbyModeTimeCnt >= 5)	//2019-05-26 AMP,Mimo Standby mode  10Sec->5Sec			10)//20)		//2013-07-25 10초유지로 변경////20초 유지시 AMP OFF
						{
							//2019-05-26 AMP,Mimo Standby mode	g_SysSts->AmpSts.MimoStandbyAmpEnter[Path] = ENABLE;	//2016-11-14	//TRUE;
							BattExtModeAmpCtrl(PauMimoIndex, FwdSisoAmpOnOff, FwdMimoAmpOnOff, NULL, AmpSisoUse1, AmpSisoUse2, AmpMimoUse1, AmpMimoUse2, OffCause , TRUE, TRUE); //2020-05-11 20pncr);  //OFF

							//RVS AMP OFF Ctrl	//2025 pncr 25-12-03
							if (Path == PAU_LTE26_M_INX) //2025 pncr 25-12-03
							{
								g_PauCtrl[Path].Amp_TRxPath.Rx0PathEn = DISABLE;		//20M
								g_PauCtrl[Path].Amp_TRxPath.Flag.Rx0PathEn = SET;
								g_PauCtrl[Path].Amp_TRxPath.Rx1PathEn = DISABLE;		//10M
								g_PauCtrl[Path].Amp_TRxPath.Flag.Rx1PathEn = SET;
							}
							else
							{
								g_PauCtrl[Path].Amp_TRxPath.Rx0PathEn = DISABLE;	
								g_PauCtrl[Path].Amp_TRxPath.Flag.Rx0PathEn = SET;
							}
							
							*MimoStandbyModeTimeCnt = 0;
							sys_sleep(1);
							*MimoStandbyModeTimeCnt = 0;
							*Step = MIMO_STANDBY_MODE_ON_LEVEL_CHECK;
							//QMROSts->MimoStandbyModeSts = ENABLE;
						}
					}
					else		//
					{
						*MimoStandbyModeTimeCnt = 0;
						sys_sleep(1);
						*MimoStandbyModeTimeCnt = 0;
						*Step = MIMO_STANDBY_MODE_RECOVERY_WAIT;	//2019-05-26 AMP,Mimo Standby mode  *Step = MIMO_STANDBY_MODE_INIT_CHECK;
						//QMROSts->MimoStandbyModeSts = DISABLE;
						
					}
				}

				*MimoStandbyModeAmpOnCnt = 0;		//2017-03-28 MimoStandby

				AmpOffContinuCntUpdate_Msm(Path);	//2021-09-24	//2021-03-23
			}
			break;		

			case MIMO_STANDBY_MODE_ON_LEVEL_CHECK:

				if (DebugCheckFunc(DEBUG_3TH_MIMO_STANDBY_MODE, DEBUG_2ND_TX_ENABLE)) 
				{
					fw_dbgfl(D_COM_CK, VT_CYAN "[%s]MimoStandbymodeAmpPowerCheck[%d], BattExtModeStep[%d], Step[%d]\n" VT_END ,Amp_str(Path), (MimoStandbymodeAmpPowerCheck(PauSisoIndex, ENABLE)), g_SysSts->AmpSts.BattExtModeStep, *Step);	
					fw_dbgfl(D_COM_CK, VT_CYAN "Alarm[%d,%d,%d,%d,%d] Cnt[%d] FwdMimoRealAmpOnOff[%d]\n" VT_END,  FwdSisoAmpOnOff, FwdSisoLowerAlarm, FwdSisoVswrAlarm, FwdSisoDeviceFailAlarm, FwdSisoUpperAlarm, *MimoStandbyModeTimeCnt, FwdMimoRealAmpOnOff);	
				}			
				if (MimoStandbymodeAmpPowerCheck(PauSisoIndex, ENABLE))			//Siso,  Level이 정격 -5dB이하로 낮아진 경우 , Mimo Amp On
				{	
					if ( ++(*MimoStandbyModeTimeCnt) >= ExitContinueTime)	//2020-05-06 20pncr	if (*MimoStandbyModeTimeCnt >= ExitContinueTime)	//2020-04-16 20pncr	5)	//2019-10-15 AMP,Mimo Standby mode if ( (*MimoStandbyModeAmpOnCnt)++ > 5)	//2019-10-14 AMP,Mimo Standby mode 	if (*MimoStandbyModeTimeCnt >= 1)		//1초 유지시  AMP 복구
					{
						BattExtModeAmpRecovery(PauMimoIndex, NULL, AmpSisoUse1, AmpSisoUse2, AmpMimoUse1, AmpMimoUse2);

						//RVS AMP ON Ctrl	//2025 pncr 25-12-03
						if (Path == PAU_LTE26_M_INX) //2025 pncr 25-12-03
						{
							//20M
							if ( (g_IRoSts->BandSelect_Lte26 == LTE26_BANDSEL_20M_10M) || (g_IRoSts->BandSelect_Lte26 == LTE26_BANDSEL_20M) )
							{
								g_PauCtrl[Path].Amp_TRxPath.Rx0PathEn = ENABLE;
								g_PauCtrl[Path].Amp_TRxPath.Flag.Rx0PathEn = AmpUseFlagReturnFunc(Path);
							}		
							//10M
							if ( (g_IRoSts->BandSelect_Lte26 == LTE26_BANDSEL_20M_10M) || (g_IRoSts->BandSelect_Lte26 == LTE26_BANDSEL_10M) )
							{
								g_PauCtrl[Path].Amp_TRxPath.Rx1PathEn = ENABLE;
								g_PauCtrl[Path].Amp_TRxPath.Flag.Rx1PathEn = AmpUseFlagReturnFunc(Path);
							}
						}
						else
						{
							g_PauCtrl[Path].Amp_TRxPath.Rx0PathEn = ENABLE;	
							g_PauCtrl[Path].Amp_TRxPath.Flag.Rx0PathEn = AmpUseFlagReturnFunc(Path);
						}
						
						//BattExtAmpOnOffBp[PauMimoIndex] = DISABLE;
						*MimoStandbyModeTimeCnt = 0;
						sys_sleep(1);
						*MimoStandbyModeTimeCnt = 0;
						*Step = MIMO_STANDBY_MODE_RECOVERY;//MIMO_STANDBY_MODE_RE_OFF_LEVEL_CHECK;
					}
				}
				else		//
				{
						*MimoStandbyModeTimeCnt = 0;
						sys_sleep(1);
						*MimoStandbyModeTimeCnt = 0;
				}		


				if ( (g_SysSts->AmpSts.BattExtModeStep != BATT_AC_ALM_CHECK) || ((FwdSisoAmpOnOff == DISABLE) || (FwdSisoLowerAlarm == ALARM) || 
					(FwdSisoVswrAlarm == ALARM) || (FwdSisoDeviceFailAlarm == ALARM) || (FwdSisoUpperAlarm == ALARM) )) //2016-08-08 check? && || (g_AddOnRoSts->FAAlocation_3G != FA3G_LOC_4FA_SISO) )) 	//자동 주기 //사용자 일괄 측정.
				{
					//PIM, 2ND Harmonic 자동 측정 및 일괄 측정 중에는 하지 않는다.
					BattExtModeAmpRecovery(PauMimoIndex, NULL, AmpSisoUse1, AmpSisoUse2, AmpMimoUse1, AmpMimoUse2); 	//AMP 복구.

					//RVS AMP ON Ctrl	//2025 pncr 25-12-03
					if (Path == PAU_LTE26_M_INX) //2025 pncr 25-12-03
					{
						//20M
						if ( (g_IRoSts->BandSelect_Lte26 == LTE26_BANDSEL_20M_10M) || (g_IRoSts->BandSelect_Lte26 == LTE26_BANDSEL_20M) )
						{
							g_PauCtrl[Path].Amp_TRxPath.Rx0PathEn = ENABLE;
							g_PauCtrl[Path].Amp_TRxPath.Flag.Rx0PathEn = AmpUseFlagReturnFunc(Path);
						}		
						//10M
						if ( (g_IRoSts->BandSelect_Lte26 == LTE26_BANDSEL_20M_10M) || (g_IRoSts->BandSelect_Lte26 == LTE26_BANDSEL_10M) )
						{
							g_PauCtrl[Path].Amp_TRxPath.Rx1PathEn = ENABLE;
							g_PauCtrl[Path].Amp_TRxPath.Flag.Rx1PathEn = AmpUseFlagReturnFunc(Path);
						}
					}
					else
					{
						g_PauCtrl[Path].Amp_TRxPath.Rx0PathEn = ENABLE;	
						g_PauCtrl[Path].Amp_TRxPath.Flag.Rx0PathEn = AmpUseFlagReturnFunc(Path);
					}
					
					//BattExtAmpOnOffBp[PauMimoIndex] = DISABLE;
					*MimoStandbyModeTimeCnt = 0;
					sys_sleep(1);
					*MimoStandbyModeTimeCnt = 0;
					*Step = MIMO_STANDBY_MODE_RECOVERY;	//2019-05-26 AMP,Mimo Standby mode  *Step = MIMO_STANDBY_MODE_RECOVERY_WAIT;//MIMO_STANDBY_MODE_INIT_CHECK;
				}	
				
		//2017-03-28 MimoStandby
				else
				{
					//진입 후 AMP ON시 
					if (FwdMimoRealAmpOnOff == ENABLE)
					{
//2020-05-06 20pncr						
						if ( (*MimoStandbyModeAmpOnCnt)++ > 5)	//2020-06-05 20pncr	//2019-05-26 AMP,Mimo Standby mode  10Sec->5Sec			10);	
						{
							*MimoStandbyModeTimeCnt = 0;
							*Step = MIMO_STANDBY_MODE_RECOVERY;	//2019-05-26 AMP,Mimo Standby mode  *Step = MIMO_STANDBY_MODE_RECOVERY_WAIT;
							
						}
					}
					else
					{
						*MimoStandbyModeAmpOnCnt = 0;	//2017-03-28 MimoStandby
					}
				}
				
				AmpOffContinuCntUpdate_Msm(Path);	//2021-09-24	//2021-03-23
			break;	

			case MIMO_STANDBY_MODE_RECOVERY:
				BattExtModeAmpRecovery(PauMimoIndex, NULL, AmpSisoUse1, AmpSisoUse2, AmpMimoUse1, AmpMimoUse2);		//AMP 복구.

				//RVS AMP ON Ctrl	//2025 pncr 25-12-03
				if (Path == PAU_LTE26_M_INX) //2025 pncr 25-12-03
				{
					//20M
					if ( (g_IRoSts->BandSelect_Lte26 == LTE26_BANDSEL_20M_10M) || (g_IRoSts->BandSelect_Lte26 == LTE26_BANDSEL_20M) )
					{
						g_PauCtrl[Path].Amp_TRxPath.Rx0PathEn = ENABLE;
						g_PauCtrl[Path].Amp_TRxPath.Flag.Rx0PathEn = AmpUseFlagReturnFunc(Path);
					}		
					//10M
					if ( (g_IRoSts->BandSelect_Lte26 == LTE26_BANDSEL_20M_10M) || (g_IRoSts->BandSelect_Lte26 == LTE26_BANDSEL_10M) )
					{
						g_PauCtrl[Path].Amp_TRxPath.Rx1PathEn = ENABLE;
						g_PauCtrl[Path].Amp_TRxPath.Flag.Rx1PathEn = AmpUseFlagReturnFunc(Path);
					}
				}
				else
				{
					g_PauCtrl[Path].Amp_TRxPath.Rx0PathEn = ENABLE;	
					g_PauCtrl[Path].Amp_TRxPath.Flag.Rx0PathEn = AmpUseFlagReturnFunc(Path);
				}
		
				*MimoStandbyModeTimeCnt = 0;
				sys_sleep(1);
				*MimoStandbyModeTimeCnt = 0;
				*Step = MIMO_STANDBY_MODE_RECOVERY_WAIT;//MIMO_STANDBY_MODE_INIT_CHECK;
			break;


			case MIMO_STANDBY_MODE_RECOVERY_WAIT:
				//2020-05-06 20pncr		if (*MimoStandbyModeTimeCnt >= 5)	//2019-05-26 AMP,Mimo Standby mode  10Sec->5Sec			10)			// 10 초 유지 후
				{
					*MimoStandbyModeTimeCnt = 0;
					sys_sleep(1);
					*MimoStandbyModeTimeCnt = 0;
					g_SysSts->AmpSts.MimoStandbyModeEmergencyClearTplAttCnt[Path] = 0;		//clear	//2019-05-26 AMP,Mimo Standby mode	
					*Step = MIMO_STANDBY_MODE_TPL_ATT_DEC_CTRL;	//2019-05-26 AMP,Mimo Standby mode	MIMO_STANDBY_MODE_INIT_CHECK;

					//2019-05-26 AMP,Mimo Standby mode	g_SysSts->AmpSts.MimoStandbyAmpEnter[Path] = DISABLE;	//2016-11-14	FALSE;
					//QMROSts->MimoStandbyModeSts = DISABLE;
				}
	
#ifdef NEVER	//2019-05-26 AMP,Mimo Standby mode	
				if (g_SysSts->AmpSts.SleepModeCheck == DISABLE)
				{
					*Step = MIMO_STANDBY_MODE_INIT_CHECK;
					*MimoStandbyModeTimeCnt = 0;
					sys_sleep(1);
					*MimoStandbyModeTimeCnt = 0;
					//QMROSts->MimoStandbyModeSts = DISABLE;
				}					
#endif /* NEVER */
			break;

#if	1	//2019-05-26 AMP,Mimo Standby mode
			case MIMO_STANDBY_MODE_TPL_ATT_DEC_CTRL:
					 if (g_SysSts->AmpSts.MimoStandbyModeTplAttn[Path] >= ATTN_1DB) 	g_SysSts->AmpSts.MimoStandbyModeTplAttn[Path] -= ATTN_1DB;
				//else if (g_SysSts->AmpSts.MimoStandbyModeTplAttn[Path] >= ATTN_0_5DB)	g_SysSts->AmpSts.MimoStandbyModeTplAttn[Path]--;		//0.5
				else if (g_SysSts->AmpSts.MimoStandbyModeTplAttn[Path] >  ATTN_0DB)		g_SysSts->AmpSts.MimoStandbyModeTplAttn[Path]--;		//0.5

				if (g_SysSts->AmpSts.MimoStandbyModeTplAttn[Path] == ATTN_0DB)
				{
					*MimoStandbyModeTimeCnt = 0;
					sys_sleep(1);
					*MimoStandbyModeTimeCnt = 0;				
					*Step = MIMO_STANDBY_MODE_INIT_CHECK;	
					g_SysSts->AmpSts.MimoStandbyAmpEnter[Path] = DISABLE;	
				}

				if (++g_SysSts->AmpSts.MimoStandbyModeEmergencyClearTplAttCnt[Path] >= 25)		//Max 25 Sec
				{
					g_SysSts->AmpSts.MimoStandbyModeTplAttn[Path] = ATTN_0DB;		//Clear
					*MimoStandbyModeTimeCnt = 0;
					sys_sleep(1);
					*MimoStandbyModeTimeCnt = 0;					
					*Step = AMP_STANDBY_MODE_INIT_CHECK;	
					g_SysSts->AmpSts.MimoStandbyAmpEnter[Path] = DISABLE;	
				}

				RvsAmpOnOffCheckCtrl(Path);	//2025 pncr 25-12-03
			break;	
#endif /* NEVER */

#ifdef NEVER
				if (g_SysSts->AmpSts.SleepModeCheck == DISABLE)
				{
					*Step = MIMO_STANDBY_MODE_INIT_CHECK;
					*MimoStandbyModeTimeCnt = 0;
					sys_sleep(1);
					*MimoStandbyModeTimeCnt = 0;
					//QMROSts->MimoStandbyModeSts = DISABLE;
				}					
#endif /* NEVER */

		}

		if (DebugCheckFunc(DEBUG_3TH_MIMO_STANDBY_MODE, DEBUG_2ND_TX_ENABLE))	//2021-09-24 
		{
			fw_dbgfl(D_COM_CK, VT_CYAN "[%s]MainAtt[%d], TplAtt[%d, %d], Step[%d]\n" VT_END ,Amp_str(Path), MainAtt, g_SysSts->AmpSts.MimoStandbyModeEmergencyClearTplAtt[Path],g_SysSts->AmpSts.MimoStandbyModeTplAttn[Path], *Step);	
		}		
	}
	else		//off
	{
		if (g_SysSts->AmpSts.currMimoStandbyModeOnOff != g_IRoSts->MimoStandbyModeOnOff)
		{
			if (g_IRoSts->MimoStandbyModeOnOff == DISABLE)
			{
				
				//종료 및 복구.
				if ( (g_SysSts->AmpSts.BattExtModeStep == BATT_AC_ALM_CHECK) || ((FwdSisoAmpOnOff == DISABLE) || (FwdSisoLowerAlarm == ALARM) || 
					(FwdSisoVswrAlarm == ALARM) || (FwdSisoDeviceFailAlarm == ALARM) || (FwdSisoUpperAlarm == ALARM) ))		//2016-08-08 check?		|| (g_AddOnRoSts->FAAlocation_3G != FA3G_LOC_4FA_SISO))) 	//자동 주기 //사용자 일괄 측정. ) 	//자동 주기 //사용자 일괄 측정.
				{
					//currMimoStandbyModeOnOff = QMROSts->MimoStandbyModeOnOff;
					g_SysSts->AmpSts.currMimoStandbyModeOnOff = DISABLE;	
					BattExtModeAmpRecovery(PAU_WLTE21_M_INX, NULL, g_IRoSts->WcdmaUse, g_IRoSts->Lte21SisoUse, g_SysSts->WcdmaMimoUse, g_IRoSts->Lte21MimoUse); 	//AMP 복구.
					BattExtModeAmpRecovery(PAU_LTE08_M_INX, NULL,  g_IRoSts->CdmaUse, g_IRoSts->Lte08SisoUse, g_IRoSts->Lte08MimoUse, g_IRoSts->Lte08MimoUse); 		//AMP 복구.
					BattExtModeAmpRecovery(PAU_LTE18_M_INX, NULL,  g_IRoSts->Lte18SisoUse, g_IRoSts->Lte18SisoUse, g_IRoSts->Lte18MimoUse, g_IRoSts->Lte18MimoUse); 	//AMP 복구.
					BattExtModeAmpRecovery(PAU_LTE26_M_INX, NULL,  g_IRoSts->Lte26SisoUse, g_IRoSts->Lte26SisoUse, g_IRoSts->Lte26MimoUse, g_IRoSts->Lte26MimoUse); 	//AMP 복구.

					//RVS AMP ON Ctrl	//2025 pncr 25-12-03
					g_PauCtrl[PAU_WLTE21_M_INX].Amp_TRxPath.Rx0PathEn = ENABLE;	
					g_PauCtrl[PAU_WLTE21_M_INX].Amp_TRxPath.Flag.Rx0PathEn = AmpUseFlagReturnFunc(PAU_WLTE21_M_INX);
					
					g_PauCtrl[PAU_LTE08_M_INX].Amp_TRxPath.Rx0PathEn = ENABLE;	
					g_PauCtrl[PAU_LTE08_M_INX].Amp_TRxPath.Flag.Rx0PathEn = AmpUseFlagReturnFunc(PAU_LTE08_M_INX);
					
					g_PauCtrl[PAU_LTE18_M_INX].Amp_TRxPath.Rx0PathEn = ENABLE;	
					g_PauCtrl[PAU_LTE18_M_INX].Amp_TRxPath.Flag.Rx0PathEn = AmpUseFlagReturnFunc(PAU_LTE18_M_INX);
					//fw_dbgfl( D_COM_CK, VT_YELLOW "LTE1.8Gm Rx Amp %d Ctrl 6\n" VT_END, g_PauCtrl[PAU_LTE18_M_INX].Amp_TRxPath.Rx0PathEn);		//26-01 test


					//LTE2.6G
					//20M
					if ( (g_IRoSts->BandSelect_Lte26 == LTE26_BANDSEL_20M_10M) || (g_IRoSts->BandSelect_Lte26 == LTE26_BANDSEL_20M) )
					{
						g_PauCtrl[PAU_LTE26_M_INX].Amp_TRxPath.Rx0PathEn = ENABLE;
						g_PauCtrl[PAU_LTE26_M_INX].Amp_TRxPath.Flag.Rx0PathEn = AmpUseFlagReturnFunc(PAU_LTE26_M_INX);
					}		
					//10M
					if ( (g_IRoSts->BandSelect_Lte26 == LTE26_BANDSEL_20M_10M) || (g_IRoSts->BandSelect_Lte26 == LTE26_BANDSEL_10M) )
					{
						g_PauCtrl[PAU_LTE26_M_INX].Amp_TRxPath.Rx1PathEn = ENABLE;
						g_PauCtrl[PAU_LTE26_M_INX].Amp_TRxPath.Flag.Rx1PathEn = AmpUseFlagReturnFunc(PAU_LTE26_M_INX);
					}


					if (g_SysSts->AmpSts.BattExtModeStep == BATT_AC_ALM_CHECK)		//Battey Mode 진입 후 
					{
						g_IRoSts->MimoStandbyModeSts = DISABLE;
					}

//					OSTimeDly(10000);
					sys_sleep(1000);
#ifdef NEVER		//2019-05-26 AMP,Mimo Standby mode
					g_SysSts->AmpSts.MimoStandbyAmpEnter[PAU_WLTE21_M_INX] = DISABLE;	//2016-11-14	FALSE;
					g_SysSts->AmpSts.MimoStandbyAmpEnter[PAU_LTE08_M_INX] = DISABLE;	//2016-11-14	FALSE;
					g_SysSts->AmpSts.MimoStandbyAmpEnter[PAU_LTE18_M_INX] = DISABLE;	//2016-11-14	FALSE;
					g_SysSts->AmpSts.MimoStandbyAmpEnter[PAU_LTE26_M_INX] = DISABLE;	//2016-11-14	FALSE;
#endif /* NEVER */


					g_SysSts->TimerSts.TimerMimoStandByMode[Path] = get_tickcount();
				//2021-09-24		//2021-08-24 g_SysSts->AmpSts.MimoStandbyModeEndFlag[Path] = TRUE;

					g_SysSts->AmpSts.MimoStandbyModeEndFlag[PAU_WLTE21_M_INX] = TRUE;	//2021-09-24	//2021-08-24 
					g_SysSts->AmpSts.MimoStandbyModeEndFlag[PAU_LTE08_M_INX] = TRUE;	//2021-09-24	//2021-08-24
					g_SysSts->AmpSts.MimoStandbyModeEndFlag[PAU_LTE18_M_INX] = TRUE;	//2021-09-24	//2021-08-24
					g_SysSts->AmpSts.MimoStandbyModeEndFlag[PAU_LTE26_M_INX] = TRUE;	//2021-09-24	//2021-08-24

					*MimoStandbyModeTimeCnt = 0;
					//*Step = MIMO_STANDBY_MODE_INIT_CHECK;

//					g_SysSts->AmpSts.MimoStandbyModeLte21Step = MIMO_STANDBY_MODE_INIT_CHECK;
//					g_SysSts->AmpSts.MimoStandbyModeLte4thStep = MIMO_STANDBY_MODE_INIT_CHECK;

					//QMROSts->MimoStandbyModeSts = DISABLE;
				}	
			}
		}	
		else
		{
			//*Step = MIMO_STANDBY_MODE_INIT_CHECK;

			if (g_SysSts->AmpSts.MimoStandbyModeEndFlag[Path] == FALSE)
			{
				g_SysSts->AmpSts.MimoStandbyAmpEnter[Path] = DISABLE;	//2016-11-14	FALSE;
				if (Path == PAU_WLTE21_M_INX)
				{
					g_SysSts->AmpSts.MimoStandbyModeLte21Step = MIMO_STANDBY_MODE_INIT_CHECK;		
					
				}
				else if (Path == PAU_LTE08_M_INX)
				{
					g_SysSts->AmpSts.MimoStandbyModeLte08Step = MIMO_STANDBY_MODE_INIT_CHECK;
				}
				else if (Path == PAU_LTE18_M_INX)
				{
					g_SysSts->AmpSts.MimoStandbyModeLte18Step = MIMO_STANDBY_MODE_INIT_CHECK;
				}
				else
				{
					g_SysSts->AmpSts.MimoStandbyModeLte26Step = MIMO_STANDBY_MODE_INIT_CHECK;	
				}
			}
		
			//QMROSts->MimoStandbyModeSts = DISABLE;
		}

//2020-05-14 20pncr		if (g_SysSts->AmpSts.BattExtModeStep == BATT_AC_ALM_CHECK)		//Battey Mode 진입 후 
		{
			g_IRoSts->MimoStandbyModeSts = DISABLE;
		}

#if	0	//2019-05-26 AMP,Mimo Standby mode
		for ( i = PAU_WLTE21_S_INX ; i < PAU_MAX; i++)
		{
				 if (g_SysSts->AmpSts.MimoStandbyModeTplAttn[i] >= ATTN_1DB) g_SysSts->AmpSts.MimoStandbyModeTplAttn[i] -= ATTN_1DB;
			else if (g_SysSts->AmpSts.MimoStandbyModeTplAttn[i] >  ATTN_0DB) g_SysSts->AmpSts.MimoStandbyModeTplAttn[i]--;		//0.5

			if (g_SysSts->AmpSts.MimoStandbyModeTplAttn[i] == ATTN_0DB) g_SysSts->AmpSts.MimoStandbyAmpEnter[i] = DISABLE; 
		}
#endif /* NEVER */
			 if (g_SysSts->AmpSts.MimoStandbyModeTplAttn[Path] >= ATTN_1DB) g_SysSts->AmpSts.MimoStandbyModeTplAttn[Path] -= ATTN_1DB;
		else if (g_SysSts->AmpSts.MimoStandbyModeTplAttn[Path] >  ATTN_0DB) g_SysSts->AmpSts.MimoStandbyModeTplAttn[Path]--;		//0.5

		if (g_SysSts->AmpSts.MimoStandbyModeTplAttn[Path] == ATTN_0DB) g_SysSts->AmpSts.MimoStandbyAmpEnter[Path] = DISABLE; 

		//2025 pncr 25-12-03
		if (g_SysSts->AmpSts.MimoStandbyModeTplAttn[Path] > ATTN_0DB)
		{
			RvsAmpOnOffCheckCtrl(Path);	
		}

	}

	//2019-10-22 AMP,Mimo Standby mode
//2020-05-14 20pncr	if (g_SysSts->AmpSts.BattExtModeStep == BATT_AC_ALM_CHECK)
	{
		if ( (g_SysSts->AmpSts.MimoStandbyAmpEnter[PAU_WLTE21_M_INX] == ENABLE) || 
			 (g_SysSts->AmpSts.MimoStandbyAmpEnter[PAU_LTE08_M_INX] == ENABLE)  || 
			 (g_SysSts->AmpSts.MimoStandbyAmpEnter[PAU_LTE18_M_INX] == ENABLE)  || 
			 (g_SysSts->AmpSts.MimoStandbyAmpEnter[PAU_LTE26_M_INX] == ENABLE) )
		{
			g_IRoSts->MimoStandbyModeSts = ENABLE;
		}
		else
		{
			g_IRoSts->MimoStandbyModeSts = DISABLE;
		}
	}
}


INT8U MimoStandbymodeAmpPowerCheck(INT8U Path, INT8U OnOffLevelFlag)
{
#if 1
	INT16S AmpPwrMain = 0;
	INT16S AmpPwrMimo = 0;
	INT16S AmpLmtMain = 0;
	INT16S AmpLmtMimo = 0;
	INT16S AmpClearLmtMain = 0;
#endif
	//INT8U  GreenModeRet[PAU_MAX];
	//INT8U  i;

#if 1	//2019-05-26 AMP,Mimo Standby mode

	//////////WLTE21 SISO///////////////////////////////////////////////////////////////////////////////////////
	if (Path == PAU_WLTE21_S_INX)
	{
		if ( (g_IRoSts->Lte21SisoUse == _USE) && (g_IRoSts->Lte21MimoUse == _USE) )
		{
			//Power 연산 값

#if 1	//2020-04-16 20pncr
			AmpPwrMain =  (INT16S)g_IRoSts->FwdCalPwr_Lte21_S[0] *10L;		
			AmpPwrMain += (INT16S)g_IRoSts->FwdCalPwr_Lte21_S[1];

			AmpPwrMimo =  (INT16S)g_IRoSts->FwdCalPwr_Lte21_M[0] *10L;		
			AmpPwrMimo += (INT16S)g_IRoSts->FwdCalPwr_Lte21_M[1];
#else 	//2020-04-16 20pncr
			AmpPwrMain = g_SysSts->AmpSts.AsmSchModeAvgPwr[PAU_WLTE21_S_INX];		
			AmpPwrMimo = g_SysSts->AmpSts.AsmSchModeAvgPwr[PAU_WLTE21_M_INX];	
#endif /* NEVER */


			//Limit 계산 
			//2019-05-26 AMP,Mimo Standby mode		AmpLmtMain = 330;		//33dBm	
			//2019-05-26 AMP,Mimo Standby mode		AmpLmtMimo = 330;		//33dBm	

#if 1	//2019-05-26 AMP,Mimo Standby mode
			AmpLmtMain =  (INT16S)g_IRoSts->MimoStandbyModeEnterLvl.WLTE21_S[0] *10L;		
			AmpLmtMain += (INT16S)g_IRoSts->MimoStandbyModeEnterLvl.WLTE21_S[1];

			AmpLmtMimo =  (INT16S)g_IRoSts->MimoStandbyModeEnterLvl.WLTE21_M[0] *10L;		
			AmpLmtMimo += (INT16S)g_IRoSts->MimoStandbyModeEnterLvl.WLTE21_M[1];

			AmpClearLmtMain =  (INT16S)g_IRoSts->MimoStandbyModeClearLvl.WLTE21_S[0] *10L;		
			AmpClearLmtMain += (INT16S)g_IRoSts->MimoStandbyModeClearLvl.WLTE21_S[1];
#endif /* NEVER */

			// On , Off Mode Level
			
			if (OnOffLevelFlag == ENABLE)		// ON Check시는 SISO Path만 볼것.	
			{
				if (AmpPwrMain >= AmpClearLmtMain)		//2019-05-26 AMP,Mimo Standby mode		AmpLmtMain)
				{
					return TRUE;
				}
				else 
				{
					return FALSE;
				}
			}
			else								// OFF시는 SISO, MIMO 둘다 만족시
			{	
				if ((AmpPwrMain < AmpLmtMain) && (AmpPwrMimo < AmpLmtMimo))
				{
					return TRUE;
				}
				else
				{
					return FALSE;
				}
			}
		}
	}
	else if (Path == PAU_2G_LTE08_S_INX)
	{
		if ( (g_IRoSts->Lte08SisoUse == _USE) && (AmpUseFlagReturnFunc(PAU_LTE08_M_INX) == _USE) )
		{
			//Power 계산 

#if 1	//2020-04-16 20pncr
			AmpPwrMain =  (INT16S)g_IRoSts->FwdCalPwr_Lte08_S[0] *10L;		//계산값
			AmpPwrMain += (INT16S)g_IRoSts->FwdCalPwr_Lte08_S[1];

			AmpPwrMimo =  (INT16S)g_IRoSts->FwdPwr_Lte08_M[0] *10L;		//실측값
			AmpPwrMimo += (INT16S)g_IRoSts->FwdPwr_Lte08_M[1];
#else	//2020-04-16 20pncr
			AmpPwrMain = g_SysSts->AmpSts.AsmSchModeAvgPwr[PAU_2G_LTE08_S_INX];		
			AmpPwrMimo = g_SysSts->AmpSts.AsmSchModeAvgPwr[PAU_LTE08_M_INX];	
#endif /* NEVER */

			//Limit 계산 
			//2019-05-26 AMP,Mimo Standby mode		AmpLmtMain = 330;		//33dBm
			//2019-05-26 AMP,Mimo Standby mode		AmpLmtMimo = 330;		//33dBm

#if 1	//2019-05-26 AMP,Mimo Standby mode
			AmpLmtMain =  (INT16S)g_IRoSts->MimoStandbyModeEnterLvl._2G_LTE08_S[0] *10L;		
			AmpLmtMain += (INT16S)g_IRoSts->MimoStandbyModeEnterLvl._2G_LTE08_S[1];

			AmpLmtMimo =  (INT16S)g_IRoSts->MimoStandbyModeEnterLvl.LTE08_M[0] *10L;		
			AmpLmtMimo += (INT16S)g_IRoSts->MimoStandbyModeEnterLvl.LTE08_M[1];

			AmpClearLmtMain =  (INT16S)g_IRoSts->MimoStandbyModeClearLvl._2G_LTE08_S[0] *10L;		
			AmpClearLmtMain += (INT16S)g_IRoSts->MimoStandbyModeClearLvl._2G_LTE08_S[1];
#endif /* NEVER */

			// On , Off Mode Level
			
			if (OnOffLevelFlag == ENABLE)		// ON Check시는 SISO Path만 볼것.	
			{
				if (AmpPwrMain >= AmpClearLmtMain)		//2019-05-26 AMP,Mimo Standby mode		AmpLmtMain)
				{
					return TRUE;
				}
				else 
				{
					return FALSE;
				}
			}
			else								// OFF시는 SISO, MIMO 둘다 만족시
			{	
				if ((AmpPwrMain < AmpLmtMain) && (AmpPwrMimo < AmpLmtMimo))
				{
					return TRUE;
				}
				else
				{
					return FALSE;
				}
			}
		}
	}
	else if (Path == PAU_LTE18_S_INX)
	{
		//////////LTE A SISO///////////////////////////////////////////////////////////////////////////////////////
		if ( (AmpUseFlagReturnFunc(PAU_LTE18_S_INX) == _USE) && (AmpUseFlagReturnFunc(PAU_LTE18_M_INX) == _USE) )
			
		{
#if 1	//2020-04-16 20pncr
			AmpPwrMain =  (INT16S)g_IRoSts->FwdPwr_Lte18_S[0] *10L;
			AmpPwrMain += (INT16S)g_IRoSts->FwdPwr_Lte18_S[1];

			AmpPwrMimo =  (INT16S)g_IRoSts->FwdPwr_Lte18_M[0] *10L;
			AmpPwrMimo += (INT16S)g_IRoSts->FwdPwr_Lte18_M[1];
#else	//2020-04-16 20pncr
			AmpPwrMain = g_SysSts->AmpSts.AsmSchModeAvgPwr[PAU_LTE18_S_INX];		
			AmpPwrMimo = g_SysSts->AmpSts.AsmSchModeAvgPwr[PAU_LTE18_M_INX];	
#endif /* NEVER */

			//Limit 계산 	
			//2019-05-26 AMP,Mimo Standby mode		AmpLmtMain = 360;
			//2019-05-26 AMP,Mimo Standby mode		AmpLmtMimo = 360;

#if 1	//2019-05-26 AMP,Mimo Standby mode
			AmpLmtMain =  (INT16S)g_IRoSts->MimoStandbyModeEnterLvl.LTE18_S[0] *10L;		
			AmpLmtMain += (INT16S)g_IRoSts->MimoStandbyModeEnterLvl.LTE18_S[1];

			AmpLmtMimo =  (INT16S)g_IRoSts->MimoStandbyModeEnterLvl.LTE18_M[0] *10L;		
			AmpLmtMimo += (INT16S)g_IRoSts->MimoStandbyModeEnterLvl.LTE18_M[1];

			AmpClearLmtMain =  (INT16S)g_IRoSts->MimoStandbyModeClearLvl.LTE18_S[0] *10L;		
			AmpClearLmtMain += (INT16S)g_IRoSts->MimoStandbyModeClearLvl.LTE18_S[1];
#endif /* NEVER */

			if (OnOffLevelFlag == ENABLE)			// ON Check시는 SISO Path만 볼것.	
			{
				if (AmpPwrMain >= AmpClearLmtMain)		//2019-05-26 AMP,Mimo Standby mode		AmpLmtMain)
				{
					return TRUE;
				}
				else 
				{
					return FALSE;
				}
			}
			else									// OFF시는 SISO, MIMO 둘다 만족시
			{	
				if ((AmpPwrMain < AmpLmtMain) && (AmpPwrMimo < AmpLmtMimo))
				{
					return TRUE;
				}
				else
				{
					return FALSE;
				}
			}

		}
	}
	else 
	{
		if ( (AmpUseFlagReturnFunc(PAU_LTE26_S_INX) == _USE) && (AmpUseFlagReturnFunc(PAU_LTE26_M_INX) == _USE) )
		{
#if 1	//2020-04-16 20pncr
			AmpPwrMain =  (INT16S)g_IRoSts->FwdPwr_Lte26_20M_10M_S[0] *10L;
			AmpPwrMain += (INT16S)g_IRoSts->FwdPwr_Lte26_20M_10M_S[1];

			AmpPwrMimo =  (INT16S)g_IRoSts->FwdPwr_Lte26_20M_10M_M[0] *10L;
			AmpPwrMimo += (INT16S)g_IRoSts->FwdPwr_Lte26_20M_10M_M[1];
#else	//2020-04-16 20pncr
			AmpPwrMain = g_SysSts->AmpSts.AsmSchModeAvgPwr[PAU_LTE26_S_INX];		
			AmpPwrMimo = g_SysSts->AmpSts.AsmSchModeAvgPwr[PAU_LTE26_M_INX];	
#endif /* NEVER */

			//Limit 계산 	
			//2019-05-26 AMP,Mimo Standby mode		AmpLmtMain = 378;
			//2019-05-26 AMP,Mimo Standby mode		AmpLmtMimo = 378;

#if 1	//2019-05-26 AMP,Mimo Standby mode
			AmpLmtMain =  (INT16S)g_IRoSts->MimoStandbyModeEnterLvl.LTE26_S[0] *10L;		
			AmpLmtMain += (INT16S)g_IRoSts->MimoStandbyModeEnterLvl.LTE26_S[1];

			AmpLmtMimo =  (INT16S)g_IRoSts->MimoStandbyModeEnterLvl.LTE26_M[0] *10L;		
			AmpLmtMimo += (INT16S)g_IRoSts->MimoStandbyModeEnterLvl.LTE26_M[1];

			AmpClearLmtMain =  (INT16S)g_IRoSts->MimoStandbyModeClearLvl.LTE26_S[0] *10L;		
			AmpClearLmtMain += (INT16S)g_IRoSts->MimoStandbyModeClearLvl.LTE26_S[1];
#endif /* NEVER */

			if (OnOffLevelFlag == ENABLE)			// ON Check시는 SISO Path만 볼것.	
			{
				if (AmpPwrMain >= AmpClearLmtMain)		//2019-05-26 AMP,Mimo Standby mode		AmpLmtMain)
				{
					return TRUE;
				}
				else 
				{
					return FALSE;
				}
			}
			else									// OFF시는 SISO, MIMO 둘다 만족시
			{	
				if ((AmpPwrMain < AmpLmtMain) && (AmpPwrMimo < AmpLmtMimo))
				{
					return TRUE;
				}
				else
				{
					return FALSE;
				}
			}

		}
	}
#endif

#if 0	//2019-05-26 AMP,Mimo Standby mode

	//////////WLTE21 SISO///////////////////////////////////////////////////////////////////////////////////////
	if (Path == PAU_WLTE21_S_INX)
	{
		if ( (g_IRoSts->Lte21SisoUse == _USE) && (g_IRoSts->Lte21MimoUse == _USE) )
		{
			//Power 연산 값

			AmpPwrMain =  (INT16S)g_IRoSts->FwdCalPwr_Lte21_S[0] *10L;		
			AmpPwrMain += (INT16S)g_IRoSts->FwdCalPwr_Lte21_S[1];

			AmpPwrMimo =  (INT16S)g_IRoSts->FwdCalPwr_Lte21_M[0] *10L;		
			AmpPwrMimo += (INT16S)g_IRoSts->FwdCalPwr_Lte21_M[1];

			//Limit 계산 
			AmpLmtMain = 330;		//33dBm	
			AmpLmtMimo = 330;		//33dBm	

			// On , Off Mode Level
			
			if (OnOffLevelFlag == ENABLE)		// ON Check시는 SISO Path만 볼것.	
			{
				if (AmpPwrMain >= AmpLmtMain)
				{
					return TRUE;
				}
				else 
				{
					return FALSE;
				}
			}
			else								// OFF시는 SISO, MIMO 둘다 만족시
			{	
				if ((AmpPwrMain < AmpLmtMain) && (AmpPwrMimo < AmpLmtMimo))
				{
					return TRUE;
				}
				else
				{
					return FALSE;
				}
			}
		}
	}
	else if (Path == PAU_2G_LTE08_S_INX)
	{
		if ( (g_IRoSts->Lte08SisoUse == _USE) && (AmpUseFlagReturnFunc(PAU_LTE08_M_INX) == _USE) )
		{
			//Power 계산 

			AmpPwrMain =  (INT16S)g_IRoSts->FwdCalPwr_Lte08_S[0] *10L;		//계산값
			AmpPwrMain += (INT16S)g_IRoSts->FwdCalPwr_Lte08_S[1];

			AmpPwrMimo =  (INT16S)g_IRoSts->FwdPwr_Lte08_M[0] *10L;		//실측값
			AmpPwrMimo += (INT16S)g_IRoSts->FwdPwr_Lte08_M[1];

			//Limit 계산 
			AmpLmtMain = 330;		//33dBm
			AmpLmtMimo = 330;		//33dBm

			// On , Off Mode Level
			
			if (OnOffLevelFlag == ENABLE)		// ON Check시는 SISO Path만 볼것.	
			{
				if (AmpPwrMain >= AmpLmtMain)
				{
					return TRUE;
				}
				else 
				{
					return FALSE;
				}
			}
			else								// OFF시는 SISO, MIMO 둘다 만족시
			{	
				if ((AmpPwrMain < AmpLmtMain) && (AmpPwrMimo < AmpLmtMimo))
				{
					return TRUE;
				}
				else
				{
					return FALSE;
				}
			}
		}
	}
	else if (Path == PAU_LTE18_S_INX)
	{
		//////////LTE A SISO///////////////////////////////////////////////////////////////////////////////////////
		if ( (AmpUseFlagReturnFunc(PAU_LTE18_S_INX) == _USE) && (AmpUseFlagReturnFunc(PAU_LTE18_M_INX) == _USE) )
			
		{
			AmpPwrMain =  (INT16S)g_IRoSts->FwdPwr_Lte18_S[0] *10L;
			AmpPwrMain += (INT16S)g_IRoSts->FwdPwr_Lte18_S[1];

			AmpPwrMimo =  (INT16S)g_IRoSts->FwdPwr_Lte18_M[0] *10L;
			AmpPwrMimo += (INT16S)g_IRoSts->FwdPwr_Lte18_M[1];

			//Limit 계산 	
			AmpLmtMain = 360;
			AmpLmtMimo = 360;

			if (OnOffLevelFlag == ENABLE)			// ON Check시는 SISO Path만 볼것.	
			{
				if (AmpPwrMain >= AmpLmtMain)
				{
					return TRUE;
				}
				else 
				{
					return FALSE;
				}
			}
			else									// OFF시는 SISO, MIMO 둘다 만족시
			{	
				if ((AmpPwrMain < AmpLmtMain) && (AmpPwrMimo < AmpLmtMimo))
				{
					return TRUE;
				}
				else
				{
					return FALSE;
				}
			}

		}
	}
	else 
	{
		if ( (AmpUseFlagReturnFunc(PAU_LTE26_S_INX) == _USE) && (AmpUseFlagReturnFunc(PAU_LTE26_M_INX) == _USE) )
		{
			AmpPwrMain =  (INT16S)g_IRoSts->FwdPwr_Lte26_20M_10M_S[0] *10L;
			AmpPwrMain += (INT16S)g_IRoSts->FwdPwr_Lte26_20M_10M_S[1];

			AmpPwrMimo =  (INT16S)g_IRoSts->FwdPwr_Lte26_20M_10M_M[0] *10L;
			AmpPwrMimo += (INT16S)g_IRoSts->FwdPwr_Lte26_20M_10M_M[1];

			//Limit 계산 	
			AmpLmtMain = 378;
			AmpLmtMimo = 378;

			if (OnOffLevelFlag == ENABLE)			// ON Check시는 SISO Path만 볼것.	
			{
				if (AmpPwrMain >= AmpLmtMain)
				{
					return TRUE;
				}
				else 
				{
					return FALSE;
				}
			}
			else									// OFF시는 SISO, MIMO 둘다 만족시
			{	
				if ((AmpPwrMain < AmpLmtMain) && (AmpPwrMimo < AmpLmtMimo))
				{
					return TRUE;
				}
				else
				{
					return FALSE;
				}
			}

		}
	}
#endif


	return FALSE;

}

///////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////
#endif

#if 1

//////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////
// AMP STANDBY MODE
//////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////

INT8U AmpStandbyModeTimeCheck(void)
{
	INT32U StartTimeInforCnt = 0;
	INT32U EndTimeInforCnt = 0;
	INT8U  Ret = DISABLE;

	StartTimeInforCnt  = g_IRoSts->AmpStandbyModeStartTime[0] * 3600L; //시
	StartTimeInforCnt += g_IRoSts->AmpStandbyModeStartTime[1] * 60L;	//분

	EndTimeInforCnt    = g_IRoSts->AmpStandbyModeEndTime[0] * 3600L;	//시
	EndTimeInforCnt   += g_IRoSts->AmpStandbyModeEndTime[1] * 60L; 	//분

	if (StartTimeInforCnt < EndTimeInforCnt)
	{
		if ((StartTimeInforCnt <= g_SysSts->TimeInforCnt) &&
			(EndTimeInforCnt   >  g_SysSts->TimeInforCnt))
		{
			Ret = ENABLE;
		}
		else	//OFF
		{
			Ret = DISABLE;	
		}
	}
	else if (StartTimeInforCnt > EndTimeInforCnt)
	{
		if ((StartTimeInforCnt <= g_SysSts->TimeInforCnt) ||
			(EndTimeInforCnt   >  g_SysSts->TimeInforCnt))
		{
			Ret = ENABLE;
		}
		else	//SLEEP MODE OFF
		{
			Ret = DISABLE;	
		}
	}
	else		//SLEEP MODE OFF	// 시작 시 분과 정지 시분이 같을 경우. 
	{
		Ret = DISABLE;
	}

	return Ret;
}


#ifdef NEVER

					if ( (g_IRoSts->AmpStandbyModePath.PAU_LTE26_S == ENABLE) && 
						 (AmpUseFlagReturnFunc(PAU_LTE26_S_INX) == _USE) && 
						 (g_IRoSts->IRoAlm.FwdAmpOnOff_Lte26_S == ENABLE) )	
					{	
						g_SysSts->AmpSts.AmdStandbyAmpEnter[PAU_LTE26_S_INX]  = ENABLE;		
						//g_SysSts->AmpSts.AmpStandbyModeRvsAmpBpVal[PAU_LTE26_S_INX] = g_IRoSts->IRoAlm.DrvRvsAmpOnOff_Lte26_20M_S;		
						g_PauCtrl[PAU_LTE26_S_INX].Amp_Ctrl.FwdAmpOnOff = DISABLE;
						g_PauCtrl[PAU_LTE26_S_INX].Amp_TRxPath.Rx0PathEn = DISABLE;			
						g_PauCtrl[PAU_LTE26_S_INX].Amp_TRxPath.Rx1PathEn = DISABLE;			
						g_PauCtrl[PAU_LTE26_S_INX].Amp_Ctrl.Flag.FwdAmpOnOff = SET;
						g_PauCtrl[PAU_LTE26_S_INX].Amp_TRxPath.Flag.Rx0PathEn = SET;		//20M					
						g_PauCtrl[PAU_LTE26_S_INX].Amp_TRxPath.Flag.Rx1PathEn = SET;		//10M			
						EnterModeFlag = TRUE;
						g_SysSts->AmpSts.AmdStandbyAmpOnOffBp[PAU_LTE26_S_INX] = ENABLE;
						g_IRoSts->FwdAmpOffCase_Lte26_S = PauSleepMode;
						g_SysSts->AmpSts.AmpStandbyModeCurrAlarm[PAU_LTE26_S_INX] = 0xFF;	
					}
#endif /* NEVER */
void AmpStandByModeEnterChk(INT8U AmpInx, INT8U *EnterModeFlag)
{
#ifdef NEVER
	INT16U FwdAmpEepAddr = 0;
	INT16U Rvs0AmpEepAddr = 0;
	INT16U Rvs1AmpEepAddr = 0;
#endif /* NEVER */
	INT8U *AmpOffCause = NULL;
	INT8U  AmpOnOff = 0;
	INT8U  ModePath = 0;

	switch(AmpInx)
	{
		case PAU_WLTE21_S_INX:
			ModePath       	= g_IRoSts->AmpStandbyModePath.PAU_LTE21_S;
			AmpOnOff       	= g_SysSts->AmpSts.PauRealAmpOnOff[AmpInx];	//2020-06-05 20pncr		g_IRoSts->IRoAlm.FwdAmpOnOff_WLte21_S;
			AmpOffCause    	= &g_IRoSts->FwdAmpOffCase_WLte21_S;
			
#ifdef NEVER
			FwdAmpEepAddr  	= Bp_FwdAmpOnOff_WLte21_S;
			Rvs0AmpEepAddr 	= Bp_DrvRvsAmpOnOff_WLte21_S;
#endif /* NEVER */
		break;
		case PAU_2G_LTE08_S_INX:
			ModePath       	= g_IRoSts->AmpStandbyModePath.PAU_2G_LTE08_S;
			AmpOnOff       	= g_SysSts->AmpSts.PauRealAmpOnOff[AmpInx];	//2020-06-05 20pncr		g_IRoSts->IRoAlm.FwdAmpOnOff_2G_Lte08_S;
			AmpOffCause    	= &g_IRoSts->FwdAmpOffCase_2G_Lte08_S;
			
#ifdef NEVER
			FwdAmpEepAddr 	= Bp_FwdAmpOnOff_2G_Lte08_S;
			Rvs0AmpEepAddr 	= Bp_DrvRvsAmpOnOff_2G_Lte08_S;
#endif /* NEVER */
		break;
		case PAU_LTE18_S_INX:
			ModePath       	= g_IRoSts->AmpStandbyModePath.PAU_LTE18_S;
			AmpOnOff       	= g_SysSts->AmpSts.PauRealAmpOnOff[AmpInx];	//2020-06-05 20pncr		g_IRoSts->IRoAlm.FwdAmpOnOff_Lte18_S;
			AmpOffCause  	= &g_IRoSts->FwdAmpOffCase_Lte18_S;
			
#ifdef NEVER
			FwdAmpEepAddr 	= Bp_FwdAmpOnOff_Lte18_S;
			Rvs0AmpEepAddr	= Bp_DrvRvsAmpOnOff_Lte18_S;
#endif /* NEVER */
		break;		
		case PAU_LTE26_S_INX:
			ModePath       	= g_IRoSts->AmpStandbyModePath.PAU_LTE26_S;
			AmpOnOff       	= g_SysSts->AmpSts.PauRealAmpOnOff[AmpInx];	//2020-06-05 20pncr		g_IRoSts->IRoAlm.FwdAmpOnOff_Lte26_S;
			AmpOffCause  	= &g_IRoSts->FwdAmpOffCase_Lte26_S;
			
#ifdef NEVER
			FwdAmpEepAddr 	= Bp_FwdAmpOnOff_Lte26_S;
			Rvs0AmpEepAddr 	= Bp_DrvRvsAmpOnOff_Lte26_20M_S;
			Rvs1AmpEepAddr 	= Bp_DrvRvsAmpOnOff_Lte26_10M_S;
#endif /* NEVER */
		break;
		
		case PAU_WLTE21_M_INX:
			ModePath       	= g_IRoSts->AmpStandbyModePath.PAU_LTE21_M;
			AmpOnOff       	= g_SysSts->AmpSts.PauRealAmpOnOff[AmpInx];	//2020-06-05 20pncr		g_IRoSts->IRoAlm.FwdAmpOnOff_WLte21_M;
			AmpOffCause  	= &g_IRoSts->FwdAmpOffCase_WLte21_M;
			
#ifdef NEVER
			FwdAmpEepAddr 	= Bp_FwdAmpOnOff_WLte21_M;
			Rvs0AmpEepAddr 	= Bp_DrvRvsAmpOnOff_WLte21_M;
#endif /* NEVER */
		break;
		case PAU_LTE08_M_INX:
			ModePath       	= g_IRoSts->AmpStandbyModePath.PAU_LTE08_M;
			AmpOnOff       	= g_SysSts->AmpSts.PauRealAmpOnOff[AmpInx];	//2020-06-05 20pncr		g_IRoSts->IRoAlm.FwdAmpOnOff_Lte08_M;
			AmpOffCause  	= &g_IRoSts->FwdAmpOffCase_Lte08_M;
			
#ifdef NEVER
			FwdAmpEepAddr 	= Bp_FwdAmpOnOff_Lte08_M;
			Rvs0AmpEepAddr 	= Bp_DrvRvsAmpOnOff_Lte08_M;
#endif /* NEVER */
		break;	
		case PAU_LTE18_M_INX:
			ModePath       	= g_IRoSts->AmpStandbyModePath.PAU_LTE18_M;
			AmpOnOff       	= g_SysSts->AmpSts.PauRealAmpOnOff[AmpInx];	//2020-06-05 20pncr		g_IRoSts->IRoAlm.FwdAmpOnOff_Lte18_M;
			AmpOffCause  	= &g_IRoSts->FwdAmpOffCase_Lte18_M;
			
#ifdef NEVER
			FwdAmpEepAddr 	= Bp_FwdAmpOnOff_Lte18_M;
			Rvs0AmpEepAddr 	= Bp_DrvRvsAmpOnOff_Lte18_M;
#endif /* NEVER */
		break;		
		case PAU_LTE26_M_INX:
			ModePath       	= g_IRoSts->AmpStandbyModePath.PAU_LTE26_M;
			AmpOnOff       	= g_SysSts->AmpSts.PauRealAmpOnOff[AmpInx];	//2020-06-05 20pncr		g_IRoSts->IRoAlm.FwdAmpOnOff_Lte26_M;
			AmpOffCause  	= &g_IRoSts->FwdAmpOffCase_Lte26_M;
			
#ifdef NEVER
			FwdAmpEepAddr 	= Bp_FwdAmpOnOff_Lte26_M;
			Rvs0AmpEepAddr 	= Bp_DrvRvsAmpOnOff_Lte26_20M_M;
			Rvs1AmpEepAddr 	= Bp_DrvRvsAmpOnOff_Lte26_10M_M;		
#endif /* NEVER */
		break;
	
		default:
			if (DebugCheckFunc(DEBUG_3TH_AMP_ETC, DEBUG_2ND_TX_ENABLE)) fw_dbgf( D_PRO_CK, VT_RED "Amp Index[%d Error\n" VT_END, AmpInx);	
		break;
	}

	if ( (ModePath == ENABLE) && 
		 (AmpUseFlagReturnFunc(AmpInx) == _USE) && 
		 (AmpOnOff == ENABLE) )	
	{	
		//Data
		g_SysSts->AmpSts.AmdStandbyAmpEnter[AmpInx]  = ENABLE;		
		//g_SysSts->AmpSts.AmpStandbyModeRvsAmpBpVal[PAU_LTE26_S_INX] = g_IRoSts->IRoAlm.DrvRvsAmpOnOff_Lte26_20M_S;		
		g_PauCtrl[AmpInx].Amp_Ctrl.FwdAmpOnOff = DISABLE;
		g_PauCtrl[AmpInx].Amp_TRxPath.Rx0PathEn = DISABLE;			//2025 pncr 25-12-03	//2016-11-08
		//fw_dbgfl( D_COM_CK, VT_YELLOW "[%S] Rx Amp %d Ctrl 7\n" VT_END, Amp_str(AmpInx), g_PauCtrl[AmpInx].Amp_TRxPath.Rx0PathEn);		//26-01 test
		if ((AmpInx == PAU_LTE26_S_INX ) || (AmpInx == PAU_LTE26_M_INX )) g_PauCtrl[AmpInx].Amp_TRxPath.Rx1PathEn = DISABLE;			//2025 pncr 25-12-03	//2016-11-08	
		//Flag
		g_PauCtrl[AmpInx].Amp_Ctrl.Flag.FwdAmpOnOff = AmpUseFlagReturnFunc(AmpInx);
		g_PauCtrl[AmpInx].Amp_TRxPath.Flag.Rx0PathEn = AmpUseFlagReturnFunc(AmpInx);		//20M				//2025 pncr 25-12-03	//2016-11-08		
		if ((AmpInx == PAU_LTE26_S_INX ) || (AmpInx == PAU_LTE26_M_INX )) g_PauCtrl[AmpInx].Amp_TRxPath.Flag.Rx1PathEn = AmpUseFlagReturnFunc(AmpInx);		//10M		//2025 pncr 25-12-03	//2016-11-08		

		*EnterModeFlag = TRUE;
		g_SysSts->AmpSts.AmdStandbyAmpOnOffBp[AmpInx] = ENABLE;
		*AmpOffCause = PauAmpStandbyMode;		//2020-04-16 20pncr	PauSleepMode;
		g_SysSts->AmpSts.AmpStandbyModeCurrAlarm[AmpInx] = 0xFF;	
	}

}

void AmpStandByModeRecoveryChk(INT8U AmpInx, INT8U TimeOverChk)	//2020-06-05 20pncr		, INT8U AsmSchMode)	//2020-04-29 20pncr		
{
	INT16U FwdAmpEepAddr = 0;
	INT16U Rvs0AmpEepAddr = 0;		//2025 pncr 25-12-03	//2016-11-08	
	INT16U Rvs1AmpEepAddr = 0;		//2025 pncr 25-12-03	//2016-11-08	
	INT8U *AmpOffCause = NULL;
	INT8U  AmpOnOff = 0;
	INT8U  ModePath = 0;
	//AsmSchMode == ASM_SCH_ON_MODE : ASM SchMode, ASM_SCH_OFF_MODE = Old AmpStandbyMode	//2020-04-29 20pncr		

	switch(AmpInx)
	{
		case PAU_WLTE21_S_INX:
			ModePath       	= g_IRoSts->AmpStandbyModePath.PAU_LTE21_S;
			AmpOnOff       	= g_IRoSts->IRoAlm.FwdAmpOnOff_WLte21_S;
			AmpOffCause    	= &g_IRoSts->FwdAmpOffCase_WLte21_S;
			
			FwdAmpEepAddr  	= Bp_FwdAmpOnOff_WLte21_S;
			Rvs0AmpEepAddr 	= Bp_DrvRvsAmpOnOff_WLte21_S;		//2025 pncr 25-12-03	//2016-11-08	
		break;
		case PAU_2G_LTE08_S_INX:
			ModePath       	= g_IRoSts->AmpStandbyModePath.PAU_2G_LTE08_S;
			AmpOnOff       	= g_IRoSts->IRoAlm.FwdAmpOnOff_2G_Lte08_S;
			AmpOffCause    	= &g_IRoSts->FwdAmpOffCase_2G_Lte08_S;
			
			FwdAmpEepAddr 	= Bp_FwdAmpOnOff_2G_Lte08_S;
			Rvs0AmpEepAddr 	= Bp_DrvRvsAmpOnOff_2G_Lte08_S;		//2025 pncr 25-12-03	//2016-11-08	
		break;
		case PAU_LTE18_S_INX:
			ModePath       	= g_IRoSts->AmpStandbyModePath.PAU_LTE18_S;
			AmpOnOff       	= g_IRoSts->IRoAlm.FwdAmpOnOff_Lte18_S;
			AmpOffCause  	= &g_IRoSts->FwdAmpOffCase_Lte18_S;
			
			FwdAmpEepAddr 	= Bp_FwdAmpOnOff_Lte18_S;
			Rvs0AmpEepAddr	= Bp_DrvRvsAmpOnOff_Lte18_S;		//2025 pncr 25-12-03	//2016-11-08	
		break;		
		case PAU_LTE26_S_INX:
			ModePath       	= g_IRoSts->AmpStandbyModePath.PAU_LTE26_S;
			AmpOnOff       	= g_IRoSts->IRoAlm.FwdAmpOnOff_Lte26_S;
			AmpOffCause  	= &g_IRoSts->FwdAmpOffCase_Lte26_S;
			
			FwdAmpEepAddr 	= Bp_FwdAmpOnOff_Lte26_S;
			Rvs0AmpEepAddr 	= Bp_DrvRvsAmpOnOff_Lte26_20M_S;	//2025 pncr 25-12-03	//2016-11-08	
			Rvs1AmpEepAddr 	= Bp_DrvRvsAmpOnOff_Lte26_10M_S;	//2025 pncr 25-12-03	//2016-11-08	
		break;
		
		case PAU_WLTE21_M_INX:
			ModePath       	= g_IRoSts->AmpStandbyModePath.PAU_LTE21_M;
			AmpOnOff       	= g_IRoSts->IRoAlm.FwdAmpOnOff_WLte21_M;
			AmpOffCause  	= &g_IRoSts->FwdAmpOffCase_WLte21_M;
			
			FwdAmpEepAddr 	= Bp_FwdAmpOnOff_WLte21_M;
			Rvs0AmpEepAddr 	= Bp_DrvRvsAmpOnOff_WLte21_M;	//2025 pncr 25-12-03	//2016-11-08	
		break;
		case PAU_LTE08_M_INX:
			ModePath       	= g_IRoSts->AmpStandbyModePath.PAU_LTE08_M;
			AmpOnOff       	= g_IRoSts->IRoAlm.FwdAmpOnOff_Lte08_M;
			AmpOffCause  	= &g_IRoSts->FwdAmpOffCase_Lte08_M;
			
			FwdAmpEepAddr 	= Bp_FwdAmpOnOff_Lte08_M;
			Rvs0AmpEepAddr 	= Bp_DrvRvsAmpOnOff_Lte08_M;	//2025 pncr 25-12-03	//2016-11-08	
		break;	
		case PAU_LTE18_M_INX:
			ModePath       	= g_IRoSts->AmpStandbyModePath.PAU_LTE18_M;
			AmpOnOff       	= g_IRoSts->IRoAlm.FwdAmpOnOff_Lte18_M;
			AmpOffCause  	= &g_IRoSts->FwdAmpOffCase_Lte18_M;
			
			FwdAmpEepAddr 	= Bp_FwdAmpOnOff_Lte18_M;
			Rvs0AmpEepAddr 	= Bp_DrvRvsAmpOnOff_Lte18_M;	//2025 pncr 25-12-03	//2016-11-08	
		break;		
		case PAU_LTE26_M_INX:
			ModePath       	= g_IRoSts->AmpStandbyModePath.PAU_LTE26_M;
			AmpOnOff       	= g_IRoSts->IRoAlm.FwdAmpOnOff_Lte26_M;
			AmpOffCause  	= &g_IRoSts->FwdAmpOffCase_Lte26_M;
			
			FwdAmpEepAddr 	= Bp_FwdAmpOnOff_Lte26_M;
			Rvs0AmpEepAddr 	= Bp_DrvRvsAmpOnOff_Lte26_20M_M;	//2025 pncr 25-12-03	//2016-11-08	
			Rvs1AmpEepAddr 	= Bp_DrvRvsAmpOnOff_Lte26_10M_M;	//2025 pncr 25-12-03	//2016-11-08			
		break;
	
		default:
			if (DebugCheckFunc(DEBUG_3TH_AMP_ETC, DEBUG_2ND_TX_ENABLE)) fw_dbgf( D_PRO_CK, VT_RED "Amp Index[%d Error\n" VT_END, AmpInx);	
		break;
	}

	if (TimeOverChk == TRUE)
	{
		if ((ModePath == ENABLE) &&
		    (AmpUseFlagReturnFunc(AmpInx) == _USE) && (Get_CellSleepModeStep(AmpInx) == FALSE) )	//2020-06-05 20pncr
		{
			//FWD
			if (Pd_Dig_Alm_Check() == NORMAL) g_PauCtrl[AmpInx].Amp_Ctrl.FwdAmpOnOff = ReadEEprom(FwdAmpEepAddr);		
			if (Pd_Dig_Alm_Check() == NORMAL) g_PauCtrl[AmpInx].Amp_Ctrl.Flag.FwdAmpOnOff = AmpUseFlagReturnFunc(AmpInx);								

			//RVS	//2025 pncr 25-12-03
			if ((AmpInx == PAU_LTE26_S_INX ) || (AmpInx == PAU_LTE26_M_INX ))
			{
				//20M
				if ( (g_IRoSts->BandSelect_Lte26 == LTE26_BANDSEL_20M_10M) || (g_IRoSts->BandSelect_Lte26 == LTE26_BANDSEL_20M) )
				{
					g_PauCtrl[AmpInx].Amp_TRxPath.Rx0PathEn = AmpEepRomRead(Rvs0AmpEepAddr);																
					g_PauCtrl[AmpInx].Amp_TRxPath.Flag.Rx0PathEn = AmpUseFlagReturnFunc(AmpInx);															
				}
				//10M
				if ( (g_IRoSts->BandSelect_Lte26 == LTE26_BANDSEL_20M_10M) || (g_IRoSts->BandSelect_Lte26 == LTE26_BANDSEL_10M) )
				{
					g_PauCtrl[AmpInx].Amp_TRxPath.Rx1PathEn = AmpEepRomRead(Rvs1AmpEepAddr);						
					g_PauCtrl[AmpInx].Amp_TRxPath.Flag.Rx1PathEn = AmpUseFlagReturnFunc(AmpInx);	
				}
			}
			else
			{
				g_PauCtrl[AmpInx].Amp_TRxPath.Rx0PathEn = AmpEepRomRead(Rvs0AmpEepAddr);																	
				g_PauCtrl[AmpInx].Amp_TRxPath.Flag.Rx0PathEn = AmpUseFlagReturnFunc(AmpInx);		
				//fw_dbgfl( D_COM_CK, VT_YELLOW "[%S] Rx Amp %d Ctrl 8\n" VT_END, Amp_str(AmpInx), g_PauCtrl[AmpInx].Amp_TRxPath.Rx0PathEn);		//26-01 test
			}			
		}
	}
	else
	{
		//2020-06-05 20pncr		
		if  ( (((ModePath != ENABLE) && (g_SysSts->AmpSts.AmdStandbyAmpOnOffBp[AmpInx] == ENABLE)) ||
		      (AmpRecoverySumAlarmCheck(FALSE, TRUE) == ALARM) ) &&	
		       (Get_CellSleepModeStep(AmpInx) == FALSE))	//2020-06-05 20pncr	
		{
#if 1	//2025 pncr 25-12-03

			//FWD 	//2025 pncr 25-12-03
			if (Pd_Dig_Alm_Check() == NORMAL) g_PauCtrl[AmpInx].Amp_Ctrl.FwdAmpOnOff = ReadEEprom(FwdAmpEepAddr);		
			if (Pd_Dig_Alm_Check() == NORMAL) g_PauCtrl[AmpInx].Amp_Ctrl.Flag.FwdAmpOnOff = AmpUseFlagReturnFunc(AmpInx);							

			//RVS	//2025 pncr 25-12-03
			if ((AmpInx == PAU_LTE26_S_INX ) || (AmpInx == PAU_LTE26_M_INX ))
			{
				//20M
				if ( (g_IRoSts->BandSelect_Lte26 == LTE26_BANDSEL_20M_10M) || (g_IRoSts->BandSelect_Lte26 == LTE26_BANDSEL_20M) )
				{
					g_PauCtrl[AmpInx].Amp_TRxPath.Rx0PathEn = AmpEepRomRead(Rvs0AmpEepAddr);																//2025 pncr 25-12-03	//2016-11-08
					g_PauCtrl[AmpInx].Amp_TRxPath.Flag.Rx0PathEn = AmpUseFlagReturnFunc(AmpInx);															//2025 pncr 25-12-03	//2016-11-08
				}
				//10M
				if ( (g_IRoSts->BandSelect_Lte26 == LTE26_BANDSEL_20M_10M) || (g_IRoSts->BandSelect_Lte26 == LTE26_BANDSEL_10M) )
				{
					g_PauCtrl[AmpInx].Amp_TRxPath.Rx1PathEn = AmpEepRomRead(Rvs1AmpEepAddr);						
					g_PauCtrl[AmpInx].Amp_TRxPath.Flag.Rx1PathEn = AmpUseFlagReturnFunc(AmpInx);	
				}
			}
			else
			{
				g_PauCtrl[AmpInx].Amp_TRxPath.Rx0PathEn = AmpEepRomRead(Rvs0AmpEepAddr);																	//2025 pncr 25-12-03	//2016-11-08
				g_PauCtrl[AmpInx].Amp_TRxPath.Flag.Rx0PathEn = AmpUseFlagReturnFunc(AmpInx);																//2025 pncr 25-12-03	//2016-11-08
				//fw_dbgfl( D_COM_CK, VT_YELLOW "[%S] Rx Amp %d Ctrl 9\n" VT_END, Amp_str(AmpInx), g_PauCtrl[AmpInx].Amp_TRxPath.Rx0PathEn);		//26-01 test
			}
			
			g_SysSts->AmpSts.AmdStandbyAmpOnOffBp[AmpInx] = DISABLE;
			sys_sleep(800);	//2016-10-12
			g_SysSts->AmpSts.AmdStandbyAmpEnter[AmpInx]  = DISABLE;		

#else
			if (Pd_Dig_Alm_Check() == NORMAL) g_PauCtrl[AmpInx].Amp_Ctrl.FwdAmpOnOff = ReadEEprom(FwdAmpEepAddr);		
			g_PauCtrl[AmpInx].Amp_TRxPath.Rx0PathEn = ReadEEprom(Rvs0AmpEepAddr);																			//2025 pncr 25-12-03	//2016-11-08
			if ((AmpInx == PAU_LTE26_S_INX ) || (AmpInx == PAU_LTE26_M_INX )) g_PauCtrl[AmpInx].Amp_TRxPath.Rx1PathEn = ReadEEprom(Rvs1AmpEepAddr);			//2025 pncr 25-12-03	//2016-11-08

			if (Pd_Dig_Alm_Check() == NORMAL) g_PauCtrl[AmpInx].Amp_Ctrl.Flag.FwdAmpOnOff = AmpUseFlagReturnFunc(AmpInx);							
			g_PauCtrl[AmpInx].Amp_TRxPath.Flag.Rx0PathEn = AmpUseFlagReturnFunc(AmpInx);;																	//2025 pncr 25-12-03	//2016-11-08
			if ((AmpInx == PAU_LTE26_S_INX ) || (AmpInx == PAU_LTE26_M_INX )) g_PauCtrl[AmpInx].Amp_TRxPath.Flag.Rx1PathEn = AmpUseFlagReturnFunc(AmpInx);	//2025 pncr 25-12-03	//2016-11-08
			
			g_SysSts->AmpSts.AmdStandbyAmpOnOffBp[AmpInx] = DISABLE;
			sys_sleep(800);	//2016-10-12
			g_SysSts->AmpSts.AmdStandbyAmpEnter[AmpInx]  = DISABLE;		
#endif /* NEVER */


			
		}
		//2020-06-05 20pncr		
		else if ( ((ModePath == ENABLE) && (AmpUseFlagReturnFunc(AmpInx) == _USE) && 
				  (AmpOnOff == ENABLE)) && (AmpRecoverySumAlarmCheck(FALSE, TRUE) == NORMAL) &&
				  (Get_CellSleepModeStep(AmpInx) == FALSE))	//2020-06-05 20pncr		//2020-04-29 20pncr		) == NORMAL) )	
		{	
			g_SysSts->AmpSts.AmdStandbyAmpEnter[AmpInx] = ENABLE;		
			g_PauCtrl[AmpInx].Amp_Ctrl.FwdAmpOnOff = DISABLE;
			g_PauCtrl[AmpInx].Amp_TRxPath.Rx0PathEn = DISABLE;																									//2025 pncr 25-12-03	//2016-11-08
			//fw_dbgfl( D_COM_CK, VT_YELLOW "[%S] Rx Amp %d Ctrl 10\n" VT_END, Amp_str(AmpInx), g_PauCtrl[AmpInx].Amp_TRxPath.Rx0PathEn);		//26-01 test
			if ((AmpInx == PAU_LTE26_S_INX ) || (AmpInx == PAU_LTE26_M_INX )) g_PauCtrl[AmpInx].Amp_TRxPath.Rx1PathEn = DISABLE;								//2025 pncr 25-12-03	//2016-11-08

			g_PauCtrl[AmpInx].Amp_Ctrl.Flag.FwdAmpOnOff = AmpUseFlagReturnFunc(AmpInx);
			g_PauCtrl[AmpInx].Amp_TRxPath.Flag.Rx0PathEn = AmpUseFlagReturnFunc(AmpInx);																		//2025 pncr 25-12-03	//2016-11-08
			if ((AmpInx == PAU_LTE26_S_INX ) || (AmpInx == PAU_LTE26_M_INX )) g_PauCtrl[AmpInx].Amp_TRxPath.Flag.Rx1PathEn = AmpUseFlagReturnFunc(AmpInx);		//2025 pncr 25-12-03	//2016-11-08
			
			//*EnterModeFlag = TRUE;
			g_SysSts->AmpSts.AmdStandbyAmpOnOffBp[AmpInx] = ENABLE;
			*AmpOffCause = PauAmpStandbyMode;		//2020-04-16 20pncr	PauSleepMode;
		}
	}

	
	//2019-05-26 AMP,Mimo Standby mode
	if (DebugCheckFunc(DEBUG_3TH_AMP_STANDBYMODE, DEBUG_2ND_TX_ENABLE))
	{
		fw_dbgf( D_COM_CK, VT_CYAN "AmpInx[%d], TimeOverChk[%d], ModePath[%d], AmdStandbyAmpOnOffBp[%d], AmpRecoverySumAlarmCheck[%d], AmpOnOff[%d], AmpUse[%d]\n" VT_END, AmpInx, 
								TimeOverChk, ModePath, g_SysSts->AmpSts.AmdStandbyAmpOnOffBp[AmpInx], AmpRecoverySumAlarmCheck(FALSE, TRUE), AmpOnOff, AmpUseFlagReturnFunc(AmpInx));	//2020-06-05 20pncr	//2020-04-29 20pncr		
	}
}


void AmpStandbyMode(INT8U *Step)
{
	// 복구 시 : SVC 수중인 FWD, RVS AMP OFF가 한 Path라도 발생 하면 Standby Mode 다 빠져 나옴.
	// 진입 시 : AMP Standby Mode 미적용 Path(SVS Path)에 AMP 알람 존재 시 Mode 미 진입
	INT8U EnterModeFlag = FALSE;
	INT8U i = 0;
	INT8U TplAtt0dBChkFlag = TRUE;	//2019-05-26 AMP,Mimo Standby mode
	INT8U TplAtt20dBChkFlag = TRUE;	//2019-05-26 AMP,Mimo Standby mode
	INT8U MainAtt[PAU_MAX] = {ATTN_0DB,};		//2020-06-05 20pncr
	INT8U PathMode[PAU_MAX] = {DISABLE,};		//2020-06-05 20pncr
	INT8U ModeOff = DISABLE;		//2020-06-05 20pncr
	INT8U RunTime = DISABLE;		//2020-06-05 20pncr
//	INT8U AmpInx = 0;		
	// 1Sec Check

	//USART1Printf("GreenModeRet[%d]\n",GreenModeRet);
	if( getcalctimer(g_SysSts->TimerSts.TimerAmpStandByMode) >= Time1Sec )
	{
		g_SysSts->TimerSts.TimerAmpStandByMode = get_tickcount();
	}
	else return;

	

	//fw_dbgf( D_COM_CK, VT_YELLOW "BroadcastTimeRecvFlag[%d] \n" VT_END, g_SysSts->BroadSts.BroadcastTimeRecvFlag);


	if (g_SysSts->BroadSts.BroadcastTimeRecvFlag != TRUE)	return;		// 한번이라도 시간 정보 받아야함.
	if (g_SysSts->BroadSts.ValidBroadcastTimeRecvFlag != TRUE)	return;		// 한번이라도 시간 정보 받아야함.

	//fw_dbgf( D_COM_CK, VT_YELLOW "InitSetFlag [%d][%d][%d][%d] \n" VT_END, g_AmpPtr[PAU_WLTE21_S_INDEX].InitSetFlag
	//																	 , g_AmpPtr[PAU_WLTE21_M_INDEX].InitSetFlag
	/////																	 , g_AmpPtr[PAU_LTE4TH_S_INDEX].InitSetFlag
	//																	 , g_AmpPtr[PAU_LTE4TH_M_INDEX].InitSetFlag);

	//Amp 초기 설정 후, amp 사용유무 상관 없음.
	if (GetiRoRcuType() == __MiBOS_IRO_MIMO)
	{
		if ( (g_AmpPtr[PAU_WLTE21_S_INX].InitSetFlag != TRUE)   || (g_AmpPtr[PAU_WLTE21_M_INX].InitSetFlag != TRUE) || 
	 		 (g_AmpPtr[PAU_2G_LTE08_S_INX].InitSetFlag != TRUE) || (g_AmpPtr[PAU_LTE08_M_INX].InitSetFlag != TRUE)  ||
	 		 (g_AmpPtr[PAU_LTE18_S_INX].InitSetFlag != TRUE)    || (g_AmpPtr[PAU_LTE18_M_INX].InitSetFlag != TRUE)  ||
	 		 (g_AmpPtr[PAU_LTE26_S_INX].InitSetFlag != TRUE)    || (g_AmpPtr[PAU_LTE26_M_INX].InitSetFlag != TRUE)  )
		{
			return;
		}

		if ( (g_AmpPtr[PAU_WLTE21_S_INX].InitSetCnt < 10)   || (g_AmpPtr[PAU_WLTE21_M_INX].InitSetCnt < 10) ||			//10Sec
			 (g_AmpPtr[PAU_2G_LTE08_S_INX].InitSetCnt < 10) || (g_AmpPtr[PAU_LTE08_M_INX].InitSetCnt < 10)  ||
			 (g_AmpPtr[PAU_LTE18_S_INX].InitSetCnt < 10)    || (g_AmpPtr[PAU_LTE18_M_INX].InitSetCnt < 10)  ||
			 (g_AmpPtr[PAU_LTE26_S_INX].InitSetCnt < 10)    || (g_AmpPtr[PAU_LTE26_M_INX].InitSetCnt < 10)  )
		{
			return;
		}
	}
	else	//Siso
	{
		if ( (g_AmpPtr[PAU_WLTE21_S_INX].InitSetFlag != TRUE)   ||
	 		 (g_AmpPtr[PAU_2G_LTE08_S_INX].InitSetFlag != TRUE) ||
	 		 (g_AmpPtr[PAU_LTE18_S_INX].InitSetFlag != TRUE)    ||
	 		 (g_AmpPtr[PAU_LTE26_S_INX].InitSetFlag != TRUE)    )
		{
			return;
		}

		if ( (g_AmpPtr[PAU_WLTE21_S_INX].InitSetCnt < 10)   ||			//10Sec
			 (g_AmpPtr[PAU_2G_LTE08_S_INX].InitSetCnt < 10) ||
			 (g_AmpPtr[PAU_LTE18_S_INX].InitSetCnt < 10)    ||
			 (g_AmpPtr[PAU_LTE26_S_INX].InitSetCnt < 10)    )
		{
			return;
		}
	}
	 
#if 1	//2020-06-05 20pncr
	if (g_IRoSts->AmpStandbyModeOnOff == ENABLE)		
	{
		ModeOff = ENABLE;
		RunTime = AmpStandbyModeTimeCheck();
	}
	else if (g_IRoSts->AsmMultiSch.ModeOnOff == ENABLE) 		
	{
		ModeOff = ENABLE;
		RunTime = AsmSchRunTimeCheck();
	}
	else
	{
		ModeOff = DISABLE;
		RunTime = DISABLE;
	}
#endif /* NEVER */




	//fw_dbgf( D_COM_CK, VT_YELLOW "AmpStandbyModeOnOff[%d] \n" VT_END, g_IRoSts->AmpStandbyModeOnOff);

	if (ModeOff == ENABLE)		//20020-06-05 20pncr	if (g_IRoSts->AmpStandbyModeOnOff == ENABLE)
	{
		if (g_SysSts->AmpSts.currAmpStandbyModeOnOff != ModeOff)		//20020-06-05 20pncr	g_IRoSts->AmpStandbyModeOnOff)
		{
			g_SysSts->AmpSts.currAmpStandbyModeOnOff  = ModeOff;		//20020-06-05 20pncr	g_IRoSts->AmpStandbyModeOnOff;
		}

		//2016-07-03
		if (g_SysSts->AmpSts.CurAmpStandbyModeTime != RunTime)	//20020-06-05 20pncr	AmpStandbyModeTimeCheck())
		{
			g_SysSts->AmpSts.CurAmpStandbyModeTime = RunTime;	//20020-06-05 20pncr	AmpStandbyModeTimeCheck();

			if (RunTime == DISABLE)		//20020-06-05 20pncr		if (AmpStandbyModeTimeCheck() == DISABLE)	//시간 종료.
			{
				g_SysSts->AmpSts.AmpStandbyModeOneTimeEnterFlag = FALSE;
			}
			else
			{
				g_SysSts->AmpSts.AmpStandbyModeOneTimeEnterFlag = TRUE;
			}
		}
		//


#if 1	//2019-07-08
		//if (*Step >= AMP_STANDBY_MODE_AMP_OFF)
		//{
							 
			g_SysSts->AmpSts.AmpStandbyModeEmergencyClearAvgPwr[PAU_WLTE21_S_INX]
				= AmpStandbyModePwrAvgFunc(PAU_WLTE21_S_INX, (INT8U *)&g_IRoSts->FwdPwr_WLte21_S);	//2020-06-05 20pncr	, (INT8U *)&g_SysSts->AmpSts.AmpStandbyModeEmergencyClearPwrAvg[PAU_WLTE21_S_INX][0], 
												   //2020-06-03 20pncr	&g_SysSts->AmpSts.AmpStandbyModeEmergencyClearPwrAvgVal[PAU_WLTE21_S_INX]);

			g_SysSts->AmpSts.AmpStandbyModeEmergencyClearAvgPwr[PAU_LTE26_S_INX]
				= AmpStandbyModePwrAvgFunc(PAU_LTE26_S_INX, (INT8U *)&g_IRoSts->FwdPwr_Lte26_20M_10M_S);	//2020-06-05 20pncr	, (INT8U *)&g_SysSts->AmpSts.AmpStandbyModeEmergencyClearPwrAvg[PAU_LTE26_S_INX][0], 
												   //2020-06-03 20pncr	&g_SysSts->AmpSts.AmpStandbyModeEmergencyClearPwrAvgVal[PAU_LTE26_S_INX]);
			
			g_SysSts->AmpSts.AmpStandbyModeEmergencyClearAvgPwr[PAU_2G_LTE08_S_INX]
				= AmpStandbyModePwrAvgFunc(PAU_2G_LTE08_S_INX, (INT8U *)&g_IRoSts->FwdPwr_2G_Lte08_S);	//2020-06-05 20pncr	, (INT8U *)&g_SysSts->AmpSts.AmpStandbyModeEmergencyClearPwrAvg[PAU_2G_LTE08_S_INX][0], 
												   //2020-06-03 20pncr	&g_SysSts->AmpSts.AmpStandbyModeEmergencyClearPwrAvgVal[PAU_2G_LTE08_S_INX]);
			
			g_SysSts->AmpSts.AmpStandbyModeEmergencyClearAvgPwr[PAU_LTE18_S_INX]
				= AmpStandbyModePwrAvgFunc(PAU_LTE18_S_INX, (INT8U *)&g_IRoSts->FwdPwr_Lte18_S);	//2020-06-05 20pncr	, (INT8U *)&g_SysSts->AmpSts.AmpStandbyModeEmergencyClearPwrAvg[PAU_LTE18_S_INX][0], 
												   //2020-06-03 20pncr	&g_SysSts->AmpSts.AmpStandbyModeEmergencyClearPwrAvgVal[PAU_LTE18_S_INX]);

			if (GetiRoRcuType() == __MiBOS_IRO_MIMO)
			{
				g_SysSts->AmpSts.AmpStandbyModeEmergencyClearAvgPwr[PAU_WLTE21_M_INX]
					= AmpStandbyModePwrAvgFunc(PAU_WLTE21_M_INX, (INT8U *)&g_IRoSts->FwdPwr_WLte21_M);	//2020-06-05 20pncr	, (INT8U *)&g_SysSts->AmpSts.AmpStandbyModeEmergencyClearPwrAvg[PAU_WLTE21_M_INX][0], 
													   //2020-06-03 20pncr	&g_SysSts->AmpSts.AmpStandbyModeEmergencyClearPwrAvgVal[PAU_WLTE21_M_INX]);

				g_SysSts->AmpSts.AmpStandbyModeEmergencyClearAvgPwr[PAU_LTE26_M_INX]
					= AmpStandbyModePwrAvgFunc(PAU_LTE26_M_INX, (INT8U *)&g_IRoSts->FwdPwr_Lte26_20M_10M_M);	//2020-06-05 20pncr	, (INT8U *)&g_SysSts->AmpSts.AmpStandbyModeEmergencyClearPwrAvg[PAU_LTE26_M_INX][0], 
													   //2020-06-03 20pncr	&g_SysSts->AmpSts.AmpStandbyModeEmergencyClearPwrAvgVal[PAU_LTE26_M_INX]);
				
				g_SysSts->AmpSts.AmpStandbyModeEmergencyClearAvgPwr[PAU_LTE08_M_INX]
					= AmpStandbyModePwrAvgFunc(PAU_LTE08_M_INX, (INT8U *)&g_IRoSts->FwdPwr_Lte08_M);	//2020-06-05 20pncr	, (INT8U *)&g_SysSts->AmpSts.AmpStandbyModeEmergencyClearPwrAvg[PAU_LTE08_M_INX][0], 
													   //2020-06-03 20pncr	&g_SysSts->AmpSts.AmpStandbyModeEmergencyClearPwrAvgVal[PAU_LTE08_M_INX]);
				
				g_SysSts->AmpSts.AmpStandbyModeEmergencyClearAvgPwr[PAU_LTE18_M_INX]
					= AmpStandbyModePwrAvgFunc(PAU_LTE18_M_INX, (INT8U *)&g_IRoSts->FwdPwr_Lte18_M);	//2020-06-05 20pncr	, (INT8U *)&g_SysSts->AmpSts.AmpStandbyModeEmergencyClearPwrAvg[PAU_LTE18_M_INX][0], 
													   //2020-06-03 20pncr	&g_SysSts->AmpSts.AmpStandbyModeEmergencyClearPwrAvgVal[PAU_LTE18_M_INX]);
			}
		//}
		//else
		//{
		//	g_SysSts->AmpSts.AmpStandbyModeEmergencyClearAvgPwr[PAU_WLTE21_S_INX] = 0;		//Clear
		//	g_SysSts->AmpSts.AmpStandbyModeEmergencyClearAvgPwr[PAU_LTE26_S_INX] = 0;		//Clear
		//	g_SysSts->AmpSts.AmpStandbyModeEmergencyClearAvgPwr[PAU_2G_LTE08_S_INX] = 0;	//Clear
		//	g_SysSts->AmpSts.AmpStandbyModeEmergencyClearAvgPwr[PAU_LTE18_S_INX] = 0;		//Clear
		//	g_SysSts->AmpSts.AmpStandbyModeEmergencyClearAvgPwr[PAU_WLTE21_M_INX] = 0;		//Clear
		//	g_SysSts->AmpSts.AmpStandbyModeEmergencyClearAvgPwr[PAU_LTE26_M_INX] = 0;		//Clear
		//	g_SysSts->AmpSts.AmpStandbyModeEmergencyClearAvgPwr[PAU_LTE08_M_INX] = 0;		//Clear
		//	g_SysSts->AmpSts.AmpStandbyModeEmergencyClearAvgPwr[PAU_LTE18_M_INX] = 0;		//Clear
		//}
#endif /* NEVER */


		if (DebugCheckFunc(DEBUG_3TH_AMP_STANDBYMODE, DEBUG_2ND_TX_ENABLE))
		{
			//2020-06-05 20pncr
			fw_dbgf( D_COM_CK, VT_YELLOW "Step[%d], AmpStandbyModeTimeCheck[%d, BattExtModeStep[%d], MimoStandbyModeSts[%d], AmpStandbyModeOneTimeEnterFlag[%d]\n" VT_END, *Step, RunTime,
											g_SysSts->AmpSts.BattExtModeStep, g_IRoSts->MimoStandbyModeSts, g_SysSts->AmpSts.AmpStandbyModeOneTimeEnterFlag);
			//2020-06-05 20pncr
			fw_dbgf( D_COM_CK, VT_GREEN "Sum Alarm[%d, %d] pd,dig Alm[%d]\n" VT_END, 	AmpRecoverySumAlarmCheck(TRUE, FALSE), 
																						AmpRecoverySumAlarmCheck(FALSE, FALSE), Pd_Dig_Alm_Check());	//2020-04-29 20pncr		
			//2019-05-26 AMP,Mimo Standby mode
			fw_dbgf( D_COM_CK, VT_MAGENTA "Step[%d], AmpStandbyModeTplAttn[%d,%d,%d,%d,%d,%d,%d,%d]\n" VT_END, *Step, 
									g_SysSts->AmpSts.AmpStandbyModeTplAttn[PAU_WLTE21_S_INX], g_SysSts->AmpSts.AmpStandbyModeTplAttn[PAU_2G_LTE08_S_INX], 
									g_SysSts->AmpSts.AmpStandbyModeTplAttn[PAU_LTE18_S_INX],  g_SysSts->AmpSts.AmpStandbyModeTplAttn[PAU_LTE26_S_INX], 
									g_SysSts->AmpSts.AmpStandbyModeTplAttn[PAU_WLTE21_M_INX], g_SysSts->AmpSts.AmpStandbyModeTplAttn[PAU_LTE08_M_INX], 
									g_SysSts->AmpSts.AmpStandbyModeTplAttn[PAU_LTE18_M_INX],  g_SysSts->AmpSts.AmpStandbyModeTplAttn[PAU_LTE26_M_INX]);

			fw_dbgf( D_COM_CK, VT_CYAN "AVG Pwr[%d,%d,%d,%d,%d,%d,%d,%d] Cnt[%d,%d,%d,%d,%d,%d,%d,%d]\n" VT_END, 
																		g_SysSts->AmpSts.AmpStandbyModeEmergencyClearAvgPwr[PAU_WLTE21_S_INX], 
																		g_SysSts->AmpSts.AmpStandbyModeEmergencyClearAvgPwr[PAU_LTE26_S_INX], 
																		g_SysSts->AmpSts.AmpStandbyModeEmergencyClearAvgPwr[PAU_2G_LTE08_S_INX], 
																		g_SysSts->AmpSts.AmpStandbyModeEmergencyClearAvgPwr[PAU_LTE18_S_INX],
																		g_SysSts->AmpSts.AmpStandbyModeEmergencyClearAvgPwr[PAU_WLTE21_M_INX], 
																		g_SysSts->AmpSts.AmpStandbyModeEmergencyClearAvgPwr[PAU_LTE26_M_INX], 
																		g_SysSts->AmpSts.AmpStandbyModeEmergencyClearAvgPwr[PAU_LTE08_M_INX], 
																		g_SysSts->AmpSts.AmpStandbyModeEmergencyClearAvgPwr[PAU_LTE18_M_INX],
																		g_SysSts->AmpSts.AmpStandbyModeEmergencyClearPwrAvgCnt[PAU_WLTE21_S_INX], 
																		g_SysSts->AmpSts.AmpStandbyModeEmergencyClearPwrAvgCnt[PAU_LTE26_S_INX], 
																		g_SysSts->AmpSts.AmpStandbyModeEmergencyClearPwrAvgCnt[PAU_2G_LTE08_S_INX], 
																		g_SysSts->AmpSts.AmpStandbyModeEmergencyClearPwrAvgCnt[PAU_LTE18_S_INX],
																		g_SysSts->AmpSts.AmpStandbyModeEmergencyClearPwrAvgCnt[PAU_WLTE21_M_INX], 
																		g_SysSts->AmpSts.AmpStandbyModeEmergencyClearPwrAvgCnt[PAU_LTE26_M_INX], 
																		g_SysSts->AmpSts.AmpStandbyModeEmergencyClearPwrAvgCnt[PAU_LTE08_M_INX], 
																		g_SysSts->AmpSts.AmpStandbyModeEmergencyClearPwrAvgCnt[PAU_LTE18_M_INX]);
		}

		
		
		switch(*Step)
		{
			case AMP_STANDBY_MODE_INIT_CHECK:
			{
				//2020-06-05 20pncr
				if ((g_SysSts->AmpSts.BattExtModeStep == BATT_AC_ALM_CHECK) && (RunTime == ENABLE) && (g_IRoSts->MimoStandbyModeSts != ENABLE) &&
					(AmpRecoverySumAlarmCheck(TRUE, FALSE) == NORMAL) && (g_SysSts->AmpSts.AmpStandbyModeOneTimeEnterFlag == TRUE) )	//2020-04-29 20pncr			//2016-07-03
				{
					//OSTimeDly(3000);

					if (++g_SysSts->AmpSts.AmdStandbyModeFirstCnt > 6)//5)		//2019-05-26 AMP,Mimo Standby mode	10)
					{
							
						g_SysSts->AmpSts.AmdStandbyModeFirstCnt = 0;
						*Step = AMP_STANDBY_MODE_ENTER_TIME_CHECK;//AMP_STANDBY_MODE_ENTER_TIME_CHECK;
					}
				}
				else g_SysSts->AmpSts.AmdStandbyModeFirstCnt = 0;
				
//2020-06-05 20pncr				if (g_IRoSts->AsmMultiSch.ModeOnOff != ENABLE)	//2020-05-06 20pncr
					g_IRoSts->AmpStandbyModeSts = DISABLE;	//2016-07-05

				g_SysSts->AmpSts.AmpStandbyModeSumAlmCnt = 0; 	//Clear

				for ( i = 0; i < PAU_MAX; i++)	//2020-06-02 20pncr
				{
						 if (g_SysSts->AmpSts.AmpStandbyModeTplAttn[i] >= ATTN_1DB) g_SysSts->AmpSts.AmpStandbyModeTplAttn[i] -= ATTN_1DB;
					else if (g_SysSts->AmpSts.AmpStandbyModeTplAttn[i] >  ATTN_0DB)	g_SysSts->AmpSts.AmpStandbyModeTplAttn[i]--;		//0.5
				}					
			}
			break;

			case AMP_STANDBY_MODE_ENTER_TIME_CHECK:
			{
				//2020-06-05 20pncr
				if ((g_SysSts->AmpSts.BattExtModeStep == BATT_AC_ALM_CHECK) && (RunTime == ENABLE) && (g_IRoSts->MimoStandbyModeSts != ENABLE) &&
					(AmpRecoverySumAlarmCheck(TRUE, FALSE) == NORMAL) && (g_SysSts->AmpSts.AmpStandbyModeOneTimeEnterFlag == TRUE) )	//2020-04-29 20pncr			//2016-07-03
				{
					g_IRoSts->AmpStandbyModeSts = ENABLE;	//2019-05-26 AMP,Mimo Standby mode	
					g_SysSts->AmpSts.AmpStandbyModeEmergencyClearTplAtt = ATTN_0DB;		//Clear
					*Step = AMP_STANDBY_MODE_TPL_ATT_INC_CTRL;	//2019-05-26 AMP,Mimo Standby mode	AMP_STANDBY_MODE_AMP_OFF;

					for (i = 0; i < PAU_MAX; i++)
					{
						g_SysSts->AmpSts.AmpStandbyModeEmergencyClearTpl20dBAttChk[i] = FALSE;
					}	
				}
				else
				{
					g_SysSts->AmpSts.AmdStandbyModeFirstCnt = 0;
					g_SysSts->AmpSts.AmpStandbyModeEmergencyClearTplAtt = ATTN_0DB;		//2020-05-19 20pncr	//Clear
					*Step = AMP_STANDBY_MODE_TPL_ATT_DEC_CTRL;	//2020-04-16 20pncr	*Step = AMP_STANDBY_MODE_INIT_CHECK;
				}
				//2020-04-16 20pncr	g_IRoSts->AmpStandbyModeSts = DISABLE;	//2016-07-05
				
			}
			break;

#if 1	//2019-05-26 AMP,Mimo Standby mode

			case AMP_STANDBY_MODE_TPL_ATT_INC_CTRL:
				for (i = 0; i < PAU_MAX; i++)	//2020-06-05 20pncr
				{
					switch(i)
					{
						case PAU_WLTE21_S_INX:
							if ( (g_IRoSts->AmpStandbyModePath.PAU_LTE21_S == ENABLE) && (AmpUseFlagReturnFunc(i) == _USE) && (Get_CellSleepModeStep(i) == FALSE) )
								 PathMode[i] = ENABLE;
							else PathMode[i] = DISABLE;
							MainAtt[i]  = g_IRoSts->FwdOutAttn_WLte21_S;	
						break;
						case PAU_2G_LTE08_S_INX:
							if ( (g_IRoSts->AmpStandbyModePath.PAU_2G_LTE08_S == ENABLE) && (AmpUseFlagReturnFunc(i) == _USE) && (Get_CellSleepModeStep(i) == FALSE) )
								 PathMode[i] = ENABLE;
							else PathMode[i] = DISABLE;
							MainAtt[i]  = g_IRoSts->FwdOutAttn_2G_Lte08_S;	
						break;
						case PAU_LTE18_S_INX:
							if ( (g_IRoSts->AmpStandbyModePath.PAU_LTE18_S == ENABLE) && (AmpUseFlagReturnFunc(i) == _USE) && (Get_CellSleepModeStep(i) == FALSE) )
								 PathMode[i] = ENABLE;
							else PathMode[i] = DISABLE;
							MainAtt[i]  = g_IRoSts->FwdOutAttn_Lte18_S;	
						break;
						case PAU_LTE26_S_INX:
							if ( (g_IRoSts->AmpStandbyModePath.PAU_LTE26_S == ENABLE) && (AmpUseFlagReturnFunc(i) == _USE) && (Get_CellSleepModeStep(i) == FALSE) )
								 PathMode[i] = ENABLE;
							else PathMode[i] = DISABLE;
							MainAtt[i]  = g_IRoSts->FwdOutAttn_Lte26_20M_10M_S;	
						break;
						case PAU_WLTE21_M_INX:
							if ( (g_IRoSts->AmpStandbyModePath.PAU_LTE21_M == ENABLE) && (AmpUseFlagReturnFunc(i) == _USE) && (Get_CellSleepModeStep(i) == FALSE) && (GetiRoRcuType() == __MiBOS_IRO_MIMO) )
								 PathMode[i] = ENABLE;
							else PathMode[i] = DISABLE;
							MainAtt[i]  = g_IRoSts->FwdOutAttn_WLte21_M;	
						break;
						case PAU_LTE08_M_INX:
							if ( (g_IRoSts->AmpStandbyModePath.PAU_LTE08_M == ENABLE) && (AmpUseFlagReturnFunc(i) == _USE) && (Get_CellSleepModeStep(i) == FALSE) && (GetiRoRcuType() == __MiBOS_IRO_MIMO) )
								 PathMode[i] = ENABLE;
							else PathMode[i] = DISABLE;
							MainAtt[i]  = g_IRoSts->FwdOutAttn_Lte08_M;	
						break;
						case PAU_LTE18_M_INX:
							if ( (g_IRoSts->AmpStandbyModePath.PAU_LTE18_M == ENABLE) && (AmpUseFlagReturnFunc(i) == _USE) && (Get_CellSleepModeStep(i) == FALSE) && (GetiRoRcuType() == __MiBOS_IRO_MIMO) )
								 PathMode[i] = ENABLE;
							else PathMode[i] = DISABLE;
							MainAtt[i]  = g_IRoSts->FwdOutAttn_Lte18_M;	
						break;
						case PAU_LTE26_M_INX:
							if ( (g_IRoSts->AmpStandbyModePath.PAU_LTE26_M == ENABLE) && (AmpUseFlagReturnFunc(i) == _USE) && (Get_CellSleepModeStep(i) == FALSE) && (GetiRoRcuType() == __MiBOS_IRO_MIMO) )
								 PathMode[i] = ENABLE;
							else PathMode[i] = DISABLE;
							MainAtt[i]  = g_IRoSts->FwdOutAttn_Lte26_20M_10M_M;	
						break;
						
					}
				
					if (PathMode[i] == ENABLE)	//( (PathMode[i] == ENABLE) && (AmpUseFlagReturnFunc(i) == _USE) && (Get_CellSleepModeStep(i) == FALSE) )
					{
						g_SysSts->AmpSts.AmpStandbyModeEnterFlag[i] = TRUE;	
						
						if (CompAttnConvData(MainAtt[i], g_SysSts->AmpSts.AmpStandbyModeEmergencyClearTplAtt, 0, ATTN_20DB) < ATTN_20DB)
						{
							g_SysSts->AmpSts.AmpStandbyModeTplAttn[i] = g_SysSts->AmpSts.AmpStandbyModeEmergencyClearTplAtt;
						}
						else
						{
							if (g_SysSts->AmpSts.AmpStandbyModeEmergencyClearTpl20dBAttChk[i] == FALSE)
							{
								if (CompAttnConvData(MainAtt[i], g_SysSts->AmpSts.AmpStandbyModeEmergencyClearTplAtt, 0, ATTN_20DB) >= ATTN_20DB)		
								{
									if (MainAtt[i] <= ATTN_20DB) g_SysSts->AmpSts.AmpStandbyModeTplAttn[i] = ATTN_20DB - MainAtt[i];
									else 					  	 g_SysSts->AmpSts.AmpStandbyModeTplAttn[i] = ATTN_0DB;
								}				
								else g_SysSts->AmpSts.AmpStandbyModeTplAttn[i] = g_SysSts->AmpSts.AmpStandbyModeEmergencyClearTplAtt;
								g_SysSts->AmpSts.AmpStandbyModeEmergencyClearTpl20dBAttChk[i] = TRUE;
							}
						}
					}
					else 
					{
						g_SysSts->AmpSts.AmpStandbyModeEmergencyClearTpl20dBAttChk[i] = TRUE;
						g_SysSts->AmpSts.AmpStandbyModeTplAttn[i] = ATTN_0DB;
					}
				}


				TplAtt20dBChkFlag = TRUE;
				for ( i = 0; i < PAU_MAX; i++)
				{
					if (g_SysSts->AmpSts.AmpStandbyModeEmergencyClearTpl20dBAttChk[i] != TRUE) TplAtt20dBChkFlag = FALSE;
				}

				if (TplAtt20dBChkFlag == TRUE)
				{
					g_SysSts->AmpSts.AmpStandbyModeEmergencyAlmChkFlag = FALSE;

					for ( i = 0; i < PAU_MAX; i++)
					{
						g_SysSts->AmpSts.AmpStandbyModeEmergencyClearPwrAvgCnt[i] = 0;	//Clear
					}
					
					*Step = AMP_STANDBY_MODE_AMP_OFF;
				}
				g_SysSts->AmpSts.AmpStandbyModeEmergencyClearTplAtt += ATTN_1DB;

				if (g_SysSts->AmpSts.AmpStandbyModeEmergencyClearTplAtt >= ATTN_21DB) 	//2020-06-02 20pncr
				{
					for ( i = 0; i < PAU_MAX; i++)	
					{
						if ((CompAttnConvData(MainAtt[i], g_SysSts->AmpSts.AmpStandbyModeTplAttn[i], 0, ATTN_20DB) >= ATTN_20DB) && (PathMode[i] == _USE))
						{
							if (MainAtt[i] <= ATTN_20DB) g_SysSts->AmpSts.AmpStandbyModeTplAttn[i] = ATTN_20DB - MainAtt[i];
							else 					  	 g_SysSts->AmpSts.AmpStandbyModeTplAttn[i] = ATTN_0DB;
						}
					}
				
					*Step = AMP_STANDBY_MODE_AMP_OFF;
				}
			break;	
			
#endif /* NEVER */

			case AMP_STANDBY_MODE_AMP_OFF:
			{
				EnterModeFlag = FALSE;
				
				//2020-06-05 20pncr	
				if ((AmpRecoverySumAlarmCheck(TRUE, FALSE) == ALARM) && (g_SysSts->AmpSts.AmpStandbyModeOneTimeEnterFlag == TRUE))		
				{
					g_SysSts->AmpSts.AmdStandbyModeFirstCnt = 0;
					*Step = AMP_STANDBY_MODE_TPL_ATT_DEC_CTRL;	////2019-05-26 AMP,Mimo Standby mode		AMP_STANDBY_MODE_INIT_CHECK;
					g_SysSts->AmpSts.AmpStandbyModeEmergencyClearTplAttCnt = ATTN_0DB; //2019-05-26 AMP,Mimo Standby mode
				}
				//
				else
				{				
					g_IRoSts->AmpStandbyModeSts = ENABLE;	

					AmpStandByModeEnterChk(PAU_WLTE21_S_INX, 	&EnterModeFlag);
					AmpStandByModeEnterChk(PAU_2G_LTE08_S_INX, 	&EnterModeFlag);
					AmpStandByModeEnterChk(PAU_LTE18_S_INX, 	&EnterModeFlag);
					AmpStandByModeEnterChk(PAU_LTE26_S_INX, 	&EnterModeFlag);
					
					if (GetiRoRcuType() == __MiBOS_IRO_MIMO)
					{
						AmpStandByModeEnterChk(PAU_WLTE21_M_INX, 	&EnterModeFlag);
						AmpStandByModeEnterChk(PAU_LTE08_M_INX, 	&EnterModeFlag);
						AmpStandByModeEnterChk(PAU_LTE18_M_INX, 	&EnterModeFlag);
						AmpStandByModeEnterChk(PAU_LTE26_M_INX, 	&EnterModeFlag);
					}

					if (EnterModeFlag)
					{
						*Step = AMP_STANDBY_MODE_OUT_TIME_CHECK;
					}
					else
					{
						*Step = AMP_STANDBY_MODE_ENTER_TIME_CHECK;
					}
				}

				g_SysSts->AmpSts.AmpStandbyModeSumAlmCnt = 0; 	//Clear

				AmpOffContinuCntUpdate_Asm();	//2021-09-24	//2021-03-23
			}
			break;		

			case AMP_STANDBY_MODE_OUT_TIME_CHECK:
			{
				if(RunTime == ENABLE)	//2020-06-05 20pncr	(AmpStandbyModeTimeCheck() == ENABLE)		//동작중.
				{	
				
					if (g_SysSts->AmpSts.AmpStandbyModeCurrAlarm[PAU_WLTE21_S_INX] != AmpRecoverySumAlarmCheck(FALSE, TRUE))	//2020-06-05 20pncr		
					{
						g_SysSts->AmpSts.AmpStandbyModeCurrAlarm[PAU_WLTE21_S_INX] = AmpRecoverySumAlarmCheck(FALSE, TRUE);		//2020-06-05 20pncr		
						g_SysSts->AmpSts.currAmpStandbyModePath.PAU_LTE21_S = ~g_IRoSts->AmpStandbyModePath.PAU_LTE21_S;
					}
					if (g_SysSts->AmpSts.AmpStandbyModeCurrAlarm[PAU_2G_LTE08_S_INX] != AmpRecoverySumAlarmCheck(FALSE, TRUE))	//2020-06-05 20pncr			
					{
						g_SysSts->AmpSts.AmpStandbyModeCurrAlarm[PAU_2G_LTE08_S_INX] = AmpRecoverySumAlarmCheck(FALSE, TRUE);		//2020-06-05 20pncr			
						g_SysSts->AmpSts.currAmpStandbyModePath.PAU_2G_LTE08_S = ~g_IRoSts->AmpStandbyModePath.PAU_2G_LTE08_S;
					}
					if (g_SysSts->AmpSts.AmpStandbyModeCurrAlarm[PAU_LTE18_S_INX] != AmpRecoverySumAlarmCheck(FALSE, TRUE))		//2020-06-05 20pncr		
					{
						g_SysSts->AmpSts.AmpStandbyModeCurrAlarm[PAU_LTE18_S_INX] = AmpRecoverySumAlarmCheck(FALSE, TRUE);		//2020-06-05 20pncr		
						g_SysSts->AmpSts.currAmpStandbyModePath.PAU_LTE18_S = ~g_IRoSts->AmpStandbyModePath.PAU_LTE18_S;
					}
					if (g_SysSts->AmpSts.AmpStandbyModeCurrAlarm[PAU_LTE26_S_INX] != AmpRecoverySumAlarmCheck(FALSE, TRUE))		//2020-06-05 20pncr		
					{
						g_SysSts->AmpSts.AmpStandbyModeCurrAlarm[PAU_LTE26_S_INX] = AmpRecoverySumAlarmCheck(FALSE, TRUE);		//2020-06-05 20pncr			
						g_SysSts->AmpSts.currAmpStandbyModePath.PAU_LTE26_S = ~g_IRoSts->AmpStandbyModePath.PAU_LTE26_S;
					}

					if (GetiRoRcuType() == __MiBOS_IRO_MIMO)
					{
						if (g_SysSts->AmpSts.AmpStandbyModeCurrAlarm[PAU_WLTE21_M_INX] != AmpRecoverySumAlarmCheck(FALSE, TRUE))	//2020-06-05 20pncr		
						{
							g_SysSts->AmpSts.AmpStandbyModeCurrAlarm[PAU_WLTE21_M_INX] = AmpRecoverySumAlarmCheck(FALSE, TRUE);	//2020-06-05 20pncr			
							g_SysSts->AmpSts.currAmpStandbyModePath.PAU_LTE21_M = ~g_IRoSts->AmpStandbyModePath.PAU_LTE21_M;
						}
						if (g_SysSts->AmpSts.AmpStandbyModeCurrAlarm[PAU_LTE08_M_INX] != AmpRecoverySumAlarmCheck(FALSE, TRUE))	//2020-06-05 20pncr		
						{
							g_SysSts->AmpSts.AmpStandbyModeCurrAlarm[PAU_LTE08_M_INX] = AmpRecoverySumAlarmCheck(FALSE, TRUE);	//2020-06-05 20pncr			
							g_SysSts->AmpSts.currAmpStandbyModePath.PAU_LTE08_M = ~g_IRoSts->AmpStandbyModePath.PAU_LTE08_M;
						}
						if (g_SysSts->AmpSts.AmpStandbyModeCurrAlarm[PAU_LTE18_M_INX] != AmpRecoverySumAlarmCheck(FALSE, TRUE))	//2020-06-05 20pncr		
						{
							g_SysSts->AmpSts.AmpStandbyModeCurrAlarm[PAU_LTE18_M_INX] = AmpRecoverySumAlarmCheck(FALSE, TRUE);	//2020-06-05 20pncr			
							g_SysSts->AmpSts.currAmpStandbyModePath.PAU_LTE18_M = ~g_IRoSts->AmpStandbyModePath.PAU_LTE18_M;
						}
						if (g_SysSts->AmpSts.AmpStandbyModeCurrAlarm[PAU_LTE26_M_INX] != AmpRecoverySumAlarmCheck(FALSE, TRUE))	//2020-06-05 20pncr		
						{
							g_SysSts->AmpSts.AmpStandbyModeCurrAlarm[PAU_LTE26_M_INX] = AmpRecoverySumAlarmCheck(FALSE, TRUE);	//2020-06-05 20pncr			
							g_SysSts->AmpSts.currAmpStandbyModePath.PAU_LTE26_M = ~g_IRoSts->AmpStandbyModePath.PAU_LTE26_M;
						}
					}
#if 1 //2020-06-05 20pncr	//동작 후 OFF된 AMP Path UnCheck시 다시 원복.
					
					if (g_SysSts->AmpSts.currAmpStandbyModePath.PAU_LTE21_S 	!= g_IRoSts->AmpStandbyModePath.PAU_LTE21_S)
					{
						AmpStandByModeRecoveryChk(PAU_WLTE21_S_INX, FALSE);	//2020-06-05 20pncr		
						g_SysSts->AmpSts.currAmpStandbyModePath.PAU_LTE21_S 	= g_IRoSts->AmpStandbyModePath.PAU_LTE21_S;
					}
					
					if (g_SysSts->AmpSts.currAmpStandbyModePath.PAU_2G_LTE08_S 	!= g_IRoSts->AmpStandbyModePath.PAU_2G_LTE08_S)
					{
						AmpStandByModeRecoveryChk(PAU_2G_LTE08_S_INX, FALSE);	//2020-06-05 20pncr		
						g_SysSts->AmpSts.currAmpStandbyModePath.PAU_2G_LTE08_S 	= g_IRoSts->AmpStandbyModePath.PAU_2G_LTE08_S;
					}

					if (g_SysSts->AmpSts.currAmpStandbyModePath.PAU_LTE18_S 	!= g_IRoSts->AmpStandbyModePath.PAU_LTE18_S)
					{
						AmpStandByModeRecoveryChk(PAU_LTE18_S_INX, FALSE);	//2020-06-05 20pncr	
						g_SysSts->AmpSts.currAmpStandbyModePath.PAU_LTE18_S 	= g_IRoSts->AmpStandbyModePath.PAU_LTE18_S;
					}

					if (g_SysSts->AmpSts.currAmpStandbyModePath.PAU_LTE26_S 	!= g_IRoSts->AmpStandbyModePath.PAU_LTE26_S)
					{
						AmpStandByModeRecoveryChk(PAU_LTE26_S_INX, FALSE);	//2020-06-05 20pncr	
						g_SysSts->AmpSts.currAmpStandbyModePath.PAU_LTE26_S 	= g_IRoSts->AmpStandbyModePath.PAU_LTE26_S;
					}

					if (GetiRoRcuType() == __MiBOS_IRO_MIMO)
					{
						if (g_SysSts->AmpSts.currAmpStandbyModePath.PAU_LTE21_M 	!= g_IRoSts->AmpStandbyModePath.PAU_LTE21_M)
						{
							AmpStandByModeRecoveryChk(PAU_WLTE21_M_INX, FALSE);	//2020-06-05 20pncr		
							g_SysSts->AmpSts.currAmpStandbyModePath.PAU_LTE21_M 	= g_IRoSts->AmpStandbyModePath.PAU_LTE21_M;
						}
						if (g_SysSts->AmpSts.currAmpStandbyModePath.PAU_LTE08_M 	!= g_IRoSts->AmpStandbyModePath.PAU_LTE08_M)
						{
							AmpStandByModeRecoveryChk(PAU_LTE08_M_INX, FALSE);	//2020-06-05 20pncr
							g_SysSts->AmpSts.currAmpStandbyModePath.PAU_LTE08_M 	= g_IRoSts->AmpStandbyModePath.PAU_LTE08_M;
						}							
						if (g_SysSts->AmpSts.currAmpStandbyModePath.PAU_LTE18_M 	!= g_IRoSts->AmpStandbyModePath.PAU_LTE18_M)
						{
							AmpStandByModeRecoveryChk(PAU_LTE18_M_INX, FALSE);	//2020-06-05 20pncr	
							g_SysSts->AmpSts.currAmpStandbyModePath.PAU_LTE18_M 	= g_IRoSts->AmpStandbyModePath.PAU_LTE18_M;
						}
						if (g_SysSts->AmpSts.currAmpStandbyModePath.PAU_LTE26_M 	!= g_IRoSts->AmpStandbyModePath.PAU_LTE26_M)
						{
							AmpStandByModeRecoveryChk(PAU_LTE26_M_INX, FALSE);	//2020-06-05 20pncr	
							g_SysSts->AmpSts.currAmpStandbyModePath.PAU_LTE26_M 	= g_IRoSts->AmpStandbyModePath.PAU_LTE26_M;
						}
					}
#endif /* NEVER */					
					//*Step = AMP_STANDBY_MODE_AMP_OFF;

#if 1				//2019-05-26 AMP,Mimo Standby mode
					if ((AmpRecoverySumAlarmCheck(TRUE, TRUE) == ALARM))	//2020-06-05 20pncr		
					{
//2019-08-14						if (++g_SysSts->AmpSts.AmpStandbyModeSumAlmCnt >= 5)		//2019-05-26 AMP,Mimo Standby mode		if (g_SysSts->AmpSts.AmpStandbyModeSumAlmCnt++ > 3)	//2016-08-27
//2019-08-14						{
					//2019-05-26 AMP,Mimo Standby mode			g_SysSts->AmpSts.AmpStandbyModeOneTimeEnterFlag = FALSE;		
							goto AMPSTANDBY_MODE_EXIT;
//2019-08-14						}
					}	
					else
					{
						g_SysSts->AmpSts.AmpStandbyModeSumAlmCnt = 0; //Clear
					}

					//2019-05-26 AMP,Mimo Standby mode	
					if (DebugCheckFunc(DEBUG_3TH_AMP_STANDBYMODE, DEBUG_2ND_TX_ENABLE))
					{
						fw_dbgfl( D_COM_CK, VT_GREEN "AmpRecoverySumAlarmCheck[%d] AmpStandbyModeSumAlmCnt[%d], AmpStandbyModeOneTimeEnterFlag[%d]\n" VT_END, AmpRecoverySumAlarmCheck(FALSE, TRUE), g_SysSts->AmpSts.AmpStandbyModeSumAlmCnt, g_SysSts->AmpSts.AmpStandbyModeOneTimeEnterFlag);	//2020-06-05 20pncr		//2020-04-29 20pncr		
					}
						
#endif /* NEVER */
	
					
				}
				else 		//시간 종료.
				{
AMPSTANDBY_MODE_EXIT:
					//2019-05-26 AMP,Mimo Standby mode	g_SysSts->AmpSts.AmpStandbyModeOneTimeEnterFlag = FALSE;		//2016-07-03

					AmpStandByModeRecoveryChk(PAU_WLTE21_S_INX, TRUE);		//2020-06-05 20pncr		
					AmpStandByModeRecoveryChk(PAU_2G_LTE08_S_INX, TRUE);	//2020-06-05 20pncr		
					AmpStandByModeRecoveryChk(PAU_LTE18_S_INX, TRUE);		//2020-06-05 20pncr		
					AmpStandByModeRecoveryChk(PAU_LTE26_S_INX, TRUE);		//2020-06-05 20pncr		

					if (GetiRoRcuType() == __MiBOS_IRO_MIMO)
					{
						AmpStandByModeRecoveryChk(PAU_WLTE21_M_INX, TRUE);		//2020-06-05 20pncr		
						AmpStandByModeRecoveryChk(PAU_LTE08_M_INX, TRUE);		//2020-06-05 20pncr		
						AmpStandByModeRecoveryChk(PAU_LTE18_M_INX, TRUE);		//2020-06-05 20pncr		
						AmpStandByModeRecoveryChk(PAU_LTE26_M_INX, TRUE);		//2020-06-05 20pncr		
					}

					*Step = AMP_STANDBY_MODE_TPL_ATT_DEC_CTRL;	////2019-05-26 AMP,Mimo Standby mode		AMP_STANDBY_MODE_AMP_RECOVERY_WAIT;
					g_SysSts->AmpSts.AmdStandbyModeCnt = 0;
					g_SysSts->AmpSts.AmpStandbyModeEmergencyClearTplAttCnt = 0; //2019-05-26 AMP,Mimo Standby mode
					
				}

				AmpOffContinuCntUpdate_Asm();	//2021-09-24	//2021-03-23
			}
			break;

#ifdef NEVER	//2019-05-26 AMP,Mimo Standby mode
			case AMP_STANDBY_MODE_AMP_RECOVERY_WAIT:
				if (g_SysSts->AmpSts.AmdStandbyModeCnt++ >= 5)	//2019-05-26 AMP,Mimo Standby mode		10)
				{
					for ( i = PAU_WLTE21_S_INX ; i < PAU_MAX; i++)
					{
						g_SysSts->AmpSts.AmdStandbyAmpOnOffBp[i] = DISABLE;
						g_SysSts->AmpSts.AmdStandbyAmpEnter[i]  = DISABLE;		//2016-05-30	RVS AmpStandby	
					}

					g_SysSts->AmpSts.AmdStandbyModeFirstCnt = 0;
					g_SysSts->AmpSts.AmpStandbyModeEmergencyClearTplAttCnt = 0;	//2019-05-26 AMP,Mimo Standby mode
					
					*Step = AMP_STANDBY_MODE_TPL_ATT_DEC_CTRL;	//2019-05-26 AMP,Mimo Standby mode		AMP_STANDBY_MODE_INIT_CHECK;				
				}
			break;	
#endif /* NEVER */

#if	1	//2019-05-26 AMP,Mimo Standby mode
			case AMP_STANDBY_MODE_TPL_ATT_DEC_CTRL:
				for ( i = PAU_WLTE21_S_INX ; i < PAU_MAX; i++)
				{
						 if (g_SysSts->AmpSts.AmpStandbyModeTplAttn[i] >= ATTN_1DB)			 g_SysSts->AmpSts.AmpStandbyModeTplAttn[i] -= ATTN_1DB;
					else if (g_SysSts->AmpSts.AmpStandbyModeTplAttn[i] >  ATTN_0DB)	 	     g_SysSts->AmpSts.AmpStandbyModeTplAttn[i]--;		//0.5

					RvsAmpOnOffCheckCtrl(i);	//2025 pncr 25-12-03
				}

				TplAtt0dBChkFlag = TRUE;	//clear

				for ( i = PAU_WLTE21_S_INX ; i < PAU_MAX; i++)
				{
					if (g_SysSts->AmpSts.AmpStandbyModeTplAttn[i] != ATTN_0DB) TplAtt0dBChkFlag = FALSE;
				}

				if (TplAtt0dBChkFlag == TRUE)
				{
					for ( i = PAU_WLTE21_S_INX ; i < PAU_MAX; i++)
					{
						g_SysSts->AmpSts.AmdStandbyAmpOnOffBp[i] = DISABLE;
						g_SysSts->AmpSts.AmdStandbyAmpEnter[i]  = DISABLE;		//2016-05-30	RVS AmpStandby	
						g_SysSts->AmpSts.AmpStandbyModeEnterFlag[i] = FALSE;	//2019-05-26 AMP,Mimo Standby mode
						g_SysSts->AmpSts.AmpStandbyModeTplAttn[i] = ATTN_0DB;	//2020-06-02 20pncr	//Clear
					}
					g_SysSts->AmpSts.AmpStandbyModeOneTimeEnterFlag = FALSE;
					g_IRoSts->IRoAlm.AmpStandbyModeEmergencyClearOnOff = NORMAL;	//2019-05-26 AMP,Mimo Standby mode
					*Step = AMP_STANDBY_MODE_INIT_CHECK;	
				}

				if (++g_SysSts->AmpSts.AmpStandbyModeEmergencyClearTplAttCnt >= 25)		//Max 25 Sec
				{
					for ( i = PAU_WLTE21_S_INX ; i < PAU_MAX; i++)
					{
						g_SysSts->AmpSts.AmdStandbyAmpOnOffBp[i] = DISABLE;
						g_SysSts->AmpSts.AmdStandbyAmpEnter[i]  = DISABLE;		//2016-05-30	RVS AmpStandby	
						g_SysSts->AmpSts.AmpStandbyModeTplAttn[i] = ATTN_0DB;		//Clear
						g_SysSts->AmpSts.AmpStandbyModeEnterFlag[i] = FALSE;	//2019-05-26 AMP,Mimo Standby mode
					}
					g_SysSts->AmpSts.AmpStandbyModeOneTimeEnterFlag = FALSE;	
					g_IRoSts->IRoAlm.AmpStandbyModeEmergencyClearOnOff = NORMAL;	//2019-05-26 AMP,Mimo Standby mode
					*Step = AMP_STANDBY_MODE_INIT_CHECK;	
				}
			break;	
#endif /* NEVER */
		}
	}
	else		//off
	{
		if (g_SysSts->AmpSts.currAmpStandbyModeOnOff != ModeOff)	//2020-06-05 20pncr	g_IRoSts->AmpStandbyModeOnOff)
		{
			g_SysSts->AmpSts.currAmpStandbyModeOnOff = ModeOff;		//2020-06-05 20pncr	g_IRoSts->AmpStandbyModeOnOff;
			if (ModeOff == DISABLE)		//2020-06-05 20pncr	if (g_IRoSts->AmpStandbyModeOnOff == DISABLE)
			{
				//이전 상태 변경.
				g_IRoSts->AmpStandbyModeSts = DISABLE;	//2016-07-05

				AmpStandByModeRecoveryChk(PAU_WLTE21_S_INX, TRUE);	//2020-06-05 20pncr		
				AmpStandByModeRecoveryChk(PAU_2G_LTE08_S_INX, TRUE);	//2020-06-05 20pncr		
				AmpStandByModeRecoveryChk(PAU_LTE18_S_INX, TRUE);		//2020-06-05 20pncr		
				AmpStandByModeRecoveryChk(PAU_LTE26_S_INX, TRUE);		//2020-06-05 20pncr		

				if (GetiRoRcuType() == __MiBOS_IRO_MIMO)
				{
					AmpStandByModeRecoveryChk(PAU_WLTE21_M_INX, TRUE);	//2020-06-05 20pncr		
					AmpStandByModeRecoveryChk(PAU_LTE08_M_INX, TRUE);		//2020-06-05 20pncr		
					AmpStandByModeRecoveryChk(PAU_LTE18_M_INX, TRUE);		//2020-06-05 20pncr		
					AmpStandByModeRecoveryChk(PAU_LTE26_M_INX, TRUE);		//2020-06-05 20pncr		
				}		

				sys_sleep(5000);	//2019-05-26 AMP,Mimo Standby mode		sys_sleep(10000);

				for ( i = PAU_WLTE21_S_INX ; i < PAU_MAX; i++)
				{
					g_SysSts->AmpSts.AmdStandbyAmpOnOffBp[i] = DISABLE;
					g_SysSts->AmpSts.AmdStandbyAmpEnter[i]  = DISABLE;		//2016-05-30	RVS AmpStandby	
					//g_SysSts->AmpSts.AmpStandbyModeEnterFlag[i] = FALSE;	//2019-05-26 AMP,Mimo Standby mode
				}	

				g_SysSts->AmpSts.AmdStandbyModeFirstCnt = 0;

				g_IRoSts->IRoAlm.AmpStandbyModeEmergencyClearOnOff = NORMAL;	//2019-05-26 AMP,Mimo Standby mode
				*Step = AMP_STANDBY_MODE_INIT_CHECK;
			}
		}	
		else
		{
			g_SysSts->AmpSts.AmdStandbyModeFirstCnt = 0;


			//2020-06-05 20pncr	if (g_IRoSts->AsmMultiSch.ModeOnOff != ENABLE)		//2020-04-16 20pncr
			{
				for ( i = PAU_WLTE21_S_INX ; i < PAU_MAX; i++)
				{
					g_SysSts->AmpSts.AmdStandbyAmpOnOffBp[i] = DISABLE;		//2019-05-26 AMP,Mimo Standby mode
					g_SysSts->AmpSts.AmdStandbyAmpEnter[i]  = DISABLE;		//2016-05-30	RVS AmpStandby	
					//g_SysSts->AmpSts.AmpStandbyModeEnterFlag[i] = FALSE;	//2019-05-26 AMP,Mimo Standby mode
				}	

				//2020-06-05 20pncr	if (g_IRoSts->AsmMultiSch.ModeOnOff != ENABLE)	//2020-05-06 20 pncr
					g_IRoSts->IRoAlm.AmpStandbyModeEmergencyClearOnOff = NORMAL;	//2019-05-26 AMP,Mimo Standby mode
			}

			
			*Step = AMP_STANDBY_MODE_INIT_CHECK;
		}

		//2020-06-05 20pncr	if (g_IRoSts->AsmMultiSch.ModeOnOff != ENABLE)	//2020-05-06 20 pncr
			g_IRoSts->IRoAlm.AmpStandbyModeEmergencyClearOnOff = NORMAL;	//2019-05-26 AMP,Mimo Standby mode
			
#if	1	//2019-05-26 AMP,Mimo Standby mode
		for ( i = PAU_WLTE21_S_INX ; i < PAU_MAX; i++)
		{
				 if (g_SysSts->AmpSts.AmpStandbyModeTplAttn[i] >= ATTN_1DB) 	g_SysSts->AmpSts.AmpStandbyModeTplAttn[i] -= ATTN_1DB;
			else if (g_SysSts->AmpSts.AmpStandbyModeTplAttn[i] >  ATTN_0DB)		g_SysSts->AmpSts.AmpStandbyModeTplAttn[i]--;		//0.5

			if (g_SysSts->AmpSts.AmpStandbyModeTplAttn[i] == ATTN_0DB) 
			{
				g_SysSts->AmpSts.AmpStandbyModeOneTimeEnterFlag = FALSE;
				g_SysSts->AmpSts.AmpStandbyModeEnterFlag[i] = FALSE; 
			}

			if (g_SysSts->AmpSts.AmpStandbyModeTplAttn[i] >  ATTN_0DB)
			{
				RvsAmpOnOffCheckCtrl(i);	//2025 pncr 25-12-03
			}
		}
#endif /* NEVER */
	}
}


#if 1	//2019-05-26 AMP,Mimo Standby mode

//2020-06-05-20pncr
INT16U AmpStandbyModePwrAvgFunc(INT8U AmpInx, INT8U *SrcValue)
{
	INT16U SCovertSrcData = 0;
	INT16U RetPwr = 0;

	//Average dobule X Board Reset
	//정수부, 소수부 
	//Src
	SCovertSrcData = SrcValue[0];
	SCovertSrcData = SCovertSrcData * 10L;
	SCovertSrcData = SCovertSrcData + SrcValue[1];

	if (g_SysSts->AmpSts.AmpStandbyModeEmergencyClearPwrAvgCnt[AmpInx] == 1)	// First		
	{
		g_SysSts->AmpSts.AmpStandbyModeEmergencyClearPwrAvgVal[AmpInx] = SCovertSrcData;
	}
	else
	{
		g_SysSts->AmpSts.AmpStandbyModeEmergencyClearPwrAvgVal[AmpInx] = g_SysSts->AmpSts.AmpStandbyModeEmergencyClearPwrAvgVal[AmpInx] + SCovertSrcData;
	}
	
	//AVG
	if (g_SysSts->AmpSts.AmpStandbyModeEmergencyClearPwrAvgCnt[AmpInx]++ >= 5)	// 1Sec * 5 = 5Sec
	{
		g_SysSts->AmpSts.AmpStandbyModeEmergencyClearPwrAvgCnt[AmpInx] = 1;		//2020-06-05 20pncr
		RetPwr = g_SysSts->AmpSts.AmpStandbyModeEmergencyClearPwrAvgVal[AmpInx] / 5;		

		g_SysSts->AmpSts.AmpStandbyModeEmergencyClearPwrAvgVal[AmpInx] = 0;
	}
	else
	{
		RetPwr = 0;
	}

	return RetPwr;
}
#ifdef NEVER	//2020-06-05-20pncr
INT16U AmpStandbyModePwrAvgFunc(INT8U AmpInx, void *SrcValue, void *StatsAvgValue, float *Average)
{
	INT16U SCovertSrcData = 0;
	INT16U RetPwr = 0;

	//Average dobule X Board Reset
	//정수부, 소수부 
	//Src
	SCovertSrcData = (INT8U)(*((INT8U *)SrcValue));
	SCovertSrcData = SCovertSrcData * 10L;
	SCovertSrcData = SCovertSrcData + (INT8U)(*((INT8U *)SrcValue+1));

	if (g_SysSts->AmpSts.AmpStandbyModeEmergencyClearPwrAvgCnt[AmpInx] == 1)	// First		//2019-08-13
	{
		*Average = SCovertSrcData;
	}
	else
	{
		*Average = ( (float)((g_SysSts->AmpSts.AmpStandbyModeEmergencyClearPwrAvgCnt[AmpInx] - 1) * *Average) + (float)SCovertSrcData ) / (float)(g_SysSts->AmpSts.AmpStandbyModeEmergencyClearPwrAvgCnt[AmpInx]);
	}
	

	//AVG
	*((INT8U *)StatsAvgValue + 0) = (INT8U)((INT16U)(*Average) / 10L);
	*((INT8U *)StatsAvgValue + 1) = (INT8U)((INT16U)(*Average) % 10L);

	if (g_SysSts->AmpSts.AmpStandbyModeEmergencyClearPwrAvgCnt[AmpInx]++ >= 5)	// 1Sec * 5 = 5Sec
	{
		g_SysSts->AmpSts.AmpStandbyModeEmergencyClearPwrAvgCnt[AmpInx] = 1;		
		RetPwr  = (INT16U)(*((INT8U *)StatsAvgValue + 0)) * 10L;
		RetPwr += (INT16U)(*((INT8U *)StatsAvgValue + 1));

		g_SysSts->AmpSts.AmpStandbyModeEmergencyClearFirstChkFlag[AmpInx] = FALSE;		//Avg Recheck
	}
	else
	{
		RetPwr = 0;
	}

	return RetPwr;

}
#endif /* NEVER */

#if 1
INT8U AmpStandByModeEmergencyClearChk(INT8U AmpInx)		//2020-06-05 20pncr		, INT8U AsmSchMode)			//2020-04-29 20pncr	
{
	INT8U RetVal = NORMAL;			//ALARM : Emergency Clear
//2019-10-14 AMP,Mimo Standby mode 		INT16U SisoAmpPwr = 0;
//2019-10-14 AMP,Mimo Standby mode 		INT16U SisoAmpPwrLmt = 0;
//2019-10-14 AMP,Mimo Standby mode 		INT16U MimoAmpPwr = 0;
//2019-10-14 AMP,Mimo Standby mode 		INT16U MimoAmpPwrLmt = 0;
	INT16U AmpPwr = 0;			//2019-10-14 AMP,Mimo Standby mode 
	INT16U AmpPwrLmt = 0;		//2019-10-14 AMP,Mimo Standby mode 
	//AsmSchMode == ASM_SCH_ON_MODE : ASM SchMode, ASM_SCH_OFF_MODE = Old AmpStandbyMode	//2020-04-29 20pncr		

	if (g_IRoSts->AmpStandbyModeEmergencyClearOnOff == ENABLE)
	{

#if 1	//2019-10-14 AMP,Mimo Standby mode 	
		switch(AmpInx)
		{
			case PAU_WLTE21_S_INX:
				if (AmpUseFlagReturnFunc(PAU_WLTE21_S_INX) == _USE)
				{
					AmpPwrLmt =  (INT16U)g_IRoSts->AmpStandbyModeEmergencyClearLvl.WLTE21_S[0] *10L;
					AmpPwrLmt += (INT16U)g_IRoSts->AmpStandbyModeEmergencyClearLvl.WLTE21_S[1];

					//2020-06-05 20pncr		if (AsmSchMode == ASM_SCH_ON_MODE)		//2020-04-29 20pncr		
					//2020-06-05 20pncr			AmpPwr    =  g_SysSts->AmpSts.AsmSchModeAvgPwr[PAU_WLTE21_S_INX];
					//2020-06-05 20pncr		else
						AmpPwr    =  g_SysSts->AmpSts.AmpStandbyModeEmergencyClearAvgPwr[PAU_WLTE21_S_INX];
					if (AmpPwr >= AmpPwrLmt) RetVal = ALARM;
				}
			break;
			case PAU_WLTE21_M_INX:
				if (AmpUseFlagReturnFunc(PAU_WLTE21_M_INX) == _USE)		//2020-04-29 20pncr
				{
					AmpPwrLmt =  (INT16U)g_IRoSts->AmpStandbyModeEmergencyClearLvl.WLTE21_M[0] *10L;
					AmpPwrLmt += (INT16U)g_IRoSts->AmpStandbyModeEmergencyClearLvl.WLTE21_M[1];
					
					//2020-06-05 20pncr		if (AsmSchMode == ASM_SCH_ON_MODE)		//2020-04-29 20pncr		
					//2020-06-05 20pncr			AmpPwr    =  g_SysSts->AmpSts.AsmSchModeAvgPwr[PAU_WLTE21_M_INX];
					//2020-06-05 20pncr		else
						AmpPwr    =  g_SysSts->AmpSts.AmpStandbyModeEmergencyClearAvgPwr[PAU_WLTE21_M_INX];
					if (AmpPwr >= AmpPwrLmt) RetVal = ALARM;
				}
			break;			
			case PAU_LTE26_S_INX:
				if (AmpUseFlagReturnFunc(PAU_LTE26_S_INX) == _USE)
				{
					AmpPwrLmt =  (INT16U)g_IRoSts->AmpStandbyModeEmergencyClearLvl.LTE26_S[0] *10L;
					AmpPwrLmt += (INT16U)g_IRoSts->AmpStandbyModeEmergencyClearLvl.LTE26_S[1];
					
					//2020-06-05 20pncr		if (AsmSchMode == ASM_SCH_ON_MODE)		//2020-04-29 20pncr		
					//2020-06-05 20pncr			AmpPwr    =  g_SysSts->AmpSts.AsmSchModeAvgPwr[PAU_LTE26_S_INX];
					//2020-06-05 20pncr		else
						AmpPwr    =  g_SysSts->AmpSts.AmpStandbyModeEmergencyClearAvgPwr[PAU_LTE26_S_INX];
					if (AmpPwr >= AmpPwrLmt) RetVal = ALARM;				
				}
			break;
			case PAU_LTE26_M_INX:
				if (AmpUseFlagReturnFunc(PAU_LTE26_M_INX) == _USE)
				{
					AmpPwrLmt =  (INT16U)g_IRoSts->AmpStandbyModeEmergencyClearLvl.LTE26_M[0] *10L;
					AmpPwrLmt += (INT16U)g_IRoSts->AmpStandbyModeEmergencyClearLvl.LTE26_M[1];
					//2020-06-05 20pncr		if (AsmSchMode == ASM_SCH_ON_MODE)		//2020-04-29 20pncr		
					//2020-06-05 20pncr			AmpPwr    =  g_SysSts->AmpSts.AsmSchModeAvgPwr[PAU_LTE26_M_INX];
					//2020-06-05 20pncr		else
						AmpPwr    =  g_SysSts->AmpSts.AmpStandbyModeEmergencyClearAvgPwr[PAU_LTE26_M_INX];
					if (AmpPwr >= AmpPwrLmt) RetVal = ALARM;	
				}
			break;			
			case PAU_2G_LTE08_S_INX:
				if (AmpUseFlagReturnFunc(PAU_2G_LTE08_S_INX) == _USE)
				{
					AmpPwrLmt =  (INT16U)g_IRoSts->AmpStandbyModeEmergencyClearLvl._2G_LTE08_S[0] *10L;
					AmpPwrLmt += (INT16U)g_IRoSts->AmpStandbyModeEmergencyClearLvl._2G_LTE08_S[1];
					//2020-06-05 20pncr		if (AsmSchMode == ASM_SCH_ON_MODE)		//2020-04-29 20pncr		
					//2020-06-05 20pncr			AmpPwr    =  g_SysSts->AmpSts.AsmSchModeAvgPwr[PAU_2G_LTE08_S_INX];
					//2020-06-05 20pncr		else
						AmpPwr    =  g_SysSts->AmpSts.AmpStandbyModeEmergencyClearAvgPwr[PAU_2G_LTE08_S_INX];
					if (AmpPwr >= AmpPwrLmt) RetVal = ALARM;		
				}
			break;
			case PAU_LTE08_M_INX:
				if (AmpUseFlagReturnFunc(PAU_LTE08_M_INX) == _USE)
				{
					AmpPwrLmt =  (INT16U)g_IRoSts->AmpStandbyModeEmergencyClearLvl.LTE08_M[0] *10L;
					AmpPwrLmt += (INT16U)g_IRoSts->AmpStandbyModeEmergencyClearLvl.LTE08_M[1];
					//2020-06-05 20pncr		if (AsmSchMode == ASM_SCH_ON_MODE)		//2020-04-29 20pncr		
					//2020-06-05 20pncr			AmpPwr    =  g_SysSts->AmpSts.AsmSchModeAvgPwr[PAU_LTE08_M_INX];
					//2020-06-05 20pncr		else
						AmpPwr    =  g_SysSts->AmpSts.AmpStandbyModeEmergencyClearAvgPwr[PAU_LTE08_M_INX];
					if (AmpPwr >= AmpPwrLmt) RetVal = ALARM;
				}
			break;			
			case PAU_LTE18_S_INX:
				if (AmpUseFlagReturnFunc(PAU_LTE18_S_INX) == _USE)
				{
					AmpPwrLmt =  (INT16U)g_IRoSts->AmpStandbyModeEmergencyClearLvl.LTE18_S[0] *10L;
					AmpPwrLmt += (INT16U)g_IRoSts->AmpStandbyModeEmergencyClearLvl.LTE18_S[1];
					//2020-06-05 20pncr		if (AsmSchMode == ASM_SCH_ON_MODE)		//2020-04-29 20pncr		
					//2020-06-05 20pncr			AmpPwr    =  g_SysSts->AmpSts.AsmSchModeAvgPwr[PAU_LTE18_S_INX];
					//2020-06-05 20pncr		else
						AmpPwr    =  g_SysSts->AmpSts.AmpStandbyModeEmergencyClearAvgPwr[PAU_LTE18_S_INX];
					if (AmpPwr >= AmpPwrLmt) RetVal = ALARM;				
				}
			break;
			case PAU_LTE18_M_INX:
				if (AmpUseFlagReturnFunc(PAU_LTE18_M_INX) == _USE)
				{
					AmpPwrLmt =  (INT16U)g_IRoSts->AmpStandbyModeEmergencyClearLvl.LTE18_M[0] *10L;
					AmpPwrLmt += (INT16U)g_IRoSts->AmpStandbyModeEmergencyClearLvl.LTE18_M[1];
					//2020-06-05 20pncr		if (AsmSchMode == ASM_SCH_ON_MODE)		//2020-04-29 20pncr		
					//2020-06-05 20pncr			AmpPwr    =  g_SysSts->AmpSts.AsmSchModeAvgPwr[PAU_LTE18_M_INX];
					//2020-06-05 20pncr		else
						AmpPwr    =  g_SysSts->AmpSts.AmpStandbyModeEmergencyClearAvgPwr[PAU_LTE18_M_INX];
					if (AmpPwr >= AmpPwrLmt) RetVal = ALARM;		
				}
			break;			
		}
#endif /* NEVER */
	
#ifdef NEVER	//2019-10-14 AMP,Mimo Standby mode 
		switch(AmpInx)
		{
			case PAU_WLTE21_S_INX:
				if (g_IRoSts->AmpStandbyModePath.PAU_LTE21_M == ENABLE)
				{
					SisoAmpPwrLmt =  (INT16U)g_IRoSts->AmpStandbyModeEmergencyClearLvl.WLTE21_S[0] *10L;
					SisoAmpPwrLmt += (INT16U)g_IRoSts->AmpStandbyModeEmergencyClearLvl.WLTE21_S[1];
					SisoAmpPwr    =  g_SysSts->AmpSts.AmpStandbyModeEmergencyClearAvgPwr[PAU_WLTE21_S_INX];
					if (SisoAmpPwr >= SisoAmpPwrLmt) RetVal = ALARM;

					if (AmpUseFlagReturnFunc(PAU_WLTE21_M_INX) == _USE)		//2019-08-27
					{
						MimoAmpPwrLmt =  (INT16U)g_IRoSts->AmpStandbyModeEmergencyClearLvl.WLTE21_M[0] *10L;
						MimoAmpPwrLmt += (INT16U)g_IRoSts->AmpStandbyModeEmergencyClearLvl.WLTE21_M[1];
						MimoAmpPwr    =  g_SysSts->AmpSts.AmpStandbyModeEmergencyClearAvgPwr[PAU_WLTE21_M_INX];
						if (MimoAmpPwr >= MimoAmpPwrLmt) RetVal = ALARM;
					}
				}
			break;
			case PAU_LTE26_S_INX:
				if (g_IRoSts->AmpStandbyModePath.PAU_LTE26_M == ENABLE)
				{
					SisoAmpPwrLmt =  (INT16U)g_IRoSts->AmpStandbyModeEmergencyClearLvl.LTE26_S[0] *10L;
					SisoAmpPwrLmt += (INT16U)g_IRoSts->AmpStandbyModeEmergencyClearLvl.LTE26_S[1];
					SisoAmpPwr    =  g_SysSts->AmpSts.AmpStandbyModeEmergencyClearAvgPwr[PAU_LTE26_S_INX];
					if (SisoAmpPwr >= SisoAmpPwrLmt) RetVal = ALARM;				

					if (AmpUseFlagReturnFunc(PAU_LTE26_M_INX) == _USE)
					{
						MimoAmpPwrLmt =  (INT16U)g_IRoSts->AmpStandbyModeEmergencyClearLvl.LTE26_M[0] *10L;
						MimoAmpPwrLmt += (INT16U)g_IRoSts->AmpStandbyModeEmergencyClearLvl.LTE26_M[1];
						MimoAmpPwr    =  g_SysSts->AmpSts.AmpStandbyModeEmergencyClearAvgPwr[PAU_LTE26_M_INX];
						if (MimoAmpPwr >= MimoAmpPwrLmt) RetVal = ALARM;	
					}
				}
			break;
			case PAU_2G_LTE08_S_INX:
				if (g_IRoSts->AmpStandbyModePath.PAU_LTE08_M == ENABLE)
				{
					SisoAmpPwrLmt =  (INT16U)g_IRoSts->AmpStandbyModeEmergencyClearLvl._2G_LTE08_S[0] *10L;
					SisoAmpPwrLmt += (INT16U)g_IRoSts->AmpStandbyModeEmergencyClearLvl._2G_LTE08_S[1];
					SisoAmpPwr    =  g_SysSts->AmpSts.AmpStandbyModeEmergencyClearAvgPwr[PAU_2G_LTE08_S_INX];
					if (SisoAmpPwr >= SisoAmpPwrLmt) RetVal = ALARM;		

					if (AmpUseFlagReturnFunc(PAU_LTE08_M_INX) == _USE)
					{
						MimoAmpPwrLmt =  (INT16U)g_IRoSts->AmpStandbyModeEmergencyClearLvl.LTE08_M[0] *10L;
						MimoAmpPwrLmt += (INT16U)g_IRoSts->AmpStandbyModeEmergencyClearLvl.LTE08_M[1];
						MimoAmpPwr    =  g_SysSts->AmpSts.AmpStandbyModeEmergencyClearAvgPwr[PAU_LTE08_M_INX];
						if (MimoAmpPwr >= MimoAmpPwrLmt) RetVal = ALARM;
					}
				}
			break;
			case PAU_LTE18_S_INX:
				if (g_IRoSts->AmpStandbyModePath.PAU_LTE18_M == ENABLE)
				{
					SisoAmpPwrLmt =  (INT16U)g_IRoSts->AmpStandbyModeEmergencyClearLvl.LTE18_S[0] *10L;
					SisoAmpPwrLmt += (INT16U)g_IRoSts->AmpStandbyModeEmergencyClearLvl.LTE18_S[1];
					SisoAmpPwr    =  g_SysSts->AmpSts.AmpStandbyModeEmergencyClearAvgPwr[PAU_LTE18_S_INX];
					if (SisoAmpPwr >= SisoAmpPwrLmt) RetVal = ALARM;				

					if (AmpUseFlagReturnFunc(PAU_LTE18_M_INX) == _USE)
					{
						MimoAmpPwrLmt =  (INT16U)g_IRoSts->AmpStandbyModeEmergencyClearLvl.LTE18_M[0] *10L;
						MimoAmpPwrLmt += (INT16U)g_IRoSts->AmpStandbyModeEmergencyClearLvl.LTE18_M[1];
						MimoAmpPwr    =  g_SysSts->AmpSts.AmpStandbyModeEmergencyClearAvgPwr[PAU_LTE18_M_INX];
						if (MimoAmpPwr >= MimoAmpPwrLmt) RetVal = ALARM;		
					}
				}
			break;
		}
#endif /* NEVER */
	}
	else
	{
		g_IRoSts->IRoAlm.AmpStandbyModeEmergencyClearOnOff = NORMAL;
	}

	if (DebugCheckFunc(DEBUG_3TH_AMP_STANDBYMODE, DEBUG_2ND_TX_ENABLE))
	{
		//2019-10-14 AMP,Mimo Standby mode 	fw_dbgf( D_COM_CK, VT_BLUE "AmpInx[%d], AmpPwr[%d,%d], AmpPwrLmt[%d,%d], RetVal[%d]\n" VT_END, AmpInx, SisoAmpPwr, MimoAmpPwr, SisoAmpPwrLmt, MimoAmpPwrLmt, RetVal);
		fw_dbgf( D_COM_CK, VT_BLUE "AmpInx[%d], AmpPwr[%d], AmpPwrLmt[%d], RetVal[%d]\n" VT_END, AmpInx, AmpPwr, AmpPwrLmt, RetVal);
	}

	return RetVal;
}
#endif /* NEVER */

#ifdef NEVER
INT8U AmpStandByModeEmergencyClearChk(INT8U AmpInx)
{
	INT8U RetVal = NORMAL;			//ALARM : Emergency Clear
	INT16S AmpPwr = 0;
	INT16S AmpPwrLmt = 0;

	if (g_IRoSts->AmpStandbyModeEmergencyClearOnOff == ENABLE)
	{
		switch(AmpInx)
		{
			case PAU_WLTE21_S_INX:
				AmpPwr =  (INT16S)g_IRoSts->FwdPwr_WLte21_S[0] *10L;
				AmpPwr += (INT16S)g_IRoSts->FwdPwr_WLte21_S[1];
				AmpPwrLmt =  (INT16S)g_IRoSts->AmpStandbyModeEmergencyClearLvl.WLTE21_S[0] *10L;
				AmpPwrLmt += (INT16S)g_IRoSts->AmpStandbyModeEmergencyClearLvl.WLTE21_S[1];
				if (AmpPwr >= AmpPwrLmt) RetVal = ALARM;
			break;
#ifdef NEVER
			case PAU_WLTE21_M_INX:
				if (GetiRoRcuType() == __MiBOS_IRO_MIMO)	
				{
					AmpPwr =  (INT16S)g_IRoSts->FwdPwr_WLte21_M[0] *10L;
					AmpPwr += (INT16S)g_IRoSts->FwdPwr_WLte21_M[1];
					AmpPwrLmt =  (INT16S)g_IRoSts->AmpStandbyModeEmergencyClearLvl.WLTE21_M[0] *10L;
					AmpPwrLmt += (INT16S)g_IRoSts->AmpStandbyModeEmergencyClearLvl.WLTE21_M[1];
					if (AmpPwr >= AmpPwrLmt) RetVal = ALARM;
				}
			break;
#endif /* NEVER */
			case PAU_LTE26_S_INX:
				AmpPwr =  (INT16S)g_IRoSts->FwdPwr_Lte26_20M_10M_S[0] *10L;
				AmpPwr += (INT16S)g_IRoSts->FwdPwr_Lte26_20M_10M_S[1];
				AmpPwrLmt =  (INT16S)g_IRoSts->AmpStandbyModeEmergencyClearLvl.LTE26_S[0] *10L;
				AmpPwrLmt += (INT16S)g_IRoSts->AmpStandbyModeEmergencyClearLvl.LTE26_S[1];
				if (AmpPwr >= AmpPwrLmt) RetVal = ALARM;
			break;
#ifdef NEVER
			case PAU_LTE26_M_INX:
				if (GetiRoRcuType() == __MiBOS_IRO_MIMO)	
				{
					AmpPwr =  (INT16S)g_IRoSts->FwdPwr_Lte26_20M_10M_M[0] *10L;
					AmpPwr += (INT16S)g_IRoSts->FwdPwr_Lte26_20M_10M_M[1];
					AmpPwrLmt =  (INT16S)g_IRoSts->AmpStandbyModeEmergencyClearLvl.LTE26_M[0] *10L;
					AmpPwrLmt += (INT16S)g_IRoSts->AmpStandbyModeEmergencyClearLvl.LTE26_M[1];
					if (AmpPwr >= AmpPwrLmt) RetVal = ALARM;
					}
			break;
#endif /* NEVER */
			case PAU_2G_LTE08_S_INX:
				AmpPwr =  (INT16S)g_IRoSts->FwdPwr_2G_Lte08_S[0] *10L;
				AmpPwr += (INT16S)g_IRoSts->FwdPwr_2G_Lte08_S[1];
				AmpPwrLmt =  (INT16S)g_IRoSts->AmpStandbyModeEmergencyClearLvl._2G_LTE08_S[0] *10L;
				AmpPwrLmt += (INT16S)g_IRoSts->AmpStandbyModeEmergencyClearLvl._2G_LTE08_S[1];
				if (AmpPwr >= AmpPwrLmt) RetVal = ALARM;
			break;
#ifdef NEVER
			case PAU_LTE08_M_INX:
				if (GetiRoRcuType() == __MiBOS_IRO_MIMO)	
				{
					AmpPwr =  (INT16S)g_IRoSts->FwdPwr_Lte08_M[0] *10L;
					AmpPwr += (INT16S)g_IRoSts->FwdPwr_Lte08_M[1];
					AmpPwrLmt =  (INT16S)g_IRoSts->AmpStandbyModeEmergencyClearLvl.LTE08_M[0] *10L;
					AmpPwrLmt += (INT16S)g_IRoSts->AmpStandbyModeEmergencyClearLvl.LTE08_M[1];
					if (AmpPwr >= AmpPwrLmt) RetVal = ALARM;
				}
			break;
#endif /* NEVER */
			case PAU_LTE18_S_INX:
				AmpPwr =  (INT16S)g_IRoSts->FwdPwr_Lte18_S[0] *10L;
				AmpPwr += (INT16S)g_IRoSts->FwdPwr_Lte18_S[1];
				AmpPwrLmt =  (INT16S)g_IRoSts->AmpStandbyModeEmergencyClearLvl.LTE18_S[0] *10L;
				AmpPwrLmt += (INT16S)g_IRoSts->AmpStandbyModeEmergencyClearLvl.LTE18_S[1];
				if (AmpPwr >= AmpPwrLmt) RetVal = ALARM;
			break;
#ifdef NEVER
			case PAU_LTE18_M_INX:
				if (GetiRoRcuType() == __MiBOS_IRO_MIMO)	
				{
					AmpPwr =  (INT16S)g_IRoSts->FwdPwr_Lte18_M[0] *10L;
					AmpPwr += (INT16S)g_IRoSts->FwdPwr_Lte18_M[1];
					AmpPwrLmt =  (INT16S)g_IRoSts->AmpStandbyModeEmergencyClearLvl.LTE18_M[0] *10L;
					AmpPwrLmt += (INT16S)g_IRoSts->AmpStandbyModeEmergencyClearLvl.LTE18_M[1];
					if (AmpPwr >= AmpPwrLmt) RetVal = ALARM;
				}
			break;
#endif /* NEVER */
		}
	}
	else
	{
		g_IRoSts->IRoAlm.AmpStandbyModeEmergencyClearOnOff = NORMAL;
	}

	if (DebugCheckFunc(DEBUG_3TH_AMP_STANDBYMODE, DEBUG_2ND_TX_ENABLE))
	{
		fw_dbgf( D_COM_CK, VT_BLUE "AmpInx[%d], AmpPwr[%d], AmpPwrLmt[%d], RetVal[%d]\n" VT_END, AmpInx, AmpPwr, AmpPwrLmt, RetVal);
	}

	return RetVal;
}
#endif /* NEVER */
#endif /* NEVER */

#if 1	//2016-07-03
INT8U AmpRecoverySumAlarmCheck(INT8U EnterChkFlag, INT8U EmergencyAlmChk)	//2020-06-05 20pncr	, INT8U AsmSchMode)			//2020-04-29 20pncr	//2019-10-07 AMP,Mimo Standby mode	
{
	//EnterChkFlag TRUE : Amp Standby Mode 진입하기 위해 SVC Path Alarm Check
	//EnterChkFlag FALSE: Amp Standby Mode SVC Path Alarm으로 Amp Standby Mode 해제 
	//AsmSchMode == ASM_SCH_ON_MODE : ASM SchMode, ASM_SCH_OFF_MODE = Old AmpStandbyMode		//2020-04-29 20pncr		
	INT8U SumAlarm = NORMAL;
	INT8U AmpInx = 0;	//2019-10-14 AMP,Mimo Standby mode 
	
	if ( (AmpUseFlagReturnFunc(PAU_WLTE21_S_INX) == _USE) &&
		 (g_IRoSts->AmpStandbyModePath.PAU_LTE21_S == DISABLE) )	// Amp Service Path
	{
		if (g_IRoSts->IRoAlm.FwdAmpDeviceFail_WLte21_S == ALARM)	SumAlarm = ALARM;
		if (g_IRoSts->IRoAlm.FwdAmpLinkFail_WLte21_S == ALARM)		SumAlarm = ALARM;
		//if ((g_IRoSts->IRoAlm.FwdAmpOnOff_WLte21_S == Alarm) && (Pd_Dig_Alm_Check() == NORMAL))			SumAlarm = ALARM;
		if ((g_SysSts->AmpSts.PauRealAmpOnOff[PAU_WLTE21_S_INX] == ALARM) && (Pd_Dig_Alm_Check() == NORMAL) && (Get_CellSleepModeStep(PAU_WLTE21_S_INX) == FALSE)) SumAlarm = ALARM;	//2020-06-05 20pncr
		if (g_IRoSts->IRoAlm.DrvRvsAmpOnOff_WLte21_S == ALARM)		SumAlarm = ALARM;		
#ifdef NEVER	//2019-10-14 AMP,Mimo Standby mode 
		if (AmpStandByModeEmergencyClearChk(PAU_WLTE21_S_INX) == ALARM)			//2019-05-26 AMP,Mimo Standby mode
		{
			SumAlarm = ALARM;	
			if (EmergencyAlmChk == TRUE)		//2019-10-07 AMP,Mimo Standby mode	
			{
				if (g_SysSts->AmpSts.AmpStandbyModeEmergencyAlmChkFlag == FALSE)
				{	
					g_IRoSts->IRoAlm.AmpStandbyModeEmergencyClearOnOff = ALARM;
					g_SysSts->AmpSts.AmpStandbyModeEmergencyAlmChkFlag = TRUE;
				}
			}
		}
#endif /* NEVER */

		if (EnterChkFlag == TRUE)
		{
			if (g_IRoSts->IRoAlm.FwdAmpDCFail_WLte21_S == ALARM)		SumAlarm = ALARM;
			if (g_IRoSts->IRoAlm.FwdAmpVSWRFail_WLte21_S == ALARM)		SumAlarm = ALARM;
			if (g_IRoSts->IRoAlm.FwdAmpHighTempFail_WLte21_S == ALARM)	SumAlarm = ALARM;
			if (g_IRoSts->IRoAlm.FwdAmpOvrPwrFail_WLte21_S == ALARM)	SumAlarm = ALARM;
			if (g_IRoSts->IRoAlm.LocalFail_WLte21_S == ALARM)			SumAlarm = ALARM;		
			if (g_IRoSts->IRoAlm.RvsAmpFail_WLte21_S == ALARM)			SumAlarm = ALARM;		
//2016-11-15			if (g_IRoSts->IRoAlm.FwdAmpFail_WLte21_S == ALARM)			SumAlarm = ALARM;		
			if (g_IRoSts->IRoAlm.RvsOverIn_WLte21_S == ALARM)			SumAlarm = ALARM;		
			if (g_IRoSts->IRoAlm.DpdMdlAlm_WLte21_S == ALARM)			SumAlarm = ALARM;		
		}
	}



	if ( (AmpUseFlagReturnFunc(PAU_2G_LTE08_S_INX) == _USE) &&
		 (g_IRoSts->AmpStandbyModePath.PAU_2G_LTE08_S == DISABLE) )	// Amp Service Path
	{
		if (g_IRoSts->IRoAlm.FwdAmpDeviceFail_2G_Lte08_S == ALARM)		SumAlarm = ALARM;
		if (g_IRoSts->IRoAlm.FwdAmpLinkFail_2G_Lte08_S == ALARM)		SumAlarm = ALARM;
		//if ((g_IRoSts->IRoAlm.FwdAmpOnOff_2G_Lte08_S == Alarm) && (Pd_Dig_Alm_Check() == NORMAL))			SumAlarm = ALARM;
		if ((g_SysSts->AmpSts.PauRealAmpOnOff[PAU_2G_LTE08_S_INX] == ALARM) && (Pd_Dig_Alm_Check() == NORMAL) && (Get_CellSleepModeStep(PAU_2G_LTE08_S_INX) == FALSE)) SumAlarm = ALARM;	//2020-06-05 20pncr
		if (g_IRoSts->IRoAlm.DrvRvsAmpOnOff_2G_Lte08_S == ALARM)		SumAlarm = ALARM;		
#ifdef NEVER		//2019-10-14 AMP,Mimo Standby mode 
		if (AmpStandByModeEmergencyClearChk(PAU_2G_LTE08_S_INX) == ALARM)			//2019-05-26 AMP,Mimo Standby mode
		{
			SumAlarm = ALARM;	
			if (EmergencyAlmChk == TRUE)		//2019-10-07 AMP,Mimo Standby mode	
			{
				if (g_SysSts->AmpSts.AmpStandbyModeEmergencyAlmChkFlag == FALSE)
				{	
					g_IRoSts->IRoAlm.AmpStandbyModeEmergencyClearOnOff = ALARM;
					g_SysSts->AmpSts.AmpStandbyModeEmergencyAlmChkFlag = TRUE;
				}
			}
		}
#endif /* NEVER */
		
		if (EnterChkFlag == TRUE)
		{
			if (g_IRoSts->IRoAlm.FwdAmpDCFail_2G_Lte08_S == ALARM)		SumAlarm = ALARM;
			if (g_IRoSts->IRoAlm.FwdAmpVSWRFail_2G_Lte08_S == ALARM)	SumAlarm = ALARM;
			if (g_IRoSts->IRoAlm.FwdAmpHighTempFail_2G_Lte08_S == ALARM)SumAlarm = ALARM;
			if (g_IRoSts->IRoAlm.FwdAmpOvrPwrFail_2G_Lte08_S == ALARM)	SumAlarm = ALARM;
			if (g_IRoSts->IRoAlm.LocalFail_2G_Lte08_S == ALARM)			SumAlarm = ALARM;		
			if (g_IRoSts->IRoAlm.RvsAmpFail_2G_Lte08_S == ALARM)		SumAlarm = ALARM;		
//2016-11-15			if (g_IRoSts->IRoAlm.FwdAmpFail_2G_Lte08_S == ALARM)		SumAlarm = ALARM;		
			if (g_IRoSts->IRoAlm.RvsOverIn_2G_Lte08_S == ALARM)			SumAlarm = ALARM;		
			if (g_IRoSts->IRoAlm.DpdMdlAlm_2G_Lte08_S == ALARM)			SumAlarm = ALARM;		
		}
	}

	if ( (AmpUseFlagReturnFunc(PAU_LTE18_S_INX) == _USE) &&
		 (g_IRoSts->AmpStandbyModePath.PAU_LTE18_S == DISABLE) )	// Amp Service Path
	{
		if (g_IRoSts->IRoAlm.FwdAmpDeviceFail_Lte18_S == ALARM)		SumAlarm = ALARM;
		if (g_IRoSts->IRoAlm.FwdAmpLinkFail_Lte18_S == ALARM)		SumAlarm = ALARM;
		//if ((g_IRoSts->IRoAlm.FwdAmpOnOff_Lte18_S == Alarm) && (Pd_Dig_Alm_Check() == NORMAL))			SumAlarm = ALARM;
		if ((g_SysSts->AmpSts.PauRealAmpOnOff[PAU_LTE18_S_INX] == ALARM) && (Pd_Dig_Alm_Check() == NORMAL) && (Get_CellSleepModeStep(PAU_LTE18_S_INX) == FALSE)) SumAlarm = ALARM;	//2020-06-05 20pncr
		if (g_IRoSts->IRoAlm.DrvRvsAmpOnOff_Lte18_S == ALARM)		SumAlarm = ALARM;		

#ifdef NEVER		//2019-10-14 AMP,Mimo Standby mode 
		if (AmpStandByModeEmergencyClearChk(PAU_LTE18_S_INX) == ALARM)			//2019-05-26 AMP,Mimo Standby mode
		{
			SumAlarm = ALARM;	
			if (EmergencyAlmChk == TRUE)		//2019-10-07 AMP,Mimo Standby mode	
			{
				if (g_SysSts->AmpSts.AmpStandbyModeEmergencyAlmChkFlag == FALSE)
				{	
					g_IRoSts->IRoAlm.AmpStandbyModeEmergencyClearOnOff = ALARM;
					g_SysSts->AmpSts.AmpStandbyModeEmergencyAlmChkFlag = TRUE;
				}
			}
		}
#endif /* NEVER */
		
		
		if (EnterChkFlag == TRUE)
		{
			if (g_IRoSts->IRoAlm.FwdAmpDCFail_Lte18_S == ALARM)			SumAlarm = ALARM;
			if (g_IRoSts->IRoAlm.FwdAmpVSWRFail_Lte18_S == ALARM)		SumAlarm = ALARM;
			if (g_IRoSts->IRoAlm.FwdAmpHighTempFail_Lte18_S == ALARM)	SumAlarm = ALARM;
			if (g_IRoSts->IRoAlm.FwdAmpOvrPwrFail_Lte18_S == ALARM)		SumAlarm = ALARM;
			if (g_IRoSts->IRoAlm.LocalFail_Lte18_S == ALARM)			SumAlarm = ALARM;		
			if (g_IRoSts->IRoAlm.RvsAmpFail_Lte18_S == ALARM)			SumAlarm = ALARM;		
//2016-11-15			if (g_IRoSts->IRoAlm.FwdAmpFail_Lte18_S == ALARM)			SumAlarm = ALARM;		
			if (g_IRoSts->IRoAlm.RvsOverIn_Lte18_S == ALARM)			SumAlarm = ALARM;		
			if (g_IRoSts->IRoAlm.DpdMdlAlm_Lte18_S == ALARM)			SumAlarm = ALARM;		
		}
	}

	if ( (AmpUseFlagReturnFunc(PAU_LTE26_S_INX) == _USE) &&
		 (g_IRoSts->AmpStandbyModePath.PAU_LTE26_S == DISABLE) )	// Amp Service Path
	{
		if (g_IRoSts->IRoAlm.FwdAmpDeviceFail_Lte26_S == ALARM)			SumAlarm = ALARM;
		if (g_IRoSts->IRoAlm.FwdAmpLinkFail_Lte26_S == ALARM)			SumAlarm = ALARM;
		//if ((g_IRoSts->IRoAlm.FwdAmpOnOff_Lte26_S == Alarm) && (Pd_Dig_Alm_Check() == NORMAL))			SumAlarm = ALARM;
		if ((g_SysSts->AmpSts.PauRealAmpOnOff[PAU_LTE26_S_INX] == ALARM) && (Pd_Dig_Alm_Check() == NORMAL) && (Get_CellSleepModeStep(PAU_LTE26_S_INX) == FALSE)) SumAlarm = ALARM;	//2020-06-05 20pncr
		if (g_IRoSts->IRoAlm.DrvRvsAmpOnOff_Lte26_20M_S == ALARM)		SumAlarm = ALARM;		
		if (g_IRoSts->IRoAlm.DrvRvsAmpOnOff_Lte26_10M_S == ALARM)		SumAlarm = ALARM;		
#ifdef NEVER		//2019-10-14 AMP,Mimo Standby mode 
		if (AmpStandByModeEmergencyClearChk(PAU_LTE26_S_INX) == ALARM)			//2019-05-26 AMP,Mimo Standby mode
		{
			SumAlarm = ALARM;	
			if (EmergencyAlmChk == TRUE)		//2019-10-07 AMP,Mimo Standby mode	
			{
				if (g_SysSts->AmpSts.AmpStandbyModeEmergencyAlmChkFlag == FALSE)
				{	
					g_IRoSts->IRoAlm.AmpStandbyModeEmergencyClearOnOff = ALARM;
					g_SysSts->AmpSts.AmpStandbyModeEmergencyAlmChkFlag = TRUE;
				}
			}
		}
#endif /* NEVER */
		
		if (EnterChkFlag == TRUE)
		{
			if (g_IRoSts->IRoAlm.FwdAmpDCFail_Lte26_S == ALARM)			SumAlarm = ALARM;
			if (g_IRoSts->IRoAlm.FwdAmpVSWRFail_Lte26_S == ALARM)		SumAlarm = ALARM;
			if (g_IRoSts->IRoAlm.FwdAmpHighTempFail_Lte26_S == ALARM)	SumAlarm = ALARM;
			if (g_IRoSts->IRoAlm.FwdAmpOvrPwrFail_Lte26_S == ALARM)		SumAlarm = ALARM;
//2016-11-15			if (g_IRoSts->IRoAlm.FwdAmpFail_Lte26_20M_10M_S == ALARM)	SumAlarm = ALARM;		
			if (g_IRoSts->IRoAlm.LocalFail_Lte26_20M_S == ALARM)		SumAlarm = ALARM;		
			if (g_IRoSts->IRoAlm.RvsAmpFail_Lte26_20M_S == ALARM)		SumAlarm = ALARM;		
			if (g_IRoSts->IRoAlm.RvsOverIn_Lte26_20M_S == ALARM)		SumAlarm = ALARM;		
			if (g_IRoSts->IRoAlm.LocalFail_Lte26_10M_S == ALARM)		SumAlarm = ALARM;		
			if (g_IRoSts->IRoAlm.RvsAmpFail_Lte26_10M_S == ALARM)		SumAlarm = ALARM;		
			if (g_IRoSts->IRoAlm.RvsOverIn_Lte26_10M_S == ALARM)		SumAlarm = ALARM;		
			if (g_IRoSts->IRoAlm.DpdMdlAlm_Lte26_S == ALARM)			SumAlarm = ALARM;		
		}
	}

	if (GetiRoRcuType() == __MiBOS_IRO_MIMO)
	{

		if ( (AmpUseFlagReturnFunc(PAU_WLTE21_M_INX) == _USE) &&
			 (g_IRoSts->AmpStandbyModePath.PAU_LTE21_M == DISABLE) )	// Amp Service Path
		{
			if (g_IRoSts->IRoAlm.FwdAmpDeviceFail_WLte21_M == ALARM)	SumAlarm = ALARM;
			if (g_IRoSts->IRoAlm.FwdAmpLinkFail_WLte21_M == ALARM)		SumAlarm = ALARM;
			//if ((g_IRoSts->IRoAlm.FwdAmpOnOff_WLte21_M == Alarm) && (Pd_Dig_Alm_Check() == NORMAL))			SumAlarm = ALARM;
			if ((g_SysSts->AmpSts.PauRealAmpOnOff[PAU_WLTE21_M_INX] == ALARM) && (Pd_Dig_Alm_Check() == NORMAL) && (Get_CellSleepModeStep(PAU_WLTE21_M_INX) == FALSE)) SumAlarm = ALARM;	//2020-06-05 20pncr
			if (g_IRoSts->IRoAlm.DrvRvsAmpOnOff_WLte21_M == ALARM)		SumAlarm = ALARM;		
#ifdef NEVER		//2019-10-14 AMP,Mimo Standby mode 
			if (AmpStandByModeEmergencyClearChk(PAU_WLTE21_M_INX) == ALARM)			//2019-05-26 AMP,Mimo Standby mode
			{
				SumAlarm = ALARM;	
				if (EmergencyAlmChk == TRUE)		//2019-10-07 AMP,Mimo Standby mode	
				{
					if (g_SysSts->AmpSts.AmpStandbyModeEmergencyAlmChkFlag == FALSE)
					{	
						g_IRoSts->IRoAlm.AmpStandbyModeEmergencyClearOnOff = ALARM;
						g_SysSts->AmpSts.AmpStandbyModeEmergencyAlmChkFlag = TRUE;
					}
				}
			}
#endif /* NEVER */

			if (EnterChkFlag == TRUE)
			{
				if (g_IRoSts->IRoAlm.FwdAmpDCFail_WLte21_M == ALARM)		SumAlarm = ALARM;
				if (g_IRoSts->IRoAlm.FwdAmpVSWRFail_WLte21_M == ALARM)		SumAlarm = ALARM;
				if (g_IRoSts->IRoAlm.FwdAmpHighTempFail_WLte21_M == ALARM)	SumAlarm = ALARM;
				if (g_IRoSts->IRoAlm.FwdAmpOvrPwrFail_WLte21_M == ALARM)	SumAlarm = ALARM;
				if (g_IRoSts->IRoAlm.LocalFail_WLte21_M == ALARM)			SumAlarm = ALARM;		
				if (g_IRoSts->IRoAlm.RvsAmpFail_WLte21_M == ALARM)			SumAlarm = ALARM;		
//2016-11-15				if (g_IRoSts->IRoAlm.FwdAmpFail_WLte21_M == ALARM)			SumAlarm = ALARM;		
				if (g_IRoSts->IRoAlm.RvsOverIn_WLte21_M == ALARM)			SumAlarm = ALARM;		
				if (g_IRoSts->IRoAlm.DpdMdlAlm_WLte21_M == ALARM)			SumAlarm = ALARM;		
			}
		}
		
		if ( (AmpUseFlagReturnFunc(PAU_LTE08_M_INX) == _USE) &&
			 (g_IRoSts->AmpStandbyModePath.PAU_LTE08_M == DISABLE) )	// Amp Service Path
		{
			if (g_IRoSts->IRoAlm.FwdAmpDeviceFail_Lte08_M == ALARM)		SumAlarm = ALARM;
			if (g_IRoSts->IRoAlm.FwdAmpLinkFail_Lte08_M == ALARM)		SumAlarm = ALARM;
			//if ((g_IRoSts->IRoAlm.FwdAmpOnOff_Lte08_M == Alarm) && (Pd_Dig_Alm_Check() == NORMAL))			SumAlarm = ALARM;
			if ((g_SysSts->AmpSts.PauRealAmpOnOff[PAU_LTE08_M_INX] == ALARM) && (Pd_Dig_Alm_Check() == NORMAL) && (Get_CellSleepModeStep(PAU_LTE08_M_INX) == FALSE)) SumAlarm = ALARM;	//2020-06-05 20pncr
			if (g_IRoSts->IRoAlm.DrvRvsAmpOnOff_Lte08_M == ALARM)		SumAlarm = ALARM;		
#ifdef NEVER		//2019-10-14 AMP,Mimo Standby mode 
			if (AmpStandByModeEmergencyClearChk(PAU_LTE08_M_INX) == ALARM)			//2019-05-26 AMP,Mimo Standby mode
			{
				SumAlarm = ALARM;	
				if (EmergencyAlmChk == TRUE)		//2019-10-07 AMP,Mimo Standby mode	
				{
					if (g_SysSts->AmpSts.AmpStandbyModeEmergencyAlmChkFlag == FALSE)
					{	
						g_IRoSts->IRoAlm.AmpStandbyModeEmergencyClearOnOff = ALARM;
						g_SysSts->AmpSts.AmpStandbyModeEmergencyAlmChkFlag = TRUE;
					}
				}
			}
#endif /* NEVER */

			if (EnterChkFlag == TRUE)
			{
				if (g_IRoSts->IRoAlm.FwdAmpDCFail_Lte08_M == ALARM)		SumAlarm = ALARM;
				if (g_IRoSts->IRoAlm.FwdAmpVSWRFail_Lte08_M == ALARM)	SumAlarm = ALARM;
				if (g_IRoSts->IRoAlm.FwdAmpHighTempFail_Lte08_M == ALARM)SumAlarm = ALARM;
				if (g_IRoSts->IRoAlm.FwdAmpOvrPwrFail_Lte08_M == ALARM)	SumAlarm = ALARM;
				if (g_IRoSts->IRoAlm.LocalFail_Lte08_M == ALARM)		SumAlarm = ALARM;		
				if (g_IRoSts->IRoAlm.RvsAmpFail_Lte08_M == ALARM)		SumAlarm = ALARM;		
//2016-11-15				if (g_IRoSts->IRoAlm.FwdAmpFail_Lte08_M == ALARM)		SumAlarm = ALARM;		
				if (g_IRoSts->IRoAlm.RvsOverIn_Lte08_M == ALARM)		SumAlarm = ALARM;		
				if (g_IRoSts->IRoAlm.DpdMdlAlm_Lte08_M == ALARM)		SumAlarm = ALARM;		
			}
		}

		if ( (AmpUseFlagReturnFunc(PAU_LTE18_M_INX) == _USE) &&
			 (g_IRoSts->AmpStandbyModePath.PAU_LTE18_M == DISABLE) )	// Amp Service Path
		{
			if (g_IRoSts->IRoAlm.FwdAmpDeviceFail_Lte18_M == ALARM)		SumAlarm = ALARM;
			if (g_IRoSts->IRoAlm.FwdAmpLinkFail_Lte18_M == ALARM)		SumAlarm = ALARM;
			//if ((g_IRoSts->IRoAlm.FwdAmpOnOff_Lte18_M == Alarm) && (Pd_Dig_Alm_Check() == NORMAL))			SumAlarm = ALARM;
			if ((g_SysSts->AmpSts.PauRealAmpOnOff[PAU_LTE18_M_INX] == ALARM) && (Pd_Dig_Alm_Check() == NORMAL) && (Get_CellSleepModeStep(PAU_LTE18_M_INX) == FALSE)) SumAlarm = ALARM;	//2020-06-05 20pncr
			if (g_IRoSts->IRoAlm.DrvRvsAmpOnOff_Lte18_M == ALARM)		SumAlarm = ALARM;		
#ifdef NEVER		//2019-10-14 AMP,Mimo Standby mode 
			if (AmpStandByModeEmergencyClearChk(PAU_LTE18_M_INX) == ALARM)			//2019-05-26 AMP,Mimo Standby mode
			{
				SumAlarm = ALARM;	
				if (EmergencyAlmChk == TRUE)		//2019-10-07 AMP,Mimo Standby mode	
				{
					if (g_SysSts->AmpSts.AmpStandbyModeEmergencyAlmChkFlag == FALSE)
					{	
						g_IRoSts->IRoAlm.AmpStandbyModeEmergencyClearOnOff = ALARM;
						g_SysSts->AmpSts.AmpStandbyModeEmergencyAlmChkFlag = TRUE;
					}
				}
			}
#endif /* NEVER */

			if (EnterChkFlag == TRUE)
			{
				if (g_IRoSts->IRoAlm.FwdAmpDCFail_Lte18_M == ALARM)			SumAlarm = ALARM;
				if (g_IRoSts->IRoAlm.FwdAmpVSWRFail_Lte18_M == ALARM)		SumAlarm = ALARM;
				if (g_IRoSts->IRoAlm.FwdAmpHighTempFail_Lte18_M == ALARM)	SumAlarm = ALARM;
				if (g_IRoSts->IRoAlm.FwdAmpOvrPwrFail_Lte18_M == ALARM)		SumAlarm = ALARM;
				if (g_IRoSts->IRoAlm.LocalFail_Lte18_M == ALARM)			SumAlarm = ALARM;		
				if (g_IRoSts->IRoAlm.RvsAmpFail_Lte18_M == ALARM)			SumAlarm = ALARM;		
//2016-11-15				if (g_IRoSts->IRoAlm.FwdAmpFail_Lte18_M == ALARM)			SumAlarm = ALARM;		
				if (g_IRoSts->IRoAlm.RvsOverIn_Lte18_M == ALARM)			SumAlarm = ALARM;		
				if (g_IRoSts->IRoAlm.DpdMdlAlm_Lte18_M == ALARM)			SumAlarm = ALARM;		
			}
		}

		if ( (AmpUseFlagReturnFunc(PAU_LTE26_M_INX) == _USE) &&
			 (g_IRoSts->AmpStandbyModePath.PAU_LTE26_M == DISABLE) )	// Amp Service Path
		{
			if (g_IRoSts->IRoAlm.FwdAmpDeviceFail_Lte26_M == ALARM)			SumAlarm = ALARM;
			if (g_IRoSts->IRoAlm.FwdAmpLinkFail_Lte26_M == ALARM)			SumAlarm = ALARM;
			//if ((g_IRoSts->IRoAlm.FwdAmpOnOff_Lte26_M == Alarm) && (Pd_Dig_Alm_Check() == NORMAL))			SumAlarm = ALARM;
			if ((g_SysSts->AmpSts.PauRealAmpOnOff[PAU_LTE26_M_INX] == ALARM) && (Pd_Dig_Alm_Check() == NORMAL) && (Get_CellSleepModeStep(PAU_LTE26_M_INX) == FALSE)) SumAlarm = ALARM;	//2020-06-05 20pncr
			if (g_IRoSts->IRoAlm.DrvRvsAmpOnOff_Lte26_20M_M == ALARM)		SumAlarm = ALARM;		
			if (g_IRoSts->IRoAlm.DrvRvsAmpOnOff_Lte26_10M_M == ALARM)		SumAlarm = ALARM;		
#ifdef NEVER		//2019-10-14 AMP,Mimo Standby mode 
			if (AmpStandByModeEmergencyClearChk(PAU_LTE26_M_INX) == ALARM)			//2019-05-26 AMP,Mimo Standby mode
			{
				SumAlarm = ALARM;	
				if (EmergencyAlmChk == TRUE)		//2019-10-07 AMP,Mimo Standby mode	
				{
					if (g_SysSts->AmpSts.AmpStandbyModeEmergencyAlmChkFlag == FALSE)
					{	
						g_IRoSts->IRoAlm.AmpStandbyModeEmergencyClearOnOff = ALARM;
						g_SysSts->AmpSts.AmpStandbyModeEmergencyAlmChkFlag = TRUE;
					}
				}
			}
#endif /* NEVER */

			if (EnterChkFlag == TRUE)
			{
				if (g_IRoSts->IRoAlm.FwdAmpDCFail_Lte26_M == ALARM)			SumAlarm = ALARM;
				if (g_IRoSts->IRoAlm.FwdAmpVSWRFail_Lte26_M == ALARM)		SumAlarm = ALARM;
				if (g_IRoSts->IRoAlm.FwdAmpHighTempFail_Lte26_M == ALARM)	SumAlarm = ALARM;
				if (g_IRoSts->IRoAlm.FwdAmpOvrPwrFail_Lte26_M == ALARM)		SumAlarm = ALARM;
//2016-11-15				if (g_IRoSts->IRoAlm.FwdAmpFail_Lte26_20M_10M_M == ALARM)	SumAlarm = ALARM;		
				if (g_IRoSts->IRoAlm.LocalFail_Lte26_20M_M == ALARM)		SumAlarm = ALARM;		
				if (g_IRoSts->IRoAlm.RvsAmpFail_Lte26_20M_M == ALARM)		SumAlarm = ALARM;		
				if (g_IRoSts->IRoAlm.RvsOverIn_Lte26_20M_M == ALARM)		SumAlarm = ALARM;		
				if (g_IRoSts->IRoAlm.LocalFail_Lte26_10M_M == ALARM)		SumAlarm = ALARM;		
				if (g_IRoSts->IRoAlm.RvsAmpFail_Lte26_10M_M == ALARM)		SumAlarm = ALARM;		
				if (g_IRoSts->IRoAlm.RvsOverIn_Lte26_10M_M == ALARM)		SumAlarm = ALARM;		
				if (g_IRoSts->IRoAlm.DpdMdlAlm_Lte26_M == ALARM)			SumAlarm = ALARM;		
			}
		}
	}


			//2019-10-14 AMP,Mimo Standby mode 
	for (AmpInx = 0; AmpInx < PAU_MAX; AmpInx++)
	{
		if (AmpStandByModeEmergencyClearChk(AmpInx)	== ALARM)	//2020-06-05 20pncr	, AsmSchMode) == ALARM)	//2020-04-29 20pncr		//2019-05-26 AMP,Mimo Standby mode
		{
			SumAlarm = ALARM;	


			//semgrep

//2020-06-05 20pncr			{
				if (EmergencyAlmChk == TRUE)		//2019-10-07 AMP,Mimo Standby mode	
				{
					if (g_SysSts->AmpSts.AmpStandbyModeEmergencyAlmChkFlag == FALSE)
					{	
						g_IRoSts->IRoAlm.AmpStandbyModeEmergencyClearOnOff = ALARM;
						g_SysSts->AmpSts.AmpStandbyModeEmergencyAlmChkFlag = TRUE;
					}
				}
//2020-06-05 20pncr			}
			break;
		}
	}




	
	return SumAlarm;
}
#endif /* NEVER */
//////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////

#endif /* NEVER */

#if 0	//2016-10-18	
//////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////
// WCDMA Sector Mode
//////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////

void SectorMode_Ext3G(INT8U *Step)
{
	INT8U ShsInx = 0;
	ST_SubIDStr ID;
	memcpy((INT8U *)&ID, (INT8U *)&g_SysSts->SysSubID, 3);
	SysSubid_Vaild_Check(&ID);
	
	switch(*Step)
	{
		case SEC_EXT3G_AMP_USE_CHECK:
		{
			if (g_IRoSts->WcdmaUse == _USE)	*Step = SEC_EXT3G_UPNODE_QSHS_CHECK;
			else 							*Step = SEC_EXT3G_UPNODE_EXT3G_MODE_UNUSE;

			if (DebugCheckFunc(DEBUG_3TH_SECTOR_MODE_3G, DEBUG_2ND_TX_ENABLE)) 
			{
				fw_dbgf(D_COM_CK, VT_MAGENTA "Ext3G: AMP Check/ NEXT Step[%d]\n" VT_END, *Step);
			}
		}
		break;
			
		case SEC_EXT3G_UPNODE_QSHS_CHECK:
		{
		 	if ( ((ID.QSHS_QHUB >= 0x01) && (ID.QSHS_QHUB <= 0x08)) && 
			 	 ( ((ID.QSHS_QHUB_ID >= 1) && (ID.QSHS_QHUB_ID <= 3)) ||
			   	 ((ID.QSHS_QHUB_ID >= 9) && (ID.QSHS_QHUB_ID <= 11)) ) ) 			//QASHS-RO
			{
					 if ((ID.QSHS_QHUB_ID >= 1) && (ID.QSHS_QHUB_ID <= 3)) ShsInx = ID.QSHS_QHUB_ID - 1;
				else 													   ShsInx = ID.QSHS_QHUB_ID - 9;
				ShsInx %= QSHS_QHUB_MAX;
			
				if (g_SysSts->BroadSts.AddOnBroadcastFirstRecvFlag_QSHS[ShsInx])
				{
					
					if (g_QiSHSBroadSts[ShsInx].BtsUse.Wibro != _USE)
					{
						if (g_QiSHSBroadSts[ShsInx].BtsUse.Ext3G == _USE) 	*Step = SEC_EXT3G_UPNODE_EXT3G_MODE_USE;
						else 												*Step = SEC_EXT3G_UPNODE_QMHS_CHECK;	//둘다 미사용 인경우 MHS정보로 체크
					}
					else *Step = SEC_EXT3G_UPNODE_EXT3G_MODE_UNUSE;		//상위 장비에서 Wibro 사용?? 
				}
				else
				{
					//Time Out Check
					if (g_IRoSts->iTreeSts.QSHS_QHUBSts[ShsInx].QSHS_HUB.Sts == TREE_LINKFAIL) 
					{
						*Step = SEC_EXT3G_UPNODE_EXT3G_MODE_UNUSE;////SEC_EXT3G_UPNODE_END;
					}
				}
			}
			else *Step = SEC_EXT3G_UPNODE_QMHS_CHECK;		//ID가 클릴 경우는 일단 미사용
			
			if (DebugCheckFunc(DEBUG_3TH_SECTOR_MODE_3G, DEBUG_2ND_TX_ENABLE)) 
			{
				fw_dbgf(D_COM_CK, VT_MAGENTA "Ext3G: SHS USE Check/ NEXT Step[%d]\n" VT_END, *Step);
			}
		}
		break;

		case SEC_EXT3G_UPNODE_QMHS_CHECK:
		{
			if (g_SysSts->BroadSts.AddOnBroadcastFirstRecvFlag_QMHS)
			{
				if (g_QiMHSBroadSts->BtsUse.Wibro != _USE)
				{
					if (g_QiMHSBroadSts->BtsUse.Ext3G == _USE)	*Step = SEC_EXT3G_UPNODE_EXT3G_MODE_USE;
					else	
					{
						if (ID.QEMHS == _USE)	//QEMHS 존재 여부
						{
							*Step = SEC_EXT3G_UPNODE_QEMHS_CHECK;
						}
						else *Step = SEC_EXT3G_UPNODE_EXT3G_MODE_UNUSE;		//확장 WCDMA 지원 안함.
					}
				}
				else *Step = SEC_EXT3G_UPNODE_EXT3G_MODE_UNUSE;		//상위 장비에서 Wibro 사용?? 
			}
			else
			{
				//Time Out Check
				if (g_IRoSts->iTreeSts.QMHSSts == TREE_LINKFAIL) 
				{
					*Step = SEC_EXT3G_UPNODE_EXT3G_MODE_UNUSE;// SEC_EXT3G_UPNODE_END;
				}
			}

			if (DebugCheckFunc(DEBUG_3TH_SECTOR_MODE_3G, DEBUG_2ND_TX_ENABLE)) 
			{
				fw_dbgf(D_COM_CK, VT_MAGENTA "Ext3G: MHS USE Check/ NEXT Step[%d]\n" VT_END, *Step);
			}
		}
		break;

		case SEC_EXT3G_UPNODE_QEMHS_CHECK:
		{
			if (g_SysSts->BroadSts.AddOnBroadcastFirstRecvFlag_QEMHS)
			{
				if (g_QEiMHSBroadSts->BtsUse.Wibro != _USE)
				{
					if (g_QEiMHSBroadSts->BtsUse.Ext3G == _USE)	*Step = SEC_EXT3G_UPNODE_EXT3G_MODE_USE;
					else										*Step = SEC_EXT3G_UPNODE_EXT3G_MODE_UNUSE;
				}
				else *Step = SEC_EXT3G_UPNODE_EXT3G_MODE_UNUSE;
			}
			else
			{
				if (g_IRoSts->iTreeSts.QEMHSSts == TREE_LINKFAIL) 
				{
					*Step = SEC_EXT3G_UPNODE_EXT3G_MODE_UNUSE;//SEC_EXT3G_UPNODE_END;
				}
			}
			if (DebugCheckFunc(DEBUG_3TH_SECTOR_MODE_3G, DEBUG_2ND_TX_ENABLE)) 
			{
				fw_dbgf(D_COM_CK, VT_MAGENTA "Ext3G: EMHS USE Check/ NEXT Step[%d]\n" VT_END, *Step);
			}
		}
		break;

		case SEC_EXT3G_UPNODE_EXT3G_MODE_USE:
		{
			g_SysSts->SecSts.SectorMode_3G = SECTOR_MODE_3G_USE;
			*Step = SEC_EXT3G_UPNODE_END;

			if (DebugCheckFunc(DEBUG_3TH_SECTOR_MODE_3G, DEBUG_2ND_TX_ENABLE)) 
			{
				fw_dbgf(D_COM_CK, VT_MAGENTA "Ext3G: Sector Mode USE[%d]/ NEXT Step[%d]\n" VT_END, g_SysSts->SecSts.SectorMode_3G, *Step);
			}
		}
		break;

		case SEC_EXT3G_UPNODE_EXT3G_MODE_UNUSE:
		{
			//OduCtrl->SectorModeUse.Data = QMROSts->SectorModeUse.Data;	
			//OduCtrl->SectorModeUse._3G = _UNUSE;
			//OduCtrl->Flag.SectorModeUse = SET;
			g_SysSts->SecSts.SectorMode_3G = SECTOR_MODE_3G_UNUSE;

			*Step = SEC_EXT3G_UPNODE_END;

			if (DebugCheckFunc(DEBUG_3TH_SECTOR_MODE_3G, DEBUG_2ND_TX_ENABLE)) 
			{
				fw_dbgf(D_COM_CK, VT_MAGENTA "Ext3G: Sector Mode UNUSE[%d]/ NEXT Step[%d]\n" VT_END, g_SysSts->SecSts.SectorMode_3G, *Step);
			}
		}
		break;

		case SEC_EXT3G_UPNODE_END:
		{
			if (DebugCheckFunc(DEBUG_3TH_SECTOR_MODE_3G, DEBUG_2ND_TX_ENABLE)) 
			{
				fw_dbgf(D_COM_CK, VT_MAGENTA "Ext3G: Check END/ NEXT Step[%d]\n" VT_END, *Step);
			}
		}
		break;

		case SEC_EXT3G_UPNODE_ID_ERROR:
		{
			if (DebugCheckFunc(DEBUG_3TH_SECTOR_MODE_3G, DEBUG_2ND_TX_ENABLE)) 
			{
				fw_dbgf(D_COM_CK, VT_MAGENTA "Ext3G: ID Error/ NEXT Step[%d]\n" VT_END, *Step);
			}
		}
		break;
	}

}


void UpNodeSectorMode_Ext3G(INT8U *Step)
{
	//미사용 경우 만 체크.
	INT8U ShsInx = 0;
	ST_SubIDStr ID;

	memcpy((INT8U *)&ID, (INT8U *)&g_SysSts->SysSubID, 3);
	SysSubid_Vaild_Check(&ID);
	
	switch(*Step)
	{
		case SEC_EXT3G_AMP_USE_CHECK:
		{
			if (g_IRoSts->WcdmaUse == _USE)	*Step = SEC_EXT3G_UPNODE_QSHS_CHECK;
			else 							*Step = SEC_EXT3G_UPNODE_EXT3G_MODE_UNUSE;

			if (DebugCheckFunc(DEBUG_3TH_SECTOR_MODE_3G, DEBUG_2ND_TX_ENABLE)) 
			{
				fw_dbgf(D_COM_CK, VT_MAGENTA "Ext3G: WcdmaUse AMP Check/ NEXT Step[%d]\n" VT_END, *Step);
			}
		}
		break;
		
		case SEC_EXT3G_UPNODE_QSHS_CHECK:
		{
		 	if ( ((ID.QSHS_QHUB >= 0x01) && (ID.QSHS_QHUB <= 0x08)) && 
			 	 ( ((ID.QSHS_QHUB_ID >= 1) && (ID.QSHS_QHUB_ID <= 3)) ||
			   	 ((ID.QSHS_QHUB_ID >= 9) && (ID.QSHS_QHUB_ID <= 11)) ) ) 			//QiSHS-RO
			{

				if ((ID.QSHS_QHUB_ID >= 1) && (ID.QSHS_QHUB_ID <= 3))  ShsInx = ID.QSHS_QHUB_ID - 1;
				else 												   ShsInx = ID.QSHS_QHUB_ID - 9;
				ShsInx %= QSHS_QHUB_MAX;
			
				if (g_SysSts->BroadSts.AddOnBroadcastFirstRecvUpNodeFlag_QSHS[ShsInx])
				{
					if (g_QiSHSBroadSts[ShsInx].BtsUse.Wibro != _USE)
					{
						if (g_QiSHSBroadSts[ShsInx].BtsUse.Ext3G == _USE) 	*Step = SEC_EXT3G_AMP_USE_CHECK;//*Step = SEC_EXT3G_UPNODE_EXT3G_MODE_USE;
						else 												*Step = SEC_EXT3G_UPNODE_QMHS_CHECK;	//둘다 미사용 인경우 MHS정보로 체크
					}
					else *Step = SEC_EXT3G_UPNODE_EXT3G_MODE_UNUSE;		//상위 장비에서 Wibro 사용?? 
				}
				else
				{
					//Time Out Check
					if (g_IRoSts->iTreeSts.QSHS_QHUBSts[ShsInx].QSHS_HUB.Sts == TREE_LINKFAIL) 
					{
						*Step = SEC_EXT3G_AMP_USE_CHECK;//SEC_EXT3G_UPNODE_EXT3G_MODE_UNUSE;
					}
				}
			}
			else *Step = SEC_EXT3G_UPNODE_QMHS_CHECK;		//ID가 클릴 경우는 일단 미사용
			
			if (DebugCheckFunc(DEBUG_3TH_SECTOR_MODE_3G, DEBUG_2ND_TX_ENABLE)) 
			{
				fw_dbgf(D_COM_CK, VT_MAGENTA "Ext3G: SHS USE Check/ NEXT Step[%d]\n" VT_END, *Step);
			}
		}
		break;

		case SEC_EXT3G_UPNODE_QMHS_CHECK:
		{
			if (g_SysSts->BroadSts.AddOnBroadcastFirstRecvUpNodeFlag_QMHS)
			{
				if (g_QiMHSBroadSts->BtsUse.Wibro != _USE)
				{
					if (g_QiMHSBroadSts->BtsUse.Ext3G == _USE)	
					{
						*Step = SEC_EXT3G_AMP_USE_CHECK; 
					}
					else	
					{
						if (ID.QEMHS == _USE)	//QEMHS 존재 여부
						{
							*Step = SEC_EXT3G_UPNODE_QEMHS_CHECK;
						}
						else *Step = SEC_EXT3G_UPNODE_EXT3G_MODE_UNUSE;		//확장 WCDMA 지원 안함.
					}
				}
				else *Step = SEC_EXT3G_UPNODE_EXT3G_MODE_UNUSE;		//상위 장비에서 Wibro 사용?? 
			}
			else
			{
				//Time Out Check
				if (g_IRoSts->iTreeSts.QMHSSts == TREE_LINKFAIL) 
				{
					*Step = SEC_EXT3G_AMP_USE_CHECK; 
				}
			}

			if (DebugCheckFunc(DEBUG_3TH_SECTOR_MODE_3G, DEBUG_2ND_TX_ENABLE)) 
			{
				fw_dbgf(D_COM_CK, VT_MAGENTA "Ext3G: MHS USE Check/ NEXT Step[%d]\n" VT_END, *Step);
			}
		}
		break;

		case SEC_EXT3G_UPNODE_QEMHS_CHECK:
		{
			if (g_SysSts->BroadSts.AddOnBroadcastFirstRecvUpNodeFlag_QEMHS)
			{
				if (g_QEiMHSBroadSts->BtsUse.Wibro != _USE)
				{
					if (g_QEiMHSBroadSts->BtsUse.Ext3G == _USE)	*Step = SEC_EXT3G_AMP_USE_CHECK;
					else										*Step = SEC_EXT3G_UPNODE_EXT3G_MODE_UNUSE;
				}
				else *Step = SEC_EXT3G_UPNODE_EXT3G_MODE_UNUSE;
			}
			else
			{
				if (g_IRoSts->iTreeSts.QEMHSSts == TREE_LINKFAIL) 
				{
					*Step = SEC_EXT3G_AMP_USE_CHECK;
				}
			}
			if (DebugCheckFunc(DEBUG_3TH_SECTOR_MODE_3G, DEBUG_2ND_TX_ENABLE)) 
			{
				fw_dbgf(D_COM_CK, VT_MAGENTA "Ext3G: EMHS USE Check/ NEXT Step[%d]\n" VT_END, *Step);
			}
		}
		break;

		case SEC_EXT3G_UPNODE_EXT3G_MODE_UNUSE:
		{
			//OduCtrl->SectorModeUse.Data = QMROSts->SectorModeUse.Data;	
			//OduCtrl->SectorModeUse._3G = _UNUSE;
			//OduCtrl->Flag.SectorModeUse = SET;

			if (g_IRoSts->SectorModeUse._3G == SECTOR_MODE_3G_USE)
			{
				g_SysSts->SecSts.SectorMode_3G = SECTOR_MODE_3G_UNUSE;

				g_SysSts->SecSts.SectorMode3GStep = SEC_EXT3G_UPNODE_END;
			}

			*Step = SEC_EXT3G_AMP_USE_CHECK;//SEC_EXT3G_UPNODE_END;

			if (DebugCheckFunc(DEBUG_3TH_SECTOR_MODE_3G, DEBUG_2ND_TX_ENABLE)) 
			{
				fw_dbgf(D_COM_CK, VT_MAGENTA "Ext3G: Sector Mode UNUSE[%d]/ NEXT Step[%d]\n" VT_END, g_SysSts->SecSts.SectorMode_3G, *Step);
			}
		}
		break;
	}
}


void SectorModeCheckFunc(void)
{
	//2016-08-08 check?
	//siso mimo 둘다 제어?
	//Branch 시간 계

	ST_SubIDStr ID;
	//////SECTOR MODE /////////////////////////////////////////////////////////////////////////////
	SectorMode_Ext3G(&g_SysSts->SecSts.SectorMode3GStep);

	if (g_SysSts->SecSts.SectorMode3GStep == SEC_EXT3G_NO_CHECK) UpNodeSectorMode_Ext3G(&g_SysSts->SecSts.SectorMode3GUpNodeStep);

	if (DebugCheckFunc(DEBUG_3TH_SECTOR_MODE_3G, DEBUG_2ND_TX_ENABLE)) 
	{
		fw_dbgf(D_COM_CK, VT_GREEN "SectorMode3GStep[%d] SectorMode3GUpNodeStep[%d]\n" VT_END, g_SysSts->SecSts.SectorMode3GStep, g_SysSts->SecSts.SectorMode3GUpNodeStep);
	}
	
	//Sector Mode Data 변경시 ODU에 전송.
	if (g_SysSts->SecSts.SectorMode3GStep >= SEC_EXT3G_UPNODE_END)  
	{
		g_OduCtrl->SectorModeUse.Data = 0x00;
		g_OduCtrl->SectorModeUse._3G = g_SysSts->SecSts.SectorMode_3G;
		g_OduCtrl->Flag.SectorModeUse = SET;

		if (DebugCheckFunc(DEBUG_3TH_SECTOR_MODE_3G, DEBUG_2ND_TX_ENABLE)) 
		{
			fw_dbgf(D_COM_CK, VT_MAGENTA "ODU Ctrl SectorModeUse[%d]\n" VT_END, g_OduCtrl->SectorModeUse.Data);
		}

		//Sector 변경 후 Delay 설정.
		{
			//ST_SubIDStr ID;
			
			memcpy((INT8U *)&ID, (INT8U *)&g_SysSts->SysSubID, 3);

			SysSubid_Vaild_Check(&ID);


			if (g_SysSts->SecSts.SectorModeUserCtrl_3G)	//사용자 제어시
			{
				g_SysSts->TimerSts.TimerSectorChangDelayCtrl = get_tickcount();
				g_SysSts->TimerSts.TimerSectorChangDelayCtrlLmt = (Time1Sec*3L);
				g_SysSts->TimerSts.TimerSectorChangDelayCtrlFlag = TRUE;
			}
			else
			{
				g_SysSts->TimerSts.TimerSectorChangDelayCtrl = get_tickcount();
				g_SysSts->TimerSts.TimerSectorChangDelayCtrlLmt = (((((ID.QMHS-1) * 40)*Time1Sec) + ((ID.QRO * 5)*Time1Sec)) + 1);	//2016-08-08 check?
				g_SysSts->TimerSts.TimerSectorChangDelayCtrlFlag = TRUE;
			
#if 0
				if (g_SysSts->SecSts.BandSelectChange == TRUE)
				{
					g_SysSts->SecSts.BandSelectChange = FALSE;
				}
#endif
			}
		}
		
		if (g_SysSts->SecSts.SectorMode3GStep >= SEC_EXT3G_UPNODE_END)
		{
			g_SysSts->SecSts.SectorMode3GStep = SEC_EXT3G_NO_CHECK;
			if (g_SysSts->SecSts.SectorModeUserCtrl_3G) 
			{	
				g_SysSts->SecSts.SectorModeUserCtrl_3G = FALSE;
			}
		}

		g_IRoSts->CurrSectorModeUse.Data = g_OduCtrl[DTU_SISO].SectorModeUse.Data;
		g_IRoSts->SectorModeUse.Data = g_OduCtrl[DTU_SISO].SectorModeUse.Data;

		if (DebugCheckFunc(DEBUG_3TH_SECTOR_MODE_3G, DEBUG_2ND_TX_ENABLE)) 
		{
			fw_dbgf(D_COM_CK, VT_MAGENTA "CurrSectorModeUse[%d]\n" VT_END, g_IRoSts->CurrSectorModeUse.Data);
		}
	}


	if( getcalctimer(g_SysSts->TimerSts.TimerSectorModeCtrl) >= Time1Sec )
	{
		g_SysSts->TimerSts.TimerSectorModeCtrl = get_tickcount();

		if (((g_IRoSts->CurrSectorModeUse._3G != g_SysSts->OduSts.OduSectorModeUse._3G)) && (g_SysSts->OduSts.Odu_FirstRecive[DTU_SISO] == TRUE)) 
		{
			g_OduCtrl[DTU_SISO].SectorModeUse.Data = g_IRoSts->CurrSectorModeUse.Data;
			g_OduCtrl[DTU_SISO].Flag.SectorModeUse = SET;
			//USART1Printf("2Sector Mode Ctrl[0x%x]\n",OduCtrl->SectorModeUse.Data);

			if (DebugCheckFunc(DEBUG_3TH_SECTOR_MODE_3G, DEBUG_2ND_TX_ENABLE)) 
			{
				fw_dbgf(D_COM_CK, VT_MAGENTA "SectorModeUse Ctrl[%d]\n" VT_END, g_IRoSts->CurrSectorModeUse.Data);
			}
		}
	}


	if(( getcalctimer(g_SysSts->TimerSts.TimerSectorChangDelayCtrl) >= g_SysSts->TimerSts.TimerSectorChangDelayCtrlLmt ) &&
	   (g_SysSts->TimerSts.TimerSectorChangDelayCtrlFlag == TRUE) )
	{
		g_SysSts->DelaySts.AutoDelaySetStep = AUTO_DELAY_UP_NODOE_COM_CHECK;
		g_SysSts->TimerSts.TimerSectorChangDelayCtrlFlag = FALSE;
		//TimerCancel(TimerSectorChangDelayCtrl);
	}


}
//////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////

#endif

#if 1
///////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////
// 역방향 사전 진단 기능
///////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////


#define RVS_DIG_IN_PWR_ALM_LMT 		(-160)
#define RVS_DIG_GAIN_REF_LMT 		(-100)		//2017-03-13
//#define RVS_SELF_TEST_DEBUG_USE

void RvsSelfTestFunc(INT8U *Step)
{
#if 1
	INT16S PwrValue;

	INT8U  TotoalLowGainFlag  = FALSE;
	INT8U  TotoalLinkFailFlag = FALSE;
	INT8U  TotoalCwFailFlag   = FALSE;

	INT8U  i = 0;
	INT16S  RvsAttn = 0;
	INT16S  RvsBalanceAttn = 0;
	INT16S  GainBal = 0;			//2017-03-13

	// 1Sec Check

	//USART1Printf("GreenModeRet[%d]\n",GreenModeRet);
	if( getcalctimer(g_SysSts->TimerSts.TimerRvsSelfTest) >= Time1Sec )
	{
		g_SysSts->TimerSts.TimerRvsSelfTest = get_tickcount();
	}
	else return;

	if (DebugCheckFunc(DEBUG_3TH_RVS_SELF_TEST, DEBUG_2ND_TX_ENABLE)) 
	{
		fw_dbgf( D_COM_CK, VT_BLUE "RvsSelfTestOnOff[%d], Step[%d]\n" VT_END, g_SysSts->SelfSts.RvsSelfTestOnOff, *Step);
	}
	
	switch(*Step)
	{
		case RVS_SELF_TEST_NO_CHECK:
			if (g_SysSts->SelfSts.RvsSelfTestOnOff == ENABLE)
			{
				for ( i = 0; i < PAU_PATH_INX_MAX; i++)	//2016-05-24
				{
					g_SysSts->SelfSts.LowGainFlag[i] = FALSE;
					g_SysSts->SelfSts.LinkFailFlag[i] = FALSE;
					g_SysSts->SelfSts.CwFailFlag[i] = FALSE;
				}
			
				g_SysSts->SelfSts.RvsSelfTestCnt = 0;
				*Step = RVS_SELF_TEST_ON_CHECK;

				if (DebugCheckFunc(DEBUG_3TH_RVS_SELF_TEST, DEBUG_2ND_TX_ENABLE)) 
				{
					fw_dbgf( D_COM_CK, VT_BLUE "RVS_SELF_TEST_NO_CHECK : Rvs Test Start / Next Step[%d]\n" VT_END, *Step);
				}				
			}
		break;

		case RVS_SELF_TEST_ON_CHECK:
			if (g_SysSts->SelfSts.RvsSelfTestOnOff == ENABLE)
			{
				if (g_SysSts->SelfSts.RvsSelfTestCnt++ > 2)
				{
					//CW ALL ON
					if (g_IRoSts->BandSelect_Lte26 == LTE26_BANDSEL_10M)
					{
						CWAllOn(_USE, _UNUSE);		//2016-06-22	RvsSelfTest, 2.6G 10M
					}
					else
					{
						CWAllOn(_USE, _USE);		//2016-06-22	RvsSelfTest, 2.6G 20M
					}
					
					
					if (DebugCheckFunc(DEBUG_3TH_RVS_SELF_TEST, DEBUG_2ND_TX_ENABLE)) 
					{
						fw_dbgf( D_COM_CK, VT_BLUE "CW ON Ctrl, Lte2.6 BandSel[%d]\n" VT_END, g_IRoSts->BandSelect_Lte26);		//2016-06-22	RvsSelfTest
					}	
					
					g_IRoSts->RvsMDLSelfTestResult.Result = RVS_SELF_RESULT_TESTING;
					//QMROSts->RvsMDLSelfTestResult.Data = 0x00; 	//Clear

					if (g_SysSts->SelfSts.RvsSelfTestCnt++ > 4)
					{
						g_SysSts->SelfSts.RvsSelfTestCnt = 0;

						//RvsSelfTestCheckCnt = 0;
						for ( i = 0; i < PAU_PATH_INX_MAX; i++)	//2016-05-24
						{
							//SelfRvsPwrValue[i] = -600;
							//SelfRvsAttn[i] = 0;
							//SelfRvsBalanceAttn[i] = 0;

							g_SysSts->SelfSts.RvsSelfTestOkFlag[i] = FALSE;
						}					
						
						*Step = RVS_SELF_TEST_CW_ON_CHECK;
					}

//					if (g_IRoSts->Lte21SisoUse == _USE) g_IRoSts->CW0OnOff_Lte21_S = g_SysSts->AmpSts.CW0OnOff_Lte21_S;
//					if (g_IRoSts->Lte21MimoUse == _USE) g_IRoSts->CW0OnOff_Lte21_M = g_SysSts->AmpSts.CW0OnOff_Lte21_M;

				}

				if (DebugCheckFunc(DEBUG_3TH_RVS_SELF_TEST, DEBUG_2ND_TX_ENABLE)) 
				{
					fw_dbgf( D_COM_CK, VT_BLUE "RVS_SELF_TEST_ON_CHECK : RvsSelfTestCnt[%d]/ Next Step[%d]\n" VT_END, g_SysSts->SelfSts.RvsSelfTestCnt, *Step);
				}					
			}
			else
			{
				CWAllOff();
				g_IRoSts->RvsMDLSelfTestResult.Result = RVS_SELF_RESULT_ETC_FAIL;
				*Step = RVS_SELF_TEST_NO_CHECK;	

				if (DebugCheckFunc(DEBUG_3TH_RVS_SELF_TEST, DEBUG_2ND_TX_ENABLE)) 
				{
					fw_dbgf( D_COM_CK, VT_BLUE "RVS_SELF_TEST_ON_CHECK : CW ALL OFF Ctrl Result[%d]/ Next Step[%d]\n" VT_END, g_IRoSts->RvsMDLSelfTestResult.Result, *Step);
				}				
			}
		break;

		case RVS_SELF_TEST_CW_ON_CHECK:
			if (g_SysSts->SelfSts.RvsSelfTestOnOff == ENABLE)
			{
				if (g_SysSts->SelfSts.RvsSelfTestCnt++ > 5)
				{
					if (DebugCheckFunc(DEBUG_3TH_RVS_SELF_TEST, DEBUG_2ND_TX_ENABLE)) 
					{
						fw_dbgf( D_COM_CK, VT_BLUE "RVS_SELF_TEST_CW_ON_CHECK : CW ON/OFF : LTE21-S[%d],LTE21-M[%d],LTE-08-S[%d],LTE-08-M[%d],LTE-18-S[%d],LTE-18-M[%d],LTE-26-20M-S[%d],LTE-26-20M-M[%d],LTE-26-10M-S[%d],LTE-26-10M-M[%d]\n" VT_END, 
									g_IRoSts->CWOnOff_Lte21_S, g_IRoSts->CWOnOff_Lte21_M, 
									g_IRoSts->CWOnOff_Lte08_S, g_IRoSts->CWOnOff_Lte08_M, 
									g_IRoSts->CWOnOff_Lte18_S, g_IRoSts->CWOnOff_Lte18_M,
									g_IRoSts->CWOnOff_Lte26_20M_S, g_IRoSts->CWOnOff_Lte26_20M_M,
									g_IRoSts->CWOnOff_Lte26_10M_S, g_IRoSts->CWOnOff_Lte26_10M_M );
					}	

				
					if (AmpUseFlagReturnFunc(PAU_WLTE21_S_INX) == _USE)		//2017-01-24 tnl (g_IRoSts->Lte21SisoUse == _USE)
					{
						if ( ((g_IRoSts->Lte21SisoUse == _USE) && (g_IRoSts->CWOnOff_Lte21_S == ENABLE)) ||
							 ((g_IRoSts->WcdmaUse == _USE) && (g_IRoSts->CWOnOff_3G_S == ENABLE)) )
						
						{
								 if (g_IRoSts->Lte21SisoUse == _USE) PwrValue = RvsDigInPwrCal((INT8S *)&g_IRoSts->Rvs0DigInPwr.Lte21[0]);
							else if (g_IRoSts->WcdmaUse == _USE) 	 PwrValue = RvsDigInPwrCal((INT8S *)&g_IRoSts->Rvs0DigInPwr.Wcdma[0]);	

							//if (RvsSelfTestCnt > 7) PwrValue = -300;
							//if (RvsSelfTestCnt != 9) PwrValue = -300;

							
							RvsAttn = g_IRoSts->Rvs0Attn.WLte21_S * 5;				//0.5->0.1 Step
							
							if (g_IRoSts->RvsGainBalanceOnOff.WLte21_S == ENABLE) RvsBalanceAttn = g_IRoSts->RvsGainBalance_Lte21_S * 5;	//2016-11-09	0.5Step 	10; //1->0.1 Step
							else 												  RvsBalanceAttn = 0;

								 if ((PwrValue + (INT16S)RvsAttn + (INT16S)RvsBalanceAttn) < RVS_DIG_IN_PWR_ALM_LMT) 	g_SysSts->SelfSts.LowGainFlag[PAU_WLTE21_S_INX] = TRUE;
							else if (g_IRoSts->IRoAlm.FwdAmpLinkFail_WLte21_S == ALARM) 								g_SysSts->SelfSts.LinkFailFlag[PAU_WLTE21_S_INX] = TRUE;

							if ((PwrValue + (INT16S)RvsAttn + (INT16S)RvsBalanceAttn) < RVS_DIG_GAIN_REF_LMT)
								 GainBal = abs(RVS_DIG_GAIN_REF_LMT - (PwrValue + (INT16S)RvsAttn + (INT16S)RvsBalanceAttn)) / 5;	//2017-03-13	0.1->0.5 Step
							else GainBal = 0;
							g_IRoSts->RvsMDLSelfTestGainResult.WLte21_S = GainBal;											//2017-03-13

							if (g_SysSts->SelfSts.LowGainFlag[PAU_WLTE21_S_INX] || g_SysSts->SelfSts.LinkFailFlag[PAU_WLTE21_S_INX]) g_IRoSts->RvsMDLSelfTestResult.WLte21_S = ALARM;
							else 							 									 	 								 g_IRoSts->RvsMDLSelfTestResult.WLte21_S = NORMAL;

							if (g_SysSts->SelfSts.RvsSelfTestOkFlag[PAU_WLTE21_S_INX] == FALSE)		//한번이라 성공 하지 못을 경우 
							{
								if (g_IRoSts->RvsMDLSelfTestResult.WLte21_S == NORMAL) g_SysSts->SelfSts.RvsSelfTestOkFlag[PAU_WLTE21_S_INX] = TRUE;
							}

							if (DebugCheckFunc(DEBUG_3TH_RVS_SELF_TEST, DEBUG_2ND_TX_ENABLE)) 
							{
								fw_dbgf( D_COM_CK, VT_BLUE "LTE-21 S : PwrValue[%d][0x%X][0x%X],RvsAttn[%d], RvsBalanceAttn[%d], ALARM[%d], OkFlag[%d], GainBal[%d]\n" VT_END, 
											PwrValue, g_IRoSts->Rvs0DigInPwr.Lte21[0], g_IRoSts->Rvs0DigInPwr.Lte21[1],RvsAttn, RvsBalanceAttn, g_IRoSts->RvsMDLSelfTestResult.WLte21_S, g_SysSts->SelfSts.RvsSelfTestOkFlag[PAU_WLTE21_S_INX],GainBal);
							}	
						}
						else
						{
							g_IRoSts->RvsMDLSelfTestResult.WLte21_S = ALARM;
							if (g_IRoSts->IRoAlm.FwdAmpLinkFail_WLte21_S == ALARM) 	g_SysSts->SelfSts.LinkFailFlag[PAU_WLTE21_S_INX] = TRUE;
							else 												  	g_SysSts->SelfSts.CwFailFlag[PAU_WLTE21_S_INX] = TRUE;
						}
					}
					else
					{
						g_IRoSts->RvsMDLSelfTestResult.WLte21_S = NORMAL; 
						g_IRoSts->RvsMDLSelfTestGainResult.WLte21_S = RVS_SELF_UNUSE; 		//2017-03-13
					}

					if ((g_IRoSts->Lte21MimoUse == _USE) && (GetiRoRcuType() == __MiBOS_IRO_MIMO))
					{
						if (g_IRoSts->CWOnOff_Lte21_M == ENABLE)
						{
							PwrValue = RvsDigInPwrCal((INT8S *)&g_IRoSts->Rvs1DigInPwr.Lte21[0]);

							//if (RvsSelfTestCnt > 7) PwrValue = -300;
							//if (RvsSelfTestCnt != 9) PwrValue = -300;
							
							RvsAttn = g_IRoSts->Rvs0Attn.WLte21_M * 5;				//0.5->0.1 Step
							
							if (g_IRoSts->RvsGainBalanceOnOff.WLte21_M == ENABLE) RvsBalanceAttn = g_IRoSts->RvsGainBalance_Lte21_M * 5;	//2016-11-09	0.5Step 	 * 10; //1->0.1 Step
							else 													  RvsBalanceAttn = 0;

								 if ((PwrValue + (INT16S)RvsAttn + (INT16S)RvsBalanceAttn) < RVS_DIG_IN_PWR_ALM_LMT) 	g_SysSts->SelfSts.LowGainFlag[PAU_WLTE21_M_INX] = TRUE;
							else if (g_IRoSts->IRoAlm.FwdAmpLinkFail_WLte21_M == ALARM) 								g_SysSts->SelfSts.LinkFailFlag[PAU_WLTE21_M_INX] = TRUE;

							if ((PwrValue + (INT16S)RvsAttn + (INT16S)RvsBalanceAttn) < RVS_DIG_GAIN_REF_LMT)
								 GainBal = abs(RVS_DIG_GAIN_REF_LMT - (PwrValue + (INT16S)RvsAttn + (INT16S)RvsBalanceAttn)) / 5;	//2017-03-13	0.1->0.5 Step
							else GainBal = 0;
							g_IRoSts->RvsMDLSelfTestGainResult.WLte21_M = GainBal;											//2017-03-13


							if (g_SysSts->SelfSts.LowGainFlag[PAU_WLTE21_M_INX] || g_SysSts->SelfSts.LinkFailFlag[PAU_WLTE21_M_INX]) g_IRoSts->RvsMDLSelfTestResult.WLte21_M = ALARM;
							else 							 									 		 							 g_IRoSts->RvsMDLSelfTestResult.WLte21_M = NORMAL;

							if (g_SysSts->SelfSts.RvsSelfTestOkFlag[PAU_WLTE21_M_INX] == FALSE)		//한번이라 성공 하지 못을 경우 
							{
								if (g_IRoSts->RvsMDLSelfTestResult.WLte21_M == NORMAL) g_SysSts->SelfSts.RvsSelfTestOkFlag[PAU_WLTE21_M_INX] = TRUE;
							}

							if (DebugCheckFunc(DEBUG_3TH_RVS_SELF_TEST, DEBUG_2ND_TX_ENABLE)) 
							{
								fw_dbgf( D_COM_CK, VT_BLUE "LTE-21 M : PwrValue[%d][0x%X][0x%X],RvsAttn[%d], RvsBalanceAttn[%d], ALARM[%d], OkFlag[%d], GainBal[%d]\n" VT_END, 
											PwrValue, g_IRoSts->Rvs1DigInPwr.Lte21[0], g_IRoSts->Rvs1DigInPwr.Lte21[1],RvsAttn, RvsBalanceAttn, g_IRoSts->RvsMDLSelfTestResult.WLte21_M, g_SysSts->SelfSts.RvsSelfTestOkFlag[PAU_WLTE21_M_INX],GainBal);
							}	
						}
						else
						{
							g_IRoSts->RvsMDLSelfTestResult.WLte21_M = ALARM;
							if (g_IRoSts->IRoAlm.FwdAmpLinkFail_WLte21_M == ALARM) 	g_SysSts->SelfSts.LinkFailFlag[PAU_WLTE21_M_INX] = TRUE;
							else 												  	g_SysSts->SelfSts.CwFailFlag[PAU_WLTE21_M_INX] = TRUE;
						}
					}
					else  
					{
						g_IRoSts->RvsMDLSelfTestResult.WLte21_M = NORMAL; 
						g_IRoSts->RvsMDLSelfTestGainResult.WLte21_M = RVS_SELF_UNUSE; 		//2017-03-13
					}

					if (AmpUseFlagReturnFunc(PAU_2G_LTE08_S_INX) == _USE)		//2017-01-24 tnl (g_IRoSts->Lte08SisoUse == _USE)
					{
						if ( ((g_IRoSts->Lte08SisoUse == _USE) && (g_IRoSts->CWOnOff_Lte08_S == ENABLE)) ||
							 ((g_IRoSts->CdmaUse == _USE) && (g_IRoSts->CWOnOff_2G_S == ENABLE)) )
						{

								 if (g_IRoSts->Lte08SisoUse == _USE) PwrValue = RvsDigInPwrCal((INT8S *)&g_IRoSts->Rvs0DigInPwr.Lte08[0]);
							else if (g_IRoSts->CdmaUse == _USE) 	 PwrValue = RvsDigInPwrCal((INT8S *)&g_IRoSts->Rvs0DigInPwr.Cdma[0]);	

							//if (RvsSelfTestCnt > 7) PwrValue = -300;
							//if (RvsSelfTestCnt != 9) PwrValue = -300;
							
							RvsAttn = g_IRoSts->Rvs0Attn._2G_Lte08_S * 5;				//0.5->0.1 Step
							
							if (g_IRoSts->RvsGainBalanceOnOff._2G_Lte08_S == ENABLE) RvsBalanceAttn = g_IRoSts->RvsGainBalance_2G_Lte08_S * 5;	//2016-11-09	0.5Step 	 * 10; //1->0.1 Step
							else 												 	 RvsBalanceAttn = 0;

								 if ((PwrValue + (INT16S)RvsAttn + (INT16S)RvsBalanceAttn) < RVS_DIG_IN_PWR_ALM_LMT) 	g_SysSts->SelfSts.LowGainFlag[PAU_2G_LTE08_S_INX] = TRUE;
							else if (g_IRoSts->IRoAlm.FwdAmpLinkFail_2G_Lte08_S == ALARM) 								g_SysSts->SelfSts.LinkFailFlag[PAU_2G_LTE08_S_INX] = TRUE;

							if ((PwrValue + (INT16S)RvsAttn + (INT16S)RvsBalanceAttn) < RVS_DIG_GAIN_REF_LMT)
								 GainBal = abs(RVS_DIG_GAIN_REF_LMT - (PwrValue + (INT16S)RvsAttn + (INT16S)RvsBalanceAttn)) / 5;	//2017-03-13	0.1->0.5 Step
							else GainBal = 0;
							g_IRoSts->RvsMDLSelfTestGainResult._2G_Lte08_S = GainBal;											//2017-03-13

							if (g_SysSts->SelfSts.LowGainFlag[PAU_2G_LTE08_S_INX] || g_SysSts->SelfSts.LinkFailFlag[PAU_2G_LTE08_S_INX]) g_IRoSts->RvsMDLSelfTestResult._2G_Lte08_S = ALARM;
							else 							 									 	 							   	     g_IRoSts->RvsMDLSelfTestResult._2G_Lte08_S = NORMAL;

							if (g_SysSts->SelfSts.RvsSelfTestOkFlag[PAU_2G_LTE08_S_INX] == FALSE)		//한번이라 성공 하지 못을 경우 
							{
								if (g_IRoSts->RvsMDLSelfTestResult._2G_Lte08_S == NORMAL) g_SysSts->SelfSts.RvsSelfTestOkFlag[PAU_2G_LTE08_S_INX] = TRUE;
							}

							if (DebugCheckFunc(DEBUG_3TH_RVS_SELF_TEST, DEBUG_2ND_TX_ENABLE)) 
							{
								fw_dbgf( D_COM_CK, VT_BLUE "LTE-08 S : PwrValue[%d][0x%X][0x%X],RvsAttn[%d], RvsBalanceAttn[%d], ALARM[%d], OkFlag[%d], GainBal[%d]\n" VT_END, 
											PwrValue, g_IRoSts->Rvs0DigInPwr.Lte08[0], g_IRoSts->Rvs0DigInPwr.Lte08[1],RvsAttn, RvsBalanceAttn, g_IRoSts->RvsMDLSelfTestResult._2G_Lte08_S, g_SysSts->SelfSts.RvsSelfTestOkFlag[PAU_2G_LTE08_S_INX],GainBal);
							}	
						}
						else
						{
							g_IRoSts->RvsMDLSelfTestResult._2G_Lte08_S = ALARM;
							if (g_IRoSts->IRoAlm.FwdAmpLinkFail_2G_Lte08_S == ALARM) 	g_SysSts->SelfSts.LinkFailFlag[PAU_2G_LTE08_S_INX] = TRUE;
							else 												  		g_SysSts->SelfSts.CwFailFlag[PAU_2G_LTE08_S_INX] = TRUE;
						}
					}
					else  
					{
						g_IRoSts->RvsMDLSelfTestResult._2G_Lte08_S = NORMAL; 
						g_IRoSts->RvsMDLSelfTestGainResult._2G_Lte08_S = RVS_SELF_UNUSE; 		//2017-03-13
					}

					if ((g_IRoSts->Lte08MimoUse == _USE) && (GetiRoRcuType() == __MiBOS_IRO_MIMO))
					{
						if (g_IRoSts->CWOnOff_Lte08_M == ENABLE)
						{
							PwrValue = RvsDigInPwrCal((INT8S *)&g_IRoSts->Rvs1DigInPwr.Lte08[0]);

							//if (RvsSelfTestCnt > 7) PwrValue = -300;
							//if (RvsSelfTestCnt != 9) PwrValue = -300;
							
							RvsAttn = g_IRoSts->Rvs0Attn.Lte08_M * 5;				//0.5->0.1 Step
							
							if (g_IRoSts->RvsGainBalanceOnOff.Lte08_M == ENABLE) RvsBalanceAttn = g_IRoSts->RvsGainBalance_Lte08_M * 5;	//2016-11-09	0.5Step 	 * 10; //1->0.1 Step
							else 												 RvsBalanceAttn = 0;

								 if ((PwrValue + (INT16S)RvsAttn + (INT16S)RvsBalanceAttn) < RVS_DIG_IN_PWR_ALM_LMT) 	g_SysSts->SelfSts.LowGainFlag[PAU_LTE08_M_INX] = TRUE;
							else if (g_IRoSts->IRoAlm.FwdAmpLinkFail_Lte08_M == ALARM) 									g_SysSts->SelfSts.LinkFailFlag[PAU_LTE08_M_INX] = TRUE;

							if ((PwrValue + (INT16S)RvsAttn + (INT16S)RvsBalanceAttn) < RVS_DIG_GAIN_REF_LMT)
								 GainBal = abs(RVS_DIG_GAIN_REF_LMT - (PwrValue + (INT16S)RvsAttn + (INT16S)RvsBalanceAttn)) / 5;	//2017-03-13	0.1->0.5 Step
							else GainBal = 0;
							g_IRoSts->RvsMDLSelfTestGainResult.Lte08_M = GainBal;											//2017-03-13

							if (g_SysSts->SelfSts.LowGainFlag[PAU_LTE08_M_INX] || g_SysSts->SelfSts.LinkFailFlag[PAU_LTE08_M_INX]) g_IRoSts->RvsMDLSelfTestResult.Lte08_M = ALARM;
							else 							 									 		 						   g_IRoSts->RvsMDLSelfTestResult.Lte08_M = NORMAL;

							if (g_SysSts->SelfSts.RvsSelfTestOkFlag[PAU_LTE08_M_INX] == FALSE)		//한번이라 성공 하지 못을 경우 
							{
								if (g_IRoSts->RvsMDLSelfTestResult.Lte08_M == NORMAL) g_SysSts->SelfSts.RvsSelfTestOkFlag[PAU_LTE08_M_INX] = TRUE;
							}

							if (DebugCheckFunc(DEBUG_3TH_RVS_SELF_TEST, DEBUG_2ND_TX_ENABLE)) 
							{
								fw_dbgf( D_COM_CK, VT_BLUE "LTE-08 M : PwrValue[%d][0x%X][0x%X],RvsAttn[%d], RvsBalanceAttn[%d], ALARM[%d], OkFlag[%d], GainBal[%d]\n" VT_END, 
											PwrValue, g_IRoSts->Rvs1DigInPwr.Lte08[0], g_IRoSts->Rvs1DigInPwr.Lte08[1],RvsAttn, RvsBalanceAttn, g_IRoSts->RvsMDLSelfTestResult.Lte08_M, g_SysSts->SelfSts.RvsSelfTestOkFlag[PAU_LTE08_M_INX],GainBal);
							}	
						}
						else
						{
							g_IRoSts->RvsMDLSelfTestResult.Lte08_M = ALARM;
							if (g_IRoSts->IRoAlm.FwdAmpLinkFail_Lte08_M == ALARM) 	g_SysSts->SelfSts.LinkFailFlag[PAU_LTE08_M_INX] = TRUE;
							else 												  	g_SysSts->SelfSts.CwFailFlag[PAU_LTE08_M_INX] = TRUE;
						}
					}
					else  
					{
						g_IRoSts->RvsMDLSelfTestResult.Lte08_M = NORMAL;
						g_IRoSts->RvsMDLSelfTestGainResult.Lte08_M = RVS_SELF_UNUSE; 		//2017-03-13
					}


					if (g_IRoSts->Lte18SisoUse == _USE)
					{
						if (g_IRoSts->CWOnOff_Lte18_S == ENABLE)
						{
							PwrValue = RvsDigInPwrCal((INT8S *)&g_IRoSts->Rvs0DigInPwr.Lte18[0]);

							//if (RvsSelfTestCnt > 7) PwrValue = -300;
							//if (RvsSelfTestCnt != 9) PwrValue = -300;
							
							RvsAttn = g_IRoSts->Rvs0Attn.Lte18_S * 5;				//0.5->0.1 Step
							
							if (g_IRoSts->RvsGainBalanceOnOff.Lte18_S == ENABLE) RvsBalanceAttn = g_IRoSts->RvsGainBalance_Lte18_S * 5;	//2016-11-09	0.5Step 	 * 10; //1->0.1 Step
							else 												 RvsBalanceAttn = 0;

								 if ((PwrValue + (INT16S)RvsAttn + (INT16S)RvsBalanceAttn) < RVS_DIG_IN_PWR_ALM_LMT) 	g_SysSts->SelfSts.LowGainFlag[PAU_LTE18_S_INX] = TRUE;
							else if (g_IRoSts->IRoAlm.FwdAmpLinkFail_Lte18_S == ALARM) 									g_SysSts->SelfSts.LinkFailFlag[PAU_LTE18_S_INX] = TRUE;

							if ((PwrValue + (INT16S)RvsAttn + (INT16S)RvsBalanceAttn) < RVS_DIG_GAIN_REF_LMT)
								 GainBal = abs(RVS_DIG_GAIN_REF_LMT - (PwrValue + (INT16S)RvsAttn + (INT16S)RvsBalanceAttn)) / 5;	//2017-03-13	0.1->0.5 Step
							else GainBal = 0;
							g_IRoSts->RvsMDLSelfTestGainResult.Lte18_S = GainBal;											//2017-03-13

							if (g_SysSts->SelfSts.LowGainFlag[PAU_LTE18_S_INX] || g_SysSts->SelfSts.LinkFailFlag[PAU_LTE18_S_INX]) g_IRoSts->RvsMDLSelfTestResult.Lte18_S = ALARM;
							else 							 									 	 							   g_IRoSts->RvsMDLSelfTestResult.Lte18_S = NORMAL;

							if (g_SysSts->SelfSts.RvsSelfTestOkFlag[PAU_LTE18_S_INX] == FALSE)		//한번이라 성공 하지 못을 경우 
							{
								if (g_IRoSts->RvsMDLSelfTestResult.Lte18_S == NORMAL) g_SysSts->SelfSts.RvsSelfTestOkFlag[PAU_LTE18_S_INX] = TRUE;
							}

							if (DebugCheckFunc(DEBUG_3TH_RVS_SELF_TEST, DEBUG_2ND_TX_ENABLE)) 
							{
								fw_dbgf( D_COM_CK, VT_BLUE "LTE-18 S : PwrValue[%d][0x%X][0x%X],RvsAttn[%d], RvsBalanceAttn[%d], ALARM[%d], OkFlag[%d], GainBal[%d]\n" VT_END, 
											PwrValue, g_IRoSts->Rvs0DigInPwr.Lte18[0], g_IRoSts->Rvs0DigInPwr.Lte18[1],RvsAttn, RvsBalanceAttn, g_IRoSts->RvsMDLSelfTestResult.Lte18_S, g_SysSts->SelfSts.RvsSelfTestOkFlag[PAU_LTE18_S_INX],GainBal);
							}	
						}
						else
						{
							g_IRoSts->RvsMDLSelfTestResult.Lte18_S = ALARM;
							if (g_IRoSts->IRoAlm.FwdAmpLinkFail_Lte18_S == ALARM) 	g_SysSts->SelfSts.LinkFailFlag[PAU_LTE18_S_INX] = TRUE;
							else 												  	g_SysSts->SelfSts.CwFailFlag[PAU_LTE18_S_INX] = TRUE;
						}
					}
					else  
					{
						g_IRoSts->RvsMDLSelfTestResult.Lte18_S = NORMAL; 
						g_IRoSts->RvsMDLSelfTestGainResult.Lte18_S = RVS_SELF_UNUSE; 		//2017-03-13
					}

					if ((g_IRoSts->Lte18MimoUse == _USE) && (GetiRoRcuType() == __MiBOS_IRO_MIMO))
					{
						if (g_IRoSts->CWOnOff_Lte18_M == ENABLE)
						{
							PwrValue = RvsDigInPwrCal((INT8S *)&g_IRoSts->Rvs1DigInPwr.Lte18[0]);

							//if (RvsSelfTestCnt > 7) PwrValue = -300;
							//if (RvsSelfTestCnt != 9) PwrValue = -300;
							
							RvsAttn = g_IRoSts->Rvs0Attn.Lte18_M * 5;				//0.5->0.1 Step
							
							if (g_IRoSts->RvsGainBalanceOnOff.Lte18_M == ENABLE) RvsBalanceAttn = g_IRoSts->RvsGainBalance_Lte18_M * 5;	//2016-11-09	0.5Step 	 * 10; //1->0.1 Step
							else 												 RvsBalanceAttn = 0;

								 if ((PwrValue + (INT16S)RvsAttn + (INT16S)RvsBalanceAttn) < RVS_DIG_IN_PWR_ALM_LMT) 	g_SysSts->SelfSts.LowGainFlag[PAU_LTE18_M_INX] = TRUE;
							else if (g_IRoSts->IRoAlm.FwdAmpLinkFail_Lte18_M == ALARM) 									g_SysSts->SelfSts.LinkFailFlag[PAU_LTE18_M_INX] = TRUE;

							if ((PwrValue + (INT16S)RvsAttn + (INT16S)RvsBalanceAttn) < RVS_DIG_GAIN_REF_LMT)
								 GainBal = abs(RVS_DIG_GAIN_REF_LMT - (PwrValue + (INT16S)RvsAttn + (INT16S)RvsBalanceAttn)) / 5;	//2017-03-13	0.1->0.5 Step
							else GainBal = 0;
							g_IRoSts->RvsMDLSelfTestGainResult.Lte18_M = GainBal;											//2017-03-13

							if (g_SysSts->SelfSts.LowGainFlag[PAU_LTE18_M_INX] || g_SysSts->SelfSts.LinkFailFlag[PAU_LTE18_M_INX]) g_IRoSts->RvsMDLSelfTestResult.Lte18_M = ALARM;
							else 							 									 		 						   g_IRoSts->RvsMDLSelfTestResult.Lte18_M = NORMAL;

							if (g_SysSts->SelfSts.RvsSelfTestOkFlag[PAU_LTE18_M_INX] == FALSE)		//한번이라 성공 하지 못을 경우 
							{
								if (g_IRoSts->RvsMDLSelfTestResult.Lte18_M == NORMAL) g_SysSts->SelfSts.RvsSelfTestOkFlag[PAU_LTE18_M_INX] = TRUE;
							}

							if (DebugCheckFunc(DEBUG_3TH_RVS_SELF_TEST, DEBUG_2ND_TX_ENABLE)) 
							{
								fw_dbgf( D_COM_CK, VT_BLUE "LTE-18 M : PwrValue[%d][0x%X][0x%X],RvsAttn[%d], RvsBalanceAttn[%d], ALARM[%d], OkFlag[%d], GainBal[%d]\n" VT_END, 
											PwrValue, g_IRoSts->Rvs1DigInPwr.Lte18[0], g_IRoSts->Rvs1DigInPwr.Lte18[1],RvsAttn, RvsBalanceAttn, g_IRoSts->RvsMDLSelfTestResult.Lte18_M, g_SysSts->SelfSts.RvsSelfTestOkFlag[PAU_LTE18_M_INX],GainBal);
							}	
						}
						else
						{
							g_IRoSts->RvsMDLSelfTestResult.Lte18_M = ALARM;
							if (g_IRoSts->IRoAlm.FwdAmpLinkFail_Lte18_M == ALARM) 	g_SysSts->SelfSts.LinkFailFlag[PAU_LTE18_M_INX] = TRUE;
							else 												  	g_SysSts->SelfSts.CwFailFlag[PAU_LTE18_M_INX] = TRUE;
						}
					}
					else 
					{
						g_IRoSts->RvsMDLSelfTestResult.Lte18_M = NORMAL; 
						g_IRoSts->RvsMDLSelfTestGainResult.Lte18_M = RVS_SELF_UNUSE; 		//2017-03-13
					}

					//LTE2.6 20M 
					if ((g_IRoSts->Lte26SisoUse == _USE) && (g_IRoSts->BandSelect_Lte26 != LTE26_BANDSEL_10M))
					{
						if (g_IRoSts->CWOnOff_Lte26_20M_S == ENABLE)
						{
							PwrValue = RvsDigInPwrCal((INT8S *)&g_IRoSts->Rvs0DigInPwr.Lte26_20M[0]);		//2016-06-20

							//if (RvsSelfTestCnt > 7) PwrValue = -300;
							//if (RvsSelfTestCnt != 9) PwrValue = -300;
							
							RvsAttn = g_IRoSts->Rvs0Attn.Lte26_20M_S * 5;				//0.5->0.1 Step
							
							if (g_IRoSts->RvsGainBalanceOnOff.Lte26_20M_S == ENABLE) RvsBalanceAttn = g_IRoSts->RvsGainBalance_Lte26_20M_S * 5;	//2016-11-09	0.5Step 	 * 10; //1->0.1 Step
							else 													 RvsBalanceAttn = 0;

								 if ((PwrValue + (INT16S)RvsAttn + (INT16S)RvsBalanceAttn) < RVS_DIG_IN_PWR_ALM_LMT) 	g_SysSts->SelfSts.LowGainFlag[PAU_LTE26_S_INX] = TRUE;
							else if (g_IRoSts->IRoAlm.FwdAmpLinkFail_Lte26_S == ALARM) 									g_SysSts->SelfSts.LinkFailFlag[PAU_LTE26_S_INX] = TRUE;

							if ((PwrValue + (INT16S)RvsAttn + (INT16S)RvsBalanceAttn) < RVS_DIG_GAIN_REF_LMT)
								 GainBal = abs(RVS_DIG_GAIN_REF_LMT - (PwrValue + (INT16S)RvsAttn + (INT16S)RvsBalanceAttn)) / 5;	//2017-03-13	0.1->0.5 Step
							else GainBal = 0;
							g_IRoSts->RvsMDLSelfTestGainResult.Lte26_20M_S = GainBal;											//2017-03-13

							if (g_SysSts->SelfSts.LowGainFlag[PAU_LTE26_S_INX] || g_SysSts->SelfSts.LinkFailFlag[PAU_LTE26_S_INX]) g_IRoSts->RvsMDLSelfTestResult.Lte26_20M_S = ALARM;
							else 							 									 								   g_IRoSts->RvsMDLSelfTestResult.Lte26_20M_S = NORMAL;

							if (g_SysSts->SelfSts.RvsSelfTestOkFlag[PAU_LTE26_S_INX] == FALSE)		//한번이라 성공 하지 못을 경우 
							{
								if (g_IRoSts->RvsMDLSelfTestResult.Lte26_20M_S == NORMAL) g_SysSts->SelfSts.RvsSelfTestOkFlag[PAU_LTE26_S_INX] = TRUE;
							}

							if (DebugCheckFunc(DEBUG_3TH_RVS_SELF_TEST, DEBUG_2ND_TX_ENABLE)) 
							{
								fw_dbgf( D_COM_CK, VT_BLUE "LTE-26 S : PwrValue[%d][0x%X][0x%X],RvsAttn[%d], RvsBalanceAttn[%d], ALARM[%d], OkFlag[%d]\n" VT_END, 
											PwrValue, g_IRoSts->Rvs0DigInPwr.Lte26_20M[0], g_IRoSts->Rvs0DigInPwr.Lte26_20M[1],RvsAttn, RvsBalanceAttn, g_IRoSts->RvsMDLSelfTestResult.Lte26_20M_S, g_SysSts->SelfSts.RvsSelfTestOkFlag[PAU_LTE26_S_INX]);
							}	
						}
						else
						{
							g_IRoSts->RvsMDLSelfTestResult.Lte26_20M_S = ALARM;
							if (g_IRoSts->IRoAlm.FwdAmpLinkFail_Lte26_S == ALARM) 	g_SysSts->SelfSts.LinkFailFlag[PAU_LTE26_S_INX] = TRUE;
							else 												  	g_SysSts->SelfSts.CwFailFlag[PAU_LTE26_S_INX] = TRUE;
						}
						//LTE2.6 10M Check 후 결과 처리 

					}
					else
					{
						g_IRoSts->RvsMDLSelfTestResult.Lte26_20M_S = NORMAL; 
						//g_IRoSts->RvsMDLSelfTestResult.Lte26_10M_S = NORMAL; 	//2016-05-24
						g_IRoSts->RvsMDLSelfTestGainResult.Lte26_20M_S = RVS_SELF_UNUSE; 		//2017-03-13
					}

					if( ((g_IRoSts->Lte26MimoUse == _USE) && (g_IRoSts->BandSelect_Lte26 != LTE26_BANDSEL_10M)) && (GetiRoRcuType() == __MiBOS_IRO_MIMO))
					{
						if (g_IRoSts->CWOnOff_Lte26_20M_M == ENABLE)
						{
							PwrValue = RvsDigInPwrCal((INT8S *)&g_IRoSts->Rvs1DigInPwr.Lte26_20M[0]);	//2016-06-20

							//if (RvsSelfTestCnt > 7) PwrValue = -300;
							//if (RvsSelfTestCnt != 9) PwrValue = -300;
							
							RvsAttn = g_IRoSts->Rvs0Attn.Lte26_20M_M * 5;				//0.5->0.1 Step
							
							if (g_IRoSts->RvsGainBalanceOnOff.Lte26_20M_M == ENABLE) RvsBalanceAttn = g_IRoSts->RvsGainBalance_Lte26_20M_M * 5;	//2016-11-09	0.5Step 	 * 10; //1->0.1 Step
							else 													 RvsBalanceAttn = 0;

								 if ((PwrValue + (INT16S)RvsAttn + (INT16S)RvsBalanceAttn) < RVS_DIG_IN_PWR_ALM_LMT) 	g_SysSts->SelfSts.LowGainFlag[PAU_LTE26_M_INX] = TRUE;
							else if (g_IRoSts->IRoAlm.FwdAmpLinkFail_Lte26_M == ALARM) 									g_SysSts->SelfSts.LinkFailFlag[PAU_LTE26_M_INX] = TRUE;

							if ((PwrValue + (INT16S)RvsAttn + (INT16S)RvsBalanceAttn) < RVS_DIG_GAIN_REF_LMT)
								 GainBal = abs(RVS_DIG_GAIN_REF_LMT - (PwrValue + (INT16S)RvsAttn + (INT16S)RvsBalanceAttn)) / 5;	//2017-03-13	0.1->0.5 Step
							else GainBal = 0;
							g_IRoSts->RvsMDLSelfTestGainResult.Lte26_20M_M = GainBal;											//2017-03-13

							if (g_SysSts->SelfSts.LowGainFlag[PAU_LTE26_M_INX] || g_SysSts->SelfSts.LinkFailFlag[PAU_LTE26_M_INX]) g_IRoSts->RvsMDLSelfTestResult.Lte26_20M_M = ALARM;
							else 							 									 	 							   g_IRoSts->RvsMDLSelfTestResult.Lte26_20M_M = NORMAL;

							if (g_SysSts->SelfSts.RvsSelfTestOkFlag[PAU_LTE26_M_INX] == FALSE)		//한번이라 성공 하지 못을 경우 
							{
								if (g_IRoSts->RvsMDLSelfTestResult.Lte26_20M_M == NORMAL) g_SysSts->SelfSts.RvsSelfTestOkFlag[PAU_LTE26_M_INX] = TRUE;
							}

							if (DebugCheckFunc(DEBUG_3TH_RVS_SELF_TEST, DEBUG_2ND_TX_ENABLE)) 
							{
								fw_dbgf( D_COM_CK, VT_BLUE "LTE-26 M : PwrValue[%d][0x%X][0x%X],RvsAttn[%d], RvsBalanceAttn[%d], ALARM[%d], OkFlag[%d], GainBal[%d]\n" VT_END, 
											PwrValue, g_IRoSts->Rvs1DigInPwr.Lte26_20M[0], g_IRoSts->Rvs1DigInPwr.Lte26_20M[1],RvsAttn, RvsBalanceAttn, g_IRoSts->RvsMDLSelfTestResult.Lte26_20M_M, g_SysSts->SelfSts.RvsSelfTestOkFlag[PAU_LTE26_M_INX],GainBal);
							}
						}
						else
						{
							g_IRoSts->RvsMDLSelfTestResult.Lte26_20M_M = ALARM;
							if (g_IRoSts->IRoAlm.FwdAmpLinkFail_Lte26_M == ALARM) 	g_SysSts->SelfSts.LinkFailFlag[PAU_LTE26_M_INX] = TRUE;
							else 												  	g_SysSts->SelfSts.CwFailFlag[PAU_LTE26_M_INX] = TRUE;
							
						}
						//LTE2.6 10M Check 후 결과 처리 
					}
					else
					{
						g_IRoSts->RvsMDLSelfTestResult.Lte26_20M_M = NORMAL; 
						//g_IRoSts->RvsMDLSelfTestResult.Lte26_10M_M = NORMAL; 		//2016-05-24
						g_IRoSts->RvsMDLSelfTestGainResult.Lte26_20M_M = RVS_SELF_UNUSE; 		//2017-03-13
					}

					if (g_SysSts->SelfSts.RvsSelfTestCnt++  > 10)			//6,7,8,9,10 : 5회 체크
					{
						g_SysSts->SelfSts.RvsSelfTestCnt = 0;

						if (g_IRoSts->BandSelect_Lte26 == LTE26_BANDSEL_10M)
						{
							*Step = RVS_SELF_TEST_RESULT;
						}
						else
						{
							*Step = RVS_SELF_TEST_CW_ALL_OFF_CTRL1;	
						}						
						
					}
				}

				if (DebugCheckFunc(DEBUG_3TH_RVS_SELF_TEST, DEBUG_2ND_TX_ENABLE)) 
				{
					fw_dbgf( D_COM_CK, VT_BLUE "RVS_SELF_TEST_CW_ON_CHECK : RvsSelfTestCnt[%d]/ Next Step[%d]\n" VT_END, g_SysSts->SelfSts.RvsSelfTestCnt, *Step);
				}					
			}
			else
			{
				CWAllOff();
				g_IRoSts->RvsMDLSelfTestResult.Result = RVS_SELF_RESULT_ETC_FAIL;
				*Step = RVS_SELF_TEST_NO_CHECK;	

				if (DebugCheckFunc(DEBUG_3TH_RVS_SELF_TEST, DEBUG_2ND_TX_ENABLE)) 
				{
					fw_dbgf( D_COM_CK, VT_BLUE "RVS_SELF_TEST_CW_ON_CHECK : CW ALL OFF Ctrl Result[%d]/ Next Step[%d]\n" VT_END, g_IRoSts->RvsMDLSelfTestResult.Result, *Step);
				}				
			}			
		break;		


		case RVS_SELF_TEST_CW_ALL_OFF_CTRL1:
			CWAllOff();

			g_SysSts->SelfSts.RvsSelfTestCnt = 0;
			*Step = RVS_SELF_TEST_CW_10M_ON_CTRL;	

			if (DebugCheckFunc(DEBUG_3TH_RVS_SELF_TEST, DEBUG_2ND_TX_ENABLE)) 
			{
				fw_dbgf( D_COM_CK, VT_BLUE "RVS_SELF_TEST_CW_ALL_OFF_CTRL1 : CW ALL OFF Ctrl / Next Step[%d]\n" VT_END, *Step);
			}				
		break;

		case RVS_SELF_TEST_CW_10M_ON_CTRL:
			if (g_SysSts->SelfSts.RvsSelfTestOnOff == ENABLE)
			{
				if (g_SysSts->SelfSts.RvsSelfTestCnt++ > 2)
				{
					//CW ALL ON
					if ( (g_IRoSts->BandSelect_Lte26 == LTE26_BANDSEL_10M) || (g_IRoSts->BandSelect_Lte26 == LTE26_BANDSEL_20M_10M) )
					{
						CWAllOn(_UNUSE, _UNUSE);		//2016-06-22	RvsSelfTest, 2.6G 10M
					}
					else
					{
						//Exit
						g_IRoSts->RvsMDLSelfTestResult.Lte26_10M_S = NORMAL; 		//2016-05-24
						g_IRoSts->RvsMDLSelfTestResult.Lte26_10M_M = NORMAL; 		//2016-05-24
						g_SysSts->SelfSts.RvsSelfTestCnt = 0;
						*Step = RVS_SELF_TEST_RESULT;
					}
					
					
					if (DebugCheckFunc(DEBUG_3TH_RVS_SELF_TEST, DEBUG_2ND_TX_ENABLE)) 
					{
						fw_dbgf( D_COM_CK, VT_BLUE "CW ON Ctrl, Lte2.6 BandSel[%d]\n" VT_END, g_IRoSts->BandSelect_Lte26);		//2016-06-22	RvsSelfTest
					}	
					
					g_IRoSts->RvsMDLSelfTestResult.Result = RVS_SELF_RESULT_TESTING;
					//QMROSts->RvsMDLSelfTestResult.Data = 0x00; 	//Clear

					if (g_SysSts->SelfSts.RvsSelfTestCnt++ > 4)
					{
						g_SysSts->SelfSts.RvsSelfTestCnt = 0;

						//RvsSelfTestCheckCnt = 0;
					
						//for ( i = 0; i < PAU_PATH_INDEX_MAX; i++)	//2016-05-24
						//{
						//	//SelfRvsPwrValue[i] = -600;
						//	//SelfRvsAttn[i] = 0;
						//	//SelfRvsBalanceAttn[i] = 0;

						//	g_SysSts->SelfSts.RvsSelfTestOkFlag[i] = FALSE;
						//}					
						*Step = RVS_SELF_TEST_CW_10M_ON_CHECK;
					}

//					if (g_IRoSts->Lte21SisoUse == _USE) g_IRoSts->CW0OnOff_Lte21_S = g_SysSts->AmpSts.CW0OnOff_Lte21_S;
//					if (g_IRoSts->Lte21MimoUse == _USE) g_IRoSts->CW0OnOff_Lte21_M = g_SysSts->AmpSts.CW0OnOff_Lte21_M;

				}

				if (DebugCheckFunc(DEBUG_3TH_RVS_SELF_TEST, DEBUG_2ND_TX_ENABLE)) 
				{
					fw_dbgf( D_COM_CK, VT_BLUE "RVS_SELF_TEST_ON_CHECK : RvsSelfTestCnt[%d]/ Next Step[%d]\n" VT_END, g_SysSts->SelfSts.RvsSelfTestCnt, *Step);
				}					
			}
			else
			{
				CWAllOff();
				g_IRoSts->RvsMDLSelfTestResult.Result = RVS_SELF_RESULT_ETC_FAIL;
				*Step = RVS_SELF_TEST_NO_CHECK;	

				if (DebugCheckFunc(DEBUG_3TH_RVS_SELF_TEST, DEBUG_2ND_TX_ENABLE)) 
				{
					fw_dbgf( D_COM_CK, VT_BLUE "RVS_SELF_TEST_ON_CHECK : CW ALL OFF Ctrl Result[%d]/ Next Step[%d]\n" VT_END, g_IRoSts->RvsMDLSelfTestResult.Result, *Step);
				}				
			}
		break;

		case RVS_SELF_TEST_CW_10M_ON_CHECK:
			if (g_SysSts->SelfSts.RvsSelfTestOnOff == ENABLE)
			{
				if (g_SysSts->SelfSts.RvsSelfTestCnt++ > 5)
				{
					if (DebugCheckFunc(DEBUG_3TH_RVS_SELF_TEST, DEBUG_2ND_TX_ENABLE)) 
					{
						fw_dbgf( D_COM_CK, VT_CYAN "RVS_SELF_TEST_CW_ON_CHECK : CW ON/OFF : LTE21-S[%d],LTE21-M[%d],LTE-08-S[%d],LTE-08-M[%d],LTE-18-S[%d],LTE-18-M[%d],LTE-26-20M-S[%d],LTE-26-20M-M[%d],LTE-26-10M-S[%d],LTE-26-10M-M[%d]\n" VT_END, 
									g_IRoSts->CWOnOff_Lte21_S, g_IRoSts->CWOnOff_Lte21_M, 
									g_IRoSts->CWOnOff_Lte08_S, g_IRoSts->CWOnOff_Lte08_M, 
									g_IRoSts->CWOnOff_Lte18_S, g_IRoSts->CWOnOff_Lte18_M,
									g_IRoSts->CWOnOff_Lte26_20M_S, g_IRoSts->CWOnOff_Lte26_20M_M,
									g_IRoSts->CWOnOff_Lte26_10M_S, g_IRoSts->CWOnOff_Lte26_10M_M );
					}	
				
					if (g_IRoSts->Lte26SisoUse == _USE)
					{
						//LTE2.6 10M
						if (g_IRoSts->CWOnOff_Lte26_10M_S == ENABLE)
						{
							PwrValue = RvsDigInPwrCal((INT8S *)&g_IRoSts->Rvs0DigInPwr.Lte26_10M[0]);		//2016-06-20

							//if (RvsSelfTestCnt > 7) PwrValue = -300;
							//if (RvsSelfTestCnt != 9) PwrValue = -300;
							
							RvsAttn = g_IRoSts->Rvs1Attn.Lte26_10M_S * 5;				//0.5->0.1 Step
							
							if (g_IRoSts->RvsGainBalanceOnOff.Lte26_10M_S == ENABLE) RvsBalanceAttn = g_IRoSts->RvsGainBalance_Lte26_10M_S * 5;	//2016-11-09	0.5Step 	 * 10; //1->0.1 Step
							else 													 RvsBalanceAttn = 0;

								 if ((PwrValue + (INT16S)RvsAttn + (INT16S)RvsBalanceAttn) < RVS_DIG_IN_PWR_ALM_LMT) 	g_SysSts->SelfSts.LowGainFlag[PAU_LTE26_10M_S_PATH_INX] = TRUE;
							else if (g_IRoSts->IRoAlm.FwdAmpLinkFail_Lte26_S == ALARM) 									g_SysSts->SelfSts.LinkFailFlag[PAU_LTE26_10M_S_PATH_INX] = TRUE;

							if ((PwrValue + (INT16S)RvsAttn + (INT16S)RvsBalanceAttn) < RVS_DIG_GAIN_REF_LMT)
								 GainBal = abs(RVS_DIG_GAIN_REF_LMT - (PwrValue + (INT16S)RvsAttn + (INT16S)RvsBalanceAttn)) / 5;	//2017-03-13	0.1->0.5 Step
							else GainBal = 0;
							g_IRoSts->RvsMDLSelfTestGainResult.Lte26_10M_S = GainBal;											//2017-03-13
	
							if (g_SysSts->SelfSts.LowGainFlag[PAU_LTE26_10M_S_PATH_INX] || g_SysSts->SelfSts.LinkFailFlag[PAU_LTE26_10M_S_PATH_INX]) g_IRoSts->RvsMDLSelfTestResult.Lte26_10M_S = ALARM;
							else 							 									 	 		 										 g_IRoSts->RvsMDLSelfTestResult.Lte26_10M_S = NORMAL;

							if (g_SysSts->SelfSts.RvsSelfTestOkFlag[PAU_LTE26_10M_S_PATH_INX] == FALSE)		//한번이라 성공 하지 못을 경우 
							{
								if (g_IRoSts->RvsMDLSelfTestResult.Lte26_10M_S == NORMAL) g_SysSts->SelfSts.RvsSelfTestOkFlag[PAU_LTE26_10M_S_PATH_INX] = TRUE;
							}

							if (DebugCheckFunc(DEBUG_3TH_RVS_SELF_TEST, DEBUG_2ND_TX_ENABLE)) 
							{
								fw_dbgf( D_COM_CK, VT_BLUE "LTE-26 10M S : PwrValue[%d][0x%X][0x%X],RvsAttn[%d], RvsBalanceAttn[%d], ALARM[%d], OkFlag[%d], GainBal[%d]\n" VT_END, 
											PwrValue, g_IRoSts->Rvs0DigInPwr.Lte26_10M[0], g_IRoSts->Rvs0DigInPwr.Lte26_10M[1],RvsAttn, RvsBalanceAttn, g_IRoSts->RvsMDLSelfTestResult.Lte26_10M_S, g_SysSts->SelfSts.RvsSelfTestOkFlag[PAU_LTE26_10M_S_PATH_INX], GainBal);
							}	
						}
						else
						{
							g_IRoSts->RvsMDLSelfTestResult.Lte26_10M_S = ALARM;
							if (g_IRoSts->IRoAlm.FwdAmpLinkFail_Lte26_S == ALARM) 	g_SysSts->SelfSts.LinkFailFlag[PAU_LTE26_10M_S_PATH_INX] = TRUE;
							else 												  	g_SysSts->SelfSts.CwFailFlag[PAU_LTE26_10M_S_PATH_INX] = TRUE;
						}
						//
					}
					else
					{
						g_IRoSts->RvsMDLSelfTestResult.Lte26_10M_S = NORMAL; 
						g_IRoSts->RvsMDLSelfTestResult.Lte26_10M_S = NORMAL; 	//2016-05-24
						g_IRoSts->RvsMDLSelfTestGainResult.Lte26_10M_S = RVS_SELF_UNUSE; 		//2017-03-13
					}

					if ((g_IRoSts->Lte26MimoUse == _USE) && (GetiRoRcuType() == __MiBOS_IRO_MIMO))
					{
						//2016-05-24
						if (g_IRoSts->CWOnOff_Lte26_10M_M == ENABLE)
						{
							PwrValue = RvsDigInPwrCal((INT8S *)&g_IRoSts->Rvs1DigInPwr.Lte26_10M[0]);		//2016-06-20

							//if (RvsSelfTestCnt > 7) PwrValue = -300;
							//if (RvsSelfTestCnt != 9) PwrValue = -300;
							
							RvsAttn = g_IRoSts->Rvs1Attn.Lte26_10M_M * 5;				//0.5->0.1 Step
							
							if (g_IRoSts->RvsGainBalanceOnOff.Lte26_10M_M == ENABLE) RvsBalanceAttn = g_IRoSts->RvsGainBalance_Lte26_10M_M * 5;	//2016-11-09	0.5Step 	 * 10; //1->0.1 Step
							else 												 	 RvsBalanceAttn = 0;

								 if ((PwrValue + (INT16S)RvsAttn + (INT16S)RvsBalanceAttn) < RVS_DIG_IN_PWR_ALM_LMT) 	g_SysSts->SelfSts.LowGainFlag[PAU_LTE26_10M_M_PATH_INX] = TRUE;
							else if (g_IRoSts->IRoAlm.FwdAmpLinkFail_Lte26_M == ALARM) 									g_SysSts->SelfSts.LinkFailFlag[PAU_LTE26_10M_M_PATH_INX] = TRUE;

							if ((PwrValue + (INT16S)RvsAttn + (INT16S)RvsBalanceAttn) < RVS_DIG_GAIN_REF_LMT)
								 GainBal = abs(RVS_DIG_GAIN_REF_LMT - (PwrValue + (INT16S)RvsAttn + (INT16S)RvsBalanceAttn)) / 5;	//2017-03-13	0.1->0.5 Step
							else GainBal = 0;
							g_IRoSts->RvsMDLSelfTestGainResult.Lte26_10M_M = GainBal;											//2017-03-13

							if (g_SysSts->SelfSts.LowGainFlag[PAU_LTE26_10M_M_PATH_INX] || g_SysSts->SelfSts.LinkFailFlag[PAU_LTE26_10M_M_PATH_INX]) g_IRoSts->RvsMDLSelfTestResult.Lte26_10M_M = ALARM;
							else 							 									 	 		 										 g_IRoSts->RvsMDLSelfTestResult.Lte26_10M_M = NORMAL;

							if (g_SysSts->SelfSts.RvsSelfTestOkFlag[PAU_LTE26_10M_M_PATH_INX] == FALSE)		//한번이라 성공 하지 못을 경우 
							{
								if (g_IRoSts->RvsMDLSelfTestResult.Lte26_10M_M == NORMAL) g_SysSts->SelfSts.RvsSelfTestOkFlag[PAU_LTE26_10M_M_PATH_INX] = TRUE;
							}

							if (DebugCheckFunc(DEBUG_3TH_RVS_SELF_TEST, DEBUG_2ND_TX_ENABLE)) 
							{
								fw_dbgf( D_COM_CK, VT_BLUE "LTE-26 10M M : PwrValue[%d][0x%X][0x%X],RvsAttn[%d], RvsBalanceAttn[%d], ALARM[%d], OkFlag[%d], GainBal[%d]\n" VT_END, 
											PwrValue, g_IRoSts->Rvs1DigInPwr.Lte26_10M[0], g_IRoSts->Rvs1DigInPwr.Lte26_10M[1],RvsAttn, RvsBalanceAttn, g_IRoSts->RvsMDLSelfTestResult.Lte26_10M_M, g_SysSts->SelfSts.RvsSelfTestOkFlag[PAU_LTE26_10M_M_PATH_INX],GainBal);
							}
						}
						else
						{
							g_IRoSts->RvsMDLSelfTestResult.Lte26_10M_M = ALARM;
							if (g_IRoSts->IRoAlm.FwdAmpLinkFail_Lte26_M == ALARM) 	g_SysSts->SelfSts.LinkFailFlag[PAU_LTE26_10M_M_PATH_INX] = TRUE;
							else 												  	g_SysSts->SelfSts.CwFailFlag[PAU_LTE26_10M_M_PATH_INX] = TRUE;
							
						}
						//
					}
					else
					{
						g_IRoSts->RvsMDLSelfTestResult.Lte26_10M_M = NORMAL; 
						g_IRoSts->RvsMDLSelfTestResult.Lte26_10M_M = NORMAL; 		//2016-05-24
						g_IRoSts->RvsMDLSelfTestGainResult.Lte26_10M_M = RVS_SELF_UNUSE; 		//2017-03-13
					}



					if (g_SysSts->SelfSts.RvsSelfTestCnt++  > 10)			//6,7,8,9,10 : 5회 체크
					{
						g_SysSts->SelfSts.RvsSelfTestCnt = 0;
						*Step = RVS_SELF_TEST_RESULT;
					}
				}

				if (DebugCheckFunc(DEBUG_3TH_RVS_SELF_TEST, DEBUG_2ND_TX_ENABLE)) 
				{
					fw_dbgf( D_COM_CK, VT_BLUE "RVS_SELF_TEST_CW_ON_CHECK : RvsSelfTestCnt[%d]/ Next Step[%d]\n" VT_END, g_SysSts->SelfSts.RvsSelfTestCnt, *Step);
				}					
			}
			else
			{
				CWAllOff();
				g_IRoSts->RvsMDLSelfTestResult.Result = RVS_SELF_RESULT_ETC_FAIL;
				*Step = RVS_SELF_TEST_NO_CHECK;	

				if (DebugCheckFunc(DEBUG_3TH_RVS_SELF_TEST, DEBUG_2ND_TX_ENABLE)) 
				{
					fw_dbgf( D_COM_CK, VT_BLUE "RVS_SELF_TEST_CW_ON_CHECK : CW ALL OFF Ctrl Result[%d]/ Next Step[%d]\n" VT_END, g_IRoSts->RvsMDLSelfTestResult.Result, *Step);
				}				
			}			
		break;		

		

		case RVS_SELF_TEST_RESULT:
			if (g_SysSts->SelfSts.RvsSelfTestOnOff == ENABLE)
			{
				for ( i = 0; i < PAU_PATH_INX_MAX; i++)	//2016-05-24
				{
					if (GetiRoRcuType() == __MiBOS_IRO_MIMO)
					{
						if ( ( i != PAU_2G_PATH_INX) && ( i != PAU_3G_S_PATH_INX) && ( i != PAU_3G_M_PATH_INX) )
						{
							if ((g_SysSts->SelfSts.LowGainFlag[i] == TRUE)  && (g_SysSts->SelfSts.RvsSelfTestOkFlag[i] == FALSE)) TotoalLowGainFlag = TRUE; 
							if ((g_SysSts->SelfSts.LinkFailFlag[i] == TRUE) && (g_SysSts->SelfSts.RvsSelfTestOkFlag[i] == FALSE)) TotoalLinkFailFlag = TRUE; 
							if ((g_SysSts->SelfSts.CwFailFlag[i] == TRUE)   && (g_SysSts->SelfSts.RvsSelfTestOkFlag[i] == FALSE)) TotoalCwFailFlag = TRUE; 

							if (DebugCheckFunc(DEBUG_3TH_RVS_SELF_TEST, DEBUG_2ND_TX_ENABLE)) 
							{
								fw_dbgf( D_COM_CK, VT_BLUE "Path[%d] LowGainFlag[%d] LinkFailFlag[%d] CwFailFlag[%d] g_SysSts->SelfSts.RvsSelfTestOkFlag[%d]\n" VT_END, 
									i, g_SysSts->SelfSts.LowGainFlag[i], g_SysSts->SelfSts.LinkFailFlag[i], g_SysSts->SelfSts.CwFailFlag[i], g_SysSts->SelfSts.RvsSelfTestOkFlag[i], *Step);
							}	
						}					
					}
					else	//Siso
					{
						if ( ( i != PAU_2G_PATH_INX) && ( i != PAU_3G_S_PATH_INX) && ( i != PAU_3G_M_PATH_INX) &&
							 ( i != PAU_LTE21_M_PATH_INX) && ( i != PAU_LTE08_M_PATH_INX) && ( i != PAU_LTE18_M_PATH_INX) && ( i != PAU_LTE26_M_PATH_INX) && ( i != PAU_LTE26_10M_M_PATH_INX) )
						{
							if ((g_SysSts->SelfSts.LowGainFlag[i] == TRUE)  && (g_SysSts->SelfSts.RvsSelfTestOkFlag[i] == FALSE)) TotoalLowGainFlag = TRUE; 
							if ((g_SysSts->SelfSts.LinkFailFlag[i] == TRUE) && (g_SysSts->SelfSts.RvsSelfTestOkFlag[i] == FALSE)) TotoalLinkFailFlag = TRUE; 
							if ((g_SysSts->SelfSts.CwFailFlag[i] == TRUE)   && (g_SysSts->SelfSts.RvsSelfTestOkFlag[i] == FALSE)) TotoalCwFailFlag = TRUE; 

							if (DebugCheckFunc(DEBUG_3TH_RVS_SELF_TEST, DEBUG_2ND_TX_ENABLE)) 
							{
								fw_dbgf( D_COM_CK, VT_BLUE "Path[%d] LowGainFlag[%d] LinkFailFlag[%d] CwFailFlag[%d] g_SysSts->SelfSts.RvsSelfTestOkFlag[%d]\n" VT_END, 
									i, g_SysSts->SelfSts.LowGainFlag[i], g_SysSts->SelfSts.LinkFailFlag[i], g_SysSts->SelfSts.CwFailFlag[i], g_SysSts->SelfSts.RvsSelfTestOkFlag[i], *Step);
							}	
						}					
					}
				}


				if (g_SysSts->SelfSts.RvsSelfTestOkFlag[PAU_WLTE21_S_INX] == TRUE) 			g_IRoSts->RvsMDLSelfTestResult.WLte21_S = NORMAL;
				if (g_SysSts->SelfSts.RvsSelfTestOkFlag[PAU_2G_LTE08_S_INX] == TRUE) 		g_IRoSts->RvsMDLSelfTestResult._2G_Lte08_S = NORMAL;
				if (g_SysSts->SelfSts.RvsSelfTestOkFlag[PAU_LTE18_S_INX] == TRUE) 			g_IRoSts->RvsMDLSelfTestResult.Lte18_S = NORMAL;
				if (g_SysSts->SelfSts.RvsSelfTestOkFlag[PAU_LTE26_S_INX] == TRUE) 			g_IRoSts->RvsMDLSelfTestResult.Lte26_20M_S = NORMAL;
				if (g_SysSts->SelfSts.RvsSelfTestOkFlag[PAU_LTE26_10M_S_PATH_INX] == TRUE) 	g_IRoSts->RvsMDLSelfTestResult.Lte26_10M_S = NORMAL;	

				if (GetiRoRcuType() == __MiBOS_IRO_MIMO)
				{
					if (g_SysSts->SelfSts.RvsSelfTestOkFlag[PAU_WLTE21_M_INX] == TRUE) 			g_IRoSts->RvsMDLSelfTestResult.WLte21_M = NORMAL;
					if (g_SysSts->SelfSts.RvsSelfTestOkFlag[PAU_LTE08_M_INX] == TRUE) 			g_IRoSts->RvsMDLSelfTestResult.Lte08_M = NORMAL;
					if (g_SysSts->SelfSts.RvsSelfTestOkFlag[PAU_LTE18_M_INX] == TRUE) 			g_IRoSts->RvsMDLSelfTestResult.Lte18_M = NORMAL;
					if (g_SysSts->SelfSts.RvsSelfTestOkFlag[PAU_LTE26_M_INX] == TRUE) 			g_IRoSts->RvsMDLSelfTestResult.Lte26_20M_M = NORMAL;
					if (g_SysSts->SelfSts.RvsSelfTestOkFlag[PAU_LTE26_10M_M_PATH_INX] == TRUE) 	g_IRoSts->RvsMDLSelfTestResult.Lte26_10M_M = NORMAL;	
				}
				else
				{
					g_IRoSts->RvsMDLSelfTestResult.WLte21_M = NORMAL;
					g_IRoSts->RvsMDLSelfTestResult.Lte08_M = NORMAL;
					g_IRoSts->RvsMDLSelfTestResult.Lte18_M = NORMAL;
					g_IRoSts->RvsMDLSelfTestResult.Lte26_20M_M = NORMAL;
					g_IRoSts->RvsMDLSelfTestResult.Lte26_10M_M = NORMAL;
				}

					 if (TotoalLowGainFlag == TRUE)  	g_IRoSts->RvsMDLSelfTestResult.Result = RVS_SELF_RESULT_LOW_GAIN;
				else if (TotoalCwFailFlag == TRUE) 		g_IRoSts->RvsMDLSelfTestResult.Result = RVS_SELF_RESULT_CW_FAIL;
				else if (TotoalLinkFailFlag == TRUE) 	g_IRoSts->RvsMDLSelfTestResult.Result = RVS_SELF_RESULT_LINK_FAIL;
				else 									g_IRoSts->RvsMDLSelfTestResult.Result = RVS_SELF_RESULT_COMPLETE;


				memcpy((INT8U *)&g_IRoSts->RvsMDLSelfTestTime.Year, (INT8U *)&g_IRoSts->Systemdatetime.Year, 6);

				if (DebugCheckFunc(DEBUG_3TH_RVS_SELF_TEST, DEBUG_2ND_TX_ENABLE)) 
				{
					fw_dbgf( D_COM_CK, VT_BLUE "ALARM [%d][0x%X]\n" VT_END, g_IRoSts->RvsMDLSelfTestResult.Data, g_IRoSts->RvsMDLSelfTestResult.Data);
					fw_dbgf( D_COM_CK, VT_BLUE "Result[%d][0x%X]\n" VT_END, g_IRoSts->RvsMDLSelfTestResult.Result, g_IRoSts->RvsMDLSelfTestResult.Result);
					fw_dbgf( D_COM_CK, VT_BLUE "Time %d-%d-%d %d:%d:%d\n" VT_END, 	 g_IRoSts->RvsMDLSelfTestTime.Year,
																					 g_IRoSts->RvsMDLSelfTestTime.Month,
																					 g_IRoSts->RvsMDLSelfTestTime.Day,
																					 g_IRoSts->RvsMDLSelfTestTime.Hour,
																					 g_IRoSts->RvsMDLSelfTestTime.Minute,
																					 g_IRoSts->RvsMDLSelfTestTime.Second);
																					 
					if (g_IRoSts->RvsMDLSelfTestResult.Data > 0 ) fw_dbgf( D_COM_CK, VT_BLUE "ALARM Occurrence\n" VT_END);			
				}

				for( i = 0; i < 6; i++)
				{
					WriteEEprom(Bp_RvsMDLSelfTestTime + i, *((INT8U *)&(g_IRoSts->RvsMDLSelfTestTime.Year) + i));
				}	
				for( i = 0; i < 2; i++)
				{
					WriteEEprom(Bp_RvsMDLSelfTestResult + i, *((INT8U *)&(g_IRoSts->RvsMDLSelfTestResult.Data) + i));
				}	

				WriteEEprom(Bp_RvsMDLSelfTestResult + 2, g_IRoSts->RvsMDLSelfTestResult.Result);

				for( i = 0; i < 16; i++)	//2017-03-21
				{
					WriteEEprom(Bp_RvsMDLSelfTestGainResult + i, *((INT8U *)&(g_IRoSts->RvsMDLSelfTestGainResult.Data) + i));
				}		
				
				g_SysSts->SelfSts.RvsSelfTestCnt = 0;
				*Step = RVS_SELF_TEST_CW_ALL_OFF_CTRL2;

				if (DebugCheckFunc(DEBUG_3TH_RVS_SELF_TEST, DEBUG_2ND_TX_ENABLE)) 
				{
					fw_dbgf( D_COM_CK, VT_BLUE "RVS_SELF_TEST_CW_ON_CHECK : RvsSelfTestCnt[%d]/ Next Step[%d]\n" VT_END, g_SysSts->SelfSts.RvsSelfTestCnt, *Step);
				}					
			}
			else
			{
				CWAllOff();
				g_IRoSts->RvsMDLSelfTestResult.Result = RVS_SELF_RESULT_ETC_FAIL;
				*Step = RVS_SELF_TEST_NO_CHECK;	

				if (DebugCheckFunc(DEBUG_3TH_RVS_SELF_TEST, DEBUG_2ND_TX_ENABLE)) 
				{
					fw_dbgf( D_COM_CK, VT_BLUE "RVS_SELF_TEST_CW_ON_CHECK : CW ALL OFF Ctrl Result[%d]/ Next Step[%d]\n" VT_END, g_IRoSts->RvsMDLSelfTestResult.Result, *Step);
				}				
			}			
		break;		

		case RVS_SELF_TEST_CW_ALL_OFF_CTRL2:
			CWAllOff();

			g_SysSts->SelfSts.RvsSelfTestCnt = 0;
			*Step = RVS_SELF_TEST_END;	

			if (DebugCheckFunc(DEBUG_3TH_RVS_SELF_TEST, DEBUG_2ND_TX_ENABLE)) 
			{
				fw_dbgf( D_COM_CK, VT_BLUE "RVS_SELF_TEST_CW_ALL_OFF_CTRL : CW ALL OFF Ctrl Result[%d]/ Next Step[%d]\n" VT_END, g_IRoSts->RvsMDLSelfTestResult.Result, *Step);
			}				
		break;

		case RVS_SELF_TEST_END:
			if (g_SysSts->SelfSts.RvsSelfTestCnt++ > 2)
			{
				g_SysSts->SelfSts.RvsSelfTestOnOff = DISABLE;

				if (DebugCheckFunc(DEBUG_3TH_RVS_SELF_TEST, DEBUG_2ND_TX_ENABLE)) 
				{
					fw_dbgf( D_COM_CK, VT_BLUE "RVS_SELF_TEST_CW_ON_CHECK : CW ON/OFF : LTE21-S[%d],LTE21-M[%d],LTE-08-S[%d],LTE-08-M[%d],LTE-18-S[%d],LTE-18-M[%d],LTE-26-20M-S[%d],LTE-26-20M-M[%d],LTE-26-10M-S[%d],LTE-26-10M-M[%d]\n" VT_END, 
								g_IRoSts->CWOnOff_Lte21_S, g_IRoSts->CWOnOff_Lte21_M, 
								g_IRoSts->CWOnOff_Lte08_S, g_IRoSts->CWOnOff_Lte08_M, 
								g_IRoSts->CWOnOff_Lte18_S, g_IRoSts->CWOnOff_Lte18_M,
								g_IRoSts->CWOnOff_Lte26_20M_S, g_IRoSts->CWOnOff_Lte26_20M_M,
								g_IRoSts->CWOnOff_Lte26_10M_S, g_IRoSts->CWOnOff_Lte26_10M_M );

					fw_dbgf( D_COM_CK, VT_BLUE "Rvs Test End\n" VT_END);						
				}				
				*Step = RVS_SELF_TEST_NO_CHECK;	
			}
		break;
	}
#endif /* NEVER */

}

///////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////
#endif /* NEVER */

#if 1
////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////
//iMHS Delay
////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////
#if 1

void iMHS_DelayCheck(void)
{
	INT8U  ShsBrInx = 0;	//2018-11-05	INT8U  MhsBrInx = 0;
	INT8U  RingConnectFlag = FALSE;
	ST_SubIDStr SrcID;			//정상 ID
	ST_SubIDStr RingID;		//Ring ID
	//INT8U  NodeInfor = 0;
	
	if (TimeOverCheck(TimeriMhsDelay))
	{
		TimerRegist(TimeriMhsDelay, Time1Sec);


		if (g_SysSts->OduSts.QroInitIdSetSetp < QRO_ID_INIT_SET_DIGBD_ID_JOINT_RCU_ID_SEND)
		{
			if (DebugCheckFunc(DEBUG_3TH_AMHS_DELAY, DEBUG_2ND_TX_ENABLE))
			{
				fw_dbgf( D_TH_CK, VT_RED "Delay No Check, ID Setting, QroInitIdSetSetp[%d] \n"VT_END, g_SysSts->OduSts.QroInitIdSetSetp);
			}
			return;
		}

		if ((AmhsConnectionRo(&g_SysSts->SysSubID) == TRUE) )//2016-08-11 check? 원복해야함.&& (g_SysSts->TopolgyRecvFlag == TRUE))
		{
			memcpy((INT8U *)&SrcID,     (INT8U *)&g_SysSts->SysSubID, 3);
			SysSubid_Vaild_Check(&SrcID);
			
			if (AroRingConnectCheckFunc(&SrcID) == TRUE)		//Ring 절체.
			{
				memcpy((INT8U *)&RingID,    (INT8U *)&g_AroRingSts->RingConnectFrameID, 3);
				RingConnectFlag = TRUE;
				
				if (DebugCheckFunc(DEBUG_3TH_AMHS_DELAY, DEBUG_2ND_TX_ENABLE))
					fw_dbgf( D_TH_CK, VT_RED "Ring ID [0x%x][0x%x][0x%x]\n"VT_END, RingID.Data[0], RingID.Data[1], RingID.Data[2]);

			}
			else	//정상 상태.
			{
				memcpy((INT8U *)&RingID,    (INT8U *)&g_SysSts->SysSubID, 3);
				RingConnectFlag = FALSE;
				if (DebugCheckFunc(DEBUG_3TH_AMHS_DELAY, DEBUG_2ND_TX_ENABLE))
					fw_dbgf( D_TH_CK, VT_GREEN "Ring ID [0x%x][0x%x][0x%x]\n"VT_END, RingID.Data[0], RingID.Data[1], RingID.Data[2]);
			}
			
			if ((RingID.QSHS_QHUB >= 1) && (RingID.QSHS_QHUB <= QSHS_BR_MAX))		//AMHS-ASHS 
			{
				if ((RingID.QSHS_QHUB_ID >= 1) && (RingID.QSHS_QHUB_ID <= QSHS_QHUB_MAX))				//AMHS Branch, SHS X
				{
					ShsBrInx = RingID.QSHS_QHUB_ID - 1;			//2018-11-05
				}
				else if ((SrcID.QSHS_QHUB_ID >= 0x09) && (RingID.QSHS_QHUB_ID <= (0x09+QSHS_QHUB_MAX)))		//AMHS Branch, SHS O
				{
					ShsBrInx = RingID.QSHS_QHUB_ID - 0x09;		//2018-11-05
				}
			}
			else	//AMHS-ARO
			{		
				ShsBrInx = 0x00;//RingID.QSHS_QHUB_ID - 1;		//2018-11-05
			}	

			if (ShsBrInx > (QSHS_QHUB_MAX-1)) ShsBrInx = QSHS_QHUB_MAX-1;	//2018-11-05

#if 1
			AutoDelayMeasureFunc(&g_QEiMHSBroadSts->iMhsDelaySts, &g_QiMHSBroadSts->iMhsDelaySts, &g_QiSHSBroadSts[ShsBrInx].iMhsDelaySts, 
									iMHS_DELAY_TYPE_LTE21_SEC1, g_SysSts->SvcNode_Lte21_Sec1, &RingID, &SrcID, RingConnectFlag);
									
			AutoDelayMeasureFunc(&g_QEiMHSBroadSts->iMhsDelaySts, &g_QiMHSBroadSts->iMhsDelaySts, &g_QiSHSBroadSts[ShsBrInx].iMhsDelaySts, 
									iMHS_DELAY_TYPE_LTE08_SEC1, g_SysSts->SvcNode_Lte08_Sec1, &RingID, &SrcID, RingConnectFlag);

			AutoDelayMeasureFunc(&g_QEiMHSBroadSts->iMhsDelaySts, &g_QiMHSBroadSts->iMhsDelaySts, &g_QiSHSBroadSts[ShsBrInx].iMhsDelaySts, 
									iMHS_DELAY_TYPE_LTE18_SEC1, g_SysSts->SvcNode_Lte18_Sec1, &RingID, &SrcID, RingConnectFlag);

			AutoDelayMeasureFunc(&g_QEiMHSBroadSts->iMhsDelaySts, &g_QiMHSBroadSts->iMhsDelaySts, &g_QiSHSBroadSts[ShsBrInx].iMhsDelaySts, 
									iMHS_DELAY_TYPE_LTE26_SEC1, g_SysSts->SvcNode_Lte26_Sec1, &RingID, &SrcID, RingConnectFlag);
#endif /* NEVER */

		}
	}
}



INT8U AroRingConnectCheckFunc(ST_SubIDStr *ID)
{
	//Ret : TRUE(Ring Connect)

	INT8U Ret = FALSE;
	INT16U NodeInx = 0;
//	INT8U RingConnectCnt = 0;
//	INT8U NodeTableInx[QRO_MAX] = {0,};
	
	
	if ( (g_SysSts->TopologRecvTotalNodeCnt == 0) || (g_IRoSts->AroRingConnect != RING_SWITCHING) )
	{
		Ret = FALSE;
	}
	else
	{
		// 1. 자기 Branch의 Cascade 최하위 장비 Frame ID
		for ( NodeInx = 0; NodeInx < g_SysSts->TopologRecvTotalNodeCnt; NodeInx++)
		{
			if (DebugCheckFunc(DEBUG_3TH_AMHS_DELAY, DEBUG_2ND_TX_ENABLE))
			{
				fw_dbgf( D_TH_CK, VT_MAGENTA "[%d]NodeSubID0[0x%X][0x%X]\n"VT_END, NodeInx, g_TopologeSts[NodeInx].NodeSubID[0], ID->Data[0]);
				fw_dbgf( D_TH_CK, VT_MAGENTA "[%d]NodeSubID1[0x%X][0x%X]\n"VT_END, NodeInx, g_TopologeSts[NodeInx].NodeSubID[1], ID->Data[1]);
				fw_dbgf( D_TH_CK, VT_MAGENTA "[%d]NodeSubID2[0x%X][0x%X]\n"VT_END, NodeInx, g_TopologeSts[NodeInx].NodeSubID[2], ID->Data[2]);
				fw_dbgf( D_TH_CK, VT_MAGENTA "[%d]NodeFrameID2[0x%X][0x%X]\n"VT_END, NodeInx, g_TopologeSts[NodeInx].NodeFrameID[2], g_IRoSts->FpgaFrameID[DTU_SISO][2]);
			}
			if ( (g_TopologeSts[NodeInx].NodeSubID[0] == ID->Data[0]) &&			//자기 ID 같은 장비 및 Branch 체크 Ring 연결 체크
			     (g_TopologeSts[NodeInx].NodeSubID[1] == ID->Data[1]) && 
				 ((g_TopologeSts[NodeInx].NodeSubID[2] & 0x40) == 0x40 ) &&		  	// 0x40 : ARO   
				 ((g_TopologeSts[NodeInx].NodeFrameID[2] & 0x07) >= (g_IRoSts->FpgaFrameID[DTU_SISO][2] & 0x07) ) )
			{
//2015-12-07				if ((g_TopologeSts[NodeInx].NodeFrameID[2] & 0x07) == (g_AddOnRoSts->FpgaFrameID[2] & 0x07) )
				if (g_TopologeSts[NodeInx].NodeSubID[2] == ID->Data[2]);
				{
					g_AroRingSts->OwnBrAroToplogyOwnNodeInx = NodeInx;

					if (DebugCheckFunc(DEBUG_3TH_AMHS_DELAY, DEBUG_2ND_TX_ENABLE))
						fw_dbgf( D_TH_CK, VT_MAGENTA "Same NodeInx[%d]\n"VT_END, NodeInx);
				}
				g_AroRingSts->OwnBrAroToplogyEndNodeInx = NodeInx;
				g_AroRingSts->OwnBrAroEndInx = g_TopologeSts[NodeInx].NodeFrameID[2] & 0x07;
				//memcpy(g_AroRingSts->RingConnectFrameID, g_TopologeSts[NodeInx].DownNodeFrameID, 3);		// Ring Connect 타 Branch Frame ID
				Ret = TRUE;
			}
		}		

		if (DebugCheckFunc(DEBUG_3TH_AMHS_DELAY, DEBUG_2ND_TX_ENABLE))
		{
			fw_dbgf( D_TH_CK, VT_MAGENTA "NodeInx[%d]\n"VT_END, NodeInx);
			fw_dbgf( D_TH_CK, VT_MAGENTA "TopologRecvTotalNodeCnt[%d]\n"VT_END, g_SysSts->TopologRecvTotalNodeCnt);
			fw_dbgf( D_TH_CK, VT_MAGENTA "OwnBrAroToplogyOwnNodeInx[%d]\n"VT_END, g_AroRingSts->OwnBrAroToplogyOwnNodeInx);
			fw_dbgf( D_TH_CK, VT_MAGENTA "OwnBrAroToplogyEndNodeInx[%d]\n"VT_END, g_AroRingSts->OwnBrAroToplogyEndNodeInx);
			fw_dbgf( D_TH_CK, VT_MAGENTA "OwnBrAroEndInx[%d]\n"VT_END, g_AroRingSts->OwnBrAroEndInx);
		}

		if (Ret != TRUE) return FALSE;
 
		// 2. 자기 Branch의 자신 밑에 Cascade 된 RO 모두 절체 인지 체크
	
		NodeInx = g_AroRingSts->OwnBrAroToplogyOwnNodeInx;

		if (DebugCheckFunc(DEBUG_3TH_AMHS_DELAY, DEBUG_2ND_TX_ENABLE))
			fw_dbgf( D_TH_CK, VT_MAGENTA "NodeInx[0x%d]\n"VT_END, NodeInx);

		for ( ; (NodeInx < g_SysSts->TopologRecvTotalNodeCnt) && (NodeInx < g_AroRingSts->OwnBrAroToplogyEndNodeInx); NodeInx++)
		{
			if (DebugCheckFunc(DEBUG_3TH_AMHS_DELAY, DEBUG_2ND_TX_ENABLE))
				fw_dbgf( D_TH_CK, VT_CYAN "NodeInx[%d] ConnectInfo[%d]\n"VT_END, NodeInx, g_TopologeSts[NodeInx].ConnectInfo);
			
			if (g_TopologeSts[NodeInx].ConnectInfo != TOPOLOGY_CONNECT_RING)
			{
				return FALSE;
			}
		}		

		// 3. 자기 Branch의 하위 Node Frame ID(타 Branch) 정보 
		memcpy(g_AroRingSts->RingConnectFrameID, g_TopologeSts[g_AroRingSts->OwnBrAroToplogyEndNodeInx].DownNodeFrameID, 3);		// Ring Connect 타 Branch Frame ID
		g_AroRingSts->RingConnectFrameID[2]++;	//ARO에서 하위 Node Alive Message Send할 때 -1 함.

		if (DebugCheckFunc(DEBUG_3TH_AMHS_DELAY, DEBUG_2ND_TX_ENABLE))
			fw_dbgf( D_TH_CK, VT_MAGENTA "RingConnectFrameID[0x%x][0x%x][0x%x]\n"VT_END, g_AroRingSts->RingConnectFrameID[0], g_AroRingSts->RingConnectFrameID[1], g_AroRingSts->RingConnectFrameID[2] );
	
	}


	return Ret;
}

#define DNR_SYS_RFU_OFFSET_LMT		10000	//100.00uSec
#define DNR_CASCADE_OFFSET_LMT		5000	//50.00uSec
void DonorCascadeFunc(ST_iMHS_DELAY_STR *DelaySts, ST_DELAY_OFFSET *CasDelayOffetSts, int SvcPath)
{
	INT8U Inx = 0;
	INT8U ValidFlag = TRUE;

	for ( Inx = 0; Inx < PATH_TYPE_MAX; Inx++)
	{

		switch(SvcPath)
		{
			case iMHS_DELAY_TYPE_LTE21_SEC1:
			{
				CasDelayOffetSts->DnrSysRfuOffset[Inx]    		= WORD(DelaySts->iMhs[Inx].Lte21[0]   			, DelaySts->iMhs[Inx].Lte21[1]);
				//CasDelayOffetSts->DnrCasOffset[Inx]    			= WORD(DelaySts->iMhsCasOffset[Inx].Lte21[0]   	, DelaySts->iMhsCasOffset[Inx].Lte21[1]);
				CasDelayOffetSts->DnrCasOffset[Inx]    			= DelaySts->iMhsCasOffset[Inx].Lte21;
			}
			break;		
			case iMHS_DELAY_TYPE_LTE08_SEC1:
			{
				CasDelayOffetSts->DnrSysRfuOffset[Inx]    		= WORD(DelaySts->iMhs[Inx].Lte08[0]   			, DelaySts->iMhs[Inx].Lte08[1]);
				//CasDelayOffetSts->DnrCasOffset[Inx]    			= WORD(DelaySts->iMhsCasOffset[Inx].Lte08[0]   	, DelaySts->iMhsCasOffset[Inx].Lte08[1]);
				CasDelayOffetSts->DnrCasOffset[Inx]    			= DelaySts->iMhsCasOffset[Inx].Lte08;
			}
			break;
			case iMHS_DELAY_TYPE_LTE18_SEC1:
			{
				CasDelayOffetSts->DnrSysRfuOffset[Inx]    		= WORD(DelaySts->iMhs[Inx].Lte18[0]   			, DelaySts->iMhs[Inx].Lte18[1]);
				//CasDelayOffetSts->DnrCasOffset[Inx]    			= WORD(DelaySts->iMhsCasOffset[Inx].Lte18[0]   	, DelaySts->iMhsCasOffset[Inx].Lte18[1]);
				CasDelayOffetSts->DnrCasOffset[Inx]    			= DelaySts->iMhsCasOffset[Inx].Lte18;
			}
			break;
			case iMHS_DELAY_TYPE_LTE26_SEC1:
			{
				CasDelayOffetSts->DnrSysRfuOffset[Inx]    		= WORD(DelaySts->iMhs[Inx].Lte26_20M[0]   		, DelaySts->iMhs[Inx].Lte26_20M[1]);
				//CasDelayOffetSts->DnrCasOffset[Inx]    			= WORD(DelaySts->iMhsCasOffset[Inx].Lte26_20M[0], DelaySts->iMhsCasOffset[Inx].Lte26_20M[1]);
				CasDelayOffetSts->DnrCasOffset[Inx]    			= DelaySts->iMhsCasOffset[Inx].Lte26_20M;

				CasDelayOffetSts->DnrSysRfuOffset_10M[Inx]    	= WORD(DelaySts->iMhs[Inx].Lte26_10M[0]   		, DelaySts->iMhs[Inx].Lte26_10M[1]);
				//CasDelayOffetSts->DnrCasOffset_10M[Inx]    		= WORD(DelaySts->iMhsCasOffset[Inx].Lte26_10M[0], DelaySts->iMhsCasOffset[Inx].Lte26_10M[1]);
				CasDelayOffetSts->DnrCasOffset_10M[Inx]    		= DelaySts->iMhsCasOffset[Inx].Lte26_10M;
			}
			break;
		}
	}
	//Donor Syste+RFU Valid
	for ( Inx = 0; Inx < PATH_TYPE_MAX; Inx++)
	{
		if (CasDelayOffetSts->DnrSysRfuOffset[PATH_TYPE_FWD0] > DNR_SYS_RFU_OFFSET_LMT) 	//Fail
		{
			ValidFlag = FALSE;
			break;
		}
		else
		{
			ValidFlag = TRUE;
		}
	}	
	CasDelayOffetSts->DnrSysRfuOffsetValid = ValidFlag;

	if (SvcPath == iMHS_DELAY_TYPE_LTE26_SEC1)
	{
		for ( Inx = 0; Inx < PATH_TYPE_MAX; Inx++)
		{
			if (CasDelayOffetSts->DnrSysRfuOffset_10M[PATH_TYPE_FWD0] > DNR_SYS_RFU_OFFSET_LMT) 	//Fail
			{
				ValidFlag = FALSE;
				break;
			}
			else
			{
				ValidFlag = TRUE;
			}
		}	
		CasDelayOffetSts->DnrSysRfuOffsetValid_10M = ValidFlag;
	}

	//Donor Cascade Valid
	for ( Inx = 0; Inx < PATH_TYPE_MAX; Inx++)
	{
		if (CasDelayOffetSts->DnrCasOffset[PATH_TYPE_FWD0] > DNR_CASCADE_OFFSET_LMT) 	//Fail
		{
			ValidFlag = FALSE;
			break;
		}
		else
		{
			ValidFlag = TRUE;
		}
	}	
	CasDelayOffetSts->DnrCasOffsetValid = ValidFlag;

	if (SvcPath == iMHS_DELAY_TYPE_LTE26_SEC1)
	{
		for ( Inx = 0; Inx < PATH_TYPE_MAX; Inx++)
		{
			if (CasDelayOffetSts->DnrCasOffset_10M[PATH_TYPE_FWD0] > DNR_CASCADE_OFFSET_LMT) 	//Fail
			{
				ValidFlag = FALSE;
				break;
			}
			else
			{
				ValidFlag = TRUE;
			}
		}	
		CasDelayOffetSts->DnrCasOffsetValid_10M = ValidFlag;
	}
}


#define RMT_DIG_AMP_OFFSET_LMT		5000	//50.00uSec
void RmtDigAmpDelayOffsetFunc(ST_DELAY_OFFSET *CasDelayOffetSts, int SvcPath)
{
	INT8U Inx = 0;
	INT8U ValidFlag = TRUE;

	switch(SvcPath)
	{
		case iMHS_DELAY_TYPE_LTE21_SEC1:
		{
			//0.01 Step
			CasDelayOffetSts->RmtDigAmpOffset[PATH_TYPE_FWD0] = WORD((INT8U)g_IRoSts->DigFwdDelayOffset.WLte21_S[0], (INT8U)g_IRoSts->DigFwdDelayOffset.WLte21_S[1]) +
																WORD((INT8U)g_IRoSts->AmpFwdDelayOffset.WLte21_S[0], (INT8U)g_IRoSts->AmpFwdDelayOffset.WLte21_S[1]);
			//0.01 Step
			CasDelayOffetSts->RmtDigAmpOffset[PATH_TYPE_RVS0] = WORD((INT8U)g_IRoSts->DigRvs0DelayOffset.WLte21_S[0], (INT8U)g_IRoSts->DigRvs0DelayOffset.WLte21_S[1]) +
																WORD((INT8U)g_IRoSts->AmpRvs0DelayOffset.WLte21_S[0], (INT8U)g_IRoSts->AmpRvs0DelayOffset.WLte21_S[1]);
			//0.01 Step
			CasDelayOffetSts->RmtDigAmpOffset[PATH_TYPE_FWD1] = WORD((INT8U)g_IRoSts->DigFwdDelayOffset.WLte21_M[0], (INT8U)g_IRoSts->DigFwdDelayOffset.WLte21_M[1]) +
																WORD((INT8U)g_IRoSts->AmpFwdDelayOffset.WLte21_M[0], (INT8U)g_IRoSts->AmpFwdDelayOffset.WLte21_M[1]);
			//0.01 Step
			CasDelayOffetSts->RmtDigAmpOffset[PATH_TYPE_RVS1] = WORD((INT8U)g_IRoSts->DigRvs0DelayOffset.WLte21_M[0], (INT8U)g_IRoSts->DigRvs0DelayOffset.WLte21_M[1]) +
																WORD((INT8U)g_IRoSts->AmpRvs0DelayOffset.WLte21_M[0], (INT8U)g_IRoSts->AmpRvs0DelayOffset.WLte21_M[1]);
			//0.01 Step
			CasDelayOffetSts->GuiDelaySet					  = WORD(g_IRoSts->DelaySet_Lte21[0], g_IRoSts->DelaySet_Lte21[1]) * 10;	//0.1Step -> 0.01Step
		}
		break;
		case iMHS_DELAY_TYPE_LTE08_SEC1:
		{
			//0.01 Step
			CasDelayOffetSts->RmtDigAmpOffset[PATH_TYPE_FWD0] = WORD((INT8U)g_IRoSts->DigFwdDelayOffset._2G_Lte08_S[0], (INT8U)g_IRoSts->DigFwdDelayOffset._2G_Lte08_S[1]) +
																WORD((INT8U)g_IRoSts->AmpFwdDelayOffset._2G_Lte08_S[0], (INT8U)g_IRoSts->AmpFwdDelayOffset._2G_Lte08_S[1]);
			//0.01 Step
			CasDelayOffetSts->RmtDigAmpOffset[PATH_TYPE_RVS0] = WORD((INT8U)g_IRoSts->DigRvs0DelayOffset._2G_Lte08_S[0], (INT8U)g_IRoSts->DigRvs0DelayOffset._2G_Lte08_S[1]) +
																WORD((INT8U)g_IRoSts->AmpRvs0DelayOffset._2G_Lte08_S[0], (INT8U)g_IRoSts->AmpRvs0DelayOffset._2G_Lte08_S[1]);
			//0.01 Step
			CasDelayOffetSts->RmtDigAmpOffset[PATH_TYPE_FWD1] = WORD((INT8U)g_IRoSts->DigFwdDelayOffset.Lte08_M[0], (INT8U)g_IRoSts->DigFwdDelayOffset.Lte08_M[1]) +
																WORD((INT8U)g_IRoSts->AmpFwdDelayOffset.Lte08_M[0], (INT8U)g_IRoSts->AmpFwdDelayOffset.Lte08_M[1]);
			//0.01 Step
			CasDelayOffetSts->RmtDigAmpOffset[PATH_TYPE_RVS1] = WORD((INT8U)g_IRoSts->DigRvs0DelayOffset.Lte08_M[0], (INT8U)g_IRoSts->DigRvs0DelayOffset.Lte08_M[1]) +
																WORD((INT8U)g_IRoSts->AmpRvs0DelayOffset.Lte08_M[0], (INT8U)g_IRoSts->AmpRvs0DelayOffset.Lte08_M[1]);
			//0.01 Step
			CasDelayOffetSts->GuiDelaySet					  = WORD(g_IRoSts->DelaySet_Lte08[0], g_IRoSts->DelaySet_Lte08[1]) * 10;	//0.1Step -> 0.01Step
		}
		break;
		case iMHS_DELAY_TYPE_LTE18_SEC1:
		{
			//0.01 Step
			CasDelayOffetSts->RmtDigAmpOffset[PATH_TYPE_FWD0] = WORD((INT8U)g_IRoSts->DigFwdDelayOffset.Lte18_S[0], (INT8U)g_IRoSts->DigFwdDelayOffset.Lte18_S[1]) +
																WORD((INT8U)g_IRoSts->AmpFwdDelayOffset.Lte18_S[0], (INT8U)g_IRoSts->AmpFwdDelayOffset.Lte18_S[1]);
			//0.01 Step
			CasDelayOffetSts->RmtDigAmpOffset[PATH_TYPE_RVS0] = WORD((INT8U)g_IRoSts->DigRvs0DelayOffset.Lte18_S[0], (INT8U)g_IRoSts->DigRvs0DelayOffset.Lte18_S[1]) +
																WORD((INT8U)g_IRoSts->AmpRvs0DelayOffset.Lte18_S[0], (INT8U)g_IRoSts->AmpRvs0DelayOffset.Lte18_S[1]);
			//0.01 Step
			CasDelayOffetSts->RmtDigAmpOffset[PATH_TYPE_FWD1] = WORD((INT8U)g_IRoSts->DigFwdDelayOffset.Lte18_M[0], (INT8U)g_IRoSts->DigFwdDelayOffset.Lte18_M[1]) +
																WORD((INT8U)g_IRoSts->AmpFwdDelayOffset.Lte18_M[0], (INT8U)g_IRoSts->AmpFwdDelayOffset.Lte18_M[1]);
			//0.01 Step
			CasDelayOffetSts->RmtDigAmpOffset[PATH_TYPE_RVS1] = WORD((INT8U)g_IRoSts->DigRvs0DelayOffset.Lte18_M[0], (INT8U)g_IRoSts->DigRvs0DelayOffset.Lte18_M[1]) +
																WORD((INT8U)g_IRoSts->AmpRvs0DelayOffset.Lte18_M[0], (INT8U)g_IRoSts->AmpRvs0DelayOffset.Lte18_M[1]);
			//0.01 Step
			CasDelayOffetSts->GuiDelaySet					  = WORD(g_IRoSts->DelaySet_Lte18[0], g_IRoSts->DelaySet_Lte18[1]) * 10;	//0.1Step -> 0.01Step
		}
		break;

		case iMHS_DELAY_TYPE_LTE26_SEC1:
		{
			//20M
			//0.01 Step
			CasDelayOffetSts->RmtDigAmpOffset[PATH_TYPE_FWD0] = WORD((INT8U)g_IRoSts->DigFwdDelayOffset.Lte26_20M_10M_S[0], (INT8U)g_IRoSts->DigFwdDelayOffset.Lte26_20M_10M_S[1]) +
																WORD((INT8U)g_IRoSts->AmpFwdDelayOffset.Lte26_20M_10M_S[0], (INT8U)g_IRoSts->AmpFwdDelayOffset.Lte26_20M_10M_S[1]);
			//0.01 Step
			CasDelayOffetSts->RmtDigAmpOffset[PATH_TYPE_RVS0] = WORD((INT8U)g_IRoSts->DigRvs0DelayOffset.Lte26_20M_S[0], (INT8U)g_IRoSts->DigRvs0DelayOffset.Lte26_20M_S[1]) +
																WORD((INT8U)g_IRoSts->AmpRvs0DelayOffset.Lte26_20M_S[0], (INT8U)g_IRoSts->AmpRvs0DelayOffset.Lte26_20M_S[1]);
			//0.01 Step
			CasDelayOffetSts->RmtDigAmpOffset[PATH_TYPE_FWD1] = WORD((INT8U)g_IRoSts->DigFwdDelayOffset.Lte26_20M_10M_M[0], (INT8U)g_IRoSts->DigFwdDelayOffset.Lte26_20M_10M_M[1]) +
																WORD((INT8U)g_IRoSts->AmpFwdDelayOffset.Lte26_20M_10M_M[0], (INT8U)g_IRoSts->AmpFwdDelayOffset.Lte26_20M_10M_M[1]);
			//0.01 Step
			CasDelayOffetSts->RmtDigAmpOffset[PATH_TYPE_RVS1] = WORD((INT8U)g_IRoSts->DigRvs0DelayOffset.Lte26_20M_M[0], (INT8U)g_IRoSts->DigRvs0DelayOffset.Lte26_20M_M[1]) +
																WORD((INT8U)g_IRoSts->AmpRvs0DelayOffset.Lte26_20M_M[0], (INT8U)g_IRoSts->AmpRvs0DelayOffset.Lte26_20M_M[1]);
			//10M
			//0.01 Step
			CasDelayOffetSts->RmtDigAmpOffset_10M[PATH_TYPE_FWD0] = WORD((INT8U)g_IRoSts->DigFwdDelayOffset.Lte26_20M_10M_S[0], (INT8U)g_IRoSts->DigFwdDelayOffset.Lte26_20M_10M_S[1]) +
																	WORD((INT8U)g_IRoSts->AmpFwdDelayOffset.Lte26_20M_10M_S[0], (INT8U)g_IRoSts->AmpFwdDelayOffset.Lte26_20M_10M_S[1]);
			//0.01 Step
			CasDelayOffetSts->RmtDigAmpOffset_10M[PATH_TYPE_RVS0] = WORD((INT8U)g_IRoSts->DigRvs1DelayOffset.Lte26_10M_S[0], (INT8U)g_IRoSts->DigRvs1DelayOffset.Lte26_10M_S[1]) +
																	WORD((INT8U)g_IRoSts->AmpRvs1DelayOffset.Lte26_10M_S[0], (INT8U)g_IRoSts->AmpRvs1DelayOffset.Lte26_10M_S[1]);
			//0.01 Step
			CasDelayOffetSts->RmtDigAmpOffset_10M[PATH_TYPE_FWD1] = WORD((INT8U)g_IRoSts->DigFwdDelayOffset.Lte26_20M_10M_M[0], (INT8U)g_IRoSts->DigFwdDelayOffset.Lte26_20M_10M_M[1]) +
																	WORD((INT8U)g_IRoSts->AmpFwdDelayOffset.Lte26_20M_10M_M[0], (INT8U)g_IRoSts->AmpFwdDelayOffset.Lte26_20M_10M_M[1]);
			//0.01 Step
			CasDelayOffetSts->RmtDigAmpOffset_10M[PATH_TYPE_RVS1] = WORD((INT8U)g_IRoSts->DigRvs1DelayOffset.Lte26_10M_M[0], (INT8U)g_IRoSts->DigRvs1DelayOffset.Lte26_10M_M[1]) +
																	WORD((INT8U)g_IRoSts->AmpRvs1DelayOffset.Lte26_10M_M[0], (INT8U)g_IRoSts->AmpRvs1DelayOffset.Lte26_10M_M[1]);
			//
			//0.01 Step
			CasDelayOffetSts->GuiDelaySet					  	  = WORD(g_IRoSts->DelaySet_Lte26[0], g_IRoSts->DelaySet_Lte26[1]) * 10;
		}
		break;
	}

	for ( Inx = 0; Inx < PATH_TYPE_MAX; Inx++)
	{
		if (CasDelayOffetSts->RmtDigAmpOffset[PATH_TYPE_FWD0] > RMT_DIG_AMP_OFFSET_LMT) 	//Fail
		{
			ValidFlag = FALSE;
			break;
		}
		else
		{
			ValidFlag = TRUE;
		}
	}	
	CasDelayOffetSts->RmtDigAmpOffsetValid = ValidFlag;

	if (SvcPath == iMHS_DELAY_TYPE_LTE26_SEC1)
	{
		for ( Inx = 0; Inx < PATH_TYPE_MAX; Inx++)
		{
			if (CasDelayOffetSts->RmtDigAmpOffset_10M[PATH_TYPE_FWD0] > RMT_DIG_AMP_OFFSET_LMT) 	//Fail
			{
				ValidFlag = FALSE;
				break;
			}
			else
			{
				ValidFlag = TRUE;
			}
		}	
		CasDelayOffetSts->RmtDigAmpOffsetValid_10M = ValidFlag;

	}
}

void RemoteCascadeFunc(ST_iMHS_DELAY_STR *DelaySts, ST_DELAY_OFFSET *CasDelayOffetSts, int SvcPath, INT8U BrInx, INT8U RoInx)
{
	//iRO Cascade Delay Offset
	INT8U  Inx = 0;

	for ( Inx = 0; Inx < PATH_TYPE_MAX; Inx++)
	{
		switch(SvcPath)
		{
#if 1
			case iMHS_DELAY_TYPE_LTE21_SEC1:		
				CasDelayOffetSts->RmtCasOffset[Inx] 			= DelaySts->iRoCasOffset[BrInx][RoInx][Inx].Lte21;	
			break;
			case iMHS_DELAY_TYPE_LTE08_SEC1:		
				CasDelayOffetSts->RmtCasOffset[Inx] 			= DelaySts->iRoCasOffset[BrInx][RoInx][Inx].Lte08;	
			break;
			case iMHS_DELAY_TYPE_LTE18_SEC1:		
				CasDelayOffetSts->RmtCasOffset[Inx] 			= DelaySts->iRoCasOffset[BrInx][RoInx][Inx].Lte18;	
			break;
			case iMHS_DELAY_TYPE_LTE26_SEC1:		
				CasDelayOffetSts->RmtCasOffset[Inx] 			= DelaySts->iRoCasOffset[BrInx][RoInx][Inx].Lte26_20M;	
				CasDelayOffetSts->RmtCasOffset_10M[Inx] 		= DelaySts->iRoCasOffset[BrInx][RoInx][Inx].Lte26_10M;	
			break;
#endif /* NEVER */
		
#ifdef NEVER
			case iMHS_DELAY_TYPE_LTE21_SEC1:		
				CasDelayOffetSts->RmtCasOffset[Inx] 			= WORD(DelaySts->iRoCasOffset[BrInx][RoInx][Inx].Lte21[0]	, DelaySts->iRoCasOffset[BrInx][RoInx][Inx].Lte21[1]);	
			break;
			case iMHS_DELAY_TYPE_LTE08_SEC1:		
				CasDelayOffetSts->RmtCasOffset[Inx] 			= WORD(DelaySts->iRoCasOffset[BrInx][RoInx][Inx].Lte08[0]	, DelaySts->iRoCasOffset[BrInx][RoInx][Inx].Lte08[1]);	
			break;
			case iMHS_DELAY_TYPE_LTE18_SEC1:		
				CasDelayOffetSts->RmtCasOffset[Inx] 			= WORD(DelaySts->iRoCasOffset[BrInx][RoInx][Inx].Lte18[0]	, DelaySts->iRoCasOffset[BrInx][RoInx][Inx].Lte18[1]);	
			break;
			case iMHS_DELAY_TYPE_LTE26_SEC1:		
				CasDelayOffetSts->RmtCasOffset[Inx] 			= WORD(DelaySts->iRoCasOffset[BrInx][RoInx][Inx].Lte26_20M[0], DelaySts->iRoCasOffset[BrInx][RoInx][Inx].Lte26_20M[1]);	
				CasDelayOffetSts->RmtCasOffset_10M[Inx] 		= WORD(DelaySts->iRoCasOffset[BrInx][RoInx][Inx].Lte26_10M[0], DelaySts->iRoCasOffset[BrInx][RoInx][Inx].Lte26_10M[1]);	
			break;
#endif /* NEVER */
		}
	}
}

void AutoDelayMeasureFunc(ST_iMHS_DELAY_STR *EimhsDelaySts, ST_iMHS_DELAY_STR *iMhsDelaySts, ST_iMHS_DELAY_STR *iShsDelaySts, int SvcPath, int SvcNode,
								ST_SubIDStr * ID, ST_SubIDStr * SrcID,	INT8U RingConnect)	
{
	//역방향 mimo는 Delay Offset 적용하지 않는다.
	// (QRO_MAX*2) = Ring
	// MHS 입력 : Sector1, 4th Sector1은 제외
	//AMHS 입력 : Sector2, 4th Sector1 포함 

	INT16U DnrSysRfuOffset[PATH_TYPE_MAX] = {0,};
	INT16U RmtDigAmpOffset[PATH_TYPE_MAX] = {0,};

	INT32U DnrSysRfuOffset_10M[PATH_TYPE_MAX] = {0,};		//Lte2.6G 10M Only
	INT32U RmtDigAmpOffset_10M[PATH_TYPE_MAX] = {0,};		//Lte2.6G 10M Only

	INT16U DnrCas_EiMhs_iMhs_Offset[PATH_TYPE_MAX] = {0,};
	INT16U DnrCas_iMhs_iShs_Offset[PATH_TYPE_MAX] = {0,};
	INT16U RmtCasOffset[(QRO_MAX*2)][PATH_TYPE_MAX] = {{0,}, {0,}};

	INT16U DnrCas_EiMhs_iMhs_Offset_10M[PATH_TYPE_MAX] = {0,};		//Lte2.6G 10M Only
	INT16U DnrCas_iMhs_iShs_Offset_10M[PATH_TYPE_MAX] = {0,};		//Lte2.6G 10M Only
	INT16U RmtCasOffset_10M[(QRO_MAX*2)][PATH_TYPE_MAX] = {{0,}, {0,}};					//Lte2.6G 10M Only


	INT32U DonorDelayOffset[PATH_TYPE_MAX] = {0,};
	INT32U RemoteDelayOffset[PATH_TYPE_MAX] = {0,};

	INT32U DonorDelayOffset_10M[PATH_TYPE_MAX] = {0,};			//Lte2.6G 10M Only
	INT32U RemoteDelayOffset_10M[PATH_TYPE_MAX] = {0,};			//Lte2.6G 10M Only

	INT32U OpticDistance = 0;

	INT32U DonorOpticDistance = 0;
	INT32U RemoteOpticDistance = 0;
	INT16U OpticDistance_EiMHS_iMHS = 0;				//d  , Delay 측정값(EiMHS->iMHS Branch별) 0xAB5C
	INT16U OpticDistance_iMHS_iSHS = 0;					//d' , Delay 측정값(iMHS->iSHS or iRO Branch별) 0xAB5C

	INT16U OpticDistance_iRO[(QRO_MAX*2)] = {0,};		 


	INT32U TotalDelayVal[PATH_TYPE_MAX] = {0,};
	INT16U TotalOffsetDelayVal[PATH_TYPE_MAX] = {0,};


	INT32U TotalDelayVal_10M[PATH_TYPE_MAX] = {0,};
	INT16U TotalOffsetDelayVal_10M[PATH_TYPE_MAX] = {0,};
	

	INT8U  Inx = 0;
	INT8U  RoInx = 0;
	INT8U  OwnRoInx = 0;
	INT8U  iShsUseFlag = FALSE;
	INT8U  ShsUseFlag = FALSE;
	//INT8S  Tx1DelayOffset = 0;
	INT8U  OwnRoDelayInforInx = 0;
//2015-12-05	ST_SubIDStr ID;	

	INT8U  MhsBrInx = 0;
	INT8U  ShsBrInx = 0;
	INT8U  SrcMhsBrInx = 0;
	INT8U  SrcShsBrInx = 0;
	INT8U  RoCnt = 0;//(g_AddOnRoSts->FpgaFrameID[2] & 0x0F);			//물리적 Ro 갯수 
	INT8U  OwnRoCnt = 0;												//물리적 Ro 갯수 
	INT8U  TotalRoCnt = 0;												//물리적 Ro 갯수 


	ST_DELAY_OFFSET EimhsDelayOffsetSts;
	ST_DELAY_OFFSET iMhsDelayOffsetSts;
	ST_DELAY_OFFSET iShsDelayOffsetSts;

	ST_DELAY_OFFSET RmtDelayOffsetSts;
	
//2015-12-05	memcpy((INT8U *)&ID,     (INT8U *)&g_SysSts->SysSubID, 3);
//2015-12-05	SysSubid_Vaild_Check(&ID);


	if (RingConnect == TRUE)
	{
#ifdef NEVER	//2015-12-08
		//Ring 타 Branch 연결된 Cascade Ro 갯수
		RoCnt = (g_AroRingSts->RingConnectFrameID[2] & 0x0F);			//물리적 Ro 갯수 

		//자기 Branch의 
		OwnRoCnt = g_AroRingSts->OwnBrAroEndInx - (g_AddOnRoSts->FpgaFrameID[2] & 0x0F);

		//Total Ro Cnt
		TotalRoCnt = RoCnt + OwnRoCnt;
#endif /* NEVER */

#if 1	//2015-12-08
		//Ring 타 Branch 연결된 Cascade Ro 갯수
		RoCnt = (g_AroRingSts->RingConnectFrameID[2] & 0x0F);	
#ifdef NEVER
		if (g_AroRingSts->RingConnectFrameID[2] == 0xFF)		//Branch 연결 
		{
			RoCnt = 0;
		}
		else
		{
			RoCnt = (g_AroRingSts->RingConnectFrameID[2] & 0x0F)+1;			//물리적 Ro 갯수 
		}
#endif /* NEVER */

		//자기 Branch의 
		OwnRoCnt = g_AroRingSts->OwnBrAroEndInx - (g_IRoSts->FpgaFrameID[DTU_SISO][2] & 0x0F);

		//Total Ro Cnt
		TotalRoCnt = RoCnt + OwnRoCnt;
#endif /* NEVER */

	}
	else
	{
		RoCnt = (g_IRoSts->FpgaFrameID[DTU_SISO][2] & 0x0F);			//물리적 Ro 갯수 
		TotalRoCnt = RoCnt;
	}

	if (DebugCheckFunc(DEBUG_3TH_AMHS_DELAY, DEBUG_2ND_TX_ENABLE))	
	{
		fw_dbgf( D_TH_CK, VT_MAGENTA "START Ring Connect[%d] TotalRoCnt[%d] RoCnt[%d] SvcNode[%s] SvcPath[%s]\n"VT_END, RingConnect, TotalRoCnt, RoCnt, Delay_Node_Type_str(SvcNode), Delay_Node_Path_str(SvcPath));
		fw_dbgf( D_TH_CK, VT_GREEN "ID[0x%x][0x%x][0x%x], SrcID[0x%x][0x%x][0x%x]\n"VT_END, ID->Data[0], ID->Data[1], ID->Data[2],
																					SrcID->Data[0], SrcID->Data[1], SrcID->Data[2]);
	}
	
	if ( ((ID->Data[0] == 0x00) && (ID->Data[1] == 0x00)) ||	// && (ID->Data[2] == 0x00)) || 
		 ((ID->Data[0] == 0xFF) && (ID->Data[1] == 0xFF)) ||	// && (ID->Data[2] == 0xFF)) || 
		 ((SrcID->Data[0] == 0x00) && (SrcID->Data[1] == 0x00)) ||	// && (SrcID->Data[2] == 0x00)) || 
		 ((SrcID->Data[0] == 0xFF) && (SrcID->Data[1] == 0xFF)) )	// && (SrcID->Data[2] == 0xFF)) )
	{
		if (DebugCheckFunc(DEBUG_3TH_AMHS_DELAY, DEBUG_2ND_TX_ENABLE))
		{
				fw_dbgf( D_TH_CK, VT_RED "Error ID [0x%x][0x%x][0x%x], SrcID[0x%x][0x%x][0x%x]\n"VT_END, ID->Data[0], ID->Data[1], ID->Data[2],
																							SrcID->Data[0], SrcID->Data[1], SrcID->Data[2]);
		}
		return;
	}

	//ASHS 존재 여부
	ShsUseFlag = FALSE;
	if ((ID->QSHS_QHUB >= 1) && (ID->QSHS_QHUB <= QSHS_BR_MAX))		//AMHS-ASHS 
	{
		if ((ID->QSHS_QHUB_ID >= 1) && (ID->QSHS_QHUB_ID <= QSHS_QHUB_MAX))				//AMHS Branch, SHS X
		{
			MhsBrInx = ID->QSHS_QHUB_ID - 1;
		}
		else if ((ID->QSHS_QHUB_ID >= 0x09) && (ID->QSHS_QHUB_ID <= (0x09+QSHS_QHUB_MAX)))		//AMHS Branch, SHS O
		{
			MhsBrInx = ID->QSHS_QHUB_ID - 0x09;
			ShsUseFlag = TRUE;
		}
		ShsBrInx = ID->QSHS_QHUB - 1;
		
		iShsUseFlag = TRUE;
	}
	else	//AMHS-ARO
	{		
		MhsBrInx = ID->QSHS_QHUB_ID - 1;
		ShsBrInx = 0;		//UNUSE

		iShsUseFlag = FALSE;
	}	

	if (DebugCheckFunc(DEBUG_3TH_AMHS_DELAY, DEBUG_2ND_TX_ENABLE))
		fw_dbgf( D_TH_CK, VT_GREEN "Donor Offset Check AShsUseFlag[%d]ShsUseFlag[%d]\n"VT_END, iShsUseFlag, ShsUseFlag);

#if 1
	switch(SvcPath)
	{
	

		case iMHS_DELAY_TYPE_LTE08_SEC1:
		case iMHS_DELAY_TYPE_LTE18_SEC1:
		case iMHS_DELAY_TYPE_LTE21_SEC1:
		case iMHS_DELAY_TYPE_LTE26_SEC1:
			//Delay Offset//
			DonorCascadeFunc(EimhsDelaySts, &EimhsDelayOffsetSts, SvcPath);
			DonorCascadeFunc(iMhsDelaySts,  &iMhsDelayOffsetSts,  SvcPath);
			DonorCascadeFunc(iShsDelaySts,  &iShsDelayOffsetSts,  SvcPath);
		break;
		

		default:
			if (DebugCheckFunc(DEBUG_3TH_AMHS_DELAY, DEBUG_2ND_TX_ENABLE))
				fw_dbgf( D_COM_CK, VT_RED "Service Path Error[%s] \n" VT_END, Delay_Node_Path_str(SvcPath));
			return;
		break;
	}
#endif /* NEVER */


	if (DebugCheckFunc(DEBUG_3TH_AMHS_DELAY, DEBUG_2ND_TX_ENABLE))
		fw_dbgf( D_TH_CK, VT_GREEN "Donor Distance Check\n"VT_END);


	//Donor Optic Distance, Donor Cascade Offset, Donor-iRO0(첫번째)//
	switch(SvcNode)
	{
		case SVC_NODE_QEiMHS:
			//Donor Optic Distance
			OpticDistance_EiMHS_iMHS = WORD(g_QEiMHSBroadSts->DelayMeasureBr[BRANCH1][0], g_QEiMHSBroadSts->DelayMeasureBr[BRANCH1][1]);   //EiMHS-iMHS 

			//Donor System+RFU Delay Offset
			for ( Inx = 0; Inx < PATH_TYPE_MAX; Inx++)
			{
				//Donor EiMHS System+Rfu Offset
				DnrSysRfuOffset[Inx] = EimhsDelayOffsetSts.DnrSysRfuOffset[Inx];						//EiMHS System Offset 0xABA5
				//Donor Cascade Offset, EiMHS-iMHS
				DnrCas_EiMhs_iMhs_Offset[Inx] = EimhsDelayOffsetSts.DnrCasOffset[Inx];					//EiMHS Cascade Offset 0xABA6

				if (SvcPath == iMHS_DELAY_TYPE_LTE26_SEC1) 	//LTE2.6 10M
				{
					//Donor EiMHS System+Rfu Offset
					DnrSysRfuOffset_10M[Inx] = EimhsDelayOffsetSts.DnrSysRfuOffset_10M[Inx];			//EiMHS System Offset 0xABA5
					//Donor Cascade Offset, EiMHS-iMHS
					DnrCas_EiMhs_iMhs_Offset_10M[Inx]  = EimhsDelayOffsetSts.DnrCasOffset_10M[Inx];		//EiMHS Cascade Offset 0xABA6
				}
			}
			
			if (iShsUseFlag == TRUE)	//iSHS 존재 여부
			{
				//Donor Optic Distance iMHS - iSHS
				OpticDistance_iMHS_iSHS 	= WORD(g_QiMHSBroadSts->DelayMeasureBr[MhsBrInx][0], g_QiMHSBroadSts->DelayMeasureBr[MhsBrInx][1]);   	 			  	
				//iSHS-iRO0 Optic Distance
				OpticDistance_iRO[CASCADE1] = WORD(g_QiSHSBroadSts[MhsBrInx].DelayMeasureBr[ShsBrInx][0], g_QiSHSBroadSts[MhsBrInx].DelayMeasureBr[ShsBrInx][1]);   

				for ( Inx = 0; Inx < PATH_TYPE_MAX; Inx++)
				{
					//Donor Cascade Offset, iMHS-iSHS
					DnrCas_iMhs_iShs_Offset[Inx] = iMhsDelayOffsetSts.DnrCasOffset[Inx];				//iMHS Cascade Offset 0xABA5

					if (SvcPath == iMHS_DELAY_TYPE_LTE26_SEC1) 	//LTE2.6 10M
					{
						DnrCas_iMhs_iShs_Offset_10M[Inx] = iMhsDelayOffsetSts.DnrCasOffset_10M[Inx];	//iMHS Cascade Offset 0xABA6
					}
				}
			}
			else //iSHS UnUse
			{		

				//Donor Optic Distance iMHS - iSHS
				OpticDistance_iMHS_iSHS = 0;
				//iMHS-iRO0 Optic Distance
				OpticDistance_iRO[CASCADE1] = WORD(g_QiMHSBroadSts->DelayMeasureBr[MhsBrInx][0], g_QiMHSBroadSts->DelayMeasureBr[MhsBrInx][1]); 
				
				for ( Inx = 0; Inx < PATH_TYPE_MAX; Inx++)
				{
					//Donor Cascade Offset, iMHS-iSHS
					DnrCas_iMhs_iShs_Offset[Inx] = 0;			//iMHS Cascade Offset 0xABA5

					if (SvcPath == iMHS_DELAY_TYPE_LTE26_SEC1) 	//LTE2.6 10M
					{
						DnrCas_iMhs_iShs_Offset_10M[Inx] = 0;	//iMHS Cascade Offset 0xABA6
					}				
				}
			}	
		break;
		
		
		case SVC_NODE_QiMHS:
			//Donor Optic Distance
			OpticDistance_EiMHS_iMHS = 0;   		// EiMHS UnUse
		
			//Donor System+RFU Delay Offset
			for ( Inx = 0; Inx < PATH_TYPE_MAX; Inx++)
			{
				//Donor iMHS System+Rfu Offset
				DnrSysRfuOffset[Inx] = iMhsDelayOffsetSts.DnrSysRfuOffset[Inx];					//iMHS System Offset 0xABA5

				if (SvcPath == iMHS_DELAY_TYPE_LTE26_SEC1) 	//LTE2.6 10M
				{
					//Donor System+Rfu Offset
					DnrSysRfuOffset_10M[Inx] = iMhsDelayOffsetSts.DnrSysRfuOffset_10M[Inx];		//iMHS System Offset 0xABA6
				}
			}

			if (iShsUseFlag == TRUE)	//iSHS 존재 여부
			{
				//Donor Optic Distance iMHS - iSHS
				OpticDistance_iMHS_iSHS 	= WORD(g_QiMHSBroadSts->DelayMeasureBr[MhsBrInx][0], g_QiMHSBroadSts->DelayMeasureBr[MhsBrInx][1]);   	 			  	
				//iSHS-iRO0 Optic Distance
				OpticDistance_iRO[CASCADE1] = WORD(g_QiSHSBroadSts[MhsBrInx].DelayMeasureBr[ShsBrInx][0], g_QiSHSBroadSts[MhsBrInx].DelayMeasureBr[ShsBrInx][1]);   

				for ( Inx = 0; Inx < PATH_TYPE_MAX; Inx++)
				{
					//Donor Cascade Offset, iMHS-iSHS
					DnrCas_iMhs_iShs_Offset[Inx] = iMhsDelayOffsetSts.DnrCasOffset[Inx];				//iMHS Cascade Offset 0xABA5

					if (SvcPath == iMHS_DELAY_TYPE_LTE26_SEC1) 	//LTE2.6 10M
					{
						DnrCas_iMhs_iShs_Offset_10M[Inx] = iMhsDelayOffsetSts.DnrCasOffset_10M[Inx];	//iMHS Cascade Offset 0xABA6
					}
				}
			}
			else //iSHS UnUse
			{		
				//Donor Optic Distance iMHS - iSHS
				OpticDistance_iMHS_iSHS = 0;
				//iMHS-iRO0 Optic Distance
				OpticDistance_iRO[CASCADE1] = WORD(g_QiMHSBroadSts->DelayMeasureBr[MhsBrInx][0], g_QiMHSBroadSts->DelayMeasureBr[MhsBrInx][1]); 
				
				for ( Inx = 0; Inx < PATH_TYPE_MAX; Inx++)
				{
					//Donor Cascade Offset, iMHS-iSHS
					DnrCas_iMhs_iShs_Offset[Inx] = 0;			//iMHS Cascade Offset 0xABA5

					if (SvcPath == iMHS_DELAY_TYPE_LTE26_SEC1) 	//LTE2.6 10M
					{
						DnrCas_iMhs_iShs_Offset_10M[Inx] = 0;	//iMHS Cascade Offset 0xABA6
					}				
				}
			}	
		break;


		case SVC_NODE_QiSHS:
			//Donor Optic Distance
			OpticDistance_EiMHS_iMHS = 0;   		// EiMHS UnUse
			OpticDistance_iMHS_iSHS = 0;   			// iMHS NoService, iSHS Service
			//iSHS-iRO0 Optic Distance
			OpticDistance_iRO[CASCADE1] = WORD(g_QiSHSBroadSts[MhsBrInx].DelayMeasureBr[ShsBrInx][0], g_QiSHSBroadSts[MhsBrInx].DelayMeasureBr[ShsBrInx][1]);   

			//Donor System+RFU Delay Offset
			for ( Inx = 0; Inx < PATH_TYPE_MAX; Inx++)
			{
				//Donor iSHS System+Rfu Offset
				DnrSysRfuOffset[Inx] = iShsDelayOffsetSts.DnrSysRfuOffset[Inx];					//iMHS System Offset 0xABA5

				if (SvcPath == iMHS_DELAY_TYPE_LTE26_SEC1) 	//LTE2.6 10M
				{
					//Donor System+Rfu Offset
					DnrSysRfuOffset_10M[Inx] = iShsDelayOffsetSts.DnrSysRfuOffset_10M[Inx];		//iMHS System Offset 0xABA6
				}
			}
		break;		
		

		default:
			if (DebugCheckFunc(DEBUG_3TH_AMHS_DELAY, DEBUG_2ND_TX_ENABLE))
				fw_dbgf( D_COM_CK, VT_RED "Service Node Error[%s] \n" VT_END, Delay_Node_Type_str(SvcNode));
			return;
		break;		
	}

	if (DebugCheckFunc(DEBUG_3TH_AMHS_DELAY, DEBUG_2ND_TX_ENABLE))
		fw_dbgf( D_TH_CK, VT_CYAN " d'' Delay 측정값(Branch별) A_ID 0xAB5C OpticDistance_ARO[CASCADE1][%d]\n"VT_END,OpticDistance_iRO[CASCADE1]);


	///////////////////////////////////////
	//Remote Delay Offset  
	///////////////////////////////////////
	if (DebugCheckFunc(DEBUG_3TH_AMHS_DELAY, DEBUG_2ND_TX_ENABLE))
		fw_dbgf( D_TH_CK, VT_GREEN "Remote Offset Check\n"VT_END);

	//Buffer Init
	for ( RoInx = 0; RoInx < (QRO_MAX*2); RoInx++)		
	{
		for ( Inx = 0; Inx < PATH_TYPE_MAX; Inx++)
		{
			RmtCasOffset[RoInx][Inx] = 0x00;					//0xABA7, 11 ,  iRO Cascade Offset
			RmtCasOffset_10M[RoInx][Inx] = 0x00;				//0xABA7, 11 ,  iRO Cascade Offset
		}		
	}

	//자신 ARO의 AMP, Digital Delay Offset
	RmtDigAmpDelayOffsetFunc(&RmtDelayOffsetSts, SvcPath);			//RO 자신의 Delay Offset(Dig, Amp)	

	if (RingConnect != TRUE)
	{
		//자신의 Remote Cascade Offset
		if (iShsUseFlag == TRUE)	//ASHS 존재 여부
		{
			RemoteCascadeFunc(iShsDelaySts, &RmtDelayOffsetSts, SvcPath, ShsBrInx, RoCnt);		//ASHS 연결된 ARO Remote Cascade Delay
		}
		else
		{		
			RemoteCascadeFunc(iMhsDelaySts, &RmtDelayOffsetSts, SvcPath, MhsBrInx, RoCnt);		//AMHS 연결된 ARO Remote Cascade Delay
		}	
	}

	for ( Inx = 0; Inx < PATH_TYPE_MAX; Inx++)
	{
		//Remote System Delay
		RmtDigAmpOffset[Inx] = RmtDelayOffsetSts.RmtDigAmpOffset[Inx];					//RO 자신의 Delay Offset(Dig, Amp)	

		//Lte2.6 10M
		if (SvcPath == iMHS_DELAY_TYPE_LTE26_SEC1)
		{
			RmtDigAmpOffset_10M[Inx] = RmtDelayOffsetSts.RmtDigAmpOffset_10M[Inx];		//RO 자신의 Delay Offset(Dig, Amp)	
		}	
	}		

	OwnRoInx = 0;//RoInx;	// RoInx 변경 금지
	//타 Branch의 ARO 만큼 iRO Remote Distance, Offset
	for ( RoInx = 1; RoInx <= RoCnt; RoInx++)		//RO0(첫번째)는 위에서 update, RO1 ~ OpticDistance S
	{		
		//Remote Optic Distance
		if (iShsUseFlag == TRUE)	//ASHS 존재 여부
		{
			OpticDistance_iRO[RoInx] = WORD(iShsDelaySts->DelayMeasureRo[ShsBrInx][(RoInx-1)][EXT_BR0_ARO][0], iShsDelaySts->DelayMeasureRo[ShsBrInx][(RoInx-1)][EXT_BR0_ARO][1]);
		}
		else
		{		
			OpticDistance_iRO[RoInx] = WORD(iMhsDelaySts->DelayMeasureRo[MhsBrInx][(RoInx-1)][EXT_BR0_ARO][0], iMhsDelaySts->DelayMeasureRo[MhsBrInx][(RoInx-1)][EXT_BR0_ARO][1]);
		}

		if (DebugCheckFunc(DEBUG_3TH_AMHS_DELAY, DEBUG_2ND_TX_ENABLE))
	 		fw_dbgf( D_TH_CK, VT_CYAN "e? Delay 측정값(Branch별) A_ID 0xACB0 RoInx[%d] OpticDistance_iRO[%d]\n"VT_END,  RoInx, OpticDistance_iRO[RoInx]);

		//Remote Cascade Delay
		for ( Inx = 0; Inx < PATH_TYPE_MAX; Inx++)
		{
			if (iShsUseFlag == TRUE)	//ASHS 존재 여부
			{
				RemoteCascadeFunc(iShsDelaySts, &RmtDelayOffsetSts, SvcPath, ShsBrInx, (RoInx-1));		//ASHS 연결된 iRO Remote Cascade Delay
			}
			else
			{		
				RemoteCascadeFunc(iMhsDelaySts, &RmtDelayOffsetSts, SvcPath, MhsBrInx, (RoInx-1));		//AMHS 연결된 iRO Remote Cascade Delay
			}	
	
			RmtCasOffset[(RoInx-1)][Inx] = RmtDelayOffsetSts.RmtCasOffset[Inx];							//0xAB6D, 11, iRO Cascade Offset
			//LTE2.6 10M
			if (SvcPath == iMHS_DELAY_TYPE_LTE26_SEC1) 
			{
				RmtCasOffset_10M[(RoInx-1)][Inx] = RmtDelayOffsetSts.RmtCasOffset_10M[Inx];				//0xAB6D, 11, iRO Cascade Offset
			}	

			if (DebugCheckFunc(DEBUG_3TH_AMHS_DELAY, DEBUG_2ND_TX_ENABLE))
			{
			 	fw_dbgf( D_TH_CK, VT_MAGENTA "11? Inx[%s] RoInx[%d] Cascade Delay Offset A_ID 0xABA7 [%d]\n" VT_END, 	Path_Type_str(Inx), RoInx, RmtCasOffset[(RoInx-1)][Inx]);
			 	fw_dbgf( D_TH_CK, VT_MAGENTA "11? Inx[%s] RoInx[%d] Cascade Delay Offset A_ID 0xABA7 10M[%d]\n" VT_END, Path_Type_str(Inx), RoInx, RmtCasOffset_10M[(RoInx-1)][Inx]);
		 	}

		}

		OwnRoInx = RoInx;	// RoInx 변경 금지
    }
	
	// Ring 연결 시 자신의 Remote OptDistance, Offset 
	if (DebugCheckFunc(DEBUG_3TH_AMHS_DELAY, DEBUG_2ND_TX_ENABLE))
		fw_dbgf( D_TH_CK, VT_GREEN "Ring  Check OwnRoInx[%d] MhsBrInx[%d], ShsBrInx[%d]\n"VT_END, OwnRoInx, MhsBrInx, ShsBrInx);
 
	//ASHS 존재 여부
	if ((SrcID->QSHS_QHUB >= 1) && (SrcID->QSHS_QHUB <= QSHS_BR_MAX))		//AMHS-ASHS 
	{
		if ((SrcID->QSHS_QHUB_ID >= 1) && (SrcID->QSHS_QHUB_ID <= QSHS_QHUB_MAX))				//AMHS Branch, SHS X
		{
			SrcMhsBrInx = SrcID->QSHS_QHUB_ID - 1;
		}
		else if ((SrcID->QSHS_QHUB_ID >= 0x09) && (SrcID->QSHS_QHUB_ID <= (0x09+QSHS_QHUB_MAX)))		//AMHS Branch, SHS O
		{
			SrcMhsBrInx = SrcID->QSHS_QHUB_ID - 0x09;
		}
		SrcShsBrInx = SrcID->QSHS_QHUB - 1;
		
		iShsUseFlag = TRUE;
	}
	else	//AMHS-ARO
	{		
		SrcMhsBrInx = SrcID->QSHS_QHUB_ID - 1;
		SrcShsBrInx = 0;		//UNUSE

		iShsUseFlag = FALSE;
	}	

	if ((RingConnect == TRUE) && (OwnRoCnt == 0))
	{
		if (iShsUseFlag == TRUE)	//ASHS 존재 여부
		{
			RemoteCascadeFunc(iShsDelaySts, &RmtDelayOffsetSts, SvcPath, SrcShsBrInx, OwnRoCnt);		//ASHS 연결된 ARO Remote Cascade Delay
		}
		else
		{		
			RemoteCascadeFunc(iMhsDelaySts, &RmtDelayOffsetSts, SvcPath, SrcMhsBrInx, OwnRoCnt);		//AMHS 연결된 ARO Remote Cascade Delay
		}	
	}
	
	if ((RingConnect == TRUE) && (RoCnt < TotalRoCnt))
	{
		// OwnRoInx 변경 금지, 자기 Branch(SrcMhsBrInx, SrcShsBrInx)의 cascade Remote Offset, 순서 반대로 
		OwnRoDelayInforInx = g_AroRingSts->OwnBrAroEndInx;		//자기 Branch의 최하위 RO Frame ID

		if (DebugCheckFunc(DEBUG_3TH_AMHS_DELAY, DEBUG_2ND_TX_ENABLE))
		{
			fw_dbgf( D_TH_CK, VT_GREEN "Src Check OwnRoInx[%d] SrcMhsBrInx[%d], SrcShsBrInx[%d], TotalRoCnt[%d]\n"VT_END, OwnRoInx, SrcMhsBrInx, SrcShsBrInx, TotalRoCnt);
			fw_dbgf( D_TH_CK, VT_YELLOW "OwnRoInx[%d]\n"VT_END, OwnRoInx);
			fw_dbgf( D_TH_CK, VT_YELLOW "OwnRoDelayInforInx[%d] AShsUseFlag[%d]\n"VT_END, OwnRoDelayInforInx, iShsUseFlag);
		}
			
		for ( ; OwnRoInx <= TotalRoCnt; OwnRoInx++)		//R0는 위에서 update, RO1 ~ OpticDistance S
		{
			if (OwnRoInx > 0)
			{
				if (iShsUseFlag == TRUE)	//ASHS 존재 여부
				{
					OpticDistance_iRO[OwnRoInx] = WORD( iShsDelaySts->DelayMeasureRo[SrcShsBrInx][OwnRoDelayInforInx][EXT_BR0_ARO][0], 
														iShsDelaySts->DelayMeasureRo[SrcShsBrInx][OwnRoDelayInforInx][EXT_BR0_ARO][1]);
				}
				else
				{		
					OpticDistance_iRO[OwnRoInx] = WORD( iMhsDelaySts->DelayMeasureRo[SrcMhsBrInx][OwnRoDelayInforInx][EXT_BR0_ARO][0], 
					            						iMhsDelaySts->DelayMeasureRo[SrcMhsBrInx][OwnRoDelayInforInx][EXT_BR0_ARO][1]);
				}
				
				if (DebugCheckFunc(DEBUG_3TH_AMHS_DELAY, DEBUG_2ND_TX_ENABLE))
					fw_dbgf( D_TH_CK, VT_BLUE "OpticDistance_iRO OwnRoInx[%d] OwnRoDelayInforInx[%d] [%d]\n"VT_END,  OwnRoInx, OwnRoDelayInforInx, OpticDistance_iRO[OwnRoInx]);
					
				for ( Inx = 0; Inx < PATH_TYPE_MAX; Inx++)
				{
					//ASHS or AMHS 연결된 ARO Remote Cascade Delay
					if (iShsUseFlag == TRUE)	//ASHS 존재 여부
					{
						RemoteCascadeFunc(iShsDelaySts, &RmtDelayOffsetSts, SvcPath, SrcShsBrInx, OwnRoDelayInforInx);		
					}
					else
					{		
						RemoteCascadeFunc(iMhsDelaySts, &RmtDelayOffsetSts, SvcPath, SrcMhsBrInx, OwnRoDelayInforInx);		
					}
					
					RmtCasOffset[(RoInx-1)][Inx] = RmtDelayOffsetSts.RmtCasOffset[Inx];							//0xABA7, 11, iRO Cascade Offset
					//LTE2.6 10M
					if (SvcPath == iMHS_DELAY_TYPE_LTE26_SEC1) 
					{
						RmtCasOffset_10M[(RoInx-1)][Inx] = RmtDelayOffsetSts.RmtCasOffset_10M[Inx];				//0xABA7, 11, iRO Cascade Offset
					}	


					if (DebugCheckFunc(DEBUG_3TH_AMHS_DELAY, DEBUG_2ND_TX_ENABLE))
					{
					 	fw_dbgf( D_TH_CK, VT_MAGENTA "11? Inx[%s] OwnRoInx[%d] Cascade Delay Offset A_ID 0xABA7 [%d]\n" VT_END, 	Path_Type_str(Inx), OwnRoInx, RmtCasOffset[(OwnRoInx-1)][Inx]);
					 	fw_dbgf( D_TH_CK, VT_MAGENTA "11? Inx[%s] OwnRoInx[%d] Cascade Delay Offset A_ID 0xABA7 10M[%d]\n" VT_END, 	Path_Type_str(Inx), OwnRoInx, RmtCasOffset_10M[(OwnRoInx-1)][Inx]);
					}
				}

				if (OwnRoDelayInforInx > 0) OwnRoDelayInforInx--;
			}
	    }
	}


	



	//Total Sum
	
	//Donor + Remote Optic Distance
	DonorOpticDistance = OpticDistance_EiMHS_iMHS + OpticDistance_iMHS_iSHS;
	if (DebugCheckFunc(DEBUG_3TH_AMHS_DELAY, DEBUG_2ND_TX_ENABLE))
	{
		fw_dbgf( D_TH_CK, VT_GREEN  "Donor 광거리 합[%d]\n"VT_END,  DonorOpticDistance);
		fw_dbgf( D_TH_CK, VT_CYAN " d  QEiMHS Delay 측정값(Branch별) A_ID 0xAB5C, OpticDistance_EiMHS_iMHS[%d]\n"VT_END, OpticDistance_EiMHS_iMHS);
		fw_dbgf( D_TH_CK, VT_CYAN " d' QiMHS  Delay 측정값(Branch별) A_ID 0xAB5C, OpticDistance_iMHS_iSHS [%d]\n"VT_END, OpticDistance_iMHS_iSHS);
	}

    RemoteOpticDistance = 0;
	for ( Inx = 0; Inx <= TotalRoCnt; Inx++)		//R0 X, RO1 ~ 
	{
		RemoteOpticDistance += OpticDistance_iRO[Inx];

		if (DebugCheckFunc(DEBUG_3TH_AMHS_DELAY, DEBUG_2ND_TX_ENABLE))
			fw_dbgf( D_TH_CK, VT_CYAN "d? Donor->Aro0 Delay 측정값(Branch별) A_ID 0xAB5C, [%d] OpticDistance_iRO[%d]\n"VT_END,  Inx, OpticDistance_iRO[Inx]);
    }

    if (DebugCheckFunc(DEBUG_3TH_AMHS_DELAY, DEBUG_2ND_TX_ENABLE))
   		fw_dbgf( D_TH_CK, VT_GREEN "RemoteOpticDistance[%d]\n"VT_END,  RemoteOpticDistance);
 
	OpticDistance = (DonorOpticDistance + RemoteOpticDistance);		// 왕복 거리 
	
	//광거리 값. GUI 표시 왕복거리 / 2
	switch(SvcPath)
	{
		case iMHS_DELAY_TYPE_LTE21_SEC1:
			g_IRoSts->DelayMeasuredDistace_Lte21[0] = HIBYTE(OpticDistance/2);
			g_IRoSts->DelayMeasuredDistace_Lte21[1] = LOBYTE(OpticDistance/2);
		break;
		case iMHS_DELAY_TYPE_LTE08_SEC1:
			g_IRoSts->DelayMeasuredDistace_Lte08[0] = HIBYTE(OpticDistance/2);
			g_IRoSts->DelayMeasuredDistace_Lte08[1] = LOBYTE(OpticDistance/2);
		break;
		case iMHS_DELAY_TYPE_LTE18_SEC1:
			g_IRoSts->DelayMeasuredDistace_Lte18[0] = HIBYTE(OpticDistance/2);
			g_IRoSts->DelayMeasuredDistace_Lte18[1] = LOBYTE(OpticDistance/2);
		break;
		case iMHS_DELAY_TYPE_LTE26_SEC1:
			g_IRoSts->DelayMeasuredDistace_Lte26[0] = HIBYTE(OpticDistance/2);
			g_IRoSts->DelayMeasuredDistace_Lte26[1] = LOBYTE(OpticDistance/2);
		break;		
	}

	if (DebugCheckFunc(DEBUG_3TH_AMHS_DELAY, DEBUG_2ND_TX_ENABLE))
	{
	   	fw_dbgf( D_TH_CK, VT_GREEN "OpticDistance[%d]\n"VT_END,  OpticDistance);
  	}
	
	OpticDistance /= 2; // 2 : 왕복 거리.


	//Donor + Remote Offset
	for ( Inx = 0; Inx < PATH_TYPE_MAX; Inx++)	//Clear
	{
		DonorDelayOffset[Inx] = 0;
		RemoteDelayOffset[Inx] = 0;
		//2016-05-24		
		DonorDelayOffset_10M[Inx] = 0;
		RemoteDelayOffset_10M[Inx] = 0;
	}	

	for ( Inx = 0; Inx < PATH_TYPE_MAX; Inx++)
	{
		
		DonorDelayOffset[Inx] = DnrSysRfuOffset[Inx] + 
								DnrCas_EiMhs_iMhs_Offset[Inx] + DnrCas_iMhs_iShs_Offset[Inx];

		//RO 0
		RemoteDelayOffset[Inx] = RmtDigAmpOffset[Inx] + RmtCasOffset[CASCADE1][Inx]; 

		if (DebugCheckFunc(DEBUG_3TH_AMHS_DELAY, DEBUG_2ND_TX_ENABLE))
		{
		 	fw_dbgf( D_TH_CK, VT_GREEN  "[%s] DonorDelayOffset[%d] = dnr SysRfuoffset + Cascade\n"VT_END,  	Path_Type_str(Inx), DonorDelayOffset[Inx]);
		 	fw_dbgf( D_TH_CK, VT_CYAN   "[%s] Delay Offset(iMHS) 0xABA5,   DnrSysRfuOffset[%d]\n"VT_END,  	Path_Type_str(Inx), DnrSysRfuOffset[Inx]);
		 	
		 	fw_dbgf( D_TH_CK, VT_CYAN   "[%s] 1  Cascade Delay Offset(iMHS) A_ID 0xABA6, DnrCas_EiMhs_iMhs_Offset[%d]\n"VT_END, Path_Type_str(Inx), DnrCas_EiMhs_iMhs_Offset[Inx]);
		 	fw_dbgf( D_TH_CK, VT_CYAN   "[%s] 1' Cascade Delay Offset(iMHS) A_ID 0xABA6, DnrCas_iMhs_iShs_Offset[%d]\n"VT_END, 	Path_Type_str(Inx), DnrCas_iMhs_iShs_Offset[Inx]);
		 	
		 	fw_dbgf( D_TH_CK, VT_GREEN  "[%s] RemoteDelayOffset RO0 [%d] = dig+Amp+Rmt Cascade\n"VT_END,  Path_Type_str(Inx), RemoteDelayOffset[Inx]);
		 	fw_dbgf( D_TH_CK, VT_YELLOW "[%s] RmtDigAmpOffset[%d] = dig+Amp\n" VT_END,  Path_Type_str(Inx), RmtDigAmpOffset[Inx]);
 		 	fw_dbgf( D_TH_CK, VT_CYAN   "[%s] 11 Cascade Delay Offset(iRO)  A_ID 0xABA7, RmtCasOffset[%d]\n"VT_END,  Path_Type_str(Inx), RmtCasOffset[CASCADE1][Inx]);
	 	}

		//LTE2.6 10M
		if (SvcPath == iMHS_DELAY_TYPE_LTE26_SEC1)
		{
			DonorDelayOffset_10M[Inx] = DnrSysRfuOffset_10M[Inx] + 
										DnrCas_EiMhs_iMhs_Offset_10M[Inx] + DnrCas_iMhs_iShs_Offset_10M[Inx]; 
			//RO 0
			RemoteDelayOffset_10M[Inx] = RmtDigAmpOffset_10M[Inx] + RmtCasOffset_10M[CASCADE1][Inx]; 

			if (DebugCheckFunc(DEBUG_3TH_AMHS_DELAY, DEBUG_2ND_TX_ENABLE))
			{
			 	fw_dbgf( D_TH_CK, VT_GREEN  "[%s] DonorDelayOffset_10M[%d] = dnr SysRfuoffset + Cascade\n"VT_END,  	Path_Type_str(Inx), DonorDelayOffset_10M[Inx]);
			 	fw_dbgf( D_TH_CK, VT_CYAN   "[%s] Delay Offset(iMHS) 0xABA5,   DnrSysRfuOffset_10M[%d]\n"VT_END,  	Path_Type_str(Inx), DnrSysRfuOffset_10M[Inx]);
			 	
			 	fw_dbgf( D_TH_CK, VT_CYAN   "[%s] 1  Cascade Delay Offset(iMHS) A_ID 0xABA6, DnrCas_EiMhs_iMhs_Offset_10M[%d]\n"VT_END, Path_Type_str(Inx), DnrCas_EiMhs_iMhs_Offset_10M[Inx]);
			 	fw_dbgf( D_TH_CK, VT_CYAN   "[%s] 1' Cascade Delay Offset(iMHS) A_ID 0xABA6, DnrCas_iMhs_iShs_Offse_10M[%d]\n"VT_END, 	Path_Type_str(Inx), DnrCas_iMhs_iShs_Offset_10M[Inx]);
			 	
			 	fw_dbgf( D_TH_CK, VT_GREEN  "[%s] RemoteDelayOffset_10M RO0 [%d] = dig+Amp+Rmt Cascade\n"VT_END,  Path_Type_str(Inx), RemoteDelayOffset_10M[Inx]);
			 	fw_dbgf( D_TH_CK, VT_YELLOW "[%s] RmtDigAmpOffset_10M[%d] = dig+Amp\n" VT_END,  Path_Type_str(Inx), RmtDigAmpOffset_10M[Inx]);
	 		 	fw_dbgf( D_TH_CK, VT_CYAN   "[%s] 11 Cascade Delay Offset(iRO)  A_ID 0xABA7, RmtCasOffset_10M[%d]\n"VT_END,  Path_Type_str(Inx), RmtCasOffset_10M[CASCADE1][Inx]);
			 }
		}
		//
	}
 
	//RO 1~
#if 1
	for ( RoInx = 1; RoInx < TotalRoCnt; RoInx++)		//
	{
		for ( Inx = 0; Inx < PATH_TYPE_MAX; Inx++)	//Clear
		{
			RemoteDelayOffset[Inx] += RmtCasOffset[RoInx][Inx]; 

		 	if (DebugCheckFunc(DEBUG_3TH_AMHS_DELAY, DEBUG_2ND_TX_ENABLE))
		 	{
		 		fw_dbgf( D_TH_CK, VT_GREEN  "CasCadeRo[%d] Inx[%s] RemoteDelayOffset cascade Sum [%d]\n"VT_END,  RoInx, Path_Type_str(Inx), RemoteDelayOffset[Inx]);
			 	fw_dbgf( D_TH_CK, VT_CYAN   "CasCadeRo[%d] Inx[%s] 11 Cascade Delay Offset(iRO)  A_ID 0xABA7, RmtCasOffset[%d]\n"VT_END, RoInx, Path_Type_str(Inx), RmtCasOffset[RoInx][Inx]);
	 		}

			//LTE2.6	10M
			if (SvcPath == iMHS_DELAY_TYPE_LTE26_SEC1)
			{
				RemoteDelayOffset_10M[Inx] += RmtCasOffset_10M[RoInx][Inx]; 

			 	if (DebugCheckFunc(DEBUG_3TH_AMHS_DELAY, DEBUG_2ND_TX_ENABLE))
			 	{
			 		fw_dbgf( D_TH_CK, VT_GREEN  "CasCadeRo[%d] Inx[%s] RemoteDelayOffset_10M cascade Sum [%d]\n"VT_END,  RoInx, Path_Type_str(Inx), RemoteDelayOffset_10M[Inx]);
			 		fw_dbgf( D_TH_CK, VT_CYAN   "CasCadeRo[%d] Inx[%s] 11 Cascade Delay Offset(iRO)  A_ID 0xABA7, RmtCasOffset_10M[%d]\n"VT_END, RoInx, Path_Type_str(Inx), RmtCasOffset_10M[RoInx][Inx]);
		 		}
			}	 		
			//
		}	
    }	
#endif /* NEVER */
	
	for ( Inx = 0; Inx < PATH_TYPE_MAX; Inx++)
	{
		TotalOffsetDelayVal[Inx] = DonorDelayOffset[Inx] + RemoteDelayOffset[Inx];
		TotalDelayVal[Inx] = OpticDistance + TotalOffsetDelayVal[Inx];
		//TotalDelayVal[Inx] = OpticDistance + DonorDelayOffset[Inx] + RemoteDelayOffset[Inx];

		if (DebugCheckFunc(DEBUG_3TH_AMHS_DELAY, DEBUG_2ND_TX_ENABLE))
		{
			fw_dbgf( D_TH_CK, VT_GREEN "Inx[%s] TotalDelayVal, System Delay[%d]\n"VT_END,  Path_Type_str(Inx), TotalDelayVal[Inx]);
			fw_dbgf( D_TH_CK, VT_GREEN "Inx[%s] TotalOffsetDelayVal [%d]\n"VT_END,  Path_Type_str(Inx), TotalOffsetDelayVal[Inx]);
		}

#ifdef NEVER
		TotalOffsetDelayVal[Inx] -= RmtOffset[Inx];		//QRO 보내는 Data

		if (DebugCheckFunc(DEBUG_3TH_AMHS_DELAY, DEBUG_2ND_TX_ENABLE))
		{
			fw_dbgf( D_TH_CK, VT_BLUE "Inx[%s] QRO TotalOffsetDelayVal [%d]\n"VT_END,  Path_Type_str(Inx), TotalOffsetDelayVal[Inx]);
		}
#endif /* NEVER */

		//2016-05-24, 10M
		if (SvcPath == iMHS_DELAY_TYPE_LTE26_SEC1)
		{
			TotalOffsetDelayVal_10M[Inx] = DonorDelayOffset_10M[Inx] + RemoteDelayOffset_10M[Inx];
			TotalDelayVal_10M[Inx] = OpticDistance + TotalOffsetDelayVal_10M[Inx];

			if (DebugCheckFunc(DEBUG_3TH_AMHS_DELAY, DEBUG_2ND_TX_ENABLE))
			{
				fw_dbgf( D_TH_CK, VT_GREEN "Inx[%s] TotalDelayVal_10M, System Delay[%d]\n"VT_END,  Path_Type_str(Inx), TotalDelayVal_10M[Inx]);
				fw_dbgf( D_TH_CK, VT_GREEN "Inx[%s] TotalOffsetDelayVal_10M [%d]\n"VT_END,  Path_Type_str(Inx), TotalOffsetDelayVal_10M[Inx]);
			}
#ifdef NEVER

			TotalOffsetDelayVal_10M[Inx] -= RmtOffset_10M[Inx];		//QRO 보내는 Data

			if (DebugCheckFunc(DEBUG_3TH_AMHS_DELAY, DEBUG_2ND_TX_ENABLE))
			{
				fw_dbgf( D_TH_CK, VT_BLUE "Inx[%s] QRO TotalOffsetDelayVal_10M [%d]\n"VT_END,  Path_Type_str(Inx), TotalOffsetDelayVal_10M[Inx]);
			}
#endif /* NEVER */
		}		
		//
	
	}





#if 1

	//FPGA Delay Set
	{
		INT32U FwdrDelay = 0;
		INT32U RvsrDelay = 0;
		//2016-05-24,10M
		INT32U FwdrDelay_10M = 0;
		INT32U RvsrDelay_10M = 0;

#ifdef NEVER		
		INT32U RealDelay = 0;


		INT32U DelaySet = 0;
		INT32U DelayOffset = 0;

		INT32U sDelay = 0;
		INT32U DelayVal = 0;
		INT32U RoLinkDelay = 0;
#endif /* NEVER */

		for ( Inx = 0; Inx < SISO_TYPE_MAX; Inx++)
		{
			//FWD
			if(RmtDelayOffsetSts.GuiDelaySet > TotalDelayVal[(PATH_TYPE_FWD0 + Inx)]) 	FwdrDelay = (RmtDelayOffsetSts.GuiDelaySet - TotalDelayVal[(PATH_TYPE_FWD0 + Inx)]) ;	
			else																		FwdrDelay = 0;

			//RVS
			if(RmtDelayOffsetSts.GuiDelaySet > TotalDelayVal[(PATH_TYPE_RVS0 + Inx)]) 	RvsrDelay = (RmtDelayOffsetSts.GuiDelaySet - TotalDelayVal[(PATH_TYPE_RVS0 + Inx)]) ;	
			else																		RvsrDelay = 0;

			//2016-05-24	10M
			if (SvcPath == iMHS_DELAY_TYPE_LTE26_SEC1)
			{
				//FWD
				if(RmtDelayOffsetSts.GuiDelaySet > TotalDelayVal_10M[(PATH_TYPE_FWD0 + Inx)]) 	FwdrDelay_10M = (RmtDelayOffsetSts.GuiDelaySet - TotalDelayVal_10M[(PATH_TYPE_FWD0 + Inx)]) ;	
				else																			FwdrDelay_10M = 0;

				//RVS
				if(RmtDelayOffsetSts.GuiDelaySet > TotalDelayVal_10M[(PATH_TYPE_RVS0 + Inx)]) 	RvsrDelay_10M = (RmtDelayOffsetSts.GuiDelaySet - TotalDelayVal_10M[(PATH_TYPE_RVS0 + Inx)]) ;	
				else																			RvsrDelay_10M = 0;
			}		
//			AutoDelayCtrlFunc(RmtDelayOffsetSts.DelaySet, OpticDistance, FwdrDelay, TotalDelayVal[(PATH_TYPE_FWD0 + Inx)], FwdrDelay_10M, TotalDelayVal_10M[(PATH_TYPE_FWD0 + Inx)],
//											 							 RvsrDelay, TotalDelayVal[(PATH_TYPE_RVS0 + Inx)], RvsrDelay_10M, TotalDelayVal_10M[(PATH_TYPE_RVS0 + Inx)], SvcPath, Inx);

#if 1
			AutoDelayCtrlFunc(Inx, SvcPath, RmtDelayOffsetSts.GuiDelaySet, OpticDistance,
						FwdrDelay, RvsrDelay, FwdrDelay_10M, RvsrDelay_10M, 
						TotalDelayVal[(PATH_TYPE_FWD0 + Inx)],	TotalDelayVal[(PATH_TYPE_RVS0 + Inx)], TotalDelayVal_10M[(PATH_TYPE_FWD0 + Inx)], TotalDelayVal_10M[(PATH_TYPE_RVS0 + Inx)]);
#endif /* NEVER */



			//
		}
    }
#endif /* NEVER */

	if (DebugCheckFunc(DEBUG_3TH_AMHS_DELAY, DEBUG_2ND_TX_ENABLE))
	{
		fw_dbgf( D_TH_CK, VT_MAGENTA "END\n"VT_END);
		fw_dbgf( D_TH_CK, "\n");
	}

}		
#endif /* NEVER */



#define DELAY_600USEC	60000	//0.01 Step
#define DLEAY_COMP_VAL	50		//0.5uSec		//2016-05-24

void FpgaDelayFlagSetFunc(int SvcPath, INT8U DtuType)
{
	switch(SvcPath)
	{
		case iMHS_DELAY_TYPE_LTE21_SEC1:
			if (DtuType == DTU_SISO)
			{
				g_OduCtrl[DTU_SISO].Flag.FwdFPGADelaySet_Lte21_S = SET;
				g_OduCtrl[DTU_SISO].Flag.RvsFPGADelaySet_Lte21_S = SET;
			}
			else	//DTU_MIMO
			{
				g_OduCtrl[DTU_MIMO].Flag.FwdFPGADelaySet_Lte21_M = SET;
				g_OduCtrl[DTU_MIMO].Flag.RvsFPGADelaySet_Lte21_M = SET;
			}
		break;
		case iMHS_DELAY_TYPE_LTE08_SEC1:
			if (DtuType == DTU_SISO)
			{
				g_OduCtrl[DTU_SISO].Flag.FwdFPGADelaySet_Lte08_S = SET;
				g_OduCtrl[DTU_SISO].Flag.RvsFPGADelaySet_Lte08_S = SET;
			}
			else	//DTU_MIMO
			{
				g_OduCtrl[DTU_MIMO].Flag.FwdFPGADelaySet_Lte08_M = SET;
				g_OduCtrl[DTU_MIMO].Flag.RvsFPGADelaySet_Lte08_M = SET;
			}
		break;
		case iMHS_DELAY_TYPE_LTE18_SEC1:
			if (DtuType == DTU_SISO)
			{
				g_OduCtrl[DTU_SISO].Flag.FwdFPGADelaySet_Lte18_S = SET;
				g_OduCtrl[DTU_SISO].Flag.RvsFPGADelaySet_Lte18_S = SET;
			}
			else	//DTU_MIMO
			{
				g_OduCtrl[DTU_MIMO].Flag.FwdFPGADelaySet_Lte18_M = SET;
				g_OduCtrl[DTU_MIMO].Flag.RvsFPGADelaySet_Lte18_M = SET;
			}
		break;
		case iMHS_DELAY_TYPE_LTE26_SEC1:
			if (DtuType == DTU_SISO)
			{
				g_OduCtrl[DTU_SISO].Flag.FwdFPGADelaySet_Lte26_20M_S = SET;
				g_OduCtrl[DTU_SISO].Flag.RvsFPGADelaySet_Lte26_20M_S = SET;
				g_OduCtrl[DTU_SISO].Flag.FwdFPGADelaySet_Lte26_10M_S = SET;
				g_OduCtrl[DTU_SISO].Flag.RvsFPGADelaySet_Lte26_10M_S = SET;
			}
			else	//DTU_MIMO
			{
				g_OduCtrl[DTU_MIMO].Flag.FwdFPGADelaySet_Lte26_20M_M = SET;
				g_OduCtrl[DTU_MIMO].Flag.RvsFPGADelaySet_Lte26_20M_M = SET;
				g_OduCtrl[DTU_MIMO].Flag.FwdFPGADelaySet_Lte26_10M_M = SET;
				g_OduCtrl[DTU_MIMO].Flag.RvsFPGADelaySet_Lte26_10M_M = SET;
			}
		break;
	}
}



INT8U AutoDelayCtrlFunc(int SisoInx, int SvcPath, INT32U DelaySet, INT32U OpticDistance,
						INT32U FwdOduCtrlVal,       INT32U RvsOduCtrlVal,   	INT32U FwdOduCtrlVal_10M,  	 	INT32U RvsOduCtrlVal_10M, 
						INT32U FwdTotalDelayVal,	INT32U RvsTotalDelayVal, 	INT32U FwdTotalDelayVal_10M, 	INT32U RvsTotalDelayVal_10M)
{
//Fpga Ctrl
	INT8U i = 0;
	INT8U WaitCnt = 0;
	INT8U Ret = FALSE;
	INT32U MeasureVal = 0;
	INT32U FwdDelayGap = 0;
	INT32U RvsDelayGap = 0;
	//2016-05-24
	INT32S FwdSisoGap = 0;
	INT32S RvsSisoGap = 0;
	INT32S FwdSisoGap_10M = 0;
	INT32S RvsSisoGap_10M = 0;

	INT32S FwdMimoGap = 0;
	INT32S RvsMimoGap = 0;
	INT32S FwdMimoGap_10M = 0;
	INT32S RvsMimoGap_10M = 0;

	INT8U  MimoChkOkFlag = FALSE;
	INT8U  FpgaSisoCtrlOkChk = FALSE;
	INT8U  FpgaMimoCtrlOkChk = FALSE;

	INT8U *FwdFPGADelaySts_S = NULL; 	
	INT8U *RvsFPGADelaySts_S = NULL; 	
	INT8U *FwdFPGADelaySts_10M_S = NULL; 
	INT8U *RvsFPGADelaySts_10M_S = NULL; 
	
	INT8U *FwdFPGADelaySts_M = NULL; 	
	INT8U *RvsFPGADelaySts_M = NULL; 	
	INT8U *FwdFPGADelaySts_10M_M = NULL; 
	INT8U *RvsFPGADelaySts_10M_M = NULL; 
	//DTU Ctrl
	INT8U *FwdFPGADelaySet_S = NULL; 	
	INT8U *RvsFPGADelaySet_S = NULL; 	
	INT8U *FwdFPGADelaySet_10M_S = NULL; 
	INT8U *RvsFPGADelaySet_10M_S = NULL; 	
	
	INT8U *FwdFPGADelaySet_M = NULL; 	
	INT8U *RvsFPGADelaySet_M = NULL; 	
	INT8U *FwdFPGADelaySet_10M_M = NULL; 
	INT8U *RvsFPGADelaySet_10M_M = NULL; 	

	INT8U *DelayMeasuredValue = NULL; 	
	INT16U EepRomAddr = 0;
	INT8U AlmChkPath = 0;

	switch(SvcPath)
	{
		case iMHS_DELAY_TYPE_LTE21_SEC1:
			if (SisoInx == SISO_TYPE)
			{
				FwdFPGADelaySts_S = g_IRoSts->FwdFPGADelaySet_Lte21_S;
				RvsFPGADelaySts_S = g_IRoSts->RvsFPGADelaySet_Lte21_S; 	
				FwdFPGADelaySts_10M_S = NULL; 
				RvsFPGADelaySts_10M_S = NULL; 
				
				FwdFPGADelaySet_S = g_OduCtrl[DTU_SISO].FwdFPGADelaySet_Lte21_S; 	
				RvsFPGADelaySet_S = g_OduCtrl[DTU_SISO].RvsFPGADelaySet_Lte21_S; 	
				FwdFPGADelaySet_10M_S = NULL; 
				RvsFPGADelaySet_10M_S = NULL; 	

				AlmChkPath = _Lte21_S_Delay;
			}
			else	//Mimo
			{
				FwdFPGADelaySts_M = g_IRoSts->FwdFPGADelaySet_Lte21_M;
				RvsFPGADelaySts_M = g_IRoSts->RvsFPGADelaySet_Lte21_M; 	
				FwdFPGADelaySts_10M_M = NULL; 
				RvsFPGADelaySts_10M_M = NULL; 
				
				FwdFPGADelaySet_M = g_OduCtrl[DTU_MIMO].FwdFPGADelaySet_Lte21_M; 	
				RvsFPGADelaySet_M = g_OduCtrl[DTU_MIMO].RvsFPGADelaySet_Lte21_M; 	
				FwdFPGADelaySet_10M_M = NULL; 
				RvsFPGADelaySet_10M_M = NULL; 	

				AlmChkPath = _Lte21_M_Delay;
			}
			DelayMeasuredValue = g_IRoSts->DelayMeasuredValue_Lte21; 	
			EepRomAddr = Bp_DelayMeasuredValue_Lte21;
		break;
		case iMHS_DELAY_TYPE_LTE08_SEC1:
			if (SisoInx == SISO_TYPE)
			{
				FwdFPGADelaySts_S = g_IRoSts->FwdFPGADelaySet_Lte08_S;
				RvsFPGADelaySts_S = g_IRoSts->RvsFPGADelaySet_Lte08_S; 	
				FwdFPGADelaySts_10M_S = NULL; 
				RvsFPGADelaySts_10M_S = NULL; 
					
				FwdFPGADelaySet_S = g_OduCtrl[DTU_SISO].FwdFPGADelaySet_Lte08_S; 	
				RvsFPGADelaySet_S = g_OduCtrl[DTU_SISO].RvsFPGADelaySet_Lte08_S; 	
				FwdFPGADelaySet_10M_S = NULL; 
				RvsFPGADelaySet_10M_S = NULL; 	

				AlmChkPath = _Lte08_S_Delay;
			}
			else	//Mimo
			{
				FwdFPGADelaySts_M = g_IRoSts->FwdFPGADelaySet_Lte08_M;
				RvsFPGADelaySts_M = g_IRoSts->RvsFPGADelaySet_Lte08_M; 	
				FwdFPGADelaySts_10M_M = NULL; 
				RvsFPGADelaySts_10M_M = NULL; 
				
				FwdFPGADelaySet_M = g_OduCtrl[DTU_MIMO].FwdFPGADelaySet_Lte08_M; 	
				RvsFPGADelaySet_M = g_OduCtrl[DTU_MIMO].RvsFPGADelaySet_Lte08_M; 	
				FwdFPGADelaySet_10M_M = NULL; 
				RvsFPGADelaySet_10M_M = NULL; 	

				AlmChkPath = _Lte08_M_Delay;
			}		
			DelayMeasuredValue = g_IRoSts->DelayMeasuredValue_Lte08; 	
			EepRomAddr = Bp_DelayMeasuredValue_Lte08;		
		break;
		case iMHS_DELAY_TYPE_LTE18_SEC1:
			if (SisoInx == SISO_TYPE)
			{
				FwdFPGADelaySts_S = g_IRoSts->FwdFPGADelaySet_Lte18_S;
				RvsFPGADelaySts_S = g_IRoSts->RvsFPGADelaySet_Lte18_S; 	
				FwdFPGADelaySts_10M_S = NULL; 
				RvsFPGADelaySts_10M_S = NULL; 
				
				FwdFPGADelaySet_S = g_OduCtrl[DTU_SISO].FwdFPGADelaySet_Lte18_S; 	
				RvsFPGADelaySet_S = g_OduCtrl[DTU_SISO].RvsFPGADelaySet_Lte18_S; 	
				FwdFPGADelaySet_10M_S = NULL; 
				RvsFPGADelaySet_10M_S = NULL; 	

				AlmChkPath = _Lte18_S_Delay;
			}
			else	//Mimo
			{
				FwdFPGADelaySts_M = g_IRoSts->FwdFPGADelaySet_Lte18_M;
				RvsFPGADelaySts_M = g_IRoSts->RvsFPGADelaySet_Lte18_M; 	
				FwdFPGADelaySts_10M_M = NULL; 
				RvsFPGADelaySts_10M_M = NULL; 
				
				FwdFPGADelaySet_M = g_OduCtrl[DTU_MIMO].FwdFPGADelaySet_Lte18_M; 	
				RvsFPGADelaySet_M = g_OduCtrl[DTU_MIMO].RvsFPGADelaySet_Lte18_M; 	
				FwdFPGADelaySet_10M_M = NULL; 
				RvsFPGADelaySet_10M_M = NULL; 	

				AlmChkPath = _Lte18_M_Delay;
			}			

			DelayMeasuredValue = g_IRoSts->DelayMeasuredValue_Lte18; 	
			EepRomAddr = Bp_DelayMeasuredValue_Lte18;			
		break;
		case iMHS_DELAY_TYPE_LTE26_SEC1:
			if (SisoInx == SISO_TYPE)
			{
				FwdFPGADelaySts_S = g_IRoSts->FwdFPGADelaySet_Lte26_20M_S;
				RvsFPGADelaySts_S = g_IRoSts->RvsFPGADelaySet_Lte26_20M_S; 	
				FwdFPGADelaySts_10M_S = g_IRoSts->FwdFPGADelaySet_Lte26_10M_S;
				RvsFPGADelaySts_10M_S = g_IRoSts->RvsFPGADelaySet_Lte26_10M_S; 
				
				FwdFPGADelaySet_S = g_OduCtrl[DTU_SISO].FwdFPGADelaySet_Lte26_20M_S; 	
				RvsFPGADelaySet_S = g_OduCtrl[DTU_SISO].RvsFPGADelaySet_Lte26_20M_S; 	
				FwdFPGADelaySet_10M_S = g_OduCtrl[DTU_SISO].FwdFPGADelaySet_Lte26_10M_S; 
				RvsFPGADelaySet_10M_S = g_OduCtrl[DTU_SISO].RvsFPGADelaySet_Lte26_10M_S; 	

				AlmChkPath = _Lte26_S_Delay;
			}
			else	//Mimo
			{
				FwdFPGADelaySts_M = g_IRoSts->FwdFPGADelaySet_Lte26_20M_M;
				RvsFPGADelaySts_M = g_IRoSts->RvsFPGADelaySet_Lte26_20M_M; 	
				FwdFPGADelaySts_10M_M = g_IRoSts->FwdFPGADelaySet_Lte26_10M_M;
				RvsFPGADelaySts_10M_M = g_IRoSts->RvsFPGADelaySet_Lte26_10M_M;
				
				FwdFPGADelaySet_M = g_OduCtrl[DTU_MIMO].FwdFPGADelaySet_Lte26_20M_M; 	
				RvsFPGADelaySet_M = g_OduCtrl[DTU_MIMO].RvsFPGADelaySet_Lte26_20M_M; 	
				FwdFPGADelaySet_10M_M = g_OduCtrl[DTU_MIMO].FwdFPGADelaySet_Lte26_10M_M; 
				RvsFPGADelaySet_10M_M = g_OduCtrl[DTU_MIMO].RvsFPGADelaySet_Lte26_10M_M; 	

				AlmChkPath = _Lte21_M_Delay;
			}	

			DelayMeasuredValue = g_IRoSts->DelayMeasuredValue_Lte26; 	
			EepRomAddr = Bp_DelayMeasuredValue_Lte26;			
		break;

		default:
			return FALSE;
		break;
	}

	
	if (OpticDistance <= 12000) 		//120uSec
	{
		if (SisoInx == SISO_TYPE)
		{
			FwdSisoGap = abs((WORD(FwdFPGADelaySts_S[0], FwdFPGADelaySts_S[1]) - FwdOduCtrlVal));
			RvsSisoGap = abs((WORD(RvsFPGADelaySts_S[0], RvsFPGADelaySts_S[1]) - RvsOduCtrlVal));

			if (SvcPath == iMHS_DELAY_TYPE_LTE26_SEC1)
			{
				if ((FwdFPGADelaySts_10M_S != NULL) && (RvsFPGADelaySts_10M_S != NULL))
				{
					FwdSisoGap_10M = abs((WORD(FwdFPGADelaySts_10M_S[0], FwdFPGADelaySts_10M_S[1]) - FwdOduCtrlVal_10M));
					RvsSisoGap_10M = abs((WORD(RvsFPGADelaySts_10M_S[0], RvsFPGADelaySts_10M_S[1]) - RvsOduCtrlVal_10M));
				}
			}
			else
			{
				FwdSisoGap_10M = 0;
				RvsSisoGap_10M = 0;
			}
		}
		
		if (GetiRoRcuType() == __MiBOS_IRO_MIMO)
		{
			if (SisoInx == MIMO_TYPE)
			{		
				FwdMimoGap = abs((WORD(FwdFPGADelaySts_M[0], FwdFPGADelaySts_M[1]) - FwdOduCtrlVal));
				RvsMimoGap = abs((WORD(RvsFPGADelaySts_M[0], RvsFPGADelaySts_M[1]) - RvsOduCtrlVal));

				if (SvcPath == iMHS_DELAY_TYPE_LTE26_SEC1)
				{
					FwdMimoGap_10M = abs((WORD(FwdFPGADelaySts_10M_M[0], FwdFPGADelaySts_10M_M[1]) - FwdOduCtrlVal_10M));
					RvsMimoGap_10M = abs((WORD(RvsFPGADelaySts_10M_M[0], RvsFPGADelaySts_10M_M[1]) - RvsOduCtrlVal_10M));
				}
				else
				{
					FwdMimoGap_10M = 0;
					RvsMimoGap_10M = 0;
				}
			}
		}
		else
		{
			FwdMimoGap = 0;
			RvsMimoGap = 0;	
		}

		if (DebugCheckFunc(DEBUG_3TH_AMHS_DELAY, DEBUG_2ND_TX_ENABLE))
		{
			fw_dbgf( D_TH_CK, VT_BLUE "[%s] AlmChkPath[%d] DelaySet_Path[0x%x], Gap[%d,%d,%d,%d,%d,%d,%d,%d] , SisoInx[%d]\n" VT_END, 
										Delay_Node_Path_str(SvcPath), AlmChkPath, BitRead(g_SysSts->DelaySts.DelaySet_Path, AlmChkPath),
										FwdSisoGap, RvsSisoGap, FwdMimoGap, RvsMimoGap, FwdSisoGap_10M, RvsSisoGap_10M, FwdMimoGap_10M, RvsMimoGap_10M, SisoInx);
		}

		if ( BitRead(g_SysSts->DelaySts.DelaySet_Path, AlmChkPath) || 
			 (FwdSisoGap > DLEAY_COMP_VAL) 	   || (RvsSisoGap > DLEAY_COMP_VAL) 	|| 
			 (FwdMimoGap > DLEAY_COMP_VAL) 	   || (RvsMimoGap > DLEAY_COMP_VAL) 	||
			 (FwdSisoGap_10M > DLEAY_COMP_VAL) || (RvsSisoGap_10M > DLEAY_COMP_VAL) || 
			 (FwdMimoGap_10M > DLEAY_COMP_VAL) || (RvsMimoGap_10M > DLEAY_COMP_VAL) )
		{
			//DTU Ctrl
			if (SisoInx == SISO_TYPE)
			{
				//Siso
				FwdFPGADelaySet_S[0] = FwdOduCtrlVal >> 8;			//0.01Step
				FwdFPGADelaySet_S[1] = FwdOduCtrlVal;				//0.01Step

				RvsFPGADelaySet_S[0] = RvsOduCtrlVal >> 8;			//0.01Step
				RvsFPGADelaySet_S[1] = RvsOduCtrlVal;				//0.01Step

				if (SvcPath == iMHS_DELAY_TYPE_LTE26_SEC1)
				{
					FwdFPGADelaySet_10M_S[0] = FwdOduCtrlVal_10M >> 8;			//0.01Step
					FwdFPGADelaySet_10M_S[1] = FwdOduCtrlVal_10M;				//0.01Step

					RvsFPGADelaySet_10M_S[0] = RvsOduCtrlVal_10M >> 8;			//0.01Step
					RvsFPGADelaySet_10M_S[1] = RvsOduCtrlVal_10M;				//0.01Step
				}

				FpgaDelayFlagSetFunc(SvcPath, DTU_SISO);			//FPGA Delay Set Flag
			}

			if (SisoInx == MIMO_TYPE)
			{
				//Mimo
				if (GetiRoRcuType() == __MiBOS_IRO_MIMO)
				{
					FwdFPGADelaySet_M[0] = FwdOduCtrlVal >> 8;		//0.01Step
					FwdFPGADelaySet_M[1] = FwdOduCtrlVal;			//0.01Step

					RvsFPGADelaySet_M[0] = RvsOduCtrlVal >> 8;		//0.01Step
					RvsFPGADelaySet_M[1] = RvsOduCtrlVal;			//0.01Step

					if (SvcPath == iMHS_DELAY_TYPE_LTE26_SEC1)
					{
						FwdFPGADelaySet_10M_M[0] = FwdOduCtrlVal_10M >> 8;			//0.01Step
						FwdFPGADelaySet_10M_M[1] = FwdOduCtrlVal_10M;				//0.01Step

						RvsFPGADelaySet_10M_M[0] = RvsOduCtrlVal_10M >> 8;			//0.01Step
						RvsFPGADelaySet_10M_M[1] = RvsOduCtrlVal_10M;				//0.01Step
					}

					FpgaDelayFlagSetFunc(SvcPath, DTU_MIMO);		//FPGA Delay Set Flag
				}
			}

			if (BitRead(g_SysSts->DelaySts.DelaySet_Path, AlmChkPath)) BitRst(g_SysSts->DelaySts.DelaySet_Path, AlmChkPath);
#ifdef NEVER

			if (DebugCheckFunc(DEBUG_3TH_AMHS_DELAY, DEBUG_2ND_TX_ENABLE))
			{
				fw_dbgf( D_TH_CK, VT_BLUE"LTE2.1 S FwdFPGADelaySet_Lte21_S[%d], Rvs0FPGADelaySet_Lte21_S[%d]\n"VT_END,  
					WORD(g_IRoSts->FwdFPGADelaySet_Lte21_S[0],  g_IRoSts->FwdFPGADelaySet_Lte21_S[1]), 
					WORD(g_IRoSts->RvsFPGADelaySet_Lte21_S[0],  g_IRoSts->RvsFPGADelaySet_Lte21_S[1]));
				fw_dbgf( D_TH_CK, VT_BLUE"LTE2.1 S FwdOduCtrlVal[%d], RvsOduCtrlVal[%d]\n"VT_END,  FwdOduCtrlVal, RvsOduCtrlVal);
			}
			//
#endif /* NEVER */

			WaitCnt = 0; 				//clear
			MimoChkOkFlag = FALSE;		//clear

			while(1)					//Rsps Wait
			{
				if (SisoInx == SISO_TYPE)
				{
					if (SvcPath == iMHS_DELAY_TYPE_LTE26_SEC1)
					{
						if ((memcmp((char *)&FwdFPGADelaySts_S[0], 		(char *)&FwdFPGADelaySet_S[0], 2) == 0) 	&&
						    (memcmp((char *)&RvsFPGADelaySts_S[0], 		(char *)&RvsFPGADelaySet_S[0], 2) == 0) 	&&
							(memcmp((char *)&FwdFPGADelaySts_10M_S[0], 	(char *)&FwdFPGADelaySet_10M_S[0], 2) == 0) &&
						    (memcmp((char *)&RvsFPGADelaySts_10M_S[0], 	(char *)&RvsFPGADelaySet_10M_S[0], 2) == 0) )
						{
							 FpgaSisoCtrlOkChk = TRUE;
						}
						else FpgaSisoCtrlOkChk = FALSE;
					}
					else
					{
						if ((memcmp((char *)&FwdFPGADelaySts_S[0], (char *)&FwdFPGADelaySet_S[0], 2) == 0) &&
						    (memcmp((char *)&RvsFPGADelaySts_S[0], (char *)&RvsFPGADelaySet_S[0], 2) == 0) )
						{
							 FpgaSisoCtrlOkChk = TRUE;
						}
						else FpgaSisoCtrlOkChk = FALSE;
					}
				}
				
				if (SisoInx == MIMO_TYPE)
				{
					if (GetiRoRcuType() == __MiBOS_IRO_MIMO)
					{
						if (SvcPath == iMHS_DELAY_TYPE_LTE26_SEC1)
						{
							if ((memcmp((char *)&FwdFPGADelaySts_M[0], 		(char *)&FwdFPGADelaySet_M[0], 2) == 0) 	&&
							    (memcmp((char *)&RvsFPGADelaySts_M[0], 		(char *)&RvsFPGADelaySet_M[0], 2) == 0) 	&&
								(memcmp((char *)&FwdFPGADelaySts_10M_M[0], 	(char *)&FwdFPGADelaySet_10M_M[0], 2) == 0) &&
							    (memcmp((char *)&RvsFPGADelaySts_10M_M[0], 	(char *)&RvsFPGADelaySet_10M_M[0], 2) == 0) )
							{
								 FpgaMimoCtrlOkChk = TRUE;
							}
							else FpgaMimoCtrlOkChk = FALSE;
						}
						else
						{
							if ((memcmp((char *)&FwdFPGADelaySts_M[0], (char *)&FwdFPGADelaySet_M[0], 2) == 0) &&
							    (memcmp((char *)&RvsFPGADelaySts_M[0], (char *)&RvsFPGADelaySet_M[0], 2) == 0) )
							{
								 FpgaMimoCtrlOkChk = TRUE;
							}
							else FpgaMimoCtrlOkChk = FALSE;
						}
					}
				}

			
				//설정값 비교 

				if (SisoInx == SISO_TYPE)
				{
					if (FpgaSisoCtrlOkChk == TRUE)
					{
						if (SisoInx == MIMO_TYPE)
						{
							if (GetiRoRcuType() == __MiBOS_IRO_MIMO)
							{
								if (FpgaMimoCtrlOkChk == TRUE) 	MimoChkOkFlag = TRUE;
					    		else							MimoChkOkFlag = FALSE;
							}
							else								MimoChkOkFlag = TRUE;
						}
						else
						{
							MimoChkOkFlag = TRUE;
						}
						
						if (MimoChkOkFlag == TRUE)
						{
							if (SisoInx == SISO_TYPE)
							{
								FwdDelayGap = abs(DelaySet - (FwdOduCtrlVal + FwdTotalDelayVal));
								RvsDelayGap = abs(DelaySet - (RvsOduCtrlVal + RvsTotalDelayVal));

									 if (FwdDelayGap > RvsDelayGap) MeasureVal = (FwdOduCtrlVal + FwdTotalDelayVal);	//Fwd 사용.
								else if (FwdDelayGap < RvsDelayGap) MeasureVal = (RvsOduCtrlVal + RvsTotalDelayVal);	//Rvs 사용.
								else MeasureVal = (FwdOduCtrlVal + FwdTotalDelayVal);	//Fwd 사용.

								if (DebugCheckFunc(DEBUG_3TH_AMHS_DELAY, DEBUG_2ND_TX_ENABLE))
									fw_dbgf( D_TH_CK, VT_GREEN "[%s] FwdDelayGap[%d], RvsDelayGap[%d]\n" VT_END, 
																Delay_Node_Path_str(SvcPath), FwdDelayGap, RvsDelayGap);	
								
								DelayMeasuredValue[0] = HIBYTE(MeasureVal);
								DelayMeasuredValue[1] = LOBYTE(MeasureVal);
								for(i = 0; i < 2; i++)WriteEEprom(EepRomAddr + i, DelayMeasuredValue[i]);

								DelayAlarmCheck(AlmChkPath);
								if (DebugCheckFunc(DEBUG_3TH_AMHS_DELAY, DEBUG_2ND_TX_ENABLE))
									fw_dbgf( D_TH_CK, VT_GREEN "[%s] Alarm Check, DelayMeasuredValue[%d]\n" VT_END, 
																Delay_Node_Path_str(SvcPath), WORD(DelayMeasuredValue[0], DelayMeasuredValue[1]));	

								break;
							}
							else	//Mimo Type
							{
								break;	//Value Same
							}
						}
					}
				}
				else
				{
					if (FpgaMimoCtrlOkChk == TRUE)
					{
						break;
					}
				}
				// 30*100mSec = 3Sec
				if ( (WaitCnt++ > 30) ||
					 ((SisoInx == SISO_TYPE) && (g_IRoSts->IRoAlm.DigtalBDLinkFail == ALARM))	||			//2016-10-18
				     ((SisoInx == MIMO_TYPE) && (g_IRoSts->IRoAlm.DigtalBDLinkFail_M == ALARM)) )
				{
					DelayAlarmCheck(AlmChkPath);	//Dtu Ctrl Fail
					if (DebugCheckFunc(DEBUG_3TH_AMHS_DELAY, DEBUG_2ND_TX_ENABLE))
					{
						fw_dbgf( D_TH_CK, VT_RED "[%s][%d] Delay Time Out Siso/Mimo[%d], Link_S[%d], Link_M[%d]\n" VT_END, 
													Delay_Node_Path_str(SvcPath), AlmChkPath,SisoInx,g_IRoSts->IRoAlm.DigtalBDLinkFail,g_IRoSts->IRoAlm.DigtalBDLinkFail_M);	
					}
					break;
				}
				sys_sleep(100);
			}
		}
		else
		{
			//측정값 계산 Update 추가. 한번이라도 광거리 if (OpticDistance <= 12000)  넘어면 계속 600uSec라 알람 발생.
			//2016-09-07
			if (SisoInx == SISO_TYPE)
			{
				FwdDelayGap = abs(DelaySet - (FwdOduCtrlVal + FwdTotalDelayVal));
				RvsDelayGap = abs(DelaySet - (RvsOduCtrlVal + RvsTotalDelayVal));

					 if (FwdDelayGap > RvsDelayGap) MeasureVal = (FwdOduCtrlVal + FwdTotalDelayVal);	//Fwd 사용.
				else if (FwdDelayGap < RvsDelayGap) MeasureVal = (RvsOduCtrlVal + RvsTotalDelayVal);	//Rvs 사용.
				else MeasureVal = (FwdOduCtrlVal + FwdTotalDelayVal);	//Fwd 사용.

				if (DebugCheckFunc(DEBUG_3TH_AMHS_DELAY, DEBUG_2ND_TX_ENABLE))
					fw_dbgf( D_TH_CK, VT_GREEN "[%s] FwdDelayGap[%d], RvsDelayGap[%d]\n" VT_END, 
												Delay_Node_Path_str(SvcPath), FwdDelayGap, RvsDelayGap);	

				if (WORD(DelayMeasuredValue[0], DelayMeasuredValue[1]) == DELAY_600USEC) 
				{
					DelayMeasuredValue[0] = HIBYTE(MeasureVal);
					DelayMeasuredValue[1] = LOBYTE(MeasureVal);
					for(i = 0; i < 2; i++)WriteEEprom(EepRomAddr + i, DelayMeasuredValue[i]);
				}
				else
				{
					DelayMeasuredValue[0] = HIBYTE(MeasureVal);
					DelayMeasuredValue[1] = LOBYTE(MeasureVal);
	//2015-09-07				for(i = 0; i < 2; i++)WriteEEprom(EepRomAddr + i, DelayMeasuredValue[i]);

				}
				
				if (DebugCheckFunc(DEBUG_3TH_AMHS_DELAY, DEBUG_2ND_TX_ENABLE))
					fw_dbgf( D_TH_CK, VT_MAGENTA "[%s] Alarm Check, DelayMeasuredValue[%d]\n" VT_END, 
												Delay_Node_Path_str(SvcPath), WORD(DelayMeasuredValue[0], DelayMeasuredValue[1]));	

			}
			//

			DelayAlarmCheck(AlmChkPath);
			if (DebugCheckFunc(DEBUG_3TH_AMHS_DELAY, DEBUG_2ND_TX_ENABLE))
				fw_dbgf( D_TH_CK, VT_YELLOW "[%s] Alarm Check, DelayMeasuredValue[%d]\n" VT_END, 
											Delay_Node_Path_str(SvcPath), WORD(DelayMeasuredValue[0], DelayMeasuredValue[1]));	
		}
	}	
	else	//FAIL
	{
		if (WORD(DelayMeasuredValue[0], DelayMeasuredValue[1]) != DELAY_600USEC) 
		{
			DelayMeasuredValue[0] = HIBYTE(DELAY_600USEC);
			DelayMeasuredValue[1] = LOBYTE(DELAY_600USEC);
			for(i = 0; i < 2; i++)WriteEEprom(EepRomAddr + i, DelayMeasuredValue[i]);
		}
		DelayAlarmCheck(AlmChkPath);

		if (DebugCheckFunc(DEBUG_3TH_AMHS_DELAY, DEBUG_2ND_TX_ENABLE))
			fw_dbgf( D_TH_CK, VT_RED "[%s] OpticDistance[%d] Error, DelayMeasuredValue[%d]\n" VT_END,  
										Delay_Node_Path_str(SvcPath), OpticDistance,
										WORD(DelayMeasuredValue[0], DelayMeasuredValue[1]));	
		
	}

	return Ret;
}

void DelayAlarmCheck(INT8U SvcPath)
{
	INT16U DelaySet = 0; 
	INT16U DelayMeasure = 0;

	//2016-12-08	if ( (AmpUseFlagReturnFunc(PAU_WLTE21_S_INX) == _USE) || (AmpUseFlagReturnFunc(PAU_WLTE21_M_INX) == _USE) )
	if ( (g_IRoSts->Lte21SisoUse == _USE) || (AmpUseFlagReturnFunc(PAU_WLTE21_M_INX) == _USE) )
	{
		if ((SvcPath == _Lte21_S_Delay) || (SvcPath == _Lte21_M_Delay))
		{
			DelaySet = ((g_IRoSts->DelaySet_Lte21[0] << 8) + (g_IRoSts->DelaySet_Lte21[1])) * 10;			//0.01 Step
			if (DelaySet == 0) g_IRoSts->IRoAlm.DelayMeasreFail_Lte21_S = NORMAL;
			else 
			{
				DelayMeasure = (g_IRoSts->DelayMeasuredValue_Lte21[0] << 8) + (g_IRoSts->DelayMeasuredValue_Lte21[1]);
					 if ((DelaySet >= (DelayMeasure + 100)) || (DelaySet <= (DelayMeasure - 100))) g_IRoSts->IRoAlm.DelayMeasreFail_Lte21_S = ALARM;
				else if ((DelaySet <= (DelayMeasure + 50))  && (DelaySet >= (DelayMeasure - 50)))  g_IRoSts->IRoAlm.DelayMeasreFail_Lte21_S = NORMAL;	
			}
		}
	}
	else g_IRoSts->IRoAlm.DelayMeasreFail_Lte21_S = NORMAL;

	//2016-12-08	if ( (AmpUseFlagReturnFunc(PAU_2G_LTE08_S_INX) == _USE) || (AmpUseFlagReturnFunc(PAU_LTE08_M_INX) == _USE) )
	if ( (g_IRoSts->Lte08SisoUse == _USE) || (AmpUseFlagReturnFunc(PAU_LTE08_M_INX) == _USE) )
	{
		if ((SvcPath == _Lte08_S_Delay) || (SvcPath == _Lte08_M_Delay))
		{
			DelaySet = ((g_IRoSts->DelaySet_Lte08[0] << 8) + (g_IRoSts->DelaySet_Lte08[1])) * 10;			//0.01 Step
			if (DelaySet == 0) g_IRoSts->IRoAlm.DelayMeasreFail_Lte08_S = NORMAL;
			else 
			{
				DelayMeasure = (g_IRoSts->DelayMeasuredValue_Lte08[0] << 8) + (g_IRoSts->DelayMeasuredValue_Lte08[1]);
					 if ((DelaySet >= (DelayMeasure + 100)) || (DelaySet <= (DelayMeasure - 100))) g_IRoSts->IRoAlm.DelayMeasreFail_Lte08_S = ALARM;
				else if ((DelaySet <= (DelayMeasure + 50))  && (DelaySet >= (DelayMeasure - 50)))  g_IRoSts->IRoAlm.DelayMeasreFail_Lte08_S = NORMAL;	
			}
		}
	}
	else g_IRoSts->IRoAlm.DelayMeasreFail_Lte08_S = NORMAL;

	if ( (AmpUseFlagReturnFunc(PAU_LTE18_S_INX) == _USE) || (AmpUseFlagReturnFunc(PAU_LTE18_M_INX) == _USE) )
	{
		if ((SvcPath == _Lte18_S_Delay) || (SvcPath == _Lte18_M_Delay))
		{
			DelaySet = ((g_IRoSts->DelaySet_Lte18[0] << 8) + (g_IRoSts->DelaySet_Lte18[1])) * 10;			//0.01 Step
			if (DelaySet == 0) g_IRoSts->IRoAlm.DelayMeasreFail_Lte18_S = NORMAL;
			else 
			{
				DelayMeasure = (g_IRoSts->DelayMeasuredValue_Lte18[0] << 8) + (g_IRoSts->DelayMeasuredValue_Lte18[1]);
					 if ((DelaySet >= (DelayMeasure + 100)) || (DelaySet <= (DelayMeasure - 100))) g_IRoSts->IRoAlm.DelayMeasreFail_Lte18_S = ALARM;
				else if ((DelaySet <= (DelayMeasure + 50))  && (DelaySet >= (DelayMeasure - 50)))  g_IRoSts->IRoAlm.DelayMeasreFail_Lte18_S = NORMAL;	
			}
		}
	}
	else g_IRoSts->IRoAlm.DelayMeasreFail_Lte18_S = NORMAL;



	if ( (AmpUseFlagReturnFunc(PAU_LTE26_S_INX) == _USE) || (AmpUseFlagReturnFunc(PAU_LTE26_M_INX) == _USE) )
	{
		if ((SvcPath == _Lte26_S_Delay) || (SvcPath == _Lte26_M_Delay))
		{
			DelaySet = ((g_IRoSts->DelaySet_Lte26[0] << 8) + (g_IRoSts->DelaySet_Lte26[1])) * 10;			//0.01 Step
			if (DelaySet == 0) g_IRoSts->IRoAlm.DelayMeasreFail_Lte26_S = NORMAL;
			else 
			{
				DelayMeasure = (g_IRoSts->DelayMeasuredValue_Lte26[0] << 8) + (g_IRoSts->DelayMeasuredValue_Lte26[1]);
					 if ((DelaySet >= (DelayMeasure + 100)) || (DelaySet <= (DelayMeasure - 100))) g_IRoSts->IRoAlm.DelayMeasreFail_Lte26_S = ALARM;
				else if ((DelaySet <= (DelayMeasure + 50))  && (DelaySet >= (DelayMeasure - 50)))  g_IRoSts->IRoAlm.DelayMeasreFail_Lte26_S = NORMAL;	
			}
		}
	}
	else g_IRoSts->IRoAlm.DelayMeasreFail_Lte26_S = NORMAL;


	if (DebugCheckFunc(DEBUG_3TH_AMHS_DELAY, DEBUG_2ND_TX_ENABLE))
	{
		fw_dbgf( D_TH_CK, VT_RED "DelayMeasuredValue[%d[%d][%d][%d]\n"VT_END, 
				WORD(g_IRoSts->DelayMeasuredValue_Lte21[0],g_IRoSts->DelayMeasuredValue_Lte21[1]),
				WORD(g_IRoSts->DelayMeasuredValue_Lte08[0],g_IRoSts->DelayMeasuredValue_Lte08[1]),
				WORD(g_IRoSts->DelayMeasuredValue_Lte18[0],g_IRoSts->DelayMeasuredValue_Lte18[1]),
				WORD(g_IRoSts->DelayMeasuredValue_Lte26[0],g_IRoSts->DelayMeasuredValue_Lte26[1]));
	}
	
}

void DelayAlarmAmpUnUse(INT8U SvcPath)
{
//2017-01-24		INT16U DelaySet = 0; 
//2017-01-24	INT16U DelayMeasure = 0;

	//2016-12-08	if ( (AmpUseFlagReturnFunc(PAU_WLTE21_S_INX) == _USE) || (AmpUseFlagReturnFunc(PAU_WLTE21_M_INX) == _USE) )
	if ( (g_IRoSts->Lte21SisoUse == _USE) || (AmpUseFlagReturnFunc(PAU_WLTE21_M_INX) == _USE) )
	{
	}
	else g_IRoSts->IRoAlm.DelayMeasreFail_Lte21_S = NORMAL;

	//2016-12-08	if ( (AmpUseFlagReturnFunc(PAU_2G_LTE08_S_INX) == _USE) || (AmpUseFlagReturnFunc(PAU_LTE08_M_INX) == _USE) )
	if ( (g_IRoSts->Lte08SisoUse == _USE) || (AmpUseFlagReturnFunc(PAU_LTE08_M_INX) == _USE) )
	{
	}
	else g_IRoSts->IRoAlm.DelayMeasreFail_Lte08_S = NORMAL;

	if ( (AmpUseFlagReturnFunc(PAU_LTE18_S_INX) == _USE) || (AmpUseFlagReturnFunc(PAU_LTE18_M_INX) == _USE) )
	{
	}
	else g_IRoSts->IRoAlm.DelayMeasreFail_Lte18_S = NORMAL;

	if ( (AmpUseFlagReturnFunc(PAU_LTE26_S_INX) == _USE) || (AmpUseFlagReturnFunc(PAU_LTE26_M_INX) == _USE) )
	{
	}
	else g_IRoSts->IRoAlm.DelayMeasreFail_Lte26_S = NORMAL;
	
}

////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////

#endif /* NEVER */

#if 1

////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////
// OSM ChangeOver
////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////
void OSMChangeOverFunc(void)
{
	if (!TimeOverCheck(TimerOsmChangeOver)) return;

	TimerCancel(TimerOsmChangeOver);

	if (DebugCheckFunc(DEBUG_3TH_OSM_CHANGEOVER, DEBUG_2ND_TX_ENABLE)) 
	{
		fw_dbgf( D_PRO_CK, VT_BLUE "OSM ChangeOver END[%d]\n" VT_END);
	}

	g_IRoSts->OpticSw = OSM_NO_CHANGOVER;
	g_IRoSts->OSMCtrl.CtrlOption = ChangeOverNowRecovery;	// 2014-09-19	cs 복구로 요청
	//ExpioBitSet(OSM_CTL); //미절체

	g_OduCtrl[DTU_SISO].OpticSw = OSM_NO_CHANGOVER;
	g_OduCtrl[DTU_SISO].Flag.OpticSw = SET;
	
	TimerCancel(TimerOsmChangeOver);
}

void OSMCtrlFunc(void)
{
	if (g_SysSts->OsmCtrlFlag == TRUE)
	{
		//Ctrl Option
		if((g_IRoSts->OSMCtrl.CtrlOption == ChangeOverAutoRecovery) || (g_IRoSts->OSMCtrl.CtrlOption == ChangeOverNoRecovery))
		{
			sys_sleep(1000);
			g_IRoSts->OpticSw = OSM_CHANGOVER;
			//ExpioBitRst(OSM_CTL); //절체	
			g_OduCtrl[DTU_SISO].OpticSw = OSM_NO_CHANGOVER;
			g_OduCtrl[DTU_SISO].Flag.OpticSw = SET;

			if (g_IRoSts->OSMCtrl.CtrlOption == ChangeOverAutoRecovery)
			{
					 if (g_IRoSts->OSMCtrl.ChangeOverTime == ChangeOver1MIN)  TimerRegist(TimerOsmChangeOver, Time1Min);
				else if (g_IRoSts->OSMCtrl.ChangeOverTime == ChangeOver5MIN)  TimerRegist(TimerOsmChangeOver, (Time1Min*5L));
				else if (g_IRoSts->OSMCtrl.ChangeOverTime == ChangeOver10MIN) TimerRegist(TimerOsmChangeOver, (Time1Min*10L));
				else if (g_IRoSts->OSMCtrl.ChangeOverTime == ChangeOver20MIN) TimerRegist(TimerOsmChangeOver, (Time1Min*20L));
				else if (g_IRoSts->OSMCtrl.ChangeOverTime == ChangeOver30MIN) TimerRegist(TimerOsmChangeOver, (Time1Min*30L));
				else if (g_IRoSts->OSMCtrl.ChangeOverTime == ChangeOver1HOUR) TimerRegist(TimerOsmChangeOver, Time1Hour);
				else if (g_IRoSts->OSMCtrl.ChangeOverTime == ChangeOver2HOUR) TimerRegist(TimerOsmChangeOver, (Time1Hour*2L));
				else if (g_IRoSts->OSMCtrl.ChangeOverTime == ChangeOver4HOUR) TimerRegist(TimerOsmChangeOver, (Time1Hour*4L));
				else if (g_IRoSts->OSMCtrl.ChangeOverTime == ChangeOver6HOUR) TimerRegist(TimerOsmChangeOver, (Time1Hour*6L));
				else if (g_IRoSts->OSMCtrl.ChangeOverTime == ChangeOver12HOUR)TimerRegist(TimerOsmChangeOver, (Time1Hour*12L));
				else 									  				      TimerRegist(TimerOsmChangeOver, (Time1Hour*24L));
			}
			else
			{
				TimerCancel(TimerOsmChangeOver);
			}
		}
		else
		{
			g_IRoSts->OpticSw = OSM_NO_CHANGOVER;
			//ExpioBitSet(OSM_CTL); //미절체
			g_OduCtrl[DTU_SISO].OpticSw = OSM_NO_CHANGOVER;
			g_OduCtrl[DTU_SISO].Flag.OpticSw = SET;

			TimerCancel(TimerOsmChangeOver);
		}

		g_SysSts->OsmCtrlFlag = FALSE;
	}
}

////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////
#endif /* NEVER */

#if 1

///////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////
//Battery Fail Check Func
///////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////
#define BATT_INSERT_LOW_LEVEL		10			//1V
#define BATT_INSERT_HIGH_LEVEL		200			//20V

void BatteryChargeCheckFunc(INT8U *Step)
{
	INT16U BattVoltage = 0;
	//Battery 설치 정보가 미설치에서 설치로 변경시
	//시스템 Reset시 Battery 설치 정보가 설치인 경우

	//2016-09-02
	if (TimeOverCheck(TimerBatterChargeUserCtrl))
	{
		TimerCancel(TimerBatterChargeUserCtrl);

		g_IRoSts->RcuBatteryChargeOnOff = ENABLE;
		g_PsuCtrl->BattChargeOnOff = ASC_ENABLE;
		g_PsuCtrl->Flag.BattChargeOnOff = SET;		
	}


	if (g_IRoSts->CurrBattInsert != g_IRoSts->BattInsert)
	{
		g_IRoSts->CurrBattInsert = g_IRoSts->BattInsert;

		if (g_IRoSts->BattInsert != 0x00)		//미설치 아닐 경우
		{
			TimerRegist(TimerBatteryFail, BATT_FAIL_TIME);		//다시 체
		}
		//Init
		g_IRoSts->IRoAlm.BatteryFail = NORMAL;
		g_SysSts->AlmSts.BatteryFailCnt = 0;
		g_IRoSts->RcuBatteryChargeOnOff = ENABLE;

		if (g_IRoSts->RcuBatteryChargeOnOff == ENABLE) 	g_PsuCtrl->BattChargeOnOff = ASC_ENABLE;
		else 											g_PsuCtrl->BattChargeOnOff = ASC_DISABLE;
		g_PsuCtrl->Flag.BattChargeOnOff = SET;
			
		
		*Step = BATT_CHARGE_DISABLE_CTRL;

		if (DebugCheckFunc(DEBUG_3TH_BATT_CHARGE, DEBUG_2ND_TX_ENABLE)) 
		{
			fw_dbgf( D_PRO_CK, VT_BLUE "Init Ctrl [%d]\n" VT_END, g_IRoSts->BattInsert);
		}	
		return;
	}

	if (g_IRoSts->BattInsert != 0x00)				//Batt Insert, 설치.
	{
		if ((g_IRoSts->BatteryChargeOnOff == DISABLE) && (g_SysSts->PsuSts.FirstReciveFlag == TRUE)) 
		{
			BattVoltage = (g_IRoSts->BatteryVolt[0] << 8) | g_IRoSts->BatteryVolt[1];

			if ((g_IRoSts->IRoAlm.ACFail == NORMAL) && (g_IRoSts->IRoAlm.DC0Fail == NORMAL) && (g_IRoSts->IRoAlm.BatteryLow == NORMAL))
			{
				if (BattVoltage <= BATT_INSERT_HIGH_LEVEL)	g_IRoSts->IRoAlm.BatteryFail = ALARM;		//20V
				else 										g_IRoSts->IRoAlm.BatteryFail = NORMAL;
			}

			if (DebugCheckFunc(DEBUG_3TH_BATT_CHARGE, DEBUG_2ND_TX_ENABLE)) 
			{
				fw_dbgf( D_PRO_CK, VT_BLUE "BattVoltage[%d], BatteryFail[%d]\n" VT_END, BattVoltage, g_IRoSts->IRoAlm.BatteryFail);
			}			
		}
	}

	if (!TimeOverCheck(TimerBatteryFail)) return ;

	TimerRegist(TimerBatteryFail, Time1Sec);//BATT_FAIL_TIME);


	if (DebugCheckFunc(DEBUG_3TH_BATT_CHARGE, DEBUG_2ND_TX_ENABLE)) 
	{
		fw_dbgf( D_PRO_CK, VT_GREEN "BattInsert[%d] *Step[%d]\n" VT_END, g_IRoSts->BattInsert, *Step);
	}

	if (g_IRoSts->BattInsert == 0x00) return;		//미설치인  경우 return

	switch(*Step)
	{
		case BATT_CHARGE_DISABLE_CTRL:
			
			TimerRegist(TimerBatteryFail, Time1Sec*5L);

			if ((g_IRoSts->IRoAlm.ACFail == NORMAL) && (g_IRoSts->IRoAlm.DC0Fail == NORMAL) && (g_IRoSts->IRoAlm.BatteryLow == NORMAL))
			{
				g_IRoSts->RcuBatteryChargeOnOff = DISABLE;
				g_PsuCtrl->BattChargeOnOff = ASC_DISABLE;
				g_PsuCtrl->Flag.BattChargeOnOff = SET;
			
				*Step = BATT_CHARGE_VOLTAGE_CHECK1;
			}
			else
			{
				*Step = BATT_CHARGE_END;
			}

			if (DebugCheckFunc(DEBUG_3TH_BATT_CHARGE, DEBUG_2ND_TX_ENABLE)) 
			{
				fw_dbgf( D_PRO_CK, VT_BLUE "BATT_CHARGE_DISABLE_CTRL BatteryChargeOnOff[%d]/ next step\n" VT_END, g_IRoSts->BatteryChargeOnOff, *Step);
			}
		break;

		case BATT_CHARGE_VOLTAGE_CHECK1:
			if (g_SysSts->PsuSts.FirstReciveFlag == TRUE)
			{
				BattVoltage = (g_IRoSts->BatteryVolt[0] << 8) | g_IRoSts->BatteryVolt[1];

				if ((g_IRoSts->IRoAlm.ACFail == NORMAL) && (g_IRoSts->IRoAlm.DC0Fail == NORMAL) && (g_IRoSts->IRoAlm.BatteryLow == NORMAL))
				{
					if (BattVoltage <= BATT_INSERT_HIGH_LEVEL)	g_IRoSts->IRoAlm.BatteryFail = ALARM;		//20V
					else 										g_IRoSts->IRoAlm.BatteryFail = NORMAL;
				}
			}
			
			*Step = BATT_CHARGE_VOLTAGE_CHECK2;

			if (DebugCheckFunc(DEBUG_3TH_BATT_CHARGE, DEBUG_2ND_TX_ENABLE)) 
			{
				fw_dbgf( D_PRO_CK, VT_BLUE "BATT_CHARGE_VOLTAGE_CHEC1K BatteryFail[%d] BatteryChargeOnOff[%d]/ next step\n" VT_END, g_IRoSts->IRoAlm.BatteryFail, g_IRoSts->BatteryChargeOnOff, *Step);
			}
		break;

		case BATT_CHARGE_VOLTAGE_CHECK2:
			if (g_SysSts->PsuSts.FirstReciveFlag == TRUE)
			{
				BattVoltage = (g_IRoSts->BatteryVolt[0] << 8) | g_IRoSts->BatteryVolt[1];

				if ((g_IRoSts->IRoAlm.ACFail == NORMAL) && (g_IRoSts->IRoAlm.DC0Fail == NORMAL) && (g_IRoSts->IRoAlm.BatteryLow == NORMAL))
				{
					if (BattVoltage <= BATT_INSERT_HIGH_LEVEL)	g_IRoSts->IRoAlm.BatteryFail = ALARM;		//20V
					else 										g_IRoSts->IRoAlm.BatteryFail = NORMAL;
				}			
			}
			*Step = BATT_CHARGE_END;

			if (DebugCheckFunc(DEBUG_3TH_BATT_CHARGE, DEBUG_2ND_TX_ENABLE)) 
			{
				fw_dbgf( D_PRO_CK, VT_BLUE "BATT_CHARGE_VOLTAGE_CHECK2 BatteryFail[%d] BatteryChargeOnOff[%d]/ next step\n" VT_END, g_IRoSts->IRoAlm.BatteryFail, g_IRoSts->BatteryChargeOnOff, *Step);
			}
		break;

		case BATT_CHARGE_END:
			g_IRoSts->RcuBatteryChargeOnOff = ENABLE;
			g_PsuCtrl->BattChargeOnOff = ASC_ENABLE;
			g_PsuCtrl->Flag.BattChargeOnOff = SET;
			
			TimerRegist(TimerBatteryFail, BATT_1DAY_FAIL_TIME);		//-> 2014-07-22 Battery 장애 하루 마다.
			*Step = BATT_CHARGE_DISABLE_CTRL;

			if (DebugCheckFunc(DEBUG_3TH_BATT_CHARGE, DEBUG_2ND_TX_ENABLE)) 
			{
				fw_dbgf( D_PRO_CK, VT_BLUE "BATT_CHARGE_END BatteryFail[%d] BatteryChargeOnOff[%d]/ next step\n" VT_END, g_IRoSts->IRoAlm.BatteryFail, g_IRoSts->BatteryChargeOnOff, *Step);
			}
		break;

	}

}

#if 1


void BatteryInsertCheckFunc(INT8U *Step)
{
	INT16U BattVoltage = 0;

	if (!TimeOverCheck(TimerBatteryInsertUserCtrl)) return;
	TimerRegist(TimerBatteryInsertUserCtrl, Time1Sec);		

	switch(*Step)
	{
		case BATT_INS_INIT:

			if (DebugCheckFunc(DEBUG_3TH_BATT_INSERT, DEBUG_2ND_TX_ENABLE)) 
			{
				fw_dbgf( D_PRO_CK, VT_BLUE "[%s] RcuBatteryChargeOnOff[%d] Step[%s]\n" VT_END, BattInsert_Inx_str(BATT_INS_INIT), g_IRoSts->RcuBatteryChargeOnOff, BattInsert_Inx_str(*Step));
			}	
		break;
		
		case BATT_INS_USER_CTRL:
			g_IRoSts->RcuBatteryChargeOnOff = DISABLE;

			if (g_IRoSts->RcuBatteryChargeOnOff == ENABLE) 	g_PsuCtrl->BattChargeOnOff = ASC_ENABLE;
			else 											g_PsuCtrl->BattChargeOnOff = ASC_DISABLE;
			g_PsuCtrl->Flag.BattChargeOnOff = SET;

			*Step = BATT_INS_BATT_CHARGE_OFF_CHK;
			g_SysSts->AlmSts.BatteryInsertCnt = 0;
			if (DebugCheckFunc(DEBUG_3TH_BATT_INSERT, DEBUG_2ND_TX_ENABLE)) 
			{
				fw_dbgf( D_PRO_CK, VT_BLUE "[%s] RcuBatteryChargeOnOff[%d] Step[%s]\n" VT_END, BattInsert_Inx_str(BATT_INS_USER_CTRL), g_IRoSts->RcuBatteryChargeOnOff, BattInsert_Inx_str(*Step));
			}	
		break;

		case BATT_INS_BATT_CHARGE_OFF_CHK:

		
			if (g_IRoSts->BatteryChargeOnOff == DISABLE)
			{
				g_SysSts->AlmSts.BatteryInsertCnt = 0;
				*Step = BATT_INS_WAIT;
			}
			else 											
			{
				if (g_SysSts->AlmSts.BatteryInsertCnt++ > 3)	//FAIL
				{
					g_IRoSts->RcuBatteryChargeOnOff = ENABLE;
					*Step = BATT_INS_FAIL;
					g_SysSts->AlmSts.BatteryInsertCnt = 0;
				}
			}

			if (DebugCheckFunc(DEBUG_3TH_BATT_INSERT, DEBUG_2ND_TX_ENABLE)) 
			{
				fw_dbgf( D_PRO_CK, VT_BLUE "[%s] BatteryChargeOnOff[%d] BatteryInsertCnt[%d] Step[%s]\n" VT_END, BattInsert_Inx_str(BATT_INS_BATT_CHARGE_OFF_CHK), g_IRoSts->RcuBatteryChargeOnOff, g_SysSts->AlmSts.BatteryInsertCnt, BattInsert_Inx_str(*Step));
			}	
		break;
		case BATT_INS_WAIT:
			if (g_SysSts->AlmSts.BatteryInsertCnt++ > 30)	//30 Sec Wait
			{
				*Step = BATT_INS_VOLTAGE_CHECK;
			}
			if (DebugCheckFunc(DEBUG_3TH_BATT_INSERT, DEBUG_2ND_TX_ENABLE)) 
			{
				fw_dbgf( D_PRO_CK, VT_BLUE "[%s] BatteryChargeOnOff[%d] BatteryInsertCnt[%d] Step[%s]\n" VT_END, BattInsert_Inx_str(BATT_INS_WAIT), g_IRoSts->RcuBatteryChargeOnOff, g_SysSts->AlmSts.BatteryInsertCnt, BattInsert_Inx_str(*Step));
			}	
		break;
		case BATT_INS_VOLTAGE_CHECK:
		{
			INT16U BattVolt = WORD(g_IRoSts->BatteryVolt[0], g_IRoSts->BatteryVolt[1]);
			if ((BattVolt >= BATT_INSERT_LOW_LEVEL) && (BattVolt < BATT_INSERT_HIGH_LEVEL))		//1.0V, 20.0V, Battery Insert, Battery Fail
			{
				g_IRoSts->IRoAlm.BatteryFail = ALARM;
				g_IRoSts->BattInsert = BATT_INSERT_50V;		
				WriteEEprom(Bp_BattInsert, BATT_INSERT_50V);
			}
			else if (BattVolt < BATT_INSERT_LOW_LEVEL)							//1.0V, Battery Not Insert, Battery 미설치 
			{
				g_IRoSts->IRoAlm.BatteryFail = NORMAL;
				g_IRoSts->BattInsert = BATT_REMOVE;		
				WriteEEprom(Bp_BattInsert, BATT_REMOVE);
			}
			else											//20V 이상 , Battery Insert, Battery 설치, 정상 
			{
				g_IRoSts->IRoAlm.BatteryFail = NORMAL;
				g_IRoSts->BattInsert = BATT_INSERT_50V;		
				WriteEEprom(Bp_BattInsert, BATT_INSERT_50V);
			}

			g_IRoSts->RcuBatteryChargeOnOff = ENABLE;

			if (g_IRoSts->RcuBatteryChargeOnOff == ENABLE) 	g_PsuCtrl->BattChargeOnOff = ASC_ENABLE;
			else 											g_PsuCtrl->BattChargeOnOff = ASC_DISABLE;
			g_PsuCtrl->Flag.BattChargeOnOff = SET;

			*Step = BATT_INS_END;
			if (DebugCheckFunc(DEBUG_3TH_BATT_INSERT, DEBUG_2ND_TX_ENABLE)) 
			{
				fw_dbgf( D_PRO_CK, VT_BLUE "[%s] BattVolt[%d], BatteryChargeOnOff[%d] BatteryInsertCnt[%d] Step[%s]\n" VT_END, BattInsert_Inx_str(BATT_INS_VOLTAGE_CHECK), BattVolt, g_IRoSts->RcuBatteryChargeOnOff, g_SysSts->AlmSts.BatteryInsertCnt, BattInsert_Inx_str(*Step));
			}	
		}
		break;

		case BATT_INS_FAIL:
		case BATT_INS_END:
		{
			g_IRoSts->RcuBatteryChargeOnOff = ENABLE;

			if (g_IRoSts->RcuBatteryChargeOnOff == ENABLE) 	g_PsuCtrl->BattChargeOnOff = ASC_ENABLE;
			else 											g_PsuCtrl->BattChargeOnOff = ASC_DISABLE;
			g_PsuCtrl->Flag.BattChargeOnOff = SET;

			*Step = BATT_INS_INIT;
			if (DebugCheckFunc(DEBUG_3TH_BATT_INSERT, DEBUG_2ND_TX_ENABLE)) 
			{
				fw_dbgf( D_PRO_CK, VT_BLUE "[%s] BatteryChargeOnOff[%d] BatteryInsertCnt[%d] Step[%s]\n" VT_END, BattInsert_Inx_str(BATT_INS_END), g_IRoSts->RcuBatteryChargeOnOff, g_SysSts->AlmSts.BatteryInsertCnt, BattInsert_Inx_str(*Step));
			}	
		}
		break;
		
	}
	





	
	//Battery 설치 정보가 미설치에서 설치로 변경시
	//시스템 Reset시 Battery 설치 정보가 설치인 경우

	//2016-09-02



	if (g_IRoSts->CurrBattInsert != g_IRoSts->BattInsert)
	{
		g_IRoSts->CurrBattInsert = g_IRoSts->BattInsert;

		if (g_IRoSts->BattInsert != 0x00)		//미설치 아닐 경우
		{
			TimerRegist(TimerBatteryFail, BATT_FAIL_TIME);		//다시 체
		}
		//Init
		g_IRoSts->IRoAlm.BatteryFail = NORMAL;
		g_SysSts->AlmSts.BatteryFailCnt = 0;
		g_IRoSts->RcuBatteryChargeOnOff = ENABLE;

		if (g_IRoSts->RcuBatteryChargeOnOff == ENABLE) 	g_PsuCtrl->BattChargeOnOff = ASC_ENABLE;
		else 											g_PsuCtrl->BattChargeOnOff = ASC_DISABLE;
		g_PsuCtrl->Flag.BattChargeOnOff = SET;
			
		
		*Step = BATT_CHARGE_DISABLE_CTRL;

		if (DebugCheckFunc(DEBUG_3TH_BATT_CHARGE, DEBUG_2ND_TX_ENABLE)) 
		{
			fw_dbgf( D_PRO_CK, VT_BLUE "Init Ctrl [%d]\n" VT_END, g_IRoSts->BattInsert);
		}	
		return;
	}

	if (g_IRoSts->BattInsert != 0x00)				//Batt Insert, 설치.
	{
		if ((g_IRoSts->BatteryChargeOnOff == DISABLE) && (g_SysSts->PsuSts.FirstReciveFlag == TRUE)) 
		{
			BattVoltage = (g_IRoSts->BatteryVolt[0] << 8) | g_IRoSts->BatteryVolt[1];

			if ((g_IRoSts->IRoAlm.ACFail == NORMAL) && (g_IRoSts->IRoAlm.DC0Fail == NORMAL) && (g_IRoSts->IRoAlm.BatteryLow == NORMAL))
			{
				if (BattVoltage <= 30)	g_IRoSts->IRoAlm.BatteryFail = ALARM;		//30V
				else 					g_IRoSts->IRoAlm.BatteryFail = NORMAL;
			}

			if (DebugCheckFunc(DEBUG_3TH_BATT_CHARGE, DEBUG_2ND_TX_ENABLE)) 
			{
				fw_dbgf( D_PRO_CK, VT_BLUE "BattVoltage[%d], BatteryFail[%d]\n" VT_END, BattVoltage, g_IRoSts->IRoAlm.BatteryFail);
			}			
		}
	}

	if (!TimeOverCheck(TimerBatteryFail)) return ;

	TimerRegist(TimerBatteryFail, Time1Sec);//BATT_FAIL_TIME);


	if (DebugCheckFunc(DEBUG_3TH_BATT_CHARGE, DEBUG_2ND_TX_ENABLE)) 
	{
		fw_dbgf( D_PRO_CK, VT_GREEN "BattInsert[%d] *Step[%d]\n" VT_END, g_IRoSts->BattInsert, *Step);
	}

	if (g_IRoSts->BattInsert == 0x00) return;		//미설치인  경우 return

	switch(*Step)
	{
		case BATT_CHARGE_DISABLE_CTRL:
			
			TimerRegist(TimerBatteryFail, Time1Sec*5L);

			if ((g_IRoSts->IRoAlm.ACFail == NORMAL) && (g_IRoSts->IRoAlm.DC0Fail == NORMAL) && (g_IRoSts->IRoAlm.BatteryLow == NORMAL))
			{
				g_IRoSts->RcuBatteryChargeOnOff = DISABLE;
				g_PsuCtrl->BattChargeOnOff = ASC_DISABLE;
				g_PsuCtrl->Flag.BattChargeOnOff = SET;
			
				*Step = BATT_CHARGE_VOLTAGE_CHECK1;
			}
			else
			{
				*Step = BATT_CHARGE_END;
			}

			if (DebugCheckFunc(DEBUG_3TH_BATT_CHARGE, DEBUG_2ND_TX_ENABLE)) 
			{
				fw_dbgf( D_PRO_CK, VT_BLUE "BATT_CHARGE_DISABLE_CTRL BatteryChargeOnOff[%d]/ next step\n" VT_END, g_IRoSts->BatteryChargeOnOff, *Step);
			}
		break;

		case BATT_CHARGE_VOLTAGE_CHECK1:
			if (g_SysSts->PsuSts.FirstReciveFlag == TRUE)
			{
				BattVoltage = (g_IRoSts->BatteryVolt[0] << 8) | g_IRoSts->BatteryVolt[1];

				if ((g_IRoSts->IRoAlm.ACFail == NORMAL) && (g_IRoSts->IRoAlm.DC0Fail == NORMAL) && (g_IRoSts->IRoAlm.BatteryLow == NORMAL))
				{
					if (BattVoltage <= 30)	g_IRoSts->IRoAlm.BatteryFail = ALARM;		//30V
					else 					g_IRoSts->IRoAlm.BatteryFail = NORMAL;
				}
			}
			
			*Step = BATT_CHARGE_VOLTAGE_CHECK2;

			if (DebugCheckFunc(DEBUG_3TH_BATT_CHARGE, DEBUG_2ND_TX_ENABLE)) 
			{
				fw_dbgf( D_PRO_CK, VT_BLUE "BATT_CHARGE_VOLTAGE_CHEC1K BatteryFail[%d] BatteryChargeOnOff[%d]/ next step\n" VT_END, g_IRoSts->IRoAlm.BatteryFail, g_IRoSts->BatteryChargeOnOff, *Step);
			}
		break;

		case BATT_CHARGE_VOLTAGE_CHECK2:
			if (g_SysSts->PsuSts.FirstReciveFlag == TRUE)
			{
				BattVoltage = (g_IRoSts->BatteryVolt[0] << 8) | g_IRoSts->BatteryVolt[1];

				if ((g_IRoSts->IRoAlm.ACFail == NORMAL) && (g_IRoSts->IRoAlm.DC0Fail == NORMAL) && (g_IRoSts->IRoAlm.BatteryLow == NORMAL))
				{
					if (BattVoltage <= 30)	g_IRoSts->IRoAlm.BatteryFail = ALARM;		//30V
					else 					g_IRoSts->IRoAlm.BatteryFail = NORMAL;
				}			
			}
			*Step = BATT_CHARGE_END;

			if (DebugCheckFunc(DEBUG_3TH_BATT_CHARGE, DEBUG_2ND_TX_ENABLE)) 
			{
				fw_dbgf( D_PRO_CK, VT_BLUE "BATT_CHARGE_VOLTAGE_CHECK2 BatteryFail[%d] BatteryChargeOnOff[%d]/ next step\n" VT_END, g_IRoSts->IRoAlm.BatteryFail, g_IRoSts->BatteryChargeOnOff, *Step);
			}
		break;

		case BATT_CHARGE_END:
			g_IRoSts->RcuBatteryChargeOnOff = ENABLE;
			g_PsuCtrl->BattChargeOnOff = ASC_ENABLE;
			g_PsuCtrl->Flag.BattChargeOnOff = SET;
			
			TimerRegist(TimerBatteryFail, BATT_1DAY_FAIL_TIME);		//-> 2014-07-22 Battery 장애 하루 마다.
			*Step = BATT_CHARGE_DISABLE_CTRL;

			if (DebugCheckFunc(DEBUG_3TH_BATT_CHARGE, DEBUG_2ND_TX_ENABLE)) 
			{
				fw_dbgf( D_PRO_CK, VT_BLUE "BATT_CHARGE_END BatteryFail[%d] BatteryChargeOnOff[%d]/ next step\n" VT_END, g_IRoSts->IRoAlm.BatteryFail, g_IRoSts->BatteryChargeOnOff, *Step);
			}
		break;

	}

}

#endif /* NEVER */

///////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////
#endif /* NEVER */

#if 1
////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////
// UDA Reset
////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////

const char *strAutoRestPath[] = {
	"DIG ",			// Digital Board Alarm
	"PD  ",			// PD Alarm
	"LINK",			// Link Fail
};

const char *strEnable[] = {
	"Enable ",			
	"Disable",			
};
INT8U TreeOwnLinkFailCheck(void)
{
	//Return Value 
	//Link Fail = Alarm;
	//Alarm or Normal or UnUse = Normal;
	INT8U Ret = NORMAL;
	INT8U MhsInx = 0;
	INT8U ShsInx = 0;
	ST_SubIDStr ID;	
	
	memcpy((INT8U *)&ID.Data[0], (INT8U *)&g_SysSts->SysSubID.Data[0], 3);

	SysSubid_Vaild_Check(&ID);

	
	if ((g_SysSts->SysSubID.Data[0] == 0xFF) && (g_SysSts->SysSubID.Data[1] == 0xFF) && (g_SysSts->SysSubID.Data[2] == 0xFF))
	{
		return ALARM;
		//return FALSE;
	}
	else
	{
		SysSubid_Vaild_Check(&ID);

#ifdef NEVER	//2016-03-04
		if (ID.QEMHS > 1)                       ID.QEMHS = 1;
		//if (SrcID.ADDON > 1) SrcID.QEMHS = 1;
		if (ID.ADDON > 1)                       ID.ADDON = 1;
		if (ID.QMHS > QMHS_BR_MAX)              ID.QMHS = QMHS_BR_MAX;
		if (ID.QSHS_QHUB_ID > QSHS_QHUB_MAX)    ID.QSHS_QHUB_ID = QSHS_QHUB_MAX;
		if (ID.QSHS_QHUB > 0x0C)                ID.QSHS_QHUB = 0x0C;
		if (ID.QRO >= QRO_MAX)                  ID.QRO = QRO_MAX-1;
#endif /* NEVER */
	}


	if (AmhsConnectionRo((ST_SubIDStr *)&ID) == TRUE)
	{
		if (ID.QSHS_QHUB == 0)		//QAMHS-RO, //QHUB-RO X
		{
			if ( (( BitRead(g_QiMHSBroadSts->iRoLinkSts.QROSts[0][(ID.QSHS_QHUB_ID - 0x01)].Data, ((QRO_MAX-1) - ID.QRO)) == 1 )  &&
				  ( BitRead(g_QiMHSBroadSts->iRoLinkSts.QROSts[1][(ID.QSHS_QHUB_ID - 0x01)].Data, ((QRO_MAX-1) - ID.QRO)) == 1 )) || (g_SysSts->BroadSts.AddOnBroadcastFirstRecvFlag_QMHS == FALSE) || (g_SysSts->BroadSts.AddOnBroadcastFirstRecvUpNodeFlag_QMHS == FALSE))	//LinkFail
			{
				Ret = ALARM;
			}		
		}
		else if ( ((ID.QSHS_QHUB >= 0x01) && (ID.QSHS_QHUB <= QSHS_BR_MAX)) &&	//QASHS-RO
		          ( ((ID.QSHS_QHUB_ID >= 0x01) && (ID.QSHS_QHUB_ID <= QSHS_QHUB_MAX)) || 
		            ((ID.QSHS_QHUB_ID >= 0x09) && (ID.QSHS_QHUB_ID <= (0x09 + QSHS_QHUB_MAX))) ) ) 			//QASHS-RO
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
			if ( (( BitRead(g_QiSHSBroadSts[MhsInx].iRoLinkSts.QROSts[0][ShsInx].Data, ((QRO_MAX-1) - ID.QRO)) == 1 )  &&
				  ( BitRead(g_QiSHSBroadSts[MhsInx].iRoLinkSts.QROSts[1][ShsInx].Data, ((QRO_MAX-1) - ID.QRO)) == 1 )) || (g_SysSts->BroadSts.AddOnBroadcastFirstRecvFlag_QSHS[MhsInx] == FALSE) || (g_SysSts->BroadSts.AddOnBroadcastFirstRecvUpNodeFlag_QSHS[MhsInx] == FALSE))	//LinkFail
			{
				Ret = ALARM;
			}	
		}
	}

	return Ret;
}

//2016-08-09 pncr
INT8U DonorAllLinkFailCheck(void)
{
	//Return Value 
	//Link Fail = Alarm;
	//Alarm or Normal or UnUse = Normal;
	INT8U Ret = NORMAL;

	if ( (g_SysSts->BroadSts.AddOnBroadcastFirstRecvFlag_QEMHS == FALSE) &&
		 (g_SysSts->BroadSts.AddOnBroadcastFirstRecvFlag_QMHS == FALSE) &&
		 (g_SysSts->BroadSts.AddOnBroadcastFirstRecvUpNodeFlag_QSHS[0] == FALSE) &&
		 (g_SysSts->BroadSts.AddOnBroadcastFirstRecvUpNodeFlag_QSHS[1] == FALSE) &&
		 (g_SysSts->BroadSts.AddOnBroadcastFirstRecvUpNodeFlag_QSHS[2] == FALSE) )
	{
		Ret = ALARM;
	}
	else
	{
		Ret = NORMAL;
	}

	return Ret;
}
//


void AutoResetbufferInit(ST_AutoResetMode *Sts, INT8U CurrAlarmVal)
{
	Sts->AlarmTotalTimeCnt = 0;		
	Sts->AlarmModeCnt = 0;			
	
	Sts->AlarmOccuTimeCnt = 0;			
	Sts->AlarmContinuTimeCnt = 0;
	Sts->Alarm5MinContinuTimeCnt = 0;			//2016-08-09 pncr

	
	Sts->AlarmOccuCnt = 0;
	Sts->currAlarm = CurrAlarmVal;

	Sts->AlarmReportTimeCnt = 0;
	Sts->AlarmReportFlag = FALSE;
	Sts->AlarmModeEnter = FALSE;

	Sts->AutoResetSuppression = DISABLE;

	Sts->NormalcurrAlarm = 0xFF;
}

void AutoResetDigitalBDResetCtrl(void)
{
	INT8U Index = 0;
	INT8U UDAResetMode[3] = {0, };

	UDAResetMode[AUTO_RESET_INDEX_DIGITAL_BD_ALARM] 	= g_IRoSts->UDAOnOff.AutoResetUseDig;
	UDAResetMode[AUTO_RESET_INDEX_PD_ALARM] 			= g_IRoSts->UDAOnOff.AutoResetUsePD;
	UDAResetMode[AUTO_RESET_INDEX_QRO_LINK_FAIL_ALARM] 	= g_IRoSts->UDAOnOff.AutoResetUseLink;

	for ( Index = 0; Index < AUTO_RESET_TYPE_CNT; Index++)
	{
		if (DebugCheckFunc(DEBUG_3TH_UDA_AUTO_RESET, DEBUG_2ND_TX_ENABLE))
			fw_dbgf(D_INFO, VT_GREEN "[%s] AlarmReportFlag[%d] UDAResetMode[%d] \n" VT_END, 
					strAutoRestPath[Index], g_SysSts->AmpSts.AutoResetMode[Index].AlarmReportFlag, UDAResetMode[Index]);	 

	
		if ((g_SysSts->AmpSts.AutoResetMode[Index].AlarmReportFlag == TRUE) && (UDAResetMode[Index] == Reset_Enable))
		{
			if (g_IRoSts->IRoAlm.PD0LowerLmt == NORMAL)
			{
				sys_sleep(1000);

				if (g_SysSts->AmpSts.AutoResetMode[AUTO_RESET_INDEX_QRO_LINK_FAIL_ALARM].AlarmModeCnt >= 3)
				{
					//PSU Reset
					g_OduCtrl[DTU_SISO].OptReset[0] = 0x02;		//PSU Reset
					g_OduCtrl[DTU_SISO].Flag.OptReset = SET;
					if (DebugCheckFunc(DEBUG_3TH_UDA_AUTO_RESET, DEBUG_2ND_TX_ENABLE))
						fw_dbgf(D_INFO, VT_RED "[%s] Alarm PSU[%d] Reset\n" VT_END, strAutoRestPath[Index],g_OduCtrl->OptReset);	 
				}
				else
				{
					//Digital Board Reset
					if (GetiRoRcuType() == __MiBOS_IRO_MIMO)	//2017-02-15 Reset
					{
						g_OduCtrl[DTU_MIMO].OptReset[0] = 0x00;		
						g_OduCtrl[DTU_MIMO].OptReset[1] = 0x00;		
						g_OduCtrl[DTU_MIMO].Flag.OptReset = SET;
						sys_sleep(500);
					}
					
					g_OduCtrl[DTU_SISO].OptReset[0] = 0x00;		//2017-02-15 Reset
					g_OduCtrl[DTU_SISO].OptReset[1] = 0x00;		//2017-02-15 Reset
					g_OduCtrl[DTU_SISO].Flag.OptReset = SET;
					if (DebugCheckFunc(DEBUG_3TH_UDA_AUTO_RESET, DEBUG_2ND_TX_ENABLE))
						fw_dbgf(D_INFO, VT_RED "[%s] Alarm Dig Reset\n" VT_END, strAutoRestPath[Index]);	 
				}
					

				if (DebugCheckFunc(DEBUG_3TH_UDA_AUTO_RESET, DEBUG_2ND_TX_ENABLE))
					fw_dbgf(D_INFO, VT_RED "[%s] Alarm Dig Reset\n" VT_END, strAutoRestPath[Index]);	 

				
				if (Index == AUTO_RESET_INDEX_QRO_LINK_FAIL_ALARM)
				{
					if (DebugCheckFunc(DEBUG_3TH_UDA_AUTO_RESET, DEBUG_2ND_TX_ENABLE))
						fw_dbgf(D_INFO, VT_RED "[%s] Alarm Rcu Reset\n" VT_END, strAutoRestPath[Index]);	 

					//Backup
					//WriteEEprom(Bp_AlarmModeCnt, 		 AutoResetAlarmModeCnt);// + 1);//AutoResetMode[Index].AlarmModeCnt+1);
					WriteEEprom(Bp_AlarmTotalTimeCnt, 	 g_SysSts->AmpSts.AutoResetMode[AUTO_RESET_INDEX_QRO_LINK_FAIL_ALARM].AlarmTotalTimeCnt >> 8);
					WriteEEprom(Bp_AlarmTotalTimeCntEnd, g_SysSts->AmpSts.AutoResetMode[AUTO_RESET_INDEX_QRO_LINK_FAIL_ALARM].AlarmTotalTimeCnt);

					CpuResetBuffSet(EtcReset);
					g_SysSts->AliveSendFlag = FALSE;
					g_SysSts->IOCheckFlag = FALSE;
					sys_sleep(3000L);
					command( COMMAND_REBOOT_CONTROL, NULL );	
				}
			}
			
			g_SysSts->AmpSts.AutoResetCheckCnt = 0;		//Reset 후 1분 후 체크 시
			sys_sleep(100);
			g_SysSts->AmpSts.AutoResetMode[Index].AlarmReportFlag = FALSE;	// 1분후 Normal 처리 됨.
			
		}
	}
}

void AutoResetDigitalBDResetCheck(INT8U Index, ST_AutoResetMode *Sts)
{
	INT8U  MainAlarmVal = NORMAL;
	INT16U ContinuTimeVal = 0;
	INT8U  SuppressionEnableFlag = FALSE;
	INT8U  SuppressionAlarmVal = NORMAL;
	//INT8U  ModeCntBp = 0;	//2016-07-01

	switch(Index)
	{
		case AUTO_RESET_INDEX_PD_ALARM:
			MainAlarmVal = g_IRoSts->IRoAlm.PD0Fail;
			ContinuTimeVal = AUTO_RESET_30MIN;
			SuppressionAlarmVal = g_IRoSts->IRoAlm.SuppressionReset_PDAlarm;
			
			if (g_IRoSts->UDAOnOff.AutoResetUsePD == NoAction_Disable)
			{
				AutoResetbufferInit(Sts, NORMAL);
				g_IRoSts->IRoAlm.AutoReset_PDAlarm = NORMAL;
				g_IRoSts->IRoAlm.SuppressionReset_PDAlarm = NORMAL;
				return;
			}
			
			if (g_IRoSts->IRoAlm.SuppressionReset_PDAlarm == ALARM ) Sts->AutoResetSuppression = ENABLE;
		break;
		
		case AUTO_RESET_INDEX_DIGITAL_BD_ALARM:
			MainAlarmVal = g_IRoSts->IRoAlm.DigtalBDFail;
			ContinuTimeVal = AUTO_RESET_30MIN;
			SuppressionAlarmVal = g_IRoSts->IRoAlm.SuppressionReset_DigitalBoard;
			
			if (g_IRoSts->UDAOnOff.AutoResetUseDig == NoAction_Disable)
			{
				AutoResetbufferInit(Sts, NORMAL);
				g_IRoSts->IRoAlm.AutoReset_DigitalBoard = NORMAL;
				g_IRoSts->IRoAlm.SuppressionReset_DigitalBoard = NORMAL;
				return;
			}
			
			if (g_IRoSts->IRoAlm.SuppressionReset_DigitalBoard == ALARM ) Sts->AutoResetSuppression = ENABLE;
		break;

		case AUTO_RESET_INDEX_QRO_LINK_FAIL_ALARM:
			//2016-08-09 pncr	MainAlarmVal = TreeOwnLinkFailCheck();
			if ( (TreeOwnLinkFailCheck() == ALARM) || (DonorAllLinkFailCheck() == ALARM) )
				MainAlarmVal = ALARM;
			else
				MainAlarmVal = NORMAL;
			//
			ContinuTimeVal = AUTO_RESET_10MIN;
			SuppressionAlarmVal = g_IRoSts->IRoAlm.SuppressionReset_LinkFail;
			
			if (g_IRoSts->UDAOnOff.AutoResetUseLink == NoAction_Disable)
			{
				AutoResetbufferInit(Sts, NORMAL);
				g_IRoSts->IRoAlm.AutoReset_LinkFail = NORMAL;
				g_IRoSts->IRoAlm.SuppressionReset_LinkFail = NORMAL;
				return;
			}		
			
			if (g_IRoSts->IRoAlm.SuppressionReset_LinkFail == ALARM ) Sts->AutoResetSuppression = ENABLE;
		break;

		default:
			return;
	}

	// Almar Report Clear
	if (Sts->AlarmReportFlag == TRUE)
	{
		if (Sts->AlarmReportTimeCnt++ > 30)
		{
			switch(Index)
			{
				case AUTO_RESET_INDEX_PD_ALARM:
					g_IRoSts->IRoAlm.AutoReset_PDAlarm = NORMAL;
				break;
				
				case AUTO_RESET_INDEX_DIGITAL_BD_ALARM:
					g_IRoSts->IRoAlm.AutoReset_DigitalBoard = NORMAL;
				break;

				case AUTO_RESET_INDEX_QRO_LINK_FAIL_ALARM:
					g_IRoSts->IRoAlm.AutoReset_LinkFail = NORMAL;
				break;
			}			

			Sts->AlarmReportTimeCnt = 0;
			Sts->AlarmReportFlag = FALSE;
		}
		else	//2016-08-09 pncr
		{
			//2016-07-02
			if (Sts->AlarmModeCnt < (AUTO_RESET_MODE_CNT-1))	//	0, 1, 2(Sup)
			{
				if (DebugCheckFunc(DEBUG_3TH_UDA_AUTO_RESET, DEBUG_2ND_TX_ENABLE))
					fw_dbgf(D_INFO, VT_MAGENTA "Inx[%s] : AlarmReportFlag[%d] AlarmModeCnt[%d] return\n" VT_END, strAutoRestPath[Index], Sts->AlarmReportFlag,Sts->AlarmModeCnt);	 
				return;
			}
			else
			{
				if (DebugCheckFunc(DEBUG_3TH_UDA_AUTO_RESET, DEBUG_2ND_TX_ENABLE))
					fw_dbgf(D_INFO, VT_GREEN "Inx[%s] : AlarmReportFlag[%d] AlarmModeCnt[%d]\n" VT_END, strAutoRestPath[Index], Sts->AlarmReportFlag,Sts->AlarmModeCnt);	 
			}
		}
		
	}
	else
	{
		switch(Index)
		{
			case AUTO_RESET_INDEX_PD_ALARM:
				if (g_IRoSts->IRoAlm.AutoReset_PDAlarm == ALARM) 		g_IRoSts->IRoAlm.AutoReset_PDAlarm = NORMAL;
			break;
			
			case AUTO_RESET_INDEX_DIGITAL_BD_ALARM:
				if (g_IRoSts->IRoAlm.AutoReset_DigitalBoard == ALARM) 	g_IRoSts->IRoAlm.AutoReset_DigitalBoard = NORMAL;
			break;

			case AUTO_RESET_INDEX_QRO_LINK_FAIL_ALARM:
				if (g_IRoSts->IRoAlm.AutoReset_LinkFail == ALARM) 		g_IRoSts->IRoAlm.AutoReset_LinkFail = NORMAL;
			break;
		}
	}


#if 0	//2014-08-20
	if ( (Sts->AlarmOccuCnt > 0) || (Sts->AlarmContinuTimeCnt > 0) || (Sts->AlarmModeCnt != 0) )
	{
		if(Sts->AlarmOccuCnt > 0)  Sts->AlarmOccuTimeCnt++;
	}
	else 


	if ( (Sts->AlarmOccuCnt == 0) && (Sts->AlarmContinuTimeCnt == 0) )
	{
		Sts->AlarmTotalTimeCnt = 0;		// 120 Counter Clear
	}
#endif


	//Alarm Check
	if (Sts->AutoResetSuppression == DISABLE)
	{
		if (DebugCheckFunc(DEBUG_3TH_UDA_AUTO_RESET, DEBUG_2ND_TX_ENABLE))
			fw_dbgf(D_INFO, VT_YELLOW "UDA RESET [%s] Alm Check : 120M Time[%d], Rst Cnt[%d], 30M Time[%d], Alm Occu Cnt[%d], Alm Conti Time[%d], Alm 5Min Conti Time[%d], A[%d][%d], SUP[%s]\n" VT_END, 
				strAutoRestPath[Index], Sts->AlarmTotalTimeCnt, Sts->AlarmModeCnt, Sts->AlarmOccuTimeCnt, 
				Sts->AlarmOccuCnt, Sts->AlarmContinuTimeCnt, Sts->Alarm5MinContinuTimeCnt, MainAlarmVal, Sts->currAlarm, strEnable[Sts->AutoResetSuppression]);	
	
		if((Sts->AlarmOccuCnt > 0) || (Sts->AlarmContinuTimeCnt > 0) || (Sts->Alarm5MinContinuTimeCnt > 0)) Sts->AlarmOccuTimeCnt++;			//2016-06-07
		if ( (Sts->AlarmOccuTimeCnt >= (AUTO_RESET_30MIN + AUTO_RESET_5MIN)) ||
		     ( (Index == AUTO_RESET_INDEX_QRO_LINK_FAIL_ALARM) && (Sts->Alarm5MinContinuTimeCnt >= AUTO_RESET_5MIN) ) )	//2017-01-24 tnl (Sts->Alarm5MinContinuTimeCnt >= AUTO_RESET_5MIN)  )		// 2016-06-07		Link Fail 5분 유지 시.
		{
			Sts->AlarmOccuTimeCnt = (AUTO_RESET_30MIN + AUTO_RESET_5MIN) + 10;
		}

	
		if (Sts->currAlarm != MainAlarmVal)
		{
			Sts->currAlarm = MainAlarmVal;
			//30분 이내 20회 이상 발생시 체
			if (MainAlarmVal == ALARM)
			{
				Sts->AlarmOccuCnt++;		//Alarm 발생 Count 중가.
				if (Sts->AlarmOccuCnt >= AUTO_RESET_ALARM_OCCU_CNT) Sts->AlarmOccuCnt = AUTO_RESET_ALARM_OCCU_CNT + 10;

				if (DebugCheckFunc(DEBUG_3TH_UDA_AUTO_RESET, DEBUG_2ND_TX_ENABLE))
					fw_dbgf(D_INFO, VT_RED "UDA RESET [%s] Alm Check :  ALM[%d]\n" VT_END, strAutoRestPath[Index], Sts->AlarmOccuCnt);	 
			}
			else
			{
				if (DebugCheckFunc(DEBUG_3TH_UDA_AUTO_RESET, DEBUG_2ND_TX_ENABLE))
					fw_dbgf(D_INFO, VT_GREEN "UDA RESET [%s] Alm Check : Normal\n" VT_END, strAutoRestPath[Index]);	 
			}
		}
		//else
		//{
			//Alarm 유지 Check
			if (MainAlarmVal == ALARM)
			{
				//2016-06-14	if ( (Sts->AlarmContinuTimeCnt++ >= ContinuTimeVal) ||
				//2016-06-14	     ( (Index == AUTO_RESET_INDEX_QRO_LINK_FAIL_ALARM) && (Sts->Alarm5MinContinuTimeCnt >= AUTO_RESET_5MIN) ) )		//2016-06-07
				Sts->AlarmContinuTimeCnt++;
				Sts->Alarm5MinContinuTimeCnt++;
				
				if ( (Sts->AlarmContinuTimeCnt >= ContinuTimeVal) ||
				     ( (Index == AUTO_RESET_INDEX_QRO_LINK_FAIL_ALARM) && (Sts->Alarm5MinContinuTimeCnt >= AUTO_RESET_5MIN) ) )		//2016-06-07
				{
					Sts->AlarmContinuTimeCnt = ContinuTimeVal + 10;
				}
			}
			else	//2016-07-02
			{	
				Sts->Alarm5MinContinuTimeCnt = 0;	//Normal Clear
			}
		//}

		// Alarm 30Min Check Result	
		if(Sts->AlarmOccuTimeCnt >= (AUTO_RESET_30MIN + AUTO_RESET_5MIN))  
		{
			//30분 이내 20회 이상 발생
			if (Sts->AutoResetSuppression == DISABLE)		//Auto Reset On
			{
				if ( (Sts->AlarmOccuCnt >= AUTO_RESET_ALARM_OCCU_CNT) || 
					 (Sts->AlarmContinuTimeCnt >= ContinuTimeVal) ||
					 ( (Index == AUTO_RESET_INDEX_QRO_LINK_FAIL_ALARM) && (Sts->Alarm5MinContinuTimeCnt >= AUTO_RESET_5MIN) ) )		//2016-06-07
				 {
					switch(Index)
					{
						case AUTO_RESET_INDEX_PD_ALARM:
							if (g_IRoSts->IRoAlm.PD0LowerLmt == NORMAL)
							{
								g_IRoSts->IRoAlm.AutoReset_PDAlarm = ALARM;
								
								AutoResetbufferInit(&g_SysSts->AmpSts.AutoResetMode[AUTO_RESET_INDEX_DIGITAL_BD_ALARM], NORMAL);		//2014-09-01
								AutoResetbufferInit(&g_SysSts->AmpSts.AutoResetMode[AUTO_RESET_INDEX_QRO_LINK_FAIL_ALARM], NORMAL);		//2014-09-01
								Sts->AlarmReportFlag = TRUE;
							}
						break;
						
						case AUTO_RESET_INDEX_DIGITAL_BD_ALARM:
							if (g_IRoSts->IRoAlm.PD0LowerLmt == NORMAL)
							{
								g_IRoSts->IRoAlm.AutoReset_DigitalBoard = ALARM;
								AutoResetbufferInit(&g_SysSts->AmpSts.AutoResetMode[AUTO_RESET_INDEX_PD_ALARM], NORMAL);				//2014-09-01
								AutoResetbufferInit(&g_SysSts->AmpSts.AutoResetMode[AUTO_RESET_INDEX_QRO_LINK_FAIL_ALARM], NORMAL);		//2014-09-01
								Sts->AlarmReportFlag = TRUE;
							}	
						break;

						case AUTO_RESET_INDEX_QRO_LINK_FAIL_ALARM:
							if (g_IRoSts->IRoAlm.PD0LowerLmt == NORMAL)
							{
								if (g_IRoSts->IRoAlm.PD0LowerLmt == NORMAL) g_IRoSts->IRoAlm.AutoReset_LinkFail = ALARM;
								AutoResetbufferInit(&g_SysSts->AmpSts.AutoResetMode[AUTO_RESET_INDEX_PD_ALARM], NORMAL);				//2014-09-01
								AutoResetbufferInit(&g_SysSts->AmpSts.AutoResetMode[AUTO_RESET_INDEX_DIGITAL_BD_ALARM], NORMAL);		//2014-09-01

								WriteEEprom(Bp_AlarmModeCnt, (Sts->AlarmModeCnt+1) );
								Sts->AlarmReportFlag = TRUE;


								//2016-07-01
								if (Sts->AlarmModeCnt < (AUTO_RESET_MODE_CNT-1))	//	0, 1, 2(Sup)
								{
									if (DebugCheckFunc(DEBUG_3TH_UDA_AUTO_RESET, DEBUG_2ND_TX_ENABLE))
										fw_dbgf(D_INFO, VT_GREEN "Inx[%s] : AlarmReportFlag[%d] AlarmModeCnt[%d] 2\n" VT_END, strAutoRestPath[Index], Sts->AlarmReportFlag,Sts->AlarmModeCnt);	 
									return;
								}
								
							}							
								
						break;
					}			

					//Clear
					Sts->AlarmReportTimeCnt = 0;

					if (g_IRoSts->IRoAlm.PD0LowerLmt == NORMAL)
					{
						if (DebugCheckFunc(DEBUG_3TH_UDA_AUTO_RESET, DEBUG_2ND_TX_ENABLE))
							fw_dbgf(D_INFO, VT_RED "UDA RESET [%s] Alm Check : Alarm \n" VT_END, strAutoRestPath[Index]);	 
					}
					else
					{
						if (DebugCheckFunc(DEBUG_3TH_UDA_AUTO_RESET, DEBUG_2ND_TX_ENABLE))
							fw_dbgf(D_INFO, VT_GREEN "UDA RESET [%s] PD Lmt Normal : Alarm \n" VT_END, strAutoRestPath[Index]);	 
					}
				}
				else
				{
					if (DebugCheckFunc(DEBUG_3TH_UDA_AUTO_RESET, DEBUG_2ND_TX_ENABLE))
						fw_dbgf(D_INFO, VT_GREEN "UDA RESET [%s] Alm Check : 30M,10M Clear Alm \n" VT_END, strAutoRestPath[Index]);
				}					
			}
			else
			{
				Sts->AlarmReportTimeCnt = 0;
				Sts->AlarmReportFlag = FALSE;
			}

			Sts->AlarmOccuTimeCnt = 0;		//Alarm 발생 Time Clear
			Sts->AlarmOccuCnt = 0;			//Alarm 발생 횟수 Clear
			Sts->AlarmContinuTimeCnt = 0;	//Alarm 발생 누적 Clear
			Sts->Alarm5MinContinuTimeCnt = 0;	//2016-06-07	Alarm 발생 누적 Clear

			if (g_IRoSts->IRoAlm.PD0LowerLmt == NORMAL)
			{
				Sts->AlarmModeCnt++;			//자동 Reset은 120분 내 3회 이상 발생 Count 증가
			}
		}
 
	}


	if( (Sts->AlarmTotalTimeCnt >= AUTO_RESET_120MIN) || (Sts->AlarmModeCnt >= AUTO_RESET_MODE_CNT))
	{
		if (Sts->AlarmModeCnt >= AUTO_RESET_MODE_CNT)
		{
			//자동 Reset은 120분 내 3회 이상 발생 시 자동 Reset 기능 Off
	
			switch(Index)
			{
				case AUTO_RESET_INDEX_PD_ALARM:
					if (g_IRoSts->IRoAlm.AutoReset_PDAlarm == ALARM)
					{
						g_IRoSts->IRoAlm.SuppressionReset_PDAlarm = ALARM;
						SuppressionEnableFlag = TRUE;
					}
				break;
				
				case AUTO_RESET_INDEX_DIGITAL_BD_ALARM:
					if (g_IRoSts->IRoAlm.AutoReset_DigitalBoard == ALARM) 
					{
						g_IRoSts->IRoAlm.SuppressionReset_DigitalBoard = ALARM;
						SuppressionEnableFlag = TRUE;
					}
				break;

				case AUTO_RESET_INDEX_QRO_LINK_FAIL_ALARM:
					if (g_IRoSts->IRoAlm.AutoReset_LinkFail == ALARM)
					{
						g_IRoSts->IRoAlm.SuppressionReset_LinkFail = ALARM;	
						WriteEEprom(Bp_AlarmModeCnt, 		 AUTO_RESET_MODE_CNT);
						WriteEEprom(Bp_AlarmTotalTimeCnt, 	 Sts->AlarmTotalTimeCnt >> 8);
						WriteEEprom(Bp_AlarmTotalTimeCntEnd, Sts->AlarmTotalTimeCnt);
						
						SuppressionEnableFlag = TRUE;
					}
				break;
			}	

			if (SuppressionEnableFlag == TRUE)
			{
				Sts->AlarmModeCnt = 0;
				Sts->AlarmTotalTimeCnt = 0;	
				Sts->AutoResetSuppression = ENABLE;

				if (DebugCheckFunc(DEBUG_3TH_UDA_AUTO_RESET, DEBUG_2ND_TX_ENABLE))
					fw_dbgf(D_INFO, VT_RED "UDA RESET [%s] Alm Check : Suppression Enable\n" VT_END, strAutoRestPath[Index]);	 
 			}
		}
		else if (Sts->AlarmTotalTimeCnt >= AUTO_RESET_120MIN)
		{
			AutoResetbufferInit(Sts, Sts->currAlarm);
			if (Index == AUTO_RESET_INDEX_QRO_LINK_FAIL_ALARM)
			{
				//Backup Clear
				WriteEEprom(Bp_AlarmModeCnt, 		 	0x00);
				WriteEEprom(Bp_AlarmTotalTimeCnt, 	 	0x00);
				WriteEEprom(Bp_AlarmTotalTimeCntEnd, 	0x00);
			}	

			if (DebugCheckFunc(DEBUG_3TH_UDA_AUTO_RESET, DEBUG_2ND_TX_ENABLE))
				fw_dbgf(D_INFO, VT_GREEN "UDA RESET [%s] Alm Check : 120Min Clear \n" VT_END, strAutoRestPath[Index]);	 
		}
	}	

	//Recovery
	if (Sts->AutoResetSuppression == ENABLE) 
	{
		if (DebugCheckFunc(DEBUG_3TH_UDA_AUTO_RESET, DEBUG_2ND_TX_ENABLE))
			fw_dbgf(D_INFO, VT_CYAN "UDA RESET [%s] Recovery : Time[%d], Alm Occu Cnt[%d], Alm Conti Time[%d], Alm[%d][%d], SUP[%s]\n" VT_END, 
				strAutoRestPath[Index], Sts->NormalTimeCnt, Sts->NormalOccuCnt, Sts->NormalContinuTimeCnt, MainAlarmVal, Sts->NormalcurrAlarm, strEnable[Sts->AutoResetSuppression]);	

		//Clear
		Sts->AlarmModeCnt = 0;
		Sts->AlarmTotalTimeCnt = 0;

		Sts->NormalTimeCnt++;
		if (Sts->NormalTimeCnt >= (AUTO_RESET_30MIN + AUTO_RESET_5MIN)) Sts->NormalTimeCnt = AUTO_RESET_30MIN + AUTO_RESET_5MIN + 10;
		
		if (Sts->NormalcurrAlarm != MainAlarmVal) //30분 이내 20회 이상 발생시 체
		{
			Sts->NormalcurrAlarm = MainAlarmVal;
			if (MainAlarmVal == ALARM)
			{
				Sts->NormalOccuCnt++;		//Alarm 발생 Count 중가.
				if (Sts->NormalOccuCnt >= AUTO_RESET_ALARM_OCCU_CNT) Sts->NormalOccuCnt = AUTO_RESET_ALARM_OCCU_CNT + 10;

				if (DebugCheckFunc(DEBUG_3TH_UDA_AUTO_RESET, DEBUG_2ND_TX_ENABLE))
					fw_dbgf(D_INFO, VT_RED "UDA RESET [%s] Recovery : ALM - [%d]\n" VT_END, strAutoRestPath[Index], Sts->NormalOccuCnt);	 
			}
			else
			{
				if (DebugCheckFunc(DEBUG_3TH_UDA_AUTO_RESET, DEBUG_2ND_TX_ENABLE))
					fw_dbgf(D_INFO, VT_GREEN "UDA RESET [%s] Recovery : Normal\n" VT_END, strAutoRestPath[Index]);	 
			}

		}
		else
		{
			//Nomal 유지 Check
			if (MainAlarmVal == NORMAL)	//2016-07-02	ALARM)
			{
				//2016-06-14	if ( (Sts->NormalContinuTimeCnt++ >= ContinuTimeVal) ||
				//2016-06-14		 ( (Index == AUTO_RESET_INDEX_QRO_LINK_FAIL_ALARM) && (Sts->Normal5MinContinuTimeCnt >= AUTO_RESET_5MIN) ) )		//2016-06-07
				Sts->NormalContinuTimeCnt++;
				Sts->Normal5MinContinuTimeCnt++;
				if ( (Sts->NormalContinuTimeCnt >= AUTO_RESET_30MIN) )//||
					 //( (Index == AUTO_RESET_INDEX_QRO_LINK_FAIL_ALARM) ))//2016-07-01&& (Sts->Normal5MinContinuTimeCnt >= AUTO_RESET_5MIN) ) )		//2016-06-07
				{
					Sts->NormalContinuTimeCnt = AUTO_RESET_30MIN + 10;
				}
			}
			else	//2016-07-02
			{	
				Sts->NormalContinuTimeCnt = 0;	//Normal Clear
			}						
		}

		if (SuppressionAlarmVal == ALARM)
		{
			if (Sts->NormalTimeCnt >= (AUTO_RESET_30MIN+AUTO_RESET_5MIN))
			{
				if ( (Sts->NormalOccuCnt < AUTO_RESET_ALARM_OCCU_CNT) && 
				 	 (Sts->NormalContinuTimeCnt >= AUTO_RESET_30MIN) )
			 	{
					//자동 Reset 기능 Off 상태 35분 이상  후 이상 징후 미감시 _ suppression 해제
					Sts->AutoResetSuppression = DISABLE;

					g_IRoSts->IRoAlm.SuppressionReset_PDAlarm = NORMAL;
					g_IRoSts->IRoAlm.SuppressionReset_DigitalBoard = NORMAL;
					g_IRoSts->IRoAlm.SuppressionReset_LinkFail = NORMAL;

					AutoResetbufferInit(Sts, Sts->currAlarm);

					if (DebugCheckFunc(DEBUG_3TH_UDA_AUTO_RESET, DEBUG_2ND_TX_ENABLE))
						fw_dbgf(D_INFO, VT_GREEN "UDA RESET [%s] Recovery: ALM Clear\n" VT_END, strAutoRestPath[Index]);	
				}
				else
				{
					if (DebugCheckFunc(DEBUG_3TH_UDA_AUTO_RESET, DEBUG_2ND_TX_ENABLE))
						fw_dbgf(D_INFO, VT_RED "UDA RESET [%s] Recovery: Alm Continue\n" VT_END, strAutoRestPath[Index]);
				}					

				//Clear
				Sts->NormalTimeCnt = 0;
				Sts->NormalContinuTimeCnt = 0;
				Sts->Normal5MinContinuTimeCnt = 0;	//2016-06-07
				Sts->NormalOccuCnt = 0;
				
			}
	
		}
		else
		{
			if ((g_IRoSts->IRoAlm.SuppressionReset_PDAlarm == NORMAL) && (g_IRoSts->IRoAlm.SuppressionReset_DigitalBoard == NORMAL) && (g_IRoSts->IRoAlm.SuppressionReset_LinkFail == NORMAL))
			{
				Sts->AutoResetSuppression = DISABLE;

				if (DebugCheckFunc(DEBUG_3TH_UDA_AUTO_RESET, DEBUG_2ND_TX_ENABLE))
					fw_dbgf(D_INFO, VT_GREEN "UDA RESET [%s] : Recovery\n" VT_END, strAutoRestPath[Index]);	 
			}
		}
	}
	else
	{	
		//Normal Counter Clear
		Sts->NormalTimeCnt = 0;
		Sts->NormalContinuTimeCnt = 0;
		Sts->Normal5MinContinuTimeCnt = 0;	//2016-06-07
		Sts->NormalOccuCnt = 0;
	}

}


void AutoResetFuncCheck(INT8U Index, ST_AutoResetMode *Sts)
{
	INT8U  MainAlarmVal = NORMAL;
	INT16U ContinuTimeVal = 0;

	switch(Index)
	{
		case AUTO_RESET_INDEX_PD_ALARM:
			MainAlarmVal = g_IRoSts->IRoAlm.PD0Fail;
			ContinuTimeVal = AUTO_RESET_30MIN;
			if (g_IRoSts->UDAOnOff.AutoResetUsePD == NoAction_Disable)
			{
				AutoResetbufferInit(Sts, NORMAL);
				g_IRoSts->IRoAlm.AutoReset_PDAlarm = NORMAL;
				//g_IRoSts->IRoAlm.SuppressionReset_PDAlarm = Normal;
				return;
			}
			if (g_IRoSts->IRoAlm.AutoReset_PDAlarm == ALARM) Sts->AlarmModeEnter = TRUE;
		break;
		
		case AUTO_RESET_INDEX_DIGITAL_BD_ALARM:
			MainAlarmVal = g_IRoSts->IRoAlm.DigtalBDFail;
			ContinuTimeVal = AUTO_RESET_30MIN;
			if (g_IRoSts->UDAOnOff.AutoResetUseDig == NoAction_Disable)
			{
				AutoResetbufferInit(Sts, NORMAL);
				g_IRoSts->IRoAlm.AutoReset_DigitalBoard = NORMAL;
				//g_IRoSts->IRoAlm.SuppressionReset_DigitalBoard = Normal;
				return;
			}
			if (g_IRoSts->IRoAlm.AutoReset_DigitalBoard == ALARM) Sts->AlarmModeEnter = TRUE;
		break;

		case AUTO_RESET_INDEX_QRO_LINK_FAIL_ALARM:
			//2016-06-07	MainAlarmVal = TreeOwnLinkFailCheck();
			if ( (TreeOwnLinkFailCheck() == ALARM) || (DonorAllLinkFailCheck() == ALARM) )
				MainAlarmVal = ALARM;
			else
				MainAlarmVal = NORMAL;
			//		
			ContinuTimeVal = AUTO_RESET_10MIN;
			if (g_IRoSts->UDAOnOff.AutoResetUseLink == NoAction_Disable)
			{
				AutoResetbufferInit(Sts, NORMAL);
				g_IRoSts->IRoAlm.AutoReset_LinkFail = NORMAL;
				//g_IRoSts->IRoAlm.SuppressionReset_LinkFail = Normal;
				return;
			}			
			if (g_IRoSts->IRoAlm.AutoReset_LinkFail == ALARM) Sts->AlarmModeEnter = TRUE;
		break;

		default:
			return;
	}

	//Alarm Check
	if (Sts->AlarmModeEnter == FALSE)
	{
		if (DebugCheckFunc(DEBUG_3TH_UDA_AUTO_RESET, DEBUG_2ND_TX_ENABLE))
			fw_dbgf(D_INFO, VT_YELLOW "UDA ALM [%s] Alm Check : Time[%d], Alm Occu Cnt[%d], Alm Continue Time[%d], Alm 5Min Continue Time[%d], Alm[%d][%d]\n" VT_END, 
				strAutoRestPath[Index], Sts->AlarmOccuTimeCnt, Sts->AlarmOccuCnt, Sts->AlarmContinuTimeCnt, Sts->Alarm5MinContinuTimeCnt, MainAlarmVal, Sts->currAlarm);		//2016-06-07
	
		if((Sts->AlarmOccuCnt > 0) || (Sts->AlarmContinuTimeCnt > 0) || (Sts->Alarm5MinContinuTimeCnt > 0)) Sts->AlarmOccuTimeCnt++;			//2016-06-07

		if ( (Sts->AlarmOccuTimeCnt >= (AUTO_RESET_30MIN + AUTO_RESET_5MIN)) ||
		     ( (Index == AUTO_RESET_INDEX_QRO_LINK_FAIL_ALARM) && (Sts->Alarm5MinContinuTimeCnt >= AUTO_RESET_5MIN) )) //2017-01-24 tnl (Sts->Alarm5MinContinuTimeCnt >= AUTO_RESET_5MIN)  )		// 2016-06-07		Link Fail 5분 유지 시.
		{
			Sts->AlarmOccuTimeCnt = (AUTO_RESET_30MIN + AUTO_RESET_5MIN) + 10;
		}

		if (Sts->currAlarm != MainAlarmVal) //30분 이내 20회 이상 발생시 체
		{
			Sts->currAlarm = MainAlarmVal;
			
			if (MainAlarmVal == ALARM)
			{
				Sts->AlarmOccuCnt++;		//Alarm 발생 Count 중가.
				if (Sts->AlarmOccuCnt >= AUTO_RESET_ALARM_OCCU_CNT) Sts->AlarmOccuCnt = AUTO_RESET_ALARM_OCCU_CNT + 10;

				if (DebugCheckFunc(DEBUG_3TH_UDA_AUTO_RESET, DEBUG_2ND_TX_ENABLE))
					fw_dbgf(D_INFO, VT_RED "UDA ALM [%s] Alm Check : ALM - [%d]\n" VT_END, strAutoRestPath[Index], Sts->AlarmOccuCnt);	 
			}
			else
			{
				if (DebugCheckFunc(DEBUG_3TH_UDA_AUTO_RESET, DEBUG_2ND_TX_ENABLE))
					fw_dbgf(D_INFO, VT_GREEN "UDA ALM [%s] Alm Check : Normal \n" VT_END, strAutoRestPath[Index]);	 
			}
		}
		//else
		//{
			//Alarm 유지 Check
			if (MainAlarmVal == ALARM)
			{
				//2016-06-14	if ( (Sts->AlarmContinuTimeCnt++ >= ContinuTimeVal) || 
				//2016-06-14	      ( (Index == AUTO_RESET_INDEX_QRO_LINK_FAIL_ALARM) && (Sts->Alarm5MinContinuTimeCnt >= AUTO_RESET_5MIN) ) )		//2016-06-07
				Sts->AlarmContinuTimeCnt++;
				Sts->Alarm5MinContinuTimeCnt++;
				if ( (Sts->AlarmContinuTimeCnt >= ContinuTimeVal) || 
				      ( (Index == AUTO_RESET_INDEX_QRO_LINK_FAIL_ALARM) && (Sts->Alarm5MinContinuTimeCnt >= AUTO_RESET_5MIN) ) )		//2016-06-07				
				{
					Sts->AlarmContinuTimeCnt = ContinuTimeVal + 10;
				}
			}
		//}

		// Alarm 30Min Check Result
		if (Sts->AlarmOccuTimeCnt >= (AUTO_RESET_30MIN + AUTO_RESET_5MIN)) 
		{
			if ( (Sts->AlarmOccuCnt >= AUTO_RESET_ALARM_OCCU_CNT) || 
				 (Sts->AlarmContinuTimeCnt >= ContinuTimeVal) ||
				 ( (Index == AUTO_RESET_INDEX_QRO_LINK_FAIL_ALARM) && (Sts->Alarm5MinContinuTimeCnt >= AUTO_RESET_5MIN) ) )				//2016-06-07
			{
				switch(Index)
				{
					case AUTO_RESET_INDEX_PD_ALARM:
						if (g_IRoSts->IRoAlm.PD0LowerLmt == NORMAL)
						{
							g_IRoSts->IRoAlm.AutoReset_PDAlarm = ALARM;
							Sts->AlarmModeEnter = TRUE;
						}
					break;
					
					case AUTO_RESET_INDEX_DIGITAL_BD_ALARM:
						if (g_IRoSts->IRoAlm.PD0LowerLmt == NORMAL)
						{
							g_IRoSts->IRoAlm.AutoReset_DigitalBoard = ALARM;
							Sts->AlarmModeEnter = TRUE;
						}
					break;

					case AUTO_RESET_INDEX_QRO_LINK_FAIL_ALARM:
						if (g_IRoSts->IRoAlm.PD0LowerLmt == NORMAL)
						{
							g_IRoSts->IRoAlm.AutoReset_LinkFail = ALARM;
							Sts->AlarmModeEnter = TRUE;
						}
					break;
				}		

				if (g_IRoSts->IRoAlm.PD0LowerLmt == NORMAL)
				{
					if (DebugCheckFunc(DEBUG_3TH_UDA_AUTO_RESET, DEBUG_2ND_TX_ENABLE))
						fw_dbgf(D_INFO, VT_RED "UDA ALM [%s] Alm Check : Alarm \n" VT_END, strAutoRestPath[Index]);
				}
				else
				{
					if (DebugCheckFunc(DEBUG_3TH_UDA_AUTO_RESET, DEBUG_2ND_TX_ENABLE))
						fw_dbgf(D_INFO, VT_GREEN "UDA ALM [%s] Alm Check : PD Lmt Normal \n" VT_END, strAutoRestPath[Index]);
				}
			}
			else
			{
				if (DebugCheckFunc(DEBUG_3TH_UDA_AUTO_RESET, DEBUG_2ND_TX_ENABLE))
					fw_dbgf(D_INFO, VT_GREEN "UDA ALM [%s] Alm Check : 30M,10M Clear Alm \n" VT_END, strAutoRestPath[Index]);
			}
			
			//Clear
			Sts->AlarmOccuTimeCnt = 0;
			Sts->AlarmContinuTimeCnt = 0;
			Sts->Alarm5MinContinuTimeCnt = 0;		//2016-06-07
			Sts->AlarmOccuCnt = 0;
		}
	}
	else
	{
		//Clear
		Sts->AlarmOccuTimeCnt = 0;
		Sts->AlarmContinuTimeCnt = 0;
		Sts->Alarm5MinContinuTimeCnt = 0;		//2016-06-07
		Sts->AlarmOccuCnt = 0;
	}

	//Recovery Check
	if (Sts->AlarmModeEnter == TRUE)  
	{
		if (DebugCheckFunc(DEBUG_3TH_UDA_AUTO_RESET, DEBUG_2ND_TX_ENABLE))
			fw_dbgf(D_INFO, VT_CYAN "UDA ALM [%s] Recovery : Time[%d], Alm Occu Cnt[%d], Alm Continue Time[%d], Alm 5Min Continue Time[%d], Alm[%d][%d]\n" VT_END, 
				strAutoRestPath[Index], Sts->NormalTimeCnt, Sts->NormalOccuCnt, Sts->NormalContinuTimeCnt, Sts->Normal5MinContinuTimeCnt, MainAlarmVal, Sts->NormalcurrAlarm);		//2016-06-07

		Sts->NormalTimeCnt++;		//30 Min Check Time Counter
		if (Sts->NormalTimeCnt >= (AUTO_RESET_30MIN + AUTO_RESET_5MIN)) Sts->NormalTimeCnt = AUTO_RESET_30MIN + AUTO_RESET_5MIN + 10;

		//Alarm Occu Check
		if (Sts->NormalcurrAlarm != MainAlarmVal)		
		{
			Sts->NormalcurrAlarm = MainAlarmVal;
			//30분 이내 20회 이상 발생시 체
					
			if (MainAlarmVal == ALARM)
			{
				Sts->NormalOccuCnt++;		//Alarm 발생 Count 중가.

				if (Sts->NormalOccuCnt >= AUTO_RESET_ALARM_OCCU_CNT) Sts->NormalOccuCnt = AUTO_RESET_ALARM_OCCU_CNT + 10;

				
				if (DebugCheckFunc(DEBUG_3TH_UDA_AUTO_RESET, DEBUG_2ND_TX_ENABLE))
					fw_dbgf(D_INFO, VT_RED "UDA ALM [%s] Recovery: ALM - [%d]\n" VT_END, strAutoRestPath[Index],Sts->NormalOccuCnt);	
			}
			else
			{
				if (DebugCheckFunc(DEBUG_3TH_UDA_AUTO_RESET, DEBUG_2ND_TX_ENABLE))
					fw_dbgf(D_INFO, VT_GREEN "UDA ALM [%s] Recovery: Normal\n" VT_END, strAutoRestPath[Index]);
			}
		}
		
		//Alarm 유지 Check
		if (MainAlarmVal == ALARM) 
		{
			//2016-06-14	if ( (Sts->NormalContinuTimeCnt++ >= ContinuTimeVal) ||
			//2016-06-14		 ( (Index == AUTO_RESET_INDEX_QRO_LINK_FAIL_ALARM) && (Sts->Normal5MinContinuTimeCnt >= AUTO_RESET_5MIN) ) )//2016-06-07
			Sts->NormalContinuTimeCnt++;
			Sts->Normal5MinContinuTimeCnt++;
			if ( (Sts->NormalContinuTimeCnt >= ContinuTimeVal) ||
				 ( (Index == AUTO_RESET_INDEX_QRO_LINK_FAIL_ALARM) && (Sts->Normal5MinContinuTimeCnt >= AUTO_RESET_5MIN) ) )//2016-06-07			
			{
				Sts->NormalContinuTimeCnt = ContinuTimeVal + 10;
			}
		}

		// Recovery 30Min Check Result
		if (Sts->NormalTimeCnt >= (AUTO_RESET_30MIN + AUTO_RESET_5MIN))
		{
			if ( (Sts->NormalOccuCnt < AUTO_RESET_ALARM_OCCU_CNT) && 
				 (Sts->NormalContinuTimeCnt < ContinuTimeVal) )						//NormalContinuTimeCnt : 복구 동작시 Alarm 발생 시간.
			{
				//Normal Recovery

				switch(Index)
				{
					case AUTO_RESET_INDEX_PD_ALARM:
					g_IRoSts->IRoAlm.AutoReset_PDAlarm = NORMAL;
					break;

					case AUTO_RESET_INDEX_DIGITAL_BD_ALARM:
					g_IRoSts->IRoAlm.AutoReset_DigitalBoard = NORMAL;
					break;

					case AUTO_RESET_INDEX_QRO_LINK_FAIL_ALARM:
					g_IRoSts->IRoAlm.AutoReset_LinkFail = NORMAL;
					break;
				}	
				AutoResetbufferInit(Sts, Sts->currAlarm);

				if (DebugCheckFunc(DEBUG_3TH_UDA_AUTO_RESET, DEBUG_2ND_TX_ENABLE))
					fw_dbgf(D_INFO, VT_GREEN "UDA ALM [%s] Recovery: Alm Clear\n" VT_END, strAutoRestPath[Index]);

			}
			else
			{
				if (DebugCheckFunc(DEBUG_3TH_UDA_AUTO_RESET, DEBUG_2ND_TX_ENABLE))
					fw_dbgf(D_INFO, VT_RED "UDA ALM [%s] Recovery: Alm Continue\n" VT_END, strAutoRestPath[Index]);
			}
			
			//Clear
			Sts->NormalTimeCnt = 0;
			Sts->NormalContinuTimeCnt = 0;
			Sts->Normal5MinContinuTimeCnt = 0;	//2016-06-07
			Sts->NormalOccuCnt = 0;
		}

	}
	else
	{	
		//Clear
		Sts->NormalTimeCnt = 0;
		Sts->NormalContinuTimeCnt = 0;
		Sts->Normal5MinContinuTimeCnt = 0;	//2016-06-07
		Sts->NormalOccuCnt = 0;
	}
}
////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////
#endif
#if 1
////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////
// Rvs Spurious PayLoadOnOff
////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////
#ifdef NEVER
const char *strPayloadPath[] = {
	"3G_S ",			
	"L21_S",			
	"4TH_S",			
	"3G_M ",			
	"L21_M",			
	"4TH_M",			
};
#endif /* NEVER */
const char *strPayloadPath[] = {
	"3G_S       ",			
	"2G_S       ",			
	"LTE08_S    ",			
	"LTE18_S    ",			
	"LTE21_S    ",			
	"LTE26_20M_S",		
	"LTE26_10M_S",		
	"Reservd_S  ",		
	"3G_M       ",			
	"2G_M       ",			
	"LTE08_M    ",			
	"LTE18_M    ",			
	"LTE21_M    ",			
	"LTE26_20M_M",		
	"LTE26_10M_M",		
	"Reserved_M ",		
};


void RvsSpuriousSuppressionBufferClear(INT8U UserCtrl)	//2018-08-26 2018 PNCR		//2018-05-29 2018 PNCR		//2018-04-18 Rvs Spurios Suppersion
{
	g_SysSts->AmpSts.currRvsSpuriousAlm = NORMAL;				
	g_SysSts->AmpSts.RvsSpuriousAlmCnt = 0;						
	g_SysSts->AmpSts.RvsSpuriousAlmStart = FALSE;				
	g_SysSts->AmpSts.RvsSpuriousSuppression120MinAlmCnt = 0;		
//2018-08-26 2018 PNCR	g_SysSts->AmpSts.RvsSpuriousSuppression30MinNorCnt = 0;		

	//2018-08-26 2018 PNCR
	if (UserCtrl == TRUE) g_IRoSts->IRoAlm.SuppressionReset_RvsSpurious = NORMAL;
}

	
void RvsDigPwrPayloadOffBufferClear(INT8U Path)
{
	g_SysSts->AmpSts.CurrRvsDigPwr[Path] = -1000;				// -100 dBm
	g_SysSts->AmpSts.RvsDigPwrOffCnt[Path] = 0;
	g_SysSts->AmpSts.RvsDigPwrOnCnt[Path] = 0;
	g_SysSts->AmpSts.RvsDigPwrPayLoadOffFlag[Path] = FALSE;

#if 0

	if (PayloadAmpUseFlagReturnFunc(Path) == SET)
	{
		//Payload Default ON
		BitRst(g_SysSts->OduSts.PayloadOnOff.Data[1], Path);
		BitRst(g_IRoSts->RvsSpuriousPayloadUse.PayLoadOff.Data[1], Path);
	}
	
#endif
}

void RvsDigPwrPayloadOff(INT8U PayLoadPath)
{
	INT16S RvsDigPwrVal = 0;
	INT16S RvsAmpPwrVal = 0;
	INT8U  RecoverPwrChkFlag = 0;	
	INT8U  CWOnVal = 0;

	//-45dBm 미만시 초기화.
	// Path = Amp Index

	if ( (g_IRoSts->OpticChangeOverOnOff != OSM_NO_CHANGOVER) ||
		 (g_IRoSts->RvsSpuriousPayLoadOnOff == NoAction_Disable) ||
		 (PayloadAmpUseFlagReturnFunc(PayLoadPath) != SET) )
	{
		//Init
		RvsDigPwrPayloadOffBufferClear(PayLoadPath);
		return;
	}

	switch(PayLoadPath)
	{
		case PAYLOAD_3G_S:		
			RvsDigPwrVal = RvsDigInPwrCal((INT8S *)&g_IRoSts->Rvs0DigInPwr.Wcdma[0]);
			RvsAmpPwrVal = RvsDigInPwrCal((INT8S *)&g_IRoSts->Rvs0InPwr.WLte21_S[0]);
			if (g_IRoSts->CWOnOff_3G_S == ENABLE) CWOnVal = ENABLE;
			else								  CWOnVal = DISABLE;
		break;
		case PAYLOAD_2G_S:		
			RvsDigPwrVal = RvsDigInPwrCal((INT8S *)&g_IRoSts->Rvs0DigInPwr.Cdma[0]);
			RvsAmpPwrVal = RvsDigInPwrCal((INT8S *)&g_IRoSts->Rvs0InPwr._2G_Lte08_S[0]);
			if (g_IRoSts->CWOnOff_3G_S == ENABLE) CWOnVal = ENABLE;
			else								  CWOnVal = DISABLE;
		break;		
		case PAYLOAD_LTE08_S:		
			RvsDigPwrVal = RvsDigInPwrCal((INT8S *)&g_IRoSts->Rvs0DigInPwr.Lte08[0]);
			RvsAmpPwrVal = RvsDigInPwrCal((INT8S *)&g_IRoSts->Rvs0InPwr._2G_Lte08_S[0]);
			if (g_IRoSts->CWOnOff_Lte08_S == ENABLE) CWOnVal = ENABLE;
			else									 CWOnVal = DISABLE;
		break;		
		case PAYLOAD_LTE18_S:		
			RvsDigPwrVal = RvsDigInPwrCal((INT8S *)&g_IRoSts->Rvs0DigInPwr.Lte18[0]);
			RvsAmpPwrVal = RvsDigInPwrCal((INT8S *)&g_IRoSts->Rvs0InPwr.Lte18_S[0]);
			if (g_IRoSts->CWOnOff_Lte18_S == ENABLE) CWOnVal = ENABLE;
			else									 CWOnVal = DISABLE;
		break;		
		case PAYLOAD_LTE21_S:		
			RvsDigPwrVal = RvsDigInPwrCal((INT8S *)&g_IRoSts->Rvs0DigInPwr.Lte21[0]);
			RvsAmpPwrVal = RvsDigInPwrCal((INT8S *)&g_IRoSts->Rvs0InPwr.WLte21_S[0]);
			if (g_IRoSts->CWOnOff_Lte21_S == ENABLE) CWOnVal = ENABLE;
			else									 CWOnVal = DISABLE;
		break;
		case PAYLOAD_LTE26_20M_S:		
			RvsDigPwrVal = RvsDigInPwrCal((INT8S *)&g_IRoSts->Rvs0DigInPwr.Lte26_20M[0]);		
			RvsAmpPwrVal = RvsDigInPwrCal((INT8S *)&g_IRoSts->Rvs0InPwr.Lte26_20M_S[0]);
			CWOnVal = g_IRoSts->CWOnOff_Lte26_20M_S;
		break;
		case PAYLOAD_LTE26_10M_S:		
			RvsDigPwrVal = RvsDigInPwrCal((INT8S *)&g_IRoSts->Rvs0DigInPwr.Lte26_10M[0]);				//2017-01-24 tnl	
			RvsAmpPwrVal = RvsDigInPwrCal((INT8S *)&g_IRoSts->Rvs1InPwr.Lte26_10M_S[0]);
			CWOnVal = g_IRoSts->CWOnOff_Lte26_10M_S;													//2017-01-24 tnl
		break;

		case PAYLOAD_3G_M:		
			RvsDigPwrVal = RvsDigInPwrCal((INT8S *)&g_IRoSts->Rvs1DigInPwr.Wcdma[0]);
			RvsAmpPwrVal = RvsDigInPwrCal((INT8S *)&g_IRoSts->Rvs0InPwr.WLte21_M[0]);
			if (g_IRoSts->CWOnOff_3G_M == ENABLE) CWOnVal = ENABLE;
			else								  CWOnVal = DISABLE;
		break;
#ifdef NEVER
		case PAYLOAD_2G_M:		
			RvsDigPwrVal = RvsDigInPwrCal((INT8S *)&g_IRoSts->Rvs1DigInPwr.Cdma[0]);
			RvsAmpPwrVal = RvsDigInPwrCal((INT8S *)&g_IRoSts->Rvs0InPwr.Lte08_M[0]);
			if (g_IRoSts->CWOnOff_3G_M == ENABLE) CWOnVal = ENABLE;
			else								  CWOnVal = DISABLE;
		break;		
#endif /* NEVER */
		case PAYLOAD_LTE08_M:		
			RvsDigPwrVal = RvsDigInPwrCal((INT8S *)&g_IRoSts->Rvs1DigInPwr.Lte08[0]);
			RvsAmpPwrVal = RvsDigInPwrCal((INT8S *)&g_IRoSts->Rvs0InPwr.Lte08_M[0]);
			if (g_IRoSts->CWOnOff_Lte08_M == ENABLE) CWOnVal = ENABLE;
			else									 CWOnVal = DISABLE;
		break;		
		case PAYLOAD_LTE18_M:		
			RvsDigPwrVal = RvsDigInPwrCal((INT8S *)&g_IRoSts->Rvs1DigInPwr.Lte18[0]);
			RvsAmpPwrVal = RvsDigInPwrCal((INT8S *)&g_IRoSts->Rvs0InPwr.Lte18_M[0]);
			if (g_IRoSts->CWOnOff_Lte18_M == ENABLE) CWOnVal = ENABLE;
			else									 CWOnVal = DISABLE;
		break;		
		case PAYLOAD_LTE21_M:		
			RvsDigPwrVal = RvsDigInPwrCal((INT8S *)&g_IRoSts->Rvs1DigInPwr.Lte21[0]);
			RvsAmpPwrVal = RvsDigInPwrCal((INT8S *)&g_IRoSts->Rvs0InPwr.WLte21_M[0]);
			if (g_IRoSts->CWOnOff_Lte21_M == ENABLE) CWOnVal = ENABLE;
			else									 CWOnVal = DISABLE;
		break;
		case PAYLOAD_LTE26_20M_M:		
			RvsDigPwrVal = RvsDigInPwrCal((INT8S *)&g_IRoSts->Rvs1DigInPwr.Lte26_20M[0]);		
			RvsAmpPwrVal = RvsDigInPwrCal((INT8S *)&g_IRoSts->Rvs0InPwr.Lte26_20M_M[0]);
			CWOnVal = g_IRoSts->CWOnOff_Lte26_20M_M;
		break;
		case PAYLOAD_LTE26_10M_M:		
			RvsDigPwrVal = RvsDigInPwrCal((INT8S *)&g_IRoSts->Rvs1DigInPwr.Lte26_10M[0]);			//2017-01-24 tnl
			RvsAmpPwrVal = RvsDigInPwrCal((INT8S *)&g_IRoSts->Rvs1InPwr.Lte26_10M_M[0]);
			CWOnVal = g_IRoSts->CWOnOff_Lte26_10M_M;												//2017-01-24 tnl
		break;

		default:
			return;
	}

	if ( CWOnVal == ENABLE ) 
	 {
		//Init
		///RvsDigPwrPayloadOffBufferClear(Path);
		return;
	 }

	if (DebugCheckFunc(DEBUG_3TH_RVS_PAYLOAD, DEBUG_2ND_TX_ENABLE))
	{
		fw_dbgf(D_INFO, VT_GREEN "PayLoadPath[%s]: RvsDigPwr[%d][%d]Ref[%d],  RvsAmpInPwr[%d], OnCnt[%d], OffCnt[%d], Flag[%d] D[0x%x]\n" VT_END, 
				strPayloadPath[PayLoadPath], RvsDigPwrVal, g_SysSts->AmpSts.CurrRvsDigPwr[PayLoadPath], g_SysSts->AmpSts.RvsDigPwrPayloadOffRefVal[PayLoadPath], RvsAmpPwrVal,
				g_SysSts->AmpSts.RvsDigPwrOnCnt[PayLoadPath], g_SysSts->AmpSts.RvsDigPwrOffCnt[PayLoadPath], 
				g_SysSts->AmpSts.RvsDigPwrPayLoadOffFlag[PayLoadPath], g_SysSts->OduSts.PayloadOnOff.Data[1]);
	}


	if ( (RvsDigPwrVal >= (g_SysSts->AmpSts.CurrRvsDigPwr[PayLoadPath] - 30)) && 
		 (RvsDigPwrVal <= (g_SysSts->AmpSts.CurrRvsDigPwr[PayLoadPath] + 30)) && 
		 (RvsDigPwrVal >= -350) )	//-200) )		//2017-01-24
	{
		if (DebugCheckFunc(DEBUG_3TH_RVS_PAYLOAD, DEBUG_2ND_TX_ENABLE))
			fw_dbgf(D_INFO, VT_RED "PayLoadPath[%s] : Pwr Continu\n" VT_END, strPayloadPath[PayLoadPath]);
	
		//동일 power(+-3dB)를 10분간 유지 체크 
		//2020-06-19 20pncr	if (g_SysSts->AmpSts.RvsDigPwrOffCnt[PayLoadPath]++ >= AUTO_RESET_10MIN)
		if (((g_SysSts->AmpSts.CurrRvsDigPwr[PayLoadPath] - 30) -400) > RvsAmpPwrVal)
		{
			if (g_SysSts->AmpSts.RvsDigPwrOffCnt[PayLoadPath]++ >= AUTO_RESET_10MIN)
			{
#ifdef NEVER	//2020-06-19 20pncr	
				if (((g_SysSts->AmpSts.CurrRvsDigPwr[PayLoadPath] - 30) -400) > RvsAmpPwrVal)
				{

				}
				else
				{
					goto NO_PALYLOAD_CTRL;
				}
#endif /* NEVER */
			
				//2018-04-18 Rvs Spurios Suppersion	if (g_IRoSts->RvsSpuriousPayLoadOnOff == Reset_Enable)
				//2018-04-18 Rvs Spurios Suppersion, supprsion알람중에는 Payload 동작 하지 않음.
				//2018-08-26 2018 PNCR 3회 uda 동작 하지 않음 
				if ((g_IRoSts->RvsSpuriousPayLoadOnOff == Reset_Enable) && (g_IRoSts->IRoAlm.SuppressionReset_RvsSpurious == NORMAL) && (g_SysSts->AmpSts.RvsSpuriousAlmCnt <= 3))	//2018-05-29 2018 PNCR		//2018-04-18 Rvs Spurios Suppersion, supprsion알람중에는 Payload 동작 하지 않음.
				{
					//PayLoadOff		//2017-01-24
					switch(PayLoadPath)		// 3G Mimo ???
					{
						//2017-01-24 tnl default:
						//2017-01-24 tnl 	BitSet(g_SysSts->OduSts.PayloadOnOff.Data[1], PayLoadPath);
						//2017-01-24 tnl 	BitSet(g_IRoSts->RvsSpuriousPayloadUse.PayLoadOff.Data[1], PayLoadPath);
						//2017-01-24 tnl break;

						case PAYLOAD_3G_S:		
						case PAYLOAD_2G_S:		
						case PAYLOAD_LTE08_S:		
						case PAYLOAD_LTE18_S:		
						case PAYLOAD_LTE21_S:		
						case PAYLOAD_LTE26_20M_S:		
						case PAYLOAD_LTE26_10M_S:	
							BitSet(g_SysSts->OduSts.PayloadOnOff.Data[0], PayLoadPath);
							BitSet(g_IRoSts->RvsSpuriousPayloadUse.PayLoadOff.Data[0], PayLoadPath);
						break;

						case PAYLOAD_3G_M:		
						//case PAYLOAD_2G_M:		
						case PAYLOAD_LTE08_M:		
						case PAYLOAD_LTE18_M:		
						case PAYLOAD_LTE21_M:		
						case PAYLOAD_LTE26_20M_M:		
						case PAYLOAD_LTE26_10M_M:		
							BitSet(g_SysSts->OduSts.PayloadOnOff.Data[1], (PayLoadPath-PAYLOAD_3G_M));
							BitSet(g_IRoSts->RvsSpuriousPayloadUse.PayLoadOff.Data[1], (PayLoadPath-PAYLOAD_3G_M));
						break;					
					}
						g_SysSts->AmpSts.RvsDigPwrPayLoadOffFlag[PayLoadPath] = TRUE;	//2018-08-26 2018 PNCR	
				}
				else	//2020-06-18 20pncr
				{
					if ((g_IRoSts->RvsSpuriousPayLoadOnOff == Alarm_Enable) && (g_IRoSts->IRoAlm.SuppressionReset_RvsSpurious == NORMAL) && (g_SysSts->AmpSts.RvsSpuriousAlmCnt <= 3))	
					{
						g_SysSts->AmpSts.RvsDigPwrPayLoadOffFlag[PayLoadPath] = TRUE;	
					}	
				}

				g_SysSts->AmpSts.RvsDigPwrPayloadOffRefVal[PayLoadPath] = g_SysSts->AmpSts.CurrRvsDigPwr[PayLoadPath];
	
				//2018-08-26 2018 PNCR	g_SysSts->AmpSts.RvsDigPwrPayLoadOffFlag[PayLoadPath] = TRUE;
	//2020-06-19	NO_PALYLOAD_CTRL:

				g_SysSts->AmpSts.RvsDigPwrOffCnt[PayLoadPath] = 0;//(10*60) + 1;
				g_SysSts->AmpSts.RvsDigPwrOnCnt[PayLoadPath] = 0;
			}
		}
		else	//2020-06-19 20pncr
		{
			g_SysSts->AmpSts.RvsDigPwrOffCnt[PayLoadPath] = 0;//(10*60) + 1;
			g_SysSts->AmpSts.RvsDigPwrOnCnt[PayLoadPath] = 0;
		}
	}
	else
	{
		if (DebugCheckFunc(DEBUG_3TH_RVS_PAYLOAD, DEBUG_2ND_TX_ENABLE))
			fw_dbgf(D_INFO, VT_RED "PayLoadPath[%s] : Pwr Change\n" VT_END, strPayloadPath[PayLoadPath]);

		if (RvsDigPwrVal < -350) g_SysSts->AmpSts.CurrRvsDigPwr[PayLoadPath] = -1000;			//2017-03-08 -20dBm -> -35dBm
		else 					 g_SysSts->AmpSts.CurrRvsDigPwr[PayLoadPath] = RvsDigPwrVal;

		//동일 power 유지 Count Clear
		g_SysSts->AmpSts.RvsDigPwrOffCnt[PayLoadPath] = 0;
	}


	// 복구 
	if ((g_SysSts->AmpSts.RvsDigPwrPayloadOffRefVal[PayLoadPath] - 30) > RvsDigPwrVal)
	{
		RecoverPwrChkFlag = TRUE;
	}
	else
	{
		RecoverPwrChkFlag = FALSE;
	}

	//1분 이상 유지시 		체크 ????
	//2018-08-26 	-200 -> -350 
	if ( (g_SysSts->AmpSts.RvsDigPwrPayLoadOffFlag[PayLoadPath] == TRUE) && (RvsDigPwrVal < -350) && (RecoverPwrChkFlag == TRUE))
	{
		//PayLoadOn
		if (g_SysSts->AmpSts.RvsDigPwrOnCnt[PayLoadPath]++ >= 60) 
		{
			//2018-04-18 Rvs Spurios Suppersion	if (g_IRoSts->RvsSpuriousPayLoadOnOff == Reset_Enable)
			//2018-04-18 Rvs Spurios Suppersion, supprsion알람중에는 Payload 동작 하지 않음.
			//2018-08-26 2018 PNCR 3회 uda 동작 하지 않음
			if ((g_IRoSts->RvsSpuriousPayLoadOnOff == Reset_Enable) && (g_IRoSts->IRoAlm.SuppressionReset_RvsSpurious == NORMAL) && (g_SysSts->AmpSts.RvsSpuriousAlmCnt <= 3))	//2018-05-29 2018 PNCR		////2018-04-18 Rvs Spurios Suppersion, supprsion알람중에는 Payload 동작 하지 않음.2018-03-08 Rvs Spurios Suppersion, supprsion알람중에는 Payload 동작 하지 않음.
			{
				switch(PayLoadPath)
				{
					case PAYLOAD_3G_S:		
					case PAYLOAD_2G_S:		
					case PAYLOAD_LTE08_S:		
					case PAYLOAD_LTE18_S:		
					case PAYLOAD_LTE21_S:		
					case PAYLOAD_LTE26_20M_S:		
					case PAYLOAD_LTE26_10M_S:	
						BitRst(g_SysSts->OduSts.PayloadOnOff.Data[0], PayLoadPath);
						BitRst(g_IRoSts->RvsSpuriousPayloadUse.PayLoadOff.Data[0], PayLoadPath);
					break;

					case PAYLOAD_3G_M:		
					case PAYLOAD_LTE08_M:		
					case PAYLOAD_LTE18_M:		
					case PAYLOAD_LTE21_M:		
					case PAYLOAD_LTE26_20M_M:		
					case PAYLOAD_LTE26_10M_M:		
						BitRst(g_SysSts->OduSts.PayloadOnOff.Data[1], (PayLoadPath-PAYLOAD_3G_M));
						BitRst(g_IRoSts->RvsSpuriousPayloadUse.PayLoadOff.Data[1], (PayLoadPath-PAYLOAD_3G_M));
					break;

					default:
						return;
				}

			
				switch(PayLoadPath)
				{
					default:
					break;
				}
				g_SysSts->AmpSts.RvsDigPwrPayLoadOffFlag[PayLoadPath] = FALSE;		//2018-08-26 2018 PNCR
			}
			else	//2020-06-18 20pncr
			{
				if ((g_IRoSts->RvsSpuriousPayLoadOnOff == Alarm_Enable) && (g_IRoSts->IRoAlm.SuppressionReset_RvsSpurious == NORMAL) && (g_SysSts->AmpSts.RvsSpuriousAlmCnt <= 3))	
				{
					g_SysSts->AmpSts.RvsDigPwrPayLoadOffFlag[PayLoadPath] = FALSE;	
				}	
			}
			g_SysSts->AmpSts.RvsDigPwrOnCnt[PayLoadPath] = 0;
			//2018-08-26 2018 PNCR	g_SysSts->AmpSts.RvsDigPwrPayLoadOffFlag[PayLoadPath] = FALSE;			
		}
	}
	else //2020-06-19 20pncr	if (g_SysSts->AmpSts.RvsDigPwrPayLoadOffFlag[PayLoadPath] != TRUE)
	{
		g_SysSts->AmpSts.RvsDigPwrOnCnt[PayLoadPath] = 0;
	}
}
#endif

//2016-08-24
#define FAN_ALM_5MIN_CNT						(5*60)		//(5*60)*1Sec
#define FAN_ALM_CONTINUE_CNT					30		//30*1Sec
#define FAN_NORMAL_CONTINUE_CNT					10		//10*1Sec
#define FAN_ALM_AMP_TEMP_80C					80		//2021-09-24	//2021-03-23	//80'C
#define FAN_ALM_AMP_TEMP_70C					70		//2021-09-24	//2021-03-23	70'C

#define FAN_ALM_PAYLOAD_INT						0
#define FAN_ALM_PAYLOAD_FAN_ALM_30SEC			1
#define FAN_ALM_PAYLOAD_LTE21_OFF_5MIN_WAIT		2
#define FAN_ALM_PAYLOAD_LTE26_10M_OFF_5MIN_WAIT	3
#define FAN_ALM_PAYLOAD_LTE26_20M_OFF_5MIN_WAIT	4
#define FAN_ALM_PAYLOAD_RECOVERY				5

#ifdef NEVER	//2021-09-24	//2021-03-23
INT8U Amp80CTempCheck(INT8U PathType)
{
	INT8U Ret = FALSE;
	
	switch(PathType)
	{
		case DTU_SISO:
			if ((AmpUseFlagReturnFunc(PAU_WLTE21_S_INX) == _USE) 	&& (g_IRoSts->ModuleTemp[PAU_WLTE21_S_INX] 		>= FAN_ALM_AMP_TEMP)) Ret = TRUE;
			if ((AmpUseFlagReturnFunc(PAU_2G_LTE08_S_INX) == _USE) 	&& (g_IRoSts->ModuleTemp[PAU_2G_LTE08_S_INX] 	>= FAN_ALM_AMP_TEMP)) Ret = TRUE;
			if ((AmpUseFlagReturnFunc(PAU_LTE18_S_INX) == _USE) 	&& (g_IRoSts->ModuleTemp[PAU_LTE18_S_INX] 		>= FAN_ALM_AMP_TEMP)) Ret = TRUE;
			if ((AmpUseFlagReturnFunc(PAU_LTE26_S_INX) == _USE) 	&& (g_IRoSts->ModuleTemp[PAU_LTE26_S_INX] 		>= FAN_ALM_AMP_TEMP)) Ret = TRUE;
		break;

		case DTU_MIMO:
			if ((AmpUseFlagReturnFunc(PAU_WLTE21_M_INX) == _USE) 	&& (g_IRoSts->ModuleTemp[PAU_WLTE21_M_INX] 		>= FAN_ALM_AMP_TEMP)) Ret = TRUE;
			if ((AmpUseFlagReturnFunc(PAU_LTE08_M_INX) == _USE) 	&& (g_IRoSts->ModuleTemp[PAU_LTE08_M_INX] 		>= FAN_ALM_AMP_TEMP)) Ret = TRUE;
			if ((AmpUseFlagReturnFunc(PAU_LTE18_M_INX) == _USE) 	&& (g_IRoSts->ModuleTemp[PAU_LTE18_M_INX] 		>= FAN_ALM_AMP_TEMP)) Ret = TRUE;
			if ((AmpUseFlagReturnFunc(PAU_LTE26_M_INX) == _USE) 	&& (g_IRoSts->ModuleTemp[PAU_LTE26_M_INX] 		>= FAN_ALM_AMP_TEMP)) Ret = TRUE;
		break;
		
		default:
		return FALSE;
	}

	return Ret;
}
#else

INT8U AmpCTempCheck(INT8U PathType, INT8S LmtTemp)	//2021-09-24	//2021-03-23
{
	INT8U Ret = FALSE;
	
	switch(PathType)
	{
		case DTU_SISO:
			if ((AmpUseFlagReturnFunc(PAU_WLTE21_S_INX) == _USE) 	&& (g_IRoSts->ModuleTemp[PAU_WLTE21_S_INX] 		>= LmtTemp)) Ret = TRUE;
			if ((AmpUseFlagReturnFunc(PAU_2G_LTE08_S_INX) == _USE) 	&& (g_IRoSts->ModuleTemp[PAU_2G_LTE08_S_INX] 	>= LmtTemp)) Ret = TRUE;
			if ((AmpUseFlagReturnFunc(PAU_LTE18_S_INX) == _USE) 	&& (g_IRoSts->ModuleTemp[PAU_LTE18_S_INX] 		>= LmtTemp)) Ret = TRUE;
			if ((AmpUseFlagReturnFunc(PAU_LTE26_S_INX) == _USE) 	&& (g_IRoSts->ModuleTemp[PAU_LTE26_S_INX] 		>= LmtTemp)) Ret = TRUE;
		break;

		case DTU_MIMO:
			if ((AmpUseFlagReturnFunc(PAU_WLTE21_M_INX) == _USE) 	&& (g_IRoSts->ModuleTemp[PAU_WLTE21_M_INX] 		>= LmtTemp)) Ret = TRUE;
			if ((AmpUseFlagReturnFunc(PAU_LTE08_M_INX) == _USE) 	&& (g_IRoSts->ModuleTemp[PAU_LTE08_M_INX] 		>= LmtTemp)) Ret = TRUE;
			if ((AmpUseFlagReturnFunc(PAU_LTE18_M_INX) == _USE) 	&& (g_IRoSts->ModuleTemp[PAU_LTE18_M_INX] 		>= LmtTemp)) Ret = TRUE;
			if ((AmpUseFlagReturnFunc(PAU_LTE26_M_INX) == _USE) 	&& (g_IRoSts->ModuleTemp[PAU_LTE26_M_INX] 		>= LmtTemp)) Ret = TRUE;
		break;
		
		default:
		return FALSE;
	}

	return Ret;
}
#endif /* NEVER */

void FanAlmPayLoadOffBufferClear(INT8U PathType)
{
	g_SysSts->AlmSts.FanAlmPayloadAlmCnt[PathType] = 0x00;		//Clear
	g_SysSts->AlmSts.FanAlmPayloadNormalCnt[PathType] = 0x00;	//Normal Clear
}

void FanAlmPayLoadOffCtrlFunc(INT8U PathType, INT8U *Step)
{
	INT8U ExtFanAlm = NORMAL;
	INT8U Lte21Use = _UNUSE;
	INT8U Lte26Use = _UNUSE;


	if (Step == NULL)
	{	
		//fw_dbgf(D_INFO, VT_GREEN "Step NULL\n" VT_END); 
		return;
	}

	if (!TimeOverCheck(TimerFanAlmPayLoadOffCtrl_S + PathType)) return;		

	TimerRegist((TimerFanAlmPayLoadOffCtrl_S + PathType), Time1Sec);	

	switch(PathType)
	{
		case DTU_SISO:
			if (g_SysSts->OduSts.Odu_FirstRecive[DTU_SISO] != TRUE) return;
			ExtFanAlm = NORMAL;
			if (g_IRoSts->DtuFanAlm[0] == ALARM) ExtFanAlm = ALARM;	// SISO Ext1
			if (g_IRoSts->DtuFanAlm[1] == ALARM) ExtFanAlm = ALARM;	// SISO Ext2
			Lte21Use = g_IRoSts->Lte21SisoUse;
			Lte26Use = g_IRoSts->Lte26SisoUse;
		break;

		case DTU_MIMO:
			if (GetiRoRcuType() == __MiBOS_IRO_MIMO)
			{
				if (g_SysSts->OduSts.Odu_FirstRecive[DTU_MIMO] != TRUE) return;
				ExtFanAlm = NORMAL;
				if (g_IRoSts->DtuFanAlm[2] == ALARM) ExtFanAlm = ALARM;	// MIMO Ext1
				if (g_IRoSts->DtuFanAlm[3] == ALARM) ExtFanAlm = ALARM;	// MIMO Ext2
				Lte21Use = g_IRoSts->Lte21MimoUse;
				Lte26Use = g_IRoSts->Lte26MimoUse;
			}
			else
			{
				return;
			}
		break;
		
		default:
		return;
	}
	
#ifdef NEVER
	if (DebugCheckFunc(DEBUG_3TH_FAN_ALM_PAYLOAD, DEBUG_2ND_TX_ENABLE))
	{
		fw_dbgf(D_INFO, VT_YELLOW "PathType[%d] ExtFanAlm[%d], Cnt[%d,%d] Step[%d]\n" VT_END, PathType, ExtFanAlm, 
					g_SysSts->AlmSts.FanAlmPayloadAlmCnt[PathType], g_SysSts->AlmSts.FanAlmPayloadNormalCnt[PathType], *Step);
	}	
#endif /* NEVER */

#if 1
	switch(*Step)
	{
		case FAN_ALM_PAYLOAD_INT:
			if (ExtFanAlm == ALARM)
			{
				FanAlmPayLoadOffBufferClear(PathType);

				//PayLoad Status Backup
				g_SysSts->AlmSts.FanAlmPayloadLte21Bp[PathType] 	= BitRead(g_SysSts->OduSts.PayloadOnOff.Data[PathType], PAYLOAD_LTE21_S);		//Siso/Mimo PAYLOAD_LTE21_S Use, PayLoadOnOff.Data로 Siso/Mimo 구분 
				g_SysSts->AlmSts.FanAlmPayloadLte26_10MBp[PathType] = BitRead(g_SysSts->OduSts.PayloadOnOff.Data[PathType], PAYLOAD_LTE26_10M_S);	//Siso/Mimo PAYLOAD_LTE26_10M_S Use, PayLoadOnOff.Data로 Siso/Mimo 구분 
				g_SysSts->AlmSts.FanAlmPayloadLte26_20MBp[PathType] = BitRead(g_SysSts->OduSts.PayloadOnOff.Data[PathType], PAYLOAD_LTE26_20M_S);	//Siso/Mimo PAYLOAD_LTE26_20M_S Use, PayLoadOnOff.Data로 Siso/Mimo 구분 

				*Step = FAN_ALM_PAYLOAD_FAN_ALM_30SEC;
			}
			else
			{
				g_SysSts->AlmSts.FanAlmPayloadNormalCnt[PathType] = 0x00;	//Clear
			}
			if (DebugCheckFunc(DEBUG_3TH_FAN_ALM_PAYLOAD, DEBUG_2ND_TX_ENABLE))
			{
				fw_dbgf(D_INFO, VT_RED "PathType[%d] ExtFanAlm[%d], Cnt[%d,%d] Step[%d]\n" VT_END, PathType, ExtFanAlm, 
							g_SysSts->AlmSts.FanAlmPayloadAlmCnt[PathType], g_SysSts->AlmSts.FanAlmPayloadNormalCnt[PathType], *Step);
			}
		break;

		case FAN_ALM_PAYLOAD_FAN_ALM_30SEC:
			if (ExtFanAlm == ALARM)
			{
				if (g_SysSts->AlmSts.FanAlmPayloadAlmCnt[PathType]++ >= FAN_ALM_5MIN_CNT)	//2021-09-24	//2021-03-23 30Sec -> 5Min FAN_ALM_CONTINUE_CNT)		//30Sec
				{
					g_SysSts->AlmSts.FanAlmPayloadAlmCnt[PathType] = FAN_ALM_5MIN_CNT + 1;	//2021-09-24	//2021-03-23
					
					if (AmpCTempCheck(PathType, FAN_ALM_AMP_TEMP_80C))	//2021-09-24 : 10-15	if (AmpCTempCheck(PathType, FAN_ALM_AMP_TEMP_70C))	//2021-09-24	//2021-03-23
					{
						if (Lte21Use == _USE)
						{
							//Lte 2.1 PayLoad Status Backup
							g_SysSts->AlmSts.FanAlmPayloadLte21Bp[PathType] = BitRead(g_SysSts->OduSts.PayloadOnOff.Data[PathType], PAYLOAD_LTE21_S);		//Siso/Mimo PAYLOAD_LTE21_S Use, PayLoadOnOff.Data로 Siso/Mimo 구분 
						
							//Lte 2.1 PayLoad Off
							BitSet(g_SysSts->OduSts.PayloadOnOff.Data[PathType], PAYLOAD_LTE21_S);			//Siso/Mimo PAYLOAD_LTE21_S Use, PayLoadOnOff.Data로 Siso/Mimo 구분 
							FanAlmPayLoadOffBufferClear(PathType);
							*Step = FAN_ALM_PAYLOAD_LTE21_OFF_5MIN_WAIT;
						}
						else	//LTE 2.1G UnUser
						{
							FanAlmPayLoadOffBufferClear(PathType);
							g_SysSts->AlmSts.FanAlmPayloadAlmCnt[PathType] = FAN_ALM_5MIN_CNT + 1;		// Amp 80'C Temp Check
							*Step = FAN_ALM_PAYLOAD_LTE21_OFF_5MIN_WAIT;
						}
					}
					else if (Lte21Use != _USE)	//2021-09-24	//2021-03-23	//LTE 2.1G UnUser
					{
						FanAlmPayLoadOffBufferClear(PathType);
						*Step = FAN_ALM_PAYLOAD_RECOVERY;
					}
				}
				g_SysSts->AlmSts.FanAlmPayloadNormalCnt[PathType] = 0x00;	//Normal Clear
			}
			else
			{
				if (g_SysSts->AlmSts.FanAlmPayloadNormalCnt[PathType]++ >= FAN_NORMAL_CONTINUE_CNT)
				{
					*Step = FAN_ALM_PAYLOAD_INT;		//Init
				}

				g_SysSts->AlmSts.FanAlmPayloadAlmCnt[PathType] = 0x00;	//2021-09-24	//2021-03-23 Alarm Count Clear
			}
			
			if (DebugCheckFunc(DEBUG_3TH_FAN_ALM_PAYLOAD, DEBUG_2ND_TX_ENABLE))
			{
				fw_dbgf(D_INFO, VT_RED "PathType[%d] ExtFanAlm[%d], Cnt[%d,%d] Step[%d]\n" VT_END, PathType, ExtFanAlm, 
							g_SysSts->AlmSts.FanAlmPayloadAlmCnt[PathType], g_SysSts->AlmSts.FanAlmPayloadNormalCnt[PathType], *Step);
			}
		break;
		case FAN_ALM_PAYLOAD_LTE21_OFF_5MIN_WAIT:
			if (ExtFanAlm == ALARM)
			{
				if (g_SysSts->AlmSts.FanAlmPayloadAlmCnt[PathType]++ >= FAN_ALM_5MIN_CNT)		//5Min
				{
					g_SysSts->AlmSts.FanAlmPayloadAlmCnt[PathType] = FAN_ALM_5MIN_CNT + 1;
				
					if (AmpCTempCheck(PathType, FAN_ALM_AMP_TEMP_80C))	//2021-09-24	//2021-03-23	(Amp80CTempCheck(PathType))
					{
						if (Lte26Use == _USE)
						{
							//Lte 2.6 10M PayLoad check
							if ( (g_IRoSts->BandSelect_Lte26 == LTE26_BANDSEL_20M_10M) || (g_IRoSts->BandSelect_Lte26 == LTE26_BANDSEL_10M) )
							{
								//Lte 2.6 10M PayLoad Status Backup
								g_SysSts->AlmSts.FanAlmPayloadLte26_10MBp[PathType] = BitRead(g_SysSts->OduSts.PayloadOnOff.Data[PathType], PAYLOAD_LTE26_10M_S);	//Siso/Mimo PAYLOAD_LTE26_10M_S Use, PayLoadOnOff.Data로 Siso/Mimo 구분
								//Lte 2.6 10M PayLoad Off
								BitSet(g_SysSts->OduSts.PayloadOnOff.Data[PathType], PAYLOAD_LTE26_10M_S);			//Siso/Mimo PAYLOAD_LTE26_10M_S Use, PayLoadOnOff.Data로 Siso/Mimo 구분 
								FanAlmPayLoadOffBufferClear(PathType);
								*Step = FAN_ALM_PAYLOAD_LTE26_10M_OFF_5MIN_WAIT;
							}
							//Lte 2.6 20M PayLoad check
							else if (g_IRoSts->BandSelect_Lte26 == LTE26_BANDSEL_20M)	
							{
								//Lte 2.6 20M PayLoad Status Backup
								g_SysSts->AlmSts.FanAlmPayloadLte26_20MBp[PathType] = BitRead(g_SysSts->OduSts.PayloadOnOff.Data[PathType], PAYLOAD_LTE26_20M_S);	//Siso/Mimo PAYLOAD_LTE26_20M_S Use, PayLoadOnOff.Data로 Siso/Mimo 구분
								//Lte 2.6 20M PayLoad Off
								BitSet(g_SysSts->OduSts.PayloadOnOff.Data[PathType], PAYLOAD_LTE26_20M_S);			//Siso/Mimo PAYLOAD_LTE26_20M_S Use, PayLoadOnOff.Data로 Siso/Mimo 구분 
								FanAlmPayLoadOffBufferClear(PathType);
								*Step = FAN_ALM_PAYLOAD_LTE26_20M_OFF_5MIN_WAIT;
							}
							else //BandSelect 정보가 틀리면. 
							{
								FanAlmPayLoadOffBufferClear(PathType);
								*Step = FAN_ALM_PAYLOAD_RECOVERY;
							}
						}
						else	//Lte 2.6 미사용 이면 20M,10M 둘다 미사용 
						{
							FanAlmPayLoadOffBufferClear(PathType);
							*Step = FAN_ALM_PAYLOAD_RECOVERY;
						}
					}
					else if (Lte26Use != _USE)	//Lte 2.6 미사용 이면 20M,10M 둘다 미사용 
					{
						FanAlmPayLoadOffBufferClear(PathType);
						*Step = FAN_ALM_PAYLOAD_RECOVERY;
					}
				}
				g_SysSts->AlmSts.FanAlmPayloadNormalCnt[PathType] = 0x00;	//Normal Clear
			}
			else
			{
				if (g_SysSts->AlmSts.FanAlmPayloadNormalCnt[PathType]++ >= FAN_NORMAL_CONTINUE_CNT)
				{
					FanAlmPayLoadOffBufferClear(PathType);
					*Step = FAN_ALM_PAYLOAD_RECOVERY;
				}
			}
			
			if (DebugCheckFunc(DEBUG_3TH_FAN_ALM_PAYLOAD, DEBUG_2ND_TX_ENABLE))
			{
				fw_dbgf(D_INFO, VT_RED "PathType[%d] ExtFanAlm[%d], Cnt[%d,%d] Step[%d]\n" VT_END, PathType, ExtFanAlm, 
							g_SysSts->AlmSts.FanAlmPayloadAlmCnt[PathType], g_SysSts->AlmSts.FanAlmPayloadNormalCnt[PathType], *Step);
			}

		break;
		

		case FAN_ALM_PAYLOAD_LTE26_10M_OFF_5MIN_WAIT:
		case FAN_ALM_PAYLOAD_LTE26_20M_OFF_5MIN_WAIT:
			if (ExtFanAlm == ALARM)
			{
				if (g_SysSts->AlmSts.FanAlmPayloadAlmCnt[PathType]++ >= FAN_ALM_5MIN_CNT)		//5Min
				{
					g_SysSts->AlmSts.FanAlmPayloadAlmCnt[PathType] = FAN_ALM_5MIN_CNT + 1;

					if (*Step == FAN_ALM_PAYLOAD_LTE26_10M_OFF_5MIN_WAIT)
					{
						if (AmpCTempCheck(PathType, FAN_ALM_AMP_TEMP_80C))	//2021-09-24	//2021-03-23	(Amp80CTempCheck(PathType))
						{
							if (Lte26Use == _USE)
							{
								if ( (g_IRoSts->BandSelect_Lte26 == LTE26_BANDSEL_20M_10M) || (g_IRoSts->BandSelect_Lte26 == LTE26_BANDSEL_20M) )	
								{
									//Lte 2.6 20M PayLoad Status Backup
									g_SysSts->AlmSts.FanAlmPayloadLte26_20MBp[PathType] = BitRead(g_SysSts->OduSts.PayloadOnOff.Data[PathType], PAYLOAD_LTE26_20M_S);	//Siso/Mimo PAYLOAD_LTE26_20M_S Use, PayLoadOnOff.Data로 Siso/Mimo 구분
									//Lte 2.6 20M PayLoad Off
									BitSet(g_SysSts->OduSts.PayloadOnOff.Data[PathType], PAYLOAD_LTE26_20M_S);			//Siso/Mimo PAYLOAD_LTE26_20M_S Use, PayLoadOnOff.Data로 Siso/Mimo 구분 
									FanAlmPayLoadOffBufferClear(PathType);
									*Step = FAN_ALM_PAYLOAD_LTE26_20M_OFF_5MIN_WAIT;
								}
								else //BandSelect 정보가 틀리면. 
								{
									FanAlmPayLoadOffBufferClear(PathType);
									*Step = FAN_ALM_PAYLOAD_RECOVERY;
								}
							}
							else	//Lte 2.6 미사용 이면 20M,10M 둘다 미사용 
							{
								FanAlmPayLoadOffBufferClear(PathType);
								*Step = FAN_ALM_PAYLOAD_RECOVERY;
							}
						}
					}
					else
					{
						FanAlmPayLoadOffBufferClear(PathType);
						*Step = FAN_ALM_PAYLOAD_RECOVERY;
					}
				}
				g_SysSts->AlmSts.FanAlmPayloadNormalCnt[PathType] = 0x00;	//Normal Clear
			}
			else
			{
				if (g_SysSts->AlmSts.FanAlmPayloadNormalCnt[PathType]++ >= FAN_NORMAL_CONTINUE_CNT)
				{
					FanAlmPayLoadOffBufferClear(PathType);
					*Step = FAN_ALM_PAYLOAD_RECOVERY;
				}
			}
			
			if (DebugCheckFunc(DEBUG_3TH_FAN_ALM_PAYLOAD, DEBUG_2ND_TX_ENABLE))
			{
				fw_dbgf(D_INFO, VT_RED "PathType[%d] ExtFanAlm[%d], Cnt[%d,%d] Step[%d]\n" VT_END, PathType, ExtFanAlm, 
							g_SysSts->AlmSts.FanAlmPayloadAlmCnt[PathType], g_SysSts->AlmSts.FanAlmPayloadNormalCnt[PathType], *Step);
			}
		break;		

		case FAN_ALM_PAYLOAD_RECOVERY:
			if (ExtFanAlm == ALARM)	//Wait
			{
				g_SysSts->AlmSts.FanAlmPayloadNormalCnt[PathType] = 0x00;	//Normal Clear
			}
			else
			{
				if (g_SysSts->AlmSts.FanAlmPayloadNormalCnt[PathType]++ >= FAN_NORMAL_CONTINUE_CNT)
				{
					//Recovery
					if(g_SysSts->AlmSts.FanAlmPayloadLte21Bp[PathType] == ENABLE) 		BitRst(g_SysSts->OduSts.PayloadOnOff.Data[PathType], PAYLOAD_LTE21_S);		//Siso/Mimo PAYLOAD_LTE21_S Use, PayLoadOnOff.Data로 Siso/Mimo 구분 
					else														  		BitSet(g_SysSts->OduSts.PayloadOnOff.Data[PathType], PAYLOAD_LTE21_S);		//Siso/Mimo PAYLOAD_LTE21_S Use, PayLoadOnOff.Data로 Siso/Mimo 구분 	

					if(g_SysSts->AlmSts.FanAlmPayloadLte26_10MBp[PathType] == ENABLE) 	BitRst(g_SysSts->OduSts.PayloadOnOff.Data[PathType], PAYLOAD_LTE26_10M_S);	//Siso/Mimo PAYLOAD_LTE26_10M_S Use, PayLoadOnOff.Data로 Siso/Mimo 구분 
					else														  		BitSet(g_SysSts->OduSts.PayloadOnOff.Data[PathType], PAYLOAD_LTE26_10M_S);	//Siso/Mimo PAYLOAD_LTE26_10M_S Use, PayLoadOnOff.Data로 Siso/Mimo 구분 	

					if(g_SysSts->AlmSts.FanAlmPayloadLte26_10MBp[PathType] == ENABLE) 	BitRst(g_SysSts->OduSts.PayloadOnOff.Data[PathType], PAYLOAD_LTE26_20M_S);	//Siso/Mimo PAYLOAD_LTE26_20M_S Use, PayLoadOnOff.Data로 Siso/Mimo 구분 
					else														  		BitSet(g_SysSts->OduSts.PayloadOnOff.Data[PathType], PAYLOAD_LTE26_20M_S);	//Siso/Mimo PAYLOAD_LTE26_20M_S Use, PayLoadOnOff.Data로 Siso/Mimo 구분 	
						
					FanAlmPayLoadOffBufferClear(PathType);
					*Step = FAN_ALM_PAYLOAD_INT;
				}
			}
			if (DebugCheckFunc(DEBUG_3TH_FAN_ALM_PAYLOAD, DEBUG_2ND_TX_ENABLE))
			{
				fw_dbgf(D_INFO, VT_RED "PathType[%d] ExtFanAlm[%d], Cnt[%d,%d] Step[%d]\n" VT_END, PathType, ExtFanAlm, 
							g_SysSts->AlmSts.FanAlmPayloadAlmCnt[PathType], g_SysSts->AlmSts.FanAlmPayloadNormalCnt[PathType], *Step);
			}
		break;

	}
#endif /* NEVER */

}


////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////


#if 1
////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////
// PAU AUTO AMP ON/OFF
////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////
const char *strPauAutoOffPath[] = {
	"LTE21",			
	"LTE26",			
	"LTE08",			
	"LTE18",			
};

void DigitalOpticSwitchCtrl(void)
{
	if (g_SysSts->OduSts.CurrOpticChangeOverOnOff != g_IRoSts->OpticChangeOverOnOff)
	{
		if (g_IRoSts->OpticChangeOverOnOff == OSM_CHANGOVER)
		{
			g_SysSts->OduSts.PayloadOnOff.Data[0] = 0xFF;			//OSM_CHANGOVER		//OFF
			g_SysSts->OduSts.PayloadOnOff.Data[1] = 0xFF;			//OSM_CHANGOVER		//OFF
			g_IRoSts->RvsSpuriousPayloadUse.PayLoadOff.Data[1] = 0xFF;	//삭제
		}
		else
		{
			g_SysSts->OduSts.PayloadOnOff.Data[0] = 0x00;			//Enable			//On
			g_SysSts->OduSts.PayloadOnOff.Data[1] = 0x00;			//Enable			//On
			g_IRoSts->RvsSpuriousPayloadUse.PayLoadOff.Data[1] = 0x00;	//삭제
		}
		g_SysSts->OduSts.CurrOpticChangeOverOnOff = g_IRoSts->OpticChangeOverOnOff;
	}
}
void PauAutoOffBufferClear(INT8U Path, INT8U SisoPath)
{
	g_SysSts->AmpSts.PauAutoOffMode[Path].AlarmTimeCnt = 0;			
	g_SysSts->AmpSts.PauAutoOffMode[Path].Normal30MinTimeCnt = 0;
	g_SysSts->AmpSts.PauAutoOffMode[Path].AmpCtrlFlag = FALSE;			
	
	if (SisoPath == TRUE)
	{
		g_SysSts->AmpSts.PauAutoOffMode[Path].currSisoAlarm = NORMAL;	
		g_SysSts->AmpSts.PauAutoOffMode[Path].SisoOffFlag = FALSE;
		g_SysSts->AmpSts.PauAutoOffMode[Path].SisoOffStsFlag = FALSE;
		g_SysSts->AmpSts.PauAutoOffMode[Path].AlarmSisoOccuCnt = 0;
		g_SysSts->AmpSts.PauAutoOffMode[Path].AlarmSisoContinuTimeCnt = 0;
	}
	else
	{
		g_SysSts->AmpSts.PauAutoOffMode[Path].currMimoAlarm = NORMAL;	
		g_SysSts->AmpSts.PauAutoOffMode[Path].MimoOffFlag = FALSE;
		g_SysSts->AmpSts.PauAutoOffMode[Path].MimoOffStsFlag = FALSE;
		g_SysSts->AmpSts.PauAutoOffMode[Path].AlarmMimoOccuCnt = 0;
		g_SysSts->AmpSts.PauAutoOffMode[Path].AlarmMimoContinuTimeCnt = 0;
	}
}



void PauAutoOffCheck(INT8U Index, ST_PauAutoOffMode *Sts)
{
	//INT8U  MainAlarmVal = NORMAL;
	//INT16U ContinuTimeVal = 0;
	
	INT8U SisoAlarmVal = NORMAL;
	INT8U MimoAlarmVal = NORMAL;
	INT8U PauSisoIndex = 0;
	INT8U PauMimoIndex = 0;
	INT8U SisoOffCtrl  = FALSE;
	INT8U MimoOffCtrl  = FALSE;
	
	switch(Index)
	{
		case PAU_AUTO_INDEX_WLTE21:
			SisoAlarmVal = g_IRoSts->IRoAlm.LocalFail_WLte21_S;
			MimoAlarmVal = g_IRoSts->IRoAlm.LocalFail_WLte21_M;
		break;
		
		case PAU_AUTO_INDEX_LTE26:
			if ( (g_IRoSts->IRoAlm.LocalFail_Lte26_20M_S == ALARM) || (g_IRoSts->IRoAlm.LocalFail_Lte26_10M_S == ALARM) ) 	SisoAlarmVal = ALARM;
			else																											SisoAlarmVal = NORMAL;

			if ( (g_IRoSts->IRoAlm.LocalFail_Lte26_20M_M == ALARM) || (g_IRoSts->IRoAlm.LocalFail_Lte26_10M_M == ALARM) ) 	MimoAlarmVal = ALARM;
			else																											MimoAlarmVal = NORMAL;
		break;

		case PAU_AUTO_INDEX_LTE08:
			SisoAlarmVal = g_IRoSts->IRoAlm.LocalFail_2G_Lte08_S;
			MimoAlarmVal = g_IRoSts->IRoAlm.LocalFail_Lte08_M;
		break;

		case PAU_AUTO_INDEX_LTE18:
			SisoAlarmVal = g_IRoSts->IRoAlm.LocalFail_Lte18_S;
			MimoAlarmVal = g_IRoSts->IRoAlm.LocalFail_Lte18_M;
		break;

		default:
			return;
	}

	//Alarm Check
	if (Sts->AmpCtrlFlag == FALSE)
	{
		if (DebugCheckFunc(DEBUG_3TH_PAU_AUTO_OFF, DEBUG_2ND_TX_ENABLE))
			fw_dbgf(D_INFO, VT_YELLOW "PAU [%s] Alm Check : Time[%d], Alm Occu Cnt S[%d]M[%d], Alm Continue Time S[%d]M[%d], Siso Alm[%d][%d], Mimo Alm[%d][%d]\n" VT_END, 
				strPauAutoOffPath[Index], Sts->AlarmTimeCnt, Sts->AlarmSisoOccuCnt, Sts->AlarmMimoOccuCnt, 
				Sts->AlarmSisoContinuTimeCnt, Sts->AlarmMimoContinuTimeCnt, SisoAlarmVal, Sts->currSisoAlarm, MimoAlarmVal, Sts->currMimoAlarm);	

		if ( (Sts->AlarmSisoOccuCnt > 0) || (Sts->AlarmSisoContinuTimeCnt > 0) ||
			 (Sts->AlarmMimoOccuCnt > 0) || (Sts->AlarmMimoContinuTimeCnt > 0) )
		{
			Sts->AlarmTimeCnt++;	//30Min 체크 시간 
		}

		if (Sts->AlarmTimeCnt >= (AUTO_RESET_30MIN + AUTO_RESET_5MIN))	Sts->AlarmTimeCnt = AUTO_RESET_30MIN + 10;

		//Siso
		if (Sts->currSisoAlarm != SisoAlarmVal) //30분 이내 20회 이상 발생시 체
		{
			Sts->currSisoAlarm = SisoAlarmVal;
			
			if (SisoAlarmVal == ALARM)
			{
				Sts->AlarmSisoOccuCnt++;		//Alarm 발생 Count 중가.
				if (Sts->AlarmSisoOccuCnt >= AUTO_RESET_ALARM_OCCU_CNT) Sts->AlarmSisoOccuCnt = AUTO_RESET_ALARM_OCCU_CNT + 10;

				if (DebugCheckFunc(DEBUG_3TH_PAU_AUTO_OFF, DEBUG_2ND_TX_ENABLE))
					fw_dbgf(D_INFO, VT_RED "PAU [%s] Siso Alm Check : ALM - [%d]\n" VT_END, strPauAutoOffPath[Index], Sts->AlarmSisoOccuCnt);	 
			}
			else
			{
				if (DebugCheckFunc(DEBUG_3TH_PAU_AUTO_OFF, DEBUG_2ND_TX_ENABLE))
					fw_dbgf(D_INFO, VT_GREEN "PAU[%s] Mimo Alm Check : Normal \n" VT_END, strPauAutoOffPath[Index]);	 
			}
		}
		//else
		//{
			//Alarm 유지 Check
			if (SisoAlarmVal == ALARM)
			{
				if (Sts->AlarmSisoContinuTimeCnt++ >= AUTO_RESET_10MIN)
				{
					Sts->AlarmSisoContinuTimeCnt = AUTO_RESET_10MIN + 10;
				}
			}
		//}

		//Mimo
		if (Sts->currMimoAlarm != MimoAlarmVal) //30분 이내 20회 이상 발생시 체
		{
			Sts->currMimoAlarm = MimoAlarmVal;
			
			if (MimoAlarmVal == ALARM)
			{
				Sts->AlarmMimoOccuCnt++;		//Alarm 발생 Count 중가.
				if (Sts->AlarmMimoOccuCnt >= AUTO_RESET_ALARM_OCCU_CNT) Sts->AlarmMimoOccuCnt = AUTO_RESET_ALARM_OCCU_CNT + 10;

				if (DebugCheckFunc(DEBUG_3TH_PAU_AUTO_OFF, DEBUG_2ND_TX_ENABLE))
					fw_dbgf(D_INFO, VT_RED "PAU [%s] Mimo Alm Check : ALM - [%d]\n" VT_END, strPauAutoOffPath[Index], Sts->AlarmMimoOccuCnt);	 
			}
			else
			{
				if (DebugCheckFunc(DEBUG_3TH_PAU_AUTO_OFF, DEBUG_2ND_TX_ENABLE))
					fw_dbgf(D_INFO, VT_GREEN "PAU[%s] Mimo Alm Check : Normal \n" VT_END, strPauAutoOffPath[Index]);	 
			}
		}
		//else
		//{
			//Alarm 유지 Check
			if (MimoAlarmVal == ALARM)
			{
				if (Sts->AlarmMimoContinuTimeCnt++ >= AUTO_RESET_10MIN)
				{
					Sts->AlarmMimoContinuTimeCnt = AUTO_RESET_10MIN + 10;
				}
			}
		//}


		// Alarm 30Min Check Result
		if (Sts->AlarmTimeCnt >= AUTO_RESET_30MIN) 
		{
			if ( (Sts->AlarmSisoOccuCnt >= AUTO_RESET_ALARM_OCCU_CNT) || 
				 (Sts->AlarmSisoContinuTimeCnt >= AUTO_RESET_10MIN)   ||
 				 (Sts->AlarmMimoOccuCnt >= AUTO_RESET_ALARM_OCCU_CNT) || 
 				 (Sts->AlarmMimoContinuTimeCnt >= AUTO_RESET_10MIN)   )
			{
				//PauOff
				switch(Index)
				{
					case PAU_AUTO_INDEX_WLTE21:
					{
						//Amp 2 USE
						if ((AmpUseFlagReturnFunc(PAU_WLTE21_S_INX) == SET) && (AmpUseFlagReturnFunc(PAU_WLTE21_M_INX) == SET)) 
						{
							if ( ((Sts->AlarmSisoOccuCnt >= AUTO_RESET_ALARM_OCCU_CNT) || (Sts->AlarmSisoContinuTimeCnt >= AUTO_RESET_10MIN))  &&
							     ((Sts->AlarmMimoOccuCnt >= AUTO_RESET_ALARM_OCCU_CNT) || (Sts->AlarmMimoContinuTimeCnt >= AUTO_RESET_10MIN)) )
							{
								PauSisoIndex = PAU_WLTE21_S_INX;
								PauMimoIndex = PAU_WLTE21_M_INX;

								if (g_SysSts->AmpSts.PauRealAmpOnOff[PAU_WLTE21_S_INX] == ENABLE) Sts->SisoOffStsFlag = TRUE;
								else 										   					  Sts->SisoOffStsFlag = FALSE;
								
								if (g_SysSts->AmpSts.PauRealAmpOnOff[PAU_WLTE21_M_INX] == ENABLE) Sts->MimoOffStsFlag = TRUE;
								else 										    				  Sts->MimoOffStsFlag = FALSE;
								
								SisoOffCtrl = TRUE;
								MimoOffCtrl = TRUE;
							}
						}
						//Siso Amp USE
						else if (AmpUseFlagReturnFunc(PAU_WLTE21_S_INX) == SET)
						{
							if ((Sts->AlarmSisoOccuCnt >= AUTO_RESET_ALARM_OCCU_CNT) || (Sts->AlarmSisoContinuTimeCnt >= AUTO_RESET_10MIN))
							{
								PauSisoIndex = PAU_WLTE21_S_INX;
								//PauMimoIndex = PAU_CDMA_INDEX;
								if (g_SysSts->AmpSts.PauRealAmpOnOff[PAU_WLTE21_S_INX] == ENABLE) Sts->SisoOffStsFlag = TRUE;
								else 										   					  Sts->SisoOffStsFlag = FALSE;
								SisoOffCtrl = TRUE;
							}
						}
						//Siso Amp USE
						else if (AmpUseFlagReturnFunc(PAU_WLTE21_M_INX) == SET)
						{
							if ((Sts->AlarmMimoOccuCnt >= AUTO_RESET_ALARM_OCCU_CNT) || (Sts->AlarmMimoContinuTimeCnt >= AUTO_RESET_10MIN))
							{
								//PauSisoIndex = PAU_LTE_M_INDEX;
								PauMimoIndex = PAU_WLTE21_M_INX;
								
								if (g_SysSts->AmpSts.PauRealAmpOnOff[PAU_WLTE21_M_INX] == ENABLE) Sts->MimoOffStsFlag = TRUE;
								else 										    				  Sts->MimoOffStsFlag = FALSE;
								MimoOffCtrl = TRUE;
							}
						}	
					}
					break;

					case PAU_AUTO_INDEX_LTE08:
					{
						//Amp 2 USE
						if ((AmpUseFlagReturnFunc(PAU_2G_LTE08_S_INX) == SET) && (AmpUseFlagReturnFunc(PAU_LTE08_M_INX) == SET)) 
						{
							if ( ((Sts->AlarmSisoOccuCnt >= AUTO_RESET_ALARM_OCCU_CNT) || (Sts->AlarmSisoContinuTimeCnt >= AUTO_RESET_10MIN))  &&
							     ((Sts->AlarmMimoOccuCnt >= AUTO_RESET_ALARM_OCCU_CNT) || (Sts->AlarmMimoContinuTimeCnt >= AUTO_RESET_10MIN)) )
							{
								PauSisoIndex = PAU_2G_LTE08_S_INX;
								PauMimoIndex = PAU_LTE08_M_INX;

								if (g_SysSts->AmpSts.PauRealAmpOnOff[PAU_2G_LTE08_S_INX] == ENABLE) Sts->SisoOffStsFlag = TRUE;
								else 										   					  	Sts->SisoOffStsFlag = FALSE;
								
								if (g_SysSts->AmpSts.PauRealAmpOnOff[PAU_LTE08_M_INX] == ENABLE) 	Sts->MimoOffStsFlag = TRUE;
								else 										    				  	Sts->MimoOffStsFlag = FALSE;
								
								SisoOffCtrl = TRUE;
								MimoOffCtrl = TRUE;
							}
						}
						//Siso Amp USE
						else if (AmpUseFlagReturnFunc(PAU_2G_LTE08_S_INX) == SET)
						{
							if ((Sts->AlarmSisoOccuCnt >= AUTO_RESET_ALARM_OCCU_CNT) || (Sts->AlarmSisoContinuTimeCnt >= AUTO_RESET_10MIN))
							{
								PauSisoIndex = PAU_2G_LTE08_S_INX;
								//PauMimoIndex = PAU_CDMA_INDEX;
								if (g_SysSts->AmpSts.PauRealAmpOnOff[PAU_2G_LTE08_S_INX] == ENABLE) Sts->SisoOffStsFlag = TRUE;
								else 										   					  	Sts->SisoOffStsFlag = FALSE;
								SisoOffCtrl = TRUE;
							}
						}
						//Siso Amp USE
						else if (AmpUseFlagReturnFunc(PAU_LTE08_M_INX) == SET)
						{
							if ((Sts->AlarmMimoOccuCnt >= AUTO_RESET_ALARM_OCCU_CNT) || (Sts->AlarmMimoContinuTimeCnt >= AUTO_RESET_10MIN))
							{
								//PauSisoIndex = PAU_LTE_M_INDEX;
								PauMimoIndex = PAU_LTE08_M_INX;
								
								if (g_SysSts->AmpSts.PauRealAmpOnOff[PAU_LTE08_M_INX] == ENABLE)  Sts->MimoOffStsFlag = TRUE;
								else 										    				  Sts->MimoOffStsFlag = FALSE;
								MimoOffCtrl = TRUE;
							}
						}	
					}
					break;

					case PAU_AUTO_INDEX_LTE18:
					{
						//Amp 2 USE
						if ((AmpUseFlagReturnFunc(PAU_LTE18_S_INX) == SET) && (AmpUseFlagReturnFunc(PAU_LTE18_M_INX) == SET)) 
						{
							if ( ((Sts->AlarmSisoOccuCnt >= AUTO_RESET_ALARM_OCCU_CNT) || (Sts->AlarmSisoContinuTimeCnt >= AUTO_RESET_10MIN))  &&
							     ((Sts->AlarmMimoOccuCnt >= AUTO_RESET_ALARM_OCCU_CNT) || (Sts->AlarmMimoContinuTimeCnt >= AUTO_RESET_10MIN)) )
							{
								PauSisoIndex = PAU_LTE18_S_INX;
								PauMimoIndex = PAU_LTE18_M_INX;

								if (g_SysSts->AmpSts.PauRealAmpOnOff[PAU_LTE18_S_INX] == ENABLE) 	Sts->SisoOffStsFlag = TRUE;
								else 										   					  	Sts->SisoOffStsFlag = FALSE;
								
								if (g_SysSts->AmpSts.PauRealAmpOnOff[PAU_LTE18_M_INX] == ENABLE) 	Sts->MimoOffStsFlag = TRUE;
								else 										    				  	Sts->MimoOffStsFlag = FALSE;
								
								SisoOffCtrl = TRUE;
								MimoOffCtrl = TRUE;
							}
						}
						//Siso Amp USE
						else if (AmpUseFlagReturnFunc(PAU_LTE18_S_INX) == SET)
						{
							if ((Sts->AlarmSisoOccuCnt >= AUTO_RESET_ALARM_OCCU_CNT) || (Sts->AlarmSisoContinuTimeCnt >= AUTO_RESET_10MIN))
							{
								PauSisoIndex = PAU_LTE18_S_INX;
								//PauMimoIndex = PAU_CDMA_INDEX;
								if (g_SysSts->AmpSts.PauRealAmpOnOff[PAU_LTE18_S_INX] == ENABLE) Sts->SisoOffStsFlag = TRUE;
								else 										   					 Sts->SisoOffStsFlag = FALSE;
								SisoOffCtrl = TRUE;
							}
						}
						//Siso Amp USE
						else if (AmpUseFlagReturnFunc(PAU_LTE18_M_INX) == SET)
						{
							if ((Sts->AlarmMimoOccuCnt >= AUTO_RESET_ALARM_OCCU_CNT) || (Sts->AlarmMimoContinuTimeCnt >= AUTO_RESET_10MIN))
							{
								//PauSisoIndex = PAU_LTE_M_INDEX;
								PauMimoIndex = PAU_LTE18_M_INX;
								
								if (g_SysSts->AmpSts.PauRealAmpOnOff[PAU_LTE18_M_INX] == ENABLE)  Sts->MimoOffStsFlag = TRUE;
								else 										    				  Sts->MimoOffStsFlag = FALSE;
								MimoOffCtrl = TRUE;
							}
						}	
					}
					break;

					case PAU_AUTO_INDEX_LTE26:
					{
						//Amp 2 USE
						if ((AmpUseFlagReturnFunc(PAU_LTE26_S_INX) == SET) && (AmpUseFlagReturnFunc(PAU_LTE26_M_INX) == SET))
						{
							if ( ((Sts->AlarmSisoOccuCnt >= AUTO_RESET_ALARM_OCCU_CNT) || (Sts->AlarmSisoContinuTimeCnt >= AUTO_RESET_10MIN)) &&
							   	 ((Sts->AlarmMimoOccuCnt >= AUTO_RESET_ALARM_OCCU_CNT) || (Sts->AlarmMimoContinuTimeCnt >= AUTO_RESET_10MIN)) )
							{
								PauSisoIndex = PAU_LTE26_S_INX;
								PauMimoIndex = PAU_LTE26_M_INX;

								if (g_SysSts->AmpSts.PauRealAmpOnOff[PAU_LTE26_S_INX] == ENABLE) Sts->SisoOffStsFlag = TRUE;
								else 										   					 Sts->SisoOffStsFlag = FALSE;
								
								if (g_SysSts->AmpSts.PauRealAmpOnOff[PAU_LTE26_M_INX] == ENABLE) Sts->MimoOffStsFlag = TRUE;
								else 										    				 Sts->MimoOffStsFlag = FALSE;
								
								SisoOffCtrl = TRUE;
								MimoOffCtrl = TRUE;
							}
						}
						//Siso Amp USE
						else if (AmpUseFlagReturnFunc(PAU_LTE26_S_INX) == SET)
						{
							if ((Sts->AlarmSisoOccuCnt >= AUTO_RESET_ALARM_OCCU_CNT) || (Sts->AlarmSisoContinuTimeCnt >= AUTO_RESET_10MIN))
							{
								PauSisoIndex = PAU_LTE26_S_INX;
								//PauMimoIndex = PAU_CDMA_INDEX;
								if (g_SysSts->AmpSts.PauRealAmpOnOff[PAU_LTE26_S_INX] == ENABLE) Sts->SisoOffStsFlag = TRUE;
								else 										   					 Sts->SisoOffStsFlag = FALSE;
								SisoOffCtrl = TRUE;
							}
						}
						//Siso Amp USE
						else if (AmpUseFlagReturnFunc(PAU_LTE26_M_INX) == SET)
						{
							if ((Sts->AlarmMimoOccuCnt >= AUTO_RESET_ALARM_OCCU_CNT) || (Sts->AlarmMimoContinuTimeCnt >= AUTO_RESET_10MIN))
							{
								//PauSisoIndex = PAU_LTE_M_INDEX;
								PauMimoIndex = PAU_LTE26_M_INX;
								
								if (g_SysSts->AmpSts.PauRealAmpOnOff[PAU_LTE26_M_INX] == ENABLE) Sts->MimoOffStsFlag = TRUE;
								else 										    				 Sts->MimoOffStsFlag = FALSE;
								MimoOffCtrl = TRUE;
							}
						}	
					}
					break;					

					default:
						return;
				}

				if (SisoOffCtrl == TRUE)
				{
					//Siso
					if (Sts->SisoOffStsFlag == TRUE)
					{
						g_PauCtrl[PauSisoIndex].Amp_Ctrl.FwdAmpOnOff = DISABLE;
						g_PauCtrl[PauSisoIndex].Amp_Ctrl.Flag.FwdAmpOnOff = SET;
						
						if (DebugCheckFunc(DEBUG_3TH_PAU_AUTO_OFF, DEBUG_2ND_TX_ENABLE))
							fw_dbgf(D_INFO, VT_BLUE "PAU [%s] Alm Check : Siso PAU Disable Ctrl \n" VT_END, strPauAutoOffPath[Index]);
						
					}
					//Pau Off Cause ??
					Sts->SisoOffFlag = TRUE;
				}

				if (MimoOffCtrl == TRUE)
				{
					//Mimo
					if (Sts->MimoOffStsFlag == TRUE)
					{
						g_PauCtrl[PauMimoIndex].Amp_Ctrl.FwdAmpOnOff = DISABLE;
						g_PauCtrl[PauMimoIndex].Amp_Ctrl.Flag.FwdAmpOnOff = SET;
						
						if (DebugCheckFunc(DEBUG_3TH_PAU_AUTO_OFF, DEBUG_2ND_TX_ENABLE))
							fw_dbgf(D_INFO, VT_BLUE "PAU [%s] Alm Check : Mimo PAU Disable Ctrl \n" VT_END, strPauAutoOffPath[Index]);
					}
					
					//Pau Off Cause ??
					Sts->MimoOffFlag = TRUE;
				}		

				if ((SisoOffCtrl == TRUE) || (MimoOffCtrl == TRUE))	//2014-08-20
				{
					Sts->AmpCtrlFlag = TRUE;		

					if (DebugCheckFunc(DEBUG_3TH_PAU_AUTO_OFF, DEBUG_2ND_TX_ENABLE))
						fw_dbgf(D_INFO, VT_RED "PAU [%s] Alm Check : Alarm \n" VT_END, strPauAutoOffPath[Index]);
				}
				else
				{
					if (DebugCheckFunc(DEBUG_3TH_PAU_AUTO_OFF, DEBUG_2ND_TX_ENABLE))
						fw_dbgf(D_INFO, VT_GREEN "PAU [%s] Alm Check : 30M Clear Alm \n" VT_END, strPauAutoOffPath[Index]);
				}

				//Clear
				Sts->AlarmTimeCnt = 0;
				Sts->AlarmSisoOccuCnt = 0;				//Alarm 발생 Cnt Clear
				Sts->AlarmMimoOccuCnt = 0;				//Alarm 발생 Cnt Clear
				Sts->AlarmSisoContinuTimeCnt = 0;		//Alarm 유지 Time Clear
				Sts->AlarmMimoContinuTimeCnt = 0;		//Alarm 유지 Time Clear
				Sts->Normal30MinTimeCnt = 0;  			//Normal Clear

				//if (DebugCheckFunc(DEBUG_3TH_PAU_AUTO_OFF, DEBUG_2ND_TX_ENABLE))
				//	fw_dbgf(D_INFO, VT_GREEN "PAU [%s] Alm Check : Si[%d], Mi[%d] SiOffC[%d], MiOffC[%d]\n" VT_END, Index, PauSisoIndex, PauMimoIndex, SisoOffCtrl, MimoOffCtrl);
				
			}
			else
			{
				//Clear
				Sts->AlarmTimeCnt = 0;
				Sts->AlarmSisoOccuCnt = 0;				//Alarm 발생 Cnt Clear
				Sts->AlarmMimoOccuCnt = 0;				//Alarm 발생 Cnt Clear
				Sts->AlarmSisoContinuTimeCnt = 0;		//Alarm 유지 Time Clear
				Sts->AlarmMimoContinuTimeCnt = 0;		//Alarm 유지 Time Clear
				Sts->Normal30MinTimeCnt = 0;  			//Normal Clear

				if (DebugCheckFunc(DEBUG_3TH_PAU_AUTO_OFF, DEBUG_2ND_TX_ENABLE))
					fw_dbgf(D_INFO, VT_GREEN "PAU [%s] Alm Check : else 30M Clear Alm \n" VT_END, strPauAutoOffPath[Index]);
			}
		}
	}
	else
	{
		//Clear
		Sts->AlarmTimeCnt = 0;
		Sts->AlarmSisoOccuCnt = 0;				//Alarm 발생 Cnt Clear
		Sts->AlarmMimoOccuCnt = 0;				//Alarm 발생 Cnt Clear
		Sts->AlarmSisoContinuTimeCnt = 0;		//Alarm 유지 Time Clear
		Sts->AlarmMimoContinuTimeCnt = 0;		//Alarm 유지 Time Clear
	}

	//Recovery Check
	if (Sts->AmpCtrlFlag == TRUE)  
	{
		if (DebugCheckFunc(DEBUG_3TH_PAU_AUTO_OFF, DEBUG_2ND_TX_ENABLE))
			fw_dbgf(D_INFO, VT_CYAN "PAU [%s] Recovery : Time[%d], Alm Occu Cnt S[%d]M[%d], Alm Continue Time S[%d]M[%d], Siso Alm[%d][%d], Mimo Alm[%d][%d]\n" VT_END, 
				strPauAutoOffPath[Index], Sts->Normal30MinTimeCnt, Sts->NormalSisoOccuCnt, Sts->NormalMimoOccuCnt, 
				Sts->NormalSisoContinuTimeCnt, Sts->NormalMimoContinuTimeCnt, SisoAlarmVal, Sts->currSisoNormalAlarm, MimoAlarmVal, Sts->currMimoNormalAlarm);	

		Sts->Normal30MinTimeCnt++;		//30 Min Check Time Counter
		if (Sts->Normal30MinTimeCnt >= AUTO_RESET_30MIN) Sts->Normal30MinTimeCnt = AUTO_RESET_30MIN + 10;

		//Alarm Occu Check
		if (Sts->currSisoNormalAlarm != SisoAlarmVal)		
		{
			Sts->currSisoNormalAlarm = SisoAlarmVal;
			//30분 이내 20회 이상 발생시 체
					
			if (SisoAlarmVal == ALARM)
			{
				Sts->NormalSisoOccuCnt++;		//Alarm 발생 Count 중가.

				if (Sts->NormalSisoOccuCnt >= AUTO_RESET_ALARM_OCCU_CNT) Sts->NormalSisoOccuCnt = AUTO_RESET_ALARM_OCCU_CNT + 10;

				
				if (DebugCheckFunc(DEBUG_3TH_PAU_AUTO_OFF, DEBUG_2ND_TX_ENABLE))
					fw_dbgf(D_INFO, VT_RED "PAU [%s] Recovery: Siso ALM - [%d]\n" VT_END, strPauAutoOffPath[Index], Sts->NormalSisoOccuCnt);	
			}
			else
			{
				if (DebugCheckFunc(DEBUG_3TH_PAU_AUTO_OFF, DEBUG_2ND_TX_ENABLE))
					fw_dbgf(D_INFO, VT_GREEN "PAU [%s] Recovery: Siso Normal\n" VT_END, strPauAutoOffPath[Index]);
			}
		}
		//else
		//{
			//Alarm 유지 Check
			if (SisoAlarmVal == ALARM) 
			{
				if (Sts->NormalSisoContinuTimeCnt++ >= AUTO_RESET_10MIN)
				{
					Sts->NormalSisoContinuTimeCnt = AUTO_RESET_10MIN + 10;
				}
			}
		//}


		if (Sts->currMimoNormalAlarm != MimoAlarmVal)		
		{
			Sts->currMimoNormalAlarm = MimoAlarmVal;
			//30분 이내 20회 이상 발생시 체
					
			if (MimoAlarmVal == ALARM)
			{
				Sts->NormalMimoOccuCnt++;		//Alarm 발생 Count 중가.

				if (Sts->NormalMimoOccuCnt >= AUTO_RESET_ALARM_OCCU_CNT) Sts->NormalMimoOccuCnt = AUTO_RESET_ALARM_OCCU_CNT + 10;

				
				if (DebugCheckFunc(DEBUG_3TH_PAU_AUTO_OFF, DEBUG_2ND_TX_ENABLE))
					fw_dbgf(D_INFO, VT_RED "PAU [%s] Recovery: Mimo ALM - [%d]\n" VT_END, strPauAutoOffPath[Index], Sts->NormalMimoOccuCnt);	
			}
			else
			{
				if (DebugCheckFunc(DEBUG_3TH_PAU_AUTO_OFF, DEBUG_2ND_TX_ENABLE))
					fw_dbgf(D_INFO, VT_GREEN "PAU [%s] Recovery: Mimo Normal\n" VT_END, strPauAutoOffPath[Index]);
			}
		}
		//else
		//{
			//Alarm 유지 Check
			if (MimoAlarmVal == ALARM) 
			{
				if (Sts->NormalMimoContinuTimeCnt++ >= AUTO_RESET_10MIN)
				{
					Sts->NormalMimoContinuTimeCnt = AUTO_RESET_10MIN + 10;
				}
			}
		//}
				
		// Recovery 30Min Check Result
		if (Sts->Normal30MinTimeCnt >= AUTO_RESET_30MIN )
		{
			if ( ((Sts->NormalSisoOccuCnt < AUTO_RESET_ALARM_OCCU_CNT) && (Sts->NormalSisoContinuTimeCnt < AUTO_RESET_10MIN))  ||
				 ((Sts->NormalMimoOccuCnt < AUTO_RESET_ALARM_OCCU_CNT) && (Sts->NormalMimoContinuTimeCnt < AUTO_RESET_10MIN))  )
			{
				switch(Index)
				{
					case PAU_AUTO_INDEX_WLTE21:
						if ((AmpUseFlagReturnFunc(PAU_WLTE21_S_INX) == SET) && (g_IRoSts->FwdAmpOnOff_WLte21_S == ENABLE) && (Sts->SisoOffFlag == TRUE))
						{
							g_PauCtrl[PAU_WLTE21_S_INX].Amp_Ctrl.FwdAmpOnOff = ENABLE;
							g_PauCtrl[PAU_WLTE21_S_INX].Amp_Ctrl.Flag.FwdAmpOnOff = SET;
						}
						PauAutoOffBufferClear(Index, TRUE);		//Siso
						
						if ((AmpUseFlagReturnFunc(PAU_WLTE21_M_INX) == SET) && (g_IRoSts->FwdAmpOnOff_WLte21_M == ENABLE) && (Sts->MimoOffFlag == TRUE))
						{
							g_PauCtrl[PAU_WLTE21_M_INX].Amp_Ctrl.FwdAmpOnOff = ENABLE;
							g_PauCtrl[PAU_WLTE21_M_INX].Amp_Ctrl.Flag.FwdAmpOnOff = SET;
						}
						PauAutoOffBufferClear(Index, FALSE);	//Mimo
					break;

					case PAU_AUTO_INDEX_LTE08:
						if ((AmpUseFlagReturnFunc(PAU_2G_LTE08_S_INX) == SET) && (g_IRoSts->FwdAmpOnOff_2G_Lte08_S == ENABLE) && (Sts->SisoOffFlag == TRUE))
						{
							g_PauCtrl[PAU_2G_LTE08_S_INX].Amp_Ctrl.FwdAmpOnOff = ENABLE;
							g_PauCtrl[PAU_2G_LTE08_S_INX].Amp_Ctrl.Flag.FwdAmpOnOff = SET;
						}
						PauAutoOffBufferClear(Index, TRUE);		//Siso
						
						if ((AmpUseFlagReturnFunc(PAU_LTE08_M_INX) == SET) && (g_IRoSts->FwdAmpOnOff_Lte08_M == ENABLE) && (Sts->MimoOffFlag == TRUE))
						{
							g_PauCtrl[PAU_LTE08_M_INX].Amp_Ctrl.FwdAmpOnOff = ENABLE;
							g_PauCtrl[PAU_LTE08_M_INX].Amp_Ctrl.Flag.FwdAmpOnOff = SET;
						}
						PauAutoOffBufferClear(Index, FALSE);	//Mimo
					break;

					case PAU_AUTO_INDEX_LTE18:
						if ((AmpUseFlagReturnFunc(PAU_LTE18_S_INX) == SET) && (g_IRoSts->FwdAmpOnOff_Lte18_S == ENABLE) && (Sts->SisoOffFlag == TRUE))
						{
							g_PauCtrl[PAU_LTE18_S_INX].Amp_Ctrl.FwdAmpOnOff = ENABLE;
							g_PauCtrl[PAU_LTE18_S_INX].Amp_Ctrl.Flag.FwdAmpOnOff = SET;
						}
						PauAutoOffBufferClear(Index, TRUE);		//Siso
						
						if ((AmpUseFlagReturnFunc(PAU_LTE18_M_INX) == SET) && (g_IRoSts->FwdAmpOnOff_Lte18_M == ENABLE) && (Sts->MimoOffFlag == TRUE))
						{
							g_PauCtrl[PAU_LTE18_M_INX].Amp_Ctrl.FwdAmpOnOff = ENABLE;
							g_PauCtrl[PAU_LTE18_M_INX].Amp_Ctrl.Flag.FwdAmpOnOff = SET;
						}
						PauAutoOffBufferClear(Index, FALSE);	//Mimo
					break;
					
					case PAU_AUTO_INDEX_LTE26:	//2016-05-24
						if ((AmpUseFlagReturnFunc(PAU_LTE26_S_INX) == SET) && (g_IRoSts->FwdAmpOnOff_Lte26_S == ENABLE) && (Sts->SisoOffFlag == TRUE))
						{
							g_PauCtrl[PAU_LTE26_S_INX].Amp_Ctrl.FwdAmpOnOff = ENABLE;
							g_PauCtrl[PAU_LTE26_S_INX].Amp_Ctrl.Flag.FwdAmpOnOff = SET;
						}
						PauAutoOffBufferClear(Index, TRUE);		//Siso
						
						if ((AmpUseFlagReturnFunc(PAU_LTE26_M_INX) == SET) && (g_IRoSts->FwdAmpOnOff_Lte26_M == ENABLE) && (Sts->MimoOffFlag == TRUE))
						{
							g_PauCtrl[PAU_LTE26_M_INX].Amp_Ctrl.FwdAmpOnOff = ENABLE;
							g_PauCtrl[PAU_LTE26_M_INX].Amp_Ctrl.Flag.FwdAmpOnOff = SET;
						}
						PauAutoOffBufferClear(Index, FALSE);	//Mimo
					break;
									
					default:
						return;
				}

				if (DebugCheckFunc(DEBUG_3TH_PAU_AUTO_OFF, DEBUG_2ND_TX_ENABLE))
					fw_dbgf(D_INFO, VT_GREEN "PAU [%s] Recovery: Alm Clear\n" VT_END, strPauAutoOffPath[Index]);
				
			}
			else
			{
				if (DebugCheckFunc(DEBUG_3TH_PAU_AUTO_OFF, DEBUG_2ND_TX_ENABLE))
					fw_dbgf(D_INFO, VT_RED "PAU [%s] Recovery: Alm Continue\n" VT_END, strPauAutoOffPath[Index]);
			}

			//Clear
			Sts->Normal30MinTimeCnt = 0;
			Sts->NormalSisoOccuCnt = 0;
			Sts->NormalSisoContinuTimeCnt = 0;
			Sts->NormalMimoOccuCnt = 0;
			Sts->NormalMimoContinuTimeCnt = 0;
		}

	}
	else
	{	
		//Clear
		Sts->Normal30MinTimeCnt = 0;
		Sts->NormalSisoOccuCnt = 0;
		Sts->NormalSisoContinuTimeCnt = 0;
		Sts->NormalMimoOccuCnt = 0;
		Sts->NormalMimoContinuTimeCnt = 0;
	}
}


////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////
#endif /* NEVER */
#if 1
////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////
//MiBOS V6.7 성능개선 기능
////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////
void MiBOS_Function(void)
{
	INT8U i = 0;
	INT8U RvsSpuriousAlarmFlag = FALSE;
	INT8U UDAResetMode[3] = {0,0,0};


	DigitalOpticSwitchCtrl();
	//2014-09-01	PayLoadAmpCheck();


	if (!TimeOverCheck(TimerMiBOS)) return;
	TimerRegist(TimerMiBOS, Time1Sec);
#if 1
	
	if (g_SysSts->AmpSts.AutoResetCheckCnt++ > 60)
	{
		g_SysSts->AmpSts.AutoResetCheckCnt = 70;

		//DebugMode[0] = SET;
		//DebugMode[2] = 200;

		UDAResetMode[AUTO_RESET_INDEX_DIGITAL_BD_ALARM] 	= g_IRoSts->UDAOnOff.AutoResetUseDig;
		UDAResetMode[AUTO_RESET_INDEX_PD_ALARM] 			= g_IRoSts->UDAOnOff.AutoResetUsePD;
		UDAResetMode[AUTO_RESET_INDEX_QRO_LINK_FAIL_ALARM] 	= g_IRoSts->UDAOnOff.AutoResetUseLink;

		for ( i = 0; i < AUTO_RESET_TYPE_CNT; i++)
		{
			if (UDAResetMode[i] == Reset_Enable)
			{
				//2014-08-20	if ( (g_SysSts->AmpSts.AutoResetMode[i].AlarmOccuCnt > 0) || (g_SysSts->AmpSts.AutoResetMode[i].AlarmContinuTimeCnt > 0) || (g_SysSts->AmpSts.AutoResetMode[i].AlarmModeCnt != 0) )
				if ( (g_SysSts->AmpSts.AutoResetMode[i].AlarmOccuCnt > 0) || 
					 (g_SysSts->AmpSts.AutoResetMode[i].AlarmContinuTimeCnt > 0) ||
					 (g_SysSts->AmpSts.AutoResetMode[i].AlarmModeCnt != 0) ||
				     ( (i == AUTO_RESET_INDEX_QRO_LINK_FAIL_ALARM) && (g_SysSts->AmpSts.AutoResetMode[AUTO_RESET_INDEX_QRO_LINK_FAIL_ALARM].Alarm5MinContinuTimeCnt != 0) ) )	//2016-06-07
				{
					if (g_SysSts->AmpSts.AutoResetMode[i].AlarmTotalTimeCnt++ >= AUTO_RESET_120MIN ) g_SysSts->AmpSts.AutoResetMode[i].AlarmTotalTimeCnt = AUTO_RESET_120MIN + 10; //120분 Check
				}
			}
			else
			{
				g_SysSts->AmpSts.AutoResetMode[i].AlarmTotalTimeCnt = 0;
			}
			
			//if (DebugMode[0] && (DebugMode[2] == 100))USART1Printf("AutoResetUse[%d] Inx[%d]\n", QMROSts->AutoResetUse,i);
			
			if (UDAResetMode[i] == Reset_Enable)
			{
				AutoResetDigitalBDResetCheck(i, &g_SysSts->AmpSts.AutoResetMode[i]);

				g_SysSts->AmpSts.AutoResetMode[i].AlarmModeEnter = FALSE;
			}
			else if (UDAResetMode[i] == Alarm_Enable)
			{
				AutoResetFuncCheck(i, &g_SysSts->AmpSts.AutoResetMode[i]);
				switch(i)
				{
					case AUTO_RESET_INDEX_DIGITAL_BD_ALARM:
						g_IRoSts->IRoAlm.SuppressionReset_DigitalBoard = NORMAL;
					break;

					case AUTO_RESET_INDEX_PD_ALARM:
						g_IRoSts->IRoAlm.SuppressionReset_PDAlarm = NORMAL;
					break;

					case AUTO_RESET_INDEX_QRO_LINK_FAIL_ALARM:
						g_IRoSts->IRoAlm.SuppressionReset_LinkFail = NORMAL;
					break;
				}					
			}
			else	//Init
			{
				AutoResetbufferInit(&g_SysSts->AmpSts.AutoResetMode[i], NORMAL);
				switch(i)
				{
					case AUTO_RESET_INDEX_DIGITAL_BD_ALARM:
						g_IRoSts->IRoAlm.AutoReset_DigitalBoard 		= NORMAL;
						g_IRoSts->IRoAlm.SuppressionReset_DigitalBoard 	= NORMAL;
					break;

					case AUTO_RESET_INDEX_PD_ALARM:
						g_IRoSts->IRoAlm.AutoReset_PDAlarm 			= NORMAL;
						g_IRoSts->IRoAlm.SuppressionReset_PDAlarm 	= NORMAL;
					break;

					case AUTO_RESET_INDEX_QRO_LINK_FAIL_ALARM:
						g_IRoSts->IRoAlm.AutoReset_LinkFail 		= NORMAL;
						g_IRoSts->IRoAlm.SuppressionReset_LinkFail 	= NORMAL;
					break;
				}
				//AutoResetMode[i].AlarmTotalTimeCnt = 0;
			}
		}
	
	}

	for ( i = 0; i < PAU_AUTO_MODE_CNT; i++)
	{
		PauAutoOffCheck(i, &g_SysSts->AmpSts.PauAutoOffMode[i]);
	}
	
	for ( i = 0; i < PAYLOAD_PATH_MAX; i++)
	{
		if (( i != PAYLOAD_2G_M) && ( i != PAYLOAD_RESERVED_S) && ( i != PAYLOAD_RESERVED_M))
		{
			RvsDigPwrPayloadOff(i);
			if (g_SysSts->AmpSts.RvsDigPwrPayLoadOffFlag[i] == TRUE) 
			{
				RvsSpuriousAlarmFlag = TRUE;
				g_SysSts->RvsDigPwrPayLoadOffFlagCnt[i] = 10;	//2018-10-08 UDA
			}

			//2018-05-29 2018 PNCR	//2018-04-18 test
#ifdef CNPR_TEST_USE
			if (g_IRoSts->TempUpperLmt == 90) RvsSpuriousAlarmFlag = TRUE;
#endif					
		}
	}
	//2018-08-26 2018 PNCR
	if ((g_IRoSts->IRoAlm.SuppressionReset_RvsSpurious == NORMAL) && (g_SysSts->AmpSts.RvsSpuriousAlmCnt <= 3))	//2018-05-29 2018 PNCR		//2018-04-18 Rvs Spurios Suppersion, supprsion알람중에는 Payload 동작 하지 않음.
	{
		if (RvsSpuriousAlarmFlag) 	g_IRoSts->IRoAlm.RvsSpurious = ALARM;
		else 						g_IRoSts->IRoAlm.RvsSpurious = NORMAL;
	}

	if (g_SysSts->AmpSts.CurrRvsSpuriousPayLoadOnOff != g_IRoSts->RvsSpuriousPayLoadOnOff)
	{
		g_SysSts->AmpSts.CurrRvsSpuriousPayLoadOnOff = g_IRoSts->RvsSpuriousPayLoadOnOff;

		if ((g_IRoSts->RvsSpuriousPayLoadOnOff == NoAction_Disable) || (g_IRoSts->RvsSpuriousPayLoadOnOff == Alarm_Enable))
		{
			g_SysSts->OduSts.PayloadOnOff.Data[0] = 0x00; 	//Enable
			g_SysSts->OduSts.PayloadOnOff.Data[1] = 0x00; 	//Enable
		}
		g_IRoSts->IRoAlm.RvsSpurious = NORMAL;
		
		for ( i = 0; i < PAYLOAD_PATH_MAX; i++) RvsDigPwrPayloadOffBufferClear(i);

		if (DebugCheckFunc(DEBUG_3TH_RVS_PAYLOAD, DEBUG_2ND_TX_ENABLE))
			fw_dbgf(D_INFO, VT_BLUE "RvsSpuriousPayLoadOnOff[%d] Clear\n" VT_END, g_IRoSts->RvsSpuriousPayLoadOnOff);
	}	

#if 1	//2018-08-21 2018 PNCR		//2018-04-18 Rvs Spurios Suppersion


#ifdef CNPR_TEST_USE
		if (DebugCheckFunc(DEBUG_3TH_RVS_PAYLOAD, DEBUG_2ND_TX_ENABLE))
			fw_dbgf(D_INFO, VT_BLUE "UDA Sup %d,%d,%d,%d,%d,%d,%d,0x%x,0x%x\n" VT_END, 
			g_SysSts->AmpSts.RvsSpuriousAlmStart,
			g_SysSts->AmpSts.currRvsSpuriousAlm,
			g_SysSts->AmpSts.RvsSpuriousAlmCnt,
			g_SysSts->AmpSts.RvsSpuriousSuppression120MinAlmCnt,
			g_SysSts->AmpSts.RvsSpuriousSuppression30MinNorCnt,
			g_IRoSts->IRoAlm.RvsSpurious, 
			g_IRoSts->IRoAlm.SuppressionReset_RvsSpurious,
			g_SysSts->OduSts.PayloadOnOff.Data[0],
			g_SysSts->OduSts.PayloadOnOff.Data[1]);
#endif /* NEVER */

		if ((g_IRoSts->RvsSpuriousPayLoadOnOff == Reset_Enable) || (g_IRoSts->RvsSpuriousPayLoadOnOff == Alarm_Enable))
		{
			if (g_SysSts->AmpSts.currRvsSpuriousAlm != RvsSpuriousAlarmFlag)
			{
				g_SysSts->AmpSts.currRvsSpuriousAlm = RvsSpuriousAlarmFlag;

				if ((g_SysSts->AmpSts.RvsSpuriousAlmStart == FALSE) && (g_IRoSts->IRoAlm.RvsSpurious == ALARM))	//2018-07-30	//Alarm count First check
				{	
					g_SysSts->AmpSts.RvsSpuriousAlmStart = TRUE;
				}

				if ((g_IRoSts->IRoAlm.RvsSpurious == ALARM) && (g_IRoSts->IRoAlm.SuppressionReset_RvsSpurious == NORMAL))	
				{
					if (++g_SysSts->AmpSts.RvsSpuriousAlmCnt >= 3)  
					{
						g_SysSts->AmpSts.RvsSpuriousAlmCnt = 10;
						if (g_SysSts->AmpSts.RvsSpuriousSuppression120MinAlmCnt < AUTO_RESET_120MIN)
						{
							g_IRoSts->IRoAlm.SuppressionReset_RvsSpurious = ALARM;		//2018-07-30 UDA 3회후 바로 Sup 알람 
						}
						else	// 120Min over 
						{
							RvsSpuriousSuppressionBufferClear(FALSE);				//Alarm Clear X, Buffer Clear O
						}
					}
				}
			}

			if (g_SysSts->AmpSts.RvsSpuriousAlmStart == TRUE)
			{
				if (g_SysSts->AmpSts.RvsSpuriousSuppression120MinAlmCnt++ > AUTO_RESET_120MIN)
				{
					g_SysSts->AmpSts.RvsSpuriousAlmStart = FALSE;
					g_SysSts->AmpSts.RvsSpuriousSuppression120MinAlmCnt = 0;		//120Min Restart
					g_SysSts->AmpSts.RvsSpuriousAlmCnt = 0;						//2018-10-08 UDA Count Clear
				}
			}
		}
		else
		{
			RvsSpuriousSuppressionBufferClear(TRUE);				//Alarm, Clear
		}

#endif /* NEVER */
	
#endif

}
////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////

#endif /* NEVER */


#if 1
////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////
// Digital, PD Shutdown
////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////
void DigPdShutdownChk(void)
{
	INT8U DtuOkChk = FALSE;
	INT8U AmpInx = 0; 		//2017-01-24 tnl
	if (TimeOverCheck(TimerOpticAlarmSD_S))
	{
		TimerRegist(TimerOpticAlarmSD_S, Time100mSec);

		if (GetiRoRcuType() == __MiBOS_IRO_MIMO)
		{
			if ((g_SysSts->OduSts.Odu_FirstRecive[DTU_SISO] == TRUE) && (g_SysSts->OduSts.Odu_FirstRecive[DTU_MIMO] == TRUE))
			{
				 DtuOkChk = TRUE;
			}
			else DtuOkChk = FALSE;
		}
		else
		{
			if (g_SysSts->OduSts.Odu_FirstRecive[DTU_SISO] == TRUE) DtuOkChk = TRUE;
			else 													DtuOkChk = FALSE;
		}
		if (DtuOkChk == TRUE)
		{
			DigitalBoardAlarmShutDownCheck();
			PDAlarmShutDownCheck();

			for ( AmpInx = 0; AmpInx < PAU_MAX; AmpInx++)		//2017-01-24 tnl
			{
				LocalAlarmShutDownCheck(AmpInx);
//2022-03-14 skts park				DeviceFailAlarmShutDownCheck(AmpInx);			//2017-03-08
			}
		}
	}
}

INT8U Pd_Dig_Sd_Check(void)		//2025 pncr 25-12-03
{
	INT8U Ret = FALSE;
	if ((g_SysSts->SDSts.SdStep_DigBD == _ShutDown) ||
	    (g_SysSts->SDSts.SdStep_PD    == _ShutDown) )
	{
		Ret = TRUE;
	}

	return Ret;
}

void DigitalBD_SD_Clear(void)
{
	//Digital Board, PD Alarm
	g_SysSts->SDSts.SdStep_DigBD = _CheckStart;
	g_SysSts->SDSts.SdCheckTime_DigBD = 10;		//1.0 Sec
	g_SysSts->SDSts.SdWaitCnt_DigBD = 0;

	g_SysSts->SDSts.SdStep_PD = _CheckStart;
	g_SysSts->SDSts.SdCheckTime_PD = 10;		//1.0 Sec
	g_SysSts->SDSts.SdWaitCnt_PD = 0;	


	if (DebugCheckFunc(DEBUG_3TH_DIG_PD_ALM, DEBUG_2ND_RX_ENABLE)) 
	{
		fw_dbgf( D_COM_CK, VT_BLUE "\n" VT_END);
	}		
}	

void DigitalBoardAlarmShutDownCheck(void)
{
	if (DebugCheckFunc(DEBUG_3TH_DIG_PD_ALM, DEBUG_2ND_RX_ENABLE)) 
	{
		fw_dbgf( D_COM_CK, VT_BLUE "AroRingConnect[%d]\n" VT_END, g_IRoSts->AroRingConnect);
	}
	
	//2015-12-07
	if (AmhsConnectionRo((ST_SubIDStr *)&g_SysSts->SysSubID) == TRUE)	//2016-01-18
	{
		if (g_IRoSts->AroRingConnect == RING_SWITCHING)
		{
			if (g_SysSts->SDSts.SdStep_DigBD == _CheckStart) return;
		}
	}

	if(g_SysSts->SDSts.SdCheckTime_DigBD > 0) g_SysSts->SDSts.SdCheckTime_DigBD--;


	if (DebugCheckFunc(DEBUG_3TH_DIG_PD_ALM, DEBUG_2ND_RX_ENABLE)) 
	{
		fw_dbgf( D_COM_CK, VT_BLUE "SdStep_DigBD[%d]\n" VT_END, 		g_SysSts->SDSts.SdStep_DigBD);
		fw_dbgf( D_COM_CK, VT_BLUE "SdCheckTime_DigBD[%d]\n" VT_END, 	g_SysSts->SDSts.SdCheckTime_DigBD);
		fw_dbgf( D_COM_CK, VT_BLUE "SdWaitCnt_DigBD[%d]\n" VT_END, 		g_SysSts->SDSts.SdWaitCnt_DigBD);
		fw_dbgf( D_COM_CK, VT_BLUE "SdStep_DigBD[%d]\n" VT_END, 		g_SysSts->SDSts.SdStep_DigBD);
	}

	switch(g_SysSts->SDSts.SdStep_DigBD)
	{	
		case _CheckStart : 
			if (g_IRoSts->IRoAlm.DigtalBDFail == ALARM)		
			{
				if (g_SysSts->SDSts.SdWaitCnt_DigBD++ > 20)	// 2 Sec	
				{
					//Data
					if((g_IRoSts->FwdAmpOnOff_WLte21_S == ENABLE) && (g_SysSts->AmpSts.PauRealAmpOnOff[PAU_WLTE21_S_INX] == ENABLE))		g_PauCtrl[PAU_WLTE21_S_INX].Amp_Ctrl.FwdAmpOnOff 	= DISABLE;			//2020-06-05 20pncr
					if((g_IRoSts->FwdAmpOnOff_2G_Lte08_S == ENABLE) && (g_SysSts->AmpSts.PauRealAmpOnOff[PAU_2G_LTE08_S_INX] == ENABLE)) 	g_PauCtrl[PAU_2G_LTE08_S_INX].Amp_Ctrl.FwdAmpOnOff 	= DISABLE;			//2020-06-05 20pncr
					if((g_IRoSts->FwdAmpOnOff_Lte18_S == ENABLE) && (g_SysSts->AmpSts.PauRealAmpOnOff[PAU_LTE18_S_INX] == ENABLE)) 			g_PauCtrl[PAU_LTE18_S_INX].Amp_Ctrl.FwdAmpOnOff 	= DISABLE;			//2020-06-05 20pncr
					if((g_IRoSts->FwdAmpOnOff_Lte26_S == ENABLE) && (g_SysSts->AmpSts.PauRealAmpOnOff[PAU_LTE26_S_INX] == ENABLE)) 			g_PauCtrl[PAU_LTE26_S_INX].Amp_Ctrl.FwdAmpOnOff 	= DISABLE;			//2020-06-05 20pncr
					if (GetiRoRcuType() == __MiBOS_IRO_MIMO)
					{
						if((g_IRoSts->FwdAmpOnOff_WLte21_M == ENABLE) && (g_SysSts->AmpSts.PauRealAmpOnOff[PAU_WLTE21_M_INX] == ENABLE)) 	g_PauCtrl[PAU_WLTE21_M_INX].Amp_Ctrl.FwdAmpOnOff 	= DISABLE;			//2020-06-05 20pncr
						if((g_IRoSts->FwdAmpOnOff_Lte08_M == ENABLE) && (g_SysSts->AmpSts.PauRealAmpOnOff[PAU_LTE08_M_INX] == ENABLE)) 		g_PauCtrl[PAU_LTE08_M_INX].Amp_Ctrl.FwdAmpOnOff 	= DISABLE;			//2020-06-05 20pncr
						if((g_IRoSts->FwdAmpOnOff_Lte18_M == ENABLE) && (g_SysSts->AmpSts.PauRealAmpOnOff[PAU_LTE18_M_INX] == ENABLE)) 		g_PauCtrl[PAU_LTE18_M_INX].Amp_Ctrl.FwdAmpOnOff 	= DISABLE;			//2020-06-05 20pncr
						if((g_IRoSts->FwdAmpOnOff_Lte26_M == ENABLE) && (g_SysSts->AmpSts.PauRealAmpOnOff[PAU_LTE26_M_INX] == ENABLE)) 		g_PauCtrl[PAU_LTE26_M_INX].Amp_Ctrl.FwdAmpOnOff 	= DISABLE;			//2020-06-05 20pncr
					}
					//Flag
					if((g_IRoSts->FwdAmpOnOff_WLte21_S == ENABLE) && (g_SysSts->AmpSts.PauRealAmpOnOff[PAU_WLTE21_S_INX] == ENABLE)) 		g_PauCtrl[PAU_WLTE21_S_INX].Amp_Ctrl.Flag.FwdAmpOnOff 	= AmpUseFlagReturnFunc(PAU_WLTE21_S_INX);		//2020-06-05 20pncr
					if((g_IRoSts->FwdAmpOnOff_2G_Lte08_S == ENABLE) && (g_SysSts->AmpSts.PauRealAmpOnOff[PAU_2G_LTE08_S_INX] == ENABLE)) 	g_PauCtrl[PAU_2G_LTE08_S_INX].Amp_Ctrl.Flag.FwdAmpOnOff = AmpUseFlagReturnFunc(PAU_2G_LTE08_S_INX);		//2020-06-05 20pncr
					if((g_IRoSts->FwdAmpOnOff_Lte18_S == ENABLE) && (g_SysSts->AmpSts.PauRealAmpOnOff[PAU_LTE18_S_INX] == ENABLE)) 			g_PauCtrl[PAU_LTE18_S_INX].Amp_Ctrl.Flag.FwdAmpOnOff 	= AmpUseFlagReturnFunc(PAU_LTE18_S_INX);		//2020-06-05 20pncr
					if((g_IRoSts->FwdAmpOnOff_Lte26_S == ENABLE) && (g_SysSts->AmpSts.PauRealAmpOnOff[PAU_LTE26_S_INX] == ENABLE)) 			g_PauCtrl[PAU_LTE26_S_INX].Amp_Ctrl.Flag.FwdAmpOnOff 	= AmpUseFlagReturnFunc(PAU_LTE26_S_INX);		//2020-06-05 20pncr
					if (GetiRoRcuType() == __MiBOS_IRO_MIMO)
					{
						if((g_IRoSts->FwdAmpOnOff_WLte21_M == ENABLE) && (g_SysSts->AmpSts.PauRealAmpOnOff[PAU_WLTE21_M_INX] == ENABLE)) 	g_PauCtrl[PAU_WLTE21_M_INX].Amp_Ctrl.Flag.FwdAmpOnOff 	= AmpUseFlagReturnFunc(PAU_WLTE21_M_INX);	//2020-06-05 20pncr
						if((g_IRoSts->FwdAmpOnOff_Lte08_M == ENABLE) && (g_SysSts->AmpSts.PauRealAmpOnOff[PAU_LTE08_M_INX] == ENABLE)) 		g_PauCtrl[PAU_LTE08_M_INX].Amp_Ctrl.Flag.FwdAmpOnOff 	= AmpUseFlagReturnFunc(PAU_LTE08_M_INX);	//2020-06-05 20pncr
						if((g_IRoSts->FwdAmpOnOff_Lte18_M == ENABLE) && (g_SysSts->AmpSts.PauRealAmpOnOff[PAU_LTE18_M_INX] == ENABLE)) 		g_PauCtrl[PAU_LTE18_M_INX].Amp_Ctrl.Flag.FwdAmpOnOff 	= AmpUseFlagReturnFunc(PAU_LTE18_M_INX);	//2020-06-05 20pncr
						if((g_IRoSts->FwdAmpOnOff_Lte26_M == ENABLE) && (g_SysSts->AmpSts.PauRealAmpOnOff[PAU_LTE26_M_INX] == ENABLE)) 		g_PauCtrl[PAU_LTE26_M_INX].Amp_Ctrl.Flag.FwdAmpOnOff 	= AmpUseFlagReturnFunc(PAU_LTE26_M_INX);	//2020-06-05 20pncr
					}


					g_SysSts->SDSts.SdWaitCnt_DigBD = 0;
					g_SysSts->SDSts.SdCheckTime_DigBD = 10;		//1.0 Sec
					g_SysSts->SDSts.SdStep_DigBD = _ShutDown;
				}
			}
			else 
			{
				g_SysSts->SDSts.SdCheckTime_DigBD = 10;		//1.0 Sec
				g_SysSts->SDSts.SdWaitCnt_DigBD = 0;
			}
		break;	

		case _ShutDown:
			if (g_SysSts->AlmSts.SDDigitalBDAlarm == NORMAL)	//(g_IRoSts->IRoAlm.DigtalBDFail == NORMAL)		
			{
				if (g_SysSts->SDSts.SdWaitCnt_DigBD++ > 200)	//2013-11-15 10Sec   15)	//1.5 Sec
				{
					//Data
					if(g_IRoSts->FwdAmpOnOff_WLte21_S == ENABLE) 	g_PauCtrl[PAU_WLTE21_S_INX].Amp_Ctrl.FwdAmpOnOff 	= ENABLE;
					if(g_IRoSts->FwdAmpOnOff_2G_Lte08_S == ENABLE) 	g_PauCtrl[PAU_2G_LTE08_S_INX].Amp_Ctrl.FwdAmpOnOff 	= ENABLE;
					if(g_IRoSts->FwdAmpOnOff_Lte18_S == ENABLE) 	g_PauCtrl[PAU_LTE18_S_INX].Amp_Ctrl.FwdAmpOnOff 	= ENABLE;
					if(g_IRoSts->FwdAmpOnOff_Lte26_S == ENABLE) 	g_PauCtrl[PAU_LTE26_S_INX].Amp_Ctrl.FwdAmpOnOff 	= ENABLE;
					if (GetiRoRcuType() == __MiBOS_IRO_MIMO)
					{
						if(g_IRoSts->FwdAmpOnOff_WLte21_M == ENABLE) 	g_PauCtrl[PAU_WLTE21_M_INX].Amp_Ctrl.FwdAmpOnOff 	= ENABLE;
						if(g_IRoSts->FwdAmpOnOff_Lte08_M == ENABLE) 	g_PauCtrl[PAU_LTE08_M_INX].Amp_Ctrl.FwdAmpOnOff 	= ENABLE;
						if(g_IRoSts->FwdAmpOnOff_Lte18_M == ENABLE) 	g_PauCtrl[PAU_LTE18_M_INX].Amp_Ctrl.FwdAmpOnOff 	= ENABLE;
						if(g_IRoSts->FwdAmpOnOff_Lte26_M == ENABLE) 	g_PauCtrl[PAU_LTE26_M_INX].Amp_Ctrl.FwdAmpOnOff 	= ENABLE;
					}
					//Flag
					if(g_IRoSts->FwdAmpOnOff_WLte21_S == ENABLE) 	g_PauCtrl[PAU_WLTE21_S_INX].Amp_Ctrl.Flag.FwdAmpOnOff 	= AmpUseFlagReturnFunc(PAU_WLTE21_S_INX);
					if(g_IRoSts->FwdAmpOnOff_2G_Lte08_S == ENABLE) 	g_PauCtrl[PAU_2G_LTE08_S_INX].Amp_Ctrl.Flag.FwdAmpOnOff = AmpUseFlagReturnFunc(PAU_2G_LTE08_S_INX);
					if(g_IRoSts->FwdAmpOnOff_Lte18_S == ENABLE) 	g_PauCtrl[PAU_LTE18_S_INX].Amp_Ctrl.Flag.FwdAmpOnOff 	= AmpUseFlagReturnFunc(PAU_LTE18_S_INX);
					if(g_IRoSts->FwdAmpOnOff_Lte26_S == ENABLE) 	g_PauCtrl[PAU_LTE26_S_INX].Amp_Ctrl.Flag.FwdAmpOnOff 	= AmpUseFlagReturnFunc(PAU_LTE26_S_INX);
					if (GetiRoRcuType() == __MiBOS_IRO_MIMO)
					{
						if(g_IRoSts->FwdAmpOnOff_WLte21_M == ENABLE) 	g_PauCtrl[PAU_WLTE21_M_INX].Amp_Ctrl.Flag.FwdAmpOnOff 	= AmpUseFlagReturnFunc(PAU_WLTE21_M_INX);
						if(g_IRoSts->FwdAmpOnOff_Lte08_M == ENABLE) 	g_PauCtrl[PAU_LTE08_M_INX].Amp_Ctrl.Flag.FwdAmpOnOff 	= AmpUseFlagReturnFunc(PAU_LTE08_M_INX);
						if(g_IRoSts->FwdAmpOnOff_Lte18_M == ENABLE) 	g_PauCtrl[PAU_LTE18_M_INX].Amp_Ctrl.Flag.FwdAmpOnOff 	= AmpUseFlagReturnFunc(PAU_LTE18_M_INX);
						if(g_IRoSts->FwdAmpOnOff_Lte26_M == ENABLE) 	g_PauCtrl[PAU_LTE26_M_INX].Amp_Ctrl.Flag.FwdAmpOnOff 	= AmpUseFlagReturnFunc(PAU_LTE26_M_INX);
					}

					
					g_SysSts->SDSts.SdWaitCnt_DigBD = 0;
					//2016-07-05	g_SysSts->SDSts.SdCheckTime_DigBD = 10;		//1.0 Sec
					//2016-07-05	g_SysSts->SDSts.SdStep_DigBD = _CheckStart;
					
					g_SysSts->SDSts.SdCheckTime_DigBD = 50;		//2016-08-09 pncr	//5.0 Sec
					g_SysSts->SDSts.SdStep_DigBD = _Waiting;	//2016-08-09 pncr	
				}
			}
			else 
			{
				g_SysSts->SDSts.SdCheckTime_DigBD = 10;		//1.0 Sec
				g_SysSts->SDSts.SdWaitCnt_DigBD = 0;

				//AMP OFF 원인	//2025 pncr 25-12-03
				if ((AmpUseFlagReturnFunc(PAU_WLTE21_S_INX) == _USE)   && (g_SysSts->AmpSts.PauRealAmpOnOff[PAU_WLTE21_S_INX])) 	g_IRoSts->FwdAmpOffCase_WLte21_S = PauDigitalBoard;
				if ((AmpUseFlagReturnFunc(PAU_2G_LTE08_S_INX) == _USE) && (g_SysSts->AmpSts.PauRealAmpOnOff[PAU_2G_LTE08_S_INX])) 	g_IRoSts->FwdAmpOffCase_2G_Lte08_S = PauDigitalBoard;
				if ((AmpUseFlagReturnFunc(PAU_LTE18_S_INX) == _USE)    && (g_SysSts->AmpSts.PauRealAmpOnOff[PAU_LTE18_S_INX])) 		g_IRoSts->FwdAmpOffCase_Lte18_S = PauDigitalBoard;
				if ((AmpUseFlagReturnFunc(PAU_LTE26_S_INX) == _USE)    && (g_SysSts->AmpSts.PauRealAmpOnOff[PAU_LTE26_S_INX])) 		g_IRoSts->FwdAmpOffCase_Lte26_S = PauDigitalBoard;
				if (GetiRoRcuType() == __MiBOS_IRO_MIMO)
				{
					if ((AmpUseFlagReturnFunc(PAU_WLTE21_M_INX) == _USE)   && (g_SysSts->AmpSts.PauRealAmpOnOff[PAU_WLTE21_M_INX])) 	g_IRoSts->FwdAmpOffCase_WLte21_M = PauDigitalBoard;
					if ((AmpUseFlagReturnFunc(PAU_LTE08_M_INX) == _USE)    && (g_SysSts->AmpSts.PauRealAmpOnOff[PAU_LTE08_M_INX])) 		g_IRoSts->FwdAmpOffCase_Lte08_M = PauDigitalBoard;
					if ((AmpUseFlagReturnFunc(PAU_LTE18_M_INX) == _USE)    && (g_SysSts->AmpSts.PauRealAmpOnOff[PAU_LTE18_M_INX])) 		g_IRoSts->FwdAmpOffCase_Lte18_M = PauDigitalBoard;
					if ((AmpUseFlagReturnFunc(PAU_LTE26_M_INX) == _USE)    && (g_SysSts->AmpSts.PauRealAmpOnOff[PAU_LTE26_M_INX])) 		g_IRoSts->FwdAmpOffCase_Lte26_M = PauDigitalBoard;
				}
#if 1
				//Amp Recheck 2016-08-25
				//Data
				if(g_SysSts->AmpSts.PauRealAmpOnOff[PAU_WLTE21_S_INX] == ENABLE) 		g_PauCtrl[PAU_WLTE21_S_INX].Amp_Ctrl.FwdAmpOnOff 	= DISABLE;
				if(g_SysSts->AmpSts.PauRealAmpOnOff[PAU_2G_LTE08_S_INX] == ENABLE) 		g_PauCtrl[PAU_2G_LTE08_S_INX].Amp_Ctrl.FwdAmpOnOff 	= DISABLE;
				if(g_SysSts->AmpSts.PauRealAmpOnOff[PAU_LTE18_S_INX] == ENABLE) 		g_PauCtrl[PAU_LTE18_S_INX].Amp_Ctrl.FwdAmpOnOff 	= DISABLE;
				if(g_SysSts->AmpSts.PauRealAmpOnOff[PAU_LTE26_S_INX] == ENABLE) 		g_PauCtrl[PAU_LTE26_S_INX].Amp_Ctrl.FwdAmpOnOff 	= DISABLE;
				if (GetiRoRcuType() == __MiBOS_IRO_MIMO)
				{
					if(g_SysSts->AmpSts.PauRealAmpOnOff[PAU_WLTE21_M_INX] == ENABLE)  	g_PauCtrl[PAU_WLTE21_M_INX].Amp_Ctrl.FwdAmpOnOff 	= DISABLE;
					if(g_SysSts->AmpSts.PauRealAmpOnOff[PAU_LTE08_M_INX] == ENABLE)		g_PauCtrl[PAU_LTE08_M_INX].Amp_Ctrl.FwdAmpOnOff 	= DISABLE;
					if(g_SysSts->AmpSts.PauRealAmpOnOff[PAU_LTE18_M_INX] == ENABLE) 	g_PauCtrl[PAU_LTE18_M_INX].Amp_Ctrl.FwdAmpOnOff 	= DISABLE;
					if(g_SysSts->AmpSts.PauRealAmpOnOff[PAU_LTE26_M_INX] == ENABLE) 	g_PauCtrl[PAU_LTE26_M_INX].Amp_Ctrl.FwdAmpOnOff 	= DISABLE;
				}
				//Flag
				if(g_SysSts->AmpSts.PauRealAmpOnOff[PAU_WLTE21_S_INX] == ENABLE) 		g_PauCtrl[PAU_WLTE21_S_INX].Amp_Ctrl.Flag.FwdAmpOnOff 	= AmpUseFlagReturnFunc(PAU_WLTE21_S_INX);
				if(g_SysSts->AmpSts.PauRealAmpOnOff[PAU_2G_LTE08_S_INX] == ENABLE) 		g_PauCtrl[PAU_2G_LTE08_S_INX].Amp_Ctrl.Flag.FwdAmpOnOff = AmpUseFlagReturnFunc(PAU_2G_LTE08_S_INX);
				if(g_SysSts->AmpSts.PauRealAmpOnOff[PAU_LTE18_S_INX] == ENABLE) 		g_PauCtrl[PAU_LTE18_S_INX].Amp_Ctrl.Flag.FwdAmpOnOff 	= AmpUseFlagReturnFunc(PAU_LTE18_S_INX);
				if(g_SysSts->AmpSts.PauRealAmpOnOff[PAU_LTE26_S_INX] == ENABLE) 		g_PauCtrl[PAU_LTE26_S_INX].Amp_Ctrl.Flag.FwdAmpOnOff 	= AmpUseFlagReturnFunc(PAU_LTE26_S_INX);
				if (GetiRoRcuType() == __MiBOS_IRO_MIMO)
				{
					if(g_SysSts->AmpSts.PauRealAmpOnOff[PAU_WLTE21_M_INX] == ENABLE)  	g_PauCtrl[PAU_WLTE21_M_INX].Amp_Ctrl.Flag.FwdAmpOnOff 	= AmpUseFlagReturnFunc(PAU_WLTE21_M_INX);
					if(g_SysSts->AmpSts.PauRealAmpOnOff[PAU_LTE08_M_INX] == ENABLE)		g_PauCtrl[PAU_LTE08_M_INX].Amp_Ctrl.Flag.FwdAmpOnOff 	= AmpUseFlagReturnFunc(PAU_LTE08_M_INX);
					if(g_SysSts->AmpSts.PauRealAmpOnOff[PAU_LTE18_M_INX] == ENABLE) 	g_PauCtrl[PAU_LTE18_M_INX].Amp_Ctrl.Flag.FwdAmpOnOff 	= AmpUseFlagReturnFunc(PAU_LTE18_M_INX);
					if(g_SysSts->AmpSts.PauRealAmpOnOff[PAU_LTE26_M_INX] == ENABLE) 	g_PauCtrl[PAU_LTE26_M_INX].Amp_Ctrl.Flag.FwdAmpOnOff 	= AmpUseFlagReturnFunc(PAU_LTE26_M_INX);
				}
#endif /* NEVER */
			}
		break;

		//2016-08-09 pncr
		case _Waiting:
			if (g_SysSts->SDSts.SdCheckTime_DigBD == 0)
			{
				g_SysSts->SDSts.SdWaitCnt_DigBD= 0;
				g_SysSts->SDSts.SdCheckTime_DigBD= 10;		//1.0 Sec
				g_SysSts->SDSts.SdStep_DigBD= _CheckStart;
			}
		break;
		//			
	}
}


/*
void PDAlarm_SD_Clear(void)
{
	SdStep_PD = _CheckStart;
	SdCheckTime_PD = 10;		//1.0 Sec
	SdWaitCnt_PD = 0;
}
*/

void PDAlarmShutDownCheck(void)
{
	if (DebugCheckFunc(DEBUG_3TH_DIG_PD_ALM, DEBUG_2ND_RX_ENABLE)) 
	{
		fw_dbgf( D_COM_CK, VT_BLUE "SdStep_PD[%d]\n" VT_END, 		g_SysSts->SDSts.SdStep_PD);
		fw_dbgf( D_COM_CK, VT_BLUE "SdCheckTime_PD[%d]\n" VT_END, 	g_SysSts->SDSts.SdCheckTime_PD);
		fw_dbgf( D_COM_CK, VT_BLUE "SdWaitCnt_PD[%d]\n" VT_END, 	g_SysSts->SDSts.SdWaitCnt_PD);
		fw_dbgf( D_COM_CK, VT_BLUE "SdStep_PD[%d]\n" VT_END, 		g_SysSts->SDSts.SdStep_PD);
	}

	//2015-12-07
	if (g_SysSts->SDSts.SdStep_DigBD == _ShutDown) return;


	if(g_SysSts->SDSts.SdCheckTime_PD> 0) g_SysSts->SDSts.SdCheckTime_PD--;

	switch(g_SysSts->SDSts.SdStep_PD)
	{	
		case _CheckStart : 
			if (g_IRoSts->IRoAlm.PD0Fail == ALARM)		
			{
				if (g_SysSts->SDSts.SdWaitCnt_PD++ > 20)	// 2 Sec	
				{
					//Data
					if((g_IRoSts->FwdAmpOnOff_WLte21_S == ENABLE) && (g_SysSts->AmpSts.PauRealAmpOnOff[PAU_WLTE21_S_INX] == ENABLE))		g_PauCtrl[PAU_WLTE21_S_INX].Amp_Ctrl.FwdAmpOnOff 	= DISABLE;			//2020-06-05 20pncr
					if((g_IRoSts->FwdAmpOnOff_2G_Lte08_S == ENABLE) && (g_SysSts->AmpSts.PauRealAmpOnOff[PAU_2G_LTE08_S_INX] == ENABLE)) 	g_PauCtrl[PAU_2G_LTE08_S_INX].Amp_Ctrl.FwdAmpOnOff 	= DISABLE;			//2020-06-05 20pncr
					if((g_IRoSts->FwdAmpOnOff_Lte18_S == ENABLE) && (g_SysSts->AmpSts.PauRealAmpOnOff[PAU_LTE18_S_INX] == ENABLE)) 			g_PauCtrl[PAU_LTE18_S_INX].Amp_Ctrl.FwdAmpOnOff 	= DISABLE;			//2020-06-05 20pncr
					if((g_IRoSts->FwdAmpOnOff_Lte26_S == ENABLE) && (g_SysSts->AmpSts.PauRealAmpOnOff[PAU_LTE26_S_INX] == ENABLE)) 			g_PauCtrl[PAU_LTE26_S_INX].Amp_Ctrl.FwdAmpOnOff 	= DISABLE;			//2020-06-05 20pncr
					if (GetiRoRcuType() == __MiBOS_IRO_MIMO)
					{
						if((g_IRoSts->FwdAmpOnOff_WLte21_M == ENABLE) && (g_SysSts->AmpSts.PauRealAmpOnOff[PAU_WLTE21_M_INX] == ENABLE)) 	g_PauCtrl[PAU_WLTE21_M_INX].Amp_Ctrl.FwdAmpOnOff 	= DISABLE;			//2020-06-05 20pncr
						if((g_IRoSts->FwdAmpOnOff_Lte08_M == ENABLE) && (g_SysSts->AmpSts.PauRealAmpOnOff[PAU_LTE08_M_INX] == ENABLE)) 		g_PauCtrl[PAU_LTE08_M_INX].Amp_Ctrl.FwdAmpOnOff 	= DISABLE;			//2020-06-05 20pncr
						if((g_IRoSts->FwdAmpOnOff_Lte18_M == ENABLE) && (g_SysSts->AmpSts.PauRealAmpOnOff[PAU_LTE18_M_INX] == ENABLE)) 		g_PauCtrl[PAU_LTE18_M_INX].Amp_Ctrl.FwdAmpOnOff 	= DISABLE;			//2020-06-05 20pncr
						if((g_IRoSts->FwdAmpOnOff_Lte26_M == ENABLE) && (g_SysSts->AmpSts.PauRealAmpOnOff[PAU_LTE26_M_INX] == ENABLE)) 		g_PauCtrl[PAU_LTE26_M_INX].Amp_Ctrl.FwdAmpOnOff 	= DISABLE;			//2020-06-05 20pncr
					}
					//Flag
					if((g_IRoSts->FwdAmpOnOff_WLte21_S == ENABLE) && (g_SysSts->AmpSts.PauRealAmpOnOff[PAU_WLTE21_S_INX] == ENABLE)) 		g_PauCtrl[PAU_WLTE21_S_INX].Amp_Ctrl.Flag.FwdAmpOnOff 	= AmpUseFlagReturnFunc(PAU_WLTE21_S_INX);		//2020-06-05 20pncr
					if((g_IRoSts->FwdAmpOnOff_2G_Lte08_S == ENABLE) && (g_SysSts->AmpSts.PauRealAmpOnOff[PAU_2G_LTE08_S_INX] == ENABLE)) 	g_PauCtrl[PAU_2G_LTE08_S_INX].Amp_Ctrl.Flag.FwdAmpOnOff = AmpUseFlagReturnFunc(PAU_2G_LTE08_S_INX);		//2020-06-05 20pncr
					if((g_IRoSts->FwdAmpOnOff_Lte18_S == ENABLE) && (g_SysSts->AmpSts.PauRealAmpOnOff[PAU_LTE18_S_INX] == ENABLE)) 			g_PauCtrl[PAU_LTE18_S_INX].Amp_Ctrl.Flag.FwdAmpOnOff 	= AmpUseFlagReturnFunc(PAU_LTE18_S_INX);		//2020-06-05 20pncr
					if((g_IRoSts->FwdAmpOnOff_Lte26_S == ENABLE) && (g_SysSts->AmpSts.PauRealAmpOnOff[PAU_LTE26_S_INX] == ENABLE)) 			g_PauCtrl[PAU_LTE26_S_INX].Amp_Ctrl.Flag.FwdAmpOnOff 	= AmpUseFlagReturnFunc(PAU_LTE26_S_INX);		//2020-06-05 20pncr
					if (GetiRoRcuType() == __MiBOS_IRO_MIMO)
					{
						if((g_IRoSts->FwdAmpOnOff_WLte21_M == ENABLE) && (g_SysSts->AmpSts.PauRealAmpOnOff[PAU_WLTE21_M_INX] == ENABLE)) 	g_PauCtrl[PAU_WLTE21_M_INX].Amp_Ctrl.Flag.FwdAmpOnOff 	= AmpUseFlagReturnFunc(PAU_WLTE21_M_INX);	//2020-06-05 20pncr
						if((g_IRoSts->FwdAmpOnOff_Lte08_M == ENABLE) && (g_SysSts->AmpSts.PauRealAmpOnOff[PAU_LTE08_M_INX] == ENABLE)) 		g_PauCtrl[PAU_LTE08_M_INX].Amp_Ctrl.Flag.FwdAmpOnOff 	= AmpUseFlagReturnFunc(PAU_LTE08_M_INX);	//2020-06-05 20pncr
						if((g_IRoSts->FwdAmpOnOff_Lte18_M == ENABLE) && (g_SysSts->AmpSts.PauRealAmpOnOff[PAU_LTE18_M_INX] == ENABLE)) 		g_PauCtrl[PAU_LTE18_M_INX].Amp_Ctrl.Flag.FwdAmpOnOff 	= AmpUseFlagReturnFunc(PAU_LTE18_M_INX);	//2020-06-05 20pncr
						if((g_IRoSts->FwdAmpOnOff_Lte26_M == ENABLE) && (g_SysSts->AmpSts.PauRealAmpOnOff[PAU_LTE26_M_INX] == ENABLE)) 		g_PauCtrl[PAU_LTE26_M_INX].Amp_Ctrl.Flag.FwdAmpOnOff 	= AmpUseFlagReturnFunc(PAU_LTE26_M_INX);	//2020-06-05 20pncr
					}
			
					g_SysSts->SDSts.SdWaitCnt_PD= 0;
					g_SysSts->SDSts.SdCheckTime_PD= 10;		//1.0 Sec
					g_SysSts->SDSts.SdStep_PD= _ShutDown;
				}
			}
			else 
			{
				g_SysSts->SDSts.SdCheckTime_PD= 10;		//1.0 Sec
				g_SysSts->SDSts.SdWaitCnt_PD= 0;
			}
		break;	

		case _ShutDown:
			if (g_SysSts->AlmSts.SDPDAlarm == NORMAL)//(g_IRoSts->IRoAlm.PD0Fail == NORMAL)		
			{
				if (g_SysSts->SDSts.SdWaitCnt_PD++ > 200)	//2013-11-15 10Sec  15)	//1.5 Sec
				{
					//Data
					if(g_IRoSts->FwdAmpOnOff_WLte21_S == ENABLE) 	g_PauCtrl[PAU_WLTE21_S_INX].Amp_Ctrl.FwdAmpOnOff 	= ENABLE;
					if(g_IRoSts->FwdAmpOnOff_2G_Lte08_S == ENABLE) 	g_PauCtrl[PAU_2G_LTE08_S_INX].Amp_Ctrl.FwdAmpOnOff 	= ENABLE;
					if(g_IRoSts->FwdAmpOnOff_Lte18_S == ENABLE) 	g_PauCtrl[PAU_LTE18_S_INX].Amp_Ctrl.FwdAmpOnOff 	= ENABLE;
					if(g_IRoSts->FwdAmpOnOff_Lte26_S == ENABLE) 	g_PauCtrl[PAU_LTE26_S_INX].Amp_Ctrl.FwdAmpOnOff 	= ENABLE;
					if (GetiRoRcuType() == __MiBOS_IRO_MIMO)
					{
						if(g_IRoSts->FwdAmpOnOff_WLte21_M == ENABLE) 	g_PauCtrl[PAU_WLTE21_M_INX].Amp_Ctrl.FwdAmpOnOff 	= ENABLE;
						if(g_IRoSts->FwdAmpOnOff_Lte08_M == ENABLE) 	g_PauCtrl[PAU_LTE08_M_INX].Amp_Ctrl.FwdAmpOnOff 	= ENABLE;
						if(g_IRoSts->FwdAmpOnOff_Lte18_M == ENABLE) 	g_PauCtrl[PAU_LTE18_M_INX].Amp_Ctrl.FwdAmpOnOff 	= ENABLE;
						if(g_IRoSts->FwdAmpOnOff_Lte26_M == ENABLE) 	g_PauCtrl[PAU_LTE26_M_INX].Amp_Ctrl.FwdAmpOnOff 	= ENABLE;
					}
					//Flag
					if(g_IRoSts->FwdAmpOnOff_WLte21_S == ENABLE) 	g_PauCtrl[PAU_WLTE21_S_INX].Amp_Ctrl.Flag.FwdAmpOnOff 	= AmpUseFlagReturnFunc(PAU_WLTE21_S_INX);
					if(g_IRoSts->FwdAmpOnOff_2G_Lte08_S == ENABLE) 	g_PauCtrl[PAU_2G_LTE08_S_INX].Amp_Ctrl.Flag.FwdAmpOnOff = AmpUseFlagReturnFunc(PAU_2G_LTE08_S_INX);
					if(g_IRoSts->FwdAmpOnOff_Lte18_S == ENABLE) 	g_PauCtrl[PAU_LTE18_S_INX].Amp_Ctrl.Flag.FwdAmpOnOff 	= AmpUseFlagReturnFunc(PAU_LTE18_S_INX);
					if(g_IRoSts->FwdAmpOnOff_Lte26_S == ENABLE) 	g_PauCtrl[PAU_LTE26_S_INX].Amp_Ctrl.Flag.FwdAmpOnOff 	= AmpUseFlagReturnFunc(PAU_LTE26_S_INX);
					if (GetiRoRcuType() == __MiBOS_IRO_MIMO)
					{
						if(g_IRoSts->FwdAmpOnOff_WLte21_M == ENABLE) 	g_PauCtrl[PAU_WLTE21_M_INX].Amp_Ctrl.Flag.FwdAmpOnOff 	= AmpUseFlagReturnFunc(PAU_WLTE21_M_INX);
						if(g_IRoSts->FwdAmpOnOff_Lte08_M == ENABLE) 	g_PauCtrl[PAU_LTE08_M_INX].Amp_Ctrl.Flag.FwdAmpOnOff 	= AmpUseFlagReturnFunc(PAU_LTE08_M_INX);
						if(g_IRoSts->FwdAmpOnOff_Lte18_M == ENABLE) 	g_PauCtrl[PAU_LTE18_M_INX].Amp_Ctrl.Flag.FwdAmpOnOff 	= AmpUseFlagReturnFunc(PAU_LTE18_M_INX);
						if(g_IRoSts->FwdAmpOnOff_Lte26_M == ENABLE) 	g_PauCtrl[PAU_LTE26_M_INX].Amp_Ctrl.Flag.FwdAmpOnOff 	= AmpUseFlagReturnFunc(PAU_LTE26_M_INX);
					}
					
					g_SysSts->SDSts.SdWaitCnt_PD= 0;
					//2016-07-05	g_SysSts->SDSts.SdCheckTime_PD= 10;		//1.0 Sec
					//2016-07-05	g_SysSts->SDSts.SdStep_PD= _CheckStart;
					g_SysSts->SDSts.SdCheckTime_PD= 50;		//2016-08-09 pncr		//5.0 Sec
					g_SysSts->SDSts.SdStep_PD= _Waiting;	//2016-08-09 pncr	
				}
			}
			else 
			{
				g_SysSts->SDSts.SdCheckTime_PD= 10;		//1.0 Sec
				g_SysSts->SDSts.SdWaitCnt_PD= 0;

				//AMP OFF 원인	//2025 pncr 25-12-03
				if ((AmpUseFlagReturnFunc(PAU_WLTE21_S_INX) == _USE)   && (g_SysSts->AmpSts.PauRealAmpOnOff[PAU_WLTE21_S_INX])) 	g_IRoSts->FwdAmpOffCase_WLte21_S = PauPdFail;
				if ((AmpUseFlagReturnFunc(PAU_2G_LTE08_S_INX) == _USE) && (g_SysSts->AmpSts.PauRealAmpOnOff[PAU_2G_LTE08_S_INX])) 	g_IRoSts->FwdAmpOffCase_2G_Lte08_S = PauPdFail;
				if ((AmpUseFlagReturnFunc(PAU_LTE18_S_INX) == _USE)    && (g_SysSts->AmpSts.PauRealAmpOnOff[PAU_LTE18_S_INX])) 		g_IRoSts->FwdAmpOffCase_Lte18_S = PauPdFail;
				if ((AmpUseFlagReturnFunc(PAU_LTE26_S_INX) == _USE)    && (g_SysSts->AmpSts.PauRealAmpOnOff[PAU_LTE26_S_INX])) 		g_IRoSts->FwdAmpOffCase_Lte26_S = PauPdFail;
				if (GetiRoRcuType() == __MiBOS_IRO_MIMO)
				{
					if ((AmpUseFlagReturnFunc(PAU_WLTE21_M_INX) == _USE)   && (g_SysSts->AmpSts.PauRealAmpOnOff[PAU_WLTE21_M_INX])) 	g_IRoSts->FwdAmpOffCase_WLte21_M = PauPdFail;
					if ((AmpUseFlagReturnFunc(PAU_LTE08_M_INX) == _USE)    && (g_SysSts->AmpSts.PauRealAmpOnOff[PAU_LTE08_M_INX])) 		g_IRoSts->FwdAmpOffCase_Lte08_M = PauPdFail;
					if ((AmpUseFlagReturnFunc(PAU_LTE18_M_INX) == _USE)    && (g_SysSts->AmpSts.PauRealAmpOnOff[PAU_LTE18_M_INX])) 		g_IRoSts->FwdAmpOffCase_Lte18_M = PauPdFail;
					if ((AmpUseFlagReturnFunc(PAU_LTE26_M_INX) == _USE)    && (g_SysSts->AmpSts.PauRealAmpOnOff[PAU_LTE26_M_INX])) 		g_IRoSts->FwdAmpOffCase_Lte26_M = PauPdFail;
				}
#if 1
				//Amp Recheck 2016-08-25
				//Data
				if(g_SysSts->AmpSts.PauRealAmpOnOff[PAU_WLTE21_S_INX] == ENABLE) 		g_PauCtrl[PAU_WLTE21_S_INX].Amp_Ctrl.FwdAmpOnOff 	= DISABLE;
				if(g_SysSts->AmpSts.PauRealAmpOnOff[PAU_2G_LTE08_S_INX] == ENABLE) 		g_PauCtrl[PAU_2G_LTE08_S_INX].Amp_Ctrl.FwdAmpOnOff 	= DISABLE;
				if(g_SysSts->AmpSts.PauRealAmpOnOff[PAU_LTE18_S_INX] == ENABLE) 		g_PauCtrl[PAU_LTE18_S_INX].Amp_Ctrl.FwdAmpOnOff 	= DISABLE;
				if(g_SysSts->AmpSts.PauRealAmpOnOff[PAU_LTE26_S_INX] == ENABLE) 		g_PauCtrl[PAU_LTE26_S_INX].Amp_Ctrl.FwdAmpOnOff 	= DISABLE;
				if (GetiRoRcuType() == __MiBOS_IRO_MIMO)
				{
					if(g_SysSts->AmpSts.PauRealAmpOnOff[PAU_WLTE21_M_INX] == ENABLE)  	g_PauCtrl[PAU_WLTE21_M_INX].Amp_Ctrl.FwdAmpOnOff 	= DISABLE;
					if(g_SysSts->AmpSts.PauRealAmpOnOff[PAU_LTE08_M_INX] == ENABLE)		g_PauCtrl[PAU_LTE08_M_INX].Amp_Ctrl.FwdAmpOnOff 	= DISABLE;
					if(g_SysSts->AmpSts.PauRealAmpOnOff[PAU_LTE18_M_INX] == ENABLE) 	g_PauCtrl[PAU_LTE18_M_INX].Amp_Ctrl.FwdAmpOnOff 	= DISABLE;
					if(g_SysSts->AmpSts.PauRealAmpOnOff[PAU_LTE26_M_INX] == ENABLE) 	g_PauCtrl[PAU_LTE26_M_INX].Amp_Ctrl.FwdAmpOnOff 	= DISABLE;
				}
				//Flag
				if(g_SysSts->AmpSts.PauRealAmpOnOff[PAU_WLTE21_S_INX] == ENABLE) 		g_PauCtrl[PAU_WLTE21_S_INX].Amp_Ctrl.Flag.FwdAmpOnOff 	= AmpUseFlagReturnFunc(PAU_WLTE21_S_INX);
				if(g_SysSts->AmpSts.PauRealAmpOnOff[PAU_2G_LTE08_S_INX] == ENABLE) 		g_PauCtrl[PAU_2G_LTE08_S_INX].Amp_Ctrl.Flag.FwdAmpOnOff = AmpUseFlagReturnFunc(PAU_2G_LTE08_S_INX);
				if(g_SysSts->AmpSts.PauRealAmpOnOff[PAU_LTE18_S_INX] == ENABLE) 		g_PauCtrl[PAU_LTE18_S_INX].Amp_Ctrl.Flag.FwdAmpOnOff 	= AmpUseFlagReturnFunc(PAU_LTE18_S_INX);
				if(g_SysSts->AmpSts.PauRealAmpOnOff[PAU_LTE26_S_INX] == ENABLE) 		g_PauCtrl[PAU_LTE26_S_INX].Amp_Ctrl.Flag.FwdAmpOnOff 	= AmpUseFlagReturnFunc(PAU_LTE26_S_INX);
				if (GetiRoRcuType() == __MiBOS_IRO_MIMO)
				{
					if(g_SysSts->AmpSts.PauRealAmpOnOff[PAU_WLTE21_M_INX] == ENABLE)  	g_PauCtrl[PAU_WLTE21_M_INX].Amp_Ctrl.Flag.FwdAmpOnOff 	= AmpUseFlagReturnFunc(PAU_WLTE21_M_INX);
					if(g_SysSts->AmpSts.PauRealAmpOnOff[PAU_LTE08_M_INX] == ENABLE)		g_PauCtrl[PAU_LTE08_M_INX].Amp_Ctrl.Flag.FwdAmpOnOff 	= AmpUseFlagReturnFunc(PAU_LTE08_M_INX);
					if(g_SysSts->AmpSts.PauRealAmpOnOff[PAU_LTE18_M_INX] == ENABLE) 	g_PauCtrl[PAU_LTE18_M_INX].Amp_Ctrl.Flag.FwdAmpOnOff 	= AmpUseFlagReturnFunc(PAU_LTE18_M_INX);
					if(g_SysSts->AmpSts.PauRealAmpOnOff[PAU_LTE26_M_INX] == ENABLE) 	g_PauCtrl[PAU_LTE26_M_INX].Amp_Ctrl.Flag.FwdAmpOnOff 	= AmpUseFlagReturnFunc(PAU_LTE26_M_INX);
				}
#endif /* NEVER */

			}
		break;	
		//2016-08-09 pncr
		case _Waiting:
			if (g_SysSts->SDSts.SdCheckTime_PD == 0)
			{
				g_SysSts->SDSts.SdWaitCnt_PD= 0;
				g_SysSts->SDSts.SdCheckTime_PD= 10;		//1.0 Sec
				g_SysSts->SDSts.SdStep_PD= _CheckStart;
			}
		break;
		//		
	}
}

INT8U Get_LocalAlarm_SD(INT8U AmpInx)
{
	if ( (g_SysSts->SDSts.SdStep_Amp[AmpInx] == _ShutDown) ||
		 (g_SysSts->SDSts.SdStep_Amp[AmpInx] == _Waiting) )
	{
		return TRUE;
	}

	return FALSE;
}

void LocalAlarm_SD_Clear(INT8U AmpInx)
{
	g_SysSts->SDSts.SdStep_Amp[AmpInx] = _CheckStart;
	g_SysSts->SDSts.SdCheckTime_Amp[AmpInx] = 20;
	g_SysSts->SDSts.SdWaitCnt_Amp[AmpInx] = 0;
}	

void LocalAlarmShutDownCheck(INT8U AmpInx)		//2017-01-24 
{
	INT8U DnrLocalAlm = NORMAL;
	INT16U RvsEEpromAddr = 0;
	INT16U RvsEEpromAddr10M = 0;

	if (DebugCheckFunc(DEBUG_3TH_DIG_PD_ALM, DEBUG_2ND_RX_ENABLE)) 
	{
		fw_dbgf( D_COM_CK, VT_BLUE "[%s] SdStep_Amp[%d]\n" VT_END, 		Amp_str(AmpInx), g_SysSts->SDSts.SdStep_Amp[AmpInx]);
		fw_dbgf( D_COM_CK, VT_BLUE "[%s] SdCheckTime_Amp[%d]\n" VT_END, 	Amp_str(AmpInx), g_SysSts->SDSts.SdCheckTime_Amp[AmpInx]);
		fw_dbgf( D_COM_CK, VT_BLUE "[%s] SdWaitCnt_Amp[%d]\n" VT_END, 	Amp_str(AmpInx), g_SysSts->SDSts.SdWaitCnt_Amp[AmpInx]);
		fw_dbgf( D_COM_CK, VT_BLUE "[%s] SdStep_Amp[%d]\n" VT_END, 		Amp_str(AmpInx), g_SysSts->SDSts.SdStep_Amp[AmpInx]);
	}

	if(g_SysSts->SDSts.SdCheckTime_Amp[AmpInx]> 0) g_SysSts->SDSts.SdCheckTime_Amp[AmpInx]--;

	//Local 알람 추가 필요  tnl
	if (g_SysSts->OduSts.QroInitIdSetSetp != QRO_ID_INIT_SET_END) return;
	
	switch(AmpInx)
	{
		case PAU_WLTE21_S_INX:
		//case PAU_WLTE21_M_INX:
			DnrLocalAlm = g_UpNodeSts->UpNodeLocalAlarm_3G;		//2017-01-24 tnl
		break;
		case PAU_LTE26_S_INX:
		case PAU_LTE26_M_INX:
			DnrLocalAlm = g_UpNodeSts->UpNodeLocalAlarm_Lte26_20M;		//2017-01-24 tnl
		break;
		case PAU_2G_LTE08_S_INX:
		//case PAU_LTE08_M_INX:
			DnrLocalAlm = g_UpNodeSts->UpNodeLocalAlarm_2G;		//2017-01-24 tnl
		break;
		default:
			DnrLocalAlm = NORMAL;
		break;
	}

	switch(g_SysSts->SDSts.SdStep_Amp[AmpInx])
	{	
		case _CheckStart : 
			if (DnrLocalAlm == ALARM)		
			{
				if (g_SysSts->SDSts.SdWaitCnt_Amp[AmpInx]++ > 70)	// 7 Sec	
				{
					g_SysSts->SDSts.SdWaitCnt_Amp[AmpInx]= 0;
					g_SysSts->SDSts.SdCheckTime_Amp[AmpInx]= 10;		//1.0 Sec
					g_SysSts->SDSts.SdStep_Amp[AmpInx] = _ShutDown;
				
					//FWD Data, Flag Ctrl
					if (g_IRoSts->WcdmaUse == _USE)
					{
						if( (AmpInx == PAU_WLTE21_S_INX) && 
							(g_IRoSts->FwdAmpOnOff_WLte21_S == ENABLE) && (g_SysSts->AmpSts.PauRealAmpOnOff[PAU_WLTE21_S_INX] == ENABLE))		//2020-06-05 20pncr
							//(g_IRoSts->Lte21FwdPathSel == NORMAL) )
						{
							g_PauCtrl[PAU_WLTE21_S_INX].Amp_Ctrl.FwdAmpOnOff = DISABLE;
							g_PauCtrl[PAU_WLTE21_S_INX].Amp_Ctrl.Flag.FwdAmpOnOff 	= AmpUseFlagReturnFunc(PAU_WLTE21_S_INX);
						}
#ifdef NEVER
						else if	( (AmpInx == PAU_WLTE21_M_INX) && 
							(g_IRoSts->FwdAmpOnOff_WLte21_M == ENABLE) &&
							(g_IRoSts->Lte21FwdPathSel == DL_SWITCHING) &&
							(GetiRoRcuType() == __MiBOS_IRO_MIMO) )
						{
							g_PauCtrl[PAU_WLTE21_M_INX].Amp_Ctrl.FwdAmpOnOff = DISABLE;
							g_PauCtrl[PAU_WLTE21_M_INX].Amp_Ctrl.Flag.FwdAmpOnOff 	= AmpUseFlagReturnFunc(PAU_WLTE21_M_INX);
						}
#endif /* NEVER */
					}
					
					if (g_IRoSts->CdmaUse == _USE)
					{
						if( (AmpInx == PAU_2G_LTE08_S_INX) && 
							(g_IRoSts->FwdAmpOnOff_2G_Lte08_S == ENABLE) && (g_SysSts->AmpSts.PauRealAmpOnOff[PAU_2G_LTE08_S_INX] == ENABLE))		//2020-06-05 20pncr
							//(g_IRoSts->Lte08FwdPathSel == NORMAL) )
						{
							g_PauCtrl[PAU_2G_LTE08_S_INX].Amp_Ctrl.FwdAmpOnOff = DISABLE;
							g_PauCtrl[PAU_2G_LTE08_S_INX].Amp_Ctrl.Flag.FwdAmpOnOff = AmpUseFlagReturnFunc(PAU_2G_LTE08_S_INX);
						}
#ifdef NEVER
						else if	( (AmpInx == PAU_LTE08_M_INX) && 
							(g_IRoSts->FwdAmpOnOff_Lte08_M == ENABLE) &&
							(g_IRoSts->Lte08FwdPathSel == DL_SWITCHING) &&
							(GetiRoRcuType() == __MiBOS_IRO_MIMO) )
						{
							g_PauCtrl[PAU_LTE08_M_INX].Amp_Ctrl.FwdAmpOnOff = DISABLE;
							g_PauCtrl[PAU_LTE08_M_INX].Amp_Ctrl.Flag.FwdAmpOnOff 	= AmpUseFlagReturnFunc(PAU_LTE08_M_INX);
						}
#endif /* NEVER */
					}

					if (g_IRoSts->BandSelect_Lte26 != LTE26_BANDSEL_10M)
					{
						if( (AmpInx == PAU_LTE26_S_INX) && 
							(g_IRoSts->FwdAmpOnOff_Lte26_S == ENABLE) && (g_SysSts->AmpSts.PauRealAmpOnOff[PAU_LTE26_S_INX] == ENABLE))		//2020-06-05 20pncr
						{
							g_PauCtrl[PAU_LTE26_S_INX].Amp_Ctrl.FwdAmpOnOff = DISABLE;
							g_PauCtrl[PAU_LTE26_S_INX].Amp_Ctrl.Flag.FwdAmpOnOff 	= AmpUseFlagReturnFunc(PAU_LTE26_S_INX);
						}
						else if	( (AmpInx == PAU_LTE26_M_INX) && 
							(g_IRoSts->FwdAmpOnOff_Lte26_M == ENABLE) &&
							(GetiRoRcuType() == __MiBOS_IRO_MIMO) && (g_SysSts->AmpSts.PauRealAmpOnOff[PAU_LTE26_M_INX] == ENABLE))		//2020-06-05 20pncr
						{
							g_PauCtrl[PAU_LTE26_M_INX].Amp_Ctrl.FwdAmpOnOff = DISABLE;
							g_PauCtrl[PAU_LTE26_M_INX].Amp_Ctrl.Flag.FwdAmpOnOff 	= AmpUseFlagReturnFunc(PAU_LTE26_M_INX);
						}
					}
					//Rvs Data, Flag Ctrl
					switch(AmpInx)	//2017-03-03
					{
						case PAU_WLTE21_S_INX:
							//if (g_IRoSts->Lte21FwdPathSel == NORMAL)
							{
								g_PauCtrl[AmpInx].Amp_TRxPath.Rx0PathEn = DISABLE;	
								g_PauCtrl[AmpInx].Amp_TRxPath.Flag.Rx0PathEn = AmpUseFlagReturnFunc(AmpInx);	
							}
						break;						
#ifdef NEVER
						case PAU_WLTE21_M_INX:
							if ((g_IRoSts->Lte21FwdPathSel == DL_SWITCHING) && (GetiRoRcuType() == __MiBOS_IRO_MIMO))
							{
								g_PauCtrl[AmpInx].Amp_TRxPath.Rx0PathEn = DISABLE;	
								g_PauCtrl[AmpInx].Amp_TRxPath.Flag.Rx0PathEn = AmpUseFlagReturnFunc(AmpInx);	
							}
						break;	
#endif /* NEVER */
						case PAU_2G_LTE08_S_INX:
							//if (g_IRoSts->Lte08FwdPathSel == NORMAL)
							{
								g_PauCtrl[AmpInx].Amp_TRxPath.Rx0PathEn = DISABLE;	
								g_PauCtrl[AmpInx].Amp_TRxPath.Flag.Rx0PathEn = AmpUseFlagReturnFunc(AmpInx);	
							}
						break;					
#ifdef NEVER
						case PAU_LTE08_M_INX:
							if ((g_IRoSts->Lte08FwdPathSel == DL_SWITCHING) && (GetiRoRcuType() == __MiBOS_IRO_MIMO))
							{
								g_PauCtrl[AmpInx].Amp_TRxPath.Rx0PathEn = DISABLE;	
								g_PauCtrl[AmpInx].Amp_TRxPath.Flag.Rx0PathEn = AmpUseFlagReturnFunc(AmpInx);	
							}
						break;
#endif /* NEVER */

						case PAU_LTE26_S_INX:
							if (g_IRoSts->BandSelect_Lte26 != LTE26_BANDSEL_10M)		
							{
								g_PauCtrl[AmpInx].Amp_TRxPath.Rx0PathEn = DISABLE;		//20M
								g_PauCtrl[AmpInx].Amp_TRxPath.Flag.Rx0PathEn = AmpUseFlagReturnFunc(AmpInx);
								g_PauCtrl[AmpInx].Amp_TRxPath.Rx1PathEn = DISABLE;		//10M가도 OFF 함
								g_PauCtrl[AmpInx].Amp_TRxPath.Flag.Rx1PathEn = AmpUseFlagReturnFunc(AmpInx);
								
							}
						break;						
						case PAU_LTE26_M_INX:
							if (g_IRoSts->BandSelect_Lte26 != LTE26_BANDSEL_10M)		
							{
								if (GetiRoRcuType() == __MiBOS_IRO_MIMO)
								{
									g_PauCtrl[AmpInx].Amp_TRxPath.Rx0PathEn = DISABLE;		//20M
									g_PauCtrl[AmpInx].Amp_TRxPath.Flag.Rx0PathEn = AmpUseFlagReturnFunc(AmpInx);
									g_PauCtrl[AmpInx].Amp_TRxPath.Rx1PathEn = DISABLE;		//10M가도 OFF 함
									g_PauCtrl[AmpInx].Amp_TRxPath.Flag.Rx1PathEn = AmpUseFlagReturnFunc(AmpInx);
								}
							}
						break;
					}

				}
			}
			else 
			{
				g_SysSts->SDSts.SdCheckTime_Amp[AmpInx] = 10;		//1.0 Sec
				g_SysSts->SDSts.SdWaitCnt_Amp[AmpInx] = 0;
			}
		break;	

		case _ShutDown:
			if (DnrLocalAlm == NORMAL)		
			{
				if (g_SysSts->SDSts.SdWaitCnt_Amp[AmpInx]++ > 70)	//7 Sec
				{
										//Data, Flag Ctrl
					if (g_IRoSts->WcdmaUse == _USE)
					{
						if( (AmpInx == PAU_WLTE21_S_INX) && 
							(g_IRoSts->FwdAmpOnOff_WLte21_S == ENABLE) )//&&
							//(g_IRoSts->Lte21FwdPathSel == NORMAL) )
						{
							g_PauCtrl[PAU_WLTE21_S_INX].Amp_Ctrl.FwdAmpOnOff = ENABLE;
							g_PauCtrl[PAU_WLTE21_S_INX].Amp_Ctrl.Flag.FwdAmpOnOff 	= AmpUseFlagReturnFunc(PAU_WLTE21_S_INX);
						}
#ifdef NEVER
						else if	( (AmpInx == PAU_WLTE21_M_INX) && 
							(g_IRoSts->FwdAmpOnOff_WLte21_M == ENABLE) &&
							(g_IRoSts->Lte21FwdPathSel == DL_SWITCHING) &&
							(GetiRoRcuType() == __MiBOS_IRO_MIMO) )
						{
							g_PauCtrl[PAU_WLTE21_M_INX].Amp_Ctrl.FwdAmpOnOff = ENABLE;
							g_PauCtrl[PAU_WLTE21_M_INX].Amp_Ctrl.Flag.FwdAmpOnOff 	= AmpUseFlagReturnFunc(PAU_WLTE21_M_INX);
						}
#endif /* NEVER */
					}
					
					if (g_IRoSts->CdmaUse == _USE)
					{
						if( (AmpInx == PAU_2G_LTE08_S_INX) && 
							(g_IRoSts->FwdAmpOnOff_2G_Lte08_S == ENABLE) )//&&
							//(g_IRoSts->Lte08FwdPathSel == NORMAL) )
						{
							g_PauCtrl[PAU_2G_LTE08_S_INX].Amp_Ctrl.FwdAmpOnOff = ENABLE;
							g_PauCtrl[PAU_2G_LTE08_S_INX].Amp_Ctrl.Flag.FwdAmpOnOff = AmpUseFlagReturnFunc(PAU_2G_LTE08_S_INX);
						}
#ifdef NEVER
						else if	( (AmpInx == PAU_LTE08_M_INX) && 
							(g_IRoSts->FwdAmpOnOff_Lte08_M == ENABLE) &&
							(g_IRoSts->Lte08FwdPathSel == DL_SWITCHING) &&
							(GetiRoRcuType() == __MiBOS_IRO_MIMO) )
						{
							g_PauCtrl[PAU_LTE08_M_INX].Amp_Ctrl.FwdAmpOnOff = ENABLE;
							g_PauCtrl[PAU_LTE08_M_INX].Amp_Ctrl.Flag.FwdAmpOnOff 	= AmpUseFlagReturnFunc(PAU_LTE08_M_INX);
						}
#endif /* NEVER */
					}

					if (g_IRoSts->BandSelect_Lte26 != LTE26_BANDSEL_10M)
					{
						if( (AmpInx == PAU_LTE26_S_INX) && 
							(g_IRoSts->FwdAmpOnOff_Lte26_S == ENABLE) )
						{
							g_PauCtrl[PAU_LTE26_S_INX].Amp_Ctrl.FwdAmpOnOff = ENABLE;
							g_PauCtrl[PAU_LTE26_S_INX].Amp_Ctrl.Flag.FwdAmpOnOff 	= AmpUseFlagReturnFunc(PAU_LTE26_S_INX);
						}
						else if	( (AmpInx == PAU_LTE26_M_INX) && 
							(g_IRoSts->FwdAmpOnOff_Lte26_M == ENABLE) &&
							(GetiRoRcuType() == __MiBOS_IRO_MIMO) )
						{
							g_PauCtrl[PAU_LTE26_M_INX].Amp_Ctrl.FwdAmpOnOff = ENABLE;
							g_PauCtrl[PAU_LTE26_M_INX].Amp_Ctrl.Flag.FwdAmpOnOff 	= AmpUseFlagReturnFunc(PAU_LTE26_M_INX);
						}
					}

					//Rvs Data, Flag Ctrl
					switch(AmpInx)	//2017-03-03
					{
						case PAU_WLTE21_S_INX:
							RvsEEpromAddr = Bp_DrvRvsAmpOnOff_WLte21_S;
						break;
						case PAU_2G_LTE08_S_INX:
							RvsEEpromAddr = Bp_DrvRvsAmpOnOff_2G_Lte08_S;
						break;
#ifdef NEVER
						case PAU_WLTE21_M_INX:
							RvsEEpromAddr = Bp_DrvRvsAmpOnOff_WLte21_M;
						break;
#endif /* NEVER */
#ifdef NEVER
						case PAU_LTE08_M_INX:
							RvsEEpromAddr = Bp_DrvRvsAmpOnOff_Lte08_M;
						break;
#endif /* NEVER */
						case PAU_LTE26_S_INX:		//20M
							RvsEEpromAddr = Bp_DrvRvsAmpOnOff_Lte26_20M_S;
							RvsEEpromAddr10M = Bp_DrvRvsAmpOnOff_Lte26_10M_S;
						break;
						case PAU_LTE26_M_INX:		//20M
							RvsEEpromAddr = Bp_DrvRvsAmpOnOff_Lte26_20M_M;
							RvsEEpromAddr10M = Bp_DrvRvsAmpOnOff_Lte26_10M_M;
						break;

						default:
							RvsEEpromAddr = 0;
						break;
					}


					if (RvsEEpromAddr != 0)
					{
						switch(AmpInx)	//2017-03-03
						{
							case PAU_WLTE21_S_INX:
							case PAU_2G_LTE08_S_INX:
							//case PAU_WLTE21_M_INX:
							//case PAU_LTE08_M_INX:
								g_PauCtrl[AmpInx].Amp_TRxPath.Rx0PathEn = AmpEepRomRead(RvsEEpromAddr);	//2020-09-24	ReadEEprom(RvsEEpromAddr);	
								g_PauCtrl[AmpInx].Amp_TRxPath.Flag.Rx0PathEn = AmpUseFlagReturnFunc(AmpInx);	
							break;

							case PAU_LTE26_S_INX:
							case PAU_LTE26_M_INX:
								if (g_IRoSts->BandSelect_Lte26 != LTE26_BANDSEL_10M)		
								{
									g_PauCtrl[AmpInx].Amp_TRxPath.Rx0PathEn = AmpEepRomRead(RvsEEpromAddr);		//2020-09-24	ReadEEprom(RvsEEpromAddr);		//20M
									g_PauCtrl[AmpInx].Amp_TRxPath.Flag.Rx0PathEn = AmpUseFlagReturnFunc(AmpInx);	

									g_PauCtrl[AmpInx].Amp_TRxPath.Rx1PathEn = AmpEepRomRead(RvsEEpromAddr10M);	//2020-09-24	ReadEEprom(RvsEEpromAddr10M);		//10M
									g_PauCtrl[AmpInx].Amp_TRxPath.Flag.Rx1PathEn = AmpUseFlagReturnFunc(AmpInx);	
								}
							break;
						}
					}

					
					g_SysSts->SDSts.SdWaitCnt_Amp[AmpInx] = 0;
					//2016-07-05	g_SysSts->SDSts.SdCheckTime_Amp[AmpInx]= 10;		//1.0 Sec
					//2016-07-05	g_SysSts->SDSts.SdStep_Amp[AmpInx]= _CheckStart;
					g_SysSts->SDSts.SdCheckTime_Amp[AmpInx] = 50;		//2016-08-09 pncr		//5.0 Sec
					g_SysSts->SDSts.SdStep_Amp[AmpInx]= _Waiting;	//2016-08-09 pncr	
				}
			}
			else 
			{
				g_SysSts->SDSts.SdCheckTime_Amp[AmpInx] = 10;		//1.0 Sec
				g_SysSts->SDSts.SdWaitCnt_Amp[AmpInx] = 0;

#ifdef NEVER
				//Data, Flag Ctrl
				if (g_IRoSts->WcdmaUse == _USE)
				{
					if( (AmpInx == PAU_WLTE21_S_INX) && 
						(g_IRoSts->FwdAmpOnOff_WLte21_S == ENABLE) &&
						(g_IRoSts->Lte21FwdPathSel == NORMAL) )
					{
						g_PauCtrl[PAU_WLTE21_S_INX].Amp_Ctrl.FwdAmpOnOff = DISABLE;
						g_PauCtrl[PAU_WLTE21_S_INX].Amp_Ctrl.Flag.FwdAmpOnOff 	= AmpUseFlagReturnFunc(PAU_WLTE21_S_INX);
					}
					else if	( (AmpInx == PAU_WLTE21_M_INX) && 
						(g_IRoSts->FwdAmpOnOff_WLte21_M == ENABLE) &&
						(g_IRoSts->Lte21FwdPathSel == DL_SWITCHING) &&
						(GetiRoRcuType() == __MiBOS_IRO_MIMO) )
					{
						g_PauCtrl[PAU_WLTE21_M_INX].Amp_Ctrl.FwdAmpOnOff = DISABLE;
						g_PauCtrl[PAU_WLTE21_M_INX].Amp_Ctrl.Flag.FwdAmpOnOff 	= AmpUseFlagReturnFunc(PAU_WLTE21_M_INX);
					}
				}
				
				if (g_IRoSts->CdmaUse == _USE)
				{
					if( (AmpInx == PAU_2G_LTE08_S_INX) && 
						(g_IRoSts->FwdAmpOnOff_2G_Lte08_S == ENABLE) &&
						(g_IRoSts->Lte08FwdPathSel == NORMAL) )
					{
						g_PauCtrl[PAU_2G_LTE08_S_INX].Amp_Ctrl.FwdAmpOnOff = DISABLE;
						g_PauCtrl[PAU_2G_LTE08_S_INX].Amp_Ctrl.Flag.FwdAmpOnOff = AmpUseFlagReturnFunc(PAU_2G_LTE08_S_INX);
					}
					else if	( (AmpInx == PAU_LTE08_M_INX) && 
						(g_IRoSts->FwdAmpOnOff_Lte08_M == ENABLE) &&
						(g_IRoSts->Lte08FwdPathSel == DL_SWITCHING) &&
						(GetiRoRcuType() == __MiBOS_IRO_MIMO) )
					{
						g_PauCtrl[PAU_LTE08_M_INX].Amp_Ctrl.FwdAmpOnOff = DISABLE;
						g_PauCtrl[PAU_LTE08_M_INX].Amp_Ctrl.Flag.FwdAmpOnOff 	= AmpUseFlagReturnFunc(PAU_LTE08_M_INX);
					}
				}

				if (g_IRoSts->BandSelect_Lte26 != LTE26_BANDSEL_10M)
				{
					if( (AmpInx == PAU_LTE26_S_INX) && 
						(g_IRoSts->FwdAmpOnOff_Lte26_S == ENABLE) )
					{
						g_PauCtrl[PAU_LTE26_S_INX].Amp_Ctrl.FwdAmpOnOff = DISABLE;
						g_PauCtrl[PAU_LTE26_S_INX].Amp_Ctrl.Flag.FwdAmpOnOff 	= AmpUseFlagReturnFunc(PAU_LTE26_S_INX);
					}
					else if	( (AmpInx == PAU_LTE26_M_INX) && 
						(g_IRoSts->FwdAmpOnOff_Lte26_M == ENABLE) &&
						(GetiRoRcuType() == __MiBOS_IRO_MIMO) )
					{
						g_PauCtrl[PAU_LTE26_M_INX].Amp_Ctrl.FwdAmpOnOff = DISABLE;
						g_PauCtrl[PAU_LTE26_M_INX].Amp_Ctrl.Flag.FwdAmpOnOff 	= AmpUseFlagReturnFunc(PAU_LTE26_M_INX);
					}
				}				
#endif /* NEVER */
			}
		break;	
		//2016-08-09 pncr
		case _Waiting:
			if (g_SysSts->SDSts.SdCheckTime_Amp[AmpInx] == 0)
			{
				g_SysSts->SDSts.SdWaitCnt_Amp[AmpInx] = 0;
				g_SysSts->SDSts.SdCheckTime_Amp[AmpInx] = 10;		//1.0 Sec
				g_SysSts->SDSts.SdStep_Amp[AmpInx] = _CheckStart;
			}
		break;
		//		
	}
}


INT8U Get_DeviceFailAlarm_SD(INT8U AmpInx)
{
	if ( (g_SysSts->SDSts.SdStep_DeviceFail[AmpInx] == _ShutDown) ||
		 (g_SysSts->SDSts.SdStep_DeviceFail[AmpInx] == _Waiting) )
	{
		return TRUE;
	}

	return FALSE;
}

void DeviceFailAlarm_SD_Clear(INT8U AmpInx)
{
	g_SysSts->SDSts.SdStep_DeviceFail[AmpInx] = _CheckStart;
	g_SysSts->SDSts.SdCheckTime_DeviceFail[AmpInx] = 20;
	g_SysSts->SDSts.SdWaitCnt_DeviceFail[AmpInx] = 0;
}	

void DeviceFailAlarmShutDownCheck(INT8U AmpInx)
{
	INT8U DeviceFailAlm = NORMAL;
	INT8U AmpOnOff = ENABLE;
	INT8U AmpBpVal = ENABLE;

	if (DebugCheckFunc(DEBUG_3TH_DEVICE_FAIL, DEBUG_2ND_RX_ENABLE)) 
	{
		fw_dbgf( D_COM_CK, VT_BLUE "[%s] SdStep_DeviceFail[%d]\n" VT_END, 		Amp_str(AmpInx), g_SysSts->SDSts.SdStep_DeviceFail[AmpInx]);
		fw_dbgf( D_COM_CK, VT_BLUE "[%s] SdCheckTime_DeviceFail[%d]\n" VT_END, 	Amp_str(AmpInx), g_SysSts->SDSts.SdCheckTime_DeviceFail[AmpInx]);
		fw_dbgf( D_COM_CK, VT_BLUE "[%s] SdWaitCnt_DeviceFail[%d]\n" VT_END, 	Amp_str(AmpInx), g_SysSts->SDSts.SdWaitCnt_DeviceFail[AmpInx]);
		fw_dbgf( D_COM_CK, VT_BLUE "[%s] SdStep_DeviceFail[%d]\n" VT_END, 		Amp_str(AmpInx), g_SysSts->SDSts.SdStep_DeviceFail[AmpInx]);
	}

	if(g_SysSts->SDSts.SdCheckTime_DeviceFail[AmpInx]> 0) g_SysSts->SDSts.SdCheckTime_DeviceFail[AmpInx]--;

	//Local 알람 추가 필요  tnl
	if (g_SysSts->OduSts.QroInitIdSetSetp != QRO_ID_INIT_SET_END) return;
	
	switch(AmpInx)
	{
		case PAU_WLTE21_S_INX:
			DeviceFailAlm = g_IRoSts->IRoAlm.FwdAmpDeviceFail_WLte21_S;	
			AmpBpVal = g_IRoSts->FwdAmpOnOff_WLte21_S;
			if ((g_IRoSts->FwdAmpOnOff_WLte21_S == ENABLE) && (g_SysSts->AmpSts.PauRealAmpOnOff[PAU_WLTE21_S_INX] == ENABLE))	//제어와 상태가 ENABLE
				AmpOnOff = ENABLE;
			else
				AmpOnOff = DISABLE;
		break;
		case PAU_WLTE21_M_INX:
			DeviceFailAlm = g_IRoSts->IRoAlm.FwdAmpDeviceFail_WLte21_M;	
			AmpBpVal = g_IRoSts->FwdAmpOnOff_WLte21_M;
			if ((g_IRoSts->FwdAmpOnOff_WLte21_M == ENABLE) && (g_SysSts->AmpSts.PauRealAmpOnOff[PAU_WLTE21_M_INX] == ENABLE))	//제어와 상태가 ENABLE
				AmpOnOff = ENABLE;
			else
				AmpOnOff = DISABLE;			
		break;
		case PAU_LTE26_S_INX:
			DeviceFailAlm = g_IRoSts->IRoAlm.FwdAmpDeviceFail_Lte26_S;	
			AmpBpVal = g_IRoSts->FwdAmpOnOff_Lte26_S;
			if ((g_IRoSts->FwdAmpOnOff_Lte26_S == ENABLE) && (g_SysSts->AmpSts.PauRealAmpOnOff[PAU_LTE26_S_INX] == ENABLE))	//제어와 상태가 ENABLE
				AmpOnOff = ENABLE;
			else
				AmpOnOff = DISABLE;			
		break;
		case PAU_LTE26_M_INX:
			DeviceFailAlm = g_IRoSts->IRoAlm.FwdAmpDeviceFail_Lte26_M;	
			AmpBpVal = g_IRoSts->FwdAmpOnOff_Lte26_M;
			if ((g_IRoSts->FwdAmpOnOff_Lte26_M == ENABLE) && (g_SysSts->AmpSts.PauRealAmpOnOff[PAU_LTE26_M_INX] == ENABLE))	//제어와 상태가 ENABLE
				AmpOnOff = ENABLE;
			else
				AmpOnOff = DISABLE;			
		break;
		case PAU_2G_LTE08_S_INX:
			DeviceFailAlm = g_IRoSts->IRoAlm.FwdAmpDeviceFail_2G_Lte08_S;	
			AmpBpVal = g_IRoSts->FwdAmpOnOff_2G_Lte08_S;
			if ((g_IRoSts->FwdAmpOnOff_2G_Lte08_S == ENABLE) && (g_SysSts->AmpSts.PauRealAmpOnOff[PAU_2G_LTE08_S_INX] == ENABLE))	//제어와 상태가 ENABLE
				AmpOnOff = ENABLE;
			else
				AmpOnOff = DISABLE;			
		break;
		case PAU_LTE08_M_INX:
			DeviceFailAlm = g_IRoSts->IRoAlm.FwdAmpDeviceFail_Lte08_M;	
			AmpBpVal = g_IRoSts->FwdAmpOnOff_Lte08_M;
			if ((g_IRoSts->FwdAmpOnOff_Lte08_M == ENABLE) && (g_SysSts->AmpSts.PauRealAmpOnOff[PAU_LTE08_M_INX] == ENABLE))	//제어와 상태가 ENABLE
				AmpOnOff = ENABLE;
			else
				AmpOnOff = DISABLE;				
		break;
		case PAU_LTE18_S_INX:
			DeviceFailAlm = g_IRoSts->IRoAlm.FwdAmpDeviceFail_Lte18_S;	
			AmpBpVal = g_IRoSts->FwdAmpOnOff_Lte18_S;
			if ((g_IRoSts->FwdAmpOnOff_Lte18_S == ENABLE) && (g_SysSts->AmpSts.PauRealAmpOnOff[PAU_LTE18_S_INX] == ENABLE))	//제어와 상태가 ENABLE
				AmpOnOff = ENABLE;
			else
				AmpOnOff = DISABLE;					
		break;
		case PAU_LTE18_M_INX:
			DeviceFailAlm = g_IRoSts->IRoAlm.FwdAmpDeviceFail_Lte18_M;	
			AmpBpVal = g_IRoSts->FwdAmpOnOff_Lte18_M;
			if ((g_IRoSts->FwdAmpOnOff_Lte18_M == ENABLE) && (g_SysSts->AmpSts.PauRealAmpOnOff[PAU_LTE18_M_INX] == ENABLE))	//제어와 상태가 ENABLE
				AmpOnOff = ENABLE;
			else
				AmpOnOff = DISABLE;					
		break;		
		default:
			DeviceFailAlm = NORMAL;
		break;
	}

	switch(g_SysSts->SDSts.SdStep_DeviceFail[AmpInx])
	{	
		case _CheckStart : 
			if (DeviceFailAlm == ALARM)		
			{
				if (g_SysSts->SDSts.SdWaitCnt_DeviceFail[AmpInx]++ > 70)	// 7 Sec	
				{
					g_SysSts->SDSts.SdWaitCnt_DeviceFail[AmpInx]= 0;
					g_SysSts->SDSts.SdCheckTime_DeviceFail[AmpInx]= 10;		//1.0 Sec

					if (AmpOnOff == ENABLE)
					{
						g_SysSts->SDSts.SdStep_DeviceFail[AmpInx] = _ShutDown;
						g_PauCtrl[AmpInx].Amp_Ctrl.FwdAmpOnOff = DISABLE;
						g_PauCtrl[AmpInx].Amp_Ctrl.Flag.FwdAmpOnOff 	= AmpUseFlagReturnFunc(AmpInx);

					}
				}
			}
			else 
			{
				g_SysSts->SDSts.SdCheckTime_DeviceFail[AmpInx] = 10;		//1.0 Sec
				g_SysSts->SDSts.SdWaitCnt_DeviceFail[AmpInx] = 0;
			}
		break;	

		case _ShutDown:
			if (DeviceFailAlm == NORMAL)		
			{
				if (g_SysSts->SDSts.SdWaitCnt_DeviceFail[AmpInx]++ > 70)	//7 Sec
				{
					g_PauCtrl[AmpInx].Amp_Ctrl.FwdAmpOnOff = AmpBpVal;
					g_PauCtrl[AmpInx].Amp_Ctrl.Flag.FwdAmpOnOff 	= AmpUseFlagReturnFunc(AmpInx);

				
					
					g_SysSts->SDSts.SdWaitCnt_DeviceFail[AmpInx] = 0;
					//2016-07-05	g_SysSts->SDSts.SdCheckTime_DeviceFail[AmpInx]= 10;		//1.0 Sec
					//2016-07-05	g_SysSts->SDSts.SdStep_DeviceFail[AmpInx]= _CheckStart;
					g_SysSts->SDSts.SdCheckTime_DeviceFail[AmpInx] = 50;		//2016-08-09 pncr		//5.0 Sec
					g_SysSts->SDSts.SdStep_DeviceFail[AmpInx]= _Waiting;	//2016-08-09 pncr	
				}
			}
			else 
			{
				g_SysSts->SDSts.SdCheckTime_DeviceFail[AmpInx] = 10;		//1.0 Sec
				g_SysSts->SDSts.SdWaitCnt_DeviceFail[AmpInx] = 0;
			}
		break;	
		//2016-08-09 pncr
		case _Waiting:
			if (g_SysSts->SDSts.SdCheckTime_DeviceFail[AmpInx] == 0)
			{
				g_SysSts->SDSts.SdWaitCnt_DeviceFail[AmpInx] = 0;
				g_SysSts->SDSts.SdCheckTime_DeviceFail[AmpInx] = 10;		//1.0 Sec
				g_SysSts->SDSts.SdStep_DeviceFail[AmpInx] = _CheckStart;
			}
		break;
		//		
	}
}


///////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////
#endif /* NEVER */

#if 1
////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////
// RCU Reset
////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////
void RcuResetCheck(void)
{
	INT8U ResetWaitCnt = 0;

#ifdef NEVER
	///////////////////////////////////////////////////////////////////////////////////////////////
	//Reset Check
	if (TimeOverCheck(TimerResetCheck))
	{
		CpuResetBuffSet(g_SysSts->RcuResetCase);

		fw_dbgf( D_TH, VT_RED "Time Over RESET \n" VT_END);  
		//system_cmd( "reboot" );	
		//sys_sleep( 5000 );
		if (ERR_SUCCESS == is_observer_alive()) exit(0);
		else 									system_cmd( "reboot" );	
		
		
	}
	///////////////////////////////////////////////////////////////////////////////////////////////
#endif /* NEVER */

	if (g_SysSts->RcuReset == TRUE)
	{
		ResetWaitCnt = 0;
		while(g_SysSts->RcuReset || ( THREAD_KILL_OFF == s_is_kill_Thread ))
		{
			if (ResetWaitCnt++ > 10)
			{
				break;
			}
			sys_sleep(1000);
		}

		CpuResetBuffSet(UserReset);
		
		command( COMMAND_REBOOT_CONTROL, NULL );		
	}


#if 1		//2017-04-28 Dtu Reset
	if ((g_SysSts->DtuReset[DTU_MIMO] == TRUE) && (g_SysSts->DtuReset[DTU_SISO] == TRUE))
	{
		g_SysSts->DtuReset[DTU_SISO] = FALSE;
		g_SysSts->DtuReset[DTU_MIMO] = FALSE;
		sys_sleep(4000);
		g_OduCtrl[DTU_MIMO].OptReset[0] = 0x00;		//Reset
		g_OduCtrl[DTU_MIMO].OptReset[1] = 0x00;		//Reset
		g_OduCtrl[DTU_MIMO].Flag.OptReset = SET;
		sys_sleep(500);
		g_OduCtrl[DTU_SISO].OptReset[0] = 0x00;		//Reset
		g_OduCtrl[DTU_SISO].OptReset[1] = 0x00;		//Reset
		g_OduCtrl[DTU_SISO].Flag.OptReset = SET;		
	}
	else if (g_SysSts->DtuReset[DTU_SISO] == TRUE)
	{
		g_SysSts->DtuReset[DTU_SISO] = FALSE;
		sys_sleep(4000);
		g_OduCtrl[DTU_SISO].OptReset[0] = 0x00;		//Reset
		g_OduCtrl[DTU_SISO].OptReset[1] = 0x00;		//Reset
		g_OduCtrl[DTU_SISO].Flag.OptReset = SET;		
	}
	else if (g_SysSts->DtuReset[DTU_MIMO] == TRUE)
	{
		g_SysSts->DtuReset[DTU_MIMO] = FALSE;
		sys_sleep(4000);
		g_OduCtrl[DTU_MIMO].OptReset[0] = 0x00;		//Reset
		g_OduCtrl[DTU_MIMO].OptReset[1] = 0x00;		//Reset
		g_OduCtrl[DTU_MIMO].Flag.OptReset = SET;
	}	
#endif /* NEVER */
	
}
///////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////
#endif /* NEVER */

#if 1
///////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////
// DL Switch 
///////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////
#define DEVICE_ALARM_CNT 	3

void DL_Switch_Check_Func(INT8U Path, INT8U *Step)
{
	INT8U  Siso1AmpUse = _UNUSE;
	INT8U  Siso2AmpUse = _UNUSE;

	INT8U  Mimo1AmpUse = _UNUSE;
	INT8U  Mimo2AmpUse = _UNUSE;
	
	INT8U  SisoDeviceFailCnt = 0;
	INT8U  SisoDeviceFailAlarm = ALARM;
	INT8U  MimoDeviceFailAlarm = ALARM;
	
	INT8U  MimoAmpOnOff = DISABLE;
	
	INT8U  FwdOduPathSel = NORMAL; 

	INT8U  SisoAmpOnOff = ENABLE;
	INT8U  SisoAmpUserOff = ENABLE;

	INT8U  SisoAmpRecvFlag = FALSE;

	INT8U  FwdPathSelUserCtrl = DL_SWITCHING; 
	
	INT8U  *DL_SW_SisoAmpOffCnt = NULL;
	
	INT8U  SisoAmpOffCause = DL_SWITCHING; 
	INT8U  *FwdPathSelSts = NULL; 

	switch(Path)
	{
		case PAU_WLTE21_S_INX:
			Siso1AmpUse			= g_IRoSts->Lte21SisoUse;
			Siso2AmpUse			= g_IRoSts->WcdmaUse;
		
			Mimo1AmpUse  		= g_SysSts->WcdmaMimoUse;
			Mimo2AmpUse  		= g_IRoSts->Lte21MimoUse;
			
			SisoDeviceFailAlarm = g_IRoSts->IRoAlm.FwdAmpDeviceFail_WLte21_S;
			SisoDeviceFailCnt	= g_SysSts->AmpSts.DL_SW_Cnt_WLte21;
			MimoDeviceFailAlarm = g_IRoSts->IRoAlm.FwdAmpDeviceFail_WLte21_M;
			MimoAmpOnOff		= g_IRoSts->IRoAlm.FwdAmpOnOff_WLte21_M;
//			FwdPathSel			= g_IRoSts->Lte21FwdPathSel;
			FwdOduPathSel		= g_SysSts->OduSts.Lte21FwdPathSel;

			SisoAmpOnOff 		= g_IRoSts->IRoAlm.FwdAmpOnOff_WLte21_S;
			SisoAmpUserOff 		= g_IRoSts->FwdAmpOnOff_WLte21_S;				//User Control 

			SisoAmpRecvFlag		= g_SysSts->AmpSts.Pau1stAttnRecv[PAU_WLTE21_S_INX];
			FwdPathSelUserCtrl  = g_SysSts->AmpSts.DL_SW_UserCtrlVal_WLte21;
			FwdPathSelSts		= &g_IRoSts->Lte21FwdPathSel;
			DL_SW_SisoAmpOffCnt = &g_SysSts->AmpSts.DL_SW_SisoAmpOffCnt_WLte21;
			SisoAmpOffCause 	= g_IRoSts->FwdAmpOffCase_WLte21_S;
		break;

		case PAU_2G_LTE08_S_INX:
			Siso1AmpUse			= g_IRoSts->Lte08SisoUse;
			Siso2AmpUse			= g_IRoSts->CdmaUse;
		
			Mimo1AmpUse  		= g_IRoSts->Lte08MimoUse;
			Mimo2AmpUse  		= g_IRoSts->Lte08MimoUse;
			
			SisoDeviceFailAlarm = g_IRoSts->IRoAlm.FwdAmpDeviceFail_2G_Lte08_S;
			SisoDeviceFailCnt	= g_SysSts->AmpSts.DL_SW_Cnt_Lte08;
			MimoDeviceFailAlarm = g_IRoSts->IRoAlm.FwdAmpDeviceFail_Lte08_M;
			MimoAmpOnOff		= g_IRoSts->IRoAlm.FwdAmpOnOff_Lte08_M;
//			FwdPathSel			= g_IRoSts->Lte08FwdPathSel;
			FwdOduPathSel		= g_SysSts->OduSts.Lte08FwdPathSel;

			SisoAmpOnOff 		= g_IRoSts->IRoAlm.FwdAmpOnOff_2G_Lte08_S;
			SisoAmpUserOff 		= g_IRoSts->FwdAmpOnOff_2G_Lte08_S;				//User Control 

			SisoAmpRecvFlag		= g_SysSts->AmpSts.Pau1stAttnRecv[PAU_2G_LTE08_S_INX];
			FwdPathSelUserCtrl  = g_SysSts->AmpSts.DL_SW_UserCtrlVal_Lte08;
			FwdPathSelSts		= &g_IRoSts->Lte08FwdPathSel;
			DL_SW_SisoAmpOffCnt = &g_SysSts->AmpSts.DL_SW_SisoAmpOffCnt_Lte08;
			SisoAmpOffCause 	= g_IRoSts->FwdAmpOffCase_2G_Lte08_S;
		break;

		case PAU_LTE18_S_INX:
			Siso1AmpUse			= g_IRoSts->Lte18SisoUse;
			Siso2AmpUse			= g_IRoSts->Lte18SisoUse;
		
			Mimo1AmpUse  		= g_IRoSts->Lte18MimoUse;
			Mimo2AmpUse  		= g_IRoSts->Lte18MimoUse;
			
			SisoDeviceFailAlarm = g_IRoSts->IRoAlm.FwdAmpDeviceFail_Lte18_S;
			SisoDeviceFailCnt	= g_SysSts->AmpSts.DL_SW_Cnt_Lte18;
			MimoDeviceFailAlarm = g_IRoSts->IRoAlm.FwdAmpDeviceFail_Lte18_M;
			MimoAmpOnOff		= g_IRoSts->IRoAlm.FwdAmpOnOff_Lte18_M;
//			FwdPathSel			= g_IRoSts->Lte18FwdPathSel;
			FwdOduPathSel		= g_SysSts->OduSts.Lte18FwdPathSel;

			SisoAmpOnOff 		= g_IRoSts->IRoAlm.FwdAmpOnOff_Lte18_S;
			SisoAmpUserOff 		= g_IRoSts->FwdAmpOnOff_Lte18_S;				//User Control 

			SisoAmpRecvFlag		= g_SysSts->AmpSts.Pau1stAttnRecv[PAU_LTE18_S_INX];
			FwdPathSelUserCtrl  = g_SysSts->AmpSts.DL_SW_UserCtrlVal_Lte18;
			FwdPathSelSts		= &g_IRoSts->Lte18FwdPathSel;
			DL_SW_SisoAmpOffCnt = &g_SysSts->AmpSts.DL_SW_SisoAmpOffCnt_Lte18;
			SisoAmpOffCause 	= g_IRoSts->FwdAmpOffCase_Lte18_S;
		break;

		case PAU_LTE26_S_INX:
			Siso1AmpUse			= g_IRoSts->Lte26SisoUse;
			Siso2AmpUse			= g_IRoSts->Lte26SisoUse;
		
			Mimo1AmpUse  		= g_IRoSts->Lte26MimoUse;
			Mimo2AmpUse  		= g_IRoSts->Lte26MimoUse;
			
			SisoDeviceFailAlarm = g_IRoSts->IRoAlm.FwdAmpDeviceFail_Lte26_S;
			SisoDeviceFailCnt 	= g_SysSts->AmpSts.DL_SW_Cnt_Lte26;
			MimoDeviceFailAlarm = g_IRoSts->IRoAlm.FwdAmpDeviceFail_Lte26_M;
			MimoAmpOnOff		= g_IRoSts->IRoAlm.FwdAmpOnOff_Lte26_M;
//			FwdPathSel			= g_IRoSts->Lte26FwdPathSel;
			FwdOduPathSel		= g_SysSts->OduSts.Lte26FwdPathSel;

			SisoAmpOnOff 		= g_IRoSts->IRoAlm.FwdAmpOnOff_Lte26_S;
			SisoAmpUserOff 		= g_IRoSts->FwdAmpOnOff_Lte26_S;		//User Control 
			
			SisoAmpRecvFlag		= g_SysSts->AmpSts.Pau1stAttnRecv[PAU_LTE26_S_INX];
			FwdPathSelUserCtrl  = g_SysSts->AmpSts.DL_SW_UserCtrlVal_Lte26;
			FwdPathSelSts		= &g_IRoSts->Lte26FwdPathSel;
			DL_SW_SisoAmpOffCnt = &g_SysSts->AmpSts.DL_SW_SisoAmpOffCnt_Lte26;
			SisoAmpOffCause 	= g_IRoSts->FwdAmpOffCase_Lte26_S;
		break;
	}
	
	if (DL_SW_SisoAmpOffCnt == NULL) return;
	if (FwdPathSelSts == NULL) return;
	
	

	if (DebugCheckFunc(DEBUG_3TH_DL_SWITCHING, DEBUG_2ND_TX_ENABLE)) 
	{
		fw_dbgf( D_COM_CK, VT_YELLOW "BattExtModeStep[%d], AmdStandbyModeStep[%d]\n" VT_END, g_SysSts->AmpSts.BattExtModeStep, g_SysSts->AmpSts.AmdStandbyModeStep);		

		fw_dbgf( D_COM_CK, VT_MAGENTA "SisoAmpUse[%d,%d], SisoAmpRecvFlag[%d], FwdPathSelUserCtrl[%d], SisoAmpOff[%d,%d], Alm[%d], Cause[%d]\n" VT_END, 
					Siso1AmpUse, Siso2AmpUse, SisoAmpRecvFlag, FwdPathSelUserCtrl, SisoAmpUserOff, SisoAmpOnOff, SisoDeviceFailAlarm, SisoAmpOffCause);		
	}	

	if (g_SysSts->AmpSts.BattExtModeStep != BATT_AC_ALM_CHECK) return;					// Battery Mode 진입시 DL switch 하지 않음.
	if (Get_AmpStandbyModeStep() != AMP_STANDBY_MODE_INIT_CHECK) return;	//2020-04-06	if (g_SysSts->AmpSts.AmdStandbyModeStep != AMP_STANDBY_MODE_INIT_CHECK) return;		// Battery Mode 진입시 DL switch 하지 않음.

	switch(*Step)
	{
		case DL_SW_DEVICE_FAIL_CHECK:
		{
			//2015-11-13	if (((Mimo1AmpUse == _USE) || (Mimo2AmpUse == _USE)) && (SisoDeviceFailCnt >= DEVICE_ALARM_CNT) && (MimoDeviceFailAlarm == NORMAL) && (MimoAmpOnOff == ENABLE))


			if ( ((Mimo1AmpUse == _USE) || (Mimo2AmpUse == _USE)) &&
				   ((SisoAmpUserOff != DISABLE) && (SisoAmpOnOff == DISABLE) && (MimoAmpOnOff == ENABLE) && (SisoAmpOffCause != PauUsrOff)) ) 		// SISO AMP Off Alarm 발생시 Use.r 제어 제외			
			{
				if ( (*DL_SW_SisoAmpOffCnt)++ > 250)		//10mSec * 250 = 2.5Sec
				{
					*DL_SW_SisoAmpOffCnt = 240;
					//LTE FWD Path Select : MIMO

					*FwdPathSelSts = DL_SWITCHING;
#ifdef NEVER
					if (Path == PAU_WLTE21_S_INX)
					{
						g_OduCtrl[DTU_SISO].Lte21FwdPathSel = DL_SWITCHING;
						g_OduCtrl[DTU_SISO].Flag.Lte21FwdPathSel = SET;

						if (GetiRoRcuType() == __MiBOS_IRO_MIMO)
						{
							g_OduCtrl[DTU_MIMO].Lte21FwdPathSel = DL_SWITCHING;
							g_OduCtrl[DTU_MIMO].Flag.Lte21FwdPathSel = SET;
						}
					}
					else if (Path == PAU_2G_LTE08_S_INX)
					{
						g_OduCtrl[DTU_SISO].Lte08FwdPathSel = DL_SWITCHING;
						g_OduCtrl[DTU_SISO].Flag.Lte08FwdPathSel = SET;

						if (GetiRoRcuType() == __MiBOS_IRO_MIMO)
						{
							g_OduCtrl[DTU_MIMO].Lte08FwdPathSel = DL_SWITCHING;
							g_OduCtrl[DTU_MIMO].Flag.Lte08FwdPathSel = SET;
						}
					}
					else if (Path == PAU_LTE18_S_INX)
					{
						g_OduCtrl[DTU_SISO].Lte18FwdPathSel = DL_SWITCHING;
						g_OduCtrl[DTU_SISO].Flag.Lte18FwdPathSel = SET;

						if (GetiRoRcuType() == __MiBOS_IRO_MIMO)
						{
							g_OduCtrl[DTU_MIMO].Lte18FwdPathSel = DL_SWITCHING;
							g_OduCtrl[DTU_MIMO].Flag.Lte18FwdPathSel = SET;
						}
					}		
					else if (Path == PAU_LTE26_S_INX)
					{
						g_OduCtrl[DTU_SISO].Lte26FwdPathSel = DL_SWITCHING;
						g_OduCtrl[DTU_SISO].Flag.Lte26FwdPathSel = SET;

						if (GetiRoRcuType() == __MiBOS_IRO_MIMO)
						{
							g_OduCtrl[DTU_MIMO].Lte26FwdPathSel = DL_SWITCHING;
							g_OduCtrl[DTU_MIMO].Flag.Lte26FwdPathSel = SET;
						}
					}						
#endif /* NEVER */
					
				}

				if (DebugCheckFunc(DEBUG_3TH_DL_SWITCHING, DEBUG_2ND_TX_ENABLE)) 
				{
					fw_dbgf( D_COM_CK, VT_BLUE "DL_SW_DEVICE_FAIL_CHECK : Path[%d] LTE Path Sel[%d]\n" VT_END, DL_SWITCHING);						
				}	
				
				*Step = DL_SW_SWITCH;
			}
			else
			{
				*DL_SW_SisoAmpOffCnt = 0;
			}

			if ( ((Mimo1AmpUse == _USE) || (Mimo2AmpUse == _USE)) &&
				 ( ((SisoDeviceFailCnt >= DEVICE_ALARM_CNT) && (MimoDeviceFailAlarm == NORMAL) && (MimoAmpOnOff == ENABLE)) ) )		
			{
				*FwdPathSelSts = DL_SWITCHING;
#ifdef NEVER
				//LTE FWD Path Select : MIMO
				if (Path == PAU_WLTE21_S_INX)
				{
					g_OduCtrl[DTU_SISO].Lte21FwdPathSel = DL_SWITCHING;
					g_OduCtrl[DTU_SISO].Flag.Lte21FwdPathSel = SET;

					if (GetiRoRcuType() == __MiBOS_IRO_MIMO)
					{
						g_OduCtrl[DTU_MIMO].Lte21FwdPathSel = DL_SWITCHING;
						g_OduCtrl[DTU_MIMO].Flag.Lte21FwdPathSel = SET;
					}
				}
				else if (Path == PAU_2G_LTE08_S_INX)
				{
					g_OduCtrl[DTU_SISO].Lte08FwdPathSel = DL_SWITCHING;
					g_OduCtrl[DTU_SISO].Flag.Lte08FwdPathSel = SET;

					if (GetiRoRcuType() == __MiBOS_IRO_MIMO)
					{
						g_OduCtrl[DTU_MIMO].Lte08FwdPathSel = DL_SWITCHING;
						g_OduCtrl[DTU_MIMO].Flag.Lte08FwdPathSel = SET;
					}
				}
				else if (Path == PAU_LTE18_S_INX)
				{
					g_OduCtrl[DTU_SISO].Lte18FwdPathSel = DL_SWITCHING;
					g_OduCtrl[DTU_SISO].Flag.Lte18FwdPathSel = SET;

					if (GetiRoRcuType() == __MiBOS_IRO_MIMO)
					{
						g_OduCtrl[DTU_MIMO].Lte18FwdPathSel = DL_SWITCHING;
						g_OduCtrl[DTU_MIMO].Flag.Lte18FwdPathSel = SET;
					}
				}		
				else if (Path == PAU_LTE26_S_INX)
				{
					g_OduCtrl[DTU_SISO].Lte26FwdPathSel = DL_SWITCHING;
					g_OduCtrl[DTU_SISO].Flag.Lte26FwdPathSel = SET;

					if (GetiRoRcuType() == __MiBOS_IRO_MIMO)
					{
						g_OduCtrl[DTU_MIMO].Lte26FwdPathSel = DL_SWITCHING;
						g_OduCtrl[DTU_MIMO].Flag.Lte26FwdPathSel = SET;
					}
				}		
#endif /* NEVER */
				
				if (DebugCheckFunc(DEBUG_3TH_DL_SWITCHING, DEBUG_2ND_TX_ENABLE)) 
				{
					fw_dbgf( D_COM_CK, VT_BLUE "DL_SW_DEVICE_FAIL_CHECK : Path[%d] LTE Path Sel[%d]\n" VT_END, DL_SWITCHING);						
				}	
				
				*Step = DL_SW_SWITCH;
			}
		}
		break;

		case DL_SW_SWITCH:
		{
			if (FwdOduPathSel != DL_SWITCHING)
			{
				*FwdPathSelSts = DL_SWITCHING;
#ifdef NEVER
				if (Path == PAU_WLTE21_S_INX)
				{
					g_OduCtrl[DTU_SISO].Lte21FwdPathSel = DL_SWITCHING;
					g_OduCtrl[DTU_SISO].Flag.Lte21FwdPathSel = SET;

					if (GetiRoRcuType() == __MiBOS_IRO_MIMO)
					{
						g_OduCtrl[DTU_MIMO].Lte21FwdPathSel = DL_SWITCHING;
						g_OduCtrl[DTU_MIMO].Flag.Lte21FwdPathSel = SET;
					}
				}
				else if (Path == PAU_2G_LTE08_S_INX)
				{
					g_OduCtrl[DTU_SISO].Lte08FwdPathSel = DL_SWITCHING;
					g_OduCtrl[DTU_SISO].Flag.Lte08FwdPathSel = SET;

					if (GetiRoRcuType() == __MiBOS_IRO_MIMO)
					{
						g_OduCtrl[DTU_MIMO].Lte08FwdPathSel = DL_SWITCHING;
						g_OduCtrl[DTU_MIMO].Flag.Lte08FwdPathSel = SET;
					}
				}
				else if (Path == PAU_LTE18_S_INX)
				{
					g_OduCtrl[DTU_SISO].Lte18FwdPathSel = DL_SWITCHING;
					g_OduCtrl[DTU_SISO].Flag.Lte18FwdPathSel = SET;

					if (GetiRoRcuType() == __MiBOS_IRO_MIMO)
					{
						g_OduCtrl[DTU_MIMO].Lte18FwdPathSel = DL_SWITCHING;
						g_OduCtrl[DTU_MIMO].Flag.Lte18FwdPathSel = SET;
					}
				}		
				else if (Path == PAU_LTE26_S_INX)
				{
					g_OduCtrl[DTU_SISO].Lte26FwdPathSel = DL_SWITCHING;
					g_OduCtrl[DTU_SISO].Flag.Lte26FwdPathSel = SET;

					if (GetiRoRcuType() == __MiBOS_IRO_MIMO)
					{
						g_OduCtrl[DTU_MIMO].Lte26FwdPathSel = DL_SWITCHING;
						g_OduCtrl[DTU_MIMO].Flag.Lte26FwdPathSel = SET;
					}
				}		
#endif /* NEVER */

				if (DebugCheckFunc(DEBUG_3TH_DL_SWITCHING, DEBUG_2ND_TX_ENABLE)) 
				{
					fw_dbgf( D_COM_CK, VT_BLUE "DL_SW_SWITCH : Path[%d] LTE Path Sel[%d]\n" VT_END, DL_SWITCHING);						
				}					
			}

			//2015-11-13	DL_Recovry 추가

			if ( ((Siso1AmpUse == _USE) || (Siso2AmpUse == _USE)) && (SisoAmpRecvFlag == TRUE) && 
				 (FwdPathSelUserCtrl != DL_SWITCHING) &&
				 ( (SisoAmpUserOff != DISABLE) && (SisoAmpOnOff == ENABLE) && (SisoDeviceFailAlarm == NORMAL) && (SisoAmpOffCause != PauUsrOff)) )

			{
				//Recovery
				*FwdPathSelSts = NORMAL;
#ifdef NEVER
				if (Path == PAU_WLTE21_S_INX)
				{
					g_OduCtrl[DTU_SISO].Lte21FwdPathSel = NORMAL;
					g_OduCtrl[DTU_SISO].Flag.Lte21FwdPathSel = SET;

					if (GetiRoRcuType() == __MiBOS_IRO_MIMO)
					{
						g_OduCtrl[DTU_MIMO].Lte21FwdPathSel = NORMAL;
						g_OduCtrl[DTU_MIMO].Flag.Lte21FwdPathSel = SET;
					}
				}
				else if (Path == PAU_2G_LTE08_S_INX)
				{
					g_OduCtrl[DTU_SISO].Lte08FwdPathSel = NORMAL;
					g_OduCtrl[DTU_SISO].Flag.Lte08FwdPathSel = SET;

					if (GetiRoRcuType() == __MiBOS_IRO_MIMO)
					{
						g_OduCtrl[DTU_MIMO].Lte08FwdPathSel = NORMAL;
						g_OduCtrl[DTU_MIMO].Flag.Lte08FwdPathSel = SET;
					}
				}
				else if (Path == PAU_LTE18_S_INX)
				{
					g_OduCtrl[DTU_SISO].Lte18FwdPathSel = NORMAL;
					g_OduCtrl[DTU_SISO].Flag.Lte18FwdPathSel = SET;

					if (GetiRoRcuType() == __MiBOS_IRO_MIMO)
					{
						g_OduCtrl[DTU_MIMO].Lte18FwdPathSel = NORMAL;
						g_OduCtrl[DTU_MIMO].Flag.Lte18FwdPathSel = SET;
					}
				}		
				else if (Path == PAU_LTE26_S_INX)
				{
					g_OduCtrl[DTU_SISO].Lte26FwdPathSel = NORMAL;
					g_OduCtrl[DTU_SISO].Flag.Lte26FwdPathSel = SET;

					if (GetiRoRcuType() == __MiBOS_IRO_MIMO)
					{
						g_OduCtrl[DTU_MIMO].Lte26FwdPathSel = NORMAL;
						g_OduCtrl[DTU_MIMO].Flag.Lte26FwdPathSel = SET;
					}
				}		
#endif /* NEVER */
				
				if (DebugCheckFunc(DEBUG_3TH_DL_SWITCHING, DEBUG_2ND_TX_ENABLE)) 
				{
					fw_dbgf( D_COM_CK, VT_BLUE "DL_SW_SWITCH Recovery: Path[%d] Path Sel[%d]\n" VT_END, Path, NORMAL);						
				}	
				*Step = DL_SW_DEVICE_FAIL_CHECK;
			}			
		}
		break;

	}

	if (DebugCheckFunc(DEBUG_3TH_DL_SWITCHING, DEBUG_2ND_TX_ENABLE)) 
	{
		fw_dbgf( D_COM_CK, VT_BLUE "Path[%d] USE[%d] M-Amp1[%d] 2[%d], S-Alarm[%d], M-Alarm[%d], FwdPathSel[%d], Step[%d]\n" VT_END, Path, Mimo1AmpUse, Mimo2AmpUse, MimoAmpOnOff, SisoDeviceFailAlarm, MimoDeviceFailAlarm, FwdOduPathSel, *Step);					
	}			
}

///////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////
#endif /* NEVER */

#if 1
///////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////
// SIM
///////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////
//시험 시 3.00, Default 1.50
#ifdef NEVER
#define SIM_VSWR_LMT_WLTE21 	300		//3.00
#define SIM_VSWR_LMT_2G_LTE08	300		//3.00
#define SIM_VSWR_LMT_LTE18 		300		//3.00
#define SIM_VSWR_LMT_LTE26 		300		//3.00
//
//#define SIM_AC_HIGH_LMT 		2300	//230.0
#define SIM_AC_LOW_LMT 			1900	//2100	//210.0

#define SIM_REAL_PWR_HIGH_LMT_MIMO 	1400	//300		// Wh
#define SIM_REAL_PWR_HIGH_LMT_SISO  700
//#define SIM_REAL_PWR_LOW_LMT 	200		// Wh
#endif /* NEVER */

#define SIM_RETRY_MAX			3
#define SIM_AUTO_ID_WAIT_MAX		300		//	5Min = 1Sec*60*5
#define SIM_AUTO_INSTALL_WAIT_MAX	300		//	5Min = 1Sec*60*5

#define SIM_AUTO_DELAY_LOW_LVL		 400		//	 40.0uSec
#define SIM_AUTO_DELAY_HIGH_LVL		1200		//	120.0uSec

#define SIM_MEASURE_CNT			3//9//	2			//5


void SimDebug(char *DbgBuffer, const char * fmt, ...)
{	
	va_list args;
	char printbuffer[1024];


	memset(printbuffer, 0, sizeof( printbuffer ));

	va_start(args, fmt);

	/* For this to work, printbuffer must be larger than
	 * anything we ever want to print.
	 */
	vsnprintf(printbuffer, sizeof(printbuffer), fmt, args);	//semgrep	vsprintf(printbuffer, fmt, args);
	va_end(args);

	memcpy(DbgBuffer, printbuffer, SIM_DBG_LEN);
}

#define SIM_RPT_CHECK_OK				0
#define SIM_RPT_CHECK_SFP_REMOVE		1
#define SIM_RPT_CHECK_ODU_AMP_COM		2
#define SIM_RPT_CHECK_UPNODE_LINK		3
#define SIM_RPT_CHECK_INIT_ID   		4

INT8U Sim_RptCheck(void)
{
	INT8U OptFailFlag = FALSE;
	INT8U LinkFailFlag = FALSE;
	INT8U UpNodeLinkFailFlag = FALSE;
	INT8U MhsInx = 0;
	
	ST_SubIDStr ID;	
	SysSubid_Vaild_Check(&ID);
	
	//OPT Status Check

	if (DebugCheckFunc(DEBUG_3TH_SIM, DEBUG_2ND_TX_ENABLE)) 
		fw_dbgf( D_COM_CK, VT_MAGENTA "SfpInsertMain[0x%X], DigtalBDFail[%d] PD0Fail[%d]\n" VT_END, 
				g_IRoSts->SfpInsertMain, g_IRoSts->IRoAlm.DigtalBDFail, g_IRoSts->IRoAlm.PD0Fail);					

	if((BitRead(g_IRoSts->SfpInsertMain, 7) == 0) && (BitRead(g_IRoSts->SfpInsertMain, 6) == 0))
	{
		if (g_IRoSts->IRoAlm.DigtalBDFail == ALARM) 					OptFailFlag = TRUE;	
		if (g_IRoSts->IRoAlm.PD0Fail == ALARM) 							OptFailFlag = TRUE;	

		if (OptFailFlag == TRUE) return SIM_RPT_CHECK_SFP_REMOVE;
	}
	else
	{
		return SIM_RPT_CHECK_SFP_REMOVE;
	}

	//Amp Link Fail Check 
	if ((AmpUseFlagReturnFunc(PAU_WLTE21_S_INX) == _USE) && (g_IRoSts->PauInsert.WLte21_S == INSERT))		//2016-12-06
	{
		if (g_IRoSts->IRoAlm.FwdAmpLinkFail_WLte21_S == ALARM) 			LinkFailFlag = TRUE;
		if (g_SysSts->AmpSts.Pau1stRecv[PAU_WLTE21_S_INX] == FALSE) 	LinkFailFlag = TRUE;
	}			
	if ((AmpUseFlagReturnFunc(PAU_2G_LTE08_S_INX) == _USE) && (g_IRoSts->PauInsert._2G_Lte08_S == INSERT))		//2016-12-06
	{
		if (g_IRoSts->IRoAlm.FwdAmpLinkFail_2G_Lte08_S == ALARM) 		LinkFailFlag = TRUE;
		if (g_SysSts->AmpSts.Pau1stRecv[PAU_2G_LTE08_S_INX] == FALSE) 	LinkFailFlag = TRUE;
	}
	if ((AmpUseFlagReturnFunc(PAU_LTE18_S_INX) == _USE) && (g_IRoSts->PauInsert.Lte18_S == INSERT))		//2016-12-06
	{
		if (g_IRoSts->IRoAlm.FwdAmpLinkFail_Lte18_S == ALARM) 			LinkFailFlag = TRUE;
		if (g_SysSts->AmpSts.Pau1stRecv[PAU_LTE18_S_INX] == FALSE) 		LinkFailFlag = TRUE;
	}
	if ((AmpUseFlagReturnFunc(PAU_LTE26_S_INX) == _USE) && (g_IRoSts->PauInsert.Lte26_20M_S == INSERT))		//2016-12-06
	{
		if (g_IRoSts->IRoAlm.FwdAmpLinkFail_Lte26_S == ALARM) 			LinkFailFlag = TRUE;
		if (g_SysSts->AmpSts.Pau1stRecv[PAU_LTE26_S_INX] == FALSE) 		LinkFailFlag = TRUE;
	}
	//ODU
	if (g_IRoSts->IRoAlm.DigtalBDLinkFail == ALARM) 					LinkFailFlag = TRUE; 
	if (g_SysSts->OduSts.Odu_FirstRecive[DTU_SISO] == FALSE)			LinkFailFlag = TRUE;
	
	if (GetiRoRcuType() == __MiBOS_IRO_MIMO)
	{
		if ((AmpUseFlagReturnFunc(PAU_WLTE21_M_INX) == _USE) && (g_IRoSts->PauInsert.WLte21_M == INSERT))		//2016-12-06
		{
			if (g_IRoSts->IRoAlm.FwdAmpLinkFail_WLte21_M == ALARM) 		LinkFailFlag = TRUE;
			if (g_SysSts->AmpSts.Pau1stRecv[PAU_WLTE21_M_INX] == FALSE) LinkFailFlag = TRUE;
		}		
		if ((AmpUseFlagReturnFunc(PAU_LTE08_M_INX) == _USE) && (g_IRoSts->PauInsert.Lte08_M == INSERT))		//2016-12-06
		{
			if (g_IRoSts->IRoAlm.FwdAmpLinkFail_Lte08_M == ALARM) 		LinkFailFlag = TRUE;
			if (g_SysSts->AmpSts.Pau1stRecv[PAU_LTE08_M_INX] == FALSE) 	LinkFailFlag = TRUE;
		}
		if ((AmpUseFlagReturnFunc(PAU_LTE18_M_INX) == _USE) && (g_IRoSts->PauInsert.Lte18_M == INSERT))		//2016-12-06
		{
			if (g_IRoSts->IRoAlm.FwdAmpLinkFail_Lte18_M == ALARM) 		LinkFailFlag = TRUE;
			if (g_SysSts->AmpSts.Pau1stRecv[PAU_LTE18_M_INX] == FALSE) 	LinkFailFlag = TRUE;
		}
		if ((AmpUseFlagReturnFunc(PAU_LTE26_M_INX) == _USE) && (g_IRoSts->PauInsert.Lte26_20M_M == INSERT))		//2016-12-06
		{
			if (g_IRoSts->IRoAlm.FwdAmpLinkFail_Lte26_M == ALARM) 		LinkFailFlag = TRUE;
			if (g_SysSts->AmpSts.Pau1stRecv[PAU_LTE26_M_INX] == FALSE) 	LinkFailFlag = TRUE;
		}
		//ODU
		if (g_IRoSts->IRoAlm.DigtalBDLinkFail_M == ALARM) 				LinkFailFlag = TRUE; 
		if (g_SysSts->OduSts.Odu_FirstRecive[DTU_MIMO] == FALSE)		LinkFailFlag = TRUE;
			
	}

	//Init ID Set
	if (g_SysSts->OduSts.QroInitIdSetSetp != QRO_ID_INIT_SET_END)
	{
		if (DebugCheckFunc(DEBUG_3TH_SIM, DEBUG_2ND_TX_ENABLE)) 
			fw_dbgf( D_COM_CK, VT_CYAN "QroInitIdSetSetp[%d]\n" VT_END, g_SysSts->OduSts.QroInitIdSetSetp);
		
		return SIM_RPT_CHECK_INIT_ID;
	}


	if (DebugCheckFunc(DEBUG_3TH_SIM, DEBUG_2ND_TX_ENABLE)) 
		fw_dbgf( D_COM_CK, VT_CYAN "AMP USE[%d,%d,%d,%d,%d,%d,%d,%d]\n" VT_END, 
				AmpUseFlagReturnFunc(PAU_WLTE21_S_INX), 
				AmpUseFlagReturnFunc(PAU_2G_LTE08_S_INX),
				AmpUseFlagReturnFunc(PAU_LTE18_S_INX), 
				AmpUseFlagReturnFunc(PAU_LTE26_S_INX),
				AmpUseFlagReturnFunc(PAU_WLTE21_M_INX), 
				AmpUseFlagReturnFunc(PAU_LTE08_M_INX),
				AmpUseFlagReturnFunc(PAU_LTE18_M_INX), 
				AmpUseFlagReturnFunc(PAU_LTE26_M_INX));					
	if (DebugCheckFunc(DEBUG_3TH_SIM, DEBUG_2ND_TX_ENABLE)) 
		fw_dbgf( D_COM_CK, VT_CYAN "AMP Link[%d,%d,%d,%d,%d,%d,%d,%d]\n" VT_END, 
				g_IRoSts->IRoAlm.FwdAmpLinkFail_WLte21_S,
				g_IRoSts->IRoAlm.FwdAmpLinkFail_2G_Lte08_S,
				g_IRoSts->IRoAlm.FwdAmpLinkFail_Lte18_S,
				g_IRoSts->IRoAlm.FwdAmpLinkFail_Lte26_S,
				g_IRoSts->IRoAlm.FwdAmpLinkFail_WLte21_M,
				g_IRoSts->IRoAlm.FwdAmpLinkFail_Lte08_M,
				g_IRoSts->IRoAlm.FwdAmpLinkFail_Lte18_M,
				g_IRoSts->IRoAlm.FwdAmpLinkFail_Lte26_M);					
	if (DebugCheckFunc(DEBUG_3TH_SIM, DEBUG_2ND_TX_ENABLE)) 
		fw_dbgf( D_COM_CK, VT_CYAN "AMP Recv[%d,%d,%d,%d,%d,%d,%d,%d]\n" VT_END, 
				g_SysSts->AmpSts.Pau1stRecv[PAU_WLTE21_S_INX],
				g_SysSts->AmpSts.Pau1stRecv[PAU_2G_LTE08_S_INX],
				g_SysSts->AmpSts.Pau1stRecv[PAU_LTE18_S_INX],
				g_SysSts->AmpSts.Pau1stRecv[PAU_LTE26_S_INX],
				g_SysSts->AmpSts.Pau1stRecv[PAU_WLTE21_M_INX],
				g_SysSts->AmpSts.Pau1stRecv[PAU_LTE08_M_INX],
				g_SysSts->AmpSts.Pau1stRecv[PAU_LTE18_M_INX],
				g_SysSts->AmpSts.Pau1stRecv[PAU_LTE26_M_INX]);					
	
	if (DebugCheckFunc(DEBUG_3TH_SIM, DEBUG_2ND_TX_ENABLE)) 
		fw_dbgf( D_COM_CK, VT_CYAN "DTU Link,Recv[%d,%d %d,%d]\n" VT_END, 
				g_IRoSts->IRoAlm.DigtalBDLinkFail,
				g_SysSts->OduSts.Odu_FirstRecive[DTU_SISO],					
				g_IRoSts->IRoAlm.DigtalBDLinkFail_M,
				g_SysSts->OduSts.Odu_FirstRecive[DTU_MIMO]);					

	if (LinkFailFlag == TRUE) return SIM_RPT_CHECK_ODU_AMP_COM;
	
	//UpNode Broadcast Meg Recv Check

	if (g_IRoSts->iTreeSts.QEMHSSts == TREE_LINKFAIL) 		UpNodeLinkFailFlag = TRUE;
	if (g_IRoSts->iTreeSts.QMHSSts == TREE_LINKFAIL) 		UpNodeLinkFailFlag = TRUE;

	if (AmhsConnectionRo((ST_SubIDStr *)&g_SysSts->SysSubID) == TRUE)	//2016-01-28
	{
		if ( ((ID.QSHS_QHUB >= 0x01) && (ID.QSHS_QHUB <= QSHS_BR_MAX)) &&	//QASHS-RO
		          ( ((ID.QSHS_QHUB_ID >= 0x01) && (ID.QSHS_QHUB_ID <= QSHS_QHUB_MAX)) || 
		            ((ID.QSHS_QHUB_ID >= 0x09) && (ID.QSHS_QHUB_ID <= (0x09 + QSHS_QHUB_MAX))) ) )
		{
			if ((ID.QSHS_QHUB_ID >= 0x01) && (ID.QSHS_QHUB_ID <= QSHS_QHUB_MAX))
			{
				MhsInx = ID.QSHS_QHUB_ID - 1;		// 0~2
				//ShsInx = ID.QSHS_QHUB - 1;			// 0~7
			}
			else if ((ID.QSHS_QHUB_ID >= 0x09) && (ID.QSHS_QHUB_ID <= (0x09 + QSHS_QHUB_MAX)))
			{
				MhsInx = ID.QSHS_QHUB_ID - 0x09;	// 0~2
				//ShsInx = ID.QSHS_QHUB - 1;			// 0~7
			}		
			
			if (g_IRoSts->iTreeSts.QSHS_QHUBSts[MhsInx].QSHS_HUB.Sts == TREE_LINKFAIL) UpNodeLinkFailFlag = TRUE; 


		}
	}


	if (DebugCheckFunc(DEBUG_3TH_SIM, DEBUG_2ND_TX_ENABLE)) 
		fw_dbgf( D_COM_CK, VT_YELLOW "Tree[%d,%d,MhsInx(%d) %d]\n" VT_END, 
				g_IRoSts->iTreeSts.QEMHSSts, g_IRoSts->iTreeSts.QMHSSts, MhsInx, g_IRoSts->iTreeSts.QSHS_QHUBSts[MhsInx].QSHS_HUB.Sts);					
	

	if (UpNodeLinkFailFlag == TRUE) return SIM_RPT_CHECK_UPNODE_LINK;


	return SIM_RPT_CHECK_OK;
}


void Sim_Sts_Init(void)
{
	INT8U SimStrInx = 0;

	for ( SimStrInx = 0; SimStrInx < SIM_MAX; SimStrInx++)
		memset((INT8U*)&g_SimReportSts[SimStrInx], 0x00, sizeof(ST_SimReport));
}

INT8U Sim_Attn_Check(INT8U *SimResult, INT8U AttVal)
{
	INT8U Ret = TRUE;
	INT8U AmpInx = 0;
	INT8U ReportInx = 0;

	if (AmpUseFlagReturnFunc(PAU_WLTE21_S_INX) == _USE) 
	{
		if (g_IRoSts->FwdOutAttn_WLte21_S == AttVal) SimResult[PAU_WLTE21_S_INX] = SUCCESS;
		else										 SimResult[PAU_WLTE21_S_INX] = FAIL;
	}
	else SimResult[PAU_WLTE21_S_INX] = SUCCESS;

	if (AmpUseFlagReturnFunc(PAU_2G_LTE08_S_INX) == _USE) 
	{
		if (g_IRoSts->FwdOutAttn_2G_Lte08_S == AttVal)  SimResult[PAU_2G_LTE08_S_INX] = SUCCESS;
		else											SimResult[PAU_2G_LTE08_S_INX] = FAIL;
	}
	else SimResult[PAU_2G_LTE08_S_INX] = SUCCESS;

	if (AmpUseFlagReturnFunc(PAU_LTE18_S_INX) == _USE) 
	{
		if (g_IRoSts->FwdOutAttn_Lte18_S == AttVal)     SimResult[PAU_LTE18_S_INX] = SUCCESS;
		else											SimResult[PAU_LTE18_S_INX] = FAIL;
	}
	else SimResult[PAU_LTE18_S_INX] = SUCCESS;
	
	if (AmpUseFlagReturnFunc(PAU_LTE26_S_INX) == _USE) 
	{
		if (g_IRoSts->FwdOutAttn_Lte26_20M_10M_S == AttVal) SimResult[PAU_LTE26_S_INX] = SUCCESS;
		else											 	SimResult[PAU_LTE26_S_INX] = FAIL;
	}
	else SimResult[PAU_LTE26_S_INX] = SUCCESS;
	
	if (GetiRoRcuType() == __MiBOS_IRO_MIMO)
	{
		if (AmpUseFlagReturnFunc(PAU_WLTE21_M_INX) == _USE) 
		{
			if (g_IRoSts->FwdOutAttn_WLte21_M == AttVal) SimResult[PAU_WLTE21_M_INX] = SUCCESS;
			else										 SimResult[PAU_WLTE21_M_INX] = FAIL;
		}
		else SimResult[PAU_WLTE21_M_INX] = SUCCESS;

		if (AmpUseFlagReturnFunc(PAU_LTE08_M_INX) == _USE) 
		{
			if (g_IRoSts->FwdOutAttn_Lte08_M == AttVal)  SimResult[PAU_LTE08_M_INX] = SUCCESS;
			else										 SimResult[PAU_LTE08_M_INX] = FAIL;
		}
		else SimResult[PAU_LTE08_M_INX] = SUCCESS;

		if (AmpUseFlagReturnFunc(PAU_LTE18_M_INX) == _USE) 
		{
			if (g_IRoSts->FwdOutAttn_Lte18_M == AttVal)     SimResult[PAU_LTE18_M_INX] = SUCCESS;
			else											SimResult[PAU_LTE18_M_INX] = FAIL;
		}
		else SimResult[PAU_LTE18_M_INX] = SUCCESS;
		
		if (AmpUseFlagReturnFunc(PAU_LTE26_M_INX) == _USE) 
		{
			if (g_IRoSts->FwdOutAttn_Lte26_20M_10M_M == AttVal) SimResult[PAU_LTE26_M_INX] = SUCCESS;
			else											 	SimResult[PAU_LTE26_M_INX] = FAIL;
		}
		else SimResult[PAU_LTE26_M_INX] = SUCCESS;
	}

	//Report Result Update 
	//Report Data Update
	ReportInx = AttVal / 2;
	ReportInx %= SIM_MAX;

	ReportInx = SIM_MAX - ReportInx - 1;
	
	for ( AmpInx = PAU_WLTE21_S_INX; AmpInx <= PAU_LTE26_S_INX; AmpInx++)
	{
		if (SimResult[AmpInx] == SUCCESS) Ret = FALSE;
		g_SimReportSts[ReportInx].AmpFwdOutAtt = AttVal;//SIM_ATTN_MAX - AttVal;		
		g_SimReportSts[ReportInx].Result[AmpInx].Att = SimResult[AmpInx];		
	}

	if (GetiRoRcuType() == __MiBOS_IRO_MIMO) 
	{
		for ( AmpInx = PAU_WLTE21_M_INX; AmpInx < PAU_MAX; AmpInx++)
		{
			if (SimResult[AmpInx] == SUCCESS) Ret = FALSE;
		g_SimReportSts[ReportInx].AmpFwdOutAtt = AttVal;//SIM_ATTN_MAX - AttVal;		
			g_SimReportSts[SIM_STR_INX0].Result[AmpInx].Att = SimResult[AmpInx];		
		}				
	}	
	else	//Mask
	{
		for ( AmpInx = PAU_WLTE21_M_INX; AmpInx < PAU_MAX; AmpInx++)
		{
			g_SimReportSts[ReportInx].AmpFwdOutAtt = AttVal;//SIM_ATTN_MAX - AttVal;		
			g_SimReportSts[SIM_STR_INX0].Result[AmpInx].Att = SUCCESS;		
		}				
	}


	//Result, All Fail?
	for ( AmpInx = PAU_WLTE21_S_INX; AmpInx <= PAU_LTE26_S_INX; AmpInx++)
	{
		if (SimResult[AmpInx] == SUCCESS) Ret = FALSE;
	}

	if (GetiRoRcuType() == __MiBOS_IRO_MIMO) 
	{
		for ( AmpInx = PAU_WLTE21_M_INX; AmpInx < PAU_MAX; AmpInx++)
		{
			if (SimResult[AmpInx] == SUCCESS) Ret = FALSE;
		}				
	}

	if (DebugCheckFunc(DEBUG_3TH_SIM, DEBUG_2ND_TX_ENABLE)) 
		fw_dbgf( D_COM_CK, VT_BLUE "Att[%d,%d,%d,%d,%d,%d,%d,%d][%d], SimResult[%d,%d,%d,%d,%d,%d,%d,%d] Ret[%d]\n" VT_END, 
					g_IRoSts->FwdOutAttn_WLte21_S, 	
					g_IRoSts->FwdOutAttn_2G_Lte08_S, 
					g_IRoSts->FwdOutAttn_Lte18_S, 	
					g_IRoSts->FwdOutAttn_Lte26_20M_10M_S, 	
					g_IRoSts->FwdOutAttn_WLte21_M, 	
					g_IRoSts->FwdOutAttn_Lte08_M, 	
					g_IRoSts->FwdOutAttn_Lte18_M, 	
					g_IRoSts->FwdOutAttn_Lte26_20M_10M_M, AttVal,	
					SimResult[PAU_WLTE21_S_INX],
					SimResult[PAU_2G_LTE08_S_INX],
					SimResult[PAU_LTE18_S_INX],
					SimResult[PAU_LTE26_S_INX],
					SimResult[PAU_WLTE21_M_INX],
					SimResult[PAU_LTE08_M_INX],
					SimResult[PAU_LTE18_M_INX],
					SimResult[PAU_LTE26_M_INX], Ret);

	return Ret;
}

INT8U Sim_Amp_Check(INT8U *SimResult)
{
	INT8U Ret = TRUE;
	INT8U AmpInx = 0;

	if (AmpUseFlagReturnFunc(PAU_WLTE21_S_INX) == _USE) 
	{
		if (g_IRoSts->IRoAlm.FwdAmpOnOff_WLte21_S == ENABLE) SimResult[PAU_WLTE21_S_INX] = SUCCESS;
		else										 		 SimResult[PAU_WLTE21_S_INX] = FAIL;

	}
	else SimResult[PAU_WLTE21_S_INX] = SUCCESS;

	

	if (AmpUseFlagReturnFunc(PAU_2G_LTE08_S_INX) == _USE) 
	{
		if (g_IRoSts->IRoAlm.FwdAmpOnOff_2G_Lte08_S == ENABLE)  SimResult[PAU_2G_LTE08_S_INX] = SUCCESS;
		else													SimResult[PAU_2G_LTE08_S_INX] = FAIL;
	}
	else SimResult[PAU_2G_LTE08_S_INX] = SUCCESS;

	if (AmpUseFlagReturnFunc(PAU_LTE18_S_INX) == _USE) 
	{
		if (g_IRoSts->IRoAlm.FwdAmpOnOff_Lte18_S == ENABLE)     SimResult[PAU_LTE18_S_INX] = SUCCESS;
		else													SimResult[PAU_LTE18_S_INX] = FAIL;
	}
	else SimResult[PAU_LTE18_S_INX] = SUCCESS;
	
	if (AmpUseFlagReturnFunc(PAU_LTE26_S_INX) == _USE) 
	{
		if (g_IRoSts->IRoAlm.FwdAmpOnOff_Lte26_S == ENABLE) SimResult[PAU_LTE26_S_INX] = SUCCESS;
		else											 	SimResult[PAU_LTE26_S_INX] = FAIL;
	}
	else SimResult[PAU_LTE26_S_INX] = SUCCESS;
	
	if (GetiRoRcuType() == __MiBOS_IRO_MIMO)
	{
		if (AmpUseFlagReturnFunc(PAU_WLTE21_M_INX) == _USE) 
		{
			if (g_IRoSts->IRoAlm.FwdAmpOnOff_WLte21_M == ENABLE) SimResult[PAU_WLTE21_M_INX] = SUCCESS;
			else										 		 SimResult[PAU_WLTE21_M_INX] = FAIL;
		}
		else SimResult[PAU_WLTE21_M_INX] = SUCCESS;

		if (AmpUseFlagReturnFunc(PAU_LTE08_M_INX) == _USE) 
		{
			if (g_IRoSts->IRoAlm.FwdAmpOnOff_Lte08_M == ENABLE)  SimResult[PAU_LTE08_M_INX] = SUCCESS;
			else										 		 SimResult[PAU_LTE08_M_INX] = FAIL;
		}
		else SimResult[PAU_LTE08_M_INX] = SUCCESS;

		if (AmpUseFlagReturnFunc(PAU_LTE18_M_INX) == _USE) 
		{
			if (g_IRoSts->IRoAlm.FwdAmpOnOff_Lte18_M == ENABLE) SimResult[PAU_LTE18_M_INX] = SUCCESS;
			else												SimResult[PAU_LTE18_M_INX] = FAIL;
		}
		else SimResult[PAU_LTE18_M_INX] = SUCCESS;
		
		if (AmpUseFlagReturnFunc(PAU_LTE26_M_INX) == _USE) 
		{
			if (g_IRoSts->IRoAlm.FwdAmpOnOff_Lte26_M == ENABLE) SimResult[PAU_LTE26_M_INX] = SUCCESS;
			else											 	SimResult[PAU_LTE26_M_INX] = FAIL;
		}
		else SimResult[PAU_LTE26_M_INX] = SUCCESS;
	}

	//Report Result Update 
	for ( AmpInx = PAU_WLTE21_S_INX; AmpInx <= PAU_LTE26_S_INX; AmpInx++)
	{
		if (SimResult[AmpInx] == SUCCESS) Ret = FALSE;
		g_SimReportSts[SIM_STR_INX0].Result[AmpInx].AmpOnOff = SimResult[AmpInx];		
	}

	if (GetiRoRcuType() == __MiBOS_IRO_MIMO) 
	{
		for ( AmpInx = PAU_WLTE21_M_INX; AmpInx < PAU_MAX; AmpInx++)
		{
			if (SimResult[AmpInx] == SUCCESS) Ret = FALSE;
			g_SimReportSts[SIM_STR_INX0].Result[AmpInx].AmpOnOff = SimResult[AmpInx];		
		}				
	}	
	else	//Mask
	{
		for ( AmpInx = PAU_WLTE21_M_INX; AmpInx < PAU_MAX; AmpInx++)
		{
			g_SimReportSts[SIM_STR_INX0].Result[AmpInx].AmpOnOff = SUCCESS;		
		}				
	}
		

	//Result, All Fail?
	for ( AmpInx = PAU_WLTE21_S_INX; AmpInx <= PAU_LTE26_S_INX; AmpInx++)
	{
		if (SimResult[AmpInx] == SUCCESS) Ret = FALSE;
	}

	if (GetiRoRcuType() == __MiBOS_IRO_MIMO) 
	{
		for ( AmpInx = PAU_WLTE21_M_INX; AmpInx < PAU_MAX; AmpInx++)
		{
			if (SimResult[AmpInx] == SUCCESS) Ret = FALSE;
		}				
	}

	if (DebugCheckFunc(DEBUG_3TH_SIM, DEBUG_2ND_TX_ENABLE)) 
		fw_dbgf( D_COM_CK, VT_BLUE "Amp[%d,%d,%d,%d,%d,%d,%d,%d], SimResult[%d,%d,%d,%d,%d,%d,%d,%d] Ret[%d]\n" VT_END, 
					g_IRoSts->IRoAlm.FwdAmpOnOff_WLte21_S, 	
					g_IRoSts->IRoAlm.FwdAmpOnOff_2G_Lte08_S, 
					g_IRoSts->IRoAlm.FwdAmpOnOff_Lte18_S, 	
					g_IRoSts->IRoAlm.FwdAmpOnOff_Lte26_S, 	
					g_IRoSts->IRoAlm.FwdAmpOnOff_WLte21_M, 	
					g_IRoSts->IRoAlm.FwdAmpOnOff_Lte08_M, 	
					g_IRoSts->IRoAlm.FwdAmpOnOff_Lte18_M, 	
					g_IRoSts->IRoAlm.FwdAmpOnOff_Lte26_M,
					SimResult[PAU_WLTE21_S_INX],
					SimResult[PAU_2G_LTE08_S_INX],
					SimResult[PAU_LTE18_S_INX],
					SimResult[PAU_LTE26_S_INX],
					SimResult[PAU_WLTE21_M_INX],
					SimResult[PAU_LTE08_M_INX],
					SimResult[PAU_LTE18_M_INX],
					SimResult[PAU_LTE26_M_INX], Ret);

	return Ret;
}

void SimLedDisplay(void)
{
	if(TimeOverCheck(TimerSimLed))
	{
		TimerRegist(TimerSimLed, g_SysSts->SimLedTimeLmt);

		if ((g_SysSts->SimStep == SIM_INIT) || (g_SysSts->SimStep == SIM_CANCEL))
		{
			Set_GPIO(SIM_LED, IO_LOW);			//OFF
		}
		else if ((g_SysSts->SimStep == SIM_ENV_MEASURE_FAIL) || (g_SysSts->SimStep == SIM_INIT_ERROR))
		{
			Set_GPIO(SIM_LED, IO_HIGH);			//ON
		}
		else
		{
			SimLed ^= 1;
			Set_GPIO(SIM_LED, SimLed);
		}
	}
}


#if 1	//AVG

INT8U Sim_EnvValue_chk(INT8U *SimResult, INT8U SimAttn)
{
	INT8U i = 0;
	INT8U ReportInx = 0;
	INT8U AmpInx = 0;
	INT8U Ret = FALSE;
	INT16U AcInVolt = WORD(g_CurrSimStatsSts->AcInVolt.Data.AvgVal[0], g_CurrSimStatsSts->AcInVolt.Data.AvgVal[1]);
	INT16U RealPwr  = WORD(g_CurrSimStatsSts->RealPwr.Data.AvgVal[0],  g_CurrSimStatsSts->RealPwr.Data.AvgVal[1]);

	INT16U SimVswrThreshold 	= WORD(g_IRoSts->SimVswrThreshold[0], 	g_IRoSts->SimVswrThreshold[1]);
	INT16U SimAcThreshold 		= WORD(g_IRoSts->SimAcThreshold[0], 	g_IRoSts->SimAcThreshold[1]);
	INT16U SimPwrThreshold_Mimo = WORD(g_IRoSts->SimPwrThreshold_Mimo[0], 	g_IRoSts->SimPwrThreshold_Mimo[1]);
	INT16U SimPwrThreshold_Siso = WORD(g_IRoSts->SimPwrThreshold_Siso[0], 	g_IRoSts->SimPwrThreshold_Siso[1]);


	//Report Data Update
	ReportInx = SimAttn / 2;
	ReportInx %= SIM_MAX;
	ReportInx = SIM_MAX - ReportInx - 1;

	//Return Loss	0.01 Step
	if ((AmpUseFlagReturnFunc(PAU_WLTE21_S_INX) == _USE) &&
		(WORD(g_CurrSimStatsSts->FwdAmpVSWRFail_WLte21_S.Data.AvgVal[0], 	g_CurrSimStatsSts->FwdAmpVSWRFail_WLte21_S.Data.AvgVal[1]) 	> SimVswrThreshold))
	{
		SimResult[PAU_WLTE21_S_INX] = FAIL;
		g_SimReportSts[ReportInx].Result[PAU_WLTE21_S_INX].VswrFail = FAIL;
	}
	if ((AmpUseFlagReturnFunc(PAU_2G_LTE08_S_INX) == _USE) &&
		(WORD(g_CurrSimStatsSts->FwdAmpVSWRFail_2G_Lte08_S.Data.AvgVal[0], 	g_CurrSimStatsSts->FwdAmpVSWRFail_2G_Lte08_S.Data.AvgVal[1]) > SimVswrThreshold))
	{
		SimResult[PAU_2G_LTE08_S_INX] = FAIL;
		g_SimReportSts[ReportInx].Result[PAU_2G_LTE08_S_INX].VswrFail = FAIL;
	}
	if ((AmpUseFlagReturnFunc(PAU_LTE18_S_INX) == _USE) &&
		(WORD(g_CurrSimStatsSts->FwdAmpVSWRFail_Lte18_S.Data.AvgVal[0], 	g_CurrSimStatsSts->FwdAmpVSWRFail_Lte18_S.Data.AvgVal[1]) 	> SimVswrThreshold))
	{
		SimResult[PAU_LTE18_S_INX] = FAIL;
		g_SimReportSts[ReportInx].Result[PAU_LTE18_S_INX].VswrFail = FAIL;
	}
	if ((AmpUseFlagReturnFunc(PAU_LTE26_S_INX) == _USE) &&
		(WORD(g_CurrSimStatsSts->FwdAmpVSWRFail_Lte26_S.Data.AvgVal[0], 	g_CurrSimStatsSts->FwdAmpVSWRFail_Lte26_S.Data.AvgVal[1]) 	> SimVswrThreshold))
	{
		SimResult[PAU_LTE26_S_INX] = FAIL;
		g_SimReportSts[ReportInx].Result[PAU_LTE26_S_INX].VswrFail = FAIL;
	}

	if (GetiRoRcuType() == __MiBOS_IRO_MIMO) 
	{
		if ((AmpUseFlagReturnFunc(PAU_WLTE21_M_INX) == _USE) &&
			(WORD(g_CurrSimStatsSts->FwdAmpVSWRFail_WLte21_M.Data.AvgVal[0], 	g_CurrSimStatsSts->FwdAmpVSWRFail_WLte21_M.Data.AvgVal[1]) 	> SimVswrThreshold)) 
		{
			SimResult[PAU_WLTE21_M_INX] = FAIL;
			g_SimReportSts[ReportInx].Result[PAU_WLTE21_M_INX].VswrFail = FAIL;
		}
		if ((AmpUseFlagReturnFunc(PAU_LTE08_M_INX) == _USE) &&
			(WORD(g_CurrSimStatsSts->FwdAmpVSWRFail_Lte08_M.Data.AvgVal[0], 	g_CurrSimStatsSts->FwdAmpVSWRFail_Lte08_M.Data.AvgVal[1]) 	> SimVswrThreshold))
		{
			SimResult[PAU_LTE08_M_INX] = FAIL;
			g_SimReportSts[ReportInx].Result[PAU_LTE08_M_INX].VswrFail = FAIL;
		}
		if ((AmpUseFlagReturnFunc(PAU_LTE18_M_INX) == _USE) &&
			(WORD(g_CurrSimStatsSts->FwdAmpVSWRFail_Lte18_M.Data.AvgVal[0], 	g_CurrSimStatsSts->FwdAmpVSWRFail_Lte18_M.Data.AvgVal[1]) 	> SimVswrThreshold)) 
		{
			SimResult[PAU_LTE18_M_INX] = FAIL;
			g_SimReportSts[ReportInx].Result[PAU_LTE18_M_INX].VswrFail = FAIL;
		}
		if ((AmpUseFlagReturnFunc(PAU_LTE26_M_INX) == _USE) &&
			(WORD(g_CurrSimStatsSts->FwdAmpVSWRFail_Lte26_M.Data.AvgVal[0], 	g_CurrSimStatsSts->FwdAmpVSWRFail_Lte26_M.Data.AvgVal[1]) 	> SimVswrThreshold)) 
		{
			SimResult[PAU_LTE26_M_INX] = FAIL;		
			g_SimReportSts[ReportInx].Result[PAU_LTE26_M_INX].VswrFail = FAIL;
		}
	}
	else	//Mask
	{
		g_SimReportSts[ReportInx].Result[PAU_WLTE21_M_INX].VswrFail = SUCCESS;
		g_SimReportSts[ReportInx].Result[PAU_LTE08_M_INX].VswrFail  = SUCCESS;
		g_SimReportSts[ReportInx].Result[PAU_LTE18_M_INX].VswrFail  = SUCCESS;
		g_SimReportSts[ReportInx].Result[PAU_LTE26_M_INX].VswrFail  = SUCCESS;
	}

	//AC Voltage 0.1 Step
	//정격출력   0.1 Step
	
	//if ( ((AcInVolt > SIM_AC_HIGH_LMT) || (AcInVolt < SIM_AC_LOW_LMT)) )//||		
	if ( (AcInVolt < SimAcThreshold) ||
	     ((GetiRoRcuType() == __MiBOS_IRO_MIMO) && (RealPwr  > SimPwrThreshold_Mimo)) ||
	     ((GetiRoRcuType() == __MiBOS_IRO_SISO) && (RealPwr  > SimPwrThreshold_Siso)) )
		 //((RealPwr  > SIM_AC_HIGH_LMT) || (RealPwr  < SIM_AC_LOW_LMT)) )		//임시 막음
	{
		//Ret = FALSE;
		for ( AmpInx = PAU_WLTE21_S_INX; AmpInx <= PAU_LTE26_S_INX; AmpInx++)
		{
			if (AmpUseFlagReturnFunc(AmpInx) == _USE)
			{
				SimResult[AmpInx] = FAIL;

				if (AcInVolt < SimAcThreshold) g_SimReportSts[ReportInx].Result[AmpInx].AcFail = FAIL;
				if ( ((GetiRoRcuType() == __MiBOS_IRO_MIMO) && (RealPwr  > SimPwrThreshold_Mimo)) ||
				     ((GetiRoRcuType() == __MiBOS_IRO_SISO) && (RealPwr  > SimPwrThreshold_Siso)) )
				{
					g_SimReportSts[ReportInx].Result[AmpInx].PwrFail = FAIL;
				}
							
			}
		}

		if (GetiRoRcuType() == __MiBOS_IRO_MIMO) 
		{
			for ( AmpInx = PAU_WLTE21_M_INX; AmpInx < PAU_MAX; AmpInx++)
			{
				if (AmpUseFlagReturnFunc(AmpInx) == _USE)
				{
					SimResult[AmpInx] = FAIL;

					if (AcInVolt < SimAcThreshold) g_SimReportSts[ReportInx].Result[AmpInx].AcFail = FAIL;
					if ( ((GetiRoRcuType() == __MiBOS_IRO_MIMO) && (RealPwr  > SimPwrThreshold_Mimo)) ||
					     ((GetiRoRcuType() == __MiBOS_IRO_SISO) && (RealPwr  > SimPwrThreshold_Siso)) )
					{
						g_SimReportSts[ReportInx].Result[AmpInx].PwrFail = FAIL;
					}

				}			
			}				
		}
		else	//Mask
		{
			for ( AmpInx = PAU_WLTE21_M_INX; AmpInx < PAU_MAX; AmpInx++)
			{
				if (AmpUseFlagReturnFunc(AmpInx) == _USE)
				{
					//SimResult[AmpInx] = FAIL;
					g_SimReportSts[ReportInx].Result[AmpInx].AcFail  = SUCCESS;
					g_SimReportSts[ReportInx].Result[AmpInx].PwrFail = SUCCESS;
				}			
			}				
		}

	}

	for ( AmpInx = PAU_WLTE21_S_INX; AmpInx <= PAU_LTE26_S_INX; AmpInx++)
	{
		if ((AmpUseFlagReturnFunc(AmpInx) == _USE) && (SimResult[AmpInx] == SUCCESS)) Ret = TRUE;
	}

	if (GetiRoRcuType() == __MiBOS_IRO_MIMO) 
	{
		for ( AmpInx = PAU_WLTE21_M_INX; AmpInx < PAU_MAX; AmpInx++)
		{
			if ((AmpUseFlagReturnFunc(AmpInx) == _USE) && (SimResult[AmpInx] == SUCCESS)) Ret = TRUE;
		}				
	}


	//Report Data Update
	ReportInx = SimAttn / 2;
	ReportInx %= SIM_MAX;
	ReportInx = SIM_MAX - ReportInx - 1;

	
	if (ReportInx < SIM_MAX)
	{
		//Fwd Att
		g_SimReportSts[ReportInx].AmpFwdOutAtt = SimAttn;//(SIM_ATTN_MAX - SimAttn);	
	
		for( i = 0; i < 2;i++)
		{
			//Fwd Out Pwr
			g_SimReportSts[ReportInx].AmpFwdOutPwr[PAU_WLTE21_S_INX][i] 	= g_CurrSimStatsSts->FwdPwr_WLte21_S.Data.AvgVal[i];
			g_SimReportSts[ReportInx].AmpFwdOutPwr[PAU_2G_LTE08_S_INX][i] 	= g_CurrSimStatsSts->FwdPwr_2G_Lte08_S.Data.AvgVal[i];
			g_SimReportSts[ReportInx].AmpFwdOutPwr[PAU_LTE18_S_INX][i] 		= g_CurrSimStatsSts->FwdPwr_Lte18_S.Data.AvgVal[i];
			g_SimReportSts[ReportInx].AmpFwdOutPwr[PAU_LTE26_S_INX][i] 		= g_CurrSimStatsSts->FwdPwr_Lte26_20M_10M_S.Data.AvgVal[i];
			
			if (GetiRoRcuType() == __MiBOS_IRO_MIMO) 
			{
				g_SimReportSts[ReportInx].AmpFwdOutPwr[PAU_WLTE21_M_INX][i] = g_CurrSimStatsSts->FwdPwr_WLte21_M.Data.AvgVal[i];
				g_SimReportSts[ReportInx].AmpFwdOutPwr[PAU_LTE08_M_INX][i] 	= g_CurrSimStatsSts->FwdPwr_Lte08_M.Data.AvgVal[i];
				g_SimReportSts[ReportInx].AmpFwdOutPwr[PAU_LTE18_M_INX][i] 	= g_CurrSimStatsSts->FwdPwr_Lte18_M.Data.AvgVal[i];
				g_SimReportSts[ReportInx].AmpFwdOutPwr[PAU_LTE26_M_INX][i] 	= g_CurrSimStatsSts->FwdPwr_Lte26_20M_10M_M.Data.AvgVal[i];
			}
			else //clear
			{
				g_SimReportSts[ReportInx].AmpFwdOutPwr[PAU_WLTE21_M_INX][i] = 0x00;
				g_SimReportSts[ReportInx].AmpFwdOutPwr[PAU_LTE08_M_INX][i] = 0x00;
				g_SimReportSts[ReportInx].AmpFwdOutPwr[PAU_LTE18_M_INX][i] = 0x00;
				g_SimReportSts[ReportInx].AmpFwdOutPwr[PAU_LTE26_M_INX][i] = 0x00;
			}

			//VSWR
			g_SimReportSts[ReportInx].AmpVswr[PAU_WLTE21_S_INX][i] 		= g_CurrSimStatsSts->FwdAmpVSWRFail_WLte21_S.Data.AvgVal[i];
			g_SimReportSts[ReportInx].AmpVswr[PAU_2G_LTE08_S_INX][i] 	= g_CurrSimStatsSts->FwdAmpVSWRFail_2G_Lte08_S.Data.AvgVal[i];
			g_SimReportSts[ReportInx].AmpVswr[PAU_LTE18_S_INX][i] 		= g_CurrSimStatsSts->FwdAmpVSWRFail_Lte18_S.Data.AvgVal[i];
			g_SimReportSts[ReportInx].AmpVswr[PAU_LTE26_S_INX][i] 		= g_CurrSimStatsSts->FwdAmpVSWRFail_Lte26_S.Data.AvgVal[i];
			
			if (GetiRoRcuType() == __MiBOS_IRO_MIMO) 
			{
				g_SimReportSts[ReportInx].AmpVswr[PAU_WLTE21_M_INX][i]  = g_CurrSimStatsSts->FwdAmpVSWRFail_WLte21_M.Data.AvgVal[i];
				g_SimReportSts[ReportInx].AmpVswr[PAU_LTE08_M_INX][i] 	= g_CurrSimStatsSts->FwdAmpVSWRFail_Lte08_M.Data.AvgVal[i];
				g_SimReportSts[ReportInx].AmpVswr[PAU_LTE18_M_INX][i] 	= g_CurrSimStatsSts->FwdAmpVSWRFail_Lte18_M.Data.AvgVal[i];
				g_SimReportSts[ReportInx].AmpVswr[PAU_LTE26_M_INX][i] 	= g_CurrSimStatsSts->FwdAmpVSWRFail_Lte26_M.Data.AvgVal[i];
			}
			else //clear
			{
				g_SimReportSts[ReportInx].AmpVswr[PAU_WLTE21_M_INX][i] = 0x00;
				g_SimReportSts[ReportInx].AmpVswr[PAU_LTE08_M_INX][i] = 0x00;
				g_SimReportSts[ReportInx].AmpVswr[PAU_LTE18_M_INX][i] = 0x00;
				g_SimReportSts[ReportInx].AmpVswr[PAU_LTE26_M_INX][i] = 0x00;
			}

			// AC Voltage
			g_SimReportSts[ReportInx].AcInVolt[i] 			= g_CurrSimStatsSts->AcInVolt.Data.AvgVal[i];

			// DC 50.2V Voltage
			g_SimReportSts[ReportInx].DcOutVolt._50_2V[i] 	= g_CurrSimStatsSts->DcOutVolt_50_2V.Data.AvgVal[i];
			// DC 5.8V Voltage
			g_SimReportSts[ReportInx].DcOutVolt._5_8V[i] 	= g_CurrSimStatsSts->DcOutVolt_5_8V.Data.AvgVal[i];
			// DC 24V Voltage
			g_SimReportSts[ReportInx].DcOutVolt._24V[i] 	= g_CurrSimStatsSts->DcOutVolt_24V.Data.AvgVal[i];

			// DC 50V Load Current
			g_SimReportSts[ReportInx].LoadCurrent50V[i] 	= g_CurrSimStatsSts->LoadCurrent.Data.AvgVal[i];

			// Real Power Wh
			g_SimReportSts[ReportInx].RealPwr[i] 			= g_CurrSimStatsSts->RealPwr.Data.AvgVal[i];
			
		}
	}


	if (DebugCheckFunc(DEBUG_3TH_SIM, DEBUG_2ND_TX_ENABLE)) 
		fw_dbgf( D_COM_CK, VT_BLUE "Vswr[%d,%d,%d,%d,%d,%d,%d,%d], AcInVolt[%d], RealPwr[%d], Result[%d,%d,%d,%d,%d,%d,%d,%d] Ret[%d]\n" VT_END, 
					WORD(g_CurrSimStatsSts->FwdAmpVSWRFail_WLte21_S.Data.AvgVal[0], 	g_CurrSimStatsSts->FwdAmpVSWRFail_WLte21_S.Data.AvgVal[1]),
					WORD(g_CurrSimStatsSts->FwdAmpVSWRFail_2G_Lte08_S.Data.AvgVal[0], 	g_CurrSimStatsSts->FwdAmpVSWRFail_2G_Lte08_S.Data.AvgVal[1]),
					WORD(g_CurrSimStatsSts->FwdAmpVSWRFail_Lte18_S.Data.AvgVal[0], 		g_CurrSimStatsSts->FwdAmpVSWRFail_Lte18_S.Data.AvgVal[1]),
					WORD(g_CurrSimStatsSts->FwdAmpVSWRFail_Lte26_S.Data.AvgVal[0], 		g_CurrSimStatsSts->FwdAmpVSWRFail_Lte26_S.Data.AvgVal[1]),
					WORD(g_CurrSimStatsSts->FwdAmpVSWRFail_WLte21_M.Data.AvgVal[0], 	g_CurrSimStatsSts->FwdAmpVSWRFail_WLte21_M.Data.AvgVal[1]),
					WORD(g_CurrSimStatsSts->FwdAmpVSWRFail_Lte08_M.Data.AvgVal[0], 		g_CurrSimStatsSts->FwdAmpVSWRFail_Lte08_M.Data.AvgVal[1]),
					WORD(g_CurrSimStatsSts->FwdAmpVSWRFail_Lte18_M.Data.AvgVal[0], 		g_CurrSimStatsSts->FwdAmpVSWRFail_Lte18_M.Data.AvgVal[1]),
					WORD(g_CurrSimStatsSts->FwdAmpVSWRFail_Lte26_M.Data.AvgVal[0], 		g_CurrSimStatsSts->FwdAmpVSWRFail_Lte26_M.Data.AvgVal[1]), AcInVolt, RealPwr,
					SimResult[PAU_WLTE21_S_INX],
					SimResult[PAU_2G_LTE08_S_INX],
					SimResult[PAU_LTE18_S_INX],
					SimResult[PAU_LTE26_S_INX],
					SimResult[PAU_WLTE21_M_INX],
					SimResult[PAU_LTE08_M_INX],
					SimResult[PAU_LTE18_M_INX],
					SimResult[PAU_LTE26_M_INX], Ret);
	return Ret;
}
#endif /* NEVER */

#if 0	//Test

INT8U Sim_EnvValue_chk(INT8U *SimResult, INT8U SimAttn)
{
	INT8U i = 0;
	INT8U ReportInx = 0;
	INT8U AmpInx = 0;
	INT8U Ret = FALSE;
	INT16U AcInVolt = WORD(g_IRoSts->AcInVolt[0], g_IRoSts->AcInVolt[1]);
	INT16U RealPwr  = WORD(g_IRoSts->RealPwr[0], g_IRoSts->RealPwr[1]);

	//Report Data Update
	ReportInx = SimAttn / 2;
	ReportInx %= SIM_MAX;
	ReportInx = SIM_MAX - ReportInx - 1;

	//Return Loss	0.01 Step
	if ((AmpUseFlagReturnFunc(PAU_WLTE21_S_INX) == _USE) &&
		(WORD(g_IRoSts->FwdAmpVSWRFail_WLte21_S[0], 	g_IRoSts->FwdAmpVSWRFail_WLte21_S[1]) 	> SIM_VSWR_LMT_WLTE21))
	{
		SimResult[PAU_WLTE21_S_INX] = FAIL;
		g_SimReportSts[ReportInx].Result[PAU_WLTE21_S_INX].VswrFail = FAIL;
	}
	if ((AmpUseFlagReturnFunc(PAU_2G_LTE08_S_INX) == _USE) &&
		(WORD(g_IRoSts->FwdAmpVSWRFail_2G_Lte08_S[0], 	g_IRoSts->FwdAmpVSWRFail_2G_Lte08_S[1]) > SIM_VSWR_LMT_2G_LTE08))
	{
		SimResult[PAU_2G_LTE08_S_INX] = FAIL;
		g_SimReportSts[ReportInx].Result[PAU_2G_LTE08_S_INX].VswrFail = FAIL;
	}
	if ((AmpUseFlagReturnFunc(PAU_LTE18_S_INX) == _USE) &&
		(WORD(g_IRoSts->FwdAmpVSWRFail_Lte18_S[0], 		g_IRoSts->FwdAmpVSWRFail_Lte18_S[1]) 	> SIM_VSWR_LMT_LTE18))
	{
		SimResult[PAU_LTE18_S_INX] = FAIL;
		g_SimReportSts[ReportInx].Result[PAU_LTE18_S_INX].VswrFail = FAIL;
	}
	if ((AmpUseFlagReturnFunc(PAU_LTE26_S_INX) == _USE) &&
		(WORD(g_IRoSts->FwdAmpVSWRFail_Lte26_S[0], 		g_IRoSts->FwdAmpVSWRFail_Lte26_S[1]) 	> SIM_VSWR_LMT_LTE26))
	{
		SimResult[PAU_LTE26_S_INX] = FAIL;
		g_SimReportSts[ReportInx].Result[PAU_LTE26_S_INX].VswrFail = FAIL;
	}

	if (GetiRoRcuType() == __MiBOS_IRO_MIMO) 
	{
		if ((AmpUseFlagReturnFunc(PAU_WLTE21_M_INX) == _USE) &&
			(WORD(g_IRoSts->FwdAmpVSWRFail_WLte21_M[0], 	g_IRoSts->FwdAmpVSWRFail_WLte21_M[1]) 	> SIM_VSWR_LMT_WLTE21)) 
		{
			SimResult[PAU_WLTE21_M_INX] = FAIL;
			g_SimReportSts[ReportInx].Result[PAU_WLTE21_M_INX].VswrFail = FAIL;
		}
		if ((AmpUseFlagReturnFunc(PAU_LTE08_M_INX) == _USE) &&
			(WORD(g_IRoSts->FwdAmpVSWRFail_Lte08_M[0], 		g_IRoSts->FwdAmpVSWRFail_Lte08_M[1]) 	> SIM_VSWR_LMT_2G_LTE08))
		{
			SimResult[PAU_LTE08_M_INX] = FAIL;
			g_SimReportSts[ReportInx].Result[PAU_LTE08_M_INX].VswrFail = FAIL;
		}
		if ((AmpUseFlagReturnFunc(PAU_LTE18_M_INX) == _USE) &&
			(WORD(g_IRoSts->FwdAmpVSWRFail_Lte18_M[0], 		g_IRoSts->FwdAmpVSWRFail_Lte18_M[1]) 	> SIM_VSWR_LMT_LTE18)) 
		{
			SimResult[PAU_LTE18_M_INX] = FAIL;
			g_SimReportSts[ReportInx].Result[PAU_LTE18_M_INX].VswrFail = FAIL;
		}
		if ((AmpUseFlagReturnFunc(PAU_LTE26_M_INX) == _USE) &&
			(WORD(g_IRoSts->FwdAmpVSWRFail_Lte26_M[0], 		g_IRoSts->FwdAmpVSWRFail_Lte26_M[1]) 	> SIM_VSWR_LMT_LTE26)) 
		{
			SimResult[PAU_LTE26_M_INX] = FAIL;		
			g_SimReportSts[ReportInx].Result[PAU_LTE26_M_INX].VswrFail = FAIL;
		}
	}
	else	//Mask
	{
		g_SimReportSts[ReportInx].Result[PAU_WLTE21_M_INX].VswrFail = SUCCESS;
		g_SimReportSts[ReportInx].Result[PAU_LTE08_M_INX].VswrFail  = SUCCESS;
		g_SimReportSts[ReportInx].Result[PAU_LTE18_M_INX].VswrFail  = SUCCESS;
		g_SimReportSts[ReportInx].Result[PAU_LTE26_M_INX].VswrFail  = SUCCESS;
	}

	//AC Voltage 0.1 Step
	//정격출력   0.1 Step
	
	if ( (AcInVolt < SIM_AC_LOW_LMT) ||
	     ((GetiRoRcuType() == __MiBOS_IRO_MIMO) && (RealPwr  > SIM_REAL_PWR_HIGH_LMT_MIMO)) ||
	     ((GetiRoRcuType() == __MiBOS_IRO_SISO) && (RealPwr  > SIM_REAL_PWR_HIGH_LMT_SISO)) )
	{
		//Ret = FALSE;
		for ( AmpInx = PAU_WLTE21_S_INX; AmpInx <= PAU_LTE26_S_INX; AmpInx++)
		{
			if (AmpUseFlagReturnFunc(AmpInx) == _USE)
			{
				SimResult[AmpInx] = FAIL;
				g_SimReportSts[ReportInx].Result[AmpInx].PwrFail = FAIL;
			}
		}

		if (GetiRoRcuType() == __MiBOS_IRO_MIMO) 
		{
			for ( AmpInx = PAU_WLTE21_M_INX; AmpInx < PAU_MAX; AmpInx++)
			{
				if (AmpUseFlagReturnFunc(AmpInx) == _USE)
				{
					SimResult[AmpInx] = FAIL;
					g_SimReportSts[ReportInx].Result[AmpInx].PwrFail = FAIL;
				}			
			}				
		}
		else	//Mask
		{
			for ( AmpInx = PAU_WLTE21_M_INX; AmpInx < PAU_MAX; AmpInx++)
			{
				if (AmpUseFlagReturnFunc(AmpInx) == _USE)
				{
					//SimResult[AmpInx] = FAIL;
					g_SimReportSts[ReportInx].Result[AmpInx].VswrFail = SUCCESS;
				}			
			}				
		}

	}

	for ( AmpInx = PAU_WLTE21_S_INX; AmpInx <= PAU_LTE26_S_INX; AmpInx++)
	{
		if ((AmpUseFlagReturnFunc(AmpInx) == _USE) && (SimResult[AmpInx] == SUCCESS)) Ret = TRUE;
	}

	if (GetiRoRcuType() == __MiBOS_IRO_MIMO) 
	{
		for ( AmpInx = PAU_WLTE21_M_INX; AmpInx < PAU_MAX; AmpInx++)
		{
			if ((AmpUseFlagReturnFunc(AmpInx) == _USE) && (SimResult[AmpInx] == SUCCESS)) Ret = TRUE;
		}				
	}


	//Report Data Update
	ReportInx = SimAttn / 2;
	ReportInx %= SIM_MAX;
	ReportInx = SIM_MAX - ReportInx - 1;

	
	if (ReportInx < SIM_MAX)
	{
		//Fwd Att
		g_SimReportSts[ReportInx].AmpFwdOutAtt = SimAttn;//(SIM_ATTN_MAX - SimAttn);	
	
		for( i = 0; i < 2;i++)
		{
			//Fwd Out Pwr
			g_SimReportSts[ReportInx].AmpFwdOutPwr[PAU_WLTE21_S_INX][i] 	= g_IRoSts->FwdPwr_WLte21_S[i];
			g_SimReportSts[ReportInx].AmpFwdOutPwr[PAU_2G_LTE08_S_INX][i] 	= g_IRoSts->FwdPwr_2G_Lte08_S[i];
			g_SimReportSts[ReportInx].AmpFwdOutPwr[PAU_LTE18_S_INX][i] 		= g_IRoSts->FwdPwr_Lte18_S[i];
			g_SimReportSts[ReportInx].AmpFwdOutPwr[PAU_LTE26_S_INX][i] 		= g_IRoSts->FwdPwr_Lte26_20M_10M_S[i];
			
			if (GetiRoRcuType() == __MiBOS_IRO_MIMO) 
			{
				g_SimReportSts[ReportInx].AmpFwdOutPwr[PAU_WLTE21_M_INX][i] = g_IRoSts->FwdPwr_WLte21_M[i];
				g_SimReportSts[ReportInx].AmpFwdOutPwr[PAU_LTE08_M_INX][i] 	= g_IRoSts->FwdPwr_Lte08_M[i];
				g_SimReportSts[ReportInx].AmpFwdOutPwr[PAU_LTE18_M_INX][i] 	= g_IRoSts->FwdPwr_Lte18_M[i];
				g_SimReportSts[ReportInx].AmpFwdOutPwr[PAU_LTE26_M_INX][i] 	= g_IRoSts->FwdPwr_Lte26_20M_10M_M[i];
			}
			else //clear
			{
				g_SimReportSts[ReportInx].AmpFwdOutPwr[PAU_WLTE21_M_INX][i] = 0x00;
				g_SimReportSts[ReportInx].AmpFwdOutPwr[PAU_LTE08_M_INX][i] = 0x00;
				g_SimReportSts[ReportInx].AmpFwdOutPwr[PAU_LTE18_M_INX][i] = 0x00;
				g_SimReportSts[ReportInx].AmpFwdOutPwr[PAU_LTE26_M_INX][i] = 0x00;
			}

			//VSWR
			g_SimReportSts[ReportInx].AmpVswr[PAU_WLTE21_S_INX][i] 		= g_IRoSts->FwdAmpVSWRFail_WLte21_S[i];
			g_SimReportSts[ReportInx].AmpVswr[PAU_2G_LTE08_S_INX][i] 	= g_IRoSts->FwdAmpVSWRFail_2G_Lte08_S[i];
			g_SimReportSts[ReportInx].AmpVswr[PAU_LTE18_S_INX][i] 		= g_IRoSts->FwdAmpVSWRFail_Lte18_S[i];
			g_SimReportSts[ReportInx].AmpVswr[PAU_LTE26_S_INX][i] 		= g_IRoSts->FwdAmpVSWRFail_Lte26_S[i];
			
			if (GetiRoRcuType() == __MiBOS_IRO_MIMO) 
			{
				g_SimReportSts[ReportInx].AmpVswr[PAU_WLTE21_M_INX][i]  = g_IRoSts->FwdAmpVSWRFail_WLte21_M[i];
				g_SimReportSts[ReportInx].AmpVswr[PAU_LTE08_M_INX][i] 	= g_IRoSts->FwdAmpVSWRFail_Lte08_M[i];
				g_SimReportSts[ReportInx].AmpVswr[PAU_LTE18_M_INX][i] 	= g_IRoSts->FwdAmpVSWRFail_Lte18_M[i];
				g_SimReportSts[ReportInx].AmpVswr[PAU_LTE26_M_INX][i] 	= g_IRoSts->FwdAmpVSWRFail_Lte26_M[i];
			}
			else //clear
			{
				g_SimReportSts[ReportInx].AmpVswr[PAU_WLTE21_M_INX][i] = 0x00;
				g_SimReportSts[ReportInx].AmpVswr[PAU_LTE08_M_INX][i] = 0x00;
				g_SimReportSts[ReportInx].AmpVswr[PAU_LTE18_M_INX][i] = 0x00;
				g_SimReportSts[ReportInx].AmpVswr[PAU_LTE26_M_INX][i] = 0x00;
			}

			// AC Voltage
			g_SimReportSts[ReportInx].AcInVolt[i] 		= g_IRoSts->AcInVolt[i];

			// DC 50.2V Voltage
			g_SimReportSts[ReportInx].DcOutVolt._50_2V[i] 	= g_IRoSts->DcOutVolt._50_2V[i];
			// DC 5.8V Voltage
			g_SimReportSts[ReportInx].DcOutVolt._5_8V[i] 	= g_IRoSts->DcOutVolt._5_8V[i];
			// DC 24V Voltage
			g_SimReportSts[ReportInx].DcOutVolt._24V[i] 	= g_IRoSts->DcOutVolt._24V[i];

			// DC 50V Load Current
			g_SimReportSts[ReportInx].LoadCurrent50V[i] = g_IRoSts->LoadCurrent._50_2V[i];

			// Real Power Wh
			g_SimReportSts[ReportInx].RealPwr[i] 		= g_IRoSts->RealPwr[i];
			
		}
	}


	if (DebugCheckFunc(DEBUG_3TH_SIM, DEBUG_2ND_TX_ENABLE)) 
		fw_dbgf( D_COM_CK, VT_BLUE "Vswr[%d,%d,%d,%d,%d,%d,%d,%d], AcInVolt[%d], RealPwr[%d], Result[%d,%d,%d,%d,%d,%d,%d,%d] Ret[%d]\n" VT_END, 
					WORD(g_IRoSts->FwdAmpVSWRFail_WLte21_S[0], 		g_IRoSts->FwdAmpVSWRFail_WLte21_S[1]),
					WORD(g_IRoSts->FwdAmpVSWRFail_2G_Lte08_S[0], 	g_IRoSts->FwdAmpVSWRFail_2G_Lte08_S[1]),
					WORD(g_IRoSts->FwdAmpVSWRFail_Lte18_S[0], 		g_IRoSts->FwdAmpVSWRFail_Lte18_S[1]),
					WORD(g_IRoSts->FwdAmpVSWRFail_Lte26_S[0], 		g_IRoSts->FwdAmpVSWRFail_Lte26_S[1]),
					WORD(g_IRoSts->FwdAmpVSWRFail_WLte21_M[0], 		g_IRoSts->FwdAmpVSWRFail_WLte21_M[1]),
					WORD(g_IRoSts->FwdAmpVSWRFail_Lte08_M[0], 		g_IRoSts->FwdAmpVSWRFail_Lte08_M[1]),
					WORD(g_IRoSts->FwdAmpVSWRFail_Lte18_M[0], 		g_IRoSts->FwdAmpVSWRFail_Lte18_M[1]),
					WORD(g_IRoSts->FwdAmpVSWRFail_Lte26_M[0], 		g_IRoSts->FwdAmpVSWRFail_Lte26_M[1]), AcInVolt, RealPwr,
					SimResult[PAU_WLTE21_S_INX],
					SimResult[PAU_2G_LTE08_S_INX],
					SimResult[PAU_LTE18_S_INX],
					SimResult[PAU_LTE26_S_INX],
					SimResult[PAU_WLTE21_M_INX],
					SimResult[PAU_LTE08_M_INX],
					SimResult[PAU_LTE18_M_INX],
					SimResult[PAU_LTE26_M_INX], Ret);
	return Ret;
}
#endif /* NEVER */

INT8U Sim_All_Path_Result_Chk(void)
{
	INT8U ResultChkOk = TRUE;
	INT8U AmpInx = 0;
	for ( AmpInx = PAU_WLTE21_S_INX; AmpInx <= PAU_LTE26_S_INX; AmpInx++)
	{
		if (AmpUseFlagReturnFunc(AmpInx) == _USE)
		{
			if (g_SysSts->SimResult[AmpInx] != SUCCESS) ResultChkOk = FALSE;
		}
	}

	if (GetiRoRcuType() == __MiBOS_IRO_MIMO) 
	{
		for ( AmpInx = PAU_WLTE21_M_INX; AmpInx < PAU_MAX; AmpInx++)
		{
			if (AmpUseFlagReturnFunc(AmpInx) == _USE)
			{
				if (g_SysSts->SimResult[AmpInx] != SUCCESS) ResultChkOk = FALSE;
			}
		}				
	}

	if (DebugCheckFunc(DEBUG_3TH_SIM, DEBUG_2ND_TX_ENABLE)) 
		fw_dbgf( D_COM_CK, VT_BLUE "Result[%d,%d,%d,%d,%d,%d,%d,%d] ResultChkOk[%d]\n" VT_END, 
					g_SysSts->SimResult[PAU_WLTE21_S_INX],
					g_SysSts->SimResult[PAU_2G_LTE08_S_INX],
					g_SysSts->SimResult[PAU_LTE18_S_INX],
					g_SysSts->SimResult[PAU_LTE26_S_INX],
					g_SysSts->SimResult[PAU_WLTE21_M_INX],
					g_SysSts->SimResult[PAU_LTE08_M_INX],
					g_SysSts->SimResult[PAU_LTE18_M_INX],
					g_SysSts->SimResult[PAU_LTE26_M_INX], ResultChkOk);

	return ResultChkOk;
}

void Sim_Check_Func(INT8U *Step)
{
	//g_SysSts->SimResult == FAIL -> Skip

	INT8U KeySts = IO_HIGH;
	INT8U AmpInx = 0;
	INT8U AttnVal[PAU_MAX] = {0,};
	INT8U AmpOnOff[PAU_MAX] = {OFF,};
	INT8U AmpUserCtrl[PAU_MAX] = {OFF,};
	INT8U BtsUse = _UNUSE;
	INT8U i = 0;
	INT8U SimStrInx = 0;
	INT8U UnUseVal = _UNUSE;
	INT16U DelayVal[PAU_MAX] = {0,};

	AttnVal[PAU_WLTE21_S_INX]		= g_IRoSts->FwdOutAttn_WLte21_S;
	AmpOnOff[PAU_WLTE21_S_INX] 		= g_IRoSts->IRoAlm.FwdAmpOnOff_WLte21_S;
	AmpUserCtrl[PAU_WLTE21_S_INX] 	= g_IRoSts->FwdAmpOnOff_WLte21_S;
	
	AttnVal[PAU_2G_LTE08_S_INX]		= g_IRoSts->FwdOutAttn_2G_Lte08_S;
	AmpOnOff[PAU_2G_LTE08_S_INX] 	= g_IRoSts->IRoAlm.FwdAmpOnOff_2G_Lte08_S;
	AmpUserCtrl[PAU_2G_LTE08_S_INX] = g_IRoSts->FwdAmpOnOff_2G_Lte08_S;
	
	AttnVal[PAU_LTE18_S_INX]		= g_IRoSts->FwdOutAttn_Lte18_S;
	AmpOnOff[PAU_LTE18_S_INX] 		= g_IRoSts->IRoAlm.FwdAmpOnOff_Lte18_S;
	AmpUserCtrl[PAU_LTE18_S_INX] 	= g_IRoSts->FwdAmpOnOff_Lte18_S;
	
	AttnVal[PAU_LTE26_S_INX]		= g_IRoSts->FwdOutAttn_Lte26_20M_10M_S;
	AmpOnOff[PAU_LTE26_S_INX] 		= g_IRoSts->IRoAlm.FwdAmpOnOff_Lte26_S;
	AmpUserCtrl[PAU_LTE26_S_INX] 	= g_IRoSts->FwdAmpOnOff_Lte26_S;

	AttnVal[PAU_WLTE21_M_INX]		= g_IRoSts->FwdOutAttn_WLte21_M;
	AmpOnOff[PAU_WLTE21_M_INX] 		= g_IRoSts->IRoAlm.FwdAmpOnOff_WLte21_M;
	AmpUserCtrl[PAU_WLTE21_M_INX] 	= g_IRoSts->FwdAmpOnOff_WLte21_M;
	
	AttnVal[PAU_LTE08_M_INX]		= g_IRoSts->FwdOutAttn_Lte08_M;
	AmpOnOff[PAU_LTE08_M_INX] 		= g_IRoSts->IRoAlm.FwdAmpOnOff_Lte08_M;
	AmpUserCtrl[PAU_LTE08_M_INX] 	= g_IRoSts->FwdAmpOnOff_Lte08_M;
	
	AttnVal[PAU_LTE18_M_INX]		= g_IRoSts->FwdOutAttn_Lte18_M;
	AmpOnOff[PAU_LTE18_M_INX] 		= g_IRoSts->IRoAlm.FwdAmpOnOff_Lte18_M;
	AmpUserCtrl[PAU_LTE18_M_INX] 	= g_IRoSts->FwdAmpOnOff_Lte18_M;
	
	AttnVal[PAU_LTE26_M_INX]		= g_IRoSts->FwdOutAttn_Lte26_20M_10M_M;
	AmpOnOff[PAU_LTE26_M_INX] 		= g_IRoSts->IRoAlm.FwdAmpOnOff_Lte26_M;
	AmpUserCtrl[PAU_LTE26_M_INX] 	= g_IRoSts->FwdAmpOnOff_Lte26_M;

	if(!TimeOverCheck(TimerSimCheck)) return;

	if ((*Step == SIM_ENV_MEASURE_ING) || (*Step == SIM_ENV_MEASURE_ATT_1DB_DEC_CHK)) TimerRegist(TimerSimCheck, Time100mSec*5);
	else 							  												  TimerRegist(TimerSimCheck, Time1Sec);
	

	if (DebugCheckFunc(DEBUG_3TH_SIM, DEBUG_2ND_TX_ENABLE)) 
	{
		fw_dbgf( D_COM_CK, VT_GREEN "State[%s], ValidBroadcastTimeRecvFlag[%d], SimResult[%d,%d,%d,%d,%d,%d,%d,%d] SimStart[%d] Step[%s]\n" VT_END, Sim_Stat_Inx_str(g_IRoSts->SimState),
					g_SysSts->BroadSts.ValidBroadcastTimeRecvFlag,
					g_SysSts->SimResult[PAU_WLTE21_S_INX],
					g_SysSts->SimResult[PAU_2G_LTE08_S_INX],
					g_SysSts->SimResult[PAU_LTE18_S_INX],
					g_SysSts->SimResult[PAU_LTE26_S_INX],
					g_SysSts->SimResult[PAU_WLTE21_M_INX],
					g_SysSts->SimResult[PAU_LTE08_M_INX],
					g_SysSts->SimResult[PAU_LTE18_M_INX],
					g_SysSts->SimResult[PAU_LTE26_M_INX],
					 g_IRoSts->SimStart,
					Sim_Inx_str(*Step));					
	}	


	//2016-11-18	if (g_SysSts->BroadSts.ValidBroadcastTimeRecvFlag == FALSE)	return; 		// Broadcast Recv
	
#ifdef NEVER	
	if (g_SysSts->BroadSts.ValidBroadcastTimeRecvFlag == FALSE)
	{
		if (*Step == SIM_INIT)
		{
			g_IRoSts->SimState = SIM_STAT_IDLE_ERROR;
			*Step = SIM_INIT_ERROR;

			SimDebug((char *)&g_IRoSts->SimDebugMsg[0], "Sim 비정상");
		}
		
		if (DebugCheckFunc(DEBUG_3TH_SIM, DEBUG_2ND_TX_ENABLE)) 
			fw_dbgf( D_COM_CK, VT_RED "ValidBroadcastTimeRecvFlag[%d] Step[%s] State[%s] return\n" VT_END, Sim_Inx_str(*Step), Sim_Stat_Inx_str(g_IRoSts->SimState));	


		return; 		// Broadcast Recv
	}


	//OPT Status Check
	//Amp Link Fail Check
	//UpNode Broadcast Meg Recv Check??

	if (g_SysSts->BroadSts.ValidBroadcastTimeRecvFlag == FALSE)
	{
		if (*Step == SIM_INIT)
		{
			g_IRoSts->SimState = SIM_STAT_IDLE_ERROR;
			*Step = SIM_INIT_ERROR;

			SimDebug((char *)&g_IRoSts->SimDebugMsg[0], "Sim 비정상");
		}
		
		if (DebugCheckFunc(DEBUG_3TH_SIM, DEBUG_2ND_TX_ENABLE)) 
			fw_dbgf( D_COM_CK, VT_RED "ValidBroadcastTimeRecvFlag[%d] Step[%s] State[%s] return\n" VT_END, Sim_Inx_str(*Step), Sim_Stat_Inx_str(g_IRoSts->SimState));	

	}
#endif /* NEVER */
	

	if ((*Step != SIM_INIT) && (*Step != SIM_ENV_MEASURE_FAIL) && (*Step != SIM_ENV_MEASURE_SUCCESS) && (*Step != SIM_INIT_ERROR) && (*Step != SIM_CANCEL))
	{
		SimKey5BufferClear();
	}
	
	switch(*Step)
	{

		case SIM_INIT:
		{
			INT8U RptSts = 0;
			//g_IRoSts->SimState = SIM_STAT_IDLE;
#if 1
			if((SimIsKey5Pushed(1)) || (g_IRoSts->SimStart == TRUE))
			{
				KeySts = SimReadKey5Buffer();
				
				
				if((KeySts == keySIM) || (g_IRoSts->SimStart == TRUE))
				{
					g_IRoSts->SimStart = TRUE;		//2016-11-21
				
					for( i = 0; i < PAU_MAX; i++) g_SysSts->SimResult[i] = SUCCESS;
					Sim_Sts_Init();

					RptSts = Sim_RptCheck();
					if (RptSts != SIM_RPT_CHECK_OK)
					{
						//OPT Status Check
						//Amp Link Fail Check
						//UpNode Broadcast Meg Recv Check??

						g_IRoSts->SimState = SIM_STAT_IDLE_ERROR;
						g_IRoSts->SimStart = FALSE;
						*Step = SIM_INIT_ERROR;

							 if (RptSts == SIM_RPT_CHECK_SFP_REMOVE)  SimDebug((char *)&g_IRoSts->SimDebugMsg[0], "Sim 광 상태 체크");
						else if (RptSts == SIM_RPT_CHECK_ODU_AMP_COM) SimDebug((char *)&g_IRoSts->SimDebugMsg[0], "Sim DTU,AMP 통신 체크");
						else if (RptSts == SIM_RPT_CHECK_UPNODE_LINK) SimDebug((char *)&g_IRoSts->SimDebugMsg[0], "Sim DONOR 통신 체크");
						else if (RptSts == SIM_RPT_CHECK_INIT_ID) 	  SimDebug((char *)&g_IRoSts->SimDebugMsg[0], "Sim Init ID 체크");
					}
					else
					{
						*Step = SIM_AUTO_ID_SET;	//SIM_AUTO_AMP_USE_CTRL;
						g_SysSts->SimLedTimeLmt = Time100mSec*5;		// 500m초단위 점멸. 
						g_IRoSts->SimState = SIM_STAT_IDLE;
						//Sim_Sts_Init();
					}
				}

//2016-11-14				g_IRoSts->SimStart = FALSE;
			}
			//SimDebug((char *)&g_IRoSts->SimDebugMsg[0], "IDLE : SIM KEY Check[%s]", OnOff_str(KeySts));

			if (DebugCheckFunc(DEBUG_3TH_SIM, DEBUG_2ND_TX_ENABLE)) 
				fw_dbgf( D_COM_CK, VT_YELLOW "[%s]KeySts[0x%02x], DoorOpen[%d], Step[%s]\n" VT_END, Sim_Inx_str(SIM_INIT), KeySts, g_IRoSts->IRoAlm.DoorOpen, Sim_Inx_str(*Step));					
#endif /* NEVER */
		}
		break;

		case SIM_AUTO_ID_SET:
			if (g_IRoSts->SimStart == FALSE)
			{
				*Step = SIM_CANCEL;
				SimDebug((char *)&g_IRoSts->SimDebugMsg[0], "Sim 동작 취소");
			}
			else
			{
				//Frame id 순서 따라 감 
				g_IRoSts->SimState = SIM_STAT_AUTO_ID;
				g_SysSts->OduSts.QroAutoIdSetErrorFlag = FALSE;

				//2016-11-21	
				//g_SysSts->OduSts.QroInitIdSetSetp = QRO_ID_INIT_SET_DEFAULT_IP_SET;		//Auto ID Set


				g_SysSts->SysSubIDGuiSet.Data[0] = 0xFF;
				g_SysSts->SysSubIDGuiSet.Data[1] = 0xFF;
				g_SysSts->SysSubIDGuiSet.Data[2] = 0xFF;				
				g_SysSts->OduSts.QroAutoIdSetSetp = QRO_ID_SET_START;
#ifdef NEVER
				g_SysSts->SysSubIDGuiSet.Data[0] = 0xFF;
				g_SysSts->SysSubIDGuiSet.Data[1] = 0xFF;
				g_SysSts->SysSubIDGuiSet.Data[2] = 0xFF;

				g_SysSts->DelaySts.DelayUpNodeCascasdeRecvFlag = FALSE;
				g_SysSts->DelaySts.DelayRoCascasdeRecvFlag = FALSE;
				
				g_SysSts->OduSts.QroIdSetSetp = QRO_ID_SET_START;
#endif /* NEVER */
				
				
				if (DebugCheckFunc(DEBUG_3TH_SIM, DEBUG_2ND_TX_ENABLE)) 
					fw_dbgf( D_COM_CK, VT_YELLOW "Auto ID QroIdSetSetp[%d] Ctrl\n" VT_END, g_SysSts->OduSts.QroInitIdSetSetp);			
				
				g_SysSts->SimRetryCnt = 0;
				*Step = SIM_AUTO_ID_CHK;

				SimDebug((char *)&g_IRoSts->SimDebugMsg[0], "Auto ID : 시작");
			}

			if (DebugCheckFunc(DEBUG_3TH_SIM, DEBUG_2ND_TX_ENABLE)) 
				fw_dbgf( D_COM_CK, VT_YELLOW "[%s] SimStart[%d], Step[%s]\n" VT_END, Sim_Inx_str(SIM_STAT_AUTO_ID), g_IRoSts->SimStart, Sim_Inx_str(*Step));					
		break;

		case SIM_AUTO_ID_CHK:
			if (g_IRoSts->SimStart == FALSE)
			{
				*Step = SIM_CANCEL;
				SimDebug((char *)&g_IRoSts->SimDebugMsg[0], "Sim 동작 취소");
			}
			else
			{		
				g_IRoSts->SimState = SIM_STAT_AUTO_ID;

				SimDebug((char *)&g_IRoSts->SimDebugMsg[0], "Auto ID : 설정 중 %d초", g_SysSts->SimRetryCnt);

				//if (g_SysSts->OduSts.QroInitIdSetSetp == QRO_ID_INIT_SET_END)
				if (g_SysSts->OduSts.QroAutoIdSetSetp == QRO_ID_SET_NOT_USE)
				{
					g_SysSts->SimRetryCnt = 0;
					*Step = SIM_AUTO_INSTALL_SET;//SIM_ENV_MEASURE_ATT_MAX_CTRL;
					SimDebug((char *)&g_IRoSts->SimDebugMsg[0], "Auto ID : 완료");
				}

				if ((g_SysSts->SimRetryCnt++ > SIM_AUTO_ID_WAIT_MAX) || (g_SysSts->OduSts.QroAutoIdSetErrorFlag == TRUE))
				{
					g_SysSts->SimRetryCnt = 0;
					g_IRoSts->SimState = SIM_STAT_FAIL_COMM;			//2016-11-147
					g_IRoSts->SimStart = FALSE;		// 종료 
					*Step = SIM_ENV_MEASURE_FAIL;
					SimDebug((char *)&g_IRoSts->SimDebugMsg[0], "Auto ID : 실패 %d초", g_SysSts->SimRetryCnt);
				}

				g_SysSts->Debug[0] = SET;
				g_SysSts->Debug[1] = 1;
				g_SysSts->Debug[2] = DEBUG_3TH_SIM;
			}
			
			if (DebugCheckFunc(DEBUG_3TH_SIM, DEBUG_2ND_TX_ENABLE)) 
				fw_dbgf( D_COM_CK, VT_YELLOW "[%s] QroIdSetSetp[%d], SimStart[%d], Step[%s]\n" VT_END, Sim_Inx_str(SIM_AUTO_ID_CHK), g_SysSts->OduSts.QroInitIdSetSetp, g_IRoSts->SimStart, Sim_Inx_str(*Step));					
		break;

		case SIM_AUTO_INSTALL_SET:
			if (g_IRoSts->SimStart == FALSE)
			{
				*Step = SIM_CANCEL;
				SimDebug((char *)&g_IRoSts->SimDebugMsg[0], "Sim 동작 취소");
			}
			else
			{				
				if (g_SysSts->SimRetryCnt++ > 6)		//6Sec Wait
				{
					g_IRoSts->SimState = SIM_STAT_AUTO_INSTALL;

					g_SysSts->SimRetryCnt = 0;
					*Step = SIM_AUTO_INSTALL_CHK;

					SimDebug((char *)&g_IRoSts->SimDebugMsg[0], "Auto Install : 시작");
				}
			}
			
			if (DebugCheckFunc(DEBUG_3TH_SIM, DEBUG_2ND_TX_ENABLE)) 
				fw_dbgf( D_COM_CK, VT_YELLOW "[%s] Auto Install Use[%d] Ctrl, SimStart[%d], Step[%s]\n" VT_END, Sim_Inx_str(SIM_AUTO_INSTALL_SET), g_SysSts->SimAutoInstall, g_IRoSts->SimStart, Sim_Inx_str(*Step));					
		break;

		case SIM_AUTO_INSTALL_CHK:
			if (g_IRoSts->SimStart == FALSE)
			{
				*Step = SIM_CANCEL;
				SimDebug((char *)&g_IRoSts->SimDebugMsg[0], "Sim 동작 취소");
			}
			else
			{			
				g_IRoSts->SimState = SIM_STAT_AUTO_INSTALL;

				SimDebug((char *)&g_IRoSts->SimDebugMsg[0], "Auto Install : 설정 중 %d초", g_SysSts->SimRetryCnt);

				if(g_SysSts->SimRetryCnt > 5)			// 3Sec Wait
				{
					if (g_SysSts->SimAutoInstall == _USE)
					{
						g_SysSts->SimRetryCnt = 0;
						*Step = SIM_AUTO_AMP_USE_CTRL;
						SimDebug((char *)&g_IRoSts->SimDebugMsg[0], "Auto Install : 완료");
					}
				}

				if (g_SysSts->SimRetryCnt++ > SIM_AUTO_INSTALL_WAIT_MAX)
				{
					g_SysSts->SimRetryCnt = 0;
					g_IRoSts->SimState = SIM_STAT_FAIL_COMM;			//2016-11-14
					g_IRoSts->SimStart = FALSE;		// 종료 
					*Step = SIM_ENV_MEASURE_FAIL;
					SimDebug((char *)&g_IRoSts->SimDebugMsg[0], "Auto Install : 실패 %d초", g_SysSts->SimRetryCnt);
				}
			}

			if (DebugCheckFunc(DEBUG_3TH_SIM, DEBUG_2ND_TX_ENABLE)) 
				fw_dbgf( D_COM_CK, VT_YELLOW "[%s] Auto Install SimAutoInstall[%d] SimStart[%d] Step[%s]\n" VT_END, Sim_Inx_str(SIM_AUTO_INSTALL_CHK), g_SysSts->SimAutoInstall, g_IRoSts->SimStart, Sim_Inx_str(*Step));					
		break;


		case SIM_AUTO_AMP_USE_CTRL:
			if (g_IRoSts->SimStart == FALSE)
			{
				*Step = SIM_CANCEL;
				SimDebug((char *)&g_IRoSts->SimDebugMsg[0], "Sim 동작 취소");
			}
			else
			{			
				g_IRoSts->SimState = SIM_STAT_PARMETER_AUTO_SET;
				//CDMA
				BtsUse = g_UpNodeSts->BtsUse._2G;
				if (g_IRoSts->PauInsert._2G_Lte08_S == INSERT) IROSetCtrlData(ControlQue, Aid_CdmaUse, &BtsUse, 1, 0, NULL, NULL);
				else										   IROSetCtrlData(ControlQue, Aid_CdmaUse, &UnUseVal, 1, 0, NULL, NULL);
			
				if (DebugCheckFunc(DEBUG_3TH_SIM, DEBUG_2ND_TX_ENABLE)) 
					fw_dbgf( D_COM_CK, VT_YELLOW "CDMA AmpUse[%d],[%d] INS[%d] Ctrl\n" VT_END, BtsUse, g_IRoSts->CdmaUse, g_IRoSts->PauInsert._2G_Lte08_S);			
			
				//LTE800
				BtsUse = g_UpNodeSts->BtsUse.Lte08;
				if (g_IRoSts->PauInsert._2G_Lte08_S == INSERT) IROSetCtrlData(ControlQue, Aid_Lte08SisoUse, &BtsUse, 1, 0, NULL, NULL);
				else										   IROSetCtrlData(ControlQue, Aid_Lte08SisoUse, &UnUseVal, 1, 0, NULL, NULL);
				if ((GetiRoRcuType() == __MiBOS_IRO_MIMO) && (g_IRoSts->PauInsert.Lte08_M == INSERT)) 	IROSetCtrlData(ControlQue, Aid_Lte08MimoUse, &BtsUse, 1, 0, NULL, NULL);
				else																					IROSetCtrlData(ControlQue, Aid_Lte08MimoUse, &UnUseVal, 1, 0, NULL, NULL);
			
				if (DebugCheckFunc(DEBUG_3TH_SIM, DEBUG_2ND_TX_ENABLE)) 
					fw_dbgf( D_COM_CK, VT_YELLOW "LTE08 AmpUseSts[%d],[%d][%d] INS[%d][%d] Ctrl\n" VT_END, BtsUse, g_IRoSts->Lte08SisoUse, g_IRoSts->Lte08MimoUse, g_IRoSts->PauInsert._2G_Lte08_S,g_IRoSts->PauInsert.Lte08_M);			
			
				//LTE1.8
				BtsUse = g_UpNodeSts->BtsUse.Lte18;
				if (g_IRoSts->PauInsert.Lte18_S == INSERT) IROSetCtrlData(ControlQue, Aid_Lte18SisoUse, &BtsUse, 1, 0, NULL, NULL);
				else									   IROSetCtrlData(ControlQue, Aid_Lte18SisoUse, &UnUseVal, 1, 0, NULL, NULL);
				if ((GetiRoRcuType() == __MiBOS_IRO_MIMO) && (g_IRoSts->PauInsert.Lte18_M == INSERT)) IROSetCtrlData(ControlQue, Aid_Lte18MimoUse, &BtsUse, 1, 0, NULL, NULL);
				else																				  IROSetCtrlData(ControlQue, Aid_Lte18MimoUse, &UnUseVal, 1, 0, NULL, NULL);
			
				if (DebugCheckFunc(DEBUG_3TH_SIM, DEBUG_2ND_TX_ENABLE)) 
					fw_dbgf( D_COM_CK, VT_YELLOW "LTE18 AmpUseSts[%d],[%d][%d] INS[%d][%d] Ctrl\n" VT_END, BtsUse, g_IRoSts->Lte18SisoUse, g_IRoSts->Lte18MimoUse, g_IRoSts->PauInsert.Lte18_S, g_IRoSts->PauInsert.Lte18_M);			
			
				//WCDMA
				BtsUse = g_UpNodeSts->BtsUse._3G;
				if (g_IRoSts->PauInsert.WLte21_S == INSERT) IROSetCtrlData(ControlQue, Aid_WcdmaUse, &BtsUse, 1, 0, NULL, NULL);
				else										IROSetCtrlData(ControlQue, Aid_WcdmaUse, &UnUseVal, 1, 0, NULL, NULL);
			
				if (DebugCheckFunc(DEBUG_3TH_SIM, DEBUG_2ND_TX_ENABLE)) 
					fw_dbgf( D_COM_CK, VT_YELLOW "WCDMA AmpUseSts[%d],[%d] INS[%d] Ctrl\n" VT_END, BtsUse, g_IRoSts->WcdmaUse, g_IRoSts->PauInsert.WLte21_S);			
			
				//LTE2.1
				BtsUse = g_UpNodeSts->BtsUse.Lte21;
				if (g_IRoSts->PauInsert.WLte21_S == INSERT) IROSetCtrlData(ControlQue, Aid_Lte21SisoUse, &BtsUse, 1, 0, NULL, NULL);
				else										IROSetCtrlData(ControlQue, Aid_Lte21SisoUse, &UnUseVal, 1, 0, NULL, NULL);
				if ((GetiRoRcuType() == __MiBOS_IRO_MIMO) && (g_IRoSts->PauInsert.WLte21_M == INSERT)) IROSetCtrlData(ControlQue, Aid_Lte21MimoUse, &BtsUse, 1, 0, NULL, NULL);
				else										 										   IROSetCtrlData(ControlQue, Aid_Lte21MimoUse, &UnUseVal, 1, 0, NULL, NULL);
			
				if (DebugCheckFunc(DEBUG_3TH_SIM, DEBUG_2ND_TX_ENABLE)) 
					fw_dbgf( D_COM_CK, VT_YELLOW "LTE21 AmpUseSts[%d],[%d][%d] INS[%d][%d] Ctrl\n" VT_END, BtsUse, g_IRoSts->Lte21SisoUse, g_IRoSts->Lte21MimoUse, g_IRoSts->PauInsert.WLte21_S, g_IRoSts->PauInsert.WLte21_M);			

				//LTE2.6
				BtsUse = g_UpNodeSts->BtsUse.Lte26;
				if (g_IRoSts->PauInsert.Lte26_20M_S == INSERT) IROSetCtrlData(ControlQue, Aid_Lte26SisoUse, &BtsUse, 1, 0, NULL, NULL);
				else										   IROSetCtrlData(ControlQue, Aid_Lte26SisoUse, &UnUseVal, 1, 0, NULL, NULL);
				if ((GetiRoRcuType() == __MiBOS_IRO_MIMO) && (g_IRoSts->PauInsert.Lte26_20M_M == INSERT))  IROSetCtrlData(ControlQue, Aid_Lte26MimoUse, &BtsUse, 1, 0, NULL, NULL);
				else										 											   IROSetCtrlData(ControlQue, Aid_Lte26MimoUse, &UnUseVal, 1, 0, NULL, NULL);
			
				if (DebugCheckFunc(DEBUG_3TH_SIM, DEBUG_2ND_TX_ENABLE)) 
					fw_dbgf( D_COM_CK, VT_YELLOW "LTE26 AmpUseSts[%d],[%d][%d] INS[%d][%d] Ctrl\n" VT_END, BtsUse, g_IRoSts->Lte26SisoUse, g_IRoSts->Lte26MimoUse, g_IRoSts->PauInsert.Lte26_20M_S, g_IRoSts->PauInsert.Lte26_20M_M);						


				//AmpUse Report Result Update 

				for ( AmpInx = PAU_WLTE21_S_INX; AmpInx <= PAU_LTE26_S_INX; AmpInx++)
				{
					if (AmpUseFlagReturnFunc(AmpInx) == _USE)
					{
						for (SimStrInx = 0; SimStrInx < SIM_MAX; SimStrInx++)
							g_SimReportSts[SimStrInx].Result[AmpInx].AmpUse = _USE;
					}
					else
					{
						for (SimStrInx = 0; SimStrInx < SIM_MAX; SimStrInx++)
							g_SimReportSts[SimStrInx].Result[AmpInx].AmpUse = _UNUSE;
					}
				}

				if (GetiRoRcuType() == __MiBOS_IRO_MIMO) 
				{
					for ( AmpInx = PAU_WLTE21_M_INX; AmpInx < PAU_MAX; AmpInx++)
					{
						if (AmpUseFlagReturnFunc(AmpInx) == _USE)
						{
							for (SimStrInx = 0; SimStrInx < SIM_MAX; SimStrInx++)
								g_SimReportSts[SimStrInx].Result[AmpInx].AmpUse = _USE;
						}
						else
						{
							for (SimStrInx = 0; SimStrInx < SIM_MAX; SimStrInx++)
								g_SimReportSts[SimStrInx].Result[AmpInx].AmpUse = _UNUSE;
						}				
					}				
				}
				else
				{
					for ( AmpInx = PAU_WLTE21_M_INX; AmpInx < PAU_MAX; AmpInx++)
					{
						for (SimStrInx = 0; SimStrInx < SIM_MAX; SimStrInx++)
							g_SimReportSts[SimStrInx].Result[AmpInx].AmpUse = _UNUSE;
					}
				}

				if (GetiRoRcuType() == __MiBOS_IRO_MIMO) 
				{
					SimDebug((char *)&g_IRoSts->SimDebugMsg[0], "Auto Parameter : AMP 사용 정보 [%s:%s,%s][%s:%s,%s][%s:%s][%s:%s][%s:%s][%s:%s][%s:%s][%s:%s]", 
									Amp_str(PAU_WLTE21_S_INX), 		Use_str(g_IRoSts->WcdmaUse), Use_str(g_IRoSts->Lte21SisoUse),
									Amp_str(PAU_2G_LTE08_S_INX), 	Use_str(g_IRoSts->CdmaUse),  Use_str(g_IRoSts->Lte08SisoUse),
									Amp_str(PAU_LTE18_S_INX), 		Use_str(g_IRoSts->Lte18SisoUse),
									Amp_str(PAU_LTE26_S_INX), 		Use_str(g_IRoSts->Lte26SisoUse),
									Amp_str(PAU_WLTE21_M_INX), 		Use_str(g_IRoSts->Lte21MimoUse),
									Amp_str(PAU_LTE08_M_INX), 		Use_str(g_IRoSts->Lte08MimoUse),
									Amp_str(PAU_LTE18_M_INX), 		Use_str(g_IRoSts->Lte18MimoUse),
									Amp_str(PAU_LTE26_M_INX), 		Use_str(g_IRoSts->Lte26MimoUse) );
				}
				else
				{
					SimDebug((char *)&g_IRoSts->SimDebugMsg[0], "Auto Parameter : AMP 사용 정보 [%s:%s,%s][%s:%s,%s][%s:%s][%s:%s]", 
									Amp_str(PAU_WLTE21_S_INX), 		Use_str(g_IRoSts->WcdmaUse), Use_str(g_IRoSts->Lte21SisoUse),
									Amp_str(PAU_2G_LTE08_S_INX), 	Use_str(g_IRoSts->CdmaUse),  Use_str(g_IRoSts->Lte08SisoUse),
									Amp_str(PAU_LTE18_S_INX), 		Use_str(g_IRoSts->Lte18SisoUse),
									Amp_str(PAU_LTE26_S_INX), 		Use_str(g_IRoSts->Lte26SisoUse));
				}

				g_SysSts->SimRetryCnt = 0;
				*Step = SIM_AMP_COMM_CHK;

				for ( AmpInx = 0; AmpInx < PAU_MAX; AmpInx++)
				{
					g_SysSts->SimAttnBp[AmpInx] = 0;		//0dB
				}
			}
			
			if (DebugCheckFunc(DEBUG_3TH_SIM, DEBUG_2ND_TX_ENABLE)) 
				fw_dbgf( D_COM_CK, VT_YELLOW "[%s] SimStart[%d] Step[%s]\n" VT_END, Sim_Inx_str(SIM_AUTO_AMP_USE_CTRL), g_IRoSts->SimStart, Sim_Inx_str(*Step));					
		break;


		case SIM_AMP_COMM_CHK:
		{
			INT8U AttnBpOk = TRUE;

			//if (g_IRoSts->SimStart == FALSE)
			//{
			//	*Step = SIM_CANCEL;
			//	SimDebug((char *)&g_IRoSts->SimDebugMsg[0], "Sim 동작 취소");
			//}
			//else
			{				
				g_IRoSts->SimState = SIM_STAT_ENV_TEST;
				for ( AmpInx = PAU_WLTE21_S_INX; AmpInx <= PAU_LTE26_S_INX; AmpInx++)
				{
					if (AmpUseFlagReturnFunc(AmpInx) == _USE)
					{
						if (g_SysSts->AmpSts.Pau1stAttnRecv[AmpInx] == TRUE)
						{
							g_SysSts->SimAttnBp[AmpInx] = AttnVal[AmpInx];
							g_SysSts->SimAmpOnOffBp[AmpInx] = AmpUserCtrl[AmpInx];
						}
						else AttnBpOk = FALSE;		
					}
				}

				if (GetiRoRcuType() == __MiBOS_IRO_MIMO) 
				{
					for ( AmpInx = PAU_WLTE21_M_INX; AmpInx < PAU_MAX; AmpInx++)
					{
						if (AmpUseFlagReturnFunc(AmpInx) == _USE)
						{
						
							if (g_SysSts->AmpSts.Pau1stAttnRecv[AmpInx] == TRUE)
							{
								g_SysSts->SimAttnBp[AmpInx] = AttnVal[AmpInx];
								g_SysSts->SimAmpOnOffBp[AmpInx] = AmpUserCtrl[AmpInx];
							}
							else AttnBpOk = FALSE;		
						}
					}				
				}

				if (AttnBpOk == TRUE)
				{
					*Step = SIM_ENV_MEASURE_ATT_MAX_CTRL;
					g_SysSts->SimRetryCnt = 0;

					if (GetiRoRcuType() == __MiBOS_IRO_MIMO) 
					{
						SimDebug((char *)&g_IRoSts->SimDebugMsg[0], "구축 환경 Test : ATT,On/Off 백업 [%s:%4.1f,%s][%s:%4.1f,%s][%s:%4.1f,%s][%s:%4.1f,%s][%s:%4.1f,%s][%s:%4.1f,%s][%s:%4.1f,%s][%s:%4.1f,%s]", 
										Amp_str(PAU_WLTE21_S_INX), 		(g_SysSts->SimAttnBp[PAU_WLTE21_S_INX]/2.), 	OnOff_str(g_SysSts->SimAmpOnOffBp[PAU_WLTE21_S_INX]),
										Amp_str(PAU_2G_LTE08_S_INX), 	(g_SysSts->SimAttnBp[PAU_2G_LTE08_S_INX]/2.), 	OnOff_str(g_SysSts->SimAmpOnOffBp[PAU_2G_LTE08_S_INX]),
										Amp_str(PAU_LTE18_S_INX), 		(g_SysSts->SimAttnBp[PAU_LTE18_S_INX]/2.), 	 	OnOff_str(g_SysSts->SimAmpOnOffBp[PAU_LTE18_S_INX]),
										Amp_str(PAU_LTE26_S_INX), 		(g_SysSts->SimAttnBp[PAU_LTE26_S_INX]/2.), 	 	OnOff_str(g_SysSts->SimAmpOnOffBp[PAU_LTE26_S_INX]),
										Amp_str(PAU_WLTE21_M_INX), 		(g_SysSts->SimAttnBp[PAU_WLTE21_M_INX]/2.),  	OnOff_str(g_SysSts->SimAmpOnOffBp[PAU_WLTE21_M_INX]),
										Amp_str(PAU_LTE08_M_INX), 		(g_SysSts->SimAttnBp[PAU_LTE08_M_INX]/2.), 	 	OnOff_str(g_SysSts->SimAmpOnOffBp[PAU_LTE08_M_INX]),
										Amp_str(PAU_LTE18_M_INX), 		(g_SysSts->SimAttnBp[PAU_LTE18_M_INX]/2.), 	 	OnOff_str(g_SysSts->SimAmpOnOffBp[PAU_LTE18_M_INX]),
										Amp_str(PAU_LTE26_M_INX), 		(g_SysSts->SimAttnBp[PAU_LTE26_M_INX]/2.), 	 	OnOff_str(g_SysSts->SimAmpOnOffBp[PAU_LTE26_M_INX]) );
					}
					else
					{
						SimDebug((char *)&g_IRoSts->SimDebugMsg[0], "구축 환경 Test : ATT,On/Off 백업 [%s:%4.1f,%s][%s:%4.1f,%s][%s:%4.1f,%s][%s:%4.1f,%s]", 
										Amp_str(PAU_WLTE21_S_INX), 		(g_SysSts->SimAttnBp[PAU_WLTE21_S_INX]/2.), 	OnOff_str(g_SysSts->SimAmpOnOffBp[PAU_WLTE21_S_INX]),
										Amp_str(PAU_2G_LTE08_S_INX), 	(g_SysSts->SimAttnBp[PAU_2G_LTE08_S_INX]/2.), 	OnOff_str(g_SysSts->SimAmpOnOffBp[PAU_2G_LTE08_S_INX]),
										Amp_str(PAU_LTE18_S_INX), 		(g_SysSts->SimAttnBp[PAU_LTE18_S_INX]/2.), 	 	OnOff_str(g_SysSts->SimAmpOnOffBp[PAU_LTE18_S_INX]),
										Amp_str(PAU_LTE26_S_INX), 		(g_SysSts->SimAttnBp[PAU_LTE26_S_INX]/2.), 	 	OnOff_str(g_SysSts->SimAmpOnOffBp[PAU_LTE26_S_INX]));
					}
										
				}
				
				if (g_SysSts->SimRetryCnt++ > SIM_RETRY_MAX)
				{
					g_SysSts->SimRetryCnt = SIM_RETRY_MAX+10;
					g_IRoSts->SimState = SIM_STAT_FAIL_COMM;			//2016-11-14
					g_IRoSts->SimStart = FALSE;		// 종료 
					*Step = SIM_ENV_MEASURE_FAIL;			//All Fail
					SimDebug((char *)&g_IRoSts->SimDebugMsg[0], "구축 환경 Test : 실패 %d초", g_SysSts->SimRetryCnt);
				}
			}
			
			if (DebugCheckFunc(DEBUG_3TH_SIM, DEBUG_2ND_TX_ENABLE)) 
				fw_dbgf( D_COM_CK, VT_CYAN "[%s]Att(/2) Bp[%d,%d,%d,%d,%d,%d,%d,%d], SimRetry[%d] SimStart[%d] Step[%s]\n" VT_END, Sim_Inx_str(SIM_AMP_COMM_CHK), 
									g_SysSts->SimAttnBp[PAU_WLTE21_S_INX],g_SysSts->SimAttnBp[PAU_2G_LTE08_S_INX],g_SysSts->SimAttnBp[PAU_LTE18_S_INX],g_SysSts->SimAttnBp[PAU_LTE26_S_INX], 
									g_SysSts->SimAttnBp[PAU_WLTE21_M_INX],g_SysSts->SimAttnBp[PAU_LTE08_M_INX],g_SysSts->SimAttnBp[PAU_LTE18_M_INX],g_SysSts->SimAttnBp[PAU_LTE26_M_INX], 
									g_SysSts->SimRetryCnt, g_IRoSts->SimStart, Sim_Inx_str(*Step));	
		}
		break;		


		case SIM_ENV_MEASURE_ATT_MAX_CTRL:
			if (g_IRoSts->SimStart == FALSE)
			{
				*Step = SIM_ENV_MEASURE_FAIL_AMP_RECOVERY;	//SIM_CANCEL;
				SimDebug((char *)&g_IRoSts->SimDebugMsg[0], "Sim 동작 취소");
			}
			else
			{	
				g_IRoSts->SimState = SIM_STAT_ENV_TEST;
				for ( AmpInx = PAU_WLTE21_S_INX; AmpInx <= PAU_LTE26_S_INX; AmpInx++)
				{
					AttnUserCtrlBufferClear(AmpInx, SIM_ATTN_MAX);	
				}

				if (GetiRoRcuType() == __MiBOS_IRO_MIMO) 
				{
					for ( AmpInx = PAU_WLTE21_M_INX; AmpInx < PAU_MAX; AmpInx++)
					{
						AttnUserCtrlBufferClear(AmpInx, SIM_ATTN_MAX);	
					}				
				}

				if (g_SysSts->SimRetryCnt++ > SIM_RETRY_MAX)
				{
					g_SysSts->SimRetryCnt = SIM_RETRY_MAX+10;
					if (Sim_Attn_Check(&g_SysSts->SimResult[0], SIM_ATTN_MAX) == TRUE)
					{
						*Step = SIM_ENV_MEASURE_FAIL_AMP_RECOVERY;//SIM_ENV_MEASURE_FAIL;			//All Fail
					}	
					else
					{
						*Step = SIM_ENV_MEASURE_ATT_MAX_CHK;
					}
				}
				else	//Rety
				{
					*Step = SIM_ENV_MEASURE_ATT_MAX_CHK;
				}
			}
			
			if (DebugCheckFunc(DEBUG_3TH_SIM, DEBUG_2ND_TX_ENABLE)) 
				fw_dbgf( D_COM_CK, VT_YELLOW "[%s]SimRetry[%d] SimStart[%d] Step[%s]\n" VT_END, Sim_Inx_str(SIM_ENV_MEASURE_ATT_MAX_CTRL), g_SysSts->SimRetryCnt, g_IRoSts->SimStart, Sim_Inx_str(*Step));					
		break;		


		case SIM_ENV_MEASURE_ATT_MAX_CHK:
		{
			INT8U AttMaxChkOk = TRUE;

			if (g_IRoSts->SimStart == FALSE)
			{
				*Step = SIM_ENV_MEASURE_FAIL_AMP_RECOVERY;	//SIM_CANCEL;
				SimDebug((char *)&g_IRoSts->SimDebugMsg[0], "Sim 동작 취소");
			}
			else
			{

				for ( AmpInx = PAU_WLTE21_S_INX; AmpInx <= PAU_LTE26_S_INX; AmpInx++)
				{
					if (AmpUseFlagReturnFunc(AmpInx) == _USE)
					{
						if ((AttnVal[AmpInx] != SIM_ATTN_MAX) && (g_SysSts->SimResult[i] == SUCCESS)) AttMaxChkOk = FALSE;
					}
				}

				if (GetiRoRcuType() == __MiBOS_IRO_MIMO) 
				{
					for ( AmpInx = PAU_WLTE21_M_INX; AmpInx < PAU_MAX; AmpInx++)
					{
						if (AmpUseFlagReturnFunc(AmpInx) == _USE)
						{
							if ((AttnVal[AmpInx] != SIM_ATTN_MAX) && (g_SysSts->SimResult[i] == SUCCESS))  AttMaxChkOk = FALSE;
						}
					}				
				}
				
				if (AttMaxChkOk == TRUE)
				{
					*Step = SIM_ENV_MEASURE_AMP_ON_CTRL;
					g_SysSts->SimRetryCnt = 0;
				}
				else	//Rety
				{
					*Step = SIM_ENV_MEASURE_ATT_MAX_CTRL;
				}


				if (GetiRoRcuType() == __MiBOS_IRO_MIMO) 
				{
					SimDebug((char *)&g_IRoSts->SimDebugMsg[0], "구축 환경 Test : ATT 20dB 설정 [%s:%4.1f][%s:%4.1f][%s:%4.1f][%s:%4.1f][%s:%4.1f][%s:%4.1f][%s:%4.1f][%s:%4.1f]", 
									Amp_str(PAU_WLTE21_S_INX), 		(AttnVal[PAU_WLTE21_S_INX]/2.), 	 
									Amp_str(PAU_2G_LTE08_S_INX), 	(AttnVal[PAU_2G_LTE08_S_INX]/2.), 
									Amp_str(PAU_LTE18_S_INX), 		(AttnVal[PAU_LTE18_S_INX]/2.), 	 
									Amp_str(PAU_LTE26_S_INX), 		(AttnVal[PAU_LTE26_S_INX]/2.), 	 
									Amp_str(PAU_WLTE21_M_INX), 		(AttnVal[PAU_WLTE21_M_INX]/2.), 	 
									Amp_str(PAU_LTE08_M_INX), 		(AttnVal[PAU_LTE08_M_INX]/2.), 	 
									Amp_str(PAU_LTE18_M_INX), 		(AttnVal[PAU_LTE18_M_INX]/2.), 	 
									Amp_str(PAU_LTE26_M_INX), 		(AttnVal[PAU_LTE26_M_INX]/2.) );
				}	
				else
				{
					SimDebug((char *)&g_IRoSts->SimDebugMsg[0], "구축 환경 Test : ATT 20dB 설정 [%s:%4.1f][%s:%4.1f][%s:%4.1f][%s:%4.1f]", 
									Amp_str(PAU_WLTE21_S_INX), 		(AttnVal[PAU_WLTE21_S_INX]/2.), 	 
									Amp_str(PAU_2G_LTE08_S_INX), 	(AttnVal[PAU_2G_LTE08_S_INX]/2.), 
									Amp_str(PAU_LTE18_S_INX), 		(AttnVal[PAU_LTE18_S_INX]/2.), 	 
									Amp_str(PAU_LTE26_S_INX), 		(AttnVal[PAU_LTE26_S_INX]/2.) );
				}

			}
			
			if (DebugCheckFunc(DEBUG_3TH_SIM, DEBUG_2ND_TX_ENABLE)) 
				fw_dbgf( D_COM_CK, VT_YELLOW "[%s]Att[%d,%d,%d,%d,%d,%d,%d,%d], SimRetry[%d] SimStart[%d] Step[%s]\n" VT_END, Sim_Inx_str(SIM_ENV_MEASURE_ATT_MAX_CHK), 
									AttnVal[PAU_WLTE21_S_INX],AttnVal[PAU_2G_LTE08_S_INX],AttnVal[PAU_LTE18_S_INX],AttnVal[PAU_LTE26_S_INX], 
									AttnVal[PAU_WLTE21_M_INX],AttnVal[PAU_LTE08_M_INX],AttnVal[PAU_LTE18_M_INX],AttnVal[PAU_LTE26_M_INX], 
									g_SysSts->SimRetryCnt, g_IRoSts->SimStart, Sim_Inx_str(*Step));	
		}
		break;		


		case SIM_ENV_MEASURE_AMP_ON_CTRL:
			if (g_IRoSts->SimStart == FALSE)
			{
				*Step = SIM_ENV_MEASURE_FAIL_AMP_RECOVERY;	//SIM_CANCEL;
				SimDebug((char *)&g_IRoSts->SimDebugMsg[0], "Sim 동작 취소");
			}
			else
			{
				if ((AmpUseFlagReturnFunc(PAU_WLTE21_S_INX) == _USE) && (g_SysSts->SimResult[PAU_WLTE21_S_INX] == SUCCESS))
				{
					g_PauCtrl[PAU_WLTE21_S_INX].Amp_Ctrl.FwdAmpOnOff = ENABLE;
					g_PauCtrl[PAU_WLTE21_S_INX].Amp_Ctrl.Flag.FwdAmpOnOff = SET;
					g_IRoSts->FwdAmpOnOff_WLte21_S = ENABLE;
					WriteEEprom(Bp_FwdAmpOnOff_WLte21_S, ENABLE);
				}
				if ((AmpUseFlagReturnFunc(PAU_2G_LTE08_S_INX) == _USE) && (g_SysSts->SimResult[PAU_2G_LTE08_S_INX] == SUCCESS))
				{
					g_PauCtrl[PAU_2G_LTE08_S_INX].Amp_Ctrl.FwdAmpOnOff = ENABLE;
					g_PauCtrl[PAU_2G_LTE08_S_INX].Amp_Ctrl.Flag.FwdAmpOnOff = SET;
					g_IRoSts->FwdAmpOnOff_2G_Lte08_S = ENABLE;
					WriteEEprom(Bp_FwdAmpOnOff_2G_Lte08_S, ENABLE);
				}
				if ((AmpUseFlagReturnFunc(PAU_LTE18_S_INX) == _USE) && (g_SysSts->SimResult[PAU_LTE18_S_INX] == SUCCESS))
				{
					g_PauCtrl[PAU_LTE18_S_INX].Amp_Ctrl.FwdAmpOnOff = ENABLE;
					g_PauCtrl[PAU_LTE18_S_INX].Amp_Ctrl.Flag.FwdAmpOnOff = SET;
					g_IRoSts->FwdAmpOnOff_Lte18_S = ENABLE;
					WriteEEprom(Bp_FwdAmpOnOff_Lte18_S, ENABLE);
				}
				if ((AmpUseFlagReturnFunc(PAU_LTE26_S_INX) == _USE) && (g_SysSts->SimResult[PAU_LTE26_S_INX] == SUCCESS))
				{
					g_PauCtrl[PAU_LTE26_S_INX].Amp_Ctrl.FwdAmpOnOff = ENABLE;
					g_PauCtrl[PAU_LTE26_S_INX].Amp_Ctrl.Flag.FwdAmpOnOff = SET;
					g_IRoSts->FwdAmpOnOff_Lte26_S = ENABLE;
					WriteEEprom(Bp_FwdAmpOnOff_Lte26_S, ENABLE);
				}

				if (GetiRoRcuType() == __MiBOS_IRO_MIMO) 
				{
					if ((AmpUseFlagReturnFunc(PAU_WLTE21_M_INX) == _USE) && (g_SysSts->SimResult[PAU_WLTE21_M_INX] == SUCCESS))
					{
						g_PauCtrl[PAU_WLTE21_M_INX].Amp_Ctrl.FwdAmpOnOff = ENABLE;
						g_PauCtrl[PAU_WLTE21_M_INX].Amp_Ctrl.Flag.FwdAmpOnOff = SET;
						g_IRoSts->FwdAmpOnOff_WLte21_M = ENABLE;
						WriteEEprom(Bp_FwdAmpOnOff_WLte21_M, ENABLE);
						
					}
					if ((AmpUseFlagReturnFunc(PAU_LTE08_M_INX) == _USE) && (g_SysSts->SimResult[PAU_LTE08_M_INX] == SUCCESS))
					{
						g_PauCtrl[PAU_LTE08_M_INX].Amp_Ctrl.FwdAmpOnOff = ENABLE;
						g_PauCtrl[PAU_LTE08_M_INX].Amp_Ctrl.Flag.FwdAmpOnOff = SET;
						g_IRoSts->FwdAmpOnOff_Lte08_M = ENABLE;
						WriteEEprom(Bp_FwdAmpOnOff_Lte08_M, ENABLE);
					}
					if ((AmpUseFlagReturnFunc(PAU_LTE18_M_INX) == _USE) && (g_SysSts->SimResult[PAU_LTE18_M_INX] == SUCCESS))
					{
						g_PauCtrl[PAU_LTE18_M_INX].Amp_Ctrl.FwdAmpOnOff = ENABLE;
						g_PauCtrl[PAU_LTE18_M_INX].Amp_Ctrl.Flag.FwdAmpOnOff = SET;
						g_IRoSts->FwdAmpOnOff_Lte18_M = ENABLE;
						WriteEEprom(Bp_FwdAmpOnOff_Lte18_M, ENABLE);
					}
					if ((AmpUseFlagReturnFunc(PAU_LTE26_M_INX) == _USE) && (g_SysSts->SimResult[PAU_LTE26_M_INX] == SUCCESS))
					{
						g_PauCtrl[PAU_LTE26_M_INX].Amp_Ctrl.FwdAmpOnOff = ENABLE;
						g_PauCtrl[PAU_LTE26_M_INX].Amp_Ctrl.Flag.FwdAmpOnOff = SET;
						g_IRoSts->FwdAmpOnOff_Lte26_M = ENABLE;
						WriteEEprom(Bp_FwdAmpOnOff_Lte26_M, ENABLE);
					}				
				}

				if (g_SysSts->SimRetryCnt++ > SIM_RETRY_MAX)
				{
					g_SysSts->SimRetryCnt = SIM_RETRY_MAX+10;
					if (Sim_Amp_Check(&g_SysSts->SimResult[0]) == TRUE)
					{
						*Step = SIM_ENV_MEASURE_FAIL_AMP_RECOVERY;//SIM_ENV_MEASURE_FAIL;			//All Fail
					}	
					else
					{
						*Step = SIM_ENV_MEASURE_AMP_ON_CHK;
					}				
				}
				else
				{
					*Step = SIM_ENV_MEASURE_AMP_ON_CHK;
				}
			}
			
			if (DebugCheckFunc(DEBUG_3TH_SIM, DEBUG_2ND_TX_ENABLE)) 
				fw_dbgf( D_COM_CK, VT_YELLOW "[%s]SimRetry[%d] SimStart[%d] Step[%s]\n" VT_END, Sim_Inx_str(SIM_ENV_MEASURE_AMP_ON_CTRL), g_SysSts->SimRetryCnt, g_IRoSts->SimStart, Sim_Inx_str(*Step));					
		break;		

		case SIM_ENV_MEASURE_AMP_ON_CHK:
		{
			INT8U AmpOnChkOk = TRUE;

			if (g_IRoSts->SimStart == FALSE)
			{
				*Step = SIM_ENV_MEASURE_FAIL_AMP_RECOVERY;	//SIM_CANCEL;
				SimDebug((char *)&g_IRoSts->SimDebugMsg[0], "Sim 동작 취소");
			}
			else
			{
				for ( AmpInx = PAU_WLTE21_S_INX; AmpInx <= PAU_LTE26_S_INX; AmpInx++)
				{
					if (AmpUseFlagReturnFunc(AmpInx) == _USE)
					{
						if ((AmpOnOff[AmpInx] != ENABLE) && (g_SysSts->SimResult[i] == SUCCESS)) AmpOnChkOk = FALSE;
					}
				}

				if (GetiRoRcuType() == __MiBOS_IRO_MIMO) 
				{
					for ( AmpInx = PAU_WLTE21_M_INX; AmpInx < PAU_MAX; AmpInx++)
					{
						if (AmpUseFlagReturnFunc(AmpInx) == _USE)
						{
							if ((AmpOnOff[AmpInx] != ENABLE) && (g_SysSts->SimResult[i] == SUCCESS)) AmpOnChkOk = FALSE;
						}
					}				
				}
				
				if (AmpOnChkOk == TRUE)
				{
					*Step = SIM_ENV_MEASURE_PATTERN_CTRL;
					g_SysSts->SimRetryCnt = 0;
				}
				else
				{
					*Step = SIM_ENV_MEASURE_AMP_ON_CTRL;
				}

				if (GetiRoRcuType() == __MiBOS_IRO_MIMO) 
				{
					SimDebug((char *)&g_IRoSts->SimDebugMsg[0], "구축 환경 Test : AMP ON 설정 [%s:%s][%s:%s][%s:%s][%s:%s][%s:%s][%s:%s][%s:%s][%s:%s]", 
									Amp_str(PAU_WLTE21_S_INX), 		OnOff_str(AmpOnOff[PAU_WLTE21_S_INX]), 	 
									Amp_str(PAU_2G_LTE08_S_INX), 	OnOff_str(AmpOnOff[PAU_2G_LTE08_S_INX]), 
									Amp_str(PAU_LTE18_S_INX), 		OnOff_str(AmpOnOff[PAU_LTE18_S_INX]), 	 
									Amp_str(PAU_LTE26_S_INX), 		OnOff_str(AmpOnOff[PAU_LTE26_S_INX]), 	 
									Amp_str(PAU_WLTE21_M_INX), 		OnOff_str(AmpOnOff[PAU_WLTE21_M_INX]), 	 
									Amp_str(PAU_LTE08_M_INX), 		OnOff_str(AmpOnOff[PAU_LTE08_M_INX]), 	 
									Amp_str(PAU_LTE18_M_INX), 		OnOff_str(AmpOnOff[PAU_LTE18_M_INX]), 	 
									Amp_str(PAU_LTE26_M_INX), 		OnOff_str(AmpOnOff[PAU_LTE26_M_INX]) );
				}	
				else
				{
					SimDebug((char *)&g_IRoSts->SimDebugMsg[0], "구축 환경 Test : AMP ON 설정 [%s:%s][%s:%s][%s:%s][%s:%s]", 
									Amp_str(PAU_WLTE21_S_INX), 		OnOff_str(AmpOnOff[PAU_WLTE21_S_INX]), 	 
									Amp_str(PAU_2G_LTE08_S_INX), 	OnOff_str(AmpOnOff[PAU_2G_LTE08_S_INX]), 
									Amp_str(PAU_LTE18_S_INX), 		OnOff_str(AmpOnOff[PAU_LTE18_S_INX]), 	 
									Amp_str(PAU_LTE26_S_INX), 		OnOff_str(AmpOnOff[PAU_LTE26_S_INX]) );
				}
			}
				
			if (DebugCheckFunc(DEBUG_3TH_SIM, DEBUG_2ND_TX_ENABLE)) 
				fw_dbgf( D_COM_CK, VT_YELLOW "[%s]Amp[%d,%d,%d,%d,%d,%d,%d,%d], SimRetry[%d] Step[%s]\n" VT_END, Sim_Inx_str(SIM_ENV_MEASURE_PATTERN_CTRL),
									AmpOnOff[PAU_WLTE21_S_INX],AmpOnOff[PAU_2G_LTE08_S_INX],AmpOnOff[PAU_LTE18_S_INX],AmpOnOff[PAU_LTE26_S_INX], 
									AmpOnOff[PAU_WLTE21_M_INX],AmpOnOff[PAU_LTE08_M_INX],AmpOnOff[PAU_LTE18_M_INX],AmpOnOff[PAU_LTE26_M_INX], 
									g_SysSts->SimRetryCnt, Sim_Inx_str(*Step));	
		}
		break;		

		case SIM_ENV_MEASURE_PATTERN_CTRL:
			if (g_IRoSts->SimStart == FALSE)
			{
				*Step = SIM_ENV_MEASURE_FAIL_AMP_RECOVERY;	//SIM_CANCEL;
				SimDebug((char *)&g_IRoSts->SimDebugMsg[0], "Sim 동작 취소");
			}
			else	
			{
				//Amp 사용정보 상관없이 all On
				g_OduCtrl[DTU_SISO].TestPatternOnOff[PAU_WLTE21_S_INX] = ENABLE;
				g_OduCtrl[DTU_SISO].TestPatternOnOff[PAU_2G_LTE08_S_INX] = ENABLE;
				g_OduCtrl[DTU_SISO].TestPatternOnOff[PAU_LTE18_S_INX] = ENABLE;
				g_OduCtrl[DTU_SISO].TestPatternOnOff[PAU_LTE26_S_INX] = ENABLE;
				g_OduCtrl[DTU_SISO].Flag.TestPatternOnOff = SET;

				if (GetiRoRcuType() == __MiBOS_IRO_MIMO) 
				{
					g_OduCtrl[DTU_MIMO].TestPatternOnOff[PAU_WLTE21_M_INX] 	 = ENABLE;
					g_OduCtrl[DTU_MIMO].TestPatternOnOff[PAU_LTE08_M_INX] 	 = ENABLE;
					g_OduCtrl[DTU_MIMO].TestPatternOnOff[PAU_LTE18_M_INX] 	 = ENABLE;
					g_OduCtrl[DTU_MIMO].TestPatternOnOff[PAU_LTE26_M_INX] 	 = ENABLE;
					g_OduCtrl[DTU_MIMO].Flag.TestPatternOnOff = SET;
				}

				if (g_SysSts->SimRetryCnt++ > SIM_RETRY_MAX)
				{
					*Step = SIM_ENV_MEASURE_FAIL_AMP_RECOVERY;//SIM_ENV_MEASURE_FAIL;
				}
				else
				{
					*Step = SIM_ENV_MEASURE_PATTERN_ON_CHK;
				}
			}
			
			if (DebugCheckFunc(DEBUG_3TH_SIM, DEBUG_2ND_TX_ENABLE)) 
				fw_dbgf( D_COM_CK, VT_YELLOW "[%s]SimRetry[%d] Step[%s]\n" VT_END, Sim_Inx_str(SIM_ENV_MEASURE_PATTERN_CTRL), g_SysSts->SimRetryCnt, Sim_Inx_str(*Step));					
		break;	

		case SIM_ENV_MEASURE_PATTERN_ON_CHK:
		{
			INT8U TestPatternOnChkOk = TRUE;

			if (g_IRoSts->SimStart == FALSE)
			{
				*Step = SIM_ENV_MEASURE_FAIL_AMP_RECOVERY;	//SIM_CANCEL;
				SimDebug((char *)&g_IRoSts->SimDebugMsg[0], "Sim 동작 취소");
			}
			else	
			{
				for ( AmpInx = PAU_WLTE21_S_INX; AmpInx <= PAU_LTE26_S_INX; AmpInx++)
				{
					if (AmpUseFlagReturnFunc(AmpInx) == _USE)
					{
						if ((g_IRoSts->TestPatternOnOff[AmpInx] != ENABLE) && (g_SysSts->SimResult[i] == SUCCESS))
						{
							TestPatternOnChkOk = FALSE;
							g_SimReportSts[SIM_STR_INX0].Result[AmpInx].TestPatternOnOff = FAIL;		
						}

						if (g_IRoSts->TestPatternOnOff[AmpInx] == ENABLE)
						{
							g_SimReportSts[SIM_STR_INX0].Result[AmpInx].TestPatternOnOff = SUCCESS;
						}
					}
				}

				if (GetiRoRcuType() == __MiBOS_IRO_MIMO) 
				{
					for ( AmpInx = PAU_WLTE21_M_INX; AmpInx < PAU_MAX; AmpInx++)
					{
						if (AmpUseFlagReturnFunc(AmpInx) == _USE)
						{
							if ((g_IRoSts->TestPatternOnOff[AmpInx] != ENABLE) && (g_SysSts->SimResult[i] == SUCCESS))
							{
								TestPatternOnChkOk = FALSE;
								g_SimReportSts[SIM_STR_INX0].Result[AmpInx].TestPatternOnOff = FAIL;
							}

							if (g_IRoSts->TestPatternOnOff[AmpInx] == ENABLE)
							{
								g_SimReportSts[SIM_STR_INX0].Result[AmpInx].TestPatternOnOff = SUCCESS;
							}								
						}
						else	//mask
						{
							g_SimReportSts[SIM_STR_INX0].Result[AmpInx].TestPatternOnOff = SUCCESS;
						}
						
					
					}				
				}
				
				if (TestPatternOnChkOk == TRUE)
				{
					*Step = SIM_ENV_MEASURE_ING;
					g_SysSts->SimRetryCnt = 0;
					g_SysSts->SimMeasureAvgCnt = 0;
					SimStatsInit();//g_CurrSimStatsSts->StatsAvgCnt = 1;
					g_SysSts->SimAttn = SIM_ATTN_MAX;
				}
				else
				{
					*Step = SIM_ENV_MEASURE_PATTERN_CTRL;
				}

				if (GetiRoRcuType() == __MiBOS_IRO_MIMO) 
				{
					SimDebug((char *)&g_IRoSts->SimDebugMsg[0], "구축 환경 Test : TestPatter ON 설정 [%s:%s][%s:%s][%s:%s][%s:%s][%s:%s][%s:%s][%s:%s][%s:%s]", 
									Amp_str(PAU_WLTE21_S_INX), 		OnOff_str(g_IRoSts->TestPatternOnOff[PAU_WLTE21_S_INX]), 	 
									Amp_str(PAU_2G_LTE08_S_INX), 	OnOff_str(g_IRoSts->TestPatternOnOff[PAU_2G_LTE08_S_INX]), 
									Amp_str(PAU_LTE18_S_INX), 		OnOff_str(g_IRoSts->TestPatternOnOff[PAU_LTE18_S_INX]), 	 
									Amp_str(PAU_LTE26_S_INX), 		OnOff_str(g_IRoSts->TestPatternOnOff[PAU_LTE26_S_INX]), 	 
									Amp_str(PAU_WLTE21_M_INX), 		OnOff_str(g_IRoSts->TestPatternOnOff[PAU_WLTE21_M_INX]), 	 
									Amp_str(PAU_LTE08_M_INX), 		OnOff_str(g_IRoSts->TestPatternOnOff[PAU_LTE08_M_INX]), 	 
									Amp_str(PAU_LTE18_M_INX), 		OnOff_str(g_IRoSts->TestPatternOnOff[PAU_LTE18_M_INX]), 	 
									Amp_str(PAU_LTE26_M_INX), 		OnOff_str(g_IRoSts->TestPatternOnOff[PAU_LTE26_M_INX]) );
				}
				else
				{
					SimDebug((char *)&g_IRoSts->SimDebugMsg[0], "구축 환경 Test : TestPatter ON 설정 [%s:%s][%s:%s][%s:%s][%s:%s]", 
									Amp_str(PAU_WLTE21_S_INX), 		OnOff_str(g_IRoSts->TestPatternOnOff[PAU_WLTE21_S_INX]), 	 
									Amp_str(PAU_2G_LTE08_S_INX), 	OnOff_str(g_IRoSts->TestPatternOnOff[PAU_2G_LTE08_S_INX]), 
									Amp_str(PAU_LTE18_S_INX), 		OnOff_str(g_IRoSts->TestPatternOnOff[PAU_LTE18_S_INX]), 	 
									Amp_str(PAU_LTE26_S_INX), 		OnOff_str(g_IRoSts->TestPatternOnOff[PAU_LTE26_S_INX]) );
				}
			}
			
			if (DebugCheckFunc(DEBUG_3TH_SIM, DEBUG_2ND_TX_ENABLE)) 
				fw_dbgf( D_COM_CK, VT_YELLOW "[%s]Pattern[%d,%d,%d,%d,%d,%d,%d,%d], SimRetry[%d] Step[%s]\n" VT_END, Sim_Inx_str(SIM_ENV_MEASURE_PATTERN_ON_CHK),
									g_IRoSts->TestPatternOnOff[PAU_WLTE21_S_INX],g_IRoSts->TestPatternOnOff[PAU_2G_LTE08_S_INX],g_IRoSts->TestPatternOnOff[PAU_LTE18_S_INX],g_IRoSts->TestPatternOnOff[PAU_LTE26_S_INX], 
									g_IRoSts->TestPatternOnOff[PAU_WLTE21_M_INX],g_IRoSts->TestPatternOnOff[PAU_LTE08_M_INX],g_IRoSts->TestPatternOnOff[PAU_LTE18_M_INX],g_IRoSts->TestPatternOnOff[PAU_LTE26_M_INX], 
									g_SysSts->SimRetryCnt, Sim_Inx_str(*Step));	
		}
		break;		

		case SIM_ENV_MEASURE_ING:
		{
			INT8U EnvValue = FALSE;

			if (g_IRoSts->SimStart == FALSE)
			{
				*Step = SIM_ENV_MEASURE_FAIL_AMP_RECOVERY;	//SIM_CANCEL;
				SimDebug((char *)&g_IRoSts->SimDebugMsg[0], "Sim 동작 취소");
			}
			else
			{

				if (GetiRoRcuType() == __MiBOS_IRO_MIMO) 
				{
					SimDebug((char *)&g_IRoSts->SimDebugMsg[0], "구축 환경 Test : ATT[%4.1f] 설정,[%s:%4.1f][%s:%4.1f][%s:%4.1f][%s:%4.1f][%s:%4.1f][%s:%4.1f][%s:%4.1f][%s:%4.1f]", (g_SysSts->SimAttn/2.),
									Amp_str(PAU_WLTE21_S_INX), 		(AttnVal[PAU_WLTE21_S_INX]/2.), 	 
									Amp_str(PAU_2G_LTE08_S_INX), 	(AttnVal[PAU_2G_LTE08_S_INX]/2.), 
									Amp_str(PAU_LTE18_S_INX), 		(AttnVal[PAU_LTE18_S_INX]/2.), 	 
									Amp_str(PAU_LTE26_S_INX), 		(AttnVal[PAU_LTE26_S_INX]/2.), 	 
									Amp_str(PAU_WLTE21_M_INX), 		(AttnVal[PAU_WLTE21_M_INX]/2.), 	 
									Amp_str(PAU_LTE08_M_INX), 		(AttnVal[PAU_LTE08_M_INX]/2.), 	 
									Amp_str(PAU_LTE18_M_INX), 		(AttnVal[PAU_LTE18_M_INX]/2.), 	 
									Amp_str(PAU_LTE26_M_INX), 		(AttnVal[PAU_LTE26_M_INX]/2.) );
				}
				else
				{
					SimDebug((char *)&g_IRoSts->SimDebugMsg[0], "구축 환경 Test : ATT[%4.1f] 설정,[%s:%4.1f][%s:%4.1f][%s:%4.1f][%s:%4.1f]", (g_SysSts->SimAttn/2.),
									Amp_str(PAU_WLTE21_S_INX), 		(AttnVal[PAU_WLTE21_S_INX]/2.), 	 
									Amp_str(PAU_2G_LTE08_S_INX), 	(AttnVal[PAU_2G_LTE08_S_INX]/2.), 
									Amp_str(PAU_LTE18_S_INX), 		(AttnVal[PAU_LTE18_S_INX]/2.), 	 
									Amp_str(PAU_LTE26_S_INX), 		(AttnVal[PAU_LTE26_S_INX]/2.) );
				}
			
				
				if (g_SysSts->SimMeasureAvgCnt++ >= SIM_MEASURE_CNT)		//5회 
				{
					EnvValue = Sim_EnvValue_chk(&g_SysSts->SimResult[0], g_SysSts->SimAttn);
					if (EnvValue == TRUE)
					{
						if(g_SysSts->SimAttn == 0)	// Measure Success
						{
							if (Sim_All_Path_Result_Chk() == TRUE)
							{
								*Step = SIM_PATH_AUTO_SET;//SIM_ENV_MEASURE_SUCCESS;
								g_SysSts->SimRetryCnt = 0;
								g_SysSts->SimLedTimeLmt = Time100mSec;		// 100mSec단위 점멸. 
							}
							else
							{
								*Step = SIM_ENV_MEASURE_FAIL_AMP_RECOVERY;//SIM_ENV_MEASURE_FAIL;
								g_SysSts->SimRetryCnt = 0;
							}
						}
						else	//ATT 1dB Ctrl 
						{
							     if(g_SysSts->SimAttn > 2) g_SysSts->SimAttn -= 2;		// 0.5dB * 2 : 1dB Step
							else 						   g_SysSts->SimAttn  = 0;		// 0dB
							
							*Step = SIM_ENV_MEASURE_ATT_1DB_CTRL;
							g_SysSts->SimRetryCnt = 0;
						}
					}
					else
					{
						*Step = SIM_ENV_MEASURE_FAIL_AMP_RECOVERY;//SIM_ENV_MEASURE_FAIL;
						g_SysSts->SimRetryCnt = 0;
					}
				}
				else
				{
					SimStatsFunc();
				}
			}
			
			if (DebugCheckFunc(DEBUG_3TH_SIM, DEBUG_2ND_TX_ENABLE)) 
				fw_dbgf( D_COM_CK, VT_YELLOW "[%s]EnvValue[%d], SimAttn[%d] SimRetry[%d] SimMeasureAvgCnt[%d] Step[%s]\n" VT_END, Sim_Inx_str(SIM_ENV_MEASURE_ING), EnvValue, g_SysSts->SimAttn, g_SysSts->SimRetryCnt, g_SysSts->SimMeasureAvgCnt, Sim_Inx_str(*Step));	
		}
		break;

		case SIM_ENV_MEASURE_ATT_1DB_CTRL:
			if (g_IRoSts->SimStart == FALSE)
			{
				*Step = SIM_ENV_MEASURE_FAIL_AMP_RECOVERY;	//SIM_CANCEL;
				SimDebug((char *)&g_IRoSts->SimDebugMsg[0], "Sim 동작 취소");
			}
			else
			{
				//Amp Att Ctrl
				for ( AmpInx = PAU_WLTE21_S_INX; AmpInx <= PAU_LTE26_S_INX; AmpInx++)
				{
					if (g_SysSts->SimResult[AmpInx] == SUCCESS)
						AttnUserCtrlBufferClear(AmpInx, g_SysSts->SimAttn);	
				}

				if (GetiRoRcuType() == __MiBOS_IRO_MIMO) 
				{
					for ( AmpInx = PAU_WLTE21_M_INX; AmpInx < PAU_MAX; AmpInx++)
					{
						if (g_SysSts->SimResult[AmpInx] == SUCCESS)
							AttnUserCtrlBufferClear(AmpInx, g_SysSts->SimAttn);	
					}				
				}

				if (g_SysSts->SimRetryCnt++ > SIM_RETRY_MAX)
				{
					g_SysSts->SimRetryCnt = SIM_RETRY_MAX+10;
					if (Sim_Attn_Check(&g_SysSts->SimResult[0], g_SysSts->SimAttn) == TRUE)
					{
						*Step = SIM_ENV_MEASURE_FAIL_AMP_RECOVERY;//SIM_ENV_MEASURE_FAIL;			//All Fail
					}	
					else
					{
						*Step = SIM_ENV_MEASURE_ATT_1DB_DEC_CHK;
					}				
				}
				else	//Rety
				{
					*Step = SIM_ENV_MEASURE_ATT_1DB_DEC_CHK;
				}
			}

			if (DebugCheckFunc(DEBUG_3TH_SIM, DEBUG_2ND_TX_ENABLE)) 
				fw_dbgf( D_COM_CK, VT_YELLOW "[%s]SimAttn[%d] SimRetry[%d] Step[%s]\n" VT_END, Sim_Inx_str(SIM_ENV_MEASURE_ATT_1DB_CTRL),g_SysSts->SimAttn, g_SysSts->SimRetryCnt, Sim_Inx_str(*Step));	
		break;
		
		case SIM_ENV_MEASURE_ATT_1DB_DEC_CHK:
		{
			INT8U AttValChkOk = TRUE;

			if (g_IRoSts->SimStart == FALSE)
			{
				*Step = SIM_ENV_MEASURE_FAIL_AMP_RECOVERY;	//SIM_CANCEL;
				SimDebug((char *)&g_IRoSts->SimDebugMsg[0], "Sim 동작 취소");
			}
			else
			{
				for ( AmpInx = PAU_WLTE21_S_INX; AmpInx <= PAU_LTE26_S_INX; AmpInx++)
				{
					if (AmpUseFlagReturnFunc(AmpInx) == _USE)
					{
						if ((AttnVal[AmpInx] != g_SysSts->SimAttn) && (g_SysSts->SimResult[AmpInx] == SUCCESS)) AttValChkOk = FALSE;
					}
				}

				if (GetiRoRcuType() == __MiBOS_IRO_MIMO) 
				{
					for ( AmpInx = PAU_WLTE21_M_INX; AmpInx < PAU_MAX; AmpInx++)
					{
						if (AmpUseFlagReturnFunc(AmpInx) == _USE)
						{
							if ((AttnVal[AmpInx] != g_SysSts->SimAttn) && (g_SysSts->SimResult[AmpInx] == SUCCESS)) AttValChkOk = FALSE;
						}
					}				
				}
				
				if (AttValChkOk == TRUE)
				{
					*Step = SIM_ENV_MEASURE_ING;
					g_SysSts->SimRetryCnt = 0;
					g_SysSts->SimMeasureAvgCnt = 0;
					SimStatsInit();//g_CurrSimStatsSts->StatsAvgCnt = 1;
				}
				else	//Rety
				{
					*Step = SIM_ENV_MEASURE_ATT_1DB_CTRL;
				}
			}
			
			if (DebugCheckFunc(DEBUG_3TH_SIM, DEBUG_2ND_TX_ENABLE)) 
				fw_dbgf( D_COM_CK, VT_YELLOW "[%s]Att[%d,%d,%d,%d,%d,%d,%d,%d], SimAttn[%d], SimRetry[%d] Step[%s]\n" VT_END, Sim_Inx_str(SIM_ENV_MEASURE_ATT_1DB_DEC_CHK),
									AttnVal[PAU_WLTE21_S_INX],AttnVal[PAU_2G_LTE08_S_INX],AttnVal[PAU_LTE18_S_INX],AttnVal[PAU_LTE26_S_INX], 
									AttnVal[PAU_WLTE21_M_INX],AttnVal[PAU_LTE08_M_INX],AttnVal[PAU_LTE18_M_INX],AttnVal[PAU_LTE26_M_INX], 
									g_SysSts->SimAttn, g_SysSts->SimRetryCnt, Sim_Inx_str(*Step));	
		}
		break;		

		case SIM_ENV_MEASURE_FAIL_AMP_RECOVERY:
		{
			char *ResultChar = " ";
			
			g_OduCtrl[DTU_SISO].TestPatternOnOff[PAU_WLTE21_S_INX] 	 = DISABLE;
			g_OduCtrl[DTU_SISO].TestPatternOnOff[PAU_2G_LTE08_S_INX] = DISABLE;
			g_OduCtrl[DTU_SISO].TestPatternOnOff[PAU_LTE18_S_INX] 	 = DISABLE;
			g_OduCtrl[DTU_SISO].TestPatternOnOff[PAU_LTE26_S_INX] 	 = DISABLE;
			g_OduCtrl[DTU_SISO].Flag.TestPatternOnOff = SET;

			if (GetiRoRcuType() == __MiBOS_IRO_MIMO) 
			{
				g_OduCtrl[DTU_MIMO].TestPatternOnOff[PAU_WLTE21_M_INX] 	 = DISABLE;
				g_OduCtrl[DTU_MIMO].TestPatternOnOff[PAU_LTE08_M_INX] 	 = DISABLE;
				g_OduCtrl[DTU_MIMO].TestPatternOnOff[PAU_LTE18_M_INX] 	 = DISABLE;
				g_OduCtrl[DTU_MIMO].TestPatternOnOff[PAU_LTE26_M_INX] 	 = DISABLE;
				g_OduCtrl[DTU_MIMO].Flag.TestPatternOnOff = SET;
			}


			if (AmpUseFlagReturnFunc(PAU_WLTE21_S_INX) == _USE)
			{
				g_PauCtrl[PAU_WLTE21_S_INX].Amp_Ctrl.FwdAmpOnOff = g_SysSts->SimAmpOnOffBp[PAU_WLTE21_S_INX];
				g_PauCtrl[PAU_WLTE21_S_INX].Amp_Ctrl.Flag.FwdAmpOnOff = SET;
				g_IRoSts->FwdAmpOnOff_WLte21_S = g_SysSts->SimAmpOnOffBp[PAU_WLTE21_S_INX];
				WriteEEprom(Bp_FwdAmpOnOff_WLte21_S, g_SysSts->SimAmpOnOffBp[PAU_WLTE21_S_INX]);
				AttnUserCtrlBufferClear(PAU_WLTE21_S_INX, g_SysSts->SimAttnBp[PAU_WLTE21_S_INX]);
			}
			if (AmpUseFlagReturnFunc(PAU_2G_LTE08_S_INX) == _USE)
			{
				g_PauCtrl[PAU_2G_LTE08_S_INX].Amp_Ctrl.FwdAmpOnOff = g_SysSts->SimAmpOnOffBp[PAU_2G_LTE08_S_INX];
				g_PauCtrl[PAU_2G_LTE08_S_INX].Amp_Ctrl.Flag.FwdAmpOnOff = SET;
				g_IRoSts->FwdAmpOnOff_2G_Lte08_S = g_SysSts->SimAmpOnOffBp[PAU_2G_LTE08_S_INX];
				WriteEEprom(Bp_FwdAmpOnOff_2G_Lte08_S, g_SysSts->SimAmpOnOffBp[PAU_2G_LTE08_S_INX]);
				AttnUserCtrlBufferClear(PAU_2G_LTE08_S_INX, g_SysSts->SimAttnBp[PAU_2G_LTE08_S_INX]);
			}
			if (AmpUseFlagReturnFunc(PAU_LTE18_S_INX) == _USE)
			{
				g_PauCtrl[PAU_LTE18_S_INX].Amp_Ctrl.FwdAmpOnOff = g_SysSts->SimAmpOnOffBp[PAU_LTE18_S_INX];
				g_PauCtrl[PAU_LTE18_S_INX].Amp_Ctrl.Flag.FwdAmpOnOff = SET;
				g_IRoSts->FwdAmpOnOff_Lte18_S = g_SysSts->SimAmpOnOffBp[PAU_LTE18_S_INX];
				WriteEEprom(Bp_FwdAmpOnOff_Lte18_S, g_SysSts->SimAmpOnOffBp[PAU_LTE18_S_INX]);
				AttnUserCtrlBufferClear(PAU_LTE18_S_INX, g_SysSts->SimAttnBp[PAU_LTE18_S_INX]);
			}
			if (AmpUseFlagReturnFunc(PAU_LTE26_S_INX) == _USE)
			{
				g_PauCtrl[PAU_LTE26_S_INX].Amp_Ctrl.FwdAmpOnOff = g_SysSts->SimAmpOnOffBp[PAU_LTE26_S_INX];
				g_PauCtrl[PAU_LTE26_S_INX].Amp_Ctrl.Flag.FwdAmpOnOff = SET;
				g_IRoSts->FwdAmpOnOff_Lte26_S = g_SysSts->SimAmpOnOffBp[PAU_LTE26_S_INX];
				WriteEEprom(Bp_FwdAmpOnOff_Lte26_S, g_SysSts->SimAmpOnOffBp[PAU_LTE26_S_INX]);
				AttnUserCtrlBufferClear(PAU_LTE26_S_INX, g_SysSts->SimAttnBp[PAU_LTE26_S_INX]);
			}

			if (GetiRoRcuType() == __MiBOS_IRO_MIMO) 
			{
				if (AmpUseFlagReturnFunc(PAU_WLTE21_M_INX) == _USE)
				{
					g_PauCtrl[PAU_WLTE21_M_INX].Amp_Ctrl.FwdAmpOnOff = g_SysSts->SimAmpOnOffBp[PAU_WLTE21_M_INX];
					g_PauCtrl[PAU_WLTE21_M_INX].Amp_Ctrl.Flag.FwdAmpOnOff = SET;
					g_IRoSts->FwdAmpOnOff_WLte21_M = g_SysSts->SimAmpOnOffBp[PAU_WLTE21_M_INX];
					WriteEEprom(Bp_FwdAmpOnOff_WLte21_M, g_SysSts->SimAmpOnOffBp[PAU_WLTE21_M_INX]);
					AttnUserCtrlBufferClear(PAU_WLTE21_M_INX, g_SysSts->SimAttnBp[PAU_WLTE21_M_INX]);
				}
				if (AmpUseFlagReturnFunc(PAU_LTE08_M_INX) == _USE)
				{
					g_PauCtrl[PAU_LTE08_M_INX].Amp_Ctrl.FwdAmpOnOff = g_SysSts->SimAmpOnOffBp[PAU_LTE08_M_INX];
					g_PauCtrl[PAU_LTE08_M_INX].Amp_Ctrl.Flag.FwdAmpOnOff = SET;
					g_IRoSts->FwdAmpOnOff_Lte08_M = g_SysSts->SimAmpOnOffBp[PAU_LTE08_M_INX];
					WriteEEprom(Bp_FwdAmpOnOff_Lte08_M, g_SysSts->SimAmpOnOffBp[PAU_LTE08_M_INX]);
					AttnUserCtrlBufferClear(PAU_LTE08_M_INX, g_SysSts->SimAttnBp[PAU_LTE08_M_INX]);
				}
				if (AmpUseFlagReturnFunc(PAU_LTE18_M_INX) == _USE)
				{
					g_PauCtrl[PAU_LTE18_M_INX].Amp_Ctrl.FwdAmpOnOff = g_SysSts->SimAmpOnOffBp[PAU_LTE18_M_INX];
					g_PauCtrl[PAU_LTE18_M_INX].Amp_Ctrl.Flag.FwdAmpOnOff = SET;
					g_IRoSts->FwdAmpOnOff_Lte18_M = g_SysSts->SimAmpOnOffBp[PAU_LTE18_M_INX];
					WriteEEprom(Bp_FwdAmpOnOff_Lte18_M, g_SysSts->SimAmpOnOffBp[PAU_LTE18_M_INX]);
					AttnUserCtrlBufferClear(PAU_LTE18_M_INX, g_SysSts->SimAttnBp[PAU_LTE18_M_INX]);
				}
				if (AmpUseFlagReturnFunc(PAU_LTE26_M_INX) == _USE)
				{
					g_PauCtrl[PAU_LTE26_M_INX].Amp_Ctrl.FwdAmpOnOff = g_SysSts->SimAmpOnOffBp[PAU_LTE26_M_INX];
					g_PauCtrl[PAU_LTE26_M_INX].Amp_Ctrl.Flag.FwdAmpOnOff = SET;
					g_IRoSts->FwdAmpOnOff_Lte26_M = g_SysSts->SimAmpOnOffBp[PAU_LTE26_M_INX];
					WriteEEprom(Bp_FwdAmpOnOff_Lte26_M, g_SysSts->SimAmpOnOffBp[PAU_LTE26_M_INX]);
					AttnUserCtrlBufferClear(PAU_LTE26_M_INX, g_SysSts->SimAttnBp[PAU_LTE26_M_INX]);
				}				
			}

			if (g_IRoSts->SimStart == FALSE)
			{
				*Step = SIM_CANCEL;
				//SimDebug((char *)&g_IRoSts->SimDebugMsg[0], "Sim 동작 취소");
				ResultChar = "취소";
			}
			else
			{
				g_IRoSts->SimStart = FALSE;		// 종료 
				*Step = SIM_ENV_MEASURE_FAIL;
				ResultChar = "실패";
			}

			if (GetiRoRcuType() == __MiBOS_IRO_MIMO) 
			{
				SimDebug((char *)&g_IRoSts->SimDebugMsg[0], "구축 환경 Test : %s ATT,On/Off 복구  [%s:%4.1f,%s][%s:%4.1f,%s][%s:%4.1f,%s][%s:%4.1f,%s][%s:%4.1f,%s][%s:%4.1f,%s][%s:%4.1f,%s][%s:%4.1f,%s]", 
								ResultChar,
								Amp_str(PAU_WLTE21_S_INX), 		(AttnVal[PAU_WLTE21_S_INX]/2.),  	OnOff_str(AmpOnOff[PAU_WLTE21_S_INX]),
								Amp_str(PAU_2G_LTE08_S_INX), 	(AttnVal[PAU_2G_LTE08_S_INX]/2.),	OnOff_str(AmpOnOff[PAU_2G_LTE08_S_INX]),
								Amp_str(PAU_LTE18_S_INX), 		(AttnVal[PAU_LTE18_S_INX]/2.), 	 	OnOff_str(AmpOnOff[PAU_LTE18_S_INX]),
								Amp_str(PAU_LTE26_S_INX), 		(AttnVal[PAU_LTE26_S_INX]/2.), 	 	OnOff_str(AmpOnOff[PAU_LTE26_S_INX]),
								Amp_str(PAU_WLTE21_M_INX), 		(AttnVal[PAU_WLTE21_M_INX]/2.),  	OnOff_str(AmpOnOff[PAU_WLTE21_M_INX]),
								Amp_str(PAU_LTE08_M_INX), 		(AttnVal[PAU_LTE08_M_INX]/2.), 		OnOff_str(AmpOnOff[PAU_LTE08_M_INX]),
								Amp_str(PAU_LTE18_M_INX), 		(AttnVal[PAU_LTE18_M_INX]/2.), 	 	OnOff_str(AmpOnOff[PAU_LTE18_M_INX]),
								Amp_str(PAU_LTE26_M_INX), 		(AttnVal[PAU_LTE26_M_INX]/2.), 	 	OnOff_str(AmpOnOff[PAU_LTE26_M_INX]) );
			}
			else
			{
				SimDebug((char *)&g_IRoSts->SimDebugMsg[0], "구축 환경 Test : %s ATT,On/Off 복구  [%s:%4.1f,%s][%s:%4.1f,%s][%s:%4.1f,%s][%s:%4.1f,%s]", 
								ResultChar,
								Amp_str(PAU_WLTE21_S_INX), 		(AttnVal[PAU_WLTE21_S_INX]/2.),  	OnOff_str(AmpOnOff[PAU_WLTE21_S_INX]),
								Amp_str(PAU_2G_LTE08_S_INX), 	(AttnVal[PAU_2G_LTE08_S_INX]/2.),	OnOff_str(AmpOnOff[PAU_2G_LTE08_S_INX]),
								Amp_str(PAU_LTE18_S_INX), 		(AttnVal[PAU_LTE18_S_INX]/2.), 	 	OnOff_str(AmpOnOff[PAU_LTE18_S_INX]),
								Amp_str(PAU_LTE26_S_INX), 		(AttnVal[PAU_LTE26_S_INX]/2.), 	 	OnOff_str(AmpOnOff[PAU_LTE26_S_INX]) );
				
			}

			if (DebugCheckFunc(DEBUG_3TH_SIM, DEBUG_2ND_TX_ENABLE)) 
				fw_dbgf( D_COM_CK, VT_YELLOW "[%s]KeySts[%d], DoorOpen[%d], Step[%s]\n" VT_END, Sim_Inx_str(SIM_ENV_MEASURE_FAIL_AMP_RECOVERY),KeySts, g_IRoSts->IRoAlm.DoorOpen, Sim_Inx_str(*Step));					
		}
		break;

		case SIM_ENV_MEASURE_FAIL:
		{

#ifdef NEVER
			g_OduCtrl[DTU_SISO].TestPatternOnOff[PAU_WLTE21_S_INX] 	 = DISABLE;
			g_OduCtrl[DTU_SISO].TestPatternOnOff[PAU_2G_LTE08_S_INX] = DISABLE;
			g_OduCtrl[DTU_SISO].TestPatternOnOff[PAU_LTE18_S_INX] 	 = DISABLE;
			g_OduCtrl[DTU_SISO].TestPatternOnOff[PAU_LTE26_S_INX] 	 = DISABLE;
			g_OduCtrl[DTU_SISO].Flag.TestPatternOnOff = SET;

			if (GetiRoRcuType() == __MiBOS_IRO_MIMO) 
			{
				g_OduCtrl[DTU_MIMO].TestPatternOnOff[PAU_WLTE21_M_INX] 	 = DISABLE;
				g_OduCtrl[DTU_MIMO].TestPatternOnOff[PAU_LTE08_M_INX] 	 = DISABLE;
				g_OduCtrl[DTU_MIMO].TestPatternOnOff[PAU_LTE18_M_INX] 	 = DISABLE;
				g_OduCtrl[DTU_MIMO].TestPatternOnOff[PAU_LTE26_M_INX] 	 = DISABLE;
				g_OduCtrl[DTU_MIMO].Flag.TestPatternOnOff = SET;
			}
#endif /* NEVER */

#ifdef NEVER
			KeySts = Get_GPIO(SIM_KEY);
			if ((KeySts == IO_LOW))// && (g_IRoSts->IRoAlm.DoorOpen == ALARM))
			{
				*Step = SIM_INIT;
				g_SysSts->SimLedTimeLmt = Time100mSec*5;		// 500m초단위 점멸. 
			}
#endif /* NEVER */

			//if((SimIsKey5Pushed(1)) && (g_IRoSts->IRoAlm.DoorOpen == ALARM))
			if((SimIsKey5Pushed(1)) || (g_IRoSts->SimStart == TRUE))
			{
				KeySts = SimReadKey5Buffer();

				if ((KeySts == keySIM) || (g_IRoSts->SimStart == TRUE))
				{
					g_IRoSts->SimStart = TRUE;		//2016-11-21

					*Step = SIM_INIT;
					g_SysSts->SimLedTimeLmt = Time100mSec*5;		// 500m초단위 점멸. 
					g_IRoSts->SimState = SIM_STAT_IDLE;
				}
			}



			for ( AmpInx = PAU_WLTE21_S_INX; AmpInx <= PAU_LTE26_S_INX; AmpInx++)
			{
				if (AmpUseFlagReturnFunc(AmpInx) == _USE)
				{
					for (SimStrInx = 0; SimStrInx < SIM_MAX; SimStrInx++)
					{
						if (g_SimReportSts[SimStrInx].Result[AmpInx].VswrFail == FAIL)
						{
							g_IRoSts->SimState = SIM_STAT_FAIL_VSWR_SISO;
							break;
						}
						else if (g_SimReportSts[SimStrInx].Result[AmpInx].AcFail == FAIL)
						{
							g_IRoSts->SimState = SIM_STAT_FAIL_AC_VOLT;
							break;
						}							
						else if (g_SimReportSts[SimStrInx].Result[AmpInx].PwrFail == FAIL)
						{
							g_IRoSts->SimState = SIM_STAT_FAIL_PWR;
							break;
						}
						else if (g_SimReportSts[SimStrInx].Result[AmpInx].TestPatternOnOff == FAIL)
						{
							g_IRoSts->SimState = SIM_STAT_FAIL_COMM;
							break;
						}	
						else if (g_SimReportSts[SimStrInx].Result[AmpInx].AmpOnOff == FAIL)
						{
							g_IRoSts->SimState = SIM_STAT_FAIL_COMM;
							break;
						}						
						else if (g_SimReportSts[SimStrInx].Result[AmpInx].Att == FAIL)
						{
							g_IRoSts->SimState = SIM_STAT_FAIL_COMM;
							break;
						}
						//else if (g_SimReportSts[SimStrInx].Result[AmpInx].AmpUse == FAIL)
						//{
						//	g_IRoSts->SimState = SIM_STAT_FAIL_AC_VOLT;
						//	break;
						//}
					}
				}
			}

			if (GetiRoRcuType() == __MiBOS_IRO_MIMO) 
			{
				for ( AmpInx = PAU_WLTE21_M_INX; AmpInx < PAU_MAX; AmpInx++)
				{
					if (AmpUseFlagReturnFunc(AmpInx) == _USE)
					{
						for (SimStrInx = 0; SimStrInx < SIM_MAX; SimStrInx++)
						{
							if (g_SimReportSts[SimStrInx].Result[AmpInx].VswrFail == FAIL)
							{
								g_IRoSts->SimState = SIM_STAT_FAIL_VSWR_MIMO;
								break;
							}
							else if (g_SimReportSts[SimStrInx].Result[AmpInx].AcFail == FAIL)
							{
								g_IRoSts->SimState = SIM_STAT_FAIL_AC_VOLT;
								break;
							}							
							else if (g_SimReportSts[SimStrInx].Result[AmpInx].PwrFail == FAIL)
							{
								g_IRoSts->SimState = SIM_STAT_FAIL_PWR;
								break;
							}
							else if (g_SimReportSts[SimStrInx].Result[AmpInx].TestPatternOnOff == FAIL)
							{
								g_IRoSts->SimState = SIM_STAT_FAIL_COMM;
								break;
							}	
							else if (g_SimReportSts[SimStrInx].Result[AmpInx].AmpOnOff == FAIL)
							{
								g_IRoSts->SimState = SIM_STAT_FAIL_COMM;
								break;
							}						
							else if (g_SimReportSts[SimStrInx].Result[AmpInx].Att == FAIL)
							{
								g_IRoSts->SimState = SIM_STAT_FAIL_COMM;
								break;
							}
							//else if (g_SimReportSts[SimStrInx].Result[AmpInx].AmpUse == FAIL)
							//{
							//	g_IRoSts->SimState = SIM_STAT_FAIL_AC_VOLT;
							//	break;
							//}
						}
					}
				}				
			}

#if 1
			for ( AmpInx = PAU_WLTE21_S_INX; AmpInx <= PAU_LTE26_S_INX; AmpInx++)
			{
				if (AmpUseFlagReturnFunc(AmpInx) == _USE)
				{
					for (SimStrInx = 0; SimStrInx < SIM_MAX; SimStrInx++)
					{
						if (  (g_SimReportSts[SimStrInx].Result[AmpInx].Delay == FAIL) || 
							  (g_SimReportSts[SimStrInx].Result[AmpInx].TestPatternOnOff == FAIL) || 
							  (g_SimReportSts[SimStrInx].Result[AmpInx].AmpOnOff == FAIL) || 
							  (g_SimReportSts[SimStrInx].Result[AmpInx].Att == FAIL) )
						{
							g_SimReportSts[SimStrInx].Result[AmpInx].Delay = FAIL;
						}							
					}
				}
			}

			if (GetiRoRcuType() == __MiBOS_IRO_MIMO) 
			{
				for ( AmpInx = PAU_WLTE21_M_INX; AmpInx < PAU_MAX; AmpInx++)
				{
					if (AmpUseFlagReturnFunc(AmpInx) == _USE)
					{
						for (SimStrInx = 0; SimStrInx < SIM_MAX; SimStrInx++)
						{
							if (  (g_SimReportSts[SimStrInx].Result[AmpInx].Delay == FAIL) || 
								  (g_SimReportSts[SimStrInx].Result[AmpInx].TestPatternOnOff == FAIL) || 
								  (g_SimReportSts[SimStrInx].Result[AmpInx].AmpOnOff == FAIL) || 
								  (g_SimReportSts[SimStrInx].Result[AmpInx].Att == FAIL) )
							{
								g_SimReportSts[SimStrInx].Result[AmpInx].Delay = FAIL;
							}							
						}
					}
				}				
			}
#endif /* NEVER */



			

			SimDebug((char *)&g_IRoSts->SimDebugMsg[0], "Sim 완료 : 실패 [%s]", Sim_Stat_Inx_str(g_IRoSts->SimState));
			
			if (DebugCheckFunc(DEBUG_3TH_SIM, DEBUG_2ND_TX_ENABLE)) 
				fw_dbgf( D_COM_CK, VT_YELLOW "[%s]KeySts[%d], DoorOpen[%d], Step[%s]\n" VT_END, Sim_Inx_str(SIM_ENV_MEASURE_FAIL),KeySts, g_IRoSts->IRoAlm.DoorOpen, Sim_Inx_str(*Step));					

		}
		break;	


#if 1

		case SIM_PATH_AUTO_SET:
			if (g_IRoSts->SimStart == FALSE)
			{
				*Step = SIM_ENV_MEASURE_FAIL_AMP_RECOVERY;	//SIM_CANCEL;
				SimDebug((char *)&g_IRoSts->SimDebugMsg[0], "Sim 동작 취소");
			}
			else
			{		
				g_IRoSts->SimState = SIM_STAT_PATH_AUTO_SET;

				if ((AmpUseFlagReturnFunc(PAU_WLTE21_S_INX) == _USE) && (g_SysSts->SimResult[PAU_WLTE21_S_INX] == SUCCESS))
				{
					g_PauCtrl[PAU_WLTE21_S_INX].Amp_Ctrl.FwdAmpOnOff = ENABLE;
					g_PauCtrl[PAU_WLTE21_S_INX].Amp_Ctrl.Flag.FwdAmpOnOff = SET;
					g_IRoSts->FwdAmpOnOff_WLte21_S = ENABLE;
					WriteEEprom(Bp_FwdAmpOnOff_WLte21_S, ENABLE);
					AttnUserCtrlBufferClear(PAU_WLTE21_S_INX, SIM_ATTN_0DB);
				}
				if ((AmpUseFlagReturnFunc(PAU_2G_LTE08_S_INX) == _USE) && (g_SysSts->SimResult[PAU_2G_LTE08_S_INX] == SUCCESS))
				{
					g_PauCtrl[PAU_2G_LTE08_S_INX].Amp_Ctrl.FwdAmpOnOff = ENABLE;
					g_PauCtrl[PAU_2G_LTE08_S_INX].Amp_Ctrl.Flag.FwdAmpOnOff = SET;
					g_IRoSts->FwdAmpOnOff_2G_Lte08_S = ENABLE;
					WriteEEprom(Bp_FwdAmpOnOff_2G_Lte08_S, ENABLE);
					AttnUserCtrlBufferClear(PAU_2G_LTE08_S_INX, SIM_ATTN_0DB);
				}
				if ((AmpUseFlagReturnFunc(PAU_LTE18_S_INX) == _USE) && (g_SysSts->SimResult[PAU_LTE18_S_INX] == SUCCESS))
				{
					g_PauCtrl[PAU_LTE18_S_INX].Amp_Ctrl.FwdAmpOnOff = ENABLE;
					g_PauCtrl[PAU_LTE18_S_INX].Amp_Ctrl.Flag.FwdAmpOnOff = SET;
					g_IRoSts->FwdAmpOnOff_Lte18_S = ENABLE;
					WriteEEprom(Bp_FwdAmpOnOff_Lte18_S, ENABLE);
					AttnUserCtrlBufferClear(PAU_LTE18_S_INX, SIM_ATTN_0DB);
				}
				if ((AmpUseFlagReturnFunc(PAU_LTE26_S_INX) == _USE) && (g_SysSts->SimResult[PAU_LTE26_S_INX] == SUCCESS))
				{
					g_PauCtrl[PAU_LTE26_S_INX].Amp_Ctrl.FwdAmpOnOff = ENABLE;
					g_PauCtrl[PAU_LTE26_S_INX].Amp_Ctrl.Flag.FwdAmpOnOff = SET;
					g_IRoSts->FwdAmpOnOff_Lte26_S = ENABLE;
					WriteEEprom(Bp_FwdAmpOnOff_Lte26_S, ENABLE);
					AttnUserCtrlBufferClear(PAU_LTE26_S_INX, SIM_ATTN_0DB);
				}

				if (GetiRoRcuType() == __MiBOS_IRO_MIMO) 
				{
					if ((AmpUseFlagReturnFunc(PAU_WLTE21_M_INX) == _USE) && (g_SysSts->SimResult[PAU_WLTE21_M_INX] == SUCCESS))
					{
						g_PauCtrl[PAU_WLTE21_M_INX].Amp_Ctrl.FwdAmpOnOff = ENABLE;
						g_PauCtrl[PAU_WLTE21_M_INX].Amp_Ctrl.Flag.FwdAmpOnOff = SET;
						g_IRoSts->FwdAmpOnOff_WLte21_M = ENABLE;
						WriteEEprom(Bp_FwdAmpOnOff_WLte21_M, ENABLE);
						AttnUserCtrlBufferClear(PAU_WLTE21_M_INX, SIM_ATTN_0DB);
					}
					if ((AmpUseFlagReturnFunc(PAU_LTE08_M_INX) == _USE) && (g_SysSts->SimResult[PAU_LTE08_M_INX] == SUCCESS))
					{
						g_PauCtrl[PAU_LTE08_M_INX].Amp_Ctrl.FwdAmpOnOff = ENABLE;
						g_PauCtrl[PAU_LTE08_M_INX].Amp_Ctrl.Flag.FwdAmpOnOff = SET;
						g_IRoSts->FwdAmpOnOff_Lte08_M = ENABLE;
						WriteEEprom(Bp_FwdAmpOnOff_Lte08_M, ENABLE);
						AttnUserCtrlBufferClear(PAU_LTE08_M_INX, SIM_ATTN_0DB);
					}
					if ((AmpUseFlagReturnFunc(PAU_LTE18_M_INX) == _USE) && (g_SysSts->SimResult[PAU_LTE18_M_INX] == SUCCESS))
					{
						g_PauCtrl[PAU_LTE18_M_INX].Amp_Ctrl.FwdAmpOnOff = ENABLE;
						g_PauCtrl[PAU_LTE18_M_INX].Amp_Ctrl.Flag.FwdAmpOnOff = SET;
						g_IRoSts->FwdAmpOnOff_Lte18_M = ENABLE;
						WriteEEprom(Bp_FwdAmpOnOff_Lte18_M, ENABLE);
						AttnUserCtrlBufferClear(PAU_LTE18_M_INX, SIM_ATTN_0DB);
					}
					if ((AmpUseFlagReturnFunc(PAU_LTE26_M_INX) == _USE) && (g_SysSts->SimResult[PAU_LTE26_M_INX] == SUCCESS))
					{
						g_PauCtrl[PAU_LTE26_M_INX].Amp_Ctrl.FwdAmpOnOff = ENABLE;
						g_PauCtrl[PAU_LTE26_M_INX].Amp_Ctrl.Flag.FwdAmpOnOff = SET;
						g_IRoSts->FwdAmpOnOff_Lte26_M = ENABLE;
						WriteEEprom(Bp_FwdAmpOnOff_Lte26_M, ENABLE);
						AttnUserCtrlBufferClear(PAU_LTE26_M_INX, SIM_ATTN_0DB);
					}				
				}


				if (g_SysSts->SimRetryCnt++ > SIM_RETRY_MAX)
				{
					g_SysSts->SimRetryCnt = SIM_RETRY_MAX+10;
					if ((Sim_Amp_Check(&g_SysSts->SimResult[0]) == TRUE) && (Sim_Attn_Check(&g_SysSts->SimResult[0], SIM_ATTN_0DB) == TRUE))		//0dB
					{
						g_IRoSts->SimState = SIM_STAT_FAIL_COMM;			//2016-11-14
							
						g_IRoSts->SimStart = FALSE;		// 종료 
						*Step = SIM_ENV_MEASURE_FAIL;			//All Fail
					}	
					else
					{
						*Step = SIM_PATH_AUTO_CHK;
					}				
				}
				else
				{
					*Step = SIM_PATH_AUTO_CHK;
				}
			}
			
			if (DebugCheckFunc(DEBUG_3TH_SIM, DEBUG_2ND_TX_ENABLE)) 
				fw_dbgf( D_COM_CK, VT_YELLOW "[%s]SimRetry[%d] Step[%s]\n" VT_END, Sim_Inx_str(SIM_PATH_AUTO_SET), g_SysSts->SimRetryCnt, Sim_Inx_str(*Step));					
		break;		

		case SIM_PATH_AUTO_CHK:
		{
			INT8U AmpOnChkOk = TRUE;
			INT8U AttMaxChkOk = TRUE;

			if (g_IRoSts->SimStart == FALSE)
			{
				*Step = SIM_ENV_MEASURE_FAIL_AMP_RECOVERY;	//SIM_CANCEL;
				SimDebug((char *)&g_IRoSts->SimDebugMsg[0], "Sim 동작 취소");
			}
			else
			{					
				g_IRoSts->SimState = SIM_STAT_PATH_AUTO_SET;

				for ( AmpInx = PAU_WLTE21_S_INX; AmpInx <= PAU_LTE26_S_INX; AmpInx++)
				{
					if (AmpUseFlagReturnFunc(AmpInx) == _USE)
					{
						if ((AmpOnOff[AmpInx] != ENABLE) && (g_SysSts->SimResult[i] == SUCCESS)) AmpOnChkOk = FALSE;
						if ((AttnVal[AmpInx] != SIM_ATTN_0DB) && (g_SysSts->SimResult[i] == SUCCESS)) AttMaxChkOk = FALSE;
					}
				}

				if (GetiRoRcuType() == __MiBOS_IRO_MIMO) 
				{
					for ( AmpInx = PAU_WLTE21_M_INX; AmpInx < PAU_MAX; AmpInx++)
					{
						if (AmpUseFlagReturnFunc(AmpInx) == _USE)
						{
							if ((AmpOnOff[AmpInx] != ENABLE) && (g_SysSts->SimResult[i] == SUCCESS)) AmpOnChkOk = FALSE;
							if ((AttnVal[AmpInx] != SIM_ATTN_0DB) && (g_SysSts->SimResult[i] == SUCCESS)) AttMaxChkOk = FALSE;
						}
					}				
				}
				
				if ((AmpOnChkOk == TRUE) && (AttMaxChkOk == TRUE))
				{
					*Step = SIM_PATH_AUTO_DELAY_SET;	//	SIM_ENV_MEASURE_SUCCESS;//;//
					g_SysSts->SimRetryCnt = 0;

					if (GetiRoRcuType() == __MiBOS_IRO_MIMO) 
					{
						SimDebug((char *)&g_IRoSts->SimDebugMsg[0], "Path Auto Set : ATT(/2),On/Off [%s:%d,%s][%s:%d,%s][%s:%d,%s][%s:%d,%s][%s:%d,%s][%s:%d,%s][%s:%d,%s][%s:%d,%s]", 
										Amp_str(PAU_WLTE21_S_INX), 		AttnVal[PAU_WLTE21_S_INX],  	OnOff_str(AmpOnOff[PAU_WLTE21_S_INX]),
										Amp_str(PAU_2G_LTE08_S_INX), 	AttnVal[PAU_2G_LTE08_S_INX],	OnOff_str(AmpOnOff[PAU_2G_LTE08_S_INX]),
										Amp_str(PAU_LTE18_S_INX), 		AttnVal[PAU_LTE18_S_INX], 	 	OnOff_str(AmpOnOff[PAU_LTE18_S_INX]),
										Amp_str(PAU_LTE26_S_INX), 		AttnVal[PAU_LTE26_S_INX], 	 	OnOff_str(AmpOnOff[PAU_LTE26_S_INX]),
										Amp_str(PAU_WLTE21_M_INX), 		AttnVal[PAU_WLTE21_M_INX],  	OnOff_str(AmpOnOff[PAU_WLTE21_M_INX]),
										Amp_str(PAU_LTE08_M_INX), 		AttnVal[PAU_LTE08_M_INX], 		OnOff_str(AmpOnOff[PAU_LTE08_M_INX]),
										Amp_str(PAU_LTE18_M_INX), 		AttnVal[PAU_LTE18_M_INX], 	 	OnOff_str(AmpOnOff[PAU_LTE18_M_INX]),
										Amp_str(PAU_LTE26_M_INX), 		AttnVal[PAU_LTE26_M_INX], 	 	OnOff_str(AmpOnOff[PAU_LTE26_M_INX]) );
					}
					else
					{
						SimDebug((char *)&g_IRoSts->SimDebugMsg[0], "Path Auto Set : ATT(/2),On/Off [%s:%d,%s][%s:%d,%s][%s:%d,%s][%s:%d,%s]", 
										Amp_str(PAU_WLTE21_S_INX), 		AttnVal[PAU_WLTE21_S_INX],  	OnOff_str(AmpOnOff[PAU_WLTE21_S_INX]),
										Amp_str(PAU_2G_LTE08_S_INX), 	AttnVal[PAU_2G_LTE08_S_INX],	OnOff_str(AmpOnOff[PAU_2G_LTE08_S_INX]),
										Amp_str(PAU_LTE18_S_INX), 		AttnVal[PAU_LTE18_S_INX], 	 	OnOff_str(AmpOnOff[PAU_LTE18_S_INX]),
										Amp_str(PAU_LTE26_S_INX), 		AttnVal[PAU_LTE26_S_INX], 	 	OnOff_str(AmpOnOff[PAU_LTE26_S_INX]) );
					}
				}
				else
				{
					*Step = SIM_PATH_AUTO_SET;
				}
			}
			
			if (DebugCheckFunc(DEBUG_3TH_SIM, DEBUG_2ND_TX_ENABLE)) 
			{
				fw_dbgf( D_COM_CK, VT_YELLOW "[%s]Amp[%d,%d,%d,%d,%d,%d,%d,%d], SimRetry[%d] Step[%s]\n" VT_END, Sim_Inx_str(SIM_PATH_AUTO_CHK),
									AmpOnOff[PAU_WLTE21_S_INX],AmpOnOff[PAU_2G_LTE08_S_INX],AmpOnOff[PAU_LTE18_S_INX],AmpOnOff[PAU_LTE26_S_INX], 
									AmpOnOff[PAU_WLTE21_M_INX],AmpOnOff[PAU_LTE08_M_INX],AmpOnOff[PAU_LTE18_M_INX],AmpOnOff[PAU_LTE26_M_INX], 
									g_SysSts->SimRetryCnt, Sim_Inx_str(*Step));	
				fw_dbgf( D_COM_CK, VT_YELLOW "[%s]Att[%d,%d,%d,%d,%d,%d,%d,%d], SimAttn[%d], SimRetry[%d] Step[%s]\n" VT_END, Sim_Inx_str(SIM_PATH_AUTO_CHK),
									AttnVal[PAU_WLTE21_S_INX],AttnVal[PAU_2G_LTE08_S_INX],AttnVal[PAU_LTE18_S_INX],AttnVal[PAU_LTE26_S_INX], 
									AttnVal[PAU_WLTE21_M_INX],AttnVal[PAU_LTE08_M_INX],AttnVal[PAU_LTE18_M_INX],AttnVal[PAU_LTE26_M_INX], 
									g_SysSts->SimAttn, g_SysSts->SimRetryCnt, Sim_Inx_str(*Step));	

			}								
		}
		break;		
#endif /* NEVER */


#if 1

		case SIM_PATH_AUTO_DELAY_SET:
			if (g_IRoSts->SimStart == FALSE)
			{
				*Step = SIM_ENV_MEASURE_FAIL_AMP_RECOVERY;	//SIM_CANCEL;
				SimDebug((char *)&g_IRoSts->SimDebugMsg[0], "Sim 동작 취소");
			}
			else
			{		
				g_IRoSts->SimState = SIM_STAT_DELAY_AUTO_SET;

				DelayAutoSetFunc(TRUE);
#ifdef NEVER
				DelayVal[PAU_WLTE21_S_INX]   = WORD(g_UpNodeSts->DelaySet_Lte21[0], g_UpNodeSts->DelaySet_Lte21[1]);
				DelayVal[PAU_2G_LTE08_S_INX] = WORD(g_UpNodeSts->DelaySet_Lte08[0], g_UpNodeSts->DelaySet_Lte08[1]);
				DelayVal[PAU_LTE18_S_INX] 	 = WORD(g_UpNodeSts->DelaySet_Lte18[0], g_UpNodeSts->DelaySet_Lte18[1]);
				DelayVal[PAU_LTE26_S_INX] 	 = WORD(g_UpNodeSts->DelaySet_Lte26[0], g_UpNodeSts->DelaySet_Lte26[1]);
			

				if ((AmpUseFlagReturnFunc(PAU_WLTE21_S_INX) == _USE) && (g_SysSts->SimResult[PAU_WLTE21_S_INX] == SUCCESS))
				{
					if ( (DelayVal[PAU_WLTE21_S_INX] >= SIM_AUTO_DELAY_LOW_LVL) && (DelayVal[PAU_WLTE21_S_INX] <= SIM_AUTO_DELAY_HIGH_LVL) )
					{
						for (i = 0; i < 2; i++) g_IRoSts->DelaySet_Lte21[i] = g_UpNodeSts->DelaySet_Lte21[i];
						for (i = 0; i < 2; i++) WriteEEprom(Bp_DelaySet_Lte21 + i, g_UpNodeSts->DelaySet_Lte21[i]);
					}
					else	//iRO User Ctrl
					{
						for (i = 0; i < 2; i++) g_IRoSts->DelaySet_Lte21[i] = ReadEEprom(Bp_DelaySet_Lte21 + i);
					}
					BitSet(g_SysSts->DelaySts.DelaySet_Path, _Lte21_S_Delay);
					if (g_IRoSts->Lte21MimoUse == _USE) BitSet(g_SysSts->DelaySts.DelaySet_Path, _Lte21_M_Delay);
				}
				if ((AmpUseFlagReturnFunc(PAU_2G_LTE08_S_INX) == _USE) && (g_SysSts->SimResult[PAU_2G_LTE08_S_INX] == SUCCESS))
				{
					if ( (DelayVal[PAU_2G_LTE08_S_INX] >= SIM_AUTO_DELAY_LOW_LVL) && (DelayVal[PAU_2G_LTE08_S_INX] <= SIM_AUTO_DELAY_HIGH_LVL) )
					{
						for (i = 0; i < 2; i++) g_IRoSts->DelaySet_Lte08[i] = g_UpNodeSts->DelaySet_Lte08[i];
						for (i = 0; i < 2; i++) WriteEEprom(Bp_DelaySet_Lte08 + i, g_UpNodeSts->DelaySet_Lte08[i]);
					}
					else	//iRO User Ctrl
					{
						for (i = 0; i < 2; i++) g_IRoSts->DelaySet_Lte08[i] = ReadEEprom(Bp_DelaySet_Lte08 + i);
					}				
					BitSet(g_SysSts->DelaySts.DelaySet_Path, _Lte08_S_Delay);
					if (g_IRoSts->Lte08MimoUse == _USE) BitSet(g_SysSts->DelaySts.DelaySet_Path, _Lte08_M_Delay);
				}
				if ((AmpUseFlagReturnFunc(PAU_LTE18_S_INX) == _USE) && (g_SysSts->SimResult[PAU_LTE18_S_INX] == SUCCESS))
				{
					if ( (DelayVal[PAU_LTE18_S_INX] >= SIM_AUTO_DELAY_LOW_LVL) && (DelayVal[PAU_LTE18_S_INX] <= SIM_AUTO_DELAY_HIGH_LVL) )
					{
						for (i = 0; i < 2; i++) g_IRoSts->DelaySet_Lte18[i] = g_UpNodeSts->DelaySet_Lte18[i];
						for (i = 0; i < 2; i++) WriteEEprom(Bp_DelaySet_Lte18 + i, g_UpNodeSts->DelaySet_Lte18[i]);
					}
					else	//iRO User Ctrl
					{
						for (i = 0; i < 2; i++) g_IRoSts->DelaySet_Lte18[i] = ReadEEprom(Bp_DelaySet_Lte18 + i);
					}					
					BitSet(g_SysSts->DelaySts.DelaySet_Path, _Lte18_S_Delay);
					if (g_IRoSts->Lte18MimoUse == _USE) BitSet(g_SysSts->DelaySts.DelaySet_Path, _Lte18_M_Delay);
				}
				if ((AmpUseFlagReturnFunc(PAU_LTE26_S_INX) == _USE) && (g_SysSts->SimResult[PAU_LTE26_S_INX] == SUCCESS))
				{
					if ( (DelayVal[PAU_LTE26_S_INX] >= SIM_AUTO_DELAY_LOW_LVL) && (DelayVal[PAU_LTE26_S_INX] <= SIM_AUTO_DELAY_HIGH_LVL) )
					{
						for (i = 0; i < 2; i++) g_IRoSts->DelaySet_Lte26[i] = g_UpNodeSts->DelaySet_Lte26[i];
						for (i = 0; i < 2; i++) WriteEEprom(Bp_DelaySet_Lte26 + i, g_UpNodeSts->DelaySet_Lte26[i]);
					}
					else	//iRO User Ctrl
					{
						for (i = 0; i < 2; i++) g_IRoSts->DelaySet_Lte26[i] = ReadEEprom(Bp_DelaySet_Lte26 + i);
					}					
					BitSet(g_SysSts->DelaySts.DelaySet_Path, _Lte26_S_Delay);
					if (g_IRoSts->Lte26MimoUse == _USE) BitSet(g_SysSts->DelaySts.DelaySet_Path, _Lte26_M_Delay);
				}
#endif /* NEVER */

				*Step = SIM_PATH_AUTO_DELAY_SET_WAIT;
				g_SysSts->SimRetryCnt = 0;

				SimDebug((char *)&g_IRoSts->SimDebugMsg[0], "Auto Delay : 설정(/100) [%s:%d][%s:%d][%s:%d][%s:%d]", 
								Amp_str(PAU_WLTE21_S_INX), 		WORD(g_UpNodeSts->DelaySet_Lte21[0], g_UpNodeSts->DelaySet_Lte21[1]),  	
								Amp_str(PAU_2G_LTE08_S_INX), 	WORD(g_UpNodeSts->DelaySet_Lte08[0], g_UpNodeSts->DelaySet_Lte08[1]),	
								Amp_str(PAU_LTE18_S_INX), 		WORD(g_UpNodeSts->DelaySet_Lte18[0], g_UpNodeSts->DelaySet_Lte18[1]), 	 	
								Amp_str(PAU_LTE26_S_INX), 		WORD(g_UpNodeSts->DelaySet_Lte26[0], g_UpNodeSts->DelaySet_Lte26[1]));	 	
			}
				
			if (DebugCheckFunc(DEBUG_3TH_SIM, DEBUG_2ND_TX_ENABLE)) 
				fw_dbgf( D_COM_CK, VT_YELLOW "[%s] Delay[%d,%d,%d,%d] Step[%s]\n" VT_END, Sim_Inx_str(SIM_PATH_AUTO_DELAY_SET), 
							DelayVal[PAU_WLTE21_S_INX], DelayVal[PAU_2G_LTE08_S_INX], DelayVal[PAU_LTE18_S_INX], DelayVal[PAU_LTE26_S_INX], Sim_Inx_str(*Step));					
		break;		

		case SIM_PATH_AUTO_DELAY_SET_WAIT:
		{
			if (g_IRoSts->SimStart == FALSE)
			{
				*Step = SIM_ENV_MEASURE_FAIL_AMP_RECOVERY;	//SIM_CANCEL;
				SimDebug((char *)&g_IRoSts->SimDebugMsg[0], "Sim 동작 취소");
			}
			else	
			{
				INT8U DelayChkOk = TRUE;
				g_IRoSts->SimState = SIM_STAT_DELAY_AUTO_SET;
				if (g_SysSts->SimRetryCnt++ > 5)
				{
					if ( (g_IRoSts->IRoAlm.DelayMeasreFail_Lte21_S == NORMAL) &&
						 (g_IRoSts->IRoAlm.DelayMeasreFail_Lte08_S == NORMAL) &&
						 (g_IRoSts->IRoAlm.DelayMeasreFail_Lte18_S == NORMAL) &&	
						 (g_IRoSts->IRoAlm.DelayMeasreFail_Lte26_S == NORMAL) )
					{	
						DelayChkOk = TRUE;
					}
					else
					{
						if (g_IRoSts->IRoAlm.DelayMeasreFail_Lte21_S != NORMAL) 
						{
							g_SysSts->SimResult[PAU_WLTE21_S_INX] = FAIL;
							g_SimReportSts[SIM_STR_INX_MAX].Result[PAU_WLTE21_S_INX].Delay = FAIL;						
						}
						if (g_IRoSts->IRoAlm.DelayMeasreFail_Lte08_S != NORMAL) 
						{
							g_SysSts->SimResult[PAU_2G_LTE08_S_INX] = FAIL;
							g_SimReportSts[SIM_STR_INX_MAX].Result[PAU_2G_LTE08_S_INX].Delay = FAIL;						
						}
						if (g_IRoSts->IRoAlm.DelayMeasreFail_Lte18_S != NORMAL) 
						{
							g_SysSts->SimResult[PAU_LTE18_S_INX] = FAIL;
							g_SimReportSts[SIM_STR_INX_MAX].Result[PAU_LTE18_S_INX].Delay = FAIL;						
						}					
						if (g_IRoSts->IRoAlm.DelayMeasreFail_Lte26_S != NORMAL) 
						{
							g_SysSts->SimResult[PAU_LTE26_S_INX] = FAIL;
							g_SimReportSts[SIM_STR_INX_MAX].Result[PAU_LTE26_S_INX].Delay = FAIL;						
						}
						
						DelayChkOk = FALSE;
					}
				}
				
				if (DelayChkOk == TRUE)
				{
					g_OduCtrl[DTU_SISO].TestPatternOnOff[PAU_WLTE21_S_INX] 	 = DISABLE;
					g_OduCtrl[DTU_SISO].TestPatternOnOff[PAU_2G_LTE08_S_INX] = DISABLE;
					g_OduCtrl[DTU_SISO].TestPatternOnOff[PAU_LTE18_S_INX] 	 = DISABLE;
					g_OduCtrl[DTU_SISO].TestPatternOnOff[PAU_LTE26_S_INX] 	 = DISABLE;
					g_OduCtrl[DTU_SISO].Flag.TestPatternOnOff = SET;

					if (GetiRoRcuType() == __MiBOS_IRO_MIMO) 
					{
						g_OduCtrl[DTU_MIMO].TestPatternOnOff[PAU_WLTE21_M_INX] 	 = DISABLE;
						g_OduCtrl[DTU_MIMO].TestPatternOnOff[PAU_LTE08_M_INX] 	 = DISABLE;
						g_OduCtrl[DTU_MIMO].TestPatternOnOff[PAU_LTE18_M_INX] 	 = DISABLE;
						g_OduCtrl[DTU_MIMO].TestPatternOnOff[PAU_LTE26_M_INX] 	 = DISABLE;
						g_OduCtrl[DTU_MIMO].Flag.TestPatternOnOff = SET;
					}
				
					*Step = SIM_ENV_MEASURE_SUCCESS;
					g_IRoSts->SimStart = FALSE;
					g_SysSts->SimRetryCnt = 0;
				}
				else
				{
					*Step = SIM_ENV_MEASURE_FAIL_AMP_RECOVERY;
				}
			}
			
			if (DebugCheckFunc(DEBUG_3TH_SIM, DEBUG_2ND_TX_ENABLE)) 
			{
				fw_dbgf( D_COM_CK, VT_CYAN "[%s] Delay Alm[%d,%d,%d,%d], SimRetry[%d] Step[%s]\n" VT_END, Sim_Inx_str(SIM_PATH_AUTO_DELAY_SET_WAIT),
									g_IRoSts->IRoAlm.DelayMeasreFail_Lte21_S, g_IRoSts->IRoAlm.DelayMeasreFail_Lte08_S,
									g_IRoSts->IRoAlm.DelayMeasreFail_Lte18_S, g_IRoSts->IRoAlm.DelayMeasreFail_Lte26_S,
									g_SysSts->SimRetryCnt, Sim_Inx_str(*Step));	
			}								
		}
		break;		
#endif /* NEVER */


		case SIM_ENV_MEASURE_SUCCESS:
			//if (g_IRoSts->SimStart == FALSE)
			//{
			//	*Step = SIM_CANCEL;
			//	SimDebug((char *)&g_IRoSts->SimDebugMsg[0], "Sim 동작 취소");
			//}
			//else
			{		
				g_IRoSts->SimState = SIM_STAT_SUCCESS;
				if (g_SysSts->SimRetryCnt++ > 60)		//test 원복 해야함 .60)					//60Sec
				{
					g_SysSts->SimRetryCnt = 0;
					g_IRoSts->SimStart = FALSE;
					*Step = SIM_INIT;
				}

				if((SimIsKey5Pushed(1)) || (g_IRoSts->SimStart == TRUE))
				{
					KeySts = SimReadKey5Buffer();

					if ((KeySts == keySIM) || (g_IRoSts->SimStart == TRUE))
					{
						g_IRoSts->SimStart = TRUE;		//2016-11-21
					
						*Step = SIM_INIT;
						g_SysSts->SimLedTimeLmt = Time100mSec*5;		// 500m초단위 점멸. 
						g_IRoSts->SimState = SIM_STAT_IDLE;
					}
				}
				

				//semgrep

				SimDebug((char *)&g_IRoSts->SimDebugMsg[0], "Sim 동작 완료" );
			}

			if (DebugCheckFunc(DEBUG_3TH_SIM, DEBUG_2ND_TX_ENABLE)) 
				fw_dbgf( D_COM_CK, VT_YELLOW "[%s]SimRetry[%d] Step[%s]\n" VT_END, Sim_Inx_str(SIM_ENV_MEASURE_SUCCESS),g_SysSts->SimRetryCnt, Sim_Inx_str(*Step));	

		break;


		case SIM_CANCEL:
		{
			g_IRoSts->SimState = SIM_STAT_CANCEL;

			if((SimIsKey5Pushed(1)) || (g_IRoSts->SimStart == TRUE))
			{
				KeySts = SimReadKey5Buffer();

				if ((KeySts == keySIM) || (g_IRoSts->SimStart == TRUE))
				{
					g_IRoSts->SimStart = TRUE;		//2016-11-21
				
					*Step = SIM_INIT;
					g_SysSts->SimLedTimeLmt = Time100mSec*5;		// 500m초단위 점멸. 
					g_IRoSts->SimState = SIM_STAT_IDLE;
				}
			}
			else
			{
				SimDebug((char *)&g_IRoSts->SimDebugMsg[0], "Sim 동작 취소");
			}
			
			if (DebugCheckFunc(DEBUG_3TH_SIM, DEBUG_2ND_TX_ENABLE)) 
				fw_dbgf( D_COM_CK, VT_YELLOW "[%s]KeySts[%d], DoorOpen[%d], Step[%s]\n" VT_END, Sim_Inx_str(SIM_CANCEL),KeySts, g_IRoSts->IRoAlm.DoorOpen, Sim_Inx_str(*Step));					
		}
		break;		

		case SIM_INIT_ERROR:
		{
			g_IRoSts->SimState = SIM_STAT_IDLE_ERROR;
			if((SimIsKey5Pushed(1)) || (g_IRoSts->SimStart == TRUE))
			{
				KeySts = SimReadKey5Buffer();

				if ((KeySts == keySIM) || (g_IRoSts->SimStart == TRUE))
				{
					g_IRoSts->SimStart = TRUE;		//2016-11-21
				
					*Step = SIM_INIT;
					g_SysSts->SimLedTimeLmt = Time100mSec*5;		// 500m초단위 점멸. 
					g_IRoSts->SimState = SIM_STAT_IDLE;
				}
			}
			
			if (DebugCheckFunc(DEBUG_3TH_SIM, DEBUG_2ND_TX_ENABLE)) 
				fw_dbgf( D_COM_CK, VT_YELLOW "[%s]KeySts[%d], DoorOpen[%d], Step[%s]\n" VT_END, Sim_Inx_str(SIM_INIT_ERROR),KeySts, g_IRoSts->IRoAlm.DoorOpen, Sim_Inx_str(*Step));					
		}
		break;		
		
	}
}

///////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////

#if 1
///////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////
//AUTO DELAY SET
#define DELAY_SET_AUTO_CNT			3	//60			// 1MIN = 1Sec * 60
#define DELAY_SET_AUTO_CTRL_CNT		60			// 1MIN = 1Sec * 60

void DelayAutoSetFunc(INT8U SimResultChk)
{
	INT16U DelayVal[PAU_MAX] = {0,};
	INT8U  SimResult[PAU_MAX] = {0,};
	INT8U  i = 0;
	INT8U  MhsInx = 0;
	INT16U DelayChkCnt = 0;
	
	ST_SubIDStr ID;	
	
	memcpy((INT8U *)&ID.Data[0], (INT8U *)&g_SysSts->SysSubID.Data[0], 3);
	SysSubid_Vaild_Check(&ID);

	if (DebugCheckFunc(DEBUG_3TH_AUTO_DELAY_SET, DEBUG_2ND_TX_ENABLE)) 
	{
		fw_dbgf( D_ERR, VT_GREEN  "QSHS_QHUB[%d]\n" VT_END, ID.QSHS_QHUB);
		fw_dbgf( D_ERR, VT_YELLOW "QSHS_QHUB_ID[%d]\n" VT_END, ID.QSHS_QHUB_ID);
		fw_dbgf( D_ERR, VT_YELLOW "DelaySetAutoCnt[%d,%d,%d,%d], [%d,%d]\n" VT_END, 
					g_SysSts->DelaySts.DelaySetAutoCnt[PAU_WLTE21_S_INX]  ,
					g_SysSts->DelaySts.DelaySetAutoCnt[PAU_2G_LTE08_S_INX],
					g_SysSts->DelaySts.DelaySetAutoCnt[PAU_LTE18_S_INX] 	 ,
					g_SysSts->DelaySts.DelaySetAutoCnt[PAU_LTE26_S_INX],
					SimResultChk, g_SysSts->SimStep);
		fw_dbgf( D_ERR, VT_YELLOW "DelaySetAutoLmt[%d] CNT[%d]\n" VT_END, g_SysSts->DelaySts.DelaySetAutoLmt, g_SysSts->DelaySts.DelaySetAutoLmtCnt);
	}
	
	if ( (g_SysSts->OduSts.QroInitIdSetSetp < QRO_ID_INIT_SET_DIGBD_ID_JOINT_RCU_ID_SEND) ||
	     ((SimResultChk == FALSE) && (g_SysSts->SimStep != SIM_INIT)) )
	{
		g_SysSts->DelaySts.DelaySetAutoCnt[PAU_WLTE21_S_INX]   	= 0;
		g_SysSts->DelaySts.DelaySetAutoCnt[PAU_2G_LTE08_S_INX] 	= 0;
		g_SysSts->DelaySts.DelaySetAutoCnt[PAU_LTE18_S_INX]  	= 0;
		g_SysSts->DelaySts.DelaySetAutoCnt[PAU_LTE26_S_INX] 	= 0;
		return ;
	}

	if (SimResultChk == TRUE)
	{
		if (g_SysSts->SimStep == SIM_PATH_AUTO_DELAY_SET)	//((g_SysSts->SimStep == SIM_PATH_AUTO_DELAY_SET) || (g_SysSts->SimStep == SIM_PATH_AUTO_DELAY_SET_WAIT))
		{
			DelayChkCnt = 0;
		}
		else
		{
			DelayChkCnt = g_SysSts->DelaySts.DelaySetAutoLmt;//DELAY_SET_AUTO_CNT;
			
		}
	}
	else DelayChkCnt = g_SysSts->DelaySts.DelaySetAutoLmt;// = DELAY_SET_AUTO_CNT;

	if (g_SysSts->DelaySts.DelaySetAutoLmt >= DELAY_SET_AUTO_CTRL_CNT)
	{
		if (g_SysSts->DelaySts.DelaySetAutoLmtCnt++ > DELAY_SET_AUTO_CTRL_CNT) 
		{
			g_SysSts->DelaySts.DelaySetAutoLmt = DELAY_SET_AUTO_CNT;

			g_SysSts->DelaySts.DelaySetAutoLmtCnt = 0;
		}
	}
	else g_SysSts->DelaySts.DelaySetAutoLmtCnt = 0;

	

	if (AmhsConnectionRo((ST_SubIDStr *)&g_SysSts->SysSubID) == TRUE)	//2016-01-28
	{
		if ( ((ID.QSHS_QHUB >= 0x01) && (ID.QSHS_QHUB <= QSHS_BR_MAX)) &&	//QASHS-RO
		          ( ((ID.QSHS_QHUB_ID >= 0x01) && (ID.QSHS_QHUB_ID <= QSHS_QHUB_MAX)) || 
		            ((ID.QSHS_QHUB_ID >= 0x09) && (ID.QSHS_QHUB_ID <= (0x09 + QSHS_QHUB_MAX))) ) )
		{
			if ((ID.QSHS_QHUB_ID >= 0x01) && (ID.QSHS_QHUB_ID <= QSHS_QHUB_MAX))
			{
				MhsInx = ID.QSHS_QHUB_ID - 1;		// 0~2
				//ShsInx = ID.QSHS_QHUB - 1;			// 0~7
			}
			else if ((ID.QSHS_QHUB_ID >= 0x09) && (ID.QSHS_QHUB_ID <= (0x09 + QSHS_QHUB_MAX)))
			{
				MhsInx = ID.QSHS_QHUB_ID - 0x09;	// 0~2
				//ShsInx = ID.QSHS_QHUB - 1;			// 0~7
			}		
			
			if ( (g_IRoSts->iTreeSts.QEMHSSts == TREE_LINKFAIL) ||
				 (g_IRoSts->iTreeSts.QMHSSts == TREE_LINKFAIL)  ||
				 (g_IRoSts->iTreeSts.QSHS_QHUBSts[MhsInx].QSHS_HUB.Sts == TREE_LINKFAIL) )
			{
				g_SysSts->DelaySts.DelaySetAutoCnt[PAU_WLTE21_S_INX]   	= 0;
				g_SysSts->DelaySts.DelaySetAutoCnt[PAU_2G_LTE08_S_INX] 	= 0;
				g_SysSts->DelaySts.DelaySetAutoCnt[PAU_LTE18_S_INX]  	= 0;
				g_SysSts->DelaySts.DelaySetAutoCnt[PAU_LTE26_S_INX] 	= 0;
			}
		}
		else	//iMHS
		{

			if ( (g_IRoSts->iTreeSts.QEMHSSts == TREE_LINKFAIL) ||
				 (g_IRoSts->iTreeSts.QMHSSts == TREE_LINKFAIL) )
			{
				g_SysSts->DelaySts.DelaySetAutoCnt[PAU_WLTE21_S_INX]   	= 0;
				g_SysSts->DelaySts.DelaySetAutoCnt[PAU_2G_LTE08_S_INX] 	= 0;
				g_SysSts->DelaySts.DelaySetAutoCnt[PAU_LTE18_S_INX]  	= 0;
				g_SysSts->DelaySts.DelaySetAutoCnt[PAU_LTE26_S_INX] 	= 0;
			}
		}
	}


	//if (g_SysSts->DelaySts.DelaySetAutoCnt++ > DelayChkCnt)	//DELAY_SET_AUTO_CNT)
	{

		DelayVal[PAU_WLTE21_S_INX]   = WORD(g_UpNodeSts->DelaySet_Lte21[0], g_UpNodeSts->DelaySet_Lte21[1]);
		DelayVal[PAU_2G_LTE08_S_INX] = WORD(g_UpNodeSts->DelaySet_Lte08[0], g_UpNodeSts->DelaySet_Lte08[1]);
		DelayVal[PAU_LTE18_S_INX] 	 = WORD(g_UpNodeSts->DelaySet_Lte18[0], g_UpNodeSts->DelaySet_Lte18[1]);
		DelayVal[PAU_LTE26_S_INX] 	 = WORD(g_UpNodeSts->DelaySet_Lte26[0], g_UpNodeSts->DelaySet_Lte26[1]);

		if (SimResultChk == TRUE)
		{
			SimResult[PAU_WLTE21_S_INX]   	= g_SysSts->SimResult[PAU_WLTE21_S_INX];
			SimResult[PAU_2G_LTE08_S_INX] 	= g_SysSts->SimResult[PAU_2G_LTE08_S_INX];
			SimResult[PAU_LTE18_S_INX] 	 	= g_SysSts->SimResult[PAU_LTE18_S_INX];
			SimResult[PAU_LTE26_S_INX] 	 	= g_SysSts->SimResult[PAU_LTE26_S_INX];
		}
		else
		{
			SimResult[PAU_WLTE21_S_INX]   	= SUCCESS;
			SimResult[PAU_2G_LTE08_S_INX] 	= SUCCESS;
			SimResult[PAU_LTE18_S_INX] 	 	= SUCCESS;
			SimResult[PAU_LTE26_S_INX] 	 	= SUCCESS;
		}

		if ( ((AmpUseFlagReturnFunc(PAU_WLTE21_S_INX) == _USE) || (AmpUseFlagReturnFunc(PAU_WLTE21_M_INX) == _USE)) && (SimResult[PAU_WLTE21_S_INX] == SUCCESS))
		{
			if (memcmp((char *)&g_UpNodeSts->CurrDelaySet_Lte21[0], (char *)&g_UpNodeSts->DelaySet_Lte21[0], 2) != 0)		// 틀리면 
			{
				memcpy((INT8U *)&g_UpNodeSts->CurrDelaySet_Lte21[0], (INT8U *)&g_UpNodeSts->DelaySet_Lte21[0], 2);
				g_SysSts->DelaySts.DelaySetAutoCnt[PAU_WLTE21_S_INX] = 0;		//Clear
			}
			else	//같은 경우 
			{
				if (g_SysSts->DelaySts.DelaySetAutoCnt[PAU_WLTE21_S_INX]++ > DelayChkCnt)	//DELAY_SET_AUTO_CNT)
				{
					g_SysSts->DelaySts.DelaySetAutoCnt[PAU_WLTE21_S_INX] = DelayChkCnt+1;		

					if(memcmp((char *)&g_IRoSts->DelaySet_Lte21[0], (char *)&g_UpNodeSts->DelaySet_Lte21[0], 2) != 0)	//0이면 같은 값.
					{
						if ( (DelayVal[PAU_WLTE21_S_INX] >= SIM_AUTO_DELAY_LOW_LVL) && (DelayVal[PAU_WLTE21_S_INX] <= SIM_AUTO_DELAY_HIGH_LVL) )
						{
							for (i = 0; i < 2; i++) g_IRoSts->DelaySet_Lte21[i] = g_UpNodeSts->DelaySet_Lte21[i];
							for (i = 0; i < 2; i++) WriteEEprom(Bp_DelaySet_Lte21 + i, g_UpNodeSts->DelaySet_Lte21[i]);
							g_SysSts->DelaySts.DelaySetAutoCnt[PAU_WLTE21_S_INX] = 0;		//Clear
						}
						else	//iRO User Ctrl
						{
							for (i = 0; i < 2; i++) g_IRoSts->DelaySet_Lte21[i] = ReadEEprom(Bp_DelaySet_Lte21 + i);
							g_SysSts->DelaySts.DelaySetAutoCnt[PAU_WLTE21_S_INX] = 0;		//Clear
						}
						BitSet(g_SysSts->DelaySts.DelaySet_Path, _Lte21_S_Delay);
						if (g_IRoSts->Lte21MimoUse == _USE) BitSet(g_SysSts->DelaySts.DelaySet_Path, _Lte21_M_Delay);
					}
					else
					{
						g_SysSts->DelaySts.DelaySetAutoCnt[PAU_WLTE21_S_INX] = 0;		//Clear
					}	
				}
			}
		}
		else
		{
			g_SysSts->DelaySts.DelaySetAutoCnt[PAU_WLTE21_S_INX] = 0;		//Clear
		}	

		if ( ((AmpUseFlagReturnFunc(PAU_2G_LTE08_S_INX) == _USE) || (AmpUseFlagReturnFunc(PAU_LTE08_M_INX) == _USE)) && (SimResult[PAU_2G_LTE08_S_INX] == SUCCESS))
		{
			if (memcmp((char *)&g_UpNodeSts->CurrDelaySet_Lte08[0], (char *)&g_UpNodeSts->DelaySet_Lte08[0], 2) != 0)		// 틀리면 
			{
				memcpy((INT8U *)&g_UpNodeSts->CurrDelaySet_Lte08[0], (INT8U *)&g_UpNodeSts->DelaySet_Lte08[0], 2);
				g_SysSts->DelaySts.DelaySetAutoCnt[PAU_2G_LTE08_S_INX] = 0;		//Clear
			}
			else	//같은 경우 
			{
				if (g_SysSts->DelaySts.DelaySetAutoCnt[PAU_2G_LTE08_S_INX]++ > DelayChkCnt)	//DELAY_SET_AUTO_CNT)
				{
					g_SysSts->DelaySts.DelaySetAutoCnt[PAU_2G_LTE08_S_INX] = DelayChkCnt+1;		

					if(memcmp((char *)&g_IRoSts->DelaySet_Lte08[0], (char *)&g_UpNodeSts->DelaySet_Lte08[0], 2) != 0)	//0이면 같은 값.
					{
						if ( (DelayVal[PAU_2G_LTE08_S_INX] >= SIM_AUTO_DELAY_LOW_LVL) && (DelayVal[PAU_2G_LTE08_S_INX] <= SIM_AUTO_DELAY_HIGH_LVL) )
						{
							for (i = 0; i < 2; i++) g_IRoSts->DelaySet_Lte08[i] = g_UpNodeSts->DelaySet_Lte08[i];
							for (i = 0; i < 2; i++) WriteEEprom(Bp_DelaySet_Lte08 + i, g_UpNodeSts->DelaySet_Lte08[i]);
							g_SysSts->DelaySts.DelaySetAutoCnt[PAU_2G_LTE08_S_INX] = 0;		//Clear
						}
						else	//iRO User Ctrl
						{
							for (i = 0; i < 2; i++) g_IRoSts->DelaySet_Lte08[i] = ReadEEprom(Bp_DelaySet_Lte08 + i);
							g_SysSts->DelaySts.DelaySetAutoCnt[PAU_2G_LTE08_S_INX] = 0;		//Clear
						}				
						BitSet(g_SysSts->DelaySts.DelaySet_Path, _Lte08_S_Delay);
						if (g_IRoSts->Lte08MimoUse == _USE) BitSet(g_SysSts->DelaySts.DelaySet_Path, _Lte08_M_Delay);
					}
					else
					{
						g_SysSts->DelaySts.DelaySetAutoCnt[PAU_2G_LTE08_S_INX] = 0;		//Clear
					}	
				}
			}
		}
		else
		{
			g_SysSts->DelaySts.DelaySetAutoCnt[PAU_2G_LTE08_S_INX] = 0;		//Clear
		}	

		if ( ((AmpUseFlagReturnFunc(PAU_LTE18_S_INX) == _USE) || (AmpUseFlagReturnFunc(PAU_LTE18_M_INX) == _USE)) && (SimResult[PAU_LTE18_S_INX] == SUCCESS))
		{
			if (memcmp((char *)&g_UpNodeSts->CurrDelaySet_Lte18[0], (char *)&g_UpNodeSts->DelaySet_Lte18[0], 2) != 0)		// 틀리면 
			{
				memcpy((INT8U *)&g_UpNodeSts->CurrDelaySet_Lte18[0], (INT8U *)&g_UpNodeSts->DelaySet_Lte18[0], 2);
				g_SysSts->DelaySts.DelaySetAutoCnt[PAU_LTE18_S_INX] = 0;		//Clear
			}
			else	//같은 경우 
			{
				if (g_SysSts->DelaySts.DelaySetAutoCnt[PAU_LTE18_S_INX]++ > DelayChkCnt)	//DELAY_SET_AUTO_CNT)
				{
					g_SysSts->DelaySts.DelaySetAutoCnt[PAU_LTE18_S_INX] = DelayChkCnt+1;		

					if(memcmp((char *)&g_IRoSts->DelaySet_Lte18[0], (char *)&g_UpNodeSts->DelaySet_Lte18[0], 2) != 0)	//0이면 같은 값.
					{
						if ( (DelayVal[PAU_LTE18_S_INX] >= SIM_AUTO_DELAY_LOW_LVL) && (DelayVal[PAU_LTE18_S_INX] <= SIM_AUTO_DELAY_HIGH_LVL) )
						{
							for (i = 0; i < 2; i++) g_IRoSts->DelaySet_Lte18[i] = g_UpNodeSts->DelaySet_Lte18[i];
							for (i = 0; i < 2; i++) WriteEEprom(Bp_DelaySet_Lte18 + i, g_UpNodeSts->DelaySet_Lte18[i]);
							g_SysSts->DelaySts.DelaySetAutoCnt[PAU_LTE18_S_INX] = 0;		//Clear
						}
						else	//iRO User Ctrl
						{
							for (i = 0; i < 2; i++) g_IRoSts->DelaySet_Lte18[i] = ReadEEprom(Bp_DelaySet_Lte18 + i);
							g_SysSts->DelaySts.DelaySetAutoCnt[PAU_LTE18_S_INX] = 0;		//Clear
						}
						BitSet(g_SysSts->DelaySts.DelaySet_Path, _Lte18_S_Delay);
						if (g_IRoSts->Lte18MimoUse == _USE) BitSet(g_SysSts->DelaySts.DelaySet_Path, _Lte18_M_Delay);
					}
					else
					{
						g_SysSts->DelaySts.DelaySetAutoCnt[PAU_LTE18_S_INX] = 0;		//Clear
					}	
				}
			}
		}
		else
		{
			g_SysSts->DelaySts.DelaySetAutoCnt[PAU_LTE18_S_INX] = 0;		//Clear
		}	


		if ( ((AmpUseFlagReturnFunc(PAU_LTE26_S_INX) == _USE) || (AmpUseFlagReturnFunc(PAU_LTE26_M_INX) == _USE)) && (SimResult[PAU_LTE26_S_INX] == SUCCESS))
		{
			if (memcmp((char *)&g_UpNodeSts->CurrDelaySet_Lte26[0], (char *)&g_UpNodeSts->DelaySet_Lte26[0], 2) != 0)		// 틀리면 
			{
				memcpy((INT8U *)&g_UpNodeSts->CurrDelaySet_Lte26[0], (INT8U *)&g_UpNodeSts->DelaySet_Lte26[0], 2);
				g_SysSts->DelaySts.DelaySetAutoCnt[PAU_LTE26_S_INX] = 0;		//Clear
			}
			else	//같은 경우 
			{
				if (g_SysSts->DelaySts.DelaySetAutoCnt[PAU_LTE26_S_INX]++ > DelayChkCnt)	//DELAY_SET_AUTO_CNT)
				{
					g_SysSts->DelaySts.DelaySetAutoCnt[PAU_LTE26_S_INX] = DelayChkCnt+1;		

					if(memcmp((char *)&g_IRoSts->DelaySet_Lte26[0], (char *)&g_UpNodeSts->DelaySet_Lte26[0], 2) != 0)	//0이면 같은 값.
					{
						if ( (DelayVal[PAU_LTE26_S_INX] >= SIM_AUTO_DELAY_LOW_LVL) && (DelayVal[PAU_LTE26_S_INX] <= SIM_AUTO_DELAY_HIGH_LVL) )
						{
							for (i = 0; i < 2; i++) g_IRoSts->DelaySet_Lte26[i] = g_UpNodeSts->DelaySet_Lte26[i];
							for (i = 0; i < 2; i++) WriteEEprom(Bp_DelaySet_Lte26 + i, g_UpNodeSts->DelaySet_Lte26[i]);
							g_SysSts->DelaySts.DelaySetAutoCnt[PAU_LTE26_S_INX] = 0;		//Clear
						}
						else	//iRO User Ctrl
						{
							for (i = 0; i < 2; i++) g_IRoSts->DelaySet_Lte26[i] = ReadEEprom(Bp_DelaySet_Lte26 + i);
							g_SysSts->DelaySts.DelaySetAutoCnt[PAU_LTE26_S_INX] = 0;		//Clear
						}
						BitSet(g_SysSts->DelaySts.DelaySet_Path, _Lte26_S_Delay);
						if (g_IRoSts->Lte26MimoUse == _USE) BitSet(g_SysSts->DelaySts.DelaySet_Path, _Lte26_M_Delay);
					}
					else
					{
						g_SysSts->DelaySts.DelaySetAutoCnt[PAU_LTE26_S_INX] = 0;		//Clear
					}	
				}
			}
		}
		else
		{
			g_SysSts->DelaySts.DelaySetAutoCnt[PAU_LTE26_S_INX] = 0;		//Clear
		}	
	}
}
///////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////
#endif /* NEVER */

#if 0
///////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////
//AUTO DELAY SET
#define DELAY_SET_AUTO_CNT		60			// 1MIN = 1Sec * 60

void DelayAutoSetFunc(INT8U SimResultChk)
{
	INT16U DelayVal[PAU_MAX] = {0,};
	INT8U  SimResult[PAU_MAX] = {0,};
	INT8U  i = 0;
	INT8U  MhsInx = 0;
	INT16U DelayChkCnt = 0;
	
	ST_SubIDStr ID;	
	
	memcpy((INT8U *)&ID.Data[0], (INT8U *)&g_SysSts->SysSubID.Data[0], 3);
	SysSubid_Vaild_Check(&ID);

	if (DebugCheckFunc(DEBUG_3TH_AUTO_DELAY_SET, DEBUG_2ND_TX_ENABLE)) 
	{
		fw_dbgf( D_ERR, VT_GREEN  "QSHS_QHUB[%d]\n" VT_END, ID.QSHS_QHUB);
		fw_dbgf( D_ERR, VT_YELLOW "QSHS_QHUB_ID[%d]\n" VT_END, ID.QSHS_QHUB_ID);
		fw_dbgf( D_ERR, VT_YELLOW "DelaySetAutoCnt[%d,%d,%d,%d]\n" VT_END, 
					g_SysSts->DelaySts.DelaySetAutoCnt[PAU_WLTE21_S_INX]  ,
					g_SysSts->DelaySts.DelaySetAutoCnt[PAU_2G_LTE08_S_INX],
					g_SysSts->DelaySts.DelaySetAutoCnt[PAU_LTE18_S_INX] 	 ,
					g_SysSts->DelaySts.DelaySetAutoCnt[PAU_LTE26_S_INX]);
	}
	
	if (g_SysSts->OduSts.QroInitIdSetSetp < QRO_ID_INIT_SET_DIGBD_ID_JOINT_RCU_ID_SEND)
	{
		g_SysSts->DelaySts.DelaySetAutoCnt[PAU_WLTE21_S_INX]   	= 0;
		g_SysSts->DelaySts.DelaySetAutoCnt[PAU_2G_LTE08_S_INX] 	= 0;
		g_SysSts->DelaySts.DelaySetAutoCnt[PAU_LTE18_S_INX]  	= 0;
		g_SysSts->DelaySts.DelaySetAutoCnt[PAU_LTE26_S_INX] 	= 0;
		return ;
	}

	if (SimResultChk == TRUE)
	{
		if (g_SysSts->SimStep == SIM_PATH_AUTO_DELAY_SET)	//((g_SysSts->SimStep == SIM_PATH_AUTO_DELAY_SET) || (g_SysSts->SimStep == SIM_PATH_AUTO_DELAY_SET_WAIT))
		{
			DelayChkCnt = 0;
		}
		else DelayChkCnt = DELAY_SET_AUTO_CNT;
	}
	else DelayChkCnt = DELAY_SET_AUTO_CNT;

	if (AmhsConnectionRo((ST_SubIDStr *)&g_SysSts->SysSubID) == TRUE)	//2016-01-28
	{
		if ( ((ID.QSHS_QHUB >= 0x01) && (ID.QSHS_QHUB <= QSHS_BR_MAX)) &&	//QASHS-RO
		          ( ((ID.QSHS_QHUB_ID >= 0x01) && (ID.QSHS_QHUB_ID <= QSHS_QHUB_MAX)) || 
		            ((ID.QSHS_QHUB_ID >= 0x09) && (ID.QSHS_QHUB_ID <= (0x09 + QSHS_QHUB_MAX))) ) )
		{
			if ((ID.QSHS_QHUB_ID >= 0x01) && (ID.QSHS_QHUB_ID <= QSHS_QHUB_MAX))
			{
				MhsInx = ID.QSHS_QHUB_ID - 1;		// 0~2
				//ShsInx = ID.QSHS_QHUB - 1;			// 0~7
			}
			else if ((ID.QSHS_QHUB_ID >= 0x09) && (ID.QSHS_QHUB_ID <= (0x09 + QSHS_QHUB_MAX)))
			{
				MhsInx = ID.QSHS_QHUB_ID - 0x09;	// 0~2
				//ShsInx = ID.QSHS_QHUB - 1;			// 0~7
			}		
			
			if ( (g_IRoSts->iTreeSts.QEMHSSts == TREE_LINKFAIL) ||
				 (g_IRoSts->iTreeSts.QMHSSts == TREE_LINKFAIL)  ||
				 (g_IRoSts->iTreeSts.QSHS_QHUBSts[MhsInx].QSHS_HUB.Sts == TREE_LINKFAIL) )
			{
				g_SysSts->DelaySts.DelaySetAutoCnt[PAU_WLTE21_S_INX]   	= 0;
				g_SysSts->DelaySts.DelaySetAutoCnt[PAU_2G_LTE08_S_INX] 	= 0;
				g_SysSts->DelaySts.DelaySetAutoCnt[PAU_LTE18_S_INX]  	= 0;
				g_SysSts->DelaySts.DelaySetAutoCnt[PAU_LTE26_S_INX] 	= 0;
			}
		}
		else	//iMHS
		{

			if ( (g_IRoSts->iTreeSts.QEMHSSts == TREE_LINKFAIL) ||
				 (g_IRoSts->iTreeSts.QMHSSts == TREE_LINKFAIL) )
			{
				g_SysSts->DelaySts.DelaySetAutoCnt[PAU_WLTE21_S_INX]   	= 0;
				g_SysSts->DelaySts.DelaySetAutoCnt[PAU_2G_LTE08_S_INX] 	= 0;
				g_SysSts->DelaySts.DelaySetAutoCnt[PAU_LTE18_S_INX]  	= 0;
				g_SysSts->DelaySts.DelaySetAutoCnt[PAU_LTE26_S_INX] 	= 0;
			}
		}
	}


	//if (g_SysSts->DelaySts.DelaySetAutoCnt++ > DelayChkCnt)	//DELAY_SET_AUTO_CNT)
	{

		DelayVal[PAU_WLTE21_S_INX]   = WORD(g_UpNodeSts->DelaySet_Lte21[0], g_UpNodeSts->DelaySet_Lte21[1]);
		DelayVal[PAU_2G_LTE08_S_INX] = WORD(g_UpNodeSts->DelaySet_Lte08[0], g_UpNodeSts->DelaySet_Lte08[1]);
		DelayVal[PAU_LTE18_S_INX] 	 = WORD(g_UpNodeSts->DelaySet_Lte18[0], g_UpNodeSts->DelaySet_Lte18[1]);
		DelayVal[PAU_LTE26_S_INX] 	 = WORD(g_UpNodeSts->DelaySet_Lte26[0], g_UpNodeSts->DelaySet_Lte26[1]);

		if (SimResultChk == TRUE)
		{
			SimResult[PAU_WLTE21_S_INX]   	= g_SysSts->SimResult[PAU_WLTE21_S_INX];
			SimResult[PAU_2G_LTE08_S_INX] 	= g_SysSts->SimResult[PAU_2G_LTE08_S_INX];
			SimResult[PAU_LTE18_S_INX] 	 	= g_SysSts->SimResult[PAU_LTE18_S_INX];
			SimResult[PAU_LTE26_S_INX] 	 	= g_SysSts->SimResult[PAU_LTE26_S_INX];
		}
		else
		{
			SimResult[PAU_WLTE21_S_INX]   	= SUCCESS;
			SimResult[PAU_2G_LTE08_S_INX] 	= SUCCESS;
			SimResult[PAU_LTE18_S_INX] 	 	= SUCCESS;
			SimResult[PAU_LTE26_S_INX] 	 	= SUCCESS;
		}


		if ( ((AmpUseFlagReturnFunc(PAU_WLTE21_S_INX) == _USE) || (AmpUseFlagReturnFunc(PAU_WLTE21_M_INX) == _USE)) && (SimResult[PAU_WLTE21_S_INX] == SUCCESS))
		{
			if(memcmp((char *)&g_IRoSts->DelaySet_Lte21[0], (char *)&g_UpNodeSts->DelaySet_Lte21[0], 2) != 0)	//0이면 같은 값.
			{
				if (g_SysSts->DelaySts.DelaySetAutoCnt[PAU_WLTE21_S_INX]++ > DelayChkCnt)	//DELAY_SET_AUTO_CNT)
				{
					g_SysSts->DelaySts.DelaySetAutoCnt[PAU_WLTE21_S_INX] = DelayChkCnt+1;		
				
					if ( (DelayVal[PAU_WLTE21_S_INX] >= SIM_AUTO_DELAY_LOW_LVL) && (DelayVal[PAU_WLTE21_S_INX] <= SIM_AUTO_DELAY_HIGH_LVL) )
					{
						for (i = 0; i < 2; i++) g_IRoSts->DelaySet_Lte21[i] = g_UpNodeSts->DelaySet_Lte21[i];
						for (i = 0; i < 2; i++) WriteEEprom(Bp_DelaySet_Lte21 + i, g_UpNodeSts->DelaySet_Lte21[i]);
						g_SysSts->DelaySts.DelaySetAutoCnt[PAU_WLTE21_S_INX] = 0;		//Clear
					}
					else	//iRO User Ctrl
					{
						for (i = 0; i < 2; i++) g_IRoSts->DelaySet_Lte21[i] = ReadEEprom(Bp_DelaySet_Lte21 + i);
						g_SysSts->DelaySts.DelaySetAutoCnt[PAU_WLTE21_S_INX] = 0;		//Clear
					}
					BitSet(g_SysSts->DelaySts.DelaySet_Path, _Lte21_S_Delay);
					if (g_IRoSts->Lte21MimoUse == _USE) BitSet(g_SysSts->DelaySts.DelaySet_Path, _Lte21_M_Delay);
				}
			}
			else
			{
				g_SysSts->DelaySts.DelaySetAutoCnt[PAU_WLTE21_S_INX] = 0;		//Clear
			}			
		}
		
		if ( ((AmpUseFlagReturnFunc(PAU_2G_LTE08_S_INX) == _USE) || (AmpUseFlagReturnFunc(PAU_LTE08_M_INX) == _USE)) && (SimResult[PAU_2G_LTE08_S_INX] == SUCCESS))
		{
			if(memcmp((char *)&g_IRoSts->DelaySet_Lte08[0], (char *)&g_UpNodeSts->DelaySet_Lte08[0], 2) != 0)	//0이면 같은 값.
			{
				if (g_SysSts->DelaySts.DelaySetAutoCnt[PAU_2G_LTE08_S_INX]++ > DelayChkCnt)	//DELAY_SET_AUTO_CNT)
				{
					g_SysSts->DelaySts.DelaySetAutoCnt[PAU_2G_LTE08_S_INX] = DelayChkCnt+1;		
				
					if ( (DelayVal[PAU_2G_LTE08_S_INX] >= SIM_AUTO_DELAY_LOW_LVL) && (DelayVal[PAU_2G_LTE08_S_INX] <= SIM_AUTO_DELAY_HIGH_LVL) )
					{
						for (i = 0; i < 2; i++) g_IRoSts->DelaySet_Lte08[i] = g_UpNodeSts->DelaySet_Lte08[i];
						for (i = 0; i < 2; i++) WriteEEprom(Bp_DelaySet_Lte08 + i, g_UpNodeSts->DelaySet_Lte08[i]);
						g_SysSts->DelaySts.DelaySetAutoCnt[PAU_2G_LTE08_S_INX] = 0;		//Clear
					}
					else	//iRO User Ctrl
					{
						for (i = 0; i < 2; i++) g_IRoSts->DelaySet_Lte08[i] = ReadEEprom(Bp_DelaySet_Lte08 + i);
						g_SysSts->DelaySts.DelaySetAutoCnt[PAU_2G_LTE08_S_INX] = 0;		//Clear
					}				
					BitSet(g_SysSts->DelaySts.DelaySet_Path, _Lte08_S_Delay);
					if (g_IRoSts->Lte08MimoUse == _USE) BitSet(g_SysSts->DelaySts.DelaySet_Path, _Lte08_M_Delay);
				}
			}
			else
			{
				g_SysSts->DelaySts.DelaySetAutoCnt[PAU_2G_LTE08_S_INX] = 0;		//Clear
			}				
		}
		
		if ( ((AmpUseFlagReturnFunc(PAU_LTE18_S_INX) == _USE) || (AmpUseFlagReturnFunc(PAU_LTE18_M_INX) == _USE)) && (SimResult[PAU_LTE18_S_INX] == SUCCESS))
		{
			if(memcmp((char *)&g_IRoSts->DelaySet_Lte18[0], (char *)&g_UpNodeSts->DelaySet_Lte18[0], 2) != 0)	//0이면 같은 값.
			{
				if (g_SysSts->DelaySts.DelaySetAutoCnt[PAU_LTE18_S_INX]++ > DelayChkCnt)	//DELAY_SET_AUTO_CNT)
				{
					g_SysSts->DelaySts.DelaySetAutoCnt[PAU_LTE18_S_INX] = DelayChkCnt+1;		
				
					if ( (DelayVal[PAU_LTE18_S_INX] >= SIM_AUTO_DELAY_LOW_LVL) && (DelayVal[PAU_LTE18_S_INX] <= SIM_AUTO_DELAY_HIGH_LVL) )
					{
						for (i = 0; i < 2; i++) g_IRoSts->DelaySet_Lte18[i] = g_UpNodeSts->DelaySet_Lte18[i];
						for (i = 0; i < 2; i++) WriteEEprom(Bp_DelaySet_Lte18 + i, g_UpNodeSts->DelaySet_Lte18[i]);
						g_SysSts->DelaySts.DelaySetAutoCnt[PAU_LTE18_S_INX] = 0;		//Clear
					}
					else	//iRO User Ctrl
					{
						for (i = 0; i < 2; i++) g_IRoSts->DelaySet_Lte18[i] = ReadEEprom(Bp_DelaySet_Lte18 + i);
						g_SysSts->DelaySts.DelaySetAutoCnt[PAU_LTE18_S_INX] = 0;		//Clear
					}					
					BitSet(g_SysSts->DelaySts.DelaySet_Path, _Lte18_S_Delay);
					if (g_IRoSts->Lte18MimoUse == _USE) BitSet(g_SysSts->DelaySts.DelaySet_Path, _Lte18_M_Delay);
				}
			}
			else
			{
				g_SysSts->DelaySts.DelaySetAutoCnt[PAU_LTE18_S_INX] = 0;		//Clear
			}				
		}
		
		if ( ((AmpUseFlagReturnFunc(PAU_LTE26_S_INX) == _USE) || (AmpUseFlagReturnFunc(PAU_LTE26_M_INX) == _USE)) && (SimResult[PAU_LTE26_S_INX] == SUCCESS))
		{
			if(memcmp((char *)&g_IRoSts->DelaySet_Lte26[0], (char *)&g_UpNodeSts->DelaySet_Lte26[0], 2) != 0)	//0이면 같은 값.
			{
				if (g_SysSts->DelaySts.DelaySetAutoCnt[PAU_LTE26_S_INX]++ > DelayChkCnt)	//DELAY_SET_AUTO_CNT)
				{
					g_SysSts->DelaySts.DelaySetAutoCnt[PAU_LTE26_S_INX] = DelayChkCnt+1;		
				
					if ( (DelayVal[PAU_LTE26_S_INX] >= SIM_AUTO_DELAY_LOW_LVL) && (DelayVal[PAU_LTE26_S_INX] <= SIM_AUTO_DELAY_HIGH_LVL) )
					{
						for (i = 0; i < 2; i++) g_IRoSts->DelaySet_Lte26[i] = g_UpNodeSts->DelaySet_Lte26[i];
						for (i = 0; i < 2; i++) WriteEEprom(Bp_DelaySet_Lte26 + i, g_UpNodeSts->DelaySet_Lte26[i]);
						g_SysSts->DelaySts.DelaySetAutoCnt[PAU_LTE26_S_INX] = 0;		//Clear
					}
					else	//iRO User Ctrl
					{
						for (i = 0; i < 2; i++) g_IRoSts->DelaySet_Lte26[i] = ReadEEprom(Bp_DelaySet_Lte26 + i);
						g_SysSts->DelaySts.DelaySetAutoCnt[PAU_LTE26_S_INX] = 0;		//Clear
					}					
					BitSet(g_SysSts->DelaySts.DelaySet_Path, _Lte26_S_Delay);
					if (g_IRoSts->Lte26MimoUse == _USE) BitSet(g_SysSts->DelaySts.DelaySet_Path, _Lte26_M_Delay);
				}
			}
			else
			{
				g_SysSts->DelaySts.DelaySetAutoCnt[PAU_LTE26_S_INX] = 0;		//Clear
			}				
		}

		//g_SysSts->DelaySts.DelaySetAutoCnt = 0; //Clear
	}
}
///////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////
#endif /* NEVER */




#endif /* NEVER */

#if 1	//2020-04-16 20pncr
///////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////
// Cell Sleep Mode
///////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////

INT8U AsmModeOn(void)	//2021-09-24
{
	INT8U ModeOff = DISABLE;
	INT8U RunTime = DISABLE;
	INT8U Ret = OFF;	
	
	if (g_IRoSts->AmpStandbyModeOnOff == ENABLE)		
	{
		ModeOff = ENABLE;
		RunTime = AmpStandbyModeTimeCheck();
	}
	else if (g_IRoSts->AsmMultiSch.ModeOnOff == ENABLE) 		
	{
		ModeOff = ENABLE;
		RunTime = AsmSchRunTimeCheck();
	}
	else
	{
		ModeOff = DISABLE;
		RunTime = DISABLE;
	}

	if ( (ModeOff == ENABLE) && (RunTime == ENABLE) && (g_SysSts->AmpSts.AmpStandbyModeOneTimeEnterFlag == TRUE) )
	{
		Ret = ON;
	}

	return Ret;
}

INT8U MsmModeOn(void)	//2021-09-24
{
	INT32U StartTimeInforCnt = 0;
	INT32U EndTimeInforCnt = 0;
	INT8U RunTime = DISABLE;
	INT8U Ret = OFF;	
	
	if (g_IRoSts->MimoStandbyModeOnOff == ENABLE)		
	{
		StartTimeInforCnt  = g_IRoSts->MimoStandbyModeStartTime[0] * 3600L; //시
		StartTimeInforCnt += g_IRoSts->MimoStandbyModeStartTime[1] * 60L;	//분

		EndTimeInforCnt  = g_IRoSts->MimoStandbyModeEndTime[0] * 3600L;	//시
		EndTimeInforCnt += g_IRoSts->MimoStandbyModeEndTime[1] * 60L; 	//분

		if (StartTimeInforCnt < EndTimeInforCnt)
		{
			if ((StartTimeInforCnt <= g_SysSts->TimeInforCnt) &&
				(EndTimeInforCnt   >  g_SysSts->TimeInforCnt))
			{
				RunTime = ENABLE;
			}
			else	//SLEEP MODE OFF
			{
				RunTime = DISABLE;	
			}
		}
		else if (StartTimeInforCnt > EndTimeInforCnt)
		{
			if ((StartTimeInforCnt <= g_SysSts->TimeInforCnt) ||
				(EndTimeInforCnt   >  g_SysSts->TimeInforCnt))
			{
				RunTime = ENABLE;
			}
			else	//SLEEP MODE OFF
			{
				RunTime = DISABLE;	
			}
		}
		
		else		//SLEEP MODE OFF	// 시작 시 분과 정지 시분이 같을 경우. 
		{
			RunTime = DISABLE;
		}
		
	}
	else
	{
		RunTime = DISABLE;
	}

	if ( (g_IRoSts->MimoStandbyModeOnOff == ENABLE) && (RunTime == ENABLE) )
	{
		Ret = ON;
	}

	return Ret;
}


void CellSleepModeChk(void)
{
	INT8U AmpInx = 0;
	
	if (TimeOverCheck(TimerCellSleepMode))
	{
		TimerRegist(TimerCellSleepMode, Time1Sec);

		for ( AmpInx = PAU_WLTE21_S_INX; AmpInx < PAU_MAX; AmpInx++)
			CellSleepModeFunc(AmpInx, (INT8U *)&g_SysSts->AmpSts.CellSleepModeStep[AmpInx]);

	//2020-06-05 20pncr				AsmSchMode(&g_SysSts->AmpSts.AsmSchModeStep);


		PeriodFanCheck();	//2021-09-24
	}
}


INT8U ServiceUpNodeLinkFial(INT8U SvcNode)
{
	INT8U RetLinkFail = ALARM;
//	INT8U MhsInx = 0;	
	INT8U ShsInx = 0;
	ST_SubIDStr ID;
	
	memcpy((INT8U *)&ID,     (INT8U *)&g_SysSts->SysSubID, 3);
	SysSubid_Vaild_Check(&ID);

	
	if (ID.QSHS_QHUB == 0)		//QAMHS-RO, //QHUB-RO X
	{
		//MhsInx = ID.QSHS_QHUB_ID;
	}
	else if (((ID.QSHS_QHUB >= 0x01) && (ID.QSHS_QHUB <= 0x08)) && 
			 ( ((ID.QSHS_QHUB_ID >= 1) && (ID.QSHS_QHUB_ID <= 3)) ||
			   ((ID.QSHS_QHUB_ID >= 9) && (ID.QSHS_QHUB_ID <= 11)) ) ) 			//QASHS-RO
	{
			 if ((ID.QSHS_QHUB_ID >= 1) && (ID.QSHS_QHUB_ID <= 3)) ShsInx = ID.QSHS_QHUB_ID - 1;
		else 													   ShsInx = ID.QSHS_QHUB_ID - 9;

		//MhsInx = ID.QSHS_QHUB_ID;
		ShsInx %= QSHS_QHUB_MAX;	//2016-08-08
	}

	if (SvcNode == SVC_NODE_QEiMHS)
	{
		if (g_SysSts->BroadSts.AddOnBroadcastFirstRecvFlag_QEMHS == FALSE) 	RetLinkFail= ALARM;
		else																RetLinkFail= NORMAL;
	}
	else if (SvcNode == SVC_NODE_QiSHS)
	{
		if (g_SysSts->BroadSts.AddOnBroadcastFirstRecvFlag_QSHS[ShsInx] == FALSE) 	RetLinkFail= ALARM;
		else																		RetLinkFail= NORMAL;
	}
	else	//iMHS
	{
		if (g_SysSts->BroadSts.AddOnBroadcastFirstRecvFlag_QMHS == FALSE) 	RetLinkFail= ALARM;
		else																RetLinkFail= NORMAL;

	}

	return RetLinkFail;
}

void CellSleepModeBufferClear(INT8U AmpInx)
{
	g_SysSts->AmpSts.CellSleepModeAmpOnCnt[AmpInx] = 0; //Claer		//2020-06-05 20pncr
	g_SysSts->AmpSts.CellSleepModeEnter[AmpInx] = DISABLE;
	g_SysSts->AmpSts.CellSleepModeStep[AmpInx] = CELL_SLP_INIT;
	g_SysSts->CellSleepModeLowAlmCnt[AmpInx] = 0; //Claer		//2020-06-25 20pncr
}

void CellSleepModeFunc(INT8U AmpInx, INT8U *Step)
{
	INT8U AmpBpVal = ENABLE;
	INT8U UpNodeAlarm = NORMAL;
	INT8U RealAmpAlm = ENABLE;
	INT8U LinkAlm = ALARM;
	INT8U* AmpOffCase = NULL;

	if (AmpUseFlagReturnFunc(AmpInx) != _USE) 
	{
		if (Get_EsgModeSts(AmpInx) != TRUE)		//2025 pncr 26-01-14
		{
			CellSleepModeBufferClear(AmpInx);
		}
		
		if (DebugCheckFunc(DEBUG_3TH_CELL_SLEEP, DEBUG_2ND_TX_ENABLE))
			fw_dbgfl( D_COM_CK, VT_RED "[%s] AMP UnUSE\n" VT_END, Amp_str(AmpInx));
		
		return;
	}

	switch(AmpInx)
	{
		case PAU_WLTE21_S_INX: 		
			RealAmpAlm  = g_SysSts->AmpSts.PauRealAmpOnOff[AmpInx];
			AmpBpVal    = g_IRoSts->FwdAmpOnOff_WLte21_S;
			LinkAlm		= ServiceUpNodeLinkFial(g_SysSts->SvcNode_Lte21_Sec1);
			AmpOffCase  = &g_IRoSts->FwdAmpOffCase_WLte21_S;
			if ( LinkAlm == ALARM ) 		//UpNode Link Fail Recovery
			{
				UpNodeAlarm = NORMAL;
			}
			else
			{
				if ((g_IRoSts->WcdmaUse == _USE) && (g_IRoSts->Lte21SisoUse == _USE))
				{
					if ( (g_UpNodeSts->UpNodeInLowAlarm_Lte21_S == ALARM) && (g_UpNodeSts->UpNodeInLowAlarm_3G == ALARM) )
						UpNodeAlarm = ALARM;
					else
						UpNodeAlarm = NORMAL;
				}
				else if ( (g_IRoSts->WcdmaUse == _USE) && (g_IRoSts->Lte21SisoUse == _UNUSE) )
					UpNodeAlarm = g_UpNodeSts->UpNodeInLowAlarm_3G;
				else if ( (g_IRoSts->WcdmaUse == _UNUSE) && (g_IRoSts->Lte21SisoUse == _USE) )
					UpNodeAlarm = g_UpNodeSts->UpNodeInLowAlarm_Lte21_S;
			}

			if (DebugCheckFunc(DEBUG_3TH_CELL_SLEEP, DEBUG_2ND_TX_ENABLE))
				fw_dbgfl( D_COM_CK, VT_YELLOW "[%s] Link[%d] UpNodeAlm[%d, %d = %d]  Enter[%d]\n" VT_END, Amp_str(AmpInx), 
					LinkAlm, g_UpNodeSts->UpNodeInLowAlarm_3G, g_UpNodeSts->UpNodeInLowAlarm_Lte21_S, UpNodeAlarm, g_SysSts->AmpSts.CellSleepModeEnter[AmpInx]);
		break;
		case PAU_2G_LTE08_S_INX: 		
			RealAmpAlm  = g_SysSts->AmpSts.PauRealAmpOnOff[AmpInx];
			AmpBpVal    = g_IRoSts->FwdAmpOnOff_2G_Lte08_S;
			LinkAlm		= ServiceUpNodeLinkFial(g_SysSts->SvcNode_Lte08_Sec1);
			AmpOffCase  = &g_IRoSts->FwdAmpOffCase_2G_Lte08_S;
			
			if ( LinkAlm == ALARM ) 		//UpNode Link Fail Recovery
			{
				UpNodeAlarm = NORMAL;
			}
			else
			{
				if ( (g_IRoSts->CdmaUse == _USE) && (g_IRoSts->Lte08SisoUse == _USE) )
				{
					if ( (g_UpNodeSts->UpNodeInLowAlarm_Lte08_S == ALARM) && (g_UpNodeSts->UpNodeInLowAlarm_2G_S == ALARM) )
						UpNodeAlarm = ALARM;
					else
						UpNodeAlarm = NORMAL;
				}
				else if ( (g_IRoSts->CdmaUse == _USE) && (g_IRoSts->Lte08SisoUse == _UNUSE) )
					UpNodeAlarm = g_UpNodeSts->UpNodeInLowAlarm_2G_S;
				else if ( (g_IRoSts->CdmaUse == _UNUSE) && (g_IRoSts->Lte08SisoUse == _USE) )
					UpNodeAlarm = g_UpNodeSts->UpNodeInLowAlarm_Lte08_S;

			}

			if (DebugCheckFunc(DEBUG_3TH_CELL_SLEEP, DEBUG_2ND_TX_ENABLE))
				fw_dbgfl( D_COM_CK, VT_YELLOW "[%s] Link[%d] UpNodeAlm[%d, %d = %d]  Enter[%d]\n" VT_END, Amp_str(AmpInx), 
					LinkAlm, g_UpNodeSts->UpNodeInLowAlarm_2G_S, g_UpNodeSts->UpNodeInLowAlarm_Lte08_S, UpNodeAlarm, g_SysSts->AmpSts.CellSleepModeEnter[AmpInx]);
		break;
		case PAU_LTE18_S_INX: 		
			RealAmpAlm  = g_SysSts->AmpSts.PauRealAmpOnOff[AmpInx];
			AmpBpVal    = g_IRoSts->FwdAmpOnOff_Lte18_S;
			LinkAlm		= ServiceUpNodeLinkFial(g_SysSts->SvcNode_Lte21_Sec1);
			AmpOffCase  = &g_IRoSts->FwdAmpOffCase_Lte18_S;
			
			if ( LinkAlm == ALARM ) 		//UpNode Link Fail Recovery
				UpNodeAlarm = NORMAL;
			else
				UpNodeAlarm = g_UpNodeSts->UpNodeInLowAlarm_Lte18_S;

			if (DebugCheckFunc(DEBUG_3TH_CELL_SLEEP, DEBUG_2ND_TX_ENABLE))
				fw_dbgfl( D_COM_CK, VT_YELLOW "[%s] Link[%d] UpNodeAlm[%d = %d]  Enter[%d]\n" VT_END, Amp_str(AmpInx), 
					LinkAlm, g_UpNodeSts->UpNodeInLowAlarm_Lte18_S, UpNodeAlarm, g_SysSts->AmpSts.CellSleepModeEnter[AmpInx]);
			
		break;	
		case PAU_LTE26_S_INX: 		
			RealAmpAlm  = g_SysSts->AmpSts.PauRealAmpOnOff[AmpInx];
			AmpBpVal    = g_IRoSts->FwdAmpOnOff_Lte26_S;
			LinkAlm		= ServiceUpNodeLinkFial(g_SysSts->SvcNode_Lte26_Sec1);
			AmpOffCase  = &g_IRoSts->FwdAmpOffCase_Lte26_S;
			
			if ( LinkAlm == ALARM ) 		//UpNode Link Fail Recovery
			{
				UpNodeAlarm = NORMAL;
			}
			else
			{
				if (g_IRoSts->BandSelect_Lte26 == LTE26_BANDSEL_20M_10M)
				{
					if ( (g_UpNodeSts->UpNodeInLowAlarm_Lte26_20M_S == ALARM) && (g_UpNodeSts->UpNodeInLowAlarm_Lte26_10M_S == ALARM) )
						UpNodeAlarm = ALARM;
					else
						UpNodeAlarm = NORMAL;
				}
				else if (g_IRoSts->BandSelect_Lte26 == LTE26_BANDSEL_20M)
					UpNodeAlarm = g_UpNodeSts->UpNodeInLowAlarm_Lte26_20M_S;
				else if (g_IRoSts->BandSelect_Lte26 == LTE26_BANDSEL_10M)
					UpNodeAlarm = g_UpNodeSts->UpNodeInLowAlarm_Lte26_10M_S;
			}

			if (DebugCheckFunc(DEBUG_3TH_CELL_SLEEP, DEBUG_2ND_TX_ENABLE))
				fw_dbgfl( D_COM_CK, VT_YELLOW "[%s] Link[%d] UpNodeAlm[%d, %d = %d]  Enter[%d]\n" VT_END, Amp_str(AmpInx), 
					LinkAlm, g_UpNodeSts->UpNodeInLowAlarm_Lte26_20M_S, g_UpNodeSts->UpNodeInLowAlarm_Lte26_10M_S, UpNodeAlarm, g_SysSts->AmpSts.CellSleepModeEnter[AmpInx]);
		break;	

		case PAU_WLTE21_M_INX: 		
			RealAmpAlm  = g_SysSts->AmpSts.PauRealAmpOnOff[AmpInx];
			AmpBpVal    = g_IRoSts->FwdAmpOnOff_WLte21_M;
			LinkAlm		= ServiceUpNodeLinkFial(g_SysSts->SvcNode_Lte21_Sec1);
			AmpOffCase  = &g_IRoSts->FwdAmpOffCase_WLte21_M;
			
			if ( LinkAlm == ALARM ) 		//UpNode Link Fail Recovery
			{
				UpNodeAlarm = NORMAL;
			}
			else
			{
				if ((g_SysSts->WcdmaMimoUse == _USE) && (g_IRoSts->Lte21MimoUse == _USE))
				{
					if ( (g_UpNodeSts->UpNodeInLowAlarm_Lte21_M == ALARM) && (g_UpNodeSts->UpNodeInLowAlarm_3G == ALARM) )
						UpNodeAlarm = ALARM;
					else
						UpNodeAlarm = NORMAL;
				}
				else if ( (g_SysSts->WcdmaMimoUse == _USE) && (g_IRoSts->Lte21MimoUse == _UNUSE) )
					UpNodeAlarm = g_UpNodeSts->UpNodeInLowAlarm_3G;
				else if ( (g_SysSts->WcdmaMimoUse == _UNUSE) && (g_IRoSts->Lte21MimoUse == _USE) )
					UpNodeAlarm = g_UpNodeSts->UpNodeInLowAlarm_Lte21_M;
			}

			if (DebugCheckFunc(DEBUG_3TH_CELL_SLEEP, DEBUG_2ND_TX_ENABLE))
				fw_dbgfl( D_COM_CK, VT_YELLOW "[%s] Link[%d] UpNodeAlm[%d, %d = %d]  Enter[%d]\n" VT_END, Amp_str(AmpInx), 
					LinkAlm, g_UpNodeSts->UpNodeInLowAlarm_3G, g_UpNodeSts->UpNodeInLowAlarm_Lte21_M, UpNodeAlarm, g_SysSts->AmpSts.CellSleepModeEnter[AmpInx]);
			
		break;
		case PAU_LTE08_M_INX: 		
			RealAmpAlm  = g_SysSts->AmpSts.PauRealAmpOnOff[AmpInx];
			AmpBpVal    = g_IRoSts->FwdAmpOnOff_Lte08_M;
			LinkAlm		= ServiceUpNodeLinkFial(g_SysSts->SvcNode_Lte08_Sec1);
			AmpOffCase  = &g_IRoSts->FwdAmpOffCase_Lte08_M;
			
			if ( LinkAlm == ALARM ) 		//UpNode Link Fail Recovery
				UpNodeAlarm = NORMAL;
			else
				UpNodeAlarm = g_UpNodeSts->UpNodeInLowAlarm_Lte08_M;

			if (DebugCheckFunc(DEBUG_3TH_CELL_SLEEP, DEBUG_2ND_TX_ENABLE))
				fw_dbgfl( D_COM_CK, VT_YELLOW "[%s] Link[%d] UpNodeAlm[%d = %d]  Enter[%d]\n" VT_END, Amp_str(AmpInx), 
					LinkAlm, g_UpNodeSts->UpNodeInLowAlarm_Lte08_M, UpNodeAlarm, g_SysSts->AmpSts.CellSleepModeEnter[AmpInx]);
			
		break;		
		case PAU_LTE18_M_INX: 		
			RealAmpAlm  = g_SysSts->AmpSts.PauRealAmpOnOff[AmpInx];
			AmpBpVal    = g_IRoSts->FwdAmpOnOff_Lte18_M;
			LinkAlm		= ServiceUpNodeLinkFial(g_SysSts->SvcNode_Lte18_Sec1);
			AmpOffCase  = &g_IRoSts->FwdAmpOffCase_Lte18_M;
			
			if ( LinkAlm == ALARM ) 		//UpNode Link Fail Recovery
				UpNodeAlarm = NORMAL;
			else
				UpNodeAlarm = g_UpNodeSts->UpNodeInLowAlarm_Lte18_M;

			if (DebugCheckFunc(DEBUG_3TH_CELL_SLEEP, DEBUG_2ND_TX_ENABLE))
				fw_dbgfl( D_COM_CK, VT_YELLOW "[%s] Link[%d] UpNodeAlm[%d = %d]  Enter[%d]\n" VT_END, Amp_str(AmpInx), 
					LinkAlm, g_UpNodeSts->UpNodeInLowAlarm_Lte18_M, UpNodeAlarm, g_SysSts->AmpSts.CellSleepModeEnter[AmpInx]);
			
		break;	
		case PAU_LTE26_M_INX: 		
			RealAmpAlm  = g_SysSts->AmpSts.PauRealAmpOnOff[AmpInx];
			AmpBpVal    = g_IRoSts->FwdAmpOnOff_Lte26_M;
			LinkAlm		= ServiceUpNodeLinkFial(g_SysSts->SvcNode_Lte26_Sec1);
			AmpOffCase  = &g_IRoSts->FwdAmpOffCase_Lte26_M;
			
			if ( LinkAlm == ALARM ) 		//UpNode Link Fail Recovery
			{
				UpNodeAlarm = NORMAL;
			}
			else
			{
				if (g_IRoSts->BandSelect_Lte26 == LTE26_BANDSEL_20M_10M)
				{
					if ( (g_UpNodeSts->UpNodeInLowAlarm_Lte26_20M_M == ALARM) && (g_UpNodeSts->UpNodeInLowAlarm_Lte26_10M_M == ALARM) )
						UpNodeAlarm = ALARM;
					else
						UpNodeAlarm = NORMAL;
				}
				else if (g_IRoSts->BandSelect_Lte26 == LTE26_BANDSEL_20M)
					UpNodeAlarm = g_UpNodeSts->UpNodeInLowAlarm_Lte26_20M_M;
				else if (g_IRoSts->BandSelect_Lte26 == LTE26_BANDSEL_10M)
					UpNodeAlarm = g_UpNodeSts->UpNodeInLowAlarm_Lte26_10M_M;
			}

			if (DebugCheckFunc(DEBUG_3TH_CELL_SLEEP, DEBUG_2ND_TX_ENABLE))
				fw_dbgfl( D_COM_CK, VT_YELLOW "[%s] Link[%d] UpNodeAlm[%d, %d = %d]  Enter[%d]\n" VT_END, Amp_str(AmpInx), 
					LinkAlm, g_UpNodeSts->UpNodeInLowAlarm_Lte26_20M_M, g_UpNodeSts->UpNodeInLowAlarm_Lte26_10M_M, UpNodeAlarm, g_SysSts->AmpSts.CellSleepModeEnter[AmpInx]);
		break;	

		default:	//2020-06-05 20pncr
			return;
		break;
	}

	if ( (g_IRoSts->CellSleepModeOnOff != ENABLE) || (AsmModeOn() == ON)|| (MsmModeOn() == ON) )	//2021-09-24	//2021-09-30		//Mode Disable	
		UpNodeAlarm = NORMAL;


	if (DebugCheckFunc(DEBUG_3TH_CELL_SLEEP, DEBUG_2ND_TX_ENABLE))
		fw_dbgfl( D_COM_CK, VT_GREEN "[%s] UpNodeAlarm[%d], RealAmpAlm[%d], STD[%d,%d] Cnt[%d,%d] Step[%d]\n" VT_END, Amp_str(AmpInx), UpNodeAlarm, RealAmpAlm, g_SysSts->AmpSts.MimoStandbyAmpEnter[AmpInx], g_SysSts->AmpSts.AmdStandbyAmpEnter[AmpInx], g_SysSts->AmpSts.CellSleepModeAmpOnCnt[AmpInx], g_SysSts->CellSleepModeLowAlmCnt[AmpInx], *Step);		//2020-06-25 20pncr


	switch(*Step)
	{
		case CELL_SLP_INIT:
			//2020-06-05 20pncr if ( (UpNodeAlarm == ALARM) && (RealAmpAlm == NORMAL) )
			if ( (UpNodeAlarm == ALARM) && (RealAmpAlm == NORMAL) &&
				 (g_SysSts->AmpSts.MimoStandbyAmpEnter[AmpInx] == DISABLE) &&
				 (g_SysSts->AmpSts.AmdStandbyAmpEnter[AmpInx] == DISABLE))
			{
				if (++g_SysSts->CellSleepModeLowAlmCnt[AmpInx] > AUTO_RESET_3MIN)	//2021-09-24:11-25	AUTO_RESET_10MIN )		//2020-06-25 20pncr
				{
					g_SysSts->AmpSts.CellSleepModeEnter[AmpInx] = ENABLE;		//Almarm Masking Setting
					*Step = CELL_SLP_AMP_OFF;
				}
			}
			else
			{
				CellSleepModeBufferClear(AmpInx);
			}
		break;

		case CELL_SLP_AMP_OFF:
			g_SysSts->AmpSts.CellSleepModeEnter[AmpInx] = ENABLE;			//Almarm Masking Resetting
			*AmpOffCase = PauCellSleepMode;
			g_PauCtrl[AmpInx].Amp_Ctrl.FwdAmpOnOff = DISABLE;		
			g_PauCtrl[AmpInx].Amp_Ctrl.Flag.FwdAmpOnOff = SET;		

			if ( (AmpInx == PAU_LTE26_S_INX) || (AmpInx == PAU_LTE26_M_INX) )	//2025 pncr 25-12-03
			{
				g_PauCtrl[AmpInx].Amp_TRxPath.Rx0PathEn = DISABLE;		//20M
				g_PauCtrl[AmpInx].Amp_TRxPath.Flag.Rx0PathEn = SET;
				g_PauCtrl[AmpInx].Amp_TRxPath.Rx1PathEn = DISABLE;		//10M
				g_PauCtrl[AmpInx].Amp_TRxPath.Flag.Rx1PathEn = SET;
			}
			else
			{
				g_PauCtrl[AmpInx].Amp_TRxPath.Rx0PathEn = DISABLE;	
				g_PauCtrl[AmpInx].Amp_TRxPath.Flag.Rx0PathEn = SET;
			}

			g_SysSts->AmpSts.CellSleepModeAmpOnCnt[AmpInx] = 0;	//Clear		//2020-06-05 20pncr
			g_SysSts->CellSleepModeLowAlmCnt[AmpInx] = 0;	//Clear		//2020-06-25 20pncr

			AmpOffContinuCntUpdate_Csm(AmpInx);	//2021-09-24	//2021-03-23
			
			*Step = CELL_SLP_RECOVERY;
		break;
		
		case CELL_SLP_RECOVERY:												// another Shuntdown Check???????
			if (UpNodeAlarm == NORMAL)
			{
				if (Pd_Dig_Alm_Check() == NORMAL)		//2020-06-05 20pncr
				{
					g_PauCtrl[AmpInx].Amp_Ctrl.FwdAmpOnOff = AmpBpVal;			
					g_PauCtrl[AmpInx].Amp_Ctrl.Flag.FwdAmpOnOff = SET;		
				}

				//RVS AMP ON, RvsAmpOnOffCheckCtrl(Recontrol)에서 유저 설정값으로 다시 제어
				if ( (AmpInx == PAU_LTE26_S_INX) || (AmpInx == PAU_LTE26_M_INX) )	//2025 pncr 25-12-03
				{
					if ( (g_IRoSts->BandSelect_Lte26 == LTE26_BANDSEL_20M_10M) || (g_IRoSts->BandSelect_Lte26 == LTE26_BANDSEL_20M) )	//2025 pncr 25-12-03
					{
						g_PauCtrl[AmpInx].Amp_TRxPath.Rx0PathEn = ENABLE;		//20M
						g_PauCtrl[AmpInx].Amp_TRxPath.Flag.Rx0PathEn = SET;
					}
					
					if ( (g_IRoSts->BandSelect_Lte26 == LTE26_BANDSEL_20M_10M) || (g_IRoSts->BandSelect_Lte26 == LTE26_BANDSEL_10M) )	//2025 pncr 25-12-03
					{
						g_PauCtrl[AmpInx].Amp_TRxPath.Rx1PathEn = ENABLE;		//10M
						g_PauCtrl[AmpInx].Amp_TRxPath.Flag.Rx1PathEn = SET;
					}				
				}
				else
				{
					g_PauCtrl[AmpInx].Amp_TRxPath.Rx0PathEn = ENABLE;	
					g_PauCtrl[AmpInx].Amp_TRxPath.Flag.Rx0PathEn = SET;
				}

				*Step = CELL_SLP_WAITING;
			}
			else	//2020-06-05 20pncr
			{
				//FWD AMP OFF Control
				if (g_SysSts->AmpSts.PauRealAmpOnOff[AmpInx] == ENABLE)
				{
					if (++g_SysSts->AmpSts.CellSleepModeAmpOnCnt[AmpInx] >= 5)		// 3Sec
					{
						g_SysSts->AmpSts.CellSleepModeAmpOnCnt[AmpInx] = 0; //Claer
						g_PauCtrl[AmpInx].Amp_Ctrl.FwdAmpOnOff = DISABLE;		
						g_PauCtrl[AmpInx].Amp_Ctrl.Flag.FwdAmpOnOff = SET;	

						if ( (AmpInx == PAU_LTE26_S_INX) || (AmpInx == PAU_LTE26_M_INX) )	//2025 pncr 25-12-03
						{
							g_PauCtrl[AmpInx].Amp_TRxPath.Rx0PathEn = DISABLE;		//20M
							g_PauCtrl[AmpInx].Amp_TRxPath.Flag.Rx0PathEn = SET;
							g_PauCtrl[AmpInx].Amp_TRxPath.Rx1PathEn = DISABLE;		//10M
							g_PauCtrl[AmpInx].Amp_TRxPath.Flag.Rx1PathEn = SET;
						}
						else
						{
							g_PauCtrl[AmpInx].Amp_TRxPath.Rx0PathEn = DISABLE;	
							g_PauCtrl[AmpInx].Amp_TRxPath.Flag.Rx0PathEn = SET;
						}
					}
				}
				else
					g_SysSts->AmpSts.CellSleepModeAmpOnCnt[AmpInx] = 0; //Claer

			}
			AmpOffContinuCntUpdate_Csm(AmpInx);	//2021-09-24	//2021-03-23
		break;

		case CELL_SLP_WAITING:		// 1Sec Wait
			RvsAmpOnOffCheckCtrl(AmpInx);	//2025 pncr 25-12-03
			*Step = CELL_SLP_WAITING2;
		break;

		case CELL_SLP_WAITING2:		// 2Sec Wait
			RvsAmpOnOffCheckCtrl(AmpInx);	//2025 pncr 25-12-03
			g_SysSts->AmpSts.CellSleepModeEnter[AmpInx] = DISABLE;			//Almarm UnMasking
			*Step = CELL_SLP_END;
		break;

		case CELL_SLP_END:		// 1Sec Wait
			RvsAmpOnOffCheckCtrl(AmpInx);	//2025 pncr 25-12-03
			*Step = CELL_SLP_INIT;
		break;
	}

	
}

///////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////
#endif /* NEVER */


#if 1	//2020-04-16 20pncr
///////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////
// AMP STANDBY SCHEDUING MODE
///////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////
INT8U Get_Week(void)
{
	int year=0, day_year=0, count_year=1;
	int result;
	int month=0, day_month=0, count_month=1;
	int every_month[12] = {31,28,31,30,31,30,31,31,30,31,30,31};
	int day = 0;
	int last_day;

	//Year
	year = 2000 + g_IRoSts->Systemdatetime.Year;
	for(count_year=1;count_year<year;count_year++)
	{
		//result = ((count_year%4) == 0) && ((count_year%100) != 0) || ((count_year%400) == 0);
		result = ((count_year%4 == 0) && (count_year%100 != 0)) || (count_year%400 == 0);
		if(result==1)
			day_year += 366;
		else
			day_year += 365;
	}	

	//Month
	month = g_IRoSts->Systemdatetime.Month;
	//result = ((year%4) == 0) && ((year%100) !=0 ) || ((year%400) == 0);
	result = ((year%4 == 0) && (year%100 !=0 )) || (year%400 == 0);
	if(result==1)
		every_month[1] = 29;
	for(count_month = 0; count_month < (month-1); count_month++)
	{
		day_month += every_month[count_month];
	}

	//Day
	day = g_IRoSts->Systemdatetime.Day;
	last_day = day_year + day_month + day;	

	return (last_day % 7);
}

INT32U OneDayToSecFunc( INT8U * Time )
{
	INT32U Ret = 0;

	Ret  = Time[0] * 3600L;
	Ret += Time[1] * 60L;
	
	return Ret;
}

INT32U AsmSchYesterDayTimeCheck ( void )
{
	INT8U  Week = WEEK_SUN;
	INT8U  ModeInx = 0;
	INT8U  ModeEnable = DISABLE;

	INT32U RunStartTime[ASM_MODE_MAX] = {0,};		//One Day : 86400 Sec
	INT32U RunStopTime[ASM_MODE_MAX] = {0,};		//One Day : 86400 Sec
	INT32U TomorrowTime = 0;	//Tomorrow Over Time Check

	if (g_IRoSts->AsmMultiSch.ModeOnOff == ENABLE)
	{
		Week = Get_Week();

		if (Week > 0) Week--;
		else		  Week = WEEK_SAT;

		for (ModeInx = ASM_1ST; ModeInx < ASM_MODE_MAX; ModeInx++)
		{
			switch(ModeInx)
			{
				case ASM_1ST: ModeEnable = g_IRoSts->AsmMultiSch.Week[Week].Mode_1st; 	break;
				case ASM_2ND: ModeEnable = g_IRoSts->AsmMultiSch.Week[Week].Mode_2nd; 	break;
				case ASM_3RD: ModeEnable = g_IRoSts->AsmMultiSch.Week[Week].Mode_3rd; 	break;
				case ASM_4TH: ModeEnable = g_IRoSts->AsmMultiSch.Week[Week].Mode_4th; 	break;
			}

			if (ModeEnable == ENABLE)
			{
				RunStartTime[ModeInx] = OneDayToSecFunc(&g_IRoSts->AsmMultiSch.Week[Week].Mode[ModeInx].StartTime[0]);
				RunStopTime[ModeInx]  = RunStartTime[ModeInx] + OneDayToSecFunc(&g_IRoSts->AsmMultiSch.Week[Week].Mode[ModeInx].ContinueTime[0]);
			}
			else
			{
				RunStartTime[ModeInx] = 0;
				RunStopTime[ModeInx] = 0;
			}
		}

		// 1~4 Mode One Day Over Check -> Tomorrow Next Time Check  :  RunStopTime Check 4->3->2->1
			 if (RunStopTime[ASM_4TH] >= ONE_DAY_TOTAL_SEC)
			TomorrowTime = RunStopTime[ASM_4TH] - ONE_DAY_TOTAL_SEC;
		else if (RunStopTime[ASM_3RD] >= ONE_DAY_TOTAL_SEC)
			TomorrowTime = RunStopTime[ASM_3RD] - ONE_DAY_TOTAL_SEC;
		else if (RunStopTime[ASM_2ND] >= ONE_DAY_TOTAL_SEC)
			TomorrowTime = RunStopTime[ASM_2ND] - ONE_DAY_TOTAL_SEC;
		else if (RunStopTime[ASM_1ST] >= ONE_DAY_TOTAL_SEC)
			TomorrowTime = RunStopTime[ASM_1ST] - ONE_DAY_TOTAL_SEC;
		else
			TomorrowTime = 0;

		if (DebugCheckFunc(DEBUG_3TH_ASM_SCH_MODE, DEBUG_2ND_TX_ENABLE))
		{
			fw_dbgf(D_INFO, VT_MAGENTA "Week[%d] Enable[%d,%d,%d,%d] TomorrowTime[%d]\n" VT_END, Week, 
											g_IRoSts->AsmMultiSch.Week[Week].Mode_1st, g_IRoSts->AsmMultiSch.Week[Week].Mode_2nd,
											g_IRoSts->AsmMultiSch.Week[Week].Mode_3rd, g_IRoSts->AsmMultiSch.Week[Week].Mode_4th, TomorrowTime);
			fw_dbgf(D_INFO, VT_CYAN "1st Time[%d~%d]\n" VT_END, RunStartTime[ASM_1ST], RunStopTime[ASM_1ST]);
			fw_dbgf(D_INFO, VT_CYAN "2nd Time[%d~%d]\n" VT_END, RunStartTime[ASM_2ND], RunStopTime[ASM_2ND]);
			fw_dbgf(D_INFO, VT_CYAN "3rd Time[%d~%d]\n" VT_END, RunStartTime[ASM_3RD], RunStopTime[ASM_3RD]);
			fw_dbgf(D_INFO, VT_CYAN "4th Time[%d~%d]\n" VT_END, RunStartTime[ASM_4TH], RunStopTime[ASM_4TH]);
		}
	}
	else
	{
		TomorrowTime = 0;
		if (DebugCheckFunc(DEBUG_3TH_ASM_SCH_MODE, DEBUG_2ND_TX_ENABLE))
			fw_dbgf(D_INFO, VT_MAGENTA "ASM Scheduing Mode Off[%d] Ret[%d]\n" VT_END, TomorrowTime);
	}

	return TomorrowTime;
}
 

INT8U AsmSchRunTimeCheck ( void )
{
	INT8U  Ret = DISABLE;//ENABLE : Asm Scheduing Mode Run, DISALBE : Asm Scheduing Mode STOP 
	INT8U  Week = WEEK_SUN;
	//INT8U  CheckMode = ASM_NEXT_CHK;
	INT8U  ModeInx = 0;
	INT8U  ModeEnable = DISABLE;

	INT32U RunStartTime[ASM_MODE_MAX] = {0,};		//One Day : 86400 Sec
	INT32U RunStopTime[ASM_MODE_MAX] = {0,};		//One Day : 86400 Sec
	INT32U NowTime = 0;
	//INT32U YesterdayTime = 0;

	if (g_IRoSts->AsmMultiSch.ModeOnOff == ENABLE)
	{
		Week = Get_Week();

		NowTime  = g_IRoSts->Systemdatetime.Hour * 3600L;
		NowTime += g_IRoSts->Systemdatetime.Minute * 60L;
		NowTime += g_IRoSts->Systemdatetime.Second;

		//if (Week != g_SysSts->AmpSts.CurrWeek)
		//{
		//	g_SysSts->AmpSts.CurrWeek = Week;
		//	g_SysSts->AmpSts.YesterdayTime = g_SysSts->AmpSts.AsmTomorrowTime;
		//}

		g_SysSts->AmpSts.YesterdayTime = AsmSchYesterDayTimeCheck();

		for (ModeInx = ASM_1ST; ModeInx < ASM_MODE_MAX; ModeInx++)
		{
			switch(ModeInx)
			{
				case ASM_1ST: ModeEnable = g_IRoSts->AsmMultiSch.Week[Week].Mode_1st; 	break;
				case ASM_2ND: ModeEnable = g_IRoSts->AsmMultiSch.Week[Week].Mode_2nd; 	break;
				case ASM_3RD: ModeEnable = g_IRoSts->AsmMultiSch.Week[Week].Mode_3rd; 	break;
				case ASM_4TH: ModeEnable = g_IRoSts->AsmMultiSch.Week[Week].Mode_4th; 	break;
			}

			if (ModeEnable == ENABLE)
			{
				RunStartTime[ModeInx] = OneDayToSecFunc(&g_IRoSts->AsmMultiSch.Week[Week].Mode[ModeInx].StartTime[0]);
				RunStopTime[ModeInx]  = RunStartTime[ModeInx] + OneDayToSecFunc(&g_IRoSts->AsmMultiSch.Week[Week].Mode[ModeInx].ContinueTime[0]);
			}
			else
			{
				RunStartTime[ModeInx] = 0;
				RunStopTime[ModeInx] = 0;
			}
		}

		// 1~4 Mode One Day Over Check -> Tomorrow Next Time Check  :  RunStopTime Check 4->3->2->1
			 if (RunStopTime[ASM_4TH] >= ONE_DAY_TOTAL_SEC)
			g_SysSts->AmpSts.AsmTomorrowTime = RunStopTime[ASM_4TH] - ONE_DAY_TOTAL_SEC;
		else if (RunStopTime[ASM_3RD] >= ONE_DAY_TOTAL_SEC)
			g_SysSts->AmpSts.AsmTomorrowTime = RunStopTime[ASM_3RD] - ONE_DAY_TOTAL_SEC;
		else if (RunStopTime[ASM_2ND] >= ONE_DAY_TOTAL_SEC)
			g_SysSts->AmpSts.AsmTomorrowTime = RunStopTime[ASM_2ND] - ONE_DAY_TOTAL_SEC;
		else if (RunStopTime[ASM_1ST] >= ONE_DAY_TOTAL_SEC)
			g_SysSts->AmpSts.AsmTomorrowTime = RunStopTime[ASM_1ST] - ONE_DAY_TOTAL_SEC;
		else
			g_SysSts->AmpSts.AsmTomorrowTime = 0;

		//Run or Stop Check


//semgrep


				 if ( NowTime < g_SysSts->AmpSts.YesterdayTime ) 		// Yesterday One Day Over Time
				Ret = ENABLE;
			else if ( (NowTime >= RunStartTime[ASM_1ST]) && (NowTime <= RunStopTime[ASM_1ST]) ) 
				Ret = ENABLE;
			else if ( (NowTime >= RunStartTime[ASM_2ND]) && (NowTime <= RunStopTime[ASM_2ND]) )
				Ret = ENABLE;
			else if ( (NowTime >= RunStartTime[ASM_3RD]) && (NowTime <= RunStopTime[ASM_3RD]) )
				Ret = ENABLE;
			else if ( (NowTime >= RunStartTime[ASM_4TH]) && (NowTime <= RunStopTime[ASM_4TH]) )
				Ret = ENABLE;
			else
				Ret = DISABLE;
#if 1	//2020-05-06 20pncr only user Ctrl Value Check

		if (g_SysSts->AmpSts.AmpStandbyModeOneTimeEnterFlag == FALSE)	//2020-06-05 20pncr
		{
				 if (NowTime == RunStartTime[ASM_1ST]) 
				g_SysSts->AmpSts.AmpStandbyModeOneTimeEnterFlag = TRUE;	//Recontrol		//2020-06-05 20pncr
			else if (NowTime == RunStartTime[ASM_2ND])
				g_SysSts->AmpSts.AmpStandbyModeOneTimeEnterFlag = TRUE;	//Recontrol		//2020-06-05 20pncr
			else if (NowTime == RunStartTime[ASM_3RD])
				g_SysSts->AmpSts.AmpStandbyModeOneTimeEnterFlag = TRUE;	//Recontrol		//2020-06-05 20pncr
			else if (NowTime == RunStartTime[ASM_4TH])
				g_SysSts->AmpSts.AmpStandbyModeOneTimeEnterFlag = TRUE;	//Recontrol		//2020-06-05 20pncr
		}

#endif /* NEVER */
#if 0	//2020-05-06 20pncr only user Ctrl Value Check


		if (g_SysSts->AmpSts.AsmSchModeOneTimeEnterFlag == FALSE)
		{
				 if ( (NowTime >= RunStartTime[ASM_1ST]) && (NowTime <= RunStopTime[ASM_1ST]) ) 
				g_SysSts->AmpSts.NextRunTime = ASM_2ND;
			else if ( (NowTime >= RunStartTime[ASM_2ND]) && (NowTime <= RunStopTime[ASM_2ND]) )
				g_SysSts->AmpSts.NextRunTime = ASM_3RD;
			else if ( (NowTime >= RunStartTime[ASM_3RD]) && (NowTime <= RunStopTime[ASM_3RD]) )
				g_SysSts->AmpSts.NextRunTime = ASM_4TH;
			else if ( (NowTime >= RunStartTime[ASM_4TH]) && (NowTime <= RunStopTime[ASM_4TH]) )
				g_SysSts->AmpSts.NextRunTime = ASM_1ST;
			else 
				g_SysSts->AmpSts.NextRunTime = 0xFF;
		}

		if (Ret == ENABLE)
		{
			if ( (g_SysSts->AmpSts.NowRunTimeFlag == TRUE) && (g_SysSts->AmpSts.AsmSchModeOneTimeEnterFlag == FALSE) )
			{
				g_SysSts->AmpSts.AsmSchModeOneTimeEnterFlag = TRUE;	//Recontrol
				g_SysSts->AmpSts.NowRunTimeFlag = FALSE;
			}
		}



#endif /* NEVER */


		if (DebugCheckFunc(DEBUG_3TH_ASM_SCH_MODE, DEBUG_2ND_TX_ENABLE))
		{
			fw_dbgf(D_INFO, VT_MAGENTA "Ret[%d] Week[%d] Enable[%d,%d,%d,%d] NowTime[%d] YesterdayTime[%d] TomorrowTime[%d], AmpStandbyModeOneTimeEnterFlag[%d]\n" VT_END, Ret, Week, 
											g_IRoSts->AsmMultiSch.Week[Week].Mode_1st, g_IRoSts->AsmMultiSch.Week[Week].Mode_2nd,
											g_IRoSts->AsmMultiSch.Week[Week].Mode_3rd, g_IRoSts->AsmMultiSch.Week[Week].Mode_4th, NowTime, g_SysSts->AmpSts.YesterdayTime, g_SysSts->AmpSts.AsmTomorrowTime, g_SysSts->AmpSts.AmpStandbyModeOneTimeEnterFlag);
			fw_dbgf(D_INFO, VT_CYAN "1st Time[%d~%d]\n" VT_END, RunStartTime[ASM_1ST], RunStopTime[ASM_1ST]);
			fw_dbgf(D_INFO, VT_CYAN "2nd Time[%d~%d]\n" VT_END, RunStartTime[ASM_2ND], RunStopTime[ASM_2ND]);
			fw_dbgf(D_INFO, VT_CYAN "3rd Time[%d~%d]\n" VT_END, RunStartTime[ASM_3RD], RunStopTime[ASM_3RD]);
			fw_dbgf(D_INFO, VT_CYAN "4th Time[%d~%d]\n" VT_END, RunStartTime[ASM_4TH], RunStopTime[ASM_4TH]);
		}
	}
	else
	{
		Ret = DISABLE;
		if (DebugCheckFunc(DEBUG_3TH_ASM_SCH_MODE, DEBUG_2ND_TX_ENABLE))
			fw_dbgf(D_INFO, VT_MAGENTA "ASM Scheduing Mode Off[%d] Ret[%d]\n" VT_END, g_IRoSts->AsmMultiSch.ModeOnOff, Ret);
	}

	return Ret;
}

#ifdef NEVER	//2020-06-05 20pncr
INT16U AsmSchEnterPwrAvgFunc(INT8U AmpInx, void *SrcValue, void *StatsAvgValue, float *Average, INT8U EnterFlag)
{
	INT16U SCovertSrcData = 0;
	INT16U RetPwr = 0;
	INT16U AvgCnt = 5;//WORD(g_IRoSts->MimoStandbyEnterContinueTime[0], g_IRoSts->MimoStandbyEnterContinueTime[1]);

	if (EnterFlag == 0xFF)		//ASM Sch Mode
	{
		AvgCnt = 5;  //5Sec Fix
	}
	else	//Mimo Standby Mode
	{
		if (EnterFlag == TRUE) 	AvgCnt = WORD(g_IRoSts->MimoStandbyEnterContinueTime[0], g_IRoSts->MimoStandbyEnterContinueTime[1]);
		else 					AvgCnt = WORD(g_IRoSts->MimoStandbyExitContinueTime[0], g_IRoSts->MimoStandbyExitContinueTime[1]);
	}

	if (AvgCnt < 1) AvgCnt = 1;

	//Average dobule X Board Reset
	//정수부, 소수부 
	//Src
	SCovertSrcData = (INT8U)(*((INT8U *)SrcValue));
	SCovertSrcData = SCovertSrcData * 10L;
	SCovertSrcData = SCovertSrcData + (INT8U)(*((INT8U *)SrcValue+1));

	if (g_SysSts->AmpSts.AsmSchModeAvgCnt[AmpInx] == 1)	// First		//2019-08-13
	{
		*Average = SCovertSrcData;
	}
	else
	{
		*Average = ( (float)((g_SysSts->AmpSts.AsmSchModeAvgCnt[AmpInx] - 1) * *Average) + (float)SCovertSrcData ) / (float)(g_SysSts->AmpSts.AsmSchModeAvgCnt[AmpInx]);
	}
	

	//AVG
	*((INT8U *)StatsAvgValue + 0) = (INT8U)((INT16U)(*Average) / 10L);
	*((INT8U *)StatsAvgValue + 1) = (INT8U)((INT16U)(*Average) % 10L);

	if (g_SysSts->AmpSts.AsmSchModeAvgCnt[AmpInx]++ >= AvgCnt)	// 1Sec * AvgCnt = AvgCnt Sec
	{
		g_SysSts->AmpSts.AsmSchModeAvgCnt[AmpInx] = 1;		//Init
		RetPwr  = (INT16U)(*((INT8U *)StatsAvgValue + 0)) * 10L;
		RetPwr += (INT16U)(*((INT8U *)StatsAvgValue + 1));

		//g_SysSts->AmpSts.AsmSchModeFirstChkFlag[AmpInx] = FALSE;		//Avg Recheck
	}
	else
	{
		if (EnterFlag == TRUE)				
			RetPwr = 600;				//60.0dBm
		else	//Exit Power
			RetPwr = 0;					//0.0dBm
	}

	return RetPwr;
}

void AsmSchMode(INT8U *Step)
{
	// 복구 시 : SVC 수중인 FWD, RVS AMP OFF가 한 Path라도 발생 하면 Standby Mode 다 빠져 나옴.
	// 진입 시 : AMP Standby Mode 미적용 Path(SVS Path)에 AMP 알람 존재 시 Mode 미 진입
	INT8U EnterModeFlag = FALSE;
	INT8U i = 0;
	INT8U TplAtt0dBChkFlag = TRUE;	//2019-05-26 AMP,Mimo Standby mode
	INT8U TplAtt20dBChkFlag = TRUE;	//2019-05-26 AMP,Mimo Standby mode
	INT8U AsmSchRunTime = DISABLE;
//	INT8U AmpInx = 0;
	// 1Sec Check

	//USART1Printf("GreenModeRet[%d]\n",GreenModeRet);
	if( getcalctimer(g_SysSts->TimerSts.TimerAsmSchMode) >= Time1Sec )
	{
		g_SysSts->TimerSts.TimerAsmSchMode = get_tickcount();
	}
	else return;

	

	//fw_dbgf( D_COM_CK, VT_YELLOW "BroadcastTimeRecvFlag[%d] \n" VT_END, g_SysSts->BroadSts.BroadcastTimeRecvFlag);


	if (g_SysSts->BroadSts.BroadcastTimeRecvFlag != TRUE)	return;		// 한번이라도 시간 정보 받아야함.
	if (g_SysSts->BroadSts.ValidBroadcastTimeRecvFlag != TRUE)	return;		// 한번이라도 시간 정보 받아야함.

	//fw_dbgf( D_COM_CK, VT_YELLOW "InitSetFlag [%d][%d][%d][%d] \n" VT_END, g_AmpPtr[PAU_WLTE21_S_INDEX].InitSetFlag
	//																	 , g_AmpPtr[PAU_WLTE21_M_INDEX].InitSetFlag
	/////																	 , g_AmpPtr[PAU_LTE4TH_S_INDEX].InitSetFlag
	//																	 , g_AmpPtr[PAU_LTE4TH_M_INDEX].InitSetFlag);

	//Amp 초기 설정 후, amp 사용유무 상관 없음.
	if (GetiRoRcuType() == __MiBOS_IRO_MIMO)
	{
		if ( (g_AmpPtr[PAU_WLTE21_S_INX].InitSetFlag != TRUE)   || (g_AmpPtr[PAU_WLTE21_M_INX].InitSetFlag != TRUE) || 
	 		 (g_AmpPtr[PAU_2G_LTE08_S_INX].InitSetFlag != TRUE) || (g_AmpPtr[PAU_LTE08_M_INX].InitSetFlag != TRUE)  ||
	 		 (g_AmpPtr[PAU_LTE18_S_INX].InitSetFlag != TRUE)    || (g_AmpPtr[PAU_LTE18_M_INX].InitSetFlag != TRUE)  ||
	 		 (g_AmpPtr[PAU_LTE26_S_INX].InitSetFlag != TRUE)    || (g_AmpPtr[PAU_LTE26_M_INX].InitSetFlag != TRUE)  )
		{
			return;
		}

		if ( (g_AmpPtr[PAU_WLTE21_S_INX].InitSetCnt < 10)   || (g_AmpPtr[PAU_WLTE21_M_INX].InitSetCnt < 10) ||			//10Sec
			 (g_AmpPtr[PAU_2G_LTE08_S_INX].InitSetCnt < 10) || (g_AmpPtr[PAU_LTE08_M_INX].InitSetCnt < 10)  ||
			 (g_AmpPtr[PAU_LTE18_S_INX].InitSetCnt < 10)    || (g_AmpPtr[PAU_LTE18_M_INX].InitSetCnt < 10)  ||
			 (g_AmpPtr[PAU_LTE26_S_INX].InitSetCnt < 10)    || (g_AmpPtr[PAU_LTE26_M_INX].InitSetCnt < 10)  )
		{
			return;
		}
	}
	else	//Siso
	{
		if ( (g_AmpPtr[PAU_WLTE21_S_INX].InitSetFlag != TRUE)   ||
	 		 (g_AmpPtr[PAU_2G_LTE08_S_INX].InitSetFlag != TRUE) ||
	 		 (g_AmpPtr[PAU_LTE18_S_INX].InitSetFlag != TRUE)    ||
	 		 (g_AmpPtr[PAU_LTE26_S_INX].InitSetFlag != TRUE)    )
		{
			return;
		}

		if ( (g_AmpPtr[PAU_WLTE21_S_INX].InitSetCnt < 10)   ||			//10Sec
			 (g_AmpPtr[PAU_2G_LTE08_S_INX].InitSetCnt < 10) ||
			 (g_AmpPtr[PAU_LTE18_S_INX].InitSetCnt < 10)    ||
			 (g_AmpPtr[PAU_LTE26_S_INX].InitSetCnt < 10)    )
		{
			return;
		}
	}

	//Time Update 
	AsmSchRunTime = AsmSchRunTimeCheck();
	
	//ASM Sch Mode Enter -> Alarm or Emergency Exit Check
	if (g_SysSts->AmpSts.CurAsmSchModeTime != AsmSchRunTime)
	{
		g_SysSts->AmpSts.CurAsmSchModeTime = AsmSchRunTime;

		if (AsmSchRunTime == DISABLE)	//Time Over
		{
			g_SysSts->AmpSts.AsmSchModeOneTimeEnterFlag = FALSE;	//Mode Stop
		}
		else
		{
			g_SysSts->AmpSts.AsmSchModeOneTimeEnterFlag = TRUE;		//Re Running
		}
	}

	//if (g_IRoSts->MimoStandbyModeOnOff != ENABLE)
	{
		//Power 5SEC AVG Check 5SEC
		g_SysSts->AmpSts.AsmSchModeAvgPwr[PAU_WLTE21_S_INX]
			= AsmSchEnterPwrAvgFunc(PAU_WLTE21_S_INX, &g_IRoSts->FwdPwr_WLte21_S, &g_SysSts->AmpSts.AsmSchModePwrAvg[PAU_WLTE21_S_INX][0], &g_SysSts->AmpSts.AsmSchModePwrAvgVal[PAU_WLTE21_S_INX], 0xFF);

		g_SysSts->AmpSts.AsmSchModeAvgPwr[PAU_LTE26_S_INX]
			= AsmSchEnterPwrAvgFunc(PAU_LTE26_S_INX, &g_IRoSts->FwdPwr_Lte26_20M_10M_S, &g_SysSts->AmpSts.AsmSchModePwrAvg[PAU_LTE26_S_INX][0],&g_SysSts->AmpSts.AsmSchModePwrAvgVal[PAU_LTE26_S_INX], 0xFF);
		
		g_SysSts->AmpSts.AsmSchModeAvgPwr[PAU_2G_LTE08_S_INX]
			= AsmSchEnterPwrAvgFunc(PAU_2G_LTE08_S_INX, &g_IRoSts->FwdPwr_2G_Lte08_S, &g_SysSts->AmpSts.AsmSchModePwrAvg[PAU_2G_LTE08_S_INX][0], &g_SysSts->AmpSts.AsmSchModePwrAvgVal[PAU_2G_LTE08_S_INX], 0xFF);
		
		g_SysSts->AmpSts.AsmSchModeAvgPwr[PAU_LTE18_S_INX]
			= AsmSchEnterPwrAvgFunc(PAU_LTE18_S_INX, &g_IRoSts->FwdPwr_Lte18_S, &g_SysSts->AmpSts.AsmSchModePwrAvg[PAU_LTE18_S_INX][0], &g_SysSts->AmpSts.AsmSchModePwrAvgVal[PAU_LTE18_S_INX], 0xFF);

		if (GetiRoRcuType() == __MiBOS_IRO_MIMO)
		{
			g_SysSts->AmpSts.AsmSchModeAvgPwr[PAU_WLTE21_M_INX]
				= AsmSchEnterPwrAvgFunc(PAU_WLTE21_M_INX, &g_IRoSts->FwdPwr_WLte21_M, &g_SysSts->AmpSts.AsmSchModePwrAvg[PAU_WLTE21_M_INX][0], &g_SysSts->AmpSts.AsmSchModePwrAvgVal[PAU_WLTE21_M_INX], 0xFF);

			g_SysSts->AmpSts.AsmSchModeAvgPwr[PAU_LTE26_M_INX]
				= AsmSchEnterPwrAvgFunc(PAU_LTE26_M_INX, &g_IRoSts->FwdPwr_Lte26_20M_10M_M, &g_SysSts->AmpSts.AsmSchModePwrAvg[PAU_LTE26_M_INX][0], &g_SysSts->AmpSts.AsmSchModePwrAvgVal[PAU_LTE26_M_INX], 0xFF);
			
			g_SysSts->AmpSts.AsmSchModeAvgPwr[PAU_LTE08_M_INX]
				= AsmSchEnterPwrAvgFunc(PAU_LTE08_M_INX, &g_IRoSts->FwdPwr_Lte08_M, &g_SysSts->AmpSts.AsmSchModePwrAvg[PAU_LTE08_M_INX][0], &g_SysSts->AmpSts.AsmSchModePwrAvgVal[PAU_LTE08_M_INX], 0xFF);
			
			g_SysSts->AmpSts.AsmSchModeAvgPwr[PAU_LTE18_M_INX]
				= AsmSchEnterPwrAvgFunc(PAU_LTE18_M_INX, &g_IRoSts->FwdPwr_Lte18_M, &g_SysSts->AmpSts.AsmSchModePwrAvg[PAU_LTE18_M_INX][0], &g_SysSts->AmpSts.AsmSchModePwrAvgVal[PAU_LTE18_M_INX], 0xFF);
		}
	}

	if (DebugCheckFunc(DEBUG_3TH_ASM_SCH_MODE, DEBUG_2ND_TX_ENABLE))
	{
		fw_dbgfl( D_COM_CK, VT_YELLOW "Step[%d], AsmSchRunTime[%d], BattExtModeStep[%d], MimoStandbyModeSts[%d], AsmSchModeOneTimeEnterFlag[%d]\n" VT_END, *Step, AsmSchRunTime,
										g_SysSts->AmpSts.BattExtModeStep, g_IRoSts->MimoStandbyModeSts, g_SysSts->AmpSts.AsmSchModeOneTimeEnterFlag);

		fw_dbgfl( D_COM_CK, VT_GREEN "Sum Alarm[%d, %d] pd,dig Alm[%d]\n" VT_END, AmpRecoverySumAlarmCheck(TRUE, FALSE, ASM_SCH_ON_MODE), 
																				 AmpRecoverySumAlarmCheck(FALSE, FALSE, ASM_SCH_ON_MODE), Pd_Dig_Alm_Check());	//2020-04-29 20pncr		

		fw_dbgfl( D_COM_CK, VT_MAGENTA "AsmSchModeTplAttn[%d : %d,%d,%d,%d,%d,%d,%d,%d]\n" VT_END, g_SysSts->AmpSts.AsmSchModeEmergencyClearTplAtt,
								g_SysSts->AmpSts.AsmSchModeTplAttn[PAU_WLTE21_S_INX], g_SysSts->AmpSts.AsmSchModeTplAttn[PAU_2G_LTE08_S_INX], 
								g_SysSts->AmpSts.AsmSchModeTplAttn[PAU_LTE18_S_INX],  g_SysSts->AmpSts.AsmSchModeTplAttn[PAU_LTE26_S_INX], 
								g_SysSts->AmpSts.AsmSchModeTplAttn[PAU_WLTE21_M_INX], g_SysSts->AmpSts.AsmSchModeTplAttn[PAU_LTE08_M_INX], 
								g_SysSts->AmpSts.AsmSchModeTplAttn[PAU_LTE18_M_INX],  g_SysSts->AmpSts.AsmSchModeTplAttn[PAU_LTE26_M_INX]);

		fw_dbgfl( D_COM_CK, VT_CYAN "AVG Pwr[%d,%d,%d,%d,%d,%d,%d,%d] Cnt[%d,%d,%d,%d,%d,%d,%d,%d]\n" VT_END, 
																	g_SysSts->AmpSts.AsmSchModeAvgPwr[PAU_WLTE21_S_INX], 
																	g_SysSts->AmpSts.AsmSchModeAvgPwr[PAU_2G_LTE08_S_INX], 
																	g_SysSts->AmpSts.AsmSchModeAvgPwr[PAU_LTE18_S_INX], 
																	g_SysSts->AmpSts.AsmSchModeAvgPwr[PAU_LTE26_S_INX],
																	g_SysSts->AmpSts.AsmSchModeAvgPwr[PAU_WLTE21_M_INX], 
																	g_SysSts->AmpSts.AsmSchModeAvgPwr[PAU_LTE08_M_INX], 
																	g_SysSts->AmpSts.AsmSchModeAvgPwr[PAU_LTE18_M_INX], 
																	g_SysSts->AmpSts.AsmSchModeAvgPwr[PAU_LTE26_M_INX],
																	g_SysSts->AmpSts.AsmSchModeAvgCnt[PAU_WLTE21_S_INX], 
																	g_SysSts->AmpSts.AsmSchModeAvgCnt[PAU_2G_LTE08_S_INX], 
																	g_SysSts->AmpSts.AsmSchModeAvgCnt[PAU_LTE18_S_INX], 
																	g_SysSts->AmpSts.AsmSchModeAvgCnt[PAU_LTE26_S_INX],
																	g_SysSts->AmpSts.AsmSchModeAvgCnt[PAU_WLTE21_M_INX], 
																	g_SysSts->AmpSts.AsmSchModeAvgCnt[PAU_LTE08_M_INX], 
																	g_SysSts->AmpSts.AsmSchModeAvgCnt[PAU_LTE18_M_INX], 
																	g_SysSts->AmpSts.AsmSchModeAvgCnt[PAU_LTE26_M_INX]);
	}

	
	
	switch(*Step)
	{
		case AMP_STANDBY_MODE_INIT_CHECK:
		{
			if ((g_SysSts->AmpSts.BattExtModeStep == BATT_AC_ALM_CHECK) && (AsmSchRunTime == ENABLE) && (g_IRoSts->MimoStandbyModeSts != ENABLE) &&
				(AmpRecoverySumAlarmCheck(TRUE, FALSE, ASM_SCH_ON_MODE) == NORMAL) && (g_SysSts->AmpSts.AsmSchModeOneTimeEnterFlag == TRUE) )		//2020-04-29 20pncr		
			{
				if (++g_SysSts->AmpSts.AsmSchModeFirstCnt > 6)
				{
					g_SysSts->AmpSts.AsmSchModeFirstCnt = 0;
					*Step = AMP_STANDBY_MODE_ENTER_TIME_CHECK;
				}
			}
			else g_SysSts->AmpSts.AsmSchModeFirstCnt = 0;
			
			if (g_IRoSts->AmpStandbyModeOnOff != ENABLE)	//2020-05-06 20pncr
				g_IRoSts->AmpStandbyModeSts = DISABLE;	

			g_SysSts->AmpSts.AsmSchModeSumAlmCnt = 0; 	//Clear
		}
		break;

		case AMP_STANDBY_MODE_ENTER_TIME_CHECK:
		{
			if ((g_SysSts->AmpSts.BattExtModeStep == BATT_AC_ALM_CHECK) && (AsmSchRunTime == ENABLE) && (g_IRoSts->MimoStandbyModeSts != ENABLE) &&
				(AmpRecoverySumAlarmCheck(TRUE, FALSE, ASM_SCH_ON_MODE) == NORMAL) && (g_SysSts->AmpSts.AsmSchModeOneTimeEnterFlag == TRUE) )		//2020-04-29 20pncr		
			{
				g_IRoSts->AmpStandbyModeSts = ENABLE;		
				g_SysSts->AmpSts.AsmSchModeEmergencyClearTplAtt = ATTN_0DB;		//Clear
				*Step = AMP_STANDBY_MODE_TPL_ATT_INC_CTRL;	

				for (i = 0; i <PAU_MAX; i++)
				{
					g_SysSts->AmpSts.AsmSchModeEmergencyClearTpl20dBAttChk[i] = FALSE;
				}	
			}
			else
			{
				g_SysSts->AmpSts.AmdStandbyModeFirstCnt = 0;
				g_SysSts->AmpSts.AsmSchModeEmergencyClearTplAtt = ATTN_0DB;		//2020-05-18 20pncr //Clear
				*Step = AMP_STANDBY_MODE_TPL_ATT_DEC_CTRL;	//2020-04-16 20pncr	*Step = AMP_STANDBY_MODE_INIT_CHECK;
			}
			//2020-04-16 20pncr g_IRoSts->AmpStandbyModeSts = DISABLE;	
			
		}
		break;


		case AMP_STANDBY_MODE_TPL_ATT_INC_CTRL:

			if (g_IRoSts->AmpStandbyModePath.PAU_LTE21_S == ENABLE)
			{
				g_SysSts->AmpSts.AsmSchModeEnterFlag[PAU_WLTE21_S_INX] = TRUE;	
				if (CompAttnConvData(g_IRoSts->FwdOutAttn_WLte21_S, g_SysSts->AmpSts.AsmSchModeEmergencyClearTplAtt, 0, ATTN_20DB) < ATTN_20DB)
					g_SysSts->AmpSts.AsmSchModeTplAttn[PAU_WLTE21_S_INX] = g_SysSts->AmpSts.AsmSchModeEmergencyClearTplAtt;
				else	//20dB
				{
					if (g_SysSts->AmpSts.AsmSchModeEmergencyClearTpl20dBAttChk[PAU_WLTE21_S_INX] == FALSE)
					{
						g_SysSts->AmpSts.AsmSchModeTplAttn[PAU_WLTE21_S_INX] = g_SysSts->AmpSts.AsmSchModeEmergencyClearTplAtt;
						g_SysSts->AmpSts.AsmSchModeEmergencyClearTpl20dBAttChk[PAU_WLTE21_S_INX] = TRUE;
					}
				}
			}
			else g_SysSts->AmpSts.AsmSchModeEmergencyClearTpl20dBAttChk[PAU_WLTE21_S_INX] = TRUE;
			
			if (g_IRoSts->AmpStandbyModePath.PAU_2G_LTE08_S == ENABLE)
			{
				g_SysSts->AmpSts.AsmSchModeEnterFlag[PAU_2G_LTE08_S_INX] = TRUE;	
				if (CompAttnConvData(g_IRoSts->FwdOutAttn_2G_Lte08_S, g_SysSts->AmpSts.AsmSchModeEmergencyClearTplAtt, 0, ATTN_20DB) < ATTN_20DB)
					g_SysSts->AmpSts.AsmSchModeTplAttn[PAU_2G_LTE08_S_INX] = g_SysSts->AmpSts.AsmSchModeEmergencyClearTplAtt;
				else
				{
					if (g_SysSts->AmpSts.AsmSchModeEmergencyClearTpl20dBAttChk[PAU_2G_LTE08_S_INX] == FALSE)
					{
						g_SysSts->AmpSts.AsmSchModeTplAttn[PAU_2G_LTE08_S_INX] = g_SysSts->AmpSts.AsmSchModeEmergencyClearTplAtt;
						g_SysSts->AmpSts.AsmSchModeEmergencyClearTpl20dBAttChk[PAU_2G_LTE08_S_INX] = TRUE;
					}
				}						
			}
			else g_SysSts->AmpSts.AsmSchModeEmergencyClearTpl20dBAttChk[PAU_2G_LTE08_S_INX] = TRUE;
			
			if (g_IRoSts->AmpStandbyModePath.PAU_LTE18_S == ENABLE)
			{
				g_SysSts->AmpSts.AsmSchModeEnterFlag[PAU_LTE18_S_INX] = TRUE;	
				if (CompAttnConvData(g_IRoSts->FwdOutAttn_Lte18_S, g_SysSts->AmpSts.AsmSchModeEmergencyClearTplAtt, 0, ATTN_20DB) < ATTN_20DB)
					g_SysSts->AmpSts.AsmSchModeTplAttn[PAU_LTE18_S_INX] = g_SysSts->AmpSts.AsmSchModeEmergencyClearTplAtt;
				else
				{
					if (g_SysSts->AmpSts.AsmSchModeEmergencyClearTpl20dBAttChk[PAU_LTE18_S_INX] == FALSE)
					{
						g_SysSts->AmpSts.AsmSchModeTplAttn[PAU_LTE18_S_INX] = g_SysSts->AmpSts.AsmSchModeEmergencyClearTplAtt;
						g_SysSts->AmpSts.AsmSchModeEmergencyClearTpl20dBAttChk[PAU_LTE18_S_INX] = TRUE;
					}
				}								
			}
			else g_SysSts->AmpSts.AsmSchModeEmergencyClearTpl20dBAttChk[PAU_LTE18_S_INX] = TRUE;
			
			if (g_IRoSts->AmpStandbyModePath.PAU_LTE26_S == ENABLE)
			{
				g_SysSts->AmpSts.AsmSchModeEnterFlag[PAU_LTE26_S_INX] = TRUE;	
				if (CompAttnConvData(g_IRoSts->FwdOutAttn_Lte26_20M_10M_S, g_SysSts->AmpSts.AsmSchModeEmergencyClearTplAtt, 0, ATTN_20DB) < ATTN_20DB)
					g_SysSts->AmpSts.AsmSchModeTplAttn[PAU_LTE26_S_INX] = g_SysSts->AmpSts.AsmSchModeEmergencyClearTplAtt;
				else
				{
					if (g_SysSts->AmpSts.AsmSchModeEmergencyClearTpl20dBAttChk[PAU_LTE26_S_INX] == FALSE)
					{
						g_SysSts->AmpSts.AsmSchModeTplAttn[PAU_LTE26_S_INX] = g_SysSts->AmpSts.AsmSchModeEmergencyClearTplAtt;
						g_SysSts->AmpSts.AsmSchModeEmergencyClearTpl20dBAttChk[PAU_LTE26_S_INX] = TRUE;
					}	
				}
			}
			else g_SysSts->AmpSts.AsmSchModeEmergencyClearTpl20dBAttChk[PAU_LTE26_S_INX] = TRUE;

			if (GetiRoRcuType() == __MiBOS_IRO_MIMO)
			{
				if (g_IRoSts->AmpStandbyModePath.PAU_LTE21_M == ENABLE)
				{
					g_SysSts->AmpSts.AsmSchModeEnterFlag[PAU_WLTE21_M_INX] = TRUE;	
					if (CompAttnConvData(g_IRoSts->FwdOutAttn_WLte21_M, g_SysSts->AmpSts.AsmSchModeEmergencyClearTplAtt, 0, ATTN_20DB) < ATTN_20DB)
						g_SysSts->AmpSts.AsmSchModeTplAttn[PAU_WLTE21_M_INX] = g_SysSts->AmpSts.AsmSchModeEmergencyClearTplAtt;
					else
					{
						if (g_SysSts->AmpSts.AsmSchModeEmergencyClearTpl20dBAttChk[PAU_WLTE21_M_INX] == FALSE)
						{
							g_SysSts->AmpSts.AsmSchModeTplAttn[PAU_WLTE21_M_INX] = g_SysSts->AmpSts.AsmSchModeEmergencyClearTplAtt;
							g_SysSts->AmpSts.AsmSchModeEmergencyClearTpl20dBAttChk[PAU_WLTE21_M_INX] = TRUE;
						}	
					}							
				}
				else g_SysSts->AmpSts.AsmSchModeEmergencyClearTpl20dBAttChk[PAU_WLTE21_M_INX] = TRUE;
				
				if (g_IRoSts->AmpStandbyModePath.PAU_LTE08_M == ENABLE)
				{
					g_SysSts->AmpSts.AsmSchModeEnterFlag[PAU_LTE08_M_INX] = TRUE;	
					if (CompAttnConvData(g_IRoSts->FwdOutAttn_Lte08_M, g_SysSts->AmpSts.AsmSchModeEmergencyClearTplAtt, 0, ATTN_20DB) < ATTN_20DB)
						g_SysSts->AmpSts.AsmSchModeTplAttn[PAU_LTE08_M_INX] = g_SysSts->AmpSts.AsmSchModeEmergencyClearTplAtt;
					else
					{
						if (g_SysSts->AmpSts.AsmSchModeEmergencyClearTpl20dBAttChk[PAU_LTE08_M_INX] == FALSE)
						{
							g_SysSts->AmpSts.AsmSchModeTplAttn[PAU_LTE08_M_INX] = g_SysSts->AmpSts.AsmSchModeEmergencyClearTplAtt;
							g_SysSts->AmpSts.AsmSchModeEmergencyClearTpl20dBAttChk[PAU_LTE08_M_INX] = TRUE;
						}	
					}						
				}
				else g_SysSts->AmpSts.AsmSchModeEmergencyClearTpl20dBAttChk[PAU_LTE08_M_INX] = TRUE;
				
				if (g_IRoSts->AmpStandbyModePath.PAU_LTE18_M == ENABLE)
				{
					g_SysSts->AmpSts.AsmSchModeEnterFlag[PAU_LTE18_M_INX] = TRUE;	
					if (CompAttnConvData(g_IRoSts->FwdOutAttn_Lte18_M, g_SysSts->AmpSts.AsmSchModeEmergencyClearTplAtt, 0, ATTN_20DB) < ATTN_20DB)
						g_SysSts->AmpSts.AsmSchModeTplAttn[PAU_LTE18_M_INX] = g_SysSts->AmpSts.AsmSchModeEmergencyClearTplAtt;
					else
					{
						if (g_SysSts->AmpSts.AsmSchModeEmergencyClearTpl20dBAttChk[PAU_LTE18_M_INX] == FALSE)
						{
							g_SysSts->AmpSts.AsmSchModeTplAttn[PAU_LTE18_M_INX] = g_SysSts->AmpSts.AsmSchModeEmergencyClearTplAtt;
							g_SysSts->AmpSts.AsmSchModeEmergencyClearTpl20dBAttChk[PAU_LTE18_M_INX] = TRUE;
						}	
					}						
				}
				else g_SysSts->AmpSts.AsmSchModeEmergencyClearTpl20dBAttChk[PAU_LTE18_M_INX] = TRUE;
				
				if (g_IRoSts->AmpStandbyModePath.PAU_LTE26_M == ENABLE)
				{
					g_SysSts->AmpSts.AsmSchModeEnterFlag[PAU_LTE26_M_INX] = TRUE;	
					if (CompAttnConvData(g_IRoSts->FwdOutAttn_Lte26_20M_10M_M, g_SysSts->AmpSts.AsmSchModeEmergencyClearTplAtt, 0, ATTN_20DB) < ATTN_20DB)
						g_SysSts->AmpSts.AsmSchModeTplAttn[PAU_LTE26_M_INX] = g_SysSts->AmpSts.AsmSchModeEmergencyClearTplAtt;
					else
					{
						if (g_SysSts->AmpSts.AsmSchModeEmergencyClearTpl20dBAttChk[PAU_LTE26_M_INX] == FALSE)
						{
							g_SysSts->AmpSts.AsmSchModeTplAttn[PAU_LTE26_M_INX] = g_SysSts->AmpSts.AsmSchModeEmergencyClearTplAtt;
							g_SysSts->AmpSts.AsmSchModeEmergencyClearTpl20dBAttChk[PAU_LTE26_M_INX] = TRUE;
						}	
					}						
				}
				else g_SysSts->AmpSts.AsmSchModeEmergencyClearTpl20dBAttChk[PAU_LTE26_M_INX] = TRUE;
			}
			else
			{	
				g_SysSts->AmpSts.AsmSchModeEmergencyClearTpl20dBAttChk[PAU_WLTE21_M_INX] = TRUE;
				g_SysSts->AmpSts.AsmSchModeEmergencyClearTpl20dBAttChk[PAU_LTE08_M_INX] = TRUE;
				g_SysSts->AmpSts.AsmSchModeEmergencyClearTpl20dBAttChk[PAU_LTE18_M_INX] = TRUE;
				g_SysSts->AmpSts.AsmSchModeEmergencyClearTpl20dBAttChk[PAU_LTE26_M_INX] = TRUE;
				g_SysSts->AmpSts.AsmSchModeTplAttn[PAU_WLTE21_M_INX] = ATTN_0DB;
				g_SysSts->AmpSts.AsmSchModeTplAttn[PAU_LTE08_M_INX] = ATTN_0DB;
				g_SysSts->AmpSts.AsmSchModeTplAttn[PAU_LTE18_M_INX] = ATTN_0DB;
				g_SysSts->AmpSts.AsmSchModeTplAttn[PAU_LTE26_M_INX] = ATTN_0DB;
			}

			
			TplAtt20dBChkFlag = TRUE;
			
			for ( i = 0; i < PAU_MAX; i++)
			{
 				if (g_SysSts->AmpSts.AsmSchModeEmergencyClearTpl20dBAttChk[i] != TRUE) TplAtt20dBChkFlag = FALSE;
 			}
 
 			if (TplAtt20dBChkFlag == TRUE)
 			{
 				g_SysSts->AmpSts.AsmScModeEmergencyAlmChkFlag = FALSE;
 
 				g_SysSts->AmpSts.AsmSchModeAvgCnt[PAU_WLTE21_S_INX] = 0;		//Init
 				g_SysSts->AmpSts.AsmSchModeAvgCnt[PAU_2G_LTE08_S_INX] = 0;		//Init
 				g_SysSts->AmpSts.AsmSchModeAvgCnt[PAU_LTE18_S_INX] = 0;			//Init
 				g_SysSts->AmpSts.AsmSchModeAvgCnt[PAU_LTE26_S_INX] = 0;			//Init
 
 				g_SysSts->AmpSts.AsmSchModeAvgCnt[PAU_WLTE21_M_INX] = 0;		//Init
 				g_SysSts->AmpSts.AsmSchModeAvgCnt[PAU_LTE08_M_INX] = 0;			//Init
 				g_SysSts->AmpSts.AsmSchModeAvgCnt[PAU_LTE18_M_INX] = 0;			//Init
 				g_SysSts->AmpSts.AsmSchModeAvgCnt[PAU_LTE26_M_INX] = 0;			//Init
				
				*Step = AMP_STANDBY_MODE_AMP_OFF;
			}

			g_SysSts->AmpSts.AsmSchModeEmergencyClearTplAtt += ATTN_1DB;

			if (g_SysSts->AmpSts.AsmSchModeEmergencyClearTplAtt >= ATTN_20DB) g_SysSts->AmpSts.AsmSchModeEmergencyClearTplAtt = ATTN_20DB;		//Over Flow Check


			if (DebugCheckFunc(DEBUG_3TH_ASM_SCH_MODE, DEBUG_2ND_TX_ENABLE))
			{
				fw_dbgfl( D_COM_CK, VT_CYAN "Add Att[%d] Tpl20dBAttChk[%d,%d,%d,%d,%d,%d,%d,%d] Main Att[%d,%d,%d,%d,%d,%d,%d,%d]\n" VT_END, g_SysSts->AmpSts.AsmSchModeEmergencyClearTplAtt,
																			g_SysSts->AmpSts.AsmSchModeEmergencyClearTpl20dBAttChk[PAU_WLTE21_S_INX], 
																			g_SysSts->AmpSts.AsmSchModeEmergencyClearTpl20dBAttChk[PAU_2G_LTE08_S_INX],
																			g_SysSts->AmpSts.AsmSchModeEmergencyClearTpl20dBAttChk[PAU_LTE18_S_INX], 
																			g_SysSts->AmpSts.AsmSchModeEmergencyClearTpl20dBAttChk[PAU_LTE26_S_INX],
																			g_SysSts->AmpSts.AsmSchModeEmergencyClearTpl20dBAttChk[PAU_WLTE21_M_INX], 
																			g_SysSts->AmpSts.AsmSchModeEmergencyClearTpl20dBAttChk[PAU_LTE08_M_INX], 
																			g_SysSts->AmpSts.AsmSchModeEmergencyClearTpl20dBAttChk[PAU_LTE18_M_INX], 
																			g_SysSts->AmpSts.AsmSchModeEmergencyClearTpl20dBAttChk[PAU_LTE26_M_INX],
																			g_IRoSts->FwdOutAttn_WLte21_S, 
																			g_IRoSts->FwdOutAttn_2G_Lte08_S,
																			g_IRoSts->FwdOutAttn_Lte18_S, 
																			g_IRoSts->FwdOutAttn_Lte26_20M_10M_S,
																			g_IRoSts->FwdOutAttn_WLte21_M, 
																			g_IRoSts->FwdOutAttn_Lte08_M, 
																			g_IRoSts->FwdOutAttn_Lte18_M, 
																			g_IRoSts->FwdOutAttn_Lte26_20M_10M_M);
			}
					
		break;	
		
		case AMP_STANDBY_MODE_AMP_OFF:
		{
			EnterModeFlag = FALSE;
			
			//2016-07-03	
			if ((AmpRecoverySumAlarmCheck(TRUE, FALSE, ASM_SCH_ON_MODE) == ALARM) && (g_SysSts->AmpSts.AsmSchModeOneTimeEnterFlag == TRUE))		//2020-04-29 20pncr		
			{
				g_SysSts->AmpSts.AmdStandbyModeFirstCnt = 0;
				*Step = AMP_STANDBY_MODE_TPL_ATT_DEC_CTRL;	////2019-05-26 AMP,Mimo Standby mode		AMP_STANDBY_MODE_INIT_CHECK;
				g_SysSts->AmpSts.AsmSchModeEmergencyClearTplAttCnt = 0; //2019-05-26 AMP,Mimo Standby mode
			}
			//
			else
			{				
				g_IRoSts->AmpStandbyModeSts = ENABLE;	

				AmpStandByModeEnterChk(PAU_WLTE21_S_INX, 	&EnterModeFlag);
				AmpStandByModeEnterChk(PAU_2G_LTE08_S_INX, 	&EnterModeFlag);
				AmpStandByModeEnterChk(PAU_LTE18_S_INX, 	&EnterModeFlag);
				AmpStandByModeEnterChk(PAU_LTE26_S_INX, 	&EnterModeFlag);
				
				if (GetiRoRcuType() == __MiBOS_IRO_MIMO)
				{
					AmpStandByModeEnterChk(PAU_WLTE21_M_INX, 	&EnterModeFlag);
					AmpStandByModeEnterChk(PAU_LTE08_M_INX, 	&EnterModeFlag);
					AmpStandByModeEnterChk(PAU_LTE18_M_INX, 	&EnterModeFlag);
					AmpStandByModeEnterChk(PAU_LTE26_M_INX, 	&EnterModeFlag);
				}

				if (EnterModeFlag)
				{
					*Step = AMP_STANDBY_MODE_OUT_TIME_CHECK;
				}
				else
				{
					*Step = AMP_STANDBY_MODE_ENTER_TIME_CHECK;
				}
			}

			g_SysSts->AmpSts.AsmSchModeSumAlmCnt = 0; 	//Clear
		}
		break;		

		case AMP_STANDBY_MODE_OUT_TIME_CHECK:
		{
			if (AsmSchRunTime == ENABLE)		//running
			{	
			
				if (g_SysSts->AmpSts.AmpStandbyModeCurrAlarm[PAU_WLTE21_S_INX] != AmpRecoverySumAlarmCheck(FALSE, TRUE, ASM_SCH_ON_MODE))	//2020-04-29 20pncr		
				{
					g_SysSts->AmpSts.AmpStandbyModeCurrAlarm[PAU_WLTE21_S_INX] = AmpRecoverySumAlarmCheck(FALSE, TRUE, ASM_SCH_ON_MODE);	//2020-04-29 20pncr			
					g_SysSts->AmpSts.currAmpStandbyModePath.PAU_LTE21_S = ~g_IRoSts->AmpStandbyModePath.PAU_LTE21_S;
				}
				if (g_SysSts->AmpSts.AmpStandbyModeCurrAlarm[PAU_2G_LTE08_S_INX] != AmpRecoverySumAlarmCheck(FALSE, TRUE, ASM_SCH_ON_MODE))	//2020-04-29 20pncr		
				{
					g_SysSts->AmpSts.AmpStandbyModeCurrAlarm[PAU_2G_LTE08_S_INX] = AmpRecoverySumAlarmCheck(FALSE, TRUE, ASM_SCH_ON_MODE);	//2020-04-29 20pncr			
					g_SysSts->AmpSts.currAmpStandbyModePath.PAU_2G_LTE08_S = ~g_IRoSts->AmpStandbyModePath.PAU_2G_LTE08_S;
				}
				if (g_SysSts->AmpSts.AmpStandbyModeCurrAlarm[PAU_LTE18_S_INX] != AmpRecoverySumAlarmCheck(FALSE, TRUE, ASM_SCH_ON_MODE))	//2020-04-29 20pncr		
				{
					g_SysSts->AmpSts.AmpStandbyModeCurrAlarm[PAU_LTE18_S_INX] = AmpRecoverySumAlarmCheck(FALSE, TRUE, ASM_SCH_ON_MODE);		//2020-04-29 20pncr		
					g_SysSts->AmpSts.currAmpStandbyModePath.PAU_LTE18_S = ~g_IRoSts->AmpStandbyModePath.PAU_LTE18_S;
				}
				if (g_SysSts->AmpSts.AmpStandbyModeCurrAlarm[PAU_LTE26_S_INX] != AmpRecoverySumAlarmCheck(FALSE, TRUE, ASM_SCH_ON_MODE))	//2020-04-29 20pncr		
				{
					g_SysSts->AmpSts.AmpStandbyModeCurrAlarm[PAU_LTE26_S_INX] = AmpRecoverySumAlarmCheck(FALSE, TRUE, ASM_SCH_ON_MODE);		//2020-04-29 20pncr		
					g_SysSts->AmpSts.currAmpStandbyModePath.PAU_LTE26_S = ~g_IRoSts->AmpStandbyModePath.PAU_LTE26_S;
				}

				if (GetiRoRcuType() == __MiBOS_IRO_MIMO)
				{
					if (g_SysSts->AmpSts.AmpStandbyModeCurrAlarm[PAU_WLTE21_M_INX] != AmpRecoverySumAlarmCheck(FALSE, TRUE, ASM_SCH_ON_MODE))	//2020-04-29 20pncr		
					{
						g_SysSts->AmpSts.AmpStandbyModeCurrAlarm[PAU_WLTE21_M_INX] = AmpRecoverySumAlarmCheck(FALSE, TRUE, ASM_SCH_ON_MODE);	//2020-04-29 20pncr			
						g_SysSts->AmpSts.currAmpStandbyModePath.PAU_LTE21_M = ~g_IRoSts->AmpStandbyModePath.PAU_LTE21_M;
					}
					if (g_SysSts->AmpSts.AmpStandbyModeCurrAlarm[PAU_LTE08_M_INX] != AmpRecoverySumAlarmCheck(FALSE, TRUE, ASM_SCH_ON_MODE))	//2020-04-29 20pncr		
					{
						g_SysSts->AmpSts.AmpStandbyModeCurrAlarm[PAU_LTE08_M_INX] = AmpRecoverySumAlarmCheck(FALSE, TRUE, ASM_SCH_ON_MODE);		//2020-04-29 20pncr		
						g_SysSts->AmpSts.currAmpStandbyModePath.PAU_LTE08_M = ~g_IRoSts->AmpStandbyModePath.PAU_LTE08_M;
					}
					if (g_SysSts->AmpSts.AmpStandbyModeCurrAlarm[PAU_LTE18_M_INX] != AmpRecoverySumAlarmCheck(FALSE, TRUE, ASM_SCH_ON_MODE))	//2020-04-29 20pncr		
					{
						g_SysSts->AmpSts.AmpStandbyModeCurrAlarm[PAU_LTE18_M_INX] = AmpRecoverySumAlarmCheck(FALSE, TRUE, ASM_SCH_ON_MODE);		//2020-04-29 20pncr		
						g_SysSts->AmpSts.currAmpStandbyModePath.PAU_LTE18_M = ~g_IRoSts->AmpStandbyModePath.PAU_LTE18_M;
					}
					if (g_SysSts->AmpSts.AmpStandbyModeCurrAlarm[PAU_LTE26_M_INX] != AmpRecoverySumAlarmCheck(FALSE, TRUE, ASM_SCH_ON_MODE))	//2020-04-29 20pncr		
					{
						g_SysSts->AmpSts.AmpStandbyModeCurrAlarm[PAU_LTE26_M_INX] = AmpRecoverySumAlarmCheck(FALSE, TRUE, ASM_SCH_ON_MODE);		//2020-04-29 20pncr		
						g_SysSts->AmpSts.currAmpStandbyModePath.PAU_LTE26_M = ~g_IRoSts->AmpStandbyModePath.PAU_LTE26_M;
					}
				}
			 
				if ( (g_SysSts->AmpSts.currAmpStandbyModePath.PAU_LTE21_S 		!= g_IRoSts->AmpStandbyModePath.PAU_LTE21_S) 	||
					 (g_SysSts->AmpSts.currAmpStandbyModePath.PAU_2G_LTE08_S 	!= g_IRoSts->AmpStandbyModePath.PAU_2G_LTE08_S) || 
				 	 (g_SysSts->AmpSts.currAmpStandbyModePath.PAU_LTE18_S 		!= g_IRoSts->AmpStandbyModePath.PAU_LTE18_S) 	|| 
					 (g_SysSts->AmpSts.currAmpStandbyModePath.PAU_LTE26_S 		!= g_IRoSts->AmpStandbyModePath.PAU_LTE26_S) 	|| 

					 ( (GetiRoRcuType() == __MiBOS_IRO_MIMO) &&
					   ( (g_SysSts->AmpSts.currAmpStandbyModePath.PAU_LTE21_M 	!= g_IRoSts->AmpStandbyModePath.PAU_LTE21_M) || 
						 (g_SysSts->AmpSts.currAmpStandbyModePath.PAU_LTE08_M 	!= g_IRoSts->AmpStandbyModePath.PAU_LTE08_M) || 
					 	 (g_SysSts->AmpSts.currAmpStandbyModePath.PAU_LTE18_M 	!= g_IRoSts->AmpStandbyModePath.PAU_LTE18_M) || 
					 	 (g_SysSts->AmpSts.currAmpStandbyModePath.PAU_LTE26_M 	!= g_IRoSts->AmpStandbyModePath.PAU_LTE26_M) ) ) )
				{
					if (g_SysSts->AmpSts.currAmpStandbyModePath.PAU_LTE21_S 	!= g_IRoSts->AmpStandbyModePath.PAU_LTE21_S) 	g_SysSts->AmpSts.currAmpStandbyModePath.PAU_LTE21_S 	= g_IRoSts->AmpStandbyModePath.PAU_LTE21_S;
					if (g_SysSts->AmpSts.currAmpStandbyModePath.PAU_2G_LTE08_S 	!= g_IRoSts->AmpStandbyModePath.PAU_2G_LTE08_S) g_SysSts->AmpSts.currAmpStandbyModePath.PAU_2G_LTE08_S 	= g_IRoSts->AmpStandbyModePath.PAU_2G_LTE08_S;
					if (g_SysSts->AmpSts.currAmpStandbyModePath.PAU_LTE18_S 	!= g_IRoSts->AmpStandbyModePath.PAU_LTE18_S) 	g_SysSts->AmpSts.currAmpStandbyModePath.PAU_LTE18_S 	= g_IRoSts->AmpStandbyModePath.PAU_LTE18_S;
					if (g_SysSts->AmpSts.currAmpStandbyModePath.PAU_LTE26_S 	!= g_IRoSts->AmpStandbyModePath.PAU_LTE26_S) 	g_SysSts->AmpSts.currAmpStandbyModePath.PAU_LTE26_S 	= g_IRoSts->AmpStandbyModePath.PAU_LTE26_S;

					if (GetiRoRcuType() == __MiBOS_IRO_MIMO)
					{
						if (g_SysSts->AmpSts.currAmpStandbyModePath.PAU_LTE21_M 	!= g_IRoSts->AmpStandbyModePath.PAU_LTE21_M) 	g_SysSts->AmpSts.currAmpStandbyModePath.PAU_LTE21_M 	= g_IRoSts->AmpStandbyModePath.PAU_LTE21_M;
						if (g_SysSts->AmpSts.currAmpStandbyModePath.PAU_LTE08_M 	!= g_IRoSts->AmpStandbyModePath.PAU_LTE08_M) 	g_SysSts->AmpSts.currAmpStandbyModePath.PAU_LTE08_M 	= g_IRoSts->AmpStandbyModePath.PAU_LTE08_M;
						if (g_SysSts->AmpSts.currAmpStandbyModePath.PAU_LTE18_M 	!= g_IRoSts->AmpStandbyModePath.PAU_LTE18_M) 	g_SysSts->AmpSts.currAmpStandbyModePath.PAU_LTE18_M 	= g_IRoSts->AmpStandbyModePath.PAU_LTE18_M;
						if (g_SysSts->AmpSts.currAmpStandbyModePath.PAU_LTE26_M 	!= g_IRoSts->AmpStandbyModePath.PAU_LTE26_M) 	g_SysSts->AmpSts.currAmpStandbyModePath.PAU_LTE26_M 	= g_IRoSts->AmpStandbyModePath.PAU_LTE26_M;
					}

					//동작 후 OFF된 AMP Path UnCheck시 다시 원복.

					AmpStandByModeRecoveryChk(PAU_WLTE21_S_INX, FALSE, ASM_SCH_ON_MODE);	//2020-04-29 20pncr		
					AmpStandByModeRecoveryChk(PAU_2G_LTE08_S_INX, FALSE, ASM_SCH_ON_MODE);	//2020-04-29 20pncr		
					AmpStandByModeRecoveryChk(PAU_LTE18_S_INX, FALSE, ASM_SCH_ON_MODE);		//2020-04-29 20pncr		
					AmpStandByModeRecoveryChk(PAU_LTE26_S_INX, FALSE, ASM_SCH_ON_MODE);		//2020-04-29 20pncr		

					if (GetiRoRcuType() == __MiBOS_IRO_MIMO)
					{
						AmpStandByModeRecoveryChk(PAU_WLTE21_M_INX, FALSE, ASM_SCH_ON_MODE);	//2020-04-29 20pncr		
						AmpStandByModeRecoveryChk(PAU_LTE08_M_INX, FALSE, ASM_SCH_ON_MODE);		//2020-04-29 20pncr		
						AmpStandByModeRecoveryChk(PAU_LTE18_M_INX, FALSE, ASM_SCH_ON_MODE);		//2020-04-29 20pncr		
						AmpStandByModeRecoveryChk(PAU_LTE26_M_INX, FALSE, ASM_SCH_ON_MODE);		//2020-04-29 20pncr		
					}
					
				}

				if ((AmpRecoverySumAlarmCheck(TRUE, TRUE, ASM_SCH_ON_MODE) == ALARM))			//2020-04-29 20pncr		
				{
					goto AMPSTANDBY_MODE_EXIT;
				}	
				else
				{
					g_SysSts->AmpSts.AsmSchModeSumAlmCnt = 0; //Clear
				}

				if (DebugCheckFunc(DEBUG_3TH_AMP_STANDBYMODE, DEBUG_2ND_TX_ENABLE))
				{
					fw_dbgfl( D_COM_CK, VT_GREEN "AmpRecoverySumAlarmCheck[%d] AmpStandbyModeSumAlmCnt[%d], AsmSchModeOneTimeEnterFlag[%d]\n" VT_END, AmpRecoverySumAlarmCheck(FALSE, TRUE, ASM_SCH_ON_MODE), g_SysSts->AmpSts.AsmSchModeSumAlmCnt, g_SysSts->AmpSts.AsmSchModeOneTimeEnterFlag);		//2020-04-29 20pncr		
				}
			}
			else 		//시간 종료.
			{
AMPSTANDBY_MODE_EXIT:
				AmpStandByModeRecoveryChk(PAU_WLTE21_S_INX, TRUE, ASM_SCH_ON_MODE);		//2020-04-29 20pncr		
				AmpStandByModeRecoveryChk(PAU_2G_LTE08_S_INX, TRUE, ASM_SCH_ON_MODE);	//2020-04-29 20pncr			
				AmpStandByModeRecoveryChk(PAU_LTE18_S_INX, TRUE, ASM_SCH_ON_MODE);		//2020-04-29 20pncr		
				AmpStandByModeRecoveryChk(PAU_LTE26_S_INX, TRUE, ASM_SCH_ON_MODE);		//2020-04-29 20pncr		

				if (GetiRoRcuType() == __MiBOS_IRO_MIMO)
				{
					AmpStandByModeRecoveryChk(PAU_WLTE21_M_INX, TRUE, ASM_SCH_ON_MODE);	//2020-04-29 20pncr		
					AmpStandByModeRecoveryChk(PAU_LTE08_M_INX, TRUE, ASM_SCH_ON_MODE);	//2020-04-29 20pncr		
					AmpStandByModeRecoveryChk(PAU_LTE18_M_INX, TRUE, ASM_SCH_ON_MODE);	//2020-04-29 20pncr		
					AmpStandByModeRecoveryChk(PAU_LTE26_M_INX, TRUE, ASM_SCH_ON_MODE);	//2020-04-29 20pncr		
				}

				*Step = AMP_STANDBY_MODE_TPL_ATT_DEC_CTRL;	
				//2020-04-16 20pncr g_SysSts->AmpSts.AmdStandbyModeCnt = 0;
				g_SysSts->AmpSts.AsmSchModeEmergencyClearTplAttCnt = 0; 		//Clear
			}
		}
		break;

		case AMP_STANDBY_MODE_TPL_ATT_DEC_CTRL:
			for ( i = PAU_WLTE21_S_INX ; i < PAU_MAX; i++)
			{
					 if (g_SysSts->AmpSts.AsmSchModeTplAttn[i] >= ATTN_1DB)			 g_SysSts->AmpSts.AsmSchModeTplAttn[i] -= ATTN_1DB;
				else if (g_SysSts->AmpSts.AsmSchModeTplAttn[i] >  ATTN_0DB)	 	     g_SysSts->AmpSts.AsmSchModeTplAttn[i]--;		//0.5dB
			}

			TplAtt0dBChkFlag = TRUE;	//clear

			for ( i = PAU_WLTE21_S_INX ; i < PAU_MAX; i++)
			{
				if (g_SysSts->AmpSts.AsmSchModeTplAttn[i] != ATTN_0DB) TplAtt0dBChkFlag = FALSE;
			}

			if (TplAtt0dBChkFlag == TRUE)
			{
				for ( i = PAU_WLTE21_S_INX ; i < PAU_MAX; i++)
				{
					g_SysSts->AmpSts.AmdStandbyAmpOnOffBp[i] = DISABLE;
					g_SysSts->AmpSts.AmdStandbyAmpEnter[i]  = DISABLE;		
					g_SysSts->AmpSts.AsmSchModeEnterFlag[i] = FALSE;		
					g_SysSts->AmpSts.AsmSchModeTplAttn[i] = ATTN_0DB;		//2020-06-02 20pncr	//Clear
				}
				g_SysSts->AmpSts.AsmSchModeOneTimeEnterFlag = FALSE;
				g_IRoSts->IRoAlm.AmpStandbyModeEmergencyClearOnOff = NORMAL;	
				*Step = AMP_STANDBY_MODE_INIT_CHECK;	
			}

			if (++g_SysSts->AmpSts.AsmSchModeEmergencyClearTplAttCnt >= 25)		//Max 25 Sec	//Time Over Check
			{
				for ( i = PAU_WLTE21_S_INX ; i < PAU_MAX; i++)
				{
					g_SysSts->AmpSts.AmdStandbyAmpOnOffBp[i] = DISABLE;
					g_SysSts->AmpSts.AmdStandbyAmpEnter[i]  = DISABLE;			
					g_SysSts->AmpSts.AsmSchModeTplAttn[i] = ATTN_0DB;			//Clear
					g_SysSts->AmpSts.AsmSchModeEnterFlag[i] = FALSE;			
				}
				g_SysSts->AmpSts.AsmSchModeOneTimeEnterFlag = FALSE;	
				g_IRoSts->IRoAlm.AmpStandbyModeEmergencyClearOnOff = NORMAL;	
				*Step = AMP_STANDBY_MODE_INIT_CHECK;	
			}
		break;	
	}
}
#endif /* NEVER */


///////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////
#endif /* NEVER */


#if 1	//2021-09-24
///////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////
// Little, Big Endian
///////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////

INT16U Big_to_Little_INT16U(INT8U *Src)
{
	INT16U Ret = 0;

   	Ret =  (((INT16U)Src[0] << (INT16U)8)  & 0xFF00) |
   		   (((INT16U)Src[1]             )  & 0x00FF);

   	return Ret;
}

void Little_to_Big_INT16U(INT8U *Dst, INT16U Src)
{
	Dst[0] = HIBYTE(Src);
	Dst[1] = LOBYTE(Src);
}

INT32U Big_to_Little_INT32U(INT8U *Src)
{
	INT32U Ret = 0;

	Ret =  (((INT32U)Src[0] << (INT32U)24) & 0xFF000000) |
   		   (((INT32U)Src[1] << (INT32U)16) & 0x00FF0000) |
   		   (((INT32U)Src[2] << (INT32U)8)  & 0x0000FF00) |
   		   (((INT32U)Src[3]             )  & 0x000000FF);

   	return Ret;
}

void Little_to_Big_INT32U(INT8U *Dst, INT32U Src)
{
	Dst[0] = BYTE1(Src);
	Dst[1] = BYTE2(Src);
	Dst[2] = BYTE3(Src);
	Dst[3] = BYTE4(Src);
}
///////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////

///////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////
// AMP OFF Continu Cnt
///////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////
#define AMP_OFF_CONTINUE_MAX	(60*60*24)	// 24 Hour -> Sec		//2021-09-24
#define AMP_OFF_60MIN			(60)		// 2021-09-24

void ModeTimeSecToMin(INT8U *MinData, INT32U SecData)	//2021-09-24
{
	INT16U mRet = 0;		//Min Value Return

	mRet = SecData / AMP_OFF_60MIN;
	if (SecData % AMP_OFF_60MIN) mRet++;

	Little_to_Big_INT16U(MinData, mRet);
}

void AmpOffContinuCntUpdate_Msm(INT8U PathInx)
{
	INT32U Data = 0;

	if (AmpUseFlagReturnFunc(PathInx) != _USE)
	{
		return;
	}
	
	switch(PathInx)
	{
		case PAU_WLTE21_S_INX:
			Data = Big_to_Little_INT32U((INT8U *)&g_IRoSts->Msm.WLTE21_S[0]);
			if (++Data > AMP_OFF_CONTINUE_MAX) Data = AMP_OFF_CONTINUE_MAX;
			ModeTimeSecToMin((INT8U *)&g_IRoSts->mMsm.WLTE21_S[0], Data);	//2021-09-24
			Little_to_Big_INT32U((INT8U *)&g_IRoSts->Msm.WLTE21_S[0], Data);
		break;
		case PAU_2G_LTE08_S_INX:
			Data = Big_to_Little_INT32U((INT8U *)&g_IRoSts->Msm._2G_LTE08_S[0]);
			if (++Data > AMP_OFF_CONTINUE_MAX) Data = AMP_OFF_CONTINUE_MAX;
			ModeTimeSecToMin((INT8U *)&g_IRoSts->mMsm._2G_LTE08_S[0], Data);	//2021-09-24
			Little_to_Big_INT32U((INT8U *)&g_IRoSts->Msm._2G_LTE08_S[0], Data);
		break;
		case PAU_LTE18_S_INX:
			Data = Big_to_Little_INT32U((INT8U *)&g_IRoSts->Msm.LTE18_S[0]);
			if (++Data > AMP_OFF_CONTINUE_MAX) Data = AMP_OFF_CONTINUE_MAX;
			ModeTimeSecToMin((INT8U *)&g_IRoSts->mMsm.LTE18_S[0], Data);	//2021-09-24
			Little_to_Big_INT32U((INT8U *)&g_IRoSts->Msm.LTE18_S[0], Data);
		break;
		case PAU_LTE26_S_INX:
			Data = Big_to_Little_INT32U((INT8U *)&g_IRoSts->Msm.LTE26_S[0]);
			if (++Data > AMP_OFF_CONTINUE_MAX) Data = AMP_OFF_CONTINUE_MAX;
			ModeTimeSecToMin((INT8U *)&g_IRoSts->mMsm.LTE26_S[0], Data);	//2021-09-24
			Little_to_Big_INT32U((INT8U *)&g_IRoSts->Msm.LTE26_S[0], Data);
		break;
		
		case PAU_WLTE21_M_INX:
			Data = Big_to_Little_INT32U((INT8U *)&g_IRoSts->Msm.WLTE21_M[0]);
			if (++Data > AMP_OFF_CONTINUE_MAX) Data = AMP_OFF_CONTINUE_MAX;
			ModeTimeSecToMin((INT8U *)&g_IRoSts->mMsm.WLTE21_M[0], Data);	//2021-09-24
			Little_to_Big_INT32U((INT8U *)&g_IRoSts->Msm.WLTE21_M[0], Data);
		break;
		case PAU_LTE08_M_INX:
			Data = Big_to_Little_INT32U((INT8U *)&g_IRoSts->Msm.LTE08_M[0]);
			if (++Data > AMP_OFF_CONTINUE_MAX) Data = AMP_OFF_CONTINUE_MAX;
			ModeTimeSecToMin((INT8U *)&g_IRoSts->mMsm.LTE08_M[0], Data);	//2021-09-24
			Little_to_Big_INT32U((INT8U *)&g_IRoSts->Msm.LTE08_M[0], Data);
		break;
		case PAU_LTE18_M_INX:
			Data = Big_to_Little_INT32U((INT8U *)&g_IRoSts->Msm.LTE18_M[0]);
			if (++Data > AMP_OFF_CONTINUE_MAX) Data = AMP_OFF_CONTINUE_MAX;
			ModeTimeSecToMin((INT8U *)&g_IRoSts->mMsm.LTE18_M[0], Data);	//2021-09-24
			Little_to_Big_INT32U((INT8U *)&g_IRoSts->Msm.LTE18_M[0], Data);
		break;
		case PAU_LTE26_M_INX:
			Data = Big_to_Little_INT32U((INT8U *)&g_IRoSts->Msm.LTE26_M[0]);
			if (++Data > AMP_OFF_CONTINUE_MAX) Data = AMP_OFF_CONTINUE_MAX;
			ModeTimeSecToMin((INT8U *)&g_IRoSts->mMsm.LTE26_M[0], Data);	//2021-09-24
			Little_to_Big_INT32U((INT8U *)&g_IRoSts->Msm.LTE26_M[0], Data);
		break;		
	}
}

#if 1
void AmpOffContinuCntUpdate_Asm(void)
{
	INT32U Data = 0;


	if ( (g_IRoSts->AmpStandbyModePath.PAU_LTE21_S == ENABLE) && (g_SysSts->AmpSts.AmdStandbyAmpEnter[PAU_WLTE21_S_INX] == ENABLE) && AmpUseFlagReturnFunc(PAU_WLTE21_S_INX) )
	{
		Data = Big_to_Little_INT32U((INT8U *)&g_IRoSts->Asm.WLTE21_S[0]);
		if (++Data > AMP_OFF_CONTINUE_MAX) Data = AMP_OFF_CONTINUE_MAX;
		ModeTimeSecToMin((INT8U *)&g_IRoSts->mAsm.WLTE21_S[0], Data);	//2021-09-24
		Little_to_Big_INT32U((INT8U *)&g_IRoSts->Asm.WLTE21_S[0], Data);
	}
	
	if ( (g_IRoSts->AmpStandbyModePath.PAU_2G_LTE08_S == ENABLE) && (g_SysSts->AmpSts.AmdStandbyAmpEnter[PAU_2G_LTE08_S_INX] == ENABLE) && AmpUseFlagReturnFunc(PAU_2G_LTE08_S_INX) )
	{
		Data = Big_to_Little_INT32U((INT8U *)&g_IRoSts->Asm._2G_LTE08_S[0]);
		if (++Data > AMP_OFF_CONTINUE_MAX) Data = AMP_OFF_CONTINUE_MAX;
		ModeTimeSecToMin((INT8U *)&g_IRoSts->mAsm._2G_LTE08_S[0], Data);	//2021-09-24
		Little_to_Big_INT32U((INT8U *)&g_IRoSts->Asm._2G_LTE08_S[0], Data);
	}
	
	if ( (g_IRoSts->AmpStandbyModePath.PAU_LTE18_S == ENABLE) && (g_SysSts->AmpSts.AmdStandbyAmpEnter[PAU_LTE18_S_INX] == ENABLE) && AmpUseFlagReturnFunc(PAU_LTE18_S_INX) )
	{
		Data = Big_to_Little_INT32U((INT8U *)&g_IRoSts->Asm.LTE18_S[0]);
		if (++Data > AMP_OFF_CONTINUE_MAX) Data = AMP_OFF_CONTINUE_MAX;
		ModeTimeSecToMin((INT8U *)&g_IRoSts->mAsm.LTE18_S[0], Data);	//2021-09-24
		Little_to_Big_INT32U((INT8U *)&g_IRoSts->Asm.LTE18_S[0], Data);
	}
	
	if ( (g_IRoSts->AmpStandbyModePath.PAU_LTE26_S == ENABLE) && (g_SysSts->AmpSts.AmdStandbyAmpEnter[PAU_LTE26_S_INX] == ENABLE) && AmpUseFlagReturnFunc(PAU_LTE26_S_INX) )
	{
		Data = Big_to_Little_INT32U((INT8U *)&g_IRoSts->Asm.LTE26_S[0]);
		if (++Data > AMP_OFF_CONTINUE_MAX) Data = AMP_OFF_CONTINUE_MAX;
		ModeTimeSecToMin((INT8U *)&g_IRoSts->mAsm.LTE26_S[0], Data);	//2021-09-24
		Little_to_Big_INT32U((INT8U *)&g_IRoSts->Asm.LTE26_S[0], Data);
	}
	
	if ( (g_IRoSts->AmpStandbyModePath.PAU_LTE21_M == ENABLE) && (g_SysSts->AmpSts.AmdStandbyAmpEnter[PAU_WLTE21_M_INX] == ENABLE) && AmpUseFlagReturnFunc(PAU_WLTE21_M_INX) )
	{
		Data = Big_to_Little_INT32U((INT8U *)&g_IRoSts->Asm.WLTE21_M[0]);
		if (++Data > AMP_OFF_CONTINUE_MAX) Data = AMP_OFF_CONTINUE_MAX;
		ModeTimeSecToMin((INT8U *)&g_IRoSts->mAsm.WLTE21_M[0], Data);	//2021-09-24
		Little_to_Big_INT32U((INT8U *)&g_IRoSts->Asm.WLTE21_M[0], Data);
	}
	
	if ( (g_IRoSts->AmpStandbyModePath.PAU_LTE08_M == ENABLE) && (g_SysSts->AmpSts.AmdStandbyAmpEnter[PAU_LTE08_M_INX] == ENABLE) && AmpUseFlagReturnFunc(PAU_LTE08_M_INX) )
	{
		Data = Big_to_Little_INT32U((INT8U *)&g_IRoSts->Asm.LTE08_M[0]);
		if (++Data > AMP_OFF_CONTINUE_MAX) Data = AMP_OFF_CONTINUE_MAX;
		ModeTimeSecToMin((INT8U *)&g_IRoSts->mAsm.LTE08_M[0], Data);	//2021-09-24
		Little_to_Big_INT32U((INT8U *)&g_IRoSts->Asm.LTE08_M[0], Data);
	}
	
	if ( (g_IRoSts->AmpStandbyModePath.PAU_LTE18_M == ENABLE) && (g_SysSts->AmpSts.AmdStandbyAmpEnter[PAU_LTE18_M_INX] == ENABLE) && AmpUseFlagReturnFunc(PAU_LTE18_M_INX) )
	{
		Data = Big_to_Little_INT32U((INT8U *)&g_IRoSts->Asm.LTE18_M[0]);
		if (++Data > AMP_OFF_CONTINUE_MAX) Data = AMP_OFF_CONTINUE_MAX;
		ModeTimeSecToMin((INT8U *)&g_IRoSts->mAsm.LTE18_M[0], Data);	//2021-09-24
		Little_to_Big_INT32U((INT8U *)&g_IRoSts->Asm.LTE18_M[0], Data);
	}
	
	if ( (g_IRoSts->AmpStandbyModePath.PAU_LTE26_M == ENABLE) && (g_SysSts->AmpSts.AmdStandbyAmpEnter[PAU_LTE26_M_INX] == ENABLE) && AmpUseFlagReturnFunc(PAU_LTE26_M_INX) )
	{
		Data = Big_to_Little_INT32U((INT8U *)&g_IRoSts->Asm.LTE26_M[0]);
		if (++Data > AMP_OFF_CONTINUE_MAX) Data = AMP_OFF_CONTINUE_MAX;
		ModeTimeSecToMin((INT8U *)&g_IRoSts->mAsm.LTE26_M[0], Data);	//2021-09-24
		Little_to_Big_INT32U((INT8U *)&g_IRoSts->Asm.LTE26_M[0], Data);
	}			
}
#else
void AmpOffContinuCntUpdate_Asm(INT8U PathInx)
{
	INT32U Data = 0;

	switch(PathInx)
	{
		case PAU_WLTE21_S_INX:
			Data = Big_to_Little_INT32U((INT8U *)&g_IRoSts->Asm.WLTE21_S[0]);
			if (++Data > AMP_OFF_CONTINUE_MAX) Data = AMP_OFF_CONTINUE_MAX;
			Little_to_Big_INT32U((INT8U *)&g_IRoSts->Asm.WLTE21_S[0], Data);
		break;
		case PAU_2G_LTE08_S_INX:
			Data = Big_to_Little_INT32U((INT8U *)&g_IRoSts->Asm._2G_LTE08_S[0]);
			if (++Data > AMP_OFF_CONTINUE_MAX) Data = AMP_OFF_CONTINUE_MAX;
			Little_to_Big_INT32U((INT8U *)&g_IRoSts->Asm._2G_LTE08_S[0], Data);
		break;
		case PAU_LTE18_S_INX:
			Data = Big_to_Little_INT32U((INT8U *)&g_IRoSts->Asm.LTE18_S[0]);
			if (++Data > AMP_OFF_CONTINUE_MAX) Data = AMP_OFF_CONTINUE_MAX;
			Little_to_Big_INT32U((INT8U *)&g_IRoSts->Asm.LTE18_S[0], Data);
		break;
		case PAU_LTE26_S_INX:
			Data = Big_to_Little_INT32U((INT8U *)&g_IRoSts->Asm.LTE26_S[0]);
			if (++Data > AMP_OFF_CONTINUE_MAX) Data = AMP_OFF_CONTINUE_MAX;
			Little_to_Big_INT32U((INT8U *)&g_IRoSts->Asm.LTE26_S[0], Data);
		break;
		
		case PAU_WLTE21_M_INX:
			Data = Big_to_Little_INT32U((INT8U *)&g_IRoSts->Asm.WLTE21_M[0]);
			if (++Data > AMP_OFF_CONTINUE_MAX) Data = AMP_OFF_CONTINUE_MAX;
			Little_to_Big_INT32U((INT8U *)&g_IRoSts->Asm.WLTE21_M[0], Data);
		break;
		case PAU_LTE08_M_INX:
			Data = Big_to_Little_INT32U((INT8U *)&g_IRoSts->Asm.LTE08_M[0]);
			if (++Data > AMP_OFF_CONTINUE_MAX) Data = AMP_OFF_CONTINUE_MAX;
			Little_to_Big_INT32U((INT8U *)&g_IRoSts->Asm.LTE08_M[0], Data);
		break;
		case PAU_LTE18_M_INX:
			Data = Big_to_Little_INT32U((INT8U *)&g_IRoSts->Asm.LTE18_M[0]);
			if (++Data > AMP_OFF_CONTINUE_MAX) Data = AMP_OFF_CONTINUE_MAX;
			Little_to_Big_INT32U((INT8U *)&g_IRoSts->Asm.LTE18_M[0], Data);
		break;
		case PAU_LTE26_M_INX:
			Data = Big_to_Little_INT32U((INT8U *)&g_IRoSts->Asm.LTE26_M[0]);
			if (++Data > AMP_OFF_CONTINUE_MAX) Data = AMP_OFF_CONTINUE_MAX;
			Little_to_Big_INT32U((INT8U *)&g_IRoSts->Asm.LTE26_M[0], Data);
		break;		
	}
}
#endif /* NEVER */

void AmpOffContinuCntUpdate_Csm(INT8U PathInx)
{
	INT32U Data = 0;

	if (AmpUseFlagReturnFunc(PathInx) != _USE)
	{
		return;
	}
	
	switch(PathInx)
	{
		case PAU_WLTE21_S_INX:
			Data = Big_to_Little_INT32U((INT8U *)&g_IRoSts->Csm.WLTE21_S[0]);
			if (++Data > AMP_OFF_CONTINUE_MAX) Data = AMP_OFF_CONTINUE_MAX;
			ModeTimeSecToMin((INT8U *)&g_IRoSts->mCsm.WLTE21_S[0], Data);	//2021-09-24
			Little_to_Big_INT32U((INT8U *)&g_IRoSts->Csm.WLTE21_S[0], Data);
		break;
		case PAU_2G_LTE08_S_INX:
			Data = Big_to_Little_INT32U((INT8U *)&g_IRoSts->Csm._2G_LTE08_S[0]);
			if (++Data > AMP_OFF_CONTINUE_MAX) Data = AMP_OFF_CONTINUE_MAX;
			ModeTimeSecToMin((INT8U *)&g_IRoSts->mCsm._2G_LTE08_S[0], Data);	//2021-09-24
			Little_to_Big_INT32U((INT8U *)&g_IRoSts->Csm._2G_LTE08_S[0], Data);
		break;
		case PAU_LTE18_S_INX:
			Data = Big_to_Little_INT32U((INT8U *)&g_IRoSts->Csm.LTE18_S[0]);
			if (++Data > AMP_OFF_CONTINUE_MAX) Data = AMP_OFF_CONTINUE_MAX;
			ModeTimeSecToMin((INT8U *)&g_IRoSts->mCsm.LTE18_S[0], Data);	//2021-09-24
			Little_to_Big_INT32U((INT8U *)&g_IRoSts->Csm.LTE18_S[0], Data);
		break;
		case PAU_LTE26_S_INX:
			Data = Big_to_Little_INT32U((INT8U *)&g_IRoSts->Csm.LTE26_S[0]);
			if (++Data > AMP_OFF_CONTINUE_MAX) Data = AMP_OFF_CONTINUE_MAX;
			ModeTimeSecToMin((INT8U *)&g_IRoSts->mCsm.LTE26_S[0], Data);	//2021-09-24
			Little_to_Big_INT32U((INT8U *)&g_IRoSts->Csm.LTE26_S[0], Data);
		break;
		
		case PAU_WLTE21_M_INX:
			Data = Big_to_Little_INT32U((INT8U *)&g_IRoSts->Csm.WLTE21_M[0]);
			if (++Data > AMP_OFF_CONTINUE_MAX) Data = AMP_OFF_CONTINUE_MAX;
			ModeTimeSecToMin((INT8U *)&g_IRoSts->mCsm.WLTE21_M[0], Data);	//2021-09-24
			Little_to_Big_INT32U((INT8U *)&g_IRoSts->Csm.WLTE21_M[0], Data);
		break;
		case PAU_LTE08_M_INX:
			Data = Big_to_Little_INT32U((INT8U *)&g_IRoSts->Csm.LTE08_M[0]);
			if (++Data > AMP_OFF_CONTINUE_MAX) Data = AMP_OFF_CONTINUE_MAX;
			ModeTimeSecToMin((INT8U *)&g_IRoSts->mCsm.LTE08_M[0], Data);	//2021-09-24
			Little_to_Big_INT32U((INT8U *)&g_IRoSts->Csm.LTE08_M[0], Data);
		break;
		case PAU_LTE18_M_INX:
			Data = Big_to_Little_INT32U((INT8U *)&g_IRoSts->Csm.LTE18_M[0]);
			if (++Data > AMP_OFF_CONTINUE_MAX) Data = AMP_OFF_CONTINUE_MAX;
			ModeTimeSecToMin((INT8U *)&g_IRoSts->mCsm.LTE18_M[0], Data);	//2021-09-24
			Little_to_Big_INT32U((INT8U *)&g_IRoSts->Csm.LTE18_M[0], Data);
		break;
		case PAU_LTE26_M_INX:
			Data = Big_to_Little_INT32U((INT8U *)&g_IRoSts->Csm.LTE26_M[0]);
			if (++Data > AMP_OFF_CONTINUE_MAX) Data = AMP_OFF_CONTINUE_MAX;
			ModeTimeSecToMin((INT8U *)&g_IRoSts->mCsm.LTE26_M[0], Data);	//2021-09-24
			Little_to_Big_INT32U((INT8U *)&g_IRoSts->Csm.LTE26_M[0], Data);
		break;		
	}
}

void AmpOffContinuCntStatsUpdate_Msm(void)//2021-09-24
{
	memcpy((INT8U *)&g_CurrStatsSts->mMsm._2G_LTE08_S.MinVal[0], (INT8U *)&g_IRoSts->mMsm._2G_LTE08_S[0], 2);
	memcpy((INT8U *)&g_CurrStatsSts->mMsm._2G_LTE08_S.MaxVal[0], (INT8U *)&g_IRoSts->mMsm._2G_LTE08_S[0], 2);
	memcpy((INT8U *)&g_CurrStatsSts->mMsm._2G_LTE08_S.AvgVal[0], (INT8U *)&g_IRoSts->mMsm._2G_LTE08_S[0], 2);

	memcpy((INT8U *)&g_CurrStatsSts->mMsm.LTE08_M.MinVal[0], (INT8U *)&g_IRoSts->mMsm.LTE08_M[0], 2);
	memcpy((INT8U *)&g_CurrStatsSts->mMsm.LTE08_M.MaxVal[0], (INT8U *)&g_IRoSts->mMsm.LTE08_M[0], 2);
	memcpy((INT8U *)&g_CurrStatsSts->mMsm.LTE08_M.AvgVal[0], (INT8U *)&g_IRoSts->mMsm.LTE08_M[0], 2);

//	fw_dbgf(D_INFO, VT_GREEN "Msm 0x%02X,0x%02X,0x%02X,%02X 0x%02X,0x%02X,0x%02X,%02X\n" VT_END, 
//					g_CurrStatsSts->Msm.LTE08_M.MinVal[0],g_CurrStatsSts->Msm.LTE08_M.MinVal[1],g_CurrStatsSts->Msm.LTE08_M.MinVal[2],g_CurrStatsSts->Msm.LTE08_M.MinVal[3],
//					g_IRoSts->Msm.LTE08_M[0],g_IRoSts->Msm.LTE08_M[1],g_IRoSts->Msm.LTE08_M[2],g_IRoSts->Msm.LTE08_M[3]);

	memcpy((INT8U *)&g_CurrStatsSts->mMsm.LTE18_S.MinVal[0], (INT8U *)&g_IRoSts->mMsm.LTE18_S[0], 2);
	memcpy((INT8U *)&g_CurrStatsSts->mMsm.LTE18_S.MaxVal[0], (INT8U *)&g_IRoSts->mMsm.LTE18_S[0], 2);
	memcpy((INT8U *)&g_CurrStatsSts->mMsm.LTE18_S.AvgVal[0], (INT8U *)&g_IRoSts->mMsm.LTE18_S[0], 2);

	memcpy((INT8U *)&g_CurrStatsSts->mMsm.LTE18_M.MinVal[0], (INT8U *)&g_IRoSts->mMsm.LTE18_M[0], 2);
	memcpy((INT8U *)&g_CurrStatsSts->mMsm.LTE18_M.MaxVal[0], (INT8U *)&g_IRoSts->mMsm.LTE18_M[0], 2);
	memcpy((INT8U *)&g_CurrStatsSts->mMsm.LTE18_M.AvgVal[0], (INT8U *)&g_IRoSts->mMsm.LTE18_M[0], 2);

	memcpy((INT8U *)&g_CurrStatsSts->mMsm.WLTE21_S.MinVal[0], (INT8U *)&g_IRoSts->mMsm.WLTE21_S[0], 2);
	memcpy((INT8U *)&g_CurrStatsSts->mMsm.WLTE21_S.MaxVal[0], (INT8U *)&g_IRoSts->mMsm.WLTE21_S[0], 2);
	memcpy((INT8U *)&g_CurrStatsSts->mMsm.WLTE21_S.AvgVal[0], (INT8U *)&g_IRoSts->mMsm.WLTE21_S[0], 2);

	memcpy((INT8U *)&g_CurrStatsSts->mMsm.WLTE21_M.MinVal[0], (INT8U *)&g_IRoSts->mMsm.WLTE21_M[0], 2);
	memcpy((INT8U *)&g_CurrStatsSts->mMsm.WLTE21_M.MaxVal[0], (INT8U *)&g_IRoSts->mMsm.WLTE21_M[0], 2);
	memcpy((INT8U *)&g_CurrStatsSts->mMsm.WLTE21_M.AvgVal[0], (INT8U *)&g_IRoSts->mMsm.WLTE21_M[0], 2);

	memcpy((INT8U *)&g_CurrStatsSts->mMsm.LTE26_S.MinVal[0], (INT8U *)&g_IRoSts->mMsm.LTE26_S[0], 2);
	memcpy((INT8U *)&g_CurrStatsSts->mMsm.LTE26_S.MaxVal[0], (INT8U *)&g_IRoSts->mMsm.LTE26_S[0], 2);
	memcpy((INT8U *)&g_CurrStatsSts->mMsm.LTE26_S.AvgVal[0], (INT8U *)&g_IRoSts->mMsm.LTE26_S[0], 2);

	memcpy((INT8U *)&g_CurrStatsSts->mMsm.LTE26_M.MinVal[0], (INT8U *)&g_IRoSts->mMsm.LTE26_M[0], 2);
	memcpy((INT8U *)&g_CurrStatsSts->mMsm.LTE26_M.MaxVal[0], (INT8U *)&g_IRoSts->mMsm.LTE26_M[0], 2);
	memcpy((INT8U *)&g_CurrStatsSts->mMsm.LTE26_M.AvgVal[0], (INT8U *)&g_IRoSts->mMsm.LTE26_M[0], 2);

//2021-09-24:10-27		AmpOffContinuCntClear_Msm();
}

void AmpOffContinuCntStatsUpdate_Asm(void)//2021-09-24
{
	memcpy((INT8U *)&g_CurrStatsSts->mAsm._2G_LTE08_S.MinVal[0], (INT8U *)&g_IRoSts->mAsm._2G_LTE08_S[0], 2);
	memcpy((INT8U *)&g_CurrStatsSts->mAsm._2G_LTE08_S.MaxVal[0], (INT8U *)&g_IRoSts->mAsm._2G_LTE08_S[0], 2);
	memcpy((INT8U *)&g_CurrStatsSts->mAsm._2G_LTE08_S.AvgVal[0], (INT8U *)&g_IRoSts->mAsm._2G_LTE08_S[0], 2);

	memcpy((INT8U *)&g_CurrStatsSts->mAsm.LTE08_M.MinVal[0], (INT8U *)&g_IRoSts->mAsm.LTE08_M[0], 2);
	memcpy((INT8U *)&g_CurrStatsSts->mAsm.LTE08_M.MaxVal[0], (INT8U *)&g_IRoSts->mAsm.LTE08_M[0], 2);
	memcpy((INT8U *)&g_CurrStatsSts->mAsm.LTE08_M.AvgVal[0], (INT8U *)&g_IRoSts->mAsm.LTE08_M[0], 2);

//	fw_dbgf(D_INFO, VT_GREEN "Asm 0x%02X,0x%02X,0x%02X,%02X 0x%02X,0x%02X,0x%02X,%02X\n" VT_END, 
//					g_CurrStatsSts->Asm.LTE08_M.MinVal[0],g_CurrStatsSts->Asm.LTE08_M.MinVal[1],g_CurrStatsSts->Asm.LTE08_M.MinVal[2],g_CurrStatsSts->Asm.LTE08_M.MinVal[3],
//					g_IRoSts->Asm.LTE08_M[0],g_IRoSts->Asm.LTE08_M[1],g_IRoSts->Asm.LTE08_M[2],g_IRoSts->Asm.LTE08_M[3]);

	memcpy((INT8U *)&g_CurrStatsSts->mAsm.LTE18_S.MinVal[0], (INT8U *)&g_IRoSts->mAsm.LTE18_S[0], 2);
	memcpy((INT8U *)&g_CurrStatsSts->mAsm.LTE18_S.MaxVal[0], (INT8U *)&g_IRoSts->mAsm.LTE18_S[0], 2);
	memcpy((INT8U *)&g_CurrStatsSts->mAsm.LTE18_S.AvgVal[0], (INT8U *)&g_IRoSts->mAsm.LTE18_S[0], 2);

	memcpy((INT8U *)&g_CurrStatsSts->mAsm.LTE18_M.MinVal[0], (INT8U *)&g_IRoSts->mAsm.LTE18_M[0], 2);
	memcpy((INT8U *)&g_CurrStatsSts->mAsm.LTE18_M.MaxVal[0], (INT8U *)&g_IRoSts->mAsm.LTE18_M[0], 2);
	memcpy((INT8U *)&g_CurrStatsSts->mAsm.LTE18_M.AvgVal[0], (INT8U *)&g_IRoSts->mAsm.LTE18_M[0], 2);

	memcpy((INT8U *)&g_CurrStatsSts->mAsm.WLTE21_S.MinVal[0], (INT8U *)&g_IRoSts->mAsm.WLTE21_S[0], 2);
	memcpy((INT8U *)&g_CurrStatsSts->mAsm.WLTE21_S.MaxVal[0], (INT8U *)&g_IRoSts->mAsm.WLTE21_S[0], 2);
	memcpy((INT8U *)&g_CurrStatsSts->mAsm.WLTE21_S.AvgVal[0], (INT8U *)&g_IRoSts->mAsm.WLTE21_S[0], 2);

	memcpy((INT8U *)&g_CurrStatsSts->mAsm.WLTE21_M.MinVal[0], (INT8U *)&g_IRoSts->mAsm.WLTE21_M[0], 2);
	memcpy((INT8U *)&g_CurrStatsSts->mAsm.WLTE21_M.MaxVal[0], (INT8U *)&g_IRoSts->mAsm.WLTE21_M[0], 2);
	memcpy((INT8U *)&g_CurrStatsSts->mAsm.WLTE21_M.AvgVal[0], (INT8U *)&g_IRoSts->mAsm.WLTE21_M[0], 2);

	memcpy((INT8U *)&g_CurrStatsSts->mAsm.LTE26_S.MinVal[0], (INT8U *)&g_IRoSts->mAsm.LTE26_S[0], 2);
	memcpy((INT8U *)&g_CurrStatsSts->mAsm.LTE26_S.MaxVal[0], (INT8U *)&g_IRoSts->mAsm.LTE26_S[0], 2);
	memcpy((INT8U *)&g_CurrStatsSts->mAsm.LTE26_S.AvgVal[0], (INT8U *)&g_IRoSts->mAsm.LTE26_S[0], 2);

	memcpy((INT8U *)&g_CurrStatsSts->mAsm.LTE26_M.MinVal[0], (INT8U *)&g_IRoSts->mAsm.LTE26_M[0], 2);
	memcpy((INT8U *)&g_CurrStatsSts->mAsm.LTE26_M.MaxVal[0], (INT8U *)&g_IRoSts->mAsm.LTE26_M[0], 2);
	memcpy((INT8U *)&g_CurrStatsSts->mAsm.LTE26_M.AvgVal[0], (INT8U *)&g_IRoSts->mAsm.LTE26_M[0], 2);

//2021-09-24:10-27		AmpOffContinuCntClear_Asm();
}

void AmpOffContinuCntStatsUpdate_Csm(void)//2021-09-24
{
	memcpy((INT8U *)&g_CurrStatsSts->mCsm._2G_LTE08_S.MinVal[0], (INT8U *)&g_IRoSts->mCsm._2G_LTE08_S[0], 2);
	memcpy((INT8U *)&g_CurrStatsSts->mCsm._2G_LTE08_S.MaxVal[0], (INT8U *)&g_IRoSts->mCsm._2G_LTE08_S[0], 2);
	memcpy((INT8U *)&g_CurrStatsSts->mCsm._2G_LTE08_S.AvgVal[0], (INT8U *)&g_IRoSts->mCsm._2G_LTE08_S[0], 2);

	memcpy((INT8U *)&g_CurrStatsSts->mCsm.LTE08_M.MinVal[0], (INT8U *)&g_IRoSts->mCsm.LTE08_M[0], 2);
	memcpy((INT8U *)&g_CurrStatsSts->mCsm.LTE08_M.MaxVal[0], (INT8U *)&g_IRoSts->mCsm.LTE08_M[0], 2);
	memcpy((INT8U *)&g_CurrStatsSts->mCsm.LTE08_M.AvgVal[0], (INT8U *)&g_IRoSts->mCsm.LTE08_M[0], 2);

	memcpy((INT8U *)&g_CurrStatsSts->mCsm.LTE18_S.MinVal[0], (INT8U *)&g_IRoSts->mCsm.LTE18_S[0], 2);
	memcpy((INT8U *)&g_CurrStatsSts->mCsm.LTE18_S.MaxVal[0], (INT8U *)&g_IRoSts->mCsm.LTE18_S[0], 2);
	memcpy((INT8U *)&g_CurrStatsSts->mCsm.LTE18_S.AvgVal[0], (INT8U *)&g_IRoSts->mCsm.LTE18_S[0], 2);

	memcpy((INT8U *)&g_CurrStatsSts->mCsm.LTE18_M.MinVal[0], (INT8U *)&g_IRoSts->mCsm.LTE18_M[0], 2);
	memcpy((INT8U *)&g_CurrStatsSts->mCsm.LTE18_M.MaxVal[0], (INT8U *)&g_IRoSts->mCsm.LTE18_M[0], 2);
	memcpy((INT8U *)&g_CurrStatsSts->mCsm.LTE18_M.AvgVal[0], (INT8U *)&g_IRoSts->mCsm.LTE18_M[0], 2);

	memcpy((INT8U *)&g_CurrStatsSts->mCsm.WLTE21_S.MinVal[0], (INT8U *)&g_IRoSts->mCsm.WLTE21_S[0], 2);
	memcpy((INT8U *)&g_CurrStatsSts->mCsm.WLTE21_S.MaxVal[0], (INT8U *)&g_IRoSts->mCsm.WLTE21_S[0], 2);
	memcpy((INT8U *)&g_CurrStatsSts->mCsm.WLTE21_S.AvgVal[0], (INT8U *)&g_IRoSts->mCsm.WLTE21_S[0], 2);

	memcpy((INT8U *)&g_CurrStatsSts->mCsm.WLTE21_M.MinVal[0], (INT8U *)&g_IRoSts->mCsm.WLTE21_M[0], 2);
	memcpy((INT8U *)&g_CurrStatsSts->mCsm.WLTE21_M.MaxVal[0], (INT8U *)&g_IRoSts->mCsm.WLTE21_M[0], 2);
	memcpy((INT8U *)&g_CurrStatsSts->mCsm.WLTE21_M.AvgVal[0], (INT8U *)&g_IRoSts->mCsm.WLTE21_M[0], 2);

	memcpy((INT8U *)&g_CurrStatsSts->mCsm.LTE26_S.MinVal[0], (INT8U *)&g_IRoSts->mCsm.LTE26_S[0], 2);
	memcpy((INT8U *)&g_CurrStatsSts->mCsm.LTE26_S.MaxVal[0], (INT8U *)&g_IRoSts->mCsm.LTE26_S[0], 2);
	memcpy((INT8U *)&g_CurrStatsSts->mCsm.LTE26_S.AvgVal[0], (INT8U *)&g_IRoSts->mCsm.LTE26_S[0], 2);

	memcpy((INT8U *)&g_CurrStatsSts->mCsm.LTE26_M.MinVal[0], (INT8U *)&g_IRoSts->mCsm.LTE26_M[0], 2);
	memcpy((INT8U *)&g_CurrStatsSts->mCsm.LTE26_M.MaxVal[0], (INT8U *)&g_IRoSts->mCsm.LTE26_M[0], 2);
	memcpy((INT8U *)&g_CurrStatsSts->mCsm.LTE26_M.AvgVal[0], (INT8U *)&g_IRoSts->mCsm.LTE26_M[0], 2);	

//2021-09-24:10-27		AmpOffContinuCntClear_Csm();
}

void AmpOffContinuCntClear_Msm(void)	//2021-09-24
{
	memset((INT8U *)&g_IRoSts->Msm.Reserved1[0], 0x00, sizeof(ST_AmpOffContinueCntInternal));
	memset((INT8U *)&g_IRoSts->mMsm.Reserved1[0], 0x00, sizeof(ST_AmpOffContinueCnt));
}

void AmpOffContinuCntClear_Asm(void)	//2021-09-24
{
	memset((INT8U *)&g_IRoSts->Asm.Reserved1[0], 0x00, sizeof(ST_AmpOffContinueCntInternal));
	memset((INT8U *)&g_IRoSts->mAsm.Reserved1[0], 0x00, sizeof(ST_AmpOffContinueCnt));
}

void AmpOffContinuCntClear_Csm(void)	//2021-09-24
{
	memset((INT8U *)&g_IRoSts->Csm.Reserved1[0], 0x00, sizeof(ST_AmpOffContinueCntInternal));
	memset((INT8U *)&g_IRoSts->mCsm.Reserved1[0], 0x00, sizeof(ST_AmpOffContinueCnt));
}


INT8U AmpOffContinuReportChk(void)
{
	INT8U Ret = FALSE;
	
//2021-09-24:10-27			if ( (g_ReportStatsSts->StatsStartTime.Hour == 0x00) && (g_ReportStatsSts->StatsStartTime.Minute == 0x00) ) Ret = TRUE;
	Ret = TRUE;	//2021-09-24:10-27

#ifdef NEVER
	switch(g_IRoSts->StatsReportPeriod)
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

		case 0:		//No Report
		default:
			Ret = FALSE;
		break;
	}	
#endif /* NEVER */

	return Ret;

}
///////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////

#endif /* NEVER */

#if 1	//2021-09-24

#ifdef PNCR21_TEST_USE
	#define FAN_ONE_DAY_SEC_VAL	120	//	24*60*60)
	#define FAN_20MIN_SEC_VAL	60	//	12*60)
#else
	#define FAN_ONE_DAY_SEC_VAL	86400	//	24*60*60)
	#define FAN_20MIN_SEC_VAL	1200	//	12*60)
#endif

#define FAN_ALM_5SEC_VAL	5	//2021-09-24 : 10-18

void PeriodFanCheck(void)
{
	if (g_IRoSts->PeriodFanOnOff == ENABLE)
	{
		if (g_IRoSts->ExtFANOnOff != ENABLE)	//FAN OFF
		{
			if (++g_SysSts->PeriodFanOffCnt >= FAN_ONE_DAY_SEC_VAL)
			{
				g_SysSts->PeriodFanOffCnt = FAN_ONE_DAY_SEC_VAL + 1;
				g_SysSts->PeriodFanOnFlag = TRUE;
			}
			else
			{
				g_SysSts->BpFanSts = g_IRoSts->ExtFANOnOff;		//2021-09-24 : 10-18
				//if (g_SysSts->PeriodFanOnFlag == TRUE)		//FAN 20Min, 40% ON ~ing
				//{
				//	g_SysSts->PeriodFanOffCnt = FAN_ONE_DAY_SEC_VAL + 1;
				//}
				//else
				//{
				//	g_SysSts->PeriodFanOffCnt = 0;			//Clear
				//}
			}
		}
		else
		{
			g_SysSts->PeriodFanOffCnt = 0;			//Clear
		}

		//FAN 20Min, 40% On Counter Check
		if (g_SysSts->PeriodFanOnFlag == TRUE)
		{
			if (++g_SysSts->PeriodFanOnCnt >= FAN_20MIN_SEC_VAL)
			{
				//g_SysSts->PeriodFanOnFlag = FALSE;
				//g_SysSts->PeriodFanOnCnt = 0;	//Clear
				PeriodBufferClear();
				g_IRoSts->CurrExtFANOnOff = 0xFF;				//2021-09-24 : 10-18
				g_IRoSts->ExtFANOnOff = g_SysSts->BpFanSts;		//2021-09-24 : 10-18
			}
			//2021-09-24 : 10-15 FAN Alm oucc 
			if ((GetiRoRcuType() == __MiBOS_IRO_MIMO) )
			{
				if ( (g_IRoSts->IRoAlm.ExtFanSisoAlm == ALARM) || 
					 (g_IRoSts->IRoAlm.ExtFanMimoAlm == ALARM) )
				{
					if (++g_SysSts->PeriodFanAlmCnt > FAN_ALM_5SEC_VAL)
					{
						PeriodBufferClear();
						g_IRoSts->CurrExtFANOnOff = 0xFF;				//2021-09-24 : 10-18
						g_IRoSts->ExtFANOnOff = g_SysSts->BpFanSts;		//2021-09-24 : 10-18
					}
				}
				else
				{
					g_SysSts->PeriodFanAlmCnt = 0;	//clear	//2021-09-24 : 10-18
				}
			}
			else
			{
				if (g_IRoSts->IRoAlm.ExtFanSisoAlm == ALARM) 
				{
					if (++g_SysSts->PeriodFanAlmCnt > FAN_ALM_5SEC_VAL)
					{
						PeriodBufferClear();
						g_IRoSts->CurrExtFANOnOff = 0xFF;				//2021-09-24 : 10-18
						g_IRoSts->ExtFANOnOff = g_SysSts->BpFanSts;		//2021-09-24 : 10-18
					}
				}
				else
				{
					g_SysSts->PeriodFanAlmCnt = 0;	//clear	//2021-09-24 : 10-18
				}				
			}
		}
		else
		{
			g_SysSts->PeriodFanOnCnt = 0;	//Clear
		}

		//2021-09-24 : 10-18
		if (g_SysSts->PeriodFanOnFlag != TRUE)
		{
			g_SysSts->PeriodFanAlmCnt = 0;	//2021-09-24 : 10-18
		}

		if (DebugCheckFunc(DEBUG_3TH_FAN_RPM, DEBUG_2ND_TX_ENABLE))
		{
			fw_dbgf(D_INFO, VT_GREEN "PeriodFanOnFlag[%d] Fan Cnt[%d, %d], FanAlm[%d, %d]\n" VT_END, g_SysSts->PeriodFanOnFlag, g_SysSts->PeriodFanOnCnt, g_SysSts->PeriodFanOffCnt, g_IRoSts->IRoAlm.ExtFanSisoAlm, g_IRoSts->IRoAlm.ExtFanMimoAlm); 
		}
	}
	else	//DISABLE, Clear
	{
		PeriodBufferClear();
	}
}

void PeriodBufferClear(void)
{
	g_SysSts->PeriodFanOnFlag = FALSE;
	g_SysSts->PeriodFanOnCnt = 0;
	g_SysSts->PeriodFanOffCnt = 0;
	g_SysSts->PeriodFanAlmCnt = 0;	//2021-09-24 : 10-18
}
#endif /* NEVER */

#if 1	//2025 pncr 25-12-03
void RvsAmpOnOffCheckCtrl(INT8U AmpInx)
{
	//ReControl

	switch(AmpInx)
	{
		case PAU_WLTE21_S_INX: 		
			if ( g_IRoSts->DrvRvsAmpOnOff_WLte21_S != g_PauCtrl[AmpInx].Amp_TRxPath.Rx0PathEn )
			{
				g_PauCtrl[AmpInx].Amp_TRxPath.Rx0PathEn = AmpEepRomRead(Bp_DrvRvsAmpOnOff_WLte21_S);
				g_PauCtrl[AmpInx].Amp_TRxPath.Flag.Rx0PathEn = AmpUseFlagReturnFunc(AmpInx);
			}
		break;
		case PAU_WLTE21_M_INX: 	
			if ( g_IRoSts->DrvRvsAmpOnOff_WLte21_M != g_PauCtrl[AmpInx].Amp_TRxPath.Rx0PathEn )
			{
				g_PauCtrl[AmpInx].Amp_TRxPath.Rx0PathEn = AmpEepRomRead(Bp_DrvRvsAmpOnOff_WLte21_M);
				g_PauCtrl[AmpInx].Amp_TRxPath.Flag.Rx0PathEn = AmpUseFlagReturnFunc(AmpInx);
			}		
		break;	

		case PAU_2G_LTE08_S_INX: 		
			if ( g_IRoSts->DrvRvsAmpOnOff_2G_Lte08_S != g_PauCtrl[AmpInx].Amp_TRxPath.Rx0PathEn )
			{
				g_PauCtrl[AmpInx].Amp_TRxPath.Rx0PathEn = AmpEepRomRead(Bp_DrvRvsAmpOnOff_2G_Lte08_S);
				g_PauCtrl[AmpInx].Amp_TRxPath.Flag.Rx0PathEn = AmpUseFlagReturnFunc(AmpInx);
			}
		break;
		case PAU_LTE08_M_INX: 	
			if ( g_IRoSts->DrvRvsAmpOnOff_Lte08_M != g_PauCtrl[AmpInx].Amp_TRxPath.Rx0PathEn )
			{
				g_PauCtrl[AmpInx].Amp_TRxPath.Rx0PathEn = AmpEepRomRead(Bp_DrvRvsAmpOnOff_Lte08_M);
				g_PauCtrl[AmpInx].Amp_TRxPath.Flag.Rx0PathEn = AmpUseFlagReturnFunc(AmpInx);
			}		
		break;	

		case PAU_LTE18_S_INX: 		
			if ( g_IRoSts->DrvRvsAmpOnOff_Lte18_S != g_PauCtrl[AmpInx].Amp_TRxPath.Rx0PathEn )
			{
				g_PauCtrl[AmpInx].Amp_TRxPath.Rx0PathEn = AmpEepRomRead(Bp_DrvRvsAmpOnOff_Lte18_S);
				g_PauCtrl[AmpInx].Amp_TRxPath.Flag.Rx0PathEn = AmpUseFlagReturnFunc(AmpInx);

				//fw_dbgfl( D_COM_CK, VT_YELLOW "[%S] Rx Amp %d Ctrl 11\n" VT_END, Amp_str(AmpInx), g_PauCtrl[AmpInx].Amp_TRxPath.Rx0PathEn);		//26-01 test
			}
		break;
		case PAU_LTE18_M_INX: 	
			if ( g_IRoSts->DrvRvsAmpOnOff_Lte18_M != g_PauCtrl[AmpInx].Amp_TRxPath.Rx0PathEn )
			{
				g_PauCtrl[AmpInx].Amp_TRxPath.Rx0PathEn = AmpEepRomRead(Bp_DrvRvsAmpOnOff_Lte18_M);
				g_PauCtrl[AmpInx].Amp_TRxPath.Flag.Rx0PathEn = AmpUseFlagReturnFunc(AmpInx);

				//fw_dbgfl( D_COM_CK, VT_YELLOW "[%S] Rx Amp %d Ctrl 12\n" VT_END, Amp_str(AmpInx), g_PauCtrl[AmpInx].Amp_TRxPath.Rx0PathEn);		//26-01 test
			}		
		break;	

		case PAU_LTE26_S_INX: 		
			//20M
			if ( g_IRoSts->DrvRvsAmpOnOff_Lte26_20M_S != g_PauCtrl[AmpInx].Amp_TRxPath.Rx0PathEn )
			{
				if ( (g_IRoSts->BandSelect_Lte26 == LTE26_BANDSEL_20M_10M) || (g_IRoSts->BandSelect_Lte26 == LTE26_BANDSEL_20M) )
				{
					g_PauCtrl[AmpInx].Amp_TRxPath.Rx0PathEn = AmpEepRomRead(Bp_DrvRvsAmpOnOff_Lte26_20M_S);
					g_PauCtrl[AmpInx].Amp_TRxPath.Flag.Rx0PathEn = AmpUseFlagReturnFunc(AmpInx);
				}
			}
			//10M
			if ( g_IRoSts->DrvRvsAmpOnOff_Lte26_10M_S != g_PauCtrl[AmpInx].Amp_TRxPath.Rx1PathEn )
			{
				if ( (g_IRoSts->BandSelect_Lte26 == LTE26_BANDSEL_20M_10M) || (g_IRoSts->BandSelect_Lte26 == LTE26_BANDSEL_10M) )
				{
					g_PauCtrl[AmpInx].Amp_TRxPath.Rx1PathEn = AmpEepRomRead(Bp_DrvRvsAmpOnOff_Lte26_10M_S);
					g_PauCtrl[AmpInx].Amp_TRxPath.Flag.Rx1PathEn = AmpUseFlagReturnFunc(AmpInx);
				}
			}			
		break;
		case PAU_LTE26_M_INX: 	
			//20M
			if ( g_IRoSts->DrvRvsAmpOnOff_Lte26_20M_M != g_PauCtrl[AmpInx].Amp_TRxPath.Rx0PathEn )
			{
				if ( (g_IRoSts->BandSelect_Lte26 == LTE26_BANDSEL_20M_10M) || (g_IRoSts->BandSelect_Lte26 == LTE26_BANDSEL_20M) )
				{
					g_PauCtrl[AmpInx].Amp_TRxPath.Rx0PathEn = AmpEepRomRead(Bp_DrvRvsAmpOnOff_Lte26_20M_M);
					g_PauCtrl[AmpInx].Amp_TRxPath.Flag.Rx0PathEn = AmpUseFlagReturnFunc(AmpInx);
				}
			}
			//10M
			if ( g_IRoSts->DrvRvsAmpOnOff_Lte26_10M_M != g_PauCtrl[AmpInx].Amp_TRxPath.Rx1PathEn )
			{
				if ( (g_IRoSts->BandSelect_Lte26 == LTE26_BANDSEL_20M_10M) || (g_IRoSts->BandSelect_Lte26 == LTE26_BANDSEL_10M) )
				{
					g_PauCtrl[AmpInx].Amp_TRxPath.Rx1PathEn = AmpEepRomRead(Bp_DrvRvsAmpOnOff_Lte26_10M_M);
					g_PauCtrl[AmpInx].Amp_TRxPath.Flag.Rx1PathEn = AmpUseFlagReturnFunc(AmpInx);
				}
			}			
		break;	


		default:	
			return;
		break;		
	}
}
#endif /* NEVER */

