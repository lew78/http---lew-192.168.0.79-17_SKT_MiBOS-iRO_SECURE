#ifndef _SYSTEM_STRUCT_H_
#define _SYSTEM_STRUCT_H_

typedef struct __AmpHeader
{
	INT8U PauMSG_ID[PAU_MAX];
	INT8U Pau1stAttnRecv[PAU_MAX];
	INT8U Pau1stRecv[PAU_MAX];
	INT8U PauLinkFailCnt[PAU_MAX];
	INT8U PauLinkRecoveryCnt[PAU_MAX];
	INT8U PauPoll[PAU_MAX];

	INT32U PauTx[PAU_MAX];

	INT8U PauAttn10dBCtrlFlag;
	INT8U PauAttn0dBCtrlFlag;
	
	INT8U AmpInformationStatusRqstCnt[PAU_MAX];	

	//AmpStandBy Mode
	INT8U currAmpStandbyModeOnOff;// = Enable;
	INT8U AmdStandbyModeStep;// = AMP_STANDBY_MODE_INIT_CHECK;
	INT8U AmdStandbyModeCnt;// = 0;
	INT8U AmdStandbyAmpOnOffBp[PAU_MAX];	//2016-05-30	RVS AmpStandby// = {Disable, Disable, Disable, Disable, Disable, Disable};
	INT8U AmdStandbyAmpEnter[PAU_MAX];	//2016-05-30	RVS AmpStandby// = {Disable, Disable, Disable, Disable, Disable, Disable};
	INT8U AmpStandbyModeRvsAmpBpVal[PAU_PATH_INX_MAX];
	ST_AmpStandbyModePath currAmpStandbyModePath;//[2] = {Disable, Disable};
	INT8U AmdStandbyModeFirstCnt;// = 0;
	INT8U AmpStandbyModeCurrAlarm[PAU_MAX];	//2016-05-30	RVS AmpStandby
	INT8U CurAmpStandbyModeTime;			//2016-07-03
	INT8U AmpStandbyModeOneTimeEnterFlag; 	//2016-07-03
	INT8U AmpStandbyModeSumAlmCnt; 			//2016-08-27
#if 1	//2019-05-26 AMP,Mimo Standby mode
	INT8U AmpStandbyModeEmergencyClearFirstChkFlag[PAU_MAX];
	INT8U AmpStandbyModeEmergencyClearPwrChkCnt[PAU_MAX];
	INT16U AmpStandbyModeEmergencyClearPwrAvgCnt[PAU_MAX];
	float AmpStandbyModeEmergencyClearPwrAvgVal[PAU_MAX];
	INT8U AmpStandbyModeEmergencyClearPwrAvg[PAU_MAX][2];
	INT16U AmpStandbyModeEmergencyClearAvgPwr[PAU_MAX];
	INT8U MimoStandbyModeTplAttn[PAU_MAX];
	INT8U AmpStandbyModeTplAttn[PAU_MAX];
	INT8U MimoStandbyModeEmergencyClearTplAtt[PAU_MAX];
	INT8U AmpStandbyModeEmergencyClearTplAtt;
	INT8U AmpStandbyModeEmergencyClearTplAttCnt;
	INT8U MimoStandbyModeEmergencyClearTplAttCnt[PAU_MAX];
	INT8U AmpStandbyModeEmergencyClearTpl20dBAttChk[PAU_MAX];
	INT8U AmpStandbyModeEmergencyAlmChkFlag;

	INT8U AmpStandbyModeEnterFlag[PAU_MAX];	
#endif


#if 1 //2020-04-16 20pncr
	INT16U MimoStandbyModeAvgPwr[PAU_MAX];
	INT16U MimoStandbyModeAvgPwrCnt[PAU_MAX];

	//Cell Sleep Mode
	INT8U  ServiceNode[PAU_MAX];
	INT8U  CurrCellSleepModeOnOff[PAU_MAX];
	INT8U  CellSleepModeEnter[PAU_MAX];
	INT8U  CellSleepModeStep[PAU_MAX];
	INT8U  CellSleepModeAmpOnCnt[PAU_MAX];		//2020-06-05 20pncr

	//AmpStandby Mode Scheduling 
#if 0	//2020-06-05 20pncr
	INT8U  AsmSchModeStep;

	//INT8U  AsmSchModeFirstChkFlag[PAU_MAX];
	INT16U AsmSchModeAvgPwr[PAU_MAX];	//Final Avg Val
	float  AsmSchModePwrAvgVal[PAU_MAX];
	INT8U  AsmSchModePwrAvg[PAU_MAX][2];
	INT16U AsmSchModeAvgCnt[PAU_MAX];
#endif
	INT32U AsmTomorrowTime;
	INT32U YesterdayTime;
	INT8U  CurrWeek;
	//INT8U  CurrNextRunTime;			//AsmSchModeOneTimeEnterFlag -> Re Control 

#if 0	//2020-06-05 20pncr
	INT8U AsmSchModeEmergencyClearTplAtt;
	INT8U AsmSchModeEmergencyClearTplAttCnt;
	INT8U AsmScModeEmergencyAlmChkFlag;

	
	INT8U AsmSchModeTplAttn[PAU_MAX];
	INT8U AsmSchModeEmergencyClearTpl20dBAttChk[PAU_MAX];
	INT8U AsmSchModeEnterFlag[PAU_MAX];	
	
	INT8U CurAsmSchModeTime;
	INT8U AsmSchModeOneTimeEnterFlag; 		//Mode Enter -> Alaarm or .... Exit Check
	INT8U AsmSchModeFirstCnt;
	INT8U AsmSchModeSumAlmCnt; 
#endif
	INT8U TplAttCtrlSetFlag[PAU_MAX];
#endif /* NEVER */


	
	//Battey Mode
	INT8U BattExtModeStep;// = BATT_AC_ALM_CHECK;

	INT8U BattExtAmpOnOffBp[PAU_MAX];// = {Disable, Disable, Disable, Disable, Disable, Disable};
	INT8U BattExtAttnBp[PAU_MAX];
	INT8U BattExtRefTplAttn[PAU_MAX];// = {0, 0, 0, 0, 0, 0};
	
	INT16U BattExtTimeCnt;// = 0;
	INT8U BandSelAmpEnter[PAU_PATH_INX_MAX];	//2016-11-25

	//INT16U ExpioAlarmCnt[5];// = {0,};
	INT8U AcAlarm;// = Normal;
	INT16U AcAlarmCnt;//= 150;		//5Sec		
	INT16U ExpioAlarmCnt[30];		//2016-07-06

	//2014-07-22
	INT8U  BatteryInsert;// = Normal;
	INT16U BattertInsertCnt;

	//Mimo StandBy Mode
	INT8U MimoStandbyModeLte08Step;// = MIMO_STANDBY_MODE_INIT_CHECK;
	INT8U MimoStandbyModeLte18Step;// = MIMO_STANDBY_MODE_INIT_CHECK;
	INT8U MimoStandbyModeLte21Step;// = MIMO_STANDBY_MODE_INIT_CHECK;
	INT8U MimoStandbyModeLte26Step;// = MIMO_STANDBY_MODE_INIT_CHECK;

	INT16U MimoStandbyModeTimeCnt_Lte08;		//2020-05-06 20pncr		INT8U MimoStandbyModeTimeCnt_Lte08;// = 0;
	INT16U MimoStandbyModeTimeCnt_Lte18;		//2020-05-06 20pncr		INT8U MimoStandbyModeTimeCnt_Lte18;// = 0;
	INT16U MimoStandbyModeTimeCnt_Lte21;		//2020-05-06 20pncr		INT8U MimoStandbyModeTimeCnt_Lte21;// = 0;
	INT16U MimoStandbyModeTimeCnt_Lte26;		//2020-05-06 20pncr		INT8U MimoStandbyModeTimeCnt_Lte26;// = 0;

	INT16U MimoStandbyModeAmpOnCnt_Lte08;		//2020-05-06 20pncr		INT8U MimoStandbyModeAmpOnCnt_Lte08;		//2017-03-28 MimoStandby
	INT16U MimoStandbyModeAmpOnCnt_Lte18;		//2020-05-06 20pncr		INT8U MimoStandbyModeAmpOnCnt_Lte18;		//2017-03-28 MimoStandby
	INT16U MimoStandbyModeAmpOnCnt_Lte21;		//2020-05-06 20pncr		INT8U MimoStandbyModeAmpOnCnt_Lte21;		//2017-03-28 MimoStandby
	INT16U MimoStandbyModeAmpOnCnt_Lte26;		//2020-05-06 20pncr		INT8U MimoStandbyModeAmpOnCnt_Lte26;		//2017-03-28 MimoStandby

	INT8U currMimoStandbyModeOnOff;// = Enable;

	INT8U SleepModeCheck;// = Disable;	

	INT8U MimoStandbyModeEndFlag[PAU_MAX];// = FALSE;
	INT8U MimoStandbyAmpEnter[PAU_MAX];
	
	//TPL
	INT8U TPL_StartFlag[PAU_MAX];
	INT8U PauComCheckCnt[PAU_MAX];
	INT8U TPLCheckFalg[PAU_MAX];
	INT8U TPLRefAttn[PAU_MAX];
	INT8U TPL_DecStep[PAU_MAX];
	
#if 1	//2019-05-26 AMP,Mimo Standby mode
	INT8U AlcTplAttn[PAU_MAX];		
	INT8U CurTplAttn[PAU_MAX];		
#endif /* NEVER */


	//Amp OnOff
	INT8U PauUnUseFlag[PAU_PATH_INX_MAX];

	//DL Switch
	INT8U DL_SW_Cnt_Lte08;//  = 0;		
	INT8U DL_SW_Cnt_Lte18;// = 0;			
	INT8U CurrDeviceAlarm_Lte08;//  = 0xFF;	
	INT8U CurrDeviceAlarm_Lte18;// = 0xFF;	

	INT8U DL_SW_Step_Lte08;// = 0;		//2013-11-11
	INT8U DL_SW_Step_Lte18;// = 0;		//2013-11-11


	
	INT8U DL_SW_Cnt_WLte21;//  = 0;		
	INT8U DL_SW_Cnt_Lte26;// = 0;			
	INT8U CurrDeviceAlarm_WLte21;//  = 0xFF;	
	INT8U CurrDeviceAlarm_Lte26;// = 0xFF;	

	INT8U DL_SW_Step_WLte21;// = 0;		//2013-11-11
	INT8U DL_SW_Step_Lte26;// = 0;		//2013-11-11

	INT8U FA_3G_Step;// = 0;		//2013-11-11

	INT8U DL_SW_UserCtrlVal_Lte08;
	INT8U DL_SW_UserCtrlVal_Lte18;
	INT8U DL_SW_UserCtrlVal_WLte21;
	INT8U DL_SW_UserCtrlVal_Lte26;

	INT8U DL_SW_SisoAmpOffCnt_Lte08;
	INT8U DL_SW_SisoAmpOffCnt_Lte18;
	INT8U DL_SW_SisoAmpOffCnt_WLte21;
	INT8U DL_SW_SisoAmpOffCnt_Lte26;


	//Rvs Switch
	INT8U UL_SW_Cnt_WLte21;//  = 0;		
	INT8U CurrRvsAmp_WLte21;//  = 0xFF;	

	INT8U UL_SW_Step_WLte21;// = 0;		

//2016-08-04	INT8U UL_SW_UserCtrlVal_WLte21;// = 0;		


	//Auto Shutdown
	INT8U PauSdOnOff[PAU_MAX];

	ST_AMP_THRESHOLD_FLAG	CurAmpThresholdFlag[PAU_MAX];
	ST_AMP_TRXPATH_FLAG		CurAmpTRxPathFlag[PAU_MAX];

#ifdef NEVER
	ST_APD_AMP_THRESHOLD_FLAG	CurApdAmpThresholdFlag[PAU_MAX];	//2016-05-24	
	ST_APD_AMP_TRXPATH_FLAG		CurApdAmpTRxPathFlag[PAU_MAX];		//2016-05-24	
	ST_AMP_APD_FLAG				CurAmpApdFlag[PAU_MAX];				//2016-05-24	
#endif /* NEVER */

	INT8U  GreenModeOnOff[PAU_MAX];

	INT8U CW0OnOff_Lte21_S;						// 0x2315	0x00: On, 0x01: Off				
	INT8U CW0OnOff_Lte21_M;						// 0x2316	0x00: On, 0x01: Off		

	//Dpd Alarm Count
	INT16U DpdFbAlarmCnt[PAU_MAX];
	INT16U DpdFbNormalCnt[PAU_MAX];
	INT16U DpdFb1HourCnt[PAU_MAX];
	INT8U  DpdFbFirstAlmCheckFlag[PAU_MAX];
	INT8U  DpdFbAlarm[PAU_MAX];

	INT16U DpdErrAlarmCnt[PAU_MAX];
	INT16U DpdErrNormalCnt[PAU_MAX];
	INT16U DpdErr1HourCnt[PAU_MAX];
	INT8U  DpdErrFirstAlmCheckFlag[PAU_MAX];
	INT8U  DpdErrAlarm[PAU_MAX];

	INT8U  PauRealAmpOnOff[PAU_MAX];

	INT8U  DpdFbAlarmStep[PAU_MAX];
	INT8U  DpdErrAlarmStep[PAU_MAX];

	//Fwd Low Alarm Check Cnt
	INT8U FwdLowAlarmCnt[PAU_MAX];
	INT8U OutPwrLowLmtAlarmCnt[PAU_MAX];		//2016-07-01
	INT8U TplCurrentAlarm[PAU_MAX];		//2016-07-01
	//Rvs Spurious PayLoadOnOff
	INT16S CurrRvsDigPwr[PAYLOAD_PATH_MAX];
	INT16S RvsDigPwrPayloadOffRefVal[PAYLOAD_PATH_MAX];
	INT16U RvsDigPwrOffCnt[PAYLOAD_PATH_MAX];
	INT16U RvsDigPwrOnCnt[PAYLOAD_PATH_MAX];
	INT8U  RvsDigPwrPayLoadOffFlag[PAYLOAD_PATH_MAX];
	
	INT8U  CurrRvsSpuriousPayLoadOnOff;

	INT8U currRvsSpuriousAlm;// = Normal;				//2018-05-29 2018 PNCR		//2018-04-18 Rvs Spurios Suppersion
	INT8U RvsSpuriousAlmCnt;// = 0;						//2018-05-29 2018 PNCR		//2018-04-18 Rvs Spurios Suppersion
	INT8U RvsSpuriousAlmStart;// = FALSE;				//2018-05-29 2018 PNCR		//2018-04-18 Rvs Spurios Suppersion
	INT16U RvsSpuriousSuppression120MinAlmCnt;// = 0;	//2018-05-29 2018 PNCR		//2018-04-18 Rvs Spurios Suppersion
	INT16U RvsSpuriousSuppression30MinNorCnt;// = 0;	//2018-05-29 2018 PNCR		//2018-04-18 Rvs Spurios Suppersion



	//UDA Reset
	INT8U AutoResetCheckCnt;
	ST_AutoResetMode AutoResetMode[AUTO_RESET_TYPE_CNT];

	ST_PauAutoOffMode PauAutoOffMode[PAU_AUTO_MODE_CNT];

	INT8U CurrPayloadAmpOff[PAYLOAD_PATH_MAX];

	//INT8U  RealRvsLocalAlarm[PAU_MAX];

	INT8U RvsAmpEepromOnOffCheck[PAU_MAX];	//2016-05-30	RVS AmpStandby

	INT8U FwApplyCmdRecvFlag[C_DL_TOTAL_MDL_INX_MAX];	//2016-08-17	PAU_MAX];

	INT8U AmpDiffStsChkCnt[PAU_MAX];

	//Inventory Ctrl
	INT32U RxTimeOutVal[PAU_MAX];

	INT8U InventoryCtrlFlag[PAU_MAX];
	INT8U MdlCtrlFlag[PAU_MAX];

	INT8U FwdAmpOffCase[PAU_MAX];			//2016-12-06

	INT8U AttInitCtrlChk[PAU_MAX];		//2018-11-05 WaveAmp issue Att
	INT8U AttInitBackupChk[PAU_MAX];	//2018-11-05 WaveAmp issue Att
} __attribute__((packed)) ST_AmpHeader;

