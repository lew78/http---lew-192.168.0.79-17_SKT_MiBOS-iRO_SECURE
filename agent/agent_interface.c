#include "common_header.h"
#include "agent_define.h"
#include "agent_common_header.h"
#include "agent.h"

/*////////////////////////////////////////////////////////////////////////////*/
/* Debug                                                                      */
#define D_ITEM D_AGENT

#define D_ERR  ( D_ITEM | D2_ERR  )
#define D_INFO ( D_ITEM | D2_INFO )

/*////////////////////////////////////////////////////////////////////////////*/
/* Global Variables                                                           */

/* ######################################## */
/* Declare Structure for Agent */
/* ######################################## */
	system_struct            * g_SysSts                = NULL;
 
	ST_IROStsStr             * g_IRoSts                = NULL;
 	ST_PAU_CTRL              * g_PauCtrl               = NULL;
 
	ST_ProtocolPtr           * g_GuiPtr                = NULL;
 	ST_ProtocolPtr           * g_OduPtr                = NULL;				//Serial
 	
	ST_AmpProtocolPtr        * g_AmpPtr                = NULL;
 	ST_AmpProtocolPtr        * g_AmpTempPtr            = NULL;
 
	ST_ODU_CTRL              * g_OduCtrl               = NULL;
 
	ST_ProtocolPtr           * g_AddOnRcu              = NULL;				//ADD ON RO Cascade
	ST_ProtocolPtr           * g_AddOnDig              = NULL;				//ADD ON Dig Cascade
 	ST_ProtocolPtr           * g_QroRcu                = NULL;				//QRO Cascade
 	ST_ProtocolPtr           * g_QroDig                = NULL;				//QRO Dig Cascade
 	ST_ProtocolPtr           * g_UpNode                = NULL;				//UpNode Unit, EMHS,MHS,SHS/QHUB1~3, AEMHS,AMHS,ASHS1~3, iEMHS,iMHS,iSHS1~3 : 15
 
#ifdef NEVER
	ST_UpnodeBroadStr        * g_QEMHSBroadSts         = NULL;	
 	ST_UpnodeBroadStr        * g_QMHSBroadSts          = NULL;	
 	ST_UpnodeBroadStr        * g_QSHSBroadSts          = NULL;	
 	ST_UpnodeBroadStr        * g_QHUBBroadSts          = NULL;	
  
#endif /* NEVER */
	ST_UpnodeBroadStr        * g_QEiMHSBroadSts        = NULL;	
 	ST_UpnodeBroadStr        * g_QiMHSBroadSts         = NULL;	
 	ST_UpnodeBroadStr        * g_QiSHSBroadSts         = NULL;	
 	
	ST_UPNODE_USEDATA 	     * g_UpNodeSts             = NULL;
 
	ST_UPNODE_DELAY 	     * g_UpNodeDelaySts        = NULL;									
 	ST_UPNODE_CASCASE_DELAY  * g_UpNodeCascaseDelaySts = NULL;	
	//Alarm
	ST_IRO_AlmDataStr        * g_SmsDnrAlarm           = NULL;									
	ST_IRO_AlmDataStr        * g_SmsDnrPreAlm          = NULL;									
	ST_IRO_AlmDataStr        * g_SmsDnrAlmChange       = NULL;									
	ST_SmsDnrAlarmTimer 	 * g_SmsDnrAlmTimer        = NULL;		
	ST_SmsDnrAlarmTimer  	 * g_SmsDnrOccuAlmCnt      = NULL;				//??? ??? ??? u? .
	//Suppression
//2016-08-17	ST_IRO_AlmDataStr        * g_SuppressionAlarm      = NULL;			
	ST_IRO_AlmDataStr        * g_SuppressionPreAlm     = NULL;			
	ST_IRO_AlmDataStr        * g_SuppressionAlmChange  = NULL;			
	ST_SmsDnrAlarmTimer		 * g_SuppressionAlmTimer   = NULL;			
	//Alarm,Normal Continue Tim
	ST_SuppressionAlmTimer	 * g_SuppressionOccuAlmTimer = NULL;		
	ST_SuppressionAlmTimer	 * g_SuppressionNormalTimer  = NULL;		

	ST_TIMER				 * g_Timer				   = NULL;

	ST_ModuleInform          * g_ModuleInform		   = NULL;				//Rcu Inventory
	ST_OduModuleInform       * g_OduInform		       = NULL;
	ST_ModuleInform          * g_PsuInform		       = NULL;
	ST_ModuleInform          * g_PauInform		       = NULL;

	ST_WaveGraph			 * g_WaveSts			   = NULL;
	ST_WaveGraph			 * g_WaveRsps			   = NULL;

	ST_SELF_DL_INFO			 * g_Self_DL_Sts	       = NULL;

	ST_C_DL_WATCHDOG		 * g_C_DL_WDT			   = NULL;
	ST_C_DL_WATCHDOG		 * g_C_DL_WDT_ERR		   = NULL;
	ST_C_DL_WATCHDOG		 * g_C_DL_WDT_DTU		   = NULL;

	ST_mKeyStr		         * g_m5KeySts		       = NULL;
	ST_mKeyStr		         * g_SimKeySts		       = NULL;

	ST_File_List			 * g_C_DL_RCU_File_List	   = NULL;
	ST_File_List			 * g_C_DL_DTU_File_List	   = NULL;
	ST_File_List			 * g_C_DL_AMP_File_List    = NULL;
	ST_File_List             * g_C_DL_PSU_File_List    = NULL;

	ST_File_List			 * g_DL_RCUZIP_File_List   = NULL;

	ST_Alarm_Log_Information * g_AlarmLogInfo		   = NULL;
	ST_IRO_AlmDataStr        * g_AlarmStatusBackup     = NULL;									

	ST_StatsStsStr 			 * g_CurrStatsSts          = NULL;			// ??ð? upDate
	ST_StatsStsStr 			 * g_ReportStatsSts        = NULL;			// ???? ????? ???.

	ST_SimStatsStsStr 		 * g_CurrSimStatsSts        = NULL;			
	
	ST_File_List			 * g_UBOOTZIP_RCU_File_List = NULL;

	ST_IROStsStr             * g_IRoCFnCSts            = NULL;
 	ST_IROStsStr             * g_IRoCFCSts             = NULL;

 	ST_AmpProtocolPtr        * g_PsuPtr                = NULL;

	ST_PSU_STATUS            * g_PsuSts                = NULL;
	ST_PSU_CTRL              * g_PsuCtrl               = NULL;

 	ST_TopologeStr           * g_TopologeSts           = NULL;
 	ST_TopologeBoradStr      * g_TopologeBroadSts      = NULL;
 
	ST_RoRing                * g_AroRingSts            = NULL;

 	ST_SimReport              * g_SimReportSts        = NULL;
/* -------------------------------------------------------------------------- */
/* Local Functions Definition                                                 */
static void LoadBackupData(void);

extern int BootFileCrcCheck(void);
/* -------------------------------------------------------------------------- */
/* Global Functions                                                           */
int alloc_Memory_Root( void )
{
	int nReturn = ERR_FAIL;

/* ######################################## */
/* Allocate a structure                     */
/* ######################################## */
/* Allocate a structure */
	if ( NULL == ( g_SysSts = TK_ALLOC( system_struct, 1 ) ) )
		goto __error_1;

	if ( NULL == ( g_IRoSts = TK_ALLOC( ST_IROStsStr, 1 ) ) )
		goto __error_1;

	if ( NULL == ( g_PauCtrl = TK_ALLOC( ST_PAU_CTRL, PAU_TOTAL_INX_MAX ) ) )
		goto __error_1;

	if ( NULL == ( g_GuiPtr = TK_ALLOC( ST_ProtocolPtr, NODE_GUI_MAX ) ) )
		goto __error_1;
		
	if ( NULL == ( g_OduPtr = TK_ALLOC( ST_ProtocolPtr, NODE_ODU_MAX ) ) )
		goto __error_1;
		
	if ( NULL == ( g_AmpPtr = TK_ALLOC( ST_AmpProtocolPtr, NODE_PAU_MAX ) ) )
		goto __error_1;

	if ( NULL == ( g_AmpTempPtr = TK_ALLOC( ST_AmpProtocolPtr, DTU_MAX ) ) )
		goto __error_1;
		
	if ( NULL == ( g_OduCtrl = TK_ALLOC( ST_ODU_CTRL, NODE_ODU_MAX ) ) )
		goto __error_1;
		
	if ( NULL == ( g_AddOnRcu = TK_ALLOC( ST_ProtocolPtr, QRO_MAX ) ) )
		goto __error_1;
		
	if ( NULL == ( g_QroRcu = TK_ALLOC( ST_ProtocolPtr, QRO_MAX ) ) )
		goto __error_1;
		
	if ( NULL == ( g_UpNode = TK_ALLOC( ST_ProtocolPtr, NODE_UP_MAX ) ) )
		goto __error_1;

#ifdef NEVER
	if ( NULL == ( g_QEMHSBroadSts = TK_ALLOC( ST_UpnodeBroadStr, 1 ) ) )
		goto __error_1;
		
	if ( NULL == ( g_QMHSBroadSts = TK_ALLOC( ST_UpnodeBroadStr, 1 ) ) )
		goto __error_1;

	if ( NULL == ( g_QSHSBroadSts = TK_ALLOC( ST_UpnodeBroadStr, QSHS_QHUB_MAX ) ) )
		goto __error_1;

	if ( NULL == ( g_QHUBBroadSts = TK_ALLOC( ST_UpnodeBroadStr, QSHS_QHUB_MAX ) ) )
		goto __error_1;
#endif /* NEVER */

	if ( NULL == ( g_QEiMHSBroadSts = TK_ALLOC( ST_UpnodeBroadStr, 1 ) ) )
		goto __error_1;
		
	if ( NULL == ( g_QiMHSBroadSts = TK_ALLOC( ST_UpnodeBroadStr, 1 ) ) )
		goto __error_1;

	if ( NULL == ( g_QiSHSBroadSts = TK_ALLOC( ST_UpnodeBroadStr, QSHS_QHUB_MAX ) ) )
		goto __error_1;

	if ( NULL == ( g_UpNodeSts = TK_ALLOC( ST_UPNODE_USEDATA, 1 ) ) )
		goto __error_1;

	if ( NULL == ( g_UpNodeDelaySts = TK_ALLOC( ST_UPNODE_DELAY, 1 ) ) )
		goto __error_1;

	if ( NULL == ( g_UpNodeCascaseDelaySts = TK_ALLOC( ST_UPNODE_CASCASE_DELAY, 1 ) ) )
		goto __error_1;

	if ( NULL == ( g_SmsDnrAlarm = TK_ALLOC( ST_IRO_AlmDataStr, 1 ) ) )
		goto __error_1;

	if ( NULL == ( g_SmsDnrPreAlm = TK_ALLOC( ST_IRO_AlmDataStr, 1 ) ) )
		goto __error_1;

	if ( NULL == ( g_SmsDnrAlmChange = TK_ALLOC( ST_IRO_AlmDataStr, 1 ) ) )
		goto __error_1;

	if ( NULL == ( g_SmsDnrAlmTimer = TK_ALLOC( ST_SmsDnrAlarmTimer, 1 ) ) )
		goto __error_1;

	if ( NULL == ( g_SmsDnrOccuAlmCnt = TK_ALLOC( ST_SmsDnrAlarmTimer, 1 ) ) )
		goto __error_1;

//2016-08-17	if ( NULL == ( g_SuppressionAlarm = TK_ALLOC( ST_IRO_AlmDataStr, 1 ) ) )
//2016-08-17		goto __error_1;

	if ( NULL == ( g_SuppressionPreAlm = TK_ALLOC( ST_IRO_AlmDataStr, 1 ) ) )
		goto __error_1;

	if ( NULL == ( g_SuppressionAlmChange = TK_ALLOC( ST_IRO_AlmDataStr, 1 ) ) )
		goto __error_1;

	if ( NULL == ( g_SuppressionAlmTimer = TK_ALLOC( ST_SmsDnrAlarmTimer, 1 ) ) )
		goto __error_1;

	if ( NULL == ( g_SuppressionOccuAlmTimer = TK_ALLOC( ST_SuppressionAlmTimer, 1 ) ) )
		goto __error_1;

	if ( NULL == ( g_SuppressionNormalTimer = TK_ALLOC( ST_SuppressionAlmTimer, 1 ) ) )
		goto __error_1;
	//

	if ( NULL == ( g_Timer = TK_ALLOC( ST_TIMER, TimerMax ) ) )
		goto __error_1;

	if ( NULL == ( g_ModuleInform = TK_ALLOC( ST_ModuleInform, 1 ) ) )
		goto __error_1;

	if ( NULL == ( g_OduInform = TK_ALLOC( ST_OduModuleInform, 2 ) ) )
		goto __error_1;

	if ( NULL == ( g_PsuInform = TK_ALLOC( ST_ModuleInform, 1 ) ) )
		goto __error_1;

	if ( NULL == ( g_PauInform = TK_ALLOC( ST_ModuleInform, NODE_PAU_MAX ) ) )
		goto __error_1;

	if ( NULL == ( g_WaveSts = TK_ALLOC( ST_WaveGraph, 1 ) ) )
		goto __error_1;

	if ( NULL == ( g_WaveRsps = TK_ALLOC( ST_WaveGraph, 1 ) ) )
		goto __error_1;

 	if ( NULL == ( g_QroDig = TK_ALLOC( ST_ProtocolPtr, QRO_MAX ) ) )
		goto __error_1;
		
	if ( NULL == ( g_AddOnDig = TK_ALLOC( ST_ProtocolPtr, QRO_MAX ) ) )
		goto __error_1;

	if ( NULL == ( g_Self_DL_Sts = TK_ALLOC( ST_SELF_DL_INFO, NODE_MDL_MAX ) ) )
		goto __error_1;

	if ( NULL == ( g_C_DL_WDT = TK_ALLOC( ST_C_DL_WATCHDOG, 1 ) ) )
		goto __error_1;

	if ( NULL == ( g_C_DL_WDT_ERR = TK_ALLOC( ST_C_DL_WATCHDOG, 1 ) ) )
		goto __error_1;
		
	if ( NULL == ( g_C_DL_WDT_DTU = TK_ALLOC( ST_C_DL_WATCHDOG, 1 ) ) )
		goto __error_1;
		
	if ( NULL == ( g_m5KeySts = TK_ALLOC( ST_mKeyStr, 1 ) ) )
		goto __error_1;

	if ( NULL == ( g_SimKeySts = TK_ALLOC( ST_mKeyStr, 1 ) ) )
		goto __error_1;

	if ( NULL == ( g_C_DL_RCU_File_List = TK_ALLOC( ST_File_List, 1 ) ) )
		goto __error_1;

	if ( NULL == ( g_C_DL_DTU_File_List = TK_ALLOC( ST_File_List, 1 ) ) )
		goto __error_1;

	if ( NULL == ( g_C_DL_AMP_File_List = TK_ALLOC( ST_File_List, PAU_MAX ) ) )
		goto __error_1;

	if ( NULL == ( g_C_DL_PSU_File_List = TK_ALLOC( ST_File_List, 1 ) ) )
		goto __error_1;

	if ( NULL == ( g_DL_RCUZIP_File_List = TK_ALLOC( ST_File_List, 1 ) ) )
		goto __error_1;

	if ( NULL == ( g_AlarmLogInfo = TK_ALLOC( ST_Alarm_Log_Information, 1) ) )
		goto __error_1;

	if ( NULL == ( g_AlarmStatusBackup = TK_ALLOC( ST_IRO_AlmDataStr, 1) ) )
		goto __error_1;

	if ( NULL == ( g_CurrStatsSts = TK_ALLOC( ST_StatsStsStr, 1) ) )
		goto __error_1;
		
	if ( NULL == ( g_ReportStatsSts = TK_ALLOC( ST_StatsStsStr, 1) ) )
		goto __error_1;

	if ( NULL == ( g_CurrSimStatsSts = TK_ALLOC( ST_SimStatsStsStr, 1) ) )
		goto __error_1;
		
	if ( NULL == ( g_UBOOTZIP_RCU_File_List = TK_ALLOC( ST_File_List, 1 ) ) )
		goto __error_1;

	if ( NULL == ( g_IRoCFnCSts = TK_ALLOC( ST_IROStsStr, 1 ) ) )
		goto __error_1;

	if ( NULL == ( g_IRoCFCSts = TK_ALLOC( ST_IROStsStr, 1 ) ) )
		goto __error_1;

	if ( NULL == ( g_PsuPtr = TK_ALLOC( ST_AmpProtocolPtr, 1 ) ) )
		goto __error_1;

	if ( NULL == ( g_PsuSts = TK_ALLOC( ST_PSU_STATUS, 1 ) ) )
		goto __error_1;

	if ( NULL == ( g_PsuCtrl = TK_ALLOC( ST_PSU_CTRL, 1 ) ) )
		goto __error_1;

	if ( NULL == ( g_TopologeSts = TK_ALLOC( ST_TopologeStr, NODE_MAX ) ) )
		goto __error_1;

	if ( NULL == ( g_TopologeBroadSts = TK_ALLOC( ST_TopologeBoradStr, TOPOLOG_PACKET_CNT ) ) )
		goto __error_1;

	if ( NULL == ( g_AroRingSts = TK_ALLOC( ST_RoRing, 1 ) ) )
		goto __error_1;
		
	if ( NULL == ( g_SimReportSts = TK_ALLOC( ST_SimReport, SIM_MAX) ) )
		goto __error_1;


 /* Allocate a structure */

	System_Init( TRUE );
	LoadBackupData();
	
	nReturn = ERR_SUCCESS;

__finally:
	return nReturn;
__error_1:
	fw_dbgf( D_ERR, "failed to allocate 'Global Memory' \n" );
	goto __finally;	
}

void free_Memory_Root( void )
{
/* ######################################## */
/* Free a structure                         */
/* ######################################## */
/* Free a structure */
	TK_FREE( g_SysSts                );
	//printf("g_SysSts ok \n");	
	TK_FREE( g_IRoSts                );
	//printf("g_AddOnRoSts ok \n");	
	TK_FREE( g_PauCtrl               );
	//printf("g_PauCtrl ok \n");	
	TK_FREE( g_GuiPtr                );	
	//printf("g_GuiPtr ok \n");	
	TK_FREE( g_OduPtr                );
	//printf("g_OduPtr ok \n");	
	TK_FREE( g_AmpPtr                );
	//printf("g_AmpPtr ok \n");	
	TK_FREE( g_AmpTempPtr            );
	//printf("g_AmpTempPtr ok \n");	
	TK_FREE( g_OduCtrl               );
	//printf("g_OduCtrl ok \n");	
	TK_FREE( g_AddOnRcu              );
	//printf("g_AddOnRcu ok \n");	
	TK_FREE( g_QroRcu                );
	//printf("g_QroRcu ok \n");	
	TK_FREE( g_UpNode                );
	//printf("g_UpNode ok \n");	
#ifdef NEVER
	TK_FREE( g_QEMHSBroadSts         );
	//printf("g_QEMHSBroadSts ok \n");	
	TK_FREE( g_QMHSBroadSts          );
	//printf("g_QMHSBroadSts ok \n");	
	TK_FREE( g_QSHSBroadSts          );
	//printf("g_QSHSBroadSts ok \n");	
	TK_FREE( g_QHUBBroadSts          );
	//printf("g_QHUBBroadSts ok \n");	
#endif /* NEVER */
	TK_FREE( g_QEiMHSBroadSts        );
	//printf("g_QAEMHSBroadSts ok \n");	
	TK_FREE( g_QiMHSBroadSts         );
	//printf("g_QAMHSBroadSts ok \n");	
	TK_FREE( g_QiSHSBroadSts         );
	//printf("g_QSHSBroadSts ok \n");		
	TK_FREE( g_UpNodeSts             );
	//printf("UpNodeSts ok \n");
	TK_FREE( g_UpNodeDelaySts        );
	//printf("g_UpNodeDelaySts ok \n");	
	TK_FREE( g_UpNodeCascaseDelaySts );
	//printf("g_UpNodeCascaseDelaySts ok \n");	
	TK_FREE( g_SmsDnrAlarm           );
	//printf("g_SmsDnrAlarm ok \n");	
	TK_FREE( g_SmsDnrPreAlm          );
	//printf("g_SmsDnrPreAlm ok \n");	
	TK_FREE( g_SmsDnrAlmChange       );
	//printf("g_SmsDnrAlmChange ok \n");	
	TK_FREE( g_SmsDnrAlmTimer        );
	//printf("g_SmsDnrAlmTimer ok \n");	
	//2015-08-28
	TK_FREE( g_SmsDnrOccuAlmCnt      );
	//printf("g_SmsDnrOccuAlmCnt ok \n");	
	TK_FREE( g_SuppressionPreAlm     );
	//printf("g_SuppressionPreAlm ok \n");	
	TK_FREE( g_SuppressionAlmChange  );
	//printf("g_SuppressionAlmChange ok \n");	
	TK_FREE( g_SuppressionAlmTimer   );
	//printf("g_SuppressionAlmTimer ok \n");	
	TK_FREE( g_SuppressionOccuAlmTimer );
	//printf("g_SuppressionOccuAlmTimer ok \n");	
	TK_FREE( g_SuppressionNormalTimer  );
	//printf("g_SuppressionNormalTimer ok \n");	
//2016-08-17	TK_FREE( g_SuppressionAlarm      );			//2016-08-17
//2016-08-17	//printf("g_SuppressionAlarm ok \n");	
	TK_FREE( g_Timer                 );
	//printf("g_Timer ok \n");	
	TK_FREE( g_ModuleInform          );
	//printf("g_Timer ok \n");	
	TK_FREE( g_OduInform             );
	//printf("g_Timer ok \n");	
	TK_FREE( g_PsuInform             );
	//printf("g_Timer ok \n");	
	TK_FREE( g_PauInform             );
	//printf("g_Timer ok \n");	
	TK_FREE( g_WaveSts               );
	//printf("g_WaveSts ok \n");
	TK_FREE( g_WaveRsps              );
	//printf("g_WaveRsps ok \n");	
	TK_FREE( g_QroDig                );
	//printf("g_QroDig ok \n");	
	TK_FREE( g_AddOnDig              );
	//printf("g_AddOnDig ok \n");	
	TK_FREE( g_Self_DL_Sts           );
	//printf("g_Self_DL_Sts ok \n");	
	TK_FREE( g_m5KeySts              );
	//printf("g_m5KeySts ok \n");	
	TK_FREE( g_m5KeySts              );
	//printf("g_SimKeySts ok \n");	
	TK_FREE(g_C_DL_WDT);
	//printf("g_C_DL_WDT ok \n");	
	TK_FREE(g_C_DL_WDT_ERR);
	//printf("g_C_DL_WDT_ERR ok \n");	
	TK_FREE(g_C_DL_WDT_DTU);

	//printf("g_C_DL_WDT_ERR ok \n");	
	if ( NULL != g_C_DL_RCU_File_List    )
	{
		TK_FREE(g_C_DL_RCU_File_List->file_info);
		TK_FREE(g_C_DL_RCU_File_List);
		//printf("g_C_DL_RCU_File_List ok \n");	
	}
	if ( NULL != g_C_DL_DTU_File_List    )
	{
		TK_FREE(g_C_DL_DTU_File_List->file_info);
		TK_FREE(g_C_DL_DTU_File_List);
		//printf("g_C_DL_DTU_File_List ok \n");	
	}
	if ( NULL != g_C_DL_AMP_File_List    )
	{
		int i = 0;
		for (i = 0; i<PAU_MAX; i++)
			TK_FREE(g_C_DL_AMP_File_List[i].file_info);

		TK_FREE(g_C_DL_AMP_File_List);
	}
	if ( NULL != g_C_DL_PSU_File_List    )
	{
		TK_FREE(g_C_DL_PSU_File_List->file_info);
		TK_FREE(g_C_DL_PSU_File_List);
		//printf("g_C_DL_PSU_File_List ok \n");	
	}

	if ( NULL != g_DL_RCUZIP_File_List   )
	{
		TK_FREE(g_DL_RCUZIP_File_List->file_info);
		TK_FREE(g_DL_RCUZIP_File_List);
	}

	TK_FREE(g_AlarmLogInfo);
	TK_FREE(g_AlarmStatusBackup);
	
	if ( NULL != g_UBOOTZIP_RCU_File_List    )
	{
		TK_FREE(g_UBOOTZIP_RCU_File_List->file_info);
		TK_FREE(g_UBOOTZIP_RCU_File_List);
		//printf("g_UBOOTZIP_RCU_File_List ok \n");	
	}

	TK_FREE(g_CurrStatsSts);
	TK_FREE(g_ReportStatsSts);
	TK_FREE(g_CurrSimStatsSts);

	TK_FREE(g_IRoCFnCSts);
	TK_FREE(g_IRoCFCSts);

	TK_FREE(g_PsuPtr);

	TK_FREE(g_PsuSts);
	TK_FREE(g_PsuCtrl);

	TK_FREE(g_TopologeSts);
	TK_FREE(g_TopologeBroadSts);	
	
	TK_FREE(g_AroRingSts);
	TK_FREE(g_SimReportSts);



/* Free a structure */
}

