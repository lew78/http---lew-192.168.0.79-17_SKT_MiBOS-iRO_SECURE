#include "common_header.h"
#include "agent_define.h"
#include "agent_common_header.h"
#include "agent.h"


/*////////////////////////////////////////////////////////////////////////////*/
/*////////////////////////////////////////////////////////////////////////////*/
/*////////////////////////////////////////////////////////////////////////////*/
/* -------------------------------------------------------------------------- */
/* Definition                                                                 */
#define LOCAL_AGENT_NAME  "LIBSystem"
#define D_ITEM            D_LIB_SYSTEM

/* -------------------------------------------------------------------------- */
// Local Function Define
static int Local_Start( ST_QUEUE **);
static int Local_Stop( void );

/* -------------------------------------------------------------------------- */
// External Function Define
int LIBSystem_Setup( ST_QUEUE ** ppQueue)
{
	return Local_Start( ppQueue );
}

int LIBSystem_Release( void )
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
//#define WRCS_ProtocolCheck_DEBUG_USE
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
    fw_dbgf( D_ERR, LOCAL_AGENT_NAME ": " "Queue is NULL. \n" );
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
    fw_dbgf( D_ERR, LOCAL_AGENT_NAME ": " "Init Error. \n" );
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
    fw_dbgf( D_ERR, LOCAL_AGENT_NAME ": " "Failed to call the Release()\n" );
    goto __finally;
}

/*////////////////////////////////////////////////////////////////////////////*/
/*////////////////////////////////////////////////////////////////////////////*/
/* -------------------------------------------------------------------------- */
/* Implement                                                                  */
/* -------------------------------------------------------------------------- */
/*////////////////////////////////////////////////////////////////////////////*/
/*////////////////////////////////////////////////////////////////////////////*/
INT16U AdctoVolt33V(INT16U Data);
int ReadEnvTempTable(INT16U AdcVal);
void AdcReadFunc(void);
void VfdInsertCheck(void);
void RunLedDisplay(void);
/////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////
//KEY
/////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////
void KeyBuzInit (void);
signed char KeyDetecting(void);
INT8U IsKey5Pushed(INT8U DataNum);
INT8U ReadKey5Buffer(void);
void Key5BufferClear(void);

void SimKeyBuzInit (void);
signed char SimKeyDetecting(void);
INT8U SimIsKey5Pushed(INT8U DataNum);
INT8U SimReadKey5Buffer(void);
void SimKey5BufferClear(void);
/////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////
/* -------------------------------------------------------------------------- */
/* External Variables Definition                                              */



/* -------------------------------------------------------------------------- */
/* Local Variables Definition                                                 */
INT8U RunLed = 1;
INT8U CurrVfdInsert = 0xFF;
const char *HUBDefaultMsg1 = "MiBOS iRO BR 0-0"\
							 " Ver 00.00.00 ! "\
							 "MiBOS iRO BR 0-0"\
							 " Ver 00.00.00   ";

/* -------------------------------------------------------------------------- */
/* Local Functions Pre-Definition                                             */



/* -------------------------------------------------------------------------- */
/* Local Functions Definition                                                 */



/* -------------------------------------------------------------------------- */
/* External Functions Definition                                              */

INT16U AdctoVolt33V(INT16U Data)
{
	INT32U RetVal = 0;

	RetVal = (((Data)*3300) / (1 << 10));
    return (INT16U)RetVal;
}

int ReadEnvTempTable(INT16U AdcVal)
{
	INT32S tmpx10 = AdctoVolt33V(AdcVal);
	tmpx10 = (tmpx10 - 500);

	return tmpx10;	
}

