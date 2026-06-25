#ifndef _PSU_STRUCT_H_
#define _PSU_STRUCT_H_

typedef struct __PSU_STATUS
{
	union {
		INT8U Data[5];
		struct {
			// 0
			INT8U PauSw8OnOff			:1;
			INT8U PauSw7OnOff			:1;
			INT8U PauSw6OnOff			:1;
			INT8U PauSw5OnOff			:1;

			INT8U PauSw4OnOff			:1;
			INT8U PauSw3OnOff			:1;
			INT8U PauSw2OnOff			:1;
			INT8U PauSw1OnOff			:1;		// 0: On, 1: Off
			// 1
			INT8U 						:1;
			INT8U 						:1;
			INT8U FanAlm6				:1;
			INT8U FanAlm5				:1;
			
			INT8U FanAlm4				:1;
			INT8U FanAlm3				:1;
			INT8U FanAlm2				:1;
			INT8U FanAlm1				:1;
			// 2
			INT8U Dc_OverCurrent_5_8V	:1;
			INT8U Dc_OverVolt_5_8V		:1;
			INT8U Dc_UnderVolt_5_8V		:1;
			INT8U Dc_OverCurrent_50_2V	:1;
			
			INT8U Dc_OverVolt_50_2V		:1;
			INT8U Dc_UnderVolt_50_2V	:1;
			INT8U Ac_OverVolt			:1;
			INT8U Ac_UnderVolt			:1;
			// 3
			INT8U 						:1;
			INT8U 						:1;
			INT8U 						:1;
			INT8U PsuHighTempSd			:1;

			INT8U PsuHighTemp			:1;
			INT8U Dc_OverCurrent_24V	:1;
			INT8U Dc_OverVolt_24V		:1;
			INT8U Dc_UnderVolt_24V		:1;
			// 4
			INT8U 						:1;
			INT8U 						:1;
			INT8U 						:1;
			INT8U 						:1;

			INT8U GreenModeSts			:1;		// 0: On, 1: Off
			INT8U BattAlarm				:1;
			INT8U BattLow				:1;
			INT8U Ripple_5_6V			:1;

		} ;	
	} Psu_Alarm;	

	INT8U InVolt[2];					//0.1 Step
	INT8U OutVolt_50_2V[2];				//0.1 Step
	INT8U OutVolt_5_8V[2];				//0.1 Step
	INT8U OutVolt_24V[2];				//0.1 Step
	INT8U BattVolt[2];					//0.1 Step

	INT8U Reserved1[8];

	INT8U InCurrent[2];					//0.1 Step
	INT8U OutCurrent_50_2V[2];			//0.1 Step
	INT8U OutCurrent_5_8V[2];			//0.1 Step
	INT8U OutCurrent_24V[2];			//0.1 Step
	INT8U BattCurrent[2];				//0.1 Step

	INT8U Reserved2[8];

	INT8U PsuTemp[2];					//0.1 Step
	INT8U FanRpm[2];					//0.1 Step

	INT8U PsuTime[12];					//Asccii, 20160101082015

	INT8U TotalSumPwr[4];				// 1 KWh Step
	INT8U RealPwr[2];					// 1 KWh Step
	INT8U OneHourAvgPwr[2];				// 1 KWh Step
	INT8U OneDayAvgPwr[2];				// 1 KWh Step
	INT8U OneWeekAvgPwr[2];				// 1 KWh Step
	INT8U MonthAvgPwr[2][12];			// 1 KWh Step, 12 == 1~12 month

	INT8U PsuFwDlState[2];		

	
}__attribute__((packed)) ST_PSU_STATUS; 


