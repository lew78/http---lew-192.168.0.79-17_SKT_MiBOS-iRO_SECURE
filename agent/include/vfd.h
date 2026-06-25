#ifndef _FMMI_H_
#define _FMMI_H_
/*******************************************************************************
 *
 * This module contains the function HMS39C7092 original header file, a function
 * whole things  initializations - global, include function and so on
 *
 *
 * Note that this function is called before the data segments are
 * initialized, this means that this function cannot rely on the
 * Values of global or static variables.
 *
 *
 * Copyright 2007 - bizistyle(bgyoon@hanafos.com) All rights reserved.
 *
 * $Revision: 0.1 $
 * $Revision date: 2007.08.__
 *
 ******************************************************************************/
#include "custom_type.h"

#define TimeVfdEscTime			(Time1Sec*60L)					//V1.6.00 2013-04-18, TimeVfdEscTime define°ª °ýÈ£ Ãß°¡
//#define TimerVfd1stOffTime		((Time1Sec*60L)*30L)			//V1.6.00 2013-04-18, TimerVfd1stOffTime define°ª °ýÈ£ Ãß°¡
//#define TimerVfd2stOnTime		((Time1Sec*60L)*60L*24L)		//V1.6.00 2013-04-18, TimerVfd2stOnTime define°ª °ýÈ£ Ãß°¡

// **************************************************************************************
// Vriables
// **************************************************************************************


///////////// Main Menu ////////////////////////////////////////////////////
const char *HUBDefaultMsg = "MiBOS IRO BR 0-0"\
							" Ver 00.00.00 ! "\
							"MiBOS IRO BR 0-0"\
							" Ver 00.00.00   ";
////////////////////////////////////////////////////////////////////////////


///////////// Version Menu /////////////////////////////////////////////////
char const *MenuHiddenVerMSG	=	"Sub Ver   V0.1  ";
char const *MenuCompDateMSG		=	"                ";
////////////////////////////////////////////////////////////////////////////

///////////// System Select Menu ///////////////////////////////////////////
enum
{
	MenuOptSts = 0,
	
	Menu2G_Lte08_S_Sts,
	MenuLte18_S_Sts,
	MenuWLte21_S_Sts,
	MenuLte26_S_Sts,

	MenuLte08_M_Sts,
	MenuLte18_M_Sts,
	MenuWLte21_M_Sts,
	MenuLte26_M_Sts,
	
	Menu2G_Lte08_S_Pau,
	MenuLte18_S_Pau,
	MenuWLte21_S_Pau,
	MenuLte26_S_Pau,

	MenuLte08_M_Pau,
	MenuLte18_M_Pau,
	MenuWLte21_M_Pau,
	MenuLte26_M_Pau,
	
	MenuEnvironmnet,
};

char const *MenuOptStsMSG			= 	" Optic       STS";

char const *Menu2G_Lte08_S_StsMSG	= 	" 2G/LTE0.8   STS";
char const *MenuLte18_S_StsMSG		= 	" LTE1.8      STS";
char const *MenuWLte21_S_StsMSG		= 	" W/LTE2.1    STS";
char const *MenuLte26_S_StsMSG		= 	" LTE2.6      STS";

char const *MenuLte08_M_StsMSG		= 	" LTE0.8(MM)  STS";
char const *MenuLte18_M_StsMSG		= 	" LTE1.8(MM)  STS";
char const *MenuWLte21_M_StsMSG		= 	" W/LTE2.1(MM)STS";
char const *MenuLte26_M_StsMSG		= 	" LTE2.6(MM)  STS";


char const *Menu2G_Lte08_S_PauMSG	= 	" 2G/LTE0.8   PAU";
char const *MenuLte18_S_PauMSG		= 	" LTE1.8      PAU";
char const *MenuWLte21_S_PauMSG		= 	" W/LTE2.1    PAU";
char const *MenuLte26_S_PauMSG		= 	" LTE2.6      PAU";

