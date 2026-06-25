#ifndef _STRUCT_E2PROM_H_
#define _STRUCT_E2PROM_H_

////////////////////////////////////////////////////////////////////////////////
// AT24C64 CASE!!
//////////////////////////////////////////
// EEprom Data Backup Register Address
enum {
	bStartAddr = 20,///BackupBp,
	///////////////////////////////////
//////////////////////
	ResetCaseBp,

	IsDataFlag,
	Bp_Manufacture,//HW_Ver,
	Bp_Supplier,//SW_Ver,

	InitChekBp,
	InitChekEndBp = InitChekBp + 30,

	Bp_UBootUpdateCheck1,
	Bp_UBootUpdateCheck2,
	Bp_UBootUpdateCheck3,
	Bp_UBootUpdateCheck4,
	Bp_UBootUpdateCheckCnt,

	//Start 100
	Bp_SysSubID = 100,
	Bp_SysSubIDEnd = Bp_SysSubID + 3,

	Bp_TempUpperLmt,
	Bp_OpComUse,
	Bp_CdmaUse,
	Bp_WcdmaUse,
	Bp_OsmInsert,


	Bp_Lte08SisoUse,
	Bp_Lte08MimoUse,

	Bp_SectorModeUse,

	Bp_PD0PwrLowerLmt,
	Bp_ExtPD0PwrLowerLmt,
	Bp_ExtPD1PwrLowerLmt,

	Bp_DrvRvsAmpOnOff_2G_Lte08_S,
	Bp_DrvRvsAmpOnOff_Lte08_M,

	Bp_FwdOutUpperLmt_Lte18_S,
	Bp_FwdOutUpperLmt_Lte18_SEnd,

	Bp_FwdOutLowerLmt_Lte18_S,
	Bp_FwdOutLowerLmt_Lte18_SEnd,

	Bp_FwdOutUpperLmt_2G_Lte08_S,
	Bp_FwdOutUpperLmt_2G_Lte08_SEnd,

	Bp_FwdAmpOnOff_Lte18_S,
	Bp_FwdAmpOnOff_2G_Lte08_S,


	Bp_AutoSDOnOff,
	
	Bp_GreenModeUse,
	Bp_GreenModeStartTime,
	Bp_GreenModeStartTimeEnd,
	Bp_GreenModeStopTime,
	Bp_GreenModeStopTimeEnd,

	Bp_DigitalSleepModeOnOff,
	
	Bp_SectorSchRoLte21,
	Bp_SectorSchRoLte21End,

	Bp_SectorSchRoLte26,
	Bp_SectorSchRoLte26End,

	InitBp_MimoStandbyModeOnOff,
	Bp_MimoStandbyModeOnOff,
	
	Bp_AmpStandbyModeInit,
	Bp_AmpStandbyModeOnOff,
	Bp_AmpStandbyModeStartTime,
	Bp_AmpStandbyModeStartTimeEnd,
	Bp_AmpStandbyModeEndTime,
	Bp_AmpStandbyModeEndTimeEnd,
	Bp_AmpStandbyModePath,
	Bp_AmpStandbyModePathEnd,

	Bp_Lte08FwdPathSel,
	Bp_Lte18FwdPathSel,

	Bp_BipInitSetFlag,
	Bp_BipAlarmCnt,
	Bp_BipSumTime,
	Bp_BipSumTimeEnd,
	Bp_EBER,

	Bp_BandSelect_Lte18,
	Bp_BandSelect_Lte21,
	Bp_BandSelect_Lte26,

	Bp_Lte18SisoUse,
	Bp_Lte18MimoUse,
	Bp_Lte21SisoUse,
	Bp_Lte21MimoUse,
	Bp_Lte26SisoUse,
	Bp_Lte26MimoUse,

	Bp_AddOnSectorModeUse,

	Bp_FwdAmpOnOff_WLte21_S,	
	Bp_FwdAmpOnOff_WLte21_M,	

	Bp_FwdAmpOnOff_Lte26_S,	
	Bp_FwdAmpOnOff_Lte26_M,	

	Bp_DelaySet_Lte21,
	Bp_DelaySet_Lte21End,
	
	Bp_DelaySet_Lte26,
	Bp_DelaySet_Lte26End,