void System_Init( INT8U CheckFlag )
{
/* ######################################## */
/* Init Agents                              */
/* ######################################## */
/* Init Agents */
	INT8U i = 0;
	INT8U j = 0;
	INT8U PathInx = 0;

	ST_IROStsStr *Sts = g_IRoSts;

//test
		g_SysSts->Debug[0] = DEBUG_1ST_ENABLE;
		g_SysSts->Debug[1] = DEBUG_2ND_DISABLE;
		g_SysSts->Debug[2] = 0;
		g_SysSts->DebugOffCnt = 0;


#ifdef CNPR_TEST_USE
	g_IRoSts->SwVer_Rcu[0] = 18;//16;		//2015
	g_IRoSts->SwVer_Rcu[1] = 03;//50;//1;		//Release ??? 1???? 
	g_IRoSts->SwVer_Rcu[2] = 00;//04;//0;//0;//14;		//Patch ??? 0???? 
#else
	g_IRoSts->SwVer_Rcu[0] = 25;		//2015
	g_IRoSts->SwVer_Rcu[1] = 66;//1;			//Release ??? 1???? 
	g_IRoSts->SwVer_Rcu[2] = 95;//97;//3;	//1;	//0;// 7;	//	1;			//Patch ??? 0???? 
#endif

#ifdef PNCR21_TEST_USE	//2021-09-24	
	g_IRoSts->SwVer_Rcu[0] = 21;	
	g_IRoSts->SwVer_Rcu[1] = 95;
	g_IRoSts->SwVer_Rcu[2] = 99;
#endif

	if (CheckFlag == TRUE)
	{

		g_SysSts->CsInitFlag = FALSE;
		g_SysSts->AllInitFlag = FALSE;
		g_SysSts->CsInitCheckCnt = 0;

#ifndef CNPR_TEST_USE
		g_SysSts->Debug[0] = DEBUG_1ST_DISABLE;
		g_SysSts->Debug[1] = DEBUG_2ND_DISABLE;
		g_SysSts->Debug[2] = DEBUG_3TH_GUI;
		g_SysSts->DebugOffCnt = 0;
#endif		
		//2016-09-07
		for ( i = 0; i < 2; i++)		
		{
			g_IRoSts->AirSpuriousPath.Data[i] = 0x00;
			g_IRoSts->IntSpuriousPath.Data[i] = 0x00;
		}		
		

		for ( i = 0; i < PAU_MAX; i++)
		{
			g_SysSts->AmpSts.FwApplyCmdRecvFlag[i] = FALSE;
			g_SysSts->AmpSts.AttInitBackupChk[i] = FALSE;			//2018-11-05 WaveAmp issue Att
			g_SysSts->AmpSts.AttInitCtrlChk[i] = TRUE;				//2018-11-05 WaveAmp issue Att, Amp Reset, Download, RCU Reset Once Ctrl
		}

		for ( i = 0; i < FW_APPLY_MAX; i++)		//2015-11-04
		{
			g_SysSts->FwApplyFlag[i] = FALSE;
			g_SysSts->FwApplyNackVal[i] = NACK;

		}		

		for ( i = 0; i < PAU_MAX; i++)		//2015-11-04
		{
			g_SysSts->FwUpdateSts.AmpApplyFlag[i] = FALSE;
			g_SysSts->FwUpdateSts.AmpApplyTimeSec[i] = 0xff;	
			g_SysSts->RvsDigPwrPayLoadOffFlagCnt[i] = 0x00;		//2018-10-08 UDA
		}
//2015-12-05		memset((INT8U *)&g_SysSts->NodeName[0], 0x00, NODE_NAME_LEN);
		//2016-05-24
		for (i = 0 ; i < 2; i++)
		{
#ifdef NEVER	//2016-07-20
			Sts->Pci_Lte2_1[i] = 0xFF;
			g_UpNodeSts->Pci_Lte2_1[i] = 0xFF;

			Sts->Pci_3G[i] = 0xFF;
			g_UpNodeSts->Pci_3G[i] = 0xFF;

			Sts->Pci_Lte2_6_20M[i] = 0xFF;			
			Sts->Pci_Lte2_6_10M[i] = 0xFF;			
			g_UpNodeSts->Pci_Lte2_6_20M[i] = 0xFF;			
			g_UpNodeSts->Pci_Lte2_6_10M[i] = 0xFF;			

			g_QAEMHSBroadSts->Pci_Lte2_1_Sec2[i] = 0xFF;	
			g_QAEMHSBroadSts->Pci_3G_Sec2[i] = 0xFF;		
			g_QAEMHSBroadSts->Pci_Lte2_6_20M_Sec2[i] = 0xFF;
			g_QAEMHSBroadSts->Pci_Lte2_6_10M_Sec2[i] = 0xFF;
			
			g_QEMHSBroadSts->Pci_Lte2_1[i] = 0xFF;
			g_QEMHSBroadSts->Pci_3G[i] = 0xFF;
			g_QEMHSBroadSts->Pci_Lte2_6_20M[i] = 0xFF;		
			g_QEMHSBroadSts->Pci_Lte2_6_10M[i] = 0xFF;		

			g_QAMHSBroadSts->Pci_Lte2_1_Sec2[i] = 0xFF;		
			g_QAMHSBroadSts->Pci_3G_Sec2[i] = 0xFF;			
			g_QAMHSBroadSts->Pci_Lte2_6_20M_Sec2[i] = 0xFF;	
			g_QAMHSBroadSts->Pci_Lte2_6_10M_Sec2[i] = 0xFF;	

			g_QMHSBroadSts->Pci_Lte2_1[i] = 0xFF;
			g_QMHSBroadSts->Pci_3G[i] = 0xFF;
			g_QMHSBroadSts->Pci_Lte2_6_20M[i] = 0xFF;		
			g_QMHSBroadSts->Pci_Lte2_6_10M[i] = 0xFF;		


			for ( j = 0; j < 3; j++)
			{
				g_QASHSBroadSts[j].Pci_Lte2_1_Sec2[i] = 0xFF;		
				g_QASHSBroadSts[j].Pci_3G_Sec2[i] = 0xFF;			
				g_QASHSBroadSts[j].Pci_Lte2_6_20M_Sec2[i] = 0xFF;	
				g_QASHSBroadSts[j].Pci_Lte2_6_10M_Sec2[i] = 0xFF;	

				g_QSHSBroadSts[j].Pci_Lte2_1[i] = 0xFF;
				g_QSHSBroadSts[j].Pci_3G[i] = 0xFF;
				g_QSHSBroadSts[j].Pci_Lte2_6_20M[i] = 0xFF;			
				g_QSHSBroadSts[j].Pci_Lte2_6_10M[i] = 0xFF;			

				g_QHUBBroadSts[j].Pci_Lte2_1[i] = 0xFF;
				g_QHUBBroadSts[j].Pci_3G[i] = 0xFF;
				g_QHUBBroadSts[j].Pci_Lte2_6_20M[i] = 0xFF;			
				g_QHUBBroadSts[j].Pci_Lte2_6_10M[i] = 0xFF;			
			}
#endif /* NEVER */
		}
		//

		g_IRoSts->CdmaFAPwr._1FA[0] = 0xD3;
		g_IRoSts->CdmaFAPwr._1FA[1] = 00;
		g_IRoSts->CdmaFAPwr._2FA[0] = 0xD3;
		g_IRoSts->CdmaFAPwr._2FA[1] = 00;
		g_IRoSts->CdmaFAPwr._3FA[0] = 0xD3;
		g_IRoSts->CdmaFAPwr._3FA[1] = 00;
		g_IRoSts->CdmaFAPwr._4FA[0] = 0xD3;
		g_IRoSts->CdmaFAPwr._4FA[1] = 00;


		g_IRoSts->CurrFwdOutAttn_2G_Lte08_S = 0;				//TPL		
		g_IRoSts->CurrFwdOutAttn_Lte08_M = 0;					//TPL					
		g_IRoSts->CurrFwdOutAttn_Lte18_S = 0;					//TPL				
		g_IRoSts->CurrFwdOutAttn_Lte18_M = 0;					//TPL				
		g_IRoSts->CurrFwdOutAttn_WLte21_S = 0;					//TPL				
		g_IRoSts->CurrFwdOutAttn_WLte21_M = 0;					//TPL				
		g_IRoSts->CurrFwdOutAttn_Lte26_20M_10M_S = 0;			//TPL		
		g_IRoSts->CurrFwdOutAttn_Lte26_20M_10M_M = 0;			//TPL		

		
	}
	else
	{
		Sts->AroRingConnect = RING_NOMAL;	
		
		//2016-06-20	g_SysSts->SlimApply = FALSE;		//2016-05-24, rcu reset Init
	}

#ifdef NEVER	//2016-07-20

	g_SysSts->TreeOwnUnUseCnt = 0;
	g_SysSts->TopologRecvTotalNodeCnt = 0;
	g_SysSts->TopologSendTotalPacketCnt = 0;
#endif /* NEVER */


	// GUI ID, Password Check
	g_SysSts->GuiIDPassWordFlag = TRUE;

	//WCDMA MIMO ??? ????
	g_SysSts->WcdmaMimoUse = _UNUSE;

	//OSM Ctrl
	g_SysSts->OsmCtrlFlag = FALSE;


	if (CheckFlag == TRUE)	//2017-03-28 AutoRepot
	{	
		//Statistics
		g_SysSts->StatFirstMeasCnt = FALSE;
		memset(g_SysSts->StatCalAvgVal, 0, STATS_AVG_MAX);
		memset(g_SysSts->MemorySize, 0, STATS_BLOCK);
		
		g_SysSts->StatsAvgCnt = 1;
		g_SysSts->StatsBuffCnt = 0;

		g_SysSts->ConfigSts.AckFlag = FALSE;
		g_SysSts->ConfigSts.RetryCnt = 0x00;
		g_SysSts->ConfigSts.LocalCtrlFlag = FALSE;
		g_SysSts->ConfigSts.Timer = 0x00;

		g_SysSts->CtrlSts.AckFlag = FALSE;
		g_SysSts->CtrlSts.RetryCnt = 0x00;
		g_SysSts->CtrlSts.LocalCtrlFlag = FALSE;
		g_SysSts->CtrlSts.Timer = 0x00;

		g_SysSts->Stats_Sts.AckFlag = FALSE;
		g_SysSts->Stats_Sts.RetryCnt = 0x00;
		g_SysSts->Stats_Sts.LocalCtrlFlag = FALSE;
		g_SysSts->Stats_Sts.Timer = 0x00;

		for ( i = 0; i < AUTOPREPORT_INX_MAX; i++)
		{
			g_SysSts->TimeStart[i] = 0;
			g_SysSts->TimeElapse[i] = 0;
			g_SysSts->PeriodStart[i] = SET;
			g_SysSts->PastHour[i] = 0;
			g_SysSts->PastMin[i] = 0;
			g_SysSts->PastSec[i] = 0;
		}

		g_SysSts->CFnCCnt = 0;
		g_SysSts->CFCFirstSendFlag = FALSE;
	}

#ifdef NEVER
	for ( i = 0; i < AUTOPREPORT_INX_MAX; i++)
	{
		g_SysSts->FwUpdateRecvTimeFlag[i] = FALSE;
	}
#endif /* NEVER */

#if 0
	//Test
	g_SysSts->SysSubID.Data[0] = 0x51;//11;
	g_SysSts->SysSubID.Data[1] = 0x00;
	g_SysSts->SysSubID.Data[2] = 0x00;
	
#endif

	Sts->DownloadDTU.Ctrl = C_DL_DTU_CMD_STATE_INIT;

	for ( i = 0 ; i < NODE_GUI_MAX; i++) 	g_GuiPtr[i].save_local = FALSE;
	for ( i = 0 ; i < NODE_ODU_MAX; i++) 	g_OduPtr[i].save_local = FALSE;
	for ( i = 0 ; i < QRO_MAX; i++) 		g_AddOnRcu[i].save_local = FALSE;
	for ( i = 0 ; i < QRO_MAX; i++) 		g_QroRcu[i].save_local = FALSE;
	for ( i = 0 ; i < NODE_UP_MAX; i++) 	g_UpNode[i].save_local = FALSE;
	for ( i = 0 ; i < QRO_MAX; i++) 		g_QroDig[i].save_local = FALSE;
	for ( i = 0 ; i < QRO_MAX; i++) 		g_AddOnDig[i].save_local = FALSE;
	

#if 0
	Sts->Manufacture = Telesys;
	Sts->Supplier = Telesys;
#endif


//	Sts->RepeaterType[0] = HIBYTE(__TYPE_MiBOS_IRO_MIMO);
//	Sts->RepeaterType[1] = LOBYTE(__TYPE_MiBOS_IRO_MIMO);

	Sts->SystemVer = __SystemVer;
	Sts->RCUAddVer = __RCUAddVer;


	//IP Information

	g_SysSts->IPSts.OwnIp.GatewayAddr[0] = 192;
	g_SysSts->IPSts.OwnIp.GatewayAddr[1] = 168;
	g_SysSts->IPSts.OwnIp.GatewayAddr[2] = 1;
	g_SysSts->IPSts.OwnIp.GatewayAddr[3] = 1;

	g_SysSts->IPSts.OwnIp.SubnetAddr[0] = 255;
	g_SysSts->IPSts.OwnIp.SubnetAddr[1] = 255;
	g_SysSts->IPSts.OwnIp.SubnetAddr[2] = 0;
	g_SysSts->IPSts.OwnIp.SubnetAddr[3] = 0;

	g_SysSts->IPSts.BroadCastIp.IpAddr[0] = 255;
	g_SysSts->IPSts.BroadCastIp.IpAddr[1] = 255;
	g_SysSts->IPSts.BroadCastIp.IpAddr[2] = 255;
	g_SysSts->IPSts.BroadCastIp.IpAddr[3] = 255;	


	memcpy((INT8U *)&g_SysSts->IPSts.QEMHSIp.IpAddr[0], 		(INT8U *)&g_NodeMappingTable[NP_QEMHS_RCU].ip[0] , 4);
	memcpy((INT8U *)&g_SysSts->IPSts.QMHSIp.IpAddr[0],  		(INT8U *)&g_NodeMappingTable[NP_QMHS_RCU].ip[0]  , 4);

	memcpy((INT8U *)&g_SysSts->IPSts.QSHS_HUBIp[0].IpAddr[0],  	(INT8U *)&g_NodeMappingTable[NP_QHUB1_RCU].ip[0] , 4);	
	memcpy((INT8U *)&g_SysSts->IPSts.QSHS_HUBIp[1].IpAddr[0],  	(INT8U *)&g_NodeMappingTable[NP_QHUB2_RCU].ip[0] , 4);	
	memcpy((INT8U *)&g_SysSts->IPSts.QSHS_HUBIp[2].IpAddr[0],  	(INT8U *)&g_NodeMappingTable[NP_QHUB3_RCU].ip[0] , 4);	


	

	g_SysSts->IPSts.QEMHSIp.IpAddr[0] = 192;
	g_SysSts->IPSts.QEMHSIp.IpAddr[1] = 168;
	g_SysSts->IPSts.QEMHSIp.IpAddr[2] = 63;
	g_SysSts->IPSts.QEMHSIp.IpAddr[3] = 253;


	g_SysSts->IPSts.QMHSIp.IpAddr[0] = 192;
	g_SysSts->IPSts.QMHSIp.IpAddr[1] = 168;
	g_SysSts->IPSts.QMHSIp.IpAddr[2] = 15;
	g_SysSts->IPSts.QMHSIp.IpAddr[3] = 253;


	for ( i = 0; i < QSHS_QHUB_MAX; i++)
	{
		g_SysSts->IPSts.QSHS_HUBIp[i].IpAddr[0] = 192;
		g_SysSts->IPSts.QSHS_HUBIp[i].IpAddr[1] = 168;
		g_SysSts->IPSts.QSHS_HUBIp[i].IpAddr[2] = ((i+1)<<4) | 0x0E;
		g_SysSts->IPSts.QSHS_HUBIp[i].IpAddr[3] = 253;
	}
	
	g_SysSts->IPSts.AddOnQEMHSIp.IpAddr[0] = 192;
	g_SysSts->IPSts.AddOnQEMHSIp.IpAddr[1] = 168;
	g_SysSts->IPSts.AddOnQEMHSIp.IpAddr[2] = 63;
	g_SysSts->IPSts.AddOnQEMHSIp.IpAddr[3] = 251;


	g_SysSts->IPSts.AddOnQMHSIp.IpAddr[0] = 192;
	g_SysSts->IPSts.AddOnQMHSIp.IpAddr[1] = 168;
	g_SysSts->IPSts.AddOnQMHSIp.IpAddr[2] = 15;
	g_SysSts->IPSts.AddOnQMHSIp.IpAddr[3] = 251;


	for ( i = 0; i < QSHS_QHUB_MAX; i++)
	{
		g_SysSts->IPSts.AddOnQSHS_HUBIp[i].IpAddr[0] = 192;
		g_SysSts->IPSts.AddOnQSHS_HUBIp[i].IpAddr[1] = 168;
		g_SysSts->IPSts.AddOnQSHS_HUBIp[i].IpAddr[2] = ((i+1)<<4) | 0x0E;
		g_SysSts->IPSts.AddOnQSHS_HUBIp[i].IpAddr[3] = 251;
	}


	if (CheckFlag == TRUE)
	{

		//////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////
		// Buffer Init
		//////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////
		//ST_AmpHeader
		for ( i = 0; i < PAU_MAX; i++)
		{
			g_SysSts->AmpSts.PauMSG_ID[i] = 0x00;
			g_SysSts->AmpSts.Pau1stAttnRecv[i] = 0;
		
			g_SysSts->AmpSts.Pau1stRecv[i] = 0;
			g_SysSts->AmpSts.PauLinkFailCnt[i] = 0;
			g_SysSts->AmpSts.PauLinkRecoveryCnt[i] = 0;
			g_SysSts->AmpSts.PauPoll[i] = 0;

			g_SysSts->AmpSts.PauTx[i] = 0;
			g_SysSts->AmpSts.AmpInformationStatusRqstCnt[i] = 0;	
			g_SysSts->AmpSts.AmdStandbyAmpOnOffBp[i] = DISABLE;

			g_SysSts->AmpSts.CurAmpStandbyModeTime = 0xff;			//2016-08-27	clear
			g_SysSts->AmpSts.AmpStandbyModeOneTimeEnterFlag = TRUE;	//2016-08-27	clear

//2020-06-05 20pncr					g_SysSts->AmpSts.AsmSchModeOneTimeEnterFlag = TRUE;		//2020-04-16 20pncr


			g_SysSts->AmpSts.BattExtAmpOnOffBp[i] = DISABLE;
			g_SysSts->AmpSts.BattExtAttnBp[i] = 0;
			g_SysSts->AmpSts.BattExtRefTplAttn[i] = 0;
			
			g_SysSts->AmpSts.TPL_StartFlag[i] = 0;
			g_SysSts->AmpSts.PauComCheckCnt[i] = 0;
			g_SysSts->AmpSts.TPLCheckFalg[i] = 0;
			g_SysSts->AmpSts.TPLRefAttn[i] = 0;
			g_SysSts->AmpSts.TPL_DecStep[i] = 0;
			
			g_SysSts->AmpSts.PauSdOnOff[i] = 0;
			g_SysSts->AmpSts.GreenModeOnOff[i] = 0;

			g_SysSts->AmpSts.DpdFbAlarmCnt[i] = 0;
			g_SysSts->AmpSts.DpdFbNormalCnt[i] = 100;
			g_SysSts->AmpSts.DpdFb1HourCnt[i] = 0 ;

			g_SysSts->AmpSts.DpdFbFirstAlmCheckFlag[i] = TRUE ;
	
			g_SysSts->AmpSts.DpdErrAlarmCnt[i] = 0;
			g_SysSts->AmpSts.DpdErrNormalCnt[i] = 100;
			g_SysSts->AmpSts.DpdErr1HourCnt[i] = 0 ;

			g_SysSts->AmpSts.DpdErrFirstAlmCheckFlag[i] = TRUE ;

			g_SysSts->AmpSts.PauRealAmpOnOff[i] = DISABLE;
			
			g_SysSts->AmpSts.DpdFbAlarmStep[i] = DPD_INIT_CHECK;
			g_SysSts->AmpSts.DpdErrAlarmStep[i] = DPD_INIT_CHECK;

			g_SysSts->AmpSts.DpdFbAlarm[i] = NORMAL;
			g_SysSts->AmpSts.DpdErrAlarm[i] = NORMAL;

			g_SysSts->AmpSts.FwdLowAlarmCnt[i] = 5;

			g_SysSts->AmpSts.AmdStandbyAmpEnter[i] = DISABLE;		//2015-07-13
			
		//	g_SysSts->AmpSts.AmpStandbyModeRvsAmpBpVal[i] = ENABLE;	//2015-07-13
//			g_SysSts->AmpSts.RealRvsLocalAlarm[i] = NORMAL;

		//	g_SysSts->AmpSts.RvsAmpEepromOnOffCheck[i] = FALSE;		//2015-07-13

			g_SysSts->AmpSts.AmpDiffStsChkCnt[i] = 0;			//2016-07-11

		}

		for ( i = 0; i < PAYLOAD_PATH_MAX; i++)
		{
			//Rvs Spurious PayLoadOnOff, 2014-08-08
			g_SysSts->AmpSts.CurrRvsDigPwr[i] = -1000;
			g_SysSts->AmpSts.RvsDigPwrPayloadOffRefVal[i] = 0;
			g_SysSts->AmpSts.RvsDigPwrOffCnt[i] = 0;
			g_SysSts->AmpSts.RvsDigPwrOnCnt[i] = 0;
			g_SysSts->AmpSts.RvsDigPwrPayLoadOffFlag[i]= FALSE;

			g_SysSts->AmpSts.CurrPayloadAmpOff[i]= 0xFF;
			
		}

		g_SysSts->AmpSts.CurrRvsSpuriousPayLoadOnOff = 0xFF;
		
		for ( i = 0; i < PAU_PATH_INX_MAX; i++)
		{
			g_SysSts->AmpSts.PauUnUseFlag[i] = 0;
			g_SysSts->AmpSts.BandSelAmpEnter[i] = DISABLE;		//2015-07-13
		}
		//for ( i = 0; i < 5; i++) g_SysSts->AmpSts.ExpioAlarmCnt[i] = 0;


		g_SysSts->AmpSts.PauAttn10dBCtrlFlag = FALSE;
		g_SysSts->AmpSts.PauAttn0dBCtrlFlag = FALSE;
		
		g_SysSts->AmpSts.currAmpStandbyModeOnOff = ENABLE;// = Enable;
		g_SysSts->AmpSts.AmdStandbyModeStep = AMP_STANDBY_MODE_INIT_CHECK;// = AMP_STANDBY_MODE_INIT_CHECK;
		g_SysSts->AmpSts.AmdStandbyModeCnt = 0;
		g_SysSts->AmpSts.currAmpStandbyModePath.Data[0] = DISABLE;
		g_SysSts->AmpSts.currAmpStandbyModePath.Data[1] = DISABLE;
		g_SysSts->AmpSts.AmdStandbyModeFirstCnt= 0;

		g_SysSts->AmpSts.BattExtModeStep = BATT_AC_ALM_CHECK;

		g_SysSts->AmpSts.BattExtTimeCnt = 0;

		g_SysSts->AmpSts.AcAlarm = NORMAL;
		g_SysSts->AmpSts.AcAlarmCnt = 150;		//5Sec		
		for ( i = 0; i < 30; i++) g_SysSts->AmpSts.ExpioAlarmCnt[i] = 0;

		//2014-07-22
		g_SysSts->AmpSts.BatteryInsert = NORMAL;
		g_SysSts->AmpSts.BattertInsertCnt = 0;
		
		g_SysSts->AmpSts.DL_SW_Cnt_Lte08 = 0;			
		g_SysSts->AmpSts.DL_SW_Cnt_Lte18 = 0;			
		g_SysSts->AmpSts.DL_SW_Cnt_WLte21  = 0;		
		g_SysSts->AmpSts.DL_SW_Cnt_Lte26 = 0;			
		g_SysSts->AmpSts.CurrDeviceAlarm_Lte08 = 0xFF;	
		g_SysSts->AmpSts.CurrDeviceAlarm_Lte18 = 0xFF;	
		g_SysSts->AmpSts.CurrDeviceAlarm_WLte21 = 0xFF;	
		g_SysSts->AmpSts.CurrDeviceAlarm_Lte26 = 0xFF;	

		g_SysSts->AmpSts.DL_SW_Step_Lte08 = 0;		
		g_SysSts->AmpSts.DL_SW_Step_Lte18 = 0;		
		g_SysSts->AmpSts.DL_SW_Step_WLte21 = 0;		
		g_SysSts->AmpSts.DL_SW_Step_Lte26 = 0;		
		g_SysSts->AmpSts.FA_3G_Step = 0;		

		g_SysSts->AmpSts.UL_SW_Cnt_WLte21 = 0;			
		g_SysSts->AmpSts.CurrRvsAmp_WLte21 = 0xFF;	
		g_SysSts->AmpSts.UL_SW_Step_WLte21 = UL_SW_DEVICE_FAIL_CHECK;		

		//2016-05-24
		for ( j = 0; j < PAU_MAX; j++)
		{
			for ( i = 0; i < PAU_THRESHOLD_FLAG; i++) 	g_SysSts->AmpSts.CurAmpThresholdFlag[j].Data[i] = 0x00;
			for ( i = 0; i < PAU_TRX_FLAG; i++) 		g_SysSts->AmpSts.CurAmpTRxPathFlag[j].Data[i] = 0x00;

#ifdef NEVER
			for ( i = 0; i < 2; i++) g_SysSts->AmpSts.CurApdAmpThresholdFlag[j].Data[i] = 0x00;
			for ( i = 0; i < PAU_APD_TRX_FLAG; i++) g_SysSts->AmpSts.CurApdAmpTRxPathFlag[j].Data[i] = 0x00;

			g_SysSts->AmpSts.CurAmpApdFlag[j].Data = 0x00;
#endif /* NEVER */
		}

		g_SysSts->AmpSts.MimoStandbyModeLte08Step = MIMO_STANDBY_MODE_INIT_CHECK;
		g_SysSts->AmpSts.MimoStandbyModeLte18Step = MIMO_STANDBY_MODE_INIT_CHECK;
		g_SysSts->AmpSts.MimoStandbyModeLte21Step = MIMO_STANDBY_MODE_INIT_CHECK;
		g_SysSts->AmpSts.MimoStandbyModeLte26Step = MIMO_STANDBY_MODE_INIT_CHECK;
		g_SysSts->AmpSts.MimoStandbyModeTimeCnt_Lte08 = 0;
		g_SysSts->AmpSts.MimoStandbyModeTimeCnt_Lte18 = 0;
		g_SysSts->AmpSts.MimoStandbyModeTimeCnt_Lte21 = 0;
		g_SysSts->AmpSts.MimoStandbyModeTimeCnt_Lte26 = 0;

		g_SysSts->AmpSts.MimoStandbyModeAmpOnCnt_Lte08 = 0;	//2017-03-28 MimoStandby
		g_SysSts->AmpSts.MimoStandbyModeAmpOnCnt_Lte18 = 0;	//2017-03-28 MimoStandby
		g_SysSts->AmpSts.MimoStandbyModeAmpOnCnt_Lte21 = 0;	//2017-03-28 MimoStandby
		g_SysSts->AmpSts.MimoStandbyModeAmpOnCnt_Lte26 = 0;	//2017-03-28 MimoStandby

		g_SysSts->AmpSts.currMimoStandbyModeOnOff = ENABLE;

		g_SysSts->AmpSts.SleepModeCheck = DISABLE;	

		//2016-06-20
		for ( i = 0; i < PAU_MAX; i++)
		{
			g_SysSts->AmpSts.MimoStandbyModeEndFlag[i] = FALSE;
			g_SysSts->AmpSts.MimoStandbyAmpEnter[i] = DISABLE;
			g_SysSts->AmpSts.CellSleepModeEnter[i] = DISABLE;		//2025 pncr 26-01-14	
		}			
		//
	//	g_SysSts->AmpSts.CW0OnOff_Lte21_S = DISABLE;							
	//	g_SysSts->AmpSts.CW0OnOff_Lte21_M = DISABLE;							




		//ST_Download
		g_SysSts->DLSts.DownloadFlag.Data = FALSE;
		for (i = 0; i < C_DL_TOTAL_MDL_INX_MAX; i++)
			g_SysSts->DLSts.RCUZIP_Download[i] = FALSE;
		g_SysSts->DLSts.DownloadTimer = 0;
		g_SysSts->DLSts.InternalDownLoadStep_AmpSiso = INT_DL_WAIT;
		g_SysSts->DLSts.InternalDownLoadStep_AmpMimo = INT_DL_WAIT;
		g_SysSts->DLSts.InternalDownLoadStep_PSU = INT_DL_WAIT;
		g_SysSts->DLSts.InternalDownLoadStep_DtuSiso = INT_DL_WAIT;
		g_SysSts->DLSts.InternalDownLoadStep_DtuMimo = INT_DL_WAIT;


		//ST_Shutdown
		g_SysSts->SDSts.SdStep_DigBD = 0;
		g_SysSts->SDSts.SdCheckTime_DigBD = 20;
		g_SysSts->SDSts.SdWaitCnt_DigBD = 0;

		g_SysSts->SDSts.SdStep_PD = 0;
		g_SysSts->SDSts.SdCheckTime_PD = 20;
		g_SysSts->SDSts.SdWaitCnt_PD = 0;

		for ( i = 0; i < PAU_MAX; i++ ) 		//2017-01-24 tnl
		{
			g_SysSts->SDSts.SdStep_Amp[i] = 0;
			g_SysSts->SDSts.SdCheckTime_Amp[i] = 20;
			g_SysSts->SDSts.SdWaitCnt_Amp[i] = 0;
		}

		//ST_Delay
		g_SysSts->DelaySts.RoDelaySetFlag = 0;			//RO???? ?????? Flag ?????? Delay ??u
		g_SysSts->DelaySts.RoDelayOduSetFlag = 0;		//RO???? ODU?? Delay ???? Flag

		g_SysSts->DelaySts.AutoDelayCheckFlag = 0;		//1?ð? ???? ???????? ?????? ?????? ???? u? 

		g_SysSts->DelaySts.DelaySet_Path = 0x0000; 
		g_SysSts->DelaySts.DelayMeasureUpdate_Path = 0x0000; 				//2013-01-25	??? Path Delay Update?? Flag
		g_SysSts->DelaySts.AutoDelaySet_Path = 0x0000; 

		g_SysSts->DelaySts.AutoDelaySetRetryCnt = 0;
		g_SysSts->DelaySts.AutoDelaySetRetryFlag = 0;

		g_SysSts->DelaySts.DelayUpNodeCascasdeRecvFlag = FALSE;		//Delay ?????? ???????? ???? Mhs,Shs Link Delay Data Flag	, 3???? ??? ???? 
		g_SysSts->DelaySts.DelayRoCascasdeRecvFlag = FALSE;			//Delay ?????? ???????? ???? Ro Link Delay Data Flag 		, 3???? ??? ????

		g_SysSts->DelaySts.AutoDelaySetStep = AUTO_DELAY_UP_NODOE_COM_CHECK;

		g_SysSts->DelaySts.DelaySetOnOffFlag = FALSE;
		g_SysSts->DelaySts.DelayValRecvFlag = FALSE;				//???? Node???? Delay ?????? ?????? u? 


#ifdef NEVER
		for ( i = 0; i < 2; i++ ) 
		{
			g_SysSts->DelaySts.AutoFwdFPGADelaySet_Lte21_S[i] = 0x00; 		
			g_SysSts->DelaySts.AutoFwdFPGADelaySet_Lte21_M[i] = 0x00;	
			g_SysSts->DelaySts.AutoRvsFPGADelaySet_Lte21_S[i] = 0x00; 		
			g_SysSts->DelaySts.AutoRvsFPGADelaySet_Lte21_M[i] = 0x00;	
		}

		g_SysSts->DelaySts.AutoFPGADelaySetCnt_Lte21_S = 0;	
		g_SysSts->DelaySts.AutoFPGADelaySetCnt_Lte21_M = 0;	
#endif /* NEVER */

		for ( PathInx = 0; PathInx < PAU_PATH_INX_MAX; PathInx++)
		{
			for ( i = 0; i < 2; i++)
			{
				g_SysSts->DelaySts.AutoFwdFPGADelaySet[PathInx][i] = 0x00;
				g_SysSts->DelaySts.AutoRvsFPGADelaySet[PathInx][i] = 0x00;
			}	
			g_SysSts->DelaySts.AutoFPGADelaySetCnt[PathInx] = 0x00;
		}	


		g_SysSts->DelaySts.AutoDelaySetWaitCnt = 0;

		for ( i = 0; i < 2; i++ ) 
		{
			g_SysSts->DelaySts.DelayMeasuredValue1ST_Lte21[i] = 0x00; 		
			g_SysSts->DelaySts.DelayMeasuredValue1ST_Lte21_M[i] = 0x00;	
			g_SysSts->DelaySts.DelayMeasuredValue2ND_Lte21[i] = 0x00; 		
			g_SysSts->DelaySts.DelayMeasuredValue2ND_Lte21_M[i] = 0x00;	
		}

		g_SysSts->DelaySts.Delay600uSFlag_Lte21 = FALSE;
		g_SysSts->DelaySts.Delay600uSFlag_Lte21_M = FALSE;

		
		
		//ST_RvsSelfTest
		g_SysSts->SelfSts.RvsSelfTestOnOff = DISABLE;
		g_SysSts->SelfSts.RvsSelfTestCnt = 0;
		g_SysSts->SelfSts.RvsSelfTestStep = 0;
		g_SysSts->SelfSts.CurrRvsSelfTestOnOff = DISABLE;

		for ( i = 0; i < PAU_PATH_INX_MAX; i++ ) g_SysSts->SelfSts.RvsSelfTestOkFlag[i] = FALSE; 	//2016-05-24

		//ST_CW
		for ( i = 0; i < CW_RVS_MAX; i++ ) 
		{
			g_SysSts->CwSts.CWOnCnt[i] = 0;
			g_SysSts->CwSts.CWOnOffFlag[i] = FALSE;
			g_SysSts->CwSts.CWOnOffVal[i] = DISABLE;

			g_SysSts->CwSts.CWOnOffChk[i] = DISABLE;		//2017-01-24
		}

			g_SysSts->CwSts.CWOffSendFlag = FALSE;

		//ST_ODU	//Inventory
		for ( i = 0; i < NODE_ODU_MAX; i++) g_SysSts->OduSts.InventoryFirstRecvFlag[i] = FALSE;//TRUE;//2015-04-06	FALSE;
//2015-04-06		g_SysSts->OduSts.InventoryCnt = 0;
		
		g_SysSts->OduSts.AutoIDFrameIDSetFlag = FALSE;
	//	g_SysSts->OduSts.AutoIDFrameIDSet[3];

		g_SysSts->OduSts.Odu_FirstRecive[DTU_SISO] = FALSE;
		g_SysSts->OduSts.Odu_FirstRecive[DTU_MIMO] = FALSE;

		//g_SysSts->OduSts.OduSerLinkFail = NORMAL;

		for ( i = 0; i < NODE_ODU_MAX; i++)
		{
			g_SysSts->OduSts.OduLinkFail[i] = NORMAL;
			g_SysSts->OduSts.ODUCommLinkFailCnt[i] = 0;
			g_SysSts->OduSts.ODUCommTx[i] = FALSE;
		}

		g_SysSts->OduSts.QroPsuResetFlag = FALSE;
		g_SysSts->OduSts.QroPsuResetOduSendFlag = FALSE;
		g_SysSts->OduSts.QroPsuResetCnt = 0;

		g_SysSts->OduSts.IDSetStep = RCU_ID_SERIAL_SEND;
		g_SysSts->OduSts.OduSerFirstRecvFlag = FALSE;
		g_SysSts->OduSts.OduEthFirstRecvFlag = FALSE;

		g_SysSts->OduSts.UpNodeAutoIDSetFlag = FALSE;
		g_SysSts->OduSts.UpNodeAutoIDSetCnt = 0;

		//g_SysSts->OduSts.IpConflictCheckIP[4];

		//ST_SectorModeUse 		OduSectorModeUse;		// 0x026F	3:Sector1, 4:Sector2
		//ST_AddOnSectorModeUse 	OduAddOnSectorModeUse;	// 0x1E14	0:Sector1, 1:Sector2

		g_SysSts->OduSts.CurrSfpInsertMain = 0xFF;
		g_SysSts->OduSts.CurrSfpInsertExt0 = 0xFF;
		g_SysSts->OduSts.CurrSfpInsertExt1 = 0xFF;


		g_SysSts->OduSts.FpgaFrameIDCnt = 0;

		g_SysSts->OduSts.QroInitIdSetSetp = QRO_ID_INIT_SET_DEFAULT_IP_SET;

		g_SysSts->OduSts.QroIdSetSetp = QRO_ID_SET_NOT_USE;
		//g_SysSts->OduSts.QroAutoIdSetSetp = QRO_ID_SET_NOT_USE;		Alarm.c Init->

		g_SysSts->OduSts.IpConflictCheckCnt = 0;
		g_SysSts->OduSts.IpConflictCheck = 0xFF;	
		g_SysSts->OduSts.FramIDCheckCnt = 0;
		g_SysSts->OduSts.ArpCheckCnt = 0;


		g_SysSts->OduSts.OptStsCheckCnt= 0;

		g_SysSts->OduSts.OduSerCommCheckCnt = 0;
		g_SysSts->OduSts.OduEthCommCheckCnt= 0;
		
		g_SysSts->OduSts.ODUEthCommLinkFailCnt = 0;

		g_SysSts->OduSts.TS2ReturnOnOffCnt = 0;

		g_SysSts->OduSts.DefaultFwdPathSelFlag = TRUE;
		g_SysSts->OduSts.CurrDigitalSleepModeOnOff = 0xFF;

		g_SysSts->OduSts.PauAttnCheckCnt = 0;
		g_SysSts->OduSts.PauAttn10dBCtrlFlag = FALSE;
		g_SysSts->OduSts.PauAttn0dBCtrlFlag = FALSE;

		//g_SysSts->OduSts.AmpStsTx0TplAttn;	// 0xAC34		// Digital				
		//g_SysSts->OduSts.FwdOutAttn_3G;
		//g_SysSts->OduSts.FwdOutAttn_Lte4th_S;
		//g_SysSts->OduSts.FwdOutAttn_Lte4th_M;
		//g_SysSts->OduSts.FwdOutAttn_Lte21_S;
		//g_SysSts->OduSts.FwdOutAttn_Lte21_M;
		//g_SysSts->OduSts.FwdO utAttn_3G_M;




		g_SysSts->OduSts.CurrWaveType = 0xFF;

		g_SysSts->OduSts.WaveDataStep = WAVE_GRAPH_INIT;


		g_SysSts->OduSts.SdStep_ID = 0;
		g_SysSts->OduSts.SdCheckTime_ID = 20;
		g_SysSts->OduSts.SdWaitCnt_ID = 0;


		g_SysSts->OduSts.CurrOpticChangeOverOnOff = 0xFF;
//2016-08-03 ???? 			g_SysSts->OduSts.CurrWcdmaRvsPathSel = 0xFF;

		//ST_SECTOR
	//	g_SysSts->OduSts.SectorMode_3G;			//Sector Mode Data ??, 
	//	g_SysSts->SecSts.AddOnSectorMode_Lte21;		//Sector Mode Data ??, 
	//	g_SysSts->SecSts.AddOnSectorMode_Lte4th;		//Sector Mode Data ??, 

	//	g_SysSts->SecSts.CurrAddOnSectorMode_Lte21;	//??????.
	//	g_SysSts->SecSts.CurrAddOnSectorMode_Lte4th;	//??????.

//2016-10-25		g_SysSts->SecSts.SectorMode3GStep = SEC_EXT3G_NO_CHECK;
//2016-10-25		g_SysSts->SecSts.SectorMode3GUpNodeStep = SEC_EXT3G_AMP_USE_CHECK;

//2016-10-25		g_SysSts->SecSts.SectorModeUserCtrl_3G = FALSE;			//????? ?????
		g_SysSts->SecSts.InventoryCtrlFlag = FALSE;

		//ST_FrontLed
		//LEDStatus[LED_SelMax];// = {0,};
		g_SysSts->LedSts.BlinkFlag = FALSE;


		//ST_ALARM
		//INT8U LimitAlarmCnt[50];
		g_SysSts->AlmSts.OptErrorFlag = FALSE;
		g_SysSts->AlmSts.OptErrorCnt = 0;

		g_SysSts->AlmSts.PwrErrorFlag = FALSE;
		g_SysSts->AlmSts.PwrErrorCnt = 0;

		g_SysSts->AlmSts.LinkFailCause = LINK_FAIL_CAUSE_ETC;

		g_SysSts->AlmSts.chkDnrAlarmReport = 0;

		g_SysSts->AlmSts.chkReport = RESET;
		g_SysSts->AlmSts.AlarmFirstCheckFlag = FALSE;	

		g_SysSts->AlmSts.FirstAlarmReportFlag = TRUE;

		for( i = 0; i < ALM_TYPE_INX_MAX; i++)
		{
			g_SysSts->AlmSts.AlarmCheckRetryCnt[i] = 0;
		}
		
		g_SysSts->AlmSts.ResetAlarmFlag = FALSE;

		//ResetCause;	//eeprom
		g_SysSts->AlmSts.BatteryFailStep = BATT_CHARGE_DISABLE_CTRL;
		g_SysSts->AlmSts.BatteryFailCnt = 0;
		g_SysSts->AlmSts.SDDigitalBDAlarm = NORMAL;
		g_SysSts->AlmSts.SDPDAlarm = NORMAL;

		for ( i = 0; i < DTU_MAX; i++)
		{
			//g_SysSts->AlmSts.FanAlmPayloadStep[i] = 0;
			g_SysSts->AlmSts.FanAlmPayloadAlmCnt[i] = 0;
			g_SysSts->AlmSts.FanAlmPayloadNormalCnt[i] = 0;

			g_SysSts->AlmSts.FanAlmPayloadLte21Bp[i] = ENABLE;
			g_SysSts->AlmSts.FanAlmPayloadLte26_10MBp[i] = ENABLE;
			g_SysSts->AlmSts.FanAlmPayloadLte26_20MBp[i] = ENABLE;
		}
		

		//ST_Broadcast
#ifdef NEVER
		g_SysSts->BroadSts.BroadcastFirstRecvFlag_QEMHS = FALSE;
		g_SysSts->BroadSts.BroadcastFirstRecvFlag_QMHS = FALSE;

		g_SysSts->BroadSts.BroadcastFirstRecvUpNodeFlag_QEMHS = FALSE;				//V1.6.00 2013-04-18, ???? ???? Link Fail?? ???? 			
		g_SysSts->BroadSts.BroadcastFirstRecvUpNodeFlag_QMHS = FALSE;					//V1.6.00 2013-04-18, ???? ???? Link Fail?? ???? 
#endif /* NEVER */
		g_SysSts->BroadSts.BroadcastTimeRecvFlag = FALSE;		//Broadcast ?ð? ???? ?????? u?
		g_SysSts->BroadSts.ValidBroadcastTimeRecvFlag = FALSE;
		
		g_SysSts->BroadSts.AddOnBroadcastFirstRecvFlag_QEMHS = FALSE;
		g_SysSts->BroadSts.AddOnBroadcastFirstRecvFlag_QMHS = FALSE;

		g_SysSts->BroadSts.AddOnBroadcastFirstRecvUpNodeFlag_QEMHS = FALSE;				//V1.6.00 2013-04-18, ???? ???? Link Fail?? ???? 			
		g_SysSts->BroadSts.AddOnBroadcastFirstRecvUpNodeFlag_QMHS = FALSE;					//V1.6.00 2013-04-18, ???? ???? Link Fail?? ???? 

		g_SysSts->BroadSts.FaOffFlag_2G = FALSE;
		g_SysSts->BroadSts.FaOffFlag_3G = FALSE;

		g_SysSts->BroadSts.FwUpDateTimeRecvFlag = FALSE;
		

		for ( i = 0; i < QSHS_QHUB_MAX; i++)
		{
#ifdef NEVER
			g_SysSts->BroadSts.BroadcastFirstRecvFlag_QSHS[i] = FALSE;
			g_SysSts->BroadSts.BroadcastFirstRecvFlag_QHUB[i] = FALSE;
			g_SysSts->BroadSts.BroadcastFirstRecvUpNodeFlag_QSHS[i] = FALSE;
			g_SysSts->BroadSts.BroadcastFirstRecvUpNodeFlag_QHUB[i] = FALSE;
#endif /* NEVER */
			g_SysSts->BroadSts.AddOnBroadcastFirstRecvFlag_QSHS[i] = FALSE;
			g_SysSts->BroadSts.AddOnBroadcastFirstRecvFlag_QHUB[i] = FALSE;
			g_SysSts->BroadSts.AddOnBroadcastFirstRecvUpNodeFlag_QSHS[i] = FALSE; 
			g_SysSts->BroadSts.AddOnBroadcastFirstRecvUpNodeFlag_QHUB[i] = FALSE;	
		}

		g_SysSts->BroadSts.TopNodeVersionRecvFlag = FALSE;	//2015-04-06
		
		//ST_VFD
		g_SysSts->VfdSts.FirstPrintf = FALSE;
		g_SysSts->VfdSts.InitDisplayFlag = FALSE;
		

		g_SysSts->VfdSts.StsConnectCheck = FALSE;					
		g_SysSts->VfdSts.TimerStsConnectCheck = 0;				
		g_SysSts->VfdSts.TimerStsConnectLmt = Time1Min;	

		g_SysSts->VfdSts.VfdInitFlag = FALSE;
		g_SysSts->VfdSts.currVfdDisplayFlag = 0xFF;

		g_SysSts->VfdSts.VFDPwrOnOff = DISABLE;
		g_SysSts->VfdSts.RcuDownloadFlag = FALSE;

		g_SysSts->VfdSts.IntINCKey = 0;
		g_SysSts->VfdSts.IntDECKey = 0;
		g_SysSts->VfdSts.IntMNUKey = 0;
		g_SysSts->VfdSts.IntESCKey = 0;
		g_SysSts->VfdSts.IntENTKey = 0;

		//ST_TimerSts
		g_SysSts->TimerSts.TimerQEMHSLinkFail = 0;//,
		g_SysSts->TimerSts.TimerQMHSLinkFail = 0;		
		g_SysSts->TimerSts.TimerQSHS_EHB1LinkFail = 0;
		g_SysSts->TimerSts.TimerQSHS_EHB2LinkFail = 0;		
		g_SysSts->TimerSts.TimerQSHS_EHB3LinkFail = 0; 

		g_SysSts->TimerSts.TimerAddOnQEMHSLinkFail = 0;//,
		g_SysSts->TimerSts.TimerAddOnQMHSLinkFail = 0;		
		g_SysSts->TimerSts.TimerAddOnQSHS_EHB1LinkFail = 0;
		g_SysSts->TimerSts.TimerAddOnQSHS_EHB2LinkFail = 0;		
		g_SysSts->TimerSts.TimerAddOnQSHS_EHB3LinkFail = 0; 	


		g_SysSts->TimerSts.TimerCwOn3MinCheck = 0; 	

//2015-08-28		g_SysSts->TimerSts.TimerAlmReport = 0; 	
//2015-08-28		g_SysSts->TimerSts.TimerAlmReportLmt = (PAU_INIT_SET_TIME + (Time1Sec*40L));	//0; 		//2014-08-20
			
//2015-08-28		g_SysSts->TimerSts.TimerAlmReportRetry = 0; 	
//2015-08-28		g_SysSts->TimerSts.TimerAlmReportRetryLmt = 0; 	
		
		g_SysSts->TimerSts.TimerRxAttnCtrl = 0;//
		g_SysSts->TimerSts.TimerRxAttnCtrlLmt = Time10mSec;//

		g_SysSts->TimerSts.TimerSectorChangDelayCtrl = 0;
		g_SysSts->TimerSts.TimerSectorChangDelayCtrlLmt = 0;
		g_SysSts->TimerSts.TimerSectorChangDelayCtrlFlag = FALSE;// = FALSE;


		g_SysSts->TimerSts.TimerAmpStandByMode = 0;

		for ( i = 0; i < PAU_MAX; i++)
		{
			g_SysSts->TimerSts.TimerMimoStandByMode[i] = 0;		//2016-06-20
		}
		g_SysSts->TimerSts.TimerRvsSelfTest = 0;

		g_SysSts->TimerSts.TimerSectorModeCtrl = 0;

		//ST_BipSts
		for ( i = 0; i < BIP_INX_MAX; i++)
		{
			g_SysSts->BipSts.BipSumCnt[i] = 0;
			g_SysSts->BipSts.BipSumTimeCnt[i] = 0;
			g_SysSts->BipSts.BipSumAlarmCnt[i] = 0;
			g_SysSts->BipSts.BipSumTimeCntSetFlag[i] = FALSE;
			g_SysSts->BipSts.BipAlarm[i] = 0;
			g_SysSts->BipSts.CurrBipAlarm[i] = 0;
			g_SysSts->BipSts.BipAlarmMaskFlag[i] = FALSE;
			g_SysSts->BipSts.CurrBipAlarmMaskFlag[i] = 0xFF;		
		}
		
#ifdef NEVER
		g_SysSts->BipSts.BipSumCnt = 0;
		g_SysSts->BipSts.ExtBip0SumCnt = 0;
		g_SysSts->BipSts.ExtBip1SumCnt = 0;
		
		g_SysSts->BipSts.BipSumTimeCnt = 0;
		g_SysSts->BipSts.ExtBip0SumTimeCnt = 0;
		g_SysSts->BipSts.ExtBip1SumTimeCnt = 0;
		
		g_SysSts->BipSts.BipSumAlarmCnt = 0;
		g_SysSts->BipSts.ExtBip0SumAlarmCnt = 0;
		g_SysSts->BipSts.ExtBip1SumAlarmCnt = 0;
		
		g_SysSts->BipSts.BipSumTimeCntSetFlag = FALSE;
		g_SysSts->BipSts.ExtBip0SumTimeCntSetFlag = FALSE;
		g_SysSts->BipSts.ExtBip1SumTimeCntSetFlag = FALSE;

		g_SysSts->BipSts.Bip0Alarm = 0;
		g_SysSts->BipSts.ExtBip0Alarm = 0;
		g_SysSts->BipSts.ExtBip1Alarm = 0;
		
		g_SysSts->BipSts.CurrBip0Alarm = 0;
		g_SysSts->BipSts.CurrExtBip0Alarm = 0;
		g_SysSts->BipSts.CurrExtBip1Alarm = 0;

		g_SysSts->BipSts.BipAlarmMaskFlag = FALSE;
		g_SysSts->BipSts.ExtBip0AlarmMaskFlag = FALSE;
		g_SysSts->BipSts.ExtBip1AlarmMaskFlag = FALSE;

		g_SysSts->BipSts.CurrBipAlarmMaskFlag = 0xFF;
		g_SysSts->BipSts.CurrExtBip0AlarmMaskFlag = 0xFF;
		g_SysSts->BipSts.CurrExtBip1AlarmMaskFlag = 0xFF;
#endif /* NEVER */


		//////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////
		
		//Timer Init
		
		for ( i = 0; i < NODE_PAU_MAX; i++) g_AmpPtr[i].tx_timer = get_tickcount();

		for ( i = 0; i < NODE_ODU_MAX; i++) g_OduPtr[i].tx_timer = get_tickcount();

		g_SysSts->TimerSts.TimerCwOn3MinCheck = get_tickcount();

		//Init Value
		Sts->MimoStandbyModeSts = DISABLE;

		Sts->CurrBattInsert = 0xFF;
	}
	else
	{
#ifdef NEVER
		g_SysSts->BroadSts.BroadcastFirstRecvFlag_QEMHS = FALSE;
		g_SysSts->BroadSts.BroadcastFirstRecvFlag_QMHS = FALSE;

		g_SysSts->BroadSts.BroadcastFirstRecvUpNodeFlag_QEMHS = FALSE;				//V1.6.00 2013-04-18, ???? ???? Link Fail?? ???? 			
		g_SysSts->BroadSts.BroadcastFirstRecvUpNodeFlag_QMHS = FALSE;					//V1.6.00 2013-04-18, ???? ???? Link Fail?? ???? 
#endif /* NEVER */
		g_SysSts->BroadSts.BroadcastTimeRecvFlag = FALSE;		//Broadcast ?ð? ???? ?????? u?
		g_SysSts->BroadSts.ValidBroadcastTimeRecvFlag = FALSE;

		g_SysSts->BroadSts.AddOnBroadcastFirstRecvFlag_QEMHS = FALSE;
		g_SysSts->BroadSts.AddOnBroadcastFirstRecvFlag_QMHS = FALSE;

		g_SysSts->BroadSts.AddOnBroadcastFirstRecvUpNodeFlag_QEMHS = FALSE;				//V1.6.00 2013-04-18, ???? ???? Link Fail?? ???? 			
		g_SysSts->BroadSts.AddOnBroadcastFirstRecvUpNodeFlag_QMHS = FALSE;					//V1.6.00 2013-04-18, ???? ???? Link Fail?? ???? 

		//g_SysSts->BroadSts.FaOffFlag_3G = FALSE;

		//g_SysSts->BroadSts.FwUpDateTimeRecvFlag = FALSE;
		
		for ( i = 0; i < QSHS_QHUB_MAX; i++)
		{
#ifdef NEVER
			g_SysSts->BroadSts.BroadcastFirstRecvFlag_QSHS[i] = FALSE;
			g_SysSts->BroadSts.BroadcastFirstRecvFlag_QHUB[i] = FALSE;
			g_SysSts->BroadSts.BroadcastFirstRecvUpNodeFlag_QSHS[i] = FALSE;
			g_SysSts->BroadSts.BroadcastFirstRecvUpNodeFlag_QHUB[i] = FALSE;
#endif /* NEVER */
			g_SysSts->BroadSts.AddOnBroadcastFirstRecvFlag_QSHS[i] = FALSE;
			g_SysSts->BroadSts.AddOnBroadcastFirstRecvFlag_QHUB[i] = FALSE;
			g_SysSts->BroadSts.AddOnBroadcastFirstRecvUpNodeFlag_QSHS[i] = FALSE; 
			g_SysSts->BroadSts.AddOnBroadcastFirstRecvUpNodeFlag_QHUB[i] = FALSE;	

		}

		g_SysSts->BroadSts.BroadcastDtuCnt_QMHS = 0;	//2015-11-01
		g_SysSts->BroadSts.BroadcastDtuFirstFlag_QMHS = FALSE;	//2015-11-01
	}


	//2015-07-13
	g_SysSts->RvsPath_2G_RecvFlag_QMHS = FALSE;

	//2015-07-13
	for ( i = 0; i < QSHS_QHUB_MAX; i++)
	{
		g_SysSts->RvsPath_2G_RecvFlag_QSHS[i] = FALSE;
	}

#ifdef NEVER	//2016-07-28
	//2015-07-13
	for ( i = 0; i < 2; i++)
	{
		g_QMHSBroadSts->RvsPathSel.Data[i] = 0x00;		//Main
		g_QSHSBroadSts[0].RvsPathSel.Data[i] = 0x00;		//Main
		g_QSHSBroadSts[1].RvsPathSel.Data[i] = 0x00;		//Main
		g_QSHSBroadSts[2].RvsPathSel.Data[i] = 0x00;		//Main

		g_QMHSBroadSts->RvsPathSel_2G.Data[i] = 0x00;		//Main
		g_QSHSBroadSts[0].RvsPathSel_2G.Data[i] = 0x00;		//Main
		g_QSHSBroadSts[1].RvsPathSel_2G.Data[i] = 0x00;		//Main
		g_QSHSBroadSts[2].RvsPathSel_2G.Data[i] = 0x00;		//Main
	}
#endif /* NEVER */

	g_UpNodeSts->UpNodeInLowAlarm_3G 			= ALARM;
//2016-10-25	g_UpNodeSts->UpNodeInLowAlarm_Ext3G 		= NORMAL;
	g_UpNodeSts->UpNodeInLowAlarm_Lte21_S 		= ALARM;
	g_UpNodeSts->UpNodeInLowAlarm_Lte21_M 		= ALARM;
	g_UpNodeSts->UpNodeInLowAlarm_2G_S 			= ALARM;
	g_UpNodeSts->UpNodeInLowAlarm_Lte08_S 		= ALARM;
	g_UpNodeSts->UpNodeInLowAlarm_Lte08_M 		= ALARM;
	g_UpNodeSts->UpNodeInLowAlarm_Lte18_S 		= ALARM;
	g_UpNodeSts->UpNodeInLowAlarm_Lte18_M 		= ALARM;
	g_UpNodeSts->UpNodeInLowAlarm_Lte26_20M_S 	= ALARM;
	g_UpNodeSts->UpNodeInLowAlarm_Lte26_20M_M 	= ALARM;
	g_UpNodeSts->UpNodeInLowAlarm_Lte26_10M_S 	= ALARM;
	g_UpNodeSts->UpNodeInLowAlarm_Lte26_10M_M 	= ALARM;

	//g_UpNodeSts->QEMHS_WcdmaUse = _UNUSE;

	g_UpNodeSts->Manufacture = 0x00;

	
	if (CheckFlag == TRUE)
	{
		// Index of tmp file of Alarm log is started as 1.
		g_AlarmLogInfo->index = 1;
		g_AlarmLogInfo->ignore_counter = 150;// ignore 5sec (about)     150; 		// ignore 15sec (about)
		if (is_empty_dir(NULL, LOG_PATH_VOLATILE))
		{
			sys_rm(LOG_PATH_VOLATILE, NULL, 1);
		}

		if (is_empty_dir(NULL, FTP_ZIP_PATH) == FALSE)
		{
			if (ReadEEprom(Bp_BeginCompressedDownload) == 0)
			{
				fw_dbgf(D_INFO, VT_GREEN "Move Compressed File\n" VT_END);
				sys_mv(FTP_ZIP_OLD_PATH, FTP_ZIP_PATH, FIRMWARE_FILE, 1);
			}
			else
			{
				fw_dbgf(D_INFO, VT_GREEN "Restart Compressed Download Mode\n" VT_END);
				WRCS_C_DL_Set_Download_State(ReadEEprom(Bp_C_DL_ROState));
				g_SysSts->DLSts.FwUpdateRestart = TRUE;
				g_SysSts->DLSts.StandByMode = ReadEEprom(Bp_C_DL_StandByMode);
			}
		}
	}
	
	//TreeInitInformaion();
	g_SysSts->AllInitFlag = TRUE;
	fw_dbgf( D_ERR, VT_YELLOW "System Verion V%x %x\n" VT_END,__SystemVer,__RCUAddVer );

	if (CheckFlag == FALSE)	//2015-04-06
	{
		for ( i = 0; i < NODE_ODU_MAX; i++) g_SysSts->OduSts.InventoryFirstRecvFlag[i] = FALSE;
		
	}

	g_SysSts->BroadSts.TopNodeVersionRecvFlag = FALSE;

	//2015-07-13	fw_dbgf( D_ERR, VT_YELLOW "Uboot Verion V%s\n" VT_END,get_version_uboot() );


//semgrep



	Sts->MhsRoRcuDlState[0] = DL_STATE_IDLE;
	Sts->MhsRoDtuFwDlState[0] = DL_STATE_IDLE;
	Sts->MhsRoDtuFpga1DlState[0] = DL_STATE_IDLE;
//2015-10-16	Sts->MhsRoDtuFpga1DlState[0] = DL_STATE_IDLE;

	Sts->MhsRoRcuDlState[1] = 0;
	Sts->MhsRoDtuFwDlState[1] = 0;
	Sts->MhsRoDtuFpga1DlState[1] = 0;
//2015-10-16	Sts->MhsRoDtuFpga1DlState[1] = 0;

	Sts->MhsRoDtuFwDlState_M[0] = DL_STATE_IDLE;
	Sts->MhsRoDtuFpga1DlState_M[0] = DL_STATE_IDLE;

	Sts->MhsRoDtuFwDlState_M[1] = 0;
	Sts->MhsRoDtuFpga1DlState_M[1] = 0;



	g_SysSts->FwUpdateMode = 0xFF;
	g_SysSts->FwUpdateTimeInx[0] = 0x00;
	g_SysSts->FwUpdateTimeInx[1] = 0x00;


	g_SysSts->FwUpdateSts.FwUpdate = FW_UPDATE_CANCEL;

	//g_SysSts->DtuFwApplyFlag = FALSE;
	//g_SysSts->DtuFwApplyNackVal = NACK;


	g_SysSts->AmpSts.DL_SW_SisoAmpOffCnt_Lte08 = 0;
	g_SysSts->AmpSts.DL_SW_SisoAmpOffCnt_Lte18 = 0;
	g_SysSts->AmpSts.DL_SW_SisoAmpOffCnt_WLte21 = 0;
	g_SysSts->AmpSts.DL_SW_SisoAmpOffCnt_Lte26 = 0;

#ifdef NEVER	//2016-07-20 check?
	g_SysSts->TopolgyRecvFlag = FALSE;

#endif /* NEVER */

	g_SysSts->TopolgyRecvFlag = FALSE;

	//2016-08-09 pncr
	for ( i = 0; i < PAU_PATH_INX_MAX; i++)
	{
		g_SysSts->SpuriousAlm[i][SPURIOUS_AIR_INX] = NORMAL;			//Clear
		g_SysSts->SpuriousAlm[i][SPURIOUS_INT_INX] = NORMAL;			//Clear
	
		g_SysSts->SpuriousAlmCnt[i][SPURIOUS_AIR_INX] = 0;		//Clear
		g_SysSts->SpuriousAlmCnt[i][SPURIOUS_INT_INX] = 0;		//Clear

		g_SysSts->SpuriousNormalCnt[i][SPURIOUS_AIR_INX] = SPURIOUS_30MIN;		//Clear
		g_SysSts->SpuriousNormalCnt[i][SPURIOUS_INT_INX] = SPURIOUS_30MIN;		//Clear
		
	}

	g_SysSts->PsuSts.CurrAmptemp = -128;

	//////////////////////////////////////////////////////////////////////////////////////////////////////////
	//Inventory
	//////////////////////////////////////////////////////////////////////////////////////////////////////////
	for(i = 0; i < sizeof(ST_ModuleInform); i++)
	{
		*((INT8U *)g_ModuleInform + i) = ReadEEprom(ModuleInformBp + i);
	}
	
	g_ModuleInform->Kind = 0x02;	//Remote RCU
	g_ModuleInform->Type[0] = Sts->RepeaterType[0];
	g_ModuleInform->Type[1] = Sts->RepeaterType[1];

	//g_ModuleInform->SW_Verion = __SystemVer;
	g_ModuleInform->Supplier = Sts->Supplier;
	g_ModuleInform->Manufacture = INV_ISTORM;	

	//g_ModuleInform->Manufacture_Date[0] = __INVENTORY_YEAR;
	//g_ModuleInform->Manufacture_Date[1] = __INVENTORY_MONTH;
	//g_ModuleInform->Manufacture_Date[2] = __INVENTORY_DAY;

	// Inventory Default Unkown???? ????.
	g_OduInform[DTU_SISO].Kind = INV_REMOVE;		//??? ????.
	g_OduInform[DTU_MIMO].Kind = INV_REMOVE;		//??? ????.

	g_OduInform[DTU_SISO].SfpMain_Kind = INV_REMOVE;		//??? ????.
	g_OduInform[DTU_MIMO].SfpMain_Kind = INV_REMOVE;		//??? ????.

	g_OduInform[DTU_SISO].SfpExt0_Kind = INV_REMOVE;		//??? ????.
	g_OduInform[DTU_MIMO].SfpExt0_Kind = INV_REMOVE;		//??? ????.

	for( i = 0; i < PAU_MAX; i++) g_PauInform[i].Kind = INV_REMOVE;		//??? ????.
	g_PsuInform->Kind = INV_REMOVE;				//??? ????.

	//for( i = 0; i < 2; i++) g_PsuInform[i].Kind = 0x7F;		//??? ????.
	//////////////////////////////////////////////////////////////////////////////////////////////////////////

	//////////////////////////////////////////////////////////////////////////////////////////////////////////
	//SIM
	if (CheckFlag == TRUE)
	{
		g_SysSts->SimStep = SIM_INIT;
		g_SysSts->SimLedTimeLmt = Time100mSec*5L;
	//	g_SysSts->SimAttn = 0;
		for( i = 0; i < PAU_MAX; i++)
		{
			g_SysSts->SimResult[i] = SUCCESS;

			g_IRoSts->TestPatternOnOff[i] = DISABLE;
		}
		g_IRoSts->SimState = SIM_STAT_IDLE;
		g_SysSts->SimAutoInstall = _UNUSE;
	}

	if (CheckFlag == TRUE)	g_IRoSts->SimStart = FALSE;	//???? ???? 
	//////////////////////////////////////////////////////////////////////////////////////////////////////////


	g_SysSts->AlarmReportTestMode = FALSE;

	g_SysSts->DelaySts.DelaySetAutoCnt[PAU_WLTE21_S_INX]   = 0;
	g_SysSts->DelaySts.DelaySetAutoCnt[PAU_2G_LTE08_S_INX] = 0;
	g_SysSts->DelaySts.DelaySetAutoCnt[PAU_LTE18_S_INX]    = 0;
	g_SysSts->DelaySts.DelaySetAutoCnt[PAU_LTE26_S_INX]    = 0;

	g_SysSts->DelaySts.DelaySetAutoLmt = DELAY_SET_AUTO_CNT;


	g_SysSts->OduSts.TestPatternOnOffCnt = 0;

	g_SysSts->OduSts.TypeMissmatch[DTU_SISO].Data = 0x00;	//2017-04-24 TypeMissmatch		//Clear
	g_SysSts->OduSts.TypeMissmatch[DTU_MIMO].Data = 0x00;	//2017-04-24 TypeMissmatch		//Clear
 	g_SysSts->OduSts.TypeMissmatchAlarmCnt = 0x00;			//2017-04-24 TypeMissmatch		//Clear
 	g_SysSts->OduSts.TypeMissmatchNormalCnt = 0x00;			//2017-04-24 TypeMissmatch		//Clear

	g_SysSts->OduSts.TypeMissmatchTotalAlarmCnt = 0x00;		//2017-04-24 TypeMissmatch		//Clear
 	g_SysSts->OduSts.TypeMissmatchTotalNormalCnt = 0x00;	//2017-04-24 TypeMissmatch		//Clear

	g_SysSts->BroadSts.BroadcastRptType_iMHS = FALSE;		//2017-04-24 TypeMissmatch		//Clear
	for (i = 0; i < QSHS_QHUB_MAX; i++)	//2017-06-01 TypeMissmatch		//Clear
	{
		g_SysSts->BroadSts.BroadcastRptType_iSHS[i] = FALSE;		
	}

	g_SysSts->DtuReset[DTU_SISO] = FALSE;		//2017-04-28 Dtu Reset
	g_SysSts->DtuReset[DTU_MIMO] = FALSE;		//2017-04-28 Dtu Reset


	//2019-05-26 AMP,Mimo Standby mode
	for ( i = 0; i < PAU_MAX; i++)
	{
		g_SysSts->AmpSts.AmpStandbyModeEmergencyClearFirstChkFlag[i] = FALSE;
		g_SysSts->AmpSts.AmpStandbyModeEmergencyClearPwrChkCnt[i] = 0;
		g_SysSts->AmpSts.AmpStandbyModeEmergencyClearPwrAvgCnt[i] = 1;		//Clear, 1 xxxxxx


//2020-06-05 20pncr				g_SysSts->AmpSts.AsmSchModeAvgCnt[i] = 1;	//2020-04-16 20pncr	//Clear, 1 xxxxxx
	}

/* Init Agents */
}

