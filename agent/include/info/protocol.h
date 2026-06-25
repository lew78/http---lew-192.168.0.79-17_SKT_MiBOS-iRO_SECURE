#ifndef _PROTOCOL_H_
#define _PROTOCOL_H_

#ifndef PROTOCOL_EXTERN
#define PROTOCOL_EXTERN extern
#endif

/* -------------------------------------------------------------------------- */
// Global Variables

#if 1

typedef enum
{
	STATS_DEBUG_CurrentTemp  		   = 150,
	STATS_DEBUG_PD0Pwr             			,
	STATS_DEBUG_ExtPD0Pwr             		,
	STATS_DEBUG_FwdCalPwr_3G_S             	,
	STATS_DEBUG_FwdOutDtuAttn_3G_S         	,
	STATS_DEBUG_FwdCalPwr_2G                ,
	STATS_DEBUG_FwdOutDtuAttn_2G            ,
	STATS_DEBUG_FwdCalPwr_Lte08_S           ,
	STATS_DEBUG_FwdOutDtuAttn_Lte08_S       ,
	STATS_DEBUG_FwdPwr_Lte18_S              ,
	STATS_DEBUG_FwdOutAttn_Lte18_S          ,
	STATS_DEBUG_FwdOutAttn_2G_Lte08_S       ,
  	STATS_DEBUG_FwdPwr_2G_Lte08_S           ,
  	STATS_DEBUG_FwdAmpVSWRFail_Lte18_S      ,
  	STATS_DEBUG_FwdAmpVSWRFail_2G_Lte08_S   ,
  	STATS_DEBUG_DelayMeasuredValue_Lte08    ,
	STATS_DEBUG_SpfTempBr0                  ,
	STATS_DEBUG_SpfTempExt0                 ,
	STATS_DEBUG_FwdPwr_Lte08_M              ,
	STATS_DEBUG_FwdOutAttn_Lte08_M          ,
	STATS_DEBUG_FwdPwr_Lte18_M              ,
	STATS_DEBUG_FwdOutAttn_Lte18_M          ,
	STATS_DEBUG_FwdAmpVSWRFail_Lte08_M      ,
	STATS_DEBUG_FwdAmpVSWRFail_Lte18_M      ,
	STATS_DEBUG_FwdAmpVSWRFail_WLte21_S     ,
	STATS_DEBUG_FwdAmpVSWRFail_WLte21_M     ,
	STATS_DEBUG_FwdAmpVSWRFail_Lte26_S      ,
	STATS_DEBUG_FwdAmpVSWRFail_Lte26_M      ,
	STATS_DEBUG_DelayMeasuredValue_Lte18    ,
	STATS_DEBUG_DelayMeasuredValue_Lte21    ,
	STATS_DEBUG_DelayMeasuredValue_Lte26    ,
	STATS_DEBUG_FwdPwr_WLte21_S             ,
	STATS_DEBUG_FwdOutAttn_WLte21_S         ,
	STATS_DEBUG_FwdPwr_WLte21_M             ,
	STATS_DEBUG_FwdOutAttn_WLte21_M         ,
	STATS_DEBUG_FwdCalPwr_Lte26_20M_S       ,
	STATS_DEBUG_FwdOutDtuAttn_Lte26_20M_S   ,
	STATS_DEBUG_FwdCalPwr_Lte26_20M_M       ,
	STATS_DEBUG_FwdOutDtuAttn_Lte26_20M_M   ,
	STATS_DEBUG_FwdCalPwr_Lte21_S           ,
	STATS_DEBUG_FwdCalPwr_Lte21_M           ,
	STATS_DEBUG_FwdCalPwr_3G_M              ,
	STATS_DEBUG_FwdOutDtuAttn_Lte21_S       ,
	STATS_DEBUG_FwdOutDtuAttn_Lte21_M       ,
    STATS_DEBUG_FwdOutDtuAttn_3G_M          ,
	STATS_DEBUG_SpfVccBr0                   ,
	STATS_DEBUG_SpfTxBiasBr0                ,
	STATS_DEBUG_SpfVccExt0                  ,
	STATS_DEBUG_SpfTxBiasExt0               ,
	STATS_DEBUG_FwdCalPwr_Lte26_10M_S       ,
	STATS_DEBUG_FwdOutDtuAttn_Lte26_10M_S   ,
	STATS_DEBUG_FwdCalPwr_Lte26_10M_M       ,
	STATS_DEBUG_FwdOutDtuAttn_Lte26_10M_M   ,	
	STATS_DEBUG_FwdPwr_Lte26_20M_10M_S      ,
	STATS_DEBUG_FwdOutAttn_Lte26_20M_10M_S  ,
	STATS_DEBUG_FwdPwr_Lte26_20M_10M_M      ,
	STATS_DEBUG_FwdOutAttn_Lte26_20M_10M_M  ,
	STATS_DEBUG_FwdOutDtuAttn_Lte18_S       ,
	STATS_DEBUG_FwdOutDtuAttn_Lte18_M       ,
	STATS_DEBUG_FwdOutVariAttn_WLte21_S     ,
	STATS_DEBUG_FwdOutVariAttn_WLte21_M     ,
	STATS_DEBUG_FwdOutVariAttn_2G_Lte08_S   ,
	STATS_DEBUG_FwdOutVariAttn_Lte08_M      ,
	STATS_DEBUG_FwdOutVariAttn_Lte18_S      ,
	STATS_DEBUG_FwdOutVariAttn_Lte18_M      ,
	STATS_DEBUG_FwdOutVariAttn_Lte26_20M_10M_S ,
	STATS_DEBUG_FwdOutVariAttn_Lte26_20M_10M_M ,

	STATS_DEBUG_ModuleTemp     				,
	STATS_DEBUG_DelayMeasureVal             ,
	STATS_DEBUG_BIPError0Cnt             	,
	STATS_DEBUG_ExtBIPError0Cnt             ,
	STATS_DEBUG_ExtBIPError1Cnt				,
	STATS_DEBUG_Rvs0InPwr             		,		//175
	STATS_DEBUG_Rvs1InPwr             		,
	STATS_DEBUG_Rvs0AlcAttn             	,
	STATS_DEBUG_Rvs1AlcAttn             	,
	STATS_DEBUG_AmpStsRetrunLoss            ,
	STATS_DEBUG_AmpVswr             		,		//180

	//2015-09-21
	

	STATS_DEBUG_AmpFeedBackAtt              ,
	STATS_DEBUG_AmpFeedBackAttOffset        ,
	
	STATS_DEBUG_Opt0Alarm        			,
	STATS_DEBUG_ExtOpt0Alarm        		,
	STATS_DEBUG_ExtOpt1Alarm       		 	,

	STATS_DEBUG_Bip0SumCnt       		 	,
	STATS_DEBUG_ExtBip0SumCnt       		,
	STATS_DEBUG_ExtBip1SumCnt       		,


	STATS_DEBUG_Rvs0Attn       				,
	STATS_DEBUG_Rvs0OffsetAttn       		,
	STATS_DEBUG_FwdOffsetAttn       		,


	STATS_DEBUG_AmpFwdOffsetAttn       		,
	STATS_DEBUG_DigRvsAttn       			,
	//2015-11-23
//2016-05-24
	STATS_DEBUG_FwdPwr_Lte4th_10M_S         ,
	STATS_DEBUG_FwdOutAttn_Lte4th_10M_S     ,
	STATS_DEBUG_FwdPwr_Lte4th_20M_10M_S     ,
	STATS_DEBUG_FwdOutAttn_Lte4th_20M_10M_S ,
	STATS_DEBUG_FwdPwr_Lte4th_10M_M         ,
	STATS_DEBUG_FwdOutAttn_Lte4th_10M_M     ,
	STATS_DEBUG_FwdPwr_Lte4th_20M_10M_M     ,
	STATS_DEBUG_FwdOutAttn_Lte4th_20M_10M_M ,
	STATS_DEBUG_DelayMeasureRo              ,	//2016-05-25
		
	STATS_DEBUG_RvsDigInPwr       			,		//2016-07-06


	STATS_DEBUG_FwdOutPwr            	 	,
	STATS_DEBUG_FwdOutAttn         			,

	STATS_DEBUG_FwdOutDtuAttn_Lte08_M       ,
	STATS_DEBUG_PsuTemp                     ,
	STATS_DEBUG_ExtBIPError2Cnt             ,

#ifdef NEVER	//2021-09-24
	STATS_DEBUG_Rssi				        ,
	STATS_DEBUG_Rssi_Lte08_S		        ,
	STATS_DEBUG_Rssi_Lte18_S		        ,
	STATS_DEBUG_Rssi_WLte21_S	           	,
	STATS_DEBUG_Rssi_Lte26_20M_S	        ,
	STATS_DEBUG_Rssi_Lte26_10M_S	        ,
	STATS_DEBUG_Rssi_Lte08_M		        ,
	STATS_DEBUG_Rssi_Lte18_M		        ,
	STATS_DEBUG_Rssi_WLte21_M	            ,
	STATS_DEBUG_Rssi_Lte26_20M_M	        ,
	STATS_DEBUG_Rssi_Lte26_10M_M	        ,
#endif /* NEVER */
	//OverFlow
//

} STATS_DEBUG;
#endif /* NEVER */


////////////////////////////////////////////////////////////////////////////////
//AMP Total Number : AMP Real Number
////////////////////////////////////////////////////////////////////////////////
typedef enum 
{
	//Siso
	PAU_WLTE21_S_INX   = 0,
	PAU_2G_LTE08_S_INX    ,
	PAU_LTE18_S_INX       ,
	PAU_LTE26_S_INX       ,
 	//Mimo
	PAU_WLTE21_M_INX      ,
	PAU_LTE08_M_INX       ,
	PAU_LTE18_M_INX       ,
	PAU_LTE26_M_INX       ,

	PAU_TOTAL_INX_MAX		  				
} AMP_INDEX;	//Real Count
////////////////////////////////////////////////////////////////////////////////

//////////////////////////////////////////////////////////////////////////////////
//AMP Path Index : AMP Path Nubmer
////////////////////////////////////////////////////////////////////////////////
typedef enum 	//순서 변경 금지 
{
	//Siso
	PAU_LTE21_S_PATH_INX = PAU_WLTE21_S_INX      ,
	PAU_LTE08_S_PATH_INX = PAU_2G_LTE08_S_INX    ,
	PAU_LTE18_S_PATH_INX = PAU_LTE18_S_INX       ,
	PAU_LTE26_S_PATH_INX = PAU_LTE26_S_INX       ,	//Spurios Alarm 20M
 	//Mimo
	PAU_LTE21_M_PATH_INX = PAU_WLTE21_M_INX      ,
	PAU_LTE08_M_PATH_INX = PAU_LTE08_M_INX       ,
	PAU_LTE18_M_PATH_INX = PAU_LTE18_M_INX       ,
	PAU_LTE26_M_PATH_INX = PAU_LTE26_M_INX       ,	//Spurios Alarm 20M
	//Siso
 	PAU_2G_PATH_INX         ,
 	PAU_3G_S_PATH_INX       ,
 	//Mimo
	PAU_3G_M_PATH_INX       ,
	//Siso
	PAU_LTE26_10M_S_PATH_INX,	//Spurios Alarm 10M, Rvs Self Test
 	//Mimo
	PAU_LTE26_10M_M_PATH_INX,	//Spurios Alarm 10M, Rvs Self Test

	PAU_PATH_INX_MAX
} AMP_USE_INDEX;
//////////////////////////////////////////////////////////////////////////////////

////////////////////////////////////////////////////////////////////////////////
//Compress_download AMP Inx, PSU inx
////////////////////////////////////////////////////////////////////////////////
typedef enum 
{
	//Siso
	C_DL_MDL_PAU_WLTE21_S_INX   = PAU_WLTE21_S_INX      ,
	C_DL_MDL_PAU_2G_LTE08_S_INX = PAU_2G_LTE08_S_INX    ,
	C_DL_MDL_PAU_LTE18_S_INX    = PAU_LTE18_S_INX       ,
	C_DL_MDL_PAU_LTE26_S_INX    = PAU_LTE26_S_INX       ,
 	//Mimo//Mimo
	C_DL_MDL_PAU_WLTE21_M_INX   = PAU_WLTE21_M_INX      ,
	C_DL_MDL_PAU_LTE08_M_INX    = PAU_LTE08_M_INX       ,
	C_DL_MDL_PAU_LTE18_M_INX    = PAU_LTE18_M_INX       ,
	C_DL_MDL_PAU_LTE26_M_INX    = PAU_LTE26_M_INX       ,
	//PSU
	C_DL_MDL_PSU_INX               ,
	//DTU
	C_DL_MDL_DTU_SISO              ,
	C_DL_MDL_DTU_MIMO              ,

	C_DL_TOTAL_MDL_INX_MAX,		  				
	C_DL_TOTAL_MDL_INX_RETURN,		// WRCS_DownLoadGiveupTimerSet() USE
} C_DL_MDL_INDEX;	//amp + psu
////////////////////////////////////////////////////////////////////////////////

////////////////////////////////////////////////////////////////////////////////
// FW Apply Mode
////////////////////////////////////////////////////////////////////////////////
typedef enum{
	FW_APPLY_PAU_WLTE21_S_INX    = PAU_WLTE21_S_INX   ,
	FW_APPLY_PAU_2G_LTE08_S_INX  = PAU_2G_LTE08_S_INX ,
	FW_APPLY_PAU_LTE18_S_INX     = PAU_LTE18_S_INX    ,
	FW_APPLY_PAU_LTE26_S_INX     = PAU_LTE26_S_INX    ,
	FW_APPLY_PAU_WLTE21_M_INX    = PAU_WLTE21_M_INX   ,
	FW_APPLY_PAU_LTE08_M_INX     = PAU_LTE08_M_INX    ,
	FW_APPLY_PAU_LTE18_M_INX     = PAU_LTE18_M_INX    ,
	FW_APPLY_PAU_LTE26_M_INX     = PAU_LTE26_M_INX    ,
	FW_APPLY_DTU_SISO_INX           ,
	FW_APPLY_DTU_MIMO_INX           ,
	FW_APPLY_PSU_INX                ,
	FW_APPLY_MAX                    ,
} FW_APPLY_INX; 
/////////////////////////////////////////////////////////////////////////////////////

//////////////////////////////////////////////////////////////////////////////////
// Donor Node Type
////////////////////////////////////////////////////////////////////////////////
typedef enum
{
	NODE_TYPE_QEMHS = 0x01,
	NODE_TYPE_QMHS_QEMHS  ,
	NODE_TYPE_QMHS_ONLY   ,
	NODE_TYPE_QSHS        ,
	NODE_TYPE_QHUB_RPT    ,			//0x05
	NODE_TYPE_QHUB_SHELL  ,
	NODE_TYPE_MHS0        ,
	NODE_TYPE_MHS1        ,
	NODE_TYPE_MHS0_ONLY   ,
	NODE_TYPE_MHS1_ONLY   ,			//0x0A
	NODE_TYPE_QAEMHS      ,
	NODE_TYPE_QAMHS_QAEMHS,
	NODE_TYPE_QAMHS_ONLY  ,
	NODE_TYPE_QASHS       ,
	NODE_TYPE_QEMHS_QAEMHS,
	NODE_TYPE_QMHS_QEMHS_QAEMHS,	//0x10
	NODE_TYPE_QMHS_QAMHS  ,
	NODE_TYPE_QSHS_QASHS  ,
	NODE_TYPE_QMHS_QEMHS_QAMHS,
	NODE_TYPE_QMHS_QAEMHS ,
	NODE_TYPE_QAEMHS_QEMHS,			//0x15
	NODE_TYPE_QAMHS_QAEMHS_QEMHS,
	NODE_TYPE_QAMHS_QMHS,
	NODE_TYPE_QASHS_QSHS,
	NODE_TYPE_QAMHS_QEMHS,
	NODE_TYPE_QAMHS_QAEMHS_QMHS,
	
	NODE_TYPE_QEiMHS      = 0x1B,
	NODE_TYPE_QiMHS_ONLY  ,
	NODE_TYPE_QiMHS_QEiMHS,
	NODE_TYPE_QiSHS       ,
	
	NODE_TYPE_MAX 
} NODE_TYPE;
////////////////////////////////////////////////////////////////////////////////

#ifdef NEVER	//2016-08-11
//////////////////////////////////////////////////////////////////////////////////
// BTS USE NODE
////////////////////////////////////////////////////////////////////////////////
typedef enum
{
    SVC_NODE_NOTHING    = 0,
    SVC_NODE_QEMHS      = 1,
    SVC_NODE_QMHS       = 2,
    SVC_NODE_QSHS       = 3,
    SVC_NODE_QEiMHS        ,
    SVC_NODE_QiMHS         ,
    SVC_NODE_QiSHS         ,
    SVC_NODE_MAX
} SERVICE_NODE;
////////////////////////////////////////////////////////////////////////////////
#endif /* NEVER */


//////////////////////////////////////////////////////////////////////////////////
// TABLE INDEX
////////////////////////////////////////////////////////////////////////////////
typedef enum
{
#if 1	//2018-05-29 2018 PNCR	//2018-01-18
	TBL_2G_LTE08_S_FWD_ATT_ADD_INX = 8,
	TBL_LTE08_M_FWD_ATT_ADD_INX    = 9,
	TBL_LTE18_S_FWD_ATT_ADD_INX    = 10,
	TBL_LTE18_M_FWD_ATT_ADD_INX    = 11,
#endif

	TBL_2G_LTE08_S_FWD_ATT_INX = 22,
	TBL_2G_LTE08_S_RVS_ATT_INX = 23,
	TBL_LTE08_M_FWD_ATT_INX    = 24,
	TBL_LTE08_M_RVS_ATT_INX    = 25,
	TBL_LTE18_S_FWD_ATT_INX    = 26,
	TBL_LTE18_S_RVS_ATT_INX    = 28,
	TBL_LTE18_M_FWD_ATT_INX    = 29,
	TBL_LTE18_M_RVS_ATT_INX    = 31,
	TBL_WLTE21_S_FWD_ATT_INX   = 72,
	TBL_WLTE21_M_FWD_ATT_INX   = 73,
	TBL_WLTE21_S_RVS_ATT_INX   = 74,
	TBL_WLTE21_M_RVS_ATT_INX   = 75,
	TBL_LTE26_S_FWD_ATT_INX    = 76,
	TBL_LTE26_M_FWD_ATT_INX    = 77,
	TBL_LTE26_S_RVS_ATT_INX    = 78,
	TBL_LTE26_M_RVS_ATT_INX    = 79,
#if 1	//2018-05-29 2018 PNCR	//2018-01-18
	TBL_WLTE21_S_FWD_ATT_ADD_INX   = 80,
	TBL_WLTE21_M_FWD_ATT_ADD_INX   = 81,
	TBL_LTE26_S_FWD_ATT_ADD_INX    = 82,
	TBL_LTE26_M_FWD_ATT_ADD_INX    = 83,
#endif
	TBL_INX_MAX 
} TABLE_INDEX;
////////////////////////////////////////////////////////////////////////////////

///////////////////////////////////////////////////////////////////////////////////
// TOPOLOGY 
//////////////////////////////////////////////////////////////////////////////////
#define DONOR_NODE_MAX		8				//	AMHS,ASHS1~3, MHS, SHS1~3
#define NODE_MAX			68
#define NODE_NAME_LEN		101	//110

#define TOPOLOG_PACKET_CNT	8	//20			//Broad Recv Packet Count =  (TOPOLOG_STR_LEN(14) + NODE_NAME_LEN(100)) * NODE_MAX(68)	= 7752 Byte
#define TOPOLOG_DATA_LEN	1025


#define SCHDULING_NOT_USE		0
#define SCHDULING_ON_TIME		1
#define SCHDULING_OFF_TIME		2


#define TOPOLOGY_CONNECT_NOTHING	0
#define TOPOLOGY_CONNECT_NORMAL		1
#define TOPOLOGY_CONNECT_RING		2
//////////////////////////////////////////////////////////////////////////////////

///////////////////////////////////////////////////////////////////////////////////
// STATS 
//////////////////////////////////////////////////////////////////////////////////
#define STATS_PACKET_INX1	1
#define STATS_PACKET_INX2	2
#define STATS_PACKET_INX3	3		//2021-09-24
///////////////////////////////////////////////////////////////////////////////////