	Bp_DelayMeasuredValue_Lte21,
	Bp_DelayMeasuredValue_Lte21End,

	Bp_DelayMeasuredValue_Lte26,
	Bp_DelayMeasuredValue_Lte26End,
	
	Bp_FwdOutUpperLmt_WLte21_S,
	Bp_FwdOutUpperLmt_WLte21_SEnd,
	Bp_FwdOutLowerLmt_WLte21_S,
	Bp_FwdOutLowerLmt_WLte21_SEnd,
	Bp_FwdOutAttn_WLte21_S,

	Bp_FwdOutUpperLmt_WLte21_M,
	Bp_FwdOutUpperLmt_WLte21_MEnd,
	Bp_FwdOutLowerLmt_WLte21_M,
	Bp_FwdOutLowerLmt_WLte21_MEnd,
	Bp_FwdOutAttn_WLte21_M,

	Bp_FwdOutUpperLmt_Lte26_20M_10M_S,
	Bp_FwdOutUpperLmt_Lte26_20M_10M_SEnd,
	Bp_FwdOutLowerLmt_Lte26_20M_10M_S,
	Bp_FwdOutLowerLmt_Lte26_20M_10M_SEnd,
	Bp_FwdOutAttn_Lte26_20M_10M_S,

	Bp_FwdOutUpperLmt_Lte26_20M_10M_M,
	Bp_FwdOutUpperLmt_Lte26_20M_10M_MEnd,
	Bp_FwdOutLowerLmt_Lte26_20M_10M_M,
	Bp_FwdOutLowerLmt_Lte26_20M_10M_MEnd,
	Bp_FwdOutAttn_Lte26_20M_10M_M,


	Bp_RvsMDLSelfTestInit,
	Bp_RvsMDLSelfTestTime,
	Bp_RvsMDLSelfTestTimeEnd = Bp_RvsMDLSelfTestTime + 6,
	Bp_RvsMDLSelfTestResult,
	Bp_RvsMDLSelfTestResultEnd = Bp_RvsMDLSelfTestResult + 3,

	Bp_RvsGain_Lte21_S, 		
	Bp_RvsGain_Lte21_M, 		
	Bp_RvsGain_Lte26_20M_S, 		
	Bp_RvsGain_Lte26_20M_M, 		
	Bp_RvsGain_Lte26_10M_S, 		
	Bp_RvsGain_Lte26_10M_M, 		
	Bp_RvsGain_3G_M, 			

	Bp_FwdOutAttn_3G,

	Bp_AlarmLogOnOff,
	Bp_AlarmLogCount,

	Bp_FwdOutUpperLmt_Lte08_M,
	Bp_FwdOutUpperLmt_Lte08_MEnd,

	Bp_FwdOutLowerLmt_Lte08_M,
	Bp_FwdOutLowerLmt_Lte08_MEnd,

	Bp_FwdOutLowerLmt_2G_Lte08_S,
	Bp_FwdOutLowerLmt_2G_Lte08_SEnd,

	Bp_FwdOutUpperLmt_Lte18_M,
	Bp_FwdOutUpperLmt_Lte18_MEnd,

	Bp_FwdOutLowerLmt_Lte18_M,
	Bp_FwdOutLowerLmt_Lte18_MEnd,

	Bp_RvsGain_Lte08_M,
	
	Bp_FwdAmpOnOff_Lte08_M,
	Bp_FwdAmpOnOff_Lte18_M,

	Bp_CWFreq_Lte18_S,
	Bp_CWFreq_Lte18_SEnd = Bp_CWFreq_Lte18_S + 4,
	Bp_CWFreq_Lte18_M,
	Bp_CWFreq_Lte18_MEnd = Bp_CWFreq_Lte18_M + 4,


	
	//////////Internal/////////////////////////
	
	Bp_TempCompOnOff,
	Bp_TempCompOnOffEnd = Bp_TempCompOnOff + 10,
	Bp_TempOffset,
	Bp_TempOffsetEnd = Bp_TempOffset + 10,

	
	Bp_ExtFAN_Auto,
	Bp_ExtFANOnOff,
	Bp_ExtFANOnAction,
	Bp_ExtFANOffAction,
	Bp_AlarmMask,
	Bp_FAN2_Auto,
	Bp_FAN2OnOff,
	Bp_FAN2OnAction,
	Bp_FAN2OffAction,

