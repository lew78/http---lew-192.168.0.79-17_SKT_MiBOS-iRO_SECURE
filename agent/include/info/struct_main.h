#ifndef _MAIN_STRUCT_H_
#define _MAIN_STRUCT_H_


typedef union __IRO_AlmDataStr
{
	INT8U Data[32];
	struct {
		/////////////////////////////////////////////////////////////////
		// 0. Env
		INT8U BatteryLow						:1;	//0x020B
		INT8U StsConFail						:1;	//0x020A
		INT8U DC0Fail							:1;	//0x0209
		INT8U ACFail							:1;	//0x0208

		INT8U Fan2Fail							:1;	//0x0205	Psu Fan
		INT8U 									:1;	//2017-06-21 	FanFan1Fail							:1;	//0x0204	Ext Fan
		INT8U TempUpperLmt						:1;	//0x0202
		INT8U DoorOpen							:1;	//0x0200
		/////////////////////////////////////////////////////////////////
		// 1
		INT8U Dc1Ripple							:1; //0x020C	//2025 pncr 25-12-03
		INT8U Dc1Fan							:1; //0x020D	//2025 pncr 25-12-03
		INT8U 									:1;							
		INT8U ExtFanMimoAlm						:1; //0x1E77	//2017-06-21 Fan	
		
		INT8U ExtFanSisoAlm						:1; //0x1E76	//2017-06-21 Fan
		INT8U BatteryFail						:1;	//0x1E1A
		INT8U LbsLDOff							:1;	//0x0255 
		INT8U Pp2sSignalSts						:1;	//0x0253	
		/////////////////////////////////////////////////////////////////
		// 2. Optic
		INT8U ExtBip0Alarm						:1; //0x113F
		INT8U ExtPD0LowerLmt					:1;	//0x0329
		INT8U ExtPD0Fail						:1; //0x0326
		INT8U ExtLD0Fail						:1;	//0x0320
		
		INT8U Bip0Alarm							:1; //0x1148
		INT8U PD0LowerLmt						:1;	//0x030F
		INT8U PD0Fail							:1; //0x030C
		INT8U LD0Fail							:1;	//0x0300
		/////////////////////////////////////////////////////////////////
		// 3
		INT8U 									:1; 
		INT8U 									:1;	
		INT8U 									:1; 
		INT8U 									:1; 
		
		INT8U 									:1; 
		INT8U 									:1;	
		INT8U 									:1; 
		INT8U 									:1; 
		/////////////////////////////////////////////////////////////////
		// 4
		INT8U 									:1; 
		INT8U 									:1;	
		INT8U 									:1; 
		INT8U 									:1; 
		
		INT8U 									:1; 
		INT8U 									:1;	
		INT8U 									:1; 
		INT8U 									:1; 
		/////////////////////////////////////////////////////////////////
		// 5. Drive Amp
		INT8U LocalFail_WLte21_M				:1;	//0x2155, Mimo Type Only	
		INT8U DrvRvsAmpOnOff_WLte21_M			:1;	//0x2159, Mimo Type Only
		INT8U RvsAmpFail_WLte21_M				:1;	//0x2153, Mimo Type Only	
		INT8U FwdAmpFail_WLte21_M				:1;	//0x2149, Mimo Type Only	
		
		INT8U LocalFail_WLte21_S				:1;	//0x2154	
		INT8U DrvRvsAmpOnOff_WLte21_S			:1;	//0x2158	
		INT8U RvsAmpFail_WLte21_S				:1;	//0x2152	
		INT8U FwdAmpFail_WLte21_S				:1;	//0x2148	
		/////////////////////////////////////////////////////////////////
		// 6
		INT8U LocalFail_Lte08_M					:1; //0x0439, Mimo Type Only
		INT8U DrvRvsAmpOnOff_Lte08_M			:1; //0x0453, Mimo Type Only	
		INT8U RvsAmpFail_Lte08_M				:1; //0x0449, Mimo Type Only	
		INT8U FwdAmpFail_Lte08_M				:1; //0x0448, Mimo Type Only	
		
		INT8U LocalFail_2G_Lte08_S				:1; //0x0436
		INT8U DrvRvsAmpOnOff_2G_Lte08_S			:1; //0x0432
		INT8U RvsAmpFail_2G_Lte08_S				:1; //0x047D
		INT8U FwdAmpFail_2G_Lte08_S				:1; //0x047A
		/////////////////////////////////////////////////////////////////
		// 7
		INT8U LocalFail_Lte18_M					:1; //0x2166, Mimo Type Only
		INT8U DrvRvsAmpOnOff_Lte18_M			:1; //0x2168, Mimo Type Only	
		INT8U RvsAmpFail_Lte18_M				:1; //0x2137, Mimo Type Only	
		INT8U FwdAmpFail_Lte18_M				:1; //0x047C, Mimo Type Only	
		
		INT8U LocalFail_Lte18_S					:1; //0x215C
		INT8U DrvRvsAmpOnOff_Lte18_S			:1; //0x2167
		INT8U RvsAmpFail_Lte18_S				:1; //0x2123
		INT8U FwdAmpFail_Lte18_S				:1; //0x047B
		/////////////////////////////////////////////////////////////////
		// 8
		INT8U LocalFail_Lte26_20M_M				:1; //0x2157, Mimo Type Only
		INT8U DrvRvsAmpOnOff_Lte26_20M_M		:1; //0x215B, Mimo Type Only
		INT8U RvsAmpFail_Lte26_20M_M			:1; //0x214F, Mimo Type Only
		INT8U 									:1;	
		
		INT8U LocalFail_Lte26_20M_S				:1; //0x2156
		INT8U DrvRvsAmpOnOff_Lte26_20M_S		:1; //0x215A
		INT8U RvsAmpFail_Lte26_20M_S			:1; //0x214E
		INT8U FwdAmpFail_Lte26_20M_10M_S		:1;	//0x2177, Mimo Type Only	
		/////////////////////////////////////////////////////////////////
		// 9
		INT8U LocalFail_Lte26_10M_M				:1; //0x2174, Mimo Type Only
		INT8U DrvRvsAmpOnOff_Lte26_10M_M		:1; //0x2172, Mimo Type Only
		INT8U RvsAmpFail_Lte26_10M_M			:1; //0x216E, Mimo Type Only
		INT8U 									:1; 		
		
		INT8U LocalFail_Lte26_10M_S				:1; //0x2173
		INT8U DrvRvsAmpOnOff_Lte26_10M_S		:1; //0x2171
		INT8U RvsAmpFail_Lte26_10M_S			:1; //0x216D
		INT8U FwdAmpFail_Lte26_20M_10M_M		:1;	//0x2178, Mimo Type Only	
		/////////////////////////////////////////////////////////////////
		// 10
		INT8U 									:1;	
		INT8U 									:1;	
		INT8U 									:1;	
		INT8U 									:1;	
		
		INT8U 									:1;	
		INT8U 									:1;	
		INT8U 									:1;	
		INT8U 									:1;	
		/////////////////////////////////////////////////////////////////
		// 11
		INT8U 									:1;	
		INT8U 									:1;	
		INT8U 									:1;	
		INT8U 									:1;	
		
		INT8U 									:1;	
		INT8U 									:1;	
		INT8U 									:1;	
		INT8U 									:1;	
		/////////////////////////////////////////////////////////////////
		// 12. Forward
		INT8U FwdOutLowerLmt_Lte08_M			:1;	//0x1B02, Mimo Type Only
		INT8U FwdOutUpperLmt_Lte08_M			:1;	//0x1B01, Mimo Type Only
		INT8U FwdOutLowerLmt_2G_Lte08_S			:1;	//0x1B3C
		INT8U FwdOutUpperLmt_2G_Lte08_S			:1;	//0x0574
		INT8U FwdOutLowerLmt_WLte21_M			:1;	//0x2256, Mimo Type Only 
		INT8U FwdOutUpperLmt_WLte21_M			:1;	//0x2255, Mimo Type Only 
		INT8U FwdOutLowerLmt_WLte21_S			:1;	//0x2252 
		INT8U FwdOutUpperLmt_WLte21_S			:1;	//0x2251 
		/////////////////////////////////////////////////////////////////
		// 13
		INT8U FwdOutLowerLmt_Lte26_20M_10M_M	:1;	//0x2E22, Mimo Type Only
		INT8U FwdOutUpperLmt_Lte26_20M_10M_M	:1;	//0x2E21, Mimo Type Only
		INT8U FwdOutLowerLmt_Lte26_20M_10M_S	:1;	//0x2E1E
		INT8U FwdOutUpperLmt_Lte26_20M_10M_S	:1;	//0x2E1D
		INT8U FwdOutLowerLmt_Lte18_M			:1;	//0x1B47, Mimo Type Only 
		INT8U FwdOutUpperLmt_Lte18_M			:1;	//0x1B46, Mimo Type Only
		INT8U FwdOutLowerLmt_Lte18_S			:1;	//0x056E 
		INT8U FwdOutUpperLmt_Lte18_S			:1;	//0x056D 
		/////////////////////////////////////////////////////////////////
		// 14
		INT8U 									:1;	
		INT8U 									:1;	
		INT8U 									:1;	
		INT8U 									:1;	
		
		INT8U 									:1;	
		INT8U 									:1;	
		INT8U 									:1;	
		INT8U 									:1;	
		/////////////////////////////////////////////////////////////////
		// 15. Reverse
		INT8U 									:1;	
		INT8U 									:1;	
		INT8U RvsOverIn_Lte18_M					:1;	//0x2872, Mimo Type Only
		INT8U RvsOverIn_Lte18_S					:1;	//0x2871

		INT8U RvsOverIn_Lte08_M					:1;	//0x1C21, Mimo Type Only
		INT8U RvsOverIn_2G_Lte08_S				:1;	//0x066C
		INT8U RvsOverIn_WLte21_M				:1;	//0x2822, Mimo Type Only
		INT8U RvsOverIn_WLte21_S				:1;	//0x2821
		/////////////////////////////////////////////////////////////////
		// 16
		INT8U Rssi_High_Lte08_M					:1;	// 0x2D41	//2021-09-24	
		INT8U Rssi_High_Lte08_S					:1;	// 0x2D3B	//2021-09-24
		INT8U Rssi_High_Lte21_M					:1;	// 0x2D43	//2021-09-24:11-25		INT8U Rssi_High_WLte21_M				:1;	// 0x2D43	//2021-09-24
		INT8U Rssi_High_Lte21_S					:1;	// 0x2D3E	//2021-09-24:11-25		INT8U Rssi_High_WLte21_S				:1;	// 0x2D3E	//2021-09-24

		INT8U RvsOverIn_Lte26_10M_M				:1;	//0x287F, Mimo Type Only
		INT8U RvsOverIn_Lte26_10M_S				:1;	//0x287E
		INT8U RvsOverIn_Lte26_20M_M				:1;	//0x2824, Mimo Type Only
		INT8U RvsOverIn_Lte26_20M_S				:1;	//0x2823
		/////////////////////////////////////////////////////////////////
		// 17
		INT8U Rssi_High_Lte26_10M_M				:1;	// 0x2D45	//2021-09-24
		INT8U Rssi_High_Lte26_10M_S				:1;	// 0x2D40	//2021-09-24
		INT8U Rssi_High_Lte26_20M_M				:1;	// 0x2D44	//2021-09-24
		INT8U Rssi_High_Lte26_20M_S				:1;	// 0x2D3F	//2021-09-24
		
		INT8U Rssi_High_3G_M					:1;	// 0x2D49	//2021-09-24:11-25										
		INT8U Rssi_High_3G_S					:1;	// 0x2D3D	//2021-09-24:11-25										
		INT8U Rssi_High_Lte18_M					:1;	// 0x2D42	//2021-09-24
		INT8U Rssi_High_Lte18_S					:1;	// 0x2D3C	//2021-09-24
		/////////////////////////////////////////////////////////////////
		// 18. AMP
		INT8U									:1;
		INT8U FwdAmpDeviceFail_WLte21_S			:1;	//0x1F49
		INT8U FwdAmpDCFail_WLte21_S				:1;	//0x1F4C
		INT8U FwdAmpLinkFail_WLte21_S			:1;	//0x1F4B

		INT8U FwdAmpOnOff_WLte21_S				:1;	//0x1F44
		INT8U FwdAmpVSWRFail_WLte21_S			:1;	//0x1F42
		INT8U FwdAmpHighTempFail_WLte21_S		:1;	//0x1F41
		INT8U FwdAmpOvrPwrFail_WLte21_S			:1;	//0x1F40
		/////////////////////////////////////////////////////////////////
		// 19
		INT8U									:1;
		INT8U FwdAmpDeviceFail_WLte21_M			:1;	//0x1F59, Mimo Type Only
		INT8U FwdAmpDCFail_WLte21_M				:1;	//0x1F5C, Mimo Type Only
		INT8U FwdAmpLinkFail_WLte21_M			:1;	//0x1F5B, Mimo Type Only

		INT8U FwdAmpOnOff_WLte21_M				:1;	//0x1F54, Mimo Type Only
		INT8U FwdAmpVSWRFail_WLte21_M			:1;	//0x1F52, Mimo Type Only
		INT8U FwdAmpHighTempFail_WLte21_M		:1;	//0x1F51, Mimo Type Only
		INT8U FwdAmpOvrPwrFail_WLte21_M			:1;	//0x1F50, Mimo Type Only
		/////////////////////////////////////////////////////////////////
		// 20
		INT8U									:1;
		INT8U FwdAmpDeviceFail_2G_Lte08_S		:1;	//0x0779
		INT8U FwdAmpDCFail_2G_Lte08_S			:1;	//0x077C
		INT8U FwdAmpLinkFail_2G_Lte08_S			:1;	//0x077B

		INT8U FwdAmpOnOff_2G_Lte08_S			:1;	//0x0774
		INT8U FwdAmpVSWRFail_2G_Lte08_S			:1;	//0x0772
		INT8U FwdAmpHighTempFail_2G_Lte08_S		:1;	//0x0771
		INT8U FwdAmpOvrPwrFail_2G_Lte08_S		:1;	//0x0770
		/////////////////////////////////////////////////////////////////
		// 21
		INT8U									:1;
		INT8U FwdAmpDeviceFail_Lte08_M			:1;	//0x1F09, Mimo Type Only
		INT8U FwdAmpDCFail_Lte08_M				:1;	//0x1F0C, Mimo Type Only
		INT8U FwdAmpLinkFail_Lte08_M			:1;	//0x1F0B, Mimo Type Only

		INT8U FwdAmpOnOff_Lte08_M				:1;	//0x1F04, Mimo Type Only
		INT8U FwdAmpVSWRFail_Lte08_M			:1;	//0x1F02, Mimo Type Only
		INT8U FwdAmpHighTempFail_Lte08_M		:1;	//0x1F01, Mimo Type Only
		INT8U FwdAmpOvrPwrFail_Lte08_M			:1;	//0x1F00, Mimo Type Only
		/////////////////////////////////////////////////////////////////
		// 22
		INT8U									:1;
		INT8U FwdAmpDeviceFail_Lte18_S			:1;	//0x076A
		INT8U FwdAmpDCFail_Lte18_S				:1;	//0x076D
		INT8U FwdAmpLinkFail_Lte18_S			:1;	//0x076C

		INT8U FwdAmpOnOff_Lte18_S				:1;	//0x0765
		INT8U FwdAmpVSWRFail_Lte18_S			:1;	//0x0763
		INT8U FwdAmpHighTempFail_Lte18_S		:1;	//0x0762
		INT8U FwdAmpOvrPwrFail_Lte18_S			:1;	//0x0761
		/////////////////////////////////////////////////////////////////
		// 23
		INT8U									:1;
		INT8U FwdAmpDeviceFail_Lte18_M			:1;	//0x1F19, Mimo Type Only
		INT8U FwdAmpDCFail_Lte18_M				:1;	//0x1F1C, Mimo Type Only
		INT8U FwdAmpLinkFail_Lte18_M			:1;	//0x1F1B, Mimo Type Only

		INT8U FwdAmpOnOff_Lte18_M				:1;	//0x1F14, Mimo Type Only
		INT8U FwdAmpVSWRFail_Lte18_M			:1;	//0x1F12, Mimo Type Only
		INT8U FwdAmpHighTempFail_Lte18_M		:1;	//0x1F11, Mimo Type Only
		INT8U FwdAmpOvrPwrFail_Lte18_M			:1;	//0x1F10, Mimo Type Only
		/////////////////////////////////////////////////////////////////
		// 24
		INT8U									:1;
		INT8U FwdAmpDeviceFail_Lte26_S			:1;	//0x1F69
		INT8U FwdAmpDCFail_Lte26_S				:1;	//0x1F6C
		INT8U FwdAmpLinkFail_Lte26_S			:1;	//0x1F6B
		
		INT8U FwdAmpOnOff_Lte26_S				:1;	//0x1F64
		INT8U FwdAmpVSWRFail_Lte26_S			:1;	//0x1F62
		INT8U FwdAmpHighTempFail_Lte26_S		:1;	//0x1F61
		INT8U FwdAmpOvrPwrFail_Lte26_S			:1;	//0x1F60
		/////////////////////////////////////////////////////////////////
		// 25
		INT8U									:1;
		INT8U FwdAmpDeviceFail_Lte26_M			:1;	//0x1F79, Mimo Type Only
		INT8U FwdAmpDCFail_Lte26_M				:1;	//0x1F7C, Mimo Type Only
		INT8U FwdAmpLinkFail_Lte26_M			:1;	//0x1F7B, Mimo Type Only
		
		INT8U FwdAmpOnOff_Lte26_M				:1;	//0x1F74, Mimo Type Only
		INT8U FwdAmpVSWRFail_Lte26_M			:1;	//0x1F72, Mimo Type Only
		INT8U FwdAmpHighTempFail_Lte26_M		:1;	//0x1F71, Mimo Type Only
		INT8U FwdAmpOvrPwrFail_Lte26_M			:1;	//0x1F70, Mimo Type Only
		/////////////////////////////////////////////////////////////////
		// 26. DPD
		INT8U DpdMdlAlm_Lte26_M					:1;	//0x1D74, Mimo Type Only	
		INT8U DpdMdlAlm_Lte26_S					:1;	//0x1D73	
		INT8U DpdMdlAlm_Lte18_M					:1;	//0x1D1A, Mimo Type Only	
		INT8U DpdMdlAlm_Lte18_S					:1;	//0x1D19	

		INT8U DpdMdlAlm_Lte08_M					:1;	//0x1D18, Mimo Type Only	
		INT8U DpdMdlAlm_2G_Lte08_S				:1;	//0x1D17	
		INT8U DpdMdlAlm_WLte21_M				:1;	//0x1D72, Mimo Type Only	
		INT8U DpdMdlAlm_WLte21_S				:1;	//0x1D71
		/////////////////////////////////////////////////////////////////
		// 27. Delay
		INT8U 									:1;	
		INT8U 									:1;	
		INT8U 									:1;	
		INT8U 									:1;	
		
		INT8U DelayMeasreFail_Lte21_S			:1;	//0x2021
		INT8U DelayMeasreFail_Lte26_S			:1;	//0x2022
		INT8U DelayMeasreFail_Lte18_S			:1;	//0x201D
		INT8U DelayMeasreFail_Lte08_S			:1;	//0x0D44
		/////////////////////////////////////////////////////////////////
		// 28
		INT8U 									:1;	
		INT8U 									:1;	
		INT8U 									:1;	
		INT8U 									:1;	
		
		INT8U 									:1;	
		INT8U 									:1;	
		INT8U 									:1;	
		INT8U 									:1;	
		/////////////////////////////////////////////////////////////////
		// 29. ETC
		INT8U PayloadOffNotiAlm					:1;	//0x2B62	//2025 pncr 25-12-03
		INT8U									:1;
		INT8U									:1;
		INT8U PsuLinkFail						:1;	//0x1E61

		INT8U DigtalBDLinkFail_M				:1; //0x1E62
		INT8U DigtalBDLinkFail 					:1;	//0x1D3B
		INT8U DigtalBDFail						:1;	//0x0929
		INT8U LinkFail							:1;	//0x0900
		/////////////////////////////////////////////////////////////////
		// 30
		INT8U SuppressionReset_DigitalBoard     :1;	//0x2336
		INT8U SuppressionReset_PDAlarm          :1;	//0x2335
		INT8U SuppressionReset_LinkFail         :1;	//0x2334
		INT8U 									:1;	

		INT8U AutoReset_DigitalBoard            :1;	//0x2330	
		INT8U AutoReset_PDAlarm                 :1;	//0x232F
		INT8U AutoReset_LinkFail                :1;	//0x232E
		INT8U RvsSpurious                       :1; //0x232D	
		/////////////////////////////////////////////////////////////////
		// 31
		INT8U TypeMissmatch						:1;	//0x1E65	//2017-04-24 TypeMissmatch
		INT8U AmpStandbyModeEmergencyClearOnOff	:1;	//0x0845	//2019-05-26 AMP,Mimo Standby mode
		INT8U 									:1;	
		INT8U 									:1;	
		
		INT8U 									:1;	
		INT8U SuppressionReset_RvsSpurious		:1;	//0x2B61	//2018-05-29 2018 PNCR	//2018-04-18 Rvs Spurios Supperssion
		INT8U IntSpurious						:1;	//0x2D0E
		INT8U AirSpurious						:1;	//0x2D0C
		/////////////////////////////////////////////////////////////////
	};
} __attribute__((packed)) ST_IRO_AlmDataStr;



typedef struct __ModuleInform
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
} __attribute__((packed)) ST_ModuleInform;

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

	INT8U SfpExt0_Kind;
	INT8U SfpExt0_Type[2];
	INT8U SfpExt0_Supplier;
	INT8U SfpExt0_Manufacture;

	INT8U SfpExt0_SW_Verion;
	INT8U SfpExt0_SerialNo[4];

	INT8U SfpExt0_Manufacture_Date[3];
	INT8U SfpExt0_ERP_Code[15];
	INT8U SfpExt0_Manufacture_Mode[4];


	INT8U SfpExt1_Kind;
	INT8U SfpExt1_Type[2];
	INT8U SfpExt1_Supplier;
	INT8U SfpExt1_Manufacture;

	INT8U SfpExt1_SW_Verion;
	INT8U SfpExt1_SerialNo[4];

	INT8U SfpExt1_Manufacture_Date[3];
	INT8U SfpExt1_ERP_Code[15];
	INT8U SfpExt1_Manufacture_Mode[4];
		
} __attribute__((packed)) ST_OduModuleInform;


typedef union __ModuleFlag
{
	INT8U Data[2];
	struct {
		INT8U LNA_Div		:1; 	
		INT8U LNA_Main		:1;
		INT8U Amp_3G		:1;
		INT8U Amp_2G		:1; 
		INT8U RACK			:1;
		INT8U PSU			:1; 
		INT8U ORU			:1;
		INT8U RCU			:1;		//7

		INT8U UDC_WCDMA		:1; 	
		INT8U UDC_DUO		:1;
		INT8U DPD			:1;
		INT8U ODU			:1; 
		INT8U LNA_W1		:1;
		INT8U LNA_W0		:1; 
		INT8U Amp_WI		:1;
		INT8U MUX			:1; 	//7 
	};
} __attribute__((packed)) ST_ModuleFlag;

#define INVENTORY_RCU_INDEX 			0
#define INVENTORY_ODU_INDEX 			1
#define INVENTORY_PSU_INDEX 			2
#define INVENTORY_PAU_CDMA_INDEX 		3
#define INVENTORY_PAU_WCDMA_INDEX 		4
#define INVENTORY_PAU_LTE_M_INDEX 		5
#define INVENTORY_PAU_LTE_A_INDEX 		6
#define INVENTORY_PAU_LTE_A_M_INDEX 	7
#define INVENTORY_PAU_WIBRO_INDEX 		8

typedef union __ModuleInformCtrlFlag
{
	INT8U Data[2];
#if 1
	struct {
		INT8U DTU_M			:1;
		INT8U PAU_LTE26_S	:1;
		INT8U PAU_LTE18_S	:1;
		INT8U PAU_WLTE21_S	:1;
		
		INT8U PAU_2G_LTE08_S:1;
		INT8U DTU_S			:1;
		INT8U PSU			:1;
		INT8U RCU			:1;
	
		INT8U 				:1;
		INT8U 				:1;
		INT8U 				:1;
		INT8U 				:1;
		
		INT8U PAU_LTE26_M	:1;
		INT8U PAU_LTE18_M	:1;
		INT8U PAU_WLTE21_M	:1;
		INT8U PAU_LTE08_M	:1;

		
	};
#endif /* NEVER */
	
#ifdef NEVER
	struct {
		INT8U DTU_M			:1;
		INT8U PAU_LTE26_M	:1;
		INT8U PAU_LTE26_S	:1;
		INT8U PAU_WLTE21_M	:1;
		
		INT8U PAU_WLTE21_S	:1;
		INT8U DTU_S			:1;
		INT8U PSU			:1;
		INT8U RCU			:1;

		INT8U PAU_2G_LTE08_S	:1;
		INT8U PAU_LTE18_S		:1;
		INT8U PAU_LTE08_M		:1;
		INT8U PAU_LTE18_M		:1;

		
	};
#endif /* NEVER */
}__attribute__((packed)) ST_ModuleInformCtrlFlag;
#if 0