typedef union __DownLoadTime
{
	INT32U Data;
	struct {
		/////////////////////////////////////////////////////////////////
		// 0
		INT8U Pau_WLte21_Siso					:1;	
		INT8U Pau_2G_Lte08_Siso					:1;	
		INT8U Pau_Lte18_Siso					:1;	
		INT8U Pau_Lte26_Siso					:1;	

		INT8U Pau_WLte21_Mimo					:1;	
		INT8U Pau_Lte08_Mimo					:1;	
		INT8U Pau_Lte18_Mimo					:1;	
		INT8U Pau_Lte26_Mimo					:1;	
		/////////////////////////////////////////////////////////////////
		// 1
		INT8U Psu								:1; 
		INT8U Dtu_Siso							:1;	
		INT8U Dtu_Mimo							:1; 
	};
} __attribute__((packed)) ST_DownLoadTime;


typedef struct __Download
{
	//INT8U 	DownloadFlag;
	ST_DownLoadTime DownloadFlag;
	INT32U 	DownloadTimer;

	//INT8U   MdlDNSubID[3];

	INT8U	RCUZIP_Download[C_DL_TOTAL_MDL_INX_MAX];
//	INT8U   InternalDownLoadStep;
	INT8U   InternalDownLoadStep_AmpSiso;
	INT8U   InternalDownLoadStep_AmpMimo;
	INT8U   InternalDownLoadStep_DtuSiso;
	INT8U   InternalDownLoadStep_DtuMimo;
	INT8U   InternalDownLoadStep_PSU;

	INT8U FirstRoIndex;
	INT8U FwUpdateRestart;
	INT8U StandByMode;

	INT8U DtuDLRetryCnt;
} __attribute__((packed)) ST_Download;

#if 0




typedef struct __OduModuleInform
{
	INT8U Kind;
	INT8U Type[2];
	INT8U Supplier;
	INT8U Manufacture;

	INT8U SW_Verion;
	INT8U SerialNo[4];

	INT8U Manufacture_Date[3];
	INT8U ERP_Code[15];
	INT8U Manufacture_Mode[4];

	INT8U SfpMain_Kind;
	INT8U SfpMain_Type[2];
	INT8U SfpMain_Supplier;
	INT8U SfpMain_Manufacture;

	INT8U SfpMain_SW_Verion;
	INT8U SfpMain_SerialNo[4];

	INT8U SfpMain_Manufacture_Date[3];
	INT8U SfpMain_ERP_Code[15];
	INT8U SfpMain_Manufacture_Mode[4];

	INT8U SfpExt_Kind;
	INT8U SfpExt_Type[2];
	INT8U SfpExt_Supplier;
	INT8U SfpExt_Manufacture;

	INT8U SfpExt_SW_Verion;
	INT8U SfpExt_SerialNo[4];

	INT8U SfpExt_Manufacture_Date[3];
	INT8U SfpExt_ERP_Code[15];
	INT8U SfpExt_Manufacture_Mode[4];
	
} __attribute__((packed)) ST_OduModuleInform;
#endif

