#include "common_header.h"
#include "agent_define.h"
#include "agent_common_header.h"
#include "agent.h"

/*////////////////////////////////////////////////////////////////////////////*/
/*////////////////////////////////////////////////////////////////////////////*/
/*////////////////////////////////////////////////////////////////////////////*/
/* -------------------------------------------------------------------------- */
/* Definition                                                                 */
#define LOCAL_AGENT_NAME  "Compress_Download"
#define LOCAL_AGENT_INDEX AGENT_COMPRESS_DOWNLOAD
#define D_ITEM            D_COMPRESS_DOWNLOAD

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
int Compress_Download_Start( ST_QUEUE ** ppQueue, ST_Function_Table ** fun_tbl )
{
	return Local_Start( ppQueue, fun_tbl );
}

int Compress_Download_Stop( void )
{
	return Local_Stop( );
}

int Compress_Download_Stop_Signal( void )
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

/* -------------------------------------------------------------------------- */
/* Local Definition                                                           */
#define iRO_ID_MASK 	0x07


/* -------------------------------------------------------------------------- */
/* Local Variables Definition                                                 */
int unzip_finished = FALSE;
int unzip_rcu_zip_finished = FALSE;
int ftp_get_finished = FALSE;
int amp_update_finised = FALSE;


/* -------------------------------------------------------------------------- */
/* Local Functions Definition                                                 */
void InteralDownloadFunc(INT8U *Step);


