#ifndef _AMP_STRUCT_H_
#define _AMP_STRUCT_H_

typedef struct __PAU_STATUS
{
	union {
		INT8U Data[2];
		struct {
			INT8U HighTempAlarm			:1;
			INT8U DCFailAlarm			:1;
			INT8U VSWRAlarm				:1;
			INT8U Rs2					:3;
			INT8U EnableStatus			:1;
			INT8U Rs1					:1;
			
			INT8U DisableCause			:3;
			INT8U Rs3					:3;		
			INT8U OverPwrAlarm			:1;
			INT8U DeviceFail			:1;		
		} Bit;
	} Amp_Alarm;	
	
	struct {
		INT8U AmpFwdPwr[2];					//0.1 Step
		INT8U Temp[2];						//0.1 Step
		INT8U ReturnLoss[2];				//0.1 Step
		INT8U Capacity[2];					//0.1 Step
		INT8U DcVolt[2];					//0.1 Step
		INT8U Vswr[2];						//0.01 Step
	} Amp_Sts;
	
	struct {
		INT8U OverTempLmt[2];				//0.1 Step
		INT8U OverTempRecoveryLmt[2];		//0.1 Step
		INT8U OverPowerLmt[2];				//0.1 Step
		INT8U ReturnLossLmt[2];				//0.1 Step
		INT8U ReturnLossRecoveryLmt[2];		//0.1 Step
	} Amp_Threshold;
	
	struct {
		INT8U FwdPwrOffset[2];				//0.1 Step
		INT8U Rs[2];
		INT8U FeedBack0Offset[2];			//0.1 Step
		INT8U FeedBack1Offset[2];			//0.1 Step
		INT8S Rx0InPwrOffset[2];			//0.1 Step
		INT8S Rx0OutPwrOffset[2];			//0.1 Step
		INT8S Rx1InPwrOffset[2];			//0.1 Step
		INT8S Rx1OutPwrOffset[2];			//0.1 Step
		INT8U Tx0DelayOffset[2];			//0.01 Step	
		INT8U Tx1DelayOffset[2];			//0.01 Step	
		INT8U Rx0DelayOffset[2];			//0.01 Step	
		INT8U Rx1DelayOffset[2];			//0.01 Step	
	} Amp_Offset;

	INT8U Reserved[10];
	
	union {
		INT8U Data[4];
		struct {
			// 0 Path
			INT8U Rx0OverInAlm		:1;
			INT8U Cw0PllAlm			:1;
			INT8U Rx0DeviceAlm 		:1; 
			INT8U RS1 				:1;
			
			INT8U Rx0PllAlm 		:1; 
			INT8U Fb0PllAlm 		:1;
			INT8U Rx0PathEn			:1;	
			INT8U RS2				:1;

			INT8U 					:1;
			INT8U 					:1;
			INT8U 					:1; 
			INT8U 					:1;
			
			INT8U 					:1; 
			INT8U 					:1;
			INT8U 					:1;	
			INT8U 					:1;			
			// 1 Path
			INT8U Rx1OverInAlm		:1;
			INT8U Cw1PllAlm			:1;
			INT8U Rx1DeviceAlm 		:1; 
			INT8U RS3 				:1;
			
			INT8U Rx1PllAlm 		:1; 
			INT8U Fb1PllAlm 		:1;
			INT8U Rx1PathEn			:1;	
			INT8U RS4				:1;
		} Bit;
	} Amp_TRxPathAlm;	

	struct {
		// 0 Path
		INT8U Tx0Attn;						//0.5 Step
		INT8U Tx0TplAttn;					//0.5 Step
		INT8U Tx0OffsetAttn;				//0.5 Step
		INT8S Tx0TempAttn;					//0.5 Step
		INT8U Fb0Attn;						//0.5 Step
		INT8U Fb0OffsetAttn;				//0.5 Step
		INT8S Fb0TempAttn;					//0.5 Step
		INT8S Fb0Pwr[2];					//0.1 Step
		INT8U Tx0PllFreq[4];				//KHz
		INT8U Rx0OutPwr[2];					//0.1 Step	
		INT8S Rx0InPwr[2];
		INT8U Rx0AlcLvl[2];					//0.1 Step	
		INT8U Rx0SDLvl[2];					//0.1 Step	
		INT8U Rx0Attn;						//0.5 Step
		INT8U Rx0OffsetAttn;				//0.5 Step
		INT8S Rx0TempAttn;					//0.5 Step
		INT8U Rx0AlcAttn;					//0.5 Step	
		INT8U Rx0GainBalance;				//
		INT8U Rx0AlcOnOff;
		INT8U Rx0GainBalanceOnOff;
		INT8U Fb0PllFreq[4];
		INT8U Rx0PllFreq[4];
		INT8U Rx0PwrVoltage[2];
		INT8U Cw0OnOff;
		INT8U Cw0PllFreq[4];
		INT8U Rs0[10];
		// 1 Path
		INT8U Tx1Attn;						//0.5 Step
		INT8U Tx1TplAttn;					//0.5 Step
		INT8U Tx1OffsetAttn;				//0.5 Step
		INT8S Tx1TempAttn;					//0.5 Step
		INT8U Fb1Attn;						//0.5 Step
		INT8U Fb1OffsetAttn;				//0.5 Step
		INT8S Fb1TempAttn;					//0.5 Step
		INT8S Fb1Pwr[2];					//0.1 Step
		INT8U Tx1PllFreq[4];				//KHz
		INT8U Rx1OutPwr[2];					//0.1 Step	
		INT8S Rx1InPwr[2];
		INT8U Rx1AlcLvl[2];					//0.1 Step	
		INT8U Rx1SDLvl[2];					//0.1 Step	
		INT8U Rx1Attn;						//0.5 Step
		INT8U Rx1OffsetAttn;				//0.5 Step
		INT8S Rx1TempAttn;					//0.5 Step
		INT8U Rx1AlcAttn;					//0.5 Step	
		INT8U Rx1GainBalance;				//
		INT8U Rx1AlcOnOff;
		INT8U Rx1GainBalanceOnOff;
		INT8U Fb1PllFreq[4];
		INT8U Rx1PllFreq[4];
		INT8U Rx1PwrVoltage[2];
		INT8U Cw1OnOff;
		INT8U Cw1PllFreq[4];
		INT8U Rs1[10];

		// Common
		INT8U TempCompOnOff;
		INT8U AutoSDOnOff;	
		INT8U AttnPariOnOff;	 
		INT8U AmpFwDlState[2];		
	} Amp_TRxPathSts;	

	
}__attribute__((packed)) ST_PAU_STATUS; 