typedef struct __Shutdown
{
	INT8U SdStep_DigBD;// = 0;
	INT8U SdCheckTime_DigBD;// = 20;
	INT8U SdWaitCnt_DigBD;// = 0;

	INT8U SdStep_PD;// = 0;
	INT8U SdCheckTime_PD;// = 20;
	INT8U SdWaitCnt_PD;// = 0;

	//2017-01-24 tnl
	INT8U SdStep_Amp[PAU_MAX];
	INT8U SdCheckTime_Amp[PAU_MAX];
	INT8U SdWaitCnt_Amp[PAU_MAX];
	//2017-03-08
	INT8U SdStep_DeviceFail[PAU_MAX];
	INT8U SdCheckTime_DeviceFail[PAU_MAX];
	INT8U SdWaitCnt_DeviceFail[PAU_MAX];
	
} __attribute__((packed)) ST_Shutdown;

typedef struct __Delay
{
	INT8U RoDelaySetFlag;// = 0;			//RO에서 설정한 Flag 상위로 Delay 요청
	INT8U RoDelayOduSetFlag;// = 0;		//RO에서 ODU로 Delay 설정 Flag

	INT8U AutoDelayCheckFlag;// = 0;		//1시간 마다 상위에서 내려온 데이터 인지 체크 

	INT16U DelaySet_Path;// = 0x0000; 
	INT16U DelayMeasureUpdate_Path;// = 0x0000; 				//2013-01-25	해당 Path Delay Update할 Flag
	INT16U AutoDelaySet_Path;// = 0x0000; 

	INT8U  AutoDelaySetRetryCnt;// = 0;
	INT8U  AutoDelaySetRetryFlag;// = 0;

	INT8U DelayUpNodeCascasdeRecvFlag;// = FALSE;		//Delay 측정시 상위에서 받은 Mhs,Shs Link Delay Data Flag	, 3개사 혼합 사용시 
	INT8U DelayRoCascasdeRecvFlag;// = FALSE;			//Delay 측정시 상위에서 받은 Ro Link Delay Data Flag 		, 3개사 혼합 사용시

	INT8U AutoDelaySetStep;// = AUTO_DELAY_UP_NODOE_COM_CHECK;

	INT8U DelaySetOnOffFlag;// = FALSE;
	INT8U DelayValRecvFlag;// = FALSE;				//상위 Node에서 Delay 측정값 받았는지 체크 


#ifdef NEVER
	INT8U AutoFwdFPGADelaySet_Lte21_S[2]; 		
	INT8U AutoFwdFPGADelaySet_Lte21_M[2];	

	INT8U AutoRvsFPGADelaySet_Lte21_S[2]; 		
	INT8U AutoRvsFPGADelaySet_Lte21_M[2];	


	INT8U AutoFPGADelaySetCnt_Lte21_S;	
	INT8U AutoFPGADelaySetCnt_Lte21_M;	
#endif /* NEVER */

	//2016-07-28
	INT8U AutoFwdFPGADelaySet[PAU_PATH_INX_MAX][2]; 		
	INT8U AutoRvsFPGADelaySet[PAU_PATH_INX_MAX][2]; 		
	INT8U AutoFPGADelaySetCnt[PAU_PATH_INX_MAX];	
	//
	
	INT16U AutoDelaySetWaitCnt;

	INT8U DelayMeasuredValue1ST_Lte21[2];			// 0x2021	범위:0~1200=0~120us /0.1usec	
	INT8U DelayMeasuredValue1ST_Lte21_M[2];			// AUTO Delay 계산 위해서.

	INT8U DelayMeasuredValue2ND_Lte21[2];			// 0x2021	범위:0~1200=0~120us /0.1usec	
	INT8U DelayMeasuredValue2ND_Lte21_M[2];			// AUTO Delay 계산 위해서.

	INT8U Delay600uSFlag_Lte21;
	INT8U Delay600uSFlag_Lte21_M;
	
	INT8U 	DelayAlmChkCnt[PAU_PATH_INX_MAX];
	INT16U 	DelaySetAutoCnt[PAU_PATH_INX_MAX];
	INT16U 	DelaySetAutoLmt;
	INT16U 	DelaySetAutoLmtCnt;
	
} __attribute__((packed)) ST_Delay;

typedef struct __RvsSelfTest
{
	INT8U RvsSelfTestOnOff;// = Disable;
	INT8U RvsSelfTestCnt;// = 0;
	INT8U RvsSelfTestStep;// = 0;
	INT8U CurrRvsSelfTestOnOff;// = Disable;
	INT8U  RvsSelfTestOkFlag[PAU_PATH_INX_MAX];// = {FALSE, FALSE, FALSE, FALSE, FALSE, FALSE};


	INT8U  LowGainFlag[PAU_PATH_INX_MAX];// = {FALSE, FALSE, FALSE, FALSE, FALSE, FALSE};			//2016-06-20
	INT8U  LinkFailFlag[PAU_PATH_INX_MAX];// = {FALSE, FALSE, FALSE, FALSE, FALSE, FALSE};			//2016-06-20
	INT8U  CwFailFlag[PAU_PATH_INX_MAX];// = {FALSE, FALSE, FALSE, FALSE, FALSE, FALSE};				//2016-06-20
	
} __attribute__((packed)) ST_RvsSelfTest;



typedef struct __CW
{
	INT32U CWOnCnt[CW_RVS_MAX];
	
	INT8U CWOnOffFlag[CW_RVS_MAX];
	INT8U CWOnOffVal[CW_RVS_MAX];  
	INT8U CWOffSendFlag;// = FALSE;
	
	INT8U CWOnOffChk[CW_RVS_MAX];  		// CW On시 Wcdma,Lte2.1G/ Cdma,Lte0.8G On 구분 
} __attribute__((packed)) ST_CW;

typedef struct __ODU
{
	//Inventory
	INT8U InventoryFirstRecvFlag[NODE_ODU_MAX];// = FALSE;
//2015-04-06	INT8U InventoryCnt;// = 0;

	
	INT8U AutoIDFrameIDSetFlag;// = FALSE;
	INT8U AutoIDFrameIDSet[3];

	INT8U Odu_FirstRecive[DTU_MAX];// = FALSE;

	//INT8U OduSerLinkFail;// = Normal;
	INT8U OduLinkFail[NODE_ODU_MAX];// = Normal;


	INT8U ODUCommLinkFailCnt[NODE_ODU_MAX];


	INT8U QroPsuResetFlag;// = FALSE;
	INT8U QroPsuResetOduSendFlag;// = FALSE;
	INT8U QroPsuResetCnt;// = 0;

	INT8U IDSetStep;// = RCU_ID_SERIAL_SEND;
	INT8U OduSerFirstRecvFlag;// = FALSE;
	INT8U OduEthFirstRecvFlag;// = FALSE;

	INT8U UpNodeAutoIDSetFlag;// = FALSE;
	INT8U UpNodeAutoIDSetCnt;// = 0;

	INT8U IpConflictCheckIP[4];

	ST_SectorModeUse 		OduSectorModeUse;		// 0x026F	3:Sector1, 4:Sector2
	ST_AddOnSectorModeUse 	OduAddOnSectorModeUse;	// 0x1E14	0:Sector1, 1:Sector2

	INT8U CurrSfpInsertMain;// = 0xFF;
	INT8U CurrSfpInsertExt0;// = 0xFF;
	INT8U CurrSfpInsertExt1;// = 0xFF;

	INT8U ODUCommTx[NODE_ODU_MAX];// = FALSE;
	INT8U ODUSendCnt[NODE_ODU_MAX];// = FALSE;		//2017-03-01

	INT8U FpgaFrameIDCnt;// = 0;

	INT8U QroInitIdSetSetp;// = QRO_ID_INIT_SET_DEFAULT_IP_SET;

	INT8U QroIdSetSetp;// = QRO_ID_SET_NOT_USE;
	INT8U QroAutoIdSetSetp;// = QRO_ID_SET_NOT_USE;
	INT8U QroAutoIdSetErrorFlag;// = QRO_ID_SET_NOT_USE;

	INT8U IpConflictCheckCnt;// = 0;
	INT8U IpConflictCheck;// = 0xFF;	//
	INT8U FramIDCheckCnt;// = 0;
	INT8U ArpCheckCnt;// = 0;
	INT8U RoIdInx;// = 0;

	INT16U OptStsCheckCnt;//= 0;

	INT8U OduSerCommCheckCnt;// = 0;
	INT8U OduEthCommCheckCnt;//= 0;
	
	INT8U ODUEthCommLinkFailCnt;// = 0;

	INT8U TS2ReturnOnOffCnt;// = 0;

	INT8U DefaultFwdPathSelFlag;// = TRUE;
	INT8U CurrDigitalSleepModeOnOff;// = 0xFF;

	INT8U PauAttnCheckCnt;
	INT8U PauAttn10dBCtrlFlag;
	INT8U PauAttn0dBCtrlFlag;

#if 0
	ST_FwdDigIndex1Byte    AmpStsTx0TplAttn;	// 0xAC34		// Digital				
	INT8U FwdOutAttn_3G;
	INT8U FwdOutAttn_Lte4th_S;
	INT8U FwdOutAttn_Lte4th_M;
	INT8U FwdOutAttn_Lte21_S;
	INT8U FwdOutAttn_Lte21_M;
	INT8U FwdOutAttn_3G_M;
#endif

	INT8U CurrWaveType;
	
	INT8U WaveDataStep;
	INT8U WaveDataFlag;
	INT8U WaveDataType;
	INT8U WaveDataBlockID;
	INT8U WaveDatSubID[3];
	INT8U WaveDataDstIp[4];
	INT8U WaveDataNodePacket;


	INT8U SdStep_ID;// = 0;
	INT8U SdCheckTime_ID;// = 20;
	INT8U SdWaitCnt_ID;// = 0;

	INT8U FA_3G[4];								// 0x096E	Bit 


	ST_PayLoadOff PayloadOnOff;

	INT8U CurrOpticChangeOverOnOff;

	INT8U CurrWcdmaRvsPathSel;
	INT8U OduSendCnt;		//2015-04-06
	INT32U OduRxTimeOutVal[COMM_MAX];//2015-04-06


	INT8U Lte08FwdPathSel;
	INT8U Lte18FwdPathSel;
	INT8U Lte21FwdPathSel;
	INT8U Lte26FwdPathSel;

	INT8U MdlCtrlFlag[COMM_MAX];


	INT16U TestPatternOnOffCnt;

	INT16U OduWaitCnt;

	//RO Missmatch
	ST_TypeMissMatch TypeMissmatch[DTU_MAX];	//2017-04-24 TypeMissmatch
	INT8U TypeMissmatchAlarmCnt;				//2017-04-24 TypeMissmatch
	INT8U TypeMissmatchNormalCnt;				//2017-04-24 TypeMissmatch

	INT8U TypeMissmatchTotalAlarmCnt;			//2017-04-24 TypeMissmatch
	INT8U TypeMissmatchTotalNormalCnt;			//2017-04-24 TypeMissmatch
	
} __attribute__((packed)) ST_ODU;