void AdcReadFunc(void)
{
	ST_ADC adc;
	int cpu_load_value = 0;
	

	
	if ( TimeOverCheck(TimerADCRead) )
	{
		TimerRegist(TimerADCRead, Time1Sec);

		command( COMMAND_ADC_GET, &adc );
		g_IRoSts->CurrentTemp = (ReadEnvTempTable(adc.ADC[ADC_CH_TEMP]) / 10L) + g_IRoSts->TempOffset;


		cpu_load( &cpu_load_value );
		g_IRoSts->RcuCpuDutyCycle = cpu_load_value;


		if (DebugCheckFunc(DEBUG_3TH_ADC, DEBUG_2ND_TX_ENABLE))
		{
			fw_dbgf( D_INFO, VT_GREEN  "CPU Duty Cycle = %d \n" VT_END, cpu_load_value);
			fw_dbgf( D_INFO, VT_YELLOW "ADC[0] = %d, %d 'C \n" VT_END, adc.ADC[ADC_CH_TEMP ], (ReadEnvTempTable(adc.ADC[ADC_CH_TEMP]) / 10L));
			fw_dbgf( D_INFO, VT_YELLOW "ADC[1] = %d, %4.2f V\n" VT_END, adc.ADC[ADC_CH_3_3VD], (adc.ADC[ADC_CH_3_3VD]*6.6)/1023. );
			fw_dbgf( D_INFO, VT_YELLOW "ADC[2] = %d, %4.2f V\n" VT_END, adc.ADC[ADC_CH_1_0VD], (adc.ADC[ADC_CH_1_0VD]*3.3)/1023. );
			fw_dbgf( D_INFO, VT_YELLOW "ADC[3] = %d, %4.2f V\n" VT_END, adc.ADC[ADC_CH_5_6VA], (adc.ADC[ADC_CH_5_6VA]*6.6)/1023. );
		}		
#ifdef NEVER
		fw_dbgf( D_INFO, "CPU Duty Cycle[0] = %d \n", cpu_load_value);
		fw_dbgf( D_INFO, "ADC[0] = %d \n", adc.ADC[ADC_CH_TEMP ]);
		fw_dbgf( D_INFO, "ADC[1] = %d \n", adc.ADC[ADC_CH_3_3VD]);
		fw_dbgf( D_INFO, "ADC[2] = %d \n", adc.ADC[ADC_CH_1_0VD]);
		fw_dbgf( D_INFO, "ADC[3] = %d \n", adc.ADC[ADC_CH_5_6VA]);
#endif /* NEVER */

	
	}
	
}

void VfdInsertCheck(void)
{
	int VfdInsertVal = IO_HIGH;
	INT8S KeyVal = -1;

	if (TimeOverCheck(TimerKeyDet))
	{
		TimerRegist(TimerKeyDet, Time10mSec);	
		KeyVal = KeyDetecting();
		SimKeyDetecting();
		if ((KeyVal == keyMENU) || (KeyVal == keyUP) || (KeyVal == keyDOWN) || (KeyVal == keyENTR) || (KeyVal == keyESC))
		{
			StsCheckConnectionSet(TRUE);
			TimerRegist(TimerStsCheck, Time1Sec*(60*10L));
		}	
	}

	if (!TimeOverCheck(TimerVfdWriting)) return;
	TimerRegist(TimerVfdWriting, Time10mSec*4);//Time100mSec*1);
	
	VfdInsertVal = Get_GPIO(VFD_INSERT);

	//fw_dbgf( D_TH_CK, VT_BLUE "VfdInsertVal[%d] \n" VT_END, VfdInsertVal);

	if (VfdInsertVal == IO_LOW)	//VFD Insert
	{
		if (CurrVfdInsert != VfdInsertVal)
		{
			CurrVfdInsert = VfdInsertVal;
			Set_GPIO(VFD_PWR_EN, IO_HIGH);		//Pwr ON
			sys_sleep(500);
			LcdInit(0, VFD_RS, VFD_EN, 16, 2, 0, (char *)HUBDefaultMsg1);
			g_SysSts->VfdSts.currVfdDisplayFlag = ENABLE;
			g_SysSts->VfdSts.FirstPrintf = 0;
			TimerRegist (TimerVFDOut, (Time100mSec*5L));

			//fw_dbgf( D_TH_CK, VT_GREEN "VfdInsertVal[%d] \n" VT_END, VfdInsertVal);
		}
		//fw_dbgf( D_TH_CK, VT_BLUE "1VfdInsertVal[%d] \n" VT_END, VfdInsertVal);	
		LcdWriting();
		//fw_dbgf( D_TH_CK, VT_YELLOW "2VfdInsertVal[%d] \n" VT_END, VfdInsertVal);
	
	}
	else //VFD Remove, VFD Pwr OFF
	{
		Set_GPIO(VFD_PWR_EN, IO_LOW);			//Pwr OFF
		CurrVfdInsert = VfdInsertVal;
	}
	
}