typedef struct __AMP_CTRL
{
	union {
		INT8U Data;
		struct {
			INT8U FwdAmpOnOff					:1;
			INT8U AmpReset						:1;
			INT8U InventoryData					:1;
		} ;
	} Flag; 
	INT8U FwdAmpOnOff;
	
	ST_ModuleInformCtrl InventoryData;
	
} __attribute__((packed)) ST_AMP_CTRL;

typedef struct __AMP_THRESHOLD_FLAG
{
	union {
		INT8U Data[PAU_THRESHOLD_FLAG];
		struct {
			// 0
			INT8U Fb0PwrOffset				:1;
			INT8U 							:1;
			INT8U TxPwrOffset 				:1;
			INT8U ReturnLossRecoveryLmt		:1;
			
			INT8U ReturnLossLmt				:1;
			INT8U OverPowerLmt 				:1;
			INT8U OverTempRecoveryLmt		:1;
			INT8U OverTempLmt				:1;
			// 1
			INT8U Rx0DelayOffset			:1;
			INT8U Tx1DelayOffset			:1;
			INT8U Tx0DelayOffset			:1;
			INT8U Rx1OutPwrOffset			:1;
			
			INT8U Rx1InPwrOffset			:1;
			INT8U Rx0OutPwrOffset			:1;
			INT8U Rx0InPwrOffset			:1;
			INT8U Fb1PwrOffset				:1;
			// 2
			INT8U 							:7;
			INT8U Rx1DelayOffset			:1;
		} ;
	} ; 
}__attribute__((packed)) ST_AMP_THRESHOLD_FLAG;