char const *MenuLte08_M_PauMSG		= 	" LTE0.8(MM)  PAU";
char const *MenuLte18_M_PauMSG		= 	" LTE1.8(MM)  PAU";
char const *MenuWLte21_M_PauMSG		= 	" W/LTE2.1(MM)PAU";
char const *MenuLte26_M_PauMSG		= 	" LTE2.6(MM)  PAU";

char const *MenuEnvironmnetMSG		=	" Environment/ETC";
////////////////////////////////////////////////////////////////////////////

///////////// Optic Status Menu ////////////////////////////////////////////
enum
{
	MenuOptStsLD0Alm = 0,
	MenuOptStsPD0Alm,
	MenuOptStsPD0Pwr,
	MenuOptStsExtLD0Alm,
	MenuOptStsExtPD0Alm,
	MenuOptStsExtPD0Pwr,
	//MenuOptStsExtLD1Alm,
	//MenuOptStsExtPD1Alm,
	//MenuOptStsExtPD1Pwr,
};

char const *MenuSelOptStsMSG	= 	"Optic Status    ";
char const *MenuSelExtOptStsMSG = 	"Ext.Optic Status";

char const *MenuOptStsLD0AlmMSG = 	"LD0       Normal";
char const *MenuOptStsPD0AlmMSG = 	"PD0       Normal";
char const *MenuOptStsPD0PwrMSG = 	"PD0 Pwr   0.0dBm";

char const *MenuOptStsLD1AlmMSG = 	"LD1       Normal";
char const *MenuOptStsPD1AlmMSG = 	"PD1       Normal";	
char const *MenuOptStsPD1PwrMSG = 	"PD1 Pwr   0.0dBm";
////////////////////////////////////////////////////////////////////////////

///////////// 2G/Lte0.8 SISO Status Menu ////////////////////////////////////////////////
enum
{
	Menu2G_Lte08_S_StsFwdPwr = 0,
	Menu2G_Lte08_S_StsFwdAtt,
	Menu2G_Lte08_S_StsFwdHiLmtAlm,
	Menu2G_Lte08_S_StsFwdLoLmtAlm,
//2016-11-15	Menu2G_Lte08_S_StsFwdAmpAlm,
	Menu2G_Lte08_S_StsRvsAmpAlm,
	Menu2G_Lte08_S_StsLocalAlm,
	Menu2G_Lte08_S_StsOverPwrAlm,
	Menu2G_Lte08_S_StsDelay,
};

char const *MenuSel2G_Lte08_S_FwdStsMSG	  = 	"2G/LTE0.8    Fwd";
char const *MenuSel2G_Lte08_S_RvsStsMSG   = 	"2G/LTE0.8    Rvs";
char const *MenuSel2G_Lte08_S_DelayStsMSG = 	"LTE0.8     Delay";
////////////////////////////////////////////////////////////////////////////

///////////// Lte0.8 MIMO Status Menu ////////////////////////////////////////////////
enum
{
	MenuLte08_M_StsFwdPwr = 0,
	MenuLte08_M_StsFwdAtt,
	MenuLte08_M_StsFwdHiLmtAlm,
	MenuLte08_M_StsFwdLoLmtAlm,
//2016-11-15	MenuLte08_M_StsFwdAmpAlm,
	MenuLte08_M_StsRvsAmpAlm,
	MenuLte08_M_StsLocalAlm,
	MenuLte08_M_StsOverPwrAlm,
};

char const *MenuSelLte08_M_FwdStsMSG  = 	"LTE0.8(MM)   Fwd";
char const *MenuSelLte08_M_RvsStsMSG  = 	"LTE0.8(MM)   Rvs";
////////////////////////////////////////////////////////////////////////////


///////////// Lte0.8 SISO Status Menu ////////////////////////////////////////////////
enum
{
	MenuLte18_S_StsFwdPwr = 0,
	MenuLte18_S_StsFwdAtt,
	MenuLte18_S_StsFwdHiLmtAlm,
	MenuLte18_S_StsFwdLoLmtAlm,
//2016-11-15	MenuLte18_S_StsFwdAmpAlm,
	MenuLte18_S_StsRvsAmpAlm,
	MenuLte18_S_StsLocalAlm,
	MenuLte18_S_StsOverPwrAlm,
	MenuLte18_S_StsDelay,
};