///////////////////////////////////////////////////////////////////////////////////
//RING 
//////////////////////////////////////////////////////////////////////////////////
#define RING_NOMAL				0
#define RING_SWITCHING			1
//////////////////////////////////////////////////////////////////////////////////

///////////////////////////////////////////////////////////////////////////////////
//Remote Type
//////////////////////////////////////////////////////////////////////////////////
#define RMT_TYPE_RCU_INX	0
#define RMT_TYPE_DTU_S_INX	1
#define RMT_TYPE_DTU_M_INX	2
#define RMT_TYPE_MAX		3
//////////////////////////////////////////////////////////////////////////////////

//////////////////////////////////////////////////////////////////////////////////////////////
//RCODE
//응답 장비 
#define RCODE_PD_OWN_ALGORISM		0
#define RCODE_PD_GUI				1
#define RCODE_PD_REMS				2

//내부 구분 
#define RCODE_INT_ALIVE_MSG			0
#define RCODE_INT_REMS_REPORT		1
#define RCODE_INT_TBD				7	//5
//////////////////////////////////////////////////////////////////////////////////


//////////////////////////////////////////////////////////////////////////////////////////////
//SUB ID
//////////////////////////////////////////////////////////////////////////////////////////////
#define QEMHS_ID			0x3F
#define QMHS_ID				0x0F
#define QMHS_RO_ID			0x00
#define QSHS_RO_ID			0x0F
#define QHUB_RO_ID			0x0E


//EAMHS, EiMHS ID
#define AEMHS_EMHSo_ID 		0x8F	//0xFF	// AEMHS, EMHS O
#define AEMHS_EMHSx_ID 	    0x7F	// AEMHS, EMHS X

//AMHS, iMHS ID
#define AMHS_AEMHSo_EMHSo_MHSo_ID 		0x5F	// AEMHS O, EMHS O, MHS O
#define AMHS_AEMHSo_EMHSx_MHSo_ID 		0x5E	// AEMHS O, EMHS X, MHS O
#define AMHS_AEMHSo_EMHSo_MHSx_ID 		0x57	// AEMHS O, EMHS O, MHS X
#define AMHS_AEMHSo_EMHSx_MHSx_ID 		0x56	// AEMHS O, EMHS X, MHS X

#define AMHS_AEMHSx_EMHSo_MHSo_ID 		0x4F	// AEMHS X, EMHS O, MHS O
#define AMHS_AEMHSx_EMHSx_MHSo_ID 		0x4E	// AEMHS X, EMHS X, MHS O
#define AMHS_AEMHSx_EMHSo_MHSx_ID 		0x47	// AEMHS X, EMHS O, MHS X
#define AMHS_AEMHSx_EMHSx_MHSx_ID 		0x46	// AEMHS X, EMHS X, MHS X

//ARO ID
//0xXX(AMHS ID), 0xMK, 0x0N
//M : AMHS Branch
//K : ASHS Branch
//N : RO ID

//Sub ID[0] Low 4Bit
//F	MHS, EMHS 모두 존재
//7	EMHS만 존재
//6	MHS, EMHS 모두 x
//E	MHS만 존재
//////////////////////////////////////////////////////////////////////////////////////////////



//////////////////////////////////////////////////////////////////////////////////////////////
// PSU
//////////////////////////////////////////////////////////////////////////////////////////////

////////////////////////////////////////////////////////////////////////////////


//////////////////////////////////////////////////////////////////////////////////////////////
//DEBUG PORT
//////////////////////////////////////////////////////////////////////////////////////////////
typedef enum __DEBUG_TYPE
{

	DEBUG_3TH_GUI                          = NP_SERIAL_GUI,
	DEBUG_3TH_ODU_SERIAL                   = NP_SERIAL_DTU,
	DEBUG_3TH_ODU_ETHERNET                 = NP_ADDON_DIGITAL,
	DEBUG_3TH_ODU_M_ETHERNET               = NP_IRO_DIGITAL_MIMO,
	DEBUG_3TH_AMP_SISO           	       = NP_AMP_SISO,				
	DEBUG_3TH_AMP_MIMO	                   = NP_AMP_MIMO,					
	
	DEBUG_3TH_BATT_VOLTAGE	               = 40,//NP_MAX,
	DEBUG_3TH_TIME_TICK_CAL	               ,	//41
	DEBUG_3TH_STATUS_UPDATE	               ,	//42
	DEBUG_3TH_AUTOFAN    	               ,	//43
	DEBUG_3TH_MHS_BR_UNIT_INFOR            ,	//44
	DEBUG_3TH_MHS_BR_UNIT_SET              ,	//45
	DEBUG_3TH_TREE_UPDATE                  ,	//46
	DEBUG_3TH_LTE21_CW_FREQ_CTRL           ,	//47
	DEBUG_3TH_CW_MEASURE_RESULT            ,	//48
	DEBUG_3TH_RVS_SELF_TEST                ,	//49
	DEBUG_3TH_DL_SWITCHING                 ,	//50		//UL Switch
	DEBUG_3TH_MIMO_STANDBY_MODE            ,	//51
	DEBUG_3TH_DELAY                        ,	//52
	DEBUG_3TH_BATT_CHARGE                  ,	//53
	DEBUG_3TH_OPT_ALARM_RO_ID_CHECK        ,	//54
	DEBUG_3TH_SECTOR_MODE_3G               ,	//55
	DEBUG_3TH_COMPRESS_DOWNLOAD            ,	//56
	DEBUG_3TH_AMP_ETC                      ,	//57	
	DEBUG_3TH_OSM_CHANGEOVER               ,	//58
	DEBUG_3TH_GUI_ID_PASSWORD              ,	//59
	DEBUG_3TH_WCDMA_MIMO_USE               ,	//60
	DEBUG_3TH_ALARM_REPORT	               ,	//61
	DEBUG_3TH_AMP_RX_COM_CHECK             ,	//62	
	DEBUG_3TH_ROOTFS_KERNEL_VERSION        ,	//63	
	DEBUG_3TH_ALARM_LOG                    ,	//64	
	DEBUG_3TH_AUTO_DELAY                   ,	//65
	DEBUG_3TH_DPD_ALARM_CHECK              ,	//66
	DEBUG_3TH_FFT						   ,	//67
	DEBUG_3TH_FWD_OUT_CAL				   ,	//68
	DEBUG_3TH_ID_INIT_SET				   ,	//69
	DEBUG_3TH_PSU_RESET				       ,	//70
	DEBUG_3TH_AUTO_INVENTORY			   ,	//71
	DEBUG_3TH_CASCADE_DELAY                ,	//72
	DEBUG_3TH_UPNODE_IN_LOW_ALM            ,	//73
	DEBUG_3TH_RO_CASCADE_DELAY             ,	//74
	DEBUG_3TH_GREEN_MODE                   ,	//75
	DEBUG_3TH_UDA_AUTO_RESET               ,	//76
	DEBUG_3TH_RVS_PAYLOAD                  ,	//77
	DEBUG_3TH_PAU_AUTO_OFF                 ,	//78
	DEBUG_3TH_DELAY_ODU_TEST               ,	//79		
	DEBUG_3TH_AMP_STANDBYMODE              ,	//80		
	DEBUG_3TH_UBOOT_ZIP_DOWNLOAD           ,	//81
	DEBUG_3TH_CFNC	                       ,	//82
	DEBUG_3TH_AUTO_INSTALL                 ,	//83
	DEBUG_3TH_TOPOLOGY                     ,	//84
	DEBUG_3TH_BIP                          ,	//85
	DEBUG_3TH_AMHS_DELAY                   ,	//86
	DEBUG_3TH_AUTO_REPORT                  ,	//87
	DEBUG_3TH_TOPOLOGY_INSTALL             ,	//88
	DEBUG_3TH_CFC	                       ,	//89
	DEBUG_3TH_TOPNODE	                   ,	//90
	DEBUG_3TH_BROADCAST_DELAY              ,	//91
	DEBUG_3TH_FRAME_ID		               ,	//92
	DEBUG_3TH_SLEEP_MODE		           ,	//93
	DEBUG_3TH_PSU_RX_COM_CHECK             ,    //94
	DEBUG_3TH_SPURIOUS_ALARM               ,    //95
	DEBUG_3TH_FW_APPLY                     ,    //96
	DEBUG_3TH_FAN_ALM_PAYLOAD              ,    //97
	DEBUG_3TH_LIMIT_ALARM                  ,    //98
	DEBUG_3TH_CW_ON_CHECK                  ,    //99
	DEBUG_3TH_MDL_CTRL_RSPS                ,    //100
	DEBUG_3TH_SIM                          ,    //101
	DEBUG_3TH_DIG_PD_ALM                   ,    //102
	DEBUG_3TH_BATT_INSERT                  ,	//103
	DEBUG_3TH_AUTO_DELAY_SET               ,	//104
	DEBUG_3TH_BAR_CODE                     ,	//105
	DEBUG_3TH_ADC                          ,	//106
	DEBUG_3TH_TPL                          ,	//107		//2016-11-22
	DEBUG_3TH_FAN_RPM                      ,	//108		//2016-11-22
	DEBUG_3TH_PAU_INSERT                   ,	//109		//2017-03-03
	DEBUG_3TH_DEVICE_FAIL                  ,	//110		//2017-03-03
	DEBUG_3TH_AMP_ATT		               ,	//111		//2018-11-05 WaveAmp issue Att
	DEBUG_3TH_FA_STS_3G		               ,	//112		//2019-03-06 NewWave Amp Deivce Fail
	DEBUG_3TH_BATT_EXTENSION		       ,	//113		//2020-03-27
	DEBUG_3TH_CELL_SLEEP    		       ,	//114		//2020-04-16 20pncr
	DEBUG_3TH_ASM_SCH_MODE_RESERVED		   ,	//2020-06-05 20pncr	DEBUG_3TH_ASM_SCH_MODE    		       ,	//115		//2020-04-16 20pncr
	DEBUG_3TH_NAND_READ                    ,	//116		//2020-04-16 20pncr
	DEBUG_3TH_RSSI                  		  ,	//117		//2022-02-24
	
} DEBUG_TYPE;

#define DEBUG_3TH_ASM_SCH_MODE	DEBUG_3TH_AMP_STANDBYMODE		//2020-06-05 20pncr
////////////////////////////////////////////////////////////////////////////////















//---------------------------------------------------------------------------------------------------------




#define __SystemVer 			0x16	//0x15

#ifndef CNPR_TEST_USE 
	#define __RCUAddVer 			0x13	//0x01
#else
	#define __RCUAddVer 			0x99
#endif

#ifdef NEVER
#define __INVENTORY_YEAR		15
#define __INVENTORY_MONTH		5	//6
#define __INVENTORY_DAY 		27	//6	//11
#endif /* NEVER */

//Inventory
#define INV_ISTORM				0xA4
#define INV_UNKNOWN				0x7E
#define INV_REMOVE				0x7F

//

#define INSTALL				1
#define UNINSTALL			0

#define	OSM_CHANGOVER		1		//절체
#define	OSM_NO_CHANGOVER	0		//미절체

#define _Auto 				0
#define _Manual 			1


#define TOP_NODE_QEMHS		1
#define TOP_NODE_QMHS		0

#define DEBUG_PRINT_SIZE	1000


//2014-08-08
#define Reset_Enable 		0
#define NoAction_Disable 	1
#define Alarm_Enable		2


#define NEW_PROTOCOL_LEN		(81+3)	//Msg(1) + Data(128) + Crc(2)	//2015-10-30
#define NEW_INFO_PROTOCOL_LEN	(35+3)	//Msg(1) + Data(128) + Crc(2)

#define BROAD_DTU_CNT		3


//Attn
#define ATTN_21DB					(21*2)		//2020-06-02 20pncr
#define ATTN_20DB					(20*2)		//2019-05-26 AMP,Mimo Standby mode
#define ATTN_6DB					(6*2)		//2016-05-03
#define ATTN_3DB					(3*2)		//2016-05-03
#define ATTN_1DB					(1*2)		//2019-05-26 AMP,Mimo Standby mode
#define ATTN_0_5DB					1			//2019-05-26 AMP,Mimo Standby mode
#define ATTN_0DB					0			//2016-07-02

//Dig Attn
#define ATTN_NO_CTRL				0xFF
//////////////////////////////////////////////////////////////////////////////////////////////
//WRCS Command
#define StatusQue					0x00
#define ControlQue					0x01

#define AlarmSCODE					0x16
#define StaticsQue					0x17		// 통계 보고/통계 보고 수신 응답
#define Status2Que					0x18		// S 항목, C 제외, Higgden 포함.
#define ConfigQue					0x19		// CF(Configuration) 항목
#define CtrlStatusQue				0x1A		// C 항목, SubData 없는 경우 조회 있는 경우 제어
#define ConfigAutoReportQue			0x1B		// CF(Configuration) 항목 주기적 보고 1회/1일, 장비 Reset 시
#define CtrlAutoReportQue			0x1C		// C 항목 주기적 보고 1회/1일, 장비 Reset 시, Local 제어 시
#define PldCtrlQue					0x1D		// PLD 설정
#define FwUpdateQue					0x1E		// 
#define HiddenCtrlQue				0x1F		//2017-07-03 Hidden Ctrl 


#define SuppressionAlarmSCODE		0x07

//#define IntStatusQue				0xFD			//MHS, HUB Hidden
//#define IntControlQue				0xFE			//MHS, HUB Hidden
#define AlarmMaskSetSCODE			0x03
#define RestartSCODE				0x04
#define AutoReportSCODE				0x05
#define ResetQue					0x05
#define SwHistorySCODE		 		0x0a

#define DebugModeSetQue		 		0x2A



#define ModuleInformStsQue			0x60
#define ModuleInformSetQue			0xE6
#define AutoModuleInformQue			0x61

#define DDRWaveGraphQue				0x63

#define BarCodeQue					0x6B


#define TopologyQue					0x79

#define	DownloadCMD_UpdateTime		0x08
#define	DownloadCMD					0x0B
#define	DownloadCMDConfirm  		0x0C
#define	DownLoadData				0x0D
#define	DownLoadDataConfirm			0x0E


#define	C_DownloadCMD				0xA0
#define	C_DownloadCMDConfirm  		0xA1
#define	C_DownLoadData				0xA2
#define	C_DownLoadDataConfirm		0xA3

#define	Module_DownloadCMD			0xE0
#define	Module_DownloadCMDConfirm	0xE1
#define	Module_DownLoadData			0xE2
#define	Module_DownLoadDataConfirm	0xE3
#define	Module_DownloadCMD_UpdateTime		0xE8
#define PSU_RESET_CMD				0xEA

#define AutoIDSetQue				0xEB
//#define GUI_ID_PW_CMD				0xEC		//UpNode
#define HiddenStatusQue				0xED

#define QRO_ALIVE_STATUS_CMD		0xF0
#define BROADCAST_CMD				0xF1
#define DELAY_SET_CMD				0xF2//#define STATUS2_CMD					0xF2		//Delay 측정 설정 

#define BROADCAST_CTRL_CMD			0xF3	
#define WaveGraphQue				0xF5
#define BroadCastTopologyQue		0xF9

#define ErrorCmd					0xFF

#define QRO_UNISCAST_CTRL_CMD		0xFA	

#define TcpIpConnectCMD				0xFB
#define TestResultCMD				0xFD


// ERROR TYPE	
#define	ERR_CRC							0x01
#define	ERR_FRAME						0x02
#define	ERR_RANGE						0x03
#define	ERR_DEVICE						0x04
#define	ERR_D_BOOT						0x05
#define	ERR_LINK						0x06
#define	ERR_R_BOOT						0x07
#define	ERR_D_DOWN						0x08
#define	ERR_R_DOWN						0x09
#define	ERR_ESN							0x10
#define	ERR_LPA_DOWN					0x11
#define	ERR_FTP_CONN					0x12
#define	ERR_FTP_FILE					0x13
#define	ERR_GUI_ID_PW					0x14


#if 1
#define FILE_TAG_SIZE		10

#define POLYNOMIAL			0x1021
#define ACK					0x00		
#define NACK				0x01	
#define NO_RSPS				0xE0
#define UPGRADEFILE_NAME "sectorhub.jffs2"
#define UPGRADEFILE_PATH " "
#define FWRITE_SUCCESS   1
#define FWRITE_FAIL      0

#define C_DL_ONE_PACKET_SIZE	1000

#define C_DL_ACK			0x00
#define C_DL_FRAME_ERR		0x01
#define C_DL_TOTAL_CRC_ERR	0x02
#define C_DL_FW_SIZE_ERR	0x03
#define C_DL_UNKNOWN_ERR	0xFF
#endif

//////////////////////////////////////////////////////////////////////////////////////////////
//PAU Command
//////////////////////////////////////////////////////////////////////////////////////////////
#define	AmpStatusRQST				0x50
#define AmpStatusRSPS				0x50 

#define	Amp0EnableRQST				0x51
#define Amp0EnableRSPS				0x51

#define	Amp0DisableRQST				0x52
#define Amp0DisableRSPS				0x52


#define	AmpThresholdCtrlRQST		0x55
#define AmpThresholdCtrlRSPS		0x55

#define	AmpResetRQST				0x56
#define AmpResetRSPS				0x56

#define	AmpInformStsRQST			0x57
#define AmpInformStsRSPS			0x57

#define	AmpInformCtrlRQST			0x58
#define AmpInformCtrlRSPS			0x58

#define	AmpDownloadCMD				0x70
#define	AmpDownloadCMDConfirm		0x71
#define	AmpDownLoadData				0x72
#define	AmpDownLoadDataConfirm		0x73
#define	AmpDownloadCMD_UpdateTime	0x74	//2015-10-30
#define	AmpFwUpdateQue				0x75	//2015-10-30


#define TableSetQue					0x75
#define TableStsQue					0x76

#define	AmpControlRQST				0x80
#define AmpControlRSPS				0x80 

#define	AmpAttnStsRQST				0x83
#define AmpAttnStsRSPS				0x83 

#define	AmpAttnCtrlRQST				0x84
#define AmpAttnCtrlRSPS				0x84 

#define crcERROR	        		0xC1//0xEF		// Crc Error
//////////////////////////////////////////////////////////////////////////////////////////////

//////////////////////////////////////////////////////////////////////////////////////////////
//PSU Command
//////////////////////////////////////////////////////////////////////////////////////////////
#define	PsuStatusRQST				0x50
#define PsuStatusRSPS				0x50 

#define	PsuInformStsRQST			0x57
#define PsuInformStsRSPS			0x57

#define	PsuInformCtrlRQST			0x58
#define PsuInformCtrlRSPS			0x58

#define	PsuDownloadCMD				0x70
#define	PsuDownloadCMDConfirm		0x71
#define	PsuDownLoadData				0x72
#define	PsuDownLoadDataConfirm		0x73
#define	PsuDownloadCMD_UpdateTime	0x74	
#define	PsuFwUpdateQue				0x75	

#define GreenModeCtrlRQST			0x77
#define GreenModeCtrlRSPS			0x77

#define	PsuResetRQST				0x78
#define PsuResetRSPS				0x78

#define FanRpmCtrlRQST				0x79
#define FanRpmCtrlRSPS				0x79

#define	PsuPwrInitRQST				0x7A
#define PsuPwrInitRSPS				0x7A

#define	PsuBattChargeOnOffRQST		0x7B
#define PsuBattChargeOnOffRSPS		0x7B

#define	PsuFanCtlRQST				0x7C
#define PsuFanCtlRSPS				0x7C
//////////////////////////////////////////////////////////////////////////////////////////////


////////////////////////////////////////////////////////////////////////////////
//ID 설정 Step
////////////////////////////////////////////////////////////////////////////////
#define RCU_ID_SERIAL_SEND			0
#define RCU_ID_SERIAL_SEND_CHECK	1
#define RCU_ID_SERIAL_RECV			1//3//1
#define RCU_ID_CHECK_COMPLETE		2//4//2
////////////////////////////////////////////////////////////////////////////////