typedef struct __ModuleInformCtrl
{
	union {
		INT8U Data[2];
		struct {
			INT8U Manufacture_Date		:1;
			INT8U SerialNo				:1;
			INT8U SW_Verion				:1;
			INT8U Manufacture			:1;
			INT8U Supplier				:1;
			INT8U Type					:1;
			INT8U Kind					:1;
			INT8U Rs					:1;		//7
			
			INT8U Rs1					:1;
			INT8U Rs2					:1;
			INT8U Rs3					:1;
			INT8U Rs4					:1;
			INT8U Rs5					:1;
			INT8U Manufacture_Mode		:1;
			INT8U ERP_Code				:1;
			INT8U Rs6					:1;
		} Bit;
	} Flag;

	INT8U Kind;
	INT8U Type[2];
	INT8U Supplier;
	INT8U Manufacture;

	INT8U SW_Verion;
	INT8U SerialNo[4];

	INT8U Manufacture_Date[3];
	INT8U ERP_Code[15];
	INT8U Manufacture_Mode[4];
}__attribute__((packed)) ST_ModuleInformCtrl;
#endif

typedef union __SectorModeUse
{
	INT8U Data;
	struct {
		INT8U Reserved1			:3;	
		INT8U _3G 				:1;
		INT8U Reserved2			:3;
	} ;
} __attribute__((packed)) ST_SectorModeUse;


typedef union __AddOnSectorModeUse
{
	INT8U Data;
	struct {
		INT8U Lte4th			:3;		
		INT8U Reserved			:1;
		INT8U Lte21				:3;
	} ;
} __attribute__((packed)) ST_AddOnSectorModeUse;

typedef struct _SecSchedulingMode{

	INT8U	NowSectorModeOnOff;				//현재 Sector Mode ( 0: On, 1: Off)
	
	union {
		INT8U Data;
		struct {
			INT8U 	BranchSectorMode	:4;		//현재 Branch별 운용 Sector (현재 값)
		} ;
	} Mode;							
} __attribute__((packed)) ST_SecSchedulingMode;


typedef struct __InstallStsStr
{

	union {
		INT8U Data;
		struct {
			INT8U 	QEMHSUse		:1;	//0x00: 미사용, 0x01: 사용
		} ;
	} QEMHSInstall;					//QEMHS에서 정보 수신

	union {
		INT8U Data[2];
		struct {
			INT8U	BR4Info		:2;
			INT8U	BR3Info		:2;
			INT8U	BR2Info		:2;
			INT8U	BR1Info		:2;
			
			INT8U	BR8Info		:2;
			INT8U	BR7Info		:2;
			INT8U	BR6Info		:2;
			INT8U	BR5Info		:2;
		} ;
	} QMHSInstall;		//00 : Branch #n - 미사용, 01 : Branch #n - RO 연결, 10 : Branch #n QHUB 연결: Bran, 11 ch #n QSHS 연결
						//QMHS에서 정보 수신

	struct {
		union {
			INT8U Data;
			struct {
				INT8U	BR8Use 	:1;
				INT8U	BR7Use 	:1;
				INT8U	BR6Use 	:1;
				INT8U	BR5Use 	:1;
				
				INT8U	BR4Use 	:1;
				INT8U	BR3Use 	:1;
				INT8U	BR2Use 	:1;
				INT8U	BR1Use 	:1;
			} ;
		} QSHS_QHUBBranch;			//0 : Branch #n - 미사용, 01 : Branch #n - 사용

		
		union {
			INT8U Data;
			struct {
				INT8U	Ro7Use 	:1;
				INT8U	Ro6Use 	:1;
				INT8U	Ro5Use 	:1;
				INT8U	Ro4Use 	:1;
				
				INT8U	Ro3Use 	:1;
				INT8U	Ro2Use 	:1;
				INT8U	Ro1Use 	:1;
				INT8U	Ro0Use 	:1;
			} ;
		}ROInstall[QSHS_BR_MAX];				//0 : RO #n - 미사용, 01 : RO #n - 사용
	} QSHS_QHUBInstall[QSHS_QHUB_MAX];		//QSHS_QHUB에서 정보 수신
						
	union {
		INT8U Data;
		struct {
			INT8U	Ro7Use	:1;
			INT8U	Ro6Use	:1;
			INT8U	Ro5Use	:1;
			INT8U	Ro4Use	:1;
			
			INT8U	Ro3Use	:1;
			INT8U	Ro2Use	:1;
			INT8U	Ro1Use	:1;
			INT8U	Ro0Use	:1;
		} ;
	}QMHS_ROInstall[QMHS_BR_MAX];				//QMHS에서 정보 수신		

	INT8U Reserved[2];
}  __attribute__((packed)) ST_InstallStsStr;



typedef union __AmpStandbyModePath{
	INT8U Data[2];
	struct {
		INT8U PAU_WIBRO 		:1;
		INT8U PAU_WCDMA			:1;
		INT8U PAU_LTE18_M		:1;
		INT8U PAU_LTE18_S		:1;

		INT8U PAU_LTE08_M		:1;
		INT8U PAU_2G_LTE08_S	:1;
		INT8U Rs1				:1;
		INT8U Rs2				:1;

		INT8U Rs3				:4;

		INT8U PAU_LTE26_M 		:1;
		INT8U PAU_LTE26_S		:1;
		INT8U PAU_LTE21_M		:1;
		INT8U PAU_LTE21_S		:1;

		
	} ;
} __attribute__((packed)) ST_AmpStandbyModePath;



#if 1	//2019-05-26 AMP,Mimo Standby mode
typedef struct __AmpStandbyModeEmergencyClearLvl
{
	INT8U Reserved1[2];
	INT8U Reserved2[2];
	INT8U _2G_LTE08_S[2];
	INT8U LTE08_M[2];
	INT8U LTE18_S[2];	
	INT8U LTE18_M[2];	
	INT8U Reserved3[2];
	INT8U Reserved4[2];

	INT8U WLTE21_S[2];
	INT8U WLTE21_M[2];
	INT8U LTE26_S[2];
	INT8U LTE26_M[2];
	INT8U Reserved5[2];	
	INT8U Reserved6[2];	
	INT8U Reserved7[2];
	INT8U Reserved8[2];
} __attribute__((packed)) ST_AmpStandbyModeEmergencyClearLvl;
#endif /* NEVER */

#if 1	//2021-09-24
typedef struct __AmpOffContinueCnt
{
	INT8U Reserved1[2];
	INT8U Reserved2[2];
	INT8U _2G_LTE08_S[2];
	INT8U LTE08_M[2];
	INT8U LTE18_S[2];	
	INT8U LTE18_M[2];	
	INT8U Reserved3[2];
	INT8U Reserved4[2];

	INT8U WLTE21_S[2];
	INT8U WLTE21_M[2];
	INT8U LTE26_S[2];
	INT8U LTE26_M[2];
	INT8U Reserved5[2];	
	INT8U Reserved6[2];	
	INT8U Reserved7[2];
	INT8U Reserved8[2];
} __attribute__((packed)) ST_AmpOffContinueCnt;

typedef struct __AmpOffContinueCntInternal
{
	INT8U Reserved1[4];
	INT8U Reserved2[4];
	INT8U _2G_LTE08_S[4];
	INT8U LTE08_M[4];
	INT8U LTE18_S[4];	
	INT8U LTE18_M[4];	
	INT8U Reserved3[4];
	INT8U Reserved4[4];

	INT8U WLTE21_S[4];
	INT8U WLTE21_M[4];
	INT8U LTE26_S[4];
	INT8U LTE26_M[4];
	INT8U Reserved5[4];	
	INT8U Reserved6[4];	
	INT8U Reserved7[4];
	INT8U Reserved8[4];
} __attribute__((packed)) ST_AmpOffContinueCntInternal;
#endif /* NEVER */



typedef struct __SYSTIME
{
	INT8U	Year;
	INT8U	Month;
	INT8U	Day;
	INT8U	Hour;
	INT8U	Minute;	
	INT8U	Second;	
} __attribute__((packed)) ST_SYSTIME;

typedef struct __FW_DL_TIME
{
	INT8U   Mdl;
	INT8U	Year;
	INT8U	Month;
	INT8U	Day;
	INT8U	Hour;
	INT8U	Minute;	
} ST_FW_DL_TIME;

typedef struct __FW_UPDATE_SYSTIME
{
	INT8U	Year;
	INT8U	Month;
	INT8U	Day;
	INT8U	Hour;
	INT8U	Minute;	
} __attribute__((packed)) ST_FW_UPDATE_SYSTIME;


typedef struct __FwUpdateStr
{
	INT8U FwUpdate;			//0x00: 적용, 0x01: 취소
	INT8U Delay;			//0~10 Min
	INT8U TimeRecvVal;
	INT8U AmpApplyFlag[FW_APPLY_MAX];
	INT8U AmpApplyTimeSec[FW_APPLY_MAX];
	
} ST_FwUpdateStr;


typedef union __RVS_GAIN_BALANCE_ONOFF
{
	INT8U Data[2];
	struct {
		INT8U Lte08_M			:1;
		INT8U 		 			:1;		
		INT8U 					:1;
		INT8U Lte18_S			:1;
		
		INT8U       			:1;
		INT8U _2G_Lte08_S		:1;
		INT8U _3G				:1;
		INT8U   				:1;

		INT8U Lte26_10M_S		:1;		
		INT8U Lte26_20M_M		:1;		
		INT8U Lte26_20M_S		:1;		
		INT8U WLte21_M			:1;

		INT8U WLte21_S			:1;
		INT8U Lte18_M			:1;
		INT8U  					:1;
		INT8U Lte26_10M_M		:1;		
	} ;
} __attribute__((packed)) ST_RVS_GAIN_BALANCE_ONOFF;

typedef struct __RvsAttn
{
	INT8S WLte21_S;								
	INT8S WLte21_M;	
	INT8S Lte4th_S;
	INT8S Lte4th_M;								
	INT8S Rs1;								
	INT8S Rs2;								
	INT8S Rs3;								
	INT8S Rs4;								
} __attribute__((packed)) ST_RvsAttn;

typedef struct __RoFwdOffsetAttn
{
	INT8S WLte21_S;								
	INT8S WLte21_M;	
	INT8S Lte4th_S;
	INT8S Lte4th_M;								
	INT8S Rs1;								
	INT8S Rs2;	
} __attribute__((packed)) ST_RoFwdOffsetAttn;

typedef struct __RvsMDLSelfTestResult{
	union {
		INT8U Data[2];			
		struct {							//0x00: Normal, 0x01: Alarm
			INT8U 					:1;	
			INT8U 	_2G_Lte08_S		:1;
			INT8U 	Lte08_M			:1;
			INT8U 					:1;
			
			INT8U 	Lte18_S			:1;
			INT8U 					:1;
			INT8U 	Lte18_M			:1;
			INT8U 					:1;

			INT8U 					:1;			
			INT8U 					:1;			
			INT8U 	Lte26_10M_M		:1;		
			INT8U 	Lte26_10M_S		:1;		
			
			INT8U 	Lte26_20M_M		:1;			
			INT8U 	Lte26_20M_S		:1;			
			INT8U 	WLte21_M		:1;			
			INT8U 	WLte21_S		:1;			
		} ;
	} ;							

	INT8U Result;
} __attribute__((packed)) ST_RvsMDLSelfTestResult;

typedef struct __Spurious_Path_Str{
	union {
		INT8U Data[2];			
		struct {							//0x00: Normal, 0x01: Alarm
			INT8U 	 				:1;	
			INT8U 	_2G_Lte08_S		:1;
			INT8U 	Lte08_M			:1;
			INT8U 					:1;
			
			INT8U 	Lte18_S			:1;
			INT8U 					:1;
			INT8U 	Lte18_M			:1;
			INT8U 					:1;

			INT8U 					:1;			
			INT8U 					:1;			
			INT8U 	Lte26_10M_M		:1;		
			INT8U 	Lte26_10M_S		:1;		
			
			INT8U 	Lte26_20M_M		:1;			
			INT8U 	Lte26_20M_S		:1;			
			INT8U 	WLte21_M		:1;			
			INT8U 	WLte21_S		:1;			
		} ;
	} ;							

	INT8U Result;
} __attribute__((packed)) ST_Spurious_Path_Str;

//2020-04-16 20pncr
typedef struct __AsmMultiSch{

	INT8U ModeOnOff;		//0 : On, 1 : Off	

	struct 
	{
		union {
			INT8U Data;			//0 : On, 1 : Off
			struct {							
				INT8U 	Mode_4th	:1;	
				INT8U 	Mode_3rd	:1;
				INT8U 	Mode_2nd	:1;
				INT8U 	Mode_1st	:1;
			} ;
		} ;							
		
		struct 
		{
			INT8U StartTime[2];				//ASM Sch Mode Start Time
			INT8U ContinueTime[2];			//Amp OFF Continue
		} Mode[ASM_MODE_MAX];
	} Week[WEEK_MAX];
} __attribute__((packed)) ST_AsmMultiSch;


#if 1	//2025 pncr 25-12-03
typedef struct __AmpInsert
{
	union {
		INT8U Data[2];			
		struct {			
			INT8U 					:1;
			INT8U 					:1;
			INT8U 	_3G				:1;		
			INT8U 	Lte18_M			:1;

			INT8U 	Lte18_S			:1;
			INT8U 	Lte08_M			:1;
			INT8U 	Lte08_S			:1;
			INT8U 					:1;
		

			INT8U 					:1;
			INT8U 					:1;
			INT8U 					:1;
			INT8U 	Lte26_M			:1;

			INT8U 	Lte26_S			:1;
			INT8U 	Lte21_M			:1;
			INT8U 	Lte21_S			:1;
			INT8U 					:1;
		} ;
	} ;		
} ST_AmpInsert;	//0x0780
#endif /* NEVER */

typedef struct __ST_ApdDpdVer
{
	INT8U SISO[2];	
	INT8U MIMO[2];	
} __attribute__((packed)) ST_ApdDpdVer;						// 0xA02C		//0x16 0x01 : 1.6.01

typedef struct __DigPwrVolt
{
	INT8U _5Dot6V[2];	
	INT8U _3Dot3V[2];	
} __attribute__((packed)) ST_DigPwrVolt;						// 0xA02C		//0x16 0x01 : 1.6.01

typedef union __PAU_SW
{
	INT8U Data;
	struct {
		INT8U Lte26_M			:1;
		INT8U Lte18_M			:1;
		INT8U Lte08_M			:1;
		INT8U WLte21_M			:1;
		
		INT8U Lte26_S			:1;
		INT8U Lte18_S			:1;
		INT8U _2G_Lte08_S		:1;
		INT8U WLte21_S			:1;
	} ;
}__attribute__((packed)) ST_PAU_SW;						 	// 0xA065


typedef struct __PSU_DC_STS
{
	INT8U _50_2V[2];	
	INT8U _5_8V[2];	
	INT8U _24V[2];	
} __attribute__((packed)) ST_PSU_DC_STS;					 

typedef struct __PSU_DC_ALM
{
	INT8U Main50_2V;	
	INT8U Sub5_8V;	
	INT8U Fan_24V;	
} __attribute__((packed)) ST_PSU_DC_ALM;					// 0xA077	



#if 1

typedef struct __HiddenAmpFbIndex1Byte
{
	INT8S WLte21_S;	
	INT8S _2G_Lte08_S;	
	INT8S Lte18_S;	
	INT8S Lte26_20M_10M_S;	
	INT8S WLte21_M;	
	INT8S Lte08_M;	
	INT8S Lte18_M;	
	INT8S Lte26_20M_10M_M;	
} __attribute__((packed)) ST_HiddenAmpFbIndex1Byte;			

typedef struct __HiddenAmpFbIndex2Byte
{
	INT8S WLte21_S[2];	
	INT8S _2G_Lte08_S[2];	
	INT8S Lte18_S[2];	
	INT8S Lte26_20M_10M_S[2];	
	INT8S WLte21_M[2];	
	INT8S Lte08_M[2];	
	INT8S Lte18_M[2];	
	INT8S Lte26_20M_10M_M[2];	
} __attribute__((packed)) ST_HiddenAmpFbIndex2Byte;		

typedef struct __HiddenAmpIndex1Byte
{
	INT8S WLte21_S;	
	INT8S _2G_Lte08_S;	
	INT8S Lte18_S;	
	INT8S Lte26_20M_S;	
	INT8S WLte21_M;	
	INT8S Lte08_M;	
	INT8S Lte18_M;	
	INT8S Lte26_20M_M;	
} __attribute__((packed)) ST_HiddenAmpIndex1Byte;			

typedef struct __HiddenAmpIndex2Byte
{
	INT8S WLte21_S[2];	
	INT8S _2G_Lte08_S[2];	
	INT8S Lte18_S[2];	
	INT8S Lte26_20M_S[2];	
	INT8S WLte21_M[2];	
	INT8S Lte08_M[2];	
	INT8S Lte18_M[2];	
	INT8S Lte26_20M_M[2];	
} __attribute__((packed)) ST_HiddenAmpIndex2Byte;		
#endif /* NEVER */


#ifdef NEVER	//2016-07-18
typedef struct __HiddenAmpIndex1Byte
{
	INT8S WLte21_S;	
	INT8S WLte21_M;	
	INT8S Lte4th_S;			//20M
	INT8S Lte4th_M;			//20M
} __attribute__((packed)) ST_HiddenAmpIndex1Byte;			

typedef struct __HiddenAmpIndex2Byte
{
	INT8S WLte21_S[2];	
	INT8S WLte21_M[2];	
	INT8S Lte4th_S[2];		//20M
	INT8S Lte4th_M[2];		//20M	
} __attribute__((packed)) ST_HiddenAmpIndex2Byte;		
#endif /* NEVER */
//2016-04-27
#ifdef NEVER
typedef struct __HiddenDelay2Byte
{
	INT8S Wcdma_S[2];	
	INT8S Lte21_S[2];	
	INT8S Wcdma_M[2];	
	INT8S Lte21_M[2];	
	INT8S Lte4th_S[2];			//20M
	INT8S Lte4th_M[2];			//20M	
	INT8S Lte4th_10M_S[2];		//10M
	INT8S Lte4th_10M_M[2];		//10M		
} __attribute__((packed)) ST_HiddenDelay2Byte;	

typedef struct __HiddenRvsDelay20M2Byte
{
	INT8S Wcdma_S[2];	
	INT8S Lte21_S[2];	
	INT8S Wcdma_M[2];	
	INT8S Lte21_M[2];	
	INT8S Lte4th_S[2];			//20M
	INT8S Lte4th_M[2];			//20M	
} __attribute__((packed)) ST_HiddenRvsDelay20M2Byte;


#endif /* NEVER */
typedef struct __ST_HiddenRvsDelay2Byte
{
	INT8U Reserved1[2];	
	INT8U Reserved2[2];	
	INT8U Reserved3[2];	
	INT8U Lte26_10M_S[2];		//10M
	INT8U Lte26_10M_M[2];		//10M		
	INT8U Reserved6[2];	
} __attribute__((packed)) ST_HiddenRvsDelay10M2Byte;	

//2016-04-27
typedef struct __HiddenAmp1Index1Byte
{
	INT8S Lte26_10M_S;			//10M
	INT8S Lte26_10M_M;			//10M
} __attribute__((packed)) ST_HiddenAmp1Index1Byte;			
typedef struct __HiddenAmp1Index2Byte
{
	INT8S Lte26_10M_S[2];		//10M
	INT8S Lte26_10M_M[2];		//10M	
} __attribute__((packed)) ST_HiddenAmp1Index2Byte;						

typedef struct __HiddenAmpFbIndex4Byte
{
	INT8U WLte21_S[4];	
	INT8U _2G_Lte08_S[4];	
	INT8U Lte18_S[4];	
	INT8U Lte26_20M_10M_S[4];	
	INT8U WLte21_M[4];	
	INT8U Lte08_M[4];	
	INT8U Lte18_M[4];	
	INT8U Lte26_20M_10M_M[4];	
} __attribute__((packed)) ST_HiddenAmpFbIndex4Byte;

typedef struct __HiddenAmpIndex4Byte
{
	INT8U WLte21_S[4];	
	INT8U _2G_Lte08_S[4];	
	INT8U Lte18_S[4];	
	INT8U Lte26_20M_S[4];	
	INT8U WLte21_M[4];	
	INT8U Lte08_M[4];	
	INT8U Lte18_M[4];	
	INT8U Lte26_20M_M[4];	
} __attribute__((packed)) ST_HiddenAmpIndex4Byte;
//2016-05-24						
typedef struct __HiddenAmp1Index4Byte
{
	INT8U Lte26_10M_S[4];		//10M
	INT8U Lte26_10M_M[4];		//10M	
} __attribute__((packed)) ST_HiddenAmp1Index4Byte;	


typedef struct __MhsFwdDigIndex1Byte
{
	INT8S Wcdma;	
	INT8S Cdma;	
	INT8S Lte08;	
	INT8S Lte18;	
	INT8S Lte21;	
	INT8S Lte26_20M;	
	INT8S Lte26_10M;	
	INT8S WiBro;	
	INT8S WcdmaSec2;	
	INT8S Rs;		
} __attribute__((packed)) ST_MhsFwdDigIndex1Byte;		

typedef struct __FwdDigIndex1Byte
{
	INT8S Wcdma_S;	
	INT8S Lte21_S;	
	INT8S Wcdma_M;	
	INT8S Lte21_M;	
	INT8S Lte4th_S;			//20M
	INT8S Lte4th_M;			//20M
	INT8S Lte4th_10M_S;		//2016-05-24	10M
	INT8S Lte4th_10M_M;		//2016-05-24	10M	
} __attribute__((packed)) ST_FwdDigIndex1Byte;			

typedef struct __FwdDigIndex2Byte
{
	INT8S Wcdma_S[2];	
	INT8S Lte21_S[2];	
	INT8S Wcdma_M[2];	
	INT8S Lte21_M[2];	
	INT8S Lte4th_S[2];			//20M
	INT8S Lte4th_M[2];			//20M
	INT8S Lte4th_10M_S[2];		//2016-05-24	10M
	INT8S Lte4th_10M_M[2];		//2016-05-24	10M
	
} __attribute__((packed)) ST_FwdDigIndex2Byte;		

typedef struct __RvsDigIndex2Byte
{
	INT8S Wcdma[2];	
	INT8S Lte21[2];	
	INT8S Cdma[2];	
	INT8S Lte08[2];	
	INT8S Lte18[2];	
	INT8S Lte26_20M[2];			
	INT8S Lte26_10M[2];		
	INT8S Reserved[2];
} __attribute__((packed)) ST_RvsdDigIndex2Byte;		

typedef union __OpticAlarm
{
	INT8U Data;
	struct {
		INT8U Lof				:1;
		INT8U Los 				:1;
		INT8U LDBais 			:1;
		INT8U Unlock_400Mhz		:1;
		
		INT8U Unlock_187Mhz		:1;
		INT8U Unlock_10Mhz		:1;
		INT8U DacClock			:1;
	} ;
}__attribute__((packed)) ST_OpticAlarm;						 

typedef union __SerdesAlarm
{
    INT8U Data[3];
    struct {
        INT8U       		:1;
        INT8U       		:1;
        INT8U  				:1;
        INT8U  				:1;

        INT8U 			  	:1;
        INT8U Sfp_Ext1  	:1;
        INT8U Sfp_Ext0  	:1;
        INT8U Sfp_Main  	:1;
        
    } ;
} __attribute__((packed)) ST_SerdesAlarm;

typedef struct __HiddenSfpIndex
{
	INT8U Main[2];	
	INT8U Ext0[2];	
} __attribute__((packed)) ST_HiddenSfpIndex;	


typedef struct __DelayMeasureRo
{
	INT8U Ext0_iRo[2];	
	INT8U Reserved[2];	//Ext1_Qro[2];	
} __attribute__((packed)) ST_DelayMeasureRo;	