char const *MenuSelLte18_S_FwdStsMSG   = 	"LTE1.8       Fwd";
char const *MenuSelLte18_S_RvsStsMSG   = 	"LTE1.8       Rvs";
char const *MenuSelLte18_S_DelayStsMSG = 	"LTE1.8     Delay";
////////////////////////////////////////////////////////////////////////////

///////////// Lte0.8 MIMO Status Menu ////////////////////////////////////////////////
enum
{
	MenuLte18_M_StsFwdPwr = 0,
	MenuLte18_M_StsFwdAtt,
	MenuLte18_M_StsFwdHiLmtAlm,
	MenuLte18_M_StsFwdLoLmtAlm,
//2016-11-15	MenuLte18_M_StsFwdAmpAlm,
	MenuLte18_M_StsRvsAmpAlm,
	MenuLte18_M_StsLocalAlm,
	MenuLte18_M_StsOverPwrAlm,
};

char const *MenuSelLte18_M_FwdStsMSG  = 	"LTE1.8(MM)   Fwd";
char const *MenuSelLte18_M_RvsStsMSG  = 	"LTE1.8(MM)   Rvs";
////////////////////////////////////////////////////////////////////////////

///////////// W/LTE2.1G SISO Status Menu ///////////////////////////////////
enum
{
	MenuWLte21_S_StsFwdPwr = 0,
	MenuWLte21_S_StsFwdAtt,
	MenuWLte21_S_StsFwdHiLmtAlm,
	MenuWLte21_S_StsFwdLoLmtAlm,
//2016-11-15	MenuWLte21_S_StsFwdAmpAlm,
	MenuWLte21_S_StsRvsAmpAlm,
	MenuWLte21_S_StsLocalAlm,
	MenuWLte21_S_StsOverPwrAlm,
	MenuWLte21_S_StsDelay,
};

char const *MenuSelWLte21_SFwdStsMSG		= 	"W/LTE2.1     Fwd";
char const *MenuSelWLte21_SRvsStsMSG  		= 	"W/LTE2.1     Rvs";
char const *MenuSelWLte21_SDelayStsMSG  	= 	"W/LTE2.1   Delay";
////////////////////////////////////////////////////////////////////////////

///////////// W/LTE2.1G MIMO Status Menu ///////////////////////////////////
enum
{
	MenuWLte21_M_StsFwdPwr = 0,
	MenuWLte21_M_StsFwdAtt,
	MenuWLte21_M_StsFwdHiLmtAlm,
	MenuWLte21_M_StsFwdLoLmtAlm,
//2016-11-15	MenuWLte21_M_StsFwdAmpAlm,
	MenuWLte21_M_StsRvsAmpAlm,
	MenuWLte21_M_StsLocalAlm,
	MenuWLte21_M_StsOverPwrAlm,
};

char const *MenuSelWLte21_MFwdStsMSG		= 	"W/LTE2.1(MM) Fwd";
char const *MenuSelWLte21_MRvsStsMSG  		= 	"W/LTE2.1(MM) Rvs";
////////////////////////////////////////////////////////////////////////////

///////////// LTE4TH    SISO Status Menu ///////////////////////////////////
enum
{
	MenuLte26_S_StsFwdPwr = 0,
	MenuLte26_S_StsFwdAtt,
	MenuLte26_S_StsFwdHiLmtAlm,
	MenuLte26_S_StsFwdLoLmtAlm,
//2016-11-15	MenuLte26_S_StsFwdAmpAlm,
	MenuLte26_S_StsRvs10AmpAlm,
	MenuLte26_S_StsRvs20AmpAlm,
	MenuLte26_S_StsLocal10Alm,
	MenuLte26_S_StsLocal20Alm,
	MenuLte26_S_StsOverPwr10Alm,
	MenuLte26_S_StsOverPwr20Alm,
	MenuLte26_S_StsDelay,
};