////////////////////////////////////////////////////////////////////////////////
//RCU Reset Cause
////////////////////////////////////////////////////////////////////////////////
#define UserReset		0x01
#define FWDownReset		0x02
#define PowerReset		0x03
#define EtcReset		0x04
#define AutoReset		0x05		 
#define PowerCtrlReset	0x06
////////////////////////////////////////////////////////////////////////////////

////////////////////////////////////////////////////////////////////////////////
//SECTOR MODE EXT WCDMA
////////////////////////////////////////////////////////////////////////////////
#define SEC_EXT3G_NO_CHECK					1
#define SEC_EXT3G_AMP_USE_CHECK				2
//#define SEC_EXT3G_UPNODE_QHUB_CHECK			3
#define SEC_EXT3G_UPNODE_QSHS_CHECK			4
#define SEC_EXT3G_UPNODE_QMHS_CHECK			5
#define SEC_EXT3G_UPNODE_QEMHS_CHECK		6
#define SEC_EXT3G_UPNODE_EXT3G_MODE_USE		7
#define SEC_EXT3G_UPNODE_EXT3G_MODE_UNUSE	8
#define SEC_EXT3G_UPNODE_END				9
#define SEC_EXT3G_UPNODE_ID_ERROR			10
////////////////////////////////////////////////////////////////////////////////

////////////////////////////////////////////////////////////////////////////////
//SECTOR MODE LTE SECTOR1, SECTOR2, SECTOR3
////////////////////////////////////////////////////////////////////////////////
#define SECTOR1_MODE			3		
#define SECTOR2_MODE			4		
#define SECTOR_MODE_UNUSE		0

#define SECTOR2_3_UNUSE			0		
#define SECTOR2_USE				1		

#define ADD_ON_SECTOR1_MODE		0		
#define ADD_ON_SECTOR2_MODE		1		

#define SECTOR_MODE_3G_USE			1
#define SECTOR_MODE_3G_UNUSE		0

#define SEC_LTE_NO_CHECK					1
#define SEC_LTE_SECTOR1_CHECK				2		//SECTOR1 인지 체크
#define SEC_LTE_UPNODE_QHUB_CHECK			3
#define SEC_LTE_UPNODE_QSHS_CHECK			4
#define SEC_LTE_UPNODE_QMHS_CHECK			5
#define SEC_LTE_UPNODE_QEMHS_CHECK			6
#define SEC_LTE_UPNODE_SECTOR1_MODE_USE		7
#define SEC_LTE_UPNODE_SECTOR2_MODE_USE		8
#define SEC_LTE_UPNODE_SECTOR3_MODE_USE		9
#define SEC_LTE_UPNODE_LTE_MODE_UNUSE		10
#define SEC_LTE_UPNODE_SECTOR_CTRL_FAIL		11
#define SEC_LTE_UPNODE_END					12

////////////////////////////////////////////////////////////////////////////////
//BATTERY_EXTENSION_MODE
////////////////////////////////////////////////////////////////////////////////
#define BATT_AC_ALM_CHECK						0
#define BATT_PIM_2NDHARMONIC_CHECK				1
#define BATT_LTE_MIMO_AMP_OFF					2
#define BATT_1ST_5MIN_DELAY_ALL_ATT_3DB			3
#define BATT_2ND_5MIN_DELAY_ALL_ATT_3DB			4
#define BATT_3RD_5MIN_DELAY_AMP_OFF				5
#define BATT_RECOVERY_CHECK						6
#define BATT_RECOVERY_WAIT_CHECK				7
#define BATT_END								8

#define AC_ALARM_TIME_10SEC						(100) 	// 100mSec * x 
#define AC_ALARM_TIME_20SEC						(200) 	// 100mSec * x 
#define AC_ALARM_TIME_30SEC						(300) 	// 100mSec * x 
////////////////////////////////////////////////////////////////////////////////

////////////////////////////////////////////////////////////////////////////////
//MIMO_STANDBY_MODE
////////////////////////////////////////////////////////////////////////////////
#if 1	//2019-05-26 AMP,Mimo Standby mode
#define MIMO_STANDBY_MODE_INIT_CHECK			0
#define MIMO_STANDBY_MODE_TPL_ATT_INC_CTRL		1
#define MIMO_STANDBY_MODE_AMP_OFF				2
#define MIMO_STANDBY_MODE_ON_LEVEL_CHECK		3
#define MIMO_STANDBY_MODE_RE_OFF_LEVEL_CHECK	4
#define MIMO_STANDBY_MODE_RECOVERY				5
#define MIMO_STANDBY_MODE_RECOVERY_WAIT			6
#define MIMO_STANDBY_MODE_TPL_ATT_DEC_CTRL		7
#define MIMO_STANDBY_MODE_END					8
#endif /* NEVER */


#ifdef NEVER	//2019-05-26 AMP,Mimo Standby mode
#define MIMO_STANDBY_MODE_INIT_CHECK				0
#define MIMO_STANDBY_MODE_AMP_OFF				1
#define MIMO_STANDBY_MODE_ON_LEVEL_CHECK		2
#define MIMO_STANDBY_MODE_RE_OFF_LEVEL_CHECK	3
#define MIMO_STANDBY_MODE_RECOVERY				4
#define MIMO_STANDBY_MODE_RECOVERY_WAIT		5
#define MIMO_STANDBY_MODE_END					6
#endif /* NEVER */
////////////////////////////////////////////////////////////////////////////////


////////////////////////////////////////////////////////////////////////////////
//AMP_STANDBY_MODE
////////////////////////////////////////////////////////////////////////////////
#if 1	//2019-05-26 AMP,Mimo Standby mode
#define AMP_STANDBY_MODE_INIT_CHECK				0
#define AMP_STANDBY_MODE_ENTER_TIME_CHECK		1
#define AMP_STANDBY_MODE_TPL_ATT_INC_CTRL		2
#define AMP_STANDBY_MODE_AMP_OFF				3
#define AMP_STANDBY_MODE_OUT_TIME_CHECK			4
#define AMP_STANDBY_MODE_AMP_RECOVERY_WAIT		5
#define AMP_STANDBY_MODE_TPL_ATT_DEC_CTRL		6		

#define AMP_STANDBY_MODE_END					7
#endif /* NEVER */

#ifdef NEVER	//2019-05-26 AMP,Mimo Standby mode
#define AMP_STANDBY_MODE_INIT_CHECK				0
#define AMP_STANDBY_MODE_ENTER_TIME_CHECK		1
#define AMP_STANDBY_MODE_AMP_OFF				2
#define AMP_STANDBY_MODE_OUT_TIME_CHECK			3
#define AMP_STANDBY_MODE_AMP_RECOVERY_WAIT		4

#define AMP_STANDBY_MODE_ON_LEVEL_CHECK		2
#define AMP_STANDBY_MODE_RE_OFF_LEVEL_CHECK	3
#define AMP_STANDBY_MODE_RECOVERY				4
#define AMP_STANDBY_MODE_RECOVERY_WAIT		5
#define AMP_STANDBY_MODE_END					6
#endif /* NEVER */

////////////////////////////////////////////////////////////////////////////////


////////////////////////////////////////////////////////////////////////////////
//AMP_STANDBY_SCHEDUING_MODE		//2020-04-16 20pncr
////////////////////////////////////////////////////////////////////////////////
#define ASM_SCH_MODE_INIT_CHECK				0
#define ASM_SCH_MODE_ENTER_TIME_CHECK		1
#define ASM_SCH_MODE_TPL_ATT_INC_CTRL		2
#define ASM_SCH_MODE_AMP_OFF				3
#define ASM_SCH_MODE_OUT_TIME_CHECK			4
#define ASM_SCH_MODE_AMP_RECOVERY_WAIT		5
#define ASM_SCH_MODE_TPL_ATT_DEC_CTRL		6		

#define ASM_SCH_MODE_END					7


////////////////////////////////////////////////////////////////////////////////

////////////////////////////////////////////////////////////////////////////////
//DL_SWITCH_MODE		//2013-11-11
////////////////////////////////////////////////////////////////////////////////
#if 0
#define DL_SWITCH_TIME							300		//300 = 5Min		30	//test 30Sec		//300 = 5Min
#define DL_SWITCH_AMP_RESET_WAIT				120		//120 = 2Min
#define DL_SWITCH_2ND_TIME						(DL_SWITCH_TIME - DL_SWITCH_AMP_RESET_WAIT)	//3Min	//30 	//test 30Sec (DL_SWITCH_TIME - DL_SWITCH_AMP_RESET_WAIT)//test 30Sec (DL_SWITCH_TIME - DL_SWITCH_AMP_RESET_WAIT)	//test 30Sec		//300 = 5Min

#define DL_SW_DEVICE_FAIL_CHECK					0
#define DL_SW_1ST_5MIN_CHECK					1
#define DL_SW_AMP_RESET_DEVICE_ALARM_WAIT		2
#define DL_SW_2ND_5MIN_CHECK					3
#define DL_SW_END								4
#endif
#define DL_SW_DEVICE_FAIL_CHECK					0
#define DL_SW_SWITCH							1
//#define DL_SW_SWITCH_RECOVERY					2
#define DL_SW_END								2
////////////////////////////////////////////////////////////////////////////////

////////////////////////////////////////////////////////////////////////////////
//UL_SWITCH_MODE		//2013-11-11
////////////////////////////////////////////////////////////////////////////////
#define UL_SW_DEVICE_FAIL_CHECK					0
#define UL_SW_SWITCH							1
//#define UL_SW_SWITCH_RECOVERY					2
#define UL_SW_END								2
////////////////////////////////////////////////////////////////////////////////

////////////////////////////////////////////////////////////////////////////////
//FA_3G_MODE
////////////////////////////////////////////////////////////////////////////////
#define FA_3G_SW_DEVICE_FAIL_CHECK				0
#define FA_3G_SW_SWITCH							1
//#define FA_3G_SW_SWITCH_RECOVERY				2
#define FA_3G_SW_END							2
////////////////////////////////////////////////////////////////////////////////

////////////////////////////////////////////////////////////////////////////////
//역방향 사전 진단 기능
////////////////////////////////////////////////////////////////////////////////
#define RVS_SELF_TEST_NO_CHECK					0
#define RVS_SELF_TEST_ON_CHECK					1
#define RVS_SELF_TEST_CW_ON_CHECK				2	
#define RVS_SELF_TEST_CW_ALL_OFF_CTRL1			3	
#define RVS_SELF_TEST_CW_10M_ON_CTRL			4	
#define RVS_SELF_TEST_CW_10M_ON_CHECK			5	
#define RVS_SELF_TEST_RESULT					6	
#define RVS_SELF_TEST_CW_ALL_OFF_CTRL2			7	
#define RVS_SELF_TEST_END						8	

//Result

#define RVS_SELF_RESULT_COMPLETE		0x00
#define RVS_SELF_RESULT_CW_FAIL			0x01
#define RVS_SELF_RESULT_LINK_FAIL		0x02
#define RVS_SELF_RESULT_LOW_GAIN		0x03
#define RVS_SELF_RESULT_NO_CTRL			0x04
#define RVS_SELF_RESULT_TESTING			0x05
#define RVS_SELF_RESULT_ETC_FAIL		0x06

////////////////////////////////////////////////////////////////////////////////


////////////////////////////////////////////////////////////////////////////////
//Link Fail Cause
////////////////////////////////////////////////////////////////////////////////
#define LINK_FAIL_CAUSE_OPT_ERROR	1
#define LINK_FAIL_CAUSE_PWR_ERROR	2
#define LINK_FAIL_CAUSE_ETC			3
////////////////////////////////////////////////////////////////////////////////

////////////////////////////////////////////////////////////////////////////////
//Tree
////////////////////////////////////////////////////////////////////////////////
#define TREE_UNUSE			0
#define TREE_NORMAL			1
#define TREE_ALARM			2
#define TREE_LINKFAIL		3

#define _BR_UNUSE 			0
#define _BR_QRO_CON 		1
#define _BR_QHUB_CON 		2
#define _BR_QSHS_CON 		3

#define TREE_NODE_SHS		1
#define TREE_NODE_HUB		0

////////////////////////////////////////////////////////////////////////////////


////////////////////////////////////////////////////////////////////////////////
//QRO ID INIT SET STEP
////////////////////////////////////////////////////////////////////////////////

#define QRO_ID_INIT_SET_DEFAULT_IP_SET					0
#define QRO_ID_INIT_SET_RO_ID_CHECK						1
#define QRO_ID_INIT_SET_RO_ID_INIT						2
#define QRO_ID_INIT_SET_OPT_CHECK						3
#define QRO_ID_INIT_SET_SYSSUBID_CHECK					4
#define QRO_ID_INIT_SET_IP_CONFLICT_RQST				5
#define QRO_ID_INIT_SET_IP_CONFLICT_CHECK				6
#define QRO_ID_INIT_SET_DIGBD_ID_JOINT_RCU_ID_SEND		7
#define QRO_ID_INIT_SET_DIGBD_ID_JOINT_FRAME_ID_CHECK	8
#define QRO_ID_INIT_SET_AUTO_ID_CHECK					9
#define QRO_ID_INIT_SET_AUTO_FRAME_ID_CHECK				10
#define QRO_ID_INIT_SET_FRAME_RO_ID_CHECK				11
#define QRO_ID_INIT_SET_COMPLETE						12
#define QRO_ID_INIT_SET_END								13
////////////////////////////////////////////////////////////////////////////////

////////////////////////////////////////////////////////////////////////////////
//QRO ID SET STEP
////////////////////////////////////////////////////////////////////////////////
#define QRO_ID_SET_NOT_USE							0
#define QRO_ID_SET_START							1
#define QRO_ID_SET_FRAMEID_CHECK					2
#define QRO_ID_SET_IP_CONFLICT_CHECK				3
#define QRO_ID_SET_AUTO_NEW_IP_SET					4
#define QRO_ID_SET_NEW_IP_SET						5


#define QRO_ID_SET_OK_RSPS							6
#define QRO_ID_SET_FRAMEID_FAIL						7
#define QRO_ID_SET_OWN_SAME_FAIL					8

#define QRO_ID_SET_RCU_RESET						9

#define QRO_ID_SET_END								10

////////////////////////////////////////////////////////////////////////////////

////////////////////////////////////////////////////////////////////////////////
//QRO AUTO ID SET STEP
////////////////////////////////////////////////////////////////////////////////
#define QRO_AUTO_ID_SET_NOT_USE						0
#define QRO_AUTO_ID_SET_START						1
#define QRO_AUTO_ID_SET_FRAMEID_CHECK				2
#define QRO_AUTO_ID_SET_IP_CONFLICT_CHECK			3
#define QRO_AUTO_ID_SET_AUTO_NEW_IP_SET				4
#define QRO_AUTO_ID_SET_NEW_IP_SET					5
#define QRO_AUTO_ID_SET_OK_RSPS						6
#define QRO_AUTO_ID_SET_FRAMEID_FAIL				7
#define QRO_AUTO_ID_SET_OWN_SAME_END				8
#define QRO_AUTO_ID_SET_RCU_RESET					9

#define QRO_AUTO_ID_SET_IP_CONFLICT_NEXT_ID_CHECK	10

#define QRO_AUTO_ID_SET_UNINSTALL_WAIT				11

#define QRO_AUTO_ID_SET_END							12

////////////////////////////////////////////////////////////////////////////////


////////////////////////////////////////////////////////////////////////////////
//Module ID
////////////////////////////////////////////////////////////////////////////////
#define UNIT_TYPE_DTU 	0xFF
#define UNIT_TYPE_PSU 	0xEF


typedef enum 		//Siso/Mimo 구분은 Module SubID 2Byte로 구분 
{
	MDL_DN_SUBID_DTU   = 0x01,
	MDL_DN_SUBID_PAU_WLTE21     ,
	MDL_DN_SUBID_PAU_2G_LTE08   ,
	MDL_DN_SUBID_PAU_LTE18      ,
	MDL_DN_SUBID_PAU_LTE26      ,
	MDL_DN_SUBID_PSU            ,
	MDL_DN_SUBID_MAX		  				
} MDL_DN_SUBID;


////////////////////////////////////////////////////////////////////////////////

////////////////////////////////////////////////////////////////////////////////
//RVS Thoughput
////////////////////////////////////////////////////////////////////////////////
#define RVS_DIG_IN_PWR_HIGH_LMT 	(-480)
#define RVS_DIG_IN_PWR_LOW_LMT 		(-500)
////////////////////////////////////////////////////////////////////////////////


////////////////////////////////////////////////////////////////////////////////
//AUTO Delay 
////////////////////////////////////////////////////////////////////////////////
#define AUTO_DELAY_NO_CHECK						1
#define AUTO_DELAY_UP_NODOE_COM_CHECK			2
#define AUTO_DELAY_UP_NODOE_COM_CHECK_WAIT		3
#define AUTO_DELAY_FIRST_PWR_DELAY_SET			4
#define AUTO_DELAY_FIRST_PWR_DELAY_SET_CHECK	5
#define AUTO_DELAY_RETRY_CHECK					6
#define AUTO_DELAY_RETRY_RSPS_CHECK				7
#define AUTO_DELAY_RETRY_SEND_COMPLETE_WAIT		8
#define AUTO_DELAY_ODU_SET_CTRL					9
#define AUTO_DELAY_DELAY_STS_UPDATE				10
#define AUTO_DELAY_FAIL_600USEC					11		//2015-04-06

#if 1	//2018-11-06 cw freq
////////////////////////////////////////////////////////////////////////////////
//LTE 0.8 BandSelect
////////////////////////////////////////////////////////////////////////////////
#define LTE08_BANDSEL_10M	 		0x01		
#define LTE08_BANDSEL_15M 			0x04		
#define LTE08_BANDSEL_OFF			0x06	
////////////////////////////////////////////////////////////////////////////////
#endif /* NEVER */

////////////////////////////////////////////////////////////////////////////////
//LTE 1.8 BandSelect
////////////////////////////////////////////////////////////////////////////////
#define LTE18_BANDSEL_20M_R		0x00
#define LTE18_BANDSEL_20M_L		0x01		
#define LTE18_BANDSEL_10M_R		0x02		
#define LTE18_BANDSEL_10_20M_L	0x03		
#define LTE18_BANDSEL_10_20M_R	0x04		
#define LTE18_BANDSEL_10M_L		0x05		
////////////////////////////////////////////////////////////////////////////////

////////////////////////////////////////////////////////////////////////////////
//LTE 2.1 BandSelect
////////////////////////////////////////////////////////////////////////////////
#define LTE21_BANDSEL_10M_L 		0x00
#define LTE21_BANDSEL_15M_L 		0x01		
#define LTE21_BANDSEL_20M_L 		0x02		
#define LTE21_BANDSEL_10M_R 		0x03		
#define LTE21_BANDSEL_15M_R 		0x04		
#define LTE21_BANDSEL_20M_R 		0x05		
#define LTE21_BANDSEL_15M			0x07	//2017-04-25 CW Freq

#define LTE21_BANDSEL_5M_R_CASE_I		0x08	//2021-02-22 2.1G
#define LTE21_BANDSEL_5M_L_CASE_II		0x09	//2021-02-22 2.1G
#define LTE21_BANDSEL_10M_R_CASE_III	0x0A	//2021-02-22 2.1G
#define LTE21_BANDSEL_10M_L_CASE_IV		0x0B	//2021-02-22 2.1G
////////////////////////////////////////////////////////////////////////////////

////////////////////////////////////////////////////////////////////////////////
//LTE 2.6 BandSelect		//2016-06-22
////////////////////////////////////////////////////////////////////////////////
#define LTE26_BANDSEL_20M_10M 		0x00
#define LTE26_BANDSEL_20M 			0x01		
#define LTE26_BANDSEL_10M	 		0x02		
////////////////////////////////////////////////////////////////////////////////

////////////////////////////////////////////////////////////////////////////////
//WCDMA FA Allocation
////////////////////////////////////////////////////////////////////////////////
#define FA3G_LOC_4FA_SISO	 		0x00
#define FA3G_LOC_LEFT_MIMO			0x01		
#define FA3G_LOC_RIGHT_MIMO 		0x02
#define FA3G_LOC_4FA_MIMO	 		0x03
////////////////////////////////////////////////////////////////////////////////