/* -------------------------------------------------------------------------- */
/* Notify : Command                                                           */
static int local_notify( ST_Notify_Info * notify )
{
	int nReturn = ERR_SUCCESS;

#if 1
	int notify_type = 0;
	int err_type    = 0;

	ST_Notify_Info * notify_info = ( ST_Notify_Info *)notify;

	if ( NULL == notify_info ) 
		return ERR_FAIL;
		
	notify_type = notify_info->status & NOTIFY_COMMAND_MASK;
	err_type    = notify_info->status & ERR_MASK           ;	

	if ( NOTIFY_COMMAND_FTPGET == notify_type )
	{
		if ( ERR_FTPGET_PROCESS == err_type )
		{
			INT8U percentage = (INT8U)(((double)notify_info->received_size / 
			                   (double)notify_info->total_size) * 100.);

			g_IRoSts->DownloadProgressRO = percentage;

			if (DebugCheckFunc(DEBUG_3TH_COMPRESS_DOWNLOAD, DEBUG_2ND_TX_ENABLE))
				fw_dbgf( D_ERR, VT_RED "FTPGet : %lu / %lu (%d %%) \n" VT_END, notify_info->received_size, notify_info->total_size, percentage );
			
		}
		else if ( ERR_NOT_FOUND_HOST == err_type )
		{
			if (DebugCheckFunc(DEBUG_3TH_COMPRESS_DOWNLOAD, DEBUG_2ND_TX_ENABLE))
				fw_dbgf( D_ERR, VT_RED "FTPGet : FTP Service is not alive. \n" VT_END );
			WRCS_C_DL_Set_Download_State(C_DL_STATE_97);
			WRCS_C_DL_WDT_Init(g_C_DL_WDT_ERR, TRUE);			
		}
		else if ( ERR_NOT_FOUND_FILE == err_type )
		{
			if (DebugCheckFunc(DEBUG_3TH_COMPRESS_DOWNLOAD, DEBUG_2ND_TX_ENABLE))
				fw_dbgf( D_ERR, VT_RED "FTPGet : Not found a File or disconnected while the file is transmitted. \n" VT_END );
			WRCS_C_DL_Set_Download_State(C_DL_STATE_97);
			WRCS_C_DL_WDT_Init(g_C_DL_WDT_ERR, TRUE);
		}
		else if ( ERR_NOT_SERVICE == err_type )
		{
			if (DebugCheckFunc(DEBUG_3TH_COMPRESS_DOWNLOAD, DEBUG_2ND_TX_ENABLE))
				fw_dbgf( D_ERR, VT_RED "FTPGet : Host is alive but FTP is not service. \n" VT_END );
			WRCS_C_DL_Set_Download_State(C_DL_STATE_97);
			WRCS_C_DL_WDT_Init(g_C_DL_WDT_ERR, TRUE);
		}
		else if ( ERR_TIMEOUT == err_type )
		{
			if (DebugCheckFunc(DEBUG_3TH_COMPRESS_DOWNLOAD, DEBUG_2ND_TX_ENABLE))
				fw_dbgf( D_ERR, VT_RED "FTPGet : Timeout \n" VT_END );
			WRCS_C_DL_Set_Download_State(C_DL_STATE_97);
			WRCS_C_DL_WDT_Init(g_C_DL_WDT_ERR, TRUE);			
		}
		else if ( ERR_FAIL == err_type )
		{
			if (DebugCheckFunc(DEBUG_3TH_COMPRESS_DOWNLOAD, DEBUG_2ND_TX_ENABLE))
				fw_dbgf( D_ERR, VT_RED "FTPGet : Unknown FTP Status \n" VT_END );
			WRCS_C_DL_Set_Download_State(C_DL_STATE_97);
		}
		else /* Success */
		{
			if (DebugCheckFunc(DEBUG_3TH_COMPRESS_DOWNLOAD, DEBUG_2ND_TX_ENABLE))
				fw_dbgf( D_INFO, VT_GREEN "Success FTP Get... \n" VT_END );

//lew			ftp_get_finished = TRUE;
		}
	}
	else if ( NOTIFY_COMMAND_UNZIP == notify_type )
	{
		fw_dbgfl(D_INFO, VT_YELLOW "UNZIP NOTIFY [%02x]\n" VT_END, err_type);
		if ( ERR_FAIL_CRC == err_type )
		{
			if (DebugCheckFunc(DEBUG_3TH_COMPRESS_DOWNLOAD, DEBUG_2ND_TX_ENABLE))
				fw_dbgf( D_ERR, VT_RED "Unzip : CRC Error. \n" VT_END );

			if ((FileTpye != FILE_UBOOT_APP_ZIP) && (FileTpye != FILE_RCU_ZIP))
			{
				WRCS_C_DL_Set_Download_State(C_DL_STATE_99);
				WRCS_C_DL_WDT_Init(g_C_DL_WDT_ERR, TRUE);
			}
		}
		else if ( ERR_NOT_FOUND_FILE == err_type )
		{
			if (DebugCheckFunc(DEBUG_3TH_COMPRESS_DOWNLOAD, DEBUG_2ND_TX_ENABLE))
				fw_dbgf( D_ERR, VT_RED "Unzip : Not found a File \n" VT_END );

			if ((FileTpye != FILE_UBOOT_APP_ZIP) && (FileTpye != FILE_RCU_ZIP))
			{
				WRCS_C_DL_Set_Download_State(C_DL_STATE_99);
				WRCS_C_DL_WDT_Init(g_C_DL_WDT_ERR, TRUE);
			}
		}
		else if ( ERR_INVALID_TYPE == err_type )
		{
			if (DebugCheckFunc(DEBUG_3TH_COMPRESS_DOWNLOAD, DEBUG_2ND_TX_ENABLE))
				fw_dbgf( D_ERR, VT_RED "Unzip : Unknown File Type \n" VT_END );

			if ((FileTpye != FILE_UBOOT_APP_ZIP) && (FileTpye != FILE_RCU_ZIP))
			{
				WRCS_C_DL_Set_Download_State(C_DL_STATE_99);
				WRCS_C_DL_WDT_Init(g_C_DL_WDT_ERR, TRUE);
			}
		}		
		else if ( ERR_FAIL == err_type )
		{
			if (DebugCheckFunc(DEBUG_3TH_COMPRESS_DOWNLOAD, DEBUG_2ND_TX_ENABLE))
				fw_dbgf( D_ERR, VT_RED "Unzip : Unknown Error \n" VT_END );

			if ((FileTpye != FILE_UBOOT_APP_ZIP) && (FileTpye != FILE_RCU_ZIP))
			{
				WRCS_C_DL_Set_Download_State(C_DL_STATE_99);
				WRCS_C_DL_WDT_Init(g_C_DL_WDT_ERR, TRUE);
			}
		}
		else if ( ERR_INCOMPLETE == err_type )
		{
			if (DebugCheckFunc(DEBUG_3TH_COMPRESS_DOWNLOAD, DEBUG_2ND_TX_ENABLE))
				fw_dbgf( D_ERR, VT_RED "Unzip : Incomplete \n" VT_END );

			if ((FileTpye != FILE_UBOOT_APP_ZIP) && (FileTpye != FILE_RCU_ZIP))
			{
				WRCS_C_DL_Set_Download_State(C_DL_STATE_99);
				WRCS_C_DL_WDT_Init(g_C_DL_WDT_ERR, TRUE);
			}
		}
		else if ( ERR_NOT_SERVICE == err_type )
		{
			if (DebugCheckFunc(DEBUG_3TH_COMPRESS_DOWNLOAD, DEBUG_2ND_TX_ENABLE))
				fw_dbgf( D_ERR, VT_RED "Unzip : Not Service \n" VT_END );

			if ((FileTpye != FILE_UBOOT_APP_ZIP) && (FileTpye != FILE_RCU_ZIP))
			{
				WRCS_C_DL_Set_Download_State(C_DL_STATE_99);
				WRCS_C_DL_WDT_Init(g_C_DL_WDT_ERR, TRUE);
			}
		}
		else /* Success */
		{

			fw_dbgf( D_ERR, VT_RED "FileTpye[%d]\n" VT_END, FileTpye );
		
			if ( FILE_UBOOT_APP_ZIP == FileTpye )
			{
				fw_dbgf( D_ERR, VT_RED "FILE_UBOOT_APP_ZIP Success\n" VT_END );

			//test
			g_SysSts->Debug[0] = DEBUG_1ST_ENABLE;
			g_SysSts->Debug[1] = DEBUG_2ND_ALL_ENABLE;
			g_SysSts->Debug[2] = DEBUG_3TH_UBOOT_ZIP_DOWNLOAD;

				WRCS_UBOOT_ZIP_RCU_File_Check();
			}
			else if ( FILE_RCU_ZIP == FileTpye )
			{
				unzip_rcu_zip_finished = TRUE;
				fw_dbgf( D_ERR, VT_RED "unzip_rcu_zip_finished\n" VT_END );
			}
			else
			{
				unzip_finished = TRUE;
				fw_dbgf( D_ERR, VT_RED "unzip_finished\n" VT_END );
			}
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


}

static void Local_Routine( void )
{
	//g_SysSts->OduSts.OduLinkFail[COMM_SERIAL] = ALARM;		//test


	/*
	 *  After Unzip
	 */
	if (unzip_rcu_zip_finished == TRUE)
	{
		fw_dbgfl(D_INFO, VT_MAGENTA "Unzip (RCU) Finished\n" VT_END);
		unzip_rcu_zip_finished = FALSE;

		// check and remove both prefix and suffix if tag is included into a file.
		if (WRCS_DL_RCUZIP_File_Check() == TRUE)
		{
			//RCU File Exist
			g_IRoSts->MhsRoRcuDlState[0] = DL_STATE_DL_WAIT;
			g_IRoSts->MhsRoRcuDlState[1] = 100;					//100%

			if (DebugCheckFunc(DEBUG_3TH_COMPRESS_DOWNLOAD, DEBUG_2ND_TX_ENABLE))
				fw_dbgf(D_INFO, VT_RED "WRCS_DL_RCUZIP_File_Check FileTpye[%d][%d]\n" VT_END, FileTpye, FILE_APP);
		}
		else
		{
			g_IRoSts->MhsRoRcuDlState[0] = DL_STATE_IDLE;
			g_IRoSts->MhsRoRcuDlState[1] = 0;					//0%

			if (DebugCheckFunc(DEBUG_3TH_COMPRESS_DOWNLOAD, DEBUG_2ND_TX_ENABLE))
				fw_dbgf(D_INFO, VT_RED "RCU No File 1\n" VT_END);
		}

		// Display Result of File Check

		// DTU Download
		// Check Target Device
		if (g_SysSts->DLSts.InternalDownLoadStep_DtuSiso == INT_DL_WAIT)
			g_SysSts->DLSts.InternalDownLoadStep_DtuSiso = INT_AMP_DL_START;

		if (g_SysSts->DLSts.InternalDownLoadStep_DtuMimo == INT_DL_WAIT)
			g_SysSts->DLSts.InternalDownLoadStep_DtuMimo = INT_AMP_DL_START;

		// AMP Download
		// Check Target Device
		if (g_SysSts->DLSts.InternalDownLoadStep_AmpSiso == INT_DL_WAIT)
			g_SysSts->DLSts.InternalDownLoadStep_AmpSiso = INT_AMP_DL_START;
	
		if (g_SysSts->DLSts.InternalDownLoadStep_AmpMimo == INT_DL_WAIT)
			g_SysSts->DLSts.InternalDownLoadStep_AmpMimo = INT_AMP_DL_START;

		// PSU Download
		// Check Target Device
		if (g_SysSts->DLSts.InternalDownLoadStep_PSU == INT_DL_WAIT)
			g_SysSts->DLSts.InternalDownLoadStep_PSU = INT_AMP_DL_START;

		// RCU Download
		// Check Target Device

	}

	/*
	 *  AMP Update
	 */
	InteralDownloadFunc(&g_SysSts->DLSts.InternalDownLoadStep_AmpSiso);
#ifdef NEVER
	InteralDownloadFunc(&g_SysSts->DLSts.InternalDownLoadStep_AmpMimo);
	InteralDownloadFunc(&g_SysSts->DLSts.InternalDownLoadStep_PSU);
	InteralDownloadFunc(&g_SysSts->DLSts.InternalDownLoadStep_DtuSiso);
	InteralDownloadFunc(&g_SysSts->DLSts.InternalDownLoadStep_DtuMimo);
#endif /* NEVER */

#ifdef NEVER
	if (DebugCheckFunc(DEBUG_3TH_COMPRESS_DOWNLOAD, DEBUG_2ND_TX_ENABLE))
		fw_dbgf(D_INFO, VT_BLUE "InternalDownLoadStep[%d,%d,%d,%d,%d]\n" VT_END, 
				g_SysSts->DLSts.InternalDownLoadStep_AmpSiso,
				g_SysSts->DLSts.InternalDownLoadStep_AmpMimo,
				g_SysSts->DLSts.InternalDownLoadStep_PSU,
				g_SysSts->DLSts.InternalDownLoadStep_DtuSiso,
				g_SysSts->DLSts.InternalDownLoadStep_DtuMimo);
#endif /* NEVER */
	
#if 0
	/*
	 *  After Unzip
	 */
	if (unzip_finished == TRUE)
	{
		unzip_finished = FALSE;

		// Remove files
		sys_rm( FTP_FIRMWARE_PATH, NULL, 1 );

		// Move files
		sys_mv( FTP_FIRMWARE_PATH, DOWNLOAD_UNZIP_PATH, NULL, 1 );

		// Move zip file
		sys_mv( FTP_ZIP_PATH, DOWNLOAD_PATH, FIRMWARE_FILE, 0 );

		///////////////////////////////////////////////////////////////////////
		WriteEEprom(Bp_BeginCompressedDownload, 1);
		//////////////////////////////////////////////////////////////////////

		// check and remove both prefix and suffix if tag is included into a file.
		WRCS_C_DL_RCU_File_Check();

		// update download state  ==> decompress complete.
		WRCS_C_DL_Set_Download_State(C_DL_STATE_3);

		if (DebugCheckFunc(DEBUG_3TH_COMPRESS_DOWNLOAD, DEBUG_2ND_TX_ENABLE))
			fw_dbgf( D_INFO, VT_GREEN "Success Unzip... \n" VT_END );

		if ((g_SysSts->SysSubID.QRO & iRO_ID_MASK) == g_SysSts->DLSts.FirstRoIndex)			//2016-08-17 iRO_ID_MASK
		{
			WRCS_C_DL_FTP_Server_Open();

			WRCS_C_DL_Set_Download_State(C_DL_STATE_6);
		}
		else
		{
			WRCS_C_DL_Set_Download_State(C_DL_STATE_16);
		}

		// DTU Download
		WRCS_C_DL_DTU_Update();
		
		C_DL_Save_FwUpdateTime();

		if ((g_SysSts->SysSubID.QRO & iRO_ID_MASK) == g_SysSts->DLSts.FirstRoIndex)			//2016-08-17 iRO_ID_MASK
		{
			WRCS_C_DL_Set_Download_State(C_DL_STATE_7);
			WriteEEprom(Bp_C_DL_ROState, C_DL_STATE_7);
		}
		else
		{
			WRCS_C_DL_Set_Download_State(C_DL_STATE_17);
			WriteEEprom(Bp_C_DL_ROState, C_DL_STATE_17);
		}

		// AMP DownLoad
		if (g_SysSts->DLSts.InternalDownLoadStep == INT_DL_WAIT)
		{
			// set Internal Download, Amp Download Start
			g_SysSts->DLSts.InternalDownLoadStep = INT_FW_UPDATE_TIME_CHECK;
		}
	}

	/*
	 *  After FTP get
	 */
	if (ftp_get_finished == TRUE)
	{
		ftp_get_finished = FALSE;

		WRCS_C_DL_Decompress_FILE();
	}

	/*
	 *  WRCS Download Main Routine
	 */
	WRCS_C_DL_Routine();
	
#ifdef NEVER	//2016-08-17 check?	
	/*
	 *  DTU Update
	 */
	ST_IROStsStr *Sts = g_IRoSts;

	if (DebugCheckFunc(DEBUG_3TH_COMPRESS_DOWNLOAD, DEBUG_2ND_TX_ENABLE))
		fw_dbgf(D_INFO, VT_CYAN "Download State RO = %d\n" VT_END, Sts->DownloadStateRO);

	if ((Sts->DownloadStateRO == C_DL_STATE_3) || (Sts->DownloadStateRO == C_DL_STATE_4) ||
			(Sts->DownloadStateRO == C_DL_STATE_6) || (Sts->DownloadStateRO == C_DL_STATE_16) ||
			(Sts->DownloadStateRO == C_DL_STATE_7) || (Sts->DownloadStateRO == C_DL_STATE_17) ||
			(Sts->DownloadStateRO == C_DL_STATE_10) || (Sts->DownloadStateRO == C_DL_STATE_20))
	{
		if (DebugCheckFunc(DEBUG_3TH_COMPRESS_DOWNLOAD, DEBUG_2ND_TX_ENABLE))
			fw_dbgf(D_INFO, VT_CYAN "Download State DTU = %d\n" VT_END, Sts->DownloadDTU.State);

		switch (Sts->DownloadDTU.State)
		{
		case C_DL_DTU_ST_DOWNLOADING_CPU:
			if (Sts->DownloadDTU.Ctrl != C_DL_DTU_CMD_WAIT_RESET)
				Sts->DownloadDTU.Ctrl = C_DL_DTU_CMD_WAIT_RESET;

			if (DebugCheckFunc(DEBUG_3TH_COMPRESS_DOWNLOAD, DEBUG_2ND_TX_ENABLE))
				fw_dbgf(D_INFO, VT_CYAN "[WRCS_C_DL [[DTU]]] State %d.\n" VT_END, Sts->DownloadDTU.State);

			// Update Download Results
			Sts->C_DL_ResultSts.RoDtu.Rcu = C_DL_RESULT_DOWNLOADING;
			if (DebugCheckFunc(DEBUG_3TH_COMPRESS_DOWNLOAD, DEBUG_2ND_TX_ENABLE))
				fw_dbgf(D_INFO, VT_RED "[Set Result] DTU RCU Downloading\n" VT_END);

			if (WRCS_C_DL_WDT_Is_Enabled(g_C_DL_WDT_DTU) == TRUE)
				WRCS_C_DL_WDT_Set_Alive(g_C_DL_WDT_DTU);
			break;

		case C_DL_DTU_ST_DOWNLOADING_FPGA:
			if (Sts->DownloadDTU.Ctrl != C_DL_DTU_CMD_WAIT_RESET)
				Sts->DownloadDTU.Ctrl = C_DL_DTU_CMD_WAIT_RESET;

			if (DebugCheckFunc(DEBUG_3TH_COMPRESS_DOWNLOAD, DEBUG_2ND_TX_ENABLE))
				fw_dbgf(D_INFO, VT_CYAN "[WRCS_C_DL [[DTU]]] State %d.\n" VT_END, Sts->DownloadDTU.State);

			// Update Download Results
			Sts->C_DL_ResultSts.RoDtu.Fpga= C_DL_RESULT_DOWNLOADING;
			if (DebugCheckFunc(DEBUG_3TH_COMPRESS_DOWNLOAD, DEBUG_2ND_TX_ENABLE))
				fw_dbgf(D_INFO, VT_RED "[Set Result] DTU FPGA Downloading\n" VT_END);

			if (WRCS_C_DL_WDT_Is_Enabled(g_C_DL_WDT_DTU) == TRUE)
				WRCS_C_DL_WDT_Set_Alive(g_C_DL_WDT_DTU);
			break;

		case C_DL_DTU_ST_WAIT_RESET:
			if (DebugCheckFunc(DEBUG_3TH_COMPRESS_DOWNLOAD, DEBUG_2ND_TX_ENABLE))
				fw_dbgf(D_INFO, VT_CYAN "[WRCS_C_DL [[DTU]]] State %d.\n" VT_END, Sts->DownloadDTU.State);
			break;

		case C_DL_DTU_ST_DOWNLODING_FAILURE:
			if (DebugCheckFunc(DEBUG_3TH_COMPRESS_DOWNLOAD, DEBUG_2ND_TX_ENABLE))
				fw_dbgf(D_INFO, VT_CYAN "[WRCS_C_DL [[DTU]]] State %d.\n" VT_END, Sts->DownloadDTU.State);
			//////////////////////////////////////////////////////////////
			// DO SOMETHING
			//////////////////////////////////////////////////////////////
		
			// Update Download Results
			if (Sts->C_DL_ResultSts.RoDtu.Rcu != C_DL_RESULT_NOT_USE_FILE)
			{
				Sts->C_DL_ResultSts.RoDtu.Rcu = C_DL_RESULT_FAIL_ETC;
				if (DebugCheckFunc(DEBUG_3TH_COMPRESS_DOWNLOAD, DEBUG_2ND_TX_ENABLE))
					fw_dbgf(D_INFO, VT_RED "[Set Result] DTU RCU Failure\n" VT_END);
			}

			if (Sts->C_DL_ResultSts.RoDtu.Fpga != C_DL_RESULT_NOT_USE_FILE)
			{
				Sts->C_DL_ResultSts.RoDtu.Fpga = C_DL_RESULT_FAIL_ETC;
				if (DebugCheckFunc(DEBUG_3TH_COMPRESS_DOWNLOAD, DEBUG_2ND_TX_ENABLE))
					fw_dbgf(D_INFO, VT_RED "[Set Result] DTU FPGA Failure\n" VT_END);
			}

			if (g_SysSts->DLSts.DtuDLRetryCnt == 1)
			{
				int escape_cnt = 60;
				if (DebugCheckFunc(DEBUG_3TH_COMPRESS_DOWNLOAD, DEBUG_2ND_TX_ENABLE))
					fw_dbgf(D_INFO, VT_RED "[DTU Update] Failure, trying again!!\n" VT_END);
			
				g_SysSts->DLSts.DtuDLRetryCnt = 0;
				g_OduCtrl->OptReset = 0;
				g_OduCtrl->Flag.OptReset = SET;

				while (1)
				{
					if (Sts->DownloadDTU.State == C_DL_DTU_ST_INIT)
					{
						g_IRoSts->DownloadDTU.Ctrl = C_DL_DTU_CMD_BEGIN_DOWNLOAD;
						break;
					}

					if (--escape_cnt <= 0)
					{
						if (DebugCheckFunc(DEBUG_3TH_COMPRESS_DOWNLOAD, DEBUG_2ND_TX_ENABLE))
							fw_dbgf(D_INFO, VT_RED "[DTU Update] Timeout!!\n" VT_END);

						if (g_SysSts->SysSubID.QRO == g_SysSts->DLSts.FirstRoIndex)
							WRCS_C_DL_Set_Download_State(C_DL_STATE_9);
						else
							WRCS_C_DL_Set_Download_State(C_DL_STATE_19);

						break;
					}

					sys_sleep(1000);
				}
			}
			else if (g_SysSts->DLSts.DtuDLRetryCnt == 0)
			{
				if (g_SysSts->SysSubID.QRO == g_SysSts->DLSts.FirstRoIndex)
					WRCS_C_DL_Set_Download_State(C_DL_STATE_9);
				else
					WRCS_C_DL_Set_Download_State(C_DL_STATE_19);
			}
			break;

		case C_DL_DTU_ST_INIT:
		default:
			if (DebugCheckFunc(DEBUG_3TH_COMPRESS_DOWNLOAD, DEBUG_2ND_TX_ENABLE))
				fw_dbgf(D_INFO, VT_CYAN "DownloadDTU Ctrl = %d\n" VT_END, Sts->DownloadDTU.Ctrl);

			if (Sts->DownloadDTU.Ctrl == C_DL_DTU_CMD_RESET)
			{
				Sts->DownloadDTU.Ctrl = C_DL_DTU_CMD_INIT;

				if (Sts->C_DL_ResultSts.RoDtu.Rcu != C_DL_RESULT_NOT_USE_FILE)
				{
					Sts->C_DL_ResultSts.RoDtu.Rcu = C_DL_RESULT_COMPLETE;
					g_SysSts->OduSts.InventoryFirstRecvFlag = FALSE;		//2015-04-06
					if (DebugCheckFunc(DEBUG_3TH_COMPRESS_DOWNLOAD, DEBUG_2ND_TX_ENABLE))
						fw_dbgf(D_INFO, VT_RED "[Set Result] DTU RCU Complete\n" VT_END);
				}

				if (Sts->C_DL_ResultSts.RoDtu.Fpga != C_DL_RESULT_NOT_USE_FILE)
				{
					Sts->C_DL_ResultSts.RoDtu.Fpga = C_DL_RESULT_COMPLETE;
					g_SysSts->OduSts.InventoryFirstRecvFlag = FALSE;		//2015-04-06
					if (DebugCheckFunc(DEBUG_3TH_COMPRESS_DOWNLOAD, DEBUG_2ND_TX_ENABLE))
						fw_dbgf(D_INFO, VT_RED "[Set Result] DTU FPGA Complete\n" VT_END);
				}

				// Start RCU Upgrade
				WRCS_C_DL_RCU_Update();
			}
			//////////////////////////////////////////////////////////////
			// DO SOMETHING
			//////////////////////////////////////////////////////////////
			break;
		}
	}


	//2014-04-26 lew

	/*
	 *  AMP Update
	 */
	InteralDownloadFunc(&g_SysSts->DLSts.InternalDownLoadStep);
	
	if (amp_update_finised == TRUE)
	{
		// Update Download Results
		if (Sts->DownloadDTU.State == C_DL_DTU_ST_WAIT_RESET)
		{
			if (DebugCheckFunc(DEBUG_3TH_COMPRESS_DOWNLOAD, DEBUG_2ND_TX_ENABLE))
				fw_dbgf(D_INFO, VT_CYAN "[[DTU]] Set Wait Reset Command\n" VT_END);

			if (WRCS_C_DL_WDT_Is_Enabled(g_C_DL_WDT_DTU) == TRUE)
				WRCS_C_DL_WDT_Init(g_C_DL_WDT_DTU, FALSE);

			g_IRoSts->DownloadDTU.Ctrl = C_DL_DTU_CMD_RESET;
			amp_update_finised = FALSE;
		}
		else if ((Sts->DownloadDTU.State == C_DL_DTU_ST_DOWNLOADING_CPU) ||
				(Sts->DownloadDTU.State == C_DL_DTU_ST_DOWNLOADING_FPGA))
		{
			if (DebugCheckFunc(DEBUG_3TH_COMPRESS_DOWNLOAD, DEBUG_2ND_TX_ENABLE))
				fw_dbgf(D_INFO, VT_CYAN "[[DTU]] Wait Downloading\n" VT_END);

			if (WRCS_C_DL_WDT_Is_Enabled(g_C_DL_WDT_DTU) == FALSE)
				WRCS_C_DL_WDT_Init(g_C_DL_WDT_DTU, TRUE);
		}
		else
		{
			if (Sts->DownloadDTU.Ctrl == C_DL_DTU_CMD_BEGIN_DOWNLOAD)
			{
				if (DebugCheckFunc(DEBUG_3TH_COMPRESS_DOWNLOAD, DEBUG_2ND_TX_ENABLE))
					fw_dbgf(D_INFO, VT_CYAN "[[DTU]] Stop Download\n" VT_END);

				Sts->DownloadDTU.Ctrl = C_DL_DTU_CMD_STOP_DOWNLOAD;
			}

			// Start RCU Upgrade
			WRCS_C_DL_RCU_Update();
		}
	}

	if ((WRCS_C_DL_WDT_Is_Timed_Out(g_C_DL_WDT) == TRUE) ||
			(WRCS_C_DL_WDT_Is_Timed_Out(g_C_DL_WDT_ERR) == TRUE))
	{
		WRCS_C_DL_Set_Download_State(C_DL_STATE_INIT);

		// ensure DTU command and RO Upgrade Progress
		g_IRoSts->DownloadDTU.Ctrl = C_DL_DTU_CMD_INIT;
		g_IRoSts->DownloadProgressRO = 0;
	}

	if (WRCS_C_DL_WDT_Is_Timed_Out(g_C_DL_WDT_DTU) == TRUE)
	{
		g_IRoSts->DownloadDTU.Ctrl = C_DL_DTU_CMD_STOP_DOWNLOAD;

		// Start RCU Upgrade
		WRCS_C_DL_RCU_Update();
	}
#endif /* NEVER */
	
#endif /* NEVER */

#if 0
	/*
	 *  After Unzip
	 */
	if (unzip_finished == TRUE)
	{
		unzip_finished = FALSE;

		// Remove files
		sys_rm( FTP_FIRMWARE_PATH, NULL, 1 );

		// Move files
		sys_mv( FTP_FIRMWARE_PATH, DOWNLOAD_UNZIP_PATH, NULL, 1 );

		// Move zip file
		sys_mv( FTP_ZIP_PATH, DOWNLOAD_PATH, FIRMWARE_FILE, 0 );

		///////////////////////////////////////////////////////////////////////
		WriteEEprom(Bp_BeginCompressedDownload, 1);
		//////////////////////////////////////////////////////////////////////

		// check and remove both prefix and suffix if tag is included into a file.
		WRCS_C_DL_RCU_File_Check();

		// update download state  ==> decompress complete.
		WRCS_C_DL_Set_Download_State(C_DL_STATE_3);

		if (DebugCheckFunc(DEBUG_3TH_COMPRESS_DOWNLOAD, DEBUG_2ND_TX_ENABLE))
			fw_dbgf( D_INFO, VT_GREEN "Success Unzip... \n" VT_END );

		if (g_SysSts->SysSubID.QRO == g_SysSts->DLSts.FirstRoIndex)
		{
			WRCS_C_DL_FTP_Server_Open();

			WRCS_C_DL_Set_Download_State(C_DL_STATE_6);
		}
		else
		{
			WRCS_C_DL_Set_Download_State(C_DL_STATE_16);
		}

		// DTU Download
		WRCS_C_DL_DTU_Update();
		
		C_DL_Save_FwUpdateTime();

		if (g_SysSts->SysSubID.QRO == g_SysSts->DLSts.FirstRoIndex)
		{
			WRCS_C_DL_Set_Download_State(C_DL_STATE_7);
			WriteEEprom(Bp_C_DL_ROState, C_DL_STATE_7);
		}
		else
		{
			WRCS_C_DL_Set_Download_State(C_DL_STATE_17);
			WriteEEprom(Bp_C_DL_ROState, C_DL_STATE_17);
		}

		//[m] 2014-04-27 lew			
		// AMP DownLoad
		if (g_SysSts->DLSts.InternalDownLoadStep == INT_DL_WAIT)
		{
			// set Internal Download, Amp Download Start
			g_SysSts->DLSts.InternalDownLoadStep = INT_FW_UPDATE_TIME_CHECK;
		}
		//[e] 			
	}

	/*
	 *  After FTP get
	 */
	if (ftp_get_finished == TRUE)
	{
		ftp_get_finished = FALSE;

		WRCS_C_DL_Decompress_FILE();
	}

	/*
	 *  WRCS Download Main Routine
	 */
	WRCS_C_DL_Routine();
	

	/*
	 *  DTU Update
	 */
	ST_IROStsStr *Sts = g_IRoSts;

#ifdef NEVER	//2016-08-17 check?	
	if (DebugCheckFunc(DEBUG_3TH_COMPRESS_DOWNLOAD, DEBUG_2ND_TX_ENABLE))
		fw_dbgf(D_INFO, VT_CYAN "Download State RO = %d\n" VT_END, Sts->DownloadStateRO);

	if ((Sts->DownloadStateRO == C_DL_STATE_3) || (Sts->DownloadStateRO == C_DL_STATE_4) ||
			(Sts->DownloadStateRO == C_DL_STATE_6) || (Sts->DownloadStateRO == C_DL_STATE_16) ||
			(Sts->DownloadStateRO == C_DL_STATE_7) || (Sts->DownloadStateRO == C_DL_STATE_17) ||
			(Sts->DownloadStateRO == C_DL_STATE_10) || (Sts->DownloadStateRO == C_DL_STATE_20))
	{
		if (DebugCheckFunc(DEBUG_3TH_COMPRESS_DOWNLOAD, DEBUG_2ND_TX_ENABLE))
			fw_dbgf(D_INFO, VT_CYAN "Download State DTU = %d\n" VT_END, Sts->DownloadDTU.State);

		switch (Sts->DownloadDTU.State)
		{
		case C_DL_DTU_ST_DOWNLOADING_CPU:
			if (Sts->DownloadDTU.Ctrl != C_DL_DTU_CMD_WAIT_RESET)
				Sts->DownloadDTU.Ctrl = C_DL_DTU_CMD_WAIT_RESET;

			if (DebugCheckFunc(DEBUG_3TH_COMPRESS_DOWNLOAD, DEBUG_2ND_TX_ENABLE))
				fw_dbgf(D_INFO, VT_CYAN "[WRCS_C_DL [[DTU]]] State %d.\n" VT_END, Sts->DownloadDTU.State);

			// Update Download Results
			Sts->C_DL_ResultSts.RoDtu.Rcu = C_DL_RESULT_DOWNLOADING;
			if (DebugCheckFunc(DEBUG_3TH_COMPRESS_DOWNLOAD, DEBUG_2ND_TX_ENABLE))
				fw_dbgf(D_INFO, VT_RED "[Set Result] DTU RCU Downloading\n" VT_END);

			if (WRCS_C_DL_WDT_Is_Enabled(g_C_DL_WDT_DTU) == TRUE)
				WRCS_C_DL_WDT_Set_Alive(g_C_DL_WDT_DTU);
			break;

		case C_DL_DTU_ST_DOWNLOADING_FPGA:
			if (Sts->DownloadDTU.Ctrl != C_DL_DTU_CMD_WAIT_RESET)
				Sts->DownloadDTU.Ctrl = C_DL_DTU_CMD_WAIT_RESET;

			if (DebugCheckFunc(DEBUG_3TH_COMPRESS_DOWNLOAD, DEBUG_2ND_TX_ENABLE))
				fw_dbgf(D_INFO, VT_CYAN "[WRCS_C_DL [[DTU]]] State %d.\n" VT_END, Sts->DownloadDTU.State);

			// Update Download Results
			Sts->C_DL_ResultSts.RoDtu.Fpga= C_DL_RESULT_DOWNLOADING;
			if (DebugCheckFunc(DEBUG_3TH_COMPRESS_DOWNLOAD, DEBUG_2ND_TX_ENABLE))
				fw_dbgf(D_INFO, VT_RED "[Set Result] DTU FPGA Downloading\n" VT_END);

			if (WRCS_C_DL_WDT_Is_Enabled(g_C_DL_WDT_DTU) == TRUE)
				WRCS_C_DL_WDT_Set_Alive(g_C_DL_WDT_DTU);
			break;

		case C_DL_DTU_ST_WAIT_RESET:
			if (DebugCheckFunc(DEBUG_3TH_COMPRESS_DOWNLOAD, DEBUG_2ND_TX_ENABLE))
				fw_dbgf(D_INFO, VT_CYAN "[WRCS_C_DL [[DTU]]] State %d.\n" VT_END, Sts->DownloadDTU.State);
			break;

		case C_DL_DTU_ST_DOWNLODING_FAILURE:
			if (DebugCheckFunc(DEBUG_3TH_COMPRESS_DOWNLOAD, DEBUG_2ND_TX_ENABLE))
				fw_dbgf(D_INFO, VT_CYAN "[WRCS_C_DL [[DTU]]] State %d.\n" VT_END, Sts->DownloadDTU.State);
			//////////////////////////////////////////////////////////////
			// DO SOMETHING
			//////////////////////////////////////////////////////////////
		
			// Update Download Results
			if (Sts->C_DL_ResultSts.RoDtu.Rcu != C_DL_RESULT_NOT_USE_FILE)
			{
				Sts->C_DL_ResultSts.RoDtu.Rcu = C_DL_RESULT_FAIL_ETC;
				if (DebugCheckFunc(DEBUG_3TH_COMPRESS_DOWNLOAD, DEBUG_2ND_TX_ENABLE))
					fw_dbgf(D_INFO, VT_RED "[Set Result] DTU RCU Failure\n" VT_END);
			}

			if (Sts->C_DL_ResultSts.RoDtu.Fpga != C_DL_RESULT_NOT_USE_FILE)
			{
				Sts->C_DL_ResultSts.RoDtu.Fpga = C_DL_RESULT_FAIL_ETC;
				if (DebugCheckFunc(DEBUG_3TH_COMPRESS_DOWNLOAD, DEBUG_2ND_TX_ENABLE))
					fw_dbgf(D_INFO, VT_RED "[Set Result] DTU FPGA Failure\n" VT_END);
			}

			if (g_SysSts->DLSts.DtuDLRetryCnt == 1)
			{
				int escape_cnt = 60;
				if (DebugCheckFunc(DEBUG_3TH_COMPRESS_DOWNLOAD, DEBUG_2ND_TX_ENABLE))
					fw_dbgf(D_INFO, VT_RED "[DTU Update] Failure, trying again!!\n" VT_END);
			
				g_SysSts->DLSts.DtuDLRetryCnt = 0;
				g_OduCtrl->OptReset = 0;
				g_OduCtrl->Flag.OptReset = SET;

				while (1)
				{
					if (Sts->DownloadDTU.State == C_DL_DTU_ST_INIT)
					{
						g_IRoSts->DownloadDTU.Ctrl = C_DL_DTU_CMD_BEGIN_DOWNLOAD;
						break;
					}

					if (--escape_cnt <= 0)
					{
						if (DebugCheckFunc(DEBUG_3TH_COMPRESS_DOWNLOAD, DEBUG_2ND_TX_ENABLE))
							fw_dbgf(D_INFO, VT_RED "[DTU Update] Timeout!!\n" VT_END);

						if (g_SysSts->SysSubID.QRO == g_SysSts->DLSts.FirstRoIndex)
							WRCS_C_DL_Set_Download_State(C_DL_STATE_9);
						else
							WRCS_C_DL_Set_Download_State(C_DL_STATE_19);

						break;
					}

					sys_sleep(1000);
				}
			}
			else if (g_SysSts->DLSts.DtuDLRetryCnt == 0)
			{
				if (g_SysSts->SysSubID.QRO == g_SysSts->DLSts.FirstRoIndex)
					WRCS_C_DL_Set_Download_State(C_DL_STATE_9);
				else
					WRCS_C_DL_Set_Download_State(C_DL_STATE_19);
			}
			break;

		case C_DL_DTU_ST_INIT:
		default:
			if (DebugCheckFunc(DEBUG_3TH_COMPRESS_DOWNLOAD, DEBUG_2ND_TX_ENABLE))
				fw_dbgf(D_INFO, VT_CYAN "DownloadDTU Ctrl = %d\n" VT_END, Sts->DownloadDTU.Ctrl);

			if (Sts->DownloadDTU.Ctrl == C_DL_DTU_CMD_RESET)
			{
				Sts->DownloadDTU.Ctrl = C_DL_DTU_CMD_INIT;

				if (Sts->C_DL_ResultSts.RoDtu.Rcu != C_DL_RESULT_NOT_USE_FILE)
				{
					Sts->C_DL_ResultSts.RoDtu.Rcu = C_DL_RESULT_COMPLETE;
					g_SysSts->OduSts.InventoryFirstRecvFlag = FALSE;		//2015-04-06
					if (DebugCheckFunc(DEBUG_3TH_COMPRESS_DOWNLOAD, DEBUG_2ND_TX_ENABLE))
						fw_dbgf(D_INFO, VT_RED "[Set Result] DTU RCU Complete\n" VT_END);
				}

				if (Sts->C_DL_ResultSts.RoDtu.Fpga != C_DL_RESULT_NOT_USE_FILE)
				{
					Sts->C_DL_ResultSts.RoDtu.Fpga = C_DL_RESULT_COMPLETE;
					g_SysSts->OduSts.InventoryFirstRecvFlag = FALSE;		//2015-04-06
					if (DebugCheckFunc(DEBUG_3TH_COMPRESS_DOWNLOAD, DEBUG_2ND_TX_ENABLE))
						fw_dbgf(D_INFO, VT_RED "[Set Result] DTU FPGA Complete\n" VT_END);
				}

				// Start RCU Upgrade
				WRCS_C_DL_RCU_Update();
			}
			//////////////////////////////////////////////////////////////
			// DO SOMETHING
			//////////////////////////////////////////////////////////////
			break;
		}
	}

	//2014-04-26 lew

	/*
	 *  AMP Update
	 */
	InteralDownloadFunc(&g_SysSts->DLSts.InternalDownLoadStep);
	
	if (amp_update_finised == TRUE)
	{
		// Update Download Results
		if (Sts->DownloadDTU.State == C_DL_DTU_ST_WAIT_RESET)
		{
			if (DebugCheckFunc(DEBUG_3TH_COMPRESS_DOWNLOAD, DEBUG_2ND_TX_ENABLE))
				fw_dbgf(D_INFO, VT_CYAN "[[DTU]] Set Wait Reset Command\n" VT_END);

			if (WRCS_C_DL_WDT_Is_Enabled(g_C_DL_WDT_DTU) == TRUE)
				WRCS_C_DL_WDT_Init(g_C_DL_WDT_DTU, FALSE);

			g_IRoSts->DownloadDTU.Ctrl = C_DL_DTU_CMD_RESET;
			amp_update_finised = FALSE;
		}
		else if ((Sts->DownloadDTU.State == C_DL_DTU_ST_DOWNLOADING_CPU) ||
				(Sts->DownloadDTU.State == C_DL_DTU_ST_DOWNLOADING_FPGA))
		{
			if (DebugCheckFunc(DEBUG_3TH_COMPRESS_DOWNLOAD, DEBUG_2ND_TX_ENABLE))
				fw_dbgf(D_INFO, VT_CYAN "[[DTU]] Wait Downloading\n" VT_END);

			if (WRCS_C_DL_WDT_Is_Enabled(g_C_DL_WDT_DTU) == FALSE)
				WRCS_C_DL_WDT_Init(g_C_DL_WDT_DTU, TRUE);
		}
		else
		{
			if (Sts->DownloadDTU.Ctrl == C_DL_DTU_CMD_BEGIN_DOWNLOAD)
			{
				if (DebugCheckFunc(DEBUG_3TH_COMPRESS_DOWNLOAD, DEBUG_2ND_TX_ENABLE))
					fw_dbgf(D_INFO, VT_CYAN "[[DTU]] Stop Download\n" VT_END);

				Sts->DownloadDTU.Ctrl = C_DL_DTU_CMD_STOP_DOWNLOAD;
			}

			// Start RCU Upgrade
			WRCS_C_DL_RCU_Update();
		}
	}

	if ((WRCS_C_DL_WDT_Is_Timed_Out(g_C_DL_WDT) == TRUE) ||
			(WRCS_C_DL_WDT_Is_Timed_Out(g_C_DL_WDT_ERR) == TRUE))
	{
		WRCS_C_DL_Set_Download_State(C_DL_STATE_INIT);

		// ensure DTU command and RO Upgrade Progress
		g_IRoSts->DownloadDTU.Ctrl = C_DL_DTU_CMD_INIT;
		g_IRoSts->DownloadProgressRO = 0;
	}

	if (WRCS_C_DL_WDT_Is_Timed_Out(g_C_DL_WDT_DTU) == TRUE)
	{
		g_IRoSts->DownloadDTU.Ctrl = C_DL_DTU_CMD_STOP_DOWNLOAD;

		// Start RCU Upgrade
		WRCS_C_DL_RCU_Update();
	}
#endif /* NEVER */
	
#endif /* NEVER */
}

void InteralDownloadFunc(INT8U *Step)
{
	//AMP, PSU Download
#if 1
	INT8U i = 0;
	INT8U CompleteFlag = TRUE;
	INT8U MdlRspsChk = FALSE;
	
	switch(*Step)
	{
#ifdef NEVER
		case INT_FW_UPDATE_TIME_CHECK:
			if (C_DL_Get_FwUpdateTime() == TRUE)
			{
				*Step = INT_AMP_DL_START;

				if ((g_IRoSts->DownloadStateRO == C_DL_STATE_7) ||
						(g_IRoSts->DownloadStateRO == C_DL_STATE_9))
				{
					WRCS_C_DL_Set_Download_State(C_DL_STATE_10);
				}
				else if ((g_IRoSts->DownloadStateRO == C_DL_STATE_17) ||
						(g_IRoSts->DownloadStateRO == C_DL_STATE_19))
				{
					WRCS_C_DL_Set_Download_State(C_DL_STATE_20);
				}
			}
			if (DebugCheckFunc(DEBUG_3TH_COMPRESS_DOWNLOAD, DEBUG_2ND_TX_ENABLE))
				fw_dbgf(D_INFO, VT_GREEN "C_DL_Get_FwUpdateTime / Next Step[%d]\n" VT_END, *Step);
		break;
#endif /* NEVER */
	
		case INT_AMP_DL_START:
			for ( i = 0; i < C_DL_TOTAL_MDL_INX_MAX; i++)	//for ( i = 0; i < PAU_MAX; i++)
			{
				if ( i == C_DL_MDL_PSU_INX)
					MdlRspsChk = g_SysSts->PsuSts.FirstReciveFlag;
				else if (i == C_DL_MDL_DTU_SISO)
					MdlRspsChk = g_SysSts->OduSts.Odu_FirstRecive[DTU_SISO];
				else if (i == C_DL_MDL_DTU_MIMO)
					MdlRspsChk = g_SysSts->OduSts.Odu_FirstRecive[DTU_MIMO];
				else
					MdlRspsChk = g_SysSts->AmpSts.Pau1stRecv[i];
				
				if (MdlRspsChk == TRUE)	//g_SysSts->AmpSts.Pau1stRecv[i] == TRUE) 
				{
					if (i < C_DL_MDL_DTU_SISO)
					{
						Self_DL_AMPDownLoadStart(i);
					}
					else
						Self_DL_DTUDownLoadStart(i - C_DL_MDL_DTU_SISO);

					g_SysSts->DLSts.RCUZIP_Download[i] = TRUE;		//Download Rsps Check
				}
				else
				{
					g_Self_DL_Sts[i].SelfStep = SELF_DL_INIT;//		INT_AMP_DL_WAITING;//ELF_DL_INIT;	// No Download

					g_SysSts->DLSts.RCUZIP_Download[i] = FALSE;		//Clear

					// Update DownloadDownloadDownload Results
					switch (i)
					{
					//Siso
					case PAU_WLTE21_S_INX:
//2016-11-16						g_IRoSts->C_DL_ResultSts.RoAmpWLte21.Siso = C_DL_RESULT_INIT;
						if (DebugCheckFunc(DEBUG_3TH_COMPRESS_DOWNLOAD, DEBUG_2ND_TX_ENABLE))
							fw_dbgf(D_INFO, VT_RED "[Set Result] PAU_WLTE21_S Init\n" VT_END);
						break;
					case PAU_2G_LTE08_S_INX:
//2016-11-16						g_IRoSts->C_DL_ResultSts.RoAmpLte08.Siso = C_DL_RESULT_INIT;
						if (DebugCheckFunc(DEBUG_3TH_COMPRESS_DOWNLOAD, DEBUG_2ND_TX_ENABLE))
							fw_dbgf(D_INFO, VT_RED "[Set Result] PAU_2G_LTE08_S Init\n" VT_END);
						break;
					case PAU_LTE18_S_INX:
//2016-11-16						g_IRoSts->C_DL_ResultSts.RoAmpLte18.Siso = C_DL_RESULT_INIT;
						if (DebugCheckFunc(DEBUG_3TH_COMPRESS_DOWNLOAD, DEBUG_2ND_TX_ENABLE))
							fw_dbgf(D_INFO, VT_RED "[Set Result] PAU_LTE18_S Init\n" VT_END);
						break;						
					case PAU_LTE26_S_INX:
//2016-11-16						g_IRoSts->C_DL_ResultSts.RoAmpLte26.Siso = C_DL_RESULT_INIT;
						if (DebugCheckFunc(DEBUG_3TH_COMPRESS_DOWNLOAD, DEBUG_2ND_TX_ENABLE))
							fw_dbgf(D_INFO, VT_RED "[Set Result] PAU_LTE26_S Init\n" VT_END);
						break;
					//Mimo	
					case PAU_WLTE21_M_INX:
//2016-11-16						g_IRoSts->C_DL_ResultSts.RoAmpWLte21.Mimo = C_DL_RESULT_INIT;
						if (DebugCheckFunc(DEBUG_3TH_COMPRESS_DOWNLOAD, DEBUG_2ND_TX_ENABLE))
							fw_dbgf(D_INFO, VT_RED "[Set Result] PAU_WLTE21_M Init\n" VT_END);
						break;
					case PAU_LTE08_M_INX:
//2016-11-16						g_IRoSts->C_DL_ResultSts.RoAmpLte08.Mimo = C_DL_RESULT_INIT;
						if (DebugCheckFunc(DEBUG_3TH_COMPRESS_DOWNLOAD, DEBUG_2ND_TX_ENABLE))
							fw_dbgf(D_INFO, VT_RED "[Set Result] PAU_LTE08_M Init\n" VT_END);
						break;
					case PAU_LTE18_M_INX:
//2016-11-16						g_IRoSts->C_DL_ResultSts.RoAmpLte18.Mimo = C_DL_RESULT_INIT;
						if (DebugCheckFunc(DEBUG_3TH_COMPRESS_DOWNLOAD, DEBUG_2ND_TX_ENABLE))
							fw_dbgf(D_INFO, VT_RED "[Set Result] PAU_LTE18_M Init\n" VT_END);
						break;	
					case PAU_LTE26_M_INX:
//2016-11-16						g_IRoSts->C_DL_ResultSts.RoAmpLte26.Mimo = C_DL_RESULT_INIT;
						if (DebugCheckFunc(DEBUG_3TH_COMPRESS_DOWNLOAD, DEBUG_2ND_TX_ENABLE))
							fw_dbgf(D_INFO, VT_RED "[Set Result] PAU_LTE26_M Init\n" VT_END);
						break;
					//PSU
					case C_DL_MDL_PSU_INX:
//2016-11-16						g_IRoSts->C_DL_ResultSts.RoPsu.Application = C_DL_RESULT_INIT;
						if (DebugCheckFunc(DEBUG_3TH_COMPRESS_DOWNLOAD, DEBUG_2ND_TX_ENABLE))
							fw_dbgf(D_INFO, VT_RED "[Set Result] C_DL_MDL_PSU_INX Init\n" VT_END);
						break;					
					}
				}
			}

			*Step = INT_AMP_DL_WAITING;
			if (DebugCheckFunc(DEBUG_3TH_COMPRESS_DOWNLOAD, DEBUG_2ND_TX_ENABLE))
				fw_dbgf(D_INFO, VT_GREEN "INT_AMP_DL_START / Next Step[%d]\n" VT_END, *Step);
		break;

		case INT_AMP_DL_WAITING:
			for ( i = 0; i < C_DL_TOTAL_MDL_INX_MAX; i++)	// ( i = 0; i < PAU_MAX; i++)
			{
				//if (AmpUseFlagReturnFunc(i) == SET)
				{
					if (g_Self_DL_Sts[i].SelfStep < SELF_DL_COMPLETE)
					{
						CompleteFlag = FALSE;
					}
					else if (g_Self_DL_Sts[i].SelfStep == SELF_DL_COMPLETE)
					{
						// Update DownloadDownloadDownload Results
						switch (i)
						{
						//Siso
						case PAU_WLTE21_S_INX:
//2016-11-16							g_IRoSts->C_DL_ResultSts.RoAmpWLte21.Siso = C_DL_RESULT_COMPLETE;
							if (DebugCheckFunc(DEBUG_3TH_COMPRESS_DOWNLOAD, DEBUG_2ND_TX_ENABLE))
								fw_dbgf(D_INFO, VT_RED "[Set Result] PAU_WLTE21_S Complete\n" VT_END);
							break;
						case PAU_2G_LTE08_S_INX:
//2016-11-16							g_IRoSts->C_DL_ResultSts.RoAmpLte08.Siso = C_DL_RESULT_COMPLETE;
							if (DebugCheckFunc(DEBUG_3TH_COMPRESS_DOWNLOAD, DEBUG_2ND_TX_ENABLE))
								fw_dbgf(D_INFO, VT_RED "[Set Result] PAU_2G_LTE08_S Complete\n" VT_END);
							break;
						case PAU_LTE18_S_INX:
//2016-11-16							g_IRoSts->C_DL_ResultSts.RoAmpLte18.Siso = C_DL_RESULT_COMPLETE;
							if (DebugCheckFunc(DEBUG_3TH_COMPRESS_DOWNLOAD, DEBUG_2ND_TX_ENABLE))
								fw_dbgf(D_INFO, VT_RED "[Set Result] PAU_LTE18_S Complete\n" VT_END);
							break;	
						case PAU_LTE26_S_INX:
//2016-11-16							g_IRoSts->C_DL_ResultSts.RoAmpLte26.Siso = C_DL_RESULT_COMPLETE;
							if (DebugCheckFunc(DEBUG_3TH_COMPRESS_DOWNLOAD, DEBUG_2ND_TX_ENABLE))
								fw_dbgf(D_INFO, VT_RED "[Set Result] PAU_LTE26_S Complete\n" VT_END);
							break;
						//Mimo	
						case PAU_WLTE21_M_INX:
//2016-11-16							g_IRoSts->C_DL_ResultSts.RoAmpWLte21.Mimo = C_DL_RESULT_COMPLETE;
							if (DebugCheckFunc(DEBUG_3TH_COMPRESS_DOWNLOAD, DEBUG_2ND_TX_ENABLE))
								fw_dbgf(D_INFO, VT_RED "[Set Result] PAU_WLTE21_M Complete\n" VT_END);
							break;
						case PAU_LTE08_M_INX:
//2016-11-16							g_IRoSts->C_DL_ResultSts.RoAmpLte08.Mimo = C_DL_RESULT_COMPLETE;
							if (DebugCheckFunc(DEBUG_3TH_COMPRESS_DOWNLOAD, DEBUG_2ND_TX_ENABLE))
								fw_dbgf(D_INFO, VT_RED "[Set Result] PAU_LTE08_M Complete\n" VT_END);
							break;								
						case PAU_LTE18_M_INX:
//2016-11-16							g_IRoSts->C_DL_ResultSts.RoAmpLte18.Mimo = C_DL_RESULT_COMPLETE;
							if (DebugCheckFunc(DEBUG_3TH_COMPRESS_DOWNLOAD, DEBUG_2ND_TX_ENABLE))
								fw_dbgf(D_INFO, VT_RED "[Set Result] PAU_LTE18_M Complete\n" VT_END);
							break;	
						case PAU_LTE26_M_INX:
//2016-11-16							g_IRoSts->C_DL_ResultSts.RoAmpLte26.Mimo = C_DL_RESULT_COMPLETE;
							if (DebugCheckFunc(DEBUG_3TH_COMPRESS_DOWNLOAD, DEBUG_2ND_TX_ENABLE))
								fw_dbgf(D_INFO, VT_RED "[Set Result] PAU_LTE26_M Complete\n" VT_END);
							break;
						//PSU
						case C_DL_MDL_PSU_INX:
//2016-11-16							g_IRoSts->C_DL_ResultSts.RoPsu.Application = C_DL_RESULT_COMPLETE;
							if (DebugCheckFunc(DEBUG_3TH_COMPRESS_DOWNLOAD, DEBUG_2ND_TX_ENABLE))
								fw_dbgf(D_INFO, VT_RED "[Set Result] C_DL_MDL_PSU_INX Complete\n" VT_END);
							break;								
						}
					}
				}
				if (DebugCheckFunc(DEBUG_3TH_COMPRESS_DOWNLOAD, DEBUG_2ND_TX_ENABLE))
					fw_dbgf(D_INFO, VT_RED "[%d] INT_AMP_DL_WAITING / SelfStep[%d], CompleteFlag[%d]\n" VT_END, i, g_Self_DL_Sts[i].SelfStep, CompleteFlag);
			}

			if (CompleteFlag == TRUE)
			{
				TimerRegist(TimerAmpSelfDownload_Wait, (Time1Sec * 20L));
				//*Step = INT_AMP_DL_20SEC_WAITING;//INT_AMP_DL_END;

				*Step = INT_AMP_DL_END;
				if (DebugCheckFunc(DEBUG_3TH_COMPRESS_DOWNLOAD, DEBUG_2ND_TX_ENABLE))
					fw_dbgf(D_INFO, VT_MAGENTA "Timer Set\n" VT_END);
			}
			
			if (DebugCheckFunc(DEBUG_3TH_COMPRESS_DOWNLOAD, DEBUG_2ND_TX_ENABLE))
				fw_dbgf(D_INFO, VT_GREEN "INT_AMP_DL_WAITING / Next Step[%d]\n" VT_END, *Step);
		break;

		case INT_AMP_DL_20SEC_WAITING:
			if (TimeOverCheck(TimerAmpSelfDownload_Wait))
			{
				TimerCancel(TimerAmpSelfDownload_Wait);
				*Step = INT_AMP_DL_END;
			}

			if (DebugCheckFunc(DEBUG_3TH_COMPRESS_DOWNLOAD, DEBUG_2ND_TX_ENABLE))
				fw_dbgf(D_INFO, VT_GREEN "INT_AMP_DL_20SEC_WAITING / Next Step[%d]\n" VT_END, *Step);
		break;

		case INT_AMP_DL_END:
			*Step = INT_DL_WAIT;
			if (DebugCheckFunc(DEBUG_3TH_COMPRESS_DOWNLOAD, DEBUG_2ND_TX_ENABLE))
				fw_dbgf(D_INFO, VT_GREEN "INT_AMP_DL_END / Next Step[%d]\n" VT_END, *Step);
			amp_update_finised = TRUE;
			//lew g_SysSts->DLSts.RCUZIP_Download = TRUE;		// fixme!!! (jhkim)

			for (i = 0; i < C_DL_TOTAL_MDL_INX_MAX; i++)
				g_SysSts->DLSts.RCUZIP_Download[i] = FALSE;
			
		break;
		
		default:

		break;


	}
#endif /* NEVER */

}