typedef struct __TREESTS
{
	//0x00 : 미사용, 0x01 : 정상, 0x02 : 알람, 0x03 : Link FAIL

	
	INT8U QEMHSSts;		//0x00 : 미사용, 0x01 : 정상, 0x02 : 알람, 0x03 : Link FAIL
	INT8U QMHSSts;		//0x00 : 미사용, 0x01 : 정상, 0x02 : 알람, 0x03 : Link FAIL

	union {
		INT8U Data;
		struct {
			INT8U	QRO7		:1;
			INT8U	QRO6		:1;
			INT8U	QRO5		:1;
			INT8U	QRO4		:1;
			
			INT8U	QRO3		:1;
			INT8U	QRO2		:1;
			INT8U	QRO1		:1;
			INT8U	QRO0		:1;
		} ;
	} QMHS_QROSts[2][QMHS_BR_MAX];	

	struct {

		union {
			INT8U Data;
			struct {
				INT8U	Sts			:4;	//00 : 미사용, 01 : 정상, 02 : 알람, 03 : Link FAIL
				INT8U	Type		:4; //0 : HUB, 1 : SHS
			} ;
		} QSHS_HUB;	
		
		union {
			INT8U Data;
			struct {
				INT8U	QRO7		:1;
				INT8U	QRO6		:1;
				INT8U	QRO5		:1;
				INT8U	QRO4		:1;
				
				INT8U	QRO3		:1;
				INT8U	QRO2		:1;
				INT8U	QRO1		:1;
				INT8U	QRO0		:1;
			} ;
		} QROSts[2][QSHS_BR_MAX]; 

	} QSHS_QHUBSts[QSHS_QHUB_MAX];		//QSHS_QHUB에서 정보 수신

	INT8U GuiNodeID[3];
		
}__attribute__((packed))  ST_TREESTS;

typedef struct __ROLINKSTS
{
	//0x00 : 미사용, 0x01 : 정상, 0x02 : 알람, 0x03 : Link FAIL

	INT8U NodeID;	//0x00 : QMHS,0x01 : QSHS #0,0x02 : QSHS #1,0x03 : QSHS #2,0x04 : QHUB #0,0x05 : QHUB #1,0x06 : QHUB #2

	union {
		INT8U Data;
		struct {
			INT8U	QRO7		:1;
			INT8U	QRO6		:1;
			INT8U	QRO5		:1;
			INT8U	QRO4		:1;

			INT8U	QRO3		:1;
			INT8U	QRO2		:1;
			INT8U	QRO1		:1;
			INT8U	QRO0		:1;
		} ;
	} QROSts[2][QMHS_BR_MAX];	
/*
	union {
		INT8U Data;
		struct {
			INT8U	QRO0		:1;
			INT8U	QRO1		:1;
			INT8U	QRO2		:1;
			INT8U	QRO3		:1;
			
			INT8U	QRO4		:1;
			INT8U	QRO5		:1;
			INT8U	QRO6		:1;
			INT8U	QRO7		:1;
		} ;
	} QROSts2[QMHS_BR_MAX];	
*/	
}__attribute__((packed)) ST_ROLINKSTS;

typedef struct __CDMA_FA_PWR
{
	INT8U _1FA[2];								
	INT8U _2FA[2];
	INT8U _3FA[2];								
	INT8U _4FA[2];								
} ST_CDMA_FA_PWR;										// 0xAB27		정수부 소수부


typedef struct __CASCADE_DELAY_DATA
{
	INT8U _3G;
	INT8U _2G;
	INT8U Lte;
	INT8U LteA;
	INT8U Reserved1;
	INT8U Wibro;
	INT8U Ext3G;
	INT8U Reserved2;		
	INT8U Lte21;		
	INT8U Reserved3;			
} __attribute__((packed)) ST_CASCADE_DELAY_DATA;							//0xAB 36	


#ifdef NEVER
typedef struct __RO_CASCADE_DELAY_DATA
{
	INT8U _3G;		
	INT8U _2G;		
	INT8U Lte08;
	INT8U Lte18;
	INT8U Lte21;
	INT8U Lte26_20M;
	INT8U Lte26_10M;
	INT8U WiBro;
	INT8U _3G_Sec2;	
} __attribute__((packed)) ST_RO_CASCADE_DELAY_DATA;							// 0xABA7
#endif /* NEVER */


typedef struct __iMHS_DELAY_DATA
{
	INT8U _3G[2];		
	INT8U _2G[2];		
	INT8U Lte08[2];
	INT8U Lte18[2];
	INT8U Lte21[2];
	INT8U Lte26_20M[2];
	INT8U Lte26_10M[2];
	INT8U WiBro[2];
	INT8U _3G_Sec2[2];	
	INT8U Reserved[2];
} __attribute__((packed)) ST_iMHS_DELAY_DATA;		

typedef struct __iMHS_CAS_DELAY_DATA
{
	INT8U _3G;		
	INT8U _2G;		
	INT8U Lte08;
	INT8U Lte18;
	INT8U Lte21;
	INT8U Lte26_20M;
	INT8U Lte26_10M;
	INT8U WiBro;
	INT8U _3G_Sec2;	
	INT8U Reserved;
} __attribute__((packed)) ST_iMHS_CAS_DELAY_DATA;

typedef struct __RoCascaDelay		//Ro Cascade iMHS와 동일 
{
	ST_iMHS_CAS_DELAY_DATA Fwd0;
	ST_iMHS_CAS_DELAY_DATA Fwd1;		
	ST_iMHS_CAS_DELAY_DATA Rvs0;
	ST_iMHS_CAS_DELAY_DATA Rvs1;		
	
} __attribute__((packed)) ST_RoCascaDelay;									// 0xABA7

typedef struct __SmsDnrAlarmTimer
{
	INT8U Env[32][8];
} __attribute__((packed)) ST_SmsDnrAlarmTimer;

typedef struct __SuppressionAlmTimer{
	INT16U Env[32][8];
}__attribute__((packed)) ST_SuppressionAlmTimer;

typedef enum __DL_DOWNLOAD_TARGET {
	TARGET_NORMAL_OP	= 0x00,
	TARGET_ALL_NODE,
	TARGET_BRANCH,
	TARGET_ID,
} ST_DL_DOWNLOAD_TARGET;

typedef struct __DL_INFOR
{
	INT8U	DownloadTarget;
	INT8U	SubID[3];
} __attribute__((packed)) ST_DL_INFOR;

typedef struct __DL_STATE_BR
{
	INT8U	Branch[8];
	INT8U	Reserved;
} __attribute__((packed)) ST_DL_STATE_BR;

typedef struct __RoCascadeOffset
{
	INT8U _3G;								
	INT8U _2G;
	INT8U Lte0;								
	INT8U LteA1;								
	INT8U LteA2;								
	INT8U Wibro; 							
} __attribute__((packed)) ST_RoCascadeOffset;			

typedef struct __RoCascadeOffsetExt
{
	ST_RoCascadeOffset Fwd0;								
	ST_RoCascadeOffset Fwd1;								
	ST_RoCascadeOffset Rvs0;								
	ST_RoCascadeOffset Rvs1;								
							
} __attribute__((packed)) ST_RoCascadeOffsetExt;	

typedef enum __C_DL_STATEMENT {
	C_DL_STATE_INIT = 0,					// Initial state (== Normal state)
	C_DL_STATE_0 = C_DL_STATE_INIT,			// Normal state
	C_DL_STATE_1,							// Received compressed download command from IRCS.
	C_DL_STATE_2,							// Compressed image receive/transmit completed.
	C_DL_STATE_3,							// Decompress image completed.
	C_DL_STATE_CANCEL = C_DL_STATE_3,		// Cancel download precess (WRCS top node state)
	C_DL_STATE_4,							// Begin download into internal modules. (FTP server only)
	C_DL_STATE_5,							// Download image through FTP from Server.
	C_DL_STATE_6,							// Begin download into internal modules. (FTP server only)
	C_DL_STATE_7,							// Internal download completed and wait reset signal.
	C_DL_STATE_9 = 9,						// [ABNORMAL STATE] Internal download error.
	C_DL_STATE_10,							// Begin AMP, RCU download
	C_DL_STATE_16 = 16,						// Begin download into internal modules. (FTP client only)
	C_DL_STATE_17,						// Internal download completed and wait reset signal. (FTP client only)
	C_DL_STATE_19 = 19,						// [ABNORMAL STATE] Internal download error. (RO only)
	C_DL_STATE_20,							// Begin AMP, RCU download
	C_DL_STATE_FINISH = C_DL_STATE_20,		// Finish.

	// Exceptions (Abnormal state)
	C_DL_STATE_97 = 97,						// FTP error.
	C_DL_STATE_99 = 99,						// Decompress error.
} C_DL_STATEMENT_TYPE;

typedef enum __C_DL_DTU_CMD {
	C_DL_DTU_CMD_INIT = 0,
	C_DL_DTU_CMD_BEGIN_DOWNLOAD,
	C_DL_DTU_CMD_WAIT_RESET,
	C_DL_DTU_CMD_RESET,
	C_DL_DTU_CMD_STOP_DOWNLOAD,
	C_DL_DTU_CMD_STATE_INIT,
} C_DL_DTU_CMD_TYPE;

typedef enum __C_DL_DTU_STATUS {
	C_DL_DTU_ST_INIT = 0,
	C_DL_DTU_ST_DOWNLOADING_CPU,
	C_DL_DTU_ST_DOWNLOADING_FPGA,
	C_DL_DTU_ST_WAIT_RESET,
	C_DL_DTU_ST_DOWNLODING_FAILURE,
} C_DL_DTU_STATUS_TYPE;

typedef enum __C_DL_RESULT {
	C_DL_RESULT_INIT = 0,
	C_DL_RESULT_COMPLETE,
	C_DL_RESULT_FAIL_LINK,
	C_DL_RESULT_FAIL_TIME_OVER,
	C_DL_RESULT_NOT_USE_FILE,
	C_DL_RESULT_DOWNLOADING,
	C_DL_RESULT_FAIL_ETC,
} C_DL_RESULT;

typedef struct __OSMChangeOver
{
	INT8U CtrlOption;
	INT8U ChangeOverTime;
} __attribute__((packed)) ST_OSMChangeOver;

typedef struct __C_DL_Result
{
	INT8U DLTime[6];			// Y:year, M:month, D:day, h:hour, m:minute, s:second 이전 다운로드 없는 경우 0x00으로 보고

	union {
		INT8U Data;
		struct {
			INT8U	Application		:4;
			INT8U	Reserved		:4;		//RO RCU  Kernel
		} ;
	} RoRcu;	

	union {
		INT8U Data;
		struct {
			INT8U	Fpga			:4;
			INT8U	Rcu  			:4;		
		} ;
	} RoDtu;	

	union {
		INT8U Data;
		struct {
			INT8U	Mimo			:4;
			INT8U	Siso  			:4;		
		} ;
	} RoAmpWLte21;	

	union {
		INT8U Data;
		struct {
			INT8U	Mimo			:4;
			INT8U	Siso  			:4;		
		} ;
	} RoAmpLte26;	

	union {
		INT8U Data;
		struct {
			INT8U	Mimo			:4;
			INT8U	Siso  			:4;		
		} ;
	} RoAmpLte08;		//2016-08-17 임시 추가 
	
	union {
		INT8U Data;
		struct {
			INT8U	Mimo			:4;
			INT8U	Siso  			:4;		
		} ;
	} RoAmpLte18;		//2016-08-17 임시 추가 	

	union {
		INT8U Data;
		struct {
			INT8U	Application		:4;		
			INT8U		  			:4;		//UnUse
		} ;
	} RoPsu;				//2016-08-17 임시 추가 	

	INT8U Reserved[7];
} __attribute__((packed)) ST_C_DL_Result;

typedef union __PayLoadOff
{
	INT8U Data[2];				//0: Payload On, 1: Payload Off
	struct {
		//Siso
		INT8U _3G_S			:1;
		INT8U _2G_S			:1;
		INT8U Lte08_S	    :1;
		INT8U Lte18_S 		:1;
		
		INT8U Lte21_S		:1;
		INT8U Lte26_20M_S 	:1;
		INT8U Lte26_10M_S 	:1;
		INT8U 				:1;
		//Mimo
		INT8U _3G_M			:1;
		INT8U _2G_M			:1;
		INT8U Lte08_M	    :1;
		INT8U Lte18_M 		:1;
		
		INT8U Lte21_M		:1;
		INT8U Lte26_20M_M 	:1;
		INT8U Lte26_10M_M 	:1;
		INT8U 				:1;
	};
} __attribute__((packed)) ST_PayLoadOff;		

typedef	struct __DtuPayLoadOff
{
	INT8U _3G_S			;
	INT8U Lte21_S		;
	INT8U _2G_S			;
	INT8U Lte08_S	 	;
	INT8U Lte26_20M_S   ;
	INT8U Lte26_10M_S	;
	
	INT8U _3G_M			;
	INT8U Lte21_M		;
	INT8U _2G_M			;
	INT8U Lte08_M	 	;
	INT8U Lte26_20M_M   ;
	INT8U Lte26_10M_M	;
} __attribute__((packed)) ST_DtuPayLoadOff;			// 0xACA2

typedef struct __RvsMDLSelfTestGainResult{
	union {
		INT8U Data[16];			
		struct {						
			INT8U 	WiBro			:8;
			INT8U 	Lte18_M			:8;
			INT8U 	Reserved1		:8;
			INT8U 	Lte18_S			:8;
			
			INT8U 	Reserved2		:8;
			INT8U 	Lte08_M			:8;
			INT8U 	_2G_Lte08_S		:8;
			INT8U 	_3G				:8;

			INT8U 	WLte21_S		:8;
			INT8U 	WLte21_M		:8;
			INT8U 	Lte26_20M_S		:8;
			INT8U 	Lte26_20M_M		:8;
			
			INT8U 	Lte26_10M_S		:8;			
			INT8U 	Lte26_10M_M		:8;			
			INT8U 	Reserved3		:8;			
			INT8U 	Reserved4		:8;			
		} ;
	} ;		
} __attribute__((packed)) ST_RvsMDLSelfTestGainResult;		//2017-03-13

//2017-03-15 Dtu Volt
typedef struct __DcVoltDtu
{
	INT8U Siso[2];
	INT8U Mimo[2];
}  ST_DcVoltDtu;	

typedef union __TypeMissMatch		//2017-04-24 TypeMissmatch
{
	INT8U Data;
	struct {
		INT8U RoDtuFw  		:1;
		INT8U RoDtuFpga	    :1;
		INT8U RoRcu 		:1;
		INT8U 		 		:1;			//2021-09-24 : 10-15
		
		INT8U 		 		:1;			//2021-09-24 : 10-15
		INT8U 		 		:1;			//2021-09-24 : 10-15
		INT8U DtuFwNotSupport	:1;		//2021-09-24 : 10-15
		INT8U DtuFpgaNotSupport	:1;		//2021-09-24 : 10-15

	};
}  __attribute__((packed)) ST_TypeMissMatch;	

#if 1	//2018-05-29 2018 PNCR	//2017-11-29
typedef struct __AMP_2BYTE
{
	INT8U WLte21_S[2];
	INT8U _2G_Lte08_S[2];
	INT8U Lte18_S[2];
	INT8U Lte26_20M_10M_S[2];
	INT8U WLte21_M[2];
	INT8U Lte08_M[2];
	INT8U Lte18_M[2];
	INT8U Lte26_20M_10M_M[2];	
}  ST_AMP_2BYTE;		
#endif /* NEVER */

#if 0

typedef union __ODUPayLoadOff
{
	INT8U Data;
	struct {
		INT8U _3G_S  		:1;
		INT8U Lte21_S	    :1;
		INT8U Lte4th_S 		:1;
		INT8U _3G_M     	:1;
		
		INT8U Lte21_M		:1;
		INT8U Lte4th_M		:1;
	};
} __attribute__((packed)) ST_ODUPayLoadOff;			// 0xACA2	????
#endif

//2015-03-25
typedef	union __StatsUseFlagStr{
	INT8U Data[2];
	struct {
		INT8U 	Use8			:1;		
		INT8U 	Use7			:1;		
		INT8U 	Use5			:1;		
		INT8U 	Use6			:1;		

		INT8U 	Use4			:1;		
		INT8U 	Use3			:1;		
		INT8U 	Use2			:1;		
		INT8U 	Use1			:1;		
	
		INT8U 	Use16			:1;		
		INT8U 	Use15			:1;		
		INT8U 	Use14			:1;		
		INT8U 	Use13			:1;		

		INT8U 	Use12			:1;		
		INT8U 	Use11			:1;		
		INT8U 	Use10			:1;		
		INT8U 	Use9			:1;		

	} ;
} __attribute__((packed)) ST_StatsUseFlagStr;		

typedef	struct __StatsInt8U1Byte{
	INT8U MaxVal;
	INT8U MinVal;
	INT8U AvgVal;
	INT8U Rereved;
} __attribute__((packed)) ST_StatsInt8U1Byte;		

typedef	struct __StatsInt8S1Byte{
	INT8S MaxVal;
	INT8S MinVal;
	INT8S AvgVal;
	INT8S Rereved;
} __attribute__((packed)) ST_StatsInt8S1Byte;		

typedef	struct __StatsInt8U2Byte{
	INT8U MaxVal[2];
	INT8U MinVal[2];
	INT8U AvgVal[2];
	INT8U Rereved[2];
} __attribute__((packed)) ST_StatsInt8U2Byte;	

typedef	struct __StatsInt8U4Byte{
	INT8U MaxVal[4];
	INT8U MinVal[4];
	INT8U AvgVal[4];
	INT8U Rereved[4];
} __attribute__((packed)) ST_StatsInt8U4Byte;	

typedef	struct __StatsInt8S2Byte{
	INT8S MaxVal[2];
	INT8S MinVal[2];
	INT8S AvgVal[2];
	INT8S Rereved[2];
} __attribute__((packed)) ST_StatsInt8S2Byte;		


typedef struct __StatsInt8U1Bytestr{
	INT8U SendUnitCnt;
	//StatsUseFlagStr 		UseFlag;		
	ST_StatsInt8U1Byte		Data;
} __attribute__((packed)) ST_StatsInt8U1Bytestr;

typedef struct __StatsInt8S1Bytestr{
	INT8U SendUnitCnt;
	//StatsUseFlagStr 		UseFlag;		
	ST_StatsInt8S1Byte		Data;
} __attribute__((packed)) ST_StatsInt8S1Bytestr;

typedef struct __StatsInt8U2Bytestr{
	INT8U SendUnitCnt;
	//StatsUseFlagStr 		UseFlag;		
	ST_StatsInt8U2Byte	Data;
} __attribute__((packed)) ST_StatsInt8U2Bytestr;

typedef struct __StatsInt8U4Bytestr{
	INT8U SendUnitCnt;
	//StatsUseFlagStr 		UseFlag;		
	ST_StatsInt8U4Byte	Data;
} __attribute__((packed)) ST_StatsInt8U4Bytestr;

typedef struct __StatsInt8S2Bytestr{
	INT8U SendUnitCnt;
	//StatsUseFlagStr 		UseFlag;		
	ST_StatsInt8S2Byte	Data;
} __attribute__((packed)) ST_StatsInt8S2Bytestr;

typedef struct __StatsDelaystr{
	INT8U SendUnitCnt;
	ST_StatsUseFlagStr 		UseFlag;	
	
	ST_StatsInt8U2Byte		Emhs;
	ST_StatsInt8U2Byte		Mhs;
	ST_StatsInt8U2Byte		Shs;
} __attribute__((packed)) ST_StatsDelaystr;


typedef struct __StatsRvs0str{
	INT8U SendUnitCnt;
	ST_StatsUseFlagStr 		UseFlag;		

	ST_StatsInt8S2Byte		WLte21_S;
	ST_StatsInt8S2Byte		_2G_Lte08_S;
	ST_StatsInt8S2Byte		Lte18_S;
	ST_StatsInt8S2Byte		Lte26_20M_S;
	ST_StatsInt8S2Byte		WLte21_M;
	ST_StatsInt8S2Byte		Lte08_M;
	ST_StatsInt8S2Byte		Lte18_M;
	ST_StatsInt8S2Byte		Lte26_20M_M;	
} __attribute__((packed)) ST_StatsRvs0str;
//2016-05-24
typedef struct __StatsRvs1str{
	INT8U SendUnitCnt;
	ST_StatsUseFlagStr 		UseFlag;		

	ST_StatsInt8S2Byte		Lte26_10M_S;
	ST_StatsInt8S2Byte		Lte26_10M_M;
} __attribute__((packed)) ST_StatsRvs1str;
//
typedef struct __StatsRvs0Alcstr{
	INT8U SendUnitCnt;
	ST_StatsUseFlagStr 		UseFlag;		

	ST_StatsInt8U1Byte		WLte21_S;
	ST_StatsInt8U1Byte		_2G_Lte08_S;
	ST_StatsInt8U1Byte		Lte18_S;
	ST_StatsInt8U1Byte		Lte26_20M_S;
	ST_StatsInt8U1Byte		WLte21_M;
	ST_StatsInt8U1Byte		Lte08_M;
	ST_StatsInt8U1Byte		Lte18_M;
	ST_StatsInt8U1Byte		Lte26_20M_M;	
} __attribute__((packed)) ST_StatsRvs0Alcstr;

//2016-05-24
typedef struct __StatsRvs1Alcstr{
	INT8U SendUnitCnt;
	ST_StatsUseFlagStr 		UseFlag;		

	ST_StatsInt8U1Byte		Lte26_10M_S;
	ST_StatsInt8U1Byte		Lte26_10M_M;
} __attribute__((packed)) ST_StatsRvs1Alcstr;
//
typedef struct __StatsTempstr{
	INT8U SendUnitCnt;
	ST_StatsUseFlagStr 		UseFlag;		

	ST_StatsInt8S1Byte		WLte21_S;
	ST_StatsInt8S1Byte		_2G_Lte08_S;
	ST_StatsInt8S1Byte		Lte18_S;
	ST_StatsInt8S1Byte		Lte26_20M_10M_S;
	ST_StatsInt8S1Byte		WLte21_M;
	ST_StatsInt8S1Byte		Lte08_M;
	ST_StatsInt8S1Byte		Lte18_M;
	ST_StatsInt8S1Byte		Lte26_20M_10M_M;
} __attribute__((packed)) ST_StatsTempstr;

typedef struct __ReturnLossStr{
	INT8U SendUnitCnt;
	ST_StatsUseFlagStr 		UseFlag;		

	ST_StatsInt8S2Byte		WLte21_S;
	ST_StatsInt8S2Byte		_2G_Lte08_S;
	ST_StatsInt8S2Byte		Lte18_S;
	ST_StatsInt8S2Byte		Lte26_20M_10M_S;
	ST_StatsInt8S2Byte		WLte21_M;
	ST_StatsInt8S2Byte		Lte08_M;
	ST_StatsInt8S2Byte		Lte18_M;
	ST_StatsInt8S2Byte		Lte26_20M_10M_M;	
} __attribute__((packed)) ST_ReturnLossStr;

typedef struct __StatsAmpFeedBackAtt{
	INT8U SendUnitCnt;
	ST_StatsUseFlagStr 		UseFlag;		

	ST_StatsInt8U1Byte		WLte21_S;
	ST_StatsInt8U1Byte		WLte21_M;
	ST_StatsInt8U1Byte		Lte4th_S;
	ST_StatsInt8U1Byte		Lte4th_M;
} __attribute__((packed)) ST_StatsAmpFeedBackAtt;

typedef struct __StatsAmpFeedBackAttOffset{
	INT8U SendUnitCnt;
	ST_StatsUseFlagStr 		UseFlag;		

	ST_StatsInt8U1Byte		WLte21_S;
	ST_StatsInt8U1Byte		WLte21_M;
	ST_StatsInt8U1Byte		Lte4th_S;
	ST_StatsInt8U1Byte		Lte4th_M;
} __attribute__((packed)) ST_StatsAmpFeedBackAttOffset;


typedef struct __StatsFwdOffsetAttn{
	INT8U SendUnitCnt;
	ST_StatsUseFlagStr 		UseFlag;		

	ST_StatsInt8S1Byte		Wcdma_S;
	ST_StatsInt8S1Byte		Lte21_S;
	ST_StatsInt8S1Byte		Wcdma_M;
	ST_StatsInt8S1Byte		Lte21_M;
	ST_StatsInt8S1Byte		Lte4th_S;
	ST_StatsInt8S1Byte		Lte4th_M;
} __attribute__((packed)) ST_StatsFwdOffsetAttn;