////////////////////////////////////////////////////////////////////////////////
//LTE 0.8 CW FREQ.	//2018-11-06 CW Freq
////////////////////////////////////////////////////////////////////////////////
#define LTE08_CW_FREQ_834MHZ		834000
#define LTE08_CW_FREQ_831_5MHZ		831500
////////////////////////////////////////////////////////////////////////////////

////////////////////////////////////////////////////////////////////////////////
//WCDMA /LTE 2.1 CW FREQ.
////////////////////////////////////////////////////////////////////////////////

#define LTE21_CW_FREQ_1935MHZ		1935000
#define LTE21_CW_FREQ_1937_5MHZ		1937500
#define LTE21_CW_FREQ_1940MHZ		1940000
#define LTE21_CW_FREQ_1942_5MHZ		1942500		//2021-02-22 2.1G
#define LTE21_CW_FREQ_1950MHZ		1950000
#define LTE21_CW_FREQ_1952_5MHZ		1952500
#define LTE21_CW_FREQ_1955MHZ		1955000
#define LTE21_CW_FREQ_1945MHZ		1945000		//2016-08-27
#define LTE21_CW_FREQ_1947MHZ		1947000		//2017-04-25 CW Freq
#define LTE21_CW_FREQ_1947_5MHZ		1947500		//2018-11-06 CW Freq

#define WCDMA_CW_FREQ_1935_3MHZ		1935300
#define WCDMA_CW_FREQ_1940_3MHZ		1940300
#define WCDMA_CW_FREQ_1947_8MHZ		1947800		//2021-02-22 2.1G
#define WCDMA_CW_FREQ_1955MHZ		1955000
#define WCDMA_CW_FREQ_1950_2MHZ		1950200
#define WCDMA_CW_FREQ_1952_6MHZ		1952600		//2021-02-22 2.1G
#define WCDMA_CW_FREQ_1957_4MHZ		1957400		//2017-04-25 CW Freq
////////////////////////////////////////////////////////////////////////////////

////////////////////////////////////////////////////////////////////////////////
//Wave Graph
////////////////////////////////////////////////////////////////////////////////
#define WAVE_GRAPH_INIT				0x00
#define WAVE_GRAPH_DATA_1ST_RSPS	0x01
#define WAVE_GRAPH_DATA_RQST		0x01
#define WAVE_GRAPH_DATA_RSPS		0x02
#define WAVE_GRAPH_FFT_DATA_RSPS	0x03
#define WAVE_GRAPH_END				0x04
////////////////////////////////////////////////////////////////////////////////

////////////////////////////////////////////////////////////////////////////////
//Wave Type Index WRCS
////////////////////////////////////////////////////////////////////////////////
#define WAVE_TYPE_WRCS_2G_LTE_SISO			0x08
#define WAVE_TYPE_WRCS_LTE_MIMO				0x09
#define WAVE_TYPE_WRCS_LTEA_10_SISO			0x0A
#define WAVE_TYPE_WRCS_LTEA_10_MIMO			0x0B
#define WAVE_TYPE_WRCS_LTEA_20_SISO			0x0C
#define WAVE_TYPE_WRCS_LTEA_20_MIMO			0x0D
#define WAVE_TYPE_WRCS_3G					0x0E
#define WAVE_TYPE_WRCS_WIBRO				0x0F
#define WAVE_TYPE_WRCS_3G_LTE21_TX_SISO		0x10
#define WAVE_TYPE_WRCS_3G_LTE21_TX_MIMO		0x11
#define WAVE_TYPE_WRCS_3G_LTE21_RX_SISO		0x12
#define WAVE_TYPE_WRCS_3G_LTE21_RX_MIMO		0x13

////////////////////////////////////////////////////////////////////////////////

////////////////////////////////////////////////////////////////////////////////
//Wave Type Index Digital
////////////////////////////////////////////////////////////////////////////////
#define WAVE_TYPE_DIG_2G_LTE_SISO			0x00
#define WAVE_TYPE_DIG_LTE_MIMO				0x01
#define WAVE_TYPE_DIG_LTEA_10_SISO			0x02
#define WAVE_TYPE_DIG_LTEA_10_MIMO			0x03
#define WAVE_TYPE_DIG_LTEA_20_SISO			0x04
#define WAVE_TYPE_DIG_LTEA_20_MIMO			0x05
#define WAVE_TYPE_DIG_3G					0x06
#define WAVE_TYPE_DIG_WIBRO					0x07
#define WAVE_TYPE_DIG_3G_LTE21_RX_SISO		0x08
#define WAVE_TYPE_DIG_3G_LTE21_RX_MIMO		0x09
#define WAVE_TYPE_DIG_3G_LTE21_TX_SISO		0x0A
#define WAVE_TYPE_DIG_3G_LTE21_TX_MIMO		0x0B
#define WAVE_TYPE_DIG_3G_LTE4TH_RX_SISO		0x0C
#define WAVE_TYPE_DIG_3G_LTE4TH_RX_MIMO		0x0D
#define WAVE_TYPE_DIG_3G_LTE4TH_TX_SISO		0x0E
#define WAVE_TYPE_DIG_3G_LTE4TH_TX_MIMO		0x0F

////////////////////////////////////////////////////////////////////////////////

////////////////////////////////////////////////////////////////////////////////
//BATTERY CHARGE STEP
////////////////////////////////////////////////////////////////////////////////
#define BATT_CHARGE_DISABLE_CTRL					0
#define BATT_CHARGE_VOLTAGE_CHECK1					1
#define BATT_CHARGE_VOLTAGE_CHECK2					2
#define BATT_CHARGE_VOLTAGE_CHECK3					3
#define BATT_CHARGE_VOLTAGE_CHECK4					4
#define BATT_CHARGE_VOLTAGE_CHECK5					5
#define BATT_CHARGE_END								6

////////////////////////////////////////////////////////////////////////////////
//BATTERY INSERT STEP
////////////////////////////////////////////////////////////////////////////////
#define BATT_REMOVE			0
#define BATT_INSERT_50V		4

#define BATT_INS_INIT						0
#define BATT_INS_USER_CTRL					1
#define BATT_INS_BATT_CHARGE_OFF_CHK		2
#define BATT_INS_WAIT						3
#define BATT_INS_VOLTAGE_CHECK				4
#define BATT_INS_FAIL						5
#define BATT_INS_END						6
////////////////////////////////////////////////////////////////////////////////
////////////////////////////////////////////////////////////////////////////////

///////////////////////////////////////////////////////////////////////////////////////////
//Self DownLoad Type
///////////////////////////////////////////////////////////////////////////////////////////
#define SELF_DL_CMD1_SEND			0
#define SELF_DL_CMD1_CONFIRM_SEND	1
#define SELF_DL_CMD2_SEND			2
#define SELF_DL_CMD2_CONFIRM_SEND	3
#define SELF_DL_DATA_SEND			4
#define SELF_DL_DATA_CONFIRM_SEND	5
#define SELF_DL_COMPLETE			6
#define SELF_DL_FAIL				7
#define SELF_DL_INIT				8
////////////////////////////////////////////////////////////////////////////////


///////////////////////////////////////////////////////////////////////////////////////////
//InternalDownLoadStep
///////////////////////////////////////////////////////////////////////////////////////////
#define INT_DL_WAIT				    0xFF
#define INT_FW_UPDATE_TIME_CHECK	1
#define INT_AMP_DL_START			2
#define INT_AMP_DL_WAITING	        3
#define INT_AMP_DL_20SEC_WAITING	4
#define INT_AMP_DL_END  			5
////////////////////////////////////////////////////////////////////////////////


////////////////////////////////////////////////////////////////////////////////
//DPD/APD ALARM Cause
////////////////////////////////////////////////////////////////////////////////
#define DPD_FEEDBACK_ALM		0x00
#define DPD_ERROR_ALM			0x01
#define DPD_LINK_FAIL			0x02
#define DPD_ETC					0x03
#define APD_EEPROM_CORRUPTED	0x04
#define APD_INT_CHIP_ERR		0x05
#define APD_FW_VER_FAIL			0x06
#define APD_LINK_FAIL_C			0x07

////////////////////////////////////////////////////////////////////////////////
//2016-07-06
////////////////////////////////////////////////////////////////////////////////
// EXT FAN USE CHECK STEP
////////////////////////////////////////////////////////////////////////////////
enum {
	EXT_FAN_USECHK_INIT = 0,
	EXT_FAN_USECHK_FAN_ON_CTRL,
	EXT_FAN_USECHK_FAN_ALM_CHK,
	EXT_FAN_USECHK_END,			
};
////////////////////////////////////////////////////////////////////////////////
//

////////////////////////////////////////////////////////////////////////////////
//DEBUG 
////////////////////////////////////////////////////////////////////////////////
#define DEBUG_1ST_ENABLE			1
#define DEBUG_1ST_DISABLE			0

#define DEBUG_2ND_DISABLE			0
#define DEBUG_2ND_TX_ENABLE			1
#define DEBUG_2ND_RX_ENABLE			2
#define DEBUG_2ND_ALL_ENABLE		3

////////////////////////////////////////////////////////////////////////////////

////////////////////////////////////////////////////////////////////////////////
//KEY 
////////////////////////////////////////////////////////////////////////////////

#define keySIM			0x0001		//Bit 0	

#define KeyBufferNum	5			//5

#define DebouncedMax	10
#define DebouncedMin	3

#define keyMENU		0x0001		//Bit 0	
#define keyUP		0x0002		//Bit 1
#define keyDOWN		0x0004		//Bit 2
#define keyENTR		0x0008		//Bit 3
#define keyESC		0x0010		//Bit 4

#define keyMASK		0x001F		//extern Key Bit0 ~ Bit4
#define keyNONE   	0x0000
////////////////////////////////////////////////////////////////////////////////


////////////////////////////////////////////////////////////////////////////////
// Change Over 
////////////////////////////////////////////////////////////////////////////////
//Option
#define ChangeOverAutoRecovery		0x00
#define ChangeOverNoRecovery		0x01
#define ChangeOverNowRecovery		0x02

#define ChangeOver1MIN				0x00
#define ChangeOver5MIN				0x01
#define ChangeOver10MIN				0x02
#define ChangeOver20MIN				0x03
#define ChangeOver30MIN				0x04
#define ChangeOver1HOUR				0x05
#define ChangeOver2HOUR				0x06
#define ChangeOver4HOUR				0x07
#define ChangeOver6HOUR				0x08
#define ChangeOver12HOUR			0x09
#define ChangeOver24HOUR			0x0A

////////////////////////////////////////////////////////////////////////////////

////////////////////////////////////////////////////////////////////////////////
// DPD STEP
////////////////////////////////////////////////////////////////////////////////
#define DPD_INIT_CHECK				0x00
#define DPD_2MIN_CHECK				0x01
#define DPD_ATT_PAIR_OFF_CTRL		0x02
#define DPD_FB_ATT_CTRL				0x03
#define DPD_ATT_PAIR_ON_CTRL		0x04
#define DPD_FB_OFFSETATT_CTRL		0x05
#define DPD_AMP_RESET_CTRL			0x06
#define DPD_ALARM_CHECK				0x07
#define DPD_ALARM_CHECK_WAIT		0x08


////////////////////////////////////////////////////////////////////////////////
// UDA AUTO RESET 
////////////////////////////////////////////////////////////////////////////////
#define AUTO_RESET_TYPE_CNT						3				//QRO Link Fail, PD Alarm, Digital Board
#define AUTO_RESET_MODE_CNT						3



#ifdef CNPR_TEST_USE
	#define AUTO_RESET_ALARM_OCCU_CNT			3
#else
	#define AUTO_RESET_ALARM_OCCU_CNT			20
#endif

#define AUTO_RESET_INDEX_DIGITAL_BD_ALARM		0
#define AUTO_RESET_INDEX_PD_ALARM				1
#define AUTO_RESET_INDEX_QRO_LINK_FAIL_ALARM	2


#ifdef CNPR_TEST_USE //2014-06-26
	#define AUTO_RESET_120MIN						(12*60)
	#define AUTO_RESET_30MIN						(3*60)
	#define AUTO_RESET_5MIN							30			//해제 조건 
	#define AUTO_RESET_10MIN						60
	#define AUTO_RESET_3MIN							(20)		
#else
	#define AUTO_RESET_120MIN						(120*60)	
	#define AUTO_RESET_30MIN						(30*60)			
	#define AUTO_RESET_5MIN							(5*60)		//해제 조건 
	#define AUTO_RESET_10MIN						(10*60)			
	#define AUTO_RESET_3MIN							(3*60)		//2021-09-24:11-25
#endif


////////////////////////////////////////////////////////////////////////////////


////////////////////////////////////////////////////////////////////////////////
//PAU Auto Off
////////////////////////////////////////////////////////////////////////////////
#define PAU_AUTO_MODE_CNT						4

#define PAU_AUTO_INDEX_WLTE21					0
#define PAU_AUTO_INDEX_LTE26					1
#define PAU_AUTO_INDEX_LTE08					2
#define PAU_AUTO_INDEX_LTE18					3

////////////////////////////////////////////////////////////////////////////////

#ifdef NEVER
//2016-06-16
////////////////////////////////////////////////////////////////////////////////
//NODE NAME
////////////////////////////////////////////////////////////////////////////////
#define NODE_NAME_LEN		101	//110		//2016-06-16
////////////////////////////////////////////////////////////////////////////////
#endif /* NEVER */
///////////////e /////////////////////////////////////////////////////////////////
//SIM 
////////////////////////////////////////////////////////////////////////////////
#define SIM_DBG_LEN			255


////////////////////////////////////////////////////////////////////////////////
//SIM STATE(0xACCA)
////////////////////////////////////////////////////////////////////////////////
#define SIM_STAT_IDLE							0
#define SIM_STAT_AUTO_ID						1
#define SIM_STAT_AUTO_INSTALL					2
#define SIM_STAT_PARMETER_AUTO_SET				3
#define SIM_STAT_ENV_TEST						4
#define SIM_STAT_PATH_AUTO_SET					5
#define SIM_STAT_DELAY_AUTO_SET					6
#define SIM_STAT_RF_TEST						7
#define SIM_STAT_SUCCESS						0x10
#define SIM_STAT_FAIL_VSWR_SISO					0x11
#define SIM_STAT_FAIL_VSWR_MIMO					0x12
#define SIM_STAT_FAIL_AC_VOLT					0x13
#define SIM_STAT_FAIL_PWR						0x14
#define SIM_STAT_FAIL_COMM						0x15	 
#define SIM_STAT_CANCEL							0x16   	 
#define SIM_STAT_IDLE_ERROR						0x17  	 	// 광, AMP 통신 알람인 경우 



////////////////////////////////////////////////////////////////////////////////
//SIM Step
////////////////////////////////////////////////////////////////////////////////
#define SIM_INIT								0
#define SIM_AUTO_ID_SET							1
#define SIM_AUTO_ID_CHK							2
#define SIM_AUTO_INSTALL_SET					3
#define SIM_AUTO_INSTALL_CHK					4
#define SIM_AUTO_AMP_USE_CTRL					5
#define SIM_AMP_COMM_CHK						7
#define SIM_ENV_MEASURE_ATT_MAX_CTRL			8
#define SIM_ENV_MEASURE_ATT_MAX_CHK				9
#define SIM_ENV_MEASURE_AMP_ON_CTRL				10
#define SIM_ENV_MEASURE_AMP_ON_CHK				11
#define SIM_ENV_MEASURE_PATTERN_CTRL			12
#define SIM_ENV_MEASURE_PATTERN_ON_CHK			13
#define SIM_ENV_MEASURE_ING						14
#define SIM_ENV_MEASURE_ATT_1DB_CTRL			15
#define SIM_ENV_MEASURE_ATT_1DB_DEC_CHK			16
#define SIM_ENV_MEASURE_FAIL_AMP_RECOVERY		17
#define SIM_ENV_MEASURE_FAIL					18
#define SIM_PATH_AUTO_SET					    19
#define SIM_PATH_AUTO_CHK    					20
#define SIM_PATH_AUTO_DELAY_SET					21
#define SIM_PATH_AUTO_DELAY_SET_WAIT			22
#define SIM_ENV_MEASURE_SUCCESS					23
#define SIM_CANCEL								24
#define SIM_INIT_ERROR							25


////////////////////////////////////////////////////////////////////////////////
//SIM GUI_Step
////////////////////////////////////////////////////////////////////////////////
#define SIM_IRO_IDLE						0x00
#define SIM_IRO_AUTO_ID_SET					0x01			//Physical Optic 
#define SIM_IRO_AUTO_INSTALL				0x02
#define SIM_IRO_AUTO_PARAMTER_SET			0x03
#define SIM_IRO_ENV_TEST					0x04
#define SIM_IRO_PATH_AUTO_SET				0x05
#define SIM_IRO_DELAY_AUTO_SET				0x06
#define SIM_IRO_RF_TEST						0x07
#define SIM_IRO_COMPLET						0x10

////////////////////////////////////////////////////////////////////////////////
//AUTO DELAY SET
#define DELAY_SET_AUTO_CNT					3	//60			// 1MIN = 1Sec * 60
#define DELAY_SET_AUTO_CTRL_CNT				60			
////////////////////////////////////////////////////////////////////////////////
	
#ifdef NEVER
typedef enum{

	FW_UPDATE_INX_RCU       = 0,
	FW_UPDATE_INX_DTU          ,
	FW_UPDATE_INX_AMP_3G       ,
	FW_UPDATE_INX_AMP_2G_LTE0  ,
	FW_UPDATE_INX_AMP_LTE1     ,
	FW_UPDATE_INX_AMP_LTE0A    ,
	FW_UPDATE_INX_AMP_LTE1A    ,
	FW_UPDATE_INX_AMP_WIBRO    ,
	FW_UPDATE_INX_AMP_WLTE21_S ,
	FW_UPDATE_INX_AMP_WLTE21_M ,
	FW_UPDATE_INX_AMP_LTE4TH_S ,
	FW_UPDATE_INX_AMP_LTE4TH_M ,
	
	FW_UPDATE_INX_MAX          ,

} FW_UPDATE_INX;
#endif /* NEVER */

//2016-05-30
#ifdef CNPR_TEST_USE
	#define SPURIOUS_30MIN			(1*60)		// 1Sec Ref
#else
	#define SPURIOUS_30MIN			(30*60)		// 1Sec Ref
#endif


typedef enum{
	SPURIOUS_AIR_INX = 0           ,
	SPURIOUS_INT_INX               ,
	SPURIOUS_INX_MAX               ,
} SPURIOUS_INX;
//
////////////////////////////////////////////////////////////////////////////////


////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////
//iMHS Delay
////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////
//Delay
#ifdef NEVER
#define _Lte21_S_Delay 		0	//Bit0
#define _Lte08_S_Delay  	1	//Bit1
#define _Lte18_S_Delay  	2	//Bit2
#define _Lte26_S_Delay		3	//Bit3
#define _Lte21_M_Delay 		4	//Bit4
#define _Lte08_M_Delay  	5	//Bit5
#define _Lte18_M_Delay  	6	//Bit6
#define _Lte26_M_Delay		7	//Bit7
#endif /* NEVER */

//Delay
#define _Lte21_S_Delay 			0	//Bit0
#define _Lte21_M_Delay 			1	//Bit1
#define _Lte26_S_Delay			2	//Bit2
#define _Lte26_M_Delay			3	//Bit3
#define _Lte08_S_Delay  		4	//Bit4
#define _Lte08_M_Delay  		5	//Bit5
#define _Lte18_S_Delay  		6	//Bit6
#define _Lte18_M_Delay  		7	//Bit7


typedef enum
{
    iMHS_DELAY_TYPE_3G_SEC1      = 1,
//    AMHS_DELAY_TYPE_3G_SEC2         ,
    iMHS_DELAY_TYPE_LTE08_SEC1      ,
//    AMHS_DELAY_TYPE_LTE08_SEC2      ,
    iMHS_DELAY_TYPE_LTE18_SEC1      ,
//    AMHS_DELAY_TYPE_LTE18_SEC2      ,
    iMHS_DELAY_TYPE_WIBRO_SEC1      ,    
    iMHS_DELAY_TYPE_LTE21_SEC1      ,
//    AMHS_DELAY_TYPE_LTE21_SEC2      ,
    iMHS_DELAY_TYPE_LTE26_SEC1      ,
//    AMHS_DELAY_TYPE_LTE26_SEC2      ,
    iMHS_DELAY_TYPE_MAX
} AMHS_DELAY_TYPE;