typedef struct __AMP_THRESHOLD{
	ST_AMP_THRESHOLD_FLAG Flag;
	INT8U OverTempLmt[2];
	INT8U OverTempRecoveryLmt[2];
	INT8U OverPowerLmt[2];
	INT8U ReturnLossLmt[2];
	INT8U ReturnLossRecoveryLmt[2];
	INT8U TxPwrOffset[2];
	INT8U Reserved[2];
	INT8U Fb0PwrOffset[2];
	INT8U Fb1PwrOffset[2];
	INT8U Rx0InPwrOffset[2];
	INT8U Rx0OutPwrOffset[2];
	INT8U Rx1InPwrOffset[2];
	INT8U Rx1OutPwrOffset[2];
	INT8U Tx0DelayOffset[2];
	INT8U Tx1DelayOffset[2];
	INT8U Rx0DelayOffset[2];
	INT8U Rx1DelayOffset[2];
	
} __attribute__((packed)) ST_AMP_THRESHOLD;

typedef struct __AMP_TRXPATH_FLAG
{
	union {
		INT8U Data[PAU_TRX_FLAG];
		struct {
			// 0
			INT8U Rx0SDLvl				:1;
			INT8U Rx0AlcLvl 			:1;
			INT8U Tx0PllFreq			:1;
			INT8U Fb0OffsetAttn			:1;

			INT8U Fb0Attn				:1;
			INT8U Tx0OffsetAttn 		:1;	
			INT8U Tx0TplAttn			:1;
			INT8U Tx0Attn				:1;		//3
			// 1
			INT8U Cw0OnOff				:1;
			INT8U Rx0PllFreq			:1;
			INT8U Fb0PllFreq			:1;
			INT8U Rx0GainBalanceOnOff	:1;

			INT8U Rx0AlcOnOff			:1;
			INT8U Rx0GainBalance		:1;
			INT8U Rx0OffsetAttn 		:1;
			INT8U Rx0Attn				:1;
			// 2
			INT8U RS0					:6;
			INT8U Rx0PathEn				:1;
			INT8U Cw0PllFreq			:1;
			// 3
			INT8U Rx1SDLvl				:1;
			INT8U Rx1AlcLvl 			:1;
			INT8U Tx1PllFreq			:1;
			INT8U Fb1OffsetAttn			:1;

			INT8U Fb1Attn				:1;
			INT8U Tx1OffsetAttn 		:1;	
			INT8U Tx1TplAttn			:1;
			INT8U Tx1Attn				:1;		//3
			// 4
			INT8U Cw1OnOff				:1;
			INT8U Rx1PllFreq			:1;
			INT8U Fb1PllFreq			:1;
			INT8U Rx1GainBalanceOnOff	:1;

			INT8U Rx1AlcOnOff			:1;
			INT8U Rx1GainBalance		:1;
			INT8U Rx1OffsetAttn 		:1;
			INT8U Rx1Attn				:1;
			// 5
			INT8U RS1					:6;
			INT8U Rx1PathEn				:1;
			INT8U Cw1PllFreq			:1;
			// 6
			INT8U 						:1;
			INT8U 						:1;
			INT8U 						:1;
			INT8U 						:1;
			
			INT8U 						:1;
			INT8U AttnPariOnOff			:1;
			INT8U AutoSDOnOff			:1;
			INT8U TempCompOnOff			:1;
		} ;
	} ; 
} __attribute__((packed)) ST_AMP_TRXPATH_FLAG;