char const *MenuSelLte26_SFwdStsMSG		= 	"LTE 2.6      Fwd";
char const *MenuSelLte26_SRvs10StsMSG  	= 	"LTE 2.6 10M  Rvs";
char const *MenuSelLte26_SRvs20StsMSG  	= 	"LTE 2.6 20M  Rvs";
char const *MenuSelLte26_SDelayStsMSG  	= 	"LTE 2.6    Delay";
////////////////////////////////////////////////////////////////////////////

///////////// LTE4TH    MIMO Status Menu ///////////////////////////////////
enum
{
	MenuLte26_M_StsFwdPwr = 0,
	MenuLte26_M_StsFwdAtt,
	MenuLte26_M_StsFwdHiLmtAlm,
	MenuLte26_M_StsFwdLoLmtAlm,
//2016-11-15	MenuLte26_M_StsFwdAmpAlm,
	MenuLte26_M_StsRvs10AmpAlm,
	MenuLte26_M_StsRvs20AmpAlm,
	MenuLte26_M_StsLocal10Alm,
	MenuLte26_M_StsLocal20Alm,
	MenuLte26_M_StsOverPwr10Alm,
	MenuLte26_M_StsOverPwr20Alm,
};

char const *MenuSelLte26_MFwdStsMSG		= 	"LTE2.6(MM)   Fwd";
char const *MenuSelLte26_MRvs10StsMSG  	= 	"LTE2.6(MM)10 Rvs";
char const *MenuSelLte26_MRvs20StsMSG  	= 	"LTE2.6(MM)20 Rvs";
////////////////////////////////////////////////////////////////////////////

////////////////////////////////////////////////////////////////////////////
char const *MenuStsPwrMSG 		= 	"Power     0.0dBm";
char const *MenuStsAttMSG 		= 	"ATT    [ 0.0]dB>";
char const *MenuStsHiLmtAlmMSG 	= 	"Hi Limit  Normal";
char const *MenuStsLoLmtAlmMSG 	= 	"Lo Limit  Normal";
//2016-11-15char const *MenuStsFwdAmpAlmMSG = 	"Fwd Amp   Normal";
char const *MenuStsRvsAmpAlmMSG = 	"Rvs Amp   Normal";
char const *MenuStsLocalAlmMSG  = 	"Local     Normal";
char const *MenuStsOverPwrAlmMSG= 	"Over Pwr  Normal";
char const *MenuStsDelayMSG 	= 	"Mea     0.0 uSec";

////////////////////////////////////////////////////////////////////////////

///////////// 2G/LTE0.8 SISO PAU Status Menu ///////////////////////////////////
enum
{
	Menu2G_Lte08_S_PauAmpUse_2G = 0,
	Menu2G_Lte08_S_PauAmpUse_Lte,
	Menu2G_Lte08_S_PauAmpOnOff,
	Menu2G_Lte08_S_PauOverPwrAlm,
	Menu2G_Lte08_S_PauHighTempAlm,
	Menu2G_Lte08_S_PauVswrAlm,
	Menu2G_Lte08_S_PauDeviceAlm,
	Menu2G_Lte08_S_PauDcAlm,
	Menu2G_Lte08_S_PauLinkAlm,
};

char const *MenuSel2G_Lte08_S_PauMSG	= 	"2G/LTE0.8    PAU";
////////////////////////////////////////////////////////////////////////////

///////////// LTE0.8 MIMO PAU Status Menu ///////////////////////////////////
enum
{
	MenuLte08_M_PauAmpUse = 0,
	MenuLte08_M_PauAmpOnOff,
	MenuLte08_M_PauOverPwrAlm,
	MenuLte08_M_PauHighTempAlm,
	MenuLte08_M_PauVswrAlm,
	MenuLte08_M_PauDeviceAlm,
	MenuLte08_M_PauDcAlm,
	MenuLte08_M_PauLinkAlm,
};

char const *MenuSelLte08_M_PauMSG		= 	"LTE0.8(MM)   PAU";
////////////////////////////////////////////////////////////////////////////