typedef enum
{
    SISO_TYPE      = 0,
    MIMO_TYPE         ,
    SISO_TYPE_MAX
} SISO_MIMO_TYPE;

typedef enum
{
    PATH_TYPE_FWD0      = 0,
    PATH_TYPE_FWD1         ,
    PATH_TYPE_RVS0         ,
    PATH_TYPE_RVS1         ,
    PATH_TYPE_MAX
} PATH_TYPE;

// BTS USE NODE
typedef enum
{
    SVC_NODE_NOTHING    = 0,
    SVC_NODE_QEiMHS        ,
    SVC_NODE_QiMHS         ,
    SVC_NODE_QiSHS         ,
    SVC_NODE_MAX
} SERVICE_NODE;

typedef enum
{
    BRANCH1      = 0,
    BRANCH2         ,
    BRANCH3         ,
    BRANCH4         ,
    BRANCH5         ,
    BRANCH6         ,
    BRANCH7         ,
    BRANCH8         ,
    BRANCH_MAX     
} BRANCH;

typedef enum
{
    CASCADE1      = 0,
    CASCADE2         ,
    CASCADE3         ,
    CASCADE4         ,
    CASCADE5         ,
    CASCADE6         ,
    CASCADE7         ,
    CASCADE8         ,
    CASCADE_MAX     
} CASCADE;

typedef enum	
{
    EXT_BR0_ARO      = 0,
    EXT_BR1_QRO         ,
    EXT_BR_MAX     
} EXT_BRANCH;

#define FWD_PATH	0
#define RVS_PATH	1
//#define TX_RX_PATH_MAX	2


#if 1 //2020-04-16 20pncr
////////////////////////////////////////////////////////////////////////////////
//AMP Standby Mode Multi Scheduling
////////////////////////////////////////////////////////////////////////////////
#define ASM_MODE_MAX	4
#define ONE_DAY_TOTAL_SEC	86400

#define ASM_SCH_ON_MODE		TRUE	//2020-04-29 20pncr		
#define ASM_SCH_OFF_MODE	FALSE	//2020-04-29 20pncr		//OLD AmpStandby Mode

typedef enum
{
    ASM_1ST      = 0,
    ASM_2ND         ,
    ASM_3RD         ,
    ASM_4TH         ,
    ASM_YESTERDAY   ,
    ASM_TOMORROW    ,
    ASM_TODAY_UNUSE ,
    ASM_NEXT_CHK
} ASM_MODE_CNT;

typedef enum
{
    WEEK_SUN      = 0,
    WEEK_MON         ,
    WEEK_TUE         ,
    WEEK_WED         ,
    WEEK_THU         ,
    WEEK_FRI         ,
    WEEK_SAT         ,
    WEEK_MAX
} WEEK;
//////////////////////////////////////////////////////////////////////////////////

////////////////////////////////////////////////////////////////////////////////
//CELL SLEEP MODE STEP
////////////////////////////////////////////////////////////////////////////////
#define CELL_SLP_INIT		0
#define CELL_SLP_AMP_OFF	2
#define CELL_SLP_RECOVERY	3
#define CELL_SLP_WAITING	4
#define CELL_SLP_WAITING2	5
#define CELL_SLP_END		6
//////////////////////////////////////////////////////////////////////////////////
#endif /* NEVER */

#define FW_UPDATE_APPLY				0x00
#define FW_UPDATE_CANCEL			0x01

enum _DL_STATE
{
	DL_STATE_IDLE = 0,
	DL_STATE_DL_WAIT,
	DL_STATE_DL_ING,
	DL_STATE_DL_FAIL,
	DL_STATE_RESET_WAIT,
} ;


//InternalDownLoadStep


//#define __MIBOS_L60		0x00
//#define __MIBOS					0x01
//#define __MIBOS_L20			0x02
//#define __MIBOS_D_TNL		0x03
//#define __MiBOS_WL_L10		0x04

#define __MiBOS_IRO_SISO	0x07		
#define __MiBOS_IRO_MIMO	0x08		
#define __MiBOS_IRO_TNL_SISO	0x09		//2017-04-26 RemoteType
#define __MiBOS_IRO_TNL_MIMO	0x0A		//2017-04-26 RemoteType
#define __MiBOS_IRO_MIMO_FILTER	0x0B		//2017-02-20
#define __MiBOS_IRO_2BAND_MIMO 	0x0C		//2017-04-21 2band mimo 

//#define __TYPE_MiBOS		0x0266
//#define __TYPE_MiBOS_L60	0x0267
//#define __TYPE_MiBOS_L20	0x0268
//#define __TYPE_MIBOS_D_TNL	0x0269
//#define __TYPE_MiBOS_WL_L10	0x026A

//#define __TYPE_MiBOS_ADD_ON	0x026E
#define __TYPE_MiBOS_IMHS		0x0282	//2017-04-24 TypeMissmatch

#define __TYPE_MiBOS_IRO_SISO	0x0283
#define __TYPE_MiBOS_IRO_MIMO	0x0284
#define __TYPE_MiBOS_IRO_MIMO_FILTER	0x028A		//2017-02-20
#define __TYPE_MiBOS_IRO_TNL_SISO	0x0288			//2017-04-26 RemoteType	
#define __TYPE_MiBOS_IRO_TNL_MIMO	0x0289			//2017-04-26 RemoteType
#define __TYPE_MiBOS_IRO_2BAND_MIMO		0x028F		//2017-04-21 2band mimo

#define __TYPE_MiBOS_SMHS			0x028B	//2017-06-01 TypeMissmatch
#define __TYPE_MiBOS_SMHS_MPR_DDR	0x028C	//2017-06-01 TypeMissmatch
#define __TYPE_MiBOS_SMHS_MPR_W		0x0290	//2017-06-01 TypeMissmatch

#define __TYPE_MiBOS_GIRO			0x029E	//2021-09-24	//2021-03-23

// SetDirection
typedef enum
{    
    DIRECTION_STATUS       =  0,
    DIRECTION_CONTROL         ,
    DIRECTION_TABLE           ,
    DIRECTION_DOWNLOAD        ,
    DIRECTION_ALARMMASK       , 
    DIRECTION_DELAY           ,
    DIRECTION_INVENTORYSTS    ,
   	DIRECTION_INVENTORYSFP    ,
   	DIRECTION_INVENTORYSET    ,
   	DIRECTION_GRAPH           ,
   	DIRECTION_DDR_GRAPH       ,
   	DIRECTION_ID              ,
   	DIRECTION_AUTO_ID_CTRL    ,
   	DIRECTION_TOPOLOGY        ,		//2015-11-23
   	DIRECTION_TCP             ,		//2016-10-24
//   	DIRECTION_TCP_MIMO        ,		//2016-10-24
   	DIRECTION_SIM_REPORT      ,		//2016-10-27
   	DIRECTION_BAR_CODE        ,		
   	DIRECTION_FW_APPLY        ,		
    DIRECTION_MAX				
} SET_DIRECTION;

//Alarm Led
enum {
	LEDNorON,
	LEDNorONOFF,
	LEDAlmON,
	LEDAlmONOFF,
	LEDAllOFF,
};

enum {
	LED_LDSel,
	LED_PDSel,
	LED_SUMSel,
	LED_TXSel,
	LED_SelMax
};

typedef enum __FILE_SEARCH_MODE {
	SEARCH_MODE_RCU,
	SEARCH_MODE_DTU,
	SEARCH_MODE_AMP,
	SEARCH_MODE_MAX,
} FILE_SEARCH_MODE_TYPE;

/////// GetManuFacture //////////// 
enum
{
	Kisan = 0,
	Seohwa,
	Solid,
	Atel,
	Actipass,
	Etronics,
	Hioncop,
	Fine,
	Hykw,
	Hutec,
	Cs,
	Gsi,
	Telesys,
	Git,
	Airpoint,
	Rfwin,
	Hfr,
	Gtnt,
	Bentronics,
	Linktech,
	Ufine,
	Hienegy,
};
/////// AmpManuFacture //////////// 
enum
{
	AmpNull = 0,
	AmpGsi,
	AmpRm,
	AmpSw,
	AmpPatech,
	AmpTs,
	AmpWe,
	AmpCo,
	AmpRh,
	AmpHs,
	AmpRfHic,
	AmpEd,
	AmpPw,
	AmpSt,
	AmpSunwave,
	AmpNCL,
	AmpKrf = 0x10,
	AmpNewwave,

};
//Attn
#define TPLMaxAttn			(25*2L)

//CW
typedef enum
{
    CW_RVS_LTE21_S  = 0    ,
	CW_RVS_LTE21_M         ,
	CW_RVS_LTE26_20M_S     ,
	CW_RVS_LTE26_20M_M     ,
 	CW_RVS_LTE26_10M_S     ,
	CW_RVS_LTE26_10M_M     ,
    CW_RVS_3G_S            ,
    CW_RVS_3G_M            ,
    CW_RVS_2G_S            ,
	CW_RVS_LTE08_S         ,
	CW_RVS_LTE08_M         ,
	CW_RVS_LTE18_S         ,
	CW_RVS_LTE18_M         ,
	CW_RVS_2G_M            ,
    CW_RVS_MAX
} CW_RVS_PATH;

// POWER AMP OFF CAUSE
enum {
	PauUsrOff,
	PauDevAutoShutDn,
	PauRevFail,
	PauHighTemp,
	PauOvrPwr,
	PauPwrSw,
	PauLinkFail,
	PauVswr,
	PauLoopFail,
	PauDcFail,
	PauSubPwrSw,
	PauSwitchingFail,
	PauPllUnlock,
	PauPwrFail,
	PauDigitalBoard,
	PauUnknown,
	PauPdFail,
	PauSleepMode = 0x13,

	//2020-04-16 20pncr
	PauAmpStandbyMode = 0x18,	
	PauMimoStandbyMode,
	PauCellSleepMode = 0x1F,		//2020-04-29
};

// POWER AMP OFF CAUSE
enum {
	TimerReserved = 0,
	TimerSysTick,
	TimerTS2ReturnOnOff,
	TimerDelayAlarm,
	TimerDelayMeasureUpDate,
	TimerAutoDelayCheck,
	TimerBatteryFail,
	TimerOpticAlarmROIDCheck,
	TimerOpticAlarmSD_S,
	
	/////////////////////////////////////////////////////////////////////////
	// 순서 변경 금지.
	TimerAmpWLte21_S_SelfDownload,
	TimerAmpLte08_S_SelfDownload,
	TimerAmpLte18_S_SelfDownload,
	TimerAmpLte26_S_SelfDownload,
	TimerAmpWLte21_M_SelfDownload,			
	TimerAmpLte08_M_SelfDownload,
	TimerAmpLte18_M_SelfDownload,
	TimerAmpLte26_M_SelfDownload,
	TimerPsu_SelfDownload,
	TimerDtuSiso_SelfDownload,
	TimerDtuMimo_SelfDownload,

	TimerInventoryPau_WLte21_SCtrl,
	TimerInventoryPau_2G_Lte08_SCtrl,
	TimerInventoryPau_Lte18_SCtrl,
	TimerInventoryPau_Lte26_SCtrl,
	TimerInventoryPau_WLte21_MCtrl,
	TimerInventoryPau_Lte08_MCtrl,
	TimerInventoryPau_Lte18_MCtrl,
	TimerInventoryPau_Lte26_MCtrl,
	TimerInventoryDtuSisoCtrl,
	TimerInventoryDtuMimoCtrl,
	TimerInventoryPsuCtrl,
	/////////////////////////////////////////////////////////////////////////

	TimerAmpSelfDownload_Wait,

	TimerDpdAlarmCheck,						//30

	TimerVFDOut,
	TimerStsCheck,
	
	TimerFwdPwrCal,
	TimerOsmChangeOver,

	TimerSTCheck,
	
	TimerAutoInventory,						 

	TimerResetCheck,

	TimerFwdLowLmtAlarm,
	
	TimerMiBOS,

	TimerStats,								//40

	TimerAlmReportRetry,
	TimerSupAlmReportRetry,
	TimerAlmReport,							

	TimerFwUpdate,

	TimerLmtAlmCheck,
	TimerOpticAlarmSD_M,

	TimerADCRead,
	TimerTreeOwnUnUse,
	TimerVfdWriting,
	TimerKeyDet,							//50

	TimerLed,

	TimeriMhsDelay,

	/////////////////////////////////////////////////////////////////////////
	// 순서 변경 금지.
	TimerFanAlmPayLoadOffCtrl_S,
	TimerFanAlmPayLoadOffCtrl_M,
	/////////////////////////////////////////////////////////////////////////

	TimerBatterChargeUserCtrl,
	TimerBatteryInsertUserCtrl,

	TimerAllMdlCtrlRsps,

	TimerSimCheck,
	TimerSimLed,						

	TimerAlarmReportTest,

	TimerCellSleepMode,			//2020-04-16 20pncr
	TimerNandRead,				//2020-04-16 20pncr



	
	
	TimerMax,
};

/////////////////////////////////////////////////////////////////////////////
// BIP Index
/////////////////////////////////////////////////////////////////////////////
typedef enum
{
    BIP_INX_MAIN0    = 0 ,
	BIP_INX_EXT0         ,
	BIP_INX_EXT1         ,
	BIP_INX_EXT2         ,
    BIP_INX_MAX
} BIP_INDEX;
/////////////////////////////////////////////////////////////////////////////

typedef enum
{
	ALM_TYPE_INX_CURR  		   = 0,			//Current Alarm	
	ALM_TYPE_INX_SUP              ,			//Supppression Alarm
	ALM_TYPE_INX_MAX
} ALM_TYPE_INX;

typedef enum
{
	AUTOPREPORT_INX_STATS  		   = 0,
	AUTOPREPORT_INX_CONFIG            ,
	AUTOPREPORT_INX_CONTROL           ,
	AUTOPREPORT_INX_STATS_MEASURE  	  ,
	AUTOPREPORT_INX_MAX
} AUTOPREPORT_INX;

//최상 Bit ALL	
typedef enum
{

    AID_TYPE_STATUS2_MEA    = 1,	//0x18 Mea: 측정값(이전, S 속성 가진 파라미터 중 시스템에서 측정하는 파리미터)		C항목 제외.
    AID_TYPE_CONFIG_NCTRL      ,	//0x19 CF/nCtrl:  Config 항목 중 제어 불가능 항목 (이전, S 속성 가진 파라미터)
    AID_TYPE_CONFIG_CTRL       ,	//0x1A CF/Ctrl :  Config 항목 중 제어 가능 항목 (이전, S,C 속성 가진 파라미터)	AID_TYPE_CONTROL	C항목만, S 표시 없으면 올리지 않음(AMP OFF 등)
    AID_TYPE_STATISTICS    ,		//0x17 St : 통계 항목
    AID_TYPE_ALL     = 0x80,
    AID_TYPE_MAX

//semgrep


} AID_TYPE;

//DownLoad
#define ESCTime						(Time1Sec*60L)	//2015-10-14	15L)			


//Door
#define DTU_DOOR1		0
#define DTU_DOOR2		1
#define DTU_DOOR_MAX	2


//Shutdown

#define _CheckStart					0
#define _Recovery					1
#define _LevelCheck					2
#define _ShutDown					3
#define _Waiting					4		//2016-07-05

//Node Max 
#define NODE_UP_MAX					10
#define NODE_GUI_MAX				0x05
#define NODE_PAU_MAX				PAU_TOTAL_INX_MAX	
#define NODE_ODU_MAX				0x03		//Serial, Ethernet Siso, Mimo
#define NODE_QRO_RCU_MAX			0x08
#define NODE_MDL_MAX				(NODE_PAU_MAX+1+2)	//AMP + PSU + DTU


//AMP
#define	dSerBuffNo					1024		// Used In Setting For Source Address
#define PAU_TRX_FLAG 				7
#define PAU_THRESHOLD_FLAG 			3

#define RVS_IN_PWR_ATT				(5*2)

#define TPL_TIME					(Time100mSec)//*5L)
#define AMP_LINK_FIAL_CNT			50			//2016-09-02	1Min
#define PAU_SEND_POLL_TIME			(Time100mSec*3L)
#define ODU_LINK_FIAL_CNT			50			//2016-09-02	1Min
#define ODU_SEND_POLL_TIME			(Time100mSec*5L)	//2015-04-06	(Time100mSec*3L)
#define PAU_INIT_SET_TIME			(Time1Sec*30L)///0L)//0L)
#define ALIVE_SEND_POLL_TIME		(Time1Sec*3L)

#define UPNODE_LINK_FIAL_TIME		(Time1Sec*10L)
#define AC_ALARM_TIME				(Time100mSec)
#define BATT_FAIL_TIME				(Time1Min*30L)//(Time1Sec*5L)//(Time1Min*20L)
#define BATT_1DAY_FAIL_TIME			(Time1Hour*24L)
#define BATT_USER_CTRL_TIME			(Time1Sec*30L)

#define AMP_DL_RETRY_TIME			(Time1Sec*5L)

#define PAU_DstID					0x01			//RCU ID
#define PAU_LINK_FAIL_CNT			25	//25//10	//25
//PAU DST ID
#define PAU_IRO_CDMA_L08_DST_ID		0x08		  	
#define PAU_IRO_W_L21_DST_ID		0x09									
#define PAU_IRO_L18_DST_ID			0x0A		  	
#define PAU_IRO_L26_DST_ID			0x0B		
#define PAU_IRO_ERROR_ID			0xFF		

//PSU DST ID
#define PSU_IRO_DST_ID				0x80		  	



//WRCS Protocol
#define BODY_CNT					1	

#define	INFO_CNT					4
#define	BODY_HEAD_CNT				7
	
#define STX							0x16			// Start code
#define ETX							0x03			// End code


//SIM
#define	SIM_ATTN_0DB				0
#define	SIM_ATTN_MAX				(20*2)
#define	SIM_MAX						((SIM_ATTN_MAX/2)+1)
#define SIM_STR_INX0				0			// 0~20	: 21 = SIM_MAX
#define SIM_STR_INX_MAX				(SIM_ATTN_MAX/2)			// 20

//AMP Protocol
#define	PAU_BODYSIZEMAX				(4*1024)
#define	PAU_HEADER_CNT				6	
#define	PAU_ETX						0xF5
#define PAU_MAX						NODE_PAU_MAX	

//PSU Protocol
#define	PSU_BODYSIZEMAX				(4*1024)
#define PSU_STX						0x02			// Start code
#define PSU_ETX						0x03			// End code

//ETC
#define SET 				1
#define RESET 				0

//CRC
#define POLYNOMIAL			0x1021

//Timer Time
#define	RECV_TIME_OVER			(Time1Sec)
#define	RECV_3SEC_TIME_OVER		(Time1Sec*3)
#define	INVENTORY_RECV_TIME_OVER	(Time100mSec*35L)		//2015-04-06

//Sub ID Unit Return
#define QEMHS_RET		0x01
#define QMHS_RET		0x02
#define QSHS1_RET		0x03
#define QSHS2_RET		0x04
#define QSHS3_RET		0x05
#define QHUB1_RET		0x06
#define QHUB2_RET		0x07
#define QHUB3_RET		0x08
#define QRO_RET			0x09
#define OWN_QRO_RET		0x0A
#define QAEMHS_RET		0x10		//EiMHS
#define QAMHS_RET		0x11		//iMHS
#define QASHS1_RET		0x12		//iSHS1
#define QASHS2_RET		0x13		//iSHS2
#define QASHS3_RET		0x14		//iSHS3

#ifdef NEVER
#define AddOnQEMHS_RET		0x01
#define AddOnQMHS_RET		0x02
#define AddOnQSHS1_RET		0x03
#define AddOnQSHS2_RET		0x04
#define AddOnQSHS3_RET		0x05
#define AddOnQHUB1_RET		0x06
#define AddOnQHUB2_RET		0x07
#define AddOnQHUB3_RET		0x08
#endif /* NEVER */