typedef struct __StatsDelayMeasureRo{
	INT8U SendUnitCnt;
	ST_StatsUseFlagStr 		UseFlag;		

	ST_StatsInt8U2Byte		Ext0_iRo;
	ST_StatsInt8U2Byte		Reserved;
} __attribute__((packed)) ST_StatsDelayMeasureRo;
//2016-07-05
typedef struct __StatsRvsDigInPwr{
	INT8U SendUnitCnt;
	ST_StatsUseFlagStr 		UseFlag;		

	ST_StatsInt8S2Byte 		Wcdma;	
	ST_StatsInt8S2Byte 		Lte21;	
	ST_StatsInt8S2Byte 		Cdma;	
	ST_StatsInt8S2Byte 		Lte08;	
	ST_StatsInt8S2Byte 		Lte18;	
	ST_StatsInt8S2Byte 		Lte26_20M;			
	ST_StatsInt8S2Byte 		Lte26_10M;		
	ST_StatsInt8S2Byte 		Reserved;
} __attribute__((packed)) ST_StatsRvsDigInPwr;
//

//2017-03-15 Dtu Volt
typedef struct __StatsDcVoltDtu{
	INT8U SendUnitCnt;
	ST_StatsUseFlagStr 		UseFlag;		

	ST_StatsInt8U2Byte		Siso;
	ST_StatsInt8U2Byte		Mimo;
} __attribute__((packed)) ST_StatsDcVoltDtu;
//

#if 1	//2018-05-29 2018 PNCR	//2017-11-29
typedef struct __StatsHardClipstr{
	INT8U SendUnitCnt;
	ST_StatsUseFlagStr 		UseFlag;		

	ST_StatsInt8U2Byte		WLte21_S;
	ST_StatsInt8U2Byte		_2G_Lte08_S;
	ST_StatsInt8U2Byte		Lte18_S;
	ST_StatsInt8U2Byte		Lte26_20M_10M_S;
	ST_StatsInt8U2Byte		WLte21_M;
	ST_StatsInt8U2Byte		Lte08_M;
	ST_StatsInt8U2Byte		Lte18_M;
	ST_StatsInt8U2Byte		Lte26_20M_10M_M;	
} __attribute__((packed)) ST_StatsHardClipstr;
#endif /* NEVER */
#if 1 	//2018-11-05
typedef struct __MhsFwdDigIndex1SByte
{
	INT8U SendUnitCnt;
	ST_StatsUseFlagStr 		UseFlag;	
	
	ST_StatsInt8S1Byte Wcdma;	
	ST_StatsInt8S1Byte Cdma;	
	ST_StatsInt8S1Byte Lte08;	
	ST_StatsInt8S1Byte Lte18;	
	ST_StatsInt8S1Byte Lte21;	
	ST_StatsInt8S1Byte Lte26_20M;	
	ST_StatsInt8S1Byte Lte26_10M;	
	ST_StatsInt8S1Byte WiBro;	
	ST_StatsInt8S1Byte WcdmaSec2;	
	ST_StatsInt8S1Byte Rs;		
} __attribute__((packed)) ST_MhsFwdDigIndex1SByte;	
#endif


#if 1 //2021-09-24
typedef struct __StatsAmpOffContinueCnt{
	INT8U SendUnitCnt;
	ST_StatsUseFlagStr 		UseFlag;		

	ST_StatsInt8U2Byte 		Reserved1;			//Use1
	ST_StatsInt8U2Byte 		Reserved2;			//Use2
	ST_StatsInt8U2Byte 		_2G_LTE08_S;		//Use3	
	ST_StatsInt8U2Byte 		LTE08_M;			//Use4
	ST_StatsInt8U2Byte 		LTE18_S;			//Use5
	ST_StatsInt8U2Byte 		LTE18_M;			//Use6
	ST_StatsInt8U2Byte 		Reserved3;			//Use7
	ST_StatsInt8U2Byte 		Reserved4;			//Use8

	ST_StatsInt8U2Byte 		WLTE21_S;			//Use9
	ST_StatsInt8U2Byte 		WLTE21_M;			//Use10
	ST_StatsInt8U2Byte 		LTE26_S;			//Use11
	ST_StatsInt8U2Byte 		LTE26_M;			//Use12
	ST_StatsInt8U2Byte 		Reserved5;			//Use13
	ST_StatsInt8U2Byte 		Reserved6;			//Use14
	ST_StatsInt8U2Byte 		Reserved7;			//Use15
	ST_StatsInt8U2Byte 		Reserved8;			//Use16
} __attribute__((packed)) ST_StatsAmpOffContinueCnt;
#endif /* NEVER */


#ifdef NEVER

typedef struct __SecSchedulingTime
{
	union {
		INT8U Data;
		struct {
			INT8U 	CutOnOff			:4;		//하위 4bit: 강제 절체 0000 : ON, 0001 : OFF
			
			INT8U 	UseNum			:4;		//상위 4bit: 적용시간 사용 숫자(0~4) -> 0인경우는 없다.
		} ;
	} ApplyNum;							

	struct{
		INT8U StartHour;
		INT8U StartMin;

		INT8U EndHour;
		INT8U EndMin;
	} ApplyTime[4];				
	
} __attribute__((packed)) ST_SecSchedulingTime;



typedef union __SecSchedulingDate
{
	INT8U Data;
	struct {
		INT8U 	Weekday			:1;		//평일
		INT8U 	Saturday		:1;		//토
		INT8U 	Sunday			:1;		//일
		INT8U 	Holiday			:1;		//공휴일
	} ;
} __attribute__((packed)) ST_SecSchedulingDate;


typedef struct __SecSchedulingUpNodeMode
{

	INT8U	NowSectorModeOnOff;				//현재 Sector Mode ( 0: On, 1: Off)
	
	union {
		INT8U Data;
		struct {
			INT8U 	NowBranchSectorMode		:4;		//현재 Branch별 운용 Sector (현재 값)
			INT8U 	UserSectorMode	    	:4;		//Sector Mode시 운용 Sector (사용자 설정값) (S,C)
		} ;
	} Mode[8];						//Branch 8개	
} __attribute__((packed)) ST_SecSchedulingUpNodeMode;

typedef struct __SecSchedulingUpNodeOffMode
{

	INT8U	NowSectorModeOnOff;				//현재 Sector Mode ( 0: On, 1: Off)
	
	union {
		INT8U Data;
		struct {
			INT8U 	UserSectorMode	    	:4;		//Sector Mode시 운용 Sector (사용자 설정값) (S,C)
		} ;
	} Mode[8];						//Branch 8개	
} __attribute__((packed)) ST_SecSchedulingUpNodeOffMode;
#endif /* NEVER */

typedef struct __MHS_DELAY_DATA
{
	INT8U _3G[2];
	INT8U _2G[2];
	INT8U Lte08[2];
	INT8U Reserved[2];
	INT8U Lte18[2];
	INT8U Wibro[2];
	INT8U _3G_Sec2[2];
	INT8U Reserved2[2];			
	INT8U Lte21[2];			
	INT8U Reserved3[2];		
} __attribute__((packed)) ST_MHS_DELAY_DATA;	

typedef struct __MHS_CAS_DELAY_DATA
{
	INT8U _3G;
	INT8U _2G;
	INT8U Lte08;
	INT8U Reserved;
	INT8U Lte18;
	INT8U Wibro;
	INT8U _3G_Sec2;
	INT8U Reserved2;			
	INT8U Lte21;			
	INT8U Reserved3;		
} __attribute__((packed)) ST_MHS_CAS_DELAY_DATA;		

typedef struct __AMHS_DELAY_DATA
{
	INT8U Lte4th[2];			//20M
	INT8U Lte4th_10M[2];		//2016-05-24	10M
	INT8U Lte08_Sec2[2];
	INT8U Reserved1[2];
	INT8U Lte18_Sec2[2];
	INT8U Reserved3[2];
	INT8U Reserved4[2];
	INT8U Lte4th_10M_Sec2[2];	//2016-05-24	10M
	INT8U Lte21_Sec2[2];			
	INT8U Lte4th_Sec2[2];		//20M	
} __attribute__((packed)) ST_AMHS_DELAY_DATA;		

typedef struct __AMHS_CAS_DELAY_DATA
{
	INT8U Lte4th;			//20M
	INT8U Lte4th_10M;		//2016-05-24	10M
	INT8U Lte08_Sec2;
	INT8U Reserved1;
	INT8U Lte18_Sec2;
	INT8U Reserved3;
	INT8U Reserved4;
	INT8U Lte4th_10M_Sec2;	//2016-05-24	10M	
	INT8U Lte21_Sec2;			
	INT8U Lte4th_Sec2;		//20M	
} __attribute__((packed)) ST_AMHS_CAS_DELAY_DATA;





typedef struct __RoRing
{
	INT8U OwnBrAroToplogyOwnNodeInx;	//자기 BR의 자신  RO Toplogy Index
	INT8U OwnBrAroToplogyEndNodeInx;	//자기 BR의 마지막 RO Toplogy Index
	INT8U OwnBrAroEndInx;				//자기 BR의 마지막 RO Frame ID
	INT8U RingConnectFrameID[3];		//Ring 연결 타 Branch 최하위 RO Frame ID

} __attribute__((packed)) ST_RoRing;

///////////////////////////////////////////////////////////////////
//Sim Report
typedef union __SimResult{
	//0 : OK, 1: N.G, FAIL
	INT8U Data[2];
	struct {
		INT8U 					:1;
		INT8U 					:1;
		INT8U 					:1;
		INT8U 					:1;

		INT8U 					:1;
		INT8U 					:1;
		INT8U 					:1;
		INT8U 					:1;

		INT8U VswrFail			:1;
		INT8U AcFail 			:1;		//			INT8U PwrFail 			:1;
		INT8U PwrFail 			:1;		//			INT8U 					:1;
		INT8U Delay				:1;		//임시 사용 
		
		INT8U TestPatternOnOff	:1;		//임시 사용 
		INT8U AmpOnOff			:1;		//임시 사용 
		INT8U Att				:1;		//임시 사용 
		INT8U AmpUse			:1;
	} ;			  
} __attribute__((packed)) ST_SimResult;

typedef struct __SimReport{
	INT8U AmpFwdOutAtt;
	INT8U AmpFwdOutPwr[PAU_MAX][2];
	INT8U AmpVswr[PAU_MAX][2];
	INT8U AcInVolt[2];						//0xA071
	ST_PSU_DC_STS DcOutVolt;				//0xA072
	INT8U LoadCurrent50V[2];				//0xA074
	INT8U RealPwr[2];					    //0xA093

	ST_SimResult Result[PAU_MAX];
	
} __attribute__((packed)) ST_SimReport;

///////////////////////////////////////////////////////////////////



