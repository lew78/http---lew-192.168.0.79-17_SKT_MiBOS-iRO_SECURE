#include "common_header.h"
#include "agent_define.h"
#include "agent_common_header.h"
#include "agent.h"
#include "libprotocol.h"
#include "math.h"

/*////////////////////////////////////////////////////////////////////////////*/
/*////////////////////////////////////////////////////////////////////////////*/
/*////////////////////////////////////////////////////////////////////////////*/
/* -------------------------------------------------------------------------- */
/* Definition                                                                 */
#define LOCAL_AGENT_NAME  "LIBProtocol"
#define D_ITEM            D_LIB_PROTOCOL

/* -------------------------------------------------------------------------- */
// Local Function Define
static int Local_Start( ST_QUEUE **);
static int Local_Stop( void );

/* -------------------------------------------------------------------------- */
// External Function Define
int LIBProtocol_Setup( ST_QUEUE ** ppQueue)
{
	return Local_Start( ppQueue );
}

int LIBProtocol_Release( void )
{
	return Local_Stop( );
}

/* -------------------------------------------------------------------------- */
/* Debug                                                                      */
#define D_COM_CK   ( D_ITEM | D2_DEBUG | D1_L0     )
#define D_STS_UP   ( D_ITEM | D2_DEBUG | D1_L1     )
#define D_ANL_ID   ( D_ITEM | D2_DEBUG | D1_L2     )
#define D_TH_CK    ( D_ITEM | D2_DEBUG | D1_L3     )
#define D_SET_CTRL ( D_ITEM | D2_DEBUG | D1_L4     )
#define D_PRO_CK   ( D_ITEM | D2_DEBUG | D1_L5     )
#define D_DN_CK    ( D_ITEM | D2_DEBUG | D1_L6     )
#define D_POLL     ( D_ITEM | D2_DEBUG | D1_L7     )
#define D_TH_ALIVE ( D_ITEM | D2_DEBUG | D1_L13    )
#define D_TH       ( D_ITEM | D2_DEBUG | D1_THREAD )
#define D_INFO     ( D_ITEM | D2_INFO )
#define D_ERR      ( D_ITEM | D2_ERR  )
////////////////////////////////////////////////////////////////////////////////
////////////////////////////////////////////////////////////////////////////////
////////////////////////////////////////////////////////////////////////////////

////////////////////////////////////////////////////////////////////////////////
// Local variables
// Queue
static ST_QUEUE * s_pQueue = NULL;

/* -------------------------------------------------------------------------- */
// Internal Functions
/* -------------------------------------------------------------------------- */
static int Release( void )
{
	int nReturn = ERR_FAIL;

	nReturn = ERR_SUCCESS;

	return nReturn;
}

static int Init( ST_QUEUE ** ppQueue )
{
	int nReturn = ERR_FAIL;	
	
	// 1. Queue : Mandatory
	{
		if ( NULL == ppQueue || NULL == *ppQueue )
			goto __error_1;
		s_pQueue = *ppQueue;
	}
	
	nReturn = ERR_SUCCESS;

__finally:
	return nReturn;

__error_1:
    fw_dbgf( D_ERR, "%s: Queue is NULL. \n", LOCAL_AGENT_NAME );		//semgrep		fw_dbgf( D_ERR, LOCAL_AGENT_NAME ": " "Queue is NULL. \n" );
    Release();
    goto __finally;
}

/* -------------------------------------------------------------------------- */
/* External Functions                                                         */
/* -------------------------------------------------------------------------- */
int Local_Start( ST_QUEUE ** ppQueue )
{
    int nReturn = ERR_FAIL;

    // Init
    if ( ERR_FAIL == Init( ppQueue ) )
        goto __error_1;

    nReturn = ERR_SUCCESS;

__finally:
    return nReturn;

__error_1:
    fw_dbgf( D_ERR, "%s: Init Error. \n", LOCAL_AGENT_NAME );
    goto __finally;
}

int Local_Stop( void )
{
    int nReturn = ERR_FAIL;
    
    if ( ERR_FAIL == ( nReturn = Release() ) )
        goto __error_1;

    nReturn = ERR_SUCCESS;

__finally:
    return nReturn;

__error_1:
    fw_dbgf( D_ERR, "%s: Failed to call the Release()\n", LOCAL_AGENT_NAME );
    goto __finally;
}

/*////////////////////////////////////////////////////////////////////////////*/
/*////////////////////////////////////////////////////////////////////////////*/
/* -------------------------------------------------------------------------- */
/* Implement                                                                  */
/* -------------------------------------------------------------------------- */
/*////////////////////////////////////////////////////////////////////////////*/
/*////////////////////////////////////////////////////////////////////////////*/

/* -------------------------------------------------------------------------- */
/* External Variables Definition                                              */



/* -------------------------------------------------------------------------- */
/* Local Variables Definition                                                 */
//#define WRCS_ProtocolCheck_DEBUG_USE



/* -------------------------------------------------------------------------- */
/* Local Functions Pre-Definition                                             */
//2016-07-14	static INT8U WRCSTxBuff[MAX_PACKET_SIZE];

const unsigned short Crc_tbl[256] =
{ 	0x0000, 0x1021, 0x2042, 0x3063, 0x4084, 0x50a5, 0x60c6, 0x70e7,
	0x8108, 0x9129, 0xa14a, 0xb16b, 0xc18c, 0xd1ad, 0xe1ce, 0xf1ef,
	0x1231, 0x0210, 0x3273, 0x2252, 0x52b5, 0x4294, 0x72f7, 0x62d6,
	0x9339, 0x8318, 0xb37b, 0xa35a, 0xd3bd, 0xc39c, 0xf3ff, 0xe3de,
	0x2462, 0x3443, 0x0420, 0x1401, 0x64e6, 0x74c7, 0x44a4, 0x5485,
	0xa56a, 0xb54b, 0x8528, 0x9509, 0xe5ee, 0xf5cf, 0xc5ac, 0xd58d,
	0x3653, 0x2672, 0x1611, 0x0630, 0x76d7, 0x66f6, 0x5695, 0x46b4,
	0xb75b, 0xa77a, 0x9719, 0x8738, 0xf7df, 0xe7fe, 0xd79d, 0xc7bc,
	0x48c4, 0x58e5, 0x6886, 0x78a7, 0x0840, 0x1861, 0x2802, 0x3823,
	0xc9cc, 0xd9ed, 0xe98e, 0xf9af, 0x8948, 0x9969, 0xa90a, 0xb92b,
	0x5af5, 0x4ad4, 0x7ab7, 0x6a96, 0x1a71, 0x0a50, 0x3a33, 0x2a12,
	0xdbfd, 0xcbdc, 0xfbbf, 0xeb9e, 0x9b79, 0x8b58, 0xbb3b, 0xab1a,
	0x6ca6, 0x7c87, 0x4ce4, 0x5cc5, 0x2c22, 0x3c03, 0x0c60, 0x1c41,
	0xedae, 0xfd8f, 0xcdec, 0xddcd, 0xad2a, 0xbd0b, 0x8d68, 0x9d49,
	0x7e97, 0x6eb6, 0x5ed5, 0x4ef4, 0x3e13, 0x2e32, 0x1e51, 0x0e70,
	0xff9f, 0xefbe, 0xdfdd, 0xcffc, 0xbf1b, 0xaf3a, 0x9f59, 0x8f78,
	0x9188, 0x81a9, 0xb1ca, 0xa1eb, 0xd10c, 0xc12d, 0xf14e, 0xe16f,
	0x1080, 0x00a1, 0x30c2, 0x20e3, 0x5004, 0x4025, 0x7046, 0x6067,
	0x83b9, 0x9398, 0xa3fb, 0xb3da, 0xc33d, 0xd31c, 0xe37f, 0xf35e,
	0x02b1, 0x1290, 0x22f3, 0x32d2, 0x4235, 0x5214, 0x6277, 0x7256,
	0xb5ea, 0xa5cb, 0x95a8, 0x8589, 0xf56e, 0xe54f, 0xd52c, 0xc50d,
	0x34e2, 0x24c3, 0x14a0, 0x0481, 0x7466, 0x6447, 0x5424, 0x4405,
	0xa7db, 0xb7fa, 0x8799, 0x97b8, 0xe75f, 0xf77e, 0xc71d, 0xd73c,
	0x26d3, 0x36f2, 0x0691, 0x16b0, 0x6657, 0x7676, 0x4615, 0x5634,
	0xd94c, 0xc96d, 0xf90e, 0xe92f, 0x99c8, 0x89e9, 0xb98a, 0xa9ab,
	0x5844, 0x4865, 0x7806, 0x6827, 0x18c0, 0x08e1, 0x3882, 0x28a3,
	0xcb7d, 0xdb5c, 0xeb3f, 0xfb1e, 0x8bf9, 0x9bd8, 0xabbb, 0xbb9a,
	0x4a75, 0x5a54, 0x6a37, 0x7a16, 0x0af1, 0x1ad0, 0x2ab3, 0x3a92,
	0xfd2e, 0xed0f, 0xdd6c, 0xcd4d, 0xbdaa, 0xad8b, 0x9de8, 0x8dc9,
	0x7c26, 0x6c07, 0x5c64, 0x4c45, 0x3ca2, 0x2c83, 0x1ce0, 0x0cc1,
	0xef1f, 0xff3e, 0xcf5d, 0xdf7c, 0xaf9b, 0xbfba, 0x8fd9, 0x9ff8,
	0x6e17, 0x7e36, 0x4e55, 0x5e74, 0x2e93, 0x3eb2, 0x0ed1, 0x1ef0
};
/* -------------------------------------------------------------------------- */
/* Local Functions Definition                                                 */



/* -------------------------------------------------------------------------- */
/* External Functions Definition                                              */




////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////
// CRC
////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////
INT16U Crc16Calc(INT8U *buf_ptr, unsigned long int len, INT16U ninit)
{
	INT16U dt = 0;
	INT16U crc16 = 0;

	len *= 8;
	for(crc16 = ninit; len >= 8; len -= 8, buf_ptr++)
	{
		crc16 = Crc_tbl[(crc16>>8) ^ *buf_ptr] ^ (crc16<<8);
	}
	if(len != 0)
	{
		dt = ((INT16U)(*buf_ptr)) << 8;
		while(len-- != 0)
		{
			if(((crc16^dt) & ((INT16U)1 << 15)) != 0)
			{crc16 <<= 1;crc16 ^= POLYNOMIAL;}
			else crc16 <<= 1;
			dt <<= 1;
		}
	}
	return(crc16);
}


INT8U CheckSum(INT8U *buf_ptr, unsigned long int len)
{
	INT8U CheckSumVal = 0x00;
	INT16U i = 0;
	
	for(i = 0; i < len; i++)
	{
		CheckSumVal += buf_ptr[i];
	}

	return CheckSumVal;
}
////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////

////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////
// STATUS, Control Make
////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////
INT16U GenAidData(INT16U Aid, INT8U *dptr, INT8U *sptr, INT16U len)
{
	INT16U i = 0;
	INT16U rval = 0;

	dptr[rval++] = (INT8U)((Aid >> 8) & 0xFF);
	dptr[rval++] = (INT8U)((Aid >> 0) & 0xFF);
	dptr[rval++] = len;
	for(i = 0; i < len; i++) dptr[rval++] = sptr[i];

	return rval;
}

INT8U AidParaCheckFunc(INT8U AidTypeRqst, INT8U AidTypeCheck)
{
	if ( ((AidTypeRqst & 0x80) == AID_TYPE_ALL) || (AidTypeRqst == AidTypeCheck)) 	return TRUE;

	return FALSE;
}

void FwdOutLmtMask(INT8U *SrcData)
{
	INT16S _0_1dB_Limit = 0;
	
	_0_1dB_Limit = (INT16S)SrcData[0] *10L;
	_0_1dB_Limit += (INT16S)SrcData[1];
	
	if (_0_1dB_Limit < 0) 
	{
		SrcData[0] = 0x00;
		SrcData[1] = 0x00;
	}
	else if (_0_1dB_Limit > 600)
	{
		SrcData[0] = 60;
		SrcData[1] = 0x00;
	}
}

void AttnUserCtrlBufferClear(INT8U AmpInx, INT8U AttnVal)
{
	g_SysSts->AmpSts.TPL_StartFlag[AmpInx] = FALSE;
	g_SysSts->AmpSts.PauComCheckCnt[AmpInx]  = 0;
	g_SysSts->AmpSts.TPLCheckFalg[AmpInx] = FALSE;
	g_SysSts->AmpSts.TPLRefAttn[AmpInx] = AttnVal;

	g_PauCtrl[AmpInx].Amp_TRxPath.Tx0Attn = AttnVal;
//2019-05-26 AMP,Mimo Standby mode	g_PauCtrl[AmpInx].Amp_TRxPath.Tx0TplAttn = 0;			//Clear
	
	g_PauCtrl[AmpInx].Amp_TRxPath.Flag.Tx0Attn = AmpUseFlagReturnFunc(AmpInx);
//2019-05-26 AMP,Mimo Standby mode	g_PauCtrl[AmpInx].Amp_TRxPath.Flag.Tx0TplAttn = AmpUseFlagReturnFunc(AmpInx);
	g_SysSts->AmpSts.AlcTplAttn[AmpInx] = 0;		//2019-05-26 AMP,Mimo Standby mode	
	

	g_SysSts->AmpSts.BattExtRefTplAttn[AmpInx] = 0;
	g_SysSts->AmpSts.AmpStandbyModeTplAttn[AmpInx] = ATTN_0DB;		//2020-06-01 20pncr
	g_SysSts->AmpSts.MimoStandbyModeTplAttn[AmpInx] = ATTN_0DB;		//2020-06-01 20pncr
//2020-06-05 20pncr		g_SysSts->AmpSts.AsmSchModeTplAttn[AmpInx] = ATTN_0DB;			//2020-06-01 20pncr
	g_SysSts->AmpSts.CurTplAttn[AmpInx] = 0xFF;		//2020-04-16 20pncr

	
//2019-05-26 AMP,Mimo Standby mode	g_SysSts->AmpSts.StandbyModeTplAttn[AmpInx] = 0;			//User Ctrl Not Use
}

void CwOnOffUserCtrl(INT8U AmpInx, INT8U Comm, INT8U Val)
{
	if (Comm == PldCtrlQue)		//2015-09-15
	{
		g_SysSts->CwSts.CWOnOffFlag[AmpInx] = TRUE;
		g_SysSts->CwSts.CWOnOffVal[AmpInx] = Val;

		//g_SysSts->CwSts.CWOnOffChk[AmpInx] = Val;		//2017-02-21
	}
	else
	{
		if (g_SysSts->SelfSts.RvsSelfTestStep == RVS_SELF_TEST_NO_CHECK)	//2014-08-19 Rvs 자가 진단시 제어 하지 않음.
		{
			g_SysSts->CwSts.CWOnOffFlag[AmpInx] = TRUE;
			g_SysSts->CwSts.CWOnOffVal[AmpInx] = Val;
			//g_SysSts->CwSts.CWOnOffChk[AmpInx] = Val;		//2017-02-21
		}
	}			
}

//#define RO_ALL_DATA_USE 	//2021-09-24

INT16U 	GenRepAidIRoSts(INT8U AidType, NODE_PACKET_TYPE NodeType, INT8U ID0, INT8U ID1, INT8U ID2, INT8U Comm, INT8U *dptr, ST_ProtocolPtr * ptr)
{
//   가. 0x1A CF/Ctrl :  Config 항목 중 제어 가능 항목 (이전, S,C 속성 가진 파라미터)
//   나. 0x19 CF/nCtrl:  Config 항목 중 제어 불가능 항목 (이전, S 속성 가진 파라미터)
//   다. 0x18 Mea: 측정값(이전, S 속성 가진 파라미터 중 시스템에서 측정하는 파리미터)
//   라. 0x17 St : 통계 항목
//   마. Alm : Alarm 항목
//   바. Val: 연산 또는 정보 전달을 위한 항목
//   사. Operation: Reset등 시스템 동작에 추가 동작을 요구하는 명령등( Reset)



	INT16U rlen = 0;
	INT16U i = 0;
//	INT8U  FanData = 0;
//	INT16U RealDelay = 0;
//	INT8U  SendDelay[2] ={ 0, 0};
	INT8U  PacketIndex[2] = {1,1};		//총 Packet 1개중 1번째 packet	
//2015-10-12	INT8U  Inx = 0;
	INT8U  NullData[10] = {0,};
	INT8U  TopNodeType = 0;
	INT16U SimDebugLen = 0;
	/////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////
	//CHECK ??
	/////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////
//	INT8U BattExtAmpOnOffBp[6]; 
//	INT8U AmdStandbyAmpOnOffBp[6];
	/////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////

	ST_IROStsStr  *Sts = g_IRoSts;
	
	//ST_QROAlarmData *AIDFlagptr = ST_QRO_RCU_ALARM(ALARM_FLAG_Index);
	//ST_QROAlarmData *AIDDataptr = ST_QRO_RCU_ALARM(ALARM_DATA_Index);

	//--------------------------------------------------------------------------------------------------------------------------------------------------
	// Alarm
	//--------------------------------------------------------------------------------------------------------------------------------------------------

	if (AidParaCheckFunc(AidType, AID_TYPE_STATUS2_MEA)) 
	{
		dptr[rlen++] = (Aid_RepeaterAlarm >> 8) & 0xff;
		dptr[rlen++] = (Aid_RepeaterAlarm >> 0) & 0xff;
		dptr[rlen++] = 2 *(sizeof(ST_IRO_AlmDataStr));
		for(i = 0; i < (sizeof(ST_IRO_AlmDataStr)); i++)	dptr[rlen++] = *((INT8U *)&(Sts->SuppressionAlm) + i);

		if (g_SysSts->AlarmReportTestMode == TRUE)
		{
			for(i = 0; i < (sizeof(ST_IRO_AlmDataStr)); i++)	dptr[rlen++] = *((INT8U *)&(Sts->IRoAlmTest) + i);
		}
		else
		{
			for(i = 0; i < (sizeof(ST_IRO_AlmDataStr)); i++)	dptr[rlen++] = *((INT8U *)&(Sts->IRoAlm) + i);
		}		
		

	}

	if ( (AidParaCheckFunc(AidType, AID_TYPE_STATUS2_MEA)) || 
		 (AidParaCheckFunc(AidType, AID_TYPE_CONFIG_NCTRL))  || 
		 (AidParaCheckFunc(AidType, AID_TYPE_CONFIG_CTRL)) )
	{
		dptr[rlen++] = (Aid_PacketIndex >> 8) & 0xff;
		dptr[rlen++] = (Aid_PacketIndex >> 0) & 0xff;
		dptr[rlen++] = 2;
		dptr[rlen++] = PacketIndex[0];
		dptr[rlen++] = PacketIndex[1];
	}


//	Sts->RepeaterType[0] = 0x02;
//	Sts->RepeaterType[1] = 0x84;
	

	if (AidParaCheckFunc(AidType, AID_TYPE_CONFIG_NCTRL)) 
	{
		rlen += GenAidData(Aid_Manufacture, 			(INT8U *)&dptr[rlen], (INT8U *)&(Sts->Manufacture), 					1);
		rlen += GenAidData(Aid_Supplier, 				(INT8U *)&dptr[rlen], (INT8U *)&(Sts->Supplier), 						1);
		rlen += GenAidData(Aid_RepeaterType, 			(INT8U *)&dptr[rlen], (INT8U *)&(Sts->RepeaterType[0]), 	          	2);
	}

	if (AidParaCheckFunc(AidType, AID_TYPE_ALL)) 
	{
		rlen += GenAidData(Aid_SystemVer, 				(INT8U *)&dptr[rlen], (INT8U *)&(Sts->SystemVer), 						1);

		rlen += GenAidData(Aid_DigtalBdVersion, 		(INT8U *)&dptr[rlen], (INT8U *)&(Sts->DigtalBdVersion[0]), 	          	2);
		rlen += GenAidData(Aid_FpgaVersion1st, 			(INT8U *)&dptr[rlen], (INT8U *)&(Sts->FpgaVersion1st[0]), 	          	7);

	}

	if (AidParaCheckFunc(AidType, AID_TYPE_CONFIG_NCTRL)) 
	{
		rlen += GenAidData(Aid_SwVer_Rcu, 				(INT8U *)&dptr[rlen], (INT8U *)&(Sts->SwVer_Rcu[0]), 	          		3);
		rlen += GenAidData(Aid_SwVer_Dtu, 				(INT8U *)&dptr[rlen], (INT8U *)&(Sts->SwVer_Dtu[0]), 	          		3);
		rlen += GenAidData(Aid_SwVer_Fpga1, 			(INT8U *)&dptr[rlen], (INT8U *)&(Sts->SwVer_Fpga1[0]), 	          		3);

		rlen += GenAidData(Aid_SwVer_Amp_2G_Lte08_S, 	(INT8U *)&dptr[rlen], (INT8U *)&(Sts->SwVer_Amp_2G_Lte08_S[0]), 	    3);
		if (GetiRoRcuType() == __MiBOS_IRO_MIMO)	rlen += GenAidData(Aid_SwVer_Amp_Lte08_M, 		(INT8U *)&dptr[rlen], (INT8U *)&(Sts->SwVer_Amp_Lte08_M[0]), 	        3);
		rlen += GenAidData(Aid_SwVer_Amp_Lte18_S, 		(INT8U *)&dptr[rlen], (INT8U *)&(Sts->SwVer_Amp_Lte18_S[0]), 	  	  	3);
		if (GetiRoRcuType() == __MiBOS_IRO_MIMO)	rlen += GenAidData(Aid_SwVer_Amp_Lte18_M, 		(INT8U *)&dptr[rlen], (INT8U *)&(Sts->SwVer_Amp_Lte18_M[0]), 	        3);
		rlen += GenAidData(Aid_SwVer_Amp_WLte21_S, 		(INT8U *)&dptr[rlen], (INT8U *)&(Sts->SwVer_Amp_WLte21_S[0]), 	    3);
		if (GetiRoRcuType() == __MiBOS_IRO_MIMO)	rlen += GenAidData(Aid_SwVer_Amp_WLte21_M, 		(INT8U *)&dptr[rlen], (INT8U *)&(Sts->SwVer_Amp_WLte21_M[0]), 	        3);
		rlen += GenAidData(Aid_SwVer_Amp_Lte26_S, 		(INT8U *)&dptr[rlen], (INT8U *)&(Sts->SwVer_Amp_Lte26_S[0]), 	        3);
		if (GetiRoRcuType() == __MiBOS_IRO_MIMO)	rlen += GenAidData(Aid_SwVer_Amp_Lte26_M, 		(INT8U *)&dptr[rlen], (INT8U *)&(Sts->SwVer_Amp_Lte26_M[0]), 	        3);

		rlen += GenAidData(Aid_SwVer_Psu, 				(INT8U *)&dptr[rlen], (INT8U *)&(Sts->SwVer_Psu[0]), 	        3);
		if (GetiRoRcuType() == __MiBOS_IRO_MIMO)	rlen += GenAidData(Aid_SwVer_Dtu_M, 			(INT8U *)&dptr[rlen], (INT8U *)&(Sts->SwVer_Dtu_M[0]), 	      			3);
		if (GetiRoRcuType() == __MiBOS_IRO_MIMO)	rlen += GenAidData(Aid_SwVer_Fpga1_M, 			(INT8U *)&dptr[rlen], (INT8U *)&(Sts->SwVer_Fpga1_M[0]), 	    		 3);

	}

	if (AidParaCheckFunc(AidType, AID_TYPE_STATUS2_MEA))  rlen += GenAidData(Aid_CurrentTemp, 	(INT8U *)&dptr[rlen], (INT8U *)&(Sts->CurrentTemp), 					1);
	if (AidParaCheckFunc(AidType, AID_TYPE_CONFIG_CTRL))  rlen += GenAidData(Aid_TempUpperLmt, 	(INT8U *)&dptr[rlen], (INT8U *)&(Sts->TempUpperLmt), 					1);
	
	if (AidParaCheckFunc(AidType, AID_TYPE_CONFIG_NCTRL)) rlen += GenAidData(Aid_BattInsert, 	(INT8U *)&dptr[rlen], (INT8U *)&(Sts->BattInsert), 						1);

	if (AidParaCheckFunc(AidType, AID_TYPE_CONFIG_CTRL)) 
	{
		rlen += GenAidData(Aid_OpComUse, 				(INT8U *)&dptr[rlen], (INT8U *)&(Sts->OpComUse), 						1);
		rlen += GenAidData(Aid_CdmaUse, 				(INT8U *)&dptr[rlen], (INT8U *)&(Sts->CdmaUse),							1);
		rlen += GenAidData(Aid_WcdmaUse, 				(INT8U *)&dptr[rlen], (INT8U *)&(Sts->WcdmaUse),						1);
		rlen += GenAidData(Aid_OsmInsert, 				(INT8U *)&dptr[rlen], (INT8U *)&(Sts->OsmInsert), 						1);

		rlen += GenAidData(Aid_LDMod, 					(INT8U *)&dptr[rlen], (INT8U *)&(Sts->LDMod), 							1);
		rlen += GenAidData(Aid_LDPnaOffset, 			(INT8U *)&dptr[rlen], (INT8U *)&(Sts->LDPnaOffset), 					1);
		rlen += GenAidData(Aid_LDPnbOffset, 			(INT8U *)&dptr[rlen], (INT8U *)&(Sts->LDPnbOffset), 					1);

	}
	if (AidParaCheckFunc(AidType, AID_TYPE_STATUS2_MEA)) rlen += GenAidData(Aid_RssiFa, 		(INT8U *)&dptr[rlen], (INT8U *)&(Sts->RssiFa), 				3);
	if (AidParaCheckFunc(AidType, AID_TYPE_CONFIG_CTRL)) rlen += GenAidData(Aid_LDEcIo, 		(INT8U *)&dptr[rlen], (INT8U *)&(Sts->LDEcIo), 				1);

#ifdef RO_ALL_DATA_USE	//2021-09-24
	Sts->IRoAlm.LbsLDOff = ALARM;
#endif

	if (AidParaCheckFunc(AidType, AID_TYPE_STATUS2_MEA)) 
	{
		if ((Sts->IRoAlm.LbsLDOff) || (Sts->LBSLDOffReason == 0x02))		//0x02: User Control
		{ 
			rlen += GenAidData(Aid_LBSLDOffReason, 	(INT8U *)&dptr[rlen], (INT8U *)&(Sts->LBSLDOffReason), 		1);
		}
	}

	if (AidParaCheckFunc(AidType, AID_TYPE_CONFIG_CTRL))
	{
		rlen += GenAidData(Aid_MainPathOnOff_2G,		(INT8U *)&dptr[rlen], (INT8U *)&(Sts->MainPathOnOff_2G), 				1);
		rlen += GenAidData(Aid_Lte08SisoUse, 			(INT8U *)&dptr[rlen], (INT8U *)&(Sts->Lte08SisoUse), 					1);
		if (GetiRoRcuType() == __MiBOS_IRO_MIMO)	rlen += GenAidData(Aid_Lte08MimoUse, 			(INT8U *)&dptr[rlen], (INT8U *)&(Sts->Lte08MimoUse), 					1);

//2016-10-25		rlen += GenAidData(Aid_SectorModeUse, 			(INT8U *)&dptr[rlen], (INT8U *)&(Sts->SectorModeUse.Data),				1);
	}

	if (AidParaCheckFunc(AidType, AID_TYPE_STATUS2_MEA)) rlen += GenAidData(Aid_PD0Pwr, 			(INT8U *)&dptr[rlen], (INT8U *)&(Sts->PD0Pwr), 							1);
	if (AidParaCheckFunc(AidType, AID_TYPE_CONFIG_CTRL)) rlen += GenAidData(Aid_PD0PwrLowerLmt, 	(INT8U *)&dptr[rlen], (INT8U *)&(Sts->PD0PwrLowerLmt), 					1);
	if (AidParaCheckFunc(AidType, AID_TYPE_STATUS2_MEA)) rlen += GenAidData(Aid_ExtPD0Pwr, 			(INT8U *)&dptr[rlen], (INT8U *)&(Sts->ExtPD0Pwr), 						1);
	if (AidParaCheckFunc(AidType, AID_TYPE_CONFIG_CTRL)) rlen += GenAidData(Aid_ExtPD0PwrLowerLmt,	(INT8U *)&dptr[rlen], (INT8U *)&(Sts->ExtPD0PwrLowerLmt), 				1);

	if (AidParaCheckFunc(AidType, AID_TYPE_CONFIG_CTRL)) 
	{
		rlen += GenAidData(Aid_DrvRvsAmpOnOff_2G_Lte08_S,	(INT8U *)&dptr[rlen], (INT8U *)&(Sts->DrvRvsAmpOnOff_2G_Lte08_S),		1);
		if (GetiRoRcuType() == __MiBOS_IRO_MIMO)	rlen += GenAidData(Aid_DrvRvsAmpOnOff_Lte08_M, 	(INT8U *)&dptr[rlen], (INT8U *)&(Sts->DrvRvsAmpOnOff_Lte08_M), 		1);
	}

	if (AidParaCheckFunc(AidType, AID_TYPE_STATUS2_MEA)) rlen += GenAidData(Aid_FwdCalPwr_3G_S, 	(INT8U *)&dptr[rlen], (INT8U *)&(Sts->FwdCalPwr_3G_S[0]), 				2);
//2020-05-07 20pncr skts park.	if (AidParaCheckFunc(AidType, AID_TYPE_CONFIG_CTRL)) rlen += GenAidData(Aid_FwdOutDtuAttn_3G_S, (INT8U *)&dptr[rlen], (INT8U *)&(Sts->FwdOutDtuAttn_3G_S), 				1);

	if (AidParaCheckFunc(AidType, AID_TYPE_STATUS2_MEA)) rlen += GenAidData(Aid_FwdCalPwr_2G, 		(INT8U *)&dptr[rlen], (INT8U *)&(Sts->FwdCalPwr_2G[0]), 				2);
//2020-05-07 20pncr skts park.	if (AidParaCheckFunc(AidType, AID_TYPE_CONFIG_CTRL)) rlen += GenAidData(Aid_FwdOutDtuAttn_2G, 	(INT8U *)&dptr[rlen], (INT8U *)&(Sts->FwdOutDtuAttn_2G), 				1);

	if (AidParaCheckFunc(AidType, AID_TYPE_STATUS2_MEA)) rlen += GenAidData(Aid_FwdCalPwr_Lte08_S, 		(INT8U *)&dptr[rlen], (INT8U *)&(Sts->FwdCalPwr_Lte08_S[0]), 		2);
//2020-05-07 20pncr skts park.	if (AidParaCheckFunc(AidType, AID_TYPE_CONFIG_CTRL)) rlen += GenAidData(Aid_FwdOutDtuAttn_Lte08_S, 	(INT8U *)&dptr[rlen], (INT8U *)&(Sts->FwdOutDtuAttn_Lte08_S), 		1);

	if (AidParaCheckFunc(AidType, AID_TYPE_STATUS2_MEA)) rlen += GenAidData(Aid_FwdPwr_Lte18_S, 		(INT8U *)&dptr[rlen], (INT8U *)&(Sts->FwdPwr_Lte18_S[0]), 			2);
	if (AidParaCheckFunc(AidType, AID_TYPE_CONFIG_CTRL))
	{
		rlen += GenAidData(Aid_FwdOutUpperLmt_Lte18_S,	(INT8U *)&dptr[rlen], (INT8U *)&(Sts->FwdOutUpperLmt_Lte18_S[0]),		2);
		rlen += GenAidData(Aid_FwdOutLowerLmt_Lte18_S,	(INT8U *)&dptr[rlen], (INT8U *)&(Sts->FwdOutLowerLmt_Lte18_S[0]),		2);
		rlen += GenAidData(Aid_FwdOutAttn_Lte18_S, 		(INT8U *)&dptr[rlen], (INT8U *)&(Sts->FwdOutAttn_Lte18_S), 				1);

		rlen += GenAidData(Aid_FwdOutUpperLmt_2G_Lte08_S,	(INT8U *)&dptr[rlen], (INT8U *)&(Sts->FwdOutUpperLmt_2G_Lte08_S[0]), 	2);
		rlen += GenAidData(Aid_FwdOutAttn_2G_Lte08_S, 		(INT8U *)&dptr[rlen], (INT8U *)&(Sts->FwdOutAttn_2G_Lte08_S), 			1);
	}
	if (AidParaCheckFunc(AidType, AID_TYPE_STATUS2_MEA)) 
	{
		rlen += GenAidData(Aid_FwdPwr_2G_Lte08_S, 		(INT8U *)&dptr[rlen], (INT8U *)&(Sts->FwdPwr_2G_Lte08_S[0]), 			2);
		rlen += GenAidData(Aid_RvsGain_3G_S, 			(INT8U *)&dptr[rlen], (INT8U *)&(Sts->RvsGain_3G_S), 					1);
		rlen += GenAidData(Aid_RvsGain_2G_S, 			(INT8U *)&dptr[rlen], (INT8U *)&(Sts->RvsGain_2G_S), 						1);
		rlen += GenAidData(Aid_RvsGain_Lte08_S, 		(INT8U *)&dptr[rlen], (INT8U *)&(Sts->RvsGain_Lte08_S), 				1);
		rlen += GenAidData(Aid_RvsGain_Lte18_S,  		(INT8U *)&dptr[rlen], (INT8U *)&(Sts->RvsGain_Lte18_S),					1);
	}
#ifdef RO_ALL_DATA_USE	//2021-09-24
	Sts->IRoAlm.FwdAmpOnOff_Lte18_S = ALARM;
#endif
	
	//LTE18_S	
	if (AidParaCheckFunc(AidType, AID_TYPE_STATUS2_MEA)) rlen += GenAidData(Aid_FwdAmpVSWRFail_Lte18_S, 	(INT8U *)&dptr[rlen], (INT8U *)&(Sts->FwdAmpVSWRFail_Lte18_S), 	2);
	if (AidParaCheckFunc(AidType, AID_TYPE_CONFIG_NCTRL)) 
	{
		rlen += GenAidData(Aid_FwdAmpManufacture_Lte18_S, 	(INT8U *)&dptr[rlen], (INT8U *)&(Sts->FwdAmpManufacture_Lte18_S), 	1);
		rlen += GenAidData(Aid_FwdAmpCapability_Lte18_S, 	(INT8U *)&dptr[rlen], (INT8U *)&(Sts->FwdAmpCapability_Lte18_S), 	1);
	}
	if (AidParaCheckFunc(AidType, AID_TYPE_STATUS2_MEA)) 
	{
		if ((BattExtensionModeEnterCheck() == TRUE) || (AmpStandbyModeEnterCheck() == TRUE) || (g_SysSts->AmpSts.CellSleepModeStep[PAU_LTE18_S_INX] >= CELL_SLP_RECOVERY)  || (Pd_Dig_Sd_Check() == TRUE) ) 	//2025 pncr 25-12-03	 //2020-06-25 20pncr
		{
			if ((g_SysSts->AmpSts.BattExtAmpOnOffBp[PAU_LTE18_S_INX] == ENABLE) || (g_SysSts->AmpSts.AmdStandbyAmpOnOffBp[PAU_LTE18_S_INX] == ENABLE) || (g_SysSts->AmpSts.CellSleepModeStep[PAU_LTE18_S_INX] >= CELL_SLP_RECOVERY)  || (Pd_Dig_Sd_Check() == TRUE) ) 	//2025 pncr 25-12-03	 //2020-06-25 20pncr
				rlen += GenAidData(Aid_FwdAmpOffCase_Lte18_S, 		(INT8U *)&dptr[rlen], (INT8U *)&(Sts->FwdAmpOffCase_Lte18_S), 		1);
			else
				if (Sts->IRoAlm.FwdAmpOnOff_Lte18_S) rlen += GenAidData(Aid_FwdAmpOffCase_Lte18_S,		(INT8U *)&dptr[rlen], (INT8U *)&(Sts->FwdAmpOffCase_Lte18_S),		1);
		}
		else
		{
			if (Sts->IRoAlm.FwdAmpOnOff_Lte18_S) rlen += GenAidData(Aid_FwdAmpOffCase_Lte18_S,			(INT8U *)&dptr[rlen], (INT8U *)&(Sts->FwdAmpOffCase_Lte18_S),		1);
		}
	}
	if (AidParaCheckFunc(AidType, AID_TYPE_CONFIG_NCTRL)) 
	{
		rlen += GenAidData(Aid_FwdAmpSerial_Lte18_S, 		(INT8U *)&dptr[rlen], (INT8U *)&(Sts->FwdAmpSerial_Lte18_S[0]),		4);
		rlen += GenAidData(Aid_FwdAmpSwVer_Lte18_S, 		(INT8U *)&dptr[rlen], (INT8U *)&(Sts->FwdAmpSwVer_Lte18_S), 			1);
	}
#ifdef RO_ALL_DATA_USE	//2021-09-24
	Sts->IRoAlm.FwdAmpOnOff_2G_Lte08_S = ALARM;
#endif
	//2G_LTE08_S	
	if (AidParaCheckFunc(AidType, AID_TYPE_STATUS2_MEA)) rlen += GenAidData(Aid_FwdAmpVSWRFail_2G_Lte08_S, 	(INT8U *)&dptr[rlen], (INT8U *)&(Sts->FwdAmpVSWRFail_2G_Lte08_S), 	2);
	if (AidParaCheckFunc(AidType, AID_TYPE_CONFIG_NCTRL)) 
	{
		rlen += GenAidData(Aid_FwdAmpManufacture_2G_Lte08_S, 	(INT8U *)&dptr[rlen], (INT8U *)&(Sts->FwdAmpManufacture_2G_Lte08_S), 	1);
		rlen += GenAidData(Aid_FwdAmpCapability_2G_Lte08_S, 	(INT8U *)&dptr[rlen], (INT8U *)&(Sts->FwdAmpCapability_2G_Lte08_S), 	1);
	}
	if (AidParaCheckFunc(AidType, AID_TYPE_STATUS2_MEA)) 
	{
		if ((BattExtensionModeEnterCheck() == TRUE) || (AmpStandbyModeEnterCheck() == TRUE) || (g_SysSts->AmpSts.CellSleepModeStep[PAU_2G_LTE08_S_INX] >= CELL_SLP_RECOVERY) || (Pd_Dig_Sd_Check() == TRUE) ) 	//2025 pncr 25-12-03	//2020-06-25 20pncr
		{
			if ((g_SysSts->AmpSts.BattExtAmpOnOffBp[PAU_2G_LTE08_S_INX] == ENABLE) || (g_SysSts->AmpSts.AmdStandbyAmpOnOffBp[PAU_2G_LTE08_S_INX] == ENABLE) || (g_SysSts->AmpSts.CellSleepModeStep[PAU_2G_LTE08_S_INX] >= CELL_SLP_RECOVERY) || (Pd_Dig_Sd_Check() == TRUE) ) 	//2025 pncr 25-12-03	 //2020-06-25 20pncr
				rlen += GenAidData(Aid_FwdAmpOffCase_2G_Lte08_S, 		(INT8U *)&dptr[rlen], (INT8U *)&(Sts->FwdAmpOffCase_2G_Lte08_S), 		1);
			else
				if (Sts->IRoAlm.FwdAmpOnOff_2G_Lte08_S) rlen += GenAidData(Aid_FwdAmpOffCase_2G_Lte08_S,		(INT8U *)&dptr[rlen], (INT8U *)&(Sts->FwdAmpOffCase_2G_Lte08_S),		1);
		}
		else
		{
			if (Sts->IRoAlm.FwdAmpOnOff_2G_Lte08_S) rlen += GenAidData(Aid_FwdAmpOffCase_2G_Lte08_S,			(INT8U *)&dptr[rlen], (INT8U *)&(Sts->FwdAmpOffCase_2G_Lte08_S),		1);
		}
	}
	if (AidParaCheckFunc(AidType, AID_TYPE_CONFIG_NCTRL)) 
	{
		rlen += GenAidData(Aid_FwdAmpSerial_2G_Lte08_S, 	(INT8U *)&dptr[rlen], (INT8U *)&(Sts->FwdAmpSerial_2G_Lte08_S[0]),		4);
		rlen += GenAidData(Aid_FwdAmpSwVer_2G_Lte08_S, 		(INT8U *)&dptr[rlen], (INT8U *)&(Sts->FwdAmpSwVer_2G_Lte08_S), 			1);
	
		rlen += GenAidData(Aid_AmpInsert, 					(INT8U *)&dptr[rlen], (INT8U *)&(Sts->AmpInsert), 						2);		//2025 pncr 25-12-03
	}

	if (AidParaCheckFunc(AidType, AID_TYPE_CONFIG_CTRL)) rlen += GenAidData(Aid_AutoSDOnOff, 		(INT8U *)&dptr[rlen], (INT8U *)&(Sts->AutoSDOnOff), 					1);

	if (AidParaCheckFunc(AidType, AID_TYPE_CONFIG_CTRL)) rlen += GenAidData(Aid_GreenModeUse, 		(INT8U *)&dptr[rlen], (INT8U *)&(Sts->GreenModeUse), 					1);
	if (AidParaCheckFunc(AidType, AID_TYPE_STATUS2_MEA)) rlen += GenAidData(Aid_GreenModeOnOff, 	(INT8U *)&dptr[rlen], (INT8U *)&(Sts->GreenModeOnOff), 					1);
	if (AidParaCheckFunc(AidType, AID_TYPE_CONFIG_CTRL)) rlen += GenAidData(Aid_GreenModeStartTime, (INT8U *)&dptr[rlen], (INT8U *)&(Sts->GreenModeStartTime), 				2);
	if (AidParaCheckFunc(AidType, AID_TYPE_CONFIG_CTRL)) rlen += GenAidData(Aid_GreenModeStopTime, 	(INT8U *)&dptr[rlen], (INT8U *)&(Sts->GreenModeStopTime), 				2);

	if (AidParaCheckFunc(AidType, AID_TYPE_CONFIG_CTRL))
	{
		rlen += GenAidData(Aid_DigitalSleepModeOnOff,	(INT8U *)&dptr[rlen], (INT8U *)&(Sts->DigitalSleepModeOnOff),			1);
		if (GetiRoRcuType() == __MiBOS_IRO_MIMO)	
		{
			rlen += GenAidData(Aid_MimoStandbyModeOnOff,	(INT8U *)&dptr[rlen], (INT8U *)&(Sts->MimoStandbyModeOnOff),		1);
			rlen += GenAidData(Aid_Lte08FwdPathSel,			(INT8U *)&dptr[rlen], (INT8U *)&(Sts->Lte08FwdPathSel),				1);
			rlen += GenAidData(Aid_Lte18FwdPathSel,			(INT8U *)&dptr[rlen], (INT8U *)&(Sts->Lte18FwdPathSel),				1);
		}

		rlen += GenAidData(Aid_AmpStandbyModeOnOff,		(INT8U *)&dptr[rlen], (INT8U *)&(Sts->AmpStandbyModeOnOff),				1);
		rlen += GenAidData(Aid_AmpStandbyModeStartTime,	(INT8U *)&dptr[rlen], (INT8U *)&(Sts->AmpStandbyModeStartTime[0]),		2);
		rlen += GenAidData(Aid_AmpStandbyModeEndTime,	(INT8U *)&dptr[rlen], (INT8U *)&(Sts->AmpStandbyModeEndTime[0]),		2);
		rlen += GenAidData(Aid_AmpStandbyModePath,		(INT8U *)&dptr[rlen], (INT8U *)&(Sts->AmpStandbyModePath),				2);

		if (GetiRoRcuType() == __MiBOS_IRO_MIMO)
		{
			rlen += GenAidData(Aid_Lte21FwdPathSel,			(INT8U *)&dptr[rlen], (INT8U *)&(Sts->Lte21FwdPathSel),				1);
			rlen += GenAidData(Aid_Lte26FwdPathSel,			(INT8U *)&dptr[rlen], (INT8U *)&(Sts->Lte26FwdPathSel),				1);
//2016-08-03 삭제 				rlen += GenAidData(Aid_WcdmaRvsPathSel,			(INT8U *)&dptr[rlen], (INT8U *)&(Sts->WcdmaRvsPathSel),				1);
		}
	}

	if (AidParaCheckFunc(AidType, AID_TYPE_STATUS2_MEA)) 
	{
		rlen += GenAidData(Aid_AmpStandbyModeSts,		(INT8U *)&dptr[rlen], (INT8U *)&(Sts->AmpStandbyModeSts),				1);
	}

	 //2019-05-26 AMP,Mimo Standby mode 
	if (AidParaCheckFunc(AidType, AID_TYPE_CONFIG_CTRL)) 
	{
		rlen += GenAidData(Aid_AmpStandbyModeEmergencyClearOnOff,	(INT8U *)&dptr[rlen], (INT8U *)&(Sts->AmpStandbyModeEmergencyClearOnOff),		1);
		rlen += GenAidData(Aid_AmpStandbyModeEmergencyClearLvl,		(INT8U *)&dptr[rlen], (INT8U *)&(Sts->AmpStandbyModeEmergencyClearLvl),		sizeof(ST_AmpStandbyModeEmergencyClearLvl));

		rlen += GenAidData(Aid_MimoStandbyModeEnterLvl,				(INT8U *)&dptr[rlen], (INT8U *)&(Sts->MimoStandbyModeEnterLvl),		sizeof(ST_AmpStandbyModeEmergencyClearLvl));
		rlen += GenAidData(Aid_MimoStandbyModeClearLvl,				(INT8U *)&dptr[rlen], (INT8U *)&(Sts->MimoStandbyModeClearLvl),		sizeof(ST_AmpStandbyModeEmergencyClearLvl));

		rlen += GenAidData(Aid_MimoStandbyModeStartTime,			(INT8U *)&dptr[rlen], (INT8U *)&(Sts->MimoStandbyModeStartTime[0]),		2);
		rlen += GenAidData(Aid_MimoStandbyModeEndTime,				(INT8U *)&dptr[rlen], (INT8U *)&(Sts->MimoStandbyModeEndTime[0]),		2);
//2019-09-24 AMP,Mimo Standby mode		rlen += GenAidData(Aid_MimoStandbyModeStsMain,				(INT8U *)&dptr[rlen], (INT8U *)&(Sts->MimoStandbyModeSts),				1);
		//2020-04-16 20pncr
		rlen += GenAidData(Aid_AsmMultiSch,							(INT8U *)&dptr[rlen], (INT8U *)&(Sts->AsmMultiSch),							sizeof(ST_AsmMultiSch));
		rlen += GenAidData(Aid_MimoStandbyEnterContinueTime,		(INT8U *)&dptr[rlen], (INT8U *)&(Sts->MimoStandbyEnterContinueTime[0]),		2);
		rlen += GenAidData(Aid_MimoStandbyExitContinueTime,			(INT8U *)&dptr[rlen], (INT8U *)&(Sts->MimoStandbyExitContinueTime[0]),		2);
		rlen += GenAidData(Aid_CellSleepModeOnOff,					(INT8U *)&dptr[rlen], (INT8U *)&(Sts->CellSleepModeOnOff),					1);
	}
	if (AidParaCheckFunc(AidType, AID_TYPE_STATUS2_MEA)) 
	{
		rlen += GenAidData(Aid_MimoStandbyModeStsMain,				(INT8U *)&dptr[rlen], (INT8U *)&(Sts->MimoStandbyModeSts),				1);

  //2021-09-24
		if (GetiRoRcuType() == __MiBOS_IRO_MIMO)
		{
			rlen += GenAidData(Aid_AmpOffContinueCnt_Msm,				(INT8U *)&dptr[rlen], (INT8U *)&(Sts->mMsm),				sizeof(ST_AmpOffContinueCnt));
		}
		rlen += GenAidData(Aid_AmpOffContinueCnt_Asm,				(INT8U *)&dptr[rlen], (INT8U *)&(Sts->mAsm),				sizeof(ST_AmpOffContinueCnt));
		rlen += GenAidData(Aid_AmpOffContinueCnt_Csm,				(INT8U *)&dptr[rlen], (INT8U *)&(Sts->mCsm),				sizeof(ST_AmpOffContinueCnt));
	}

	if (AidParaCheckFunc(AidType, AID_TYPE_CONFIG_CTRL)) 
	{
		rlen += GenAidData(Aid_CWOnOff_3G_S, 			(INT8U *)&dptr[rlen], (INT8U *)&(Sts->CWOnOff_3G_S), 			1);
		rlen += GenAidData(Aid_AutoReportTime, 			(INT8U *)&dptr[rlen], (INT8U *)&(Sts->AutoReportTime[0]), 		2);
		rlen += GenAidData(Aid_CWOnOff_2G_S, 			(INT8U *)&dptr[rlen], (INT8U *)&(Sts->CWOnOff_2G_S), 			1);
		rlen += GenAidData(Aid_FA_2G,					(INT8U *)&dptr[rlen], (INT8U *)&(Sts->FA_2G[0]),				6);
		rlen += GenAidData(Aid_FA_3G,					(INT8U *)&dptr[rlen], (INT8U *)&(Sts->FA_3G[0]),				4);		
		rlen += GenAidData(Aid_DelaySet_Lte08, 			(INT8U *)&dptr[rlen], (INT8U *)&(Sts->DelaySet_Lte08[0]), 		2);
	}

	if (AidParaCheckFunc(AidType, AID_TYPE_STATUS2_MEA))
	{
		rlen += GenAidData(Aid_DelayMeasuredValue_Lte08, 	(INT8U *)&dptr[rlen], (INT8U *)&(Sts->DelayMeasuredDistace_Lte08[0]), 			2);
	}

	if (AidParaCheckFunc(AidType, AID_TYPE_CONFIG_CTRL)) 
	{
		rlen += GenAidData(Aid_IDSet,					(INT8U *)&dptr[rlen], (INT8U *)&(Sts->IDSet[0]),				3); 
		rlen += GenAidData(Aid_BandSelect_Lte08,		(INT8U *)&dptr[rlen], (INT8U *)&(Sts->BandSelect_Lte08),		1);
	}

	if (AidParaCheckFunc(AidType, AID_TYPE_CONFIG_NCTRL)) 
	{
		rlen += GenAidData(Aid_SfpInsertMain, 			(INT8U *)&dptr[rlen], (INT8U *)&(Sts->SfpInsertMain),					1);
		rlen += GenAidData(Aid_SfpInsertExt0,			(INT8U *)&dptr[rlen], (INT8U *)&(Sts->SfpInsertExt0), 					1);
	}	
//2016-08-01	if (AidParaCheckFunc(AidType, AID_TYPE_ALL))rlen += GenAidData(Aid_InstallInformation,		(INT8U *)&dptr[rlen], (INT8U *)&(Sts->InstallInformation), 				40);
	if (AidParaCheckFunc(AidType, AID_TYPE_CONFIG_NCTRL)) 
	{
		rlen += GenAidData(Aid_SfpLdWaveLengthInfo,		(INT8U *)&dptr[rlen], (INT8U *)&(Sts->SfpLdWaveLengthInfo[0]), 			19);
	}

	if (AidParaCheckFunc(AidType, AID_TYPE_CONFIG_CTRL)) 
	{
		rlen += GenAidData(Aid_BipAlarmCnt,				(INT8U *)&dptr[rlen], (INT8U *)&(Sts->BipAlarmCnt), 					1);
		rlen += GenAidData(Aid_BipSumTime,				(INT8U *)&dptr[rlen], (INT8U *)&(Sts->BipSumTime[0]),					2);
		rlen += GenAidData(Aid_EBER,					(INT8U *)&dptr[rlen], (INT8U *)&(Sts->EBER), 							1);
	}

	if (AidParaCheckFunc(AidType, AID_TYPE_CONFIG_NCTRL)) 
	{
		rlen += GenAidData(Aid_SfpBitRateBr0,			(INT8U *)&dptr[rlen], (INT8U *)&(Sts->SfpBitRateBr0), 					1);
		rlen += GenAidData(Aid_SfpBitRateExt0,			(INT8U *)&dptr[rlen], (INT8U *)&(Sts->SfpBitRateExt0), 					1);
	}
	if (AidParaCheckFunc(AidType, AID_TYPE_STATUS2_MEA)) 
	{
		rlen += GenAidData(Aid_SpfTempBr0,				(INT8U *)&dptr[rlen], (INT8U *)&(Sts->SpfTempBr0), 						2);
		rlen += GenAidData(Aid_SpfTempExt0,				(INT8U *)&dptr[rlen], (INT8U *)&(Sts->SpfTempExt0), 					2);
	}


	if (AidParaCheckFunc(AidType, AID_TYPE_ALL)) 	 	rlen += GenAidData(Aid_Systemdatetime, 		(INT8U *)&dptr[rlen], (INT8U *)&(Sts->Systemdatetime),				6);

	if (GetiRoRcuType() == __MiBOS_IRO_MIMO)
	{
		if (AidParaCheckFunc(AidType, AID_TYPE_STATUS2_MEA)) rlen += GenAidData(Aid_FwdPwr_Lte08_M,		(INT8U *)&dptr[rlen], (INT8U *)&(Sts->FwdPwr_Lte08_M[0]),			2);
		if (AidParaCheckFunc(AidType, AID_TYPE_CONFIG_CTRL)) 
		{
			rlen += GenAidData(Aid_FwdOutUpperLmt_Lte08_M,	(INT8U *)&dptr[rlen], (INT8U *)&(Sts->FwdOutUpperLmt_Lte08_M[0]),	2);
			rlen += GenAidData(Aid_FwdOutLowerLmt_Lte08_M,	(INT8U *)&dptr[rlen], (INT8U *)&(Sts->FwdOutLowerLmt_Lte08_M[0]),	2);
			rlen += GenAidData(Aid_FwdOutAttn_Lte08_M,		(INT8U *)&dptr[rlen], (INT8U *)&(Sts->FwdOutAttn_Lte08_M),			1);		
		}
	}

	if (AidParaCheckFunc(AidType, AID_TYPE_CONFIG_CTRL)) rlen += GenAidData(Aid_FwdOutLowerLmt_2G_Lte08_S,	(INT8U *)&dptr[rlen], (INT8U *)&(Sts->FwdOutLowerLmt_2G_Lte08_S[0]),	2);
	if (GetiRoRcuType() == __MiBOS_IRO_MIMO)
	{
		if (AidParaCheckFunc(AidType, AID_TYPE_STATUS2_MEA)) rlen += GenAidData(Aid_FwdPwr_Lte18_M,				(INT8U *)&dptr[rlen], (INT8U *)&(Sts->FwdPwr_Lte18_M[0]),				2);
		if (AidParaCheckFunc(AidType, AID_TYPE_CONFIG_CTRL)) 
		{
			rlen += GenAidData(Aid_FwdOutUpperLmt_Lte18_M,	(INT8U *)&dptr[rlen], (INT8U *)&(Sts->FwdOutUpperLmt_Lte18_M[0]),	2);
			rlen += GenAidData(Aid_FwdOutLowerLmt_Lte18_M,	(INT8U *)&dptr[rlen], (INT8U *)&(Sts->FwdOutLowerLmt_Lte18_M[0]),	2);
			rlen += GenAidData(Aid_FwdOutAttn_Lte18_M,		(INT8U *)&dptr[rlen], (INT8U *)&(Sts->FwdOutAttn_Lte18_M),			1);		
		}
	}

	if (GetiRoRcuType() == __MiBOS_IRO_MIMO)		//2016-09-02
	{
		if (AidParaCheckFunc(AidType, AID_TYPE_CONFIG_CTRL)) rlen += GenAidData(Aid_RvsGainBalance_Lte08_M,	(INT8U *)&dptr[rlen], (INT8U *)&(Sts->RvsGainBalance_Lte08_M),	1);
		if (AidParaCheckFunc(AidType, AID_TYPE_STATUS2_MEA)) rlen += GenAidData(Aid_RvsGain_Lte08_M,		(INT8U *)&dptr[rlen], (INT8U *)&(Sts->RvsGain_Lte08_M),			1);
	}
	if (AidParaCheckFunc(AidType, AID_TYPE_CONFIG_CTRL)) 
	{
		rlen += GenAidData(Aid_RvsGainBalance_2G_Lte08_S,	(INT8U *)&dptr[rlen], (INT8U *)&(Sts->RvsGainBalance_2G_Lte08_S), 	1);
		rlen += GenAidData(Aid_RvsGainBalanceOnOff,			(INT8U *)&dptr[rlen], (INT8U *)&(Sts->RvsGainBalanceOnOff.Data),	2);
	}
	
	if (GetiRoRcuType() == __MiBOS_IRO_MIMO)		//2016-09-02
	{
		if (AidParaCheckFunc(AidType, AID_TYPE_STATUS2_MEA)) rlen += GenAidData(Aid_RvsGain_Lte18_M,		(INT8U *)&dptr[rlen], (INT8U *)&(Sts->RvsGain_Lte18_M),			1);
	}
	
	if (AidParaCheckFunc(AidType, AID_TYPE_CONFIG_CTRL)) 
	{
		rlen += GenAidData(Aid_CWOnOff_Lte08_S, 			(INT8U *)&dptr[rlen], (INT8U *)&(Sts->CWOnOff_Lte08_S), 			1);
		if (GetiRoRcuType() == __MiBOS_IRO_MIMO)	rlen += GenAidData(Aid_CWOnOff_Lte08_M, 			(INT8U *)&dptr[rlen], (INT8U *)&(Sts->CWOnOff_Lte08_M), 			1);

		rlen += GenAidData(Aid_CWFreq_3G_S, 				(INT8U *)&dptr[rlen], (INT8U *)&(Sts->CWFreq_3G_S[0]), 				4);
		rlen += GenAidData(Aid_CWFreq_2G_S, 				(INT8U *)&dptr[rlen], (INT8U *)&(Sts->CWFreq_2G_S[0]), 				4);
		rlen += GenAidData(Aid_CWFreq_Lte08_S, 				(INT8U *)&dptr[rlen], (INT8U *)&(Sts->CWFreq_Lte08_S[0]), 			4);
		if (GetiRoRcuType() == __MiBOS_IRO_MIMO)	rlen += GenAidData(Aid_CWFreq_Lte08_M, 				(INT8U *)&dptr[rlen], (INT8U *)&(Sts->CWFreq_Lte08_M[0]), 			4);
	
	}

#if 0

	g_IRoSts->IRoAlm.DpdMdlAlm_Lte26_M		 = ALARM;
	g_IRoSts->IRoAlm.DpdMdlAlm_Lte26_S		 = ALARM;
	g_IRoSts->IRoAlm.DpdMdlAlm_Lte18_M		 = ALARM;
	g_IRoSts->IRoAlm.DpdMdlAlm_Lte18_S		 = ALARM;
	g_IRoSts->IRoAlm.DpdMdlAlm_Lte08_M		 = ALARM;
	g_IRoSts->IRoAlm.DpdMdlAlm_2G_Lte08_S = ALARM;
	g_IRoSts->IRoAlm.DpdMdlAlm_WLte21_M	 = ALARM;
	g_IRoSts->IRoAlm.DpdMdlAlm_WLte21_S	 = ALARM;


	
	if (AidParaCheckFunc(AidType, AID_TYPE_STATUS2_MEA)) 
	{
		rlen += GenAidData(Aid_DpdMdlAlmReason_2G_Lte08_S, 	(INT8U *)&dptr[rlen], (INT8U *)&(Sts->DpdMdlAlmReason_2G_Lte08_S),	1);
		rlen += GenAidData(Aid_DpdMdlAlmReason_Lte08_M, 	(INT8U *)&dptr[rlen], (INT8U *)&(Sts->DpdMdlAlmReason_Lte08_M),		1);
		rlen += GenAidData(Aid_DpdMdlAlmReason_Lte18_S, 	(INT8U *)&dptr[rlen], (INT8U *)&(Sts->DpdMdlAlmReason_Lte18_S),		1);
		rlen += GenAidData(Aid_DpdMdlAlmReason_Lte18_M, 	(INT8U *)&dptr[rlen], (INT8U *)&(Sts->DpdMdlAlmReason_Lte18_M),		1);
	}

	if (AidParaCheckFunc(AidType, AID_TYPE_CONFIG_CTRL)) 
	{
		rlen += GenAidData(Aid_BandSelect_Lte18, 		(INT8U *)&dptr[rlen], (INT8U *)&(Sts->BandSelect_Lte18),				1);
		rlen += GenAidData(Aid_BandSelect_Lte21, 		(INT8U *)&dptr[rlen], (INT8U *)&(Sts->BandSelect_Lte21),				1);
		rlen += GenAidData(Aid_BandSelect_Lte26, 		(INT8U *)&dptr[rlen], (INT8U *)&(Sts->BandSelect_Lte26),				1);
	}

	if (AidParaCheckFunc(AidType, AID_TYPE_STATUS2_MEA)) 
	{
		rlen += GenAidData(Aid_DpdMdlAlmReason_WLte21_S, (INT8U *)&dptr[rlen], (INT8U *)&(Sts->DpdMdlAlmReason_WLte21_S),	1);
		rlen += GenAidData(Aid_DpdMdlAlmReason_WLte21_M, (INT8U *)&dptr[rlen], (INT8U *)&(Sts->DpdMdlAlmReason_WLte21_M),	1);
		rlen += GenAidData(Aid_DpdMdlAlmReason_Lte26_S,  (INT8U *)&dptr[rlen], (INT8U *)&(Sts->DpdMdlAlmReason_Lte26_S),	1);
		rlen += GenAidData(Aid_DpdMdlAlmReason_Lte26_M,  (INT8U *)&dptr[rlen], (INT8U *)&(Sts->DpdMdlAlmReason_Lte26_M),	1);
	}
#endif /* NEVER */
#ifdef RO_ALL_DATA_USE	//2021-09-24
	Sts->IRoAlm.DpdMdlAlm_2G_Lte08_S = ALARM;
	Sts->IRoAlm.DpdMdlAlm_Lte08_M = ALARM;
	Sts->IRoAlm.DpdMdlAlm_Lte18_S = ALARM;
	Sts->IRoAlm.DpdMdlAlm_Lte18_M = ALARM;
#endif
	if (AidParaCheckFunc(AidType, AID_TYPE_STATUS2_MEA)) 
	{
		if (g_IRoSts->IRoAlm.DpdMdlAlm_2G_Lte08_S == ALARM) 	rlen += GenAidData(Aid_DpdMdlAlmReason_2G_Lte08_S, 	(INT8U *)&dptr[rlen], (INT8U *)&(Sts->DpdMdlAlmReason_2G_Lte08_S),	1);
		if (GetiRoRcuType() == __MiBOS_IRO_MIMO)	
		{
			if (g_IRoSts->IRoAlm.DpdMdlAlm_Lte08_M == ALARM) 	rlen += GenAidData(Aid_DpdMdlAlmReason_Lte08_M, 	(INT8U *)&dptr[rlen], (INT8U *)&(Sts->DpdMdlAlmReason_Lte08_M),		1);
		}
		if (g_IRoSts->IRoAlm.DpdMdlAlm_Lte18_S == ALARM) 		rlen += GenAidData(Aid_DpdMdlAlmReason_Lte18_S, 	(INT8U *)&dptr[rlen], (INT8U *)&(Sts->DpdMdlAlmReason_Lte18_S),		1);
		if (GetiRoRcuType() == __MiBOS_IRO_MIMO)	
		{
			if (g_IRoSts->IRoAlm.DpdMdlAlm_Lte18_M == ALARM) 	rlen += GenAidData(Aid_DpdMdlAlmReason_Lte18_M, 	(INT8U *)&dptr[rlen], (INT8U *)&(Sts->DpdMdlAlmReason_Lte18_M),		1);
		}
	}

	if (AidParaCheckFunc(AidType, AID_TYPE_CONFIG_CTRL)) 
	{
		rlen += GenAidData(Aid_BandSelect_Lte18, 		(INT8U *)&dptr[rlen], (INT8U *)&(Sts->BandSelect_Lte18),				1);
		rlen += GenAidData(Aid_BandSelect_Lte21, 		(INT8U *)&dptr[rlen], (INT8U *)&(Sts->BandSelect_Lte21),				1);
		rlen += GenAidData(Aid_BandSelect_Lte26, 		(INT8U *)&dptr[rlen], (INT8U *)&(Sts->BandSelect_Lte26),				1);
	}
#ifdef RO_ALL_DATA_USE	//2021-09-24
	Sts->IRoAlm.DpdMdlAlm_WLte21_S = ALARM;
	Sts->IRoAlm.DpdMdlAlm_WLte21_M = ALARM;
	Sts->IRoAlm.DpdMdlAlm_Lte26_S = ALARM;
	Sts->IRoAlm.DpdMdlAlm_Lte26_M = ALARM;
#endif

	if (AidParaCheckFunc(AidType, AID_TYPE_STATUS2_MEA)) 
	{
		if (g_IRoSts->IRoAlm.DpdMdlAlm_WLte21_S == ALARM) rlen += GenAidData(Aid_DpdMdlAlmReason_WLte21_S, (INT8U *)&dptr[rlen], (INT8U *)&(Sts->DpdMdlAlmReason_WLte21_S),	1);
		if (GetiRoRcuType() == __MiBOS_IRO_MIMO)	
		{
			if (g_IRoSts->IRoAlm.DpdMdlAlm_WLte21_M == ALARM) rlen += GenAidData(Aid_DpdMdlAlmReason_WLte21_M, (INT8U *)&dptr[rlen], (INT8U *)&(Sts->DpdMdlAlmReason_WLte21_M),	1);
		}
		if (g_IRoSts->IRoAlm.DpdMdlAlm_Lte26_S == ALARM)  rlen += GenAidData(Aid_DpdMdlAlmReason_Lte26_S,  (INT8U *)&dptr[rlen], (INT8U *)&(Sts->DpdMdlAlmReason_Lte26_S),	1);
		if (GetiRoRcuType() == __MiBOS_IRO_MIMO)	
		{
			if (g_IRoSts->IRoAlm.DpdMdlAlm_Lte26_M == ALARM)  rlen += GenAidData(Aid_DpdMdlAlmReason_Lte26_M,  (INT8U *)&dptr[rlen], (INT8U *)&(Sts->DpdMdlAlmReason_Lte26_M),	1);
		}
	}

	if (AidParaCheckFunc(AidType, AID_TYPE_CONFIG_CTRL)) 
	{
		rlen += GenAidData(Aid_Lte18SisoUse, 				(INT8U *)&dptr[rlen], (INT8U *)&(Sts->Lte18SisoUse), 				1);
		if (GetiRoRcuType() == __MiBOS_IRO_MIMO) rlen += GenAidData(Aid_Lte18MimoUse, 				(INT8U *)&dptr[rlen], (INT8U *)&(Sts->Lte18MimoUse), 				1);
		rlen += GenAidData(Aid_Lte21SisoUse, 				(INT8U *)&dptr[rlen], (INT8U *)&(Sts->Lte21SisoUse), 				1);
		if (GetiRoRcuType() == __MiBOS_IRO_MIMO) rlen += GenAidData(Aid_Lte21MimoUse, 				(INT8U *)&dptr[rlen], (INT8U *)&(Sts->Lte21MimoUse), 				1);
		rlen += GenAidData(Aid_Lte26SisoUse, 				(INT8U *)&dptr[rlen], (INT8U *)&(Sts->Lte26SisoUse), 				1);
		if (GetiRoRcuType() == __MiBOS_IRO_MIMO) rlen += GenAidData(Aid_Lte26MimoUse, 				(INT8U *)&dptr[rlen], (INT8U *)&(Sts->Lte26MimoUse), 				1);

		rlen += GenAidData(Aid_OSMCtrl, 					(INT8U *)&dptr[rlen], (INT8U *)&(Sts->OSMCtrl), 					2);
	}

	if (AidParaCheckFunc(AidType, AID_TYPE_CONFIG_NCTRL)) 
	{
		//fw_dbgf( D_TH_CK, "QEMHS[%d] EB[%d] MB[%d] \n", g_SysSts->SysSubID.QEMHS, g_SysSts->BroadSts.BroadcastFirstRecvFlag_QEMHS, g_SysSts->BroadSts.BroadcastFirstRecvFlag_QMHS);
		TopNodeRptCheck(NullData, &TopNodeType);

#ifdef RO_ALL_DATA_USE	//2021-09-24
	TopNodeType = NP_ADDON_QMHS_RCU;
	g_SysSts->BroadSts.AddOnBroadcastFirstRecvFlag_QMHS = TRUE;
#endif
		
		if (TopNodeType == NP_ADDON_QEMHS_RCU)
		{
			if (g_SysSts->BroadSts.AddOnBroadcastFirstRecvFlag_QEMHS == TRUE)
			{
				rlen += GenAidData(Aid_SeverIP,			(INT8U *)&dptr[rlen], (INT8U *)&(g_QEiMHSBroadSts->SeverIP[0]),		4);
			}
		}
		else if (TopNodeType == NP_ADDON_QMHS_RCU)
		{
			if (g_SysSts->BroadSts.AddOnBroadcastFirstRecvFlag_QMHS == TRUE)
			{
				rlen += GenAidData(Aid_SeverIP,			(INT8U *)&dptr[rlen], (INT8U *)&(g_QiMHSBroadSts->SeverIP[0]),		4);
			}
		}
	}
	
	if (AidParaCheckFunc(AidType, AID_TYPE_CONFIG_CTRL)) 
	{
		rlen += GenAidData(Aid_ExtFAN_Auto,					(INT8U *)&dptr[rlen], (INT8U *)&(Sts->ExtFAN_Auto), 				1);
		rlen += GenAidData(Aid_ExtFANOnOff,					(INT8U *)&dptr[rlen], (INT8U *)&(Sts->ExtFANOnOff), 				1);
//2016-11-15		rlen += GenAidData(Aid_ExtFANOnAction, 				(INT8U *)&dptr[rlen], (INT8U *)&(Sts->ExtFANOnAction), 				1);
//2016-11-15		rlen += GenAidData(Aid_ExtFANOffAction,				(INT8U *)&dptr[rlen], (INT8U *)&(Sts->ExtFANOffAction),				1);
	}

	if (AidParaCheckFunc(AidType, AID_TYPE_CONFIG_NCTRL)) 
	{
		rlen += GenAidData(Aid_Pci_Lte08, 					(INT8U *)&dptr[rlen], (INT8U *)&(Sts->Pci_Lte08[0]), 				2);
		rlen += GenAidData(Aid_Pci_Lte18, 					(INT8U *)&dptr[rlen], (INT8U *)&(Sts->Pci_Lte18[0]), 				2);
		rlen += GenAidData(Aid_Pci_Lte21, 					(INT8U *)&dptr[rlen], (INT8U *)&(Sts->Pci_Lte21[0]), 				2);
		rlen += GenAidData(Aid_Psc_3G, 						(INT8U *)&dptr[rlen], (INT8U *)&(Sts->Psc_3G[0]), 		 		   	2);
		rlen += GenAidData(Aid_Pci_Lte26_20M, 				(INT8U *)&dptr[rlen], (INT8U *)&(Sts->Pci_Lte26_20M[0]), 			2);
		rlen += GenAidData(Aid_Pci_Lte26_10M, 				(INT8U *)&dptr[rlen], (INT8U *)&(Sts->Pci_Lte26_10M[0]), 			2);
	}

	if (AidParaCheckFunc(AidType, AID_TYPE_CONFIG_CTRL)) 
	{
		rlen += GenAidData(Aid_FAN2_Auto,					(INT8U *)&dptr[rlen], (INT8U *)&(Sts->FAN2_Auto), 					1);
		rlen += GenAidData(Aid_FAN2OnOff,					(INT8U *)&dptr[rlen], (INT8U *)&(Sts->FAN2OnOff), 					1);
		rlen += GenAidData(Aid_FAN2OnAction, 				(INT8U *)&dptr[rlen], (INT8U *)&(Sts->FAN2OnAction), 				1);
		rlen += GenAidData(Aid_FAN2OffAction,				(INT8U *)&dptr[rlen], (INT8U *)&(Sts->FAN2OffAction),				1);
	}
	
	if (AidParaCheckFunc(AidType, AID_TYPE_STATUS2_MEA)) 
	{
		rlen += GenAidData(Aid_DtuVolt, 					(INT8U *)&dptr[rlen], (INT8U *)&(Sts->DtuVolt), 					4);		//2017-03-15 Dtu Volt
	}

	if (AidParaCheckFunc(AidType, AID_TYPE_CONFIG_NCTRL)) 	//2017-04-24 TypeMissmatch
	{
		rlen += GenAidData(Aid_TypeMissmatch, 				(INT8U *)&dptr[rlen], (INT8U *)&(Sts->TypeMissmatch.Data), 			1);		
	}

	if (AidParaCheckFunc(AidType, AID_TYPE_CONFIG_CTRL)) 	//2021-09-24
	{
		rlen += GenAidData(Aid_PeriodFanOnOff,				(INT8U *)&dptr[rlen], (INT8U *)&(Sts->PeriodFanOnOff), 				1);
	}

	
#ifdef RO_ALL_DATA_USE	//2021-09-24
	Sts->IRoAlm.FwdAmpOnOff_Lte08_M = ALARM;
#endif
	
	if (GetiRoRcuType() == __MiBOS_IRO_MIMO)	
	{
		//Lte08_M	
		if (AidParaCheckFunc(AidType, AID_TYPE_STATUS2_MEA)) rlen += GenAidData(Aid_FwdAmpVSWRFail_Lte08_M, 	(INT8U *)&dptr[rlen], (INT8U *)&(Sts->FwdAmpVSWRFail_Lte08_M), 	2);
		if (AidParaCheckFunc(AidType, AID_TYPE_CONFIG_NCTRL)) 
		{
			rlen += GenAidData(Aid_FwdAmpManufacture_Lte08_M, 	(INT8U *)&dptr[rlen], (INT8U *)&(Sts->FwdAmpManufacture_Lte08_M), 	1);
			rlen += GenAidData(Aid_FwdAmpCapability_Lte08_M, 	(INT8U *)&dptr[rlen], (INT8U *)&(Sts->FwdAmpCapability_Lte08_M), 	1);
		}
		if (AidParaCheckFunc(AidType, AID_TYPE_STATUS2_MEA)) 
		{
			if ((BattExtensionModeEnterCheck() == TRUE) || (AmpStandbyModeEnterCheck() == TRUE) || (MimoStandbyModeEnterCheck(PAU_LTE08_M_INX) == TRUE)  || (g_SysSts->AmpSts.CellSleepModeStep[PAU_LTE08_M_INX] >= CELL_SLP_RECOVERY)  || (Pd_Dig_Sd_Check() == TRUE) ) 	//2025 pncr 25-12-03	 //2020-06-25 20pncr
			{
				if ((g_SysSts->AmpSts.BattExtAmpOnOffBp[PAU_LTE08_M_INX] == ENABLE) || (g_SysSts->AmpSts.AmdStandbyAmpOnOffBp[PAU_LTE08_M_INX] == ENABLE) || (g_SysSts->AmpSts.CellSleepModeStep[PAU_LTE08_M_INX] >= CELL_SLP_RECOVERY)  || (Pd_Dig_Sd_Check() == TRUE) ) 	//2025 pncr 25-12-03	 //2020-06-25 20pncr
					rlen += GenAidData(Aid_FwdAmpOffCase_Lte08_M, 		(INT8U *)&dptr[rlen], (INT8U *)&(Sts->FwdAmpOffCase_Lte08_M), 		1);
				else
					if (Sts->IRoAlm.FwdAmpOnOff_Lte08_M) rlen += GenAidData(Aid_FwdAmpOffCase_Lte08_M,		(INT8U *)&dptr[rlen], (INT8U *)&(Sts->FwdAmpOffCase_Lte08_M),		1);
			}
			else
			{
				if (Sts->IRoAlm.FwdAmpOnOff_Lte08_M) rlen += GenAidData(Aid_FwdAmpOffCase_Lte08_M,			(INT8U *)&dptr[rlen], (INT8U *)&(Sts->FwdAmpOffCase_Lte08_M),		1);
			}
		}
		if (AidParaCheckFunc(AidType, AID_TYPE_CONFIG_NCTRL)) 
		{
			rlen += GenAidData(Aid_FwdAmpSerial_Lte08_M, 		(INT8U *)&dptr[rlen], (INT8U *)&(Sts->FwdAmpSerial_Lte08_M[0]),		4);
			rlen += GenAidData(Aid_FwdAmpSwVer_Lte08_M, 		(INT8U *)&dptr[rlen], (INT8U *)&(Sts->FwdAmpSwVer_Lte08_M), 		1);
		}
#ifdef RO_ALL_DATA_USE	//2021-09-24
	Sts->IRoAlm.FwdAmpOnOff_Lte18_M = ALARM;
#endif

		//Lte18_M	
		if (AidParaCheckFunc(AidType, AID_TYPE_STATUS2_MEA)) rlen += GenAidData(Aid_FwdAmpVSWRFail_Lte18_M, 	(INT8U *)&dptr[rlen], (INT8U *)&(Sts->FwdAmpVSWRFail_Lte18_M), 	2);
		if (AidParaCheckFunc(AidType, AID_TYPE_CONFIG_NCTRL)) 
		{
			rlen += GenAidData(Aid_FwdAmpManufacture_Lte18_M, 	(INT8U *)&dptr[rlen], (INT8U *)&(Sts->FwdAmpManufacture_Lte18_M), 	1);
			rlen += GenAidData(Aid_FwdAmpCapability_Lte18_M, 	(INT8U *)&dptr[rlen], (INT8U *)&(Sts->FwdAmpCapability_Lte18_M), 	1);
		}
		if (AidParaCheckFunc(AidType, AID_TYPE_STATUS2_MEA)) 
		{
			if ((BattExtensionModeEnterCheck() == TRUE) || (AmpStandbyModeEnterCheck() == TRUE) || (MimoStandbyModeEnterCheck(PAU_LTE18_M_INX) == TRUE) || (g_SysSts->AmpSts.CellSleepModeStep[PAU_LTE18_M_INX] >= CELL_SLP_RECOVERY)  || (Pd_Dig_Sd_Check() == TRUE) ) 	//2025 pncr 25-12-03	 //2020-06-25 20pncr
			{
				if ((g_SysSts->AmpSts.BattExtAmpOnOffBp[PAU_LTE18_M_INX] == ENABLE) || (g_SysSts->AmpSts.AmdStandbyAmpOnOffBp[PAU_LTE18_M_INX] == ENABLE) || (g_SysSts->AmpSts.CellSleepModeStep[PAU_LTE18_M_INX] >= CELL_SLP_RECOVERY)  || (Pd_Dig_Sd_Check() == TRUE) ) 	//2025 pncr 25-12-03	 //2020-06-25 20pncr
					rlen += GenAidData(Aid_FwdAmpOffCase_Lte18_M, 		(INT8U *)&dptr[rlen], (INT8U *)&(Sts->FwdAmpOffCase_Lte18_M), 		1);
				else
					if (Sts->IRoAlm.FwdAmpOnOff_Lte18_M) rlen += GenAidData(Aid_FwdAmpOffCase_Lte18_M,		(INT8U *)&dptr[rlen], (INT8U *)&(Sts->FwdAmpOffCase_Lte18_M),		1);
			}
			else
			{
				if (Sts->IRoAlm.FwdAmpOnOff_Lte18_M) rlen += GenAidData(Aid_FwdAmpOffCase_Lte18_M,			(INT8U *)&dptr[rlen], (INT8U *)&(Sts->FwdAmpOffCase_Lte18_M),		1);
			}
		}
		if (AidParaCheckFunc(AidType, AID_TYPE_CONFIG_NCTRL)) 
		{
			rlen += GenAidData(Aid_AmpSerial_Lte18_M, 		(INT8U *)&dptr[rlen], (INT8U *)&(Sts->FwdAmpSerial_Lte18_M[0]),		4);
			rlen += GenAidData(Aid_AmpSwVer_Lte18_M, 		(INT8U *)&dptr[rlen], (INT8U *)&(Sts->FwdAmpSwVer_Lte18_M), 		1);
		}
		
	}

#ifdef RO_ALL_DATA_USE	//2021-09-24
	Sts->IRoAlm.FwdAmpOnOff_WLte21_S = ALARM;
#endif
	if (AidParaCheckFunc(AidType, AID_TYPE_STATUS2_MEA)) rlen += GenAidData(Aid_FwdAmpVSWRFail_WLte21_S, 	(INT8U *)&dptr[rlen], (INT8U *)&(Sts->FwdAmpVSWRFail_WLte21_S), 	2);
	if (AidParaCheckFunc(AidType, AID_TYPE_CONFIG_NCTRL)) 
	{
		rlen += GenAidData(Aid_FwdAmpManufacture_WLte21_S, 	(INT8U *)&dptr[rlen], (INT8U *)&(Sts->FwdAmpManufacture_WLte21_S), 	1);
		rlen += GenAidData(Aid_FwdAmpCapability_WLte21_S, 	(INT8U *)&dptr[rlen], (INT8U *)&(Sts->FwdAmpCapability_WLte21_S), 	1);
	}

	if (AidParaCheckFunc(AidType, AID_TYPE_STATUS2_MEA))
	{
		if ((BattExtensionModeEnterCheck() == TRUE) || (AmpStandbyModeEnterCheck() == TRUE) || (g_SysSts->AmpSts.CellSleepModeStep[PAU_WLTE21_S_INX] >= CELL_SLP_RECOVERY) || (Pd_Dig_Sd_Check() == TRUE) )	//2025 pncr 25-12-03 	//2020-06-25 20pncr
		{
			if ((g_SysSts->AmpSts.BattExtAmpOnOffBp[PAU_WLTE21_S_INX] == ENABLE) || (g_SysSts->AmpSts.AmdStandbyAmpOnOffBp[PAU_WLTE21_S_INX] == ENABLE) || (g_SysSts->AmpSts.CellSleepModeStep[PAU_WLTE21_S_INX] >= CELL_SLP_RECOVERY)  || (Pd_Dig_Sd_Check() == TRUE) ) 	//2025 pncr 25-12-03	 //2020-06-25 20pncr
				rlen += GenAidData(Aid_FwdAmpOffCase_WLte21_S, 		(INT8U *)&dptr[rlen], (INT8U *)&(Sts->FwdAmpOffCase_WLte21_S), 		1);
			else
				if (Sts->IRoAlm.FwdAmpOnOff_WLte21_S) rlen += GenAidData(Aid_FwdAmpOffCase_WLte21_S, 		(INT8U *)&dptr[rlen], (INT8U *)&(Sts->FwdAmpOffCase_WLte21_S), 		1);
		}
		else
		{
			if (Sts->IRoAlm.FwdAmpOnOff_WLte21_S) rlen += GenAidData(Aid_FwdAmpOffCase_WLte21_S, 		(INT8U *)&dptr[rlen], (INT8U *)&(Sts->FwdAmpOffCase_WLte21_S), 		1);
		}
	}
	if (AidParaCheckFunc(AidType, AID_TYPE_CONFIG_NCTRL)) 
	{
		rlen += GenAidData(Aid_FwdAmpSerial_WLte21_S, 		(INT8U *)&dptr[rlen], (INT8U *)&(Sts->FwdAmpSerial_WLte21_S[0]), 	4);
		rlen += GenAidData(Aid_FwdAmpSwVer_WLte21_S, 		(INT8U *)&dptr[rlen], (INT8U *)&(Sts->FwdAmpSwVer_WLte21_S), 		1);
	}

#ifdef RO_ALL_DATA_USE	//2021-09-24
	Sts->IRoAlm.FwdAmpOnOff_WLte21_M = ALARM;
#endif
	if (GetiRoRcuType() == __MiBOS_IRO_MIMO)	
	{
		if (AidParaCheckFunc(AidType, AID_TYPE_STATUS2_MEA)) rlen += GenAidData(Aid_FwdAmpVSWRFail_WLte21_M, 	(INT8U *)&dptr[rlen], (INT8U *)&(Sts->FwdAmpVSWRFail_WLte21_M), 	2);
		if (AidParaCheckFunc(AidType, AID_TYPE_CONFIG_NCTRL)) 
		{
			rlen += GenAidData(Aid_FwdAmpManufacture_WLte21_M, 	(INT8U *)&dptr[rlen], (INT8U *)&(Sts->FwdAmpManufacture_WLte21_M), 	1);
			rlen += GenAidData(Aid_FwdAmpCapability_WLte21_M, 	(INT8U *)&dptr[rlen], (INT8U *)&(Sts->FwdAmpCapability_WLte21_M), 	1);
		}

		if (AidParaCheckFunc(AidType, AID_TYPE_STATUS2_MEA))
		{
			if ( (BattExtensionModeEnterCheck() == TRUE) || (AmpStandbyModeEnterCheck() == TRUE) || (MimoStandbyModeEnterCheck(PAU_WLTE21_M_INX) == TRUE)  || (g_SysSts->AmpSts.CellSleepModeStep[PAU_WLTE21_M_INX] >= CELL_SLP_RECOVERY)  || (Pd_Dig_Sd_Check() == TRUE) ) 	//2025 pncr 25-12-03	 //2020-06-25 20pncr
			{
				if ((g_SysSts->AmpSts.BattExtAmpOnOffBp[PAU_WLTE21_M_INX] == ENABLE) || (g_SysSts->AmpSts.AmdStandbyAmpOnOffBp[PAU_WLTE21_M_INX] == ENABLE) || (g_SysSts->AmpSts.CellSleepModeStep[PAU_WLTE21_M_INX] >= CELL_SLP_RECOVERY)  || (Pd_Dig_Sd_Check() == TRUE) ) 	//2025 pncr 25-12-03	 //2020-06-25 20pncr
					rlen += GenAidData(Aid_FwdAmpOffCase_WLte21_M, 		(INT8U *)&dptr[rlen], (INT8U *)&(Sts->FwdAmpOffCase_WLte21_M), 		1);
				else
					if (Sts->IRoAlm.FwdAmpOnOff_WLte21_M) rlen += GenAidData(Aid_FwdAmpOffCase_WLte21_M,		(INT8U *)&dptr[rlen], (INT8U *)&(Sts->FwdAmpOffCase_WLte21_M),		1);
			}
			else
			{
				if (Sts->IRoAlm.FwdAmpOnOff_WLte21_M) rlen += GenAidData(Aid_FwdAmpOffCase_WLte21_M, 		(INT8U *)&dptr[rlen], (INT8U *)&(Sts->FwdAmpOffCase_WLte21_M), 		1);
			}	
		}
		if (AidParaCheckFunc(AidType, AID_TYPE_CONFIG_NCTRL)) 
		{
			rlen += GenAidData(Aid_FwdAmpSerial_WLte21_M, 		(INT8U *)&dptr[rlen], (INT8U *)&(Sts->FwdAmpSerial_WLte21_M[0]), 	4);
			rlen += GenAidData(Aid_FwdAmpSwVer_WLte21_M, 		(INT8U *)&dptr[rlen], (INT8U *)&(Sts->FwdAmpSwVer_WLte21_M), 		1);
		}		
	}

#ifdef RO_ALL_DATA_USE	//2021-09-24
	Sts->IRoAlm.FwdAmpOnOff_Lte26_S = ALARM;
#endif	
	if (AidParaCheckFunc(AidType, AID_TYPE_STATUS2_MEA))	rlen += GenAidData(Aid_FwdAmpVSWRFail_Lte26_S, 	(INT8U *)&dptr[rlen], (INT8U *)&(Sts->FwdAmpVSWRFail_Lte26_S), 	2);
	if (AidParaCheckFunc(AidType, AID_TYPE_CONFIG_NCTRL)) 
	{
		rlen += GenAidData(Aid_FwdAmpManufacture_Lte26_S, 	(INT8U *)&dptr[rlen], (INT8U *)&(Sts->FwdAmpManufacture_Lte26_S), 	1);
		rlen += GenAidData(Aid_FwdAmpCapability_Lte26_S, 	(INT8U *)&dptr[rlen], (INT8U *)&(Sts->FwdAmpCapability_Lte26_S), 	1);
	}

	if (AidParaCheckFunc(AidType, AID_TYPE_STATUS2_MEA))
	{
		if ((BattExtensionModeEnterCheck() == TRUE) || (AmpStandbyModeEnterCheck() == TRUE) || (g_SysSts->AmpSts.CellSleepModeStep[PAU_LTE26_S_INX] >= CELL_SLP_RECOVERY)  || (Pd_Dig_Sd_Check() == TRUE) ) 	//2025 pncr 25-12-03	 //2020-06-25 20pncr
		{
			if ((g_SysSts->AmpSts.BattExtAmpOnOffBp[PAU_LTE26_S_INX] == ENABLE) || (g_SysSts->AmpSts.AmdStandbyAmpOnOffBp[PAU_LTE26_S_INX] == ENABLE) || (g_SysSts->AmpSts.CellSleepModeStep[PAU_LTE26_S_INX] >= CELL_SLP_RECOVERY)  || (Pd_Dig_Sd_Check() == TRUE) ) 	//2025 pncr 25-12-03	 //2020-06-25 20pncr
				rlen += GenAidData(Aid_FwdAmpOffCase_Lte26_S, 		(INT8U *)&dptr[rlen], (INT8U *)&(Sts->FwdAmpOffCase_Lte26_S), 		1);
			else
				if (Sts->IRoAlm.FwdAmpOnOff_Lte26_S) rlen += GenAidData(Aid_FwdAmpOffCase_Lte26_S, 		(INT8U *)&dptr[rlen], (INT8U *)&(Sts->FwdAmpOffCase_Lte26_S), 		1);
		}
		else
		{
			if (Sts->IRoAlm.FwdAmpOnOff_Lte26_S) rlen += GenAidData(Aid_FwdAmpOffCase_Lte26_S, 		(INT8U *)&dptr[rlen], (INT8U *)&(Sts->FwdAmpOffCase_Lte26_S), 		1);
		}
	}
	if (AidParaCheckFunc(AidType, AID_TYPE_CONFIG_NCTRL)) 
	{
		rlen += GenAidData(Aid_FwdAmpSerial_Lte26_S, 		(INT8U *)&dptr[rlen], (INT8U *)&(Sts->FwdAmpSerial_Lte26_S[0]), 	4);
		rlen += GenAidData(Aid_FwdAmpSwVer_Lte26_S, 		(INT8U *)&dptr[rlen], (INT8U *)&(Sts->FwdAmpSwVer_Lte26_S), 		1);
	}
#ifdef RO_ALL_DATA_USE	//2021-09-24
	Sts->IRoAlm.FwdAmpOnOff_Lte26_M = ALARM;
#endif	
	if (GetiRoRcuType() == __MiBOS_IRO_MIMO)	
	{
		if (AidParaCheckFunc(AidType, AID_TYPE_STATUS2_MEA))
		{
			rlen += GenAidData(Aid_FwdAmpVSWRFail_Lte26_M, 	(INT8U *)&dptr[rlen], (INT8U *)&(Sts->FwdAmpVSWRFail_Lte26_M), 	2);
		}
		
		if (AidParaCheckFunc(AidType, AID_TYPE_CONFIG_NCTRL)) 
		{
			rlen += GenAidData(Aid_FwdAmpManufacture_Lte26_M, 	(INT8U *)&dptr[rlen], (INT8U *)&(Sts->FwdAmpManufacture_Lte26_M), 	1);
			rlen += GenAidData(Aid_FwdAmpCapability_Lte26_M, 	(INT8U *)&dptr[rlen], (INT8U *)&(Sts->FwdAmpCapability_Lte26_M), 	1);
		}

		if (AidParaCheckFunc(AidType, AID_TYPE_STATUS2_MEA))
		{
			if ( (BattExtensionModeEnterCheck() == TRUE) || (AmpStandbyModeEnterCheck() == TRUE) || (MimoStandbyModeEnterCheck(PAU_LTE26_M_INX) == TRUE)  || (g_SysSts->AmpSts.CellSleepModeStep[PAU_LTE26_M_INX] >= CELL_SLP_RECOVERY)  || (Pd_Dig_Sd_Check() == TRUE) ) 	//2025 pncr 25-12-03	 //2020-06-25 20pncr
			{
				if ((g_SysSts->AmpSts.BattExtAmpOnOffBp[PAU_LTE26_M_INX] == ENABLE) || (g_SysSts->AmpSts.AmdStandbyAmpOnOffBp[PAU_LTE26_M_INX] == ENABLE) || (g_SysSts->AmpSts.CellSleepModeStep[PAU_LTE26_M_INX] >= CELL_SLP_RECOVERY)  || (Pd_Dig_Sd_Check() == TRUE) ) 	//2025 pncr 25-12-03	 //2020-06-25 20pncr
				{
					rlen += GenAidData(Aid_FwdAmpOffCase_Lte26_M, 		(INT8U *)&dptr[rlen], (INT8U *)&(Sts->FwdAmpOffCase_Lte26_M), 		1);
				}
				else
				{
					if (Sts->IRoAlm.FwdAmpOnOff_Lte26_M) rlen += GenAidData(Aid_FwdAmpOffCase_Lte26_M,		(INT8U *)&dptr[rlen], (INT8U *)&(Sts->FwdAmpOffCase_Lte26_M),		1);
				}
			}
			else
			{
				if (Sts->IRoAlm.FwdAmpOnOff_Lte26_M) rlen += GenAidData(Aid_FwdAmpOffCase_Lte26_M, 		(INT8U *)&dptr[rlen], (INT8U *)&(Sts->FwdAmpOffCase_Lte26_M), 		1);
			}	
		}
		
		if (AidParaCheckFunc(AidType, AID_TYPE_CONFIG_NCTRL)) 
		{
			rlen += GenAidData(Aid_FwdAmpSerial_Lte26_M, 		(INT8U *)&dptr[rlen], (INT8U *)&(Sts->FwdAmpSerial_Lte26_M[0]), 	4);
			rlen += GenAidData(Aid_FwdAmpSwVer_Lte26_M, 		(INT8U *)&dptr[rlen], (INT8U *)&(Sts->FwdAmpSwVer_Lte26_M), 		1);
		}
	}



	if (AidParaCheckFunc(AidType, AID_TYPE_CONFIG_CTRL)) rlen += GenAidData(Aid_DelaySet_Lte18, 			(INT8U *)&dptr[rlen], (INT8U *)&(Sts->DelaySet_Lte18[0]), 		2);
	if (AidParaCheckFunc(AidType, AID_TYPE_STATUS2_MEA))
	{
		rlen += GenAidData(Aid_DelayMeasuredValue_Lte18, 	(INT8U *)&dptr[rlen], (INT8U *)&(Sts->DelayMeasuredDistace_Lte18[0]), 			2);
	}


	if (AidParaCheckFunc(AidType, AID_TYPE_CONFIG_CTRL)) 
	{
		rlen += GenAidData(Aid_DelaySet_Lte21, 				(INT8U *)&dptr[rlen], (INT8U *)&(Sts->DelaySet_Lte21[0]), 				2);
		rlen += GenAidData(Aid_DelaySet_Lte26, 				(INT8U *)&dptr[rlen], (INT8U *)&(Sts->DelaySet_Lte26[0]), 				2);
	}

	if (AidParaCheckFunc(AidType, AID_TYPE_STATUS2_MEA)) 
	{
		rlen += GenAidData(Aid_DelayMeasuredValue_Lte21, 	(INT8U *)&dptr[rlen], (INT8U *)&(Sts->DelayMeasuredDistace_Lte21[0]), 			2);
		rlen += GenAidData(Aid_DelayMeasuredValue_Lte26, 	(INT8U *)&dptr[rlen], (INT8U *)&(Sts->DelayMeasuredDistace_Lte26[0]), 			2);
	}

	if (AidParaCheckFunc(AidType, AID_TYPE_CONFIG_CTRL)) 
	{
		//rlen += GenAidData(Aid_DelayOffsetSet_Lte21, 		(INT8U *)&dptr[rlen], (INT8U *)&(Sts->DelayOffsetSet_Lte21), 		1);
		//rlen += GenAidData(Aid_DelayOffsetSet_Lte4th, 		(INT8U *)&dptr[rlen], (INT8U *)&(Sts->DelayOffsetSet_Lte4th), 		1);
		
		rlen += GenAidData(Aid_DrvRvsAmpOnOff_WLte21_S, 	(INT8U *)&dptr[rlen], (INT8U *)&(Sts->DrvRvsAmpOnOff_WLte21_S), 	1);
		if (GetiRoRcuType() == __MiBOS_IRO_MIMO)	rlen += GenAidData(Aid_DrvRvsAmpOnOff_WLte21_M, 	(INT8U *)&dptr[rlen], (INT8U *)&(Sts->DrvRvsAmpOnOff_WLte21_M), 	1);
		rlen += GenAidData(Aid_DrvRvsAmpOnOff_Lte26_20M_S, 	(INT8U *)&dptr[rlen], (INT8U *)&(Sts->DrvRvsAmpOnOff_Lte26_20M_S), 	1);
		if (GetiRoRcuType() == __MiBOS_IRO_MIMO)	rlen += GenAidData(Aid_DrvRvsAmpOnOff_Lte26_20M_M, 	(INT8U *)&dptr[rlen], (INT8U *)&(Sts->DrvRvsAmpOnOff_Lte26_20M_M), 	1);
		rlen += GenAidData(Aid_DrvRvsAmpOnOff_Lte18_S, 		(INT8U *)&dptr[rlen], (INT8U *)&(Sts->DrvRvsAmpOnOff_Lte18_S), 	1);
		if (GetiRoRcuType() == __MiBOS_IRO_MIMO)	rlen += GenAidData(Aid_DrvRvsAmpOnOff_Lte18_M, 		(INT8U *)&dptr[rlen], (INT8U *)&(Sts->DrvRvsAmpOnOff_Lte18_M), 	1);
		rlen += GenAidData(Aid_DrvRvsAmpOnOff_Lte26_10M_S, (INT8U *)&dptr[rlen], (INT8U *)&(Sts->DrvRvsAmpOnOff_Lte26_10M_S), 	1);
		if (GetiRoRcuType() == __MiBOS_IRO_MIMO)	rlen += GenAidData(Aid_DrvRvsAmpOnOff_Lte26_10M_M, (INT8U *)&dptr[rlen], (INT8U *)&(Sts->DrvRvsAmpOnOff_Lte26_10M_M), 	1);
	}

	if (AidParaCheckFunc(AidType, AID_TYPE_STATUS2_MEA)) rlen += GenAidData(Aid_FwdPwr_WLte21_S, 		(INT8U *)&dptr[rlen], (INT8U *)&(Sts->FwdPwr_WLte21_S[0]), 			2);
	if (AidParaCheckFunc(AidType, AID_TYPE_CONFIG_CTRL)) 
	{
		rlen += GenAidData(Aid_FwdOutUpperLmt_WLte21_S, 	(INT8U *)&dptr[rlen], (INT8U *)&(Sts->FwdOutUpperLmt_WLte21_S[0]), 	2);
		rlen += GenAidData(Aid_FwdOutLowerLmt_WLte21_S, 	(INT8U *)&dptr[rlen], (INT8U *)&(Sts->FwdOutLowerLmt_WLte21_S[0]), 	2);
		rlen += GenAidData(Aid_FwdOutAttn_WLte21_S, 		(INT8U *)&dptr[rlen], (INT8U *)&(Sts->FwdOutAttn_WLte21_S), 		1);
	}
	if (GetiRoRcuType() == __MiBOS_IRO_MIMO)
	{
		if (AidParaCheckFunc(AidType, AID_TYPE_STATUS2_MEA)) rlen += GenAidData(Aid_FwdPwr_WLte21_M, 		(INT8U *)&dptr[rlen], (INT8U *)&(Sts->FwdPwr_WLte21_M[0]), 			2);
		if (AidParaCheckFunc(AidType, AID_TYPE_CONFIG_CTRL)) 
		{
			rlen += GenAidData(Aid_FwdOutUpperLmt_WLte21_M, 	(INT8U *)&dptr[rlen], (INT8U *)&(Sts->FwdOutUpperLmt_WLte21_M[0]), 	2);
			rlen += GenAidData(Aid_FwdOutLowerLmt_WLte21_M, 	(INT8U *)&dptr[rlen], (INT8U *)&(Sts->FwdOutLowerLmt_WLte21_M[0]), 	2);
			rlen += GenAidData(Aid_FwdOutAttn_WLte21_M, 		(INT8U *)&dptr[rlen], (INT8U *)&(Sts->FwdOutAttn_WLte21_M), 		1);
		}
	}

	if (AidParaCheckFunc(AidType, AID_TYPE_STATUS2_MEA)) rlen += GenAidData(Aid_FwdCalPwr_Lte26_20M_S, 		(INT8U *)&dptr[rlen], (INT8U *)&(Sts->FwdCalPwr_Lte26_20M_S[0]), 			2);
//2020-05-07 20pncr skts park.	if (AidParaCheckFunc(AidType, AID_TYPE_CONFIG_CTRL)) rlen += GenAidData(Aid_FwdOutDtuAttn_Lte26_20M_S, 	(INT8U *)&dptr[rlen], (INT8U *)&(Sts->FwdOutDtuAttn_Lte26_20M_S), 		1);

	if (GetiRoRcuType() == __MiBOS_IRO_MIMO)
	{
		if (AidParaCheckFunc(AidType, AID_TYPE_STATUS2_MEA)) rlen += GenAidData(Aid_FwdCalPwr_Lte26_20M_M, 		(INT8U *)&dptr[rlen], (INT8U *)&(Sts->FwdCalPwr_Lte26_20M_M[0]), 			2);
//2020-05-07 20pncr skts park.		if (AidParaCheckFunc(AidType, AID_TYPE_CONFIG_CTRL)) rlen += GenAidData(Aid_FwdOutDtuAttn_Lte26_20M_M, 	(INT8U *)&dptr[rlen], (INT8U *)&(Sts->FwdOutDtuAttn_Lte26_20M_M), 		1);
	}
	
	if (AidParaCheckFunc(AidType, AID_TYPE_STATUS2_MEA)) 
	{
		rlen += GenAidData(Aid_FwdCalPwr_Lte21_S, 				(INT8U *)&dptr[rlen], (INT8U *)&(Sts->FwdCalPwr_Lte21_S[0]), 		2);
		if (GetiRoRcuType() == __MiBOS_IRO_MIMO)
		{
			rlen += GenAidData(Aid_FwdCalPwr_Lte21_M, 			(INT8U *)&dptr[rlen], (INT8U *)&(Sts->FwdCalPwr_Lte21_M[0]), 		2);
			rlen += GenAidData(Aid_FwdCalPwr_3G_M, 				(INT8U *)&dptr[rlen], (INT8U *)&(Sts->FwdCalPwr_3G_M[0]), 			2);
		}
	}

#ifdef NEVER	//2020-05-07 20pncr skts park.
	if (AidParaCheckFunc(AidType, AID_TYPE_CONFIG_CTRL)) 
	{
		rlen += GenAidData(Aid_FwdOutDtuAttn_Lte21_S, 			(INT8U *)&dptr[rlen], (INT8U *)&(Sts->FwdOutDtuAttn_Lte21_S), 		1);
		if (GetiRoRcuType() == __MiBOS_IRO_MIMO)
		{
			rlen += GenAidData(Aid_FwdOutDtuAttn_Lte21_M, 		(INT8U *)&dptr[rlen], (INT8U *)&(Sts->FwdOutDtuAttn_Lte21_M), 		1);
			rlen += GenAidData(Aid_FwdOutDtuAttn_3G_M, 			(INT8U *)&dptr[rlen], (INT8U *)&(Sts->FwdOutDtuAttn_3G_M), 			1);
		}
	}
#endif /* NEVER */

	if (AidParaCheckFunc(AidType, AID_TYPE_CONFIG_CTRL)) 
	{
		rlen += GenAidData(Aid_CWOnOff_Lte18_S, 			(INT8U *)&dptr[rlen], (INT8U *)&(Sts->CWOnOff_Lte18_S), 			1);
		if (GetiRoRcuType() == __MiBOS_IRO_MIMO) rlen += GenAidData(Aid_CWOnOff_Lte18_M, 			(INT8U *)&dptr[rlen], (INT8U *)&(Sts->CWOnOff_Lte18_M), 			1);

		rlen += GenAidData(Aid_CWFreq_Lte18_S, 				(INT8U *)&dptr[rlen], (INT8U *)&(Sts->CWFreq_Lte18_S[0]), 			4);
		if (GetiRoRcuType() == __MiBOS_IRO_MIMO) rlen += GenAidData(Aid_CWFreq_Lte18_M, 			(INT8U *)&dptr[rlen], (INT8U *)&(Sts->CWFreq_Lte18_M[0]), 			4);
	}

	if (AidParaCheckFunc(AidType, AID_TYPE_STATUS2_MEA)) 
	{
		rlen += GenAidData(Aid_RvsMDLSelfTestTime, 			(INT8U *)&dptr[rlen], (INT8U *)&(Sts->RvsMDLSelfTestTime), 			6);
		rlen += GenAidData(Aid_RvsMDLSelfTestResult, 		(INT8U *)&dptr[rlen], (INT8U *)&(Sts->RvsMDLSelfTestResult), 		3);
	}

	if (AidParaCheckFunc(AidType, AID_TYPE_CONFIG_CTRL)) 
	{
		rlen += GenAidData(Aid_CWOnOff_Lte21_S, 			(INT8U *)&dptr[rlen], (INT8U *)&(Sts->CWOnOff_Lte21_S), 			1);
		if (GetiRoRcuType() == __MiBOS_IRO_MIMO) rlen += GenAidData(Aid_CWOnOff_Lte21_M, 			(INT8U *)&dptr[rlen], (INT8U *)&(Sts->CWOnOff_Lte21_M), 			1);
		rlen += GenAidData(Aid_CWOnOff_Lte26_20M_S, 		(INT8U *)&dptr[rlen], (INT8U *)&(Sts->CWOnOff_Lte26_20M_S), 			1);
		if (GetiRoRcuType() == __MiBOS_IRO_MIMO) rlen += GenAidData(Aid_CWOnOff_Lte26_20M_M, 		(INT8U *)&dptr[rlen], (INT8U *)&(Sts->CWOnOff_Lte26_20M_M), 		1);

		rlen += GenAidData(Aid_CWFreq_Lte21_S, 				(INT8U *)&dptr[rlen], (INT8U *)&(Sts->CWFreq_Lte21_S[0]), 			4);
		if (GetiRoRcuType() == __MiBOS_IRO_MIMO) rlen += GenAidData(Aid_CWFreq_Lte21_M, 			(INT8U *)&dptr[rlen], (INT8U *)&(Sts->CWFreq_Lte21_M[0]), 			4);
		rlen += GenAidData(Aid_CWFreq_Lte26_20M_S, 			(INT8U *)&dptr[rlen], (INT8U *)&(Sts->CWFreq_Lte26_20M_S[0]), 			4);
		if (GetiRoRcuType() == __MiBOS_IRO_MIMO) rlen += GenAidData(Aid_CWFreq_Lte26_20M_M, 		(INT8U *)&dptr[rlen], (INT8U *)&(Sts->CWFreq_Lte26_20M_M[0]), 			4);

		if (GetiRoRcuType() == __MiBOS_IRO_MIMO)
		{
			rlen += GenAidData(Aid_CWFreq_3G_M, 				(INT8U *)&dptr[rlen], (INT8U *)&(Sts->CWFreq_3G_M[0]), 				4);	
			rlen += GenAidData(Aid_CWOnOff_3G_M, 				(INT8U *)&dptr[rlen], (INT8U *)&(Sts->CWOnOff_3G_M), 				1);			
		}
	}

	if (AidParaCheckFunc(AidType, AID_TYPE_CONFIG_CTRL)) 
	{
		rlen += GenAidData(Aid_C_DL_ResultSts, 				(INT8U *)&dptr[rlen], (INT8U *)&(Sts->C_DL_ResultSts), 				20);				

		rlen += GenAidData(Aid_AlarmLogOnOff, 				(INT8U *)&dptr[rlen], (INT8U *)&(Sts->AlarmLogOnOff), 				1);				
		rlen += GenAidData(Aid_AlarmLogCount, 				(INT8U *)&dptr[rlen], (INT8U *)&(Sts->AlarmLogCount), 				1);				

		//2014-08-08
		rlen += GenAidData(Aid_AutoResetUse, 				(INT8U *)&dptr[rlen], (INT8U *)&(Sts->UDAOnOff), 					4);
		
		rlen += GenAidData(Aid_OpticChangeOverOnOff, 		(INT8U *)&dptr[rlen], (INT8U *)&(Sts->OpticChangeOverOnOff), 		1);
	}
	

	if (AidParaCheckFunc(AidType, AID_TYPE_CONFIG_CTRL)) 
	{
		rlen += GenAidData(Aid_RvsSpuriousPayLoadOnOff, 	(INT8U *)&dptr[rlen], (INT8U *)&(Sts->RvsSpuriousPayLoadOnOff), 	1);

		rlen += GenAidData(Aid_StatsBasePeriod, 		(INT8U *)&dptr[rlen], (INT8U *)&(Sts->StatsBasePeriod), 		2);
		rlen += GenAidData(Aid_StatsReportPeriod, 		(INT8U *)&dptr[rlen], (INT8U *)&(Sts->StatsReportPeriod), 		1);
	}

	if (AidParaCheckFunc(AidType, AID_TYPE_STATUS2_MEA)) 
	{
		rlen += GenAidData(Aid_StatsStartTime, 				(INT8U *)&dptr[rlen], (INT8U *)&(Sts->StatsStartTime), 				6);

		rlen += GenAidData(Aid_RvsGain_Lte21_S, 			(INT8U *)&dptr[rlen], (INT8U *)&(Sts->RvsGain_Lte21_S), 			1);
		if (GetiRoRcuType() == __MiBOS_IRO_MIMO) rlen += GenAidData(Aid_RvsGain_Lte21_M, 			(INT8U *)&dptr[rlen], (INT8U *)&(Sts->RvsGain_Lte21_M), 			1);
		rlen += GenAidData(Aid_RvsGain_Lte26_20M_S, 			(INT8U *)&dptr[rlen], (INT8U *)&(Sts->RvsGain_Lte26_20M_S), 			1);
		if (GetiRoRcuType() == __MiBOS_IRO_MIMO) rlen += GenAidData(Aid_RvsGain_Lte26_20M_M, 		(INT8U *)&dptr[rlen], (INT8U *)&(Sts->RvsGain_Lte26_20M_M), 			1);
		if (GetiRoRcuType() == __MiBOS_IRO_MIMO) rlen += GenAidData(Aid_RvsGain_3G_M, 				(INT8U *)&dptr[rlen], (INT8U *)&(Sts->RvsGain_3G_M), 				1);		
	}	

	if (AidParaCheckFunc(AidType, AID_TYPE_CONFIG_CTRL)) 
	{
		rlen += GenAidData(Aid_RvsGainBalance_Lte21_S, 		(INT8U *)&dptr[rlen], (INT8U *)&(Sts->RvsGainBalance_Lte21_S),	 	1);
		if (GetiRoRcuType() == __MiBOS_IRO_MIMO) rlen += GenAidData(Aid_RvsGainBalance_Lte21_M, 		(INT8U *)&dptr[rlen], (INT8U *)&(Sts->RvsGainBalance_Lte21_M), 		1);
		rlen += GenAidData(Aid_RvsGainBalance_Lte26_20M_S, 		(INT8U *)&dptr[rlen], (INT8U *)&(Sts->RvsGainBalance_Lte26_20M_S), 		1);
		if (GetiRoRcuType() == __MiBOS_IRO_MIMO) rlen += GenAidData(Aid_RvsGainBalance_Lte26_20M_M, 		(INT8U *)&dptr[rlen], (INT8U *)&(Sts->RvsGainBalance_Lte26_20M_M), 		1);

		rlen += GenAidData(Aid_RvsGainBalance_Lte18_S, 		(INT8U *)&dptr[rlen], (INT8U *)&(Sts->RvsGainBalance_Lte18_S), 		1);
		if (GetiRoRcuType() == __MiBOS_IRO_MIMO) rlen += GenAidData(Aid_RvsGainBalance_Lte18_M, 		(INT8U *)&dptr[rlen], (INT8U *)&(Sts->RvsGainBalance_Lte18_M), 		1);
	}

	if (AidParaCheckFunc(AidType, AID_TYPE_CONFIG_CTRL)) 
	{
		rlen += GenAidData(Aid_CWOnOff_Lte26_10M_S, 			(INT8U *)&dptr[rlen], (INT8U *)&(Sts->CWOnOff_Lte26_10M_S), 			1);
		if (GetiRoRcuType() == __MiBOS_IRO_MIMO) rlen += GenAidData(Aid_CWOnOff_Lte26_10M_M, 			(INT8U *)&dptr[rlen], (INT8U *)&(Sts->CWOnOff_Lte26_10M_M), 			1);
		rlen += GenAidData(Aid_CWFreq_Lte26_10M_S, 				(INT8U *)&dptr[rlen], (INT8U *)&(Sts->CWFreq_Lte26_10M_S[0]), 			4);
		if (GetiRoRcuType() == __MiBOS_IRO_MIMO) rlen += GenAidData(Aid_CWFreq_Lte26_10M_M, 			(INT8U *)&dptr[rlen], (INT8U *)&(Sts->CWFreq_Lte26_10M_M[0]), 			4);
	}

	if (AidParaCheckFunc(AidType, AID_TYPE_STATUS2_MEA)) 
	{
		rlen += GenAidData(Aid_RvsGain_Lte26_10M_S, 			(INT8U *)&dptr[rlen], (INT8U *)&(Sts->RvsGain_Lte26_10M_S), 			1);
		if (GetiRoRcuType() == __MiBOS_IRO_MIMO) rlen += GenAidData(Aid_RvsGain_Lte26_10M_M, 			(INT8U *)&dptr[rlen], (INT8U *)&(Sts->RvsGain_Lte26_10M_M), 			1);
	}	

	if (AidParaCheckFunc(AidType, AID_TYPE_CONFIG_CTRL)) 
	{
		rlen += GenAidData(Aid_RvsGainBalance_Lte26_10M_S, 		(INT8U *)&dptr[rlen], (INT8U *)&(Sts->RvsGainBalance_Lte26_10M_S), 		1);
		if (GetiRoRcuType() == __MiBOS_IRO_MIMO) rlen += GenAidData(Aid_RvsGainBalance_Lte26_10M_M, 	(INT8U *)&dptr[rlen], (INT8U *)&(Sts->RvsGainBalance_Lte26_10M_M), 		1);
	}

	if (AidParaCheckFunc(AidType, AID_TYPE_CONFIG_NCTRL))	//2015-10-12
	{
		rlen += GenAidData(Aid_MhsRoRcuDlState, 		(INT8U *)&dptr[rlen], (INT8U *)&(Sts->MhsRoRcuDlState[0]),			2);
		rlen += GenAidData(Aid_MhsRoDtuFwDlState, 		(INT8U *)&dptr[rlen], (INT8U *)&(Sts->MhsRoDtuFwDlState[0]),		2);
		rlen += GenAidData(Aid_MhsRoDtuFpga1DlState, 	(INT8U *)&dptr[rlen], (INT8U *)&(Sts->MhsRoDtuFpga1DlState[0]),		2);

		rlen += GenAidData(Aid_AmpDlState_2G_Lte08_S, 	(INT8U *)&dptr[rlen], (INT8U *)&(Sts->AmpDlState_2G_Lte08_S[0]),	2);
		if (GetiRoRcuType() == __MiBOS_IRO_MIMO) rlen += GenAidData(Aid_AmpDlState_Lte08_M, 		(INT8U *)&dptr[rlen], (INT8U *)&(Sts->AmpDlState_Lte08_M[0]),		2);
		rlen += GenAidData(Aid_AmpDlState_Lte18_S, 		(INT8U *)&dptr[rlen], (INT8U *)&(Sts->AmpDlState_Lte18_S[0]),		2);
		if (GetiRoRcuType() == __MiBOS_IRO_MIMO) rlen += GenAidData(Aid_AmpDlState_Lte18_M, 		(INT8U *)&dptr[rlen], (INT8U *)&(Sts->AmpDlState_Lte18_M[0]),		2);
		
		rlen += GenAidData(Aid_AmpDlState_WLte21_S, 	(INT8U *)&dptr[rlen], (INT8U *)&(Sts->AmpDlState_WLte21_S[0]),		2);
		if (GetiRoRcuType() == __MiBOS_IRO_MIMO) rlen += GenAidData(Aid_AmpDlState_WLte21_M, 		(INT8U *)&dptr[rlen], (INT8U *)&(Sts->AmpDlState_WLte21_M[0]),		2);
		rlen += GenAidData(Aid_AmpDlState_Lte26_S, 		(INT8U *)&dptr[rlen], (INT8U *)&(Sts->AmpDlState_Lte26_S[0]),		2);
		if (GetiRoRcuType() == __MiBOS_IRO_MIMO) rlen += GenAidData(Aid_AmpDlState_Lte26_M, 		(INT8U *)&dptr[rlen], (INT8U *)&(Sts->AmpDlState_Lte26_M[0]),		2);

		if (GetiRoRcuType() == __MiBOS_IRO_MIMO) 
		{
			rlen += GenAidData(Aid_MhsRoDtuFwDlState_M, 	(INT8U *)&dptr[rlen], (INT8U *)&(Sts->MhsRoDtuFwDlState_M[0]),		2);
			rlen += GenAidData(Aid_MhsRoDtuFpga1DlState_M, 	(INT8U *)&dptr[rlen], (INT8U *)&(Sts->MhsRoDtuFpga1DlState_M[0]),	2);
		}
		rlen += GenAidData(Aid_PsuDlState, 	(INT8U *)&dptr[rlen], (INT8U *)&(Sts->PsuDlState[0]),		2);
	}
	
	if (AidParaCheckFunc(AidType, AID_TYPE_STATUS2_MEA)) rlen += GenAidData(Aid_RvsSpuriousPayloadUse, 		(INT8U *)&dptr[rlen], (INT8U *)&(Sts->RvsSpuriousPayloadUse), 		2);

	if (AidParaCheckFunc(AidType, AID_TYPE_CONFIG_CTRL))	//2015-10-12
	{
		if (GetiRoRcuType() == __MiBOS_IRO_MIMO)
		{
			rlen += GenAidData(Aid_CWOnOff_2G_M, 				(INT8U *)&dptr[rlen], (INT8U *)&(Sts->CWOnOff_2G_M), 				1);			
			rlen += GenAidData(Aid_CWFreq_2G_M, 				(INT8U *)&dptr[rlen], (INT8U *)&(Sts->CWFreq_2G_M[0]), 				4);	
		}
	}

	if (AidParaCheckFunc(AidType, AID_TYPE_STATUS2_MEA)) rlen += GenAidData(Aid_RvsMDLSelfTestGainResult, 	(INT8U *)&dptr[rlen], (INT8U *)&(Sts->RvsMDLSelfTestGainResult), 	16);	//2017-03-13		//2017-03-10

	if (AidParaCheckFunc(AidType, AID_TYPE_STATUS2_MEA)) 
	{
		rlen += GenAidData(Aid_SpfVccBr0, 				(INT8U *)&dptr[rlen], (INT8U *)&(Sts->SpfVccBr0), 					2);
		rlen += GenAidData(Aid_SpfVccExt0, 				(INT8U *)&dptr[rlen], (INT8U *)&(Sts->SpfVccExt0), 					2);
		rlen += GenAidData(Aid_SpfTxBiasBr0, 			(INT8U *)&dptr[rlen], (INT8U *)&(Sts->SpfTxBiasBr0), 				2);
		rlen += GenAidData(Aid_SpfTxBiasExt0, 			(INT8U *)&dptr[rlen], (INT8U *)&(Sts->SpfTxBiasExt0), 				2);
	
		rlen += GenAidData(Aid_AirSpuriousPath, 		(INT8U *)&dptr[rlen], (INT8U *)&(Sts->AirSpuriousPath),				2);
		rlen += GenAidData(Aid_IntSpuriousPath, 		(INT8U *)&dptr[rlen], (INT8U *)&(Sts->IntSpuriousPath),				2);

		rlen += GenAidData(Aid_RvsGain_2G_M, 			(INT8U *)&dptr[rlen], (INT8U *)&(Sts->RvsGain_2G_M), 				1);

		//2021-09-24
		rlen += GenAidData(Aid_Rssi_Lte08_S, 			(INT8U *)&dptr[rlen], (INT8U *)&(Sts->Rssi_Lte08_S[0]),				2);
		rlen += GenAidData(Aid_Rssi_Lte18_S, 			(INT8U *)&dptr[rlen], (INT8U *)&(Sts->Rssi_Lte18_S[0]),				2);
		rlen += GenAidData(Aid_Rssi_3G_S, 				(INT8U *)&dptr[rlen], (INT8U *)&(Sts->Rssi_3G_S[0]),				2);		//2021-09-24:11-25
		rlen += GenAidData(Aid_Rssi_Lte21_S, 			(INT8U *)&dptr[rlen], (INT8U *)&(Sts->Rssi_Lte21_S[0]),				2);		//2021-09-24:11-25
		rlen += GenAidData(Aid_Rssi_Lte26_20M_S, 		(INT8U *)&dptr[rlen], (INT8U *)&(Sts->Rssi_Lte26_20M_S[0]),			2);
		rlen += GenAidData(Aid_Rssi_Lte26_10M_S, 		(INT8U *)&dptr[rlen], (INT8U *)&(Sts->Rssi_Lte26_10M_S[0]),			2);
		if (GetiRoRcuType() == __MiBOS_IRO_MIMO)
		{
			rlen += GenAidData(Aid_Rssi_Lte08_M, 			(INT8U *)&dptr[rlen], (INT8U *)&(Sts->Rssi_Lte08_M[0]),				2);
			rlen += GenAidData(Aid_Rssi_Lte18_M, 			(INT8U *)&dptr[rlen], (INT8U *)&(Sts->Rssi_Lte18_M[0]),				2);
			rlen += GenAidData(Aid_Rssi_3G_M, 				(INT8U *)&dptr[rlen], (INT8U *)&(Sts->Rssi_3G_M[0]),				2);	//2021-09-24:11-25
			rlen += GenAidData(Aid_Rssi_Lte21_M, 			(INT8U *)&dptr[rlen], (INT8U *)&(Sts->Rssi_Lte21_M[0]),				2);	//2021-09-24:11-25
			rlen += GenAidData(Aid_Rssi_Lte26_20M_M, 		(INT8U *)&dptr[rlen], (INT8U *)&(Sts->Rssi_Lte26_20M_M[0]),			2);
			rlen += GenAidData(Aid_Rssi_Lte26_10M_M, 		(INT8U *)&dptr[rlen], (INT8U *)&(Sts->Rssi_Lte26_10M_M[0]),			2);
		}
	}

		//2021-09-24
	if (AidParaCheckFunc(AidType, AID_TYPE_CONFIG_CTRL)) 
	{
		rlen += GenAidData(Aid_Rssi_High_Lte08_S, 		(INT8U *)&dptr[rlen], (INT8U *)&(Sts->Rssi_High_Lte08_S[0]),		2);
		rlen += GenAidData(Aid_Rssi_High_Lte18_S, 		(INT8U *)&dptr[rlen], (INT8U *)&(Sts->Rssi_High_Lte18_S[0]),		2);
		rlen += GenAidData(Aid_Rssi_High_3G_S, 			(INT8U *)&dptr[rlen], (INT8U *)&(Sts->Rssi_High_3G_S[0]),			2);	//2021-09-24:11-25
		rlen += GenAidData(Aid_Rssi_High_Lte21_S, 		(INT8U *)&dptr[rlen], (INT8U *)&(Sts->Rssi_High_Lte21_S[0]),		2);	//2021-09-24:11-25
		rlen += GenAidData(Aid_Rssi_High_Lte26_20M_S, 	(INT8U *)&dptr[rlen], (INT8U *)&(Sts->Rssi_High_Lte26_20M_S[0]),	2);
		rlen += GenAidData(Aid_Rssi_High_Lte26_10M_S, 	(INT8U *)&dptr[rlen], (INT8U *)&(Sts->Rssi_High_Lte26_10M_S[0]),	2);
		if (GetiRoRcuType() == __MiBOS_IRO_MIMO)
		{
			rlen += GenAidData(Aid_Rssi_High_Lte08_M, 		(INT8U *)&dptr[rlen], (INT8U *)&(Sts->Rssi_High_Lte08_M[0]),		2);
			rlen += GenAidData(Aid_Rssi_High_Lte18_M, 		(INT8U *)&dptr[rlen], (INT8U *)&(Sts->Rssi_High_Lte18_M[0]),		2);
			rlen += GenAidData(Aid_Rssi_High_3G_M, 			(INT8U *)&dptr[rlen], (INT8U *)&(Sts->Rssi_High_3G_M[0]),			2);	//2021-09-24:11-25
			rlen += GenAidData(Aid_Rssi_High_Lte21_M, 		(INT8U *)&dptr[rlen], (INT8U *)&(Sts->Rssi_High_Lte21_M[0]),		2);	//2021-09-24:11-25
			rlen += GenAidData(Aid_Rssi_High_Lte26_20M_M, 	(INT8U *)&dptr[rlen], (INT8U *)&(Sts->Rssi_High_Lte26_20M_M[0]),	2);
			rlen += GenAidData(Aid_Rssi_High_Lte26_10M_M, 	(INT8U *)&dptr[rlen], (INT8U *)&(Sts->Rssi_High_Lte26_10M_M[0]),	2);
		}
		rlen += GenAidData(Aid_Rssi_High_ContinueTime, 	(INT8U *)&dptr[rlen], (INT8U *)&(Sts->Rssi_High_ContinueTime[0]),	2);
		rlen += GenAidData(Aid_Rssi_High_Mode, 			(INT8U *)&dptr[rlen], (INT8U *)&(Sts->Rssi_High_Mode),				1);
	}

	if (AidParaCheckFunc(AidType, AID_TYPE_STATUS2_MEA)) rlen += GenAidData(Aid_FwdCalPwr_Lte26_10M_S, 		(INT8U *)&dptr[rlen], (INT8U *)&(Sts->FwdCalPwr_Lte26_10M_S[0]), 			2);
//2020-05-07 20pncr skts park.	if (AidParaCheckFunc(AidType, AID_TYPE_CONFIG_CTRL)) rlen += GenAidData(Aid_FwdOutDtuAttn_Lte26_10M_S, 	(INT8U *)&dptr[rlen], (INT8U *)&(Sts->FwdOutDtuAttn_Lte26_10M_S), 		1);

	if (GetiRoRcuType() == __MiBOS_IRO_MIMO)
	{
		if (AidParaCheckFunc(AidType, AID_TYPE_STATUS2_MEA)) rlen += GenAidData(Aid_FwdCalPwr_Lte26_10M_M, 		(INT8U *)&dptr[rlen], (INT8U *)&(Sts->FwdCalPwr_Lte26_10M_M[0]), 			2);
//2020-05-07 20pncr skts park.		if (AidParaCheckFunc(AidType, AID_TYPE_CONFIG_CTRL)) rlen += GenAidData(Aid_FwdOutDtuAttn_Lte26_10M_M, 	(INT8U *)&dptr[rlen], (INT8U *)&(Sts->FwdOutDtuAttn_Lte26_10M_M), 		1);
	}

	if (AidParaCheckFunc(AidType, AID_TYPE_STATUS2_MEA)) rlen += GenAidData(Aid_FwdPwr_Lte26_20M_10M_S, 		(INT8U *)&dptr[rlen], (INT8U *)&(Sts->FwdPwr_Lte26_20M_10M_S[0]), 			2);
	if (AidParaCheckFunc(AidType, AID_TYPE_CONFIG_CTRL)) 
	{
		rlen += GenAidData(Aid_FwdOutUpperLmt_Lte26_20M_10M_S, 		(INT8U *)&dptr[rlen], (INT8U *)&(Sts->FwdOutUpperLmt_Lte26_20M_10M_S[0]), 			2);
		rlen += GenAidData(Aid_FwdOutLowerLmt_Lte26_20M_10M_S, 		(INT8U *)&dptr[rlen], (INT8U *)&(Sts->FwdOutLowerLmt_Lte26_20M_10M_S[0]), 			2);
		rlen += GenAidData(Aid_FwdOutAttn_Lte26_20M_10M_S, 			(INT8U *)&dptr[rlen], (INT8U *)&(Sts->FwdOutAttn_Lte26_20M_10M_S), 					1);
	}

	if (GetiRoRcuType() == __MiBOS_IRO_MIMO)		//2016-09-02
	{
		if (AidParaCheckFunc(AidType, AID_TYPE_STATUS2_MEA)) rlen += GenAidData(Aid_FwdPwr_Lte26_20M_10M_M, 		(INT8U *)&dptr[rlen], (INT8U *)&(Sts->FwdPwr_Lte26_20M_10M_M[0]), 			2);
	}

	if (AidParaCheckFunc(AidType, AID_TYPE_CONFIG_CTRL)) 
	{
		if (GetiRoRcuType() == __MiBOS_IRO_MIMO)		//2016-09-02
		{
			rlen += GenAidData(Aid_FwdOutUpperLmt_Lte26_20M_10M_M, 		(INT8U *)&dptr[rlen], (INT8U *)&(Sts->FwdOutUpperLmt_Lte26_20M_10M_M[0]), 			2);
			rlen += GenAidData(Aid_FwdOutLowerLmt_Lte26_20M_10M_M, 		(INT8U *)&dptr[rlen], (INT8U *)&(Sts->FwdOutLowerLmt_Lte26_20M_10M_M[0]), 			2);
			rlen += GenAidData(Aid_FwdOutAttn_Lte26_20M_10M_M, 			(INT8U *)&dptr[rlen], (INT8U *)&(Sts->FwdOutAttn_Lte26_20M_10M_M), 					1);
		}
#ifdef NEVER	//2020-05-07 20pncr skts park.
		rlen += GenAidData(Aid_FwdOutDtuAttn_Lte18_S, 				(INT8U *)&dptr[rlen], (INT8U *)&(Sts->FwdOutDtuAttn_Lte18_S), 						1);
		if (GetiRoRcuType() == __MiBOS_IRO_MIMO)		//2016-09-02
		{
			rlen += GenAidData(Aid_FwdOutDtuAttn_Lte18_M, 				(INT8U *)&dptr[rlen], (INT8U *)&(Sts->FwdOutDtuAttn_Lte18_M), 						1);
		}
#endif /* NEVER */
	}
	if (AidParaCheckFunc(AidType, AID_TYPE_STATUS2_MEA)) 
	{
		rlen += GenAidData(Aid_FwdOutVariAttn_WLte21_S, 			(INT8U *)&dptr[rlen], (INT8U *)&(Sts->FwdOutVariAttn_WLte21_S), 					1);
		if (GetiRoRcuType() == __MiBOS_IRO_MIMO) rlen += GenAidData(Aid_FwdOutVariAttn_WLte21_M, 			(INT8U *)&dptr[rlen], (INT8U *)&(Sts->FwdOutVariAttn_WLte21_M), 					1);
		rlen += GenAidData(Aid_FwdOutVariAttn_2G_Lte08_S, 			(INT8U *)&dptr[rlen], (INT8U *)&(Sts->FwdOutVariAttn_2G_Lte08_S), 					1);
		if (GetiRoRcuType() == __MiBOS_IRO_MIMO) rlen += GenAidData(Aid_FwdOutVariAttn_Lte08_M	, 			(INT8U *)&dptr[rlen], (INT8U *)&(Sts->FwdOutVariAttn_Lte08_M), 						1);
		rlen += GenAidData(Aid_FwdOutVariAttn_Lte18_S	, 			(INT8U *)&dptr[rlen], (INT8U *)&(Sts->FwdOutVariAttn_Lte18_S), 						1);
		if (GetiRoRcuType() == __MiBOS_IRO_MIMO) rlen += GenAidData(Aid_FwdOutVariAttn_Lte18_M	, 			(INT8U *)&dptr[rlen], (INT8U *)&(Sts->FwdOutVariAttn_Lte18_M), 						1);
		rlen += GenAidData(Aid_FwdOutVariAttn_Lte26_20M_10M_S	, 	(INT8U *)&dptr[rlen], (INT8U *)&(Sts->FwdOutVariAttn_Lte26_20M_10M_S), 				1);
		if (GetiRoRcuType() == __MiBOS_IRO_MIMO) rlen += GenAidData(Aid_FwdOutVariAttn_Lte26_20M_10M_M	, 	(INT8U *)&dptr[rlen], (INT8U *)&(Sts->FwdOutVariAttn_Lte26_20M_10M_M), 				1);
	}

#ifdef NEVER	//2020-05-07 20pncr skts park.
	if (AidParaCheckFunc(AidType, AID_TYPE_CONFIG_CTRL)) 
	{
		if (GetiRoRcuType() == __MiBOS_IRO_MIMO) rlen += GenAidData(Aid_FwdOutDtuAttn_Lte08_M, 				(INT8U *)&dptr[rlen], (INT8U *)&(Sts->FwdOutDtuAttn_Lte08_M), 						1);
	}	
#endif /* NEVER */
	///////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////
	//Internal AID
	///////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////
	if (AidParaCheckFunc(AidType, AID_TYPE_ALL))
	{
		rlen += GenAidData(Aid_TempCompOnOff,				(INT8U *)&dptr[rlen], (INT8U *)&(Sts->TempCompOnOff[0]),				PAU_TOTAL_INX_MAX);
		rlen += GenAidData(Aid_TempOffset,					(INT8U *)&dptr[rlen], (INT8U *)&(Sts->TempOffset),						1);
		rlen += GenAidData(Aid_RCUAddVer,					(INT8U *)&dptr[rlen], (INT8U *)&(Sts->RCUAddVer),						1);
		if (GetiRoRcuType() == __MiBOS_IRO_MIMO) 
		{
			rlen += GenAidData(Aid_ODUVer,						(INT8U *)&dptr[rlen], (INT8U *)&(Sts->ODUVer[0]),						2);
			rlen += GenAidData(Aid_FPGAVer, 					(INT8U *)&dptr[rlen], (INT8U *)&(Sts->FPGAVer[0]),						2);
		}

		rlen += GenAidData(Aid_AlarmMask,					(INT8U *)&dptr[rlen], (INT8U *)&(Sts->AlarmMask),						1);
	}
	
	if (AidParaCheckFunc(AidType, AID_TYPE_STATUS2_MEA)) 
	{
		rlen += GenAidData(Aid_ModuleTemp,					(INT8U *)&dptr[rlen], (INT8U *)&(Sts->ModuleTemp[0]),					PAU_TOTAL_INX_MAX);
	}

	if (AidParaCheckFunc(AidType, AID_TYPE_ALL))
	{
		rlen += GenAidData(Aid_ApdDpdVer,					(INT8U *)&dptr[rlen], (INT8U *)&(Sts->ApdDpdVer), 						(2*DTU_MAX)); 

		rlen += GenAidData(Aid_FpgaFrameID,					(INT8U *)&dptr[rlen], (INT8U *)&(Sts->FpgaFrameID[0]), 					(3*DTU_MAX)); 
		rlen += GenAidData(Aid_RcuIP,						(INT8U *)&dptr[rlen], (INT8U *)&(Sts->RcuIP[0]), 						4); 
		rlen += GenAidData(Aid_RcuMac,						(INT8U *)&dptr[rlen], (INT8U *)&(Sts->RcuMac[0]), 						6); 
		rlen += GenAidData(Aid_FpgaIP,						(INT8U *)&dptr[rlen], (INT8U *)&(Sts->FpgaIP[0]), 						(4*DTU_MAX));  
		rlen += GenAidData(Aid_FpagMac,						(INT8U *)&dptr[rlen], (INT8U *)&(Sts->FpagMac[0]), 						(6*DTU_MAX));  
		rlen += GenAidData(Aid_IDStatus, 					(INT8U *)&dptr[rlen], (INT8U *)&(Sts->IDStatus), 						1);
		rlen += GenAidData(Aid_Note, 						(INT8U *)&dptr[rlen], (INT8U *)&(Sts->Note[0]), 						100);		//2017-03-15 Note

		rlen += GenAidData(Aid_DigPwrVolt, 					(INT8U *)&dptr[rlen], (INT8U *)&(Sts->DigPwrVolt), 						(sizeof(ST_DigPwrVolt)*DTU_MAX));

		rlen += GenAidData(Aid_PauSwSts, 					(INT8U *)&dptr[rlen], (INT8U *)&(Sts->PauSwSts), 						1);
		rlen += GenAidData(Aid_DacsFanSpeed1, 				(INT8U *)&dptr[rlen], (INT8U *)&(Sts->PsuFanSpeed), 					2);
		rlen += GenAidData(Aid_DacsFanSpeed1Alarm, 			(INT8U *)&dptr[rlen], (INT8U *)&(Sts->PsuFanAlm), 						2);

		rlen += GenAidData(Aid_DoorOpenFrontAlarm, 			(INT8U *)&dptr[rlen], (INT8U *)&(Sts->DoorOpenFrontAlarm[0]), 			(1*DTU_DOOR_MAX)); 

		rlen += GenAidData(Aid_AcInVolt, 					(INT8U *)&dptr[rlen], (INT8U *)&(Sts->AcInVolt), 						2);
		rlen += GenAidData(Aid_DcOutVolt, 					(INT8U *)&dptr[rlen], (INT8U *)&(Sts->DcOutVolt), 						6);
		rlen += GenAidData(Aid_BatteryVolt, 				(INT8U *)&dptr[rlen], (INT8U *)&(Sts->BatteryVolt), 					2);
		rlen += GenAidData(Aid_LoadCurrent, 				(INT8U *)&dptr[rlen], (INT8U *)&(Sts->LoadCurrent), 					6);

		rlen += GenAidData(Aid_UvAcAlarm, 					(INT8U *)&dptr[rlen], (INT8U *)&(Sts->UvAcAlarm), 						1);
		rlen += GenAidData(Aid_DcOvAlarm, 					(INT8U *)&dptr[rlen], (INT8U *)&(Sts->DcOvAlarm), 						3);
		rlen += GenAidData(Aid_DcUvAlarm, 					(INT8U *)&dptr[rlen], (INT8U *)&(Sts->DcUvAlarm), 						3);
		rlen += GenAidData(Aid_DcOcAlarm, 					(INT8U *)&dptr[rlen], (INT8U *)&(Sts->DcOcAlarm), 						3);

		rlen += GenAidData(Aid_GuiID, 						(INT8U *)&dptr[rlen], (INT8U *)&(Sts->GuiID[0]), 				   	 	11);
		rlen += GenAidData(Aid_GuiPassWord, 				(INT8U *)&dptr[rlen], (INT8U *)&(Sts->GuiPassWord[0]), 					11);

		rlen += GenAidData(Aid_FrameIdTxSend,				(INT8U *)&dptr[rlen], (INT8U *)&(Sts->FrameIdTxSend[0]), 				(3*DTU_MAX)); 
		rlen += GenAidData(Aid_FrameIdRxRecv,				(INT8U *)&dptr[rlen], (INT8U *)&(Sts->FrameIdRxRecv[0]), 				(3*DTU_MAX)); 
		rlen += GenAidData(Aid_FrameIdRxSend,				(INT8U *)&dptr[rlen], (INT8U *)&(Sts->FrameIdRxSend[0]), 				(3*DTU_MAX)); 

		rlen += GenAidData(Aid_NodeName,					(INT8U *)&dptr[rlen], (INT8U *)&(Sts->NodeName[0]), 					Sts->NodeNameLen);
		
		rlen += GenAidData(Aid_DtuFanAlm,					(INT8U *)&dptr[rlen], (INT8U *)&(Sts->DtuFanAlm[0]), 					4); 

		rlen += GenAidData(Aid_TotalSumPwr, 				(INT8U *)&dptr[rlen], (INT8U *)&(Sts->TotalSumPwr[0]), 					4);
		rlen += GenAidData(Aid_RealPwr, 					(INT8U *)&dptr[rlen], (INT8U *)&(Sts->RealPwr[0]), 						2);
		rlen += GenAidData(Aid_OneHourAvgPwr, 				(INT8U *)&dptr[rlen], (INT8U *)&(Sts->OneHourAvgPwr[0]), 				2);
		rlen += GenAidData(Aid_OneDayAvgPwr, 				(INT8U *)&dptr[rlen], (INT8U *)&(Sts->OneDayAvgPwr[0]), 				2);
		rlen += GenAidData(Aid_OneWeekAvgPwr, 				(INT8U *)&dptr[rlen], (INT8U *)&(Sts->OneWeekAvgPwr[0]), 				2);
		rlen += GenAidData(Aid_MonthAvgPwr, 				(INT8U *)&dptr[rlen], (INT8U *)&(Sts->MonthAvgPwr[0]), 					(2*12));
	}

	if (AidParaCheckFunc(AidType, AID_TYPE_STATUS2_MEA))
	{
		rlen += GenAidData(Aid_PsuTemp, 					(INT8U *)&dptr[rlen], (INT8U *)&(Sts->PsuTemp), 						1);
	}

	if (AidParaCheckFunc(AidType, AID_TYPE_ALL))
	{
		rlen += GenAidData(Aid_RcuCpuDutyCycle, 			(INT8U *)&dptr[rlen], (INT8U *)&(Sts->RcuCpuDutyCycle), 				1);
		rlen += GenAidData(Aid_DtuCpuDutyCycle, 			(INT8U *)&dptr[rlen], (INT8U *)&(Sts->DtuCpuDutyCycle[0]), 				2);

		rlen += GenAidData(Aid_PsuHighTempAlm, 				(INT8U *)&dptr[rlen], (INT8U *)&(Sts->PsuHighTempAlm), 					1);
		rlen += GenAidData(Aid_PsuHighTempSdAlm, 			(INT8U *)&dptr[rlen], (INT8U *)&(Sts->PsuHighTempSdAlm), 				1);
		rlen += GenAidData(Aid_PsuRipple_5_6V, 				(INT8U *)&dptr[rlen], (INT8U *)&(Sts->PsuRipple_5_6V), 					1);
		rlen += GenAidData(Aid_OvAcAlarm, 					(INT8U *)&dptr[rlen], (INT8U *)&(Sts->OvAcAlarm), 						1);

		rlen += GenAidData(Aid_SystemBarCode,				(INT8U *)&dptr[rlen], (INT8U *)&(Sts->SystemBarCode[0]), 				Sts->SystemBarCodeLen);

		rlen += GenAidData(Aid_DelayMeasureVal,				(INT8U *)&dptr[rlen], (INT8U *)&(Sts->DelayMeasureVal[0]), 				6); 
		
	}

	//2016-07-19 Check
//2016-10-31	if (AidParaCheckFunc(AidType, AID_TYPE_STATUS2_MEA)) 
	
	if (AidParaCheckFunc(AidType, AID_TYPE_ALL)) rlen += GenAidData(Aid_OpticSw, 					(INT8U *)&dptr[rlen], (INT8U *)&(Sts->OpticSw), 					1);

	if (AidParaCheckFunc(AidType, AID_TYPE_STATUS2_MEA)) 
	{
		rlen += GenAidData(Aid_BIPError0Cnt,				(INT8U *)&dptr[rlen], (INT8U *)&(Sts->BIPError0Cnt[0]), 				2);  
		rlen += GenAidData(Aid_ExtBIPError0Cnt,				(INT8U *)&dptr[rlen], (INT8U *)&(Sts->ExtBIPError0Cnt[0]), 				2); 
		if (GetiRoRcuType() == __MiBOS_IRO_MIMO)	rlen += GenAidData(Aid_ExtBIPError1Cnt,				(INT8U *)&dptr[rlen], (INT8U *)&(Sts->ExtBIPError1Cnt[0]), 				2); 
		if (GetiRoRcuType() == __MiBOS_IRO_MIMO)	rlen += GenAidData(Aid_ExtBIPError2Cnt,				(INT8U *)&dptr[rlen], (INT8U *)&(Sts->ExtBIPError2Cnt[0]), 				2); 
	}

	if (AidParaCheckFunc(AidType, AID_TYPE_ALL)) 
	{
//		rlen += GenAidData(Aid_TS2ReturnOnOff,				(INT8U *)&dptr[rlen], (INT8U *)&(Sts->TS2ReturnOnOff[0]),				(3*DTU_MAX));  

		rlen += GenAidData(Aid_DPDOnOff_Lte18_S, 			(INT8U *)&dptr[rlen], (INT8U *)&(Sts->DPDOnOff_Lte18_S), 			1);
		rlen += GenAidData(Aid_DPDStatus_Lte18_S, 			(INT8U *)&dptr[rlen], (INT8U *)&(Sts->DPDStatus_Lte18_S), 			1);

		if (GetiRoRcuType() == __MiBOS_IRO_MIMO)	rlen += GenAidData(Aid_DPDOnOff_Lte18_M, 			(INT8U *)&dptr[rlen], (INT8U *)&(Sts->DPDOnOff_Lte18_M), 			1);
		if (GetiRoRcuType() == __MiBOS_IRO_MIMO)	rlen += GenAidData(Aid_DPDStatus_Lte18_M, 			(INT8U *)&dptr[rlen], (INT8U *)&(Sts->DPDStatus_Lte18_M), 			1);

		rlen += GenAidData(Aid_DPDErrStatus_Lte18_S, 		(INT8U *)&dptr[rlen], (INT8U *)&(Sts->DPDErrStatus_Lte18_S), 		2);
		if (GetiRoRcuType() == __MiBOS_IRO_MIMO)	rlen += GenAidData(Aid_DPDErrStatus_Lte18_M, 		(INT8U *)&dptr[rlen], (INT8U *)&(Sts->DPDErrStatus_Lte18_M), 		2);

//		rlen += GenAidData(Aid_DigFeedBackPwr_Lte18_S, 		(INT8U *)&dptr[rlen], (INT8U *)&(Sts->DigFeedBackPwr_Lte18_S), 		2);
//		rlen += GenAidData(Aid_DigFeedBackPwr_Lte18_M, 		(INT8U *)&dptr[rlen], (INT8U *)&(Sts->DigFeedBackPwr_Lte18_M), 		2);

		rlen += GenAidData(Aid_AmpFeedBackTempAtt, 			(INT8U *)&dptr[rlen], (INT8U *)&(Sts->AmpFeedBackTempAtt), 			8);
		rlen += GenAidData(Aid_AmpFeedBackPwr, 				(INT8U *)&dptr[rlen], (INT8U *)&(Sts->AmpFeedBackPwr), 				16);
		rlen += GenAidData(Aid_AmpFeedBackPwrOffset, 		(INT8U *)&dptr[rlen], (INT8U *)&(Sts->AmpFeedBackPwrOffset), 		8);
	}

	if (AidParaCheckFunc(AidType, AID_TYPE_STATUS2_MEA)) 
	{
		rlen += GenAidData(Aid_AmpFeedBackAtt, 				(INT8U *)&dptr[rlen], (INT8U *)&(Sts->AmpFeedBackAtt), 				8);
		rlen += GenAidData(Aid_AmpFeedBackAttOffset, 		(INT8U *)&dptr[rlen], (INT8U *)&(Sts->AmpFeedBackAttOffset), 		8);
	}

	if (AidParaCheckFunc(AidType, AID_TYPE_ALL)) 
	{
		rlen += GenAidData(Aid_DPDOnOff_Lte21_S, 			(INT8U *)&dptr[rlen], (INT8U *)&(Sts->DPDOnOff_Lte21_S), 			1);
		if (GetiRoRcuType() == __MiBOS_IRO_MIMO)	rlen += GenAidData(Aid_DPDOnOff_Lte21_M, 			(INT8U *)&dptr[rlen], (INT8U *)&(Sts->DPDOnOff_Lte21_M), 			1);
		rlen += GenAidData(Aid_DPDOnOff_Lte26_S, 			(INT8U *)&dptr[rlen], (INT8U *)&(Sts->DPDOnOff_Lte26_S), 			1);
		if (GetiRoRcuType() == __MiBOS_IRO_MIMO)	rlen += GenAidData(Aid_DPDOnOff_Lte26_M, 			(INT8U *)&dptr[rlen], (INT8U *)&(Sts->DPDOnOff_Lte26_M), 			1);

		rlen += GenAidData(Aid_DPDStatus_Lte21_S, 			(INT8U *)&dptr[rlen], (INT8U *)&(Sts->DPDStatus_Lte21_S), 			1);
		if (GetiRoRcuType() == __MiBOS_IRO_MIMO)	rlen += GenAidData(Aid_DPDStatus_Lte21_M, 			(INT8U *)&dptr[rlen], (INT8U *)&(Sts->DPDStatus_Lte21_M), 			1);
		rlen += GenAidData(Aid_DPDStatus_Lte26_S, 			(INT8U *)&dptr[rlen], (INT8U *)&(Sts->DPDStatus_Lte26_S), 			1);
		if (GetiRoRcuType() == __MiBOS_IRO_MIMO)	rlen += GenAidData(Aid_DPDStatus_Lte26_M, 			(INT8U *)&dptr[rlen], (INT8U *)&(Sts->DPDStatus_Lte26_M), 			1);

		rlen += GenAidData(Aid_DPDErrStatus_Lte21_S, 		(INT8U *)&dptr[rlen], (INT8U *)&(Sts->DPDErrStatus_Lte21_S), 		2);
		if (GetiRoRcuType() == __MiBOS_IRO_MIMO)	rlen += GenAidData(Aid_DPDErrStatus_Lte21_M, 		(INT8U *)&dptr[rlen], (INT8U *)&(Sts->DPDErrStatus_Lte21_M), 		2);
		rlen += GenAidData(Aid_DPDErrStatus_Lte26_S, 		(INT8U *)&dptr[rlen], (INT8U *)&(Sts->DPDErrStatus_Lte26_S), 		2);
		if (GetiRoRcuType() == __MiBOS_IRO_MIMO)	rlen += GenAidData(Aid_DPDErrStatus_Lte26_M, 		(INT8U *)&dptr[rlen], (INT8U *)&(Sts->DPDErrStatus_Lte26_M), 		2);

//		rlen += GenAidData(Aid_DigFeedBackPwr_Lte21_S, 		(INT8U *)&dptr[rlen], (INT8U *)&(Sts->DigFeedBackPwr_Lte21_S), 		2);
//		rlen += GenAidData(Aid_DigFeedBackPwr_Lte21_M, 		(INT8U *)&dptr[rlen], (INT8U *)&(Sts->DigFeedBackPwr_Lte21_M), 		2);
//		rlen += GenAidData(Aid_DigFeedBackPwr_Lte26_S, 		(INT8U *)&dptr[rlen], (INT8U *)&(Sts->DigFeedBackPwr_Lte26_S), 		2);
//		rlen += GenAidData(Aid_DigFeedBackPwr_Lte26_M, 		(INT8U *)&dptr[rlen], (INT8U *)&(Sts->DigFeedBackPwr_Lte26_M), 		2);

		rlen += GenAidData(Aid_FwdFPGADelaySet_Lte21_S, 	(INT8U *)&dptr[rlen], (INT8U *)&(Sts->FwdFPGADelaySet_Lte21_S), 	2);
		if (GetiRoRcuType() == __MiBOS_IRO_MIMO)	rlen += GenAidData(Aid_FwdFPGADelaySet_Lte21_M, 	(INT8U *)&dptr[rlen], (INT8U *)&(Sts->FwdFPGADelaySet_Lte21_M), 	2);
		rlen += GenAidData(Aid_FwdFPGADelaySet_Lte26_20M_S, (INT8U *)&dptr[rlen], (INT8U *)&(Sts->FwdFPGADelaySet_Lte26_20M_S), 2);
		if (GetiRoRcuType() == __MiBOS_IRO_MIMO)	rlen += GenAidData(Aid_FwdFPGADelaySet_Lte26_20M_M, (INT8U *)&dptr[rlen], (INT8U *)&(Sts->FwdFPGADelaySet_Lte26_20M_M), 2);

		rlen += GenAidData(Aid_Rvs0FPGADelaySet_Lte21_S, 	(INT8U *)&dptr[rlen], (INT8U *)&(Sts->RvsFPGADelaySet_Lte21_S), 	2);
		if (GetiRoRcuType() == __MiBOS_IRO_MIMO)	rlen += GenAidData(Aid_Rvs1FPGADelaySet_Lte21_M, 	(INT8U *)&dptr[rlen], (INT8U *)&(Sts->RvsFPGADelaySet_Lte21_M), 	2);
		rlen += GenAidData(Aid_Rvs0FPGADelaySet_Lte26_20M_S,(INT8U *)&dptr[rlen], (INT8U *)&(Sts->RvsFPGADelaySet_Lte26_20M_S),	2);
		if (GetiRoRcuType() == __MiBOS_IRO_MIMO)	rlen += GenAidData(Aid_Rvs1FPGADelaySet_Lte26_20M_M,(INT8U *)&dptr[rlen], (INT8U *)&(Sts->RvsFPGADelaySet_Lte26_20M_M),	2);

		rlen += GenAidData(Aid_OptReset, 					(INT8U *)&dptr[rlen], (INT8U *)&(Sts->OptReset), 					(1*DTU_MAX));
	}

	if (AidParaCheckFunc(AidType, AID_TYPE_STATUS2_MEA)) 
	{
		rlen += GenAidData(Aid_Opt0Alarm, 					(INT8U *)&dptr[rlen], (INT8U *)&(Sts->Opt0Alarm), 					1);
		rlen += GenAidData(Aid_ExtOpt0Alarm, 				(INT8U *)&dptr[rlen], (INT8U *)&(Sts->ExtOpt0Alarm), 				1);
		if (GetiRoRcuType() == __MiBOS_IRO_MIMO)	rlen += GenAidData(Aid_ExtOpt1Alarm, 				(INT8U *)&dptr[rlen], (INT8U *)&(Sts->ExtOpt1Alarm), 				1);
//2020-07-27 SKTS PARK		if (GetiRoRcuType() == __MiBOS_IRO_MIMO)	rlen += GenAidData(Aid_ExtOpt2Alarm, 				(INT8U *)&dptr[rlen], (INT8U *)&(Sts->ExtOpt2Alarm), 				1);

		rlen += GenAidData(Aid_Bip0SumCnt,					(INT8U *)&dptr[rlen], (INT8U *)&(Sts->Bip0SumCnt[0]), 				4); 
		rlen += GenAidData(Aid_ExtBip0SumCnt,				(INT8U *)&dptr[rlen], (INT8U *)&(Sts->ExtBip0SumCnt[0]), 			4); 
		if (GetiRoRcuType() == __MiBOS_IRO_MIMO)	rlen += GenAidData(Aid_ExtBip1SumCnt,				(INT8U *)&dptr[rlen], (INT8U *)&(Sts->ExtBip1SumCnt[0]), 			4); 
	}

	if (AidParaCheckFunc(AidType, AID_TYPE_ALL)) 
	{
		rlen += GenAidData(Aid_SfpTxPwr_5G, 				(INT8U *)&dptr[rlen], (INT8U *)&(Sts->SfpTxPwr_5G), 				(4*DTU_MAX)); 
		rlen += GenAidData(Aid_SfpAlarmFlag_5G, 			(INT8U *)&dptr[rlen], (INT8U *)&(Sts->SfpAlarmFlag_5G), 			(4*DTU_MAX)); 
		rlen += GenAidData(Aid_SfpWarningFlag_5G, 			(INT8U *)&dptr[rlen], (INT8U *)&(Sts->SfpWarningFlag_5G), 			(4*DTU_MAX)); 

		rlen += GenAidData(Aid_TempOdu, 					(INT8U *)&dptr[rlen], (INT8U *)&(Sts->TempOdu), 					(2*DTU_MAX));
//		rlen += GenAidData(Aid_DigLock_Pll10M, 				(INT8U *)&dptr[rlen], (INT8U *)&(Sts->DigLock_Pll10M), 				(1*DTU_MAX));
//		rlen += GenAidData(Aid_DigLock_AD9516, 				(INT8U *)&dptr[rlen], (INT8U *)&(Sts->DigLock_AD9516), 				(1*DTU_MAX));
		rlen += GenAidData(Aid_DigLock_FpgaDcmCore, 		(INT8U *)&dptr[rlen], (INT8U *)&(Sts->DigLock_FpgaDcmCore), 		(1*DTU_MAX));
//		rlen += GenAidData(Aid_DigLock_Hmc1063, 			(INT8U *)&dptr[rlen], (INT8U *)&(Sts->DigLock_Hmc1063), 			(1*DTU_MAX));
	}
	
//2020-07-27 SKTS PARK	if (AidParaCheckFunc(AidType, AID_TYPE_STATUS2_MEA)) 
//2020-07-27 SKTS PARK	{
//2020-07-27 SKTS PARK		if (GetiRoRcuType() == __MiBOS_IRO_MIMO)	rlen += GenAidData(Aid_ExtBip2SumCnt,				(INT8U *)&dptr[rlen], (INT8U *)&(Sts->ExtBip2SumCnt[0]), 			4); 
//2020-07-27 SKTS PARK	}

	if (AidParaCheckFunc(AidType, AID_TYPE_ALL)) 
	{
		rlen += GenAidData(Aid_RoInstallCnt, 				(INT8U *)&dptr[rlen], (INT8U *)&(Sts->RoInstallCnt), 				1);

		rlen += GenAidData(Aid_Fwd0DigInPwr, 				(INT8U *)&dptr[rlen], (INT8U *)&(Sts->Fwd0DigInPwr), 				10);
		rlen += GenAidData(Aid_Fwd1DigInPwr, 				(INT8U *)&dptr[rlen], (INT8U *)&(Sts->Fwd1DigInPwr), 				10);

		rlen += GenAidData(Aid_iRoInstallInformation,		(INT8U *)&dptr[rlen], (INT8U *)&(Sts->iRoInstallInformation),	    40); 
		if ((NodeType == NP_SERIAL_GUI) || (NodeType == NP_UDP_UNDEFINE))
		{
			rlen += GenAidData(Aid_iTreeSts,				(INT8U *)&dptr[rlen], (INT8U *)&(Sts->iTreeSts),					72); 
		}
	}
	
	if (AidParaCheckFunc(AidType, AID_TYPE_STATUS2_MEA)) 
	{
		rlen += GenAidData(Aid_Rvs0InPwr,					(INT8U *)&dptr[rlen], (INT8U *)&(Sts->Rvs0InPwr),					16); 
		rlen += GenAidData(Aid_Rvs0InPwrOffset,				(INT8U *)&dptr[rlen], (INT8U *)&(Sts->Rvs0InPwrOffset),				8); 
	}

	if (AidParaCheckFunc(AidType, AID_TYPE_ALL)) 
	{
		rlen += GenAidData(Aid_Rvs0InALCLvl,				(INT8U *)&dptr[rlen], (INT8U *)&(Sts->Rvs0InALCLvl),				16); 
		rlen += GenAidData(Aid_Rvs0InALCOnOff,				(INT8U *)&dptr[rlen], (INT8U *)&(Sts->Rvs0InALCOnOff),				8); 
		rlen += GenAidData(Aid_Rvs0SDLvl,					(INT8U *)&dptr[rlen], (INT8U *)&(Sts->Rvs0SDLvl),					16);
	}
	
	if (AidParaCheckFunc(AidType, AID_TYPE_STATUS2_MEA)) 
	{
		rlen += GenAidData(Aid_Rvs0Attn,					(INT8U *)&dptr[rlen], (INT8U *)&(Sts->Rvs0Attn),					8); 
		rlen += GenAidData(Aid_Rvs0OffsetAttn,				(INT8U *)&dptr[rlen], (INT8U *)&(Sts->Rvs0OffsetAttn),				8); 
	}
	
	if (AidParaCheckFunc(AidType, AID_TYPE_ALL)) 
	{
		rlen += GenAidData(Aid_Rvs0DtuTempAttn,				(INT8U *)&dptr[rlen], (INT8U *)&(Sts->Rvs0DtuTempAttn),				8); 
	}

	if (AidParaCheckFunc(AidType, AID_TYPE_STATUS2_MEA)) 
	{
		rlen += GenAidData(Aid_Rvs1InPwr,					(INT8U *)&dptr[rlen], (INT8U *)&(Sts->Rvs1InPwr),					4); 
		rlen += GenAidData(Aid_Rvs1InPwrOffset,				(INT8U *)&dptr[rlen], (INT8U *)&(Sts->Rvs1InPwrOffset),				2); 
	}

	if (AidParaCheckFunc(AidType, AID_TYPE_ALL)) 
	{
		rlen += GenAidData(Aid_Rvs1InALCLvl,				(INT8U *)&dptr[rlen], (INT8U *)&(Sts->Rvs1InALCLvl),				4); 
		rlen += GenAidData(Aid_Rvs1InALCOnOff,				(INT8U *)&dptr[rlen], (INT8U *)&(Sts->Rvs1InALCOnOff),				2); 
		rlen += GenAidData(Aid_Rvs1SDLvl,					(INT8U *)&dptr[rlen], (INT8U *)&(Sts->Rvs1SDLvl),					4);
	}
	
	if (AidParaCheckFunc(AidType, AID_TYPE_STATUS2_MEA)) 
	{
		rlen += GenAidData(Aid_Rvs1Attn,					(INT8U *)&dptr[rlen], (INT8U *)&(Sts->Rvs1Attn),					2); 
		rlen += GenAidData(Aid_Rvs1OffsetAttn,				(INT8U *)&dptr[rlen], (INT8U *)&(Sts->Rvs1OffsetAttn),				2); 
	}
	
#ifdef NEVER
	if (AidParaCheckFunc(AidType, AID_TYPE_ALL)) 
	{
		rlen += GenAidData(Aid_Rvs1DtuTempAttn,				(INT8U *)&dptr[rlen], (INT8U *)&(Sts->Rvs1DtuTempAttn),				2); 
	}
#endif /* NEVER */


	if (AidParaCheckFunc(AidType, AID_TYPE_ALL)) 
	{
		//rlen += GenAidData(Aid_FwdDigPwr,					(INT8U *)&dptr[rlen], (INT8U *)&(Sts->FwdDigPwr),				   12);  
		rlen += GenAidData(Aid_FwdPwrOffset,				(INT8U *)&dptr[rlen], (INT8U *)&(Sts->FwdPwrOffset),				8); 
	}
	
	if (AidParaCheckFunc(AidType, AID_TYPE_STATUS2_MEA)) rlen += GenAidData(Aid_FwdOffsetAttn,				(INT8U *)&dptr[rlen], (INT8U *)&(Sts->FwdOffsetAttn),				8); 

	if (AidParaCheckFunc(AidType, AID_TYPE_ALL)) 
	{
		rlen += GenAidData(Aid_FwdDtuTempAttn,				(INT8U *)&dptr[rlen], (INT8U *)&(Sts->FwdDtuTempAttn),				8); 

		rlen += GenAidData(Aid_FwdFPGADelaySet_Lte08_S,		(INT8U *)&dptr[rlen], (INT8U *)&(Sts->FwdFPGADelaySet_Lte08_S),		2); 
		if (GetiRoRcuType() == __MiBOS_IRO_MIMO)	rlen += GenAidData(Aid_FwdFPGADelaySet_Lte08_M,		(INT8U *)&dptr[rlen], (INT8U *)&(Sts->FwdFPGADelaySet_Lte08_M),		2); 
		rlen += GenAidData(Aid_FwdFPGADelaySet_Lte18_S,		(INT8U *)&dptr[rlen], (INT8U *)&(Sts->FwdFPGADelaySet_Lte18_S),		2); 
		if (GetiRoRcuType() == __MiBOS_IRO_MIMO)	rlen += GenAidData(Aid_FwdFPGADelaySet_Lte18_M,		(INT8U *)&dptr[rlen], (INT8U *)&(Sts->FwdFPGADelaySet_Lte18_M),		2); 
		rlen += GenAidData(Aid_RvsFPGADelaySet_Lte08_S,		(INT8U *)&dptr[rlen], (INT8U *)&(Sts->RvsFPGADelaySet_Lte08_S),		2); 
		if (GetiRoRcuType() == __MiBOS_IRO_MIMO)	rlen += GenAidData(Aid_RvsFPGADelaySet_Lte08_M,		(INT8U *)&dptr[rlen], (INT8U *)&(Sts->RvsFPGADelaySet_Lte08_M),		2); 
		rlen += GenAidData(Aid_RvsFPGADelaySet_Lte18_S,		(INT8U *)&dptr[rlen], (INT8U *)&(Sts->RvsFPGADelaySet_Lte18_S),		2); 
		if (GetiRoRcuType() == __MiBOS_IRO_MIMO)	rlen += GenAidData(Aid_RvsFPGADelaySet_Lte18_M,		(INT8U *)&dptr[rlen], (INT8U *)&(Sts->RvsFPGADelaySet_Lte18_M),		2); 

		rlen += GenAidData(Aid_AmpStsRx0PllFreq, 			(INT8U *)&dptr[rlen], (INT8U *)&(Sts->AmpStsRx0PllFreq), 		    (4*8)); 	
		rlen += GenAidData(Aid_AmpStsRx1PllFreq, 			(INT8U *)&dptr[rlen], (INT8U *)&(Sts->AmpStsRx1PllFreq), 		    (4*2)); 	
		rlen += GenAidData(Aid_AmpStsTx0TplAttn, 			(INT8U *)&dptr[rlen], (INT8U *)&(Sts->AmpStsTx0TplAttn), 			8); 
	}

	if (AidParaCheckFunc(AidType, AID_TYPE_STATUS2_MEA)) 
	{
		rlen += GenAidData(Aid_Rvs0AlcAttn, 				(INT8U *)&dptr[rlen], (INT8U *)&(Sts->AmpStsRvs0AlcAttn), 			8); 
		rlen += GenAidData(Aid_Rvs1AlcAttn, 				(INT8U *)&dptr[rlen], (INT8U *)&(Sts->AmpStsRvs1AlcAttn), 			2); 	

		rlen += GenAidData(Aid_AmpStsRetrunLoss, 			(INT8U *)&dptr[rlen], (INT8U *)&(Sts->AmpStsRetrunLoss), 			(2*8)); 
	}

	if (AidParaCheckFunc(AidType, AID_TYPE_ALL)) 
	{
		rlen += GenAidData(Aid_AmpStsRx0DetVolt, 				(INT8U *)&dptr[rlen], (INT8U *)&(Sts->AmpStsRx0DetVolt), 				(2*8)); 
		rlen += GenAidData(Aid_AmpStsRx1DetVolt, 				(INT8U *)&dptr[rlen], (INT8U *)&(Sts->AmpStsRx1DetVolt), 				(2*2)); 
		rlen += GenAidData(Aid_AmpThresholdOverTempLmt, 		(INT8U *)&dptr[rlen], (INT8U *)&(Sts->AmpThresholdOverTempLmt), 		(2*8)); 
		rlen += GenAidData(Aid_AmpThresholdOverTempRecovery, 	(INT8U *)&dptr[rlen], (INT8U *)&(Sts->AmpThresholdOverTempRecovery),	(2*8)); 
		rlen += GenAidData(Aid_AmpThresholdOverPwrLmt, 			(INT8U *)&dptr[rlen], (INT8U *)&(Sts->AmpThresholdOverPwrLmt), 			(2*8)); 
		rlen += GenAidData(Aid_AmpThresholdReturnLossLmt, 		(INT8U *)&dptr[rlen], (INT8U *)&(Sts->AmpThresholdReturnLossLmt), 		(2*8)); 
		rlen += GenAidData(Aid_AmpThresholdReturnLossRecovery, 	(INT8U *)&dptr[rlen], (INT8U *)&(Sts->AmpThresholdReturnLossRecovery), 	(2*8)); 	
	}
	if (AidParaCheckFunc(AidType, AID_TYPE_CONFIG_NCTRL)) 			
	{
		rlen += GenAidData(Aid_AmpFwdDelayOffset, 			(INT8U *)&dptr[rlen], (INT8U *)&(Sts->AmpFwdDelayOffset), 			(2*8)); 
		rlen += GenAidData(Aid_DigFwdDelayOffset, 			(INT8U *)&dptr[rlen], (INT8U *)&(Sts->DigFwdDelayOffset), 		    (2*8)); 
		rlen += GenAidData(Aid_AmpRvs0DelayOffset, 			(INT8U *)&dptr[rlen], (INT8U *)&(Sts->AmpRvs0DelayOffset), 			(2*8)); 
		rlen += GenAidData(Aid_AmpRvs1DelayOffset, 			(INT8U *)&dptr[rlen], (INT8U *)&(Sts->AmpRvs1DelayOffset), 			(2*6)); 
		rlen += GenAidData(Aid_DigRvs0DelayOffset, 			(INT8U *)&dptr[rlen], (INT8U *)&(Sts->DigRvs0DelayOffset), 		   	(2*8)); 
		rlen += GenAidData(Aid_DigRvs1DelayOffset, 			(INT8U *)&dptr[rlen], (INT8U *)&(Sts->DigRvs1DelayOffset), 		   	(2*6)); 
	}


	if (AidParaCheckFunc(AidType, AID_TYPE_ALL)) 
	{
		rlen += GenAidData(Aid_Rvs0OutPwr,					(INT8U *)&dptr[rlen], (INT8U *)&(Sts->Rvs0OutPwr),					(2*8)); 
		rlen += GenAidData(Aid_Rvs0OutPwrOffset,			(INT8U *)&dptr[rlen], (INT8U *)&(Sts->Rvs0OutPwrOffset),			8); 
		rlen += GenAidData(Aid_Rvs1OutPwr,					(INT8U *)&dptr[rlen], (INT8U *)&(Sts->Rvs1OutPwr),					(2*2)); 
		rlen += GenAidData(Aid_Rvs1OutPwrOffset,			(INT8U *)&dptr[rlen], (INT8U *)&(Sts->Rvs1OutPwrOffset),			2); 
	}
	if (AidParaCheckFunc(AidType, AID_TYPE_STATUS2_MEA)) 	
	{
		rlen += GenAidData(Aid_Rvs0DigInPwr,				(INT8U *)&dptr[rlen], (INT8U *)&(Sts->Rvs0DigInPwr),			   16); 
		rlen += GenAidData(Aid_Rvs1DigInPwr,				(INT8U *)&dptr[rlen], (INT8U *)&(Sts->Rvs1DigInPwr),			   16); 
	}

	if (AidParaCheckFunc(AidType, AID_TYPE_ALL)) 
	{
		rlen += GenAidData(Aid_RemoteType,					(INT8U *)&dptr[rlen], (INT8U *)&(Sts->RemoteType),					1);	//2017-06-21	3); 
//2020-05-07 20pncr skts park.			rlen += GenAidData(Aid_MimoStandbyModeSts,			(INT8U *)&dptr[rlen], (INT8U *)&(Sts->MimoStandbyModeSts),			1); 			//Check

//		rlen += GenAidData(Aid_Lte08FwdPathSel_Dtu,			(INT8U *)&dptr[rlen], (INT8U *)&(Sts->Lte08FwdPathSel_Dtu),			1); 
//		rlen += GenAidData(Aid_Lte18FwdPathSel_Dtu,			(INT8U *)&dptr[rlen], (INT8U *)&(Sts->Lte18FwdPathSel_Dtu),			1); 

		rlen += GenAidData(Aid_CFROnOff_WLte21_S,			(INT8U *)&dptr[rlen], (INT8U *)&(Sts->CFROnOff_WLte21_S),			1); 
		if (GetiRoRcuType() == __MiBOS_IRO_MIMO)	rlen += GenAidData(Aid_CFROnOff_WLte21_M,			(INT8U *)&dptr[rlen], (INT8U *)&(Sts->CFROnOff_WLte21_M),			1); 
		rlen += GenAidData(Aid_CFROnOff_Lte26_S,			(INT8U *)&dptr[rlen], (INT8U *)&(Sts->CFROnOff_Lte26_S),			1); 
		if (GetiRoRcuType() == __MiBOS_IRO_MIMO)	rlen += GenAidData(Aid_CFROnOff_Lte26_M,			(INT8U *)&dptr[rlen], (INT8U *)&(Sts->CFROnOff_Lte26_M),			1); 

		rlen += GenAidData(Aid_CFRThreshold_WLte21_S,		(INT8U *)&dptr[rlen], (INT8U *)&(Sts->CFRThreshold_WLte21_S),		1); 
		if (GetiRoRcuType() == __MiBOS_IRO_MIMO)	rlen += GenAidData(Aid_CFRThreshold_WLte21_M,		(INT8U *)&dptr[rlen], (INT8U *)&(Sts->CFRThreshold_WLte21_M),		1); 
		rlen += GenAidData(Aid_CFRThreshold_Lte26_S,		(INT8U *)&dptr[rlen], (INT8U *)&(Sts->CFRThreshold_Lte26_S),		1); 
		if (GetiRoRcuType() == __MiBOS_IRO_MIMO)	rlen += GenAidData(Aid_CFRThreshold_Lte26_M,		(INT8U *)&dptr[rlen], (INT8U *)&(Sts->CFRThreshold_Lte26_M),		1); 

		rlen += GenAidData(Aid_AmpFeedBackPllFreq, 			(INT8U *)&dptr[rlen], (INT8U *)&(Sts->AmpFeedBackPllFreq), 		    (4*8)); 
	}

	if (AidParaCheckFunc(AidType, AID_TYPE_STATUS2_MEA)) rlen += GenAidData(Aid_AmpFwdOffsetAttn, 			(INT8U *)&dptr[rlen], (INT8U *)&(Sts->AmpFwdOffsetAttn), 		    8); 

	if (AidParaCheckFunc(AidType, AID_TYPE_ALL)) 
	{
		rlen += GenAidData(Aid_AmpAttPairOnOff, 			(INT8U *)&dptr[rlen], (INT8U *)&(Sts->AmpAttPairOnOff), 		    8); 
		rlen += GenAidData(Aid_BatteryChargeOnOff, 			(INT8U *)&dptr[rlen], (INT8U *)&(Sts->BatteryChargeOnOff), 		    1); 

		rlen += GenAidData(Aid_FwdDigPwr_DPD, 				(INT8U *)&dptr[rlen], (INT8U *)&(Sts->FwdDigPwr_DPD), 		  	    (2*8)); 
		rlen += GenAidData(Aid_FeedBackPwr_DPD, 			(INT8U *)&dptr[rlen], (INT8U *)&(Sts->FeedBackPwr_DPD), 		    (2*8)); 
		rlen += GenAidData(Aid_Counter_DPD, 				(INT8U *)&dptr[rlen], (INT8U *)&(Sts->Counter_DPD), 		   	 	(4*8)); 
		rlen += GenAidData(Aid_Counter_DPDReset, 			(INT8U *)&dptr[rlen], (INT8U *)&(Sts->Counter_DPDReset[0]), 		(4*DTU_MAX)); 

//		rlen += GenAidData(Aid_DtuPayLoadOff, 				(INT8U *)&dptr[rlen], (INT8U *)&(Sts->DtuPayLoadOff), 			    1); 
	}

	if (AidParaCheckFunc(AidType, AID_TYPE_STATUS2_MEA)) 	rlen += GenAidData(Aid_DelayMeasureRo, 				(INT8U *)&dptr[rlen], (INT8U *)&(Sts->DelayMeasureRo), 				4); 


	if (AidParaCheckFunc(AidType, AID_TYPE_ALL)) 
	{
		rlen += GenAidData(Aid_AroRingConnect,				(INT8U *)&dptr[rlen], (INT8U *)&(Sts->AroRingConnect),				1); 

		rlen += GenAidData(Aid_DPDOnOff_Lte08_S, 			(INT8U *)&dptr[rlen], (INT8U *)&(Sts->DPDOnOff_Lte08_S), 			1);
		if (GetiRoRcuType() == __MiBOS_IRO_MIMO)	rlen += GenAidData(Aid_DPDOnOff_Lte08_M, 			(INT8U *)&dptr[rlen], (INT8U *)&(Sts->DPDOnOff_Lte08_M), 			1);
		rlen += GenAidData(Aid_DPDStatus_Lte08_S, 			(INT8U *)&dptr[rlen], (INT8U *)&(Sts->DPDStatus_Lte08_S), 			1);
		if (GetiRoRcuType() == __MiBOS_IRO_MIMO)	rlen += GenAidData(Aid_DPDStatus_Lte08_M, 			(INT8U *)&dptr[rlen], (INT8U *)&(Sts->DPDStatus_Lte08_M), 			1);

		rlen += GenAidData(Aid_DPDErrStatus_Lte08_S, 		(INT8U *)&dptr[rlen], (INT8U *)&(Sts->DPDErrStatus_Lte08_S), 		2);
		if (GetiRoRcuType() == __MiBOS_IRO_MIMO)	rlen += GenAidData(Aid_DPDErrStatus_Lte08_M, 		(INT8U *)&dptr[rlen], (INT8U *)&(Sts->DPDErrStatus_Lte08_M), 		2);
//		rlen += GenAidData(Aid_DigFeedBackPwr_Lte08_S, 		(INT8U *)&dptr[rlen], (INT8U *)&(Sts->DigFeedBackPwr_Lte08_S), 		2);
//		rlen += GenAidData(Aid_DigFeedBackPwr_Lte08_M, 		(INT8U *)&dptr[rlen], (INT8U *)&(Sts->DigFeedBackPwr_Lte08_M), 		2);

		rlen += GenAidData(Aid_LoweriRoSts,					(INT8U *)&dptr[rlen], (INT8U *)&(Sts->LoweriRoSts),					1); 

		rlen += GenAidData(Aid_CFROnOff_Lte08_S,			(INT8U *)&dptr[rlen], (INT8U *)&(Sts->CFROnOff_Lte08_S),			1); 
		if (GetiRoRcuType() == __MiBOS_IRO_MIMO)	rlen += GenAidData(Aid_CFROnOff_Lte08_M,			(INT8U *)&dptr[rlen], (INT8U *)&(Sts->CFROnOff_Lte08_M),			1); 
		rlen += GenAidData(Aid_CFROnOff_Lte18_S,			(INT8U *)&dptr[rlen], (INT8U *)&(Sts->CFROnOff_Lte18_S),			1); 
		if (GetiRoRcuType() == __MiBOS_IRO_MIMO)	rlen += GenAidData(Aid_CFROnOff_Lte18_M,			(INT8U *)&dptr[rlen], (INT8U *)&(Sts->CFROnOff_Lte18_M),			1); 

		rlen += GenAidData(Aid_CFRThreshold_Lte08_S,		(INT8U *)&dptr[rlen], (INT8U *)&(Sts->CFRThreshold_Lte08_S),		1); 
		if (GetiRoRcuType() == __MiBOS_IRO_MIMO)	rlen += GenAidData(Aid_CFRThreshold_Lte08_M,		(INT8U *)&dptr[rlen], (INT8U *)&(Sts->CFRThreshold_Lte08_M),		1); 
		rlen += GenAidData(Aid_CFRThreshold_Lte18_S,		(INT8U *)&dptr[rlen], (INT8U *)&(Sts->CFRThreshold_Lte18_S),		1); 
		if (GetiRoRcuType() == __MiBOS_IRO_MIMO)	rlen += GenAidData(Aid_CFRThreshold_Lte18_M,		(INT8U *)&dptr[rlen], (INT8U *)&(Sts->CFRThreshold_Lte18_M),		1); 

		rlen += GenAidData(Aid_TestPatternOnOff,			(INT8U *)&dptr[rlen], (INT8U *)&(Sts->TestPatternOnOff[0]), 		8); 

		rlen += GenAidData(Aid_SimState,					(INT8U *)&dptr[rlen], (INT8U *)&(Sts->SimState), 					1); 

		rlen += GenAidData(Aid_SimVswrThreshold,			(INT8U *)&dptr[rlen], (INT8U *)&(Sts->SimVswrThreshold[0]), 		2); 
		rlen += GenAidData(Aid_SimAcThreshold,				(INT8U *)&dptr[rlen], (INT8U *)&(Sts->SimAcThreshold[0]), 			2); 
		rlen += GenAidData(Aid_SimPwrThreshold_Mimo,		(INT8U *)&dptr[rlen], (INT8U *)&(Sts->SimPwrThreshold_Mimo[0]), 	2); 
		rlen += GenAidData(Aid_SimPwrThreshold_Siso,		(INT8U *)&dptr[rlen], (INT8U *)&(Sts->SimPwrThreshold_Siso[0]), 	2); 
	
		rlen += GenAidData(Aid_TestPatternLoadingSts,		(INT8U *)&dptr[rlen], (INT8U *)&(Sts->TestPatternLoadingSts[0]), 	DTU_MAX); 
		rlen += GenAidData(Aid_TestPatternMode,				(INT8U *)&dptr[rlen], (INT8U *)&(Sts->TestPatternMode[0]), 	DTU_MAX); 


		switch(NodeType)	//2020-07-27 skts park
		{
			case NP_ADDON_QEMHS_RCU:
			case NP_ADDON_QMHS_RCU:
			case NP_ADDON_QHUB1_RCU:
			case NP_ADDON_QHUB2_RCU:
			case NP_ADDON_QHUB3_RCU:
			case NP_QEMHS_RCU:
			case NP_QMHS_RCU:
			case NP_QHUB1_RCU:
			case NP_QHUB2_RCU:
			case NP_QHUB3_RCU:
				//x
			break;

			default:
				SimDebugLen = strlen((const char *)&Sts->SimDebugMsg[0]);
				if (SimDebugLen > 255) SimDebugLen = 255;
				rlen += GenAidData(Aid_SimDebugMsg,					(INT8U *)&dptr[rlen], (INT8U *)&(Sts->SimDebugMsg), 				SimDebugLen); 
			break;
		
		}

		rlen += GenAidData(Aid_DigFeedBackPwr,				(INT8U *)&dptr[rlen], (INT8U *)&(Sts->DigFeedBackPwr),			    (2*8)); 

	}


	if (AidParaCheckFunc(AidType, AID_TYPE_STATUS2_MEA)) rlen += GenAidData(Aid_DigRvs0Attn,					(INT8U *)&dptr[rlen], (INT8U *)&(Sts->DigRvs0Attn),					8); 
	
	if (AidParaCheckFunc(AidType, AID_TYPE_ALL)) 		
	{
		rlen += GenAidData(Aid_FAAlocation_3G,				(INT8U *)&dptr[rlen], (INT8U *)&(Sts->FAAlocation_3G),					1); 
		rlen += GenAidData(Aid_AmpDcVolt,					(INT8U *)&dptr[rlen], (INT8U *)&(Sts->AmpDcVolt),						(2*8)); 
	
		rlen += GenAidData(Aid_FwdFPGADelaySet_Lte26_10M_S,	(INT8U *)&dptr[rlen], (INT8U *)&(Sts->FwdFPGADelaySet_Lte26_10M_S),		2); 
		if (GetiRoRcuType() == __MiBOS_IRO_MIMO)	rlen += GenAidData(Aid_FwdFPGADelaySet_Lte26_10M_M,	(INT8U *)&dptr[rlen], (INT8U *)&(Sts->FwdFPGADelaySet_Lte26_10M_M),		2); 
		rlen += GenAidData(Aid_Rvs0FPGADelaySet_Lte26_10M_S,(INT8U *)&dptr[rlen], (INT8U *)&(Sts->RvsFPGADelaySet_Lte26_10M_S),		2); 
		if (GetiRoRcuType() == __MiBOS_IRO_MIMO)	rlen += GenAidData(Aid_Rvs1FPGADelaySet_Lte26_10M_M,(INT8U *)&dptr[rlen], (INT8U *)&(Sts->RvsFPGADelaySet_Lte26_10M_M),		2); 

		rlen += GenAidData(Aid_PauInsert, 					(INT8U *)&dptr[rlen], (INT8U *)&(Sts->PauInsert), 						8);
		
		rlen += GenAidData(Aid_DownloadProgressRO,			(INT8U *)&dptr[rlen], (INT8U *)&(Sts->DownloadProgressRO),				1); 
		rlen += GenAidData(Aid_DownloadStateRO,				(INT8U *)&dptr[rlen], (INT8U *)&(Sts->DownloadStateRO),					1); 
	
		rlen += GenAidData(Aid_DownloadStateCtrlDTU,		(INT8U *)&dptr[rlen], (INT8U *)&(Sts->DownloadDTU.Ctrl),				1); 
		rlen += GenAidData(Aid_DownloadStateDTU,			(INT8U *)&dptr[rlen], (INT8U *)&(Sts->DownloadDTU.State[0]),			2); 
		rlen += GenAidData(Aid_DownloadProgressDTU,			(INT8U *)&dptr[rlen], (INT8U *)&(Sts->DownloadDTU.Progress_CPU[0]),		4); 
	}
		//2018-05-29 2018 PNCR		//2017-11-29
	if (AidParaCheckFunc(AidType, AID_TYPE_STATUS2_MEA)) 		
	{
		rlen += GenAidData(Aid_HardClippingCnt,			(INT8U *)&dptr[rlen], (INT8U *)&(Sts->HardClippingCnt),			16); 
		rlen += GenAidData(Aid_LofCnt,					(INT8U *)&dptr[rlen], (INT8U *)&(Sts->LofCnt),					2); 
		if (GetiRoRcuType() == __MiBOS_IRO_MIMO)	rlen += GenAidData(Aid_LofCnt_M,				(INT8U *)&dptr[rlen], (INT8U *)&(Sts->LofCnt_M),				2); 
	}	

	if (AidParaCheckFunc(AidType, AID_TYPE_CONFIG_CTRL)) 		
	{
		rlen += GenAidData(Aid_HardClippingLvl,			(INT8U *)&dptr[rlen], (INT8U *)&(Sts->HardClippingLvl),			8); 
	}		

#ifdef NEVER	//2016-08-03 DTU unuse
	if (ptr->save_local == TRUE)
	{
		rlen += GenAidData(Aid_FpgaDebug,					(INT8U *)&dptr[rlen], (INT8U *)&(Sts->FpgaDebug[0]),					255); 
		rlen += GenAidData(Aid_DigDebug,					(INT8U *)&dptr[rlen], (INT8U *)&(Sts->DigDebug[0]),						30); 
	}
#endif /* NEVER */


	if (rlen > 0)
	{
		GenBodyFrame(ID0, ID1, ID2, (INT8U *)dptr, rlen, Comm, ptr, 0, NodeType);	

		if (DebugCheckFunc(ptr->SendNodeType, DEBUG_2ND_TX_ENABLE)) ptr->WRCSSend.debug_st = ON;
		
		if (ptr->save_local != TRUE)
			WRCS_ProDataAckTx(ptr);
		//ptr->WRCSSend.debug_st = OFF;
		
#ifdef RO_ALL_DATA_USE	//2021-09-24
		fw_dbgf( D_INFO, "NodeType[%d], rlen[%d] Send\n", NodeType,  rlen);
#endif	
		// fw_dbgf( D_INFO, "NodeType[%d], rlen[%d] Send\n", NodeType,  rlen);
	}

	return rlen;

}

INT16U 	GenRepAidIRoHiddenSts(NODE_PACKET_TYPE NodeType, INT8U ID0, INT8U ID1, INT8U ID2, INT8U Comm, INT8U *dptr, ST_ProtocolPtr * ptr)
{
	INT16U rlen = 0;
	ST_IROStsStr  *Sts = g_IRoSts;

	rlen += GenAidData(Aid_ModuleTemp,					(INT8U *)&dptr[rlen], (INT8U *)&(Sts->ModuleTemp[0]),				PAU_TOTAL_INX_MAX);

		//2025 pncr 25-12-03
	rlen += GenAidData(Aid_AcInVolt, 					(INT8U *)&dptr[rlen], (INT8U *)&(Sts->AcInVolt), 					2);
	rlen += GenAidData(Aid_DcOutVolt, 					(INT8U *)&dptr[rlen], (INT8U *)&(Sts->DcOutVolt), 					6);
	rlen += GenAidData(Aid_BatteryVolt, 				(INT8U *)&dptr[rlen], (INT8U *)&(Sts->BatteryVolt), 				2);
	rlen += GenAidData(Aid_LoadCurrent, 				(INT8U *)&dptr[rlen], (INT8U *)&(Sts->LoadCurrent), 				6);

	rlen += GenAidData(Aid_TotalSumPwr, 				(INT8U *)&dptr[rlen], (INT8U *)&(Sts->TotalSumPwr[0]), 				4);
	rlen += GenAidData(Aid_RealPwr, 					(INT8U *)&dptr[rlen], (INT8U *)&(Sts->RealPwr[0]), 					2);
	rlen += GenAidData(Aid_OneHourAvgPwr, 				(INT8U *)&dptr[rlen], (INT8U *)&(Sts->OneHourAvgPwr[0]), 			2);
	
	rlen += GenAidData(Aid_PsuTemp, 					(INT8U *)&dptr[rlen], (INT8U *)&(Sts->PsuTemp), 					1);

	//2025 pncr 25-12-03
	rlen += GenAidData(Aid_RcuCpuDutyCycle, 			(INT8U *)&dptr[rlen], (INT8U *)&(Sts->RcuCpuDutyCycle), 			1);	
	rlen += GenAidData(Aid_DtuCpuDutyCycle, 			(INT8U *)&dptr[rlen], (INT8U *)&(Sts->DtuCpuDutyCycle[0]), 			2);
	//
	
	//2025 pncr 25-12-03
	rlen += GenAidData(Aid_AmpFeedBackTempAtt, 			(INT8U *)&dptr[rlen], (INT8U *)&(Sts->AmpFeedBackTempAtt), 			8);
	rlen += GenAidData(Aid_AmpFeedBackPwr, 				(INT8U *)&dptr[rlen], (INT8U *)&(Sts->AmpFeedBackPwr), 				16);
	//

	rlen += GenAidData(Aid_BIPError0Cnt,				(INT8U *)&dptr[rlen], (INT8U *)&(Sts->BIPError0Cnt[0]), 			2);  
	rlen += GenAidData(Aid_ExtBIPError0Cnt,				(INT8U *)&dptr[rlen], (INT8U *)&(Sts->ExtBIPError0Cnt[0]), 			2); 
	if (GetiRoRcuType() == __MiBOS_IRO_MIMO)	rlen += GenAidData(Aid_ExtBIPError1Cnt,				(INT8U *)&dptr[rlen], (INT8U *)&(Sts->ExtBIPError1Cnt[0]), 				2); 
	if (GetiRoRcuType() == __MiBOS_IRO_MIMO)	rlen += GenAidData(Aid_ExtBIPError2Cnt,				(INT8U *)&dptr[rlen], (INT8U *)&(Sts->ExtBIPError2Cnt[0]), 				2); 

	rlen += GenAidData(Aid_AmpFeedBackAtt, 				(INT8U *)&dptr[rlen], (INT8U *)&(Sts->AmpFeedBackAtt), 				8);
	rlen += GenAidData(Aid_AmpFeedBackAttOffset, 		(INT8U *)&dptr[rlen], (INT8U *)&(Sts->AmpFeedBackAttOffset), 		8);

	rlen += GenAidData(Aid_Opt0Alarm, 					(INT8U *)&dptr[rlen], (INT8U *)&(Sts->Opt0Alarm), 					1);
	rlen += GenAidData(Aid_ExtOpt0Alarm, 				(INT8U *)&dptr[rlen], (INT8U *)&(Sts->ExtOpt0Alarm), 				1);
	if (GetiRoRcuType() == __MiBOS_IRO_MIMO)	rlen += GenAidData(Aid_ExtOpt1Alarm, 				(INT8U *)&dptr[rlen], (INT8U *)&(Sts->ExtOpt1Alarm), 				1);
	if (GetiRoRcuType() == __MiBOS_IRO_MIMO)	rlen += GenAidData(Aid_ExtOpt2Alarm, 				(INT8U *)&dptr[rlen], (INT8U *)&(Sts->ExtOpt2Alarm), 				1);

	rlen += GenAidData(Aid_Bip0SumCnt,					(INT8U *)&dptr[rlen], (INT8U *)&(Sts->Bip0SumCnt[0]), 				4); 
	rlen += GenAidData(Aid_ExtBip0SumCnt,				(INT8U *)&dptr[rlen], (INT8U *)&(Sts->ExtBip0SumCnt[0]), 			4); 
	if (GetiRoRcuType() == __MiBOS_IRO_MIMO)	rlen += GenAidData(Aid_ExtBip1SumCnt,				(INT8U *)&dptr[rlen], (INT8U *)&(Sts->ExtBip1SumCnt[0]), 			4); 

	//2025 pncr 25-12-03
	rlen += GenAidData(Aid_SfpTxPwr_5G, 				(INT8U *)&dptr[rlen], (INT8U *)&(Sts->SfpTxPwr_5G), 				(4*DTU_MAX)); 
	rlen += GenAidData(Aid_TempOdu, 					(INT8U *)&dptr[rlen], (INT8U *)&(Sts->TempOdu), 					(2*DTU_MAX));
	//
	
	if (GetiRoRcuType() == __MiBOS_IRO_MIMO)	rlen += GenAidData(Aid_ExtBip2SumCnt,				(INT8U *)&dptr[rlen], (INT8U *)&(Sts->ExtBip2SumCnt[0]), 			4); 

	//2025 pncr 25-12-03	
	rlen += GenAidData(Aid_Fwd0DigInPwr, 				(INT8U *)&dptr[rlen], (INT8U *)&(Sts->Fwd0DigInPwr), 				10);
	rlen += GenAidData(Aid_Fwd1DigInPwr, 				(INT8U *)&dptr[rlen], (INT8U *)&(Sts->Fwd1DigInPwr), 				10);
	//

	rlen += GenAidData(Aid_Rvs0InPwr,					(INT8U *)&dptr[rlen], (INT8U *)&(Sts->Rvs0InPwr),					16); 
	rlen += GenAidData(Aid_Rvs0InPwrOffset,				(INT8U *)&dptr[rlen], (INT8U *)&(Sts->Rvs0InPwrOffset),				8); 
	rlen += GenAidData(Aid_Rvs0Attn,					(INT8U *)&dptr[rlen], (INT8U *)&(Sts->Rvs0Attn),					8); 
//2025 pncr 25-12-03			rlen += GenAidData(Aid_Rvs0OffsetAttn,				(INT8U *)&dptr[rlen], (INT8U *)&(Sts->Rvs0OffsetAttn),				8); 
	rlen += GenAidData(Aid_Rvs0AlcAttn, 				(INT8U *)&dptr[rlen], (INT8U *)&(Sts->AmpStsRvs0AlcAttn), 			8); 

	rlen += GenAidData(Aid_Rvs1InPwr,					(INT8U *)&dptr[rlen], (INT8U *)&(Sts->Rvs1InPwr),					4); 
	rlen += GenAidData(Aid_Rvs1InPwrOffset,				(INT8U *)&dptr[rlen], (INT8U *)&(Sts->Rvs1InPwrOffset),				2); 
	rlen += GenAidData(Aid_Rvs1Attn,					(INT8U *)&dptr[rlen], (INT8U *)&(Sts->Rvs1Attn),					2); 
//2025 pncr 25-12-03			rlen += GenAidData(Aid_Rvs1OffsetAttn,				(INT8U *)&dptr[rlen], (INT8U *)&(Sts->Rvs1OffsetAttn),				2); 
	rlen += GenAidData(Aid_Rvs1AlcAttn, 				(INT8U *)&dptr[rlen], (INT8U *)&(Sts->AmpStsRvs1AlcAttn), 			2); 	

//2025 pncr 25-12-03		rlen += GenAidData(Aid_FwdOffsetAttn,				(INT8U *)&dptr[rlen], (INT8U *)&(Sts->FwdOffsetAttn),				8); 

	rlen += GenAidData(Aid_FwdDtuTempAttn,				(INT8U *)&dptr[rlen], (INT8U *)&(Sts->FwdDtuTempAttn),				8); 	//2025 pncr 25-12-03

	rlen += GenAidData(Aid_AmpStsRetrunLoss, 			(INT8U *)&dptr[rlen], (INT8U *)&(Sts->AmpStsRetrunLoss), 			(2*8)); 

	rlen += GenAidData(Aid_AmpStsRx0DetVolt, 			(INT8U *)&dptr[rlen], (INT8U *)&(Sts->AmpStsRx0DetVolt), 			(2*8)); 	//2025 pncr 25-12-03
	rlen += GenAidData(Aid_AmpStsRx1DetVolt, 			(INT8U *)&dptr[rlen], (INT8U *)&(Sts->AmpStsRx1DetVolt), 			(2*2)); 	//2025 pncr 25-12-03

	rlen += GenAidData(Aid_AmpFwdOffsetAttn, 			(INT8U *)&dptr[rlen], (INT8U *)&(Sts->AmpFwdOffsetAttn), 		    8); 

	rlen += GenAidData(Aid_DigRvs0Attn,					(INT8U *)&dptr[rlen], (INT8U *)&(Sts->DigRvs0Attn),					8); 

	rlen += GenAidData(Aid_AmpFwdDelayOffset, 			(INT8U *)&dptr[rlen], (INT8U *)&(Sts->AmpFwdDelayOffset), 			(2*8)); 
	rlen += GenAidData(Aid_DigFwdDelayOffset, 			(INT8U *)&dptr[rlen], (INT8U *)&(Sts->DigFwdDelayOffset), 		    (2*8)); 
	rlen += GenAidData(Aid_AmpRvs0DelayOffset, 			(INT8U *)&dptr[rlen], (INT8U *)&(Sts->AmpRvs0DelayOffset), 			(2*8)); 
	rlen += GenAidData(Aid_AmpRvs1DelayOffset, 			(INT8U *)&dptr[rlen], (INT8U *)&(Sts->AmpRvs1DelayOffset), 			(2*6)); 
	rlen += GenAidData(Aid_DigRvs0DelayOffset, 			(INT8U *)&dptr[rlen], (INT8U *)&(Sts->DigRvs0DelayOffset), 		   	(2*8)); 
	rlen += GenAidData(Aid_DigRvs1DelayOffset, 			(INT8U *)&dptr[rlen], (INT8U *)&(Sts->DigRvs1DelayOffset), 		   	(2*6)); 

	rlen += GenAidData(Aid_Rvs0OutPwr,					(INT8U *)&dptr[rlen], (INT8U *)&(Sts->Rvs0OutPwr),					(2*8)); 	//2025 pncr 25-12-03
	rlen += GenAidData(Aid_Rvs1OutPwr,					(INT8U *)&dptr[rlen], (INT8U *)&(Sts->Rvs1OutPwr),					(2*2)); 	//2025 pncr 25-12-03

	rlen += GenAidData(Aid_Counter_DPD, 				(INT8U *)&dptr[rlen], (INT8U *)&(Sts->Counter_DPD), 		   	 	(4*8)); 		//2025 pncr 25-12-03
	rlen += GenAidData(Aid_Counter_DPDReset, 			(INT8U *)&dptr[rlen], (INT8U *)&(Sts->Counter_DPDReset[0]), 		(4*DTU_MAX)); 	//2025 pncr 25-12-03

	rlen += GenAidData(Aid_DelayMeasureRo, 				(INT8U *)&dptr[rlen], (INT8U *)&(Sts->DelayMeasureRo), 				4); 

	rlen += GenAidData(Aid_Rvs0DigInPwr,				(INT8U *)&dptr[rlen], (INT8U *)&(Sts->Rvs0DigInPwr),			   16); 
	rlen += GenAidData(Aid_Rvs1DigInPwr,				(INT8U *)&dptr[rlen], (INT8U *)&(Sts->Rvs1DigInPwr),			   16); 

	rlen += GenAidData(Aid_FwdDigPwr_DPD, 				(INT8U *)&dptr[rlen], (INT8U *)&(Sts->FwdDigPwr_DPD), 		  	    (2*8)); 	//2025 pncr 25-12-03
	rlen += GenAidData(Aid_FeedBackPwr_DPD, 			(INT8U *)&dptr[rlen], (INT8U *)&(Sts->FeedBackPwr_DPD), 		    (2*8)); 	//2025 pncr 25-12-03
	rlen += GenAidData(Aid_DigFeedBackPwr,				(INT8U *)&dptr[rlen], (INT8U *)&(Sts->DigFeedBackPwr),			    (2*8)); 	//2025 pncr 25-12-03

	rlen += GenAidData(Aid_DigRvs0Attn,					(INT8U *)&dptr[rlen], (INT8U *)&(Sts->DigRvs0Attn),					8); 		//2025 pncr 25-12-03

	rlen += GenAidData(Aid_AmpDcVolt,					(INT8U *)&dptr[rlen], (INT8U *)&(Sts->AmpDcVolt),					(2*8)); 	//2025 pncr 25-12-03

		//2018-05-29 2018 PNCR	//2017-11-29
	rlen += GenAidData(Aid_HardClippingCnt,				(INT8U *)&dptr[rlen], (INT8U *)&(Sts->HardClippingCnt),			16); 
	rlen += GenAidData(Aid_HardClippingLvl,				(INT8U *)&dptr[rlen], (INT8U *)&(Sts->HardClippingLvl),			8); 
	rlen += GenAidData(Aid_LofCnt,						(INT8U *)&dptr[rlen], (INT8U *)&(Sts->LofCnt),					2); 
	if (GetiRoRcuType() == __MiBOS_IRO_MIMO)	rlen += GenAidData(Aid_LofCnt_M,						(INT8U *)&dptr[rlen], (INT8U *)&(Sts->LofCnt_M),					2); 

	if (rlen > 0)
	{
		GenBodyFrame(ID0, ID1, ID2, (INT8U *)dptr, rlen, Comm, ptr, 0, NodeType);	

		if (DebugCheckFunc(ptr->SendNodeType, DEBUG_2ND_TX_ENABLE)) ptr->WRCSSend.debug_st = ON;
			WRCS_ProDataAckTx(ptr);
	}

	return rlen;

}

INT16U GenRepAidStatsSts(INT8U PacketInx, INT8U *dptr, ST_StatsStsStr *Sts, ST_ProtocolPtr *nPtr)
{
	INT16U rlen = 0;
	INT8U  i = 0;
	INT8U  PacketIndex[2] = {1,2};		//총 Packet 1개중 1번째 packet

//2016-08-31    NODE_PACKET_TYPE NodeType = NP_QMHS_RCU;

	//Flag 설정.
	///////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////
	//Packet Index 1/2
	///////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////
	if (PacketInx == STATS_PACKET_INX1)
	{
		rlen = 0;

		if (AmpOffContinuReportChk() == TRUE) //2021-09-24
		{
			PacketIndex[0] = STATS_PACKET_INX1;		
			PacketIndex[1] = 3;		
		}
		else
		{
			PacketIndex[0] = STATS_PACKET_INX1;
			PacketIndex[1] = 2;
		}

		g_SysSts->Stats_Sts.SendPacketInx = STATS_PACKET_INX1;		//2016-09-02
		
		dptr[rlen++] = (Aid_RepeaterAlarm >> 8) & 0xff;
		dptr[rlen++] = (Aid_RepeaterAlarm >> 0) & 0xff;
		dptr[rlen++] = 2 * (sizeof(ST_IRO_AlmDataStr));
		for(i = 0; i < (sizeof(ST_IRO_AlmDataStr)); i++)	dptr[rlen++] = *((INT8U *)&(g_IRoSts->SuppressionAlm) + i);
		for(i = 0; i < (sizeof(ST_IRO_AlmDataStr)); i++)	dptr[rlen++] = *((INT8U *)&(g_IRoSts->IRoAlm) + i);

	//	rlen += GenAidData(Aid_StatsBasePeriod, 		(INT8U *)&dptr[rlen], (INT8U *)&(Sts->StatsBasePeriod), 			2);		
		rlen += GenAidData(Aid_StatsStartTime, 			(INT8U *)&dptr[rlen], (INT8U *)&(Sts->StatsStartTime), 				6);		
		rlen += GenAidData(Aid_StatsReportPeriod, 		(INT8U *)&dptr[rlen], (INT8U *)&(Sts->StatsReportPeriod), 			1);		
		rlen += GenAidData(Aid_PacketIndex, 			(INT8U *)&dptr[rlen], PacketIndex, 									2);		

#ifdef NEVER
		fw_dbgf(D_INFO, VT_YELLOW "StatsStartTime 20%d-%d-%d %d:%d:%d\n" VT_END, Sts->StatsStartTime.Year
																			, Sts->StatsStartTime.Month
																			, Sts->StatsStartTime.Day
																			, Sts->StatsStartTime.Hour
																			, Sts->StatsStartTime.Minute
																			, Sts->StatsStartTime.Second);
#endif /* NEVER */

#ifdef NEVER	//TEST
		USART1Printf("[%s] [%d]:[%d]:[%d]\n", __FUNCTION__, Sts->TestTime.Data.MaxVal, Sts->TestTime.Data.MinVal,  Sts->TestTime.Data.AvgVal); 
#endif /* NEVER */

		Sts->CurrentTemp.SendUnitCnt = 1;
		rlen += GenAidData(Aid_CurrentTemp, 				(INT8U *)&dptr[rlen], (INT8U *)&(Sts->CurrentTemp), 				((1*4)+1));		//4: 최소, 최대, AVG, RSV  , +1 : SendUnitCnt(1)

		if((BitRead(g_IRoSts->SfpInsertMain, 7) == 0) && (BitRead(g_IRoSts->SfpInsertMain, 6) == 0))		//실장	//2015-10-07
		{
			Sts->PD0Pwr.SendUnitCnt = 1;
			rlen += GenAidData(Aid_PD0Pwr, 					(INT8U *)&dptr[rlen], (INT8U *)&(Sts->PD0Pwr), 						((1*4)+1));		//+3 : SendUnitCnt(1) + Flag(2)
		}

		if((BitRead(g_IRoSts->SfpInsertExt0, 7) == 0) && (BitRead(g_IRoSts->SfpInsertExt0, 6) == 0))		//실장	//2015-10-07
		{
			Sts->ExtPD0Pwr.SendUnitCnt = 1;
			rlen += GenAidData(Aid_ExtPD0Pwr, 				(INT8U *)&dptr[rlen], (INT8U *)&(Sts->ExtPD0Pwr), 					((1*4)+1));
		}

		if (g_IRoSts->WcdmaUse == _USE)
		{
			Sts->FwdCalPwr_3G_S.SendUnitCnt = 1;
			rlen += GenAidData(Aid_FwdCalPwr_3G_S, 			(INT8U *)&dptr[rlen], (INT8U *)&(Sts->FwdCalPwr_3G_S), 				((2*4)+1));
			//2018-11-05 Delete item
			Sts->FwdOutDtuAttn_3G_S.SendUnitCnt = 1;
			rlen += GenAidData(Aid_FwdOutDtuAttn_3G_S, 		(INT8U *)&dptr[rlen], (INT8U *)&(Sts->FwdOutDtuAttn_3G_S), 			((1*4)+1));
		}

		if (g_IRoSts->CdmaUse == _USE)
		{
			Sts->FwdCalPwr_2G.SendUnitCnt = 1;
			rlen += GenAidData(Aid_FwdCalPwr_2G, 			(INT8U *)&dptr[rlen], (INT8U *)&(Sts->FwdCalPwr_2G), 				((2*4)+1));
			//2018-11-05 Delete item
			Sts->FwdOutDtuAttn_2G.SendUnitCnt = 1;
			rlen += GenAidData(Aid_FwdOutDtuAttn_2G, 		(INT8U *)&dptr[rlen], (INT8U *)&(Sts->FwdOutDtuAttn_2G), 			((1*4)+1));
		}

		if (g_IRoSts->Lte08SisoUse == _USE)
		{
			Sts->FwdCalPwr_Lte08_S.SendUnitCnt = 1;
			rlen += GenAidData(Aid_FwdCalPwr_Lte08_S, 		(INT8U *)&dptr[rlen], (INT8U *)&(Sts->FwdCalPwr_Lte08_S), 			((2*4)+1));
			//2018-11-05 Delete item
			Sts->FwdOutDtuAttn_Lte08_S.SendUnitCnt = 1;
			rlen += GenAidData(Aid_FwdOutDtuAttn_Lte08_S, 	(INT8U *)&dptr[rlen], (INT8U *)&(Sts->FwdOutDtuAttn_Lte08_S), 		((1*4)+1));
		}

		if (g_IRoSts->Lte18SisoUse == _USE)
		{
			Sts->FwdPwr_Lte18_S.SendUnitCnt = 1;
			rlen += GenAidData(Aid_FwdPwr_Lte18_S, 			(INT8U *)&dptr[rlen], (INT8U *)&(Sts->FwdPwr_Lte18_S), 			((2*4)+1));

			Sts->FwdOutAttn_Lte18_S.SendUnitCnt = 1;
			rlen += GenAidData(Aid_FwdOutAttn_Lte18_S, 		(INT8U *)&dptr[rlen], (INT8U *)&(Sts->FwdOutAttn_Lte18_S), 		((1*4)+1));
		}
		
		if ( (g_IRoSts->CdmaUse == _USE) || (g_IRoSts->Lte08SisoUse == _USE))
		{
			Sts->FwdOutAttn_2G_Lte08_S.SendUnitCnt = 1;
			rlen += GenAidData(Aid_FwdOutAttn_2G_Lte08_S, 	(INT8U *)&dptr[rlen], (INT8U *)&(Sts->FwdOutAttn_2G_Lte08_S), 	((1*4)+1));

			Sts->FwdPwr_2G_Lte08_S.SendUnitCnt = 1;
			rlen += GenAidData(Aid_FwdPwr_2G_Lte08_S, 		(INT8U *)&dptr[rlen], (INT8U *)&(Sts->FwdPwr_2G_Lte08_S), 		((2*4)+1));
		}

		if (g_IRoSts->Lte18SisoUse == _USE)
		{
			Sts->FwdAmpVSWRFail_Lte18_S.SendUnitCnt = 1;
			rlen += GenAidData(Aid_FwdAmpVSWRFail_Lte18_S, 	(INT8U *)&dptr[rlen], (INT8U *)&(Sts->FwdAmpVSWRFail_Lte18_S), 	((2*4)+1));
		}

		if ( (g_IRoSts->CdmaUse == _USE) || (g_IRoSts->Lte08SisoUse == _USE) )
		{
			Sts->FwdAmpVSWRFail_2G_Lte08_S.SendUnitCnt = 1;
			rlen += GenAidData(Aid_FwdAmpVSWRFail_2G_Lte08_S, 	(INT8U *)&dptr[rlen], (INT8U *)&(Sts->FwdAmpVSWRFail_2G_Lte08_S), 	((2*4)+1));
		}
		
		if ( (g_IRoSts->CdmaUse == _USE) || (g_IRoSts->Lte08SisoUse == _USE) || (g_IRoSts->Lte08MimoUse == _USE) )
		{
			Sts->DelayMeasuredValue_Lte08.SendUnitCnt = 1;
			rlen += GenAidData(Aid_DelayMeasuredValue_Lte08,	(INT8U *)&dptr[rlen], (INT8U *)&(Sts->DelayMeasuredValue_Lte08),	((2*4)+1));
		}

		if((BitRead(g_IRoSts->SfpInsertMain, 7) == 0) && (BitRead(g_IRoSts->SfpInsertMain, 6) == 0))		//실장	//2015-11-23
		{
			Sts->SpfTempBr0.SendUnitCnt = 1;
			rlen += GenAidData(Aid_SpfTempBr0, 				(INT8U *)&dptr[rlen], (INT8U *)&(Sts->SpfTempBr0), 				((2*4)+1));		
		}

		if((BitRead(g_IRoSts->SfpInsertExt0, 7) == 0) && (BitRead(g_IRoSts->SfpInsertExt0, 6) == 0))		//실장	//2015-11-23
		{
			Sts->SpfTempExt0.SendUnitCnt = 1;
			rlen += GenAidData(Aid_SpfTempExt0, 			(INT8U *)&dptr[rlen], (INT8U *)&(Sts->SpfTempExt0), 			((2*4)+1));		
		}

		if ((g_IRoSts->Lte08MimoUse == _USE) && (GetiRoRcuType() == __MiBOS_IRO_MIMO))
		{
			Sts->FwdPwr_Lte08_M.SendUnitCnt = 1;
			rlen += GenAidData(Aid_FwdPwr_Lte08_M, 			(INT8U *)&dptr[rlen], (INT8U *)&(Sts->FwdPwr_Lte08_M), 			((2*4)+1));

			Sts->FwdOutAttn_Lte08_M.SendUnitCnt = 1;
			rlen += GenAidData(Aid_FwdOutAttn_Lte08_M,		(INT8U *)&dptr[rlen], (INT8U *)&(Sts->FwdOutAttn_Lte08_M),		((1*4)+1));
		}

		if ((g_IRoSts->Lte18MimoUse == _USE) && (GetiRoRcuType() == __MiBOS_IRO_MIMO))
		{
			Sts->FwdPwr_Lte18_M.SendUnitCnt = 1;
			rlen += GenAidData(Aid_FwdPwr_Lte18_M, 			(INT8U *)&dptr[rlen], (INT8U *)&(Sts->FwdPwr_Lte18_M), 			((2*4)+1));

			Sts->FwdOutAttn_Lte18_M.SendUnitCnt = 1;
			rlen += GenAidData(Aid_FwdOutAttn_Lte18_M,		(INT8U *)&dptr[rlen], (INT8U *)&(Sts->FwdOutAttn_Lte18_M),		((1*4)+1));
		}

		//2017-03-15 Dtu Volt	
		Sts->DtuVolt.SendUnitCnt = 2;
		Sts->DtuVolt.UseFlag.Use1 = _USE;	
		if (GetiRoRcuType() == __MiBOS_IRO_MIMO)	Sts->DtuVolt.UseFlag.Use2 = _USE;	
		else 										Sts->DtuVolt.UseFlag.Use2 = _UNUSE;		
		rlen += GenAidData(Aid_DtuVolt, 			(INT8U *)&dptr[rlen], (INT8U *)&(Sts->DtuVolt), 						((4*4)+3)); 
		//


		if ((g_IRoSts->Lte08MimoUse == _USE) && (GetiRoRcuType() == __MiBOS_IRO_MIMO))
		{
			Sts->FwdAmpVSWRFail_Lte08_M.SendUnitCnt = 1;
			rlen += GenAidData(Aid_FwdAmpVSWRFail_Lte08_M, 			(INT8U *)&dptr[rlen], (INT8U *)&(Sts->FwdAmpVSWRFail_Lte08_M), 			((2*4)+1));
		}
		if ((g_IRoSts->Lte18MimoUse == _USE) && (GetiRoRcuType() == __MiBOS_IRO_MIMO))
		{
			Sts->FwdAmpVSWRFail_Lte18_M.SendUnitCnt = 1;
			rlen += GenAidData(Aid_FwdAmpVSWRFail_Lte18_M, 			(INT8U *)&dptr[rlen], (INT8U *)&(Sts->FwdAmpVSWRFail_Lte18_M), 			((2*4)+1));
		}

		if ((g_IRoSts->Lte21SisoUse == _USE) || (g_IRoSts->WcdmaUse == _USE) )
		{
			Sts->FwdAmpVSWRFail_WLte21_S.SendUnitCnt = 1;
			rlen += GenAidData(Aid_FwdAmpVSWRFail_WLte21_S,			(INT8U *)&dptr[rlen], (INT8U *)&(Sts->FwdAmpVSWRFail_WLte21_S),		((2*4)+1));
		}
		
		if ((g_IRoSts->Lte21MimoUse == _USE) && (GetiRoRcuType() == __MiBOS_IRO_MIMO))
		{
			Sts->FwdAmpVSWRFail_WLte21_M.SendUnitCnt = 1;
			rlen += GenAidData(Aid_FwdAmpVSWRFail_WLte21_M,			(INT8U *)&dptr[rlen], (INT8U *)&(Sts->FwdAmpVSWRFail_WLte21_M),		((2*4)+1));
		}
		
		if (g_IRoSts->Lte26SisoUse == _USE)
		{
			Sts->FwdAmpVSWRFail_Lte26_S.SendUnitCnt = 1;
			rlen += GenAidData(Aid_FwdAmpVSWRFail_Lte26_S,			(INT8U *)&dptr[rlen], (INT8U *)&(Sts->FwdAmpVSWRFail_Lte26_S),		((2*4)+1));
		}

		if ((g_IRoSts->Lte26MimoUse == _USE) && (GetiRoRcuType() == __MiBOS_IRO_MIMO))
		{
			Sts->FwdAmpVSWRFail_Lte26_M.SendUnitCnt = 1;
			rlen += GenAidData(Aid_FwdAmpVSWRFail_Lte26_M,			(INT8U *)&dptr[rlen], (INT8U *)&(Sts->FwdAmpVSWRFail_Lte26_M),		((2*4)+1));
		}
		
		if ( (g_IRoSts->Lte18SisoUse == _USE) || (g_IRoSts->Lte18MimoUse == _USE) )	//2020-04-16 20pncr	if ( (g_IRoSts->Lte08SisoUse == _USE) || (g_IRoSts->Lte08MimoUse == _USE) )
		{
			Sts->DelayMeasuredValue_Lte18.SendUnitCnt = 1;
			rlen += GenAidData(Aid_DelayMeasuredValue_Lte18,		(INT8U *)&dptr[rlen], (INT8U *)&(Sts->DelayMeasuredValue_Lte18),		((2*4)+1));
		}

		if ( (g_IRoSts->Lte21SisoUse == _USE) || (g_IRoSts->Lte21MimoUse == _USE) )
		{
			Sts->DelayMeasuredValue_Lte21.SendUnitCnt = 1;
			rlen += GenAidData(Aid_DelayMeasuredValue_Lte21,	(INT8U *)&dptr[rlen], (INT8U *)&(Sts->DelayMeasuredValue_Lte21),		((2*4)+1));
		}

		if ( (g_IRoSts->Lte26SisoUse == _USE) || (g_IRoSts->Lte26MimoUse == _USE) )
		{
			Sts->DelayMeasuredValue_Lte26.SendUnitCnt = 1;
			rlen += GenAidData(Aid_DelayMeasuredValue_Lte26,	(INT8U *)&dptr[rlen], (INT8U *)&(Sts->DelayMeasuredValue_Lte26),		((2*4)+1));
		}

		if (g_IRoSts->Lte21SisoUse == _USE)
		{
			Sts->FwdPwr_WLte21_S.SendUnitCnt = 1;
			rlen += GenAidData(Aid_FwdPwr_WLte21_S, 			(INT8U *)&dptr[rlen], (INT8U *)&(Sts->FwdPwr_WLte21_S), 				((2*4)+1));

			Sts->FwdOutAttn_WLte21_S.SendUnitCnt = 1;
			rlen += GenAidData(Aid_FwdOutAttn_WLte21_S, 		(INT8U *)&dptr[rlen], (INT8U *)&(Sts->FwdOutAttn_WLte21_S), 			((1*4)+1));
		}

		if ((g_IRoSts->Lte21MimoUse == _USE) && (GetiRoRcuType() == __MiBOS_IRO_MIMO))
		{
			Sts->FwdPwr_WLte21_M.SendUnitCnt = 1;
			rlen += GenAidData(Aid_FwdPwr_WLte21_M, 			(INT8U *)&dptr[rlen], (INT8U *)&(Sts->FwdPwr_WLte21_M), 				((2*4)+1));

			Sts->FwdOutAttn_WLte21_M.SendUnitCnt = 1;
			rlen += GenAidData(Aid_FwdOutAttn_WLte21_M, 		(INT8U *)&dptr[rlen], (INT8U *)&(Sts->FwdOutAttn_WLte21_M), 			((1*4)+1));
		}

		if (g_IRoSts->Lte26SisoUse == _USE)
		{	
			Sts->FwdCalPwr_Lte26_20M_S.SendUnitCnt = 1;
			rlen += GenAidData(Aid_FwdCalPwr_Lte26_20M_S, 		(INT8U *)&dptr[rlen], (INT8U *)&(Sts->FwdCalPwr_Lte26_20M_S), 			((2*4)+1));
			//2018-11-05 Delete item
			Sts->FwdOutDtuAttn_Lte26_20M_S.SendUnitCnt = 1;
			rlen += GenAidData(Aid_FwdOutDtuAttn_Lte26_20M_S, 	(INT8U *)&dptr[rlen], (INT8U *)&(Sts->FwdOutDtuAttn_Lte26_20M_S), 		((1*4)+1));
		}

		if ((g_IRoSts->Lte26MimoUse == _USE) && (GetiRoRcuType() == __MiBOS_IRO_MIMO))
		{
			Sts->FwdCalPwr_Lte26_20M_M.SendUnitCnt = 1;
			rlen += GenAidData(Aid_FwdCalPwr_Lte26_20M_M, 		(INT8U *)&dptr[rlen], (INT8U *)&(Sts->FwdCalPwr_Lte26_20M_M), 			((2*4)+1));
			//2018-11-05 Delete item
			Sts->FwdOutDtuAttn_Lte26_20M_M.SendUnitCnt = 1;
			rlen += GenAidData(Aid_FwdOutDtuAttn_Lte26_20M_M, 	(INT8U *)&dptr[rlen], (INT8U *)&(Sts->FwdOutDtuAttn_Lte26_20M_M), 		((1*4)+1));
		}

		if (g_IRoSts->Lte21SisoUse == _USE)
		{
			Sts->FwdCalPwr_Lte21_S.SendUnitCnt = 1;
			rlen += GenAidData(Aid_FwdCalPwr_Lte21_S, 			(INT8U *)&dptr[rlen], (INT8U *)&(Sts->FwdCalPwr_Lte21_S), 				((2*4)+1));
		}

		if ((g_IRoSts->Lte21MimoUse == _USE) && (GetiRoRcuType() == __MiBOS_IRO_MIMO))
		{
			Sts->FwdCalPwr_Lte21_M.SendUnitCnt = 1;
			rlen += GenAidData(Aid_FwdCalPwr_Lte21_M, 			(INT8U *)&dptr[rlen], (INT8U *)&(Sts->FwdCalPwr_Lte21_M), 				((2*4)+1));
		}

		//check?
		if (g_IRoSts->WcdmaUse == _USE)
		{
			Sts->FwdCalPwr_3G_M.SendUnitCnt = 1;
			rlen += GenAidData(Aid_FwdCalPwr_3G_M, 				(INT8U *)&dptr[rlen], (INT8U *)&(Sts->FwdCalPwr_3G_M), 					((2*4)+1));
		}
		//2018-11-05 Delete item
		if (g_IRoSts->Lte21SisoUse == _USE)
		{
			Sts->FwdOutDtuAttn_Lte21_S.SendUnitCnt = 1;
			rlen += GenAidData(Aid_FwdOutDtuAttn_Lte21_S, 		(INT8U *)&dptr[rlen], (INT8U *)&(Sts->FwdOutDtuAttn_Lte21_S), 			((1*4)+1));
		}
		//2018-11-05 Delete item
		if ((g_IRoSts->Lte21MimoUse == _USE) && (GetiRoRcuType() == __MiBOS_IRO_MIMO))
		{
			Sts->FwdOutDtuAttn_Lte21_M.SendUnitCnt = 1;
			rlen += GenAidData(Aid_FwdOutDtuAttn_Lte21_M,	 	(INT8U *)&dptr[rlen], (INT8U *)&(Sts->FwdOutDtuAttn_Lte21_M), 			((1*4)+1));

			Sts->FwdOutDtuAttn_3G_M.SendUnitCnt = 1;
			rlen += GenAidData(Aid_FwdOutDtuAttn_3G_M, 			(INT8U *)&dptr[rlen], (INT8U *)&(Sts->FwdOutDtuAttn_3G_M), 				((1*4)+1));
		}

		if((BitRead(g_IRoSts->SfpInsertMain, 7) == 0) && (BitRead(g_IRoSts->SfpInsertMain, 6) == 0))		
		{
			Sts->SpfVccBr0.SendUnitCnt = 1;
			rlen += GenAidData(Aid_SpfVccBr0, 				(INT8U *)&dptr[rlen], (INT8U *)&(Sts->SpfVccBr0), 				((2*4)+1));
			Sts->SpfTxBiasBr0.SendUnitCnt = 1;
			rlen += GenAidData(Aid_SpfTxBiasBr0, 			(INT8U *)&dptr[rlen], (INT8U *)&(Sts->SpfTxBiasBr0), 			((2*4)+1));
		}

		if((BitRead(g_IRoSts->SfpInsertExt0, 7) == 0) && (BitRead(g_IRoSts->SfpInsertExt0, 6) == 0))		
		{
			Sts->SpfVccExt0.SendUnitCnt = 1;
			rlen += GenAidData(Aid_SpfVccExt0, 				(INT8U *)&dptr[rlen], (INT8U *)&(Sts->SpfVccExt0), 				((2*4)+1));
			Sts->SpfTxBiasExt0.SendUnitCnt = 1;
			rlen += GenAidData(Aid_SpfTxBiasExt0, 			(INT8U *)&dptr[rlen], (INT8U *)&(Sts->SpfTxBiasExt0), 			((2*4)+1));
		}

		//2021-09-24
		if (g_IRoSts->Lte08SisoUse == _USE)
		{
			Sts->Rssi_Lte08_S.SendUnitCnt = 1;
			rlen += GenAidData(Aid_Rssi_Lte08_S, 		(INT8U *)&dptr[rlen], (INT8U *)&(Sts->Rssi_Lte08_S), 			((2*4)+1));
		}
		
		if (AmpUseFlagReturnFunc(PAU_LTE18_S_INX) == _USE)
		{
			Sts->Rssi_Lte18_S.SendUnitCnt = 1;
			rlen += GenAidData(Aid_Rssi_Lte18_S, 		(INT8U *)&dptr[rlen], (INT8U *)&(Sts->Rssi_Lte18_S), 			((2*4)+1));
		}
		//2021-09-24:11-25
		if (g_IRoSts->WcdmaUse == _USE)
		{
			Sts->Rssi_3G_S.SendUnitCnt = 1;
			rlen += GenAidData(Aid_Rssi_3G_S, 			(INT8U *)&dptr[rlen], (INT8U *)&(Sts->Rssi_3G_S), 				((2*4)+1));
		}
		//2021-09-24:11-25
		if (AmpUseFlagReturnFunc(PAU_WLTE21_S_INX) == _USE)
		{
			Sts->Rssi_Lte21_S.SendUnitCnt = 1;
			rlen += GenAidData(Aid_Rssi_Lte21_S, 		(INT8U *)&dptr[rlen], (INT8U *)&(Sts->Rssi_Lte21_S), 			((2*4)+1));
		}

		if (AmpUseFlagReturnFunc(PAU_LTE26_S_INX) == _USE)
		{
			Sts->Rssi_Lte26_20M_S.SendUnitCnt = 1;
			rlen += GenAidData(Aid_Rssi_Lte26_20M_S, 	(INT8U *)&dptr[rlen], (INT8U *)&(Sts->Rssi_Lte26_20M_S), 		((2*4)+1));
		}

		if (AmpUseFlagReturnFunc(PAU_LTE26_S_INX) == _USE)
		{
			Sts->Rssi_Lte26_10M_S.SendUnitCnt = 1;
			rlen += GenAidData(Aid_Rssi_Lte26_10M_S, 	(INT8U *)&dptr[rlen], (INT8U *)&(Sts->Rssi_Lte26_10M_S), 		((2*4)+1));
		}

		if (AmpUseFlagReturnFunc(PAU_LTE08_M_INX) == _USE)
		{
			Sts->Rssi_Lte08_M.SendUnitCnt = 1;
			rlen += GenAidData(Aid_Rssi_Lte08_M, 		(INT8U *)&dptr[rlen], (INT8U *)&(Sts->Rssi_Lte08_M), 			((2*4)+1));
		}

		if (AmpUseFlagReturnFunc(PAU_LTE18_M_INX) == _USE)
		{
			Sts->Rssi_Lte18_M.SendUnitCnt = 1;
			rlen += GenAidData(Aid_Rssi_Lte18_M, 		(INT8U *)&dptr[rlen], (INT8U *)&(Sts->Rssi_Lte18_M), 			((2*4)+1));
		}
		//2021-09-24:11-25
		if (g_IRoSts->WcdmaUse == _USE)
		{
			Sts->Rssi_3G_M.SendUnitCnt = 1;
			rlen += GenAidData(Aid_Rssi_3G_M, 			(INT8U *)&dptr[rlen], (INT8U *)&(Sts->Rssi_3G_M), 				((2*4)+1));
		}
		//2021-09-24:11-25
		if (AmpUseFlagReturnFunc(PAU_WLTE21_M_INX) == _USE)
		{
			Sts->Rssi_Lte21_M.SendUnitCnt = 1;
			rlen += GenAidData(Aid_Rssi_Lte21_M, 		(INT8U *)&dptr[rlen], (INT8U *)&(Sts->Rssi_Lte21_M), 			((2*4)+1));
		}

		if (AmpUseFlagReturnFunc(PAU_LTE26_M_INX) == _USE)
		{
			Sts->Rssi_Lte26_20M_M.SendUnitCnt = 1;
			rlen += GenAidData(Aid_Rssi_Lte26_20M_M, 	(INT8U *)&dptr[rlen], (INT8U *)&(Sts->Rssi_Lte26_20M_M), 		((2*4)+1));
		}

		if (AmpUseFlagReturnFunc(PAU_LTE26_M_INX) == _USE)
		{
			Sts->Rssi_Lte26_10M_M.SendUnitCnt = 1;
			rlen += GenAidData(Aid_Rssi_Lte26_10M_M, 	(INT8U *)&dptr[rlen], (INT8U *)&(Sts->Rssi_Lte26_10M_M), 		((2*4)+1));
		}

		if (g_IRoSts->Lte26SisoUse == _USE)
		{
			Sts->FwdCalPwr_Lte26_10M_S.SendUnitCnt = 1;
			rlen += GenAidData(Aid_FwdCalPwr_Lte26_10M_S, 		(INT8U *)&dptr[rlen], (INT8U *)&(Sts->FwdCalPwr_Lte26_10M_S), 			((2*4)+1));
			//2018-11-05 Delete item
			Sts->FwdOutDtuAttn_Lte26_10M_S.SendUnitCnt = 1;
			rlen += GenAidData(Aid_FwdOutDtuAttn_Lte26_10M_S, 	(INT8U *)&dptr[rlen], (INT8U *)&(Sts->FwdOutDtuAttn_Lte26_10M_S), 		((1*4)+1));
		}

		if ((g_IRoSts->Lte26MimoUse == _USE) && (GetiRoRcuType() == __MiBOS_IRO_MIMO))
		{
			Sts->FwdCalPwr_Lte26_10M_M.SendUnitCnt = 1;
			rlen += GenAidData(Aid_FwdCalPwr_Lte26_10M_M, 		(INT8U *)&dptr[rlen], (INT8U *)&(Sts->FwdCalPwr_Lte26_10M_M), 			((2*4)+1));
			//2018-11-05 Delete item
			Sts->FwdOutDtuAttn_Lte26_10M_M.SendUnitCnt = 1;
			rlen += GenAidData(Aid_FwdOutDtuAttn_Lte26_10M_M, 	(INT8U *)&dptr[rlen], (INT8U *)&(Sts->FwdOutDtuAttn_Lte26_10M_M), 		((1*4)+1));
		}
		
		if (g_IRoSts->Lte26SisoUse == _USE)
		{
			Sts->FwdPwr_Lte26_20M_10M_S.SendUnitCnt = 1;
			rlen += GenAidData(Aid_FwdPwr_Lte26_20M_10M_S, 		(INT8U *)&dptr[rlen], (INT8U *)&(Sts->FwdPwr_Lte26_20M_10M_S), 			((2*4)+1));
			Sts->FwdOutAttn_Lte26_20M_10M_S.SendUnitCnt = 1;
			rlen += GenAidData(Aid_FwdOutAttn_Lte26_20M_10M_S, 	(INT8U *)&dptr[rlen], (INT8U *)&(Sts->FwdOutAttn_Lte26_20M_10M_S), 		((1*4)+1));
		}

		if ((g_IRoSts->Lte26MimoUse == _USE) && (GetiRoRcuType() == __MiBOS_IRO_MIMO))
		{
			Sts->FwdPwr_Lte26_20M_10M_M.SendUnitCnt = 1;
			rlen += GenAidData(Aid_FwdPwr_Lte26_20M_10M_M, 		(INT8U *)&dptr[rlen], (INT8U *)&(Sts->FwdPwr_Lte26_20M_10M_M), 			((2*4)+1));
			Sts->FwdOutAttn_Lte26_20M_10M_M.SendUnitCnt = 1;
			rlen += GenAidData(Aid_FwdOutAttn_Lte26_20M_10M_M, 	(INT8U *)&dptr[rlen], (INT8U *)&(Sts->FwdOutAttn_Lte26_20M_10M_M), 		((1*4)+1));
		}

		//2018-11-05 Delete item	
		if (g_IRoSts->Lte18SisoUse == _USE)
		{
			Sts->FwdOutDtuAttn_Lte18_S.SendUnitCnt = 1;
			rlen += GenAidData(Aid_FwdOutDtuAttn_Lte18_S, 		(INT8U *)&dptr[rlen], (INT8U *)&(Sts->FwdOutDtuAttn_Lte18_S), 			((1*4)+1));
		}
		//2018-11-05 Delete item
		if ((g_IRoSts->Lte18MimoUse == _USE) && (GetiRoRcuType() == __MiBOS_IRO_MIMO))
		{
			Sts->FwdOutDtuAttn_Lte18_M.SendUnitCnt = 1;
			rlen += GenAidData(Aid_FwdOutDtuAttn_Lte18_M, 		(INT8U *)&dptr[rlen], (INT8U *)&(Sts->FwdOutDtuAttn_Lte18_M), 			((1*4)+1));
		}

		if ((g_IRoSts->Lte21SisoUse == _USE) || (g_IRoSts->WcdmaUse == _USE))
		{
			Sts->FwdOutVariAttn_WLte21_S.SendUnitCnt = 1;
			rlen += GenAidData(Aid_FwdOutVariAttn_WLte21_S, 	(INT8U *)&dptr[rlen], (INT8U *)&(Sts->FwdOutVariAttn_WLte21_S), 		((1*4)+1));
		}
		if ((g_IRoSts->Lte21MimoUse == _USE) && (GetiRoRcuType() == __MiBOS_IRO_MIMO))
		{
			Sts->FwdOutVariAttn_WLte21_M.SendUnitCnt = 1;
			rlen += GenAidData(Aid_FwdOutVariAttn_WLte21_M, 	(INT8U *)&dptr[rlen], (INT8U *)&(Sts->FwdOutVariAttn_WLte21_M), 		((1*4)+1));
		}

		if ((g_IRoSts->Lte08SisoUse == _USE) || (g_IRoSts->CdmaUse == _USE))
		{
			Sts->FwdOutVariAttn_2G_Lte08_S.SendUnitCnt = 1;
			rlen += GenAidData(Aid_FwdOutVariAttn_2G_Lte08_S, 	(INT8U *)&dptr[rlen], (INT8U *)&(Sts->FwdOutVariAttn_2G_Lte08_S), 		((1*4)+1));
		}
		if ((g_IRoSts->Lte08MimoUse == _USE) && (GetiRoRcuType() == __MiBOS_IRO_MIMO))
		{
			Sts->FwdOutVariAttn_Lte08_M.SendUnitCnt = 1;
			rlen += GenAidData(Aid_FwdOutVariAttn_Lte08_M, 		(INT8U *)&dptr[rlen], (INT8U *)&(Sts->FwdOutVariAttn_Lte08_M), 			((1*4)+1));
		}

		if (g_IRoSts->Lte18SisoUse == _USE)
		{
			Sts->FwdOutVariAttn_Lte18_S.SendUnitCnt = 1;
			rlen += GenAidData(Aid_FwdOutVariAttn_Lte18_S, 		(INT8U *)&dptr[rlen], (INT8U *)&(Sts->FwdOutVariAttn_Lte18_S), 			((1*4)+1));
		}
		if ((g_IRoSts->Lte18MimoUse == _USE) && (GetiRoRcuType() == __MiBOS_IRO_MIMO))
		{
			Sts->FwdOutVariAttn_Lte18_M.SendUnitCnt = 1;
			rlen += GenAidData(Aid_FwdOutVariAttn_Lte18_M, 		(INT8U *)&dptr[rlen], (INT8U *)&(Sts->FwdOutVariAttn_Lte18_M), 			((1*4)+1));
		}

		if (g_IRoSts->Lte26SisoUse == _USE)
		{
			Sts->FwdOutVariAttn_Lte26_20M_10M_S.SendUnitCnt = 1;
			rlen += GenAidData(Aid_FwdOutVariAttn_Lte26_20M_10M_S, 	(INT8U *)&dptr[rlen], (INT8U *)&(Sts->FwdOutVariAttn_Lte26_20M_10M_S), 	((1*4)+1));
		}
		if ((g_IRoSts->Lte26MimoUse == _USE) && (GetiRoRcuType() == __MiBOS_IRO_MIMO))
		{
			Sts->FwdOutVariAttn_Lte26_20M_10M_M.SendUnitCnt = 1;
			rlen += GenAidData(Aid_FwdOutVariAttn_Lte26_20M_10M_M, 	(INT8U *)&dptr[rlen], (INT8U *)&(Sts->FwdOutVariAttn_Lte26_20M_10M_M), 	((1*4)+1));
		}
		//2018-11-05 Delete item
		if ((g_IRoSts->Lte08MimoUse == _USE) && (GetiRoRcuType() == __MiBOS_IRO_MIMO))
		{
			Sts->FwdOutDtuAttn_Lte08_M.SendUnitCnt = 1;
			rlen += GenAidData(Aid_FwdOutDtuAttn_Lte08_M, 		(INT8U *)&dptr[rlen], (INT8U *)&(Sts->FwdOutDtuAttn_Lte08_M), 			((1*4)+1));
		}	
		
	}
	/////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////
	//Internal
	/////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////
	if (PacketInx == STATS_PACKET_INX2)
	{
		rlen = 0;
		if (AmpOffContinuReportChk() == TRUE) //2021-09-24
		{
			PacketIndex[0] = STATS_PACKET_INX2;		
			PacketIndex[1] = 3;		
		}
		else
		{
			PacketIndex[0] = STATS_PACKET_INX2;
			PacketIndex[1] = 2;
		}		
		//PacketIndex[0] = 2;		//2021-09-24	//2021-03-23	PacketIndex[0] = 2;
		//PacketIndex[1] = 3;		//2021-09-24	//2021-03-23	PacketIndex[1] = 2;
		g_SysSts->Stats_Sts.SendPacketInx = STATS_PACKET_INX2;		//2016-09-02
		
		dptr[rlen++] = (Aid_RepeaterAlarm >> 8) & 0xff;
		dptr[rlen++] = (Aid_RepeaterAlarm >> 0) & 0xff;
		dptr[rlen++] = 2 * (sizeof(ST_IRO_AlmDataStr));
		for(i = 0; i < (sizeof(ST_IRO_AlmDataStr)); i++)	dptr[rlen++] = *((INT8U *)&(g_IRoSts->SuppressionAlm) + i);
		for(i = 0; i < (sizeof(ST_IRO_AlmDataStr)); i++)	dptr[rlen++] = *((INT8U *)&(g_IRoSts->IRoAlm) + i);

	//	rlen += GenAidData(Aid_StatsBasePeriod, 		(INT8U *)&dptr[rlen], (INT8U *)&(Sts->StatsBasePeriod), 			2);		
		rlen += GenAidData(Aid_StatsStartTime, 			(INT8U *)&dptr[rlen], (INT8U *)&(Sts->StatsStartTime), 				6);		
		rlen += GenAidData(Aid_StatsReportPeriod, 		(INT8U *)&dptr[rlen], (INT8U *)&(Sts->StatsReportPeriod), 			1);		
		rlen += GenAidData(Aid_PacketIndex, 			(INT8U *)&dptr[rlen], PacketIndex, 									2);		

		//ModuleTemp	
		Sts->ModuleTemp.SendUnitCnt = 8;
		memset((INT8U *)&Sts->ModuleTemp.UseFlag.Data[0], 0x00, 2);		//Flag Clear
		Sts->ModuleTemp.UseFlag.Use1 = AmpUseFlagReturnFunc(PAU_WLTE21_S_INX);	
		Sts->ModuleTemp.UseFlag.Use2 = AmpUseFlagReturnFunc(PAU_2G_LTE08_S_INX);
		Sts->ModuleTemp.UseFlag.Use3 = AmpUseFlagReturnFunc(PAU_LTE18_S_INX);
		Sts->ModuleTemp.UseFlag.Use4 = AmpUseFlagReturnFunc(PAU_LTE26_S_INX);
		if (GetiRoRcuType() == __MiBOS_IRO_MIMO)
		{
			Sts->ModuleTemp.UseFlag.Use5 = AmpUseFlagReturnFunc(PAU_WLTE21_M_INX);	
			Sts->ModuleTemp.UseFlag.Use6 = AmpUseFlagReturnFunc(PAU_LTE08_M_INX);
			Sts->ModuleTemp.UseFlag.Use7 = AmpUseFlagReturnFunc(PAU_LTE18_M_INX);
			Sts->ModuleTemp.UseFlag.Use8 = AmpUseFlagReturnFunc(PAU_LTE26_M_INX);
		}
		rlen += GenAidData(Aid_ModuleTemp,					(INT8U *)&dptr[rlen], (INT8U *)&(Sts->ModuleTemp), 				((8*4)+3));		// 8 : Path, 4 : MaxVal~Reserved, 3 : SendUnitCnt+UseFlag

		//PsuTemp		//2018-11-05
		Sts->PsuTemp.SendUnitCnt = 1;		
		rlen += GenAidData(Aid_PsuTemp,						(INT8U *)&dptr[rlen], (INT8U *)&(Sts->PsuTemp), 				sizeof(ST_StatsInt8S1Bytestr)); 

		//BIPError0Cnt
		if((BitRead(g_IRoSts->SfpInsertMain, 7) == 0) && (BitRead(g_IRoSts->SfpInsertMain, 6) == 0))		
		{
			Sts->BIPError0Cnt.SendUnitCnt = 1;
			rlen += GenAidData(Aid_BIPError0Cnt,			(INT8U *)&dptr[rlen], (INT8U *)&(Sts->BIPError0Cnt), 			((2*4)+1));		// 2 : 2Byte, 4 : MaxVal~Reserved, 3 : SendUnitCnt+UseFlag
		}
		//ExtBIPError0Cnt	
		if((BitRead(g_IRoSts->SfpInsertExt0, 7) == 0) && (BitRead(g_IRoSts->SfpInsertExt0, 6) == 0))		
		{
			Sts->ExtBIPError0Cnt.SendUnitCnt = 1;
			rlen += GenAidData(Aid_ExtBIPError0Cnt,			(INT8U *)&dptr[rlen], (INT8U *)&(Sts->ExtBIPError0Cnt), 		((2*4)+1)); 
		}
		if (GetiRoRcuType() == __MiBOS_IRO_MIMO)
		{
			//ExtBIPError1Cnt	
			//2016-08-26 check?	if((BitRead(g_IRoSts->SfpInsertExt1, 7) == 0) && (BitRead(g_IRoSts->SfpInsertExt1, 6) == 0))		
			{
				Sts->ExtBIPError1Cnt.SendUnitCnt = 1;
				rlen += GenAidData(Aid_ExtBIPError1Cnt,			(INT8U *)&dptr[rlen], (INT8U *)&(Sts->ExtBIPError1Cnt), 		((2*4)+1)); 
			}
			//ExtBIPError2Cnt	
			//2016-08-26 check?	if((BitRead(g_IRoSts->SfpInsertExt2, 7) == 0) && (BitRead(g_IRoSts->SfpInsertExt2, 6) == 0))		
			{
				Sts->ExtBIPError2Cnt.SendUnitCnt = 1;		//2018-11-05
				rlen += GenAidData(Aid_ExtBIPError2Cnt,		(INT8U *)&dptr[rlen], (INT8U *)&(Sts->ExtBIPError2Cnt), 		((2*4)+1)); 
			}
		}

		//Fwd0DigInPwr		//2018-11-05
		Sts->Fwd0DigInPwr.SendUnitCnt = 10;	//2018-11-16
		memset((INT8U *)&Sts->Fwd0DigInPwr.UseFlag.Data[0], 0x00, 2);		//Flag Clear
		Sts->Fwd0DigInPwr.UseFlag.Use1 = _USE;
		Sts->Fwd0DigInPwr.UseFlag.Use2 = _USE;
		Sts->Fwd0DigInPwr.UseFlag.Use3 = _USE;
		Sts->Fwd0DigInPwr.UseFlag.Use4 = _USE;
		Sts->Fwd0DigInPwr.UseFlag.Use5 = _USE;
		Sts->Fwd0DigInPwr.UseFlag.Use6 = _USE;
		Sts->Fwd0DigInPwr.UseFlag.Use7 = _USE;
		rlen += GenAidData(Aid_Fwd0DigInPwr,				(INT8U *)&dptr[rlen], (INT8U *)&(Sts->Fwd0DigInPwr),				sizeof(ST_MhsFwdDigIndex1SByte)); 
		//Fwd1DigInPwr		//2018-11-05
		if (GetiRoRcuType() == __MiBOS_IRO_MIMO)
		{
			Sts->Fwd1DigInPwr.SendUnitCnt = 10;	//2018-11-16
			memset((INT8U *)&Sts->Fwd1DigInPwr.UseFlag.Data[0], 0x00, 2);		//Flag Clear
			Sts->Fwd1DigInPwr.UseFlag.Use1 = _USE;
			Sts->Fwd1DigInPwr.UseFlag.Use2 = _USE;
			Sts->Fwd1DigInPwr.UseFlag.Use3 = _USE;
			Sts->Fwd1DigInPwr.UseFlag.Use4 = _USE;
			Sts->Fwd1DigInPwr.UseFlag.Use5 = _USE;
			Sts->Fwd1DigInPwr.UseFlag.Use6 = _USE;
			Sts->Fwd1DigInPwr.UseFlag.Use7 = _USE;
			rlen += GenAidData(Aid_Fwd1DigInPwr,			(INT8U *)&dptr[rlen], (INT8U *)&(Sts->Fwd1DigInPwr),				sizeof(ST_MhsFwdDigIndex1SByte)); 
		}
		//Rvs0InPwr
		Sts->Rvs0InPwr.SendUnitCnt = 8;
		memset((INT8U *)&Sts->Rvs0InPwr.UseFlag.Data[0], 0x00, 2);		//Flag Clear
		Sts->Rvs0InPwr.UseFlag.Use1 = AmpUseFlagReturnFunc(PAU_WLTE21_S_INX);	
		Sts->Rvs0InPwr.UseFlag.Use2 = AmpUseFlagReturnFunc(PAU_2G_LTE08_S_INX);
		Sts->Rvs0InPwr.UseFlag.Use3 = AmpUseFlagReturnFunc(PAU_LTE18_S_INX);
		Sts->Rvs0InPwr.UseFlag.Use4 = AmpUseFlagReturnFunc(PAU_LTE26_S_INX);
		if (GetiRoRcuType() == __MiBOS_IRO_MIMO)
		{
			Sts->Rvs0InPwr.UseFlag.Use5 = AmpUseFlagReturnFunc(PAU_WLTE21_M_INX);	
			Sts->Rvs0InPwr.UseFlag.Use6 = AmpUseFlagReturnFunc(PAU_LTE08_M_INX);
			Sts->Rvs0InPwr.UseFlag.Use7 = AmpUseFlagReturnFunc(PAU_LTE18_M_INX);
			Sts->Rvs0InPwr.UseFlag.Use8 = AmpUseFlagReturnFunc(PAU_LTE26_M_INX);
		}	
		rlen += GenAidData(Aid_Rvs0InPwr,				(INT8U *)&dptr[rlen], (INT8U *)&(Sts->Rvs0InPwr),					(((8*2)*4)+3));	// (8*2) : 8 Path * 2Byte, 4 : MaxVal~Reserved, 3 : SendUnitCnt+UseFlag
		//Rvs0AlcAttn
		Sts->Rvs0AlcAttn.SendUnitCnt = 8;
		memset((INT8U *)&Sts->Rvs0AlcAttn.UseFlag.Data[0], 0x00, 2);		//Flag Clear
		Sts->Rvs0AlcAttn.UseFlag.Use1 = AmpUseFlagReturnFunc(PAU_WLTE21_S_INX);	
		Sts->Rvs0AlcAttn.UseFlag.Use2 = AmpUseFlagReturnFunc(PAU_2G_LTE08_S_INX);
		Sts->Rvs0AlcAttn.UseFlag.Use3 = AmpUseFlagReturnFunc(PAU_LTE18_S_INX);
		Sts->Rvs0AlcAttn.UseFlag.Use4 = AmpUseFlagReturnFunc(PAU_LTE26_S_INX);
		if (GetiRoRcuType() == __MiBOS_IRO_MIMO)
		{
			Sts->Rvs0AlcAttn.UseFlag.Use5 = AmpUseFlagReturnFunc(PAU_WLTE21_M_INX);	
			Sts->Rvs0AlcAttn.UseFlag.Use6 = AmpUseFlagReturnFunc(PAU_LTE08_M_INX);
			Sts->Rvs0AlcAttn.UseFlag.Use7 = AmpUseFlagReturnFunc(PAU_LTE18_M_INX);
			Sts->Rvs0AlcAttn.UseFlag.Use8 = AmpUseFlagReturnFunc(PAU_LTE26_M_INX);
		}
		rlen += GenAidData(Aid_Rvs0AlcAttn, 			(INT8U *)&dptr[rlen], (INT8U *)&(Sts->Rvs0AlcAttn), 				((8*4)+3)); 

		///////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////
		//Packet Index 2/2
		///////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////


		//Rvs1InPwr
		Sts->Rvs1InPwr.SendUnitCnt = 2;		//2018-11-05
		memset((INT8U *)&Sts->Rvs1InPwr.UseFlag.Data[0], 0x00, 2);		//Flag Clear
		Sts->Rvs1InPwr.UseFlag.Use1 = AmpUseFlagReturnFunc(PAU_LTE26_S_INX);	
		if (GetiRoRcuType() == __MiBOS_IRO_MIMO)
		{
			Sts->Rvs1InPwr.UseFlag.Use2 = AmpUseFlagReturnFunc(PAU_LTE26_M_INX);
		}	
		rlen += GenAidData(Aid_Rvs1InPwr,				(INT8U *)&dptr[rlen], (INT8U *)&(Sts->Rvs1InPwr),					(((4*2)*4)+3));
		//Rvs1AlcAttn	//2018-11-05
		Sts->Rvs1AlcAttn.SendUnitCnt = 2;
		memset((INT8U *)&Sts->Rvs1AlcAttn.UseFlag.Data[0], 0x00, 2);		//Flag Clear
		Sts->Rvs1AlcAttn.UseFlag.Use1 = AmpUseFlagReturnFunc(PAU_LTE26_S_INX);	
		if (GetiRoRcuType() == __MiBOS_IRO_MIMO)
		{
			Sts->Rvs1AlcAttn.UseFlag.Use2 = AmpUseFlagReturnFunc(PAU_LTE26_M_INX);	
		}
		rlen += GenAidData(Aid_Rvs1AlcAttn, 			(INT8U *)&dptr[rlen], (INT8U *)&(Sts->Rvs1AlcAttn), 				((4*4)+3)); //2018-11-16

		//AmpStsRetrunLoss
		Sts->AmpStsRetrunLoss.SendUnitCnt = 8;
		memset((INT8U *)&Sts->AmpStsRetrunLoss.UseFlag.Data[0], 0x00, 2);		//Flag Clear
		Sts->AmpStsRetrunLoss.UseFlag.Use1 = AmpUseFlagReturnFunc(PAU_WLTE21_S_INX);	
		Sts->AmpStsRetrunLoss.UseFlag.Use2 = AmpUseFlagReturnFunc(PAU_2G_LTE08_S_INX);
		Sts->AmpStsRetrunLoss.UseFlag.Use3 = AmpUseFlagReturnFunc(PAU_LTE18_S_INX);
		Sts->AmpStsRetrunLoss.UseFlag.Use4 = AmpUseFlagReturnFunc(PAU_LTE26_S_INX);
		if (GetiRoRcuType() == __MiBOS_IRO_MIMO)
		{
			Sts->AmpStsRetrunLoss.UseFlag.Use5 = AmpUseFlagReturnFunc(PAU_WLTE21_M_INX);	
			Sts->AmpStsRetrunLoss.UseFlag.Use6 = AmpUseFlagReturnFunc(PAU_LTE08_M_INX);
			Sts->AmpStsRetrunLoss.UseFlag.Use7 = AmpUseFlagReturnFunc(PAU_LTE18_M_INX);
			Sts->AmpStsRetrunLoss.UseFlag.Use8 = AmpUseFlagReturnFunc(PAU_LTE26_M_INX);
		}	
		rlen += GenAidData(Aid_AmpStsRetrunLoss, 		(INT8U *)&dptr[rlen], (INT8U *)&(Sts->AmpStsRetrunLoss), 			(((8*2)*4)+3));

		//DelayMeasureRo
		Sts->DelayMeasureRo.SendUnitCnt = 2;
		memset((INT8U *)&Sts->DelayMeasureRo.UseFlag.Data[0], 0x00, 2);		//Flag Clear

		if((BitRead(g_IRoSts->SfpInsertExt0, 7) == 0) && (BitRead(g_IRoSts->SfpInsertExt0, 6) == 0))		
		{
			 Sts->DelayMeasureRo.UseFlag.Use1 = _USE;		//SET;
		}
		else Sts->DelayMeasureRo.UseFlag.Use1 = _UNUSE;		//RESET;
		
		rlen += GenAidData(Aid_DelayMeasureRo, 				(INT8U *)&dptr[rlen], (INT8U *)&(Sts->DelayMeasureRo), 			(((2*2)*4)+3));

		//Rvs0DigInPwr
		Sts->Rvs0DigInPwr.SendUnitCnt = 8;
		memset((INT8U *)&Sts->Rvs0DigInPwr.UseFlag.Data[0], 0x00, 2);		//Flag Clear
		Sts->Rvs0DigInPwr.UseFlag.Use1 = g_IRoSts->WcdmaUse;	
		Sts->Rvs0DigInPwr.UseFlag.Use2 = g_IRoSts->Lte21SisoUse;
		Sts->Rvs0DigInPwr.UseFlag.Use3 = g_IRoSts->CdmaUse;
		Sts->Rvs0DigInPwr.UseFlag.Use4 = g_IRoSts->Lte08SisoUse;
		Sts->Rvs0DigInPwr.UseFlag.Use5 = g_IRoSts->Lte18SisoUse;
		Sts->Rvs0DigInPwr.UseFlag.Use6 = g_IRoSts->Lte26SisoUse;
		Sts->Rvs0DigInPwr.UseFlag.Use7 = g_IRoSts->Lte26SisoUse;
		rlen += GenAidData(Aid_Rvs0DigInPwr,				(INT8U *)&dptr[rlen], (INT8U *)&(Sts->Rvs0DigInPwr),			(((8*2)*4)+3));

		if (GetiRoRcuType() == __MiBOS_IRO_MIMO)
		{
			//Rvs1DigInPwr
			Sts->Rvs1DigInPwr.SendUnitCnt = 8;
			memset((INT8U *)&Sts->Rvs1DigInPwr.UseFlag.Data[0], 0x00, 2);		//Flag Clear
			Sts->Rvs1DigInPwr.UseFlag.Use1 = g_IRoSts->WcdmaUse;	
			Sts->Rvs1DigInPwr.UseFlag.Use2 = g_IRoSts->Lte21MimoUse;
			Sts->Rvs1DigInPwr.UseFlag.Use3 = g_IRoSts->CdmaUse;			//2018-11-16
			Sts->Rvs1DigInPwr.UseFlag.Use4 = g_IRoSts->Lte08MimoUse;
			Sts->Rvs1DigInPwr.UseFlag.Use5 = g_IRoSts->Lte18MimoUse;
			Sts->Rvs1DigInPwr.UseFlag.Use6 = g_IRoSts->Lte26MimoUse;
			Sts->Rvs1DigInPwr.UseFlag.Use7 = g_IRoSts->Lte26MimoUse;
			rlen += GenAidData(Aid_Rvs1DigInPwr,				(INT8U *)&dptr[rlen], (INT8U *)&(Sts->Rvs1DigInPwr),			(((8*2)*4)+3));
		}
	 	//2018-05-29 2018 PNCR	//2017-11-29
		Sts->HardClippingCnt.SendUnitCnt = 8;
		if ((g_IRoSts->Lte21SisoUse == _USE) || (g_IRoSts->WcdmaUse == _USE))
			 Sts->HardClippingCnt.UseFlag.Use1 = SET;
		else Sts->HardClippingCnt.UseFlag.Use1 = RESET; 	
		
		if ((g_IRoSts->Lte08SisoUse == _USE) || (g_IRoSts->CdmaUse == _USE))
			 Sts->HardClippingCnt.UseFlag.Use2 = SET;
		else Sts->HardClippingCnt.UseFlag.Use2 = RESET; 	
		
		Sts->HardClippingCnt.UseFlag.Use3 = g_IRoSts->Lte18SisoUse;
		Sts->HardClippingCnt.UseFlag.Use4 = g_IRoSts->Lte26SisoUse;

		Sts->HardClippingCnt.UseFlag.Use5 = g_IRoSts->Lte21MimoUse;
		Sts->HardClippingCnt.UseFlag.Use6 = g_IRoSts->Lte08MimoUse;
		Sts->HardClippingCnt.UseFlag.Use7 = g_IRoSts->Lte18MimoUse;
		Sts->HardClippingCnt.UseFlag.Use8 = g_IRoSts->Lte26MimoUse;
		
		rlen += GenAidData(Aid_HardClippingCnt,				(INT8U *)&dptr[rlen], (INT8U *)&(Sts->HardClippingCnt),					((16*4)+3));

		Sts->LofCnt.SendUnitCnt = 1;
		rlen += GenAidData(Aid_LofCnt,	(INT8U *)&dptr[rlen], (INT8U *)&(Sts->LofCnt),		((2*4)+1));

		Sts->LofCnt_M.SendUnitCnt = 1;
		rlen += GenAidData(Aid_LofCnt_M,	(INT8U *)&dptr[rlen], (INT8U *)&(Sts->LofCnt_M),		((2*4)+1));		


	}
	  //2021-09-24
	/////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////
	//ASM, MSM, CSM AMP OFF Continue Count
	/////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////
	if (PacketInx == STATS_PACKET_INX3)	 //2021-09-24	//2021-03-23
	{
		rlen = 0;
		PacketIndex[0] = STATS_PACKET_INX3;		
		PacketIndex[1] = 3;		

		g_SysSts->Stats_Sts.SendPacketInx = STATS_PACKET_INX3;		//2016-09-02
		
		dptr[rlen++] = (Aid_RepeaterAlarm >> 8) & 0xff;
		dptr[rlen++] = (Aid_RepeaterAlarm >> 0) & 0xff;
		dptr[rlen++] = 2 * (sizeof(ST_IRO_AlmDataStr));
		for(i = 0; i < (sizeof(ST_IRO_AlmDataStr)); i++)	dptr[rlen++] = *((INT8U *)&(g_IRoSts->SuppressionAlm) + i);
		for(i = 0; i < (sizeof(ST_IRO_AlmDataStr)); i++)	dptr[rlen++] = *((INT8U *)&(g_IRoSts->IRoAlm) + i);

	//	rlen += GenAidData(Aid_StatsBasePeriod, 		(INT8U *)&dptr[rlen], (INT8U *)&(Sts->StatsBasePeriod), 			2);		
		rlen += GenAidData(Aid_StatsStartTime, 			(INT8U *)&dptr[rlen], (INT8U *)&(Sts->StatsStartTime), 				6);		
		rlen += GenAidData(Aid_StatsReportPeriod, 		(INT8U *)&dptr[rlen], (INT8U *)&(Sts->StatsReportPeriod), 			1);		
		rlen += GenAidData(Aid_PacketIndex, 			(INT8U *)&dptr[rlen], PacketIndex, 									2);		
	
		//AmpOffContinueCnt_Msm
		Sts->mMsm.SendUnitCnt = 16;	//2021-09-24:11-01	8;
		memset((INT8U *)&Sts->mMsm.UseFlag.Data[0], 0x00, 2);		//Flag Clear
		Sts->mMsm.UseFlag.Use3 = AmpUseFlagReturnFunc(PAU_2G_LTE08_S_INX);
		Sts->mMsm.UseFlag.Use4 = AmpUseFlagReturnFunc(PAU_LTE08_M_INX);
		Sts->mMsm.UseFlag.Use5 = AmpUseFlagReturnFunc(PAU_LTE18_S_INX);
		Sts->mMsm.UseFlag.Use6 = AmpUseFlagReturnFunc(PAU_LTE18_M_INX);

		Sts->mMsm.UseFlag.Use9  = AmpUseFlagReturnFunc(PAU_WLTE21_S_INX);
		Sts->mMsm.UseFlag.Use10 = AmpUseFlagReturnFunc(PAU_WLTE21_M_INX);
		Sts->mMsm.UseFlag.Use11 = AmpUseFlagReturnFunc(PAU_LTE26_S_INX);
		Sts->mMsm.UseFlag.Use12 = AmpUseFlagReturnFunc(PAU_LTE26_M_INX);
		rlen += GenAidData(Aid_AmpOffContinueCnt_Msm,				(INT8U *)&dptr[rlen], (INT8U *)&(Sts->mMsm),				sizeof(ST_StatsAmpOffContinueCnt));

		//AmpOffContinueCnt_Asm
		Sts->mAsm.SendUnitCnt = 16;	//2021-09-24:11-01	8;
		memset((INT8U *)&Sts->mAsm.UseFlag.Data[0], 0x00, 2);		//Flag Clear
		Sts->mAsm.UseFlag.Use3 = AmpUseFlagReturnFunc(PAU_2G_LTE08_S_INX);
		Sts->mAsm.UseFlag.Use4 = AmpUseFlagReturnFunc(PAU_LTE08_M_INX);
		Sts->mAsm.UseFlag.Use5 = AmpUseFlagReturnFunc(PAU_LTE18_S_INX);
		Sts->mAsm.UseFlag.Use6 = AmpUseFlagReturnFunc(PAU_LTE18_M_INX);

		Sts->mAsm.UseFlag.Use9  = AmpUseFlagReturnFunc(PAU_WLTE21_S_INX);
		Sts->mAsm.UseFlag.Use10 = AmpUseFlagReturnFunc(PAU_WLTE21_M_INX);
		Sts->mAsm.UseFlag.Use11 = AmpUseFlagReturnFunc(PAU_LTE26_S_INX);
		Sts->mAsm.UseFlag.Use12 = AmpUseFlagReturnFunc(PAU_LTE26_M_INX);
		rlen += GenAidData(Aid_AmpOffContinueCnt_Asm,				(INT8U *)&dptr[rlen], (INT8U *)&(Sts->mAsm),				sizeof(ST_StatsAmpOffContinueCnt));

		//AmpOffContinueCnt_Csm
		Sts->mCsm.SendUnitCnt = 16;	//2021-09-24:11-01	8;
		memset((INT8U *)&Sts->mCsm.UseFlag.Data[0], 0x00, 2);		//Flag Clear
		Sts->mCsm.UseFlag.Use3 = AmpUseFlagReturnFunc(PAU_2G_LTE08_S_INX);
		Sts->mCsm.UseFlag.Use4 = AmpUseFlagReturnFunc(PAU_LTE08_M_INX);
		Sts->mCsm.UseFlag.Use5 = AmpUseFlagReturnFunc(PAU_LTE18_S_INX);
		Sts->mCsm.UseFlag.Use6 = AmpUseFlagReturnFunc(PAU_LTE18_M_INX);

		Sts->mCsm.UseFlag.Use9  = AmpUseFlagReturnFunc(PAU_WLTE21_S_INX);
		Sts->mCsm.UseFlag.Use10 = AmpUseFlagReturnFunc(PAU_WLTE21_M_INX);
		Sts->mCsm.UseFlag.Use11 = AmpUseFlagReturnFunc(PAU_LTE26_S_INX);
		Sts->mCsm.UseFlag.Use12 = AmpUseFlagReturnFunc(PAU_LTE26_M_INX);
		rlen += GenAidData(Aid_AmpOffContinueCnt_Csm,				(INT8U *)&dptr[rlen], (INT8U *)&(Sts->mCsm),				sizeof(ST_StatsAmpOffContinueCnt));

	}

	
	if (rlen > 0)
	{
		TopNodeRptCheck((INT8U *)&nPtr->ip[0], (INT8U *)&nPtr->SendNodeType);	//2016-01-18

		
		RcodeSetFunc(RCODE_INT_REMS_REPORT, RCODE_PD_REMS, SET, nPtr);		//Server Report
		GenBodyFrame(g_SysSts->SysSubID.Data[0], g_SysSts->SysSubID.Data[1], g_SysSts->SysSubID.Data[2], (INT8U *)dptr, rlen, StaticsQue, nPtr, 0, nPtr->SendNodeType);	//2016-08-30	TypeNodeType);	

		//if (DebugCheckFunc(nPtr->SendNodeType, DEBUG_2ND_TX_ENABLE)) 
		nPtr->WRCSSend.debug_st = ON;
		
		if (nPtr->save_local != TRUE)
			WRCS_ProDataAckTx(nPtr);
		//ptr->WRCSSend.debug_st = OFF;
		
		// fw_dbgf( D_INFO, "NodeType[%d], rlen[%d] Send\n", NodeType,  rlen);
	}

	return rlen;

}
extern void DequeInit(Deque * pdeq);

	 //2017-07-03 Hidden Ctrl
INT8U HiddenCtrlAid(INT16U AID_Command)
{
	INT8U Ret = FALSE;


	switch(AID_Command)
	{
		case Aid_TempCompOnOff:
		case Aid_TempOffset:

		case Aid_DPDOnOff_Lte18_S:			//2017-07-03 Hidden Ctrl
		case Aid_DPDOnOff_Lte18_M:			//2017-07-03 Hidden Ctrl
		
		case Aid_AmpFeedBackPwrOffset:
		case Aid_AmpFeedBackAtt:
		case Aid_AmpFeedBackAttOffset:

		case Aid_DPDOnOff_Lte21_S:			//2017-07-03 Hidden Ctrl
		case Aid_DPDOnOff_Lte21_M:			//2017-07-03 Hidden Ctrl
		case Aid_DPDOnOff_Lte26_S:			//2017-07-03 Hidden Ctrl
		case Aid_DPDOnOff_Lte26_M:			//2017-07-03 Hidden Ctrl

		case Aid_FwdFPGADelaySet_Lte21_S:			//2017-07-03 Hidden Ctrl
		case Aid_FwdFPGADelaySet_Lte21_M:			//2017-07-03 Hidden Ctrl
		case Aid_FwdFPGADelaySet_Lte26_20M_S:		//2017-07-03 Hidden Ctrl
		case Aid_FwdFPGADelaySet_Lte26_20M_M:		//2017-07-03 Hidden Ctrl

		case Aid_Rvs0FPGADelaySet_Lte21_S:			//2017-07-03 Hidden Ctrl
		case Aid_Rvs1FPGADelaySet_Lte21_M:			//2017-07-03 Hidden Ctrl
		case Aid_Rvs0FPGADelaySet_Lte26_20M_S:		//2017-07-03 Hidden Ctrl
		case Aid_Rvs1FPGADelaySet_Lte26_20M_M:		//2017-07-03 Hidden Ctrl

		case Aid_Rvs0InPwrOffset:
		case Aid_Rvs0InALCLvl:
		case Aid_Rvs0InALCOnOff:
		case Aid_Rvs0SDLvl:
		case Aid_Rvs0Attn:
		case Aid_Rvs0OffsetAttn:

		case Aid_Rvs1InPwrOffset:
		case Aid_Rvs1InALCLvl:
		case Aid_Rvs1InALCOnOff:
		case Aid_Rvs1SDLvl:
		case Aid_Rvs1Attn:
		case Aid_Rvs1OffsetAttn:

		case Aid_FwdPwrOffset:
		case Aid_FwdOffsetAttn:

		case Aid_FwdFPGADelaySet_Lte08_S:
		case Aid_FwdFPGADelaySet_Lte08_M:
		case Aid_FwdFPGADelaySet_Lte18_S:
		case Aid_FwdFPGADelaySet_Lte18_M:
		case Aid_RvsFPGADelaySet_Lte08_S:
		case Aid_RvsFPGADelaySet_Lte08_M:
		case Aid_RvsFPGADelaySet_Lte18_S:
		case Aid_RvsFPGADelaySet_Lte18_M:

		case Aid_AmpStsRx0PllFreq:
		case Aid_AmpStsRx1PllFreq:

		case Aid_AmpThresholdOverTempLmt:
		case Aid_AmpThresholdOverTempRecovery:
		case Aid_AmpThresholdOverPwrLmt:
		case Aid_AmpThresholdReturnLossLmt:
		case Aid_AmpThresholdReturnLossRecovery:

		case Aid_AmpFwdDelayOffset:
		case Aid_DigFwdDelayOffset:
		case Aid_AmpRvs0DelayOffset:
		case Aid_AmpRvs1DelayOffset:
		case Aid_DigRvs0DelayOffset:
		case Aid_DigRvs1DelayOffset:

		case Aid_Rvs0OutPwrOffset:
		case Aid_Rvs1OutPwrOffset:

		case Aid_CFROnOff_WLte21_S:
		case Aid_CFROnOff_WLte21_M:
		case Aid_CFROnOff_Lte26_S:
		case Aid_CFROnOff_Lte26_M:
		
		case Aid_CFRThreshold_WLte21_S:
		case Aid_CFRThreshold_WLte21_M:
		case Aid_CFRThreshold_Lte26_S:
		case Aid_CFRThreshold_Lte26_M:
		
		case Aid_AmpFeedBackPllFreq:

		case Aid_AmpFwdOffsetAttn:
		case Aid_AmpAttPairOnOff:

		case Aid_DPDOnOff_Lte08_S:
		case Aid_DPDOnOff_Lte08_M:

		case Aid_CFROnOff_Lte08_S:		//2017-07-03 Hidden Ctrl
		case Aid_CFROnOff_Lte08_M:		//2017-07-03 Hidden Ctrl
	
		case Aid_CFROnOff_Lte18_S:
		case Aid_CFROnOff_Lte18_M:

		case Aid_CFRThreshold_Lte08_S:
		case Aid_CFRThreshold_Lte08_M:
		case Aid_CFRThreshold_Lte18_S:
		case Aid_CFRThreshold_Lte18_M:

		case Aid_SimVswrThreshold:
		case Aid_SimAcThreshold:
		case Aid_SimPwrThreshold_Mimo:
		case Aid_SimPwrThreshold_Siso:

		case Aid_DigRvs0Attn:

		case Aid_FwdFPGADelaySet_Lte26_10M_S:
		case Aid_FwdFPGADelaySet_Lte26_10M_M:
		case Aid_Rvs0FPGADelaySet_Lte26_10M_S:
		case Aid_Rvs1FPGADelaySet_Lte26_10M_M:
		case Aid_HardClippingLvl:	//2018-05-29 2018 PNCR	//2017-11-29
			return TRUE;		
		break;

	}


	return Ret;

}

INT8U IROSetCtrlData(INT8U Comm, INT16U AID_Command, INT8U *AID_Value, INT8U Length, INT8U tptr, ST_ProtocolPtr *nPtr, ST_Node_Packet * node_packet)	//2017-07-03 Hidden Ctrl
{
	INT8U rval = 0;
	INT8U i = 0;
//	INT16U FanRpm = 0;
	char  FanData[10] = {0,};
	char  FanAscData[10] = {0,};
		
	ST_IROStsStr *Sts = g_IRoSts;

	//2017-07-03 Hidden Ctrl
	if ((HIBYTE(AID_Command) >= 0xA0) && (Comm == ControlQue) && (HiddenCtrlAid(AID_Command) == TRUE)) //Hidden A_ID
	{
		return FALSE;		//No Ctrl
	}

	switch(AID_Command)
	{

		case Aid_Manufacture:
			if (AID_Value[0] == Solid)
			{

			}
			else
			{
				AID_Value[0] = Telesys;
			}

			Sts->Manufacture = AID_Value[0];
			WriteEEprom(Bp_Manufacture, AID_Value[0]);
			WriteEEprom(Bp_Manufacture2, AID_Value[0]);
			WriteEEprom(Bp_Manufacture3, AID_Value[0]);

			//g_ModuleInform->Manufacture = Sts->Manufacture;
			
			rval = TRUE;	
		break;	
		case Aid_Supplier:
			if (AID_Value[0] == Solid)
			{

			}
			else
			{
				AID_Value[0] = Telesys;
			}		
			Sts->Supplier = AID_Value[0];
			WriteEEprom(Bp_Supplier, AID_Value[0]);
			WriteEEprom(Bp_Supplier2, AID_Value[0]);
			WriteEEprom(Bp_Supplier3, AID_Value[0]);
			g_ModuleInform->Supplier = Sts->Supplier;
			
			rval = TRUE;	
		break;	
		
		case Aid_TempUpperLmt:
			Sts->TempUpperLmt = AID_Value[0];
			WriteEEprom(Bp_TempUpperLmt, AID_Value[0]);


			//g_SysSts->AmpSts.BattExtRefTplAttn[PAU_WLTE21_M_INX] = Sts->TempUpperLmt;		//Test 지워야 함.ㄴ

			#ifdef CNPR_TEST_USE		//2018-11-05 WaveAmp issue Att	
				for(i = 0; i < PAU_MAX; i++)
				{
					WriteEEprom(InitAmpAttChkBp+i, 0x00);
					WriteEEprom(AmpAttCtrlBp+i, 0xff);
					
				}
			#endif

			//2020-06-05 20pncr test
			//if (AID_Value[0] == 127) Sts->UvAcAlarm = ALARM;
			//else					 Sts->UvAcAlarm = NORMAL;
#if 0 //2021-09-24
			if (AID_Value[0] == 127) {Sts->DtuFanAlm[0] = ALARM;Sts->DtuFanAlm[1] = ALARM;}
			else					 {Sts->DtuFanAlm[0] = NORMAL;Sts->DtuFanAlm[1] = NORMAL;}
			if (AID_Value[0] == 126) {Sts->DtuFanAlm[2] = ALARM;Sts->DtuFanAlm[3] = ALARM;}
			else					 {Sts->DtuFanAlm[2] = NORMAL;Sts->DtuFanAlm[3] = NORMAL;}
			if (AID_Value[0] == 125) {Sts->DtuFanAlm[0] = ALARM;Sts->DtuFanAlm[1] = ALARM;Sts->DtuFanAlm[2] = ALARM;Sts->DtuFanAlm[3] = ALARM;}
			else					 {Sts->DtuFanAlm[0] = NORMAL;Sts->DtuFanAlm[1] = NORMAL;Sts->DtuFanAlm[2] = NORMAL;Sts->DtuFanAlm[3] = NORMAL;}
#endif /* NEVER */
			 
			
			rval = TRUE;	
		break;	

		case Aid_BattInsert:
			if (AID_Value[0] == BATT_REMOVE)
			{
				Sts->BattInsert = BATT_REMOVE;
				Sts->IRoAlm.BatteryFail = NORMAL;
				WriteEEprom(Bp_BattInsert, BATT_REMOVE);
			}
			else
			{
				g_SysSts->AlmSts.BatteryInsertStep = BATT_INS_USER_CTRL;
			}
			rval = TRUE;	
		break;	

	
		case Aid_OpComUse:
			Sts->OpComUse = AID_Value[0];
			WriteEEprom(Bp_OpComUse, AID_Value[0]);
			rval = TRUE;	
		break;	
		
		case Aid_CdmaUse:
			{
				if (g_IRoSts->PauInsert._2G_Lte08_S == INSERT)		//2017-03-03
				{
					Sts->CdmaUse = AID_Value[0];

					if (AID_Value[0] == _UNUSE) g_SysSts->AmpSts.PauUnUseFlag[PAU_2G_PATH_INX] = TRUE;
					else 						g_SysSts->AmpSts.PauUnUseFlag[PAU_2G_PATH_INX] = FALSE;

					//g_PauCtrl[PAU_2G_PATH_INX].Amp_TRxPath.RxPathEn = ENABLE;
					//g_PauCtrl[PAU_2G_PATH_INX].Amp_TRxPath.Flag.RxPathEn = SET;
								
					WriteEEprom(Bp_CdmaUse, AID_Value[0]);
				}
				else	//2017-03-03
				{
					//2017-03-08	if (AID_Value[0] == _UNUSE)
					{
						Sts->CdmaUse = _UNUSE;	//2017-03-08	AID_Value[0];
						g_SysSts->AmpSts.PauUnUseFlag[PAU_2G_PATH_INX] = TRUE;
						WriteEEprom(Bp_CdmaUse, _UNUSE);	//2017-03-08	AID_Value[0]);
					}
				}						

				//if (Sts->WcdmaUse == _USE) g_IRoSts->AddOnRoAlm.FwdAmpOnOff_WLte21_S = DISABLE;
			}
			rval = TRUE;	
		break;			
		case Aid_WcdmaUse:
			{
				if (g_IRoSts->PauInsert.WLte21_S == INSERT)		//2017-03-03
				{
					Sts->WcdmaUse = AID_Value[0];

					if (AID_Value[0] == _UNUSE) g_SysSts->AmpSts.PauUnUseFlag[PAU_3G_S_PATH_INX] = TRUE;
					else 						g_SysSts->AmpSts.PauUnUseFlag[PAU_3G_S_PATH_INX] = FALSE;

					//2025 pncr 26-01-07
					if ((AID_Value[0] == _USE) && (Get_EsgModeSts(PAU_WLTE21_S_INX) != TRUE))	//2025 pncr 26-01-14
					{
						g_PauCtrl[PAU_WLTE21_S_INX].Amp_TRxPath.Rx0PathEn = AmpEepRomRead(Bp_DrvRvsAmpOnOff_WLte21_S);
						g_PauCtrl[PAU_WLTE21_S_INX].Amp_TRxPath.Flag.Rx0PathEn = SET;
					}
								
					WriteEEprom(Bp_WcdmaUse, AID_Value[0]);
				}
				else	//2017-03-03
				{
					//2017-03-08	if (AID_Value[0] == _UNUSE)
					{
						Sts->WcdmaUse = _UNUSE;	//2017-03-08	AID_Value[0];
						g_SysSts->AmpSts.PauUnUseFlag[PAU_3G_S_PATH_INX] = TRUE;
						WriteEEprom(Bp_WcdmaUse, _UNUSE);	//2017-03-08	AID_Value[0]);
					}
				}

				//if (Sts->WcdmaUse == _USE) g_IRoSts->AddOnRoAlm.FwdAmpOnOff_WLte21_S = DISABLE;
			}
			rval = TRUE;	
		break;	
		
		case Aid_OsmInsert:
			Sts->OsmInsert = AID_Value[0];
			WriteEEprom(Bp_OsmInsert, AID_Value[0]);
			rval = TRUE;	
		break;	

		case Aid_LDMod:
			g_OduCtrl[DTU_SISO].LDMod = AID_Value[0];	
			g_OduCtrl[DTU_SISO].Flag.LDMod = SET;
			rval = TRUE;	
		break;	
		case Aid_LDPnaOffset:
			g_OduCtrl[DTU_SISO].LDPnaOffset = AID_Value[0];		
			g_OduCtrl[DTU_SISO].Flag.LDPnaOffset = SET;
			rval = TRUE;	
		break;	
		case Aid_LDPnbOffset:
			g_OduCtrl[DTU_SISO].LDPnbOffset = AID_Value[0];		
			g_OduCtrl[DTU_SISO].Flag.LDPnbOffset = SET;
			rval = TRUE;	
		break;	
		case Aid_LDEcIo:
			g_OduCtrl[DTU_SISO].LDEcIo = AID_Value[0];		
			g_OduCtrl[DTU_SISO].Flag.LDEcIo = SET;
			rval = TRUE;	
		break;	

		case Aid_MainPathOnOff_2G:
			g_OduCtrl[DTU_SISO].MainPathOnOff_2G = AID_Value[0];		
			g_OduCtrl[DTU_SISO].Flag.MainPathOnOff_2G = SET;
			rval = TRUE;	
		break;	

		case Aid_Lte08SisoUse:
			{
				if (g_IRoSts->PauInsert._2G_Lte08_S == INSERT)		//2017-03-03
				{
					Sts->Lte08SisoUse = AID_Value[0];

					if (AID_Value[0] == _UNUSE) g_SysSts->AmpSts.PauUnUseFlag[PAU_LTE08_S_PATH_INX] = TRUE;
					else 						g_SysSts->AmpSts.PauUnUseFlag[PAU_LTE08_S_PATH_INX] = FALSE;

					//2025 pncr 26-01-07
					if ((AID_Value[0] == _USE) && (Get_EsgModeSts(PAU_2G_LTE08_S_INX) != TRUE))	//2025 pncr 26-01-14
					{
						g_PauCtrl[PAU_2G_LTE08_S_INX].Amp_TRxPath.Rx0PathEn = AmpEepRomRead(Bp_DrvRvsAmpOnOff_2G_Lte08_S);
						g_PauCtrl[PAU_2G_LTE08_S_INX].Amp_TRxPath.Flag.Rx0PathEn = SET;
					}

					WriteEEprom(Bp_Lte08SisoUse, AID_Value[0]);
				}
				else	//2017-03-03
				{
					//2017-03-08	if (AID_Value[0] == _UNUSE)
					{
						Sts->Lte08SisoUse = _UNUSE;	//2017-03-08	AID_Value[0];
						g_SysSts->AmpSts.PauUnUseFlag[PAU_LTE08_S_PATH_INX] = TRUE;
						WriteEEprom(Bp_Lte08SisoUse, _UNUSE);	//2017-03-08	AID_Value[0]);
					}
				}				
			}
			rval = TRUE;	
		break;	
		case Aid_Lte08MimoUse:
			{
				if (g_IRoSts->PauInsert.Lte08_M == INSERT)		//2017-03-03
				{
					Sts->Lte08MimoUse = AID_Value[0];

					if (AID_Value[0] == _UNUSE) g_SysSts->AmpSts.PauUnUseFlag[PAU_LTE08_M_PATH_INX] = TRUE;
					else 						g_SysSts->AmpSts.PauUnUseFlag[PAU_LTE08_M_PATH_INX] = FALSE;

					//2025 pncr 26-01-07
					if ((AID_Value[0] == _USE) && (Get_EsgModeSts(PAU_LTE08_M_INX) != TRUE))	//2025 pncr 26-01-14
					{
						g_PauCtrl[PAU_LTE08_M_INX].Amp_TRxPath.Rx0PathEn = AmpEepRomRead(Bp_DrvRvsAmpOnOff_Lte08_M);
						g_PauCtrl[PAU_LTE08_M_INX].Amp_TRxPath.Flag.Rx0PathEn = SET;
					}

					WriteEEprom(Bp_Lte08MimoUse, AID_Value[0]);
				}
				else	//2017-03-03
				{
					//2017-03-08	if (AID_Value[0] == _UNUSE)
					{
						Sts->Lte08MimoUse = _UNUSE;	//2017-03-08	AID_Value[0];
						g_SysSts->AmpSts.PauUnUseFlag[PAU_LTE08_M_PATH_INX] = TRUE;
						WriteEEprom(Bp_Lte08MimoUse, _UNUSE);	//2017-03-08	AID_Value[0]);
					}
				}					
			}
			rval = TRUE;	
		break;	
	
		case Aid_RcuReset:
			g_SysSts->RcuReset = SET;
		break;
	
/*	//2016-10-25
		case Aid_SectorModeUse:
		{
#if 0
			g_OduCtrl->SectorModeUse.Data = AID_Value[0];
			g_OduCtrl->Flag.SectorModeUse = SET;
#endif
#if 1
			ST_SectorModeUse SectorModeUse;
			
			if	(BitRead(AID_Value[0],3) == 1)	//WCDMA Sector Mode
			{
				Agent_Lock();
				g_SysSts->SecSts.SectorMode3GStep = SEC_EXT3G_AMP_USE_CHECK;
				g_SysSts->SecSts.SectorModeUserCtrl_3G = TRUE;
				Agent_Unlock();
				SectorModeUse._3G = _USE;
			}
			else
			{
				Agent_Lock();
				g_SysSts->SecSts.SectorMode_3G = SECTOR_MODE_3G_UNUSE;
				g_SysSts->SecSts.SectorMode3GStep = SEC_EXT3G_UPNODE_END;
				Agent_Unlock();
				SectorModeUse._3G = _UNUSE;
			}

			Sts->SectorModeUse.Data	= SectorModeUse.Data;			//2014-03-21 User ?ㅼ젙媛??쒖떆濡?蹂寃?
			
			WriteEEprom(Bp_SectorModeUse, SectorModeUse.Data);
			
#endif
			//OSTimeDly(500);
			rval = TRUE;	
		}
		break;	
 */

		case Aid_PD0PwrLowerLmt:
			Sts->PD0PwrLowerLmt = AID_Value[0];
			WriteEEprom(Bp_PD0PwrLowerLmt, AID_Value[0]);
			rval = TRUE;	
		break;	
		case Aid_ExtPD0PwrLowerLmt:
			Sts->ExtPD0PwrLowerLmt = AID_Value[0];
			WriteEEprom(Bp_ExtPD0PwrLowerLmt, AID_Value[0]);
			rval = TRUE;	
		break;	


		case Aid_DrvRvsAmpOnOff_2G_Lte08_S:
			//Sts->DrvRvsAmpOnOff_2G_Lte08_S = AID_Value[0];
			if( (Get_LocalAlarm_SD(PAU_2G_LTE08_S_INX) != TRUE) && (Get_EsgModeSts(PAU_2G_LTE08_S_INX) != TRUE) )	//2025 pncr 26-01-07				if(Get_LocalAlarm_SD(PAU_2G_LTE08_S_INX) != TRUE)			//2017-03-08
			{
				WriteEEprom(Bp_DrvRvsAmpOnOff_2G_Lte08_S, AID_Value[0]);
				g_PauCtrl[PAU_2G_LTE08_S_INX].Amp_TRxPath.Rx0PathEn = AID_Value[0];
				g_PauCtrl[PAU_2G_LTE08_S_INX].Amp_TRxPath.Flag.Rx0PathEn = AmpUseFlagReturnFunc(PAU_2G_LTE08_S_INX);
			}
			//LocalAlarm_SD_Clear(PAU_2G_LTE08_S_INX);
			rval = TRUE;	
		break;
		case Aid_DrvRvsAmpOnOff_Lte08_M:
			//Sts->DrvRvsAmpOnOff_Lte08_M = AID_Value[0];
			if (Get_EsgModeSts(PAU_LTE08_M_INX) != TRUE)	//2025 pncr 26-01-07	
			{
				WriteEEprom(Bp_DrvRvsAmpOnOff_Lte08_M, AID_Value[0]);
				g_PauCtrl[PAU_LTE08_M_INX].Amp_TRxPath.Rx0PathEn = AID_Value[0];
				g_PauCtrl[PAU_LTE08_M_INX].Amp_TRxPath.Flag.Rx0PathEn = AmpUseFlagReturnFunc(PAU_LTE08_M_INX);
			}
			rval = TRUE;	
		break;

		case Aid_FwdOutDtuAttn_3G_S:		
			g_OduCtrl[DTU_SISO].FwdOutDtuAttn_3G_S = AID_Value[0];
			g_OduCtrl[DTU_SISO].Flag.FwdOutDtuAttn_3G_S = SET;
			rval = TRUE;
		break;

		case Aid_FwdOutDtuAttn_2G:		
			g_OduCtrl[DTU_SISO].FwdOutDtuAttn_2G = AID_Value[0];
			g_OduCtrl[DTU_SISO].Flag.FwdOutDtuAttn_2G = SET;
			rval = TRUE;
		break;

		case Aid_FwdOutDtuAttn_Lte08_S:		
			g_OduCtrl[DTU_SISO].FwdOutDtuAttn_Lte08_S = AID_Value[0];
			g_OduCtrl[DTU_SISO].Flag.FwdOutDtuAttn_Lte08_S = SET;
			rval = TRUE;
		break;

		case Aid_FwdOutUpperLmt_Lte18_S:
			FwdOutLmtMask((INT8U *)&AID_Value[0]);
			memcpy((INT8U *)&Sts->FwdOutUpperLmt_Lte18_S[0], (INT8U *)AID_Value, 2);
			for(i = 0; i < 2; i++) WriteEEprom(Bp_FwdOutUpperLmt_Lte18_S + i, AID_Value[i]);
			rval = TRUE;	
		break;
		case Aid_FwdOutLowerLmt_Lte18_S:
			FwdOutLmtMask((INT8U *)&AID_Value[0]);
			memcpy((INT8U *)&Sts->FwdOutLowerLmt_Lte18_S[0], (INT8U *)AID_Value, 2);
			for(i = 0; i < 2; i++) WriteEEprom(Bp_FwdOutLowerLmt_Lte18_S + i, AID_Value[i]);
			rval = TRUE;	
		break;

		case Aid_FwdOutAttn_Lte18_S:
			AttnUserCtrlBufferClear(PAU_LTE18_S_INX, AID_Value[0]);	
			AttCtrlBackup(PAU_LTE18_S_INX, AID_Value[0]);		//2018-11-05 WaveAmp issue Att
			rval = TRUE;
		break;

		case Aid_FwdOutUpperLmt_2G_Lte08_S:
			FwdOutLmtMask((INT8U *)&AID_Value[0]);
			memcpy((INT8U *)&Sts->FwdOutUpperLmt_2G_Lte08_S[0], (INT8U *)AID_Value, 2);
			for(i = 0; i < 2; i++) WriteEEprom(Bp_FwdOutUpperLmt_2G_Lte08_S + i, AID_Value[i]);
			rval = TRUE;	
		break;

		case Aid_FwdOutAttn_2G_Lte08_S:
			AttnUserCtrlBufferClear(PAU_2G_LTE08_S_INX, AID_Value[0]);
			AttCtrlBackup(PAU_2G_LTE08_S_INX, AID_Value[0]);		//2018-11-05 WaveAmp issue Att
			rval = TRUE;
		break;

		//2016-07-19 Check
		case Aid_FwdAmpOnOff_Lte18_S:
		{
			if (nPtr == NULL) goto FwdAmpOnOff_Lte18_S;
			if (nPtr->WRCSRecv.BodyFrame[0].Command == PldCtrlQue)		//2015-09-15
			{
				g_PauCtrl[PAU_LTE18_S_INX].Amp_Ctrl.FwdAmpOnOff = AID_Value[0];
				g_PauCtrl[PAU_LTE18_S_INX].Amp_Ctrl.Flag.FwdAmpOnOff = AmpUseFlagReturnFunc(PAU_LTE18_S_INX);
				CellSleepModeBufferClear(PAU_LTE18_S_INX);		//2020-06-05 20pncr
				Sts->FwdAmpOnOff_Lte18_S = AID_Value[0];	
				WriteEEprom(Bp_FwdAmpOnOff_Lte18_S, AID_Value[0]);
				
			}
			else
			{
FwdAmpOnOff_Lte18_S:
				if (Get_EsgModeSts(PAU_LTE18_S_INX) == TRUE)	//2025 pncr 26-01-07		if ((Get_AmpStandbyModeStep() != AMP_STANDBY_MODE_INIT_CHECK) && (Sts->AmpStandbyModePath.PAU_LTE18_S == ENABLE))		//2020-04-16 20pncr		if ((g_SysSts->AmpSts.AmdStandbyModeStep != AMP_STANDBY_MODE_INIT_CHECK) && (Sts->AmpStandbyModePath.PAU_LTE18_S == ENABLE))
				{
					//
				}
				else
				{
					Sts->FwdAmpOnOff_Lte18_S = AID_Value[0];
					g_PauCtrl[PAU_LTE18_S_INX].Amp_Ctrl.FwdAmpOnOff = AID_Value[0];
					g_PauCtrl[PAU_LTE18_S_INX].Amp_Ctrl.Flag.FwdAmpOnOff = AmpUseFlagReturnFunc(PAU_LTE18_S_INX);
					CellSleepModeBufferClear(PAU_LTE18_S_INX);		//2020-06-05 20pncr
					WriteEEprom(Bp_FwdAmpOnOff_Lte18_S, AID_Value[0]);

					AmpOnOffBufferClear(PAU_LTE18_S_INX, AID_Value[0]);
				}
			}	

			rval = TRUE;		
		}
		break;
		//2016-07-19 Check
		case Aid_FwdAmpReset_Lte18_S:
		{
			Sts->FwdAmpOnOff_Lte18_S = ENABLE;
			WriteEEprom(Bp_FwdAmpOnOff_Lte18_S, ENABLE);		//2013-11-18 Reset Last Backup ON
			g_PauCtrl[PAU_LTE18_S_INX].Amp_Ctrl.Flag.AmpReset = AmpUseFlagReturnFunc(PAU_LTE18_S_INX);

			AmpResetBufferClear(PAU_LTE18_S_INX);	//2016-08-29	

			rval = TRUE;			
		}
		break;
		//2016-07-19 Check
		case Aid_FwdAmpOnOff_2G_Lte08_S:
		{
			if (nPtr == NULL) goto FwdAmpOnOff_2G_Lte08_S;
		
			if (nPtr->WRCSRecv.BodyFrame[0].Command == PldCtrlQue)		//2015-09-15
			{
				g_PauCtrl[PAU_2G_LTE08_S_INX].Amp_Ctrl.FwdAmpOnOff = AID_Value[0];
				g_PauCtrl[PAU_2G_LTE08_S_INX].Amp_Ctrl.Flag.FwdAmpOnOff = AmpUseFlagReturnFunc(PAU_2G_LTE08_S_INX);
				CellSleepModeBufferClear(PAU_2G_LTE08_S_INX);		//2020-06-05 20pncr
				Sts->FwdAmpOnOff_2G_Lte08_S = AID_Value[0];
				WriteEEprom(Bp_FwdAmpOnOff_2G_Lte08_S, AID_Value[0]);

				LocalAlarm_SD_Clear(PAU_2G_LTE08_S_INX);	//2017-01-24 tnl
				DeviceFailAlarm_SD_Clear(PAU_2G_LTE08_S_INX);	//2017-03-08
			}
			else
			{
FwdAmpOnOff_2G_Lte08_S:
				if (Get_EsgModeSts(PAU_2G_LTE08_S_INX) == TRUE)	//2025 pncr 26-01-07		if ((Get_AmpStandbyModeStep() != AMP_STANDBY_MODE_INIT_CHECK) && (Sts->AmpStandbyModePath.PAU_2G_LTE08_S == ENABLE))		//2020-04-16 20pncr		if ((g_SysSts->AmpSts.AmdStandbyModeStep != AMP_STANDBY_MODE_INIT_CHECK) && (Sts->AmpStandbyModePath.PAU_2G_LTE08_S == ENABLE))
				{
					//
				}
				else
				{
					if(Get_LocalAlarm_SD(PAU_2G_LTE08_S_INX) != TRUE)	//2017-03-08
					{
						Sts->FwdAmpOnOff_2G_Lte08_S = AID_Value[0];
						g_PauCtrl[PAU_2G_LTE08_S_INX].Amp_Ctrl.FwdAmpOnOff = AID_Value[0];
						g_PauCtrl[PAU_2G_LTE08_S_INX].Amp_Ctrl.Flag.FwdAmpOnOff = AmpUseFlagReturnFunc(PAU_2G_LTE08_S_INX);
						CellSleepModeBufferClear(PAU_2G_LTE08_S_INX);		//2020-06-05 20pncr
						WriteEEprom(Bp_FwdAmpOnOff_2G_Lte08_S, AID_Value[0]);

						AmpOnOffBufferClear(PAU_2G_LTE08_S_INX, AID_Value[0]);
						LocalAlarm_SD_Clear(PAU_2G_LTE08_S_INX);	//2017-01-24 tnl
						DeviceFailAlarm_SD_Clear(PAU_2G_LTE08_S_INX);	//2017-03-08
					}
				}
			}	

			rval = TRUE;		
		}
		break;
		//2016-07-19 Check
		case Aid_FwdAmpReset_2G_Lte08_S:
		{
			Sts->FwdAmpOnOff_2G_Lte08_S = ENABLE;
			WriteEEprom(Bp_FwdAmpOnOff_2G_Lte08_S, ENABLE);		//2013-11-18 Reset Last Backup ON
			g_PauCtrl[PAU_2G_LTE08_S_INX].Amp_Ctrl.Flag.AmpReset = AmpUseFlagReturnFunc(PAU_2G_LTE08_S_INX);

			AmpResetBufferClear(PAU_2G_LTE08_S_INX);	//2016-08-29	
			LocalAlarm_SD_Clear(PAU_2G_LTE08_S_INX);	//2017-01-24 tnl
			DeviceFailAlarm_SD_Clear(PAU_2G_LTE08_S_INX);	//2017-03-08
			rval = TRUE;			
		}
		break;
		case Aid_AutoSDOnOff:
			Sts->AutoSDOnOff = AID_Value[0];

			for( i = 0; i < PAU_TOTAL_INX_MAX; i++)
			{
				g_PauCtrl[i].Amp_TRxPath.AutoSDOnOff = AID_Value[0]; 	
			}
			for( i = 0; i < PAU_TOTAL_INX_MAX; i++)
			{
				g_PauCtrl[i].Amp_TRxPath.Flag.AutoSDOnOff = AmpUseFlagReturnFunc(i);
			}			
			WriteEEprom(Bp_AutoSDOnOff, AID_Value[0]);
			rval = TRUE;
		break;

		case Aid_GreenModeUse:
			Sts->GreenModeUse = AID_Value[0];
			WriteEEprom(Bp_GreenModeUse, AID_Value[0]);
			rval = TRUE;	
		break;	

#ifdef NEVER	//2016-08-08 test
		case Aid_GreenModeOnOff:		//Mea, Test
			if (AID_Value[0] == ENABLE) g_PsuCtrl->GreedMode = ASC_ENABLE;
			else						g_PsuCtrl->GreedMode = ASC_DISABLE;
			Sts->GreenModeOnOff = AID_Value[0];
			g_PsuCtrl->Flag.GreedMode = SET;
			rval = TRUE;	
		break;	
#endif /* NEVER */
		
		case Aid_GreenModeStartTime:
			memcpy((INT8U *)&Sts->GreenModeStartTime, (INT8U *)AID_Value, 2);
			for ( i = 0; i < 2; i++) WriteEEprom(Bp_GreenModeStartTime+i, AID_Value[i]);
			rval = TRUE;	
		break;	
		case Aid_GreenModeStopTime:
			memcpy((INT8U *)&Sts->GreenModeStopTime, (INT8U *)AID_Value, 2);
			for ( i = 0; i < 2; i++) WriteEEprom(Bp_GreenModeStopTime+i, AID_Value[i]);
			rval = TRUE;	
		break;	

		case Aid_DigitalSleepModeOnOff:
#ifdef NEVER
			g_OduCtrl[DTU_SISO].DigitalSleepModeOnOff = AID_Value[0];
			g_OduCtrl[DTU_SISO].Flag.DigitalSleepModeOnOff = SET;
			g_OduCtrl[DTU_MIMO].DigitalSleepModeOnOff = AID_Value[0];
			g_OduCtrl[DTU_MIMO].Flag.DigitalSleepModeOnOff = SET;
#endif /* NEVER */
			
			Sts->DigitalSleepModeOnOff = AID_Value[0];
			WriteEEprom(Bp_DigitalSleepModeOnOff, AID_Value[0]);
			rval = TRUE;	
		break;	

		case Aid_MimoStandbyModeOnOff:
			Sts->MimoStandbyModeOnOff = AID_Value[0];
			WriteEEprom(Bp_MimoStandbyModeOnOff, AID_Value[0]);

/*	//2020-06-05 20pncr
			if (Sts->AmpStandbyModeOnOff == ENABLE)
			{
				g_SysSts->AmpSts.AmpStandbyModeEmergencyClearAvgPwr[PAU_WLTE21_S_INX] = 0;		//Clear
				g_SysSts->AmpSts.AmpStandbyModeEmergencyClearAvgPwr[PAU_LTE26_S_INX] = 0;		//Clear
				g_SysSts->AmpSts.AmpStandbyModeEmergencyClearAvgPwr[PAU_2G_LTE08_S_INX] = 0;	//Clear
				g_SysSts->AmpSts.AmpStandbyModeEmergencyClearAvgPwr[PAU_LTE18_S_INX] = 0;		//Clear
				g_SysSts->AmpSts.AmpStandbyModeEmergencyClearAvgPwr[PAU_WLTE21_M_INX] = 0;		//Clear
				g_SysSts->AmpSts.AmpStandbyModeEmergencyClearAvgPwr[PAU_LTE26_M_INX] = 0;		//Clear
				g_SysSts->AmpSts.AmpStandbyModeEmergencyClearAvgPwr[PAU_LTE08_M_INX] = 0;		//Clear
				g_SysSts->AmpSts.AmpStandbyModeEmergencyClearAvgPwr[PAU_LTE18_M_INX] = 0;		//Clear
				
				g_SysSts->AmpSts.AmdStandbyModeFirstCnt = 0;

				Sts->AmpStandbyModeOnOff = DISABLE;
				WriteEEprom(Bp_AmpStandbyModeOnOff, DISABLE); 
			}			

			if (Sts->AsmMultiSch.ModeOnOff == ENABLE)
			{
#if 1	//2020-04-16 20pncr
				g_SysSts->AmpSts.AsmSchModeAvgCnt[PAU_WLTE21_S_INX] = 1;		//Init					
				g_SysSts->AmpSts.AsmSchModeAvgCnt[PAU_LTE26_S_INX] = 1;			//Init					
				g_SysSts->AmpSts.AsmSchModeAvgCnt[PAU_2G_LTE08_S_INX] = 1;		//Init					
				g_SysSts->AmpSts.AsmSchModeAvgCnt[PAU_LTE18_S_INX] 	= 1;		//Init					
				g_SysSts->AmpSts.AsmSchModeAvgCnt[PAU_WLTE21_M_INX] = 1;		//Init					
				g_SysSts->AmpSts.AsmSchModeAvgCnt[PAU_LTE26_M_INX] 	= 1;		//Init					
				g_SysSts->AmpSts.AsmSchModeAvgCnt[PAU_LTE08_M_INX] 	= 1;		//Init					
				g_SysSts->AmpSts.AsmSchModeAvgCnt[PAU_LTE18_M_INX] 	= 1;		//Init					

				g_SysSts->AmpSts.AsmSchModeAvgPwr[PAU_WLTE21_S_INX] = 0;		//Clear
				g_SysSts->AmpSts.AsmSchModeAvgPwr[PAU_LTE26_S_INX] = 0;			//Clear
				g_SysSts->AmpSts.AsmSchModeAvgPwr[PAU_2G_LTE08_S_INX] = 0;		//Clear
				g_SysSts->AmpSts.AsmSchModeAvgPwr[PAU_LTE18_S_INX] = 0;			//Clear
				g_SysSts->AmpSts.AsmSchModeAvgPwr[PAU_WLTE21_M_INX] = 0;		//Clear
				g_SysSts->AmpSts.AsmSchModeAvgPwr[PAU_LTE26_M_INX] = 0;			//Clear
				g_SysSts->AmpSts.AsmSchModeAvgPwr[PAU_LTE08_M_INX] = 0;			//Clear
				g_SysSts->AmpSts.AsmSchModeAvgPwr[PAU_LTE18_M_INX] = 0;			//Clear
				
				g_SysSts->AmpSts.AmdStandbyModeFirstCnt = 0;

				Sts->AsmMultiSch.ModeOnOff = DISABLE;				
				WriteEEprom(Bp_AsmMultiSch, DISABLE); 				
#endif 
			}
 */
			rval = TRUE;	
		break;			

		case Aid_Lte08FwdPathSel:
		{
			g_SysSts->AmpSts.DL_SW_Step_Lte08 = DL_SW_DEVICE_FAIL_CHECK;		
			g_SysSts->AmpSts.CurrDeviceAlarm_Lte08= 0xFF;
			g_SysSts->AmpSts.DL_SW_Cnt_Lte08 = 0;
			sys_sleep(200);			

			g_SysSts->AmpSts.DL_SW_UserCtrlVal_Lte08 = AID_Value[0];
			Sts->Lte08FwdPathSel = AID_Value[0];
			WriteEEprom(Bp_Lte08FwdPathSel, AID_Value[0]); 
			rval = TRUE;
		}
		break;
		case Aid_Lte18FwdPathSel:
		{
			g_SysSts->AmpSts.DL_SW_Step_Lte18 = DL_SW_DEVICE_FAIL_CHECK;		
			g_SysSts->AmpSts.CurrDeviceAlarm_Lte18= 0xFF;
			g_SysSts->AmpSts.DL_SW_Cnt_Lte18 = 0;
			sys_sleep(200);

			g_SysSts->AmpSts.DL_SW_UserCtrlVal_Lte18 = AID_Value[0];
			Sts->Lte18FwdPathSel = AID_Value[0];
			WriteEEprom(Bp_Lte18FwdPathSel, AID_Value[0]); 
			rval = TRUE;
		}
		break;		

		case Aid_AmpStandbyModeOnOff:
		{
			Sts->AmpStandbyModeOnOff = AID_Value[0];
			WriteEEprom(Bp_AmpStandbyModeOnOff, AID_Value[0]);

			if ((AID_Value[0] == ENABLE) && (Sts->AsmMultiSch.ModeOnOff == ENABLE))	//2020-06-05 20pncr
			{
				g_SysSts->AmpSts.AmpStandbyModeEmergencyClearAvgPwr[PAU_WLTE21_S_INX] = 0;		//Clear
				g_SysSts->AmpSts.AmpStandbyModeEmergencyClearAvgPwr[PAU_LTE26_S_INX] = 0;		//Clear
				g_SysSts->AmpSts.AmpStandbyModeEmergencyClearAvgPwr[PAU_2G_LTE08_S_INX] = 0;	//Clear
				g_SysSts->AmpSts.AmpStandbyModeEmergencyClearAvgPwr[PAU_LTE18_S_INX] = 0;		//Clear
				g_SysSts->AmpSts.AmpStandbyModeEmergencyClearAvgPwr[PAU_WLTE21_M_INX] = 0;		//Clear
				g_SysSts->AmpSts.AmpStandbyModeEmergencyClearAvgPwr[PAU_LTE26_M_INX] = 0;		//Clear
				g_SysSts->AmpSts.AmpStandbyModeEmergencyClearAvgPwr[PAU_LTE08_M_INX] = 0;		//Clear
				g_SysSts->AmpSts.AmpStandbyModeEmergencyClearAvgPwr[PAU_LTE18_M_INX] = 0;		//Clear
				
				g_SysSts->AmpSts.AmdStandbyModeFirstCnt = 0;			
				Sts->AsmMultiSch.ModeOnOff = DISABLE;				
				WriteEEprom(Bp_AsmMultiSch, DISABLE); 	
			}
			


/*	//2020-06-05 20pncr
			if (Sts->MimoStandbyModeOnOff == ENABLE)
			{
				Sts->MimoStandbyModeOnOff = DISABLE;
				WriteEEprom(Bp_MimoStandbyModeOnOff, DISABLE); 
#if 1	//2020-04-16 20pncr
				g_SysSts->AmpSts.AsmSchModeAvgCnt[PAU_WLTE21_S_INX] = 1;		//Init					
				g_SysSts->AmpSts.AsmSchModeAvgCnt[PAU_LTE26_S_INX] = 1;			//Init					
				g_SysSts->AmpSts.AsmSchModeAvgCnt[PAU_2G_LTE08_S_INX] = 1;		//Init					
				g_SysSts->AmpSts.AsmSchModeAvgCnt[PAU_LTE18_S_INX] 	= 1;		//Init					
				g_SysSts->AmpSts.AsmSchModeAvgCnt[PAU_WLTE21_M_INX] = 1;		//Init					
				g_SysSts->AmpSts.AsmSchModeAvgCnt[PAU_LTE26_M_INX] 	= 1;		//Init					
				g_SysSts->AmpSts.AsmSchModeAvgCnt[PAU_LTE08_M_INX] 	= 1;		//Init					
				g_SysSts->AmpSts.AsmSchModeAvgCnt[PAU_LTE18_M_INX] 	= 1;		//Init					

				g_SysSts->AmpSts.AsmSchModeAvgPwr[PAU_WLTE21_S_INX] = 0;		//Clear
				g_SysSts->AmpSts.AsmSchModeAvgPwr[PAU_LTE26_S_INX] = 0;			//Clear
				g_SysSts->AmpSts.AsmSchModeAvgPwr[PAU_2G_LTE08_S_INX] = 0;		//Clear
				g_SysSts->AmpSts.AsmSchModeAvgPwr[PAU_LTE18_S_INX] = 0;			//Clear
				g_SysSts->AmpSts.AsmSchModeAvgPwr[PAU_WLTE21_M_INX] = 0;		//Clear
				g_SysSts->AmpSts.AsmSchModeAvgPwr[PAU_LTE26_M_INX] = 0;			//Clear
				g_SysSts->AmpSts.AsmSchModeAvgPwr[PAU_LTE08_M_INX] = 0;			//Clear
				g_SysSts->AmpSts.AsmSchModeAvgPwr[PAU_LTE18_M_INX] = 0;			//Clear
				
				g_SysSts->AmpSts.AmdStandbyModeFirstCnt = 0;
#endif 
				
			}
*/

/* 	//2020-06-05 20pncr	
			if (Sts->AsmMultiSch.ModeOnOff == ENABLE)
			{
#if 1	//2020-04-16 20pncr
				g_SysSts->AmpSts.AsmSchModeAvgCnt[PAU_WLTE21_S_INX] = 1;		//Init					
				g_SysSts->AmpSts.AsmSchModeAvgCnt[PAU_LTE26_S_INX] = 1;			//Init					
				g_SysSts->AmpSts.AsmSchModeAvgCnt[PAU_2G_LTE08_S_INX] = 1;		//Init					
				g_SysSts->AmpSts.AsmSchModeAvgCnt[PAU_LTE18_S_INX] 	= 1;		//Init					
				g_SysSts->AmpSts.AsmSchModeAvgCnt[PAU_WLTE21_M_INX] = 1;		//Init					
				g_SysSts->AmpSts.AsmSchModeAvgCnt[PAU_LTE26_M_INX] 	= 1;		//Init					
				g_SysSts->AmpSts.AsmSchModeAvgCnt[PAU_LTE08_M_INX] 	= 1;		//Init					
				g_SysSts->AmpSts.AsmSchModeAvgCnt[PAU_LTE18_M_INX] 	= 1;		//Init					

				g_SysSts->AmpSts.AsmSchModeAvgPwr[PAU_WLTE21_S_INX] = 0;		//Clear
				g_SysSts->AmpSts.AsmSchModeAvgPwr[PAU_LTE26_S_INX] = 0;			//Clear
				g_SysSts->AmpSts.AsmSchModeAvgPwr[PAU_2G_LTE08_S_INX] = 0;		//Clear
				g_SysSts->AmpSts.AsmSchModeAvgPwr[PAU_LTE18_S_INX] = 0;			//Clear
				g_SysSts->AmpSts.AsmSchModeAvgPwr[PAU_WLTE21_M_INX] = 0;		//Clear
				g_SysSts->AmpSts.AsmSchModeAvgPwr[PAU_LTE26_M_INX] = 0;			//Clear
				g_SysSts->AmpSts.AsmSchModeAvgPwr[PAU_LTE08_M_INX] = 0;			//Clear
				g_SysSts->AmpSts.AsmSchModeAvgPwr[PAU_LTE18_M_INX] = 0;			//Clear
				
				g_SysSts->AmpSts.AmdStandbyModeFirstCnt = 0;

				Sts->AsmMultiSch.ModeOnOff = DISABLE;				
				WriteEEprom(Bp_AsmMultiSch, DISABLE); 				
#endif
			}
 */



			g_SysSts->AmpSts.CurAmpStandbyModeTime = 0xff;			//2016-07-03	clear
			g_SysSts->AmpSts.AmpStandbyModeOneTimeEnterFlag = TRUE;	//2016-07-03	clear

			g_SysSts->AmpSts.AmpStandbyModeEmergencyAlmChkFlag = FALSE;			//2019-05-26 AMP,Mimo Standby mode


//2020-06-05 20pncr				g_SysSts->AmpSts.AsmSchModeOneTimeEnterFlag = TRUE;		//2020-04-16 20pncr	//2016-07-03	clear
//2020-06-05 20pncr				g_SysSts->AmpSts.AsmScModeEmergencyAlmChkFlag = FALSE;	//2020-04-16 20pncr	//2019-05-26 AMP,Mimo Standby mode
			
			
			rval = TRUE;
		}
		break;
		
		case Aid_AmpStandbyModeStartTime:
		{
			memcpy((INT8U *)&Sts->AmpStandbyModeStartTime, (INT8U *)AID_Value, 2);
			for(i = 0; i < 2; i++) WriteEEprom(Bp_AmpStandbyModeStartTime + i, AID_Value[i]);
			rval = TRUE;
		}
		break;
		
		case Aid_AmpStandbyModeEndTime:
		{
			memcpy((INT8U *)&Sts->AmpStandbyModeEndTime, (INT8U *)AID_Value, 2);
			for(i = 0; i < 2; i++) WriteEEprom(Bp_AmpStandbyModeEndTime + i, AID_Value[i]);
			rval = TRUE;
		}
		break;
		
		case Aid_AmpStandbyModePath:
		{
			memcpy((INT8U *)&Sts->AmpStandbyModePath.Data[0], (INT8U *)AID_Value, 2);
			for(i = 0; i < 2; i++) WriteEEprom(Bp_AmpStandbyModePath + i, AID_Value[i]);
			rval = TRUE;
		}
		break;		
	
		case Aid_Lte21FwdPathSel:
		{
/*
			g_SysSts->AmpSts.DL_SW_Step_WLte21 = DL_SW_DEVICE_FAIL_CHECK;		
			g_SysSts->AmpSts.CurrDeviceAlarm_WLte21= 0xFF;
			g_SysSts->AmpSts.DL_SW_Cnt_WLte21 = 0;

			sys_sleep(200);

			
#if 0
			if (AID_Value[0] == DL_SWITCHING)
			{
				g_OduCtrl->FAAlocation_3G = FA3G_LOC_4FA_SISO;
			}
			else
			{
				g_OduCtrl->FAAlocation_3G = ReadEEprom(Bp_FAAlocation_3G);
			}
			g_OduCtrl->Lte21FwdPathSel = AID_Value[0];
			
			g_OduCtrl->Flag.Lte21FwdPathSel = SET;
			g_OduCtrl->Flag.FAAlocation_3G = SET;
#endif


#if 1
			if ((g_IRoSts->BandSelect_Lte21 == LTE21_BANDSEL_10M_L) || (g_IRoSts->BandSelect_Lte21 == LTE21_BANDSEL_10M_R))
			{
				if (AID_Value[0] == DL_SWITCHING)
				{
					g_OduCtrl->FAAlocation_3G = FA3G_LOC_4FA_SISO;
				}
				else
				{
					g_OduCtrl->FAAlocation_3G = ReadEEprom(Bp_FAAlocation_3G);
				}
				g_OduCtrl->Lte21FwdPathSel = AID_Value[0];
				
				g_OduCtrl->Flag.Lte21FwdPathSel = SET;
				g_OduCtrl->Flag.FAAlocation_3G = SET;
			}
			else	// 10M, 20M	
			{
				//if ((AID_Value[0] == FA3G_LOC_4FA_SISO) || (AID_Value[0] == FA3G_LOC_4FA_MIMO))
				{
					//if (AID_Value[0] == DL_SWITCHING)
					if (AID_Value[0] == DL_SWITCHING)
					{
						g_OduCtrl->FAAlocation_3G = FA3G_LOC_4FA_SISO;
					}
					else
					{
						g_OduCtrl->FAAlocation_3G = ReadEEprom(Bp_FAAlocation_3G);
						if ((g_OduCtrl->FAAlocation_3G == FA3G_LOC_4FA_SISO) || (g_OduCtrl->FAAlocation_3G == FA3G_LOC_4FA_MIMO))
						{
							// x
						}
						else g_OduCtrl->FAAlocation_3G = FA3G_LOC_4FA_SISO;
					}
					
					g_OduCtrl->Lte21FwdPathSel = AID_Value[0];
					
					g_OduCtrl->Flag.Lte21FwdPathSel = SET;
					g_OduCtrl->Flag.FAAlocation_3G = SET;
				}

			}
#endif

			//2015-11-13
			g_SysSts->AmpSts.DL_SW_UserCtrlVal_WLte21 = AID_Value[0];
*/
			//g_OduCtrl[DTU_MIMO].Lte21FwdPathSel = AID_Value[0];
			//g_OduCtrl[DTU_MIMO].Flag.Lte21FwdPathSel = SET;

			g_SysSts->AmpSts.DL_SW_Step_WLte21 = DL_SW_DEVICE_FAIL_CHECK;		
			g_SysSts->AmpSts.CurrDeviceAlarm_WLte21= 0xFF;
			g_SysSts->AmpSts.DL_SW_Cnt_WLte21 = 0;
			sys_sleep(200);
			
			g_SysSts->AmpSts.DL_SW_UserCtrlVal_WLte21 = AID_Value[0];
			Sts->Lte21FwdPathSel = AID_Value[0];
			
			WriteEEprom(Bp_Lte21FwdPathSel, AID_Value[0]); 

			rval = TRUE;
		}
		break;
		
		case Aid_Lte26FwdPathSel:
		{
			g_SysSts->AmpSts.DL_SW_Step_Lte26 = DL_SW_DEVICE_FAIL_CHECK;		
			g_SysSts->AmpSts.CurrDeviceAlarm_Lte26= 0xFF;
			g_SysSts->AmpSts.DL_SW_Cnt_Lte26 = 0;
			sys_sleep(200);
			
			g_SysSts->AmpSts.DL_SW_UserCtrlVal_Lte26 = AID_Value[0];
			Sts->Lte26FwdPathSel = AID_Value[0];
			WriteEEprom(Bp_Lte26FwdPathSel, AID_Value[0]); 
			rval = TRUE;
		}
		break;

	//2019-05-26 AMP,Mimo Standby mode
		case Aid_AmpStandbyModeEmergencyClearOnOff:
		{
			Sts->AmpStandbyModeEmergencyClearOnOff = AID_Value[0];
			if (AID_Value[0] != ENABLE)
			{
				Sts->IRoAlm.AmpStandbyModeEmergencyClearOnOff = NORMAL;
			}
			WriteEEprom(Bp_AmpStandbyModeEmergencyClearOnOff, AID_Value[0]); 
			rval = TRUE;
		}
		break;
		case Aid_AmpStandbyModeEmergencyClearLvl:
		{
			memcpy((INT8U *)&Sts->AmpStandbyModeEmergencyClearLvl, (INT8U *)AID_Value, sizeof(ST_AmpStandbyModeEmergencyClearLvl));
			for ( i = 0; i < sizeof(ST_AmpStandbyModeEmergencyClearLvl); i++) WriteEEprom(Bp_AmpStandbyModeEmergencyClearLvl+i, AID_Value[i]);
			rval = TRUE;
		}
		break;		

		case Aid_MimoStandbyModeEnterLvl:
		{
			memcpy((INT8U *)&Sts->MimoStandbyModeEnterLvl, (INT8U *)AID_Value, sizeof(ST_AmpStandbyModeEmergencyClearLvl));
			for ( i = 0; i < sizeof(ST_AmpStandbyModeEmergencyClearLvl); i++) WriteEEprom(Bp_MimoStandbyModeEnterLvl+i, AID_Value[i]);
			rval = TRUE;
		}
		break;			
		case Aid_MimoStandbyModeClearLvl:
		{
			memcpy((INT8U *)&Sts->MimoStandbyModeClearLvl, (INT8U *)AID_Value, sizeof(ST_AmpStandbyModeEmergencyClearLvl));
			for ( i = 0; i < sizeof(ST_AmpStandbyModeEmergencyClearLvl); i++) WriteEEprom(Bp_MimoStandbyModeClearLvl+i, AID_Value[i]);
			rval = TRUE;
		}
		break;			
		case Aid_MimoStandbyModeStartTime:
		{
			memcpy((INT8U *)&Sts->MimoStandbyModeStartTime, (INT8U *)AID_Value, 2);
			for ( i = 0; i < 2; i++) WriteEEprom(Bp_MimoStandbyModeStartTime+i, AID_Value[i]);
			rval = TRUE;
		}
		break;			
		case Aid_MimoStandbyModeEndTime:
		{
			memcpy((INT8U *)&Sts->MimoStandbyModeEndTime, (INT8U *)AID_Value, 2);
			for ( i = 0; i < 2; i++) WriteEEprom(Bp_MimoStandbyModeEndTime+i, AID_Value[i]);
			rval = TRUE;
		}
		break;		

		//2020-04-16 20pncr
		case Aid_AsmMultiSch:
		{
			memcpy((INT8U *)&Sts->AsmMultiSch, (INT8U *)AID_Value, sizeof(ST_AsmMultiSch));
			for ( i = 0; i < sizeof(ST_AsmMultiSch); i++) WriteEEprom(Bp_AsmMultiSch+i, AID_Value[i]);

	 	//2020-04-16 20pncr
#ifdef NEVER	//2020-06-05 20pncr
			if (Sts->MimoStandbyModeOnOff == ENABLE)
			{
				Sts->MimoStandbyModeOnOff = DISABLE;
				WriteEEprom(Bp_MimoStandbyModeOnOff, DISABLE); 
				g_SysSts->AmpSts.AsmSchModeAvgCnt[PAU_WLTE21_S_INX] = 1;		//Init					
				g_SysSts->AmpSts.AsmSchModeAvgCnt[PAU_LTE26_S_INX] = 1;			//Init					
				g_SysSts->AmpSts.AsmSchModeAvgCnt[PAU_2G_LTE08_S_INX] = 1;		//Init					
				g_SysSts->AmpSts.AsmSchModeAvgCnt[PAU_LTE18_S_INX] 	= 1;		//Init					
				g_SysSts->AmpSts.AsmSchModeAvgCnt[PAU_WLTE21_M_INX] = 1;		//Init					
				g_SysSts->AmpSts.AsmSchModeAvgCnt[PAU_LTE26_M_INX] 	= 1;		//Init					
				g_SysSts->AmpSts.AsmSchModeAvgCnt[PAU_LTE08_M_INX] 	= 1;		//Init					
				g_SysSts->AmpSts.AsmSchModeAvgCnt[PAU_LTE18_M_INX] 	= 1;		//Init					

				g_SysSts->AmpSts.AsmSchModeAvgPwr[PAU_WLTE21_S_INX] = 0;		//Clear
				g_SysSts->AmpSts.AsmSchModeAvgPwr[PAU_LTE26_S_INX] = 0;			//Clear
				g_SysSts->AmpSts.AsmSchModeAvgPwr[PAU_2G_LTE08_S_INX] = 0;		//Clear
				g_SysSts->AmpSts.AsmSchModeAvgPwr[PAU_LTE18_S_INX] = 0;			//Clear
				g_SysSts->AmpSts.AsmSchModeAvgPwr[PAU_WLTE21_M_INX] = 0;		//Clear
				g_SysSts->AmpSts.AsmSchModeAvgPwr[PAU_LTE26_M_INX] = 0;			//Clear
				g_SysSts->AmpSts.AsmSchModeAvgPwr[PAU_LTE08_M_INX] = 0;			//Clear
				g_SysSts->AmpSts.AsmSchModeAvgPwr[PAU_LTE18_M_INX] = 0;			//Clear
				
				g_SysSts->AmpSts.AmdStandbyModeFirstCnt = 0;
				
			}
#endif /* NEVER */

			if ((Sts->AmpStandbyModeOnOff == ENABLE) && (AID_Value[0] == ENABLE))	//2020-06-05 20pncr
			{
				g_SysSts->AmpSts.AmpStandbyModeEmergencyClearAvgPwr[PAU_WLTE21_S_INX] = 0;		//Clear
				g_SysSts->AmpSts.AmpStandbyModeEmergencyClearAvgPwr[PAU_LTE26_S_INX] = 0;		//Clear
				g_SysSts->AmpSts.AmpStandbyModeEmergencyClearAvgPwr[PAU_2G_LTE08_S_INX] = 0;	//Clear
				g_SysSts->AmpSts.AmpStandbyModeEmergencyClearAvgPwr[PAU_LTE18_S_INX] = 0;		//Clear
				g_SysSts->AmpSts.AmpStandbyModeEmergencyClearAvgPwr[PAU_WLTE21_M_INX] = 0;		//Clear
				g_SysSts->AmpSts.AmpStandbyModeEmergencyClearAvgPwr[PAU_LTE26_M_INX] = 0;		//Clear
				g_SysSts->AmpSts.AmpStandbyModeEmergencyClearAvgPwr[PAU_LTE08_M_INX] = 0;		//Clear
				g_SysSts->AmpSts.AmpStandbyModeEmergencyClearAvgPwr[PAU_LTE18_M_INX] = 0;		//Clear
				
				g_SysSts->AmpSts.AmdStandbyModeFirstCnt = 0;

				Sts->AmpStandbyModeOnOff = DISABLE;
				WriteEEprom(Bp_AmpStandbyModeOnOff, DISABLE); 
				
			}			

		//2020-06-19 20pncr	
			g_SysSts->AmpSts.CurAmpStandbyModeTime = 0xff;			//2016-07-03	clear
			g_SysSts->AmpSts.AmpStandbyModeOneTimeEnterFlag = TRUE;	//2016-07-03	clear

			g_SysSts->AmpSts.AmpStandbyModeEmergencyAlmChkFlag = FALSE;			//2019-05-26 AMP,Mimo Standby mode
			
			rval = TRUE;
		}
		break;
		case Aid_MimoStandbyEnterContinueTime:
		{
			memcpy((INT8U *)&Sts->MimoStandbyEnterContinueTime, (INT8U *)AID_Value, 2);
			for ( i = 0; i < 2; i++) WriteEEprom(Bp_MimoStandbyEnterContinueTime+i, AID_Value[i]);
			rval = TRUE;
		}
		break;
		case Aid_MimoStandbyExitContinueTime:
		{
			memcpy((INT8U *)&Sts->MimoStandbyExitContinueTime, (INT8U *)AID_Value, 2);
			for ( i = 0; i < 2; i++) WriteEEprom(Bp_MimoStandbyExitContinueTime+i, AID_Value[i]);
			rval = TRUE;
		}
		break;
		case Aid_CellSleepModeOnOff:
			Sts->CellSleepModeOnOff = AID_Value[0];
			WriteEEprom(Bp_CellSleepModeOnOff, AID_Value[0]);
			rval = TRUE;	
		break;			

		
		
#ifdef NEVER	//2016-08-03 삭제 	
		case Aid_WcdmaRvsPathSel:
		{
			//if (AID_Value[0] == DL_SWITCHING) 	g_SysSts->AmpSts.UL_SW_Step_WLte21 = UL_SW_SWITCH;	
			//else 								g_SysSts->AmpSts.UL_SW_Step_WLte21 = UL_SW_DEVICE_FAIL_CHECK;	
			
			g_SysSts->AmpSts.UL_SW_Step_WLte21 = UL_SW_DEVICE_FAIL_CHECK;		
			g_SysSts->AmpSts.CurrRvsAmp_WLte21= 0xFF;
			g_SysSts->AmpSts.UL_SW_Cnt_WLte21 = 0;

			sys_sleep(200);
			g_OduCtrl->WcdmaRvsPathSel = AID_Value[0];
			g_OduCtrl->Flag.WcdmaRvsPathSel = SET;

			RvsDigPwrPayloadOffBufferClear(PAYLOAD_3G_S);
			g_SysSts->OduSts.CurrWcdmaRvsPathSel = AID_Value[0];
			BitRst(g_SysSts->OduSts.PayloadOnOff.Data[1], PAYLOAD_3G_S);
			BitRst(g_IRoSts->RvsSpuriousPayloadUse.PayLoadOff.Data[1], PAYLOAD_3G_S);
			
			//2015-11-13
			g_SysSts->AmpSts.UL_SW_UserCtrlVal_WLte21 = AID_Value[0];
			WriteEEprom(Bp_WcdmaRvsPathSel, AID_Value[0]); 
			
			rval = TRUE;
		}
		break;
#endif /* NEVER */
	
		case Aid_CWOnOff_3G_S:
			if (nPtr == NULL) return FALSE;
			CwOnOffUserCtrl(CW_RVS_3G_S, nPtr->WRCSRecv.BodyFrame[0].Command, AID_Value[0]);
			rval = TRUE;
		break;	

		case Aid_AutoReportTime:
			memcpy((INT8U *)&Sts->AutoReportTime, (INT8U *)AID_Value, 2);
			g_SysSts->TimeStart[AUTOPREPORT_INX_CONFIG] = SET;	//2015-11-13
			g_SysSts->TimeStart[AUTOPREPORT_INX_CONTROL] = SET;	//2015-11-13

			for ( i = 0; i < 2; i++) WriteEEprom(Bp_AutoReportTime + i, AID_Value[i]);
			rval = TRUE;
		break;		

		case Aid_CWOnOff_2G_S:
			if (nPtr == NULL) return FALSE;
			CwOnOffUserCtrl(CW_RVS_2G_S, nPtr->WRCSRecv.BodyFrame[0].Command, AID_Value[0]);
			rval = TRUE;
		break;	
		
		case Aid_FA_3G:
			for(i = 0; i < 4; i++)
			{
				g_OduCtrl[DTU_SISO].FA_3G[i] = AID_Value[i];	
				g_OduCtrl[DTU_MIMO].FA_3G[i] = AID_Value[i];	
			}
			g_OduCtrl[DTU_SISO].Flag.FA_3G = SET;
			g_OduCtrl[DTU_MIMO].Flag.FA_3G = SET;
			rval = TRUE;
		break;	
	
		case Aid_FA_2G:
			for(i = 0; i < 6; i++)
			{
				g_OduCtrl[DTU_SISO].FA_2G[i] = AID_Value[i];
			}
			g_OduCtrl[DTU_SISO].Flag.FA_2G = SET;
			rval = TRUE;
		break;

		case Aid_DelaySet_Lte08:
		{
			g_SysSts->DelaySts.DelaySetAutoCnt[PAU_2G_LTE08_S_INX] = 0;
			g_SysSts->DelaySts.DelaySetAutoLmt = DELAY_SET_AUTO_CTRL_CNT;
		
			memcpy((INT8U *)&Sts->DelaySet_Lte08[0], (INT8U *)AID_Value, 2);
			for(i = 0; i < 2; i++) WriteEEprom(Bp_DelaySet_Lte08 + i, AID_Value[i]);
			
			BitSet(g_SysSts->DelaySts.DelaySet_Path, _Lte08_S_Delay);
			if (Sts->Lte08MimoUse == _USE) BitSet(g_SysSts->DelaySts.DelaySet_Path, _Lte08_M_Delay);
			rval = TRUE;
		}
		break;			


		case Aid_IDSet:
		{
			if ((nPtr == NULL) || (node_packet == NULL)) return FALSE;
			
			if ((nPtr->WRCSRecv.BodyFrame[0].SubID[0] == 0xFF) &&
				(nPtr->WRCSRecv.BodyFrame[0].SubID[1] == 0xFF) &&
				(nPtr->WRCSRecv.BodyFrame[0].SubID[2] == 0xFF))
			{
				for(i = 0; i < 3; i++)
				{
					if (i == 0) BitSet(AID_Value[0], 6);		//ADD On or iRO ID 

					if ((AID_Value[0] != 0xFF) && (AID_Value[1] != 0xFF) && (AID_Value[2] != 0xFF))
					{
						AID_Value[2] &= 0x47;
						BitSet(AID_Value[2], 6);		//0x40;
					}
					WriteEEprom(Bp_SysSubID + i, AID_Value[i]);

					fw_dbgf( D_ERR, VT_YELLOW "SysSubID [0x%x][0x%x][0x%x]\n" VT_END, AID_Value[0], AID_Value[1], AID_Value[2]);	
				}

				g_SysSts->RcuReset = TRUE;
			}
			else
			{
				BitSet(AID_Value[0], 6);
				memcpy((INT8U *)&g_SysSts->SysSubIDGuiSet, AID_Value, 3);

				g_SysSts->SysSubIDGuiSet.Data[2] &= 0x47;						//2016-11-21	
				BitSet(g_SysSts->SysSubIDGuiSet.Data[2], 6);		//0x40;		//2016-11-21	

				g_SysSts->DelaySts.DelayUpNodeCascasdeRecvFlag = FALSE;
				g_SysSts->DelaySts.DelayRoCascasdeRecvFlag = FALSE;
				
				g_SysSts->OduSts.QroIdSetSetp = QRO_ID_SET_START;

				//if (nPtr == WrcsSer) memcpy((INT8U *)&nPtr->ReturnIP[0], (INT8U *)&returnip[nPtr->nUSE][nPtr->Socket], 4);
				SetDirection(DIRECTION_ID, node_packet->node.np_type, FALSE);
				for ( i = 0; i < 4; i++) g_SysSts->SetDirect_IDIp[i] = node_packet->node.ip[i];
				//SetDirection(nPtr);
			}	
			rval = TRUE;
		}
		break;	

		case Aid_BandSelect_Lte08:
			g_UpNodeSts->BandSelect_Lte08 = AID_Value[0];
			Sts->CurrBandSelect_Lte08 = AID_Value[0];
			Sts->BandSelect_Lte08 = AID_Value[0];
			
			g_OduCtrl[DTU_SISO].BandSelect_Lte08 = AID_Value[0];		
			g_OduCtrl[DTU_MIMO].BandSelect_Lte08 = AID_Value[0];		
			g_OduCtrl[DTU_SISO].Flag.BandSelect_Lte08 = SET;
			g_OduCtrl[DTU_MIMO].Flag.BandSelect_Lte08 = SET;

			WriteEEprom(Bp_BandSelect_Lte08,  AID_Value[0]);
			rval = TRUE;
		break;

	
#ifdef NEVER		//2016-08-16 
		case Aid_InstallInformation:
		{
			memcpy((INT8U *)&Sts->InstallInformation, AID_Value, 40);
			for ( i = 0; i < 40; i++) WriteEEprom(InstallInformationBp + i, AID_Value[i]);
		}
		break;
#endif /* NEVER */
#ifdef NEVER
		case Aid_AddOnInstallInformation:
		{
			memcpy((INT8U *)&Sts->AddOnInstallInformation, AID_Value, 40);
			for ( i = 0; i < 40; i++) WriteEEprom(AddOnInstallInformationBp + i, AID_Value[i]);
		}
		break;	
#endif /* NEVER */
		
		case Aid_BipAlarmCnt: 		
			if (Sts->BipAlarmCnt != AID_Value[0])
			{
				BipBufferClear();
				WriteEEprom(Bp_BipAlarmCnt, AID_Value[0]);
			}
			Sts->BipAlarmCnt = AID_Value[0];
		break;
		
		case Aid_BipSumTime: 	
			if ((Sts->BipSumTime[0] != AID_Value[0]) || (Sts->BipSumTime[1] != AID_Value[1]))
			{
				BipBufferClear();
				
				for ( i = 0; i < BIP_INX_MAX; i++)
					g_SysSts->BipSts.BipSumTimeCnt[i] = (AID_Value[0] << 8) + AID_Value[1];
				
				WriteEEprom(Bp_BipSumTime, AID_Value[0]);
				WriteEEprom(Bp_BipSumTimeEnd, AID_Value[1]);
			}
			memcpy((INT8U *)&Sts->BipSumTime, (INT8U *)AID_Value, 2);
		break;
		
		case Aid_EBER: 						
			if (Sts->EBER != AID_Value[0])
			{
				BipBufferClear();
				WriteEEprom(Bp_EBER, AID_Value[0]);
			}
			Sts->EBER = AID_Value[0];
		break;
		
		case Aid_Systemdatetime:
			memcpy((INT8U *)&Sts->Systemdatetime.Year, AID_Value, 6); 

			g_SysSts->TimeInforCnt = Sts->Systemdatetime.Hour * 3600L;
			g_SysSts->TimeInforCnt += Sts->Systemdatetime.Minute * 60L;
			g_SysSts->TimeInforCnt += Sts->Systemdatetime.Second ;
//2021-09-24			g_SysSts->TimeInforCnt++;
			if ( g_SysSts->TimeInforCnt >= 86400 )  g_SysSts->TimeInforCnt = 0;	//2021-09-24

#ifdef NEVER
			//test
			printf("Week[%d]\n", Get_Week());

			printf("Flag[%d,%d,%d,%d]\n", 	Sts->AsmMultiSch.Week[Get_Week()].Mode_1st,
											Sts->AsmMultiSch.Week[Get_Week()].Mode_2nd,
											Sts->AsmMultiSch.Week[Get_Week()].Mode_3rd,
											Sts->AsmMultiSch.Week[Get_Week()].Mode_4th);

			printf("1st[%02d:%02d, %02d:%02d]\n", 	Sts->AsmMultiSch.Week[Get_Week()].Mode[0].StartHour,
													Sts->AsmMultiSch.Week[Get_Week()].Mode[0].StartMin,
													Sts->AsmMultiSch.Week[Get_Week()].Mode[0].ContonueHour,
													Sts->AsmMultiSch.Week[Get_Week()].Mode[0].ContonueMin);
			printf("2nd[%02d:%02d, %02d:%02d]\n", 	Sts->AsmMultiSch.Week[Get_Week()].Mode[1].StartHour,
													Sts->AsmMultiSch.Week[Get_Week()].Mode[1].StartMin,
													Sts->AsmMultiSch.Week[Get_Week()].Mode[1].ContonueHour,
													Sts->AsmMultiSch.Week[Get_Week()].Mode[1].ContonueMin);
			printf("3rd[%02d:%02d, %02d:%02d]\n", 	Sts->AsmMultiSch.Week[Get_Week()].Mode[2].StartHour,
													Sts->AsmMultiSch.Week[Get_Week()].Mode[2].StartMin,
													Sts->AsmMultiSch.Week[Get_Week()].Mode[2].ContonueHour,
													Sts->AsmMultiSch.Week[Get_Week()].Mode[2].ContonueMin);
			printf("4th[%02d:%02d, %02d:%02d]\n", 	Sts->AsmMultiSch.Week[Get_Week()].Mode[3].StartHour,
													Sts->AsmMultiSch.Week[Get_Week()].Mode[3].StartMin,
													Sts->AsmMultiSch.Week[Get_Week()].Mode[3].ContonueHour,
													Sts->AsmMultiSch.Week[Get_Week()].Mode[3].ContonueMin);
#endif /* NEVER */
			
			rval = TRUE;
		break;	


		case Aid_FwdOutUpperLmt_Lte08_M:
			FwdOutLmtMask((INT8U *)&AID_Value[0]);
			memcpy((INT8U *)&Sts->FwdOutUpperLmt_Lte08_M[0], (INT8U *)AID_Value, 2);
			for(i = 0; i < 2; i++) WriteEEprom(Bp_FwdOutUpperLmt_Lte08_M + i, AID_Value[i]);
			rval = TRUE;	
		break;
		case Aid_FwdOutLowerLmt_Lte08_M:
			FwdOutLmtMask((INT8U *)&AID_Value[0]);
			memcpy((INT8U *)&Sts->FwdOutLowerLmt_Lte08_M[0], (INT8U *)AID_Value, 2);
			for(i = 0; i < 2; i++) WriteEEprom(Bp_FwdOutLowerLmt_Lte08_M + i, AID_Value[i]);
			rval = TRUE;	
		break;

		case Aid_FwdOutAttn_Lte08_M:
			AttnUserCtrlBufferClear(PAU_LTE08_M_INX, AID_Value[0]);
			AttCtrlBackup(PAU_LTE08_M_INX, AID_Value[0]);		//2018-11-05 WaveAmp issue Att
			rval = TRUE;
		break;

		case Aid_FwdOutLowerLmt_2G_Lte08_S:
			FwdOutLmtMask((INT8U *)&AID_Value[0]);
			memcpy((INT8U *)&Sts->FwdOutLowerLmt_2G_Lte08_S[0], (INT8U *)AID_Value, 2);
			for(i = 0; i < 2; i++) WriteEEprom(Bp_FwdOutLowerLmt_2G_Lte08_S + i, AID_Value[i]);
			rval = TRUE;	
		break;

		case Aid_FwdOutUpperLmt_Lte18_M:
			FwdOutLmtMask((INT8U *)&AID_Value[0]);
			memcpy((INT8U *)&Sts->FwdOutUpperLmt_Lte18_M[0], (INT8U *)AID_Value, 2);
			for(i = 0; i < 2; i++) WriteEEprom(Bp_FwdOutUpperLmt_Lte18_M + i, AID_Value[i]);
			rval = TRUE;	
		break;
		case Aid_FwdOutLowerLmt_Lte18_M:
			FwdOutLmtMask((INT8U *)&AID_Value[0]);
			memcpy((INT8U *)&Sts->FwdOutLowerLmt_Lte18_M[0], (INT8U *)AID_Value, 2);
			for(i = 0; i < 2; i++) WriteEEprom(Bp_FwdOutLowerLmt_Lte18_M + i, AID_Value[i]);
			rval = TRUE;	
		break;
		case Aid_FwdOutAttn_Lte18_M:
			AttnUserCtrlBufferClear(PAU_LTE18_M_INX, AID_Value[0]);
			AttCtrlBackup(PAU_LTE18_M_INX, AID_Value[0]);		//2018-11-05 WaveAmp issue Att
			rval = TRUE;
		break;

		case Aid_RvsGainBalance_Lte08_M:
			g_PauCtrl[PAU_LTE08_M_INX].Amp_TRxPath.Rx0GainBalance = AID_Value[0] * 2;	//2016-11-09 Amp 0.5Step	;		
			g_PauCtrl[PAU_LTE08_M_INX].Amp_TRxPath.Flag.Rx0GainBalance = AmpUseFlagReturnFunc(PAU_LTE08_M_INX);
			rval = TRUE;
		break;	
		case Aid_RvsGainBalance_2G_Lte08_S:
			g_PauCtrl[PAU_2G_LTE08_S_INX].Amp_TRxPath.Rx0GainBalance = AID_Value[0] * 2;	//2016-11-09 Amp 0.5Step	;		
			g_PauCtrl[PAU_2G_LTE08_S_INX].Amp_TRxPath.Flag.Rx0GainBalance = AmpUseFlagReturnFunc(PAU_2G_LTE08_S_INX);
			rval = TRUE;
		break;	

		case Aid_RvsGainBalanceOnOff:
		{
			ST_RVS_GAIN_BALANCE_ONOFF SetRvsGainBalanceOnOff;

			for(i = 0; i < 2; i++)
			{
				SetRvsGainBalanceOnOff.Data[i] =  AID_Value[i];
			}
			
			g_PauCtrl[PAU_WLTE21_S_INX].Amp_TRxPath.Rx0GainBalanceOnOff = SetRvsGainBalanceOnOff.WLte21_S; 	
			g_PauCtrl[PAU_WLTE21_S_INX].Amp_TRxPath.Flag.Rx0GainBalanceOnOff = AmpUseFlagReturnFunc(PAU_WLTE21_S_INX);

			g_PauCtrl[PAU_2G_LTE08_S_INX].Amp_TRxPath.Rx0GainBalanceOnOff = SetRvsGainBalanceOnOff._2G_Lte08_S; 	
			g_PauCtrl[PAU_2G_LTE08_S_INX].Amp_TRxPath.Flag.Rx0GainBalanceOnOff = AmpUseFlagReturnFunc(PAU_2G_LTE08_S_INX);

			g_PauCtrl[PAU_LTE18_S_INX].Amp_TRxPath.Rx0GainBalanceOnOff = SetRvsGainBalanceOnOff.Lte18_S; 	
			g_PauCtrl[PAU_LTE18_S_INX].Amp_TRxPath.Flag.Rx0GainBalanceOnOff = AmpUseFlagReturnFunc(PAU_LTE18_S_INX);

			g_PauCtrl[PAU_LTE26_S_INX].Amp_TRxPath.Rx0GainBalanceOnOff = SetRvsGainBalanceOnOff.Lte26_20M_S; 	
			g_PauCtrl[PAU_LTE26_S_INX].Amp_TRxPath.Flag.Rx0GainBalanceOnOff = AmpUseFlagReturnFunc(PAU_LTE26_S_INX);

			g_PauCtrl[PAU_LTE26_S_INX].Amp_TRxPath.Rx1GainBalanceOnOff = SetRvsGainBalanceOnOff.Lte26_10M_S; 	
			g_PauCtrl[PAU_LTE26_S_INX].Amp_TRxPath.Flag.Rx1GainBalanceOnOff = AmpUseFlagReturnFunc(PAU_LTE26_S_INX);
			
			g_PauCtrl[PAU_WLTE21_M_INX].Amp_TRxPath.Rx0GainBalanceOnOff = SetRvsGainBalanceOnOff.WLte21_M; 	
			g_PauCtrl[PAU_WLTE21_M_INX].Amp_TRxPath.Flag.Rx0GainBalanceOnOff = AmpUseFlagReturnFunc(PAU_WLTE21_M_INX);

			g_PauCtrl[PAU_LTE08_M_INX].Amp_TRxPath.Rx0GainBalanceOnOff = SetRvsGainBalanceOnOff.Lte08_M; 	
			g_PauCtrl[PAU_LTE08_M_INX].Amp_TRxPath.Flag.Rx0GainBalanceOnOff = AmpUseFlagReturnFunc(PAU_LTE08_M_INX);

			g_PauCtrl[PAU_LTE18_M_INX].Amp_TRxPath.Rx0GainBalanceOnOff = SetRvsGainBalanceOnOff.Lte18_M; 	
			g_PauCtrl[PAU_LTE18_M_INX].Amp_TRxPath.Flag.Rx0GainBalanceOnOff = AmpUseFlagReturnFunc(PAU_LTE18_M_INX);

			g_PauCtrl[PAU_LTE26_M_INX].Amp_TRxPath.Rx0GainBalanceOnOff = SetRvsGainBalanceOnOff.Lte26_20M_M; 	
			g_PauCtrl[PAU_LTE26_M_INX].Amp_TRxPath.Flag.Rx0GainBalanceOnOff = AmpUseFlagReturnFunc(PAU_LTE26_M_INX);

			g_PauCtrl[PAU_LTE26_M_INX].Amp_TRxPath.Rx1GainBalanceOnOff = SetRvsGainBalanceOnOff.Lte26_10M_M; 	
			g_PauCtrl[PAU_LTE26_M_INX].Amp_TRxPath.Flag.Rx1GainBalanceOnOff = AmpUseFlagReturnFunc(PAU_LTE26_M_INX);

			rval = TRUE;
		}
		break;	

		case Aid_CWOnOff_Lte08_S:
			if (nPtr == NULL) return FALSE;
			CwOnOffUserCtrl(CW_RVS_LTE08_S, nPtr->WRCSRecv.BodyFrame[0].Command, AID_Value[0]);
			rval = TRUE;
		break;	
		case Aid_CWOnOff_Lte08_M:
			if (nPtr == NULL) return FALSE;
			CwOnOffUserCtrl(CW_RVS_LTE08_M, nPtr->WRCSRecv.BodyFrame[0].Command, AID_Value[0]);
			rval = TRUE;
		break;	
		case Aid_CWFreq_3G_S:
			for(i = 0; i < 4; i++) 
			{
				Sts->CWFreq_3G_S[i] = AID_Value[i]; 
				g_PauCtrl[PAU_WLTE21_S_INX].Amp_TRxPath.Cw0PllFreq[i] = AID_Value[i]; 
			}
			g_PauCtrl[PAU_WLTE21_S_INX].Amp_TRxPath.Flag.Cw0PllFreq = AmpUseFlagReturnFunc(PAU_WLTE21_S_INX);
			for(i = 0; i < 4; i++) WriteEEprom(Bp_CWFreq_3G_S + i, AID_Value[i]);
			rval = TRUE;
		break;	
		case Aid_CWFreq_2G_S:
			for(i = 0; i < 4; i++) 
			{
				Sts->CWFreq_2G_S[i] = AID_Value[i]; 
				g_PauCtrl[PAU_2G_LTE08_S_INX].Amp_TRxPath.Cw0PllFreq[i] = AID_Value[i]; 
			}
			g_PauCtrl[PAU_2G_LTE08_S_INX].Amp_TRxPath.Flag.Cw0PllFreq = AmpUseFlagReturnFunc(PAU_2G_LTE08_S_INX);
			for(i = 0; i < 4; i++) WriteEEprom(Bp_CWFreq_2G_S + i, AID_Value[i]);
			rval = TRUE;
		break;	
		case Aid_CWFreq_Lte08_S:
			for(i = 0; i < 4; i++) 
			{
				Sts->CWFreq_Lte08_S[i] = AID_Value[i]; 
				g_PauCtrl[PAU_2G_LTE08_S_INX].Amp_TRxPath.Cw0PllFreq[i] = AID_Value[i]; 
			}
			g_PauCtrl[PAU_2G_LTE08_S_INX].Amp_TRxPath.Flag.Cw0PllFreq = AmpUseFlagReturnFunc(PAU_2G_LTE08_S_INX);
			for(i = 0; i < 4; i++) WriteEEprom(Bp_CWFreq_Lte08_S + i, AID_Value[i]);
			rval = TRUE;
		break;	
		case Aid_CWFreq_Lte08_M:
			for(i = 0; i < 4; i++) 
			{
				Sts->CWFreq_Lte08_M[i] = AID_Value[i]; 
				g_PauCtrl[PAU_LTE08_M_INX].Amp_TRxPath.Cw0PllFreq[i] = AID_Value[i]; 
			}
			g_PauCtrl[PAU_LTE08_M_INX].Amp_TRxPath.Flag.Cw0PllFreq = AmpUseFlagReturnFunc(PAU_LTE08_M_INX);
			for(i = 0; i < 4; i++) WriteEEprom(Bp_CWFreq_Lte08_M + i, AID_Value[i]);
			rval = TRUE;
		break;		
		
		case Aid_BandSelect_Lte18:
			g_UpNodeSts->BandSelect_Lte18 = AID_Value[0];
			Sts->CurrBandSelect_Lte18 = AID_Value[0];
			Sts->BandSelect_Lte18 = AID_Value[0];
			
			g_OduCtrl[DTU_SISO].BandSelect_Lte18 = AID_Value[0];		
			g_OduCtrl[DTU_MIMO].BandSelect_Lte18 = AID_Value[0];		
			g_OduCtrl[DTU_SISO].Flag.BandSelect_Lte18 = SET;
			g_OduCtrl[DTU_MIMO].Flag.BandSelect_Lte18 = SET;

			WriteEEprom(Bp_BandSelect_Lte18,  AID_Value[0]);
			rval = TRUE;
		break;

		case Aid_BandSelect_Lte21:
			g_UpNodeSts->BandSelect_Lte21 = AID_Value[0];
			Sts->CurrBandSelect_Lte21 = AID_Value[0];
			Sts->BandSelect_Lte21 = AID_Value[0];
			
			g_OduCtrl[DTU_SISO].BandSelect_Lte21 = AID_Value[0];		
			g_OduCtrl[DTU_MIMO].BandSelect_Lte21 = AID_Value[0];		
			g_OduCtrl[DTU_SISO].Flag.BandSelect_Lte21 = SET;
			g_OduCtrl[DTU_MIMO].Flag.BandSelect_Lte21 = SET;

			WriteEEprom(Bp_BandSelect_Lte21,  AID_Value[0]);
			rval = TRUE;
		break;

		case Aid_BandSelect_Lte26:
			g_UpNodeSts->BandSelect_Lte26 = AID_Value[0];
			Sts->CurrBandSelect_Lte26 = AID_Value[0];
			Sts->BandSelect_Lte26 = AID_Value[0];
			
			g_OduCtrl[DTU_SISO].BandSelect_Lte26 = AID_Value[0];		
			g_OduCtrl[DTU_MIMO].BandSelect_Lte26 = AID_Value[0];		
			g_OduCtrl[DTU_SISO].Flag.BandSelect_Lte26 = SET;
			g_OduCtrl[DTU_MIMO].Flag.BandSelect_Lte26 = SET;

			WriteEEprom(Bp_BandSelect_Lte26,  AID_Value[0]);
			rval = TRUE;
		break;

		case Aid_Lte18SisoUse:
			if (g_IRoSts->PauInsert.Lte18_S == INSERT)		//2017-03-03
			{
				Sts->Lte18SisoUse = AID_Value[0];

				if (AID_Value[0] == _UNUSE) g_SysSts->AmpSts.PauUnUseFlag[PAU_LTE18_S_PATH_INX] = TRUE;
				else 						g_SysSts->AmpSts.PauUnUseFlag[PAU_LTE18_S_PATH_INX] = FALSE;

				//2025 pncr 26-01-07
				if ((AID_Value[0] == _USE) && (Get_EsgModeSts(PAU_LTE18_S_INX) != TRUE))	//2025 pncr 26-01-14
				{
					g_PauCtrl[PAU_LTE18_S_INX].Amp_TRxPath.Rx0PathEn = AmpEepRomRead(Bp_DrvRvsAmpOnOff_Lte18_S);
					g_PauCtrl[PAU_LTE18_S_INX].Amp_TRxPath.Flag.Rx0PathEn = SET;

					//fw_dbgfl( D_COM_CK, VT_YELLOW "LTE1.8GS Rx Amp %d Ctrl 1\n" VT_END, g_PauCtrl[PAU_LTE18_S_INX].Amp_TRxPath.Rx0PathEn);		//26-01 test
					
				}

				//fw_dbgfl( D_COM_CK, VT_MAGENTA "LTE1.8GS Esg %d\n" VT_END, Get_EsgModeSts(PAU_LTE18_S_INX));		//26-01 test
							
				WriteEEprom(Bp_Lte18SisoUse, AID_Value[0]);
			}
			else	//2017-03-03
			{
				//2017-03-08	if (AID_Value[0] == _UNUSE)
				{
					Sts->Lte18SisoUse = _UNUSE;	//2017-03-08	AID_Value[0];
					g_SysSts->AmpSts.PauUnUseFlag[PAU_LTE18_S_PATH_INX] = TRUE;
					WriteEEprom(Bp_Lte18SisoUse, _UNUSE);	//2017-03-08	AID_Value[0]);
				}
			}	
			rval = TRUE;	
		break;	
		case Aid_Lte18MimoUse:
			if (g_IRoSts->PauInsert.Lte18_M == INSERT)		//2017-03-03
			{
				Sts->Lte18MimoUse = AID_Value[0];

				if (AID_Value[0] == _UNUSE) g_SysSts->AmpSts.PauUnUseFlag[PAU_LTE18_M_PATH_INX] = TRUE;
				else 						g_SysSts->AmpSts.PauUnUseFlag[PAU_LTE18_M_PATH_INX] = FALSE;

				//2025 pncr 26-01-07
				if ((AID_Value[0] == _USE) && (Get_EsgModeSts(PAU_LTE18_M_INX) != TRUE))	//2025 pncr 26-01-14
				{
					g_PauCtrl[PAU_LTE18_M_INX].Amp_TRxPath.Rx0PathEn = AmpEepRomRead(Bp_DrvRvsAmpOnOff_Lte18_M);
					g_PauCtrl[PAU_LTE18_M_INX].Amp_TRxPath.Flag.Rx0PathEn = SET;
					//fw_dbgfl( D_COM_CK, VT_YELLOW "LTE1.8GM Rx Amp %d Ctrl 1\n" VT_END, g_PauCtrl[PAU_LTE18_M_INX].Amp_TRxPath.Rx0PathEn);		//26-01 test
				}
				//fw_dbgfl( D_COM_CK, VT_MAGENTA "LTE1.8GM Esg %d\n" VT_END, Get_EsgModeSts(PAU_LTE18_M_INX));		//26-01 test
							
				WriteEEprom(Bp_Lte18MimoUse, AID_Value[0]);
			}
			else	//2017-03-03
			{
				//2017-03-08	if (AID_Value[0] == _UNUSE)
				{
					Sts->Lte18MimoUse = _UNUSE;	//2017-03-08	AID_Value[0];
					g_SysSts->AmpSts.PauUnUseFlag[PAU_LTE18_M_PATH_INX] = TRUE;
					WriteEEprom(Bp_Lte18MimoUse, _UNUSE);	//2017-03-08	AID_Value[0]);
				}
			}					
			rval = TRUE;	
		break;			
		case Aid_Lte21SisoUse:
			if (g_IRoSts->PauInsert.WLte21_S == INSERT)		//2017-03-03
			{
				Sts->Lte21SisoUse = AID_Value[0];

				if (AID_Value[0] == _UNUSE) g_SysSts->AmpSts.PauUnUseFlag[PAU_LTE21_S_PATH_INX] = TRUE;
				else 						g_SysSts->AmpSts.PauUnUseFlag[PAU_LTE21_S_PATH_INX] = FALSE;

				//2025 pncr 26-01-07
				if ((AID_Value[0] == _USE) && (Get_EsgModeSts(PAU_WLTE21_S_INX) != TRUE))	//2025 pncr 26-01-14
				{
					g_PauCtrl[PAU_WLTE21_S_INX].Amp_TRxPath.Rx0PathEn = AmpEepRomRead(Bp_DrvRvsAmpOnOff_WLte21_S);
					g_PauCtrl[PAU_WLTE21_S_INX].Amp_TRxPath.Flag.Rx0PathEn = SET;
				}
							
				WriteEEprom(Bp_Lte21SisoUse, AID_Value[0]);

				//if (Sts->Lte21SisoUse == _USE) g_IRoSts->IRoAlm.FwdAmpOnOff_WLte21_S = DISABLE;
			}
			else	//2017-03-03
			{
				//2017-03-08	if (AID_Value[0] == _UNUSE)
				{
					Sts->Lte21SisoUse = _UNUSE;	//2017-03-08	AID_Value[0];
					g_SysSts->AmpSts.PauUnUseFlag[PAU_LTE21_S_PATH_INX] = TRUE;
					WriteEEprom(Bp_Lte21SisoUse, _UNUSE);	//2017-03-08	AID_Value[0]);
				}
			}				
			rval = TRUE;	
		break;	

		case Aid_Lte21MimoUse:
			if (g_IRoSts->PauInsert.WLte21_M == INSERT)		//2017-03-03
			{
				Sts->Lte21MimoUse = AID_Value[0];

				if (AID_Value[0] == _UNUSE)
				{
					g_SysSts->AmpSts.PauUnUseFlag[PAU_LTE21_M_PATH_INX] = TRUE;
					//g_PauCtrl[PAU_WLTE21_M_INX].Amp_TRxPath.Rx0PathEn = DISABLE;
					//g_PauCtrl[PAU_WLTE21_M_INX].Amp_TRxPath.Flag.Rx0PathEn = SET;
					
				}
				else
				{
					g_SysSts->AmpSts.PauUnUseFlag[PAU_LTE21_M_PATH_INX] = FALSE;
					//g_PauCtrl[PAU_WLTE21_M_INX].Amp_TRxPath.Rx0PathEn = ReadEEprom(Bp_FwdAmpOnOff_WLte21_M);
					//g_PauCtrl[PAU_WLTE21_M_INX].Amp_TRxPath.Flag.Rx0PathEn = AmpUseFlagReturnFunc(PAU_WLTE21_M_INX);
				}
						
				//2025 pncr 26-01-07
				if ((AID_Value[0] == _USE) && (Get_EsgModeSts(PAU_WLTE21_M_INX) != TRUE))	//2025 pncr 26-01-14
				{
					g_PauCtrl[PAU_WLTE21_M_INX].Amp_TRxPath.Rx0PathEn = AmpEepRomRead(Bp_DrvRvsAmpOnOff_WLte21_M);
					g_PauCtrl[PAU_WLTE21_M_INX].Amp_TRxPath.Flag.Rx0PathEn = SET;
				}
			
				WriteEEprom(Bp_Lte21MimoUse, AID_Value[0]);

#if 0
				if (AID_Value[0] == _USE)
				{
					g_OduCtrl->FAAlocation_3G = ReadEEprom(Bp_FAAlocation_3G);
					
					if ((g_IRoSts->BandSelect_Lte21 == LTE21_BANDSEL_10M_L) || (g_IRoSts->BandSelect_Lte21 == LTE21_BANDSEL_10M_R))
					{
						//x
					}
					else
					{
						if ((g_OduCtrl->FAAlocation_3G == FA3G_LOC_4FA_SISO) || (g_OduCtrl->FAAlocation_3G == FA3G_LOC_4FA_MIMO))
						{
							// x
						}
						else g_OduCtrl->FAAlocation_3G = FA3G_LOC_4FA_SISO;
					}
					
					g_OduCtrl->Flag.FAAlocation_3G = SET;
				}
				else
				{
					g_OduCtrl->FAAlocation_3G = FA3G_LOC_4FA_SISO;
					g_OduCtrl->Flag.FAAlocation_3G = SET;
				}
#endif /* NEVER */
				
				//if (Sts->Lte21MimoUse == _USE) g_IRoSts->AddOnRoAlm.FwdAmpOnOff_WLte21_M= DISABLE;
			}
			else
			{
				//2017-03-08	if (AID_Value[0] == _UNUSE)
				{
					Sts->Lte21MimoUse = _UNUSE;	//2017-03-08	AID_Value[0];
					g_SysSts->AmpSts.PauUnUseFlag[PAU_LTE21_M_PATH_INX] = TRUE;
					WriteEEprom(Bp_Lte21MimoUse, _UNUSE);	//2017-03-08	AID_Value[0]);
				}
			}				
			rval = TRUE;	
		break;	

		case Aid_Lte26SisoUse:
			if (g_IRoSts->PauInsert.Lte26_20M_S == INSERT)		//2017-03-03
			{
				Sts->Lte26SisoUse = AID_Value[0];

				if (AID_Value[0] == _UNUSE) g_SysSts->AmpSts.PauUnUseFlag[PAU_LTE26_S_PATH_INX] = TRUE;
				else 						g_SysSts->AmpSts.PauUnUseFlag[PAU_LTE26_S_PATH_INX] = FALSE;

				//g_PauCtrl[PAU_LTE4TH_S_INDEX].Amp_TRxPath.RxPathEn = ENABLE;
				//g_PauCtrl[PAU_LTE4TH_S_INDEX].Amp_TRxPath.Flag.RxPathEn = SET;

				//2025 pncr 26-01-07
				if ((AID_Value[0] == _USE) && (Get_EsgModeSts(PAU_LTE26_S_INX) != TRUE))	//2025 pncr 26-01-14
				{
					//20M
					if ( (g_IRoSts->BandSelect_Lte26 == LTE26_BANDSEL_20M_10M) || (g_IRoSts->BandSelect_Lte26 == LTE26_BANDSEL_20M) )
					{
						g_PauCtrl[PAU_LTE26_S_INX].Amp_TRxPath.Rx0PathEn = AmpEepRomRead(Bp_DrvRvsAmpOnOff_Lte26_20M_S);																
						g_PauCtrl[PAU_LTE26_S_INX].Amp_TRxPath.Flag.Rx0PathEn = SET;															
					}
					//10M
					if ( (g_IRoSts->BandSelect_Lte26 == LTE26_BANDSEL_20M_10M) || (g_IRoSts->BandSelect_Lte26 == LTE26_BANDSEL_10M) )
					{
						g_PauCtrl[PAU_LTE26_S_INX].Amp_TRxPath.Rx1PathEn = AmpEepRomRead(Bp_DrvRvsAmpOnOff_Lte26_10M_S);						
						g_PauCtrl[PAU_LTE26_S_INX].Amp_TRxPath.Flag.Rx1PathEn = SET;
					}
				}
							
				WriteEEprom(Bp_Lte26SisoUse, AID_Value[0]);
				//if (Sts->Lte4thSisoUse == _USE) g_IRoSts->AddOnRoAlm.FwdAmpOnOff_Lte4th_S = DISABLE;
			}
			else
			{
				//2017-03-08	if (AID_Value[0] == _UNUSE)
				{
					Sts->Lte26SisoUse = _UNUSE;	//2017-03-08	AID_Value[0];
					g_SysSts->AmpSts.PauUnUseFlag[PAU_LTE26_S_PATH_INX] = TRUE;
					WriteEEprom(Bp_Lte26SisoUse, _UNUSE);	//2017-03-08	AID_Value[0]);
				}
			}					
			rval = TRUE;	
		break;	

		case Aid_Lte26MimoUse:
			if (g_IRoSts->PauInsert.Lte26_20M_M == INSERT)		//2017-03-03
			{
				Sts->Lte26MimoUse = AID_Value[0];

				if (AID_Value[0] == _UNUSE) g_SysSts->AmpSts.PauUnUseFlag[PAU_LTE26_M_PATH_INX] = TRUE;
				else 						g_SysSts->AmpSts.PauUnUseFlag[PAU_LTE26_M_PATH_INX] = FALSE;
							
				//2025 pncr 26-01-07
				if ((AID_Value[0] == _USE) && (Get_EsgModeSts(PAU_LTE26_M_INX) != TRUE))	//2025 pncr 26-01-14
				{
					//20M
					if ( (g_IRoSts->BandSelect_Lte26 == LTE26_BANDSEL_20M_10M) || (g_IRoSts->BandSelect_Lte26 == LTE26_BANDSEL_20M) )
					{
						g_PauCtrl[PAU_LTE26_M_INX].Amp_TRxPath.Rx0PathEn = AmpEepRomRead(Bp_DrvRvsAmpOnOff_Lte26_20M_M);																
						g_PauCtrl[PAU_LTE26_M_INX].Amp_TRxPath.Flag.Rx0PathEn = SET;															
					}
					//10M
					if ( (g_IRoSts->BandSelect_Lte26 == LTE26_BANDSEL_20M_10M) || (g_IRoSts->BandSelect_Lte26 == LTE26_BANDSEL_10M) )
					{
						g_PauCtrl[PAU_LTE26_M_INX].Amp_TRxPath.Rx1PathEn = AmpEepRomRead(Bp_DrvRvsAmpOnOff_Lte26_10M_M);						
						g_PauCtrl[PAU_LTE26_M_INX].Amp_TRxPath.Flag.Rx1PathEn = SET;
					}
				}
				
				WriteEEprom(Bp_Lte26MimoUse, AID_Value[0]);
				//if (Sts->Lte4thMimoUse == _USE) g_IRoSts->AddOnRoAlm.FwdAmpOnOff_Lte4th_M= DISABLE;
			}
			else
			{
				//2017-03-08	if (AID_Value[0] == _UNUSE)
				{
					Sts->Lte26MimoUse = _UNUSE;	//2017-03-08	AID_Value[0];
					g_SysSts->AmpSts.PauUnUseFlag[PAU_LTE26_M_PATH_INX] = TRUE;
					WriteEEprom(Bp_Lte26MimoUse, _UNUSE);	//2017-03-08	AID_Value[0]);
				}
			}							
			rval = TRUE;	
		break;	
		
		case Aid_OSMCtrl:
		{
			memcpy((INT8U *)&Sts->OSMCtrl, (INT8U *)AID_Value, 2);
			for ( i = 0; i < 2; i++) WriteEEprom(Bp_OSMCtrl +i , AID_Value[i]);		
			g_SysSts->OsmCtrlFlag = TRUE;
			rval = TRUE;			
		}
		break;

		case Aid_ExtFAN_Auto:		
			PeriodBufferClear();	//2021-09-24
			Sts->ExtFAN_Auto = AID_Value[0];
			WriteEEprom(Bp_ExtFAN_Auto, AID_Value[0]);
			rval = TRUE;
		break;	
		case Aid_ExtFANOnOff:		
			PeriodBufferClear();	//2021-09-24
			Sts->ExtFANOnOff = AID_Value[0];
			Sts->CurrExtFANOnOff = 0xFF;	//Clear
			WriteEEprom(Bp_ExtFANOnOff, AID_Value[0]);
			rval = TRUE;
		break;	
#ifdef NEVER	//2016-11-15
		case Aid_ExtFANOnAction:		
			Sts->ExtFANOnAction = AID_Value[0];
			WriteEEprom(Bp_ExtFANOnAction, AID_Value[0]);
			rval = TRUE;
		break;	
		case Aid_ExtFANOffAction:		
			Sts->ExtFANOffAction = AID_Value[0];
			WriteEEprom(Bp_ExtFANOffAction, AID_Value[0]);
			rval = TRUE;
		break;	
#endif /* NEVER */
		case Aid_FAN2_Auto:
			//Sts->FAN2_Auto = AID_Value[0];
			//WriteEEprom(Bp_FAN2_Auto, AID_Value[0]);
			
			if (AID_Value[0] == ENABLE) 		g_PsuCtrl->PsuFanAuto = ASC_ENABLE;
			else								g_PsuCtrl->PsuFanAuto = ASC_DISABLE;
			g_PsuCtrl->Flag.PsuFanAuto = SET;
			rval = TRUE;
		break;	
		
		case Aid_FAN2OnOff:
			//Sts->FAN2OnOff = AID_Value[0];
			//WriteEEprom(Bp_FAN2OnOff, AID_Value[0]);

			if (AID_Value[0] == ENABLE) 		g_PsuCtrl->PsuFanOnOff = ASC_ENABLE;
			else								g_PsuCtrl->PsuFanOnOff = ASC_DISABLE;
			g_PsuCtrl->Flag.PsuFanOnOff = SET;
			rval = TRUE;
		break;	
		case Aid_FAN2OnAction:
			//Sts->FAN2OnAction = AID_Value[0];
			//WriteEEprom(Bp_FAN2OnAction, AID_Value[0]);
			//printf("AID_Value %d\n",AID_Value[0]);
			snprintf(FanData, sizeof(FanData), "%02X", AID_Value[0]);	//semgrep	sprintf(FanData, "%02X", AID_Value[0]);
			//printf("FanData %02X %02X %02X %02X \n",FanData[0],FanData[1],FanData[2],FanData[3]);
			snprintf(FanAscData, sizeof(FanAscData), "%s", FanData);	//semgrep	sprintf(FanAscData, "%s", FanData);
			g_PsuCtrl->PsuFanOnAction[0] = FanAscData[0];
			g_PsuCtrl->PsuFanOnAction[1] = FanAscData[1];
			fw_dbgf( D_TH_CK, VT_RED "Fan on Action[0x%x],[0x%x]\n"VT_END, g_PsuCtrl->PsuFanOnAction[0], g_PsuCtrl->PsuFanOnAction[1]);
			g_PsuCtrl->Flag.PsuFanOnAction = SET;
			rval = TRUE;
		break;	
		case Aid_FAN2OffAction:
			//Sts->FAN2OffAction = AID_Value[0];
			//WriteEEprom(Bp_FAN2OffAction, AID_Value[0]);

			snprintf(FanData, sizeof(FanData), "%02X", AID_Value[0]);	//semgrep	sprintf(FanData, "%02X", AID_Value[0]);
			snprintf(FanAscData, sizeof(FanAscData), "%s", FanData);	//semgrep	sprintf(FanAscData, "%s", FanData);
			g_PsuCtrl->PsuFanOffAction[0] = FanAscData[0];
			g_PsuCtrl->PsuFanOffAction[1] = FanAscData[1];
			fw_dbgf( D_TH_CK, VT_RED "Fan off Action[0x%x],[0x%x]\n"VT_END, g_PsuCtrl->PsuFanOffAction[0], g_PsuCtrl->PsuFanOffAction[1]);
			g_PsuCtrl->Flag.PsuFanOffAction = SET;
			rval = TRUE;
		break;	

		//2021-09-24
		case Aid_PeriodFanOnOff:
			//DISABLE, Clear
			g_SysSts->PeriodFanOnFlag = FALSE;
			g_SysSts->PeriodFanOnCnt = 0;
			g_SysSts->PeriodFanOffCnt = 0;
			
			Sts->PeriodFanOnOff = AID_Value[0];
			WriteEEprom(Bp_PeriodFanOnOff, AID_Value[0]);
			rval = TRUE;
		break;	

		
		//2016-07-19 Check
		case Aid_FwdAmpOnOff_Lte08_M:
		{
			if (nPtr == NULL) goto FwdAmpOnOff_Lte08_M;
			if (nPtr->WRCSRecv.BodyFrame[0].Command == PldCtrlQue)		//2015-09-15
			{
				g_PauCtrl[PAU_LTE08_M_INX].Amp_Ctrl.FwdAmpOnOff = AID_Value[0];
				g_PauCtrl[PAU_LTE08_M_INX].Amp_Ctrl.Flag.FwdAmpOnOff = AmpUseFlagReturnFunc(PAU_LTE08_M_INX);
				CellSleepModeBufferClear(PAU_LTE08_M_INX);		//2020-06-05 20pncr
				Sts->FwdAmpOnOff_Lte08_M = AID_Value[0];
				WriteEEprom(Bp_FwdAmpOnOff_Lte08_M, AID_Value[0]);
				LocalAlarm_SD_Clear(PAU_LTE08_M_INX);	//2017-01-24 tnl
				DeviceFailAlarm_SD_Clear(PAU_LTE08_M_INX);	//2017-03-08
				
			}
			else
			{
FwdAmpOnOff_Lte08_M:
				if (Get_EsgModeSts(PAU_LTE08_M_INX) == TRUE)	////2025 pncr 26-01-07		if ((Get_AmpStandbyModeStep() != AMP_STANDBY_MODE_INIT_CHECK) && (Sts->AmpStandbyModePath.PAU_LTE08_M == ENABLE))	//2020-04-16 20pncr		if ((g_SysSts->AmpSts.AmdStandbyModeStep != AMP_STANDBY_MODE_INIT_CHECK) && (Sts->AmpStandbyModePath.PAU_LTE08_M == ENABLE))
				{
					//
				}
				else
				{
					Sts->FwdAmpOnOff_Lte08_M = AID_Value[0];
					g_PauCtrl[PAU_LTE08_M_INX].Amp_Ctrl.FwdAmpOnOff = AID_Value[0];
					g_PauCtrl[PAU_LTE08_M_INX].Amp_Ctrl.Flag.FwdAmpOnOff = AmpUseFlagReturnFunc(PAU_LTE08_M_INX);
					CellSleepModeBufferClear(PAU_LTE08_M_INX);		//2020-06-05 20pncr
					WriteEEprom(Bp_FwdAmpOnOff_Lte08_M, AID_Value[0]);

					AmpOnOffBufferClear(PAU_LTE08_M_INX, AID_Value[0]);
					LocalAlarm_SD_Clear(PAU_LTE08_M_INX);	//2017-01-24 tnl
					DeviceFailAlarm_SD_Clear(PAU_LTE08_M_INX);	//2017-03-08
				}
			}	

			rval = TRUE;		
		}
		break;
		//2016-07-19 Check
		case Aid_FwdAmpReset_Lte08_M:
		{
			Sts->FwdAmpOnOff_Lte08_M = ENABLE;
			WriteEEprom(Bp_FwdAmpOnOff_Lte08_M, ENABLE);		//2013-11-18 Reset Last Backup ON
			g_PauCtrl[PAU_LTE08_M_INX].Amp_Ctrl.Flag.AmpReset = AmpUseFlagReturnFunc(PAU_LTE08_M_INX);

			AmpResetBufferClear(PAU_LTE08_M_INX);	//2016-08-29	
			LocalAlarm_SD_Clear(PAU_LTE08_M_INX);	//2017-01-24 tnl
			DeviceFailAlarm_SD_Clear(PAU_LTE08_M_INX);	//2017-03-08
			
			rval = TRUE;			
		}
		break;
		//2016-07-19 Check
		case Aid_FwdAmpOnOff_Lte18_M:
		{
			if (nPtr == NULL) goto FwdAmpOnOff_Lte18_M;
			if (nPtr->WRCSRecv.BodyFrame[0].Command == PldCtrlQue)		//2015-09-15
			{
				g_PauCtrl[PAU_LTE18_M_INX].Amp_Ctrl.FwdAmpOnOff = AID_Value[0];
				g_PauCtrl[PAU_LTE18_M_INX].Amp_Ctrl.Flag.FwdAmpOnOff = AmpUseFlagReturnFunc(PAU_LTE18_M_INX);
				CellSleepModeBufferClear(PAU_LTE18_M_INX);		//2020-06-05 20pncr
				Sts->FwdAmpOnOff_Lte18_M = AID_Value[0];
				WriteEEprom(Bp_FwdAmpOnOff_Lte18_M, AID_Value[0]);

				AmpOnOffBufferClear(PAU_LTE18_M_INX, AID_Value[0]);
				DeviceFailAlarm_SD_Clear(PAU_LTE18_M_INX);	//2017-03-08
			}
			else
			{
FwdAmpOnOff_Lte18_M:
				if (Get_EsgModeSts(PAU_LTE18_M_INX) == TRUE)	////2025 pncr 26-01-07		if ((Get_AmpStandbyModeStep() != AMP_STANDBY_MODE_INIT_CHECK) && (Sts->AmpStandbyModePath.PAU_LTE18_M == ENABLE))	//2020-04-16 20pncr		if ((g_SysSts->AmpSts.AmdStandbyModeStep != AMP_STANDBY_MODE_INIT_CHECK) && (Sts->AmpStandbyModePath.PAU_LTE18_M == ENABLE))
				{
					//
				}
				else
				{
					Sts->FwdAmpOnOff_Lte18_M = AID_Value[0];
					g_PauCtrl[PAU_LTE18_M_INX].Amp_Ctrl.FwdAmpOnOff = AID_Value[0];
					g_PauCtrl[PAU_LTE18_M_INX].Amp_Ctrl.Flag.FwdAmpOnOff = AmpUseFlagReturnFunc(PAU_LTE18_M_INX);
					CellSleepModeBufferClear(PAU_LTE18_M_INX);		//2020-06-05 20pncr
					WriteEEprom(Bp_FwdAmpOnOff_Lte18_M, AID_Value[0]);

					AmpOnOffBufferClear(PAU_LTE18_M_INX, AID_Value[0]);
					DeviceFailAlarm_SD_Clear(PAU_LTE18_M_INX);	//2017-03-08
				}
			}	

			rval = TRUE;		
		}
		break;
		//2016-07-19 Check
		case Aid_FwdAmpReset_Lte18_M:
		{
			Sts->FwdAmpOnOff_Lte18_M = ENABLE;
			WriteEEprom(Bp_FwdAmpOnOff_Lte18_M, ENABLE);		//2013-11-18 Reset Last Backup ON
			g_PauCtrl[PAU_LTE18_M_INX].Amp_Ctrl.Flag.AmpReset = AmpUseFlagReturnFunc(PAU_LTE18_M_INX);

			AmpResetBufferClear(PAU_LTE18_M_INX);	//2016-08-29	
			DeviceFailAlarm_SD_Clear(PAU_LTE18_M_INX);	//2017-03-08
			rval = TRUE;			
		}
		break;


		case Aid_FwdAmpReset_WLte21_S:
		{
			g_SysSts->AmpSts.DL_SW_SisoAmpOffCnt_WLte21	=0;
			Sts->FwdAmpOnOff_WLte21_S = ENABLE;
			WriteEEprom(Bp_FwdAmpOnOff_WLte21_S, ENABLE);		//2013-11-18 Reset Last Backup ON
			g_PauCtrl[PAU_WLTE21_S_INX].Amp_Ctrl.Flag.AmpReset = SET;

			AmpResetBufferClear(PAU_WLTE21_S_INX);	//2016-08-29	
			LocalAlarm_SD_Clear(PAU_WLTE21_S_INX);	//2017-01-24 tnl
			DeviceFailAlarm_SD_Clear(PAU_WLTE21_S_INX);	//2017-03-08
			
/*
			g_SysSts->AmpSts.DL_SW_Step_WLte21 = DL_SW_DEVICE_FAIL_CHECK;	

			DpdFbBufferClear(PAU_WLTE21_S_INDEX, FALSE);
			DpdErrBufferClear(PAU_WLTE21_S_INDEX);

			DpdFbAlarmSet(PAU_WLTE21_S_INDEX, NORMAL);
			DpdErrAlarmSet(PAU_WLTE21_S_INDEX, NORMAL);

			g_SysSts->AmpSts.DpdFbAlarmStep[PAU_WLTE21_S_INDEX] = DPD_INIT_CHECK;
			g_SysSts->AmpSts.DpdErrAlarmStep[PAU_WLTE21_S_INDEX] = DPD_INIT_CHECK;
			
			sys_sleep(300);
			
			g_IRoSts->AddOnRoAlm.DpdMdlAlm_WLte21_S = NORMAL;
			
			g_OduCtrl->Lte21FwdPathSel = NORMAL;
			g_OduCtrl->FAAlocation_3G = ReadEEprom(Bp_FAAlocation_3G);
			if ((g_IRoSts->BandSelect_Lte21 == LTE21_BANDSEL_10M_L) || (g_IRoSts->BandSelect_Lte21 == LTE21_BANDSEL_10M_R))
			{
				//x
			}
			else
			{
				if ((g_OduCtrl->FAAlocation_3G == FA3G_LOC_4FA_SISO) || (g_OduCtrl->FAAlocation_3G == FA3G_LOC_4FA_MIMO))
				{
					// x
				}
				else g_OduCtrl->FAAlocation_3G = FA3G_LOC_4FA_SISO;
			}

			
			g_OduCtrl->WcdmaRvsPathSel = NORMAL;
			g_OduCtrl->DPDReset_Lte21_S = SET;
			
			g_OduCtrl->Flag.Lte21FwdPathSel = SET;
			g_OduCtrl->Flag.WcdmaRvsPathSel = SET;
			g_OduCtrl->Flag.FAAlocation_3G = SET;
			g_OduCtrl->Flag.DPDReset_Lte21_S = SET;
			
			g_SysSts->AmpSts.CurrDeviceAlarm_WLte21 = 0xFF;
			g_SysSts->AmpSts.DL_SW_Cnt_WLte21 = 0;	
			


			g_SysSts->AmpSts.UL_SW_Step_WLte21 = UL_SW_DEVICE_FAIL_CHECK;		
			g_SysSts->AmpSts.CurrRvsAmp_WLte21 = 0xFF;
			g_SysSts->AmpSts.UL_SW_Cnt_WLte21 = 0;		
 */

			rval = TRUE;			
		}
		break;

		case Aid_FwdAmpReset_WLte21_M:
		{
			Sts->FwdAmpOnOff_WLte21_M = ENABLE;
		
			WriteEEprom(Bp_FwdAmpOnOff_WLte21_M, ENABLE);		//2013-11-18 Reset Last Backup ON
			g_PauCtrl[PAU_WLTE21_M_INX].Amp_Ctrl.Flag.AmpReset = SET;

			AmpResetBufferClear(PAU_WLTE21_M_INX);	//2016-08-29
			LocalAlarm_SD_Clear(PAU_WLTE21_M_INX);	//2017-01-24 tnl
			DeviceFailAlarm_SD_Clear(PAU_WLTE21_M_INX);	//2017-03-08
			
			rval = TRUE;			
		}
		break;

		case Aid_FwdAmpReset_Lte26_S:
		{
			g_SysSts->AmpSts.DL_SW_SisoAmpOffCnt_Lte26 = 0;
			Sts->FwdAmpOnOff_Lte26_S = ENABLE;
		
			WriteEEprom(Bp_FwdAmpOnOff_Lte26_S, ENABLE);		//2013-11-18 Reset Last Backup ON
			g_PauCtrl[PAU_LTE26_S_INX].Amp_Ctrl.Flag.AmpReset = SET;

			AmpResetBufferClear(PAU_LTE26_S_INX);	//2016-08-29	
			LocalAlarm_SD_Clear(PAU_LTE26_S_INX);	//2017-01-24 tnl
			DeviceFailAlarm_SD_Clear(PAU_LTE26_S_INX);	//2017-03-08
			
			rval = TRUE;			
		}
		break;
		//2016-07-26
		case Aid_FwdAmpReset_Lte26_M:
		{
			Sts->FwdAmpOnOff_Lte26_M = ENABLE;
			WriteEEprom(Bp_FwdAmpOnOff_Lte26_M, ENABLE);		//2013-11-18 Reset Last Backup ON
			g_PauCtrl[PAU_LTE26_M_INX].Amp_Ctrl.Flag.AmpReset = SET;

			AmpResetBufferClear(PAU_LTE26_M_INX);	//2016-08-29	
			LocalAlarm_SD_Clear(PAU_LTE26_M_INX);	//2017-01-24 tnl
			DeviceFailAlarm_SD_Clear(PAU_LTE26_M_INX);	//2017-03-08
			rval = TRUE;			
		}
		break;


		case Aid_FwdAmpOnOff_WLte21_S:
		{
			if (nPtr == NULL) goto FwdAmpOnOff_WLte21_S;
			if (nPtr->WRCSRecv.BodyFrame[0].Command == PldCtrlQue)		//2015-09-15
			{
				Sts->FwdAmpOnOff_WLte21_S = AID_Value[0];
				g_PauCtrl[PAU_WLTE21_S_INX].Amp_Ctrl.FwdAmpOnOff = AID_Value[0];
				g_PauCtrl[PAU_WLTE21_S_INX].Amp_Ctrl.Flag.FwdAmpOnOff = AmpUseFlagReturnFunc(PAU_WLTE21_S_INX);
				CellSleepModeBufferClear(PAU_WLTE21_S_INX);		//2020-06-05 20pncr
				WriteEEprom(Bp_FwdAmpOnOff_WLte21_S, AID_Value[0]);
				LocalAlarm_SD_Clear(PAU_WLTE21_S_INX);	//2017-01-24 tnl
				DeviceFailAlarm_SD_Clear(PAU_WLTE21_S_INX);	//2017-03-08
			}
			else
			{
FwdAmpOnOff_WLte21_S:
				if (Get_EsgModeSts(PAU_WLTE21_S_INX) == TRUE)	//2025 pncr 26-01-07	if ((Get_AmpStandbyModeStep() != AMP_STANDBY_MODE_INIT_CHECK) && (Sts->AmpStandbyModePath.PAU_LTE21_S == ENABLE))	//2020-04-16 20pncr		if ((g_SysSts->AmpSts.AmdStandbyModeStep != AMP_STANDBY_MODE_INIT_CHECK) && (Sts->AmpStandbyModePath.PAU_LTE21_S == ENABLE))
				{
					//
				}
				else
				{
					if(Get_LocalAlarm_SD(PAU_WLTE21_S_INX) != TRUE)	//2017-03-08
					{
						Sts->FwdAmpOnOff_WLte21_S = AID_Value[0];
						g_PauCtrl[PAU_WLTE21_S_INX].Amp_Ctrl.FwdAmpOnOff = AID_Value[0];
						g_PauCtrl[PAU_WLTE21_S_INX].Amp_Ctrl.Flag.FwdAmpOnOff = AmpUseFlagReturnFunc(PAU_WLTE21_S_INX);
						CellSleepModeBufferClear(PAU_WLTE21_S_INX);		//2020-06-05 20pncr
						WriteEEprom(Bp_FwdAmpOnOff_WLte21_S, AID_Value[0]);

						AmpOnOffBufferClear(PAU_WLTE21_S_INX, AID_Value[0]);
						LocalAlarm_SD_Clear(PAU_WLTE21_S_INX);	//2017-01-24 tnl
						DeviceFailAlarm_SD_Clear(PAU_WLTE21_S_INX);	//2017-03-08
					}
					
				}
			}	

		
/*	
			if (nPtr->WRCSRecv.BodyFrame[0].Command == PldCtrlQue)		//2015-09-15
			{
				g_SysSts->AmpSts.DL_SW_SisoAmpOffCnt_WLte21	= 0;		
				g_SysSts->CwSts.CWOnOffFlag[CW_RVS_3G_M] = TRUE;
				g_PauCtrl[PAU_WLTE21_S_INDEX].Amp_Ctrl.FwdAmpOnOff = AID_Value[0];
				g_PauCtrl[PAU_WLTE21_S_INDEX].Amp_Ctrl.Flag.FwdAmpOnOff = AmpUseFlagReturnFunc(PAU_WLTE21_S_INDEX);
				
				if(AID_Value[0] == ENABLE)
				{
					Sts->AddOnRoAlm.FwdAmpHighTempFail_WLte21_S = NORMAL;
					Sts->AddOnRoAlm.FwdAmpOvrPwrFail_WLte21_S = NORMAL;
					Sts->AddOnRoAlm.FwdAmpVSWRFail_WLte21_S = NORMAL;
				}
					
				Sts->FwdAmpOnOff_WLte21_S = AID_Value[0];
				WriteEEprom(Bp_FwdAmpOnOff_WLte21_S, AID_Value[0]);
				
				if (AID_Value[0] == DISABLE ) 
				{
					g_SysSts->AmpSts.BattExtAmpOnOffBp[PAU_WLTE21_S_INDEX] = DISABLE;
					g_SysSts->AmpSts.AmdStandbyAmpOnOffBp[PAU_WLTE21_S_INDEX] = DISABLE;
				}
				DigitalBD_SD_Clear();
				PauAutoOffBufferClear(PAU_AUTO_INDEX_WLTE21, TRUE);	//Siso
			}
			else
			{
				if ((g_SysSts->AmpSts.AmdStandbyModeStep != AMP_STANDBY_MODE_INIT_CHECK) && (Sts->AmpStandbyModePath.PAU_LTE21_S == ENABLE))
				{
					//
				}
				else
				{
					g_SysSts->AmpSts.DL_SW_SisoAmpOffCnt_WLte21	= 0;		
				
					g_PauCtrl[PAU_WLTE21_S_INDEX].Amp_Ctrl.FwdAmpOnOff = AID_Value[0];
					g_PauCtrl[PAU_WLTE21_S_INDEX].Amp_Ctrl.Flag.FwdAmpOnOff = AmpUseFlagReturnFunc(PAU_WLTE21_S_INDEX);
					
					if(AID_Value[0] == ENABLE)
					{
						Sts->AddOnRoAlm.FwdAmpHighTempFail_WLte21_S = NORMAL;
						Sts->AddOnRoAlm.FwdAmpOvrPwrFail_WLte21_S = NORMAL;
						Sts->AddOnRoAlm.FwdAmpVSWRFail_WLte21_S = NORMAL;
					}
						
					Sts->FwdAmpOnOff_WLte21_S = AID_Value[0];
					WriteEEprom(Bp_FwdAmpOnOff_WLte21_S, AID_Value[0]);
					
					if (AID_Value[0] == DISABLE ) 
					{
						g_SysSts->AmpSts.BattExtAmpOnOffBp[PAU_WLTE21_S_INDEX] = DISABLE;
						g_SysSts->AmpSts.AmdStandbyAmpOnOffBp[PAU_WLTE21_S_INDEX] = DISABLE;
					}
					DigitalBD_SD_Clear();
					PauAutoOffBufferClear(PAU_AUTO_INDEX_WLTE21, TRUE);	//Siso
				}
			}	
*/

			rval = TRUE;		
		}
		break;

		case Aid_FwdAmpOnOff_WLte21_M:
		{
#ifdef NEVER
			Sts->FwdAmpOnOff_WLte21_M = AID_Value[0];
			g_PauCtrl[PAU_WLTE21_M_INX].Amp_Ctrl.FwdAmpOnOff = AID_Value[0];
			g_PauCtrl[PAU_WLTE21_M_INX].Amp_Ctrl.Flag.FwdAmpOnOff = AmpUseFlagReturnFunc(PAU_WLTE21_M_INX);
			WriteEEprom(Bp_FwdAmpOnOff_WLte21_M, AID_Value[0]);
#endif /* NEVER */

			if (nPtr == NULL) goto FwdAmpOnOff_WLte21_M;
			if (nPtr->WRCSRecv.BodyFrame[0].Command == PldCtrlQue)		//2015-09-15
			{
				Sts->FwdAmpOnOff_WLte21_M = AID_Value[0];
				g_PauCtrl[PAU_WLTE21_M_INX].Amp_Ctrl.FwdAmpOnOff = AID_Value[0];
				g_PauCtrl[PAU_WLTE21_M_INX].Amp_Ctrl.Flag.FwdAmpOnOff = AmpUseFlagReturnFunc(PAU_WLTE21_M_INX);
				CellSleepModeBufferClear(PAU_WLTE21_M_INX);		//2020-06-05 20pncr
				WriteEEprom(Bp_FwdAmpOnOff_WLte21_M, AID_Value[0]);
				LocalAlarm_SD_Clear(PAU_WLTE21_M_INX);	//2017-01-24 tnl
				DeviceFailAlarm_SD_Clear(PAU_WLTE21_M_INX);	//2017-03-08
				
			}
			else
			{
FwdAmpOnOff_WLte21_M:
				if (Get_EsgModeSts(PAU_WLTE21_M_INX) == TRUE)	//2025 pncr 26-01-07	if ((Get_AmpStandbyModeStep() != AMP_STANDBY_MODE_INIT_CHECK) && (Sts->AmpStandbyModePath.PAU_LTE21_M == ENABLE))	//2020-04-16 20pncr		if ((g_SysSts->AmpSts.AmdStandbyModeStep != AMP_STANDBY_MODE_INIT_CHECK) && (Sts->AmpStandbyModePath.PAU_LTE21_M == ENABLE))
				{
					//
				}
				else
				{
					Sts->FwdAmpOnOff_WLte21_M = AID_Value[0];
					g_PauCtrl[PAU_WLTE21_M_INX].Amp_Ctrl.FwdAmpOnOff = AID_Value[0];
					g_PauCtrl[PAU_WLTE21_M_INX].Amp_Ctrl.Flag.FwdAmpOnOff = AmpUseFlagReturnFunc(PAU_WLTE21_M_INX);
					CellSleepModeBufferClear(PAU_WLTE21_M_INX);		//2020-06-05 20pncr
					WriteEEprom(Bp_FwdAmpOnOff_WLte21_M, AID_Value[0]);

					AmpOnOffBufferClear(PAU_WLTE21_M_INX, AID_Value[0]);
					LocalAlarm_SD_Clear(PAU_WLTE21_M_INX);	//2017-01-24 tnl
					DeviceFailAlarm_SD_Clear(PAU_WLTE21_M_INX);	//2017-03-08
				}
			}	

			
/*
			if (nPtr->WRCSRecv.BodyFrame[0].Command == PldCtrlQue)		//2015-09-15
			{
				g_PauCtrl[PAU_WLTE21_M_INDEX].Amp_Ctrl.FwdAmpOnOff = AID_Value[0];
				g_PauCtrl[PAU_WLTE21_M_INDEX].Amp_Ctrl.Flag.FwdAmpOnOff = AmpUseFlagReturnFunc(PAU_WLTE21_M_INDEX);

				fw_dbgf( D_TH_CK, VT_GREEN "inx[%d] FwdAmpOnOff[%d] Flag[%d]\n" VT_END,PAU_WLTE21_M_INDEX, g_PauCtrl[PAU_WLTE21_M_INDEX].Amp_Ctrl.FwdAmpOnOff, g_PauCtrl[PAU_WLTE21_M_INDEX].Amp_Ctrl.Flag.FwdAmpOnOff);
				
				if(AID_Value[0] == ENABLE)
				{
					Sts->AddOnRoAlm.FwdAmpHighTempFail_WLte21_M = NORMAL;
					Sts->AddOnRoAlm.FwdAmpOvrPwrFail_WLte21_M = NORMAL;
					Sts->AddOnRoAlm.FwdAmpVSWRFail_WLte21_M = NORMAL;
				}
					
				Sts->FwdAmpOnOff_WLte21_M = AID_Value[0];
				WriteEEprom(Bp_FwdAmpOnOff_WLte21_M, AID_Value[0]);
				
				if (AID_Value[0] == DISABLE ) 
				{
					g_SysSts->AmpSts.BattExtAmpOnOffBp[PAU_WLTE21_M_INDEX] = DISABLE;
					g_SysSts->AmpSts.AmdStandbyAmpOnOffBp[PAU_WLTE21_M_INDEX] = DISABLE;
				}
				DigitalBD_SD_Clear();
				PauAutoOffBufferClear(PAU_AUTO_INDEX_WLTE21, FALSE);	//Mimo
			}
			else
			{
				if ((g_SysSts->AmpSts.AmdStandbyModeStep != AMP_STANDBY_MODE_INIT_CHECK) && (Sts->AmpStandbyModePath.PAU_LTE_21_M == ENABLE))
				{
					//No Control
				}
				else
				{
					g_PauCtrl[PAU_WLTE21_M_INDEX].Amp_Ctrl.FwdAmpOnOff = AID_Value[0];
					g_PauCtrl[PAU_WLTE21_M_INDEX].Amp_Ctrl.Flag.FwdAmpOnOff = AmpUseFlagReturnFunc(PAU_WLTE21_M_INDEX);

					fw_dbgf( D_TH_CK, VT_GREEN "inx[%d] FwdAmpOnOff[%d] Flag[%d]\n" VT_END,PAU_WLTE21_M_INDEX, g_PauCtrl[PAU_WLTE21_M_INDEX].Amp_Ctrl.FwdAmpOnOff, g_PauCtrl[PAU_WLTE21_M_INDEX].Amp_Ctrl.Flag.FwdAmpOnOff);
					
					if(AID_Value[0] == ENABLE)
					{
						Sts->AddOnRoAlm.FwdAmpHighTempFail_WLte21_M = NORMAL;
						Sts->AddOnRoAlm.FwdAmpOvrPwrFail_WLte21_M = NORMAL;
						Sts->AddOnRoAlm.FwdAmpVSWRFail_WLte21_M = NORMAL;
					}
						
					Sts->FwdAmpOnOff_WLte21_M = AID_Value[0];
					WriteEEprom(Bp_FwdAmpOnOff_WLte21_M, AID_Value[0]);
					
					if (AID_Value[0] == DISABLE ) 
					{
						g_SysSts->AmpSts.BattExtAmpOnOffBp[PAU_WLTE21_M_INDEX] = DISABLE;
						g_SysSts->AmpSts.AmdStandbyAmpOnOffBp[PAU_WLTE21_M_INDEX] = DISABLE;
					}
					DigitalBD_SD_Clear();
					PauAutoOffBufferClear(PAU_AUTO_INDEX_WLTE21, FALSE);	//Mimo
				}
			}	
 */

			rval = TRUE;		
		}		
		
		break;

		case Aid_FwdAmpOnOff_Lte26_S:
		{	
			if (nPtr == NULL) goto FwdAmpOnOff_Lte26_S;
			if (nPtr->WRCSRecv.BodyFrame[0].Command == PldCtrlQue)		//2015-09-15
			{
				Sts->FwdAmpOnOff_Lte26_S = AID_Value[0];
				g_PauCtrl[PAU_LTE26_S_INX].Amp_Ctrl.FwdAmpOnOff = AID_Value[0];
				g_PauCtrl[PAU_LTE26_S_INX].Amp_Ctrl.Flag.FwdAmpOnOff = AmpUseFlagReturnFunc(PAU_LTE26_S_INX);
				CellSleepModeBufferClear(PAU_LTE26_S_INX);		//2020-06-05 20pncr
				WriteEEprom(Bp_FwdAmpOnOff_Lte26_S, AID_Value[0]);
				LocalAlarm_SD_Clear(PAU_LTE26_S_INX);	//2017-01-24 tnl
				DeviceFailAlarm_SD_Clear(PAU_LTE26_S_INX);	//2017-03-08
				
			}
			else
			{
FwdAmpOnOff_Lte26_S:
				if ((Get_AmpStandbyModeStep() != AMP_STANDBY_MODE_INIT_CHECK) && (Sts->AmpStandbyModePath.PAU_LTE26_S == ENABLE))	//2020-04-16 20pncr		if ((g_SysSts->AmpSts.AmdStandbyModeStep != AMP_STANDBY_MODE_INIT_CHECK) && (Sts->AmpStandbyModePath.PAU_LTE26_S == ENABLE))
				{
					//
				}
				else
				{
					if ( (Get_LocalAlarm_SD(PAU_LTE26_S_INX) != TRUE) && (Get_EsgModeSts(PAU_LTE26_S_INX) != TRUE) )		//2025 pncr 26-01-07	if(Get_LocalAlarm_SD(PAU_LTE26_S_INX) != TRUE)	//2017-03-08
					{
						Sts->FwdAmpOnOff_Lte26_S = AID_Value[0];
						g_PauCtrl[PAU_LTE26_S_INX].Amp_Ctrl.FwdAmpOnOff = AID_Value[0];
						g_PauCtrl[PAU_LTE26_S_INX].Amp_Ctrl.Flag.FwdAmpOnOff = AmpUseFlagReturnFunc(PAU_LTE26_S_INX);
						CellSleepModeBufferClear(PAU_LTE26_S_INX);		//2020-06-05 20pncr
						WriteEEprom(Bp_FwdAmpOnOff_Lte26_S, AID_Value[0]);

						AmpOnOffBufferClear(PAU_LTE26_S_INX, AID_Value[0]);
						LocalAlarm_SD_Clear(PAU_LTE26_S_INX);	//2017-01-24 tnl
						DeviceFailAlarm_SD_Clear(PAU_LTE26_S_INX);	//2017-03-08
					}
					
				}
			}				
/*
			if (nPtr->WRCSRecv.BodyFrame[0].Command == PldCtrlQue)		//2015-09-15
			{
				g_SysSts->AmpSts.DL_SW_SisoAmpOffCnt_Lte4th = 0;		
			
				g_PauCtrl[PAU_LTE4TH_S_INDEX].Amp_Ctrl.FwdAmpOnOff = AID_Value[0];
				g_PauCtrl[PAU_LTE4TH_S_INDEX].Amp_Ctrl.Flag.FwdAmpOnOff = AmpUseFlagReturnFunc(PAU_LTE4TH_S_INDEX);
				
				if(AID_Value[0] == ENABLE)
				{
					Sts->AddOnRoAlm.FwdAmpHighTempFail_Lte4th_S = NORMAL;
					Sts->AddOnRoAlm.FwdAmpOvrPwrFail_Lte4th_S = NORMAL;
					Sts->AddOnRoAlm.FwdAmpVSWRFail_Lte4th_S = NORMAL;
				}
					
				Sts->FwdAmpOnOff_Lte4th_S = AID_Value[0];
				WriteEEprom(Bp_FwdAmpOnOff_Lte4th_S, AID_Value[0]);
				
				if (AID_Value[0] == DISABLE ) 
				{
					g_SysSts->AmpSts.BattExtAmpOnOffBp[PAU_LTE4TH_S_INDEX] = DISABLE;
					g_SysSts->AmpSts.AmdStandbyAmpOnOffBp[PAU_LTE4TH_S_INDEX] = DISABLE;
				}
				DigitalBD_SD_Clear();
				PauAutoOffBufferClear(PAU_AUTO_INDEX_LTE4TH, TRUE);	//Siso
			}
			else
			{
				if ((g_SysSts->AmpSts.AmdStandbyModeStep != AMP_STANDBY_MODE_INIT_CHECK) && (Sts->AmpStandbyModePath.PAU_4th_S == ENABLE))
				{
					//No Control
				}
				else
				{
					g_SysSts->AmpSts.DL_SW_SisoAmpOffCnt_Lte4th = 0;		
					g_PauCtrl[PAU_LTE4TH_S_INDEX].Amp_Ctrl.FwdAmpOnOff = AID_Value[0];
					g_PauCtrl[PAU_LTE4TH_S_INDEX].Amp_Ctrl.Flag.FwdAmpOnOff = AmpUseFlagReturnFunc(PAU_LTE4TH_S_INDEX);
					
					if(AID_Value[0] == ENABLE)
					{
						Sts->AddOnRoAlm.FwdAmpHighTempFail_Lte4th_S = NORMAL;
						Sts->AddOnRoAlm.FwdAmpOvrPwrFail_Lte4th_S = NORMAL;
						Sts->AddOnRoAlm.FwdAmpVSWRFail_Lte4th_S = NORMAL;
					}
						
					Sts->FwdAmpOnOff_Lte4th_S = AID_Value[0];
					WriteEEprom(Bp_FwdAmpOnOff_Lte4th_S, AID_Value[0]);
					
					if (AID_Value[0] == DISABLE ) 
					{
						g_SysSts->AmpSts.BattExtAmpOnOffBp[PAU_LTE4TH_S_INDEX] = DISABLE;
						g_SysSts->AmpSts.AmdStandbyAmpOnOffBp[PAU_LTE4TH_S_INDEX] = DISABLE;
					}
					DigitalBD_SD_Clear();
					PauAutoOffBufferClear(PAU_AUTO_INDEX_LTE4TH, TRUE);	//Siso
				}
			}			
 */
			rval = TRUE;		
		}
		break;
		//2016-07-20
		case Aid_FwdAmpOnOff_Lte26_M:
		{
			if (nPtr == NULL) goto FwdAmpOnOff_Lte26_M;
			if (nPtr->WRCSRecv.BodyFrame[0].Command == PldCtrlQue)		//2015-09-15
			{
				Sts->FwdAmpOnOff_Lte26_M = AID_Value[0];
				g_PauCtrl[PAU_LTE26_M_INX].Amp_Ctrl.FwdAmpOnOff = AID_Value[0];
				g_PauCtrl[PAU_LTE26_M_INX].Amp_Ctrl.Flag.FwdAmpOnOff = AmpUseFlagReturnFunc(PAU_LTE26_M_INX);
				CellSleepModeBufferClear(PAU_LTE26_M_INX);		//2020-06-05 20pncr
				WriteEEprom(Bp_FwdAmpOnOff_Lte26_M, AID_Value[0]);
				LocalAlarm_SD_Clear(PAU_LTE26_M_INX);	//2017-01-24 tnl
				DeviceFailAlarm_SD_Clear(PAU_LTE26_M_INX);	//2017-03-08
				

			}
			else
			{
FwdAmpOnOff_Lte26_M:	
				if ((Get_AmpStandbyModeStep() != AMP_STANDBY_MODE_INIT_CHECK) && (Sts->AmpStandbyModePath.PAU_LTE26_M == ENABLE))	//2020-04-16 20pncr		if ((g_SysSts->AmpSts.AmdStandbyModeStep != AMP_STANDBY_MODE_INIT_CHECK) && (Sts->AmpStandbyModePath.PAU_LTE26_M == ENABLE))
				{
					//
				}
				else
				{
					if ( (Get_LocalAlarm_SD(PAU_LTE26_M_INX) != TRUE) && (Get_EsgModeSts(PAU_LTE26_M_INX) != TRUE) )		//2025 pncr 26-01-07	if(Get_LocalAlarm_SD(PAU_LTE26_M_INX) != TRUE)	//2017-03-08
					{
						Sts->FwdAmpOnOff_Lte26_M = AID_Value[0];
						g_PauCtrl[PAU_LTE26_M_INX].Amp_Ctrl.FwdAmpOnOff = AID_Value[0];
						g_PauCtrl[PAU_LTE26_M_INX].Amp_Ctrl.Flag.FwdAmpOnOff = AmpUseFlagReturnFunc(PAU_LTE26_M_INX);
						CellSleepModeBufferClear(PAU_LTE26_M_INX);		//2020-06-05 20pncr
						WriteEEprom(Bp_FwdAmpOnOff_Lte26_M, AID_Value[0]);

						AmpOnOffBufferClear(PAU_LTE26_M_INX, AID_Value[0]);
						LocalAlarm_SD_Clear(PAU_LTE26_M_INX);	//2017-01-24 tnl
						DeviceFailAlarm_SD_Clear(PAU_LTE26_M_INX);	//2017-03-08
					}
					
				}
			}		

/*
			if (nPtr->WRCSRecv.BodyFrame[0].Command == PldCtrlQue)		//2015-09-15
			{
				g_PauCtrl[PAU_LTE4TH_M_INDEX].Amp_Ctrl.FwdAmpOnOff = AID_Value[0];
				g_PauCtrl[PAU_LTE4TH_M_INDEX].Amp_Ctrl.Flag.FwdAmpOnOff = AmpUseFlagReturnFunc(PAU_LTE4TH_M_INDEX);
				
				if(AID_Value[0] == ENABLE)
				{
					Sts->AddOnRoAlm.FwdAmpHighTempFail_Lte4th_M = NORMAL;
					Sts->AddOnRoAlm.FwdAmpOvrPwrFail_Lte4th_M = NORMAL;
					Sts->AddOnRoAlm.FwdAmpVSWRFail_Lte4th_M = NORMAL;
				}
					
				Sts->FwdAmpOnOff_Lte4th_M = AID_Value[0];
				WriteEEprom(Bp_FwdAmpOnOff_Lte4th_M, AID_Value[0]);
				
				if (AID_Value[0] == DISABLE ) 
				{
					g_SysSts->AmpSts.BattExtAmpOnOffBp[PAU_LTE4TH_M_INDEX] = DISABLE;
					g_SysSts->AmpSts.AmdStandbyAmpOnOffBp[PAU_LTE4TH_M_INDEX] = DISABLE;
				}
				DigitalBD_SD_Clear();
				PauAutoOffBufferClear(PAU_AUTO_INDEX_LTE4TH, FALSE);	//Mimo
			}
			else
			{
				if ((g_SysSts->AmpSts.AmdStandbyModeStep != AMP_STANDBY_MODE_INIT_CHECK) && (Sts->AmpStandbyModePath.PAU_4th_M == ENABLE))
				{
					//No Control
				}
				else
				{
					g_PauCtrl[PAU_LTE4TH_M_INDEX].Amp_Ctrl.FwdAmpOnOff = AID_Value[0];
					g_PauCtrl[PAU_LTE4TH_M_INDEX].Amp_Ctrl.Flag.FwdAmpOnOff = AmpUseFlagReturnFunc(PAU_LTE4TH_M_INDEX);
					
					if(AID_Value[0] == ENABLE)
					{
						Sts->AddOnRoAlm.FwdAmpHighTempFail_Lte4th_M = NORMAL;
						Sts->AddOnRoAlm.FwdAmpOvrPwrFail_Lte4th_M = NORMAL;
						Sts->AddOnRoAlm.FwdAmpVSWRFail_Lte4th_M = NORMAL;
					}
						
					Sts->FwdAmpOnOff_Lte26_M = AID_Value[0];
					WriteEEprom(Bp_FwdAmpOnOff_Lte26_M, AID_Value[0]);
					
					if (AID_Value[0] == DISABLE ) 
					{
						g_SysSts->AmpSts.BattExtAmpOnOffBp[PAU_LTE4TH_M_INDEX] = DISABLE;
						g_SysSts->AmpSts.AmdStandbyAmpOnOffBp[PAU_LTE4TH_M_INDEX] = DISABLE;
					}
					DigitalBD_SD_Clear();
					PauAutoOffBufferClear(PAU_AUTO_INDEX_LTE4TH, FALSE);	//Mimo
				}
			}		
*/

		


			rval = TRUE;		
		}
		break;

		case Aid_DelaySet_Lte18:
		{
			g_SysSts->DelaySts.DelaySetAutoCnt[PAU_LTE18_S_INX] = 0;
			g_SysSts->DelaySts.DelaySetAutoLmt = DELAY_SET_AUTO_CTRL_CNT;
		
			memcpy((INT8U *)&Sts->DelaySet_Lte18[0], (INT8U *)AID_Value, 2);
			for(i = 0; i < 2; i++) WriteEEprom(Bp_DelaySet_Lte18 + i, AID_Value[i]);
			
			g_SysSts->DelaySts.RoDelaySetFlag = TRUE;
			BitSet(g_SysSts->DelaySts.DelaySet_Path, _Lte18_S_Delay);
			if (Sts->Lte18MimoUse == _USE) BitSet(g_SysSts->DelaySts.DelaySet_Path, _Lte18_M_Delay);
			rval = TRUE;
		}
		break;		


		case Aid_DelaySet_Lte21:
		{
			g_SysSts->DelaySts.DelaySetAutoCnt[PAU_WLTE21_S_INX] = 0;
			g_SysSts->DelaySts.DelaySetAutoLmt = DELAY_SET_AUTO_CTRL_CNT;
		
			memcpy((INT8U *)&Sts->DelaySet_Lte21[0], (INT8U *)AID_Value, 2);
			for(i = 0; i < 2; i++) WriteEEprom(Bp_DelaySet_Lte21 + i, AID_Value[i]);
			
			g_SysSts->DelaySts.RoDelaySetFlag = TRUE;
			BitSet(g_SysSts->DelaySts.DelaySet_Path, _Lte21_S_Delay);
			if (Sts->Lte21MimoUse == _USE) BitSet(g_SysSts->DelaySts.DelaySet_Path, _Lte21_M_Delay);
			rval = TRUE;
		}
		break;	

		case Aid_DelaySet_Lte26:
		{
			g_SysSts->DelaySts.DelaySetAutoCnt[PAU_LTE26_S_INX] = 0;
			g_SysSts->DelaySts.DelaySetAutoLmt = DELAY_SET_AUTO_CTRL_CNT;
		
			memcpy((INT8U *)&Sts->DelaySet_Lte26[0], (INT8U *)AID_Value, 2);
			for(i = 0; i < 2; i++) WriteEEprom(Bp_DelaySet_Lte26 + i, AID_Value[i]);

			g_SysSts->DelaySts.RoDelaySetFlag = TRUE;
			BitSet(g_SysSts->DelaySts.DelaySet_Path, _Lte26_S_Delay);
			if (Sts->Lte26MimoUse == _USE) BitSet(g_SysSts->DelaySts.DelaySet_Path, _Lte26_M_Delay); 
			rval = TRUE;
		}
		break;	

		case Aid_DrvRvsAmpOnOff_WLte21_S:
			if ( (Get_LocalAlarm_SD(PAU_WLTE21_S_INX) != TRUE) && (Get_EsgModeSts(PAU_WLTE21_S_INX) != TRUE) ) 	//2025 pncr 26-01-07			if(Get_LocalAlarm_SD(PAU_WLTE21_S_INX) != TRUE)	//2017-03-08
			{
				WriteEEprom(Bp_DrvRvsAmpOnOff_WLte21_S, AID_Value[0]);		//2016-05-30	RVS AmpStandby
				g_PauCtrl[PAU_WLTE21_S_INX].Amp_TRxPath.Rx0PathEn = AID_Value[0];
				g_PauCtrl[PAU_WLTE21_S_INX].Amp_TRxPath.Flag.Rx0PathEn = AmpUseFlagReturnFunc(PAU_WLTE21_S_INX);
				LocalAlarm_SD_Clear(PAU_WLTE21_S_INX);		//2017-03-08
			}
			rval = TRUE;	
		break;
	
		case Aid_DrvRvsAmpOnOff_WLte21_M:
			if (Get_EsgModeSts(PAU_WLTE21_M_INX) != TRUE)		//2025 pncr 26-01-07		
			{
				WriteEEprom(Bp_DrvRvsAmpOnOff_WLte21_M, AID_Value[0]);		//2016-05-30	RVS AmpStandby
#if 0
				Sts->CurrDrvRvsAmpOnOff_3G = AID_Value[0];
				WriteEEprom(Bp_DrvRvsAmpOnOff_3G, AID_Value[0]);
#endif
				g_PauCtrl[PAU_WLTE21_M_INX].Amp_TRxPath.Rx0PathEn = AID_Value[0];
				g_PauCtrl[PAU_WLTE21_M_INX].Amp_TRxPath.Flag.Rx0PathEn = AmpUseFlagReturnFunc(PAU_WLTE21_M_INX);
			}
			rval = TRUE;	
		break;
		
		case Aid_DrvRvsAmpOnOff_Lte26_20M_S:
			if ( (Get_LocalAlarm_SD(PAU_LTE26_S_INX) != TRUE) && (Get_EsgModeSts(PAU_LTE26_S_INX) != TRUE) ) 			//2025 pncr 26-01-07			if(Get_LocalAlarm_SD(PAU_LTE26_S_INX) != TRUE)	//2017-03-08
			{
		
				WriteEEprom(Bp_DrvRvsAmpOnOff_Lte26_20M_S, AID_Value[0]);		//2016-05-30	RVS AmpStandby
#if 0
				Sts->CurrDrvRvsAmpOnOff_3G = AID_Value[0];
				WriteEEprom(Bp_DrvRvsAmpOnOff_3G, AID_Value[0]);
#endif
				g_PauCtrl[PAU_LTE26_S_INX].Amp_TRxPath.Rx0PathEn = AID_Value[0];
				g_PauCtrl[PAU_LTE26_S_INX].Amp_TRxPath.Flag.Rx0PathEn = AmpUseFlagReturnFunc(PAU_LTE26_S_INX);
				LocalAlarm_SD_Clear(PAU_LTE26_S_INX);		//2017-03-08
			}
			rval = TRUE;	
		break;

		case Aid_DrvRvsAmpOnOff_Lte26_20M_M:
			if ( (Get_LocalAlarm_SD(PAU_LTE26_M_INX) != TRUE) && (Get_EsgModeSts(PAU_LTE26_M_INX) != TRUE) ) 			//2025 pncr 26-01-07	if(Get_LocalAlarm_SD(PAU_LTE26_M_INX) != TRUE)	//2017-03-08
			{
				WriteEEprom(Bp_DrvRvsAmpOnOff_Lte26_20M_M, AID_Value[0]);		//2016-05-30	RVS AmpStandby
#if 0
				Sts->CurrDrvRvsAmpOnOff_3G = AID_Value[0];
				WriteEEprom(Bp_DrvRvsAmpOnOff_3G, AID_Value[0]);
#endif
				g_PauCtrl[PAU_LTE26_M_INX].Amp_TRxPath.Rx0PathEn = AID_Value[0];
				g_PauCtrl[PAU_LTE26_M_INX].Amp_TRxPath.Flag.Rx0PathEn = AmpUseFlagReturnFunc(PAU_LTE26_M_INX);
				LocalAlarm_SD_Clear(PAU_LTE26_M_INX);		//2017-03-08
			}
			rval = TRUE;	
		break;

		case Aid_DrvRvsAmpOnOff_Lte18_S:
			if (Get_EsgModeSts(PAU_LTE18_S_INX) != TRUE)		//2025 pncr 26-01-07	
			{
				WriteEEprom(Bp_DrvRvsAmpOnOff_Lte18_S, AID_Value[0]);		//2016-05-30	RVS AmpStandby
				g_PauCtrl[PAU_LTE18_S_INX].Amp_TRxPath.Rx0PathEn = AID_Value[0];
				g_PauCtrl[PAU_LTE18_S_INX].Amp_TRxPath.Flag.Rx0PathEn = AmpUseFlagReturnFunc(PAU_LTE18_S_INX);
				//fw_dbgfl( D_COM_CK, VT_YELLOW "LTE1.8GS Rx Amp %d Ctrl 2\n" VT_END, g_PauCtrl[PAU_LTE18_S_INX].Amp_TRxPath.Rx0PathEn);		//26-01 test
				
			}
			rval = TRUE;	
		break;
	
		case Aid_DrvRvsAmpOnOff_Lte18_M:
			if (Get_EsgModeSts(PAU_LTE18_M_INX) != TRUE)		//2025 pncr 26-01-07		
			{		
				WriteEEprom(Bp_DrvRvsAmpOnOff_Lte18_M, AID_Value[0]);		//2016-05-30	RVS AmpStandby
#if 0
				Sts->CurrDrvRvsAmpOnOff_3G = AID_Value[0];
				WriteEEprom(Bp_DrvRvsAmpOnOff_3G, AID_Value[0]);
#endif
				g_PauCtrl[PAU_LTE18_M_INX].Amp_TRxPath.Rx0PathEn = AID_Value[0];
				g_PauCtrl[PAU_LTE18_M_INX].Amp_TRxPath.Flag.Rx0PathEn = AmpUseFlagReturnFunc(PAU_LTE18_M_INX);
				//fw_dbgfl( D_COM_CK, VT_YELLOW "LTE1.8GM Rx Amp %d Ctrl 2\n" VT_END, g_PauCtrl[PAU_LTE18_M_INX].Amp_TRxPath.Rx0PathEn);		//26-01 test
			}
			rval = TRUE;	
		break;		
		case Aid_DrvRvsAmpOnOff_Lte26_10M_S:
			if ( (Get_LocalAlarm_SD(PAU_LTE26_S_INX) != TRUE) && (Get_EsgModeSts(PAU_LTE26_S_INX) != TRUE) ) 			//2025 pncr 26-01-07	if(Get_LocalAlarm_SD(PAU_LTE26_S_INX) != TRUE)	//2017-03-08
			{		
		
				WriteEEprom(Bp_DrvRvsAmpOnOff_Lte26_10M_S, AID_Value[0]);		//2016-05-30	RVS AmpStandby
#if 0
				Sts->CurrDrvRvsAmpOnOff_3G = AID_Value[0];
				WriteEEprom(Bp_DrvRvsAmpOnOff_3G, AID_Value[0]);
#endif
				g_PauCtrl[PAU_LTE26_S_INX].Amp_TRxPath.Rx1PathEn = AID_Value[0];
				g_PauCtrl[PAU_LTE26_S_INX].Amp_TRxPath.Flag.Rx1PathEn = AmpUseFlagReturnFunc(PAU_LTE26_S_INX);
				LocalAlarm_SD_Clear(PAU_LTE26_S_INX);		//2017-03-08
			}
			rval = TRUE;	
		break;

		case Aid_DrvRvsAmpOnOff_Lte26_10M_M:
			if ( (Get_LocalAlarm_SD(PAU_LTE26_M_INX) != TRUE) && (Get_EsgModeSts(PAU_LTE26_M_INX) != TRUE) ) 			//2025 pncr 26-01-07	if(Get_LocalAlarm_SD(PAU_LTE26_M_INX) != TRUE)	//2017-03-08
			{		
				WriteEEprom(Bp_DrvRvsAmpOnOff_Lte26_10M_M, AID_Value[0]);		//2016-05-30	RVS AmpStandby
#if 0
				Sts->CurrDrvRvsAmpOnOff_3G = AID_Value[0];
				WriteEEprom(Bp_DrvRvsAmpOnOff_3G, AID_Value[0]);
#endif
				g_PauCtrl[PAU_LTE26_M_INX].Amp_TRxPath.Rx1PathEn = AID_Value[0];
				g_PauCtrl[PAU_LTE26_M_INX].Amp_TRxPath.Flag.Rx1PathEn = AmpUseFlagReturnFunc(PAU_LTE26_M_INX);
				LocalAlarm_SD_Clear(PAU_LTE26_M_INX);		//2017-03-08
			}
			rval = TRUE;	
		break;



		case Aid_FwdOutUpperLmt_WLte21_S:
			FwdOutLmtMask((INT8U *)&AID_Value[0]);
			memcpy((INT8U *)&Sts->FwdOutUpperLmt_WLte21_S[0], (INT8U *)AID_Value, 2);
			for(i = 0; i < 2; i++) WriteEEprom(Bp_FwdOutUpperLmt_WLte21_S + i, AID_Value[i]);
			rval = TRUE;	
		break;

		case Aid_FwdOutLowerLmt_WLte21_S:
			FwdOutLmtMask((INT8U *)&AID_Value[0]);
			memcpy((INT8U *)&Sts->FwdOutLowerLmt_WLte21_S[0], (INT8U *)AID_Value, 2);
			for(i = 0; i < 2; i++) WriteEEprom(Bp_FwdOutLowerLmt_WLte21_S + i, AID_Value[i]);
			rval = TRUE;	
		break;

		case Aid_FwdOutAttn_WLte21_S:	
			AttnUserCtrlBufferClear(PAU_WLTE21_S_INX, AID_Value[0]);
			AttCtrlBackup(PAU_WLTE21_S_INX, AID_Value[0]);		//2018-11-05 WaveAmp issue Att
			rval = TRUE;
		break;
		
		case Aid_FwdOutUpperLmt_WLte21_M:
			FwdOutLmtMask((INT8U *)&AID_Value[0]);
			memcpy((INT8U *)&Sts->FwdOutUpperLmt_WLte21_M[0], (INT8U *)AID_Value, 2);
			for(i = 0; i < 2; i++) WriteEEprom(Bp_FwdOutUpperLmt_WLte21_M + i, AID_Value[i]);
			rval = TRUE;	
		break;

		case Aid_FwdOutLowerLmt_WLte21_M:
			FwdOutLmtMask((INT8U *)&AID_Value[0]);
			memcpy((INT8U *)&Sts->FwdOutLowerLmt_WLte21_M[0], (INT8U *)AID_Value, 2);
			for(i = 0; i < 2; i++) WriteEEprom(Bp_FwdOutLowerLmt_WLte21_M + i, AID_Value[i]);
			rval = TRUE;	
		break;

		case Aid_FwdOutAttn_WLte21_M:		//AMP Attn
			AttnUserCtrlBufferClear(PAU_WLTE21_M_INX, AID_Value[0]);
			AttCtrlBackup(PAU_WLTE21_M_INX, AID_Value[0]);		//2018-11-05 WaveAmp issue Att
			rval = TRUE;
		break;
		
		case Aid_FwdOutDtuAttn_Lte26_20M_S:		
			g_OduCtrl[DTU_SISO].FwdOutDtuAttn_Lte26_20M_S = AID_Value[0];
			g_OduCtrl[DTU_SISO].Flag.FwdOutDtuAttn_Lte26_20M_S = SET;
			rval = TRUE;
		break;
		case Aid_FwdOutDtuAttn_Lte26_20M_M:		
			g_OduCtrl[DTU_MIMO].FwdOutDtuAttn_Lte26_20M_M = AID_Value[0];
			g_OduCtrl[DTU_MIMO].Flag.FwdOutDtuAttn_Lte26_20M_M = SET;
			rval = TRUE;
		break;

		case Aid_FwdOutDtuAttn_Lte21_S:		
			g_OduCtrl[DTU_SISO].FwdOutDtuAttn_Lte21_S = AID_Value[0];
			g_OduCtrl[DTU_SISO].Flag.FwdOutDtuAttn_Lte21_S = SET;
			rval = TRUE;
		break;
		case Aid_FwdOutDtuAttn_Lte21_M:		
			g_OduCtrl[DTU_MIMO].FwdOutDtuAttn_Lte21_M = AID_Value[0];
			g_OduCtrl[DTU_MIMO].Flag.FwdOutDtuAttn_Lte21_M = SET;
			rval = TRUE;
		break;
		case Aid_FwdOutDtuAttn_3G_M:		
			g_OduCtrl[DTU_MIMO].FwdOutDtuAttn_3G_M = AID_Value[0];
			g_OduCtrl[DTU_MIMO].Flag.FwdOutDtuAttn_3G_M = SET;
			rval = TRUE;
		break;	

		case Aid_CWOnOff_Lte18_S:
			if (nPtr == NULL) return FALSE;
			CwOnOffUserCtrl(CW_RVS_LTE18_S, nPtr->WRCSRecv.BodyFrame[0].Command, AID_Value[0]);
			rval = TRUE;
		break;	
		case Aid_CWOnOff_Lte18_M:
			if (nPtr == NULL) return FALSE;
			CwOnOffUserCtrl(CW_RVS_LTE18_M, nPtr->WRCSRecv.BodyFrame[0].Command, AID_Value[0]);
			rval = TRUE;
		break;	
		case Aid_CWFreq_Lte18_S:
			for(i = 0; i < 4; i++)
			{
				Sts->CWFreq_Lte18_S[i] = AID_Value[i]; 
				g_PauCtrl[PAU_LTE18_S_INX].Amp_TRxPath.Cw0PllFreq[i] = AID_Value[i]; 
			}
			g_PauCtrl[PAU_LTE18_S_INX].Amp_TRxPath.Flag.Cw0PllFreq = AmpUseFlagReturnFunc(PAU_LTE18_S_INX);
			for(i = 0; i < 4; i++) WriteEEprom(Bp_CWFreq_Lte18_S + i, AID_Value[i]);
			rval = TRUE;
		break;	
		case Aid_CWFreq_Lte18_M:
			for(i = 0; i < 4; i++)
			{
				Sts->CWFreq_Lte18_M[i] = AID_Value[i]; 
				g_PauCtrl[PAU_LTE18_M_INX].Amp_TRxPath.Cw0PllFreq[i] = AID_Value[i]; 
			}
			g_PauCtrl[PAU_LTE18_M_INX].Amp_TRxPath.Flag.Cw0PllFreq = AmpUseFlagReturnFunc(PAU_LTE18_M_INX);
			for(i = 0; i < 4; i++) WriteEEprom(Bp_CWFreq_Lte18_M + i, AID_Value[i]);
			rval = TRUE;
		break;	

		case Aid_RvsMDLSelfTestCtrl:
		{
			if (g_SysSts->SelfSts.RvsSelfTestOnOff != ENABLE)
			{	
				g_SysSts->SelfSts.RvsSelfTestStep = RVS_SELF_TEST_NO_CHECK;
				g_SysSts->SelfSts.RvsSelfTestOnOff = ENABLE;
			}
			rval = TRUE;
		}
		break;

		case Aid_CWOnOff_Lte21_S:
			if (nPtr == NULL) return FALSE;
			CwOnOffUserCtrl(CW_RVS_LTE21_S, nPtr->WRCSRecv.BodyFrame[0].Command, AID_Value[0]);
			rval = TRUE;
		break;
		case Aid_CWOnOff_Lte21_M:
			if (nPtr == NULL) return FALSE;
			CwOnOffUserCtrl(CW_RVS_LTE21_M, nPtr->WRCSRecv.BodyFrame[0].Command, AID_Value[0]);
			rval = TRUE;
		break;
		case Aid_CWOnOff_Lte26_20M_S:
			if (nPtr == NULL) return FALSE;
			CwOnOffUserCtrl(CW_RVS_LTE26_20M_S, nPtr->WRCSRecv.BodyFrame[0].Command, AID_Value[0]);
			rval = TRUE;
		break;
		case Aid_CWOnOff_Lte26_20M_M:
			if (nPtr == NULL) return FALSE;
			CwOnOffUserCtrl(CW_RVS_LTE26_20M_M, nPtr->WRCSRecv.BodyFrame[0].Command, AID_Value[0]);
			rval = TRUE;
		break;

		case Aid_CWFreq_Lte21_S:
			for(i = 0; i < 4; i++)
			{
				Sts->CWFreq_Lte21_S[i] = AID_Value[i]; 
				g_PauCtrl[PAU_WLTE21_S_INX].Amp_TRxPath.Cw0PllFreq[i] = AID_Value[i]; 
			}
			g_PauCtrl[PAU_WLTE21_S_INX].Amp_TRxPath.Flag.Cw0PllFreq = AmpUseFlagReturnFunc(PAU_WLTE21_S_INX);
			for(i = 0; i < 4; i++) WriteEEprom(Bp_CWFreq_Lte21_S + i, AID_Value[i]);
			rval = TRUE;
		break;	 		

		case Aid_CWFreq_Lte21_M:
			for(i = 0; i < 4; i++)
			{
				Sts->CWFreq_Lte21_M[i] = AID_Value[i]; 
				g_PauCtrl[PAU_WLTE21_M_INX].Amp_TRxPath.Cw0PllFreq[i] = AID_Value[i]; 
			}
			g_PauCtrl[PAU_WLTE21_M_INX].Amp_TRxPath.Flag.Cw0PllFreq = AmpUseFlagReturnFunc(PAU_WLTE21_M_INX);
			for(i = 0; i < 4; i++) WriteEEprom(Bp_CWFreq_Lte21_M + i, AID_Value[i]);
			rval = TRUE;
		break;	 		

		case Aid_CWFreq_Lte26_20M_S:
			for(i = 0; i < 4; i++)
			{
				Sts->CWFreq_Lte26_20M_S[i] = AID_Value[i]; 
				g_PauCtrl[PAU_LTE26_S_INX].Amp_TRxPath.Cw0PllFreq[i] = AID_Value[i]; 
			}
			g_PauCtrl[PAU_LTE26_S_INX].Amp_TRxPath.Flag.Cw0PllFreq = AmpUseFlagReturnFunc(PAU_LTE26_S_INX);
			for(i = 0; i < 4; i++) WriteEEprom(Bp_CWFreq_Lte26_20M_S + i, AID_Value[i]);
			rval = TRUE;
		break;	 		

		case Aid_CWFreq_Lte26_20M_M:
			for(i = 0; i < 4; i++)
			{
				Sts->CWFreq_Lte26_20M_M[i] = AID_Value[i]; 
				g_PauCtrl[PAU_LTE26_M_INX].Amp_TRxPath.Cw0PllFreq[i] = AID_Value[i]; 
			}
			g_PauCtrl[PAU_LTE26_M_INX].Amp_TRxPath.Flag.Cw0PllFreq = AmpUseFlagReturnFunc(PAU_LTE26_M_INX);
			for(i = 0; i < 4; i++) WriteEEprom(Bp_CWFreq_Lte26_20M_M + i, AID_Value[i]);
			rval = TRUE;
		break;	 		

		case Aid_CWFreq_3G_M:
			for(i = 0; i < 4; i++)
			{
				Sts->CWFreq_3G_M[i] = AID_Value[i]; 
				g_PauCtrl[PAU_WLTE21_M_INX].Amp_TRxPath.Cw0PllFreq[i] = AID_Value[i]; 
			}
			g_PauCtrl[PAU_WLTE21_M_INX].Amp_TRxPath.Flag.Cw0PllFreq = AmpUseFlagReturnFunc(PAU_WLTE21_M_INX);
			for(i = 0; i < 4; i++) WriteEEprom(Bp_CWFreq_3G_M + i, AID_Value[i]);
			rval = TRUE;
		break;	
		case Aid_CWOnOff_3G_M:
			if (nPtr == NULL) return FALSE;
			CwOnOffUserCtrl(CW_RVS_3G_M, nPtr->WRCSRecv.BodyFrame[0].Command, AID_Value[0]);
			rval = TRUE;
		break;
		
		case Aid_C_DL_ResultSts:
			WRCS_C_DL_Initialize();
			rval = TRUE;
		break;	

		case Aid_AlarmLogOnOff:
			Sts->AlarmLogOnOff = AID_Value[0];
			WriteEEprom(Bp_AlarmLogOnOff, AID_Value[0]);
			rval = TRUE;
		break;	
		case Aid_AlarmLogCount:
			Sts->AlarmLogCount = 0;//AID_Value[0];		//Clear

			if (DebugCheckFunc(DEBUG_3TH_ALARM_LOG, DEBUG_2ND_TX_ENABLE))
				fw_dbgf(D_INFO, VT_RED "AlarmLogCount Control\n" VT_END);
			
			clear_alarm_log();
			//WriteEEprom(Bp_AlarmLogCount, AID_Value[0]);
			rval = TRUE;
		break;	

		case Aid_AutoResetUse:
			Sts->UDAOnOff.AutoResetUseLink = AID_Value[1];
			Sts->UDAOnOff.AutoResetUseDig = AID_Value[2];
			Sts->UDAOnOff.AutoResetUsePD = AID_Value[3];

			WriteEEprom(Bp_AutoResetUse, AID_Value[1]);
			WriteEEprom(Bp_AutoResetUse2, AID_Value[2]);
			WriteEEprom(Bp_AutoResetUse3, AID_Value[3]);
			
			rval = TRUE;
		break;		
	
		case Aid_OpticChangeOverOnOff:
			Sts->OpticChangeOverOnOff = AID_Value[0];
			g_SysSts->OduSts.CurrOpticChangeOverOnOff = 0xFF;

			rval = TRUE;
		break;		
		
		case Aid_RvsSpuriousPayLoadOnOff:
			Sts->RvsSpuriousPayLoadOnOff = AID_Value[0];
			if (AID_Value[0] == DISABLE) for ( i = 0; i < PAYLOAD_PATH_MAX; i++) RvsDigPwrPayloadOffBufferClear(i);
			WriteEEprom(Bp_RvsSpuriousPayLoadOnOff, AID_Value[0]);

			g_SysSts->OduSts.PayloadOnOff.Data[0] = 0x00; 	//2018-05-29 2018 PNCR	//2018-04-18 Rvs Spurios Supperssion, All Enable
			g_SysSts->OduSts.PayloadOnOff.Data[1] = 0x00; 	//2018-05-29 2018 PNCR	//2018-04-18 Rvs Spurios Supperssion, All Enable
			
			g_SysSts->AmpSts.CurrRvsSpuriousPayLoadOnOff = 0xFF;
			RvsSpuriousSuppressionBufferClear(TRUE);		//2018-08-28 2018 PNCR		//2018-04-18 Rvs Spurios Supperssion
			//2020-06-19 20pncr
			g_SysSts->OduSts.PayloadOnOff.Data[0] = 0x00;	//Payload ON
			g_SysSts->OduSts.PayloadOnOff.Data[1] = 0x00;	//Payload ON
			g_IRoSts->RvsSpuriousPayloadUse.PayLoadOff.Data[0] = 0x00;	//Payload ON
			g_IRoSts->RvsSpuriousPayloadUse.PayLoadOff.Data[1] = 0x00;	//Payload ON
			rval = TRUE;
		break;	
		
		case Aid_StatsBasePeriod:
			memcpy((INT8U *)&Sts->StatsBasePeriod, (INT8U *)AID_Value, 2);

			g_SysSts->TimeStart[AUTOPREPORT_INX_STATS_MEASURE] = SET;	//2015-11-13
			g_SysSts->TimeStart[AUTOPREPORT_INX_STATS] = SET;	//2015-11-13
			
			g_SysSts->StatFirstMeasCnt = 0;		//Init		
			memset((INT8U *)&g_IRoSts->StatsStartTime, 	0x00, 6);
			DequeInit(&g_SysSts->Statsdeq);
			for ( i = 0; i < 2; i++) WriteEEprom(Bp_StatsBasePeriod + i, AID_Value[i]);
			rval = TRUE;
		break;	

		case Aid_StatsReportPeriod:
			Sts->StatsReportPeriod = AID_Value[0];

			g_SysSts->TimeStart[AUTOPREPORT_INX_STATS_MEASURE] = SET;	//2015-11-13
			g_SysSts->TimeStart[AUTOPREPORT_INX_STATS] = SET;	//2015-11-13

			g_SysSts->StatFirstMeasCnt = 0;		//Init
			memset((INT8U *)&g_IRoSts->StatsStartTime, 	0x00, 6);
			DequeInit(&g_SysSts->Statsdeq);
			WriteEEprom(Bp_StatsReportPeriod, AID_Value[0]);
			rval = TRUE;
		break;	

		case Aid_RvsGainBalance_Lte21_S:
			g_PauCtrl[PAU_WLTE21_S_INX].Amp_TRxPath.Rx0GainBalance = AID_Value[0] * 2;	//2016-11-09 Amp 0.5Step	;		
			g_PauCtrl[PAU_WLTE21_S_INX].Amp_TRxPath.Flag.Rx0GainBalance = AmpUseFlagReturnFunc(PAU_WLTE21_S_INX);
			rval = TRUE;
		break;	
		case Aid_RvsGainBalance_Lte21_M:
			g_PauCtrl[PAU_WLTE21_M_INX].Amp_TRxPath.Rx0GainBalance = AID_Value[0] * 2;	//2016-11-09 Amp 0.5Step	;		
			g_PauCtrl[PAU_WLTE21_M_INX].Amp_TRxPath.Flag.Rx0GainBalance = AmpUseFlagReturnFunc(PAU_WLTE21_M_INX);
			rval = TRUE;
		break;	
		case Aid_RvsGainBalance_Lte26_20M_S:
			g_PauCtrl[PAU_LTE26_S_INX].Amp_TRxPath.Rx0GainBalance = AID_Value[0] * 2;	//2016-11-09 Amp 0.5Step	;		
			g_PauCtrl[PAU_LTE26_S_INX].Amp_TRxPath.Flag.Rx0GainBalance = AmpUseFlagReturnFunc(PAU_LTE26_S_INX);
			rval = TRUE;
		break;	
		case Aid_RvsGainBalance_Lte26_20M_M:
			g_PauCtrl[PAU_LTE26_M_INX].Amp_TRxPath.Rx0GainBalance = AID_Value[0] * 2;	//2016-11-09 Amp 0.5Step	;		
			g_PauCtrl[PAU_LTE26_M_INX].Amp_TRxPath.Flag.Rx0GainBalance = AmpUseFlagReturnFunc(PAU_LTE26_M_INX);
			rval = TRUE;
		break;
		case Aid_RvsGainBalance_Lte18_S:
			g_PauCtrl[PAU_LTE18_S_INX].Amp_TRxPath.Rx0GainBalance = AID_Value[0] * 2;	//2016-11-09 Amp 0.5Step	;		
			g_PauCtrl[PAU_LTE18_S_INX].Amp_TRxPath.Flag.Rx0GainBalance = AmpUseFlagReturnFunc(PAU_LTE18_S_INX);
			rval = TRUE;
		break;	
		case Aid_RvsGainBalance_Lte18_M:
			g_PauCtrl[PAU_LTE18_M_INX].Amp_TRxPath.Rx0GainBalance = AID_Value[0] * 2;	//2016-11-09 Amp 0.5Step	;		
			g_PauCtrl[PAU_LTE18_M_INX].Amp_TRxPath.Flag.Rx0GainBalance = AmpUseFlagReturnFunc(PAU_LTE18_M_INX);
			rval = TRUE;
		break;	
		break;	
	
		case Aid_CWOnOff_Lte26_10M_S:
			if (nPtr == NULL) return FALSE;
			CwOnOffUserCtrl(CW_RVS_LTE26_10M_S, nPtr->WRCSRecv.BodyFrame[0].Command, AID_Value[0]);
			rval = TRUE;
		break;
		case Aid_CWOnOff_Lte26_10M_M:
			if (nPtr == NULL) return FALSE;
			CwOnOffUserCtrl(CW_RVS_LTE26_10M_M, nPtr->WRCSRecv.BodyFrame[0].Command, AID_Value[0]);
			rval = TRUE;
		break;
		case Aid_CWFreq_Lte26_10M_S:
			for(i = 0; i < 4; i++)
			{
				Sts->CWFreq_Lte26_10M_S[i] = AID_Value[i]; 
				g_PauCtrl[PAU_LTE26_S_INX].Amp_TRxPath.Cw1PllFreq[i] = AID_Value[i]; 
			}
			g_PauCtrl[PAU_LTE26_S_INX].Amp_TRxPath.Flag.Cw1PllFreq = AmpUseFlagReturnFunc(PAU_LTE26_S_INX);
			for(i = 0; i < 4; i++) WriteEEprom(Bp_CWFreq_Lte26_10M_S + i, AID_Value[i]);
			rval = TRUE;
		break;	 		
		case Aid_CWFreq_Lte26_10M_M:
			for(i = 0; i < 4; i++)
			{
				Sts->CWFreq_Lte26_10M_M[i] = AID_Value[i]; 
				g_PauCtrl[PAU_LTE26_M_INX].Amp_TRxPath.Cw1PllFreq[i] = AID_Value[i]; 
			}
			g_PauCtrl[PAU_LTE26_M_INX].Amp_TRxPath.Flag.Cw1PllFreq = AmpUseFlagReturnFunc(PAU_LTE26_M_INX);
			for(i = 0; i < 4; i++) WriteEEprom(Bp_CWFreq_Lte26_10M_M + i, AID_Value[i]);
			rval = TRUE;
		break;	 		

		case Aid_RvsGainBalance_Lte26_10M_S:
			g_PauCtrl[PAU_LTE26_S_INX].Amp_TRxPath.Rx1GainBalance = AID_Value[0] * 2;	//2016-11-09 Amp 0.5Step	;		
			g_PauCtrl[PAU_LTE26_S_INX].Amp_TRxPath.Flag.Rx1GainBalance = AmpUseFlagReturnFunc(PAU_LTE26_S_INX);
			rval = TRUE;
		break;	
		case Aid_RvsGainBalance_Lte26_10M_M:
			g_PauCtrl[PAU_LTE26_M_INX].Amp_TRxPath.Rx1GainBalance = AID_Value[0] * 2;	//2016-11-09 Amp 0.5Step	;		
			g_PauCtrl[PAU_LTE26_M_INX].Amp_TRxPath.Flag.Rx1GainBalance = AmpUseFlagReturnFunc(PAU_LTE26_M_INX);
			rval = TRUE;
		break;	

		case Aid_RvsSpuriousPayloadUse:

		break;
		
		case Aid_CWFreq_2G_M:
			for(i = 0; i < 4; i++)
			{
				Sts->CWFreq_2G_M[i] = AID_Value[i]; 
				g_PauCtrl[PAU_LTE08_M_INX].Amp_TRxPath.Cw0PllFreq[i] = AID_Value[i]; 
			}
			g_PauCtrl[PAU_LTE08_M_INX].Amp_TRxPath.Flag.Cw0PllFreq = AmpUseFlagReturnFunc(PAU_LTE08_M_INX);
			for(i = 0; i < 4; i++) WriteEEprom(Bp_CWFreq_2G_M + i, AID_Value[i]);
			rval = TRUE;
		break;	
		case Aid_CWOnOff_2G_M:
			if (nPtr == NULL) return FALSE;
			CwOnOffUserCtrl(CW_RVS_2G_M, nPtr->WRCSRecv.BodyFrame[0].Command, AID_Value[0]);
			rval = TRUE;
		break;		

		case Aid_FwdOutDtuAttn_Lte26_10M_S:		
			g_OduCtrl[DTU_SISO].FwdOutDtuAttn_Lte26_10M_S = AID_Value[0];
			g_OduCtrl[DTU_SISO].Flag.FwdOutDtuAttn_Lte26_10M_S = SET;
			rval = TRUE;
		break;
		case Aid_FwdOutDtuAttn_Lte26_10M_M:		
			g_OduCtrl[DTU_MIMO].FwdOutDtuAttn_Lte26_10M_M = AID_Value[0];
			g_OduCtrl[DTU_MIMO].Flag.FwdOutDtuAttn_Lte26_10M_M = SET;
			rval = TRUE;
		break;

		case Aid_FwdOutUpperLmt_Lte26_20M_10M_S:
			FwdOutLmtMask((INT8U *)&AID_Value[0]);
			memcpy((INT8U *)&Sts->FwdOutUpperLmt_Lte26_20M_10M_S[0], (INT8U *)AID_Value, 2);
			for(i = 0; i < 2; i++) WriteEEprom(Bp_FwdOutUpperLmt_Lte26_20M_10M_S + i, AID_Value[i]);
			rval = TRUE;	
		break;
		case Aid_FwdOutLowerLmt_Lte26_20M_10M_S:
			FwdOutLmtMask((INT8U *)&AID_Value[0]);
			memcpy((INT8U *)&Sts->FwdOutLowerLmt_Lte26_20M_10M_S[0], (INT8U *)AID_Value, 2);
			for(i = 0; i < 2; i++) WriteEEprom(Bp_FwdOutLowerLmt_Lte26_20M_10M_S + i, AID_Value[i]);
			rval = TRUE;	
		break;
		case Aid_FwdOutAttn_Lte26_20M_10M_S:	
			AttnUserCtrlBufferClear(PAU_LTE26_S_INX, AID_Value[0]);
			AttCtrlBackup(PAU_LTE26_S_INX, AID_Value[0]);		//2018-11-05 WaveAmp issue Att
			rval = TRUE;
		break;
		case Aid_FwdOutUpperLmt_Lte26_20M_10M_M:
			FwdOutLmtMask((INT8U *)&AID_Value[0]);
			memcpy((INT8U *)&Sts->FwdOutUpperLmt_Lte26_20M_10M_M[0], (INT8U *)AID_Value, 2);
			for(i = 0; i < 2; i++) WriteEEprom(Bp_FwdOutUpperLmt_Lte26_20M_10M_M + i, AID_Value[i]);
			rval = TRUE;	
		break;
		case Aid_FwdOutLowerLmt_Lte26_20M_10M_M:
			FwdOutLmtMask((INT8U *)&AID_Value[0]);
			memcpy((INT8U *)&Sts->FwdOutLowerLmt_Lte26_20M_10M_M[0], (INT8U *)AID_Value, 2);
			for(i = 0; i < 2; i++) WriteEEprom(Bp_FwdOutLowerLmt_Lte26_20M_10M_M + i, AID_Value[i]);
			rval = TRUE;	
		break;
		case Aid_FwdOutAttn_Lte26_20M_10M_M:	
			AttnUserCtrlBufferClear(PAU_LTE26_M_INX, AID_Value[0]);
			AttCtrlBackup(PAU_LTE26_M_INX, AID_Value[0]);		//2018-11-05 WaveAmp issue Att
			rval = TRUE;
		break;

		case Aid_FwdOutDtuAttn_Lte18_S:		
			g_OduCtrl[DTU_SISO].FwdOutDtuAttn_Lte18_S = AID_Value[0];
			g_OduCtrl[DTU_SISO].Flag.FwdOutDtuAttn_Lte18_S = SET;
			rval = TRUE;
		break;
		case Aid_FwdOutDtuAttn_Lte18_M:		
			g_OduCtrl[DTU_MIMO].FwdOutDtuAttn_Lte18_M = AID_Value[0];
			g_OduCtrl[DTU_MIMO].Flag.FwdOutDtuAttn_Lte18_M = SET;
			rval = TRUE;
		break;

		case Aid_FwdOutDtuAttn_Lte08_M:		
			g_OduCtrl[DTU_MIMO].FwdOutDtuAttn_Lte08_M = AID_Value[0];
			g_OduCtrl[DTU_MIMO].Flag.FwdOutDtuAttn_Lte08_M = SET;
			rval = TRUE;
		break;



	
		////////// INTERNAL /////////////////////////////////////////////////////////////////
		
		case Aid_TempCompOnOff:
			g_OduCtrl[DTU_SISO].TempCompOnOff[PAU_WLTE21_S_INX] 	= AID_Value[PAU_WLTE21_S_INX];
			g_OduCtrl[DTU_SISO].TempCompOnOff[PAU_2G_LTE08_S_INX] 	= AID_Value[PAU_2G_LTE08_S_INX];
			g_OduCtrl[DTU_SISO].TempCompOnOff[PAU_LTE18_S_INX] 		= AID_Value[PAU_LTE18_S_INX];
			g_OduCtrl[DTU_SISO].TempCompOnOff[PAU_LTE26_S_INX] 		= AID_Value[PAU_LTE26_S_INX];

			g_OduCtrl[DTU_MIMO].TempCompOnOff[PAU_WLTE21_M_INX] 	= AID_Value[PAU_WLTE21_M_INX];
			g_OduCtrl[DTU_MIMO].TempCompOnOff[PAU_LTE08_M_INX] 		= AID_Value[PAU_LTE08_M_INX];
			g_OduCtrl[DTU_MIMO].TempCompOnOff[PAU_LTE18_M_INX] 		= AID_Value[PAU_LTE18_M_INX];
			g_OduCtrl[DTU_MIMO].TempCompOnOff[PAU_LTE26_M_INX] 		= AID_Value[PAU_LTE26_M_INX];
			
			g_OduCtrl[DTU_SISO].Flag.TempCompOnOff = SET;
			g_OduCtrl[DTU_MIMO].Flag.TempCompOnOff = SET;


#ifdef NEVER
			for ( i = 0; i < PAU_TOTAL_INX_MAX; i++)
			{
				Sts->TempCompOnOff[i] = AID_Value[0];
				g_OduCtrl[DTU_SISO].TempCompOnOff[PAU_WLTE21_S_INX] 	= AID_Value[PAU_WLTE21_S_INX];
				g_OduCtrl[DTU_SISO].TempCompOnOff[PAU_2G_LTE08_S_INX] 	= AID_Value[PAU_2G_LTE08_S_INX];
				g_OduCtrl[DTU_SISO].TempCompOnOff[PAU_LTE18_S_INX] 		= AID_Value[PAU_LTE18_S_INX];
				g_OduCtrl[DTU_SISO].TempCompOnOff[PAU_LTE26_S_INX] 		= AID_Value[PAU_LTE26_S_INX];

				g_OduCtrl[DTU_MIMO].TempCompOnOff[PAU_WLTE21_M_INX] 	= AID_Value[PAU_WLTE21_M_INX];
				g_OduCtrl[DTU_MIMO].TempCompOnOff[PAU_LTE08_M_INX] 		= AID_Value[PAU_LTE08_M_INX];
				g_OduCtrl[DTU_MIMO].TempCompOnOff[PAU_LTE18_M_INX] 		= AID_Value[PAU_LTE18_M_INX];
				g_OduCtrl[DTU_MIMO].TempCompOnOff[PAU_LTE26_M_INX] 		= AID_Value[PAU_LTE26_M_INX];
				
				g_OduCtrl[DTU_SISO].Flag.TempCompOnOff = SET;
				g_OduCtrl[DTU_MIMO].Flag.TempCompOnOff = SET;		
				
				WriteEEprom(Bp_TempCompOnOff + i,  AID_Value[0]);
			}
#endif /* NEVER */

#ifdef NEVER
			for ( i = 0; i < PAU_TOTAL_INX_MAX; i++)
			{
				Sts->TempCompOnOff[i] = AID_Value[i];
				g_PauCtrl[i].Amp_TRxPath.TempCompOnOff 		= AID_Value[i];
				g_PauCtrl[i].Amp_TRxPath.Flag.TempCompOnOff = AmpUseFlagReturnFunc(i);
				
				WriteEEprom(Bp_TempCompOnOff + i,  AID_Value[i]);
			}
#endif /* NEVER */
			rval = TRUE;	
		break;

		case Aid_TempOffset:
			Sts->TempOffset = AID_Value[0];
			WriteEEprom(Bp_TempOffset,  AID_Value[0]);
			rval = TRUE;
		break;	

		case Aid_AlarmMask:
			Sts->AlarmMask = AID_Value[0];
			WriteEEprom(Bp_AlarmMask, AID_Value[0]);
			rval = TRUE;
		break;

		case Aid_Note:
#ifdef NEVER	//2017-03-15 Note
			memcpy((INT8U *)&Sts->Note, (INT8U *)AID_Value, 30);
			for ( i = 0; i < 30; i++) WriteEEprom(Bp_Note + i, AID_Value[i]);
			rval = TRUE;
#endif /* NEVER */
		
		//2017-03-15 Note	
		{
			INT8U j = 0;
			if ( Length > 100) Length = 100;	
		
			memcpy((INT8U *)&Sts->Note, (INT8U *)AID_Value, Length);		
			for ( i = 0; i < 30; i++) WriteEEprom(Bp_Note + i, AID_Value[i]);

			if ( Length > 30)		
			{
				for ( j = 0; i < Length; i++, j++) WriteEEprom(Bp_Note2 + j, AID_Value[i]);	
			}
			rval = TRUE;
		}
		break;	

		case Aid_DacsFanSpeed1:	
#ifdef NEVER //2016-08-12
			//1Step -> 0.1Step Ascii
			FanRpm = WORD(AID_Value[0], AID_Value[1]) * 10;		// 1Step-> 0.1Step
			//printf("FanRpm %d\n",FanRpm);
			//printf("FanRpm %04X\n",FanRpm);
			snprintf(FanData, sizeof(FanData), "%04X", FanRpm);	//semgrep	sprintf(FanData, "%04X", FanRpm);
			//printf("FanData %02X %02X %02X %02X \n",FanData[0],FanData[1],FanData[2],FanData[3]);
			snprintf(FanAscData, sizeof(FanAscData), "%s", FanData);	//semgrep	sprintf(FanAscData, "%s", FanData);
			//printf("FanAscData %02X %02X %02X %02X \n",FanAscData[0],FanAscData[1],FanAscData[2],FanAscData[3]);
			
			g_PsuCtrl->FanRpm[0] = FanAscData[0];
			g_PsuCtrl->FanRpm[1] = FanAscData[1];
			g_PsuCtrl->FanRpm[2] = FanAscData[2];
			g_PsuCtrl->FanRpm[3] = FanAscData[3];
#endif /* NEVER */
			PeriodBufferClear();	//2021-09-24
			FanRpmConverter(AID_Value, (INT8U *)&g_PsuCtrl->FanRpm[0]);
			g_PsuCtrl->Flag.FanRpm = SET;
		break;
		
		case Aid_EAIUReset:
			g_PsuCtrl->Flag.PsuReset = SET;
		break;
		
		
		case Aid_L2Reset:
			g_OduCtrl[DTU_MIMO].Flag.L2Reset = SET;
			sys_sleep(500);
			g_OduCtrl[DTU_SISO].Flag.L2Reset = SET;
			rval = TRUE;
		break;	

		case Aid_GuiID:
			memcpy((INT8U *)&Sts->GuiID, (INT8U *)AID_Value, 11);
			for ( i = 0; i < 11; i++) WriteEEprom(Bp_GuiID + i, AID_Value[i]);
			rval = TRUE;
		break;	

		case Aid_GuiPassWord:
			memcpy((INT8U *)&Sts->GuiPassWord, (INT8U *)AID_Value, 11);
			for ( i = 0; i < 11; i++) WriteEEprom(Bp_GuiPassWord + i, AID_Value[i]);
			rval = TRUE;
		break;			
		
		case Aid_NodeName:
			if (Length > NODE_NAME_LEN) Length = NODE_NAME_LEN;
			memcpy((INT8U *)&Sts->NodeName[0], (INT8U *)&AID_Value[0], Length);
			Sts->NodeNameLen = Length;
			WriteEEprom(Bp_NodeNameLen, Length);
			for ( i = 0 ; (i < Length) && (i < NODE_NAME_LEN); i++)
			{
				WriteEEprom(Bp_NodeName + i, AID_Value[i]);
			}
		break;	

		case Aid_PwrInit:
			g_PsuCtrl->Flag.PwrInit = SET;
		break;

		case Aid_SystemBarCode:
			if (Length > NODE_NAME_LEN) Length = NODE_NAME_LEN;
			memcpy((INT8U *)&Sts->SystemBarCode[0], (INT8U *)&AID_Value[0], Length);
			Sts->SystemBarCodeLen = Length;
			WriteEEprom(Bp_SystemBarCodeLen, Length);
			for ( i = 0 ; (i < Length) && (i < NODE_NAME_LEN); i++)
			{
				WriteEEprom(Bp_SystemBarCode + i, AID_Value[i]);
			}
		break;	

		case Aid_OpticSw:
			Sts->OpticSw = AID_Value[0];		//No Backup
//			if(AID_Value[0] == OSM_NO_CHANGOVER)	ExpioBitSet(OSM_CTL); //미절체
//			else									ExpioBitRst(OSM_CTL); //절체		

			if(AID_Value[0] == OSM_NO_CHANGOVER)	g_OduCtrl[DTU_SISO].OpticSw = OSM_NO_CHANGOVER; //미절체
			else									g_OduCtrl[DTU_SISO].OpticSw = OSM_CHANGOVER; //절체		
			
			g_OduCtrl[DTU_SISO].Flag.OpticSw = SET;
			rval = TRUE;
		break;	

		//2021-09-24 
		case Aid_Rssi_High_Lte08_S:
			memcpy((INT8U *)&Sts->Rssi_High_Lte08_S[0], (INT8U *)AID_Value, 2);
			for(i = 0; i < 2; i++) WriteEEprom(Bp_Rssi_High_Lte08_S + i, AID_Value[i]);
			rval = TRUE;
		break;	
		case Aid_Rssi_High_Lte18_S:
			memcpy((INT8U *)&Sts->Rssi_High_Lte18_S[0], (INT8U *)AID_Value, 2);
			for(i = 0; i < 2; i++) WriteEEprom(Bp_Rssi_High_Lte18_S + i, AID_Value[i]);
			rval = TRUE;
		break;	
		case Aid_Rssi_High_3G_S:	//2021-09-24:11-25
			memcpy((INT8U *)&Sts->Rssi_High_3G_S[0], (INT8U *)AID_Value, 2);
			for(i = 0; i < 2; i++) WriteEEprom(Bp_Rssi_High_3G_S + i, AID_Value[i]);
			rval = TRUE;
		break;	
		
		case Aid_Rssi_High_Lte21_S:	//2021-09-24:11-25
			memcpy((INT8U *)&Sts->Rssi_High_Lte21_S[0], (INT8U *)AID_Value, 2);
			for(i = 0; i < 2; i++) WriteEEprom(Bp_Rssi_High_Lte21_S + i, AID_Value[i]);
			rval = TRUE;
		break;	
		case Aid_Rssi_High_Lte26_20M_S:
			memcpy((INT8U *)&Sts->Rssi_High_Lte26_20M_S[0], (INT8U *)AID_Value, 2);
			for(i = 0; i < 2; i++) WriteEEprom(Bp_Rssi_High_Lte26_20M_S + i, AID_Value[i]);
			rval = TRUE;
		break;	
		case Aid_Rssi_High_Lte26_10M_S:
			memcpy((INT8U *)&Sts->Rssi_High_Lte26_10M_S[0], (INT8U *)AID_Value, 2);
			for(i = 0; i < 2; i++) WriteEEprom(Bp_Rssi_High_Lte26_10M_S + i, AID_Value[i]);
			rval = TRUE;
		break;	
		case Aid_Rssi_High_Lte08_M:
			memcpy((INT8U *)&Sts->Rssi_High_Lte08_M[0], (INT8U *)AID_Value, 2);
			for(i = 0; i < 2; i++) WriteEEprom(Bp_Rssi_High_Lte08_M + i, AID_Value[i]);
			rval = TRUE;
		break;	
		case Aid_Rssi_High_Lte18_M:
			memcpy((INT8U *)&Sts->Rssi_High_Lte18_M[0], (INT8U *)AID_Value, 2);
			for(i = 0; i < 2; i++) WriteEEprom(Bp_Rssi_High_Lte18_M + i, AID_Value[i]);
			rval = TRUE;
		break;	
		case Aid_Rssi_High_3G_M:	//2021-09-24:11-25
			memcpy((INT8U *)&Sts->Rssi_High_3G_M[0], (INT8U *)AID_Value, 2);
			for(i = 0; i < 2; i++) WriteEEprom(Bp_Rssi_High_3G_M + i, AID_Value[i]);
			rval = TRUE;
		break;	
		case Aid_Rssi_High_Lte21_M:	//2021-09-24:11-25
			memcpy((INT8U *)&Sts->Rssi_High_Lte21_M[0], (INT8U *)AID_Value, 2);
			for(i = 0; i < 2; i++) WriteEEprom(Bp_Rssi_High_Lte21_M + i, AID_Value[i]);
			rval = TRUE;
		break;	
		case Aid_Rssi_High_Lte26_20M_M:
			memcpy((INT8U *)&Sts->Rssi_High_Lte26_20M_M[0], (INT8U *)AID_Value, 2);
			for(i = 0; i < 2; i++) WriteEEprom(Bp_Rssi_High_Lte26_20M_M + i, AID_Value[i]);
			rval = TRUE;
		break;	
		case Aid_Rssi_High_Lte26_10M_M:
			memcpy((INT8U *)&Sts->Rssi_High_Lte26_10M_M[0], (INT8U *)AID_Value, 2);
			for(i = 0; i < 2; i++) WriteEEprom(Bp_Rssi_High_Lte26_10M_M + i, AID_Value[i]);
			rval = TRUE;
		break;	
		case Aid_Rssi_High_ContinueTime:
			memcpy((INT8U *)&Sts->Rssi_High_ContinueTime[0], (INT8U *)AID_Value, 2);
			for(i = 0; i < PAU_PATH_INX_MAX; i++)	
			{
				g_SysSts->RssiLimitAlarmCnt[i] = 0;	//clear		//2022-02-24
			}	
			
			for(i = 0; i < 2; i++) WriteEEprom(Bp_Rssi_High_ContinueTime + i, AID_Value[i]);
			rval = TRUE;
		break;	
		case Aid_Rssi_High_Mode:
			if (Sts->Rssi_High_Mode != AID_Value[0])	//2022-01-11
			{
				for(i = 0; i < PAU_PATH_INX_MAX; i++)	//2021-12-20, user control Alarm Recovery
				{
					g_SysSts->RssiAlmClearFlag[i] = TRUE;		
					g_SysSts->RssiLimitAlarmCnt[i] = 0;	//clear		//2022-02-24
				}	
			}
		
			Sts->Rssi_High_Mode = AID_Value[0];
			WriteEEprom(Bp_Rssi_High_Mode, AID_Value[0]);

#ifdef NEVER	//2022-01-11
			for(i = 0; i < PAU_PATH_INX_MAX; i++)	//2021-12-20, user control Alarm Recovery
			{
				g_SysSts->RssiAlmClearFlag[i] = TRUE;		
			}			
#endif /* NEVER */


			//2021-09-24 : 10-21
			if ( (AID_Value[0] == Alarm_Enable) || (AID_Value[0] == NoAction_Disable) )
			{
				g_SysSts->OduSts.PayloadOnOff.Data[0] = 0x00;		//Payload ON
				g_SysSts->OduSts.PayloadOnOff.Data[1] = 0x00;		//Payload ON
				g_IRoSts->RvsSpuriousPayloadUse.PayLoadOff.Data[0] = 0x00;	//Payload ON		
				g_IRoSts->RvsSpuriousPayloadUse.PayLoadOff.Data[1] = 0x00;	//Payload ON		
			}			
			rval = TRUE;
		break;	

/*
		//////////////Aid_TS2ReturnOnOff //////////////////////////////////////////////////	
		case Aid_TS2ReturnOnOff:
		{
#ifdef NEVER	//2016-07-22 check?	
			//memcpy((INT8U *)&g_OduCtrl->TS2ReturnOnOff[0], (INT8U *)&AID_Value[0], 3);
			//g_OduCtrl->Flag.TS2ReturnOnOff = SET;
			
			INT8U SendData[6] = {0x00, 0x00, 0x00, 0x00, 0x00, 0x00};
			INT8U WaitCnt = 0;
			INT32U TimerWait = get_tickcount();
			INT8U FirstSendFlag = FALSE;
	
			INT8U OnOffVal = AID_Value[0];
			//memcpy((INT8U *)&OduCtrl->TS2ReturnOnOff[0], (INT8U *)&AID_Value[0], 3);
			//OduCtrl->Flag.TS2ReturnOnOff = SET;

			//if(AID_Value[0] == Disable)
			//{
			//	DelaySetOnOffFlag = TRUE;	
			//	TimerRegist(TimerTS2ReturnOnOff, Time100mSec * 2L);
			//	}
			g_SysSts->AlmSts.UpNodeCtrlLogFlag = TRUE;
			

			if ((nPtr == NULL) || (node_packet == NULL))
			{
				if (DebugCheckFunc(DEBUG_3TH_DELAY, DEBUG_2ND_TX_ENABLE)) 
				{
					fw_dbgf(D_COM_CK, VT_MAGENTA "nPtr or node_packet NULL return\n" VT_END);
				}	
				
				return FALSE;
			}
			
			if (DebugCheckFunc(DEBUG_3TH_DELAY, DEBUG_2ND_TX_ENABLE)) 
			{
				fw_dbgf(D_COM_CK, VT_MAGENTA "Recv TS2Return OnOff [%d][%d][%d]\n" VT_END, OnOffVal, AID_Value[1], AID_Value[2]);
			}

			SendData[0] = HIBYTE(Aid_TS2ReturnOnOff);
			SendData[1] = LOBYTE(Aid_TS2ReturnOnOff);
			SendData[2] = 0x03; 						//Length
			
			SendData[3] = OnOffVal;
			SendData[4] = AID_Value[1]; 
			SendData[5] = AID_Value[2]; 
			
ODU_RECONTROL:			
			if (ODUCommTransmitData((INT8U *)&SendData[0], 6, ControlQue, nPtr) == TRUE)		//?쒖뼱??			
			{
				if (DebugCheckFunc(DEBUG_3TH_DELAY, DEBUG_2ND_TX_ENABLE)) 
				{
					fw_dbgf(D_COM_CK, VT_MAGENTA "TS2Return Serial Send Ctrl OnOff Value[%d]\n" VT_END, SendData[3]);
				}

				if(OnOffVal == ENABLE)
				{
					g_SysSts->DelaySts.DelayUpNodeCascasdeRecvFlag  = FALSE;				// 3媛쒖궗 ?쇳빀?ъ슜??UpNode Unit Link Delay媛 ?대젮?ㅻ뒗吏 泥댄겕
					g_SysSts->DelaySts.DelayRoCascasdeRecvFlag  = FALSE;					// 3媛쒖궗 ?쇳빀?ъ슜??Ro Unit Link Delay媛 ?대젮?ㅻ뒗吏 泥댄겕

					if (DebugCheckFunc(DEBUG_3TH_DELAY, DEBUG_2ND_TX_ENABLE)) 
					{
						fw_dbgf(D_COM_CK, VT_MAGENTA "UpNonde,RO Recv FLAG INIT\n"  VT_END);	
					}
					
					WaitCnt = 0;
					while(1)
					{
						if (Sts->TS2ReturnOnOff[0] == ENABLE)
						{
							if (DebugCheckFunc(DEBUG_3TH_DELAY, DEBUG_2ND_TX_ENABLE)) 
							{
								fw_dbgf(D_COM_CK, VT_MAGENTA "TS2ReturnOnOff == ON\n" VT_END);
							}
							break;
						}


						if( getcalctimer(TimerWait) >= (Time1Sec * 1L) )
						{
							TimerWait = get_tickcount();
							SendData[3] = ENABLE;
							ODUCommTransmitData((INT8U *)&SendData[0], 6, ControlQue, nPtr); 
							WaitCnt++;
							
							if (DebugCheckFunc(DEBUG_3TH_DELAY, DEBUG_2ND_TX_ENABLE)) 
							{
								fw_dbgf(D_COM_CK, VT_MAGENTA "TS2Return Serial Send Ctrl OnOff Value[%d] Retry [%d] \n" VT_END, SendData[3], WaitCnt);
							}
						}

						if (WaitCnt >= 3)
						{
							if (DebugCheckFunc(DEBUG_3TH_DELAY, DEBUG_2ND_TX_ENABLE)) 
							{
								fw_dbgf(D_COM_CK, VT_MAGENTA "Time Out TS2Return On [%d]\n" VT_END, Sts->TS2ReturnOnOff[0]);	
							}
							break;
						}
						sys_sleep(50);
					}
					
				}	
				else if(OnOffVal == DISABLE)
				{
					WaitCnt = 0;
					
					while(1)
					{
						if (Sts->TS2ReturnOnOff[0] == DISABLE)
						{
							if (DebugCheckFunc(DEBUG_3TH_DELAY, DEBUG_2ND_TX_ENABLE)) 
							{
								fw_dbgf(D_COM_CK, VT_MAGENTA "TS2ReturnOnOff == OFF\n" VT_END);
							}
							break;
						}

						if( getcalctimer(TimerWait) >= (Time1Sec * 1L) )
						{
							TimerWait = get_tickcount();
							SendData[3] = DISABLE;
							ODUCommTransmitData((INT8U *)&SendData[0], 6, ControlQue, nPtr); 
							WaitCnt++;
							if (DebugCheckFunc(DEBUG_3TH_DELAY, DEBUG_2ND_TX_ENABLE)) 
							{
								fw_dbgf(D_COM_CK, VT_MAGENTA "TS2Return Serial Send Ctrl OnOff Value[%d] Retry [%d] \n" VT_END, SendData[3], WaitCnt);
							}
						}

						if (WaitCnt >= 3)
						{
							if (DebugCheckFunc(DEBUG_3TH_DELAY, DEBUG_2ND_TX_ENABLE)) 
							{
								fw_dbgf(D_COM_CK, VT_MAGENTA "Time Out TS2Return Off [%d]\n" VT_END, Sts->TS2ReturnOnOff[0]);
							}
							break;
						}
						sys_sleep(50);			
					}				

					if (g_SysSts->DelaySts.RoDelayOduSetFlag == FALSE)		// 
					{
						if (GetiRoRcuType() == __MiBOS_IRO_MIMO)
						{
							BitSet(g_SysSts->DelaySts.DelayMeasureUpdate_Path, _Lte08_M_Delay);
							BitSet(g_SysSts->DelaySts.DelayMeasureUpdate_Path, _Lte18_M_Delay);
							BitSet(g_SysSts->DelaySts.DelayMeasureUpdate_Path, _Lte26_20M_M_Delay);
							BitSet(g_SysSts->DelaySts.DelayMeasureUpdate_Path, _Lte26_10M_M_Delay);
							BitSet(g_SysSts->DelaySts.DelayMeasureUpdate_Path, _Lte21_M_Delay);
						}
						
						BitSet(g_SysSts->DelaySts.DelayMeasureUpdate_Path, _Lte08_S_Delay);
						BitSet(g_SysSts->DelaySts.DelayMeasureUpdate_Path, _Lte18_S_Delay);
						BitSet(g_SysSts->DelaySts.DelayMeasureUpdate_Path, _Lte26_20M_S_Delay);
						BitSet(g_SysSts->DelaySts.DelayMeasureUpdate_Path, _Lte26_10M_S_Delay);
						BitSet(g_SysSts->DelaySts.DelayMeasureUpdate_Path, _Lte21_S_Delay);
						
					}
					else	//2015-05-29
					{
						//ro Ctrl 
						g_SysSts->DelaySts.DelayMeasureUpdate_Path = 0x0000; 	//Clear
					}				
					
					g_SysSts->DelaySts.DelaySetOnOffFlag = TRUE;										//2013-01-25  ??5珥?500mS * 100) ?꾩뿉 Alarm 泥댄겕 ?????, 10珥덇? ?꾨땶??

					TimerRegist(TimerDelayAlarm, Time1Sec*10L);	//2015-05-28
					//
					//if (DebugMode[0] && (DebugMode[2] == 1)) 
					//{
					//	TimerRegist(TimerTS2ReturnOnOff, Time100mSec * 5L);
					//}
					//else
					//{
						TimerRegist(TimerTS2ReturnOnOff, Time100mSec * 2L);		//2013-01-25  Delay 痢≪젙媛?怨꾩궛 ?쇱젙?쒓컙 ?ㅼ뿉 ?섍린 ?꾪빐 Timer ?ㅼ젙.  void DelayMeasureResultVal(void);
					//}
					
				}
			}
			else
			{
				if (DebugCheckFunc(DEBUG_3TH_DELAY, DEBUG_2ND_TX_ENABLE)) 
				{
					fw_dbgf(D_COM_CK, VT_MAGENTA "TS2Return Serial Send Ctrl OnOff Value[%d] Fail, FirstSendFlag[%d]\n" VT_END, SendData[3],FirstSendFlag);
				}

				if (FirstSendFlag == FALSE)
				{
					FirstSendFlag = TRUE;
					goto ODU_RECONTROL;
				}
			}

			if (DebugCheckFunc(DEBUG_3TH_DELAY, DEBUG_2ND_TX_ENABLE)) 
			{
				fw_dbgf(D_COM_CK, VT_MAGENTA "Send Rsps TS2Return OnOff [%d]\n" VT_END, Sts->TS2ReturnOnOff[0]);	
			}
			//2015-10-08	rval = TRUE;
#endif  
			rval = FALSE;
		}
		break;		
		/////////////////////////////////////////////////////////////////////////////////////////////////////////////////
 */
	

		case Aid_DPDOnOff_Lte18_S:
			g_OduCtrl[DTU_SISO].DPDOnOff_Lte18_S = AID_Value[0];	
			g_OduCtrl[DTU_SISO].Flag.DPDOnOff_Lte18_S = SET;
			rval = TRUE;
		break;
		case Aid_DPDReset_Lte18_S:
			g_OduCtrl[DTU_SISO].DPDReset_Lte18_S = AID_Value[0];	
			g_OduCtrl[DTU_SISO].Flag.DPDReset_Lte18_S = SET;
			rval = TRUE;
		break;
		
		case Aid_DPDOnOff_Lte18_M:
			g_OduCtrl[DTU_MIMO].DPDOnOff_Lte18_M = AID_Value[0];	
			g_OduCtrl[DTU_MIMO].Flag.DPDOnOff_Lte18_M = SET;
			rval = TRUE;
		break;
		case Aid_DPDReset_Lte18_M:
			g_OduCtrl[DTU_MIMO].DPDReset_Lte18_M = AID_Value[0];	
			g_OduCtrl[DTU_MIMO].Flag.DPDReset_Lte18_M = SET;
			rval = TRUE;
		break;

		case Aid_AmpFeedBackPwrOffset:
		{
			INT16S FwdOffsetVal = 0 ;	

			for ( i = 0; i < PAU_MAX; i++)
			{
				FwdOffsetVal = (INT8S)AID_Value[i];

				g_PauCtrl[i].Amp_Threshold.Fb0PwrOffset[0] = FwdOffsetVal >> 8;	
				g_PauCtrl[i].Amp_Threshold.Fb0PwrOffset[1] = FwdOffsetVal;	
				g_PauCtrl[i].Amp_Threshold.Flag.Fb0PwrOffset = AmpUseFlagReturnFunc(i);
			}	
			rval = TRUE;
		}
		break;

		case Aid_AmpFeedBackAtt:
		{
			for ( i = 0; i < PAU_MAX; i++)
			{
				g_PauCtrl[i].Amp_TRxPath.Fb0Attn = AID_Value[i];	
				g_PauCtrl[i].Amp_TRxPath.Flag.Fb0Attn = AmpUseFlagReturnFunc(i);
			}
			rval = TRUE;
		}
		break;

		case Aid_AmpFeedBackAttOffset:
		{
			for ( i = 0; i < PAU_MAX; i++)
			{
				g_PauCtrl[i].Amp_TRxPath.Fb0OffsetAttn = AID_Value[i];	
				g_PauCtrl[i].Amp_TRxPath.Flag.Fb0OffsetAttn = AmpUseFlagReturnFunc(i);
			}
			rval = TRUE;
		}
		break;		

		case Aid_DPDOnOff_Lte21_S:
			g_OduCtrl[DTU_SISO].DPDOnOff_Lte21_S = AID_Value[0];	
			g_OduCtrl[DTU_SISO].Flag.DPDOnOff_Lte21_S = SET;
			rval = TRUE;
		break;
		case Aid_DPDOnOff_Lte21_M:
			g_OduCtrl[DTU_MIMO].DPDOnOff_Lte21_M = AID_Value[0];	
			g_OduCtrl[DTU_MIMO].Flag.DPDOnOff_Lte21_M = SET;
			rval = TRUE;
		break;

		case Aid_DPDOnOff_Lte26_S:
			g_OduCtrl[DTU_SISO].DPDOnOff_Lte26_S = AID_Value[0];	
			g_OduCtrl[DTU_SISO].Flag.DPDOnOff_Lte26_S = SET;
			rval = TRUE;
		break;
		case Aid_DPDOnOff_Lte26_M:
			g_OduCtrl[DTU_MIMO].DPDOnOff_Lte26_M = AID_Value[0];	
			g_OduCtrl[DTU_MIMO].Flag.DPDOnOff_Lte26_M = SET;
			rval = TRUE;
		break;


		case Aid_DPDReset_Lte21_S:
			g_OduCtrl[DTU_SISO].DPDReset_Lte21_S = AID_Value[0];	
			g_OduCtrl[DTU_SISO].Flag.DPDReset_Lte21_S = SET;
			rval = TRUE;
		break;
		case Aid_DPDReset_Lte21_M:
			g_OduCtrl[DTU_MIMO].DPDReset_Lte21_M = AID_Value[0];	
			g_OduCtrl[DTU_MIMO].Flag.DPDReset_Lte21_M = SET;
			rval = TRUE;
		break;

		case Aid_DPDReset_Lte26_S:
			g_OduCtrl[DTU_SISO].DPDReset_Lte26_S = AID_Value[0];	
			g_OduCtrl[DTU_SISO].Flag.DPDReset_Lte26_S = SET;
			rval = TRUE;
		break;
		case Aid_DPDReset_Lte26_M:
			g_OduCtrl[DTU_MIMO].DPDReset_Lte26_M = AID_Value[0];	
			g_OduCtrl[DTU_MIMO].Flag.DPDReset_Lte26_M = SET;
			rval = TRUE;
		break;
		

		case Aid_FwdFPGADelaySet_Lte21_S:
			memcpy((INT8U *)&g_OduCtrl[DTU_SISO].FwdFPGADelaySet_Lte21_S[0], (INT8U *)AID_Value, 2);
			g_OduCtrl[DTU_SISO].Flag.FwdFPGADelaySet_Lte21_S = SET;
			rval = TRUE;
		break;
		case Aid_FwdFPGADelaySet_Lte21_M:
			memcpy((INT8U *)&g_OduCtrl[DTU_MIMO].FwdFPGADelaySet_Lte21_M[0], (INT8U *)AID_Value, 2);
			g_OduCtrl[DTU_MIMO].Flag.FwdFPGADelaySet_Lte21_M = SET;
			rval = TRUE;
		break;
		case Aid_FwdFPGADelaySet_Lte26_20M_S:
			memcpy((INT8U *)&g_OduCtrl[DTU_SISO].FwdFPGADelaySet_Lte26_20M_S[0], (INT8U *)AID_Value, 2);
			g_OduCtrl[DTU_SISO].Flag.FwdFPGADelaySet_Lte26_20M_S = SET;
			rval = TRUE;
		break;
		case Aid_FwdFPGADelaySet_Lte26_20M_M:
			memcpy((INT8U *)&g_OduCtrl[DTU_MIMO].FwdFPGADelaySet_Lte26_20M_M[0], (INT8U *)AID_Value, 2);
			g_OduCtrl[DTU_MIMO].Flag.FwdFPGADelaySet_Lte26_20M_M = SET;
			rval = TRUE;
		break;

		case Aid_Rvs0FPGADelaySet_Lte21_S:
			memcpy((INT8U *)&g_OduCtrl[DTU_SISO].RvsFPGADelaySet_Lte21_S[0], (INT8U *)AID_Value, 2);
			g_OduCtrl[DTU_SISO].Flag.RvsFPGADelaySet_Lte21_S = SET;
			rval = TRUE;
		break;
		case Aid_Rvs1FPGADelaySet_Lte21_M:
			memcpy((INT8U *)&g_OduCtrl[DTU_MIMO].RvsFPGADelaySet_Lte21_M[0], (INT8U *)AID_Value, 2);
			g_OduCtrl[DTU_MIMO].Flag.RvsFPGADelaySet_Lte21_M = SET;
			rval = TRUE;
		break;
		case Aid_Rvs0FPGADelaySet_Lte26_20M_S:
			memcpy((INT8U *)&g_OduCtrl[DTU_SISO].RvsFPGADelaySet_Lte26_20M_S[0], (INT8U *)AID_Value, 2);
			g_OduCtrl[DTU_SISO].Flag.RvsFPGADelaySet_Lte26_20M_S = SET;
			rval = TRUE;
		break;
		case Aid_Rvs1FPGADelaySet_Lte26_20M_M:
			memcpy((INT8U *)&g_OduCtrl[DTU_MIMO].RvsFPGADelaySet_Lte26_20M_M[0], (INT8U *)AID_Value, 2);
			g_OduCtrl[DTU_MIMO].Flag.RvsFPGADelaySet_Lte26_20M_M = SET;
			rval = TRUE;
		break;

		//2016-07-20 check?
		case Aid_OptReset:
			Sts->OptReset[DTU_SISO] = AID_Value[0];
			Sts->OptReset[DTU_MIMO] = AID_Value[1];

		//2017-04-28 Dtu Reset
			if (GetiRoRcuType() == __MiBOS_IRO_MIMO) 
			{
				//Mimo
				if (AID_Value[1] == 0x00)	//0x00 : Reset
				{
					g_SysSts->DtuReset[DTU_MIMO] = TRUE;
				}
				else	//0x01 : Normal, 0x02 : PSU Reset
				{
					g_OduCtrl[DTU_MIMO].OptReset[0] = AID_Value[0];
					g_OduCtrl[DTU_MIMO].OptReset[1] = AID_Value[1];
					g_OduCtrl[DTU_MIMO].Flag.OptReset = SET;
					sys_sleep(500);
					g_SysSts->DtuReset[DTU_MIMO] = FALSE;		//2017-04-28 Dtu Reset
				}
			}
			else g_SysSts->DtuReset[DTU_MIMO] = FALSE;
			
			//Siso
			if (AID_Value[0] == 0x00)	//0x00 : Reset
			{
				g_SysSts->DtuReset[DTU_SISO] = TRUE;
			}
			else	//0x01 : Normal, 0x02 : PSU Reset
			{
				g_OduCtrl[DTU_SISO].OptReset[0] = AID_Value[0];
				g_OduCtrl[DTU_SISO].OptReset[1] = AID_Value[1];
				g_OduCtrl[DTU_SISO].Flag.OptReset = SET;
				g_SysSts->DtuReset[DTU_SISO] = FALSE;		
			}

#ifdef NEVER	//2017-04-28 Dtu Reset
			g_OduCtrl[DTU_MIMO].OptReset[0] = AID_Value[0];
			g_OduCtrl[DTU_MIMO].OptReset[1] = AID_Value[1];
			g_OduCtrl[DTU_MIMO].Flag.OptReset = SET;
			sys_sleep(500);
			g_OduCtrl[DTU_SISO].OptReset[0] = AID_Value[0];
			g_OduCtrl[DTU_SISO].OptReset[1] = AID_Value[1];
			g_OduCtrl[DTU_SISO].Flag.OptReset = SET;
			//OduReset();
#endif /* NEVER */
			rval = TRUE;
		break;		
		
		case Aid_DigitalBDReset:	
			Sts->OptReset[DTU_SISO] = AID_Value[0];
			Sts->OptReset[DTU_MIMO] = AID_Value[0];

		//2017-04-28 Dtu Reset
			if (GetiRoRcuType() == __MiBOS_IRO_MIMO)
			{
				//Mimo
				if (AID_Value[0] == 0x00)	//0x00 : Reset
				{
					g_SysSts->DtuReset[DTU_MIMO] = TRUE;
				}
				else	//0x01 : Normal, 0x02 : PSU Reset
				{
					g_OduCtrl[DTU_MIMO].OptReset[0] = AID_Value[0];
					g_OduCtrl[DTU_MIMO].OptReset[1] = AID_Value[0];
					g_OduCtrl[DTU_MIMO].Flag.OptReset = SET;
					sys_sleep(500);
					g_SysSts->DtuReset[DTU_MIMO] = FALSE;		//2017-04-28 Dtu Reset
				}
			}
			else g_SysSts->DtuReset[DTU_MIMO] = FALSE;
			
			//Siso
			if (AID_Value[0] == 0x00)	//0x00 : Reset
			{
				g_SysSts->DtuReset[DTU_SISO] = TRUE;
			}
			else	//0x01 : Normal, 0x02 : PSU Reset
			{
				g_OduCtrl[DTU_SISO].OptReset[0] = AID_Value[0];
				g_OduCtrl[DTU_SISO].OptReset[1] = AID_Value[0];
				g_OduCtrl[DTU_SISO].Flag.OptReset = SET;
				g_SysSts->DtuReset[DTU_SISO] = FALSE;		
			}


#ifdef NEVER	//2017-04-28 Dtu Reset
			g_OduCtrl[DTU_MIMO].OptReset[0] = AID_Value[0];
			g_OduCtrl[DTU_MIMO].OptReset[1] = AID_Value[0];
			g_OduCtrl[DTU_MIMO].Flag.OptReset = SET;
			sys_sleep(500);
			g_OduCtrl[DTU_SISO].OptReset[0] = AID_Value[0];
			g_OduCtrl[DTU_SISO].OptReset[1] = AID_Value[0];
			g_OduCtrl[DTU_SISO].Flag.OptReset = SET;
			//OduReset();
#endif /* NEVER */
			rval = TRUE;
		break;		

		case Aid_iRoInstallInformation:
		{
			memcpy((INT8U *)&Sts->iRoInstallInformation, AID_Value, 40);
			for ( i = 0; i < 40; i++) WriteEEprom(iRoInstallInformationBp + i, AID_Value[i]);
		}
		break;
					
		case Aid_Rvs0InPwrOffset:
		{
			INT16S OffsetVal = 0;

			for ( i = 0; i < PAU_MAX; i++)
			{
				OffsetVal = (INT8S)AID_Value[i];
				OffsetVal = OffsetVal * 5;
				g_PauCtrl[i].Amp_Threshold.Rx0InPwrOffset[0] = OffsetVal >> 8;	
				g_PauCtrl[i].Amp_Threshold.Rx0InPwrOffset[1] = OffsetVal;	
				g_PauCtrl[i].Amp_Threshold.Flag.Rx0InPwrOffset = AmpUseFlagReturnFunc(i);
			}
			rval = TRUE;
		}
		break;

		case Aid_Rvs0InALCLvl:
			for ( i = 0; i < PAU_MAX; i++)
			{
				IntegerdotDecimalTo_0dot1dB((INT8U *)&AID_Value[(i*2)], (INT8U *)&g_PauCtrl[i].Amp_TRxPath.Rx0AlcLvl[0]);
				g_PauCtrl[i].Amp_TRxPath.Flag.Rx0AlcLvl = AmpUseFlagReturnFunc(i);
			}
			rval = TRUE;
		break;
		

		case Aid_Rvs0InALCOnOff:
			for ( i = 0; i < PAU_MAX; i++)
			{
				g_PauCtrl[i].Amp_TRxPath.Rx0AlcOnOff = AID_Value[i];	
				g_PauCtrl[i].Amp_TRxPath.Flag.Rx0AlcOnOff = AmpUseFlagReturnFunc(i);
			}			
			rval = TRUE;
		break;


		case Aid_Rvs0SDLvl:
			for ( i = 0; i < PAU_MAX; i++)
			{
				IntegerdotDecimalTo_0dot1dB((INT8U *)&AID_Value[(i*2)], (INT8U *)&g_PauCtrl[i].Amp_TRxPath.Rx0SDLvl[0]);
				g_PauCtrl[i].Amp_TRxPath.Flag.Rx0SDLvl = AmpUseFlagReturnFunc(i);
			}		
			rval = TRUE;
		break;

		case Aid_Rvs0Attn:
			for ( i = 0; i < PAU_MAX; i++)
			{
				g_PauCtrl[i].Amp_TRxPath.Rx0Attn = AID_Value[i];	
				g_PauCtrl[i].Amp_TRxPath.Flag.Rx0Attn = AmpUseFlagReturnFunc(i);
			}			
			rval = TRUE;
		break;
		case Aid_Rvs0OffsetAttn:
			for ( i = 0; i < PAU_MAX; i++)
			{
				g_PauCtrl[i].Amp_TRxPath.Rx0OffsetAttn = AID_Value[i];	
				g_PauCtrl[i].Amp_TRxPath.Flag.Rx0OffsetAttn = AmpUseFlagReturnFunc(i);
			}			
			rval = TRUE;
		break;

		case Aid_Rvs1InPwrOffset:	//10M
		{
			INT16S OffsetVal = 0;

			OffsetVal = (INT8S)AID_Value[0];
			OffsetVal = OffsetVal * 5;
			g_PauCtrl[PAU_LTE26_S_INX].Amp_Threshold.Rx1InPwrOffset[0] = OffsetVal >> 8;	
			g_PauCtrl[PAU_LTE26_S_INX].Amp_Threshold.Rx1InPwrOffset[1] = OffsetVal;	
			g_PauCtrl[PAU_LTE26_S_INX].Amp_Threshold.Flag.Rx1InPwrOffset = AmpUseFlagReturnFunc(PAU_LTE26_S_INX);

			OffsetVal = (INT8S)AID_Value[1];
			OffsetVal = OffsetVal * 5;
			g_PauCtrl[PAU_LTE26_M_INX].Amp_Threshold.Rx1InPwrOffset[0] = OffsetVal >> 8;	
			g_PauCtrl[PAU_LTE26_M_INX].Amp_Threshold.Rx1InPwrOffset[1] = OffsetVal;	
			g_PauCtrl[PAU_LTE26_M_INX].Amp_Threshold.Flag.Rx1InPwrOffset = AmpUseFlagReturnFunc(PAU_LTE26_M_INX);
			rval = TRUE;
		}
		break;

		case Aid_Rvs1InALCLvl:	//10M
			IntegerdotDecimalTo_0dot1dB((INT8U *)&AID_Value[0], (INT8U *)&g_PauCtrl[PAU_LTE26_S_INX].Amp_TRxPath.Rx1AlcLvl[0]);
			g_PauCtrl[PAU_LTE26_S_INX].Amp_TRxPath.Flag.Rx1AlcLvl = AmpUseFlagReturnFunc(PAU_LTE26_S_INX);
		
			IntegerdotDecimalTo_0dot1dB((INT8U *)&AID_Value[2], (INT8U *)&g_PauCtrl[PAU_LTE26_M_INX].Amp_TRxPath.Rx1AlcLvl[0]);
			g_PauCtrl[PAU_LTE26_M_INX].Amp_TRxPath.Flag.Rx1AlcLvl = AmpUseFlagReturnFunc(PAU_LTE26_M_INX);
			rval = TRUE;
		break;
		

		case Aid_Rvs1InALCOnOff:	//10M
			g_PauCtrl[PAU_LTE26_S_INX].Amp_TRxPath.Rx1AlcOnOff = AID_Value[0];	
			g_PauCtrl[PAU_LTE26_S_INX].Amp_TRxPath.Flag.Rx1AlcOnOff = AmpUseFlagReturnFunc(PAU_LTE26_S_INX);

			g_PauCtrl[PAU_LTE26_M_INX].Amp_TRxPath.Rx1AlcOnOff = AID_Value[1];	
			g_PauCtrl[PAU_LTE26_M_INX].Amp_TRxPath.Flag.Rx1AlcOnOff = AmpUseFlagReturnFunc(PAU_LTE26_M_INX);
			rval = TRUE;
		break;


		case Aid_Rvs1SDLvl:	//10M
			IntegerdotDecimalTo_0dot1dB((INT8U *)&AID_Value[0], (INT8U *)&g_PauCtrl[PAU_LTE26_S_INX].Amp_TRxPath.Rx1SDLvl[0]);
			g_PauCtrl[PAU_LTE26_S_INX].Amp_TRxPath.Flag.Rx1SDLvl = AmpUseFlagReturnFunc(PAU_LTE26_S_INX);
		
			IntegerdotDecimalTo_0dot1dB((INT8U *)&AID_Value[2], (INT8U *)&g_PauCtrl[PAU_LTE26_M_INX].Amp_TRxPath.Rx1SDLvl[0]);
			g_PauCtrl[PAU_LTE26_M_INX].Amp_TRxPath.Flag.Rx1SDLvl = AmpUseFlagReturnFunc(PAU_LTE26_M_INX);
			rval = TRUE;
		break;

		case Aid_Rvs1Attn:	//10M
			g_PauCtrl[PAU_LTE26_S_INX].Amp_TRxPath.Rx1Attn = AID_Value[0];	
			g_PauCtrl[PAU_LTE26_S_INX].Amp_TRxPath.Flag.Rx1Attn = AmpUseFlagReturnFunc(PAU_LTE26_S_INX);

			g_PauCtrl[PAU_LTE26_M_INX].Amp_TRxPath.Rx1Attn = AID_Value[1];	
			g_PauCtrl[PAU_LTE26_M_INX].Amp_TRxPath.Flag.Rx1Attn = AmpUseFlagReturnFunc(PAU_LTE26_M_INX);
			rval = TRUE;
		break;
		case Aid_Rvs1OffsetAttn:	//10M
			g_PauCtrl[PAU_LTE26_S_INX].Amp_TRxPath.Rx1OffsetAttn = AID_Value[0];	
			g_PauCtrl[PAU_LTE26_S_INX].Amp_TRxPath.Flag.Rx1OffsetAttn = AmpUseFlagReturnFunc(PAU_LTE26_S_INX);
		
			g_PauCtrl[PAU_LTE26_M_INX].Amp_TRxPath.Rx1OffsetAttn = AID_Value[1];	
			g_PauCtrl[PAU_LTE26_M_INX].Amp_TRxPath.Flag.Rx1OffsetAttn = AmpUseFlagReturnFunc(PAU_LTE26_M_INX);
			rval = TRUE;
		break;

		case Aid_FwdPwrOffset:
		{
			INT16S FwdOffsetVal = 0 ;	

			for ( i = 0; i < PAU_MAX; i++)
			{
				FwdOffsetVal = (INT8S)AID_Value[i];

				g_PauCtrl[i].Amp_Threshold.TxPwrOffset[0] = FwdOffsetVal >> 8;	
				g_PauCtrl[i].Amp_Threshold.TxPwrOffset[1] = FwdOffsetVal;	
				g_PauCtrl[i].Amp_Threshold.Flag.TxPwrOffset = AmpUseFlagReturnFunc(i);
			}	
			rval = TRUE;
		}
		break;

		case Aid_FwdOffsetAttn:
		{
			memcpy((INT8U *)&g_OduCtrl[DTU_SISO].FwdOffsetAttn.WLte21_S, (INT8U *)&AID_Value[0], 4);
			memcpy((INT8U *)&g_OduCtrl[DTU_MIMO].FwdOffsetAttn.WLte21_M, (INT8U *)&AID_Value[4], 4);
			
			g_OduCtrl[DTU_SISO].Flag.FwdOffsetAttn = SET;
			g_OduCtrl[DTU_MIMO].Flag.FwdOffsetAttn = SET;
			rval = TRUE;
		}
		break;

#if 0
		case Aid_FwdOffsetAttn:
		{
			for ( i = 0; i < PAU_MAX; i++)
			{
				g_PauCtrl[i].Amp_TRxPath.Tx0OffsetAttn = AID_Value[i];	
				g_PauCtrl[i].Amp_TRxPath.Flag.Tx0OffsetAttn = AmpUseFlagReturnFunc(i);
			}
			rval = TRUE;
		}
		break;
#endif
		case Aid_FwdFPGADelaySet_Lte08_S:
			memcpy((INT8U *)&g_OduCtrl[DTU_SISO].FwdFPGADelaySet_Lte08_S[0], (INT8U *)AID_Value, 2);
			g_OduCtrl[DTU_SISO].Flag.FwdFPGADelaySet_Lte08_S = SET;
			rval = TRUE;
		break;
		case Aid_FwdFPGADelaySet_Lte08_M:
			memcpy((INT8U *)&g_OduCtrl[DTU_MIMO].FwdFPGADelaySet_Lte08_M[0], (INT8U *)AID_Value, 2);
			g_OduCtrl[DTU_MIMO].Flag.FwdFPGADelaySet_Lte08_M = SET;
			rval = TRUE;
		break;
		case Aid_FwdFPGADelaySet_Lte18_S:
			memcpy((INT8U *)&g_OduCtrl[DTU_SISO].FwdFPGADelaySet_Lte18_S[0], (INT8U *)AID_Value, 2);
			g_OduCtrl[DTU_SISO].Flag.FwdFPGADelaySet_Lte18_S = SET;
			rval = TRUE;
		break;
		case Aid_FwdFPGADelaySet_Lte18_M:
			memcpy((INT8U *)&g_OduCtrl[DTU_MIMO].FwdFPGADelaySet_Lte18_M[0], (INT8U *)AID_Value, 2);
			g_OduCtrl[DTU_MIMO].Flag.FwdFPGADelaySet_Lte18_M = SET;
			rval = TRUE;
		break;		

		case Aid_RvsFPGADelaySet_Lte08_S:
			memcpy((INT8U *)&g_OduCtrl[DTU_SISO].RvsFPGADelaySet_Lte08_S[0], (INT8U *)AID_Value, 2);
			g_OduCtrl[DTU_SISO].Flag.RvsFPGADelaySet_Lte08_S = SET;
			rval = TRUE;
		break;
		case Aid_RvsFPGADelaySet_Lte08_M:
			memcpy((INT8U *)&g_OduCtrl[DTU_MIMO].RvsFPGADelaySet_Lte08_M[0], (INT8U *)AID_Value, 2);
			g_OduCtrl[DTU_MIMO].Flag.RvsFPGADelaySet_Lte08_M = SET;
			rval = TRUE;
		break;
		case Aid_RvsFPGADelaySet_Lte18_S:
			memcpy((INT8U *)&g_OduCtrl[DTU_SISO].RvsFPGADelaySet_Lte18_S[0], (INT8U *)AID_Value, 2);
			g_OduCtrl[DTU_SISO].Flag.RvsFPGADelaySet_Lte18_S = SET;
			rval = TRUE;
		break;
		case Aid_RvsFPGADelaySet_Lte18_M:
			memcpy((INT8U *)&g_OduCtrl[DTU_MIMO].RvsFPGADelaySet_Lte18_M[0], (INT8U *)AID_Value, 2);
			g_OduCtrl[DTU_MIMO].Flag.RvsFPGADelaySet_Lte18_M = SET;
			rval = TRUE;
		break;

		case Aid_AmpStsRx0PllFreq:
			for ( i = 0; i < PAU_MAX; i++)
			{
				memcpy((INT8U *)&g_PauCtrl[i].Amp_TRxPath.Rx0PllFreq[0], (INT8U *)&AID_Value[(i*4)], 4);
				g_PauCtrl[i].Amp_TRxPath.Flag.Rx0PllFreq = AmpUseFlagReturnFunc(i);
			}	
			rval = TRUE;
		break;		

		case Aid_AmpStsRx1PllFreq:
			memcpy((INT8U *)&g_PauCtrl[PAU_LTE26_S_INX].Amp_TRxPath.Rx1PllFreq, (INT8U *)&AID_Value[0], 4);
			g_PauCtrl[PAU_LTE26_S_INX].Amp_TRxPath.Flag.Rx1PllFreq = AmpUseFlagReturnFunc(PAU_LTE26_S_INX);

			memcpy((INT8U *)&g_PauCtrl[PAU_LTE26_M_INX].Amp_TRxPath.Rx1PllFreq, (INT8U *)&AID_Value[4], 4);
			g_PauCtrl[PAU_LTE26_M_INX].Amp_TRxPath.Flag.Rx1PllFreq = AmpUseFlagReturnFunc(PAU_LTE26_M_INX);
			rval = TRUE;
		break;					


		case Aid_AmpThresholdOverTempLmt:
			for ( i = 0; i < PAU_MAX; i++)
			{
				IntegerdotDecimalTo_0dot1dB((INT8U *)&AID_Value[(i*2)], (INT8U *)&g_PauCtrl[i].Amp_Threshold.OverTempLmt[0]);
				g_PauCtrl[i].Amp_Threshold.Flag.OverTempLmt = AmpUseFlagReturnFunc(i);
			}			
			rval = TRUE;
		break;

		case Aid_AmpThresholdOverTempRecovery:
			for ( i = 0; i < PAU_MAX; i++)
			{
				IntegerdotDecimalTo_0dot1dB((INT8U *)&AID_Value[(i*2)], (INT8U *)&g_PauCtrl[i].Amp_Threshold.OverTempRecoveryLmt[0]);
				g_PauCtrl[i].Amp_Threshold.Flag.OverTempRecoveryLmt = AmpUseFlagReturnFunc(i);
			}			
			rval = TRUE;
		break;
		
		case Aid_AmpThresholdOverPwrLmt:
			for ( i = 0; i < PAU_MAX; i++)
			{
				IntegerdotDecimalTo_0dot1dB((INT8U *)&AID_Value[(i*2)], (INT8U *)&g_PauCtrl[i].Amp_Threshold.OverPowerLmt[0]);
				g_PauCtrl[i].Amp_Threshold.Flag.OverPowerLmt = AmpUseFlagReturnFunc(i);
			}			
			rval = TRUE;
		break;

		case Aid_AmpThresholdReturnLossLmt:
			for ( i = 0; i < PAU_MAX; i++)
			{
				IntegerdotDecimalTo_0dot1dB((INT8U *)&AID_Value[(i*2)], (INT8U *)&g_PauCtrl[i].Amp_Threshold.ReturnLossLmt[0]);
				g_PauCtrl[i].Amp_Threshold.Flag.ReturnLossLmt = AmpUseFlagReturnFunc(i);
			}
			rval = TRUE;
		break;

		case Aid_AmpThresholdReturnLossRecovery:
			for ( i = 0; i < PAU_MAX; i++)
			{
				IntegerdotDecimalTo_0dot1dB((INT8U *)&AID_Value[(i*2)], (INT8U *)&g_PauCtrl[i].Amp_Threshold.ReturnLossRecoveryLmt[0]);
				g_PauCtrl[i].Amp_Threshold.Flag.ReturnLossRecoveryLmt = AmpUseFlagReturnFunc(i);
			}
			rval = TRUE;
		break;			

		case Aid_AmpFwdDelayOffset:
		{
			for ( i = 0; i < PAU_MAX; i++)
			{
				memcpy((INT8U *)&g_PauCtrl[i].Amp_Threshold.Tx0DelayOffset[0], (INT8U *)&AID_Value[(i*2)], 2);
				g_PauCtrl[i].Amp_Threshold.Flag.Tx0DelayOffset = AmpUseFlagReturnFunc(i);
			}			
			rval = TRUE;
		}
		break;

		case Aid_DigFwdDelayOffset:
		{
			for ( i = 0; i < PAU_MAX; i++)
			{
				if ( i <=  PAU_LTE26_S_INX)
				{
					*((INT8U *)&(g_OduCtrl[DTU_SISO].DigFwdDelayOffset) + ((i*2) + 0)) = AID_Value[((i*2) + 0)];
					*((INT8U *)&(g_OduCtrl[DTU_SISO].DigFwdDelayOffset) + ((i*2) + 1)) = AID_Value[((i*2) + 1)];
				}
				else
				{
					*((INT8U *)&(g_OduCtrl[DTU_MIMO].DigFwdDelayOffset) + ((i*2) + 0)) = AID_Value[((i*2) + 0)];
					*((INT8U *)&(g_OduCtrl[DTU_MIMO].DigFwdDelayOffset) + ((i*2) + 1)) = AID_Value[((i*2) + 1)];
				}
			}				
			
			g_OduCtrl[DTU_SISO].Flag.DigFwdDelayOffset = SET;
			g_OduCtrl[DTU_MIMO].Flag.DigFwdDelayOffset = SET;
			rval = TRUE;
		}
		break;		

		case Aid_AmpRvs0DelayOffset:
		{
			for ( i = 0; i < PAU_MAX; i++)
			{
				memcpy((INT8U *)&g_PauCtrl[i].Amp_Threshold.Rx0DelayOffset, (INT8U *)&AID_Value[(i*2)], 2);
				g_PauCtrl[i].Amp_Threshold.Flag.Rx0DelayOffset = AmpUseFlagReturnFunc(i);
			}			
			rval = TRUE;
		}		
		break;

		case Aid_AmpRvs1DelayOffset:	// 10M

		
			memcpy((INT8U *)&g_PauCtrl[PAU_LTE26_S_INX].Amp_Threshold.Rx1DelayOffset, (INT8U *)&AID_Value[6], 2);
			g_PauCtrl[PAU_LTE26_S_INX].Amp_Threshold.Flag.Rx1DelayOffset = AmpUseFlagReturnFunc(PAU_LTE26_S_INX);
			
			memcpy((INT8U *)&g_PauCtrl[PAU_LTE26_M_INX].Amp_Threshold.Rx1DelayOffset, (INT8U *)&AID_Value[8], 2);
			g_PauCtrl[PAU_LTE26_M_INX].Amp_Threshold.Flag.Rx1DelayOffset = AmpUseFlagReturnFunc(PAU_LTE26_M_INX);
			rval = TRUE;
		break;
		
		case Aid_DigRvs0DelayOffset:
		{
			for ( i = 0; i < PAU_MAX; i++)
			{
				if ( i <=  PAU_LTE26_S_INX)
				{
					*((INT8U *)&(g_OduCtrl[DTU_SISO].DigRvs0DelayOffset) + ((i*2) + 0)) = AID_Value[((i*2) + 0)];
					*((INT8U *)&(g_OduCtrl[DTU_SISO].DigRvs0DelayOffset) + ((i*2) + 1)) = AID_Value[((i*2) + 1)];
				}
				else
				{
					*((INT8U *)&(g_OduCtrl[DTU_MIMO].DigRvs0DelayOffset) + ((i*2) + 0)) = AID_Value[((i*2) + 0)];
					*((INT8U *)&(g_OduCtrl[DTU_MIMO].DigRvs0DelayOffset) + ((i*2) + 1)) = AID_Value[((i*2) + 1)];
				}			
			}				
			g_OduCtrl[DTU_SISO].Flag.DigRvs0DelayOffset = SET;
			g_OduCtrl[DTU_MIMO].Flag.DigRvs0DelayOffset = SET;
			rval = TRUE;
		}
		break;

		case Aid_DigRvs1DelayOffset:
		{
			g_OduCtrl[DTU_SISO].DigRvs1DelayOffset.Lte26_10M_S[0] = AID_Value[6];
			g_OduCtrl[DTU_SISO].DigRvs1DelayOffset.Lte26_10M_S[1] = AID_Value[7];

			g_OduCtrl[DTU_MIMO].DigRvs1DelayOffset.Lte26_10M_M[0] = AID_Value[8];
			g_OduCtrl[DTU_MIMO].DigRvs1DelayOffset.Lte26_10M_M[1] = AID_Value[9];
		
			g_OduCtrl[DTU_SISO].Flag.DigRvs1DelayOffset = SET;
			g_OduCtrl[DTU_MIMO].Flag.DigRvs1DelayOffset = SET;
			rval = TRUE;
		}
		break;

		case Aid_Rvs0OutPwrOffset:
		{
			INT16S OffsetVal = 0;
			for ( i = 0; i < PAU_MAX; i++)
			{
				OffsetVal = (INT8S)AID_Value[i];
				OffsetVal = OffsetVal * 5;
				g_PauCtrl[i].Amp_Threshold.Rx0OutPwrOffset[0] = OffsetVal >> 8;	
				g_PauCtrl[i].Amp_Threshold.Rx0OutPwrOffset[1] = OffsetVal;	
				g_PauCtrl[i].Amp_Threshold.Flag.Rx0OutPwrOffset = AmpUseFlagReturnFunc(i);
			}
			rval = TRUE;
		}		
		break;
		case Aid_Rvs1OutPwrOffset:
		{
			INT16S OffsetVal = 0;
			
			OffsetVal = (INT8S)AID_Value[0];
			OffsetVal = OffsetVal * 5;
			g_PauCtrl[PAU_LTE26_S_INX].Amp_Threshold.Rx1OutPwrOffset[0] = OffsetVal >> 8;	
			g_PauCtrl[PAU_LTE26_S_INX].Amp_Threshold.Rx1OutPwrOffset[1] = OffsetVal;	
			g_PauCtrl[PAU_LTE26_S_INX].Amp_Threshold.Flag.Rx1OutPwrOffset = AmpUseFlagReturnFunc(PAU_LTE26_S_INX);
			
			OffsetVal = (INT8S)AID_Value[1];
			OffsetVal = OffsetVal * 5;
			g_PauCtrl[PAU_LTE26_M_INX].Amp_Threshold.Rx1OutPwrOffset[0] = OffsetVal >> 8;	
			g_PauCtrl[PAU_LTE26_M_INX].Amp_Threshold.Rx1OutPwrOffset[1] = OffsetVal;	
			g_PauCtrl[PAU_LTE26_M_INX].Amp_Threshold.Flag.Rx1OutPwrOffset = AmpUseFlagReturnFunc(PAU_LTE26_M_INX);
			
			rval = TRUE;
		}		
		break;

		case Aid_RemoteType:
		{
			INT8U RemoteType = AID_Value[0];
			
			if (RemoteType == __MiBOS_IRO_SISO)
			{
				Sts->RepeaterType[0] = HIBYTE(__TYPE_MiBOS_IRO_SISO);
				Sts->RepeaterType[1] = LOBYTE(__TYPE_MiBOS_IRO_SISO);
				Sts->RemoteType = RemoteType;	//2017-06-21	
				WriteEEprom(Bp_RemoteType, Sts->RemoteType);	//2017-06-21	
				memset((INT8U*)&g_IRoSts->FpgaIP[DTU_MIMO][0], 0x00, 4); 
				memset((INT8U*)&g_IRoSts->FpagMac[DTU_MIMO][0], 0x00, 6); 				
			}
			else if (RemoteType == __MiBOS_IRO_MIMO)
			{
				Sts->RepeaterType[0] = HIBYTE(__TYPE_MiBOS_IRO_MIMO);
				Sts->RepeaterType[1] = LOBYTE(__TYPE_MiBOS_IRO_MIMO);
				Sts->RemoteType = __MiBOS_IRO_MIMO;	//2017-06-21	
				WriteEEprom(Bp_RemoteType, Sts->RemoteType);	//2017-06-21	

				memcpy((INT8U*)&g_IRoSts->FpgaIP[DTU_MIMO][0], (INT8U*)&g_SysSts->IPSts.ODUIp[DTU_MIMO].IpAddr, 4); 
			}
			else if (RemoteType == __MiBOS_IRO_MIMO_FILTER)		//2017-02-20
			{
				Sts->RepeaterType[0] = HIBYTE(__TYPE_MiBOS_IRO_MIMO_FILTER);
				Sts->RepeaterType[1] = LOBYTE(__TYPE_MiBOS_IRO_MIMO_FILTER);
				Sts->RemoteType = __MiBOS_IRO_MIMO_FILTER;		//2017-06-21	
				WriteEEprom(Bp_RemoteType, Sts->RemoteType);	//2017-06-21	

				memcpy((INT8U*)&g_IRoSts->FpgaIP[DTU_MIMO][0], (INT8U*)&g_SysSts->IPSts.ODUIp[DTU_MIMO].IpAddr, 4); 
			}
			
#ifdef NEVER	//2016-08-29
			g_OduCtrl[DTU_SISO].RemoteType[RMT_TYPE_DTU_S_INX] = AID_Value[1];
			g_OduCtrl[DTU_MIMO].RemoteType[RMT_TYPE_DTU_M_INX] = AID_Value[2];
			
			g_OduCtrl[DTU_SISO].Flag.RemoteType = SET;
			g_OduCtrl[DTU_MIMO].Flag.RemoteType = SET;
#endif /* NEVER */
		
			
#if 0
			if ((RemoteType == __MIBOS_L60) || (RemoteType == __MIBOS))
			{
				ModuleInform->SW_Verion = __SystemVer;
				WriteEEprom(Bp_RemoteType, RemoteType);
				Initialize(FALSE);
			}			
#endif
			rval = TRUE;
		}		
		break;

#ifdef NEVER
		case Aid_Lte08FwdPathSel_Dtu:
		{
			g_OduCtrl[DTU_SISO].Lte08FwdPathSel_Dtu = AID_Value[0];
			g_OduCtrl[DTU_SISO].Flag.Lte08FwdPathSel_Dtu = SET;
			
			g_OduCtrl[DTU_MIMO].Lte08FwdPathSel_Dtu = AID_Value[0];
			g_OduCtrl[DTU_MIMO].Flag.Lte08FwdPathSel_Dtu = SET;

			//WriteEEprom(Bp_Lte08FwdPathSel, AID_Value[0]); 
			rval = TRUE;
		}
		break;
		case Aid_Lte18FwdPathSel_Dtu:
		{
			g_OduCtrl[DTU_SISO].Lte18FwdPathSel_Dtu = AID_Value[0];
			g_OduCtrl[DTU_SISO].Flag.Lte18FwdPathSel_Dtu = SET;

			g_OduCtrl[DTU_MIMO].Lte18FwdPathSel_Dtu = AID_Value[0];
			g_OduCtrl[DTU_MIMO].Flag.Lte18FwdPathSel_Dtu = SET;

			//WriteEEprom(Bp_Lte18FwdPathSel, AID_Value[0]); 
			rval = TRUE;
		}
		break;		
#endif /* NEVER */

		case Aid_CFROnOff_WLte21_S:
			g_OduCtrl[DTU_SISO].CFROnOff_WLte21_S = AID_Value[0];	
			g_OduCtrl[DTU_SISO].Flag.CFROnOff_WLte21_S = SET;
			rval = TRUE;
		break;
		case Aid_CFROnOff_WLte21_M:
			g_OduCtrl[DTU_MIMO].CFROnOff_WLte21_M = AID_Value[0];	
			g_OduCtrl[DTU_MIMO].Flag.CFROnOff_WLte21_M = SET;
			rval = TRUE;
		break;
		case Aid_CFROnOff_Lte26_S:
			g_OduCtrl[DTU_SISO].CFROnOff_Lte26_S = AID_Value[0];	
			g_OduCtrl[DTU_SISO].Flag.CFROnOff_Lte26_S = SET;
			rval = TRUE;
		break;
		case Aid_CFROnOff_Lte26_M:
			g_OduCtrl[DTU_MIMO].CFROnOff_Lte26_M = AID_Value[0];	
			g_OduCtrl[DTU_MIMO].Flag.CFROnOff_Lte26_M = SET;
			rval = TRUE;
		break;
		
		case Aid_CFRThreshold_WLte21_S:
			g_OduCtrl[DTU_SISO].CFRThreshold_WLte21_S = AID_Value[0];	
			g_OduCtrl[DTU_SISO].Flag.CFRThreshold_WLte21_S = SET;
			rval = TRUE;
		break;
		case Aid_CFRThreshold_WLte21_M:
			g_OduCtrl[DTU_MIMO].CFRThreshold_WLte21_M = AID_Value[0];	
			g_OduCtrl[DTU_MIMO].Flag.CFRThreshold_WLte21_M = SET;
			rval = TRUE;
		break;
		case Aid_CFRThreshold_Lte26_S:
			g_OduCtrl[DTU_SISO].CFRThreshold_Lte26_S = AID_Value[0];	
			g_OduCtrl[DTU_SISO].Flag.CFRThreshold_Lte26_S = SET;
			rval = TRUE;
		break;
		case Aid_CFRThreshold_Lte26_M:
			g_OduCtrl[DTU_MIMO].CFRThreshold_Lte26_M = AID_Value[0];	
			g_OduCtrl[DTU_MIMO].Flag.CFRThreshold_Lte26_M = SET;
			rval = TRUE;
		break;

		case Aid_AmpFeedBackPllFreq:			
			for ( i = 0; i < PAU_MAX; i++)
			{
				memcpy((INT8U *)&g_PauCtrl[i].Amp_TRxPath.Fb0PllFreq[0], (INT8U *)&AID_Value[(i*4)], 4);
				g_PauCtrl[i].Amp_TRxPath.Flag.Fb0PllFreq = AmpUseFlagReturnFunc(i);
			}	
			rval = TRUE;
		break;

		case Aid_DpdCoreReset:			
			g_OduCtrl[DTU_SISO].DpdCoreReset = AID_Value[0];
			g_OduCtrl[DTU_MIMO].DpdCoreReset = AID_Value[0];
			g_OduCtrl[DTU_SISO].Flag.DpdCoreReset = SET;
			g_OduCtrl[DTU_MIMO].Flag.DpdCoreReset = SET;
			rval = TRUE;
		break;	

		case Aid_AmpFwdOffsetAttn:			
			for ( i = 0; i < PAU_MAX; i++)
			{
				g_PauCtrl[i].Amp_TRxPath.Tx0OffsetAttn = AID_Value[i];
				g_PauCtrl[i].Amp_TRxPath.Flag.Tx0OffsetAttn = AmpUseFlagReturnFunc(i);
			}	
			rval = TRUE;
		break;

		case Aid_AmpAttPairOnOff:			
			for ( i = 0; i < PAU_MAX; i++)
			{
				g_PauCtrl[i].Amp_TRxPath.AttnPariOnOff = AID_Value[i];
				g_PauCtrl[i].Amp_TRxPath.Flag.AttnPariOnOff = AmpUseFlagReturnFunc(i);
			}	
			rval = TRUE;
		break;

		case Aid_BatteryChargeOnOff:			
			Sts->RcuBatteryChargeOnOff = AID_Value[0];

			if (AID_Value[0] == ENABLE) 
			{
				Agent_Lock();
				g_IRoSts->IRoAlm.BatteryFail = NORMAL;		// User Control Clear
				TimerRegist(TimerBatteryFail, BATT_FAIL_TIME);		//
				g_SysSts->AlmSts.BatteryFailStep = BATT_CHARGE_DISABLE_CTRL;
				Agent_Unlock();
			}

			if (AID_Value[0] == ENABLE)
			{
				g_PsuCtrl->BattChargeOnOff = ASC_ENABLE;
			}
			else 
			{	
				g_PsuCtrl->BattChargeOnOff = ASC_DISABLE;
				TimerRegist(TimerBatterChargeUserCtrl, BATT_USER_CTRL_TIME);		//User Off 제어시 30초 후 복구 
			}
			g_PsuCtrl->Flag.BattChargeOnOff = SET;
			
			rval = TRUE;
		break;	

		case Aid_DPDOnOff_Lte08_S:
			g_OduCtrl[DTU_SISO].DPDOnOff_Lte08_S = AID_Value[0];	
			g_OduCtrl[DTU_SISO].Flag.DPDOnOff_Lte08_S = SET;
			rval = TRUE;
		break;
		case Aid_DPDOnOff_Lte08_M:
			g_OduCtrl[DTU_MIMO].DPDOnOff_Lte08_M = AID_Value[0];	
			g_OduCtrl[DTU_MIMO].Flag.DPDOnOff_Lte08_M = SET;
			rval = TRUE;
		break;
		case Aid_DPDReset_Lte08_S:
			g_OduCtrl[DTU_SISO].DPDReset_Lte08_S = AID_Value[0];	
			g_OduCtrl[DTU_SISO].Flag.DPDReset_Lte08_S = SET;
			rval = TRUE;
		break;
		case Aid_DPDReset_Lte08_M:
			g_OduCtrl[DTU_MIMO].DPDReset_Lte08_M = AID_Value[0];	
			g_OduCtrl[DTU_MIMO].Flag.DPDReset_Lte08_M = SET;
			rval = TRUE;
		break;

		case Aid_CFROnOff_Lte08_S:
			g_OduCtrl[DTU_SISO].CFROnOff_Lte08_S = AID_Value[0];	
			g_OduCtrl[DTU_SISO].Flag.CFROnOff_Lte08_S = SET;
			rval = TRUE;
		break;
		case Aid_CFROnOff_Lte08_M:
			g_OduCtrl[DTU_MIMO].CFROnOff_Lte08_M = AID_Value[0];	
			g_OduCtrl[DTU_MIMO].Flag.CFROnOff_Lte08_M = SET;
			rval = TRUE;
		break;
		case Aid_CFROnOff_Lte18_S:
			g_OduCtrl[DTU_SISO].CFROnOff_Lte18_S = AID_Value[0];	
			g_OduCtrl[DTU_SISO].Flag.CFROnOff_Lte18_S = SET;
			rval = TRUE;
		break;
		case Aid_CFROnOff_Lte18_M:
			g_OduCtrl[DTU_MIMO].CFROnOff_Lte18_M = AID_Value[0];	
			g_OduCtrl[DTU_MIMO].Flag.CFROnOff_Lte18_M = SET;
			rval = TRUE;
		break;		

		case Aid_CFRThreshold_Lte08_S:
			g_OduCtrl[DTU_SISO].CFRThreshold_Lte08_S = AID_Value[0];	
			g_OduCtrl[DTU_SISO].Flag.CFRThreshold_Lte08_S = SET;
			rval = TRUE;
		break;
		case Aid_CFRThreshold_Lte08_M:
			g_OduCtrl[DTU_MIMO].CFRThreshold_Lte08_M = AID_Value[0];	
			g_OduCtrl[DTU_MIMO].Flag.CFRThreshold_Lte08_M = SET;
			rval = TRUE;
		break;
		case Aid_CFRThreshold_Lte18_S:
			g_OduCtrl[DTU_SISO].CFRThreshold_Lte18_S = AID_Value[0];	
			g_OduCtrl[DTU_SISO].Flag.CFRThreshold_Lte18_S = SET;
			rval = TRUE;
		break;
		case Aid_CFRThreshold_Lte18_M:
			g_OduCtrl[DTU_MIMO].CFRThreshold_Lte18_M = AID_Value[0];	
			g_OduCtrl[DTU_MIMO].Flag.CFRThreshold_Lte18_M = SET;
			rval = TRUE;
		break;		

		case Aid_TestPatternOnOff:
			memcpy((INT8U *)&g_OduCtrl[DTU_SISO].TestPatternOnOff[0], (INT8U *)&AID_Value[0], 4);
			memcpy((INT8U *)&g_OduCtrl[DTU_MIMO].TestPatternOnOff[4], (INT8U *)&AID_Value[4], 4);
			g_OduCtrl[DTU_SISO].Flag.TestPatternOnOff = SET;
			g_OduCtrl[DTU_MIMO].Flag.TestPatternOnOff = SET;

			g_SysSts->OduSts.TestPatternOnOffCnt = 0; 	//Clear
			rval = TRUE;
		break;		

		case Aid_SimStart:	
			if (AID_Value[0] == 0)	g_IRoSts->SimStart = TRUE;	//start
			else 					g_IRoSts->SimStart = FALSE;	//Cancel
			
			rval = TRUE;
		break;

		case Aid_SimVswrThreshold:	
			//2016-12-06
			if ( (g_SysSts->SimStep == SIM_INIT) ||
				 (g_SysSts->SimStep == SIM_CANCEL) ||
				 (g_SysSts->SimStep == SIM_ENV_MEASURE_SUCCESS) ||
				 (g_SysSts->SimStep == SIM_ENV_MEASURE_FAIL) ||
				 (g_SysSts->SimStep == SIM_INIT_ERROR) )
				 
			{
				memcpy((INT8U *)&Sts->SimVswrThreshold[0], (INT8U *)AID_Value, 2);
				for(i = 0; i < 2; i++) WriteEEprom(Bp_SimVswrThreshold + i, AID_Value[i]);
			}
			rval = TRUE;	
		break;
		case Aid_SimAcThreshold:	
			//2016-12-06
			if ( (g_SysSts->SimStep == SIM_INIT) ||
				 (g_SysSts->SimStep == SIM_CANCEL) ||
				 (g_SysSts->SimStep == SIM_ENV_MEASURE_SUCCESS) ||
				 (g_SysSts->SimStep == SIM_ENV_MEASURE_FAIL) ||
				 (g_SysSts->SimStep == SIM_INIT_ERROR) )
				 
			{
				memcpy((INT8U *)&Sts->SimAcThreshold[0], (INT8U *)AID_Value, 2);
				for(i = 0; i < 2; i++) WriteEEprom(Bp_SimAcThreshold + i, AID_Value[i]);
			}
			rval = TRUE;	
		break;		
		case Aid_SimPwrThreshold_Mimo:	
			//2016-12-06
			if ( (g_SysSts->SimStep == SIM_INIT) ||
				 (g_SysSts->SimStep == SIM_CANCEL) ||
				 (g_SysSts->SimStep == SIM_ENV_MEASURE_SUCCESS) ||
				 (g_SysSts->SimStep == SIM_ENV_MEASURE_FAIL) ||
				 (g_SysSts->SimStep == SIM_INIT_ERROR) )
			{
				memcpy((INT8U *)&Sts->SimPwrThreshold_Mimo[0], (INT8U *)AID_Value, 2);
				for(i = 0; i < 2; i++) WriteEEprom(Bp_SimPwrThreshold_Mimo + i, AID_Value[i]);
			}
			rval = TRUE;	
		break;
		case Aid_SimPwrThreshold_Siso:	
			//2016-12-06
			if ( (g_SysSts->SimStep == SIM_INIT) ||
				 (g_SysSts->SimStep == SIM_CANCEL) ||
				 (g_SysSts->SimStep == SIM_ENV_MEASURE_SUCCESS) ||
				 (g_SysSts->SimStep == SIM_ENV_MEASURE_FAIL) ||
				 (g_SysSts->SimStep == SIM_INIT_ERROR) )
			{
				memcpy((INT8U *)&Sts->SimPwrThreshold_Siso[0], (INT8U *)AID_Value, 2);
				for(i = 0; i < 2; i++) WriteEEprom(Bp_SimPwrThreshold_Siso + i, AID_Value[i]);
			}
			rval = TRUE;	
		break;		


		case Aid_TestPatternMode:		
		{
			g_OduCtrl[DTU_SISO].TestPatternMode[DTU_SISO] = AID_Value[0];
			g_OduCtrl[DTU_MIMO].TestPatternMode[DTU_MIMO] = AID_Value[1];
		
			g_OduCtrl[DTU_SISO].Flag.TestPatternMode = SET;
			g_OduCtrl[DTU_MIMO].Flag.TestPatternMode = SET;
			rval = TRUE;
		}
		break;		


		case Aid_DigRvs0Attn:	
			memcpy((INT8U *)&g_OduCtrl[DTU_SISO].DigRvs0Attn.WLte21_S, (INT8U *)&AID_Value[0], 4);		//2016-12-06
			memcpy((INT8U *)&g_OduCtrl[DTU_MIMO].DigRvs0Attn.WLte21_M, (INT8U *)&AID_Value[4], 4);		//2016-12-06
			g_OduCtrl[DTU_SISO].Flag.DigRvs0Attn = SET;
			g_OduCtrl[DTU_MIMO].Flag.DigRvs0Attn = SET;
			rval = TRUE;
		break;

		case Aid_FwdFPGADelaySet_Lte26_10M_S:
			memcpy((INT8U *)&g_OduCtrl[DTU_SISO].FwdFPGADelaySet_Lte26_10M_S[0], (INT8U *)AID_Value, 2);
			g_OduCtrl[DTU_SISO].Flag.FwdFPGADelaySet_Lte26_10M_S = SET;
			rval = TRUE;
		break;
		case Aid_FwdFPGADelaySet_Lte26_10M_M:
			memcpy((INT8U *)&g_OduCtrl[DTU_MIMO].FwdFPGADelaySet_Lte26_10M_M[0], (INT8U *)AID_Value, 2);
			g_OduCtrl[DTU_MIMO].Flag.FwdFPGADelaySet_Lte26_10M_M = SET;
			rval = TRUE;
		break;
		case Aid_Rvs0FPGADelaySet_Lte26_10M_S:
			memcpy((INT8U *)&g_OduCtrl[DTU_SISO].RvsFPGADelaySet_Lte26_10M_S[0], (INT8U *)AID_Value, 2);
			g_OduCtrl[DTU_SISO].Flag.RvsFPGADelaySet_Lte26_10M_S = SET;
			rval = TRUE;
		break;
		case Aid_Rvs1FPGADelaySet_Lte26_10M_M:
			memcpy((INT8U *)&g_OduCtrl[DTU_MIMO].RvsFPGADelaySet_Lte26_10M_M[0], (INT8U *)AID_Value, 2);
			g_OduCtrl[DTU_MIMO].Flag.RvsFPGADelaySet_Lte26_10M_M = SET;
			rval = TRUE;
		break;

		case Aid_DownloadProgressRO:
		{
			Sts->DownloadProgressRO = AID_Value[0];
			fw_dbgf( D_PRO_CK, VT_RED "DownloadProgressRO[0x%x]\n" VT_END, Sts->DownloadProgressRO);
		}
		case Aid_DownloadStateRO:
		{
			Sts->DownloadStateRO = AID_Value[0];
			fw_dbgf( D_PRO_CK, VT_RED "DownloadStateRO[0x%x]\n" VT_END, Sts->DownloadStateRO);
		}
		break;
		case Aid_DownloadStateCtrlDTU:
		{
			Sts->DownloadDTU.Ctrl = AID_Value[0];
			fw_dbgf( D_PRO_CK, VT_RED "DownloadStateCtrlDTU[0x%x]\n" VT_END, Sts->DownloadDTU.Ctrl);
		}
		break;
	



		/////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////	
		//DELAY
		/////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////
		case Aid_UPNODE_DELAY:
			g_SysSts->AlmSts.UpNodeCtrlLogFlag = TRUE;
			memcpy((INT8U *)g_UpNodeDelaySts, (INT8U *)&AID_Value[0], 240);			//LTE21? MHS Delay Sector2 A20 履??ъ슜. 
			g_SysSts->DelaySts.DelayValRecvFlag  = TRUE;	
			
			if (DebugCheckFunc(DEBUG_3TH_DELAY, DEBUG_2ND_TX_ENABLE)) 
			{

				fw_dbgf(D_COM_CK, VT_MAGENTA "---------------UPNODE DELAY(QEMHS/QMHS/QSHS + OFFSET)-----------------\n" VT_END);
	 			fw_dbgf(D_COM_CK, VT_MAGENTA "Lte21.Fwd0  [%d]     [%d]     [%d]\n" VT_END,	(g_UpNodeDelaySts->UNIT[0].Fwd0.Lte21[0]<<8)+g_UpNodeDelaySts->UNIT[0].Fwd0.Lte21[1],
	 																						(g_UpNodeDelaySts->UNIT[1].Fwd0.Lte21[0]<<8)+g_UpNodeDelaySts->UNIT[1].Fwd0.Lte21[1],
	 																						(g_UpNodeDelaySts->UNIT[2].Fwd0.Lte21[0]<<8)+g_UpNodeDelaySts->UNIT[2].Fwd0.Lte21[1]);
				fw_dbgf(D_COM_CK, VT_MAGENTA "Lte21.Rvs0  [%d]     [%d]     [%d]\n" VT_END,	(g_UpNodeDelaySts->UNIT[0].Rvs0.Lte21[0]<<8)+g_UpNodeDelaySts->UNIT[0].Rvs0.Lte21[1],
																							(g_UpNodeDelaySts->UNIT[1].Rvs0.Lte21[0]<<8)+g_UpNodeDelaySts->UNIT[1].Rvs0.Lte21[1],
																							(g_UpNodeDelaySts->UNIT[2].Rvs0.Lte21[0]<<8)+g_UpNodeDelaySts->UNIT[2].Rvs0.Lte21[1]);
	 			fw_dbgf(D_COM_CK, VT_MAGENTA "Lte21.Fwd1  [%d]     [%d]     [%d]\n" VT_END,	(g_UpNodeDelaySts->UNIT[0].Fwd1.Lte21[0]<<8)+g_UpNodeDelaySts->UNIT[0].Fwd1.Lte21[1],
	 																						(g_UpNodeDelaySts->UNIT[1].Fwd1.Lte21[0]<<8)+g_UpNodeDelaySts->UNIT[1].Fwd1.Lte21[1],
	 																						(g_UpNodeDelaySts->UNIT[2].Fwd1.Lte21[0]<<8)+g_UpNodeDelaySts->UNIT[2].Fwd1.Lte21[1]);
				fw_dbgf(D_COM_CK, VT_MAGENTA "Lte21.Rvs1  [%d]     [%d]     [%d]\n" VT_END,	(g_UpNodeDelaySts->UNIT[0].Rvs1.Lte21[0]<<8)+g_UpNodeDelaySts->UNIT[0].Rvs1.Lte21[1],
																							(g_UpNodeDelaySts->UNIT[1].Rvs1.Lte21[0]<<8)+g_UpNodeDelaySts->UNIT[1].Rvs1.Lte21[1],
																							(g_UpNodeDelaySts->UNIT[2].Rvs1.Lte21[0]<<8)+g_UpNodeDelaySts->UNIT[2].Rvs1.Lte21[1]);
		   		fw_dbgf(D_COM_CK, VT_MAGENTA "------------------------------------------------------\n");
			}
			//2015-10-13	rval = TRUE;
			rval = FALSE;
		break;		

		case Aid_DelayMeasureVal:
			g_SysSts->AlmSts.UpNodeCtrlLogFlag = TRUE;
			for ( i = 0; i < 6; i++)
			{
				if (Sts->DelayMeasureVal[i] != AID_Value[i]) WriteEEprom(Bp_DelayMeasureVal + i, AID_Value[i]);
			}
			memcpy((INT8U *)&Sts->DelayMeasureVal, (INT8U *)AID_Value, 6);
		
			if (DebugCheckFunc(DEBUG_3TH_DELAY, DEBUG_2ND_TX_ENABLE)) 
			{
				fw_dbgf(D_COM_CK, VT_MAGENTA "EMHS Optic distance Delay [%d] [0x%X][0x%X]\n" VT_END,((AID_Value[0] << 8) | AID_Value[1]),AID_Value[0],AID_Value[1]);
				fw_dbgf(D_COM_CK, VT_MAGENTA "MHS  Optic distance Delay [%d] [0x%X][0x%X]\n" VT_END,((AID_Value[2] << 8) | AID_Value[3]),AID_Value[2],AID_Value[3]);
				fw_dbgf(D_COM_CK, VT_MAGENTA "SHS  Optic distance Delay [%d] [0x%X][0x%X]\n" VT_END,((AID_Value[4] << 8) | AID_Value[5]),AID_Value[4],AID_Value[5]);
				fw_dbgf(D_COM_CK, VT_MAGENTA "\n");
			}
			//2015-10-13	rval = TRUE;
			rval = FALSE;
		break;	

		//2018-05-29 2018 PNCR	//2017-11-29
		case Aid_HardClippingCntInit:	
			g_OduCtrl[DTU_SISO].HardClippingCntInit = AID_Value[0];	
			g_OduCtrl[DTU_MIMO].HardClippingCntInit = AID_Value[0];	
			g_OduCtrl[DTU_SISO].Flag.HardClippingCntInit = SET;
			g_OduCtrl[DTU_MIMO].Flag.HardClippingCntInit = SET;
		break;	
		case Aid_LofCntInit:	
			g_OduCtrl[DTU_SISO].LofCntInit = AID_Value[0];	
			g_OduCtrl[DTU_MIMO].LofCntInit = AID_Value[0];	
			g_OduCtrl[DTU_SISO].Flag.LofCntInit = SET;
			g_OduCtrl[DTU_MIMO].Flag.LofCntInit = SET;
		break;	
		case Aid_HardClippingLvl:	
			memcpy((INT8U *)&g_OduCtrl[DTU_SISO].HardClippingLvl[0], (INT8U *)&AID_Value[0], 8);
			memcpy((INT8U *)&g_OduCtrl[DTU_MIMO].HardClippingLvl[8], (INT8U *)&AID_Value[8], 8);
			g_OduCtrl[DTU_SISO].Flag.HardClippingLvl = SET;
			g_OduCtrl[DTU_MIMO].Flag.HardClippingLvl = SET;
		break;	
		


#if 0	//2020-05-14 test
		case Aid_Download_Test:
		{
			INT8U TestVal = 0x00;
			char szWriteCMD [255] ={0x00,};
			PARTITION_TYPE current_type = get_Parition_Kernel( );

			static int Download_Test_Flag = FALSE;
			g_SysSts->Debug[0] = SET;
			printf("0xFF50 [0x%02X, 0x%02X, 0x%02X, 0x%02X\n", AID_Value[0], AID_Value[1], AID_Value[2], AID_Value[3]);
			if ( (AID_Value[0] == 0x01) && (AID_Value[1] == 0x02) && (AID_Value[2] == 0x03) && (AID_Value[3] == 0x04) && (Download_Test_Flag == FALSE))
			{
				TestVal = ReadEEprom(Bp_UBootUpdateCheckCnt);

				if ( ((TestVal % 2) == 0) || (TestVal == 0xFF) )
				{
					//Counuter Init
					WriteEEprom(Bp_UBootUpdateCheckCnt, 0x01);
				
					/* U-BOOT Master Erase */
					fputs("U-Boot Master Erase\n", stdout);	//semgrep	printf("U-Boot Master Erase\n");
					memset( szWriteCMD, '\0', sizeof(szWriteCMD) );
					snprintf( szWriteCMD, sizeof(szWriteCMD), "%s %s 0x%08x %d" ,
				                                              "flash_erase"     ,
				                                              MTD_UBOOT         ,
				                                              UBOOT_ADDRESS_M   ,
				                                              UBOOT_ERASE_BLOCK );
					system_cmd(szWriteCMD );
					sys_sleep(1000);

#if 1
#ifdef NEVER
					/* Kernel Erase */
					current_type = get_Parition_Kernel( );
					printf("Kernel %s Erase\n", ( PARTITION_TYPE_MASTER == current_type )?"Slave":"Master");
					memset( szWriteCMD, '\0', sizeof(szWriteCMD) );
					snprintf( szWriteCMD, sizeof(szWriteCMD), "flash_erase -j %s 0 0",
				  	 		( PARTITION_TYPE_MASTER == current_type )?MTD_KERNEL_M: MTD_KERNEL_S);
					system_cmd(szWriteCMD );
					sys_sleep(1000);

					/* RootFS Erase */
					current_type = get_Parition_RFS( );
					printf("RootFS %s Erase\n", ( PARTITION_TYPE_MASTER == current_type )?"Slave":"Master");
					memset( szWriteCMD, '\0', sizeof(szWriteCMD) );
					snprintf( szWriteCMD, sizeof(szWriteCMD), "flash_erase -j %s 0 0",
								   ( PARTITION_TYPE_MASTER == current_type )?MTD_RFS_M:MTD_RFS_S );
					system_cmd(szWriteCMD );
					sys_sleep(1000);
#endif /* NEVER */

#if 1
					/* Kernel Erase */
					current_type = get_Parition_Kernel( );
					printf("Kernel %s Erase\n", ( PARTITION_TYPE_MASTER == current_type )?"Slave":"Master");
					memset( szWriteCMD, '\0', sizeof(szWriteCMD) );
					snprintf( szWriteCMD, sizeof(szWriteCMD), "flash_erase -j %s 0 0",
				  	 		( PARTITION_TYPE_MASTER == current_type )?MTD_KERNEL_S: MTD_KERNEL_M);
					system_cmd(szWriteCMD );
					sys_sleep(1000);

					/* RootFS Erase */
					current_type = get_Parition_RFS( );
					printf("RootFS %s Erase\n", ( PARTITION_TYPE_MASTER == current_type )?"Slave":"Master");
					memset( szWriteCMD, '\0', sizeof(szWriteCMD) );
					snprintf( szWriteCMD, sizeof(szWriteCMD), "flash_erase -j %s 0 0",
								   ( PARTITION_TYPE_MASTER == current_type )?MTD_RFS_S:MTD_RFS_M );
					system_cmd(szWriteCMD );
					sys_sleep(1000);
#endif /* NEVER */

					g_SysSts->RcuReset = TRUE;
#else
					/* Kernel Erase */
					current_type = get_Parition_Kernel( );
					printf("Kernel %s Erase\n", ( PARTITION_TYPE_MASTER == current_type )?"Slave":"Master");
					memset( szWriteCMD, '\0', sizeof(szWriteCMD) );
					snprintf( szWriteCMD, sizeof(szWriteCMD), "flash_erase -j %s 0 0",
				  	 		( PARTITION_TYPE_MASTER == current_type )?MTD_KERNEL_S:MTD_KERNEL_M );
					system_cmd(szWriteCMD );
					sys_sleep(1000);

					/* RootFS Erase */
					current_type = get_Parition_RFS( );
					printf("RootFS %s Erase\n", ( PARTITION_TYPE_MASTER == current_type )?"Slave":"Master");
					memset( szWriteCMD, '\0', sizeof(szWriteCMD) );
					snprintf( szWriteCMD, sizeof(szWriteCMD), "flash_erase -j %s 0 0",
								   ( PARTITION_TYPE_MASTER == current_type )?MTD_RFS_S:MTD_RFS_M );
					system_cmd(szWriteCMD );
					sys_sleep(1000);
#endif 
				}
				else
				{
					fputs("EEPROM Init\n", stdout);	//semgrep	printf("EEPROM Init\n");
					// Download Check EEPROM Init
					WriteEEprom(Bp_UBootUpdateCheck1, 0x00);
					WriteEEprom(Bp_UBootUpdateCheck2, 0x00);
					WriteEEprom(Bp_UBootUpdateCheck3, 0x00);
					WriteEEprom(Bp_UBootUpdateCheck4, 0x00);
					//Counuter Init
					WriteEEprom(Bp_UBootUpdateCheckCnt, 0x00);

				}

#ifdef NEVER
				if ((TestVal % 2) == 0)
				{
					fputs("Master Erase\n", stdout);	//semgrep	printf("Master Erase\n");
					//Counuter Init
					WriteEEprom(Bp_UBootUpdateCheckCnt, 0x01);

					//U-Boot Master, Kernel Master, RootFS Master erase test
					memset( szWriteCMD, '\0', sizeof(szWriteCMD) );

					/* U-BOOT Master Erase */
					snprintf( szWriteCMD, sizeof(szWriteCMD), "%s %s 0x%08x %d" ,
				                                              "flash_erase"     ,
				                                              MTD_UBOOT         ,
				                                              UBOOT_ADDRESS_M   ,
				                                              UBOOT_ERASE_BLOCK );
					system_cmd(szWriteCMD );

					sys_sleep(1000);
					/* Kernel Master Erase */
					memset( szWriteCMD, '\0', sizeof(szWriteCMD) );
					snprintf( szWriteCMD, sizeof(szWriteCMD), "%s %s 0 0",
												   "flash_erase -j", MTD_KERNEL_M );
					system_cmd(szWriteCMD );
					sys_sleep(1000);

					/* RootFS Master Erase */
					memset( szWriteCMD, '\0', sizeof(szWriteCMD) );
					snprintf( szWriteCMD, sizeof(szWriteCMD), "%s %s 0 0",
												   "flash_erase -j", MTD_RFS_M );
					system_cmd(szWriteCMD );
					sys_sleep(1000);
				}
				else
				{
					fputs("Slave Erase\n", stdout);	//semgrep	printf("Slave Erase\n");
					//Counuter Init
					WriteEEprom(Bp_UBootUpdateCheckCnt, 0x00);
					
					//U-Boot Erase, Kernel Erase, RootFS Erase erase test
					memset( szWriteCMD, '\0', sizeof(szWriteCMD) );

					/* U-BOOT Master Erase */
					snprintf( szWriteCMD, sizeof(szWriteCMD), "%s %s 0x%08x %d" ,
				                                              "flash_erase"     ,
				                                              MTD_UBOOT         ,
				                                              UBOOT_ADDRESS_S   ,
				                                              UBOOT_ERASE_BLOCK );
					system_cmd(szWriteCMD );

					sys_sleep(2000);
					/* Kernel Master Erase */
					memset( szWriteCMD, '\0', sizeof(szWriteCMD) );
					snprintf( szWriteCMD, sizeof(szWriteCMD), "%s %s 0 0",
												   "flash_erase -j", MTD_KERNEL_S );
					system_cmd(szWriteCMD );
					sys_sleep(2000);

					/* RootFS Master Erase */
					memset( szWriteCMD, '\0', sizeof(szWriteCMD) );
					snprintf( szWriteCMD, sizeof(szWriteCMD), "%s %s 0 0",
												   "flash_erase -j", MTD_RFS_S );
					system_cmd(szWriteCMD );
					sys_sleep(2000);					
				}


				// Download Check EEPROM Init
				WriteEEprom(Bp_UBootUpdateCheck1, 0x00);
				WriteEEprom(Bp_UBootUpdateCheck2, 0x00);
				WriteEEprom(Bp_UBootUpdateCheck3, 0x00);
				WriteEEprom(Bp_UBootUpdateCheck4, 0x00);
#endif 
				Download_Test_Flag = TRUE;
			}
			rval = TRUE;
		}
		break;	
#endif /* NEVER */


/*	//2016-08-16 check?
		case Aid_UpNodeCascaDelay:		//MHS CascadeDelay
			g_SysSts->AlmSts.UpNodeCtrlLogFlag = TRUE;
			memcpy((INT8U *)&g_UpNodeCascaseDelaySts->UpNodeCascaDelay[0] , (INT8U *)&AID_Value[0], (40*2));
			g_SysSts->DelaySts.DelayUpNodeCascasdeRecvFlag  = TRUE;	

			if (DebugCheckFunc(DEBUG_3TH_DELAY, DEBUG_2ND_TX_ENABLE)) 
			{
				fw_dbgf(D_COM_CK, VT_MAGENTA "--------------- UPNODE(QEMHS-QMHS/QMHS-QSHS) CASCASE DELAY----------------------\n" VT_END);
	 			fw_dbgf(D_COM_CK, VT_MAGENTA "Lte21.Fwd0  [%d]     [%d]\n" VT_END, g_UpNodeCascaseDelaySts->UpNodeCascaDelay[0].Fwd0.Lte21, g_UpNodeCascaseDelaySts->UpNodeCascaDelay[1].Fwd0.Lte21);
				fw_dbgf(D_COM_CK, VT_MAGENTA "Lte21.Rvs0  [%d]     [%d]\n" VT_END, g_UpNodeCascaseDelaySts->UpNodeCascaDelay[0].Rvs0.Lte21, g_UpNodeCascaseDelaySts->UpNodeCascaDelay[1].Rvs0.Lte21);
	 			fw_dbgf(D_COM_CK, VT_MAGENTA "Lte21.Fwd1  [%d]     [%d]\n" VT_END, g_UpNodeCascaseDelaySts->UpNodeCascaDelay[0].Fwd1.Lte21, g_UpNodeCascaseDelaySts->UpNodeCascaDelay[1].Fwd1.Lte21);
				fw_dbgf(D_COM_CK, VT_MAGENTA "Lte21.Rvs1  [%d]     [%d]\n" VT_END, g_UpNodeCascaseDelaySts->UpNodeCascaDelay[0].Rvs1.Lte21, g_UpNodeCascaseDelaySts->UpNodeCascaDelay[1].Rvs1.Lte21);
		   		fw_dbgf(D_COM_CK, VT_MAGENTA "------------------------------------------------------\n"VT_END);
			}
			//2015-10-13	rval = TRUE;
			rval = FALSE;
		break;		


		case Aid_AddOnRoCascaDelay:
			g_SysSts->AlmSts.UpNodeCtrlLogFlag = TRUE;
			memcpy((INT8U *)&g_UpNodeCascaseDelaySts->RoCascaDelay[0],(INT8U *)&AID_Value[0], (8*QRO_MAX));			//8 = 2(WLTE21, Lte4th)*4(Fwd0,Fwd1,Rvs0,Rvs1)
			g_SysSts->DelaySts.DelayRoCascasdeRecvFlag  = TRUE;	

			if (DebugCheckFunc(DEBUG_3TH_DELAY, DEBUG_2ND_TX_ENABLE)) 
			{
				fw_dbgf(D_COM_CK, VT_MAGENTA "--------------- RO CASCASE DELAY----------------------\n" VT_END);
				fw_dbgf(D_COM_CK, VT_MAGENTA "WLte21.Fwd0 ");
				for ( i = 0; i < QRO_MAX; i++)fw_dbg(D_COM_CK, VT_MAGENTA "[%d]" VT_END, g_UpNodeCascaseDelaySts->RoCascaDelay[i].Fwd0.WLte21);
				fw_dbgf(D_COM_CK, VT_MAGENTA "\n" VT_END);
				
				fw_dbgf(D_COM_CK, VT_MAGENTA "WLte21.Fwd1 ");
				for ( i = 0; i < QRO_MAX; i++)fw_dbg(D_COM_CK, VT_MAGENTA "[%d]" VT_END, g_UpNodeCascaseDelaySts->RoCascaDelay[i].Fwd1.WLte21);
				fw_dbgf(D_COM_CK, VT_MAGENTA "\n" VT_END);
				
				fw_dbgf(D_COM_CK, VT_MAGENTA "WLte21.Rvs0 ");
				for ( i = 0; i < QRO_MAX; i++)fw_dbg(D_COM_CK, VT_MAGENTA "[%d]" VT_END, g_UpNodeCascaseDelaySts->RoCascaDelay[i].Rvs0.WLte21);
				fw_dbgf(D_COM_CK, VT_MAGENTA "\n" VT_END);
				
				fw_dbgf(D_COM_CK, VT_MAGENTA "WLte21.Rvs1 ");
				for ( i = 0; i < QRO_MAX; i++)fw_dbg(D_COM_CK, VT_MAGENTA "[%d]" VT_END, g_UpNodeCascaseDelaySts->RoCascaDelay[i].Rvs1.WLte21);
				fw_dbgf(D_COM_CK, VT_MAGENTA "\n" VT_END);

		   		fw_dbgf(D_COM_CK, VT_MAGENTA "------------------------------------------------------\n"VT_END);
			}
			//2015-10-13	rval = TRUE;
			rval = FALSE;
		break;		
*/

/*
		case Aid_AddOnRoCascaDelay:
			if ((nPtr == NULL) || (node_packet == NULL)) return FALSE;
			if ((node_packet->node.np_type == NP_SERIAL_GUI) || (node_packet->node.np_type == NP_UDP_UNDEFINE))
			{
				memcpy((INT8U *)&Sts->iRoCascaDelay,(INT8U *)&AID_Value[0], (8*PATH_TYPE_MAX));			//8 = 4(Svc Path)*4(Fwd0,Fwd1,Rvs0,Rvs1)

#ifdef NEVER
				if (DebugCheckFunc(DEBUG_3TH_DELAY, DEBUG_2ND_TX_ENABLE)) 
				{
					fw_dbgf(D_COM_CK, VT_MAGENTA "--------------- RO CASCASE DELAY----------------------\n" VT_END);
					fw_dbgf(D_COM_CK, VT_MAGENTA "WLte21.Fwd0 ");
					for ( i = 0; i < QRO_MAX; i++)fw_dbg(D_COM_CK, VT_MAGENTA "[%d]" VT_END, Sts->iRoCascaDelay[i].Fwd0.WLte21_S);
					fw_dbgf(D_COM_CK, VT_MAGENTA "\n" VT_END);
					
					fw_dbgf(D_COM_CK, VT_MAGENTA "WLte21.Fwd1 ");
					for ( i = 0; i < QRO_MAX; i++)fw_dbg(D_COM_CK, VT_MAGENTA "[%d]" VT_END, Sts->iRoCascaDelay[i].Fwd1.WLte21);
					fw_dbgf(D_COM_CK, VT_MAGENTA "\n" VT_END);
					
					fw_dbgf(D_COM_CK, VT_MAGENTA "WLte21.Rvs0 ");
					for ( i = 0; i < QRO_MAX; i++)fw_dbg(D_COM_CK, VT_MAGENTA "[%d]" VT_END, Sts->iRoCascaDelay[i].Rvs0.WLte21);
					fw_dbgf(D_COM_CK, VT_MAGENTA "\n" VT_END);
					
					fw_dbgf(D_COM_CK, VT_MAGENTA "WLte21.Rvs1 ");
					for ( i = 0; i < QRO_MAX; i++)fw_dbg(D_COM_CK, VT_MAGENTA "[%d]" VT_END, Sts->iRoCascaDelay[i].Rvs1.WLte21);
					fw_dbgf(D_COM_CK, VT_MAGENTA "\n" VT_END);

			   		fw_dbgf(D_COM_CK, VT_MAGENTA "------------------------------------------------------\n"VT_END);
				}
#endif 
			}
			rval = FALSE;
		break;		
*/


		/////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////
/*
		
		case Aid_InstallInformation:
		{
			memcpy((INT8U *)&Sts->InstallInformation, AID_Value, 40);
			for ( i = 0; i < 40; i++) WriteEEprom(InstallInformationBp + i, AID_Value[i]);
		}
		break;
		
		case Aid_AddOnInstallInformation:
		{
			memcpy((INT8U *)&Sts->AddOnInstallInformation, AID_Value, 40);
			for ( i = 0; i < 40; i++) WriteEEprom(AddOnInstallInformationBp + i, AID_Value[i]);
		}
		break;


		case Aid_FanUse:		//2015-05-08
			if (AID_Value[0] == 1) 	Sts->ExtFanUse = 0;		//사용.
			else				 	Sts->ExtFanUse = 1;		//미사용.
			//2016-07-01	WriteEEprom(Bp_ExtFanUse, AID_Value[0]);
			WriteEEprom(Bp_ExtFanUse, Sts->ExtFanUse);
			rval = TRUE;
		break;		

		case Aid_ExtFanUse:
			Sts->ExtFanUse = AID_Value[0];
			WriteEEprom(Bp_ExtFanUse, AID_Value[0]);
			rval = TRUE;
		break;		

		case Aid_FAAlocation_3G:
			if (Sts->Lte21MimoUse == _UNUSE)
			{
				g_OduCtrl->FAAlocation_3G = FA3G_LOC_4FA_SISO;
				g_OduCtrl->Flag.FAAlocation_3G = SET;
				AID_Value[0]= FA3G_LOC_4FA_SISO;
				WriteEEprom(Bp_FAAlocation_3G, AID_Value[0]);
			}
			else
			{
				if ((g_IRoSts->BandSelect_Lte21 == LTE21_BANDSEL_10M_L) || (g_IRoSts->BandSelect_Lte21 == LTE21_BANDSEL_10M_R))
				{
					if (Sts->Lte21FwdPathSel == DL_SWITCHING)
					{
						if (AID_Value[0] == FA3G_LOC_4FA_SISO)
						{
							g_OduCtrl->FAAlocation_3G = AID_Value[0];
							g_OduCtrl->Flag.FAAlocation_3G = SET;
							WriteEEprom(Bp_FAAlocation_3G, AID_Value[0]);
						}
					}
					else
					{
						g_OduCtrl->FAAlocation_3G = AID_Value[0];
						g_OduCtrl->Flag.FAAlocation_3G = SET;
						WriteEEprom(Bp_FAAlocation_3G, AID_Value[0]);
					}				
				}
				else	
				{
					if (Sts->Lte21FwdPathSel == DL_SWITCHING)
					{
						if (AID_Value[0] == FA3G_LOC_4FA_SISO)
						{
							g_OduCtrl->FAAlocation_3G = AID_Value[0];
							g_OduCtrl->Flag.FAAlocation_3G = SET;
							WriteEEprom(Bp_FAAlocation_3G, AID_Value[0]);
						}
					}
					else
					{
						if ((AID_Value[0] == FA3G_LOC_4FA_SISO) || (AID_Value[0] == FA3G_LOC_4FA_MIMO))
						{
							g_OduCtrl->FAAlocation_3G = AID_Value[0];
							g_OduCtrl->Flag.FAAlocation_3G = SET;
							WriteEEprom(Bp_FAAlocation_3G, AID_Value[0]);
						}
					}
				

				}

				//g_OduCtrl->FAAlocation_3G = AID_Value[0];	
				//g_OduCtrl->Flag.FAAlocation_3G = SET;
			}
		
			//WriteEEprom(Bp_FAAlocation_3G, AID_Value[0]);
			rval = TRUE;
		break;		

		case Aid_RoCascadeDelayOffsetExt0:
			memcpy((INT8U *)&Sts->RoCascadeDelayOffsetExt0, (INT8U *)AID_Value, 24);
			for(i = 0; i < 24; i++) WriteEEprom(Bp_RoCascadeDelayOffsetExt0 + i, AID_Value[i]);
			rval = TRUE;
		break;		

		case Aid_RoCascadeDelayOffsetExt1:
			memcpy((INT8U *)&Sts->RoCascadeDelayOffsetExt1, (INT8U *)AID_Value, 24);
			for(i = 0; i < 24; i++) WriteEEprom(Bp_RoCascadeDelayOffsetExt1 + i, AID_Value[i]);
			rval = TRUE;
		break;		
 */


		
		//2015-11-13


		
		
	}


	
	return rval;
}

INT8U MemCompare(char * SrcData, char * ComData, INT8U Len, INT8U OldData)
{
	INT8U Ret = FALSE;
	
	
	if(memcmp(SrcData, ComData, Len) != 0)
	{
		memcpy(ComData, SrcData, Len);
		Ret = TRUE;
	}

	if (OldData == TRUE)
	{
		Ret = TRUE;
	}

	return Ret;
}
INT8U AidCFnCStsCheck( void )
{
	INT8U Ret = FALSE;

	if (g_SysSts->BroadSts.ValidBroadcastTimeRecvFlag != TRUE)
	{
		if (DebugCheckFunc(DEBUG_3TH_CFNC, DEBUG_2ND_TX_ENABLE)) 
		{
			fw_dbgf( D_COM_CK, VT_RED "ValidBroadcastTimeRecvFlag[%d]\n" VT_END, g_SysSts->BroadSts.ValidBroadcastTimeRecvFlag);
		}		
		return FALSE;
	}
	///////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////
	//Main
	///////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////
	Ret = MemCompare((char *)&g_IRoSts->Manufacture, 			(char *)&g_IRoCFnCSts->Manufacture, 				1, Ret);
	Ret = MemCompare((char *)&g_IRoSts->Supplier, 				(char *)&g_IRoCFnCSts->Supplier, 					1, Ret);
	Ret = MemCompare((char *)&g_IRoSts->RepeaterType, 			(char *)&g_IRoCFnCSts->RepeaterType, 				2, Ret);

	Ret = MemCompare((char *)&g_IRoSts->SwVer_Rcu, 				(char *)&g_IRoCFnCSts->SwVer_Rcu, 					3, Ret);

	//Dtu Reset Wait
	if( (MemCompare((char *)&g_IRoSts->SwVer_Dtu, 				(char *)&g_IRoCFnCSts->SwVer_Dtu, 					3, Ret) != 0) || 
		(MemCompare((char *)&g_IRoSts->SwVer_Fpga1, 			(char *)&g_IRoCFnCSts->SwVer_Fpga1, 				3, Ret) != 0) )
	{

		if (DebugCheckFunc(DEBUG_3TH_CFNC, DEBUG_2ND_TX_ENABLE)) 
		{
			fw_dbgf( D_COM_CK, VT_YELLOW "1BroadcastDtuCnt_QMHS[%d]\n" VT_END,g_SysSts->BroadSts.BroadcastDtuCnt_QMHS);	
			fw_dbgf( D_COM_CK, VT_YELLOW "1BroadcastDtuFirstFlag_QMHS[%d]\n" VT_END,g_SysSts->BroadSts.BroadcastDtuFirstFlag_QMHS);	
#ifdef NEVER	//2016-04-27
			fw_dbgf( D_COM_CK, VT_CYAN "DigtalBdVersion[0x%x][0x%x]\n" VT_END, g_IRoSts->DigtalBdVersion[0], g_IRoSts->DigtalBdVersion[1]);
			fw_dbgf( D_COM_CK, VT_CYAN "FpgaVersion1st[0x%x][0x%x][0x%x][0x%x][0x%x][0x%x][0x%x]\n" VT_END, 
					g_IRoSts->FpgaVersion1st[0], g_IRoSts->FpgaVersion1st[1],
					g_IRoSts->FpgaVersion1st[2], g_IRoSts->FpgaVersion1st[3],
					g_IRoSts->FpgaVersion1st[4], g_IRoSts->FpgaVersion1st[5], g_IRoSts->FpgaVersion1st[6]);
#endif /* NEVER */
		}		

	
		if (g_SysSts->BroadSts.BroadcastDtuFirstFlag_QMHS == FALSE)
		{
			g_SysSts->BroadSts.BroadcastDtuCnt_QMHS = 0;
			
			g_SysSts->BroadSts.BroadcastDtuFirstFlag_QMHS = TRUE;
			return FALSE;
		}
		else
		{
			if (g_SysSts->BroadSts.BroadcastDtuCnt_QMHS > BROAD_DTU_CNT)
			{
				Ret = TRUE;
				g_SysSts->BroadSts.BroadcastDtuFirstFlag_QMHS = FALSE;

				Ret = MemCompare((char *)&g_IRoSts->SwVer_Dtu, 				(char *)&g_IRoCFnCSts->SwVer_Dtu, 				3, Ret);
				Ret = MemCompare((char *)&g_IRoSts->SwVer_Fpga1, 			(char *)&g_IRoCFnCSts->SwVer_Fpga1, 				3, Ret);

			}
			else
			{
				return FALSE;
			}
		}
		//2015-11-01	Ret = TRUE;
	}

	Ret = MemCompare((char *)&g_IRoSts->SwVer_Amp_2G_Lte08_S, 		(char *)&g_IRoCFnCSts->SwVer_Amp_2G_Lte08_S, 		3, Ret);

	if (GetiRoRcuType() == __MiBOS_IRO_MIMO)
		Ret = MemCompare((char *)&g_IRoSts->SwVer_Amp_Lte08_M, 		(char *)&g_IRoCFnCSts->SwVer_Amp_Lte08_M, 			3, Ret);

	Ret = MemCompare((char *)&g_IRoSts->SwVer_Amp_Lte18_S, 			(char *)&g_IRoCFnCSts->SwVer_Amp_Lte18_S, 			3, Ret);

	if (GetiRoRcuType() == __MiBOS_IRO_MIMO)
		Ret = MemCompare((char *)&g_IRoSts->SwVer_Amp_Lte18_M, 		(char *)&g_IRoCFnCSts->SwVer_Amp_Lte18_M, 			3, Ret);

	Ret = MemCompare((char *)&g_IRoSts->SwVer_Amp_WLte21_S, 		(char *)&g_IRoCFnCSts->SwVer_Amp_WLte21_S, 			3, Ret);

	if (GetiRoRcuType() == __MiBOS_IRO_MIMO)
		Ret = MemCompare((char *)&g_IRoSts->SwVer_Amp_WLte21_M, 	(char *)&g_IRoCFnCSts->SwVer_Amp_WLte21_M, 			3, Ret);

	Ret = MemCompare((char *)&g_IRoSts->SwVer_Amp_Lte26_S, 			(char *)&g_IRoCFnCSts->SwVer_Amp_Lte26_S, 			3, Ret);

	if (GetiRoRcuType() == __MiBOS_IRO_MIMO)
		Ret = MemCompare((char *)&g_IRoSts->SwVer_Amp_Lte26_M, 		(char *)&g_IRoCFnCSts->SwVer_Amp_Lte26_M, 			3, Ret);

	Ret = MemCompare((char *)&g_IRoSts->SwVer_Psu, 					(char *)&g_IRoCFnCSts->SwVer_Psu, 					3, Ret);

	if (GetiRoRcuType() == __MiBOS_IRO_MIMO)
	{
		Ret = MemCompare((char *)&g_IRoSts->SwVer_Dtu_M, 			(char *)&g_IRoCFnCSts->SwVer_Dtu_M, 				3, Ret);
		Ret = MemCompare((char *)&g_IRoSts->SwVer_Fpga1_M, 			(char *)&g_IRoCFnCSts->SwVer_Fpga1_M, 				3, Ret);
	}
	
	Ret = MemCompare((char *)&g_IRoSts->BattInsert, 				(char *)&g_IRoCFnCSts->BattInsert, 					1, Ret);

	Ret = MemCompare((char *)&g_IRoSts->FwdAmpManufacture_Lte18_S		, 	(char *)&g_IRoCFnCSts->FwdAmpManufacture_Lte18_S, 	1, Ret);
	Ret = MemCompare((char *)&g_IRoSts->FwdAmpCapability_Lte18_S		, 	(char *)&g_IRoCFnCSts->FwdAmpCapability_Lte18_S	, 	1, Ret);
	Ret = MemCompare((char *)&g_IRoSts->FwdAmpSerial_Lte18_S			, 	(char *)&g_IRoCFnCSts->FwdAmpSerial_Lte18_S		, 	4, Ret);
	Ret = MemCompare((char *)&g_IRoSts->FwdAmpSwVer_Lte18_S				, 	(char *)&g_IRoCFnCSts->FwdAmpSwVer_Lte18_S		, 	1, Ret);

	Ret = MemCompare((char *)&g_IRoSts->FwdAmpManufacture_2G_Lte08_S	, 	(char *)&g_IRoCFnCSts->FwdAmpManufacture_2G_Lte08_S , 	1, Ret);
	Ret = MemCompare((char *)&g_IRoSts->FwdAmpCapability_2G_Lte08_S		, 	(char *)&g_IRoCFnCSts->FwdAmpCapability_2G_Lte08_S	, 	1, Ret);
	Ret = MemCompare((char *)&g_IRoSts->FwdAmpSerial_2G_Lte08_S			, 	(char *)&g_IRoCFnCSts->FwdAmpSerial_2G_Lte08_S		, 	4, Ret);
	Ret = MemCompare((char *)&g_IRoSts->FwdAmpSwVer_2G_Lte08_S			, 	(char *)&g_IRoCFnCSts->FwdAmpSwVer_2G_Lte08_S		, 	1, Ret);

	Ret = MemCompare((char *)&g_IRoSts->SfpInsertMain, 						(char *)&g_IRoCFnCSts->SfpInsertMain, 				1, Ret);
	Ret = MemCompare((char *)&g_IRoSts->SfpInsertExt0, 						(char *)&g_IRoCFnCSts->SfpInsertExt0, 				1, Ret);

	Ret = MemCompare((char *)&g_IRoSts->SfpLdWaveLengthInfo, 				(char *)&g_IRoCFnCSts->SfpLdWaveLengthInfo, 		19, Ret);

	Ret = MemCompare((char *)&g_IRoSts->SfpBitRateBr0, 						(char *)&g_IRoCFnCSts->SfpBitRateBr0, 				1, Ret);
	Ret = MemCompare((char *)&g_IRoSts->SfpBitRateExt0, 					(char *)&g_IRoCFnCSts->SfpBitRateExt0, 				1, Ret);

	Ret = MemCompare((char *)&g_IRoSts->SeverIP, 							(char *)&g_IRoCFnCSts->SeverIP, 					4, Ret);
#ifdef NEVER
	if(memcmp((char *)&g_IRoSts->SeverIP, 				(char *)&g_IRoCFnCSts->SeverIP, 					4) != 0)
	{
		if (DebugCheckFunc(DEBUG_3TH_CFNC, DEBUG_2ND_TX_ENABLE)) 
		{
			fw_dbgf( D_COM_CK, VT_CYAN "g_SysSts->SysSubID.QEMHS[%d] [%d]\n" VT_END, g_SysSts->SysSubID.QEMHS, g_SysSts->BroadSts.BroadcastFirstRecvFlag_QEMHS, g_SysSts->BroadSts.BroadcastFirstRecvFlag_QMHS);
			fw_dbgf( D_COM_CK, VT_CYAN "BACK Server IP[%d][%d][%d][%d]\n" VT_END, g_IRoCFnCSts->SeverIP[0], g_IRoCFnCSts->SeverIP[1], g_IRoCFnCSts->SeverIP[2], g_IRoCFnCSts->SeverIP[3]);
			fw_dbgf( D_COM_CK, VT_CYAN "EMHS Server IP[%d][%d][%d][%d]\n" VT_END, g_QEMHSBroadSts->SeverIP[0], g_QEMHSBroadSts->SeverIP[1], g_QEMHSBroadSts->SeverIP[2], g_QEMHSBroadSts->SeverIP[3]);
			fw_dbgf( D_COM_CK, VT_CYAN "MHS  Server IP[%d][%d][%d][%d]\n" VT_END, g_QMHSBroadSts->SeverIP[0], g_QMHSBroadSts->SeverIP[1], g_QMHSBroadSts->SeverIP[2], g_QMHSBroadSts->SeverIP[3]);
			fw_dbgf( D_COM_CK, VT_CYAN "     Server IP[%d][%d][%d][%d]\n" VT_END, g_IRoSts->SeverIP[0], g_IRoSts->SeverIP[1], g_IRoSts->SeverIP[2], g_IRoSts->SeverIP[3]);
		}	
	}
	
	if ((g_SysSts->SysSubID.QEMHS == TOP_NODE_QEMHS) && (g_SysSts->BroadSts.BroadcastFirstRecvFlag_QEMHS == TRUE))
	{
		memcpy((INT8U *)&g_IRoSts->SeverIP[0], (INT8U *)&g_QEMHSBroadSts->SeverIP[0], 4);
		Ret = MemCompare((char *)&g_IRoSts->SeverIP, 				(char *)&g_IRoCFnCSts->SeverIP, 				4, Ret);
	}
	else if (g_SysSts->BroadSts.BroadcastFirstRecvFlag_QMHS == TRUE)
	{
		memcpy((INT8U *)&g_IRoSts->SeverIP[0], (INT8U *)&g_QMHSBroadSts->SeverIP[0], 4);
		Ret = MemCompare((char *)&g_IRoSts->SeverIP, 				(char *)&g_IRoCFnCSts->SeverIP, 				4, Ret);
	}
#endif /* NEVER */

	Ret = MemCompare((char *)&g_IRoSts->Pci_Lte08, 							(char *)&g_IRoCFnCSts->Pci_Lte08, 					2, Ret);
	Ret = MemCompare((char *)&g_IRoSts->Pci_Lte18, 							(char *)&g_IRoCFnCSts->Pci_Lte18, 					2, Ret);
	Ret = MemCompare((char *)&g_IRoSts->Pci_Lte21, 							(char *)&g_IRoCFnCSts->Pci_Lte21, 					2, Ret);
	Ret = MemCompare((char *)&g_IRoSts->Psc_3G, 							(char *)&g_IRoCFnCSts->Psc_3G, 						2, Ret);

	Ret = MemCompare((char *)&g_IRoSts->Pci_Lte26_20M, 						(char *)&g_IRoCFnCSts->Pci_Lte26_20M, 				2, Ret);
	Ret = MemCompare((char *)&g_IRoSts->Pci_Lte26_10M, 						(char *)&g_IRoCFnCSts->Pci_Lte26_10M, 				2, Ret);
	
	Ret = MemCompare((char *)&g_IRoSts->FwdAmpManufacture_2G_Lte08_S	, 	(char *)&g_IRoCFnCSts->FwdAmpManufacture_2G_Lte08_S	, 	1, Ret);
	Ret = MemCompare((char *)&g_IRoSts->FwdAmpCapability_2G_Lte08_S		, 	(char *)&g_IRoCFnCSts->FwdAmpCapability_2G_Lte08_S	, 	1, Ret);
	Ret = MemCompare((char *)&g_IRoSts->FwdAmpSerial_2G_Lte08_S			, 	(char *)&g_IRoCFnCSts->FwdAmpSerial_2G_Lte08_S		, 	4, Ret);
	Ret = MemCompare((char *)&g_IRoSts->FwdAmpSwVer_2G_Lte08_S			, 	(char *)&g_IRoCFnCSts->FwdAmpSwVer_2G_Lte08_S		, 	1, Ret);

	Ret = MemCompare((char *)&g_IRoSts->AmpInsert						, 	(char *)&g_IRoCFnCSts->AmpInsert					, 	2, Ret);	//2025 pncr 25-12-03
	
	Ret = MemCompare((char *)&g_IRoSts->FwdAmpManufacture_Lte08_M		, 	(char *)&g_IRoCFnCSts->FwdAmpManufacture_Lte08_M	, 	1, Ret);
	Ret = MemCompare((char *)&g_IRoSts->FwdAmpCapability_Lte08_M		, 	(char *)&g_IRoCFnCSts->FwdAmpCapability_Lte08_M		, 	1, Ret);
	Ret = MemCompare((char *)&g_IRoSts->FwdAmpSerial_Lte08_M			, 	(char *)&g_IRoCFnCSts->FwdAmpSerial_Lte08_M			, 	4, Ret);
	Ret = MemCompare((char *)&g_IRoSts->FwdAmpSwVer_Lte08_M				, 	(char *)&g_IRoCFnCSts->FwdAmpSwVer_Lte08_M			, 	1, Ret);

	Ret = MemCompare((char *)&g_IRoSts->FwdAmpManufacture_WLte21_S		, 	(char *)&g_IRoCFnCSts->FwdAmpManufacture_WLte21_S	, 	1, Ret);
	Ret = MemCompare((char *)&g_IRoSts->FwdAmpCapability_WLte21_S		, 	(char *)&g_IRoCFnCSts->FwdAmpCapability_WLte21_S	, 	1, Ret);
	Ret = MemCompare((char *)&g_IRoSts->FwdAmpSerial_WLte21_S			, 	(char *)&g_IRoCFnCSts->FwdAmpSerial_WLte21_S		, 	4, Ret);
	Ret = MemCompare((char *)&g_IRoSts->FwdAmpSwVer_WLte21_S			, 	(char *)&g_IRoCFnCSts->FwdAmpSwVer_WLte21_S			, 	1, Ret);

	Ret = MemCompare((char *)&g_IRoSts->FwdAmpManufacture_WLte21_M		, 	(char *)&g_IRoCFnCSts->FwdAmpManufacture_WLte21_M	, 	1, Ret);
	Ret = MemCompare((char *)&g_IRoSts->FwdAmpCapability_WLte21_M		, 	(char *)&g_IRoCFnCSts->FwdAmpCapability_WLte21_M	, 	1, Ret);
	Ret = MemCompare((char *)&g_IRoSts->FwdAmpSerial_WLte21_M			, 	(char *)&g_IRoCFnCSts->FwdAmpSerial_WLte21_M		, 	4, Ret);
	Ret = MemCompare((char *)&g_IRoSts->FwdAmpSwVer_WLte21_M			, 	(char *)&g_IRoCFnCSts->FwdAmpSwVer_WLte21_M			, 	1, Ret);
	
	Ret = MemCompare((char *)&g_IRoSts->FwdAmpManufacture_Lte26_S		, 	(char *)&g_IRoCFnCSts->FwdAmpManufacture_Lte26_S	, 	1, Ret);
	Ret = MemCompare((char *)&g_IRoSts->FwdAmpCapability_Lte26_S		, 	(char *)&g_IRoCFnCSts->FwdAmpCapability_Lte26_S		, 	1, Ret);
	Ret = MemCompare((char *)&g_IRoSts->FwdAmpSerial_Lte26_S			, 	(char *)&g_IRoCFnCSts->FwdAmpSerial_Lte26_S			, 	4, Ret);
	Ret = MemCompare((char *)&g_IRoSts->FwdAmpSwVer_Lte26_S				, 	(char *)&g_IRoCFnCSts->FwdAmpSwVer_Lte26_S			, 	1, Ret);

	Ret = MemCompare((char *)&g_IRoSts->FwdAmpManufacture_Lte26_M		, 	(char *)&g_IRoCFnCSts->FwdAmpManufacture_Lte26_M	, 	1, Ret);
	Ret = MemCompare((char *)&g_IRoSts->FwdAmpCapability_Lte26_M		, 	(char *)&g_IRoCFnCSts->FwdAmpCapability_Lte26_M		, 	1, Ret);
	Ret = MemCompare((char *)&g_IRoSts->FwdAmpSerial_Lte26_M			, 	(char *)&g_IRoCFnCSts->FwdAmpSerial_Lte26_M			, 	4, Ret);
	Ret = MemCompare((char *)&g_IRoSts->FwdAmpSwVer_Lte26_M				, 	(char *)&g_IRoCFnCSts->FwdAmpSwVer_Lte26_M			, 	1, Ret);
	
	//DL State 1Bye Only
	Ret = MemCompare((char *)&g_IRoSts->MhsRoRcuDlState					, 	(char *)&g_IRoCFnCSts->MhsRoRcuDlState				, 	1, Ret);
	Ret = MemCompare((char *)&g_IRoSts->MhsRoDtuFwDlState				, 	(char *)&g_IRoCFnCSts->MhsRoDtuFwDlState			, 	1, Ret);
	Ret = MemCompare((char *)&g_IRoSts->MhsRoDtuFpga1DlState			, 	(char *)&g_IRoCFnCSts->MhsRoDtuFpga1DlState			, 	1, Ret);

	Ret = MemCompare((char *)&g_IRoSts->AmpDlState_2G_Lte08_S			, 	(char *)&g_IRoCFnCSts->AmpDlState_2G_Lte08_S		, 	1, Ret);
	Ret = MemCompare((char *)&g_IRoSts->AmpDlState_Lte08_M				, 	(char *)&g_IRoCFnCSts->AmpDlState_Lte08_M			, 	1, Ret);
	Ret = MemCompare((char *)&g_IRoSts->AmpDlState_Lte18_S				, 	(char *)&g_IRoCFnCSts->AmpDlState_Lte18_S			, 	1, Ret);
	Ret = MemCompare((char *)&g_IRoSts->AmpDlState_Lte18_M				, 	(char *)&g_IRoCFnCSts->AmpDlState_Lte18_M			, 	1, Ret);

	Ret = MemCompare((char *)&g_IRoSts->AmpDlState_WLte21_S				, 	(char *)&g_IRoCFnCSts->AmpDlState_WLte21_S			, 	1, Ret);
	Ret = MemCompare((char *)&g_IRoSts->AmpDlState_WLte21_M				, 	(char *)&g_IRoCFnCSts->AmpDlState_WLte21_M			, 	1, Ret);
	Ret = MemCompare((char *)&g_IRoSts->AmpDlState_Lte26_S				, 	(char *)&g_IRoCFnCSts->AmpDlState_Lte26_S			, 	1, Ret);
	Ret = MemCompare((char *)&g_IRoSts->AmpDlState_Lte26_M				, 	(char *)&g_IRoCFnCSts->AmpDlState_Lte26_M			, 	1, Ret);

	Ret = MemCompare((char *)&g_IRoSts->MhsRoDtuFwDlState_M				, 	(char *)&g_IRoCFnCSts->MhsRoDtuFwDlState_M			, 	1, Ret);
	Ret = MemCompare((char *)&g_IRoSts->MhsRoDtuFpga1DlState_M			, 	(char *)&g_IRoCFnCSts->MhsRoDtuFpga1DlState_M		, 	1, Ret);
	Ret = MemCompare((char *)&g_IRoSts->PsuDlState						, 	(char *)&g_IRoCFnCSts->PsuDlState					, 	1, Ret);

	Ret = MemCompare((char *)&g_IRoSts->TypeMissmatch					, 	(char *)&g_IRoCFnCSts->TypeMissmatch				, 	1, Ret);		//2017-04-24 TypeMissmatch
	

	//2016-08-05 check?
	///////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////
	//Interal
	///////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////
#ifdef NEVER
	//2015-11-20
	Ret = MemCompare((char *)&g_IRoSts->AmpFwdDelayOffset			, 	(char *)&g_IRoCFnCSts->AmpFwdDelayOffset			,   8, Ret);

	if (g_SysSts->SlimApply != TRUE)	//2016-05-24
	{
		Ret = MemCompare((char *)&g_IRoSts->DigFwdDelayOffset			, 	(char *)&g_IRoCFnCSts->DigFwdDelayOffset			,  16, Ret);		//2016-05-24	12, Ret);
	}
	else
	{
		Ret = MemCompare((char *)&g_IRoSts->DigFwdDelayOffset			, 	(char *)&g_IRoCFnCSts->DigFwdDelayOffset			,  12, Ret);		//2016-05-24	
	}

	Ret = MemCompare((char *)&g_IRoSts->AmpRvs0DelayOffset			, 	(char *)&g_IRoCFnCSts->AmpRvs0DelayOffset			, 	8, Ret);
	Ret = MemCompare((char *)&g_IRoSts->DigRvs0DelayOffset			, 	(char *)&g_IRoCFnCSts->DigRvs0DelayOffset			,  12, Ret);
#endif /* NEVER */


	if (Ret == TRUE)
	{
		if (DebugCheckFunc(DEBUG_3TH_CFNC, DEBUG_2ND_TX_ENABLE)) 
		{
			fw_dbgf( D_COM_CK, VT_BLUE "g_IRoCFnCSts\n" VT_END);
			fw_dbghf( D_INFO, (BYTE*)g_IRoCFnCSts, sizeof(ST_IROStsStr), 8, "" );
			fw_dbgf( D_COM_CK, VT_BLUE "End\n" VT_END);
			
			fw_dbgf( D_COM_CK, VT_BLUE "g_IRoSts\n" VT_END);
			fw_dbghf( D_INFO, (BYTE*)g_IRoSts, sizeof(ST_IROStsStr), 8, "" );
			fw_dbgf( D_COM_CK, VT_BLUE "End\n" VT_END);
		}
	}
	//memcpy(g_IRoCFnCSts, g_IRoSts, sizeof(ST_ADD_ON_ROStsStr));
	
	return Ret;

}


INT8U AidCFCStsCheck( void )
{
	INT8U Ret = FALSE;

	if (g_SysSts->BroadSts.ValidBroadcastTimeRecvFlag != TRUE)
	{
		if (DebugCheckFunc(DEBUG_3TH_CFC, DEBUG_2ND_TX_ENABLE)) 
		{
			fw_dbgf( D_COM_CK, VT_RED "ValidBroadcastTimeRecvFlag[%d]\n" VT_END, g_SysSts->BroadSts.ValidBroadcastTimeRecvFlag);
		}		
		return FALSE;
	}

	Ret = MemCompare((char *)&g_IRoSts->TempUpperLmt, 				(char *)&g_IRoCFCSts->TempUpperLmt, 				1, Ret);

	Ret = MemCompare((char *)&g_IRoSts->OpComUse, 					(char *)&g_IRoCFCSts->OpComUse, 					1, Ret);
	
	Ret = MemCompare((char *)&g_IRoSts->CdmaUse, 					(char *)&g_IRoCFCSts->CdmaUse, 						1, Ret);
	Ret = MemCompare((char *)&g_IRoSts->WcdmaUse, 					(char *)&g_IRoCFCSts->WcdmaUse, 					1, Ret);
	
	Ret = MemCompare((char *)&g_IRoSts->OsmInsert, 					(char *)&g_IRoCFCSts->OsmInsert, 					1, Ret);

	Ret = MemCompare((char *)&g_IRoSts->LDMod, 						(char *)&g_IRoCFCSts->LDMod, 						1, Ret);
	Ret = MemCompare((char *)&g_IRoSts->LDPnaOffset, 				(char *)&g_IRoCFCSts->LDPnaOffset, 					1, Ret);
	Ret = MemCompare((char *)&g_IRoSts->LDPnbOffset, 				(char *)&g_IRoCFCSts->LDPnbOffset, 					1, Ret);
	Ret = MemCompare((char *)&g_IRoSts->LDEcIo, 					(char *)&g_IRoCFCSts->LDEcIo, 						1, Ret);

	Ret = MemCompare((char *)&g_IRoSts->MainPathOnOff_2G, 			(char *)&g_IRoCFCSts->MainPathOnOff_2G, 			1, Ret);

	Ret = MemCompare((char *)&g_IRoSts->Lte08SisoUse, 				(char *)&g_IRoCFCSts->Lte08SisoUse, 				1, Ret);
	Ret = MemCompare((char *)&g_IRoSts->Lte08MimoUse, 				(char *)&g_IRoCFCSts->Lte08MimoUse, 				1, Ret);

//2016-10-25	if (g_IRoSts->SectorModeUse._3G != g_IRoCFCSts->SectorModeUse._3G) Ret = FALSE;

	Ret = MemCompare((char *)&g_IRoSts->PD0PwrLowerLmt, 			(char *)&g_IRoCFCSts->PD0PwrLowerLmt, 				1, Ret);
	Ret = MemCompare((char *)&g_IRoSts->ExtPD0PwrLowerLmt, 			(char *)&g_IRoCFCSts->ExtPD0PwrLowerLmt, 			1, Ret);

	Ret = MemCompare((char *)&g_IRoSts->DrvRvsAmpOnOff_2G_Lte08_S, 	(char *)&g_IRoCFCSts->DrvRvsAmpOnOff_2G_Lte08_S, 	1, Ret);
	Ret = MemCompare((char *)&g_IRoSts->DrvRvsAmpOnOff_Lte08_M, 	(char *)&g_IRoCFCSts->DrvRvsAmpOnOff_Lte08_M, 		1, Ret);

	Ret = MemCompare((char *)&g_IRoSts->FwdOutDtuAttn_3G_S, 		(char *)&g_IRoCFCSts->FwdOutDtuAttn_3G_S, 			1, Ret);
	Ret = MemCompare((char *)&g_IRoSts->FwdOutDtuAttn_2G, 			(char *)&g_IRoCFCSts->FwdOutDtuAttn_2G, 			1, Ret);
	Ret = MemCompare((char *)&g_IRoSts->FwdOutDtuAttn_Lte08_S, 		(char *)&g_IRoCFCSts->FwdOutDtuAttn_Lte08_S, 		1, Ret);

	Ret = MemCompare((char *)&g_IRoSts->FwdOutUpperLmt_Lte18_S, 	(char *)&g_IRoCFCSts->FwdOutUpperLmt_Lte18_S, 		2, Ret);
	Ret = MemCompare((char *)&g_IRoSts->FwdOutLowerLmt_Lte18_S, 	(char *)&g_IRoCFCSts->FwdOutLowerLmt_Lte18_S, 		2, Ret);

	Ret = MemCompare((char *)&g_IRoSts->FwdOutAttn_Lte18_S, 		(char *)&g_IRoCFCSts->FwdOutAttn_Lte18_S, 			1, Ret);

	Ret = MemCompare((char *)&g_IRoSts->FwdOutUpperLmt_2G_Lte08_S, 	(char *)&g_IRoCFCSts->FwdOutUpperLmt_2G_Lte08_S, 	2, Ret);
	Ret = MemCompare((char *)&g_IRoSts->FwdOutUpperLmt_2G_Lte08_S, 	(char *)&g_IRoCFCSts->FwdOutUpperLmt_2G_Lte08_S, 	1, Ret);

	Ret = MemCompare((char *)&g_IRoSts->AutoSDOnOff, 				(char *)&g_IRoCFCSts->AutoSDOnOff, 					1, Ret);
	Ret = MemCompare((char *)&g_IRoSts->GreenModeUse, 				(char *)&g_IRoCFCSts->GreenModeUse, 				1, Ret);

	Ret = MemCompare((char *)&g_IRoSts->GreenModeStartTime, 		(char *)&g_IRoCFCSts->GreenModeStartTime, 			2, Ret);
	Ret = MemCompare((char *)&g_IRoSts->GreenModeStopTime, 			(char *)&g_IRoCFCSts->GreenModeStopTime, 			2, Ret);

	Ret = MemCompare((char *)&g_IRoSts->DigitalSleepModeOnOff, 		(char *)&g_IRoCFCSts->DigitalSleepModeOnOff, 		1, Ret);
	Ret = MemCompare((char *)&g_IRoSts->MimoStandbyModeOnOff, 		(char *)&g_IRoCFCSts->MimoStandbyModeOnOff, 		1, Ret);

	Ret = MemCompare((char *)&g_IRoSts->Lte08FwdPathSel, 			(char *)&g_IRoCFCSts->Lte08FwdPathSel, 				1, Ret);
	Ret = MemCompare((char *)&g_IRoSts->Lte18FwdPathSel, 			(char *)&g_IRoCFCSts->Lte18FwdPathSel, 				1, Ret);
	
	Ret = MemCompare((char *)&g_IRoSts->AmpStandbyModeOnOff, 		(char *)&g_IRoCFCSts->AmpStandbyModeOnOff, 			1, Ret);
	Ret = MemCompare((char *)&g_IRoSts->AmpStandbyModeStartTime, 	(char *)&g_IRoCFCSts->AmpStandbyModeStartTime, 		2, Ret);
	Ret = MemCompare((char *)&g_IRoSts->AmpStandbyModeEndTime, 		(char *)&g_IRoCFCSts->AmpStandbyModeEndTime, 		2, Ret);
	Ret = MemCompare((char *)&g_IRoSts->AmpStandbyModePath, 		(char *)&g_IRoCFCSts->AmpStandbyModePath, 			2, Ret);

	Ret = MemCompare((char *)&g_IRoSts->Lte21FwdPathSel, 			(char *)&g_IRoCFCSts->Lte21FwdPathSel, 				1, Ret);
	Ret = MemCompare((char *)&g_IRoSts->Lte26FwdPathSel, 			(char *)&g_IRoCFCSts->Lte26FwdPathSel, 				1, Ret);

	 //2019-05-26 AMP,Mimo Standby mode
	Ret = MemCompare((char *)&g_IRoSts->AmpStandbyModeEmergencyClearOnOff, 	(char *)&g_IRoCFCSts->AmpStandbyModeEmergencyClearOnOff, 1, Ret);
	Ret = MemCompare((char *)&g_IRoSts->AmpStandbyModeEmergencyClearLvl, 	(char *)&g_IRoCFCSts->AmpStandbyModeEmergencyClearLvl, sizeof(ST_AmpStandbyModeEmergencyClearLvl), Ret);

	Ret = MemCompare((char *)&g_IRoSts->MimoStandbyModeEnterLvl, 	(char *)&g_IRoCFCSts->MimoStandbyModeEnterLvl, sizeof(ST_AmpStandbyModeEmergencyClearLvl), Ret);
	Ret = MemCompare((char *)&g_IRoSts->MimoStandbyModeClearLvl, 	(char *)&g_IRoCFCSts->MimoStandbyModeClearLvl, sizeof(ST_AmpStandbyModeEmergencyClearLvl), Ret);

	Ret = MemCompare((char *)&g_IRoSts->MimoStandbyModeStartTime, 	(char *)&g_IRoCFCSts->MimoStandbyModeStartTime, 	2, Ret);
	Ret = MemCompare((char *)&g_IRoSts->MimoStandbyModeEndTime, 	(char *)&g_IRoCFCSts->MimoStandbyModeEndTime, 		2, Ret);


		//2020-04-16 20pncr
	Ret = MemCompare((char *)&g_IRoSts->AsmMultiSch, 					(char *)&g_IRoCFCSts->AsmMultiSch, sizeof(ST_AsmMultiSch), Ret);
	Ret = MemCompare((char *)&g_IRoSts->MimoStandbyEnterContinueTime, 	(char *)&g_IRoCFCSts->MimoStandbyEnterContinueTime, 2, Ret);
	Ret = MemCompare((char *)&g_IRoSts->MimoStandbyExitContinueTime, 	(char *)&g_IRoCFCSts->MimoStandbyExitContinueTime, 	2, Ret);
	Ret = MemCompare((char *)&g_IRoSts->CellSleepModeOnOff, 			(char *)&g_IRoCFCSts->CellSleepModeOnOff, 			1, Ret);


	Ret = MemCompare((char *)&g_IRoSts->CWOnOff_3G_S, 				(char *)&g_IRoCFCSts->CWOnOff_3G_S, 				1, Ret);

	Ret = MemCompare((char *)&g_IRoSts->AutoReportTime, 			(char *)&g_IRoCFCSts->AutoReportTime, 				2, Ret);

	Ret = MemCompare((char *)&g_IRoSts->CWOnOff_2G_S, 				(char *)&g_IRoCFCSts->CWOnOff_2G_S, 				1, Ret);

	Ret = MemCompare((char *)&g_IRoSts->FA_2G, 						(char *)&g_IRoCFCSts->FA_2G, 						6, Ret);
	Ret = MemCompare((char *)&g_IRoSts->FA_3G, 						(char *)&g_IRoCFCSts->FA_3G, 						4, Ret);

	Ret = MemCompare((char *)&g_IRoSts->DelaySet_Lte08, 			(char *)&g_IRoCFCSts->DelaySet_Lte08, 				2, Ret);

//	Ret = MemCompare((char *)&g_IRoSts->IDSet, 						(char *)&g_IRoCFCSts->IDSet, 						3, Ret);

	Ret = MemCompare((char *)&g_IRoSts->BandSelect_Lte08, 			(char *)&g_IRoCFCSts->BandSelect_Lte08, 			1, Ret);

	Ret = MemCompare((char *)&g_IRoSts->BipAlarmCnt, 				(char *)&g_IRoCFCSts->BipAlarmCnt, 					1, Ret);
	Ret = MemCompare((char *)&g_IRoSts->BipSumTime, 				(char *)&g_IRoCFCSts->BipSumTime, 					2, Ret);
	Ret = MemCompare((char *)&g_IRoSts->EBER, 						(char *)&g_IRoCFCSts->EBER, 						1, Ret);

	Ret = MemCompare((char *)&g_IRoSts->FwdOutUpperLmt_Lte08_M, 	(char *)&g_IRoCFCSts->FwdOutUpperLmt_Lte08_M, 		2, Ret);
	Ret = MemCompare((char *)&g_IRoSts->FwdOutLowerLmt_Lte08_M, 	(char *)&g_IRoCFCSts->FwdOutLowerLmt_Lte08_M, 		2, Ret);
	Ret = MemCompare((char *)&g_IRoSts->FwdOutAttn_Lte08_M, 		(char *)&g_IRoCFCSts->FwdOutAttn_Lte08_M, 			1, Ret);
	
	Ret = MemCompare((char *)&g_IRoSts->FwdOutLowerLmt_2G_Lte08_S, 	(char *)&g_IRoCFCSts->FwdOutLowerLmt_2G_Lte08_S, 	2, Ret);

	Ret = MemCompare((char *)&g_IRoSts->FwdOutUpperLmt_Lte18_M, 	(char *)&g_IRoCFCSts->FwdOutUpperLmt_Lte18_M, 		2, Ret);
	Ret = MemCompare((char *)&g_IRoSts->FwdOutLowerLmt_Lte18_M, 	(char *)&g_IRoCFCSts->FwdOutLowerLmt_Lte18_M, 		2, Ret);
	Ret = MemCompare((char *)&g_IRoSts->FwdOutAttn_Lte18_M, 		(char *)&g_IRoCFCSts->FwdOutAttn_Lte18_M, 			1, Ret);

	Ret = MemCompare((char *)&g_IRoSts->RvsGainBalance_Lte08_M, 	(char *)&g_IRoCFCSts->RvsGainBalance_Lte08_M, 		1, Ret);
	Ret = MemCompare((char *)&g_IRoSts->RvsGainBalance_2G_Lte08_S, 	(char *)&g_IRoCFCSts->RvsGainBalance_2G_Lte08_S, 	1, Ret);

	Ret = MemCompare((char *)&g_IRoSts->RvsGainBalanceOnOff, 		(char *)&g_IRoCFCSts->RvsGainBalanceOnOff, 			2, Ret);

	Ret = MemCompare((char *)&g_IRoSts->CWOnOff_Lte08_S, 			(char *)&g_IRoCFCSts->CWOnOff_Lte08_S, 				1, Ret);
	Ret = MemCompare((char *)&g_IRoSts->CWOnOff_Lte08_M, 			(char *)&g_IRoCFCSts->CWOnOff_Lte08_M, 				1, Ret);
	
	Ret = MemCompare((char *)&g_IRoSts->CWFreq_3G_S, 				(char *)&g_IRoCFCSts->CWFreq_3G_S, 					4, Ret);
	Ret = MemCompare((char *)&g_IRoSts->CWFreq_2G_S, 				(char *)&g_IRoCFCSts->CWFreq_2G_S, 					4, Ret);
	Ret = MemCompare((char *)&g_IRoSts->CWFreq_Lte08_S, 			(char *)&g_IRoCFCSts->CWFreq_Lte08_S, 				4, Ret);
	Ret = MemCompare((char *)&g_IRoSts->CWFreq_Lte08_M, 			(char *)&g_IRoCFCSts->CWFreq_Lte08_M, 				4, Ret);

	Ret = MemCompare((char *)&g_IRoSts->BandSelect_Lte18, 			(char *)&g_IRoCFCSts->BandSelect_Lte18, 			1, Ret);
	Ret = MemCompare((char *)&g_IRoSts->BandSelect_Lte21, 			(char *)&g_IRoCFCSts->BandSelect_Lte21, 			1, Ret);
	Ret = MemCompare((char *)&g_IRoSts->BandSelect_Lte26, 			(char *)&g_IRoCFCSts->BandSelect_Lte26, 			1, Ret);

	Ret = MemCompare((char *)&g_IRoSts->Lte18SisoUse, 				(char *)&g_IRoCFCSts->Lte18SisoUse, 				1, Ret);
	Ret = MemCompare((char *)&g_IRoSts->Lte18MimoUse, 				(char *)&g_IRoCFCSts->Lte18MimoUse, 				1, Ret);
	Ret = MemCompare((char *)&g_IRoSts->Lte21SisoUse, 				(char *)&g_IRoCFCSts->Lte21SisoUse, 				1, Ret);
	Ret = MemCompare((char *)&g_IRoSts->Lte21MimoUse, 				(char *)&g_IRoCFCSts->Lte21MimoUse, 				1, Ret);
	Ret = MemCompare((char *)&g_IRoSts->Lte26SisoUse, 				(char *)&g_IRoCFCSts->Lte26SisoUse, 				1, Ret);
	Ret = MemCompare((char *)&g_IRoSts->Lte26MimoUse, 				(char *)&g_IRoCFCSts->Lte26MimoUse, 				1, Ret);

	Ret = MemCompare((char *)&g_IRoSts->OSMCtrl, 					(char *)&g_IRoCFCSts->OSMCtrl, 						2, Ret);
	
	Ret = MemCompare((char *)&g_IRoSts->ExtFAN_Auto, 				(char *)&g_IRoCFCSts->ExtFAN_Auto, 					1, Ret);
	Ret = MemCompare((char *)&g_IRoSts->ExtFANOnOff, 				(char *)&g_IRoCFCSts->ExtFANOnOff, 					1, Ret);
//2016-11-15	Ret = MemCompare((char *)&g_IRoSts->ExtFANOnAction, 			(char *)&g_IRoCFCSts->ExtFANOnAction, 				1, Ret);
//2016-11-15	Ret = MemCompare((char *)&g_IRoSts->ExtFANOffAction, 			(char *)&g_IRoCFCSts->ExtFANOffAction, 				1, Ret);
	
	Ret = MemCompare((char *)&g_IRoSts->FAN2_Auto, 					(char *)&g_IRoCFCSts->FAN2_Auto, 					1, Ret);
	Ret = MemCompare((char *)&g_IRoSts->FAN2OnOff, 					(char *)&g_IRoCFCSts->FAN2OnOff, 					1, Ret);
	Ret = MemCompare((char *)&g_IRoSts->FAN2OnAction, 				(char *)&g_IRoCFCSts->FAN2OnAction, 				1, Ret);
	Ret = MemCompare((char *)&g_IRoSts->FAN2OffAction, 				(char *)&g_IRoCFCSts->FAN2OffAction, 				1, Ret);

	Ret = MemCompare((char *)&g_IRoSts->PeriodFanOnOff, 			(char *)&g_IRoCFCSts->PeriodFanOnOff, 				1, Ret);	//2021-09-24

	Ret = MemCompare((char *)&g_IRoSts->DelaySet_Lte18, 			(char *)&g_IRoCFCSts->DelaySet_Lte18, 				2, Ret);
	Ret = MemCompare((char *)&g_IRoSts->DelaySet_Lte21, 			(char *)&g_IRoCFCSts->DelaySet_Lte21, 				2, Ret);
	Ret = MemCompare((char *)&g_IRoSts->DelaySet_Lte26, 			(char *)&g_IRoCFCSts->DelaySet_Lte26, 				2, Ret);

	Ret = MemCompare((char *)&g_IRoSts->DrvRvsAmpOnOff_WLte21_S, 	(char *)&g_IRoCFCSts->DrvRvsAmpOnOff_WLte21_S, 		1, Ret);
	Ret = MemCompare((char *)&g_IRoSts->DrvRvsAmpOnOff_WLte21_M, 	(char *)&g_IRoCFCSts->DrvRvsAmpOnOff_WLte21_M, 		1, Ret);
	Ret = MemCompare((char *)&g_IRoSts->DrvRvsAmpOnOff_Lte26_20M_S, (char *)&g_IRoCFCSts->DrvRvsAmpOnOff_Lte26_20M_S, 	1, Ret);
	Ret = MemCompare((char *)&g_IRoSts->DrvRvsAmpOnOff_Lte26_20M_M, (char *)&g_IRoCFCSts->DrvRvsAmpOnOff_Lte26_20M_M, 	1, Ret);
	Ret = MemCompare((char *)&g_IRoSts->DrvRvsAmpOnOff_Lte18_S, 	(char *)&g_IRoCFCSts->DrvRvsAmpOnOff_Lte18_S, 		1, Ret);
	Ret = MemCompare((char *)&g_IRoSts->DrvRvsAmpOnOff_Lte18_M, 	(char *)&g_IRoCFCSts->DrvRvsAmpOnOff_Lte18_M, 		1, Ret);
	Ret = MemCompare((char *)&g_IRoSts->DrvRvsAmpOnOff_Lte26_10M_S, (char *)&g_IRoCFCSts->DrvRvsAmpOnOff_Lte26_10M_S, 	1, Ret);
	Ret = MemCompare((char *)&g_IRoSts->DrvRvsAmpOnOff_Lte26_10M_M, (char *)&g_IRoCFCSts->DrvRvsAmpOnOff_Lte26_10M_M, 	1, Ret);
	Ret = MemCompare((char *)&g_IRoSts->DrvRvsAmpOnOff_WLte21_S, 	(char *)&g_IRoCFCSts->DrvRvsAmpOnOff_WLte21_S, 		1, Ret);
	Ret = MemCompare((char *)&g_IRoSts->DrvRvsAmpOnOff_WLte21_S, 	(char *)&g_IRoCFCSts->DrvRvsAmpOnOff_WLte21_S, 		1, Ret);

	Ret = MemCompare((char *)&g_IRoSts->FwdOutUpperLmt_WLte21_S, 	(char *)&g_IRoCFCSts->FwdOutUpperLmt_WLte21_S, 		2, Ret);
	Ret = MemCompare((char *)&g_IRoSts->FwdOutLowerLmt_WLte21_S, 	(char *)&g_IRoCFCSts->FwdOutLowerLmt_WLte21_S, 		2, Ret);
	Ret = MemCompare((char *)&g_IRoSts->FwdOutAttn_WLte21_S, 		(char *)&g_IRoCFCSts->FwdOutAttn_WLte21_S, 			1, Ret);

	Ret = MemCompare((char *)&g_IRoSts->FwdOutUpperLmt_WLte21_M, 	(char *)&g_IRoCFCSts->FwdOutUpperLmt_WLte21_M, 		2, Ret);
	Ret = MemCompare((char *)&g_IRoSts->FwdOutLowerLmt_WLte21_M, 	(char *)&g_IRoCFCSts->FwdOutLowerLmt_WLte21_M, 		2, Ret);
	Ret = MemCompare((char *)&g_IRoSts->FwdOutAttn_WLte21_M, 		(char *)&g_IRoCFCSts->FwdOutAttn_WLte21_M, 			1, Ret);

	Ret = MemCompare((char *)&g_IRoSts->FwdOutDtuAttn_Lte26_20M_S, 	(char *)&g_IRoCFCSts->FwdOutDtuAttn_Lte26_20M_S, 	1, Ret);
	Ret = MemCompare((char *)&g_IRoSts->FwdOutDtuAttn_Lte26_20M_M, 	(char *)&g_IRoCFCSts->FwdOutDtuAttn_Lte26_20M_M, 	1, Ret);

	Ret = MemCompare((char *)&g_IRoSts->FwdOutDtuAttn_Lte21_S, 		(char *)&g_IRoCFCSts->FwdOutDtuAttn_Lte21_S,	 	1, Ret);
	Ret = MemCompare((char *)&g_IRoSts->FwdOutDtuAttn_Lte21_M, 		(char *)&g_IRoCFCSts->FwdOutDtuAttn_Lte21_M,	 	1, Ret);
	Ret = MemCompare((char *)&g_IRoSts->FwdOutDtuAttn_3G_M, 		(char *)&g_IRoCFCSts->FwdOutDtuAttn_3G_M,	 		1, Ret);

	Ret = MemCompare((char *)&g_IRoSts->CWOnOff_Lte18_S, 			(char *)&g_IRoCFCSts->CWOnOff_Lte18_S, 				1, Ret);
	Ret = MemCompare((char *)&g_IRoSts->CWOnOff_Lte18_M, 			(char *)&g_IRoCFCSts->CWOnOff_Lte18_M, 				1, Ret);
	
	Ret = MemCompare((char *)&g_IRoSts->CWFreq_Lte18_S, 			(char *)&g_IRoCFCSts->CWFreq_Lte18_S, 				4, Ret);
	Ret = MemCompare((char *)&g_IRoSts->CWFreq_Lte18_M, 			(char *)&g_IRoCFCSts->CWFreq_Lte18_M, 				4, Ret);

	Ret = MemCompare((char *)&g_IRoSts->CWOnOff_Lte21_S, 			(char *)&g_IRoCFCSts->CWOnOff_Lte21_S, 				1, Ret);
	Ret = MemCompare((char *)&g_IRoSts->CWOnOff_Lte21_M, 			(char *)&g_IRoCFCSts->CWOnOff_Lte21_M, 				1, Ret);
	Ret = MemCompare((char *)&g_IRoSts->CWOnOff_Lte26_20M_S, 		(char *)&g_IRoCFCSts->CWOnOff_Lte26_20M_S, 			1, Ret);
	Ret = MemCompare((char *)&g_IRoSts->CWOnOff_Lte26_20M_M, 		(char *)&g_IRoCFCSts->CWOnOff_Lte26_20M_M, 			1, Ret);

	Ret = MemCompare((char *)&g_IRoSts->CWFreq_Lte21_S, 			(char *)&g_IRoCFCSts->CWFreq_Lte21_S, 				4, Ret);
	Ret = MemCompare((char *)&g_IRoSts->CWFreq_Lte21_M, 			(char *)&g_IRoCFCSts->CWFreq_Lte21_M, 				4, Ret);
	Ret = MemCompare((char *)&g_IRoSts->CWFreq_Lte26_20M_S, 		(char *)&g_IRoCFCSts->CWFreq_Lte26_20M_S, 			4, Ret);
	Ret = MemCompare((char *)&g_IRoSts->CWFreq_Lte26_20M_M, 		(char *)&g_IRoCFCSts->CWFreq_Lte26_20M_M, 			4, Ret);

	Ret = MemCompare((char *)&g_IRoSts->CWFreq_3G_M, 				(char *)&g_IRoCFCSts->CWFreq_3G_M, 					4, Ret);
	Ret = MemCompare((char *)&g_IRoSts->CWOnOff_3G_M, 				(char *)&g_IRoCFCSts->CWOnOff_3G_M, 				1, Ret);

	Ret = MemCompare((char *)&g_IRoSts->C_DL_ResultSts, 			(char *)&g_IRoCFCSts->C_DL_ResultSts, 				20, Ret);
	Ret = MemCompare((char *)&g_IRoSts->AlarmLogOnOff, 				(char *)&g_IRoCFCSts->AlarmLogOnOff, 				1, Ret);
	Ret = MemCompare((char *)&g_IRoSts->AlarmLogCount, 				(char *)&g_IRoCFCSts->AlarmLogCount, 				1, Ret);

	Ret = MemCompare((char *)&g_IRoSts->UDAOnOff, 					(char *)&g_IRoCFCSts->UDAOnOff, 					4, Ret);
	Ret = MemCompare((char *)&g_IRoSts->OpticChangeOverOnOff, 		(char *)&g_IRoCFCSts->OpticChangeOverOnOff, 		1, Ret);
	Ret = MemCompare((char *)&g_IRoSts->RvsSpuriousPayLoadOnOff, 	(char *)&g_IRoCFCSts->RvsSpuriousPayLoadOnOff,	 	1, Ret);
	
	Ret = MemCompare((char *)&g_IRoSts->StatsBasePeriod, 			(char *)&g_IRoCFCSts->StatsBasePeriod, 				2, Ret);
	Ret = MemCompare((char *)&g_IRoSts->StatsReportPeriod, 			(char *)&g_IRoCFCSts->StatsReportPeriod, 			1, Ret);

	Ret = MemCompare((char *)&g_IRoSts->RvsGainBalance_Lte21_S, 	(char *)&g_IRoCFCSts->RvsGainBalance_Lte21_S, 		1, Ret);
	Ret = MemCompare((char *)&g_IRoSts->RvsGainBalance_Lte21_M, 	(char *)&g_IRoCFCSts->RvsGainBalance_Lte21_M, 		1, Ret);

	Ret = MemCompare((char *)&g_IRoSts->RvsGainBalance_Lte26_20M_S, (char *)&g_IRoCFCSts->RvsGainBalance_Lte26_20M_S, 	1, Ret);
	Ret = MemCompare((char *)&g_IRoSts->RvsGainBalance_Lte26_20M_M, (char *)&g_IRoCFCSts->RvsGainBalance_Lte26_20M_M, 	1, Ret);
	Ret = MemCompare((char *)&g_IRoSts->RvsGainBalance_Lte18_S, 	(char *)&g_IRoCFCSts->RvsGainBalance_Lte18_S, 		1, Ret);
	Ret = MemCompare((char *)&g_IRoSts->RvsGainBalance_Lte18_M, 	(char *)&g_IRoCFCSts->RvsGainBalance_Lte18_M, 		1, Ret);

	Ret = MemCompare((char *)&g_IRoSts->CWOnOff_Lte26_10M_S, 		(char *)&g_IRoCFCSts->CWOnOff_Lte26_10M_S, 			1, Ret);
	Ret = MemCompare((char *)&g_IRoSts->CWOnOff_Lte26_10M_M, 		(char *)&g_IRoCFCSts->CWOnOff_Lte26_10M_M, 			1, Ret);

	Ret = MemCompare((char *)&g_IRoSts->CWFreq_Lte26_10M_S, 		(char *)&g_IRoCFCSts->CWFreq_Lte26_10M_S, 			4, Ret);
	Ret = MemCompare((char *)&g_IRoSts->CWFreq_Lte26_10M_M, 		(char *)&g_IRoCFCSts->CWFreq_Lte26_10M_M, 			4, Ret);

	Ret = MemCompare((char *)&g_IRoSts->RvsGainBalance_Lte26_10M_S,	(char *)&g_IRoCFCSts->RvsGainBalance_Lte26_10M_S, 	1, Ret);
	Ret = MemCompare((char *)&g_IRoSts->RvsGainBalance_Lte26_10M_M, (char *)&g_IRoCFCSts->RvsGainBalance_Lte26_10M_M, 	1, Ret);

	Ret = MemCompare((char *)&g_IRoSts->CWOnOff_2G_M, 				(char *)&g_IRoCFCSts->CWOnOff_2G_M, 				1, Ret);
	Ret = MemCompare((char *)&g_IRoSts->CWFreq_2G_M, 				(char *)&g_IRoCFCSts->CWFreq_2G_M, 					4, Ret);

		//2021-09-24
	Ret = MemCompare((char *)&g_IRoSts->Rssi_High_Lte08_S[0]		, (char *)&g_IRoCFCSts->Rssi_High_Lte08_S[0]		, 	2, Ret);
	Ret = MemCompare((char *)&g_IRoSts->Rssi_High_Lte18_S[0]		, (char *)&g_IRoCFCSts->Rssi_High_Lte18_S[0]		, 	2, Ret);
	Ret = MemCompare((char *)&g_IRoSts->Rssi_High_3G_S[0]			, (char *)&g_IRoCFCSts->Rssi_High_3G_S[0]			, 	2, Ret);	//2021-09-24:11-25
	Ret = MemCompare((char *)&g_IRoSts->Rssi_High_Lte21_S[0]		, (char *)&g_IRoCFCSts->Rssi_High_Lte21_S[0]		, 	2, Ret);	//2021-09-24:11-25
	Ret = MemCompare((char *)&g_IRoSts->Rssi_High_Lte26_20M_S[0]	, (char *)&g_IRoCFCSts->Rssi_High_Lte26_20M_S[0]	, 	2, Ret);
	Ret = MemCompare((char *)&g_IRoSts->Rssi_High_Lte26_10M_S[0]	, (char *)&g_IRoCFCSts->Rssi_High_Lte26_10M_S[0]	, 	2, Ret);
	Ret = MemCompare((char *)&g_IRoSts->Rssi_High_Lte08_M[0]		, (char *)&g_IRoCFCSts->Rssi_High_Lte08_M[0]		, 	2, Ret);
	Ret = MemCompare((char *)&g_IRoSts->Rssi_High_Lte18_M[0]		, (char *)&g_IRoCFCSts->Rssi_High_Lte18_M[0]		, 	2, Ret);
	Ret = MemCompare((char *)&g_IRoSts->Rssi_High_3G_M[0]			, (char *)&g_IRoCFCSts->Rssi_High_3G_M[0]			, 	2, Ret);	//2021-09-24:11-25
	Ret = MemCompare((char *)&g_IRoSts->Rssi_High_Lte21_M[0]		, (char *)&g_IRoCFCSts->Rssi_High_Lte21_M[0]		, 	2, Ret);	//2021-09-24:11-25
	Ret = MemCompare((char *)&g_IRoSts->Rssi_High_Lte26_20M_M[0]	, (char *)&g_IRoCFCSts->Rssi_High_Lte26_20M_M[0]	, 	2, Ret);
	Ret = MemCompare((char *)&g_IRoSts->Rssi_High_Lte26_10M_M[0]	, (char *)&g_IRoCFCSts->Rssi_High_Lte26_10M_M[0]	, 	2, Ret);
	Ret = MemCompare((char *)&g_IRoSts->Rssi_High_ContinueTime[0]	, (char *)&g_IRoCFCSts->Rssi_High_ContinueTime[0]	, 	2, Ret);
	Ret = MemCompare((char *)&g_IRoSts->Rssi_High_Mode				, (char *)&g_IRoCFCSts->Rssi_High_Mode				, 	1, Ret);

	Ret = MemCompare((char *)&g_IRoSts->FwdOutDtuAttn_Lte26_10M_S,	(char *)&g_IRoCFCSts->FwdOutDtuAttn_Lte26_10M_S, 	1, Ret);
	Ret = MemCompare((char *)&g_IRoSts->FwdOutDtuAttn_Lte26_10M_M,	(char *)&g_IRoCFCSts->FwdOutDtuAttn_Lte26_10M_M, 	1, Ret);

	Ret = MemCompare((char *)&g_IRoSts->FwdOutUpperLmt_Lte26_20M_10M_S,	(char *)&g_IRoCFCSts->FwdOutUpperLmt_Lte26_20M_10M_S, 	2, Ret);
	Ret = MemCompare((char *)&g_IRoSts->FwdOutLowerLmt_Lte26_20M_10M_S,	(char *)&g_IRoCFCSts->FwdOutLowerLmt_Lte26_20M_10M_S, 	2, Ret);
	Ret = MemCompare((char *)&g_IRoSts->FwdOutAttn_Lte26_20M_10M_S,		(char *)&g_IRoCFCSts->FwdOutAttn_Lte26_20M_10M_S, 		1, Ret);

	Ret = MemCompare((char *)&g_IRoSts->FwdOutUpperLmt_Lte26_20M_10M_M,	(char *)&g_IRoCFCSts->FwdOutUpperLmt_Lte26_20M_10M_M, 	2, Ret);
	Ret = MemCompare((char *)&g_IRoSts->FwdOutLowerLmt_Lte26_20M_10M_M,	(char *)&g_IRoCFCSts->FwdOutLowerLmt_Lte26_20M_10M_M, 	2, Ret);
	Ret = MemCompare((char *)&g_IRoSts->FwdOutAttn_Lte26_20M_10M_M,		(char *)&g_IRoCFCSts->FwdOutAttn_Lte26_20M_10M_M, 		1, Ret);

	Ret = MemCompare((char *)&g_IRoSts->FwdOutDtuAttn_Lte18_S, 		(char *)&g_IRoCFCSts->FwdOutDtuAttn_Lte18_S, 		1, Ret);
	Ret = MemCompare((char *)&g_IRoSts->FwdOutDtuAttn_Lte18_M, 		(char *)&g_IRoCFCSts->FwdOutDtuAttn_Lte18_M, 		1, Ret);

	Ret = MemCompare((char *)&g_IRoSts->FwdOutDtuAttn_Lte08_M, 		(char *)&g_IRoCFCSts->FwdOutDtuAttn_Lte08_M, 		1, Ret);


	if (Ret == TRUE)
	{
		if (DebugCheckFunc(DEBUG_3TH_CFC, DEBUG_2ND_TX_ENABLE)) 
		{
			fw_dbgf( D_COM_CK, VT_BLUE "g_IRoCFCSts\n" VT_END);
			fw_dbghf( D_INFO, (BYTE*)g_IRoCFCSts, sizeof(ST_IROStsStr), 8, "" );
			fw_dbgf( D_COM_CK, VT_BLUE "End\n" VT_END);
			
			fw_dbgf( D_COM_CK, VT_BLUE "g_IRoSts\n" VT_END);
			fw_dbghf( D_INFO, (BYTE*)g_IRoSts, sizeof(ST_IROStsStr), 8, "" );
			fw_dbgf( D_COM_CK, VT_BLUE "End\n" VT_END);
		}
	}
	//memcpy(g_IRoCFCSts, g_IRoSts, sizeof(ST_ADD_ON_ROStsStr));
	
	return Ret;

}


////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////



////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////
// WRCS Protocol
////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////
void GenBodyFrame(INT8U id0, INT8U id1, INT8U id2, INT8U *Data, INT16U nCnt, INT8U Comm, ST_ProtocolPtr * nPtr, INT8U BodyNo, INT8U NodeType)
{
	//NodeType  : NODE_PACKET_SERIAL_GUI, NODE_PACKET_SERIAL_DIGITAL, UDP????	

	int i = 0;
	int DataCnt = 0;

	ST_WRCSFrame *Send = &nPtr->WRCSSend;
	
//semgrep	#if BODY_CNT >= 2								
//semgrep		ST_BodyFrame *BodyFrame = &(Send->BodyFrame[BodyNo]);
//semgrep	#else
	ST_BodyFrame *BodyFrame = &(Send->BodyFrame[0]);
	BodyNo = 0;
//semgrep	#endif

	//fw_dbgf( D_INFO, VT_RED "Start[%d]\n" VT_END, NodeType);

	//fw_dbgf( D_INFO, VT_RED "NodeType[%d], DataCnt[%d]  \n" VT_END, NodeType,  DataCnt);
	//fw_dbgf( D_INFO, VT_RED "BodyNo[%d]\n" VT_END, BodyNo);

	nPtr->SendNodeType = NodeType;
	
	Send->BodyNo = BodyNo;

	BodyFrame->SubID[0] = id0;
	BodyFrame->SubID[1] = id1;
	BodyFrame->SubID[2] = id2;


	BodyFrame->Command = Comm;
	
#if 0
	switch(Comm)
	{
	
		default: 
			BodyFrame->RCode = RCODE_SectorHUB;
		break;
	}
#endif
//2016-08-02	BodyFrame->RCode.Data = RCODE_MiBOS;

	BodyFrame->SubLength = nCnt;
	BodyFrame->SubLen[0] = (INT8U)((nCnt) >> 8);
	BodyFrame->SubLen[1] = (INT8U)((nCnt) >> 0);

	//fw_dbgf( D_INFO, VT_RED "nCnt[%d] \n" VT_END , nCnt);
	
	for(i = 0 ; i < nCnt && i < MAX_PACKET_SIZE; i++)
	{
		BodyFrame->SubData[DataCnt++] = Data[i];
		//fw_dbgf( D_INFO, VT_RED "DataCnt[%d], Data[0x%X]  \n" VT_END , DataCnt,  Data[i]);
	}

	///////////// CRC //
	{
		BodyFrame->Crc = Crc16Calc ((INT8U *)BodyFrame->SubID, 7 + i, 0x0000);///NULL);
		BodyFrame->SubData[DataCnt++] = (INT8U)(BodyFrame->Crc >> 8);
		BodyFrame->SubData[DataCnt++] = (INT8U)(BodyFrame->Crc		);
	}
	BodyFrame->SubData[DataCnt++] = ETX;

	//fw_dbgf( D_INFO, VT_RED "NodeType[%d], DataCnt[%d]  \n" VT_END , NodeType,  DataCnt);

	//fw_dbgf( D_INFO, VT_RED "End[%d]\n" VT_END, NodeType);
	
}

INT32U WRCS_ProtocolCheck( INT16U Len, INT8U* Buff, ST_ProtocolPtr * nPtr )
{
	INT8U ch=0;
	INT16U inx = 0;
	INT32U i=0;
	INT16U Data=0;

	ST_WRCSFrame * Recv = &nPtr->WRCSRecv;
#ifdef WRCS_ProtocolCheck_DEBUG_USE
	fw_dbgf( D_PRO_CK, "WRCS_ProtocolCheck Start\n" );
#endif

	//if(nPtr->recv_proceess_flag)	return FALSE;
	if(Len == 0)				return FALSE;

	//nPtr->recv_proceess_flag = SET;

#ifdef WRCS_ProtocolCheck_DEBUG_USE
	fw_dbgf( D_PRO_CK, "get_tickcount 1 \n");
#endif

	//nPtr->rx_timer = get_tickcount();
	
#ifdef WRCS_ProtocolCheck_DEBUG_USE
	fw_dbgf( D_PRO_CK, "get_tickcount 2 \n");
#endif
	//memset((INT8U*)&Recv->Stx[0], 0x00, sizeof(ST_WRCSFrame));

	//fw_dbgf( D_PRO_CK, "recv_step %d \n", nPtr->recv_step);

	
	while(Len)
	{
		Len--;
		ch = Buff[inx++];

		nPtr->rx_timer = get_tickcount();
		nPtr->rx_timer_check = TRUE;

		//fw_dbgf( D_PRO_CK, "recv_step %d \n", nPtr->recv_step);

		if( nPtr->recv_step == STX_CHECK )
		{
			if(ch == STX)
			{
				nPtr->stx_cnt++;

				if( nPtr->stx_cnt >= 4 )
				{
					nPtr->stx_cnt = 0;

					Recv->Stx[0] = STX;
					Recv->Stx[1] = STX;
					Recv->Stx[2] = STX;
					Recv->Stx[3] = STX;

					nPtr->recv_step = INFO_CHECK;					
					nPtr->data_pos = 0;
					

					#ifdef WRCS_ProtocolCheck_DEBUG_USE
					fw_dbgf( D_PRO_CK, "STX_CHECK [%d]\n", nPtr->recv_step);
					#endif

					Recv->BodyNo = 0;
				}

				continue;
			}
			else
			{
				nPtr->stx_cnt = 0;
				nPtr->recv_step = STX_CHECK;
				break;
			}
		}



		if( nPtr->recv_step == INFO_CHECK )
		{
#if 0
			if( getcalctimer(nPtr->rx_timer) >= RECV_TIME_OVER )	
			{	
				fw_dbg( D_INFO, "recv timeout Step %d \n",nPtr->recv_step);
				nPtr->stx_cnt = 0;
				nPtr->recv_step = STX_CHECK;
				nPtr->recv_proceess_flag = RESET;
				return FALSE;	
			}
#endif
			
			nPtr->temp_buf[nPtr->data_pos++] = ch;

			if( nPtr->data_pos >= INFO_CNT )
			{
				for( i=0; i<INFO_CNT; i++)	*((INT8U *)&Recv->TryNo + i) = nPtr->temp_buf[TRY_NO+i];

				Recv->BodyLength = (Recv->BodyLen[0] << 8) + (Recv->BodyLen[1]);
				
				if( (INT8U)( Recv->TryNo + Recv->BodyLen[0] + Recv->BodyLen[1] ) != Recv->CheckSum
					|| Recv->BodyLength >= (BODY_CNT*MAX_PACKET_SIZE))
				{
					nPtr->stx_cnt = 0;
					nPtr->recv_step = STX_CHECK;
					
					fw_dbgf( D_ERR, "-- Informaion Error --\n checksum : recv [%x], calc [%x][%x, %x, %x]\n	body len : %d ",
							Recv->CheckSum, (INT8U)( Recv->TryNo + Recv->BodyLen[0] + Recv->BodyLen[1] ),
							Recv->TryNo, Recv->BodyLen[0], Recv->BodyLen[1],
							Recv->BodyLength);
					//nPtr->recv_proceess_flag = RESET;
					nPtr->rx_timer_check = TRUE;	//2017-03-08 Time Out Check		nPtr->rx_timer_check = FALSE;
					return FALSE;
				}
				else
				{
					nPtr->recv_step = BODY_HEADER_CHECK;
					#ifdef WRCS_ProtocolCheck_DEBUG_USE
					fw_dbgf( D_PRO_CK, "INFO_CHECK [%d]\n", nPtr->recv_step);
					#endif	
				}
			}
			continue;			
		}

//semgrep	#if BODY_CNT >= 2
//semgrep	BODYRE:
//semgrep	#endif
		if( nPtr->recv_step == BODY_HEADER_CHECK )
		{		
#if 0
			if( getcalctimer(nPtr->rx_timer) >= RECV_TIME_OVER )	
			{	
				fw_dbg( D_INFO, "recv timeout Step %d \n",nPtr->recv_step);
				nPtr->stx_cnt = 0;
				nPtr->recv_step = STX_CHECK;
				nPtr->recv_proceess_flag = RESET;
				return FALSE;	
			}
#endif

			nPtr->temp_buf[nPtr->data_pos++] = ch;

			if( nPtr->data_pos >= INFO_CNT + BODY_HEAD_CNT )
			{
				for( i=0; i<BODY_HEAD_CNT; i++)	*((INT8U *)Recv->BodyFrame[Recv->BodyNo].SubID + i) = nPtr->temp_buf[SUBID_0+i];
			
				Recv->BodyFrame[Recv->BodyNo].SubLength
				= ((Recv->BodyFrame[Recv->BodyNo].SubLen[0] << 8)& 0xff00)+((Recv->BodyFrame[Recv->BodyNo].SubLen[1] << 0)& 0x00ff);

				nPtr->recv_step = BODY_SUBDATA_CHECK;

				if(Recv->BodyFrame[Recv->BodyNo].SubLength >= MAX_PACKET_SIZE)
				{
					nPtr->stx_cnt = 0;
					nPtr->recv_step = STX_CHECK;
					//nPtr->recv_proceess_flag = RESET;
					nPtr->rx_timer_check = TRUE;	//2017-03-08 Time Out Check		nPtr->rx_timer_check = FALSE;		

					fw_dbgf( D_PRO_CK, "Recv->BodyFrame[Recv->BodyNo].SubLength [%d]\n", Recv->BodyFrame[Recv->BodyNo].SubLength);
					return FALSE;
				}

				#ifdef WRCS_ProtocolCheck_DEBUG_USE
				fw_dbgf( D_PRO_CK, "BODY_HEADER_CHECK [%d]\n", nPtr->recv_step);
				fw_dbgf( D_PRO_CK, "Recv len %d, next step len %d \n", Recv->BodyFrame[Recv->BodyNo].SubLength, 
						(INFO_CNT + BODY_HEAD_CNT + Recv->BodyFrame[Recv->BodyNo].SubLength +2 ) );
				#endif
			}
			continue;
		}

		if( nPtr->recv_step == BODY_SUBDATA_CHECK )
		{	
#if 0
			if( getcalctimer(nPtr->rx_timer) >= RECV_TIME_OVER )	
			{	
				fw_dbg( D_INFO, "recv timeout Step %d \n",nPtr->recv_step);
				nPtr->stx_cnt = 0;
				nPtr->recv_step = STX_CHECK;
				nPtr->recv_proceess_flag = RESET;
				return FALSE;	
			}
#endif

			nPtr->temp_buf[nPtr->data_pos++] = ch;

			//if( Len == 1 ) fw_dbg( D_INFO, " sublength = %d, data_pos %d \n",Recv->BodyFrame[Recv->BodyNo].SubLength, nPtr->data_pos );

			if( nPtr->data_pos >= (INFO_CNT + BODY_HEAD_CNT + Recv->BodyFrame[Recv->BodyNo].SubLength + 2 ) )
			{
				for(i = 0; i < Recv->BodyFrame[Recv->BodyNo].SubLength+2; i++)
				{
				    *((INT8U *)Recv->BodyFrame[Recv->BodyNo].SubData + i) = nPtr->temp_buf[SUBDATA+i];
#if 0 //def WRCS_ProtocolCheck_DEBUG_USE
					fw_dbgf( D_PRO_CK, "i[%d] = SubData[0x%x]\n", i, nPtr->temp_buf[SUBDATA+i]);
#endif				    
				}

				Recv->BodyFrame[Recv->BodyNo].Crc= Crc16Calc ( &Recv->BodyFrame[Recv->BodyNo].SubID[0]
						                            , Recv->BodyFrame[Recv->BodyNo].SubLength + 5 + 2, 0);
				Recv->BodyFrame[Recv->BodyNo].CrcOK = TRUE;

				Data = Recv->BodyFrame[Recv->BodyNo].SubLength;

				if (   ( (INT8U)(Recv->BodyFrame[Recv->BodyNo].Crc >> 8)!= Recv->BodyFrame[Recv->BodyNo].SubData[Data  ] )
					|| ( (INT8U)(Recv->BodyFrame[Recv->BodyNo].Crc     )!= Recv->BodyFrame[Recv->BodyNo].SubData[Data+1] )  )
				{
					//CRC ERROR!!
#ifdef WRCS_ProtocolCheck_DEBUG_USE
		fw_dbgf( D_PRO_CK, "CRCERROR [0x%x] = [0x%x], [0x%x]\n", Recv->BodyFrame[Recv->BodyNo].Crc, Recv->BodyFrame[Recv->BodyNo].SubData[Data  ],Recv->BodyFrame[Recv->BodyNo].SubData[Data+1]);
#endif		
					
					Recv->BodyFrame[Recv->BodyNo].CrcOK = FALSE;
					nPtr->stx_cnt = 0;
					nPtr->recv_step = STX_CHECK;
					//nPtr->recv_proceess_flag = RESET;
					nPtr->rx_timer_check = TRUE;	//2017-03-08 Time Out Check		nPtr->rx_timer_check = FALSE;
					return FALSE;
				}
				else
				
				{
/*			//semgrep		
				#if BODY_CNT >= 2
					if(!Recv->BodyNo)
					{
						if(Recv->BodyLength != (Recv->BodyFrame[Recv->BodyNo].SubLength + 5 + 2 + 2))
						{
							Recv->BodyNo++;
							nPtr->data_pos = INFO_CNT;
							nPtr->recv_step = BODY_HEADER_CHECK;
							#ifdef WRCS_ProtocolCheck_DEBUG_USE
							fw_dbgf( D_PRO_CK, "BODY_SUBDATA_CHECK [%d]\n", nPtr->recv_step);
							#endif
							goto BODYRE;
						}
#if 1
						else
						{
							nPtr->recv_step = ETX_CHECK;
							#ifdef WRCS_ProtocolCheck_DEBUG_USE
							fw_dbgf( D_PRO_CK, "BODY_SUBDATA_CHECK [%d]\n", nPtr->recv_step);
							#endif	
						}
#endif
					}
				#endif
*/					
					nPtr->recv_step = ETX_CHECK;
					#ifdef WRCS_ProtocolCheck_DEBUG_USE
					fw_dbgf( D_PRO_CK, "BODY_SUBDATA_CHECK [%d]\n", nPtr->recv_step);
					#endif	

					//2014-07-31
					if (Len == 0)		
					{
						nPtr->recv_proceess_flag = RESET;
						return TRUE;
					}
				}				
			}
			continue;			
		}

		if( nPtr->recv_step == ETX_CHECK )
		{
#ifdef WRCS_ProtocolCheck_DEBUG_USE
		fw_dbgf( D_PRO_CK, "ETX_CHECK [%d]\n", nPtr->recv_step);
#endif	

			if( ch == ETX )
			{
				#ifdef WRCS_ProtocolCheck_DEBUG_USE
				fw_dbgf( D_PRO_CK, "ETX_CHECK Success \n");
				#endif	
				//nPtr->recv_proceess_flag = RESET;
				nPtr->rx_timer_check = FALSE;
				
				Data = Recv->BodyFrame[Recv->BodyNo].SubLength;
				Recv->BodyFrame[Recv->BodyNo].SubData[Data+2] = ch;
				return TRUE;
			}
			else
			{
				#ifdef WRCS_ProtocolCheck_DEBUG_USE
				fw_dbgf( D_PRO_CK, "ETX_CHECK Fail \n");
				#endif
				nPtr->recv_proceess_flag = RESET;
				return TRUE;
			}
		}	
	}
	//nPtr->recv_proceess_flag = RESET;

	return FALSE;
}

INT8U WRCS_WhatRxComm(ST_WRCSFrame * nPtr)
{
	INT8U RetVal = 0;
	INT8U cBody = 0;//nPtr->cBody;
	
	if(nPtr->BodyFrame[cBody].CrcOK)
	{
		RetVal = nPtr->BodyFrame[cBody].Command;
	}
	else //NO ERROR
	{
		//ERROR CASE
		RetVal = 0xFF;// AlarmSCODE;
	}
    return RetVal;
} 

int WRCS_ProtocolRxTimeOutCheck( ST_ProtocolPtr * nPtr, INT32U target_time )
{
	if(nPtr->rx_timer_check == TRUE)
	{
		if(getcalctimer(nPtr->rx_timer) >= target_time)
		{
			nPtr->rx_timer_check = FALSE;
			nPtr->stx_cnt = 0;
			nPtr->recv_step = STX_CHECK;
			return ERR_TIMEOUT;
		}		
	}
	return ERR_SUCCESS;
}


void WRCS_ProDataAckTx(ST_ProtocolPtr * nPtr)		
{
	INT16U i = 0, Len = 0;
	INT16U total_len = 0;
	//INT16U FirstFrameLength = 0;
	//INT16U OneBodyLength = 0;
	//INT16U TwoBodyLength = 0;
	//INT16U EndTailLength = 0;
	//INT8U  TailData = ETX;
	int    Addr = 0;
	ST_WRCSFrame *Send = &nPtr->WRCSSend;
	
/*	//2013-11-25
#if BODY_CNT >= 2
	INT8U BodyNo = Send->BodyNo;
#else
	INT8U BodyNo = 0;
#endif
*/
	INT8U BodyNo = 0;//Send->BodyNo;	//2013-11-25

	Addr = nPtr->addr;

	//fw_dbgf( D_INFO, VT_BLUE "Addr[%d] [0x%x]\n" VT_END, Addr, Addr);

	Send->Stx[total_len++] = STX;
	Send->Stx[total_len++] = STX;
	Send->Stx[total_len++] = STX;
	Send->Stx[total_len++] = STX;
	
	Send->TryNo= '0';	total_len++;
	//total_len++;
	Send->BodyLength = 0;


	//fw_dbgf( D_INFO, VT_BLUE "BodyNo[%d]\n" VT_END, BodyNo);
	
	for(i = 0; i <= BodyNo; i++)
	{
		Len = ((Send->BodyFrame[i].SubLen[0] << 8) | Send->BodyFrame[i].SubLen[1]) + 5 + 2 + 2;
		Send->BodyLength += Len;

		//fw_dbgf( D_INFO, VT_BLUE "Len[%d]\n" VT_END, Len);
		//fw_dbgf( D_INFO, VT_BLUE "BodyLength[%d]\n" VT_END, Send->BodyLength);
	}
	Send->BodyLen[0] = (INT8U)(Send->BodyLength >> 8);	total_len++;
	Send->BodyLen[1] = (INT8U)(Send->BodyLength >> 0);	total_len++;

	Send->CheckSum = Send->TryNo + Send->BodyLen[0] + Send->BodyLen[1];	total_len++;

	//Send->Etx = ETX;	total_len++;		// 9

	total_len += Send->BodyLength + 1 ;		// add ETX len

	if( Send->debug_st == ON )
	{
		//fw_dbgf( D_INFO, "node type %d \n", nPtr->SendNodeType);
		fw_dbgf( D_INFO, VT_YELLOW "Send node type %s \n" VT_END, Node_type_str(nPtr->SendNodeType));
		fw_dbgf( D_INFO, VT_YELLOW "IP %d.%d.%d.%d ... Send Data : \n" VT_END, nPtr->ip[0], nPtr->ip[1], nPtr->ip[2], nPtr->ip[3]);
		//for( i=0; i<total_len; i++)	fw_dbg( D_INFO, " %02x", *( (INT8U *)&Send->Stx[0]+i) );
		//fw_dbghf( D_INFO, (BYTE*)Send, total_len, 8, "" );
		fw_dbghf( D_INFO, (BYTE*)&Send->Stx[0], total_len, 8, "" );
		fw_dbg( D_INFO, " End\n");
		Send->debug_st = OFF;
	}


	
#if 1
	if ((nPtr->SendNodeType == NP_SERIAL_GUI) || (nPtr->SendNodeType == NP_UDP_UNDEFINE))
	{
		//transport_send( &s_pQueue             , 
		 //               (INT8S *)&Send->Stx   , 
		  //              total_len         	  , 
		   //             Send->SendNodeType);	

		if (BodyNo == 0)
		{
			transport_send( &s_pQueue     , 
	                (INT8S *)&Send->Stx   , 
	                total_len         	  , 
	                nPtr->SendNodeType    ,
	                Addr                  );
		}
/*
		else
		{
			FirstFrameLength = 8;
			OneBodyLength = (Send->BodyFrame[0].SubLength+9);
			TwoBodyLength = (Send->BodyFrame[1].SubLength+9);
			EndTailLength = FirstFrameLength + OneBodyLength + TwoBodyLength;
			
			memcpy(WRCSTxBuff, (INT8U *)&Send->Stx, FirstFrameLength);//  4 + 1 + 2 + 1);
			memcpy((INT8U*)&WRCSTxBuff[FirstFrameLength], (INT8U *)&Send->BodyFrame[0], OneBodyLength);
			memcpy((INT8U*)&WRCSTxBuff[FirstFrameLength+OneBodyLength], (INT8U *)&Send->BodyFrame[1], TwoBodyLength);
			memcpy((INT8U*)&WRCSTxBuff[EndTailLength], &TailData, 1);

			transport_send( &s_pQueue             		, 
			                (INT8S *)&WRCSTxBuff[0]   	, 
			                total_len                   , 
			                Send->SendNodeType          ,
			                Addr                       );
		}	
*/
		                
	}
	else
	{
		if (total_len <= UDP_ONE_PACKET_SIZE)
		{
			if (BodyNo == 0)
			{
				transport_send( &s_pQueue     , 
		                (INT8S *)&Send->Stx   , 
		                total_len         	  , 
		                nPtr->SendNodeType    ,
		                Addr                  );


		       //	fw_dbgf( D_INFO, VT_BLUE "SendNodeType[%d], Addr[%d] [0x%x]\n" VT_END, nPtr->SendNodeType, Addr, Addr);
         
			}
/*
			else
			{
				FirstFrameLength = 8;
				OneBodyLength = (Send->BodyFrame[0].SubLength+9);
				TwoBodyLength = (Send->BodyFrame[1].SubLength+9);
				EndTailLength = FirstFrameLength + OneBodyLength + TwoBodyLength;
				
				memcpy(WRCSTxBuff, (INT8U *)&Send->Stx, FirstFrameLength);//  4 + 1 + 2 + 1);
				memcpy((INT8U*)&WRCSTxBuff[FirstFrameLength], (INT8U *)&Send->BodyFrame[0], OneBodyLength);
				memcpy((INT8U*)&WRCSTxBuff[FirstFrameLength+OneBodyLength], (INT8U *)&Send->BodyFrame[1], TwoBodyLength);
				memcpy((INT8U*)&WRCSTxBuff[EndTailLength], &TailData, 1);

				transport_send( &s_pQueue             		, 
				                (INT8S *)&WRCSTxBuff[0]   	, 
				                total_len                   , 
				                Send->SendNodeType          ,
				                Addr                        );
			}				
*/

		
		}
		else
		{
			if( total_len <= UDP_ONE_PACKET_SIZE*2 )
			{
				//memcpy(WRCSTxBuff, (INT8U *)&Send->Stx, total_len);
				if (BodyNo == 0) memcpy((INT8U *)&nPtr->WRCSTxBuff[0], (INT8U *)&Send->Stx, total_len);
/*
				else
				{
					FirstFrameLength = 8;
					OneBodyLength = (Send->BodyFrame[0].SubLength+9);
					TwoBodyLength = (Send->BodyFrame[1].SubLength+9);
					EndTailLength = FirstFrameLength + OneBodyLength + TwoBodyLength;
					
					memcpy(WRCSTxBuff, (INT8U *)&Send->Stx, FirstFrameLength);//  4 + 1 + 2 + 1);
					memcpy((INT8U*)&WRCSTxBuff[FirstFrameLength], (INT8U *)&Send->BodyFrame[0], OneBodyLength);
					memcpy((INT8U*)&WRCSTxBuff[FirstFrameLength+OneBodyLength], (INT8U *)&Send->BodyFrame[1], TwoBodyLength);
					memcpy((INT8U*)&WRCSTxBuff[EndTailLength], &TailData, 1);
					
				}			
*/
				transport_send( &s_pQueue             		, 
				                (INT8S *)&nPtr->WRCSTxBuff[0]   	, 
				                UDP_ONE_PACKET_SIZE         , 
				                nPtr->SendNodeType          ,
				                Addr                        );
			
				transport_send( &s_pQueue                                    , 
				                (INT8S *)&nPtr->WRCSTxBuff[UDP_ONE_PACKET_SIZE]    , 
				                (total_len-UDP_ONE_PACKET_SIZE)         	 , 
				                nPtr->SendNodeType                           ,
				                Addr                                         );
			}
			else
			{
				if (BodyNo == 0) memcpy((INT8U *)&nPtr->WRCSTxBuff[0], (INT8U *)&Send->Stx, total_len);
/*
				else
				{
					FirstFrameLength = 8;
					OneBodyLength = (Send->BodyFrame[0].SubLength+9);
					TwoBodyLength = (Send->BodyFrame[1].SubLength+9);
					EndTailLength = FirstFrameLength + OneBodyLength + TwoBodyLength;
					
					memcpy(WRCSTxBuff, (INT8U *)&Send->Stx, FirstFrameLength);//  4 + 1 + 2 + 1);
					memcpy((INT8U*)&WRCSTxBuff[FirstFrameLength], (INT8U *)&Send->BodyFrame[0], OneBodyLength);
					memcpy((INT8U*)&WRCSTxBuff[FirstFrameLength+OneBodyLength], (INT8U *)&Send->BodyFrame[1], TwoBodyLength);
					memcpy((INT8U*)&WRCSTxBuff[EndTailLength], &TailData, 1);
				}
*/
			
				transport_send( &s_pQueue             		, 
				                (INT8S *)&nPtr->WRCSTxBuff[0]   	, 
				                UDP_ONE_PACKET_SIZE         , 
		   		                nPtr->SendNodeType          ,
		   		                Addr                        );

				transport_send( &s_pQueue                                   , 
				                (INT8S *)&nPtr->WRCSTxBuff[UDP_ONE_PACKET_SIZE]   , 
				                (UDP_ONE_PACKET_SIZE)         	            , 
				                nPtr->SendNodeType                          ,
				                Addr                                        );
			
				transport_send( &s_pQueue                                       , 
				                (INT8S *)&nPtr->WRCSTxBuff[(UDP_ONE_PACKET_SIZE*2)]   , 
				                (total_len-(UDP_ONE_PACKET_SIZE*2))         	, 
				                nPtr->SendNodeType                              ,
				                Addr                                            );
			}
		}

	}

#if 0
	if( Send->debug_st == ON )
	{
		INT8U ip[4]={0}; 
		int port = 0;

		fw_dbgf( D_INFO, "node type %d \n", Send->SendNodeType);

		get_NodeNetInfo(Send->SendNodeType, ip, &port);
		
		fw_dbgf( D_INFO, "IP %d.%d.%d.%d Port %d... Send Data : \n", ip[0], ip[1], ip[2], ip[3], port );
		if (BodyNo == 0) for( i=0; i<total_len; i++)	fw_dbg( D_INFO, " %02x", *( (INT8U *)&Send->Stx[0]+i) );
		else			 for( i=0; i<total_len; i++)	fw_dbg( D_INFO, " %02x", WRCSTxBuff[i] );
		fw_dbg( D_INFO, "\n\n");
	}
#endif





#endif
	
#if 0
	transport_send( &s_pQueue             , 
	                (INT8S *)&Send->Stx   , 
	                total_len         	  , 
	                Send->SendNodeType);
#endif
#if 0

	fw_dbgf( D_INFO, "NodeType[%d], total_len[%d]  \n", Send->SendNodeType,  total_len);

	{
		INT16U i;

		fw_dbg( D_INFO, "Start\n");	
		for(i=0; i < total_len; i++) fw_dbg( D_INFO, "%02x ", *((INT8U *)Send + i));
		fw_dbg( D_INFO, "\n");	
		fw_dbg( D_INFO, "End\n");	
	}	
#endif

}


void RcodeSetFunc(INT8U IntInfor, INT8U PacketDst, INT8U Fix, ST_ProtocolPtr *nPtr)
{
	//RCODE_INT_ALIVE_MSG
	//RCODE_PD_OWN_ALGORISM
	if (Fix == SET)
	{
		nPtr->WRCSSend.BodyFrame[0].RCode.IntInfor  = IntInfor;
		nPtr->WRCSSend.BodyFrame[0].RCode.PacketDst = PacketDst;
		nPtr->WRCSSend.BodyFrame[0].RCode.Fix = SET;
	}
	else
	{
		nPtr->WRCSSend.BodyFrame[0].RCode.Data  = IntInfor;//RCODE_MiBOS;
	}
}

void MdlCtrlWaitFunc(INT32U *RxTimeOutVal, INT8U *CtrlFlag, INT16U Timer)
{
	*CtrlFlag = TRUE;
	*RxTimeOutVal = INVENTORY_RECV_TIME_OVER;

	TimerRegist(Timer, Time100mSec * 35L);			//2015-02-10  2Sec -> 3.5Sec
	while(1)
	{
		if (*CtrlFlag == FALSE) break;
		if (TimeOverCheck(Timer))
		{
			*CtrlFlag = FALSE;
			break;
		}
		sys_sleep(10);
	}
}
//2016-09-09

void MdlCtrlRspsCheck(void)
{
	INT8U Inx = 0;
	INT8U DtuInx = 0;
	INT8U DtuInxMax = 0;

	for ( Inx = 0; Inx < PAU_MAX; Inx++)
	{
		//AMP
		if (g_PauCtrl[Inx].Amp_Ctrl.Flag.FwdAmpOnOff) 
		{
			g_SysSts->AmpSts.MdlCtrlFlag[Inx] = TRUE;
		}

		if(g_PauCtrl[Inx].Amp_Threshold.Flag.Data[0] || g_PauCtrl[Inx].Amp_Threshold.Flag.Data[1] || g_PauCtrl[Inx].Amp_Threshold.Flag.Data[2])
		{
			g_SysSts->AmpSts.MdlCtrlFlag[Inx] = TRUE;
		}

		if(g_PauCtrl[Inx].Amp_TRxPath.Flag.Data[0] || g_PauCtrl[Inx].Amp_TRxPath.Flag.Data[1] || 
	       g_PauCtrl[Inx].Amp_TRxPath.Flag.Data[2] || g_PauCtrl[Inx].Amp_TRxPath.Flag.Data[3] || 
	       g_PauCtrl[Inx].Amp_TRxPath.Flag.Data[4] || g_PauCtrl[Inx].Amp_TRxPath.Flag.Data[5] || 
		   g_PauCtrl[Inx].Amp_TRxPath.Flag.Data[6] )	
		{
			g_SysSts->AmpSts.MdlCtrlFlag[Inx] = TRUE;
		}

	}
	//PSU
	if ( (g_PsuCtrl->Flag.PsuReset) || (g_PsuCtrl->Flag.GreedMode) || (g_PsuCtrl->Flag.FanRpm) ||
	     (g_PsuCtrl->Flag.PwrInit)  || (g_PsuCtrl->Flag.BattChargeOnOff) || (g_PsuCtrl->Flag.PsuFanCtrl) )
	{
		g_SysSts->PsuSts.MdlCtrlFlag = TRUE;
	}

	//DTU
	if (GetiRoRcuType() == __MiBOS_IRO_MIMO) DtuInxMax = DTU_MIMO;
	else									 DtuInxMax = DTU_SISO;
	
	for ( Inx = 0; Inx <= DtuInxMax; Inx++)
	{
			 if (Inx == DTU_SISO) DtuInx = COMM_SERIAL;
		else					  DtuInx = COMM_EHTERNET_MIMO;
		
		if(g_OduCtrl[Inx].Flag.OptReset)				g_SysSts->OduSts.MdlCtrlFlag[DtuInx] = TRUE;
		if(g_OduCtrl[Inx].Flag.SectorModeUse) 			g_SysSts->OduSts.MdlCtrlFlag[DtuInx] = TRUE;	
		if(g_OduCtrl[Inx].Flag.AddOnSectorModeUse)		g_SysSts->OduSts.MdlCtrlFlag[DtuInx] = TRUE;	
//		if(g_OduCtrl[Inx].Flag.DigitalSleepModeOnOff)	g_SysSts->OduSts.MdlCtrlFlag[DtuInx] = TRUE;	

		if(g_OduCtrl[Inx].Flag.DelayOffsetSet_Lte21)	g_SysSts->OduSts.MdlCtrlFlag[DtuInx] = TRUE;	
		if(g_OduCtrl[Inx].Flag.DelayOffsetSet_Lte26)	g_SysSts->OduSts.MdlCtrlFlag[DtuInx] = TRUE;	
		if(g_OduCtrl[Inx].Flag.Lte21FwdPathSel)			g_SysSts->OduSts.MdlCtrlFlag[DtuInx] = TRUE;	
		if(g_OduCtrl[Inx].Flag.Lte26FwdPathSel)			g_SysSts->OduSts.MdlCtrlFlag[DtuInx] = TRUE;	
		//1////////////////////////////////////////////////
		if(g_OduCtrl[Inx].Flag.DPDOnOff_Lte21_S)		g_SysSts->OduSts.MdlCtrlFlag[DtuInx] = TRUE;	
		if(g_OduCtrl[Inx].Flag.DPDOnOff_Lte21_M)		g_SysSts->OduSts.MdlCtrlFlag[DtuInx] = TRUE;	
		if(g_OduCtrl[Inx].Flag.DPDOnOff_Lte26_S)		g_SysSts->OduSts.MdlCtrlFlag[DtuInx] = TRUE;	
		if(g_OduCtrl[Inx].Flag.DPDOnOff_Lte26_M)		g_SysSts->OduSts.MdlCtrlFlag[DtuInx] = TRUE;		
		
		if(g_OduCtrl[Inx].Flag.FwdFPGADelaySet_Lte21_S)		g_SysSts->OduSts.MdlCtrlFlag[DtuInx] = TRUE;	
		if(g_OduCtrl[Inx].Flag.FwdFPGADelaySet_Lte21_M)		g_SysSts->OduSts.MdlCtrlFlag[DtuInx] = TRUE;	
		if(g_OduCtrl[Inx].Flag.FwdFPGADelaySet_Lte26_20M_S)	g_SysSts->OduSts.MdlCtrlFlag[DtuInx] = TRUE;	
		if(g_OduCtrl[Inx].Flag.FwdFPGADelaySet_Lte26_20M_M)	g_SysSts->OduSts.MdlCtrlFlag[DtuInx] = TRUE;	
		//2////////////////////////////////////////////////////
		if(g_OduCtrl[Inx].Flag.RvsFPGADelaySet_Lte21_S)		g_SysSts->OduSts.MdlCtrlFlag[DtuInx] = TRUE;	
		if(g_OduCtrl[Inx].Flag.RvsFPGADelaySet_Lte21_M)		g_SysSts->OduSts.MdlCtrlFlag[DtuInx] = TRUE;	
		if(g_OduCtrl[Inx].Flag.RvsFPGADelaySet_Lte26_20M_S)	g_SysSts->OduSts.MdlCtrlFlag[DtuInx] = TRUE;	
		if(g_OduCtrl[Inx].Flag.RvsFPGADelaySet_Lte26_20M_M)	g_SysSts->OduSts.MdlCtrlFlag[DtuInx] = TRUE;	

		if(g_OduCtrl[Inx].Flag.DigFwdDelayOffset)			g_SysSts->OduSts.MdlCtrlFlag[DtuInx] = TRUE;	
		if(g_OduCtrl[Inx].Flag.DigRvs0DelayOffset)			g_SysSts->OduSts.MdlCtrlFlag[DtuInx] = TRUE;	
		if(g_OduCtrl[Inx].Flag.DigRvs1DelayOffset)			g_SysSts->OduSts.MdlCtrlFlag[DtuInx] = TRUE;	
		//3////////////////////////////////////////////////////
		if(g_OduCtrl[Inx].Flag.CFROnOff_WLte21_S)			g_SysSts->OduSts.MdlCtrlFlag[DtuInx] = TRUE;	
		if(g_OduCtrl[Inx].Flag.CFROnOff_WLte21_M)			g_SysSts->OduSts.MdlCtrlFlag[DtuInx] = TRUE;	
		if(g_OduCtrl[Inx].Flag.CFROnOff_Lte26_S)			g_SysSts->OduSts.MdlCtrlFlag[DtuInx] = TRUE;	
		if(g_OduCtrl[Inx].Flag.CFROnOff_Lte26_M)			g_SysSts->OduSts.MdlCtrlFlag[DtuInx] = TRUE;	

		if(g_OduCtrl[Inx].Flag.CFRThreshold_WLte21_S)		g_SysSts->OduSts.MdlCtrlFlag[DtuInx] = TRUE;	
		if(g_OduCtrl[Inx].Flag.CFRThreshold_WLte21_M)		g_SysSts->OduSts.MdlCtrlFlag[DtuInx] = TRUE;	
		if(g_OduCtrl[Inx].Flag.CFRThreshold_Lte26_S)		g_SysSts->OduSts.MdlCtrlFlag[DtuInx] = TRUE;	
		if(g_OduCtrl[Inx].Flag.CFRThreshold_Lte26_M)		g_SysSts->OduSts.MdlCtrlFlag[DtuInx] = TRUE;	
		//4////////////////////////////////////////////////////
		if(g_OduCtrl[Inx].Flag.DPDReset_Lte21_S)			g_SysSts->OduSts.MdlCtrlFlag[DtuInx] = TRUE;	
		if(g_OduCtrl[Inx].Flag.DPDReset_Lte21_M)			g_SysSts->OduSts.MdlCtrlFlag[DtuInx] = TRUE;	
		if(g_OduCtrl[Inx].Flag.DPDReset_Lte26_S)			g_SysSts->OduSts.MdlCtrlFlag[DtuInx] = TRUE;	
		if(g_OduCtrl[Inx].Flag.DPDReset_Lte26_M)			g_SysSts->OduSts.MdlCtrlFlag[DtuInx] = TRUE;	
			
		if(g_OduCtrl[Inx].Flag.L2Reset)						g_SysSts->OduSts.MdlCtrlFlag[DtuInx] = TRUE;
		if(g_OduCtrl[Inx].Flag.FwdOffsetAttn)				g_SysSts->OduSts.MdlCtrlFlag[DtuInx] = TRUE;
		if(g_OduCtrl[Inx].Flag.FAAlocation_3G)				g_SysSts->OduSts.MdlCtrlFlag[DtuInx] = TRUE;
		if(g_OduCtrl[Inx].Flag.DigRvs0Attn)					g_SysSts->OduSts.MdlCtrlFlag[DtuInx] = TRUE;
		//5////////////////////////////////////////////////////
		if(g_OduCtrl[Inx].Flag.FwdOutDtuAttn_Lte26_20M_S)	g_SysSts->OduSts.MdlCtrlFlag[DtuInx] = TRUE;
		if(g_OduCtrl[Inx].Flag.FwdOutDtuAttn_Lte26_20M_M)	g_SysSts->OduSts.MdlCtrlFlag[DtuInx] = TRUE;
		if(g_OduCtrl[Inx].Flag.FwdOutDtuAttn_Lte21_S)		g_SysSts->OduSts.MdlCtrlFlag[DtuInx] = TRUE;
		if(g_OduCtrl[Inx].Flag.FwdOutDtuAttn_Lte21_M)		g_SysSts->OduSts.MdlCtrlFlag[DtuInx] = TRUE;

		if(g_OduCtrl[Inx].Flag.FwdOutDtuAttn_Lte18_S)		g_SysSts->OduSts.MdlCtrlFlag[DtuInx] = TRUE;
		if(g_OduCtrl[Inx].Flag.FwdOutDtuAttn_Lte18_M)		g_SysSts->OduSts.MdlCtrlFlag[DtuInx] = TRUE;
		if(g_OduCtrl[Inx].Flag.TS2ReturnOnOff)				g_SysSts->OduSts.MdlCtrlFlag[DtuInx] = TRUE;
		//6////////////////////////////////////////////////////
		if(g_OduCtrl[Inx].Flag.BandSelect_Lte21)			g_SysSts->OduSts.MdlCtrlFlag[DtuInx] = TRUE;
		if(g_OduCtrl[Inx].Flag.BandSelect_Lte26)			g_SysSts->OduSts.MdlCtrlFlag[DtuInx] = TRUE;
		if(g_OduCtrl[Inx].Flag.FwdOutDtuAttn_3G_M)			g_SysSts->OduSts.MdlCtrlFlag[DtuInx] = TRUE;
		if(g_OduCtrl[Inx].Flag.FwdOutDtuAttn_3G_S)			g_SysSts->OduSts.MdlCtrlFlag[DtuInx] = TRUE;

		if(g_OduCtrl[Inx].Flag.TempCompOnOff)				g_SysSts->OduSts.MdlCtrlFlag[DtuInx] = TRUE;
		if(g_OduCtrl[Inx].Flag.DpdCoreReset)				g_SysSts->OduSts.MdlCtrlFlag[DtuInx] = TRUE;
		//7//////////////////////////////////////////////////////////////
		if(g_OduCtrl[Inx].Flag.LDMod)						g_SysSts->OduSts.MdlCtrlFlag[DtuInx] = TRUE;
		if(g_OduCtrl[Inx].Flag.LDPnaOffset)					g_SysSts->OduSts.MdlCtrlFlag[DtuInx] = TRUE;
		if(g_OduCtrl[Inx].Flag.LDPnbOffset)					g_SysSts->OduSts.MdlCtrlFlag[DtuInx] = TRUE;
		if(g_OduCtrl[Inx].Flag.LDEcIo)						g_SysSts->OduSts.MdlCtrlFlag[DtuInx] = TRUE;

		if(g_OduCtrl[Inx].Flag.MainPathOnOff_2G)			g_SysSts->OduSts.MdlCtrlFlag[DtuInx] = TRUE;
		if(g_OduCtrl[Inx].Flag.Lte08FwdPathSel)				g_SysSts->OduSts.MdlCtrlFlag[DtuInx] = TRUE;
		if(g_OduCtrl[Inx].Flag.Lte18FwdPathSel)				g_SysSts->OduSts.MdlCtrlFlag[DtuInx] = TRUE;
		//8////////////////////////////////////////////////////
		if(g_OduCtrl[Inx].Flag.FA_2G)						g_SysSts->OduSts.MdlCtrlFlag[DtuInx] = TRUE;
		if(g_OduCtrl[Inx].Flag.FA_3G)						g_SysSts->OduSts.MdlCtrlFlag[DtuInx] = TRUE;
		if(g_OduCtrl[Inx].Flag.BandSelect_Lte08)			g_SysSts->OduSts.MdlCtrlFlag[DtuInx] = TRUE;
		if(g_OduCtrl[Inx].Flag.BandSelect_Lte18)			g_SysSts->OduSts.MdlCtrlFlag[DtuInx] = TRUE;

		if(g_OduCtrl[Inx].Flag.FwdOutDtuAttn_Lte26_10M_S)	g_SysSts->OduSts.MdlCtrlFlag[DtuInx] = TRUE;
		if(g_OduCtrl[Inx].Flag.FwdOutDtuAttn_Lte26_10M_M)	g_SysSts->OduSts.MdlCtrlFlag[DtuInx] = TRUE;
		if(g_OduCtrl[Inx].Flag.FwdOutDtuAttn_2G			)	g_SysSts->OduSts.MdlCtrlFlag[DtuInx] = TRUE;
		if(g_OduCtrl[Inx].Flag.FwdOutDtuAttn_Lte08_S	)	g_SysSts->OduSts.MdlCtrlFlag[DtuInx] = TRUE;
		//9////////////////////////////////////////////////////
		if(g_OduCtrl[Inx].Flag.CFRThreshold_Lte08_S)		g_SysSts->OduSts.MdlCtrlFlag[DtuInx] = TRUE;
		if(g_OduCtrl[Inx].Flag.CFRThreshold_Lte08_M)		g_SysSts->OduSts.MdlCtrlFlag[DtuInx] = TRUE;
		if(g_OduCtrl[Inx].Flag.CFRThreshold_Lte18_S)		g_SysSts->OduSts.MdlCtrlFlag[DtuInx] = TRUE;
		if(g_OduCtrl[Inx].Flag.CFRThreshold_Lte18_M)		g_SysSts->OduSts.MdlCtrlFlag[DtuInx] = TRUE;

		if(g_OduCtrl[Inx].Flag.FwdFPGADelaySet_Lte26_10M_S	)	g_SysSts->OduSts.MdlCtrlFlag[DtuInx] = TRUE;
		if(g_OduCtrl[Inx].Flag.FwdFPGADelaySet_Lte26_10M_M	)	g_SysSts->OduSts.MdlCtrlFlag[DtuInx] = TRUE;
		if(g_OduCtrl[Inx].Flag.RvsFPGADelaySet_Lte26_10M_S)		g_SysSts->OduSts.MdlCtrlFlag[DtuInx] = TRUE;
		if(g_OduCtrl[Inx].Flag.RvsFPGADelaySet_Lte26_10M_M)		g_SysSts->OduSts.MdlCtrlFlag[DtuInx] = TRUE;
		//10//////////////////////////////////////////////////////////////
		if(g_OduCtrl[Inx].Flag.DPDOnOff_Lte18_S)			g_SysSts->OduSts.MdlCtrlFlag[DtuInx] = TRUE;
		if(g_OduCtrl[Inx].Flag.DPDReset_Lte18_S)			g_SysSts->OduSts.MdlCtrlFlag[DtuInx] = TRUE;
		if(g_OduCtrl[Inx].Flag.DPDOnOff_Lte18_M)			g_SysSts->OduSts.MdlCtrlFlag[DtuInx] = TRUE;
		if(g_OduCtrl[Inx].Flag.DPDReset_Lte18_M)			g_SysSts->OduSts.MdlCtrlFlag[DtuInx] = TRUE;

		if(g_OduCtrl[Inx].Flag.RemoteType)					g_SysSts->OduSts.MdlCtrlFlag[DtuInx] = TRUE;
		//11////////////////////////////////////////////////////
		if(g_OduCtrl[Inx].Flag.FwdFPGADelaySet_Lte08_S)		g_SysSts->OduSts.MdlCtrlFlag[DtuInx] = TRUE;
		if(g_OduCtrl[Inx].Flag.FwdFPGADelaySet_Lte08_M)		g_SysSts->OduSts.MdlCtrlFlag[DtuInx] = TRUE;
		if(g_OduCtrl[Inx].Flag.FwdFPGADelaySet_Lte18_S)		g_SysSts->OduSts.MdlCtrlFlag[DtuInx] = TRUE;
		if(g_OduCtrl[Inx].Flag.FwdFPGADelaySet_Lte18_M)		g_SysSts->OduSts.MdlCtrlFlag[DtuInx] = TRUE;

		if(g_OduCtrl[Inx].Flag.RvsFPGADelaySet_Lte08_S)		g_SysSts->OduSts.MdlCtrlFlag[DtuInx] = TRUE;
		if(g_OduCtrl[Inx].Flag.RvsFPGADelaySet_Lte08_M)		g_SysSts->OduSts.MdlCtrlFlag[DtuInx] = TRUE;
		if(g_OduCtrl[Inx].Flag.RvsFPGADelaySet_Lte18_S)		g_SysSts->OduSts.MdlCtrlFlag[DtuInx] = TRUE;
		if(g_OduCtrl[Inx].Flag.RvsFPGADelaySet_Lte18_M)		g_SysSts->OduSts.MdlCtrlFlag[DtuInx] = TRUE;
		//12////////////////////////////////////////////////////
		if(g_OduCtrl[Inx].Flag.DPDOnOff_Lte08_S)			g_SysSts->OduSts.MdlCtrlFlag[DtuInx] = TRUE;
		if(g_OduCtrl[Inx].Flag.DPDOnOff_Lte08_M)			g_SysSts->OduSts.MdlCtrlFlag[DtuInx] = TRUE;
		if(g_OduCtrl[Inx].Flag.DPDReset_Lte08_S)			g_SysSts->OduSts.MdlCtrlFlag[DtuInx] = TRUE;
		if(g_OduCtrl[Inx].Flag.DPDReset_Lte08_M)			g_SysSts->OduSts.MdlCtrlFlag[DtuInx] = TRUE;

		if(g_OduCtrl[Inx].Flag.CFROnOff_Lte08_S)			g_SysSts->OduSts.MdlCtrlFlag[DtuInx] = TRUE;
		if(g_OduCtrl[Inx].Flag.CFROnOff_Lte08_M)			g_SysSts->OduSts.MdlCtrlFlag[DtuInx] = TRUE;
		if(g_OduCtrl[Inx].Flag.CFROnOff_Lte18_S)			g_SysSts->OduSts.MdlCtrlFlag[DtuInx] = TRUE;
		if(g_OduCtrl[Inx].Flag.CFROnOff_Lte18_M)			g_SysSts->OduSts.MdlCtrlFlag[DtuInx] = TRUE;

		if(g_OduCtrl[Inx].Flag.OpticSw)						g_SysSts->OduSts.MdlCtrlFlag[DtuInx] = TRUE;

		if(g_OduCtrl[Inx].Flag.FwdOutDtuAttn_Lte08_M)		g_SysSts->OduSts.MdlCtrlFlag[DtuInx] = TRUE;
	}			



	sys_sleep(500);
	AllMdlCtrlWaitFunc();
}

void AllMdlCtrlWaitFunc(void)
{
	TimerRegist(TimerAllMdlCtrlRsps, Time100mSec * 20L);	//2Sec
	while(1)
	{
		if (GetiRoRcuType() == __MiBOS_IRO_MIMO)
		{
			if ( (g_SysSts->AmpSts.MdlCtrlFlag[PAU_WLTE21_S_INX] == FALSE) 	 &&
				 (g_SysSts->AmpSts.MdlCtrlFlag[PAU_2G_LTE08_S_INX] == FALSE) && 
				 (g_SysSts->AmpSts.MdlCtrlFlag[PAU_LTE18_S_INX] == FALSE) 	 && 
				 (g_SysSts->AmpSts.MdlCtrlFlag[PAU_LTE26_S_INX] == FALSE) 	 && 
				 (g_SysSts->AmpSts.MdlCtrlFlag[PAU_WLTE21_M_INX] == FALSE)	 && 
				 (g_SysSts->AmpSts.MdlCtrlFlag[PAU_LTE08_M_INX] == FALSE) 	 && 
				 (g_SysSts->AmpSts.MdlCtrlFlag[PAU_LTE18_M_INX] == FALSE) 	 && 
				 (g_SysSts->AmpSts.MdlCtrlFlag[PAU_LTE26_M_INX] == FALSE) 	 && 
 				 (g_SysSts->OduSts.MdlCtrlFlag[COMM_SERIAL] == FALSE) 	     && 
 				 //(g_SysSts->OduSts.MdlCtrlFlag[COMM_EHTERNET] == FALSE) 	 && 
 				 (g_SysSts->OduSts.MdlCtrlFlag[COMM_EHTERNET_MIMO] == FALSE) && 
 				 (g_SysSts->PsuSts.MdlCtrlFlag == FALSE) )
			{
				break;
			}
		}
		else if (GetiRoRcuType() == __MiBOS_IRO_SISO)
		{
			if ( (g_SysSts->AmpSts.MdlCtrlFlag[PAU_WLTE21_S_INX] == FALSE) 	 &&
				 (g_SysSts->AmpSts.MdlCtrlFlag[PAU_2G_LTE08_S_INX] == FALSE) && 
				 (g_SysSts->AmpSts.MdlCtrlFlag[PAU_LTE18_S_INX] == FALSE) 	 && 
				 (g_SysSts->AmpSts.MdlCtrlFlag[PAU_LTE26_S_INX] == FALSE) 	 && 
 				 (g_SysSts->OduSts.MdlCtrlFlag[COMM_SERIAL] == FALSE) 	     && 
 				 //(g_SysSts->OduSts.MdlCtrlFlag[COMM_EHTERNET] == FALSE) 	 && 
 				 (g_SysSts->PsuSts.MdlCtrlFlag == FALSE) )
			{
				break;
			}
		}		
	
		if (TimeOverCheck(TimerAllMdlCtrlRsps))
		{
			if (DebugCheckFunc(DEBUG_3TH_MDL_CTRL_RSPS, DEBUG_2ND_TX_ENABLE)) 
			{
				fw_dbgf( D_COM_CK, VT_RED "Ctrl Flag[%d][%d][%d][%d] [%d][%d][%d][%d] [%d][%d][%d] [%d]\n" VT_END, 
						g_SysSts->AmpSts.MdlCtrlFlag[PAU_WLTE21_S_INX] , 	
						g_SysSts->AmpSts.MdlCtrlFlag[PAU_2G_LTE08_S_INX] , 
						g_SysSts->AmpSts.MdlCtrlFlag[PAU_LTE18_S_INX] , 	
						g_SysSts->AmpSts.MdlCtrlFlag[PAU_LTE26_S_INX] , 	
						g_SysSts->AmpSts.MdlCtrlFlag[PAU_WLTE21_M_INX] ,	
						g_SysSts->AmpSts.MdlCtrlFlag[PAU_LTE08_M_INX] , 	
						g_SysSts->AmpSts.MdlCtrlFlag[PAU_LTE18_M_INX] , 	
						g_SysSts->AmpSts.MdlCtrlFlag[PAU_LTE26_M_INX] , 	
			 			g_SysSts->OduSts.MdlCtrlFlag[COMM_SERIAL] , 	   
			 			g_SysSts->OduSts.MdlCtrlFlag[COMM_EHTERNET] , 	 
			 			g_SysSts->OduSts.MdlCtrlFlag[COMM_EHTERNET_MIMO] , 
			 			g_SysSts->PsuSts.MdlCtrlFlag);
			}		 		
			g_SysSts->AmpSts.MdlCtrlFlag[PAU_WLTE21_S_INX] = FALSE; 	
			g_SysSts->AmpSts.MdlCtrlFlag[PAU_2G_LTE08_S_INX] = FALSE; 
			g_SysSts->AmpSts.MdlCtrlFlag[PAU_LTE18_S_INX] = FALSE; 	
			g_SysSts->AmpSts.MdlCtrlFlag[PAU_LTE26_S_INX] = FALSE; 	
			g_SysSts->AmpSts.MdlCtrlFlag[PAU_WLTE21_M_INX] = FALSE;	
			g_SysSts->AmpSts.MdlCtrlFlag[PAU_LTE08_M_INX] = FALSE; 	
			g_SysSts->AmpSts.MdlCtrlFlag[PAU_LTE18_M_INX] = FALSE; 	
			g_SysSts->AmpSts.MdlCtrlFlag[PAU_LTE26_M_INX] = FALSE; 	
 			g_SysSts->OduSts.MdlCtrlFlag[COMM_SERIAL] = FALSE; 	   
 			g_SysSts->OduSts.MdlCtrlFlag[COMM_EHTERNET] = FALSE; 	 
 			g_SysSts->OduSts.MdlCtrlFlag[COMM_EHTERNET_MIMO] = FALSE; 
 			g_SysSts->PsuSts.MdlCtrlFlag = FALSE;

			
			break;
		}
		sys_sleep(10);
	}
}




INT8U AnalyzeAidData(ST_ProtocolPtr *nPtr, ST_Node_Packet * node_packet , INT8U Ctrl)
{
	
	//INT8U i = 0;
	INT16U i = 0;
	INT8U A_ID[2];
	INT8U rAID_Value[255];
	//INT8U Length = 0;
	INT16U Length = 0;

	INT16U Cnt = 0;
	INT16U AID_Command = 0x0000;

	INT8U LocalCtrlFlag = FALSE;
	INT8U Ret = FALSE;
	INT8U DtuType = DTU_SISO;
	
	ST_WRCSFrame *Recv = &nPtr->WRCSRecv;
	ST_BodyFrame *BodyFrame = &Recv->BodyFrame[0];//Recv->cBody%2];

	INT8U Comm = Recv->BodyFrame[0].Command;	//2017-07-03 Hidden Ctrl

	//INT8U rval = FALSE;
	
//2015-09-21	if(Ctrl) g_SysSts->RcuReset = FALSE;
	
	while(BodyFrame->SubLength > Cnt)
	{
		A_ID[0] = (INT8U)(BodyFrame->SubData[Cnt++]);
		A_ID[1] = (INT8U)(BodyFrame->SubData[Cnt++]);

		AID_Command = ((INT16U)(A_ID[0] << 8)& 0xff00) | ((INT16U)(A_ID[1] & 0x00ff));
		Length = BodyFrame->SubData[Cnt++];
		//if( Length >= sizeof(rAID_Value)) break;
		if( Length > 255) break;
		for (i = 0; i < Length; i++) rAID_Value[i] = (INT8U)(BodyFrame->SubData[Cnt++]);

		if(Ctrl == TRUE)
		{
			Ret = IROSetCtrlData(Comm, AID_Command, rAID_Value, Length, Ctrl, nPtr, node_packet);		//2017-07-03 Hidden Ctrl
#ifdef NEVER

			fw_dbgf( D_COM_CK, VT_YELLOW "SendNodeType[%s]Ret[%d]\n" VT_END, 
									Node_type_str(nPtr->SendNodeType),
									Ret);
#endif /* NEVER */


			//2015-10-08	if (((nPtr->SendNodeType == NP_GUI) || (nPtr->SendNodeType == NP_UNKNOWN_UDP)) && (Ret == TRUE))
			if (((BodyFrame->Command == ControlQue) ||(BodyFrame->Command == HiddenCtrlQue)) &&  (Ret == TRUE))		//2017-07-03 Hidden Ctrl
			{
				LocalCtrlFlag = TRUE;
			}
		}
		else 
		{
			if ((nPtr->SendNodeType == NP_SERIAL_DTU) || (nPtr->SendNodeType == NP_ADDON_DIGITAL) || (nPtr->SendNodeType == NP_IRO_DIGITAL_MIMO)) 
			{
				if ((nPtr->SendNodeType == NP_IRO_DIGITAL_MIMO)) DtuType = DTU_MIMO;
				else 											 DtuType = DTU_SISO	;										
				
				ODU_Status_Update(AID_Command, rAID_Value, Length, TRUE, DtuType, nPtr->SendNodeType);	//TRUE : Serial
			}
			if ((nPtr->SendNodeType == NP_SERIAL_GUI) || (nPtr->SendNodeType == NP_UDP_UNDEFINE))   
			{
				if (GUI_Status_Update(AID_Command, rAID_Value, Length, TRUE) == TRUE)
				{
					//ID.Pw Check
					if (DebugCheckFunc(DEBUG_3TH_GUI_ID_PASSWORD, DEBUG_2ND_TX_ENABLE)) 
					{
						fw_dbgf(D_COM_CK, VT_RED "Ro GuiID[%s], GuiID[%s]\n" VT_END, g_IRoSts->GuiID, g_SysSts->GuiID);
						fw_dbgf(D_COM_CK, VT_RED "Ro GuiPassWord[%s], GuiPassWord[%s]\n" VT_END, g_IRoSts->GuiPassWord, g_SysSts->GuiPassWord);
					}
					
					if( (memcmp((char *)&g_IRoSts->GuiID[0], (char *)&g_SysSts->GuiID[0], 11) == 0) &&
						(memcmp((char *)&g_IRoSts->GuiPassWord[0], (char *)&g_SysSts->GuiPassWord[0], 11) == 0) ) //0이면 같은 값.
					{	
						g_SysSts->GuiIDPassWordFlag = TRUE;			//응답.
					}	
					else
					{	
						g_SysSts->GuiIDPassWordFlag = FALSE;
					}
				}
				else
				{
					g_SysSts->GuiIDPassWordFlag = TRUE;
				}

				if (DebugCheckFunc(DEBUG_3TH_GUI_ID_PASSWORD, DEBUG_2ND_TX_ENABLE)) 
				{
					fw_dbgf(D_COM_CK, VT_RED "GuiIDPassWordFlag[%d]\n" VT_END, g_SysSts->GuiIDPassWordFlag);
				}
				
			}
		}
		
		if(Cnt >= BodyFrame->SubLength) break;
	}

	//PSU Fan Ctrl Check
	PsuFanCtrlCheck();
	//
	

#if 0

	nPtr->UnitType = 0x00; 	//Clear
	nPtr->BroadCastUnit = 0x00; 	
#endif

	//2015-10-08	if ( ((nPtr->SendNodeType == NP_GUI) || (nPtr->SendNodeType == NP_UNKNOWN_UDP)) && (LocalCtrlFlag == TRUE))
	if (LocalCtrlFlag == TRUE)
	{
		LocalCtrlFunc();
	}

/*		//2015-09-21
	if(Ctrl) 
	{
		if (g_SysSts->RcuReset == TRUE)
		{
#if 0
			g_SysSts->AliveSendFlag = FALSE;
			g_SysSts->IOCheckFlag = FALSE;
			WriteEEprom(ResetCaseBp, UserReset);
			sys_sleep(1000);
#endif

			CpuResetBuffSet(UserReset);
			
			command( COMMAND_REBOOT_CONTROL, NULL );
			
		}
	}
 */
	
	return TRUE;
}

void LocalCtrlFunc(void)
{
	//g_SysSts->CtrlSts.Timer = 5;				//Control Auto Report 바로 전송.
	g_SysSts->CtrlSts.Timer = 2;//2016-09-02	1;				//Control Auto Report 바로 전송.
	g_SysSts->CtrlSts.RetryCnt = 0;			//Control Auto Report Retry Count Init
	g_SysSts->CtrlSts.AckFlag = FALSE;		//Control Auto Report ACK Init
	g_SysSts->CtrlSts.LocalCtrlFlag = TRUE;	//Control Auto Report Send Flag


#ifdef NEVER
	fw_dbgf( D_COM_CK, VT_YELLOW "LocalCtrlFlag[%d]Timer[%d]RetryCnt[%d]\n" VT_END, 
							g_SysSts->CtrlSts.LocalCtrlFlag,
							g_SysSts->CtrlSts.Timer,
							g_SysSts->CtrlSts.RetryCnt);
#endif /* NEVER */

	//USART1Printf("[%s]\n",__FUNCTION__);
}


int SetDirection(SET_DIRECTION Index, NODE_PACKET_TYPE NodePacket, INT8U ReturnFlag)
{
	SET_DIRECTION Ret = DIRECTION_STATUS;
	
	if (Index >= DIRECTION_MAX) return FALSE;
	
	if (ReturnFlag == TRUE)
	{
		Ret = g_SysSts->SetDirect[Index];
	}
	else
	{
		g_SysSts->SetDirect[Index] = NodePacket;
	}

	return Ret;
}

INT8U GUI_Status_Update(INT16U AID_Command, INT8U *AID_Value, INT8U Length, INT8U Ctrl)
{
	INT8U Ret = FALSE;

	switch(AID_Command)
	{
		case Aid_GuiID:
			memcpy((INT8U *)&g_SysSts->GuiID, (INT8U *)AID_Value, 11);

			if (DebugCheckFunc(DEBUG_3TH_GUI_ID_PASSWORD, DEBUG_2ND_TX_ENABLE)) 
			{
				fw_dbgf(D_COM_CK, VT_RED "AID[0x%x] Aid_GuiID[%s]\n" VT_END, Aid_GuiID, AID_Value);
			}
			Ret = TRUE;
		break;	

		case Aid_GuiPassWord:
			memcpy((INT8U *)&g_SysSts->GuiPassWord, (INT8U *)AID_Value, 11);
			if (DebugCheckFunc(DEBUG_3TH_GUI_ID_PASSWORD, DEBUG_2ND_TX_ENABLE)) 
			{
				fw_dbgf(D_COM_CK, VT_RED "AID[0x%x] Aid_GuiPassWord[%s]\n" VT_END, Aid_GuiPassWord, AID_Value);
			}			
			Ret = TRUE;
		break;			
	}
	

	return Ret;
}
////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////


///////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////
// AMP Protocol
///////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////
INT32U AMP_ProtocolCheck( INT16U Len, INT8U* Buff, ST_AmpProtocolPtr * nPtr )
{
	INT8U ch = 0 ;
	INT16U inx = 0 ;
	INT32U i = 0 ;

	ST_PAUFrame * Recv = &nPtr->AMPRecv;
	
	if (DebugCheckFunc(DEBUG_3TH_AMP_RX_COM_CHECK, DEBUG_2ND_RX_ENABLE)) fw_dbgf( D_PRO_CK, VT_BLUE "AMP_ProtocolCheck Start\n" VT_END);

	//if(nPtr->recv_proceess_flag)	return FALSE;
	if(Len == 0)				return FALSE;

	//nPtr->recv_proceess_flag = SET;
	
	if (DebugCheckFunc(DEBUG_3TH_AMP_RX_COM_CHECK, DEBUG_2ND_RX_ENABLE)) fw_dbgf( D_PRO_CK, "get_tickcount [%d] \n", nPtr->rx_timer);
	//fw_dbghf( D_INFO, (BYTE*)Buff, Len, 8, "" );
	if (DebugCheckFunc(DEBUG_3TH_AMP_RX_COM_CHECK, DEBUG_2ND_RX_ENABLE)) fw_dbgf( D_PRO_CK, "recv_step [%d] stx_cnt[%d] data_pos[%d]\n", nPtr->recv_step, nPtr->stx_cnt, nPtr->data_pos);

	while(Len)
	{		
		Len--;
		ch = Buff[inx++];
		if (DebugCheckFunc(DEBUG_3TH_AMP_RX_COM_CHECK, DEBUG_2ND_RX_ENABLE)) fw_dbgf( D_PRO_CK, VT_GREEN "ch [0x%x], inx[%d]\n" VT_END, ch,inx);

		nPtr->rx_timer = get_tickcount();
		nPtr->rx_timer_check = TRUE;

		if( nPtr->recv_step == AMP_STX_CHECK )
		{
			if(ch == STX)
			{
				nPtr->stx_cnt++;

				if( nPtr->stx_cnt >= 4 )
				{
					nPtr->stx_cnt = 0;
					Recv->Stx[0] = STX;
					Recv->Stx[1] = STX;
					Recv->Stx[2] = STX;
					Recv->Stx[3] = STX;

					nPtr->recv_step = HEADER_CHECK;					
					nPtr->data_pos = 0;
					
					if (DebugCheckFunc(DEBUG_3TH_AMP_RX_COM_CHECK, DEBUG_2ND_RX_ENABLE)) fw_dbgf( D_PRO_CK, VT_GREEN "STX_CHECK [%d]\n" VT_END, nPtr->recv_step);
				}

				continue;
			}
			else
			{
				nPtr->stx_cnt = 0;
				nPtr->recv_step = AMP_STX_CHECK;
				nPtr->data_pos = 0;
				break;
			}
		}

		if( nPtr->recv_step == HEADER_CHECK )
		{
			nPtr->temp_buf[nPtr->data_pos++] = ch;

			if( nPtr->data_pos >= PAU_HEADER_CNT )
			{				
				for( i=0; i<PAU_HEADER_CNT; i++)	*((INT8U *)&Recv->SrcID + i) = nPtr->temp_buf[SRC_ID+i];				//Src ID ~ Msg ID

				Recv->SubLength = (Recv->DataLength[0] << 8) + (Recv->DataLength[1]);

				if (DebugCheckFunc(DEBUG_3TH_AMP_RX_COM_CHECK, DEBUG_2ND_RX_ENABLE)) 
				{
					fw_dbg( D_PRO_CK, "HEADER_CHECK [%d]\n", nPtr->recv_step);
					fw_dbgf( D_PRO_CK, "GUI:Recv len %d, next step len %d \n", Recv->SubLength, PAU_HEADER_CNT + Recv->SubLength+1);
				}
				
				if(Recv->SubLength >= PAU_BODYSIZEMAX)
				{
					nPtr->stx_cnt = 0;
					nPtr->recv_step = AMP_STX_CHECK;
					nPtr->data_pos = 0;
					
					if (DebugCheckFunc(DEBUG_3TH_AMP_RX_COM_CHECK, DEBUG_2ND_RX_ENABLE)) 
					{
						fw_dbg( D_ERR, VT_RED "-- Informaion Error -- len : %d, Inx : %d " VT_END, Recv->SubLength, inx);
					}
					nPtr->recv_proceess_flag = RESET;
					return FALSE;
				}
				else
				{
					nPtr->recv_step = SUBDATA_CHECK;
				}
			}
			continue;			
		}

		if( nPtr->recv_step == SUBDATA_CHECK )
		{
				
			//if( getcalctimer(nPtr->rx_timer) >= RECV_TIME_OVER )	{	fw_dbg( D_INFO, "recv timeout Step %d \n",nPtr->recv_step);return FALSE;	}

			nPtr->temp_buf[nPtr->data_pos++] = ch;
			//if( Len == 1 )	fw_dbg( D_INFO, " sublength = %d, data_pos %d \n",Recv->SubLength, nPtr->data_pos );

			if( nPtr->data_pos >= PAU_HEADER_CNT + Recv->SubLength )
			{
				if (DebugCheckFunc(DEBUG_3TH_AMP_RX_COM_CHECK, DEBUG_2ND_RX_ENABLE)) fw_dbgf( D_PRO_CK, "SUBDATA_CHECK [%d]\n", nPtr->recv_step);
				
				for( i=0; i<Recv->SubLength-1; i++)
				{
					*((INT8U *)Recv->Data + i) = nPtr->temp_buf[AMP_SUBDATA+i];

					if (DebugCheckFunc(DEBUG_3TH_AMP_RX_COM_CHECK, DEBUG_2ND_RX_ENABLE)) fw_dbgf( D_PRO_CK, "i[%d] = Data[0x%x]\n", i, nPtr->temp_buf[AMP_SUBDATA+i]);
				}
				
				Recv->Crc= Crc16Calc ( &Recv->SrcID, Recv->SubLength + 3, 0);
				Recv->CrcOK = TRUE;

				if( (INT8U)(Recv->Crc >> 8) != Recv->Data[Recv->SubLength-3] 
					|| (INT8U)(Recv->Crc) 	!= Recv->Data[Recv->SubLength-2] )
				{
					//CRC ERROR!!
					Recv->CrcOK = FALSE;
					nPtr->stx_cnt = 0;
					nPtr->recv_step = AMP_STX_CHECK;
					if (DebugCheckFunc(DEBUG_3TH_AMP_RX_COM_CHECK, DEBUG_2ND_RX_ENABLE)) fw_dbgf( D_PRO_CK, "CRCERROR [0x%x] = [0x%x], [0x%x]\n", Recv->Crc, Recv->Data[Recv->SubLength-3],Recv->Data[Recv->SubLength-2]);
					//nPtr->recv_proceess_flag = RESET;
					return FALSE;
				}
				else
				{
					//nPtr->stx_cnt = 0;
					//nPtr->recv_step = AMP_STX_CHECK;
					nPtr->rx_timer_check = FALSE;
					return TRUE;
				}
			}
			continue;
		}
	}

	if (DebugCheckFunc(DEBUG_3TH_AMP_RX_COM_CHECK, DEBUG_2ND_RX_ENABLE))  fw_dbgf( D_PRO_CK, VT_BLUE "AMP_ProtocolCheck End\n" VT_END);
	
	return FALSE;
}


INT8U AMP_WhatRxComm(ST_PAUFrame *nPtr)
{
	INT8U RetVal = 0;
	
	if(nPtr->CrcOK)
	{
		RetVal = nPtr->Command;
	}
	else //NO ERROR
	{
		//ERROR CASE
		RetVal = 0xFF;// AlarmSCODE;
	}
    return RetVal;
} 

int AMP_ProtocolRxTimeOutCheck( ST_AmpProtocolPtr * nPtr, INT32U target_time )
{
	if(nPtr->rx_timer_check == TRUE)
	{
		if(getcalctimer(nPtr->rx_timer) >= target_time)
		{
			nPtr->rx_timer_check = FALSE;
			nPtr->stx_cnt = 0;
			nPtr->recv_step = AMP_STX_CHECK;//HEADER_CHECK;
			return ERR_TIMEOUT;
		}		
	}
	return ERR_SUCCESS;
}

void AMP_ProDataAckTx( INT8U DstID, INT8U SrcID, INT8U *Data, INT16U nCnt, INT8U Comm, ST_AmpProtocolPtr * nPtr)
{
	INT16U i = 0;
	ST_PAUFrame * Send = &nPtr->AMPSend;
	int    Addr = 0;
	
	Send->Stx[0] = STX;
	Send->Stx[1] = STX;
	Send->Stx[2] = STX;
	Send->Stx[3] = STX;

	Send->SrcID = SrcID;
	//Send->DstID = DstID;

	switch(DstID)
	{
		case PAU_WLTE21_S_INX:
		case PAU_WLTE21_M_INX:
			Send->DstID = PAU_IRO_W_L21_DST_ID;
		break;
		case PAU_2G_LTE08_S_INX:
		case PAU_LTE08_M_INX:
			Send->DstID = PAU_IRO_CDMA_L08_DST_ID;
		break;
		case PAU_LTE18_S_INX:
		case PAU_LTE18_M_INX:
			Send->DstID = PAU_IRO_L18_DST_ID;
		break;
		case PAU_LTE26_S_INX:
		case PAU_LTE26_M_INX:
			Send->DstID = PAU_IRO_L26_DST_ID;
		break;
		
		case PSU_IRO_DST_ID:
			Send->DstID = PSU_IRO_DST_ID;
		break;
		
		default:
			if( Send->debug_st == ON ) fw_dbgf( D_INFO, VT_RED "DST ID Error[%d] \n" VT_END, DstID);
			return;
		break;
	}

	switch(DstID)
	{
		case PAU_WLTE21_S_INX:
		case PAU_2G_LTE08_S_INX:
		case PAU_LTE18_S_INX:
		case PAU_LTE26_S_INX:
		case PSU_IRO_DST_ID:
			nPtr->ip[0] = g_IRoSts->FpgaIP[DTU_SISO][0];
			nPtr->ip[1] = g_IRoSts->FpgaIP[DTU_SISO][1];
			nPtr->ip[2] = g_IRoSts->FpgaIP[DTU_SISO][2];
			nPtr->ip[3] = g_IRoSts->FpgaIP[DTU_SISO][3];
		break;

		case PAU_WLTE21_M_INX:
		case PAU_LTE08_M_INX:
		case PAU_LTE18_M_INX:
		case PAU_LTE26_M_INX:
			nPtr->ip[0] = g_IRoSts->FpgaIP[DTU_MIMO][0];
			nPtr->ip[1] = g_IRoSts->FpgaIP[DTU_MIMO][1];
			nPtr->ip[2] = g_IRoSts->FpgaIP[DTU_MIMO][2];
			nPtr->ip[3] = g_IRoSts->FpgaIP[DTU_MIMO][3];
		break;

		default:
			if (DebugCheckFunc(DEBUG_3TH_AMP_ETC, DEBUG_2ND_TX_ENABLE)) fw_dbgf( D_TH_CK, VT_RED "Amp AmpInx Error\n" VT_END, DstID);
			return;
		break;		
	}
	Addr = nPtr->addr;
	
	Send->Command = Comm;
	Send->SubLength = nCnt+3; // msg id + CRC = 3BYTE

	Send->DataLength[0] = (INT8U)((nCnt + 3) >> 8);   // msg id + CRC = 3BYTE
	Send->DataLength[1] = (INT8U)( nCnt + 3);

	Send->MsgID = 0x00;

	if (DstID == PSU_IRO_DST_ID)
	{
		g_SysSts->PsuSts.PsuMSG_ID++;
		if(g_SysSts->PsuSts.PsuMSG_ID > 0x7f) g_SysSts->PsuSts.PsuMSG_ID = 0;

		Send->MsgID = g_SysSts->PsuSts.PsuMSG_ID;
	}
	else
	{
		g_SysSts->AmpSts.PauMSG_ID[DstID]++;
		if(g_SysSts->AmpSts.PauMSG_ID[DstID] > 0x7f) g_SysSts->AmpSts.PauMSG_ID[DstID] = 0;

		Send->MsgID = g_SysSts->AmpSts.PauMSG_ID[DstID];
	}
	
	
	for(i = 0 ; i < (Send->SubLength-3) && i < PAU_BODYSIZEMAX; i++)
	{
		Send->Data[i] = Data[i];
	}

	///////////// CRC //
	{
		Send->Crc = Crc16Calc ((INT8U *)&(Send->SrcID), 6 + i, 0);
		Send->Data[i++] = (INT8U)(Send->Crc >> 8);
		Send->Data[i++] = (INT8U)(Send->Crc     );
	}

	Send->Data[i++] = PAU_ETX;
	
	transport_send( &s_pQueue             , 
	                (INT8S *)&Send->Stx   , 
	                (4+6+i)         	  , 
	                nPtr->SendNodeType    ,
	                Addr                  );			// 0 : Serial

	//fw_dbg( D_INFO, "============== test 4 ======================\n");

	if( Send->debug_st == ON )
	//if( (Comm == AmpControlRQST))
	{
		//fw_dbg( D_INFO, "Start SendNodeType[%d]\n" , nPtr->SendNodeType);	
		fw_dbgf( D_INFO, VT_YELLOW "Send node type %s \n" VT_END, Node_type_str(nPtr->SendNodeType));
		fw_dbgf( D_INFO, VT_YELLOW "IP %d.%d.%d.%d Addr[0x%x] ... Send Data : \n" VT_END, nPtr->ip[0], nPtr->ip[1], nPtr->ip[2], nPtr->ip[3], Addr);
//			for(j=0; j < (4+6+i); j++)fw_dbg( D_INFO, "%02x ", *((INT8U *)Send + j));
		fw_dbghf( D_INFO, (BYTE*)Send, 4+6+i, 8, "" );
		fw_dbg( D_INFO, " End\n");
		
#if 0
		fw_dbgh( D_INFO, (BYTE*)Send, 4+6+i, 8, "" );
		fw_dbgh( D_INFO, (BYTE*)Send, 4+6+i, 8, "HEX " );
		fw_dbgh( D_INFO, (BYTE*)Send, 4+6+i, 8, "%s", "HEX " );
		fw_dbghf( D_INFO, (BYTE*)Send, 4+6+i, 8, "" );
		fw_dbghf( D_INFO, (BYTE*)Send, 4+6+i, 8, "HEX " );
		fw_dbghf( D_INFO, (BYTE*)Send, 4+6+i, 8, "%s", "HEX " );
#endif
		Send->debug_st = OFF;
	}	                
}








void PauResetInitSetVal(INT8U Index, INT8U AmpOnFlag)		//AmpOnFlag : TRUE(User Control), FALSE(Link Fail Reset Control)
{	
	INT16U FwdAmpEepAddr = 0;
	INT16U Rvs0AmpEepAddr = 0;
	INT16U Rvs1AmpEepAddr = 0;
	INT8U *FwdAmpOnOff = NULL;
	INT8U *Rvs0AmpOnOff = NULL;
	INT8U *Rvs1AmpOnOff = NULL;

	switch(Index)
	{
		case PAU_WLTE21_S_INX:
			FwdAmpOnOff  = &g_IRoSts->FwdAmpOnOff_WLte21_S;
			Rvs0AmpOnOff = &g_IRoSts->DrvRvsAmpOnOff_WLte21_S;
			
			FwdAmpEepAddr  = Bp_FwdAmpOnOff_WLte21_S;
			Rvs0AmpEepAddr = Bp_DrvRvsAmpOnOff_WLte21_S;
		break;
		case PAU_2G_LTE08_S_INX:
			FwdAmpOnOff  = &g_IRoSts->FwdAmpOnOff_2G_Lte08_S;
			Rvs0AmpOnOff = &g_IRoSts->DrvRvsAmpOnOff_2G_Lte08_S;
			
			FwdAmpEepAddr = Bp_FwdAmpOnOff_2G_Lte08_S;
			Rvs0AmpEepAddr = Bp_DrvRvsAmpOnOff_2G_Lte08_S;
		break;
		case PAU_LTE18_S_INX:
			FwdAmpOnOff  = &g_IRoSts->FwdAmpOnOff_Lte18_S;
			Rvs0AmpOnOff = &g_IRoSts->DrvRvsAmpOnOff_Lte18_S;
			
			FwdAmpEepAddr = Bp_FwdAmpOnOff_Lte18_S;
			Rvs0AmpEepAddr = Bp_DrvRvsAmpOnOff_Lte18_S;
		break;		
		case PAU_LTE26_S_INX:
			FwdAmpOnOff  = &g_IRoSts->FwdAmpOnOff_Lte26_S;
			Rvs0AmpOnOff = &g_IRoSts->DrvRvsAmpOnOff_Lte26_20M_S;
			Rvs1AmpOnOff = &g_IRoSts->DrvRvsAmpOnOff_Lte26_10M_S;
			
			FwdAmpEepAddr = Bp_FwdAmpOnOff_Lte26_S;
			Rvs0AmpEepAddr = Bp_DrvRvsAmpOnOff_Lte26_20M_S;
			Rvs1AmpEepAddr = Bp_DrvRvsAmpOnOff_Lte26_10M_S;
		break;
		
		case PAU_WLTE21_M_INX:
			FwdAmpOnOff = &g_IRoSts->FwdAmpOnOff_WLte21_M;
			Rvs0AmpOnOff = &g_IRoSts->DrvRvsAmpOnOff_WLte21_M;
			
			FwdAmpEepAddr = Bp_FwdAmpOnOff_WLte21_M;
			Rvs0AmpEepAddr = Bp_DrvRvsAmpOnOff_WLte21_M;
		break;
		case PAU_LTE08_M_INX:
			FwdAmpOnOff = &g_IRoSts->FwdAmpOnOff_Lte08_M;
			Rvs0AmpOnOff = &g_IRoSts->DrvRvsAmpOnOff_Lte08_M;
			
			FwdAmpEepAddr = Bp_FwdAmpOnOff_Lte08_M;
			Rvs0AmpEepAddr = Bp_DrvRvsAmpOnOff_Lte08_M;
		break;	
		case PAU_LTE18_M_INX:
			FwdAmpOnOff = &g_IRoSts->FwdAmpOnOff_Lte18_M;
			Rvs0AmpOnOff = &g_IRoSts->DrvRvsAmpOnOff_Lte18_M;
			
			FwdAmpEepAddr = Bp_FwdAmpOnOff_Lte18_M;
			Rvs0AmpEepAddr = Bp_DrvRvsAmpOnOff_Lte18_M;
		break;		
		case PAU_LTE26_M_INX:
			FwdAmpOnOff = &g_IRoSts->FwdAmpOnOff_Lte26_M;
			Rvs0AmpOnOff = &g_IRoSts->DrvRvsAmpOnOff_Lte26_20M_M;
			Rvs1AmpOnOff = &g_IRoSts->DrvRvsAmpOnOff_Lte26_10M_M;
			
			FwdAmpEepAddr = Bp_FwdAmpOnOff_Lte26_M;
			Rvs0AmpEepAddr = Bp_DrvRvsAmpOnOff_Lte26_20M_M;
			Rvs1AmpEepAddr = Bp_DrvRvsAmpOnOff_Lte26_10M_M;		
		break;
	
		default:
			if (DebugCheckFunc(DEBUG_3TH_AMP_ETC, DEBUG_2ND_TX_ENABLE)) fw_dbgf( D_PRO_CK, VT_RED "Amp Index[%d Error\n" VT_END, Index);	
		break;
	}

	if ( (FwdAmpOnOff == NULL) || (Rvs0AmpOnOff == NULL) )
	{
		if (DebugCheckFunc(DEBUG_3TH_AMP_ETC, DEBUG_2ND_TX_ENABLE)) fw_dbgf( D_PRO_CK, VT_RED "Amp Index[%d AmpOnOff NULL return\n" VT_END, Index);	
		return;
	}
	if ( ((Index == PAU_LTE26_S_INX) || (Index == PAU_LTE26_M_INX)) && (Rvs1AmpOnOff == NULL) )
	{
		if (DebugCheckFunc(DEBUG_3TH_AMP_ETC, DEBUG_2ND_TX_ENABLE)) fw_dbgf( D_PRO_CK, VT_RED "Amp Index[%d AmpOnOff NULL return\n" VT_END, Index);	
		return;
	}
	
	if (AmpUseFlagReturnFunc(Index))	
	{
		//Data
		if (AmpOnFlag == TRUE)	//User Amp Reset Control
		{
			*FwdAmpOnOff = ENABLE;											
			*Rvs0AmpOnOff = ENABLE;											

			g_PauCtrl[Index].Amp_Ctrl.FwdAmpOnOff = ENABLE;				
			g_PauCtrl[Index].Amp_TRxPath.Rx0PathEn = ENABLE;
			//fw_dbgfl( D_COM_CK, VT_YELLOW "[%S] Rx Amp %d Ctrl 4\n" VT_END, Amp_str(Index), g_PauCtrl[Index].Amp_TRxPath.Rx0PathEn);		//26-01 test
			if ((Index == PAU_LTE26_S_INX) || (Index == PAU_LTE26_M_INX))
			{
				*Rvs1AmpOnOff = ENABLE;										
				g_PauCtrl[Index].Amp_TRxPath.Rx1PathEn = ENABLE;
			}
		}	
		else	//Link Fail Amp Reset Control or RCU Reset
		{	
			*FwdAmpOnOff = ReadEEprom(FwdAmpEepAddr);							
			*Rvs0AmpOnOff = AmpEepRomRead(Rvs0AmpEepAddr);	//2020-09-24	ReadEEprom(Rvs0AmpEepAddr);						
			g_PauCtrl[Index].Amp_Ctrl.FwdAmpOnOff = ReadEEprom(FwdAmpEepAddr);	
			g_PauCtrl[Index].Amp_TRxPath.Rx0PathEn = AmpEepRomRead(Rvs0AmpEepAddr);	//2020-09-24	ReadEEprom(Rvs0AmpEepAddr);	
			//fw_dbgfl( D_COM_CK, VT_YELLOW "[%S] Rx Amp %d Ctrl 3\n" VT_END, Amp_str(Index), g_PauCtrl[Index].Amp_TRxPath.Rx0PathEn);		//26-01 test
			g_PauCtrl[Index].Amp_TRxPath.Cw0OnOff = DISABLE;
			if ((Index == PAU_LTE26_S_INX) || (Index == PAU_LTE26_M_INX))
			{
				*Rvs1AmpOnOff = AmpEepRomRead(Rvs1AmpEepAddr);	//2020-09-24	ReadEEprom(Rvs1AmpEepAddr);						
				g_PauCtrl[Index].Amp_TRxPath.Rx1PathEn = AmpEepRomRead(Rvs1AmpEepAddr);	//2020-09-24	ReadEEprom(Rvs1AmpEepAddr);	

				g_PauCtrl[Index].Amp_TRxPath.Cw1OnOff = DISABLE;
			}
			
		}		
		//Common
		g_PauCtrl[Index].Amp_TRxPath.AutoSDOnOff = g_IRoSts->AutoSDOnOff;
#ifdef NEVER
		if (g_IRoSts->DigitalSleepModeOnOff == ENABLE) g_PauCtrl[Index].Amp_TRxPath.Rx0Attn = RVS_IN_PWR_ATT;				//5dB
		if ((Index == PAU_LTE26_S_INX) || (Index == PAU_LTE26_M_INX))
		{
			if (g_IRoSts->DigitalSleepModeOnOff == ENABLE) g_PauCtrl[Index].Amp_TRxPath.Rx1Attn = RVS_IN_PWR_ATT;			//5dB
		}		
#endif /* NEVER */

		//Flag

		g_PauCtrl[Index].Amp_Ctrl.Flag.FwdAmpOnOff = SET;
		g_PauCtrl[Index].Amp_TRxPath.Flag.Rx0PathEn = SET;

		g_PauCtrl[Index].Amp_TRxPath.Flag.AutoSDOnOff = SET;

#ifdef NEVER
		if (g_IRoSts->DigitalSleepModeOnOff == ENABLE) g_PauCtrl[Index].Amp_TRxPath.Flag.Rx0Attn = SET;
		if ((Index == PAU_LTE26_S_INX) || (Index == PAU_LTE26_M_INX))
		{
			if (g_IRoSts->DigitalSleepModeOnOff == ENABLE) g_PauCtrl[Index].Amp_TRxPath.Flag.Rx1Attn = SET;			
		}	
#endif /* NEVER */
		
		if (AmpOnFlag == FALSE)	//User Amp Reset Control
		{
			g_PauCtrl[Index].Amp_TRxPath.Flag.Cw0OnOff = SET;

			if ((Index == PAU_LTE26_S_INX) || (Index == PAU_LTE26_M_INX))
			{
				g_PauCtrl[Index].Amp_TRxPath.Flag.Rx1PathEn = SET;
				g_PauCtrl[Index].Amp_TRxPath.Flag.Cw1OnOff = SET;
			}
		}
		
		g_SysSts->AmpSts.PauAttn0dBCtrlFlag = FALSE;
		g_SysSts->AmpSts.PauAttn10dBCtrlFlag = FALSE;

		//2020-04-16 20pncr  TPL Att ReCtrl
		g_SysSts->AmpSts.CurTplAttn[Index] = 0xFF;

		fw_dbgf( D_TH_CK, VT_MAGENTA "1 inx[%d] FwdAmpOnOff[%d] Flag[%d]\n"VT_END, Index, g_PauCtrl[Index].Amp_Ctrl.FwdAmpOnOff, g_PauCtrl[Index].Amp_Ctrl.Flag.FwdAmpOnOff);
		
	}
}



//2015-10-30
INT8U WrcsDlCmdToAmpDlCmd(INT8U Cmd)
{
	INT8U Ret = 0xFF;

	switch(Cmd)
	{
		case Module_DownloadCMD:
			Ret = AmpDownloadCMD;
		break;
		case Module_DownloadCMDConfirm:
			Ret = AmpDownloadCMDConfirm;
		break;
		case Module_DownLoadData:
			Ret = AmpDownLoadData;
		break;
		case Module_DownLoadDataConfirm:
			Ret = AmpDownLoadDataConfirm;
		break;
		case Module_DownloadCMD_UpdateTime:
			Ret = AmpDownloadCMD_UpdateTime;
		break;
	}
	
	return Ret;
}
//2015-10-30
INT8U AmpDlCmdToWrcsDlCmd(INT8U Cmd)
{
	INT8U Ret = 0xFF;

	switch(Cmd)
	{
		case AmpDownloadCMD:
			Ret = Module_DownloadCMD;
		break;
		case AmpDownloadCMDConfirm:
			Ret = Module_DownloadCMDConfirm;
		break;
		case AmpDownLoadData:
			Ret = Module_DownLoadData;
		break;
		case AmpDownLoadDataConfirm:
			Ret = Module_DownLoadDataConfirm;
		break;
		case AmpDownloadCMD_UpdateTime:
			Ret = Module_DownloadCMD_UpdateTime;
		break;
	}

	return Ret;
}

//2025 pncr 26-01-14 
void AmpUnUseCheckFunc( INT8U AmpInx )
{
	INT8U NullData = 0;
	
	if (DebugCheckFunc(DEBUG_3TH_AMP_ETC, DEBUG_2ND_TX_ENABLE)) fw_dbgf( D_POLL, "Index[%d]\n", AmpInx);

	switch(AmpInx)
	{
		case PAU_WLTE21_S_INX:
			if (Get_EsgModeSts(PAU_WLTE21_S_INX) != TRUE)	//2025 pncr 26-01-14
			{
				if ((g_SysSts->AmpSts.PauUnUseFlag[PAU_LTE21_S_PATH_INX] == TRUE) && (g_SysSts->AmpSts.PauUnUseFlag[PAU_3G_S_PATH_INX] == TRUE))
				{	
					g_SysSts->AmpSts.PauUnUseFlag[PAU_LTE21_S_PATH_INX] = FALSE;
					g_SysSts->AmpSts.PauUnUseFlag[PAU_3G_S_PATH_INX] = FALSE;
					g_IRoSts->IRoAlm.FwdAmpOnOff_WLte21_S = NORMAL;
					
					if ((g_IRoSts->IRoAlm.FwdAmpLinkFail_WLte21_S) || (g_SysSts->AmpSts.Pau1stRecv[PAU_WLTE21_S_INX] == FALSE))
					{
						DecPauSendCnt(PAU_WLTE21_S_INX);
					}
					else
					{
						sys_sleep(100);
						//2018-05-29 2018 PNCR		g_IRoSts->FwdAmpOnOff_WLte21_S = DISABLE;
						if (DebugCheckFunc(DEBUG_3TH_AMP_SISO, DEBUG_2ND_TX_ENABLE)) g_AmpPtr[AmpInx].AMPSend.debug_st = ON;
						AMP_ProDataAckTx(AmpInx, 0, &NullData, 0, Amp0DisableRQST, &g_AmpPtr[AmpInx]);
						
						g_PauCtrl[PAU_WLTE21_S_INX].Amp_TRxPath.Rx0PathEn = DISABLE;
						g_PauCtrl[PAU_WLTE21_S_INX].Amp_TRxPath.Flag.Rx0PathEn = SET;
					}
				}
			}
		break;
		
		case PAU_WLTE21_M_INX:
			if (Get_EsgModeSts(PAU_WLTE21_M_INX) != TRUE)	//2025 pncr 26-01-14
			{
			
				if (g_SysSts->AmpSts.PauUnUseFlag[PAU_LTE21_M_PATH_INX] == TRUE)
				{	
					g_SysSts->AmpSts.PauUnUseFlag[PAU_LTE21_M_PATH_INX] = FALSE;
					//g_SysSts->AmpSts.PauUnUseFlag[PAU_W_M_USE_INDEX] = FALSE;
					g_IRoSts->IRoAlm.FwdAmpOnOff_WLte21_M = NORMAL;
					
					if ((g_IRoSts->IRoAlm.FwdAmpLinkFail_WLte21_M) || (g_SysSts->AmpSts.Pau1stRecv[PAU_WLTE21_M_INX] == FALSE))
					{
						DecPauSendCnt(PAU_WLTE21_M_INX);
					}
					else
					{
						sys_sleep(100);

						//2018-05-29 2018 PNCR		g_IRoSts->FwdAmpOnOff_WLte21_M = DISABLE;
						if (DebugCheckFunc(DEBUG_3TH_AMP_MIMO, DEBUG_2ND_TX_ENABLE)) g_AmpPtr[AmpInx].AMPSend.debug_st = ON;
						AMP_ProDataAckTx(AmpInx, 0, &NullData, 0, Amp0DisableRQST, &g_AmpPtr[AmpInx]);
						g_PauCtrl[PAU_WLTE21_M_INX].Amp_TRxPath.Rx0PathEn = DISABLE;
						g_PauCtrl[PAU_WLTE21_M_INX].Amp_TRxPath.Flag.Rx0PathEn = SET;
					}
				}
			}
		break;
		case PAU_2G_LTE08_S_INX:
			if (Get_EsgModeSts(PAU_2G_LTE08_S_INX) != TRUE)	//2025 pncr 26-01-14
			{
				//2025 pncr 25-12-03	if ((g_SysSts->AmpSts.PauUnUseFlag[PAU_LTE08_S_PATH_INX] == TRUE) && (g_SysSts->AmpSts.PauUnUseFlag[PAU_2G_PATH_INX] == TRUE))
				if (g_SysSts->AmpSts.PauUnUseFlag[PAU_LTE08_S_PATH_INX] == TRUE)	//2025 pncr 25-12-03
				{	
					g_SysSts->AmpSts.PauUnUseFlag[PAU_LTE08_S_PATH_INX] = FALSE;
					g_SysSts->AmpSts.PauUnUseFlag[PAU_2G_PATH_INX] = FALSE;
					g_IRoSts->IRoAlm.FwdAmpOnOff_2G_Lte08_S = NORMAL;
					
					if ((g_IRoSts->IRoAlm.FwdAmpLinkFail_2G_Lte08_S) || (g_SysSts->AmpSts.Pau1stRecv[PAU_2G_LTE08_S_INX] == FALSE))
					{
						DecPauSendCnt(PAU_2G_LTE08_S_INX);
					}
					else
					{
						sys_sleep(100);
						//2018-05-29 2018 PNCR		g_IRoSts->FwdAmpOnOff_2G_Lte08_S = DISABLE;
						if (DebugCheckFunc(DEBUG_3TH_AMP_SISO, DEBUG_2ND_TX_ENABLE)) g_AmpPtr[AmpInx].AMPSend.debug_st = ON;
						AMP_ProDataAckTx(AmpInx, 0, &NullData, 0, Amp0DisableRQST, &g_AmpPtr[AmpInx]);
						
						g_PauCtrl[PAU_2G_LTE08_S_INX].Amp_TRxPath.Rx0PathEn = DISABLE;
						g_PauCtrl[PAU_2G_LTE08_S_INX].Amp_TRxPath.Flag.Rx0PathEn = SET;
					}
				}
			}
		break;
		case PAU_LTE08_M_INX:
			if (Get_EsgModeSts(PAU_LTE08_M_INX) != TRUE)	//2025 pncr 26-01-14
			{
				
				if (g_SysSts->AmpSts.PauUnUseFlag[PAU_LTE08_M_PATH_INX] == TRUE)
				{	
					g_SysSts->AmpSts.PauUnUseFlag[PAU_LTE08_M_PATH_INX] = FALSE;
					g_IRoSts->IRoAlm.FwdAmpOnOff_Lte08_M = NORMAL;
					
					if ((g_IRoSts->IRoAlm.FwdAmpLinkFail_Lte08_M) || (g_SysSts->AmpSts.Pau1stRecv[PAU_LTE08_M_INX] == FALSE))
					{
						DecPauSendCnt(PAU_LTE08_M_INX);
					}
					else
					{
						sys_sleep(100);
						//2018-05-29 2018 PNCR		g_IRoSts->FwdAmpOnOff_Lte08_M = DISABLE;
						if (DebugCheckFunc(DEBUG_3TH_AMP_MIMO, DEBUG_2ND_TX_ENABLE)) g_AmpPtr[AmpInx].AMPSend.debug_st = ON;
						AMP_ProDataAckTx(AmpInx, 0, &NullData, 0, Amp0DisableRQST, &g_AmpPtr[AmpInx]);
						g_PauCtrl[PAU_LTE08_M_INX].Amp_TRxPath.Rx0PathEn = DISABLE;
						g_PauCtrl[PAU_LTE08_M_INX].Amp_TRxPath.Flag.Rx0PathEn = SET;
					}
				}
			}
		break;
		case PAU_LTE18_S_INX:
			if (Get_EsgModeSts(PAU_LTE18_S_INX) != TRUE)	//2025 pncr 26-01-14
			{
				if (g_SysSts->AmpSts.PauUnUseFlag[PAU_LTE18_S_PATH_INX] == TRUE)
				{	
					g_SysSts->AmpSts.PauUnUseFlag[PAU_LTE18_S_PATH_INX] = FALSE;
					g_IRoSts->IRoAlm.FwdAmpOnOff_Lte18_S = NORMAL;
					
					if ((g_IRoSts->IRoAlm.FwdAmpLinkFail_Lte18_S) || (g_SysSts->AmpSts.Pau1stRecv[PAU_LTE18_S_INX] == FALSE))
					{
						DecPauSendCnt(PAU_LTE18_S_INX);
					}
					else
					{
						sys_sleep(100);
						//2018-05-29 2018 PNCR		g_IRoSts->FwdAmpOnOff_Lte18_S = DISABLE;
						if (DebugCheckFunc(DEBUG_3TH_AMP_SISO, DEBUG_2ND_TX_ENABLE)) g_AmpPtr[AmpInx].AMPSend.debug_st = ON;
						AMP_ProDataAckTx(AmpInx, 0, &NullData, 0, Amp0DisableRQST, &g_AmpPtr[AmpInx]);
						
						g_PauCtrl[PAU_LTE18_S_INX].Amp_TRxPath.Rx0PathEn = DISABLE;
						g_PauCtrl[PAU_LTE18_S_INX].Amp_TRxPath.Flag.Rx0PathEn = SET;
						//fw_dbgfl( D_COM_CK, VT_YELLOW "LTE1.8GS Rx Amp %d Ctrl 5\n" VT_END, g_PauCtrl[PAU_LTE18_S_INX].Amp_TRxPath.Rx0PathEn);		//26-01 test

					}
				}
			}	
		break;
		case PAU_LTE18_M_INX:
			if (Get_EsgModeSts(PAU_LTE18_M_INX) != TRUE)	//2025 pncr 26-01-14
			{
			
				if (g_SysSts->AmpSts.PauUnUseFlag[PAU_LTE18_M_PATH_INX] == TRUE)
				{	
					g_SysSts->AmpSts.PauUnUseFlag[PAU_LTE18_M_PATH_INX] = FALSE;
					g_IRoSts->IRoAlm.FwdAmpOnOff_Lte18_M = NORMAL;
					
					if ((g_IRoSts->IRoAlm.FwdAmpLinkFail_Lte18_M) || (g_SysSts->AmpSts.Pau1stRecv[PAU_LTE18_M_INX] == FALSE))
					{
						DecPauSendCnt(PAU_LTE18_M_INX);
					}
					else
					{
						sys_sleep(100);
						//2018-05-29 2018 PNCR		g_IRoSts->FwdAmpOnOff_Lte18_M = DISABLE;
						if (DebugCheckFunc(DEBUG_3TH_AMP_MIMO, DEBUG_2ND_TX_ENABLE)) g_AmpPtr[AmpInx].AMPSend.debug_st = ON;
						AMP_ProDataAckTx(AmpInx, 0, &NullData, 0, Amp0DisableRQST, &g_AmpPtr[AmpInx]);
						g_PauCtrl[PAU_LTE18_M_INX].Amp_TRxPath.Rx0PathEn = DISABLE;
						g_PauCtrl[PAU_LTE18_M_INX].Amp_TRxPath.Flag.Rx0PathEn = SET;
						//fw_dbgfl( D_COM_CK, VT_YELLOW "LTE1.8GS Rx Amp %d Ctrl 5\n" VT_END, g_PauCtrl[PAU_LTE18_M_INX].Amp_TRxPath.Rx0PathEn);		//26-01 test

					}
				}
			}
		break;		

		case PAU_LTE26_S_INX:
			if (Get_EsgModeSts(PAU_LTE26_S_INX) != TRUE)	//2025 pncr 26-01-14
			{
				if (g_SysSts->AmpSts.PauUnUseFlag[PAU_LTE26_S_PATH_INX] == TRUE)
				{	
					g_SysSts->AmpSts.PauUnUseFlag[PAU_LTE26_S_PATH_INX] = FALSE;
					g_IRoSts->IRoAlm.FwdAmpOnOff_Lte26_S = NORMAL;
					
					if ((g_IRoSts->IRoAlm.FwdAmpLinkFail_Lte26_S) || (g_SysSts->AmpSts.Pau1stRecv[PAU_LTE26_S_INX] == FALSE))
					{
						DecPauSendCnt(PAU_LTE26_S_INX);
					}
					else
					{
						sys_sleep(100);
						//2018-05-29 2018 PNCR		g_IRoSts->FwdAmpOnOff_Lte26_S = DISABLE;
						if (DebugCheckFunc(DEBUG_3TH_AMP_SISO, DEBUG_2ND_TX_ENABLE)) g_AmpPtr[AmpInx].AMPSend.debug_st = ON;
						AMP_ProDataAckTx(AmpInx, 0, &NullData, 0, Amp0DisableRQST, &g_AmpPtr[AmpInx]);
						g_PauCtrl[PAU_LTE26_S_INX].Amp_TRxPath.Rx0PathEn = DISABLE;
						g_PauCtrl[PAU_LTE26_S_INX].Amp_TRxPath.Rx1PathEn = DISABLE;		//2016-05-24
						g_PauCtrl[PAU_LTE26_S_INX].Amp_TRxPath.Flag.Rx0PathEn = SET;
						g_PauCtrl[PAU_LTE26_S_INX].Amp_TRxPath.Flag.Rx1PathEn = SET;		//2016-05-24
					}
				}
			}
		break;

		case PAU_LTE26_M_INX:
			if (Get_EsgModeSts(PAU_LTE26_M_INX) != TRUE)	//2025 pncr 26-01-14
			{
				if (g_SysSts->AmpSts.PauUnUseFlag[PAU_LTE26_M_PATH_INX] == TRUE)
				{	
					g_SysSts->AmpSts.PauUnUseFlag[PAU_LTE26_M_PATH_INX] = FALSE;
					g_IRoSts->IRoAlm.FwdAmpOnOff_Lte26_M = NORMAL;
					
					if ((g_IRoSts->IRoAlm.FwdAmpLinkFail_Lte26_M) || (g_SysSts->AmpSts.Pau1stRecv[PAU_LTE26_M_INX] == FALSE))
					{
						DecPauSendCnt(PAU_LTE26_M_INX);
					}
					else
					{
						sys_sleep(100);
						//2018-05-29 2018 PNCR		g_IRoSts->FwdAmpOnOff_Lte26_M = DISABLE;
						if (DebugCheckFunc(DEBUG_3TH_AMP_MIMO, DEBUG_2ND_TX_ENABLE)) g_AmpPtr[AmpInx].AMPSend.debug_st = ON;
						AMP_ProDataAckTx(AmpInx, 0, &NullData, 0, Amp0DisableRQST, &g_AmpPtr[AmpInx]);
						g_PauCtrl[PAU_LTE26_M_INX].Amp_TRxPath.Rx0PathEn = DISABLE;
						g_PauCtrl[PAU_LTE26_M_INX].Amp_TRxPath.Rx1PathEn = DISABLE;		//2016-05-24
						g_PauCtrl[PAU_LTE26_M_INX].Amp_TRxPath.Flag.Rx0PathEn = SET;
						g_PauCtrl[PAU_LTE26_M_INX].Amp_TRxPath.Flag.Rx1PathEn = SET;		//2016-05-24
					}
				}
			}
		break;
	}
}
/*
void AmpUnUseCheckFunc( INT8U AmpInx )
{
	INT8U NullData = 0;
	
	if (DebugCheckFunc(DEBUG_3TH_AMP_ETC, DEBUG_2ND_TX_ENABLE)) fw_dbgf( D_POLL, "Index[%d]\n", AmpInx);

	switch(AmpInx)
	{
		case PAU_WLTE21_S_INX:
			if ((g_SysSts->AmpSts.PauUnUseFlag[PAU_LTE21_S_PATH_INX] == TRUE) && (g_SysSts->AmpSts.PauUnUseFlag[PAU_3G_S_PATH_INX] == TRUE))
			{	
				g_SysSts->AmpSts.PauUnUseFlag[PAU_LTE21_S_PATH_INX] = FALSE;
				g_SysSts->AmpSts.PauUnUseFlag[PAU_3G_S_PATH_INX] = FALSE;
				g_IRoSts->IRoAlm.FwdAmpOnOff_WLte21_S = NORMAL;
				
				if ((g_IRoSts->IRoAlm.FwdAmpLinkFail_WLte21_S) || (g_SysSts->AmpSts.Pau1stRecv[PAU_WLTE21_S_INX] == FALSE))
				{
					DecPauSendCnt(PAU_WLTE21_S_INX);
				}
				else
				{
					sys_sleep(100);
					//2018-05-29 2018 PNCR		g_IRoSts->FwdAmpOnOff_WLte21_S = DISABLE;
					if (Get_EsgModeSts(PAU_WLTE21_S_INX) != TRUE)	//2025 pncr 26-01-14
					{
						if (DebugCheckFunc(DEBUG_3TH_AMP_SISO, DEBUG_2ND_TX_ENABLE)) g_AmpPtr[AmpInx].AMPSend.debug_st = ON;
						AMP_ProDataAckTx(AmpInx, 0, &NullData, 0, Amp0DisableRQST, &g_AmpPtr[AmpInx]);
						
						g_PauCtrl[PAU_WLTE21_S_INX].Amp_TRxPath.Rx0PathEn = DISABLE;
						g_PauCtrl[PAU_WLTE21_S_INX].Amp_TRxPath.Flag.Rx0PathEn = SET;
					}
				}
			}
		break;
		
		case PAU_WLTE21_M_INX:
			
			if (g_SysSts->AmpSts.PauUnUseFlag[PAU_LTE21_M_PATH_INX] == TRUE)
			{	
				g_SysSts->AmpSts.PauUnUseFlag[PAU_LTE21_M_PATH_INX] = FALSE;
				//g_SysSts->AmpSts.PauUnUseFlag[PAU_W_M_USE_INDEX] = FALSE;
				g_IRoSts->IRoAlm.FwdAmpOnOff_WLte21_M = NORMAL;
				
				if ((g_IRoSts->IRoAlm.FwdAmpLinkFail_WLte21_M) || (g_SysSts->AmpSts.Pau1stRecv[PAU_WLTE21_M_INX] == FALSE))
				{
					DecPauSendCnt(PAU_WLTE21_M_INX);
				}
				else
				{
					sys_sleep(100);

					if (Get_EsgModeSts(PAU_WLTE21_M_INX) != TRUE)	//2025 pncr 26-01-14
					{
						//2018-05-29 2018 PNCR		g_IRoSts->FwdAmpOnOff_WLte21_M = DISABLE;
						if (DebugCheckFunc(DEBUG_3TH_AMP_MIMO, DEBUG_2ND_TX_ENABLE)) g_AmpPtr[AmpInx].AMPSend.debug_st = ON;
						AMP_ProDataAckTx(AmpInx, 0, &NullData, 0, Amp0DisableRQST, &g_AmpPtr[AmpInx]);
						g_PauCtrl[PAU_WLTE21_M_INX].Amp_TRxPath.Rx0PathEn = DISABLE;
						g_PauCtrl[PAU_WLTE21_M_INX].Amp_TRxPath.Flag.Rx0PathEn = SET;
					}
				}
			}
		break;
		case PAU_2G_LTE08_S_INX:
			//2025 pncr 25-12-03	if ((g_SysSts->AmpSts.PauUnUseFlag[PAU_LTE08_S_PATH_INX] == TRUE) && (g_SysSts->AmpSts.PauUnUseFlag[PAU_2G_PATH_INX] == TRUE))
			if (g_SysSts->AmpSts.PauUnUseFlag[PAU_LTE08_S_PATH_INX] == TRUE)	//2025 pncr 25-12-03
			{	
				g_SysSts->AmpSts.PauUnUseFlag[PAU_LTE08_S_PATH_INX] = FALSE;
				g_SysSts->AmpSts.PauUnUseFlag[PAU_2G_PATH_INX] = FALSE;
				g_IRoSts->IRoAlm.FwdAmpOnOff_2G_Lte08_S = NORMAL;
				
				if ((g_IRoSts->IRoAlm.FwdAmpLinkFail_2G_Lte08_S) || (g_SysSts->AmpSts.Pau1stRecv[PAU_2G_LTE08_S_INX] == FALSE))
				{
					DecPauSendCnt(PAU_2G_LTE08_S_INX);
				}
				else
				{
					sys_sleep(100);
					if (Get_EsgModeSts(PAU_2G_LTE08_S_INX) != TRUE)	//2025 pncr 26-01-14
					{
						//2018-05-29 2018 PNCR		g_IRoSts->FwdAmpOnOff_2G_Lte08_S = DISABLE;
						if (DebugCheckFunc(DEBUG_3TH_AMP_SISO, DEBUG_2ND_TX_ENABLE)) g_AmpPtr[AmpInx].AMPSend.debug_st = ON;
						AMP_ProDataAckTx(AmpInx, 0, &NullData, 0, Amp0DisableRQST, &g_AmpPtr[AmpInx]);
						
						g_PauCtrl[PAU_2G_LTE08_S_INX].Amp_TRxPath.Rx0PathEn = DISABLE;
						g_PauCtrl[PAU_2G_LTE08_S_INX].Amp_TRxPath.Flag.Rx0PathEn = SET;
					}
				}
			}
		break;
		case PAU_LTE08_M_INX:
			
			if (g_SysSts->AmpSts.PauUnUseFlag[PAU_LTE08_M_PATH_INX] == TRUE)
			{	
				g_SysSts->AmpSts.PauUnUseFlag[PAU_LTE08_M_PATH_INX] = FALSE;
				g_IRoSts->IRoAlm.FwdAmpOnOff_Lte08_M = NORMAL;
				
				if ((g_IRoSts->IRoAlm.FwdAmpLinkFail_Lte08_M) || (g_SysSts->AmpSts.Pau1stRecv[PAU_LTE08_M_INX] == FALSE))
				{
					DecPauSendCnt(PAU_LTE08_M_INX);
				}
				else
				{
					sys_sleep(100);
					if (Get_EsgModeSts(PAU_LTE08_M_INX) != TRUE)	//2025 pncr 26-01-14
					{
						//2018-05-29 2018 PNCR		g_IRoSts->FwdAmpOnOff_Lte08_M = DISABLE;
						if (DebugCheckFunc(DEBUG_3TH_AMP_MIMO, DEBUG_2ND_TX_ENABLE)) g_AmpPtr[AmpInx].AMPSend.debug_st = ON;
						AMP_ProDataAckTx(AmpInx, 0, &NullData, 0, Amp0DisableRQST, &g_AmpPtr[AmpInx]);
						g_PauCtrl[PAU_LTE08_M_INX].Amp_TRxPath.Rx0PathEn = DISABLE;
						g_PauCtrl[PAU_LTE08_M_INX].Amp_TRxPath.Flag.Rx0PathEn = SET;
					}
				}
			}
		break;
		case PAU_LTE18_S_INX:
			if (g_SysSts->AmpSts.PauUnUseFlag[PAU_LTE18_S_PATH_INX] == TRUE)
			{	
				g_SysSts->AmpSts.PauUnUseFlag[PAU_LTE18_S_PATH_INX] = FALSE;
				g_IRoSts->IRoAlm.FwdAmpOnOff_Lte18_S = NORMAL;
				
				if ((g_IRoSts->IRoAlm.FwdAmpLinkFail_Lte18_S) || (g_SysSts->AmpSts.Pau1stRecv[PAU_LTE18_S_INX] == FALSE))
				{
					DecPauSendCnt(PAU_LTE18_S_INX);
				}
				else
				{
					sys_sleep(100);
					if (Get_EsgModeSts(PAU_LTE18_S_INX) != TRUE)	//2025 pncr 26-01-14
					{
						//2018-05-29 2018 PNCR		g_IRoSts->FwdAmpOnOff_Lte18_S = DISABLE;
						if (DebugCheckFunc(DEBUG_3TH_AMP_SISO, DEBUG_2ND_TX_ENABLE)) g_AmpPtr[AmpInx].AMPSend.debug_st = ON;
						AMP_ProDataAckTx(AmpInx, 0, &NullData, 0, Amp0DisableRQST, &g_AmpPtr[AmpInx]);
						
						g_PauCtrl[PAU_LTE18_S_INX].Amp_TRxPath.Rx0PathEn = DISABLE;
						g_PauCtrl[PAU_LTE18_S_INX].Amp_TRxPath.Flag.Rx0PathEn = SET;
					}
				}
			}
		break;
		case PAU_LTE18_M_INX:
			
			if (g_SysSts->AmpSts.PauUnUseFlag[PAU_LTE18_M_PATH_INX] == TRUE)
			{	
				g_SysSts->AmpSts.PauUnUseFlag[PAU_LTE18_M_PATH_INX] = FALSE;
				g_IRoSts->IRoAlm.FwdAmpOnOff_Lte18_M = NORMAL;
				
				if ((g_IRoSts->IRoAlm.FwdAmpLinkFail_Lte18_M) || (g_SysSts->AmpSts.Pau1stRecv[PAU_LTE18_M_INX] == FALSE))
				{
					DecPauSendCnt(PAU_LTE18_M_INX);
				}
				else
				{
					sys_sleep(100);
					if (Get_EsgModeSts(PAU_LTE18_M_INX) != TRUE)	//2025 pncr 26-01-14
					{
						//2018-05-29 2018 PNCR		g_IRoSts->FwdAmpOnOff_Lte18_M = DISABLE;
						if (DebugCheckFunc(DEBUG_3TH_AMP_MIMO, DEBUG_2ND_TX_ENABLE)) g_AmpPtr[AmpInx].AMPSend.debug_st = ON;
						AMP_ProDataAckTx(AmpInx, 0, &NullData, 0, Amp0DisableRQST, &g_AmpPtr[AmpInx]);
						g_PauCtrl[PAU_LTE18_M_INX].Amp_TRxPath.Rx0PathEn = DISABLE;
						g_PauCtrl[PAU_LTE18_M_INX].Amp_TRxPath.Flag.Rx0PathEn = SET;
					}
				}
			}
		break;		

		case PAU_LTE26_S_INX:
			if (g_SysSts->AmpSts.PauUnUseFlag[PAU_LTE26_S_PATH_INX] == TRUE)
			{	
				g_SysSts->AmpSts.PauUnUseFlag[PAU_LTE26_S_PATH_INX] = FALSE;
				g_IRoSts->IRoAlm.FwdAmpOnOff_Lte26_S = NORMAL;
				
				if ((g_IRoSts->IRoAlm.FwdAmpLinkFail_Lte26_S) || (g_SysSts->AmpSts.Pau1stRecv[PAU_LTE26_S_INX] == FALSE))
				{
					DecPauSendCnt(PAU_LTE26_S_INX);
				}
				else
				{
					sys_sleep(100);
					if (Get_EsgModeSts(PAU_LTE26_S_INX) != TRUE)	//2025 pncr 26-01-14
					{
						//2018-05-29 2018 PNCR		g_IRoSts->FwdAmpOnOff_Lte26_S = DISABLE;
						if (DebugCheckFunc(DEBUG_3TH_AMP_SISO, DEBUG_2ND_TX_ENABLE)) g_AmpPtr[AmpInx].AMPSend.debug_st = ON;
						AMP_ProDataAckTx(AmpInx, 0, &NullData, 0, Amp0DisableRQST, &g_AmpPtr[AmpInx]);
						g_PauCtrl[PAU_LTE26_S_INX].Amp_TRxPath.Rx0PathEn = DISABLE;
						g_PauCtrl[PAU_LTE26_S_INX].Amp_TRxPath.Rx1PathEn = DISABLE;		//2016-05-24
						g_PauCtrl[PAU_LTE26_S_INX].Amp_TRxPath.Flag.Rx0PathEn = SET;
						g_PauCtrl[PAU_LTE26_S_INX].Amp_TRxPath.Flag.Rx1PathEn = SET;		//2016-05-24
					}
				}
			}
		break;

		case PAU_LTE26_M_INX:
			if (g_SysSts->AmpSts.PauUnUseFlag[PAU_LTE26_M_PATH_INX] == TRUE)
			{	
				g_SysSts->AmpSts.PauUnUseFlag[PAU_LTE26_M_PATH_INX] = FALSE;
				g_IRoSts->IRoAlm.FwdAmpOnOff_Lte26_M = NORMAL;
				
				if ((g_IRoSts->IRoAlm.FwdAmpLinkFail_Lte26_M) || (g_SysSts->AmpSts.Pau1stRecv[PAU_LTE26_M_INX] == FALSE))
				{
					DecPauSendCnt(PAU_LTE26_M_INX);
				}
				else
				{
					sys_sleep(100);
					if (Get_EsgModeSts(PAU_LTE26_M_INX) != TRUE)	//2025 pncr 26-01-14
					{
						//2018-05-29 2018 PNCR		g_IRoSts->FwdAmpOnOff_Lte26_M = DISABLE;
						if (DebugCheckFunc(DEBUG_3TH_AMP_MIMO, DEBUG_2ND_TX_ENABLE)) g_AmpPtr[AmpInx].AMPSend.debug_st = ON;
						AMP_ProDataAckTx(AmpInx, 0, &NullData, 0, Amp0DisableRQST, &g_AmpPtr[AmpInx]);
						g_PauCtrl[PAU_LTE26_M_INX].Amp_TRxPath.Rx0PathEn = DISABLE;
						g_PauCtrl[PAU_LTE26_M_INX].Amp_TRxPath.Rx1PathEn = DISABLE;		//2016-05-24
						g_PauCtrl[PAU_LTE26_M_INX].Amp_TRxPath.Flag.Rx0PathEn = SET;
						g_PauCtrl[PAU_LTE26_M_INX].Amp_TRxPath.Flag.Rx1PathEn = SET;		//2016-05-24
					}
				}
			}
		break;
	}
}
*/


void AMP_Send_Check( INT8U AmpInx )
{
	NODE_PACKET_TYPE SendNodePacket = 0;
	INT8U NullData = 0;
	INT8U DebugInx = NP_AMP_SISO;
	
//	ST_IROStsStr *Sts = g_IRoSts;
	
	switch(AmpInx)
	{
		case PAU_WLTE21_S_INX:
		case PAU_2G_LTE08_S_INX:
		case PAU_LTE18_S_INX:
		case PAU_LTE26_S_INX:
			DebugInx = DEBUG_3TH_AMP_SISO;
			SendNodePacket= NP_AMP_SISO;
			g_AmpPtr[AmpInx].ip[0] = g_IRoSts->FpgaIP[DTU_SISO][0];
			g_AmpPtr[AmpInx].ip[1] = g_IRoSts->FpgaIP[DTU_SISO][1];
			g_AmpPtr[AmpInx].ip[2] = g_IRoSts->FpgaIP[DTU_SISO][2];
			g_AmpPtr[AmpInx].ip[3] = g_IRoSts->FpgaIP[DTU_SISO][3];
		break;

		case PAU_WLTE21_M_INX:
		case PAU_LTE08_M_INX:
		case PAU_LTE18_M_INX:
		case PAU_LTE26_M_INX:
			DebugInx = DEBUG_3TH_AMP_MIMO;
			SendNodePacket= NP_AMP_MIMO;
			g_AmpPtr[AmpInx].ip[0] = g_IRoSts->FpgaIP[DTU_MIMO][0];
			g_AmpPtr[AmpInx].ip[1] = g_IRoSts->FpgaIP[DTU_MIMO][1];
			g_AmpPtr[AmpInx].ip[2] = g_IRoSts->FpgaIP[DTU_MIMO][2];
			g_AmpPtr[AmpInx].ip[3] = g_IRoSts->FpgaIP[DTU_MIMO][3];
		break;
		default:
			if (DebugCheckFunc(DEBUG_3TH_AMP_ETC, DEBUG_2ND_TX_ENABLE)) fw_dbgf( D_TH_CK, VT_RED "Amp AmpInx Error\n" VT_END, AmpInx);
			return;
		break;		
	}
	
	g_AmpPtr[AmpInx].SendNodeType = SendNodePacket;			//Send Node Type
	g_AmpPtr[AmpInx].Index = AmpInx;						



	if( getcalctimer(g_AmpPtr[AmpInx].tx_timer) >= PAU_SEND_POLL_TIME )
	{
		g_AmpPtr[AmpInx].tx_timer = get_tickcount();

		if (DebugCheckFunc(DEBUG_3TH_AMP_ETC, DEBUG_2ND_TX_ENABLE)) fw_dbgf( D_POLL, "Send Amp Index[%d], IsItPauSent[%d]\n", AmpInx, g_SysSts->AmpSts.PauTx[AmpInx]);	//2021-02-22 2.1G	IsItPauSent(AmpInx) );

		if (IsItPauSent(AmpInx) == 0)
		{
			IncPauSendCnt(AmpInx);

			if (DebugCheckFunc(DEBUG_3TH_AMP_ETC, DEBUG_2ND_TX_ENABLE))
			{
				fw_dbgf( D_POLL, "Index[%d], InitSetFlag[%d]\n", AmpInx, g_AmpPtr[AmpInx].InitSetFlag );

				fw_dbgf( D_POLL, "Index[%d], InitTimer[%d], InitTimerLmt[%d]\n", AmpInx,g_AmpPtr[AmpInx].InitTimer,  g_AmpPtr[AmpInx].InitTimerLmt);
			}
			
			if(( getcalctimer(g_AmpPtr[AmpInx].InitTimer) >= g_AmpPtr[AmpInx].InitTimerLmt ) && ( g_AmpPtr[AmpInx].InitSetFlag == FALSE))    //Init Set
			{
				g_AmpPtr[AmpInx].InitTimer = get_tickcount();
				g_AmpPtr[AmpInx].InitTimerLmt = Time1Sec;
			
				//if ((g_IRoSts->IRoAlm.PD0Fail == NORMAL) && (g_IRoSts->IRoAlm.DigtalBDFail == NORMAL))
				{
					PauResetInitSetVal(AmpInx, FALSE);	//2016-07-21 PauInitSetVal(AmpInx);
					g_SysSts->AmpSts.AmdStandbyModeFirstCnt = 0;
					//OSTimeDly(1000);
					//AmpInitSetTask1Flag = FALSE;
					g_AmpPtr[AmpInx].InitSetFlag = TRUE;
				}
			}

			
			
			if(!PauCtrlSendCheck(&g_AmpPtr[AmpInx]))
			{						
				if((!g_SysSts->AmpSts.Pau1stRecv[AmpInx]) || (g_SysSts->AmpSts.AmpInformationStatusRqstCnt[AmpInx] == 20))	//2016-05-24	> 20))
				{
					if (DebugCheckFunc(DebugInx, DEBUG_2ND_TX_ENABLE)) g_AmpPtr[AmpInx].AMPSend.debug_st = ON;
					AMP_ProDataAckTx(AmpInx, 0, &NullData, 0, AmpInformStsRQST, &g_AmpPtr[AmpInx]);
					
					
					g_SysSts->AmpSts.AmpInformationStatusRqstCnt[AmpInx] = 0;
				}
				else
				{
					if (DebugCheckFunc(DebugInx, DEBUG_2ND_TX_ENABLE)) g_AmpPtr[AmpInx].AMPSend.debug_st = ON;
					AMP_ProDataAckTx(AmpInx, 0, &NullData, 0, AmpStatusRQST, &g_AmpPtr[AmpInx]);
					g_SysSts->AmpSts.AmpInformationStatusRqstCnt[AmpInx]++;
				}
			}	

			AmpUnUseCheckFunc(AmpInx);

			if (AmpUseFlagReturnFunc(AmpInx) ==  SET) PauLinkFailCheck(AmpInx);
			
		}
		else
		{
			if (DebugCheckFunc(DebugInx, DEBUG_2ND_TX_ENABLE)) fw_dbgf( D_POLL, "Index[%d], IsItPauSent[%d] != 0 \n", AmpInx, g_SysSts->AmpSts.PauTx[AmpInx]);	//2021-02-22 2.1G	IsItPauSent(AmpInx) );
		}
	}
	else
	{
		AmpAlarmClearCheck(AmpInx);
	}
}


void AMP_Recv_Check( INT8U AmpInx )
{
	INT32U Ret = 0;
	//INT16U i = 0;
	INT8U DebugInx = NP_AMP_SISO;
	INT8U DtuType = DTU_SISO;
	INT8U RecvAmpInx = PAU_IRO_ERROR_ID;
	int nReturn = ERR_FAIL;
	NODE_PACKET_TYPE RecvNodePacket = NP_AMP_SISO;
	ST_Node_Packet * recv_packet = NULL;

	switch(AmpInx)
	{
		case PAU_WLTE21_S_INX:
		case PAU_2G_LTE08_S_INX:
		case PAU_LTE18_S_INX:
		case PAU_LTE26_S_INX:
			DebugInx = DEBUG_3TH_AMP_SISO;
			RecvNodePacket= NP_AMP_SISO;
			DtuType = DTU_SISO;
		break;

		case PAU_WLTE21_M_INX:
		case PAU_LTE08_M_INX:
		case PAU_LTE18_M_INX:
		case PAU_LTE26_M_INX:
			DebugInx = DEBUG_3TH_AMP_MIMO;
			RecvNodePacket= NP_AMP_MIMO;
			DtuType = DTU_MIMO;
		break;
		

		default:
			if (DebugCheckFunc(DEBUG_3TH_AMP_ETC, DEBUG_2ND_RX_ENABLE)) fw_dbgf( D_TH_CK, VT_RED "Amp AmpInx Error\n" VT_END, AmpInx);
			return;
		break;
	}

	nReturn = transport_recv( &s_pQueue                 , 
					          RecvNodePacket            ,     
					          &recv_packet              );
					          
	if ( ERR_SUCCESS == nReturn )
	{
		if (DebugCheckFunc(DebugInx, DEBUG_2ND_RX_ENABLE))
		{
			//fw_dbgf( D_TH_CK, "np_type[%d], Length[%d] \n", recv_packet->node.np_type, recv_packet->packet->length);
			fw_dbgf( D_TH_CK, "Recv np_type[%s], Length[%d] \n", Node_type_str(recv_packet->node.np_type), recv_packet->packet->length);
			//for(i=0; i < recv_packet->packet->length; i++) fw_dbg( D_TH_CK, "%02x ", (INT8U)recv_packet->packet->buf[i]);
			fw_dbghf( D_INFO, (BYTE*)&recv_packet->packet->buf[0], recv_packet->packet->length, 8, "" );
			fw_dbgf( D_TH_CK, "Recv Data End \n");
		}
		
//2016-07-21		g_AmpPtr[AmpInx].Index = AmpInx;	
		Ret = AMP_ProtocolCheck( recv_packet->packet->length, (INT8U* )&recv_packet->packet->buf[0], &g_AmpTempPtr[DtuType]);	//2016-07-21);		&g_AmpPtr[AmpInx]);
	
		if (Ret == TRUE)
		{
			if (DebugCheckFunc(DebugInx, DEBUG_2ND_RX_ENABLE))
			{
				fw_dbgf( D_COM_CK, VT_GREEN "DtuType[%d] AMP_ProtocolCheck[%d] src id[0x%x] MsgID id[0x%x]\n" VT_END,DtuType, Ret, g_AmpTempPtr[DtuType].AMPRecv.SrcID, g_AmpTempPtr[DtuType].AMPRecv.MsgID );
			}

			switch(g_AmpTempPtr[DtuType].AMPRecv.SrcID)
			{
				case PAU_IRO_W_L21_DST_ID:
					if (DtuType == DTU_SISO) RecvAmpInx = PAU_WLTE21_S_INX;
					else					 RecvAmpInx = PAU_WLTE21_M_INX;
				break;
				case PAU_IRO_CDMA_L08_DST_ID:
					if (DtuType == DTU_SISO) RecvAmpInx = PAU_2G_LTE08_S_INX;
					else					 RecvAmpInx = PAU_LTE08_M_INX;
				break;
				case PAU_IRO_L18_DST_ID:
					if (DtuType == DTU_SISO) RecvAmpInx = PAU_LTE18_S_INX;
					else					 RecvAmpInx = PAU_LTE18_M_INX;
				break;
				case PAU_IRO_L26_DST_ID:
					if (DtuType == DTU_SISO) RecvAmpInx = PAU_LTE26_S_INX;
					else					 RecvAmpInx = PAU_LTE26_M_INX;
				break;

				default:
					RecvAmpInx = PAU_IRO_ERROR_ID;
					if (DebugCheckFunc(DEBUG_3TH_AMP_ETC, DEBUG_2ND_RX_ENABLE)) fw_dbgf( D_TH_CK, VT_RED "DtuType[%d] Amp Recv SrcID Error[0x%x]\n" VT_END, DtuType, g_AmpTempPtr[DtuType].AMPRecv.SrcID);
					//return;
				break;
			}

			if (RecvAmpInx != PAU_IRO_ERROR_ID)
			{

				if (DebugCheckFunc(DebugInx, DEBUG_2ND_RX_ENABLE))
				{
					fw_dbg( D_TH_CK, VT_BLUE "DtuType[%d] SrcID][0x%x] RecvAmpInx[%d]\n" VT_END, DtuType, g_AmpTempPtr[DtuType].AMPRecv.SrcID, RecvAmpInx );
				}			
				g_AmpTempPtr[DtuType].RecvNodeType = recv_packet->node.np_type;
				//memcpy((INT8U *)&g_AmpPtr[RecvAmpInx], (INT8U *)&g_AmpTempPtr[DtuType], (sizeof(ST_AmpProtocolPtr)-10));		//10 = InitTimer~

				memcpy((INT8U *)&g_AmpPtr[RecvAmpInx].AMPRecv, (INT8U *)&g_AmpTempPtr[DtuType].AMPRecv,sizeof(ST_PAUFrame));
				g_AmpPtr[RecvAmpInx].RecvNodeType = recv_packet->node.np_type;
				
				g_AmpPtr[RecvAmpInx].rx_timer_check =g_AmpTempPtr[DtuType].rx_timer_check;


				if (AmpProtocolComCheck(&g_AmpPtr[RecvAmpInx]))
				{
					//DecPauSendCnt(AmpInx);
					PauLinkFailRst(RecvAmpInx, g_AmpPtr[RecvAmpInx].AMPRecv.SrcID);
				}

				if (DebugCheckFunc(DebugInx, DEBUG_2ND_RX_ENABLE))
				{
					fw_dbg( D_TH_CK, VT_MAGENTA "DtuType[%d] SrcID][0x%x] RecvAmpInx[%d]\n" VT_END, DtuType, g_AmpPtr[RecvAmpInx].AMPRecv.SrcID, RecvAmpInx );
				}	

				DecPauSendCnt(RecvAmpInx);

#ifdef NEVER
				g_AmpPtr[RecvAmpInx].stx_cnt = 0x00;
				g_AmpPtr[RecvAmpInx].recv_step = STX_CHECK;
				g_AmpPtr[RecvAmpInx].data_pos = 0x0000;				
#endif /* NEVER */
			}
			
			g_AmpTempPtr[DtuType].stx_cnt = 0x00;
			g_AmpTempPtr[DtuType].recv_step = STX_CHECK;
			g_AmpTempPtr[DtuType].data_pos = 0x0000;
			Ret = FALSE;	
		}
		else
		{
			if (DebugCheckFunc(DebugInx, DEBUG_2ND_RX_ENABLE))
			{
				fw_dbg( D_TH_CK, VT_RED "AMP[%d] MSG[%d] Recv Data Return %s : recv step %d \n" VT_END, AmpInx, g_AmpTempPtr[DtuType].AMPRecv.MsgID, (Ret==TRUE)? "TRUE":"FALSE", g_AmpTempPtr[DtuType].recv_step );
				fw_dbg( D_TH_CK, VT_RED "AMP[%d] MSG[%d] Recv Len = %d, CRC Check %d \n" VT_END, AmpInx, g_AmpTempPtr[DtuType].AMPRecv.MsgID, g_AmpTempPtr[DtuType].AMPRecv.SubLength, g_AmpTempPtr[DtuType].AMPRecv.CrcOK  );
			}
		}
		// Packet Free !!! Critical Operation !!! Mandatory

		Free_Packet( recv_packet );
	}
	else
	{
		// Packet Free !!! Critical Operation !!! Mandatory
		// fw_dbgf( D_INFO, "NODE_PACKET_SERIAL_ODU Return [%d] \n", nReturn);
		if( AMP_ProtocolRxTimeOutCheck( &g_AmpPtr[AmpInx], g_SysSts->AmpSts.RxTimeOutVal[AmpInx] ) == ERR_TIMEOUT )
		{
			DecPauSendCnt(AmpInx);
			g_SysSts->AmpSts.RxTimeOutVal[AmpInx] = RECV_TIME_OVER;

			if (DebugCheckFunc(DebugInx, DEBUG_2ND_RX_ENABLE))
			{
				//fw_dbgf( D_INFO, VT_GREEN "AMP[%d] Recv Time out... IsItPauSent[%d] \n" VT_END, AmpInx, g_SysSts->AmpSts.PauTx[AmpInx]);	//2021-02-22 2.1G	IsItPauSent(AmpInx));
				fw_dbgf( D_INFO, VT_RED "AMP[%d] Recv Time out...  \n" VT_END, AmpInx);
			}			

			//printf("AMP[%s] Recv Time out...  \n", Amp_str(AmpInx));
		}
		sys_sleep( 1 );
	}
}

INT8U AttBpNoCheck( void )
{
	INT8U Ret = FALSE;
	
	if ( (g_SysSts->SimStep >= SIM_AMP_COMM_CHK) && (g_SysSts->SimStep <= SIM_ENV_MEASURE_FAIL_AMP_RECOVERY) ) Ret = TRUE;
	if ( g_SysSts->SimStep == SIM_PATH_AUTO_SET) Ret = TRUE;
	if ( g_SysSts->SimStep == SIM_PATH_AUTO_CHK) Ret = TRUE;

	return Ret;
}

void AmpResetRspsSet(INT8U AmpInx)
{
	g_SysSts->AmpSts.Pau1stRecv[AmpInx] = FALSE;
	g_SysSts->AmpSts.Pau1stAttnRecv[AmpInx] = FALSE;

	PauResetInitSetVal(AmpInx, FALSE);	//2016-07-21	PauInitSetVal(AmpInx);
}

INT8U AmpProtocolComCheck(ST_AmpProtocolPtr * nPtr)
{
	INT8U Comm = crcERROR;

	INT16U AmpSendFrameCnt = 0;
	INT16U AmpTotalFrame = 0;
	INT8U  reComm = 0;
	INT16U tmpFrame = 0;
	INT8U  AmpIndex = 0;
	INT8U SendTableData[70];	//2018-05-29 2018 PNCR	//2018-01-19
	INT8U i = 0;				//2018-05-29 2018 PNCR	//2018-01-19

	ST_PAUFrame * Recv = &nPtr->AMPRecv ;

	//INT8U SendTableData[30];
	//unsigned char (*DataAckTx)(INT8U ,INT8U ,INT8U ,INT8U *, INT16U , INT8U , __ProtocolPtr *) = ProDataAckTx;
/////////////////////////////////////////////////////////////////
////
	Comm = AMP_WhatRxComm(Recv);

	
	if (DebugCheckFunc(DEBUG_3TH_AMP_ETC, DEBUG_2ND_RX_ENABLE))fw_dbgf( D_ERR, VT_YELLOW "Index[%d] Comm[0x%x]\n" VT_END, nPtr->Index, Comm);
	//
	
	switch(Recv->SrcID)
	{
		case PAU_IRO_CDMA_L08_DST_ID:
		case PAU_IRO_W_L21_DST_ID:
		case PAU_IRO_L18_DST_ID:
		case PAU_IRO_L26_DST_ID:
			//SrcID OK
		break;
		
		default:
			if (DebugCheckFunc(DEBUG_3TH_AMP_ETC, DEBUG_2ND_RX_ENABLE))fw_dbgf( D_ERR, "Recv Src ID Error[%d]\n", Recv->SrcID);
			return FALSE;
		break;
	}

 	switch(Comm) 
	{
		case Amp0EnableRSPS:
		case Amp0DisableRSPS:
		case AmpStatusRSPS:
		case AmpThresholdCtrlRSPS:	
		case AmpControlRSPS:	
#if 0
			fw_dbg( D_INFO, "\n");
			fw_dbg( D_ERR,  "AMPRecv->SrcID : %d ,  comm : %x\n", Recv->SrcID, Comm);
			fw_dbg( D_INFO, "\n");
#endif

			if (PAUDataCopy(nPtr)) g_SysSts->AmpSts.Pau1stRecv[nPtr->Index] = TRUE;		

			if (g_SysSts->AmpSts.MdlCtrlFlag[nPtr->Index] == TRUE) g_SysSts->AmpSts.MdlCtrlFlag[nPtr->Index] = FALSE;
		break;

		case AmpInformStsRSPS:
		case AmpInformCtrlRSPS:
			if (Comm == AmpInformCtrlRSPS) g_SysSts->AmpSts.InventoryCtrlFlag[nPtr->Index] = FALSE;
			if (PAUInfoDataCopy(nPtr)) 	g_SysSts->AmpSts.Pau1stRecv[nPtr->Index] = TRUE;
		break;	

		case AmpResetRSPS:

			sys_sleep(500);
			g_SysSts->AmpSts.Pau1stRecv[nPtr->Index] = FALSE;

			PauResetInitSetVal(nPtr->Index, FALSE);	//2016-08-23	TRUE);
			g_SysSts->AmpSts.AttInitCtrlChk[nPtr->Index] = TRUE;		//2018-11-05 WaveAmp issue Att Amp Reset Att compare Ctrl
			///TimerRegist(TimerEsc, Time1Sec*5L);
		break;	


	
/*
		
		case AmpInformCtrlRSPS:
		{
			//fw_dbg( D_INFO, "AMP Recv DN Comm %x\n", Comm );
			INT8U reComm = 0;
#if 0
			INT8U * module_id = NULL;

			module_id = SetModuleId(NULL);
			fw_dbg( D_INFO, " module id [%02x], module id [%02x], module id [%02x] \n", module_id[0], module_id[1], module_id[2] );
#endif
			
			reComm = ModuleInformSetQue;//AMPRecv->Command + 0x70;
			de_CONV_PAU_ProDataAckTx( AMPRecv, reComm, SetDirection_InventorySet(NULL) );
		}
		break;	
*/
		
#if 0
		case AmpDownloadCMD:
		case AmpDownloadCMDConfirm:
		case AmpDownLoadData:	
		case AmpDownLoadDataConfirm:
		{
			//fw_dbg( D_INFO, "AMP Recv DN Comm %x\n", Comm );
			INT8U reComm = 0;
			
			reComm = Recv->Command + 0x70; ;
			de_CONV_PAU_ProDataAckTx( &nPtr->AMPRecv, reComm, SetDirection(DIRECTION_DOWNLOAD, 0, TRUE));
			
			if( Comm == AmpDownLoadDataConfirm )
			{
				//INT8U AmpIndex = 0;
				//AmpIndex = nPtr->AMPRecv.SrcID;
				
				//g_AgentVal->set_AmpResetTimer(g_AgentVal, get_tickcount(), AmpIndex);
				//g_AgentVal->AMP_Com[AmpIndex].set_Recv1st(&g_AgentVal->AMP_Com[AmpIndex], FALSE);
				//g_AgentVal->set_AmpInitSetFlag(g_AgentVal, TRUE, AmpIndex);
				g_SysSts->AmpSts.Pau1stRecv[nPtr->Index] = FALSE;
				g_SysSts->AmpSts.Pau1stAttnRecv[nPtr->Index] = FALSE;

				PauInitSetVal(nPtr->Index);

				
				//fw_dbg( D_INFO, "AMP %d Completed to Download\n", AmpIndex);
			}
		}
		break;	
#endif

		 	//2014-02-21 Self Download Test

		//2015-10-30
		case AmpFwUpdateQue:
			g_SysSts->FwApplyNackVal[nPtr->Index] = Recv->Data[0];
			g_SysSts->FwApplyFlag[nPtr->Index] = TRUE;

			if (g_SysSts->FwApplyNackVal[nPtr->Index] == ACK)
			{
				g_SysSts->FwUpdateSts.AmpApplyTimeSec[nPtr->Index] = (g_SysSts->FwUpdateSts.TimeRecvVal * 60) + 10;		//60 : 1Min, 10 : 10Sec
				g_SysSts->FwUpdateSts.AmpApplyFlag[nPtr->Index] = TRUE;
			}
			else
			{
				g_SysSts->FwUpdateSts.AmpApplyFlag[nPtr->Index] = FALSE;
				g_SysSts->FwUpdateSts.AmpApplyTimeSec[nPtr->Index] = 0xFF;
			}


			//AmpResetRspsSet(nPtr->Index);
			if (DebugCheckFunc(nPtr->RecvNodeType, DEBUG_2ND_RX_ENABLE))
			{
				fw_dbgf( D_ERR, VT_GREEN "Amp FwApplyNackVal[%d] = [%d]\n" VT_END, nPtr->Index, g_SysSts->FwApplyNackVal[nPtr->Index]);
				fw_dbgf( D_ERR, VT_GREEN "Amp FwApplyFlag[%d] = [%d]\n" VT_END, nPtr->Index, g_SysSts->FwApplyFlag[nPtr->Index]);
			}
			
		break;

		case AmpDownloadCMD_UpdateTime:	
		case AmpDownloadCMD:
		{
			if (DebugCheckFunc(nPtr->RecvNodeType, DEBUG_2ND_RX_ENABLE)) fw_dbgf( D_ERR, VT_GREEN "AmpDownloadCMD DownloadStateRO[%d]\n" VT_END, nPtr->Index, g_IRoSts->DownloadStateRO);
/*
			if (//(g_IRoSts->DownloadStateRO != C_DL_STATE_6) && 
				//(g_IRoSts->DownloadStateRO != C_DL_STATE_16) && 
				(g_IRoSts->DownloadStateRO != C_DL_STATE_10) && 
				(g_IRoSts->DownloadStateRO != C_DL_STATE_20) &&
				(g_SysSts->DLSts.RCUZIP_Download != TRUE))
*/
			if (g_SysSts->DLSts.RCUZIP_Download[nPtr->Index] != TRUE)
			{
				//2015-10-30	///reComm = Recv->Command + 0x70; 

				if (Comm == AmpDownloadCMD_UpdateTime)
				{
					if (nPtr->AMPRecv.Data[0] == 0x00)	
					{
						g_SysSts->AmpSts.FwApplyCmdRecvFlag[nPtr->Index] = TRUE;
					}
					else	//Auto Reset
					{
						g_SysSts->AmpSts.FwApplyCmdRecvFlag[nPtr->Index] = FALSE;
					}
				}
				else
				{
					g_SysSts->AmpSts.FwApplyCmdRecvFlag[nPtr->Index] = FALSE;
				}

				
				reComm = AmpDlCmdToWrcsDlCmd(Recv->Command); 
				de_CONV_PAU_ProDataAckTx( &nPtr->AMPRecv, reComm, SetDirection(DIRECTION_DOWNLOAD, 0, TRUE));
			}
			else //C_DL
			{
				g_SysSts->AmpSts.FwApplyCmdRecvFlag[nPtr->Index] = FALSE;
				if (Recv->Data[0] == ACK)
				{
					g_Self_DL_Sts[nPtr->Index].SelfErrCnt = 0;
					
					if (g_Self_DL_Sts[nPtr->Index].SelfStep == SELF_DL_CMD2_SEND)
					{
						g_Self_DL_Sts[nPtr->Index].SelfStep = SELF_DL_DATA_SEND;
					}
					else
					{
						g_Self_DL_Sts[nPtr->Index].SelfStep = SELF_DL_CMD1_CONFIRM_SEND;
					}
					//g_Self_DL_Sts[nPtr->Index].SetTime = Time1mSec;				
					TimerRegist((TimerAmpWLte21_S_SelfDownload + nPtr->Index), Time1mSec); 
					//USART1Printf("Recv AmpDownloadCMD [%d]\n",AmpImageSelfStep);
					if (DebugCheckFunc(nPtr->RecvNodeType, DEBUG_2ND_RX_ENABLE)) fw_dbgf( D_ERR, VT_GREEN "AmpDownloadCMD AmpType[%d] SelfStep[%d] \n" VT_END, nPtr->Index, g_Self_DL_Sts[nPtr->Index].SelfStep);
				}
			}
		}
		break;		
		
		case AmpDownloadCMDConfirm:
		{
			if (DebugCheckFunc(nPtr->RecvNodeType, DEBUG_2ND_RX_ENABLE)) fw_dbgf( D_ERR, VT_GREEN "AmpDownloadCMDConfirm DownloadStateRO[%d]\n" VT_END, nPtr->Index, g_IRoSts->DownloadStateRO);
/*
			if (//(g_IRoSts->DownloadStateRO != C_DL_STATE_6) && 
				//(g_IRoSts->DownloadStateRO != C_DL_STATE_16) && 
				(g_IRoSts->DownloadStateRO != C_DL_STATE_10) && 
				(g_IRoSts->DownloadStateRO != C_DL_STATE_20) &&
				(g_SysSts->DLSts.RCUZIP_Download != TRUE))
*/
			if (g_SysSts->DLSts.RCUZIP_Download[nPtr->Index] != TRUE)
			{
				//2015-10-30	reComm = Recv->Command + 0x70;
				reComm = AmpDlCmdToWrcsDlCmd(Recv->Command); 

				de_CONV_PAU_ProDataAckTx( &nPtr->AMPRecv, reComm, SetDirection(DIRECTION_DOWNLOAD, 0, TRUE));
			}
			else //C_DL
			{
				if (Recv->Data[0] == ACK)
				{
					g_Self_DL_Sts[nPtr->Index].SelfErrCnt = 0;
					g_Self_DL_Sts[nPtr->Index].SelfStep =  SELF_DL_CMD2_SEND;
					//g_Self_DL_Sts[nPtr->Index].SetTime = Time1mSec;				
					TimerRegist((TimerAmpWLte21_S_SelfDownload + nPtr->Index), Time1mSec); 
					if (DebugCheckFunc(nPtr->RecvNodeType, DEBUG_2ND_RX_ENABLE)) fw_dbgf( D_ERR, VT_GREEN "AmpDownloadCMDConfirm AmpType[%d] SelfStep[%d] \n" VT_END, nPtr->Index, g_Self_DL_Sts[nPtr->Index].SelfStep);
				}	
			}
		}
		break;

		case AmpDownLoadData:	
		{
			if (DebugCheckFunc(nPtr->RecvNodeType, DEBUG_2ND_RX_ENABLE)) fw_dbgf( D_ERR, VT_GREEN "AmpDownLoadData DownloadStateRO[%d]\n" VT_END, nPtr->Index, g_IRoSts->DownloadStateRO);
/*			if (//(g_IRoSts->DownloadStateRO != C_DL_STATE_6) && 
				//(g_IRoSts->DownloadStateRO != C_DL_STATE_16) && 
				(g_IRoSts->DownloadStateRO != C_DL_STATE_10) && 
				(g_IRoSts->DownloadStateRO != C_DL_STATE_20) &&
				(g_SysSts->DLSts.RCUZIP_Download != TRUE))
 */
			if (g_SysSts->DLSts.RCUZIP_Download[nPtr->Index] != TRUE)
			{
				//2015-10-30reComm = Recv->Command + 0x70;
				reComm = AmpDlCmdToWrcsDlCmd(Recv->Command); 

				de_CONV_PAU_ProDataAckTx( &nPtr->AMPRecv, reComm, SetDirection(DIRECTION_DOWNLOAD, 0, TRUE));
			}
			else //C_DL
			{
				//INT16U tmpFrame = 0;
				
				tmpFrame  = Recv->Data[1] << 8;
				tmpFrame |= Recv->Data[2] << 0;
					
				if(Recv->Data[0] == ACK)
				{
					if ((tmpFrame !=0) && (tmpFrame !=0xFFFF))
					{
						g_Self_DL_Sts[nPtr->Index].SendFrameCnt = tmpFrame;
					}

					g_Self_DL_Sts[nPtr->Index].SelfErrCnt = 0;
					
					AmpSendFrameCnt = g_Self_DL_Sts[nPtr->Index].SendFrameCnt;
					AmpSendFrameCnt++;
					g_Self_DL_Sts[nPtr->Index].SendFrameCnt = AmpSendFrameCnt;
					
					AmpTotalFrame = g_Self_DL_Sts[nPtr->Index].TotalFrame;
					
					if (AmpTotalFrame == AmpSendFrameCnt)
					{
						g_Self_DL_Sts[nPtr->Index].SelfStep = SELF_DL_DATA_CONFIRM_SEND;
					}
					else
					{
						g_Self_DL_Sts[nPtr->Index].SelfStep = SELF_DL_DATA_SEND;
					}				
					//g_Self_DL_Sts[nPtr->Index].SetTime = Time1mSec;		
					TimerRegist((TimerAmpWLte21_S_SelfDownload + nPtr->Index), Time1mSec); 
					if (DebugCheckFunc(nPtr->RecvNodeType, DEBUG_2ND_RX_ENABLE)) fw_dbgf( D_ERR, VT_GREEN "AmpDownLoadData tmpFrame[%d] AmpType[%d] SelfStep[%d] \n" VT_END, tmpFrame, nPtr->Index, g_Self_DL_Sts[nPtr->Index].SelfStep);
				}
				else
				{
					if ((tmpFrame !=0)  && (tmpFrame !=0xFFFF))
					{
						g_Self_DL_Sts[nPtr->Index].SendFrameCnt = tmpFrame;
					}

					AmpSendFrameCnt = g_Self_DL_Sts[nPtr->Index].SendFrameCnt;
					AmpSendFrameCnt++;
					g_Self_DL_Sts[nPtr->Index].SendFrameCnt = AmpSendFrameCnt;
					
					AmpTotalFrame = g_Self_DL_Sts[nPtr->Index].TotalFrame;
					
					if (AmpTotalFrame == AmpSendFrameCnt)
					{
						g_Self_DL_Sts[nPtr->Index].SelfStep = SELF_DL_DATA_CONFIRM_SEND;
					}
					else
					{
						g_Self_DL_Sts[nPtr->Index].SelfStep = SELF_DL_DATA_SEND;
					}					
					//g_Self_DL_Sts[nPtr->Index].SetTime = Time1mSec;	
					TimerRegist((TimerAmpWLte21_S_SelfDownload + nPtr->Index), Time1mSec); 
					if (DebugCheckFunc(nPtr->RecvNodeType, DEBUG_2ND_RX_ENABLE)) fw_dbgf( D_ERR, VT_RED "AmpDownLoadData AmpType[%d] tmpFrame[%d] \n" VT_END, nPtr->Index, tmpFrame);
				}
			}
		}
		break;

		case AmpDownLoadDataConfirm:
		{
			if (DebugCheckFunc(nPtr->RecvNodeType, DEBUG_2ND_RX_ENABLE)) fw_dbgf( D_ERR, VT_GREEN "AmpDownLoadDataConfirm DownloadStateRO[%d]\n" VT_END, nPtr->Index, g_IRoSts->DownloadStateRO);

/*
			if (//(g_IRoSts->DownloadStateRO != C_DL_STATE_6) && 
				//(g_IRoSts->DownloadStateRO != C_DL_STATE_16) && 
				(g_IRoSts->DownloadStateRO != C_DL_STATE_10) && 
				(g_IRoSts->DownloadStateRO != C_DL_STATE_20) &&
				(g_SysSts->DLSts.RCUZIP_Download != TRUE))
 */
			if (g_SysSts->DLSts.RCUZIP_Download[nPtr->Index] != TRUE)
			{
				//2015-10-30	reComm = Recv->Command + 0x70;
				reComm = AmpDlCmdToWrcsDlCmd(Recv->Command); 
				de_CONV_PAU_ProDataAckTx( &nPtr->AMPRecv, reComm, SetDirection(DIRECTION_DOWNLOAD, 0, TRUE));

				if( Comm == AmpDownLoadDataConfirm )
				{
					//INT8U AmpIndex = 0;
					//AmpIndex = nPtr->AMPRecv.SrcID;
					
					//g_AgentVal->set_AmpResetTimer(g_AgentVal, get_tickcount(), AmpIndex);
					//g_AgentVal->AMP_Com[AmpIndex].set_Recv1st(&g_AgentVal->AMP_Com[AmpIndex], FALSE);
					//g_AgentVal->set_AmpInitSetFlag(g_AgentVal, TRUE, AmpIndex);
					//2015-11-05
					if (g_SysSts->AmpSts.FwApplyCmdRecvFlag[nPtr->Index] != TRUE)
					{
						sys_sleep(2000);
						AmpResetRspsSet(nPtr->Index);
						g_SysSts->AmpSts.AttInitCtrlChk[nPtr->Index] = TRUE;	//2018-11-05 WaveAmp issue Att	//Amp Reset Att compare Ctrl
					}
					
/*
					g_SysSts->AmpSts.Pau1stRecv[nPtr->Index] = FALSE;
					g_SysSts->AmpSts.Pau1stAttnRecv[nPtr->Index] = FALSE;

					PauResetInitSetVal(nPtr->Index, FALSE);	//2016-07-21	PauInitSetVal();
 */

					WRCS_DownLoadGiveupTimerRst();	//2015-10-14
					//fw_dbg( D_INFO, "AMP %d Completed to Download\n", AmpIndex);
				}				
			}
			else //C_DL
			{
				//INT8U AmpIndex = 0;
				
				if(Recv->Data[0] == ACK)
				{
					//USART1Printf("Recv AmpDownLoadDataConfirm [%d]\n",AmpImageSelfStep);

					g_Self_DL_Sts[nPtr->Index].SelfErrCnt = 0;
					g_Self_DL_Sts[nPtr->Index].SelfStep = SELF_DL_COMPLETE;
					g_Self_DL_Sts[nPtr->Index].SendFrameCnt = 0;

					//2016-11-16	sys_sleep(2000);	
					//2016-11-16	g_SysSts->AmpSts.Pau1stRecv[nPtr->Index] = FALSE;
					//2016-11-16	g_SysSts->AmpSts.Pau1stAttnRecv[nPtr->Index] = FALSE;
	
					//2016-11-16	PauResetInitSetVal(nPtr->Index, FALSE);	//2016-07-21	PauInitSetVal();
					WRCS_DownLoadGiveupTimerRst();	//2015-10-14
#if 0
					AmpIndex = AMPRecv->SrcID;
					
					g_AgentVal->set_AmpResetTimer(g_AgentVal, get_tickcount(), AmpIndex);
					g_AgentVal->AMP_Com[AmpIndex].set_Recv1st(&g_AgentVal->AMP_Com[AmpIndex], FALSE);
					g_AgentVal->set_AmpInitSetFlag(g_AgentVal, TRUE, AmpIndex);

					g_Self_DL_Sts[AmpType].set_SetTime(&g_Self_DL_Sts[AmpType], Time1mSec);				
#endif
					if (DebugCheckFunc(nPtr->RecvNodeType, DEBUG_2ND_RX_ENABLE)) fw_dbgf( D_INFO, VT_RED"AMP %d Completed to Download\n" VT_END, AmpIndex);

					
				}
				else
				{
					if (DebugCheckFunc(nPtr->RecvNodeType, DEBUG_2ND_RX_ENABLE)) fw_dbgf( D_INFO, VT_RED"AMP %d NACK to Download\n" VT_END, AmpIndex);
				}
			}
		}	
		
		break;	
	 //2018-05-29 2018 PNCR	//2018-01-19
		case AmpAttnStsRSPS	:
		case AmpAttnCtrlRSPS:
		{
			g_SysSts->AmpSts.Pau1stRecv[nPtr->Index] = TRUE;		
			Recv->Data[0] = g_SysSts->TableIndex;

			//TableDataChange(63, (INT8U *)Recv->Data, (INT8U *)SendTableData);		//63 = 31.5dB
			//TableDataChange(0, (INT8U *)rBodyFrame->SubData, (INT8U *)SendTableData);		//0 = 0dB Start
			memcpy(SendTableData, (INT8U *)&Recv->Data[0], 67);		//Index + 0~31.5dB = 65, total Num, Start Value
			

			for ( i = 0; i < 4; i++) g_GuiPtr[NP_SERIAL_GUI].ip[i] = g_SysSts->SetDirect_TalbeIp[i];
			g_GuiPtr[NP_SERIAL_GUI].WRCSSend.BodyFrame[0].RCode.Data = g_SysSts->SetDirect_TalbeRcode;
			GenBodyFrame(g_SysSts->TableSubID0, g_SysSts->TableSubID1, g_SysSts->TableSubID2, 
							(INT8U *)SendTableData, Recv->SubLength - 3, g_SysSts->TableComm, &g_GuiPtr[NP_SERIAL_GUI], 0, SetDirection(DIRECTION_TABLE, 0, TRUE));
			g_GuiPtr[NP_SERIAL_GUI].WRCSSend.debug_st = ON;
			WRCS_ProDataAckTx(&g_GuiPtr[NP_SERIAL_GUI]);
		}
		break;

		case crcERROR:
			return FALSE;
		//break;	

		
	}


	return TRUE;
}


void de_CONV_PAU_ProDataAckTx(ST_PAUFrame * Recv, INT8U com, INT8U send_node_index )
{

	if (DebugCheckFunc(send_node_index, DEBUG_2ND_TX_ENABLE)) fw_dbgf( D_INFO, "[PAU] to [node index %d] start \n", send_node_index);
	//INT8U * module_id = NULL;
	INT16U i = 0;

//	module_id = SetModuleId(NULL);
			
#if 0
	fw_dbg( D_INFO, "[%s]");
	fw_dbg( D_INFO, " module id [%02x], module id [%02x], module id [%02x] \n", module_id[0], module_id[1], module_id[2] );
#endif

//	if(NULL == module_id)	return ;

	//ST_WRCSFrame send = g_GuiPtr[PAU_WLTE21_S_INDEX].WRCSSend;


	
	ST_WRCSFrame * Send = &g_GuiPtr[NP_SERIAL_GUI].WRCSSend;
	
    ST_BodyFrame *rBody = &Send->BodyFrame[0];


//	memcpy( rBody->SubID, setSubId(NULL), 3 );
	//fw_dbgf( D_INFO, "temp_sub_id[0x%X][0x%X][0x%X]\n", temp_sub_id[0], temp_sub_id[1], temp_sub_id[2]);

	rBody->SubID[0] = g_SysSts->DnSubID0;
	rBody->SubID[1] = g_SysSts->DnSubID1;
	rBody->SubID[2] = g_SysSts->DnSubID2;

	
	rBody->Command = com;
	rBody->SubLength = Recv->SubLength;
	rBody->RCode.Data = RCODE_MiBOS;

	RcodeSetFunc(g_SysSts->SetDirect_DownLoadRcode, 0, RESET, &g_GuiPtr[NP_SERIAL_GUI]);		// Recv Rsps

	Wordto2Byte( rBody->SubLen, rBody->SubLength );

	//memcpy( &rBody->SubData[0], module_id, 3 );

	rBody->SubData[0] = g_SysSts->MdlDNSubID[0];
	rBody->SubData[1] = g_SysSts->MdlDNSubID[1];
	rBody->SubData[2] = g_SysSts->MdlDNSubID[2];


	for( i=0; i<rBody->SubLength-3; i++ )	rBody->SubData[3+i] = Recv->Data[i];

	//memcpy( &rBody->SubData[3], &Recv->Data[0], rBody->SubLength-3 );

	///////////// CRC //
	{
		rBody->Crc = Crc16Calc ((INT8U *)rBody->SubID, 7 + rBody->SubLength, 0x0000);///NULL);
		rBody->SubData[3+i++] = (INT8U)(rBody->Crc >> 8);
		rBody->SubData[3+i++] = (INT8U)(rBody->Crc		);
	}
	rBody->SubData[3+i++] = ETX;

	g_GuiPtr[NP_SERIAL_GUI].SendNodeType = send_node_index;//NP_UNKNOWN_UDP;//send_node_index;	

#if 0
	g_GuiPtr[NP_GUI].ip[0] = 192;
	g_GuiPtr[NP_GUI].ip[1] = 168;
	g_GuiPtr[NP_GUI].ip[2] = 0;
	g_GuiPtr[NP_GUI].ip[3] = 50;
#endif

	
	if (DebugCheckFunc( send_node_index, DEBUG_2ND_TX_ENABLE)) fw_dbgf( D_INFO, "[PAU] to [node index %d] start \n", g_GuiPtr[NP_SERIAL_GUI].SendNodeType);
	g_GuiPtr[NP_SERIAL_GUI].WRCSSend.debug_st = ON;

	//if (g_GuiPtr[NP_GUI].SendNodeType < NP_MAX)
	{
		for ( i = 0; i < 4; i++) g_GuiPtr[NP_SERIAL_GUI].ip[i] = g_SysSts->SetDirect_DownLoadIp[i];//g_NodeMappingTable[g_GuiPtr[NP_SERIAL_GUI].SendNodeType].ip[i];
	}


	//if (DebugCheckFunc(send_node_index, DEBUG_2ND_TX_ENABLE)) 
	g_GuiPtr[NP_SERIAL_GUI].WRCSSend.debug_st = ON;
//	RcodeSetFunc(g_SysSts->SetDirect_DownLoadRcode, 0, RESET, &g_GuiPtr[NP_SERIAL_GUI]);		// Recv Rsps
	WRCS_ProDataAckTx( &g_GuiPtr[NP_SERIAL_GUI] );
	//g_GuiPtr[NP_GUI].WRCSSend.debug_st = OFF;
	
}

INT32U IsItPauSent(INT8U AmpIndex)
{
	//if (AmpIndex >= PAU_TOTAL_INX_MAX) return;
	INT32U Ret = 0;	//2021-02-22 2.1G

	Ret = g_SysSts->AmpSts.PauTx[AmpIndex];		//2021-02-22 2.1G

	//2021-02-22 2.1G
	if (++g_SysSts->AmpSts.PauTx[AmpIndex] >= 15)		// 15 = PAU_SEND_POLL_TIME * 15 = 4.5Sec
	{
		if (DebugCheckFunc((DEBUG_3TH_AMP_ETC), DEBUG_2ND_TX_ENABLE)) fw_dbgf( D_POLL, VT_RED "Index[%d], PauTx[%d] over Clear \n" VT_END, AmpIndex, g_SysSts->AmpSts.PauTx[AmpIndex] );
		DecPauSendCnt(AmpIndex);
	}
	
	return Ret;	//2021-02-22 2.1G	g_SysSts->AmpSts.PauTx[AmpIndex];
}

void IncPauSendCnt(INT8U AmpIndex)
{
	if (AmpIndex >= PAU_TOTAL_INX_MAX) return;
	g_SysSts->AmpSts.PauTx[AmpIndex] = SET;//g_SysSts->AmpSts.PauTx[AmpIndex] + 1;

	g_AmpPtr[AmpIndex].rx_timer = get_tickcount();
	g_AmpPtr[AmpIndex].rx_timer_check = SET;
}

void DecPauSendCnt(INT8U AmpIndex)
{
	if (AmpIndex >= PAU_TOTAL_INX_MAX) return;
	//if(g_SysSts->AmpSts.PauTx[AmpIndex] > 0)
	//{
		g_SysSts->AmpSts.PauTx[AmpIndex] = RESET;//g_SysSts->AmpSts.PauTx[AmpIndex] - 1;
	//}
}




INT8U PauCtrlSendCheck(ST_AmpProtocolPtr * nPtr)
{
	INT8U i = 0;
	INT8U NullData = 0;
	INT8U DebugInx = NP_AMP_SISO;

	//return FALSE;	//test

	switch(nPtr->Index)
	{
		case PAU_WLTE21_S_INX:
		case PAU_2G_LTE08_S_INX:
		case PAU_LTE18_S_INX:
		case PAU_LTE26_S_INX:
			DebugInx = DEBUG_3TH_AMP_SISO;
		break;
		case PAU_WLTE21_M_INX:
		case PAU_LTE08_M_INX:
		case PAU_LTE18_M_INX:
		case PAU_LTE26_M_INX:
			DebugInx = DEBUG_3TH_AMP_MIMO;
		break;

		default:
			if (DebugCheckFunc(DEBUG_3TH_AMP_ETC, DEBUG_2ND_TX_ENABLE)) fw_dbgf( D_TH_CK, VT_RED "Amp AmpInx Error\n" VT_END, nPtr->Index);
			return FALSE;
		break;
	}

	if (g_SysSts->OduSts.QroInitIdSetSetp != QRO_ID_INIT_SET_END)		//ID 설정 완료 후 제어 
	{
			if (DebugCheckFunc(DEBUG_3TH_AMP_ETC, DEBUG_2ND_TX_ENABLE)) fw_dbgf( D_TH_CK, VT_RED "QroInitIdSetSetp [%d]\n" VT_END, g_SysSts->OduSts.QroInitIdSetSetp);
		return FALSE;
	}


	
	if(g_PauCtrl[nPtr->Index].Amp_Ctrl.Flag.AmpReset)
	{
		g_PauCtrl[nPtr->Index].Amp_Ctrl.Flag.AmpReset = RESET;
		if (DebugCheckFunc(DebugInx, DEBUG_2ND_TX_ENABLE)) nPtr->AMPSend.debug_st = ON;
		AMP_ProDataAckTx(nPtr->Index, 0, &NullData , 0, AmpResetRQST, nPtr);
		//2016-09-06	nPtr->AMPSend.debug_st = OFF;
#ifdef NEVER 	//2016-07-21 HW Reset Pin DTU
		//AMP HW Reset
		sys_sleep(1000);
		ExpioBitRst(ResetPin);		// Off
		sys_sleep(700L);
		ExpioBitSet(ResetPin);		// ON
#endif /* NEVER */

		sys_sleep(1000);
		if(g_SysSts->AmpSts.PauLinkFailCnt[nPtr->Index] >= 20) 	AmpResetInitSet(nPtr->Index, FALSE);		//Link Fail Ctrl
		else 													AmpResetInitSet(nPtr->Index, TRUE);			//User
		g_SysSts->AmpSts.AttInitCtrlChk[nPtr->Index] = TRUE;	//2018-11-05 WaveAmp issue Att	//Amp Reset Att compare Ctrl
		DecPauSendCnt(nPtr->Index);

		if (DebugCheckFunc(DEBUG_3TH_AMP_ETC, DEBUG_2ND_TX_ENABLE)) fw_dbgf( D_TH_CK, VT_BLUE "Amp[%d] Reset\n" VT_END, nPtr->Index);
		return TRUE;
	}

	
	if (g_SysSts->AmpSts.PauLinkFailCnt[nPtr->Index] > PAU_LINK_FAIL_CNT) 
	{
		if (DebugCheckFunc(DebugInx, DEBUG_2ND_TX_ENABLE)) fw_dbgf( D_TH_CK, VT_RED "PauLinkFailCnt[%d] = [%d]\n" VT_END, nPtr->Index, g_SysSts->AmpSts.PauLinkFailCnt[nPtr->Index]);
		return FALSE;
	}
	
//	if (PauInsert != _Insert) return FALSE;
	if (g_SysSts->AmpSts.Pau1stRecv[nPtr->Index] != TRUE)
	{
		if (DebugCheckFunc(DebugInx, DEBUG_2ND_TX_ENABLE)) fw_dbgf( D_TH_CK, VT_RED "Pau1stRecv[%d] = [%d]\n" VT_END, nPtr->Index, g_SysSts->AmpSts.Pau1stRecv[nPtr->Index]);
		return FALSE;
	}

	//2015-11-05 FW Apply
	if(g_PauCtrl[nPtr->Index].Amp_FwApply.Flag.FwApply)
	{
		g_PauCtrl[nPtr->Index].Amp_FwApply.Flag.FwApply = RESET;

		if (DebugCheckFunc(DebugInx, DEBUG_2ND_TX_ENABLE)) nPtr->AMPSend.debug_st = ON;
		AMP_ProDataAckTx(nPtr->Index, 0, (INT8U *)&g_PauCtrl[nPtr->Index].Amp_FwApply.FwApply[0] , 2, AmpFwUpdateQue, nPtr);
	
		if (DebugCheckFunc(DEBUG_3TH_AMP_ETC, DEBUG_2ND_TX_ENABLE)) fw_dbgf( D_TH_CK, VT_BLUE "Amp[%d] Amp_FwApply\n" VT_END, nPtr->Index);
		return TRUE;
	}


	//Amp_Ctrl
	//if (nPtr->Index == PAU_WLTE21_S_INX)
	//	fw_dbgf( D_TH_CK, VT_BLUE "inx[%d] FwdAmpOnOff[%d] Flag[%d]\n"VT_END, nPtr->Index, g_PauCtrl[nPtr->Index].Amp_Ctrl.FwdAmpOnOff, g_PauCtrl[nPtr->Index].Amp_Ctrl.Flag.FwdAmpOnOff);
	if(g_PauCtrl[nPtr->Index].Amp_Ctrl.Flag.FwdAmpOnOff)
	{
		//USART1Printf("Ctrl\n");
		Agent_Lock();
		g_PauCtrl[nPtr->Index].Amp_Ctrl.Flag.FwdAmpOnOff = RESET;
		Agent_Unlock();
		if(g_PauCtrl[nPtr->Index].Amp_Ctrl.FwdAmpOnOff == ENABLE)
		{
			//if (DebugCheckFunc(DebugInx, DEBUG_2ND_TX_ENABLE)) 
			nPtr->AMPSend.debug_st = ON;
			//AMP_ProDataAckTx(PAU_DstID, 0, &NullData , 0, Amp0EnableRQST, nPtr);
			AMP_ProDataAckTx(nPtr->Index, 0, &NullData , 0, Amp0EnableRQST, nPtr);

			//ExpioBitRst(CDMA_PAU_EN + nPtr->Index); // On	
			//if (DebugCheckFunc(DebugInx, DEBUG_2ND_TX_ENABLE)) 
			fw_dbgf( D_TH_CK, VT_BLUE "Amp[%d] Enable\n" VT_END, nPtr->Index);
		}	
		else
		{
			//if (DebugCheckFunc(DebugInx, DEBUG_2ND_TX_ENABLE)) 
			nPtr->AMPSend.debug_st = ON;
			//AMP_ProDataAckTx(PAU_DstID, 0, &NullData , 0, Amp0DisableRQST, nPtr);
			AMP_ProDataAckTx(nPtr->Index, 0, &NullData , 0, Amp0DisableRQST, nPtr);
			//ExpioBitSet(CDMA_PAU_EN + nPtr->Index); // Off	

			//if (DebugCheckFunc(DebugInx, DEBUG_2ND_TX_ENABLE)) 
			fw_dbgf( D_TH_CK, VT_BLUE "Amp[%d] Disable\n" VT_END, nPtr->Index);
		}	

		
		//USART1Printf("FwdAmpOnOff Ctrl[%d]\n",nPtr->Index);
		return TRUE;
	}

	//Invertory Control
	if(g_PauCtrl[nPtr->Index].Amp_Ctrl.Flag.InventoryData)
	{
		Agent_Lock();
		g_PauCtrl[nPtr->Index].Amp_Ctrl.Flag.InventoryData = RESET;
		Agent_Unlock();

		if (DebugCheckFunc(DebugInx, DEBUG_2ND_TX_ENABLE)) nPtr->AMPSend.debug_st = ON;
		//AMP_ProDataAckTx(PAU_DstID, 0, (INT8U *)&g_PauCtrl[nPtr->Index].Amp_Ctrl.InventoryData, sizeof(ST_ModuleInformCtrl), AmpInformCtrlRQST, nPtr);
		AMP_ProDataAckTx(nPtr->Index, 0, (INT8U *)&g_PauCtrl[nPtr->Index].Amp_Ctrl.InventoryData, sizeof(ST_ModuleInformCtrl), AmpInformCtrlRQST, nPtr);
		if (DebugCheckFunc(DebugInx, DEBUG_2ND_TX_ENABLE)) fw_dbgf( D_TH_CK, VT_BLUE "Amp[%d] Invertory Control\n" VT_END, nPtr->Index);

		return TRUE;
	}

	//Amp_Threshold
	if(g_PauCtrl[nPtr->Index].Amp_Threshold.Flag.Data[0] || g_PauCtrl[nPtr->Index].Amp_Threshold.Flag.Data[1] || g_PauCtrl[nPtr->Index].Amp_Threshold.Flag.Data[2])
	{
		Agent_Lock();
		//memcpy((INT8U*)&CurAmpThresholdFlag, (INT8U*)&g_PauCtrl[nPtr->Index].Amp_Threshold.Flag.Data, sizeof(ST_AMP_THRESHOLD_FLAG));
		for ( i = 0; i < PAU_THRESHOLD_FLAG; i++)
		{
			g_SysSts->AmpSts.CurAmpThresholdFlag[nPtr->Index].Data[i] = g_PauCtrl[nPtr->Index].Amp_Threshold.Flag.Data[i];	//2016-05-24
		}		
		Agent_Unlock();
		
		if (DebugCheckFunc(DebugInx, DEBUG_2ND_TX_ENABLE)) nPtr->AMPSend.debug_st = ON;
		//AMP_ProDataAckTx(PAU_DstID, 0, (INT8U *)&g_PauCtrl[nPtr->Index].Amp_Threshold , sizeof(ST_AMP_THRESHOLD), AmpThresholdCtrlRQST, nPtr);
		AMP_ProDataAckTx(nPtr->Index, 0, (INT8U *)&g_PauCtrl[nPtr->Index].Amp_Threshold , sizeof(ST_AMP_THRESHOLD), AmpThresholdCtrlRQST, nPtr);
		if (DebugCheckFunc(DebugInx, DEBUG_2ND_TX_ENABLE)) fw_dbgf( D_TH_CK, VT_BLUE "Amp[%d] Amp_Threshold\n" VT_END, nPtr->Index);

		Agent_Lock();	
		for ( i = 0; i < PAU_THRESHOLD_FLAG; i++)
		{
			g_PauCtrl[nPtr->Index].Amp_Threshold.Flag.Data[i] &= ~(g_SysSts->AmpSts.CurAmpThresholdFlag[nPtr->Index].Data[i]);		//2016-05-24
		}
		Agent_Unlock();
		//fw_dbgf( D_TH_CK, VT_BLUE "Amp[%d]_Threshold Ctrl\n" VT_END, nPtr->Index);
		return TRUE;
	}

	TplAttCtrlCheck(nPtr->Index);	//2019-05-26 AMP,Mimo Standby mode	

	//Amp_TRxPath
	if(g_PauCtrl[nPtr->Index].Amp_TRxPath.Flag.Data[0] || g_PauCtrl[nPtr->Index].Amp_TRxPath.Flag.Data[1] || 
       g_PauCtrl[nPtr->Index].Amp_TRxPath.Flag.Data[2] || g_PauCtrl[nPtr->Index].Amp_TRxPath.Flag.Data[3] || 
       g_PauCtrl[nPtr->Index].Amp_TRxPath.Flag.Data[4] || g_PauCtrl[nPtr->Index].Amp_TRxPath.Flag.Data[5] || 
	   g_PauCtrl[nPtr->Index].Amp_TRxPath.Flag.Data[6] )	
      
	{
		Agent_Lock();
		//memcpy((INT8U*)&CurAmpTRxPathFlag, (INT8U*)&g_PauCtrl[nPtr->Index].Amp_TRxPath.Flag.Data, sizeof(ST_AMP_TRXPATH_FLAG));
		for ( i = 0; i < PAU_TRX_FLAG; i++)
		{
			g_SysSts->AmpSts.CurAmpTRxPathFlag[nPtr->Index].Data[i] = g_PauCtrl[nPtr->Index].Amp_TRxPath.Flag.Data[i];		//2016-05-24
			
		}		
		Agent_Unlock();

#ifdef NEVER
		if ((nPtr->Index == PAU_WLTE21_S_INDEX) && (g_SysSts->AmpSts.CurAmpTRxPathFlag.RxPathEn == SET))
		{
			fw_dbgf( D_TH_CK, VT_BLUE "RxPathEn[%d]\n" VT_END, g_PauCtrl[nPtr->Index].Amp_TRxPath.RxPathEn);
		}
#endif /* NEVER */
		
		
		if (DebugCheckFunc(DebugInx, DEBUG_2ND_TX_ENABLE)) nPtr->AMPSend.debug_st = ON;
		//AMP_ProDataAckTx(PAU_DstID, 0, (INT8U *)&g_PauCtrl[nPtr->Index].Amp_TRxPath , sizeof(ST_AMP_TRXPATH), AmpControlRQST, nPtr);
		AMP_ProDataAckTx(nPtr->Index, 0, (INT8U *)&g_PauCtrl[nPtr->Index].Amp_TRxPath , sizeof(ST_AMP_TRXPATH), AmpControlRQST, nPtr);
		if (DebugCheckFunc(DebugInx, DEBUG_2ND_TX_ENABLE)) fw_dbgf( D_TH_CK, VT_BLUE "Amp[%d] Amp_TRxPath\n" VT_END, nPtr->Index);
	
		Agent_Lock();
		for ( i = 0; i < PAU_TRX_FLAG; i++)
		{
			g_PauCtrl[nPtr->Index].Amp_TRxPath.Flag.Data[i] &= ~(g_SysSts->AmpSts.CurAmpTRxPathFlag[nPtr->Index].Data[i]);		//2016-05-24
			
		}
		Agent_Unlock();

		//fw_dbgf( D_TH_CK, VT_BLUE "Amp[%d]_TRxPath Ctrl\n" VT_END, nPtr->Index);
		return TRUE;
	}
	
	return FALSE;
}

 	//2019-05-26 AMP,Mimo Standby mode
void TplAttCtrlCheck(INT8U AmpInx)
{
	INT8U TplAttn = 0x00;

	TplAttn = CompAttnConv4Data(g_SysSts->AmpSts.BattExtRefTplAttn[AmpInx], g_SysSts->AmpSts.AmpStandbyModeTplAttn[AmpInx], g_SysSts->AmpSts.MimoStandbyModeTplAttn[AmpInx], 
								g_SysSts->AmpSts.AlcTplAttn[AmpInx], TPLMaxAttn);

//2020-06-05 20pncr		TplAttn = CompAttnConvData(g_SysSts->AmpSts.AsmSchModeTplAttn[AmpInx], TplAttn, 0, TPLMaxAttn);		//2020-04-16 20pncr

	if (g_SysSts->AmpSts.CurTplAttn[AmpInx] != TplAttn)
	{
		g_PauCtrl[AmpInx].Amp_TRxPath.Tx0TplAttn = TplAttn;
		g_PauCtrl[AmpInx].Amp_TRxPath.Flag.Tx0TplAttn = AmpUseFlagReturnFunc(AmpInx);

		g_SysSts->AmpSts.CurTplAttn[AmpInx] = TplAttn;

//		if (AmpInx == PAU_2G_LTE08_S_INX)
//			fw_dbgf( D_COM_CK, VT_RED "TplAttn[%d], [%d,%d,%d,%d]\n" VT_END, TplAttn, g_SysSts->AmpSts.BattExtRefTplAttn[AmpInx], g_SysSts->AmpSts.AmpStandbyModeTplAttn[AmpInx], g_SysSts->AmpSts.MimoStandbyModeTplAttn[AmpInx], g_SysSts->AmpSts.AlcTplAttn[AmpInx], g_SysSts->AmpSts.AsmSchModeTplAttn[AmpInx]);		//2020-06-05 20pncr

		g_SysSts->AmpSts.TplAttCtrlSetFlag[AmpInx] = TRUE;	//2020-04-16 20pncr
	}
}

INT8U CompAttnConvData(INT8S Attn1, INT8S Attn2, INT8S Attn3, INT8S MaxAttn)
{
	INT8U rData;

		 if((Attn1 + Attn2 + Attn3)>MaxAttn)rData = MaxAttn;
	else if((Attn1 + Attn2 + Attn3) < 0)rData = 0;
	else rData = (Attn1 + Attn2 + Attn3);

 	return(rData);

}
INT8U CompAttnConv4Data(INT8S Attn1, INT8S Attn2, INT8S Attn3, INT8S Attn4, INT8S MaxAttn)
{
	INT8U rData;

		 if((Attn1 + Attn2 + Attn3 + Attn4)>MaxAttn)rData = MaxAttn;
	else if((Attn1 + Attn2 + Attn3 + Attn4) < 0)rData = 0;
	else rData = (Attn1 + Attn2 + Attn3 + Attn4);

 	return(rData);

}


void AmpResetInitSet(INT8U Index, INT8U AmpOnFlag)
{
	sys_sleep(500);
	g_SysSts->AmpSts.Pau1stRecv[Index] = FALSE;
	g_SysSts->AmpSts.Pau1stAttnRecv[Index] = FALSE;	
	//g_SysSts->AmpSts.Pau1stApdRecv[Index] = FALSE;
	//g_SysSts->AmpSts.Pau1stApdRecvCnt[Index] = FALSE;

	PauResetInitSetVal(Index, AmpOnFlag);

#if 0
	if ((Index == PAU_CDMA_INDEX) || (Index == PAU_WCDMA_INDEX) || (Index == PAU_LTE_M_INDEX))
	{
		TimerRegist(TimerAPD1Sts, Time1Sec*10L);
		TimerRegist(TimerPAUInfor1Sts, Time1Sec*5L);
	}
	else 
	{
		TimerRegist(TimerAPD2Sts, Time1Sec*10L);
		TimerRegist(TimerPAUInfor2Sts, Time1Sec*5L);
	}
#endif
}

INT8U PAUInfoDataCopy(ST_AmpProtocolPtr * nPtr)
{
	ST_IROStsStr *Sts = g_IRoSts;
	ST_PAU_INFO_STATUS *Ptr = (ST_PAU_INFO_STATUS *)&nPtr->AMPRecv.Data[0];
	ST_PAUFrame *Recv = &nPtr->AMPRecv;
	INT16U RecvLen = nPtr->AMPRecv.SubLength;

	//fw_dbgf( D_TH_CK, VT_RED "nPtr->Index[%d]\n" VT_END, nPtr->Index);
	switch(nPtr->Index)
	{
		case PAU_WLTE21_S_INX:
			if (Recv->SrcID != PAU_IRO_W_L21_DST_ID)
			{
				if (DebugCheckFunc(DEBUG_3TH_AMP_ETC, DEBUG_2ND_TX_ENABLE)) fw_dbgf( D_TH_CK, VT_RED "Amp SrcID[%d] != [%d] Error\n" VT_END, PAU_IRO_W_L21_DST_ID, Recv->SrcID);
				return FALSE;
			}
			Sts->FwdAmpManufacture_WLte21_S = Ptr->AmpManufacture;
			memcpy((INT8U*)&Sts->FwdAmpSerial_WLte21_S[0], (INT8U*)&Ptr->Amp_SerialNum[0], sizeof(Ptr->Amp_SerialNum));
			Sts->FwdAmpSwVer_WLte21_S = Ptr->Amp_VER;
			memcpy((INT8U*)&Sts->SwVer_Amp_WLte21_S[0], (INT8U*)&Ptr->Amp_Ver2[0], 3);
			//fw_dbgf( D_TH_CK, VT_RED "Amp_Ver2[%d %d %d]\n" VT_END, Ptr->Amp_Ver2[0], Ptr->Amp_Ver2[1], Ptr->Amp_Ver2[2]);
			//fw_dbgf( D_TH_CK, VT_RED "SwVer_Amp_WLte21_S[%d %d %d]\n" VT_END, Sts->SwVer_Amp_WLte21_S[0], Sts->SwVer_Amp_WLte21_S[1], Sts->SwVer_Amp_WLte21_S[2]);
		break;
		
		case PAU_WLTE21_M_INX:
			if (Recv->SrcID != PAU_IRO_W_L21_DST_ID)
			{
				if (DebugCheckFunc(DEBUG_3TH_AMP_ETC, DEBUG_2ND_TX_ENABLE)) fw_dbgf( D_TH_CK, VT_RED "Amp SrcID[%d] != [%d] Error\n" VT_END, PAU_IRO_W_L21_DST_ID, Recv->SrcID);
				return FALSE;
			}
			Sts->FwdAmpManufacture_WLte21_M = Ptr->AmpManufacture;
			memcpy(Sts->FwdAmpSerial_WLte21_M, Ptr->Amp_SerialNum, sizeof(Ptr->Amp_SerialNum));
			Sts->FwdAmpSwVer_WLte21_M = Ptr->Amp_VER;
			if (RecvLen >= NEW_INFO_PROTOCOL_LEN)
			memcpy(Sts->SwVer_Amp_WLte21_M, Ptr->Amp_Ver2, 3);
		break;

		case PAU_2G_LTE08_S_INX:
			if (Recv->SrcID != PAU_IRO_CDMA_L08_DST_ID)
			{
				if (DebugCheckFunc(DEBUG_3TH_AMP_ETC, DEBUG_2ND_TX_ENABLE)) fw_dbgf( D_TH_CK, VT_RED "Amp SrcID[%d] != [%d] Error\n" VT_END, PAU_IRO_CDMA_L08_DST_ID, Recv->SrcID);
				return FALSE;
			}
			Sts->FwdAmpManufacture_2G_Lte08_S = Ptr->AmpManufacture;
			memcpy(Sts->FwdAmpSerial_2G_Lte08_S, Ptr->Amp_SerialNum, sizeof(Ptr->Amp_SerialNum));
			Sts->FwdAmpSwVer_2G_Lte08_S = Ptr->Amp_VER;
			memcpy(Sts->SwVer_Amp_2G_Lte08_S, Ptr->Amp_Ver2, 3);
		break;
		case PAU_LTE08_M_INX:
			if (Recv->SrcID != PAU_IRO_CDMA_L08_DST_ID)
			{
				if (DebugCheckFunc(DEBUG_3TH_AMP_ETC, DEBUG_2ND_TX_ENABLE)) fw_dbgf( D_TH_CK, VT_RED "Amp SrcID[%d] != [%d] Error\n" VT_END, PAU_IRO_CDMA_L08_DST_ID, Recv->SrcID);
				return FALSE;
			}
			Sts->FwdAmpManufacture_Lte08_M = Ptr->AmpManufacture;
			memcpy(Sts->FwdAmpSerial_Lte08_M, Ptr->Amp_SerialNum, sizeof(Ptr->Amp_SerialNum));
			Sts->FwdAmpSwVer_Lte08_M = Ptr->Amp_VER;
			memcpy(Sts->SwVer_Amp_Lte08_M, Ptr->Amp_Ver2, 3);
		break;		
		case PAU_LTE18_S_INX:
			if (Recv->SrcID != PAU_IRO_L18_DST_ID)
			{
				if (DebugCheckFunc(DEBUG_3TH_AMP_ETC, DEBUG_2ND_TX_ENABLE)) fw_dbgf( D_TH_CK, VT_RED "Amp SrcID[%d] != [%d] Error\n" VT_END, PAU_IRO_L18_DST_ID, Recv->SrcID);
				return FALSE;
			}
			Sts->FwdAmpManufacture_Lte18_S = Ptr->AmpManufacture;
			memcpy(Sts->FwdAmpSerial_Lte18_S, Ptr->Amp_SerialNum, sizeof(Ptr->Amp_SerialNum));
			Sts->FwdAmpSwVer_Lte18_S = Ptr->Amp_VER;
			memcpy(Sts->SwVer_Amp_Lte18_S, Ptr->Amp_Ver2, 3);
		break;
		case PAU_LTE18_M_INX:
			if (Recv->SrcID != PAU_IRO_L18_DST_ID)
			{
				if (DebugCheckFunc(DEBUG_3TH_AMP_ETC, DEBUG_2ND_TX_ENABLE)) fw_dbgf( D_TH_CK, VT_RED "Amp SrcID[%d] != [%d] Error\n" VT_END, PAU_IRO_L18_DST_ID, Recv->SrcID);
				return FALSE;
			}
			Sts->FwdAmpManufacture_Lte18_M = Ptr->AmpManufacture;
			memcpy(Sts->FwdAmpSerial_Lte18_M, Ptr->Amp_SerialNum, sizeof(Ptr->Amp_SerialNum));
			Sts->FwdAmpSwVer_Lte18_M = Ptr->Amp_VER;
			memcpy(Sts->SwVer_Amp_Lte18_M, Ptr->Amp_Ver2, 3);
		break;		
		
		case PAU_LTE26_S_INX:
			if (Recv->SrcID != PAU_IRO_L26_DST_ID)
			{
				if (DebugCheckFunc(DEBUG_3TH_AMP_ETC, DEBUG_2ND_TX_ENABLE)) fw_dbgf( D_TH_CK, VT_RED "Amp SrcID[%d] != [%d] Error\n" VT_END, PAU_IRO_L26_DST_ID, Recv->SrcID);
				return FALSE;
			}
			Sts->FwdAmpManufacture_Lte26_S = Ptr->AmpManufacture;
			memcpy(Sts->FwdAmpSerial_Lte26_S, Ptr->Amp_SerialNum, sizeof(Ptr->Amp_SerialNum));
			Sts->FwdAmpSwVer_Lte26_S = Ptr->Amp_VER;
			memcpy(Sts->SwVer_Amp_Lte26_S, Ptr->Amp_Ver2, 3);
		break;
		case PAU_LTE26_M_INX:
			if (Recv->SrcID != PAU_IRO_L26_DST_ID)
			{
				if (DebugCheckFunc(DEBUG_3TH_AMP_ETC, DEBUG_2ND_TX_ENABLE)) fw_dbgf( D_TH_CK, VT_RED "Amp SrcID[%d] != [%d] Error\n" VT_END, PAU_IRO_L26_DST_ID, Recv->SrcID);
				return FALSE;
			}
			Sts->FwdAmpManufacture_Lte26_M = Ptr->AmpManufacture;
			memcpy(Sts->FwdAmpSerial_Lte26_M, Ptr->Amp_SerialNum, sizeof(Ptr->Amp_SerialNum));
			Sts->FwdAmpSwVer_Lte26_M = Ptr->Amp_VER;
			memcpy(Sts->SwVer_Amp_Lte26_M, Ptr->Amp_Ver2, 3);
		break;
		
		break;
		default:
			if (DebugCheckFunc(DEBUG_3TH_AMP_ETC, DEBUG_2ND_TX_ENABLE)) fw_dbgf( D_TH_CK, VT_RED "Amp AmpInx Error\n" VT_END, nPtr->Index);
			return FALSE;
		break;
	}

	//Inventory
	if (nPtr->Index < PAU_TOTAL_INX_MAX)
	{
		g_PauInform[nPtr->Index].Kind 			= Ptr->AmpKind;

		g_PauInform[nPtr->Index].Type[0]		= g_ModuleInform->Type[0];	//RCU와 동일 Ptr->AmpType[0];
		g_PauInform[nPtr->Index].Type[1]		= g_ModuleInform->Type[1];	//RCU와 동일 Ptr->AmpType[1];

		g_PauInform[nPtr->Index].Supplier 		= Ptr->AmpSupplier;
		g_PauInform[nPtr->Index].Manufacture	= AmpManufactureAIDChange(Ptr->AmpManufacture);
		g_PauInform[nPtr->Index].SW_Verion		= Ptr->Amp_VER;
		
		memcpy(g_PauInform[nPtr->Index].SerialNo			, Ptr->Amp_SerialNum		, sizeof(Ptr->Amp_SerialNum));
		memcpy(g_PauInform[nPtr->Index].Manufacture_Date	, Ptr->Amp_ManufactureTime	, sizeof(Ptr->Amp_ManufactureTime));
		memcpy(g_PauInform[nPtr->Index].ERP_Code			, Ptr->Amp_ERP_Code			, sizeof(Ptr->Amp_ERP_Code));
		memcpy(g_PauInform[nPtr->Index].Manufacture_Mode	, Ptr->Amp_ManufactureMode	, sizeof(Ptr->Amp_ManufactureMode));
	}

	return TRUE;
}

INT8U AmpManufactureAIDChange(INT8U SrcData)
{
	INT8U Ret = 0x00;

	if ((SrcData >=  0x01) && (SrcData <=  0x0d))

	{
		Ret = SrcData + 0xD0;
	}
	else if (SrcData ==  0x10)
	{
		Ret = 0xD0;	//KRF
	}
	else if (SrcData ==  0x11)	//2015-04-22
	{
		Ret = 0xCF;	//NewWave
	}	
	else	//2015-04-22
	{
		Ret = 0x7E;	//Unkown
	}
	
	return Ret;
}


#define CW_UNKOWN	0
#define CW_LTE21	1
#define CW_WCDMA	2

INT8U CwFreqUpdate(INT8U AmpIndex, INT8U *AmpCwFreq)
{
	INT8U Ret = CW_UNKOWN;
/*
	INT32U Freq = 0;

	Freq = (AmpCwFreq[0] << 24) | (AmpCwFreq[1] << 16) | (AmpCwFreq[2] << 8) | AmpCwFreq[3];

	if ((Freq == LTE21_CW_FREQ_1935MHZ	) ||
		(Freq == LTE21_CW_FREQ_1937_5MHZ) ||
		(Freq == LTE21_CW_FREQ_1940MHZ	) ||
		(Freq == LTE21_CW_FREQ_1950MHZ	) ||
		(Freq == LTE21_CW_FREQ_1952_5MHZ) ||
		((Freq == LTE21_CW_FREQ_1955MHZ	) && g_IRoSts->BandSelect_Lte21 == LTE21_BANDSEL_10M_R) )
	{
		Ret = CW_LTE21;
	}
	else if ((Freq == WCDMA_CW_FREQ_1935_3MHZ	) ||
			(Freq ==  WCDMA_CW_FREQ_1940_3MHZ   ) ||
			(Freq ==  WCDMA_CW_FREQ_1950_2MHZ	) ||
			((Freq == WCDMA_CW_FREQ_1955MHZ	) && g_IRoSts->BandSelect_Lte21 == LTE21_BANDSEL_20M_L) )
	{
		Ret = CW_WCDMA;
	}
	else
*/
	{
		if (AmpIndex == PAU_WLTE21_S_INX)
		{
			if (g_SysSts->CwSts.CWOnOffChk[CW_RVS_LTE21_S] == ENABLE)		//2017-02-21
			{
				 Ret = CW_LTE21;
			}
			else if (g_SysSts->CwSts.CWOnOffChk[CW_RVS_3G_S] == ENABLE)		//2017-02-21
			{
				 Ret = CW_WCDMA;
			}
			else if(memcmp((char *)&g_IRoSts->CWFreq_Lte21_S[0], (char *)&AmpCwFreq[0], 4) == 0)	//0 same
			{
				 Ret = CW_LTE21;
			}
			else if(memcmp((char *)&g_IRoSts->CWFreq_3G_S[0], (char *)&AmpCwFreq[0], 4) == 0)	//0 same
			{
				 Ret = CW_WCDMA;
			}
			else Ret = CW_UNKOWN;
		}
		else if (AmpIndex == PAU_WLTE21_M_INX)
		{
			if (g_SysSts->CwSts.CWOnOffChk[CW_RVS_LTE21_M] == ENABLE)		//2017-02-21
			{
				 Ret = CW_LTE21;
			}
			else if (g_SysSts->CwSts.CWOnOffChk[CW_RVS_3G_M] == ENABLE)		//2017-02-21
			{
				 Ret = CW_WCDMA;
			}
			else if(memcmp((char *)&g_IRoSts->CWFreq_Lte21_M[0], (char *)&AmpCwFreq[0], 4) == 0)	//0 same			
			{
				 Ret = CW_LTE21;
			}
			else if(memcmp((char *)&g_IRoSts->CWFreq_3G_M[0], (char *)&AmpCwFreq[0], 4) == 0)	//0 same			
			{
				 Ret = CW_WCDMA;
			}
			else Ret = CW_UNKOWN;
		}
	}
	return Ret;

}

void FwdOutPwrCheck(INT8U *AmpSrc, INT8U *AmpPwrDst, INT8U AlmVal)
{
	INT16S PowerCovert = 0;

	if(AlmVal == DISABLE)	//0 dBm Clear
	{
		AmpPwrDst[0] = 0;
		AmpPwrDst[1] = 0;
	}
	else
	{
		PowerCovert = (AmpSrc[0]<<8) | AmpSrc[1];
		if(PowerCovert < 200) PowerCovert = 0;				// 2014-06-11 < 20dBm : 0dBm Clear
		AmpPwrDst[0] = PowerCovert/10L;
		AmpPwrDst[1] = (PowerCovert%10L);
	}
}

INT8U AmpPwrLimitAlarmCheck(INT8U *FwrPwr, INT8U *LmtVal, INT8U AlarmVal, INT8U UpperLvlChk)
{
	INT8U Ret = NORMAL;
	INT16S _0_1dB_Power = 0;
	INT16S _0_1dB_Limit = 0;

	_0_1dB_Power = (INT16S)FwrPwr[0] *10L;
	_0_1dB_Power += (INT16S)FwrPwr[1];
	
	_0_1dB_Limit = (INT16S)LmtVal[0] *10L;
	_0_1dB_Limit += (INT16S)LmtVal[1];

	if (UpperLvlChk == TRUE)
	{
		Ret = HighLimitCheck(_0_1dB_Power, _0_1dB_Limit, 0, AlarmVal);
	}
	else
	{
		Ret = LowLimitCheck(_0_1dB_Power, _0_1dB_Limit, 20, AlarmVal);
	}
	
	return Ret;
}

//
void AmpTempCheck(INT8U *AmpSrc, INT8U AmpInx)
{
	INT16S PowerCovert = 0;

	PowerCovert = ((AmpSrc[0] << 8) | AmpSrc[1]) ; 	//amp 0.1 Step
	g_IRoSts->ModuleTemp[AmpInx] = PowerCovert / 10L;		//gui 1 Step					
}

INT8S RxPwrOffsetCheck(INT8U *AmpSrc)
{
	INT16S PowerOffset = 0;
	
	PowerOffset = (((INT8U)AmpSrc[0] << 8) | (INT8U)AmpSrc[1]);
	PowerOffset /= 5;
	
	return ((INT8S)PowerOffset);
}


INT8U Get_AmpStandbyModeStep(void)		//2020-04-16 20pncr
{
	INT8U Ret = AMP_STANDBY_MODE_INIT_CHECK;


#ifdef NEVER	//2020-06-05 20pncr	
	if (g_IRoSts->AmpStandbyModeOnOff == ENABLE)
		Ret = g_SysSts->AmpSts.AmdStandbyModeStep;
	else if (g_IRoSts->AsmMultiSch.ModeOnOff == ENABLE)
		Ret = g_SysSts->AmpSts.AsmSchModeStep;
#endif /* NEVER */
	if ( (g_IRoSts->AmpStandbyModeOnOff == ENABLE) || (g_IRoSts->AsmMultiSch.ModeOnOff == ENABLE) )	//2020-06-05 20pncr	
		Ret = g_SysSts->AmpSts.AmdStandbyModeStep;

	return Ret;
}

INT8U Get_MimoStandbyModeStep(INT8U Path)		//2022-03-14 
{
	INT8U Ret = MIMO_STANDBY_MODE_INIT_CHECK;

	if (g_IRoSts->MimoStandbyModeOnOff == ENABLE) 
	{
		switch(Path)
		{
			case PAU_2G_LTE08_S_INX:
				Ret = g_SysSts->AmpSts.MimoStandbyModeLte08Step;
			break;
			case PAU_LTE18_S_INX:
				Ret = g_SysSts->AmpSts.MimoStandbyModeLte18Step;
			break;
			case PAU_WLTE21_S_INX:
				Ret = g_SysSts->AmpSts.MimoStandbyModeLte21Step;
			break;
			case PAU_LTE26_S_INX:
				Ret = g_SysSts->AmpSts.MimoStandbyModeLte26Step;
			break;
		}
	}

	return Ret;
}

	
INT8U PAUDataCopy(ST_AmpProtocolPtr * nPtr)
{
	INT8U  CheckFlag = FALSE;
	
//	INT16S PowerOffset = 0;
//	INT16S PowerCovert = 0;
//	INT8U  i = 0;
	//INT8U  LteATxPllFreq[4];		
	INT8U  CwFreqVal = 0;
//2021-09-24	INT8U FwdAmpPwr[2] = {0,};		
	INT8U  RssiPayloaOff = NORMAL;	//2021-09-24
	
	ST_IROStsStr 	*Sts  = g_IRoSts;
	ST_PAUFrame 	*Recv = &nPtr->AMPRecv;
	ST_PAU_STATUS 	*Ptr  = (ST_PAU_STATUS *)&nPtr->AMPRecv.Data[0];

//	INT16U RecvLen = nPtr->AMPRecv.SubLength;

	switch(nPtr->Index)
	{
		case PAU_2G_LTE08_S_INX:
		case PAU_LTE08_M_INX:
			if (Recv->SrcID != PAU_IRO_CDMA_L08_DST_ID)
			{
				if (DebugCheckFunc(DEBUG_3TH_AMP_ETC, DEBUG_2ND_TX_ENABLE)) fw_dbgf( D_COM_CK, VT_RED "Amp SrcID[%d] != [%d] Error\n" VT_END, PAU_IRO_W_L21_DST_ID, Recv->SrcID);
				return FALSE;
			}
		break;	
		case PAU_WLTE21_S_INX:
		case PAU_WLTE21_M_INX:
			if (Recv->SrcID != PAU_IRO_W_L21_DST_ID)
			{
				if (DebugCheckFunc(DEBUG_3TH_AMP_ETC, DEBUG_2ND_TX_ENABLE)) fw_dbgf( D_COM_CK, VT_RED "Amp SrcID[%d] != [%d] Error\n" VT_END, PAU_IRO_W_L21_DST_ID, Recv->SrcID);
				return FALSE;
			}
		break;
		case PAU_LTE18_S_INX:
		case PAU_LTE18_M_INX:
			if (Recv->SrcID != PAU_IRO_L18_DST_ID)				
			{
				if (DebugCheckFunc(DEBUG_3TH_AMP_ETC, DEBUG_2ND_TX_ENABLE)) fw_dbgf( D_COM_CK, VT_RED "Amp SrcID[%d] != [%d] Error\n" VT_END, PAU_IRO_L18_DST_ID, Recv->SrcID);
				return FALSE;
			}
		break;		
		case PAU_LTE26_S_INX:
		case PAU_LTE26_M_INX:
			if (Recv->SrcID != PAU_IRO_L26_DST_ID)				
			{
				if (DebugCheckFunc(DEBUG_3TH_AMP_ETC, DEBUG_2ND_TX_ENABLE)) fw_dbgf( D_COM_CK, VT_RED "Amp SrcID[%d] != [%d] Error\n" VT_END, PAU_IRO_L26_DST_ID, Recv->SrcID);
				return FALSE;
			}
		break;

		default:
			if (DebugCheckFunc(DEBUG_3TH_AMP_ETC, DEBUG_2ND_TX_ENABLE)) fw_dbgf( D_COM_CK, VT_RED "Amp AmpInx Error\n" VT_END, nPtr->Index);
			return FALSE;
		break;
	}


	//fw_dbgf( D_COM_CK, VT_RED "nPtr->Index[%d], Recv->SrcID[0x%x]\n" VT_END, nPtr->Index, Recv->SrcID);
	

	////////////////////// WCDMA/LTE2.1 SISO ///////////////////////////////////////////////////////////////////////////////////////////////
	if ((nPtr->Index == PAU_WLTE21_S_INX) && (AmpUseFlagReturnFunc(PAU_WLTE21_S_INX)))
	{
		CheckFlag = TRUE;
		////////////////////// WCDMA/LTE 21 SISO ///////////////////////////////////////////////////////////////////////////////////////////////
		////////////////////////////////////////////////////////////////////////////
		// AMP Alarm
		////////////////////////////////////////////////////////////////////////////
		//Sts->IRoAlm.FwdAmpOnOff_WLte21_S 		= Ptr->Amp_Alarm.Bit.EnableStatus;
		if (g_SysSts->RvsDigPwrPayLoadOffFlagCnt[PAU_WLTE21_S_INX] > 0) g_SysSts->RvsDigPwrPayLoadOffFlagCnt[PAU_WLTE21_S_INX]--;		//2018-10-08 UDA


		//2021-09-24:11-25
		if ( (g_IRoSts->WcdmaUse == _USE) && (g_IRoSts->Lte21SisoUse == _USE) )
		{
			if ( (g_SysSts->RssiPayLoadCtrlSts[PAU_3G_S_PATH_INX] < RSSI_PAYLOAD_RECOVERY_WAIT_TIME) && 
			     (g_SysSts->RssiPayLoadCtrlSts[PAU_LTE21_S_PATH_INX] < RSSI_PAYLOAD_RECOVERY_WAIT_TIME) )
			     RssiPayloaOff = ALARM;
			else
			     RssiPayloaOff = NORMAL;					
		}
		else if (g_IRoSts->Lte21SisoUse == _USE)
		{	
			if (g_SysSts->RssiPayLoadCtrlSts[PAU_LTE21_S_PATH_INX] < RSSI_PAYLOAD_RECOVERY_WAIT_TIME) RssiPayloaOff = ALARM;
			else																						  RssiPayloaOff = NORMAL;					
		}		
		
		else if (g_IRoSts->WcdmaUse == _USE)
		{
			if (g_SysSts->RssiPayLoadCtrlSts[PAU_3G_S_PATH_INX] < RSSI_PAYLOAD_RECOVERY_WAIT_TIME) RssiPayloaOff = ALARM;
			else																				 RssiPayloaOff = NORMAL;					
		}
		
		//2021-09-24:11-25	//2018-10-08 UDA, //2021-09-24 RssiPayLoadCtrlSts
		if ((Pd_Dig_Alm_Check() == ALARM) ||	//( (Pd_Dig_Alm_Check() == ALARM) || (g_SysSts->AmpSts.RvsDigPwrPayLoadOffFlag[PAU_WLTE21_M_INX] == TRUE) )
		   (g_SysSts->RvsDigPwrPayLoadOffFlagCnt[PAU_WLTE21_S_INX] > 0) ||
		   (RssiPayloaOff == ALARM ) ||	
		   (g_SysSts->AmpSts.AmdStandbyAmpEnter[PAU_WLTE21_S_INX] == ENABLE) ||
		   (g_SysSts->AmpSts.MimoStandbyAmpEnter[PAU_WLTE21_S_INX] == ENABLE) ||
		   (g_SysSts->AmpSts.CellSleepModeEnter[PAU_WLTE21_S_INX] == ENABLE) )	//2020-06-05 2pncr		|| (g_SysSts->AmpSts.AsmSchModeEnterFlag[PAU_WLTE21_S_INX] == TRUE) )				//2020-04-16 20pncr
		{
			//Sts->IRoAlm.FwdAmpOnOff_WLte21_S 		= Ptr->Amp_Alarm.Bit.EnableStatus;
			Sts->IRoAlm.FwdAmpOnOff_WLte21_S 		= ENABLE;	//2021-09-24
		}
		else
		{
			Sts->IRoAlm.FwdAmpOnOff_WLte21_S 		= Ptr->Amp_Alarm.Bit.EnableStatus;
		}			
		g_SysSts->AmpSts.PauRealAmpOnOff[PAU_WLTE21_S_INX] = Ptr->Amp_Alarm.Bit.EnableStatus;
		Sts->IRoAlm.FwdAmpHighTempFail_WLte21_S	= Ptr->Amp_Alarm.Bit.HighTempAlarm;
		Sts->IRoAlm.FwdAmpDCFail_WLte21_S		= Ptr->Amp_Alarm.Bit.DCFailAlarm;
		Sts->IRoAlm.FwdAmpVSWRFail_WLte21_S		= Ptr->Amp_Alarm.Bit.VSWRAlarm;
		
		Sts->IRoAlm.FwdAmpOvrPwrFail_WLte21_S	= Ptr->Amp_Alarm.Bit.OverPwrAlarm;

#if 0
		if (g_SysSts->AmpSts.DL_SW_Step_WLte21 == DL_SW_END)
		{
			Sts->IRoAlm.FwdAmpDeviceFail_WLte21_S	= ALARM;		
		}
		else
		{
			Sts->IRoAlm.FwdAmpDeviceFail_WLte21_S	= Ptr->Amp_Alarm.Bit.DeviceFail;
		}

		if (g_SysSts->AmpSts.CurrDeviceAlarm_WLte21 != Sts->IRoAlm.FwdAmpDeviceFail_WLte21_S)
		{
			g_SysSts->AmpSts.DL_SW_Cnt_WLte21 = 0;
			g_SysSts->AmpSts.CurrDeviceAlarm_WLte21 = Sts->IRoAlm.FwdAmpDeviceFail_WLte21_S;
		}
		else
		{
			if (Sts->IRoAlm.FwdAmpDeviceFail_WLte21_S == ALARM)
			{
				if (g_SysSts->AmpSts.DL_SW_Cnt_WLte21++ > 3)
				{
					g_SysSts->AmpSts.DL_SW_Cnt_WLte21 = 4;
				}
			}
		}
#endif

		Sts->IRoAlm.FwdAmpDeviceFail_WLte21_S	= Ptr->Amp_Alarm.Bit.DeviceFail;

		if (g_SysSts->AmpSts.CurrDeviceAlarm_WLte21 != Sts->IRoAlm.FwdAmpDeviceFail_WLte21_S)
		{
			g_SysSts->AmpSts.DL_SW_Cnt_WLte21 = 0;
			g_SysSts->AmpSts.CurrDeviceAlarm_WLte21 = Sts->IRoAlm.FwdAmpDeviceFail_WLte21_S;
		}

		if (Sts->IRoAlm.FwdAmpDeviceFail_WLte21_S == ALARM)
		{
			if (g_SysSts->AmpSts.DL_SW_Cnt_WLte21++ > 3)
			{
				g_SysSts->AmpSts.DL_SW_Cnt_WLte21 = 4;
			}
		}



		//Agent_Lock();
		if ((g_SysSts->AmpSts.BattExtModeStep != BATT_AC_ALM_CHECK) || (g_SysSts->AmpSts.AmdStandbyModeStep != AMP_STANDBY_MODE_INIT_CHECK) || (Get_CellSleepModeStep(PAU_WLTE21_S_INX) == TRUE) ) 	//2020-06-05 20pncr		//2020-04-16 20pncr	)//Alarm Mask 泥섎━.
		{
			if ((g_SysSts->AmpSts.BattExtAmpOnOffBp[PAU_WLTE21_S_INX] == ENABLE ) || (g_SysSts->AmpSts.AmdStandbyAmpOnOffBp[PAU_WLTE21_S_INX] == ENABLE))		//2014-02-09
			{
				Sts->IRoAlm.FwdAmpOnOff_WLte21_S = ENABLE;

				if ((Ptr->Amp_Alarm.Bit.EnableStatus == ENABLE) && (g_SysSts->AmpSts.AmdStandbyAmpOnOffBp[PAU_WLTE21_S_INX] == ENABLE) && (Get_AmpStandbyModeStep() != AMP_STANDBY_MODE_INIT_CHECK) && (Get_CellSleepModeStep(PAU_WLTE21_S_INX) == FALSE))	//2020-06-05 20pncr					//2020-04-16 20pncr		(g_SysSts->AmpSts.AmdStandbyModeStep != AMP_STANDBY_MODE_INIT_CHECK))
				{
					g_SysSts->AmpSts.currAmpStandbyModePath.PAU_LTE21_S = ~Sts->AmpStandbyModePath.PAU_LTE21_S;
				}
			}
			else
			{
				if(Sts->IRoAlm.FwdAmpOnOff_WLte21_S) // Off
				{
					if(Sts->FwdAmpOnOff_WLte21_S == DISABLE)
					{
						Sts->FwdAmpOffCase_WLte21_S = PauUsrOff; // __USER
					}
					else
					{
						
						if ((Sts->PauSwSts.WLte21_S != ENABLE) && (g_SysSts->PsuSts.FirstReciveFlag == TRUE))
						{
							Sts->FwdAmpOffCase_WLte21_S	= PauSubPwrSw;
						}
						else
						{
								 if (g_SysSts->AmpSts.CellSleepModeEnter[PAU_WLTE21_S_INX] == ENABLE)	Sts->FwdAmpOffCase_WLte21_S = PauCellSleepMode;		//2020-06-05 20pncr		//2020-04-16 20pncr
							else if (g_SysSts->SDSts.SdStep_DigBD == _ShutDown) Sts->FwdAmpOffCase_WLte21_S = PauDigitalBoard; 
							else if (g_SysSts->SDSts.SdStep_PD    == _ShutDown)	Sts->FwdAmpOffCase_WLte21_S = PauPdFail; 
							else if ( ((g_SysSts->AmpSts.PauAutoOffMode[PAU_AUTO_INDEX_WLTE21].SisoOffFlag == TRUE) && 
							           (g_SysSts->AmpSts.PauAutoOffMode[PAU_AUTO_INDEX_WLTE21].SisoOffStsFlag == TRUE) ) )
				            {
							    Sts->FwdAmpOffCase_WLte21_S = PauDevAutoShutDn;
    						}
							else if (Get_DeviceFailAlarm_SD(PAU_WLTE21_S_INX) == TRUE) Sts->FwdAmpOffCase_WLte21_S = PauDevAutoShutDn;		//2017-03-08
							else if (Get_LocalAlarm_SD(PAU_WLTE21_S_INX) == TRUE) Sts->FwdAmpOffCase_WLte21_S = PauPllUnlock;		//2017-01-24 tnl
							else												Sts->FwdAmpOffCase_WLte21_S = RetOffCause(Ptr->Amp_Alarm.Bit.DisableCause);
						}
					}				
				}
				//else Sts->AmpOffCase_WLte21_S	= RetOffCause(Ptr->Amp_Alarm2.Bit.DisableCause);
			}

		}
		else
		{
			if(Sts->IRoAlm.FwdAmpOnOff_WLte21_S) // Off
			{
				if(Sts->FwdAmpOnOff_WLte21_S == DISABLE)
				{
					Sts->FwdAmpOffCase_WLte21_S = PauUsrOff; // __USER
				}
				else
				{
					if ((Sts->PauSwSts.WLte21_S != ENABLE) && (g_SysSts->PsuSts.FirstReciveFlag == TRUE))
					{
						Sts->FwdAmpOffCase_WLte21_S	= PauSubPwrSw;
					}
					else
					{
						 	 if (g_SysSts->AmpSts.CellSleepModeEnter[PAU_WLTE21_S_INX] == ENABLE)	Sts->FwdAmpOffCase_WLte21_S = PauCellSleepMode;		//2020-06-05 20pncr	//2020-04-16 20pncr
						else if (g_SysSts->SDSts.SdStep_DigBD == _ShutDown) Sts->FwdAmpOffCase_WLte21_S = PauDigitalBoard; 
						else if (g_SysSts->SDSts.SdStep_PD    == _ShutDown)	Sts->FwdAmpOffCase_WLte21_S = PauPdFail; 
						else if ( ((g_SysSts->AmpSts.PauAutoOffMode[PAU_AUTO_INDEX_WLTE21].SisoOffFlag == TRUE) && 
						           (g_SysSts->AmpSts.PauAutoOffMode[PAU_AUTO_INDEX_WLTE21].SisoOffStsFlag == TRUE) ) )
						{
						      Sts->FwdAmpOffCase_WLte21_S = PauDevAutoShutDn; 
						}
						else if (Get_DeviceFailAlarm_SD(PAU_WLTE21_S_INX) == TRUE) Sts->FwdAmpOffCase_WLte21_S = PauDevAutoShutDn;		//2017-03-08
						else if (Get_LocalAlarm_SD(PAU_WLTE21_S_INX) == TRUE) Sts->FwdAmpOffCase_WLte21_S = PauPllUnlock;		//2017-01-24 tnl
						else 						   						Sts->FwdAmpOffCase_WLte21_S = RetOffCause(Ptr->Amp_Alarm.Bit.DisableCause);
					}
				}
			}
			//else Sts->AmpOffCase_WLte21_S	= RetOffCause(Ptr->Amp_Alarm2.Bit.DisableCause);
		}

		//Agent_Unlock();	

#if 0

		//if((BattExtModeStep == BATT_AC_ALM_CHECK) && (MimoStandbyModeLteStep == MIMO_STANDBY_MODE_INIT_CHECK) && (AmdStandbyModeStep == AMP_STANDBY_MODE_INIT_CHECK)) (g_SysSts->AmpSts.AmdStandbyModeStep == AMP_STANDBY_MODE_INIT_CHECK)		//Alarm Mask 泥섎━.
		{
			if ((Sts->FwdAmpOffCase_WLte21_S == PauUsrOff) && (Sts->IRoAlm.FwdAmpOnOff_WLte21_S != Sts->FwdAmpOnOff_WLte21_S) && (g_AmpPtr[PAU_WLTE21_S_INX].InitSetFlag == TRUE))
			{
				g_PauCtrl[PAU_WLTE21_S_INX].Amp_Ctrl.FwdAmpOnOff = Sts->FwdAmpOnOff_WLte21_S;
				g_PauCtrl[PAU_WLTE21_S_INX].Amp_Ctrl.Flag.FwdAmpOnOff = SET;
			}
		}
		
#endif

		//2016-07-11
		if ((Sts->FwdAmpOffCase_WLte21_S == PauUsrOff) && (Sts->IRoAlm.FwdAmpOnOff_WLte21_S == DISABLE) && (g_AmpPtr[PAU_WLTE21_S_INX].InitSetFlag == TRUE))
		{
			if (Sts->IRoAlm.FwdAmpOnOff_WLte21_S != Sts->FwdAmpOnOff_WLte21_S)
			{
				if (g_SysSts->AmpSts.AmpDiffStsChkCnt[PAU_WLTE21_S_INX]++ > 17)			//300mSec * 17 = About 5.1Sec 
				{
					g_PauCtrl[PAU_WLTE21_S_INX].Amp_Ctrl.FwdAmpOnOff = Sts->FwdAmpOnOff_WLte21_S;
					g_PauCtrl[PAU_WLTE21_S_INX].Amp_Ctrl.Flag.FwdAmpOnOff = SET;
					g_SysSts->AmpSts.AmpDiffStsChkCnt[PAU_WLTE21_S_INX] = 0;
				}
			}
			else
			{
				g_SysSts->AmpSts.AmpDiffStsChkCnt[PAU_WLTE21_S_INX] = 0;
			}
		}

		////////////////////////////////////////////////////////////////////////////////
		// AMP Status
		////////////////////////////////////////////////////////////////////////////////
		// Forward Power
		FwdOutPwrCheck((INT8U *)&Ptr->Amp_Sts.AmpFwdPwr[0], (INT8U *)&Sts->FwdPwr_WLte21_S[0], g_SysSts->AmpSts.PauRealAmpOnOff[PAU_WLTE21_S_INX]);//Sts->IRoAlm.FwdAmpOnOff_WLte21_S);

		if (AmpPwrLimitAlarmCheck((INT8U *)&Sts->FwdPwr_WLte21_S[0], (INT8U *)&Sts->FwdOutUpperLmt_WLte21_S[0], Sts->IRoAlm.FwdOutUpperLmt_WLte21_S, TRUE) == ALARM)		//Upper Lmt Alarm 
		{
			 memcpy((INT8U *)&Sts->A_FwdOutUpperLmt[PAU_WLTE21_S_INX][0], (INT8U *)&Sts->FwdPwr_WLte21_S[0], 2);	//2021-09-24
		}
		else memcpy((INT8U *)&Sts->N_FwdOutUpperLmt[PAU_WLTE21_S_INX][0], (INT8U *)&Sts->FwdPwr_WLte21_S[0], 2);	//2021-09-24

		if (AmpPwrLimitAlarmCheck((INT8U *)&Sts->FwdPwr_WLte21_S[0], (INT8U *)&Sts->FwdOutLowerLmt_WLte21_S[0], Sts->IRoAlm.FwdOutLowerLmt_WLte21_S, FALSE) == ALARM)		//Lower Lmt Alarm 
		{
			 memcpy((INT8U *)&Sts->A_FwdOutLowerLmt[PAU_WLTE21_S_INX][0], (INT8U *)&Sts->FwdPwr_WLte21_S[0], 2);	//2021-09-24
		}
		else memcpy((INT8U *)&Sts->N_FwdOutLowerLmt[PAU_WLTE21_S_INX][0], (INT8U *)&Sts->FwdPwr_WLte21_S[0], 2);	//2021-09-24

		FwdOutCalPwrCheck(PAU_WLTE21_S_INX);	//Forward Out Calculation Power
		// Temp
		AmpTempCheck((INT8U *)&Ptr->Amp_Sts.Temp[0], PAU_WLTE21_S_INX);
		// Retrun Loss
		_0dot1dBToIntegerdotDecimal((INT8U *)&Ptr->Amp_Sts.ReturnLoss, (INT8U *)&Sts->AmpStsRetrunLoss.WLte21_S);
		// Capacity
		Sts->FwdAmpCapability_WLte21_S = ((Ptr->Amp_Sts.Capacity[0] << 8) | Ptr->Amp_Sts.Capacity[1]) / 10;
		// Dc Voltage
		memcpy((INT8U *)&Sts->AmpDcVolt.WLte21_S, 			(INT8U *)&Ptr->Amp_Sts.DcVolt, 2);
		// Vswr	
		memcpy((INT8U *)&Sts->FwdAmpVSWRFail_WLte21_S[0], 			(INT8U *)&Ptr->Amp_Sts.Vswr, 2);
		///////////////////////////////////////////////////////////////////////////////
		// 	Threshold Information
		///////////////////////////////////////////////////////////////////////////////
		_0dot1dBToIntegerdotDecimal((INT8U *)&Ptr->Amp_Threshold.OverTempLmt, 			(INT8U *)&Sts->AmpThresholdOverTempLmt.WLte21_S);
		_0dot1dBToIntegerdotDecimal((INT8U *)&Ptr->Amp_Threshold.OverTempRecoveryLmt, 	(INT8U *)&Sts->AmpThresholdOverTempRecovery.WLte21_S);
		_0dot1dBToIntegerdotDecimal((INT8U *)&Ptr->Amp_Threshold.OverPowerLmt, 			(INT8U *)&Sts->AmpThresholdOverPwrLmt.WLte21_S);
		_0dot1dBToIntegerdotDecimal((INT8U *)&Ptr->Amp_Threshold.ReturnLossLmt, 		(INT8U *)&Sts->AmpThresholdReturnLossLmt.WLte21_S);
		_0dot1dBToIntegerdotDecimal((INT8U *)&Ptr->Amp_Threshold.ReturnLossRecoveryLmt, (INT8U *)&Sts->AmpThresholdReturnLossRecovery.WLte21_S);
		////////////////////////////////////////////////////////////////////////////
		// 	Offset Information
		////////////////////////////////////////////////////////////////////////////
		Sts->FwdPwrOffset.WLte21_S 			= Ptr->Amp_Offset.FwdPwrOffset[1];
 		Sts->AmpFeedBackPwrOffset.WLte21_S 	= Ptr->Amp_Offset.FeedBack0Offset[1];
		Sts->Rvs0InPwrOffset.WLte21_S	 	= RxPwrOffsetCheck((INT8U *)&Ptr->Amp_Offset.Rx0InPwrOffset[0]);
		Sts->Rvs0OutPwrOffset.WLte21_S	 	= RxPwrOffsetCheck((INT8U *)&Ptr->Amp_Offset.Rx0OutPwrOffset[0]);
		memcpy((INT8U *)&Sts->AmpFwdDelayOffset.WLte21_S,  (INT8U *)&Ptr->Amp_Offset.Tx0DelayOffset, 2);
		memcpy((INT8U *)&Sts->AmpRvs0DelayOffset.WLte21_S, (INT8U *)&Ptr->Amp_Offset.Rx0DelayOffset, 2);
		////////////////////////////////////////////////////////////////////////
		// 	TRx Path Alarm
		////////////////////////////////////////////////////////////////////////
//2016-11-08		if ( (g_SysSts->AmpSts.AmdStandbyModeStep != AMP_STANDBY_MODE_INIT_CHECK) && 
//2016-11-08		     (g_SysSts->AmpSts.AmdStandbyAmpEnter[PAU_WLTE21_S_INX] == ENABLE) )
//2016-11-08		{		
//2016-11-08			Sts->IRoAlm.DrvRvsAmpOnOff_WLte21_S = ENABLE;	//g_SysSts->AmpSts.AmpStandbyModeRvsAmpBpVal[PAU_WLTE21_S_INX];
//2016-11-08		}
//2016-11-08		else
//2016-11-08		{
//2025 pncr 25-12-03			Sts->IRoAlm.DrvRvsAmpOnOff_WLte21_S = Ptr->Amp_TRxPathAlm.Bit.Rx0PathEn;		//Alarm
//2016-11-08		}

		//2025 pncr 25-12-03
		if ((g_SysSts->AmpSts.AmdStandbyAmpEnter[PAU_WLTE21_S_INX] == ENABLE) ||
		    (g_SysSts->AmpSts.MimoStandbyAmpEnter[PAU_WLTE21_S_INX] == ENABLE) ||
		    (g_SysSts->AmpSts.CellSleepModeEnter[PAU_WLTE21_S_INX] == ENABLE) )	
		{
			Sts->IRoAlm.DrvRvsAmpOnOff_WLte21_S = ENABLE;	//
		}	
		else
		{
			Sts->IRoAlm.DrvRvsAmpOnOff_WLte21_S = Ptr->Amp_TRxPathAlm.Bit.Rx0PathEn;		//Alarm
		}
		//
		Sts->DrvRvsAmpOnOff_WLte21_S 			= Ptr->Amp_TRxPathAlm.Bit.Rx0PathEn;		//Rx Amp On/Off Status

		if (g_SysSts->AmpSts.CurrRvsAmp_WLte21 != Sts->IRoAlm.DrvRvsAmpOnOff_WLte21_S)
		{
			g_SysSts->AmpSts.UL_SW_Cnt_WLte21 = 0;
			g_SysSts->AmpSts.CurrRvsAmp_WLte21 = Sts->IRoAlm.DrvRvsAmpOnOff_WLte21_S;
		}

		if (Sts->IRoAlm.DrvRvsAmpOnOff_WLte21_S == ALARM)
		{
			if (g_SysSts->AmpSts.UL_SW_Cnt_WLte21++ > 3)
			{
				g_SysSts->AmpSts.UL_SW_Cnt_WLte21 = 4;
			}
		}
		//FB PLL??
		if (Ptr->Amp_TRxPathAlm.Bit.Fb0PllAlm || Ptr->Amp_TRxPathAlm.Bit.Rx0PllAlm) 	Sts->IRoAlm.LocalFail_WLte21_S = ALARM;
		else 																			Sts->IRoAlm.LocalFail_WLte21_S = NORMAL;
//		Sts->IRoAlm.FwdAmpFail_WLte21_S = Ptr->Amp_TRxPathAlm.Bit.TxDeviceAlm;
		Sts->IRoAlm.RvsAmpFail_WLte21_S = Ptr->Amp_TRxPathAlm.Bit.Rx0DeviceAlm;
		Sts->IRoAlm.RvsOverIn_WLte21_S = Ptr->Amp_TRxPathAlm.Bit.Rx0OverInAlm;
		////////////////////////////////////////////////////////////////////////
		// 	TRx Path Status
		////////////////////////////////////////////////////////////////////////
		//TX
		InitAttBackupCtrl(PAU_WLTE21_S_INX, Ptr->Amp_TRxPathSts.Tx0Attn);		//2018-11-05 WaveAmp issue Att
		Sts->FwdOutAttn_WLte21_S 			= Ptr->Amp_TRxPathSts.Tx0Attn;

		if ( (g_SysSts->AmpSts.TplAttCtrlSetFlag[PAU_WLTE21_S_INX] == TRUE) && 		//2020-04-16 20pncr		
			 (Ptr->Amp_TRxPathSts.Tx0TplAttn != g_PauCtrl[PAU_WLTE21_S_INX].Amp_TRxPath.Tx0TplAttn) )
		{
			g_SysSts->AmpSts.CurTplAttn[PAU_WLTE21_S_INX] = 0xFF;		//Re Control
		}
		
		Sts->FwdOutVariAttn_WLte21_S 		= Ptr->Amp_TRxPathSts.Tx0TplAttn;
		Sts->AmpStsTx0TplAttn.WLte21_S 		= Ptr->Amp_TRxPathSts.Tx0TplAttn;
		Sts->AmpFwdOffsetAttn.WLte21_S		= Ptr->Amp_TRxPathSts.Tx0OffsetAttn;
//		Sts->FwdTempAttn.WLte21_S			= Ptr->Amp_TRxPathSts.TxTempAttn;			//2016-07-22 ODU
		//FeedBack
		Sts->AmpFeedBackAtt.WLte21_S 		= Ptr->Amp_TRxPathSts.Fb0Attn;
		Sts->AmpFeedBackTempAtt.WLte21_S 	= Ptr->Amp_TRxPathSts.Fb0TempAttn;
		Sts->AmpFeedBackAttOffset.WLte21_S 	= Ptr->Amp_TRxPathSts.Fb0OffsetAttn;
		memcpy((INT8U *)&Sts->AmpFeedBackPwr.WLte21_S[0], (INT8U *)&Ptr->Amp_TRxPathSts.Fb0Pwr[0], 2);
		//Tx0 Pll Freq x
		//Rx0
		_0dot1dBToIntegerdotDecimal((INT8U *)&Ptr->Amp_TRxPathSts.Rx0OutPwr, 	(INT8U *)&Sts->Rvs0OutPwr.WLte21_S);
		_0dot1dBToIntegerdotDecimal((INT8U *)&Ptr->Amp_TRxPathSts.Rx0InPwr, 	(INT8U *)&Sts->Rvs0InPwr.WLte21_S);

#if 0	//2021-09-24:11-25	//2021-09-24
		// Rssi
		memcpy((INT8U *)&Sts->Rssi_WLte21_S[0], (INT8U *)&Sts->Rvs0InPwr.WLte21_S[0], 2);
		if (AmpPwrLimitAlarmCheck((INT8U *)&Sts->Rvs0InPwr.WLte21_S[0], (INT8U *)&Sts->Rssi_High_WLte21_S[0], Sts->IRoAlm.Rssi_High_WLte21_S, TRUE) == ALARM)		//Upper Lmt Alarm 
		{
			 memcpy((INT8U *)&Sts->A_Rssi_High_WLte21_S[0], (INT8U *)&Sts->Rvs0InPwr.WLte21_S[0], 2);
		}
		else memcpy((INT8U *)&Sts->N_Rssi_High_WLte21_S[0], (INT8U *)&Sts->Rvs0InPwr.WLte21_S[0], 2);
#endif /* NEVER */

		
		_0dot1dBToIntegerdotDecimal((INT8U *)&Ptr->Amp_TRxPathSts.Rx0AlcLvl, 	(INT8U *)&Sts->Rvs0InALCLvl.WLte21_S);
		_0dot1dBToIntegerdotDecimal((INT8U *)&Ptr->Amp_TRxPathSts.Rx0SDLvl, 	(INT8U *)&Sts->Rvs0SDLvl.WLte21_S);
		Sts->Rvs0Attn.WLte21_S				= Ptr->Amp_TRxPathSts.Rx0Attn;
		Sts->Rvs0OffsetAttn.WLte21_S		= Ptr->Amp_TRxPathSts.Rx0OffsetAttn;
		//Sts->Rvs0TempAttn.WLte21_S		= Ptr->Amp_TRxPathSts.RxTempAttn;			//2016-07-22 ODU
		Sts->AmpStsRvs0AlcAttn.WLte21_S		= Ptr->Amp_TRxPathSts.Rx0AlcAttn;
		Sts->RvsGainBalance_Lte21_S			= Ptr->Amp_TRxPathSts.Rx0GainBalance / 2;	//2016-11-09 Amp 0.5Stemp		//amp 1Step, GUI 1Step
		Sts->Rvs0InALCOnOff.WLte21_S		= Ptr->Amp_TRxPathSts.Rx0AlcOnOff;
		Sts->RvsGainBalanceOnOff.WLte21_S = Ptr->Amp_TRxPathSts.Rx0GainBalanceOnOff;	//Step

		memcpy((INT8U *)&Sts->AmpFeedBackPllFreq.WLte21_S, 	(INT8U *)&Ptr->Amp_TRxPathSts.Fb0PllFreq, 		4);
		memcpy((INT8U *)&Sts->AmpStsRx0PllFreq.WLte21_S, 	(INT8U *)&Ptr->Amp_TRxPathSts.Rx0PllFreq, 		4);
		memcpy((INT8U *)&Sts->AmpStsRx0DetVolt.WLte21_S, 	(INT8U *)&Ptr->Amp_TRxPathSts.Rx0PwrVoltage,	2);
		//CW
		if (Ptr->Amp_TRxPathSts.Cw0OnOff == ENABLE)
		{
			CwFreqVal = CwFreqUpdate(PAU_WLTE21_S_INX, (INT8U *)&Ptr->Amp_TRxPathSts.Cw0PllFreq[0]);
			if (CwFreqVal == CW_LTE21) 
			{
				//memcpy((INT8U *)&Sts->CW0Freq_Lte21_S[0], (INT8U *)&Ptr->Amp_TRxPathSts.CwPllFreq[0], 4);
				Sts->CWOnOff_Lte21_S = ENABLE;
				Sts->CWOnOff_3G_S = DISABLE;
			}
			else if (CwFreqVal == CW_WCDMA) 
			{
				//memcpy((INT8U *)&Sts->CW0Freq_Lte21_S[0], (INT8U *)&Ptr->Amp_TRxPathSts.CwPllFreq[0], 4);
				Sts->CWOnOff_3G_S = ENABLE;
				Sts->CWOnOff_Lte21_S = DISABLE;
			}
			else
			{
				//memcpy((INT8U *)&Sts->CWFreq_3G_S[0], (INT8U *)&Ptr->Amp_TRxPathSts.Cw0PllFreq[0], 4);
				Sts->CWOnOff_3G_S = DISABLE;
				Sts->CWOnOff_Lte21_S = DISABLE;

				g_PauCtrl[PAU_WLTE21_S_INX].Amp_TRxPath.Cw0OnOff = DISABLE;		
				g_PauCtrl[PAU_WLTE21_S_INX].Amp_TRxPath.Flag.Cw0OnOff = SET;		
			}
		}
		else
		{
			Sts->CWOnOff_3G_S = DISABLE;
			Sts->CWOnOff_Lte21_S = DISABLE;
		}
#if 0
		fw_dbgf( D_PRO_CK, VT_RED "Siso [%d]\n" VT_END, (Ptr->Amp_TRxPathSts.CwPllFreq[0]<<24) |
														(Ptr->Amp_TRxPathSts.CwPllFreq[1]<<16) |
														(Ptr->Amp_TRxPathSts.CwPllFreq[2]<<8) |
														(Ptr->Amp_TRxPathSts.CwPllFreq[3]));		
#endif
		
		//

#ifdef NEVER
//		Sts->TempCompOnOff.WLte21_S 		= Ptr->Amp_TRxPathSts.TempCompOnOff;	//2016-07-22 ODU
		if (Sts->TempCompOnOff[PAU_WLTE21_S_INX] != Ptr->Amp_TRxPathSts.TempCompOnOff)
		{
			g_PauCtrl[PAU_WLTE21_S_INX].Amp_TRxPath.TempCompOnOff 	   = Sts->TempCompOnOff[PAU_WLTE21_S_INX];
			g_PauCtrl[PAU_WLTE21_S_INX].Amp_TRxPath.Flag.TempCompOnOff = SET;
		}
#endif /* NEVER */

		g_SysSts->AmpSts.PauSdOnOff[PAU_WLTE21_S_INX] = Ptr->Amp_TRxPathSts.AutoSDOnOff;
		if (g_IRoSts->AutoSDOnOff != Ptr->Amp_TRxPathSts.AutoSDOnOff)
		{
			g_PauCtrl[PAU_WLTE21_S_INX].Amp_TRxPath.AutoSDOnOff = g_IRoSts->AutoSDOnOff;
			g_PauCtrl[PAU_WLTE21_S_INX].Amp_TRxPath.Flag.AutoSDOnOff = SET;
		}
		
		Sts->AmpAttPairOnOff.WLte21_S		= Ptr->Amp_TRxPathSts.AttnPariOnOff;
		memcpy((INT8U *)&Sts->AmpDlState_WLte21_S[0], 	(INT8U *)&Ptr->Amp_TRxPathSts.AmpFwDlState[0], 2);

		g_SysSts->AmpSts.Pau1stAttnRecv[PAU_WLTE21_S_INX] = TRUE;
		
		if(g_SysSts->AmpSts.PauComCheckCnt[PAU_WLTE21_S_INX]++ > 2)
		{
			g_SysSts->AmpSts.TPLCheckFalg[PAU_WLTE21_S_INX] = TRUE;
		}
	}

	else if ( (nPtr->Index == PAU_WLTE21_M_INX) && (AmpUseFlagReturnFunc(PAU_WLTE21_M_INX)) )
	{
		CheckFlag = TRUE;
		////////////////////// WCDMA/LTE 21 MIMO ///////////////////////////////////////////////////////////////////////////////////////////////
		////////////////////////////////////////////////////////////////////////////
		// AMP Alarm
		////////////////////////////////////////////////////////////////////////////
		//Sts->IRoAlm.FwdAmpOnOff_WLte21_M 		= Ptr->Amp_Alarm.Bit.EnableStatus;
		if (g_SysSts->RvsDigPwrPayLoadOffFlagCnt[PAU_WLTE21_M_INX] > 0) g_SysSts->RvsDigPwrPayLoadOffFlagCnt[PAU_WLTE21_M_INX]--;		//2018-10-08 UDA
		//2018-10-08 UDA

		//2021-09-24:11-25
		if ( (g_IRoSts->WcdmaUse == _USE) && (g_IRoSts->Lte21MimoUse == _USE) )
		{
			if ( (g_SysSts->RssiPayLoadCtrlSts[PAU_3G_M_PATH_INX] < RSSI_PAYLOAD_RECOVERY_WAIT_TIME) && 
			     (g_SysSts->RssiPayLoadCtrlSts[PAU_LTE21_M_PATH_INX] < RSSI_PAYLOAD_RECOVERY_WAIT_TIME) )
			     RssiPayloaOff = ALARM;
			else
			     RssiPayloaOff = NORMAL;					
		}
		else if (g_IRoSts->Lte21MimoUse == _USE)
		{	
			if (g_SysSts->RssiPayLoadCtrlSts[PAU_LTE21_M_PATH_INX] < RSSI_PAYLOAD_RECOVERY_WAIT_TIME) 	RssiPayloaOff = ALARM;
			else																				 		RssiPayloaOff = NORMAL;					
		}		
		else if (g_IRoSts->WcdmaUse == _USE)
		{
			if (g_SysSts->RssiPayLoadCtrlSts[PAU_3G_M_PATH_INX] < RSSI_PAYLOAD_RECOVERY_WAIT_TIME) 	RssiPayloaOff = ALARM;
			else																				 	RssiPayloaOff = NORMAL;					
		}
		
		
		//2021-09-24 RssiPayLoadCtrlSts	
		if ((Pd_Dig_Alm_Check() == ALARM)	|| //( (Pd_Dig_Alm_Check() == ALARM) || (g_SysSts->AmpSts.RvsDigPwrPayLoadOffFlag[PAU_WLTE21_M_INX] == TRUE) )
 		    (g_SysSts->RvsDigPwrPayLoadOffFlagCnt[PAU_WLTE21_M_INX] > 0) ||
			(RssiPayloaOff == ALARM ) ||	
		    (g_SysSts->AmpSts.AmdStandbyAmpEnter[PAU_WLTE21_M_INX] == ENABLE) ||
		    (g_SysSts->AmpSts.MimoStandbyAmpEnter[PAU_WLTE21_M_INX] == ENABLE) ||
		   (g_SysSts->AmpSts.CellSleepModeEnter[PAU_WLTE21_M_INX] == ENABLE) )	//2020-06-05 2pncr		|| (g_SysSts->AmpSts.AsmSchModeEnterFlag[PAU_WLTE21_M_INX] == TRUE) )				//2020-04-16 20pncr
		{
			//Sts->IRoAlm.FwdAmpOnOff_WLte21_M 		= Ptr->Amp_Alarm.Bit.EnableStatus;
			Sts->IRoAlm.FwdAmpOnOff_WLte21_M 		= ENABLE;	//2021-09-24
		}
		else
		{
			Sts->IRoAlm.FwdAmpOnOff_WLte21_M 		= Ptr->Amp_Alarm.Bit.EnableStatus;
		}				
		g_SysSts->AmpSts.PauRealAmpOnOff[PAU_WLTE21_M_INX] = Ptr->Amp_Alarm.Bit.EnableStatus;
		Sts->IRoAlm.FwdAmpHighTempFail_WLte21_M	= Ptr->Amp_Alarm.Bit.HighTempAlarm;
		Sts->IRoAlm.FwdAmpDCFail_WLte21_M		= Ptr->Amp_Alarm.Bit.DCFailAlarm;
		Sts->IRoAlm.FwdAmpVSWRFail_WLte21_M		= Ptr->Amp_Alarm.Bit.VSWRAlarm;
		Sts->IRoAlm.FwdAmpOvrPwrFail_WLte21_M	= Ptr->Amp_Alarm.Bit.OverPwrAlarm;
		
		Sts->IRoAlm.FwdAmpDeviceFail_WLte21_M	= Ptr->Amp_Alarm.Bit.DeviceFail;

#if 0
		if (g_SysSts->AmpSts.DL_SW_Step_WLte21 == DL_SW_END)
		{
			Sts->IRoAlm.FwdAmpDeviceFail_WLte21_M	= ALARM;		
		}
		else
		{
			Sts->IRoAlm.FwdAmpDeviceFail_WLte21_M	= Ptr->Amp_Alarm.Bit.DeviceFail;
		}

		if (g_SysSts->AmpSts.CurrDeviceAlarm_WLte21 != Sts->IRoAlm.FwdAmpDeviceFail_WLte21_M)
		{
			g_SysSts->AmpSts.DL_SW_Cnt_WLte21 = 0;
			g_SysSts->AmpSts.CurrDeviceAlarm_WLte21 = Sts->IRoAlm.FwdAmpDeviceFail_WLte21_M;
		}
		else
		{
			if (Sts->IRoAlm.FwdAmpDeviceFail_WLte21_M == ALARM)
			{
				if (g_SysSts->AmpSts.DL_SW_Cnt_WLte21++ > 3)
				{
					g_SysSts->AmpSts.DL_SW_Cnt_WLte21 = 4;
				}
			}
		}
#endif

		//Agent_Lock();
		if ((g_SysSts->AmpSts.BattExtModeStep != BATT_AC_ALM_CHECK) || (g_SysSts->AmpSts.MimoStandbyModeLte21Step >= MIMO_STANDBY_MODE_ON_LEVEL_CHECK)  || (g_SysSts->AmpSts.AmdStandbyModeStep != AMP_STANDBY_MODE_INIT_CHECK) || (Get_CellSleepModeStep(PAU_WLTE21_M_INX) == TRUE) ) //2020-06-05 20pncr			//2020-04-16 20pncr	)	//2020-04-16 20pncr		//Alarm Mask 泥섎━.
		{
			if ((g_SysSts->AmpSts.BattExtAmpOnOffBp[PAU_WLTE21_M_INX] == ENABLE ) || (g_SysSts->AmpSts.AmdStandbyAmpOnOffBp[PAU_WLTE21_M_INX] == ENABLE))		//2014-02-09
			{
				Sts->IRoAlm.FwdAmpOnOff_WLte21_M = ENABLE;
				
				if ((Ptr->Amp_Alarm.Bit.EnableStatus == ENABLE) && (g_SysSts->AmpSts.AmdStandbyAmpOnOffBp[PAU_WLTE21_M_INX] == ENABLE) && (Get_AmpStandbyModeStep() != AMP_STANDBY_MODE_INIT_CHECK) && (Get_CellSleepModeStep(PAU_WLTE21_M_INX) == FALSE))	//2020-06-05 20pncr				//2020-04-16 20pncr		(g_SysSts->AmpSts.AmdStandbyModeStep != AMP_STANDBY_MODE_INIT_CHECK))
				{
					g_SysSts->AmpSts.currAmpStandbyModePath.PAU_LTE21_M = ~Sts->AmpStandbyModePath.PAU_LTE21_M;
				}
			}
			else
			{
				if(Sts->IRoAlm.FwdAmpOnOff_WLte21_M) // Off
				{
					if(Sts->FwdAmpOnOff_WLte21_M == DISABLE)
					{
						Sts->FwdAmpOffCase_WLte21_M = PauUsrOff; // __USER
					}
					else
					{
						if ((Sts->PauSwSts.WLte21_M != ENABLE) && (g_SysSts->PsuSts.FirstReciveFlag == TRUE))
						{
							Sts->FwdAmpOffCase_WLte21_M	= PauSubPwrSw;
						}
						else
						{
							  	 if (g_SysSts->AmpSts.CellSleepModeEnter[PAU_WLTE21_M_INX] == ENABLE)	Sts->FwdAmpOffCase_WLte21_M = PauCellSleepMode;		//2020-06-05 20pncr	//2020-04-16 20pncr
							else if (g_SysSts->SDSts.SdStep_DigBD == _ShutDown) Sts->FwdAmpOffCase_WLte21_M = PauDigitalBoard; 
							else if (g_SysSts->SDSts.SdStep_PD    == _ShutDown)	Sts->FwdAmpOffCase_WLte21_M = PauPdFail; 
							else if ( ((g_SysSts->AmpSts.PauAutoOffMode[PAU_AUTO_INDEX_WLTE21].MimoOffFlag == TRUE) && 
							           (g_SysSts->AmpSts.PauAutoOffMode[PAU_AUTO_INDEX_WLTE21].MimoOffStsFlag == TRUE) ) )
							{
							          											Sts->FwdAmpOffCase_WLte21_M = PauDevAutoShutDn; 
  							}
							else if (Get_DeviceFailAlarm_SD(PAU_WLTE21_M_INX) == TRUE) Sts->FwdAmpOffCase_WLte21_M = PauDevAutoShutDn;		//2017-03-08
							else if (Get_LocalAlarm_SD(PAU_WLTE21_M_INX) == TRUE) Sts->FwdAmpOffCase_WLte21_M = PauPllUnlock;		//2017-01-24 tnl
							else												Sts->FwdAmpOffCase_WLte21_M = RetOffCause(Ptr->Amp_Alarm.Bit.DisableCause);
						}
					}				
				}
				//else Sts->AmpOffCase_WLte21_M	= RetOffCause(Ptr->Amp_Alarm2.Bit.DisableCause);
			}

		}
		else
		{
			if(Sts->IRoAlm.FwdAmpOnOff_WLte21_M) // Off
			{
				if(Sts->FwdAmpOnOff_WLte21_M == DISABLE)
				{
					Sts->FwdAmpOffCase_WLte21_M = PauUsrOff; // __USER
				}
				else
				{
					if ((Sts->PauSwSts.WLte21_M != ENABLE) && (g_SysSts->PsuSts.FirstReciveFlag == TRUE))
					{
						Sts->FwdAmpOffCase_WLte21_M	= PauSubPwrSw;
					}
					else
					{
						 	 if (g_SysSts->AmpSts.CellSleepModeEnter[PAU_WLTE21_M_INX] == ENABLE)	Sts->FwdAmpOffCase_WLte21_M = PauCellSleepMode;		//2020-06-05 20pncr	//2020-04-16 20pncr
						else if (g_SysSts->SDSts.SdStep_DigBD == _ShutDown) Sts->FwdAmpOffCase_WLte21_M = PauDigitalBoard; 
						else if (g_SysSts->SDSts.SdStep_PD    == _ShutDown)	Sts->FwdAmpOffCase_WLte21_M = PauPdFail; 
						else if ( ((g_SysSts->AmpSts.PauAutoOffMode[PAU_AUTO_INDEX_WLTE21].MimoOffFlag == TRUE) && 
						           (g_SysSts->AmpSts.PauAutoOffMode[PAU_AUTO_INDEX_WLTE21].MimoOffStsFlag == TRUE) ) )
						{
						          											Sts->FwdAmpOffCase_WLte21_M = PauDevAutoShutDn; 
						}
						else if (Get_DeviceFailAlarm_SD(PAU_WLTE21_M_INX) == TRUE) Sts->FwdAmpOffCase_WLte21_M = PauDevAutoShutDn;		//2017-03-08
						else if (Get_LocalAlarm_SD(PAU_WLTE21_M_INX) == TRUE) Sts->FwdAmpOffCase_WLte21_M = PauPllUnlock;		//2017-01-24 tnl
						else 						   						Sts->FwdAmpOffCase_WLte21_M = RetOffCause(Ptr->Amp_Alarm.Bit.DisableCause);
					}
				}
			}
			//else Sts->AmpOffCase_WLte21_M	= RetOffCause(Ptr->Amp_Alarm2.Bit.DisableCause);
		}

		//Agent_Unlock();	

		//2016-07-11
		if ((g_SysSts->AmpSts.BattExtModeStep == BATT_AC_ALM_CHECK) && (g_SysSts->AmpSts.MimoStandbyModeLte21Step == MIMO_STANDBY_MODE_INIT_CHECK) && (g_SysSts->AmpSts.AmdStandbyModeStep == AMP_STANDBY_MODE_INIT_CHECK))
		{
			if ((Sts->FwdAmpOffCase_WLte21_M == PauUsrOff) && (Sts->IRoAlm.FwdAmpOnOff_WLte21_M == DISABLE) && (g_AmpPtr[PAU_WLTE21_M_INX].InitSetFlag == TRUE))
			{
				if (Sts->IRoAlm.FwdAmpOnOff_WLte21_M != Sts->FwdAmpOnOff_WLte21_M)
				{
					if (g_SysSts->AmpSts.AmpDiffStsChkCnt[PAU_WLTE21_M_INX]++ > 17)			//300mSec * 17 = About 5.1Sec 
					{
						g_PauCtrl[PAU_WLTE21_M_INX].Amp_Ctrl.FwdAmpOnOff = Sts->FwdAmpOnOff_WLte21_M;
						g_PauCtrl[PAU_WLTE21_M_INX].Amp_Ctrl.Flag.FwdAmpOnOff = SET;
						g_SysSts->AmpSts.AmpDiffStsChkCnt[PAU_WLTE21_M_INX] = 0;
					}
				}
				else
				{
					g_SysSts->AmpSts.AmpDiffStsChkCnt[PAU_WLTE21_M_INX] = 0;
				}
			}
		}


		////////////////////////////////////////////////////////////////////////////////
		// AMP Status
		////////////////////////////////////////////////////////////////////////////////
		// Forward Power
		FwdOutPwrCheck((INT8U *)&Ptr->Amp_Sts.AmpFwdPwr[0], (INT8U *)&Sts->FwdPwr_WLte21_M[0], g_SysSts->AmpSts.PauRealAmpOnOff[PAU_WLTE21_M_INX]);//Sts->IRoAlm.FwdAmpOnOff_WLte21_M);

		if (AmpPwrLimitAlarmCheck((INT8U *)&Sts->FwdPwr_WLte21_M[0], (INT8U *)&Sts->FwdOutUpperLmt_WLte21_M[0], Sts->IRoAlm.FwdOutUpperLmt_WLte21_M, TRUE) == ALARM)		//Upper Lmt Alarm 
		{
			 memcpy((INT8U *)&Sts->A_FwdOutUpperLmt[PAU_WLTE21_M_INX][0], (INT8U *)&Sts->FwdPwr_WLte21_M[0], 2);	//2021-09-24
		}
		else memcpy((INT8U *)&Sts->N_FwdOutUpperLmt[PAU_WLTE21_M_INX][0], (INT8U *)&Sts->FwdPwr_WLte21_M[0], 2);	//2021-09-24

		if (AmpPwrLimitAlarmCheck((INT8U *)&Sts->FwdPwr_WLte21_M[0], (INT8U *)&Sts->FwdOutLowerLmt_WLte21_M[0], Sts->IRoAlm.FwdOutLowerLmt_WLte21_M, FALSE) == ALARM)		//Lower Lmt Alarm 
		{
			 memcpy((INT8U *)&Sts->A_FwdOutLowerLmt[PAU_WLTE21_M_INX][0], (INT8U *)&Sts->FwdPwr_WLte21_M[0], 2);	//2021-09-24
		}
		else memcpy((INT8U *)&Sts->N_FwdOutLowerLmt[PAU_WLTE21_M_INX][0], (INT8U *)&Sts->FwdPwr_WLte21_M[0], 2);	//2021-09-24

		FwdOutCalPwrCheck(PAU_WLTE21_M_INX);	//Forward Out Calculation Power
		// Temp
		AmpTempCheck((INT8U *)&Ptr->Amp_Sts.Temp[0], PAU_WLTE21_M_INX);
		// Retrun Loss
		_0dot1dBToIntegerdotDecimal((INT8U *)&Ptr->Amp_Sts.ReturnLoss, (INT8U *)&Sts->AmpStsRetrunLoss.WLte21_M);
		// Capacity
		Sts->FwdAmpCapability_WLte21_M = ((Ptr->Amp_Sts.Capacity[0] << 8) | Ptr->Amp_Sts.Capacity[1]) / 10;
		// Dc Voltage
		memcpy((INT8U *)&Sts->AmpDcVolt.WLte21_M, 			(INT8U *)&Ptr->Amp_Sts.DcVolt, 2);
		// Vswr	
		memcpy((INT8U *)&Sts->FwdAmpVSWRFail_WLte21_M[0], 			(INT8U *)&Ptr->Amp_Sts.Vswr, 2);

		///////////////////////////////////////////////////////////////////////////////
		// 	Threshold Information
		///////////////////////////////////////////////////////////////////////////////
		_0dot1dBToIntegerdotDecimal((INT8U *)&Ptr->Amp_Threshold.OverTempLmt, 			(INT8U *)&Sts->AmpThresholdOverTempLmt.WLte21_M);
		_0dot1dBToIntegerdotDecimal((INT8U *)&Ptr->Amp_Threshold.OverTempRecoveryLmt, 	(INT8U *)&Sts->AmpThresholdOverTempRecovery.WLte21_M);
		_0dot1dBToIntegerdotDecimal((INT8U *)&Ptr->Amp_Threshold.OverPowerLmt, 			(INT8U *)&Sts->AmpThresholdOverPwrLmt.WLte21_M);
		_0dot1dBToIntegerdotDecimal((INT8U *)&Ptr->Amp_Threshold.ReturnLossLmt, 		(INT8U *)&Sts->AmpThresholdReturnLossLmt.WLte21_M);
		_0dot1dBToIntegerdotDecimal((INT8U *)&Ptr->Amp_Threshold.ReturnLossRecoveryLmt, (INT8U *)&Sts->AmpThresholdReturnLossRecovery.WLte21_M);
		////////////////////////////////////////////////////////////////////////////
		// 	Offset Information
		////////////////////////////////////////////////////////////////////////////
		Sts->FwdPwrOffset.WLte21_M = Ptr->Amp_Offset.FwdPwrOffset[1];
	 	Sts->AmpFeedBackPwrOffset.WLte21_M 	= Ptr->Amp_Offset.FeedBack0Offset[1];
		Sts->Rvs0InPwrOffset.WLte21_M	 	= RxPwrOffsetCheck((INT8U *)&Ptr->Amp_Offset.Rx0InPwrOffset[0]);
		Sts->Rvs0OutPwrOffset.WLte21_M	 	= RxPwrOffsetCheck((INT8U *)&Ptr->Amp_Offset.Rx0OutPwrOffset[0]);
		memcpy((INT8U *)&Sts->AmpFwdDelayOffset.WLte21_M,  (INT8U *)&Ptr->Amp_Offset.Tx0DelayOffset, 2);
		memcpy((INT8U *)&Sts->AmpRvs0DelayOffset.WLte21_M, (INT8U *)&Ptr->Amp_Offset.Rx0DelayOffset, 2);
		////////////////////////////////////////////////////////////////////////
		// 	TRx Path  Alarm
		////////////////////////////////////////////////////////////////////////
//2016-11-08		if ( (g_SysSts->AmpSts.AmdStandbyModeStep != AMP_STANDBY_MODE_INIT_CHECK) && 
//2016-11-08		     (g_SysSts->AmpSts.AmdStandbyAmpEnter[PAU_WLTE21_M_INX] == ENABLE) )
//2016-11-08		{		
//2016-11-08			Sts->IRoAlm.DrvRvsAmpOnOff_WLte21_M = ENABLE;	//g_SysSts->AmpSts.AmpStandbyModeRvsAmpBpVal[PAU_WLTE21_M_INX];
//2016-11-08		}
//2016-11-08		else
//2016-11-08		{
//2025 pncr 25-12-03			Sts->IRoAlm.DrvRvsAmpOnOff_WLte21_M = Ptr->Amp_TRxPathAlm.Bit.Rx0PathEn;		//Alarm
//2016-11-08		}		
		//2025 pncr 25-12-03
		if ((g_SysSts->AmpSts.AmdStandbyAmpEnter[PAU_WLTE21_M_INX] == ENABLE) ||
		    (g_SysSts->AmpSts.MimoStandbyAmpEnter[PAU_WLTE21_M_INX] == ENABLE) ||
		    (g_SysSts->AmpSts.CellSleepModeEnter[PAU_WLTE21_M_INX] == ENABLE) )	
		{
			Sts->IRoAlm.DrvRvsAmpOnOff_WLte21_M = ENABLE;	//
		}	
		else
		{
			Sts->IRoAlm.DrvRvsAmpOnOff_WLte21_M = Ptr->Amp_TRxPathAlm.Bit.Rx0PathEn;		//Alarm
		}
		//

		Sts->DrvRvsAmpOnOff_WLte21_M 		= Ptr->Amp_TRxPathAlm.Bit.Rx0PathEn;		//Rx Amp On/Off Status

		if (Ptr->Amp_TRxPathAlm.Bit.Fb0PllAlm || Ptr->Amp_TRxPathAlm.Bit.Rx0PllAlm) 	Sts->IRoAlm.LocalFail_WLte21_M = ALARM;
		else 																			Sts->IRoAlm.LocalFail_WLte21_M = NORMAL;

//		Sts->IRoAlm.FwdAmpFail_WLte21_M = Ptr->Amp_TRxPathAlm.Bit.TxDeviceAlm;
		Sts->IRoAlm.RvsAmpFail_WLte21_M = Ptr->Amp_TRxPathAlm.Bit.Rx0DeviceAlm;
		Sts->IRoAlm.RvsOverIn_WLte21_M 	= Ptr->Amp_TRxPathAlm.Bit.Rx0OverInAlm;
		////////////////////////////////////////////////////////////////////////
		// 	TRx Path Status
		////////////////////////////////////////////////////////////////////////
		//TX
		InitAttBackupCtrl(PAU_WLTE21_M_INX, Ptr->Amp_TRxPathSts.Tx0Attn);		//2018-11-05 WaveAmp issue Att

		if ( (g_SysSts->AmpSts.TplAttCtrlSetFlag[PAU_WLTE21_M_INX] == TRUE) && 		//2020-04-16 20pncr		
			 (Ptr->Amp_TRxPathSts.Tx0TplAttn != g_PauCtrl[PAU_WLTE21_M_INX].Amp_TRxPath.Tx0TplAttn) )
		{
			//fw_dbgf( D_COM_CK, VT_MAGENTA "Recv[%d,%d]\n" VT_END, Ptr->Amp_TRxPathSts.Tx0TplAttn);		//2020-06-05 20pncr
				
			g_SysSts->AmpSts.CurTplAttn[PAU_WLTE21_M_INX] = 0xFF;		//Re Control
		}		
		Sts->FwdOutAttn_WLte21_M 			= Ptr->Amp_TRxPathSts.Tx0Attn;
		Sts->FwdOutVariAttn_WLte21_M 		= Ptr->Amp_TRxPathSts.Tx0TplAttn;
		Sts->AmpStsTx0TplAttn.WLte21_M 		= Ptr->Amp_TRxPathSts.Tx0TplAttn;
		Sts->AmpFwdOffsetAttn.WLte21_M		= Ptr->Amp_TRxPathSts.Tx0OffsetAttn;
//		Sts->FwdTempAttn.WLte21_M			= Ptr->Amp_TRxPathSts.TxTempAttn;			//2016-07-22 ODU 
		//FeedBack
		Sts->AmpFeedBackAtt.WLte21_M 		= Ptr->Amp_TRxPathSts.Fb0Attn;
		Sts->AmpFeedBackTempAtt.WLte21_M 	= Ptr->Amp_TRxPathSts.Fb0TempAttn;
		Sts->AmpFeedBackAttOffset.WLte21_M 	= Ptr->Amp_TRxPathSts.Fb0OffsetAttn;
		memcpy((INT8U *)&Sts->AmpFeedBackPwr.WLte21_M[0], (INT8U *)&Ptr->Amp_TRxPathSts.Fb0Pwr[0], 2);
		//Tx0 Pll Freq x
		//Rx0
		_0dot1dBToIntegerdotDecimal((INT8U *)&Ptr->Amp_TRxPathSts.Rx0OutPwr, 	(INT8U *)&Sts->Rvs0OutPwr.WLte21_M);
		_0dot1dBToIntegerdotDecimal((INT8U *)&Ptr->Amp_TRxPathSts.Rx0InPwr, 	(INT8U *)&Sts->Rvs0InPwr.WLte21_M);
#if 0	//2021-09-24:11-25	//2021-09-24
		// Rssi
		memcpy((INT8U *)&Sts->Rssi_WLte21_M[0], (INT8U *)&Sts->Rvs0InPwr.WLte21_M[0], 2);
		if (AmpPwrLimitAlarmCheck((INT8U *)&Sts->Rvs0InPwr.WLte21_M[0], (INT8U *)&Sts->Rssi_High_WLte21_M[0], Sts->IRoAlm.Rssi_High_WLte21_M, TRUE) == ALARM)		//Upper Lmt Alarm 
		{
			 memcpy((INT8U *)&Sts->A_Rssi_High_WLte21_M[0], (INT8U *)&Sts->Rvs0InPwr.WLte21_M[0], 2);
		}
		else memcpy((INT8U *)&Sts->N_Rssi_High_WLte21_M[0], (INT8U *)&Sts->Rvs0InPwr.WLte21_M[0], 2);
#endif /* NEVER */
		
		_0dot1dBToIntegerdotDecimal((INT8U *)&Ptr->Amp_TRxPathSts.Rx0AlcLvl, 	(INT8U *)&Sts->Rvs0InALCLvl.WLte21_M);
		_0dot1dBToIntegerdotDecimal((INT8U *)&Ptr->Amp_TRxPathSts.Rx0SDLvl, 	(INT8U *)&Sts->Rvs0SDLvl.WLte21_M);
		Sts->Rvs0Attn.WLte21_M				= Ptr->Amp_TRxPathSts.Rx0Attn;
		Sts->Rvs0OffsetAttn.WLte21_M		= Ptr->Amp_TRxPathSts.Rx0OffsetAttn;
		//Sts->Rvs0TempAttn.WLte21_M		= Ptr->Amp_TRxPathSts.RxTempAttn;			//2016-07-22 ODU 
		Sts->AmpStsRvs0AlcAttn.WLte21_M		= Ptr->Amp_TRxPathSts.Rx0AlcAttn;
		Sts->RvsGainBalance_Lte21_M			= Ptr->Amp_TRxPathSts.Rx0GainBalance / 2;	//2016-11-09 Amp 0.5Step	;	//amp 1Step, GUI 1Step
		Sts->Rvs0InALCOnOff.WLte21_M		= Ptr->Amp_TRxPathSts.Rx0AlcOnOff;
		Sts->RvsGainBalanceOnOff.WLte21_M 	= Ptr->Amp_TRxPathSts.Rx0GainBalanceOnOff;	//Step

		memcpy((INT8U *)&Sts->AmpFeedBackPllFreq.WLte21_M, 	(INT8U *)&Ptr->Amp_TRxPathSts.Fb0PllFreq, 4);
		memcpy((INT8U *)&Sts->AmpStsRx0PllFreq.WLte21_M, 	(INT8U *)&Ptr->Amp_TRxPathSts.Rx0PllFreq, 4);
		memcpy((INT8U *)&Sts->AmpStsRx0DetVolt.WLte21_M, 	(INT8U *)&Ptr->Amp_TRxPathSts.Rx0PwrVoltage, 2);
		//CW
		if (Ptr->Amp_TRxPathSts.Cw0OnOff == ENABLE)
		{
			CwFreqVal = CwFreqUpdate(PAU_WLTE21_M_INX, (INT8U *)&Ptr->Amp_TRxPathSts.Cw0PllFreq[0]);
			if (CwFreqVal == CW_LTE21) 
			{
				//memcpy((INT8U *)&Sts->CW0Freq_Lte21_S[0], (INT8U *)&Ptr->Amp_TRxPathSts.CwPllFreq[0], 4);
				Sts->CWOnOff_Lte21_M = ENABLE;
				Sts->CWOnOff_3G_M = DISABLE;
				
			}
			else if (CwFreqVal == CW_WCDMA) 
			{
				//memcpy((INT8U *)&Sts->CW0Freq_Lte21_S[0], (INT8U *)&Ptr->Amp_TRxPathSts.CwPllFreq[0], 4);
				Sts->CWOnOff_3G_M = ENABLE;
				Sts->CWOnOff_Lte21_M = DISABLE;
			}
			else
			{
				//memcpy((INT8U *)&Sts->CWFreq_3G_M[0], (INT8U *)&Ptr->Amp_TRxPathSts.Cw0PllFreq[0], 4);
				Sts->CWOnOff_3G_M = DISABLE;
				Sts->CWOnOff_Lte21_M = DISABLE;

				g_PauCtrl[PAU_WLTE21_M_INX].Amp_TRxPath.Cw0OnOff = DISABLE;		
				g_PauCtrl[PAU_WLTE21_M_INX].Amp_TRxPath.Flag.Cw0OnOff = SET;		
			}
		}
		else
		{
			Sts->CWOnOff_3G_M = DISABLE;
			Sts->CWOnOff_Lte21_M = DISABLE;
		}
#if 0
		fw_dbgf( D_PRO_CK, VT_BLUE "Mimo [%d]\n" VT_END, (Ptr->Amp_TRxPathSts.CwPllFreq[0]<<24) |
														(Ptr->Amp_TRxPathSts.CwPllFreq[1]<<16) |
														(Ptr->Amp_TRxPathSts.CwPllFreq[2]<<8) |
														(Ptr->Amp_TRxPathSts.CwPllFreq[3]));	
#endif
#ifdef NEVER
//		Sts->TempCompOnOff.WLte21_M 		= Ptr->Amp_TRxPathSts.TempCompOnOff;	//2016-07-22 ODU 
		if (Sts->TempCompOnOff[PAU_WLTE21_M_INX] != Ptr->Amp_TRxPathSts.TempCompOnOff)
		{
			g_PauCtrl[PAU_WLTE21_M_INX].Amp_TRxPath.TempCompOnOff 	   = Sts->TempCompOnOff[PAU_WLTE21_M_INX];
			g_PauCtrl[PAU_WLTE21_M_INX].Amp_TRxPath.Flag.TempCompOnOff = SET;
		}
#endif /* NEVER */

		g_SysSts->AmpSts.PauSdOnOff[PAU_WLTE21_M_INX] = Ptr->Amp_TRxPathSts.AutoSDOnOff;
		if (g_IRoSts->AutoSDOnOff != Ptr->Amp_TRxPathSts.AutoSDOnOff)
		{
			g_PauCtrl[PAU_WLTE21_M_INX].Amp_TRxPath.AutoSDOnOff = g_IRoSts->AutoSDOnOff;
			g_PauCtrl[PAU_WLTE21_M_INX].Amp_TRxPath.Flag.AutoSDOnOff = SET;
		}		
		
		Sts->AmpAttPairOnOff.WLte21_M		= Ptr->Amp_TRxPathSts.AttnPariOnOff;
		memcpy((INT8U *)&Sts->AmpDlState_WLte21_M[0], 	(INT8U *)&Ptr->Amp_TRxPathSts.AmpFwDlState[0], 2);

		g_SysSts->AmpSts.Pau1stAttnRecv[PAU_WLTE21_M_INX] = TRUE;
		
		if(g_SysSts->AmpSts.PauComCheckCnt[PAU_WLTE21_M_INX]++ > 2)
		{
			g_SysSts->AmpSts.TPLCheckFalg[PAU_WLTE21_M_INX] = TRUE;
		}

	}
	////////////////////// LTE0.8 SISO ///////////////////////////////////////////////////////////////////////////////////////////////
	else if ((nPtr->Index == PAU_2G_LTE08_S_INX) && (AmpUseFlagReturnFunc(PAU_2G_LTE08_S_INX)))
	{
		CheckFlag = TRUE;
		////////////////////////////////////////////////////////////////////////////
		// AMP Alarm
		////////////////////////////////////////////////////////////////////////////
		//Sts->IRoAlm.FwdAmpOnOff_2G_Lte08_S 		= Ptr->Amp_Alarm.Bit.EnableStatus;
		if (g_SysSts->RvsDigPwrPayLoadOffFlagCnt[PAU_2G_LTE08_S_INX] > 0) g_SysSts->RvsDigPwrPayLoadOffFlagCnt[PAU_2G_LTE08_S_INX]--;		//2018-10-08 UDA
		//2018-10-08 UDA
//2021-09-24 RssiPayLoadCtrlSts	
		if ((Pd_Dig_Alm_Check() == ALARM) || //( (Pd_Dig_Alm_Check() == ALARM) || (g_SysSts->AmpSts.RvsDigPwrPayLoadOffFlag[PAU_LTE08_M_INX] == TRUE) )
		    (g_SysSts->RvsDigPwrPayLoadOffFlagCnt[PAU_2G_LTE08_S_INX] > 0) ||
	  		(g_SysSts->RssiPayLoadCtrlSts[PAU_2G_LTE08_S_INX] < RSSI_PAYLOAD_RECOVERY_WAIT_TIME) ||
		    (g_SysSts->AmpSts.AmdStandbyAmpEnter[PAU_2G_LTE08_S_INX] == ENABLE) ||
		    (g_SysSts->AmpSts.MimoStandbyAmpEnter[PAU_2G_LTE08_S_INX] == ENABLE) ||
		   (g_SysSts->AmpSts.CellSleepModeEnter[PAU_2G_LTE08_S_INX] == ENABLE) )	//2020-06-05 2pncr		|| (g_SysSts->AmpSts.AsmSchModeEnterFlag[PAU_2G_LTE08_S_INX] == TRUE) )				//2020-04-16 20pncr
		{
			//Sts->IRoAlm.FwdAmpOnOff_2G_Lte08_S 		= Ptr->Amp_Alarm.Bit.EnableStatus;
			Sts->IRoAlm.FwdAmpOnOff_2G_Lte08_S 		= ENABLE;	//2021-09-24
		}
		else
		{
			Sts->IRoAlm.FwdAmpOnOff_2G_Lte08_S 		= Ptr->Amp_Alarm.Bit.EnableStatus;
		}		
		g_SysSts->AmpSts.PauRealAmpOnOff[PAU_2G_LTE08_S_INX] = Ptr->Amp_Alarm.Bit.EnableStatus;
		Sts->IRoAlm.FwdAmpHighTempFail_2G_Lte08_S	= Ptr->Amp_Alarm.Bit.HighTempAlarm;
		Sts->IRoAlm.FwdAmpDCFail_2G_Lte08_S		= Ptr->Amp_Alarm.Bit.DCFailAlarm;
		Sts->IRoAlm.FwdAmpVSWRFail_2G_Lte08_S		= Ptr->Amp_Alarm.Bit.VSWRAlarm;
		
		Sts->IRoAlm.FwdAmpOvrPwrFail_2G_Lte08_S	= Ptr->Amp_Alarm.Bit.OverPwrAlarm;

#if 0
		if (g_SysSts->AmpSts.DL_SW_Step_Lte08 == DL_SW_END)
		{
			Sts->IRoAlm.FwdAmpDeviceFail_2G_Lte08_S	= ALARM;		
		}
		else
		{
			Sts->IRoAlm.FwdAmpDeviceFail_2G_Lte08_S	= Ptr->Amp_Alarm.Bit.DeviceFail;
		}

		if (g_SysSts->AmpSts.CurrDeviceAlarm_Lte08 != Sts->IRoAlm.FwdAmpDeviceFail_2G_Lte08_S)
		{
			g_SysSts->AmpSts.DL_SW_Cnt_Lte08 = 0;
			g_SysSts->AmpSts.CurrDeviceAlarm_Lte08 = Sts->IRoAlm.FwdAmpDeviceFail_2G_Lte08_S;
		}
		else
		{
			if (Sts->IRoAlm.FwdAmpDeviceFail_2G_Lte08_S == ALARM)
			{
				if (g_SysSts->AmpSts.DL_SW_Cnt_Lte08++ > 3)
				{
					g_SysSts->AmpSts.DL_SW_Cnt_Lte08 = 4;
				}
			}
		}
#endif

		Sts->IRoAlm.FwdAmpDeviceFail_2G_Lte08_S	= Ptr->Amp_Alarm.Bit.DeviceFail;

		if (g_SysSts->AmpSts.CurrDeviceAlarm_Lte08 != Sts->IRoAlm.FwdAmpDeviceFail_2G_Lte08_S)
		{
			g_SysSts->AmpSts.DL_SW_Cnt_Lte08 = 0;
			g_SysSts->AmpSts.CurrDeviceAlarm_Lte08 = Sts->IRoAlm.FwdAmpDeviceFail_2G_Lte08_S;
		}

		if (Sts->IRoAlm.FwdAmpDeviceFail_2G_Lte08_S == ALARM)
		{
			if (g_SysSts->AmpSts.DL_SW_Cnt_Lte08++ > 3)
			{
				g_SysSts->AmpSts.DL_SW_Cnt_Lte08 = 4;
			}
		}



		//Agent_Lock();
		if ((g_SysSts->AmpSts.BattExtModeStep != BATT_AC_ALM_CHECK) || (g_SysSts->AmpSts.AmdStandbyModeStep != AMP_STANDBY_MODE_INIT_CHECK) || (Get_CellSleepModeStep(PAU_2G_LTE08_S_INX) == TRUE) ) //2020-06-05 20pncr		//2020-04-16 20pncr)	//2020-04-16 20pncr		//Alarm Mask 泥섎━.
		{
			if ((g_SysSts->AmpSts.BattExtAmpOnOffBp[PAU_2G_LTE08_S_INX] == ENABLE ) || (g_SysSts->AmpSts.AmdStandbyAmpOnOffBp[PAU_2G_LTE08_S_INX] == ENABLE))		//2014-02-09
			{
				Sts->IRoAlm.FwdAmpOnOff_2G_Lte08_S = ENABLE;
				
				if ((Ptr->Amp_Alarm.Bit.EnableStatus == ENABLE) && (g_SysSts->AmpSts.AmdStandbyAmpOnOffBp[PAU_2G_LTE08_S_INX] == ENABLE) && (Get_AmpStandbyModeStep() != AMP_STANDBY_MODE_INIT_CHECK) && (Get_CellSleepModeStep(PAU_2G_LTE08_S_INX) == FALSE))	//2020-06-05 20pncr			//2020-04-16 20pncr		(g_SysSts->AmpSts.AmdStandbyModeStep != AMP_STANDBY_MODE_INIT_CHECK))
				{
					g_SysSts->AmpSts.currAmpStandbyModePath.PAU_2G_LTE08_S = ~Sts->AmpStandbyModePath.PAU_2G_LTE08_S;
				}
			}
			else
			{
				if(Sts->IRoAlm.FwdAmpOnOff_2G_Lte08_S) // Off
				{
					if(Sts->FwdAmpOnOff_2G_Lte08_S == DISABLE)
					{
						Sts->FwdAmpOffCase_2G_Lte08_S = PauUsrOff; // __USER
					}
					else
					{
						
						if ((Sts->PauSwSts._2G_Lte08_S != ENABLE) && (g_SysSts->PsuSts.FirstReciveFlag == TRUE))
						{
							Sts->FwdAmpOffCase_2G_Lte08_S	= PauSubPwrSw;
						}
						else
						{
								 if (g_SysSts->AmpSts.CellSleepModeEnter[PAU_2G_LTE08_S_INX] == ENABLE)	Sts->FwdAmpOffCase_2G_Lte08_S = PauCellSleepMode;	//2020-06-05 20pncr		//2020-04-16 20pncr
							else if (g_SysSts->SDSts.SdStep_DigBD == _ShutDown) Sts->FwdAmpOffCase_2G_Lte08_S = PauDigitalBoard; 
							else if (g_SysSts->SDSts.SdStep_PD    == _ShutDown)	Sts->FwdAmpOffCase_2G_Lte08_S = PauPdFail; 
							else if ( ((g_SysSts->AmpSts.PauAutoOffMode[PAU_AUTO_INDEX_LTE08].SisoOffFlag == TRUE) && 
							           (g_SysSts->AmpSts.PauAutoOffMode[PAU_AUTO_INDEX_LTE08].SisoOffStsFlag == TRUE) ) )
							{
							          											Sts->FwdAmpOffCase_2G_Lte08_S = PauDevAutoShutDn; 
							}
							else if (Get_DeviceFailAlarm_SD(PAU_2G_LTE08_S_INX) == TRUE) Sts->FwdAmpOffCase_2G_Lte08_S = PauDevAutoShutDn;		//2017-03-08
							else if (Get_LocalAlarm_SD(PAU_2G_LTE08_S_INX) == TRUE) Sts->FwdAmpOffCase_2G_Lte08_S = PauPllUnlock;		//2017-01-24 tnl
							else												Sts->FwdAmpOffCase_2G_Lte08_S = RetOffCause(Ptr->Amp_Alarm.Bit.DisableCause);
						}
					}				
				}
				//else Sts->AmpOffCase_2G_Lte08_S	= RetOffCause(Ptr->Amp_Alarm2.Bit.DisableCause);
			}

		}
		else
		{
			if(Sts->IRoAlm.FwdAmpOnOff_2G_Lte08_S) // Off
			{
				if(Sts->FwdAmpOnOff_2G_Lte08_S == DISABLE)
				{
					Sts->FwdAmpOffCase_2G_Lte08_S = PauUsrOff; // __USER
				}
				else
				{
					if ((Sts->PauSwSts._2G_Lte08_S != ENABLE) && (g_SysSts->PsuSts.FirstReciveFlag == TRUE))
					{
						Sts->FwdAmpOffCase_2G_Lte08_S	= PauSubPwrSw;
					}
					else
					{
						 	 if (g_SysSts->AmpSts.CellSleepModeEnter[PAU_2G_LTE08_S_INX] == ENABLE)	Sts->FwdAmpOffCase_2G_Lte08_S = PauCellSleepMode;	//2020-06-05 20pncr		//2020-04-16 20pncr
						else if (g_SysSts->SDSts.SdStep_DigBD == _ShutDown) Sts->FwdAmpOffCase_2G_Lte08_S = PauDigitalBoard; 
						else if (g_SysSts->SDSts.SdStep_PD    == _ShutDown)	Sts->FwdAmpOffCase_2G_Lte08_S = PauPdFail; 
						else if ( ((g_SysSts->AmpSts.PauAutoOffMode[PAU_AUTO_INDEX_LTE08].SisoOffFlag == TRUE) && 
						           (g_SysSts->AmpSts.PauAutoOffMode[PAU_AUTO_INDEX_LTE08].SisoOffStsFlag == TRUE) ) )
						{
						          											Sts->FwdAmpOffCase_2G_Lte08_S = PauDevAutoShutDn; 
						}
						else if (Get_DeviceFailAlarm_SD(PAU_2G_LTE08_S_INX) == TRUE) Sts->FwdAmpOffCase_2G_Lte08_S = PauDevAutoShutDn;		//2017-03-08
						else if (Get_LocalAlarm_SD(PAU_2G_LTE08_S_INX) == TRUE) Sts->FwdAmpOffCase_2G_Lte08_S = PauPllUnlock;		//2017-01-24 tnl
						else 						   						Sts->FwdAmpOffCase_2G_Lte08_S = RetOffCause(Ptr->Amp_Alarm.Bit.DisableCause);
					}
				}
			}
			//else Sts->AmpOffCase_2G_Lte08_S	= RetOffCause(Ptr->Amp_Alarm2.Bit.DisableCause);
		}

		//Agent_Unlock();	

#if 0

		//if((BattExtModeStep == BATT_AC_ALM_CHECK) && (MimoStandbyModeLteStep == MIMO_STANDBY_MODE_INIT_CHECK) && (AmdStandbyModeStep == AMP_STANDBY_MODE_INIT_CHECK)) (g_SysSts->AmpSts.AmdStandbyModeStep == AMP_STANDBY_MODE_INIT_CHECK)		//Alarm Mask 泥섎━.
		{
			if ((Sts->FwdAmpOffCase_2G_Lte08_S == PauUsrOff) && (Sts->IRoAlm.FwdAmpOnOff_2G_Lte08_S != Sts->FwdAmpOnOff_2G_Lte08_S) && (g_AmpPtr[PAU_2G_Lte08_S_INX].InitSetFlag == TRUE))
			{
				g_PauCtrl[PAU_2G_Lte08_S_INX].Amp_Ctrl.FwdAmpOnOff = Sts->FwdAmpOnOff_2G_Lte08_S;
				g_PauCtrl[PAU_2G_Lte08_S_INX].Amp_Ctrl.Flag.FwdAmpOnOff = SET;
			}
		}
		
#endif

#if 1	//2016-07-11
		if ((Sts->FwdAmpOffCase_2G_Lte08_S == PauUsrOff) && (Sts->IRoAlm.FwdAmpOnOff_2G_Lte08_S == DISABLE) && (g_AmpPtr[PAU_2G_LTE08_S_INX].InitSetFlag == TRUE))
		{
			if (Sts->IRoAlm.FwdAmpOnOff_2G_Lte08_S != Sts->FwdAmpOnOff_2G_Lte08_S)
			{
				if (g_SysSts->AmpSts.AmpDiffStsChkCnt[PAU_2G_LTE08_S_INX]++ > 17)			//300mSec * 17 = About 5.1Sec 
				{
					g_PauCtrl[PAU_2G_LTE08_S_INX].Amp_Ctrl.FwdAmpOnOff = Sts->FwdAmpOnOff_2G_Lte08_S;
					g_PauCtrl[PAU_2G_LTE08_S_INX].Amp_Ctrl.Flag.FwdAmpOnOff = SET;
					g_SysSts->AmpSts.AmpDiffStsChkCnt[PAU_2G_LTE08_S_INX] = 0;
				}
			}
			else
			{
				g_SysSts->AmpSts.AmpDiffStsChkCnt[PAU_2G_LTE08_S_INX] = 0;
			}
		}
#endif /* NEVER */

		////////////////////////////////////////////////////////////////////////////////
		// AMP Status
		////////////////////////////////////////////////////////////////////////////////
		// Forward Power
		FwdOutPwrCheck((INT8U *)&Ptr->Amp_Sts.AmpFwdPwr[0], (INT8U *)&Sts->FwdPwr_2G_Lte08_S[0], g_SysSts->AmpSts.PauRealAmpOnOff[PAU_2G_LTE08_S_INX]);//Sts->IRoAlm.FwdAmpOnOff_2G_Lte08_S);

		if (AmpPwrLimitAlarmCheck((INT8U *)&Sts->FwdPwr_2G_Lte08_S[0], (INT8U *)&Sts->FwdOutUpperLmt_2G_Lte08_S[0], Sts->IRoAlm.FwdOutUpperLmt_2G_Lte08_S, TRUE) == ALARM)		//Upper Lmt Alarm 
		{
			 memcpy((INT8U *)&Sts->A_FwdOutUpperLmt[PAU_2G_LTE08_S_INX][0], (INT8U *)&Sts->FwdPwr_2G_Lte08_S[0], 2);	//2021-09-24
		}
		else memcpy((INT8U *)&Sts->N_FwdOutUpperLmt[PAU_2G_LTE08_S_INX][0], (INT8U *)&Sts->FwdPwr_2G_Lte08_S[0], 2);	//2021-09-24

		if (AmpPwrLimitAlarmCheck((INT8U *)&Sts->FwdPwr_2G_Lte08_S[0], (INT8U *)&Sts->FwdOutLowerLmt_2G_Lte08_S[0], Sts->IRoAlm.FwdOutLowerLmt_2G_Lte08_S, FALSE) == ALARM)		//Lower Lmt Alarm 
		{
			 memcpy((INT8U *)&Sts->A_FwdOutLowerLmt[PAU_2G_LTE08_S_INX][0], (INT8U *)&Sts->FwdPwr_2G_Lte08_S[0], 2);	//2021-09-24
		}
		else memcpy((INT8U *)&Sts->N_FwdOutLowerLmt[PAU_2G_LTE08_S_INX][0], (INT8U *)&Sts->FwdPwr_2G_Lte08_S[0], 2);	//2021-09-24

		FwdOutCalPwrCheck(PAU_2G_LTE08_S_INX);	//Forward Out Calculation Power
		// Temp
		AmpTempCheck((INT8U *)&Ptr->Amp_Sts.Temp[0], PAU_2G_LTE08_S_INX);
		// Retrun Loss
		_0dot1dBToIntegerdotDecimal((INT8U *)&Ptr->Amp_Sts.ReturnLoss, (INT8U *)&Sts->AmpStsRetrunLoss._2G_Lte08_S);
		// Capacity
		Sts->FwdAmpCapability_2G_Lte08_S = ((Ptr->Amp_Sts.Capacity[0] << 8) | Ptr->Amp_Sts.Capacity[1]) / 10;
		// Dc Voltage
		memcpy((INT8U *)&Sts->AmpDcVolt._2G_Lte08_S, 			(INT8U *)&Ptr->Amp_Sts.DcVolt, 2);
		// Vswr	
		memcpy((INT8U *)&Sts->FwdAmpVSWRFail_2G_Lte08_S[0], 			(INT8U *)&Ptr->Amp_Sts.Vswr, 2);
		
		///////////////////////////////////////////////////////////////////////////////
		// 	Threshold Information
		///////////////////////////////////////////////////////////////////////////////
		_0dot1dBToIntegerdotDecimal((INT8U *)&Ptr->Amp_Threshold.OverTempLmt, 			(INT8U *)&Sts->AmpThresholdOverTempLmt._2G_Lte08_S);
		_0dot1dBToIntegerdotDecimal((INT8U *)&Ptr->Amp_Threshold.OverTempRecoveryLmt, 	(INT8U *)&Sts->AmpThresholdOverTempRecovery._2G_Lte08_S);
		_0dot1dBToIntegerdotDecimal((INT8U *)&Ptr->Amp_Threshold.OverPowerLmt, 			(INT8U *)&Sts->AmpThresholdOverPwrLmt._2G_Lte08_S);
		_0dot1dBToIntegerdotDecimal((INT8U *)&Ptr->Amp_Threshold.ReturnLossLmt, 		(INT8U *)&Sts->AmpThresholdReturnLossLmt._2G_Lte08_S);
		_0dot1dBToIntegerdotDecimal((INT8U *)&Ptr->Amp_Threshold.ReturnLossRecoveryLmt, (INT8U *)&Sts->AmpThresholdReturnLossRecovery._2G_Lte08_S);
		////////////////////////////////////////////////////////////////////////////
		// 	Offset Information
		////////////////////////////////////////////////////////////////////////////
		Sts->FwdPwrOffset._2G_Lte08_S 			= Ptr->Amp_Offset.FwdPwrOffset[1];
 		Sts->AmpFeedBackPwrOffset._2G_Lte08_S 	= Ptr->Amp_Offset.FeedBack0Offset[1];
		Sts->Rvs0InPwrOffset._2G_Lte08_S	 	= RxPwrOffsetCheck((INT8U *)&Ptr->Amp_Offset.Rx0InPwrOffset[0]);
		Sts->Rvs0OutPwrOffset._2G_Lte08_S	 	= RxPwrOffsetCheck((INT8U *)&Ptr->Amp_Offset.Rx0OutPwrOffset[0]);
		memcpy((INT8U *)&Sts->AmpFwdDelayOffset._2G_Lte08_S,  (INT8U *)&Ptr->Amp_Offset.Tx0DelayOffset, 2);
		memcpy((INT8U *)&Sts->AmpRvs0DelayOffset._2G_Lte08_S, (INT8U *)&Ptr->Amp_Offset.Rx0DelayOffset, 2);
		////////////////////////////////////////////////////////////////////////
		// 	TRx Path Alarm
		////////////////////////////////////////////////////////////////////////
//2016-11-08		if ( (g_SysSts->AmpSts.AmdStandbyModeStep != AMP_STANDBY_MODE_INIT_CHECK) && 
//2016-11-08		     (g_SysSts->AmpSts.AmdStandbyAmpEnter[PAU_2G_LTE08_S_INX] == ENABLE) )
//2016-11-08		{		
//2016-11-08			Sts->IRoAlm.DrvRvsAmpOnOff_2G_Lte08_S = ENABLE;	//g_SysSts->AmpSts.AmpStandbyModeRvsAmpBpVal[PAU_2G_LTE08_S_INX];
//2016-11-08		}
//2016-11-08		else
//2016-11-08		{
//2025 pncr 25-12-03			Sts->IRoAlm.DrvRvsAmpOnOff_2G_Lte08_S = Ptr->Amp_TRxPathAlm.Bit.Rx0PathEn;		//Alarm
//2016-11-08		}	

		//2025 pncr 25-12-03
		if ((g_SysSts->AmpSts.AmdStandbyAmpEnter[PAU_2G_LTE08_S_INX] == ENABLE) ||
		    (g_SysSts->AmpSts.MimoStandbyAmpEnter[PAU_2G_LTE08_S_INX] == ENABLE) ||
		    (g_SysSts->AmpSts.CellSleepModeEnter[PAU_2G_LTE08_S_INX] == ENABLE) )	
		{
			Sts->IRoAlm.DrvRvsAmpOnOff_2G_Lte08_S = ENABLE;	//
		}	
		else
		{
			Sts->IRoAlm.DrvRvsAmpOnOff_2G_Lte08_S = Ptr->Amp_TRxPathAlm.Bit.Rx0PathEn;		//Alarm
		}
		//
		Sts->DrvRvsAmpOnOff_2G_Lte08_S 		= Ptr->Amp_TRxPathAlm.Bit.Rx0PathEn;		//Rx Amp On/Off Status
#if 0
		if (g_SysSts->AmpSts.CurrRvsAmp_Lte08 != Sts->IRoAlm.DrvRvsAmpOnOff_2G_Lte08_S)
		{
			g_SysSts->AmpSts.UL_SW_Cnt_Lte08 = 0;
			g_SysSts->AmpSts.CurrRvsAmp_Lte08 = Sts->IRoAlm.DrvRvsAmpOnOff_2G_Lte08_S;
		}

		if (Sts->IRoAlm.DrvRvsAmpOnOff_2G_Lte08_S == ALARM)
		{
			if (g_SysSts->AmpSts.UL_SW_Cnt_Lte08++ > 3)
			{
				g_SysSts->AmpSts.UL_SW_Cnt_Lte08 = 4;
			}
		}
#endif
		//FB PLL??
		if (Ptr->Amp_TRxPathAlm.Bit.Fb0PllAlm || Ptr->Amp_TRxPathAlm.Bit.Rx0PllAlm) 	Sts->IRoAlm.LocalFail_2G_Lte08_S = ALARM;
		else 																			Sts->IRoAlm.LocalFail_2G_Lte08_S = NORMAL;
//		Sts->IRoAlm.FwdAmpFail_2G_Lte08_S = Ptr->Amp_TRxPathAlm.Bit.TxDeviceAlm;
		Sts->IRoAlm.RvsAmpFail_2G_Lte08_S = Ptr->Amp_TRxPathAlm.Bit.Rx0DeviceAlm;
		Sts->IRoAlm.RvsOverIn_2G_Lte08_S = Ptr->Amp_TRxPathAlm.Bit.Rx0OverInAlm;
		////////////////////////////////////////////////////////////////////////
		// 	TRx Path Status
		////////////////////////////////////////////////////////////////////////
		//TX
		InitAttBackupCtrl(PAU_2G_LTE08_S_INX, Ptr->Amp_TRxPathSts.Tx0Attn);		//2018-11-05 WaveAmp issue Att

		if ( (g_SysSts->AmpSts.TplAttCtrlSetFlag[PAU_2G_LTE08_S_INX] == TRUE) && 		//2020-04-16 20pncr		
			 (Ptr->Amp_TRxPathSts.Tx0TplAttn != g_PauCtrl[PAU_2G_LTE08_S_INX].Amp_TRxPath.Tx0TplAttn) )
		{
			//fw_dbgf( D_COM_CK, VT_RED "Recv[%d,%d]\n" VT_END, Ptr->Amp_TRxPathSts.Tx0TplAttn, g_PauCtrl[PAU_2G_LTE08_S_INX].Amp_TRxPath.Tx0TplAttn);		//2020-06-05 20pncr
			g_SysSts->AmpSts.CurTplAttn[PAU_2G_LTE08_S_INX] = 0xFF;		//Re Control
		}				
		
		Sts->FwdOutAttn_2G_Lte08_S 				= Ptr->Amp_TRxPathSts.Tx0Attn;
		Sts->FwdOutVariAttn_2G_Lte08_S 			= Ptr->Amp_TRxPathSts.Tx0TplAttn;
		Sts->AmpStsTx0TplAttn._2G_Lte08_S 		= Ptr->Amp_TRxPathSts.Tx0TplAttn;
		Sts->AmpFwdOffsetAttn._2G_Lte08_S		= Ptr->Amp_TRxPathSts.Tx0OffsetAttn;
//		Sts->FwdTempAttn.2G_Lte08_S				= Ptr->Amp_TRxPathSts.TxTempAttn;			//2016-07-22 ODU
		//FeedBack
		Sts->AmpFeedBackAtt._2G_Lte08_S 		= Ptr->Amp_TRxPathSts.Fb0Attn;
		Sts->AmpFeedBackTempAtt._2G_Lte08_S 	= Ptr->Amp_TRxPathSts.Fb0TempAttn;
		Sts->AmpFeedBackAttOffset._2G_Lte08_S 	= Ptr->Amp_TRxPathSts.Fb0OffsetAttn;
		memcpy((INT8U *)&Sts->AmpFeedBackPwr._2G_Lte08_S[0], (INT8U *)&Ptr->Amp_TRxPathSts.Fb0Pwr[0], 2);
		//Tx0 Pll Freq x
		//Rx0
		_0dot1dBToIntegerdotDecimal((INT8U *)&Ptr->Amp_TRxPathSts.Rx0OutPwr, 	(INT8U *)&Sts->Rvs0OutPwr._2G_Lte08_S);
		_0dot1dBToIntegerdotDecimal((INT8U *)&Ptr->Amp_TRxPathSts.Rx0InPwr, 	(INT8U *)&Sts->Rvs0InPwr._2G_Lte08_S);
#if 0 //2021-09-24:11-25		//2021-09-24
		// Rssi
		memcpy((INT8U *)&Sts->Rssi_Lte08_S[0], (INT8U *)&Sts->Rvs0InPwr._2G_Lte08_S[0], 2);
		if (AmpPwrLimitAlarmCheck((INT8U *)&Sts->Rvs0InPwr._2G_Lte08_S[0], (INT8U *)&Sts->Rssi_High_Lte08_S[0], Sts->IRoAlm.Rssi_High_Lte08_S, TRUE) == ALARM)		//Upper Lmt Alarm 
		{
			 memcpy((INT8U *)&Sts->A_Rssi_High_Lte08_S[0], (INT8U *)&Sts->Rvs0InPwr._2G_Lte08_S[0], 2);
		}
		else memcpy((INT8U *)&Sts->N_Rssi_High_Lte08_S[0], (INT8U *)&Sts->Rvs0InPwr._2G_Lte08_S[0], 2);
#endif /* NEVER */
		
		_0dot1dBToIntegerdotDecimal((INT8U *)&Ptr->Amp_TRxPathSts.Rx0AlcLvl, 	(INT8U *)&Sts->Rvs0InALCLvl._2G_Lte08_S);
		_0dot1dBToIntegerdotDecimal((INT8U *)&Ptr->Amp_TRxPathSts.Rx0SDLvl, 	(INT8U *)&Sts->Rvs0SDLvl._2G_Lte08_S);
		Sts->Rvs0Attn._2G_Lte08_S				= Ptr->Amp_TRxPathSts.Rx0Attn;
		Sts->Rvs0OffsetAttn._2G_Lte08_S			= Ptr->Amp_TRxPathSts.Rx0OffsetAttn;
		//Sts->Rvs0TempAttn._2G_Lte08_S			= Ptr->Amp_TRxPathSts.RxTempAttn;			//2016-07-22 ODU
		Sts->AmpStsRvs0AlcAttn._2G_Lte08_S		= Ptr->Amp_TRxPathSts.Rx0AlcAttn;
		Sts->RvsGainBalance_2G_Lte08_S			= Ptr->Amp_TRxPathSts.Rx0GainBalance / 2;	//2016-11-09 Amp 0.5Step	;	//amp 1Step, GUI 1Step
		Sts->Rvs0InALCOnOff._2G_Lte08_S			= Ptr->Amp_TRxPathSts.Rx0AlcOnOff;
		Sts->RvsGainBalanceOnOff._2G_Lte08_S 	= Ptr->Amp_TRxPathSts.Rx0GainBalanceOnOff;	//Step

		memcpy((INT8U *)&Sts->AmpFeedBackPllFreq._2G_Lte08_S, 	(INT8U *)&Ptr->Amp_TRxPathSts.Fb0PllFreq, 		4);
		memcpy((INT8U *)&Sts->AmpStsRx0PllFreq._2G_Lte08_S, 	(INT8U *)&Ptr->Amp_TRxPathSts.Rx0PllFreq, 		4);
		memcpy((INT8U *)&Sts->AmpStsRx0DetVolt._2G_Lte08_S, 	(INT8U *)&Ptr->Amp_TRxPathSts.Rx0PwrVoltage,	2);
		//CW
		if (Ptr->Amp_TRxPathSts.Cw0OnOff == ENABLE)
		{
			//if(memcmp((char *)&g_IRoSts->CWFreq_2G_S[0], (char *)&Ptr->Amp_TRxPathSts.Cw0PllFreq[0], 4) == 0)

			if (g_SysSts->CwSts.CWOnOffChk[CW_RVS_LTE08_S] == ENABLE)		//2017-02-21
			{
				Sts->CWOnOff_2G_S = DISABLE;
				Sts->CWOnOff_Lte08_S = ENABLE;
			}
			else if (g_SysSts->CwSts.CWOnOffChk[CW_RVS_2G_S] == ENABLE)		//2017-02-21
			{
				Sts->CWOnOff_2G_S = ENABLE;
				Sts->CWOnOff_Lte08_S = DISABLE;
			}
			else if(memcmp((char *)&g_IRoSts->CWFreq_2G_S[0], (char *)&g_PauCtrl[PAU_2G_LTE08_S_INX].Amp_TRxPath.Cw0PllFreq[0], 4) == 0)
			{
				Sts->CWOnOff_2G_S = ENABLE;
				Sts->CWOnOff_Lte08_S = DISABLE;
			}
			else if(memcmp((char *)&g_IRoSts->CWFreq_Lte08_S[0], (char *)&g_PauCtrl[PAU_2G_LTE08_S_INX].Amp_TRxPath.Cw0PllFreq[0], 4) == 0)
			{
				Sts->CWOnOff_2G_S = DISABLE;
				Sts->CWOnOff_Lte08_S = ENABLE;
			}	
			else //Cw Freq Error
			{
				g_PauCtrl[PAU_2G_LTE08_S_INX].Amp_TRxPath.Cw0OnOff 	= DISABLE;		
				g_PauCtrl[PAU_2G_LTE08_S_INX].Amp_TRxPath.Flag.Cw0OnOff = AmpUseFlagReturnFunc(PAU_2G_LTE08_S_INX);
				
				Sts->CWOnOff_2G_S = DISABLE;
				Sts->CWOnOff_Lte08_S = DISABLE;
			}
		}
		else
		{
			Sts->CWOnOff_2G_S = DISABLE;
			Sts->CWOnOff_Lte08_S = DISABLE;
		}
#if 0
		fw_dbgf( D_PRO_CK, VT_RED "Siso [%d]\n" VT_END, (Ptr->Amp_TRxPathSts.CwPllFreq[0]<<24) |
														(Ptr->Amp_TRxPathSts.CwPllFreq[1]<<16) |
														(Ptr->Amp_TRxPathSts.CwPllFreq[2]<<8) |
														(Ptr->Amp_TRxPathSts.CwPllFreq[3]));		
#endif
		
		//

#ifdef NEVER
//		Sts->TempCompOnOff.2G_Lte08_S 		= Ptr->Amp_TRxPathSts.TempCompOnOff;	//2016-07-22 ODU
		if (Sts->TempCompOnOff[PAU_2G_LTE08_S_INX] != Ptr->Amp_TRxPathSts.TempCompOnOff)
		{
			g_PauCtrl[PAU_2G_LTE08_S_INX].Amp_TRxPath.TempCompOnOff 	   = Sts->TempCompOnOff[PAU_2G_LTE08_S_INX];
			g_PauCtrl[PAU_2G_LTE08_S_INX].Amp_TRxPath.Flag.TempCompOnOff = SET;
		}
#endif /* NEVER */

		g_SysSts->AmpSts.PauSdOnOff[PAU_2G_LTE08_S_INX] = Ptr->Amp_TRxPathSts.AutoSDOnOff;
		if (g_IRoSts->AutoSDOnOff != Ptr->Amp_TRxPathSts.AutoSDOnOff)
		{
			g_PauCtrl[PAU_2G_LTE08_S_INX].Amp_TRxPath.AutoSDOnOff = g_IRoSts->AutoSDOnOff;
			g_PauCtrl[PAU_2G_LTE08_S_INX].Amp_TRxPath.Flag.AutoSDOnOff = SET;
		}				
		Sts->AmpAttPairOnOff._2G_Lte08_S				= Ptr->Amp_TRxPathSts.AttnPariOnOff;
		memcpy((INT8U *)&Sts->AmpDlState_2G_Lte08_S[0], 	(INT8U *)&Ptr->Amp_TRxPathSts.AmpFwDlState[0], 2);

		g_SysSts->AmpSts.Pau1stAttnRecv[PAU_2G_LTE08_S_INX] = TRUE;
		
		if(g_SysSts->AmpSts.PauComCheckCnt[PAU_2G_LTE08_S_INX]++ > 2)
		{
			g_SysSts->AmpSts.TPLCheckFalg[PAU_2G_LTE08_S_INX] = TRUE;
		}
	}

	else if ( (nPtr->Index == PAU_LTE08_M_INX) && (AmpUseFlagReturnFunc(PAU_LTE08_M_INX)) )
	{
		CheckFlag = TRUE;
		////////////////////// LTE0.8 MIMO ///////////////////////////////////////////////////////////////////////////////////////////////
		////////////////////////////////////////////////////////////////////////////
		// AMP Alarm
		////////////////////////////////////////////////////////////////////////////
		//Sts->IRoAlm.FwdAmpOnOff_Lte08_M 		= Ptr->Amp_Alarm.Bit.EnableStatus;
		if (g_SysSts->RvsDigPwrPayLoadOffFlagCnt[PAU_LTE08_M_INX] > 0) g_SysSts->RvsDigPwrPayLoadOffFlagCnt[PAU_LTE08_M_INX]--;		//2018-10-08 UDA
		//2018-10-08 UDA
		//2021-09-24 RssiPayLoadCtrlSts	
		if ((Pd_Dig_Alm_Check() == ALARM) ||	//( (Pd_Dig_Alm_Check() == ALARM) || (g_SysSts->AmpSts.RvsDigPwrPayLoadOffFlag[PAU_LTE08_M_INX] == TRUE) )
		    (g_SysSts->RvsDigPwrPayLoadOffFlagCnt[PAU_LTE08_M_INX] > 0) ||
	 	  	(g_SysSts->RssiPayLoadCtrlSts[PAU_LTE08_M_INX] < RSSI_PAYLOAD_RECOVERY_WAIT_TIME) ||		    
		    (g_SysSts->AmpSts.AmdStandbyAmpEnter[PAU_LTE08_M_INX] == ENABLE) ||
		    (g_SysSts->AmpSts.MimoStandbyAmpEnter[PAU_LTE08_M_INX] == ENABLE) ||
		   (g_SysSts->AmpSts.CellSleepModeEnter[PAU_LTE08_M_INX] == ENABLE) )	//2020-06-05 2pncr		|| (g_SysSts->AmpSts.AsmSchModeEnterFlag[PAU_LTE08_M_INX] == TRUE) )				//2020-04-16 20pncr
		{
			//Sts->IRoAlm.FwdAmpOnOff_Lte08_M 		= Ptr->Amp_Alarm.Bit.EnableStatus;
			Sts->IRoAlm.FwdAmpOnOff_Lte08_M 		= ENABLE;	//2021-09-24
		}
		else
		{
			Sts->IRoAlm.FwdAmpOnOff_Lte08_M 		= Ptr->Amp_Alarm.Bit.EnableStatus;
		}			
		g_SysSts->AmpSts.PauRealAmpOnOff[PAU_LTE08_M_INX] = Ptr->Amp_Alarm.Bit.EnableStatus;
		Sts->IRoAlm.FwdAmpHighTempFail_Lte08_M	= Ptr->Amp_Alarm.Bit.HighTempAlarm;
		Sts->IRoAlm.FwdAmpDCFail_Lte08_M		= Ptr->Amp_Alarm.Bit.DCFailAlarm;
		Sts->IRoAlm.FwdAmpVSWRFail_Lte08_M		= Ptr->Amp_Alarm.Bit.VSWRAlarm;
		Sts->IRoAlm.FwdAmpOvrPwrFail_Lte08_M	= Ptr->Amp_Alarm.Bit.OverPwrAlarm;
		
		Sts->IRoAlm.FwdAmpDeviceFail_Lte08_M	= Ptr->Amp_Alarm.Bit.DeviceFail;

#if 0
		if (g_SysSts->AmpSts.DL_SW_Step_Lte08 == DL_SW_END)
		{
			Sts->IRoAlm.FwdAmpDeviceFail_Lte08_M	= ALARM;		
		}
		else
		{
			Sts->IRoAlm.FwdAmpDeviceFail_Lte08_M	= Ptr->Amp_Alarm.Bit.DeviceFail;
		}

		if (g_SysSts->AmpSts.CurrDeviceAlarm_Lte08 != Sts->IRoAlm.FwdAmpDeviceFail_Lte08_M)
		{
			g_SysSts->AmpSts.DL_SW_Cnt_Lte08 = 0;
			g_SysSts->AmpSts.CurrDeviceAlarm_Lte08 = Sts->IRoAlm.FwdAmpDeviceFail_Lte08_M;
		}
		else
		{
			if (Sts->IRoAlm.FwdAmpDeviceFail_Lte08_M == ALARM)
			{
				if (g_SysSts->AmpSts.DL_SW_Cnt_Lte08++ > 3)
				{
					g_SysSts->AmpSts.DL_SW_Cnt_Lte08 = 4;
				}
			}
		}
#endif

		//Agent_Lock();
		if ((g_SysSts->AmpSts.BattExtModeStep != BATT_AC_ALM_CHECK) || (g_SysSts->AmpSts.MimoStandbyModeLte08Step >= MIMO_STANDBY_MODE_ON_LEVEL_CHECK)  || (g_SysSts->AmpSts.AmdStandbyModeStep != AMP_STANDBY_MODE_INIT_CHECK) || (Get_CellSleepModeStep(PAU_LTE08_M_INX) == TRUE) ) //2020-06-05 20pncr		//2020-04-16 20pncr)	//2020-04-16 20pncr	)	//2020-04-16 20pncr		//Alarm Mask 泥섎━.
		{
			if ((g_SysSts->AmpSts.BattExtAmpOnOffBp[PAU_LTE08_M_INX] == ENABLE ) || (g_SysSts->AmpSts.AmdStandbyAmpOnOffBp[PAU_LTE08_M_INX] == ENABLE))		//2014-02-09
			{
				Sts->IRoAlm.FwdAmpOnOff_Lte08_M = ENABLE;
				
				if ((Ptr->Amp_Alarm.Bit.EnableStatus == ENABLE) && (g_SysSts->AmpSts.AmdStandbyAmpOnOffBp[PAU_LTE08_M_INX] == ENABLE) && (Get_AmpStandbyModeStep() != AMP_STANDBY_MODE_INIT_CHECK) && (Get_CellSleepModeStep(PAU_LTE08_M_INX) == FALSE))	//2020-06-05 20pncr				//2020-04-16 20pncr		(g_SysSts->AmpSts.AmdStandbyModeStep != AMP_STANDBY_MODE_INIT_CHECK))
				{
					g_SysSts->AmpSts.currAmpStandbyModePath.PAU_LTE08_M = ~Sts->AmpStandbyModePath.PAU_LTE08_M;
				}
			}
			else
			{
				if(Sts->IRoAlm.FwdAmpOnOff_Lte08_M) // Off
				{
					if(Sts->FwdAmpOnOff_Lte08_M == DISABLE)
					{
						Sts->FwdAmpOffCase_Lte08_M = PauUsrOff; // __USER
					}
					else
					{
						if ((Sts->PauSwSts.Lte08_M != ENABLE) && (g_SysSts->PsuSts.FirstReciveFlag == TRUE))
						{
							Sts->FwdAmpOffCase_Lte08_M	= PauSubPwrSw;
						}
						else
						{
							 	 if (g_SysSts->AmpSts.CellSleepModeEnter[PAU_LTE08_M_INX] == ENABLE)	Sts->FwdAmpOffCase_Lte08_M = PauCellSleepMode;	//2020-06-05 20pncr		//2020-04-16 20pncr
							else if (g_SysSts->SDSts.SdStep_DigBD == _ShutDown) Sts->FwdAmpOffCase_Lte08_M = PauDigitalBoard; 
							else if (g_SysSts->SDSts.SdStep_PD    == _ShutDown)	Sts->FwdAmpOffCase_Lte08_M = PauPdFail; 
							else if ( ((g_SysSts->AmpSts.PauAutoOffMode[PAU_AUTO_INDEX_LTE08].MimoOffFlag == TRUE) && 
							           (g_SysSts->AmpSts.PauAutoOffMode[PAU_AUTO_INDEX_LTE08].MimoOffStsFlag == TRUE) ) )
							{
							          											Sts->FwdAmpOffCase_Lte08_M = PauDevAutoShutDn; 	
							}
							else if (Get_DeviceFailAlarm_SD(PAU_LTE08_M_INX) == TRUE) Sts->FwdAmpOffCase_Lte08_M = PauDevAutoShutDn;		//2017-03-08
							else if (Get_LocalAlarm_SD(PAU_LTE08_M_INX) == TRUE) Sts->FwdAmpOffCase_Lte08_M = PauPllUnlock;		//2017-01-24 tnl
							else												Sts->FwdAmpOffCase_Lte08_M = RetOffCause(Ptr->Amp_Alarm.Bit.DisableCause);
						}
					}				
				}
				//else Sts->AmpOffCase_Lte08_M	= RetOffCause(Ptr->Amp_Alarm2.Bit.DisableCause);
			}

		}
		else
		{
			if(Sts->IRoAlm.FwdAmpOnOff_Lte08_M) // Off
			{
				if(Sts->FwdAmpOnOff_Lte08_M == DISABLE)
				{
					Sts->FwdAmpOffCase_Lte08_M = PauUsrOff; // __USER
				}
				else
				{
					if ((Sts->PauSwSts.Lte08_M != ENABLE) && (g_SysSts->PsuSts.FirstReciveFlag == TRUE))
					{
						Sts->FwdAmpOffCase_Lte08_M	= PauSubPwrSw;
					}
					else
					{
						 	 if (g_SysSts->AmpSts.CellSleepModeEnter[PAU_LTE08_M_INX] == ENABLE)	Sts->FwdAmpOffCase_Lte08_M = PauCellSleepMode;		//2020-06-05 20pncr		//2020-04-16 20pncr
						else if (g_SysSts->SDSts.SdStep_DigBD == _ShutDown) Sts->FwdAmpOffCase_Lte08_M = PauDigitalBoard; 
						else if (g_SysSts->SDSts.SdStep_PD    == _ShutDown)	Sts->FwdAmpOffCase_Lte08_M = PauPdFail; 
						else if ( ((g_SysSts->AmpSts.PauAutoOffMode[PAU_AUTO_INDEX_LTE08].MimoOffFlag == TRUE) && 
						           (g_SysSts->AmpSts.PauAutoOffMode[PAU_AUTO_INDEX_LTE08].MimoOffStsFlag == TRUE) ) )
						    {
							          											Sts->FwdAmpOffCase_Lte08_M = PauDevAutoShutDn; 	
							}
						else if (Get_DeviceFailAlarm_SD(PAU_LTE08_M_INX) == TRUE) Sts->FwdAmpOffCase_Lte08_M = PauDevAutoShutDn;		//2017-03-08
						else if (Get_LocalAlarm_SD(PAU_LTE08_M_INX) == TRUE) Sts->FwdAmpOffCase_Lte08_M = PauPllUnlock;		//2017-01-24 tnl
						else 						   						Sts->FwdAmpOffCase_Lte08_M = RetOffCause(Ptr->Amp_Alarm.Bit.DisableCause);
					}
				}
			}
			//else Sts->AmpOffCase_Lte08_M	= RetOffCause(Ptr->Amp_Alarm2.Bit.DisableCause);
		}

		//Agent_Unlock();	

#if 1	//2016-07-11
		if ((g_SysSts->AmpSts.BattExtModeStep == BATT_AC_ALM_CHECK) && (g_SysSts->AmpSts.MimoStandbyModeLte08Step == MIMO_STANDBY_MODE_INIT_CHECK) && (g_SysSts->AmpSts.AmdStandbyModeStep == AMP_STANDBY_MODE_INIT_CHECK))
		{
			if ((Sts->FwdAmpOffCase_Lte08_M == PauUsrOff) && (Sts->IRoAlm.FwdAmpOnOff_Lte08_M == DISABLE) && (g_AmpPtr[PAU_LTE08_M_INX].InitSetFlag == TRUE))
			{
				if (Sts->IRoAlm.FwdAmpOnOff_Lte08_M != Sts->FwdAmpOnOff_Lte08_M)
				{
					if (g_SysSts->AmpSts.AmpDiffStsChkCnt[PAU_LTE08_M_INX]++ > 17)			//300mSec * 17 = About 5.1Sec 
					{
						g_PauCtrl[PAU_LTE08_M_INX].Amp_Ctrl.FwdAmpOnOff = Sts->FwdAmpOnOff_Lte08_M;
						g_PauCtrl[PAU_LTE08_M_INX].Amp_Ctrl.Flag.FwdAmpOnOff = SET;
						g_SysSts->AmpSts.AmpDiffStsChkCnt[PAU_LTE08_M_INX] = 0;
					}
				}
				else
				{
					g_SysSts->AmpSts.AmpDiffStsChkCnt[PAU_LTE08_M_INX] = 0;
				}
			}
		}
#endif /* NEVER */


		////////////////////////////////////////////////////////////////////////////////
		// AMP Status
		////////////////////////////////////////////////////////////////////////////////
		// Forward Power
		FwdOutPwrCheck((INT8U *)&Ptr->Amp_Sts.AmpFwdPwr[0], (INT8U *)&Sts->FwdPwr_Lte08_M[0], g_SysSts->AmpSts.PauRealAmpOnOff[PAU_LTE08_M_INX]);//Sts->IRoAlm.FwdAmpOnOff_Lte08_M);

		if (AmpPwrLimitAlarmCheck((INT8U *)&Sts->FwdPwr_Lte08_M[0], (INT8U *)&Sts->FwdOutUpperLmt_Lte08_M[0], Sts->IRoAlm.FwdOutUpperLmt_Lte08_M, TRUE) == ALARM)		//Upper Lmt Alarm 
		{
			 memcpy((INT8U *)&Sts->A_FwdOutUpperLmt[PAU_LTE08_M_INX][0], (INT8U *)&Sts->FwdPwr_Lte08_M[0], 2);	//2021-09-24
		}
		else memcpy((INT8U *)&Sts->N_FwdOutUpperLmt[PAU_LTE08_M_INX][0], (INT8U *)&Sts->FwdPwr_Lte08_M[0], 2);	//2021-09-24

		if (AmpPwrLimitAlarmCheck((INT8U *)&Sts->FwdPwr_Lte08_M[0], (INT8U *)&Sts->FwdOutLowerLmt_Lte08_M[0], Sts->IRoAlm.FwdOutLowerLmt_Lte08_M, FALSE) == ALARM)		//Lower Lmt Alarm 
		{
			 memcpy((INT8U *)&Sts->A_FwdOutLowerLmt[PAU_LTE08_M_INX][0], (INT8U *)&Sts->FwdPwr_Lte08_M[0], 2);	//2021-09-24
		}
		else memcpy((INT8U *)&Sts->N_FwdOutLowerLmt[PAU_LTE08_M_INX][0], (INT8U *)&Sts->FwdPwr_Lte08_M[0], 2);	//2021-09-24

		FwdOutCalPwrCheck(PAU_LTE08_M_INX);	//Forward Out Calculation Power
		// Temp
		AmpTempCheck((INT8U *)&Ptr->Amp_Sts.Temp[0], PAU_LTE08_M_INX);
		// Retrun Loss
		_0dot1dBToIntegerdotDecimal((INT8U *)&Ptr->Amp_Sts.ReturnLoss, (INT8U *)&Sts->AmpStsRetrunLoss.Lte08_M);
		// Capacity
		Sts->FwdAmpCapability_Lte08_M = ((Ptr->Amp_Sts.Capacity[0] << 8) | Ptr->Amp_Sts.Capacity[1]) / 10;
		// Dc Voltage
		memcpy((INT8U *)&Sts->AmpDcVolt.Lte08_M, 			(INT8U *)&Ptr->Amp_Sts.DcVolt, 2);
		// Vswr	
		memcpy((INT8U *)&Sts->FwdAmpVSWRFail_Lte08_M[0], 			(INT8U *)&Ptr->Amp_Sts.Vswr, 2);

		///////////////////////////////////////////////////////////////////////////////
		// 	Threshold Information
		///////////////////////////////////////////////////////////////////////////////
		_0dot1dBToIntegerdotDecimal((INT8U *)&Ptr->Amp_Threshold.OverTempLmt, 			(INT8U *)&Sts->AmpThresholdOverTempLmt.Lte08_M);
		_0dot1dBToIntegerdotDecimal((INT8U *)&Ptr->Amp_Threshold.OverTempRecoveryLmt, 	(INT8U *)&Sts->AmpThresholdOverTempRecovery.Lte08_M);
		_0dot1dBToIntegerdotDecimal((INT8U *)&Ptr->Amp_Threshold.OverPowerLmt, 			(INT8U *)&Sts->AmpThresholdOverPwrLmt.Lte08_M);
		_0dot1dBToIntegerdotDecimal((INT8U *)&Ptr->Amp_Threshold.ReturnLossLmt, 		(INT8U *)&Sts->AmpThresholdReturnLossLmt.Lte08_M);
		_0dot1dBToIntegerdotDecimal((INT8U *)&Ptr->Amp_Threshold.ReturnLossRecoveryLmt, (INT8U *)&Sts->AmpThresholdReturnLossRecovery.Lte08_M);
		////////////////////////////////////////////////////////////////////////////
		// 	Offset Information
		////////////////////////////////////////////////////////////////////////////
		Sts->FwdPwrOffset.Lte08_M = Ptr->Amp_Offset.FwdPwrOffset[1];
	 	Sts->AmpFeedBackPwrOffset.Lte08_M 	= Ptr->Amp_Offset.FeedBack0Offset[1];
		Sts->Rvs0InPwrOffset.Lte08_M	 	= RxPwrOffsetCheck((INT8U *)&Ptr->Amp_Offset.Rx0InPwrOffset[0]);
		Sts->Rvs0OutPwrOffset.Lte08_M	 	= RxPwrOffsetCheck((INT8U *)&Ptr->Amp_Offset.Rx0OutPwrOffset[0]);
		memcpy((INT8U *)&Sts->AmpFwdDelayOffset.Lte08_M,  (INT8U *)&Ptr->Amp_Offset.Tx0DelayOffset, 2);
		memcpy((INT8U *)&Sts->AmpRvs0DelayOffset.Lte08_M, (INT8U *)&Ptr->Amp_Offset.Rx0DelayOffset, 2);
		////////////////////////////////////////////////////////////////////////
		// 	TRx Path  Alarm
		////////////////////////////////////////////////////////////////////////
//2016-11-08		if ( (g_SysSts->AmpSts.AmdStandbyModeStep != AMP_STANDBY_MODE_INIT_CHECK) && 
//2016-11-08		     (g_SysSts->AmpSts.AmdStandbyAmpEnter[PAU_LTE08_M_INX] == ENABLE) )
//2016-11-08		{		
//2016-11-08			Sts->IRoAlm.DrvRvsAmpOnOff_Lte08_M = ENABLE;	//g_SysSts->AmpSts.AmpStandbyModeRvsAmpBpVal[PAU_LTE08_M_INX];
//2016-11-08		}
//2016-11-08		else
//2016-11-08		{
//2025 pncr 25-12-03			Sts->IRoAlm.DrvRvsAmpOnOff_Lte08_M = Ptr->Amp_TRxPathAlm.Bit.Rx0PathEn;		//Alarm
//2016-11-08		}	

		//2025 pncr 25-12-03
		if ((g_SysSts->AmpSts.AmdStandbyAmpEnter[PAU_LTE08_M_INX] == ENABLE) ||
		    (g_SysSts->AmpSts.MimoStandbyAmpEnter[PAU_LTE08_M_INX] == ENABLE) ||
		    (g_SysSts->AmpSts.CellSleepModeEnter[PAU_LTE08_M_INX] == ENABLE) )	
		{
			Sts->IRoAlm.DrvRvsAmpOnOff_Lte08_M = ENABLE;	//
		}	
		else
		{
			Sts->IRoAlm.DrvRvsAmpOnOff_Lte08_M = Ptr->Amp_TRxPathAlm.Bit.Rx0PathEn;		//Alarm
		}
		//
		Sts->DrvRvsAmpOnOff_Lte08_M 		= Ptr->Amp_TRxPathAlm.Bit.Rx0PathEn;		//Rx Amp On/Off Status

		if (Ptr->Amp_TRxPathAlm.Bit.Fb0PllAlm || Ptr->Amp_TRxPathAlm.Bit.Rx0PllAlm) 	Sts->IRoAlm.LocalFail_Lte08_M = ALARM;
		else 																			Sts->IRoAlm.LocalFail_Lte08_M = NORMAL;

//		Sts->IRoAlm.FwdAmpFail_Lte08_M = Ptr->Amp_TRxPathAlm.Bit.TxDeviceAlm;
		Sts->IRoAlm.RvsAmpFail_Lte08_M = Ptr->Amp_TRxPathAlm.Bit.Rx0DeviceAlm;
		Sts->IRoAlm.RvsOverIn_Lte08_M 	= Ptr->Amp_TRxPathAlm.Bit.Rx0OverInAlm;
		////////////////////////////////////////////////////////////////////////
		// 	TRx Path Status
		////////////////////////////////////////////////////////////////////////
		//TX
		InitAttBackupCtrl(PAU_LTE08_M_INX, Ptr->Amp_TRxPathSts.Tx0Attn);		//2018-11-05 WaveAmp issue Att

		if ( (g_SysSts->AmpSts.TplAttCtrlSetFlag[PAU_LTE08_M_INX] == TRUE) && 		//2020-04-16 20pncr		
			 (Ptr->Amp_TRxPathSts.Tx0TplAttn != g_PauCtrl[PAU_LTE08_M_INX].Amp_TRxPath.Tx0TplAttn) )
		{
			g_SysSts->AmpSts.CurTplAttn[PAU_LTE08_M_INX] = 0xFF;		//Re Control
		}						
		Sts->FwdOutAttn_Lte08_M 			= Ptr->Amp_TRxPathSts.Tx0Attn;
		Sts->FwdOutVariAttn_Lte08_M 		= Ptr->Amp_TRxPathSts.Tx0TplAttn;
		Sts->AmpStsTx0TplAttn.Lte08_M 		= Ptr->Amp_TRxPathSts.Tx0TplAttn;
		Sts->AmpFwdOffsetAttn.Lte08_M		= Ptr->Amp_TRxPathSts.Tx0OffsetAttn;
//		Sts->FwdTempAttn.Lte08_M			= Ptr->Amp_TRxPathSts.TxTempAttn;			//2016-07-22 ODU
		//FeedBack
		Sts->AmpFeedBackAtt.Lte08_M 		= Ptr->Amp_TRxPathSts.Fb0Attn;
		Sts->AmpFeedBackTempAtt.Lte08_M 	= Ptr->Amp_TRxPathSts.Fb0TempAttn;
		Sts->AmpFeedBackAttOffset.Lte08_M 	= Ptr->Amp_TRxPathSts.Fb0OffsetAttn;
		memcpy((INT8U *)&Sts->AmpFeedBackPwr.Lte08_M[0], (INT8U *)&Ptr->Amp_TRxPathSts.Fb0Pwr[0], 2);
		//Tx0 Pll Freq x
		//Rx0
		_0dot1dBToIntegerdotDecimal((INT8U *)&Ptr->Amp_TRxPathSts.Rx0OutPwr, 	(INT8U *)&Sts->Rvs0OutPwr.Lte08_M);
		_0dot1dBToIntegerdotDecimal((INT8U *)&Ptr->Amp_TRxPathSts.Rx0InPwr, 	(INT8U *)&Sts->Rvs0InPwr.Lte08_M);
#if 0	//2021-09-24:11-25		//2021-09-24
		// Rssi
		memcpy((INT8U *)&Sts->Rssi_Lte08_M[0], (INT8U *)&Sts->Rvs0InPwr.Lte08_M[0], 2);
		if (AmpPwrLimitAlarmCheck((INT8U *)&Sts->Rvs0InPwr.Lte08_M[0], (INT8U *)&Sts->Rssi_High_Lte08_M[0], Sts->IRoAlm.Rssi_High_Lte08_M, TRUE) == ALARM)		//Upper Lmt Alarm 
		{
			 memcpy((INT8U *)&Sts->A_Rssi_High_Lte08_M[0], (INT8U *)&Sts->Rvs0InPwr.Lte08_M[0], 2);
		}
		else memcpy((INT8U *)&Sts->N_Rssi_High_Lte08_M[0], (INT8U *)&Sts->Rvs0InPwr.Lte08_M[0], 2);
#endif /* NEVER */
		
		_0dot1dBToIntegerdotDecimal((INT8U *)&Ptr->Amp_TRxPathSts.Rx0AlcLvl, 	(INT8U *)&Sts->Rvs0InALCLvl.Lte08_M);
		_0dot1dBToIntegerdotDecimal((INT8U *)&Ptr->Amp_TRxPathSts.Rx0SDLvl, 	(INT8U *)&Sts->Rvs0SDLvl.Lte08_M);
		Sts->Rvs0Attn.Lte08_M				= Ptr->Amp_TRxPathSts.Rx0Attn;
		Sts->Rvs0OffsetAttn.Lte08_M			= Ptr->Amp_TRxPathSts.Rx0OffsetAttn;
		//Sts->Rvs0TempAttn.Lte08_M			= Ptr->Amp_TRxPathSts.RxTempAttn;			//2016-07-22 ODU
		Sts->AmpStsRvs0AlcAttn.Lte08_M		= Ptr->Amp_TRxPathSts.Rx0AlcAttn;
		Sts->RvsGainBalance_Lte08_M			= Ptr->Amp_TRxPathSts.Rx0GainBalance / 2;	//2016-11-09 Amp 0.5Step	;	//amp 1Step, GUI 1Step
		Sts->Rvs0InALCOnOff.Lte08_M			= Ptr->Amp_TRxPathSts.Rx0AlcOnOff;
		Sts->RvsGainBalanceOnOff.Lte08_M 	= Ptr->Amp_TRxPathSts.Rx0GainBalanceOnOff;	//Step

		memcpy((INT8U *)&Sts->AmpFeedBackPllFreq.Lte08_M, 	(INT8U *)&Ptr->Amp_TRxPathSts.Fb0PllFreq, 4);
		memcpy((INT8U *)&Sts->AmpStsRx0PllFreq.Lte08_M, 	(INT8U *)&Ptr->Amp_TRxPathSts.Rx0PllFreq, 4);
		memcpy((INT8U *)&Sts->AmpStsRx0DetVolt.Lte08_M, 	(INT8U *)&Ptr->Amp_TRxPathSts.Rx0PwrVoltage, 2);
		//CW
		//2016-10-28	Sts->CWOnOff_Lte08_M = Ptr->Amp_TRxPathSts.Cw0OnOff;
		//2016-10-28	memcpy((INT8U *)&Sts->CWFreq_Lte08_M[0], (INT8U *)&Ptr->Amp_TRxPathSts.Cw0PllFreq, 4);


		//CW
		if (Ptr->Amp_TRxPathSts.Cw0OnOff == ENABLE)
		{
			if (g_SysSts->CwSts.CWOnOffChk[CW_RVS_LTE08_M] == ENABLE)		//2017-02-21
			{
				Sts->CWOnOff_2G_M = DISABLE;
				Sts->CWOnOff_Lte08_M = ENABLE;
			}
			else if (g_SysSts->CwSts.CWOnOffChk[CW_RVS_2G_M] == ENABLE)		//2017-02-21
			{
				Sts->CWOnOff_2G_M = ENABLE;
				Sts->CWOnOff_Lte08_M = DISABLE;
			}
			else if(memcmp((char *)&g_IRoSts->CWFreq_2G_M[0], (char *)&g_PauCtrl[PAU_LTE08_M_INX].Amp_TRxPath.Cw0PllFreq[0], 4) == 0)
			{
				Sts->CWOnOff_2G_M = ENABLE;
				Sts->CWOnOff_Lte08_M = DISABLE;
			}
			else if(memcmp((char *)&g_IRoSts->CWFreq_Lte08_M[0], (char *)&g_PauCtrl[PAU_LTE08_M_INX].Amp_TRxPath.Cw0PllFreq[0], 4) == 0)
			{
				Sts->CWOnOff_2G_M = DISABLE;
				Sts->CWOnOff_Lte08_M = ENABLE;
			}	
			else //Cw Freq Error
			{
				g_PauCtrl[PAU_LTE08_M_INX].Amp_TRxPath.Cw0OnOff 	= DISABLE;		
				g_PauCtrl[PAU_LTE08_M_INX].Amp_TRxPath.Flag.Cw0OnOff = AmpUseFlagReturnFunc(PAU_LTE08_M_INX);
				
				Sts->CWOnOff_2G_M = DISABLE;
				Sts->CWOnOff_Lte08_M = DISABLE;
			}
		}
		else
		{
			Sts->CWOnOff_2G_M = DISABLE;
			Sts->CWOnOff_Lte08_M = DISABLE;
		}
		
#if 0
		fw_dbgf( D_PRO_CK, VT_BLUE "Mimo [%d]\n" VT_END, (Ptr->Amp_TRxPathSts.CwPllFreq[0]<<24) |
														(Ptr->Amp_TRxPathSts.CwPllFreq[1]<<16) |
														(Ptr->Amp_TRxPathSts.CwPllFreq[2]<<8) |
														(Ptr->Amp_TRxPathSts.CwPllFreq[3]));	
#endif
#ifdef NEVER
//		Sts->TempCompOnOff.Lte08_M 		= Ptr->Amp_TRxPathSts.TempCompOnOff;	//2016-07-22 ODU
		if (Sts->TempCompOnOff[PAU_LTE08_M_INX] != Ptr->Amp_TRxPathSts.TempCompOnOff)
		{
			g_PauCtrl[PAU_LTE08_M_INX].Amp_TRxPath.TempCompOnOff 	   = Sts->TempCompOnOff[PAU_LTE08_M_INX];
			g_PauCtrl[PAU_LTE08_M_INX].Amp_TRxPath.Flag.TempCompOnOff = SET;
		}
#endif /* NEVER */

		g_SysSts->AmpSts.PauSdOnOff[PAU_LTE08_M_INX] = Ptr->Amp_TRxPathSts.AutoSDOnOff;
		if (g_IRoSts->AutoSDOnOff != Ptr->Amp_TRxPathSts.AutoSDOnOff)
		{
			g_PauCtrl[PAU_LTE08_M_INX].Amp_TRxPath.AutoSDOnOff = g_IRoSts->AutoSDOnOff;
			g_PauCtrl[PAU_LTE08_M_INX].Amp_TRxPath.Flag.AutoSDOnOff = SET;
		}				
		Sts->AmpAttPairOnOff.Lte08_M		= Ptr->Amp_TRxPathSts.AttnPariOnOff;
		memcpy((INT8U *)&Sts->AmpDlState_Lte08_M[0], 	(INT8U *)&Ptr->Amp_TRxPathSts.AmpFwDlState[0], 2);

		g_SysSts->AmpSts.Pau1stAttnRecv[PAU_LTE08_M_INX] = TRUE;
		
		if(g_SysSts->AmpSts.PauComCheckCnt[PAU_LTE08_M_INX]++ > 2)
		{
			g_SysSts->AmpSts.TPLCheckFalg[PAU_LTE08_M_INX] = TRUE;
		}

	}
	////////////////////// LTE1.8 SISO ///////////////////////////////////////////////////////////////////////////////////////////////
	else if ((nPtr->Index == PAU_LTE18_S_INX) && (AmpUseFlagReturnFunc(PAU_LTE18_S_INX)))
	{
		CheckFlag = TRUE;
		////////////////////////////////////////////////////////////////////////////
		// AMP Alarm
		////////////////////////////////////////////////////////////////////////////
		//Sts->IRoAlm.FwdAmpOnOff_Lte18_S 		= Ptr->Amp_Alarm.Bit.EnableStatus;
		if (g_SysSts->RvsDigPwrPayLoadOffFlagCnt[PAU_LTE18_S_INX] > 0) g_SysSts->RvsDigPwrPayLoadOffFlagCnt[PAU_LTE18_S_INX]--;		//2018-10-08 UDA
		//2018-10-08 UDA
		//2021-09-24 RssiPayLoadCtrlSts	
		if ((Pd_Dig_Alm_Check() == ALARM) ||	//( (Pd_Dig_Alm_Check() == ALARM) || (g_SysSts->AmpSts.RvsDigPwrPayLoadOffFlag[PAU_LTE18_S_INX] == TRUE) )
		    (g_SysSts->RvsDigPwrPayLoadOffFlagCnt[PAU_LTE18_S_INX] > 0) ||
	  		(g_SysSts->RssiPayLoadCtrlSts[PAU_LTE18_S_INX] < RSSI_PAYLOAD_RECOVERY_WAIT_TIME) ||		    
		    (g_SysSts->AmpSts.AmdStandbyAmpEnter[PAU_LTE18_S_INX] == ENABLE) ||
		    (g_SysSts->AmpSts.MimoStandbyAmpEnter[PAU_LTE18_S_INX] == ENABLE) ||
		   (g_SysSts->AmpSts.CellSleepModeEnter[PAU_LTE18_S_INX] == ENABLE) )	//2020-06-05 2pncr		|| (g_SysSts->AmpSts.AsmSchModeEnterFlag[PAU_LTE18_S_INX] == TRUE) )				//2020-04-16 20pncr
		{
			//Sts->IRoAlm.FwdAmpOnOff_Lte18_S 		= Ptr->Amp_Alarm.Bit.EnableStatus;
			Sts->IRoAlm.FwdAmpOnOff_Lte18_S 		= ENABLE;	//2021-09-24
		}
		else
		{
			Sts->IRoAlm.FwdAmpOnOff_Lte18_S 		= Ptr->Amp_Alarm.Bit.EnableStatus;
		}			
		g_SysSts->AmpSts.PauRealAmpOnOff[PAU_LTE18_S_INX] = Ptr->Amp_Alarm.Bit.EnableStatus;
		Sts->IRoAlm.FwdAmpHighTempFail_Lte18_S	= Ptr->Amp_Alarm.Bit.HighTempAlarm;
		Sts->IRoAlm.FwdAmpDCFail_Lte18_S		= Ptr->Amp_Alarm.Bit.DCFailAlarm;
		Sts->IRoAlm.FwdAmpVSWRFail_Lte18_S		= Ptr->Amp_Alarm.Bit.VSWRAlarm;
		
		Sts->IRoAlm.FwdAmpOvrPwrFail_Lte18_S	= Ptr->Amp_Alarm.Bit.OverPwrAlarm;

#if 0
		if (g_SysSts->AmpSts.DL_SW_Step_Lte18 == DL_SW_END)
		{
			Sts->IRoAlm.FwdAmpDeviceFail_Lte18_S	= ALARM;		
		}
		else
		{
			Sts->IRoAlm.FwdAmpDeviceFail_Lte18_S	= Ptr->Amp_Alarm.Bit.DeviceFail;
		}

		if (g_SysSts->AmpSts.CurrDeviceAlarm_Lte18 != Sts->IRoAlm.FwdAmpDeviceFail_Lte18_S)
		{
			g_SysSts->AmpSts.DL_SW_Cnt_Lte18 = 0;
			g_SysSts->AmpSts.CurrDeviceAlarm_Lte18 = Sts->IRoAlm.FwdAmpDeviceFail_Lte18_S;
		}
		else
		{
			if (Sts->IRoAlm.FwdAmpDeviceFail_Lte18_S == ALARM)
			{
				if (g_SysSts->AmpSts.DL_SW_Cnt_Lte18++ > 3)
				{
					g_SysSts->AmpSts.DL_SW_Cnt_Lte18 = 4;
				}
			}
		}
#endif

		Sts->IRoAlm.FwdAmpDeviceFail_Lte18_S	= Ptr->Amp_Alarm.Bit.DeviceFail;

		if (g_SysSts->AmpSts.CurrDeviceAlarm_Lte18 != Sts->IRoAlm.FwdAmpDeviceFail_Lte18_S)
		{
			g_SysSts->AmpSts.DL_SW_Cnt_Lte18 = 0;
			g_SysSts->AmpSts.CurrDeviceAlarm_Lte18 = Sts->IRoAlm.FwdAmpDeviceFail_Lte18_S;
		}

		if (Sts->IRoAlm.FwdAmpDeviceFail_Lte18_S == ALARM)
		{
			if (g_SysSts->AmpSts.DL_SW_Cnt_Lte18++ > 3)
			{
				g_SysSts->AmpSts.DL_SW_Cnt_Lte18 = 4;
			}
		}



		//Agent_Lock();
		if ((g_SysSts->AmpSts.BattExtModeStep != BATT_AC_ALM_CHECK) || (g_SysSts->AmpSts.AmdStandbyModeStep != AMP_STANDBY_MODE_INIT_CHECK) || (Get_CellSleepModeStep(PAU_LTE18_S_INX) == TRUE) ) //2020-06-05 20pncr		//2020-04-16 20pncr)	//2020-04-16 20pncr		//Alarm Mask 泥섎━.
		{
			if ((g_SysSts->AmpSts.BattExtAmpOnOffBp[PAU_LTE18_S_INX] == ENABLE ) || (g_SysSts->AmpSts.AmdStandbyAmpOnOffBp[PAU_LTE18_S_INX] == ENABLE))		//2014-02-09
			{
				Sts->IRoAlm.FwdAmpOnOff_Lte18_S = ENABLE;
				
				if ((Ptr->Amp_Alarm.Bit.EnableStatus == ENABLE) && (g_SysSts->AmpSts.AmdStandbyAmpOnOffBp[PAU_LTE18_S_INX] == ENABLE) && (Get_AmpStandbyModeStep() != AMP_STANDBY_MODE_INIT_CHECK) && (Get_CellSleepModeStep(PAU_LTE18_S_INX) == FALSE))	//2020-06-05 20pncr				//2020-04-16 20pncr		(g_SysSts->AmpSts.AmdStandbyModeStep != AMP_STANDBY_MODE_INIT_CHECK))
				{
					g_SysSts->AmpSts.currAmpStandbyModePath.PAU_LTE18_S = ~Sts->AmpStandbyModePath.PAU_LTE18_S;
				}
			}
			else
			{
				if(Sts->IRoAlm.FwdAmpOnOff_Lte18_S) // Off
				{
					if(Sts->FwdAmpOnOff_Lte18_S == DISABLE)
					{
						Sts->FwdAmpOffCase_Lte18_S = PauUsrOff; // __USER
					}
					else
					{
						
						if ((Sts->PauSwSts.Lte18_S != ENABLE) && (g_SysSts->PsuSts.FirstReciveFlag == TRUE))
						{
							Sts->FwdAmpOffCase_Lte18_S	= PauSubPwrSw;
						}
						else
						{
							 	 if (g_SysSts->AmpSts.CellSleepModeEnter[PAU_LTE18_S_INX] == ENABLE)	Sts->FwdAmpOffCase_Lte18_S = PauCellSleepMode;	//2020-06-05 20pncr		//2020-04-16 20pncr
							else if (g_SysSts->SDSts.SdStep_DigBD == _ShutDown) Sts->FwdAmpOffCase_Lte18_S = PauDigitalBoard; 
							else if (g_SysSts->SDSts.SdStep_PD    == _ShutDown)	Sts->FwdAmpOffCase_Lte18_S = PauPdFail; 
							else if ( ((g_SysSts->AmpSts.PauAutoOffMode[PAU_AUTO_INDEX_LTE18].SisoOffFlag == TRUE) && 
							           (g_SysSts->AmpSts.PauAutoOffMode[PAU_AUTO_INDEX_LTE18].SisoOffStsFlag == TRUE) ) )
							{
							          											Sts->FwdAmpOffCase_Lte18_S = PauDevAutoShutDn; 
							}
							else if (Get_DeviceFailAlarm_SD(PAU_LTE18_S_INX) == TRUE) Sts->FwdAmpOffCase_Lte18_S = PauDevAutoShutDn;		//2017-03-08
							else if (Get_LocalAlarm_SD(PAU_LTE18_S_INX) == TRUE) Sts->FwdAmpOffCase_Lte18_S = PauPllUnlock;		//2017-01-24 tnl							          											
							else												Sts->FwdAmpOffCase_Lte18_S = RetOffCause(Ptr->Amp_Alarm.Bit.DisableCause);
						}
					}				
				}
				//else Sts->AmpOffCase_Lte18_S	= RetOffCause(Ptr->Amp_Alarm2.Bit.DisableCause);
			}

		}
		else
		{
			if(Sts->IRoAlm.FwdAmpOnOff_Lte18_S) // Off
			{
				if(Sts->FwdAmpOnOff_Lte18_S == DISABLE)
				{
					Sts->FwdAmpOffCase_Lte18_S = PauUsrOff; // __USER
				}
				else
				{
					if ((Sts->PauSwSts.Lte18_S != ENABLE) && (g_SysSts->PsuSts.FirstReciveFlag == TRUE))
					{
						Sts->FwdAmpOffCase_Lte18_S	= PauSubPwrSw;
					}
					else
					{
						 	 if (g_SysSts->AmpSts.CellSleepModeEnter[PAU_LTE18_S_INX] == ENABLE)	Sts->FwdAmpOffCase_Lte18_S = PauCellSleepMode;	//2020-06-05 20pncr		//2020-04-16 20pncr
						else if (g_SysSts->SDSts.SdStep_DigBD == _ShutDown) Sts->FwdAmpOffCase_Lte18_S = PauDigitalBoard; 
						else if (g_SysSts->SDSts.SdStep_PD    == _ShutDown)	Sts->FwdAmpOffCase_Lte18_S = PauPdFail; 
						else if ( ((g_SysSts->AmpSts.PauAutoOffMode[PAU_AUTO_INDEX_LTE18].SisoOffFlag == TRUE) && 
						           (g_SysSts->AmpSts.PauAutoOffMode[PAU_AUTO_INDEX_LTE18].SisoOffStsFlag == TRUE) ) )
						{
						          											Sts->FwdAmpOffCase_Lte18_S = PauDevAutoShutDn; 
						}
						else if (Get_DeviceFailAlarm_SD(PAU_LTE18_S_INX) == TRUE) Sts->FwdAmpOffCase_Lte18_S = PauDevAutoShutDn;		//2017-03-08
						else if (Get_LocalAlarm_SD(PAU_LTE18_S_INX) == TRUE) Sts->FwdAmpOffCase_Lte18_S = PauPllUnlock;		//2017-01-24 tnl							          											
						else 						   						Sts->FwdAmpOffCase_Lte18_S = RetOffCause(Ptr->Amp_Alarm.Bit.DisableCause);
					}
				}
			}
			//else Sts->AmpOffCase_Lte18_S	= RetOffCause(Ptr->Amp_Alarm2.Bit.DisableCause);
		}

		//Agent_Unlock();	

#if 0

		//if((BattExtModeStep == BATT_AC_ALM_CHECK) && (MimoStandbyModeLteStep == MIMO_STANDBY_MODE_INIT_CHECK) && (AmdStandbyModeStep == AMP_STANDBY_MODE_INIT_CHECK)) (g_SysSts->AmpSts.AmdStandbyModeStep == AMP_STANDBY_MODE_INIT_CHECK)		//Alarm Mask 泥섎━.
		{
			if ((Sts->FwdAmpOffCase_Lte18_S == PauUsrOff) && (Sts->IRoAlm.FwdAmpOnOff_Lte18_S != Sts->FwdAmpOnOff_Lte18_S) && (g_AmpPtr[PAU_LTE18_S_INX].InitSetFlag == TRUE))
			{
				g_PauCtrl[PAU_LTE18_S_INX].Amp_Ctrl.FwdAmpOnOff = Sts->FwdAmpOnOff_Lte18_S;
				g_PauCtrl[PAU_LTE18_S_INX].Amp_Ctrl.Flag.FwdAmpOnOff = SET;
			}
		}
		
#endif

#if 1	//2016-07-11
		if ((Sts->FwdAmpOffCase_Lte18_S == PauUsrOff) && (Sts->IRoAlm.FwdAmpOnOff_Lte18_S == DISABLE) && (g_AmpPtr[PAU_LTE18_S_INX].InitSetFlag == TRUE))
		{
			if (Sts->IRoAlm.FwdAmpOnOff_Lte18_S != Sts->FwdAmpOnOff_Lte18_S)
			{
				if (g_SysSts->AmpSts.AmpDiffStsChkCnt[PAU_LTE18_S_INX]++ > 17)			//300mSec * 17 = About 5.1Sec 
				{
					g_PauCtrl[PAU_LTE18_S_INX].Amp_Ctrl.FwdAmpOnOff = Sts->FwdAmpOnOff_Lte18_S;
					g_PauCtrl[PAU_LTE18_S_INX].Amp_Ctrl.Flag.FwdAmpOnOff = SET;
					g_SysSts->AmpSts.AmpDiffStsChkCnt[PAU_LTE18_S_INX] = 0;
				}
			}
			else
			{
				g_SysSts->AmpSts.AmpDiffStsChkCnt[PAU_LTE18_S_INX] = 0;
			}
		}
#endif /* NEVER */

		////////////////////////////////////////////////////////////////////////////////
		// AMP Status
		////////////////////////////////////////////////////////////////////////////////
		// Forward Power
		FwdOutPwrCheck((INT8U *)&Ptr->Amp_Sts.AmpFwdPwr[0], (INT8U *)&Sts->FwdPwr_Lte18_S[0], g_SysSts->AmpSts.PauRealAmpOnOff[PAU_LTE18_S_INX]);//Sts->IRoAlm.FwdAmpOnOff_Lte18_S);

		if (AmpPwrLimitAlarmCheck((INT8U *)&Sts->FwdPwr_Lte18_S[0], (INT8U *)&Sts->FwdOutUpperLmt_Lte18_S[0], Sts->IRoAlm.FwdOutUpperLmt_Lte18_S, TRUE) == ALARM)		//Upper Lmt Alarm 
		{
			 memcpy((INT8U *)&Sts->A_FwdOutUpperLmt[PAU_LTE18_S_INX][0], (INT8U *)&Sts->FwdPwr_Lte18_S[0], 2);	//2021-09-24
		}
		else memcpy((INT8U *)&Sts->N_FwdOutUpperLmt[PAU_LTE18_S_INX][0], (INT8U *)&Sts->FwdPwr_Lte18_S[0], 2);	//2021-09-24

		if (AmpPwrLimitAlarmCheck((INT8U *)&Sts->FwdPwr_Lte18_S[0], (INT8U *)&Sts->FwdOutLowerLmt_Lte18_S[0], Sts->IRoAlm.FwdOutLowerLmt_Lte18_S, FALSE) == ALARM)		//Lower Lmt Alarm 
		{
			 memcpy((INT8U *)&Sts->A_FwdOutLowerLmt[PAU_LTE18_S_INX][0], (INT8U *)&Sts->FwdPwr_Lte18_S[0], 2);	//2021-09-24
		}
		else memcpy((INT8U *)&Sts->N_FwdOutLowerLmt[PAU_LTE18_S_INX][0], (INT8U *)&Sts->FwdPwr_Lte18_S[0], 2);	//2021-09-24

		FwdOutCalPwrCheck(PAU_LTE18_S_INX);	//Forward Out Calculation Power
		// Temp
		AmpTempCheck((INT8U *)&Ptr->Amp_Sts.Temp[0], PAU_LTE18_S_INX);
		// Retrun Loss
		_0dot1dBToIntegerdotDecimal((INT8U *)&Ptr->Amp_Sts.ReturnLoss, (INT8U *)&Sts->AmpStsRetrunLoss.Lte18_S);
		// Capacity
		Sts->FwdAmpCapability_Lte18_S = ((Ptr->Amp_Sts.Capacity[0] << 8) | Ptr->Amp_Sts.Capacity[1]) / 10;
		// Dc Voltage
		memcpy((INT8U *)&Sts->AmpDcVolt.Lte18_S, 			(INT8U *)&Ptr->Amp_Sts.DcVolt, 2);
		// Vswr	
		memcpy((INT8U *)&Sts->FwdAmpVSWRFail_Lte18_S[0], 			(INT8U *)&Ptr->Amp_Sts.Vswr, 2);
		
		///////////////////////////////////////////////////////////////////////////////
		// 	Threshold Information
		///////////////////////////////////////////////////////////////////////////////
		_0dot1dBToIntegerdotDecimal((INT8U *)&Ptr->Amp_Threshold.OverTempLmt, 			(INT8U *)&Sts->AmpThresholdOverTempLmt.Lte18_S);
		_0dot1dBToIntegerdotDecimal((INT8U *)&Ptr->Amp_Threshold.OverTempRecoveryLmt, 	(INT8U *)&Sts->AmpThresholdOverTempRecovery.Lte18_S);
		_0dot1dBToIntegerdotDecimal((INT8U *)&Ptr->Amp_Threshold.OverPowerLmt, 			(INT8U *)&Sts->AmpThresholdOverPwrLmt.Lte18_S);
		_0dot1dBToIntegerdotDecimal((INT8U *)&Ptr->Amp_Threshold.ReturnLossLmt, 		(INT8U *)&Sts->AmpThresholdReturnLossLmt.Lte18_S);
		_0dot1dBToIntegerdotDecimal((INT8U *)&Ptr->Amp_Threshold.ReturnLossRecoveryLmt, (INT8U *)&Sts->AmpThresholdReturnLossRecovery.Lte18_S);
		////////////////////////////////////////////////////////////////////////////
		// 	Offset Information
		////////////////////////////////////////////////////////////////////////////
		Sts->FwdPwrOffset.Lte18_S 			= Ptr->Amp_Offset.FwdPwrOffset[1];
 		Sts->AmpFeedBackPwrOffset.Lte18_S 	= Ptr->Amp_Offset.FeedBack0Offset[1];
		Sts->Rvs0InPwrOffset.Lte18_S	 	= RxPwrOffsetCheck((INT8U *)&Ptr->Amp_Offset.Rx0InPwrOffset[0]);
		Sts->Rvs0OutPwrOffset.Lte18_S	 	= RxPwrOffsetCheck((INT8U *)&Ptr->Amp_Offset.Rx0OutPwrOffset[0]);
		memcpy((INT8U *)&Sts->AmpFwdDelayOffset.Lte18_S,  (INT8U *)&Ptr->Amp_Offset.Tx0DelayOffset, 2);
		memcpy((INT8U *)&Sts->AmpRvs0DelayOffset.Lte18_S, (INT8U *)&Ptr->Amp_Offset.Rx0DelayOffset, 2);
		////////////////////////////////////////////////////////////////////////
		// 	TRx Path Alarm
		////////////////////////////////////////////////////////////////////////
//2016-11-08		if ( (g_SysSts->AmpSts.AmdStandbyModeStep != AMP_STANDBY_MODE_INIT_CHECK) && 
//2016-11-08		     (g_SysSts->AmpSts.AmdStandbyAmpEnter[PAU_LTE18_S_INX] == ENABLE) )
//2016-11-08		{		
//2016-11-08			Sts->IRoAlm.DrvRvsAmpOnOff_Lte18_S = ENABLE;	//g_SysSts->AmpSts.AmpStandbyModeRvsAmpBpVal[PAU_LTE18_S_INX];
//2016-11-08		}
//2016-11-08		else
//2016-11-08		{
//2025 pncr 25-12-03			Sts->IRoAlm.DrvRvsAmpOnOff_Lte18_S = Ptr->Amp_TRxPathAlm.Bit.Rx0PathEn;		//Alarm
//2016-11-08		}	

		//2025 pncr 25-12-03
		if ((g_SysSts->AmpSts.AmdStandbyAmpEnter[PAU_LTE18_S_INX] == ENABLE) ||
		    (g_SysSts->AmpSts.MimoStandbyAmpEnter[PAU_LTE18_S_INX] == ENABLE) ||
		    (g_SysSts->AmpSts.CellSleepModeEnter[PAU_LTE18_S_INX] == ENABLE) )	
		{
			Sts->IRoAlm.DrvRvsAmpOnOff_Lte18_S = ENABLE;	//
		}	
		else
		{
			Sts->IRoAlm.DrvRvsAmpOnOff_Lte18_S = Ptr->Amp_TRxPathAlm.Bit.Rx0PathEn;		//Alarm
		}
		//
		Sts->DrvRvsAmpOnOff_Lte18_S 		= Ptr->Amp_TRxPathAlm.Bit.Rx0PathEn;		//Rx Amp On/Off Status
#if 0
		if (g_SysSts->AmpSts.CurrRvsAmp_Lte08 != Sts->IRoAlm.DrvRvsAmpOnOff_Lte18_S)
		{
			g_SysSts->AmpSts.UL_SW_Cnt_Lte08 = 0;
			g_SysSts->AmpSts.CurrRvsAmp_Lte08 = Sts->IRoAlm.DrvRvsAmpOnOff_Lte18_S;
		}

		if (Sts->IRoAlm.DrvRvsAmpOnOff_Lte18_S == ALARM)
		{
			if (g_SysSts->AmpSts.UL_SW_Cnt_Lte08++ > 3)
			{
				g_SysSts->AmpSts.UL_SW_Cnt_Lte08 = 4;
			}
		}
#endif
		//FB PLL??
		if (Ptr->Amp_TRxPathAlm.Bit.Fb0PllAlm || Ptr->Amp_TRxPathAlm.Bit.Rx0PllAlm) 	Sts->IRoAlm.LocalFail_Lte18_S = ALARM;
		else 																			Sts->IRoAlm.LocalFail_Lte18_S = NORMAL;
//		Sts->IRoAlm.FwdAmpFail_Lte18_S = Ptr->Amp_TRxPathAlm.Bit.TxDeviceAlm;
		Sts->IRoAlm.RvsAmpFail_Lte18_S = Ptr->Amp_TRxPathAlm.Bit.Rx0DeviceAlm;
		Sts->IRoAlm.RvsOverIn_Lte18_S = Ptr->Amp_TRxPathAlm.Bit.Rx0OverInAlm;
		////////////////////////////////////////////////////////////////////////
		// 	TRx Path Status
		////////////////////////////////////////////////////////////////////////
		//TX
		InitAttBackupCtrl(PAU_LTE18_S_INX, Ptr->Amp_TRxPathSts.Tx0Attn);		//2018-11-05 WaveAmp issue Att

		if ( (g_SysSts->AmpSts.TplAttCtrlSetFlag[PAU_LTE18_S_INX] == TRUE) && 		//2020-04-16 20pncr		
			 (Ptr->Amp_TRxPathSts.Tx0TplAttn != g_PauCtrl[PAU_LTE18_S_INX].Amp_TRxPath.Tx0TplAttn) )
		{
			g_SysSts->AmpSts.CurTplAttn[PAU_LTE18_S_INX] = 0xFF;		//Re Control
		}			
		Sts->FwdOutAttn_Lte18_S 			= Ptr->Amp_TRxPathSts.Tx0Attn;
		Sts->FwdOutVariAttn_Lte18_S 		= Ptr->Amp_TRxPathSts.Tx0TplAttn;
		Sts->AmpStsTx0TplAttn.Lte18_S 		= Ptr->Amp_TRxPathSts.Tx0TplAttn;
		Sts->AmpFwdOffsetAttn.Lte18_S		= Ptr->Amp_TRxPathSts.Tx0OffsetAttn;
//		Sts->FwdTempAttn.Lte18_S				= Ptr->Amp_TRxPathSts.TxTempAttn;			//2016-07-22 ODU
		//FeedBack
		Sts->AmpFeedBackAtt.Lte18_S 		= Ptr->Amp_TRxPathSts.Fb0Attn;
		Sts->AmpFeedBackTempAtt.Lte18_S 	= Ptr->Amp_TRxPathSts.Fb0TempAttn;
		Sts->AmpFeedBackAttOffset.Lte18_S 	= Ptr->Amp_TRxPathSts.Fb0OffsetAttn;
		memcpy((INT8U *)&Sts->AmpFeedBackPwr.Lte18_S[0], (INT8U *)&Ptr->Amp_TRxPathSts.Fb0Pwr[0], 2);
		//Tx0 Pll Freq x
		//Rx0
		_0dot1dBToIntegerdotDecimal((INT8U *)&Ptr->Amp_TRxPathSts.Rx0OutPwr, 	(INT8U *)&Sts->Rvs0OutPwr.Lte18_S);
		_0dot1dBToIntegerdotDecimal((INT8U *)&Ptr->Amp_TRxPathSts.Rx0InPwr, 	(INT8U *)&Sts->Rvs0InPwr.Lte18_S);
#if 0	//2021-09-24:11-25		//2021-09-24
		// Rssi
		memcpy((INT8U *)&Sts->Rssi_Lte18_S[0], (INT8U *)&Sts->Rvs0InPwr.Lte18_S[0], 2);
		if (AmpPwrLimitAlarmCheck((INT8U *)&Sts->Rvs0InPwr.Lte18_S[0], (INT8U *)&Sts->Rssi_High_Lte18_S[0], Sts->IRoAlm.Rssi_High_Lte18_S, TRUE) == ALARM)		//Upper Lmt Alarm 
		{
			 memcpy((INT8U *)&Sts->A_Rssi_High_Lte18_S[0], (INT8U *)&Sts->Rvs0InPwr.Lte18_S[0], 2);
		}
		else memcpy((INT8U *)&Sts->N_Rssi_High_Lte18_S[0], (INT8U *)&Sts->Rvs0InPwr.Lte18_S[0], 2);
#endif /* NEVER */
		
		_0dot1dBToIntegerdotDecimal((INT8U *)&Ptr->Amp_TRxPathSts.Rx0AlcLvl, 	(INT8U *)&Sts->Rvs0InALCLvl.Lte18_S);
		_0dot1dBToIntegerdotDecimal((INT8U *)&Ptr->Amp_TRxPathSts.Rx0SDLvl, 	(INT8U *)&Sts->Rvs0SDLvl.Lte18_S);
		Sts->Rvs0Attn.Lte18_S				= Ptr->Amp_TRxPathSts.Rx0Attn;
		Sts->Rvs0OffsetAttn.Lte18_S			= Ptr->Amp_TRxPathSts.Rx0OffsetAttn;
		//Sts->Rvs0TempAttn.Lte18_S			= Ptr->Amp_TRxPathSts.RxTempAttn;			//2016-07-22 ODU
		Sts->AmpStsRvs0AlcAttn.Lte18_S		= Ptr->Amp_TRxPathSts.Rx0AlcAttn;
		Sts->RvsGainBalance_Lte18_S			= Ptr->Amp_TRxPathSts.Rx0GainBalance / 2;	//2016-11-09 Amp 0.5Step	;	//amp 1Step, GUI 1Step
		Sts->Rvs0InALCOnOff.Lte18_S			= Ptr->Amp_TRxPathSts.Rx0AlcOnOff;
		Sts->RvsGainBalanceOnOff.Lte18_S 	= Ptr->Amp_TRxPathSts.Rx0GainBalanceOnOff;	//Step

		memcpy((INT8U *)&Sts->AmpFeedBackPllFreq.Lte18_S, 	(INT8U *)&Ptr->Amp_TRxPathSts.Fb0PllFreq, 		4);
		memcpy((INT8U *)&Sts->AmpStsRx0PllFreq.Lte18_S, 	(INT8U *)&Ptr->Amp_TRxPathSts.Rx0PllFreq, 		4);
		memcpy((INT8U *)&Sts->AmpStsRx0DetVolt.Lte18_S, 	(INT8U *)&Ptr->Amp_TRxPathSts.Rx0PwrVoltage,	2);
		//CW
		Sts->CWOnOff_Lte18_S = Ptr->Amp_TRxPathSts.Cw0OnOff;
		memcpy((INT8U *)&Sts->CWFreq_Lte18_S, (INT8U *)&Ptr->Amp_TRxPathSts.Cw0PllFreq, 4);
#if 0
		fw_dbgf( D_PRO_CK, VT_RED "Siso [%d]\n" VT_END, (Ptr->Amp_TRxPathSts.CwPllFreq[0]<<24) |
														(Ptr->Amp_TRxPathSts.CwPllFreq[1]<<16) |
														(Ptr->Amp_TRxPathSts.CwPllFreq[2]<<8) |
														(Ptr->Amp_TRxPathSts.CwPllFreq[3]));		
#endif
		
		//

#ifdef NEVER
//		Sts->TempCompOnOff.Lte18_S 		= Ptr->Amp_TRxPathSts.TempCompOnOff;	//2016-07-22 ODU
		if (Sts->TempCompOnOff[PAU_LTE18_S_INX] != Ptr->Amp_TRxPathSts.TempCompOnOff)
		{
			g_PauCtrl[PAU_LTE18_S_INX].Amp_TRxPath.TempCompOnOff 	   = Sts->TempCompOnOff[PAU_LTE18_S_INX];
			g_PauCtrl[PAU_LTE18_S_INX].Amp_TRxPath.Flag.TempCompOnOff = SET;
		}
#endif /* NEVER */

		g_SysSts->AmpSts.PauSdOnOff[PAU_LTE18_S_INX] 	= Ptr->Amp_TRxPathSts.AutoSDOnOff;
		if (g_IRoSts->AutoSDOnOff != Ptr->Amp_TRxPathSts.AutoSDOnOff)
		{
			g_PauCtrl[PAU_LTE18_S_INX].Amp_TRxPath.AutoSDOnOff = g_IRoSts->AutoSDOnOff;
			g_PauCtrl[PAU_LTE18_S_INX].Amp_TRxPath.Flag.AutoSDOnOff = SET;
		}			
		Sts->AmpAttPairOnOff.Lte18_S					= Ptr->Amp_TRxPathSts.AttnPariOnOff;
		memcpy((INT8U *)&Sts->AmpDlState_Lte18_S[0], 	(INT8U *)&Ptr->Amp_TRxPathSts.AmpFwDlState[0], 2);

		g_SysSts->AmpSts.Pau1stAttnRecv[PAU_LTE18_S_INX] = TRUE;
		
		if(g_SysSts->AmpSts.PauComCheckCnt[PAU_LTE18_S_INX]++ > 2)
		{
			g_SysSts->AmpSts.TPLCheckFalg[PAU_LTE18_S_INX] = TRUE;
		}
	}

	else if ( (nPtr->Index == PAU_LTE18_M_INX) && (AmpUseFlagReturnFunc(PAU_LTE18_M_INX)) )
	{
		CheckFlag = TRUE;
		////////////////////// LTE1.8 MIMO ///////////////////////////////////////////////////////////////////////////////////////////////
		////////////////////////////////////////////////////////////////////////////
		// AMP Alarm
		////////////////////////////////////////////////////////////////////////////
		//Sts->IRoAlm.FwdAmpOnOff_Lte18_M 		= Ptr->Amp_Alarm.Bit.EnableStatus;
		if (g_SysSts->RvsDigPwrPayLoadOffFlagCnt[PAU_LTE18_M_INX] > 0) g_SysSts->RvsDigPwrPayLoadOffFlagCnt[PAU_LTE18_M_INX]--;		//2018-10-08 UDA
		//2018-10-08 UDA
		//2021-09-24 RssiPayLoadCtrlSts	
		if ((Pd_Dig_Alm_Check() == ALARM) ||	//( (Pd_Dig_Alm_Check() == ALARM) || (g_SysSts->AmpSts.RvsDigPwrPayLoadOffFlag[PAU_LTE18_M_INX] == TRUE) )
		    (g_SysSts->RvsDigPwrPayLoadOffFlagCnt[PAU_LTE18_M_INX] > 0) ||
	   	    (g_SysSts->RssiPayLoadCtrlSts[PAU_LTE18_M_INX] < RSSI_PAYLOAD_RECOVERY_WAIT_TIME) ||		    
		    (g_SysSts->AmpSts.AmdStandbyAmpEnter[PAU_LTE18_M_INX] == ENABLE) ||
		    (g_SysSts->AmpSts.MimoStandbyAmpEnter[PAU_LTE18_M_INX] == ENABLE) ||
		   (g_SysSts->AmpSts.CellSleepModeEnter[PAU_LTE18_M_INX] == ENABLE) )	//2020-06-05 2pncr		|| (g_SysSts->AmpSts.AsmSchModeEnterFlag[PAU_LTE18_M_INX] == TRUE) )				//2020-04-16 20pncr
		{
			//Sts->IRoAlm.FwdAmpOnOff_Lte18_M 		= Ptr->Amp_Alarm.Bit.EnableStatus;
			Sts->IRoAlm.FwdAmpOnOff_Lte18_M 		= ENABLE;	//2021-09-24
		}
		else
		{
			Sts->IRoAlm.FwdAmpOnOff_Lte18_M 		= Ptr->Amp_Alarm.Bit.EnableStatus;
		}		
		g_SysSts->AmpSts.PauRealAmpOnOff[PAU_LTE18_M_INX] = Ptr->Amp_Alarm.Bit.EnableStatus;
		Sts->IRoAlm.FwdAmpHighTempFail_Lte18_M	= Ptr->Amp_Alarm.Bit.HighTempAlarm;
		Sts->IRoAlm.FwdAmpDCFail_Lte18_M		= Ptr->Amp_Alarm.Bit.DCFailAlarm;
		Sts->IRoAlm.FwdAmpVSWRFail_Lte18_M		= Ptr->Amp_Alarm.Bit.VSWRAlarm;
		Sts->IRoAlm.FwdAmpOvrPwrFail_Lte18_M	= Ptr->Amp_Alarm.Bit.OverPwrAlarm;
		
		Sts->IRoAlm.FwdAmpDeviceFail_Lte18_M	= Ptr->Amp_Alarm.Bit.DeviceFail;

#if 0
		if (g_SysSts->AmpSts.DL_SW_Step_Lte18 == DL_SW_END)
		{
			Sts->IRoAlm.FwdAmpDeviceFail_Lte18_M	= ALARM;		
		}
		else
		{
			Sts->IRoAlm.FwdAmpDeviceFail_Lte18_M	= Ptr->Amp_Alarm.Bit.DeviceFail;
		}

		if (g_SysSts->AmpSts.CurrDeviceAlarm_Lte18 != Sts->IRoAlm.FwdAmpDeviceFail_Lte18_M)
		{
			g_SysSts->AmpSts.DL_SW_Cnt_Lte18 = 0;
			g_SysSts->AmpSts.CurrDeviceAlarm_Lte18 = Sts->IRoAlm.FwdAmpDeviceFail_Lte18_M;
		}
		else
		{
			if (Sts->IRoAlm.FwdAmpDeviceFail_Lte18_M == ALARM)
			{
				if (g_SysSts->AmpSts.DL_SW_Cnt_Lte18++ > 3)
				{
					g_SysSts->AmpSts.DL_SW_Cnt_Lte18 = 4;
				}
			}
		}
#endif

		//Agent_Lock();
		if ((g_SysSts->AmpSts.BattExtModeStep != BATT_AC_ALM_CHECK) || (g_SysSts->AmpSts.MimoStandbyModeLte18Step >= MIMO_STANDBY_MODE_ON_LEVEL_CHECK)  || (g_SysSts->AmpSts.AmdStandbyModeStep != AMP_STANDBY_MODE_INIT_CHECK) || (Get_CellSleepModeStep(PAU_LTE18_M_INX) == TRUE) ) //2020-06-05 20pncr		//2020-04-16 20pncr)	//2020-04-16 20pncr		//Alarm Mask 泥섎━.
		{
			if ((g_SysSts->AmpSts.BattExtAmpOnOffBp[PAU_LTE18_M_INX] == ENABLE ) || (g_SysSts->AmpSts.AmdStandbyAmpOnOffBp[PAU_LTE18_M_INX] == ENABLE))		//2014-02-09
			{
				Sts->IRoAlm.FwdAmpOnOff_Lte18_M = ENABLE;
				
				if ((Ptr->Amp_Alarm.Bit.EnableStatus == ENABLE) && (g_SysSts->AmpSts.AmdStandbyAmpOnOffBp[PAU_LTE18_M_INX] == ENABLE) && (Get_AmpStandbyModeStep() != AMP_STANDBY_MODE_INIT_CHECK) && (Get_CellSleepModeStep(PAU_LTE18_M_INX) == FALSE))	//2020-06-05 20pncr				//2020-04-16 20pncr		(g_SysSts->AmpSts.AmdStandbyModeStep != AMP_STANDBY_MODE_INIT_CHECK))
				{
					g_SysSts->AmpSts.currAmpStandbyModePath.PAU_LTE18_M = ~Sts->AmpStandbyModePath.PAU_LTE18_M;
				}
			}
			else
			{
				if(Sts->IRoAlm.FwdAmpOnOff_Lte18_M) // Off
				{
					if(Sts->FwdAmpOnOff_Lte18_M == DISABLE)
					{
						Sts->FwdAmpOffCase_Lte18_M = PauUsrOff; // __USER
					}
					else
					{
						if ((Sts->PauSwSts.Lte18_M != ENABLE) && (g_SysSts->PsuSts.FirstReciveFlag == TRUE))
						{
							Sts->FwdAmpOffCase_Lte18_M	= PauSubPwrSw;
						}
						else
						{
							 	 if (g_SysSts->AmpSts.CellSleepModeEnter[PAU_LTE18_M_INX] == ENABLE)	Sts->FwdAmpOffCase_Lte18_M = PauCellSleepMode;	//2020-06-05 20pncr		//2020-04-16 20pncr
							else if (g_SysSts->SDSts.SdStep_DigBD == _ShutDown) Sts->FwdAmpOffCase_Lte18_M = PauDigitalBoard; 
							else if (g_SysSts->SDSts.SdStep_PD    == _ShutDown)	Sts->FwdAmpOffCase_Lte18_M = PauPdFail; 
							else if ( ((g_SysSts->AmpSts.PauAutoOffMode[PAU_AUTO_INDEX_LTE18].MimoOffFlag == TRUE) && 
							           (g_SysSts->AmpSts.PauAutoOffMode[PAU_AUTO_INDEX_LTE18].MimoOffStsFlag == TRUE) ) )
							{
							          											Sts->FwdAmpOffCase_Lte18_M = PauDevAutoShutDn; 	
							}
							else if (Get_DeviceFailAlarm_SD(PAU_LTE18_M_INX) == TRUE) Sts->FwdAmpOffCase_Lte18_M = PauDevAutoShutDn;		//2017-03-08
							else if (Get_LocalAlarm_SD(PAU_LTE18_M_INX) == TRUE) Sts->FwdAmpOffCase_Lte18_M = PauPllUnlock;		//2017-01-24 tnl							          											
							else												Sts->FwdAmpOffCase_Lte18_M = RetOffCause(Ptr->Amp_Alarm.Bit.DisableCause);
						}
					}				
				}
				//else Sts->AmpOffCase_Lte18_M	= RetOffCause(Ptr->Amp_Alarm2.Bit.DisableCause);
			}

		}
		else
		{
			if(Sts->IRoAlm.FwdAmpOnOff_Lte18_M) // Off
			{
				if(Sts->FwdAmpOnOff_Lte18_M == DISABLE)
				{
					Sts->FwdAmpOffCase_Lte18_M = PauUsrOff; // __USER
				}
				else
				{
					if ((Sts->PauSwSts.Lte18_M != ENABLE) && (g_SysSts->PsuSts.FirstReciveFlag == TRUE))
					{
						Sts->FwdAmpOffCase_Lte18_M	= PauSubPwrSw;
					}
					else
					{
						 	 if (g_SysSts->AmpSts.CellSleepModeEnter[PAU_LTE18_M_INX] == ENABLE)	Sts->FwdAmpOffCase_Lte18_M = PauCellSleepMode;	//2020-06-05 20pncr		//2020-04-16 20pncr
						else if (g_SysSts->SDSts.SdStep_DigBD == _ShutDown) Sts->FwdAmpOffCase_Lte18_M = PauDigitalBoard; 
						else if (g_SysSts->SDSts.SdStep_PD    == _ShutDown)	Sts->FwdAmpOffCase_Lte18_M = PauPdFail; 
						else if ( ((g_SysSts->AmpSts.PauAutoOffMode[PAU_AUTO_INDEX_LTE18].MimoOffFlag == TRUE) && 
						           (g_SysSts->AmpSts.PauAutoOffMode[PAU_AUTO_INDEX_LTE18].MimoOffStsFlag == TRUE) ) )
						{
						          											Sts->FwdAmpOffCase_Lte18_M = PauDevAutoShutDn; 	
						}
						else if (Get_DeviceFailAlarm_SD(PAU_LTE18_M_INX) == TRUE) Sts->FwdAmpOffCase_Lte18_M = PauDevAutoShutDn;		//2017-03-08
						else if (Get_LocalAlarm_SD(PAU_LTE18_M_INX) == TRUE) Sts->FwdAmpOffCase_Lte18_M = PauPllUnlock;		//2017-01-24 tnl							          											
						else 						   						Sts->FwdAmpOffCase_Lte18_M = RetOffCause(Ptr->Amp_Alarm.Bit.DisableCause);
					}
				}
			}
			//else Sts->AmpOffCase_Lte18_M	= RetOffCause(Ptr->Amp_Alarm2.Bit.DisableCause);
		}

		//Agent_Unlock();	

#if 1	//2016-07-11
		if ((g_SysSts->AmpSts.BattExtModeStep == BATT_AC_ALM_CHECK) && (g_SysSts->AmpSts.MimoStandbyModeLte18Step == MIMO_STANDBY_MODE_INIT_CHECK) && (g_SysSts->AmpSts.AmdStandbyModeStep == AMP_STANDBY_MODE_INIT_CHECK))
		{
			if ((Sts->FwdAmpOffCase_Lte18_M == PauUsrOff) && (Sts->IRoAlm.FwdAmpOnOff_Lte18_M == DISABLE) && (g_AmpPtr[PAU_LTE18_M_INX].InitSetFlag == TRUE))
			{
				if (Sts->IRoAlm.FwdAmpOnOff_Lte18_M != Sts->FwdAmpOnOff_Lte18_M)
				{
					if (g_SysSts->AmpSts.AmpDiffStsChkCnt[PAU_LTE18_M_INX]++ > 17)			//300mSec * 17 = About 5.1Sec 
					{
						g_PauCtrl[PAU_LTE18_M_INX].Amp_Ctrl.FwdAmpOnOff = Sts->FwdAmpOnOff_Lte18_M;
						g_PauCtrl[PAU_LTE18_M_INX].Amp_Ctrl.Flag.FwdAmpOnOff = SET;
						g_SysSts->AmpSts.AmpDiffStsChkCnt[PAU_LTE18_M_INX] = 0;
					}
				}
				else
				{
					g_SysSts->AmpSts.AmpDiffStsChkCnt[PAU_LTE18_M_INX] = 0;
				}
			}
		}
#endif /* NEVER */


		////////////////////////////////////////////////////////////////////////////////
		// AMP Status
		////////////////////////////////////////////////////////////////////////////////
		// Forward Power
		FwdOutPwrCheck((INT8U *)&Ptr->Amp_Sts.AmpFwdPwr[0], (INT8U *)&Sts->FwdPwr_Lte18_M[0], g_SysSts->AmpSts.PauRealAmpOnOff[PAU_LTE18_M_INX]);//Sts->IRoAlm.FwdAmpOnOff_Lte18_M);

		if (AmpPwrLimitAlarmCheck((INT8U *)&Sts->FwdPwr_Lte18_M[0], (INT8U *)&Sts->FwdOutUpperLmt_Lte18_M[0], Sts->IRoAlm.FwdOutUpperLmt_Lte18_M, TRUE) == ALARM)		//Upper Lmt Alarm 
		{
			 memcpy((INT8U *)&Sts->A_FwdOutUpperLmt[PAU_LTE18_M_INX][0], (INT8U *)&Sts->FwdPwr_Lte18_M[0], 2);	//2021-09-24
		}
		else memcpy((INT8U *)&Sts->N_FwdOutUpperLmt[PAU_LTE18_M_INX][0], (INT8U *)&Sts->FwdPwr_Lte18_M[0], 2);	//2021-09-24

		if (AmpPwrLimitAlarmCheck((INT8U *)&Sts->FwdPwr_Lte18_M[0], (INT8U *)&Sts->FwdOutLowerLmt_Lte18_M[0], Sts->IRoAlm.FwdOutLowerLmt_Lte18_M, FALSE) == ALARM)		//Lower Lmt Alarm 
		{
			 memcpy((INT8U *)&Sts->A_FwdOutLowerLmt[PAU_LTE18_M_INX][0], (INT8U *)&Sts->FwdPwr_Lte18_M[0], 2);	//2021-09-24
		}
		else memcpy((INT8U *)&Sts->N_FwdOutLowerLmt[PAU_LTE18_M_INX][0], (INT8U *)&Sts->FwdPwr_Lte18_M[0], 2);	//2021-09-24

		FwdOutCalPwrCheck(PAU_LTE18_M_INX);	//Forward Out Calculation Power
		// Temp
		AmpTempCheck((INT8U *)&Ptr->Amp_Sts.Temp[0], PAU_LTE18_M_INX);
		// Retrun Loss
		_0dot1dBToIntegerdotDecimal((INT8U *)&Ptr->Amp_Sts.ReturnLoss, (INT8U *)&Sts->AmpStsRetrunLoss.Lte18_M);
		// Capacity
		Sts->FwdAmpCapability_Lte18_M = ((Ptr->Amp_Sts.Capacity[0] << 8) | Ptr->Amp_Sts.Capacity[1]) / 10;
		// Dc Voltage
		memcpy((INT8U *)&Sts->AmpDcVolt.Lte18_M, 			(INT8U *)&Ptr->Amp_Sts.DcVolt, 2);
		// Vswr	
		memcpy((INT8U *)&Sts->FwdAmpVSWRFail_Lte18_M[0], 			(INT8U *)&Ptr->Amp_Sts.Vswr, 2);

		///////////////////////////////////////////////////////////////////////////////
		// 	Threshold Information
		///////////////////////////////////////////////////////////////////////////////
		_0dot1dBToIntegerdotDecimal((INT8U *)&Ptr->Amp_Threshold.OverTempLmt, 			(INT8U *)&Sts->AmpThresholdOverTempLmt.Lte18_M);
		_0dot1dBToIntegerdotDecimal((INT8U *)&Ptr->Amp_Threshold.OverTempRecoveryLmt, 	(INT8U *)&Sts->AmpThresholdOverTempRecovery.Lte18_M);
		_0dot1dBToIntegerdotDecimal((INT8U *)&Ptr->Amp_Threshold.OverPowerLmt, 			(INT8U *)&Sts->AmpThresholdOverPwrLmt.Lte18_M);
		_0dot1dBToIntegerdotDecimal((INT8U *)&Ptr->Amp_Threshold.ReturnLossLmt, 		(INT8U *)&Sts->AmpThresholdReturnLossLmt.Lte18_M);
		_0dot1dBToIntegerdotDecimal((INT8U *)&Ptr->Amp_Threshold.ReturnLossRecoveryLmt, (INT8U *)&Sts->AmpThresholdReturnLossRecovery.Lte18_M);
		////////////////////////////////////////////////////////////////////////////
		// 	Offset Information
		////////////////////////////////////////////////////////////////////////////
		Sts->FwdPwrOffset.Lte18_M = Ptr->Amp_Offset.FwdPwrOffset[1];
	 	Sts->AmpFeedBackPwrOffset.Lte18_M 	= Ptr->Amp_Offset.FeedBack0Offset[1];
		Sts->Rvs0InPwrOffset.Lte18_M	 	= RxPwrOffsetCheck((INT8U *)&Ptr->Amp_Offset.Rx0InPwrOffset[0]);
		Sts->Rvs0OutPwrOffset.Lte18_M	 	= RxPwrOffsetCheck((INT8U *)&Ptr->Amp_Offset.Rx0OutPwrOffset[0]);
		memcpy((INT8U *)&Sts->AmpFwdDelayOffset.Lte18_M,  (INT8U *)&Ptr->Amp_Offset.Tx0DelayOffset, 2);
		memcpy((INT8U *)&Sts->AmpRvs0DelayOffset.Lte18_M, (INT8U *)&Ptr->Amp_Offset.Rx0DelayOffset, 2);
		////////////////////////////////////////////////////////////////////////
		// 	TRx Path  Alarm
		////////////////////////////////////////////////////////////////////////
//2016-11-08		if ( (g_SysSts->AmpSts.AmdStandbyModeStep != AMP_STANDBY_MODE_INIT_CHECK) && 
//2016-11-08		     (g_SysSts->AmpSts.AmdStandbyAmpEnter[PAU_LTE18_M_INX] == ENABLE) )
//2016-11-08		{		
//2016-11-08			Sts->IRoAlm.DrvRvsAmpOnOff_Lte18_M = ENABLE;	//g_SysSts->AmpSts.AmpStandbyModeRvsAmpBpVal[PAU_LTE18_M_INX];
//2016-11-08		}
//2016-11-08		else
//2016-11-08		{
//2025 pncr 25-12-03			Sts->IRoAlm.DrvRvsAmpOnOff_Lte18_M = Ptr->Amp_TRxPathAlm.Bit.Rx0PathEn;		//Alarm
//2016-11-08		}	

		//2025 pncr 25-12-03
		if ((g_SysSts->AmpSts.AmdStandbyAmpEnter[PAU_LTE18_M_INX] == ENABLE) ||
		    (g_SysSts->AmpSts.MimoStandbyAmpEnter[PAU_LTE18_M_INX] == ENABLE) ||
		    (g_SysSts->AmpSts.CellSleepModeEnter[PAU_LTE18_M_INX] == ENABLE) )	
		{
			Sts->IRoAlm.DrvRvsAmpOnOff_Lte18_M = ENABLE;	//
		}	
		else
		{
			Sts->IRoAlm.DrvRvsAmpOnOff_Lte18_M = Ptr->Amp_TRxPathAlm.Bit.Rx0PathEn;		//Alarm
		}
		//
		Sts->DrvRvsAmpOnOff_Lte18_M 		= Ptr->Amp_TRxPathAlm.Bit.Rx0PathEn;		//Rx Amp On/Off Status

		if (Ptr->Amp_TRxPathAlm.Bit.Fb0PllAlm || Ptr->Amp_TRxPathAlm.Bit.Rx0PllAlm) 	Sts->IRoAlm.LocalFail_Lte18_M = ALARM;
		else 																			Sts->IRoAlm.LocalFail_Lte18_M = NORMAL;

//		Sts->IRoAlm.FwdAmpFail_Lte18_M = Ptr->Amp_TRxPathAlm.Bit.TxDeviceAlm;
		Sts->IRoAlm.RvsAmpFail_Lte18_M = Ptr->Amp_TRxPathAlm.Bit.Rx0DeviceAlm;
		Sts->IRoAlm.RvsOverIn_Lte18_M 	= Ptr->Amp_TRxPathAlm.Bit.Rx0OverInAlm;
		////////////////////////////////////////////////////////////////////////
		// 	TRx Path Status
		////////////////////////////////////////////////////////////////////////
		//TX
		InitAttBackupCtrl(PAU_LTE18_M_INX, Ptr->Amp_TRxPathSts.Tx0Attn);		//2018-11-05 WaveAmp issue Att

		if ( (g_SysSts->AmpSts.TplAttCtrlSetFlag[PAU_LTE18_M_INX] == TRUE) && 		//2020-04-16 20pncr		
			 (Ptr->Amp_TRxPathSts.Tx0TplAttn != g_PauCtrl[PAU_LTE18_M_INX].Amp_TRxPath.Tx0TplAttn) )
		{
			g_SysSts->AmpSts.CurTplAttn[PAU_LTE18_M_INX] = 0xFF;		//Re Control
		}			
		Sts->FwdOutAttn_Lte18_M 			= Ptr->Amp_TRxPathSts.Tx0Attn;
		Sts->FwdOutVariAttn_Lte18_M 		= Ptr->Amp_TRxPathSts.Tx0TplAttn;
		Sts->AmpStsTx0TplAttn.Lte18_M 		= Ptr->Amp_TRxPathSts.Tx0TplAttn;
		Sts->AmpFwdOffsetAttn.Lte18_M		= Ptr->Amp_TRxPathSts.Tx0OffsetAttn;
//		Sts->FwdTempAttn.Lte18_M			= Ptr->Amp_TRxPathSts.TxTempAttn;			//2016-07-22 check?	ODU
		//FeedBack
		Sts->AmpFeedBackAtt.Lte18_M 		= Ptr->Amp_TRxPathSts.Fb0Attn;
		Sts->AmpFeedBackTempAtt.Lte18_M 	= Ptr->Amp_TRxPathSts.Fb0TempAttn;
		Sts->AmpFeedBackAttOffset.Lte18_M 	= Ptr->Amp_TRxPathSts.Fb0OffsetAttn;
		memcpy((INT8U *)&Sts->AmpFeedBackPwr.Lte18_M[0], (INT8U *)&Ptr->Amp_TRxPathSts.Fb0Pwr[0], 2);
		//Tx0 Pll Freq x
		//Rx0
		_0dot1dBToIntegerdotDecimal((INT8U *)&Ptr->Amp_TRxPathSts.Rx0OutPwr, 	(INT8U *)&Sts->Rvs0OutPwr.Lte18_M);
		_0dot1dBToIntegerdotDecimal((INT8U *)&Ptr->Amp_TRxPathSts.Rx0InPwr, 	(INT8U *)&Sts->Rvs0InPwr.Lte18_M);
#if 0	//2021-09-24:11-25		//2021-09-24
		// Rssi
		memcpy((INT8U *)&Sts->Rssi_Lte18_M[0], (INT8U *)&Sts->Rvs0InPwr.Lte18_M[0], 2);
		if (AmpPwrLimitAlarmCheck((INT8U *)&Sts->Rvs0InPwr.Lte18_M[0], (INT8U *)&Sts->Rssi_High_Lte18_M[0], Sts->IRoAlm.Rssi_High_Lte18_M, TRUE) == ALARM)		//Upper Lmt Alarm 
		{
			 memcpy((INT8U *)&Sts->A_Rssi_High_Lte18_M[0], (INT8U *)&Sts->Rvs0InPwr.Lte18_M[0], 2);
		}
		else memcpy((INT8U *)&Sts->N_Rssi_High_Lte18_M[0], (INT8U *)&Sts->Rvs0InPwr.Lte18_M[0], 2);
#endif /* NEVER */
		
		_0dot1dBToIntegerdotDecimal((INT8U *)&Ptr->Amp_TRxPathSts.Rx0AlcLvl, 	(INT8U *)&Sts->Rvs0InALCLvl.Lte18_M);
		_0dot1dBToIntegerdotDecimal((INT8U *)&Ptr->Amp_TRxPathSts.Rx0SDLvl, 	(INT8U *)&Sts->Rvs0SDLvl.Lte18_M);
		Sts->Rvs0Attn.Lte18_M				= Ptr->Amp_TRxPathSts.Rx0Attn;
		Sts->Rvs0OffsetAttn.Lte18_M			= Ptr->Amp_TRxPathSts.Rx0OffsetAttn;
		//Sts->Rvs0TempAttn.Lte18_M			= Ptr->Amp_TRxPathSts.RxTempAttn;			//2016-07-22 ODU
		Sts->AmpStsRvs0AlcAttn.Lte18_M		= Ptr->Amp_TRxPathSts.Rx0AlcAttn;
		Sts->RvsGainBalance_Lte18_M			= Ptr->Amp_TRxPathSts.Rx0GainBalance / 2;	//2016-11-09 Amp 0.5Step	;	//amp 1Step, GUI 1Step
		Sts->Rvs0InALCOnOff.Lte18_M			= Ptr->Amp_TRxPathSts.Rx0AlcOnOff;
		Sts->RvsGainBalanceOnOff.Lte18_M 	= Ptr->Amp_TRxPathSts.Rx0GainBalanceOnOff;	//Step

		memcpy((INT8U *)&Sts->AmpFeedBackPllFreq.Lte18_M, 	(INT8U *)&Ptr->Amp_TRxPathSts.Fb0PllFreq, 4);
		memcpy((INT8U *)&Sts->AmpStsRx0PllFreq.Lte18_M, 	(INT8U *)&Ptr->Amp_TRxPathSts.Rx0PllFreq, 4);
		memcpy((INT8U *)&Sts->AmpStsRx0DetVolt.Lte18_M, 	(INT8U *)&Ptr->Amp_TRxPathSts.Rx0PwrVoltage, 2);
		//CW
		Sts->CWOnOff_Lte18_M = Ptr->Amp_TRxPathSts.Cw0OnOff;
		memcpy((INT8U *)&Sts->CWFreq_Lte18_M, (INT8U *)&Ptr->Amp_TRxPathSts.Cw0PllFreq, 4);
#if 0
		fw_dbgf( D_PRO_CK, VT_BLUE "Mimo [%d]\n" VT_END, (Ptr->Amp_TRxPathSts.CwPllFreq[0]<<24) |
														(Ptr->Amp_TRxPathSts.CwPllFreq[1]<<16) |
														(Ptr->Amp_TRxPathSts.CwPllFreq[2]<<8) |
														(Ptr->Amp_TRxPathSts.CwPllFreq[3]));	
#endif
#ifdef NEVER
//		Sts->TempCompOnOff.Lte18_M 		= Ptr->Amp_TRxPathSts.TempCompOnOff;	//2016-07-22 ODU
		if (Sts->TempCompOnOff[PAU_LTE18_M_INX] != Ptr->Amp_TRxPathSts.TempCompOnOff)
		{
			g_PauCtrl[PAU_LTE18_M_INX].Amp_TRxPath.TempCompOnOff 	   = Sts->TempCompOnOff[PAU_LTE18_M_INX];
			g_PauCtrl[PAU_LTE18_M_INX].Amp_TRxPath.Flag.TempCompOnOff = SET;
		}
#endif /* NEVER */

		g_SysSts->AmpSts.PauSdOnOff[PAU_LTE18_M_INX] = Ptr->Amp_TRxPathSts.AutoSDOnOff;
		if (g_IRoSts->AutoSDOnOff != Ptr->Amp_TRxPathSts.AutoSDOnOff)
		{
			g_PauCtrl[PAU_LTE18_M_INX].Amp_TRxPath.AutoSDOnOff = g_IRoSts->AutoSDOnOff;
			g_PauCtrl[PAU_LTE18_M_INX].Amp_TRxPath.Flag.AutoSDOnOff = SET;
		}			
		Sts->AmpAttPairOnOff.Lte18_M		= Ptr->Amp_TRxPathSts.AttnPariOnOff;
		memcpy((INT8U *)&Sts->AmpDlState_Lte18_M[0], 	(INT8U *)&Ptr->Amp_TRxPathSts.AmpFwDlState[0], 2);

		g_SysSts->AmpSts.Pau1stAttnRecv[PAU_LTE18_M_INX] = TRUE;
		
		if(g_SysSts->AmpSts.PauComCheckCnt[PAU_LTE18_M_INX]++ > 2)
		{
			g_SysSts->AmpSts.TPLCheckFalg[PAU_LTE18_M_INX] = TRUE;
		}

	}
	////////////////////// LTE2.6 SISO ///////////////////////////////////////////////////////////////////////////////////////////////
	else if ((nPtr->Index == PAU_LTE26_S_INX) && (AmpUseFlagReturnFunc(PAU_LTE26_S_INX)))
	{
		CheckFlag = TRUE;
		////////////////////////////////////////////////////////////////////////////
		// AMP Alarm
		////////////////////////////////////////////////////////////////////////////
		//Sts->IRoAlm.FwdAmpOnOff_Lte26_S 		= Ptr->Amp_Alarm.Bit.EnableStatus;
		if (g_SysSts->RvsDigPwrPayLoadOffFlagCnt[PAU_LTE26_S_INX] > 0) g_SysSts->RvsDigPwrPayLoadOffFlagCnt[PAU_LTE26_S_INX]--;		//2018-10-08 UDA
		//2018-10-08 UDA

		//2021-09-24
		if (g_IRoSts->BandSelect_Lte26 == LTE26_BANDSEL_20M_10M)
		{
			if ( (g_SysSts->RssiPayLoadCtrlSts[PAU_LTE26_S_INX] < RSSI_PAYLOAD_RECOVERY_WAIT_TIME) && 
			     (g_SysSts->RssiPayLoadCtrlSts[PAU_LTE26_10M_S_PATH_INX] < RSSI_PAYLOAD_RECOVERY_WAIT_TIME) )
			     RssiPayloaOff = ALARM;
			else
			     RssiPayloaOff = NORMAL;					
		}
		else if (g_IRoSts->BandSelect_Lte26 == LTE26_BANDSEL_20M)
		{
			if (g_SysSts->RssiPayLoadCtrlSts[PAU_LTE26_S_INX] < RSSI_PAYLOAD_RECOVERY_WAIT_TIME) RssiPayloaOff = ALARM;
			else																				 RssiPayloaOff = NORMAL;					
		}
		else if (g_IRoSts->BandSelect_Lte26 == LTE26_BANDSEL_10M)
		{	
			if (g_SysSts->RssiPayLoadCtrlSts[PAU_LTE26_10M_S_PATH_INX] < RSSI_PAYLOAD_RECOVERY_WAIT_TIME) RssiPayloaOff = ALARM;
			else																						  RssiPayloaOff = NORMAL;					
		}			
		//2021-09-24 RssiPayLoadCtrlSts	
		if ((Pd_Dig_Alm_Check() == ALARM) ||	//( (Pd_Dig_Alm_Check() == ALARM) || (g_SysSts->AmpSts.RvsDigPwrPayLoadOffFlag[PAU_LTE26_S_INX] == TRUE) )
		    (g_SysSts->RvsDigPwrPayLoadOffFlagCnt[PAU_LTE26_S_INX] > 0) ||
	   	    (RssiPayloaOff == ALARM )||		    
		    (g_SysSts->AmpSts.AmdStandbyAmpEnter[PAU_LTE26_S_INX] == ENABLE) ||
		    (g_SysSts->AmpSts.MimoStandbyAmpEnter[PAU_LTE26_S_INX] == ENABLE) ||
		    (g_SysSts->AmpSts.CellSleepModeEnter[PAU_LTE26_S_INX] == ENABLE) )	//2020-06-05 2pncr		|| (g_SysSts->AmpSts.AsmSchModeEnterFlag[PAU_LTE26_S_INX] == TRUE) )				//2020-04-16 20pncr
		{
			//Sts->IRoAlm.FwdAmpOnOff_Lte26_S 		= Ptr->Amp_Alarm.Bit.EnableStatus;
			Sts->IRoAlm.FwdAmpOnOff_Lte26_S 		= ENABLE;	//2021-09-24
		}
		else
		{
			Sts->IRoAlm.FwdAmpOnOff_Lte26_S 		= Ptr->Amp_Alarm.Bit.EnableStatus;
		}
		
		g_SysSts->AmpSts.PauRealAmpOnOff[PAU_LTE26_S_INX] = Ptr->Amp_Alarm.Bit.EnableStatus;
		Sts->IRoAlm.FwdAmpHighTempFail_Lte26_S	= Ptr->Amp_Alarm.Bit.HighTempAlarm;
		Sts->IRoAlm.FwdAmpDCFail_Lte26_S		= Ptr->Amp_Alarm.Bit.DCFailAlarm;
		Sts->IRoAlm.FwdAmpVSWRFail_Lte26_S		= Ptr->Amp_Alarm.Bit.VSWRAlarm;
		
		Sts->IRoAlm.FwdAmpOvrPwrFail_Lte26_S	= Ptr->Amp_Alarm.Bit.OverPwrAlarm;

#if 0
		if (g_SysSts->AmpSts.DL_SW_Step_Lte26 == DL_SW_END)
		{
			Sts->IRoAlm.FwdAmpDeviceFail_Lte26_S	= ALARM;		
		}
		else
		{
			Sts->IRoAlm.FwdAmpDeviceFail_Lte26_S	= Ptr->Amp_Alarm.Bit.DeviceFail;
		}

		if (g_SysSts->AmpSts.CurrDeviceAlarm_Lte26 != Sts->IRoAlm.FwdAmpDeviceFail_Lte26_S)
		{
			g_SysSts->AmpSts.DL_SW_Cnt_Lte26 = 0;
			g_SysSts->AmpSts.CurrDeviceAlarm_Lte26 = Sts->IRoAlm.FwdAmpDeviceFail_Lte26_S;
		}
		else
		{
			if (Sts->IRoAlm.FwdAmpDeviceFail_Lte26_S == ALARM)
			{
				if (g_SysSts->AmpSts.DL_SW_Cnt_Lte26++ > 3)
				{
					g_SysSts->AmpSts.DL_SW_Cnt_Lte26 = 4;
				}
			}
		}
#endif

		Sts->IRoAlm.FwdAmpDeviceFail_Lte26_S	= Ptr->Amp_Alarm.Bit.DeviceFail;

		if (g_SysSts->AmpSts.CurrDeviceAlarm_Lte26 != Sts->IRoAlm.FwdAmpDeviceFail_Lte26_S)
		{
			g_SysSts->AmpSts.DL_SW_Cnt_Lte26 = 0;
			g_SysSts->AmpSts.CurrDeviceAlarm_Lte26 = Sts->IRoAlm.FwdAmpDeviceFail_Lte26_S;
		}

		if (Sts->IRoAlm.FwdAmpDeviceFail_Lte26_S == ALARM)
		{
			if (g_SysSts->AmpSts.DL_SW_Cnt_Lte26++ > 3)
			{
				g_SysSts->AmpSts.DL_SW_Cnt_Lte26 = 4;
			}
		}

		//Agent_Lock();
		if ((g_SysSts->AmpSts.BattExtModeStep != BATT_AC_ALM_CHECK) || (g_SysSts->AmpSts.AmdStandbyModeStep != AMP_STANDBY_MODE_INIT_CHECK) || (Get_CellSleepModeStep(PAU_LTE26_S_INX) == TRUE) ) //2020-06-05 20pncr		//2020-04-16 20pncr)	//2020-04-16 20pncr	)	//2020-04-16 20pncr		//Alarm Mask 泥섎━.
		{
			if ((g_SysSts->AmpSts.BattExtAmpOnOffBp[PAU_LTE26_S_INX] == ENABLE ) || (g_SysSts->AmpSts.AmdStandbyAmpOnOffBp[PAU_LTE26_S_INX] == ENABLE))		//2014-02-09
			{
				Sts->IRoAlm.FwdAmpOnOff_Lte26_S = ENABLE;
				
				if ((Ptr->Amp_Alarm.Bit.EnableStatus == ENABLE) && (g_SysSts->AmpSts.AmdStandbyAmpOnOffBp[PAU_LTE26_S_INX] == ENABLE) && (Get_AmpStandbyModeStep() != AMP_STANDBY_MODE_INIT_CHECK) && (Get_CellSleepModeStep(PAU_LTE26_S_INX) == FALSE))	//2020-06-05 20pncr				//2020-04-16 20pncr		(g_SysSts->AmpSts.AmdStandbyModeStep != AMP_STANDBY_MODE_INIT_CHECK))
				{
					g_SysSts->AmpSts.currAmpStandbyModePath.PAU_LTE26_S = ~Sts->AmpStandbyModePath.PAU_LTE26_S;
				}
			}
			else
			{
				if(Sts->IRoAlm.FwdAmpOnOff_Lte26_S) // Off
				{
					if(Sts->FwdAmpOnOff_Lte26_S == DISABLE)
					{
						Sts->FwdAmpOffCase_Lte26_S = PauUsrOff; // __USER
					}
					else
					{
						
						if ((Sts->PauSwSts.Lte26_S != ENABLE) && (g_SysSts->PsuSts.FirstReciveFlag == TRUE))
						{
							Sts->FwdAmpOffCase_Lte26_S	= PauSubPwrSw;
						}
						else
						{
							 	 if (g_SysSts->AmpSts.CellSleepModeEnter[PAU_LTE26_S_INX] == ENABLE)	Sts->FwdAmpOffCase_Lte26_S = PauCellSleepMode;	//2020-06-05 20pncr		//2020-04-16 20pncr
							else if (g_SysSts->SDSts.SdStep_DigBD == _ShutDown) Sts->FwdAmpOffCase_Lte26_S = PauDigitalBoard; 
							else if (g_SysSts->SDSts.SdStep_PD    == _ShutDown)	Sts->FwdAmpOffCase_Lte26_S = PauPdFail; 
							else if ( ((g_SysSts->AmpSts.PauAutoOffMode[PAU_AUTO_INDEX_LTE26].SisoOffFlag == TRUE) && 
							           (g_SysSts->AmpSts.PauAutoOffMode[PAU_AUTO_INDEX_LTE26].SisoOffStsFlag == TRUE) ) )
							{
							          											Sts->FwdAmpOffCase_Lte26_S = PauDevAutoShutDn; 
							}
							else if (Get_DeviceFailAlarm_SD(PAU_LTE26_S_INX) == TRUE) Sts->FwdAmpOffCase_Lte26_S = PauDevAutoShutDn;		//2017-03-08
							else if (Get_LocalAlarm_SD(PAU_LTE26_S_INX) == TRUE) Sts->FwdAmpOffCase_Lte26_S = PauPllUnlock;		//2017-01-24 tnl
							else												Sts->FwdAmpOffCase_Lte26_S = RetOffCause(Ptr->Amp_Alarm.Bit.DisableCause);
						}
					}				
				}
				//else Sts->AmpOffCase_Lte26_S	= RetOffCause(Ptr->Amp_Alarm2.Bit.DisableCause);
			}

		}
		else
		{
			if(Sts->IRoAlm.FwdAmpOnOff_Lte26_S) // Off
			{
				if(Sts->FwdAmpOnOff_Lte26_S == DISABLE)
				{
					Sts->FwdAmpOffCase_Lte26_S = PauUsrOff; // __USER
				}
				else
				{
					if ((Sts->PauSwSts.Lte26_S != ENABLE) && (g_SysSts->PsuSts.FirstReciveFlag == TRUE))
					{
						Sts->FwdAmpOffCase_Lte26_S	= PauSubPwrSw;
					}
					else
					{
							 if (g_SysSts->AmpSts.CellSleepModeEnter[PAU_LTE26_S_INX] == ENABLE)	Sts->FwdAmpOffCase_Lte26_S = PauCellSleepMode;	//2020-06-05 20pncr		//2020-04-16 20pncr
						else if (g_SysSts->SDSts.SdStep_DigBD == _ShutDown) Sts->FwdAmpOffCase_Lte26_S = PauDigitalBoard; 
						else if (g_SysSts->SDSts.SdStep_PD    == _ShutDown)	Sts->FwdAmpOffCase_Lte26_S = PauPdFail; 
						else if ( ((g_SysSts->AmpSts.PauAutoOffMode[PAU_AUTO_INDEX_LTE26].SisoOffFlag == TRUE) && 
						           (g_SysSts->AmpSts.PauAutoOffMode[PAU_AUTO_INDEX_LTE26].SisoOffStsFlag == TRUE) ) )//|| 
						{
						          											Sts->FwdAmpOffCase_Lte26_S = PauDevAutoShutDn; 
						}
						else if (Get_DeviceFailAlarm_SD(PAU_LTE26_S_INX) == TRUE) Sts->FwdAmpOffCase_Lte26_S = PauDevAutoShutDn;		//2017-03-08
						else if (Get_LocalAlarm_SD(PAU_LTE26_S_INX) == TRUE) Sts->FwdAmpOffCase_Lte26_S = PauPllUnlock;		//2017-01-24 tnl
						else 						   						Sts->FwdAmpOffCase_Lte26_S = RetOffCause(Ptr->Amp_Alarm.Bit.DisableCause);
					}
				}
			}
			//else Sts->AmpOffCase_Lte26_S	= RetOffCause(Ptr->Amp_Alarm2.Bit.DisableCause);
		}

		//Agent_Unlock();	

#if 0

		//if((BattExtModeStep == BATT_AC_ALM_CHECK) && (MimoStandbyModeLteStep == MIMO_STANDBY_MODE_INIT_CHECK) && (AmdStandbyModeStep == AMP_STANDBY_MODE_INIT_CHECK)) (g_SysSts->AmpSts.AmdStandbyModeStep == AMP_STANDBY_MODE_INIT_CHECK)		//Alarm Mask 泥섎━.
		{
			if ((Sts->FwdAmpOffCase_Lte26_S == PauUsrOff) && (Sts->IRoAlm.FwdAmpOnOff_Lte26_S != Sts->FwdAmpOnOff_Lte26_S) && (g_AmpPtr[PAU_LTE26_S_INX].InitSetFlag == TRUE))
			{
				g_PauCtrl[PAU_LTE26_S_INX].Amp_Ctrl.FwdAmpOnOff = Sts->FwdAmpOnOff_Lte26_S;
				g_PauCtrl[PAU_LTE26_S_INX].Amp_Ctrl.Flag.FwdAmpOnOff = SET;
			}
		}
		
#endif

#if 1	//2016-07-11
		if ((Sts->FwdAmpOffCase_Lte26_S == PauUsrOff) && (Sts->IRoAlm.FwdAmpOnOff_Lte26_S == DISABLE) && (g_AmpPtr[PAU_LTE26_S_INX].InitSetFlag == TRUE))
		{
			if (Sts->IRoAlm.FwdAmpOnOff_Lte26_S != Sts->FwdAmpOnOff_Lte26_S)
			{
				if (g_SysSts->AmpSts.AmpDiffStsChkCnt[PAU_LTE26_S_INX]++ > 17)			//300mSec * 17 = About 5.1Sec 
				{
					g_PauCtrl[PAU_LTE26_S_INX].Amp_Ctrl.FwdAmpOnOff = Sts->FwdAmpOnOff_Lte26_S;
					g_PauCtrl[PAU_LTE26_S_INX].Amp_Ctrl.Flag.FwdAmpOnOff = SET;
					g_SysSts->AmpSts.AmpDiffStsChkCnt[PAU_LTE26_S_INX] = 0;
				}
			}
			else
			{
				g_SysSts->AmpSts.AmpDiffStsChkCnt[PAU_LTE26_S_INX] = 0;
			}
		}
#endif /* NEVER */

		////////////////////////////////////////////////////////////////////////////////
		// AMP Status
		////////////////////////////////////////////////////////////////////////////////
		// Forward Power
		FwdOutPwrCheck((INT8U *)&Ptr->Amp_Sts.AmpFwdPwr[0], (INT8U *)&Sts->FwdPwr_Lte26_20M_10M_S[0], g_SysSts->AmpSts.PauRealAmpOnOff[PAU_LTE26_S_INX]);//Sts->IRoAlm.FwdAmpOnOff_Lte26_S);

		if (AmpPwrLimitAlarmCheck((INT8U *)&Sts->FwdPwr_Lte26_20M_10M_S[0], (INT8U *)&Sts->FwdOutUpperLmt_Lte26_20M_10M_S[0], Sts->IRoAlm.FwdOutUpperLmt_Lte26_20M_10M_S, TRUE) == ALARM)		//Upper Lmt Alarm 
		{
			 memcpy((INT8U *)&Sts->A_FwdOutUpperLmt[PAU_LTE26_S_INX][0], (INT8U *)&Sts->FwdPwr_Lte26_20M_10M_S[0], 2);	//2021-09-24
		}
		else memcpy((INT8U *)&Sts->N_FwdOutUpperLmt[PAU_LTE26_S_INX][0], (INT8U *)&Sts->FwdPwr_Lte26_20M_10M_S[0], 2);	//2021-09-24

		if (AmpPwrLimitAlarmCheck((INT8U *)&Sts->FwdPwr_Lte26_20M_10M_S[0], (INT8U *)&Sts->FwdOutLowerLmt_Lte26_20M_10M_S[0], Sts->IRoAlm.FwdOutLowerLmt_Lte26_20M_10M_S, FALSE) == ALARM)		//Lower Lmt Alarm 
		{
			 memcpy((INT8U *)&Sts->A_FwdOutLowerLmt[PAU_LTE26_S_INX][0], (INT8U *)&Sts->FwdPwr_Lte26_20M_10M_S[0], 2);	//2021-09-24
		}
		else memcpy((INT8U *)&Sts->N_FwdOutLowerLmt[PAU_LTE26_S_INX][0], (INT8U *)&Sts->FwdPwr_Lte26_20M_10M_S[0], 2);	//2021-09-24

		FwdOutCalPwrCheck(PAU_LTE26_S_INX);	//Forward Out Calculation Power
		// Temp
		AmpTempCheck((INT8U *)&Ptr->Amp_Sts.Temp[0], PAU_LTE26_S_INX);
		// Retrun Loss
		_0dot1dBToIntegerdotDecimal((INT8U *)&Ptr->Amp_Sts.ReturnLoss, (INT8U *)&Sts->AmpStsRetrunLoss.Lte26_20M_10M_S);
		// Capacity
		Sts->FwdAmpCapability_Lte26_S = ((Ptr->Amp_Sts.Capacity[0] << 8) | Ptr->Amp_Sts.Capacity[1]) / 10;
		// Dc Voltage
		memcpy((INT8U *)&Sts->AmpDcVolt.Lte26_20M_10M_S,  (INT8U *)&Ptr->Amp_Sts.DcVolt, 2);
		// Vswr	
		memcpy((INT8U *)&Sts->FwdAmpVSWRFail_Lte26_S[0], 			(INT8U *)&Ptr->Amp_Sts.Vswr, 2);
		
		///////////////////////////////////////////////////////////////////////////////
		// 	Threshold Information
		///////////////////////////////////////////////////////////////////////////////
		_0dot1dBToIntegerdotDecimal((INT8U *)&Ptr->Amp_Threshold.OverTempLmt, 			(INT8U *)&Sts->AmpThresholdOverTempLmt.Lte26_20M_10M_S);
		_0dot1dBToIntegerdotDecimal((INT8U *)&Ptr->Amp_Threshold.OverTempRecoveryLmt, 	(INT8U *)&Sts->AmpThresholdOverTempRecovery.Lte26_20M_10M_S);
		_0dot1dBToIntegerdotDecimal((INT8U *)&Ptr->Amp_Threshold.OverPowerLmt, 			(INT8U *)&Sts->AmpThresholdOverPwrLmt.Lte26_20M_10M_S);
		_0dot1dBToIntegerdotDecimal((INT8U *)&Ptr->Amp_Threshold.ReturnLossLmt, 		(INT8U *)&Sts->AmpThresholdReturnLossLmt.Lte26_20M_10M_S);
		_0dot1dBToIntegerdotDecimal((INT8U *)&Ptr->Amp_Threshold.ReturnLossRecoveryLmt, (INT8U *)&Sts->AmpThresholdReturnLossRecovery.Lte26_20M_10M_S);
		////////////////////////////////////////////////////////////////////////////
		// 	Offset Information
		////////////////////////////////////////////////////////////////////////////
		Sts->FwdPwrOffset.Lte26_20M_10M_S 			= Ptr->Amp_Offset.FwdPwrOffset[1];
 		Sts->AmpFeedBackPwrOffset.Lte26_20M_10M_S 	= Ptr->Amp_Offset.FeedBack0Offset[1];
 		// 20M
		Sts->Rvs0InPwrOffset.Lte26_20M_S	 		= RxPwrOffsetCheck((INT8U *)&Ptr->Amp_Offset.Rx0InPwrOffset[0]);
		Sts->Rvs0OutPwrOffset.Lte26_20M_S	 		= RxPwrOffsetCheck((INT8U *)&Ptr->Amp_Offset.Rx0OutPwrOffset[0]);
		// 20M, 10M Common
		memcpy((INT8U *)&Sts->AmpFwdDelayOffset.Lte26_20M_10M_S,  (INT8U *)&Ptr->Amp_Offset.Tx0DelayOffset, 2);
 		// 20M
		memcpy((INT8U *)&Sts->AmpRvs0DelayOffset.Lte26_20M_S, (INT8U *)&Ptr->Amp_Offset.Rx0DelayOffset, 2);
		// 10M
		Sts->Rvs1InPwrOffset.Lte26_10M_S	 	= RxPwrOffsetCheck((INT8U *)&Ptr->Amp_Offset.Rx1InPwrOffset[0]);

		//fw_dbgf( D_COM_CK, "S Rvs1InPwrOffset[%d][%d] \n", Ptr->Amp_Offset.Rx1InPwrOffset[0],Ptr->Amp_Offset.Rx1InPwrOffset[1]);
		//fw_dbgf( D_COM_CK, "S Rvs1InPwrOffset[%d] \n", Sts->Rvs1InPwrOffset.Lte26_10M_S);
		
		Sts->Rvs1OutPwrOffset.Lte26_10M_S	 	= RxPwrOffsetCheck((INT8U *)&Ptr->Amp_Offset.Rx1OutPwrOffset[0]);
		memcpy((INT8U *)&Sts->AmpRvs1DelayOffset.Lte26_10M_S, (INT8U *)&Ptr->Amp_Offset.Rx1DelayOffset, 2);
		////////////////////////////////////////////////////////////////////////
		// 	TRx Path Alarm
		////////////////////////////////////////////////////////////////////////
		// 20M
//2016-11-08		if ( (g_SysSts->AmpSts.AmdStandbyModeStep != AMP_STANDBY_MODE_INIT_CHECK) && 
//2016-11-08		     (g_SysSts->AmpSts.AmdStandbyAmpEnter[PAU_LTE26_S_INX] == ENABLE) )
//2016-11-08		{		
//2016-11-08			Sts->IRoAlm.DrvRvsAmpOnOff_Lte26_20M_S = ENABLE;	//g_SysSts->AmpSts.AmpStandbyModeRvsAmpBpVal[PAU_LTE26_S_INX];
//2016-11-08		}
//2016-11-08		else
//2016-11-08		{
//			Sts->IRoAlm.DrvRvsAmpOnOff_Lte26_20M_S = Ptr->Amp_TRxPathAlm.Bit.Rx0PathEn;		//Alarm
//2016-11-08		}	

		//2019-07-09
		if (g_IRoSts->BandSelect_Lte26 == LTE26_BANDSEL_20M_10M)
		{
			g_SysSts->AmpSts.BandSelAmpEnter[PAU_LTE26_S_PATH_INX] = DISABLE;
			g_SysSts->AmpSts.BandSelAmpEnter[PAU_LTE26_M_PATH_INX] = DISABLE;
			g_SysSts->AmpSts.BandSelAmpEnter[PAU_LTE26_10M_S_PATH_INX] = DISABLE;
			g_SysSts->AmpSts.BandSelAmpEnter[PAU_LTE26_10M_M_PATH_INX] = DISABLE;
		}
		else if (g_IRoSts->BandSelect_Lte26 == LTE26_BANDSEL_20M)
		{
			g_SysSts->AmpSts.BandSelAmpEnter[PAU_LTE26_S_PATH_INX] = DISABLE;
			g_SysSts->AmpSts.BandSelAmpEnter[PAU_LTE26_M_PATH_INX] = DISABLE;
			g_SysSts->AmpSts.BandSelAmpEnter[PAU_LTE26_10M_S_PATH_INX] = ENABLE;
			g_SysSts->AmpSts.BandSelAmpEnter[PAU_LTE26_10M_M_PATH_INX] = ENABLE;
		}
		else if (g_IRoSts->BandSelect_Lte26 == LTE26_BANDSEL_10M)
		{
			g_SysSts->AmpSts.BandSelAmpEnter[PAU_LTE26_S_PATH_INX] = ENABLE;
			g_SysSts->AmpSts.BandSelAmpEnter[PAU_LTE26_M_PATH_INX] = ENABLE;
			g_SysSts->AmpSts.BandSelAmpEnter[PAU_LTE26_10M_S_PATH_INX] = DISABLE;
			g_SysSts->AmpSts.BandSelAmpEnter[PAU_LTE26_10M_M_PATH_INX] = DISABLE;
		}		


		//2025 pncr 25-12-03		if (g_SysSts->AmpSts.BandSelAmpEnter[PAU_LTE26_S_PATH_INX] == ENABLE)
		if ((g_SysSts->AmpSts.BandSelAmpEnter[PAU_LTE26_S_PATH_INX] == ENABLE) ||
			(g_SysSts->AmpSts.AmdStandbyAmpEnter[PAU_LTE26_S_INX] == ENABLE) ||
		    (g_SysSts->AmpSts.MimoStandbyAmpEnter[PAU_LTE26_S_INX] == ENABLE) ||
		    (g_SysSts->AmpSts.CellSleepModeEnter[PAU_LTE26_S_INX] == ENABLE) )	
		{		
			Sts->IRoAlm.DrvRvsAmpOnOff_Lte26_20M_S = ENABLE;	
		}
		else
		{
			Sts->IRoAlm.DrvRvsAmpOnOff_Lte26_20M_S 	= Ptr->Amp_TRxPathAlm.Bit.Rx0PathEn;		//Alarm
		}	

		Sts->DrvRvsAmpOnOff_Lte26_20M_S 		= Ptr->Amp_TRxPathAlm.Bit.Rx0PathEn;		//Rx Amp On/Off Status
#if 0
		if (g_SysSts->AmpSts.CurrRvsAmp_Lte26_20M != Sts->IRoAlm.DrvRvsAmpOnOff_Lte26_S)
		{
			g_SysSts->AmpSts.UL_SW_Cnt_Lte26_20M = 0;
			g_SysSts->AmpSts.CurrRvsAmp_Lte26_20M = Sts->IRoAlm.DrvRvsAmpOnOff_Lte26_S;
		}

		if (Sts->IRoAlm.DrvRvsAmpOnOff_Lte26_20M_S == ALARM)
		{
			if (g_SysSts->AmpSts.UL_SW_Cnt_Lte26_20M++ > 3)
			{
				g_SysSts->AmpSts.UL_SW_Cnt_Lte26_20M = 4;
			}
		}
#endif
		//FB PLL??
		if (Ptr->Amp_TRxPathAlm.Bit.Fb0PllAlm || Ptr->Amp_TRxPathAlm.Bit.Rx0PllAlm) 	Sts->IRoAlm.LocalFail_Lte26_20M_S = ALARM;
		else 																			Sts->IRoAlm.LocalFail_Lte26_20M_S = NORMAL;
//		Sts->IRoAlm.FwdAmpFail_Lte26_S = Ptr->Amp_TRxPathAlm.Bit.TxDeviceAlm;
		Sts->IRoAlm.RvsAmpFail_Lte26_20M_S = Ptr->Amp_TRxPathAlm.Bit.Rx0DeviceAlm;
		Sts->IRoAlm.RvsOverIn_Lte26_20M_S = Ptr->Amp_TRxPathAlm.Bit.Rx0OverInAlm;
		// 10M
//2016-11-08		if ( (g_SysSts->AmpSts.AmdStandbyModeStep != AMP_STANDBY_MODE_INIT_CHECK) && 
//2016-11-08		     (g_SysSts->AmpSts.AmdStandbyAmpEnter[PAU_LTE26_S_INX] == ENABLE) )
//2016-11-08		{		
//2016-11-08			Sts->IRoAlm.DrvRvsAmpOnOff_Lte26_10M_S = ENABLE;	//g_SysSts->AmpSts.AmpStandbyModeRvsAmpBpVal[PAU_LTE26_S_INX];
//2016-11-08		}
//2016-11-08		else
//2016-11-08		{
//			Sts->IRoAlm.DrvRvsAmpOnOff_Lte26_10M_S 	= Ptr->Amp_TRxPathAlm.Bit.Rx1PathEn;		//Alarm
//2016-11-08		}	

		//2025 pncr 25-12-03		if (g_SysSts->AmpSts.BandSelAmpEnter[PAU_LTE26_10M_S_PATH_INX] == ENABLE)
		if ((g_SysSts->AmpSts.BandSelAmpEnter[PAU_LTE26_10M_S_PATH_INX] == ENABLE) ||
			(g_SysSts->AmpSts.AmdStandbyAmpEnter[PAU_LTE26_S_INX] == ENABLE) ||
		    (g_SysSts->AmpSts.MimoStandbyAmpEnter[PAU_LTE26_S_INX] == ENABLE) ||
		    (g_SysSts->AmpSts.CellSleepModeEnter[PAU_LTE26_S_INX] == ENABLE) )	
		{		
			Sts->IRoAlm.DrvRvsAmpOnOff_Lte26_10M_S = ENABLE;	
		}
		else
		{
			Sts->IRoAlm.DrvRvsAmpOnOff_Lte26_10M_S 	= Ptr->Amp_TRxPathAlm.Bit.Rx1PathEn;		//Alarm
		}	

		Sts->DrvRvsAmpOnOff_Lte26_10M_S 		= Ptr->Amp_TRxPathAlm.Bit.Rx1PathEn;		//Rx Amp On/Off Status
#if 0
		if (g_SysSts->AmpSts.CurrRvsAmp_Lte26 != Sts->IRoAlm.DrvRvsAmpOnOff_Lte26_S)
		{
			g_SysSts->AmpSts.UL_SW_Cnt_Lte26 = 0;
			g_SysSts->AmpSts.CurrRvsAmp_Lte26 = Sts->IRoAlm.DrvRvsAmpOnOff_Lte26_S;
		}

		if (Sts->IRoAlm.DrvRvsAmpOnOff_Lte26_S == ALARM)
		{
			if (g_SysSts->AmpSts.UL_SW_Cnt_Lte26++ > 3)
			{
				g_SysSts->AmpSts.UL_SW_Cnt_Lte26 = 4;
			}
		}
#endif
		//FB PLL??
		if (Ptr->Amp_TRxPathAlm.Bit.Fb0PllAlm || Ptr->Amp_TRxPathAlm.Bit.Rx1PllAlm) 	Sts->IRoAlm.LocalFail_Lte26_10M_S = ALARM;
		else 																			Sts->IRoAlm.LocalFail_Lte26_10M_S = NORMAL;
		Sts->IRoAlm.RvsAmpFail_Lte26_10M_S = Ptr->Amp_TRxPathAlm.Bit.Rx1DeviceAlm;
		Sts->IRoAlm.RvsOverIn_Lte26_10M_S = Ptr->Amp_TRxPathAlm.Bit.Rx1OverInAlm;
		////////////////////////////////////////////////////////////////////////
		// 	TRx Path Status
		////////////////////////////////////////////////////////////////////////
		//TX
		InitAttBackupCtrl(PAU_LTE26_S_INX, Ptr->Amp_TRxPathSts.Tx0Attn);		//2018-11-05 WaveAmp issue Att

		if ( (g_SysSts->AmpSts.TplAttCtrlSetFlag[PAU_LTE26_S_INX] == TRUE) && 		//2020-04-16 20pncr		
			 (Ptr->Amp_TRxPathSts.Tx0TplAttn != g_PauCtrl[PAU_LTE26_S_INX].Amp_TRxPath.Tx0TplAttn) )
		{
			g_SysSts->AmpSts.CurTplAttn[PAU_LTE26_S_INX] = 0xFF;		//Re Control
		}					
		Sts->FwdOutAttn_Lte26_20M_10M_S 			= Ptr->Amp_TRxPathSts.Tx0Attn;
		Sts->FwdOutVariAttn_Lte26_20M_10M_S  		= Ptr->Amp_TRxPathSts.Tx0TplAttn;
		Sts->AmpStsTx0TplAttn.Lte26_20M_10M_S 		= Ptr->Amp_TRxPathSts.Tx0TplAttn;
		Sts->AmpFwdOffsetAttn.Lte26_20M_10M_S		= Ptr->Amp_TRxPathSts.Tx0OffsetAttn;
//		Sts->FwdTempAttn.Lte26_S				= Ptr->Amp_TRxPathSts.TxTempAttn;			//2016-07-22 ODU
		//FeedBack
		Sts->AmpFeedBackAtt.Lte26_20M_10M_S 		= Ptr->Amp_TRxPathSts.Fb0Attn;
		Sts->AmpFeedBackTempAtt.Lte26_20M_10M_S 	= Ptr->Amp_TRxPathSts.Fb0TempAttn;
		Sts->AmpFeedBackAttOffset.Lte26_20M_10M_S 	= Ptr->Amp_TRxPathSts.Fb0OffsetAttn;
		memcpy((INT8U *)&Sts->AmpFeedBackPwr.Lte26_20M_10M_S[0], (INT8U *)&Ptr->Amp_TRxPathSts.Fb0Pwr[0], 2);
		//Tx0 Pll Freq x
		//Rx0 20M
		_0dot1dBToIntegerdotDecimal((INT8U *)&Ptr->Amp_TRxPathSts.Rx0OutPwr, 	(INT8U *)&Sts->Rvs0OutPwr.Lte26_20M_S);
		_0dot1dBToIntegerdotDecimal((INT8U *)&Ptr->Amp_TRxPathSts.Rx0InPwr, 	(INT8U *)&Sts->Rvs0InPwr.Lte26_20M_S);
#if 0	//2021-09-24:11-25		//2021-09-24
		// Rssi
		memcpy((INT8U *)&Sts->Rssi_Lte26_20M_S[0], (INT8U *)&Sts->Rvs0InPwr.Lte26_20M_S[0], 2);
		if (AmpPwrLimitAlarmCheck((INT8U *)&Sts->Rvs0InPwr.Lte26_20M_S[0], (INT8U *)&Sts->Rssi_High_Lte26_20M_S[0], Sts->IRoAlm.Rssi_High_Lte26_20M_S, TRUE) == ALARM)		//Upper Lmt Alarm 
		{
			 memcpy((INT8U *)&Sts->A_Rssi_High_Lte26_20M_S[0], (INT8U *)&Sts->Rvs0InPwr.Lte26_20M_S[0], 2);
		}
		else memcpy((INT8U *)&Sts->N_Rssi_High_Lte26_20M_S[0], (INT8U *)&Sts->Rvs0InPwr.Lte26_20M_S[0], 2);
#endif /* NEVER */
		
		_0dot1dBToIntegerdotDecimal((INT8U *)&Ptr->Amp_TRxPathSts.Rx0AlcLvl, 	(INT8U *)&Sts->Rvs0InALCLvl.Lte26_20M_S);
		_0dot1dBToIntegerdotDecimal((INT8U *)&Ptr->Amp_TRxPathSts.Rx0SDLvl, 	(INT8U *)&Sts->Rvs0SDLvl.Lte26_20M_S);
		Sts->Rvs0Attn.Lte26_20M_S				= Ptr->Amp_TRxPathSts.Rx0Attn;
		Sts->Rvs0OffsetAttn.Lte26_20M_S			= Ptr->Amp_TRxPathSts.Rx0OffsetAttn;
		//Sts->Rvs0TempAttn.Lte26_20M_S			= Ptr->Amp_TRxPathSts.Rx0TempAttn;			//2016-07-22 ODU
		Sts->AmpStsRvs0AlcAttn.Lte26_20M_S		= Ptr->Amp_TRxPathSts.Rx0AlcAttn;
		Sts->RvsGainBalance_Lte26_20M_S			= Ptr->Amp_TRxPathSts.Rx0GainBalance / 2;	//2016-11-09 Amp 0.5Step	;	//amp 1Step, GUI 1Step
		Sts->Rvs0InALCOnOff.Lte26_20M_S			= Ptr->Amp_TRxPathSts.Rx0AlcOnOff;
		Sts->RvsGainBalanceOnOff.Lte26_20M_S 	= Ptr->Amp_TRxPathSts.Rx0GainBalanceOnOff;	//Step
		// 20M, 10M Common
		memcpy((INT8U *)&Sts->AmpFeedBackPllFreq.Lte26_20M_10M_S, 	(INT8U *)&Ptr->Amp_TRxPathSts.Fb0PllFreq, 		4);
		// 20M
		memcpy((INT8U *)&Sts->AmpStsRx0PllFreq.Lte26_20M_S, 		(INT8U *)&Ptr->Amp_TRxPathSts.Rx0PllFreq, 		4);
		memcpy((INT8U *)&Sts->AmpStsRx0DetVolt.Lte26_20M_S, 		(INT8U *)&Ptr->Amp_TRxPathSts.Rx0PwrVoltage,	2);		
		//Rx0
		_0dot1dBToIntegerdotDecimal((INT8U *)&Ptr->Amp_TRxPathSts.Rx1OutPwr, 	(INT8U *)&Sts->Rvs1OutPwr.Lte26_10M_S);
		_0dot1dBToIntegerdotDecimal((INT8U *)&Ptr->Amp_TRxPathSts.Rx1InPwr, 	(INT8U *)&Sts->Rvs1InPwr.Lte26_10M_S);
#if 0	//2021-09-24:11-25		//2021-09-24
		// Rssi
		memcpy((INT8U *)&Sts->Rssi_Lte26_10M_S[0], (INT8U *)&Sts->Rvs1InPwr.Lte26_10M_S[0], 2);
		if (AmpPwrLimitAlarmCheck((INT8U *)&Sts->Rvs1InPwr.Lte26_10M_S[0], (INT8U *)&Sts->Rssi_High_Lte26_10M_S[0], Sts->IRoAlm.Rssi_High_Lte26_10M_S, TRUE) == ALARM)		//Upper Lmt Alarm 
		{
			 memcpy((INT8U *)&Sts->A_Rssi_High_Lte26_10M_S[0], (INT8U *)&Sts->Rvs1InPwr.Lte26_10M_S[0], 2);
		}
		else memcpy((INT8U *)&Sts->N_Rssi_High_Lte26_10M_S[0], (INT8U *)&Sts->Rvs1InPwr.Lte26_10M_S[0], 2);
#endif /* NEVER */
		
		_0dot1dBToIntegerdotDecimal((INT8U *)&Ptr->Amp_TRxPathSts.Rx1AlcLvl, 	(INT8U *)&Sts->Rvs1InALCLvl.Lte26_10M_S);
		_0dot1dBToIntegerdotDecimal((INT8U *)&Ptr->Amp_TRxPathSts.Rx1SDLvl, 	(INT8U *)&Sts->Rvs1SDLvl.Lte26_10M_S);
		Sts->Rvs1Attn.Lte26_10M_S				= Ptr->Amp_TRxPathSts.Rx1Attn;
		Sts->Rvs1OffsetAttn.Lte26_10M_S			= Ptr->Amp_TRxPathSts.Rx1OffsetAttn;
		//Sts->Rvs1TempAttn.Lte26_10M_S			= Ptr->Amp_TRxPathSts.Rx1TempAttn;			//2016-07-22 ODU
		Sts->AmpStsRvs1AlcAttn.Lte26_10M_S		= Ptr->Amp_TRxPathSts.Rx1AlcAttn;
		Sts->RvsGainBalance_Lte26_10M_S			= Ptr->Amp_TRxPathSts.Rx1GainBalance / 2;	//2016-11-09 Amp 0.5Step	;	//amp 1Step, GUI 1Step
		Sts->Rvs1InALCOnOff.Lte26_10M_S			= Ptr->Amp_TRxPathSts.Rx1AlcOnOff;
		Sts->RvsGainBalanceOnOff.Lte26_10M_S 	= Ptr->Amp_TRxPathSts.Rx1GainBalanceOnOff;	//Step

		memcpy((INT8U *)&Sts->AmpStsRx1PllFreq.Lte26_10M_S, 	(INT8U *)&Ptr->Amp_TRxPathSts.Rx1PllFreq, 		4);
		memcpy((INT8U *)&Sts->AmpStsRx1DetVolt.Lte26_10M_S, 	(INT8U *)&Ptr->Amp_TRxPathSts.Rx1PwrVoltage,	2);
		//CW 20M
		Sts->CWOnOff_Lte26_20M_S = Ptr->Amp_TRxPathSts.Cw0OnOff;
		memcpy((INT8U *)&Sts->CWFreq_Lte26_20M_S, (INT8U *)&Ptr->Amp_TRxPathSts.Cw0PllFreq, 4);
		//CW 10M
		Sts->CWOnOff_Lte26_10M_S = Ptr->Amp_TRxPathSts.Cw1OnOff;
		memcpy((INT8U *)&Sts->CWFreq_Lte26_10M_S, (INT8U *)&Ptr->Amp_TRxPathSts.Cw1PllFreq, 4);
		
#if 0
		fw_dbgf( D_PRO_CK, VT_RED "Siso [%d]\n" VT_END, (Ptr->Amp_TRxPathSts.CwPllFreq[0]<<24) |
														(Ptr->Amp_TRxPathSts.CwPllFreq[1]<<16) |
														(Ptr->Amp_TRxPathSts.CwPllFreq[2]<<8) |
														(Ptr->Amp_TRxPathSts.CwPllFreq[3]));		
#endif
		
		//

//		Sts->TempCompOnOff.Lte26_S 		= Ptr->Amp_TRxPathSts.TempCompOnOff;	//2016-07-22 ODU
#ifdef NEVER
		if (Sts->TempCompOnOff[PAU_LTE26_S_INX] != Ptr->Amp_TRxPathSts.TempCompOnOff)
		{
			g_PauCtrl[PAU_LTE26_S_INX].Amp_TRxPath.TempCompOnOff 	   = Sts->TempCompOnOff[PAU_LTE26_S_INX];
			g_PauCtrl[PAU_LTE26_S_INX].Amp_TRxPath.Flag.TempCompOnOff = SET;
		}
#endif /* NEVER */

		g_SysSts->AmpSts.PauSdOnOff[PAU_LTE26_S_INX] = Ptr->Amp_TRxPathSts.AutoSDOnOff;
		if (g_IRoSts->AutoSDOnOff != Ptr->Amp_TRxPathSts.AutoSDOnOff)
		{
			g_PauCtrl[PAU_LTE26_S_INX].Amp_TRxPath.AutoSDOnOff = g_IRoSts->AutoSDOnOff;
			g_PauCtrl[PAU_LTE26_S_INX].Amp_TRxPath.Flag.AutoSDOnOff = SET;
		}			
		Sts->AmpAttPairOnOff.Lte26_20M_10M_S		 = Ptr->Amp_TRxPathSts.AttnPariOnOff;
		memcpy((INT8U *)&Sts->AmpDlState_Lte26_S[0], 	(INT8U *)&Ptr->Amp_TRxPathSts.AmpFwDlState[0], 2);

		g_SysSts->AmpSts.Pau1stAttnRecv[PAU_LTE26_S_INX] = TRUE;
		
		if(g_SysSts->AmpSts.PauComCheckCnt[PAU_LTE26_S_INX]++ > 2)
		{
			g_SysSts->AmpSts.TPLCheckFalg[PAU_LTE26_S_INX] = TRUE;
		}
	}

	else if ( (nPtr->Index == PAU_LTE26_M_INX) && (AmpUseFlagReturnFunc(PAU_LTE26_M_INX)) )
	{
		CheckFlag = TRUE;
		////////////////////// LTE2.6 MIMO ///////////////////////////////////////////////////////////////////////////////////////////////
		////////////////////////////////////////////////////////////////////////////
		// AMP Alarm
		////////////////////////////////////////////////////////////////////////////
		//
		if (g_SysSts->RvsDigPwrPayLoadOffFlagCnt[PAU_LTE26_M_INX] > 0) g_SysSts->RvsDigPwrPayLoadOffFlagCnt[PAU_LTE26_M_INX]--;		//2018-10-08 UDA
		//2018-10-08 UDA

		//2021-09-24
		if (g_IRoSts->BandSelect_Lte26 == LTE26_BANDSEL_20M_10M)
		{
			if ( (g_SysSts->RssiPayLoadCtrlSts[PAU_LTE26_M_INX] < RSSI_PAYLOAD_RECOVERY_WAIT_TIME) && 
			     (g_SysSts->RssiPayLoadCtrlSts[PAU_LTE26_10M_M_PATH_INX] < RSSI_PAYLOAD_RECOVERY_WAIT_TIME) )
			     RssiPayloaOff = ALARM;
			else
			     RssiPayloaOff = NORMAL;					
		}
		else if (g_IRoSts->BandSelect_Lte26 == LTE26_BANDSEL_20M)
		{
			if (g_SysSts->RssiPayLoadCtrlSts[PAU_LTE26_M_INX] < RSSI_PAYLOAD_RECOVERY_WAIT_TIME) RssiPayloaOff = ALARM;
			else																				 RssiPayloaOff = NORMAL;					
		}
		else if (g_IRoSts->BandSelect_Lte26 == LTE26_BANDSEL_10M)
		{	
			if (g_SysSts->RssiPayLoadCtrlSts[PAU_LTE26_10M_M_PATH_INX] < RSSI_PAYLOAD_RECOVERY_WAIT_TIME) RssiPayloaOff = ALARM;
			else																						  RssiPayloaOff = NORMAL;					
		}	
		
		//2021-09-24 RssiPayLoadCtrlSts
		if ((Pd_Dig_Alm_Check() == ALARM) ||	//( (Pd_Dig_Alm_Check() == ALARM) || (g_SysSts->AmpSts.RvsDigPwrPayLoadOffFlag[PAU_LTE26_M_INX] == TRUE) )
		    (g_SysSts->RvsDigPwrPayLoadOffFlagCnt[PAU_LTE26_M_INX] > 0) ||
	   	    (RssiPayloaOff == ALARM)||		    
		    (g_SysSts->AmpSts.AmdStandbyAmpEnter[PAU_LTE26_M_INX] == ENABLE) ||
		    (g_SysSts->AmpSts.MimoStandbyAmpEnter[PAU_LTE26_M_INX] == ENABLE) ||
		    (g_SysSts->AmpSts.CellSleepModeEnter[PAU_LTE26_M_INX] == ENABLE) )	//2020-06-05 2pncr		|| (g_SysSts->AmpSts.AsmSchModeEnterFlag[PAU_LTE26_M_INX] == TRUE) )				//2020-04-16 20pncr
		{
			//Sts->IRoAlm.FwdAmpOnOff_Lte26_M 		= Ptr->Amp_Alarm.Bit.EnableStatus;
			Sts->IRoAlm.FwdAmpOnOff_Lte26_M 		= ENABLE;	//2021-09-24
		}
		else
		{
			Sts->IRoAlm.FwdAmpOnOff_Lte26_M 		= Ptr->Amp_Alarm.Bit.EnableStatus;
		}
		
		g_SysSts->AmpSts.PauRealAmpOnOff[PAU_LTE26_M_INX] = Ptr->Amp_Alarm.Bit.EnableStatus;
		Sts->IRoAlm.FwdAmpHighTempFail_Lte26_M	= Ptr->Amp_Alarm.Bit.HighTempAlarm;
		Sts->IRoAlm.FwdAmpDCFail_Lte26_M		= Ptr->Amp_Alarm.Bit.DCFailAlarm;
		Sts->IRoAlm.FwdAmpVSWRFail_Lte26_M		= Ptr->Amp_Alarm.Bit.VSWRAlarm;
		Sts->IRoAlm.FwdAmpOvrPwrFail_Lte26_M	= Ptr->Amp_Alarm.Bit.OverPwrAlarm;
		
		Sts->IRoAlm.FwdAmpDeviceFail_Lte26_M	= Ptr->Amp_Alarm.Bit.DeviceFail;

#if 0
		if (g_SysSts->AmpSts.DL_SW_Step_Lte26 == DL_SW_END)
		{
			Sts->IRoAlm.FwdAmpDeviceFail_Lte26_M	= ALARM;		
		}
		else
		{
			Sts->IRoAlm.FwdAmpDeviceFail_Lte26_M	= Ptr->Amp_Alarm.Bit.DeviceFail;
		}

		if (g_SysSts->AmpSts.CurrDeviceAlarm_Lte26 != Sts->IRoAlm.FwdAmpDeviceFail_Lte26_M)
		{
			g_SysSts->AmpSts.DL_SW_Cnt_Lte26 = 0;
			g_SysSts->AmpSts.CurrDeviceAlarm_Lte26 = Sts->IRoAlm.FwdAmpDeviceFail_Lte26_M;
		}
		else
		{
			if (Sts->IRoAlm.FwdAmpDeviceFail_Lte26_M == ALARM)
			{
				if (g_SysSts->AmpSts.DL_SW_Cnt_Lte26++ > 3)
				{
					g_SysSts->AmpSts.DL_SW_Cnt_Lte26 = 4;
				}
			}
		}
#endif

		//Agent_Lock();
		if ((g_SysSts->AmpSts.BattExtModeStep != BATT_AC_ALM_CHECK) || (g_SysSts->AmpSts.MimoStandbyModeLte26Step >= MIMO_STANDBY_MODE_ON_LEVEL_CHECK)  || (g_SysSts->AmpSts.AmdStandbyModeStep != AMP_STANDBY_MODE_INIT_CHECK) || (Get_CellSleepModeStep(PAU_LTE26_M_INX) == TRUE) )//2020-06-05 20pncr		 //2020-04-16 20pncr)	//2020-04-16 20pncr		//Alarm Mask 泥섎━.
		{
			if ((g_SysSts->AmpSts.BattExtAmpOnOffBp[PAU_LTE26_M_INX] == ENABLE ) || (g_SysSts->AmpSts.AmdStandbyAmpOnOffBp[PAU_LTE26_M_INX] == ENABLE))		//2014-02-09
			{
				Sts->IRoAlm.FwdAmpOnOff_Lte26_M = ENABLE;
				
				if ((Ptr->Amp_Alarm.Bit.EnableStatus == ENABLE) && (g_SysSts->AmpSts.AmdStandbyAmpOnOffBp[PAU_LTE26_M_INX] == ENABLE) && (Get_AmpStandbyModeStep() != AMP_STANDBY_MODE_INIT_CHECK) && (Get_CellSleepModeStep(PAU_LTE26_M_INX) == FALSE))	//2020-06-05 20pncr				//2020-04-16 20pncr		(g_SysSts->AmpSts.AmdStandbyModeStep != AMP_STANDBY_MODE_INIT_CHECK))
				{
					g_SysSts->AmpSts.currAmpStandbyModePath.PAU_LTE26_M = ~Sts->AmpStandbyModePath.PAU_LTE26_M;
				}
			}
			else
			{
				if(Sts->IRoAlm.FwdAmpOnOff_Lte26_M) // Off
				{
					if(Sts->FwdAmpOnOff_Lte26_M == DISABLE)
					{
						Sts->FwdAmpOffCase_Lte26_M = PauUsrOff; // __USER
					}
					else
					{
						if ((Sts->PauSwSts.Lte26_M != ENABLE) && (g_SysSts->PsuSts.FirstReciveFlag == TRUE))
						{
							Sts->FwdAmpOffCase_Lte26_M	= PauSubPwrSw;
						}
						else
						{
							 	 if (g_SysSts->AmpSts.CellSleepModeEnter[PAU_LTE26_M_INX] == ENABLE)	Sts->FwdAmpOffCase_Lte26_M = PauCellSleepMode;	//2020-06-05 20pncr		//2020-04-16 20pncr
							else if (g_SysSts->SDSts.SdStep_DigBD == _ShutDown) Sts->FwdAmpOffCase_Lte26_M = PauDigitalBoard; 
							else if (g_SysSts->SDSts.SdStep_PD    == _ShutDown)	Sts->FwdAmpOffCase_Lte26_M = PauPdFail; 
							else if ( ((g_SysSts->AmpSts.PauAutoOffMode[PAU_AUTO_INDEX_LTE26].MimoOffFlag == TRUE) && 
							           (g_SysSts->AmpSts.PauAutoOffMode[PAU_AUTO_INDEX_LTE26].MimoOffStsFlag == TRUE) ) )
							{
							          											Sts->FwdAmpOffCase_Lte26_M = PauDevAutoShutDn; 
							}
							else if (Get_DeviceFailAlarm_SD(PAU_LTE26_M_INX) == TRUE) Sts->FwdAmpOffCase_Lte26_M = PauDevAutoShutDn;		//2017-03-08
							else if (Get_LocalAlarm_SD(PAU_LTE26_M_INX) == TRUE) Sts->FwdAmpOffCase_Lte26_M = PauPllUnlock;		//2017-01-24 tnl
							else												Sts->FwdAmpOffCase_Lte26_M = RetOffCause(Ptr->Amp_Alarm.Bit.DisableCause);
						}
					}				
				}
				//else Sts->AmpOffCase_Lte26_M	= RetOffCause(Ptr->Amp_Alarm2.Bit.DisableCause);
			}

		}
		else
		{
			if(Sts->IRoAlm.FwdAmpOnOff_Lte26_M) // Off
			{
				if(Sts->FwdAmpOnOff_Lte26_M == DISABLE)
				{
					Sts->FwdAmpOffCase_Lte26_M = PauUsrOff; // __USER
				}
				else
				{
					if ((Sts->PauSwSts.Lte26_M != ENABLE) && (g_SysSts->PsuSts.FirstReciveFlag == TRUE))
					{
						Sts->FwdAmpOffCase_Lte26_M	= PauSubPwrSw;
					}
					else
					{
						 	 if (g_SysSts->AmpSts.CellSleepModeEnter[PAU_LTE26_M_INX] == ENABLE)	Sts->FwdAmpOffCase_Lte26_M = PauCellSleepMode;	//2020-06-05 20pncr		//2020-04-16 20pncr
						else if (g_SysSts->SDSts.SdStep_DigBD == _ShutDown) Sts->FwdAmpOffCase_Lte26_M = PauDigitalBoard; 
						else if (g_SysSts->SDSts.SdStep_PD    == _ShutDown)	Sts->FwdAmpOffCase_Lte26_M = PauPdFail; 
						else if ( ((g_SysSts->AmpSts.PauAutoOffMode[PAU_AUTO_INDEX_LTE26].MimoOffFlag == TRUE) && 
						           (g_SysSts->AmpSts.PauAutoOffMode[PAU_AUTO_INDEX_LTE26].MimoOffStsFlag == TRUE) ) )
						{
						          											Sts->FwdAmpOffCase_Lte26_M = PauDevAutoShutDn; 
						}
						else if (Get_DeviceFailAlarm_SD(PAU_LTE26_M_INX) == TRUE) Sts->FwdAmpOffCase_Lte26_M = PauDevAutoShutDn;		//2017-03-08
						else if (Get_LocalAlarm_SD(PAU_LTE26_M_INX) == TRUE) Sts->FwdAmpOffCase_Lte26_M = PauPllUnlock;		//2017-01-24 tnl
						else 						   						Sts->FwdAmpOffCase_Lte26_M = RetOffCause(Ptr->Amp_Alarm.Bit.DisableCause);
					}
				}
			}
			//else Sts->AmpOffCase_Lte26_M	= RetOffCause(Ptr->Amp_Alarm2.Bit.DisableCause);
		}

		//Agent_Unlock();	

#if 1	//2016-07-11
		if ((g_SysSts->AmpSts.BattExtModeStep == BATT_AC_ALM_CHECK) && (g_SysSts->AmpSts.MimoStandbyModeLte26Step == MIMO_STANDBY_MODE_INIT_CHECK) && (g_SysSts->AmpSts.AmdStandbyModeStep == AMP_STANDBY_MODE_INIT_CHECK))
		{
			if ((Sts->FwdAmpOffCase_Lte26_M == PauUsrOff) && (Sts->IRoAlm.FwdAmpOnOff_Lte26_M == DISABLE) && (g_AmpPtr[PAU_LTE26_M_INX].InitSetFlag == TRUE))
			{
				if (Sts->IRoAlm.FwdAmpOnOff_Lte26_M != Sts->FwdAmpOnOff_Lte26_M)
				{
					if (g_SysSts->AmpSts.AmpDiffStsChkCnt[PAU_LTE26_M_INX]++ > 17)			//300mSec * 17 = About 5.1Sec 
					{
						g_PauCtrl[PAU_LTE26_M_INX].Amp_Ctrl.FwdAmpOnOff = Sts->FwdAmpOnOff_Lte26_M;
						g_PauCtrl[PAU_LTE26_M_INX].Amp_Ctrl.Flag.FwdAmpOnOff = SET;
						g_SysSts->AmpSts.AmpDiffStsChkCnt[PAU_LTE26_M_INX] = 0;
					}
				}
				else
				{
					g_SysSts->AmpSts.AmpDiffStsChkCnt[PAU_LTE26_M_INX] = 0;
				}
			}
		}
#endif /* NEVER */


		////////////////////////////////////////////////////////////////////////////////
		// AMP Status
		////////////////////////////////////////////////////////////////////////////////
		// Forward Power
		FwdOutPwrCheck((INT8U *)&Ptr->Amp_Sts.AmpFwdPwr[0], (INT8U *)&Sts->FwdPwr_Lte26_20M_10M_M[0], g_SysSts->AmpSts.PauRealAmpOnOff[PAU_LTE26_M_INX]);//Sts->IRoAlm.FwdAmpOnOff_Lte26_M);

		if (AmpPwrLimitAlarmCheck((INT8U *)&Sts->FwdPwr_Lte26_20M_10M_M[0], (INT8U *)&Sts->FwdOutUpperLmt_Lte26_20M_10M_M[0], Sts->IRoAlm.FwdOutUpperLmt_Lte26_20M_10M_M, TRUE) == ALARM)		//Upper Lmt Alarm 
		{
			 memcpy((INT8U *)&Sts->A_FwdOutUpperLmt[PAU_LTE26_M_INX][0], (INT8U *)&Sts->FwdPwr_Lte26_20M_10M_M[0], 2);	//2021-09-24
		}
		else memcpy((INT8U *)&Sts->N_FwdOutUpperLmt[PAU_LTE26_M_INX][0], (INT8U *)&Sts->FwdPwr_Lte26_20M_10M_M[0], 2);	//2021-09-24

		if (AmpPwrLimitAlarmCheck((INT8U *)&Sts->FwdPwr_Lte26_20M_10M_M[0], (INT8U *)&Sts->FwdOutLowerLmt_Lte26_20M_10M_M[0], Sts->IRoAlm.FwdOutLowerLmt_Lte26_20M_10M_M, FALSE) == ALARM)		//Lower Lmt Alarm 
		{
			 memcpy((INT8U *)&Sts->A_FwdOutLowerLmt[PAU_LTE26_M_INX][0], (INT8U *)&Sts->FwdPwr_Lte26_20M_10M_M[0], 2);	//2021-09-24
		}
		else memcpy((INT8U *)&Sts->N_FwdOutLowerLmt[PAU_LTE26_M_INX][0], (INT8U *)&Sts->FwdPwr_Lte26_20M_10M_M[0], 2);	//2021-09-24

		FwdOutCalPwrCheck(PAU_LTE26_M_INX);	//Forward Out Calculation Power
		// Temp
		AmpTempCheck((INT8U *)&Ptr->Amp_Sts.Temp[0], PAU_LTE26_M_INX);
		// Retrun Loss
		_0dot1dBToIntegerdotDecimal((INT8U *)&Ptr->Amp_Sts.ReturnLoss, (INT8U *)&Sts->AmpStsRetrunLoss.Lte26_20M_10M_M);
		// Capacity
		Sts->FwdAmpCapability_Lte26_M = ((Ptr->Amp_Sts.Capacity[0] << 8) | Ptr->Amp_Sts.Capacity[1]) / 10;
		// Dc Voltage
		memcpy((INT8U *)&Sts->AmpDcVolt.Lte26_20M_10M_M, 	(INT8U *)&Ptr->Amp_Sts.DcVolt, 2);
		// Vswr	
		memcpy((INT8U *)&Sts->FwdAmpVSWRFail_Lte26_M[0], 	(INT8U *)&Ptr->Amp_Sts.Vswr, 2);

		///////////////////////////////////////////////////////////////////////////////
		// 	Threshold Information
		///////////////////////////////////////////////////////////////////////////////
		_0dot1dBToIntegerdotDecimal((INT8U *)&Ptr->Amp_Threshold.OverTempLmt, 			(INT8U *)&Sts->AmpThresholdOverTempLmt.Lte26_20M_10M_M);
		_0dot1dBToIntegerdotDecimal((INT8U *)&Ptr->Amp_Threshold.OverTempRecoveryLmt, 	(INT8U *)&Sts->AmpThresholdOverTempRecovery.Lte26_20M_10M_M);
		_0dot1dBToIntegerdotDecimal((INT8U *)&Ptr->Amp_Threshold.OverPowerLmt, 			(INT8U *)&Sts->AmpThresholdOverPwrLmt.Lte26_20M_10M_M);
		_0dot1dBToIntegerdotDecimal((INT8U *)&Ptr->Amp_Threshold.ReturnLossLmt, 		(INT8U *)&Sts->AmpThresholdReturnLossLmt.Lte26_20M_10M_M);
		_0dot1dBToIntegerdotDecimal((INT8U *)&Ptr->Amp_Threshold.ReturnLossRecoveryLmt, (INT8U *)&Sts->AmpThresholdReturnLossRecovery.Lte26_20M_10M_M);
		////////////////////////////////////////////////////////////////////////////
		// 	Offset Information
		////////////////////////////////////////////////////////////////////////////
		Sts->FwdPwrOffset.Lte26_20M_10M_M 			= Ptr->Amp_Offset.FwdPwrOffset[1];
	 	Sts->AmpFeedBackPwrOffset.Lte26_20M_10M_M 	= Ptr->Amp_Offset.FeedBack0Offset[1];
	 	// 20M
		Sts->Rvs0InPwrOffset.Lte26_20M_M	 		= RxPwrOffsetCheck((INT8U *)&Ptr->Amp_Offset.Rx0InPwrOffset[0]);
		Sts->Rvs0OutPwrOffset.Lte26_20M_M	 		= RxPwrOffsetCheck((INT8U *)&Ptr->Amp_Offset.Rx0OutPwrOffset[0]);
		// 20M, 10M Common
		memcpy((INT8U *)&Sts->AmpFwdDelayOffset.Lte26_20M_10M_M,  (INT8U *)&Ptr->Amp_Offset.Tx0DelayOffset, 2);
		// 20M
		memcpy((INT8U *)&Sts->AmpRvs0DelayOffset.Lte26_20M_M, (INT8U *)&Ptr->Amp_Offset.Rx0DelayOffset, 2);

	 	// 10M
		Sts->Rvs1InPwrOffset.Lte26_10M_M	 		= RxPwrOffsetCheck((INT8U *)&Ptr->Amp_Offset.Rx1InPwrOffset[0]);
		Sts->Rvs1OutPwrOffset.Lte26_10M_M	 		= RxPwrOffsetCheck((INT8U *)&Ptr->Amp_Offset.Rx1OutPwrOffset[0]);

		//fw_dbgf( D_COM_CK, "M Rvs1InPwrOffset[%d][%d] \n", Ptr->Amp_Offset.Rx1InPwrOffset[0],Ptr->Amp_Offset.Rx1InPwrOffset[1]);
		//fw_dbgf( D_COM_CK, "M Rvs1InPwrOffset[%d] \n", Sts->Rvs1InPwrOffset.Lte26_10M_M);
		// 10M
		memcpy((INT8U *)&Sts->AmpRvs1DelayOffset.Lte26_10M_M, (INT8U *)&Ptr->Amp_Offset.Rx1DelayOffset, 2);
		////////////////////////////////////////////////////////////////////////
		// 	TRx Path  Alarm
		////////////////////////////////////////////////////////////////////////
		// 20M
//2016-11-08		if ( (g_SysSts->AmpSts.AmdStandbyModeStep != AMP_STANDBY_MODE_INIT_CHECK) && 
//2016-11-08		     (g_SysSts->AmpSts.AmdStandbyAmpEnter[PAU_LTE26_M_INX] == ENABLE) )
//2016-11-08		{		
//2016-11-08			Sts->IRoAlm.DrvRvsAmpOnOff_Lte26_20M_M = ENABLE;	//g_SysSts->AmpSts.AmpStandbyModeRvsAmpBpVal[PAU_LTE26_M_INX];
//2016-11-08		}
//2016-11-08		else
//2016-11-08		{
//			Sts->IRoAlm.DrvRvsAmpOnOff_Lte26_20M_M 	= Ptr->Amp_TRxPathAlm.Bit.Rx0PathEn;		//Alarm
//2016-11-08		}	
		//2019-07-09
		if (g_IRoSts->BandSelect_Lte26 == LTE26_BANDSEL_20M_10M)
		{
			g_SysSts->AmpSts.BandSelAmpEnter[PAU_LTE26_S_PATH_INX] = DISABLE;
			g_SysSts->AmpSts.BandSelAmpEnter[PAU_LTE26_M_PATH_INX] = DISABLE;
			g_SysSts->AmpSts.BandSelAmpEnter[PAU_LTE26_10M_S_PATH_INX] = DISABLE;
			g_SysSts->AmpSts.BandSelAmpEnter[PAU_LTE26_10M_M_PATH_INX] = DISABLE;
		}
		else if (g_IRoSts->BandSelect_Lte26 == LTE26_BANDSEL_20M)
		{
			g_SysSts->AmpSts.BandSelAmpEnter[PAU_LTE26_S_PATH_INX] = DISABLE;
			g_SysSts->AmpSts.BandSelAmpEnter[PAU_LTE26_M_PATH_INX] = DISABLE;
			g_SysSts->AmpSts.BandSelAmpEnter[PAU_LTE26_10M_S_PATH_INX] = ENABLE;
			g_SysSts->AmpSts.BandSelAmpEnter[PAU_LTE26_10M_M_PATH_INX] = ENABLE;
		}
		else if (g_IRoSts->BandSelect_Lte26 == LTE26_BANDSEL_10M)
		{
			g_SysSts->AmpSts.BandSelAmpEnter[PAU_LTE26_S_PATH_INX] = ENABLE;
			g_SysSts->AmpSts.BandSelAmpEnter[PAU_LTE26_M_PATH_INX] = ENABLE;
			g_SysSts->AmpSts.BandSelAmpEnter[PAU_LTE26_10M_S_PATH_INX] = DISABLE;
			g_SysSts->AmpSts.BandSelAmpEnter[PAU_LTE26_10M_M_PATH_INX] = DISABLE;
		}		


		//2025 pncr 25-12-03		if (g_SysSts->AmpSts.BandSelAmpEnter[PAU_LTE26_M_PATH_INX] == ENABLE)
		if ((g_SysSts->AmpSts.BandSelAmpEnter[PAU_LTE26_M_PATH_INX] == ENABLE) ||
			(g_SysSts->AmpSts.AmdStandbyAmpEnter[PAU_LTE26_M_INX] == ENABLE) ||
		    (g_SysSts->AmpSts.MimoStandbyAmpEnter[PAU_LTE26_M_INX] == ENABLE) ||
		    (g_SysSts->AmpSts.CellSleepModeEnter[PAU_LTE26_M_INX] == ENABLE) )	
		{		
			Sts->IRoAlm.DrvRvsAmpOnOff_Lte26_20M_M = ENABLE;	
		}
		else
		{
			Sts->IRoAlm.DrvRvsAmpOnOff_Lte26_20M_M 	= Ptr->Amp_TRxPathAlm.Bit.Rx0PathEn;		//Alarm
		}	

		Sts->DrvRvsAmpOnOff_Lte26_20M_M 		= Ptr->Amp_TRxPathAlm.Bit.Rx0PathEn;		//Rx Amp On/Off Status

		if (Ptr->Amp_TRxPathAlm.Bit.Fb0PllAlm || Ptr->Amp_TRxPathAlm.Bit.Rx0PllAlm) 	Sts->IRoAlm.LocalFail_Lte26_20M_M = ALARM;
		else 																			Sts->IRoAlm.LocalFail_Lte26_20M_M = NORMAL;

//		Sts->IRoAlm.FwdAmpFail_Lte26_M = Ptr->Amp_TRxPathAlm.Bit.TxDeviceAlm;
		Sts->IRoAlm.RvsAmpFail_Lte26_20M_M 		= Ptr->Amp_TRxPathAlm.Bit.Rx0DeviceAlm;
		Sts->IRoAlm.RvsOverIn_Lte26_20M_M 		= Ptr->Amp_TRxPathAlm.Bit.Rx0OverInAlm;
		// 10M
//2016-11-08		if ( (g_SysSts->AmpSts.AmdStandbyModeStep != AMP_STANDBY_MODE_INIT_CHECK) && 
//2016-11-08		     (g_SysSts->AmpSts.AmdStandbyAmpEnter[PAU_LTE26_M_INX] == ENABLE) )
//2016-11-08		{		
//2016-11-08			Sts->IRoAlm.DrvRvsAmpOnOff_Lte26_10M_M = ENABLE;	//g_SysSts->AmpSts.AmpStandbyModeRvsAmpBpVal[PAU_LTE26_M_INX];
//2016-11-08		}
//2016-11-08		else
//2016-11-08		{
//			Sts->IRoAlm.DrvRvsAmpOnOff_Lte26_10M_M 	= Ptr->Amp_TRxPathAlm.Bit.Rx1PathEn;		//Alarm
//2016-11-08		}	
		//2025 pncr 25-12-03		if (g_SysSts->AmpSts.BandSelAmpEnter[PAU_LTE26_10M_M_PATH_INX] == ENABLE)
		if ((g_SysSts->AmpSts.BandSelAmpEnter[PAU_LTE26_10M_M_PATH_INX] == ENABLE) ||
			(g_SysSts->AmpSts.AmdStandbyAmpEnter[PAU_LTE26_M_INX] == ENABLE) ||
		    (g_SysSts->AmpSts.MimoStandbyAmpEnter[PAU_LTE26_M_INX] == ENABLE) ||
		    (g_SysSts->AmpSts.CellSleepModeEnter[PAU_LTE26_M_INX] == ENABLE) )	
		{		
			Sts->IRoAlm.DrvRvsAmpOnOff_Lte26_10M_M = ENABLE;	
		}
		else
		{
			Sts->IRoAlm.DrvRvsAmpOnOff_Lte26_10M_M 	= Ptr->Amp_TRxPathAlm.Bit.Rx1PathEn;		//Alarm
		}	
		
		Sts->DrvRvsAmpOnOff_Lte26_10M_M 		= Ptr->Amp_TRxPathAlm.Bit.Rx1PathEn;		//Rx Amp On/Off Status

		if (Ptr->Amp_TRxPathAlm.Bit.Fb0PllAlm || Ptr->Amp_TRxPathAlm.Bit.Rx1PllAlm) 	Sts->IRoAlm.LocalFail_Lte26_10M_M = ALARM;
		else 																			Sts->IRoAlm.LocalFail_Lte26_10M_M = NORMAL;

//		Sts->IRoAlm.FwdAmpFail_Lte26_M = Ptr->Amp_TRxPathAlm.Bit.TxDeviceAlm;
		Sts->IRoAlm.RvsAmpFail_Lte26_10M_M 		= Ptr->Amp_TRxPathAlm.Bit.Rx1DeviceAlm;
		Sts->IRoAlm.RvsOverIn_Lte26_10M_M 		= Ptr->Amp_TRxPathAlm.Bit.Rx1OverInAlm;
		////////////////////////////////////////////////////////////////////////
		// 	TRx Path Status
		////////////////////////////////////////////////////////////////////////
		//TX
		InitAttBackupCtrl(PAU_LTE26_M_INX, Ptr->Amp_TRxPathSts.Tx0Attn);		//2018-11-05 WaveAmp issue Att

		if ( (g_SysSts->AmpSts.TplAttCtrlSetFlag[PAU_LTE26_M_INX] == TRUE) && 		//2020-04-16 20pncr		
			 (Ptr->Amp_TRxPathSts.Tx0TplAttn != g_PauCtrl[PAU_LTE26_M_INX].Amp_TRxPath.Tx0TplAttn) )
		{
			g_SysSts->AmpSts.CurTplAttn[PAU_LTE26_M_INX] = 0xFF;		//Re Control
		}				
		Sts->FwdOutAttn_Lte26_20M_10M_M 		= Ptr->Amp_TRxPathSts.Tx0Attn;
		Sts->FwdOutVariAttn_Lte26_20M_10M_M		= Ptr->Amp_TRxPathSts.Tx0TplAttn;
		Sts->AmpStsTx0TplAttn.Lte26_20M_10M_M 	= Ptr->Amp_TRxPathSts.Tx0TplAttn;
		Sts->AmpFwdOffsetAttn.Lte26_20M_10M_M	= Ptr->Amp_TRxPathSts.Tx0OffsetAttn;
//		Sts->FwdTempAttn.Lte26_M			= Ptr->Amp_TRxPathSts.TxTempAttn;			//2016-07-22 ODU
		//FeedBack
		Sts->AmpFeedBackAtt.Lte26_20M_10M_M 		= Ptr->Amp_TRxPathSts.Fb0Attn;
		Sts->AmpFeedBackTempAtt.Lte26_20M_10M_M 	= Ptr->Amp_TRxPathSts.Fb0TempAttn;
		Sts->AmpFeedBackAttOffset.Lte26_20M_10M_M 	= Ptr->Amp_TRxPathSts.Fb0OffsetAttn;
		memcpy((INT8U *)&Sts->AmpFeedBackPwr.Lte26_20M_10M_M[0], (INT8U *)&Ptr->Amp_TRxPathSts.Fb0Pwr[0], 2);
		//Tx0 Pll Freq x
		//Rx0, 20M
		_0dot1dBToIntegerdotDecimal((INT8U *)&Ptr->Amp_TRxPathSts.Rx0OutPwr, 	(INT8U *)&Sts->Rvs0OutPwr.Lte26_20M_M);
		_0dot1dBToIntegerdotDecimal((INT8U *)&Ptr->Amp_TRxPathSts.Rx0InPwr, 	(INT8U *)&Sts->Rvs0InPwr.Lte26_20M_M);
#if 0	//2021-09-24:11-25			//2021-09-24
		// Rssi
		memcpy((INT8U *)&Sts->Rssi_Lte26_20M_M[0], (INT8U *)&Sts->Rvs0InPwr.Lte26_20M_M[0], 2);
		if (AmpPwrLimitAlarmCheck((INT8U *)&Sts->Rvs0InPwr.Lte26_20M_M[0], (INT8U *)&Sts->Rssi_High_Lte26_20M_M[0], Sts->IRoAlm.Rssi_High_Lte26_20M_M, TRUE) == ALARM)		//Upper Lmt Alarm 
		{
			 memcpy((INT8U *)&Sts->A_Rssi_High_Lte26_20M_M[0], (INT8U *)&Sts->Rvs0InPwr.Lte26_20M_M[0], 2);
		}
		else memcpy((INT8U *)&Sts->N_Rssi_High_Lte26_20M_M[0], (INT8U *)&Sts->Rvs0InPwr.Lte26_20M_M[0], 2);
#endif /* NEVER */
		
		_0dot1dBToIntegerdotDecimal((INT8U *)&Ptr->Amp_TRxPathSts.Rx0AlcLvl, 	(INT8U *)&Sts->Rvs0InALCLvl.Lte26_20M_M);
		_0dot1dBToIntegerdotDecimal((INT8U *)&Ptr->Amp_TRxPathSts.Rx0SDLvl, 	(INT8U *)&Sts->Rvs0SDLvl.Lte26_20M_M);
		Sts->Rvs0Attn.Lte26_20M_M				= Ptr->Amp_TRxPathSts.Rx0Attn;
		Sts->Rvs0OffsetAttn.Lte26_20M_M			= Ptr->Amp_TRxPathSts.Rx0OffsetAttn;
		//Sts->Rvs0TempAttn.Lte26_20M_M			= Ptr->Amp_TRxPathSts.RxTempAttn;			//2016-07-22 ODU
		Sts->AmpStsRvs0AlcAttn.Lte26_20M_M		= Ptr->Amp_TRxPathSts.Rx0AlcAttn;
		Sts->RvsGainBalance_Lte26_20M_M			= Ptr->Amp_TRxPathSts.Rx0GainBalance / 2;	//2016-11-09 Amp 0.5Step	;	//amp 1Step, GUI 1Step
		Sts->Rvs0InALCOnOff.Lte26_20M_M			= Ptr->Amp_TRxPathSts.Rx0AlcOnOff;
		Sts->RvsGainBalanceOnOff.Lte26_20M_M 	= Ptr->Amp_TRxPathSts.Rx0GainBalanceOnOff;	//Step
		// 20M, 10M Common
		memcpy((INT8U *)&Sts->AmpFeedBackPllFreq.Lte26_20M_10M_M, 	(INT8U *)&Ptr->Amp_TRxPathSts.Fb0PllFreq, 4);
		// 20M
		memcpy((INT8U *)&Sts->AmpStsRx0PllFreq.Lte26_20M_M, 		(INT8U *)&Ptr->Amp_TRxPathSts.Rx0PllFreq, 4);
		memcpy((INT8U *)&Sts->AmpStsRx0DetVolt.Lte26_20M_M, 		(INT8U *)&Ptr->Amp_TRxPathSts.Rx0PwrVoltage, 2);
		//Rx0, 10M
		_0dot1dBToIntegerdotDecimal((INT8U *)&Ptr->Amp_TRxPathSts.Rx1OutPwr, 	(INT8U *)&Sts->Rvs1OutPwr.Lte26_10M_M);
		_0dot1dBToIntegerdotDecimal((INT8U *)&Ptr->Amp_TRxPathSts.Rx1InPwr, 	(INT8U *)&Sts->Rvs1InPwr.Lte26_10M_M);
#if 0	//2021-09-24:11-25	//2021-09-24
		// Rssi
		memcpy((INT8U *)&Sts->Rssi_Lte26_10M_M[0], (INT8U *)&Sts->Rvs1InPwr.Lte26_10M_M[0], 2);
		if (AmpPwrLimitAlarmCheck((INT8U *)&Sts->Rvs1InPwr.Lte26_10M_M[0], (INT8U *)&Sts->Rssi_High_Lte26_10M_M[0], Sts->IRoAlm.Rssi_High_Lte26_10M_M, TRUE) == ALARM)		//Upper Lmt Alarm 
		{
			 memcpy((INT8U *)&Sts->A_Rssi_High_Lte26_10M_M[0], (INT8U *)&Sts->Rvs1InPwr.Lte26_10M_M[0], 2);
		}
		else memcpy((INT8U *)&Sts->N_Rssi_High_Lte26_10M_M[0], (INT8U *)&Sts->Rvs1InPwr.Lte26_10M_M[0], 2);
#endif /* NEVER */
		
		_0dot1dBToIntegerdotDecimal((INT8U *)&Ptr->Amp_TRxPathSts.Rx1AlcLvl, 	(INT8U *)&Sts->Rvs1InALCLvl.Lte26_10M_M);
		_0dot1dBToIntegerdotDecimal((INT8U *)&Ptr->Amp_TRxPathSts.Rx1SDLvl, 	(INT8U *)&Sts->Rvs1SDLvl.Lte26_10M_M);
		Sts->Rvs1Attn.Lte26_10M_M				= Ptr->Amp_TRxPathSts.Rx1Attn;
		Sts->Rvs1OffsetAttn.Lte26_10M_M			= Ptr->Amp_TRxPathSts.Rx1OffsetAttn;
		//Sts->Rvs1TempAttn.Lte26_10M_M			= Ptr->Amp_TRxPathSts.Rx1TempAttn;			//2016-07-22 ODU
		Sts->AmpStsRvs1AlcAttn.Lte26_10M_M		= Ptr->Amp_TRxPathSts.Rx1AlcAttn;
		Sts->RvsGainBalance_Lte26_10M_M			= Ptr->Amp_TRxPathSts.Rx1GainBalance / 2;	//2016-11-09 Amp 0.5Step	;	//amp 1Step, GUI 1Step
		Sts->Rvs1InALCOnOff.Lte26_10M_M			= Ptr->Amp_TRxPathSts.Rx1AlcOnOff;
		Sts->RvsGainBalanceOnOff.Lte26_10M_M 	= Ptr->Amp_TRxPathSts.Rx1GainBalanceOnOff;	//Step

		// 20M, 10M Common
		memcpy((INT8U *)&Sts->AmpFeedBackPllFreq.Lte26_20M_10M_M, 	(INT8U *)&Ptr->Amp_TRxPathSts.Fb0PllFreq, 4);
		// 10M
		memcpy((INT8U *)&Sts->AmpStsRx1PllFreq.Lte26_10M_M, 	(INT8U *)&Ptr->Amp_TRxPathSts.Rx1PllFreq, 4);
		memcpy((INT8U *)&Sts->AmpStsRx1DetVolt.Lte26_10M_M, 	(INT8U *)&Ptr->Amp_TRxPathSts.Rx1PwrVoltage, 2);
		//CW 20M
		Sts->CWOnOff_Lte26_20M_M = Ptr->Amp_TRxPathSts.Cw0OnOff;
		memcpy((INT8U *)&Sts->CWFreq_Lte26_20M_M, (INT8U *)&Ptr->Amp_TRxPathSts.Cw0PllFreq, 4);
		//CW 10M
		Sts->CWOnOff_Lte26_10M_M = Ptr->Amp_TRxPathSts.Cw1OnOff;
		memcpy((INT8U *)&Sts->CWFreq_Lte26_10M_M, (INT8U *)&Ptr->Amp_TRxPathSts.Cw1PllFreq, 4);


#if 0
		fw_dbgf( D_PRO_CK, VT_BLUE "Mimo [%d]\n" VT_END, (Ptr->Amp_TRxPathSts.CwPllFreq[0]<<24) |
														(Ptr->Amp_TRxPathSts.CwPllFreq[1]<<16) |
														(Ptr->Amp_TRxPathSts.CwPllFreq[2]<<8) |
														(Ptr->Amp_TRxPathSts.CwPllFreq[3]));	
#endif
#ifdef NEVER
//		Sts->TempCompOnOff.Lte26_M 		= Ptr->Amp_TRxPathSts.TempCompOnOff;	//2016-07-22 ODU
		if (Sts->TempCompOnOff[PAU_LTE26_M_INX] != Ptr->Amp_TRxPathSts.TempCompOnOff)
		{
			g_PauCtrl[PAU_LTE26_M_INX].Amp_TRxPath.TempCompOnOff 	   = Sts->TempCompOnOff[PAU_LTE26_M_INX];
			g_PauCtrl[PAU_LTE26_M_INX].Amp_TRxPath.Flag.TempCompOnOff = SET;
		}
#endif /* NEVER */
		
		g_SysSts->AmpSts.PauSdOnOff[PAU_LTE26_M_INX] 	= Ptr->Amp_TRxPathSts.AutoSDOnOff;
		if (g_IRoSts->AutoSDOnOff != Ptr->Amp_TRxPathSts.AutoSDOnOff)
		{
			g_PauCtrl[PAU_LTE26_M_INX].Amp_TRxPath.AutoSDOnOff = g_IRoSts->AutoSDOnOff;
			g_PauCtrl[PAU_LTE26_M_INX].Amp_TRxPath.Flag.AutoSDOnOff = SET;
		}			
		Sts->AmpAttPairOnOff.Lte26_20M_10M_M			= Ptr->Amp_TRxPathSts.AttnPariOnOff;
		memcpy((INT8U *)&Sts->AmpDlState_Lte26_M[0], 	(INT8U *)&Ptr->Amp_TRxPathSts.AmpFwDlState[0], 2);

		g_SysSts->AmpSts.Pau1stAttnRecv[PAU_LTE26_M_INX] = TRUE;
		
		if(g_SysSts->AmpSts.PauComCheckCnt[PAU_LTE26_M_INX]++ > 2)
		{
			g_SysSts->AmpSts.TPLCheckFalg[PAU_LTE26_M_INX] = TRUE;
		}
	}

	return CheckFlag;
}

//

void PauLinkFailCheck(INT8U AmpInx)
{
//	INT8U NullData = 0;
	INT8U AlarmData = NORMAL;
	ST_IROStsStr 	*Sts  = g_IRoSts;

	switch(AmpInx)
	{
		case PAU_WLTE21_S_INX:
			AlarmData = Sts->IRoAlm.FwdAmpLinkFail_WLte21_S;
		break;
		case PAU_WLTE21_M_INX:
			AlarmData = Sts->IRoAlm.FwdAmpLinkFail_WLte21_M;
		break;
		case PAU_2G_LTE08_S_INX:
			AlarmData = Sts->IRoAlm.FwdAmpLinkFail_2G_Lte08_S;
		break;
		case PAU_LTE08_M_INX:
			AlarmData = Sts->IRoAlm.FwdAmpLinkFail_Lte08_M;
		break;	
		case PAU_LTE18_S_INX:
			AlarmData = Sts->IRoAlm.FwdAmpLinkFail_Lte18_S;
		break;
		case PAU_LTE18_M_INX:
			AlarmData = Sts->IRoAlm.FwdAmpLinkFail_Lte18_M;
		break;		
		case PAU_LTE26_S_INX:
			AlarmData = Sts->IRoAlm.FwdAmpLinkFail_Lte26_S;
		break;
		case PAU_LTE26_M_INX:
			AlarmData = Sts->IRoAlm.FwdAmpLinkFail_Lte26_M;
		break;
	
		default:
			if (DebugCheckFunc(DEBUG_3TH_AMP_ETC, DEBUG_2ND_TX_ENABLE)) fw_dbgf( D_POLL, VT_RED "Amp AmpInx Error\n" VT_END, AmpInx);
		return ;
	}

	//fw_dbgf("PauLinkFailCnt[%d] =[%d]\n",ID,PauLinkFailCnt[ID]);

	//fw_dbgf( D_POLL, VT_YELLOW "PauLinkFailCnt[%d] = [%d]\n" VT_END, AmpInx, g_SysSts->AmpSts.PauLinkFailCnt[AmpInx]);
	
	if(++g_SysSts->AmpSts.PauLinkFailCnt[AmpInx] > AMP_LINK_FIAL_CNT)		//2016-09-02	25)//10)
	{
		g_SysSts->AmpSts.PauLinkFailCnt[AmpInx] = AMP_LINK_FIAL_CNT+1;		//2016-09-02	26;//11;

		AlarmData = ALARM;
		g_SysSts->AmpSts.PauLinkRecoveryCnt[AmpInx] = 5;
	}
	else  if(g_SysSts->AmpSts.PauLinkFailCnt[AmpInx] == 20)//7)
	{
		//AMP HW Reset
		g_PauCtrl[AmpInx].Amp_Ctrl.Flag.AmpReset = SET;
#if 0	//2016-07-21
		ExpioBitRst(ResetPin); 		// Off
		sys_sleep(700L);
		ExpioBitSet(ResetPin); 		// ON
#endif
		if (DebugCheckFunc(DEBUG_3TH_AMP_ETC, DEBUG_2ND_TX_ENABLE)) fw_dbgf( D_POLL, VT_RED "Amp[%d] Reset\n" VT_END, AmpInx);
		//2016-07-21	AmpResetInitSet(AmpInx, FALSE);
		//2016-07-21	DecPauSendCnt(AmpInx);
		//USART1Printf("AMP Rest[%d]\n",ID);
	}
	else
	{
		//AlarmData = Normal;
		
		if(g_SysSts->AmpSts.PauLinkFailCnt[AmpInx] < 2)
		{
			if((g_SysSts->AmpSts.PauLinkRecoveryCnt[AmpInx]) == 0)
			{
				AlarmData = NORMAL;
			}
			else
			{
				g_SysSts->AmpSts.PauLinkRecoveryCnt[AmpInx]--;
			}
		}
		else
		{
			g_SysSts->AmpSts.PauLinkRecoveryCnt[AmpInx] = 3;//5;
		}
	}

	//2016-09-09 Link Fail Rsps No Check
	if (AlarmData == ALARM) g_SysSts->AmpSts.MdlCtrlFlag[AmpInx] = FALSE;
	
	switch(AmpInx)
	{
		case PAU_WLTE21_S_INX:
			Sts->IRoAlm.FwdAmpLinkFail_WLte21_S = AlarmData;
		break;
		case PAU_WLTE21_M_INX:
			Sts->IRoAlm.FwdAmpLinkFail_WLte21_M = AlarmData;
		break;
		case PAU_2G_LTE08_S_INX:
			Sts->IRoAlm.FwdAmpLinkFail_2G_Lte08_S = AlarmData;
		break;
		case PAU_LTE08_M_INX:
			Sts->IRoAlm.FwdAmpLinkFail_Lte08_M = AlarmData;
		break;	
		case PAU_LTE18_S_INX:
			Sts->IRoAlm.FwdAmpLinkFail_Lte18_S = AlarmData;
		break;
		case PAU_LTE18_M_INX:
			Sts->IRoAlm.FwdAmpLinkFail_Lte18_M = AlarmData;
		break;		
		case PAU_LTE26_S_INX:
			Sts->IRoAlm.FwdAmpLinkFail_Lte26_S = AlarmData;
		break;
		case PAU_LTE26_M_INX:
			Sts->IRoAlm.FwdAmpLinkFail_Lte26_M = AlarmData;
		break;
	}

	if (AlarmData == ALARM)
	{
		g_SysSts->AmpSts.Pau1stRecv[AmpInx] = FALSE;
		g_SysSts->AmpSts.Pau1stAttnRecv[AmpInx] = FALSE;
		
		//Pau1stApdRecv[ID] = FALSE;
		//Pau1stApdRecvCnt[ID] = FALSE;
	}
}

void PauLinkFailRst(INT8U AmpInx, INT8U recvID)
{
	switch(AmpInx)
	{
		case PAU_WLTE21_S_INX:
			if (recvID == PAU_IRO_W_L21_DST_ID) g_SysSts->AmpSts.PauLinkFailCnt[PAU_WLTE21_S_INX] = 0;
		break; 
		case PAU_WLTE21_M_INX:
			if (recvID == PAU_IRO_W_L21_DST_ID) g_SysSts->AmpSts.PauLinkFailCnt[PAU_WLTE21_M_INX] = 0;
		break; 
		case PAU_2G_LTE08_S_INX:
			if (recvID == PAU_IRO_CDMA_L08_DST_ID) g_SysSts->AmpSts.PauLinkFailCnt[PAU_2G_LTE08_S_INX] = 0;
		break; 
		case PAU_LTE08_M_INX:
			if (recvID == PAU_IRO_CDMA_L08_DST_ID) g_SysSts->AmpSts.PauLinkFailCnt[PAU_LTE08_M_INX] = 0;
		break; 
		case PAU_LTE18_S_INX:
			if (recvID == PAU_IRO_L18_DST_ID) g_SysSts->AmpSts.PauLinkFailCnt[PAU_LTE18_S_INX] = 0;
		break; 
		case PAU_LTE18_M_INX:
			if (recvID == PAU_IRO_L18_DST_ID) g_SysSts->AmpSts.PauLinkFailCnt[PAU_LTE18_M_INX] = 0;
		break; 		
		case PAU_LTE26_S_INX:
			if (recvID == PAU_IRO_L26_DST_ID) g_SysSts->AmpSts.PauLinkFailCnt[PAU_LTE26_S_INX] = 0;
		break; 
		case PAU_LTE26_M_INX:
			if (recvID == PAU_IRO_L26_DST_ID) g_SysSts->AmpSts.PauLinkFailCnt[PAU_LTE26_M_INX] = 0;
		break; 
		
	}
}

//2021-09-24:11-25	#define RSSI_DEFAULT_VALUE	0x9C	//-100		//2021-09-24

void AmpAlarmClearCheck(INT8U AmpInx)
{
	ST_IROStsStr 	*Sts  = g_IRoSts;
	
	switch(AmpInx)
	{
		case PAU_WLTE21_S_INX:
			if (AmpUseFlagReturnFunc(AmpInx) == _UNUSE)
			{
				Sts->IRoAlm.FwdAmpDeviceFail_WLte21_S	= NORMAL;
				Sts->IRoAlm.FwdAmpDCFail_WLte21_S		= NORMAL;
				Sts->IRoAlm.FwdAmpLinkFail_WLte21_S 	= NORMAL;
				Sts->IRoAlm.FwdAmpOvrPwrFail_WLte21_S 	= NORMAL;
				Sts->IRoAlm.FwdAmpOnOff_WLte21_S		= NORMAL;
				Sts->IRoAlm.FwdAmpVSWRFail_WLte21_S 	= NORMAL;
				Sts->IRoAlm.FwdAmpHighTempFail_WLte21_S	= NORMAL;

//2016-11-15				Sts->IRoAlm.FwdAmpFail_WLte21_S			= NORMAL;
				Sts->IRoAlm.RvsAmpFail_WLte21_S			= NORMAL;
				Sts->IRoAlm.DrvRvsAmpOnOff_WLte21_S 	= NORMAL;
				Sts->IRoAlm.LocalFail_WLte21_S 			= NORMAL;

				Sts->IRoAlm.DpdMdlAlm_WLte21_S 			= NORMAL;
				Sts->IRoAlm.RvsOverIn_WLte21_S 			= NORMAL;
				
				PauLinkFailRst(PAU_WLTE21_S_INX, PAU_IRO_W_L21_DST_ID);
				Sts->IRoAlm.FwdAmpLinkFail_WLte21_S = NORMAL;

				if (Get_EsgModeSts(PAU_WLTE21_S_INX) != TRUE)	//2025 pncr 26-01-14
				{
					Sts->FwdAmpOffCase_WLte21_S = 0;
				}

				Sts->ModuleTemp[PAU_WLTE21_S_INX] = 0;

				Sts->FwdPwr_WLte21_S[0] = 0;
				Sts->FwdPwr_WLte21_S[1] = 0;	

				Sts->FwdCalPwr_3G_S[0] = 0;
				Sts->FwdCalPwr_3G_S[1] = 0;
				Sts->FwdCalPwr_Lte21_S[0] = 0;	
				Sts->FwdCalPwr_Lte21_S[1] = 0;	
				
				Sts->RvsGainBalanceOnOff.WLte21_S = DISABLE;	//2018-05-29 2018 PNCR	

				//2021-09-24:11-25	Sts->Rssi_WLte21_S[0] = RSSI_DEFAULT_VALUE;	//-100dbm //2021-09-24
				//2021-09-24:11-25	Sts->Rssi_WLte21_S[1] = 0x00;				//-100dbm //2021-09-24
					
			}

			if ((g_IRoSts->Lte21SisoUse != _USE) &&	(g_IRoSts->Lte21MimoUse != _USE))	//2017-01-24 tnl
			{
				Sts->IRoAlm.DelayMeasreFail_Lte21_S 	= NORMAL;
			}
		break; 

		case PAU_WLTE21_M_INX:
			if (AmpUseFlagReturnFunc(AmpInx) == _UNUSE)
			{
				Sts->IRoAlm.FwdAmpDeviceFail_WLte21_M	= NORMAL;
				Sts->IRoAlm.FwdAmpDCFail_WLte21_M		= NORMAL;
				Sts->IRoAlm.FwdAmpLinkFail_WLte21_M 	= NORMAL;
				Sts->IRoAlm.FwdAmpOvrPwrFail_WLte21_M 	= NORMAL;
				Sts->IRoAlm.FwdAmpOnOff_WLte21_M		= NORMAL;
				Sts->IRoAlm.FwdAmpVSWRFail_WLte21_M 	= NORMAL;
				Sts->IRoAlm.FwdAmpHighTempFail_WLte21_M	= NORMAL;

//2016-11-15				Sts->IRoAlm.FwdAmpFail_WLte21_M			= NORMAL;
				Sts->IRoAlm.RvsAmpFail_WLte21_M			= NORMAL;
				Sts->IRoAlm.DrvRvsAmpOnOff_WLte21_M 	= NORMAL;
				Sts->IRoAlm.LocalFail_WLte21_M 			= NORMAL;

				Sts->IRoAlm.DpdMdlAlm_WLte21_M 			= NORMAL;
				Sts->IRoAlm.RvsOverIn_WLte21_M 			= NORMAL;
				
				PauLinkFailRst(PAU_WLTE21_M_INX, PAU_IRO_W_L21_DST_ID);
				Sts->IRoAlm.FwdAmpLinkFail_WLte21_M = NORMAL;

				if (Get_EsgModeSts(PAU_WLTE21_M_INX) != TRUE)	//2025 pncr 26-01-14
				{
					Sts->FwdAmpOffCase_WLte21_M = 0;
				}				

				Sts->ModuleTemp[PAU_WLTE21_M_INX] = 0;

				Sts->FwdPwr_WLte21_M[0] = 0;
				Sts->FwdPwr_WLte21_M[1] = 0;		

				Sts->FwdCalPwr_3G_M[0] = 0;
				Sts->FwdCalPwr_3G_M[1] = 0;
				Sts->FwdCalPwr_Lte21_M[0] = 0;	
				Sts->FwdCalPwr_Lte21_M[1] = 0;	

				Sts->RvsGainBalanceOnOff.WLte21_M = DISABLE;	//2018-05-29 2018 PNCR	

				if (Get_EsgModeSts(PAU_WLTE21_M_INX) != TRUE)	//2025 pncr 26-01-14
				{
					g_SysSts->AmpSts.MimoStandbyAmpEnter[PAU_WLTE21_M_INX] = DISABLE;	//2019-10-22 AMP,Mimo Standby mode
				}
				//2021-09-24:11-25	Sts->Rssi_WLte21_M[0] = RSSI_DEFAULT_VALUE;	//-100dbm //2021-09-24
				//2021-09-24:11-25	Sts->Rssi_WLte21_M[1] = 0x00;				//-100dbm //2021-09-24
			}
		break; 
		case PAU_2G_LTE08_S_INX:
			if (AmpUseFlagReturnFunc(AmpInx) == _UNUSE)
			{
				Sts->IRoAlm.FwdAmpDeviceFail_2G_Lte08_S	= NORMAL;
				Sts->IRoAlm.FwdAmpDCFail_2G_Lte08_S		= NORMAL;
				Sts->IRoAlm.FwdAmpLinkFail_2G_Lte08_S 	= NORMAL;
				Sts->IRoAlm.FwdAmpOvrPwrFail_2G_Lte08_S = NORMAL;
				Sts->IRoAlm.FwdAmpOnOff_2G_Lte08_S		= NORMAL;
				Sts->IRoAlm.FwdAmpVSWRFail_2G_Lte08_S 	= NORMAL;
				Sts->IRoAlm.FwdAmpHighTempFail_2G_Lte08_S	= NORMAL;

//2016-11-15				Sts->IRoAlm.FwdAmpFail_2G_Lte08_S			= NORMAL;
				Sts->IRoAlm.RvsAmpFail_2G_Lte08_S			= NORMAL;
				Sts->IRoAlm.DrvRvsAmpOnOff_2G_Lte08_S 		= NORMAL;
				Sts->IRoAlm.LocalFail_2G_Lte08_S 			= NORMAL;

				Sts->IRoAlm.DpdMdlAlm_2G_Lte08_S 			= NORMAL;
				Sts->IRoAlm.RvsOverIn_2G_Lte08_S 			= NORMAL;
				
				PauLinkFailRst(PAU_2G_LTE08_S_INX, PAU_IRO_CDMA_L08_DST_ID);
				Sts->IRoAlm.FwdAmpLinkFail_2G_Lte08_S = NORMAL;

				if (Get_EsgModeSts(PAU_2G_LTE08_S_INX) != TRUE)	//2025 pncr 26-01-14
				{
					Sts->FwdAmpOffCase_2G_Lte08_S = 0;
				}
				
				Sts->ModuleTemp[PAU_2G_LTE08_S_INX] = 0;

				Sts->FwdPwr_2G_Lte08_S[0] = 0;
				Sts->FwdPwr_2G_Lte08_S[1] = 0;	

				Sts->FwdCalPwr_2G[0] = 0;	
				Sts->FwdCalPwr_2G[1] = 0;	

				Sts->FwdCalPwr_Lte08_S[0] = 0;	
				Sts->FwdCalPwr_Lte08_S[1] = 0;	
				
				Sts->RvsGainBalanceOnOff._2G_Lte08_S = DISABLE;	//2018-05-29 2018 PNCR	

				//2021-09-24:11-25	Sts->Rssi_Lte08_S[0] = RSSI_DEFAULT_VALUE;	//-100dbm //2021-09-24
				//2021-09-24:11-25	Sts->Rssi_Lte08_S[1] = 0x00;				//-100dbm //2021-09-24
				
			}
			if ((g_IRoSts->Lte08SisoUse != _USE) && (g_IRoSts->Lte08MimoUse != _USE) )		//2017-01-24 tnl
			{
				Sts->IRoAlm.DelayMeasreFail_Lte08_S 	= NORMAL;
			}
			
		break; 

		case PAU_LTE08_M_INX:
			if (AmpUseFlagReturnFunc(AmpInx) == _UNUSE)
			{
				Sts->IRoAlm.FwdAmpDeviceFail_Lte08_M	= NORMAL;
				Sts->IRoAlm.FwdAmpDCFail_Lte08_M		= NORMAL;
				Sts->IRoAlm.FwdAmpLinkFail_Lte08_M 		= NORMAL;
				Sts->IRoAlm.FwdAmpOvrPwrFail_Lte08_M 	= NORMAL;
				Sts->IRoAlm.FwdAmpOnOff_Lte08_M			= NORMAL;
				Sts->IRoAlm.FwdAmpVSWRFail_Lte08_M 		= NORMAL;
				Sts->IRoAlm.FwdAmpHighTempFail_Lte08_M	= NORMAL;

//2016-11-15				Sts->IRoAlm.FwdAmpFail_Lte08_M			= NORMAL;
				Sts->IRoAlm.RvsAmpFail_Lte08_M			= NORMAL;
				Sts->IRoAlm.DrvRvsAmpOnOff_Lte08_M 		= NORMAL;
				Sts->IRoAlm.LocalFail_Lte08_M 			= NORMAL;

				Sts->IRoAlm.DpdMdlAlm_Lte08_M 			= NORMAL;
				Sts->IRoAlm.RvsOverIn_Lte08_M 			= NORMAL;
				
				PauLinkFailRst(PAU_LTE08_M_INX, PAU_IRO_CDMA_L08_DST_ID);
				Sts->IRoAlm.FwdAmpLinkFail_Lte08_M = NORMAL;

				if (Get_EsgModeSts(PAU_LTE08_M_INX) != TRUE)	//2025 pncr 26-01-14
				{
					Sts->FwdAmpOffCase_Lte08_M = 0;
				}
				
				Sts->ModuleTemp[PAU_LTE08_M_INX] = 0;

				Sts->FwdPwr_Lte08_M[0] = 0;	
				Sts->FwdPwr_Lte08_M[1] = 0;	

				Sts->RvsGainBalanceOnOff.Lte08_M = DISABLE;	//2018-05-29 2018 PNCR	

				if (Get_EsgModeSts(PAU_LTE08_M_INX) != TRUE)	//2025 pncr 26-01-14
				{
					g_SysSts->AmpSts.MimoStandbyAmpEnter[PAU_LTE08_M_INX] = DISABLE;	//2019-10-22 AMP,Mimo Standby mode
				}
				//2021-09-24:11-25	Sts->Rssi_Lte08_M[0] = RSSI_DEFAULT_VALUE;	//-100dbm //2021-09-24
				//2021-09-24:11-25	Sts->Rssi_Lte08_M[1] = 0x00;				//-100dbm //2021-09-24
			}
		break; 
		case PAU_LTE26_S_INX:
			if (AmpUseFlagReturnFunc(AmpInx) == _UNUSE) 
			{
				Sts->IRoAlm.FwdAmpDeviceFail_Lte26_S	= NORMAL;
				Sts->IRoAlm.FwdAmpDCFail_Lte26_S		= NORMAL;
				Sts->IRoAlm.FwdAmpLinkFail_Lte26_S 		= NORMAL;
				Sts->IRoAlm.FwdAmpOvrPwrFail_Lte26_S 	= NORMAL;
				Sts->IRoAlm.FwdAmpOnOff_Lte26_S			= NORMAL;
				Sts->IRoAlm.FwdAmpVSWRFail_Lte26_S 		= NORMAL;
				Sts->IRoAlm.FwdAmpHighTempFail_Lte26_S	= NORMAL;

				Sts->IRoAlm.RvsAmpFail_Lte26_20M_S		= NORMAL;		//2017-01-24 tnl
				Sts->IRoAlm.DrvRvsAmpOnOff_Lte26_20M_S 	= NORMAL;
				Sts->IRoAlm.LocalFail_Lte26_20M_S 		= NORMAL;

				Sts->IRoAlm.RvsAmpFail_Lte26_10M_S		= NORMAL;		//2016-05-24
				Sts->IRoAlm.DrvRvsAmpOnOff_Lte26_10M_S 	= NORMAL;		//2016-05-24
				Sts->IRoAlm.LocalFail_Lte26_10M_S 		= NORMAL;		//2016-05-24

				Sts->IRoAlm.DpdMdlAlm_Lte26_S 			= NORMAL;
				Sts->IRoAlm.RvsOverIn_Lte26_20M_S 		= NORMAL;
				Sts->IRoAlm.RvsOverIn_Lte26_10M_S		= NORMAL;		//2016-05-24	
				
				PauLinkFailRst(PAU_LTE26_S_INX, PAU_IRO_L26_DST_ID);
				Sts->IRoAlm.FwdAmpLinkFail_Lte26_S = NORMAL;

				if (Get_EsgModeSts(PAU_LTE26_S_INX) != TRUE)	//2025 pncr 26-01-14
				{
					Sts->FwdAmpOffCase_Lte26_S = 0;
				}

				Sts->ModuleTemp[PAU_LTE26_S_INX] = 0;
				//2016-05-24
				Sts->FwdPwr_Lte26_20M_10M_S[0] = 0;
				Sts->FwdPwr_Lte26_20M_10M_S[1] = 0;		

				Sts->FwdCalPwr_Lte26_20M_S[0] = 0;
				Sts->FwdCalPwr_Lte26_20M_S[1] = 0;		

				Sts->FwdCalPwr_Lte26_10M_S[0] = 0;
				Sts->FwdCalPwr_Lte26_10M_S[1] = 0;	
				//
				Sts->RvsGainBalanceOnOff.Lte26_20M_S = DISABLE;	//2018-05-29 2018 PNCR	
				Sts->RvsGainBalanceOnOff.Lte26_10M_S = DISABLE;	//2018-05-29 2018 PNCR	

				//2021-09-24:11-25	Sts->Rssi_Lte26_20M_S[0] = RSSI_DEFAULT_VALUE;	//-100dbm //2021-09-24
				//2021-09-24:11-25	Sts->Rssi_Lte26_20M_S[1] = 0x00;				//-100dbm //2021-09-24
				//2021-09-24:11-25	Sts->Rssi_Lte26_10M_S[0] = RSSI_DEFAULT_VALUE;	//-100dbm //2021-09-24
				//2021-09-24:11-25	Sts->Rssi_Lte26_10M_S[1] = 0x00;				//-100dbm //2021-09-24

				if ((g_IRoSts->Lte26SisoUse != _USE) && (g_IRoSts->Lte26MimoUse != _USE) )		//2017-01-24 tnl
				{
					Sts->IRoAlm.DelayMeasreFail_Lte26_S 	= NORMAL;	//2017-01-24 tnl
				}
				
			}
		break; 		


		case PAU_LTE26_M_INX:
			if (AmpUseFlagReturnFunc(AmpInx) == _UNUSE) 
			{
				Sts->IRoAlm.FwdAmpDeviceFail_Lte26_M	= NORMAL;
				Sts->IRoAlm.FwdAmpDCFail_Lte26_M		= NORMAL;
				Sts->IRoAlm.FwdAmpLinkFail_Lte26_M 		= NORMAL;
				Sts->IRoAlm.FwdAmpOvrPwrFail_Lte26_M 	= NORMAL;
				Sts->IRoAlm.FwdAmpOnOff_Lte26_M			= NORMAL;
				Sts->IRoAlm.FwdAmpVSWRFail_Lte26_M 		= NORMAL;
				Sts->IRoAlm.FwdAmpHighTempFail_Lte26_M	= NORMAL;

				Sts->IRoAlm.RvsAmpFail_Lte26_20M_M		= NORMAL;
				Sts->IRoAlm.DrvRvsAmpOnOff_Lte26_20M_M 	= NORMAL;
				Sts->IRoAlm.LocalFail_Lte26_20M_M 		= NORMAL;

				Sts->IRoAlm.RvsAmpFail_Lte26_10M_M		= NORMAL;		//2016-05-24
				Sts->IRoAlm.DrvRvsAmpOnOff_Lte26_10M_M  = NORMAL;		//2016-05-24
				Sts->IRoAlm.LocalFail_Lte26_10M_M 		= NORMAL;		//2016-05-24

				Sts->IRoAlm.DpdMdlAlm_Lte26_M 			= NORMAL;
				Sts->IRoAlm.RvsOverIn_Lte26_20M_M 		= NORMAL;
				Sts->IRoAlm.RvsOverIn_Lte26_10M_M 		= NORMAL;		//2016-05-24
				
				PauLinkFailRst(PAU_LTE26_M_INX, PAU_IRO_L26_DST_ID);
				Sts->IRoAlm.FwdAmpLinkFail_Lte26_M = NORMAL;

				if (Get_EsgModeSts(PAU_LTE26_M_INX) != TRUE)	//2025 pncr 26-01-14
				{
					Sts->FwdAmpOffCase_Lte26_M = 0;
				}				

				Sts->ModuleTemp[PAU_LTE26_M_INX] = 0;

				//2016-05-24
				Sts->FwdPwr_Lte26_20M_10M_M[0] = 0;
				Sts->FwdPwr_Lte26_20M_10M_M[1] = 0;	

				Sts->FwdCalPwr_Lte26_20M_M[0] = 0;
				Sts->FwdCalPwr_Lte26_20M_M[1] = 0;	

				Sts->FwdCalPwr_Lte26_10M_M[0] = 0;
				Sts->FwdCalPwr_Lte26_10M_M[1] = 0;	
				Sts->RvsGainBalanceOnOff.Lte26_20M_M = DISABLE;	//2018-05-29 2018 PNCR	
				Sts->RvsGainBalanceOnOff.Lte26_10M_M = DISABLE;	//2018-05-29 2018 PNCR	

				if (Get_EsgModeSts(PAU_LTE26_M_INX) != TRUE)	//2025 pncr 26-01-14
				{
					g_SysSts->AmpSts.MimoStandbyAmpEnter[PAU_LTE26_M_INX] = DISABLE;	//2019-10-22 AMP,Mimo Standby mode
				}
				//2021-09-24:11-25	Sts->Rssi_Lte26_20M_M[0] = RSSI_DEFAULT_VALUE;	//-100dbm //2021-09-24
				//2021-09-24:11-25	Sts->Rssi_Lte26_20M_M[1] = 0x00;				//-100dbm //2021-09-24
				//2021-09-24:11-25	Sts->Rssi_Lte26_10M_M[0] = RSSI_DEFAULT_VALUE;	//-100dbm //2021-09-24
				//2021-09-24:11-25	Sts->Rssi_Lte26_10M_M[1] = 0x00;				//-100dbm //2021-09-24
			}
		break; 		

		//2017-01-24 tnl
		case PAU_LTE18_S_INX:
			if (AmpUseFlagReturnFunc(AmpInx) == _UNUSE)
			{
				Sts->IRoAlm.FwdAmpDeviceFail_Lte18_S	= NORMAL;
				Sts->IRoAlm.FwdAmpDCFail_Lte18_S		= NORMAL;
				Sts->IRoAlm.FwdAmpLinkFail_Lte18_S 	= NORMAL;
				Sts->IRoAlm.FwdAmpOvrPwrFail_Lte18_S 	= NORMAL;
				Sts->IRoAlm.FwdAmpOnOff_Lte18_S		= NORMAL;
				Sts->IRoAlm.FwdAmpVSWRFail_Lte18_S 	= NORMAL;
				Sts->IRoAlm.FwdAmpHighTempFail_Lte18_S	= NORMAL;

//2016-11-15				Sts->IRoAlm.FwdAmpFail_Lte18_S			= NORMAL;
				Sts->IRoAlm.RvsAmpFail_Lte18_S			= NORMAL;
				Sts->IRoAlm.DrvRvsAmpOnOff_Lte18_S 	= NORMAL;
				Sts->IRoAlm.LocalFail_Lte18_S 			= NORMAL;

				Sts->IRoAlm.DpdMdlAlm_Lte18_S 			= NORMAL;
				Sts->IRoAlm.RvsOverIn_Lte18_S 			= NORMAL;
				
				PauLinkFailRst(PAU_LTE18_S_INX, PAU_IRO_L18_DST_ID);
				Sts->IRoAlm.FwdAmpLinkFail_Lte18_S = NORMAL;

				if (Get_EsgModeSts(PAU_LTE18_S_INX) != TRUE)	//2025 pncr 26-01-14
				{
					Sts->FwdAmpOffCase_Lte18_S = 0;
				}					

				Sts->ModuleTemp[PAU_LTE18_S_INX] = 0;

				Sts->FwdPwr_Lte18_S[0] = 0;
				Sts->FwdPwr_Lte18_S[1] = 0;	

				Sts->RvsGainBalanceOnOff.Lte18_S = DISABLE;	//2018-05-29 2018 PNCR	

				//2021-09-24:11-25	Sts->Rssi_Lte18_S[0] = RSSI_DEFAULT_VALUE;	//-100dbm //2021-09-24
				//2021-09-24:11-25	Sts->Rssi_Lte18_S[1] = 0x00;				//-100dbm //2021-09-24
				if ((g_IRoSts->Lte18SisoUse != _USE) && (g_IRoSts->Lte18MimoUse != _USE) )		//2017-01-24 tnl
				{
					Sts->IRoAlm.DelayMeasreFail_Lte18_S 	= NORMAL;			//2017-01-24 tnl
				}				
			}
		break; 

		case PAU_LTE18_M_INX:
			if (AmpUseFlagReturnFunc(AmpInx) == _UNUSE)
			{
				Sts->IRoAlm.FwdAmpDeviceFail_Lte18_M	= NORMAL;
				Sts->IRoAlm.FwdAmpDCFail_Lte18_M		= NORMAL;
				Sts->IRoAlm.FwdAmpLinkFail_Lte18_M 	= NORMAL;
				Sts->IRoAlm.FwdAmpOvrPwrFail_Lte18_M 	= NORMAL;
				Sts->IRoAlm.FwdAmpOnOff_Lte18_M		= NORMAL;
				Sts->IRoAlm.FwdAmpVSWRFail_Lte18_M 	= NORMAL;
				Sts->IRoAlm.FwdAmpHighTempFail_Lte18_M	= NORMAL;

//2016-11-15				Sts->IRoAlm.FwdAmpFail_Lte18_M			= NORMAL;
				Sts->IRoAlm.RvsAmpFail_Lte18_M			= NORMAL;
				Sts->IRoAlm.DrvRvsAmpOnOff_Lte18_M 	= NORMAL;
				Sts->IRoAlm.LocalFail_Lte18_M 			= NORMAL;

				Sts->IRoAlm.DpdMdlAlm_Lte18_M 			= NORMAL;
				Sts->IRoAlm.RvsOverIn_Lte18_M 			= NORMAL;
				
				PauLinkFailRst(PAU_LTE18_M_INX, PAU_IRO_L18_DST_ID);
				Sts->IRoAlm.FwdAmpLinkFail_Lte18_M = NORMAL;

				if (Get_EsgModeSts(PAU_LTE18_M_INX) != TRUE)	//2025 pncr 26-01-14
				{
					Sts->FwdAmpOffCase_Lte18_M = 0;
				}				

				Sts->ModuleTemp[PAU_LTE18_M_INX] = 0;

				Sts->FwdPwr_Lte18_M[0] = 0;
				Sts->FwdPwr_Lte18_M[1] = 0;		
				
				Sts->RvsGainBalanceOnOff.Lte18_M = DISABLE;	//2018-05-29 2018 PNCR	

				if (Get_EsgModeSts(PAU_LTE18_M_INX) != TRUE)	//2025 pncr 26-01-14
				{
					g_SysSts->AmpSts.MimoStandbyAmpEnter[PAU_LTE18_M_INX] = DISABLE;	//2019-10-22 AMP,Mimo Standby mode
				}
				//2021-09-24:11-25	Sts->Rssi_Lte18_M[0] = RSSI_DEFAULT_VALUE;	//-100dbm //2021-09-24
				//2021-09-24:11-25	Sts->Rssi_Lte18_M[1] = 0x00;				//-100dbm //2021-09-24
			}
		break; 
		//
	}
}


INT8U PayloadAmpUseFlagReturnFunc(INT8U PayLoadInx)
{
	ST_IROStsStr 	*Sts  = g_IRoSts;

	switch(PayLoadInx)
	{
		case PAYLOAD_3G_S:
			if (Sts->WcdmaUse == _USE) return _USE;
		break; 

		case PAYLOAD_LTE21_S:
			if (Sts->Lte21SisoUse == _USE) return _USE;
		break; 
		case PAYLOAD_2G_S:
			if (Sts->CdmaUse == _USE) return _USE;
		break; 
		case PAYLOAD_LTE08_S:
			if (Sts->Lte08SisoUse == _USE) return _USE;
		break; 
		case PAYLOAD_LTE18_S:
			if (Sts->Lte18SisoUse == _USE) return _USE;
		break; 
		case PAYLOAD_LTE26_20M_S:
			if (g_IRoSts->Lte26SisoUse == _USE)
			{
				if (g_IRoSts->BandSelect_Lte26 == LTE26_BANDSEL_10M)  return _UNUSE;
				else 												  return _USE;
			}	
		break;
		case PAYLOAD_LTE26_10M_S:
			if (g_IRoSts->Lte26SisoUse == _USE)
			{
				if (g_IRoSts->BandSelect_Lte26 == LTE26_BANDSEL_20M)  return _UNUSE;
				else 												  return _USE;
			}	
		break; 


		
		case PAYLOAD_3G_M:
			if (Sts->Lte21MimoUse != _USE)
			{
				return _USE;
			}
			else
			{
				if (g_SysSts->WcdmaMimoUse == _USE) return _USE;
			}
		break; 
		
		case PAYLOAD_LTE21_M:
			if (Sts->Lte21MimoUse == _USE) return _USE;
		break; 
		case PAYLOAD_LTE08_M:
			if (Sts->Lte08MimoUse == _USE) return _USE;
		break; 
		case PAYLOAD_LTE18_M:
			if (Sts->Lte18MimoUse == _USE) return _USE;
		break; 
		case PAYLOAD_LTE26_20M_M:
			if (GetiRoRcuType() != __MiBOS_IRO_MIMO) return _UNUSE;
			if (g_IRoSts->Lte26MimoUse == _USE)
			{
				if (g_IRoSts->BandSelect_Lte26 == LTE26_BANDSEL_10M) return _UNUSE;
				else 												 return _USE;
			}				
		break;
		case PAYLOAD_LTE26_10M_M:
			if (GetiRoRcuType() != __MiBOS_IRO_MIMO) return _UNUSE;
			if (g_IRoSts->Lte26MimoUse == _USE)
			{
				if (g_IRoSts->BandSelect_Lte26 == LTE26_BANDSEL_20M) return _UNUSE;
				else 												 return _USE;
			}				
		break; 		
	}

	return _USE;
}

INT8U AmpUseFlagReturnFunc(INT8U AmpInx)
{
	switch(AmpInx)
	{
		case PAU_WLTE21_S_INX:
			if ((g_IRoSts->WcdmaUse == _USE) || (g_IRoSts->Lte21SisoUse == _USE)) return _USE;
		break; 
		case PAU_2G_LTE08_S_INX:
			if ((g_IRoSts->CdmaUse == _USE) || (g_IRoSts->Lte08SisoUse == _USE)) return _USE;
		break; 
		case PAU_LTE18_S_INX:
			if (g_IRoSts->Lte18SisoUse == _USE) return _USE;
		break; 
		case PAU_LTE26_S_INX:
			if (g_IRoSts->Lte26SisoUse == _USE) return _USE;
		break; 
		case PAU_WLTE21_M_INX:
			if (g_IRoSts->Lte21MimoUse == _USE) return _USE;
		break; 
		case PAU_LTE08_M_INX:
			if (g_IRoSts->Lte08MimoUse == _USE) return _USE;
		break; 
		case PAU_LTE18_M_INX:
			if (g_IRoSts->Lte18MimoUse == _USE) return _USE;
		break; 
		case PAU_LTE26_M_INX:
			if (g_IRoSts->Lte26MimoUse == _USE) return _USE;
		break; 
	}

	return _UNUSE;
}

INT8U SpuriousAmpUseFlagReturnFunc(INT8U AmpUseInx)
{

	switch(AmpUseInx)
	{
		case PAU_3G_S_PATH_INX:
			if (g_IRoSts->WcdmaUse == _USE) return _USE;
		break; 
		case PAU_3G_M_PATH_INX:
			if (GetiRoRcuType() != __MiBOS_IRO_MIMO) return _UNUSE;
			if (g_IRoSts->Lte21MimoUse == _UNUSE)
			{
				return _UNUSE;
			}
			else
			{
				if (g_SysSts->WcdmaMimoUse == _USE) return _USE;
			}
		break; 

		case PAU_LTE21_S_PATH_INX:
			if (g_IRoSts->Lte21SisoUse == _USE) return _USE;
		break; 		
		case PAU_LTE21_M_PATH_INX:
			if (GetiRoRcuType() != __MiBOS_IRO_MIMO) return _UNUSE;
			if (g_IRoSts->Lte21MimoUse == _USE) return _USE;
		break; 		

		case PAU_2G_PATH_INX:
			if (g_IRoSts->CdmaUse == _USE) return _USE;
		break; 
		case PAU_LTE08_S_PATH_INX:
			if (g_IRoSts->Lte08SisoUse == _USE) return _USE;
		break; 
		case PAU_LTE08_M_PATH_INX:
			if (GetiRoRcuType() != __MiBOS_IRO_MIMO) return _UNUSE;
			if (g_IRoSts->Lte08MimoUse == _USE) return _USE;
		break; 

		case PAU_LTE18_S_PATH_INX:
			if (g_IRoSts->Lte18SisoUse == _USE) return _USE;
		break; 
		case PAU_LTE18_M_PATH_INX:
			if (GetiRoRcuType() != __MiBOS_IRO_MIMO) return _UNUSE;
			if (g_IRoSts->Lte18MimoUse == _USE) return _USE;
		break; 		
		
		case PAU_LTE26_S_PATH_INX:
			if (g_IRoSts->Lte26SisoUse == _USE)
			{
				if (g_IRoSts->BandSelect_Lte26 == LTE26_BANDSEL_10M)  return _UNUSE;
				else 												  return _USE;
			}		
		break; 		
		case PAU_LTE26_10M_S_PATH_INX:
			if (g_IRoSts->Lte26SisoUse == _USE)
			{
				if (g_IRoSts->BandSelect_Lte26 == LTE26_BANDSEL_20M)  return _UNUSE;
				else 												  return _USE;
			}		
		break; 		
		case PAU_LTE26_M_PATH_INX:
			if (GetiRoRcuType() != __MiBOS_IRO_MIMO) return _UNUSE;
			if (g_IRoSts->Lte26MimoUse == _USE)
			{
				if (g_IRoSts->BandSelect_Lte26 == LTE26_BANDSEL_10M) return _UNUSE;
				else 												 return _USE;
			}			
		break; 		
		case PAU_LTE26_10M_M_PATH_INX:
			if (GetiRoRcuType() != __MiBOS_IRO_MIMO) return _UNUSE;
			if (g_IRoSts->Lte26MimoUse == _USE)
			{
				if (g_IRoSts->BandSelect_Lte26 == LTE26_BANDSEL_20M) return _UNUSE;
				else 												 return _USE;
			}			
		break; 		
	}

	return _UNUSE;
}
//2021-09-24:11-25
void _0dot1dB_16SToIntegerdotDecimal(INT16S SrcData, INT8U *DstData)
{
	DstData[0] = (INT8S)(SrcData/10L);
	DstData[1] = (INT8S)(SrcData%10L);
}

void _0dot1dBToIntegerdotDecimal(INT8U *SrcData, INT8U *DstData)
{
	INT16S CovertData = 0;

//	USART1Printf("SrcData[0x%x][0x%x]\n",SrcData[0],SrcData[1]);

	//CovertData  =  (INT16S)SrcData[0]*10L;
	//CovertData += ((INT16S)SrcData[1]/1L);
	CovertData  =	(SrcData[0]<<8) | SrcData[1];
		
//	USART1Printf("CovertData[0x%x][%d]\n",CovertData,CovertData);

	DstData[0] = (INT8S)(CovertData/10L);
	DstData[1] = (INT8S)(CovertData%10L);
//	USART1Printf("DstData[0x%x][0x%x]\n",DstData[0],DstData[1]);

}

void IntegerdotDecimalTo_0dot1dB(INT8U *SrcData, INT8U *DstData)
{
	INT16S CovertData = 0;
	INT16S CovertData1 = 0;
	//INT16S CovertData2 = 0;

//	USART1Printf("SrcData[0x%x][0x%x]\n",SrcData[0],SrcData[1]);

	CovertData1 = (INT8S)SrcData[0];
	CovertData1 = CovertData1 * 10L;

	//CovertData

	CovertData = CovertData1 + (INT8S)SrcData[1];
		
//	USART1Printf("CovertData[0x%x][%d]\n",CovertData,CovertData);

	DstData[0] = CovertData >> 8;
	DstData[1] = CovertData;
//	USART1Printf("DstData[0x%x][0x%x]\n",DstData[0],DstData[1]);
//	USART1Printf("\n");

}

INT16S RvsDigInPwrCal(INT8S *Pwr)
{
	INT16S CovertData = 0;
	INT16S CovertData1 = 0;

	CovertData1 = (INT8S)Pwr[0];
	CovertData1 = CovertData1 * 10L;
	CovertData = CovertData1 + (INT8S)Pwr[1];

	return CovertData;
}

INT8U RetOffCause(INT8U OffCause)
{
	INT8S rVal = 0x0f;
	
	switch(OffCause)
	{
		case 0x00: rVal = 0x0f; break;	// Unknown
		case 0x01: rVal = 0x0C; break;	// PLL Unlock
		case 0x02: rVal = 0x03; break;  // High Temp
		case 0x03: rVal = 0x07; break;	// VSWR
		case 0x04: rVal = 0x04; break;	// Over Power
		case 0x05: rVal = 0x09; break;	// DC Fail
		case 0x06: rVal = 0x00; break;	// User
	}

	return rVal;
}

void FwdOutCalPwrCheck(INT8U AmpIndex)
{
	//INT8U i = 0;
	INT16S UpNodeDigPwr1 = 0;
	INT16S UpNodeDigPwr2 = 0;


//	if (!TimeOverCheck(TimerFwdPwrCal)) return ;
//	TimerRegist(TimerFwdPwrCal, Time100mSec*5);

	switch(AmpIndex)
	{
		case PAU_WLTE21_S_INX:
		{
			UpNodeDigPwr1 = ((INT16S)g_IRoSts->Fwd0DigInPwr.Wcdma);//	2016-10-12	2);
			UpNodeDigPwr2 = ((INT16S)g_IRoSts->Fwd0DigInPwr.Lte21);//	2016-10-12	2);
		
			FwdOut2_1GPwrCal(	(INT8S *)&g_IRoSts->FwdPwr_WLte21_S[0], UpNodeDigPwr1, UpNodeDigPwr2, 
						 		(INT8S *)&g_IRoSts->FwdCalPwr_3G_S[0], (INT8S *)&g_IRoSts->FwdCalPwr_Lte21_S[0], 
						 		g_IRoSts->IRoAlm.FwdAmpOnOff_WLte21_S, g_IRoSts->WcdmaUse, g_IRoSts->Lte21SisoUse, 
						 		g_IRoSts->FwdOutDtuAttn_3G_S, g_IRoSts->FwdOutDtuAttn_Lte21_S, TRUE);
		}
		break;
	
		case PAU_WLTE21_M_INX:
		{
			if (g_IRoSts->Lte21FwdPathSel == NORMAL)
			{
				UpNodeDigPwr1 = ((INT16S)g_IRoSts->Fwd0DigInPwr.Wcdma);//	2016-10-12	2);
				UpNodeDigPwr2 = ((INT16S)g_IRoSts->Fwd0DigInPwr.Lte21);//	2016-10-12	2);
			}
			else
			{
				UpNodeDigPwr1 = ((INT16S)g_IRoSts->Fwd1DigInPwr.Wcdma);//	2016-10-12	2);
				UpNodeDigPwr2 = ((INT16S)g_IRoSts->Fwd1DigInPwr.Lte21);//	2016-10-12	2);
			}		

			if (g_IRoSts->Lte21FwdPathSel == DL_SWITCHING)
			{
				FwdOut2_1GPwrCal(	(INT8S *)&g_IRoSts->FwdPwr_WLte21_M[0], UpNodeDigPwr1, UpNodeDigPwr2, 
							 		(INT8S *)&g_IRoSts->FwdCalPwr_3G_M[0], (INT8S *)&g_IRoSts->FwdCalPwr_Lte21_M[0], g_IRoSts->IRoAlm.FwdAmpOnOff_WLte21_M,
									 g_IRoSts->WcdmaUse, g_IRoSts->Lte21MimoUse, g_IRoSts->FwdOutDtuAttn_3G_M, g_IRoSts->FwdOutDtuAttn_Lte21_M, FALSE);
			}
			else	
			{
				FwdOut2_1GPwrCal(	(INT8S *)&g_IRoSts->FwdPwr_WLte21_M[0], UpNodeDigPwr1, UpNodeDigPwr2, 
							 		(INT8S *)&g_IRoSts->FwdCalPwr_3G_M[0], (INT8S *)&g_IRoSts->FwdCalPwr_Lte21_M[0], g_IRoSts->IRoAlm.FwdAmpOnOff_WLte21_M,
							 		g_SysSts->WcdmaMimoUse, g_IRoSts->Lte21MimoUse, g_IRoSts->FwdOutDtuAttn_3G_M, g_IRoSts->FwdOutDtuAttn_Lte21_M, FALSE);
			}		
		}		
		break;

		case PAU_2G_LTE08_S_INX:
		{
			if (g_IRoSts->Lte08FwdPathSel == NORMAL)
			{
				UpNodeDigPwr1 = ((INT16S)g_IRoSts->Fwd0DigInPwr.Cdma );//	2016-10-12	2);
				UpNodeDigPwr2 = ((INT16S)g_IRoSts->Fwd0DigInPwr.Lte08);//	2016-10-12	2);
			}
			else
			{
				UpNodeDigPwr1 = ((INT16S)g_IRoSts->Fwd1DigInPwr.Cdma );//	2016-10-12	2);
				UpNodeDigPwr2 = ((INT16S)g_IRoSts->Fwd1DigInPwr.Lte08);//	2016-10-12	2);
			}		

			FwdOut2G_0_8GPwrCal((INT8S *)&g_IRoSts->FwdPwr_2G_Lte08_S[0], UpNodeDigPwr1, UpNodeDigPwr2, 
						 		(INT8S *)&g_IRoSts->FwdCalPwr_2G[0], (INT8S *)&g_IRoSts->FwdCalPwr_Lte08_S[0], g_IRoSts->IRoAlm.FwdAmpOnOff_2G_Lte08_S, 
						 		g_IRoSts->CdmaUse, g_IRoSts->Lte08SisoUse, g_IRoSts->FwdOutDtuAttn_2G, g_IRoSts->FwdOutDtuAttn_Lte08_S);
		}
		break;


		case PAU_LTE26_S_INX:
		{
			if (g_IRoSts->Lte26FwdPathSel == NORMAL)
			{
				UpNodeDigPwr1 = ((INT16S)g_IRoSts->Fwd0DigInPwr.Lte26_20M);//	2016-10-12	2);
				UpNodeDigPwr2 = ((INT16S)g_IRoSts->Fwd0DigInPwr.Lte26_10M);//	2016-10-12	2);
			}
			else
			{
				UpNodeDigPwr1 = ((INT16S)g_IRoSts->Fwd1DigInPwr.Lte26_20M);//	2016-10-12	2);
				UpNodeDigPwr2 = ((INT16S)g_IRoSts->Fwd1DigInPwr.Lte26_10M);//	2016-10-12	2);
			}		

			FwdOut2_6GPwrCal(	(INT8S *)&g_IRoSts->FwdPwr_Lte26_20M_10M_S[0], UpNodeDigPwr1, UpNodeDigPwr2, 
						 		(INT8S *)&g_IRoSts->FwdCalPwr_Lte26_20M_S[0], (INT8S *)&g_IRoSts->FwdCalPwr_Lte26_10M_S[0], 
						 		g_IRoSts->IRoAlm.FwdAmpOnOff_Lte26_S, g_IRoSts->Lte26SisoUse, 
						 		g_IRoSts->FwdOutDtuAttn_Lte26_20M_S, g_IRoSts->FwdOutDtuAttn_Lte26_10M_S, TRUE);		//2018-08-06 Payload Off Power Cal
		}
		break;
		case PAU_LTE26_M_INX:
		{
			if (g_IRoSts->Lte26FwdPathSel == NORMAL)
			{
				UpNodeDigPwr1 = ((INT16S)g_IRoSts->Fwd1DigInPwr.Lte26_20M);//	2016-10-12	2);
				UpNodeDigPwr2 = ((INT16S)g_IRoSts->Fwd1DigInPwr.Lte26_10M);//	2016-10-12	2);
			}
			else
			{
				UpNodeDigPwr1 = ((INT16S)g_IRoSts->Fwd0DigInPwr.Lte26_20M);//	2016-10-12	2);
				UpNodeDigPwr2 = ((INT16S)g_IRoSts->Fwd0DigInPwr.Lte26_10M);//	2016-10-12	2);
			}
		
			FwdOut2_6GPwrCal(	(INT8S *)&g_IRoSts->FwdPwr_Lte26_20M_10M_M[0], UpNodeDigPwr1, UpNodeDigPwr2, 
						 		(INT8S *)&g_IRoSts->FwdCalPwr_Lte26_20M_M[0], (INT8S *)&g_IRoSts->FwdCalPwr_Lte26_10M_M[0], 
						 		g_IRoSts->IRoAlm.FwdAmpOnOff_Lte26_M, g_IRoSts->Lte26MimoUse, 
						 		g_IRoSts->FwdOutDtuAttn_Lte26_20M_M, g_IRoSts->FwdOutDtuAttn_Lte26_10M_M, FALSE);		//2018-08-06 Payload Off Power Cal
		}
		break;		
		
	}
}




void FwdOut2_1GPwrCal(INT8S *AmpRealPower, INT16S DigPwr1, INT16S DigPwr2, INT8S *CalPwr1, INT8S *CalPwr2, INT8U AmpOnOff, INT8U USE1, INT8U USE2, INT8U Att_3G, INT8U Att_Lte21, INT8U SisoPath)					
{
	//AmpRealPower:정수부, 소수부, DigPwr1,DigPwr2 : 0.1dB Step, CalPwr1,2 : 정수부, 소수부

	INT16S AmpPwr = (INT16S)((AmpRealPower[0] * 10) + AmpRealPower[1]);		//AmpPwr : 0.1dB Step
	INT16S DigPwr1_0dot1dB = 0;
	INT16S DigPwr2_0dot1dB = 0;
	INT16S DigAttn_3G_0dot1dB = 0;
	INT16S DigAttn_Lte21_0dot1dB = 0;
	
	double dDigPwr1 = 0;
	double dDigPwr2 = 0;
	double FaLogData = 0;
	INT16S retCalPwr1 = 0, retCalPwr2 = 0;

	INT8U  TotalFaCnt = 0;
	INT8U  UseFaCnt = 0;
	
	double x = 0;
	double y = 0;

	INT8U  CalFlag = 0;

	if ((AmpOnOff != ENABLE) ||
		((USE1 != _USE) && (USE2 != _USE)) ||
		( AmpPwr <= 0 ))
//	if ((USE1 != _USE) && (USE2 != _USE))

	{
		CalPwr1[0] = 0x00;
		CalPwr1[1] = 0x00;
		
		CalPwr2[0] = 0x00;
		CalPwr2[1] = 0x00;

		if (DebugCheckFunc(DEBUG_3TH_FWD_OUT_CAL, DEBUG_2ND_TX_ENABLE))
		{
			fw_dbgf( D_POLL, VT_RED "Return 1 AmpOnOff[%d] USE1[%d] USE1[%d] AmpPwr[%d]\n" VT_END, AmpOnOff, USE1, USE2, AmpPwr);
		}	
		return ;
	}

	if (USE1 != _USE)
 	{
		CalPwr1[0] = 0x00;
		CalPwr1[1] = 0x00;
		
		CalPwr2[0] = AmpRealPower[0];
		CalPwr2[1] = AmpRealPower[1];

		if (DebugCheckFunc(DEBUG_3TH_FWD_OUT_CAL, DEBUG_2ND_TX_ENABLE))
		{
			fw_dbgf( D_POLL, VT_RED "Return 2 AmpOnOff[%d] USE1[%d] USE1[%d] AmpPwr[%d]\n" VT_END, AmpOnOff, USE1, USE2, AmpPwr);
		}	
		return ;
	}
	
	if (USE2 != _USE)
 	{
		CalPwr1[0] = AmpRealPower[0];
		CalPwr1[1] = AmpRealPower[1];
		
		CalPwr2[0] = 0x00;
		CalPwr2[1] = 0x00;

		if (DebugCheckFunc(DEBUG_3TH_FWD_OUT_CAL, DEBUG_2ND_TX_ENABLE))
		{
			fw_dbgf( D_POLL, VT_RED "Return 3 AmpOnOff[%d] USE1[%d] USE1[%d] AmpPwr[%d]\n" VT_END, AmpOnOff, USE1, USE2, AmpPwr);
		}	
		return ;
	}

	//2018-08-06 Payload Off Power Cal
	if (SisoPath == TRUE)
	{
		if ((g_IRoSts->RvsSpuriousPayloadUse.PayLoadOff._3G_S == DISABLE) && (g_IRoSts->RvsSpuriousPayloadUse.PayLoadOff.Lte21_S == DISABLE))
		{
			CalPwr1[0] = 0x00;
			CalPwr1[1] = 0x00;
			
			CalPwr2[0] = 0x00;
			CalPwr2[1] = 0x00;
			if (DebugCheckFunc(DEBUG_3TH_FWD_OUT_CAL, DEBUG_2ND_TX_ENABLE))
			{
				fw_dbgf( D_POLL, VT_RED "Return 3 PayLoadOff[%d,%d] AmpPwr[%d]\n" VT_END, g_IRoSts->RvsSpuriousPayloadUse.PayLoadOff._3G_S, g_IRoSts->RvsSpuriousPayloadUse.PayLoadOff.Lte21_S, AmpPwr);
			}	
			return ;

		}
		else if ((g_IRoSts->RvsSpuriousPayloadUse.PayLoadOff._3G_S == DISABLE) && (g_IRoSts->RvsSpuriousPayloadUse.PayLoadOff.Lte21_S == ENABLE))
		{
			//WCDMA
			CalPwr1[0] = 0x00;
			CalPwr1[1] = 0x00;
			//LTE 2.1G
			CalPwr2[0] = AmpRealPower[0];
			CalPwr2[1] = AmpRealPower[1];
			if (DebugCheckFunc(DEBUG_3TH_FWD_OUT_CAL, DEBUG_2ND_TX_ENABLE))
			{
				fw_dbgf( D_POLL, VT_RED "Return 3 PayLoadOff[%d,%d] AmpPwr[%d]\n" VT_END, g_IRoSts->RvsSpuriousPayloadUse.PayLoadOff._3G_S, g_IRoSts->RvsSpuriousPayloadUse.PayLoadOff.Lte21_S, AmpPwr);
			}	
			return ;

		}
		else if ((g_IRoSts->RvsSpuriousPayloadUse.PayLoadOff._3G_S == ENABLE) && (g_IRoSts->RvsSpuriousPayloadUse.PayLoadOff.Lte21_S == DISABLE))
		{
			//WCDMA
			CalPwr1[0] = AmpRealPower[0];
			CalPwr1[1] = AmpRealPower[1];
			//LTE 2.1G
			CalPwr2[0] = 0x00;
			CalPwr2[1] = 0x00;
			if (DebugCheckFunc(DEBUG_3TH_FWD_OUT_CAL, DEBUG_2ND_TX_ENABLE))
			{
				fw_dbgf( D_POLL, VT_RED "Return 3 PayLoadOff[%d,%d] AmpPwr[%d]\n" VT_END, g_IRoSts->RvsSpuriousPayloadUse.PayLoadOff._3G_S, g_IRoSts->RvsSpuriousPayloadUse.PayLoadOff.Lte21_S, AmpPwr);
			}	
			return ;

		}		
	}
	else //Mimo Path
	{
		if ((g_IRoSts->RvsSpuriousPayloadUse.PayLoadOff._3G_M == DISABLE) && (g_IRoSts->RvsSpuriousPayloadUse.PayLoadOff.Lte21_M == DISABLE))
		{
			CalPwr1[0] = 0x00;
			CalPwr1[1] = 0x00;
			
			CalPwr2[0] = 0x00;
			CalPwr2[1] = 0x00;
			if (DebugCheckFunc(DEBUG_3TH_FWD_OUT_CAL, DEBUG_2ND_TX_ENABLE))
			{
				fw_dbgf( D_POLL, VT_RED "Return 3 PayLoadOff[%d,%d] AmpPwr[%d]\n" VT_END, g_IRoSts->RvsSpuriousPayloadUse.PayLoadOff._3G_M, g_IRoSts->RvsSpuriousPayloadUse.PayLoadOff.Lte21_M, AmpPwr);
			}	
			return ;

		}
		else if ((g_IRoSts->RvsSpuriousPayloadUse.PayLoadOff._3G_M == DISABLE) && (g_IRoSts->RvsSpuriousPayloadUse.PayLoadOff.Lte21_M == ENABLE))
		{
			//WCDMA
			CalPwr1[0] = 0x00;
			CalPwr1[1] = 0x00;
			//LTE 2.1G
			CalPwr2[0] = AmpRealPower[0];
			CalPwr2[1] = AmpRealPower[1];
			if (DebugCheckFunc(DEBUG_3TH_FWD_OUT_CAL, DEBUG_2ND_TX_ENABLE))
			{
				fw_dbgf( D_POLL, VT_RED "Return 3 PayLoadOff[%d,%d] AmpPwr[%d]\n" VT_END, g_IRoSts->RvsSpuriousPayloadUse.PayLoadOff._3G_M, g_IRoSts->RvsSpuriousPayloadUse.PayLoadOff.Lte21_M, AmpPwr);
			}	
			return ;

		}
		else if ((g_IRoSts->RvsSpuriousPayloadUse.PayLoadOff._3G_M == ENABLE) && (g_IRoSts->RvsSpuriousPayloadUse.PayLoadOff.Lte21_M == DISABLE))
		{
			//WCDMA
			CalPwr1[0] = AmpRealPower[0];
			CalPwr1[1] = AmpRealPower[1];
			//LTE 2.1G
			CalPwr2[0] = 0x00;
			CalPwr2[1] = 0x00;
			if (DebugCheckFunc(DEBUG_3TH_FWD_OUT_CAL, DEBUG_2ND_TX_ENABLE))
			{
				fw_dbgf( D_POLL, VT_RED "Return 3 PayLoadOff[%d,%d] AmpPwr[%d]\n" VT_END, g_IRoSts->RvsSpuriousPayloadUse.PayLoadOff._3G_M, g_IRoSts->RvsSpuriousPayloadUse.PayLoadOff.Lte21_M, AmpPwr);
			}	
			return ;

		}		
	}
/*

	if ((DigPwr1 == 0) && (DigPwr2 == 0))
	{
		CalPwr1[0] = 0x00;
		CalPwr1[1] = 0x00;
		
		CalPwr2[0] = 0x00;
		CalPwr2[1] = 0x00;
	}
	else if (DigPwr1 == 0)
	{
		CalPwr1[0] = 0x00;
		CalPwr1[1] = 0x00;
		
		CalPwr2[0] = AmpRealPower[0];
		CalPwr2[1] = AmpRealPower[1];
	} 
	else if (DigPwr2 == 0)
	{
		CalPwr2[0] = 0x00;
		CalPwr2[1] = 0x00;
		
		CalPwr1[0] = AmpRealPower[0];
		CalPwr1[1] = AmpRealPower[1];
	} 
	//else if ( (DigPwr1 <= (-60*2)) && (DigPwr2 <= (-60*2)) )
	else if ( (DigPwr1 <= (-60*2)) && (DigPwr2 <= (-60*2)) )
	{
		CalPwr1[0] = 0x00;
		CalPwr1[1] = 0x00;
		
		CalPwr2[0] = 0x00;
		CalPwr2[1] = 0x00;
	}
	else if (DigPwr1 <= (-60*2))
	{
		CalPwr1[0] = 0x00;
		CalPwr1[1] = 0x00;
		
		CalPwr2[0] = AmpRealPower[0];
		CalPwr2[1] = AmpRealPower[1];
	}
	else if (DigPwr2 <= (-60*2))
	{
		CalPwr2[0] = 0x00;
		CalPwr2[1] = 0x00;
		
		CalPwr1[0] = AmpRealPower[0];
		CalPwr1[1] = AmpRealPower[1];
	}
	else 
*/
	{
		if (DebugCheckFunc(DEBUG_3TH_FWD_OUT_CAL, DEBUG_2ND_TX_ENABLE))
		{
			fw_dbgf( D_POLL, VT_YELLOW "DigPwr1[0x%X][%d]\n" VT_END,DigPwr1, DigPwr1);
			fw_dbgf( D_POLL, VT_YELLOW "DigPwr2[0x%X][%d]\n" VT_END,DigPwr2, DigPwr2);
		}	
	

		DigPwr1_0dot1dB =  DigPwr1 * 5;			// a,  0.1dB Step으로 변환
		DigPwr2_0dot1dB =  DigPwr2 * 5;			// b,  0.1dB Step으로 변환

		DigAttn_3G_0dot1dB    = Att_3G    * 5;	//	0.1dB Step으로 변환
		DigAttn_Lte21_0dot1dB = Att_Lte21 * 5;	//	0.1dB Step으로 변환


/*
		if ((g_IRoSts->BandSelect_Lte21 == LTE21_BANDSEL_10M_L)	|| 		// WCDMA 1,2,3,4 FA
			(g_IRoSts->BandSelect_Lte21 == LTE21_BANDSEL_10M_R) )		// WCDMA 7,8,1,2 FA
		{

		
#ifdef NEVER
			if (g_IRoSts->SectorModeUse._3G == SECTOR_MODE_3G_USE)
			{
				TotalFaCnt = InputTotalFaCountFunc((ST_RVS_FA_3G *)&g_UpNodeSts->FA_Ext3G[2]);			// 2 : Rvs FA Check
				UseFaCnt   = UseFaCountFunc(SisoPath, (ST_RVS_FA_3G *)&g_UpNodeSts->FA_Ext3G[2]);
			}
			else 
			{
				TotalFaCnt = InputTotalFaCountFunc((ST_RVS_FA_3G *)&g_UpNodeSts->FA_3G[2]);			// 2 : Rvs FA Check
				UseFaCnt   = UseFaCountFunc(SisoPath, (ST_RVS_FA_3G *)&g_UpNodeSts->FA_3G[2]);
			}

			if ((UseFaCnt == 0) || (TotalFaCnt == 0) || (UseFaCnt == TotalFaCnt))
			{
				FaLogData = 0;
			}
			else
			{
				//FaLogData = log10((double)UseFaCnt/(double)TotalFaCnt);
				FaLogData = 10. * log10((double)UseFaCnt/(double)TotalFaCnt);
			}
#endif 

			if (g_IRoSts->Lte21FwdPathSel == DL_SWITCHING)
			{
				if (SisoPath == TRUE)	//SISO
				{
					 UseFaCnt = 0;
					 CalFlag = TRUE;			//Siso 0 Clear
				}
				else
				{
					CalFlag = TRUE;	//Mimo Cal	
				}
			}
			else
			{
				if (g_IRoSts->FAAlocation_3G == FA3G_LOC_4FA_SISO)
				{
					if (SisoPath == TRUE)	//SISO
					{
						CalFlag = TRUE;		//Siso Cal
					}
					else
					{
						UseFaCnt = 0;
						CalFlag = TRUE;	//Mimo 0 Clear
					}
				}
				else if (g_IRoSts->FAAlocation_3G == FA3G_LOC_4FA_MIMO)
				{
					if (SisoPath == TRUE)	//SISO
					{
						UseFaCnt = 0;
						CalFlag = TRUE;		//Siso 0 Clear
					}
					else CalFlag = TRUE;	//Mimo Cal
				}
				else
				{
					 CalFlag = TRUE;	//Cal
				}

			}
		}
		else if ((g_IRoSts->BandSelect_Lte21 == LTE21_BANDSEL_15M_L)	|| 				//2014-06-11
				 (g_IRoSts->BandSelect_Lte21 == LTE21_BANDSEL_20M_L)	|| 	
				 (g_IRoSts->BandSelect_Lte21 == LTE21_BANDSEL_15M_R)	|| 	
				 (g_IRoSts->BandSelect_Lte21 == LTE21_BANDSEL_20M_R) )		
 */
		{
			UseFaCnt = 0;
			TotalFaCnt = 0;
			FaLogData = 0;		// 15M, 20M인 경우 FaLogData = 0;
		
			if (g_IRoSts->Lte21FwdPathSel == DL_SWITCHING)
			{
				if (SisoPath == TRUE)	//SISO
				{
					 CalFlag = TRUE;			//Siso 0 Clear
				}
				else CalFlag = FALSE;	//Mimo Cal		
			}
			else
			{
				if (g_IRoSts->FAAlocation_3G == FA3G_LOC_4FA_SISO)
				{
					if (SisoPath == TRUE)	//SISO
					{
						CalFlag = FALSE;	//Siso Cal
					}
					else  CalFlag = TRUE;	//Mimo 0 Clear
				}
				else if (g_IRoSts->FAAlocation_3G == FA3G_LOC_4FA_MIMO)
				{
					if (SisoPath == TRUE)	//SISO
					{
						 CalFlag = TRUE;	//Siso 0 Clear
					}
					else CalFlag = FALSE;	//Mimo Cal
				}
				else
				{
					CalFlag = FALSE;
				}
			}
		}
/*
		else	//Siso만 사용. Mimo Power Zero,   
		{	
			UseFaCnt = 0;
			TotalFaCnt = 0;
			FaLogData = 0;		// 15M, 20M인 경우 FaLogData = 0;
			CalFlag = FALSE;
		}
 */

		if (DebugCheckFunc(DEBUG_3TH_FWD_OUT_CAL, DEBUG_2ND_TX_ENABLE))
		{
			fw_dbgf( D_POLL, VT_RED "SisoPath[%d], TotalFaCnt[%d], UseFaCnt[%d], CalFlag[%d]\n" VT_END, SisoPath, TotalFaCnt, UseFaCnt, CalFlag);
		}


/*
		if ((SisoPath == FALSE) && (CalFlag == FALSE))		// Mimo, FA X
		{
			//WCDMA
			CalPwr1[0] = 0x00;
			CalPwr1[1] = 0x00;
			//LTE2.1G
			CalPwr2[0] = AmpRealPower[0];
			CalPwr2[1] = AmpRealPower[1];

			return;
		}
		else 
*/
		if (SisoPath == TRUE)	//SISO
		{
			//if ((CalFlag == FALSE) ||
			if ((CalFlag == TRUE) && (UseFaCnt == 0))
			{
				//WCDMA
				CalPwr1[0] = 0x00;
				CalPwr1[1] = 0x00;
				//LTE2.1G
				CalPwr2[0] = AmpRealPower[0];
				CalPwr2[1] = AmpRealPower[1];

				return;
			}
			else  //Cal
			{

				if (DebugCheckFunc(DEBUG_3TH_FWD_OUT_CAL, DEBUG_2ND_TX_ENABLE)) fw_dbgf( D_POLL, VT_YELLOW "FaLogData[%f]\n" VT_END, FaLogData);

				x = (double)DigPwr1_0dot1dB - (double)DigAttn_3G_0dot1dB;//2016-08-29 + (double)FaLogData*10.;
				y = (double)DigPwr2_0dot1dB - (double)DigAttn_Lte21_0dot1dB;
				
			
				if (DebugCheckFunc(DEBUG_3TH_FWD_OUT_CAL, DEBUG_2ND_TX_ENABLE))
				{
					fw_dbgf( D_POLL, VT_YELLOW "x[%f]\n" VT_END,x);
					fw_dbgf( D_POLL, VT_YELLOW "y[%f]\n" VT_END,y);

					fw_dbgf( D_POLL, VT_YELLOW "DigPwr1_0dot1dB[%f]\n" VT_END,(double)DigPwr1_0dot1dB);
					fw_dbgf( D_POLL, VT_YELLOW "DigPwr2_0dot1dB[%f]\n" VT_END,(double)DigPwr2_0dot1dB);
				}

				dDigPwr1 = pow( 10.,(double)x / 100.) / ((pow( 10.,(double)x / 100.)) + (pow( 10.,(double)y / 100.)));
				dDigPwr2 = pow( 10.,(double)y / 100.) / ((pow( 10.,(double)x / 100.)) + (pow( 10.,(double)y / 100.)));


				if (DebugCheckFunc(DEBUG_3TH_FWD_OUT_CAL, DEBUG_2ND_TX_ENABLE))
				{
					fw_dbgf( D_POLL, VT_YELLOW "dDigPwr1[%f]\n" VT_END,dDigPwr1);
					fw_dbgf( D_POLL, VT_YELLOW "dDigPwr2[%f]\n" VT_END,dDigPwr2);
				}

				dDigPwr1 = (10. * log10(dDigPwr1 * (pow( 10.,(double)AmpPwr / 100.)))) + 0.01;		//2016-11-21
				dDigPwr2 = (10. * log10(dDigPwr2 * (pow( 10.,(double)AmpPwr / 100.)))) + 0.01;		//2016-11-21

				if (DebugCheckFunc(DEBUG_3TH_FWD_OUT_CAL, DEBUG_2ND_TX_ENABLE))
				{
					fw_dbgf( D_POLL, VT_YELLOW "retCalPwr1[%f]\n" VT_END,dDigPwr1);
					fw_dbgf( D_POLL, VT_YELLOW "retCalPwr2[%f]\n" VT_END,dDigPwr2);
				}

				retCalPwr1 = (INT16S)(dDigPwr1*10.);
				retCalPwr2 = (INT16S)(dDigPwr2*10.);

				if (DebugCheckFunc(DEBUG_3TH_FWD_OUT_CAL, DEBUG_2ND_TX_ENABLE))
				{
					fw_dbgf( D_POLL, VT_YELLOW "retCalPwr1[0x%X][%d]\n" VT_END,retCalPwr1, retCalPwr1);
					fw_dbgf( D_POLL, VT_YELLOW "retCalPwr2[0x%X][%d]\n" VT_END,retCalPwr2, retCalPwr2);		
				}

			}
		}
		else if (SisoPath == FALSE)		//MIMO
		{
			//if ((CalFlag == FALSE) ||		//2014-06-11
			if	((CalFlag == TRUE) && (UseFaCnt == 0))	//)		//2014-06-11
			{
				//WCDMA
				CalPwr1[0] = 0x00;
				CalPwr1[1] = 0x00;
				//LTE2.1G
				CalPwr2[0] = AmpRealPower[0];
				CalPwr2[1] = AmpRealPower[1];
				return;
			}
			else  //Cal
			{


				if (DebugCheckFunc(DEBUG_3TH_FWD_OUT_CAL, DEBUG_2ND_TX_ENABLE))
				{
					fw_dbgf( D_POLL, VT_YELLOW "FaLogData[%f]\n" VT_END, FaLogData);
				}

				x = (double)DigPwr1_0dot1dB - (double)DigAttn_3G_0dot1dB;//2016-10-12  + (double)FaLogData*10.;
				y = (double)DigPwr2_0dot1dB - (double)DigAttn_Lte21_0dot1dB;
				
			
				if (DebugCheckFunc(DEBUG_3TH_FWD_OUT_CAL, DEBUG_2ND_TX_ENABLE))
				{
					fw_dbgf( D_POLL, VT_YELLOW "x[%f]\n" VT_END,x);
					fw_dbgf( D_POLL, VT_YELLOW "y[%f]\n" VT_END,y);

					fw_dbgf( D_POLL, VT_YELLOW "DigPwr1_0dot1dB[%f]\n" VT_END,(double)DigPwr1_0dot1dB);
					fw_dbgf( D_POLL, VT_YELLOW "DigPwr2_0dot1dB[%f]\n" VT_END,(double)DigPwr2_0dot1dB);
				}

				dDigPwr1 = pow( 10.,(double)x / 100.) / ((pow( 10.,(double)x / 100.)) + (pow( 10.,(double)y / 100.)));
				dDigPwr2 = pow( 10.,(double)y / 100.) / ((pow( 10.,(double)x / 100.)) + (pow( 10.,(double)y / 100.)));


				if (DebugCheckFunc(DEBUG_3TH_FWD_OUT_CAL, DEBUG_2ND_TX_ENABLE))
				{
					fw_dbgf( D_POLL, VT_YELLOW "dDigPwr1[%f]\n" VT_END,dDigPwr1);
					fw_dbgf( D_POLL, VT_YELLOW "dDigPwr2[%f]\n" VT_END,dDigPwr2);
				}

				dDigPwr1 = (10. * log10(dDigPwr1 * (pow( 10.,(double)AmpPwr / 100.)))) + 0.01;		//2016-11-21
				dDigPwr2 = (10. * log10(dDigPwr2 * (pow( 10.,(double)AmpPwr / 100.)))) + 0.01;		//2016-11-21

				if (DebugCheckFunc(DEBUG_3TH_FWD_OUT_CAL, DEBUG_2ND_TX_ENABLE))
				{
					fw_dbgf( D_POLL, VT_YELLOW "retCalPwr1[%f]\n" VT_END,dDigPwr1);
					fw_dbgf( D_POLL, VT_YELLOW "retCalPwr2[%f]\n" VT_END,dDigPwr2);
				}

				retCalPwr1 = (INT16S)(dDigPwr1*10.);
				retCalPwr2 = (INT16S)(dDigPwr2*10.);

				if (DebugCheckFunc(DEBUG_3TH_FWD_OUT_CAL, DEBUG_2ND_TX_ENABLE))
				{
					fw_dbgf( D_POLL, VT_YELLOW "retCalPwr1[0x%X][%d]\n" VT_END,retCalPwr1, retCalPwr1);
					fw_dbgf( D_POLL, VT_YELLOW "retCalPwr2[0x%X][%d]\n" VT_END,retCalPwr2, retCalPwr2);
				}
			}
		}		

		
		if ((retCalPwr1 < 100) && (retCalPwr2 < 100))	//10 이하면 0으로 처리
		{
			CalPwr1[0] = 0;
			CalPwr1[1] = 0;
			CalPwr2[0] = 0;
			CalPwr2[1] = 0;
		}
		else if (retCalPwr1 < 100) 	//10 이하면 0으로 처리
		{
			CalPwr1[0] = 0;
			CalPwr1[1] = 0;
			CalPwr2[0] = (INT8S)(retCalPwr2 / 10L);
			CalPwr2[1] = (INT8S)(retCalPwr2 % 10L);
		}
		else if (retCalPwr2 < 100)	//10 이하면 0으로 처리
		{
			CalPwr2[0] = 0;
			CalPwr2[1] = 0;
			CalPwr1[0] = (INT8S)(retCalPwr1 / 10L);
			CalPwr1[1] = (INT8S)(retCalPwr1 % 10L);
		}
		else
		{
			CalPwr1[0] = (INT8S)(retCalPwr1 / 10L);
			CalPwr1[1] = (INT8S)(retCalPwr1 % 10L);

			CalPwr2[0] = (INT8S)(retCalPwr2 / 10L);
			CalPwr2[1] = (INT8S)(retCalPwr2 % 10L);
		}

		//USART1Printf("CalPwr1[0x%X][%d]\n",CalPwr1[0], CalPwr1[1]);
		///USART1Printf("CalPwr2[0x%X][%d]\n",CalPwr2[0], CalPwr2[1]);
//		USART1Printf("\n");
		
	}

/*
	//AmpRealPower:정수부, 소수부, DigPwr1,DigPwr2 : 0.1dB Step, CalPwr1,2 : 정수부, 소수부

	INT16S AmpPwr = (INT16S)((AmpRealPower[0] * 10) + AmpRealPower[1]);		//AmpPwr : 0.1dB Step
	INT16S DigPwr1_0dot1dB = 0;
	INT16S DigPwr2_0dot1dB = 0;
	INT16S DigAttn_3G_0dot1dB = 0;
	INT16S DigAttn_Lte21_0dot1dB = 0;
	
	double dDigPwr1 = 0;
	double dDigPwr2 = 0;
	double FaLogData = 0;
	INT16S retCalPwr1 = 0, retCalPwr2 = 0;

	INT8U  TotalFaCnt = 0;
	INT8U  UseFaCnt = 0;
	
	double x = 0;
	double y = 0;

	INT8U  CalFlag = 0;

	if ((AmpOnOff != ENABLE) ||
		((USE1 != _USE) && (USE2 != _USE)) ||
		( AmpPwr <= 0 ))
//	if ((USE1 != _USE) && (USE2 != _USE))

	{
		CalPwr1[0] = 0x00;
		CalPwr1[1] = 0x00;
		
		CalPwr2[0] = 0x00;
		CalPwr2[1] = 0x00;

		if (DebugCheckFunc(DEBUG_3TH_FWD_OUT_CAL, DEBUG_2ND_TX_ENABLE))
		{
			fw_dbgf( D_POLL, VT_RED "Return 1 AmpOnOff[%d] USE1[%d] USE1[%d] AmpPwr[%d]\n" VT_END, AmpOnOff, USE1, USE2, AmpPwr);
		}	
		return ;
	}

	if (USE1 != _USE)
 	{
		CalPwr1[0] = 0x00;
		CalPwr1[1] = 0x00;
		
		CalPwr2[0] = AmpRealPower[0];
		CalPwr2[1] = AmpRealPower[1];

		if (DebugCheckFunc(DEBUG_3TH_FWD_OUT_CAL, DEBUG_2ND_TX_ENABLE))
		{
			fw_dbgf( D_POLL, VT_RED "Return 2 AmpOnOff[%d] USE1[%d] USE1[%d] AmpPwr[%d]\n" VT_END, AmpOnOff, USE1, USE2, AmpPwr);
		}	
		return ;
	}
	
	if (USE2 != _USE)
 	{
		CalPwr1[0] = AmpRealPower[0];
		CalPwr1[1] = AmpRealPower[1];
		
		CalPwr2[0] = 0x00;
		CalPwr2[1] = 0x00;

		if (DebugCheckFunc(DEBUG_3TH_FWD_OUT_CAL, DEBUG_2ND_TX_ENABLE))
		{
			fw_dbgf( D_POLL, VT_RED "Return 3 AmpOnOff[%d] USE1[%d] USE1[%d] AmpPwr[%d]\n" VT_END, AmpOnOff, USE1, USE2, AmpPwr);
		}	
		return ;
	}
	
#if 0

	if ((DigPwr1 == 0) && (DigPwr2 == 0))
	{
		CalPwr1[0] = 0x00;
		CalPwr1[1] = 0x00;
		
		CalPwr2[0] = 0x00;
		CalPwr2[1] = 0x00;
	}
	else if (DigPwr1 == 0)
	{
		CalPwr1[0] = 0x00;
		CalPwr1[1] = 0x00;
		
		CalPwr2[0] = AmpRealPower[0];
		CalPwr2[1] = AmpRealPower[1];
	} 
	else if (DigPwr2 == 0)
	{
		CalPwr2[0] = 0x00;
		CalPwr2[1] = 0x00;
		
		CalPwr1[0] = AmpRealPower[0];
		CalPwr1[1] = AmpRealPower[1];
	} 
	//else if ( (DigPwr1 <= (-60*2)) && (DigPwr2 <= (-60*2)) )
	else if ( (DigPwr1 <= (-60*2)) && (DigPwr2 <= (-60*2)) )
	{
		CalPwr1[0] = 0x00;
		CalPwr1[1] = 0x00;
		
		CalPwr2[0] = 0x00;
		CalPwr2[1] = 0x00;
	}
	else if (DigPwr1 <= (-60*2))
	{
		CalPwr1[0] = 0x00;
		CalPwr1[1] = 0x00;
		
		CalPwr2[0] = AmpRealPower[0];
		CalPwr2[1] = AmpRealPower[1];
	}
	else if (DigPwr2 <= (-60*2))
	{
		CalPwr2[0] = 0x00;
		CalPwr2[1] = 0x00;
		
		CalPwr1[0] = AmpRealPower[0];
		CalPwr1[1] = AmpRealPower[1];
	}
	else 
#endif
	{
		if (DebugCheckFunc(DEBUG_3TH_FWD_OUT_CAL, DEBUG_2ND_TX_ENABLE))
		{
			fw_dbgf( D_POLL, VT_YELLOW "DigPwr1[0x%X][%d]\n" VT_END,DigPwr1, DigPwr1);
			fw_dbgf( D_POLL, VT_YELLOW "DigPwr2[0x%X][%d]\n" VT_END,DigPwr2, DigPwr2);
		}	
	

		DigPwr1_0dot1dB =  DigPwr1 * 5;			// a,  0.1dB Step으로 변환
		DigPwr2_0dot1dB =  DigPwr2 * 5;			// b,  0.1dB Step으로 변환

		DigAttn_3G_0dot1dB    = Att_3G    * 5;	//	0.1dB Step으로 변환
		DigAttn_Lte21_0dot1dB = Att_Lte21 * 5;	//	0.1dB Step으로 변환


#ifdef NEVER
		if ((g_IRoSts->BandSelect_Lte21 == LTE21_BANDSEL_10M_L)	|| 		// WCDMA 1,2,3,4 FA
			(g_IRoSts->BandSelect_Lte21 == LTE21_BANDSEL_10M_R) )		// WCDMA 7,8,1,2 FA
		{

		
#ifdef NEVER
			if (g_IRoSts->SectorModeUse._3G == SECTOR_MODE_3G_USE)
			{
				TotalFaCnt = InputTotalFaCountFunc((ST_RVS_FA_3G *)&g_UpNodeSts->FA_Ext3G[2]);			// 2 : Rvs FA Check
				UseFaCnt   = UseFaCountFunc(SisoPath, (ST_RVS_FA_3G *)&g_UpNodeSts->FA_Ext3G[2]);
			}
			else 
			{
				TotalFaCnt = InputTotalFaCountFunc((ST_RVS_FA_3G *)&g_UpNodeSts->FA_3G[2]);			// 2 : Rvs FA Check
				UseFaCnt   = UseFaCountFunc(SisoPath, (ST_RVS_FA_3G *)&g_UpNodeSts->FA_3G[2]);
			}

			if ((UseFaCnt == 0) || (TotalFaCnt == 0) || (UseFaCnt == TotalFaCnt))
			{
				FaLogData = 0;
			}
			else
			{
				//FaLogData = log10((double)UseFaCnt/(double)TotalFaCnt);
				FaLogData = 10. * log10((double)UseFaCnt/(double)TotalFaCnt);
			}
#endif 

			if (g_IRoSts->Lte21FwdPathSel == DL_SWITCHING)
			{
				if (SisoPath == TRUE)	//SISO
				{
					 UseFaCnt = 0;
					 CalFlag = TRUE;			//Siso 0 Clear
				}
				else
				{
					CalFlag = TRUE;	//Mimo Cal	
				}
			}
			else
			{
				if (g_IRoSts->FAAlocation_3G == FA3G_LOC_4FA_SISO)
				{
					if (SisoPath == TRUE)	//SISO
					{
						CalFlag = TRUE;		//Siso Cal
					}
					else
					{
						UseFaCnt = 0;
						CalFlag = TRUE;	//Mimo 0 Clear
					}
				}
				else if (g_IRoSts->FAAlocation_3G == FA3G_LOC_4FA_MIMO)
				{
					if (SisoPath == TRUE)	//SISO
					{
						UseFaCnt = 0;
						CalFlag = TRUE;		//Siso 0 Clear
					}
					else CalFlag = TRUE;	//Mimo Cal
				}
				else
				{
					 CalFlag = TRUE;	//Cal
				}

			}
		}
		else if ((g_IRoSts->BandSelect_Lte21 == LTE21_BANDSEL_15M_L)	|| 				//2014-06-11
				 (g_IRoSts->BandSelect_Lte21 == LTE21_BANDSEL_20M_L)	|| 	
				 (g_IRoSts->BandSelect_Lte21 == LTE21_BANDSEL_15M_R)	|| 	
				 (g_IRoSts->BandSelect_Lte21 == LTE21_BANDSEL_20M_R) )		
#endif
		{
			UseFaCnt = 0;
			TotalFaCnt = 0;
			FaLogData = 0;		// 15M, 20M인 경우 FaLogData = 0;
		
			if (g_IRoSts->Lte21FwdPathSel == DL_SWITCHING)
			{
				if (SisoPath == TRUE)	//SISO
				{
					 CalFlag = TRUE;			//Siso 0 Clear
				}
				else CalFlag = FALSE;	//Mimo Cal		
			}
			else
			{
				if (g_IRoSts->FAAlocation_3G == FA3G_LOC_4FA_SISO)
				{
					if (SisoPath == TRUE)	//SISO
					{
						CalFlag = FALSE;	//Siso Cal
					}
					else  CalFlag = TRUE;	//Mimo 0 Clear
				}
				else if (g_IRoSts->FAAlocation_3G == FA3G_LOC_4FA_MIMO)
				{
					if (SisoPath == TRUE)	//SISO
					{
						 CalFlag = TRUE;	//Siso 0 Clear
					}
					else CalFlag = FALSE;	//Mimo Cal
				}
				else
				{
					CalFlag = FALSE;
				}
			}
		}
#ifdef NEVER
		else	//Siso만 사용. Mimo Power Zero,   
		{	
			UseFaCnt = 0;
			TotalFaCnt = 0;
			FaLogData = 0;		// 15M, 20M인 경우 FaLogData = 0;
			CalFlag = FALSE;
		}
#endif 

		if (DebugCheckFunc(DEBUG_3TH_FWD_OUT_CAL, DEBUG_2ND_TX_ENABLE))
		{
			fw_dbgf( D_POLL, VT_RED "SisoPath[%d], TotalFaCnt[%d], UseFaCnt[%d], CalFlag[%d]\n" VT_END, SisoPath, TotalFaCnt, UseFaCnt, CalFlag);
		}


#if 1
#if 0
		if ((SisoPath == FALSE) && (CalFlag == FALSE))		// Mimo, FA X
		{
			//WCDMA
			CalPwr1[0] = 0x00;
			CalPwr1[1] = 0x00;
			//LTE2.1G
			CalPwr2[0] = AmpRealPower[0];
			CalPwr2[1] = AmpRealPower[1];

			return;
		}
		else 
#endif
		if (SisoPath == TRUE)	//SISO
		{
			//if ((CalFlag == FALSE) ||
			if ((CalFlag == TRUE) && (UseFaCnt == 0))
			{
				//WCDMA
				CalPwr1[0] = 0x00;
				CalPwr1[1] = 0x00;
				//LTE2.1G
				CalPwr2[0] = AmpRealPower[0];
				CalPwr2[1] = AmpRealPower[1];

				return;
			}
			else  //Cal
			{

				if (DebugCheckFunc(DEBUG_3TH_FWD_OUT_CAL, DEBUG_2ND_TX_ENABLE)) fw_dbgf( D_POLL, VT_YELLOW "FaLogData[%f]\n" VT_END, FaLogData);

				x = (double)DigPwr1_0dot1dB - (double)DigAttn_3G_0dot1dB;//2016-08-29 + (double)FaLogData*10.;
				y = (double)DigPwr2_0dot1dB - (double)DigAttn_Lte21_0dot1dB;
				
			
				if (DebugCheckFunc(DEBUG_3TH_FWD_OUT_CAL, DEBUG_2ND_TX_ENABLE))
				{
					fw_dbgf( D_POLL, VT_YELLOW "x[%f]\n" VT_END,x);
					fw_dbgf( D_POLL, VT_YELLOW "y[%f]\n" VT_END,y);

					fw_dbgf( D_POLL, VT_YELLOW "DigPwr1_0dot1dB[%f]\n" VT_END,(double)DigPwr1_0dot1dB);
					fw_dbgf( D_POLL, VT_YELLOW "DigPwr2_0dot1dB[%f]\n" VT_END,(double)DigPwr2_0dot1dB);
				}

				dDigPwr1 = pow( 10.,(double)x / 100.) / ((pow( 10.,(double)x / 100.)) + (pow( 10.,(double)y / 100.)));
				dDigPwr2 = pow( 10.,(double)y / 100.) / ((pow( 10.,(double)x / 100.)) + (pow( 10.,(double)y / 100.)));


				if (DebugCheckFunc(DEBUG_3TH_FWD_OUT_CAL, DEBUG_2ND_TX_ENABLE))
				{
					fw_dbgf( D_POLL, VT_YELLOW "dDigPwr1[%f]\n" VT_END,dDigPwr1);
					fw_dbgf( D_POLL, VT_YELLOW "dDigPwr2[%f]\n" VT_END,dDigPwr2);
				}

				dDigPwr1 = (10. * log10(dDigPwr1 * (pow( 10.,(double)AmpPwr / 100.))));
				dDigPwr2 = (10. * log10(dDigPwr2 * (pow( 10.,(double)AmpPwr / 100.))));

				if (DebugCheckFunc(DEBUG_3TH_FWD_OUT_CAL, DEBUG_2ND_TX_ENABLE))
				{
					fw_dbgf( D_POLL, VT_YELLOW "retCalPwr1[%f]\n" VT_END,dDigPwr1);
					fw_dbgf( D_POLL, VT_YELLOW "retCalPwr2[%f]\n" VT_END,dDigPwr2);
				}

				retCalPwr1 = (INT16S)(dDigPwr1*10.);
				retCalPwr2 = (INT16S)(dDigPwr2*10.);

				if (DebugCheckFunc(DEBUG_3TH_FWD_OUT_CAL, DEBUG_2ND_TX_ENABLE))
				{
					fw_dbgf( D_POLL, VT_YELLOW "retCalPwr1[0x%X][%d]\n" VT_END,retCalPwr1, retCalPwr1);
					fw_dbgf( D_POLL, VT_YELLOW "retCalPwr2[0x%X][%d]\n" VT_END,retCalPwr2, retCalPwr2);		
				}

			}
		}
		else if (SisoPath == FALSE)		//MIMO
		{
			//if ((CalFlag == FALSE) ||		//2014-06-11
			if	((CalFlag == TRUE) && (UseFaCnt == 0))	//)		//2014-06-11
			{
				//WCDMA
				CalPwr1[0] = 0x00;
				CalPwr1[1] = 0x00;
				//LTE2.1G
				CalPwr2[0] = AmpRealPower[0];
				CalPwr2[1] = AmpRealPower[1];
				return;
			}
			else  //Cal
			{


				if (DebugCheckFunc(DEBUG_3TH_FWD_OUT_CAL, DEBUG_2ND_TX_ENABLE))
				{
					fw_dbgf( D_POLL, VT_YELLOW "FaLogData[%f]\n" VT_END, FaLogData);
				}

				x = (double)DigPwr1_0dot1dB - (double)DigAttn_3G_0dot1dB  + (double)FaLogData*10.;
				y = (double)DigPwr2_0dot1dB - (double)DigAttn_Lte21_0dot1dB;
				
			
				if (DebugCheckFunc(DEBUG_3TH_FWD_OUT_CAL, DEBUG_2ND_TX_ENABLE))
				{
					fw_dbgf( D_POLL, VT_YELLOW "x[%f]\n" VT_END,x);
					fw_dbgf( D_POLL, VT_YELLOW "y[%f]\n" VT_END,y);

					fw_dbgf( D_POLL, VT_YELLOW "DigPwr1_0dot1dB[%f]\n" VT_END,(double)DigPwr1_0dot1dB);
					fw_dbgf( D_POLL, VT_YELLOW "DigPwr2_0dot1dB[%f]\n" VT_END,(double)DigPwr2_0dot1dB);
				}

				dDigPwr1 = pow( 10.,(double)x / 100.) / ((pow( 10.,(double)x / 100.)) + (pow( 10.,(double)y / 100.)));
				dDigPwr2 = pow( 10.,(double)y / 100.) / ((pow( 10.,(double)x / 100.)) + (pow( 10.,(double)y / 100.)));


				if (DebugCheckFunc(DEBUG_3TH_FWD_OUT_CAL, DEBUG_2ND_TX_ENABLE))
				{
					fw_dbgf( D_POLL, VT_YELLOW "dDigPwr1[%f]\n" VT_END,dDigPwr1);
					fw_dbgf( D_POLL, VT_YELLOW "dDigPwr2[%f]\n" VT_END,dDigPwr2);
				}

				dDigPwr1 = (10. * log10(dDigPwr1 * (pow( 10.,(double)AmpPwr / 100.))));
				dDigPwr2 = (10. * log10(dDigPwr2 * (pow( 10.,(double)AmpPwr / 100.))));

				if (DebugCheckFunc(DEBUG_3TH_FWD_OUT_CAL, DEBUG_2ND_TX_ENABLE))
				{
					fw_dbgf( D_POLL, VT_YELLOW "retCalPwr1[%f]\n" VT_END,dDigPwr1);
					fw_dbgf( D_POLL, VT_YELLOW "retCalPwr2[%f]\n" VT_END,dDigPwr2);
				}

				retCalPwr1 = (INT16S)(dDigPwr1*10.);
				retCalPwr2 = (INT16S)(dDigPwr2*10.);

				if (DebugCheckFunc(DEBUG_3TH_FWD_OUT_CAL, DEBUG_2ND_TX_ENABLE))
				{
					fw_dbgf( D_POLL, VT_YELLOW "retCalPwr1[0x%X][%d]\n" VT_END,retCalPwr1, retCalPwr1);
					fw_dbgf( D_POLL, VT_YELLOW "retCalPwr2[0x%X][%d]\n" VT_END,retCalPwr2, retCalPwr2);
				}
			}
		}		

#endif
		
		if ((retCalPwr1 < 100) && (retCalPwr2 < 100))	//10 이하면 0으로 처리
		{
			CalPwr1[0] = 0;
			CalPwr1[1] = 0;
			CalPwr2[0] = 0;
			CalPwr2[1] = 0;
		}
		else if (retCalPwr1 < 100) 	//10 이하면 0으로 처리
		{
			CalPwr1[0] = 0;
			CalPwr1[1] = 0;
			CalPwr2[0] = (INT8S)(retCalPwr2 / 10L);
			CalPwr2[1] = (INT8S)(retCalPwr2 % 10L);
		}
		else if (retCalPwr2 < 100)	//10 이하면 0으로 처리
		{
			CalPwr2[0] = 0;
			CalPwr2[1] = 0;
			CalPwr1[0] = (INT8S)(retCalPwr1 / 10L);
			CalPwr1[1] = (INT8S)(retCalPwr1 % 10L);
		}
		else
		{
			CalPwr1[0] = (INT8S)(retCalPwr1 / 10L);
			CalPwr1[1] = (INT8S)(retCalPwr1 % 10L);

			CalPwr2[0] = (INT8S)(retCalPwr2 / 10L);
			CalPwr2[1] = (INT8S)(retCalPwr2 % 10L);
		}

		//USART1Printf("CalPwr1[0x%X][%d]\n",CalPwr1[0], CalPwr1[1]);
		///USART1Printf("CalPwr2[0x%X][%d]\n",CalPwr2[0], CalPwr2[1]);
//		USART1Printf("\n");
		
	}
*/
}

void FwdOut2G_0_8GPwrCal(INT8S *AmpRealPower, INT16S DigPwr1, INT16S DigPwr2, INT8S *CalPwr1, INT8S *CalPwr2, INT8U AmpOnOff, INT8U USE1, INT8U USE2, INT8U Att_2G, INT8U Att_Lte08)					
{
	//AmpRealPower:정수부, 소수부, DigPwr1,DigPwr2 : 0.1dB Step, CalPwr1,2 : 정수부, 소수부

	INT16S AmpPwr = (INT16S)((AmpRealPower[0] * 10) + AmpRealPower[1]);		//AmpPwr : 0.1dB Step
	INT16S DigPwr1_0dot1dB = 0;
	INT16S DigPwr2_0dot1dB = 0;
	INT16S DigAttn_2G_0dot1dB = 0;
	INT16S DigAttn_Lte08_0dot1dB = 0;

	double dDigPwr1 = 0;
	double dDigPwr2 = 0;
	INT16S retCalPwr1 = 0, retCalPwr2 = 0;
	
	double x = 0;
	double y = 0;

	if ((AmpOnOff != ENABLE) ||
		((USE1 != _USE) && (USE2 != _USE)) ||
		( AmpPwr <= 0 ))
//	if ((USE1 != _USE) && (USE2 != _USE))

	{
		CalPwr1[0] = 0x00;
		CalPwr1[1] = 0x00;
		
		CalPwr2[0] = 0x00;
		CalPwr2[1] = 0x00;

		if (DebugCheckFunc(DEBUG_3TH_FWD_OUT_CAL, DEBUG_2ND_TX_ENABLE))
		{
			fw_dbgf( D_POLL, VT_RED "Return 1 AmpOnOff[%d] USE1[%d] USE1[%d] AmpPwr[%d]\n" VT_END, AmpOnOff, USE1, USE2, AmpPwr);
		}	
		return ;
	}

	if (USE1 != _USE)
 	{
		CalPwr1[0] = 0x00;
		CalPwr1[1] = 0x00;
		
		CalPwr2[0] = AmpRealPower[0];
		CalPwr2[1] = AmpRealPower[1];

		if (DebugCheckFunc(DEBUG_3TH_FWD_OUT_CAL, DEBUG_2ND_TX_ENABLE))
		{
			fw_dbgf( D_POLL, VT_RED "Return 2 AmpOnOff[%d] USE1[%d] USE1[%d] AmpPwr[%d]\n" VT_END, AmpOnOff, USE1, USE2, AmpPwr);
		}	
		return ;
	}
	
	if (USE2 != _USE)
 	{
		CalPwr1[0] = AmpRealPower[0];
		CalPwr1[1] = AmpRealPower[1];
		
		CalPwr2[0] = 0x00;
		CalPwr2[1] = 0x00;

		if (DebugCheckFunc(DEBUG_3TH_FWD_OUT_CAL, DEBUG_2ND_TX_ENABLE))
		{
			fw_dbgf( D_POLL, VT_RED "Return 3 AmpOnOff[%d] USE1[%d] USE1[%d] AmpPwr[%d]\n" VT_END, AmpOnOff, USE1, USE2, AmpPwr);
		}	
		return ;
	}

	//2018-08-06 Payload Off Power Cal
	if ((g_IRoSts->RvsSpuriousPayloadUse.PayLoadOff._2G_S == DISABLE) && (g_IRoSts->RvsSpuriousPayloadUse.PayLoadOff.Lte08_S == DISABLE))
	{
		CalPwr1[0] = 0x00;
		CalPwr1[1] = 0x00;
		
		CalPwr2[0] = 0x00;
		CalPwr2[1] = 0x00;
		if (DebugCheckFunc(DEBUG_3TH_FWD_OUT_CAL, DEBUG_2ND_TX_ENABLE))
		{
			fw_dbgf( D_POLL, VT_RED "Return 3 PayLoadOff[%d,%d] AmpPwr[%d]\n" VT_END, g_IRoSts->RvsSpuriousPayloadUse.PayLoadOff._2G_S, g_IRoSts->RvsSpuriousPayloadUse.PayLoadOff.Lte08_S, AmpPwr);
		}	
		return ;

	}
	else if ((g_IRoSts->RvsSpuriousPayloadUse.PayLoadOff._2G_S == DISABLE) && (g_IRoSts->RvsSpuriousPayloadUse.PayLoadOff.Lte08_S == ENABLE))
	{
		//CDMA
		CalPwr1[0] = 0x00;
		CalPwr1[1] = 0x00;
		//LTE 0.8G
		CalPwr2[0] = AmpRealPower[0];
		CalPwr2[1] = AmpRealPower[1];
		if (DebugCheckFunc(DEBUG_3TH_FWD_OUT_CAL, DEBUG_2ND_TX_ENABLE))
		{
			fw_dbgf( D_POLL, VT_RED "Return 3 PayLoadOff[%d,%d] AmpPwr[%d]\n" VT_END, g_IRoSts->RvsSpuriousPayloadUse.PayLoadOff._2G_S, g_IRoSts->RvsSpuriousPayloadUse.PayLoadOff.Lte08_S, AmpPwr);
		}	
		return ;

	}
	else if ((g_IRoSts->RvsSpuriousPayloadUse.PayLoadOff._2G_S == ENABLE) && (g_IRoSts->RvsSpuriousPayloadUse.PayLoadOff.Lte08_S == DISABLE))
	{
		//CDMA
		CalPwr1[0] = AmpRealPower[0];
		CalPwr1[1] = AmpRealPower[1];
		//LTE 0.8G
		CalPwr2[0] = 0x00;
		CalPwr2[1] = 0x00;
		if (DebugCheckFunc(DEBUG_3TH_FWD_OUT_CAL, DEBUG_2ND_TX_ENABLE))
		{
			fw_dbgf( D_POLL, VT_RED "Return 3 PayLoadOff[%d,%d] AmpPwr[%d]\n" VT_END, g_IRoSts->RvsSpuriousPayloadUse.PayLoadOff._2G_S, g_IRoSts->RvsSpuriousPayloadUse.PayLoadOff.Lte08_S, AmpPwr);
		}	
		return ;

	}		
		

	{
		if (DebugCheckFunc(DEBUG_3TH_FWD_OUT_CAL, DEBUG_2ND_TX_ENABLE))
		{
			fw_dbgf( D_POLL, VT_YELLOW "DigPwr1[0x%X][%d]\n" VT_END,DigPwr1, DigPwr1);
			fw_dbgf( D_POLL, VT_YELLOW "DigPwr2[0x%X][%d]\n" VT_END,DigPwr2, DigPwr2);
		}	
	

		DigPwr1_0dot1dB =  DigPwr1 * 5;			// a,  0.1dB Step으로 변환
		DigPwr2_0dot1dB =  DigPwr2 * 5;			// b,  0.1dB Step으로 변환

		DigAttn_2G_0dot1dB 		= Att_2G * 5;	//	0.1dB Step으로 변환
		DigAttn_Lte08_0dot1dB 	= Att_Lte08 * 5;	//	0.1dB Step으로 변환

		x = (double)DigPwr1_0dot1dB - (double)DigAttn_2G_0dot1dB;
		y = (double)DigPwr2_0dot1dB - (double)DigAttn_Lte08_0dot1dB;
		
	
		if (DebugCheckFunc(DEBUG_3TH_FWD_OUT_CAL, DEBUG_2ND_TX_ENABLE))
		{
			fw_dbgf( D_POLL, VT_YELLOW "x[%f]\n" VT_END,x);
			fw_dbgf( D_POLL, VT_YELLOW "y[%f]\n" VT_END,y);

			fw_dbgf( D_POLL, VT_YELLOW "DigPwr1_0dot1dB[%f]\n" VT_END,(double)DigPwr1_0dot1dB);
			fw_dbgf( D_POLL, VT_YELLOW "DigPwr2_0dot1dB[%f]\n" VT_END,(double)DigPwr2_0dot1dB);
		}

		dDigPwr1 = pow( 10.,(double)x / 100.) / ((pow( 10.,(double)x / 100.)) + (pow( 10.,(double)y / 100.)));
		dDigPwr2 = pow( 10.,(double)y / 100.) / ((pow( 10.,(double)x / 100.)) + (pow( 10.,(double)y / 100.)));


		if (DebugCheckFunc(DEBUG_3TH_FWD_OUT_CAL, DEBUG_2ND_TX_ENABLE))
		{
			fw_dbgf( D_POLL, VT_YELLOW "dDigPwr1[%f]\n" VT_END,dDigPwr1);
			fw_dbgf( D_POLL, VT_YELLOW "dDigPwr2[%f]\n" VT_END,dDigPwr2);
		}

		dDigPwr1 = (10. * log10(dDigPwr1 * (pow( 10.,(double)AmpPwr / 100.)))) + 0.01;		//2016-11-21;
		dDigPwr2 = (10. * log10(dDigPwr2 * (pow( 10.,(double)AmpPwr / 100.)))) + 0.01;		//2016-11-21;

		if (DebugCheckFunc(DEBUG_3TH_FWD_OUT_CAL, DEBUG_2ND_TX_ENABLE))
		{
			fw_dbgf( D_POLL, VT_YELLOW "retCalPwr1[%f]\n" VT_END,dDigPwr1);
			fw_dbgf( D_POLL, VT_YELLOW "retCalPwr2[%f]\n" VT_END,dDigPwr2);
		}

		retCalPwr1 = (INT16S)(dDigPwr1*10.);
		retCalPwr2 = (INT16S)(dDigPwr2*10.);

		if (DebugCheckFunc(DEBUG_3TH_FWD_OUT_CAL, DEBUG_2ND_TX_ENABLE))
		{
			fw_dbgf( D_POLL, VT_YELLOW "retCalPwr1[0x%X][%d]\n" VT_END,retCalPwr1, retCalPwr1);
			fw_dbgf( D_POLL, VT_YELLOW "retCalPwr2[0x%X][%d]\n" VT_END,retCalPwr2, retCalPwr2);		
		}
		
		if ((retCalPwr1 < 100) && (retCalPwr2 < 100))	//10 이하면 0으로 처리
		{
			CalPwr1[0] = 0;
			CalPwr1[1] = 0;
			CalPwr2[0] = 0;
			CalPwr2[1] = 0;
		}
		else if (retCalPwr1 < 100) 	//10 이하면 0으로 처리
		{
			CalPwr1[0] = 0;
			CalPwr1[1] = 0;
			CalPwr2[0] = (INT8S)(retCalPwr2 / 10L);
			CalPwr2[1] = (INT8S)(retCalPwr2 % 10L);
		}
		else if (retCalPwr2 < 100)	//10 이하면 0으로 처리
		{
			CalPwr2[0] = 0;
			CalPwr2[1] = 0;
			CalPwr1[0] = (INT8S)(retCalPwr1 / 10L);
			CalPwr1[1] = (INT8S)(retCalPwr1 % 10L);
		}
		else
		{
			CalPwr1[0] = (INT8S)(retCalPwr1 / 10L);
			CalPwr1[1] = (INT8S)(retCalPwr1 % 10L);

			CalPwr2[0] = (INT8S)(retCalPwr2 / 10L);
			CalPwr2[1] = (INT8S)(retCalPwr2 % 10L);
		}

		//USART1Printf("CalPwr1[0x%X][%d]\n",CalPwr1[0], CalPwr1[1]);
		///USART1Printf("CalPwr2[0x%X][%d]\n",CalPwr2[0], CalPwr2[1]);
//		USART1Printf("\n");
		
	}
}

void FwdOut2_6GPwrCal(INT8S *AmpRealPower, INT16S DigPwr1, INT16S DigPwr2, INT8S *CalPwr1, INT8S *CalPwr2, INT8U AmpOnOff, INT8U USE, INT8U Att_Lte26_20M, INT8U Att_Lte26_10M, INT8U SisoPath)		//2018-08-06 Payload Off Power Cal			
{
	//AmpRealPower:정수부, 소수부, DigPwr1,DigPwr2 : 0.1dB Step, CalPwr1,2 : 정수부, 소수부

	INT16S AmpPwr = (INT16S)((AmpRealPower[0] * 10) + AmpRealPower[1]);		//AmpPwr : 0.1dB Step
	INT16S DigPwr1_0dot1dB = 0;
	INT16S DigPwr2_0dot1dB = 0;
	INT16S DigAttn_Lte26_20M_0dot1dB = 0;
	INT16S DigAttn_Lte26_10M_0dot1dB = 0;

	double dDigPwr1 = 0;
	double dDigPwr2 = 0;
	INT16S retCalPwr1 = 0, retCalPwr2 = 0;
	
	double x = 0;
	double y = 0;

	if ((AmpOnOff != ENABLE) ||
		(USE != _USE) ||
		( AmpPwr <= 10 ))
	{
		CalPwr1[0] = 0x00;
		CalPwr1[1] = 0x00;
		
		CalPwr2[0] = 0x00;
		CalPwr2[1] = 0x00;

		if (DebugCheckFunc(DEBUG_3TH_FWD_OUT_CAL, DEBUG_2ND_TX_ENABLE))
		{
			fw_dbgf( D_POLL, VT_RED "Return 1 AmpOnOff[%d] USE[%d] AmpPwr[%d]\n" VT_END, AmpOnOff, USE, AmpPwr);
		}	
		return ;
	}


	if (g_IRoSts->BandSelect_Lte26 == LTE26_BANDSEL_10M)
	{
		CalPwr1[0] = 0x00;
		CalPwr1[1] = 0x00;
		
		CalPwr2[0] = AmpRealPower[0];
		CalPwr2[1] = AmpRealPower[1];

		if (DebugCheckFunc(DEBUG_3TH_FWD_OUT_CAL, DEBUG_2ND_TX_ENABLE))
		{
			fw_dbgf( D_POLL, VT_RED "2.6G Band 10M[%d] return\n" VT_END, g_IRoSts->BandSelect_Lte26);
		}	
		return ;
	}
	else if (g_IRoSts->BandSelect_Lte26 == LTE26_BANDSEL_20M)
	{
		CalPwr1[0] = AmpRealPower[0];
		CalPwr1[1] = AmpRealPower[1];
		
		CalPwr2[0] = 0x00;
		CalPwr2[1] = 0x00;

		if (DebugCheckFunc(DEBUG_3TH_FWD_OUT_CAL, DEBUG_2ND_TX_ENABLE))
		{
			fw_dbgf( D_POLL, VT_RED "2.6G Band 10M[%d] return\n" VT_END, g_IRoSts->BandSelect_Lte26);
		}	
		return ;
	}

	//2018-08-06 Payload Off Power Cal
	if (SisoPath == TRUE)
	{
		if ((g_IRoSts->RvsSpuriousPayloadUse.PayLoadOff.Lte26_20M_S == DISABLE) && (g_IRoSts->RvsSpuriousPayloadUse.PayLoadOff.Lte26_10M_S == DISABLE))
		{
			CalPwr1[0] = 0x00;
			CalPwr1[1] = 0x00;
			
			CalPwr2[0] = 0x00;
			CalPwr2[1] = 0x00;
			if (DebugCheckFunc(DEBUG_3TH_FWD_OUT_CAL, DEBUG_2ND_TX_ENABLE))
			{
				fw_dbgf( D_POLL, VT_RED "Return 3 PayLoadOff[%d,%d] AmpPwr[%d]\n" VT_END, g_IRoSts->RvsSpuriousPayloadUse.PayLoadOff.Lte26_20M_S, g_IRoSts->RvsSpuriousPayloadUse.PayLoadOff.Lte26_10M_S, AmpPwr);
			}	
			return ;

		}
		else if ((g_IRoSts->RvsSpuriousPayloadUse.PayLoadOff.Lte26_20M_S == DISABLE) && (g_IRoSts->RvsSpuriousPayloadUse.PayLoadOff.Lte26_10M_S == ENABLE))
		{
			//LTE 2.6G 10M
			CalPwr1[0] = 0x00;
			CalPwr1[1] = 0x00;
			//LTE 2.6G 10M
			CalPwr2[0] = AmpRealPower[0];
			CalPwr2[1] = AmpRealPower[1];
			if (DebugCheckFunc(DEBUG_3TH_FWD_OUT_CAL, DEBUG_2ND_TX_ENABLE))
			{
				fw_dbgf( D_POLL, VT_RED "Return 3 PayLoadOff[%d,%d] AmpPwr[%d]\n" VT_END, g_IRoSts->RvsSpuriousPayloadUse.PayLoadOff.Lte26_20M_S, g_IRoSts->RvsSpuriousPayloadUse.PayLoadOff.Lte26_10M_S, AmpPwr);
			}	
			return ;

		}
		else if ((g_IRoSts->RvsSpuriousPayloadUse.PayLoadOff.Lte26_20M_S == ENABLE) && (g_IRoSts->RvsSpuriousPayloadUse.PayLoadOff.Lte26_10M_S == DISABLE))
		{
			//LTE 2.6G 20M
			CalPwr1[0] = AmpRealPower[0];
			CalPwr1[1] = AmpRealPower[1];
			//LTE 2.6G 10M
			CalPwr2[0] = 0x00;
			CalPwr2[1] = 0x00;
			if (DebugCheckFunc(DEBUG_3TH_FWD_OUT_CAL, DEBUG_2ND_TX_ENABLE))
			{
				fw_dbgf( D_POLL, VT_RED "Return 3 PayLoadOff[%d,%d] AmpPwr[%d]\n" VT_END, g_IRoSts->RvsSpuriousPayloadUse.PayLoadOff.Lte26_20M_S, g_IRoSts->RvsSpuriousPayloadUse.PayLoadOff.Lte26_10M_S, AmpPwr);
			}	
			return ;

		}		
	}
	else //Mimo Path
	{
		if ((g_IRoSts->RvsSpuriousPayloadUse.PayLoadOff.Lte26_20M_M == DISABLE) && (g_IRoSts->RvsSpuriousPayloadUse.PayLoadOff.Lte26_10M_M == DISABLE))
		{
			CalPwr1[0] = 0x00;
			CalPwr1[1] = 0x00;
			
			CalPwr2[0] = 0x00;
			CalPwr2[1] = 0x00;
			if (DebugCheckFunc(DEBUG_3TH_FWD_OUT_CAL, DEBUG_2ND_TX_ENABLE))
			{
				fw_dbgf( D_POLL, VT_RED "Return 3 PayLoadOff[%d,%d] AmpPwr[%d]\n" VT_END, g_IRoSts->RvsSpuriousPayloadUse.PayLoadOff.Lte26_20M_M, g_IRoSts->RvsSpuriousPayloadUse.PayLoadOff.Lte26_10M_M, AmpPwr);
			}	
			return ;

		}
		else if ((g_IRoSts->RvsSpuriousPayloadUse.PayLoadOff.Lte26_20M_M == DISABLE) && (g_IRoSts->RvsSpuriousPayloadUse.PayLoadOff.Lte26_10M_M == ENABLE))
		{
			//LTE 2.6G 20M
			CalPwr1[0] = 0x00;
			CalPwr1[1] = 0x00;
			//LTE 2.6G 10M
			CalPwr2[0] = AmpRealPower[0];
			CalPwr2[1] = AmpRealPower[1];
			if (DebugCheckFunc(DEBUG_3TH_FWD_OUT_CAL, DEBUG_2ND_TX_ENABLE))
			{
				fw_dbgf( D_POLL, VT_RED "Return 3 PayLoadOff[%d,%d] AmpPwr[%d]\n" VT_END, g_IRoSts->RvsSpuriousPayloadUse.PayLoadOff.Lte26_20M_M, g_IRoSts->RvsSpuriousPayloadUse.PayLoadOff.Lte26_10M_M, AmpPwr);
			}	
			return ;

		}
		else if ((g_IRoSts->RvsSpuriousPayloadUse.PayLoadOff.Lte26_20M_M == ENABLE) && (g_IRoSts->RvsSpuriousPayloadUse.PayLoadOff.Lte26_10M_M == DISABLE))
		{
			//LTE 2.6G 20M
			CalPwr1[0] = AmpRealPower[0];
			CalPwr1[1] = AmpRealPower[1];
			//LTE 2.6G 10M
			CalPwr2[0] = 0x00;
			CalPwr2[1] = 0x00;
			if (DebugCheckFunc(DEBUG_3TH_FWD_OUT_CAL, DEBUG_2ND_TX_ENABLE))
			{
				fw_dbgf( D_POLL, VT_RED "Return 3 PayLoadOff[%d,%d] AmpPwr[%d]\n" VT_END, g_IRoSts->RvsSpuriousPayloadUse.PayLoadOff.Lte26_20M_M, g_IRoSts->RvsSpuriousPayloadUse.PayLoadOff.Lte26_10M_M, AmpPwr);
			}	
			return ;

		}		
	}

	{
		if (DebugCheckFunc(DEBUG_3TH_FWD_OUT_CAL, DEBUG_2ND_TX_ENABLE))
		{
			fw_dbgf( D_POLL, VT_YELLOW "DigPwr1[0x%X][%d]\n" VT_END,DigPwr1, DigPwr1);
			fw_dbgf( D_POLL, VT_YELLOW "DigPwr2[0x%X][%d]\n" VT_END,DigPwr2, DigPwr2);
		}	
	

		DigPwr1_0dot1dB =  DigPwr1 * 5;			// a,  0.1dB Step으로 변환
		DigPwr2_0dot1dB =  DigPwr2 * 5;			// b,  0.1dB Step으로 변환

		DigAttn_Lte26_20M_0dot1dB = Att_Lte26_20M * 5;	//	0.1dB Step으로 변환
		DigAttn_Lte26_10M_0dot1dB = Att_Lte26_10M * 5;	//	0.1dB Step으로 변환

		x = (double)DigPwr1_0dot1dB - (double)DigAttn_Lte26_20M_0dot1dB;
		y = (double)DigPwr2_0dot1dB - (double)DigAttn_Lte26_10M_0dot1dB;
		
	
		if (DebugCheckFunc(DEBUG_3TH_FWD_OUT_CAL, DEBUG_2ND_TX_ENABLE))
		{
			fw_dbgf( D_POLL, VT_YELLOW "x[%f]\n" VT_END,x);
			fw_dbgf( D_POLL, VT_YELLOW "y[%f]\n" VT_END,y);

			fw_dbgf( D_POLL, VT_YELLOW "DigPwr1_0dot1dB[%f]\n" VT_END,(double)DigPwr1_0dot1dB);
			fw_dbgf( D_POLL, VT_YELLOW "DigPwr2_0dot1dB[%f]\n" VT_END,(double)DigPwr2_0dot1dB);
		}

		dDigPwr1 = pow( 10.,(double)x / 100.) / ((pow( 10.,(double)x / 100.)) + (pow( 10.,(double)y / 100.)));
		dDigPwr2 = pow( 10.,(double)y / 100.) / ((pow( 10.,(double)x / 100.)) + (pow( 10.,(double)y / 100.)));


		if (DebugCheckFunc(DEBUG_3TH_FWD_OUT_CAL, DEBUG_2ND_TX_ENABLE))
		{
			fw_dbgf( D_POLL, VT_YELLOW "dDigPwr1[%f]\n" VT_END,dDigPwr1);
			fw_dbgf( D_POLL, VT_YELLOW "dDigPwr2[%f]\n" VT_END,dDigPwr2);
		}

		dDigPwr1 = (10. * log10(dDigPwr1 * (pow( 10.,(double)AmpPwr / 100.)))) + 0.01;		//2016-11-21;
		dDigPwr2 = (10. * log10(dDigPwr2 * (pow( 10.,(double)AmpPwr / 100.)))) + 0.01;		//2016-11-21;

		if (DebugCheckFunc(DEBUG_3TH_FWD_OUT_CAL, DEBUG_2ND_TX_ENABLE))
		{
			fw_dbgf( D_POLL, VT_YELLOW "retCalPwr1[%f]\n" VT_END,dDigPwr1);
			fw_dbgf( D_POLL, VT_YELLOW "retCalPwr2[%f]\n" VT_END,dDigPwr2);
		}

		retCalPwr1 = (INT16S)(dDigPwr1*10.);
		retCalPwr2 = (INT16S)(dDigPwr2*10.);

		if (DebugCheckFunc(DEBUG_3TH_FWD_OUT_CAL, DEBUG_2ND_TX_ENABLE))
		{
			fw_dbgf( D_POLL, VT_YELLOW "retCalPwr1[0x%X][%d]\n" VT_END,retCalPwr1, retCalPwr1);
			fw_dbgf( D_POLL, VT_YELLOW "retCalPwr2[0x%X][%d]\n" VT_END,retCalPwr2, retCalPwr2);		
		}
		
		if ((retCalPwr1 < 100) && (retCalPwr2 < 100))	//10 이하면 0으로 처리
		{
			CalPwr1[0] = 0;
			CalPwr1[1] = 0;
			CalPwr2[0] = 0;
			CalPwr2[1] = 0;
		}
		else if (retCalPwr1 < 100) 	//10 이하면 0으로 처리
		{
			CalPwr1[0] = 0;
			CalPwr1[1] = 0;
			CalPwr2[0] = (INT8S)(retCalPwr2 / 10L);
			CalPwr2[1] = (INT8S)(retCalPwr2 % 10L);
		}
		else if (retCalPwr2 < 100)	//10 이하면 0으로 처리
		{
			CalPwr2[0] = 0;
			CalPwr2[1] = 0;
			CalPwr1[0] = (INT8S)(retCalPwr1 / 10L);
			CalPwr1[1] = (INT8S)(retCalPwr1 % 10L);
		}
		else
		{
			CalPwr1[0] = (INT8S)(retCalPwr1 / 10L);
			CalPwr1[1] = (INT8S)(retCalPwr1 % 10L);

			CalPwr2[0] = (INT8S)(retCalPwr2 / 10L);
			CalPwr2[1] = (INT8S)(retCalPwr2 % 10L);
		}

		//USART1Printf("CalPwr1[0x%X][%d]\n",CalPwr1[0], CalPwr1[1]);
		///USART1Printf("CalPwr2[0x%X][%d]\n",CalPwr2[0], CalPwr2[1]);
//		USART1Printf("\n");
		
	}
}

////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////
///////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////

//////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////
// ID, IP Calculation
//////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////
INT8U AmhsConnectionRo(ST_SubIDStr *ID)
{
	INT8U Ret = FALSE;
	
	if ( (ID->Data[0] == AMHS_AEMHSo_EMHSo_MHSo_ID) || (ID->Data[0] == AMHS_AEMHSo_EMHSx_MHSo_ID) ||
		 (ID->Data[0] == AMHS_AEMHSo_EMHSo_MHSx_ID) || (ID->Data[0] == AMHS_AEMHSo_EMHSx_MHSx_ID) ||
		 (ID->Data[0] == AMHS_AEMHSx_EMHSo_MHSo_ID) || (ID->Data[0] == AMHS_AEMHSx_EMHSx_MHSo_ID) ||
		 (ID->Data[0] == AMHS_AEMHSx_EMHSo_MHSx_ID) || (ID->Data[0] == AMHS_AEMHSx_EMHSx_MHSx_ID) )
	{
		if ( (ID->Data[0] == AMHS_AEMHSx_EMHSo_MHSx_ID) || (ID->Data[0] == AMHS_AEMHSx_EMHSx_MHSx_ID) ||
			 (ID->Data[0] == AMHS_AEMHSo_EMHSo_MHSx_ID) || (ID->Data[0] == AMHS_AEMHSo_EMHSx_MHSx_ID) )
		{
			//2016-08-30	if ( (ID->Data[0] & 0x0F) != ((ID->Data[1] >> 4) & 0x0F) )
			if (((ID->Data[1] >> 4) & 0x0F)	!= 0)	//2016-08-31		//if ( (ID->Data[0] & 0x0F) == ((ID->Data[1] >> 4) & 0x0F) )		//2016-08-31
			{
				//AMHS - Br5 46 50 40
				//AMHS - Br6 46 60 40
				//AMHS - Br7 46 70 40
				
				//AMHS - Br7 47 50 40
				//AMHS - Br7 47 70 40
				//AMHS - Br7 47 60 40
				
				//QMHS - Br6 46 00 00
				//QMHS - Br7 47 00 00
				Ret = TRUE;
			}
		}
		else
		{
			Ret = TRUE;
		}
	}

	return Ret;
}

//2016-01-21
INT8U AmhsFistSubIDValidCheck(INT8U ID)
{
	INT8U Ret = FALSE;
	switch(ID)
	{
		//AEMHS-AMHS
		case AMHS_AEMHSo_EMHSo_MHSo_ID:
		case AMHS_AEMHSo_EMHSx_MHSo_ID:
		case AMHS_AEMHSo_EMHSo_MHSx_ID:
		case AMHS_AEMHSo_EMHSx_MHSx_ID:
		//AMHS
		case AMHS_AEMHSx_EMHSo_MHSo_ID:
		case AMHS_AEMHSx_EMHSx_MHSo_ID:
		case AMHS_AEMHSx_EMHSo_MHSx_ID:
		case AMHS_AEMHSx_EMHSx_MHSx_ID:
			Ret = TRUE;
		break;
	}
	
	return Ret;
}
INT8U AmhsSubIDValidCheck(ST_SubIDStr *ID)
{
	INT8U Ret = FALSE;

	//Sub ID 0
	switch(ID->Data[0])
	{
		//AEMHS
		case AEMHS_EMHSo_ID:
		case AEMHS_EMHSx_ID:
		//AEMHS-AMHS
		case AMHS_AEMHSo_EMHSo_MHSo_ID:
		case AMHS_AEMHSo_EMHSx_MHSo_ID:

		//AMHS
		case AMHS_AEMHSx_EMHSo_MHSo_ID:
		case AMHS_AEMHSx_EMHSx_MHSo_ID:
			Ret = TRUE;				//2016-08-31
		break;
		
		case AMHS_AEMHSx_EMHSo_MHSx_ID:
		case AMHS_AEMHSx_EMHSx_MHSx_ID:
		case AMHS_AEMHSo_EMHSo_MHSx_ID:
		case AMHS_AEMHSo_EMHSx_MHSx_ID:		
			//2016-08-30	if ( (ID->Data[0] & 0x0F) != ((ID->Data[1] >> 4) & 0x0F) )
			//if ( (ID->Data[0] & 0x0F) == ((ID->Data[1] >> 4) & 0x0F) )		//2016-08-31
			if (((ID->Data[1] >> 4) & 0x0F)	!= 0)	//2016-08-31
			{
				//AMHS - Br5 46 50 40
				//AMHS - Br6 46 60 40
				//AMHS - Br7 46 70 40
				
				//AMHS - Br7 47 50 40
				//AMHS - Br7 47 70 40
				//AMHS - Br7 47 60 40
				
				//QMHS - Br6 46 00 00
				//QMHS - Br7 47 00 00
				Ret = TRUE;
			}
			//Ret = TRUE;
		break;
	}

	if (Ret == TRUE)
	{
		if ((ID->QSHS_QHUB_ID >= 0) && (ID->QSHS_QHUB_ID <= 11	))		// QSHS O, QSHS_QHUB_ID = 9,A,B       QMHS_BR_MAX))		//MHS Brach
		{

			if (ID->QSHS_QHUB == 0)				//K=0, AMHS - RO
			{
				if ((ID->QSHS_QHUB_ID >= 1) && (ID->QSHS_QHUB_ID <= QMHS_BR_MAX	))	//M
				{
					//OK
				}
				else
				{
					return FALSE;
				}
			}
			else if ((ID->QSHS_QHUB >= 1 ) && (ID->QSHS_QHUB <= QSHS_BR_MAX))	//K=1~8, ASHS - RO
			{
				if ( ((ID->QSHS_QHUB_ID >= 1) && (ID->QSHS_QHUB_ID >= 1))  ||		//M, K !=0, ASHS 연결 (M=1,2,3) (QSHS x)
					 ((ID->QSHS_QHUB_ID >= 9) && (ID->QSHS_QHUB_ID >= 11)) )			//M, K !=0, ASHS 연결 (M=9,A,B) (QSHS O)
				{
					//OK
				}
				else
				{
					return FALSE;
				}
																	
			}
			else
			{
				return FALSE;
			}
		}
/*
		else if ((ID->QSHS_QHUB >= 0) && (ID->QSHS_QHUB <= 0x0C))		//MHS = 0, SHS 1~8, HUB 9~0x0C
		{

		}
*/
		else
		{
			return FALSE;
		}	

/*	//2015-12-03
		if (((ID->QRO&0x7F) >= 0) && ((ID->QRO&0x7F) < QRO_MAX))		//RO ID 0~7//2015-11-25	if ((ID->QRO >= 0) && (ID->QRO < QRO_MAX))		//RO ID 0~7
		{

		}
		else
		{
			return FALSE;
		}			
*/
	}
	


#ifdef NEVER	//2016-03-09
	if (Ret == TRUE)
	{
		if ((ID->QSHS_QHUB_ID >= 0) && (ID->QSHS_QHUB_ID <= 11	))		// QSHS O, QSHS_QHUB_ID = 9,A,B       QMHS_BR_MAX))		//MHS Brach
		{

		}
		//else
		//{
		//	return FALSE;
		//}

		else if ((ID->QSHS_QHUB >= 0) && (ID->QSHS_QHUB <= 0x0C))		//MHS = 0, SHS 1~8, HUB 9~0x0C
		{

		}
		else
		{
			return FALSE;
		}	

/*	//2015-12-03
		if (((ID->QRO&0x7F) >= 0) && ((ID->QRO&0x7F) < QRO_MAX))		//RO ID 0~7//2015-11-25	if ((ID->QRO >= 0) && (ID->QRO < QRO_MAX))		//RO ID 0~7
		{

		}
		else
		{
			return FALSE;
		}			
*/
	}
	
#endif /* NEVER */
	return Ret;
}


void SysSubid_Vaild_Check(ST_SubIDStr * SrcID)
{
	if ((SrcID->Data[0] == 0xFF) && (SrcID->Data[1] == 0xFF) && (SrcID->Data[2] == 0xFF))
	{
		// 1st
		SrcID->Data[0] = AMHS_AEMHSx_EMHSx_MHSx_ID;
		// 2nd iMHS Branch 8
		SrcID->QSHS_QHUB_ID = QMHS_BR_MAX;
		SrcID->QSHS_QHUB = 0;
		// 3rd QRO 7
		SrcID->QRO = 0x07;
	}
	else
	{
		if (AmhsConnectionRo((ST_SubIDStr *)&g_SysSts->SysSubID) == TRUE)	//2016-01-18
		{
	//2015-11-10		if (SrcID->QEMHS > 1) SrcID->QEMHS = 1;
			//if (SrcID->ADDON > 1) SrcID->QEMHS = 1;
	//2015-11-10		if (SrcID->ADDON > 1) SrcID->ADDON = 1;
	//2015-11-10		if (SrcID->QMHS > QMHS_BR_MAX) SrcID->QMHS = QMHS_BR_MAX;
	//2015-11-10		if (SrcID->QSHS_QHUB_ID > QSHS_QHUB_MAX) SrcID->QSHS_QHUB_ID = QSHS_QHUB_MAX;
			if (SrcID->QSHS_QHUB > 0x0C) SrcID->QSHS_QHUB = 0x0C;
			//2015-11-24	if (SrcID->QRO > QRO_MAX) SrcID->QRO = QRO_MAX;
			SrcID->QRO &= 0x07;
		}

	}
}

INT8U iShsConnectCheck(ST_SubIDStr * SrcID)
{
	INT8U Ret = FALSE;
	
	if (SrcID->QSHS_QHUB == 0)		//QAMHS-RO, //QHUB-RO X
	{
		Ret = FALSE;
	}
	else if (((SrcID->QSHS_QHUB >= 0x01) && (SrcID->QSHS_QHUB <= 0x08)) && 
			 ( ((SrcID->QSHS_QHUB_ID >= 1) && (SrcID->QSHS_QHUB_ID <= 3)) ||
			   ((SrcID->QSHS_QHUB_ID >= 9) && (SrcID->QSHS_QHUB_ID <= 11)) ) ) 			//QiSHS-RO
	{
		Ret = TRUE;
	}

	return Ret;
}
		

INT8U SubIDToBroadcastIpInformation(ST_SubIDStr *ID)	
{

	if ((g_SysSts->SysSubID.Data[0] == ID->Data[0]) && 
		(g_SysSts->SysSubID.Data[1] == ID->Data[1]) && 
		(g_SysSts->SysSubID.Data[2] == ID->Data[2]))
	{
		//자신 RO ID
		return OWN_QRO_RET;
	}

//2015-11-10	memcpy((INT8U*)&g_SysSts->BroadcastSubID.Data[0], (INT8U*)ID, 3); 

//	USART1Printf("Broadcast SubID[0x%x][0x%x][0x%x]\n",BroadcastSubID.Data[0], BroadcastSubID.Data[1],BroadcastSubID.Data[2]);
#if 0
	fw_dbgf( D_COM_CK, VT_BLUE "Sys ID[0x%X][0x%X][0x%X], Recv ID [0x%X][0x%X][0x%X]\n" VT_END, 
							g_SysSts->SysSubID.Data[0], g_SysSts->SysSubID.Data[1], g_SysSts->SysSubID.Data[2],
							ID->Data[0], ID->Data[1], ID->Data[2]);
#endif /* NEVER */

	//2015-11-09
	if ( ((ID->Data[0] == AEMHS_EMHSo_ID) || (ID->Data[0] == AEMHS_EMHSx_ID)) && 
			   (ID->Data[1] == 0xFF) && 
			   (ID->Data[2] == 0xFF) )	//QAEMHS
	{	
		return QAEMHS_RET;
	}
	else if ( ( (ID->Data[0] == AMHS_AEMHSo_EMHSo_MHSo_ID) || (ID->Data[0] == AMHS_AEMHSo_EMHSx_MHSo_ID) ||
				(ID->Data[0] == AMHS_AEMHSo_EMHSo_MHSx_ID) || (ID->Data[0] == AMHS_AEMHSo_EMHSx_MHSx_ID) ||
				(ID->Data[0] == AMHS_AEMHSx_EMHSo_MHSo_ID) || (ID->Data[0] == AMHS_AEMHSx_EMHSx_MHSo_ID) ||
				(ID->Data[0] == AMHS_AEMHSx_EMHSo_MHSx_ID) || (ID->Data[0] == AMHS_AEMHSx_EMHSx_MHSx_ID) ) &&
			    (ID->Data[1] == 0xFF) && 
			    (ID->Data[2] == 0xFF) )	//QAMHS
	{	
		return QAMHS_RET;
	}	
	else if ( ( (ID->Data[0] == AMHS_AEMHSo_EMHSo_MHSo_ID) || (ID->Data[0] == AMHS_AEMHSo_EMHSx_MHSo_ID) ||
				(ID->Data[0] == AMHS_AEMHSo_EMHSo_MHSx_ID) || (ID->Data[0] == AMHS_AEMHSo_EMHSx_MHSx_ID) ||
				(ID->Data[0] == AMHS_AEMHSx_EMHSo_MHSo_ID) || (ID->Data[0] == AMHS_AEMHSx_EMHSx_MHSo_ID) ||
				(ID->Data[0] == AMHS_AEMHSx_EMHSo_MHSx_ID) || (ID->Data[0] == AMHS_AEMHSx_EMHSx_MHSx_ID) ) &&
				( ((ID->Data[1] == 0x1F) || (ID->Data[1] == 0x2F) || (ID->Data[1] == 0x3F)) || 
				  ((ID->Data[1] == 0x9F) || (ID->Data[1] == 0xAF) || (ID->Data[1] == 0xBF)) ) && //QAMHS-QASHS SUB ID 1
			    (ID->Data[2] == 0xFF) )	
	{	

			 if ((ID->Data[1] == 0x1F) || (ID->Data[1] == 0x9F)) return QASHS1_RET;
		else if ((ID->Data[1] == 0x2F) || (ID->Data[1] == 0xAF)) return QASHS2_RET;
		else if ((ID->Data[1] == 0x3F) || (ID->Data[1] == 0xBF)) return QASHS3_RET;
	}	
/*	//2015-11-16	AMHS-HUB X
	else if ( ( (ID->Data[0] == AMHS_AEMHSo_EMHSo_MHSo_ID) || (ID->Data[0] == AMHS_AEMHSo_EMHSx_MHSo_ID) ||
				(ID->Data[0] == AMHS_AEMHSo_EMHSo_MHSx_ID) || (ID->Data[0] == AMHS_AEMHSo_EMHSx_MHSx_ID) ||
				(ID->Data[0] == AMHS_AEMHSx_EMHSo_MHSo_ID) || (ID->Data[0] == AMHS_AEMHSx_EMHSx_MHSo_ID) ||
				(ID->Data[0] == AMHS_AEMHSx_EMHSo_MHSx_ID) || (ID->Data[0] == AMHS_AEMHSx_EMHSx_MHSx_ID) ) &&
			    ((ID->Data[1] & 0x0F) == 0x0E) && 	//QAMHS-QASHS
			    (ID->Data[2] == 0xFF) )	
	{	

			 if (ID->Data[1] == 0x1E) return QAHUB1_RET;
		else if (ID->Data[1] == 0x2E) return QAHUB2_RET;
		else if (ID->Data[1] == 0x3E) return QAHUB3_RET;
	}	
*/
	else if ((ID->Data[0] == 0x3F) && (ID->Data[1] == 0xFF) && (ID->Data[2] == 0xFF))	//QEMHS
	{	
		return QEMHS_RET;
	}
	else if (((ID->Data[0] & 0x0F) == 0x0F) && (ID->Data[1] == 0xFF) && (ID->Data[2] == 0xFF))	//QMHS
	//else if (((ID->Data[0] ) == 0x0F) && (ID->Data[1] == 0xFF) && (ID->Data[2] == 0xFF))	//QMHS
	{	
		return QMHS_RET;
	}
	else if (((ID->Data[0] & 0x0F) >= 0x01) && ((ID->Data[0] & 0x0F) <= QSHS_QHUB_MAX) && //SUB ID 0	//QSHS
			//12-12-05((ID->Data[1] == 0x1F) || (ID->Data[1] == 0x2F) || (ID->Data[1] == 0x3F)) &&	//SUB ID 1
			((ID->Data[1] & 0x0F) == 0x0F) &&	//SUB ID 1
			(ID->Data[2] == 0xFF)) 														//SUB ID 2
	{
		//12-12-05	 if (ID->Data[1] == 0x1F) return QSHS1_RET;
		//12-12-05else if (ID->Data[1] == 0x2F) return QSHS2_RET;
		//12-12-05else 						  return QSHS3_RET;
			 if ((ID->Data[0] & 0x0F) == 0x01) return QSHS1_RET;
		else if ((ID->Data[0] & 0x0F) == 0x02) return QSHS2_RET;
		else 						  		   return QSHS3_RET;
	}
	else if (((ID->Data[0] & 0x0F) >= 0x01) && ((ID->Data[0] & 0x0F) <= QSHS_QHUB_MAX) && //SUB ID 0	//QEHUB
		//12-12-05((ID->Data[1] == 0x1E) || (ID->Data[1] == 0x2E) || (ID->Data[1] == 0x3E)) &&	//SUB ID 1
		((ID->Data[1] & 0x0F) == 0x0E) &&	//SUB ID 1
		(ID->Data[2] == 0xFF)) 															//SUB ID 2
	{
		//12-12-05	 if (ID->Data[1] == 0x1E) return QHUB1_RET;
		//12-12-05else if (ID->Data[1] == 0x2E) return QHUB2_RET;
		//12-12-05else 						  return QHUB3_RET;
			 if ((ID->Data[0] & 0x0F) == 0x01) return QHUB1_RET;
		else if ((ID->Data[0] & 0x0F) == 0x02) return QHUB2_RET;
		else 						 		   return QHUB3_RET;
	}
	
	return QRO_RET; // 다른 RO
}

void SubIDToOwnIpMacInformation(ST_SubIDStr *ID, INT8U DtuIpChk)
{
	INT8U i = 0;
	INT8U M = 0x00, K = 0x00, N = 0x00;
	INT8U AmhsRoFlag = FALSE;

	g_SysSts->IPSts.OwnIp.SubnetAddr[0] = 255;		//FIX
	g_SysSts->IPSts.OwnIp.SubnetAddr[1] = 255;		//FIX
	g_SysSts->IPSts.OwnIp.SubnetAddr[2] = 0;		//FIX
	g_SysSts->IPSts.OwnIp.SubnetAddr[3] = 0; 		//FIX

	g_SysSts->IPSts.OwnIp.IpAddr[0] = 192;			//FIX	
	g_SysSts->IPSts.OwnIp.IpAddr[1] = 168;			//FIX

	g_SysSts->IPSts.OwnIp.GatewayAddr[0] = 192;		//FIX
	g_SysSts->IPSts.OwnIp.GatewayAddr[1] = 168;		//FIX
	g_SysSts->IPSts.OwnIp.GatewayAddr[2] = 0;		//FIX
	g_SysSts->IPSts.OwnIp.GatewayAddr[3] = 1;		//FIX


	g_SysSts->IPSts.GroupPort = 20000;				//FIX

	g_SysSts->IPSts.ODUIp[DTU_SISO].IpAddr[0] = 192;	//FIX
	g_SysSts->IPSts.ODUIp[DTU_SISO].IpAddr[1] = 168;	//FIX
	
	g_SysSts->IPSts.ODUIp[DTU_MIMO].IpAddr[0] = 192;	//FIX
	g_SysSts->IPSts.ODUIp[DTU_MIMO].IpAddr[1] = 168;	//FIX

//	g_SysSts->IPSts.ODUPort = ETH_GROUP_PORT;	//고정.


	for( i = 0; i < 3; i++)
	{
		g_SysSts->IPSts.OwnIp.MacAddr[i] = 0x00; 	//고정.
	}
/*
#ifdef IP_CONVERT_DEBUG
	USART1Printf("ID[0x%02X][0x%02X][0x%02X]\n",ID->Data[0],ID->Data[1],ID->Data[2]);
	USART1Printf("QMHS[0x%02X]\n",ID->QMHS);
	USART1Printf("QSHS_QHUB[0x%02X]\n",ID->QSHS_QHUB);
	USART1Printf("QRO[0x%02X]\n",ID->QRO);
#endif
*/

	if ((ID->Data[0] == 0xFF) &&
		(ID->Data[1] == 0xFF) &&
		(ID->Data[2] == 0xFF))
	{
		//Default IP
		g_SysSts->IPSts.OwnIp.IpAddr[2] = 0x00;
		g_SysSts->IPSts.OwnIp.IpAddr[3] = 150;
		
		// RO 자기 자신 MAC
		g_SysSts->IPSts.OwnIp.MacAddr[3] = 0xF0;
		g_SysSts->IPSts.OwnIp.MacAddr[4] = 0xF0;
		g_SysSts->IPSts.OwnIp.MacAddr[5] = 0xF0;
	
		// RO ODU IP 
		g_SysSts->IPSts.ODUIp[DTU_SISO].IpAddr[2] = 0x00;
		g_SysSts->IPSts.ODUIp[DTU_SISO].IpAddr[3] = 151;
		
		g_SysSts->IPSts.ODUIp[DTU_MIMO].IpAddr[2] = 0x00;
		g_SysSts->IPSts.ODUIp[DTU_MIMO].IpAddr[3] = 152;		//2016-07-21 check?
		
	}
	else
	{
		AmhsRoFlag = AmhsConnectionRo(ID);

		if (AmhsRoFlag == TRUE)		//2015-11-10
		{
			M = ID->QSHS_QHUB_ID;			//AMHS Branch
		}
		else
		{
			M = ID->QMHS;		//M은 QEMSH 유무에 상관없이 사용안함->
		}

		if ((ID->QSHS_QHUB & 0x0F) > 0x08)			//QEHUB 연결
		{
			K = (ID->QSHS_QHUB & 0x07);//(ID->QSHS_QHUB & 0x80);
		}
		else if (ID->QSHS_QHUB != 0x00) //QSHS 연결
		{
			K = (ID->QSHS_QHUB & 0x0F);
		}
		else									//QMHS 연결
		{
			K = (ID->QSHS_QHUB & 0x0F);
		}

		N = ID->QRO & 0x07;	//2015-11-24	N = ID->QRO;
		
	#if 0//def IP_CONVERT_DEBUG
		USART1Printf("M[%d]K[%d]N[%d]\n",M,K,N);
	#endif	
	
		// RO 자기 자신 IP 
		g_SysSts->IPSts.OwnIp.IpAddr[2] = (M << 4) + K;
		
		if (AmhsRoFlag == TRUE)
		{
			g_SysSts->IPSts.OwnIp.IpAddr[3] = N + 1 + 30;
		}
		else
		{
			g_SysSts->IPSts.OwnIp.IpAddr[3] = N + 1 + 10;
		}
		

	//	g_SysSts->IPSts.OwnIp.GatewayAddr[2] = g_SysSts->IPSts.OwnIp.IpAddr[2];	
	//	g_SysSts->IPSts.OwnIp.GatewayAddr[3] = 1;		
		
		// RO 자기 자신 MAC
		g_SysSts->IPSts.OwnIp.MacAddr[3] = M;
		g_SysSts->IPSts.OwnIp.MacAddr[4] = K;

		if (AmhsRoFlag == TRUE)
		{
			g_SysSts->IPSts.OwnIp.MacAddr[5] = N + 1 + 30;
		}
		else
		{
			g_SysSts->IPSts.OwnIp.MacAddr[5] = N + 1 + 10;
		}		

		// RO ODU IP 
		g_SysSts->IPSts.ODUIp[DTU_SISO].IpAddr[2] = (M << 4) + K;
		g_SysSts->IPSts.ODUIp[DTU_MIMO].IpAddr[2] = (M << 4) + K;

		if (AmhsRoFlag == TRUE)
		{
			g_SysSts->IPSts.ODUIp[DTU_SISO].IpAddr[3] = N + 1 + 50 + 30;
			g_SysSts->IPSts.ODUIp[DTU_MIMO].IpAddr[3] = N + 1 + 50 + 40;
		}
		else
		{
			
		}	
	}

	memcpy((INT8U*)&g_IRoSts->RcuIP, (INT8U*)&g_SysSts->IPSts.OwnIp.IpAddr, 4); 
	memcpy((INT8U*)&g_IRoSts->RcuMac, (INT8U*)&g_SysSts->IPSts.OwnIp.MacAddr, 6); 

	if (DtuIpChk == TRUE)
	{
		memcpy((INT8U*)&g_IRoSts->FpgaIP[DTU_SISO][0], (INT8U*)&g_SysSts->IPSts.ODUIp[DTU_SISO].IpAddr, 4); 
		
		if (GetiRoRcuType() == __MiBOS_IRO_MIMO) memcpy((INT8U*)&g_IRoSts->FpgaIP[DTU_MIMO][0], (INT8U*)&g_SysSts->IPSts.ODUIp[DTU_MIMO].IpAddr, 4); 
		else									 memset((INT8U*)&g_IRoSts->FpgaIP[DTU_MIMO][0], 0x00, 4); 

		
		fw_dbgf(D_INFO, VT_YELLOW "FPGA IP Siso[%d.%d.%d.%d]\n" VT_END, g_IRoSts->FpgaIP[DTU_SISO][0], g_IRoSts->FpgaIP[DTU_SISO][1], g_IRoSts->FpgaIP[DTU_SISO][2], g_IRoSts->FpgaIP[DTU_SISO][3]);	
		fw_dbgf(D_INFO, VT_YELLOW "FPGA IP Mimo[%d.%d.%d.%d]\n" VT_END, g_IRoSts->FpgaIP[DTU_MIMO][0], g_IRoSts->FpgaIP[DTU_MIMO][1], g_IRoSts->FpgaIP[DTU_MIMO][2], g_IRoSts->FpgaIP[DTU_MIMO][3]);	
	}

#if 0//def IP_CONVERT_DEBUG

	USART1Printf("Rcu IP [%02d][%02d][%02d][%02d]\n",g_SysSts->IPSts.OwnIp.IpAddr[0],g_SysSts->IPSts.OwnIp.IpAddr[1],g_SysSts->IPSts.OwnIp.IpAddr[2],g_SysSts->IPSts.OwnIp.IpAddr[3]);
	USART1Printf("Rcu MacAddr[0x%02X][0x%02X][0x%02X][0x%02X][0x%02X][0x%02X]\n"
				,g_SysSts->IPSts.OwnIp.MacAddr[0],g_SysSts->IPSts.OwnIp.MacAddr[1],g_SysSts->IPSts.OwnIp.MacAddr[2],g_SysSts->IPSts.OwnIp.MacAddr[3],g_SysSts->IPSts.OwnIp.MacAddr[4],g_SysSts->IPSts.OwnIp.MacAddr[5]);
#endif	



}
INT8U SubIDToIpInformation(ST_SubIDStr *ID, INT8U *DstIp, INT8U CommType, NODE_PACKET_TYPE *SendNodeType)	//Sys ID
{
	INT8U M = 0x00, K = 0x00, N = 0x00;

	INT8U AmhsRoFlag = FALSE;
	INT8U MaskVal = 0xFF;
	INT8U MaskVal2 = 0xFF;
	
	DstIp[0] = 192; 	
	DstIp[1] = 168; 	

#if 0
	fw_dbgf( D_COM_CK, VT_BLUE "Sys ID[0x%X][0x%X][0x%X], Recv ID [0x%X][0x%X][0x%X]\n" VT_END, 
							g_SysSts->SysSubID.Data[0], g_SysSts->SysSubID.Data[1], g_SysSts->SysSubID.Data[2],
							ID->Data[0], ID->Data[1], ID->Data[2]);
	
#endif /* NEVER */

	if (AmhsConnectionRo((ST_SubIDStr *)&g_SysSts->SysSubID) == TRUE)	//2016-01-18
	{
		MaskVal = 0x00;	//2016-01-21 AmhsConnectionRo ID Check		0x4E;
		MaskVal2 = 0xFF;
	}
	else
	{
		MaskVal = 0x4F;
		MaskVal2 = 0x0F;
	}


	if (g_SysSts->SysSubID.Data[2] == 0xFF)
	{
		//RO ID
		*SendNodeType = NP_ADDON_RCU;
		return OWN_QRO_RET;
	}
	
	//Sub ID 0xFF,0xFF,0xFF
	if ((ID->Data[0] == 0xFF) && (ID->Data[1] == 0xFF) && (ID->Data[2] == 0xFF))
	{
		*SendNodeType = NP_ADDON_RCU;
		return OWN_QRO_RET;
	}


	if (CommType == COMM_SERIAL)
	{
		//EMHS 0x4E EMHS Mask
		if (((g_SysSts->SysSubID.Data[0] & MaskVal) == (ID->Data[0] & MaskVal)) && (g_SysSts->SysSubID.Data[1] == ID->Data[1]) && (g_SysSts->SysSubID.Data[2] == ID->Data[2]))
		{
			*SendNodeType = NP_ADDON_RCU;
			return OWN_QRO_RET;
		}
	}
	else	//Ethernet
	{
		//if (SysSubID.Data[2] == ID->Data[2])
		if (((g_SysSts->SysSubID.Data[0] & MaskVal)  == (ID->Data[0] & MaskVal)) && 
			((g_SysSts->SysSubID.Data[1] & MaskVal2) == (ID->Data[1] & MaskVal2)) && //2015-11-09	((g_SysSts->SysSubID.Data[1] & 0x0F) == (ID->Data[1] & 0x0F)) && 
			 (g_SysSts->SysSubID.Data[2] == ID->Data[2]))
		{
			*SendNodeType = NP_ADDON_RCU;
			return OWN_QRO_RET;
		}

	}

	//2015-11-09
	if ( ((ID->Data[0] == AEMHS_EMHSo_ID) || (ID->Data[0] == AEMHS_EMHSx_ID)) && 
			   (ID->Data[1] == 0xFF) && 
			   (ID->Data[2] == 0xFF) )	//QAEMHS
	{	
		DstIp[2] = g_NodeMappingTable[NP_ADDON_QEMHS_RCU].ip[2];
		DstIp[3] = g_NodeMappingTable[NP_ADDON_QEMHS_RCU].ip[3];

		*SendNodeType = NP_ADDON_QEMHS_RCU;
		return QAEMHS_RET;
	}
	else if ( ( (ID->Data[0] == AMHS_AEMHSo_EMHSo_MHSo_ID) || (ID->Data[0] == AMHS_AEMHSo_EMHSx_MHSo_ID) ||
				(ID->Data[0] == AMHS_AEMHSo_EMHSo_MHSx_ID) || (ID->Data[0] == AMHS_AEMHSo_EMHSx_MHSx_ID) ||
				(ID->Data[0] == AMHS_AEMHSx_EMHSo_MHSo_ID) || (ID->Data[0] == AMHS_AEMHSx_EMHSx_MHSo_ID) ||
				(ID->Data[0] == AMHS_AEMHSx_EMHSo_MHSx_ID) || (ID->Data[0] == AMHS_AEMHSx_EMHSx_MHSx_ID) ) &&
			    (ID->Data[1] == 0xFF) && 
			    (ID->Data[2] == 0xFF) )	//QAMHS
	{	
		DstIp[2] = g_NodeMappingTable[NP_ADDON_QMHS_RCU].ip[2];
		DstIp[3] = g_NodeMappingTable[NP_ADDON_QMHS_RCU].ip[3];

		*SendNodeType = NP_ADDON_QMHS_RCU;
		return QAMHS_RET;
	}	
	else if ( ( (ID->Data[0] == AMHS_AEMHSo_EMHSo_MHSo_ID) || (ID->Data[0] == AMHS_AEMHSo_EMHSx_MHSo_ID) ||
				(ID->Data[0] == AMHS_AEMHSo_EMHSo_MHSx_ID) || (ID->Data[0] == AMHS_AEMHSo_EMHSx_MHSx_ID) ||
				(ID->Data[0] == AMHS_AEMHSx_EMHSo_MHSo_ID) || (ID->Data[0] == AMHS_AEMHSx_EMHSx_MHSo_ID) ||
				(ID->Data[0] == AMHS_AEMHSx_EMHSo_MHSx_ID) || (ID->Data[0] == AMHS_AEMHSx_EMHSx_MHSx_ID) ) &&	//SUB ID 0	//QASHS
				( ((ID->Data[1] == 0x1F) || (ID->Data[1] == 0x2F) || (ID->Data[1] == 0x3F)) || 
				  ((ID->Data[1] == 0x9F) || (ID->Data[1] == 0xAF) || (ID->Data[1] == 0xBF)) ) && //QAMHS-QASHS SUB ID 1
				(ID->Data[2] == 0xFF)) 															//SUB ID 2
	{
		//DstIp[2] = ((ID->Data[0] & 0x0F) << 4) | 0x0E;
		if ((ID->Data[1] == 0x1F) || (ID->Data[1] == 0x9F))
		{
			*SendNodeType = NP_ADDON_QHUB1_RCU; 
			DstIp[2] = g_NodeMappingTable[NP_ADDON_QHUB1_RCU].ip[2];
			DstIp[3] = g_NodeMappingTable[NP_ADDON_QHUB1_RCU].ip[3];
			return QASHS1_RET;
		}
		else if ((ID->Data[1] == 0x2F) || (ID->Data[1] == 0xAF))
		{
			*SendNodeType = NP_ADDON_QHUB2_RCU; 
			DstIp[2] = g_NodeMappingTable[NP_ADDON_QHUB2_RCU].ip[2];
			DstIp[3] = g_NodeMappingTable[NP_ADDON_QHUB2_RCU].ip[3];
			return QASHS2_RET;
		}
		else
		{
			*SendNodeType = NP_ADDON_QHUB3_RCU; 
			DstIp[2] = g_NodeMappingTable[NP_ADDON_QHUB3_RCU].ip[2];
			DstIp[3] = g_NodeMappingTable[NP_ADDON_QHUB3_RCU].ip[3];
			return QASHS3_RET;
		}
	}
/*	//2015-11-16
	else if ( ( (ID->Data[0] == AMHS_AEMHSo_EMHSo_MHSo_ID) || (ID->Data[0] == AMHS_AEMHSo_EMHSx_MHSo_ID) ||
				(ID->Data[0] == AMHS_AEMHSo_EMHSo_MHSx_ID) || (ID->Data[0] == AMHS_AEMHSo_EMHSx_MHSx_ID) ||
				(ID->Data[0] == AMHS_AEMHSx_EMHSo_MHSo_ID) || (ID->Data[0] == AMHS_AEMHSx_EMHSx_MHSo_ID) ||
				(ID->Data[0] == AMHS_AEMHSx_EMHSo_MHSx_ID) || (ID->Data[0] == AMHS_AEMHSx_EMHSx_MHSx_ID) ) && //SUB ID 0	//QEHUB
				((ID->Data[1] == 0x1E) || (ID->Data[1] == 0x2E) || (ID->Data[1] == 0x3E)) &&	//SUB ID 1
				(ID->Data[2] == 0xFF)) 															//SUB ID 2
	{
		DstIp[2] = ((ID->Data[0] & 0x0F) << 4) | 0x0E;		
		DstIp[3] = 253;
			 if (ID->Data[1] == 0x1E) {*SendNodeType = NP_QHUB1_RCU; return QAHUB1_RET;}
		else if (ID->Data[1] == 0x2E) {*SendNodeType = NP_QHUB2_RCU; return QAHUB2_RET;}
		else						  {*SendNodeType = NP_QHUB3_RCU; return QAHUB3_RET;}
	}
 */
	else if ((ID->Data[0] == 0x3F) && (ID->Data[1] == 0xFF) && (ID->Data[2] == 0xFF))	//QEMHS
	{	
		DstIp[2] = 63;
		DstIp[3] = 253;
		*SendNodeType = NP_QEMHS_RCU;
		return QEMHS_RET;
	}
	else if (((ID->Data[0] & 0x0F) == 0x0F) && (ID->Data[1] == 0xFF) && (ID->Data[2] == 0xFF))	//QMHS
	{	
		DstIp[2] = 15;
		DstIp[3] = 253;
		*SendNodeType = NP_QMHS_RCU;
		return QMHS_RET;
	}
	else if (((ID->Data[0] & 0x0F) >= 0x01) && ((ID->Data[0] & 0x0F) <= QSHS_QHUB_MAX) && 	//SUB ID 0	//QSHS
			((ID->Data[1] == 0x1F) || (ID->Data[1] == 0x2F) || (ID->Data[1] == 0x3F)) &&  	//SUB ID 1
			(ID->Data[2] == 0xFF)) 															//SUB ID 2
	{
		DstIp[2] = ((ID->Data[0] & 0x0F) << 4) | 0x0E;//F;
		DstIp[3] = 253;
			 if (ID->Data[1] == 0x1F) {*SendNodeType = NP_QHUB1_RCU; return QSHS1_RET;}
		else if (ID->Data[1] == 0x2F) {*SendNodeType = NP_QHUB2_RCU; return QSHS2_RET;}
		else						  {*SendNodeType = NP_QHUB3_RCU;  return QSHS3_RET;}
	}
	else if (((ID->Data[0] & 0x0F) >= 0x01) && ((ID->Data[0] & 0x0F) <= QSHS_QHUB_MAX) && //SUB ID 0	//QEHUB
		((ID->Data[1] == 0x1E) || (ID->Data[1] == 0x2E) || (ID->Data[1] == 0x3E)) &&	//SUB ID 1
		(ID->Data[2] == 0xFF)) 															//SUB ID 2
	{
		DstIp[2] = ((ID->Data[0] & 0x0F) << 4) | 0x0E;		
		DstIp[3] = 253;
			 if (ID->Data[1] == 0x1E) {*SendNodeType = NP_QHUB1_RCU; return QHUB1_RET;}
		else if (ID->Data[1] == 0x2E) {*SendNodeType = NP_QHUB2_RCU; return QHUB2_RET;}
		else						  {*SendNodeType = NP_QHUB3_RCU; return QHUB3_RET;}
	}


	else //RO
	{
		AmhsRoFlag = AmhsConnectionRo(ID);
		if (AmhsRoFlag == TRUE)	//AMHS-ARO
		{
			M = ID->QSHS_QHUB_ID;			//AMHS Branch
		}
		else
		{
			M = ID->QMHS;		//M은 QEMSH 유무에 상관없이 사용안함->
		}

		if ((ID->QSHS_QHUB & 0x0F) > 0x08)			//QEHUB 
		{
			K = (ID->QSHS_QHUB & 0x07);//(ID->QSHS_QHUB & 0x80);
		}
		else if (ID->QSHS_QHUB != 0x00) //QSHS 
		{
			K = (ID->QSHS_QHUB & 0x0F);
		}
		else									//QMHS 
		{
			K = (ID->QSHS_QHUB & 0x0F);
		}

		N = ID->QRO & 0x07;	//2015-11-12	N = ID->QRO;

		//USART1Printf("M[%d]K[%d]N[%d]\n",M,K,N);

		if (AmhsRoFlag == TRUE)						//AMHS-ARO or AMHS-QRO
		{
			if ((ID->QRO & 0x80) == 0x80)		//AMHS-QRO 
			{
				DstIp[2] = (M << 4) + K;
				DstIp[3] = N + 1 + 20;

				*SendNodeType = NP_QRO_RCU;
			}		
			else
			{
				// ADD ON RO  IP 
				DstIp[2] = (M << 4) + K;
				DstIp[3] = N + 1 + 30;	

				*SendNodeType = NP_ADDON_RCU;		
			}
		}
		else
		{
			if ((ID->Data[0] & 0x40) == 0x40)		//MHS-ARO
			{
				// ADD ON RO  IP 
				DstIp[2] = (M << 4) + K;
				DstIp[3] = N + 1 + 10;	

				*SendNodeType = NP_ADDON_RCU;
			}
			else									//MHS-QRO 
			{
				DstIp[2] = (M << 4) + K;
				DstIp[3] = N + 1;

				*SendNodeType = NP_QRO_RCU;
			}
		}

		
#ifdef NEVER	//2015-11-12
		if ((ID->Data[0] & 0x40) == 0x40)
		{
			// ADD ON RO  IP 
			DstIp[2] = (M << 4) + K;
			DstIp[3] = N + 1 + 10;	

			*SendNodeType = NP_ADDON_RCU;
		}
		else
		{
			// RO  IP 
			DstIp[2] = (M << 4) + K;
			DstIp[3] = N + 1;

			*SendNodeType = NP_QRO_RCU;
		}
#endif /* NEVER */
		
		//return QRO_RET;
	}

	fw_dbgf( D_COM_CK, VT_BLUE "DST IP[%d][%d][%d][%d], Node[%s]\n" VT_END, DstIp[0],DstIp[1],DstIp[2],DstIp[3],Node_type_str(*SendNodeType));
	fw_dbgf( D_COM_CK, VT_BLUE "M[%d] K[%d] N[%d]\n" VT_END, M,K,N);

	
#ifdef IP_CONVERT_DEBUG
	USART1Printf("ID[0x%02X][0x%02X][0x%02X]\n",ID->Data[0],ID->Data[1],ID->Data[2]);
	USART1Printf("EtcUnit IP [%02d][%02d][%02d][%02d]\n",DstIp[0],DstIp[1],DstIp[2],DstIp[3]);
#endif
	return QRO_RET;
}

INT8U SubIDToEtcUnitIpInformation(ST_SubIDStr *ID, INT8U CommType, NODE_PACKET_TYPE *SendNodeType)	//RO에서 다른 장비 제어시 IP 정보
{
	INT8U M = 0x00, K = 0x00, N = 0x00;
	INT8U AmhsRoFlag = FALSE;
	INT8U MaskVal = 0xFF;
	INT8U MaskVal2 = 0xFF;

	g_SysSts->IPSts.EtcUnitIp.IpAddr[0] = 192; 	//고정
	g_SysSts->IPSts.EtcUnitIp.IpAddr[1] = 168; 	//고정

//2015-11-09 UnUse	memcpy((INT8U*)&g_SysSts->EtcNodeSubID, (INT8U*)ID, 3); 
#ifdef NEVER
	fw_dbgf( D_COM_CK, VT_RED "Sys ID[0x%X][0x%X][0x%X], Recv ID [0x%X][0x%X][0x%X]\n" VT_END, 
							g_SysSts->SysSubID.Data[0], g_SysSts->SysSubID.Data[1], g_SysSts->SysSubID.Data[2],
							ID->Data[0], ID->Data[1], ID->Data[2]);
#endif /* NEVER */

	if (AmhsConnectionRo((ST_SubIDStr *)&g_SysSts->SysSubID) == TRUE)	//2016-01-21
	{
		MaskVal = 0x00;	//2016-01-21 AmhsConnectionRo ID Check		0x4E;
		MaskVal2 = 0xFF;
	}
	else
	{
		MaskVal = 0x4F;
		MaskVal2 = 0x0F;
	}

	// RO 자신 ID가 0xFF면 응답.
	if (g_SysSts->SysSubID.Data[2] == 0xFF)
	{
		//자신 RO ID
		*SendNodeType = NP_ADDON_RCU;
		return OWN_QRO_RET;
	}
	
	// 받은 Sub ID가 0xFF,0xFF,0xFF면 응답.
	if ((ID->Data[0] == 0xFF) && (ID->Data[1] == 0xFF) && (ID->Data[2] == 0xFF))
	{
		//자신 RO ID
		*SendNodeType = NP_ADDON_RCU;
		return OWN_QRO_RET;
	}


	if (CommType == COMM_SERIAL)
	{
		// 받은 Sub ID가  EMHS는 무시하고 받은 Sub ID랑 자신 ID가 같으면 , ADD ON인지 체크 0x40
		//2015-11-13 if (((g_SysSts->SysSubID.Data[0] & 0x4F) == (ID->Data[0] & 0x4F)) && (g_SysSts->SysSubID.Data[1] == ID->Data[1]) && (g_SysSts->SysSubID.Data[2] == ID->Data[2]))
		//2016-01-21	if (((g_SysSts->SysSubID.Data[0] & 0x4E) == (ID->Data[0] & 0x4E)) && (g_SysSts->SysSubID.Data[1] == ID->Data[1]) && (g_SysSts->SysSubID.Data[2] == ID->Data[2]))
		if (((g_SysSts->SysSubID.Data[0] & MaskVal) == (ID->Data[0] & MaskVal)) && (g_SysSts->SysSubID.Data[1] == ID->Data[1]) && (g_SysSts->SysSubID.Data[2] == ID->Data[2]))
		{
			//자신 RO ID
			*SendNodeType = NP_ADDON_RCU;
			return OWN_QRO_RET;
		}
	}
	else	//Ethernet
	{
		// RO ID가 같으면 응답.
		//if (SysSubID.Data[2] == ID->Data[2])
		//2016-01-21	if (((g_SysSts->SysSubID.Data[0] & 0x4E) == (ID->Data[0] & 0x4E)) && //2015-11-13 	(g_SysSts->SysSubID.Data[0] & 0x4F) == (ID->Data[0] & 0x4F)) && 
		//2016-01-21		 (g_SysSts->SysSubID.Data[1] == ID->Data[1]) &&	//2015-11-09	((g_SysSts->SysSubID.Data[1] & 0x0F) == (ID->Data[1] & 0x0F)) && 
		if (((g_SysSts->SysSubID.Data[0] & MaskVal)  == (ID->Data[0] & MaskVal)) && 
			((g_SysSts->SysSubID.Data[1] & MaskVal2) == (ID->Data[1] & MaskVal2)) && 
			 (g_SysSts->SysSubID.Data[2] == ID->Data[2]) )
		{
			//자신 RO ID
			*SendNodeType = NP_ADDON_RCU;
			return OWN_QRO_RET;
		}
	}

	//2015-11-09
	if ( ((ID->Data[0] == AEMHS_EMHSo_ID) || (ID->Data[0] == AEMHS_EMHSx_ID)) && 
			   (ID->Data[1] == 0xFF) && 
			   (ID->Data[2] == 0xFF) )	//QAEMHS
	{	
		g_SysSts->IPSts.EtcUnitIp.IpAddr[2] = g_NodeMappingTable[NP_ADDON_QEMHS_RCU].ip[2];
		g_SysSts->IPSts.EtcUnitIp.IpAddr[3] = g_NodeMappingTable[NP_ADDON_QEMHS_RCU].ip[3];

		*SendNodeType = NP_ADDON_QEMHS_RCU;
		return QAEMHS_RET;
	}
	else if ( ( (ID->Data[0] == AMHS_AEMHSo_EMHSo_MHSo_ID) || (ID->Data[0] == AMHS_AEMHSo_EMHSx_MHSo_ID) ||
				(ID->Data[0] == AMHS_AEMHSo_EMHSo_MHSx_ID) || (ID->Data[0] == AMHS_AEMHSo_EMHSx_MHSx_ID) ||
				(ID->Data[0] == AMHS_AEMHSx_EMHSo_MHSo_ID) || (ID->Data[0] == AMHS_AEMHSx_EMHSx_MHSo_ID) ||
				(ID->Data[0] == AMHS_AEMHSx_EMHSo_MHSx_ID) || (ID->Data[0] == AMHS_AEMHSx_EMHSx_MHSx_ID) ) &&
			    (ID->Data[1] == 0xFF) && 
			    (ID->Data[2] == 0xFF) )	//QAMHS
	{	
		g_SysSts->IPSts.EtcUnitIp.IpAddr[2] = g_NodeMappingTable[NP_ADDON_QMHS_RCU].ip[2];
		g_SysSts->IPSts.EtcUnitIp.IpAddr[3] = g_NodeMappingTable[NP_ADDON_QMHS_RCU].ip[3];

		*SendNodeType = NP_ADDON_QMHS_RCU;
		return QAMHS_RET;
	}	
	else if ( ( (ID->Data[0] == AMHS_AEMHSo_EMHSo_MHSo_ID) || (ID->Data[0] == AMHS_AEMHSo_EMHSx_MHSo_ID) ||
				(ID->Data[0] == AMHS_AEMHSo_EMHSo_MHSx_ID) || (ID->Data[0] == AMHS_AEMHSo_EMHSx_MHSx_ID) ||
				(ID->Data[0] == AMHS_AEMHSx_EMHSo_MHSo_ID) || (ID->Data[0] == AMHS_AEMHSx_EMHSx_MHSo_ID) ||
				(ID->Data[0] == AMHS_AEMHSx_EMHSo_MHSx_ID) || (ID->Data[0] == AMHS_AEMHSx_EMHSx_MHSx_ID) ) &&	//SUB ID 0	//QASHS
				((ID->Data[1] == 0x1F) || (ID->Data[1] == 0x2F) || (ID->Data[1] == 0x3F)) &&  	//SUB ID 1
				(ID->Data[2] == 0xFF)) 															//SUB ID 2
	{
		//g_SysSts->IPSts.EtcUnitIp.IpAddr[2] = ((ID->Data[0] & 0x0F) << 4) | 0x0E;
		//g_SysSts->IPSts.EtcUnitIp.IpAddr[3] = 253;

		
		if ((ID->Data[1] == 0x1F) || (ID->Data[1] == 0x9F))
		{
			*SendNodeType = NP_ADDON_QHUB1_RCU; 
			g_SysSts->IPSts.EtcUnitIp.IpAddr[2] = g_NodeMappingTable[NP_ADDON_QHUB1_RCU].ip[2];
			g_SysSts->IPSts.EtcUnitIp.IpAddr[3] = g_NodeMappingTable[NP_ADDON_QHUB1_RCU].ip[3];
			return QASHS1_RET;
		}
		else if ((ID->Data[1] == 0x2F) || (ID->Data[1] == 0xAF))
		{
			*SendNodeType = NP_ADDON_QHUB2_RCU; 
			g_SysSts->IPSts.EtcUnitIp.IpAddr[2] = g_NodeMappingTable[NP_ADDON_QHUB2_RCU].ip[2];
			g_SysSts->IPSts.EtcUnitIp.IpAddr[3] = g_NodeMappingTable[NP_ADDON_QHUB2_RCU].ip[3];
			return QASHS2_RET;
		}		
		else
		{
			*SendNodeType = NP_ADDON_QHUB3_RCU; 
			g_SysSts->IPSts.EtcUnitIp.IpAddr[2] = g_NodeMappingTable[NP_ADDON_QHUB3_RCU].ip[2];
			g_SysSts->IPSts.EtcUnitIp.IpAddr[3] = g_NodeMappingTable[NP_ADDON_QHUB3_RCU].ip[3];
			return QASHS3_RET;
		}		
	}
/*
	else if ( ( (ID->Data[0] == AMHS_AEMHSo_EMHSo_MHSo_ID) || (ID->Data[0] == AMHS_AEMHSo_EMHSx_MHSo_ID) ||
				(ID->Data[0] == AMHS_AEMHSo_EMHSo_MHSx_ID) || (ID->Data[0] == AMHS_AEMHSo_EMHSx_MHSx_ID) ||
				(ID->Data[0] == AMHS_AEMHSx_EMHSo_MHSo_ID) || (ID->Data[0] == AMHS_AEMHSx_EMHSx_MHSo_ID) ||
				(ID->Data[0] == AMHS_AEMHSx_EMHSo_MHSx_ID) || (ID->Data[0] == AMHS_AEMHSx_EMHSx_MHSx_ID) ) && //SUB ID 0	//QEHUB
				((ID->Data[1] == 0x1E) || (ID->Data[1] == 0x2E) || (ID->Data[1] == 0x3E)) &&	//SUB ID 1
				(ID->Data[2] == 0xFF)) 															//SUB ID 2
	{
		g_SysSts->IPSts.EtcUnitIp.IpAddr[2] = ((ID->Data[0] & 0x0F) << 4) | 0x0E;		
		g_SysSts->IPSts.EtcUnitIp.IpAddr[3] = 253;
			 if (ID->Data[1] == 0x1E) {*SendNodeType = NP_QHUB1_RCU; return QHUB1_RET;}
		else if (ID->Data[1] == 0x2E) {*SendNodeType = NP_QHUB2_RCU; return QHUB2_RET;}
		else						  {*SendNodeType = NP_QHUB3_RCU; return QHUB3_RET;}
	}	
 */
	else if ((ID->Data[0] == 0x3F) && (ID->Data[1] == 0xFF) && (ID->Data[2] == 0xFF))	//QEMHS
	{	
		g_SysSts->IPSts.EtcUnitIp.IpAddr[2] = 63;
		g_SysSts->IPSts.EtcUnitIp.IpAddr[3] = 253;

		*SendNodeType = NP_QEMHS_RCU;
		return QEMHS_RET;
	}
	else if (((ID->Data[0] & 0x0F) == 0x0F) && (ID->Data[1] == 0xFF) && (ID->Data[2] == 0xFF))	//QMHS
	//else if (((ID->Data[0]) == 0x0F) && (ID->Data[1] == 0xFF) && (ID->Data[2] == 0xFF))	//QMHS
	{	
		g_SysSts->IPSts.EtcUnitIp.IpAddr[2] = 15;
		g_SysSts->IPSts.EtcUnitIp.IpAddr[3] = 253;
		
		*SendNodeType = NP_QMHS_RCU;
		return QMHS_RET;
	}
	else if (((ID->Data[0] & 0x0F) >= 0x01) && ((ID->Data[0] & 0x0F) <= QSHS_QHUB_MAX) &&	//SUB ID 0	//QSHS
			((ID->Data[1] == 0x1F) || (ID->Data[1] == 0x2F) || (ID->Data[1] == 0x3F)) &&	//SUB ID 1
			(ID->Data[2] == 0xFF))															//SUB ID 2
	{
		g_SysSts->IPSts.EtcUnitIp.IpAddr[2] = ((ID->Data[0] & 0x0F) << 4) | 0x0E;
		g_SysSts->IPSts.EtcUnitIp.IpAddr[3] = 253;
			 if (ID->Data[1] == 0x1F) {*SendNodeType = NP_QHUB1_RCU; return QSHS1_RET;}
		else if (ID->Data[1] == 0x2F) {*SendNodeType = NP_QHUB2_RCU; return QSHS2_RET;}
		else						  {*SendNodeType = NP_QHUB3_RCU;  return QSHS3_RET;}
	}
	else if (((ID->Data[0] & 0x0F) >= 0x01) && ((ID->Data[0] & 0x0F) <= QSHS_QHUB_MAX) && 	//SUB ID 0	//QEHUB
		((ID->Data[1] == 0x1E) || (ID->Data[1] == 0x2E) || (ID->Data[1] == 0x3E)) &&		//SUB ID 1
		(ID->Data[2] == 0xFF))																//SUB ID 2
	{
		g_SysSts->IPSts.EtcUnitIp.IpAddr[2] = ((ID->Data[0] & 0x0F) << 4) | 0x0E;		
		g_SysSts->IPSts.EtcUnitIp.IpAddr[3] = 253;
			 if (ID->Data[1] == 0x1E) {*SendNodeType = NP_QHUB1_RCU; return QHUB1_RET;}
		else if (ID->Data[1] == 0x2E) {*SendNodeType = NP_QHUB2_RCU; return QHUB2_RET;}
		else						  {*SendNodeType = NP_QHUB3_RCU; return QHUB3_RET;}
	}

	else		//RO
	{
		AmhsRoFlag = AmhsConnectionRo(ID);
		if (AmhsRoFlag == TRUE)	//AMHS-ARO
		{
			M = ID->QSHS_QHUB_ID;			//AMHS Branch
		}
		else
		{
			M = ID->QMHS;		//M은 QEMSH 유무에 상관없이 사용안함->
		}

		if ((ID->QSHS_QHUB & 0x0F) > 0x08)			//QEHUB 
		{
			K = (ID->QSHS_QHUB & 0x07);//(ID->QSHS_QHUB & 0x80);
		}
		else if (ID->QSHS_QHUB != 0x00) //QSHS
		{
			K = (ID->QSHS_QHUB & 0x0F);
		}
		else									//QMHS 
		{
			K = (ID->QSHS_QHUB & 0x0F);
		}

		N = ID->QRO & 0x07;	//2015-11-12	N = ID->QRO;

		//USART1Printf("M[%d]K[%d]N[%d]\n",M,K,N);

		if (AmhsRoFlag == TRUE)						//AMHS-ARO or AMHS-QRO
		{
			if ((ID->QRO & 0x80) == 0x80)		//AMHS-QRO 
			{
				g_SysSts->IPSts.EtcUnitIp.IpAddr[2] = (M << 4) + K;
				g_SysSts->IPSts.EtcUnitIp.IpAddr[3] = N + 1 + 20;

				*SendNodeType = NP_QRO_RCU;
			}		
			else
			{
				// ADD ON RO  IP 
				g_SysSts->IPSts.EtcUnitIp.IpAddr[2] = (M << 4) + K;
				g_SysSts->IPSts.EtcUnitIp.IpAddr[3] = N + 1 + 30;	

				*SendNodeType = NP_ADDON_RCU;		
			}
		}
		else
		{
			if ((ID->Data[0] & 0x40) == 0x40)		//MHS-ARO
			{
				// ADD ON RO  IP 
				g_SysSts->IPSts.EtcUnitIp.IpAddr[2] = (M << 4) + K;
				g_SysSts->IPSts.EtcUnitIp.IpAddr[3] = N + 1 + 10;	

				*SendNodeType = NP_ADDON_RCU;
			}
			else									//MHS-QRO 
			{
				g_SysSts->IPSts.EtcUnitIp.IpAddr[2] = (M << 4) + K;
				g_SysSts->IPSts.EtcUnitIp.IpAddr[3] = N + 1;

				*SendNodeType = NP_QRO_RCU;
			}
		}	
/*
		if (AmhsConnectionRo(ID) == TRUE)	//AMHS-ARO
		{
			M = ID->QSHS_QHUB_ID;			//AMHS Branch
		}
		else
		{
			M = ID->QMHS;		//M은 QEMSH 유무에 상관없이 사용안함->
		}
		

		if ((ID->QSHS_QHUB & 0x0F) > 0x08)			//QEHUB 연결
		{
			K = (ID->QSHS_QHUB & 0x07);//(ID->QSHS_QHUB & 0x80);
		}
		else if (ID->QSHS_QHUB != 0x00) //QSHS 연결
		{
			K = (ID->QSHS_QHUB & 0x0F);
		}
		else									//QMHS 연결
		{
			K = (ID->QSHS_QHUB & 0x0F);
		}

		N = ID->QRO & 0x07;	//2015-11-24	N = ID->QRO;

		//USART1Printf("M[%d]K[%d]N[%d]\n",M,K,N);

		if ((ID->Data[0] & 0x40) == 0x40)
		{
			// ADD ON RO 자기 자신 IP 
			g_SysSts->IPSts.EtcUnitIp.IpAddr[2] = (M << 4) + K + 10;
			g_SysSts->IPSts.EtcUnitIp.IpAddr[3] = N + 1;	

			*SendNodeType = NP_ADDON_RCU;
		}
		else
		{
			// RO 자기 자신 IP 
			g_SysSts->IPSts.EtcUnitIp.IpAddr[2] = (M << 4) + K;
			g_SysSts->IPSts.EtcUnitIp.IpAddr[3] = N + 1;

			*SendNodeType = NP_QRO_RCU;
		}
 */

		//return QRO_RET;
	}
	
#if 0
#ifdef IP_CONVERT_DEBUG
	USART1Printf("ID[0x%02X][0x%02X][0x%02X]\n",ID->Data[0],ID->Data[1],ID->Data[2]);
	USART1Printf("EtcUnit IP [%02d][%02d][%02d][%02d]\n",IPSts->EtcUnitIp.IpAddr[0],IPSts->EtcUnitIp.IpAddr[1],IPSts->EtcUnitIp.IpAddr[2],IPSts->EtcUnitIp.IpAddr[3]);
#endif
#endif
	return QRO_RET;
}


void TopNodeRptCheck(INT8U *DstIp, INT8U *DstNodeType)
{
	INT8U i = 0;
	//EiMHS - iMHS

	//QEiMHS
	if ( (g_QEiMHSBroadSts->NodeType == NODE_TYPE_QEiMHS) ||	
		 (g_QiMHSBroadSts->NodeType == NODE_TYPE_QiMHS_QEiMHS) )
	{
		for (i = 0; i < 4; i++ ) DstIp[i] = g_NodeMappingTable[NP_ADDON_QEMHS_RCU].ip[i];
		*DstNodeType = NP_ADDON_QEMHS_RCU;
	}
	else
	{
		for (i = 0; i < 4; i++ ) DstIp[i] = g_NodeMappingTable[NP_ADDON_QMHS_RCU].ip[i];
		*DstNodeType = NP_ADDON_QMHS_RCU;
	}

	if (DebugCheckFunc(DEBUG_3TH_TOPNODE, DEBUG_2ND_RX_ENABLE)) 
	{
		fw_dbgf( D_COM_CK, VT_GREEN "Top Node Tpye[%s]\n" VT_END, Node_type_str(*DstNodeType));
		fw_dbgf( D_COM_CK, VT_GREEN "Top Node IP %d.%d.%d.%d\n" VT_END, DstIp[0],DstIp[1],DstIp[2],DstIp[3]);
//		fw_dbgf( D_COM_CK, VT_BLUE  " EMHS Node Type[0x%x]\n" VT_END, g_QEMHSBroadSts->NodeType);
//		fw_dbgf( D_COM_CK, VT_BLUE  "  MHS Node Type[0x%x]\n" VT_END, g_QMHSBroadSts->NodeType);
		fw_dbgf( D_COM_CK, VT_BLUE  "EiMHS Node Type[0x%x]\n" VT_END, g_QEiMHSBroadSts->NodeType);
		fw_dbgf( D_COM_CK, VT_BLUE  " iMHS Node Type[0x%x]\n" VT_END, g_QiMHSBroadSts->NodeType);
	}

/*
	INT8U i = 0;
	//EAMHS - QEMHS - AMHS - QMHS

	//QAEMHS
	if ( //2016-07-29	(g_QMHSBroadSts->NodeType == NODE_TYPE_QMHS_QEMHS_QAEMHS)   ||		
		 (g_QiMHSBroadSts->NodeType == NODE_TYPE_QAMHS_QAEMHS_QEMHS) ||
		//2016-07-29	 (g_QMHSBroadSts->NodeType == NODE_TYPE_QMHS_QAEMHS)		 ||
		 (g_QiMHSBroadSts->NodeType == NODE_TYPE_QAMHS_QAEMHS)	     ||
		 (g_QiMHSBroadSts->NodeType == NODE_TYPE_QAMHS_QAEMHS_QMHS) )
	{
		for (i = 0; i < 4; i++ ) DstIp[i] = g_NodeMappingTable[NP_ADDON_QEMHS_RCU].ip[i];
		*DstNodeType = NP_ADDON_QEMHS_RCU;
	}
#ifdef NEVER
	//QEMHS 
	else if ( (g_QMHSBroadSts->NodeType == NODE_TYPE_QMHS_QEMHS)          ||
	     	  (g_QMHSBroadSts->NodeType == NODE_TYPE_QMHS_QEMHS_QAMHS)    ||
	    	  (g_QAMHSBroadSts->NodeType == NODE_TYPE_QAMHS_QEMHS) )
	{
		for (i = 0; i < 4; i++ ) DstIp[i] = g_NodeMappingTable[NP_QEMHS_RCU].ip[i];
		*DstNodeType = NP_QEMHS_RCU;
	}
#endif 
	//QAMHS
	else if ( (g_QiMHSBroadSts->NodeType == NODE_TYPE_QAMHS_ONLY) ||
			  (g_QiMHSBroadSts->NodeType == NODE_TYPE_QAMHS_QMHS) )
	{
		for (i = 0; i < 4; i++ ) DstIp[i] = g_NodeMappingTable[NP_ADDON_QMHS_RCU].ip[i];
		*DstNodeType = NP_ADDON_QMHS_RCU;
	}
	else
	{
		for (i = 0; i < 4; i++ ) DstIp[i] = g_NodeMappingTable[NP_ADDON_QMHS_RCU].ip[i];
		*DstNodeType = NP_ADDON_QMHS_RCU;
	}
#ifdef NEVER
	//QMHS
	else //if ( (g_QMHSBroadSts->NodeType == NODE_TYPE_QMHS_ONLY)   ||		
	{
		for (i = 0; i < 4; i++ ) DstIp[i] = g_NodeMappingTable[NP_QMHS_RCU].ip[i];
		*DstNodeType = NP_QMHS_RCU;
	}
#endif 

	if (DebugCheckFunc(DEBUG_3TH_TOPNODE, DEBUG_2ND_RX_ENABLE)) 
	{
		fw_dbgf( D_COM_CK, VT_GREEN "Top Node Tpye[%s]\n" VT_END, Node_type_str(*DstNodeType));
		fw_dbgf( D_COM_CK, VT_GREEN "Top Node IP %d.%d.%d.%d\n" VT_END, DstIp[0],DstIp[1],DstIp[2],DstIp[3]);
//		fw_dbgf( D_COM_CK, VT_BLUE  " EMHS Node Type[0x%x]\n" VT_END, g_QEMHSBroadSts->NodeType);
//		fw_dbgf( D_COM_CK, VT_BLUE  "  MHS Node Type[0x%x]\n" VT_END, g_QMHSBroadSts->NodeType);
		fw_dbgf( D_COM_CK, VT_BLUE  "EiMHS Node Type[0x%x]\n" VT_END, g_QEiMHSBroadSts->NodeType);
		fw_dbgf( D_COM_CK, VT_BLUE  " iMHS Node Type[0x%x]\n" VT_END, g_QiMHSBroadSts->NodeType);
	}
 */
}

//////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////

//////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////
// Timer
//////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////
void TimerInit(void)
{
	INT8U i = 0;

	for(i = 0; i < TimerMax; i++)
	{
		g_Timer[i].timerSetFlag = 0;  	//0:Reset
		g_Timer[i].Count = 0;
		g_Timer[i].CountLmt = 0;
	}
}

INT8U TimerAlive ( INT8U TimeId)
{
	INT8U Ret = FALSE;
	
	Agent_Lock();

	Ret = g_Timer[TimeId].timerSetFlag;

	Agent_Unlock();

	return( Ret );
}

INT8U TimerRegist ( INT8U TimeId, INT32U TimeCnt)
{
	
	Agent_Lock();
	g_Timer[TimeId].CountLmt = TimeCnt;		  
	g_Timer[TimeId].Count    = get_tickcount();		 
	g_Timer[TimeId].timerSetFlag = 1;		
	Agent_Unlock();

	//if (TimeId == TimerAmpSelfDownload_Wait)
	//{
	//	fw_dbgf(D_INFO, VT_RED "[%d]Timer[%d,%d,%d]\n" VT_END, TimeId, g_Timer[TimeId].CountLmt, g_Timer[TimeId].Count,g_Timer[TimeId].timerSetFlag);
	//}

	return( TRUE );
}

#if 0

INT32U TimeRemainCheck(INT8U TimeId)
{
	INT32U i;

	i = g_Timer[TimeId].Count;
	
	return( i );
}
#endif

INT8U TimeOverCheck ( INT8U TimeId )
{
	INT8U Ret = FALSE;

	//if (TimeId == TimerAmpSelfDownload_Wait)
	//{
	//	fw_dbgf(D_INFO, VT_YELLOW "[%d]Timer[%d,%d,%d][%d]\n" VT_END, TimeId, g_Timer[TimeId].CountLmt, g_Timer[TimeId].Count,g_Timer[TimeId].timerSetFlag, Ret);
	//}	
	Agent_Lock();
	if ( g_Timer[TimeId].timerSetFlag == 1 )
	{
		if( getcalctimer(g_Timer[TimeId].Count) >= g_Timer[TimeId].CountLmt )
		{
			g_Timer[TimeId].timerSetFlag = 0; 
			Ret = TRUE; 
		}
		else
		{
			Ret = FALSE;
		}
	}
	Agent_Unlock();
	
	//if (TimeId == TimerAmpSelfDownload_Wait)
	//{
	//	fw_dbgf(D_INFO, VT_GREEN "[%d]Timer[%d,%d,%d][%d]\n" VT_END, TimeId, g_Timer[TimeId].CountLmt, g_Timer[TimeId].Count,g_Timer[TimeId].timerSetFlag, Ret);
	//}
	
	return (Ret);
}

INT8U TimerCancel ( INT16U TimeId )
{
	Agent_Lock();
	g_Timer[TimeId].timerSetFlag = 0;
	g_Timer[TimeId].Count = 0;
	Agent_Unlock();

	return( TRUE );
}
//////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////

//////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////
// DEBUG
//////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////
INT8U DebugCheckFunc(INT8U Debug3th, INT8U Debug2nd)
{
	INT8U Ret = FALSE;

#if 0
	if (Debug3th == DEBUG_3TH_AMP_ATT)
	{
		g_SysSts->Debug[0] = SET;
		g_SysSts->Debug[1] = 1;
		g_SysSts->Debug[2] = Debug3th;
		return TRUE;
	}
#endif /* NEVER */


#if 0
	if (Debug3th == DEBUG_3TH_COMPRESS_DOWNLOAD)
	{
		g_SysSts->Debug[0] = SET;
		g_SysSts->Debug[1] = 1;
		g_SysSts->Debug[2] = Debug3th;
		return TRUE;
	}
#endif /* NEVER */
#if 0
	if (Debug3th == DEBUG_3TH_ALARM_REPORT)
	{
		g_SysSts->Debug[0] = SET;
		g_SysSts->Debug[1] = 1;
		g_SysSts->Debug[2] = Debug3th;
		return TRUE;
	}
#endif /* NEVER */


#if 0
	if (Debug3th == DEBUG_3TH_CFNC)
	{
		g_SysSts->Debug[0] = SET;
		g_SysSts->Debug[1] = 1;
		g_SysSts->Debug[2] = Debug3th;
		return TRUE;
	}
	if ((Debug3th == NP_QEMHS_RCU) && (DEBUG_2ND_TX_ENABLE == Debug2nd))
	{
		g_SysSts->Debug[0] = SET;
		g_SysSts->Debug[1] = 1;
		g_SysSts->Debug[2] = Debug3th;
		return TRUE;
	}	
#endif
#if 0
	//Test 
	g_SysSts->Debug[0] = SET;
	g_SysSts->Debug[1] = 1;
	//g_SysSts->Debug[2] = DEBUG_3TH_CFNC;
#endif




	if ((g_SysSts->Debug[0] == DEBUG_1ST_ENABLE) && (g_SysSts->Debug[2] == Debug3th))
	{
		if ((g_SysSts->Debug[1] == Debug2nd) || (g_SysSts->Debug[1] == DEBUG_2ND_ALL_ENABLE)) Ret = TRUE;
	}

	//fw_dbgf( D_INFO, VT_RED "Debug[0x%x][0x%x][0x%x], Debug3th[0x%x], Debug2nd[0x%x], Ret[%d]\n" VT_END, g_SysSts->Debug[0], g_SysSts->Debug[1], g_SysSts->Debug[2], Debug3th, Debug2nd, Ret);

	return Ret;
}

char * Node_type_str( INT8U NodeType )
{
	switch(NodeType)
	{
		case NP_SERIAL_GUI:  		   	return "NP_SERIAL_GUI"; 					
		case NP_SERIAL_DTU:  			return "NP_SERIAL_DTU";  					

		case NP_QSHS_GUI:  				return "NP_QSHS_GUI";  				
		case NP_QRO1_GUI:  				return "NP_QRO1_GUI";  				
		case NP_QRO2_GUI:  				return "NP_QRO2_GUI";  				
		case NP_BORADCAST:  			return "NP_BORADCAST";  				

		case NP_ADDON_QEMHS_RCU:  		return "NP_ADDON_QEMHS_RCU";  		
		case NP_ADDON_QEMHS_DIGITAL:  	return "NP_ADDON_QEMHS_DIGITAL";  	

		case NP_ADDON_QMHS_RCU:  		return "NP_ADDON_QMHS_RCU";  		
		case NP_ADDON_QMHS_DIGITAL:  	return "NP_ADDON_QMHS_DIGITAL";  	

		case NP_ADDON_QHUB1_RCU:  		return "NP_ADDON_QHUB1_RCU";  		
		case NP_ADDON_QHUB1_DIGITAL:  	return "NP_ADDON_QHUB1_DIGITAL";  	
		case NP_ADDON_QHUB2_RCU:  		return "NP_ADDON_QHUB2_RCU";  		
		case NP_ADDON_QHUB2_DIGITAL:  	return "NP_ADDON_QHUB2_DIGITAL";  	
		case NP_ADDON_QHUB3_RCU:  		return "NP_ADDON_QHUB3_RCU";  		
		case NP_ADDON_QHUB3_DIGITAL:  	return "NP_ADDON_QHUB3_DIGITAL";  	

		case NP_QEMHS_RCU:  			return "NP_QEMHS_RCU";  				
		case NP_QEMHS_DIGITAL:  		return "NP_QEMHS_DIGITAL"; 		 	

		case NP_QMHS_RCU:  				return "NP_QMHS_RCU";  				
		case NP_QMHS_DIGITAL:  			return "NP_QMHS_DIGITAL"; 		 	

		case NP_QHUB1_RCU:  			return "NP_QHUB1_RCU";  				
		case NP_QHUB1_DIGITAL:  		return "NP_QHUB1_DIGITAL";  			
		case NP_QHUB2_RCU:  			return "NP_QHUB2_RCU";  				
		case NP_QHUB2_DIGITAL:  		return "NP_QHUB2_DIGITAL";  			
		case NP_QHUB3_RCU:  			return "NP_QHUB3_RCU";  				
		case NP_QHUB3_DIGITAL:  		return "NP_QHUB3_DIGITAL";  			

		case NP_QRO_RCU:  				return "NP_QRO_RCU";  				
		case NP_QRO_DIGITAL:  			return "NP_QRO_DIGITAL";  			

		case NP_ADDON_RCU:  			return "NP_ADDON_RCU";  				
		case NP_ADDON_DIGITAL:  		return "NP_ADDON_DIGITAL";  			
		case NP_IRO_DIGITAL_MIMO:  		return "NP_IRO_DIGITAL_MIMO";  			

		case NP_AMP_SISO:  				return "NP_AMP_SISO";  				
		case NP_AMP_MIMO:  				return "NP_AMP_MIMO";  				

		case NP_PSU:  					return "NP_PSU";  				

		case NP_UDP_UNDEFINE:  			return "NP_UDP_UNDEFINE";  			
		case NP_DEBUG:  				return "NP_DEBUG";  					

		default: 						return "UNKOWN";  					
	}
}

char * QMHSInstall_str( INT8U Type )
{
	switch(Type)
	{
		case _BR_QRO_CON:  				return "_BR_QRO_CON";  			
		case _BR_QHUB_CON:  			return "_BR_QHUB_CON";  			
		case _BR_QSHS_CON:  			return "_BR_QSHS_CON";  			
		default: 						return "_BR_UNUSE";  					
	}
}
#ifdef NEVER
char * Amp_str( INT8U AmpInx )
{
	switch(AmpInx)
	{
		case PAU_WLTE21_S_INX:  		return "PAU_WLTE21_S_INX";  			
		case PAU_2G_LTE08_S_INX:  		return "PAU_2G_LTE08_S_INX";  			
		case PAU_LTE18_S_INX:  			return "PAU_LTE18_S_INX";  			
		case PAU_LTE26_S_INX:  			return "PAU_LTE26_S_INX"; 
		
		case PAU_WLTE21_M_INX:  		return "PAU_WLTE21_M_INX";  			
		case PAU_LTE08_M_INX:  			return "PAU_LTE08_M_INX";  			
		case PAU_LTE18_M_INX:  			return "PAU_LTE18_M_INX";  			
		case PAU_LTE26_M_INX:  			return "PAU_LTE26_M_INX";  
		
		default: 						return "PAU_UNDEFINE";  					
	}
}
#endif /* NEVER */
char * Amp_str( INT8U AmpInx )
{
	switch(AmpInx)
	{
		case PAU_WLTE21_S_INX:  		return "WLTE2.1_S";  			
		case PAU_2G_LTE08_S_INX:  		return "2G_LTE0.8_S";  			
		case PAU_LTE18_S_INX:  			return "LTE1.8_S";  			
		case PAU_LTE26_S_INX:  			return "LTE2.6_S"; 
		
		case PAU_WLTE21_M_INX:  		return "WLTE2.1_M";  			
		case PAU_LTE08_M_INX:  			return "LTE0.8_M";  			
		case PAU_LTE18_M_INX:  			return "LTE1.8_M";  			
		case PAU_LTE26_M_INX:  			return "LTE2.6_M";  
		
		default: 						return "PAU_UNDEFINE";  					
	}
}


char * Delay_Node_Path_str( int NodeType )
{
	switch(NodeType)
	{
		case iMHS_DELAY_TYPE_3G_SEC1:  			return "iMHS_DELAY_TYPE_3G_SEC1";  			
		//case iMHS_DELAY_TYPE_3G_SEC2:  			return "iMHS_DELAY_TYPE_3G_SEC2";  			
		case iMHS_DELAY_TYPE_LTE08_SEC1:  		return "iMHS_DELAY_TYPE_LTE08_SEC1";  			
		//case iMHS_DELAY_TYPE_LTE08_SEC2:  		return "iMHS_DELAY_TYPE_LTE08_SEC2";  			
		case iMHS_DELAY_TYPE_LTE18_SEC1:  		return "iMHS_DELAY_TYPE_LTE18_SEC1"; 					
		//case iMHS_DELAY_TYPE_LTE18_SEC2:  		return "iMHS_DELAY_TYPE_LTE18_SEC2";  					

		case iMHS_DELAY_TYPE_WIBRO_SEC1:  		return "iMHS_DELAY_TYPE_WIBRO_SEC1";  				
		case iMHS_DELAY_TYPE_LTE21_SEC1:  		return "iMHS_DELAY_TYPE_LTE21_SEC1";  				
		//case iMHS_DELAY_TYPE_LTE21_SEC2:  		return "iMHS_DELAY_TYPE_LTE21_SEC2";  				
		case iMHS_DELAY_TYPE_LTE26_SEC1:  		return "iMHS_DELAY_TYPE_LTE4TH_SEC1";  				
		//case iMHS_DELAY_TYPE_LTE26_SEC2:  		return "iMHS_DELAY_TYPE_LTE4TH_SEC2";  		

		default: 								return "UNKOWN";  					
	}
}
char * Delay_Node_Type_str( int NodeType )
{
	switch(NodeType)
	{
		case SVC_NODE_NOTHING:  				return "SVC_NODE_NOTHING";  			
		//case SVC_NODE_QEMHS:  					return "SVC_NODE_QEMHS";  			
		//case SVC_NODE_QMHS:  					return "SVC_NODE_QMHS";  			
		//case SVC_NODE_QSHS:  					return "SVC_NODE_QSHS";  			
		case SVC_NODE_QEiMHS:  					return "SVC_NODE_QEiMHS"; 					
		case SVC_NODE_QiMHS:  					return "SVC_NODE_QiMHS";  					
		case SVC_NODE_QiSHS:  					return "SVC_NODE_QiSHS";  				

		default: 								return "UNKOWN";  					
	}
}

char * Path_Type_str( int PathType )
{
	switch(PathType)
	{
		case PATH_TYPE_FWD0:  					return "PATH_TYPE_FWD0";  			
		case PATH_TYPE_FWD1:  					return "PATH_TYPE_FWD1";  			
		case PATH_TYPE_RVS0:  					return "PATH_TYPE_RVS0";  			
		case PATH_TYPE_RVS1:  					return "PATH_TYPE_RVS1";  			
		case PATH_TYPE_MAX:  					return "PATH_TYPE_MAX"; 					

		default: 								return "UNKOWN";  					
	}
}

char * Bip_Inx_str( int BipInx )
{
	switch(BipInx)
	{
		case BIP_INX_MAIN0:  					return "BIP_INX_MAIN0";  			
		case BIP_INX_EXT0:  					return "BIP_INX_EXT0";  			
		case BIP_INX_EXT1:  					return "BIP_INX_EXT1";  			
		case BIP_INX_EXT2:  					return "BIP_INX_EXT2";  			
		case BIP_INX_MAX:  						return "BIP_INX_MAX"; 					

		default: 								return "UNKOWN";  					
	}
}


char * Sim_Inx_str( int SimInx )
{
	switch(SimInx)
	{
		case SIM_INIT:  						return "SIM_INIT";  			
		case SIM_AUTO_ID_SET:  					return "SIM_AUTO_ID_SET";  			
		case SIM_AUTO_ID_CHK:  					return "SIM_AUTO_ID_CHK";  		
		case SIM_AUTO_INSTALL_SET:  			return "SIM_AUTO_INSTALL_SET";  			
		case SIM_AUTO_INSTALL_CHK:  			return "SIM_AUTO_INSTALL_CHK";  		
		case SIM_AUTO_AMP_USE_CTRL:  			return "SIM_AUTO_AMP_USE_CTRL";  	
		case SIM_AMP_COMM_CHK:  				return "SIM_AMP_COMM_CHK";  	
		case SIM_ENV_MEASURE_ATT_MAX_CTRL:  	return "SIM_ENV_MEASURE_ATT_MAX_CTRL";  			
		case SIM_ENV_MEASURE_ATT_MAX_CHK:  		return "SIM_ENV_MEASURE_ATT_MAX_CHK";  			
		case SIM_ENV_MEASURE_AMP_ON_CTRL:  		return "SIM_ENV_MEASURE_AMP_ON_CTRL"; 					
		case SIM_ENV_MEASURE_AMP_ON_CHK:  		return "SIM_ENV_MEASURE_AMP_ON_CHK"; 					
		case SIM_ENV_MEASURE_PATTERN_CTRL:  	return "SIM_ENV_MEASURE_PATTERN_CTRL"; 					
		case SIM_ENV_MEASURE_PATTERN_ON_CHK:  	return "SIM_ENV_MEASURE_PATTERN_ON_CHK"; 					
		case SIM_ENV_MEASURE_ING:  				return "SIM_ENV_MEASURE_ING"; 					
		case SIM_ENV_MEASURE_ATT_1DB_CTRL:  	return "SIM_ENV_MEASURE_ATT_1DB_CTRL"; 					
		case SIM_ENV_MEASURE_ATT_1DB_DEC_CHK:  	return "SIM_ENV_MEASURE_ATT_1DB_DEC_CHK"; 					
		case SIM_ENV_MEASURE_FAIL_AMP_RECOVERY: return "SIM_ENV_MEASURE_FAIL_AMP_RECOVERY"; 					
		case SIM_ENV_MEASURE_FAIL:  			return "SIM_ENV_MEASURE_FAIL"; 					
		case SIM_PATH_AUTO_SET:  				return "SIM_PATH_AUTO_SET"; 					
		case SIM_PATH_AUTO_CHK:  				return "SIM_PATH_AUTO_CHK"; 			
		case SIM_PATH_AUTO_DELAY_SET:  			return "SIM_PATH_AUTO_DELAY_SET"; 					
		case SIM_PATH_AUTO_DELAY_SET_WAIT:  	return "SIM_PATH_AUTO_DELAY_SET_WAIT"; 					
		case SIM_ENV_MEASURE_SUCCESS:  			return "SIM_ENV_MEASURE_SUCCESS"; 					
		case SIM_CANCEL:  						return "SIM_CANCEL"; 					
		case SIM_INIT_ERROR:  					return "SIM_INIT_ERROR"; 					

		default: 								return "UNKOWN";  					
	}
}


char * Sim_Stat_Inx_str( int SimInx )
{
	switch(SimInx)
	{
		case SIM_STAT_IDLE:  					return "SIM_STAT_IDLE";  			
		case SIM_STAT_AUTO_ID:  				return "SIM_STAT_AUTO_ID";  			
		case SIM_STAT_AUTO_INSTALL:  			return "SIM_STAT_AUTO_INSTALL";  			
		case SIM_STAT_PARMETER_AUTO_SET:  		return "SIM_STAT_PARMETER_AUTO_SET";  			
		case SIM_STAT_ENV_TEST:  				return "SIM_STAT_ENV_TEST"; 					
		case SIM_STAT_PATH_AUTO_SET:  			return "SIM_STAT_PATH_AUTO_SET"; 					
		case SIM_STAT_DELAY_AUTO_SET:  			return "SIM_STAT_DELAY_AUTO_SET"; 					
		case SIM_STAT_RF_TEST:  				return "SIM_STAT_RF_TEST"; 					
		case SIM_STAT_SUCCESS:  				return "SIM_STAT_SUCCESS"; 					
		case SIM_STAT_FAIL_VSWR_SISO:  			return "SIM_STAT_FAIL_VSWR_SISO"; 					
		case SIM_STAT_FAIL_VSWR_MIMO:  			return "SIM_STAT_FAIL_VSWR_MIMO"; 					
		case SIM_STAT_FAIL_AC_VOLT:  			return "SIM_STAT_FAIL_AC_VOLT"; 					
		case SIM_STAT_FAIL_PWR:  				return "SIM_STAT_FAIL_PWR"; 					
		case SIM_STAT_FAIL_COMM:  				return "SIM_STAT_FAIL_COMM"; 					
		case SIM_STAT_CANCEL:  					return "SIM_STAT_CANCEL"; 					
		case SIM_STAT_IDLE_ERROR:  				return "SIM_STAT_IDLE_ERROR"; 					

		default: 								return "UNKOWN";  					
	}
}

char * BattInsert_Inx_str( int Inx )
{
	switch(Inx)
	{
		case BATT_INS_INIT:  					return "BATT_INS_INIT";  			
		case BATT_INS_USER_CTRL:  				return "BATT_INS_USER_CTRL";  			
		case BATT_INS_BATT_CHARGE_OFF_CHK:  	return "BATT_INS_BATT_CHARGE_OFF_CHK";  			
		case BATT_INS_WAIT:  					return "BATT_INS_WAIT";  			
		case BATT_INS_VOLTAGE_CHECK:  			return "BATT_INS_VOLTAGE_CHECK"; 					
		case BATT_INS_FAIL:  					return "BATT_INS_FAIL"; 					
		case BATT_INS_END:  					return "BATT_INS_END"; 					

		default: 								return "UNKOWN";  					
	}
}

char * Use_str( int Inx )
{
	switch(Inx)
	{
		case _USE:  							return "사용";  			
		case _UNUSE:  							return "미사용";  			
		default: 								return "UNKOWN";  					
	}
}

char * OnOff_str( int Inx )
{
	switch(Inx)
	{
		case ENABLE:  							return "ON";  			
		case DISABLE:  							return "OFF";  			
		default: 								return "UNKOWN";  					
	}
}
//////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////

////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////
//TABLE
////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////
INT8U TableInxCheck(INT8U TblInx)
{
	INT8U Ret = DTU_SISO;

	switch(TblInx)
	{
		case TBL_2G_LTE08_S_FWD_ATT_INX:
		case TBL_2G_LTE08_S_RVS_ATT_INX:
		case TBL_LTE18_S_FWD_ATT_INX:
		case TBL_LTE18_S_RVS_ATT_INX:
		case TBL_WLTE21_S_FWD_ATT_INX:
		case TBL_WLTE21_S_RVS_ATT_INX:
		case TBL_LTE26_S_FWD_ATT_INX:
		case TBL_LTE26_S_RVS_ATT_INX:
			Ret = DTU_SISO;
		break;

		case TBL_LTE08_M_FWD_ATT_INX:
		case TBL_LTE08_M_RVS_ATT_INX:
		case TBL_LTE18_M_FWD_ATT_INX:
		case TBL_LTE18_M_RVS_ATT_INX:
		case TBL_WLTE21_M_FWD_ATT_INX:
		case TBL_WLTE21_M_RVS_ATT_INX:
		case TBL_LTE26_M_FWD_ATT_INX:
		case TBL_LTE26_M_RVS_ATT_INX:
			Ret = DTU_MIMO;
		break;
#if 1	//2018-05-29 2018 PNCR	//2018-01-18 
		case TBL_2G_LTE08_S_FWD_ATT_ADD_INX:
		case TBL_LTE18_S_FWD_ATT_ADD_INX:
		case TBL_WLTE21_S_FWD_ATT_ADD_INX:
		case TBL_LTE26_S_FWD_ATT_ADD_INX:
			Ret = DTU_SISO_AMP_TBL;
		break;
#endif

#if 1	//2018-05-29 2018 PNCR	//2018-01-18 
		case TBL_LTE08_M_FWD_ATT_ADD_INX:
		case TBL_LTE18_M_FWD_ATT_ADD_INX:
		case TBL_WLTE21_M_FWD_ATT_ADD_INX:
		case TBL_LTE26_M_FWD_ATT_ADD_INX:
			Ret = DTU_MIMO_AMP_TBL;
		break;
#endif
	}

	return Ret;
}
//////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////

////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////
//ODU
////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////
void BipBufferClear(void)
{
	INT8U i = 0;
	
	for ( i = 0; i < BIP_INX_MAX; i++)
	{
		g_SysSts->BipSts.BipSumTimeCntSetFlag[i] = FALSE;
		g_SysSts->BipSts.BipSumAlarmCnt[i] = 0;
		g_SysSts->BipSts.CurrBipAlarm[i] = ~g_SysSts->BipSts.BipAlarm[i];
		g_SysSts->BipSts.CurrBipAlarmMaskFlag[i] = 0xFF;		
		g_SysSts->BipSts.BipAlarmMaskFlag[i] = FALSE;

		g_SysSts->BipSts.BipSumCnt[i] = 0;			//2016-08-26 check?	
		g_SysSts->BipSts.BipSumTimeCnt[i] = 0;		//2016-08-26 check?	
	}

	memset((INT8U *)&g_IRoSts->Bip0SumCnt[0],    0x00, 4);
	memset((INT8U *)&g_IRoSts->ExtBip0SumCnt[0], 0x00, 4);
	memset((INT8U *)&g_IRoSts->ExtBip1SumCnt[0], 0x00, 4);
	memset((INT8U *)&g_IRoSts->ExtBip2SumCnt[0], 0x00, 4);

	g_IRoSts->IRoAlm.Bip0Alarm = NORMAL;
	g_IRoSts->IRoAlm.ExtBip0Alarm = NORMAL;
	//2016-08-26 check?	g_IRoSts->IRoAlm.ExtBip1Alarm = NORMAL;
	//2016-08-26 check?	g_IRoSts->IRoAlm.ExtBip2Alarm = NORMAL;
}

////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////

//////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////
// ETC
//////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////
INT8U BattExtensionModeEnterCheck(void)
{
	INT8U Ret = FALSE;

	if (g_SysSts->AmpSts.BattExtModeStep != BATT_AC_ALM_CHECK)
	{
		Ret = TRUE;
	}

	return Ret;
}
INT8U AmpStandbyModeEnterCheck(void)
{
	INT8U Ret = FALSE;

	if (g_SysSts->AmpSts.AmdStandbyModeStep != AMP_STANDBY_MODE_INIT_CHECK)
	{
		Ret = TRUE;
	}
	//2020-04-16 20pncr
//2020-06-05 20pncr			if (g_SysSts->AmpSts.AsmSchModeStep != AMP_STANDBY_MODE_INIT_CHECK)
//2020-06-05 20pncr				Ret = TRUE;

	return Ret;
}
//2020-04-16 20pncr
INT8U MimoStandbyModeEnterCheck(INT8U AmpInx)
{
	INT8U Ret = FALSE;


	switch(AmpInx)
	{
		case PAU_WLTE21_M_INX:
			if (g_SysSts->AmpSts.MimoStandbyModeLte21Step >= MIMO_STANDBY_MODE_ON_LEVEL_CHECK)
				Ret = TRUE;
		break;
		case PAU_LTE08_M_INX:
			if (g_SysSts->AmpSts.MimoStandbyModeLte08Step >= MIMO_STANDBY_MODE_ON_LEVEL_CHECK)
				Ret = TRUE;
		break;
		case PAU_LTE18_M_INX:
			if (g_SysSts->AmpSts.MimoStandbyModeLte18Step >= MIMO_STANDBY_MODE_ON_LEVEL_CHECK)
				Ret = TRUE;
		break;
		case PAU_LTE26_M_INX:
			if (g_SysSts->AmpSts.MimoStandbyModeLte26Step >= MIMO_STANDBY_MODE_ON_LEVEL_CHECK)
				Ret = TRUE;
		break;
	}

	return Ret;
}

INT8U Get_CellSleepModeStep(INT8U AmpInx)		//2020-04-16 20pncr
{
	INT8U Ret = FALSE;

	if (g_SysSts->AmpSts.CellSleepModeStep[AmpInx] > CELL_SLP_INIT)	Ret = TRUE;

	return Ret;
}
//////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////

////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////
//Wave Graph
////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////
INT8U WrcsWaveTypeToDigitalWaveType(INT8U TypeIndex, INT8U *DigWaveIndex)
{
	INT8U Ret = TRUE;
	
	switch(TypeIndex)
	{
		case WAVE_TYPE_WRCS_2G_LTE_SISO:	
		case WAVE_TYPE_WRCS_LTE_MIMO:	
		case WAVE_TYPE_WRCS_LTEA_10_SISO:
		case WAVE_TYPE_WRCS_LTEA_10_MIMO:
		case WAVE_TYPE_WRCS_LTEA_20_SISO:
		case WAVE_TYPE_WRCS_LTEA_20_MIMO:
		case WAVE_TYPE_WRCS_3G:			
		case WAVE_TYPE_WRCS_WIBRO:		
			*DigWaveIndex = TypeIndex - WAVE_TYPE_WRCS_2G_LTE_SISO;
		break;

		case WAVE_TYPE_WRCS_3G_LTE21_TX_SISO:	
			*DigWaveIndex = WAVE_TYPE_DIG_3G_LTE21_TX_SISO;
		break;
		case WAVE_TYPE_WRCS_3G_LTE21_TX_MIMO:	
			*DigWaveIndex = WAVE_TYPE_DIG_3G_LTE21_TX_MIMO;
		break;

		case WAVE_TYPE_WRCS_3G_LTE21_RX_SISO:	
			*DigWaveIndex = WAVE_TYPE_DIG_3G_LTE21_RX_SISO;
		break;
		case WAVE_TYPE_WRCS_3G_LTE21_RX_MIMO:	
			*DigWaveIndex = WAVE_TYPE_DIG_3G_LTE21_RX_MIMO;
		break;

		default:
			Ret = FALSE;
		break;
	}
	return Ret;
}

INT8U DigitalWaveTypeToWrcsWaveType(INT8U TypeIndex, INT8U *WrcsWaveIndex)
{
	INT8U Ret = TRUE;
	switch(TypeIndex)
	{
		case WAVE_TYPE_DIG_2G_LTE_SISO:	
		case WAVE_TYPE_DIG_LTE_MIMO:	
		case WAVE_TYPE_DIG_LTEA_10_SISO:
		case WAVE_TYPE_DIG_LTEA_10_MIMO:
		case WAVE_TYPE_DIG_LTEA_20_SISO:
		case WAVE_TYPE_DIG_LTEA_20_MIMO:
		case WAVE_TYPE_DIG_3G:			
		case WAVE_TYPE_DIG_WIBRO:		
			*WrcsWaveIndex = WAVE_TYPE_WRCS_2G_LTE_SISO + TypeIndex;
		break;

		case WAVE_TYPE_DIG_3G_LTE21_TX_SISO:	
			*WrcsWaveIndex = WAVE_TYPE_WRCS_3G_LTE21_TX_SISO;
		break;
		case WAVE_TYPE_DIG_3G_LTE21_TX_MIMO:	
			*WrcsWaveIndex = WAVE_TYPE_WRCS_3G_LTE21_TX_MIMO;
		break;

		case WAVE_TYPE_DIG_3G_LTE21_RX_SISO:	
			*WrcsWaveIndex = WAVE_TYPE_WRCS_3G_LTE21_RX_SISO;
		break;
		case WAVE_TYPE_DIG_3G_LTE21_RX_MIMO:	
			*WrcsWaveIndex = WAVE_TYPE_WRCS_3G_LTE21_RX_MIMO;
		break;

		default:
			Ret = FALSE;
		break;
	}
	return Ret;
}


INT8U WaveGraphQRORqst(INT8U TypeIndex)
{
	INT8U Ret = FALSE;
	
	switch(TypeIndex)
	{
		case WAVE_TYPE_WRCS_2G_LTE_SISO:	
		case WAVE_TYPE_WRCS_LTE_MIMO:	
		case WAVE_TYPE_WRCS_LTEA_10_SISO:
		case WAVE_TYPE_WRCS_LTEA_10_MIMO:
		case WAVE_TYPE_WRCS_LTEA_20_SISO:
		case WAVE_TYPE_WRCS_LTEA_20_MIMO:
		case WAVE_TYPE_WRCS_3G:			
		case WAVE_TYPE_WRCS_WIBRO:		
			Ret = TRUE;
		break;

		default:
			Ret = FALSE;
		break;
	}
	return Ret;
}

////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////

/////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////
// Alarm Log
/////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////
INT8U Is_Alarm_Status_Changed (void)
{
	int ret = FALSE;
	int res = 0;

	res = memcmp((char *)g_AlarmStatusBackup->Data, (char *)g_IRoSts->IRoAlm.Data, sizeof(ST_IRO_AlmDataStr));

	if (res != 0)
	{
		if (DebugCheckFunc(DEBUG_3TH_ALARM_LOG, DEBUG_2ND_TX_ENABLE))
			fw_dbgf(D_INFO, VT_CYAN "[RES] %d\n" VT_END, res);
		memcpy((INT8U *)g_AlarmStatusBackup, (INT8U *)&g_IRoSts->IRoAlm.Data, sizeof(ST_IRO_AlmDataStr));
		ret = TRUE;
	}

	return ret;
}

int Generate_Init_File (int last_tmp_file_index, int last_tmp_file_data_cnt)
{
	int ret = ALRMLOG_FILE_DATA_MAX;
	int res = 0;
	int fd = -1;
	char file_name[PATH_NAME_SIZE_MAX] = {0,};
	char *buf = NULL;
	int rd_size = 0, wr_size = 0;
	off_t offset = 0;

	if (g_AlarmLogInfo->alrmlog_chunk_size == 0)
	{
		if (DebugCheckFunc(DEBUG_3TH_ALARM_LOG, DEBUG_2ND_TX_ENABLE))
			fw_dbgf(D_INFO, VT_RED "[ERR] STATUS PACKET SIZE ZERO\n" VT_END);
		ret = ERR_FAIL;
		goto exit;
	}

	if (g_IRoSts->Systemdatetime.Year < 14)
	{
		if (DebugCheckFunc(DEBUG_3TH_ALARM_LOG, DEBUG_2ND_TX_ENABLE))
			fw_dbgf(D_INFO, VT_RED "[ERR] System time is too old\n" VT_END);

		ret = ERR_FAIL;
		goto exit;
	}

	if (DebugCheckFunc(DEBUG_3TH_ALARM_LOG, DEBUG_2ND_TX_ENABLE))
		fw_dbgf(D_INFO, VT_GREEN "[TMP FILE CNT] %d\n" VT_END, g_AlarmLogInfo->tmp_file_cnt);

	if (g_AlarmLogInfo->tmp_file_cnt >= 2)
	{
		if ((rd_size = ((ALRMLOG_TMPFILE_DATA_MAX - g_AlarmLogInfo->data_cnt) * g_AlarmLogInfo->alrmlog_chunk_size)) > 0)
		{
			int prev_file_index = g_AlarmLogInfo->index - 1;
			if (prev_file_index == 0)
				prev_file_index = 3;

			if (DebugCheckFunc(DEBUG_3TH_ALARM_LOG, DEBUG_2ND_TX_ENABLE))
				fw_dbgf(D_INFO, VT_GREEN "[PREV TMP FILE INDEX] %d\n" VT_END, prev_file_index);

			snprintf(file_name, PATH_NAME_SIZE_MAX, "%s/%s%02d", LOG_PATH_VOLATILE, TMP_LOG_FILE_PREFIX, prev_file_index); 
			if (DebugCheckFunc(DEBUG_3TH_ALARM_LOG, DEBUG_2ND_TX_ENABLE))
				fw_dbgf(D_INFO, VT_YELLOW "[PREV TMP FILE NAME] %s\n" VT_END, file_name);

			if ((fd = open(file_name, O_RDONLY, 0644)) == -1)
			{
				if (DebugCheckFunc(DEBUG_3TH_ALARM_LOG, DEBUG_2ND_TX_ENABLE))
					fw_dbgf(D_INFO, VT_RED "[ERR:%d] %s\n" VT_END, __LINE__, strerror(errno));
				ret = ERR_FAIL;
				goto exit;
			}

			//fw_dbgf(D_INFO, VT_YELLOW "open fd = %d\n" VT_END, fd);	//2014-08-29
			buf = (char *)tk_calloc_checked( ALRMLOG_TMPFILE_DATA_MAX, g_AlarmLogInfo->alrmlog_chunk_size );	//semgrep	buf = (char *)calloc(ALRMLOG_TMPFILE_DATA_MAX * g_AlarmLogInfo->alrmlog_chunk_size, sizeof(char));
			if (buf == NULL)
			{
				if (DebugCheckFunc(DEBUG_3TH_ALARM_LOG, DEBUG_2ND_TX_ENABLE))
					fw_dbgf(D_INFO, VT_RED "[ERR:%d] %s\n" VT_END, __LINE__, strerror(errno));
				ret = ERR_FAIL;
				goto exit;
			}

			lseek(fd, g_AlarmLogInfo->data_cnt * g_AlarmLogInfo->alrmlog_chunk_size, SEEK_SET);

			if (DebugCheckFunc(DEBUG_3TH_ALARM_LOG, DEBUG_2ND_TX_ENABLE))
				fw_dbgf(D_INFO, VT_CYAN "[READ SIZE] %d\n" VT_END, rd_size);

			if ((res = read(fd, buf, rd_size)) == -1)
			{
				if (DebugCheckFunc(DEBUG_3TH_ALARM_LOG, DEBUG_2ND_TX_ENABLE))
					fw_dbgf(D_INFO, VT_RED "[ERR:%d] %s\n" VT_END, __LINE__, strerror(errno));
				ret = ERR_FAIL;
				goto exit;
			}
			else if (res != rd_size)
			{
				if (DebugCheckFunc(DEBUG_3TH_ALARM_LOG, DEBUG_2ND_TX_ENABLE))
					fw_dbgf(D_INFO, VT_RED "[ERR:%d] %s\n" VT_END, __LINE__, strerror(errno));
				ret = ERR_FAIL;
				goto exit;
			}

			offset = rd_size;
			ret = (ALRMLOG_FILE_DATA_MAX - ALRMLOG_TMPFILE_DATA_MAX);
			wr_size = ALRMLOG_TMPFILE_DATA_MAX * g_AlarmLogInfo->alrmlog_chunk_size;

			//fw_dbgf(D_INFO, VT_YELLOW "close fd = %d\n" VT_END, fd);	//2014-08-29
			close(fd);
			fd = -1;
		}
	}

	// Read tmp file of current index
	if (g_AlarmLogInfo->data_cnt > 0)
	{
		snprintf(file_name, PATH_NAME_SIZE_MAX, "%s/%s%02d", LOG_PATH_VOLATILE, TMP_LOG_FILE_PREFIX, g_AlarmLogInfo->index); 

		if (DebugCheckFunc(DEBUG_3TH_ALARM_LOG, DEBUG_2ND_TX_ENABLE))
			fw_dbgf(D_INFO, VT_YELLOW "[CUR TMP FILE NAME] %s\n" VT_END, file_name);

		if ((fd = open(file_name, O_RDONLY, 0644)) == -1)
		{
			if (DebugCheckFunc(DEBUG_3TH_ALARM_LOG, DEBUG_2ND_TX_ENABLE))
				fw_dbgf(D_INFO, VT_RED "[ERR:%d] %s\n" VT_END, __LINE__, strerror(errno));
			ret = ERR_FAIL;
			goto exit;
		}

		//fw_dbgf(D_INFO, VT_YELLOW "open fd = %d\n" VT_END, fd);	//2014-08-29
		rd_size = g_AlarmLogInfo->data_cnt * g_AlarmLogInfo->alrmlog_chunk_size;
		if (buf == NULL)
		{
			buf = (char *)tk_calloc_checked( (size_t)rd_size, sizeof(char) );	//semgrep	buf = TK_ALLOC_SAFE( char, rd_size );

			if (buf == NULL)
			{
				if (DebugCheckFunc(DEBUG_3TH_ALARM_LOG, DEBUG_2ND_TX_ENABLE))
					fw_dbgf(D_INFO, VT_RED "[ERR:%d] %s\n" VT_END, __LINE__, strerror(errno));
				ret = ERR_FAIL;
				goto exit;
			}

			offset = 0;
			wr_size = rd_size;
			ret = (ALRMLOG_FILE_DATA_MAX - g_AlarmLogInfo->data_cnt);
		}

		if (DebugCheckFunc(DEBUG_3TH_ALARM_LOG, DEBUG_2ND_TX_ENABLE))
		{
			fw_dbgf(D_INFO, VT_CYAN "[OFFSET] %d\n" VT_END, offset);
			fw_dbgf(D_INFO, VT_CYAN "[READ SIZE] %d\n" VT_END, rd_size);
		}

		if ((res = read(fd, (char *)(buf + offset), rd_size)) == -1)
		{
			if (DebugCheckFunc(DEBUG_3TH_ALARM_LOG, DEBUG_2ND_TX_ENABLE))
				fw_dbgf(D_INFO, VT_RED "[ERR:%d] %s\n" VT_END, __LINE__, strerror(errno));
			ret = ERR_FAIL;
			goto exit;
		}
		else if (res != rd_size)
		{
			if (DebugCheckFunc(DEBUG_3TH_ALARM_LOG, DEBUG_2ND_TX_ENABLE))
				fw_dbgf(D_INFO, VT_RED "[ERR:%d] Size mismatch = %d\n" VT_END, __LINE__, res);
			ret = ERR_FAIL;
			goto exit;
		}

		//fw_dbgf(D_INFO, VT_YELLOW "close fd = %d\n" VT_END, fd);	//2014-08-29
		close(fd);
		fd = -1;
	}

	if (buf != NULL)
	{
		snprintf(file_name, PATH_NAME_SIZE_MAX, "%s/%s.%s", LOG_PATH_NV_ALRM, g_AlarmLogInfo->file_name, ALRMLOG_FILE_EXTENSION);

		if (DebugCheckFunc(DEBUG_3TH_ALARM_LOG, DEBUG_2ND_TX_ENABLE))
			fw_dbgf(D_INFO, VT_CYAN "[FILE NAME] %s\n" VT_END, file_name);

		if ((fd = open(file_name, O_WRONLY | O_CREAT, 0644)) == -1)
		{
			if (DebugCheckFunc(DEBUG_3TH_ALARM_LOG, DEBUG_2ND_TX_ENABLE))
				fw_dbgf(D_INFO, VT_RED "[ERR:%d] %s\n" VT_END, __LINE__, strerror(errno));
			ret = ERR_FAIL;
			goto exit;
		}

		if (DebugCheckFunc(DEBUG_3TH_ALARM_LOG, DEBUG_2ND_TX_ENABLE))
			fw_dbgf(D_INFO, VT_CYAN "[WRITE SIZE] %d\n" VT_END, wr_size);

		if ((res = write(fd, buf, wr_size)) == -1)
		{
			if (DebugCheckFunc(DEBUG_3TH_ALARM_LOG, DEBUG_2ND_TX_ENABLE))
				fw_dbgf(D_INFO, VT_RED "[ERR:%d] %s\n" VT_END, __LINE__, strerror(errno));
			ret = ERR_FAIL;
			goto exit;
		}
		else if (res != wr_size)
		{
			if (DebugCheckFunc(DEBUG_3TH_ALARM_LOG, DEBUG_2ND_TX_ENABLE))
				fw_dbgf(D_INFO, VT_RED "[ERR:%d] %s\n" VT_END, __LINE__, strerror(errno));
			ret = ERR_FAIL;
			goto exit;
		}

		free(buf);
		buf = NULL;

		//fw_dbgf(D_INFO, VT_YELLOW "close fd = %d\n" VT_END, fd);	//2014-08-29
		fsync(fd);
		close(fd);
		fd = -1;
	}

exit:
	if (fd != -1)		//2014-08-29>= 0)
		close(fd);

	if (buf != NULL)
		free(buf);

	return ret;
}

int AlarmLog_Make_Data (ST_WRCSFrame *d)
{
	ST_WRCSFrame *data = d;
	int len = 0;
	int i = 0, BodyNo = 0, Len = 0;

	data->Stx[len++] = STX;
	data->Stx[len++] = STX;
	data->Stx[len++] = STX;
	data->Stx[len++] = STX;

	data->TryNo = '0';		 len++;

	data->BodyLength = 0;

	for (i = 0; i<= BodyNo; i++)
	{
		Len = ((data->BodyFrame[i].SubLen[0] << 8) | data->BodyFrame[i].SubLen[1]) + 5 + 2 + 2;
		data->BodyLength += Len;
	}

	data->BodyLen[0] = (INT8U)((data->BodyLength >> 8) & 0xff);		len++;
	data->BodyLen[1] = (INT8U)(data->BodyLength & 0xff);			len++;

	data->CheckSum = data->TryNo + data->BodyLen[0] + data->BodyLen[1];		len++;

	return (len + data->BodyLength + 1);
}

int AlarmLog_AppendData2File (char *data, int size, int locate)
{
	char file_name[PATH_NAME_SIZE_MAX] = {0,};
	int ret = ERR_FAIL;
	int res = 0;
	int fd = -1;
	int fopts = O_WRONLY | O_APPEND | O_CREAT;
	char *pBuf = NULL;

	if (locate == LOG_SAVE_TO_RAM)
	{
		if (g_AlarmLogInfo->data_cnt >= ALRMLOG_TMPFILE_DATA_MAX)
		{
			g_AlarmLogInfo->data_cnt = 0;
			g_AlarmLogInfo->index += 1;
			if (g_AlarmLogInfo->index > ALRMLOG_TMPFILE_CNT_MAX)
				g_AlarmLogInfo->index = 1;

			if (g_AlarmLogInfo->tmp_file_cnt++ >= ALRMLOG_TMPFILE_CNT_MAX)
				g_AlarmLogInfo->tmp_file_cnt = ALRMLOG_TMPFILE_CNT_MAX;
		}

		snprintf(file_name, PATH_NAME_SIZE_MAX, TMP_LOG_FILE_NAME_FORMAT, LOG_PATH_VOLATILE, TMP_LOG_FILE_PREFIX, g_AlarmLogInfo->index);

		// File remove
		if (g_AlarmLogInfo->data_cnt == 0)
		{
			if (access(file_name, F_OK) == 0)
			{
				fopts &= ~O_APPEND;
				fopts |= O_TRUNC;
			}

			if (g_AlarmLogInfo->tmp_file_cnt == 0)
				g_AlarmLogInfo->tmp_file_cnt = 1;
		}
	}
	else if (locate == LOG_SAVE_TO_NAND)
	{
		snprintf(file_name, PATH_NAME_SIZE_MAX, "%s/%s.%s", LOG_PATH_NV_ALRM, g_AlarmLogInfo->file_name, ALRMLOG_FILE_EXTENSION);
	}

	// Data append
	if ((fd = open(file_name, fopts, 0644)) == -1)
	{
		if (DebugCheckFunc(DEBUG_3TH_ALARM_LOG, DEBUG_2ND_TX_ENABLE))
			fw_dbgf(D_INFO, VT_RED "[ERR:%d] Open failure: %s\n" VT_END, __LINE__, strerror(errno));
		ret = ERR_FAIL;
	}
	else
	{
		//fw_dbgf(D_INFO, VT_YELLOW "open fd = %d\n" VT_END, fd);	//2014-08-29
		pBuf = (char *)tk_calloc_checked( (size_t)g_AlarmLogInfo->alrmlog_chunk_size, sizeof(char) );	//semgrep	pBuf = TK_ALLOC_SAFE( char, g_AlarmLogInfo->alrmlog_chunk_size );
		if (pBuf == NULL)
		{
			ret = ERR_FAIL;
		}
		else
		{
		memcpy(pBuf, data, size);
		if ((res = write(fd, pBuf, g_AlarmLogInfo->alrmlog_chunk_size)) == -1)
		{
			if (DebugCheckFunc(DEBUG_3TH_ALARM_LOG, DEBUG_2ND_TX_ENABLE))
				fw_dbgf(D_INFO, VT_RED "[ERR:%d] %s\n" VT_END, __LINE__, strerror(errno));
			ret = ERR_FAIL;
		}
		else if (res != g_AlarmLogInfo->alrmlog_chunk_size)
		{
			if (DebugCheckFunc(DEBUG_3TH_ALARM_LOG, DEBUG_2ND_TX_ENABLE))
				fw_dbgf(D_INFO, VT_RED "[ERR:%d] Size mismatch\n" VT_END, __LINE__);
			ret = ERR_FAIL;
		}
		else
		{
			//fw_dbgf(D_INFO, VT_YELLOW "close fd = %d\n" VT_END, fd);	//2014-08-29
			fsync(fd);
			close(fd);
			fd = -1;

			if (locate == LOG_SAVE_TO_RAM)
				g_AlarmLogInfo->data_cnt++;

			ret = ERR_SUCCESS;
		}

		}

		if (pBuf != NULL)
			free(pBuf);
	}
	
	if (DebugCheckFunc(DEBUG_3TH_ALARM_LOG, DEBUG_2ND_TX_ENABLE))
		fw_dbgf(D_INFO, VT_CYAN "[TMP FILE] index = %d, data size = %d\n" VT_END, g_AlarmLogInfo->index, g_AlarmLogInfo->data_cnt);

	if (fd != -1)
	{	//2014-08-29
		//fw_dbgf(D_INFO, VT_YELLOW "close fd = %d\n" VT_END, fd);	//2014-08-29
		close(fd);
	}	//2014-08-29

	return ret;
}

int check_time (struct timeval *tv_before, unsigned int time_intv)
{
	unsigned long tm_before = 0;
	unsigned long tm_current = 0;
	struct timeval tv_current;
	int ret = FALSE;
	int elapsed = 0;

	// get current time
	gettimeofday(&tv_current, NULL);
	
	tm_before = (tv_before->tv_sec * 1000) + (tv_before->tv_usec / 1000);
	tm_current = (tv_current.tv_sec * 1000) + (tv_current.tv_usec / 1000);

	if ((elapsed = (tm_current - tm_before)) >= time_intv)
	{
		if (DebugCheckFunc(DEBUG_3TH_ALARM_LOG, DEBUG_2ND_TX_ENABLE))
			fw_dbgf(D_INFO, VT_YELLOW "elapsed = %d\n" VT_END, elapsed);
		memcpy((char *)tv_before, (char *)&tv_current, sizeof(struct timeval));
		ret = TRUE;
	}

	return ret;
}

int get_oldest_file_name (char *path, char *file_name)
{
	DIR *dir = NULL;
	struct dirent *d = NULL;
	char strTemp[PATH_NAME_SIZE_MAX] = {0,};
	int ret = ERR_FAIL;
	int res = 0;

	// set large value
	snprintf(strTemp, PATH_NAME_SIZE_MAX, "999999999999");

	if (DebugCheckFunc(DEBUG_3TH_ALARM_LOG, DEBUG_2ND_TX_ENABLE))
		fw_dbgf(D_INFO, VT_MAGENTA "[DIR] %s\n" VT_END, path);

	if ((dir = opendir(path)) != NULL)
	{
		while ((d = readdir(dir)) != NULL)
		{
			if (d->d_type == DT_REG)
			{
//				if ((res = strcmp(strTemp, d->d_name)) > 0)
				if ((res = strncmp(strTemp, d->d_name, 12)) > 0)
				{
					snprintf(strTemp, sizeof(strTemp), "%s", d->d_name);	//semgrep	strncpy(strTemp, d->d_name, strlen(d->d_name));
				}

				if (DebugCheckFunc(DEBUG_3TH_ALARM_LOG, DEBUG_2ND_TX_ENABLE))
					fw_dbgf(D_INFO, VT_MAGENTA "[FILE] %s, [RES] %d\n" VT_END, d->d_name, res);
			}
		}

		if (strstr(strTemp, "999999999999") == NULL)
		{
			snprintf(file_name, PATH_NAME_SIZE_MAX, "%s", strTemp);		//semgrep	strncpy(file_name, strTemp, strlen(strTemp));
			if (DebugCheckFunc(DEBUG_3TH_ALARM_LOG, DEBUG_2ND_TX_ENABLE))
				fw_dbgf(D_INFO, VT_GREEN "[OLDEST FILE] %s\n" VT_END, file_name);
			ret = ERR_SUCCESS;
		}
		else
		{
			ret = ERR_FAIL;
		}
	}
	else
	{
		if (DebugCheckFunc(DEBUG_3TH_ALARM_LOG, DEBUG_2ND_TX_ENABLE))
			fw_dbgf(D_INFO, VT_RED "[ERR:%d] %s\n" VT_END, __LINE__, strerror(errno));
	}

	if (dir != NULL)
		closedir(dir);

	return ret;
}

int get_number_of_files_indir (char *path)
{
	DIR *dir = NULL;
	struct dirent *d = NULL;
	int ret = ERR_FAIL;
	int cnt = 0;
	
	if ((dir = opendir(path)) != NULL)
	{
		while ((d = readdir(dir)) != NULL)
		{
			if (d->d_type == DT_REG)
			{
				cnt++;
			}
		}

		ret = cnt;

		closedir(dir);
	}

	return ret;
}

const char *reset_event_log_header =
			"-------------------------------------------\n"\
			" 0x01: Reset by user\n"\
			" 0x02: Reset after upgrade\n"\
			" 0x03: Reset by power down\n"\
			" 0x04: Etc.\n"\
			" 0x05: Auto\n"\
			" 0x06: Reset by power control\n"\
			"-------------------------------------------\n"\
			" Date		Time		Reason\n"\
			"-------------------------------------------\n";

int make_reset_evnet_log_header (char *file_name)
{
	int fd = -1;
	int res = 0;
	int ret = ERR_FAIL;

	if ((fd = open(file_name, O_WRONLY | O_CREAT | O_TRUNC, 0644)) != -1)
	{
		if ((res = write(fd, reset_event_log_header, strlen(reset_event_log_header))) == -1)
		{
			if (DebugCheckFunc(DEBUG_3TH_ALARM_LOG, DEBUG_2ND_TX_ENABLE))
				fw_dbgf(D_INFO, VT_RED "[ERR:%d] %s\n" VT_END, __LINE__, strerror(errno));
		}
		else if (res != strlen(reset_event_log_header))
		{
			if (DebugCheckFunc(DEBUG_3TH_ALARM_LOG, DEBUG_2ND_TX_ENABLE))
				fw_dbgf(D_INFO, VT_RED "[ERR:%d] Size mismatch\n" VT_END, __LINE__);
		}
		else
		{
			fsync(fd);
			close(fd);
			fd = -1;
			ret = ERR_SUCCESS;
		}
	}

	if (fd != -1)
		close(fd);
	return ret;
}

int append_reset_event_log (char *file_name)
{
	int fd = -1;
	int fopts = (O_WRONLY | O_CREAT | O_APPEND);
	char strTemp[256] = {0,};
	int ret = ERR_FAIL;
	int res = 0;
	int len = 0;

	snprintf(strTemp, 256, " %04d-%02d-%02d\t%02d:%02d:%02d\t%04x\n", 
			2000 + g_IRoSts->Systemdatetime.Year, g_IRoSts->Systemdatetime.Month,
			g_IRoSts->Systemdatetime.Day, g_IRoSts->Systemdatetime.Hour,
			g_IRoSts->Systemdatetime.Minute, g_IRoSts->Systemdatetime.Second,
			g_SysSts->AlmSts.ResetCause);

	len = strlen(strTemp);

	if ((fd = open(file_name, fopts, 0644)) != -1)
	{
		if ((res = write(fd, strTemp, len)) == -1)
		{
			if (DebugCheckFunc(DEBUG_3TH_ALARM_LOG, DEBUG_2ND_TX_ENABLE))
				fw_dbgf(D_INFO, VT_RED "[ERR:%d] %s\n" VT_END, __LINE__, strerror(errno));
			ret = ERR_FAIL;
		}
		else if (res != len)
		{
			if (DebugCheckFunc(DEBUG_3TH_ALARM_LOG, DEBUG_2ND_TX_ENABLE))
				fw_dbgf(D_INFO, VT_RED "[ERR:%d] Size mismatch\n" VT_END, __LINE__);
			ret = ERR_FAIL;
		}
		else
		{
			if (DebugCheckFunc(DEBUG_3TH_ALARM_LOG, DEBUG_2ND_TX_ENABLE))
				fw_dbgf(D_INFO, VT_GREEN "[APPEND RST LOG] Success\n" VT_END);
			fsync(fd);
			close(fd);
			fd = -1;
			ret = ERR_SUCCESS;
		}
	}
	
	if (fd != -1)
		close(fd);
	return ret;
}

int check_reset_event_log (char *file_name)
{
	int fd = -1;
	char *strTemp = " 0000-00-00\t00:00:00\t0x00\n";
	int header_len = strlen(reset_event_log_header);
	int tmpstr_len = strlen(strTemp);
	int size = 0;
	int rd_size = 0;
	int log_count = 0;
	int ret = ERR_FAIL;
	int res = 0;
	char *pBuf = NULL;
	off_t offset = 0;

	if ((fd = open (file_name, O_RDONLY, 0644)) == -1)
	{
		if (DebugCheckFunc(DEBUG_3TH_ALARM_LOG, DEBUG_2ND_TX_ENABLE))
			fw_dbgf(D_INFO, VT_RED "[ERR:%d] %s\n" VT_END, __LINE__, strerror(errno));
		goto exit;
	}

	size = get_file_size(fd);

	log_count = ((size - header_len) / tmpstr_len);

	if (DebugCheckFunc(DEBUG_3TH_ALARM_LOG, DEBUG_2ND_TX_ENABLE))
	{
		fw_dbgf(D_INFO, VT_CYAN "file size = %d\n" VT_END, size);
		fw_dbgf(D_INFO, VT_CYAN "header size = %d\n" VT_END, header_len);
		fw_dbgf(D_INFO, VT_CYAN "regualar string size = %d\n" VT_END, tmpstr_len);
		fw_dbgf(D_INFO, VT_CYAN "[COUNT] %d\n" VT_END, log_count);
	}

	if (log_count >= EVLOG_FILE_DATA_MAX)
	{
		offset = header_len + ((log_count - (EVLOG_FILE_DATA_MAX - 1)) * tmpstr_len);
		rd_size = (size - offset);

		pBuf = (char *)tk_calloc_checked( (size_t)rd_size, sizeof(char) );	//semgrep	pBuf = TK_ALLOC_SAFE( char, rd_size );

		if (pBuf == NULL)
		{
			if (DebugCheckFunc(DEBUG_3TH_ALARM_LOG, DEBUG_2ND_TX_ENABLE))
				fw_dbgf(D_INFO, VT_RED "[ERR:%d] %s\n" VT_END, __LINE__, strerror(errno));
			goto exit;
		}

		lseek(fd, offset, SEEK_SET);
		if ((res = read(fd, pBuf, rd_size)) == -1)
		{
			if (DebugCheckFunc(DEBUG_3TH_ALARM_LOG, DEBUG_2ND_TX_ENABLE))
				fw_dbgf(D_INFO, VT_RED "[ERR:%d] %s\n" VT_END, __LINE__, strerror(errno));
			goto exit;
		}
		else if (res != rd_size)
		{
			if (DebugCheckFunc(DEBUG_3TH_ALARM_LOG, DEBUG_2ND_TX_ENABLE))
				fw_dbgf(D_INFO, VT_RED "[ERR:%d] Size mismatch\n" VT_END, __LINE__);
			goto exit;
		}

		close(fd);
		fd = -1;

		make_reset_evnet_log_header(file_name);
		
		if ((fd = open(file_name, O_WRONLY | O_CREAT | O_APPEND, 0644)) == -1)
		{
			if (DebugCheckFunc(DEBUG_3TH_ALARM_LOG, DEBUG_2ND_TX_ENABLE))
				fw_dbgf(D_INFO, VT_RED "[ERR:%d] %s\n" VT_END, __LINE__, strerror(errno));
			goto exit;
		}

		if ((res = write(fd, pBuf, rd_size)) == -1)
		{
		}
		else if (res != rd_size)
		{
		}

		fsync(fd);
		close(fd);
		fd = -1;
	}

exit:
	if (pBuf != NULL)
		free(pBuf);

	if (fd != -1)
		close(fd);

	return ret;
}

void make_reset_event_log (void)
{
	int res = 0;
	char file_name[PATH_NAME_SIZE_MAX] = {0,};

	if (g_IRoSts->Systemdatetime.Year < 14)
	{
		if (DebugCheckFunc(DEBUG_3TH_ALARM_LOG, DEBUG_2ND_TX_ENABLE))
			fw_dbgf(D_INFO, VT_RED "[ERR] System time is too old\n" VT_END);
		return;
	}
		
	snprintf(file_name, PATH_NAME_SIZE_MAX, "%s/%s", LOG_PATH_NV_RST_EVENT, EVRST_LOG_FILE_NAME);

	if (DebugCheckFunc(DEBUG_3TH_ALARM_LOG, DEBUG_2ND_TX_ENABLE))
		fw_dbgf(D_INFO, "[FILE NAME] %s\n", file_name);

	if ((res = access(file_name, F_OK)) != 0)
	{
		make_reset_evnet_log_header(file_name);
	}
	
	check_reset_event_log(file_name);
	append_reset_event_log(file_name);

	if (DebugCheckFunc(DEBUG_3TH_ALARM_LOG, DEBUG_2ND_TX_ENABLE))
		fw_dbgf(D_INFO, VT_MAGENTA "[RESET CAUSE] %#04x\n" VT_END, g_SysSts->AlmSts.ResetCause);
}

int EvcmdLog_AppendData2File (ST_WRCSFrame *nPtr)
{
	int fd = -1;
	char file_name[PATH_NAME_SIZE_MAX] = {0,};
	char strTemp[FILE_NAME_SIZE_MAX] = {0,};
	int res = 0;
	int ret = ERR_FAIL;
	int wr_size = 0;

	snprintf(strTemp, FILE_NAME_SIZE_MAX, LOG_FILE_NAME_FORMAT,
			g_IRoSts->Systemdatetime.Year, g_IRoSts->Systemdatetime.Month,
			g_IRoSts->Systemdatetime.Day, g_IRoSts->Systemdatetime.Hour,
			g_IRoSts->Systemdatetime.Minute, g_IRoSts->Systemdatetime.Second);

	snprintf(file_name, PATH_NAME_SIZE_MAX, "%s/%s.%s", LOG_PATH_NV_CMD_EVENT, strTemp, EVCMD_LOG_FILE_EXTENSION);

	if (DebugCheckFunc(DEBUG_3TH_ALARM_LOG, DEBUG_2ND_TX_ENABLE))
		fw_dbgf(D_INFO, VT_GREEN "[FILE NAME] %s\n" VT_END, file_name);

	if ((fd = open(file_name, O_WRONLY | O_CREAT, 0644)) != -1)
	{
		//fw_dbgf(D_INFO, VT_YELLOW "open fd = %d\n" VT_END, fd);	//2014-08-29
		wr_size = ((nPtr->BodyLen[0] << 8) + nPtr->BodyLen[1]);
		wr_size += (4 + 1 + 1 + 2 + 1);		// STX[4] + TryNo[1] + CheckSum[1] + CRC[2] + Etx[1]

		if ((res = write(fd, nPtr, wr_size)) == -1)
		{
			if (DebugCheckFunc(DEBUG_3TH_ALARM_LOG, DEBUG_2ND_TX_ENABLE))
				fw_dbgf(D_INFO, VT_RED "[ERR:%d] %s\n" VT_END, __LINE__, strerror(errno));
			ret = ERR_FAIL;
		}
		else if (res != wr_size)
		{
			if (DebugCheckFunc(DEBUG_3TH_ALARM_LOG, DEBUG_2ND_TX_ENABLE))
				fw_dbgf(D_INFO, VT_RED "[ERR:%d] Size mismatch\n" VT_END, __LINE__);
			ret = ERR_FAIL;
		}
		else
		{
			//fw_dbgf(D_INFO, VT_YELLOW "close fd = %d\n" VT_END, fd);	//2014-08-29
			fsync(fd);
			close(fd);
			fd = -1;

			g_AlarmLogInfo->evcmd_file_cnt++;

			ret = ERR_SUCCESS;
		}
	}
	else
	{
		if (DebugCheckFunc(DEBUG_3TH_ALARM_LOG, DEBUG_2ND_TX_ENABLE))
			fw_dbgf(D_INFO, VT_RED "[ERR:%d] Open failure: %s\n" VT_END, __LINE__, strerror(errno));
		ret = ERR_FAIL;
	}

	if (fd != -1)
	{	//2014-08-29
		//fw_dbgf(D_INFO, VT_YELLOW "close fd = %d\n" VT_END, fd);	//2014-08-29
		close(fd);
	}	//2014-08-29

	return ret;
}

void make_command_event_log (ST_WRCSFrame *nPtr)
{
	if (g_IRoSts->Systemdatetime.Year < 14)
	{
		if (DebugCheckFunc(DEBUG_3TH_ALARM_LOG, DEBUG_2ND_TX_ENABLE))
			fw_dbgf(D_INFO, VT_RED "[ERR] System time is too old\n" VT_END);
		return;
	}

	Agent_Lock();
	EvcmdLog_AppendData2File(nPtr);
	if (DebugCheckFunc(DEBUG_3TH_ALARM_LOG, DEBUG_2ND_TX_ENABLE))
		fw_dbgf(D_INFO, VT_MAGENTA "[EVCMD COUNT] %d\n" VT_END, g_AlarmLogInfo->evcmd_file_cnt);

	if (g_AlarmLogInfo->evcmd_file_cnt > EVLOG_FILE_DATA_MAX)
	{
		char strTemp[PATH_NAME_SIZE_MAX] = {0,};
		char file_name[PATH_NAME_SIZE_MAX] = {0,};

		// Remove first file
		if (get_oldest_file_name(LOG_PATH_NV_CMD_EVENT, (char *)file_name) == ERR_SUCCESS)
		{
			snprintf(strTemp, PATH_NAME_SIZE_MAX, "%s/%s", LOG_PATH_NV_CMD_EVENT, file_name);
		}

		if (DebugCheckFunc(DEBUG_3TH_ALARM_LOG, DEBUG_2ND_TX_ENABLE))
			fw_dbgf(D_INFO, VT_YELLOW "First file [%s]\n" VT_END, strTemp);

		if (access(strTemp, F_OK) == 0)
		{
			if (DebugCheckFunc(DEBUG_3TH_ALARM_LOG, DEBUG_2ND_TX_ENABLE))
				fw_dbgf(D_INFO, VT_YELLOW "Exist!!\n" VT_END);

			if (remove(strTemp) == -1)
			{
				// error
			}
		}

		g_AlarmLogInfo->evcmd_file_cnt = EVLOG_FILE_DATA_MAX;
	}

	Agent_Unlock();
}

void clear_alarm_log (void)
{
	if (is_empty_dir(NULL, LOG_PATH_NV_ALRM) == 0)
	{
		sys_rm(LOG_PATH_NV_ALRM, NULL, 1);
	}
	g_AlarmLogInfo->file_cnt = 0;
	g_IRoSts->AlarmLogCount = g_AlarmLogInfo->file_cnt;
	g_AlarmLogInfo->save_started = FALSE;

//2014-08-28	g_AlarmLogInfo->index = 1;
//2014-08-28	g_AlarmLogInfo->data_cnt = 0;
	memset(g_AlarmStatusBackup, 0, sizeof(ST_IRO_AlmDataStr));	//2014-07-23
}

/////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////




////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////
// CW
////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////
void CwOnOffCtrl(void)
{
	INT8U FlagCheck = FALSE;
	INT8U Index = 0;

	for ( Index = 0; Index < CW_RVS_MAX; Index++)
	{
		if (g_SysSts->CwSts.CWOnOffFlag[Index]) FlagCheck = TRUE;		
	}

	if (FlagCheck)
	{
		//BroadCast Send
		//g_SysSts->CwSts.CWOffSendFlag = TRUE;
		ETHCommBroadcastCwOffTransmitData();
		//ALL Off
		CWAllOff();
		sys_sleep(500);

		for ( Index = 0; Index < CW_RVS_MAX; Index++)
		{
			if ((g_SysSts->CwSts.CWOnOffFlag[Index]) && (g_SysSts->CwSts.CWOnOffVal[Index] == ENABLE))
			{
				g_SysSts->CwSts.CWOnCnt[Index] = 0;

				switch(Index)
				{
					case CW_RVS_3G_S:
						memcpy((INT8U *)&g_PauCtrl[PAU_WLTE21_S_INX].Amp_TRxPath.Cw0PllFreq[0], (INT8U *)&g_IRoSts->CWFreq_3G_S[0], 4);
						g_PauCtrl[PAU_WLTE21_S_INX].Amp_TRxPath.Cw0OnOff = ENABLE;		
						
						g_PauCtrl[PAU_WLTE21_S_INX].Amp_TRxPath.Flag.Cw0PllFreq = SET;	
						g_PauCtrl[PAU_WLTE21_S_INX].Amp_TRxPath.Flag.Cw0OnOff = SET;	
//2014-04-22						g_IRoSts->CW0OnOff_3G = ENABLE;
					break;
					
					case CW_RVS_3G_M:
						memcpy((INT8U *)&g_PauCtrl[PAU_WLTE21_M_INX].Amp_TRxPath.Cw0PllFreq[0], (INT8U *)&g_IRoSts->CWFreq_3G_M[0], 4);
						g_PauCtrl[PAU_WLTE21_M_INX].Amp_TRxPath.Cw0OnOff = ENABLE;		
						
						g_PauCtrl[PAU_WLTE21_M_INX].Amp_TRxPath.Flag.Cw0PllFreq = SET;	
						g_PauCtrl[PAU_WLTE21_M_INX].Amp_TRxPath.Flag.Cw0OnOff = SET;	
//2014-04-22						g_IRoSts->CW1OnOff_3G = ENABLE;
					break;
					
					case CW_RVS_LTE21_S:
						memcpy((INT8U *)&g_PauCtrl[PAU_WLTE21_S_INX].Amp_TRxPath.Cw0PllFreq[0], (INT8U *)&g_IRoSts->CWFreq_Lte21_S[0], 4);
						g_PauCtrl[PAU_WLTE21_S_INX].Amp_TRxPath.Cw0OnOff = ENABLE;		
						
						g_PauCtrl[PAU_WLTE21_S_INX].Amp_TRxPath.Flag.Cw0PllFreq = SET;	
						g_PauCtrl[PAU_WLTE21_S_INX].Amp_TRxPath.Flag.Cw0OnOff = SET;	
//2014-04-22						g_IRoSts->CW0OnOff_Lte21_S = ENABLE;
					break;
					case CW_RVS_LTE21_M:
						memcpy((INT8U *)&g_PauCtrl[PAU_WLTE21_M_INX].Amp_TRxPath.Cw0PllFreq[0], (INT8U *)&g_IRoSts->CWFreq_Lte21_M[0], 4);
						g_PauCtrl[PAU_WLTE21_M_INX].Amp_TRxPath.Cw0OnOff = ENABLE;		
						
						g_PauCtrl[PAU_WLTE21_M_INX].Amp_TRxPath.Flag.Cw0PllFreq = SET;	
						g_PauCtrl[PAU_WLTE21_M_INX].Amp_TRxPath.Flag.Cw0OnOff = SET;	
//2014-04-22						g_IRoSts->CW0OnOff_Lte21_M = ENABLE;
					break;
					case CW_RVS_LTE26_20M_S:	//20M
						g_PauCtrl[PAU_LTE26_S_INX].Amp_TRxPath.Cw0OnOff = ENABLE;		
						g_PauCtrl[PAU_LTE26_S_INX].Amp_TRxPath.Flag.Cw0OnOff = SET;	
					break;
					case CW_RVS_LTE26_20M_M:	//20M
						g_PauCtrl[PAU_LTE26_M_INX].Amp_TRxPath.Cw0OnOff = ENABLE;		
						g_PauCtrl[PAU_LTE26_M_INX].Amp_TRxPath.Flag.Cw0OnOff = SET;	
					break;
					case CW_RVS_LTE26_10M_S:	//10M
						g_PauCtrl[PAU_LTE26_S_INX].Amp_TRxPath.Cw1OnOff = ENABLE;		
						g_PauCtrl[PAU_LTE26_S_INX].Amp_TRxPath.Flag.Cw1OnOff = SET;	
					break;
					case CW_RVS_LTE26_10M_M:	//10M
						g_PauCtrl[PAU_LTE26_M_INX].Amp_TRxPath.Cw1OnOff = ENABLE;		
						g_PauCtrl[PAU_LTE26_M_INX].Amp_TRxPath.Flag.Cw1OnOff = SET;	
					break;
					case CW_RVS_2G_S:	
						memcpy((INT8U *)&g_PauCtrl[PAU_2G_LTE08_S_INX].Amp_TRxPath.Cw0PllFreq[0], (INT8U *)&g_IRoSts->CWFreq_2G_S[0], 4);
						g_PauCtrl[PAU_2G_LTE08_S_INX].Amp_TRxPath.Cw0OnOff = ENABLE;
						
						g_PauCtrl[PAU_2G_LTE08_S_INX].Amp_TRxPath.Flag.Cw0PllFreq = SET;	
						g_PauCtrl[PAU_2G_LTE08_S_INX].Amp_TRxPath.Flag.Cw0OnOff = SET;	
					break;					
					case CW_RVS_LTE08_S:	
						memcpy((INT8U *)&g_PauCtrl[PAU_2G_LTE08_S_INX].Amp_TRxPath.Cw0PllFreq[0], (INT8U *)&g_IRoSts->CWFreq_Lte08_S[0], 4);
						g_PauCtrl[PAU_2G_LTE08_S_INX].Amp_TRxPath.Cw0OnOff = ENABLE;
						
						g_PauCtrl[PAU_2G_LTE08_S_INX].Amp_TRxPath.Flag.Cw0PllFreq = SET;	
						g_PauCtrl[PAU_2G_LTE08_S_INX].Amp_TRxPath.Flag.Cw0OnOff = SET;	
					break;

					case CW_RVS_2G_M:	
						memcpy((INT8U *)&g_PauCtrl[PAU_LTE08_M_INX].Amp_TRxPath.Cw0PllFreq[0], (INT8U *)&g_IRoSts->CWFreq_2G_M[0], 4);
						g_PauCtrl[PAU_LTE08_M_INX].Amp_TRxPath.Cw0OnOff = ENABLE;
						
						g_PauCtrl[PAU_LTE08_M_INX].Amp_TRxPath.Flag.Cw0PllFreq = SET;	
						g_PauCtrl[PAU_LTE08_M_INX].Amp_TRxPath.Flag.Cw0OnOff = SET;	
					break;						
					case CW_RVS_LTE08_M:	
						memcpy((INT8U *)&g_PauCtrl[PAU_LTE08_M_INX].Amp_TRxPath.Cw0PllFreq[0], (INT8U *)&g_IRoSts->CWFreq_Lte08_M[0], 4);
						g_PauCtrl[PAU_LTE08_M_INX].Amp_TRxPath.Cw0OnOff = ENABLE;		
						g_PauCtrl[PAU_LTE08_M_INX].Amp_TRxPath.Cw0OnOff = ENABLE;
					
						g_PauCtrl[PAU_LTE08_M_INX].Amp_TRxPath.Flag.Cw0PllFreq = SET;	
						g_PauCtrl[PAU_LTE08_M_INX].Amp_TRxPath.Flag.Cw0OnOff = SET;	
					break;
					case CW_RVS_LTE18_S:	
						g_PauCtrl[PAU_LTE18_S_INX].Amp_TRxPath.Cw0OnOff = ENABLE;		
						g_PauCtrl[PAU_LTE18_S_INX].Amp_TRxPath.Flag.Cw0OnOff = SET;	
					break;
					case CW_RVS_LTE18_M:	
						g_PauCtrl[PAU_LTE18_M_INX].Amp_TRxPath.Cw0OnOff = ENABLE;		
						g_PauCtrl[PAU_LTE18_M_INX].Amp_TRxPath.Flag.Cw0OnOff = SET;	
					break;
					//
				}
				
				g_SysSts->CwSts.CWOnOffChk[Index] = ENABLE;		//2017-02-21
				sys_sleep(500);
				break;
			}
		}

		memset((INT8U *)&g_SysSts->CwSts.CWOnOffFlag[0], 0x00, CW_RVS_MAX);				//Flag
		memset((INT8U *)&g_SysSts->CwSts.CWOnOffVal[0], DISABLE, CW_RVS_MAX);			//Data Disable
		//sys_sleep(500);
	}
}

void CwOn3MinCheck(void)
{
	ST_IROStsStr *Sts = g_IRoSts;
//	INT8U Ts2ReturnCnt = 13;
	INT8U TestPatternOnOffFlag = FALSE;
	INT8U AmpInx = 0;
	
	if( getcalctimer(g_SysSts->TimerSts.TimerCwOn3MinCheck) >= Time1Sec)
	{
		g_SysSts->TimerSts.TimerCwOn3MinCheck = get_tickcount();


		if (DebugCheckFunc(DEBUG_3TH_CW_ON_CHECK, DEBUG_2ND_TX_ENABLE)) 
		{
			fw_dbgf( D_COM_CK, VT_BLUE "Siso AMP CwOnOff[%d][%d][%d][%d][%d][%d][%d]\n" VT_END
																							, Sts->CWOnOff_3G_S
																					  		, Sts->CWOnOff_Lte21_S 
																					 		, Sts->CWOnOff_2G_S
																					 		, Sts->CWOnOff_Lte08_S 
																					 		, Sts->CWOnOff_Lte18_S 
																					 		, Sts->CWOnOff_Lte26_20M_S 	
																							, Sts->CWOnOff_Lte26_10M_S);
			fw_dbgf( D_COM_CK, VT_BLUE "Siso AMP CwOnCnt[%d][%d][%d][%d][%d][%d][%d]\n" VT_END
																							, g_SysSts->CwSts.CWOnCnt[CW_RVS_3G_S]
																					  		, g_SysSts->CwSts.CWOnCnt[CW_RVS_LTE21_S] 
																					 		, g_SysSts->CwSts.CWOnCnt[CW_RVS_2G_S]
																					 		, g_SysSts->CwSts.CWOnCnt[CW_RVS_LTE08_S]
																					 		, g_SysSts->CwSts.CWOnCnt[CW_RVS_LTE18_S]
																					 		, g_SysSts->CwSts.CWOnCnt[CW_RVS_LTE26_20M_S]	
																							, g_SysSts->CwSts.CWOnCnt[CW_RVS_LTE26_10M_S]);
			fw_dbgf( D_COM_CK, VT_BLUE "Mimo AMP CwOnOff[%d][%d][%d][%d][%d][%d][%d]\n" VT_END
																							, Sts->CWOnOff_2G_M
																							, Sts->CWOnOff_3G_M
																					  		, Sts->CWOnOff_Lte21_M 
																					 		, Sts->CWOnOff_Lte08_M 
																					 		, Sts->CWOnOff_Lte18_M 
																					 		, Sts->CWOnOff_Lte26_20M_M 	
																							, Sts->CWOnOff_Lte26_10M_M);
			fw_dbgf( D_COM_CK, VT_BLUE "Mimo AMP CwOnOff[%d][%d][%d][%d][%d][%d][%d]\n" VT_END
																					  		, g_SysSts->CwSts.CWOnCnt[CW_RVS_2G_M] 
																					  		, g_SysSts->CwSts.CWOnCnt[CW_RVS_3G_M] 
																					 		, g_SysSts->CwSts.CWOnCnt[CW_RVS_LTE21_M]
																					 		, g_SysSts->CwSts.CWOnCnt[CW_RVS_LTE08_M]
																					 		, g_SysSts->CwSts.CWOnCnt[CW_RVS_LTE18_M]
																					 		, g_SysSts->CwSts.CWOnCnt[CW_RVS_LTE26_20M_M]	
																							, g_SysSts->CwSts.CWOnCnt[CW_RVS_LTE26_10M_M]);																							
		}


		if(Sts->CWOnOff_3G_S == ENABLE)
		{
			if(++g_SysSts->CwSts.CWOnCnt[CW_RVS_3G_S] > (3L*60))
			{ 
				g_PauCtrl[PAU_WLTE21_S_INX].Amp_TRxPath.Cw0OnOff = DISABLE; 	 
				g_PauCtrl[PAU_WLTE21_S_INX].Amp_TRxPath.Flag.Cw0OnOff = SET;
				g_SysSts->CwSts.CWOnCnt[CW_RVS_3G_S] = 0;
				//g_AddOnRoSts->CW0OnOff_3G = DISABLE;
				g_SysSts->CwSts.CWOnOffChk[CW_RVS_3G_S] = DISABLE;		//2017-01-24
			}
		}
		else g_SysSts->CwSts.CWOnCnt[CW_RVS_3G_S] = 0;

		if(Sts->CWOnOff_3G_M == ENABLE)
		{
			if(++g_SysSts->CwSts.CWOnCnt[CW_RVS_3G_M] > (3L*60))
			{ 
				g_PauCtrl[PAU_WLTE21_M_INX].Amp_TRxPath.Cw0OnOff = DISABLE; 	 
				g_PauCtrl[PAU_WLTE21_M_INX].Amp_TRxPath.Flag.Cw0OnOff = SET;
				g_SysSts->CwSts.CWOnCnt[CW_RVS_3G_M] = 0;
				//g_AddOnRoSts->CW1OnOff_3G = DISABLE;
				g_SysSts->CwSts.CWOnOffChk[CW_RVS_3G_M] = DISABLE;		//2017-01-24
			}
		}
		else g_SysSts->CwSts.CWOnCnt[CW_RVS_3G_M] = 0;

		if(Sts->CWOnOff_Lte21_S == ENABLE)
		{
			if(++g_SysSts->CwSts.CWOnCnt[CW_RVS_LTE21_S] > (3L*60))
			{ 
				g_PauCtrl[PAU_WLTE21_S_INX].Amp_TRxPath.Cw0OnOff = DISABLE; 	 
				g_PauCtrl[PAU_WLTE21_S_INX].Amp_TRxPath.Flag.Cw0OnOff = SET;
				g_SysSts->CwSts.CWOnCnt[CW_RVS_LTE21_S] = 0;
				//g_AddOnRoSts->CW0OnOff_Lte21_S = DISABLE;
				g_SysSts->CwSts.CWOnOffChk[CW_RVS_LTE21_S] = DISABLE;		//2017-01-24
			}
		}
		else g_SysSts->CwSts.CWOnCnt[CW_RVS_LTE21_S] = 0;	

		if(Sts->CWOnOff_Lte21_M == ENABLE)
		{
			if(++g_SysSts->CwSts.CWOnCnt[CW_RVS_LTE21_M] > (3L*60))
			{ 
				g_PauCtrl[PAU_WLTE21_M_INX].Amp_TRxPath.Cw0OnOff = DISABLE; 	 
				g_PauCtrl[PAU_WLTE21_M_INX].Amp_TRxPath.Flag.Cw0OnOff = SET;
				g_SysSts->CwSts.CWOnCnt[CW_RVS_LTE21_M] = 0;
				//g_AddOnRoSts->CW0OnOff_Lte21_M = DISABLE;
				g_SysSts->CwSts.CWOnOffChk[CW_RVS_LTE21_M] = DISABLE;		//2017-01-24
			}
		}
		else g_SysSts->CwSts.CWOnCnt[CW_RVS_LTE21_M] = 0;

		//2016-05-24
		if(Sts->CWOnOff_Lte26_20M_S == ENABLE)		//20M
		{
			if(++g_SysSts->CwSts.CWOnCnt[CW_RVS_LTE26_20M_S] > (3L*60))
			{ 
				g_PauCtrl[PAU_LTE26_S_INX].Amp_TRxPath.Cw0OnOff = DISABLE; 	 
				g_PauCtrl[PAU_LTE26_S_INX].Amp_TRxPath.Flag.Cw0OnOff = SET;
				g_SysSts->CwSts.CWOnCnt[CW_RVS_LTE26_20M_S] = 0;
			}
		}
		else g_SysSts->CwSts.CWOnCnt[CW_RVS_LTE26_20M_S] = 0;	

		if(Sts->CWOnOff_Lte26_20M_M == ENABLE)		//20M
		{
			if(++g_SysSts->CwSts.CWOnCnt[CW_RVS_LTE26_20M_M] > (3L*60))
			{ 
				g_PauCtrl[PAU_LTE26_M_INX].Amp_TRxPath.Cw0OnOff = DISABLE; 	 
				g_PauCtrl[PAU_LTE26_M_INX].Amp_TRxPath.Flag.Cw0OnOff = SET;
				g_SysSts->CwSts.CWOnCnt[CW_RVS_LTE26_20M_M] = 0;
			}
		}
		else g_SysSts->CwSts.CWOnCnt[CW_RVS_LTE26_20M_M] = 0;
		//2016-05-24
		if(Sts->CWOnOff_Lte26_10M_S == ENABLE)		//10M
		{
			if(++g_SysSts->CwSts.CWOnCnt[CW_RVS_LTE26_10M_S] > (3L*60))
			{ 
				g_PauCtrl[PAU_LTE26_S_INX].Amp_TRxPath.Cw1OnOff = DISABLE; 	 
				g_PauCtrl[PAU_LTE26_S_INX].Amp_TRxPath.Flag.Cw1OnOff = SET;
				g_SysSts->CwSts.CWOnCnt[CW_RVS_LTE26_10M_S] = 0;
			}
		}
		else g_SysSts->CwSts.CWOnCnt[CW_RVS_LTE26_10M_S] = 0;	

		if(Sts->CWOnOff_Lte26_10M_M == ENABLE)		//10M
		{
			if(++g_SysSts->CwSts.CWOnCnt[CW_RVS_LTE26_10M_M] > (3L*60))
			{ 
				g_PauCtrl[PAU_LTE26_M_INX].Amp_TRxPath.Cw1OnOff = DISABLE; 	 
				g_PauCtrl[PAU_LTE26_M_INX].Amp_TRxPath.Flag.Cw1OnOff = SET;
				g_SysSts->CwSts.CWOnCnt[CW_RVS_LTE26_10M_M] = 0;
			}
		}
		else g_SysSts->CwSts.CWOnCnt[CW_RVS_LTE26_10M_M] = 0;

		if(Sts->CWOnOff_2G_S == ENABLE)
		{
			if(++g_SysSts->CwSts.CWOnCnt[CW_RVS_2G_S] > (3L*60))
			{ 
				g_PauCtrl[PAU_2G_LTE08_S_INX].Amp_TRxPath.Cw0OnOff = DISABLE; 	 
				g_PauCtrl[PAU_2G_LTE08_S_INX].Amp_TRxPath.Flag.Cw0OnOff = SET;
				g_SysSts->CwSts.CWOnCnt[CW_RVS_2G_S] = 0;
				//g_AddOnRoSts->CW0OnOff_2G_S = DISABLE;
				g_SysSts->CwSts.CWOnOffChk[CW_RVS_2G_S] = DISABLE;		//2017-01-24
			}
		}
		else g_SysSts->CwSts.CWOnCnt[CW_RVS_2G_S] = 0;

		if(Sts->CWOnOff_2G_M == ENABLE)
		{
			if(++g_SysSts->CwSts.CWOnCnt[CW_RVS_2G_M] > (3L*60))
			{ 
				g_PauCtrl[PAU_LTE08_M_INX].Amp_TRxPath.Cw0OnOff = DISABLE; 	 
				g_PauCtrl[PAU_LTE08_M_INX].Amp_TRxPath.Flag.Cw0OnOff = SET;
				g_SysSts->CwSts.CWOnCnt[CW_RVS_2G_M] = 0;
				//g_AddOnRoSts->CW0OnOff_2G_M = DISABLE;
				g_SysSts->CwSts.CWOnOffChk[CW_RVS_2G_M] = DISABLE;		//2017-01-24
			}
		}
		else g_SysSts->CwSts.CWOnCnt[CW_RVS_2G_M] = 0;
		
		if(Sts->CWOnOff_Lte08_S == ENABLE)
		{
			if(++g_SysSts->CwSts.CWOnCnt[CW_RVS_LTE08_S] > (3L*60))
			{ 
				g_PauCtrl[PAU_2G_LTE08_S_INX].Amp_TRxPath.Cw0OnOff = DISABLE; 	 
				g_PauCtrl[PAU_2G_LTE08_S_INX].Amp_TRxPath.Flag.Cw0OnOff = SET;
				g_SysSts->CwSts.CWOnCnt[CW_RVS_LTE08_S] = 0;
				//g_AddOnRoSts->CW0OnOff_Lte08_S = DISABLE;
				g_SysSts->CwSts.CWOnOffChk[CW_RVS_LTE08_S] = DISABLE;		//2017-01-24
			}
		}
		else g_SysSts->CwSts.CWOnCnt[CW_RVS_LTE08_S] = 0;	

		if(Sts->CWOnOff_Lte08_M == ENABLE)
		{
			if(++g_SysSts->CwSts.CWOnCnt[CW_RVS_LTE08_M] > (3L*60))
			{ 
				g_PauCtrl[PAU_LTE08_M_INX].Amp_TRxPath.Cw0OnOff = DISABLE; 	 
				g_PauCtrl[PAU_LTE08_M_INX].Amp_TRxPath.Flag.Cw0OnOff = SET;
				g_SysSts->CwSts.CWOnCnt[CW_RVS_LTE08_M] = 0;
				//g_AddOnRoSts->CW0OnOff_Lte08_M = DISABLE;
				g_SysSts->CwSts.CWOnOffChk[CW_RVS_LTE08_M] = DISABLE;		//2017-01-24
			}
		}
		else g_SysSts->CwSts.CWOnCnt[CW_RVS_LTE08_M] = 0;
		
		if(Sts->CWOnOff_Lte18_S == ENABLE)
		{
			if(++g_SysSts->CwSts.CWOnCnt[CW_RVS_LTE18_S] > (3L*60))
			{ 
				g_PauCtrl[PAU_LTE18_S_INX].Amp_TRxPath.Cw0OnOff = DISABLE; 	 
				g_PauCtrl[PAU_LTE18_S_INX].Amp_TRxPath.Flag.Cw0OnOff = SET;
				g_SysSts->CwSts.CWOnCnt[CW_RVS_LTE18_S] = 0;
				//g_AddOnRoSts->CW0OnOff_Lte18_S = DISABLE;
			}
		}
		else g_SysSts->CwSts.CWOnCnt[CW_RVS_LTE18_S] = 0;	

		if(Sts->CWOnOff_Lte18_M == ENABLE)
		{
			if(++g_SysSts->CwSts.CWOnCnt[CW_RVS_LTE18_M] > (3L*60))
			{ 
				g_PauCtrl[PAU_LTE18_M_INX].Amp_TRxPath.Cw0OnOff = DISABLE; 	 
				g_PauCtrl[PAU_LTE18_M_INX].Amp_TRxPath.Flag.Cw0OnOff = SET;
				g_SysSts->CwSts.CWOnCnt[CW_RVS_LTE18_M] = 0;
				//g_AddOnRoSts->CW0OnOff_Lte18_M = DISABLE;
			}
		}
		else g_SysSts->CwSts.CWOnCnt[CW_RVS_LTE18_M] = 0;


		//TestPattern
		for ( AmpInx = PAU_WLTE21_S_INX; AmpInx <= PAU_LTE26_S_INX; AmpInx++)
		{
			if (g_IRoSts->TestPatternOnOff[AmpInx] == ENABLE) TestPatternOnOffFlag = TRUE;
		}

		if (GetiRoRcuType() == __MiBOS_IRO_MIMO) 
		{
			for ( AmpInx = PAU_WLTE21_M_INX; AmpInx < PAU_MAX; AmpInx++)
			{
				if (g_IRoSts->TestPatternOnOff[AmpInx] == ENABLE) TestPatternOnOffFlag = TRUE;
			}				
		}
		
		if(TestPatternOnOffFlag == TRUE)
		{
			if(++g_SysSts->OduSts.TestPatternOnOffCnt > (5L*60))
			{ 
				if (GetiRoRcuType() == __MiBOS_IRO_MIMO)
				{
					memset((INT8U *)&g_OduCtrl[DTU_MIMO].TestPatternOnOff[4], DISABLE, 4);
					g_OduCtrl[DTU_MIMO].Flag.TestPatternOnOff = SET;
				}
				memset((INT8U *)&g_OduCtrl[DTU_SISO].TestPatternOnOff[0], DISABLE, 4);
				g_OduCtrl[DTU_SISO].Flag.TestPatternOnOff = SET;
			
				g_SysSts->OduSts.TestPatternOnOffCnt = 0;
			}
		}
		else g_SysSts->OduSts.TestPatternOnOffCnt = 0;


		
#ifdef NEVER
		if ((Sts->TS2ReturnOnOff[DTU_SISO][0] == ENABLE) || (Sts->TS2ReturnOnOff[DTU_MIMO][0] == ENABLE))
		{
			if (g_SysSts->BroadSts.TopNodeVersionRecvFlag == TRUE)		//2015-04-06
			{
				Ts2ReturnCnt = 90;					//
			}
			else
			{
				Ts2ReturnCnt = 13;
			}
		
			if(++g_SysSts->OduSts.TS2ReturnOnOffCnt > Ts2ReturnCnt)	//2015-04-06	(3L*60))
			{
				g_OduCtrl[DTU_SISO].TS2ReturnOnOff[0] = DISABLE;	 
				g_OduCtrl[DTU_SISO].TS2ReturnOnOff[1] = 0x00;
				g_OduCtrl[DTU_SISO].TS2ReturnOnOff[2] = 0x00;
				g_OduCtrl[DTU_MIMO].TS2ReturnOnOff[0] = DISABLE;	 
				g_OduCtrl[DTU_MIMO].TS2ReturnOnOff[1] = 0x00;
				g_OduCtrl[DTU_MIMO].TS2ReturnOnOff[2] = 0x00;
				g_OduCtrl[DTU_SISO].Flag.TS2ReturnOnOff = SET;
				g_OduCtrl[DTU_MIMO].Flag.TS2ReturnOnOff = SET;
				g_SysSts->OduSts.TS2ReturnOnOffCnt = 0;
			}
		}
		else g_SysSts->OduSts.TS2ReturnOnOffCnt = 0;
#endif /* NEVER */
	}
}

void CWAllOff(void)
{
	INT8U CwInx = 0;
	//ALL Off
	//Siso
	g_PauCtrl[PAU_WLTE21_S_INX].Amp_TRxPath.Cw0OnOff 	= DISABLE;		
	g_PauCtrl[PAU_2G_LTE08_S_INX].Amp_TRxPath.Cw0OnOff 	= DISABLE;		
	g_PauCtrl[PAU_LTE18_S_INX].Amp_TRxPath.Cw0OnOff 	= DISABLE;		
	g_PauCtrl[PAU_LTE26_S_INX].Amp_TRxPath.Cw0OnOff 	= DISABLE;		
	g_PauCtrl[PAU_LTE26_S_INX].Amp_TRxPath.Cw1OnOff 	= DISABLE;		
	//Mimo
	g_PauCtrl[PAU_WLTE21_M_INX].Amp_TRxPath.Cw0OnOff 	= DISABLE;		
	g_PauCtrl[PAU_LTE08_M_INX].Amp_TRxPath.Cw0OnOff 	= DISABLE;		
	g_PauCtrl[PAU_LTE18_M_INX].Amp_TRxPath.Cw0OnOff 	= DISABLE;		
	g_PauCtrl[PAU_LTE26_M_INX].Amp_TRxPath.Cw0OnOff 	= DISABLE;		
	g_PauCtrl[PAU_LTE26_M_INX].Amp_TRxPath.Cw1OnOff 	= DISABLE;		

	//Siso Flag
	g_PauCtrl[PAU_WLTE21_S_INX].Amp_TRxPath.Flag.Cw0OnOff 	= AmpUseFlagReturnFunc(PAU_WLTE21_S_INX);		
	g_PauCtrl[PAU_2G_LTE08_S_INX].Amp_TRxPath.Flag.Cw0OnOff = AmpUseFlagReturnFunc(PAU_2G_LTE08_S_INX);
	g_PauCtrl[PAU_LTE18_S_INX].Amp_TRxPath.Flag.Cw0OnOff 	= AmpUseFlagReturnFunc(PAU_LTE18_S_INX);		
	g_PauCtrl[PAU_LTE26_S_INX].Amp_TRxPath.Flag.Cw0OnOff 	= AmpUseFlagReturnFunc(PAU_LTE26_S_INX);	
	g_PauCtrl[PAU_LTE26_S_INX].Amp_TRxPath.Flag.Cw1OnOff 	= AmpUseFlagReturnFunc(PAU_LTE26_S_INX);		
	//Mimo Flag
	g_PauCtrl[PAU_WLTE21_M_INX].Amp_TRxPath.Flag.Cw0OnOff 	= AmpUseFlagReturnFunc(PAU_WLTE21_M_INX);		
	g_PauCtrl[PAU_LTE08_M_INX].Amp_TRxPath.Flag.Cw0OnOff 	= AmpUseFlagReturnFunc(PAU_LTE08_M_INX);
	g_PauCtrl[PAU_LTE18_M_INX].Amp_TRxPath.Flag.Cw0OnOff 	= AmpUseFlagReturnFunc(PAU_LTE18_M_INX);		
	g_PauCtrl[PAU_LTE26_M_INX].Amp_TRxPath.Flag.Cw0OnOff 	= AmpUseFlagReturnFunc(PAU_LTE26_M_INX);	
	g_PauCtrl[PAU_LTE26_M_INX].Amp_TRxPath.Flag.Cw1OnOff 	= AmpUseFlagReturnFunc(PAU_LTE26_M_INX);		

	for ( CwInx = 0; CwInx < CW_RVS_MAX; CwInx++)		//2017-02-21
	{
		g_SysSts->CwSts.CWOnOffChk[CwInx] = DISABLE;
	}

	 //2016-05-24
	if (DebugCheckFunc(DEBUG_3TH_RVS_SELF_TEST, DEBUG_2ND_TX_ENABLE)) 
	{
		fw_dbgf( D_COM_CK, VT_BLUE "Siso AMP Ctrl Val CwOnOff[%d][%d][%d][%d][%d][%d], Flag[%d][%d][%d][%d][%d][%d]\n" VT_END
																										, g_PauCtrl[PAU_WLTE21_S_INX].Amp_TRxPath.Cw0OnOff 
																								  		, g_PauCtrl[PAU_2G_LTE08_S_INX].Amp_TRxPath.Cw0OnOff
																								 		, g_PauCtrl[PAU_LTE18_S_INX].Amp_TRxPath.Cw0OnOff 
																								 		, g_PauCtrl[PAU_LTE26_S_INX].Amp_TRxPath.Cw0OnOff 
																								 		, g_PauCtrl[PAU_LTE26_S_INX].Amp_TRxPath.Cw1OnOff 
																								 		, g_PauCtrl[PAU_WLTE21_S_INX].Amp_TRxPath.Flag.Cw0OnOff 	
																										, g_PauCtrl[PAU_2G_LTE08_S_INX].Amp_TRxPath.Flag.Cw0OnOff	
																										, g_PauCtrl[PAU_LTE18_S_INX].Amp_TRxPath.Flag.Cw0OnOff 	
																										, g_PauCtrl[PAU_LTE26_S_INX].Amp_TRxPath.Flag.Cw0OnOff 			
																										, g_PauCtrl[PAU_LTE26_S_INX].Amp_TRxPath.Flag.Cw1OnOff);
		fw_dbgf( D_COM_CK, VT_BLUE "Mimo AMP Ctrl Val CwOnOff[%d][%d][%d][%d][%d][%d], Flag[%d][%d][%d][%d][%d][%d]\n" VT_END
																										, g_PauCtrl[PAU_WLTE21_M_INX].Amp_TRxPath.Cw0OnOff
																								  		, g_PauCtrl[PAU_LTE08_M_INX].Amp_TRxPath.Cw0OnOff 
																								 		, g_PauCtrl[PAU_LTE18_M_INX].Amp_TRxPath.Cw0OnOff 
																								 		, g_PauCtrl[PAU_LTE26_M_INX].Amp_TRxPath.Cw0OnOff 
																								 		, g_PauCtrl[PAU_LTE26_M_INX].Amp_TRxPath.Cw1OnOff 
																								 		, g_PauCtrl[PAU_WLTE21_M_INX].Amp_TRxPath.Flag.Cw0OnOff 	
																										, g_PauCtrl[PAU_LTE08_M_INX].Amp_TRxPath.Flag.Cw0OnOff	
																										, g_PauCtrl[PAU_LTE18_M_INX].Amp_TRxPath.Flag.Cw0OnOff 	
																										, g_PauCtrl[PAU_LTE26_M_INX].Amp_TRxPath.Flag.Cw0OnOff 			
																										, g_PauCtrl[PAU_LTE26_M_INX].Amp_TRxPath.Flag.Cw1OnOff) ;
	}
	
}

void CWAllOn(INT8U AnotherPath_Use,INT8U Band2_6G_20M_Use)		//2016-06-22	RvsSelfTest
{
	//ALL ON

	if (AnotherPath_Use == _USE)
	{
		//Siso
		if (g_IRoSts->Lte21SisoUse == _USE)	//2017-01-24 TNL
		{
			memcpy((INT8U *)&g_PauCtrl[PAU_WLTE21_S_INX].Amp_TRxPath.Cw0PllFreq[0], (INT8U *)&g_IRoSts->CWFreq_Lte21_S[0], 4);
			g_PauCtrl[PAU_WLTE21_S_INX].Amp_TRxPath.Cw0OnOff = ENABLE;	

			g_PauCtrl[PAU_WLTE21_S_INX].Amp_TRxPath.Flag.Cw0PllFreq = SET;		//2016-01-24 tnl	AmpUseFlagReturnFunc(PAU_WLTE21_S_INX);		
			g_PauCtrl[PAU_WLTE21_S_INX].Amp_TRxPath.Flag.Cw0OnOff = SET;		//2016-01-24 tnl	AmpUseFlagReturnFunc(PAU_WLTE21_S_INX);		

			g_SysSts->CwSts.CWOnOffChk[CW_RVS_LTE21_S] = ENABLE;		//2017-01-24
			g_SysSts->CwSts.CWOnOffChk[CW_RVS_3G_S] = DISABLE;		//2017-01-24
		}
		else if (g_IRoSts->WcdmaUse == _USE)	//2017-01-24 TNL
		{
			memcpy((INT8U *)&g_PauCtrl[PAU_WLTE21_S_INX].Amp_TRxPath.Cw0PllFreq[0], (INT8U *)&g_IRoSts->CWFreq_3G_S[0], 4);
			g_PauCtrl[PAU_WLTE21_S_INX].Amp_TRxPath.Cw0OnOff = ENABLE;	

			g_PauCtrl[PAU_WLTE21_S_INX].Amp_TRxPath.Flag.Cw0PllFreq = SET;		//2016-01-24 tnl	AmpUseFlagReturnFunc(PAU_WLTE21_S_INX);		
			g_PauCtrl[PAU_WLTE21_S_INX].Amp_TRxPath.Flag.Cw0OnOff = SET;		//2016-01-24 tnl	AmpUseFlagReturnFunc(PAU_WLTE21_S_INX);		

			g_SysSts->CwSts.CWOnOffChk[CW_RVS_LTE21_S] = DISABLE;		//2017-01-24
			g_SysSts->CwSts.CWOnOffChk[CW_RVS_3G_S] = ENABLE;		//2017-01-24
		}

		if (g_IRoSts->Lte08SisoUse == _USE)	//2017-01-24 TNL
		{
			memcpy((INT8U *)&g_PauCtrl[PAU_2G_LTE08_S_INX].Amp_TRxPath.Cw0PllFreq[0], (INT8U *)&g_IRoSts->CWFreq_Lte08_S[0], 4);
			g_PauCtrl[PAU_2G_LTE08_S_INX].Amp_TRxPath.Cw0OnOff = ENABLE;	
			g_PauCtrl[PAU_2G_LTE08_S_INX].Amp_TRxPath.Flag.Cw0PllFreq = SET;		//2016-01-24 tnl	AmpUseFlagReturnFunc(PAU_2G_LTE08_S_INX);		
			g_PauCtrl[PAU_2G_LTE08_S_INX].Amp_TRxPath.Flag.Cw0OnOff = SET;		//2016-01-24 tnl	AmpUseFlagReturnFunc(PAU_2G_LTE08_S_INX);				

			g_SysSts->CwSts.CWOnOffChk[CW_RVS_LTE08_S] = ENABLE;		//2017-01-24
			g_SysSts->CwSts.CWOnOffChk[CW_RVS_2G_S] = DISABLE;		//2017-01-24
		}
		else if (g_IRoSts->CdmaUse == _USE)	//2017-01-24 TNL
		{
			memcpy((INT8U *)&g_PauCtrl[PAU_2G_LTE08_S_INX].Amp_TRxPath.Cw0PllFreq[0], (INT8U *)&g_IRoSts->CWFreq_2G_S[0], 4);
			g_PauCtrl[PAU_2G_LTE08_S_INX].Amp_TRxPath.Cw0OnOff = ENABLE;	
			g_PauCtrl[PAU_2G_LTE08_S_INX].Amp_TRxPath.Flag.Cw0PllFreq = SET;		//2016-01-24 tnl	AmpUseFlagReturnFunc(PAU_2G_LTE08_S_INX);		
			g_PauCtrl[PAU_2G_LTE08_S_INX].Amp_TRxPath.Flag.Cw0OnOff = SET;		//2016-01-24 tnl	AmpUseFlagReturnFunc(PAU_2G_LTE08_S_INX);				

			g_SysSts->CwSts.CWOnOffChk[CW_RVS_LTE08_S] = DISABLE;		//2017-01-24
			g_SysSts->CwSts.CWOnOffChk[CW_RVS_2G_S] = ENABLE;		//2017-01-24
		}
		else
		{
			g_SysSts->CwSts.CWOnOffChk[CW_RVS_LTE08_S] = DISABLE;		//2017-01-24
			g_SysSts->CwSts.CWOnOffChk[CW_RVS_2G_S] = DISABLE;		//2017-01-24
		}

		g_PauCtrl[PAU_LTE18_S_INX].Amp_TRxPath.Cw0OnOff = ENABLE;	
		g_PauCtrl[PAU_LTE18_S_INX].Amp_TRxPath.Flag.Cw0OnOff = AmpUseFlagReturnFunc(PAU_LTE18_S_INX);	

		//Mimo
		if (GetiRoRcuType() == __MiBOS_IRO_MIMO)
		{
			memcpy((INT8U *)&g_PauCtrl[PAU_WLTE21_M_INX].Amp_TRxPath.Cw0PllFreq[0], (INT8U *)&g_IRoSts->CWFreq_Lte21_M[0], 4);
			g_PauCtrl[PAU_WLTE21_M_INX].Amp_TRxPath.Cw0OnOff = ENABLE;	
			g_PauCtrl[PAU_WLTE21_M_INX].Amp_TRxPath.Flag.Cw0PllFreq = AmpUseFlagReturnFunc(PAU_WLTE21_M_INX);		
			g_PauCtrl[PAU_WLTE21_M_INX].Amp_TRxPath.Flag.Cw0OnOff = AmpUseFlagReturnFunc(PAU_WLTE21_M_INX);

			if (AmpUseFlagReturnFunc(PAU_WLTE21_M_INX) == _USE) g_SysSts->CwSts.CWOnOffChk[CW_RVS_LTE21_M] = ENABLE;		//2017-01-24
			else 												g_SysSts->CwSts.CWOnOffChk[CW_RVS_LTE21_M] = DISABLE;		//2017-01-24

			memcpy((INT8U *)&g_PauCtrl[PAU_LTE08_M_INX].Amp_TRxPath.Cw0PllFreq[0], (INT8U *)&g_IRoSts->CWFreq_Lte08_M[0], 4);
			g_PauCtrl[PAU_LTE08_M_INX].Amp_TRxPath.Cw0OnOff = ENABLE;		
			g_PauCtrl[PAU_LTE08_M_INX].Amp_TRxPath.Flag.Cw0PllFreq = AmpUseFlagReturnFunc(PAU_LTE08_M_INX);		
			g_PauCtrl[PAU_LTE08_M_INX].Amp_TRxPath.Flag.Cw0OnOff = AmpUseFlagReturnFunc(PAU_LTE08_M_INX);		
			
			if (AmpUseFlagReturnFunc(PAU_LTE08_M_INX) == _USE) g_SysSts->CwSts.CWOnOffChk[CW_RVS_LTE08_M] = ENABLE;		//2017-01-24
			else 												g_SysSts->CwSts.CWOnOffChk[CW_RVS_LTE08_M] = DISABLE;		//2017-01-24

			g_PauCtrl[PAU_LTE18_M_INX].Amp_TRxPath.Cw0OnOff = ENABLE;	
			g_PauCtrl[PAU_LTE18_M_INX].Amp_TRxPath.Flag.Cw0OnOff = AmpUseFlagReturnFunc(PAU_LTE18_M_INX);
		}

	}

	if (Band2_6G_20M_Use == _USE)
	{
		g_PauCtrl[PAU_LTE26_S_INX].Amp_TRxPath.Cw0OnOff = ENABLE;	//20M	
		g_PauCtrl[PAU_LTE26_S_INX].Amp_TRxPath.Flag.Cw0OnOff = AmpUseFlagReturnFunc(PAU_LTE26_S_INX);	//20M	

		g_PauCtrl[PAU_LTE26_M_INX].Amp_TRxPath.Cw0OnOff = ENABLE; 	//20M		
		g_PauCtrl[PAU_LTE26_M_INX].Amp_TRxPath.Flag.Cw0OnOff = AmpUseFlagReturnFunc(PAU_LTE26_M_INX); 	//20M		
	}
	else
	{
		g_PauCtrl[PAU_LTE26_S_INX].Amp_TRxPath.Cw1OnOff = ENABLE;	//10M
		g_PauCtrl[PAU_LTE26_S_INX].Amp_TRxPath.Flag.Cw1OnOff = AmpUseFlagReturnFunc(PAU_LTE26_S_INX);	//10M

		g_PauCtrl[PAU_LTE26_M_INX].Amp_TRxPath.Cw1OnOff = ENABLE; 	//10M
		g_PauCtrl[PAU_LTE26_M_INX].Amp_TRxPath.Flag.Cw1OnOff = AmpUseFlagReturnFunc(PAU_LTE26_M_INX); 	//10M
	}

	//2016-05-24	
	if (DebugCheckFunc(DEBUG_3TH_RVS_SELF_TEST, DEBUG_2ND_TX_ENABLE)) 
	{
		fw_dbgf( D_COM_CK, VT_BLUE "AMP Ctrl Val CwOnOff SISO [%d][%d][%d][%d][%d], Flag[%d][%d][%d][%d][%d]\n" VT_END
																									    , g_PauCtrl[PAU_WLTE21_S_INX].Amp_TRxPath.Cw0OnOff
																								 		, g_PauCtrl[PAU_2G_LTE08_S_INX].Amp_TRxPath.Cw0OnOff
																								 		, g_PauCtrl[PAU_LTE18_S_INX].Amp_TRxPath.Cw0OnOff
																								 		, g_PauCtrl[PAU_LTE26_S_INX].Amp_TRxPath.Cw0OnOff
																									 	, g_PauCtrl[PAU_LTE26_S_INX].Amp_TRxPath.Cw1OnOff
																										, g_PauCtrl[PAU_WLTE21_S_INX].Amp_TRxPath.Flag.Cw0OnOff		
																										, g_PauCtrl[PAU_2G_LTE08_S_INX].Amp_TRxPath.Flag.Cw0OnOff
																										, g_PauCtrl[PAU_LTE18_S_INX].Amp_TRxPath.Flag.Cw0OnOff		
																										, g_PauCtrl[PAU_LTE26_S_INX].Amp_TRxPath.Flag.Cw0OnOff		
																										, g_PauCtrl[PAU_LTE26_S_INX].Amp_TRxPath.Flag.Cw1OnOff);

		fw_dbgf( D_COM_CK, VT_BLUE "AMP Ctrl Val CwOnOff MIMO [%d][%d][%d][%d][%d], Flag[%d][%d][%d][%d][%d]\n" VT_END
																									    , g_PauCtrl[PAU_WLTE21_M_INX].Amp_TRxPath.Cw0OnOff
																								 		, g_PauCtrl[PAU_LTE08_M_INX].Amp_TRxPath.Cw0OnOff
																								 		, g_PauCtrl[PAU_LTE18_M_INX].Amp_TRxPath.Cw0OnOff
																								 		, g_PauCtrl[PAU_LTE26_M_INX].Amp_TRxPath.Cw0OnOff
																									 	, g_PauCtrl[PAU_LTE26_M_INX].Amp_TRxPath.Cw1OnOff
																										, g_PauCtrl[PAU_WLTE21_M_INX].Amp_TRxPath.Flag.Cw0OnOff		
																										, g_PauCtrl[PAU_LTE08_M_INX].Amp_TRxPath.Flag.Cw0OnOff
																										, g_PauCtrl[PAU_LTE18_M_INX].Amp_TRxPath.Flag.Cw0OnOff		
																										, g_PauCtrl[PAU_LTE26_M_INX].Amp_TRxPath.Flag.Cw0OnOff		
																										, g_PauCtrl[PAU_LTE26_M_INX].Amp_TRxPath.Flag.Cw1OnOff);

																				  
		fw_dbgf( D_COM_CK, VT_BLUE "AMP Ctrl Val CW 2.1Freq SISO [0x%x][0x%x][0x%x][0x%x], Flag[%d]\n" VT_END
																						, g_PauCtrl[PAU_WLTE21_S_INX].Amp_TRxPath.Cw0PllFreq[0]
																				  		, g_PauCtrl[PAU_WLTE21_S_INX].Amp_TRxPath.Cw0PllFreq[1]
																				 		, g_PauCtrl[PAU_WLTE21_S_INX].Amp_TRxPath.Cw0PllFreq[2]
																				 		, g_PauCtrl[PAU_WLTE21_S_INX].Amp_TRxPath.Cw0PllFreq[3]
																						, g_PauCtrl[PAU_WLTE21_S_INX].Amp_TRxPath.Flag.Cw0PllFreq);
																						
		fw_dbgf( D_COM_CK, VT_BLUE "AMP Ctrl Val CW 2.1Freq MIMO [0x%x][0x%x][0x%x][0x%x], Flag[%d]\n" VT_END
																						, g_PauCtrl[PAU_WLTE21_M_INX].Amp_TRxPath.Cw0PllFreq[0]
																				  		, g_PauCtrl[PAU_WLTE21_M_INX].Amp_TRxPath.Cw0PllFreq[1]
																				 		, g_PauCtrl[PAU_WLTE21_M_INX].Amp_TRxPath.Cw0PllFreq[2]
																				 		, g_PauCtrl[PAU_WLTE21_M_INX].Amp_TRxPath.Cw0PllFreq[3]
																						, g_PauCtrl[PAU_WLTE21_M_INX].Amp_TRxPath.Flag.Cw0PllFreq);
																			  
	}
	//
	sys_sleep(500);
	//g_IRoSts->CW0OnOff_Lte21_S = ENABLE;
	//g_IRoSts->CW0OnOff_Lte21_M = ENABLE;
	
}

void ETHCommBroadcastCwOffTransmitData(void)
{
	//SUB_ID, 0xFF, 0xFF, 0xFF
	INT8U CwSendData[100];
	INT8U DataCnt = 0;
	ST_ProtocolPtr * WRCSBypassSend = NULL;

	if ( NULL == ( WRCSBypassSend = TK_ALLOC( ST_ProtocolPtr, 1) ) )
	{
		fw_dbg( D_INFO, "WRCSBypassSend not memalloc \n");
		return;
	}
	
	CwSendData[DataCnt++] = HIBYTE(Aid_CWOnOff_3G_S);
	CwSendData[DataCnt++] = LOBYTE(Aid_CWOnOff_3G_S);
	CwSendData[DataCnt++] = 0x01;	//Length
	CwSendData[DataCnt++] = DISABLE;

	CwSendData[DataCnt++] = HIBYTE(Aid_CW0OnOff_WiBro0);
	CwSendData[DataCnt++] = LOBYTE(Aid_CW0OnOff_WiBro0);
	CwSendData[DataCnt++] = 0x01;	//Length
	CwSendData[DataCnt++] = DISABLE;
	
	CwSendData[DataCnt++] = HIBYTE(Aid_CWOnOff_2G_S);
	CwSendData[DataCnt++] = LOBYTE(Aid_CWOnOff_2G_S);
	CwSendData[DataCnt++] = 0x01;	//Length
	CwSendData[DataCnt++] = DISABLE;
	
	CwSendData[DataCnt++] = HIBYTE(Aid_CWOnOff_Lte08_S);
	CwSendData[DataCnt++] = LOBYTE(Aid_CWOnOff_Lte08_S);
	CwSendData[DataCnt++] = 0x01;	//Length
	CwSendData[DataCnt++] = DISABLE;

	CwSendData[DataCnt++] = HIBYTE(Aid_CWOnOff_Lte18_S);
	CwSendData[DataCnt++] = LOBYTE(Aid_CWOnOff_Lte18_S);
	CwSendData[DataCnt++] = 0x01;	//Length
	CwSendData[DataCnt++] = DISABLE;

	CwSendData[DataCnt++] = HIBYTE(Aid_CWOnOff_Lte08_M);
	CwSendData[DataCnt++] = LOBYTE(Aid_CWOnOff_Lte08_M);
	CwSendData[DataCnt++] = 0x01;	//Length
	CwSendData[DataCnt++] = DISABLE;

	CwSendData[DataCnt++] = HIBYTE(Aid_CWOnOff_Lte18_M);
	CwSendData[DataCnt++] = LOBYTE(Aid_CWOnOff_Lte18_M);
	CwSendData[DataCnt++] = 0x01;	//Length
	CwSendData[DataCnt++] = DISABLE;

	CwSendData[DataCnt++] = HIBYTE(Aid_CWOnOff_3G_M);
	CwSendData[DataCnt++] = LOBYTE(Aid_CWOnOff_3G_M);
	CwSendData[DataCnt++] = 0x01;	//Length
	CwSendData[DataCnt++] = DISABLE;

	CwSendData[DataCnt++] = HIBYTE(Aid_CWOnOff_Lte21_S);
	CwSendData[DataCnt++] = LOBYTE(Aid_CWOnOff_Lte21_S);
	CwSendData[DataCnt++] = 0x01;	//Length
	CwSendData[DataCnt++] = DISABLE;
	
	CwSendData[DataCnt++] = HIBYTE(Aid_CWOnOff_Lte21_M);
	CwSendData[DataCnt++] = LOBYTE(Aid_CWOnOff_Lte21_M);
	CwSendData[DataCnt++] = 0x01;	//Length
	CwSendData[DataCnt++] = DISABLE;

	CwSendData[DataCnt++] = HIBYTE(Aid_CWOnOff_Lte26_20M_S);
	CwSendData[DataCnt++] = LOBYTE(Aid_CWOnOff_Lte26_20M_S);
	CwSendData[DataCnt++] = 0x01;	//Length
	CwSendData[DataCnt++] = DISABLE;
	
	CwSendData[DataCnt++] = HIBYTE(Aid_CWOnOff_Lte26_20M_M);
	CwSendData[DataCnt++] = LOBYTE(Aid_CWOnOff_Lte26_20M_M);
	CwSendData[DataCnt++] = 0x01;	//Length
	CwSendData[DataCnt++] = DISABLE;

	//2016-05-24
	CwSendData[DataCnt++] = HIBYTE(Aid_CWOnOff_Lte26_10M_S);
	CwSendData[DataCnt++] = LOBYTE(Aid_CWOnOff_Lte26_10M_S);
	CwSendData[DataCnt++] = 0x01;	//Length
	CwSendData[DataCnt++] = DISABLE;
	
	CwSendData[DataCnt++] = HIBYTE(Aid_CWOnOff_Lte26_10M_M);
	CwSendData[DataCnt++] = LOBYTE(Aid_CWOnOff_Lte26_10M_M);
	CwSendData[DataCnt++] = 0x01;	//Length
	CwSendData[DataCnt++] = DISABLE;
	
#if 0
	GenBodyFrame(g_SysSts->SysSubID.Data[0], g_SysSts->SysSubID.Data[1], g_SysSts->SysSubID.Data[2], CwSendData, DataCnt, BROADCAST_CTRL_CMD, WRCSBypassSend, 0, NP_BORADCAST);
	g_AddOnRcu[0].WRCSSend.debug_st = ON;

	fw_dbgf( D_INFO, VT_BLUE "DataCnt[%d]\n" VT_END, DataCnt);
	g_AddOnRcu[0].addr = 0xFFFFFFFF;
	WRCS_ProDataAckTx(&g_AddOnRcu[0]);
	g_AddOnRcu[0].WRCSSend.debug_st = OFF;	

#endif

	WRCSBypassSend->WRCSSend.debug_st = ON;
	GenBodyFrame(g_SysSts->SysSubID.Data[0], g_SysSts->SysSubID.Data[1], g_SysSts->SysSubID.Data[2], CwSendData, DataCnt, BROADCAST_CTRL_CMD, WRCSBypassSend, 0, NP_BORADCAST);
	WRCSBypassSend->addr = 0xFFFFFFFF;		// Broad Cast 255.255.255.255
	WRCS_ProDataAckTx(WRCSBypassSend);
	//2016-09-06	WRCSBypassSend->WRCSSend.debug_st = OFF;

	TK_FREE(WRCSBypassSend);
}

////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////


////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////
// TREE
////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////

INT8U iMhsiRoBranchUnitInformation(INT8U BrID)
{
	INT8U Ret = 0;
	
		 if (BrID == 0) Ret = g_IRoSts->iRoInstallInformation.QMHSInstall.BR1Info;
	else if (BrID == 1) Ret = g_IRoSts->iRoInstallInformation.QMHSInstall.BR2Info; 
	else if (BrID == 2) Ret = g_IRoSts->iRoInstallInformation.QMHSInstall.BR3Info; 
	else if (BrID == 3) Ret = g_IRoSts->iRoInstallInformation.QMHSInstall.BR4Info; 
	else if (BrID == 4) Ret = g_IRoSts->iRoInstallInformation.QMHSInstall.BR5Info; 
	else if (BrID == 5) Ret = g_IRoSts->iRoInstallInformation.QMHSInstall.BR6Info; 
	else if (BrID == 6) Ret = g_IRoSts->iRoInstallInformation.QMHSInstall.BR7Info; 
	else if (BrID == 7) Ret = g_IRoSts->iRoInstallInformation.QMHSInstall.BR8Info; 

	if (DebugCheckFunc(DEBUG_3TH_TREE_UPDATE, DEBUG_2ND_TX_ENABLE))
	{
		fw_dbgf( D_TH, VT_BLUE "BrID[%d], Ret[%d][%s]\n" VT_END, BrID, Ret, QMHSInstall_str(Ret));
	}	
	
	return Ret;
}

void iMhsiRoBranchUnitSet(INT8U BrID, INT8U UnitType)
{
		 if (BrID == 0) g_IRoSts->iRoInstallInformation.QMHSInstall.BR1Info = UnitType;
	else if (BrID == 1) g_IRoSts->iRoInstallInformation.QMHSInstall.BR2Info = UnitType; 
	else if (BrID == 2) g_IRoSts->iRoInstallInformation.QMHSInstall.BR3Info = UnitType; 
	else if (BrID == 3) g_IRoSts->iRoInstallInformation.QMHSInstall.BR4Info = UnitType; 
	else if (BrID == 4) g_IRoSts->iRoInstallInformation.QMHSInstall.BR5Info = UnitType; 
	else if (BrID == 5) g_IRoSts->iRoInstallInformation.QMHSInstall.BR6Info = UnitType; 
	else if (BrID == 6) g_IRoSts->iRoInstallInformation.QMHSInstall.BR7Info = UnitType; 
	else if (BrID == 7) g_IRoSts->iRoInstallInformation.QMHSInstall.BR8Info = UnitType; 

	if (DebugCheckFunc(DEBUG_3TH_TREE_UPDATE, DEBUG_2ND_TX_ENABLE))
	{
		fw_dbgf( D_TH, VT_BLUE "BrID[%d], UnitType[%d][%s]\n" VT_END, BrID, UnitType, QMHSInstall_str(UnitType));
	}		
}

void IRoTreeUpDate(void)
{
	//AMHS == iMHS, 같이 쓸일 없다.
	
	//INT8U Index = 0;
	INT8U MhsBrIndex = 0;
	//INT8U HubBrIndex = 0;
	INT8U ShsBrIndex = 0;
	INT8U RoIndex = 0;
	INT8U i = 0;
	ST_SubIDStr ID;	
	ST_SubIDStr InitID;	
	
	memcpy((INT8U *)&InitID, (INT8U *)&g_SysSts->SysSubID, 3);
	memcpy((INT8U *)&ID,     (INT8U *)&g_SysSts->SysSubID, 3);

	SysSubid_Vaild_Check(&ID);
	//SysSubid_Vaild_Check(&InitID);


	//2016-11-11g_IRoSts->iTreeSts.QEMHSSts = TREE_UNUSE;		
	g_IRoSts->iTreeSts.QMHSSts = _USE;		
//#ifdef NEVER	//2016-01-29
	////////////////////////////////////////////////////////////////////////////////////////////////////////////
	//EiMHS
	////////////////////////////////////////////////////////////////////////////////////////////////////////////
	if (g_IRoSts->iRoInstallInformation.QEMHSInstall.QEMHSUse == _USE)
	{
		if (g_SysSts->BroadSts.AddOnBroadcastFirstRecvFlag_QEMHS == FALSE)		//Link Fail FALSE로 만듬.
		{
			g_IRoSts->iTreeSts.QEMHSSts = TREE_LINKFAIL;	
		}
		else
		{
				 if (g_QEiMHSBroadSts->iEmhsMhsShsHubSumAlarm == NORMAL) g_IRoSts->iTreeSts.QEMHSSts = TREE_NORMAL;
			else if (g_QEiMHSBroadSts->iEmhsMhsShsHubSumAlarm == ALARM)  g_IRoSts->iTreeSts.QEMHSSts = TREE_ALARM;
		}
	}
	else
	{
		g_IRoSts->iTreeSts.QEMHSSts = TREE_UNUSE;
	}
	////////////////////////////////////////////////////////////////////////////////////////////////////////////
	
	////////////////////////////////////////////////////////////////////////////////////////////////////////////
	//MHS는 무조건 사용이므로 LinkFail 
	////////////////////////////////////////////////////////////////////////////////////////////////////////////
	if (g_SysSts->BroadSts.AddOnBroadcastFirstRecvFlag_QMHS == FALSE)		//Link Fail FALSE로 만듬.
	{
		g_IRoSts->iTreeSts.QMHSSts = TREE_LINKFAIL;	
		
	}
	else
	{
			 if (g_QiMHSBroadSts->iEmhsMhsShsHubSumAlarm == NORMAL) g_IRoSts->iTreeSts.QMHSSts = TREE_NORMAL;
		else if (g_QiMHSBroadSts->iEmhsMhsShsHubSumAlarm == ALARM)  g_IRoSts->iTreeSts.QMHSSts = TREE_ALARM;
	}

	////////////////////////////////////////////////////////////////////////////////////////////////////////////
	
	////////////////////////////////////////////////////////////////////////////////////////////////////////////
	//MHS 하위 장비
	////////////////////////////////////////////////////////////////////////////////////////////////////////////
	for (MhsBrIndex = 0; MhsBrIndex < QMHS_BR_MAX; MhsBrIndex++)
	{
		//QMHS - RO 사용
#if 0		
		//if (DebugMode[0] && (DebugMode[2] == DEBUG_MODE_TREE))
		{
			fw_dbgf( D_PRO_CK, VT_CYAN "Indx[%d] AmhsQroBranchUnitInformation Val[%d]\n" VT_END,MhsBrIndex, AmhsQroBranchUnitInformation(MhsBrIndex));
		}
#endif		

		if (iMhsiRoBranchUnitInformation(MhsBrIndex) == _BR_QRO_CON)	
		{
			if (DebugCheckFunc(DEBUG_3TH_TREE_UPDATE, DEBUG_2ND_RX_ENABLE))
				fw_dbgf( D_PRO_CK, VT_CYAN "[%d]QAMHS_ROInstall[%d]\n" VT_END,MhsBrIndex, g_IRoSts->iRoInstallInformation.QMHS_ROInstall[MhsBrIndex].Data);

			if ( MhsBrIndex < QSHS_QHUB_MAX)		
			{
				g_IRoSts->iTreeSts.QSHS_QHUBSts[MhsBrIndex].QSHS_HUB.Sts = _UNUSE;
			}

			//QMHS(8개 Branch 마다 - RO 총 8개 Check)
			for (RoIndex = 0; RoIndex < QRO_MAX; RoIndex++)
			{
				//QMHS MhsBrIndex 에 달린 RO 8개	

				if (DebugCheckFunc(DEBUG_3TH_TREE_UPDATE, DEBUG_2ND_RX_ENABLE))
					fw_dbgf( D_PRO_CK, VT_BLUE "MhsBrIndex[%d] RoIndex[%d] USE[0x%x]\n" VT_END, MhsBrIndex, RoIndex, g_IRoSts->iRoInstallInformation.QMHS_ROInstall[MhsBrIndex].Data);
				
				if (BitRead(g_IRoSts->iRoInstallInformation.QMHS_ROInstall[MhsBrIndex].Data, (7-RoIndex)) == _USE)
				{
					if (DebugCheckFunc(DEBUG_3TH_TREE_UPDATE, DEBUG_2ND_RX_ENABLE))
						fw_dbgf( D_PRO_CK, VT_MAGENTA "USE[0x%x] NodeID[0x%x][%d]\n" VT_END, (BitRead(g_IRoSts->iRoInstallInformation.QMHS_ROInstall[MhsBrIndex].Data, (7-RoIndex)) == _USE)
							,g_QiMHSBroadSts->iRoLinkSts.NodeID,g_SysSts->BroadSts.AddOnBroadcastFirstRecvFlag_QMHS);
					//if (QMHSBroadSts->AddOnRoLinkSts.NodeID == 0x00)	//QMHS
//					if (g_SysSts->BroadSts.AddOnBroadcastFirstRecvFlag_QMHS &&
					if (g_SysSts->BroadSts.AddOnBroadcastFirstRecvFlag_QMHS &&
					   (g_QiMHSBroadSts->iRoLinkSts.NodeID == 0x00))		//QMHS
					{
						for ( i = 0; i < 2; i++)
						{
							if (BitRead(g_QiMHSBroadSts->iRoLinkSts.QROSts[i][MhsBrIndex].Data, (7 - RoIndex))) 	BitSet(g_IRoSts->iTreeSts.QMHS_QROSts[i][MhsBrIndex].Data, (7 - RoIndex));
							else																					BitRst(g_IRoSts->iTreeSts.QMHS_QROSts[i][MhsBrIndex].Data, (7 - RoIndex));
						}
						if (DebugCheckFunc(DEBUG_3TH_TREE_UPDATE, DEBUG_2ND_RX_ENABLE))
							fw_dbgf( D_PRO_CK, VT_GREEN "ok\n" VT_END);
							
					}
					else
					{
						for ( i = 0; i < 2; i++) BitSet(g_IRoSts->iTreeSts.QMHS_QROSts[i][MhsBrIndex].Data, (7 - RoIndex));	//Link Fail	2016-01-28
						if (DebugCheckFunc(DEBUG_3TH_TREE_UPDATE, DEBUG_2ND_RX_ENABLE))
							fw_dbgf( D_PRO_CK, VT_GREEN "Link Fail\n" VT_END);
						
					}
				}
				else	//미사용
				{
					// //해당 Branch의 각 RO가 미사용이면 미사용 처리
					//if (DebugMode[0] && (DebugMode[2] == DEBUG_MODE_TREE))
					//fw_dbgf( D_PRO_CK, VT_CYAN "QMHS[%d]-RO[%d] UnUSE\n",MhsBrIndex, RoIndex);
					for ( i = 0; i < 2; i++) BitRst(g_IRoSts->iTreeSts.QMHS_QROSts[i][MhsBrIndex].Data, (7 - RoIndex));
				}
			}
		}
		else if ((iMhsiRoBranchUnitInformation(MhsBrIndex) == _BR_QSHS_CON) && 
		 	     ( (MhsBrIndex == 0x00) || ((MhsBrIndex >= 0x01) && (MhsBrIndex < QSHS_QHUB_MAX))) )
		{
#if 0//def DEBUG_TREE_USE
			if (DebugMode[0] && (DebugMode[2] == DEBUG_MODE_TREE))
			{
				USART1Printf("TREE_NODE_SHS[%d]\n", MhsBrIndex);
//
				USART1Printf("BroadcastFirstRecvFlag_QSHS[%d]\n", BroadcastFirstRecvFlag_QSHS[MhsBrIndex]);
				USART1Printf("iEmhsMhsShsHubSumAlarm[%d]\n", QSHSBroadSts[MhsBrIndex]->iEmhsMhsShsHubSumAlarm);
			}
#endif

			//MHS 8개 Branch중 1개는가 SHS이므로 Type은 SHS
			g_IRoSts->iTreeSts.QSHS_QHUBSts[MhsBrIndex].QSHS_HUB.Type = TREE_NODE_SHS;

			if (DebugCheckFunc(DEBUG_3TH_TREE_UPDATE, DEBUG_2ND_RX_ENABLE))
				fw_dbgf( D_COM_CK, "AddOnBroadcastFirstRecvFlag_QSHS[%d], MhsBrIndex[%d], SumAlm[%d]\n",g_SysSts->BroadSts.AddOnBroadcastFirstRecvFlag_QSHS[MhsBrIndex], MhsBrIndex, g_QiSHSBroadSts[MhsBrIndex].iEmhsMhsShsHubSumAlarm);

			if (g_SysSts->BroadSts.AddOnBroadcastFirstRecvFlag_QSHS[MhsBrIndex] == FALSE) //Link Fail FALSE로 만듬.
			{
				g_IRoSts->iTreeSts.QSHS_QHUBSts[MhsBrIndex].QSHS_HUB.Sts = TREE_LINKFAIL;
			}
			else
			{
					 if (g_QiSHSBroadSts[MhsBrIndex].iEmhsMhsShsHubSumAlarm == NORMAL) g_IRoSts->iTreeSts.QSHS_QHUBSts[MhsBrIndex].QSHS_HUB.Sts = TREE_NORMAL;
				else if (g_QiSHSBroadSts[MhsBrIndex].iEmhsMhsShsHubSumAlarm == ALARM)  g_IRoSts->iTreeSts.QSHS_QHUBSts[MhsBrIndex].QSHS_HUB.Sts = TREE_ALARM;
			}
//			g_IRoSts->iTreeSts.QSHS_QHUBSts[MhsBrIndex].QSHS_HUB.Sts = TREE_NODE_SHS;	//2016-01-29	TREE_UNUSE;
//			g_IRoSts->iTreeSts.QSHS_QHUBSts[MhsBrIndex].QSHS_HUB.Type = TREE_NODE_SHS;	//SHS
			
#if 0//def DEBUG_TREE_USE
			if (DebugMode[0] && (DebugMode[2] == DEBUG_MODE_TREE))
			{
				USART1Printf("QSHS_HUB.Sts[%d]\n", g_IRoSts->iTreeSts.QSHS_QHUBSts[MhsBrIndex].QSHS_HUB.Sts);
			}
#endif
		
			
			//QMHS(8개 Branch)-QSHS(8개 Branch) - RO 총 8개 Check
			for (ShsBrIndex = 0; ShsBrIndex < QSHS_BR_MAX; ShsBrIndex++)
			{
				for (RoIndex = 0; RoIndex < QRO_MAX; RoIndex++)
				{
					//QSHS의 8개 Branch중 8개의 RO 사용 유무 처리
					if (BitRead(g_IRoSts->iRoInstallInformation.QSHS_QHUBInstall[MhsBrIndex].ROInstall[ShsBrIndex].Data, (7 - RoIndex)) == _USE)
					{
						//if (QSHSBroadSts[MhsBrIndex]->AddOnRoLinkSts.NodeID == (0x02 + MhsBrIndex)) //QSHS
//							if (g_SysSts->BroadSts.AddOnBroadcastFirstRecvFlag_QSHS[MhsBrIndex])
						if (g_SysSts->BroadSts.AddOnBroadcastFirstRecvFlag_QSHS[MhsBrIndex])
						{
							for ( i = 0; i < 2; i++)
							{
								if (BitRead(g_QiSHSBroadSts[MhsBrIndex].iRoLinkSts.QROSts[i][ShsBrIndex].Data, (7 - RoIndex)))	BitSet(g_IRoSts->iTreeSts.QSHS_QHUBSts[MhsBrIndex].QROSts[i][ShsBrIndex].Data, (7 - RoIndex));
								else																							BitRst(g_IRoSts->iTreeSts.QSHS_QHUBSts[MhsBrIndex].QROSts[i][ShsBrIndex].Data, (7 - RoIndex));
							}
						}
						else
						{
							for ( i = 0; i < 2; i++) BitSet(g_IRoSts->iTreeSts.QSHS_QHUBSts[MhsBrIndex].QROSts[i][ShsBrIndex].Data, (7 - RoIndex));	//Link Fail	2016-01-28
						}
					}
					else
					{
						BitRst(g_IRoSts->iTreeSts.QSHS_QHUBSts[MhsBrIndex].QROSts[0][ShsBrIndex].Data, (7 - RoIndex));
						BitRst(g_IRoSts->iTreeSts.QSHS_QHUBSts[MhsBrIndex].QROSts[1][ShsBrIndex].Data, (7 - RoIndex));
					}							
			
				}
/* //2014-04-27 해야함.
				else	//미사용
				{
		
					//QSHS의 8개 Branch증 미사용이면 해당 Branch의 8개 RO들은 미사용 처리
					for (RoIndex = 0; RoIndex < QRO_MAX; RoIndex++)
					{
						for ( i = 0; i < 2; i++) BitRst(g_IRoSts->iTreeSts.QSHS_QHUBSts[MhsBrIndex].QROSts[i][ShsBrIndex].Data, (7 - RoIndex));
					}

					//fw_dbgf( D_POLL, VT_RED "SHS ADD ON RO UNUSE\n" VT_END);
				}
*/
			}
		}
//		else if ((AddOnMhsBranchUnitInformation(MhsBrIndex) == _BR_QHUB_CON) && 
		else	//미사용.
		{
			//QMHS(8개 Branch 마다 - RO 채쑈숴ħ랠⊥ 8개 Check)- QRO 미사용

			if ((MhsBrIndex == 0) || ((MhsBrIndex > 0) && (MhsBrIndex < QSHS_QHUB_MAX)))
			{
				g_IRoSts->iTreeSts.QSHS_QHUBSts[MhsBrIndex].QSHS_HUB.Sts = _BR_UNUSE;
			}
			
			for (RoIndex = 0; RoIndex < QRO_MAX; RoIndex++)	//해당 Branch가 미사용이면 RO는 미사용 처리.
			{
				BitRst(g_IRoSts->iTreeSts.QMHS_QROSts[0][MhsBrIndex].Data, (7 - RoIndex));
				BitRst(g_IRoSts->iTreeSts.QMHS_QROSts[1][MhsBrIndex].Data, (7 - RoIndex));
			}
		}
	}

#ifdef NEVER
	//ASHS-SHS 연결 RO
	for (MhsBrIndex = 9; MhsBrIndex < 11; MhsBrIndex++)		//AMHS Br 1~3
	{
		Index = MhsBrIndex - 9;

		if (DebugCheckFunc(DEBUG_3TH_TREE_UPDATE, DEBUG_2ND_RX_ENABLE))
			fw_dbgf( D_COM_CK, "Index[%d] iMhsiRoBranchUnitInformation[%d], MhsBrIndex[%d]\n", Index, iMhsiRoBranchUnitInformation(Index));

		if ((iMhsiRoBranchUnitInformation(Index) == _BR_QSHS_CON) && 
				 //((Index == 0x00) || 
				 ((Index >= 0x01) && (Index < QSHS_QHUB_MAX))) //)
		{
			g_IRoSts->iTreeSts.QSHS_QHUBSts[Index].QSHS_HUB.Sts = TREE_NODE_SHS;//TREE_UNUSE;
			g_IRoSts->iTreeSts.QSHS_QHUBSts[Index].QSHS_HUB.Type = 1;	//SHS
			
			//QAMHS(8개 Branch)-QASHS(8개 Branch) - RO 총 8개 Check
			for (ShsBrIndex = 0; ShsBrIndex < QSHS_BR_MAX; ShsBrIndex++)
			{
				
				for (RoIndex = 0; RoIndex < QRO_MAX; RoIndex++)
				{
					//QSHS의 8개 Branch중 8개의 RO 사용 유무 처리
					if (BitRead(g_IRoSts->iRoInstallInformation.QSHS_QHUBInstall[Index].ROInstall[ShsBrIndex].Data, (7 - RoIndex)) == _USE)
					{
					
						if (g_SysSts->BroadSts.AddOnBroadcastFirstRecvFlag_QSHS[Index])
						{
							for ( i = 0; i < 2; i++)
							{
								if (BitRead(g_QiSHSBroadSts[Index].iRoLinkSts.QROSts[i][ShsBrIndex].Data, (7 - RoIndex)))	BitSet(g_IRoSts->iTreeSts.QSHS_QHUBSts[Index].QROSts[i][ShsBrIndex].Data, (7 - RoIndex));
								else																						BitRst(g_IRoSts->iTreeSts.QSHS_QHUBSts[Index].QROSts[i][ShsBrIndex].Data, (7 - RoIndex));
							}
						}
						else
						{
							for ( i = 0; i < 2; i++) BitSet(g_IRoSts->iTreeSts.QSHS_QHUBSts[Index].QROSts[i][ShsBrIndex].Data, (7 - RoIndex));	//Link Fail	2016-01-28
						}
					}
					else
					{
						BitRst(g_IRoSts->iTreeSts.QSHS_QHUBSts[Index].QROSts[0][ShsBrIndex].Data, (7 - RoIndex));
						BitRst(g_IRoSts->iTreeSts.QSHS_QHUBSts[Index].QROSts[1][ShsBrIndex].Data, (7 - RoIndex));
					}
				}
			}
		}
	}
#endif /* NEVER */
	
	////////////////////////////////////////////////////////////////////////////////////////////////////////////
	
	////////////////////////////////////////////////////////////////////////////////////////////////////////////
	//자기 Tree 정보 표시.
	//////////////////////////////////////////////////////////////////////////////////////////////////////////
	 	//2015-11-13


	if ((InitID.Data[0] == 0xFF) &&
		(InitID.Data[1] == 0xFF) &&
		(InitID.Data[2] == 0xFF))
	{
		//QAMHS8-RO7
		//2016-01-28
		//if (AmhsConnectionRo((ST_SubIDStr *)&g_IRoSts->FpgaFrameID) == TRUE)		//Sub ID FF FF FF -> Frame ID 구분 
		{
			g_IRoSts->iRoInstallInformation.QMHSInstall.BR8Info = _BR_QRO_CON; 
			g_IRoSts->iRoInstallInformation.QMHS_ROInstall[(QMHS_BR_MAX-1)].Ro7Use = SET; 
			if (g_IRoSts->LoweriRoSts == ALARM)
			{
				g_IRoSts->iTreeSts.QMHS_QROSts[0][(QMHS_BR_MAX-1)].QRO7 = SET;
				g_IRoSts->iTreeSts.QMHS_QROSts[1][(QMHS_BR_MAX-1)].QRO7 = RESET; 

			}
			else
			{
				g_IRoSts->iTreeSts.QMHS_QROSts[0][(QMHS_BR_MAX-1)].QRO7 = RESET;
				g_IRoSts->iTreeSts.QMHS_QROSts[1][(QMHS_BR_MAX-1)].QRO7 = SET; 

			}

			InitID.QEMHS = _UNUSE;
			InitID.QMHS = (QMHS_BR_MAX-1);

			InitID.QSHS_QHUB = 0x00;	
			InitID.QSHS_QHUB_ID = 0x00;	
			InitID.QRO = (QRO_MAX-1);	

			//2016-01-28	memcpy((INT8U *)&g_IRoSts->iTreeSts.GuiNodeID, (INT8U *)&InitID, 3);
		}
		
	}
	else
	{
		if (AmhsConnectionRo((ST_SubIDStr *)&g_SysSts->SysSubID) == TRUE)		
		{
			MhsBrIndex = (ID.QSHS_QHUB_ID-1);
			ShsBrIndex = (ID.QSHS_QHUB & 0x0F)-0x01;
			RoIndex    = (7-((ID.QRO&0x07)));

			//fw_dbgf( D_PRO_CK, VT_CYAN "MhsBrIndex[%d] ShsBrIndex[%d] RoIndex[%d]\n" VT_END, MhsBrIndex, ShsBrIndex, RoIndex);

			//QAMHS - RO
			if (ID.QSHS_QHUB == 0x00)	
			{
				if (g_SysSts->BroadSts.AddOnBroadcastFirstRecvFlag_QMHS == FALSE)	//MHS의 Install 정보를 못받으면 자기 ID의 상위 Node 표시 ??
				{
					iMhsiRoBranchUnitSet(MhsBrIndex, _BR_QRO_CON);
					BitSet(g_IRoSts->iRoInstallInformation.QMHS_ROInstall[MhsBrIndex].Data, RoIndex);
				}

				if (g_IRoSts->LoweriRoSts == ALARM)
				{
					BitSet(g_IRoSts->iTreeSts.QMHS_QROSts[0][MhsBrIndex].Data, RoIndex);
					BitRst(g_IRoSts->iTreeSts.QMHS_QROSts[1][MhsBrIndex].Data, RoIndex);
				}
				else
				{
					BitRst(g_IRoSts->iTreeSts.QMHS_QROSts[0][MhsBrIndex].Data, RoIndex);
					BitSet(g_IRoSts->iTreeSts.QMHS_QROSts[1][MhsBrIndex].Data, RoIndex);
				}
			}
			else if (((ID.QSHS_QHUB >= 0x01) && (ID.QSHS_QHUB <= QSHS_BR_MAX)) && 
					 ( ((ID.QSHS_QHUB_ID >= 1) && (ID.QSHS_QHUB_ID <= 3)) ||
					   ((ID.QSHS_QHUB_ID >= 9) && (ID.QSHS_QHUB_ID <= 11)) ) ) 			//QASHS-RO		
			{

				if ((ID.QSHS_QHUB_ID >= 1) && (ID.QSHS_QHUB_ID <= 3))
				{
					MhsBrIndex = (ID.QSHS_QHUB_ID-1);
				}
				else if ((ID.QSHS_QHUB_ID >= 9) && (ID.QSHS_QHUB_ID <= 11))
				{
					MhsBrIndex = (ID.QSHS_QHUB_ID-9);
				}

				if (g_SysSts->BroadSts.AddOnBroadcastFirstRecvFlag_QMHS == FALSE)	//MHS의 Install 정보를 못받으면 자기 ID의 상위 Node 표시 ??
				{
					iMhsiRoBranchUnitSet(MhsBrIndex, _BR_QSHS_CON);
					g_IRoSts->iTreeSts.QSHS_QHUBSts[MhsBrIndex].QSHS_HUB.Type = TREE_NODE_SHS;

					BitSet(g_IRoSts->iRoInstallInformation.QSHS_QHUBInstall[MhsBrIndex].QSHS_QHUBBranch.Data, (7-ShsBrIndex));		//ASHS BR Install
					BitSet(g_IRoSts->iRoInstallInformation.QSHS_QHUBInstall[MhsBrIndex].ROInstall[ShsBrIndex].Data, RoIndex);		//ASHS BR Install
				}

				if (g_IRoSts->LoweriRoSts == ALARM)
				{
					BitSet(g_IRoSts->iTreeSts.QSHS_QHUBSts[MhsBrIndex].QROSts[0][ShsBrIndex].Data, RoIndex);
					BitRst(g_IRoSts->iTreeSts.QSHS_QHUBSts[MhsBrIndex].QROSts[1][ShsBrIndex].Data, RoIndex);
				}
				else
				{
					BitRst(g_IRoSts->iTreeSts.QSHS_QHUBSts[MhsBrIndex].QROSts[0][ShsBrIndex].Data, RoIndex);
					BitSet(g_IRoSts->iTreeSts.QSHS_QHUBSts[MhsBrIndex].QROSts[1][ShsBrIndex].Data, RoIndex);
				}
			}
		}

		//2016-01-28	
	}

	memcpy((INT8U *)&g_IRoSts->iTreeSts.GuiNodeID, (INT8U *)&g_SysSts->SysSubID, 3);
}

////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////


///////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////
// Inventory
///////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////
INT16U GenModuleAutoInformSts(INT8U EepromReadFlag, INT8U *dptr)
{
	INT8U i = 0;//, PauIndex = 0;
	INT16U rlen = 0;

	//2016-07-28 check?

	//RCU
	for(i = 0; i < sizeof(ST_ModuleInform); i++)
	{
		dptr[rlen++] = *((INT8U *)&(g_ModuleInform->Kind) + i);
	}
	//PSU
	for(i = 0; i < sizeof(ST_ModuleInform); i++)
	{
		dptr[rlen++] = *((INT8U *)&(g_PsuInform->Kind) + i);
	}	
	//DTU Siso
	for(i = 0; i < sizeof(ST_ModuleInform); i++)
	{
		dptr[rlen++] = *((INT8U *)&(g_OduInform[DTU_SISO].Kind) + i);
	}		
	//AMP Siso
	for(i = 0; i < sizeof(ST_ModuleInform); i++)
	{
		dptr[rlen++] = *((INT8U *)&(g_PauInform[PAU_2G_LTE08_S_INX].Kind) + i);
	}		
	for(i = 0; i < sizeof(ST_ModuleInform); i++)
	{
		dptr[rlen++] = *((INT8U *)&(g_PauInform[PAU_WLTE21_S_INX].Kind) + i);
	}	
	for(i = 0; i < sizeof(ST_ModuleInform); i++)
	{
		dptr[rlen++] = *((INT8U *)&(g_PauInform[PAU_LTE18_S_INX].Kind) + i);
	}	
	for(i = 0; i < sizeof(ST_ModuleInform); i++)
	{
		dptr[rlen++] = *((INT8U *)&(g_PauInform[PAU_LTE26_S_INX].Kind) + i);
	}	
	if (GetiRoRcuType() == __MiBOS_IRO_MIMO)
	{
		//DTU Mimo
		for(i = 0; i < sizeof(ST_ModuleInform); i++)
		{
			dptr[rlen++] = *((INT8U *)&(g_OduInform[DTU_MIMO].Kind) + i);
		}		
		//AMP Mimo
		for(i = 0; i < sizeof(ST_ModuleInform); i++)
		{
			dptr[rlen++] = *((INT8U *)&(g_PauInform[PAU_LTE08_M_INX].Kind) + i);
		}		
		for(i = 0; i < sizeof(ST_ModuleInform); i++)
		{
			dptr[rlen++] = *((INT8U *)&(g_PauInform[PAU_WLTE21_M_INX].Kind) + i);
		}	
		for(i = 0; i < sizeof(ST_ModuleInform); i++)
		{
			dptr[rlen++] = *((INT8U *)&(g_PauInform[PAU_LTE18_M_INX].Kind) + i);
		}	
		for(i = 0; i < sizeof(ST_ModuleInform); i++)
		{
			dptr[rlen++] = *((INT8U *)&(g_PauInform[PAU_LTE26_M_INX].Kind) + i);
		}	
	}
	//SISO
	//SFP : Main 상위 
	for(i = 0; i < sizeof(ST_ModuleInform); i++)
	{
		dptr[rlen++] = *((INT8U *)&(g_OduInform[DTU_SISO].SfpMain_Kind) + i);	//SFP Siso
	}	
	//SFP : Ext0 Cascade 
	for(i = 0; i < sizeof(ST_ModuleInform); i++)
	{
		dptr[rlen++] = *((INT8U *)&(g_OduInform[DTU_SISO].SfpExt0_Kind) + i);	//SFP Siso
	}	
	//MIMO
	if (GetiRoRcuType() == __MiBOS_IRO_MIMO)
	{
		//SFP : Main 상위 
		for(i = 0; i < sizeof(ST_ModuleInform); i++)
		{
			dptr[rlen++] = *((INT8U *)&(g_OduInform[DTU_MIMO].SfpMain_Kind) + i);	//SFP Siso
		}	
		//SFP : Ext0 Cascade 
		for(i = 0; i < sizeof(ST_ModuleInform); i++)
		{
			dptr[rlen++] = *((INT8U *)&(g_OduInform[DTU_MIMO].SfpExt0_Kind) + i);	//SFP Siso
		}	

	}
	
	return rlen;
}

void Inform_CtrlDataCopy(ST_ModuleInformCtrl *mptr)
{
	INT8U i = 0;

	if(mptr->Flag.Bit.Kind)
	{
		g_ModuleInform->Kind = mptr->Kind;
	}

	if(mptr->Flag.Bit.Type)
	{
		g_ModuleInform->Type[0] = mptr->Type[0];
		g_ModuleInform->Type[1] = mptr->Type[1];
	}

	if(mptr->Flag.Bit.Supplier)
	{
		g_ModuleInform->Supplier = mptr->Supplier;
	}
	if(mptr->Flag.Bit.Manufacture)
	{
		g_ModuleInform->Manufacture = mptr->Manufacture;
	}
	if(mptr->Flag.Bit.SW_Verion)
	{
		g_ModuleInform->SW_Verion = mptr->SW_Verion;
	}

	if(mptr->Flag.Bit.SerialNo)
	{
		for(i = 0; i < 4; i++)
		{
			g_ModuleInform->SerialNo[i] = mptr->SerialNo[i];
		}	
	}

	if(mptr->Flag.Bit.Manufacture_Date)
	{
		for(i = 0; i < 3; i++)
		{
			g_ModuleInform->Manufacture_Date[i] = mptr->Manufacture_Date[i];
		}	
	}

	if(mptr->Flag.Bit.ERP_Code)
	{
		for(i = 0; i < 15 ; i ++)
		{
			g_ModuleInform->ERP_Code[i] = mptr->ERP_Code[i];
		}
	}

	if(mptr->Flag.Bit.Manufacture_Mode)
	{
		for(i = 0; i < sizeof(g_ModuleInform->Manufacture_Mode); i ++)
		{
			g_ModuleInform->Manufacture_Mode[i] = mptr->Manufacture_Mode[i];
		}
	}
	
	for(i = 0; i < sizeof(ST_ModuleInform); i++)
	{
		WriteEEprom(ModuleInformBp + i, *((INT8U *)g_ModuleInform + i));
	}
}
///////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////




///////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////
// Delay
///////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////
void AutoDelaySetValInit(void)
{
	//사용자 제어시 Auto Delay 설정 부분은 Reset 시킴.
	
	INT8U i = 0;
	INT8U PathInx = 0;

	for ( PathInx = 0; PathInx < PAU_PATH_INX_MAX; PathInx++)
	{
		for ( i = 0; i < 2; i++)
		{
			g_SysSts->DelaySts.AutoFwdFPGADelaySet[PathInx][i] = 0x00;
			g_SysSts->DelaySts.AutoRvsFPGADelaySet[PathInx][i] = 0x00;
		}	
		g_SysSts->DelaySts.AutoFPGADelaySetCnt[PathInx] = 0x00;
	}	

	g_SysSts->DelaySts.AutoDelaySet_Path = 0x0000;
	g_SysSts->DelaySts.AutoDelaySetRetryCnt = 0;
	g_SysSts->DelaySts.AutoDelaySetRetryFlag = 0;

	g_SysSts->DelaySts.AutoDelaySetStep = AUTO_DELAY_FIRST_PWR_DELAY_SET_CHECK;
}
///////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////


////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////
//Topology
////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////
INT8U AmhsTopNodeRpt(void)
{
	if ( (g_SysSts->SysSubID.Data[0] == AMHS_AEMHSo_EMHSo_MHSo_ID) || (g_SysSts->SysSubID.Data[0] == AMHS_AEMHSo_EMHSx_MHSo_ID) ||
		 (g_SysSts->SysSubID.Data[0] == AMHS_AEMHSo_EMHSo_MHSx_ID) || (g_SysSts->SysSubID.Data[0] == AMHS_AEMHSo_EMHSx_MHSx_ID) )
	{
		//AEMHS
		return TRUE;
	}
	//else
	//{
		//AMHS

	//}

	return FALSE;
}


#define PACKET_TOTAL_INX	0
#define PACKET_CURR_INX		1
#define PACKET_NODE_CNT		2
#define TOPOLOG_TREE_LEN	288			//A_ID + LEN X
#define TOPOLOG_STR_LEN		14			// sub id, frame id ..

void BroadCastTopologyFunc(ST_ProtocolPtr * nPtr)
{
//	INT8U TotalPacketInx = 0;
//	INT8U CurrPacketInx = 0;
//	INT8U Inx = 0;
	INT16U NodeInx = 0;
	INT8U OnePacketNodeCnt = 0;
//	INT16U i = 0;
	INT16U j = 0;
//	INT8U RecvFlag = TRUE;
	INT16U DataLen = 0;
//	INT8U SendTotalNodeCnt = 0;
//	INT8U CurrentInxChk = FALSE;
//2016-05-11	INT8U  NullData[3] = {0x00,0x00,0x00};
	INT8U  FindFlag = FALSE;		//2016-01-21
	
	ST_WRCSFrame *Recv = &nPtr->WRCSRecv;
	ST_BodyFrame *BodyFrame = &Recv->BodyFrame[0];//Recv->cBody%2];


	if (DebugCheckFunc(DEBUG_3TH_TOPOLOGY, DEBUG_2ND_RX_ENABLE)) 
	{
		fw_dbgf( D_COM_CK, VT_GREEN "Topology Start\n" VT_END);
		fw_dbgf( D_COM_CK, VT_YELLOW "len[%d]\n"VT_END, BodyFrame->SubLength);
		fw_dbgf( D_COM_CK, VT_YELLOW "Total Packet[%d]\n"VT_END, BodyFrame->SubData[PACKET_TOTAL_INX]);
		fw_dbgf( D_COM_CK, VT_YELLOW "Curr Packet[%d]\n"VT_END, BodyFrame->SubData[PACKET_CURR_INX]);
		fw_dbgf( D_COM_CK, VT_YELLOW "Node Count[%d]\n"VT_END, BodyFrame->SubData[PACKET_NODE_CNT]);
	}



	//for ( Inx = 0; (Inx < TotalPacketInx) && (Inx < TOPOLOG_PACKET_CNT); Inx++)
	{
		OnePacketNodeCnt = BodyFrame->SubData[PACKET_NODE_CNT];	//Packet Node 개수
		
		if (DebugCheckFunc(DEBUG_3TH_TOPOLOGY, DEBUG_2ND_RX_ENABLE)) 
		{
			fw_dbgf( D_COM_CK, VT_MAGENTA "One Packet Node Count[%d]\n" VT_END, OnePacketNodeCnt);
		}

		if (OnePacketNodeCnt <= NODE_MAX)
		{
			DataLen = 3;	//Node Sub ID Start

			for ( j = 0; j < OnePacketNodeCnt; j++)
			{
				FindFlag = FALSE;		//2016-01-21
				for ( NodeInx = 0; NodeInx < NODE_MAX; NodeInx++)		//for ( j = 0; j < OnePacketNodeCnt; j++)
				{
					if (DebugCheckFunc(DEBUG_3TH_TOPOLOGY, DEBUG_2ND_RX_ENABLE)) 
					{
						fw_dbgf( D_COM_CK, VT_CYAN "Nodex Indx[%d] DataLen[%d], Node Sub id [0x%02X][0x%02X][0x%02X],[0x%02X][0x%02X][0x%02X]\n" VT_END, NodeInx,DataLen,
								g_TopologeSts[NodeInx].NodeSubID[0],g_TopologeSts[NodeInx].NodeSubID[1],g_TopologeSts[NodeInx].NodeSubID[2],
								BodyFrame->SubData[DataLen],BodyFrame->SubData[DataLen+1],BodyFrame->SubData[DataLen+2]);
					}
				
//2016-01-21						if(memcmp((char *)&g_TopologeSts[NodeInx].NodeSubID[0], 
//2016-01-21								  (char *)&BodyFrame->SubData[DataLen],
//2016-01-21								  3) == 0)	//0이면 같은 값.
					if(memcmp((char *)&g_TopologeSts[NodeInx].NodeSubID[1], 
							  (char *)&BodyFrame->SubData[(DataLen+1)],
							  2) == 0)	//0이면 같은 값.
					{
						//2016-01-21
						if ( ( (AmhsFistSubIDValidCheck(g_TopologeSts[NodeInx].NodeSubID[0]) == TRUE) && (AmhsFistSubIDValidCheck(BodyFrame->SubData[DataLen]) == TRUE) ) ||		//Only AMHS
							 ( (AmhsConnectionRo((ST_SubIDStr *)&BodyFrame->SubData[DataLen]) != TRUE) &&						//기존 Donor 및 ARO,QRO
							   ((g_TopologeSts[NodeInx].NodeSubID[0] & 0xEF) == (BodyFrame->SubData[DataLen] & 0xEF)) ) ||		//EMHS Mask
							 (  g_TopologeSts[NodeInx].NodeSubID[0] == BodyFrame->SubData[DataLen]) )							//First ID 같은 경우 
						{
							// Node Sub ID~ Node Name Len  = 3+3+3+3+1+1 = 14
							memcpy((INT8U*)&g_TopologeSts[NodeInx].NodeSubID, (INT8U*)&BodyFrame->SubData[DataLen], TOPOLOG_STR_LEN);
							DataLen += TOPOLOG_STR_LEN;
							//Node Name Copy
							memcpy((INT8U*)&g_TopologeSts[NodeInx].NodeName, (INT8U*)&BodyFrame->SubData[DataLen], g_TopologeSts[NodeInx].NodeNameLen); 
							DataLen += g_TopologeSts[NodeInx].NodeNameLen;

							if (DebugCheckFunc(DEBUG_3TH_TOPOLOGY, DEBUG_2ND_RX_ENABLE)) 
							{
								//fw_dbgf( D_COM_CK, VT_YELLOW "Packet Inx[%d], Node Data Inx[%d]\n"VT_END, Inx, NodeInx);
								fw_dbgf( D_COM_CK, VT_YELLOW "OnePacket[%d] NodeCntNode Inx[%d]\n"VT_END, j, NodeInx);
								fw_dbgf( D_COM_CK, "     Node Sub   ID [0x%X][0x%X][0x%X]\n", g_TopologeSts[NodeInx].NodeSubID[0], g_TopologeSts[NodeInx].NodeSubID[1], g_TopologeSts[NodeInx].NodeSubID[2]);
								fw_dbgf( D_COM_CK, "     Node Frame ID [0x%X][0x%X][0x%X]\n", g_TopologeSts[NodeInx].NodeFrameID[0], g_TopologeSts[NodeInx].NodeFrameID[1], g_TopologeSts[NodeInx].NodeFrameID[2]);
								fw_dbgf( D_COM_CK, "Up   Node Frame ID [0x%X][0x%X][0x%X]\n", g_TopologeSts[NodeInx].UpNodeFrameID[0], g_TopologeSts[NodeInx].UpNodeFrameID[1], g_TopologeSts[NodeInx].UpNodeFrameID[2]);
								fw_dbgf( D_COM_CK, "Down Node Frame ID [0x%X][0x%X][0x%X]\n", g_TopologeSts[NodeInx].DownNodeFrameID[0], g_TopologeSts[NodeInx].DownNodeFrameID[1], g_TopologeSts[NodeInx].DownNodeFrameID[2]);
								fw_dbgf( D_COM_CK, "Connection         [%d]\n", g_TopologeSts[NodeInx].ConnectInfo);
								fw_dbgf( D_COM_CK, "Node Name Len      [%d]\n", g_TopologeSts[NodeInx].NodeNameLen);
								fw_dbgf( D_COM_CK, "Node Name [%s]\n", g_TopologeSts[NodeInx].NodeName);
								fw_dbgf( D_COM_CK, VT_YELLOW "Node Data End\n" VT_END);
							}	

							FindFlag = TRUE;		//2016-01-21
							break;
						}
						else
						{
							if (DebugCheckFunc(DEBUG_3TH_TOPOLOGY, DEBUG_2ND_RX_ENABLE)) 
							{
								fw_dbgf( D_COM_CK, VT_RED "First ID Erroracket[0x%X]!=[0x%X]\n"VT_END, g_TopologeSts[NodeInx].NodeSubID[0], BodyFrame->SubData[DataLen]);
							}			
						}
						
					}
				}
				if (FindFlag == FALSE)	//2016-01-21	// 못찾을 경우 다음 Packet
				{
					DataLen += TOPOLOG_STR_LEN;
					//Node Name Copy
					if (DataLen < TOPOLOG_DATA_LEN)
					{
						DataLen += BodyFrame->SubData[(DataLen-1)];
					}
					else
					{
						break;
					}					
				}


				
			}
		}
	}			

#ifdef NEVER	//2016-05-11
	//2016-01-07
	for ( NodeInx = 0; NodeInx < NODE_MAX; NodeInx++)			//Total Node Index
	{
		if(memcmp((char *)&g_TopologeSts[NodeInx].NodeSubID[0], 
				  (char *)&NullData[0],
				  3) == 0)	//0이면 같은 값.
		{
			//if (NodeInx > 0) NodeInx--;
			break;
		}
	}
	g_SysSts->TopologRecvTotalNodeCnt = NodeInx;		//Total Node Count
#endif /* NEVER */


	if (DebugCheckFunc(DEBUG_3TH_TOPOLOGY, DEBUG_2ND_RX_ENABLE)) 
	{
		fw_dbgf( D_COM_CK, VT_GREEN "Total Node Count[%d],[%d]\n"VT_END, g_SysSts->TopologRecvTotalNodeCnt, NodeInx);
	}
}


void GuiRspsTopologyFunc(void)
{
	INT8U TotalPacketInx = 0;
	INT8U CurrPacketInx = 0;
	INT8U Inx = 0;
	INT8U OnePacketNodeCnt = 0;
	INT16U i = 0;
//	INT16U j = 0;
//	INT8U RecvFlag = TRUE;
	INT16U DataLen = 0;
	INT8U SendTotalNodeCnt = 0;
	INT8U CurrentInxChk = FALSE;

	INT16U NodeInx = 0;
//2016-05-11	INT8U  NullData[3] = {0x00,0x00,0x00};

#ifdef NEVER	//2016-05-11
	for ( NodeInx = 0; NodeInx < NODE_MAX; NodeInx++)			//Total Node Index
	{
		if(memcmp((char *)&g_TopologeSts[NodeInx].NodeSubID[0], 
				  (char *)&NullData[0],
				  3) == 0)	//0이면 같은 값.
		{
			//if (NodeInx > 0) NodeInx--;
			break;
		}
	}
	
	g_SysSts->TopologRecvTotalNodeCnt = NodeInx;		//Total Node Count
#endif /* NEVER */


	if (DebugCheckFunc(DEBUG_3TH_TOPOLOGY, DEBUG_2ND_RX_ENABLE)) 
	{
		fw_dbgf( D_COM_CK, VT_GREEN "Total Node Count[%d],[%d]\n"VT_END, g_SysSts->TopologRecvTotalNodeCnt, NodeInx);
	}

	//Send Packet Parsing : GUI Data
	//Buffer Init
	TotalPacketInx = 0;			//Send Total Packet Index
	NodeInx = 0;				//Total Node Index
	OnePacketNodeCnt = 0;		//Number of nodes in packets
	CurrPacketInx = 0;			//Send Current Paket Index
	DataLen = 0;				// On Packet Len MAX 1024, TOPOLOG_DATA_LEN
	
	////////////////////////////////////////////////////////////////////////////////////////////////////////////////////

	if ( g_SysSts->TopologRecvTotalNodeCnt > 0) 
	{
		TotalPacketInx++;
	}
	
	CurrentInxChk = FALSE;
	for ( NodeInx = 0; (NodeInx < g_SysSts->TopologRecvTotalNodeCnt) && (NodeInx < NODE_MAX); NodeInx++)
	{
		if ((CurrPacketInx == 0) && (CurrentInxChk == FALSE))	// First Send Packet
		{
			//g_TopologeBroadSts[CurrPacketInx].SendData[PACKET_TOTAL_INX];					//전체 Packet 개수
			g_TopologeBroadSts[CurrPacketInx].SendData[PACKET_CURR_INX] = CurrPacketInx + 1;
			DataLen += 3;		// 3 : Total Packet, Packet Num, Packet Node	

			memcpy((INT8U *)&g_TopologeBroadSts[CurrPacketInx].SendData[DataLen], (INT8U *)&(g_IRoSts->iTreeSts), 72);
			DataLen += 72;
			memcpy((INT8U *)&g_TopologeBroadSts[CurrPacketInx].SendData[DataLen], (INT8U *)&(g_IRoSts->iTreeSts), 72);			//2016-08-14 check?
			//memcpy((INT8U *)&g_TopologeBroadSts[CurrPacketInx].SendData[DataLen], (INT8U *)&(g_AddOnRoSts->AddOnTreeSts), 72);
			DataLen += 72;
			memcpy((INT8U *)&g_TopologeBroadSts[CurrPacketInx].SendData[DataLen], (INT8U *)&(g_IRoSts->iTreeSts), 72);
			//memcpy((INT8U *)&g_TopologeBroadSts[CurrPacketInx].SendData[DataLen], (INT8U *)&(g_AddOnRoSts->AmhsQroTreeSts), 72);
			DataLen += 72;
			memcpy((INT8U *)&g_TopologeBroadSts[CurrPacketInx].SendData[DataLen], (INT8U *)&(g_IRoSts->iTreeSts), 72);
			//memcpy((INT8U *)&g_TopologeBroadSts[CurrPacketInx].SendData[DataLen], (INT8U *)&(g_AddOnRoSts->AmhsAroTreeSts), 72);
			DataLen += 72;

			CurrentInxChk = TRUE;
		}
		else if (CurrentInxChk == FALSE)
		{
			//g_TopologeBroadSts[CurrPacketInx].SendData[PACKET_TOTAL_INX];					//전체 Packet 개수
			g_TopologeBroadSts[CurrPacketInx].SendData[PACKET_CURR_INX] = CurrPacketInx + 1;
			DataLen += 3;		// 3 : Total Packet, Packet Num, Packet Node
			CurrentInxChk = TRUE;
		}


		// Node Sub ID~ Node Name Len  = 3+3+3+3+1+1 = 14
		if (DebugCheckFunc(DEBUG_3TH_TOPOLOGY, DEBUG_2ND_RX_ENABLE)) 
		{
			fw_dbgf( D_COM_CK, VT_MAGENTA "1 Inx[%d] CurrPacketInx[%d] NodeInx[%d], DataLen[%d]\n" VT_END, Inx, CurrPacketInx, NodeInx, DataLen);
			fw_dbghf( D_INFO, (BYTE*)&g_TopologeSts[NodeInx].NodeSubID, TOPOLOG_STR_LEN, 8, "" );
		}
		memcpy((INT8U*)&g_TopologeBroadSts[CurrPacketInx].SendData[DataLen], (INT8U*)&g_TopologeSts[NodeInx].NodeSubID, TOPOLOG_STR_LEN);

		if (DebugCheckFunc(DEBUG_3TH_TOPOLOGY, DEBUG_2ND_RX_ENABLE)) 
			fw_dbghf( D_INFO, (BYTE*)&g_TopologeBroadSts[CurrPacketInx].SendData[DataLen], TOPOLOG_STR_LEN, 8, "" );
		
		DataLen += TOPOLOG_STR_LEN;
		
		if (DebugCheckFunc(DEBUG_3TH_TOPOLOGY, DEBUG_2ND_RX_ENABLE)) 
		{
			fw_dbgf( D_COM_CK, VT_MAGENTA "2 Inx[%d] CurrPacketInx[%d] NodeInx[%d], DataLen[%d]\n" VT_END, Inx, CurrPacketInx, NodeInx, DataLen);
			fw_dbghf( D_INFO, (BYTE*)&g_TopologeSts[NodeInx].NodeName, g_TopologeSts[NodeInx].NodeNameLen, 8, "" );

		}
		
		//Node Name Copy
		//if (g_TopologeSts[NodeInx].NodeNameLen == 0)
		//{
		//
		//	g_TopologeBroadSts[CurrPacketInx].SendData[DataLen] = 0x00;
		//	DataLen++;
		//}
		//else
		{
			memcpy((INT8U*)&g_TopologeBroadSts[CurrPacketInx].SendData[DataLen], (INT8U*)&g_TopologeSts[NodeInx].NodeName, g_TopologeSts[NodeInx].NodeNameLen); 

			if (DebugCheckFunc(DEBUG_3TH_TOPOLOGY, DEBUG_2ND_RX_ENABLE)) 
				fw_dbghf( D_INFO, (BYTE*)&g_TopologeBroadSts[CurrPacketInx].SendData[DataLen], g_TopologeSts[NodeInx].NodeNameLen, 8, "" );
			
			DataLen += g_TopologeSts[NodeInx].NodeNameLen;
		}
		
		if (DebugCheckFunc(DEBUG_3TH_TOPOLOGY, DEBUG_2ND_RX_ENABLE)) 
		{
			fw_dbgf( D_COM_CK, VT_MAGENTA "3 Inx[%d] CurrPacketInx[%d] NodeInx[%d], DataLen[%d]\n" VT_END, Inx, CurrPacketInx, NodeInx, DataLen);
		}

		OnePacketNodeCnt++;
		SendTotalNodeCnt++;
		//NodeInx++;		
		

		if (DebugCheckFunc(DEBUG_3TH_TOPOLOGY, DEBUG_2ND_RX_ENABLE)) 
		{
			fw_dbgf( D_COM_CK, VT_CYAN "TotalPacketInx[%d] CurrPacketInx[%d] OnePacketNodeCnt[%d], SendTotalNodeCnt[%d], NodeInx[%d], DataLen[%d]\n" VT_END, TotalPacketInx, CurrPacketInx, OnePacketNodeCnt, SendTotalNodeCnt, NodeInx, DataLen);
		}

		if ((g_TopologeSts[NodeInx].NodeNameLen + TOPOLOG_STR_LEN + DataLen) > (TOPOLOG_DATA_LEN-1))			//Next Node Len 	
		{
			if (CurrPacketInx == 0)	// First Send Packet
			{
//2015-12-05							g_TopologeBroadSts[CurrPacketInx].SendData[(TOPOLOG_TREE_LEN+PACKET_NODE_CNT)] = OnePacketNodeCnt;// + 1;
				g_TopologeBroadSts[CurrPacketInx].SendData[PACKET_NODE_CNT] = OnePacketNodeCnt;// + 1;
			}
			else
			{
				g_TopologeBroadSts[CurrPacketInx].SendData[PACKET_NODE_CNT] = OnePacketNodeCnt;// + 1;
			}

			g_TopologeBroadSts[CurrPacketInx].SendLen = DataLen;

			if (DebugCheckFunc(DEBUG_3TH_TOPOLOGY, DEBUG_2ND_RX_ENABLE)) 
			{
				fw_dbgf( D_COM_CK, VT_CYAN "CurrPacketInx[%d], Send Data len[%d]\n" VT_END, CurrPacketInx, g_TopologeBroadSts[CurrPacketInx].SendLen);
			}
			
			//Next Packet Buffer
			CurrPacketInx++;
			TotalPacketInx++;
			DataLen	= 0;
			OnePacketNodeCnt = 0 ;
			CurrentInxChk = FALSE;
		}
		else
		{
			g_TopologeBroadSts[CurrPacketInx].SendLen = DataLen;
		}

	}

//2015-12-10				if (TotalPacketInx == 1)		// Total Paket 1개 인경우
	{
		if (CurrPacketInx == 0)	// First Send Packet
		{
//2015-12-05						g_TopologeBroadSts[CurrPacketInx].SendData[(TOPOLOG_TREE_LEN+PACKET_NODE_CNT)] = OnePacketNodeCnt;// + 1;
			g_TopologeBroadSts[CurrPacketInx].SendData[PACKET_NODE_CNT] = OnePacketNodeCnt;// + 1;	
		}
		else
		{
			g_TopologeBroadSts[CurrPacketInx].SendData[PACKET_NODE_CNT] = OnePacketNodeCnt;// + 1;
		}

		g_TopologeBroadSts[CurrPacketInx].SendLen = DataLen;

		if (DebugCheckFunc(DEBUG_3TH_TOPOLOGY, DEBUG_2ND_RX_ENABLE)) 
		{
			fw_dbgf( D_COM_CK, VT_CYAN "CurrPacketInx[%d], Send Data len[%d]\n" VT_END, CurrPacketInx, g_TopologeBroadSts[CurrPacketInx].SendLen);
		}
	}

	
	////////////////////////////////////////////////////////////////////////////////////////////////////////////////////


	if (DebugCheckFunc(DEBUG_3TH_TOPOLOGY, DEBUG_2ND_RX_ENABLE)) 
	{
		fw_dbgf( D_COM_CK, VT_BLUE "Broad Send Total Packet[%d]\n" VT_END, i, TotalPacketInx);
	}	

	for (i = 0; (i < TotalPacketInx) && (i < TOPOLOG_PACKET_CNT); i++)
	{
		g_SysSts->TopologSendTotalPacketCnt = TotalPacketInx;
		if ( i == 0 )
		{
//2015-12-05						g_TopologeBroadSts[i].SendData[(TOPOLOG_TREE_LEN+PACKET_TOTAL_INX)] = TotalPacketInx;	//전체 Packet 개수
			g_TopologeBroadSts[i].SendData[PACKET_TOTAL_INX] = TotalPacketInx;	//전체 Packet 개수
		}
		else 
		{
			g_TopologeBroadSts[i].SendData[PACKET_TOTAL_INX] = TotalPacketInx;						//전체 Packet 개수
		}

		if (DebugCheckFunc(DEBUG_3TH_TOPOLOGY, DEBUG_2ND_RX_ENABLE)) 
		{
			fw_dbgf( D_COM_CK, VT_BLUE "Broad Send Packet Data Inx[%d] len[%d]\n" VT_END, i, g_TopologeBroadSts[i].SendLen);
			fw_dbghf( D_INFO, (BYTE*)&g_TopologeBroadSts[i].SendData[0], g_TopologeBroadSts[i].SendLen, 8, "" );
			fw_dbgf( D_COM_CK, VT_BLUE "Broad Send Packet Data End\n" VT_END);
		}
		
	}



	g_SysSts->TopolgyRecvFlag = TRUE;
	
}

INT8U AmhsSubIdMakeFunc(void)
{
	INT8U RetId = 0x00;

	if (g_IRoSts->iRoInstallInformation.QEMHSInstall.QEMHSUse == _USE)	//AEMHS
	{
		RetId = 0x56;	//QMHS x	//없을 수 있는지 ??
	}
	else
	{
		RetId = 0x46;	//QMHS x	//없을 수 있는지 ??
	}

#ifdef NEVER
	if (g_IRoSts->InstallInformation.QEMHSInstall.QEMHSUse == _USE)			//EMHS
	{
		BitSet(RetId, 0);
	}
	else
	{
		BitRst(RetId, 0);
	}
#endif /* NEVER */
	
	return RetId;
}

void TopologySubIdUpdate(INT8U EmhsUse, INT8U AddOnUse, INT8U *TSubID, INT8U SubId0, INT8U SubId1, INT8U SubId2, INT16U *NodeCnt)
{
	TSubID[0] = SubId0;		
	if (EmhsUse == _USE)
	{
		BitSet(TSubID[0], 4);		//EMHS
	}
	if (AddOnUse == _USE) 
	{
		BitSet(TSubID[0], 6);		//ARO
	}
	TSubID[1] = SubId1;		

	
	TSubID[2] = SubId2;
	
	(*NodeCnt)++;

#ifdef NEVER

	if (DebugCheckFunc(DEBUG_3TH_TOPOLOGY_INSTALL, DEBUG_2ND_TX_ENABLE))
	{
		fw_dbgf( D_TH, VT_CYAN "TSubID[0x%X][0x%X][0x%X], NodeCnt[%d]\n" VT_END
			, TSubID[0]
			, TSubID[1]
			, TSubID[2], *NodeCnt);
		fw_dbgf( D_TH, VT_CYAN "SubID[0x%X][0x%X][0x%X], NodeCnt[%d]\n" VT_END
			, SubId0
			, SubId1
			, SubId2, *NodeCnt);
			
	}	
#endif /* NEVER */
}

void TopologyInstallUpdate(void)
{
	INT8U MhsBrIndex = 0;
//	INT8U HubBrIndex = 0;
	INT8U ShsBrIndex = 0;
	INT8U RoIndex = 0;
	INT16U i = 0;
	INT16U NodeCnt = 0;
	INT8U EmhsUse = _UNUSE;
	INT8U AEmhsUse = _UNUSE;
	INT8U AMhsId = 0x00;
	//ST_SubIDStr ID;	
	
	//memcpy((INT8U *)&ID,     (INT8U *)&g_SysSts->SysSubID, 3);
	//SysSubid_Vaild_Check(&ID);

#ifdef NEVER
	//QEMHS
	EmhsUse = g_IRoSts->InstallInformation.QEMHSInstall.QEMHSUse;
	if (EmhsUse == _USE)
	{
		TopologySubIdUpdate(EmhsUse, _UNUSE, (INT8U *)&g_TopologeSts[NodeCnt].NodeSubID[0], QEMHS_ID, 0xFF, 0xFF, &NodeCnt);
	}
#endif /* NEVER */
	//QEiMHS
	AEmhsUse = g_IRoSts->iRoInstallInformation.QEMHSInstall.QEMHSUse;
	if (AEmhsUse == _USE)
	{
		if (EmhsUse == _USE)
		{
			TopologySubIdUpdate(_UNUSE, _UNUSE, (INT8U *)&g_TopologeSts[NodeCnt].NodeSubID[0], AEMHS_EMHSo_ID, 0xFF, 0xFF, &NodeCnt);
		}
		else
		{
			TopologySubIdUpdate(_UNUSE, _UNUSE, (INT8U *)&g_TopologeSts[NodeCnt].NodeSubID[0], AEMHS_EMHSx_ID, 0xFF, 0xFF, &NodeCnt);
		}
	}
	
#ifdef NEVER
	//QMHS
	TopologySubIdUpdate(EmhsUse, _UNUSE, (INT8U *)&g_TopologeSts[NodeCnt].NodeSubID[0], QMHS_ID, 0xFF, 0xFF, &NodeCnt);
#endif /* NEVER */
	//QiMHS
	AMhsId = AmhsSubIdMakeFunc();
	TopologySubIdUpdate(_UNUSE, _UNUSE, (INT8U *)&g_TopologeSts[NodeCnt].NodeSubID[0], AMhsId, 0xFF, 0xFF, &NodeCnt);
	
	for (MhsBrIndex = 0; MhsBrIndex < QMHS_BR_MAX; MhsBrIndex++)
	{
		//QiMHS - RO 사용
		if (iMhsiRoBranchUnitInformation(MhsBrIndex) == _BR_QRO_CON)	
		{
			//QAMHS(8개 Branch 마다 - RO 총 8개 Check)
			for (RoIndex = 0; RoIndex < QRO_MAX; RoIndex++)
			{
#ifdef NEVER
				//QAMHS MhsBrIndex 에 달린 RO 8개	
				if (BitRead(g_IRoSts->AmhsQroInstallInformation.QMHS_ROInstall[MhsBrIndex].Data, (7-RoIndex)) == _USE)
				{
					TopologySubIdUpdate(_UNUSE, _UNUSE, (INT8U *)&g_TopologeSts[NodeCnt].NodeSubID[0], AMhsId, _UBYTE((MhsBrIndex+1), QMHS_RO_ID), (RoIndex+0x80), &NodeCnt);
				}
#endif /* NEVER */
				//QiMHS MhsBrIndex 에 달린 iRO 8개	
				if (BitRead(g_IRoSts->iRoInstallInformation.QMHS_ROInstall[MhsBrIndex].Data, (7-RoIndex)) == _USE)
				{
					TopologySubIdUpdate(_UNUSE, _UNUSE, (INT8U *)&g_TopologeSts[NodeCnt].NodeSubID[0], AMhsId, _UBYTE((MhsBrIndex+1), QMHS_RO_ID), (RoIndex+0x40), &NodeCnt);
				}
			}
		}
		else if ((iMhsiRoBranchUnitInformation(MhsBrIndex) == _BR_QSHS_CON) && 
				 ((MhsBrIndex == 0x00) || ((MhsBrIndex >= 0x01) && (MhsBrIndex < QSHS_QHUB_MAX))))
		{
			//iSHS
			//if (iMhsiRoBranchUnitInformation(MhsBrIndex) == _BR_QSHS_CON)		//SHS USE
			//{
			//	TopologySubIdUpdate(_UNUSE, _UNUSE, (INT8U *)&g_TopologeSts[NodeCnt].NodeSubID[0], AMhsId, (_UBYTE((MhsBrIndex+1), QSHS_RO_ID)+0x80), 0xFF, &NodeCnt);	
			//}
			//else
			//{
				TopologySubIdUpdate(_UNUSE, _UNUSE, (INT8U *)&g_TopologeSts[NodeCnt].NodeSubID[0], AMhsId, _UBYTE((MhsBrIndex+1), QSHS_RO_ID), 0xFF, &NodeCnt);
			//}		
			//QMHS(8개 Branch)-QSHS(8개 Branch) - RO 총 8개 Check
			for (ShsBrIndex = 0; ShsBrIndex < QSHS_BR_MAX; ShsBrIndex++)
			{
				//QMHS(8개 Branch)-QSHS의 8개 Branch 사용 유무
				if (BitRead(g_IRoSts->iRoInstallInformation.QSHS_QHUBInstall[MhsBrIndex].QSHS_QHUBBranch.Data, (7 - ShsBrIndex)) == _USE)
				{
					for (RoIndex = 0; RoIndex < QRO_MAX; RoIndex++)
					{
#ifdef NEVER
						//QASHS의 8개 Branch중 8개의 RO 사용 유무 처리
						if (BitRead(g_IRoSts->AmhsQroInstallInformation.QSHS_QHUBInstall[MhsBrIndex].ROInstall[ShsBrIndex].Data, (7 - RoIndex)) == _USE)
						{
							if (MhsBranchUnitInformation(MhsBrIndex) == _BR_QSHS_CON)		//SHS USE
								TopologySubIdUpdate(EmhsUse, _UNUSE, (INT8U *)&g_TopologeSts[NodeCnt].NodeSubID[0], AMhsId, _UBYTE((MhsBrIndex+1), (ShsBrIndex+1))+0x80, (RoIndex+0x80), &NodeCnt);
							else
								TopologySubIdUpdate(EmhsUse, _UNUSE, (INT8U *)&g_TopologeSts[NodeCnt].NodeSubID[0], AMhsId, _UBYTE((MhsBrIndex+1), (ShsBrIndex+1))     , (RoIndex+0x80), &NodeCnt);
						}
#endif /* NEVER */
						//QiSHS의 8개 Branch중 8개의 ARO 사용 유무 처리
						if (BitRead(g_IRoSts->iRoInstallInformation.QSHS_QHUBInstall[MhsBrIndex].ROInstall[ShsBrIndex].Data, (7 - RoIndex)) == _USE)
						{
							//if (MhsBranchUnitInformation(MhsBrIndex) == _BR_QSHS_CON)		//SHS USE
							//	TopologySubIdUpdate(EmhsUse, _UNUSE, (INT8U *)&g_TopologeSts[NodeCnt].NodeSubID[0], AMhsId, _UBYTE((MhsBrIndex+1), (ShsBrIndex+1))+0x80, (RoIndex+0x40), &NodeCnt);
							//else
								TopologySubIdUpdate(_UNUSE, _UNUSE, (INT8U *)&g_TopologeSts[NodeCnt].NodeSubID[0], AMhsId, _UBYTE((MhsBrIndex+1), (ShsBrIndex+1))     , (RoIndex+0x40), &NodeCnt);
						}
					}
				}
			}
		}
	}
	////////////////////////////////////////////////////////////////////////////////////////////////////////////


	
		//2016-05-11
	if (g_SysSts->TopologRecvTotalNodeCnt != NodeCnt)		// Install 정보 바뀌면 
	{
		for ( i = 0; i < NODE_MAX; i++)			//Total Node Index
		{
			memset((INT8U *)&g_TopologeSts[i].NodeSubID[0], 0x00, 3);	// Topologe 정보 초기
		}
	}
	g_SysSts->TopologRecvTotalNodeCnt = NodeCnt;		//Total Node Count

	
	if (DebugCheckFunc(DEBUG_3TH_TOPOLOGY_INSTALL, DEBUG_2ND_TX_ENABLE))
	{
		fw_dbgf( D_TH, VT_GREEN "Total NodeCnt[%d]\n" VT_END, NodeCnt);
	}
	
	for (i = 0; i < NodeCnt; i++)
	{
		if (DebugCheckFunc(DEBUG_3TH_TOPOLOGY_INSTALL, DEBUG_2ND_TX_ENABLE))
		{
			fw_dbgf( D_TH, VT_BLUE "SUB ID[0x%X][0x%X][0x%X], NodeInx[%d]\n" VT_END
				, g_TopologeSts[i].NodeSubID[0]
				, g_TopologeSts[i].NodeSubID[1]
				, g_TopologeSts[i].NodeSubID[2], i);
		}
	}
}
////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////

////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////
//BarCode
////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////
void BarCodeRspsFunc(INT8U *BarCodeData, INT16U *DstBarCodeLen)
{
	INT16U BarCodeLen = 0;

	BarCodeLen = 0;		//Init
	BarCodeData[BarCodeLen++] = g_IRoSts->Manufacture;
	BarCodeData[BarCodeLen++] = g_IRoSts->Supplier;
	BarCodeData[BarCodeLen++] = g_IRoSts->RepeaterType[0];
	BarCodeData[BarCodeLen++] = g_IRoSts->RepeaterType[1];
	BarCodeData[BarCodeLen++] = g_IRoSts->SystemBarCodeLen;
	memcpy((INT8U *)&BarCodeData[BarCodeLen], (INT8U *)&g_IRoSts->SystemBarCode[0], g_IRoSts->SystemBarCodeLen);
	BarCodeLen += g_IRoSts->SystemBarCodeLen;
	BarCodeData[BarCodeLen++] = g_IRoSts->NodeNameLen;
	memcpy((INT8U *)&BarCodeData[BarCodeLen], (INT8U *)&g_IRoSts->NodeName[0], g_IRoSts->NodeNameLen);
	BarCodeLen += g_IRoSts->NodeNameLen;

	*DstBarCodeLen = BarCodeLen;

}
////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////
		//2017-04-24 TypeMissmatch
#define MISSMATCH_CNT	30		// 30*1Sec

////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////
//Type MissMatch 
////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////
void TypeMissMatchCheck(void)
{
	//1. iMHS에 연결 되지 않은 경우 (Frame ID, SUB ID 체크)
	//2. MHS 중계기 Type이 아래가 아닌 경우
	//0x02 82: MiBOS iMHS
	INT8U RepeaterType[2] = {0,};		//2017-06-01 TypeMissmatch
	INT8U ShsInx = 0;					//2017-06-01 TypeMissmatch
	INT8U BroadcastRptType = FALSE;		//2017-06-01 TypeMissmatch	

	ST_SubIDStr ID;	
	memcpy((INT8U *)&ID.Data[0], (INT8U *)&g_SysSts->SysSubID.Data[0], 3);
	SysSubid_Vaild_Check(&ID);

	if (ID.QSHS_QHUB == 0)		//QMHS-RO
	{
		RepeaterType[0] = g_QiMHSBroadSts->RepeaterType[0];
		RepeaterType[1] = g_QiMHSBroadSts->RepeaterType[1];
		BroadcastRptType = g_SysSts->BroadSts.BroadcastRptType_iMHS;
	}
	else if ( ((ID.QSHS_QHUB >= 0x01) && (ID.QSHS_QHUB <= 0x08)) && 
			  ( ((ID.QSHS_QHUB_ID >= 0x01) && (ID.QSHS_QHUB_ID <= QSHS_QHUB_MAX)) ||
			    ((ID.QSHS_QHUB_ID >= 0x09) && (ID.QSHS_QHUB_ID <= (0x09 + QSHS_QHUB_MAX))) ) )	//QASHS-RO
	{
		if ((ID.QSHS_QHUB_ID >= 0x01) && (ID.QSHS_QHUB_ID <= QSHS_QHUB_MAX))
		{
			ShsInx = ID.QSHS_QHUB_ID - 1;
		}
		else if ((ID.QSHS_QHUB_ID >= 0x09) && (ID.QSHS_QHUB_ID <= (0x09 + QSHS_QHUB_MAX)))
		{
			ShsInx = ID.QSHS_QHUB_ID - 0x09;
		}	

		RepeaterType[0] = g_QiSHSBroadSts[ShsInx].RepeaterType[0];
		RepeaterType[1] = g_QiSHSBroadSts[ShsInx].RepeaterType[1];
		BroadcastRptType = g_SysSts->BroadSts.BroadcastRptType_iSHS[ShsInx];
	}

	if (AmhsConnectionRo((ST_SubIDStr *)&ID) == TRUE)
	{
		//2017-06-01 TypeMissmatch
		if ( ( ((RepeaterType[0] != HIBYTE(__TYPE_MiBOS_IMHS)) 		   || (RepeaterType[1] != LOBYTE(__TYPE_MiBOS_IMHS))) &&
			   ((RepeaterType[0] != HIBYTE(__TYPE_MiBOS_SMHS)) 		   || (RepeaterType[1] != LOBYTE(__TYPE_MiBOS_SMHS))) &&
			   ((RepeaterType[0] != HIBYTE(__TYPE_MiBOS_SMHS_MPR_DDR)) || (RepeaterType[1] != LOBYTE(__TYPE_MiBOS_SMHS_MPR_DDR))) &&
			   ((RepeaterType[0] != HIBYTE(__TYPE_MiBOS_SMHS_MPR_W))   || (RepeaterType[1] != LOBYTE(__TYPE_MiBOS_SMHS_MPR_W))) ) &&
			 (BroadcastRptType == TRUE) )	
		{
			//Alarm
			g_SysSts->OduSts.TypeMissmatchAlarmCnt++;
			g_SysSts->OduSts.TypeMissmatchNormalCnt = 0;		//Clear
		}
		else	
		{
			//Normal
			g_SysSts->OduSts.TypeMissmatchAlarmCnt = 0;			//Clear
			g_SysSts->OduSts.TypeMissmatchNormalCnt++;
		}
	}
	else	//Alarm
	{
		g_SysSts->OduSts.TypeMissmatchAlarmCnt++;
		g_SysSts->OduSts.TypeMissmatchNormalCnt = 0;		//Clear
	}

	if (g_SysSts->OduSts.TypeMissmatchAlarmCnt > MISSMATCH_CNT)
	{
		g_SysSts->OduSts.TypeMissmatchAlarmCnt = MISSMATCH_CNT+1;
		
		g_IRoSts->TypeMissmatch.RoRcu = ALARM;
	}
	else if (g_SysSts->OduSts.TypeMissmatchNormalCnt > MISSMATCH_CNT)
	{
		g_SysSts->OduSts.TypeMissmatchNormalCnt = MISSMATCH_CNT+1;
		
		g_IRoSts->TypeMissmatch.RoRcu  = NORMAL;
	}
	//2021-09-24 : 10-15
	if ( (g_IRoSts->TypeMissmatch.RoDtuFw == ALARM) ||
		 (g_IRoSts->TypeMissmatch.RoDtuFpga == ALARM) ||
		 (g_IRoSts->TypeMissmatch.RoRcu == ALARM) ||
		 (g_IRoSts->TypeMissmatch.DtuFwNotSupport == ALARM) ||
		 (g_IRoSts->TypeMissmatch.DtuFpgaNotSupport == ALARM) )
	{
		if (g_SysSts->OduSts.TypeMissmatchTotalAlarmCnt++ > MISSMATCH_CNT)
		{
			g_SysSts->OduSts.TypeMissmatchTotalAlarmCnt = MISSMATCH_CNT+1;
			
			g_IRoSts->IRoAlm.TypeMissmatch = ALARM;
		}

		g_SysSts->OduSts.TypeMissmatchTotalNormalCnt = 0;	//Clear
	}
	else
	{
		if (g_SysSts->OduSts.TypeMissmatchTotalNormalCnt++ > MISSMATCH_CNT)
		{
			g_SysSts->OduSts.TypeMissmatchTotalNormalCnt = MISSMATCH_CNT+1;
			
			g_IRoSts->IRoAlm.TypeMissmatch = NORMAL;
		}

		g_SysSts->OduSts.TypeMissmatchTotalAlarmCnt = 0;	//Clear
	}

}
////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////


		//2018-05-29 2018 PNCR	//2018-01-19

INT8U Response_Table(ST_ProtocolPtr *nPtr)
{
	INT8U TblID = 0;//, tIndex = 0;
	INT8U Comm = 0, i = 0;
	INT8U SendTableData[70];

	ST_WRCSFrame * Recv = &nPtr->WRCSRecv;
	ST_BodyFrame *rBodyFrame = &Recv->BodyFrame[0];
	
	Comm = rBodyFrame->Command;
	TblID = rBodyFrame->SubData[0];

	if( (retTableIndex(TblID)) == FALSE) return FALSE;

	g_SysSts->TableSubID0 = rBodyFrame->SubID[0];
	g_SysSts->TableSubID1 = rBodyFrame->SubID[1];
	g_SysSts->TableSubID2 = rBodyFrame->SubID[2];
	g_SysSts->TableComm = Comm;
	g_SysSts->TableIndex = TblID;
	
	if(Comm == TableSetQue)
	{
		rBodyFrame->SubData[0] = PAU_Tx0AttnTableIIndex;
		switch(TblID)
		{
			case Index_FwdAttn_2G_Lte08_S:
			{
				//TableDataChange(0, (INT8U *)rBodyFrame->SubData, (INT8U *)SendTableData);		//0 = 0dB Start
				memcpy(SendTableData, (INT8U *)&rBodyFrame->SubData[0], 67);		//Index + 0~31.5dB = 65, total Num, Start Value
				g_AmpPtr[PAU_2G_LTE08_S_INX].AMPSend.debug_st = ON; 
				g_AmpPtr[PAU_2G_LTE08_S_INX].SendNodeType = NP_AMP_SISO;
				for ( i = 0; i < 4; i++) g_AmpPtr[PAU_2G_LTE08_S_INX].ip[i] = g_IRoSts->FpgaIP[DTU_SISO][i];
				AMP_ProDataAckTx(PAU_2G_LTE08_S_INX, 0, SendTableData, rBodyFrame->SubLength, Comm+0x0F, &g_AmpPtr[PAU_2G_LTE08_S_INX]);
			}
			break;
			case Index_FwdAttn_Lte18_S:
			{
				//TableDataChange(0, (INT8U *)rBodyFrame->SubData, (INT8U *)SendTableData);		//0 = 0dB Start
				memcpy(SendTableData, (INT8U *)&rBodyFrame->SubData[0], 67);		//Index + 0~31.5dB = 65, total Num, Start Value
				g_AmpPtr[PAU_LTE18_S_INX].AMPSend.debug_st = ON; 
				g_AmpPtr[PAU_LTE18_S_INX].SendNodeType = NP_AMP_SISO;
				for ( i = 0; i < 4; i++) g_AmpPtr[PAU_LTE18_S_INX].ip[i] = g_IRoSts->FpgaIP[DTU_SISO][i];
				AMP_ProDataAckTx(PAU_LTE18_S_INX, 0, SendTableData, rBodyFrame->SubLength, Comm+0x0F, &g_AmpPtr[PAU_LTE18_S_INX]);
			}
			break;
			case Index_FwdAttn_WLTE21_S:
			{
				//TableDataChange(0, (INT8U *)rBodyFrame->SubData, (INT8U *)SendTableData);		//0 = 0dB Start
				memcpy(SendTableData, (INT8U *)&rBodyFrame->SubData[0], 67);		//Index + 0~31.5dB = 65, total Num, Start Value
				g_AmpPtr[PAU_WLTE21_S_INX].AMPSend.debug_st = ON; 
				g_AmpPtr[PAU_WLTE21_S_INX].SendNodeType = NP_AMP_SISO;
				for ( i = 0; i < 4; i++) g_AmpPtr[PAU_WLTE21_S_INX].ip[i] = g_IRoSts->FpgaIP[DTU_SISO][i];
				AMP_ProDataAckTx(PAU_WLTE21_S_INX, 0, SendTableData, rBodyFrame->SubLength, Comm+0x0F, &g_AmpPtr[PAU_WLTE21_S_INX]);
			}
			break;
			case Index_FwdAttn_LTE26_S:
			{
				//TableDataChange(0, (INT8U *)rBodyFrame->SubData, (INT8U *)SendTableData);		//0 = 0dB Start
				memcpy(SendTableData, (INT8U *)&rBodyFrame->SubData[0], 67);		//Index + 0~31.5dB = 65, total Num, Start Value
				g_AmpPtr[PAU_LTE26_S_INX].AMPSend.debug_st = ON; 
				g_AmpPtr[PAU_LTE26_S_INX].SendNodeType = NP_AMP_SISO;
				for ( i = 0; i < 4; i++) g_AmpPtr[PAU_LTE26_S_INX].ip[i] = g_IRoSts->FpgaIP[DTU_SISO][i];
				AMP_ProDataAckTx(PAU_LTE26_S_INX, 0, SendTableData, rBodyFrame->SubLength, Comm+0x0F, &g_AmpPtr[PAU_LTE26_S_INX]);
			}
			break;			
			
			case Index_FwdAttn_Lte08_M:
			{
				//TableDataChange(0, (INT8U *)rBodyFrame->SubData, (INT8U *)SendTableData);		//0 = 0dB Start
				memcpy(SendTableData, (INT8U *)&rBodyFrame->SubData[0], 67);		//Index + 0~31.5dB = 65, total Num, Start Value
				g_AmpPtr[PAU_LTE08_M_INX].AMPSend.debug_st = ON; 
				g_AmpPtr[PAU_LTE08_M_INX].SendNodeType = NP_AMP_MIMO;
				for ( i = 0; i < 4; i++) g_AmpPtr[PAU_LTE08_M_INX].ip[i] = g_IRoSts->FpgaIP[DTU_MIMO][i];
				AMP_ProDataAckTx(PAU_LTE08_M_INX, 0, SendTableData, rBodyFrame->SubLength, Comm+0x0F, &g_AmpPtr[PAU_LTE08_M_INX]);
			}
			break;
			case Index_FwdAttn_Lte18_M:
			{
				//TableDataChange(0, (INT8U *)rBodyFrame->SubData, (INT8U *)SendTableData);		//0 = 0dB Start
				memcpy(SendTableData, (INT8U *)&rBodyFrame->SubData[0], 67);		//Index + 0~31.5dB = 65, total Num, Start Value
				g_AmpPtr[PAU_LTE18_M_INX].AMPSend.debug_st = ON; 
				g_AmpPtr[PAU_LTE18_M_INX].SendNodeType = NP_AMP_MIMO;
				for ( i = 0; i < 4; i++) g_AmpPtr[PAU_LTE18_M_INX].ip[i] = g_IRoSts->FpgaIP[DTU_MIMO][i];
				AMP_ProDataAckTx(PAU_LTE18_M_INX, 0, SendTableData, rBodyFrame->SubLength, Comm+0x0F, &g_AmpPtr[PAU_LTE18_M_INX]);
			}
			break;
			case Index_FwdAttn_WLTE21_M:
			{
				//TableDataChange(0, (INT8U *)rBodyFrame->SubData, (INT8U *)SendTableData);		//0 = 0dB Start
				memcpy(SendTableData, (INT8U *)&rBodyFrame->SubData[0], 67);		//Index + 0~31.5dB = 65, total Num, Start Value
				g_AmpPtr[PAU_WLTE21_M_INX].AMPSend.debug_st = ON; 
				g_AmpPtr[PAU_WLTE21_M_INX].SendNodeType = NP_AMP_MIMO;
				for ( i = 0; i < 4; i++) g_AmpPtr[PAU_WLTE21_M_INX].ip[i] = g_IRoSts->FpgaIP[DTU_MIMO][i];
				AMP_ProDataAckTx(PAU_WLTE21_M_INX, 0, SendTableData, rBodyFrame->SubLength, Comm+0x0F, &g_AmpPtr[PAU_WLTE21_M_INX]);
			}
			break;	
			case Index_FwdAttn_LTE26_M:
			{
				//TableDataChange(0, (INT8U *)rBodyFrame->SubData, (INT8U *)SendTableData);		//0 = 0dB Start
				memcpy(SendTableData, (INT8U *)&rBodyFrame->SubData[0], 67);		//Index + 0~31.5dB = 65, total Num, Start Value
				g_AmpPtr[PAU_LTE26_M_INX].AMPSend.debug_st = ON; 
				g_AmpPtr[PAU_LTE26_M_INX].SendNodeType = NP_AMP_MIMO;
				for ( i = 0; i < 4; i++) g_AmpPtr[PAU_LTE26_M_INX].ip[i] = g_IRoSts->FpgaIP[DTU_MIMO][i];
				AMP_ProDataAckTx(PAU_LTE26_M_INX, 0, SendTableData, rBodyFrame->SubLength, Comm+0x0F, &g_AmpPtr[PAU_LTE26_M_INX]);
			}			
			break;		
			
		}
	}
	else if(Comm == TableStsQue)
	{
		rBodyFrame->SubData[0] = PAU_Tx0AttnTableIIndex;
		switch(TblID)
		{		
			case Index_FwdAttn_2G_Lte08_S:
			{
				g_AmpPtr[PAU_2G_LTE08_S_INX].AMPSend.debug_st = ON; 
				g_AmpPtr[PAU_2G_LTE08_S_INX].SendNodeType = NP_AMP_SISO;
				for ( i = 0; i < 4; i++) g_AmpPtr[PAU_2G_LTE08_S_INX].ip[i] = g_IRoSts->FpgaIP[DTU_SISO][i];
				AMP_ProDataAckTx(PAU_2G_LTE08_S_INX, 0, (INT8U *)&rBodyFrame->SubData, rBodyFrame->SubLength, Comm+0x0D, &g_AmpPtr[PAU_2G_LTE08_S_INX]);
			}
			break;
			case Index_FwdAttn_Lte18_S:
			{
				g_AmpPtr[PAU_LTE18_S_INX].AMPSend.debug_st = ON; 
				g_AmpPtr[PAU_LTE18_S_INX].SendNodeType = NP_AMP_SISO;
				for ( i = 0; i < 4; i++) g_AmpPtr[PAU_LTE18_S_INX].ip[i] = g_IRoSts->FpgaIP[DTU_SISO][i];
				AMP_ProDataAckTx(PAU_LTE18_S_INX, 0, (INT8U *)&rBodyFrame->SubData, rBodyFrame->SubLength, Comm+0x0D, &g_AmpPtr[PAU_LTE18_S_INX]);
			}
			break;
			case Index_FwdAttn_WLTE21_S:
			{
				g_AmpPtr[PAU_WLTE21_S_INX].AMPSend.debug_st = ON; 
				g_AmpPtr[PAU_WLTE21_S_INX].SendNodeType = NP_AMP_SISO;
				for ( i = 0; i < 4; i++) g_AmpPtr[PAU_WLTE21_S_INX].ip[i] = g_IRoSts->FpgaIP[DTU_SISO][i];
				AMP_ProDataAckTx(PAU_WLTE21_S_INX, 0, (INT8U *)&rBodyFrame->SubData, rBodyFrame->SubLength, Comm+0x0D, &g_AmpPtr[PAU_WLTE21_S_INX]);
			}
			break;
			case Index_FwdAttn_LTE26_S:
			{
				g_AmpPtr[PAU_LTE26_S_INX].AMPSend.debug_st = ON; 
				g_AmpPtr[PAU_LTE26_S_INX].SendNodeType = NP_AMP_SISO;
				for ( i = 0; i < 4; i++) g_AmpPtr[PAU_LTE26_S_INX].ip[i] = g_IRoSts->FpgaIP[DTU_SISO][i];
				AMP_ProDataAckTx(PAU_LTE26_S_INX, 0, (INT8U *)&rBodyFrame->SubData, rBodyFrame->SubLength, Comm+0x0D, &g_AmpPtr[PAU_LTE26_S_INX]);
			}
			break;			
			
			case Index_FwdAttn_Lte08_M:
			{
				g_AmpPtr[PAU_LTE08_M_INX].AMPSend.debug_st = ON; 
				g_AmpPtr[PAU_LTE08_M_INX].SendNodeType = NP_AMP_MIMO;
				for ( i = 0; i < 4; i++) g_AmpPtr[PAU_LTE08_M_INX].ip[i] = g_IRoSts->FpgaIP[DTU_MIMO][i];
				AMP_ProDataAckTx(PAU_LTE08_M_INX, 0, (INT8U *)&rBodyFrame->SubData, rBodyFrame->SubLength, Comm+0x0D, &g_AmpPtr[PAU_LTE08_M_INX]);
			}
			break;
			case Index_FwdAttn_Lte18_M:
			{
				g_AmpPtr[PAU_LTE18_M_INX].AMPSend.debug_st = ON; 
				g_AmpPtr[PAU_LTE18_M_INX].SendNodeType = NP_AMP_MIMO;
				for ( i = 0; i < 4; i++) g_AmpPtr[PAU_LTE18_M_INX].ip[i] = g_IRoSts->FpgaIP[DTU_MIMO][i];
				AMP_ProDataAckTx(PAU_LTE18_M_INX, 0, (INT8U *)&rBodyFrame->SubData, rBodyFrame->SubLength, Comm+0x0D, &g_AmpPtr[PAU_LTE18_M_INX]);
			}
			break;
			case Index_FwdAttn_WLTE21_M:
			{
				g_AmpPtr[PAU_WLTE21_M_INX].AMPSend.debug_st = ON; 
				g_AmpPtr[PAU_WLTE21_M_INX].SendNodeType = NP_AMP_MIMO;
				for ( i = 0; i < 4; i++) g_AmpPtr[PAU_WLTE21_M_INX].ip[i] = g_IRoSts->FpgaIP[DTU_MIMO][i];
				AMP_ProDataAckTx(PAU_WLTE21_M_INX, 0, (INT8U *)&rBodyFrame->SubData, rBodyFrame->SubLength, Comm+0x0D, &g_AmpPtr[PAU_WLTE21_M_INX]);
			}
			break;	
			case Index_FwdAttn_LTE26_M:
			{
				g_AmpPtr[PAU_LTE26_M_INX].AMPSend.debug_st = ON; 
				g_AmpPtr[PAU_LTE26_M_INX].SendNodeType = NP_AMP_MIMO;
				for ( i = 0; i < 4; i++) g_AmpPtr[PAU_LTE26_M_INX].ip[i] = g_IRoSts->FpgaIP[DTU_MIMO][i];
				AMP_ProDataAckTx(PAU_LTE26_M_INX, 0, (INT8U *)&rBodyFrame->SubData, rBodyFrame->SubLength, Comm+0x0D, &g_AmpPtr[PAU_LTE26_M_INX]);
			}			
			break;				
		}
	}

	return TRUE;
}

INT8S retTableIndex(INT8U tindex)
{
	switch(tindex)
	{
		case Index_FwdAttn_2G_Lte08_S: 	return TRUE;
		case Index_FwdAttn_Lte08_M: 	return TRUE;
		case Index_FwdAttn_Lte18_S: 	return TRUE;
		case Index_FwdAttn_Lte18_M: 	return TRUE;
		case Index_FwdAttn_WLTE21_S: 	return TRUE;
		case Index_FwdAttn_WLTE21_M: 	return TRUE;
		case Index_FwdAttn_LTE26_S: 	return TRUE;
		case Index_FwdAttn_LTE26_M: 	return TRUE;
	}

	return FALSE;
}
#define TEMP_TALBE_DATA_MAX 	64	//2018-01-19		23		//data23	
void TableDataChange(INT8S InitTemp, INT8U *SrcData,INT8U *ChangeData)
{
	INT8U i = 0;
	//INT8U Data[TEMP_TALBE_DATA_MAX+2];

	if (SrcData[2] > TEMP_TALBE_DATA_MAX) SrcData[2] = TEMP_TALBE_DATA_MAX;
	

	ChangeData[0] = SrcData[0];	//Index
	ChangeData[1] = InitTemp;		//기준값
	ChangeData[2] = SrcData[2];		//갯수

	for (i = 0; i < SrcData[2]; i++)
	{
		ChangeData[i+3] = SrcData[((SrcData[2]+3)-1) - i];			//Index1 +기준값1 + 갯수1 + Data23
	}
}

  //2018-11-05 WaveAmp issue Att

void AttCtrlBackup(INT8U AmpInx, INT8U AmpVal)
{
	if (AmpInx >= PAU_MAX) return;

	switch(AmpInx)
	{
		case PAU_WLTE21_S_INX:
			g_IRoSts->CtrlFwdOutAttn_WLte21_S = AmpVal;
			WriteEEprom(AmpAttCtrlBp+AmpInx, AmpVal);
		break;
		case PAU_2G_LTE08_S_INX:
			g_IRoSts->CtrlFwdOutAttn_2G_Lte08_S = AmpVal; 
			WriteEEprom(AmpAttCtrlBp+AmpInx, AmpVal);
		break;
		case PAU_LTE18_S_INX:
			g_IRoSts->CtrlFwdOutAttn_Lte18_S = AmpVal; 
			WriteEEprom(AmpAttCtrlBp+AmpInx, AmpVal);
		break;
		case PAU_LTE26_S_INX:
			g_IRoSts->CtrlFwdOutAttn_Lte26_20M_10M_S = AmpVal; 
			WriteEEprom(AmpAttCtrlBp+AmpInx, AmpVal);
		break;
		case PAU_WLTE21_M_INX:
			g_IRoSts->CtrlFwdOutAttn_WLte21_M = AmpVal; 
			WriteEEprom(AmpAttCtrlBp+AmpInx, AmpVal);
		break;
		case PAU_LTE08_M_INX:
			g_IRoSts->CtrlFwdOutAttn_Lte08_M = AmpVal; 
			WriteEEprom(AmpAttCtrlBp+AmpInx, AmpVal);
		break;
		case PAU_LTE18_M_INX:
			g_IRoSts->CtrlFwdOutAttn_Lte18_M = AmpVal; 
			WriteEEprom(AmpAttCtrlBp+AmpInx, AmpVal);
		break;
		case PAU_LTE26_M_INX:
			g_IRoSts->CtrlFwdOutAttn_Lte26_20M_10M_M = AmpVal; 
			WriteEEprom(AmpAttCtrlBp+AmpInx, AmpVal);
		break;
	}

	g_SysSts->AmpSts.AttInitBackupChk[AmpInx] = FALSE;			//2018-11-05 WaveAmp issue Att,		First Attn Val No Backup
	g_SysSts->AmpSts.AttInitCtrlChk[AmpInx] = FALSE;			//Amp Reset, Download, RCU Reset 	Att Compare No Ctrl

	if (DebugCheckFunc(DEBUG_3TH_AMP_ATT, DEBUG_2ND_TX_ENABLE)) 
		fw_dbgfl( D_ERR, VT_MAGENTA "[%s]Flag[%d,%d], att[%d]\n" VT_END, 
							Amp_str(AmpInx),g_SysSts->AmpSts.AttInitCtrlChk[AmpInx], g_SysSts->AmpSts.AttInitBackupChk[AmpInx], AmpVal);	
	
}

void InitAttBackupCtrl(INT8U AmpInx, INT8U AmpVal)
{
	INT8U BackAttVal = 0;
	INT8U CtrlFlag = FALSE;
	if (AmpInx >= PAU_MAX) return;

	if (AttBpNoCheck() == TRUE) return;
	
	if (g_SysSts->AmpSts.AttInitBackupChk[AmpInx] == TRUE)
	{
		AttCtrlBackup(AmpInx, AmpVal);
		WriteEEprom(InitAmpAttChkBp+AmpInx, 0x5A);			//First Check Compelte
	}
	else //2018-11-06 //박순형 요청 상시 설정값으로 제어 AMP값 틀릴 시 if (g_SysSts->AmpSts.AttInitCtrlChk[AmpInx] == TRUE)		//Amp Reset, Download, RCU Reset Once Att Compare Ctrl
	{
		if (AmpUseFlagReturnFunc(AmpInx) == _USE)
		{
			switch(AmpInx)
			{
				case PAU_WLTE21_S_INX:
					if (g_IRoSts->CtrlFwdOutAttn_WLte21_S != AmpVal)
					{
						BackAttVal = g_IRoSts->CtrlFwdOutAttn_WLte21_S;
						CtrlFlag = TRUE;
					}
				break;
				case PAU_2G_LTE08_S_INX:
					if (g_IRoSts->CtrlFwdOutAttn_2G_Lte08_S != AmpVal)
					{
						BackAttVal = g_IRoSts->CtrlFwdOutAttn_2G_Lte08_S;
						CtrlFlag = TRUE;
					}				
				break;
				case PAU_LTE18_S_INX:
					if (g_IRoSts->CtrlFwdOutAttn_Lte18_S != AmpVal)
					{
						BackAttVal = g_IRoSts->CtrlFwdOutAttn_Lte18_S;
						CtrlFlag = TRUE;
					}						
				break;
				case PAU_LTE26_S_INX:
					if (g_IRoSts->CtrlFwdOutAttn_Lte26_20M_10M_S != AmpVal)
					{
						BackAttVal = g_IRoSts->CtrlFwdOutAttn_Lte26_20M_10M_S;
						CtrlFlag = TRUE;
					}					
				break;
				case PAU_WLTE21_M_INX:
					if (g_IRoSts->CtrlFwdOutAttn_WLte21_M != AmpVal)
					{
						BackAttVal = g_IRoSts->CtrlFwdOutAttn_WLte21_M;
						CtrlFlag = TRUE;
					}
				break;
				case PAU_LTE08_M_INX:
					if (g_IRoSts->CtrlFwdOutAttn_Lte08_M != AmpVal)
					{
						BackAttVal = g_IRoSts->CtrlFwdOutAttn_Lte08_M;
						CtrlFlag = TRUE;
					}				
				break;
				case PAU_LTE18_M_INX:
					if (g_IRoSts->CtrlFwdOutAttn_Lte18_M != AmpVal)
					{
						BackAttVal = g_IRoSts->CtrlFwdOutAttn_Lte18_M;
						CtrlFlag = TRUE;
					}						
				break;
				case PAU_LTE26_M_INX:
					if (g_IRoSts->CtrlFwdOutAttn_Lte26_20M_10M_M != AmpVal)
					{
						BackAttVal = g_IRoSts->CtrlFwdOutAttn_Lte26_20M_10M_M;
						CtrlFlag = TRUE;
					}					
				break;
			}		

			if (CtrlFlag == TRUE)
			{
				g_PauCtrl[AmpInx].Amp_TRxPath.Tx0Attn = BackAttVal;
				g_PauCtrl[AmpInx].Amp_TRxPath.Flag.Tx0Attn = AmpUseFlagReturnFunc(AmpInx);
				g_SysSts->AmpSts.AttInitCtrlChk[AmpInx] = FALSE;	//Amp Reset, Download, RCU Reset Once Att Compare Ctrl	Clear
			}
			else
			{
				g_SysSts->AmpSts.AttInitCtrlChk[AmpInx] = FALSE;	//Amp Reset, Download, RCU Reset Once Att Compare Ctrl	Clear
			}
		}
	}

	if (DebugCheckFunc(DEBUG_3TH_AMP_ATT, DEBUG_2ND_TX_ENABLE)) 
		fw_dbgfl( D_ERR, VT_GREEN "[%s]Flag[%d,%d,%d], att[%d,%d]\n" VT_END, 
							Amp_str(AmpInx),g_SysSts->AmpSts.AttInitCtrlChk[AmpInx], g_SysSts->AmpSts.AttInitBackupChk[AmpInx], CtrlFlag, BackAttVal, AmpVal);	
}




 
int BootDownload(void)
{

	int nReturn = ERR_FAIL;
	
	char BootStrapFileName [PATH_NAME_SIZE_MAX] = {0x00,};
	char UbootFileName [PATH_NAME_SIZE_MAX] = {0x00,};
	char DstPath [PATH_NAME_SIZE_MAX] = {0x00,};
	char SrcPath [PATH_NAME_SIZE_MAX] = {0x00,};

	INT8U BootStrapFileExist = FALSE;
	INT8U UbootFileExist = FALSE;
	int   BootStrapDlResult = ERR_FAIL;
	int   UbootDlResult = ERR_FAIL;


	//Download Path  DOWNLOAD_UBOOT_UNZIP_PATH -> DOWNLOAD_PATH
	snprintf( DstPath, sizeof(DstPath), "%s", DOWNLOAD_PATH );
	snprintf( SrcPath, sizeof(SrcPath), "%s", DOWNLOAD_UBOOT_UNZIP_PATH );

	//BootStrap File Check
	snprintf( BootStrapFileName, sizeof(BootStrapFileName), "%s/%s", DOWNLOAD_UBOOT_UNZIP_PATH, BOOTSTRAP_FILE );
	if ( ERR_FAIL == is_exist_file( BootStrapFileName ) )
		BootStrapFileExist = FALSE;
	else
	{
		sys_cp( DstPath, SrcPath, BOOTSTRAP_FILE, 0);
		if ( ERR_FAIL == is_exist_file( BootStrapFileName ) )
		{
			BootStrapFileExist = FALSE;
		}
		else
		{
			BootStrapFileExist = TRUE;
		}
	}

	//U-BOOT File Check
	snprintf( UbootFileName, sizeof(UbootFileName), "%s/%s", DOWNLOAD_PATH, UBOOT_FILE );
	if ( ERR_FAIL == is_exist_file( UbootFileName ) )
		UbootFileExist = FALSE;
	else
		UbootFileExist = TRUE;
/*
	else
	{
		sys_cp( DstPath, SrcPath, UBOOT_FILE, 0);
		if ( ERR_FAIL == is_exist_file( UbootFileName ) )
		{
			UbootFileExist = FALSE;
		}
		else
		{
			UbootFileExist = TRUE;
		}	
	}
*/

	fw_dbgf(D_INFO, VT_GREEN "BootStrap File Exist[%d]\n" VT_END, BootStrapFileExist);
	fw_dbgf(D_INFO, VT_GREEN "UbootFile File Exist[%d]\n" VT_END, UbootFileExist);


	if ( (BootStrapFileExist == TRUE) && (UbootFileExist == TRUE) )
	{

		fw_dbg( D_INFO, "========================================\n" );
		fw_dbg( D_INFO, " BootStrap Fusing Start ... \n" );
		fw_dbg( D_INFO, "========================================\n" );

		BootStrapDlResult = update_BootStrap( BOOTSTRAP_FILE );
		if ( ERR_FAIL == BootStrapDlResult)
			fw_dbgf(D_INFO, VT_RED "BootStrap Download Fail\n" VT_END);
		else
			fw_dbgf(D_INFO, VT_GREEN "BootStrap Download Success\n" VT_END);

		fw_dbg( D_INFO, "\n" );
		fw_dbg( D_INFO, "========================================\n" );
		fw_dbg( D_INFO, " BootStrap Fusing End \n" );
		fw_dbg( D_INFO, "========================================\n" );

		if ( ERR_SUCCESS == BootStrapDlResult)
		{
			fw_dbg( D_INFO, "\n" );
			fw_dbg( D_INFO, "========================================\n" );
			fw_dbg( D_INFO, " UBoot Fusing Start ... \n" );
			fw_dbg( D_INFO, "========================================\n" );

			UbootDlResult = update_UBoot( UBOOT_FILE );
			if ( ERR_FAIL == UbootDlResult)
				fw_dbgf(D_INFO, VT_RED "UBoot Download Fail\n" VT_END);
			else
				fw_dbgf(D_INFO, VT_GREEN "UBoot Download Success\n" VT_END);

			fw_dbg( D_INFO, "\n" );
			fw_dbg( D_INFO, "========================================\n" );
			fw_dbg( D_INFO, " UBoot Fusing End \n" );
			fw_dbg( D_INFO, "========================================\n" );
		}


		if ( ( ERR_SUCCESS == BootStrapDlResult) && ( ERR_SUCCESS == BootStrapDlResult) )
		{
			
#ifdef NEVER
			while(1)
			{
				fw_dbgf(D_INFO, VT_GREEN "HW Watchdo Disable\n" VT_END);
				/*  HW Watchdog Disable */
				system_cmd( "echo none > /sys/class/leds/ds2/trigger" );

				sys_sleep(1000);
			}
#endif /* NEVER */

			nReturn = ERR_SUCCESS;

		}
	}
	else if (UbootFileExist == TRUE)
	{
		nReturn = ERR_FAIL;
	}
	else	// BootStrapFile Only X
	{
		nReturn = ERR_FAIL;
	}


	return nReturn;
}



INT16U get_file_crc(const char *filename) 
{ 
	FILE *fp = NULL; 
	char buffer[4096] = {0x00,}; 
	int  size; 
	INT16U crc = 0x0000; 
	errno = 0; 

	if((fp = fopen(filename, "r")) == NULL) 
	{ 
		return -1; 
	} 

	while((size = fread(buffer, 1, 4096, fp)) > 0) 
	{ 
		crc = Crc16Calc((INT8U *)buffer, size, crc); 
	} 

	fclose(fp); 

	return crc; 
}


int get_bootfile_crc(const char *filename, INT16U *BootStarpCrc, INT16U *UbootCrc) 
{ 
	FILE *fp = NULL; 
	char buffer[100] = {0x00,}; 
	int  size; 
	errno = 0; 

	if((fp = fopen(filename, "r")) == NULL) 
	{ 
		return -1; 
	} 

	size = fread(buffer, 1, 4, fp);

	if (size == 4)		//CRC Bootstrap 2Byte, U-BOOT 2Byte
	{ 
		*BootStarpCrc = (buffer[0] << 8) | buffer[1];
		*UbootCrc     = (buffer[2] << 8) | buffer[3];
	} 
	fclose(fp); 

	fw_dbgf(D_INFO, VT_BLUE "BootStarpCrc[0x%04X], UbootCrc[0x%04X]  [0x%02X,0x%02X,0x%02X,0x%02X]\n" VT_END, *BootStarpCrc, *UbootCrc, buffer[0], buffer[1], buffer[2], buffer[3]);

	return size; 
}



int BootFileCrcCheck(void)
{

	int nReturn = ERR_FAIL;
	
	char BootStrapFileName [PATH_NAME_SIZE_MAX] = {0x00,};
	char UbootFileName [PATH_NAME_SIZE_MAX] = {0x00,};
	char CrcFileName [PATH_NAME_SIZE_MAX] = {0x00,};
	char DstPath [PATH_NAME_SIZE_MAX] = {0x00,};
	char SrcPath [PATH_NAME_SIZE_MAX] = {0x00,};

	INT8U BootStrapFileExist = FALSE;
	INT8U UbootFileExist = FALSE;
	INT8U CrcFileExist = FALSE;
	int   BootStrapDlResult = ERR_FAIL;
	int   UbootDlResult = ERR_FAIL;
//	INT16U Crc = 0x0000;
//	int   fd = -1;
//	size_t FileSize = 0;
	int CrcInfor = 0;
	INT16U BootStarpCrc = 0x0000;
	INT16U UbootCrc = 0x0000;
	INT16U BootStarpCalCrc = 0x0000;
	INT16U UbootCalCrc = 0x0000;

	//Download Path  DOWNLOAD_UBOOT_UNZIP_PATH -> DOWNLOAD_PATH
	snprintf( DstPath, sizeof(DstPath), "%s", DOWNLOAD_PATH );
	snprintf( SrcPath, sizeof(SrcPath), "%s", DOWNLOAD_UBOOT_UNZIP_PATH );
	

	//CRC File Check
	snprintf( CrcFileName, sizeof(CrcFileName), "%s/%s", DOWNLOAD_UBOOT_UNZIP_PATH, CRC_FILE );
	if ( ERR_FAIL == is_exist_file( CrcFileName ) )
		CrcFileExist = FALSE;
	else
		CrcFileExist = TRUE;

	if (CrcFileExist == TRUE)
	{
		CrcInfor = get_bootfile_crc(CrcFileName, &BootStarpCrc, &UbootCrc );
		fw_dbgf(D_INFO, VT_CYAN "File CRC Information BootStarpCrc[0x%04X], UbootCrc[0x%04X]\n" VT_END, BootStarpCrc, UbootCrc, CrcInfor);
	}


	//BootStrap File Check
	snprintf( BootStrapFileName, sizeof(BootStrapFileName), "%s/%s", DOWNLOAD_UBOOT_UNZIP_PATH, BOOTSTRAP_FILE );
	if ( ERR_FAIL == is_exist_file( BootStrapFileName ) )
		BootStrapFileExist = FALSE;
	else
	{
		sys_cp( DstPath, SrcPath, BOOTSTRAP_FILE, 0);
		if ( ERR_FAIL == is_exist_file( BootStrapFileName ) )
		{
			BootStrapFileExist = FALSE;
		}
		else
		{
			BootStrapFileExist = TRUE;
		}
	}
	
	if (BootStrapFileExist)
	{
		BootStarpCalCrc = get_file_crc(BootStrapFileName);
		fw_dbgf(D_INFO, VT_CYAN "BootStrap CRC [0x%04X]\n" VT_END, BootStarpCalCrc);
	}
	

	//U-BOOT File Check
	snprintf( UbootFileName, sizeof(UbootFileName), "%s/%s", DOWNLOAD_PATH, UBOOT_FILE );
	if ( ERR_FAIL == is_exist_file( UbootFileName ) )
		UbootFileExist = FALSE;
	else
		UbootFileExist = TRUE;
/*
	else
	{
		sys_cp( DstPath, SrcPath, UBOOT_FILE, 0);
		if ( ERR_FAIL == is_exist_file( UbootFileName ) )
		{
			UbootFileExist = FALSE;
		}
		else
		{
			UbootFileExist = TRUE;
		}	
	}
 */

	if (UbootFileExist)
	{
		UbootCalCrc = get_file_crc(UbootFileName);
		fw_dbgf(D_INFO, VT_CYAN "U-Boot CRC [0x%04X]\n" VT_END, UbootCalCrc);
	}

	fw_dbgf(D_INFO, VT_GREEN "BootStrap File Exist[%d]\n" VT_END, BootStrapFileExist);
	fw_dbgf(D_INFO, VT_GREEN "UbootFile File Exist[%d]\n" VT_END, UbootFileExist);

	if ( (BootStrapFileExist == TRUE) && 
		 (UbootFileExist == TRUE) &&
		 (BootStarpCrc == BootStarpCalCrc) && 
		 (UbootCrc == UbootCalCrc) )
	{

		fw_dbg( D_INFO, "========================================\n" );
		fw_dbg( D_INFO, " BootStrap Fusing Start ... \n" );
		fw_dbg( D_INFO, "========================================\n" );

		BootStrapDlResult = update_BootStrap( BOOTSTRAP_FILE );
		if ( ERR_FAIL == BootStrapDlResult)
			fw_dbgf(D_INFO, VT_RED "BootStrap Download Fail\n" VT_END);
		else
			fw_dbgf(D_INFO, VT_GREEN "BootStrap Download Success\n" VT_END);

		fw_dbg( D_INFO, "\n" );
		fw_dbg( D_INFO, "========================================\n" );
		fw_dbg( D_INFO, " BootStrap Fusing End \n" );
		fw_dbg( D_INFO, "========================================\n" );

		if ( ERR_SUCCESS == BootStrapDlResult)
		{
			fw_dbg( D_INFO, "\n" );
			fw_dbg( D_INFO, "========================================\n" );
			fw_dbg( D_INFO, " UBoot Fusing Start ... \n" );
			fw_dbg( D_INFO, "========================================\n" );

			UbootDlResult = update_UBoot( UBOOT_FILE );
			if ( ERR_FAIL == UbootDlResult)
				fw_dbgf(D_INFO, VT_RED "UBoot Download Fail\n" VT_END);
			else
				fw_dbgf(D_INFO, VT_GREEN "UBoot Download Success\n" VT_END);

			fw_dbg( D_INFO, "\n" );
			fw_dbg( D_INFO, "========================================\n" );
			fw_dbg( D_INFO, " UBoot Fusing End \n" );
			fw_dbg( D_INFO, "========================================\n" );
		}


		if ( ( ERR_SUCCESS == BootStrapDlResult) && ( ERR_SUCCESS == BootStrapDlResult) )
		{
			
#ifdef NEVER
			while(1)
			{
				fw_dbgf(D_INFO, VT_GREEN "HW Watchdo Disable\n" VT_END);
				/*  HW Watchdog Disable */
				system_cmd( "echo none > /sys/class/leds/ds2/trigger" );

				sys_sleep(1000);
			}
#endif /* NEVER */

			nReturn = ERR_SUCCESS;

		}
	}
	else if (UbootFileExist == TRUE)
	{
		nReturn = ERR_FAIL;
	}
	else	// BootStrapFile Only X
	{
		nReturn = ERR_FAIL;
	}


	return nReturn;
}

/*
void BootDownload(void)
{

	int nReturn = ERR_FAIL;
	
	char BootStrapFileName [PATH_NAME_SIZE_MAX] = {0x00,};
	char UbootFileName [PATH_NAME_SIZE_MAX] = {0x00,};
	char DstPath [PATH_NAME_SIZE_MAX] = {0x00,};
	char SrcPath [PATH_NAME_SIZE_MAX] = {0x00,};

	INT8U BootStrapFileExist = FALSE;
	INT8U UbootFileExist = FALSE;
	int   BootStrapDlResult = ERR_FAIL;
	int   UbootDlResult = ERR_FAIL;


	//Download Path  DOWNLOAD_RCUZIP_UNZIP_PATH -> DOWNLOAD_PATH
	snprintf( DstPath, sizeof(DstPath), "%s", DOWNLOAD_PATH );
	snprintf( SrcPath, sizeof(SrcPath), "%s", DOWNLOAD_RCUZIP_UNZIP_PATH );

	//BootStrap File Check
	snprintf( BootStrapFileName, sizeof(BootStrapFileName), "%s/%s", DOWNLOAD_RCUZIP_UNZIP_PATH, BOOTSTRAP_FILE );
	if ( ERR_FAIL == is_exist_file( BootStrapFileName ) )
		BootStrapFileExist = FALSE;
	else
	{
		sys_cp( DstPath, SrcPath, BOOTSTRAP_FILE, 0);
		if ( ERR_FAIL == is_exist_file( BootStrapFileName ) )
		{
			BootStrapFileExist = FALSE;
		}
		else
		{
			BootStrapFileExist = TRUE;
		}
	}

	//U-BOOT File Check
	snprintf( UbootFileName, sizeof(UbootFileName), "%s/%s", DOWNLOAD_RCUZIP_UNZIP_PATH, UBOOT_FILE );
	if ( ERR_FAIL == is_exist_file( UbootFileName ) )
		UbootFileExist = FALSE;
	else
	{
		sys_cp( DstPath, SrcPath, UBOOT_FILE, 0);
		if ( ERR_FAIL == is_exist_file( UbootFileName ) )
		{
			UbootFileExist = FALSE;
		}
		else
		{
			UbootFileExist = TRUE;
		}	
	}

	fw_dbgf(D_INFO, VT_GREEN "BootStrap File Exist[%d]\n" VT_END, BootStrapFileExist);
	fw_dbgf(D_INFO, VT_GREEN "UbootFile File Exist[%d]\n" VT_END, UbootFileExist);


	if ( (BootStrapFileExist == TRUE) && (UbootFileExist == TRUE) )
	{

		fw_dbg( D_INFO, "========================================\n" );
		fw_dbg( D_INFO, " BootStrap Fusing Start ... \n" );
		fw_dbg( D_INFO, "========================================\n" );

		BootStrapDlResult = update_BootStrap( BOOTSTRAP_FILE );
		if ( ERR_FAIL == BootStrapDlResult)
			fw_dbgf(D_INFO, VT_RED "BootStrap Download Fail\n" VT_END);
		else
			fw_dbgf(D_INFO, VT_GREEN "BootStrap Download Success\n" VT_END);

		fw_dbg( D_INFO, "\n" );
		fw_dbg( D_INFO, "========================================\n" );
		fw_dbg( D_INFO, " BootStrap Fusing End \n" );
		fw_dbg( D_INFO, "========================================\n" );

		if ( ERR_SUCCESS == BootStrapDlResult)
		{
			fw_dbg( D_INFO, "\n" );
			fw_dbg( D_INFO, "========================================\n" );
			fw_dbg( D_INFO, " UBoot Fusing Start ... \n" );
			fw_dbg( D_INFO, "========================================\n" );

			UbootDlResult = update_UBoot( UBOOT_FILE );
			if ( ERR_FAIL == UbootDlResult)
				fw_dbgf(D_INFO, VT_RED "UBoot Download Fail\n" VT_END);
			else
				fw_dbgf(D_INFO, VT_GREEN "UBoot Download Success\n" VT_END);

			fw_dbg( D_INFO, "\n" );
			fw_dbg( D_INFO, "========================================\n" );
			fw_dbg( D_INFO, " UBoot Fusing End \n" );
			fw_dbg( D_INFO, "========================================\n" );
		}


		if ( ( ERR_SUCCESS == BootStrapDlResult) && ( ERR_SUCCESS == BootStrapDlResult) )
		{
			
			while(1)
			{
				fw_dbgf(D_INFO, VT_GREEN "HW Watchdo Disable\n" VT_END);
				// HW Watchdog Disable 
				system_cmd( "echo none > /sys/class/leds/ds2/trigger" );

				sys_sleep(1000);
			}

		}
	}
	else if (UbootFileExist == TRUE)
	{

	}
	else	// BootStrapFile Only X
	{

	}
}
*/


//2020-09-24
INT8U AmpEepRomRead(INT16U EepromInx)
{
	INT8U ReadVal = ENABLE;
	
	ReadVal = ReadEEprom(EepromInx);

	if ((ReadVal == ENABLE) || (ReadVal == DISABLE))
	{

	}
	else	//Invalid
	{
		ReadVal = ENABLE;
		WriteEEprom(EepromInx, ENABLE);
	}

	return ReadVal;
}

void AmpEepRomWrite(INT16U EepromInx)
{
	INT8U ReadVal = ENABLE;
	
	ReadVal = ReadEEprom(EepromInx);

	if (ReadVal != ENABLE) 
		WriteEEprom(EepromInx, ENABLE);
}

//2021-09-24 : 10-15
INT8U NewDtuVersion(void)
{
	INT8U Ret = TRUE;	//DTU New version
	INT8U DtuFwVersion = NORMAL;
	INT8U DtuFpgaVersion = NORMAL;

	if (g_UpNodeSts->BandSelect_Lte21 >= LTE21_BANDSEL_5M_R_CASE_I)		//2021-09-24 : 10-15   2
	{
		if (GetiRoRcuType() == __MiBOS_IRO_MIMO)
		{	
			//DTU Version Recv Check
			if ( (g_SysSts->FpgaVerRecvFlag[DTU_SISO] != TRUE) ||(g_SysSts->DtuFwVerRecvFlag[DTU_SISO] != TRUE) ||
			     (g_SysSts->FpgaVerRecvFlag[DTU_MIMO] != TRUE) ||(g_SysSts->DtuFwVerRecvFlag[DTU_MIMO] != TRUE) )
			{
				return FALSE;
			}
		
			//FPGA SISO
			if (g_IRoSts->SwVer_Fpga1[0] < 21) DtuFpgaVersion = ALARM;
			//FPGA MIMO
			if (g_IRoSts->SwVer_Fpga1_M[0] < 21) DtuFpgaVersion = ALARM;
			
			//DTU FW SISO
			if (g_IRoSts->SwVer_Dtu[0] < 21) DtuFwVersion = ALARM;
			//DTU FW  MIMO
			if (g_IRoSts->SwVer_Dtu_M[0] < 21) DtuFwVersion = ALARM;
		}
		else
		{	
			//DTU Version Recv Check
			if ( (g_SysSts->FpgaVerRecvFlag[DTU_SISO] != TRUE) || (g_SysSts->DtuFwVerRecvFlag[DTU_SISO] != TRUE) )
			{
				return FALSE;
			}	
			//FPGA SISO
			if (g_IRoSts->SwVer_Fpga1[0] < 21) DtuFpgaVersion = ALARM;
			//DTU FW SISO
			if (g_IRoSts->SwVer_Dtu[0] < 21) DtuFwVersion = ALARM;
		}

		if (DtuFpgaVersion == ALARM) g_IRoSts->TypeMissmatch.DtuFpgaNotSupport = ALARM;
		else						 g_IRoSts->TypeMissmatch.DtuFpgaNotSupport = NORMAL;

		if (DtuFwVersion == ALARM)   g_IRoSts->TypeMissmatch.DtuFwNotSupport = ALARM;
		else						 g_IRoSts->TypeMissmatch.DtuFwNotSupport = NORMAL;

		if ( (DtuFpgaVersion == NORMAL) && (DtuFpgaVersion == NORMAL) )	//New Version
		{
			Ret = TRUE;
		}
		else
		{
			Ret = FALSE;
		}
	}
	else			//2021-09-24 : 10-15   2
	{
		g_IRoSts->TypeMissmatch.DtuFwNotSupport = NORMAL;
		g_IRoSts->TypeMissmatch.DtuFpgaNotSupport = NORMAL;
		Ret = TRUE;
	}
	
	return Ret;	
}

//2025 pncr 26-01-07
INT8U Get_EsgModeSts(INT8U AmpInx)
{
	//ESG Mode Enter : TRUE
	INT8U Ret = FALSE;

	switch(AmpInx)
	{
		case PAU_WLTE21_S_INX:
			if ((Get_AmpStandbyModeStep() != AMP_STANDBY_MODE_INIT_CHECK) && (g_IRoSts->AmpStandbyModePath.PAU_LTE21_S == ENABLE)) Ret = TRUE;
			if (g_SysSts->AmpSts.AmdStandbyAmpEnter[AmpInx] == ENABLE) Ret = TRUE;
			//if (g_SysSts->AmpSts.MimoStandbyAmpEnter[AmpInx] == ENABLE) Ret = TRUE;
			if (g_SysSts->AmpSts.CellSleepModeEnter[AmpInx] == ENABLE) Ret = TRUE;
		break; 
		case PAU_2G_LTE08_S_INX:
			if ((Get_AmpStandbyModeStep() != AMP_STANDBY_MODE_INIT_CHECK) && (g_IRoSts->AmpStandbyModePath.PAU_2G_LTE08_S == ENABLE)) Ret = TRUE;
			if (g_SysSts->AmpSts.AmdStandbyAmpEnter[AmpInx] == ENABLE) Ret = TRUE;
			//if (g_SysSts->AmpSts.MimoStandbyAmpEnter[AmpInx] == ENABLE) Ret = TRUE;
			if (g_SysSts->AmpSts.CellSleepModeEnter[AmpInx] == ENABLE) Ret = TRUE;
		break; 
		case PAU_LTE18_S_INX:
			if ((Get_AmpStandbyModeStep() != AMP_STANDBY_MODE_INIT_CHECK) && (g_IRoSts->AmpStandbyModePath.PAU_LTE18_S == ENABLE)) Ret = TRUE;
			if (g_SysSts->AmpSts.AmdStandbyAmpEnter[AmpInx] == ENABLE) Ret = TRUE;
			//if (g_SysSts->AmpSts.MimoStandbyAmpEnter[AmpInx] == ENABLE) Ret = TRUE;
			if (g_SysSts->AmpSts.CellSleepModeEnter[AmpInx] == ENABLE) Ret = TRUE;
		break; 
		case PAU_LTE26_S_INX:
			if ((Get_AmpStandbyModeStep() != AMP_STANDBY_MODE_INIT_CHECK) && (g_IRoSts->AmpStandbyModePath.PAU_LTE26_S == ENABLE)) Ret = TRUE;
			if (g_SysSts->AmpSts.AmdStandbyAmpEnter[AmpInx] == ENABLE) Ret = TRUE;
			//if (g_SysSts->AmpSts.MimoStandbyAmpEnter[AmpInx] == ENABLE) Ret = TRUE;
			if (g_SysSts->AmpSts.CellSleepModeEnter[AmpInx] == ENABLE) Ret = TRUE;
		break; 
		case PAU_WLTE21_M_INX:
			if ((Get_AmpStandbyModeStep() != AMP_STANDBY_MODE_INIT_CHECK) && (g_IRoSts->AmpStandbyModePath.PAU_LTE21_M == ENABLE)) Ret = TRUE;
			if (g_SysSts->AmpSts.AmdStandbyAmpEnter[AmpInx] == ENABLE) Ret = TRUE;
			if (g_SysSts->AmpSts.MimoStandbyAmpEnter[AmpInx] == ENABLE) Ret = TRUE;
			if (g_SysSts->AmpSts.CellSleepModeEnter[AmpInx] == ENABLE) Ret = TRUE;
		break; 
		case PAU_LTE08_M_INX:
			if ((Get_AmpStandbyModeStep() != AMP_STANDBY_MODE_INIT_CHECK) && (g_IRoSts->AmpStandbyModePath.PAU_LTE08_M == ENABLE)) Ret = TRUE;
			if (g_SysSts->AmpSts.AmdStandbyAmpEnter[AmpInx] == ENABLE) Ret = TRUE;
			if (g_SysSts->AmpSts.MimoStandbyAmpEnter[AmpInx] == ENABLE) Ret = TRUE;
			if (g_SysSts->AmpSts.CellSleepModeEnter[AmpInx] == ENABLE) Ret = TRUE;
		break; 
		case PAU_LTE18_M_INX:
			if ((Get_AmpStandbyModeStep() != AMP_STANDBY_MODE_INIT_CHECK) && (g_IRoSts->AmpStandbyModePath.PAU_LTE18_M == ENABLE)) Ret = TRUE;
			if (g_SysSts->AmpSts.AmdStandbyAmpEnter[AmpInx] == ENABLE) Ret = TRUE;
			if (g_SysSts->AmpSts.MimoStandbyAmpEnter[AmpInx] == ENABLE) Ret = TRUE;
			if (g_SysSts->AmpSts.CellSleepModeEnter[AmpInx] == ENABLE) Ret = TRUE;
		break; 
		case PAU_LTE26_M_INX:
			if ((Get_AmpStandbyModeStep() != AMP_STANDBY_MODE_INIT_CHECK) && (g_IRoSts->AmpStandbyModePath.PAU_LTE26_M == ENABLE)) Ret = TRUE;
			if (g_SysSts->AmpSts.AmdStandbyAmpEnter[AmpInx] == ENABLE) Ret = TRUE;
			if (g_SysSts->AmpSts.MimoStandbyAmpEnter[AmpInx] == ENABLE) Ret = TRUE;
			if (g_SysSts->AmpSts.CellSleepModeEnter[AmpInx] == ENABLE) Ret = TRUE;
		break; 
	}

	return Ret;
}