//Comm Type
#define COMM_SERIAL			0
#define COMM_EHTERNET		1
#define COMM_EHTERNET_MIMO	2
#define COMM_MAX			3

//Unit Max
#define QMHS_BR_MAX				0x08
#define QSHS_BR_MAX				0x08
#define QHUB_BR_MAX				0x04

#define QSHS_QHUB_MAX			0x03

#define QRO_MAX					8

#define UP_NODE_MAX				5		//QEMHS, QMHS, QSHS_QHUB 3

#define DL_SWITCHING			1


//Rcode

#define	RCODE_MiBOS			0x37

//UDP Packet Size
#define UDP_ONE_PACKET_SIZE 1472


#define AID_MAX_LENGTH		250




//AMP Index
#if 0
#define PAU_CDMA_INDEX			0		//CDMA or LTE800 SISO	  	//Tx1, Rx1 Reserved
#define PAU_WCDMA_INDEX			1									//Tx1, Rx1 Reserved
#define PAU_LTE_M_INDEX			2		//LTE800 MIMO				//Tx1, Rx1 Reserved	

#define PAU_LTE_A_S_INDEX		3		//LTE1.8 SISO				//Tx0, LTE-A (10+20), Rx0 = 10Mhz, Rx1 = 20Mhz
#define PAU_LTE_A_M_INDEX		4		//LTE1.8 MIMO				//Tx0, LTE-A (10+20), Rx0 = 10Mhz, Rx1 = 20Mhz
#define PAU_WIBRO_INDEX			5									//Tx1, Rx1 Reserved	
#endif



#if 0
#define PAU_WLTE21_S_INDEX		0		
#define PAU_WLTE21_M_INDEX		1		
#define PAU_LTE4TH_S_INDEX		2		
#define PAU_LTE4TH_M_INDEX		3		
#endif

#if 1	//2018-05-29 2018 PNCR	//2018-01-19
#define TEMP_80C			0x50
#define TEMP__30C			0xE2

enum {
	Index_FwdAttn_2G_Lte08_S = 8,
	Index_FwdAttn_Lte08_M,
	Index_FwdAttn_Lte18_S,
	Index_FwdAttn_Lte18_M,		
	Index_FwdAttn_WLTE21_S = 80,		
	Index_FwdAttn_WLTE21_M,
	Index_FwdAttn_LTE26_S,
	Index_FwdAttn_LTE26_M,
};

#define PAU_Tx0AttnTableIIndex		0x20	//0x07
#define PAU_Tx1AttnTableIIndex		0x21	//0x08

#endif

//#define PAYLOAD_PATH_MAX		8
//순서 변경 금지, A_ID 0x2B56 순서와 동일 해야함.
typedef enum 
{
	PAYLOAD_3G_S       = 0,
	PAYLOAD_2G_S          ,
	PAYLOAD_LTE08_S       ,
	PAYLOAD_LTE18_S       ,
	PAYLOAD_LTE21_S       ,
	PAYLOAD_LTE26_20M_S   ,
	PAYLOAD_LTE26_10M_S   ,
	PAYLOAD_RESERVED_S    ,      
	
	PAYLOAD_3G_M          ,
	PAYLOAD_2G_M          ,
	PAYLOAD_LTE08_M       ,
	PAYLOAD_LTE18_M       ,
	PAYLOAD_LTE21_M       ,
	PAYLOAD_LTE26_20M_M   ,
	PAYLOAD_LTE26_10M_M   ,
	PAYLOAD_RESERVED_M    ,      

	PAYLOAD_PATH_MAX
} PAYLOAD_INDEX;


#define _USE 				1
#define _UNUSE 				0





//Download
#define ACK					0x00		
#define NACK				0x01	
#define MAX_DL_PACKET_SIZE	(10 * 1024 * 1024) // 10MB

#define FWRITE_SUCCESS   1
#define FWRITE_FAIL      0

//RSSI
#define RSSI_PAYLOAD_RECOVERY_WAIT_TIME		(5*2)		//500mSec * 10 =  5Sec	//2021-09-24	


/* -------------------------------------------------------------------------- */
// Enumerator


// WRCS
enum WRCS_PROTOCOL_STEP
{
	STX_CHECK = 0,
	INFO_CHECK,
	
	BODY_HEADER_CHECK,
	BODY_SUBDATA_CHECK,
	ETX_CHECK	
};


enum WRCS_PROTOCOL_INDEX
{
	TRY_NO = 0,
	BODY_LEN0,
	BODY_LEN1,
	CHECKSUM,

	SUBID_0,
	SUBID_1,
	SUBID_2,
	COMMAND,
	RCODE,
	SUBLEN_0,
	SUBLEN_1,
	SUBDATA
	
};
//AMP
enum AMP_PROTOCOL_STEP
{	
	AMP_STX_CHECK = 0,
	HEADER_CHECK  = 1,
	SUBDATA_CHECK
};

enum AMP_PROTOCOL_INDEX
{
	SRC_ID = 0,
	AMP_SUBDATA = 6
};

//PSU
enum SU_PROTOCOL_STEP
{	
	PSU_STX_CHECK      = 0,
	PSU_COMMAND_CHECK     ,
	PSU_SUBDATA_CHECK     ,
	PSU_CRC_CHECK         ,
};

#ifdef NEVER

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

	Eth0MacAddrBp,
	Eth0MacAddrEnd = Eth0MacAddrBp + 6,
	Eth0IPAddrBp, 
	Eth0IpAddrEnd = Eth0IPAddrBp + 4,
	Eth0GatewayAddrBp,
	Eth0GatewayAddrEnd = Eth0GatewayAddrBp + 4,
	Eth0SubnetAddrBp,
	Eth0SubnetAddrEnd = Eth0SubnetAddrBp + 4,
	Eth0PortBp,
	Eth0PortEnd = Eth0PortBp + 4,

	Eth1MacAddrBp,
	Eth1MacAddrEnd = Eth1MacAddrBp + 6,
	Eth1IPAddrBp, 
	Eth1IpAddrEnd = Eth1IPAddrBp + 4,
	Eth1GatewayAddrBp,
	Eth1GatewayAddrEnd = Eth1GatewayAddrBp + 4,
	Eth1SubnetAddrBp,
	Eth1SubnetAddrEnd = Eth1SubnetAddrBp + 4,
	Eth1PortBp,
	Eth1PortEnd = Eth1PortBp + 4,

	//Start 100
	Bp_SysSubID = 100,
	Bp_SysSubIDEnd = Bp_SysSubID + 3,

	Bp_TempUpperLmt,
	Bp_OpComUse,
	Bp_WcdmaUse,
	Bp_OsmInsert,

	Bp_SectorModeUse,

	Bp_PD0PwrLowerLmt,
	Bp_ExtPD0PwrLowerLmt,
	




	Bp_AutoSDOnOff,
	
	Bp_GreenModeUse,
	Bp_GreenModeStartTime,
	Bp_GreenModeStartTimeEnd,
	Bp_GreenModeStopTime,
	Bp_GreenModeStopTimeEnd,

	Bp_DigitalSleepModeOnOff,
	
	Bp_SectorSchRoLte21,
	Bp_SectorSchRoLte21End,

	Bp_SectorSchRoLte4th,
	Bp_SectorSchRoLte4thEnd,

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

	Bp_BipInitSetFlag,
	Bp_BipAlarmCnt,
	Bp_BipSumTime,
	Bp_BipSumTimeEnd,
	Bp_EBER,

	Bp_BandSelect_Lte21,
	Bp_BandSelect_Lte4th,

	Bp_Lte21SisoUse,
	Bp_Lte21MimoUse,
	Bp_Lte4thSisoUse,
	Bp_Lte4thMimoUse,

	Bp_AddOnSectorModeUse,

	Bp_FwdAmpOnOff_WLte21_S,	
	Bp_FwdAmpOnOff_WLte21_M,	

	Bp_FwdAmpOnOff_Lte4th_S,	
	Bp_FwdAmpOnOff_Lte4th_M,	

	Bp_DelaySet_Lte21,
	Bp_DelaySet_Lte21End,
	
	Bp_DelaySet_Lte4th,
	Bp_DelaySet_Lte4thEnd,

	Bp_DelayMeasuredValue_Lte21,
	Bp_DelayMeasuredValue_Lte21End,

	Bp_DelayMeasuredValue_Lte4th,
	Bp_DelayMeasuredValue_Lte4thEnd,
	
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

	Bp_FwdOutUpperLmt_Lte4th_S,
	Bp_FwdOutUpperLmt_Lte4th_SEnd,
	Bp_FwdOutLowerLmt_Lte4th_S,
	Bp_FwdOutLowerLmt_Lte4th_SEnd,
	Bp_FwdOutAttn_Lte4th_S,

	Bp_FwdOutUpperLmt_Lte4th_M,
	Bp_FwdOutUpperLmt_Lte4th_MEnd,
	Bp_FwdOutLowerLmt_Lte4th_M,
	Bp_FwdOutLowerLmt_Lte4th_MEnd,
	Bp_FwdOutAttn_Lte4th_M,


	Bp_RvsMDLSelfTestInit,
	Bp_RvsMDLSelfTestTime,
	Bp_RvsMDLSelfTestTimeEnd = Bp_RvsMDLSelfTestTime + 6,
	Bp_RvsMDLSelfTestResult,
	Bp_RvsMDLSelfTestResultEnd = Bp_RvsMDLSelfTestResult + 3,

	Bp_RvsGain_Lte21_S, 		
	Bp_RvsGain_Lte21_M, 		
	Bp_RvsGain_Lte4th_S, 		
	Bp_RvsGain_Lte4th_M, 		
	Bp_RvsGain_3G_M, 			

	Bp_FwdOutAttn_3G,

	Bp_AlarmLogOnOff,
	Bp_AlarmLogCount,

	//////////Internal/////////////////////////
	
	Bp_TempCompOnOff,
	Bp_TempCompOnOffEnd = Bp_TempCompOnOff + 4,
	Bp_TempOffset,
	Bp_FAN_Auto,
	Bp_FANOnOff,
	Bp_FANOnAction,
	Bp_FANOffAction,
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

	Bp_RvsGain_3G,

	Bp_CW0Freq_3G,
	Bp_CW0Freq_3GEnd = Bp_CW0Freq_3G + 4,

	Bp_CW1Freq_3G,
	Bp_CW1Freq_3GEnd = Bp_CW1Freq_3G + 4,
	
	Bp_CW0Freq_Lte21_S,
	Bp_CW0Freq_Lte21_SEnd = Bp_CW0Freq_Lte21_S + 4,

	Bp_CW0Freq_Lte21_M,
	Bp_CW0Freq_Lte21_MEnd = Bp_CW0Freq_Lte21_M + 4,

	Bp_FwdOutAttn_Lte21_S,
	Bp_FwdOutAttn_Lte21_M,

	Bp_BatteryChargeOnOff,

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
	Bp_DrvRvsAmpOnOff_Lte4th_S,
	Bp_DrvRvsAmpOnOff_Lte4th_M,
	/////////////////////////////////////////////////////////////////
	InstallInformationBp = (3*1024),
	InstallInformationEndBp = InstallInformationBp + 40,

	AddOnInstallInformationBp,
	AddOnInstallInformationEndBp = AddOnInstallInformationBp + 40,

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
	Bp_Lte4thFwdPathSel,
	Bp_WcdmaRvsPathSel,

	//2016-06-16
	Bp_NodeNameInit,
	Bp_NodeName,
	Bp_NodeNameEnd = Bp_NodeName + 110,//NODE_NAME_LEN,
	Bp_NodeNameLen,
	//

	Bp_ExtFanCheckInit,	//2016-07-06
	
	BackupEnd = 8*1024		// 8k, 8192

};
#endif /* NEVER */

/* -------------------------------------------------------------------------- */
// Structure


//Sub ID
typedef union __SubIDStr{
	INT8U Data[3];
	struct {
		INT8U QMHS			:4;		//0x01~0x08
		INT8U QEMHS			:2; 	//0x01 : Insert  // 0x00: Remove
		INT8U ADDON			:2; 	//0x01 : Insert  // 0x00: Remove
		
		INT8U QSHS_QHUB		:4;		//QSHS(0x01~0x08), QHUB(0x09~0x0C), 0x00 : 없음(MHS)
		INT8U QSHS_QHUB_ID	:4;		//1~3		// 사용 하지 말고 QMHS Branch정보 
		
		INT8U QRO			:8; 	//0x00~0x07
	};
} ST_SubIDStr;



//Rcode ID
#ifdef NEVER
#define RCODE_INT_ALIVE_MSG			0
#define RCODE_INT_REMS_REPORT		1

#define RCODE_PD_OWN_ALGORISM		0
#define RCODE_PD_GUI				1
#define RCODE_PD_REMS				2
#endif /* NEVER */
typedef union __RcodeStr{
	INT8U Data;
	struct {
		INT8U IntInfor		:4;		// 000:Alive Message, 001:Alarm, CF/nC, CF/C, 통계 자동 보고		
		INT8U PacketDst		:3; 	// 000:장비 자체 알고리즘에 의해 자체 생성 Packet,  001:GUI(조회/제어 수신시 copy하여 전송), 010:REMS(조회/제어 수신시 copy하여 전송)
		INT8U Fix			:1; 	// Fix 1
	};
} ST_RcodeStr;
////////////////////////////////////////////////////////////////////////////////
//	WRCS
////////////////////////////////////////////////////////////////////////////////
// Struct of Frame
typedef struct __BodyFrame{
	INT8U SubID[3];                // 0: Dest
	INT8U Command;                 // Command
	ST_RcodeStr RCode;			       // Repeater Code
	INT8U SubLen[2];               // SUB_DATA filed length
	INT8U SubData[MAX_PACKET_SIZE];

	/* ---------------------------------------------------------------------- */
	// User Define : Not Protocol 
	INT16U	SubLength;

	INT16U	Crc;			       // SIO CRC
	BOOL    CrcOK;
} __attribute__((packed))  ST_BodyFrame;

typedef struct __WRCSFrame{

	/* Head --------------------------------- */
	INT8U	Stx[4];
	/* Body --------------------------------- */
	INT8U  	TryNo;
	INT8U	BodyLen[2];
	INT8U	CheckSum;

	ST_BodyFrame BodyFrame[BODY_CNT];

	/* Tail --------------------------------- */
	INT8U   Etx;

	/* ---------------------------------------------------------------------- */
	// User Define : Not Protocol (??????? ?? ??)
	INT16U	BodyLength;
	INT8U	BodyNo;			      // received body cnt!!
	INT8U   cBody;			      // current body cnt!!


    INT8U 	debug_st;			// debug on/off
	
} __attribute__((packed))  ST_WRCSFrame;


typedef struct __PAUFrame{
	/* Head --------------------------------- */	
	INT8U	Stx[4];
	
	/* Body --------------------------------- */
	INT8U	SrcID;					//	Reserved
	INT8U	DstID;
	INT8U	Command;
	INT8U	DataLength[2];
	INT8U	MsgID;
	INT8U	Data[PAU_BODYSIZEMAX+2];
	INT16U	Crc;

	/* Tail --------------------------------- */
	INT8U   Etx;

	/* ---------------------------------------------------------------------- */
	// User Define : Not Protocol (??????? ?? ??)
	INT16U	SubLength;				// Real length
	INT16U	MessageID;	
	
	INT8U	CrcOK;

	INT8U	debug_st;

}__attribute__((packed)) ST_PAUFrame;

#ifdef NEVER



typedef struct __PSUFrame{
	INT8U	Stx;						//0x02
	INT8U	Command[2];					// 1Byte or 2Byte
	INT8U	Data[PSU_BODYSIZEMAX];		
	INT8U   Etx;						//0x03
	INT8U	CheckSum;

	/* ---------------------------------------------------------------------- */
	// User Define : Not Protocol 
	INT16U	SubLength;				// Real length, command(1 or 2Byte) + Data
	INT8U	CrcOK;
	INT8U	debug_st;

}__attribute__((packed)) ST_PSUFrame;
#endif /* NEVER */



typedef struct	__ProtocolPtr{
	INT8U	stx_cnt;
	INT8U	recv_proceess_flag;
	INT8U	recv_step;
	INT16U	data_pos;
	INT8U	temp_buf[MAX_PACKET_SIZE];

	INT8U	rx_timer_check;
	INT8U	tx_timer_check;
	INT32U	rx_timer;
	INT32U	tx_timer;
	INT8U 	tx_cnt;
	INT8U   MdlInvenStatusRqstCnt;


	ST_WRCSFrame WRCSSend;
	ST_WRCSFrame WRCSRecv;

	INT8U 	SendNodeType;		  //SendNodeType  : NODE_PACKET_SERIAL_GUI, NODE_PACKET_SERIAL_DIGITAL, UDP????

	INT8U save_local;

    union
    {
        char   ip[4];
        INT32U addr ;			
    };	

	INT8U BroadCastUnit;

	INT8U WRCSTxBuff[MAX_PACKET_SIZE];

}__attribute__((packed)) ST_ProtocolPtr;



typedef struct	__AmpProtocolPtr{
	INT8U	stx_cnt;
	INT8U	recv_proceess_flag;
	INT8U	recv_step;
	INT16U	data_pos;
	INT8U	temp_buf[PAU_BODYSIZEMAX];

	INT8U	rx_timer_check;
	INT8U	tx_timer_check;
	INT32U	rx_timer;
	INT32U	tx_timer;
	INT8U 	tx_cnt;
	INT8U   MdlInvenStatusRqstCnt;

	INT8U   Index;

	ST_PAUFrame AMPSend;
	ST_PAUFrame AMPRecv;

	INT8U 	SendNodeType;		  //SendNodeType  : NODE_PACKET_SERIAL_GUI, NODE_PACKET_SERIAL_DIGITAL, UDP????

    union
    {
        char   ip[4];
        INT32U addr ;
    };	
	INT8U  RecvNodeType;	//2016-07-21


	
	INT32U InitTimer;
	INT32U InitTimerLmt;
	INT8U  InitSetFlag;
	INT8U  InitSetCnt;		//2015-05-15
	// 밑으로 추가 금지 
	
}__attribute__((packed)) ST_AmpProtocolPtr;

#ifdef NEVER

typedef struct	__PsuProtocolPtr{
	INT8U	stx_cnt;
	INT8U	recv_proceess_flag;
	INT8U	recv_step;
	INT16U	data_pos;
	INT8U	temp_buf[PSU_BODYSIZEMAX];

	INT8U	rx_timer_check;
	INT8U	tx_timer_check;
	INT32U	rx_timer;
	INT32U	tx_timer;
	INT8U 	tx_cnt;
	INT8U   MdlInvenStatusRqstCnt;

	INT8U   Index;

	INT8U   PSUSend[PSU_BODYSIZEMAX+5];		// 5: Stx, Command(1 or 2Byte), Etx, Check Sum
	INT8U   Send_debug_st;
	ST_PSUFrame PSURecv;

	INT8U 	SendNodeType;		  
    union
    {
        char   ip[4];
        INT32U addr ;
    };	

	INT32U InitTimer;
	INT32U InitTimerLmt;
	INT8U  InitSetFlag;
	INT8U  InitSetCnt;		//2015-05-15

	
}__attribute__((packed)) ST_PsuProtocolPtr;
#endif /* NEVER */

#if 1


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

	INT8U Reserved[3];
}__attribute__((packed)) ST_ModuleInformCtrl;
#endif


typedef struct __AutoResetMode
{
	INT16U AlarmTotalTimeCnt;		//120분 체크
	INT8U  AlarmModeCnt;			// Reset Count	
	
	INT16U AlarmOccuTimeCnt;			
	INT16U AlarmContinuTimeCnt;
	INT16U Alarm5MinContinuTimeCnt;				//2016-06-07
	
	INT8U  AlarmOccuCnt;
	INT8U  currAlarm;	

	INT8U  AlarmReportTimeCnt;
	INT8U  AlarmReportFlag;


	INT8U  AlarmModeEnter;						// TRUE, Recover
	INT16U NormalTimeCnt;//NormalOccuTimeCnt;	// Recover 30Min Check Time		
	INT16U NormalContinuTimeCnt;                // 30Min, Alarm Continue Cnt
	INT16U Normal5MinContinuTimeCnt;			//2016-06-07
	
	INT8U  NormalOccuCnt;						 // 30Min, Alarm Occu Cnt
	INT8U  NormalcurrAlarm;	

	INT8U  AutoResetSuppression;
} __attribute__((packed)) ST_AutoResetMode;