#define DTU_SISO	0
#define DTU_MIMO	1
#define DTU_MAX		2
#if 1	//2018-05-29 2018 PNCR	//2018-01-18 Only Table Index Use
#define DTU_SISO_AMP_TBL	3
#define DTU_MIMO_AMP_TBL	4
#endif
typedef struct	__IROStsStr
{
	ST_IRO_AlmDataStr SuppressionAlm;			// 0x237C	
	ST_IRO_AlmDataStr IRoAlm;					// 0xAA00
	ST_IRO_AlmDataStr IRoAlmTest;				// 0xAA00		//Alarm Test


	INT8U Manufacture;							// 0x0100
	INT8U Supplier;								// 0x0101
	INT8U RepeaterType[2];						// 0x0102
	INT8U SystemVer;							// 0x0103		

	INT8U DigtalBdVersion[2];					// 0x011F		
	INT8U FpgaVersion1st[7];					// 0x0120		

	INT8U SwVer_Rcu[3];							// 0x0149
	INT8U SwVer_Dtu[3];							// 0x014A
	INT8U SwVer_Fpga1[3];						// 0x014B

	INT8U SwVer_Amp_2G_Lte08_S[3];				// 0x0152
	INT8U SwVer_Amp_Lte08_M[3];					// 0x0153, Mimo Type Only
	INT8U SwVer_Amp_Lte18_S[3];					// 0x0154
	INT8U SwVer_Amp_Lte18_M[3];					// 0x0155, Mimo Type Only
	INT8U SwVer_Amp_WLte21_S[3];				// 0x0156
	INT8U SwVer_Amp_WLte21_M[3];				// 0x0157, Mimo Type Only
	INT8U SwVer_Amp_Lte26_S[3];					// 0x0158
	INT8U SwVer_Amp_Lte26_M[3];					// 0x0159, Mimo Type Only
	
	INT8U SwVer_Psu[3];							// 0x015A
	INT8U SwVer_Dtu_M[3];						// 0x015B, Mimo Type Only
	INT8U SwVer_Fpga1_M[3];						// 0x015C, Mimo Type Only

	INT8S CurrentTemp;							// 0x0201
	INT8S TempUpperLmt;							// 0x0202
	
	INT8U BattInsert;							// 0x0210	0x00: 미설치, 0x04: 내장(50V)
	INT8U OpComUse;								// 0x0211	0x00: 미사용, 0x01: 사용
	INT8U CdmaUse;								// 0x0213	0x00: 미사용, 0x01: 사용
	INT8U WcdmaUse;								// 0x0214	0x00: 미사용, 0x01: 사용

	//fan 설치 유무 0x023F	???

	INT8U OsmInsert;							// 0x0249	0x00: 미설치, 0x01: 설치

	INT8U LDMod;								// 0x024C  	0x00 : PNA+PNB Off, 0x01 : PNA ON,0x02 : PNB ON, 0x03 : PNA+PNB ON
	INT8S LDPnaOffset;							// 0x024F 	Signed Char 7번째 Bit를 부호 비트(0:양수, 1:음수)로 사용하고 나머지 6Bit로 값을 표현한다. (-32 ~ +31)
	INT8S LDPnbOffset;							// 0x0250	Signed Char 7번째 Bit를 부호 비트(0:양수, 1:음수)로 사용하고 나머지 6Bit로 값을 표현한다. (-32 ~ +31) 
	INT8U RssiFa[3];							// 0x0251	//상위에서 받은 EvdoFaLdOnOff 반전 후 FA2G Rvs Data와 and 처리 둘다 on때만 on이고 ㅆ는 bit는 off처리                                         1Byte : 1FA ~ 7FA (Bit6 ~ Bit0),2Byte : 8FA ~ 14FA (Bit6 ~ Bit0),3Byte : 15FA ~ 20FA (Bit6 ~ Bit1),상위 Bit에서 하위 Bit 순서, Bit가 1이면 Off, 0이면 O, CDMA 신호 중 Location Detecter 기준 FA 번호,CW2-Metro는 1 ~ 12 FA, 20FA만 활성화
	INT8U LDEcIo;								// 0x0252 	Signed Char 7번째 Bit를 부호 비트(0:양수, 1:음수)로 사용하고 나머지 6Bit로 값을 표현한다. CDMA 신호 대비 Location Detecter 신호의 출력 Power 비 Range : -15 ~ -30dB, Step : 1dB
	INT8U Pp2sSignalSts;						// 0x0253	Alarm
	INT8U EvdoFaLdOnOff[3];						// 0x0254	1Byte : 1FA ~ 7FA (Bit6 ~ Bit0),2Byte : 8FA ~ 14FA (Bit6 ~ Bit0),3Byte : 15FA ~ 20FA (Bit6 ~ Bit1),상위 Bit에서 하위 Bit 순서, Bit가 1이면 Off, 0이면 O, CDMA 신호 중 Location Detecter 기준 FA 번호,CW2-Metro는 1 ~ 12 FA, 20FA만 활성화
	INT8U LBSLDOff;								// 0x0255	Alarm 항목 0x00 : On, 0x01 : Off 
	INT8U LBSLDOffReason;						// 0x0256 	0x00 : 기지국 10MHz 불량,0x01 : PP2S 신호 이상,0x02 : 사용자 제어,0x03 : 기타,0x04 : Unknown

	INT8U MainPathOnOff_2G;						// 0x025E	0x00 : On, 0x01 : Off		Off 시 5분 후 복귀

	INT8U Lte08SisoUse;							// 0x0268	
	INT8U Lte08MimoUse;							// 0x026B, Mimo Type Only	

//2016-10-25	ST_SectorModeUse SectorModeUse;				// 0x026F	iRO Wcdma Only
//2016-10-25	ST_SectorModeUse CurrSectorModeUse;			// 0x026F	iRO Wcdma Only, i-storm use
	
	INT8S PD0Pwr;								// 0x030D	Value(Signed Char) * 2
	INT8S PD0PwrLowerLmt;						// 0x030F	Value(Signed Char) * 2
	INT8S ExtPD0Pwr;							// 0x0327	Value(Signed Char) * 2
	INT8S ExtPD0PwrLowerLmt;					// 0x0329	Value(Signed Char) * 2

	INT8U DrvRvsAmpOnOff_2G_Lte08_S;			// 0x0432	0x00: On, 0x01: Off	???????????? QMHS에서는 히든에서 LTE Only On/Off할 수 있도록 기능 구현, LTE 800 SISO
	INT8U DrvRvsAmpOnOff_Lte08_M;				// 0x0453	0x00: On, 0x01: Off QMHS에서는 히든에서 On/Off할 수 있도록 기능 구현, LTE 800 MIMO

	INT8S FwdCalPwr_3G_S[2];					// 0x0503	연산. 정수부 : Unsigned Char, 소수부 : Unsigned Char, 0.5dB Step
	INT8S FwdOutDtuAttn_3G_S;					// 0x0506	DTU Value(Signed Char) * 2

	INT8S FwdCalPwr_2G[2];						// 0x0514	연산처리 정수부 : Unsigned Char, 소수부 : Unsigned Char, 0.1dB Step
	INT8S FwdOutDtuAttn_2G;						// 0x0517	DTU Value(Signed Char) * 2

	INT8S FwdCalPwr_Lte08_S[2];					// 0x0556	연산처리 정수부 : Unsigned Char, 소수부 : Unsigned Char, 0.1dB Step	//Siso
	INT8S FwdOutDtuAttn_Lte08_S;				// 0x0559	DTU Value(Signed Char) * 2

	INT8S FwdPwr_Lte18_S[2];					// 0x056C	정수부 : Unsigned Char, 소수부 : Unsigned Char, 0.1dB Step
	INT8S FwdOutUpperLmt_Lte18_S[2];			// 0x056D	정수부 : Unsigned Char, 소수부 : Unsigned Char, 0.1dB Step
	INT8S FwdOutLowerLmt_Lte18_S[2];			// 0x056E	정수부 : Unsigned Char, 소수부 : Unsigned Char, 0.1dB Step
	INT8S FwdOutAttn_Lte18_S; 					// 0x0570	Value(Unsigned Char) * 2, 0.5dB Step

	INT8S FwdOutUpperLmt_2G_Lte08_S[2];			// 0x0574	정수부 : Unsigned Char, 소수부 : Unsigned Char, 0.1dB Step
	INT8S FwdOutAttn_2G_Lte08_S;				// 0x0575	Value(Unsigned Char) * 2, 0.5dB Step	
	INT8S FwdPwr_2G_Lte08_S[2];					// 0x0576	정수부 : Unsigned Char, 소수부 : Unsigned Char, 0.1dB Step	

	INT8U RvsGain_3G_S;							// 0x062E	Value(Unsigned Char) * 2
	INT8U RvsGain_2G_S;							// 0x0640	Value(Unsigned Char) * 2
	INT8U RvsGain_Lte08_S;						// 0x0677	Value(Unsigned Char) * 2
	INT8U RvsGain_Lte18_S;						// 0x067D	Value(Unsigned Char) * 2

	INT8U FwdAmpVSWRFail_Lte18_S[2];			// 0x0763
	INT8U FwdAmpOnOff_Lte18_S;					// 0x0765	//C,A		
	INT8U FwdAmpManufacture_Lte18_S;			// 0x0766
	INT8U FwdAmpCapability_Lte18_S; 			// 0x0767
	INT8U FwdAmpOffCase_Lte18_S;				// 0x0768
	INT8U FwdAmpSerial_Lte18_S[4];				// 0x076E
	INT8U FwdAmpSwVer_Lte18_S;					// 0x076F

	INT8U FwdAmpVSWRFail_2G_Lte08_S[2];			// 0x0772
	INT8U FwdAmpOnOff_2G_Lte08_S;				// 0x0774	//C,A
	INT8U FwdAmpManufacture_2G_Lte08_S;			// 0x0775
	INT8U FwdAmpCapability_2G_Lte08_S; 			// 0x0776
	INT8U FwdAmpOffCase_2G_Lte08_S;				// 0x0777
	INT8U FwdAmpSerial_2G_Lte08_S[4];			// 0x077D
	INT8U FwdAmpSwVer_2G_Lte08_S;				// 0x077E

	ST_AmpInsert AmpInsert;						// 0x0780	0: 미실장, 1: 실장 				//2025 pncr 25-12-03

	INT8U AutoSDOnOff;							// 0x0803	0x00: On, 0x01: Off

	INT8U GreenModeUse;							// 0x081C 	0x00: On, 0x01: Off, 해당 시간에 PSU 전압을 낮추는 기능
	INT8U GreenModeOnOff;						// 0x081D	0x00: On, 0x01: Off	현재 상태
	INT8U GreenModeStartTime[2];				// 0x081E	상위: 시 단위,하위: 분 단위
	INT8U GreenModeStopTime[2];					// 0x081F	상위: 시 단위,하위: 분 단위

	INT8U DigitalSleepModeOnOff;				// 0x0820	??????  0x00: On, 0x01: Off,사용/미사용, 

	INT8U MimoStandbyModeOnOff;					// 0x0829	 

	INT8U Lte08FwdPathSel;						// 0x082C	0x00: Normal, 0x01: Switch
	INT8U Lte18FwdPathSel;						// 0x082D	0x00: Normal, 0x01: Switch

	INT8U AmpStandbyModeOnOff;					// 0x082E
	INT8U AmpStandbyModeStartTime[2];			// 0x082F
	INT8U AmpStandbyModeEndTime[2];				// 0x0830
	ST_AmpStandbyModePath AmpStandbyModePath;	// 0x0831

	INT8U Lte21FwdPathSel;						// 0x0834	0x00: Normal, 0x01: Switch
	INT8U Lte26FwdPathSel;						// 0x0835	0x00: Normal, 0x01: Switch

//2016-08-03 삭제 	INT8U WcdmaRvsPathSel;						// 0x083C	0x00: Normal, 0x01: Switch

	INT8U AmpStandbyModeSts;					// 0x0844 , 0x00: On, 0x01: Off

#if 1 //2019-05-26 AMP,Mimo Standby mode
	INT8U AmpStandbyModeEmergencyClearOnOff;	// 0x0845 , 0x00: On, 0x01: Off
	ST_AmpStandbyModeEmergencyClearLvl AmpStandbyModeEmergencyClearLvl;		// 0x0846 , 정수부 : signed Char, 소수부 : signed Char, 0.1dB Step

	ST_AmpStandbyModeEmergencyClearLvl MimoStandbyModeEnterLvl;				// 0x0847 , 정수부 : signed Char, 소수부 : signed Char, 0.1dB Step
	ST_AmpStandbyModeEmergencyClearLvl MimoStandbyModeClearLvl;				// 0x0848 , 정수부 : signed Char, 소수부 : signed Char, 0.1dB Step
	INT8U MimoStandbyModeStartTime[2];			// 0x0849 , 상위: 시 단위,하위: 분 단위
	INT8U MimoStandbyModeEndTime[2];			// 0x084A , 상위: 시 단위,하위: 분 단위
	//0xAC6B USE		//INT8U MimoStandbyModeSts;					// 0x084B , 0x00: On, 0x01: Off
#endif /* NEVER */

	
#if 1	//2020-04-16 20pncr
	ST_AsmMultiSch		AsmMultiSch;			//0x084D
	INT8U MimoStandbyEnterContinueTime[2];		//0x084E
	INT8U MimoStandbyExitContinueTime[2];		//0x084F
	INT8U CellSleepModeOnOff;					//0x0850
#endif /* NEVER */

#if 1  //2021-09-24
	ST_AmpOffContinueCntInternal Msm;			//Sec, IST Internal use			//Mimo Standby Mode
	ST_AmpOffContinueCntInternal Asm;			//Sec, IST Internal use			//Amp Standby Mode
	ST_AmpOffContinueCntInternal Csm;			//Sec, IST Internal use			//Cell Sleep Mode

	ST_AmpOffContinueCnt mMsm;					//0x0851	//Mimo Standby Mode
	ST_AmpOffContinueCnt mAsm;					//0x0852	//Amp Standby Mode
	ST_AmpOffContinueCnt mCsm;					//0x0853	//Cell Sleep Mode
#endif /* NEVER */

	INT8U CWOnOff_3G_S;							// 0x0903	0x00: On, 0x01: Off

	INT8U AutoReportTime[2];					// 0x0923

	INT8U CWOnOff_2G_S;							// 0x0932	0x00: On, 0x01: Off

	INT8U FA_2G[6];								// 0x095D	Bit 	
	INT8U FA_3G[4];								// 0x096E	Bit 

	INT8U DelaySet_Lte08[2];					// 0x0D43	범위:0~1200=0~120us /0.1usec
	INT8U DelayMeasuredValue_Lte08[2];			// 0x0D44	범위:0~12000=0~120us/0.01usec, 알람 발생:설정값 대비 ±0.3us이상,알람 해제:설정값 대비 ±0.1us이하, Delay 측정(0x0D 16)/2 + 해당 RO Delay 설정값(0x0D 43) = 해당 RO Delay 측정값

	INT8U IDSet[3]; 							// 0x1003	 Manual ID Setting* 1 Byte :  Module ID #1* 2 Byte :   Module ID #2* 3 Byte :   Module ID #3Auto  ID Setting* 1 Byte :  0xFF* 2 Byte :  0xFF* 3 Byte :  0xFF			

	INT8U BandSelect_Lte08;						// 0x1042

	INT8U SfpInsertMain;						// 0x1111	Bit7~6 : 1st SFP 실장 정보, Bit5~4 : 2nd SFP 실장 정보,Bit3~2 : 3rd SFP 실장 정보, 00 : 실장,   01 : 탈장,   11 : 사용 안함
	INT8U SfpInsertExt0;						// 0x113C	Bit7~6 : 1st SFP 실장 정보, Bit5~4 : 2nd SFP 실장 정보,Bit3~2 : 3rd SFP 실장 정보, 00 : 실장,   01 : 탈장,   11 : 사용 안함 

//2016-08-16 check?	ST_InstallStsStr InstallInformation;		// 0x113D   GUI만 

	INT8U SfpLdWaveLengthInfo[19];				// 0x113E	- MiBOS iRO : 2개 사용

	INT8U BipAlarmCnt;							// 0x114A	1~10회 유지시 알람 보고, 최상위 장비에서만 제어 가능
	INT8U BipSumTime[2];						// 0x114B	1~1000Sec, 최상위 장비에서만 제어 가능
	INT8U EBER;									// 0x114C	0x00 : 10-5  (50000),0x01 : 10-6  (5000),0x02 : 10-7  (500),0x03 : 10-8  (50),0x04 : 10-9  (5), 최상위 장비에서만 제어 가능

	INT8U SfpBitRateBr0;						// 0x1160
	INT8U SfpBitRateExt0;						// 0x1169
	INT8U SpfTempBr0[2];						// 0x116D
	INT8U SpfTempExt0[2];						// 0x1176
	
	ST_SYSTIME Systemdatetime;					// 0x1911	GUI만 

	INT8S FwdPwr_Lte08_M[2];					// 0x1B00, Mimo Type Only		정수부 : Unsigned Char, 소수부 : Unsigned Char, 0.1dB Step	//Mimo	
	INT8S FwdOutUpperLmt_Lte08_M[2];			// 0x1B01, Mimo Type Only		정수부 : Unsigned Char, 소수부 : Unsigned Char, 0.1dB Step
	INT8S FwdOutLowerLmt_Lte08_M[2];			// 0x1B02, Mimo Type Only		정수부 : Unsigned Char, 소수부 : Unsigned Char, 0.1dB Step
	INT8S FwdOutAttn_Lte08_M;					// 0x1B2A, Mimo Type Only	Value(Unsigned Char) * 2, 0.5dB Step	

	INT8S FwdOutLowerLmt_2G_Lte08_S[2];			// 0x1B3C	정수부 : Unsigned Char, 소수부 : Unsigned Char, 0.1dB Step

	INT8S FwdPwr_Lte18_M[2];					// 0x1B45, Mimo Type Only	정수부 : Unsigned Char, 소수부 : Unsigned Char, 0.1dB Step
	INT8S FwdOutUpperLmt_Lte18_M[2];			// 0x1B46, Mimo Type Only	정수부 : Unsigned Char, 소수부 : Unsigned Char, 0.1dB Step
	INT8S FwdOutLowerLmt_Lte18_M[2];			// 0x1B47, Mimo Type Only	정수부 : Unsigned Char, 소수부 : Unsigned Char, 0.1dB Step
	INT8S FwdOutAttn_Lte18_M; 					// 0x1B6F, Mimo Type Only	Value(Unsigned Char) * 2, 0.5dB Step	

	INT8S RvsGainBalance_Lte08_M; 				// 0x1C02, Mimo Type Only	통합형 광 중계기는 Signed Char
	INT8U RvsGain_Lte08_M; 						// 0x1C03, Mimo Type Only	Value(Unsigned Char) * 2

	INT8S RvsGainBalance_2G_Lte08_S;			// 0x1C2E	통합형 광 중계기는 Signed Char

	INT8U RvsGain_Lte18_M; 						// 0x1C6D, Mimo Type Only	Value(Unsigned Char) * 2

	ST_RVS_GAIN_BALANCE_ONOFF 	RvsGainBalanceOnOff;	// 0x1C4B

	INT8U CWOnOff_Lte08_S;						// 0x1D02	0x00: On, 0x01: Off				
	INT8U CWOnOff_Lte08_M;						// 0x1D05, Mimo Type Only	0x00: On, 0x01: Off				

	INT8U CWFreq_3G_S[4];						// 0x1D09	unsigned int (kHz 단위) Range: 869 ~ 884MHz 
	INT8U CWFreq_2G_S[4];						// 0x1D0A	unsigned int (kHz 단위) Range: 1930 ~1960MHz 	
	INT8U CWFreq_Lte08_S[4];					// 0x1D0C	unsigned int (kHz 단위) Range: 2300 ~ 2330MHz 			
	INT8U CWFreq_Lte08_M[4];					// 0x1D0F, Mimo Type Only	unsigned int (kHz 단위) Range: 1710 ~ 1765 MHz 			

	INT8U DpdMdlAlmReason_2G_Lte08_S; 			// 0x1D1C	0x00 : Feedback Alarm,0x01 : DPD Error Alarm,0x02 : DPD Module Link 이상,0x03 : 기타
	INT8U DpdMdlAlmReason_Lte08_M;				// 0x1D1D, Mimo Type Only	0x00 : Feedback Alarm,0x01 : DPD Error Alarm,0x02 : DPD Module Link 이상,0x03 : 기타
	INT8U DpdMdlAlmReason_Lte18_S;				// 0x1D1E	0x00 : Feedback Alarm,0x01 : DPD Error Alarm,0x02 : DPD Module Link 이상,0x03 : 기타
	INT8U DpdMdlAlmReason_Lte18_M;				// 0x1D1F, Mimo Type Only	0x00 : Feedback Alarm,0x01 : DPD Error Alarm,0x02 : DPD Module Link 이상,0x03 : 기타

	INT8U BandSelect_Lte18;						// 0x1D29
	INT8U BandSelect_Lte21;						// 0x1D6F
	INT8U BandSelect_Lte26;						// 0x1D70

	INT8U DpdMdlAlmReason_WLte21_S; 		   	// 0x1D75	0x00 : Feedback Alarm,0x01 : DPD Error Alarm,0x02 : DPD Module Link 이상,0x03 : 기타
	INT8U DpdMdlAlmReason_WLte21_M; 		  	// 0x1D76, Mimo Type Only	0x00 : Feedback Alarm,0x01 : DPD Error Alarm,0x02 : DPD Module Link 이상,0x03 : 기타
	INT8U DpdMdlAlmReason_Lte26_S; 		 	  	// 0x1D77	0x00 : Feedback Alarm,0x01 : DPD Error Alarm,0x02 : DPD Module Link 이상,0x03 : 기타
	INT8U DpdMdlAlmReason_Lte26_M; 		 	  	// 0x1D78, Mimo Type Only	0x00 : Feedback Alarm,0x01 : DPD Error Alarm,0x02 : DPD Module Link 이상,0x03 : 기타

	INT8U Lte18SisoUse;							// 0x1E0E	0x00: 미사용, 0x01: 사용	//2013-11-11
	INT8U Lte18MimoUse;							// 0x1E0F, Mimo Type Only	0x00: 미사용, 0x01: 사용	//2013-11-11
	INT8U Lte21SisoUse;							// 0x1E10	0x00: 미사용, 0x01: 사용	//2013-11-11
	INT8U Lte21MimoUse;							// 0x1E11, Mimo Type Only	0x00: 미사용, 0x01: 사용	//2013-11-11
	INT8U Lte26SisoUse;							// 0x1E12	0x00: 미사용, 0x01: 사용	//2013-11-11
	INT8U Lte26MimoUse;							// 0x1E13, Mimo Type Only	0x00: 미사용, 0x01: 사용	//2013-11-11

	ST_OSMChangeOver OSMCtrl;					// 0x1E1D

	INT8U SeverIP[4];							// 0x1E20

	INT8U ExtFAN_Auto;							// 0x1E21		//AUTO:0x00, Manual : 0x01
	INT8U ExtFANOnOff;							// 0x1E22	
	INT8U CurrExtFANOnOff;						// 0x1E22	RCU USE
//2016-11-15	INT8S ExtFANOnAction;						// 0x1E23
//2016-11-15	INT8S ExtFANOffAction;						// 0x1E24

	INT8U Pci_Lte08[2];							// 0x1E41	
	INT8U Pci_Lte18[2];							// 0x1E42	
	INT8U Pci_Lte21[2];							// 0x1E43	
	INT8U Psc_3G[2];							// 0x1E44, PSC 정보
	
	INT8U Pci_Lte26_20M[2];						// 0x1E54		
	INT8U Pci_Lte26_10M[2];						// 0x1E5B		

	INT8U FAN2_Auto;							// 0x1E5D
	INT8U FAN2OnOff;							// 0x1E5E	
	INT8S FAN2OnAction;							// 0x1E5F
	INT8S FAN2OffAction;						// 0x1E60

	ST_DcVoltDtu DtuVolt;						// 0x1E64	//2017-03-15 Dtu Volt
	ST_TypeMissMatch TypeMissmatch;				// 0x1E65	//2017-04-24 TypeMissmatch

	INT8U PeriodFanOnOff;						// 0x1E7D 	//FAN OFF 24Hour -> FAN 20Min ON	//2021-09-24

	INT8U FwdAmpVSWRFail_Lte08_M[2];			// 0x1F02, Mimo Type Only
	INT8U FwdAmpOnOff_Lte08_M;					// 0x1F04, Mimo Type Only	//C,A
	INT8U FwdAmpManufacture_Lte08_M;			// 0x1F05, Mimo Type Only
	INT8U FwdAmpCapability_Lte08_M;				// 0x1F06, Mimo Type Only
	INT8U FwdAmpOffCase_Lte08_M;				// 0x1F07, Mimo Type Only
	INT8U FwdAmpSerial_Lte08_M[4];				// 0x1F0D, Mimo Type Only
	INT8U FwdAmpSwVer_Lte08_M;					// 0x1F0E, Mimo Type Only

	INT8U FwdAmpVSWRFail_Lte18_M[2];			// 0x1F12, Mimo Type Only
	INT8U FwdAmpOnOff_Lte18_M;					// 0x1F14, Mimo Type Only	//C,A	
	INT8U FwdAmpManufacture_Lte18_M;			// 0x1F15, Mimo Type Only
	INT8U FwdAmpCapability_Lte18_M; 			// 0x1F16, Mimo Type Only
	INT8U FwdAmpOffCase_Lte18_M;				// 0x1F17, Mimo Type Only
	INT8U FwdAmpSerial_Lte18_M[4];				// 0x1F1D, Mimo Type Only
	INT8U FwdAmpSwVer_Lte18_M;					// 0x1F1E, Mimo Type Only
			
	INT8U FwdAmpVSWRFail_WLte21_S[2];			// 0x1F42	//2015-04-22
	INT8U FwdAmpOnOff_WLte21_S;					// 0x1F44	//C,A
	INT8U FwdAmpManufacture_WLte21_S;			// 0x1F45
	INT8U FwdAmpCapability_WLte21_S;			// 0x1F46
	INT8U FwdAmpOffCase_WLte21_S;				// 0x1F47
	INT8U FwdAmpSerial_WLte21_S[4];				// 0x1F4D
	INT8U FwdAmpSwVer_WLte21_S;					// 0x1F4E

	INT8U FwdAmpVSWRFail_WLte21_M[2];			// 0x1F52, Mimo Type Only	//2015-04-22
	INT8U FwdAmpOnOff_WLte21_M;					// 0x1F54, Mimo Type Only	//C,A
	INT8U FwdAmpManufacture_WLte21_M;			// 0x1F55, Mimo Type Only
	INT8U FwdAmpCapability_WLte21_M;			// 0x1F56, Mimo Type Only
	INT8U FwdAmpOffCase_WLte21_M;				// 0x1F57, Mimo Type Only
	INT8U FwdAmpSerial_WLte21_M[4];				// 0x1F5D, Mimo Type Only
	INT8U FwdAmpSwVer_WLte21_M;					// 0x1F5E, Mimo Type Only

	INT8U FwdAmpVSWRFail_Lte26_S[2];			// 0x1F62 	//2015-04-22
	INT8U FwdAmpOnOff_Lte26_S;					// 0x1F64	//C,A
	INT8U FwdAmpManufacture_Lte26_S;			// 0x1F65
	INT8U FwdAmpCapability_Lte26_S;				// 0x1F66
	INT8U FwdAmpOffCase_Lte26_S;				// 0x1F67
	INT8U FwdAmpSerial_Lte26_S[4];				// 0x1F6D
	INT8U FwdAmpSwVer_Lte26_S;					// 0x1F6E

	INT8U FwdAmpVSWRFail_Lte26_M[2];			// 0x1F72, Mimo Type Only 	//2015-04-22
	INT8U FwdAmpOnOff_Lte26_M;					// 0x1F74, Mimo Type Only	//C,A
	INT8U FwdAmpManufacture_Lte26_M;			// 0x1F75, Mimo Type Only
	INT8U FwdAmpCapability_Lte26_M;				// 0x1F76, Mimo Type Only
	INT8U FwdAmpOffCase_Lte26_M;				// 0x1F77, Mimo Type Only
	INT8U FwdAmpSerial_Lte26_M[4];				// 0x1F7D, Mimo Type Only
	INT8U FwdAmpSwVer_Lte26_M;					// 0x1F7E, Mimo Type Only

	//INT8S DelayOffsetSet_Lte1; 				// 0x2006	범위:-10~10=-1us~1us/0.1usec
	INT8U DelaySet_Lte18[2];					// 0x201C	범위:0~1200=0~120us /0.1usec	//2013-11-11
	INT8U DelayMeasuredValue_Lte18[2];			// 0x201D	범위:0~12000=0~120us/0.01usec,//2013-11-11
	//INT8S DelayOffsetSet_Lte18; 				// 0x201E

	INT8U DelaySet_Lte21[2];					// 0x201F	범위:0~1200=0~120us /0.1usec	
	INT8U DelaySet_Lte26[2];					// 0x2020	범위:0~1200=0~120us /0.1usec	

	INT8U DelayMeasuredValue_Lte21[2];			// 0x2021	범위:0~1200=0~120us /0.1usec	
	INT8U DelayMeasuredValue_Lte26[2];			// 0x2022	범위:0~1200=0~120us /0.1usec	

	//INT8S DelayOffsetSet_Lte21; 				// 0x2023	범위:-10~10=-1us~1us/0.1usec
	//INT8S DelayOffsetSet_Lte4th; 				// 0x2024	범위:-10~10=-1us~1us/0.1usec

	INT8U DrvRvsAmpOnOff_WLte21_S;				// 0x2158	0x00: On, 0x01: Off	
	INT8U DrvRvsAmpOnOff_WLte21_M;				// 0x2159, Mimo Type Only	0x00: On, 0x01: Off 
	INT8U DrvRvsAmpOnOff_Lte26_20M_S;			// 0x215A	0x00: On, 0x01: Off	
	INT8U DrvRvsAmpOnOff_Lte26_20M_M;			// 0x215B, Mimo Type Only	0x00: On, 0x01: Off	
	INT8U DrvRvsAmpOnOff_Lte18_S;				// 0x2167	0x00: On, 0x01: Off //2015-03-17
	INT8U DrvRvsAmpOnOff_Lte18_M;				// 0x2168, Mimo Type Only	0x00: On, 0x01: Off //2015-03-17
	INT8U DrvRvsAmpOnOff_Lte26_10M_S;			// 0x2171	//2016-05-24	0x00: On, 0x01: Off	
	INT8U DrvRvsAmpOnOff_Lte26_10M_M;			// 0x2172, Mimo Type Only	//2016-05-24	0x00: On, 0x01: Off	

	INT8U FwdPwr_WLte21_S[2];					// 0x2250	정수부 : Unsigned Char, 소수부 : Unsigned Char, 0.1dB Step	
	INT8U FwdOutUpperLmt_WLte21_S[2];			// 0x2251	정수부 : Unsigned Char, 소수부 : Unsigned Char, 0.1dB Step
	INT8U FwdOutLowerLmt_WLte21_S[2];			// 0x2252	정수부 : Unsigned Char, 소수부 : Unsigned Char, 0.1dB Step
	INT8S FwdOutAttn_WLte21_S;					// 0x2253	Value(Signed Char) * 2, 0.5dB Step	

	INT8U FwdPwr_WLte21_M[2];					// 0x2254, Mimo Type Only	정수부 : Unsigned Char, 소수부 : Unsigned Char, 0.1dB Step	
	INT8U FwdOutUpperLmt_WLte21_M[2];			// 0x2255, Mimo Type Only	정수부 : Unsigned Char, 소수부 : Unsigned Char, 0.1dB Step
	INT8U FwdOutLowerLmt_WLte21_M[2];			// 0x2256, Mimo Type Only	정수부 : Unsigned Char, 소수부 : Unsigned Char, 0.1dB Step
	INT8S FwdOutAttn_WLte21_M;					// 0x2257, Mimo Type Only	Value(Signed Char) * 2, 0.5dB Step	

	INT8U FwdCalPwr_Lte26_20M_S[2];				// 0x2258 연산 	정수부 : Unsigned Char, 소수부 : Unsigned Char, 0.1dB Step	
	INT8S FwdOutDtuAttn_Lte26_20M_S;			// 0x225B DTU	Value(Signed Char) * 2, 0.5dB Step	

	INT8U FwdCalPwr_Lte26_20M_M[2];				// 0x225C, Mimo Type Only 연산 	정수부 : Unsigned Char, 소수부 : Unsigned Char, 0.1dB Step	
	INT8S FwdOutDtuAttn_Lte26_20M_M;			// 0x225F, Mimo Type Only DTU	Value(Signed Char) * 2, 0.5dB Step	

	INT8U FwdCalPwr_Lte21_S[2];					// 0x2260	정수부 : Unsigned Char, 소수부 : Unsigned Char, 0.1dB Step	
	INT8U FwdCalPwr_Lte21_M[2];					// 0x2261, Mimo Type Only	정수부 : Unsigned Char, 소수부 : Unsigned Char, 0.1dB Step	
	INT8U FwdCalPwr_3G_M[2];					// 0x2262, Mimo Type Only	정수부 : Unsigned Char, 소수부 : Unsigned Char, 0.1dB Step	

	INT8S FwdOutDtuAttn_Lte21_S;				// 0x2263	Value(Signed Char) * 2, 0.5dB Step	
	INT8S FwdOutDtuAttn_Lte21_M;				// 0x2264, Mimo Type Only	Value(Signed Char) * 2, 0.5dB Step	
	INT8S FwdOutDtuAttn_3G_M;					// 0x2265, Mimo Type Only Dtu	Value(Signed Char) * 2, 0.5dB Step	

	INT8U CWOnOff_Lte18_S;						// 0x2308	0x00: On, 0x01: Off				//2013-11-11
	INT8U CWOnOff_Lte18_M;						// 0x2309, Mimo Type Only	0x00: On, 0x01: Off				//2013-11-11
	INT8U CWFreq_Lte18_S[4];					// 0x230A	unsigned int (kHz 단위) Range: 1710 ~ 1765 MHz 	//2013-11-11				
	INT8U CWFreq_Lte18_M[4];					// 0x230B, Mimo Type Only	unsigned int (kHz 단위) Range: 1710 ~ 1765 MHz 	//2013-11-11		

	ST_SYSTIME 				RvsMDLSelfTestTime;		// 0x230F
	ST_RvsMDLSelfTestResult	RvsMDLSelfTestResult;   // 0x2310		

	INT8U CWOnOff_Lte21_S;						// 0x2315	0x00: On, 0x01: Off				
	INT8U CWOnOff_Lte21_M;						// 0x2316, Mimo Type Only	0x00: On, 0x01: Off				
	INT8U CWOnOff_Lte26_20M_S;					// 0x2317	0x00: On, 0x01: Off				
	INT8U CWOnOff_Lte26_20M_M;					// 0x2318, Mimo Type Only	0x00: On, 0x01: Off				

	INT8U CWFreq_Lte21_S[4];					// 0x2319	unsigned int (kHz 단위)	
	INT8U CWFreq_Lte21_M[4];					// 0x231A, Mimo Type Only	unsigned int (kHz 단위)		
	INT8U CWFreq_Lte26_20M_S[4];					// 0x231B	unsigned int (kHz 단위)	
	INT8U CWFreq_Lte26_20M_M[4];					// 0x231C, Mimo Type Only	unsigned int (kHz 단위)			
	
	INT8U CWFreq_3G_M[4];						// 0x2321, Mimo Type Only	unsigned int (kHz 단위) Range: 869 ~ 884MHz 		//???????????????????????????미정의
	INT8U CWOnOff_3G_M;							// 0x2322, Mimo Type Only	0x00: On, 0x01: Off					//????????????????????????

	ST_C_DL_Result C_DL_ResultSts;				// 0x2324			

	INT8U AlarmLogOnOff;						// 0x2325	0x00: On, 0x01: Off					//????????????????????????
	INT8U AlarmLogCount;						// 0x2326	0x00: On, 0x01: Off		

	struct{
		INT8U Reserved;
		INT8U AutoResetUseLink;
		INT8U AutoResetUseDig;
		INT8U AutoResetUsePD;
	} UDAOnOff;									// 0x2329	0x00: On --> Reset,0x01: Off --> No Action, 0x02: Alarm만 보고

	INT8U OpticChangeOverOnOff;					// 0x232B	0x00 : 복구, 0x01 : 절체

//	struct{
//		ST_PayLoadOff PayLoadOff;
//	} RvsSpuriousPayloadUse;					// 0x232C		0x00: On, 0x01: Off

	INT8U RvsSpuriousPayLoadOnOff;				// 0x2331		0x00: On --> Reset,0x01: Off --> No Action, 0x02: Alarm만 보고

	INT8U StatsBasePeriod[2];					// 0x2378		상위: 시 단위, 하위: 분 단위
	INT8U StatsReportPeriod;					// 0x2379		0x00 : 통계 보고 안함,0x01 : 5분,0x02 : 15분,0x03 : 30분,0x04 : 60분
	ST_SYSTIME StatsStartTime;					// 0x237A 		

//	ST_FW_DL_TIME FwUpdateTime;					// 0x237B

	INT8U RvsGain_Lte21_S; 						// 0x2818	Value(Unsigned Char) * 2
	INT8U RvsGain_Lte21_M; 						// 0x2819, Mimo Type Only	Value(Unsigned Char) * 2
	INT8U RvsGain_Lte26_20M_S; 					// 0x281A	Value(Unsigned Char) * 2
	INT8U RvsGain_Lte26_20M_M; 					// 0x281B, Mimo Type Only	Value(Unsigned Char) * 2
	INT8U RvsGain_3G_M; 						// 0x281C, Mimo Type Only	Value(Unsigned Char) * 2

	INT8U RvsGainBalance_Lte21_S; 				// 0x281D	Signed Char	
	INT8U RvsGainBalance_Lte21_M; 				// 0x281E, Mimo Type Only	Signed Char	
	INT8U RvsGainBalance_Lte26_20M_S; 			// 0x281F	Signed Char	
	INT8U RvsGainBalance_Lte26_20M_M; 			// 0x2820, Mimo Type Only	Signed Char	
	INT8S RvsGainBalance_Lte18_S;				// 0x286F	
	INT8S RvsGainBalance_Lte18_M;				// 0x2870, Mimo Type Only	

	INT8U CWOnOff_Lte26_10M_S;					// 0x2876	0x00: On, 0x01: Off				
	INT8U CWOnOff_Lte26_10M_M;					// 0x2877, Mimo Type Only	0x00: On, 0x01: Off				
	INT8U CWFreq_Lte26_10M_S[4];				// 0x2878	unsigned int (kHz 단위)	
	INT8U CWFreq_Lte26_10M_M[4];				// 0x2879, Mimo Type Only	unsigned int (kHz 단위)			
	
	INT8U RvsGain_Lte26_10M_S; 					// 0x287A	Value(Unsigned Char) * 2
	INT8U RvsGain_Lte26_10M_M; 					// 0x287B	Value(Unsigned Char) * 2
	INT8U RvsGainBalance_Lte26_10M_S; 			// 0x287C	Signed Char	
	INT8U RvsGainBalance_Lte26_10M_M; 			// 0x287D	Signed Char	

	INT8U MhsRoRcuDlState[2];					// 0x2B30
	INT8U MhsRoDtuFwDlState[2];					// 0x2B31
	INT8U MhsRoDtuFpga1DlState[2];				// 0x2B32

	INT8U AmpDlState_2G_Lte08_S[2];				// 0x2B36
	INT8U AmpDlState_Lte08_M[2];				// 0x2B38, Mimo Type Only
	INT8U AmpDlState_Lte18_S[2];				// 0x2B39
	INT8U AmpDlState_Lte18_M[2];				// 0x2B3A, Mimo Type Only
	INT8U AmpDlState_WLte21_S[2];				// 0x2B3B
	INT8U AmpDlState_WLte21_M[2];				// 0x2B3C, Mimo Type Only
	INT8U AmpDlState_Lte26_S[2];				// 0x2B3D
	INT8U AmpDlState_Lte26_M[2];				// 0x2B3E, Mimo Type Only

	INT8U MhsRoDtuFwDlState_M[2];				// 0x2B53
	INT8U MhsRoDtuFpga1DlState_M[2];			// 0x2B54
	INT8U PsuDlState[2];						// 0x2B55

	struct{
		ST_PayLoadOff PayLoadOff;
	} RvsSpuriousPayloadUse;					// 0x2B56		0x00: On, 0x01: Off

	INT8U CWFreq_2G_M[4];						// 0x2B59, Mimo Type Only	unsigned int (kHz 단위)	
	INT8U CWOnOff_2G_M;							// 0x2B5A, Mimo Type Only	0x00: On, 0x01: Off				

	ST_RvsMDLSelfTestGainResult	RvsMDLSelfTestGainResult;	//0x2B5E, //2017-03-13
#if 1	//2018-05-29 2018 PNCR	//2017-11-29
	INT8U HardClippingCntInit;					// 0x2B5F		0x01 : Count Reset
	INT8U LofCntInit;							// 0x2B60		0x01 : Count Reset
#endif /* NEVER */

	INT8U SpfVccBr0[2];							// 0x2C00
	INT8U SpfVccExt0[2];						// 0x2C09
	INT8U SpfTxBiasBr0[2];						// 0x2C0B
	INT8U SpfTxBiasExt0[2];						// 0x2C14

	ST_Spurious_Path_Str	AirSpuriousPath;	// 0x2D0D		
	ST_Spurious_Path_Str	IntSpuriousPath;	// 0x2D0F		

	INT8U RvsGain_2G_M; 						// 0x2D2C	Value(Unsigned Char) * 2

#if 1	//2021-09-24
	INT8S Rssi_Lte08_S[2];						// 0x2D30	정수부 : Signed Char, 소수부 : Signed Char
	INT8S Rssi_Lte18_S[2];						// 0x2D31	정수부 : Signed Char, 소수부 : Signed Char
	INT8S Rssi_3G_S[2];							// 0x2D32	정수부 : Signed Char, 소수부 : Signed Char	//2021-09-24:11-25
	INT8S Rssi_Lte21_S[2];						// 0x2D33	정수부 : Signed Char, 소수부 : Signed Char	//2021-09-24:11-25		INT8S Rssi_WLte21_S[2];						// 0x2D33	정수부 : Signed Char, 소수부 : Signed Char
	INT8S Rssi_Lte26_20M_S[2];					// 0x2D34	정수부 : Signed Char, 소수부 : Signed Char
	INT8S Rssi_Lte26_10M_S[2];					// 0x2D35	정수부 : Signed Char, 소수부 : Signed Char
	INT8S Rssi_Lte08_M[2];						// 0x2D36	정수부 : Signed Char, 소수부 : Signed Char
	INT8S Rssi_Lte18_M[2];						// 0x2D37	정수부 : Signed Char, 소수부 : Signed Char
	INT8S Rssi_Lte21_M[2];						// 0x2D38	정수부 : Signed Char, 소수부 : Signed Char	//2021-09-24:11-25		INT8S Rssi_WLte21_M[2];						// 0x2D38	정수부 : Signed Char, 소수부 : Signed Char
	INT8S Rssi_Lte26_20M_M[2];					// 0x2D39	정수부 : Signed Char, 소수부 : Signed Char
	INT8S Rssi_Lte26_10M_M[2];					// 0x2D3A	정수부 : Signed Char, 소수부 : Signed Char

	INT8S Rssi_High_Lte08_S[2];					// 0x2D3B	정수부 : Signed Char, 소수부 : Signed Char
	INT8S Rssi_High_Lte18_S[2];					// 0x2D3C	정수부 : Signed Char, 소수부 : Signed Char
	INT8S Rssi_High_3G_S[2];					// 0x2D3D	//2021-09-24:11-25	
	INT8S Rssi_High_Lte21_S[2];					// 0x2D3E	//2021-09-24:11-25			INT8S Rssi_High_WLte21_S[2];				// 0x2D3E	정수부 : Signed Char, 소수부 : Signed Char
	INT8S Rssi_High_Lte26_20M_S[2];				// 0x2D3F	정수부 : Signed Char, 소수부 : Signed Char
	INT8S Rssi_High_Lte26_10M_S[2];				// 0x2D40	정수부 : Signed Char, 소수부 : Signed Char
	INT8S Rssi_High_Lte08_M[2];					// 0x2D41	정수부 : Signed Char, 소수부 : Signed Char
	INT8S Rssi_High_Lte18_M[2];					// 0x2D42	정수부 : Signed Char, 소수부 : Signed Char
	INT8S Rssi_High_Lte21_M[2];					// 0x2D43	정수부 : Signed Char, 소수부 : Signed Char	//2021-09-24:11-25			INT8S Rssi_High_WLte21_M[2];				// 0x2D43	정수부 : Signed Char, 소수부 : Signed Char
	INT8S Rssi_High_Lte26_20M_M[2];				// 0x2D44	정수부 : Signed Char, 소수부 : Signed Char
	INT8S Rssi_High_Lte26_10M_M[2];				// 0x2D45	정수부 : Signed Char, 소수부 : Signed Char

	INT8U Rssi_High_ContinueTime[2];			// 0x2D46	//1~600Sec
	INT8U Rssi_High_Mode;						// 0x2D47	//0x00: Payload Off, 0x01: No Action, 0x02: Alarm만 보고

	INT8S Rssi_3G_M[2];							// 0x2D48	//2021-09-24:11-25		정수부 : Signed Char, 소수부 : Signed Char
	INT8S Rssi_High_3G_M[2];					// 0x2D49	//2021-09-24:11-25		정수부 : Signed Char, 소수부 : Signed Char
#endif 
	
	INT8U FwdCalPwr_Lte26_10M_S[2];				// 0x2E14	연산 정수부 : Unsigned Char, 소수부 : Unsigned Char, 0.1dB Step	
	INT8S FwdOutDtuAttn_Lte26_10M_S;			// 0x2E17	Dtu Value(Signed Char) * 2, 0.5dB Step	
	INT8U FwdCalPwr_Lte26_10M_M[2];				// 0x2E18, Mimo Type Only	연산 정수부 : Unsigned Char, 소수부 : Unsigned Char, 0.1dB Step	
	INT8S FwdOutDtuAttn_Lte26_10M_M;			// 0x2E1B, Mimo Type Only	Dtu Value(Signed Char) * 2, 0.5dB Step	

	INT8U FwdPwr_Lte26_20M_10M_S[2];			// 0x2E1C	정수부 : Unsigned Char, 소수부 : Unsigned Char, 0.1dB Step	
	INT8U FwdOutUpperLmt_Lte26_20M_10M_S[2];	// 0x2E1D	정수부 : Unsigned Char, 소수부 : Unsigned Char, 0.1dB Step
	INT8U FwdOutLowerLmt_Lte26_20M_10M_S[2];	// 0x2E1E	정수부 : Unsigned Char, 소수부 : Unsigned Char, 0.1dB Step
	INT8S FwdOutAttn_Lte26_20M_10M_S;			// 0x2E1F	Value(Signed Char) * 2, 0.5dB Step	

	INT8U FwdPwr_Lte26_20M_10M_M[2];			// 0x2E20	정수부 : Unsigned Char, 소수부 : Unsigned Char, 0.1dB Step	
	INT8U FwdOutUpperLmt_Lte26_20M_10M_M[2];	// 0x2E21	정수부 : Unsigned Char, 소수부 : Unsigned Char, 0.1dB Step
	INT8U FwdOutLowerLmt_Lte26_20M_10M_M[2];	// 0x2E22	정수부 : Unsigned Char, 소수부 : Unsigned Char, 0.1dB Step
	INT8S FwdOutAttn_Lte26_20M_10M_M;			// 0x2E23	Value(Signed Char) * 2, 0.5dB Step	

	INT8S FwdOutDtuAttn_Lte18_S;				// 0x2E24	DTU Value(Signed Char) * 2
	INT8S FwdOutDtuAttn_Lte18_M;				// 0x2E25	DTU Value(Signed Char) * 2

	INT8S FwdOutVariAttn_WLte21_S;				// 0x2E26	AMP Value(Signed Char) * 2
	INT8S FwdOutVariAttn_WLte21_M;				// 0x2E27	AMP Value(Signed Char) * 2
	INT8S FwdOutVariAttn_2G_Lte08_S;			// 0x2E28	AMP Value(Signed Char) * 2
	INT8S FwdOutVariAttn_Lte08_M;				// 0x2E29	AMP Value(Signed Char) * 2
	INT8S FwdOutVariAttn_Lte18_S;				// 0x2E2A	AMP Value(Signed Char) * 2
	INT8S FwdOutVariAttn_Lte18_M;				// 0x2E2B	AMP Value(Signed Char) * 2
	INT8S FwdOutVariAttn_Lte26_20M_10M_S;		// 0x2E2C	AMP Value(Signed Char) * 2
	INT8S FwdOutVariAttn_Lte26_20M_10M_M;		// 0x2E2D	AMP Value(Signed Char) * 2

	INT8S FwdOutDtuAttn_Lte08_M;				// 0x2E30	DTU Value(Signed Char) * 2

#if 1
	////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////
	////////// Internal A_ID //////////////////
	////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////
	// WCDMA/LTE21 SISO, 2G/LTE08 SISO, LTE1.8 SISO, LTE26 SISO  WCDMA/LTE21 MIMO, 2G/LTE08 MIMO, LTE1.8 MIMO, LTE26 MIMO

	INT8U TempCompOnOff[PAU_TOTAL_INX_MAX];			// 0xA000		AMP //0x00 : ON, 0x01 : OFF
	INT8S TempOffset;								// 0xA001			
	INT8U RCUAddVer;								// 0xA006		//0x16 : 16
	INT8U ODUVer[2];								// 0xA007		MIMO DigtalBdVersion
	INT8U FPGAVer[2];								// 0xA008		MIMO FpgaVersion1st


	INT8U AlarmMask;								// 0xA00D		//0x00 : UnMask, 0x01 : Mask

	INT8S ModuleTemp[PAU_TOTAL_INX_MAX];			// 0xA013		AMP Temp
		
	INT8U ApdDpdVer[DTU_MAX][2];					// 0xA02C		//0x16 0x01 : 1.6.01

	INT8U FpgaFrameID[DTU_MAX][3];					// 0xA02D, Tx 수신		

	INT8U RcuIP[4];									// 0xA02E		//IP 1.2.3.4 경우 0x01020304 전송
	INT8U RcuMac[6];								// 0xA02F		//MAC 00.01.02.03.04.05.06 0x00010203040506 전송

	INT8U FpgaIP[DTU_MAX][4];						// 0xA030		DIG //IP 1.2.3.4 경우 0x01020304 전송
	INT8U FpagMac[DTU_MAX][6];						// 0xA031		DIG //MAC 00.01.02.03.04.05.06 0x00010203040506 전송

	INT8U IDStatus;									// 0xA032		0x00 : 정상, 0x01 : 이상, MiBOS QRO. ID 필드 상위 4bit와 하위 4bit 값이 상이한 경우 이상으로 보고

	INT8U Note[100];			 					// 0xA056		//2017-03-15 Note	2017-02-21	GUI에서 입력받은 data 그대로 저장 한글포함 최대 15문자 저장 가능 GUI 표시는 Main 화면에 표시

	ST_DigPwrVolt DigPwrVolt[DTU_MAX];				// 0xA05F 		dig

	INT8U PsuFanSpeed[2];							// 0xA062		0~100%, Step 1%

	ST_PAU_SW PauSwSts;								// 0xA065

	INT8U PsuFanAlm[2];								// 0xA067		// 0: PSU 1, 1: PSU 2	

	INT8U DoorOpenFrontAlarm[DTU_MAX];				// 0xA06B		// Siso DTU에만 연결 Door1,Door2
	
	INT8U AcInVolt[2];								// 0xA071		Value(signed 16bit) (V)	1Step
	ST_PSU_DC_STS DcOutVolt;						// 0xA072		Value(signed 16bit) (V)	0.1Step
	INT8U BatteryVolt[2];							// 0xA073		Value(signed 16bit) (V) 0.1Step
	ST_PSU_DC_STS LoadCurrent;						// 0xA074		Value(signed 16bit) (V) 1Step

	INT8U UvAcAlarm;								// 0xA076
	ST_PSU_DC_ALM DcOvAlarm;						// 0xA077
	ST_PSU_DC_ALM DcUvAlarm;						// 0xA078
	ST_PSU_DC_ALM DcOcAlarm;						// 0xA079

	INT8U GuiID[11];								// 0xA086		default : skt
	INT8U GuiPassWord[11];							// 0xA087		default : skt123qwe
			
	INT8U FrameIdTxSend[DTU_MAX][3];				// 0xA088		
	INT8U FrameIdRxRecv[DTU_MAX][3];				// 0xA08B		
	INT8U FrameIdRxSend[DTU_MAX][3];				// 0xA08C		

	INT8U NodeName[(NODE_NAME_LEN+1)];				// 0xA08D		
	INT8U NodeNameNullData;							//2017-03-28 NULL
	INT8U NodeNameLen;								// I-storm Use

	INT8U DtuFanAlm[4];								// 0xA091		//0: DTU SISO1, 1: DTU SISO2, 2: DTU MIMO1, 3: DTU MIMO2

	INT8U TotalSumPwr[4];							// 0xA092 1 KWh Step
	INT8U RealPwr[2];								// 0xA093 1 Wh Step
	INT8U OneHourAvgPwr[2];							// 0xA094 1 Wh Step
	INT8U OneDayAvgPwr[2];							// 0xA095 1 Wh Step
	INT8U OneWeekAvgPwr[2];							// 0xA096 1 Wh Step
	INT8U MonthAvgPwr[12][2];						// 0xA097 1 Wh Step, 12 == 1~12 month
	
	INT8S PsuTemp;									// 0xA099

	INT8U RcuCpuDutyCycle;							// 0xA09A		
	INT8U DtuCpuDutyCycle[DTU_MAX];					// 0xA09B		

	INT8U PsuHighTempAlm;							// 0xA09C
	INT8U PsuHighTempSdAlm;							// 0xA09D
	INT8U PsuRipple_5_6V;							// 0xA09E
	INT8U OvAcAlarm;								// 0xA09F

	INT8U SystemBarCodeLen;							// 임시 사용 
	INT8U SystemBarCode[(NODE_NAME_LEN+1)];			// 0xA0A0

	
	
	INT8U DelayMeasureVal[6];						// 0xA1F6		범위 : 0 ~ 24000 = 0 ~ 240usec/0.01usec,순수 구간 측정 Delay (왕복 구간)

	INT8U OpticSw;									// 0xA25A		0x00 : 미절체, 0x01 : 절체

	INT8U BIPError0Cnt[2];							// 0xA27B		//Main, SFP0, Siso Board, 상위 연동 
	INT8U ExtBIPError0Cnt[2];						// 0xA27D		//Ext0, SFP1, Siso Board, Cascade 연동 
	INT8U ExtBIPError1Cnt[2];						// 0xA27E		//Ext1, SFP2, Siso Board, MIMO DTU 연동 
	INT8U ExtBIPError2Cnt[2];						// 0xA27F		//Ext2, SFP3, Mimo Board, SISO DTU 연동 

//	INT8U TS2ReturnOnOff[DTU_MAX][3];				// 0xA29A		

	INT8U DPDOnOff_Lte18_S;							// 0xA2CC	ON:0x00, OFF:0x01
	INT8U DPDStatus_Lte18_S;						// 0xA2D0	ON:0x00, OFF:0x01

	INT8U DPDOnOff_Lte18_M;							// 0xA2D1	ON:0x00, OFF:0x01
	INT8U DPDStatus_Lte18_M;						// 0xA2D5	ON:0x00, OFF:0x01

	INT8U DPDErrStatus_Lte18_S[2];					// 0xA2D8	
	INT8U DPDErrStatus_Lte18_M[2];					// 0xA2D9	

//	INT8U DigFeedBackPwr_Lte18_S[2];				// 0xA2DC	Value(Signed Char) * 10
//	INT8U DigFeedBackPwr_Lte18_M[2];				// 0xA2DD	Value(Signed Char) * 10
		
	ST_HiddenAmpFbIndex1Byte AmpFeedBackTempAtt;	// 0xA2DF	Value(unSigned Char) * 2
	ST_HiddenAmpFbIndex2Byte AmpFeedBackPwr;		// 0xA2E0	Value(Signed Char) * 10
	ST_HiddenAmpFbIndex1Byte AmpFeedBackPwrOffset;	// 0xA2E1	Value(Signed Char) * 10
	ST_HiddenAmpFbIndex1Byte AmpFeedBackAtt;		// 0xA2E2	Value(unSigned Char) * 2
	ST_HiddenAmpFbIndex1Byte AmpFeedBackAttOffset;	// 0xA2E3	Value(unSigned Char) * 2

	INT8U DPDOnOff_Lte21_S;							// 0xA2E4	ON:0x00, OFF:0x01
	INT8U DPDOnOff_Lte21_M;							// 0xA2E5	ON:0x00, OFF:0x01
	INT8U DPDOnOff_Lte26_S;							// 0xA2E6	ON:0x00, OFF:0x01
	INT8U DPDOnOff_Lte26_M;							// 0xA2E7	ON:0x00, OFF:0x01

	INT8U DPDStatus_Lte21_S;						// 0xA2E8	
	INT8U DPDStatus_Lte21_M;						// 0xA2E9	
	INT8U DPDStatus_Lte26_S;						// 0xA2EA	
	INT8U DPDStatus_Lte26_M;						// 0xA2EB	

	INT8U DPDErrStatus_Lte21_S[2];					// 0xA2EC	
	INT8U DPDErrStatus_Lte21_M[2];					// 0xA2ED	
	INT8U DPDErrStatus_Lte26_S[2];					// 0xA2EE	
	INT8U DPDErrStatus_Lte26_M[2];					// 0xA2EF	

//	INT8U DigFeedBackPwr_Lte21_S[2];				// 0xA2F4	Value(Signed Char) * 10
//	INT8U DigFeedBackPwr_Lte21_M[2];				// 0xA2F5	Value(Signed Char) * 10
//	INT8U DigFeedBackPwr_Lte26_S[2];				// 0xA2F6	Value(Signed Char) * 10
//	INT8U DigFeedBackPwr_Lte26_M[2];				// 0xA2F7	Value(Signed Char) * 10

	INT8U FwdFPGADelaySet_Lte21_S[2];				// 0xA2F8	MiBOS Value * 100 (0.01usec 단위)
	INT8U FwdFPGADelaySet_Lte21_M[2];				// 0xA2F9	MiBOS Value * 100 (0.01usec 단위)
	INT8U FwdFPGADelaySet_Lte26_20M_S[2];			// 0xA2FA	MiBOS Value * 100 (0.01usec 단위)
	INT8U FwdFPGADelaySet_Lte26_20M_M[2];			// 0xA2FB	MiBOS Value * 100 (0.01usec 단위)

	INT8U RvsFPGADelaySet_Lte21_S[2];				// 0xA2FC	MiBOS Value * 100 (0.01usec 단위)
	INT8U RvsFPGADelaySet_Lte21_M[2];				// 0xA2FD	MiBOS Value * 100 (0.01usec 단위)
	INT8U RvsFPGADelaySet_Lte26_20M_S[2];			// 0xA2FE	MiBOS Value * 100 (0.01usec 단위)
	INT8U RvsFPGADelaySet_Lte26_20M_M[2];			// 0xA2FF	MiBOS Value * 100 (0.01usec 단위)

	INT8U OptReset[DTU_MAX];						// 0xA500	0x00 : Reset, 0x01 : normal
	
	ST_OpticAlarm 	Opt0Alarm;						// 0xA501	//Main, SFP0, Siso Board, 상위 연동 
	ST_OpticAlarm 	ExtOpt0Alarm;					// 0xA50D	//Ext0, SFP1, Siso Board, Cascade 연동 
	ST_OpticAlarm 	ExtOpt1Alarm;					// 0xA50F	//Ext1, SFP2, Siso Board, MIMO DTU 연동 
	ST_OpticAlarm 	ExtOpt2Alarm;					// 0xA511	//Ext2, SFP3, Mimo Board, SISO DTU 연동 
	
	INT8U Bip0SumCnt[4];							// 0xA52A	//Main, SFP0, Siso Board, 상위 연동 
	INT8U ExtBip0SumCnt[4];							// 0xA533	//Ext0, SFP1, Siso Board, Cascade 연동 
	INT8U ExtBip1SumCnt[4];							// 0xA534	//Ext1, SFP2, Siso Board, MIMO DTU 연동 
	INT8U ExtBip2SumCnt[4];							// 0xA536	//Ext2, SFP3, Mimo Board, SISO DTU 연동 

    //ST_SerdesAlarm 	SerdesAlarm;       			// 0xA545   //0 : Normal, 1: Alarm

	ST_HiddenSfpIndex SfpTxPwr_5G[DTU_MAX];			// 0xA54C  //498410 Log(Dec*0.0001) = -3.0 [dBm]
	ST_HiddenSfpIndex SfpAlarmFlag_5G[DTU_MAX];		// 0xA54E  //TBD 
	ST_HiddenSfpIndex SfpWarningFlag_5G[DTU_MAX];	// 0xA550  //TBD

	INT8S TempOdu[DTU_MAX];							// 0xA566	signed char

//	INT8U DigLock_Pll10M[DTU_MAX];					// 0xA569	0x00 : Normal, 0x01 : Alarm
//	INT8U DigLock_AD9516[DTU_MAX];					// 0xA56A	0x00 : Normal, 0x01 : Alarm
	INT8U DigLock_FpgaDcmCore[DTU_MAX];				// 0xA56B	0x00 : Normal, 0x01 : Alarm
//	INT8U DigLock_Hmc1063[DTU_MAX];					// 0xA56C	0x00 : Normal, 0x01 : Alarm

	INT8U RoInstallCnt;								// 0xA615		//RO 설치 수

	ST_CDMA_FA_PWR		CdmaFAPwr;					// 0xAB27		정수부 소수부

	//2016-07-18 Check 추후 변경 
#ifdef NEVER
	INT8U EmhsMhsShsHubSumAlarm;					// 0xAB17		//EMHS/MHS/SHS/HUB 상태,0x00:Normal, 0x01:SUM_Alarm,Tree 정보 표시용 등의 용도로 사용 (Broad Cast Data)

	ST_TREESTS TreeSts;								// 0xAB18		
	ST_TREESTS AddOnTreeSts;						// 0xAB51	

	ST_InstallStsStr AddOnInstallInformation;		// 0xAB53		//ADDON
	ST_InstallStsStr AmhsQroInstallInformation;		// 0xAB58		//AMHS-RO
	ST_InstallStsStr AmhsAroInstallInformation;		// 0xAB59		//AMHS-ARO

	ST_TREESTS AmhsQroTreeSts;		// 0xAB5A
	ST_TREESTS AmhsAroTreeSts;		// 0xAB5B

	ST_MHS_DELAY_DATA	RmtCasAro_Mhs_In[PATH_TYPE_MAX];			//0xAB6D			//기존 Donoer 서비스의 ARO Cacade Offset
	ST_MHS_DELAY_DATA	RmtCasAro_Qro_Mhs_In[PATH_TYPE_MAX];		//0xAB6E			//기존 Donoer 서비스의 ARO-QRO Cacade Offset

	ST_AMHS_DELAY_DATA	RmtCasAro_AMhs_In[PATH_TYPE_MAX];			//0xAB7A				//대용량 장비 서비스의 ARO Cascade Offset
	ST_AMHS_DELAY_DATA	RmtCasAro_Qro_AMhs_In[PATH_TYPE_MAX];		//0xAB7B				//대용량 장비 서비스의 ARO->QRO Cascade Offset


	ST_MHS_DELAY_DATA	MhsTotalDelayMeasure;						//0xAB81			
	ST_MHS_DELAY_DATA	MhsTotalDelayOffset[PATH_TYPE_MAX];			//0xAB82

	ST_AMHS_DELAY_DATA	AMhsTotalDelayMeasure;						//0xAB83			
	ST_AMHS_DELAY_DATA	AMhsTotalDelayOffset[PATH_TYPE_MAX];		//0xAB84


	ST_MHS_CAS_DELAY_DATA	RmtCasOffsetAro_Mhs_In[PATH_TYPE_MAX];			//0xAB8C		// 11-5			//기존 Donoer 서비스의 ARO Cacade Offset
	ST_MHS_CAS_DELAY_DATA	RmtCasOffsetAro_Qro_Mhs_In[PATH_TYPE_MAX];		//0xAB8D		// 13-5			//기존 Donoer 서비스의 ARO-QRO Cacade Offset

	ST_AMHS_CAS_DELAY_DATA	RmtCasOffsetAro_AMhs_In[PATH_TYPE_MAX];			//0xAB90		// 12-5				//대용량 장비 서비스의 ARO Cascade Offset
	ST_AMHS_CAS_DELAY_DATA	RmtCasOffsetAro_Qro_AMhs_In[PATH_TYPE_MAX];		//0xAB91		// 14-5				//대용량 장비 서비스의 ARO->QRO Cascade Offset
	//
#endif /* NEVER */



	ST_MhsFwdDigIndex1Byte	Fwd0DigInPwr;								// 0xAB96	Signed Char*2
	ST_MhsFwdDigIndex1Byte	Fwd1DigInPwr;								// 0xAB97	Signed Char*2

	ST_InstallStsStr 		iRoInstallInformation;						// 0xAB9A	iMHS,iRO
	INT8U iEmhsMhsShsHubSumAlarm;										// 0xAB9B	
	ST_TREESTS 				iTreeSts;									// 0xAB9C		

	ST_RoCascaDelay 		iRoCascaDelay;								// 0xABA7

	// LTE26 20M
	ST_HiddenAmpIndex2Byte Rvs0InPwr;			// 0xAC00		//정수부 : Signed Char, 소수부 : Signed Char						
	ST_HiddenAmpIndex1Byte Rvs0InPwrOffset;		// 0xAC01		//Value(Signed Char) * 2
	ST_HiddenAmpIndex2Byte Rvs0InALCLvl;		// 0xAC02		//정수부 : Signed Char, 소수부 : Signed Char													
	ST_HiddenAmpIndex1Byte Rvs0InALCOnOff;		// 0xAC03		0x00:ON 0x01:OFF
	ST_HiddenAmpIndex2Byte Rvs0SDLvl;			// 0xAC04		//정수부 : Signed Char, 소수부 : Signed Char					
	ST_HiddenAmpIndex1Byte Rvs0Attn;			// 0xAC05		Value(Signed Char) * 2					
	ST_HiddenAmpIndex1Byte Rvs0OffsetAttn;		// 0xAC06		Value(Signed Char) * 2						
	ST_HiddenAmpIndex1Byte Rvs0DtuTempAttn;		// 0xAC07		DTU, Value(Signed Char) * 2						
	// LTE26 10M
	ST_HiddenAmp1Index2Byte Rvs1InPwr;			// 0xAC08		//정수부 : Signed Char, 소수부 : Signed Char						
	ST_HiddenAmp1Index1Byte Rvs1InPwrOffset;	// 0xAC09		//Value(Signed Char) * 2
	ST_HiddenAmp1Index2Byte Rvs1InALCLvl;		// 0xAC0A		//정수부 : Signed Char, 소수부 : Signed Char													
	ST_HiddenAmp1Index1Byte Rvs1InALCOnOff;		// 0xAC0B		0x00:ON 0x01:OFF
	ST_HiddenAmp1Index2Byte Rvs1SDLvl;			// 0xAC0C		//정수부 : Signed Char, 소수부 : Signed Char					
	ST_HiddenAmp1Index1Byte Rvs1Attn;			// 0xAC0D		Value(Signed Char) * 2					
	ST_HiddenAmp1Index1Byte Rvs1OffsetAttn;		// 0xAC0E		Value(Signed Char) * 2						
	//ST_HiddenAmp1Index1Byte Rvs1DtuTempAttn;	// 0xAC0F		DTU, 	//2016-05-24	Value(Signed Char) * 2						

	//ST_FwdDigIndex2Byte	   FwdDigPwr;			// 0xAC10		정수부 : Signed Char, 소수부 : Signed Char, 	Digital
	ST_HiddenAmpFbIndex1Byte FwdPwrOffset; 		// 0xAC11		Value(Signed Char) * 10				
	ST_HiddenAmpFbIndex1Byte FwdOffsetAttn;		// 0xAC12		Digital Board 제어 Value(Signed Char) * 2					
	ST_HiddenAmpFbIndex1Byte FwdDtuTempAttn;	// 0xAC13		//2016-06-20	Digital Board 제어 Value(Signed Char) * 2	

	INT8U FwdFPGADelaySet_Lte08_S[2];			// 0xAC15		MiBOS Value * 100 (0.01usec 단위)
	INT8U FwdFPGADelaySet_Lte08_M[2];			// 0xAC16		MiBOS Value * 100 (0.01usec 단위)
	INT8U FwdFPGADelaySet_Lte18_S[2];			// 0xAC19		MiBOS Value * 100 (0.01usec 단위)
	INT8U FwdFPGADelaySet_Lte18_M[2];			// 0xAC1A		MiBOS Value * 100 (0.01usec 단위)
	INT8U RvsFPGADelaySet_Lte08_S[2];			// 0xAC1B		MiBOS Value * 100 (0.01usec 단위)
	INT8U RvsFPGADelaySet_Lte08_M[2];			// 0xAC1C		MiBOS Value * 100 (0.01usec 단위)
	INT8U RvsFPGADelaySet_Lte18_S[2];			// 0xAC1F		MiBOS Value * 100 (0.01usec 단위)
	INT8U RvsFPGADelaySet_Lte18_M[2];			// 0xAC20		MiBOS Value * 100 (0.01usec 단위)

	ST_HiddenAmpIndex4Byte  	AmpStsRx0PllFreq;	// 0xAC32
	ST_HiddenAmp1Index4Byte 	AmpStsRx1PllFreq;	// 0xAC33		LTE26 10M	
	ST_HiddenAmpFbIndex1Byte 	AmpStsTx0TplAttn;	// 0xAC34		AMP		

	ST_HiddenAmpIndex1Byte 		AmpStsRvs0AlcAttn;	// 0xAC35		Value(Signed Char) * 2							
	ST_HiddenAmp1Index1Byte 	AmpStsRvs1AlcAttn;	// 0xAC36		LTE26 10M		Value(Signed Char) * 2							

	ST_HiddenAmpFbIndex2Byte 	AmpStsRetrunLoss;	// 0xAC37		정수부 : Signed Char, 소수부 : Signed Char, 
	ST_HiddenAmpIndex2Byte 		AmpStsRx0DetVolt;	// 0xAC38		정수부 : Signed Char, 소수부 : Signed Char, 
	ST_HiddenAmp1Index2Byte 	AmpStsRx1DetVolt;	// 0xAC39		LTE26 10M	정수부 : Signed Char, 소수부 : Signed Char, 

	ST_HiddenAmpFbIndex2Byte 	AmpThresholdOverTempLmt;			// 0xAC3A		정수부 : Signed Char, 소수부 : Signed Char
	ST_HiddenAmpFbIndex2Byte 	AmpThresholdOverTempRecovery;		// 0xAC3B		정수부 : Signed Char, 소수부 : Signed Char
	ST_HiddenAmpFbIndex2Byte 	AmpThresholdOverPwrLmt;				// 0xAC3C		정수부 : Signed Char, 소수부 : Signed Char
	ST_HiddenAmpFbIndex2Byte 	AmpThresholdReturnLossLmt;			// 0xAC3D		정수부 : Signed Char, 소수부 : Signed Char
	ST_HiddenAmpFbIndex2Byte 	AmpThresholdReturnLossRecovery;		// 0xAC3E		정수부 : Signed Char, 소수부 : Signed Char
	
	ST_HiddenAmpFbIndex2Byte 	AmpFwdDelayOffset; 			// 0xAC45	
	ST_HiddenAmpFbIndex2Byte    DigFwdDelayOffset; 			// 0xAC46	
	ST_HiddenAmpIndex2Byte 		AmpRvs0DelayOffset; 		// 0xAC47						
	ST_HiddenRvsDelay10M2Byte 	AmpRvs1DelayOffset; 		// 0xAC48								
	ST_HiddenAmpIndex2Byte 		DigRvs0DelayOffset;			// 0xAC49	
	ST_HiddenRvsDelay10M2Byte 	DigRvs1DelayOffset;			// 0xAC4A		
	
	ST_HiddenAmpIndex2Byte 		Rvs0OutPwr;					// 0xAC4B		//정수부 : Signed Char, 소수부 : Signed Char					
	ST_HiddenAmpIndex1Byte 		Rvs0OutPwrOffset;			// 0xAC4C		//Value(Signed Char) * 2				
	ST_HiddenAmp1Index2Byte 	Rvs1OutPwr;					// 0xAC4D		//정수부 : Signed Char, 소수부 : Signed Char					
	ST_HiddenAmp1Index1Byte 	Rvs1OutPwrOffset;			// 0xAC4E		///Value(Signed Char) * 2				
	ST_RvsdDigIndex2Byte 	   	Rvs0DigInPwr;				// 0xAC4F		//  정수부 : Signed Char, 소수부 : Signed Char				
	ST_RvsdDigIndex2Byte  	  	Rvs1DigInPwr;				// 0xAC50		//  정수부 : Signed Char, 소수부 : Signed Char				

	INT8U RemoteType;	//2017-06-21	[RMT_TYPE_MAX];							// 0xAC54		//RCU, DTU SISO, DTU MIMO,	0x00 : MiBOS-L60,0x01 : MiBOS

	INT8U MimoStandbyModeSts;								// 0xAC6B			0x00: On, 0x01: Off

//	INT8U Lte08FwdPathSel_Dtu;								// 0xAC8E		0x00: SISO, 0x01: MIMO
//	INT8U Lte18FwdPathSel_Dtu;								// 0xAC8F		0x00: SISO, 0x01: MIMO

	INT8U CFROnOff_WLte21_S;								// 0xAC90			0x00: On, 0x01: Off
	INT8U CFROnOff_WLte21_M;								// 0xAC91			0x00: On, 0x01: Off
	INT8U CFROnOff_Lte26_S;									// 0xAC92			0x00: On, 0x01: Off
	INT8U CFROnOff_Lte26_M;									// 0xAC93			0x00: On, 0x01: Off

	INT8U CFRThreshold_WLte21_S;							// 0xAC94			Value(Unsigned Char) * 2
	INT8U CFRThreshold_WLte21_M;							// 0xAC95			Value(Unsigned Char) * 2
	INT8U CFRThreshold_Lte26_S;								// 0xAC96			Value(Unsigned Char) * 2
	INT8U CFRThreshold_Lte26_M;								// 0xAC97			Value(Unsigned Char) * 2

	ST_HiddenAmpFbIndex4Byte 	AmpFeedBackPllFreq;			// 0xAC99							

	ST_HiddenAmpFbIndex1Byte 	AmpFwdOffsetAttn;			// 0xAC9B		Value(Signed Char) * 2					
	ST_HiddenAmpFbIndex1Byte 	AmpAttPairOnOff;			// 0xAC9C		0x00: On, 0x01: Off			
	INT8U BatteryChargeOnOff;								// 0xAC9D	//PSU
	INT8U RcuBatteryChargeOnOff;							// 0xAC9D	//RCU 사용 

	ST_HiddenAmpFbIndex2Byte 	FwdDigPwr_DPD;				// 0xAC9E
	ST_HiddenAmpFbIndex2Byte 	FeedBackPwr_DPD;			// 0xAC9F
	ST_HiddenAmpFbIndex4Byte 	Counter_DPD;				// 0xACA0
	INT8U Counter_DPDReset[DTU_MAX][4];						// 0xACA1

	ST_DtuPayLoadOff			DtuPayLoadOff;				// 0xACA2

	ST_DelayMeasureRo DelayMeasureRo;						// 0xACB0		//0: Delay 측정값 Br Ext.0 (하위 ARO), 1: Delay 측정값 Br Ex. 1 (하위 QRO)
	INT8U AroRingConnect;									// 0xACB1

	ST_ROLINKSTS iRoLinkSts;								// 0xACB4

	INT8U DPDOnOff_Lte08_S;									// 0xACB6	ON:0x00, OFF:0x01
	INT8U DPDOnOff_Lte08_M;									// 0xACB7	ON:0x00, OFF:0x01
	INT8U DPDStatus_Lte08_S;								// 0xACB8	
	INT8U DPDStatus_Lte08_M;								// 0xACB9	
	INT8U DPDErrStatus_Lte08_S[2];							// 0xACBA	
	INT8U DPDErrStatus_Lte08_M[2];							// 0xACBB	
//	INT8U DigFeedBackPwr_Lte08_S[2];						// 0xACBE	Value(Signed Char) * 10
//	INT8U DigFeedBackPwr_Lte08_M[2];						// 0xACBF	Value(Signed Char) * 10
		
	INT8U LoweriRoSts;										// 0xACC0		//0x00:Normal, 0x01:SUM_Alarm

	INT8U CFROnOff_Lte08_S;									// 0xACC1			0x00: On, 0x01: Off
	INT8U CFROnOff_Lte08_M;									// 0xACC2			0x00: On, 0x01: Off
	INT8U CFROnOff_Lte18_S;									// 0xACC3			0x00: On, 0x01: Off
	INT8U CFROnOff_Lte18_M;									// 0xACC4			0x00: On, 0x01: Off

	INT8U CFRThreshold_Lte08_S;								// 0xACC5			Value(Unsigned Char) * 2
	INT8U CFRThreshold_Lte08_M;								// 0xACC6			Value(Unsigned Char) * 2
	INT8U CFRThreshold_Lte18_S;								// 0xACC7			Value(Unsigned Char) * 2
	INT8U CFRThreshold_Lte18_M;								// 0xACC8			Value(Unsigned Char) * 2

	INT8U TestPatternOnOff[8];								// 0xACC9		
	
	INT8U SimState;											// 0xACCA
	INT8U SimDebugMsg[SIM_DBG_LEN];							// 0xACCB
	INT8U SimStart;											// 0xACCC

	INT8U SimVswrThreshold[2];								// 0xACCD	
	INT8U SimAcThreshold[2];								// 0xACCE	
	INT8U SimPwrThreshold_Mimo[2];							// 0xACCF	
	INT8U SimPwrThreshold_Siso[2];							// 0xACD0	

	INT8U TestPatternLoadingSts[DTU_MAX];					// 0xACD1
	INT8U TestPatternMode[DTU_MAX];							// 0xACD2

#ifdef NEVER
	ST_RoCascaDelay RoCascaDelay;					// 0xAD13		
#endif /* NEVER */

	ST_HiddenAmpFbIndex2Byte 	DigFeedBackPwr; 	// 0xAD14		// Digital	
	ST_HiddenAmpIndex1Byte   	DigRvs0Attn;		// 0xAD15					

	INT8U FAAlocation_3G;							// 0xAD16		0x00 : FA3G_LOC_4FA_SISO, FA3G_LOC_4FA_MIMO

	ST_HiddenAmpFbIndex2Byte 	AmpDcVolt; 			// 0xAD1C		//0.1V Step

	INT8U FwdFPGADelaySet_Lte26_10M_S[2];			// 0xAD1D		MiBOS Value * 100 (0.01usec 단위)
	INT8U FwdFPGADelaySet_Lte26_10M_M[2];			// 0xAD1E		MiBOS Value * 100 (0.01usec 단위)
	INT8U RvsFPGADelaySet_Lte26_10M_S[2];			// 0xAD1F		MiBOS Value * 100 (0.01usec 단위)
	INT8U RvsFPGADelaySet_Lte26_10M_M[2];			// 0xAD20		MiBOS Value * 100 (0.01usec 단위)

	ST_HiddenAmpIndex1Byte PauInsert;				// 0xAD25		//0x00:Insert, 0x01:Remove

#if 1	//2018-05-29 2018 PNCR	//2017-11-29
	ST_AMP_2BYTE HardClippingCnt;					// 0xAD26
	INT8U HardClippingLvl[PAU_MAX];					// 0xAD27		
	INT8U LofCnt[2];								// 0xAD28
	INT8U LofCnt_M[2];								// 0xAD29
#endif /* NEVER */		

	INT8U DownloadProgressRO;						// 0xAE04		This value has a between 0 and 100 with decimal digit, which is represented by percentage unit.		// JHKIM
	INT8U DownloadStateRO;							// 0xAE08		0x00 : Normal Operation,0x01 : State1. 0x02 : State2. ,0x03 : State3. 

	struct {
		INT8U Ctrl;									// 0xAE09		0x00 : Normal Operation, 0x01 : FTP 다운로드 시작, 0x02 : FTP 다운로드 후 RESET 대기, 0x03 : DTU RESET, 0x04 : FTP 다운로드 중지
		INT8U State[DTU_MAX];						// 0xAE0A		0x00 : Normal Operation, 0x01 : FTP 다운로드 (CPU), 0x02 : FTP 다운로드 (FPGA), 0x03 : FTP 다운로드 후 RESET 대기, 0x04 : FTP 다운로드 실패

		INT8U Progress_CPU[DTU_MAX];				// 0xAE0B		1st  byte; CPU 다운로드 진행률
		INT8U Progress_FPGA[DTU_MAX];				// 0xAE0B		2nd byte: FPGA 다운로드진행률
	} __attribute__((packed)) DownloadDTU;

	INT8U FpgaDebug[255];							// 0xFF01
	INT8U DigDebug[30];								// 0xFF02


	
	////////////////////////////////////////////////////////////////////////////////////////////////////////////////////
	INT8U CurrBandSelect_Lte08;
	INT8U CurrBandSelect_Lte18;
	INT8U CurrBandSelect_Lte21;
	INT8U CurrBandSelect_Lte26;


	INT8U CurrCWOnOff_3G_S;		 
	INT8U CurrCWOnOff_3G_M;		 
	INT8U CurrCWOnOff_Lte21_S;								
	INT8U CurrCWOnOff_Lte21_M;								
	INT8U CurrCWOnOff_2G_S;		 
	INT8U CurrCWOnOff_2G_M;		 
	INT8U CurrCWOnOff_Lte08_S;								
	INT8U CurrCWOnOff_Lte08_M;								
	INT8U CurrCWOnOff_Lte18_S;								
	INT8U CurrCWOnOff_Lte18_M;								
	INT8U CurrCWOnOff_Lte26_20M_S;							
	INT8U CurrCWOnOff_Lte26_20M_M;							
	INT8U CurrCWOnOff_Lte26_10M_S;							
	INT8U CurrCWOnOff_Lte26_10M_M;							


	INT8U DelayMeasuredDistace_Lte08[2];		// 0x0D44	범위:0~1200=0~120us /0.1usec	GUI 및 상위 표시용
	INT8U DelayMeasuredDistace_Lte18[2];		// 0x201D	범위:0~1200=0~120us /0.1usec	GUI 및 상위 표시용
	INT8U DelayMeasuredDistace_Lte21[2];		// 0x2021	범위:0~1200=0~120us /0.1usec	GUI 및 상위 표시용
	INT8U DelayMeasuredDistace_Lte26[2];		// 0x2022	범위:0~1200=0~120us /0.1usec	GUI 및 상위 표시용




	INT8U CurrBattInsert;							// 0x0210	0x00: 미설치, 0x01: 외장(27V), 0x02: 내장(29V), 0x03: 내장(48V)

	ST_InstallStsStr CurrInstallInformation;	// 0x113D //Install 
	ST_InstallStsStr CurriRoInstallInformation;	// 0xAB9A //Install 

	INT8U CurrFA_2G[6];


	INT8S CurrFwdOutAttn_2G_Lte08_S;				//TPL		
	INT8S CurrFwdOutAttn_Lte08_M;					//TPL					
	INT8S CurrFwdOutAttn_Lte18_S;					//TPL				
	INT8S CurrFwdOutAttn_Lte18_M;					//TPL				
	INT8S CurrFwdOutAttn_WLte21_S;					//TPL				
	INT8S CurrFwdOutAttn_WLte21_M;					//TPL				
	INT8S CurrFwdOutAttn_Lte26_20M_10M_S;			//TPL		
	INT8S CurrFwdOutAttn_Lte26_20M_10M_M;			//TPL		



	INT8U A_FwdOutUpperLmt[PAU_MAX][2];
	INT8U N_FwdOutUpperLmt[PAU_MAX][2];
	INT8U A_FwdOutLowerLmt[PAU_MAX][2];
	INT8U N_FwdOutLowerLmt[PAU_MAX][2];


#if 1	//2018-11-05 WaveAmp issue Att
	INT8S CtrlFwdOutAttn_2G_Lte08_S;				//User Ctrl	
	INT8S CtrlFwdOutAttn_Lte08_M;					//User Ctrl				
	INT8S CtrlFwdOutAttn_Lte18_S;					//User Ctrl			
	INT8S CtrlFwdOutAttn_Lte18_M;					//User Ctrl			
	INT8S CtrlFwdOutAttn_WLte21_S;					//User Ctrl			
	INT8S CtrlFwdOutAttn_WLte21_M;					//User Ctrl			
	INT8S CtrlFwdOutAttn_Lte26_20M_10M_S;			//User Ctrl	
	INT8S CtrlFwdOutAttn_Lte26_20M_10M_M;			//User Ctrl	
#endif /* NEVER */


#if 1	//2021-09-24
	INT8S A_Rssi_High_Lte08_S[2];					// 0x2D3B	정수부 : Signed Char, 소수부 : Signed Char
	INT8S A_Rssi_High_Lte18_S[2];					// 0x2D3C	정수부 : Signed Char, 소수부 : Signed Char
	INT8S A_Rssi_High_3G_S[2];						// 0x2D3D	//2021-09-24:11-25		
	INT8S A_Rssi_High_Lte21_S[2];					// 0x2D3E	//2021-09-24:11-25	INT8S A_Rssi_High_WLte21_S[2];					// 0x2D3E	정수부 : Signed Char, 소수부 : Signed Char
	INT8S A_Rssi_High_Lte26_20M_S[2];				// 0x2D3F	정수부 : Signed Char, 소수부 : Signed Char
	INT8S A_Rssi_High_Lte26_10M_S[2];				// 0x2D40	정수부 : Signed Char, 소수부 : Signed Char
	INT8S A_Rssi_High_Lte08_M[2];					// 0x2D41	정수부 : Signed Char, 소수부 : Signed Char
	INT8S A_Rssi_High_Lte18_M[2];					// 0x2D42	정수부 : Signed Char, 소수부 : Signed Char
	INT8S A_Rssi_High_Lte21_M[2];					// 0x2D43	//2021-09-24:11-25		INT8S A_Rssi_High_WLte21_M[2];					// 0x2D43	정수부 : Signed Char, 소수부 : Signed Char
	INT8S A_Rssi_High_Lte26_20M_M[2];				// 0x2D44	정수부 : Signed Char, 소수부 : Signed Char
	INT8S A_Rssi_High_Lte26_10M_M[2];				// 0x2D45	정수부 : Signed Char, 소수부 : Signed Char
	INT8S A_Rssi_High_3G_M[2];						// 0x2D49	//2021-09-24:11-25		

	INT8S N_Rssi_High_Lte08_S[2];					// 0x2D3B	정수부 : Signed Char, 소수부 : Signed Char
	INT8S N_Rssi_High_Lte18_S[2];					// 0x2D3C	정수부 : Signed Char, 소수부 : Signed Char
	INT8S N_Rssi_High_3G_S[2];						// 0x2D3D	//2021-09-24:11-25		
	INT8S N_Rssi_High_Lte21_S[2];					// 0x2D3E	//2021-09-24:11-25		INT8S N_Rssi_High_WLte21_S[2];					// 0x2D3E	정수부 : Signed Char, 소수부 : Signed Char
	INT8S N_Rssi_High_Lte26_20M_S[2];				// 0x2D3F	정수부 : Signed Char, 소수부 : Signed Char
	INT8S N_Rssi_High_Lte26_10M_S[2];				// 0x2D40	정수부 : Signed Char, 소수부 : Signed Char
	INT8S N_Rssi_High_Lte08_M[2];					// 0x2D41	정수부 : Signed Char, 소수부 : Signed Char
	INT8S N_Rssi_High_Lte18_M[2];					// 0x2D42	정수부 : Signed Char, 소수부 : Signed Char
	INT8S N_Rssi_High_Lte21_M[2];					// 0x2D43	//2021-09-24:11-25		INT8S N_Rssi_High_WLte21_M[2];					// 0x2D43	정수부 : Signed Char, 소수부 : Signed Char
	INT8S N_Rssi_High_Lte26_20M_M[2];				// 0x2D44	정수부 : Signed Char, 소수부 : Signed Char
	INT8S N_Rssi_High_Lte26_10M_M[2];				// 0x2D45	정수부 : Signed Char, 소수부 : Signed Char
	INT8S N_Rssi_High_3G_M[2];						// 0x2D49	//2021-09-24:11-25		
#endif 


#ifdef NEVER

	
	ST_InstallStsStr CurrInstallInformation;	// 0x113D //Install 
	ST_InstallStsStr CurrAddOnInstallInformation;	// 0xAB53 //Install 
	ST_InstallStsStr CurrAmhsQroInstallInformation;		// 0xAB5A		//AMHS-RO
	ST_InstallStsStr CurrAmhsAroInstallInformation;		// 0xAB5B		//AMHS-ARO


	

	INT8U CurrBandSelect_Lte;
	INT8U CurrBandSelect_LteA;
	INT8U CurrBandSelect_Wibro;

	INT8U CurrAmpStsRx1PllFreqLte0A[4]; 							
	INT8U CurrAmpStsRx1PllFreqLte1A[4]; 	// 0xAC33						


	INT8U CurrCW0OnOff_3G;		 
	INT8U CurrCW1OnOff_3G;		 
	INT8U CurrCW0OnOff_Lte21_S;						// 0x2315	0x00: On, 0x01: Off				
	INT8U CurrCW0OnOff_Lte21_M;						// 0x2316	0x00: On, 0x01: Off				
	INT8U CurrCW0OnOff_Lte4th_S;					// 0x2317	0x00: On, 0x01: Off				
	INT8U CurrCW0OnOff_Lte4th_M;					// 0x2318	0x00: On, 0x01: Off				

	INT8S CurrFwdOutAttn_Lte4th_20M_10M_S;			// 2016-05-24	Value(Signed Char) * 2, 0.5dB Step	
	INT8S CurrFwdOutAttn_Lte4th_20M_10M_M;			// 2016-05-24	Value(Signed Char) * 2, 0.5dB Step	
	INT8S CurrFwdOutAttn_WLte21_S;					// 0x2253	Value(Signed Char) * 2, 0.5dB Step	
	INT8S CurrFwdOutAttn_WLte21_M;					// 0x2257	Value(Signed Char) * 2, 0.5dB Step	

	INT8U CurrCW0OnOff_Lte4th_10M_S;				// 2016-05-24 	
	INT8U CurrCW0OnOff_Lte4th_10M_M;				//  2016-05-24	



	INT8U DelayMeasuredValue_Lte21_M[2];			// AUTO Delay 계산 위해서.
#endif /* NEVER */
	/////////////////////////////////////////////////////////////////////////////////////////////////////////////////////
#endif /* NEVER */
}__attribute__((packed)) ST_IROStsStr;