	Bp_OpticSw,

	Bp_DelayMeasureVal,
	Bp_DelayMeasureValEnd = Bp_DelayMeasureVal + 6,

	Bp_Note,
    Bp_NoteEnd = Bp_Note + 30,

	Bp_ExtFanUse,
	Bp_RemoteType,

	Bp_RvsGain_3G_S,
	Bp_RvsGain_2G_S,
	Bp_RvsGain_Lte08_S,
	Bp_RvsGain_Lte18_S,

	Bp_CWFreq_3G_S,
	Bp_CWFreq_3G_SEnd = Bp_CWFreq_3G_S + 4,

	Bp_CWFreq_3G_M,
	Bp_CWFreq_3G_MEnd = Bp_CWFreq_3G_M + 4,

	Bp_CWFreq_2G_S,
	Bp_CWFreq_2G_SEnd = Bp_CWFreq_2G_S + 4,

	Bp_CWFreq_Lte08_S,
	Bp_CWFreq_Lte08_SEnd = Bp_CWFreq_Lte08_S + 4,
	Bp_CWFreq_Lte08_M,
	Bp_CWFreq_Lte08_MEnd = Bp_CWFreq_Lte08_M + 4,
	
	Bp_CWFreq_Lte21_S,
	Bp_CWFreq_Lte21_SEnd = Bp_CWFreq_Lte21_S + 4,
	Bp_CWFreq_Lte21_M,
	Bp_CWFreq_Lte21_MEnd = Bp_CWFreq_Lte21_M + 4,

	Bp_CWFreq_Lte26_20M_S,
	Bp_CWFreq_Lte26_20M_SEnd = Bp_CWFreq_Lte26_20M_S + 4,
	Bp_CWFreq_Lte26_20M_M,
	Bp_CWFreq_Lte26_20M_MEnd = Bp_CWFreq_Lte26_20M_M + 4,

	Bp_CWFreq_Lte26_10M_S,
	Bp_CWFreq_Lte26_10M_SEnd = Bp_CWFreq_Lte26_10M_S + 4,
	Bp_CWFreq_Lte26_10M_M,
	Bp_CWFreq_Lte26_10M_MEnd = Bp_CWFreq_Lte26_10M_M + 4,


	Bp_FwdOutAttn_Lte21_S,
	Bp_FwdOutAttn_Lte21_M,

	Bp_BatteryChargeOnOff,		//UNUSE

	Bp_Manufacture2,
	Bp_Supplier2,

	Bp_DelayMeasuredValue_Lte21_M,
	Bp_DelayMeasuredValue_Lte21_MEnd,

	Bp_AddOnRptType,

	Bp_GuiInit,
	Bp_GuiID,
    Bp_GuiIDEnd = Bp_GuiID + 11,

	Bp_GuiPassWord,
    Bp_GuiPassWordEnd = Bp_GuiPassWord + 11,

	Bp_OSMCtrl,
	Bp_OSMCtrlEnd,

	Bp_C_DL_Result,
	Bp_C_DL_Result_End = Bp_C_DL_Result + 20,

	Bp_C_DL_Result_Init,

	
	Bp_FAAlocation_3GInit,
	Bp_FAAlocation_3G,

	Bp_RocascadeDelayInit,
	Bp_FwdRocascadeDelay,
	Bp_RvsRocascadeDelay,

	Bp_OSMCtrlInit,
	
	////////////////////////////////////////////////////////////////////
	Bp_BeginCompressedDownload,
	Bp_C_DL_ROState,
	Bp_C_DL_FwUpdateTime,
	Bp_C_DL_FwUpdateTime_End = Bp_C_DL_FwUpdateTime + 5,
	Bp_C_DL_StandByMode,
	////////////////////////////////////////////////////////////////////


	//UDA 	//2014-08-08
	Bp_AutoResetInit,
	Bp_AlarmTotalTimeCnt,
	Bp_AlarmTotalTimeCntEnd,
	Bp_AlarmModeCnt,
	Bp_Reserved_AutoResetModeEnterIndex,

	Bp_AutoResetUse,
	Bp_RvsSpuriousPayloadUse,
	Bp_RvsSpuriousPayloadUseEnd = Bp_RvsSpuriousPayloadUse + 3,