///////////// LTE1.8 SISO PAU Status Menu ///////////////////////////////////
enum
{
	MenuLte18_S_PauAmpUse_Lte = 0,
	MenuLte18_S_PauAmpOnOff,
	MenuLte18_S_PauOverPwrAlm,
	MenuLte18_S_PauHighTempAlm,
	MenuLte18_S_PauVswrAlm,
	MenuLte18_S_PauDeviceAlm,
	MenuLte18_S_PauDcAlm,
	MenuLte18_S_PauLinkAlm,
};

char const *MenuSelLte18_S_PauMSG		= 	"LTE1.8       PAU";
////////////////////////////////////////////////////////////////////////////

///////////// LTE0.8 MIMO PAU Status Menu ///////////////////////////////////
enum
{
	MenuLte18_M_PauAmpUse = 0,
	MenuLte18_M_PauAmpOnOff,
	MenuLte18_M_PauOverPwrAlm,
	MenuLte18_M_PauHighTempAlm,
	MenuLte18_M_PauVswrAlm,
	MenuLte18_M_PauDeviceAlm,
	MenuLte18_M_PauDcAlm,
	MenuLte18_M_PauLinkAlm,
};

char const *MenuSelLte18_M_PauMSG		= 	"LTE1.8(MM)   PAU";
////////////////////////////////////////////////////////////////////////////
///////////// W/LTE2.1G SISO PAU Status Menu ///////////////////////////////////
enum
{
	MenuWLte21_S_PauAmpUse_3G = 0,
	MenuWLte21_S_PauAmpUse_Lte,
	MenuWLte21_S_PauAmpOnOff,
	MenuWLte21_S_PauOverPwrAlm,
	MenuWLte21_S_PauHighTempAlm,
	MenuWLte21_S_PauVswrAlm,
	MenuWLte21_S_PauDeviceAlm,
	MenuWLte21_S_PauDcAlm,
	MenuWLte21_S_PauLinkAlm,
};

char const *MenuSelWLte21_S_PauMSG		= 	"W/LTE2.1     PAU";
////////////////////////////////////////////////////////////////////////////

///////////// W/LTE2.1G MIMO PAU Status Menu ///////////////////////////////////
enum
{
	MenuWLte21_M_PauAmpUse = 0,
	MenuWLte21_M_PauAmpOnOff,
	MenuWLte21_M_PauOverPwrAlm,
	MenuWLte21_M_PauHighTempAlm,
	MenuWLte21_M_PauVswrAlm,
	MenuWLte21_M_PauDeviceAlm,
	MenuWLte21_M_PauDcAlm,
	MenuWLte21_M_PauLinkAlm,
};

char const *MenuSelWLte21_M_PauMSG		= 	"W/LTE2.1(MM) PAU";
////////////////////////////////////////////////////////////////////////////

///////////// LTE2.6G   SISO PAU Status Menu ///////////////////////////////////
enum
{
	MenuLte26_S_PauAmpUse = 0,
	MenuLte26_S_PauAmpOnOff,
	MenuLte26_S_PauOverPwrAlm,
	MenuLte26_S_PauHighTempAlm,
	MenuLte26_S_PauVswrAlm,
	MenuLte26_S_PauDeviceAlm,
	MenuLte26_S_PauDcAlm,
	MenuLte26_S_PauLinkAlm,
};

char const *MenuSelLte26_S_PauMSG		= 	"LTE2.6     PAU ";
////////////////////////////////////////////////////////////////////////////

///////////// LTE2.6G   MIMO PAU Status Menu ///////////////////////////////////
enum
{
	MenuLte26_M_PauAmpUse = 0,
	MenuLte26_M_PauAmpOnOff,
	MenuLte26_M_PauOverPwrAlm,
	MenuLte26_M_PauHighTempAlm,
	MenuLte26_M_PauVswrAlm,
	MenuLte26_M_PauDeviceAlm,
	MenuLte26_M_PauDcAlm,
	MenuLte26_M_PauLinkAlm,
};
char const *MenuSelLte26_M_PauMSG		= 	"LTE 26(MM) PAU ";
////////////////////////////////////////////////////////////////////////////