//2015-03-25
typedef struct __StatsStsStr
{	
	INT8U StatsBasePeriod[2];							// 0x2378		상위: 시 단위, 하위: 분 단위
	INT8U StatsReportPeriod;							// 0x2379		0x00 : 통계 보고 안함,0x01 : 5분,0x02 : 15분,0x03 : 30분,0x04 : 60분
	ST_SYSTIME StatsStartTime;							// 0x237A 		

	ST_StatsInt8S1Bytestr TestTime;					
	
	ST_StatsInt8S1Bytestr CurrentTemp;					// 0x0201

	ST_StatsInt8S1Bytestr PD0Pwr;						// 0x030D	Value(Signed Char) * 2
	ST_StatsInt8S1Bytestr PD1Pwr;						// 0x0313	Value(Signed Char) * 2
	ST_StatsInt8S1Bytestr ExtPD0Pwr;					// 0x0327	Value(Signed Char) * 2
	ST_StatsInt8S1Bytestr ExtPD1Pwr;					// 0x037D	Value(Signed Char) * 2
	
	ST_StatsInt8S2Bytestr FwdCalPwr_3G_S;				// 0x0503	정수부 : Unsigned Char, 소수부 : Unsigned Char, 0.5dB Step
	ST_StatsInt8S1Bytestr FwdOutDtuAttn_3G_S;			// 0x0506	Value(Unsigned Char) * 2, 0.5dB Step

	ST_StatsInt8S2Bytestr FwdCalPwr_2G;					// 0x0514	연산처리 정수부 : Unsigned Char, 소수부 : Unsigned Char, 0.1dB Step
	ST_StatsInt8S1Bytestr FwdOutDtuAttn_2G;				// 0x0517	DTU Value(Signed Char) * 2

	ST_StatsInt8S2Bytestr FwdCalPwr_Lte08_S;			// 0x0556	연산처리 정수부 : Unsigned Char, 소수부 : Unsigned Char, 0.1dB Step	//Siso
	ST_StatsInt8S1Bytestr FwdOutDtuAttn_Lte08_S;		// 0x0559	DTU Value(Signed Char) * 2

	ST_StatsInt8S2Bytestr FwdPwr_Lte18_S;				// 0x056C	정수부 : Unsigned Char, 소수부 : Unsigned Char, 0.1dB Step
	ST_StatsInt8S1Bytestr FwdOutAttn_Lte18_S; 			// 0x0570	Value(Unsigned Char) * 2, 0.5dB Step

	ST_StatsInt8S1Bytestr FwdOutAttn_2G_Lte08_S;		// 0x0575	Value(Unsigned Char) * 2, 0.5dB Step	
	ST_StatsInt8S2Bytestr FwdPwr_2G_Lte08_S;			// 0x0576	정수부 : Unsigned Char, 소수부 : Unsigned Char, 0.1dB Step	

	ST_StatsInt8U2Bytestr FwdAmpVSWRFail_Lte18_S;		// 0x0763
	ST_StatsInt8U2Bytestr FwdAmpVSWRFail_2G_Lte08_S;	// 0x0772

	ST_StatsInt8U2Bytestr DelayMeasuredValue_Lte08;		// 0x0D44	
	
	ST_StatsInt8U2Bytestr SpfTempBr0;					// 0x116D
	ST_StatsInt8U2Bytestr SpfTempExt0;					// 0x1176

	ST_StatsInt8S2Bytestr FwdPwr_Lte08_M;				// 0x1B00, Mimo Type Only
	ST_StatsInt8S1Bytestr FwdOutAttn_Lte08_M;			// 0x1B2A, Mimo Type Only

	ST_StatsInt8S2Bytestr FwdPwr_Lte18_M;				// 0x1B45, Mimo Type Only
	ST_StatsInt8S1Bytestr FwdOutAttn_Lte18_M; 			// 0x1B6F, Mimo Type Only

	ST_StatsDcVoltDtu	  DtuVolt;						// 0x1E64	//2017-03-15 Dtu Volt

	ST_StatsInt8U2Bytestr FwdAmpVSWRFail_Lte08_M;		// 0x1F02, Mimo Type Only
	ST_StatsInt8U2Bytestr FwdAmpVSWRFail_Lte18_M;		// 0x1F12, Mimo Type Only

	ST_StatsInt8U2Bytestr FwdAmpVSWRFail_WLte21_S;		// 0x1F42	//2015-04-22
	ST_StatsInt8U2Bytestr FwdAmpVSWRFail_WLte21_M;		// 0x1F52	//2015-04-22
	ST_StatsInt8U2Bytestr FwdAmpVSWRFail_Lte26_S;		// 0x1F62 	//2015-04-22
	ST_StatsInt8U2Bytestr FwdAmpVSWRFail_Lte26_M;		// 0x1F72 	//2015-04-22

	ST_StatsInt8U2Bytestr DelayMeasuredValue_Lte18;		// 0x201D	
	ST_StatsInt8U2Bytestr DelayMeasuredValue_Lte21;		// 0x2021	
	ST_StatsInt8U2Bytestr DelayMeasuredValue_Lte26;		// 0x2022	

	ST_StatsInt8S2Bytestr FwdPwr_WLte21_S;				// 0x2250	정수부 : Unsigned Char, 소수부 : Unsigned Char, 0.1dB Step	
	ST_StatsInt8S1Bytestr FwdOutAttn_WLte21_S;			// 0x2253	Value(Signed Char) * 2, 0.5dB Step	

	ST_StatsInt8S2Bytestr FwdPwr_WLte21_M;				// 0x2254	정수부 : Unsigned Char, 소수부 : Unsigned Char, 0.1dB Step	
	ST_StatsInt8S1Bytestr FwdOutAttn_WLte21_M;			// 0x2257	Value(Signed Char) * 2, 0.5dB Step	

	ST_StatsInt8S2Bytestr FwdCalPwr_Lte26_20M_S;		// 0x2258	정수부 : Unsigned Char, 소수부 : Unsigned Char, 0.1dB Step	
	ST_StatsInt8S1Bytestr FwdOutDtuAttn_Lte26_20M_S;	// 0x225B	Value(Signed Char) * 2, 0.5dB Step	

	ST_StatsInt8S2Bytestr FwdCalPwr_Lte26_20M_M;		// 0x225C	정수부 : Unsigned Char, 소수부 : Unsigned Char, 0.1dB Step	
	ST_StatsInt8S1Bytestr FwdOutDtuAttn_Lte26_20M_M;	// 0x225F	Value(Signed Char) * 2, 0.5dB Step	

	ST_StatsInt8S2Bytestr FwdCalPwr_Lte21_S;			// 0x2260	정수부 : Unsigned Char, 소수부 : Unsigned Char, 0.1dB Step	
	ST_StatsInt8S2Bytestr FwdCalPwr_Lte21_M;			// 0x2261	정수부 : Unsigned Char, 소수부 : Unsigned Char, 0.1dB Step	
	ST_StatsInt8S2Bytestr FwdCalPwr_3G_M;				// 0x2262	정수부 : Unsigned Char, 소수부 : Unsigned Char, 0.1dB Step	

	ST_StatsInt8S1Bytestr FwdOutDtuAttn_Lte21_S;		// 0x2263	Value(Signed Char) * 2, 0.5dB Step	
	ST_StatsInt8S1Bytestr FwdOutDtuAttn_Lte21_M;		// 0x2264, Mimo Type Only	Value(Signed Char) * 2, 0.5dB Step	
	ST_StatsInt8S1Bytestr FwdOutDtuAttn_3G_M;			// 0x2265, Mimo Type Only Dtu	Value(Signed Char) * 2, 0.5dB Step	

	ST_StatsInt8U2Bytestr SpfVccBr0;					// 0x2C00
	ST_StatsInt8U2Bytestr SpfVccExt0;					// 0x2C09
	ST_StatsInt8U2Bytestr SpfTxBiasBr0;					// 0x2C0B
	ST_StatsInt8U2Bytestr SpfTxBiasExt0;				// 0x2C14

#if 1	//2021-09-24
	ST_StatsInt8S2Bytestr Rssi_Lte08_S;					// 0x2D30	정수부 : Signed Char, 소수부 : Signed Char
	ST_StatsInt8S2Bytestr Rssi_Lte18_S;					// 0x2D31	정수부 : Signed Char, 소수부 : Signed Char
	ST_StatsInt8S2Bytestr Rssi_3G_S;					// 0x2D32	//2021-09-24:11-25	정수부 : Signed Char, 소수부 : Signed Char
	ST_StatsInt8S2Bytestr Rssi_Lte21_S;					// 0x2D33	//2021-09-24:11-25	정수부 : Signed Char, 소수부 : Signed Char
	ST_StatsInt8S2Bytestr Rssi_Lte26_20M_S;				// 0x2D34	정수부 : Signed Char, 소수부 : Signed Char
	ST_StatsInt8S2Bytestr Rssi_Lte26_10M_S;				// 0x2D35	정수부 : Signed Char, 소수부 : Signed Char
	ST_StatsInt8S2Bytestr Rssi_Lte08_M;					// 0x2D36	정수부 : Signed Char, 소수부 : Signed Char
	ST_StatsInt8S2Bytestr Rssi_Lte18_M;					// 0x2D37	정수부 : Signed Char, 소수부 : Signed Char
	ST_StatsInt8S2Bytestr Rssi_Lte21_M;					// 0x2D38	//2021-09-24:11-25	정수부 : Signed Char, 소수부 : Signed Char
	ST_StatsInt8S2Bytestr Rssi_Lte26_20M_M;				// 0x2D39	정수부 : Signed Char, 소수부 : Signed Char
	ST_StatsInt8S2Bytestr Rssi_Lte26_10M_M;				// 0x2D3A	정수부 : Signed Char, 소수부 : Signed Char
	ST_StatsInt8S2Bytestr Rssi_3G_M;					// 0x2D48	//2021-09-24:11-25		정수부 : Signed Char, 소수부 : Signed Char
#endif /* NEVER */

	ST_StatsInt8S2Bytestr FwdCalPwr_Lte26_10M_S;				// 0x2E14	연산 정수부 : Unsigned Char, 소수부 : Unsigned Char, 0.1dB Step	
	ST_StatsInt8S1Bytestr FwdOutDtuAttn_Lte26_10M_S;			// 0x2E17	Dtu Value(Signed Char) * 2, 0.5dB Step	
	ST_StatsInt8S2Bytestr FwdCalPwr_Lte26_10M_M;				// 0x2E18, Mimo Type Only	연산 정수부 : Unsigned Char, 소수부 : Unsigned Char, 0.1dB Step	
	ST_StatsInt8S1Bytestr FwdOutDtuAttn_Lte26_10M_M;			// 0x2E1B, Mimo Type Only	Dtu Value(Signed Char) * 2, 0.5dB Step	

	ST_StatsInt8S2Bytestr FwdPwr_Lte26_20M_10M_S;				// 0x2E1C	정수부 : Unsigned Char, 소수부 : Unsigned Char, 0.1dB Step	
	ST_StatsInt8S1Bytestr FwdOutAttn_Lte26_20M_10M_S;			// 0x2E1F	Value(Signed Char) * 2, 0.5dB Step	

	ST_StatsInt8S2Bytestr FwdPwr_Lte26_20M_10M_M;				// 0x2E20	정수부 : Unsigned Char, 소수부 : Unsigned Char, 0.1dB Step	
	ST_StatsInt8S1Bytestr FwdOutAttn_Lte26_20M_10M_M;			// 0x2E23	Value(Signed Char) * 2, 0.5dB Step	

	ST_StatsInt8S1Bytestr FwdOutDtuAttn_Lte18_S;				// 0x2E24	DTU Value(Signed Char) * 2
	ST_StatsInt8S1Bytestr FwdOutDtuAttn_Lte18_M;				// 0x2E25	DTU Value(Signed Char) * 2

	ST_StatsInt8S1Bytestr FwdOutVariAttn_WLte21_S;				// 0x2E26	AMP Value(Signed Char) * 2
	ST_StatsInt8S1Bytestr FwdOutVariAttn_WLte21_M;				// 0x2E27	AMP Value(Signed Char) * 2
	ST_StatsInt8S1Bytestr FwdOutVariAttn_2G_Lte08_S;			// 0x2E28	AMP Value(Signed Char) * 2
	ST_StatsInt8S1Bytestr FwdOutVariAttn_Lte08_M;				// 0x2E29	AMP Value(Signed Char) * 2
	ST_StatsInt8S1Bytestr FwdOutVariAttn_Lte18_S;				// 0x2E2A	AMP Value(Signed Char) * 2
	ST_StatsInt8S1Bytestr FwdOutVariAttn_Lte18_M;				// 0x2E2B	AMP Value(Signed Char) * 2
	ST_StatsInt8S1Bytestr FwdOutVariAttn_Lte26_20M_10M_S;		// 0x2E2C	AMP Value(Signed Char) * 2
	ST_StatsInt8S1Bytestr FwdOutVariAttn_Lte26_20M_10M_M;		// 0x2E2D	AMP Value(Signed Char) * 2

	ST_StatsInt8S1Bytestr FwdOutDtuAttn_Lte08_M;				// 0x2E30	DTU Value(Signed Char) * 2

	///////////////////////////////////////////////////////////////////////////////////////////////////////////////////////
	//Internal	
	///////////////////////////////////////////////////////////////////////////////////////////////////////////////////////
	ST_StatsTempstr			ModuleTemp;					// 0xA013
	
	ST_StatsInt8S1Bytestr 	PsuTemp;					// 0xA099
	
	ST_StatsInt8U2Bytestr 	BIPError0Cnt;				// 0xA27B		//Main, SFP0, Siso Board, 상위 연동 
	ST_StatsInt8U2Bytestr 	ExtBIPError0Cnt;			// 0xA27D		//Ext0, SFP1, Siso Board, Cascade 연동 
	ST_StatsInt8U2Bytestr 	ExtBIPError1Cnt;			// 0xA27E		//Ext1, SFP2, Siso Board, MIMO DTU 연동 
	ST_StatsInt8U2Bytestr 	ExtBIPError2Cnt;			// 0xA27F		//Ext2, SFP3, Mimo Board, SISO DTU 연동 

	ST_StatsRvs0str			Rvs0InPwr;					// 0xAC00		//정수부 : Signed Char, 소수부 : Signed Char
	ST_StatsRvs0Alcstr		Rvs0AlcAttn;				// 0xAC35		Value(Signed Char) * 2

	ST_StatsRvs1str 		Rvs1InPwr;					// 0xAC08		//2016-05-24		//정수부 : Signed Char, 소수부 : Signed Char						
	ST_StatsRvs1Alcstr 		Rvs1AlcAttn;				// 0xAC36		//2016-05-24		Value(Signed Char) * 2							

	ST_ReturnLossStr		AmpStsRetrunLoss; 			// 0xAC37		정수부 : Signed Char, 소수부 : Signed Char, 

	ST_StatsDelayMeasureRo 	DelayMeasureRo;				// 0xACB0			

	ST_StatsRvsDigInPwr    	Rvs0DigInPwr;				// 0xAC4F		//정수부 : Signed Char, 소수부 : Signed Char,					
	ST_StatsRvsDigInPwr    	Rvs1DigInPwr;				// 0xAC50		//정수부 : Signed Char, 소수부 : Signed Char,					

#if 1	//2018-05-29 2018 PNCR		//2017-11-29
	ST_StatsHardClipstr    	HardClippingCnt;			// 0xAD26		Unsigned short Int				
	ST_StatsInt8U2Bytestr   LofCnt;						// 0xAD28		Unsigned short Int			
	ST_StatsInt8U2Bytestr   LofCnt_M;					// 0xAD28		Unsigned short Int			
#endif /* NEVER */
#if 1 	//2018-11-05
	ST_MhsFwdDigIndex1SByte		Fwd0DigInPwr;			// 0xAB96		Signed Char*2
	ST_MhsFwdDigIndex1SByte		Fwd1DigInPwr;			// 0xAB97		Signed Char*2
#endif

	ST_StatsAmpOffContinueCnt    mMsm;				// 0x0851		//2021-09-24					
	ST_StatsAmpOffContinueCnt    mAsm;				// 0x0852		//2021-09-24						
	ST_StatsAmpOffContinueCnt    mCsm;				// 0x0853		//2021-09-24					
#ifdef NEVER
//	ST_StatsDelaystr 		DelayMeasureVal;			// 0xA1F6	범위 : 0 ~ 24000 = 0 ~ 240usec/0.01usec,순수 구간 측정 Delay (왕복 구간)
//	ST_StatsAmpFeedBackAtt   	   AmpFeedBackAtt;				// 0xA2E2	Value(unSigned Char) * 2
//	ST_StatsAmpFeedBackAttOffset   AmpFeedBackAttOffset;		// 0xA2E3	Value(unSigned Char) * 2
	//2015-09-21
	ST_StatsRvs0Alcstr 		Rvs0Attn;					// 0xAC05		Value(Signed Char) * 2					
	ST_StatsRvs0Alcstr 		Rvs0OffsetAttn;				// 0xAC06		Value(Signed Char) * 2						

	ST_StatsFwdOffsetAttn  	FwdOffsetAttn;				// 0xAC12		Digital Board 제어 Value(Signed Char) * 2					
	//
	
	ST_StatsRvs0str			AmpVswr;					// 0xAD1A		Value(Signed Char) * 2

	//2015-09-21
	ST_StatsRvs0Alcstr 	 	AmpFwdOffsetAttn;			// 0xAC9B		Value(Signed Char) * 2					
	ST_StatsFwdOffsetAttn  	DigRvsAttn;					// 0xAD15			

	ST_StatsInt8U1Bytestr 	Opt0Alarm;					// 0xA501
	ST_StatsInt8U1Bytestr 	ExtOpt0Alarm;				// 0xA50D
	ST_StatsInt8U1Bytestr 	ExtOpt1Alarm;				// 0xA50F
	
	ST_StatsInt8U4Bytestr   Bip0SumCnt;					// 0xA52A	
	ST_StatsInt8U4Bytestr   ExtBip0SumCnt;				// 0xA533	
	ST_StatsInt8U4Bytestr   ExtBip1SumCnt;				// 0xA534	
	
	//
#endif /* NEVER */



} __attribute__((packed)) ST_StatsStsStr; 
//2015-03-25