typedef struct __PauAutoOffMode
{
	INT16U AlarmTimeCnt;			
	INT16U AlarmSisoContinuTimeCnt;
	INT16U AlarmMimoContinuTimeCnt;
	INT8U  AlarmSisoOccuCnt;
	INT8U  AlarmMimoOccuCnt;
	
	INT16U Normal30MinTimeCnt;
	INT16U NormalSisoContinuTimeCnt;
	INT16U NormalMimoContinuTimeCnt;
	INT8U  NormalSisoOccuCnt;
	INT8U  NormalMimoOccuCnt;
	
	INT8U  AmpCtrlFlag;	
	
	INT8U  currSisoAlarm;	
	INT8U  currMimoAlarm;	

	INT8U  currSisoNormalAlarm;	
	INT8U  currMimoNormalAlarm;	

	INT8U  SisoOffFlag;
	INT8U  MimoOffFlag;

	INT8U  SisoOffStsFlag;
	INT8U  MimoOffStsFlag;
	
} __attribute__((packed)) ST_PauAutoOffMode;


typedef union __AlmFlagStr{
	INT8U Data;
	struct {
		INT8U LocUse		:1;			// 0 : UnUse, 1:Use
		INT8U AlmReasonUse	:1; 		// 0 : UnUse, 1:Use
		INT8U AlmInformUse	:1;			// 0 : UnUse, 1:Use
	};
} ST_AlmFlagStr;
	
typedef union __LocStr{
	INT8U Data[2];
	struct {
		INT8U Service	:6; 		// 0 : UnUse, 1:Use
		INT8U Type		:2;			// Remote 2

//		INT8U _2nd      :8;
		INT8U SecNum	:4;			// 0 : Sector0, 1 : Sector1, 2 : Sector2
		INT8U PortNum	:4;			// 0 : Siso, 1:Mimo
	};
} ST_LocStr;
//////////////////////////////////////////////////////////////////////////////////////
//// Compression Download
#define C_DL_NACK_CNT_MAX		50

typedef struct __C_DL_INFO {
	INT8U  FwStandbyMode[2];		// 0 yes, 1 No	
	INT8U  FwUpdateTime[5];		// Year, Month, Day, Hour, Min

	INT32U TotFWSize;
	INT16U TotFrame;
	INT16U TotCrc;
} __attribute__((packed)) ST_C_DL_INFO;

typedef struct __C_DL_FRAME_CHECKER {
	INT8U *checker;
	INT32U cnt;
	INT32U last_byte;
	INT16U last_frame_index;

	INT8U file_handling_flag;
	struct {
		INT8U mode				: 2;
		INT8U 					: 6;
		INT16U file_num;
	} __attribute__((packed)) file[2];
} __attribute__((packed)) ST_C_DL_FRAME_CHECKER;

typedef struct __C_DL_WATCHDOG {
	time_t tm;
	INT8U enable;
} __attribute__((packed)) ST_C_DL_WATCHDOG;

typedef struct __C_DL_UNZIP_STATUS {
	INT8U state;
	INT8U err;
} __attribute__((packed)) ST_C_DL_UNZIP_STATUS;

typedef struct __C_DL_FTPGet_STATUS {
	INT8U state;
	INT8U err;
	INT32U received_data;
	INT32U total_data;
} __attribute__((packed)) ST_C_DL_FTPGet_STATUS;

typedef enum __C_DL_FILE_TYPES {
	FILE_TYPE_UNKNOWN	=0,
	FILE_TYPE_RCU_BOOTSTRAP,	//2015-07-13
	FILE_TYPE_RCU_UBOOT,	//2015-07-13
	FILE_TYPE_RCU_KERNEL,
	FILE_TYPE_RCU_RFS,
	FILE_TYPE_RCU_APP,
	FILE_TYPE_DTU,
	FILE_TYPE_AMP,
	FILE_TYPE_PSU,
} C_DL_FILE_TYPES;

typedef struct __FILE_INFOMATION {
	C_DL_FILE_TYPES type;
	unsigned char mfr;
	unsigned char mod_mfr;
	unsigned char amp_type;

	size_t size;
	char file_name[FILE_NAME_SIZE_MAX];
} __attribute__((packed)) ST_File_Information;

typedef struct __FILE_LIST {
	int count;
	char dir_name[PATH_NAME_SIZE_MAX];
	ST_File_Information *file_info;
} __attribute__((packed)) ST_File_List;

#define ALRMLOG_TMPFILE_CNT_MAX		3
#define ALRMLOG_NVFILE_CNT_MAX		12		// total 60min
#define ALRMLOG_TMPFILE_DATA_MAX	300		//				150		// 2min 30sec data
#define ALRMLOG_FILE_DATA_MAX		600		//				300		// 5min data
#define ALRMLOG_FILE_EXTENSION		"log"
#define TMP_LOG_FILE_PREFIX			"LOG_TMP_"
#define TMP_LOG_FILE_NAME_FORMAT	"%s/%s%02d"
#define LOG_FILE_NAME_FORMAT		"%02d%02d%02d%02d%02d%02d"
#define LOG_SAVE_INTERVAL_TIME		500		//				1000	// In msec
#define LOG_SAVE_TO_RAM				0
#define LOG_SAVE_TO_NAND			1

#define EVRST_LOG_FILE_NAME			"rstevt.log"
#define EVCMD_LOG_FILE_EXTENSION	"logcmd"
#define EVLOG_FILE_DATA_MAX			100

#define LOG_SIZE_INC_FACTOR			9	// power factor of two

typedef struct __ALARM_LOG_INFORMATION {
	INT8U AlarmLogOnOff_Backup;
	int ignore_counter;
	int alrmlog_chunk_size;

	// Temp file
	int index;
	int data_cnt;
	int tmp_file_cnt;

	// Log File
	int file_cnt;
	char file_name[FILE_NAME_SIZE_MAX];
	int save_started;
	int remains_data_cnt;

	// Time
	struct timeval tm_begin;
	struct timeval tm_last_saved;

	// Event
	int evcmd_file_cnt;
} __attribute__((packed)) ST_Alarm_Log_Information;

/* -------------------------------------------------------------------------- */
// Functions

#if 1
//////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////
//WRCS Download
//////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////
INT8U WRCS_DownloadFunc ( ST_ProtocolPtr * nPtr, ST_Node_Packet * node_packet );
BOOL WRCS_ReceiveData( ST_ProtocolPtr * nPtr );
signed long int UpLoadExtSRAM(unsigned char *ptr, unsigned short int len, unsigned long int pcnt);
int UpLoadDataToFile(unsigned char *ptr, unsigned long len, FILE_TYPE FileType);
INT32U WRCS_DownLoadGiveupTimerSet(INT8U CheckFlag);
void WRCS_DownLoadGiveupTimerRst(void);
BOOL WRCS_DownLoadGiveupTimerChk( void );
void CpuResetBuffSet(INT8U ResetCase);
void FwUpdateModeSetFunc(INT8U UpdateMode);		//iRO Rcu
INT8U FwUpdateModeGetFunc(void);		//iRO Rcu
INT8U GetRoAmpFwState( INT8U AmpInx );
void SetRoRcuFwState(INT8U State, INT8U Percent);
INT8U GetRoRcuFwState( void );
INT8U FwApplyFunc(INT8U *RecvData, ST_ProtocolPtr *nPtr);
void RcuFwApplyCheck(void);
//////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////
#endif /* NEVER */






#if 1
//WRCS
INT16U Crc16Calc(INT8U *buf_ptr, unsigned long int len, INT16U ninit);
INT16U GenAidData(INT16U Aid, INT8U *dptr, INT8U *sptr, INT16U len);
INT8U AidParaCheckFunc(INT8U AidTypeRqst, INT8U AidTypeCheck);
//void QRO_SET_AID_ALARM(QRO_ALARM_TYPE ALMIndex, INT8U AlarmVal);
//INT8U QRO_GET_AID_ALARM(QRO_ALARM_TYPE ALMIndex);
//INT8U QRO_GET_Cause_Noti(QRO_ALARM_TYPE ALMIndex, INT8U BattExtAmpOnOffBpVal, INT8U AmdStandbyAmpOnOffBpVal, INT8U MimoStandbyModeCheck);
void GenBodyFrame(INT8U id0, INT8U id1, INT8U id2, INT8U *Data, INT16U nCnt, INT8U Comm, ST_ProtocolPtr * nPtr, INT8U BodyNo, INT8U NodeType);
INT32U WRCS_ProtocolCheck( INT16U Len, INT8U* Buff, ST_ProtocolPtr * nPtr );
INT8U WRCS_WhatRxComm(ST_WRCSFrame * nPtr);
void WRCS_ProDataAckTx(ST_ProtocolPtr * nPtr);
int WRCS_ProtocolRxTimeOutCheck( ST_ProtocolPtr * ptr, INT32U target_time );
//INT16U 	GenRepAidQMROSts(INT8U AidType, NODE_PACKET_TYPE NodeType, INT8U ID0, INT8U ID1, INT8U ID2, INT8U Comm, INT8U *dptr, ST_ProtocolPtr * ptr);
INT16U 	GenRepAidQMROHiddenSts(NODE_PACKET_TYPE NodeType, INT8U ID0, INT8U ID1, INT8U ID2, INT8U Comm, INT8U *dptr, ST_ProtocolPtr * ptr);
//INT8U AddOnROSetCtrlData(INT16U AID_Command, INT8U *AID_Value, INT8U Length, INT8U tptr, ST_ProtocolPtr *nPtr, ST_Node_Packet * node_packet);
//INT16U GenRepAidStatsSts(INT8U *dptr, ST_StatsStsStr *Sts, ST_ProtocolPtr *nPtr);
INT8U IROSetCtrlData(INT8U Comm, INT16U AID_Command, INT8U *AID_Value, INT8U Length, INT8U tptr, ST_ProtocolPtr *nPtr, ST_Node_Packet * node_packet);		//2017-07-03 Hidden Ctrl
//INT8U SubIDToIpInformation(ST_SubIDStr *SysSubID, ST_SubIDStr *ID, INT8U *DstIp, INT8U CommType);
INT8U AnalyzeAidData(ST_ProtocolPtr *nPtr, ST_Node_Packet * node_packet , INT8U Ctrl);

//2015-07-13
void WRCS_UBOOT_ZIP_RCU_File_Check (void);
int get_Uboot_dir_name (char *dir_name);
int get_Uboot_file_list_indir (ST_File_List *list);
void WRCS_UBOOT_ZIP_RCU_File_Check (void);
void WRCS_UBOOT_ZIP_RCU_Update (void);
int UBOOT_ZIP_Remove_File_Tag (char* path, char* file_name);

//AMP
INT32U AMP_ProtocolCheck( INT16U Len, INT8U* Buff, ST_AmpProtocolPtr * nPtr );
INT8U AMP_WhatRxComm(ST_PAUFrame *nPtr);
int AMP_ProtocolRxTimeOutCheck( ST_AmpProtocolPtr * nPtr, INT32U target_time );
void AMP_ProDataAckTx( INT8U DstID, INT8U SrcID, INT8U *Data, INT16U nCnt, INT8U Comm, ST_AmpProtocolPtr * nPtr);

//Wrcs Download
INT8U WRCS_DownloadFunc ( ST_ProtocolPtr * nPtr, ST_Node_Packet * node_packet );
BOOL WRCS_ReceiveData( ST_ProtocolPtr * nPtr );
signed long int UpLoadExtSRAM(unsigned char *ptr, unsigned short int len, unsigned long int pcnt);
int UpLoadDataToFile(unsigned char *ptr, unsigned long len, FILE_TYPE FileType);

INT8U WRCS_C_DownloadFunc ( ST_ProtocolPtr * nPtr, ST_Node_Packet * node_packet );
void WRCS_C_DL_Routine (void);
void WRCS_C_DL_Set_Download_State (INT8U state);
void WRCS_C_DL_DTU_Update (void);
//int C_DL_Remove_File_Tag (char *, char *);
int C_DL_Remove_File_Tag (char* path, ST_File_Information* file_info);
void WRCS_C_DL_Initialize (void);

//char *get_dir_name_by_amp_type(AMP_INDEX);
int get_dir_name (int, int, int, int, char *);
int get_file_list_indir (ST_File_List *);


#if 0
NODE_PACKET_TYPE WRCS_DownLoadGiveupTimerSet(NODE_PACKET_TYPE dnFlag);
NODE_PACKET_TYPE WRCS_DownLoadGiveupTimerRst(NODE_PACKET_TYPE dnFlag);
BOOL WRCS_DownLoadGiveupTimerChk(NODE_PACKET_TYPE dnFlag);
#endif

void AMP_Send_Check( INT8U AmpInx );
void AMP_Recv_Check( INT8U AmpInx );
INT8U AmpProtocolComCheck(ST_AmpProtocolPtr * nPtr);
void PauResetInitSetVal(INT8U Index, INT8U AmpOnFlag);
INT8U PauCtrlSendCheck(ST_AmpProtocolPtr * nPtr);
void AmpResetInitSet(INT8U Index, INT8U AmpOnFlag);
INT8U PAUInfoDataCopy(ST_AmpProtocolPtr * nPtr);
INT8U AmpManufactureAIDChange(INT8U SrcData);
INT8U PAUDataCopy(ST_AmpProtocolPtr * nPtr);

INT32U IsItPauSent(INT8U AmpInx);
void IncPauSendCnt(INT8U AmpInx);
void DecPauSendCnt(INT8U AmpInx);
void PauLinkFailCheck(INT8U AmpInx);
void PauLinkFailRst(INT8U AmpInx, INT8U recvID);
void AmpAlarmClearCheck(INT8U AmpInx);
INT8U AmpUseFlagReturnFunc(INT8U AmpInx);
INT8U PayloadAmpUseFlagReturnFunc(INT8U PayLoadInx);

void DigitalBD_SD_Clear(void);

//void _0dot1dBToIntegerdotDecimal(INT8U *SrcData, INT8U *DstData);
//void IntegerdotDecimalTo_0dot1dB(INT8U *SrcData, INT8U *DstData);
INT8U RetOffCause(INT8U OffCause);
void CwOnOffCtrl(void);
void de_CONV_PAU_ProDataAckTx(ST_PAUFrame * Recv, INT8U com, INT8U send_node_index );

int SetDirection(SET_DIRECTION Index, NODE_PACKET_TYPE NodePacket, INT8U ReturnFlag);
void CwOn3MinCheck(void);

void ETHCommBroadcastCwOffTransmitData(void);

INT16S RvsDigInPwrCal(INT8S *Pwr);
void SysSubid_Vaild_Check(ST_SubIDStr * SrcID);


INT8U  TimerRegist ( INT8U TimeId, INT32U TimeCnt);
INT32U TimeRemainCheck(INT8U TimeId);
INT8U  TimeOverCheck ( INT8U TimeId );
INT8U  TimerCancel ( INT16U TimeId );
INT8U TimerAlive ( INT8U TimeId);

//DOWNLOAD
void WRCS_C_DL_Decompress_FILE (void);
void WRCS_C_DL_FTP_Server_Open (void);
void WRCS_C_DL_RCU_Update (void);
void WRCS_C_DL_RCU_File_Check (void);
INT8U WRCS_DL_RCUZIP_File_Check (void);

void WRCS_C_DL_WDT_Init (ST_C_DL_WATCHDOG *, INT8U);
void WRCS_C_DL_WDT_Set_Alive (ST_C_DL_WATCHDOG *);
INT8U WRCS_C_DL_WDT_Is_Timed_Out (ST_C_DL_WATCHDOG *);
int WRCS_C_DL_WDT_Is_Enabled (ST_C_DL_WATCHDOG *);

INT8U CwFreqUpdate(INT8U AmpIndex, INT8U *AmpCwFreq);


INT16U GenModuleAutoInformSts(INT8U EepromReadFlag, INT8U *dptr);
void Inform_CtrlDataCopy(ST_ModuleInformCtrl *mptr);
void Inform_PSUCtrlDataCopy(INT8U PsuType, ST_ModuleInformCtrl *mptr, INT8U WriteFlag);


void DigitalBoardAlarmShutDownCheck(void);
void PDAlarmShutDownCheck(void);
//////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////
//Self AMP Download
//////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////
void Self_DL_AMPImageSendDownLoadFunc(INT8U AmpType);
void Self_DL_AMPImageDnFrameStartSend(INT8U AmpType);
void Self_DL_AmpImageDnConFirmSend(INT8U AmpType);
void Self_DL_AmpImageDnDataSend(INT8U AmpType);
void Self_DL_AmpImageDnEndSend(INT8U AmpType);
int Self_DL_FileFind(INT8U DLType, char *retfileName);
int Get_File_Size(char *Path);

INT8U C_DL_Get_FwUpdateTime ( void );
void C_DL_Save_FwUpdateTime (void);
void Self_DL_AMPDownLoadStart(INT8U AmpType);
//////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////
//Self AMP Download
//////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////
void Self_DL_DTUImageSendDownLoadFunc(INT8U dtu_type);
void Self_DL_DTUImageDnFrameStartSend(INT8U dtu_type);
void Self_DL_DTUImageDnConFirmSend(INT8U dtu_type);
void Self_DL_DTUImageDnDataSend(INT8U dtu_type);
void Self_DL_DTUImageDnEndSend(INT8U dtu_type);
void Self_DL_DTUDownLoadStart(INT8U dtu_type);
//////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////

INT8U DebugCheckFunc(INT8U Debug2nd, INT8U Debug3th);
char * Node_type_str( INT8U NodeType );
char * QMHSInstall_str( INT8U Type );




INT8U GUI_Status_Update(INT16U AID_Command, INT8U *AID_Value, INT8U Length, INT8U Ctrl);

void AmpUnUseCheckFunc( INT8U AmpInx );

void CpuResetBuffSet(INT8U ResetCase);

extern unsigned char ODUCommTransmitData(INT8U *Data, INT16U nCnt, INT8U Comm, ST_ProtocolPtr *nPtr);	
extern void ODU_Status_Update(INT16U AID_Command, INT8U *AID_Value, INT8U Length, INT8U Ctrl, INT8U DtuType, int NodeType);

extern void FwdOutCalPwrCheck(INT8U AmpIndex);

extern void DpdFbBufferClear(INT8U AmpIndex, INT8U AttPairOnCtrlFlag);
extern void DpdErrBufferClear(INT8U AmpIndex);

extern void DpdFbAlarmSet(INT8U AmpIndex, INT8U AlarmData);
extern void DpdErrAlarmSet(INT8U AmpIndex, INT8U AlarmData);

extern void RvsDigPwrPayloadOffBufferClear(INT8U Path);
extern void PauAutoOffBufferClear(INT8U Path, INT8U SisoPath);

void get_ro_cascade_delay_from_console (void);


INT8U IPCompare(const char *SrcIP, const char *CompareIP);
void VswrCalFun(INT8U *AmpPwr, INT8U *ReturnLoss, INT8U *Vswr);	//2015-07-13



void LocalCtrlFunc(void);

//void FwUpdateModeSetFunc(INT8U MdlInx, INT8U UpdateMode);

INT8U GetRoAmpFwState( INT8U AmpInx );
void SetRoRcuFwState(INT8U State, INT8U Percent);
INT8U GetRoRcuFwState( void );
INT8U FwApplyFunc(INT8U *RecvData, ST_ProtocolPtr *nPtr);
INT8U AidCFnCStsCheck( void );
INT8U AidCFCStsCheck( void );
INT8U MemCompare(char * SrcData, char * ComData, INT8U Len, INT8U OldData);

INT8U WrcsDlCmdToAmpDlCmd(INT8U Cmd);
INT8U AmpDlCmdToWrcsDlCmd(INT8U Cmd);
void AmpResetRspsSet(INT8U AmpInx);
INT8U SpuriousAmpUseFlagReturnFunc(INT8U AmpUseInx);	//2016-05-30

INT8U AmpPwrLimitAlarmCheck(INT8U *FwrPwr, INT8U *LmtVal, INT8U AlarmVal, INT8U UpperLvlChk);		//2016-06-14 	Upper Alarm