typedef struct __AMP_TRXPATH
{
	ST_AMP_TRXPATH_FLAG Flag;
	// 0 Path
	INT8U Tx0Attn;					
	INT8U Tx0TplAttn;
	INT8U Tx0OffsetAttn;	
	INT8U Fb0Attn;					
	INT8U Fb0OffsetAttn;	 
	INT8U Tx0PllFreq[4];		
	INT8U Rx0AlcLvl[2]; 		
	INT8U Rx0SDLvl[2];			
	INT8U Rx0Attn;			
	INT8U Rx0OffsetAttn;	 
	INT8U Rx0GainBalance;
	INT8U Rx0AlcOnOff;
	INT8U Rx0GainBalanceOnOff;
	INT8U Fb0PllFreq[4];		
	INT8U Rx0PllFreq[4];	
	INT8U Cw0OnOff;
	INT8U Cw0PllFreq[4];
	INT8U Rx0PathEn; 
	INT8U Reserved0[10];
	// 1 Path
	INT8U Tx1Attn;					
	INT8U Tx1TplAttn;
	INT8U Tx1OffsetAttn;	
	INT8U Fb1Attn;					
	INT8U Fb1OffsetAttn;	 
	INT8U Tx1PllFreq[4];		
	INT8U Rx1AlcLvl[2]; 		
	INT8U Rx1SDLvl[2];			
	INT8U Rx1Attn;			
	INT8U Rx1OffsetAttn;	 
	INT8U Rx1GainBalance;
	INT8U Rx1AlcOnOff;
	INT8U Rx1GainBalanceOnOff;
	INT8U Fb1PllFreq[4];		
	INT8U Rx1PllFreq[4];	
	INT8U Cw1OnOff;
	INT8U Cw1PllFreq[4];
	INT8U Rx1PathEn; 
	INT8U Reserved1[10];

	INT8U TempCompOnOff;
	INT8U AutoSDOnOff;
	INT8U AttnPariOnOff;	 
} __attribute__((packed)) ST_AMP_TRXPATH;


typedef struct __AMP_FWAPPLYFLAG
{
	union {
		INT8U Data;
		struct {
			INT8U FwApply				:1;		//3
		} ;
	} ; 
} __attribute__((packed)) ST_AMP_FWAPPLYFLAG;

typedef struct __AMP_FWAPPLY
{
	ST_AMP_FWAPPLYFLAG Flag;
	INT8U FwApply[2]; 		
	
	
} __attribute__((packed)) ST_AMP_FWAPPLY;

typedef struct __PAU_CTRL
{
	INT32U Index;

	ST_AMP_CTRL 			Amp_Ctrl;
	ST_AMP_THRESHOLD 		Amp_Threshold;
	ST_AMP_TRXPATH			Amp_TRxPath;

	ST_AMP_FWAPPLY			Amp_FwApply;	//2015-11-04
} __attribute__((packed)) ST_PAU_CTRL; 



typedef struct __PAU_INFO_STATUS
{		
	INT8U AmpKind;
	INT8U AmpType[2];
	INT8U AmpSupplier;
	INT8U AmpManufacture;
	INT8U Amp_VER;
	INT8U Amp_SerialNum[4];
	INT8U Amp_ManufactureTime[3];
	INT8U Amp_ERP_Code[15];
	INT8U Amp_ManufactureMode[4];
	INT8U Amp_Ver2[3];			//2015-11-04
}__attribute__((packed)) ST_PAU_INFO_STATUS; 

typedef struct __PAU_INFO_CONTROL
{
	
	union {
		INT8U Data;
		struct {
			INT8U ManufactureTime 	:1;
			INT8U Amp_SerialNum		:1;
			INT8U Amp_VER 			:1;
			INT8U AmpManufacture	:1;
			INT8U AmpSupplier		:1;
			INT8U AmpType			:1;
			INT8U AmpKind			:1;
		} Bit;
	}	Amp_Flag1;		


	union {
		INT8U Data;
		struct {
			INT8U Rs				:4;
			INT8U AmpManufactureMode:1;
			INT8U ERP_Code			:1;
		} Bit;
	}	Amp_Flag2;		

	ST_PAU_INFO_STATUS AmpSetData;

}__attribute__((packed)) ST_PAU_INFO_CONTROL; 

#endif // _AMP_STRUCT_H_