void RunLedDisplay(void)
{
	if(TimeOverCheck(TimerLed))
	{
		TimerRegist(TimerLed, Time100mSec*5L);

		Set_GPIO(CPU_ON, IO_HIGH);	

		RunLed ^= 1;
		Set_GPIO(RUN_LED, RunLed);
	}
}
/////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////
//KEY
/////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////
void KeyBuzInit (void)
{
	g_m5KeySts->mFirstKey = 0;
	g_m5KeySts->mKeyRDIndex = 0;
	g_m5KeySts->mKeyWRIndex = 0;
	g_m5KeySts->mKeyDebounce = 0;
	//2016-08-03 unuse g_m5KeySts->mKEYCSPtr = bAddr;
}

signed char KeyDetecting(void)
{
	INT8U	keyCnt = 0;
	INT8U rtmpval = 0x00;

	if (Get_GPIO(GPIO_KEY_MENU) == IO_LOW) 	BitSet(rtmpval, 0);
	else 									BitRst(rtmpval, 0);

	if (Get_GPIO(GPIO_KEY_UP) == IO_LOW) 	BitSet(rtmpval, 1);
	else 									BitRst(rtmpval, 1);

	if (Get_GPIO(GPIO_KEY_DOWN) == IO_LOW) 	BitSet(rtmpval, 2);
	else 									BitRst(rtmpval, 2);

	if (Get_GPIO(GPIO_KEY_ENTER) == IO_LOW) BitSet(rtmpval, 3);
	else 									BitRst(rtmpval, 3);

	if (Get_GPIO(GPIO_KEY_ESC) == IO_LOW) 	BitSet(rtmpval, 4);
	else 									BitRst(rtmpval, 4);

//	if (Get_GPIO(SIM_KEY) == IO_LOW) 		BitSet(rtmpval, 5);
//	else 									BitRst(rtmpval, 5);

	rtmpval = (rtmpval & keyMASK);
	
	if(rtmpval)
	{
		keyCnt++;
		g_m5KeySts->mFirstKey = rtmpval;
	}

	if(keyCnt == 1)
	{
		if(g_m5KeySts->mPrevKey != g_m5KeySts->mFirstKey) g_m5KeySts->mKeyDebounce = 0;
		else
		{
			g_m5KeySts->mKeyDebounce++;
		}
		g_m5KeySts->mPrevKey = g_m5KeySts->mFirstKey;

		if( g_m5KeySts->mKeyDebounce == DebouncedMin)
		{
			switch(g_m5KeySts->mPrevKey)
			{
				case keyMENU:
				case keyUP:
				case keyDOWN:
				case keyENTR:
				case keyESC:
				//case keySIM:
					g_m5KeySts->mKeyBuffer[g_m5KeySts->mKeyWRIndex] = (INT8U)g_m5KeySts->mPrevKey;
				break;
				default: return -1;
			}

			{
				signed char rval = g_m5KeySts->mKeyBuffer[g_m5KeySts->mKeyWRIndex];

				g_m5KeySts->mKeyWRIndex++;
				g_m5KeySts->mKeyWRIndex %= KeyBufferNum;

				return rval;
			}
		}
		else if(g_m5KeySts->mKeyDebounce >= DebouncedMax)
		{
			g_m5KeySts->mKeyDebounce = 0;
		}
	}
	else if(!keyCnt) g_m5KeySts->mKeyDebounce = 0;

	return -1;
}

INT8U IsKey5Pushed(INT8U DataNum)
{
	INT8U retValue = 0;

	if(g_m5KeySts->mKeyWRIndex - g_m5KeySts->mKeyRDIndex == 0) retValue = 0;
	else if(g_m5KeySts->mKeyWRIndex - g_m5KeySts->mKeyRDIndex > 0){
		retValue = g_m5KeySts->mKeyWRIndex - g_m5KeySts->mKeyRDIndex;
		if( retValue < DataNum ) retValue = 0;
	}
	else if(g_m5KeySts->mKeyWRIndex - g_m5KeySts->mKeyRDIndex < 0){
		retValue = (KeyBufferNum + g_m5KeySts->mKeyWRIndex) - g_m5KeySts->mKeyRDIndex;
		if( retValue < DataNum ) retValue = 0;
	}

	//fw_dbgf( D_INFO, " IsKey5Pushed: 0x%02x %d, \n" , retValue);						


	return retValue;
}