/* -------------------------------------------------------------------------- */
/* Local Functions                                                            */
#define LOAD_BACK_INIT_VAL		0xA5

static void LoadBackupData(void)
{
/* ######################################## */
/* Load Data : ex)EEPROM                    */
/* ######################################## */
	 /* Load Data : ex)EEPROM */
	INT8U i = 0;
	INT8U j = 0;	//2017-03-15 Note 
	//INT32U Freq = 0;
	//INT16S _0_1dB_Limit = 0;
//	INT8U CheckFlag = FALSE;
	INT8U Manufacture = 0;
	INT8U Supplier = 0;
//2017-04-26 RemoteType	INT8U RptType = 0;
	
	INT8U ManufactureNextCheckFlag = FALSE;
	INT8U SupplierNextCheckFlag = FALSE;

	ST_IROStsStr *Sts = g_IRoSts;

//	char *BootStrapVer = NULL;
	INT8U BootStrapDlFlag = FALSE;
	INT8U HwWatchdogEnableCnt = FALSE;

//	INT8U HwResetCnt = 0;


	//semggrep
	

	g_IRoSts->AmpStandbyModeSts = DISABLE;	//2016-08-09 pncr

	//2014-05-20 g_SysSts->AliveSendFlag = TRUE;		Auto ID ???? 
	g_SysSts->IOCheckFlag = TRUE;
	g_SysSts->RcuResetCase = 0x77;



	//semggrep
	





	//semggrep
	



	for(i = 0; i < 3; i++)
	{
		g_SysSts->SysSubID.Data[i] = ReadEEprom(Bp_SysSubID + i);
	}

	if ((g_SysSts->SysSubID.Data[0] != 0xFF) && (g_SysSts->SysSubID.Data[1] != 0xFF) && (g_SysSts->SysSubID.Data[2] != 0xFF))
	{
		g_SysSts->SysSubID.Data[2] &= 0x47;
		BitSet(g_SysSts->SysSubID.Data[2], 6);		//0x40;
	}

	for(i = 0; i < 3; i++)
	{
		Sts->IDSet[i] = g_SysSts->SysSubID.Data[i];
		g_SysSts->SysSubIDOduSend.Data[i] = g_SysSts->SysSubID.Data[i];
	}
	

	fw_dbgf( D_ERR, VT_YELLOW "SysSubID [0x%x][0x%x][0x%x]\n" VT_END, g_SysSts->SysSubID.Data[0], g_SysSts->SysSubID.Data[1], g_SysSts->SysSubID.Data[2]);	


//	Sts->SystemVer = __SystemVer;
//	Sts->RCUAddVer = __RCUAddVer;


	//semggrep
	






	//////////////////////////////////////////////////////////////////////////////////////////////////////////
	//RESET
	//////////////////////////////////////////////////////////////////////////////////////////////////////////


	//semgrep

	g_SysSts->AlmSts.ResetCause = ReadEEprom(ResetCaseBp);

//	fw_dbgf(D_INFO, VT_MAGENTA "[RESET CAUSE] %#02x\n" VT_END, g_SysSts->AlmSts.ResetCause);
	
	if(	(g_SysSts->AlmSts.ResetCause == UserReset) || (g_SysSts->AlmSts.ResetCause == FWDownReset) || 
		(g_SysSts->AlmSts.ResetCause == AutoReset) || (g_SysSts->AlmSts.ResetCause == PowerCtrlReset)  || (g_SysSts->AlmSts.ResetCause == EtcReset))
	{
		WriteEEprom(ResetCaseBp, PowerReset);
	}
	else if(g_SysSts->AlmSts.ResetCause == PowerReset){}
	else	// init status!!
	{
		WriteEEprom(ResetCaseBp, PowerReset);
		g_SysSts->AlmSts.ResetCause = PowerReset;
	}
	


	//semggrep
	




	if ((g_SysSts->AlmSts.ResetCause == PowerReset) || (g_SysSts->AlmSts.ResetCause == PowerCtrlReset))
	{
		g_SysSts->AlmSts.PwrErrorFlag = TRUE;
		g_SysSts->AlmSts.PwrErrorCnt = 0;
	}

	
 
	//QMROSts->GreenModeOnOff = rambackup[1];

	//////////////////////////////////////////////////////////////////////////////////////////////////////////
	//Remote Type
	//////////////////////////////////////////////////////////////////////////////////////////////////////////
//2017-04-26 RemoteType	RptType	= ReadEEprom(Bp_RemoteType);
	


	//semggrep
	


	
	Sts->RemoteType	= ReadEEprom(Bp_RemoteType);

	if (Sts->RemoteType == __MiBOS_IRO_MIMO)
	{
		Sts->RepeaterType[0] = HIBYTE(__TYPE_MiBOS_IRO_MIMO);
		Sts->RepeaterType[1] = LOBYTE(__TYPE_MiBOS_IRO_MIMO);
	}
	else if (Sts->RemoteType == __MiBOS_IRO_MIMO_FILTER)		//2017-02-20
	{
		Sts->RepeaterType[0] = HIBYTE(__TYPE_MiBOS_IRO_MIMO_FILTER);
		Sts->RepeaterType[1] = LOBYTE(__TYPE_MiBOS_IRO_MIMO_FILTER);
	}


	//semggrep
	


	else
	{
		WriteEEprom(Bp_RemoteType, __MiBOS_IRO_SISO);		//2017-07-03 
		Sts->RemoteType = __MiBOS_IRO_SISO;					//2017-07-03 
		Sts->RepeaterType[0] = HIBYTE(__TYPE_MiBOS_IRO_SISO);
		Sts->RepeaterType[1] = LOBYTE(__TYPE_MiBOS_IRO_SISO);
	}
	//////////////////////////////////////////////////////////////////////////////////////////////////////////


	//////////////////////////////////////////////////////////////////////////////////////////////////////////
	//First Init
	//////////////////////////////////////////////////////////////////////////////////////////////////////////
	//2015-05-27
	if (ReadEEprom(Bp_DLInit) != LOAD_BACK_INIT_VAL)
	{
		if (ReadEEprom(Bp_DLInit) != LOAD_BACK_INIT_VAL)
		{
			WriteEEprom(Bp_BipAlarmCnt, 1);				//1?
			WriteEEprom(Bp_BipSumTime,  0);
			WriteEEprom(Bp_BipSumTimeEnd,  10);			//10Sec
			WriteEEprom(Bp_EBER,  0x02);				//0x02 : 10-8   (50)

			WriteEEprom(Bp_FwdOutUpperLmt_2G_Lte08_S + 0, 45);
			WriteEEprom(Bp_FwdOutUpperLmt_2G_Lte08_S + 1, 0);

			WriteEEprom(Bp_FwdOutUpperLmt_Lte08_M + 0, 45);
			WriteEEprom(Bp_FwdOutUpperLmt_Lte08_M + 1, 0);

			WriteEEprom(Bp_FwdOutUpperLmt_Lte18_S + 0, 48);
			WriteEEprom(Bp_FwdOutUpperLmt_Lte18_S + 1, 0);

			WriteEEprom(Bp_FwdOutUpperLmt_Lte18_M + 0, 48);
			WriteEEprom(Bp_FwdOutUpperLmt_Lte18_M + 1, 0);

			WriteEEprom(Bp_FwdOutUpperLmt_WLte21_S + 0, 48);
			WriteEEprom(Bp_FwdOutUpperLmt_WLte21_S + 1, 0);
			
			WriteEEprom(Bp_FwdOutUpperLmt_WLte21_M + 0, 48);
			WriteEEprom(Bp_FwdOutUpperLmt_WLte21_M + 1, 0);

			WriteEEprom(Bp_FwdOutUpperLmt_Lte26_20M_10M_S + 0, 49);	
			WriteEEprom(Bp_FwdOutUpperLmt_Lte26_20M_10M_S + 1, 0);	

			WriteEEprom(Bp_FwdOutUpperLmt_Lte26_20M_10M_M + 0, 49);	
			WriteEEprom(Bp_FwdOutUpperLmt_Lte26_20M_10M_M + 1, 0);	


			WriteEEprom(Bp_FwdOutLowerLmt_2G_Lte08_S + 0, 20);
			WriteEEprom(Bp_FwdOutLowerLmt_2G_Lte08_S + 1, 0);

			WriteEEprom(Bp_FwdOutLowerLmt_Lte08_M + 0, 20);
			WriteEEprom(Bp_FwdOutLowerLmt_Lte08_M + 1, 0);

			WriteEEprom(Bp_FwdOutLowerLmt_Lte18_S + 0, 20);
			WriteEEprom(Bp_FwdOutLowerLmt_Lte18_S + 1, 0);

			WriteEEprom(Bp_FwdOutLowerLmt_Lte18_M + 0, 20);
			WriteEEprom(Bp_FwdOutLowerLmt_Lte18_M + 1, 0);

			WriteEEprom(Bp_FwdOutLowerLmt_WLte21_S + 0, 20);
			WriteEEprom(Bp_FwdOutLowerLmt_WLte21_S + 1, 0);
			
			WriteEEprom(Bp_FwdOutLowerLmt_WLte21_M + 0, 20);
			WriteEEprom(Bp_FwdOutLowerLmt_WLte21_M + 1, 0);

			WriteEEprom(Bp_FwdOutLowerLmt_Lte26_20M_10M_S + 0, 20);	
			WriteEEprom(Bp_FwdOutLowerLmt_Lte26_20M_10M_S + 1, 0);	

			WriteEEprom(Bp_FwdOutLowerLmt_Lte26_20M_10M_M + 0, 20);	
			WriteEEprom(Bp_FwdOutLowerLmt_Lte26_20M_10M_M + 1, 0);	

			WriteEEprom(Bp_DLInit, LOAD_BACK_INIT_VAL);
		}
	}		

	if (ReadEEprom(InitChekBp) != LOAD_BACK_INIT_VAL)
	{
		if (ReadEEprom(InitChekBp) != LOAD_BACK_INIT_VAL)
		{
			WriteEEprom(Bp_AlarmMask, ENABLE);		//Unmask

			WriteEEprom(InitChekBp, LOAD_BACK_INIT_VAL);
		}
	}		

	//////////////////////////////////////////////////////////////////////////////////////////////////////////

	//////////////////////////////////////////////////////////////////////////////////////////////////////////
	//Manufacture, Supplier 
	//////////////////////////////////////////////////////////////////////////////////////////////////////////
	//1st 
	Manufacture = ReadEEprom(Bp_Manufacture); 
	switch(Manufacture)
	{
		case Solid:
		//case Cs:
		//case Gsi:
		case Telesys:
			Sts->Manufacture = Manufacture;
		break;
		
		default:
			ManufactureNextCheckFlag = TRUE;
		break;
	}
	//2nd Manufacture
	if (ManufactureNextCheckFlag == TRUE)
	{
		ManufactureNextCheckFlag = FALSE;
		Manufacture = ReadEEprom(Bp_Manufacture2); 
		switch(Manufacture)
		{
			case Solid:
			//case Cs:
			//case Gsi:
			case Telesys:
				Sts->Manufacture = Manufacture;
			break;
			
			default:
				ManufactureNextCheckFlag = TRUE;
			break;
		}
	}
	//3th Manufacture
	if (ManufactureNextCheckFlag == TRUE)
	{
		Manufacture = ReadEEprom(Bp_Manufacture3); 
		switch(Manufacture)
		{
			case Solid:
			//case Cs:
			//case Gsi:
			case Telesys:
				Sts->Manufacture = Manufacture;
			break;
			
			default:
				Sts->Manufacture = Telesys;
			break;
		}
	}

	//1st Supplier
	Supplier = ReadEEprom(Bp_Supplier); 
	switch(Supplier)
	{
		case Solid:
		//case Cs:
		//case Gsi:
		case Telesys:
			Sts->Supplier = Supplier;
		break;
		
		default:
			SupplierNextCheckFlag = TRUE;
		break;
	}
	//2nd Supplier
	if (SupplierNextCheckFlag == TRUE)
	{
		SupplierNextCheckFlag = FALSE;
		Supplier = ReadEEprom(Bp_Supplier2); 
		switch(Supplier)
		{
			case Solid:
			//case Cs:
			//case Gsi:
			case Telesys:
				Sts->Supplier = Supplier;
			break;
			
			default:
				SupplierNextCheckFlag = TRUE;
			break;
		}
	}
	//3th Supplier
	if (SupplierNextCheckFlag == TRUE)
	{
		Supplier = ReadEEprom(Bp_Supplier3); 
		switch(Supplier)
		{
			case Solid:
			//case Cs:
			//case Gsi:
			case Telesys:
				Sts->Supplier = Supplier;
			break;
			
			default:
				Sts->Supplier = Telesys;
			break;
		}
	}
	//////////////////////////////////////////////////////////////////////////////////////////////////////////


	Sts->TempUpperLmt		= ReadEEprom(Bp_TempUpperLmt);

	if (ReadEEprom(Bp_BattInsert) == 0xFF) WriteEEprom(Bp_BattInsert, _UNUSE);
	Sts->BattInsert			= ReadEEprom(Bp_BattInsert);

	if (ReadEEprom(Bp_OpComUse) == 0xFF) WriteEEprom(Bp_OpComUse, _UNUSE);
	Sts->OpComUse			= ReadEEprom(Bp_OpComUse);

	Sts->CdmaUse			= ReadEEprom(Bp_CdmaUse);
	if (Sts->CdmaUse != _USE)
	{
		Sts->CdmaUse = _UNUSE;
		WriteEEprom(Bp_CdmaUse, _UNUSE);
	}	
	
	Sts->WcdmaUse			= ReadEEprom(Bp_WcdmaUse);
	//fw_dbgf( D_ERR, VT_RED "WcdmaUse=[%d] \n" VT_END, Sts->WcdmaUse);
	
	if (Sts->WcdmaUse != _USE)
	{
		Sts->WcdmaUse = _UNUSE;
		WriteEEprom(Bp_WcdmaUse, _UNUSE);
	}	

	if (ReadEEprom(Bp_OsmInsert) == 0xFF) WriteEEprom(Bp_OsmInsert, _UNUSE);
	Sts->OsmInsert			= ReadEEprom(Bp_OsmInsert);

	Sts->Lte08SisoUse			= ReadEEprom(Bp_Lte08SisoUse);
	if (Sts->Lte08SisoUse != _USE)
	{
		Sts->Lte08SisoUse = _UNUSE;
		WriteEEprom(Bp_Lte08SisoUse, _UNUSE);
	}	
	
	Sts->Lte08MimoUse			= ReadEEprom(Bp_Lte08MimoUse);
	if (Sts->Lte08MimoUse != _USE)
	{
		Sts->Lte08MimoUse = _UNUSE;
		WriteEEprom(Bp_Lte08MimoUse, _UNUSE);
	}	


	if (ReadEEprom(Bp_SectorModeInit) != 0x5A)
	{
		WriteEEprom(Bp_SectorModeUse, 0x00);		//unUse
		
		WriteEEprom(Bp_SectorModeInit, 0x5A);
	}	

#ifdef NEVER	//2016-10-25
	Sts->CurrSectorModeUse.Data	= _UNUSE;	//2016-10-24	ReadEEprom(Bp_SectorModeUse);
	Sts->SectorModeUse.Data = Sts->CurrSectorModeUse.Data;
	g_SysSts->SecSts.SectorMode_3G   = Sts->CurrSectorModeUse._3G;
	g_OduCtrl[DTU_SISO].SectorModeUse._3G  = g_SysSts->SecSts.SectorMode_3G;
	g_OduCtrl[DTU_MIMO].SectorModeUse._3G  = g_SysSts->SecSts.SectorMode_3G;
#endif /* NEVER */

	Sts->PD0PwrLowerLmt				= ReadEEprom(Bp_PD0PwrLowerLmt);		
	Sts->ExtPD0PwrLowerLmt			= ReadEEprom(Bp_ExtPD0PwrLowerLmt);		

#if 1	//2020-09-24
	Sts->DrvRvsAmpOnOff_2G_Lte08_S  = AmpEepRomRead(Bp_DrvRvsAmpOnOff_2G_Lte08_S); 
	Sts->DrvRvsAmpOnOff_Lte08_M 	= AmpEepRomRead(Bp_DrvRvsAmpOnOff_Lte08_M); 		
#else	//2020-09-24
	if (ReadEEprom(Bp_DrvRvsAmpOnOff_2G_Lte08_S) == 0xFF) 	WriteEEprom(Bp_DrvRvsAmpOnOff_2G_Lte08_S, DISABLE);
	Sts->DrvRvsAmpOnOff_2G_Lte08_S  = ReadEEprom(Bp_DrvRvsAmpOnOff_2G_Lte08_S); 
	
	if (ReadEEprom(Bp_DrvRvsAmpOnOff_Lte08_M) == 0xFF) 	WriteEEprom(Bp_DrvRvsAmpOnOff_Lte08_M, DISABLE);
	Sts->DrvRvsAmpOnOff_Lte08_M 	= ReadEEprom(Bp_DrvRvsAmpOnOff_Lte08_M); 		
#endif /* NEVER */

	for(i = 0; i < 2; i++)
	{
		Sts->FwdOutUpperLmt_Lte18_S[i]		= ReadEEprom(Bp_FwdOutUpperLmt_Lte18_S + i);
		Sts->FwdOutLowerLmt_Lte18_S[i]		= ReadEEprom(Bp_FwdOutLowerLmt_Lte18_S + i);
		Sts->FwdOutUpperLmt_2G_Lte08_S[i]	= ReadEEprom(Bp_FwdOutUpperLmt_2G_Lte08_S + i);
	}
	FwdOutLmtMask((INT8U *)&Sts->FwdOutUpperLmt_Lte18_S[0]);
	FwdOutLmtMask((INT8U *)&Sts->FwdOutLowerLmt_Lte18_S[0]);
	FwdOutLmtMask((INT8U *)&Sts->FwdOutUpperLmt_2G_Lte08_S[0]);

	if (ReadEEprom(Bp_RvsGain_3G_S) == 0xFF) 		WriteEEprom(Bp_RvsGain_3G_S, 0x00);
	Sts->RvsGain_3G_S 		= ReadEEprom(Bp_RvsGain_3G_S);

	if (ReadEEprom(Bp_RvsGain_2G_S) == 0xFF) 		WriteEEprom(Bp_RvsGain_2G_S, 0x00);
	Sts->RvsGain_2G_S 		= ReadEEprom(Bp_RvsGain_2G_S);
	
	if (ReadEEprom(Bp_RvsGain_Lte08_S) == 0xFF) 	WriteEEprom(Bp_RvsGain_Lte08_S, 0x00);
	Sts->RvsGain_Lte08_S 		= ReadEEprom(Bp_RvsGain_Lte08_S);
	
	if (ReadEEprom(Bp_RvsGain_Lte18_S) == 0xFF) 	WriteEEprom(Bp_RvsGain_Lte18_S, 0x00);
	Sts->RvsGain_Lte18_S 		= ReadEEprom(Bp_RvsGain_Lte18_S);

	if (ReadEEprom(Bp_FwdAmpOnOff_Lte18_S) == 0xFF) 	WriteEEprom(Bp_FwdAmpOnOff_Lte18_S, DISABLE);
	Sts->FwdAmpOnOff_Lte18_S 				= ReadEEprom(Bp_FwdAmpOnOff_Lte18_S);
	
	if (ReadEEprom(Bp_FwdAmpOnOff_2G_Lte08_S) == 0xFF) 	WriteEEprom(Bp_FwdAmpOnOff_2G_Lte08_S, DISABLE);
	Sts->FwdAmpOnOff_2G_Lte08_S 			= ReadEEprom(Bp_FwdAmpOnOff_2G_Lte08_S);

	if (ReadEEprom(Bp_AutoSDOnOff) == 0xFF) 	WriteEEprom(Bp_AutoSDOnOff, DISABLE);
	Sts->AutoSDOnOff						= ReadEEprom(Bp_AutoSDOnOff);

	if (ReadEEprom(Bp_GreenModeUse) == 0xFF) 	WriteEEprom(Bp_GreenModeUse, DISABLE);
	Sts->GreenModeUse						= ReadEEprom(Bp_GreenModeUse);
	for(i = 0; i < 2; i++)
	{
		Sts->GreenModeStartTime[i]	= ReadEEprom(Bp_GreenModeStartTime + i);
		Sts->GreenModeStopTime[i]	= ReadEEprom(Bp_GreenModeStopTime + i);
	}
	
	if (ReadEEprom(Bp_DigitalSleepModeOnOff) == 0xFF) WriteEEprom(Bp_DigitalSleepModeOnOff, DISABLE);
	Sts->DigitalSleepModeOnOff		= ReadEEprom(Bp_DigitalSleepModeOnOff);		
	
#ifdef NEVER
	for ( i = 0; i < 2; i++)
	{
		*((INT8U *)&(Sts->SectorSchRoLte21) + i)  = ReadEEprom(Bp_SectorSchRoLte21+i);
		*((INT8U *)&(Sts->SectorSchRoLte4th) + i)  = ReadEEprom(Bp_SectorSchRoLte4th+i);
	}	
#endif /* NEVER */

	if (ReadEEprom(InitBp_MimoStandbyModeOnOff) != LOAD_BACK_INIT_VAL)		
	{
		WriteEEprom(Bp_MimoStandbyModeOnOff, DISABLE);

		WriteEEprom(Bp_GreenModeStartTime, 23);
		WriteEEprom(Bp_GreenModeStartTimeEnd, 0);
		
		WriteEEprom(Bp_GreenModeStopTime, 7);
		WriteEEprom(Bp_GreenModeStopTimeEnd, 0);

		
		Sts->GreenModeStartTime[0] = 23;
		Sts->GreenModeStartTime[1] = 0;
		Sts->GreenModeStopTime[0] = 7;
		Sts->GreenModeStopTime[1] = 0;
		
		WriteEEprom(InitBp_MimoStandbyModeOnOff,LOAD_BACK_INIT_VAL);
	}

	if (ReadEEprom(Bp_MimoStandbyModeOnOff) == 0xFF) 	WriteEEprom(Bp_MimoStandbyModeOnOff, DISABLE);
	Sts->MimoStandbyModeOnOff			= ReadEEprom(Bp_MimoStandbyModeOnOff);

	if (ReadEEprom(Bp_AutoReportTimeInit) != 0x5A)
	{
		WriteEEprom(Bp_AutoReportTime, 0x00);
		WriteEEprom(Bp_AutoReportTimeEnd, 0x00);

		
		WriteEEprom(Bp_Lte08FwdPathSel, 	NORMAL);
		WriteEEprom(Bp_Lte18FwdPathSel, 	NORMAL);
		WriteEEprom(Bp_Lte21FwdPathSel, 	NORMAL);
		WriteEEprom(Bp_Lte26FwdPathSel, 	NORMAL);
//2016-08-03 ???? 			WriteEEprom(Bp_WcdmaRvsPathSel, 	NORMAL);
		
		WriteEEprom(Bp_AutoReportTimeInit, 0x5A);
		
	}	

	g_SysSts->AmpSts.DL_SW_UserCtrlVal_Lte08 = ReadEEprom(Bp_Lte08FwdPathSel);
	g_SysSts->AmpSts.DL_SW_UserCtrlVal_Lte18 = ReadEEprom(Bp_Lte18FwdPathSel);
	Sts->Lte08FwdPathSel = g_SysSts->AmpSts.DL_SW_UserCtrlVal_Lte08;
	Sts->Lte18FwdPathSel = g_SysSts->AmpSts.DL_SW_UserCtrlVal_Lte18;

	if (ReadEEprom(Bp_AmpStandbyModeInit) != LOAD_BACK_INIT_VAL)
	{
		WriteEEprom(Bp_AmpStandbyModeOnOff, DISABLE);

		WriteEEprom(Bp_AmpStandbyModeStartTime, 23);
		WriteEEprom(Bp_AmpStandbyModeStartTimeEnd, 0);
		
		WriteEEprom(Bp_AmpStandbyModeEndTime, 7);
		WriteEEprom(Bp_AmpStandbyModeEndTimeEnd, 0);

		WriteEEprom(Bp_AmpStandbyModePath, 0xFF);
		WriteEEprom(Bp_AmpStandbyModePathEnd, 0xFF);

		
		WriteEEprom(Bp_AmpStandbyModeInit, LOAD_BACK_INIT_VAL);
	}
		
	if (ReadEEprom(Bp_AmpStandbyModeOnOff) == 0xFF) 	WriteEEprom(Bp_AmpStandbyModeOnOff, DISABLE);
	Sts->AmpStandbyModeOnOff 			= ReadEEprom(Bp_AmpStandbyModeOnOff);

	for(i = 0; i < 2; i++)
	{
		Sts->AmpStandbyModeStartTime[i] = ReadEEprom(Bp_AmpStandbyModeStartTime + i); 
		Sts->AmpStandbyModeEndTime[i]   = ReadEEprom(Bp_AmpStandbyModeEndTime + i); 
		Sts->AmpStandbyModePath.Data[i] = ReadEEprom(Bp_AmpStandbyModePath + i); 
	}		

	g_SysSts->AmpSts.DL_SW_UserCtrlVal_WLte21 = ReadEEprom(Bp_Lte21FwdPathSel);
	g_SysSts->AmpSts.DL_SW_UserCtrlVal_Lte26 = ReadEEprom(Bp_Lte26FwdPathSel);
	Sts->Lte21FwdPathSel = g_SysSts->AmpSts.DL_SW_UserCtrlVal_WLte21;
	Sts->Lte26FwdPathSel = g_SysSts->AmpSts.DL_SW_UserCtrlVal_Lte26;
	
//2016-08-04g_SysSts->AmpSts.UL_SW_UserCtrlVal_WLte21 = ReadEEprom(Bp_WcdmaRvsPathSel);

	Sts->CWOnOff_3G_S = DISABLE;	//Default OFF

	for ( i = 0 ; i < 2; i++)
	{
		Sts->AutoReportTime[i] = ReadEEprom(Bp_AutoReportTime + i);
	}

	Sts->CWOnOff_2G_S = DISABLE;	//Default OFF
	Sts->CWOnOff_2G_M = DISABLE;	//Default OFF

	for(i = 0; i < 2; i++)
	{
		Sts->DelaySet_Lte08[i] 			= ReadEEprom(Bp_DelaySet_Lte08 + i);
		Sts->DelayMeasuredValue_Lte08[i] 	= ReadEEprom(Bp_DelayMeasuredValue_Lte08 + i);
	}		
	//for(i = 0; i < 3; i++)	Sts->IDSet[i] = ReadEEprom(Bp_IDSet);

	Sts->BandSelect_Lte08			= ReadEEprom(Bp_BandSelect_Lte08);
	Sts->CurrBandSelect_Lte08 		= Sts->BandSelect_Lte08;
	g_UpNodeSts->BandSelect_Lte08 	= Sts->BandSelect_Lte08;


	if (ReadEEprom(AmhsAroQroInstallInitBp) != 0x99)
	{
		for ( i = 0; i < 40; i++)
		{
//			WriteEEprom(InstallInformationBp + i, 0x00);
//			WriteEEprom(AddOnInstallInformationBp + i, 0xFF);

//			WriteEEprom(AmhsQroInstallInformationBp + i, 0x00);
//			WriteEEprom(AmhsAroInstallInformationBp + i, 0x00);

			WriteEEprom(iRoInstallInformationBp + i, 0x00);
			
		}
		
		WriteEEprom(AmhsAroQroInstallInitBp, 0x99);
	}


#ifdef NEVER
	for ( i = 0; i < 40; i++)
	{
		*((INT8U *)&(Sts->InstallInformation) + i) 		= ReadEEprom(InstallInformationBp + i);
//		*((INT8U *)&(Sts->AddOnInstallInformation) + i) = ReadEEprom(AddOnInstallInformationBp + i);

//		*((INT8U *)&(Sts->AmhsQroInstallInformation) + i) = ReadEEprom(AmhsQroInstallInformationBp + i);
//		*((INT8U *)&(Sts->AmhsAroInstallInformation) + i) = ReadEEprom(AmhsAroInstallInformationBp + i);
	}
	memcpy((INT8U *)&Sts->CurrInstallInformation, 		(INT8U *)&Sts->InstallInformation, 40);
//	memcpy((INT8U *)&Sts->CurrAddOnInstallInformation, 	(INT8U *)&Sts->AddOnInstallInformation, 40);

//	memcpy((INT8U *)&Sts->CurrAmhsQroInstallInformation, 	(INT8U *)&Sts->AmhsQroInstallInformation, 40);
//	memcpy((INT8U *)&Sts->CurrAmhsAroInstallInformation, 	(INT8U *)&Sts->AmhsAroInstallInformation, 40);
#endif /* NEVER */



	if (ReadEEprom(Bp_BipInitSetFlag) != LOAD_BACK_INIT_VAL)
	{
		if (ReadEEprom(Bp_BipInitSetFlag) != LOAD_BACK_INIT_VAL)
		{
			if (ReadEEprom(Bp_BipInitSetFlag) != LOAD_BACK_INIT_VAL)
			{
			
				WriteEEprom(Bp_BipAlarmCnt, 10);		//10?
				WriteEEprom(Bp_BipSumTime,  0);
				WriteEEprom(Bp_BipSumTimeEnd,  10);		//10Sec
				WriteEEprom(Bp_EBER,  5);				//50000
				
				WriteEEprom(Bp_BipInitSetFlag, LOAD_BACK_INIT_VAL);
			}
		}
	}
	Sts->BipAlarmCnt   = ReadEEprom(Bp_BipAlarmCnt);
	Sts->BipSumTime[0] = ReadEEprom(Bp_BipSumTime);
	Sts->BipSumTime[1] = ReadEEprom(Bp_BipSumTimeEnd);
	Sts->EBER 		   = ReadEEprom(Bp_EBER);
	
	for( i = 0; i < 6; i++)
	{
		*((INT8U *)&(Sts->Systemdatetime.Year) + i) = 0x00;
	}
	
	for(i = 0; i < 2; i++)
	{
		Sts->FwdOutUpperLmt_Lte08_M[i]		= ReadEEprom(Bp_FwdOutUpperLmt_Lte08_M + i);
		Sts->FwdOutLowerLmt_Lte08_M[i]		= ReadEEprom(Bp_FwdOutLowerLmt_Lte08_M + i);
		
		Sts->FwdOutLowerLmt_2G_Lte08_S[i]	= ReadEEprom(Bp_FwdOutLowerLmt_2G_Lte08_S + i);

		Sts->FwdOutUpperLmt_Lte18_M[i]		= ReadEEprom(Bp_FwdOutUpperLmt_Lte18_M + i);
		Sts->FwdOutLowerLmt_Lte18_M[i]		= ReadEEprom(Bp_FwdOutLowerLmt_Lte18_M + i);
	}
	FwdOutLmtMask((INT8U *)&Sts->FwdOutUpperLmt_Lte08_M[0]);
	FwdOutLmtMask((INT8U *)&Sts->FwdOutLowerLmt_Lte08_M[0]);
	
	FwdOutLmtMask((INT8U *)&Sts->FwdOutLowerLmt_2G_Lte08_S[0]);
	
	FwdOutLmtMask((INT8U *)&Sts->FwdOutUpperLmt_Lte18_M[0]);
	FwdOutLmtMask((INT8U *)&Sts->FwdOutLowerLmt_Lte18_M[0]);

	if (ReadEEprom(Bp_RvsGain_Lte08_M) == 0xFF) 	WriteEEprom(Bp_RvsGain_Lte08_M, 0x00);
	Sts->RvsGain_Lte08_M 		= ReadEEprom(Bp_RvsGain_Lte08_M);

	if (ReadEEprom(Bp_RvsGain_Lte18_M) == 0xFF) 	WriteEEprom(Bp_RvsGain_Lte18_M, 0x00);
	Sts->RvsGain_Lte18_M 		= ReadEEprom(Bp_RvsGain_Lte18_M);



	Sts->CWOnOff_Lte08_S = DISABLE;	//Default OFF
	Sts->CWOnOff_Lte08_M = DISABLE;	//Default OFF

	for( i = 0; i < 4; i++)
	{
		Sts->CWFreq_3G_S[i] 	= ReadEEprom(Bp_CWFreq_3G_S + i);
		Sts->CWFreq_2G_S[i]  	= ReadEEprom(Bp_CWFreq_2G_S + i);
		Sts->CWFreq_Lte08_S[i] 	= ReadEEprom(Bp_CWFreq_Lte08_S + i);
		Sts->CWFreq_2G_M[i]  	= ReadEEprom(Bp_CWFreq_2G_M + i);
		Sts->CWFreq_Lte08_M[i] 	= ReadEEprom(Bp_CWFreq_Lte08_M + i);
	}	

	Sts->BandSelect_Lte18			= ReadEEprom(Bp_BandSelect_Lte18);
	Sts->BandSelect_Lte21			= ReadEEprom(Bp_BandSelect_Lte21);
	Sts->BandSelect_Lte26			= ReadEEprom(Bp_BandSelect_Lte26);

	Sts->CurrBandSelect_Lte18 		= Sts->BandSelect_Lte18;
	Sts->CurrBandSelect_Lte21 		= Sts->BandSelect_Lte21;
	Sts->CurrBandSelect_Lte26 		= Sts->BandSelect_Lte26;

	g_UpNodeSts->BandSelect_Lte18 	= Sts->BandSelect_Lte18;
	g_UpNodeSts->BandSelect_Lte21 	= Sts->BandSelect_Lte21;
	g_UpNodeSts->BandSelect_Lte26 	= Sts->BandSelect_Lte26;


	Sts->Lte18SisoUse = ReadEEprom(Bp_Lte18SisoUse);
	if (Sts->Lte18SisoUse != _USE)
	{
		Sts->Lte18SisoUse = _UNUSE;
		WriteEEprom(Bp_Lte18SisoUse, _UNUSE);
	}
	
	Sts->Lte18MimoUse = ReadEEprom(Bp_Lte18MimoUse);
	if (Sts->Lte18MimoUse != _USE)
	{
		Sts->Lte18MimoUse = _UNUSE;
		WriteEEprom(Bp_Lte18MimoUse, _UNUSE);
	}

	Sts->Lte21SisoUse = ReadEEprom(Bp_Lte21SisoUse);
	if (Sts->Lte21SisoUse != _USE)
	{
		Sts->Lte21SisoUse = _UNUSE;
		WriteEEprom(Bp_Lte21SisoUse, _UNUSE);
	}
	
	Sts->Lte21MimoUse = ReadEEprom(Bp_Lte21MimoUse);
	if (Sts->Lte21MimoUse != _USE)
	{
		Sts->Lte21MimoUse = _UNUSE;
		WriteEEprom(Bp_Lte21MimoUse, _UNUSE);
	}
	
	Sts->Lte26SisoUse = ReadEEprom(Bp_Lte26SisoUse);
	if (Sts->Lte26SisoUse != _USE)
	{
		Sts->Lte26SisoUse = _UNUSE;
		WriteEEprom(Bp_Lte26SisoUse, _UNUSE);
	}

	Sts->Lte26MimoUse = ReadEEprom(Bp_Lte26MimoUse);
	if (Sts->Lte26MimoUse != _USE)
	{
		Sts->Lte26MimoUse = _UNUSE;
		WriteEEprom(Bp_Lte26MimoUse, _UNUSE);
	}

	//Auto Reset  Suppression	//2014-08-19
	if (ReadEEprom(Bp_AutoResetInit) != (LOAD_BACK_INIT_VAL+2))
	{
		WriteEEprom(Bp_AlarmTotalTimeCnt, 0x00);
		WriteEEprom(Bp_AlarmTotalTimeCntEnd, 0x00);
		WriteEEprom(Bp_AlarmModeCnt, 0x00);

		WriteEEprom(Bp_OSMCtrl, ChangeOverNowRecovery);	//2014-09-19 cs??u ????	0);	
		WriteEEprom(Bp_OSMCtrlEnd, ChangeOver5MIN);

		WriteEEprom(Bp_AutoResetUse,  Alarm_Enable);		//Link
		WriteEEprom(Bp_AutoResetUse2, Alarm_Enable);		//Dig
		WriteEEprom(Bp_AutoResetUse3, Alarm_Enable);		//PD
	
		WriteEEprom(Bp_RvsSpuriousPayLoadOnOff, Alarm_Enable);
		
		WriteEEprom(Bp_AutoResetInit, (LOAD_BACK_INIT_VAL+2));
	}	

	Sts->OSMCtrl.CtrlOption 	= ChangeOverNowRecovery;		//2014-09-19 cs??u ????//2014-09-16 ??u ??? ???? ReadEEprom(Bp_OSMCtrl);
	Sts->OSMCtrl.ChangeOverTime = ReadEEprom(Bp_OSMCtrlEnd);

	if (ReadEEprom(Bp_ExtFAN_Auto) == 0xFF) WriteEEprom(Bp_ExtFAN_Auto, _Auto);
	Sts->ExtFAN_Auto				= ReadEEprom(Bp_ExtFAN_Auto);
	Sts->ExtFANOnOff				= ReadEEprom(Bp_ExtFANOnOff);
//2016-11-15	Sts->ExtFANOnAction				= ReadEEprom(Bp_ExtFANOnAction);
//2016-11-15	Sts->ExtFANOffAction			= ReadEEprom(Bp_ExtFANOffAction);

#ifdef NEVER
	if (ReadEEprom(Bp_FAN2_Auto) == 0xFF) WriteEEprom(Bp_FAN2_Auto, _Auto);
	Sts->FAN2_Auto					= ReadEEprom(Bp_FAN2_Auto);
	Sts->FAN2OnOff					= ReadEEprom(Bp_FAN2OnOff);
	Sts->FAN2OnAction				= ReadEEprom(Bp_FAN2OnAction);
	Sts->FAN2OffAction				= ReadEEprom(Bp_FAN2OffAction);
#endif /* NEVER */

	if (ReadEEprom(Bp_FwdAmpOnOff_Lte08_M) == 0xFF) 	WriteEEprom(Bp_FwdAmpOnOff_Lte08_M, DISABLE);
	Sts->FwdAmpOnOff_Lte08_M 				= ReadEEprom(Bp_FwdAmpOnOff_Lte08_M);

	if (ReadEEprom(Bp_FwdAmpOnOff_Lte18_M) == 0xFF) 	WriteEEprom(Bp_FwdAmpOnOff_Lte18_M, DISABLE);
	Sts->FwdAmpOnOff_Lte18_M 				= ReadEEprom(Bp_FwdAmpOnOff_Lte18_M);

	if (ReadEEprom(Bp_FwdAmpOnOff_WLte21_S) == 0xFF) 	WriteEEprom(Bp_FwdAmpOnOff_WLte21_S, DISABLE);
	Sts->FwdAmpOnOff_WLte21_S 				= ReadEEprom(Bp_FwdAmpOnOff_WLte21_S);
	
	if (ReadEEprom(Bp_FwdAmpOnOff_WLte21_M) == 0xFF) 	WriteEEprom(Bp_FwdAmpOnOff_WLte21_M, DISABLE);
	Sts->FwdAmpOnOff_WLte21_M 				= ReadEEprom(Bp_FwdAmpOnOff_WLte21_M);
	
	if (ReadEEprom(Bp_FwdAmpOnOff_Lte26_S) == 0xFF) 	WriteEEprom(Bp_FwdAmpOnOff_Lte26_S, DISABLE);
	Sts->FwdAmpOnOff_Lte26_S 				= ReadEEprom(Bp_FwdAmpOnOff_Lte26_S);
	
	if (ReadEEprom(Bp_FwdAmpOnOff_Lte26_M) == 0xFF) 	WriteEEprom(Bp_FwdAmpOnOff_Lte26_M, DISABLE);
	Sts->FwdAmpOnOff_Lte26_M 				= ReadEEprom(Bp_FwdAmpOnOff_Lte26_M);


	for(i = 0; i < 2; i++)
	{
		Sts->DelaySet_Lte18[i] 				= ReadEEprom(Bp_DelaySet_Lte18 + i);
		Sts->DelaySet_Lte21[i] 				= ReadEEprom(Bp_DelaySet_Lte21 + i);
		Sts->DelaySet_Lte26[i] 				= ReadEEprom(Bp_DelaySet_Lte26 + i);

		Sts->DelayMeasuredValue_Lte18[i] 	= ReadEEprom(Bp_DelayMeasuredValue_Lte18 + i);
		Sts->DelayMeasuredValue_Lte21[i] 	= ReadEEprom(Bp_DelayMeasuredValue_Lte21 + i);
		Sts->DelayMeasuredValue_Lte26[i] 	= ReadEEprom(Bp_DelayMeasuredValue_Lte26 + i);
//2016-07-20 check?		Sts->DelayMeasuredValue_Lte21_M[i] 	= ReadEEprom(Bp_DelayMeasuredValue_Lte21_M + i);
	}		

//	INT8U DelayMeasuredDistace_Lte21[2];		// 0x2021	????:0~1200=0~120us /0.1usec	GUI ?? ???? ??y?
//	INT8U DelayMeasuredDistace_Lte26[2];		// 0x2022	????:0~1200=0~120us /0.1usec	GUI ?? ???? ??y?

#if 1	//2020-09-24
	Sts->DrvRvsAmpOnOff_WLte21_S			= AmpEepRomRead(Bp_DrvRvsAmpOnOff_WLte21_S);
	Sts->DrvRvsAmpOnOff_WLte21_M			= AmpEepRomRead(Bp_DrvRvsAmpOnOff_WLte21_M);

	Sts->DrvRvsAmpOnOff_Lte26_20M_S			= AmpEepRomRead(Bp_DrvRvsAmpOnOff_Lte26_20M_S);
	Sts->DrvRvsAmpOnOff_Lte26_20M_M			= AmpEepRomRead(Bp_DrvRvsAmpOnOff_Lte26_20M_M);

	Sts->DrvRvsAmpOnOff_Lte18_S				= AmpEepRomRead(Bp_DrvRvsAmpOnOff_Lte18_S);
	Sts->DrvRvsAmpOnOff_Lte18_M				= AmpEepRomRead(Bp_DrvRvsAmpOnOff_Lte18_M);

	Sts->DrvRvsAmpOnOff_Lte26_10M_S			= AmpEepRomRead(Bp_DrvRvsAmpOnOff_Lte26_10M_S);
	Sts->DrvRvsAmpOnOff_Lte26_10M_M			= AmpEepRomRead(Bp_DrvRvsAmpOnOff_Lte26_10M_M);

#else	//2020-09-24
	if (ReadEEprom(Bp_DrvRvsAmpOnOff_WLte21_S) == 0xFF) 	WriteEEprom(Bp_DrvRvsAmpOnOff_WLte21_S, DISABLE);
	Sts->DrvRvsAmpOnOff_WLte21_S			= ReadEEprom(Bp_DrvRvsAmpOnOff_WLte21_S);

	if (ReadEEprom(Bp_DrvRvsAmpOnOff_WLte21_M) == 0xFF) 	WriteEEprom(Bp_DrvRvsAmpOnOff_WLte21_M, DISABLE);
	Sts->DrvRvsAmpOnOff_WLte21_M			= ReadEEprom(Bp_DrvRvsAmpOnOff_WLte21_M);

	if (ReadEEprom(Bp_DrvRvsAmpOnOff_Lte26_20M_S) == 0xFF) 	WriteEEprom(Bp_DrvRvsAmpOnOff_Lte26_20M_S, DISABLE);
	Sts->DrvRvsAmpOnOff_Lte26_20M_S			= ReadEEprom(Bp_DrvRvsAmpOnOff_Lte26_20M_S);
	if (ReadEEprom(Bp_DrvRvsAmpOnOff_Lte26_20M_M) == 0xFF) 	WriteEEprom(Bp_DrvRvsAmpOnOff_Lte26_20M_M, DISABLE);
	Sts->DrvRvsAmpOnOff_Lte26_20M_M			= ReadEEprom(Bp_DrvRvsAmpOnOff_Lte26_20M_M);

	if (ReadEEprom(Bp_DrvRvsAmpOnOff_Lte18_S) == 0xFF) 	WriteEEprom(Bp_DrvRvsAmpOnOff_Lte18_S, DISABLE);
	Sts->DrvRvsAmpOnOff_Lte18_S			= ReadEEprom(Bp_DrvRvsAmpOnOff_Lte18_S);

	if (ReadEEprom(Bp_DrvRvsAmpOnOff_Lte18_M) == 0xFF) 	WriteEEprom(Bp_DrvRvsAmpOnOff_Lte18_M, DISABLE);
	Sts->DrvRvsAmpOnOff_Lte18_M			= ReadEEprom(Bp_DrvRvsAmpOnOff_Lte18_M);

	if (ReadEEprom(Bp_DrvRvsAmpOnOff_Lte26_10M_S) == 0xFF) 	WriteEEprom(Bp_DrvRvsAmpOnOff_Lte26_10M_S, DISABLE);
	Sts->DrvRvsAmpOnOff_Lte26_10M_S			= ReadEEprom(Bp_DrvRvsAmpOnOff_Lte26_10M_S);
	if (ReadEEprom(Bp_DrvRvsAmpOnOff_Lte26_10M_M) == 0xFF) 	WriteEEprom(Bp_DrvRvsAmpOnOff_Lte26_10M_M, DISABLE);
	Sts->DrvRvsAmpOnOff_Lte26_10M_M			= ReadEEprom(Bp_DrvRvsAmpOnOff_Lte26_10M_M);
#endif /* NEVER */

	for(i = 0; i < 2; i++)
	{
		Sts->FwdOutUpperLmt_WLte21_S[i]		= ReadEEprom(Bp_FwdOutUpperLmt_WLte21_S + i);
		Sts->FwdOutLowerLmt_WLte21_S[i]		= ReadEEprom(Bp_FwdOutLowerLmt_WLte21_S + i);
	
		Sts->FwdOutUpperLmt_WLte21_M[i]		= ReadEEprom(Bp_FwdOutUpperLmt_WLte21_M + i);
		Sts->FwdOutLowerLmt_WLte21_M[i]		= ReadEEprom(Bp_FwdOutLowerLmt_WLte21_M + i);
	}
	FwdOutLmtMask((INT8U *)&Sts->FwdOutUpperLmt_WLte21_S[0]);
	FwdOutLmtMask((INT8U *)&Sts->FwdOutLowerLmt_WLte21_S[0]);
	
	FwdOutLmtMask((INT8U *)&Sts->FwdOutUpperLmt_WLte21_M[0]);
	FwdOutLmtMask((INT8U *)&Sts->FwdOutLowerLmt_WLte21_M[0]);


	Sts->CWOnOff_Lte18_S = DISABLE;	//Default OFF
	Sts->CWOnOff_Lte18_M = DISABLE;	//Default OFF

#ifdef NEVER	//2016-08-16
	for( i = 0; i < 4; i++)
	{
		Sts->CWFreq_Lte18_S[i] 	= ReadEEprom(Bp_CWFreq_Lte18_S + i);
		Sts->CWFreq_Lte18_M[i]  = ReadEEprom(Bp_CWFreq_Lte18_M + i);
	}	
#endif /* NEVER */

	if (ReadEEprom(Bp_RvsMDLSelfTestInit) != LOAD_BACK_INIT_VAL)
	{
		for ( i = 0; i < 6; i++) WriteEEprom(Bp_RvsMDLSelfTestTime + i, 0x00 );

		WriteEEprom(Bp_RvsMDLSelfTestResult, 0x00);
		WriteEEprom(Bp_RvsMDLSelfTestResult+1, 0x00);
		WriteEEprom(Bp_RvsMDLSelfTestResult+2, RVS_SELF_RESULT_NO_CTRL);
		
		WriteEEprom(Bp_RvsMDLSelfTestInit, LOAD_BACK_INIT_VAL);
	}
		
	for( i = 0; i < 6; i++)
	{
		*((INT8U *)&(Sts->RvsMDLSelfTestTime.Year) + i) = ReadEEprom(Bp_RvsMDLSelfTestTime + i);
	}	
	for( i = 0; i < 2; i++)
	{
		*((INT8U *)&(Sts->RvsMDLSelfTestResult.Data) + i) = ReadEEprom(Bp_RvsMDLSelfTestResult + i);
	}	
	Sts->RvsMDLSelfTestResult.Result = ReadEEprom(Bp_RvsMDLSelfTestResult + 2);

	//2017-03-13
	if (ReadEEprom(Bp_RvsMDLSelfTestGainResultInit) != LOAD_BACK_INIT_VAL)
	{
		for ( i = 0; i < 16; i++) WriteEEprom(Bp_RvsMDLSelfTestGainResult + i, RVS_SELF_UNUSE );
		WriteEEprom(Bp_RvsMDLSelfTestGainResultInit, LOAD_BACK_INIT_VAL);
	}

	for( i = 0; i < 16; i++)
	{
		*((INT8U *)&(Sts->RvsMDLSelfTestGainResult.Data) + i) = ReadEEprom(Bp_RvsMDLSelfTestGainResult + i);
	}	
	//

		
	Sts->CWOnOff_Lte21_S = DISABLE;		//Default OFF					
	Sts->CWOnOff_Lte21_M = DISABLE;		//Default OFF					
	Sts->CWOnOff_Lte26_20M_S = DISABLE;	//Default OFF					
	Sts->CWOnOff_Lte26_20M_M = DISABLE;	//Default OFF					

	for( i = 0; i < 4; i++)
	{
		Sts->CWFreq_Lte21_S[i] 	 	= ReadEEprom(Bp_CWFreq_Lte21_S + i);
		Sts->CWFreq_Lte21_M[i] 	 	= ReadEEprom(Bp_CWFreq_Lte21_M + i);
//2016-08-16		Sts->CWFreq_Lte26_20M_S[i] 	= ReadEEprom(Bp_CWFreq_Lte26_20M_S + i);
//2016-08-16		Sts->CWFreq_Lte26_20M_M[i] 	= ReadEEprom(Bp_CWFreq_Lte26_20M_M + i);
		Sts->CWFreq_3G_M[i] 		= ReadEEprom(Bp_CWFreq_3G_M + i);
	}	
	
	Sts->CWOnOff_3G_M = DISABLE;	//Default OFF					

	//GUI ID, PW
	if (ReadEEprom(Bp_GuiInit) != LOAD_BACK_INIT_VAL)
	{
		for ( i = 0 ; i < 11; i++)
		{
			WriteEEprom(Bp_GuiID + i, 0x00);
			WriteEEprom(Bp_GuiPassWord + i, 0x00);
		}

		WriteEEprom(Bp_GuiID + 0, 's');
		WriteEEprom(Bp_GuiID + 1, 'k');
		WriteEEprom(Bp_GuiID + 2, 't');
		
		WriteEEprom(Bp_GuiPassWord + 0, 's');
		WriteEEprom(Bp_GuiPassWord + 1, 'k');
		WriteEEprom(Bp_GuiPassWord + 2, 't');
		WriteEEprom(Bp_GuiPassWord + 3, '1');
		WriteEEprom(Bp_GuiPassWord + 4, '2');
		WriteEEprom(Bp_GuiPassWord + 5, '3');
		WriteEEprom(Bp_GuiPassWord + 6, 'q');
		WriteEEprom(Bp_GuiPassWord + 7, 'w');
		WriteEEprom(Bp_GuiPassWord + 8, 'e');
		
		WriteEEprom(Bp_GuiInit, LOAD_BACK_INIT_VAL);
	}

	for ( i = 0 ; i < 11; i++)
	{
		Sts->GuiID[i] 		= ReadEEprom(Bp_GuiID + i);
		Sts->GuiPassWord[i] = ReadEEprom(Bp_GuiPassWord + i);
	}

	if (ReadEEprom(Bp_C_DL_Result_Init) != LOAD_BACK_INIT_VAL)
	{
		for (i=0; i<(Bp_C_DL_Result_End - Bp_C_DL_Result); i++) WriteEEprom(Bp_C_DL_Result + i, 0x00);
		
		WriteEEprom(Bp_C_DL_Result_Init, LOAD_BACK_INIT_VAL);
	}

	for (i=0; i<(Bp_C_DL_Result_End - Bp_C_DL_Result); i++)
	{
		*((INT8U *)&Sts->C_DL_ResultSts + i) = ReadEEprom(Bp_C_DL_Result + i);
	}
	
	if (ReadEEprom(Bp_AlarmLogOnOff) == 0xFF) 			WriteEEprom(Bp_AlarmLogOnOff, DISABLE);
	Sts->AlarmLogOnOff 		= ReadEEprom(Bp_AlarmLogOnOff); 						

//	if (ReadEEprom(Bp_AlarmLogCount) == 0xFF) 			WriteEEprom(Bp_AlarmLogCount, 0x00);
//	Sts->AlarmLogCount 		= ReadEEprom(Bp_AlarmLogCount); 						


	Sts->UDAOnOff.AutoResetUseLink 	= ReadEEprom(Bp_AutoResetUse);
	Sts->UDAOnOff.AutoResetUseDig 	= ReadEEprom(Bp_AutoResetUse2);
	Sts->UDAOnOff.AutoResetUsePD 	= ReadEEprom(Bp_AutoResetUse3);

	Sts->OpticChangeOverOnOff = OSM_NO_CHANGOVER;
	Sts->RvsSpuriousPayLoadOnOff = ReadEEprom(Bp_RvsSpuriousPayLoadOnOff);



	//2015-04-03
	if (ReadEEprom(Bp_StatsInit) != 0x92)
	{
		WriteEEprom(Bp_StatsBasePeriod, 0x01);
		WriteEEprom(Bp_StatsBasePeriodEnd, 0x03);
		
		WriteEEprom(Bp_StatsReportPeriod, 0x02);		//15Min

		WriteEEprom(Bp_StatsInit, 0x92);
	}	

	for ( i = 0 ; i < 2; i++)
	{
		Sts->StatsBasePeriod[i] = ReadEEprom(Bp_StatsBasePeriod + i);
	}

	Sts->StatsReportPeriod 	= ReadEEprom(Bp_StatsReportPeriod);

	if (ReadEEprom(Bp_RvsGain_Lte21_S) == 0xFF) 	WriteEEprom(Bp_RvsGain_Lte21_S, 0x00);
	Sts->RvsGain_Lte21_S 		= ReadEEprom(Bp_RvsGain_Lte21_S);

	if (ReadEEprom(Bp_RvsGain_Lte21_M) == 0xFF) 	WriteEEprom(Bp_RvsGain_Lte21_M, 0x00);
	Sts->RvsGain_Lte21_M 		= ReadEEprom(Bp_RvsGain_Lte21_M);

	if (ReadEEprom(Bp_RvsGain_Lte26_20M_S) == 0xFF) WriteEEprom(Bp_RvsGain_Lte26_20M_S, 0x00);
	Sts->RvsGain_Lte26_20M_S 	= ReadEEprom(Bp_RvsGain_Lte26_20M_S);

	if (ReadEEprom(Bp_RvsGain_Lte26_20M_M) == 0xFF)	WriteEEprom(Bp_RvsGain_Lte26_20M_M, 0x00);
	Sts->RvsGain_Lte26_20M_M 	= ReadEEprom(Bp_RvsGain_Lte26_20M_M);

	if (ReadEEprom(Bp_RvsGain_3G_M) == 0xFF) 		WriteEEprom(Bp_RvsGain_3G_M, 0x00);
	Sts->RvsGain_3G_M 			= ReadEEprom(Bp_RvsGain_3G_M);

	Sts->CWOnOff_Lte26_10M_S = DISABLE;	//Default OFF					
	Sts->CWOnOff_Lte26_10M_M = DISABLE;	//Default OFF					

#ifdef NEVER	//2016-08-16
	for( i = 0; i < 4; i++)
	{
		Sts->CWFreq_Lte26_10M_S[i] 	= ReadEEprom(Bp_CWFreq_Lte26_10M_S + i);
		Sts->CWFreq_Lte26_10M_M[i] 	= ReadEEprom(Bp_CWFreq_Lte26_10M_M + i);
	}	
#endif /* NEVER */
	if (ReadEEprom(Bp_RvsGain_Lte26_10M_S) == 0xFF) WriteEEprom(Bp_RvsGain_Lte26_10M_S, 0x00);
	Sts->RvsGain_Lte26_10M_S 	= ReadEEprom(Bp_RvsGain_Lte26_10M_S);

	if (ReadEEprom(Bp_RvsGain_Lte26_10M_M) == 0xFF)	WriteEEprom(Bp_RvsGain_Lte26_10M_M, 0x00);
	Sts->RvsGain_Lte26_10M_M 	= ReadEEprom(Bp_RvsGain_Lte26_10M_M);

	if (ReadEEprom(Bp_RvsGain_2G_M) == 0xFF) 		WriteEEprom(Bp_RvsGain_2G_M, 0x00);
	Sts->RvsGain_2G_M 		= ReadEEprom(Bp_RvsGain_2G_M);

	for(i = 0; i < 2; i++)
	{
		Sts->FwdOutUpperLmt_Lte26_20M_10M_S[i]		= ReadEEprom(Bp_FwdOutUpperLmt_Lte26_20M_10M_S + i);
		Sts->FwdOutLowerLmt_Lte26_20M_10M_S[i]		= ReadEEprom(Bp_FwdOutLowerLmt_Lte26_20M_10M_S + i);

		Sts->FwdOutUpperLmt_Lte26_20M_10M_M[i]		= ReadEEprom(Bp_FwdOutUpperLmt_Lte26_20M_10M_M + i);
		Sts->FwdOutLowerLmt_Lte26_20M_10M_M[i]		= ReadEEprom(Bp_FwdOutLowerLmt_Lte26_20M_10M_M + i);
	}
	FwdOutLmtMask((INT8U *)&Sts->FwdOutUpperLmt_Lte26_20M_10M_S[0]);
	FwdOutLmtMask((INT8U *)&Sts->FwdOutLowerLmt_Lte26_20M_10M_S[0]);

	FwdOutLmtMask((INT8U *)&Sts->FwdOutUpperLmt_Lte26_20M_10M_M[0]);
	FwdOutLmtMask((INT8U *)&Sts->FwdOutLowerLmt_Lte26_20M_10M_M[0]);
		

		//2018-11-05 WaveAmp issue Att
	for(i = 0; i < PAU_MAX; i++)
	{
		if (ReadEEprom(InitAmpAttChkBp+i) != 0x5A)		//Att No Backup
		{
			WriteEEprom(AmpAttCtrlBp + i, 0x00);

			switch(i)
			{
				case PAU_WLTE21_S_INX:
					Sts->CtrlFwdOutAttn_WLte21_S = 0x00;
				break;
				case PAU_2G_LTE08_S_INX:
					Sts->CtrlFwdOutAttn_2G_Lte08_S = 0x00;
				break;
				case PAU_LTE18_S_INX:
					Sts->CtrlFwdOutAttn_Lte18_S = 0x00;
				break;
				case PAU_LTE26_S_INX:
					Sts->CtrlFwdOutAttn_Lte26_20M_10M_S = 0x00;
				break;
				case PAU_WLTE21_M_INX:
					Sts->CtrlFwdOutAttn_WLte21_M = 0x00;
				break;
				case PAU_LTE08_M_INX:
					Sts->CtrlFwdOutAttn_Lte08_M = 0x00;
				break;
				case PAU_LTE18_M_INX:
					Sts->CtrlFwdOutAttn_Lte18_M = 0x00;
				break;
				case PAU_LTE26_M_INX:
					Sts->CtrlFwdOutAttn_Lte26_20M_10M_M = 0x00;
				break;
			}

			g_SysSts->AmpSts.AttInitBackupChk[i] = TRUE;		//Amp Att Val Backup Flag
			g_SysSts->AmpSts.AttInitCtrlChk[i] = FALSE;			//No Att Ctrl Flag

			//WriteEEprom(InitAmpAttChkBp+i, 0x5A);
		}	
		else		//Att Load Backup 
		{
			switch(i)
			{
				case PAU_WLTE21_S_INX:
					Sts->CtrlFwdOutAttn_WLte21_S = ReadEEprom(AmpAttCtrlBp+i);
				break;
				case PAU_2G_LTE08_S_INX:
					Sts->CtrlFwdOutAttn_2G_Lte08_S = ReadEEprom(AmpAttCtrlBp+i);
				break;
				case PAU_LTE18_S_INX:
					Sts->CtrlFwdOutAttn_Lte18_S = ReadEEprom(AmpAttCtrlBp+i);
				break;
				case PAU_LTE26_S_INX:
					Sts->CtrlFwdOutAttn_Lte26_20M_10M_S = ReadEEprom(AmpAttCtrlBp+i);
				break;
				case PAU_WLTE21_M_INX:
					Sts->CtrlFwdOutAttn_WLte21_M = ReadEEprom(AmpAttCtrlBp+i);
				break;
				case PAU_LTE08_M_INX:
					Sts->CtrlFwdOutAttn_Lte08_M = ReadEEprom(AmpAttCtrlBp+i);
				break;
				case PAU_LTE18_M_INX:
					Sts->CtrlFwdOutAttn_Lte18_M = ReadEEprom(AmpAttCtrlBp+i);
				break;
				case PAU_LTE26_M_INX:
					Sts->CtrlFwdOutAttn_Lte26_20M_10M_M = ReadEEprom(AmpAttCtrlBp+i);
				break;
			}

			g_SysSts->AmpSts.AttInitCtrlChk[i] = TRUE;			//RCU First Booting Amp Att Ctrl
		}

		if (DebugCheckFunc(DEBUG_3TH_AMP_ATT, DEBUG_2ND_TX_ENABLE)) 
			fw_dbgfl( D_ERR, VT_YELLOW "[%s]Flag[%d,%d], att[%d,%d,%d,%d,%d,%d,%d,%d]\n" VT_END, 
								Amp_str(i),g_SysSts->AmpSts.AttInitCtrlChk[i], g_SysSts->AmpSts.AttInitBackupChk[i],
								Sts->CtrlFwdOutAttn_WLte21_S, Sts->CtrlFwdOutAttn_2G_Lte08_S, Sts->CtrlFwdOutAttn_Lte18_S, Sts->CtrlFwdOutAttn_Lte26_20M_10M_S,
								Sts->CtrlFwdOutAttn_WLte21_M, Sts->CtrlFwdOutAttn_Lte08_M, Sts->CtrlFwdOutAttn_Lte18_M, Sts->CtrlFwdOutAttn_Lte26_20M_10M_M);	
	}		


	

	
#ifdef NEVER
	//?????? ???? Sector1???? ????.
	Sts->CurrAddOnSectorModeUse.Data	= ReadEEprom(Bp_AddOnSectorModeUse);
	CheckFlag = FALSE;
	if ((Sts->CurrAddOnSectorModeUse.Lte21 != ADD_ON_SECTOR1_MODE) && (Sts->CurrAddOnSectorModeUse.Lte21 != ADD_ON_SECTOR2_MODE))
	{
		Sts->CurrAddOnSectorModeUse.Lte21= ADD_ON_SECTOR1_MODE;
		CheckFlag = TRUE;
	}
	
	if ((Sts->CurrAddOnSectorModeUse.Lte4th != ADD_ON_SECTOR1_MODE) && (Sts->CurrAddOnSectorModeUse.Lte4th != ADD_ON_SECTOR2_MODE))
	{
		Sts->CurrAddOnSectorModeUse.Lte4th = ADD_ON_SECTOR1_MODE;
		CheckFlag = TRUE;
	}

	if (CheckFlag == TRUE)
	{
		WriteEEprom(Bp_AddOnSectorModeUse , Sts->CurrAddOnSectorModeUse.Data);
	}
	
	Sts->AddOnSectorModeUse.Data = Sts->CurrAddOnSectorModeUse.Data;
	
	g_SysSts->SecSts.AddOnSectorMode_Lte21  = Sts->CurrAddOnSectorModeUse.Lte21;
	g_SysSts->SecSts.AddOnSectorMode_Lte4th = Sts->CurrAddOnSectorModeUse.Lte4th;

	g_SysSts->SecSts.CurrAddOnSectorMode_Lte21 	= Sts->CurrAddOnSectorModeUse.Lte21;
	g_SysSts->SecSts.CurrAddOnSectorMode_Lte4th = Sts->CurrAddOnSectorModeUse.Lte4th;

	g_OduCtrl->AddOnSectorModeUse.Lte21  		= g_SysSts->SecSts.AddOnSectorMode_Lte21;	
	g_OduCtrl->AddOnSectorModeUse.Lte4th 		= g_SysSts->SecSts.AddOnSectorMode_Lte4th;
#endif /* NEVER */



#ifdef NEVER	//2016-07-20
	if ((Sts->DelayMeasuredValue_Lte21[0] == 0xFF) && (Sts->DelayMeasuredValue_Lte21[0] == 0xFF))
	{
		for(i = 0; i < 2; i++)
		{
			Sts->DelayMeasuredValue_Lte21[i] = 0x00;
			WriteEEprom(Bp_DelayMeasuredValue_Lte21 + i, 0x00);
		}
	}

	if ((Sts->DelayMeasuredValue_Lte4th[0] == 0xFF) && (Sts->DelayMeasuredValue_Lte4th[0] == 0xFF))
	{
		for(i = 0; i < 2; i++)
		{
			Sts->DelayMeasuredValue_Lte4th[i] = 0x00;
			WriteEEprom(Bp_DelayMeasuredValue_Lte4th + i, 0x00);
		}
	}
#endif /* NEVER */


#if 0
	Sts->DrvRvsAmpOnOff_Lte21_S			= ReadEEprom(Bp_DrvRvsAmpOnOff_Lte21_S);
	Sts->DrvRvsAmpOnOff_Lte21_M			= ReadEEprom(Bp_DrvRvsAmpOnOff_Lte21_M);
	Sts->DrvRvsAmpOnOff_Lte4th_S 		= ReadEEprom(Bp_DrvRvsAmpOnOff_Lte4th_S);
	Sts->DrvRvsAmpOnOff_Lte4th_M		= ReadEEprom(Bp_DrvRvsAmpOnOff_Lte4th_M);
	
#endif

	

#if 0
	g_SysSts->AmpSts.TPLRefAttn[PAU_WLTE21_S_INDEX]			= ReadEEprom(Bp_FwdOutAttn_Lte21_S);					 
	g_SysSts->AmpSts.TPLRefAttn[PAU_WLTE21_M_INDEX]			= ReadEEprom(Bp_FwdOutAttn_Lte21_M);					
	g_SysSts->AmpSts.TPLRefAttn[PAU_LTE4TH_S_INDEX]			= ReadEEprom(Bp_FwdOutAttn_Lte4th_S);					
	g_SysSts->AmpSts.TPLRefAttn[PAU_LTE4TH_M_INDEX]			= ReadEEprom(Bp_FwdOutAttn_Lte4th_M);					

	if (g_SysSts->AmpSts.TPLRefAttn[PAU_WLTE21_S_INDEX] > TPLMaxAttn) g_SysSts->AmpSts.TPLRefAttn[PAU_WLTE21_S_INDEX] = TPLMaxAttn;
	if (g_SysSts->AmpSts.TPLRefAttn[PAU_WLTE21_M_INDEX] > TPLMaxAttn) g_SysSts->AmpSts.TPLRefAttn[PAU_WLTE21_M_INDEX] = TPLMaxAttn;
	if (g_SysSts->AmpSts.TPLRefAttn[PAU_LTE4TH_S_INDEX] > TPLMaxAttn) g_SysSts->AmpSts.TPLRefAttn[PAU_LTE4TH_S_INDEX] = TPLMaxAttn;
	if (g_SysSts->AmpSts.TPLRefAttn[PAU_LTE4TH_M_INDEX] > TPLMaxAttn) g_SysSts->AmpSts.TPLRefAttn[PAU_LTE4TH_M_INDEX] = TPLMaxAttn;

#endif

	
	




////////// INTERNAL /////////////////////////////////////////////////////////////////
	for( i = 0; i < PAU_TOTAL_INX_MAX; i++)
	{
		*((INT8U *)&(Sts->TempCompOnOff) + i) = ReadEEprom(Bp_TempCompOnOff + i);
	}
	Sts->TempOffset = ReadEEprom(Bp_TempOffset);

	if (ReadEEprom(Bp_AlarmMask) == 0xFF) WriteEEprom(Bp_AlarmMask, ENABLE);
	Sts->AlarmMask				= ReadEEprom(Bp_AlarmMask);

	//2017-03-15 Note
	if (ReadEEprom(Bp_Note2Init) != 0x5A)
	{
		for ( i = 0; i < 70; i++) WriteEEprom(Bp_Note2 + i, 0x00);
		WriteEEprom(Bp_Note2Init, 0x5A);		
	}	
	for ( i = 0; i < 30; i++) Sts->Note[i] = ReadEEprom(Bp_Note + i);
	for ( j = 0; i < 100; i++,j++) Sts->Note[i] = ReadEEprom(Bp_Note2 + j);		//2017-03-15 Note

	//GUI ID, PW
	if (ReadEEprom(Bp_GuiInit) != LOAD_BACK_INIT_VAL)
	{
		for ( i = 0 ; i < 11; i++)
		{
			WriteEEprom(Bp_GuiID + i, 0x00);
			WriteEEprom(Bp_GuiPassWord + i, 0x00);
		}

		WriteEEprom(Bp_GuiID + 0, 's');
		WriteEEprom(Bp_GuiID + 1, 'k');
		WriteEEprom(Bp_GuiID + 2, 't');
		
		WriteEEprom(Bp_GuiPassWord + 0, 's');
		WriteEEprom(Bp_GuiPassWord + 1, 'k');
		WriteEEprom(Bp_GuiPassWord + 2, 't');
		WriteEEprom(Bp_GuiPassWord + 3, '1');
		WriteEEprom(Bp_GuiPassWord + 4, '2');
		WriteEEprom(Bp_GuiPassWord + 5, '3');
		WriteEEprom(Bp_GuiPassWord + 6, 'q');
		WriteEEprom(Bp_GuiPassWord + 7, 'w');
		WriteEEprom(Bp_GuiPassWord + 8, 'e');
		
		WriteEEprom(Bp_GuiInit, LOAD_BACK_INIT_VAL);
	}

	for ( i = 0 ; i < 11; i++)
	{
		Sts->GuiID[i] 		= ReadEEprom(Bp_GuiID + i);
		Sts->GuiPassWord[i] = ReadEEprom(Bp_GuiPassWord + i);
	}

	if (ReadEEprom(Bp_NodeNameInit) != 0x55)
	{
		for ( i = 0; i < NODE_NAME_LEN; i++)
		{
			WriteEEprom(Bp_NodeName+i, 0x00);
		}	
		
		WriteEEprom(Bp_NodeNameLen, 0x00);
		WriteEEprom(Bp_NodeNameInit, 0x55);
	}	

	Sts->NodeNameNullData = 0x00;	//2017-03-28 NULL
	Sts->NodeNameLen = ReadEEprom(Bp_NodeNameLen);
	//fw_dbgf( D_INFO, VT_BLUE "NodeNameLen[%d] \n" VT_END, Sts->NodeNameLen);
	for ( i = 0; i < Sts->NodeNameLen; i++)
	{
		*((INT8U *)&(Sts->NodeName) + i) = ReadEEprom(Bp_NodeName+i);	
		//fw_dbgf(D_INFO, VT_BLUE "[%d] NodeName[0x%x] \n" VT_END, i,Sts->NodeName[i]);
	}	

	
	for( i = 0; i < 6; i++)
	{
		Sts->DelayMeasureVal[i] = ReadEEprom(Bp_DelayMeasureVal + i);
	}

	//if (ReadEEprom(Bp_OpticSw) == 0xFF) WriteEEprom(Bp_OpticSw, 0x00);		//????u
	Sts->OpticSw				= 0x00;//ReadEEprom(Bp_OpticSw);

	for ( i = 0; i < 40; i++)
	{
		*((INT8U *)&(Sts->iRoInstallInformation) + i) 		= ReadEEprom(iRoInstallInformationBp + i);
	}
	memcpy((INT8U *)&Sts->CurriRoInstallInformation, 		(INT8U *)&Sts->iRoInstallInformation, 40);

	Sts->BatteryChargeOnOff = ENABLE;		//Default Enable
	Sts->RcuBatteryChargeOnOff = ENABLE;	//2016-08-12
	
	if (ReadEEprom(Bp_C_DL_Result_Init) != LOAD_BACK_INIT_VAL)
	{
		for (i=0; i<(Bp_C_DL_Result_End - Bp_C_DL_Result); i++) WriteEEprom(Bp_C_DL_Result + i, 0x00);
		
		WriteEEprom(Bp_C_DL_Result_Init, LOAD_BACK_INIT_VAL);
	}

	for (i=0; i<(Bp_C_DL_Result_End - Bp_C_DL_Result); i++)
	{
		*((INT8U *)&g_IRoSts->C_DL_ResultSts + i) = ReadEEprom(Bp_C_DL_Result + i);
	}
	

	if (ReadEEprom(Bp_RocascadeDelayInit) != LOAD_BACK_INIT_VAL)
	{
		WriteEEprom(Bp_FwdRocascadeDelay, 24);
		WriteEEprom(Bp_RvsRocascadeDelay, 26);
	
		WriteEEprom(Bp_RocascadeDelayInit, LOAD_BACK_INIT_VAL);
	}

	//Fwd0
	Sts->iRoCascaDelay.Fwd0._3G 			= ReadEEprom(Bp_FwdRocascadeDelay);
	Sts->iRoCascaDelay.Fwd0._2G 			= ReadEEprom(Bp_FwdRocascadeDelay);
	Sts->iRoCascaDelay.Fwd0.Lte08 			= ReadEEprom(Bp_FwdRocascadeDelay);
	Sts->iRoCascaDelay.Fwd0.Lte18 			= ReadEEprom(Bp_FwdRocascadeDelay);
	Sts->iRoCascaDelay.Fwd0.Lte21 			= ReadEEprom(Bp_FwdRocascadeDelay);
	Sts->iRoCascaDelay.Fwd0.Lte26_20M 		= ReadEEprom(Bp_FwdRocascadeDelay);
	Sts->iRoCascaDelay.Fwd0.Lte26_10M 		= ReadEEprom(Bp_FwdRocascadeDelay);
	Sts->iRoCascaDelay.Fwd0.WiBro			= ReadEEprom(Bp_FwdRocascadeDelay);
	Sts->iRoCascaDelay.Fwd0._3G_Sec2		= ReadEEprom(Bp_FwdRocascadeDelay);
	//Fwd1
	Sts->iRoCascaDelay.Fwd1._3G 			= ReadEEprom(Bp_FwdRocascadeDelay);
	Sts->iRoCascaDelay.Fwd1._2G 			= ReadEEprom(Bp_FwdRocascadeDelay);
	Sts->iRoCascaDelay.Fwd1.Lte08 			= ReadEEprom(Bp_FwdRocascadeDelay);
	Sts->iRoCascaDelay.Fwd1.Lte18 			= ReadEEprom(Bp_FwdRocascadeDelay);
	Sts->iRoCascaDelay.Fwd1.Lte21 			= ReadEEprom(Bp_FwdRocascadeDelay);
	Sts->iRoCascaDelay.Fwd1.Lte26_20M 		= ReadEEprom(Bp_FwdRocascadeDelay);
	Sts->iRoCascaDelay.Fwd1.Lte26_10M 		= ReadEEprom(Bp_FwdRocascadeDelay);
	Sts->iRoCascaDelay.Fwd1.WiBro			= ReadEEprom(Bp_FwdRocascadeDelay);
	Sts->iRoCascaDelay.Fwd1._3G_Sec2		= ReadEEprom(Bp_FwdRocascadeDelay);
	//Rvs0
	Sts->iRoCascaDelay.Rvs0._3G 			= ReadEEprom(Bp_RvsRocascadeDelay);
	Sts->iRoCascaDelay.Rvs0._2G 			= ReadEEprom(Bp_RvsRocascadeDelay);
	Sts->iRoCascaDelay.Rvs0.Lte08 			= ReadEEprom(Bp_RvsRocascadeDelay);
	Sts->iRoCascaDelay.Rvs0.Lte18 			= ReadEEprom(Bp_RvsRocascadeDelay);
	Sts->iRoCascaDelay.Rvs0.Lte21 			= ReadEEprom(Bp_RvsRocascadeDelay);
	Sts->iRoCascaDelay.Rvs0.Lte26_20M 		= ReadEEprom(Bp_RvsRocascadeDelay);
	Sts->iRoCascaDelay.Rvs0.Lte26_10M 		= ReadEEprom(Bp_RvsRocascadeDelay);
	Sts->iRoCascaDelay.Rvs0.WiBro			= ReadEEprom(Bp_RvsRocascadeDelay);
	Sts->iRoCascaDelay.Rvs0._3G_Sec2		= ReadEEprom(Bp_RvsRocascadeDelay);
	//Rvs1
	Sts->iRoCascaDelay.Rvs1._3G 			= ReadEEprom(Bp_RvsRocascadeDelay);
	Sts->iRoCascaDelay.Rvs1._2G 			= ReadEEprom(Bp_RvsRocascadeDelay);
	Sts->iRoCascaDelay.Rvs1.Lte08 			= ReadEEprom(Bp_RvsRocascadeDelay);
	Sts->iRoCascaDelay.Rvs1.Lte18 			= ReadEEprom(Bp_RvsRocascadeDelay);
	Sts->iRoCascaDelay.Rvs1.Lte21 			= ReadEEprom(Bp_RvsRocascadeDelay);
	Sts->iRoCascaDelay.Rvs1.Lte26_20M 		= ReadEEprom(Bp_RvsRocascadeDelay);
	Sts->iRoCascaDelay.Rvs1.Lte26_10M 		= ReadEEprom(Bp_RvsRocascadeDelay);
	Sts->iRoCascaDelay.Rvs1.WiBro			= ReadEEprom(Bp_RvsRocascadeDelay);
	Sts->iRoCascaDelay.Rvs1._3G_Sec2		= ReadEEprom(Bp_RvsRocascadeDelay);
	if ((ReadEEprom(Bp_SimInit) != LOAD_BACK_INIT_VAL) && (ReadEEprom(Bp_SimInit) != LOAD_BACK_INIT_VAL))
	{	
#ifdef NEVER	//2018-05-29 2018 PNCR	
		//Vswr 1.50:1 = 150
		WriteEEprom(Bp_SimVswrThreshold, 	0x00);
		WriteEEprom(Bp_SimVswrThresholdEnd, 0x96);

		//AC 190V = 1900
		WriteEEprom(Bp_SimAcThreshold, 		0x07);
		WriteEEprom(Bp_SimAcThresholdEnd, 	0x6C);

		//MIMO Power 1400 Wh = 1400
		WriteEEprom(Bp_SimPwrThreshold_Mimo, 	0x05);
		WriteEEprom(Bp_SimPwrThreshold_MimoEnd, 0x78);

		//SISO Power 700 Wh = 700
		WriteEEprom(Bp_SimPwrThreshold_Siso, 	0x02);
		WriteEEprom(Bp_SimPwrThreshold_SisoEnd, 0xBC);
#endif /* NEVER */
#if 1	//2018-05-29 2018 PNCR		//2018-04-20
		//Vswr 1.60:1 = 160
		WriteEEprom(Bp_SimVswrThreshold, 	0x00);
		WriteEEprom(Bp_SimVswrThresholdEnd, 0xA0);

		//AC 185V = 1850
		WriteEEprom(Bp_SimAcThreshold, 		0x07);
		WriteEEprom(Bp_SimAcThresholdEnd, 	0x3A);

		//MIMO Power 1500 Wh = 1500
		WriteEEprom(Bp_SimPwrThreshold_Mimo, 	0x05);
		WriteEEprom(Bp_SimPwrThreshold_MimoEnd, 0xDC);

		//SISO Power 1000 Wh = 1000
		WriteEEprom(Bp_SimPwrThreshold_Siso, 	0x03);
		WriteEEprom(Bp_SimPwrThreshold_SisoEnd, 0xE8);
#endif /* NEVER */

		WriteEEprom(Bp_SimInit, LOAD_BACK_INIT_VAL);
	}

	for ( i = 0; i < 2; i++)
	{
		Sts->SimVswrThreshold[i]				= ReadEEprom(Bp_SimVswrThreshold + i);
		Sts->SimAcThreshold[i]					= ReadEEprom(Bp_SimAcThreshold + i);
		Sts->SimPwrThreshold_Mimo[i]			= ReadEEprom(Bp_SimPwrThreshold_Mimo + i);
		Sts->SimPwrThreshold_Siso[i]			= ReadEEprom(Bp_SimPwrThreshold_Siso + i);
	}
	////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////
	//Inventory
	for ( i = 0 ; i < sizeof(ST_ModuleInform); i++)		// 6 : Serial Number
	{
		*((INT8U *)g_ModuleInform + i) = ReadEEprom(ModuleInformBp + i);
	}
	g_ModuleInform->Supplier = Sts->Supplier;
	g_ModuleInform->Manufacture = INV_ISTORM;	//2014-08-20Sts->Manufacture;
	////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////


	if (ReadEEprom(Bp_SystemBarCodeInit) != 0x55)
	{
		for ( i = 0; i < NODE_NAME_LEN; i++)
		{
			WriteEEprom(Bp_SystemBarCode+i, 0x00);
		}	
		
		WriteEEprom(Bp_SystemBarCodeLen, 0x00);
		WriteEEprom(Bp_SystemBarCodeInit, 0x55);
	}	
	Sts->SystemBarCodeLen = ReadEEprom(Bp_SystemBarCodeLen);
	//fw_dbgf( D_INFO, VT_BLUE "SystemBarCodeLen[%d] \n" VT_END, Sts->SystemBarCodeLen);
	for ( i = 0; i < Sts->SystemBarCodeLen; i++)
	{
		*((INT8U *)&(Sts->SystemBarCode) + i) = ReadEEprom(Bp_SystemBarCode+i);	
		//fw_dbgf(D_INFO, VT_BLUE "[%d] SystemBarCode[0x%x] \n" VT_END, i,Sts->SystemBarCode[i]);
	}	



#if 0	//2014-09-16 ????

	if (ReadEEprom(Bp_OSMCtrlInit) != LOAD_BACK_INIT_VAL)
	{
		WriteEEprom(Bp_OSMCtrl, 0x02);		//Recovery
		WriteEEprom(Bp_OSMCtrlEnd, 0x05);	// 1Hour
		
		WriteEEprom(Bp_OSMCtrlInit, LOAD_BACK_INIT_VAL);
	}

	Sts->OSMCtrl.CtrlOption 	= ReadEEprom(Bp_OSMCtrl);
	Sts->OSMCtrl.ChangeOverTime = ReadEEprom(Bp_OSMCtrlEnd);
#endif



#if 1		//2016-08-25
	if ((ReadEEprom(Bp_FAAlocation_3GInit) != LOAD_BACK_INIT_VAL) && (ReadEEprom(Bp_FAAlocation_3GInit) != LOAD_BACK_INIT_VAL))
	{
		WriteEEprom(Bp_FAAlocation_3G, FA3G_LOC_4FA_SISO);
		WriteEEprom(Bp_FAAlocation_3GInit, LOAD_BACK_INIT_VAL);
	}
	if (Sts->FAAlocation_3G > FA3G_LOC_4FA_MIMO) WriteEEprom(Bp_FAAlocation_3G, FA3G_LOC_4FA_SISO);
	
	Sts->FAAlocation_3G  = ReadEEprom(Bp_FAAlocation_3G);
#endif /* NEVER */


#ifdef NEVER	//2016-07-20	check

	if ((Sts->WcdmaUse == _USE) && (Sts->Lte21SisoUse == _USE))
	{
		g_AddOnRoSts->AddOnRoAlm.FwdAmpOnOff_WLte21_S = DISABLE;
	}

	if ((Sts->Lte21MimoUse == _USE))
	{
		g_AddOnRoSts->AddOnRoAlm.FwdAmpOnOff_WLte21_M = DISABLE;
	}

	if ((Sts->Lte4thSisoUse == _USE))
	{
		g_AddOnRoSts->AddOnRoAlm.FwdAmpOnOff_Lte4th_S = DISABLE;
	}

	if ((Sts->Lte4thMimoUse == _USE))
	{
		g_AddOnRoSts->AddOnRoAlm.FwdAmpOnOff_Lte4th_M = DISABLE;
	}
	
#endif /* NEVER */



#ifdef NEVER

	printf("DL_SW_UserCtrlVal_WLte21[%d]\n", g_SysSts->AmpSts.DL_SW_UserCtrlVal_WLte21);
	printf("DL_SW_UserCtrlVal_Lte4th[%d]\n", g_SysSts->AmpSts.DL_SW_UserCtrlVal_Lte4th);
	printf("UL_SW_UserCtrlVal_WLte21[%d]\n", g_SysSts->AmpSts.UL_SW_UserCtrlVal_WLte21);
#endif /* NEVER */



	//semgrep
	
	
	//TreeInitInformaion();

	 //2019-05-26 AMP,Mimo Standby mode

	if (ReadEEprom(Bp_AmpMimoStandbyModeInit) != 0x5B)	//	LOAD_BACK_INIT_VAL)
	{	

		WriteEEprom(Bp_AmpStandbyModeEmergencyClearOnOff, 	DISABLE);

		//??? ??? 
		WriteEEprom(Bp_AmpStandbyModeEmergencyClearLvl+0, 0);			//Reserved
		WriteEEprom(Bp_AmpStandbyModeEmergencyClearLvl+1, 0);			//Reserved
		WriteEEprom(Bp_AmpStandbyModeEmergencyClearLvl+2, 0);			//Reserved
		WriteEEprom(Bp_AmpStandbyModeEmergencyClearLvl+3, 0);			//Reserved
		WriteEEprom(Bp_AmpStandbyModeEmergencyClearLvl+4, 34);			//34.0dBm, _2G_LTE08_S
		WriteEEprom(Bp_AmpStandbyModeEmergencyClearLvl+5, 0);
		WriteEEprom(Bp_AmpStandbyModeEmergencyClearLvl+6, 34);			//34.0dBm, LTE08_M	
		WriteEEprom(Bp_AmpStandbyModeEmergencyClearLvl+7, 0);
		WriteEEprom(Bp_AmpStandbyModeEmergencyClearLvl+8, 36);			//36.0dBm, LTE18_S	
		WriteEEprom(Bp_AmpStandbyModeEmergencyClearLvl+9, 0);
		WriteEEprom(Bp_AmpStandbyModeEmergencyClearLvl+10, 36);			//36.0dBm, LTE18_M	
		WriteEEprom(Bp_AmpStandbyModeEmergencyClearLvl+11, 0);
		WriteEEprom(Bp_AmpStandbyModeEmergencyClearLvl+12, 0);			//Reserved3
		WriteEEprom(Bp_AmpStandbyModeEmergencyClearLvl+13, 0);
		WriteEEprom(Bp_AmpStandbyModeEmergencyClearLvl+14, 0);			//Reserved4	
		WriteEEprom(Bp_AmpStandbyModeEmergencyClearLvl+15, 0);
		WriteEEprom(Bp_AmpStandbyModeEmergencyClearLvl+16, 36);			//36.0dBm, WLTE21_S	
		WriteEEprom(Bp_AmpStandbyModeEmergencyClearLvl+17, 0);
		WriteEEprom(Bp_AmpStandbyModeEmergencyClearLvl+18, 36);			//36.0dBm, WLTE21_M	
		WriteEEprom(Bp_AmpStandbyModeEmergencyClearLvl+19, 0);
		WriteEEprom(Bp_AmpStandbyModeEmergencyClearLvl+20, 37);			//37.8dBm, LTE26_S	
		WriteEEprom(Bp_AmpStandbyModeEmergencyClearLvl+21, 8);
		WriteEEprom(Bp_AmpStandbyModeEmergencyClearLvl+22, 37);			//37.8dBm, LTE26_M	
		WriteEEprom(Bp_AmpStandbyModeEmergencyClearLvl+23, 8);

		WriteEEprom(Bp_MimoStandbyModeEnterLvl+0, 0);			//Reserved
		WriteEEprom(Bp_MimoStandbyModeEnterLvl+1, 0);			//Reserved
		WriteEEprom(Bp_MimoStandbyModeEnterLvl+2, 0);			//Reserved
		WriteEEprom(Bp_MimoStandbyModeEnterLvl+3, 0);			//Reserved
		WriteEEprom(Bp_MimoStandbyModeEnterLvl+4, 34);			//34.0dBm, _2G_LTE08_S
		WriteEEprom(Bp_MimoStandbyModeEnterLvl+5, 0);
		WriteEEprom(Bp_MimoStandbyModeEnterLvl+6, 34);			//34.0dBm, LTE08_M	
		WriteEEprom(Bp_MimoStandbyModeEnterLvl+7, 0);
		WriteEEprom(Bp_MimoStandbyModeEnterLvl+8, 36);			//36.0dBm, LTE18_S	
		WriteEEprom(Bp_MimoStandbyModeEnterLvl+9, 0);
		WriteEEprom(Bp_MimoStandbyModeEnterLvl+10, 36);			//36.0dBm, LTE18_M	
		WriteEEprom(Bp_MimoStandbyModeEnterLvl+11, 0);
		WriteEEprom(Bp_MimoStandbyModeEnterLvl+12, 0);			//Reserved3
		WriteEEprom(Bp_MimoStandbyModeEnterLvl+13, 0);
		WriteEEprom(Bp_MimoStandbyModeEnterLvl+14, 0);			//Reserved4	
		WriteEEprom(Bp_MimoStandbyModeEnterLvl+15, 0);
		WriteEEprom(Bp_MimoStandbyModeEnterLvl+16, 36);			//36.0dBm, WLTE21_S	
		WriteEEprom(Bp_MimoStandbyModeEnterLvl+17, 0);
		WriteEEprom(Bp_MimoStandbyModeEnterLvl+18, 36);			//36.0dBm, WLTE21_M	
		WriteEEprom(Bp_MimoStandbyModeEnterLvl+19, 0);
		WriteEEprom(Bp_MimoStandbyModeEnterLvl+20, 37);			//37.8dBm, LTE26_S	
		WriteEEprom(Bp_MimoStandbyModeEnterLvl+21, 8);
		WriteEEprom(Bp_MimoStandbyModeEnterLvl+22, 37);			//37.8dBm, LTE26_M	
		WriteEEprom(Bp_MimoStandbyModeEnterLvl+23, 8);

		WriteEEprom(Bp_MimoStandbyModeClearLvl+0, 0);			//Reserved
		WriteEEprom(Bp_MimoStandbyModeClearLvl+1, 0);			//Reserved
		WriteEEprom(Bp_MimoStandbyModeClearLvl+2, 0);			//Reserved
		WriteEEprom(Bp_MimoStandbyModeClearLvl+3, 0);			//Reserved
		WriteEEprom(Bp_MimoStandbyModeClearLvl+4, 34);			//34.0dBm, _2G_LTE08_S
		WriteEEprom(Bp_MimoStandbyModeClearLvl+5, 0);
		WriteEEprom(Bp_MimoStandbyModeClearLvl+6, 34);			//34.0dBm, LTE08_M	
		WriteEEprom(Bp_MimoStandbyModeClearLvl+7, 0);
		WriteEEprom(Bp_MimoStandbyModeClearLvl+8, 36);			//36.0dBm, LTE18_S	
		WriteEEprom(Bp_MimoStandbyModeClearLvl+9, 0);
		WriteEEprom(Bp_MimoStandbyModeClearLvl+10, 36);			//36.0dBm, LTE18_M	
		WriteEEprom(Bp_MimoStandbyModeClearLvl+11, 0);
		WriteEEprom(Bp_MimoStandbyModeClearLvl+12, 0);			//Reserved3
		WriteEEprom(Bp_MimoStandbyModeClearLvl+13, 0);
		WriteEEprom(Bp_MimoStandbyModeClearLvl+14, 0);			//Reserved4	
		WriteEEprom(Bp_MimoStandbyModeClearLvl+15, 0);
		WriteEEprom(Bp_MimoStandbyModeClearLvl+16, 36);			//36.0dBm, WLTE21_S	
		WriteEEprom(Bp_MimoStandbyModeClearLvl+17, 0);
		WriteEEprom(Bp_MimoStandbyModeClearLvl+18, 36);			//36.0dBm, WLTE21_M	
		WriteEEprom(Bp_MimoStandbyModeClearLvl+19, 0);
		WriteEEprom(Bp_MimoStandbyModeClearLvl+20, 37);			//37.8dBm, LTE26_S	
		WriteEEprom(Bp_MimoStandbyModeClearLvl+21, 8);
		WriteEEprom(Bp_MimoStandbyModeClearLvl+22, 37);			//37.8dBm, LTE26_M	
		WriteEEprom(Bp_MimoStandbyModeClearLvl+23, 8);

		WriteEEprom(Bp_MimoStandbyModeStartTime+0, ReadEEprom(Bp_GreenModeStartTime));		
		WriteEEprom(Bp_MimoStandbyModeStartTime+1, ReadEEprom(Bp_GreenModeStartTimeEnd));

		WriteEEprom(Bp_MimoStandbyModeEndTime+0, ReadEEprom(Bp_GreenModeStopTime));		
		WriteEEprom(Bp_MimoStandbyModeEndTime+1, ReadEEprom(Bp_GreenModeStopTimeEnd));

		WriteEEprom(Bp_AmpMimoStandbyModeInit, 0x5B);	////	LOAD_BACK_INIT_VAL);
	}

	Sts->AmpStandbyModeEmergencyClearOnOff = ReadEEprom(Bp_AmpStandbyModeEmergencyClearOnOff);

	for ( i = 0; i < sizeof(ST_AmpStandbyModeEmergencyClearLvl); i++)
	{
		*((INT8U *)&(Sts->AmpStandbyModeEmergencyClearLvl) + i) = ReadEEprom(Bp_AmpStandbyModeEmergencyClearLvl+i);

		*((INT8U *)&(Sts->MimoStandbyModeEnterLvl) + i) = ReadEEprom(Bp_MimoStandbyModeEnterLvl+i);
		*((INT8U *)&(Sts->MimoStandbyModeClearLvl) + i) = ReadEEprom(Bp_MimoStandbyModeClearLvl+i);
	}
	
	for ( i = 0; i < 2; i++)
	{
		*((INT8U *)&(Sts->MimoStandbyModeStartTime) + i) = ReadEEprom(Bp_MimoStandbyModeStartTime+i);
		*((INT8U *)&(Sts->MimoStandbyModeEndTime) + i) 	 = ReadEEprom(Bp_MimoStandbyModeEndTime+i);
	}

	//2020-04-16 20pncr
	if (ReadEEprom(Bp_AsmMultiSchInit) != 0x5A)	//	LOAD_BACK_INIT_VAL)
	{	
		for ( i = 0; i < sizeof(ST_AsmMultiSch); i++) WriteEEprom(Bp_AsmMultiSch+i, 0x00);
		WriteEEprom(Bp_AsmMultiSch+0, DISABLE);		//MODE OFF
		
		WriteEEprom(Bp_AsmMultiSch+1, 0xFF);		//FLAG OFF
		WriteEEprom(Bp_AsmMultiSch+18, 0xFF);		//FLAG OFF
		WriteEEprom(Bp_AsmMultiSch+35, 0xFF);		//FLAG OFF
		WriteEEprom(Bp_AsmMultiSch+52, 0xFF);		//FLAG OFF
		WriteEEprom(Bp_AsmMultiSch+69, 0xFF);		//FLAG OFF
		WriteEEprom(Bp_AsmMultiSch+86, 0xFF);		//FLAG OFF
		WriteEEprom(Bp_AsmMultiSch+103, 0xFF);		//FLAG OFF

		WriteEEprom(Bp_MimoStandbyEnterContinueTime, 	0x00);		
		WriteEEprom(Bp_MimoStandbyEnterContinueTimeEnd, 0x05);		
		WriteEEprom(Bp_MimoStandbyExitContinueTime, 	0x00);		
		WriteEEprom(Bp_MimoStandbyExitContinueTimeEnd, 	0x05);		

		WriteEEprom(Bp_CellSleepModeOnOff, DISABLE);		//MODE OFF

		WriteEEprom(Bp_AsmMultiSchInit, 	0x5A);
	}

	for ( i = 0; i < sizeof(ST_AsmMultiSch); i++) 
		*((INT8U *)&(Sts->AsmMultiSch) + i) = ReadEEprom(Bp_AsmMultiSch+i);

	for ( i = 0; i < 2; i++)
	{
		*((INT8U *)&(Sts->MimoStandbyEnterContinueTime) + i) = ReadEEprom(Bp_MimoStandbyEnterContinueTime+i);
		*((INT8U *)&(Sts->MimoStandbyExitContinueTime) + i)  = ReadEEprom(Bp_MimoStandbyExitContinueTime+i);
	}

	Sts->CellSleepModeOnOff = ReadEEprom(Bp_CellSleepModeOnOff);

	if (Sts->AmpStandbyModeOnOff == ENABLE)
	{
		//2020-06-05 20pncr	Sts->MimoStandbyModeOnOff = DISABLE;
		Sts->AsmMultiSch.ModeOnOff = DISABLE;
	}
	if (Sts->AsmMultiSch.ModeOnOff == ENABLE)	//2020-06-05 20pncr
	{
		Sts->AmpStandbyModeOnOff = DISABLE;
	}	

		//2021-09-24
#define RSSI_HIGH_DEFAULT_SET_VAL 0xCE			//2021-09-24:11-08	-50dBm			0xE2	//-30
	if (ReadEEprom(Bp_21pncrInit) != 0x77)	//2021-09-24:11-25	//	LOAD_BACK_INIT_VAL)
	{	
		WriteEEprom(Bp_PeriodFanOnOff, DISABLE);
		for ( i = 0; i < 2; i++)
		{
			WriteEEprom(Bp_Rssi_High_Lte08_S+0, 	RSSI_HIGH_DEFAULT_SET_VAL);
			WriteEEprom(Bp_Rssi_High_Lte08_S+1, 	0x00);
			WriteEEprom(Bp_Rssi_High_Lte18_S+0, 	RSSI_HIGH_DEFAULT_SET_VAL);
			WriteEEprom(Bp_Rssi_High_Lte18_S+1, 	0x00);
			WriteEEprom(Bp_Rssi_High_3G_S+0, 		RSSI_HIGH_DEFAULT_SET_VAL);	//2021-09-24:11-25
			WriteEEprom(Bp_Rssi_High_3G_S+1, 		0x00);
			WriteEEprom(Bp_Rssi_High_Lte21_S+0, 	RSSI_HIGH_DEFAULT_SET_VAL);	//2021-09-24:11-25
			WriteEEprom(Bp_Rssi_High_Lte21_S+1, 	0x00);
			WriteEEprom(Bp_Rssi_High_Lte26_20M_S+0, RSSI_HIGH_DEFAULT_SET_VAL);
			WriteEEprom(Bp_Rssi_High_Lte26_20M_S+1, 0x00);
			WriteEEprom(Bp_Rssi_High_Lte26_10M_S+0, RSSI_HIGH_DEFAULT_SET_VAL);
			WriteEEprom(Bp_Rssi_High_Lte26_10M_S+1, 0x00);
			
			WriteEEprom(Bp_Rssi_High_Lte08_M+0, 	RSSI_HIGH_DEFAULT_SET_VAL);
			WriteEEprom(Bp_Rssi_High_Lte08_M+1, 	0x00);
			WriteEEprom(Bp_Rssi_High_Lte18_M+0, 	RSSI_HIGH_DEFAULT_SET_VAL);
			WriteEEprom(Bp_Rssi_High_Lte18_M+1, 	0x00);
			WriteEEprom(Bp_Rssi_High_3G_M+0, 		RSSI_HIGH_DEFAULT_SET_VAL);	//2021-09-24:11-25
			WriteEEprom(Bp_Rssi_High_3G_M+1, 		0x00);
			WriteEEprom(Bp_Rssi_High_Lte21_M+0, 	RSSI_HIGH_DEFAULT_SET_VAL);	//2021-09-24:11-25
			WriteEEprom(Bp_Rssi_High_Lte21_M+1, 	0x00);
			WriteEEprom(Bp_Rssi_High_Lte26_20M_M+0, RSSI_HIGH_DEFAULT_SET_VAL);
			WriteEEprom(Bp_Rssi_High_Lte26_20M_M+1, 0x00);
			WriteEEprom(Bp_Rssi_High_Lte26_10M_M+0, RSSI_HIGH_DEFAULT_SET_VAL);
			WriteEEprom(Bp_Rssi_High_Lte26_10M_M+1, 0x00);
			
			WriteEEprom(Bp_Rssi_High_ContinueTime+0, 0x02);		//2021-09-24:11-08	// 600Sec
			WriteEEprom(Bp_Rssi_High_ContinueTime+1, 0x58);
		}		
		WriteEEprom(Bp_Rssi_High_Mode, Alarm_Enable);	

		WriteEEprom(Bp_21pncrInit, 	0x77);	//2021-09-24:11-25
	}

	Sts->PeriodFanOnOff = ReadEEprom(Bp_PeriodFanOnOff);

	for ( i = 0; i < 2; i++)
	{
		*((INT8U *)&(Sts->Rssi_High_Lte08_S) + i) 		= ReadEEprom(Bp_Rssi_High_Lte08_S+i);
		*((INT8U *)&(Sts->Rssi_High_Lte18_S) + i) 		= ReadEEprom(Bp_Rssi_High_Lte18_S+i);
		*((INT8U *)&(Sts->Rssi_High_3G_S) + i) 			= ReadEEprom(Bp_Rssi_High_3G_S+i);		//2021-09-24:11-25
		*((INT8U *)&(Sts->Rssi_High_Lte21_S) + i) 		= ReadEEprom(Bp_Rssi_High_Lte21_S+i);	//2021-09-24:11-25
		*((INT8U *)&(Sts->Rssi_High_Lte26_20M_S) + i) 	= ReadEEprom(Bp_Rssi_High_Lte26_20M_S+i);
		*((INT8U *)&(Sts->Rssi_High_Lte26_10M_S) + i) 	= ReadEEprom(Bp_Rssi_High_Lte26_10M_S+i);
		*((INT8U *)&(Sts->Rssi_High_Lte08_M) + i) 		= ReadEEprom(Bp_Rssi_High_Lte08_M+i);
		*((INT8U *)&(Sts->Rssi_High_Lte18_M) + i) 		= ReadEEprom(Bp_Rssi_High_Lte18_M+i);
		*((INT8U *)&(Sts->Rssi_High_3G_M) + i) 			= ReadEEprom(Bp_Rssi_High_3G_M+i);		//2021-09-24:11-25
		*((INT8U *)&(Sts->Rssi_High_Lte21_M) + i) 		= ReadEEprom(Bp_Rssi_High_Lte21_M+i);	//2021-09-24:11-25
		*((INT8U *)&(Sts->Rssi_High_Lte26_20M_M) + i)	= ReadEEprom(Bp_Rssi_High_Lte26_20M_M+i);
		*((INT8U *)&(Sts->Rssi_High_Lte26_10M_M) + i) 	= ReadEEprom(Bp_Rssi_High_Lte26_10M_M+i);
		
		*((INT8U *)&(Sts->Rssi_High_ContinueTime) + i) 	= ReadEEprom(Bp_Rssi_High_ContinueTime+i);
	}
	Sts->Rssi_High_Mode = ReadEEprom(Bp_Rssi_High_Mode);

#if 0	//xx
		g_IRoSts->FwdAmpOffCase_WLte21_S = PauUnknown;		//2022-03-14
		g_IRoSts->FwdAmpOffCase_2G_Lte08_S = PauUnknown;	//2022-03-14
		g_IRoSts->FwdAmpOffCase_Lte18_S = PauUnknown;		//2022-03-14
		g_IRoSts->FwdAmpOffCase_Lte26_S = PauUnknown;		//2022-03-14
#endif /* NEVER */



	//2020-04-09
	fw_dbgf( D_ERR, VT_YELLOW "BootStrap Verion V%s\n" VT_END,get_version_bootstrap() );
	fw_dbgf( D_ERR, VT_YELLOW "Uboot Verion V%s\n" VT_END,get_version_uboot() );

#if 0
	//2020-06-05 TEST
	BootStrapVer = get_version_bootstrap(); 

	if (BootStrapVer == NULL) BootStrapDlFlag = TRUE;
	else 
	{
		if ( (BootStrapVer[0] == '0') && (BootStrapVer[1] == '1') && (BootStrapVer[2] == '.') && 
			 (BootStrapVer[3] == '0') && (BootStrapVer[4] == '0') && (BootStrapVer[5] == '.') && 
			 (BootStrapVer[6] == '0') && (BootStrapVer[7] == '1') ) 
			BootStrapDlFlag = FALSE;
		else
			BootStrapDlFlag = TRUE;
	}
#endif /* NEVER */

	if ( (ReadEEprom(Bp_UBootUpdateCheck1) != 0x55) || 
		 (ReadEEprom(Bp_UBootUpdateCheck2) != 0xA5) ||  
		 (ReadEEprom(Bp_UBootUpdateCheck3) != 0x5A) ||  
		 (ReadEEprom(Bp_UBootUpdateCheck4) != 0xAA) )
	{
		BootStrapDlFlag = TRUE;
		g_SysSts->Debug[0] = SET;
	}	
	else
	{
		BootStrapDlFlag = FALSE;
	}
	
	if ( BootStrapDlFlag == TRUE)
	{
		HwWatchdogEnableCnt = 0;

		while(1)
		{
			if (++HwWatchdogEnableCnt > 5)
			{
				fw_dbgfl(D_INFO, VT_RED "H/W Watchdog Enable Error Retry Over[%d]\n" VT_END, HwWatchdogEnableCnt);
				break;
			}
			
			if (ERR_SUCCESS == rsps_system_cmd( "echo heartbeat > /sys/class/leds/ds2/trigger" ))
			{
		
				fw_dbgf(D_INFO, VT_GREEN "BootStrap/U-boot File Check\n" VT_END);
				//if (BootDownload() == ERR_SUCCESS)
				if (BootFileCrcCheck() == ERR_SUCCESS)
				{
					WriteEEprom(Bp_UBootUpdateCheck1, 0x55); 
					WriteEEprom(Bp_UBootUpdateCheck2, 0xA5);  
					WriteEEprom(Bp_UBootUpdateCheck3, 0x5A);  
					WriteEEprom(Bp_UBootUpdateCheck4, 0xAA);

					fw_dbgf(D_INFO, VT_GREEN "BootStrap/U-boot Write Ok\n" VT_END);
					WriteEEprom(ResetCaseBp, FWDownReset);
					//while(1)
					{
						fw_dbgf(D_INFO, VT_GREEN "HW Watchdo Disable\n" VT_END);
						/*  HW Watchdog Disable */
						system_cmd( "echo none > /sys/class/leds/ds2/trigger" );

#ifdef NEVER
						//if (++HwResetCnt >= 60)
						if (++HwResetCnt >= 10)
						{
							fw_dbgf(D_INFO, VT_RED "HW Watchdo Disable Fail\n" VT_END);
							break;
						}

						sys_sleep(1000);
#endif /* NEVER */
					}
					
				}
				else
				{
					fw_dbgf(D_INFO, VT_RED "BootStrap/U-boot Write Fail\n" VT_END);
				}
				BootStrapDlFlag = FALSE;
				goto UBOOT_END;
			}
			else
			{
				fw_dbgfl(D_INFO, VT_RED "H/W Watchdog Enable Error\n" VT_END);
			}
		}
	}
UBOOT_END:
	BootStrapDlFlag = FALSE;
	/* Load Data : ex)EEPROM */
}