////////////////////////////////////////////////////////////////////////////
char const *MenuPauAmpUse_2GMSG 	= 	"C-AMP [    Use]>";
char const *MenuPauAmpUse_3GMSG 	= 	"W-AMP [    Use]>";
char const *MenuPauAmpUse_LteMSG 	= 	"L-AMP [    Use]>";

char const *MenuPauAmpUseMSG 		= 	"AMP   [    Use]>";
char const *MenuPauAmpOnOffMSG 		= 	"On/Off    [On ]>";
char const *MenuPauOverPwrAlmMSG	= 	"Ovr Pwr   Normal";
char const *MenuPauHighTempAlmMSG	= 	"High Temp Normal";
char const *MenuPauVswrAlmMSG		= 	"VSWR      Normal";
char const *MenuPauDeviceAlmMSG		= 	"Device    Normal";
char const *MenuPauDcAlmMSG			=	"DC        Normal";
char const *MenuPauLinkAlmMSG		=	"LINK      Normal";
////////////////////////////////////////////////////////////////////////////


///////////// Environment Menu ////////////////////////////////////////////////
enum
{
	MenuEnvDigBdStsAlm = 0,
	MenuEnvTemp,
	MenuEnvHiTemp,
	MenuEnvAcAlm,
	MenuEnvDcAlm,
	MenuEnvBattLowAlm,
	MenuEnvFanAlm,
};

char const *MenuSelEnvDigBdStsMSG	= 	"Digtal B'd Stat.";
char const *MenuSelEnvironmetMSG	= 	"Environment     ";
////////////////////////////////////////////////////////////////////////////

////////////////////////////////////////////////////////////////////////////
char const *MenuEnvTempMSG 			= 	"Temperature  25C";
char const *MenuEnvHiTempMSG 		= 	"Hi Temp.  Normal";
char const *MenuEnvAcAlmMSG			= 	"AC        Normal";
char const *MenuEnvDcAlmMSG			=	"DC        Normal";
char const *MenuEnvBattLowAlmMsg	= 	"Batt. Low Normal";
char const *MenuEnvFanAlmMSG		= 	"FAN       Normal";
////////////////////////////////////////////////////////////////////////////

////////DownLoad ///////////////////////////////////////////////////////////
char const *DownloadMSG				=   "RCU Downloading ";
////////////////////////////////////////////////////////////////////////////

///////////// Setup Menu ///////////////////
#if 0
char const *FirstAlarmMSG		= "      ALARM     ";
char const *FirstBlinkMSG		= "                ";
#endif

#if 0
char const *UpDnEntMSG	= " [UP/DN] [ENTER]";
#endif

char const *OnMSG		= "On ";
char const *OffMSG 		= "Off";

#if 0
char const *UnknownMSG	= "Unknown";//"  AUTO";
char const *AutoMSG		= "   Auto";//"  AUTO";
char const *DlMSG		= "     DL";//"  AUTO";
char const *UlMSG		= "     UL";//"  AUTO";
#endif
char const *ManualMSG 	= "MANUAL";

char const *NormalMSG 	= "Normal";
char const *AlarmMSG 	= " Alarm";
char const *FailMSG 	= "FAIL !";
char const *OpenMSG   	= "OPEN ";
char const *CloseMSG 	= "CLOSE";
char const *BlinkMSG	= "                ";
char const *RemoveMSG	= "REMOVE";
char const *SetMSG		= "SET";
char const *ResetMSG	= "RESET";

char const *NotUseMSG	= "Not Use";
char const *_extMSG		= "ext 27V";
char const *_intMSG		= "Int 29V";
char const *UseMSG 		= "    Use";

char const *UnlockMSG 	= "UNLOCK";
char const *LockMSG 	= "  LOCK";

char const *EnableMSG	= " ENABLE";
char const *DisableMSG	= "DISABLE";
// Function
// **************************************************************************************


