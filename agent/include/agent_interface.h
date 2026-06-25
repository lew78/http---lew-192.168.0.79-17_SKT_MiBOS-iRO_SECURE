#ifndef _AGENT_INTERFACE_H_
#define _AGENT_INTERFACE_H_

/* ######################################## */
/* Extern Variables for Global Memory       */
/* ######################################## */
#if 1
extern system_struct             * g_SysSts;
extern ST_IROStsStr              * g_IRoSts;
extern ST_PAU_CTRL               * g_PauCtrl;
extern ST_ProtocolPtr            * g_GuiPtr;
extern ST_ProtocolPtr            * g_OduPtr;
extern ST_AmpProtocolPtr         * g_AmpPtr;
extern ST_AmpProtocolPtr         * g_AmpTempPtr;
extern ST_ODU_CTRL               * g_OduCtrl;
extern ST_ProtocolPtr            * g_AddOnRcu;
extern ST_ProtocolPtr            * g_QroRcu;
extern ST_ProtocolPtr            * g_UpNode;
#ifdef NEVER
extern ST_UpnodeBroadStr         * g_QEMHSBroadSts;
extern ST_UpnodeBroadStr         * g_QMHSBroadSts;
extern ST_UpnodeBroadStr         * g_QSHSBroadSts;
extern ST_UpnodeBroadStr         * g_QHUBBroadSts;
#endif /* NEVER */
extern ST_UpnodeBroadStr         * g_QEiMHSBroadSts;
extern ST_UpnodeBroadStr         * g_QiMHSBroadSts;
extern ST_UpnodeBroadStr         * g_QiSHSBroadSts;
extern ST_UPNODE_USEDATA         * g_UpNodeSts;
extern ST_UPNODE_DELAY           * g_UpNodeDelaySts;
extern ST_UPNODE_CASCASE_DELAY   * g_UpNodeCascaseDelaySts;
extern ST_IRO_AlmDataStr         * g_SmsDnrAlarm;
extern ST_IRO_AlmDataStr         * g_SmsDnrPreAlm;
extern ST_IRO_AlmDataStr         * g_SmsDnrAlmChange;
extern ST_SmsDnrAlarmTimer       * g_SmsDnrAlmTimer;
//2015-08-28
extern ST_SmsDnrAlarmTimer       * g_SmsDnrOccuAlmCnt;
//2016-08-17	extern ST_IRO_AlmDataStr         * g_SuppressionAlarm;
extern ST_IRO_AlmDataStr         * g_SuppressionPreAlm;
extern ST_IRO_AlmDataStr         * g_SuppressionAlmChange;
extern ST_SmsDnrAlarmTimer       * g_SuppressionAlmTimer;
extern ST_SuppressionAlmTimer    * g_SuppressionOccuAlmTimer;
extern ST_SuppressionAlmTimer    * g_SuppressionNormalTimer;
//
extern ST_TIMER                  * g_Timer;
extern ST_ModuleInform           * g_ModuleInform;
extern ST_OduModuleInform        * g_OduInform;
extern ST_ModuleInform           * g_PsuInform;
extern ST_ModuleInform           * g_PauInform;
extern ST_WaveGraph              * g_WaveSts;
extern ST_WaveGraph              * g_WaveRsps;
extern ST_ProtocolPtr            * g_QroDig;
extern ST_ProtocolPtr            * g_AddOnDig;
extern ST_SELF_DL_INFO           * g_Self_DL_Sts;
extern ST_C_DL_WATCHDOG			 * g_C_DL_WDT;
extern ST_C_DL_WATCHDOG			 * g_C_DL_WDT_ERR;
extern ST_C_DL_WATCHDOG			 * g_C_DL_WDT_DTU;
extern ST_mKeyStr			     * g_m5KeySts;
extern ST_mKeyStr			     * g_SimKeySts;
extern ST_File_List				 * g_C_DL_RCU_File_List;
extern ST_File_List				 * g_C_DL_DTU_File_List;
extern ST_File_List				 * g_C_DL_AMP_File_List;
extern ST_File_List				 * g_C_DL_PSU_File_List;
extern ST_File_List				 * g_DL_RCUZIP_File_List;
extern ST_Alarm_Log_Information  * g_AlarmLogInfo;
extern ST_IRO_AlmDataStr         * g_AlarmStatusBackup;

extern ST_File_List				 * g_UBOOTZIP_RCU_File_List;

extern ST_StatsStsStr			 * g_CurrStatsSts;
extern ST_StatsStsStr			 * g_ReportStatsSts;
extern ST_SimStatsStsStr		 * g_CurrSimStatsSts;

extern ST_IROStsStr		         * g_IRoCFnCSts;
extern ST_IROStsStr		         * g_IRoCFCSts;

extern ST_AmpProtocolPtr		 * g_PsuPtr;

extern ST_PSU_STATUS			 * g_PsuSts;
extern ST_PSU_CTRL				 * g_PsuCtrl;

extern ST_TopologeStr            * g_TopologeSts;
extern ST_TopologeBoradStr       * g_TopologeBroadSts;

extern ST_RoRing                 * g_AroRingSts; 

extern ST_SimReport              * g_SimReportSts; 
#endif /* Extern Variables for Global Memory */

/* -------------------------------------------------------------------------- */
/* Function                                                                   */
void System_Init( INT8U );
int  alloc_Memory_Root( void );
void free_Memory_Root ( void );

#endif /* _AGENT_INTERFACE_H_ */