	Bp_RvsSpuriousPayLoadOnOff,
	Bp_AutoResetUse2,
	Bp_AutoResetUse3,
	Bp_AutoResetUse4,


	//2015-07-13
	Bp_DrvRvsAmpOnOff_WLte21_S,
	Bp_DrvRvsAmpOnOff_WLte21_M,
	Bp_DrvRvsAmpOnOff_Lte26_20M_S,
	Bp_DrvRvsAmpOnOff_Lte26_20M_M,
	Bp_DrvRvsAmpOnOff_Lte26_10M_S,
	Bp_DrvRvsAmpOnOff_Lte26_10M_M,
	Bp_DrvRvsAmpOnOff_Lte18_S,
	Bp_DrvRvsAmpOnOff_Lte18_M,

	Bp_RvsGain_Lte18_M,

	Bp_BattInsert,

	Bp_CWFreq_2G_M,
	Bp_CWFreq_2G_MEnd = Bp_CWFreq_2G_M + 4,

	Bp_RvsGain_2G_M,

	Bp_SimInit,
	Bp_SimVswrThreshold,
	Bp_SimVswrThresholdEnd,
	Bp_SimAcThreshold,
	Bp_SimAcThresholdEnd,
	Bp_SimPwrThreshold_Mimo,
	Bp_SimPwrThreshold_MimoEnd,
	Bp_SimPwrThreshold_Siso,
	Bp_SimPwrThreshold_SisoEnd,


	Bp_BattInsert_M,		//2017-01-24 tnl

	Bp_Note2,						//2017-02-21
	Bp_Note2End = Bp_Note2 + 70,	//2017-02-21

	Bp_Note2Init,
	/////////////////////////////////////////////////////////////////
	InstallInformationBp = (3*1024),
	InstallInformationEndBp = InstallInformationBp + 40,

	AddOnInstallInformationBp,
	AddOnInstallInformationEndBp = AddOnInstallInformationBp + 40,

	iRoInstallInformationBp,
	iRoInstallInformationEndBp = iRoInstallInformationBp + 40,

	AmhsAroQroInstallInitBp,


#if 1	//2020-04-16 20pncr
	Bp_AsmMultiSchInit = (3*1024) + 500,
	Bp_AsmMultiSch,
	Bp_AsmMultiSchEnd = Bp_AsmMultiSch + 120,
	
	Bp_MimoStandbyEnterContinueTime,
	Bp_MimoStandbyEnterContinueTimeEnd,

	Bp_MimoStandbyExitContinueTime,
	Bp_MimoStandbyExitContinueTimeEnd,

	Bp_CellSleepModeOnOff,
#endif /* NEVER */


	
#if 1	//2018-11-05 WaveAmp issue Att
	InitAmpAttChkBp = ((3*1024) + 800),
	InitAmpAttChkEndBp = InitAmpAttChkBp + 8,		//PAU_MAX,
	AmpAttCtrlBp,
	AmpAttCtrlEndBp = AmpAttCtrlBp + 8,		//PAU_MAX,
#endif /* NEVER */
	
	/////////////////////	
	ModuleInformBp = (4*1024),
	ModuleInformEndBp = ModuleInformBp + 32,
	

	Bp_Manufacture3,
	Bp_Supplier3,

	Bp_RoCascadeDelayOffsetExtInit,

	Bp_RoCascadeDelayOffsetExt0,
	Bp_RoCascadeDelayOffsetExt0End = Bp_RoCascadeDelayOffsetExt0 + 24,

	Bp_RoCascadeDelayOffsetExt1,
	Bp_RoCascadeDelayOffsetExt1End = Bp_RoCascadeDelayOffsetExt1 + 24,
	//2015-05-27
	Bp_DLInit,
	

	Bp_StatsInit,
	Bp_StatsBasePeriod,
	Bp_StatsBasePeriodEnd,

	Bp_StatsReportPeriod,

	//2015-11-13
	Bp_AutoReportTimeInit,
	Bp_AutoReportTime,
	Bp_AutoReportTimeEnd,

	Bp_Lte21FwdPathSel,
	Bp_Lte26FwdPathSel,
	Bp_WcdmaRvsPathSel,