INT8U ReadKey5Buffer(void)
{
	INT8U retValue = 0;

	retValue = g_m5KeySts->mKeyBuffer[g_m5KeySts->mKeyRDIndex++];
	g_m5KeySts->mKeyRDIndex = g_m5KeySts->mKeyRDIndex%KeyBufferNum;

	return retValue;
}

void Key5BufferClear(void)
{
	g_m5KeySts->mKeyWRIndex = 0;
	g_m5KeySts->mKeyRDIndex = 0;
}

void SimKeyBuzInit (void)
{
	g_SimKeySts->mFirstKey = 0;
	g_SimKeySts->mKeyRDIndex = 0;
	g_SimKeySts->mKeyWRIndex = 0;
	g_SimKeySts->mKeyDebounce = 0;
	//2016-08-03 unuse g_SimKeySts->mKEYCSPtr = bAddr;
}

signed char SimKeyDetecting(void)
{
	INT8U	keyCnt = 0;
	INT8U rtmpval = 0x00;

	if (Get_GPIO(SIM_KEY) == IO_LOW) 		BitSet(rtmpval, 0);
	else 									BitRst(rtmpval, 0);

	rtmpval = (rtmpval & keyMASK);
	
	if(rtmpval)
	{
		keyCnt++;
		g_SimKeySts->mFirstKey = rtmpval;
	}

	if(keyCnt == 1)
	{
		if(g_SimKeySts->mPrevKey != g_SimKeySts->mFirstKey) g_SimKeySts->mKeyDebounce = 0;
		else
		{
			g_SimKeySts->mKeyDebounce++;
		}
		g_SimKeySts->mPrevKey = g_SimKeySts->mFirstKey;

		if( g_SimKeySts->mKeyDebounce == DebouncedMin)
		{
			switch(g_SimKeySts->mPrevKey)
			{
				case keySIM:
					g_SimKeySts->mKeyBuffer[g_SimKeySts->mKeyWRIndex] = (INT8U)g_SimKeySts->mPrevKey;
				break;
				default: return -1;
			}

			{
				signed char rval = g_SimKeySts->mKeyBuffer[g_SimKeySts->mKeyWRIndex];

				g_SimKeySts->mKeyWRIndex++;
				g_SimKeySts->mKeyWRIndex %= KeyBufferNum;//SimKeyBufferNum;

				return rval;
			}
		}
		else if(g_SimKeySts->mKeyDebounce >= DebouncedMax)
		{
			g_SimKeySts->mKeyDebounce = 0;
		}
	}
	else if(!keyCnt) g_SimKeySts->mKeyDebounce = 0;

	return -1;
}

INT8U SimIsKey5Pushed(INT8U DataNum)
{
	INT8U retValue = 0;

	if(g_SimKeySts->mKeyWRIndex - g_SimKeySts->mKeyRDIndex == 0) retValue = 0;
	else if(g_SimKeySts->mKeyWRIndex - g_SimKeySts->mKeyRDIndex > 0){
		retValue = g_SimKeySts->mKeyWRIndex - g_SimKeySts->mKeyRDIndex;
		if( retValue < DataNum ) retValue = 0;
	}
	else if(g_SimKeySts->mKeyWRIndex - g_SimKeySts->mKeyRDIndex < 0){
		retValue = (KeyBufferNum + g_SimKeySts->mKeyWRIndex) - g_SimKeySts->mKeyRDIndex;
		if( retValue < DataNum ) retValue = 0;
	}

	//fw_dbgf( D_INFO, " SimIsKey5Pushed: 0x%02x, %d \n" , retValue, retValue);						


	return retValue;
}

INT8U SimReadKey5Buffer(void)
{
	INT8U retValue = 0;

	retValue = g_SimKeySts->mKeyBuffer[g_SimKeySts->mKeyRDIndex++];
	g_SimKeySts->mKeyRDIndex = g_SimKeySts->mKeyRDIndex%KeyBufferNum;

	return retValue;
}

void SimKey5BufferClear(void)
{
	g_SimKeySts->mKeyWRIndex = 0;
	g_SimKeySts->mKeyRDIndex = 0;
}

/////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////