typedef struct __SECTOR
{
#ifdef NEVER	//2016-10-25
	INT8U SectorMode_3G;			//Sector Mode Data 값, 
	//INT8U SectorMode_LteA;			//Sector Mode Data 값, 
	//INT8U SectorMode_Lte;			//Sector Mode Data 값, 

	//INT8U CurrSectorMode_LteA;	//이전값.
	//INT8U CurrSectorMode_Lte;	//이전값.

	//INT8U AddOnSectorMode_3G;			//Sector Mode Data 값, 
	INT8U AddOnSectorMode_Lte21;		//Sector Mode Data 값, 
	INT8U AddOnSectorMode_Lte4th;		//Sector Mode Data 값, 

	INT8U CurrAddOnSectorMode_Lte21;	//이전값.
	INT8U CurrAddOnSectorMode_Lte4th;	//이전값.

	//INT8U SectorModeLteStep;// = SEC_LTE_NO_CHECK;		//2013_03_28
	//INT8U SectorModeLteAStep;// = SEC_LTE_NO_CHECK;		//2013_03_28
	INT8U SectorMode3GStep;// = SEC_EXT3G_NO_CHECK;
	INT8U SectorMode3GUpNodeStep;// = SEC_EXT3G_AMP_USE_CHECK;
	

	INT8U SectorModeUserCtrl_3G;// = FALSE;			//사용자 제어시
	//INT8U SectorModeUserCtrl_LteA;// = FALSE;		//사용자 제어시
	//INT8U SectorModeUserCtrl_Lte;// = FALSE;			//사용자 제어시
#endif /* NEVER */

	INT8U InventoryCtrlFlag;// = FALSE;
} __attribute__((packed)) ST_SECTOR;

typedef struct __IPStr
{
	INT8U IpAddr[4];
} __attribute__((packed)) ST_IPStr;

typedef struct __OwnIPSubStr
{
	INT8U IpAddr[4];
	INT8U SubnetAddr[4];
	INT8U GatewayAddr[4];
	INT8U MacAddr[6];
	//INT16U Port;			
} __attribute__((packed)) ST_OwnIPSubStr;

typedef struct __IPRoMainStr
{
	ST_IPStr 		QEMHSIp;	
	ST_IPStr 		QMHSIp;	
	ST_IPStr 		QSHS_HUBIp[QSHS_QHUB_MAX];	
	ST_IPStr 		QROIp;	
	ST_IPStr 		ODUIp[DTU_MAX];	
	
	ST_IPStr 		AddOnQEMHSIp;	
	ST_IPStr 		AddOnQMHSIp;	
	ST_IPStr 		AddOnQSHS_HUBIp[QSHS_QHUB_MAX];	
	ST_IPStr 		AddOnQROIp;	
	ST_IPStr 		AddOnODUIp;	
	
	ST_IPStr 		UpperNodeIp;	//RO 위 상위 Node IP, Alive Message 전송
	ST_IPStr 		EtcUnitIp;		//다른 장비 조회 및 전송 IP
	
	ST_IPStr 		BroadCastIp;	
	ST_OwnIPSubStr 	OwnIp;			//RO 자신
	INT16U			GroupPort;		//RO 자신

	ST_IPStr 		BroadcastIp;	
} __attribute__((packed)) ST_IPRoMainStr;

typedef struct __FrontLed
{
	INT8U LEDStatus[LED_SelMax];// = {0,};
	INT8U BlinkFlag;//= FALSE;
} __attribute__((packed)) ST_FrontLed;

typedef struct __ALARM
{
	INT8U LimitAlarmCnt[50];

	
	INT8U OptErrorFlag;// = FALSE;
	INT8U OptErrorCnt;// = 0;

	INT8U PwrErrorFlag;// = FALSE;
	INT8U PwrErrorCnt;// = 0;

	INT8U LinkFailCause;// = LINK_FAIL_CAUSE_ETC;


	INT8U chkDnrAlarmReport;// = 0;

	INT8U chkReport;// = RESET;
	INT8U AlarmFirstCheckFlag;// = FALSE;	

	INT8U FirstAlarmReportFlag;// = TRUE;
	INT8U AlarmCheckRetryCnt[ALM_TYPE_INX_MAX];//	 = 0;
	INT8U ResetAlarmFlag;// = FALSE;

	INT8U ResetCause;	//eeprom

	INT8U BatteryFailStep;	//BATT_CHARGE_ENABLE_CTRL
	INT16U BatteryFailCnt;
	
	INT8U BatteryInsertStep;	
	INT8U BatteryInsertCnt;	

	INT8U SDDigitalBDAlarm;
	INT8U SDPDAlarm;

	INT8U UpNodeCtrlLogFlag;

	INT8U FanAlmPayloadStep[DTU_MAX];

	INT16U FanAlmPayloadAlmCnt[DTU_MAX];
	INT16U FanAlmPayloadNormalCnt[DTU_MAX];

	INT8U FanAlmPayloadLte21Bp[DTU_MAX];
	INT8U FanAlmPayloadLte26_10MBp[DTU_MAX];
	INT8U FanAlmPayloadLte26_20MBp[DTU_MAX];

	
} __attribute__((packed)) ST_ALARM;

typedef struct __Broadcast
{
#ifdef NEVER	//2016-07-28
	INT8U BroadcastFirstRecvFlag_QEMHS;// = FALSE;
	INT8U BroadcastFirstRecvFlag_QMHS;// = FALSE;
	INT8U BroadcastFirstRecvFlag_QSHS[QSHS_QHUB_MAX];
	INT8U BroadcastFirstRecvFlag_QHUB[QSHS_QHUB_MAX];

	INT8U BroadcastFirstRecvUpNodeFlag_QEMHS;// = FALSE;				//V1.6.00 2013-04-18, 상위 정보 Link Fail시 유지 			
	INT8U BroadcastFirstRecvUpNodeFlag_QMHS;// = FALSE;					//V1.6.00 2013-04-18, 상위 정보 Link Fail시 유지 
	INT8U BroadcastFirstRecvUpNodeFlag_QSHS[QSHS_QHUB_MAX];		//V1.6.00 2013-04-18, 상위 정보 Link Fail시 유지 
	INT8U BroadcastFirstRecvUpNodeFlag_QHUB[QSHS_QHUB_MAX];		
#endif /* NEVER */

	INT8U BroadcastTimeRecvFlag;// = FALSE;		//Broadcast 시간 정보 받았는지 체크
	INT8U ValidBroadcastTimeRecvFlag;// = FALSE;		//Broadcast 시간 정보 받았는지 체크

	INT8U AddOnBroadcastFirstRecvFlag_QEMHS;// = FALSE;
	INT8U AddOnBroadcastFirstRecvFlag_QMHS;// = FALSE;
	INT8U AddOnBroadcastFirstRecvFlag_QSHS[QSHS_QHUB_MAX];
	INT8U AddOnBroadcastFirstRecvFlag_QHUB[QSHS_QHUB_MAX];

	INT8U AddOnBroadcastFirstRecvUpNodeFlag_QEMHS;// = FALSE;				//V1.6.00 2013-04-18, 상위 정보 Link Fail시 유지 			
	INT8U AddOnBroadcastFirstRecvUpNodeFlag_QMHS;// = FALSE;					//V1.6.00 2013-04-18, 상위 정보 Link Fail시 유지 
	INT8U AddOnBroadcastFirstRecvUpNodeFlag_QSHS[QSHS_QHUB_MAX];		//V1.6.00 2013-04-18, 상위 정보 Link Fail시 유지 
	INT8U AddOnBroadcastFirstRecvUpNodeFlag_QHUB[QSHS_QHUB_MAX];		

	INT8U FaOffFlag_2G;// = FALSE;
	INT8U FaOffFlag_3G;// = FALSE;

	INT8U FwUpDateTimeRecvFlag;// = FALSE;		//Broadcast 시간 정보 받았는지 체크
	INT8U TopNodeVersionRecvFlag;


	INT8U BroadcastDtuCnt_QMHS;
	INT8U BroadcastDtuFirstFlag_QMHS;

	INT8U BroadcastRptType_iMHS;	//2017-04-24 TypeMissmatch
	INT8U BroadcastRptType_iSHS[QSHS_QHUB_MAX];	//2017-06-01 TypeMissmatch
	
} __attribute__((packed)) ST_Broadcast;