	//2016-06-16
	Bp_NodeNameInit,
	Bp_NodeName,
	Bp_NodeNameEnd = Bp_NodeName + 110,//NODE_NAME_LEN,
	Bp_NodeNameLen,
	//

	Bp_DelaySet_Lte08,
	Bp_DelaySet_Lte08End,

	Bp_DelaySet_Lte18,
	Bp_DelaySet_Lte18End,

	Bp_DelayMeasuredValue_Lte08,
	Bp_DelayMeasuredValue_Lte08End,

	Bp_DelayMeasuredValue_Lte18,
	Bp_DelayMeasuredValue_Lte18End,


	Bp_BandSelect_Lte08,

	
	Bp_ExtFanCheckInit,	//2016-07-06

	Bp_SectorModeInit,

	Bp_SystemBarCodeInit,
	Bp_SystemBarCode,
	Bp_SystemBarCodeEnd = Bp_SystemBarCode + 110,
	Bp_SystemBarCodeLen,


	Bp_RvsMDLSelfTestGainResultInit,											//2017-03-13
	Bp_RvsMDLSelfTestGainResult,												//2017-03-13
	Bp_RvsMDLSelfTestGainResultEnd = Bp_RvsMDLSelfTestGainResult + 16,			//2017-03-13


#if 1 //2019-05-26 AMP,Mimo Standby mode
	Bp_AmpMimoStandbyModeInit,

	Bp_AmpStandbyModeEmergencyClearOnOff,
	Bp_AmpStandbyModeEmergencyClearLvl,
	Bp_AmpStandbyModeEmergencyClearLvlEnd = Bp_AmpStandbyModeEmergencyClearLvl + 32,

	Bp_MimoStandbyModeEnterLvl,
	Bp_MimoStandbyModeEnterLvlEnd = Bp_MimoStandbyModeEnterLvl + 32,

	Bp_MimoStandbyModeClearLvl,
	Bp_MimoStandbyModeClearLvlEnd = Bp_MimoStandbyModeClearLvl + 32,

	Bp_MimoStandbyModeStartTime,
	Bp_MimoStandbyModeStartTimeEnd,

	Bp_MimoStandbyModeEndTime,
	Bp_MimoStandbyModeEndTimeEnd,
#endif


#if 1	//2021-09-24
	Bp_21pncrInit,
	Bp_PeriodFanOnOff,

	Bp_Rssi_High_Lte08_S,
	Bp_Rssi_High_Lte08_SEnd,
	Bp_Rssi_High_Lte18_S,
	Bp_Rssi_High_Lte18_SEnd,
	Bp_Rssi_High_Lte21_S,		//2021-09-24:11-25
	Bp_Rssi_High_Lte21_SEnd,	//2021-09-24:11-25
	Bp_Rssi_High_Lte26_20M_S,
	Bp_Rssi_High_Lte26_20M_SEnd,
	Bp_Rssi_High_Lte26_10M_S,
	Bp_Rssi_High_Lte26_10M_SEnd,
	Bp_Rssi_High_Lte08_M,
	Bp_Rssi_High_Lte08_MEnd,
	Bp_Rssi_High_Lte18_M,
	Bp_Rssi_High_Lte18_MEnd,
	Bp_Rssi_High_Lte21_M,		//2021-09-24:11-25
	Bp_Rssi_High_Lte21_MEnd,	//2021-09-24:11-25
	Bp_Rssi_High_Lte26_20M_M,
	Bp_Rssi_High_Lte26_20M_MEnd,
	Bp_Rssi_High_Lte26_10M_M,
	Bp_Rssi_High_Lte26_10M_MEnd,
	Bp_Rssi_High_ContinueTime,
	Bp_Rssi_High_ContinueTimeEnd,
	Bp_Rssi_High_Mode,
	Bp_Rssi_High_3G_S,			//2021-09-24:11-25
	Bp_Rssi_High_3G_SEnd,		//2021-09-24:11-25
	Bp_Rssi_High_3G_M,			//2021-09-24:11-25
	Bp_Rssi_High_3G_MEnd,		//2021-09-24:11-25
	

	
#endif /* NEVER */

	
	BackupEnd = 8*1024		// 8k, 8192

};

#endif //_STRUCT_E2PROM_H_
