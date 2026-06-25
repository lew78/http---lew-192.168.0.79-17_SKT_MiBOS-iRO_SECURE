#ifndef _ODU_STRUCT_H_
#define _ODU_STRUCT_H_


#define OduFlagCnt		14
typedef struct __ODU_CTRL
{
	union {
		INT8U Data[OduFlagCnt];
		struct {
			//0//////////////////////////////////////////////////////////////
			INT8U OptReset						:1;
			INT8U SectorModeUse 				:1;
			INT8U AddOnSectorModeUse			:1;
			INT8U DigitalSleepModeOnOff			:1; 
			
			INT8U DelayOffsetSet_Lte21			:1; 
			INT8U DelayOffsetSet_Lte26			:1; 
			INT8U Lte21FwdPathSel				:1; 
			INT8U Lte26FwdPathSel				:1; 
			//1//////////////////////////////////////////////////////////////
			INT8U DPDOnOff_Lte21_S				:1; 
			INT8U DPDOnOff_Lte21_M				:1; 
			INT8U DPDOnOff_Lte26_S				:1; 
			INT8U DPDOnOff_Lte26_M				:1; 
			
			INT8U FwdFPGADelaySet_Lte21_S 		:1; 
			INT8U FwdFPGADelaySet_Lte21_M 		:1; 
			INT8U FwdFPGADelaySet_Lte26_20M_S	:1; 
			INT8U FwdFPGADelaySet_Lte26_20M_M	:1; 
			//2//////////////////////////////////////////////////////////////
			INT8U RvsFPGADelaySet_Lte21_S 		:1; 
			INT8U RvsFPGADelaySet_Lte21_M 		:1; 
			INT8U RvsFPGADelaySet_Lte26_20M_S	:1; 
			INT8U RvsFPGADelaySet_Lte26_20M_M	:1; 

			INT8U DigFwdDelayOffset				:1;
			INT8U DigRvs0DelayOffset			:1;
			INT8U DigRvs1DelayOffset			:1;
			INT8U TestPatternOnOff				:1;//AmpStsTx0TplAttn				:1;
			//3//////////////////////////////////////////////////////////////
			INT8U CFROnOff_WLte21_S				:1;
			INT8U CFROnOff_WLte21_M				:1; 
			INT8U CFROnOff_Lte26_S				:1; 
			INT8U CFROnOff_Lte26_M				:1; 

			INT8U CFRThreshold_WLte21_S			:1; 
			INT8U CFRThreshold_WLte21_M			:1; 
			INT8U CFRThreshold_Lte26_S			:1; 
			INT8U CFRThreshold_Lte26_M			:1; 
			//4//////////////////////////////////////////////////////////////
			INT8U DPDReset_Lte21_S				:1; 
			INT8U DPDReset_Lte21_M				:1; 
			INT8U DPDReset_Lte26_S				:1; 
			INT8U DPDReset_Lte26_M				:1; 
			
			INT8U L2Reset						:1; 
			INT8U FwdOffsetAttn					:1; 
			INT8U FAAlocation_3G				:1;	
			INT8U DigRvs0Attn					:1; 
			//5//////////////////////////////////////////////////////////////
			INT8U FwdOutDtuAttn_Lte26_20M_S		:1; 
			INT8U FwdOutDtuAttn_Lte26_20M_M		:1; 
			INT8U FwdOutDtuAttn_Lte21_S			:1; 
			INT8U FwdOutDtuAttn_Lte21_M			:1; 
			
			INT8U FwdOutDtuAttn_Lte18_S			:1; 
			INT8U FwdOutDtuAttn_Lte18_M			:1; 
			INT8U OpticSw						:1; 
			INT8U TS2ReturnOnOff				:1; 
			//6//////////////////////////////////////////////////////////////
			INT8U BandSelect_Lte21				:1; 
			INT8U BandSelect_Lte26				:1; 
			INT8U FwdOutDtuAttn_3G_M			:1; 
			INT8U FwdOutDtuAttn_3G_S			:1; 

			INT8U TempCompOnOff					:1; 
			INT8U DpdCoreReset					:1; 
			INT8U WcdmaRvsPathSel				:1; 
			INT8U FwApply                       :1;
			//7//////////////////////////////////////////////////////////////
			INT8U LDMod							:1; 
			INT8U LDPnaOffset					:1; 
			INT8U LDPnbOffset					:1; 
			INT8U LDEcIo						:1; 

			INT8U MainPathOnOff_2G				:1; 
			INT8U Lte08FwdPathSel				:1; 
			INT8U Lte18FwdPathSel				:1; 
			INT8U Inventory						:1; 
			//8//////////////////////////////////////////////////////////////
			INT8U FA_2G							:1; 
			INT8U FA_3G							:1; 
			INT8U BandSelect_Lte08				:1; 
			INT8U BandSelect_Lte18				:1; 

			INT8U FwdOutDtuAttn_Lte26_10M_S		:1; 
			INT8U FwdOutDtuAttn_Lte26_10M_M		:1; 
			INT8U FwdOutDtuAttn_2G				:1; 
			INT8U FwdOutDtuAttn_Lte08_S			:1; 
			//9//////////////////////////////////////////////////////////////
			INT8U CFRThreshold_Lte08_S				:1; 
			INT8U CFRThreshold_Lte08_M				:1; 
			INT8U CFRThreshold_Lte18_S				:1; 
			INT8U CFRThreshold_Lte18_M				:1; 

			INT8U FwdFPGADelaySet_Lte26_10M_S		:1; 
			INT8U FwdFPGADelaySet_Lte26_10M_M		:1; 
			INT8U RvsFPGADelaySet_Lte26_10M_S		:1; 
			INT8U RvsFPGADelaySet_Lte26_10M_M		:1; 
			//10//////////////////////////////////////////////////////////////
			INT8U DPDOnOff_Lte18_S				:1; 
			INT8U DPDReset_Lte18_S				:1; 
			INT8U DPDOnOff_Lte18_M				:1; 
			INT8U DPDReset_Lte18_M				:1; 

			INT8U RemoteType					:1; 
			INT8U Lte08FwdPathSel_Dtu			:1; 
			INT8U Lte18FwdPathSel_Dtu			:1; 
			INT8U FwdOutDtuAttn_Lte08_M			:1; 
			//11//////////////////////////////////////////////////////////////
			INT8U FwdFPGADelaySet_Lte08_S		:1; 
			INT8U FwdFPGADelaySet_Lte08_M		:1; 
			INT8U FwdFPGADelaySet_Lte18_S		:1; 
			INT8U FwdFPGADelaySet_Lte18_M		:1; 

			INT8U RvsFPGADelaySet_Lte08_S		:1; 
			INT8U RvsFPGADelaySet_Lte08_M		:1; 
			INT8U RvsFPGADelaySet_Lte18_S		:1; 
			INT8U RvsFPGADelaySet_Lte18_M		:1; 
			//12//////////////////////////////////////////////////////////////
			INT8U DPDOnOff_Lte08_S				:1; 
			INT8U DPDOnOff_Lte08_M				:1; 
			INT8U DPDReset_Lte08_S				:1; 
			INT8U DPDReset_Lte08_M				:1; 

			INT8U CFROnOff_Lte08_S				:1; 
			INT8U CFROnOff_Lte08_M				:1; 
			INT8U CFROnOff_Lte18_S				:1; 
			INT8U CFROnOff_Lte18_M				:1; 
			//13//////////////////////////////////////////////////////////////
			INT8U TestPatternMode				:1; 
			INT8U HardClippingCntInit			:1;		//2018-05-29 2018 PNCR		//2017-11-29
			INT8U LofCntInit					:1;		//2018-05-29 2018 PNCR	//2017-11-29
			INT8U HardClippingLvl				:1;		//2018-05-29 2018 PNCR	//2017-11-29
		};
	} Flag;

	INT8U LDMod;					// 0x024C	0x00 : PNA+PNB Off, 0x01 : PNA ON,0x02 : PNB ON, 0x03 : PNA+PNB ON
	INT8S LDPnaOffset;				// 0x024F	Signed Char 7번째 Bit를 부호 비트(0:양수, 1:음수)로 사용하고 나머지 6Bit로 값을 표현한다. (-32 ~ +31)
	INT8S LDPnbOffset;				// 0x0250	Signed Char 7번째 Bit를 부호 비트(0:양수, 1:음수)로 사용하고 나머지 6Bit로 값을 표현한다. (-32 ~ +31) 
	INT8U LDEcIo;					// 0x0252	Signed Char 7번째 Bit를 부호 비트(0:양수, 1:음수)로 사용하고 나머지 6Bit로 값을 표현한다. CDMA 신호 대비 Location Detecter 신호의 출력 Power 비 Range : -15 ~ -30dB, Step : 1dB
	INT8U MainPathOnOff_2G;			// 0x025E	0x00 : On, 0x01 : Off		Off 시 5분 후 복귀

	ST_SectorModeUse SectorModeUse;				// 0x026F	3:Sector1, 4:Sector2

	ST_AddOnSectorModeUse AddOnSectorModeUse;	// 0x1E14	0:Sector1, 1:Sector2

	INT8U DigitalSleepModeOnOff;	// 0x0820	??????  0x00: On, 0x01: Off,사용/미사용, 

	INT8U Lte08FwdPathSel;						// 0x082C	0x00: Normal, 0x01: Switch
	INT8U Lte18FwdPathSel;						// 0x082D	0x00: Normal, 0x01: Switch

#ifdef NEVER
	INT8U Lte08FwdPathSel_Dtu;					// 0xAC8E		0x00: SISO, 0x01: MIMO
	INT8U Lte18FwdPathSel_Dtu;					// 0xAC8F		0x00: SISO, 0x01: MIMO
#endif /* NEVER */


	INT8U Lte21FwdPathSel;						//0x0834			0x00: Normal, 0x01: Switch
	INT8U Lte26FwdPathSel;						//0x0835			0x00: Normal, 0x01: Switch

//2016-08-04	INT8U WcdmaRvsPathSel;						//0x083C			0x00: Normal, 0x01: Switch
	

	INT8U FA_2G[6];								// 0x095D	Bit 	
	INT8U FA_3G[4];								// 0x096E	Bit 

	INT8U BandSelect_Lte08;						// 0x1042

	INT8U BandSelect_Lte18;						// 0x1D29
	INT8U BandSelect_Lte21;						// 0x1D6F
	INT8U BandSelect_Lte26;						// 0x1D70

	INT8S FwdOutDtuAttn_2G;						// 0x0517	DTU Value(Signed Char) * 2
	INT8S FwdOutDtuAttn_Lte08_S;				// 0x0559	DTU Value(Signed Char) * 2



	INT8S DelayOffsetSet_Lte21; 				// 0x2023	범위:-10~10=-1us~1us/0.1usec
	INT8S DelayOffsetSet_Lte26; 				// 0x2024	범위:-10~10=-1us~1us/0.1usec

	INT8U RemoteType[RMT_TYPE_MAX];							// 0xAC54		//RCU, DTU SISO, DTU MIMO,	0x00 : MiBOS-L60,0x01 : MiBOS


	
	INT8S FwdOutDtuAttn_Lte26_20M_S;			// 0x225B DTU	Value(Signed Char) * 2, 0.5dB Step	
	INT8S FwdOutDtuAttn_Lte26_20M_M;			// 0x225F, Mimo Type Only DTU	Value(Signed Char) * 2, 0.5dB Step	

	INT8S FwdOutDtuAttn_Lte21_S;				// 0x2263	Value(Signed Char) * 2, 0.5dB Step	
	INT8S FwdOutDtuAttn_Lte21_M;				// 0x2264, Mimo Type Only	Value(Signed Char) * 2, 0.5dB Step	
	INT8S FwdOutDtuAttn_3G_M;					// 0x2265, Mimo Type Only Dtu	Value(Signed Char) * 2, 0.5dB Step	

	INT8S FwdOutDtuAttn_3G_S;						// 0x0506	Value(Signed Char) * 2


	INT8S FwdOutDtuAttn_Lte26_10M_S;			// 0x2E17	Dtu Value(Signed Char) * 2, 0.5dB Step	
	INT8S FwdOutDtuAttn_Lte26_10M_M;			// 0x2E1B, Mimo Type Only	Dtu Value(Signed Char) * 2, 0.5dB Step	

	INT8S FwdOutDtuAttn_Lte18_S;				// 0x2E24	DTU Value(Signed Char) * 2
	INT8S FwdOutDtuAttn_Lte18_M;				// 0x2E25	DTU Value(Signed Char) * 2

	INT8U DPDOnOff_Lte18_S;						// 0xA2CC	ON:0x00, OFF:0x01
	INT8U DPDReset_Lte18_S;						// 0xA2CD	ON:0x00, OFF:0x01
	INT8U DPDOnOff_Lte18_M;						// 0xA2D1	ON:0x00, OFF:0x01
	INT8U DPDReset_Lte18_M;						// 0xA2D2	ON:0x00, OFF:0x01
		

	INT8U DPDOnOff_Lte21_S;						// 0xA2E4	ON:0x00, OFF:0x01
	INT8U DPDOnOff_Lte21_M;						// 0xA2E5	ON:0x00, OFF:0x01
	INT8U DPDOnOff_Lte26_S;						// 0xA2E6	ON:0x00, OFF:0x01
	INT8U DPDOnOff_Lte26_M;						// 0xA2E7	ON:0x00, OFF:0x01

	INT8U DPDReset_Lte21_S;						// 0xA2F0	ON:0x00, OFF:0x01
	INT8U DPDReset_Lte21_M;						// 0xA2F1	ON:0x00, OFF:0x01
	INT8U DPDReset_Lte26_S;						// 0xA2F2	ON:0x00, OFF:0x01
	INT8U DPDReset_Lte26_M;						// 0xA2F3	ON:0x00, OFF:0x01


	INT8U FwdFPGADelaySet_Lte08_S[2];			// 0xAC15		MiBOS Value * 100 (0.01usec 단위)
	INT8U FwdFPGADelaySet_Lte08_M[2];			// 0xAC16		MiBOS Value * 100 (0.01usec 단위)
	INT8U FwdFPGADelaySet_Lte18_S[2];			// 0xAC19		MiBOS Value * 100 (0.01usec 단위)
	INT8U FwdFPGADelaySet_Lte18_M[2];			// 0xAC1A		MiBOS Value * 100 (0.01usec 단위)
	INT8U RvsFPGADelaySet_Lte08_S[2];			// 0xAC1B		MiBOS Value * 100 (0.01usec 단위)
	INT8U RvsFPGADelaySet_Lte08_M[2];			// 0xAC1C		MiBOS Value * 100 (0.01usec 단위)
	INT8U RvsFPGADelaySet_Lte18_S[2];			// 0xAC1F		MiBOS Value * 100 (0.01usec 단위)
	INT8U RvsFPGADelaySet_Lte18_M[2];			// 0xAC20		MiBOS Value * 100 (0.01usec 단위)

	INT8U FwdFPGADelaySet_Lte21_S[2];	// 0xA2F8	MiBOS Value * 100 (0.01usec 단위)
	INT8U FwdFPGADelaySet_Lte21_M[2];	// 0xA2F9	MiBOS Value * 100 (0.01usec 단위)
	INT8U FwdFPGADelaySet_Lte26_20M_S[2];	// 0xA2FA	MiBOS Value * 100 (0.01usec 단위)
	INT8U FwdFPGADelaySet_Lte26_20M_M[2];	// 0xA2FB	MiBOS Value * 100 (0.01usec 단위)

	INT8U RvsFPGADelaySet_Lte21_S[2];	// 0xA2FC	MiBOS Value * 100 (0.01usec 단위)
	INT8U RvsFPGADelaySet_Lte21_M[2];	// 0xA2FD	MiBOS Value * 100 (0.01usec 단위)
	INT8U RvsFPGADelaySet_Lte26_20M_S[2];	// 0xA2FE	MiBOS Value * 100 (0.01usec 단위)
	INT8U RvsFPGADelaySet_Lte26_20M_M[2];	// 0xA2FF	MiBOS Value * 100 (0.01usec 단위)

	INT8U OptReset[DTU_MAX]; 					// 0xA500

	ST_HiddenAmpFbIndex1Byte AmpStsTx0TplAttn;	// 0xAC34	

	ST_HiddenAmpFbIndex2Byte 	DigFwdDelayOffset; 			// 0xAC46	
	ST_HiddenAmpIndex2Byte 		DigRvs0DelayOffset;			// 0xAC49	
	ST_HiddenRvsDelay10M2Byte 	DigRvs1DelayOffset;			// 0xAC4A			?????????????????????????????????					

	INT8U CFROnOff_WLte21_S;			// 0xAC90			0x00: On, 0x01: Off
	INT8U CFROnOff_WLte21_M;			// 0xAC91			0x00: On, 0x01: Off
	INT8U CFROnOff_Lte26_S;			// 0xAC92			0x00: On, 0x01: Off
	INT8U CFROnOff_Lte26_M;			// 0xAC93			0x00: On, 0x01: Off

	INT8U CFRThreshold_WLte21_S;		// 0xAC94			Value(Unsigned Char) * 2
	INT8U CFRThreshold_WLte21_M;		// 0xAC95			Value(Unsigned Char) * 2
	INT8U CFRThreshold_Lte26_S;		// 0xAC96			Value(Unsigned Char) * 2
	INT8U CFRThreshold_Lte26_M;		// 0xAC97			Value(Unsigned Char) * 2

	INT8U TestPatternOnOff[8];						// 0xACC9		

	ST_HiddenAmpFbIndex1Byte    FwdOffsetAttn;		// 0xAC12		Digital Board 제어 Value(Signed Char) * 2					

//	ST_HiddenAmpIndex2Byte DigFeedBackPwr; 				// 0xAD14		// Digital	
	ST_HiddenAmpIndex1Byte   	DigRvs0Attn;		// 0xAD15					

	INT8U ReturnOnOffFlag;						// 0xA2AF

	INT8U TS2ReturnOnOff[3];					// 0xA29A

	INT8U FAAlocation_3G;						// 0xAD16		0x00 : 4FA, 0x01 : 10M_L Left MIMO,0x02 : 10M_L Right MIMO,0x03 : 10M_R Left MIMO ,0x04 : 10M_R Right MIMO 

	INT8U TempCompOnOff[PAU_TOTAL_INX_MAX];			// 0xA000		AMP //0x00 : ON, 0x01 : OFF

	INT8U DpdCoreReset;							// 0xAC9A

	INT8U FwApply[2];

	INT8U DPDOnOff_Lte08_S;									// 0xACB6	ON:0x00, OFF:0x01
	INT8U DPDOnOff_Lte08_M;									// 0xACB7	ON:0x00, OFF:0x01
	INT8U DPDReset_Lte08_S;									// 0xACBC	ON:0x00, OFF:0x01
	INT8U DPDReset_Lte08_M;									// 0xACBD	ON:0x00, OFF:0x01
	INT8U CFROnOff_Lte08_S;									// 0xACC1			0x00: On, 0x01: Off
	INT8U CFROnOff_Lte08_M;									// 0xACC2			0x00: On, 0x01: Off
	INT8U CFROnOff_Lte18_S;									// 0xACC3			0x00: On, 0x01: Off
	INT8U CFROnOff_Lte18_M;									// 0xACC4			0x00: On, 0x01: Off
	INT8U CFRThreshold_Lte08_S;								// 0xACC5			Value(Unsigned Char) * 10
	INT8U CFRThreshold_Lte08_M;								// 0xACC6			Value(Unsigned Char) * 10
	INT8U CFRThreshold_Lte18_S;								// 0xACC7			Value(Unsigned Char) * 10
	INT8U CFRThreshold_Lte18_M;								// 0xACC8			Value(Unsigned Char) * 10

	INT8U TestPatternMode[DTU_MAX];							// 0xACD2


	INT8U FwdFPGADelaySet_Lte26_10M_S[2];			// 0xAD1D		MiBOS Value * 100 (0.01usec 단위)
	INT8U FwdFPGADelaySet_Lte26_10M_M[2];			// 0xAD1E		MiBOS Value * 100 (0.01usec 단위)
	INT8U RvsFPGADelaySet_Lte26_10M_S[2];			// 0xAD1F		MiBOS Value * 100 (0.01usec 단위)
	INT8U RvsFPGADelaySet_Lte26_10M_M[2];			// 0xAD20		MiBOS Value * 100 (0.01usec 단위)

	INT8U OpticSw;									// 0xA25A

	INT8S FwdOutDtuAttn_Lte08_M;				// 0x2E30	DTU Value(Signed Char) * 2
#if 1	//2018-05-29 2018 PNCR	//2017-11-29
	INT8U HardClippingCntInit;				// 0x2B5F		0x01 : Count Reset
	INT8U LofCntInit;						// 0x2B60		0x01 : Count Reset
	INT8U HardClippingLvl[PAU_MAX];			// 0xAD27		
#endif /* NEVER */

	ST_ModuleInformCtrl Inventory;
	/////////////////////////////////////////////////////////////	
	
}__attribute__((packed)) ST_ODU_CTRL; 	

typedef struct __ODU_ALM {	
	ST_IRO_AlmDataStr Flag;			//0xAA00
	ST_IRO_AlmDataStr IRoAlm; 		//0xAA00
} ST_ODU_ALM;


#endif // _ODU_STRUCT_H_