typedef struct __SimStatsStsStr
{	
	ST_StatsInt8S2Bytestr FwdPwr_Lte18_S;				// 0x056C	정수부 : Unsigned Char, 소수부 : Unsigned Char, 0.1dB Step
	ST_StatsInt8S2Bytestr FwdPwr_2G_Lte08_S;			// 0x0576	정수부 : Unsigned Char, 소수부 : Unsigned Char, 0.1dB Step	

	ST_StatsInt8U2Bytestr FwdAmpVSWRFail_Lte18_S;		// 0x0763
	ST_StatsInt8U2Bytestr FwdAmpVSWRFail_2G_Lte08_S;	// 0x0772

	ST_StatsInt8S2Bytestr FwdPwr_Lte08_M;				// 0x1B00, Mimo Type Only
	ST_StatsInt8S2Bytestr FwdPwr_Lte18_M;				// 0x1B45, Mimo Type Only

	ST_StatsInt8U2Bytestr FwdAmpVSWRFail_Lte08_M;		// 0x1F02, Mimo Type Only
	ST_StatsInt8U2Bytestr FwdAmpVSWRFail_Lte18_M;		// 0x1F12, Mimo Type Only

	ST_StatsInt8U2Bytestr FwdAmpVSWRFail_WLte21_S;		// 0x1F42	//2015-04-22
	ST_StatsInt8U2Bytestr FwdAmpVSWRFail_WLte21_M;		// 0x1F52	//2015-04-22
	ST_StatsInt8U2Bytestr FwdAmpVSWRFail_Lte26_S;		// 0x1F62 	//2015-04-22
	ST_StatsInt8U2Bytestr FwdAmpVSWRFail_Lte26_M;		// 0x1F72 	//2015-04-22

	ST_StatsInt8S2Bytestr FwdPwr_WLte21_S;				// 0x2250	정수부 : Unsigned Char, 소수부 : Unsigned Char, 0.1dB Step	
	ST_StatsInt8S2Bytestr FwdPwr_WLte21_M;				// 0x2254	정수부 : Unsigned Char, 소수부 : Unsigned Char, 0.1dB Step	

	ST_StatsInt8S2Bytestr FwdPwr_Lte26_20M_10M_S;				// 0x2E1C	정수부 : Unsigned Char, 소수부 : Unsigned Char, 0.1dB Step	
	ST_StatsInt8S2Bytestr FwdPwr_Lte26_20M_10M_M;				// 0x2E20	정수부 : Unsigned Char, 소수부 : Unsigned Char, 0.1dB Step	

	///////////////////////////////////////////////////////////////////////////////////////////////////////////////////////
	//Internal	
	///////////////////////////////////////////////////////////////////////////////////////////////////////////////////////

	ST_StatsInt8U2Bytestr AcInVolt;								// 0xA071		Value(signed 16bit) (V)	1Step
	ST_StatsInt8U2Bytestr DcOutVolt_50_2V;						// 0xA072		Value(signed 16bit) (V)	0.1Step
	ST_StatsInt8U2Bytestr DcOutVolt_5_8V;						// 0xA072		Value(signed 16bit) (V)	0.1Step
	ST_StatsInt8U2Bytestr DcOutVolt_24V;						// 0xA072		Value(signed 16bit) (V)	0.1Step
	ST_StatsInt8U2Bytestr LoadCurrent;							// 0xA074		Value(signed 16bit) (V) 1Step
	ST_StatsInt8U2Bytestr RealPwr;								// 0xA093 1 Wh Step

	//float StatCalAvgVal[100];
	INT32U StatsAvgCnt;
} __attribute__((packed)) ST_SimStatsStsStr; 




#endif // _MAIN_STRUCT_H_