INT8U DoorVfdCheck(void);

void KeyPushBuffSet(void);

INT8U KeyVaried(INT8U INC, INT8U DEC, INT8U MNU, INT8U ESC, INT8U ENT);
void InitKeyVal(void);
void SelectDonorTypeMenuDisplay(void);
void NetworkDisplay(void);

void SelectMenuDisplay(void);

INT8U MenuOptStsDisplay(void);
INT8U Menu2G_Lte08_S_StsDisplay(void);
INT8U MenuLte08_M_StsDisplay(void);
INT8U MenuLte18_S_StsDisplay(void);
INT8U MenuLte18_M_StsDisplay(void);
INT8U MenuWLte21_S_StsDisplay(void);
INT8U MenuWLte21_M_StsDisplay(void);
INT8U MenuLte26_S_StsDisplay(void);
INT8U MenuLte26_M_StsDisplay(void);
INT8U Menu2G_Lte08_S_PauDisplay(void);
INT8U MenuLte08_M_PauDisplay(void);
INT8U MenuLte18_S_PauDisplay(void);
INT8U MenuLte18_M_PauDisplay(void);
INT8U MenuWLte21_S_PauDisplay(void);
INT8U MenuWLte21_M_PauDisplay(void);
INT8U MenuLte26_S_PauDisplay(void);
INT8U MenuLte26_M_PauDisplay(void);
INT8U MenuEnvStsDisplay(void);


INT8U FwdSelectMenuDisplay(void);
void RvsSelectMenuDisplay(void);
void AmpSelectMenuDisplay(void);
INT8U FwdStsMenuDisplay(void);
INT8U RvsStsMenuDisplay(void);
INT8U AmpStsMenuDisplay(void);
INT8U EnvStsMenuDisplay(void);
INT8U FAStsMenuDisplay(void);

void ReplaceString (char * FwdMsg, char * BwdMsg, INT16U Addr, INT16U Cnt);
void AlmNrmDisplay(INT8U value, INT8U DisPtr);
void FailNrmDisplay(INT8U value, INT8U DisPtr);

void UseDisplay(INT8U vaule, INT8U Blink, INT8U DisPtr);
void OptPwrDisplay(INT32S vaule,INT8U Blink, INT8U EndPtr);

void OnOffDisplay(INT8U value, INT8U Blink, INT8U DisPtr);
void SetDisplay(INT8U value, INT8U Blink, INT8U DisPtr);
void VauleDisplay(INT32S value,INT8U Blink, INT8U EndPtr);
void DoubleDisplay(INT32S value, INT8U Blink, INT8U EndPtr);
void BatteryDisplay(INT8U value, INT8U Blink, INT8U DisPtr);
void TempValueDisplay(INT16S value,INT8U Blink,INT8U EndPtr);
void AttnDisplay(INT32S value,INT8U Blink,INT8U EndPtr);
void PowerDisplay(INT16S value,INT8U Blink,INT8U EndPtr);
void RemoveDisplay(void);
void OutPwrDisplay(INT8S *vaule, INT8U Blink, INT8U EndPtr);
void UnlockDisplay(INT8U value, INT8U DisPtr);

void ManufactureDisplay(INT8U value);
void PauMakerDisplay(INT16S value);
void RepeaterType(INT16S value);
void FADisplay(INT16S value, INT8U Blink);
void PathLossDisplay(INT16S value);

void DelayDisplay(INT32S value, INT8U Blink,INT8U EndPtr);
void TddDisplay(INT8U vaule, INT8U Blink, INT8U DisPtr);
void TempDisplay(INT32S value, INT8U Blink,INT8U EndPtr);

void DownloadDisplay(void);
void VerMenuDisplay(void);
void TddVauleDisplay(INT32S value, INT8U Blink,INT8U EndPtr);
void DelayDot2Display(INT32S value, INT8U Blink,INT8U EndPtr);

////////////////////////////////////////////////////////////////////////////////
// End of Headerfile
/////////////////////
#endif // _FMMI_H_