typedef struct __VFD
{
	INT8U FirstPrintf;// = FALSE;
	INT8U InitDisplayFlag;// = 0;	
	
	INT8U StsConnectCheck;// = FALSE;					//Status Connect Check
	INT32U TimerStsConnectCheck;// = 0;				//Status Connect Check Timer
	INT32U TimerStsConnectLmt;// = Time1Min;	

	INT8U VfdInitFlag;
	INT8U currVfdDisplayFlag;

	INT8U VFDPwrOnOff;// = Disable;

	INT8U RcuDownloadFlag;

	INT8U IntINCKey;
	INT8U IntDECKey;
	INT8U IntMNUKey;
	INT8U IntESCKey;
	INT8U IntENTKey;	

} __attribute__((packed)) ST_VFD;




typedef struct __DELAY_DATA
{
	INT8U _3G[2];
	INT8U _2G[2];
	INT8U Lte[2];
	INT8U LteA1[2];
	INT8U LteA2[2];
	INT8U Wibro[2];
	INT8U Ext3G[2];
	INT8U LteSec2[2];			
	INT8U Lte21[2];			
	INT8U LteA2Sec2[2];		
} __attribute__((packed)) ST_DELAY_DATA;		//상위에서 받아서 처리 할 Data		//0xAB 29	

typedef struct __UPNODE_DELAY
{
	struct{
		ST_DELAY_DATA Fwd0;
		ST_DELAY_DATA Fwd1;
		ST_DELAY_DATA Rvs0;
		ST_DELAY_DATA Rvs1;		
	} UNIT[3];					// EMHS,MHS,SHS 순서
	
} __attribute__((packed)) ST_UPNODE_DELAY;		//상위에서 받아서 처리 할 Data



typedef struct __UPNODE_CASCASE_DELAY
{
	struct{
		ST_CASCADE_DELAY_DATA Fwd0;
		ST_CASCADE_DELAY_DATA Fwd1;			//LTE, LTE A SISO 확장일 경우 사용
		ST_CASCADE_DELAY_DATA Rvs0;
		ST_CASCADE_DELAY_DATA Rvs1;			//LTE, LTE A SISO 확장일 경우 사용
	} UpNodeCascaDelay[2];					// 0xAB36		//2012_10_18 추가

	struct{
		ST_iMHS_CAS_DELAY_DATA Fwd0;
		ST_iMHS_CAS_DELAY_DATA Fwd1;		//LTE, LTE A SISO 확장일 경우 사용
		ST_iMHS_CAS_DELAY_DATA Rvs0;
		ST_iMHS_CAS_DELAY_DATA Rvs1;		//LTE, LTE A SISO 확장일 경우 사용
	} RoCascaDelay[QRO_MAX];				// 0xAB57		//2012_10_18 추가		

} __attribute__((packed)) ST_UPNODE_CASCASE_DELAY;



typedef struct __UPNODE_USEDATA
{
	INT8U Manufacture;							// 0x0100

	ST_BtsUse BtsUse;				// 0x0271		0x00 : 미사용, 0x01 : 사용
//2016-10-18		ST_AddOnBtsUse AddOnBtsUse;		// 0x1E16		0x00 : 미사용, 0x01 : 사용

	INT8U EvdoFaLdOnOff[3];						// 0x0254	1Byte : 1FA ~ 7FA (Bit6 ~ Bit0),2Byte : 8FA ~ 14FA (Bit6 ~ Bit0),3Byte : 15FA ~ 20FA (Bit6 ~ Bit1),상위 Bit에서 하위 Bit 순서, Bit가 1이면 Off, 0이면 O, CDMA 신호 중 Location Detecter 기준 FA 번호,CW2-Metro는 1 ~ 12 FA, 20FA만 활성화
	ST_CDMA_FA_PWR		CdmaFAPwr;					// 0xAB27		정수부 소수부
	INT8U FA_2G[6];					// 0x095D	Bit 
	INT8U FA_3G[4];					// 0x096E	Bit 
//2016-10-25		INT8U FA_Ext3G[4];				// 0x1D28	Bit 
	
	INT8U BandSelect_Lte08;						// 0x1042
	INT8U BandSelect_Lte18;						// 
	INT8U BandSelect_Lte21;			// 0x1D6F
	INT8U BandSelect_Lte26;			// 0x1D70
	INT8U BandSelect_Wibro;			// 0x1D43
	

	INT8S Rvs0OutPwr_3G[2]; 		// 0x0623
	INT8S Rvs1OutPwr_3G[2]; 		// 0x0643

	INT8S SpuriousRvs0OutPwr_3G[2]; 			//2016-05-30
	INT8S SpuriousRvs1OutPwr_3G[2]; 			//2016-05-30

	INT8S Rvs0OutPwr_2G[2];			// 0x0629
	INT8S Rvs1OutPwr_2G[2];			// 0x0645
	INT8S SpuriousRvsOutPwr_2G[2];			

	INT8S Rvs0OutPwr_Lte08[2];		// 0x0666
	INT8S Rvs1OutPwr_Lte08[2];		// 0x1C52
	INT8S SpuriousRvs0OutPwr_Lte08[2]; 			//2016-05-30
	INT8S SpuriousRvs1OutPwr_Lte08[2]; 			//2016-05-30

	INT8S Rvs0OutPwr_Lte18[2];		// 0x1C6E	//2013-11-11
	INT8S Rvs1OutPwr_Lte18[2];		// 0x1C70	//2013-11-11
	INT8S SpuriousRvs0OutPwr_Lte18[2]; 			//2016-05-30
	INT8S SpuriousRvs1OutPwr_Lte18[2]; 			//2016-05-30

	INT8S RvsOutPwr_Wibro0[2];		// 0x064B
	INT8S RvsOutPwr_Wibro1[2];		// 0x064D

	INT8S Rvs0OutPwr_Ext3G[2];		// 0x1C32
	INT8S Rvs1OutPwr_Ext3G[2];		// 0x1C35

	INT8S SpuriousRvs0OutPwr_Ext3G[2]; 			//2016-05-30
	INT8S SpuriousRvs1OutPwr_Ext3G[2]; 			//2016-05-30
	
	INT8S Rvs0OutPwr_Lte21[2];		// 0x2800
	INT8S Rvs1OutPwr_Lte21[2];		// 0x2801
	
	INT8S SpuriousRvs0OutPwr_Lte21[2]; 			//2016-05-30
	INT8S SpuriousRvs1OutPwr_Lte21[2]; 			//2016-05-30

	INT8S Rvs0OutPwr_Lte26_20M[2];			// 0x2802
	INT8S Rvs1OutPwr_Lte26_20M[2];			// 0x2803
	INT8S Rvs0OutPwr_Lte26_10M[2];			// 0x2D00
	INT8S Rvs1OutPwr_Lte26_10M[2];			// 0x2D01
	
	INT8S SpuriousRvs0OutPwr_Lte26_20M[2]; 			//2016-05-30
	INT8S SpuriousRvs1OutPwr_Lte26_20M[2]; 			//2016-05-30
	INT8S SpuriousRvs0OutPwr_Lte26_10M[2]; 			//2016-05-30
	INT8S SpuriousRvs1OutPwr_Lte26_10M[2]; 			//2016-05-30



	ST_RVS_PATH_SEL RvsPathSel;		// 0x1C4C		0 : Main, 1 : Div	

	ST_FwdDigInPwr FwdDigInPwr;		// 0xAB06		Value(Signed Char) * 2




	struct{
		
		ST_DELAY_DATA Fwd0;
		ST_DELAY_DATA Fwd1;		//LTE, LTE A SISO 확장일 경우 사용
		ST_DELAY_DATA Rvs0;
		ST_DELAY_DATA Rvs1;		//LTE, LTE A SISO 확장일 경우 사용

	} Delay;							//상위에서 사용할 Delay

	struct{
		INT8U Fwd_3G;
		INT8U FwdExt3G;
		INT8U Fwd0_Lte21;
		INT8U Fwd1_Lte21;
		
		INT8U Rvs_3G;
		INT8U RvsExt3G;
		INT8U Rvs0_Lte21;
		INT8U Rvs1_Lte21;
	} LinkDelay;						//상위에서 사용할 Delay


	struct{
		INT8U _3G[2];
		INT8U Ext3G[2];
		INT8U Lte08[2];
		INT8U Lte18[2];
		INT8U Lte21[2];
		INT8U Lte26[2];
		
	} DelayMeasureVal;					//순수 구간 Delay

	struct{

		INT8U _3G;	
		INT8U _2G;
		INT8U Lte;
		INT8U LteA1;
		INT8U LteA2;
		INT8U Wibro;
		INT8U Ext3G;
		INT8U ExtLte;		//LTE MIMO 확장.
		INT8U ExtLteA1;		//LTE A10 MIMO 확장.
		INT8U ExtLteA2;		//LTE A20 MIMO 확장.
	} UpNodeCascaDelay;	



	INT8U SectorSchedulingMode;				// 0x0822

	ST_SecSchedulingTime SectorSchTime;		// 0x0823		최상위 장비에서 제어함.
	ST_SecSchedulingDate SectorSchDate;		// 0x0824		최상위 장비에서 제어함.

	ST_SecSchedulingRoMode SectorSchLte; 		//0x0825			// 2Byte
	ST_SecSchedulingRoMode SectorSchLteA;		//0x0826			// 2Byte

	INT8U UpNodeInLowAlarm_3G;
//2016-10-25	INT8U UpNodeInLowAlarm_Ext3G;
	INT8U UpNodeInLowAlarm_Lte21_S;
	INT8U UpNodeInLowAlarm_Lte21_M;
	INT8U UpNodeInLowAlarm_2G_S;
	INT8U UpNodeInLowAlarm_Lte08_S;
	INT8U UpNodeInLowAlarm_Lte08_M;
	INT8U UpNodeInLowAlarm_Lte18_S;
	INT8U UpNodeInLowAlarm_Lte18_M;
	INT8U UpNodeInLowAlarm_Lte26_20M_S;
	INT8U UpNodeInLowAlarm_Lte26_20M_M;
	INT8U UpNodeInLowAlarm_Lte26_10M_S;	//10M
	INT8U UpNodeInLowAlarm_Lte26_10M_M;	//10M

	INT8U Pci_Lte08[2];			// 0x1E41	
	INT8U Pci_Lte18[2];			// 0x1E42	
	INT8U Pci_Lte21[2];			// 0x1E43	
	INT8U Psc_3G[2];				// 0x1E44, PSC 정보
	INT8U Psc_Ext3G[2];				// , PSC 정보
	INT8U Pci_Lte26_20M[2];					// 0x1E54	
	INT8U Pci_Lte26_10M[2];					// 0x1E5B
	//INT8U QEMHS_WcdmaUse;


	INT8U DelaySet_Lte08[2];					// 0x0D43	범위:0~1200=0~120us /0.1usec
	INT8U DelaySet_Lte18[2];					// 0x201C	범위:0~1200=0~120us /0.1usec	//2013-11-11
	INT8U DelaySet_Lte21[2];					// 0x201F	범위:0~1200=0~120us /0.1usec	
	INT8U DelaySet_Lte26[2];					// 0x2020	범위:0~1200=0~120us /0.1usec	

	INT8U CurrDelaySet_Lte08[2];					// 0x0D43	범위:0~1200=0~120us /0.1usec
	INT8U CurrDelaySet_Lte18[2];					// 0x201C	범위:0~1200=0~120us /0.1usec	//2013-11-11
	INT8U CurrDelaySet_Lte21[2];					// 0x201F	범위:0~1200=0~120us /0.1usec	
	INT8U CurrDelaySet_Lte26[2];					// 0x2020	범위:0~1200=0~120us /0.1usec	

	//2017-01-24 tnl
	INT8U UpNodeLocalAlarm_3G;
	INT8U UpNodeLocalAlarm_2G;
	INT8U UpNodeLocalAlarm_Lte26_20M;
}__attribute__((packed))  ST_UPNODE_USEDATA;		//상위에서 받아서 처리 할 Data