///2016-07-13

//Consolde Debug
void get_debug_options_from_console (void);


//Download Timer
INT32U WRCS_DownLoadGiveupTimerSet(INT8U CheckFlag);
void WRCS_DownLoadGiveupTimerRst(void);
BOOL WRCS_DownLoadGiveupTimerChk( void );


#if 1
//////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////
// ETC
//////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////
INT8U BattExtensionModeEnterCheck(void);
INT8U AmpStandbyModeEnterCheck(void);
INT8U MimoStandbyModeEnterCheck(INT8U AmpInx);	//2020-04-16 20pncr
//////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////
#endif /* NEVER */



////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////
//ODU
////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////
void BipBufferClear(void);
////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////
#endif /* NEVER */


#if 1

#if 1
////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////
// CRC
////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////
INT16U Crc16Calc(INT8U *buf_ptr, unsigned long int len, INT16U ninit);
INT8U CheckSum(INT8U *buf_ptr, unsigned long int len);
////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////
#endif /* NEVER */

#if 1
////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////
// STATUS, Control Make
////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////
//INT16U GenAidData(INT16U Aid, INT8U *dptr, INT8U *sptr, INT16U len);
//INT8U AidParaCheckFunc(INT8U AidTypeRqst, INT8U AidTypeCheck);
extern void FwdOutLmtMask(INT8U *SrcData);
extern void AttnUserCtrlBufferClear(INT8U AmpInx, INT8U AttnVal);
//void CwOnOffUserCtrl(INT8U AmpInx, INT8U Comm, INT8U Val);
extern INT16U GenRepAidIRoSts(INT8U AidType, NODE_PACKET_TYPE NodeType, INT8U ID0, INT8U ID1, INT8U ID2, INT8U Comm, INT8U *dptr, ST_ProtocolPtr * ptr);
extern INT16U GenRepAidIRoHiddenSts(NODE_PACKET_TYPE NodeType, INT8U ID0, INT8U ID1, INT8U ID2, INT8U Comm, INT8U *dptr, ST_ProtocolPtr * ptr);
//INT8U IROSetCtrlData(INT16U AID_Command, INT8U *AID_Value, INT8U Length, INT8U tptr, ST_ProtocolPtr *nPtr, ST_Node_Packet * node_packet);
////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////
#endif /* NEVER */

#if 1
////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////
// WRCS Protocol
////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////
//void GenBodyFrame(INT8U id0, INT8U id1, INT8U id2, INT8U *Data, INT16U nCnt, INT8U Comm, ST_ProtocolPtr * nPtr, INT8U BodyNo, INT8U NodeType);
//INT32U WRCS_ProtocolCheck( INT16U Len, INT8U* Buff, ST_ProtocolPtr * nPtr );
//INT8U WRCS_WhatRxComm(ST_WRCSFrame * nPtr);
//int WRCS_ProtocolRxTimeOutCheck( ST_ProtocolPtr * nPtr, INT32U target_time );
//void WRCS_ProDataAckTx(ST_ProtocolPtr * nPtr);	
extern void RcodeSetFunc(INT8U IntInfor, INT8U PacketDst, INT8U Fix, ST_ProtocolPtr *nPtr);
extern void MdlCtrlWaitFunc(INT32U *RxTimeOutVal, INT8U *CtrlFlag, INT16U Timer);
extern void MdlCtrlRspsCheck(void);
extern void AllMdlCtrlWaitFunc(void);
//INT8U AnalyzeAidData(ST_ProtocolPtr *nPtr, ST_Node_Packet * node_packet , INT8U Ctrl);
//int SetDirection(SET_DIRECTION Index, NODE_PACKET_TYPE NodePacket, INT8U ReturnFlag);
////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////
#endif /* NEVER */

#if 0
////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////
// PSU Protocol
////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////
INT8U PSU_Cmd_Length_Check(INT8U Command);
INT32U PSU_ProtocolCheck( INT16U Len, INT8U* Buff, ST_PsuProtocolPtr * nPtr );
INT16U PSU_WhatRxComm(ST_PSUFrame *nPtr);
int PSU_ProtocolRxTimeOutCheck( ST_PsuProtocolPtr * nPtr, INT32U target_time );
void PSU_ProDataAckTx( INT8U *Data, INT16U nCnt, INT16U Comm, ST_PsuProtocolPtr * nPtr);
//////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////
#endif

#if 1
///////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////
// AMP Protocol
///////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////
INT32U AMP_ProtocolCheck( INT16U Len, INT8U* Buff, ST_AmpProtocolPtr * nPtr );
INT8U AMP_WhatRxComm(ST_PAUFrame *nPtr);
int AMP_ProtocolRxTimeOutCheck( ST_AmpProtocolPtr * nPtr, INT32U target_time );
void AMP_ProDataAckTx( INT8U DstID, INT8U SrcID, INT8U *Data, INT16U nCnt, INT8U Comm, ST_AmpProtocolPtr * nPtr);
void PauResetInitSetVal(INT8U Index, INT8U AmpOnFlag);		//AmpOnFlag : TRUE(User Control), FALSE(Link Fail Reset Control)
INT8U WrcsDlCmdToAmpDlCmd(INT8U Cmd);
INT8U AmpDlCmdToWrcsDlCmd(INT8U Cmd);
void AmpUnUseCheckFunc( INT8U AmpInx );
void AMP_Send_Check( INT8U AmpInx );
void AMP_Recv_Check( INT8U AmpInx );
void AmpResetRspsSet(INT8U AmpInx);
INT8U AmpProtocolComCheck(ST_AmpProtocolPtr * nPtr);
void de_CONV_PAU_ProDataAckTx(ST_PAUFrame * Recv, INT8U com, INT8U send_node_index );
INT32U IsItPauSent(INT8U AmpIndex);
void IncPauSendCnt(INT8U AmpIndex);
void DecPauSendCnt(INT8U AmpIndex);
INT8U PauCtrlSendCheck(ST_AmpProtocolPtr * nPtr);
void AmpResetInitSet(INT8U Index, INT8U AmpOnFlag);
INT8U PAUInfoDataCopy(ST_AmpProtocolPtr * nPtr);
INT8U AmpManufactureAIDChange(INT8U SrcData);
INT8U CwFreqUpdate(INT8U AmpIndex, INT8U *AmpCwFreq);
void FwdOutPwrCheck(INT8U *AmpSrc, INT8U *AmpPwrDst, INT8U AlmVal);
void AmpTempCheck(INT8U *AmpSrc, INT8U AmpInx);
INT8S RxPwrOffsetCheck(INT8U *AmpSrc);
INT8U PAUDataCopy(ST_AmpProtocolPtr * nPtr);
void PauLinkFailCheck(INT8U AmpInx);
void PauLinkFailRst(INT8U AmpInx, INT8U recvID);
void AmpAlarmClearCheck(INT8U AmpInx);
INT8U PayloadAmpUseFlagReturnFunc(INT8U PayLoadInx);
INT8U AmpUseFlagReturnFunc(INT8U AmpInx);
void _0dot1dBToIntegerdotDecimal(INT8U *SrcData, INT8U *DstData);
void IntegerdotDecimalTo_0dot1dB(INT8U *SrcData, INT8U *DstData);
INT16S RvsDigInPwrCal(INT8S *Pwr);
INT8U RetOffCause(INT8U OffCause);
void FwdOutCalPwrCheck(INT8U AmpIndex);
void FwdOut2_1GPwrCal(INT8S *AmpRealPower, INT16S DigPwr1, INT16S DigPwr2, INT8S *CalPwr1, INT8S *CalPwr2, INT8U AmpOnOff, INT8U USE1, INT8U USE2, INT8U Att_3G, INT8U Att_Lte21, INT8U SisoPath);					
void FwdOut2G_0_8GPwrCal(INT8S *AmpRealPower, INT16S DigPwr1, INT16S DigPwr2, INT8S *CalPwr1, INT8S *CalPwr2, INT8U AmpOnOff, INT8U USE1, INT8U USE2, INT8U Att_2G, INT8U Att_Lte08);					
void FwdOut2_6GPwrCal(INT8S *AmpRealPower, INT16S DigPwr1, INT16S DigPwr2, INT8S *CalPwr1, INT8S *CalPwr2, INT8U AmpOnOff, INT8U USE, INT8U Att_Lte26_20M, INT8U Att_Lte26_10M, INT8U SisoPath);		//2018-08-06 Payload Off Power Cal					

///////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////
#endif /* NEVER */

#if 1
////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////
//ID, IP Calculation
////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////
extern INT8U AmhsConnectionRo(ST_SubIDStr *ID);
//INT8U AmhsFistSubIDValidCheck(INT8U ID);
extern INT8U AmhsSubIDValidCheck(ST_SubIDStr *ID);
//void SysSubid_Vaild_Check(ST_SubIDStr * SrcID);
extern INT8U iShsConnectCheck(ST_SubIDStr * SrcID);
extern INT8U SubIDToBroadcastIpInformation(ST_SubIDStr *ID);
extern void SubIDToOwnIpMacInformation(ST_SubIDStr *ID, INT8U DtuIpChk);
extern INT8U SubIDToIpInformation(ST_SubIDStr *ID, INT8U *DstIp, INT8U CommType, NODE_PACKET_TYPE *SendNodeType);	//Sys ID로 IP 정보 변경.
extern INT8U SubIDToEtcUnitIpInformation(ST_SubIDStr *ID, INT8U CommType, NODE_PACKET_TYPE *SendNodeType);
extern void TopNodeRptCheck(INT8U *DstIp, INT8U *DstNodeType);
////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////
#endif /* NEVER */

#if 0
//////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////
// Timer
//////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////
void TimerInit(void);
INT8U TimerAlive ( INT8U TimeId);
INT8U TimerRegist ( INT8U TimeId, INT32U TimeCnt);
INT8U TimeOverCheck ( INT8U TimeId );
INT8U TimerCancel ( INT16U TimeId );
//////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////
#endif /* NEVER */

#if 1
//////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////
// DEBUG
//////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////
//INT8U DebugCheckFunc(INT8U Debug3th, INT8U Debug2nd);
extern char * Node_type_str( INT8U NodeType );
//char * QMHSInstall_str( INT8U Type );
extern char * Delay_Node_Path_str( int NodeType );
extern char * Delay_Node_Type_str( int NodeType );
extern char * Path_Type_str( int PathType );
extern char * Bip_Inx_str( int BipInx );
extern char * Sim_Inx_str( int SimInx );
extern char * Sim_Stat_Inx_str( int SimInx );
extern char * BattInsert_Inx_str( int Inx );
extern char * Use_str( int Inx );
extern char * OnOff_str( int Inx );
//////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////
#endif /* NEVER */

#if 1
////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////
//TABLE
////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////
extern INT8U TableInxCheck(INT8U TblInx);
//////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////
#endif /* NEVER */
#if 0
////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////
//ODU
////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////
void BipBufferClear(void);
////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////
#endif /* NEVER */

#if 0
//////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////
// ETC
//////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////
INT8U BattExtensionModeEnterCheck(void);
INT8U AmpStandbyModeEnterCheck(void);
INT8U MimoStandbyModeEnterCheck(INT8U AmpInx);		//2020-04-16 20pncr
//////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////
#endif /* NEVER */

#if 1
////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////
//Wave Graph
////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////
extern INT8U WrcsWaveTypeToDigitalWaveType(INT8U TypeIndex, INT8U *DigWaveIndex);
extern INT8U DigitalWaveTypeToWrcsWaveType(INT8U TypeIndex, INT8U *WrcsWaveIndex);
extern INT8U WaveGraphQRORqst(INT8U TypeIndex);
////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////
#endif /* NEVER */

#if 1
/////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////
// Alarm Log
/////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////
extern INT8U Is_Alarm_Status_Changed (void);
extern int Generate_Init_File (int , int);
extern int AlarmLog_Make_Data (ST_WRCSFrame *);
extern int AlarmLog_AppendData2File (char *, int , int);
extern int check_time (struct timeval *, unsigned int);
extern int get_oldest_file_name (char *, char *);
extern int get_number_of_files_indir (char *);
//int make_reset_evnet_log_header (char *);
//int append_reset_event_log (char *);
//int check_reset_event_log (char *);
extern void make_reset_event_log (void);
//int EvcmdLog_AppendData2File (ST_WRCSFrame *);
extern void make_command_event_log (ST_WRCSFrame *);
extern void clear_alarm_log (void);
/////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////
#endif /* NEVER */


#if 1
////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////
//Statistics
////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////
extern void StatsInit(void);
extern void SimStatsInit(void);
extern void SimStatsFunc(void);
#ifdef NEVER
INT8U StatsDebugCheck(INT8U DebugNum);
void StatsFunc(void);
void CumulativeAvgFunc(INT8U Type, void *SrcValue, void *StatsAvgValue, void *StatsMaxValue, void *StatsMinValue, float *Average, INT8U DebugOn, char *TypeStr);

void* CreateMemory(int size);
INT8U DeleteMemory(void *ptr);	
void DequeInit(Deque * pdeq);
int DQIsEmpty(Deque * pdeq);
INT8U DQAddFirst(Deque * pdeq, ST_StatsStsStr *data);
INT8U DQAddLast(Deque * pdeq, ST_StatsStsStr *data);
ST_StatsStsStr *DQRemoveFirst(Deque * pdeq);
ST_StatsStsStr *DQRemoveLast(Deque * pdeq);
ST_StatsStsStr *DQGetFirst(Deque * pdeq);
ST_StatsStsStr *DQGetLast(Deque * pdeq);
#endif /* NEVER */
////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////
#endif /* NEVER */
#endif /* NEVER */

#if 1
////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////
// CW
////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////
//void CwOnOffCtrl(void);
//void CwOn3MinCheck(void);
extern void CWAllOff(void);
extern void CWAllOn(INT8U AnotherPath_Use, INT8U Band2_6G_20M_Use);	
//void ETHCommBroadcastCwOffTransmitData(void);
////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////
#endif /* NEVER */

#if 1
////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////
// TREE
////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////
//INT8U iMhsiRoBranchUnitInformation(INT8U BrID);
//void iMhsiRoBranchUnitSet(INT8U BrID, INT8U UnitType);
extern void IRoTreeUpDate(void);
////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////
#endif /* NEVER */

#if 1
///////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////
// Delay
///////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////
extern void AutoDelaySetValInit(void);
///////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////
#endif /* NEVER */

#if 1
////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////
// UDA Reset
////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////
//INT8U TreeOwnLinkFailCheck(void);
//INT8U DonorAllLinkFailCheck(void);
extern void AutoResetbufferInit(ST_AutoResetMode *Sts, INT8U CurrAlarmVal);
extern void AutoResetDigitalBDResetCtrl(void);
extern void AutoResetDigitalBDResetCheck(INT8U Index, ST_AutoResetMode *Sts);
extern void AutoResetFuncCheck(INT8U Index, ST_AutoResetMode *Sts);
////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////
#endif /* NEVER */

#if 1
////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////
//Topology
////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////
//INT8U AmhsTopNodeRpt(void);
extern void BroadCastTopologyFunc(ST_ProtocolPtr * nPtr);
extern void GuiRspsTopologyFunc(void);
extern void TopologyInstallUpdate(void);
////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////
#endif /* NEVER */

#if 1
////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////
//BarCode
////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////
extern void BarCodeRspsFunc(INT8U *BarCodeData, INT16U *DstBarCodeLen);
////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////
#endif /* NEVER */


/////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////
//libsystem.c
/////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////
extern void AdcReadFunc(void);
extern void VfdInsertCheck(void);
extern void RunLedDisplay(void);
extern void KeyBuzInit (void);
extern signed char KeyDetecting (void);

extern void KeyBuzInit (void);
extern signed char KeyDetecting(void);
extern INT8U IsKey5Pushed(INT8U DataNum);
extern INT8U ReadKey5Buffer(void);
extern void Key5BufferClear(void);

extern void SimKeyBuzInit (void);
extern signed char SimKeyDetecting(void);
extern INT8U SimIsKey5Pushed(INT8U DataNum);
extern INT8U SimReadKey5Buffer(void);
extern void SimKey5BufferClear(void);
/////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////

/////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////
//libvfd.c
/////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////
extern void LcdInit(INT32U bAddr, INT16U _A0, INT16U _Sel, INT8U LineSize, INT8U LineMax, INT8U swtime, char *init);
extern void LcdWriting(void);
/////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////

/////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////
//odu.c 
/////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////
extern INT8U EthernetInitSet( INT8U* IpAddr, INT8U* Mac );
extern void BipUpDate(void);
/////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////

/////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////
//alarm.c 
/////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////
extern INT8U EthernetInitSet( INT8U* IpAddr, INT8U* Mac );
extern INT8U INIT_QRO_ID_SET(INT8U *Step);
extern INT8U QRO_ID_SET(INT8U *Step);
extern INT8U Pd_Dig_Alm_Check(void);
extern char * Amp_str( INT8U AmpInx );
extern INT8U HighLimitCheck(INT16S DetLvl,INT16S LimitLvl,INT16S Offset, INT8U CurrentAlarm);
extern INT8U LowLimitCheck(INT16S DetLvl,INT16S LimitLvl,INT16S Offset, INT8U CurrentAlarm);
extern void  AmpResetBufferClear(INT8U AmpInx);		//2016-08-29
extern void  AmpOnOffBufferClear(INT8U AmpInx, INT8U AmpOnOff);		//2016-08-29
extern INT8U SimTreeOwnUnUseCheck(INT8U RoID);
extern INT8U SimTreeOwnUnUseCtrl(ST_ProtocolPtr *nPtr);
extern void TypeMissMatchCheck(void);	//2017-04-24 TypeMissmatch
/////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////

/////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////
//agent_interface.c
/////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////
extern void System_Init( INT8U CheckFlag );
/////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////

/////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////
//gui.c
/////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////
extern void StsCheckConnectionSet( INT8U VfdControl );
/////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////

/////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////
//system.c
/////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////
extern INT8U GetiRoRcuType(void);
extern void FanRpmConverter(INT8U *GuiRpmVal, INT8U *ConFanRpm);

//2021-09-24	//2021-03-23	INT8U Amp80CTempCheck(INT8U PathType);
INT8U AmpCTempCheck(INT8U PathType, INT8S LmtTemp);	//2021-09-24	//2021-03-23
void FanAlmPayLoadOffBufferClear(INT8U PathType);
void FanAlmPayLoadOffCtrlFunc(INT8U PathType, INT8U *Step);

extern void DelayAutoSetFunc(INT8U SimResultChk);

INT8U Get_LocalAlarm_SD(INT8U AmpInx);
void LocalAlarm_SD_Clear(INT8U AmpInx);
void LocalAlarmShutDownCheck(INT8U AmpInx);

INT8U Get_DeviceFailAlarm_SD(INT8U AmpInx);			//2017-03-08
void DeviceFailAlarm_SD_Clear(INT8U AmpInx);		//2017-03-08	
void DeviceFailAlarmShutDownCheck(INT8U AmpInx);	//2017-03-08
/////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////

/////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////
//upnode.c
/////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////
extern void NodeTreeUpdate(ST_WRCSFrame * Recv);
/////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////

/////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////
//psu.c
/////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////
extern void PsuFanCtrlCheck(void);
////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////


#if 1	//2018-05-29 2018 PNCR	//2018-01-19
////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////
//Table
////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////
INT8U Response_Table(ST_ProtocolPtr *nPtr);
////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////
#endif

INT8U CompAttnConvData(INT8S Attn1, INT8S Attn2, INT8S Attn3, INT8S MaxAttn);	//2019-05-26 AMP,Mimo Standby mode	

extern INT8U Get_AmpStandbyModeStep(void);		//2020-04-16 20pncr
extern INT8U Get_MimoStandbyModeStep(INT8U Path);		//2022-03-14 
void CellSleepModeBufferClear(INT8U AmpInx);		//2020-06-05 20pncr	
INT8U Get_CellSleepModeStep(INT8U AmpInx);		//2020-06-05 20pncr	

//2020-09-24
extern INT8U AmpEepRomRead(INT16U EepromInx);


extern INT8U NewDtuVersion(void); //2021-09-24 : 10-15

#endif //_PROTOCOL_H_