typedef struct __PSU_ASC_STATUS
{
	union {
		INT8U Data[5];
		struct {
			// 0
			INT8U PauSw8OnOff			:1;
			INT8U PauSw7OnOff			:1;
			INT8U PauSw6OnOff			:1;
			INT8U PauSw5OnOff			:1;

			INT8U PauSw4OnOff			:1;
			INT8U PauSw3OnOff			:1;
			INT8U PauSw2OnOff			:1;
			INT8U PauSw1OnOff			:1;		// 0: On, 1: Off
			// 1
			INT8U 						:1;
			INT8U 						:1;
			INT8U FanAlm6				:1;		// PSU Int2
			INT8U FanAlm5				:1;		// PSU Int1
			
			INT8U FanAlm4				:1;		// MIMO Ext2
			INT8U FanAlm3				:1;		// MIMO Ext1
			INT8U FanAlm2				:1;		// SISO Ext2
			INT8U FanAlm1				:1;		// SISO Ext1
			// 2
			INT8U Dc_OverCurrent_5_8V	:1;
			INT8U Dc_OverVolt_5_8V		:1;
			INT8U Dc_UnderVolt_5_8V		:1;
			INT8U Dc_OverCurrent_50_2V	:1;
			
			INT8U Dc_OverVolt_50_2V		:1;
			INT8U Dc_UnderVolt_50_2V	:1;
			INT8U Ac_OverVolt			:1;
			INT8U Ac_UnderVolt			:1;
			// 3
			INT8U 						:1;
			INT8U 						:1;
			INT8U 						:1;
			INT8U PsuHighTempSd			:1;

			INT8U PsuHighTemp			:1;
			INT8U Dc_OverCurrent_24V	:1;
			INT8U Dc_OverVolt_24V		:1;
			INT8U Dc_UnderVolt_24V		:1;
			// 4
			INT8U 						:1;
			INT8U 						:1;
			INT8U 						:1;
			INT8U 						:1;

			INT8U GreenModeSts			:1;		// 0: On, 1: Off
			INT8U BattChargOnOff		:1;		// 0: On, 1: Off
			INT8U BattLow				:1;		// 0: On, 1: Off
			INT8U Ripple_5_6V			:1;

		} ;	
	} Psu_Alarm;	

	
	INT8U InVolt[4];					//0.1 Step, Ascii
	INT8U OutVolt_50_2V[4];				//0.1 Step, Ascii
	INT8U OutVolt_5_8V[4];				//0.1 Step, Ascii
	INT8U OutVolt_24V[4];				//0.1 Step, Ascii
	INT8U BattVolt[4];					//0.1 Step, Ascii

	INT8U PsuFanOnAction[2];			// 1Step, Ascii
	INT8U PsuFanOffAction[2];			// 1Step, Ascii
	INT8U PsuFanOnOff;					// Ascii
	INT8U PsuFanAuto;					// Ascii

	INT8U Reserved1[2];					//HEX

	INT8U rs1[4];						//InCurrent[4];					//0.1 Step, Ascii
	INT8U OutCurrent_50_2V[4];			//0.1 Step, Ascii
	INT8U rs2[4];						//OutCurrent_5_8V[4];			//0.1 Step, Ascii
	INT8U rs3[4];						//OutCurrent_24V[4];			//0.1 Step, Ascii
	INT8U rs4[4];						//BattCurrent[4];				//0.1 Step, Ascii

	INT8U Reserved2[8];					//HEX

	INT8U PsuTemp[4];					//0.1 Step, Ascii
	INT8U FanRpm[4];					//0.1 Step, Ascii

	INT8U PsuTime[12];					//Asccii, 20160101082015

	INT8U TotalSumPwr[8];				// 1 KWh Step, Ascii
	INT8U RealPwr[4];					// 1 KWh Step, Ascii
	INT8U OneHourAvgPwr[4];				// 1 KWh Step, Ascii
	INT8U OneDayAvgPwr[4];				// 1 KWh Step, Ascii
	INT8U OneWeekAvgPwr[4];				// 1 KWh Step, Ascii
	INT8U MonthAvgPwr[12][4];			// 1 KWh Step, 12 == 1~12 month, Ascii

	INT8U PsuFwDlState[2];				//HEX
	
}__attribute__((packed)) ST_PSU_ASC_STATUS; 

typedef struct __PSU_CTRL		//GUI(A_ID) -> PSU Control
{
	union {
		INT8U Data[1];
		struct {
			//0//////////////////////////////////////////////////////////////
			INT8U InventoryData 				:1;
			INT8U GreedMode		 				:1;
			INT8U PsuReset						:1;
			INT8U FanRpm 						:1;
			
			INT8U PwrInit 						:1;
			INT8U BattChargeOnOff				:1;
			INT8U FwApply						:1;
			INT8U 								:1;

			INT8U PsuFanOnAction				:1;
			INT8U PsuFanOffAction				:1;
			INT8U PsuFanOnOff					:1;
			INT8U PsuFanAuto					:1;
			INT8U PsuFanCtrl					:1;
		};
	} Flag;
	
	ST_ModuleInformCtrl InventoryData;

	INT8U GreedMode;							//Ascii '0' On	
	INT8U FanRpm[4];							//Ascii 
	INT8U BattChargeOnOff;						//Ascii '0' On	

	INT8U PsuFanOnAction[2];					// 1Step, Ascii
	INT8U PsuFanOffAction[2];					// 1Step, Ascii
	INT8U PsuFanOnOff;							// Ascii '0' On	
	INT8U PsuFanAuto;							// Ascii '0' On	

	INT8U FwApply[2]; 
}__attribute__((packed)) ST_PSU_CTRL; 	


#endif // _PSU_STRUCT_H_


/*

16 16 16 16 80 00 50 00 A8 93 FF 00 00 00 10 30 38 39 32 30 31 46 35 30 30 33 41 30 30 46 31 30
30 30 30 30 30 36 30 30 30 36 30 00 00 FF FF FF FF FF FF FF FF 30 30 30 30 30 30 32 41 30 30 30
30 30 30 30 30 30 30 30 30 FF FF FF FF FF FF FF FF 30 30 33 32 30 31 46 34 30 30 30 30 30 30 30
30 30 31 34 32 30 30 30 30 30 30 42 32 30 30 43 38 30 30 30 30 30 30 30 30 30 30 30 30 30 30 30
30 30 30 30 30 30 30 30 30 30 30 30 30 30 30 30 30 30 30 30 30 30 30 30 30 30 30 30 30 30 30 30
30 30 30 30 30 30 30 30 30 30 30 30 30 00 00 85 EC F5           
*/