#if 0
typedef struct {

	struct{
		__CASCADE_DELAY_DATA Fwd0;
		__CASCADE_DELAY_DATA Fwd1;		//LTE, LTE A SISO 확장일 경우 사용
		__CASCADE_DELAY_DATA Rvs0;
		__CASCADE_DELAY_DATA Rvs1;		//LTE, LTE A SISO 확장일 경우 사용
	} UpNodeCascaDelay[2];				// 0xAB36		//2012_10_18 추가


	struct{
		__RO_CASCADE_DELAY_DATA Fwd0;
		__RO_CASCADE_DELAY_DATA Fwd1;		//LTE, LTE A SISO 확장일 경우 사용
		__RO_CASCADE_DELAY_DATA Rvs0;
		__RO_CASCADE_DELAY_DATA Rvs1;		//LTE, LTE A SISO 확장일 경우 사용
	} RoCascaDelay[QRO_MAX];				// 0xAB57		//2012_10_18 추가		

} __UPNODE_CASCASE_DELAY;
#endif

typedef struct __TimerSts
{
	INT32U TimerQEMHSLinkFail;// = 0;//,
	INT32U TimerQMHSLinkFail;// = 0;		
	INT32U TimerQSHS_EHB1LinkFail;// = 0;
	INT32U TimerQSHS_EHB2LinkFail;// = 0;		
	INT32U TimerQSHS_EHB3LinkFail;// = 0; 

	INT32U TimerAddOnQEMHSLinkFail;// = 0;//,
	INT32U TimerAddOnQMHSLinkFail;// = 0;		
	INT32U TimerAddOnQSHS_EHB1LinkFail;// = 0;
	INT32U TimerAddOnQSHS_EHB2LinkFail;// = 0;		
	INT32U TimerAddOnQSHS_EHB3LinkFail;// = 0; 	


	INT32U TimerCwOn3MinCheck;// = 0; 	

//2015-08-28		INT32U TimerAlmReport;// = 0; 	
//2015-08-28		INT32U TimerAlmReportLmt;// = 0; 	
	
//2015-08-28	INT32U TimerAlmReportRetry;// = 0; 	
//2015-08-28	INT32U TimerAlmReportRetryLmt;// = 0; 	
	
	INT32U TimerRxAttnCtrl;// = 0;//
	INT32U TimerRxAttnCtrlLmt;// = 0;//

	INT32U TimerSectorChangDelayCtrl;
	INT32U TimerSectorChangDelayCtrlLmt;
	INT8U  TimerSectorChangDelayCtrlFlag;// = FALSE;

	
	INT32U  TimerAmpStandByMode;
	INT32U  TimerMimoStandByMode[PAU_MAX];	//2016-06-20
	INT32U  TimerRvsSelfTest;

	INT32U  TimerSectorModeCtrl;
	INT32U  TimerAsmSchMode;				//2020-04-16 20pncr
} __attribute__((packed)) ST_TimerSts;

typedef struct __BipSts
{
#ifdef NEVER
	INT32U BipSumCnt;// = 0;
	INT32U ExtBip0SumCnt;// = 0;
	INT32U ExtBip1SumCnt;// = 0;
	
	INT16U BipSumTimeCnt;// = 0;
	INT16U ExtBip0SumTimeCnt;// = 0;
	INT16U ExtBip1SumTimeCnt;// = 0;
	
	INT8U  BipSumAlarmCnt;// = 0;
	INT8U  ExtBip0SumAlarmCnt;// = 0;
	INT8U  ExtBip1SumAlarmCnt;// = 0;
	
	INT8U  BipSumTimeCntSetFlag;// = FALSE;
	INT8U  ExtBip0SumTimeCntSetFlag;// = FALSE;
	INT8U  ExtBip1SumTimeCntSetFlag;// = FALSE;

	INT8U Bip0Alarm;// = 0;
	INT8U ExtBip0Alarm;// = 0;
	INT8U ExtBip1Alarm;// = 0;
	
	INT8U CurrBip0Alarm;// = 0;
	INT8U CurrExtBip0Alarm;// = 0;
	INT8U CurrExtBip1Alarm;// = 0;

	INT8U BipAlarmMaskFlag;// = FALSE;
	INT8U ExtBip0AlarmMaskFlag;// = FALSE;
	INT8U ExtBip1AlarmMaskFlag;// = FALSE;

	INT8U CurrBipAlarmMaskFlag;// = 0xFF;
	INT8U CurrExtBip0AlarmMaskFlag;// = 0xFF;
	INT8U CurrExtBip1AlarmMaskFlag;// = 0xFF;
#endif /* NEVER */

	INT32U BipSumCnt[BIP_INX_MAX];
	INT16U BipSumTimeCnt[BIP_INX_MAX];
	INT8U  BipSumAlarmCnt[BIP_INX_MAX];
	INT8U  BipSumTimeCntSetFlag[BIP_INX_MAX];
	INT8U  BipAlarm[BIP_INX_MAX];
	INT8U  CurrBipAlarm[BIP_INX_MAX];
	INT8U  BipAlarmMaskFlag[BIP_INX_MAX];
	INT8U  CurrBipAlarmMaskFlag[BIP_INX_MAX];
} __attribute__((packed)) ST_BipSts;

