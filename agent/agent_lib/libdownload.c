#include "common_header.h"
#include "agent_define.h"
#include "agent_common_header.h"
#include "agent.h"

/*////////////////////////////////////////////////////////////////////////////*/
/*////////////////////////////////////////////////////////////////////////////*/
/*////////////////////////////////////////////////////////////////////////////*/
/* -------------------------------------------------------------------------- */
/* Definition                                                                 */
#define LOCAL_AGENT_NAME  "LIBDownload"
#define D_ITEM            D_LIB_DOWNLOAD

/* -------------------------------------------------------------------------- */
// Local Function Define
static int Local_Start( ST_QUEUE **);
static int Local_Stop( void );

/* -------------------------------------------------------------------------- */
// External Function Define
int LIBDownload_Setup( ST_QUEUE ** ppQueue)
{
	return Local_Start( ppQueue );
}

int LIBDownload_Release( void )
{
	return Local_Stop( );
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
////////////////////////////////////////////////////////////////////////////////
////////////////////////////////////////////////////////////////////////////////
////////////////////////////////////////////////////////////////////////////////

////////////////////////////////////////////////////////////////////////////////
// Local variables
//#define WRCS_ProtocolCheck_DEBUG_USE
// Queue
static ST_QUEUE * s_pQueue = NULL;

/* -------------------------------------------------------------------------- */
// Internal Functions
/* -------------------------------------------------------------------------- */
static int Release( void )
{
	int nReturn = ERR_FAIL;

	nReturn = ERR_SUCCESS;

	return nReturn;
}

static int Init( ST_QUEUE ** ppQueue )
{
	int nReturn = ERR_FAIL;	
	
	// 1. Queue : Mandatory
	{
		if ( NULL == ppQueue || NULL == *ppQueue )
			goto __error_1;
		s_pQueue = *ppQueue;
	}
	
	nReturn = ERR_SUCCESS;

__finally:
	return nReturn;

__error_1:
    fw_dbgf( D_ERR, LOCAL_AGENT_NAME ": " "Queue is NULL. \n" );
    Release();
    goto __finally;
}

/* -------------------------------------------------------------------------- */
/* External Functions                                                         */
/* -------------------------------------------------------------------------- */
int Local_Start( ST_QUEUE ** ppQueue )
{
    int nReturn = ERR_FAIL;

    // Init
    if ( ERR_FAIL == Init( ppQueue ) )
        goto __error_1;

    nReturn = ERR_SUCCESS;

__finally:
    return nReturn;

__error_1:
    fw_dbgf( D_ERR, LOCAL_AGENT_NAME ": " "Init Error. \n" );
    goto __finally;
}

int Local_Stop( void )
{
    int nReturn = ERR_FAIL;
    
    if ( ERR_FAIL == ( nReturn = Release() ) )
        goto __error_1;

    nReturn = ERR_SUCCESS;

__finally:
    return nReturn;

__error_1:
    fw_dbgf( D_ERR, LOCAL_AGENT_NAME ": " "Failed to call the Release()\n" );
    goto __finally;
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
#define RCU_PREFIX_TAG_SIZE		10		// without null character
#define RCU_SUFFIX_TAG_SIZE		15		// without null character

enum {
	GET_NAME_TYPE_MFR,
	GET_NAME_TYPE_AMP_MFR,
	GET_NAME_TYPE_OTHERS,
};

/* -------------------------------------------------------------------------- */
/* Local Variables Definition                                                 */


INT16U FrameCnt = 0xFFFF;
INT16U TotFrame = 0xFFFF;
static INT16U Swcrc16 = 0;
static INT32S DataCount = 0xFFFFFFFF;
static INT32S TagNackFlag = FALSE;
static INT32S Write_Check = FALSE;

FILE_TYPE FileTpye = FILE_UPDATE_TYPE_MAX;//2015-10-19	FILE_ZIP;
INT8U DownloadBuff[MAX_DL_PACKET_SIZE];

static char  DownloadFirstTagText_UBoot_App_Zip[] 	=	"IRO-AR-ZIP";				// U-BOOT,APP ZIP		
static char  DownloadFirstTagText_Bootstrap[] 	    =	"IRO-AR-BST";				// BOOTSTRAP				
static char  DownloadFirstTagText_UBoot[] 	        =	"IRO-AR-UBT";				// U-BOOT				
static char  DownloadFirstTagText_App[] 	        =	"IRO-AR-APP";				// Application FW
static char  DownloadFirstTagText_Root[] 	        =	"IRO-AR-RFS";				// ROOTFS
static char  DownloadFirstTagText_Kernel[] 	        =	"IRO-AR-KER";				// KERNEL

static ST_C_DL_INFO g_C_DLSts;
static ST_C_DL_FRAME_CHECKER g_C_DLChecker;

/* -------------------------------------------------------------------------- */
/* Local Functions Pre-Definition                                             */
int getMfrName (int get_name_type, char *text);



/* -------------------------------------------------------------------------- */
/* Local Functions Definition                                                 */
#define DONWLOAD_DEBUG_USE


/* -------------------------------------------------------------------------- */
/* External Functions Definition                                              */
#if 1
//////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////
//WRCS Download
//////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////
INT8U WRCS_DownloadFunc ( ST_ProtocolPtr * nPtr, ST_Node_Packet * node_packet )
{
	int UpLoadDataToFileRet = 0;
	
	ST_WRCSFrame *Recv  = &nPtr->WRCSRecv;
	ST_BodyFrame *rBody = &Recv->BodyFrame[0];//Recv->cBody];

	INT8U tmpData[10] = {0,};
	INT8U tmpLen = 0;
	INT8U id0 = rBody->SubID[0];
	INT8U id1 = rBody->SubID[1];
	INT8U id2 = rBody->SubID[2];

	static int confirm = 0;	

	switch(rBody->Command)
	{
		case DownloadCMD:
		{
			FwUpdateModeSetFunc(SET);	//2015-10-04	RCU, SET : Reset
			
			tmpData[tmpLen++] = ACK;
			tmpData[tmpLen++] = rBody->SubData[0];	// version
			tmpData[tmpLen++] = rBody->SubData[1];	// 1st frame high
			tmpData[tmpLen++] = rBody->SubData[2];	// 2nd fram low
			TotFrame = ((rBody->SubData[1] << 8) | rBody->SubData[2]);
			confirm = 0;


			g_IRoSts->MhsRoRcuDlState[0] = DL_STATE_DL_ING;
			g_IRoSts->MhsRoRcuDlState[1] = 0;					//100%

			Write_Check = FALSE;	//2015-10-15
			
		}
		break;

		case DownloadCMD_UpdateTime:
			FwUpdateModeSetFunc(rBody->SubData[3]);	//2015-10-04	 RCU
			
			//tmpData[tmpLen++] = ACK;

			if (g_IRoSts->MhsRoRcuDlState[0] == DL_STATE_RESET_WAIT)
			{
				tmpData[tmpLen++] = NACK;
			}
			else
			{
				g_IRoSts->MhsRoRcuDlState[0] = DL_STATE_DL_ING;
				g_IRoSts->MhsRoRcuDlState[1] = 0;					//100%
				tmpData[tmpLen++] = ACK;
			}						
			tmpData[tmpLen++] = rBody->SubData[0];	// version
			tmpData[tmpLen++] = rBody->SubData[1];	// 1st frame high
			tmpData[tmpLen++] = rBody->SubData[2];	// 2nd fram low
			tmpData[tmpLen++] = rBody->SubData[3];	// ���� ���
			TotFrame = ((rBody->SubData[1] << 8) | rBody->SubData[2]);

			Write_Check = FALSE;	//2015-10-15
		break;
		
		case DownloadCMDConfirm:
		{
			tmpData[tmpLen++] = ACK;

			g_IRoSts->MhsRoRcuDlState[0] = DL_STATE_DL_ING;
			g_IRoSts->MhsRoRcuDlState[1] = 0;					//100%
		}
		break;
		
		case DownLoadData:
		{
			if(WRCS_ReceiveData(nPtr))
			{
				tmpData[tmpLen++] = ACK;
				g_IRoSts->MhsRoRcuDlState[0] = DL_STATE_DL_ING;
				g_IRoSts->MhsRoRcuDlState[1] = (FrameCnt * 100) / TotFrame;					//Download ������ 
			}
			else
			{
				tmpData[tmpLen++] = NACK;
			}
			tmpData[tmpLen++] = (INT8U)((FrameCnt >> 8) & 0xff);
			tmpData[tmpLen++] = (INT8U)((FrameCnt     ) & 0xff);

			
//			g_IRoSts->MhsRoRcuDlState[0] = DL_STATE_DL_ING;
//			g_IRoSts->MhsRoRcuDlState[1] = (FrameCnt * 100) / TotFrame;					//Download ������ 

		}
		break;
		
		case DownLoadDataConfirm:
		{
			INT16U tmpCRC;
			INT16U TotalCRC = 0x0000;

			tmpCRC = (INT16U)((rBody->SubData[2] << 8) | rBody->SubData[3]);

#ifdef DONWLOAD_DEBUG_USE
			//printf("########## BKN -- Write_Check %d \n\n\n\n", Write_Check );
			fw_dbgf( D_DN_CK, "tmpCRC   [0x%x]\n", tmpCRC);
			fw_dbgf( D_DN_CK, "Swcrc16  [0x%x]\n", Swcrc16);
			fw_dbgf( D_DN_CK, "TotFrame [%d]\n"  , TotFrame);
			fw_dbgf( D_DN_CK, "FrameCnt [%d]\n"  , FrameCnt);
			fw_dbgf( D_DN_CK, "DataCount[%d]\n"  , DataCount);
#endif


			if((Swcrc16 == tmpCRC) && (TotFrame == FrameCnt + 1) && (TagNackFlag == FALSE))
			{
				TotalCRC = Crc16Calc(DownloadBuff, DataCount, 0x0000);

#if	1//def DONWLOAD_DEBUG_USE
				fw_dbgf( D_DN_CK, "TotalCRC   [0x%x]\n", TotalCRC);
#endif

				//fw_dbgf( D_DN_CK, VT_RED "1 DownLoadDataConfirm Check\n" VT_END);

			    if ((TotalCRC == Swcrc16) && (TotalCRC == tmpCRC) && (!Write_Check))
				{
					//if ((confirm == 0) && UpLoadDataToFile(DownloadBuff, DataCount) == FWRITE_SUCCESS)
					//10 = SECTOR-HUB;
					//11 = TLSEC00.SHB;
					//if ((confirm == 0) && UpLoadDataToFile((INT8U *)&DownloadBuff[10], (DataCount - (10+11))) == FWRITE_SUCCESS)
					//if ((confirm == 0) && UpLoadDataToFile((INT8U *)&DownloadBuff[10], (DataCount - 10), FileTpye) == FWRITE_SUCCESS)
					//fw_dbgf( D_DN_CK, VT_RED "2 DownLoadDataConfirm Check\n" VT_END);

					if (FileTpye == FILE_RCU_ZIP)
					{
//						UpLoadDataToFileRet	= UpLoadDataToFile((INT8U *)&DownloadBuff[0], DataCount, FileTpye);
						UpLoadDataToFileRet	= FWRITE_SUCCESS;
						g_SysSts->DLSts.InternalDownLoadStep_AmpSiso = INT_DL_WAIT;
						g_SysSts->DLSts.InternalDownLoadStep_AmpMimo = INT_DL_WAIT;
						g_SysSts->DLSts.InternalDownLoadStep_PSU = INT_DL_WAIT;
						g_SysSts->DLSts.InternalDownLoadStep_DtuSiso = INT_DL_WAIT;
						g_SysSts->DLSts.InternalDownLoadStep_DtuMimo = INT_DL_WAIT;
						fw_dbgfl( D_DN_CK, VT_YELLOW "End Tag Check : ZIP\n" VT_END);
					}
					else if (((DownloadBuff[DataCount-11] == 'T') || (DownloadBuff[DataCount-11] == 'S')) &&
						((DownloadBuff[DataCount-10] == 'L') || (DownloadBuff[DataCount-10] == 'T'))  &&
						(DownloadBuff[DataCount- 9] == 'I') &&
						(DownloadBuff[DataCount- 8] == 'D') &&
						(DownloadBuff[DataCount- 7] == 'R') &&
						(DownloadBuff[DataCount- 4] == '.') )//&&
//2015-07-14						(DownloadBuff[DataCount- 3] == 'R') &&
//2015-07-14						(DownloadBuff[DataCount- 2] == 'S') &&
//2015-07-14						(DownloadBuff[DataCount- 1] == 'M') )
					{
						UpLoadDataToFileRet	= UpLoadDataToFile((INT8U *)&DownloadBuff[10], (DataCount - (10+11)), FileTpye);
						fw_dbgf( D_DN_CK, VT_YELLOW "End Tag Check 11\n" VT_END);
					}
					//2020-06-25 20pncr
					else if (((DownloadBuff[DataCount-15] == 'T') || (DownloadBuff[DataCount-15] == 'S')) &&
							 ((DownloadBuff[DataCount-14] == 'L') || (DownloadBuff[DataCount-14] == 'T'))  &&
							  ((DownloadBuff[DataCount-13] == 'I') || (DownloadBuff[DataCount-13] == 'G')) &&
							  ((DownloadBuff[DataCount-12] == 'D') || (DownloadBuff[DataCount-12] == 'O') || (DownloadBuff[DataCount-12] == 'Q')) &&
							  ((DownloadBuff[DataCount-11] == 'R') || (DownloadBuff[DataCount-11] == 'T') || (DownloadBuff[DataCount-11] == 'M')) &&
							  (DownloadBuff[DataCount- 4] == '.') )//&&
//2015-07-14						(DownloadBuff[DataCount- 3] == 'R') &&
//2015-07-14						(DownloadBuff[DataCount- 2] == 'S') &&
//2015-07-14						(DownloadBuff[DataCount- 1] == 'M') )
					{
						UpLoadDataToFileRet	= UpLoadDataToFile((INT8U *)&DownloadBuff[10], (DataCount - (10+15)), FileTpye);
						fw_dbgf( D_DN_CK, VT_YELLOW "End Tag Check 15\n" VT_END);
					}					
					else
					{
						UpLoadDataToFileRet	= UpLoadDataToFile((INT8U *)&DownloadBuff[10], (DataCount - 10), FileTpye);
						fw_dbgf( D_DN_CK, VT_YELLOW "End Tag No Check\n" VT_END);
					}
					

					if ((confirm == 0) && (UpLoadDataToFileRet == FWRITE_SUCCESS))
					//if ((confirm == 0) && UpLoadDataToFile((INT8U *)&DownloadBuff[10], (DataCount - (10+11)), FileTpye) == FWRITE_SUCCESS)
					{
						tmpData[tmpLen++] = ACK;
						Write_Check = TRUE;
#ifdef DONWLOAD_DEBUG_USE
						fw_dbgf( D_DN_CK, "ACK\n"  );
#endif								
					}
					else
					{
						tmpData[tmpLen++] = NACK;
#ifdef DONWLOAD_DEBUG_USE
						fw_dbgf( D_DN_CK, "NACK File Write Fail\n"  );
#endif								
					}					
				}
				else
				{
					//fw_dbgf( D_DN_CK, VT_RED "3 DownLoadDataConfirm Check\n" VT_END);
				
					if(Write_Check)
					{
						tmpData[tmpLen++] = ACK;

					}
					else
						tmpData[tmpLen++] = NACK;
#ifdef DONWLOAD_DEBUG_USE
					fw_dbgf( D_DN_CK, "NACK Ram CRC Fail\n"  );
#endif						
				}
			}	
			else
			{
				//fw_dbgf( D_DN_CK, VT_RED "4 DownLoadDataConfirm Check\n" VT_END);

				tmpData[tmpLen++] = NACK;
		
#ifdef DONWLOAD_DEBUG_USE
				fw_dbgf( D_DN_CK, "NACK \n"  );
#endif						
			
			}
		
			tmpData[tmpLen++] = (INT8U)(TotFrame >> 8);
			tmpData[tmpLen++] = (INT8U)(TotFrame     );
			tmpData[tmpLen++] = (INT8U)(Swcrc16 >> 8 );
			tmpData[tmpLen++] = (INT8U)(Swcrc16      );
		}

		break;
	}
	RcodeSetFunc(rBody->RCode.Data, 0, RESET, nPtr);		// Recv Rsps
	GenBodyFrame(id0, id1, id2, (INT8U *)tmpData, tmpLen, rBody->Command, nPtr, 0, node_packet->node.np_type);
	//nPtr->WRCSSend.debug_st = ON;
	WRCS_ProDataAckTx(nPtr);	
	//nPtr->WRCSSend.debug_st = OFF;

	g_SysSts->VfdSts.RcuDownloadFlag = TRUE;
	// Jump the boot.
	////////////////////////////////////////////////////////////////////////////
	// Download OpeSocketInforating
	///////////////////////////////
	// Down Load Ending
	switch(rBody->Command)
	{
		case DownLoadDataConfirm:
			if(tmpData[0] == ACK)
			{
					//ResetCaseBackup(FWDownReset);
				
#if 1					
// [A] flowsoul 20130829
// Sample Test Start

/* Caution !!
Mandatory Issud
        a. File Name     : KERNEL_FILE, RFS_FILE, APP_FILE -> framework_define.h 
        b. Download Path : DOWNLOAD_PATH                   -> framework_define.h
  */
				if ( FILE_RCU_ZIP == FileTpye )			//��� ���ÿ��� �ٷ� �ٿ�ε� 
				{
					UpLoadDataToFileRet	= UpLoadDataToFile((INT8U *)&DownloadBuff[0], DataCount, FileTpye);

					if (UpLoadDataToFileRet == FWRITE_SUCCESS)
					{
						while (is_empty_dir(NULL, DOWNLOAD_RCUZIP_UNZIP_PATH) != 1)
						{
							sys_rm(DOWNLOAD_RCUZIP_UNZIP_PATH, NULL, 1);
							sys_sleep(100);
						}

						ST_zip_Info Unzip_Info = { DOWNLOAD_RCUZIP_UNZIP_PATH,
												   DOWNLOAD_PATH      ,
												   RCU_FIRMWARE_FILE  ,
												   AGENT_COMPRESS_DOWNLOAD };		

						fw_dbgf( D_DN_CK, VT_RED "FILE_RCU_ZIP UNZIP\n" VT_END);
						command( COMMAND_UNZIP, &Unzip_Info );

						g_IRoSts->MhsRoRcuDlState[0] = DL_STATE_DL_WAIT;
						g_IRoSts->MhsRoRcuDlState[1] = 100;					//100%

					}
					else
					{
						fw_dbgf( D_DN_CK, VT_RED "UpLoadDataToFile Fail\n" VT_END);

						g_IRoSts->MhsRoRcuDlState[0] = DL_STATE_DL_FAIL;
						g_IRoSts->MhsRoRcuDlState[1] = 100;					//100%

					}
				}
				else
				{
					if (g_SysSts->FwUpdateMode == SET)		// �ٷ� Reset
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
#if 0
						else if ( FILE_RCU_ZIP == FileTpye )
						{
							UpLoadDataToFileRet	= UpLoadDataToFile((INT8U *)&DownloadBuff[0], DataCount, FileTpye);

							if (UpLoadDataToFileRet == FWRITE_SUCCESS)
							{
								while (is_empty_dir(NULL, DOWNLOAD_RCUZIP_UNZIP_PATH) != 1)
								{
									sys_rm(DOWNLOAD_RCUZIP_UNZIP_PATH, NULL, 1);
									sys_sleep(100);
								}

								ST_zip_Info Unzip_Info = { DOWNLOAD_RCUZIP_UNZIP_PATH,
														   DOWNLOAD_PATH      ,
														   RCU_FIRMWARE_FILE  ,
														   AGENT_COMPRESS_DOWNLOAD };		

								fw_dbgf( D_DN_CK, VT_RED "FILE_RCU_ZIP UNZIP\n" VT_END);
								command( COMMAND_UNZIP, &Unzip_Info );
							}
							else
							{
								fw_dbgf( D_DN_CK, VT_RED "UpLoadDataToFile Fail\n" VT_END);
							}
						}
#endif /* NEVER */
						else if ( FILE_ZIP == FileTpye )
						{
							ST_zip_Info Unzip_Info = { DOWNLOAD_UNZIP_PATH,
							                           DOWNLOAD_PATH      ,
							                           FIRMWARE_FILE      ,
	                                                   AGENT_COMPRESS_DOWNLOAD };		

							command( COMMAND_UNZIP, &Unzip_Info );
						}
						else if ( FILE_BOOTSTRAP == FileTpye )
						{
							CpuResetBuffSet(FWDownReset);

							snprintf(update_info.file_name[FILE_BOOTSTRAP    ], PATH_NAME_SIZE_MAX, "%s", BOOTSTRAP_FILE);
							        update_info.file_name[FILE_UBOOT        ][0] = '\0';
							        update_info.file_name[FILE_KERNEL       ][0] = '\0';
							        update_info.file_name[FILE_RFS          ][0] = '\0';
							        update_info.file_name[FILE_APP          ][0] = '\0';
							        update_info.file_name[FILE_UBOOT_APP_ZIP][0] = '\0';

							fw_dbgf( D_INFO, "[ Bootstrap ] Firmware Download & Reboot \n");	
							//sys_sleep(1000);

							update_info.is_reboot = 1;
							g_SysSts->AliveSendFlag = FALSE;
							g_SysSts->IOCheckFlag = FALSE;

		//lew 2015-04-22					WriteEEprom(Bp_UBootUpdateCheck, 0xA5);
							
							command( COMMAND_FIRMWARE_UPDATE, &update_info );
						}						
						else if ( FILE_UBOOT == FileTpye )
						{
							CpuResetBuffSet(FWDownReset);

							        update_info.file_name[FILE_BOOTSTRAP    ][0] = '\0';
							snprintf(update_info.file_name[FILE_UBOOT        ], PATH_NAME_SIZE_MAX, "%s", UBOOT_FILE);
							        update_info.file_name[FILE_KERNEL       ][0] = '\0';
							        update_info.file_name[FILE_RFS          ][0] = '\0';
							        update_info.file_name[FILE_APP          ][0] = '\0';
							        update_info.file_name[FILE_UBOOT_APP_ZIP][0] = '\0';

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

							        update_info.file_name[FILE_BOOTSTRAP    ][0] = '\0';
							        update_info.file_name[FILE_UBOOT        ][0] = '\0';			
							snprintf(update_info.file_name[FILE_KERNEL       ], PATH_NAME_SIZE_MAX, "%s", KERNEL_FILE);
							        update_info.file_name[FILE_RFS          ][0] = '\0';
							        update_info.file_name[FILE_APP          ][0] = '\0';
							        update_info.file_name[FILE_UBOOT_APP_ZIP][0] = '\0';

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

							        update_info.file_name[FILE_BOOTSTRAP    ][0] = '\0';
							        update_info.file_name[FILE_UBOOT        ][0] = '\0';	
		                            update_info.file_name[FILE_KERNEL       ][0] = '\0';	
							snprintf(update_info.file_name[FILE_RFS          ], PATH_NAME_SIZE_MAX, "%s", RFS_FILE);
		                            update_info.file_name[FILE_APP          ][0] = '\0';
							        update_info.file_name[FILE_UBOOT_APP_ZIP][0] = '\0';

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

							        update_info.file_name[FILE_BOOTSTRAP    ][0] = '\0';
							        update_info.file_name[FILE_UBOOT        ][0] = '\0';	
		                            update_info.file_name[FILE_KERNEL       ][0] = '\0';	
		                            update_info.file_name[FILE_RFS          ][0] = '\0';	
							snprintf(update_info.file_name[FILE_APP          ], PATH_NAME_SIZE_MAX, "%s", APP_FILE);
							        update_info.file_name[FILE_UBOOT_APP_ZIP][0] = '\0';

							fw_dbgf( D_INFO, "[ APP ] Firmware Download & Reboot \n");	
							//sys_sleep(1000);

							update_info.is_reboot = 1;

							
							g_SysSts->AliveSendFlag = FALSE;
							g_SysSts->IOCheckFlag = FALSE;
							command( COMMAND_FIRMWARE_UPDATE, &update_info );
						}

						g_IRoSts->MhsRoRcuDlState[0] = DL_STATE_DL_WAIT;
						g_IRoSts->MhsRoRcuDlState[1] = 100;					//100%
		
					}
					else	//�ٿ�ε� Reset ��� 
					{
						g_IRoSts->MhsRoRcuDlState[0] = DL_STATE_DL_WAIT;
						g_IRoSts->MhsRoRcuDlState[1] = 100;					//100%
					}
				}
#endif
				WRCS_DownLoadGiveupTimerRst();	
			}
		break;
	}
  
	return TRUE;

}


BOOL WRCS_ReceiveData( ST_ProtocolPtr * nPtr )
{
 	ST_WRCSFrame *Recv = &nPtr->WRCSRecv;
	ST_BodyFrame *BodyFrame = &Recv->BodyFrame[0];//Recv->cBody];
		
	INT16U	tmpFrameCnt = 0;
	INT32U	tmpLength = 0;
	INT32S	err = 0;
	INT32U	zip_tag = 0;

	// get the download Frame number


	tmpFrameCnt = BodyFrame->SubData[0];
	tmpFrameCnt = (tmpFrameCnt << 8) | BodyFrame->SubData[1];		// Frame Number

	if ( tmpFrameCnt == 0 )
	{
		// counter initialize when tmpFramecnt == 0.
		DataCount = 0;
		Swcrc16 = 0;
		TagNackFlag = FALSE;	

		FileTpye = FILE_APP;
		fw_dbgf( D_DN_CK, VT_RED "FileTpye[%d]\n" VT_END, FileTpye);
	}
	else
	{	// frame Number Check old != current
		if((tmpFrameCnt != (FrameCnt + 1))) return FALSE;
		else
		{
			if(tmpFrameCnt == FrameCnt) return TRUE;
		}
	}

	// Download Data Length : length - 2(frame number 2byte)
	tmpLength = BodyFrame->SubLength - 2;

	if (tmpFrameCnt == 0)	// Tag Check 10Byte, SECTOR-HUB
	{
		zip_tag = DWORD(WORD(BodyFrame->SubData[5], BodyFrame->SubData[4]), WORD(BodyFrame->SubData[3], BodyFrame->SubData[2]));
		//lew 2015-04-22
		if(	(zip_tag != 0x04034b50) &&
			(memcmp((char *)&BodyFrame->SubData[2], (char *)DownloadFirstTagText_UBoot_App_Zip, strlen(DownloadFirstTagText_UBoot_App_Zip)) != 0) &&
			(memcmp((char *)&BodyFrame->SubData[2], (char *)DownloadFirstTagText_Bootstrap, 	strlen(DownloadFirstTagText_Bootstrap)) != 0) &&
			(memcmp((char *)&BodyFrame->SubData[2], (char *)DownloadFirstTagText_UBoot, 	    strlen(DownloadFirstTagText_UBoot)) != 0) &&
			(memcmp((char *)&BodyFrame->SubData[2], (char *)DownloadFirstTagText_App, 		    strlen(DownloadFirstTagText_App)) != 0) &&
			(memcmp((char *)&BodyFrame->SubData[2], (char *)DownloadFirstTagText_Root, 		    strlen(DownloadFirstTagText_Root)) != 0) &&
			(memcmp((char *)&BodyFrame->SubData[2], (char *)DownloadFirstTagText_Kernel, 	    strlen(DownloadFirstTagText_Kernel)) != 0))
		{
			TagNackFlag = TRUE;
			return FALSE;	
		}
		//err = DataCount = UpLoadExtSRAM((INT8U *)&BodyFrame->SubData[12], (tmpLength- strlen(DownloadFirstTagText_App)), DataCount);

		//lew 2015-04-22
		if(zip_tag == 0x04034b50)
		{
			fw_dbgfl(D_INFO, VT_CYAN "ZIP FILE\n" VT_END);
			FileTpye = FILE_RCU_ZIP;
		}
		else if(memcmp((char *)&BodyFrame->SubData[2], (char *)DownloadFirstTagText_UBoot_App_Zip, strlen(DownloadFirstTagText_UBoot_App_Zip)) == 0) FileTpye = FILE_UBOOT_APP_ZIP;
		else if(memcmp((char *)&BodyFrame->SubData[2], (char *)DownloadFirstTagText_Bootstrap, 	   strlen(DownloadFirstTagText_Bootstrap)) == 0) 	 FileTpye = FILE_BOOTSTRAP;
		else if(memcmp((char *)&BodyFrame->SubData[2], (char *)DownloadFirstTagText_UBoot, 		   strlen(DownloadFirstTagText_UBoot)) == 0) 	     FileTpye = FILE_UBOOT;
		else if(memcmp((char *)&BodyFrame->SubData[2], (char *)DownloadFirstTagText_Root, 		   strlen(DownloadFirstTagText_Root)) == 0) 	     FileTpye = FILE_RFS;
		else if(memcmp((char *)&BodyFrame->SubData[2], (char *)DownloadFirstTagText_Kernel, 	   strlen(DownloadFirstTagText_Kernel)) == 0)        FileTpye = FILE_KERNEL;
		else 																																         FileTpye = FILE_APP;

		
		err = DataCount = UpLoadExtSRAM((INT8U *)&BodyFrame->SubData[2], tmpLength, DataCount);
	}
	else
	{
		err = DataCount = UpLoadExtSRAM((INT8U *)&BodyFrame->SubData[2], tmpLength, DataCount);
	}

	Swcrc16 = Crc16Calc((INT8U*)&BodyFrame->SubData[2], tmpLength, Swcrc16);
	
	FrameCnt = tmpFrameCnt;


//	fw_dbgf( D_DN_CK, "FileTpye[0x%x], TagNackFlag[%d], err[%d]\n", FileTpye, TagNackFlag, err);

	if(TagNackFlag)  return FALSE;
	if(err == -1)    return FALSE;

	return TRUE;
}


signed long int UpLoadExtSRAM(unsigned char *ptr, unsigned short int len, unsigned long int pcnt)
{
//#ifdef DONWLOAD_DEBUG_USE
//	fw_dbgf( D_DN_CK, "pcnt[%d], len[%d]\n",__FUNCTION__,  pcnt, len);
//#endif

	if ((pcnt + len) >= MAX_DL_PACKET_SIZE) return -1;
	memcpy((INT8U *)&DownloadBuff[pcnt], ptr, len);
	
	return (pcnt + len);
}

int UpLoadDataToFile(unsigned char *ptr, unsigned long len, FILE_TYPE FileType)
{
	FILE * pFile = NULL;

	char szPath[255] = {0,};

#if 1
// [A] flowsoul 20130827

//    snprintf( szPath, sizeof(szPath), "%s/%s", DOWNLOAD_PATH, KERNEL_FILE" );
//    snprintf( szPath, sizeof(szPath), "%s/%s", DOWNLOAD_PATH, RFS_FILE );
//    snprintf( szPath, sizeof(szPath), "%s/%s", DOWNLOAD_PATH, APP_FILE );
#endif

//	snprintf( szPath, sizeof(szPath), "%s/%s", DOWNLOAD_PATH, UPGRADEFILE_NAME );

	//lew 2015-07-13
		 if ( FileType == FILE_UBOOT_APP_ZIP ) snprintf( szPath, sizeof(szPath), "%s/%s", DOWNLOAD_PATH, UBOOT_FIRMWARE_FILE );
	else if ( FileType == FILE_RCU_ZIP )       snprintf( szPath, sizeof(szPath), "%s/%s", DOWNLOAD_PATH, RCU_FIRMWARE_FILE   );
	else if ( FileType == FILE_UBOOT )         snprintf( szPath, sizeof(szPath), "%s/%s", DOWNLOAD_PATH, UBOOT_FILE          );
	else if ( FileType == FILE_KERNEL)         snprintf( szPath, sizeof(szPath), "%s/%s", DOWNLOAD_PATH, KERNEL_FILE         );
	else if ( FileType == FILE_RFS   )         snprintf( szPath, sizeof(szPath), "%s/%s", DOWNLOAD_PATH, RFS_FILE            );
	else if ( FileType == FILE_APP   )         snprintf( szPath, sizeof(szPath), "%s/%s", DOWNLOAD_PATH, APP_FILE            );
	else if ( FileType == FILE_BOOTSTRAP   )   snprintf( szPath, sizeof(szPath), "%s/%s", DOWNLOAD_PATH, BOOTSTRAP_FILE      );
	else                                       snprintf( szPath, sizeof(szPath), "%s/%s", DOWNLOAD_PATH, FIRMWARE_FILE       );

	fw_dbg( D_INFO, "szPath[%s]\n",szPath);
	pFile = fopen ( szPath, "wb" );
	int Ret = FWRITE_FAIL;
	
	fw_dbg( D_INFO, "len[%ld]\n",len);

	fw_dbg( D_INFO, "ptr[%p]\n",ptr);
	fw_dbg( D_INFO, "pFile[%p]\n",pFile);


	//Ret = fwrite (ptr , 1 , len , pFile );

	if (fwrite (ptr , 1, len , pFile ) == len)
	{
		Ret = FWRITE_SUCCESS;
	}

	//Ret = fwrite (ptr , sizeof(ptr), len , pFile );g2311
	
	
	fclose (pFile);

	fw_dbg( D_INFO, "Ret[%d]\n",Ret);

#if 0
	// Unzip
	if ( FWRITE_SUCCESS == Ret )
	{
		if ( ERR_FAIL == unzip( FIRMWARE_PATH, DOWNLOAD_PATH, FIRMWARE_FILE ) )
		{
			Ret = FWRITE_FAIL;
		}
	}
#endif	
	return Ret;
}



INT32U WRCS_DownLoadGiveupTimerSet(INT8U CheckFlag)
{
	//if (dnFlag > NP_MAX) return NP_MAX;

	if(CheckFlag != C_DL_TOTAL_MDL_INX_RETURN)
	{
		switch(CheckFlag)
		{
			case C_DL_MDL_PAU_WLTE21_S_INX:
				g_SysSts->DLSts.DownloadFlag.Pau_WLte21_Siso = SET;
			break;
			case C_DL_MDL_PAU_2G_LTE08_S_INX:
				g_SysSts->DLSts.DownloadFlag.Pau_2G_Lte08_Siso = SET;
			break;
			case C_DL_MDL_PAU_LTE18_S_INX:
				g_SysSts->DLSts.DownloadFlag.Pau_Lte18_Siso = SET;
			break;
			case C_DL_MDL_PAU_LTE26_S_INX:
				g_SysSts->DLSts.DownloadFlag.Pau_Lte26_Siso = SET;
			break;
			
			case C_DL_MDL_PAU_WLTE21_M_INX:
				g_SysSts->DLSts.DownloadFlag.Pau_WLte21_Mimo = SET;
			break;
			case C_DL_MDL_PAU_LTE08_M_INX:
				g_SysSts->DLSts.DownloadFlag.Pau_Lte08_Mimo = SET;
			break;
			case C_DL_MDL_PAU_LTE18_M_INX:
				g_SysSts->DLSts.DownloadFlag.Pau_Lte18_Mimo = SET;
			break;
			case C_DL_MDL_PAU_LTE26_M_INX:
				g_SysSts->DLSts.DownloadFlag.Pau_Lte26_Mimo = SET;
			break;

			case C_DL_MDL_PSU_INX:
				g_SysSts->DLSts.DownloadFlag.Psu = SET;
			break;

			case C_DL_MDL_DTU_SISO:
				g_SysSts->DLSts.DownloadFlag.Dtu_Siso = SET;
			break;
			case C_DL_MDL_DTU_MIMO:
				g_SysSts->DLSts.DownloadFlag.Dtu_Mimo = SET;
			break;

			default:		//TRUE
				g_SysSts->DLSts.DownloadFlag.Pau_WLte21_Siso = SET;
				g_SysSts->DLSts.DownloadFlag.Pau_2G_Lte08_Siso = SET;
				g_SysSts->DLSts.DownloadFlag.Pau_Lte18_Siso = SET;
				g_SysSts->DLSts.DownloadFlag.Pau_Lte26_Siso = SET;
			
				g_SysSts->DLSts.DownloadFlag.Pau_WLte21_Mimo = SET;
				g_SysSts->DLSts.DownloadFlag.Pau_Lte08_Mimo = SET;
				g_SysSts->DLSts.DownloadFlag.Pau_Lte18_Mimo = SET;
				g_SysSts->DLSts.DownloadFlag.Pau_Lte26_Mimo = SET;

				g_SysSts->DLSts.DownloadFlag.Psu = SET;

				g_SysSts->DLSts.DownloadFlag.Dtu_Siso = SET;
				g_SysSts->DLSts.DownloadFlag.Dtu_Mimo = SET;
			break;
		}
	
//2016-11-08		g_SysSts->DLSts.DownloadFlag  = CheckFlag;
		g_SysSts->DLSts.DownloadTimer = get_tickcount();				// �ٿ�ε� ���� Ÿ�̸� ���� //
		//TimerRegist(TimerEsc, ESCTime);	
	}
	
	return g_SysSts->DLSts.DownloadFlag.Data;			//NP_MAX return DownloadFlag
}

void WRCS_DownLoadGiveupTimerRst(void)
{
	//if (dnFlag > NP_MAX) return NP_MAX;
	
	g_SysSts->DLSts.DownloadFlag.Data = FALSE;
	g_SysSts->VfdSts.RcuDownloadFlag = FALSE;
#if 0
	TagNackFlag = FALSE;
	RoMdlDownloadFlag = FALSE;
#endif
//	return dnFlag;

	//2015-11-11
	if (g_IRoSts->MhsRoRcuDlState[0] == DL_STATE_DL_ING)
	{
		g_IRoSts->MhsRoRcuDlState[0] = DL_STATE_DL_FAIL;
		FileTpye = FILE_UPDATE_TYPE_MAX;//2015-10-19	
	}	
}
  
BOOL WRCS_DownLoadGiveupTimerChk( void )
{
	
	//if(nPtr == PcSer && TimeOverCheck(TimerEsc) )
	//if( (g_SysSts->DLSts.DownloadFlag.Data == TRUE) && 
	if( (g_SysSts->DLSts.DownloadFlag.Data != FALSE) && 
		( getcalctimer(g_SysSts->DLSts.DownloadTimer) >= ESCTime ) )
	{
		WRCS_DownLoadGiveupTimerRst();
#if 0
		RcuDownloadFlag = FALSE;
		TagNackFlag = FALSE;
		RoMdlDownloadFlag = FALSE;
#endif
		if (g_IRoSts->MhsRoRcuDlState[0] == DL_STATE_DL_ING)
		{
			g_IRoSts->MhsRoRcuDlState[0] = DL_STATE_DL_FAIL;
			FileTpye = FILE_UPDATE_TYPE_MAX;//2015-10-19	
		}
		
 		return TRUE;
	}
	
	return FALSE;
}

void CpuResetBuffSet(INT8U ResetCase)
{
	g_SysSts->AliveSendFlag = FALSE;
	g_SysSts->IOCheckFlag = FALSE;
	g_SysSts->RcuResetCase = ResetCase;
	WriteEEprom(ResetCaseBp, ResetCase);//FWDownReset);
	sys_sleep(1000);

	TimerRegist(TimerResetCheck, Time1Sec * 20L);
}


#define ACK_INTERVAL_INDEX_MAX	10
static INT8U ack_intv_arr[ACK_INTERVAL_INDEX_MAX] = {1, 2, 4, 6, 8, 10, 20, 30, 40, 50};
static INT8S ack_intv_idx = 0;
static INT8S ack_intv_cnt;

int wrcs_c_tmp_fd = -1;
int wrcs_c_total_fd = -1;

#define TYPE_TOTAL_FILE				0
#define TYPE_TMP_FILE				1

#define STATUS_FILE_NOT_OPENED		0
#define STATUS_FILE_OPENED			1
#define STATUS_FILE_CLOSED			2
#define STATUS_FILE_MOVED			3

#define WRCS_C_DL_TMP_PATH			"/tmp/wrcs_c_dl_tmp/"
#define WRCS_C_DL_TMP_FILE_PREFIX	"wrcs_c_dl_tmp_"

#define TMP_FILE_UNIT_SIZE			128000

INT8S WRCS_C_File_Open (INT8U type, off_t frame_num, INT32S file_num)
{
	INT8S ret = -1;
	char tmp_path[128] = {0,};
	int mode = 0;
	int fflag = -1;

//	fw_dbgf(D_INFO, "type=%d, frame_num=%d, file_num=%d\n", type, frame_num, file_num);
	if (type == TYPE_TMP_FILE)
	{
		int file_number = -1;
		if (frame_num >= 0)
		{
			file_number = frame_num >> 7;
			fflag = O_WRONLY | O_CREAT;
		} else if (file_num >= 0) {
			file_number = file_num;
			fflag = O_RDONLY;
		} else {
			// error!!
		}
		mode = g_C_DLChecker.file[g_C_DLChecker.file_handling_flag].mode;

		if ((mode == STATUS_FILE_CLOSED) || (mode == STATUS_FILE_MOVED))
		{
			// error!!
			// Does not processed at previous step.
		}

		if (mode == STATUS_FILE_OPENED)
		{
			if (g_C_DLChecker.file[g_C_DLChecker.file_handling_flag].file_num != file_number)
			{
				// flushing!!
				fsync(wrcs_c_tmp_fd);

				// close file
				close(wrcs_c_tmp_fd);
				wrcs_c_tmp_fd = 0;

				// mark current status
				g_C_DLChecker.file[g_C_DLChecker.file_handling_flag].mode = STATUS_FILE_CLOSED;

				// file switch
				g_C_DLChecker.file_handling_flag = g_C_DLChecker.file_handling_flag ? 0 : 1;
				g_C_DLChecker.file[g_C_DLChecker.file_handling_flag].mode = STATUS_FILE_NOT_OPENED;

				mode = STATUS_FILE_NOT_OPENED;
			} else {
				ret = wrcs_c_tmp_fd;
			}
		}

		if (mode == STATUS_FILE_NOT_OPENED)
		{
			mkdir(WRCS_C_DL_TMP_PATH, 0755);
			snprintf(tmp_path, sizeof(tmp_path), "%s%s%03d", WRCS_C_DL_TMP_PATH, WRCS_C_DL_TMP_FILE_PREFIX, file_number);	//semgrep	sprintf(tmp_path, "%s%s%03d", WRCS_C_DL_TMP_PATH, WRCS_C_DL_TMP_FILE_PREFIX, file_number);

			wrcs_c_tmp_fd = open(tmp_path, fflag, 0644);
			if (wrcs_c_tmp_fd < 0)
			{
				// err!!
				ret = -1;
			} else {
				g_C_DLChecker.file[g_C_DLChecker.file_handling_flag].mode = STATUS_FILE_OPENED;
				g_C_DLChecker.file[g_C_DLChecker.file_handling_flag].file_num = file_number;
				ret = wrcs_c_tmp_fd;
			}
		}
	} else if (type == TYPE_TOTAL_FILE) {
		if (wrcs_c_total_fd < 0)
		{
			wrcs_c_total_fd = open(DOWNLOAD_PATH "/" FIRMWARE_FILE, O_WRONLY | O_CREAT, 0644);
			if (wrcs_c_total_fd < 0)
			{
				// err!!
				ret = -1;
			} else {
				ret = wrcs_c_total_fd;
			}
		} else {
			ret = wrcs_c_total_fd;
		}
	} else {
		// unknown file type
		// error!!
	}

	return ret;
}

void WRCS_C_File_Close (INT8U type)
{
	// [1] flushing!!
	fsync(wrcs_c_tmp_fd);

	// [2] close file
	close(wrcs_c_tmp_fd);
	wrcs_c_tmp_fd = 0;
}

void WRCS_C_Mark_Complete_Frame (off_t frame_nr)
{
	off_t offset = (frame_nr >> 3);
	off_t bit = (frame_nr & 0x07);

	*((INT8U *)(g_C_DLChecker.checker + offset)) |= (1<<bit);
//	fw_dbgf(D_INFO, "offset=%d, bit=%d\n", offset, bit);
}

INT8U WRCS_C_Is_Valid (off_t frame_nr)
{
	off_t offset = (frame_nr >> 3);
	off_t bit = (frame_nr & 0x07);

	return (*((INT8U *)(g_C_DLChecker.checker + offset)) & (1<<bit)) ? 0 : 1;
}

INT32S WRCS_C_Get_Missing_Frame_Index (off_t start_offset, off_t end_offset)
{
	INT32S ret = -1;

	int index_byte = (start_offset >> 3);
	int index_bit = (start_offset & 0x07);
	int cond_finish = end_offset;

	INT8U current_frame_bit_info = 0;
	INT16U current_frame_info = (index_byte << 3) + index_bit;

//	fw_dbgf(D_INFO, "start=%d, end=%d, sB=%d, sb=%d\n", start_offset, end_offset, index_byte, index_bit);
	while (1)
	{
		current_frame_bit_info = *((INT8U *)(g_C_DLChecker.checker + index_byte));
		current_frame_bit_info = (current_frame_bit_info >> index_bit) & 0x01;

//		fw_dbgf(D_INFO, "bit_info=%02x\n", current_frame_bit_info);
		if (current_frame_bit_info == 0)
		{
//			fw_dbgf(D_INFO, "frame#=%d, end=%d, bit_info=%02x\n", current_frame_info, cond_finish, current_frame_bit_info);
			ret = current_frame_info;
			break;
		}
		
		if (++index_bit >= 8)
		{
			index_byte++;
			index_bit=0;
		}

		current_frame_info = (index_byte << 3) + index_bit;
//		fw_dbgf(D_INFO, "frame#=%d, end=%d\n", current_frame_info, cond_finish);

		if (current_frame_info >= cond_finish)
		{
			ret = -1;
			break;
		}
	}

	return ret;
}

void WRCS_C_Add2TotalFile (INT32S file_num)
{
	int fd;
	unsigned char buf[TMP_FILE_UNIT_SIZE];
	size_t file_size = 0;

	char path[128] = {0,};

	snprintf(path, sizeof(path), "%s%s%03d", WRCS_C_DL_TMP_PATH, WRCS_C_DL_TMP_FILE_PREFIX, file_num);	//semgrep	sprintf(path, "%s%s%03d", WRCS_C_DL_TMP_PATH, WRCS_C_DL_TMP_FILE_PREFIX, file_num);
	fd = open(path, O_RDONLY);

	file_size = get_file_size(fd);
	read(fd, buf, file_size);
	close(fd);

	// open total file with append mode
	fd = open(DOWNLOAD_PATH "/" FIRMWARE_FILE, O_WRONLY | O_APPEND | O_CREAT, 0644);
	write(fd, buf, file_size);

	// remove tmp file
	remove(path);

	// close total file, jhkim
	fsync(fd);
	close(fd);
}

INT32S WRCS_C_Insert_Data2File (off_t frame_nr, char *data, size_t size)
{
	INT32S ret = 0;
	off_t offset = 0;

	if (WRCS_C_Is_Valid(frame_nr) == 0)
	{
//		fw_dbgf(D_INFO, "Frame#=%d is already exists.\n", frame_nr);
		ret = -1;
		goto exit;
	}
//	fw_dbgf(D_INFO, "Frame#=%d DataLen=%d\n", frame_nr, size);
	if (g_C_DLChecker.file[g_C_DLChecker.file_handling_flag].file_num <= (frame_nr>>7))
	{
		ret = WRCS_C_File_Open(TYPE_TMP_FILE, frame_nr, -1);
		if (ret == -1)
		{
			if (DebugCheckFunc(DEBUG_3TH_COMPRESS_DOWNLOAD, DEBUG_2ND_TX_ENABLE)) fw_dbgf(D_INFO, "tmp file open fail\n");
		}
		offset = (frame_nr & 0x7f) * C_DL_ONE_PACKET_SIZE;
//		fw_dbgf(D_INFO, "[Exist] offset=%d\n", offset);
	} else {
		ret = WRCS_C_File_Open(TYPE_TOTAL_FILE, -1, -1);
		if (ret == -1)
		{
			if (DebugCheckFunc(DEBUG_3TH_COMPRESS_DOWNLOAD, DEBUG_2ND_TX_ENABLE)) fw_dbgf(D_INFO, "total file open fail\n");
		}
		offset = frame_nr * C_DL_ONE_PACKET_SIZE;
//		fw_dbgf(D_INFO, "offset=%d\n", offset);
	}

//	fd = WRCS_C_File_Open();
	if (ret == -1)
		goto exit;

	lseek(ret, offset, SEEK_SET);
	write(ret, data, size);

	if (size < C_DL_ONE_PACKET_SIZE)
		offset = lseek(ret, offset + C_DL_ONE_PACKET_SIZE, SEEK_SET);

	WRCS_C_Mark_Complete_Frame(frame_nr);

	ret = frame_nr;
	g_C_DLChecker.cnt++;
exit:
	return ret;
}

/*************************************************************************************************
 * return :
 *	[1]		Send Response
 *	[0]		Nothing
 *	[-1]	error
 ************************************************************************************************/
INT8S WRCS_C_ReceiveData ( ST_ProtocolPtr * nPtr )
{
	INT8S ret = 0;
 	ST_WRCSFrame *Recv = &nPtr->WRCSRecv;
	ST_BodyFrame *BodyFrame = &Recv->BodyFrame[Recv->cBody];

	INT16U recvFrameNr = ((BodyFrame->SubData[0] << 8) | (BodyFrame->SubData[1]));
//	INT16U recvAckFrameNr = ((BodyFrame->SubData[2] << 8) | (BodyFrame->SubData[3]));
	INT16U recvDataLen = ((BodyFrame->SubLen[0] << 8) | (BodyFrame->SubLen[1])) - 4;	// is it fixed? , jhkim

//	struct timeval tv1, tv2;
	// write to file
//	gettimeofday(&tv1, NULL);
	if (WRCS_C_Insert_Data2File((off_t)recvFrameNr, (char *)&BodyFrame->SubData[4], recvDataLen) >= 0)
	{
		INT8U percentage = (INT8U)(((double)g_C_DLChecker.cnt / (double)g_C_DLSts.TotFrame) * 100.);
		g_IRoSts->DownloadProgressRO = percentage;
		if (DebugCheckFunc(DEBUG_3TH_COMPRESS_DOWNLOAD, DEBUG_2ND_TX_ENABLE)) fw_dbgf( D_ERR, VT_RED "Get Frame : %d of %d (%d %%) \n" VT_END, g_C_DLChecker.cnt, g_C_DLSts.TotFrame, percentage );

	}
//	gettimeofday(&tv2, NULL);
//	fw_dbgf(D_INFO, "%lu,%lu,%lu,%lu\n", tv1.tv_sec, tv1.tv_usec, tv2.tv_sec, tv2.tv_usec);
	g_C_DLChecker.last_frame_index = recvFrameNr;

//	fw_dbgf(D_INFO, "curr=%d [%d of %d]\n", recvFrameNr, g_C_DLChecker.cnt, g_C_DLSts.TotFrame);
	if (g_C_DLSts.TotFrame == g_C_DLChecker.cnt)
	{
//		fw_dbgf(D_INFO, "Final!!\n");
		fsync(wrcs_c_tmp_fd);
		close(wrcs_c_tmp_fd);
		wrcs_c_tmp_fd = -1;

		g_C_DLChecker.file[g_C_DLChecker.file_handling_flag].mode = STATUS_FILE_CLOSED;
//
//		WRCS_C_File_Close();
	}

	return ret;
}

INT8S WRCS_C_Cal_Result ( INT8U* result_fw_size, INT16U* result_crc )
{
	INT8S ret = 0;
	INT16U crc16 = 0;
	INT16U len = 0;
	INT32U remains = 0;		// file size, will be dec.

	INT8U buf[4096] = {0,};
	int fd = 0;

	// set init. returns.
	*result_fw_size = 1;
	*result_crc = 0;

	fd = open(DOWNLOAD_PATH "/" FIRMWARE_FILE, O_RDONLY, 0644);
	if (fd < 0)
	{
		//ret = -1;
		//goto exit;
		goto err;
	}

	// get file size
	remains = get_file_size(fd);
	if (remains != g_C_DLSts.TotFWSize)
	{
		*result_fw_size = 0;
		//goto exit;
		goto err;
	}

	// close file and re-open, might be faster(??)
	close(fd);
	fd = open(DOWNLOAD_PATH "/" FIRMWARE_FILE, O_RDONLY, 0644);

	// read file with 4k size (max.)
	while (remains)
	{
		len = (remains < 4096) ? remains : 4096;
		if (read(fd, buf, len) < 0)
		{
			// error
			break;
		}
		crc16 = Crc16Calc(buf, len, crc16);
		remains -= len;
	}

	*result_crc = crc16;

exit:
     if (fd != -1)
         close(fd);

	return ret;
err:
     ret = -1;
     goto exit;

	
}

void WRCS_C_DL_WDT_Init (ST_C_DL_WATCHDOG *wdt, INT8U set)
{
	if (set == TRUE)
		time(&wdt->tm);
	else
		wdt->tm = 0;

	wdt->enable = set;
}

void WRCS_C_DL_WDT_Set_Alive (ST_C_DL_WATCHDOG *wdt)
{
	time(&wdt->tm);
}

INT8U WRCS_C_DL_WDT_Is_Timed_Out (ST_C_DL_WATCHDOG *wdt)
{
	INT8U ret = FALSE;
	time_t tm_current = 0;

	if (wdt->enable == TRUE)
	{
		time(&tm_current);
		// time over.
		if ((tm_current - wdt->tm) > 60)
		{
			if (DebugCheckFunc(DEBUG_3TH_COMPRESS_DOWNLOAD, DEBUG_2ND_TX_ENABLE))
				fw_dbgf(D_INFO, VT_RED "[WRCS_C_DL] Watchdog Timed Out.\n" VT_END);
			WRCS_C_DL_WDT_Init(wdt, FALSE);
			ret = TRUE;
		}
	}

	return ret;
}

int WRCS_C_DL_WDT_Is_Enabled (ST_C_DL_WATCHDOG *wdt)
{
	return wdt->enable;
}

INT8U WRCS_C_DownloadFunc ( ST_ProtocolPtr * nPtr, ST_Node_Packet * node_packet )
{
	ST_WRCSFrame *Recv = &nPtr->WRCSRecv;
	ST_BodyFrame *BodyFrame = &Recv->BodyFrame[Recv->cBody]; // what is right?? &Recv or Recv , jhkim
	INT8U cmd = BodyFrame->Command;

	INT8U tmpData[(C_DL_NACK_CNT_MAX*2)] = {0,};
	INT8U tmpLen = 0;

	INT8U id[3] = {BodyFrame->SubID[0], BodyFrame->SubID[1], BodyFrame->SubID[2]};
	INT8U *p_ack = NULL;
	int i = 0;

//	INT8S ret = FALSE;

//	fw_dbgf(D_INFO, "cmd=%02X, id[0]=%02X, id[1]=%02X, id[2]=%02X\n", cmd, id[0], id[1], id[2]);

	switch (cmd)
	{
	case C_DownloadCMD:
		tmpData[tmpLen++] = BodyFrame->SubData[0];		// 1st TotFWSize
		tmpData[tmpLen++] = BodyFrame->SubData[1];		// 2st TotFWSize
		tmpData[tmpLen++] = BodyFrame->SubData[2];		// 3st TotFWSize
		tmpData[tmpLen++] = BodyFrame->SubData[3];		// 4st TotFWSize

		tmpData[tmpLen++] = BodyFrame->SubData[4];		// 1st frame high
		tmpData[tmpLen++] = BodyFrame->SubData[5];		// 2st frame low

		tmpData[tmpLen++] = BodyFrame->SubData[6];		// 1st crc high
		tmpData[tmpLen++] = BodyFrame->SubData[7];		// 2st crc low

		tmpData[tmpLen++] = BodyFrame->SubData[8];		// Download Mode

		p_ack = &tmpData[tmpLen++];
		*p_ack = ACK;


//		if (g_IRoSts->DownloadStateRO != C_DL_STATE_INIT)
//			WRCS_C_DL_Set_Download_State(C_DL_STATE_INIT);
		if (g_IRoSts->DownloadStateRO > C_DL_STATE_1)
			WRCS_C_DL_Set_Download_State(C_DL_STATE_1);

		// Need Exception handling
		// Fixme.. (jhkim)
		// Makes NACK
//		if (g_IRoSts->DownloadStateRO != C_DL_STATE_INIT)
//		{
			// system is doing another job already.
//			*p_ack = NACK;
//		}
//		else
		{
			// Total firmware size
			g_C_DLSts.TotFWSize = ((tmpData[0] << 24) | (tmpData[1] << 16) | (tmpData[2] << 8) | tmpData[3]);
			// Total frame length
			g_C_DLSts.TotFrame = ((tmpData[4] << 8) | tmpData[5]);
			// Total firmware crc
			g_C_DLSts.TotCrc = ((tmpData[6] << 8) | tmpData[7]);

			if (g_C_DLChecker.checker != NULL)
				free(g_C_DLChecker.checker);

			g_C_DLChecker.last_byte = ((g_C_DLSts.TotFrame >> 3) + ((g_C_DLSts.TotFrame & 0x07) ? 1 : 0));
			g_C_DLChecker.checker = TK_ALLOC_SAFE( INT8U, g_C_DLChecker.last_byte );	//semgrep	g_C_DLChecker.checker = (INT8U *)calloc(g_C_DLChecker.last_byte, sizeof(INT8U));
			if (0 < g_C_DLChecker.last_byte && g_C_DLChecker.checker == NULL)
			{
				*p_ack = NACK;
				break;
			}
			g_C_DLChecker.cnt = 0;

			// file management
			g_C_DLChecker.file_handling_flag = 0;
			memset(&g_C_DLChecker.file[0], 0, sizeof(g_C_DLChecker.file[0]));
			memset(&g_C_DLChecker.file[1], 0, sizeof(g_C_DLChecker.file[1]));

//			fw_dbgf(D_INFO, "fw_size=%d, total_frame=%d, total_crc=%04x, last_byte=%d\n", g_C_DLSts.TotFWSize, g_C_DLSts.TotFrame, g_C_DLSts.TotCrc, g_C_DLChecker.last_byte);

			// initialize
			ack_intv_idx = 0;
			ack_intv_cnt = ack_intv_arr[ack_intv_idx];

			// remove total file if exists.
			if (access(DOWNLOAD_PATH "/" FIRMWARE_FILE, F_OK) == 0)
				remove(DOWNLOAD_PATH "/" FIRMWARE_FILE);

			// update download state
			WRCS_C_DL_Set_Download_State(C_DL_STATE_1);

			// ensure DTU command and RO Upgrade Progress
			g_IRoSts->DownloadDTU.Ctrl = C_DL_DTU_CMD_STATE_INIT;		
			g_IRoSts->DownloadProgressRO = 0;

			// clear download results
			for (i=0; i< sizeof(ST_C_DL_Result); i++)
			{
				*((INT8U *)&g_IRoSts->C_DL_ResultSts + i) = 0x00;
				WriteEEprom(Bp_C_DL_Result + i, 0x00);
			}

			// Fw Update Time Clear 
			g_SysSts->BroadSts.FwUpDateTimeRecvFlag = FALSE;

			g_SysSts->DLSts.InternalDownLoadStep_AmpSiso = INT_DL_WAIT;
			g_SysSts->DLSts.InternalDownLoadStep_AmpMimo = INT_DL_WAIT;
			g_SysSts->DLSts.InternalDownLoadStep_PSU = INT_DL_WAIT;
			g_SysSts->DLSts.InternalDownLoadStep_DtuSiso = INT_DL_WAIT;
			g_SysSts->DLSts.InternalDownLoadStep_DtuMimo = INT_DL_WAIT;

			WriteEEprom(Bp_BeginCompressedDownload, 0);
//			WriteEEprom(Bp_C_DL_ROState, C_DL_STATE_INIT);
			WriteEEprom(Bp_C_DL_ROState, C_DL_STATE_1);
			WriteEEprom(Bp_C_DL_FwUpdateTime, 0);
			WriteEEprom(Bp_C_DL_FwUpdateTime + 1, 0);
			WriteEEprom(Bp_C_DL_FwUpdateTime + 2, 0);
			WriteEEprom(Bp_C_DL_FwUpdateTime + 3, 0);
			WriteEEprom(Bp_C_DL_FwUpdateTime + 4, 0);
			WriteEEprom(Bp_C_DL_StandByMode, 0);

			WRCS_C_DL_WDT_Init(g_C_DL_WDT, TRUE);
		}
		break;

	case C_DownloadCMDConfirm:
		tmpData[tmpLen++] = BodyFrame->SubData[0];		// 1st TotFWSize
		tmpData[tmpLen++] = BodyFrame->SubData[1];		// 2st TotFWSize
		tmpData[tmpLen++] = BodyFrame->SubData[2];		// 3st TotFWSize
		tmpData[tmpLen++] = BodyFrame->SubData[3];		// 4st TotFWSize

		tmpData[tmpLen++] = BodyFrame->SubData[4];		// 1st frame high
		tmpData[tmpLen++] = BodyFrame->SubData[5];		// 2st frame low

		tmpData[tmpLen++] = BodyFrame->SubData[6];		// 1st crc high
		tmpData[tmpLen++] = BodyFrame->SubData[7];		// 2st crc low

		p_ack = &tmpData[tmpLen++];
		*p_ack = ACK;

		// Need Exception handling
		// Fixme.. (jhkim)
		// Makes NACK

		if (*p_ack == ACK)
		{
			g_C_DLSts.FwStandbyMode[0] = BodyFrame->SubData[8];	// FW Standby Mode
			g_C_DLSts.FwStandbyMode[1] = BodyFrame->SubData[9];	// FW Standby Mode

			g_C_DLSts.FwUpdateTime[0] = BodyFrame->SubData[10];	// 1st Byte : ??(yy)
			g_C_DLSts.FwUpdateTime[1] = BodyFrame->SubData[11];	// 2nd Byte : ??(mm)
			g_C_DLSts.FwUpdateTime[2] = BodyFrame->SubData[12];	// 3rd Byte : ??(dd)
			g_C_DLSts.FwUpdateTime[3] = BodyFrame->SubData[13];	// 4th Byte : ??(hh)
			g_C_DLSts.FwUpdateTime[4] = BodyFrame->SubData[14];	// 5th Byte : ??(mm)
		}

//		fw_dbgf(D_INFO, "stdby mode[0]=%d, stdby mode[1]=%d, yy=%d, mm=%d, dd=%d, hh=%d, mm=%d\n", g_C_DLSts.FwStandbyMode[0], g_C_DLSts.FwStandbyMode[1], g_C_DLSts.FwUpdateTime[0], g_C_DLSts.FwUpdateTime[1], g_C_DLSts.FwUpdateTime[2], g_C_DLSts.FwUpdateTime[3], g_C_DLSts.FwUpdateTime[4]);
//		g_C_DLSts.Timer = get_tickcount();
//		g_C_DLSts.RecvCnt = 0;

		// update download state
		WRCS_C_DL_Set_Download_State(C_DL_STATE_1);
		break;

	case C_DownLoadData:
		WRCS_C_ReceiveData(nPtr);

		p_ack = &tmpData[tmpLen++];
		*p_ack = NO_RSPS;
//		if (--ack_intv_cnt <= 0)
		if ((BodyFrame->SubData[0] == BodyFrame->SubData[2]) &&
				(BodyFrame->SubData[1] == BodyFrame->SubData[3]))
		{
//			fw_dbgf(D_INFO, "last=%d, cnt=%d\n", g_C_DLChecker.last_frame_index, g_C_DLChecker.cnt);
			if ((g_C_DLChecker.last_frame_index+1) != g_C_DLChecker.cnt)
			{
				int pos_missed = 0;

				*p_ack = NACK;
				while (1)
				{
					pos_missed = WRCS_C_Get_Missing_Frame_Index(pos_missed, g_C_DLChecker.last_frame_index);
					if (pos_missed < 0)
						break;
					tmpData[tmpLen++] = ((pos_missed >> 8) & 0xff);
					tmpData[tmpLen++] = (pos_missed & 0xff);

					if (DebugCheckFunc(DEBUG_3TH_COMPRESS_DOWNLOAD, DEBUG_2ND_TX_ENABLE))
						fw_dbgf(D_INFO, "data missing ===>> [%d/%d]\n", pos_missed, g_C_DLChecker.last_frame_index);
					pos_missed++;
					sys_sleep(500);
				}

				if (--ack_intv_idx <= 0)
					ack_intv_idx = 0;

			} else {
				if (++ack_intv_idx >= ACK_INTERVAL_INDEX_MAX)
					ack_intv_idx = ACK_INTERVAL_INDEX_MAX - 1;

				*p_ack = ACK;
				tmpData[tmpLen++] = ((g_C_DLChecker.last_frame_index >> 8) & 0xff);
				tmpData[tmpLen++] = (g_C_DLChecker.last_frame_index & 0xff);
			}

			// If last packet received..
//			if ((g_C_DLChecker.cnt == g_C_DLSts.TotFrame) && (*p_ack == NO_RSPS))
//				*p_ack = ACK;

			// Calculate interval of ack. packet
			ack_intv_cnt = ack_intv_arr[ack_intv_idx];
			{
				int tmp = g_C_DLSts.TotFrame - g_C_DLChecker.cnt;
				if (tmp <= ack_intv_cnt)
					ack_intv_cnt = tmp;
			}
			if (DebugCheckFunc(DEBUG_3TH_COMPRESS_DOWNLOAD, DEBUG_2ND_TX_ENABLE)) fw_dbgf(D_INFO, "ack!! next=%d, ack=%d\n", ack_intv_cnt, *p_ack);
			
			////// For Test!!! ,jhkim
#if 0
			{
			 	ST_WRCSFrame *Recv = &nPtr->WRCSRecv;
				ST_BodyFrame *BodyFrame = &Recv->BodyFrame[Recv->cBody];

				INT16U recvFrameNr = ((BodyFrame ->SubData[0] << 8) | (BodyFrame ->SubData[1]));
				INT16U recvAckFrameNr = ((BodyFrame ->SubData[2] << 8) | (BodyFrame ->SubData[3]));
				INT16U recvDataLen = ((BodyFrame ->SubLen[0] << 8) | (BodyFrame ->SubLen[1])) - 4;	// is it fixed? , jhkim
				fw_dbgf(D_INFO, "Frame#=%d, AckFrame#=%d, DataLen=%d\n",recvFrameNr, recvAckFrameNr, recvDataLen);
			}
#endif
			////// <---- End [For Test]

		}
		// update download state
		WRCS_C_DL_Set_Download_State(C_DL_STATE_1);
		break;

	case C_DownLoadDataConfirm:
		tmpData[tmpLen++] = BodyFrame->SubData[0];		// 1st TotFWSize
		tmpData[tmpLen++] = BodyFrame->SubData[1];		// 2st TotFWSize
		tmpData[tmpLen++] = BodyFrame->SubData[2];		// 3st TotFWSize
		tmpData[tmpLen++] = BodyFrame->SubData[3];		// 4st TotFWSize

		tmpData[tmpLen++] = BodyFrame->SubData[4];		// 1st frame high
		tmpData[tmpLen++] = BodyFrame->SubData[5];		// 2st frame low

		{
			INT16U crc_cal = 0;
			INT16U crc_tmp = (INT16U)((BodyFrame->SubData[6] << 8) | (BodyFrame->SubData[7]));
			INT8U fw_size_diff;

			WRCS_C_Cal_Result(&fw_size_diff, &crc_cal);	// return -1, error!!

			/////////////////////////////////////////////////////////////////////////
			tmpData[tmpLen++] = ((crc_cal >> 8) & 0xff);		// 1st crc high
			tmpData[tmpLen++] = (crc_cal & 0xff);				// 2st crc low

			p_ack = &tmpData[tmpLen++];
			*p_ack = C_DL_UNKNOWN_ERR;
			////////////////////////////////////////////////////////////////////////

			if (fw_size_diff == 0)
			{
				*p_ack = C_DL_FW_SIZE_ERR;
			} else if (crc_cal != crc_tmp) {
				*p_ack = C_DL_TOTAL_CRC_ERR;
			} else if (g_C_DLChecker.cnt != g_C_DLSts.TotFrame) {
				*p_ack = C_DL_FRAME_ERR;
			} else {
				*p_ack = ACK;
			}
		}
		// Total firmware size
		g_C_DLSts.TotFWSize = ((tmpData[0] << 24) | (tmpData[1] << 16) | (tmpData[2] << 8) | tmpData[3]);
		// Total frame length
		g_C_DLSts.TotFrame = ((tmpData[4] << 8) | tmpData[5]);
		// Total firmware crc
		g_C_DLSts.TotCrc = ((tmpData[6] << 8) | tmpData[7]);

//		fw_dbgf(D_INFO, "fw_size=%d, total_frame=%d, total_crc=%04x, last_byte=%d\n", g_C_DLSts.TotFWSize, g_C_DLSts.TotFrame, g_C_DLSts.TotCrc, g_C_DLChecker.last_byte);
		break;
	default:
//		fw_dbgf(D_INFO, VT_RED "Unknown Command!! [%02x]\n" VT_END, cmd);
		break;
	}

	if (*p_ack != NO_RSPS)
	{
		if (DebugCheckFunc(DEBUG_3TH_COMPRESS_DOWNLOAD, DEBUG_2ND_TX_ENABLE))
			fw_dbgf(D_INFO, "send response [%d]\n", *p_ack);
		GenBodyFrame(id[0], id[1], id[2], (INT8U *)tmpData, tmpLen, cmd, nPtr, 0, node_packet->node.np_type);

		if (DebugCheckFunc(DEBUG_3TH_COMPRESS_DOWNLOAD, DEBUG_2ND_TX_ENABLE)) nPtr->WRCSSend.debug_st = ON;
		WRCS_ProDataAckTx(nPtr);	

		WRCS_C_DL_WDT_Set_Alive(g_C_DL_WDT);
	}

	if (g_C_DLChecker.file[0].mode == STATUS_FILE_CLOSED)
	{
		WRCS_C_Add2TotalFile(g_C_DLChecker.file[0].file_num);
		g_C_DLChecker.file[0].mode = STATUS_FILE_NOT_OPENED;
	}

	if (g_C_DLChecker.file[1].mode == STATUS_FILE_CLOSED)
	{
		WRCS_C_Add2TotalFile(g_C_DLChecker.file[1].file_num);
		g_C_DLChecker.file[1].mode = STATUS_FILE_NOT_OPENED;
	}

	if (cmd == C_DownLoadDataConfirm)
	{
		if (*p_ack == ACK)
		{
			if (g_IRoSts->DownloadStateRO != C_DL_STATE_2)
			{
				g_SysSts->DLSts.FirstRoIndex = g_SysSts->SysSubID.QRO;
		
				// update download state  ==> compressed image receive complete.
				WRCS_C_DL_Set_Download_State(C_DL_STATE_2);
				if (DebugCheckFunc(DEBUG_3TH_COMPRESS_DOWNLOAD, DEBUG_2ND_TX_ENABLE))
					fw_dbgf(D_INFO, VT_BLUE "Firmware Receive Success\n" VT_END);

				WRCS_C_DL_Decompress_FILE();

				if (DebugCheckFunc(DEBUG_3TH_COMPRESS_DOWNLOAD, DEBUG_2ND_TX_ENABLE))
					fw_dbgf(D_INFO, VT_BLUE "FWRITE_SUCCESS\n" VT_END);
			}
		} else {
			// update download state  ==> initial state.
			WRCS_C_DL_Set_Download_State(C_DL_STATE_INIT);
			if (DebugCheckFunc(DEBUG_3TH_COMPRESS_DOWNLOAD, DEBUG_2ND_TX_ENABLE))
				fw_dbgf(D_INFO, VT_BLUE "FWRITE_FAIL\n" VT_END);
		}

		WRCS_C_DL_WDT_Init(g_C_DL_WDT, FALSE);
	}

	return TRUE;
}

void WRCS_C_DL_DTU_Update (void)
{
	ST_File_List *list = g_C_DL_DTU_File_List;
	int res = 0;

	//2016-07-28 check? Link Fail 
	if (g_IRoSts->IRoAlm.DigtalBDLinkFail == FALSE)
	{
		if (get_dir_name(SEARCH_MODE_DTU, g_IRoSts->Manufacture, 0, 0, list->dir_name) == ERR_SUCCESS)
		{
			if (is_empty_dir(FTP_ROOT_PATH, list->dir_name))
				get_dir_name(SEARCH_MODE_DTU, -1, 0, 0, list->dir_name);

			if ((res = get_file_list_indir(list)) == ERR_SUCCESS)
			{
				// set download start command for DTU
				g_SysSts->DLSts.DtuDLRetryCnt = 1;
				g_IRoSts->DownloadDTU.Ctrl = C_DL_DTU_CMD_BEGIN_DOWNLOAD;

				// Update Upgrade Results
				if (list->count == 1)
				{
					if (strstr(list->file_info->file_name, "RSM") != NULL)
					{
						g_IRoSts->C_DL_ResultSts.RoDtu.Fpga = C_DL_RESULT_NOT_USE_FILE;
						if (DebugCheckFunc(DEBUG_3TH_COMPRESS_DOWNLOAD, DEBUG_2ND_TX_ENABLE))
							fw_dbgf(D_INFO, VT_RED "[Set Result] DTU FPGA File Not Found\n" VT_END);
					}
					else
					{
						g_IRoSts->C_DL_ResultSts.RoDtu.Rcu = C_DL_RESULT_NOT_USE_FILE;
						if (DebugCheckFunc(DEBUG_3TH_COMPRESS_DOWNLOAD, DEBUG_2ND_TX_ENABLE))
							fw_dbgf(D_INFO, VT_RED "[Set Result] DTU RCU File Not Found\n" VT_END);
					}
				}
			}
			else
			{
				if (res == ERR_NOT_FOUND_FILE)
				{
					// Update Upgrade Results
					g_IRoSts->C_DL_ResultSts.RoDtu.Rcu = C_DL_RESULT_NOT_USE_FILE;
					g_IRoSts->C_DL_ResultSts.RoDtu.Fpga = C_DL_RESULT_NOT_USE_FILE;
					if (DebugCheckFunc(DEBUG_3TH_COMPRESS_DOWNLOAD, DEBUG_2ND_TX_ENABLE))
						fw_dbgf(D_INFO, VT_RED "[Set Result] DTU RCU, FPGA File Not Found\n" VT_END);
				}

				if (g_SysSts->SysSubID.QRO == g_SysSts->DLSts.FirstRoIndex)
					WRCS_C_DL_Set_Download_State(C_DL_STATE_9);
				else
					WRCS_C_DL_Set_Download_State(C_DL_STATE_19);
			}
		}
	}
	else
	{
		// Update Upgrade Results
		g_IRoSts->C_DL_ResultSts.RoDtu.Rcu = C_DL_RESULT_FAIL_LINK;
		g_IRoSts->C_DL_ResultSts.RoDtu.Fpga = C_DL_RESULT_FAIL_LINK;
		if (DebugCheckFunc(DEBUG_3TH_COMPRESS_DOWNLOAD, DEBUG_2ND_TX_ENABLE))
			fw_dbgf(D_INFO, VT_RED "[Set Result] DTU RCU, FPGA Link Fail\n" VT_END);
	}
}

void WRCS_C_DL_Set_Download_State (INT8U state)
{
	g_IRoSts->DownloadStateRO = (INT8U)state;
	if (DebugCheckFunc(DEBUG_3TH_COMPRESS_DOWNLOAD, DEBUG_2ND_TX_ENABLE))
		fw_dbgf(D_INFO, VT_GREEN "[WRCS_C_DL] State %d.\n" VT_END, g_IRoSts->DownloadStateRO);
}

void WRCS_C_DL_Decompress_FILE (void)
{
	if (is_empty_dir(NULL, DOWNLOAD_UNZIP_PATH) == 0)
	{
		sys_rm(DOWNLOAD_UNZIP_PATH, NULL, 1);
	}

	// unzip!!
	ST_zip_Info Unzip_Info = { DOWNLOAD_UNZIP_PATH,
							   DOWNLOAD_PATH,
							   FIRMWARE_FILE,
							   AGENT_COMPRESS_DOWNLOAD};			
	command(COMMAND_UNZIP, &Unzip_Info);

	if (DebugCheckFunc(DEBUG_3TH_COMPRESS_DOWNLOAD, DEBUG_2ND_TX_ENABLE))
		fw_dbgf(D_INFO, VT_BLUE "Firmware Decompress Success\n" VT_END);
}

void WRCS_C_DL_FTP_Server_Open (void)
{
	// update download state  ==> start ftp server done.
	WRCS_C_DL_Set_Download_State(C_DL_STATE_4);
	if (DebugCheckFunc(DEBUG_3TH_COMPRESS_DOWNLOAD, DEBUG_2ND_TX_ENABLE))
		fw_dbgf(D_INFO, VT_BLUE "FTP Sever Open Success\n" VT_END);

	// update download state  ==> start ftp server fail.
	//WRCS_C_DL_Set_Download_State(C_DL_STATE_97);
}

INT8U WRCS_DL_RCUZIP_File_Check (void)
{
	ST_File_List *list = g_DL_RCUZIP_File_List;
	int i = 0;
	int res = 0;
	INT8U Ret = FALSE;

	if (access(DOWNLOAD_RCUZIP_UNZIP_PATH, F_OK) == 0)
	{
		snprintf(list->dir_name, PATH_NAME_SIZE_MAX, "%s", DOWNLOAD_RCUZIP_UNZIP_PATH);
		if (get_file_list_indir(list) == ERR_SUCCESS)
		{
			for (i=0; i<list->count; i++)
			{
				if ((res = C_DL_Remove_File_Tag(list->dir_name, &list->file_info[i])) == ERR_SUCCESS)
				{
					if (list->file_info[i].type == FILE_TYPE_RCU_KERNEL)
					{
						snprintf(list->file_info[i].file_name, FILE_NAME_SIZE_MAX, "%s", KERNEL_FILE);
						FileTpye = FILE_KERNEL;
					}
					else if (list->file_info[i].type == FILE_TYPE_RCU_RFS)
					{
						snprintf(list->file_info[i].file_name, FILE_NAME_SIZE_MAX, "%s", RFS_FILE);
						FileTpye = FILE_RFS;
					}
					else if (list->file_info[i].type == FILE_TYPE_RCU_APP)
					{
						snprintf(list->file_info[i].file_name, FILE_NAME_SIZE_MAX, "%s", APP_FILE);
						FileTpye = FILE_APP;
					}
					else if (list->file_info[i].type == FILE_TYPE_RCU_UBOOT)	//2015-07-13
					{
						snprintf(list->file_info[i].file_name, FILE_NAME_SIZE_MAX, "%s", UBOOT_FILE);
						sys_cp(DOWNLOAD_PATH, list->dir_name, UBOOT_FILE, 0);
						FileTpye = FILE_UBOOT;
					}

					Ret = TRUE;
					
					//g_IRoSts->MhsRoRcuDlState[0] = DL_STATE_DL_WAIT;
					//g_IRoSts->MhsRoRcuDlState[1] = 100;					//100%

					//if (DebugCheckFunc(DEBUG_3TH_COMPRESS_DOWNLOAD, DEBUG_2ND_TX_ENABLE))
					//	fw_dbgf(D_INFO, VT_RED "FileTpye[%d][%d]\n" VT_END, FileTpye, FILE_APP);


					if (DebugCheckFunc(DEBUG_3TH_COMPRESS_DOWNLOAD, DEBUG_2ND_TX_ENABLE))
						fw_dbgf(D_INFO, VT_GREEN "[CHANGE FILE NAME] %s, Rcu File Exist[%d]\n" VT_END, list->file_info[i].file_name, Ret);
				}
				//2016-11-15

				//semgrep


				sys_sleep(10);
			}
		}
		else
		{
			g_IRoSts->MhsRoRcuDlState[0] = DL_STATE_IDLE;
			g_IRoSts->MhsRoRcuDlState[1] = 0;					//0%

			if (DebugCheckFunc(DEBUG_3TH_COMPRESS_DOWNLOAD, DEBUG_2ND_TX_ENABLE))
				fw_dbgf(D_INFO, VT_RED "RCU No File 2\n" VT_END);

		}
	}

	return Ret;
}

void WRCS_C_DL_RCU_File_Check (void)
{
	ST_File_List *list = g_C_DL_RCU_File_List;
	int i=0;
	int res = 0;

	if (get_dir_name(SEARCH_MODE_RCU, g_IRoSts->Manufacture, 0, 0, list->dir_name) == ERR_SUCCESS)
	{
		if (is_empty_dir(FTP_ROOT_PATH, list->dir_name))
			get_dir_name(SEARCH_MODE_RCU, -1, 0, 0, list->dir_name);
		
		if (get_file_list_indir(list) == ERR_SUCCESS)
		{
			for (i=0; i<list->count; i++)
			{
				if ((res = C_DL_Remove_File_Tag(list->dir_name, &list->file_info[i])) >= 0)
				{
	//				list->file_info[i].type = res;

					if (res == FILE_TYPE_RCU_KERNEL)
					{
						snprintf(list->file_info[i].file_name, FILE_NAME_SIZE_MAX, "%s", KERNEL_FILE);
					}
					else if (res == FILE_TYPE_RCU_RFS)
					{
						snprintf(list->file_info[i].file_name, FILE_NAME_SIZE_MAX, "%s", RFS_FILE);
					}
					else if (res == FILE_TYPE_RCU_APP)
					{
						snprintf(list->file_info[i].file_name, FILE_NAME_SIZE_MAX, "%s", APP_FILE);
					}
					else if (res == FILE_TYPE_RCU_UBOOT)	//2015-07-13
					{
						snprintf(list->file_info[i].file_name, FILE_NAME_SIZE_MAX, "%s", UBOOT_FILE);
						sys_cp(DOWNLOAD_PATH, list->dir_name, UBOOT_FILE, 0);
					}

					if (DebugCheckFunc(DEBUG_3TH_COMPRESS_DOWNLOAD, DEBUG_2ND_TX_ENABLE))
						fw_dbgf(D_INFO, VT_GREEN "[CHANGE FILE NAME] %s\n" VT_END, list->file_info[i].file_name);
				}
			}
		}
	}
}

void WRCS_C_DL_RCU_Update (void)
{
	ST_APP_Update update_info = {0,};	//2016-08-16
	INT8U upgradable = FALSE;
	ST_File_List *list = g_C_DL_RCU_File_List;
	char strTemp[PATH_NAME_SIZE_MAX] = {0,};
	int i = 0;
	int type_idx = -1;
	
#if 0
	WriteEEprom(ResetCaseBp, FWDownReset);

	Set_GPIO( CPU_ON  , IO_LOW  );
	Set_GPIO( STM_TWD , IO_LOW  );		
	Set_GPIO( STM_TWCK, IO_HIGH );		
#endif

	update_info.file_name[FILE_UBOOT][0] = '\0';		//2015-07-13
	update_info.file_name[FILE_KERNEL][0] = '\0';
	update_info.file_name[FILE_RFS][0] = '\0';
	update_info.file_name[FILE_APP][0] = '\0';

	for (i=0; i<list->count; i++)
	{
		snprintf(strTemp, PATH_NAME_SIZE_MAX, "ftproot%s/%s", list->dir_name, list->file_info[i].file_name);
		if (DebugCheckFunc(DEBUG_3TH_COMPRESS_DOWNLOAD, DEBUG_2ND_TX_ENABLE))
			fw_dbgf(D_INFO, VT_YELLOW "[TARGET NAME] %s\n" VT_END, strTemp);

		switch (list->file_info[i].type)
		{
		case FILE_TYPE_RCU_UBOOT:		//2015-07-13
			type_idx = FILE_UBOOT;
			break;
		case FILE_TYPE_RCU_KERNEL:
			type_idx = FILE_KERNEL;
			break;
		case FILE_TYPE_RCU_RFS:
			type_idx = FILE_RFS;
			break;
		case FILE_TYPE_RCU_APP:
			type_idx = FILE_APP;
			g_IRoSts->C_DL_ResultSts.RoRcu.Application = C_DL_RESULT_COMPLETE;
			if (DebugCheckFunc(DEBUG_3TH_COMPRESS_DOWNLOAD, DEBUG_2ND_TX_ENABLE))
				fw_dbgf(D_INFO, VT_RED "[Set Result] RCU Complete\n" VT_END, list->dir_name);
			break;
		default:
			type_idx = -1;
			break;
		}
		
		if (type_idx != -1)
		{
			snprintf(update_info.file_name[type_idx], PATH_NAME_SIZE_MAX, "%s", strTemp);
			upgradable = TRUE;
		}
	}

	if (strcmp(update_info.file_name[FILE_TYPE_RCU_APP], "") == 0)
	{
		g_IRoSts->C_DL_ResultSts.RoRcu.Application = C_DL_RESULT_NOT_USE_FILE;
		if (DebugCheckFunc(DEBUG_3TH_COMPRESS_DOWNLOAD, DEBUG_2ND_TX_ENABLE))
			fw_dbgf(D_INFO, VT_RED "[Set Result] RCU File Not Found\n" VT_END, list->dir_name);
	}

	for (i=0; i<(Bp_C_DL_Result_End - Bp_C_DL_Result); i++)
	{
		WriteEEprom(Bp_C_DL_Result + i, (*((INT8U *)&g_IRoSts->C_DL_ResultSts + i) & 0xff));
	}

	WriteEEprom(Bp_BeginCompressedDownload, 0);
	WriteEEprom(Bp_C_DL_ROState, C_DL_STATE_INIT);
	WriteEEprom(Bp_C_DL_FwUpdateTime, 0);
	WriteEEprom(Bp_C_DL_FwUpdateTime + 1, 0);
	WriteEEprom(Bp_C_DL_FwUpdateTime + 2, 0);
	WriteEEprom(Bp_C_DL_FwUpdateTime + 3, 0);
	WriteEEprom(Bp_C_DL_FwUpdateTime + 4, 0);
	WriteEEprom(Bp_C_DL_StandByMode, 0);

	if (upgradable == TRUE)
	{
#if 0
		g_SysSts->AliveSendFlag = FALSE;
		g_SysSts->IOCheckFlag = FALSE;
		WriteEEprom(ResetCaseBp, FWDownReset);
		sys_sleep(1000);
		Set_GPIO( CPU_ON  , IO_LOW  );
		Set_GPIO( STM_TWD , IO_LOW  );		
		Set_GPIO( STM_TWCK, IO_HIGH );	
#endif
		CpuResetBuffSet(FWDownReset);
	
		update_info.is_reboot = 1;
		//WriteEEprom(ResetCaseBp, FWDownReset);
		//sys_sleep(1000);
		command( COMMAND_FIRMWARE_UPDATE, &update_info );
	}
}


ST_UpnodeBroadStr* Get_Topnode (void)
{
#if 1	//2016-07-28
	INT8U NullData[4] = {0,};
	INT8U TopNodeType = 0;

	ST_UpnodeBroadStr* ret = NULL;

	TopNodeRptCheck(NullData, &TopNodeType);
	if (TopNodeType == NP_ADDON_QEMHS_RCU) 
	{
		if (g_SysSts->BroadSts.AddOnBroadcastFirstRecvUpNodeFlag_QEMHS == TRUE)
		{
			fw_dbgf(D_INFO, VT_YELLOW "[TOP_NODE] iEMHS\n" VT_END);
			ret = g_QEiMHSBroadSts;
		}
		else
		{
			ret = NULL;
		}
	}
	else if (TopNodeType == NP_ADDON_QMHS_RCU) 
	{
		if (g_SysSts->BroadSts.AddOnBroadcastFirstRecvUpNodeFlag_QMHS == TRUE)
		{
			fw_dbgf(D_INFO, VT_YELLOW "[TOP_NODE] iMHS\n" VT_END);
			ret = g_QiMHSBroadSts;
		}
		else
		{
			ret = NULL;
		}
	}
#endif /* NEVER */


#ifdef NEVER	//2016-07-28
	ST_SubIDStr subID;
	ST_UpnodeBroadStr* ret = NULL;

	memcpy((INT8U *)&subID, (INT8U *)&g_SysSts->SysSubID, sizeof(ST_SubIDStr));
	SysSubid_Vaild_Check(&subID);

	if (subID.QEMHS == TOP_NODE_QEMHS)
	{
		if (g_SysSts->BroadSts.BroadcastFirstRecvUpNodeFlag_QEMHS == TRUE)
		{
			fw_dbgf(D_INFO, VT_YELLOW "[TOP_NODE] QEMHS\n" VT_END);
			ret = g_QEMHSBroadSts;
		}
		else
		{
			ret = NULL;
		}
	}
	else if (subID.QEMHS == TOP_NODE_QMHS)
	{
		if (g_SysSts->BroadSts.BroadcastFirstRecvUpNodeFlag_QMHS == TRUE)
		{
			fw_dbgf(D_INFO, VT_YELLOW "[TOP_NODE] QMHS\n" VT_END);
			ret = g_QMHSBroadSts;
		}
		else
		{
			ret = NULL;
		}
	}
#endif /* NEVER */

	return ret;
}

ST_UpnodeBroadStr* C_DL_Get_Upnode (INT8U *brID, INT8U *top_node_state, ST_DL_INFOR* info, INT8U *sid)
{
	ST_UpnodeBroadStr *ret = NULL;
	ST_SubIDStr subID;
	INT8U iMhsInx = 0;
	INT8U iShsInx = 0;
	INT8U iShsConnectFlag = FALSE;
	INT8U TopNodeType = 0;
	INT8U DstIp[4] = {0,};
	
	memcpy((INT8U *)&subID.Data, (INT8U *)sid, sizeof(ST_SubIDStr));
	SysSubid_Vaild_Check(&subID);
	iShsConnectFlag = iShsConnectCheck(&subID);
	
	// Top node == iSHS
	if (iShsConnectFlag == TRUE)		//iSHS Connect
	{
			 if ((subID.QSHS_QHUB_ID >= 1) && (subID.QSHS_QHUB_ID <= 3))  iShsInx = subID.QSHS_QHUB_ID - 1;
		else if ((subID.QSHS_QHUB_ID >= 9) && (subID.QSHS_QHUB_ID <= 11)) iShsInx = subID.QSHS_QHUB_ID - 9;

		iShsInx %= QSHS_QHUB_MAX;	
	
		if (DebugCheckFunc(DEBUG_3TH_COMPRESS_DOWNLOAD, DEBUG_2ND_TX_ENABLE))
			fw_dbgf(D_INFO, VT_YELLOW "Upnode == QiSHS[%d]\n" VT_END, iShsInx);

		ret = (ST_UpnodeBroadStr *)&g_QiSHSBroadSts[iShsInx];
		*brID = iShsInx;
	}
	// Top node == QiMHS
	else if (iShsConnectFlag == FALSE)//iMHS Connect
	{
		iMhsInx = subID.QSHS_QHUB_ID;
		if (DebugCheckFunc(DEBUG_3TH_COMPRESS_DOWNLOAD, DEBUG_2ND_TX_ENABLE))
			fw_dbgf(D_INFO, VT_YELLOW "Upnode == iMHS Br\n" VT_END, iMhsInx);
		ret = (ST_UpnodeBroadStr *)g_QiMHSBroadSts;
		*brID = iMhsInx;
	}
	// Top node == Unknown
	else
	{
		ret = NULL;
		if (DebugCheckFunc(DEBUG_3TH_COMPRESS_DOWNLOAD, DEBUG_2ND_TX_ENABLE))
			fw_dbgf(D_INFO, "Unknown Node!!\n");
	}

	TopNodeRptCheck(DstIp, &TopNodeType);
	
	// Top node == QEiMHS
	if (TopNodeType == NP_ADDON_QEMHS_RCU)
	{
		if (top_node_state != NULL)
		{
			*top_node_state = g_QEiMHSBroadSts->DownloadStateTopNode;
			if (DebugCheckFunc(DEBUG_3TH_COMPRESS_DOWNLOAD, DEBUG_2ND_TX_ENABLE))
				fw_dbgf(D_INFO, VT_YELLOW "Download State Top Node[EiMHS] = %d\n" VT_END, *top_node_state);
		}

		if (info != NULL)
			memcpy((INT8U *)info, (INT8U *)&g_QEiMHSBroadSts->DownloadInformation, sizeof(ST_DL_INFOR));
	}

	// Top node == QiMHS
	else
	{
		if (top_node_state != NULL)
		{
			*top_node_state = g_QiMHSBroadSts->DownloadStateTopNode;
			if (DebugCheckFunc(DEBUG_3TH_COMPRESS_DOWNLOAD, DEBUG_2ND_TX_ENABLE))
				fw_dbgf(D_INFO, VT_YELLOW "Download State Top Node[iMHS] = %d\n" VT_END, *top_node_state);
		}

		if (info != NULL)
			memcpy((INT8U *)info, (INT8U *)&g_QiMHSBroadSts->DownloadInformation, sizeof(ST_DL_INFOR));
	}

	return ret;
}

int WRCS_C_DL_Search_First_RCU (ST_UpnodeBroadStr* node, INT8U* brID)
{
	int ret = ERR_FAIL;
	int shift = 7;
	INT8U link_status_normal = 0;
	INT8U link_status_alarm = 0;
	INT8U tmp = 0;
	ST_ROLINKSTS *sts = (ST_ROLINKSTS *)&node->iRoLinkSts;

	if (*brID < 8)
	{
		link_status_normal = (INT8U)(*((INT8U *)sts + (*brID + 1)));
		link_status_alarm = (INT8U)(*((INT8U *)sts + (*brID + 9)));
	}
	else
	{
		ret = ERR_FAIL;
		shift = -1;
	}

	while (shift >= 0)
	{
		tmp = ((link_status_normal ^ link_status_alarm) >> shift) & 0x01;
		if (tmp == 1)
		{
			ret = (7 - shift);
			break;
		}

		shift--;
	}

	return ret;
}

INT8U WRCS_C_DL_Get_FTP_Server_IPAddr (INT8U target_mode, INT8U *target_node_sub_id, INT8U *destIP, INT8U firstRo)
{
	INT8U ret = FALSE;
#if 0	//2016-07-29 check?
	ST_UpnodeBroadStr *node = NULL;
	ST_SubIDStr subID, target_subID;
	NODE_PACKET_TYPE NodePacket;
	INT8U state = 0;

	memcpy((INT8U *)&subID, (INT8U *)&g_SysSts->SysSubID, sizeof(ST_SubIDStr));

	if (DebugCheckFunc(DEBUG_3TH_COMPRESS_DOWNLOAD, DEBUG_2ND_TX_ENABLE))
		fw_dbgf(D_INFO, VT_MAGENTA "[WRCS_C_DL] QRO Num. [%d], target mode=%d!!\n" VT_END, subID.QRO, target_mode);
	if (memcmp((INT8U *)subID.Data, target_node_sub_id, sizeof(subID.Data)) == 0)
	{
		if (DebugCheckFunc(DEBUG_3TH_COMPRESS_DOWNLOAD, DEBUG_2ND_TX_ENABLE))
			fw_dbgf(D_INFO, VT_MAGENTA "[WRCS_C_DL] SUB ID is mine.\n" VT_END);
		ret = FALSE;
		goto exit;
	}
	else if ((subID.QRO == firstRo) && (target_mode == TARGET_ALL_NODE))
	{
		INT8U brID = 0;
		ret = FALSE;

		memcpy((INT8U *)target_subID.Data, (INT8U *)target_node_sub_id, sizeof(ST_SubIDStr));

		if ((node = C_DL_Get_Upnode(&brID, NULL, NULL, (INT8U *)target_node_sub_id)) != NULL)
		{
			switch (node->DownloadStateBr.Branch[brID])
			{
			case C_DL_STATE_4:
			case C_DL_STATE_6:
			case C_DL_STATE_7:
			case C_DL_STATE_9:
				SubIDToIpInformation((ST_SubIDStr *)&target_subID, (INT8U *)destIP, COMM_SERIAL, &NodePacket);
				ret = TRUE;
				break;
			}
		}
	}
	else
	{
		if (subID.QSHS_QHUB != 0)
		{
			if (subID.QSHS_QHUB <= 0x0C)
			{
				// Top node == QSHS
				if (subID.QSHS_QHUB <= 8)
				{
					node = (ST_UpnodeBroadStr *)&g_QSHSBroadSts[subID.QSHS_QHUB_ID - 1];
					if (DebugCheckFunc(DEBUG_3TH_COMPRESS_DOWNLOAD, DEBUG_2ND_TX_ENABLE))
						fw_dbgf(D_INFO, VT_MAGENTA "[WRCS_C_DL] QSHS.\n" VT_END);
					state = node->DownloadStateBr.Branch[subID.QSHS_QHUB - 1];
				}

				// Top node == QHUB
				else
				{
					node = (ST_UpnodeBroadStr *)&g_QHUBBroadSts[subID.QSHS_QHUB_ID - 1];
					if (DebugCheckFunc(DEBUG_3TH_COMPRESS_DOWNLOAD, DEBUG_2ND_TX_ENABLE))
						fw_dbgf(D_INFO, VT_MAGENTA "[WRCS_C_DL] QHUB.\n" VT_END);
					state = node->DownloadStateBr.Branch[subID.QSHS_QHUB - 0x09];
				}
			}
			else
			{
				// unknown!!
			}
		}
		else if (subID.QMHS != 0)
		{
			// Top node == QMHS
			if (DebugCheckFunc(DEBUG_3TH_COMPRESS_DOWNLOAD, DEBUG_2ND_TX_ENABLE))
				fw_dbgf(D_INFO, VT_MAGENTA "[WRCS_C_DL] QMHS.\n" VT_END);
			node = (ST_UpnodeBroadStr *)g_QMHSBroadSts;

			state = node->DownloadStateBr.Branch[subID.QMHS - 1];
		}

		if (DebugCheckFunc(DEBUG_3TH_COMPRESS_DOWNLOAD, DEBUG_2ND_TX_ENABLE))
			fw_dbgf(D_INFO, VT_MAGENTA "BR STATE: [WRCS_C_DL] %d.\n" VT_END, state);

		switch (state)
		{
		case C_DL_STATE_4:
		case C_DL_STATE_6:
		case C_DL_STATE_7:
		case C_DL_STATE_9:
			if (target_mode != TARGET_ID)
			{
				if ((subID.Data[0] == target_node_sub_id[0]) && (subID.Data[1] == target_node_sub_id[1]))
				{
					target_subID.Data[0] = target_node_sub_id[0];
					target_subID.Data[1] = target_node_sub_id[1];
					target_subID.Data[2] = target_node_sub_id[2];
				}
				else
				{
					target_subID.Data[0] = subID.Data[0];
					target_subID.Data[1] = subID.Data[1];
					target_subID.Data[2] = firstRo;				// Master RO of this branch.
				}

				SubIDToIpInformation((ST_SubIDStr *)&target_subID, (INT8U *)destIP, COMM_SERIAL, &NodePacket);
				ret = TRUE;
			}
			else
			{
				ret = FALSE;
			}
			break;
		default:
			ret = FALSE;
			break;
		}
	}

exit:
#endif /* NEVER */
	return ret;
}

void WRCS_C_DL_Initialize (void)
{
	int i = 0;
	INT8U *p = NULL;

	if ((g_SysSts->DLSts.InternalDownLoadStep_AmpSiso >= INT_AMP_DL_START) &&
	    (g_SysSts->DLSts.InternalDownLoadStep_AmpSiso != INT_DL_WAIT) )
	{
		if (DebugCheckFunc(DEBUG_3TH_COMPRESS_DOWNLOAD, DEBUG_2ND_TX_ENABLE))
			fw_dbgf(D_INFO, VT_RED "CAN NOT CANCEL THE DOWNLOAD PROCESS NOW.\n" VT_END);
		return;
	}

	if (DebugCheckFunc(DEBUG_3TH_COMPRESS_DOWNLOAD, DEBUG_2ND_TX_ENABLE))
		fw_dbgf(D_INFO, VT_MAGENTA "Compressed Download Initialize...\n" VT_END);

	// Send initialize command to DTU
	if (g_IRoSts->DownloadDTU.Ctrl != C_DL_DTU_CMD_INIT)
		g_IRoSts->DownloadDTU.Ctrl = C_DL_DTU_CMD_STATE_INIT;

	// clear download results
	p = (INT8U *)&g_IRoSts->C_DL_ResultSts;
	for (i=0; i<sizeof(ST_C_DL_Result); i++)
	{
		if (*(p + i) != 0x00)
		{
			*(p + i) = 0x00;
			WriteEEprom(Bp_C_DL_Result + i, 0x00);
		}
	}

	if (g_IRoSts->DownloadStateRO != C_DL_STATE_INIT)
	{
		// Fw Update Time Clear 
		g_SysSts->BroadSts.FwUpDateTimeRecvFlag = FALSE;

		// Disable watchdog timers
		if (WRCS_C_DL_WDT_Is_Enabled(g_C_DL_WDT) == TRUE)
			WRCS_C_DL_WDT_Init(g_C_DL_WDT, FALSE);

		if (WRCS_C_DL_WDT_Is_Enabled(g_C_DL_WDT_ERR) == TRUE)
			WRCS_C_DL_WDT_Init(g_C_DL_WDT_ERR, FALSE);

		if (WRCS_C_DL_WDT_Is_Enabled(g_C_DL_WDT_DTU) == TRUE)
			WRCS_C_DL_WDT_Init(g_C_DL_WDT_DTU, FALSE);
	
		// remove total file if exists.
		if (access(DOWNLOAD_PATH "/" FIRMWARE_FILE, F_OK) == 0)
			remove(DOWNLOAD_PATH "/" FIRMWARE_FILE);

		// clear state
		WRCS_C_DL_Set_Download_State(C_DL_STATE_INIT);

		g_SysSts->DLSts.DownloadFlag.Data = FALSE;
		g_SysSts->DLSts.DownloadTimer = 0;
		g_SysSts->DLSts.InternalDownLoadStep_AmpSiso = INT_DL_WAIT;
		g_SysSts->DLSts.InternalDownLoadStep_AmpMimo = INT_DL_WAIT;
		g_SysSts->DLSts.InternalDownLoadStep_PSU = INT_DL_WAIT;
		g_SysSts->DLSts.InternalDownLoadStep_DtuSiso = INT_DL_WAIT;
		g_SysSts->DLSts.InternalDownLoadStep_DtuMimo = INT_DL_WAIT;
		g_SysSts->DLSts.FirstRoIndex = 0;
		g_IRoSts->DownloadProgressRO = 0;

		WriteEEprom(Bp_BeginCompressedDownload, 0);
		WriteEEprom(Bp_C_DL_ROState, C_DL_STATE_INIT);
		WriteEEprom(Bp_C_DL_FwUpdateTime, 0);
		WriteEEprom(Bp_C_DL_FwUpdateTime + 1, 0);
		WriteEEprom(Bp_C_DL_FwUpdateTime + 2, 0);
		WriteEEprom(Bp_C_DL_FwUpdateTime + 3, 0);
		WriteEEprom(Bp_C_DL_FwUpdateTime + 4, 0);
		WriteEEprom(Bp_C_DL_StandByMode, 0);
	}
}

void WRCS_C_DL_Routine (void)
{
	INT8U brID = 0;
	ST_UpnodeBroadStr *upnode = NULL;
	INT8U top_node_state = 0;
	ST_DL_INFOR dl_info;
	INT8U target = 0;
	int first_ro = 0;
	int i = 0;

	if ((upnode = C_DL_Get_Upnode((INT8U *)&brID, (INT8U *)&top_node_state, (ST_DL_INFOR *)&dl_info, (INT8U *)g_SysSts->SysSubID.Data)) == NULL)
	{
		// error
		return;
	}

	if (DebugCheckFunc(DEBUG_3TH_COMPRESS_DOWNLOAD, DEBUG_2ND_TX_ENABLE))
		fw_dbgf(D_INFO, "Brach ID: %d\n", brID);

	target = dl_info.DownloadTarget; 

	if (DebugCheckFunc(DEBUG_3TH_COMPRESS_DOWNLOAD, DEBUG_2ND_TX_ENABLE))
		fw_dbgf(D_INFO, "Download Target = %d\n", target);

	if (DebugCheckFunc(DEBUG_3TH_COMPRESS_DOWNLOAD, DEBUG_2ND_TX_ENABLE))
		fw_dbgf(D_INFO, VT_GREEN "QroInitIdSetSetp = %d\n" VT_END, g_SysSts->OduSts.QroInitIdSetSetp);

	if ((g_SysSts->DLSts.FwUpdateRestart == TRUE) &&
			(g_SysSts->OduSts.QroInitIdSetSetp == QRO_ID_INIT_SET_END))
	{
		g_SysSts->DLSts.FwUpdateRestart = FALSE;
		g_IRoSts->DownloadProgressRO = 100;

		WRCS_C_DL_RCU_File_Check();
		WRCS_C_DL_DTU_Update();
		g_IRoSts->C_DL_ResultSts.DLTime[0] = ReadEEprom(Bp_C_DL_FwUpdateTime);
		g_IRoSts->C_DL_ResultSts.DLTime[1] = ReadEEprom(Bp_C_DL_FwUpdateTime + 1);
		g_IRoSts->C_DL_ResultSts.DLTime[2] = ReadEEprom(Bp_C_DL_FwUpdateTime + 2);
		g_IRoSts->C_DL_ResultSts.DLTime[3] = ReadEEprom(Bp_C_DL_FwUpdateTime + 3);
		g_IRoSts->C_DL_ResultSts.DLTime[4] = ReadEEprom(Bp_C_DL_FwUpdateTime + 4);
		g_IRoSts->C_DL_ResultSts.DLTime[5] = 0;

		if (g_SysSts->DLSts.InternalDownLoadStep_AmpSiso == INT_DL_WAIT)
		{
			// set Internal Download, Amp Download Start
			g_SysSts->DLSts.InternalDownLoadStep_AmpSiso = INT_FW_UPDATE_TIME_CHECK;
		}
	}

	if (top_node_state == C_DL_STATE_2)
	{
		// Stop event report
		INT8U SubID[3] = {0,};
		INT8U DstIp[4] = {0,};

		memcpy ((INT8U *)SubID, (INT8U *)dl_info.SubID, sizeof(ST_SubIDStr));
		if (DebugCheckFunc(DEBUG_3TH_COMPRESS_DOWNLOAD, DEBUG_2ND_TX_ENABLE))
			fw_dbgf(D_INFO, "Download Information(SUB ID) = [%02x][%02x][%02x]\n", SubID[0], SubID[1], SubID[2]);

		if ((first_ro = WRCS_C_DL_Search_First_RCU (upnode, &brID)) == -1)
		{
			first_ro = 0;
			if (DebugCheckFunc(DEBUG_3TH_COMPRESS_DOWNLOAD, DEBUG_2ND_TX_ENABLE))
				fw_dbgf(D_INFO, VT_GREEN "First RCU Not Found. Force set to = [%d]\n" VT_END, first_ro);
		}
		else
		{
			if (DebugCheckFunc(DEBUG_3TH_COMPRESS_DOWNLOAD, DEBUG_2ND_TX_ENABLE))
				fw_dbgf(D_INFO, VT_GREEN "First RCU Number = [%d]\n" VT_END, first_ro);
		}
		g_SysSts->DLSts.FirstRoIndex = first_ro;

		if (WRCS_C_DL_Get_FTP_Server_IPAddr(target, (INT8U *)SubID, (INT8U *)DstIp, (INT8U)first_ro) == TRUE)
		{
			if (g_IRoSts->DownloadStateRO == C_DL_STATE_INIT)
			{
				// FTP get
				ST_FTPGet_Info FTPGet_Info = { ""             , 
				                               DOWNLOAD_PATH  ,
				                               FIRMWARE_FILE  ,
				                               REMOTE_ZIP_PATH,
				                               FIRMWARE_FILE   };

				snprintf(FTPGet_Info.ipaddress, sizeof(FTPGet_Info.ipaddress), "%d.%d.%d.%d", DstIp[0], DstIp[1], DstIp[2], DstIp[3]);	//semgrep	sprintf(FTPGet_Info.ipaddress, "%d.%d.%d.%d", DstIp[0], DstIp[1], DstIp[2], DstIp[3]);
				if (DebugCheckFunc(DEBUG_3TH_COMPRESS_DOWNLOAD, DEBUG_2ND_TX_ENABLE))
					fw_dbgf(D_INFO, VT_YELLOW "[FTP Get] Dest IP: %s\n" VT_END, FTPGet_Info.ipaddress);
				command( COMMAND_FTPGET, &FTPGet_Info );

				// STATE: connect to FTP server and receive zip file
				WRCS_C_DL_Set_Download_State(C_DL_STATE_5);

				for (i=0; i< sizeof(ST_C_DL_Result); i++)
				{
					*((INT8U *)&g_IRoSts->C_DL_ResultSts + i) = 0x00;
					WriteEEprom(Bp_C_DL_Result + i, 0x00);
				}
			}
		}
	}
	else if ((top_node_state == C_DL_STATE_1) &&
			(g_IRoSts->DownloadStateRO > C_DL_STATE_1))
	{
		if (target != TARGET_ID)
		{
			if (((target == TARGET_ALL_NODE) ||
					((target == TARGET_BRANCH) && memcmp(dl_info.SubID, g_SysSts->SysSubID.Data, 2) == 0)) &&
					(memcmp(dl_info.SubID, g_SysSts->SysSubID.Data, 3) != 0))
			{
				// remove total file if exists.
				if (access(DOWNLOAD_PATH "/" FIRMWARE_FILE, F_OK) == 0)
					remove(DOWNLOAD_PATH "/" FIRMWARE_FILE);

				// update download state
				WRCS_C_DL_Set_Download_State(C_DL_STATE_0);

				// ensure DTU command and RO Upgrade Progress
				g_IRoSts->DownloadDTU.Ctrl = C_DL_DTU_CMD_STATE_INIT;
				g_IRoSts->DownloadProgressRO = 0;

				// clear download results
				for (i=0; i< sizeof(ST_C_DL_Result); i++)
				{
					*((INT8U *)&g_IRoSts->C_DL_ResultSts + i) = 0x00;
					WriteEEprom(Bp_C_DL_Result + i, 0x00);
				}

				// Fw Update Time Clear 
				g_SysSts->BroadSts.FwUpDateTimeRecvFlag = FALSE;

				g_SysSts->DLSts.InternalDownLoadStep_AmpSiso = INT_DL_WAIT;
				g_SysSts->DLSts.InternalDownLoadStep_AmpMimo = INT_DL_WAIT;			//Mimos
				g_SysSts->DLSts.InternalDownLoadStep_PSU = INT_DL_WAIT;
				g_SysSts->DLSts.InternalDownLoadStep_DtuSiso = INT_DL_WAIT;
				g_SysSts->DLSts.InternalDownLoadStep_DtuMimo = INT_DL_WAIT;

				WriteEEprom(Bp_BeginCompressedDownload, 0);
				WriteEEprom(Bp_C_DL_ROState, C_DL_STATE_INIT);
				WriteEEprom(Bp_C_DL_FwUpdateTime, 0);
				WriteEEprom(Bp_C_DL_FwUpdateTime + 1, 0);
				WriteEEprom(Bp_C_DL_FwUpdateTime + 2, 0);
				WriteEEprom(Bp_C_DL_FwUpdateTime + 3, 0);
				WriteEEprom(Bp_C_DL_FwUpdateTime + 4, 0);
				WriteEEprom(Bp_C_DL_StandByMode, 0);
			}
		}
	}
	else if ((top_node_state == C_DL_STATE_INIT) && (target != TARGET_ID))
	{
//		WRCS_C_DL_Set_Download_State(C_DL_STATE_INIT);
//		g_IRoSts->DownloadDTU.Ctrl = C_DL_DTU_CMD_INIT;
////		g_IRoSts->DownloadProgressRO = 0;
	}
	else if (top_node_state == C_DL_STATE_CANCEL)
	{
		WRCS_C_DL_Initialize();
	}

	//2016-07-28 check? DTU Siso/Mimo
	//2016-07-28 lew

	if (GetiRoRcuType() == __MiBOS_IRO_MIMO)
	{
		if ( (g_IRoSts->DownloadDTU.Ctrl == C_DL_DTU_CMD_STATE_INIT) &&
			 	(g_IRoSts->DownloadDTU.State[DTU_SISO] == C_DL_DTU_ST_INIT) && 
			 	(g_IRoSts->DownloadDTU.State[DTU_MIMO] == C_DL_DTU_ST_INIT) && 
			 	(g_SysSts->OduSts.Odu_FirstRecive[DTU_MIMO] == TRUE) &&			
			 	(g_SysSts->OduSts.Odu_FirstRecive[DTU_SISO] == TRUE) )			
		{
			g_IRoSts->DownloadDTU.Ctrl = C_DL_DTU_CMD_INIT;
		}
	}
	else	//Siso Type
	{
		if ( (g_IRoSts->DownloadDTU.Ctrl == C_DL_DTU_CMD_STATE_INIT) &&
			 	(g_IRoSts->DownloadDTU.State[DTU_SISO] == C_DL_DTU_ST_INIT) && 
			 	(g_SysSts->OduSts.Odu_FirstRecive[DTU_SISO] == TRUE) )			
		{
			g_IRoSts->DownloadDTU.Ctrl = C_DL_DTU_CMD_INIT;
		}
	}
	

}

#define RCU_FILE_NAME_LEN		15
#define MOD_FILE_NAME_LEN		20
//int C_DL_Remove_File_Tag (char* path, char* file_name)
int C_DL_Remove_File_Tag (char* path, ST_File_Information* file_info)
{
	int fd = 0;
	int file_size = 0;
	int available_data_size = 0;
	char compare_buf[RCU_SUFFIX_TAG_SIZE + 1] = {0,};
	char *buf = NULL;
	char input_file_name[PATH_NAME_SIZE_MAX] = {0,};
	char output_file_name[PATH_NAME_SIZE_MAX] = {0,};
	int ret = ERR_FAIL;
	char *file_name = NULL;
	int file_name_len = 0;

	if (path == NULL || file_info == NULL)
		return ERR_FAIL;

	file_name = (char *)file_info->file_name;
	file_name_len = strlen(file_name);

	if (strstr(path, DOWNLOAD_RCUZIP_UNZIP_PATH) == NULL)
	snprintf(input_file_name, sizeof(input_file_name), FTP_ROOT_PATH "%s/%s", path, file_name);	//semgrep	sprintf(input_file_name, FTP_ROOT_PATH "%s/%s", path, file_name);
	else
		snprintf(input_file_name, sizeof(input_file_name), "%s/%s", path, file_name);	//semgrep	sprintf(input_file_name, "%s/%s", path, file_name);

	if (DebugCheckFunc(DEBUG_3TH_COMPRESS_DOWNLOAD, DEBUG_2ND_TX_ENABLE))
		fw_dbgf(D_INFO, VT_YELLOW "[INPUT FILE] %s\n" VT_END, input_file_name);

	if (file_name_len == RCU_FILE_NAME_LEN)
	{
	/* file open */
	if ((fd = open(input_file_name, O_RDONLY, 0644)) == -1)
	{
		// error.
		if (DebugCheckFunc(DEBUG_3TH_COMPRESS_DOWNLOAD, DEBUG_2ND_TX_ENABLE))
			fw_dbgf(D_INFO, VT_RED "[ERROR] %s\n" VT_END, strerror(errno));
		goto exit;
	}

	file_size = get_file_size(fd);

		/* read prefix tag and compare */
		if (read(fd, compare_buf, RCU_PREFIX_TAG_SIZE) == RCU_PREFIX_TAG_SIZE)
		{
			if (DebugCheckFunc(DEBUG_3TH_COMPRESS_DOWNLOAD, DEBUG_2ND_TX_ENABLE))
				fw_dbgf(D_INFO, VT_YELLOW "[PREFIX] %s\n" VT_END, compare_buf);

			//2015-07-13
			if (memcmp(compare_buf, DownloadFirstTagText_Bootstrap, RCU_PREFIX_TAG_SIZE) == 0)
			{
				// BOOTSTRAP
				//if (strstr(path, DOWNLOAD_RCUZIP_UNZIP_PATH) == NULL)
				//	sprintf(output_file_name, FTP_ROOT_PATH "%s/%s", path, BOOTSTRAP_FILE);
				//else
					snprintf(output_file_name, sizeof(output_file_name), "%s/%s", DOWNLOAD_PATH, BOOTSTRAP_FILE);	//semgrep	sprintf(output_file_name, "%s/%s", DOWNLOAD_PATH, BOOTSTRAP_FILE);

				if (DebugCheckFunc(DEBUG_3TH_COMPRESS_DOWNLOAD, DEBUG_2ND_TX_ENABLE))
					fw_dbgf(D_INFO, VT_YELLOW "[OUTPUT FILE] %s\n" VT_END, output_file_name);

				file_info->type = FILE_TYPE_RCU_BOOTSTRAP;
			}
			else if (memcmp(compare_buf, DownloadFirstTagText_UBoot, RCU_PREFIX_TAG_SIZE) == 0)
			{
				// U-BOOT
				//if (strstr(path, DOWNLOAD_RCUZIP_UNZIP_PATH) == NULL)
				//	sprintf(output_file_name, FTP_ROOT_PATH "%s/%s", path, UBOOT_FILE);
				//else
					snprintf(output_file_name, sizeof(output_file_name), "%s/%s", DOWNLOAD_PATH, UBOOT_FILE);	//semgrep	sprintf(output_file_name, "%s/%s", DOWNLOAD_PATH, UBOOT_FILE);

				if (DebugCheckFunc(DEBUG_3TH_COMPRESS_DOWNLOAD, DEBUG_2ND_TX_ENABLE))
					fw_dbgf(D_INFO, VT_YELLOW "[OUTPUT FILE] %s\n" VT_END, output_file_name);

				file_info->type = FILE_TYPE_RCU_UBOOT;
			}
			else if (memcmp(compare_buf, DownloadFirstTagText_Kernel, RCU_PREFIX_TAG_SIZE) == 0)
			{
				// KERNEL
				//if (strstr(path, DOWNLOAD_RCUZIP_UNZIP_PATH) == NULL)
				//	sprintf(output_file_name, FTP_ROOT_PATH "%s/%s", path, KERNEL_FILE);
				//else
					snprintf(output_file_name, sizeof(output_file_name), "%s/%s", DOWNLOAD_PATH, KERNEL_FILE);	//semgrep	sprintf(output_file_name, "%s/%s", DOWNLOAD_PATH, KERNEL_FILE);

				if (DebugCheckFunc(DEBUG_3TH_COMPRESS_DOWNLOAD, DEBUG_2ND_TX_ENABLE))
					fw_dbgf(D_INFO, VT_YELLOW "[OUTPUT FILE] %s\n" VT_END, output_file_name);

				file_info->type = FILE_TYPE_RCU_KERNEL;
			}
			else if (memcmp(compare_buf, DownloadFirstTagText_Root, RCU_PREFIX_TAG_SIZE) == 0)
			{
				// RFS
				//if (strstr(path, DOWNLOAD_RCUZIP_UNZIP_PATH) == NULL)
				//	sprintf(output_file_name, FTP_ROOT_PATH "%s/%s", path, RFS_FILE);
				//else
					snprintf(output_file_name, sizeof(output_file_name), "%s/%s", DOWNLOAD_PATH, RFS_FILE);	//semgrep	sprintf(output_file_name, "%s/%s", DOWNLOAD_PATH, RFS_FILE);

				if (DebugCheckFunc(DEBUG_3TH_COMPRESS_DOWNLOAD, DEBUG_2ND_TX_ENABLE))
					fw_dbgf(D_INFO, VT_YELLOW "[OUTPUT FILE] %s\n" VT_END, output_file_name);

				file_info->type = FILE_TYPE_RCU_RFS;
			}
			else if (memcmp(compare_buf, DownloadFirstTagText_App, RCU_PREFIX_TAG_SIZE) == 0)
			{
				// APP
				//if (strstr(path, DOWNLOAD_PATH) == NULL)
				//	sprintf(output_file_name, "%s/%s", path, APP_FILE);
				//else
					snprintf(output_file_name, sizeof(output_file_name), "%s/%s", DOWNLOAD_PATH, APP_FILE);	//semgrep	sprintf(output_file_name, "%s/%s", DOWNLOAD_PATH, APP_FILE);

				if (DebugCheckFunc(DEBUG_3TH_COMPRESS_DOWNLOAD, DEBUG_2ND_TX_ENABLE))
					fw_dbgf(D_INFO, VT_BLUE "[OUTPUT FILE] %s\n" VT_END, output_file_name);

				file_info->type = FILE_TYPE_RCU_APP;
			}
			else
			{
				//2015-07-13
				if (strncmp(file_name, BOOTSTRAP_FILE, strlen(BOOTSTRAP_FILE)) == 0)
				{
					// U-BOOT
					//if (strstr(path, DOWNLOAD_RCUZIP_UNZIP_PATH) == NULL)
					//	sprintf(output_file_name, FTP_ROOT_PATH "%s/%s", path, BOOTSTRAP_FILE);
					//else
						snprintf(output_file_name, sizeof(output_file_name), "%s/%s", DOWNLOAD_PATH, BOOTSTRAP_FILE);	//semgrep	sprintf(output_file_name, "%s/%s", DOWNLOAD_PATH, BOOTSTRAP_FILE);

					if (DebugCheckFunc(DEBUG_3TH_COMPRESS_DOWNLOAD, DEBUG_2ND_TX_ENABLE))
						fw_dbgf(D_INFO, VT_YELLOW "[OUTPUT FILE] %s\n" VT_END, output_file_name);

					file_info->type = FILE_TYPE_RCU_BOOTSTRAP;
				}
				else if (strncmp(file_name, UBOOT_FILE, strlen(UBOOT_FILE)) == 0)
				{
					// U-BOOT
					//if (strstr(path, DOWNLOAD_RCUZIP_UNZIP_PATH) == NULL)
					//	sprintf(output_file_name, FTP_ROOT_PATH "%s/%s", path, UBOOT_FILE);
					//else
						snprintf(output_file_name, sizeof(output_file_name), "%s/%s", DOWNLOAD_PATH, UBOOT_FILE);	//semgrep	sprintf(output_file_name, "%s/%s", DOWNLOAD_PATH, UBOOT_FILE);

					if (DebugCheckFunc(DEBUG_3TH_COMPRESS_DOWNLOAD, DEBUG_2ND_TX_ENABLE))
						fw_dbgf(D_INFO, VT_YELLOW "[OUTPUT FILE] %s\n" VT_END, output_file_name);

					file_info->type = FILE_TYPE_RCU_UBOOT;
				}
				else if (strncmp(file_name, KERNEL_FILE, strlen(KERNEL_FILE)) == 0)
				{
					// KERNEL
					//if (strstr(path, DOWNLOAD_RCUZIP_UNZIP_PATH) == NULL)
					//	sprintf(output_file_name, FTP_ROOT_PATH "%s/%s", path, KERNEL_FILE);
					//else
						snprintf(output_file_name, sizeof(output_file_name), "%s/%s", DOWNLOAD_PATH, KERNEL_FILE);	//semgrep	sprintf(output_file_name, "%s/%s", DOWNLOAD_PATH, KERNEL_FILE);

					if (DebugCheckFunc(DEBUG_3TH_COMPRESS_DOWNLOAD, DEBUG_2ND_TX_ENABLE))
						fw_dbgf(D_INFO, VT_YELLOW "[OUTPUT FILE] %s\n" VT_END, output_file_name);

					file_info->type = FILE_TYPE_RCU_KERNEL;
				}
				else if (strncmp(file_name, RFS_FILE, strlen(RFS_FILE)) == 0)
				{
					// RFS
					//if (strstr(path, DOWNLOAD_RCUZIP_UNZIP_PATH) == NULL)
					//	sprintf(output_file_name, FTP_ROOT_PATH "%s/%s", path, RFS_FILE);
					//else
						snprintf(output_file_name, sizeof(output_file_name), "%s/%s", DOWNLOAD_PATH, RFS_FILE);	//semgrep	sprintf(output_file_name, "%s/%s", DOWNLOAD_PATH, RFS_FILE);

					if (DebugCheckFunc(DEBUG_3TH_COMPRESS_DOWNLOAD, DEBUG_2ND_TX_ENABLE))
						fw_dbgf(D_INFO, VT_YELLOW "[OUTPUT FILE] %s\n" VT_END, output_file_name);

					file_info->type = FILE_TYPE_RCU_RFS;
				}
				else if (strncmp(file_name, APP_FILE, strlen(APP_FILE)) == 0)
				{
					// APP
					//if (strstr(path, DOWNLOAD_PATH) == NULL)
					//	sprintf(output_file_name, "%s/%s", path, APP_FILE);
					//else
						snprintf(output_file_name, sizeof(output_file_name), "%s/%s", DOWNLOAD_PATH, APP_FILE);	//semgrep	sprintf(output_file_name, "%s/%s", DOWNLOAD_PATH, APP_FILE);

					if (DebugCheckFunc(DEBUG_3TH_COMPRESS_DOWNLOAD, DEBUG_2ND_TX_ENABLE))
						fw_dbgf(D_INFO, VT_BLUE "[OUTPUT FILE] %s\n" VT_END, output_file_name);

					file_info->type = FILE_TYPE_RCU_APP;
				}
				else
				{
					// unknown
					if (DebugCheckFunc(DEBUG_3TH_COMPRESS_DOWNLOAD, DEBUG_2ND_TX_ENABLE))
						fw_dbgf(D_INFO, VT_RED "[PREFIX] Not matched.\n" VT_END, strerror(errno));

					ret = ERR_FAIL;
				}

				goto exit__0;
			}
		}
		else
		{
			// read error
			if (DebugCheckFunc(DEBUG_3TH_COMPRESS_DOWNLOAD, DEBUG_2ND_TX_ENABLE))
				fw_dbgf(D_INFO, VT_RED "[ERROR] %s\n" VT_END, strerror(errno));
			ret = ERR_FAIL;
			goto exit__0;
		}

		/* read suffix tag and compare */
	lseek(fd, file_size - RCU_SUFFIX_TAG_SIZE, SEEK_SET);
	if (read(fd, compare_buf, RCU_SUFFIX_TAG_SIZE) == RCU_SUFFIX_TAG_SIZE)
	{
		if (DebugCheckFunc(DEBUG_3TH_COMPRESS_DOWNLOAD, DEBUG_2ND_TX_ENABLE))
			fw_dbgf(D_INFO, VT_YELLOW "[SUFFIX] %s\n" VT_END, compare_buf);
		if (memcmp(compare_buf, file_name, RCU_SUFFIX_TAG_SIZE) != 0)
		{
			// error.
			if (DebugCheckFunc(DEBUG_3TH_COMPRESS_DOWNLOAD, DEBUG_2ND_TX_ENABLE))
				fw_dbgf(D_INFO, VT_RED "[SUFFIX] Not matched.\n" VT_END, strerror(errno));
			ret = ERR_FAIL;
			goto exit__0;
		}
	}
	else
	{
		// error.
		if (DebugCheckFunc(DEBUG_3TH_COMPRESS_DOWNLOAD, DEBUG_2ND_TX_ENABLE))
			fw_dbgf(D_INFO, VT_RED "[ERROR] %s\n" VT_END, strerror(errno));
		ret = ERR_FAIL;
		goto exit__0;
	}

	/* read available data and write to file */
	available_data_size = file_size - RCU_PREFIX_TAG_SIZE - RCU_SUFFIX_TAG_SIZE;
	if (available_data_size <= 0)
	{
		ret = ERR_FAIL;
		goto exit__0;
	}

	buf = (char *)tk_calloc_checked( (size_t)available_data_size, sizeof(char) );	//semgrep	buf = TK_ALLOC_SAFE( char, available_data_size );
	if (buf == NULL)
	{
		ret = ERR_FAIL;
		goto exit__0;
	}
	lseek(fd, RCU_PREFIX_TAG_SIZE, SEEK_SET);			// rewind file pointer
	if (read(fd, buf, available_data_size) != available_data_size)
	{
		// error.
		if (DebugCheckFunc(DEBUG_3TH_COMPRESS_DOWNLOAD, DEBUG_2ND_TX_ENABLE))
			fw_dbgf(D_INFO, VT_RED "[ERROR] %s\n" VT_END, strerror(errno));
		ret = ERR_FAIL;
		goto exit__0;
	}

	/* close file descriptor and reopen */
	close(fd);

	if ((fd = open(output_file_name, O_WRONLY | O_CREAT)) == -1)
	{
		// error.
		if (DebugCheckFunc(DEBUG_3TH_COMPRESS_DOWNLOAD, DEBUG_2ND_TX_ENABLE))
			fw_dbgf(D_INFO, VT_RED "[ERROR] %s\n" VT_END, strerror(errno));
		ret = ERR_FAIL;
		goto exit;
	}

	if (write(fd, buf, available_data_size) != available_data_size)
	{
		if (DebugCheckFunc(DEBUG_3TH_COMPRESS_DOWNLOAD, DEBUG_2ND_TX_ENABLE))
			fw_dbgf(D_INFO, VT_RED "[ERROR] %s\n" VT_END, strerror(errno));
		ret = ERR_FAIL;
		goto exit__0;
	}

	fsync(fd);	// flushing!!

	if (remove(input_file_name) == -1)
	{
		if (DebugCheckFunc(DEBUG_3TH_COMPRESS_DOWNLOAD, DEBUG_2ND_TX_ENABLE))
			fw_dbgf(D_INFO, VT_RED "[ERROR] %s\n" VT_END, strerror(errno));
		ret = ERR_FAIL;
	}
	else
	{
		if (DebugCheckFunc(DEBUG_3TH_COMPRESS_DOWNLOAD, DEBUG_2ND_TX_ENABLE))
			fw_dbgf(D_INFO, VT_YELLOW "[REMOVE SUCCESS] %s\n" VT_END, input_file_name);

			ret = ERR_SUCCESS;
		}

		free(buf);
	}
	else
	{
		// DTU
		if ((strncmp(&file_name[7], "DTU", 3) == 0) ||
				(strncmp(&file_name[7], "DF1", 3) == 0) ||
				(strncmp(&file_name[7], "DF2", 3) == 0))
		{
			file_info->type = FILE_TYPE_DTU;
		}

		// AMP
		else if (strncmp(&file_name[7], "CLP", 3) == 0)
		{
			file_info->type = FILE_TYPE_AMP;
			file_info->amp_type = PAU_2G_LTE08_S_INX;
		}
		else if (strncmp(&file_name[7], "LAP", 3) == 0)
		{
			file_info->type = FILE_TYPE_AMP;
			file_info->amp_type = PAU_LTE18_S_INX;
		}
		else if (strncmp(&file_name[7], "WLE", 3) == 0)
		{
			file_info->type = FILE_TYPE_AMP;
			file_info->amp_type = PAU_WLTE21_S_INX;
		}
		else if (strncmp(&file_name[7], "ELA", 3) == 0)
		{
			file_info->type = FILE_TYPE_AMP;
			file_info->amp_type = PAU_LTE26_S_INX;
		}

		// PSU
		else if (strncmp(&file_name[7], "PSU", 3) == 0)
		{
			file_info->type = FILE_TYPE_PSU;
			file_info->amp_type = C_DL_MDL_PSU_INX;
		}
		else
		{
			file_info->type = FILE_TYPE_UNKNOWN;
		}

		if (file_info->type != FILE_TYPE_UNKNOWN)
		{
			if ((ret = getMfrName(GET_NAME_TYPE_MFR, &file_name[0])) != ERR_FAIL)
			{
				file_info->mfr = ret;

				if (file_info->type == FILE_TYPE_AMP)
				{
					if ((ret = getMfrName(GET_NAME_TYPE_AMP_MFR, &file_name[5])) != ERR_FAIL)
						file_info->mod_mfr = ret;
					else
						file_info->type = FILE_TYPE_UNKNOWN;
				}
				else
				{
					if ((ret = getMfrName(GET_NAME_TYPE_OTHERS, &file_name[5])) != ERR_FAIL)
						file_info->mod_mfr = ret;
					else if (file_info->type != FILE_TYPE_DTU)
						file_info->type = FILE_TYPE_UNKNOWN;
				}
			}
			else
			{
				file_info->type = FILE_TYPE_UNKNOWN;
			}
		}
		else
		{
			ret = ERR_FAIL;
		}
	}

exit__0:
	close(fd);

exit:
	return ret;
}

int getMfrName (int get_name_type, char *text)
{
	int ret = ERR_FAIL;
	int i = 0;

	if (get_name_type == GET_NAME_TYPE_AMP_MFR)
	{
		const char *amp_mfr_str_list[] = {
			"NULL", "GS", "RM", "SW", "PT",
			"TS", "WE", "CO", "RH", "HS",
			"RI", "ED", "PW", "ST", "SU",
			"NC", "KR", "NW", "END"
		};

		for (i=0;;i++)
		{
			if (strcmp(amp_mfr_str_list[i], "END") == 0)
				break;

			if (strncmp(text, amp_mfr_str_list[i], 2) == 0)
			{
				ret = i;
				break;
			}
		}
	}
	else
	{
		const char *mfr_str_list[] = {
			"KS", "SW", "ST", "AT", "AP", "ET",
			"CA", "FD", "HK", "HT", "CS", "GS",
			"TL", "GI", "AI", "RW", "HF", "GT",
			"BT", "LT", "UF", "HE", "END"
		};

		for (i=0;;i++)
		{
			if (strcmp(mfr_str_list[i], "END") == 0)
				break;

			if (strncmp(text, mfr_str_list[i], 2) == 0)
			{
				ret = i;
				break;
			}
		}
	}

	return ret;
}

void C_DL_Save_FwUpdateTime (void)
{
	// nosemgrep: kisa.kisa-c-null-dereference
	ST_UpnodeBroadStr *topnode = Get_Topnode();

	if (topnode != NULL)
	{
		if (g_SysSts->BroadSts.FwUpDateTimeRecvFlag == TRUE)
		{
			INT8U time[6] = {0,};
			int i=0;

			if (memcmp((INT8U *)time, (INT8U *)&topnode->FW_Update_Time, 5) != 0)
			{
				g_SysSts->DLSts.StandByMode = TRUE;
				WriteEEprom(Bp_C_DL_StandByMode, 1);
				memcpy((INT8U *)time, (INT8U *)&topnode->FW_Update_Time, 5);
				time[5] = 0;
			}
			else
			{
				g_SysSts->DLSts.StandByMode = FALSE;
				WriteEEprom(Bp_C_DL_StandByMode, 0);
			}

			for (i=0; i<5; i++)
			{
				g_IRoSts->C_DL_ResultSts.DLTime[i] = time[i];
				WriteEEprom(Bp_C_DL_FwUpdateTime + i, time[i]);
			}
		}
		else
		{
			g_SysSts->DLSts.StandByMode = FALSE;
			WriteEEprom(Bp_C_DL_StandByMode, 0);
		}

		if (DebugCheckFunc(DEBUG_3TH_COMPRESS_DOWNLOAD, DEBUG_2ND_TX_ENABLE))
			fw_dbgf(D_INFO, VT_YELLOW "[SET] Stand by mode = %d\n" VT_END, g_SysSts->DLSts.StandByMode);
	}
}

INT8U C_DL_Get_FwUpdateTime ( void )
{
	INT8U Ret = FALSE;
	time_t Update_Time, Now_Time;
	struct tm  Update_sTime;
	struct tm  Now_sTime;
 	double TimeGap = 0;
	// nosemgrep: kisa.kisa-c-null-dereference
	ST_UpnodeBroadStr *topnode = Get_Topnode();

	if (topnode == NULL || g_SysSts == NULL || g_IRoSts == NULL)
	{
		Ret = FALSE;
		goto __finally;
	}

//		fw_dbgf(D_INFO, VT_CYAN "g_SysSts->BroadSts.FwUpDateTimeRecvFlag = %d\n" VT_END, g_SysSts->BroadSts.FwUpDateTimeRecvFlag);
//		fw_dbgf(D_INFO, VT_CYAN "Stanbymode = %d\n" VT_END, g_SysSts->DLSts.StandByMode);
	if (g_SysSts->DLSts.StandByMode == TRUE)
	{
		ST_FW_UPDATE_SYSTIME *t = (ST_FW_UPDATE_SYSTIME *)g_IRoSts->C_DL_ResultSts.DLTime;

		Update_sTime.tm_year   = (2000 - 1900) + t->Year;	// 1900year start
		if (t->Month > 0)
			Update_sTime.tm_mon    = t->Month -1;			// Month 0 Start
		else
			Update_sTime.tm_mon    = 0;    
		Update_sTime.tm_mday   = t->Day;
		Update_sTime.tm_hour   = t->Hour;
		Update_sTime.tm_min    = t->Minute;
		Update_sTime.tm_sec    = 0;
		Update_sTime.tm_isdst  = 0;							// Summer Timer Not Use

		Now_sTime.tm_year   = (2000 - 1900) + topnode->Systemdatetime.Year;	// 1900year start
		if (topnode->Systemdatetime.Month > 0)
			Now_sTime.tm_mon    = topnode->Systemdatetime.Month -1;         	// Month 0 Start
		else
			Now_sTime.tm_mon    = 0;    
		Now_sTime.tm_mday   = topnode->Systemdatetime.Day;
		Now_sTime.tm_hour   = topnode->Systemdatetime.Hour;
		Now_sTime.tm_min    = topnode->Systemdatetime.Minute;
		Now_sTime.tm_sec    = topnode->Systemdatetime.Second;
		Now_sTime.tm_isdst  = 0;											// Summer Timer Not Use

		Update_Time = mktime(&Update_sTime);
		Now_Time = mktime(&Now_sTime);
		TimeGap  = difftime(Now_Time, Update_Time);

		if (DebugCheckFunc(DEBUG_3TH_COMPRESS_DOWNLOAD, DEBUG_2ND_TX_ENABLE))
			fw_dbgf(D_INFO, VT_GREEN "TimeGap[%f]\n" VT_END, TimeGap);

		if (TimeGap > 0) 	Ret = TRUE;
		else 				Ret = FALSE;
	}
	else if (g_SysSts->DLSts.StandByMode == FALSE)//FW Standby Mode Off
	{
		Ret = TRUE;
	}
	
__finally:
	if (DebugCheckFunc(DEBUG_3TH_COMPRESS_DOWNLOAD, DEBUG_2ND_TX_ENABLE))
		fw_dbgf(D_INFO, VT_GREEN "Ret[%d]\n" VT_END, Ret);
	return Ret;
}


//////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////
//Self AMP Download
//////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////

#define AMP_DL_SIZE		500

void Self_DL_AMPDownLoadStart(INT8U AmpType)
{
	//g_Self_DL_Sts[PAU_WLTE21_S_INDEX].SelfStep = SELF_DL_CMD11_SEND;
	ST_File_List *amp_list = NULL;
	ST_File_List *list = g_DL_RCUZIP_File_List;
	ST_File_Information *file_info = NULL;
	INT8U tmp = 0;
	int i = 0;
//lew	int res = 0;

	if (AmpType != C_DL_MDL_PSU_INX)
		amp_list = (ST_File_List *)(g_C_DL_AMP_File_List + AmpType);
	else
		amp_list = g_C_DL_PSU_File_List;

	for (i=0; i<list->count; i++)
	{
		if ((list->file_info[i].type != FILE_TYPE_AMP) &&
				(list->file_info[i].type != FILE_TYPE_PSU))
			continue;

		if (list->file_info[i].mfr != g_IRoSts->Manufacture)
			continue;

		tmp = list->file_info[i].amp_type;
		if ((AmpType >= PAU_WLTE21_M_INX) && (AmpType <= PAU_LTE26_M_INX))
			tmp += PAU_WLTE21_M_INX;

		if (tmp == AmpType)
		{
			switch (AmpType)
			{
			case PAU_WLTE21_S_INX:
				if (list->file_info[i].mod_mfr == g_IRoSts->FwdAmpManufacture_WLte21_S)
					file_info = &list->file_info[i];
				break;
			case PAU_2G_LTE08_S_INX:
				if (list->file_info[i].mod_mfr == g_IRoSts->FwdAmpManufacture_2G_Lte08_S)
					file_info = &list->file_info[i];
				break;
			case PAU_LTE18_S_INX:
				if (list->file_info[i].mod_mfr == g_IRoSts->FwdAmpManufacture_Lte18_S)
					file_info = &list->file_info[i];
				break;
			case PAU_LTE26_S_INX:
				if (list->file_info[i].mod_mfr == g_IRoSts->FwdAmpManufacture_Lte26_S)
					file_info = &list->file_info[i];
				break;
			case PAU_WLTE21_M_INX:
				if (list->file_info[i].mod_mfr == g_IRoSts->FwdAmpManufacture_WLte21_M)
					file_info = &list->file_info[i];
				break;
			case PAU_LTE08_M_INX:
				if (list->file_info[i].mod_mfr == g_IRoSts->FwdAmpManufacture_Lte08_M)
					file_info = &list->file_info[i];
				break;
			case PAU_LTE18_M_INX:
				if (list->file_info[i].mod_mfr == g_IRoSts->FwdAmpManufacture_Lte18_M)
					file_info = &list->file_info[i];
				break;
			case PAU_LTE26_M_INX:
				if (list->file_info[i].mod_mfr == g_IRoSts->FwdAmpManufacture_Lte26_M)
					file_info = &list->file_info[i];
				break;
			case C_DL_MDL_PSU_INX:
				file_info = &list->file_info[i];
				break;
	}
	
			if (file_info != NULL)
				break;
		}
	}

	if (file_info != NULL)
	{
		amp_list->count = 1;
		memcpy(amp_list->dir_name, list->dir_name, PATH_NAME_SIZE_MAX);

		amp_list->file_info = TK_ALLOC_SAFE( ST_File_Information, amp_list->count );	//semgrep	amp_list->file_info = (ST_File_Information *)calloc(amp_list->count, sizeof(ST_File_Information));
		if (amp_list->file_info == NULL)
			return;
		memcpy((unsigned char *)amp_list->file_info, file_info, sizeof(ST_File_Information));

		g_Self_DL_Sts[AmpType].SelfStep = SELF_DL_CMD1_SEND;

		//g_Self_DL_Sts[PAU_WLTE21_S_INDEX].SetTime = Time1Sec*10L;
		TimerRegist((TimerAmpWLte21_S_SelfDownload + AmpType), Time1mSec); 

		if (DebugCheckFunc(DEBUG_3TH_COMPRESS_DOWNLOAD, DEBUG_2ND_TX_ENABLE))
			fw_dbgf(D_INFO, VT_YELLOW "Start Amp Index [%d]\n" VT_END, AmpType);

#ifdef NEVER	//2016-11-16
		switch (AmpType)
		{
		//Siso
		case PAU_WLTE21_S_INX:
			g_IRoSts->C_DL_ResultSts.RoAmpWLte21.Siso = C_DL_RESULT_DOWNLOADING;
			break;
		case PAU_2G_LTE08_S_INX:
			g_IRoSts->C_DL_ResultSts.RoAmpLte08.Siso  = C_DL_RESULT_DOWNLOADING;
			break;
		case PAU_LTE18_S_INX:
			g_IRoSts->C_DL_ResultSts.RoAmpLte18.Siso  = C_DL_RESULT_DOWNLOADING;
			break;
		case PAU_LTE26_S_INX: 
			g_IRoSts->C_DL_ResultSts.RoAmpLte26.Siso  = C_DL_RESULT_DOWNLOADING;
			break;
		//Mimo
		case PAU_WLTE21_M_INX:
			g_IRoSts->C_DL_ResultSts.RoAmpWLte21.Mimo = C_DL_RESULT_DOWNLOADING;
			break;
		case PAU_LTE08_M_INX:
			g_IRoSts->C_DL_ResultSts.RoAmpLte08.Mimo  = C_DL_RESULT_DOWNLOADING;
			break;
		case PAU_LTE18_M_INX:
			g_IRoSts->C_DL_ResultSts.RoAmpLte18.Mimo  = C_DL_RESULT_DOWNLOADING;
			break;
		case PAU_LTE26_M_INX:
			g_IRoSts->C_DL_ResultSts.RoAmpLte26.Mimo  = C_DL_RESULT_DOWNLOADING;
			break;
		//PSU
		case C_DL_MDL_PSU_INX:
			break;
		}
#endif /* NEVER */
	}
	else
	{
		// Update Download Results
		switch (AmpType)
		{
		//Siso
		case PAU_WLTE21_S_INX:
//2016-11-16			g_IRoSts->C_DL_ResultSts.RoAmpWLte21.Siso = C_DL_RESULT_NOT_USE_FILE;
			if (DebugCheckFunc(DEBUG_3TH_COMPRESS_DOWNLOAD, DEBUG_2ND_TX_ENABLE))
				fw_dbgf(D_INFO, VT_RED "[Set Result] PAU_WLTE21_S File Not Found\n" VT_END);//, list->dir_name);
			break;
		case PAU_2G_LTE08_S_INX:
//2016-11-16			g_IRoSts->C_DL_ResultSts.RoAmpLte08.Siso = C_DL_RESULT_NOT_USE_FILE;
			if (DebugCheckFunc(DEBUG_3TH_COMPRESS_DOWNLOAD, DEBUG_2ND_TX_ENABLE))
				fw_dbgf(D_INFO, VT_RED "[Set Result] PAU_2G_LTE08_S  File Not Found\n" VT_END);//, list->dir_name);
			break;
		case PAU_LTE18_S_INX:
//2016-11-16			g_IRoSts->C_DL_ResultSts.RoAmpLte18.Siso = C_DL_RESULT_NOT_USE_FILE;
			if (DebugCheckFunc(DEBUG_3TH_COMPRESS_DOWNLOAD, DEBUG_2ND_TX_ENABLE))
				fw_dbgf(D_INFO, VT_RED "[Set Result] PAU_LTE18_S  File Not Found\n" VT_END);//, list->dir_name);
			break;
		case PAU_LTE26_S_INX:
//2016-11-16			g_IRoSts->C_DL_ResultSts.RoAmpLte26.Siso = C_DL_RESULT_NOT_USE_FILE;
			if (DebugCheckFunc(DEBUG_3TH_COMPRESS_DOWNLOAD, DEBUG_2ND_TX_ENABLE))
				fw_dbgf(D_INFO, VT_RED "[Set Result] PAU_LTE26_S File Not Found\n" VT_END);//, list->dir_name);
			break;
		//Mimo	
		case PAU_WLTE21_M_INX:
//2016-11-16			g_IRoSts->C_DL_ResultSts.RoAmpWLte21.Mimo = C_DL_RESULT_NOT_USE_FILE;
			if (DebugCheckFunc(DEBUG_3TH_COMPRESS_DOWNLOAD, DEBUG_2ND_TX_ENABLE))
				fw_dbgf(D_INFO, VT_RED "[Set Result] PAU_WLTE21_M File Not Found\n" VT_END);//, list->dir_name);
			break;
		case PAU_LTE08_M_INX:
//2016-11-16			g_IRoSts->C_DL_ResultSts.RoAmpLte08.Mimo = C_DL_RESULT_NOT_USE_FILE;
			if (DebugCheckFunc(DEBUG_3TH_COMPRESS_DOWNLOAD, DEBUG_2ND_TX_ENABLE))
				fw_dbgf(D_INFO, VT_RED "[Set Result] PAU_2G_LTE08_M  File Not Found\n" VT_END);//, list->dir_name);
			break;
		case PAU_LTE18_M_INX:
//2016-11-16			g_IRoSts->C_DL_ResultSts.RoAmpLte18.Mimo = C_DL_RESULT_NOT_USE_FILE;
			if (DebugCheckFunc(DEBUG_3TH_COMPRESS_DOWNLOAD, DEBUG_2ND_TX_ENABLE))
				fw_dbgf(D_INFO, VT_RED "[Set Result] PAU_LTE18_M  File Not Found\n" VT_END);//, list->dir_name);
			break;			
		case PAU_LTE26_M_INX:
//2016-11-16			g_IRoSts->C_DL_ResultSts.RoAmpLte26.Mimo = C_DL_RESULT_NOT_USE_FILE;
			if (DebugCheckFunc(DEBUG_3TH_COMPRESS_DOWNLOAD, DEBUG_2ND_TX_ENABLE))
				fw_dbgf(D_INFO, VT_RED "[Set Result] PAU_LTE26_M File Not Found\n" VT_END);//, list->dir_name);
			break;
		case C_DL_MDL_PSU_INX:
			break;
		}

		g_Self_DL_Sts[AmpType].SelfStep = SELF_DL_INIT;//SELF_DL_CMD1_SEND;

		if (AmpType <= PAU_LTE26_S_INX)
			g_SysSts->DLSts.InternalDownLoadStep_AmpSiso = INT_AMP_DL_END;
		else if (AmpType <= PAU_LTE26_M_INX)
			g_SysSts->DLSts.InternalDownLoadStep_AmpMimo = INT_AMP_DL_END;
		else
			g_SysSts->DLSts.InternalDownLoadStep_PSU = INT_AMP_DL_END;
	
		//g_Self_DL_Sts[PAU_WLTE21_S_INDEX].SetTime = Time1Sec*10L;
		//TimerRegist((TimerAmpWLte21_S_SelfDownload + AmpType), Time1mSec); 
		TimerCancel((TimerAmpWLte21_S_SelfDownload + AmpType));//, Time1mSec); 

		if (DebugCheckFunc(DEBUG_3TH_COMPRESS_DOWNLOAD, DEBUG_2ND_TX_ENABLE))
			fw_dbgf(D_INFO, VT_YELLOW "Amp Index File not Found Download End[%d]\n" VT_END, AmpType);
	}
}

void Self_DL_AMPImageSendDownLoadFunc(INT8U AmpType)
{
	//INT8U RetryCnt = 0;
	//INT8U FailCnt = 0;
	//INT8U dn_mode = DN_PAU;
	//INT32U init_timer = get_tickcount();
//	INT32U Timer = 0;
//	INT32U SetTimer = 0;

	if (AmpType > C_DL_MDL_PSU_INX ) return; 	//Error

#if 0
	Timer    = g_Self_DL_Sts[AmpType].Timer;
	SetTimer = g_Self_DL_Sts[AmpType].SetTime;

	if( getcalctimer(Timer) >= SetTimer) 
	{
		g_Self_DL_Sts[AmpType].Timer = get_tickcount();
	}
	else
	{
		return;
	}
#endif
	if (!TimeOverCheck((TimerAmpWLte21_S_SelfDownload + AmpType))) return;
	TimerRegist((TimerAmpWLte21_S_SelfDownload + AmpType), Time1mSec); 	
	

	if (AmpType == C_DL_MDL_PSU_INX)
	{
		if (g_SysSts->PsuSts.FirstReciveFlag == FALSE)
			return;
	}
	else
	{
		if (g_SysSts->AmpSts.Pau1stRecv[AmpType] == FALSE)
			return;
	}

	if (DebugCheckFunc(DEBUG_3TH_COMPRESS_DOWNLOAD, DEBUG_2ND_TX_ENABLE))
		fw_dbgf( D_ERR, VT_BLUE "AmpType[%d] SelfStep[%d] \n" VT_END, AmpType, g_Self_DL_Sts[AmpType].SelfStep);

	if (g_Self_DL_Sts[AmpType].SelfStep <= SELF_DL_DATA_CONFIRM_SEND)//!= SELF_DL_WAIT)
	{
		//USART1Printf("AmpImageSelfStep[%d], AmpImageSelfErrCnt[%d]\n",AmpImageSelfStep,AmpImageSelfErrCnt);

		if((g_Self_DL_Sts[AmpType].SelfErrCnt++ > 3) ||(g_Self_DL_Sts[AmpType].FailCnt >= 240))	//Fail
		{
			//Init
			g_Self_DL_Sts[AmpType].SelfErrCnt = 0x00;		
			g_Self_DL_Sts[AmpType].SelfStep = SELF_DL_FAIL;//SELF_DL_WAIT;		
			g_Self_DL_Sts[AmpType].SendFrameCnt = 0;		
			g_SysSts->DLSts.RCUZIP_Download[AmpType] = FALSE;

//			TimerRegist((TimerAmpWLte21_S_SelfDownload + AmpType), AMP_DL_RETRY_TIME); 	
			TimerCancel(TimerAmpWLte21_S_SelfDownload + AmpType); 	

			// Update Download Results
			switch (AmpType)
			{
			//Siso
			case PAU_WLTE21_S_INX:
//2016-11-16				g_IRoSts->C_DL_ResultSts.RoAmpWLte21.Siso = C_DL_RESULT_FAIL_TIME_OVER;
				if (DebugCheckFunc(DEBUG_3TH_COMPRESS_DOWNLOAD, DEBUG_2ND_TX_ENABLE))
					fw_dbgf(D_INFO, VT_RED "[Set Result] PAU_WLTE21_S Over Time\n" VT_END);
				break;
			case PAU_2G_LTE08_S_INX:
//2016-11-16				g_IRoSts->C_DL_ResultSts.RoAmpLte08.Siso = C_DL_RESULT_FAIL_TIME_OVER;
				if (DebugCheckFunc(DEBUG_3TH_COMPRESS_DOWNLOAD, DEBUG_2ND_TX_ENABLE))
					fw_dbgf(D_INFO, VT_RED "[Set Result] PAU_2G_LTE08_S Over Time\n" VT_END);
				break;
			case PAU_LTE18_S_INX:
//2016-11-16				g_IRoSts->C_DL_ResultSts.RoAmpLte18.Siso = C_DL_RESULT_FAIL_TIME_OVER;
				if (DebugCheckFunc(DEBUG_3TH_COMPRESS_DOWNLOAD, DEBUG_2ND_TX_ENABLE))
					fw_dbgf(D_INFO, VT_RED "[Set Result] PAU_LTE18_S Over Time\n" VT_END);
				break;
			case PAU_LTE26_S_INX:
//2016-11-16				g_IRoSts->C_DL_ResultSts.RoAmpLte26.Siso = C_DL_RESULT_FAIL_TIME_OVER;
				if (DebugCheckFunc(DEBUG_3TH_COMPRESS_DOWNLOAD, DEBUG_2ND_TX_ENABLE))
					fw_dbgf(D_INFO, VT_RED "[Set Result] PAU_LTE26_S Over Time\n" VT_END);
				break;
			//Mimo
			case PAU_WLTE21_M_INX:
//2016-11-16				g_IRoSts->C_DL_ResultSts.RoAmpWLte21.Mimo = C_DL_RESULT_FAIL_TIME_OVER;
				if (DebugCheckFunc(DEBUG_3TH_COMPRESS_DOWNLOAD, DEBUG_2ND_TX_ENABLE))
					fw_dbgf(D_INFO, VT_RED "[Set Result] PAU_WLTE21_M Over Time\n" VT_END);
				break;
			case PAU_LTE08_M_INX:
//2016-11-16				g_IRoSts->C_DL_ResultSts.RoAmpLte08.Mimo = C_DL_RESULT_FAIL_TIME_OVER;
				if (DebugCheckFunc(DEBUG_3TH_COMPRESS_DOWNLOAD, DEBUG_2ND_TX_ENABLE))
					fw_dbgf(D_INFO, VT_RED "[Set Result] PAU_LTE08_M Over Time\n" VT_END);
				break;
			case PAU_LTE18_M_INX:
//2016-11-16				g_IRoSts->C_DL_ResultSts.RoAmpLte18.Mimo = C_DL_RESULT_FAIL_TIME_OVER;
				if (DebugCheckFunc(DEBUG_3TH_COMPRESS_DOWNLOAD, DEBUG_2ND_TX_ENABLE))
					fw_dbgf(D_INFO, VT_RED "[Set Result] PAU_LTE18_M Over Time\n" VT_END);
				break;
			case PAU_LTE26_M_INX:
//2016-11-16				g_IRoSts->C_DL_ResultSts.RoAmpLte26.Mimo = C_DL_RESULT_FAIL_TIME_OVER;
				if (DebugCheckFunc(DEBUG_3TH_COMPRESS_DOWNLOAD, DEBUG_2ND_TX_ENABLE))
					fw_dbgf(D_INFO, VT_RED "[Set Result] PAU_LTE26_M Over Time\n" VT_END);
				break;
			case C_DL_MDL_PSU_INX:
				break;
			}

			return;
		}
	}
	
	switch(g_Self_DL_Sts[AmpType].SelfStep )
	{		
		case SELF_DL_CMD1_SEND:
		case SELF_DL_CMD2_SEND:
			WRCS_DownLoadGiveupTimerSet(AmpType);		//2016-11-08	WRCS_DownLoadGiveupTimerSet(TRUE);
			Self_DL_AMPImageDnFrameStartSend(AmpType);
			TimerRegist((TimerAmpWLte21_S_SelfDownload + AmpType), AMP_DL_RETRY_TIME); 	
			//g_Self_DL_Sts[AmpType].SetTime = (Time1Sec*5);
		break;

		case SELF_DL_CMD1_CONFIRM_SEND:
			WRCS_DownLoadGiveupTimerSet(AmpType);		//2016-11-08	WRCS_DownLoadGiveupTimerSet(TRUE);
			Self_DL_AmpImageDnConFirmSend(AmpType);
			TimerRegist((TimerAmpWLte21_S_SelfDownload + AmpType), AMP_DL_RETRY_TIME); 	
			//g_Self_DL_Sts[AmpType].SetTime = (Time1Sec*5);
		break;

		case SELF_DL_DATA_SEND:
			WRCS_DownLoadGiveupTimerSet(AmpType);		//2016-11-08	WRCS_DownLoadGiveupTimerSet(TRUE);
			Self_DL_AmpImageDnDataSend(AmpType);
			TimerRegist((TimerAmpWLte21_S_SelfDownload + AmpType), AMP_DL_RETRY_TIME); 	
			//g_Self_DL_Sts[AmpType].SetTime = (Time1Sec*5);
		break;

		case SELF_DL_DATA_CONFIRM_SEND:
			WRCS_DownLoadGiveupTimerSet(AmpType);		//2016-11-08	WRCS_DownLoadGiveupTimerSet(TRUE);
			Self_DL_AmpImageDnEndSend(AmpType);
			TimerRegist((TimerAmpWLte21_S_SelfDownload + AmpType), AMP_DL_RETRY_TIME); 	
			//g_Self_DL_Sts[AmpType].SetTime = (Time1Sec*5);
		break;

		case SELF_DL_COMPLETE:
			TimerCancel((TimerAmpWLte21_S_SelfDownload + AmpType)); 
			g_Self_DL_Sts[AmpType].SelfStep = SELF_DL_INIT;

			WRCS_DownLoadGiveupTimerRst();	//2016-11-10
			g_SysSts->DLSts.RCUZIP_Download[AmpType] = FALSE;
		break;

		
		default:
		break;
	}
}

void Self_DL_AMPImageDnFrameStartSend(INT8U AmpType)
{
	INT8U tmpData[10] = {0,};
	INT8U tmpLen = 0;
	INT16U AmpTotalFrame = 0;
	int FileSize = 0;
	ST_File_List *list = NULL;
	
	if (AmpType != C_DL_MDL_PSU_INX)
		list = (ST_File_List *)(g_C_DL_AMP_File_List + AmpType);
	else
		list = g_C_DL_PSU_File_List;

	//File Exist, Size, Crc Cal
//	if ( ERR_SUCCESS == is_exist_file( szWriteCMD ) )
	if (list->count == 1)
	{
		if (g_Self_DL_Sts[AmpType].SendFrameCnt == 0)
		{
			FileSize = list->file_info->size;
			g_Self_DL_Sts[AmpType].DataCount = FileSize;		//Total File Size

			AmpTotalFrame = (FileSize / AMP_DL_SIZE);// + 1;

			if ((FileSize & AMP_DL_SIZE) != 0)
				AmpTotalFrame++;

			g_Self_DL_Sts[AmpType].TotalFrame = AmpTotalFrame;		//Total Frame
		}
	}
	else if (list->count > 1)
	{
		if (DebugCheckFunc(DEBUG_3TH_COMPRESS_DOWNLOAD, DEBUG_2ND_TX_ENABLE))
			fw_dbgf(D_INFO, VT_RED "[ERR] directory[%s] has multiple files\n" VT_END, list->dir_name);
		return;
	}
	else
	{
		if (DebugCheckFunc(DEBUG_3TH_COMPRESS_DOWNLOAD, DEBUG_2ND_TX_ENABLE))
			fw_dbgf( D_INFO, VT_RED "[ERR] %s is empty directory\n" VT_END, list->dir_name);
		return;
	}	

	if (DebugCheckFunc(DEBUG_3TH_COMPRESS_DOWNLOAD, DEBUG_2ND_TX_ENABLE))
	{
		fw_dbgf( D_INFO, VT_BLUE "AmpType[%d]\n" VT_END, AmpType);
		fw_dbgf( D_INFO, VT_BLUE "FileSize[%d]\n" VT_END, FileSize);
		fw_dbgf( D_INFO, VT_BLUE "AmpTotalFrame[%d]\n" VT_END, AmpTotalFrame);
	}

	tmpData[tmpLen++] = 0x11;		//Test g_AgentVal->Self_DL_Sts[AmpType].get_Version(&g_AgentVal->Self_DL_Sts[AmpType]);
	tmpData[tmpLen++] = (INT8U)(g_Self_DL_Sts[AmpType].TotalFrame >> 8 );
	tmpData[tmpLen++] = (INT8U)(g_Self_DL_Sts[AmpType].TotalFrame 	 );
	tmpData[tmpLen++] = 0;

	switch(AmpType)
	{
		case PAU_WLTE21_S_INX:
		case PAU_2G_LTE08_S_INX:
		case PAU_LTE18_S_INX:
		case PAU_LTE26_S_INX:
			g_AmpPtr[AmpType].SendNodeType = NP_AMP_SISO;
		break;

		case PAU_WLTE21_M_INX:
		case PAU_LTE08_M_INX:
		case PAU_LTE18_M_INX:
		case PAU_LTE26_M_INX:
			g_AmpPtr[AmpType].SendNodeType = NP_AMP_MIMO;
		break;

		case C_DL_MDL_PSU_INX:
			g_PsuPtr->SendNodeType = NP_PSU;
		break;

		default:
			return;
		break;
	}
	
	if (AmpType != C_DL_MDL_PSU_INX)
	{
		g_AmpPtr[AmpType].AMPSend.debug_st = ON;
	//AMP_ProDataAckTx(PAU_DstID, 0, tmpData, tmpLen, AmpDownloadCMD, &g_AmpPtr[AmpType]);
		AMP_ProDataAckTx(AmpType, 0, tmpData, tmpLen, AmpDownloadCMD_UpdateTime, &g_AmpPtr[AmpType]);
		g_AmpPtr[AmpType].AMPSend.debug_st = OFF;
	}
	else
	{
		g_PsuPtr->AMPSend.debug_st = ON;
		AMP_ProDataAckTx(PSU_IRO_DST_ID, 0, tmpData, tmpLen, AmpDownloadCMD_UpdateTime, g_PsuPtr);
		g_PsuPtr->AMPSend.debug_st = OFF;
	}
}

void Self_DL_AmpImageDnConFirmSend(INT8U AmpType)
{
	INT8U NullData = 0;

	switch(AmpType)
	{
		case PAU_WLTE21_S_INX:
		case PAU_2G_LTE08_S_INX:
		case PAU_LTE18_S_INX:
		case PAU_LTE26_S_INX:
			g_AmpPtr[AmpType].SendNodeType = NP_AMP_SISO;
		break;

		case PAU_WLTE21_M_INX:
		case PAU_LTE08_M_INX:
		case PAU_LTE18_M_INX:
		case PAU_LTE26_M_INX:
			g_AmpPtr[AmpType].SendNodeType = NP_AMP_MIMO;
		break;

		case C_DL_MDL_PSU_INX:
			g_PsuPtr->SendNodeType = NP_PSU;
		break;

		default:
			return;
		break;
	}
	
	if (AmpType != C_DL_MDL_PSU_INX)
	{
	//g_AmpPtr[AmpType].AMPSend.debug_st = ON;
	//AMP_ProDataAckTx(PAU_DstID, 0, &NullData, 0, AmpDownloadCMDConfirm, &g_AmpPtr[AmpType]);
	AMP_ProDataAckTx(AmpType, 0, &NullData, 0, AmpDownloadCMDConfirm, &g_AmpPtr[AmpType]);
	//g_AmpPtr[AmpType].AMPSend.debug_st = OFF;
	}
	else
	{
		AMP_ProDataAckTx(PSU_IRO_DST_ID, 0, &NullData, 0, AmpDownloadCMDConfirm, g_PsuPtr);
	}
	
}

void Self_DL_AmpImageDnDataSend(INT8U AmpType)
{
	//NODE_PACKET_TYPE SendNodeType = NP_AMP_21G_SISO;
	
	char szFileNamdCMD [255] = {0,};
	char szWriteCMD [255] = {0,};

	//File Read
	FILE * pFile = NULL; 

	INT8U ReadBuff[(AMP_DL_SIZE*2)] = {0,};
	INT8U SendBuff[(AMP_DL_SIZE*2)] = {0,};

	INT16U AmpSendFrameCnt = 0;
	INT16U AmpTotalFrame = 0;
	INT32U AmpDataCount = 0;
	INT16U AmpSwcrc16 = 0x0000;
	
	int FileSize = 0;
	
	INT16U i = 0;
	INT16U tmpLen = 0;
	INT16U DnLen = AMP_DL_SIZE;

	int freadSize = 0;

	ST_File_List *list = NULL;
	
	if (AmpType != C_DL_MDL_PSU_INX)
		list = (ST_File_List *)(g_C_DL_AMP_File_List + AmpType);
	else
		list = g_C_DL_PSU_File_List;

	//Init
	memset( szFileNamdCMD, '\0', sizeof( szFileNamdCMD ) );
	memset( ReadBuff     , 0x00, AMP_DL_SIZE );

	if (g_Self_DL_Sts[AmpType].SendFrameCnt == 0)
	{
		//Init
		g_Self_DL_Sts[AmpType].Swcrc16 = 0x0000;
		g_Self_DL_Sts[AmpType].CurrSendFrameCnt = 0xFFFF;
	}

	switch(AmpType)
	{
		case PAU_WLTE21_S_INX:
		case PAU_2G_LTE08_S_INX:
		case PAU_LTE18_S_INX:
		case PAU_LTE26_S_INX:
			g_AmpPtr[AmpType].SendNodeType = NP_AMP_SISO;
		break;

		case PAU_WLTE21_M_INX:
		case PAU_LTE08_M_INX:
		case PAU_LTE18_M_INX:
		case PAU_LTE26_M_INX:
			g_AmpPtr[AmpType].SendNodeType = NP_AMP_MIMO;
		break;

		case C_DL_MDL_PSU_INX:
			g_PsuPtr->SendNodeType = NP_PSU;
		break;

		default:
			return;
		break;
	}


	//File Exist, Size, Crc Cal
	if (list->count == 1)
	{
		if (strstr(list->dir_name, DOWNLOAD_RCUZIP_UNZIP_PATH) == NULL)
			snprintf(szWriteCMD, 255, FTP_ROOT_PATH "%s/%s", list->dir_name, list->file_info->file_name);
		else
			snprintf(szWriteCMD, 255, "%s/%s", list->dir_name, list->file_info->file_name);
//		fw_dbgfl(D_INFO, VT_CYAN "FileName [%s]\n" VT_END, szWriteCMD);
		pFile = fopen(szWriteCMD, "rb");

		if (g_Self_DL_Sts[AmpType].SendFrameCnt == 0)
		{
			FileSize = list->file_info->size;
			g_Self_DL_Sts[AmpType].DataCount = FileSize;		//Total File Size
				
			AmpTotalFrame = (FileSize / AMP_DL_SIZE);// + 1;

			if ((FileSize & AMP_DL_SIZE) != 0)
				AmpTotalFrame++;

			g_Self_DL_Sts[AmpType].TotalFrame = AmpTotalFrame;		//Total Frame
		}

		AmpSendFrameCnt  = g_Self_DL_Sts[AmpType].SendFrameCnt;
		AmpTotalFrame    = g_Self_DL_Sts[AmpType].TotalFrame;
		AmpDataCount     = g_Self_DL_Sts[AmpType].DataCount;	
		
		if (DebugCheckFunc(DEBUG_3TH_COMPRESS_DOWNLOAD, DEBUG_2ND_TX_ENABLE))
			fw_dbgf( D_INFO, VT_RED "AmpTotalFrame[%d] AmpSendFrameCnt[%d]\n" VT_END, AmpTotalFrame, AmpSendFrameCnt);

		if (AmpTotalFrame == AmpSendFrameCnt + 1)	//Last Frame
		{	
			if (AmpDataCount % AMP_DL_SIZE)
			{
				DnLen = AmpDataCount % AMP_DL_SIZE;
			}

			if (DebugCheckFunc(DEBUG_3TH_COMPRESS_DOWNLOAD, DEBUG_2ND_TX_ENABLE))
				fw_dbgf( D_INFO, VT_RED "DnLen[%d]\n" VT_END, DnLen);
		
			if ( 0 == fseek(pFile, (AmpSendFrameCnt*AMP_DL_SIZE), SEEK_SET))	//SEEK_SET(Start + Offset), SEEK_CUR(Cur + Offset), SEEK_END(End - offset) 
			{
				//freadSize = fread(ReadBuff, AMP_DL_SIZE, 1 ,pFile);
				freadSize = fread(ReadBuff, 1, DnLen, pFile);

				if (DebugCheckFunc(DEBUG_3TH_COMPRESS_DOWNLOAD, DEBUG_2ND_TX_ENABLE))
					fw_dbgf( D_INFO, VT_RED "freadSize[%d]\n" VT_END, freadSize);
					
				//if (fread(ReadBuff, AMP_DL_SIZE, 1 ,pFile) == AMP_DL_SIZE)
				if (freadSize == DnLen)
				{
					AmpTotalFrame    = g_Self_DL_Sts[AmpType].TotalFrame;
				    AmpDataCount     = g_Self_DL_Sts[AmpType].DataCount;
					AmpSwcrc16       = g_Self_DL_Sts[AmpType].Swcrc16;
		
					SendBuff[tmpLen++] = (AmpSendFrameCnt >> 8) & 0xff;
					SendBuff[tmpLen++] = (AmpSendFrameCnt	 ) & 0xff;
					if(AmpTotalFrame == AmpSendFrameCnt + 1)
					{	
						if(AmpDataCount%AMP_DL_SIZE) DnLen = AmpDataCount%AMP_DL_SIZE;
					}
					for (i = 0; i < DnLen; i++) SendBuff[tmpLen++] = ReadBuff[i];//ptr[AmpSendFrameCnt*AMP_DL_SIZE + i];

					//Crc Cal
					if (AmpSendFrameCnt != g_Self_DL_Sts[AmpType].CurrSendFrameCnt)
					{
						AmpSwcrc16 = Crc16Calc(ReadBuff, DnLen, AmpSwcrc16);
						g_Self_DL_Sts[AmpType].Swcrc16 = AmpSwcrc16;
						g_Self_DL_Sts[AmpType].CurrSendFrameCnt = AmpSendFrameCnt;
					}					
				}

				if (AmpType != C_DL_MDL_PSU_INX)
				{
				//g_AmpPtr[AmpType].AMPSend.debug_st = ON;
				//AMP_ProDataAckTx(PAU_DstID, 0, SendBuff, tmpLen, AmpDownLoadData, &g_AmpPtr[AmpType]);
				AMP_ProDataAckTx(AmpType, 0, SendBuff, tmpLen, AmpDownLoadData, &g_AmpPtr[AmpType]);
				//g_AmpPtr[AmpType].AMPSend.debug_st = OFF;
				}
				else
				{
					AMP_ProDataAckTx(PSU_IRO_DST_ID, 0, SendBuff, tmpLen, AmpDownLoadData, g_PsuPtr);
				}
			}		
		}
		else
		{
			if ( 0 == fseek(pFile, (AmpSendFrameCnt*AMP_DL_SIZE), SEEK_SET))	//SEEK_SET(Start + Offset), SEEK_CUR(Cur + Offset), SEEK_END(End - offset) 
			{
				//freadSize = fread(ReadBuff, AMP_DL_SIZE, 1 ,pFile);
				freadSize = fread(ReadBuff, 1, AMP_DL_SIZE, pFile);

				if (DebugCheckFunc(DEBUG_3TH_COMPRESS_DOWNLOAD, DEBUG_2ND_TX_ENABLE))
					fw_dbgf( D_INFO, VT_RED "freadSize[%d]\n" VT_END, freadSize);

				if (freadSize == AMP_DL_SIZE)
				{
					AmpTotalFrame    = g_Self_DL_Sts[AmpType].TotalFrame;
				    AmpDataCount     = g_Self_DL_Sts[AmpType].DataCount;
					AmpSwcrc16       = g_Self_DL_Sts[AmpType].Swcrc16;
		
					SendBuff[tmpLen++] = (AmpSendFrameCnt >> 8) & 0xff;
					SendBuff[tmpLen++] = (AmpSendFrameCnt	 ) & 0xff;
					if(AmpTotalFrame == AmpSendFrameCnt + 1)
					{	
						if(AmpDataCount%AMP_DL_SIZE) DnLen = AmpDataCount%AMP_DL_SIZE;
					}
					for (i = 0; i < DnLen; i++) SendBuff[tmpLen++] = ReadBuff[i];

					//Crc Cal
					if (AmpSendFrameCnt != g_Self_DL_Sts[AmpType].CurrSendFrameCnt)
					{
						AmpSwcrc16 = Crc16Calc(ReadBuff, DnLen, AmpSwcrc16);
						g_Self_DL_Sts[AmpType].Swcrc16 = AmpSwcrc16;
						g_Self_DL_Sts[AmpType].CurrSendFrameCnt = AmpSendFrameCnt;
					}
				}

				if (AmpType != C_DL_MDL_PSU_INX)
				{
				//g_AmpPtr[AmpType].AMPSend.debug_st = ON;
				//AMP_ProDataAckTx(PAU_DstID, 0, SendBuff, tmpLen, AmpDownLoadData, &g_AmpPtr[AmpType]);
				AMP_ProDataAckTx(AmpType, 0, SendBuff, tmpLen, AmpDownLoadData, &g_AmpPtr[AmpType]);
				//g_AmpPtr[AmpType].AMPSend.debug_st = OFF;
				}
				else
				{
					AMP_ProDataAckTx(PSU_IRO_DST_ID, 0, SendBuff, tmpLen, AmpDownLoadData, g_PsuPtr);
				}
			}
		}

		fclose(pFile);
	}
	else if (list->count > 1)
	{
		if (DebugCheckFunc(DEBUG_3TH_COMPRESS_DOWNLOAD, DEBUG_2ND_TX_ENABLE))
			fw_dbgf(D_INFO, VT_RED "[ERR] directory[%s] has multiple files\n" VT_END, list->dir_name);
	}
	else
	{
		if (DebugCheckFunc(DEBUG_3TH_COMPRESS_DOWNLOAD, DEBUG_2ND_TX_ENABLE))
			fw_dbgf( D_INFO, VT_RED "[ERR] %s is empty directory\n" VT_END, list->dir_name);
	}
}

void Self_DL_AmpImageDnEndSend(INT8U AmpType)
{
	INT8U tmpData[10] = {0,};
	INT8U tmpLen = 0;

	tmpData[tmpLen++] = (INT8U)(g_Self_DL_Sts[AmpType].TotalFrame >> 8 );
	tmpData[tmpLen++] = (INT8U)(g_Self_DL_Sts[AmpType].TotalFrame	   );
	tmpData[tmpLen++] = (INT8U)(g_Self_DL_Sts[AmpType].Swcrc16 >> 8    );
	tmpData[tmpLen++] = (INT8U)(g_Self_DL_Sts[AmpType].Swcrc16	       );

	switch(AmpType)
	{
		case PAU_WLTE21_S_INX:
		case PAU_2G_LTE08_S_INX:
		case PAU_LTE18_S_INX:
		case PAU_LTE26_S_INX:
			g_AmpPtr[AmpType].SendNodeType = NP_AMP_SISO;
		break;

		case PAU_WLTE21_M_INX:
		case PAU_LTE08_M_INX:
		case PAU_LTE18_M_INX:
		case PAU_LTE26_M_INX:
			g_AmpPtr[AmpType].SendNodeType = NP_AMP_MIMO;
		break;

		case C_DL_MDL_PSU_INX:
			g_PsuPtr->SendNodeType = NP_PSU;
		break;

		default:
			return;
		break;
	}
	
	if (AmpType != C_DL_MDL_PSU_INX)
	{
	//g_AmpPtr[AmpType].AMPSend.debug_st = ON;
	//AMP_ProDataAckTx(PAU_DstID, 0, tmpData, tmpLen, AmpDownLoadDataConfirm, &g_AmpPtr[AmpType]);
	AMP_ProDataAckTx(AmpType, 0, tmpData, tmpLen, AmpDownLoadDataConfirm, &g_AmpPtr[AmpType]);
	//g_AmpPtr[AmpType].AMPSend.debug_st = OFF;
	}
	else
	{
		g_PsuPtr->AMPSend.debug_st = ON;
		AMP_ProDataAckTx(PSU_IRO_DST_ID, 0, tmpData, tmpLen, AmpDownLoadDataConfirm, g_PsuPtr);
		g_PsuPtr->AMPSend.debug_st = OFF;
	}
}

//////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////
//Self DTU Download
//////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////
#define DTU_DL_SIZE		1000

void Self_DL_DTUDownLoadStart (INT8U dtu_type)
{
	ST_File_List *dtu_list = g_C_DL_DTU_File_List;
	ST_File_List *list = g_DL_RCUZIP_File_List;
//lew	ST_File_Information *file_info = NULL;
//lew	INT8U tmp = 0;
	int i = 0, j = 0;
//lew	int res = 0;
	INT8U mdl_index = C_DL_MDL_DTU_SISO + dtu_type;

	dtu_list->count = 0;

	for (i=0; i<list->count; i++)
	{
		if ((list->file_info[i].type == FILE_TYPE_DTU) &&
				(list->file_info[i].mfr == g_IRoSts->Manufacture))
		{
			dtu_list->count += 1;
		}
	}

	if (dtu_list->count != 0)
	{
		memcpy(dtu_list->dir_name, list->dir_name, PATH_NAME_SIZE_MAX);

		dtu_list->file_info = TK_ALLOC_SAFE( ST_File_Information, dtu_list->count );	//semgrep	dtu_list->file_info = (ST_File_Information *)calloc(dtu_list->count, sizeof(ST_File_Information));
		if (dtu_list->file_info == NULL)
			return;

		for (i=0; i<list->count; i++)
		{
			if ((list->file_info[i].type == FILE_TYPE_DTU) &&
					(list->file_info[i].mfr == g_IRoSts->Manufacture))
			{
				memcpy((unsigned char *)&dtu_list->file_info[j++], (unsigned char *)&list->file_info[i], sizeof(ST_File_Information));

				g_Self_DL_Sts[mdl_index].SelfStep = SELF_DL_CMD1_SEND;
				g_Self_DL_Sts[mdl_index].DownloadIndex = 0;

				TimerRegist((TimerDtuSiso_SelfDownload + dtu_type), Time1mSec); 

				if (DebugCheckFunc(DEBUG_3TH_COMPRESS_DOWNLOAD, DEBUG_2ND_TX_ENABLE))
					fw_dbgf(D_INFO, VT_YELLOW "Start DTU Index [%d]\n" VT_END, dtu_type);
			}
		}
	}
	else
	{
		g_Self_DL_Sts[mdl_index].SelfStep = SELF_DL_INIT;
		g_Self_DL_Sts[mdl_index].DownloadIndex = 0;

		if (dtu_type == DTU_SISO)
			g_SysSts->DLSts.InternalDownLoadStep_DtuSiso = INT_AMP_DL_END;
		else
			g_SysSts->DLSts.InternalDownLoadStep_DtuMimo = INT_AMP_DL_END;
	
		TimerCancel((TimerDtuSiso_SelfDownload + dtu_type));

		if (DebugCheckFunc(DEBUG_3TH_COMPRESS_DOWNLOAD, DEBUG_2ND_TX_ENABLE))
			fw_dbgf(D_INFO, VT_YELLOW "DTU Index File not Found Download End[%d]\n" VT_END, dtu_type);
	}
}

void Self_DL_DTUImageSendDownLoadFunc(INT8U dtu_type)
{
	INT8U mdl_index = C_DL_MDL_DTU_SISO + dtu_type;

	if (dtu_type >= DTU_MAX)
		return; 	//Error

	if (!TimeOverCheck((TimerDtuSiso_SelfDownload + dtu_type)))
		return;

	TimerRegist((TimerDtuSiso_SelfDownload + dtu_type), Time1mSec); 	

	if (g_SysSts->OduSts.Odu_FirstRecive[dtu_type] == FALSE)
		return;

	if (DebugCheckFunc(DEBUG_3TH_COMPRESS_DOWNLOAD, DEBUG_2ND_TX_ENABLE))
		fw_dbgf( D_ERR, VT_BLUE "DtuType[%d] SelfStep[%d] \n" VT_END, dtu_type, g_Self_DL_Sts[mdl_index].SelfStep);

	if (g_Self_DL_Sts[mdl_index].SelfStep <= SELF_DL_DATA_CONFIRM_SEND)
	{
		if((g_Self_DL_Sts[mdl_index].SelfErrCnt++ > 3) ||(g_Self_DL_Sts[mdl_index].FailCnt >= 240))	//Fail
		{
			//Init
			g_Self_DL_Sts[mdl_index].SelfErrCnt = 0x00;		
			g_Self_DL_Sts[mdl_index].SelfStep = SELF_DL_FAIL;//SELF_DL_WAIT;		
			g_Self_DL_Sts[mdl_index].SendFrameCnt = 0;		
			g_SysSts->DLSts.RCUZIP_Download[mdl_index] = FALSE;	
			TimerCancel(TimerDtuSiso_SelfDownload + dtu_type); 	

			return;
		}
	}
	
	switch (g_Self_DL_Sts[mdl_index].SelfStep)
	{		
		case SELF_DL_CMD1_SEND:
		case SELF_DL_CMD2_SEND:
//2016-11-10			WRCS_DownLoadGiveupTimerSet(mdl_index);		//2016-11-08	WRCS_DownLoadGiveupTimerSet(TRUE);
			Self_DL_DTUImageDnFrameStartSend(dtu_type);
			TimerRegist((TimerDtuSiso_SelfDownload + dtu_type), AMP_DL_RETRY_TIME); 	
		break;

		case SELF_DL_CMD1_CONFIRM_SEND:
//2016-11-10			WRCS_DownLoadGiveupTimerSet(mdl_index);		//2016-11-08	WRCS_DownLoadGiveupTimerSet(TRUE);
			Self_DL_DTUImageDnConFirmSend(dtu_type);
			TimerRegist((TimerDtuSiso_SelfDownload + dtu_type), AMP_DL_RETRY_TIME); 	
		break;

		case SELF_DL_DATA_SEND:
//2016-11-10			WRCS_DownLoadGiveupTimerSet(mdl_index);		//2016-11-08	WRCS_DownLoadGiveupTimerSet(TRUE);
			Self_DL_DTUImageDnDataSend(dtu_type);
			TimerRegist((TimerDtuSiso_SelfDownload + dtu_type), AMP_DL_RETRY_TIME); 	
		break;

		case SELF_DL_DATA_CONFIRM_SEND:
//2016-11-10			WRCS_DownLoadGiveupTimerSet(mdl_index);		//2016-11-08	WRCS_DownLoadGiveupTimerSet(TRUE);
			Self_DL_DTUImageDnEndSend(dtu_type);
			TimerRegist((TimerDtuSiso_SelfDownload + dtu_type), AMP_DL_RETRY_TIME); 	
		break;

		case SELF_DL_COMPLETE:
			TimerCancel((TimerDtuSiso_SelfDownload + dtu_type)); 
			g_Self_DL_Sts[mdl_index].SelfStep = SELF_DL_INIT;
			g_SysSts->DLSts.RCUZIP_Download[mdl_index] = FALSE;	

//2016-11-10			WRCS_DownLoadGiveupTimerRst();	//2016-11-10
		break;
		
		default:
		break;
	}
}

void Self_DL_DTUImageDnFrameStartSend(INT8U dtu_type)
{
	ST_ProtocolPtr 	*nPtr  = NULL;
	NODE_PACKET_TYPE np_type = 0;

	INT8U tmpData[10] = {0,};
	INT8U tmpLen = 0;
	INT16U DtuTotalFrame = 0;
	int FileSize = 0;
	ST_File_List *list = g_C_DL_DTU_File_List;
	INT8U mdl_index = C_DL_MDL_DTU_SISO + dtu_type;
	ST_File_Information *file_info = &list->file_info[g_Self_DL_Sts[mdl_index].DownloadIndex];

	if (list->count != 0)
	{
		if (g_Self_DL_Sts[mdl_index].SendFrameCnt == 0)
		{
			FileSize = file_info->size;
			g_Self_DL_Sts[mdl_index].DataCount = FileSize;		//Total File Size

			DtuTotalFrame = (FileSize / DTU_DL_SIZE);// + 1;

			if ((FileSize & DTU_DL_SIZE) != 0)
				DtuTotalFrame++;

			g_Self_DL_Sts[mdl_index].TotalFrame = DtuTotalFrame;		//Total Frame
		}
	}
	else
	{
		if (DebugCheckFunc(DEBUG_3TH_COMPRESS_DOWNLOAD, DEBUG_2ND_TX_ENABLE))
			fw_dbgf( D_INFO, VT_RED "[ERR] %s is empty directory\n" VT_END, list->dir_name);
		return;
	}	

	if (DebugCheckFunc(DEBUG_3TH_COMPRESS_DOWNLOAD, DEBUG_2ND_TX_ENABLE))
	{
		fw_dbgf( D_INFO, VT_BLUE "DtuType[%d]\n" VT_END, dtu_type);
		fw_dbgf( D_INFO, VT_BLUE "FileSize[%d]\n" VT_END, FileSize);
		fw_dbgf( D_INFO, VT_BLUE "DtuTotalFrame[%d]\n" VT_END, DtuTotalFrame);
	}

	tmpData[tmpLen++] = 0x11;
	tmpData[tmpLen++] = (INT8U)(g_Self_DL_Sts[mdl_index].TotalFrame >> 8 );
	tmpData[tmpLen++] = (INT8U)(g_Self_DL_Sts[mdl_index].TotalFrame 	 );
	tmpData[tmpLen++] = 0;

	if (dtu_type == DTU_SISO)
	{
		nPtr = &g_OduPtr[COMM_EHTERNET];
		np_type = NP_ADDON_DIGITAL;

	}
	else if (dtu_type == DTU_MIMO)
	{
		nPtr = &g_OduPtr[COMM_EHTERNET_MIMO];
		np_type = NP_IRO_DIGITAL_MIMO;
	}

	nPtr->ip[0] = g_IRoSts->FpgaIP[dtu_type][0];
	nPtr->ip[1] = g_IRoSts->FpgaIP[dtu_type][1];
	nPtr->ip[2] = g_IRoSts->FpgaIP[dtu_type][2];
	nPtr->ip[3] = g_IRoSts->FpgaIP[dtu_type][3];

	GenBodyFrame(g_SysSts->SysSubID.Data[0], g_SysSts->SysSubID.Data[1], g_SysSts->SysSubID.Data[2], tmpData, tmpLen, DownloadCMD_UpdateTime, nPtr, 0, np_type);
	WRCS_ProDataAckTx(nPtr);
}

void Self_DL_DTUImageDnConFirmSend(INT8U dtu_type)
{
	ST_ProtocolPtr 	*nPtr  = NULL;
	NODE_PACKET_TYPE np_type = 0;

//lew	INT8U NullData = 0;

	if (dtu_type == DTU_SISO)
	{
		nPtr = &g_OduPtr[COMM_EHTERNET];
		np_type = NP_ADDON_DIGITAL;

	}
	else if (dtu_type == DTU_MIMO)
	{
		nPtr = &g_OduPtr[COMM_EHTERNET_MIMO];
		np_type = NP_IRO_DIGITAL_MIMO;
	}

	nPtr->ip[0] = g_IRoSts->FpgaIP[dtu_type][0];
	nPtr->ip[1] = g_IRoSts->FpgaIP[dtu_type][1];
	nPtr->ip[2] = g_IRoSts->FpgaIP[dtu_type][2];
	nPtr->ip[3] = g_IRoSts->FpgaIP[dtu_type][3];

	GenBodyFrame(g_SysSts->SysSubID.Data[0], g_SysSts->SysSubID.Data[1], g_SysSts->SysSubID.Data[2], NULL, 0, DownloadCMDConfirm, nPtr, 0, np_type);
	WRCS_ProDataAckTx(nPtr);
}

void Self_DL_DTUImageDnDataSend(INT8U dtu_type)
{
	ST_ProtocolPtr 	*nPtr  = NULL;
	NODE_PACKET_TYPE np_type = 0;

	char szFileNamdCMD [255] = {0,};
	char szWriteCMD [255] = {0,};

	//File Read
	FILE * pFile = NULL; 

	INT8U ReadBuff[(DTU_DL_SIZE*2)] = {0,};
	INT8U SendBuff[(DTU_DL_SIZE*2)] = {0,};

	INT16U DtuSendFrameCnt = 0;
	INT16U DtuTotalFrame = 0;
	INT32U DtuDataCount = 0;
	INT16U DtuSwcrc16 = 0x0000;
	
	int FileSize = 0;
	
	INT16U i = 0;
	INT16U tmpLen = 0;
	INT16U DnLen = DTU_DL_SIZE;

	int freadSize = 0;
	INT8U mdl_index = C_DL_MDL_DTU_SISO + dtu_type;

	ST_File_List *list = g_C_DL_DTU_File_List;
	ST_File_Information *file_info = &list->file_info[g_Self_DL_Sts[mdl_index].DownloadIndex];
	
	//Init
	memset( szFileNamdCMD, '\0', sizeof( szFileNamdCMD ) );
	memset( ReadBuff     , 0x00, DTU_DL_SIZE );

	if (g_Self_DL_Sts[mdl_index].SendFrameCnt == 0)
	{
		//Init
		g_Self_DL_Sts[mdl_index].Swcrc16 = 0x0000;
		g_Self_DL_Sts[mdl_index].CurrSendFrameCnt = 0xFFFF;
	}

	if (dtu_type == DTU_SISO)
	{
		nPtr = &g_OduPtr[COMM_EHTERNET];
		np_type = NP_ADDON_DIGITAL;

	}
	else if (dtu_type == DTU_MIMO)
	{
		nPtr = &g_OduPtr[COMM_EHTERNET_MIMO];
		np_type = NP_IRO_DIGITAL_MIMO;
	}

	nPtr->ip[0] = g_IRoSts->FpgaIP[dtu_type][0];
	nPtr->ip[1] = g_IRoSts->FpgaIP[dtu_type][1];
	nPtr->ip[2] = g_IRoSts->FpgaIP[dtu_type][2];
	nPtr->ip[3] = g_IRoSts->FpgaIP[dtu_type][3];

	//File Exist, Size, Crc Cal
	if (list->count != 0)
	{
		if (strstr(list->dir_name, DOWNLOAD_RCUZIP_UNZIP_PATH) == NULL)
			snprintf(szWriteCMD, 255, FTP_ROOT_PATH "%s/%s", list->dir_name, file_info->file_name);
		else
			snprintf(szWriteCMD, 255, "%s/%s", list->dir_name, file_info->file_name);
//		fw_dbgfl(D_INFO, VT_CYAN "FileName [%s]\n" VT_END, szWriteCMD);
		pFile = fopen(szWriteCMD, "rb");

		if (g_Self_DL_Sts[mdl_index].SendFrameCnt == 0)
		{
			FileSize = file_info->size;
			g_Self_DL_Sts[mdl_index].DataCount = FileSize;		//Total File Size
				
			DtuTotalFrame = (FileSize / DTU_DL_SIZE);// + 1;

			if ((FileSize & DTU_DL_SIZE) != 0)
				DtuTotalFrame++;

			g_Self_DL_Sts[mdl_index].TotalFrame = DtuTotalFrame;		//Total Frame
		}

		DtuSendFrameCnt  = g_Self_DL_Sts[mdl_index].SendFrameCnt;
		DtuTotalFrame    = g_Self_DL_Sts[mdl_index].TotalFrame;
		DtuDataCount     = g_Self_DL_Sts[mdl_index].DataCount;	
		
		if (DebugCheckFunc(DEBUG_3TH_COMPRESS_DOWNLOAD, DEBUG_2ND_TX_ENABLE))
			fw_dbgf( D_INFO, VT_RED "DtuTotalFrame[%d] DtuSendFrameCnt[%d]\n" VT_END, DtuTotalFrame, DtuSendFrameCnt);

		if (DtuTotalFrame == DtuSendFrameCnt + 1)	//Last Frame
		{	
			if (DtuDataCount % DTU_DL_SIZE)
			{
				DnLen = DtuDataCount % DTU_DL_SIZE;
			}

			if (DebugCheckFunc(DEBUG_3TH_COMPRESS_DOWNLOAD, DEBUG_2ND_TX_ENABLE))
				fw_dbgf( D_INFO, VT_RED "DnLen[%d]\n" VT_END, DnLen);
		
			if ( 0 == fseek(pFile, (DtuSendFrameCnt*DTU_DL_SIZE), SEEK_SET))	//SEEK_SET(Start + Offset), SEEK_CUR(Cur + Offset), SEEK_END(End - offset) 
			{
				//freadSize = fread(ReadBuff, DTU_DL_SIZE, 1 ,pFile);
				freadSize = fread(ReadBuff, 1, DnLen, pFile);

				if (DebugCheckFunc(DEBUG_3TH_COMPRESS_DOWNLOAD, DEBUG_2ND_TX_ENABLE))
					fw_dbgf( D_INFO, VT_RED "freadSize[%d]\n" VT_END, freadSize);
					
				//if (fread(ReadBuff, DTU_DL_SIZE, 1 ,pFile) == DTU_DL_SIZE)
				if (freadSize == DnLen)
				{
					DtuTotalFrame    = g_Self_DL_Sts[mdl_index].TotalFrame;
				    DtuDataCount     = g_Self_DL_Sts[mdl_index].DataCount;
					DtuSwcrc16       = g_Self_DL_Sts[mdl_index].Swcrc16;
		
					SendBuff[tmpLen++] = (DtuSendFrameCnt >> 8) & 0xff;
					SendBuff[tmpLen++] = (DtuSendFrameCnt	 ) & 0xff;
					if(DtuTotalFrame == DtuSendFrameCnt + 1)
					{	
						if(DtuDataCount%DTU_DL_SIZE) DnLen = DtuDataCount%DTU_DL_SIZE;
					}
					for (i = 0; i < DnLen; i++) SendBuff[tmpLen++] = ReadBuff[i];//ptr[AmpSendFrameCnt*DTU_DL_SIZE + i];

					//Crc Cal
					if (DtuSendFrameCnt != g_Self_DL_Sts[mdl_index].CurrSendFrameCnt)
					{
						DtuSwcrc16 = Crc16Calc(ReadBuff, DnLen, DtuSwcrc16);
						g_Self_DL_Sts[mdl_index].Swcrc16 = DtuSwcrc16;
						g_Self_DL_Sts[mdl_index].CurrSendFrameCnt = DtuSendFrameCnt;
					}					
				}

				GenBodyFrame(g_SysSts->SysSubID.Data[0], g_SysSts->SysSubID.Data[1], g_SysSts->SysSubID.Data[2], SendBuff, tmpLen, DownLoadData, nPtr, 0, np_type);
				WRCS_ProDataAckTx(nPtr);
			}		
		}
		else
		{
			if ( 0 == fseek(pFile, (DtuSendFrameCnt*DTU_DL_SIZE), SEEK_SET))	//SEEK_SET(Start + Offset), SEEK_CUR(Cur + Offset), SEEK_END(End - offset) 
			{
				//freadSize = fread(ReadBuff, DTU_DL_SIZE, 1 ,pFile);
				freadSize = fread(ReadBuff, 1, DTU_DL_SIZE, pFile);

				if (DebugCheckFunc(DEBUG_3TH_COMPRESS_DOWNLOAD, DEBUG_2ND_TX_ENABLE))
					fw_dbgf( D_INFO, VT_RED "freadSize[%d]\n" VT_END, freadSize);

				if (freadSize == DTU_DL_SIZE)
				{
					DtuTotalFrame    = g_Self_DL_Sts[mdl_index].TotalFrame;
				    DtuDataCount     = g_Self_DL_Sts[mdl_index].DataCount;
					DtuSwcrc16       = g_Self_DL_Sts[mdl_index].Swcrc16;
		
					SendBuff[tmpLen++] = (DtuSendFrameCnt >> 8) & 0xff;
					SendBuff[tmpLen++] = (DtuSendFrameCnt	 ) & 0xff;
					if(DtuTotalFrame == DtuSendFrameCnt + 1)
					{	
						if(DtuDataCount%DTU_DL_SIZE) DnLen = DtuDataCount%DTU_DL_SIZE;
					}
					for (i = 0; i < DnLen; i++) SendBuff[tmpLen++] = ReadBuff[i];

					//Crc Cal
					if (DtuSendFrameCnt != g_Self_DL_Sts[mdl_index].CurrSendFrameCnt)
					{
						DtuSwcrc16 = Crc16Calc(ReadBuff, DnLen, DtuSwcrc16);
						g_Self_DL_Sts[mdl_index].Swcrc16 = DtuSwcrc16;
						g_Self_DL_Sts[mdl_index].CurrSendFrameCnt = DtuSendFrameCnt;
					}
				}

				GenBodyFrame(g_SysSts->SysSubID.Data[0], g_SysSts->SysSubID.Data[1], g_SysSts->SysSubID.Data[2], SendBuff, tmpLen, DownLoadData, nPtr, 0, np_type);
				WRCS_ProDataAckTx(nPtr);
			}
		}

		fclose(pFile);
	}
	else
	{
		if (DebugCheckFunc(DEBUG_3TH_COMPRESS_DOWNLOAD, DEBUG_2ND_TX_ENABLE))
			fw_dbgf( D_INFO, VT_RED "[ERR] %s is empty directory\n" VT_END, list->dir_name);
	}
}

void Self_DL_DTUImageDnEndSend(INT8U dtu_type)
{
	ST_ProtocolPtr 	*nPtr  = NULL;
	NODE_PACKET_TYPE np_type = 0;

	INT8U tmpData[10] = {0,};
	INT8U tmpLen = 0;
	INT8U mdl_index = C_DL_MDL_DTU_SISO + dtu_type;

	tmpData[tmpLen++] = (INT8U)(g_Self_DL_Sts[mdl_index].TotalFrame >> 8 );
	tmpData[tmpLen++] = (INT8U)(g_Self_DL_Sts[mdl_index].TotalFrame	   );
	tmpData[tmpLen++] = (INT8U)(g_Self_DL_Sts[mdl_index].Swcrc16 >> 8    );
	tmpData[tmpLen++] = (INT8U)(g_Self_DL_Sts[mdl_index].Swcrc16	       );

	if (dtu_type == DTU_SISO)
	{
		nPtr = &g_OduPtr[COMM_EHTERNET];
		np_type = NP_ADDON_DIGITAL;

	}
	else if (dtu_type == DTU_MIMO)
	{
		nPtr = &g_OduPtr[COMM_EHTERNET_MIMO];
		np_type = NP_IRO_DIGITAL_MIMO;
	}

	nPtr->ip[0] = g_IRoSts->FpgaIP[dtu_type][0];
	nPtr->ip[1] = g_IRoSts->FpgaIP[dtu_type][1];
	nPtr->ip[2] = g_IRoSts->FpgaIP[dtu_type][2];
	nPtr->ip[3] = g_IRoSts->FpgaIP[dtu_type][3];

	GenBodyFrame(g_SysSts->SysSubID.Data[0], g_SysSts->SysSubID.Data[1], g_SysSts->SysSubID.Data[2], tmpData, tmpLen, DownLoadDataConfirm, nPtr, 0, np_type);
	WRCS_ProDataAckTx(nPtr);
}

const char *strMfrPath[] = {
	NULL,			// 01 Kisan
	NULL,			// 02 Seowha
	"03_Solid",		// 03 Solid
	NULL,			// 04 Atel
	NULL,			// 05 Actipass
	NULL,			// 06 Etronics
	NULL,			// 07 Hioncop
	NULL,			// 08 Fine
	NULL,			// 09 Hykw
	NULL,			// 10 Hutec
	"05_CS",		// 11 Cs
	"04_GSI",		// 12 Gsi
	"02_SKTS",		// 13 Telesys
	NULL,			// 14 Git
	NULL,			// 15 Airpoint
	NULL,			// 16 Rfwin
	NULL,			// 17 Hfr
};

const char *strDefaultMfrPath = "01_Common";

const char *strAmpMfrPath[] = {
	NULL,			// NULL
	NULL,			// GSI
	NULL,			// Remec
	"01_SEWON",		// Sewon
	NULL,			// Patech
	NULL,			// Telesys
	NULL,			// Wave Electronic
	NULL,			// C-One
	NULL,			// RF Hitec
	NULL,			// Hion System
	NULL,			// RF HIC
	NULL,			// EIDICOM
	NULL,			// Powerwave
	NULL,			// Solid
	NULL,			// Sun wavetec
	NULL,			// NCLW
	"02_KRF",		// KRF
};

const char *strAmpTypePath[] = {
	"01_WCDMA_LTE",
	"02_4thLTE",
};

const char *strSearchTarget[] = {
	"01_RCU",
	"02_DTU",
	"03_AMP",
};




int get_file_list_indir (ST_File_List *list)
{
	int n = 0;
	int ret = ERR_NOT_FOUND_FILE;
	struct dirent *d = NULL;
	DIR *dir = NULL;
	int fd = 0;
	char strFullFileName[PATH_NAME_SIZE_MAX] = {0,};
	char strDirName[PATH_NAME_SIZE_MAX] = {0,};

	if (strstr(list->dir_name, DOWNLOAD_RCUZIP_UNZIP_PATH) == NULL)
	snprintf(strDirName, sizeof(strDirName), FTP_ROOT_PATH "%s", list->dir_name);	//semgrep	sprintf(strDirName, FTP_ROOT_PATH "%s", list->dir_name);
	else
		snprintf(strDirName, sizeof(strDirName), "%s", list->dir_name);	//semgrep	sprintf(strDirName, "%s", list->dir_name);

	if (DebugCheckFunc(DEBUG_3TH_COMPRESS_DOWNLOAD, DEBUG_2ND_TX_ENABLE))
		fw_dbgf(D_INFO, VT_MAGENTA "[DIR] %s\n" VT_END, strDirName);

	dir = opendir(strDirName);

	// Not a directory or doesn't exist
	if (dir == NULL)
	{
		ret = ERR_FAIL;
	}
	else
	{
		while ((d = readdir(dir)) != NULL)
		{
			if (d->d_type == DT_REG)
			{
				n++;		// file count
				ret = ERR_SUCCESS;
			}
		}

		rewinddir(dir);

		if (list->count != 0)
		{
			free(list->file_info);
		}

		list->file_info = TK_ALLOC_SAFE( ST_File_Information, n );	//semgrep	list->file_info = (ST_File_Information *)calloc(n, sizeof(ST_File_Information));
		list->count = n;
		if (0 < n && list->file_info == NULL)
		{
			ret = ERR_FAIL;
			closedir(dir);
			return ret;
		}

		if (DebugCheckFunc(DEBUG_3TH_COMPRESS_DOWNLOAD, DEBUG_2ND_TX_ENABLE))
			fw_dbgf(D_INFO, VT_MAGENTA "[count] ** %d **\n" VT_END, list->count);

		n = 0;
		while ((d = readdir(dir)) != NULL)
		{
			if (d->d_type == DT_REG)
			{
				snprintf(list->file_info[n].file_name, FILE_NAME_SIZE_MAX, "%s", d->d_name);

				if (strlen(d->d_name) >= FILE_NAME_SIZE_MAX)
				{
					list->file_info[n].file_name[FILE_NAME_SIZE_MAX - 1] = '\0';
				}

				snprintf(strFullFileName, sizeof(strFullFileName), "%s/%s", strDirName, d->d_name);	//semgrep	sprintf(strFullFileName, "%s/%s", strDirName, d->d_name);

				if ((fd = open(strFullFileName, O_RDONLY)) != -1)
				{
					list->file_info[n].size = get_file_size(fd); 
					close(fd);
				}

				if (DebugCheckFunc(DEBUG_3TH_COMPRESS_DOWNLOAD, DEBUG_2ND_TX_ENABLE))
					fw_dbgf(D_INFO, VT_MAGENTA "  [FILE] %s\n" VT_END, list->file_info[n].file_name);
				if (DebugCheckFunc(DEBUG_3TH_COMPRESS_DOWNLOAD, DEBUG_2ND_TX_ENABLE))
					fw_dbgf(D_INFO, VT_MAGENTA "  [SIZE] %ld\n" VT_END, list->file_info[n].size);
				n++;
			}
		}

		closedir(dir);
	}

	return ret;
}

char *get_dir_name_by_amp_type (AMP_INDEX amp_type)
{
	char *ret = NULL;

	if (amp_type < PAU_TOTAL_INX_MAX)
	{
		if (amp_type & 0x02)
		{
			ret = (char *)strAmpTypePath[1];
		}
		else
		{
			ret = (char *)strAmpTypePath[0];
		}
	}

	return ret;
}

int get_dir_name (int target, int mfrType, int ampMfrType, int amp_type, char *dir_name)
{
	char strTemp[PATH_NAME_SIZE_MAX] = {0,};
	char *pTemp = NULL;
	int ret = ERR_SUCCESS;

	if (target >= SEARCH_MODE_MAX)
	{
		ret = ERR_FAIL;
		goto exit;
	}

	snprintf(strTemp, sizeof(strTemp), REMOTE_FIRMWARE_PATH "%s", COMPRESSED_FILE_PATH);
	if ((pTemp = (char *)strSearchTarget[target]) != NULL)
	{
		snprintf(strTemp + strlen(strTemp), sizeof(strTemp) - strlen(strTemp), "/%s", pTemp);
	}
	else
	{
		ret = ERR_FAIL;
		goto exit;
	}

	if (mfrType == -1)
	{
		snprintf(strTemp + strlen(strTemp), sizeof(strTemp) - strlen(strTemp), "/%s", strDefaultMfrPath);
	}
	else if ((pTemp = (char *)strMfrPath[mfrType]) != NULL)
	{
		snprintf(strTemp + strlen(strTemp), sizeof(strTemp) - strlen(strTemp), "/%s", pTemp);
	}
	else
	{
		ret = ERR_FAIL;
		goto exit;
	}

	if (ampMfrType == -1)
	{
		ampMfrType = 0;
		switch (amp_type)
		{
		case PAU_WLTE21_S_INX:
			ampMfrType = g_IRoSts->FwdAmpManufacture_WLte21_S;
			break;
		case PAU_2G_LTE08_S_INX:
			ampMfrType = g_IRoSts->FwdAmpManufacture_2G_Lte08_S;
			break;
		case PAU_LTE18_S_INX:
			ampMfrType = g_IRoSts->FwdAmpManufacture_Lte18_S;
			break;
		case PAU_LTE26_S_INX:
			ampMfrType = g_IRoSts->FwdAmpManufacture_Lte26_S;
			break;
		case PAU_WLTE21_M_INX:
			ampMfrType = g_IRoSts->FwdAmpManufacture_WLte21_M;
			break;
		case PAU_LTE08_M_INX:
			ampMfrType = g_IRoSts->FwdAmpManufacture_Lte08_M;
			break;
		case PAU_LTE18_M_INX:
			ampMfrType = g_IRoSts->FwdAmpManufacture_Lte18_M;
			break;
		case PAU_LTE26_M_INX:
			ampMfrType = g_IRoSts->FwdAmpManufacture_Lte26_M;
			break;

		}
	}

	if (ampMfrType > AmpNull)
	{
		if ((pTemp = (char *)strAmpMfrPath[ampMfrType]) != NULL)
		{
			snprintf(strTemp + strlen(strTemp), sizeof(strTemp) - strlen(strTemp), "/%s", pTemp);
		}
		else
		{
			ret = ERR_FAIL;
			goto exit;
		}

		if ((pTemp = get_dir_name_by_amp_type(amp_type)) != NULL)
		{
			snprintf(strTemp + strlen(strTemp), sizeof(strTemp) - strlen(strTemp), "/%s", pTemp);
		}
		else
		{
			ret = ERR_FAIL;
			goto exit;
		}
	}
	else	//2015-07-13
	{
		ret = ERR_FAIL;
	}

exit:
	if (ret != ERR_FAIL)
		snprintf(dir_name, PATH_NAME_SIZE_MAX, "%s", (char *)strTemp);

	if (DebugCheckFunc(DEBUG_3TH_COMPRESS_DOWNLOAD, DEBUG_2ND_TX_ENABLE))
		fw_dbgf(D_INFO, VT_MAGENTA "[SEARCH DIR] %s\n" VT_END, dir_name);
	return ret;
}





////////////////////////
void FwUpdateModeSetFunc(INT8U UpdateMode)		//iRO Rcu
{
	g_SysSts->FwUpdateMode = UpdateMode;
}
INT8U FwUpdateModeGetFunc(void)		//iRO Rcu
{
	return g_SysSts->FwUpdateMode;
}


INT8U GetRoAmpFwState( INT8U AmpInx )
{
	INT8U Ret = DL_STATE_IDLE;	
	switch(AmpInx)
	{	
		case PAU_WLTE21_S_INX:
			Ret = g_IRoSts->AmpDlState_WLte21_S[0];
		break;
		case PAU_2G_LTE08_S_INX:
			Ret = g_IRoSts->AmpDlState_2G_Lte08_S[0];
		break;
		case PAU_LTE18_S_INX:
			Ret = g_IRoSts->AmpDlState_Lte18_S[0];
		break;
		case PAU_LTE26_S_INX:
			Ret = g_IRoSts->AmpDlState_Lte26_S[0];
		break;
		case PAU_WLTE21_M_INX:
			Ret = g_IRoSts->AmpDlState_WLte21_M[0];
		break;
		case PAU_LTE08_M_INX:
			Ret = g_IRoSts->AmpDlState_Lte08_M[0];
		break;
		case PAU_LTE18_M_INX:
			Ret = g_IRoSts->AmpDlState_Lte18_M[0];
		break;
		case PAU_LTE26_M_INX:
			Ret = g_IRoSts->AmpDlState_Lte26_M[0];
		break;

	}

	return Ret;
}

void SetRoRcuFwState(INT8U State, INT8U Percent)
{
	g_IRoSts->MhsRoRcuDlState[0] = State;
	g_IRoSts->MhsRoRcuDlState[1] = Percent;						
}

INT8U GetRoRcuFwState( void )
{
	return g_IRoSts->MhsRoRcuDlState[0];
}

INT8U AllSameFwStateCheck(INT8U State)
{
	INT8U Ret = FALSE;

	if (GetiRoRcuType() == __MiBOS_IRO_MIMO)
	{
		if ( (GetRoRcuFwState() 					== State) && 
		 	 (g_IRoSts->MhsRoDtuFwDlState[0] 		== State) &&	//DTU SISO
		 	 (g_IRoSts->MhsRoDtuFpga1DlState[0] 	== State) &&	//DTU SISO
		 	 (g_IRoSts->MhsRoDtuFwDlState_M[0] 		== State) &&	//DTU MIMO
		 	 (g_IRoSts->MhsRoDtuFpga1DlState_M[0] 	== State) &&	//DTU MIMO
		 	 (GetRoAmpFwState(PAU_WLTE21_S_INX) 	== State) &&
		 	 (GetRoAmpFwState(PAU_2G_LTE08_S_INX) 	== State) &&
		 	 (GetRoAmpFwState(PAU_LTE18_S_INX) 		== State) &&
		 	 (GetRoAmpFwState(PAU_LTE26_S_INX) 		== State) &&
		 	 (GetRoAmpFwState(PAU_WLTE21_M_INX) 	== State) &&
		 	 (GetRoAmpFwState(PAU_LTE08_M_INX) 		== State) &&
		 	 (GetRoAmpFwState(PAU_LTE18_M_INX) 		== State) &&
		 	 (GetRoAmpFwState(PAU_LTE26_M_INX) 		== State) &&
		 	 (g_IRoSts->PsuDlState[0] 				== State) )		// NACK
		{
			Ret = TRUE;
		}
		else
		{
			Ret = FALSE;
		}
	}
	else	//Siso
	{
		if ( (GetRoRcuFwState() 					== State) && 
		 	 (g_IRoSts->MhsRoDtuFwDlState[0] 		== State) &&	//DTU SISO
		 	 (g_IRoSts->MhsRoDtuFpga1DlState[0] 	== State) &&	//DTU SISO
		 	 (GetRoAmpFwState(PAU_WLTE21_S_INX) 	== State) &&
		 	 (GetRoAmpFwState(PAU_2G_LTE08_S_INX) 	== State) &&
		 	 (GetRoAmpFwState(PAU_LTE18_S_INX) 		== State) &&
		 	 (GetRoAmpFwState(PAU_LTE26_S_INX) 		== State) &&
		 	 (g_IRoSts->PsuDlState[0] 				== State) )		// NACK
		{
			Ret = TRUE;
		}
		else
		{
			Ret = FALSE;
		}
	}

	return Ret;
}

INT8U OnceFwStateCheck(INT8U State)
{
	INT8U Ret = FALSE;

	if (GetiRoRcuType() == __MiBOS_IRO_MIMO)
	{
		if ( (GetRoRcuFwState() 					== State) || 
		 	 (g_IRoSts->MhsRoDtuFwDlState[0] 		== State) ||	//DTU SISO
		 	 (g_IRoSts->MhsRoDtuFpga1DlState[0] 	== State) ||	//DTU SISO
		 	 (g_IRoSts->MhsRoDtuFwDlState_M[0] 		== State) ||	//DTU MIMO
		 	 (g_IRoSts->MhsRoDtuFpga1DlState_M[0] 	== State) ||	//DTU MIMO
		 	 (GetRoAmpFwState(PAU_WLTE21_S_INX) 	== State) ||
		 	 (GetRoAmpFwState(PAU_2G_LTE08_S_INX) 	== State) ||
		 	 (GetRoAmpFwState(PAU_LTE18_S_INX) 		== State) ||
		 	 (GetRoAmpFwState(PAU_LTE26_S_INX) 		== State) ||
		 	 (GetRoAmpFwState(PAU_WLTE21_M_INX) 	== State) ||
		 	 (GetRoAmpFwState(PAU_LTE08_M_INX) 		== State) ||
		 	 (GetRoAmpFwState(PAU_LTE18_M_INX) 		== State) ||
		 	 (GetRoAmpFwState(PAU_LTE26_M_INX) 		== State) ||
		 	 (g_IRoSts->PsuDlState[0] 				== State) )		// NACK
		{
			Ret = TRUE;
		}
		else
		{
			Ret = FALSE;
		}
	}
	else	//Siso
	{
		if ( (GetRoRcuFwState() 					== State) || 
		 	 (g_IRoSts->MhsRoDtuFwDlState[0] 		== State) ||	//DTU SISO
		 	 (g_IRoSts->MhsRoDtuFpga1DlState[0] 	== State) ||	//DTU SISO
		 	 (GetRoAmpFwState(PAU_WLTE21_S_INX) 	== State) ||
		 	 (GetRoAmpFwState(PAU_2G_LTE08_S_INX) 	== State) ||
		 	 (GetRoAmpFwState(PAU_LTE18_S_INX) 		== State) ||
		 	 (GetRoAmpFwState(PAU_LTE26_S_INX) 		== State) ||
		 	 (g_IRoSts->PsuDlState[0] 				== State) )		// NACK
		{
			Ret = TRUE;
		}
		else
		{
			Ret = FALSE;
		}
	}

	return Ret;
}

INT8U DtuSameFwStateCheck(INT8U State)
{
	INT8U Ret = FALSE;

	if (GetiRoRcuType() == __MiBOS_IRO_MIMO)
	{
		if ( (g_IRoSts->MhsRoDtuFwDlState[0] 		== State) &&	//DTU SISO
		 	 (g_IRoSts->MhsRoDtuFpga1DlState[0] 	== State) &&	//DTU SISO
		 	 (g_IRoSts->MhsRoDtuFwDlState_M[0] 		== State) &&	//DTU MIMO
		 	 (g_IRoSts->MhsRoDtuFpga1DlState_M[0] 	== State) )		// NACK
		{
			Ret = TRUE;
		}
		else
		{
			Ret = FALSE;
		}
	}
	else	//Siso
	{
		if ( (g_IRoSts->MhsRoDtuFwDlState[0] 		== State) &&	//DTU SISO
		 	 (g_IRoSts->MhsRoDtuFpga1DlState[0] 	== State) )		// NACK
		{
			Ret = TRUE;
		}
		else
		{
			Ret = FALSE;
		}
	}

	return Ret;
}

INT8U AllSameFwApplyCheck(void)
{
	INT8U Ret = FALSE;

	if (GetiRoRcuType() == __MiBOS_IRO_MIMO)
	{
		if ( (g_SysSts->FwApplyFlag[FW_APPLY_PAU_WLTE21_S_INX] 		== TRUE) &&
			 (g_SysSts->FwApplyFlag[FW_APPLY_PAU_2G_LTE08_S_INX] 	== TRUE) &&
			 (g_SysSts->FwApplyFlag[FW_APPLY_PAU_LTE18_S_INX] 		== TRUE) &&
			 (g_SysSts->FwApplyFlag[FW_APPLY_PAU_LTE26_S_INX] 		== TRUE) &&
			 (g_SysSts->FwApplyFlag[FW_APPLY_PAU_WLTE21_M_INX] 		== TRUE) &&
			 (g_SysSts->FwApplyFlag[FW_APPLY_PAU_LTE08_M_INX] 		== TRUE) &&
			 (g_SysSts->FwApplyFlag[FW_APPLY_PAU_LTE18_M_INX] 		== TRUE) &&
			 (g_SysSts->FwApplyFlag[FW_APPLY_PAU_LTE26_M_INX] 		== TRUE) &&
			 (g_SysSts->FwApplyFlag[FW_APPLY_DTU_SISO_INX] 			== TRUE) &&
			 (g_SysSts->FwApplyFlag[FW_APPLY_DTU_MIMO_INX] 			== TRUE) &&
			 (g_SysSts->FwApplyFlag[FW_APPLY_PSU_INX] 				== TRUE) )	
		{
			Ret = TRUE;
		}
		else
		{
			Ret = FALSE;
		}
	}
	else	//Siso
	{
		if ( (g_SysSts->FwApplyFlag[FW_APPLY_PAU_WLTE21_S_INX] 		== TRUE) &&
			 (g_SysSts->FwApplyFlag[FW_APPLY_PAU_2G_LTE08_S_INX] 	== TRUE) &&
			 (g_SysSts->FwApplyFlag[FW_APPLY_PAU_LTE18_S_INX] 		== TRUE) &&
			 (g_SysSts->FwApplyFlag[FW_APPLY_PAU_LTE26_S_INX] 		== TRUE) &&
			 (g_SysSts->FwApplyFlag[FW_APPLY_DTU_SISO_INX] 			== TRUE) &&
			 (g_SysSts->FwApplyFlag[FW_APPLY_PSU_INX] 				== TRUE) )		
		{
			Ret = TRUE;
		}
		else
		{
			Ret = FALSE;
		}
	}

	return Ret;
}

INT8U OnceFwApplyNackCheck(void)
{
	INT8U Ret = FALSE;

	if (GetiRoRcuType() == __MiBOS_IRO_MIMO)
	{
		if ( (g_SysSts->FwApplyNackVal[FW_APPLY_PAU_WLTE21_S_INX] 	== NACK) ||
		 	 (g_SysSts->FwApplyNackVal[FW_APPLY_PAU_2G_LTE08_S_INX] == NACK) ||
		 	 (g_SysSts->FwApplyNackVal[FW_APPLY_PAU_LTE18_S_INX] 	== NACK) ||
		 	 (g_SysSts->FwApplyNackVal[FW_APPLY_PAU_LTE26_S_INX] 	== NACK) ||
		 	 (g_SysSts->FwApplyNackVal[FW_APPLY_PAU_WLTE21_M_INX] 	== NACK) ||
		 	 (g_SysSts->FwApplyNackVal[FW_APPLY_PAU_LTE08_M_INX] 	== NACK) ||
		 	 (g_SysSts->FwApplyNackVal[FW_APPLY_PAU_LTE18_M_INX] 	== NACK) ||
		 	 (g_SysSts->FwApplyNackVal[FW_APPLY_PAU_LTE26_M_INX] 	== NACK) ||
		 	 (g_SysSts->FwApplyNackVal[FW_APPLY_DTU_SISO_INX] 		== NACK) ||
		 	 (g_SysSts->FwApplyNackVal[FW_APPLY_DTU_MIMO_INX] 		== NACK) ||
		 	 (g_SysSts->FwApplyNackVal[FW_APPLY_PSU_INX] 			== NACK) )	
		{
			Ret = TRUE;
		}
		else
		{
			Ret = FALSE;
		}
	}
	else	//Siso
	{
		if ( (g_SysSts->FwApplyNackVal[FW_APPLY_PAU_WLTE21_S_INX] 	== NACK) ||
		 	 (g_SysSts->FwApplyNackVal[FW_APPLY_PAU_2G_LTE08_S_INX] == NACK) ||
		 	 (g_SysSts->FwApplyNackVal[FW_APPLY_PAU_LTE18_S_INX] 	== NACK) ||
		 	 (g_SysSts->FwApplyNackVal[FW_APPLY_PAU_LTE26_S_INX] 	== NACK) ||
		 	 (g_SysSts->FwApplyNackVal[FW_APPLY_DTU_SISO_INX] 		== NACK) ||
		 	 (g_SysSts->FwApplyNackVal[FW_APPLY_PSU_INX] 			== NACK) )		
		{
			Ret = TRUE;
		}
		else
		{
			Ret = FALSE;
		}
	}

	return Ret;
}


INT8U FwApplyFunc(INT8U *RecvData, ST_ProtocolPtr *nPtr)
{
	INT8U Ret = NACK;
	INT8U WaitCnt = 0;
	INT8U AmpInx = 0;
	INT8U i = 0;

	g_SysSts->FwUpdateSts.TimeRecvVal = RecvData[1];
	if (g_SysSts->FwUpdateSts.TimeRecvVal > 4) g_SysSts->FwUpdateSts.TimeRecvVal = 4;


	//2016-11-08	if ((AllSameFwStateCheck(DL_STATE_IDLE) == TRUE) || (WRCS_DownLoadGiveupTimerSet(FALSE) == TRUE))			// NACK
	if ((AllSameFwStateCheck(DL_STATE_IDLE) == TRUE) || (WRCS_DownLoadGiveupTimerSet(C_DL_TOTAL_MDL_INX_RETURN) != FALSE))			// NACK, �ٿ�ε� �� 
	{
		Ret = NACK;	

		if (DebugCheckFunc(DEBUG_3TH_FW_APPLY, DEBUG_2ND_TX_ENABLE))
			fw_dbgf( D_COM_CK, VT_RED "AllSameFwStateCheck(DL_STATE_IDLE) NACK[%d] \n" VT_END, Ret);

		goto FW_APPLY_END;
	}

	if (RecvData[0] == FW_UPDATE_APPLY)
	{
		if ( (OnceFwStateCheck(DL_STATE_DL_FAIL) == TRUE) 	 || 
			 (OnceFwStateCheck(DL_STATE_DL_ING) == TRUE) 	 ||
			 (OnceFwStateCheck(DL_STATE_RESET_WAIT) == TRUE) )		// NACK
		{
			Ret = NACK;	

		if (DebugCheckFunc(DEBUG_3TH_FW_APPLY, DEBUG_2ND_TX_ENABLE))
			fw_dbgf( D_COM_CK, VT_RED "FW_UPDATE_APPLY OnceFwStateCheck(DL_STATE_DL_FAIL)[%d], DL_STATE_DL_FAIL[%d] DL_STATE_DL_ING[%d] NACK[%d] \n" VT_END, 
						OnceFwStateCheck(DL_STATE_DL_FAIL), OnceFwStateCheck(DL_STATE_RESET_WAIT), OnceFwStateCheck(DL_STATE_DL_ING), Ret);
			
			goto FW_APPLY_END;
		}
	}
	else if (RecvData[0] == FW_UPDATE_CANCEL)
	{
		if (OnceFwStateCheck(DL_STATE_DL_ING) == TRUE)   		// NACK
		{
			Ret = NACK;	

			if (DebugCheckFunc(DEBUG_3TH_FW_APPLY, DEBUG_2ND_TX_ENABLE))
				fw_dbgf( D_COM_CK, VT_RED "FW_UPDATE_CANCEL OnceFwStateCheck(DL_STATE_DL_ING)[%d] NACK[%d] \n" VT_END, 
							OnceFwStateCheck(DL_STATE_DL_ING), Ret);
			
			goto FW_APPLY_END;
		}
	}	
	
	//1. FW Apply Check or FW Apply Cmd Send

	//DTU
	if (DtuSameFwStateCheck(DL_STATE_IDLE) == TRUE)
	{
		//State == IDLE Send x
		if (GetiRoRcuType() == __MiBOS_IRO_MIMO)
		{
			g_SysSts->FwApplyFlag[FW_APPLY_DTU_SISO_INX] = TRUE;
			g_SysSts->FwApplyNackVal[FW_APPLY_DTU_SISO_INX] = ACK;
			g_SysSts->FwApplyFlag[FW_APPLY_DTU_MIMO_INX] = TRUE;
			g_SysSts->FwApplyNackVal[FW_APPLY_DTU_MIMO_INX] = ACK;
		}
		else
		{
			g_SysSts->FwApplyFlag[FW_APPLY_DTU_SISO_INX] = TRUE;
			g_SysSts->FwApplyNackVal[FW_APPLY_DTU_SISO_INX] = ACK;
		}
	}
	else	
	{
		//Init
		if (GetiRoRcuType() == __MiBOS_IRO_MIMO)
		{
			g_SysSts->FwApplyFlag[FW_APPLY_DTU_SISO_INX] = FALSE;
			g_SysSts->FwApplyNackVal[FW_APPLY_DTU_SISO_INX] = NACK;
			g_SysSts->FwApplyFlag[FW_APPLY_DTU_MIMO_INX] = FALSE;
			g_SysSts->FwApplyNackVal[FW_APPLY_DTU_MIMO_INX] = NACK;
		}
		else
		{
			g_SysSts->FwApplyFlag[FW_APPLY_DTU_SISO_INX] = FALSE;
			g_SysSts->FwApplyNackVal[FW_APPLY_DTU_SISO_INX] = NACK;
		}


		//Send
		memcpy((INT8U *)&g_OduCtrl[DTU_SISO].FwApply[0], (INT8U *)&RecvData[0], 2);
		g_OduCtrl[DTU_SISO].Flag.FwApply = SET;

		if (GetiRoRcuType() == __MiBOS_IRO_MIMO)
		{
			memcpy((INT8U *)&g_OduCtrl[DTU_MIMO].FwApply[0], (INT8U *)&RecvData[0], 2);
			g_OduCtrl[DTU_MIMO].Flag.FwApply = SET;
		}
	}
	
	//AMP
	if (GetiRoRcuType() == __MiBOS_IRO_MIMO)
	{
		for (AmpInx = FW_APPLY_PAU_WLTE21_S_INX; AmpInx <= FW_APPLY_PAU_LTE26_M_INX; AmpInx++)
		{
			if (GetRoAmpFwState(AmpInx) == DL_STATE_IDLE)
			{
				g_SysSts->FwApplyFlag[AmpInx] = TRUE;
				g_SysSts->FwApplyNackVal[AmpInx] = ACK;
			}
			else	
			{
				//Init
				g_SysSts->FwApplyFlag[AmpInx] = FALSE;
				g_SysSts->FwApplyNackVal[AmpInx] = NACK;

				//Send
				memcpy((INT8U *)&g_PauCtrl[AmpInx].Amp_FwApply.FwApply[0], (INT8U *)&RecvData[0], 2);
				g_PauCtrl[AmpInx].Amp_FwApply.Flag.FwApply = SET;
			}
		}
	}
	else
	{
		for (AmpInx = FW_APPLY_PAU_WLTE21_S_INX; AmpInx <= FW_APPLY_PAU_LTE26_S_INX; AmpInx++)
		{
			if (GetRoAmpFwState(AmpInx) == DL_STATE_IDLE)
			{
				g_SysSts->FwApplyFlag[AmpInx] = TRUE;
				g_SysSts->FwApplyNackVal[AmpInx] = ACK;
			}
			else	
			{
				//Init
				g_SysSts->FwApplyFlag[AmpInx] = FALSE;
				g_SysSts->FwApplyNackVal[AmpInx] = NACK;

				//Send
				memcpy((INT8U *)&g_PauCtrl[AmpInx].Amp_FwApply.FwApply[0], (INT8U *)&RecvData[0], 2);
				g_PauCtrl[AmpInx].Amp_FwApply.Flag.FwApply = SET;
			}
		}
	}
	//PSU
	if (g_IRoSts->PsuDlState[0] == DL_STATE_IDLE)
	{
		g_SysSts->FwApplyFlag[FW_APPLY_PSU_INX] = TRUE;
		g_SysSts->FwApplyNackVal[FW_APPLY_PSU_INX] = ACK;
	}
	else	
	{
		//Init
		g_SysSts->FwApplyFlag[FW_APPLY_PSU_INX] = FALSE;
		g_SysSts->FwApplyNackVal[FW_APPLY_PSU_INX] = NACK;

		//Send
		memcpy((INT8U *)&g_PsuCtrl->FwApply[0], (INT8U *)&RecvData[0], 2);
		g_PsuCtrl->Flag.FwApply = SET;
	}



	//2. FW Apply Rsps Wait
	while(1)	// DTU Rsps 3Sec Wait
	{
		if (WaitCnt++> 40)  //Dtu Rsps 4Sec Time out
		{
			for (i = FW_APPLY_PAU_WLTE21_S_INX; i < FW_APPLY_MAX; i++)
			{
				if (GetiRoRcuType() == __MiBOS_IRO_MIMO)
				{
					for (i = FW_APPLY_PAU_WLTE21_S_INX; i < FW_APPLY_MAX; i++)
					{
						if (g_SysSts->FwApplyFlag[i] != TRUE) g_SysSts->FwApplyNackVal[i] = NACK;
					}	
				}
				else //Siso
				{
					if ( (i != FW_APPLY_PAU_WLTE21_M_INX) &&
						 (i != FW_APPLY_PAU_LTE08_M_INX)  &&
						 (i != FW_APPLY_PAU_LTE18_M_INX)  &&
						 (i != FW_APPLY_PAU_LTE26_M_INX)  &&
						 (i != FW_APPLY_DTU_MIMO_INX) 	  )
					{
						if (g_SysSts->FwApplyFlag[i] != TRUE) g_SysSts->FwApplyNackVal[i] = NACK;
					}
				}
			}		
			break;
		}

		if ( AllSameFwApplyCheck() == TRUE )
		{
			//All Reps Recv
			break;
		}
			
		sys_sleep(100);
	}     

	if ( AllSameFwApplyCheck() == TRUE )		//Rsps Recv Or ������
	{
		if (OnceFwApplyNackCheck() == TRUE) //FAIL
		{	
			Ret = NACK;
			if (RecvData[0] == FW_UPDATE_CANCEL)
			{
				SetRoRcuFwState(DL_STATE_IDLE, 0);
				TimerCancel(TimerFwUpdate);
				g_SysSts->FwUpdateSts.FwUpdate = FW_UPDATE_CANCEL;				
			}

			if (DebugCheckFunc(DEBUG_3TH_FW_APPLY, DEBUG_2ND_TX_ENABLE))
				fw_dbgf( D_COM_CK, VT_RED "AllSameFwApplyCheck[%d], OnceFwApplyNackCheck[%d] NACK[%d] \n" VT_END, 
							AllSameFwApplyCheck(), OnceFwApplyNackCheck(), Ret);
		}
		else
		{
			switch(RecvData[0])
			{
				case FW_UPDATE_CANCEL:
					if ( (GetRoRcuFwState() == DL_STATE_DL_WAIT) || 
						 (GetRoRcuFwState() == DL_STATE_DL_FAIL) ||
						 (GetRoRcuFwState() == DL_STATE_RESET_WAIT) )
					{
						Ret = ACK;	
						SetRoRcuFwState(DL_STATE_IDLE, 0);
						
						if (DebugCheckFunc(DEBUG_3TH_FW_APPLY, DEBUG_2ND_TX_ENABLE))
							fw_dbgf( D_COM_CK, VT_GREEN "FW_UPDATE_CANCEL[%d] ACK[%d] \n" VT_END,GetRoRcuFwState(), Ret);
						
					}
					else if (GetRoRcuFwState() == DL_STATE_IDLE)
					{	
						Ret = NACK;	
						if (DebugCheckFunc(DEBUG_3TH_FW_APPLY, DEBUG_2ND_TX_ENABLE))
							fw_dbgf( D_COM_CK, VT_RED "GetRoRcuFwState[%d] NACK[%d] \n" VT_END,GetRoRcuFwState(), Ret);
						
					}
					
					//UpdateDataCount = 0;
					TimerCancel(TimerFwUpdate);
					g_SysSts->FwUpdateSts.FwUpdate = FW_UPDATE_CANCEL;
				break;

				case FW_UPDATE_APPLY:
					if (TimerAlive(TimerFwUpdate) != FALSE)
					{
						Ret = NACK;	
						if (DebugCheckFunc(DEBUG_3TH_FW_APPLY, DEBUG_2ND_TX_ENABLE))
							fw_dbgf( D_COM_CK, VT_RED "TimerAlive(TimerFwUpdate) NACK[%d] \n" VT_END,TimerAlive(TimerFwUpdate), Ret);
						
					}
					else
					{
						if (GetRoRcuFwState() == DL_STATE_DL_WAIT)
						{
							Ret = ACK;	
							
							if (RecvData[1] >= 4) RecvData[1] = 4;		// Max 4 Min
							SetRoRcuFwState(DL_STATE_RESET_WAIT, (RecvData[1]*60));
							TimerRegist(TimerFwUpdate, Time1Min*RecvData[1]);

							g_SysSts->FwUpdateSts.FwUpdate = FW_UPDATE_APPLY;
							g_SysSts->FwUpdateSts.Delay = RecvData[1]*60;	//Sec

							if (DebugCheckFunc(DEBUG_3TH_FW_APPLY, DEBUG_2ND_TX_ENABLE))
								fw_dbgf( D_COM_CK, VT_GREEN "GetRoRcuFwState[%d] DL_STATE_DL_WAIT ACK[%d] \n" VT_END,GetRoRcuFwState(), Ret);
						}
						else
						{
							Ret = ACK;	//2018-05-29 2018 PNCR			NACK;	
							
							if (DebugCheckFunc(DEBUG_3TH_FW_APPLY, DEBUG_2ND_TX_ENABLE))
								fw_dbgf( D_COM_CK, VT_RED "GetRoRcuFwState[%d] DL_STATE_DL_WAIT NACK[%d] \n" VT_END,GetRoRcuFwState(), Ret);
							
						}
					}

				break;
			}
		}
	}
	else
	{
		if (DebugCheckFunc(DEBUG_3TH_FW_APPLY, DEBUG_2ND_TX_ENABLE))
		{
			fw_dbgf( D_COM_CK, VT_RED "AllSameFwApplyCheck()[%d] NACK[%d] \n" VT_END,AllSameFwApplyCheck(), Ret);
			for ( i = 0; i < FW_APPLY_MAX; i++)
			{
				fw_dbgf( D_COM_CK, VT_RED "i[%d] FwApplyFlag[%d] FwApplyNackVal[%d] \n" VT_END, i,g_SysSts->FwApplyFlag[i], g_SysSts->FwApplyNackVal[i]);
			}
		}
	}
FW_APPLY_END:
	if (DebugCheckFunc(DEBUG_3TH_FW_APPLY, DEBUG_2ND_TX_ENABLE))
	{
		for ( i = 0; i < FW_APPLY_MAX; i++)
		{
			fw_dbgf( D_COM_CK, VT_RED "i[%d] FwApplyFlag[%d] FwApplyNackVal[%d] \n" VT_END, i,g_SysSts->FwApplyFlag[i], g_SysSts->FwApplyNackVal[i]);
		}
		fw_dbgf( D_COM_CK, VT_RED "FW_APPLY_END Ret[%d] \n" VT_END, Ret);
	}

	return Ret;
}


//semgrep


void RcuFwApplyCheck(void)
{
	if (g_SysSts->FwUpdateSts.FwUpdate == FW_UPDATE_APPLY)
	{
		if (TimeOverCheck(TimerFwUpdate))		
		{
			ST_APP_Update update_info;

			//WriteEEprom(ResetCaseBp, FWDownReset);

			fw_dbgf( D_DN_CK, VT_RED "FileTpye[0x%x]\n" VT_END, FileTpye);

			if ( FILE_UBOOT_APP_ZIP == FileTpye )
			{
				ST_zip_Info Unzip_Info =   { DOWNLOAD_UBOOT_UNZIP_PATH,
				                             DOWNLOAD_PATH            ,
				                             UBOOT_FIRMWARE_FILE      ,
				                             AGENT_COMPRESS_DOWNLOAD  };		

				fw_dbgf( D_DN_CK, VT_RED "FILE_UBOOT_APP_ZIP UNZIP\n" VT_END);
				command( COMMAND_UNZIP, &Unzip_Info );
			}
			else if ( FILE_ZIP == FileTpye )
			{
				ST_zip_Info Unzip_Info =   { DOWNLOAD_UNZIP_PATH,
				                             DOWNLOAD_PATH      ,
				                             FIRMWARE_FILE      ,
				                             AGENT_COMPRESS_DOWNLOAD  };		

				command( COMMAND_UNZIP, &Unzip_Info );
			}
			else if ( FILE_UBOOT == FileTpye )
			{
#if 0
				g_SysSts->AliveSendFlag = FALSE;
				g_SysSts->IOCheckFlag = FALSE;
				WriteEEprom(ResetCaseBp, FWDownReset);
				sys_sleep(1000);
				Set_GPIO( CPU_ON  , IO_LOW  );
				Set_GPIO( STM_TWD , IO_LOW  );		
				Set_GPIO( STM_TWCK, IO_HIGH );		
#endif
				CpuResetBuffSet(FWDownReset);

						update_info.file_name[FILE_BOOTSTRAP    ][0] = '\0';		//2020-04-28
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
#if 0
				g_SysSts->AliveSendFlag = FALSE;
				g_SysSts->IOCheckFlag = FALSE;
				WriteEEprom(ResetCaseBp, FWDownReset);
				sys_sleep(1000);
				Set_GPIO( CPU_ON  , IO_LOW  );
				Set_GPIO( STM_TWD , IO_LOW  );		
				Set_GPIO( STM_TWCK, IO_HIGH );		
#endif
				CpuResetBuffSet(FWDownReset);

						update_info.file_name[FILE_BOOTSTRAP    ][0] = '\0';		//2020-04-28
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
#if 0
				g_SysSts->AliveSendFlag = FALSE;
				g_SysSts->IOCheckFlag = FALSE;
				WriteEEprom(ResetCaseBp, FWDownReset);
				sys_sleep(1000);
				Set_GPIO( CPU_ON  , IO_LOW  );
				Set_GPIO( STM_TWD , IO_LOW  );		
				Set_GPIO( STM_TWCK, IO_HIGH );		
#endif
				CpuResetBuffSet(FWDownReset);

						update_info.file_name[FILE_BOOTSTRAP    ][0] = '\0';		//2020-04-28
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
#if 0
				g_SysSts->AliveSendFlag = FALSE;
				g_SysSts->IOCheckFlag = FALSE;
				WriteEEprom(ResetCaseBp, FWDownReset);
				sys_sleep(1000);
				Set_GPIO( CPU_ON  , IO_LOW  );
				Set_GPIO( STM_TWD , IO_LOW  );		
				Set_GPIO( STM_TWCK, IO_HIGH );		
#endif
				CpuResetBuffSet(FWDownReset);

						update_info.file_name[FILE_BOOTSTRAP    ][0] = '\0';		//2020-04-28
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


//semgrep

			else	//2015-11-12
			{
				SetRoRcuFwState(DL_STATE_IDLE, 0);
				TimerCancel(TimerFwUpdate);
				g_SysSts->FwUpdateSts.FwUpdate = FW_UPDATE_CANCEL;		
			}
			
// [E]

		}
	}
}

//////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////
#endif /* NEVER */


#if 1
//////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////
// U-BOOT
//////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////
void WRCS_UBOOT_ZIP_RCU_File_Check (void)
{
	ST_File_List *list = g_UBOOTZIP_RCU_File_List;
	int i=0;
	int res = 0;

	if (get_Uboot_dir_name(list->dir_name) == ERR_SUCCESS)
	{
		if (is_empty_dir(NULL, list->dir_name))
			get_Uboot_dir_name(list->dir_name);
		
		if (get_Uboot_file_list_indir(list) == ERR_SUCCESS)
		{
			for (i=0; i<list->count; i++)
			{
				if ((res = UBOOT_ZIP_Remove_File_Tag(list->dir_name, list->file_info[i].file_name)) >= 0)
				{
					list->file_info[i].type = res;

					if (res == FILE_TYPE_RCU_KERNEL)
					{
						snprintf(list->file_info[i].file_name, FILE_NAME_SIZE_MAX, "%s", KERNEL_FILE);
						//sys_cp(DOWNLOAD_PATH, list->dir_name, KERNEL_FILE, 0);		//2015-07-13
					}
					else if (res == FILE_TYPE_RCU_RFS)
					{
						snprintf(list->file_info[i].file_name, FILE_NAME_SIZE_MAX, "%s", RFS_FILE);
						//sys_cp(DOWNLOAD_PATH, list->dir_name, RFS_FILE, 0);		//2015-07-13
					}
					else if (res == FILE_TYPE_RCU_APP)
					{
						snprintf(list->file_info[i].file_name, FILE_NAME_SIZE_MAX, "%s", APP_FILE);
						//sys_cp(DOWNLOAD_PATH, list->dir_name, APP_FILE, 0);		//2015-07-13
					}
					else if (res == FILE_TYPE_RCU_UBOOT)	//2015-07-13
					{
						snprintf(list->file_info[i].file_name, FILE_NAME_SIZE_MAX, "%s", UBOOT_FILE);
						//sys_cp(DOWNLOAD_PATH, list->dir_name, UBOOT_FILE, 0);
					}

					if (DebugCheckFunc(DEBUG_3TH_UBOOT_ZIP_DOWNLOAD, DEBUG_2ND_TX_ENABLE))
						fw_dbgf(D_INFO, VT_GREEN "[CHANGE FILE NAME] %s\n" VT_END, list->file_info[i].file_name);
											
				}


				if (DebugCheckFunc(DEBUG_3TH_UBOOT_ZIP_DOWNLOAD, DEBUG_2ND_TX_ENABLE))
					fw_dbgf(D_INFO, VT_GREEN "type [0x%x]\n" VT_END, res);
				
			}

			WRCS_UBOOT_ZIP_RCU_Update();
		}
	}
}

int get_Uboot_dir_name (char *dir_name)
{
	int ret = ERR_SUCCESS;

	snprintf(dir_name, PATH_NAME_SIZE_MAX, "%s", DOWNLOAD_UBOOT_UNZIP_PATH);	//semgrep	sprintf(dir_name, "%s", DOWNLOAD_UBOOT_UNZIP_PATH);
	
	if (DebugCheckFunc(DEBUG_3TH_UBOOT_ZIP_DOWNLOAD, DEBUG_2ND_TX_ENABLE))
		fw_dbgf(D_INFO, VT_MAGENTA "[SEARCH DIR] %s\n" VT_END, dir_name);
		
	return ret;
}

int get_Uboot_file_list_indir (ST_File_List *list)
{
	int n = 0;
	int ret = ERR_NOT_FOUND_FILE;
	struct dirent *d = NULL;
	DIR *dir = NULL;
	int fd = 0;
	char strFullFileName[PATH_NAME_SIZE_MAX] = {0,};
	char strDirName[PATH_NAME_SIZE_MAX] = {0,};

	snprintf(strDirName, sizeof(strDirName), "%s", list->dir_name);	//semgrep	sprintf(strDirName, "%s", list->dir_name);

	if (DebugCheckFunc(DEBUG_3TH_UBOOT_ZIP_DOWNLOAD, DEBUG_2ND_TX_ENABLE))
		fw_dbgf(D_INFO, VT_MAGENTA "[DIR] %s\n" VT_END, strDirName);

	dir = opendir(strDirName);

	// Not a directory or doesn't exist
	if (dir == NULL)
	{
		ret = ERR_FAIL;
	}
	else
	{
		while ((d = readdir(dir)) != NULL)
		{
			if (d->d_type == DT_REG)
			{
				n++;		// file count
				ret = ERR_SUCCESS;
			}
		}

		rewinddir(dir);

		if (list->count != 0)
		{
			free(list->file_info);
		}

		list->file_info = TK_ALLOC_SAFE( ST_File_Information, n );	//semgrep	list->file_info = (ST_File_Information *)calloc(n, sizeof(ST_File_Information));
		list->count = n;
		if (0 < n && list->file_info == NULL)
		{
			ret = ERR_FAIL;
			closedir(dir);
			return ret;
		}

		if (DebugCheckFunc(DEBUG_3TH_UBOOT_ZIP_DOWNLOAD, DEBUG_2ND_TX_ENABLE))
			fw_dbgf(D_INFO, VT_MAGENTA "[count] ** %d **\n" VT_END, list->count);

		n = 0;
		while ((d = readdir(dir)) != NULL)
		{
			if (d->d_type == DT_REG)
			{
				snprintf(list->file_info[n].file_name, FILE_NAME_SIZE_MAX, "%s", d->d_name);

				if (strlen(d->d_name) >= FILE_NAME_SIZE_MAX)
				{
					list->file_info[n].file_name[FILE_NAME_SIZE_MAX - 1] = '\0';
				}

				snprintf(strFullFileName, sizeof(strFullFileName), "%s/%s", strDirName, d->d_name);	//semgrep	sprintf(strFullFileName, "%s/%s", strDirName, d->d_name);

				if ((fd = open(strFullFileName, O_RDONLY)) != -1)
				{
					list->file_info[n].size = get_file_size(fd); 
					close(fd);
				}

				if (DebugCheckFunc(DEBUG_3TH_UBOOT_ZIP_DOWNLOAD, DEBUG_2ND_TX_ENABLE))
					fw_dbgf(D_INFO, VT_MAGENTA "  [FILE] %s\n" VT_END, list->file_info[n].file_name);
				if (DebugCheckFunc(DEBUG_3TH_UBOOT_ZIP_DOWNLOAD, DEBUG_2ND_TX_ENABLE))
					fw_dbgf(D_INFO, VT_MAGENTA "  [SIZE] %ld\n" VT_END, list->file_info[n].size);
				n++;
			}
		}

		closedir(dir);
	}

	return ret;
}

void WRCS_UBOOT_ZIP_RCU_Update (void)
{
	ST_APP_Update update_info;
	INT8U upgradable = FALSE;
	ST_File_List *list = g_UBOOTZIP_RCU_File_List;
	char strTemp[PATH_NAME_SIZE_MAX] = {0,};
	int i = 0;
	int type_idx = -1;
	

	update_info.file_name[FILE_UBOOT][0] = '\0';		//2015-07-13
	update_info.file_name[FILE_KERNEL][0] = '\0';
	update_info.file_name[FILE_RFS][0] = '\0';
	update_info.file_name[FILE_APP][0] = '\0';

	for (i=0; i<list->count; i++)
	{
		//snprintf(strTemp, PATH_NAME_SIZE_MAX, "%s/%s", list->dir_name, list->file_info[i].file_name);
		snprintf(strTemp, PATH_NAME_SIZE_MAX, "%s/%s", list->dir_name, list->file_info[i].file_name);
		if (DebugCheckFunc(DEBUG_3TH_UBOOT_ZIP_DOWNLOAD, DEBUG_2ND_TX_ENABLE))
			fw_dbgf(D_INFO, VT_YELLOW "[TARGET NAME] %s\n" VT_END, strTemp);


		if (DebugCheckFunc(DEBUG_3TH_UBOOT_ZIP_DOWNLOAD, DEBUG_2ND_TX_ENABLE))
			fw_dbgf(D_INFO, VT_RED "type[0x%x] \n" VT_END, list->file_info[i].type);

		switch (list->file_info[i].type)
		{
			case FILE_TYPE_RCU_UBOOT:		//2015-07-13
				type_idx = FILE_UBOOT;
				break;
			case FILE_TYPE_RCU_KERNEL:
				type_idx = FILE_KERNEL;
				break;
			case FILE_TYPE_RCU_RFS:
				type_idx = FILE_RFS;
				break;
			case FILE_TYPE_RCU_APP:
				type_idx = FILE_APP;
				if (DebugCheckFunc(DEBUG_3TH_UBOOT_ZIP_DOWNLOAD, DEBUG_2ND_TX_ENABLE))
					fw_dbgf(D_INFO, VT_RED "[Set Result] RCU Complete\n" VT_END);
				break;
			default:
				type_idx = -1;
				break;
		}
		
		if (type_idx != -1)
		{
			snprintf(update_info.file_name[type_idx], FILE_NAME_SIZE_MAX, "%s", list->file_info[i].file_name);
			if (DebugCheckFunc(DEBUG_3TH_UBOOT_ZIP_DOWNLOAD, DEBUG_2ND_TX_ENABLE))
				fw_dbgf(D_INFO, VT_RED "file_name[%d][%s]\n" VT_END, type_idx, list->file_info[i].file_name);
			
			upgradable = TRUE;
		}
	}

	if (strcmp(update_info.file_name[FILE_TYPE_RCU_APP], "") == 0)
	{
		if (DebugCheckFunc(DEBUG_3TH_UBOOT_ZIP_DOWNLOAD, DEBUG_2ND_TX_ENABLE))
			fw_dbgf(D_INFO, VT_RED "[Set Result] RCU File Not Found\n" VT_END);
	}

	if (upgradable == TRUE)
	{
		//CpuResetBuffSet(FWDownReset);
	
		update_info.is_reboot = 1;
		//command( COMMAND_FIRMWARE_UPDATE, &update_info );
		//System_Update(&update_info);
		command( COMMAND_FIRMWARE_UPDATE, &update_info );
		
		//Result
		for (i=0; i<list->count; i++)
		{
			snprintf(strTemp, PATH_NAME_SIZE_MAX, "%s/%s", list->dir_name, list->file_info[i].file_name);
			if (DebugCheckFunc(DEBUG_3TH_UBOOT_ZIP_DOWNLOAD, DEBUG_2ND_TX_ENABLE))
				fw_dbgf(D_INFO, VT_YELLOW "[TARGET NAME] %s\n" VT_END, strTemp);


			if (DebugCheckFunc(DEBUG_3TH_UBOOT_ZIP_DOWNLOAD, DEBUG_2ND_TX_ENABLE))
				fw_dbgf(D_INFO, VT_RED "type[0x%x] \n" VT_END, list->file_info[i].type);

			switch (list->file_info[i].type)
			{
				case FILE_TYPE_RCU_UBOOT:		//2015-07-13
					type_idx = FILE_UBOOT;
					break;
				case FILE_TYPE_RCU_KERNEL:
					type_idx = FILE_KERNEL;
					break;
				case FILE_TYPE_RCU_RFS:
					type_idx = FILE_RFS;
					break;
				case FILE_TYPE_RCU_APP:
					type_idx = FILE_APP;
					if (DebugCheckFunc(DEBUG_3TH_UBOOT_ZIP_DOWNLOAD, DEBUG_2ND_TX_ENABLE))
						fw_dbgf(D_INFO, VT_RED "[Set Result] RCU Complete\n" VT_END);
					break;
				default:
					type_idx = -1;
					break;
			}

			if (type_idx != -1)
			{
				snprintf(update_info.file_name[type_idx], FILE_NAME_SIZE_MAX, "%s", list->file_info[i].file_name);
				if (DebugCheckFunc(DEBUG_3TH_UBOOT_ZIP_DOWNLOAD, DEBUG_2ND_TX_ENABLE))
					fw_dbgf(D_INFO, VT_RED "Update Result[%d][0x%x]\n" VT_END, type_idx, update_info.update_success[type_idx]);
			}
		}
		
	}
}

int UBOOT_ZIP_Remove_File_Tag (char* path, char* file_name)
{
	int fd = 0;
	int file_size = 0;
	int available_data_size = 0;
	char compare_buf[RCU_SUFFIX_TAG_SIZE + 1] = {0,};
	char *buf;
	char input_file_name[PATH_NAME_SIZE_MAX] = {0,};
	char output_file_name[PATH_NAME_SIZE_MAX] = {0,};
	int ret = ERR_FAIL;

	snprintf(input_file_name, sizeof(input_file_name),  "%s/%s", path, file_name);	//semgrep	sprintf(input_file_name,  "%s/%s", path, file_name);
	if (DebugCheckFunc(DEBUG_3TH_UBOOT_ZIP_DOWNLOAD, DEBUG_2ND_TX_ENABLE))
		fw_dbgf(D_INFO, VT_YELLOW "[INPUT FILE] %s\n" VT_END, input_file_name);

	/* file open */
	if ((fd = open(input_file_name, O_RDONLY, 0644)) == -1)
	{
		// error.
		if (DebugCheckFunc(DEBUG_3TH_UBOOT_ZIP_DOWNLOAD, DEBUG_2ND_TX_ENABLE))
			fw_dbgf(D_INFO, VT_RED "[ERROR] %s\n" VT_END, strerror(errno));
		goto exit;
	}

	file_size = get_file_size(fd);
	if (DebugCheckFunc(DEBUG_3TH_UBOOT_ZIP_DOWNLOAD, DEBUG_2ND_TX_ENABLE))
		fw_dbgf(D_INFO, VT_YELLOW "[file_size] %d\n" VT_END, file_size);

	/* read prefix tag and compare */
	if (read(fd, compare_buf, RCU_PREFIX_TAG_SIZE) == RCU_PREFIX_TAG_SIZE)
	{
		if (DebugCheckFunc(DEBUG_3TH_UBOOT_ZIP_DOWNLOAD, DEBUG_2ND_TX_ENABLE))
			fw_dbgf(D_INFO, VT_YELLOW "[PREFIX] %s\n" VT_END, compare_buf);

		//2015-07-13
		if (memcmp(compare_buf, DownloadFirstTagText_Bootstrap, RCU_PREFIX_TAG_SIZE) == 0)
		{
			// U-BOOT
			snprintf(output_file_name, sizeof(output_file_name), "%s/%s", DOWNLOAD_PATH, BOOTSTRAP_FILE);	//semgrep	sprintf(output_file_name, "%s/%s", DOWNLOAD_PATH, BOOTSTRAP_FILE);
			if (DebugCheckFunc(DEBUG_3TH_UBOOT_ZIP_DOWNLOAD, DEBUG_2ND_TX_ENABLE))
				fw_dbgf(D_INFO, VT_YELLOW "[OUTPUT FILE] %s\n" VT_END, output_file_name);

			ret = FILE_TYPE_RCU_BOOTSTRAP;
		}
		else if (memcmp(compare_buf, DownloadFirstTagText_UBoot, RCU_PREFIX_TAG_SIZE) == 0)
		{
			// U-BOOT
			snprintf(output_file_name, sizeof(output_file_name), "%s/%s", DOWNLOAD_PATH, UBOOT_FILE);	//semgrep	sprintf(output_file_name, "%s/%s", DOWNLOAD_PATH, UBOOT_FILE);
			if (DebugCheckFunc(DEBUG_3TH_UBOOT_ZIP_DOWNLOAD, DEBUG_2ND_TX_ENABLE))
				fw_dbgf(D_INFO, VT_YELLOW "[OUTPUT FILE] %s\n" VT_END, output_file_name);

			ret = FILE_TYPE_RCU_UBOOT;
		}
		else if (memcmp(compare_buf, DownloadFirstTagText_Kernel, RCU_PREFIX_TAG_SIZE) == 0)
		{
			// KERNEL
			snprintf(output_file_name, sizeof(output_file_name), "%s/%s", DOWNLOAD_PATH, KERNEL_FILE);	//semgrep	sprintf(output_file_name, "%s/%s", DOWNLOAD_PATH, KERNEL_FILE);
			if (DebugCheckFunc(DEBUG_3TH_UBOOT_ZIP_DOWNLOAD, DEBUG_2ND_TX_ENABLE))
				fw_dbgf(D_INFO, VT_YELLOW "[OUTPUT FILE] %s\n" VT_END, output_file_name);

			ret = FILE_TYPE_RCU_KERNEL;
		}
		else if (memcmp(compare_buf, DownloadFirstTagText_Root, RCU_PREFIX_TAG_SIZE) == 0)
		{
			// RFS
			snprintf(output_file_name, sizeof(output_file_name), "%s/%s", DOWNLOAD_PATH, RFS_FILE);	//semgrep	sprintf(output_file_name, "%s/%s", DOWNLOAD_PATH, RFS_FILE);
			if (DebugCheckFunc(DEBUG_3TH_UBOOT_ZIP_DOWNLOAD, DEBUG_2ND_TX_ENABLE))
				fw_dbgf(D_INFO, VT_YELLOW "[OUTPUT FILE] %s\n" VT_END, output_file_name);

			ret = FILE_TYPE_RCU_RFS;
		}
		else if (memcmp(compare_buf, DownloadFirstTagText_App, RCU_PREFIX_TAG_SIZE) == 0)
		{
			// APP
			snprintf(output_file_name, sizeof(output_file_name), "%s/%s", DOWNLOAD_PATH, APP_FILE);	//semgrep	sprintf(output_file_name, "%s/%s", DOWNLOAD_PATH, APP_FILE);
			if (DebugCheckFunc(DEBUG_3TH_UBOOT_ZIP_DOWNLOAD, DEBUG_2ND_TX_ENABLE))
				fw_dbgf(D_INFO, VT_YELLOW "[OUTPUT FILE] %s\n" VT_END, output_file_name);

			ret = FILE_TYPE_RCU_APP;
		}
		else
		{
			//2015-07-13
			if (strncmp(file_name, BOOTSTRAP_FILE, strlen(BOOTSTRAP_FILE)) == 0)
			{
				// U-BOOT
				snprintf(output_file_name, sizeof(output_file_name), "%s/%s", DOWNLOAD_PATH, BOOTSTRAP_FILE);	//semgrep	sprintf(output_file_name, "%s/%s", DOWNLOAD_PATH, BOOTSTRAP_FILE);
				if (DebugCheckFunc(DEBUG_3TH_UBOOT_ZIP_DOWNLOAD, DEBUG_2ND_TX_ENABLE))
					fw_dbgf(D_INFO, VT_YELLOW "[OUTPUT FILE] %s\n" VT_END, output_file_name);

				ret = FILE_TYPE_RCU_BOOTSTRAP;
			}
			else if (strncmp(file_name, UBOOT_FILE, strlen(UBOOT_FILE)) == 0)
			{
				// U-BOOT
				snprintf(output_file_name, sizeof(output_file_name), "%s/%s", DOWNLOAD_PATH, UBOOT_FILE);	//semgrep	sprintf(output_file_name, "%s/%s", DOWNLOAD_PATH, UBOOT_FILE);
				if (DebugCheckFunc(DEBUG_3TH_UBOOT_ZIP_DOWNLOAD, DEBUG_2ND_TX_ENABLE))
					fw_dbgf(D_INFO, VT_YELLOW "[OUTPUT FILE] %s\n" VT_END, output_file_name);

				ret = FILE_TYPE_RCU_UBOOT;
			}
			else if (strncmp(file_name, KERNEL_FILE, strlen(KERNEL_FILE)) == 0)
			{
				// KERNEL
				snprintf(output_file_name, sizeof(output_file_name), "%s/%s", DOWNLOAD_PATH, KERNEL_FILE);	//semgrep	sprintf(output_file_name, "%s/%s", DOWNLOAD_PATH, KERNEL_FILE);
				if (DebugCheckFunc(DEBUG_3TH_UBOOT_ZIP_DOWNLOAD, DEBUG_2ND_TX_ENABLE))
					fw_dbgf(D_INFO, VT_YELLOW "[OUTPUT FILE] %s\n" VT_END, output_file_name);

				ret = FILE_TYPE_RCU_KERNEL;
			}
			else if (strncmp(file_name, RFS_FILE, strlen(RFS_FILE)) == 0)
			{
				// RFS
				snprintf(output_file_name, sizeof(output_file_name), "%s/%s", DOWNLOAD_PATH, RFS_FILE);	//semgrep	sprintf(output_file_name, "%s/%s", DOWNLOAD_PATH, RFS_FILE);
				if (DebugCheckFunc(DEBUG_3TH_UBOOT_ZIP_DOWNLOAD, DEBUG_2ND_TX_ENABLE))
					fw_dbgf(D_INFO, VT_YELLOW "[OUTPUT FILE] %s\n" VT_END, output_file_name);

				ret = FILE_TYPE_RCU_RFS;
			}
			else if (strncmp(file_name, APP_FILE, strlen(APP_FILE)) == 0)
			{
				// APP
				snprintf(output_file_name, sizeof(output_file_name), "%s/%s", DOWNLOAD_PATH, APP_FILE);	//semgrep	sprintf(output_file_name, "%s/%s", DOWNLOAD_PATH, APP_FILE);
				if (DebugCheckFunc(DEBUG_3TH_UBOOT_ZIP_DOWNLOAD, DEBUG_2ND_TX_ENABLE))
					fw_dbgf(D_INFO, VT_YELLOW "[OUTPUT FILE] %s\n" VT_END, output_file_name);

				ret = FILE_TYPE_RCU_APP;
			}
			else
			{
				// unknown
				if (DebugCheckFunc(DEBUG_3TH_UBOOT_ZIP_DOWNLOAD, DEBUG_2ND_TX_ENABLE))
					fw_dbgf(D_INFO, VT_RED "[PREFIX] Not matched.\n" VT_END, strerror(errno));

				ret = ERR_FAIL;
			}

			goto exit__0;
		}
	}
	else
	{
		// read error
		if (DebugCheckFunc(DEBUG_3TH_UBOOT_ZIP_DOWNLOAD, DEBUG_2ND_TX_ENABLE))
			fw_dbgf(D_INFO, VT_RED "[ERROR] %s\n" VT_END, strerror(errno));
		ret = ERR_FAIL;
		goto exit__0;
	}

	/* read suffix tag and compare */
	lseek(fd, file_size - RCU_SUFFIX_TAG_SIZE, SEEK_SET);
	if (read(fd, compare_buf, RCU_SUFFIX_TAG_SIZE) == RCU_SUFFIX_TAG_SIZE)
	{
		if (DebugCheckFunc(DEBUG_3TH_UBOOT_ZIP_DOWNLOAD, DEBUG_2ND_TX_ENABLE))
			fw_dbgf(D_INFO, VT_YELLOW "[SUFFIX] %s\n" VT_END, compare_buf);
		if (memcmp(compare_buf, file_name, RCU_SUFFIX_TAG_SIZE) != 0)
		{
			// error.
			if (DebugCheckFunc(DEBUG_3TH_UBOOT_ZIP_DOWNLOAD, DEBUG_2ND_TX_ENABLE))
			{
				fw_dbgf(D_INFO, VT_RED "[SUFFIX] Not matched.\n" VT_END, strerror(errno));
				fw_dbgf(D_INFO, VT_RED "[SUFFIX] compare_buf[%s]\n" VT_END, compare_buf);
				fw_dbgf(D_INFO, VT_RED "[SUFFIX] file_name[%s]\n" VT_END, file_name);
			}
			ret = ERR_FAIL;
			goto exit__0;
		}
	}
	else
	{
		// error.
		if (DebugCheckFunc(DEBUG_3TH_UBOOT_ZIP_DOWNLOAD, DEBUG_2ND_TX_ENABLE))
			fw_dbgf(D_INFO, VT_RED "[ERROR] %s\n" VT_END, strerror(errno));
		ret = ERR_FAIL;
		goto exit__0;
	}

	/* read available data and write to file */
	available_data_size = file_size - RCU_PREFIX_TAG_SIZE - RCU_SUFFIX_TAG_SIZE;
	if (available_data_size <= 0)
	{
		ret = ERR_FAIL;
		goto exit__0;
	}

	buf = (char *)tk_calloc_checked( (size_t)available_data_size, sizeof(char) );	//semgrep	buf = TK_ALLOC_SAFE( char, available_data_size );
	if (buf == NULL)
	{
		ret = ERR_FAIL;
		goto exit__0;
	}
	lseek(fd, RCU_PREFIX_TAG_SIZE, SEEK_SET);			// rewind file pointer
	if (read(fd, buf, available_data_size) != available_data_size)
	{
		// error.
		if (DebugCheckFunc(DEBUG_3TH_UBOOT_ZIP_DOWNLOAD, DEBUG_2ND_TX_ENABLE))
			fw_dbgf(D_INFO, VT_RED "[ERROR] %s\n" VT_END, strerror(errno));
		ret = ERR_FAIL;
		goto exit__0;
	}

	/* close file descriptor and reopen */
	close(fd);

	//2020-04-22	if ((fd = open(output_file_name, O_WRONLY | O_CREAT)) == -1)
	if ((fd = open(output_file_name, O_WRONLY | O_CREAT | O_TRUNC )) == -1)
	{
		// error.
		if (DebugCheckFunc(DEBUG_3TH_UBOOT_ZIP_DOWNLOAD, DEBUG_2ND_TX_ENABLE))
			fw_dbgf(D_INFO, VT_RED "[ERROR] %s\n" VT_END, strerror(errno));
		ret = ERR_FAIL;
		goto exit;
	}

	if (write(fd, buf, available_data_size) != available_data_size)
	{
		if (DebugCheckFunc(DEBUG_3TH_UBOOT_ZIP_DOWNLOAD, DEBUG_2ND_TX_ENABLE))
			fw_dbgf(D_INFO, VT_RED "[ERROR] %s\n" VT_END, strerror(errno));
		ret = ERR_FAIL;
		goto exit__0;
	}

	fsync(fd);	// flushing!!

	if (remove(input_file_name) == -1)
	{
		if (DebugCheckFunc(DEBUG_3TH_UBOOT_ZIP_DOWNLOAD, DEBUG_2ND_TX_ENABLE))
			fw_dbgf(D_INFO, VT_RED "[ERROR] %s\n" VT_END, strerror(errno));
		ret = ERR_FAIL;
	}
	else
	{
		if (DebugCheckFunc(DEBUG_3TH_UBOOT_ZIP_DOWNLOAD, DEBUG_2ND_TX_ENABLE))
			fw_dbgf(D_INFO, VT_YELLOW "[REMOVE SUCCESS] %s\n" VT_END, input_file_name);
	}

	free(buf);

exit__0:
	close(fd);

exit:
	return ret;
}
//////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////
#endif /* NEVER */