typedef struct __PSU
{
	//Inventory
	INT8U InventoryFirstRecvFlag;// = FALSE;
	INT8U FirstReciveFlag;// = FALSE;
	INT8U LinkFail;// = Normal;

	INT8U LinkFailCnt;
	INT8U CommTx;// = FALSE;
	INT8U InformationStatusRqstCnt;

	INT8U FwApplyCmdRecvFlag;
	INT8U PsuMSG_ID;

	INT8U InventoryCtrlFlag;

	INT8U PsuGreenModeOnOff;

	INT8U BatteryLowAlm;

	INT8S CurrAmptemp;
#ifdef NEVER
//2015-04-06	INT8U InventoryCnt;// = 0;

	
	INT8U AutoIDFrameIDSetFlag;// = FALSE;
	INT8U AutoIDFrameIDSet[3];

	INT8U Odu_FirstRecive;// = FALSE;

	INT8U OduSerLinkFail;// = Normal;

	INT8U ODUCommLinkFailCnt;


	INT8U QroPsuResetFlag;// = FALSE;
	INT8U QroPsuResetOduSendFlag;// = FALSE;
	INT8U QroPsuResetCnt;// = 0;

	INT8U IDSetStep;// = RCU_ID_SERIAL_SEND;
	INT8U OduSerFirstRecvFlag;// = FALSE;
	INT8U OduEthFirstRecvFlag;// = FALSE;

	INT8U UpNodeAutoIDSetFlag;// = FALSE;
	INT8U UpNodeAutoIDSetCnt;// = 0;

	INT8U IpConflictCheckIP[4];

	ST_SectorModeUse 		OduSectorModeUse;		// 0x026F	3:Sector1, 4:Sector2
	ST_AddOnSectorModeUse 	OduAddOnSectorModeUse;	// 0x1E14	0:Sector1, 1:Sector2

	INT8U CurrSfpInsertMain;// = 0xFF;
	INT8U CurrSfpInsertExt0;// = 0xFF;
	INT8U CurrSfpInsertExt1;// = 0xFF;

	INT8U ODUCommTx;// = FALSE;

	INT8U FpgaFrameIDCnt;// = 0;

	INT8U QroInitIdSetSetp;// = QRO_ID_INIT_SET_DEFAULT_IP_SET;

	INT8U QroIdSetSetp;// = QRO_ID_SET_NOT_USE;

	INT8U IpConflictCheckCnt;// = 0;
	INT8U IpConflictCheck;// = 0xFF;	//
	INT8U FramIDCheckCnt;// = 0;
	INT8U ArpCheckCnt;// = 0;

	INT16U OptStsCheckCnt;//= 0;

	INT8U OduSerCommCheckCnt;// = 0;
	INT8U OduEthCommCheckCnt;//= 0;
	
	INT8U ODUEthCommLinkFailCnt;// = 0;

	INT8U TS2ReturnOnOffCnt;// = 0;

	INT8U DefaultFwdPathSelFlag;// = TRUE;
	INT8U CurrDigitalSleepModeOnOff;// = 0xFF;

	INT8U PauAttnCheckCnt;
	INT8U PauAttn10dBCtrlFlag;
	INT8U PauAttn0dBCtrlFlag;

#if 0
	ST_FwdDigIndex1Byte    AmpStsTx0TplAttn;	// 0xAC34		// Digital				
	INT8U FwdOutAttn_3G;
	INT8U FwdOutAttn_Lte4th_S;
	INT8U FwdOutAttn_Lte4th_M;
	INT8U FwdOutAttn_Lte21_S;
	INT8U FwdOutAttn_Lte21_M;
	INT8U FwdOutAttn_3G_M;
#endif

	INT8U CurrWaveType;
	
	INT8U WaveDataStep;
	INT8U WaveDataFlag;
	INT8U WaveDataType;
	INT8U WaveDataBlockID;
	INT8U WaveDatSubID[3];
	INT8U WaveDataDstIp[4];
	INT8U WaveDataNodePacket;


	INT8U SdStep_ID;// = 0;
	INT8U SdCheckTime_ID;// = 20;
	INT8U SdWaitCnt_ID;// = 0;

	INT8U FA_3G[4];								// 0x096E	Bit 


	ST_PayLoadOff PayloadOnOff;

	INT8U CurrOpticChangeOverOnOff;

	INT8U CurrWcdmaRvsPathSel;
#endif /* NEVER */
	INT8U  SendCnt;		
	INT32U RxTimeOutVal;

	INT8U  MdlCtrlFlag;
} __attribute__((packed)) ST_PSU;



typedef struct __TIMER
{
	INT8U	timerSetFlag;		// Timer Registor Flag  0:Reset, 1:Set
	INT32U	Count;				// Timer Count //
	INT32U	CountLmt;			// Timer Limit //
} __attribute__((packed)) ST_TIMER;

#define WAVE_GRAPH_DATA_PACKET	500
typedef struct __WaveGraph
{
	INT8U Type;			
	INT8U StartPosition[2];				
	INT8U EndPosition[2];				
	INT8U RBW;					//0x01 : 100 kHz 고정
	INT8U VBW;					//0x00~0xFF	Reserved
	
	INT8U SpectrumData[WAVE_GRAPH_DATA_PACKET];
	INT8U TotalPower[2];
	INT8U Indicator;
} __attribute__((packed)) ST_WaveGraph;

typedef union __RVS_FA_3G
{
	INT8U Data[2];
	struct {
		INT8U _7FA			:1;
		INT8U _6FA 			:1;
		INT8U _5FA			:1;
		INT8U _4FA			:1;
		
		INT8U _3FA			:1;
		INT8U _2FA			:1;
		INT8U _1FA			:1;
		INT8U RS1			:1;

		INT8U RS2			:1;
		INT8U RS3			:1;
		INT8U RS4			:1;
		INT8U RS5			:1;

		INT8U RS6			:1;
		INT8U RS7			:1;
		INT8U _8FA			:1;
		INT8U RS9			:1;
	} ;
} __attribute__((packed)) ST_RVS_FA_3G;

///////////////////////////////////////////////////////////////////////////////////////////
//Self DownLoad
///////////////////////////////////////////////////////////////////////////////////////////
typedef struct __SELF_DL_INFO 
{
	INT8U  Version          ;
	INT8U  SelfStep         ;
	INT8U  Path             ;
	INT8U  SelfErrCnt       ;
	INT8U  FailCnt          ;			//전체 종료 카운터
	INT8U  RetryCnt         ;	
	INT16U TotalFrame       ;
	INT16U FrameCnt         ;
	INT16U SendFrameCnt     ;
	INT16U CurrSendFrameCnt ;
	INT16U Swcrc16          ;
	INT32S DataCount        ;			//Total File Size
//	INT32U Timer            ;			//Timer
//	INT32U SetTime          ;			//Set Time

	INT8U  Target            ;			//0x01 : NO Download, 0x00 : Download
	INT8U  DownloadStatus    ;			//0x01 : NO Download, 0x00 : Download
	INT8U  DownloadProgress  ;			//SLEF_DL_PROGRESS
	INT8U  FWUpdateApply     ;			//0x01 : Now, 0x00 : Wait

	INT8U  DownloadIndex    ;
} __attribute__((packed)) ST_SELF_DL_INFO;
///////////////////////////////////////////////////////////////////////////////////////////

typedef struct __mKeyStr
{
	INT8U mKeyBuffer[KeyBufferNum];
	INT8U mKeyRDIndex;
	INT8U mKeyWRIndex;
	INT8U mFirstKey;
	INT8U mPrevKey;
	INT8U mKeyDebounce;
	unsigned short int mKEYCSPtr;
} __attribute__((packed)) ST_mKeyStr;

//STATS
typedef struct __Stats_Node
{
	ST_StatsStsStr data;
	struct __Stats_Node * next;
	struct __Stats_Node * prev;
} ST_Stats_Node;

typedef struct __Stats_DLDeque
{
	ST_Stats_Node * head;
	ST_Stats_Node * tail;
} ST_Stats_DLDeque;

typedef ST_Stats_DLDeque Deque;

#define STATS_MAX      		3
#define STATS_BLOCK        STATS_MAX	
#define STATS_MSIZE        sizeof(ST_Stats_Node)	

#define STATS_AVG_MAX		300


typedef struct __AutoReportStr{
	INT8U AckFlag;
	INT8U RetryCnt;
	INT8U LocalCtrlFlag;
	INT8U Timer;
	INT8U SendPacketInx;	//2016-09-02
	INT8U AmpOffContinueReportFlag;	//2021-09-24	//2021-03-23
} __attribute__((packed)) ST_AutoReportStr;

typedef struct __system_struct
{
	int test;

	//STM8 CS Low Check
	INT8U CsInitFlag;
	INT8U CsInitCheckCnt;
	
	//Load Backup and Buffer Init Complete Flag
	INT8U AllInitFlag;
	//System Time
	INT32U TimeInforCnt;
	//System SubID
	ST_SubIDStr SysSubID;
	ST_SubIDStr SysInitSubID;
 	ST_SubIDStr BroadcastSubID;		// Broacast로 받은 SubID 정보
	ST_SubIDStr SysSubIDOduSend;
	ST_SubIDStr UpperNodeSubID;
	ST_SubIDStr EtcNodeSubID;
	ST_SubIDStr SysSubIDGuiSet;
	ST_SubIDStr AutoSysSubID;
	ST_SubIDStr OldSysSubID;
	
	INT8U DnSubID0;
	INT8U DnSubID1;
	INT8U DnSubID2;
	INT8U DnComm;
	INT8U MdlDNSubID[3];

	INT8U TreeOwnUnUseCnt;

	INT16U TopologRecvTotalNodeCnt;
	INT16U TopologSendTotalPacketCnt;

	int   SvcNode_2G_Sec1; 
	int   SvcNode_3G_Sec1; 
	int   SvcNode_Ext3G_Sec1; 
	int   SvcNode_Lte08_Sec1; 
	int   SvcNode_Lte18_Sec1; 
	int   SvcNode_Lte21_Sec1; 
	int   SvcNode_Lte26_Sec1; 
	
	//Reset Flag
	INT8U RcuReset;//RCU_RESET 
	INT8U AliveSendFlag;// = TRUE;
	INT8U IOCheckFlag;// = TRUE;
	INT8U RcuResetCase;// = TRUE;
	INT8U DtuReset[DTU_MAX];		//2017-04-28 Dtu Reset
	
	//SetDirect
	INT8U SetDirect[DIRECTION_MAX];
	INT8U SetDirect_Src_StatusIp[4];
	INT8U SetDirect_Src_ControlIp[4];
	INT8U SetDirect_TalbeIp[4];
	INT8U SetDirect_GraphIp[4];
	INT8U SetDirect_DownLoadIp[4];
	INT8U SetDirect_INVENTORYSTSIp[4];
	INT8U SetDirect_IDIp[4];
	INT8U SetDirect_AutoIDCtrlIp[4];
	INT8U SetDirect_TcpIp[4];
	INT8U SetDirect_SimReportIp[4];
	//INT8U SetDirect_TcpMimoIp[4];
	INT8U SetDirect_BarCodeIp[4];
	INT8U SetDirect_FwApplyIp[4];

	INT8U SetDirect_Src_StatusRcode;
	INT8U SetDirect_Src_ControlRcode;
	INT8U SetDirect_TalbeRcode;
	INT8U SetDirect_GraphRcode;
	INT8U SetDirect_DownLoadRcode;
	INT8U SetDirect_INVENTORYSTSRcode;
	INT8U SetDirect_IDRcode;
	INT8U SetDirect_AutoIDCtrlRcode;
	INT8U SetDirect_TcpRcode;
	INT8U SetDirect_SimReportRcode;
	INT8U SetDirect_BarCodeRcode;
	INT8U SetDirect_FwApplyRcode;


	//Debug
	INT8U Debug[3];
	INT16U DebugOffCnt;
	INT8U AlarmReportTestMode;

	//GUI ID, PW
	INT8U GuiID[11];
	INT8U GuiPassWord[11];
	INT8U GuiIDPassWordFlag;

	//WCDMA MIMO 사용 유무
	INT8U WcdmaMimoUse;
	
	//OSM Ctrl
	INT8U OsmCtrlFlag;

	//2015-07-13
	INT8U RvsPath_2G_RecvFlag_QMHS;// = FALSE;
	INT8U RvsPath_2G_RecvFlag_QSHS[QSHS_QHUB_MAX];// = {FALSE, FALSE, FALSE};

	//Statistics
	INT8U StatFirstMeasCnt;
	
	float StatCalAvgVal[STATS_AVG_MAX];
	float SimStatCalAvgVal[STATS_AVG_MAX];
	INT32U StatsAvgCnt;
	INT8U PreAllocMemory[STATS_BLOCK][STATS_MSIZE];         //동적할당에 사용될 메모리
	int MemorySize[STATS_BLOCK];                  	   		//할당된 메모리의 길이를 가짐
	Deque Statsdeq;
	INT8U StatsBuffCnt;
	ST_AutoReportStr ConfigSts;  //= {{FALSE}, {0x00}, {FALSE}, {0x00}};
	ST_AutoReportStr CtrlSts;    //= {{FALSE}, {0x00}, {FALSE}, {0x00}};
	ST_AutoReportStr Stats_Sts;  //= {{FALSE}, {0x00}, {FALSE}, {0x00}};
	INT8U	TimeStart[AUTOPREPORT_INX_MAX];// = {0,0,0};
	long 	TimeElapse[AUTOPREPORT_INX_MAX];// = {0,0,0};
	INT16U	PeriodStart[AUTOPREPORT_INX_MAX];// = {1,1,1};
	INT16U 	PastHour[AUTOPREPORT_INX_MAX];// = {0,0,0};
	INT16U 	PastMin[AUTOPREPORT_INX_MAX];// = {0,0,0};
	INT16U 	PastSec[AUTOPREPORT_INX_MAX];// = {0,0,0};

	ST_SYSTIME PastDate[AUTOPREPORT_INX_MAX];

//	ST_FW_DL_TIME FwUpdateRecvTime[FW_UPDATE_INX_MAX];
//	ST_FW_DL_TIME FwUpdateRstTime[FW_UPDATE_INX_MAX];
	INT8U FwUpdateMode;		//2016-07-28	[FW_UPDATE_INX_MAX];// = {0,};				// 0: Reset 대기, 1 : Reset
	INT8U FwUpdateTimeInx[2];// = {0,0};		// 0 :GUI, 1 : 상위보고 


	ST_FwUpdateStr FwUpdateSts;

//	INT8U DtuFwApplyFlag;
//	INT8U DtuFwApplyNackVal;

	INT8U FwApplyFlag[FW_APPLY_MAX];
	INT8U FwApplyNackVal[FW_APPLY_MAX];	

	INT8U IntFan;		//2016-07-06
	INT8U Ext0Fan;		//2016-07-06
	INT8U Ext1Fan;		//2016-07-06
	
	INT8U CFnCCnt;
	INT8U CFCFirstSendFlag;

	INT8U  SpuriousAlm[PAU_PATH_INX_MAX][SPURIOUS_INX_MAX];		//2016-05-30
	INT16U SpuriousAlmCnt[PAU_PATH_INX_MAX][SPURIOUS_INX_MAX];		//2016-05-30
	INT16U SpuriousNormalCnt[PAU_PATH_INX_MAX][SPURIOUS_INX_MAX];		//2016-05-30

	INT8U ExtFanUseCheck;// = FALSE;		//2016-07-06 FAN
	INT8U ExtFanUseCheckStep;// = EXT_FAN_USECHK_INIT;		//2016-07-06 FAN
	INT8U ExtFanUseCheckWaitCnt;// = 0;		//2016-07-06 FAN

	//Topology
	INT8U TopolgyRecvFlag;

	//SIM
	INT8U  SimStep;
	INT32U SimLedTimeLmt;
	INT16U  SimRetryCnt;
	INT8U  SimAttn;
	INT8U  SimResult[PAU_MAX];
	INT8U  SimAutoInstall;
	INT8U  SimAttnBp[PAU_MAX];
	INT8U  SimAmpOnOffBp[PAU_MAX];
	INT8U  SimMeasureAvgCnt;

	//Table	//2018-05-29 2018 PNCR	
	INT8U TableSubID0;
	INT8U TableSubID1;
	INT8U TableSubID2;
	INT8U TableComm;
	INT8U TableIndex;

	INT8S  RvsDigPwrPayLoadOffFlagCnt[PAU_MAX];		//2018-10-08 UDA

//2020-06-01 20pncr	INT8U PsuGiroUse;				//2020-05-27 20pncr	_USE = gIRO, _UNUSE = iro

	//ShutDown
	ST_Shutdown			SDSts;
	//Amp
	ST_AmpHeader 		AmpSts;
	//Download Flag, Timer
	ST_Download 		DLSts;//[NP_MAX];
#if 0
	//Inventory
	ST_ModuleInform  	ModuleInform;
	ST_OduModuleInform  OduInform;
	ST_ModuleInform  	PauInform[PAU_MAX];
#endif
	//Delay
	ST_Delay			DelaySts;
	//RvsSelfTest
	ST_RvsSelfTest		SelfSts;	
	//CW
	ST_CW				CwSts;
	//ODU
	ST_ODU				OduSts;
	//Sector
	ST_SECTOR			SecSts;
	//IP
	ST_IPRoMainStr		IPSts;
	//Front Led
	ST_FrontLed			LedSts;
	//Alarm
	ST_ALARM			AlmSts;
	//BroadCast
	ST_Broadcast		BroadSts;
	//VFD
	ST_VFD				VfdSts;
	//Timer
	ST_TimerSts			TimerSts;
	//Bip
	ST_BipSts			BipSts;
	//Psu
	ST_PSU				PsuSts;
	
	INT8U PsuGiroUse;		//2020-06-01 20pncr		//2020-05-27 20pncr	_USE = gIRO, _UNUSE = iro
	INT16U  CellSleepModeLowAlmCnt[PAU_MAX];	//2020-06-25 20pncr

	INT8U AmpOffContinueCntUpdateFlag;	//2021-09-24	//2021-03-23

#if 1	//2021-09-24
	INT8U BpFanSts;			//ENABLE, DISABLE //2021-09-24 : 10-18
	INT8U PeriodFanOnFlag;	//TRUE: fan on 20Min,40% start
	INT16U PeriodFanAlmCnt;	////2021-09-24 : 10-18
	INT16U PeriodFanOnCnt;		// 20Min, 40%
	INT32U PeriodFanOffCnt;		// 24Hour continue

	INT8U CurrRssiHighAlm[PAU_PATH_INX_MAX];	
	INT8U RssiPayLoadCtrlSts[PAU_PATH_INX_MAX];			//OFF : Payload OFF, Alm Masking, Init Value : RSSI_PAYLOAD_RECOVERY_WAIT_TIME
	INT8U RssiAlmClearFlag[PAU_PATH_INX_MAX];		//2021-12-20
#endif

	INT8U FpgaVerRecvFlag[DTU_MAX];		//2021-09-24 : 10-15
	INT8U DtuFwVerRecvFlag[DTU_MAX];	//2021-09-24 : 10-15

	INT16U RssiLimitAlarmCnt[PAU_PATH_INX_MAX];			//2022-02-24
	
} system_struct;

#endif // _SYSTEM_STRUCT_H_
