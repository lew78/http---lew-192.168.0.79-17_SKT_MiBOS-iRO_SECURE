#include "common_header.h"
#include "agent_define.h"
#include "agent_common_header.h"
#include "agent.h"
#include <libvfd.h>

/*////////////////////////////////////////////////////////////////////////////*/
/*////////////////////////////////////////////////////////////////////////////*/
/*////////////////////////////////////////////////////////////////////////////*/
/* -------------------------------------------------------------------------- */
/* Definition                                                                 */
#define LOCAL_AGENT_NAME  "LIBvfd"
#define D_ITEM            D_LIB_VFD

/* -------------------------------------------------------------------------- */
// Local Function Define
static int Local_Start( ST_QUEUE **);
static int Local_Stop( void );

/* -------------------------------------------------------------------------- */
// External Function Define
int LIBVfd_Setup( ST_QUEUE ** ppQueue)
{
	return Local_Start( ppQueue );
}

int LIBVfd_Release( void )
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

#if 1
/* -------------------------------------------------------------------------- */
/* External Variables Definition                                              */

////////////////////////////////////////////////////////////////////////////////

/* -------------------------------------------------------------------------- */
/* Local Variables Definition                                                 */
#ifdef NEVER
struct cLcdStr cLcdB =
{
	LcdInit,
	LcdWriting,
	Lcdprintf,
	Lcdsprintf,
	LcdClear,
	ReplaceStr,
	ReplaceOneStr
};
struct cLcdStr *cLcd = &cLcdB;
#endif /* NEVER */
/* -------------------------------------------------------------------------- */
/* Local Functions Pre-Definition                                             */


/* -------------------------------------------------------------------------- */
/* Local Functions Definition                                                 */

/* -------------------------------------------------------------------------- */
/* External Functions Definition                                              */


/* -------------------------------------------------------------------------- */
/* Global Functions                                                           */



void LcdInit(INT32U bAddr, INT16U _A0, INT16U _Sel, INT8U LineSize, INT8U LineMax, INT8U swtime, char *init)
{
	char sem_name[10] = {0,};
	cLval.LcdOnOff = FALSE;
	cLval.BlankCnt = 0;
	cLval.LcdBlinkTimer = 0;
	cLval.LcdCharCount = 0;
	cLval.cs = bAddr;

	cLval.LcdSel = _Sel;		//VFD_EN
	cLval.LcdA0 = _A0;			//VFD_RS

	snprintf(sem_name, sizeof(sem_name), "vfd_sem");	//semgrep	sprintf(sem_name, "vfd_sem");
	cLval.Sem = create_sem(sem_name);


////////////////////////////////////////////////////////////////////////////
	sys_sleep( 100 ); // 100 ms delay.. maybe.. (jhkim)

    //ForDelay(2);
    LcdCommandWrite(0x30);  		sys_sleep(1);
    LcdCommandWrite(0x30);  		sys_sleep(1);
    LcdCommandWrite(0x30);  		sys_sleep(1);
    LcdCommandWrite(FUNC_SET | (LineMax >> 2));  	sys_sleep(1); //data length : 8bit, 2 line, 5*7 dot
    LcdCommandWrite(FUNC_SET | (LineMax >> 2));  	sys_sleep(1); //data length : 8bit, 2 line, 5*7 dot */
    LcdCommandWrite(FUNC_SET | (LineMax >> 2));  	sys_sleep(1);
    LcdCommandWrite(CURSOR_OFF);  	sys_sleep(1);
    LcdCommandWrite(CURSOR_HOME);	sys_sleep(1);
    LcdCommandWrite(INC_MODE);  	sys_sleep(1); //cursor forward
    LcdCommandWrite(CLEAR_DISP);	sys_sleep(1);
    LcdCommandWrite(CURSOR_OFF);

//	sprintf(sem_name, "vfd_sem");
//	cLval.Sem = create_sem(sem_name);

	cLval.Line1stAddr = 0x00 | 0x80;

	if(LineMax == 2)
	{
		cLval.Line2ndAddr = 0x40 | 0x80;
	}
	else
	{
		cLval.Line2ndAddr = 0x20 | 0x80;
	}
//	if(!swtime)	cLval.swtime = 20;
//	else		cLval.swtime = swtime;
	cLval.swtime = 1;
	
	if(LineSize <= cLCDlineSIZE )	cLval.LineSize = LineSize;
	else							cLval.LineSize = cLCDlineSIZE;

	if(LineMax <=  cLCDlineMAX)		cLval.LineMax = LineMax;
	else							cLval.LineMax = cLCDlineMAX;

	cLval.LcdUserPtrF = &cLval.lcd_buffersF[0];
	cLval.LcdUserPtrB = &cLval.lcd_buffersB[0];
	cLval.LcdIntPtr = cLval.LcdUserPtrF;
	cLval.LcdCharCount = 0;

	Lcdprintf((char *)init, BlinkON);

}

void VfdExpioWriteData(INT8U WriteData)
{
	lock_sem(cLval.Sem);
	if (BitRead(WriteData, 0)) 	Set_GPIO(VFD_DATA0, IO_HIGH);
	else 						Set_GPIO(VFD_DATA0, IO_LOW);
	if (BitRead(WriteData, 1)) 	Set_GPIO(VFD_DATA1, IO_HIGH);
	else 						Set_GPIO(VFD_DATA1, IO_LOW);
	if (BitRead(WriteData, 2)) 	Set_GPIO(VFD_DATA2, IO_HIGH);
	else 						Set_GPIO(VFD_DATA2, IO_LOW);
	if (BitRead(WriteData, 3)) 	Set_GPIO(VFD_DATA3, IO_HIGH);
	else 						Set_GPIO(VFD_DATA3, IO_LOW);
	if (BitRead(WriteData, 4)) 	Set_GPIO(VFD_DATA4, IO_HIGH);
	else 						Set_GPIO(VFD_DATA4, IO_LOW);
	if (BitRead(WriteData, 5)) 	Set_GPIO(VFD_DATA5, IO_HIGH);
	else 						Set_GPIO(VFD_DATA5, IO_LOW);
	if (BitRead(WriteData, 6)) 	Set_GPIO(VFD_DATA6, IO_HIGH);
	else 						Set_GPIO(VFD_DATA6, IO_LOW);
	if (BitRead(WriteData, 7)) 	Set_GPIO(VFD_DATA7, IO_HIGH);
	else 						Set_GPIO(VFD_DATA7, IO_LOW);
	unlock_sem(cLval.Sem);
}

void LcdCommandWrite ( INT8U Comm )
{
	INT8U WriteData = 0x00;

	WriteData = Comm;

	Set_GPIO(VFD_RS, IO_LOW);	//ExpioBitRst(cLval.LcdA0);
	
	VfdExpioWriteData(WriteData); 

	Set_GPIO(VFD_EN, IO_HIGH);	//ExpioBitSet(cLval.LcdSel);
	sys_sleep(1);
	Set_GPIO(VFD_EN, IO_LOW);	//ExpioBitRst(cLval.LcdSel);
}

void Lcdprintf ( char *Ptr, INT8U Blink )
{
	INT32U	i = 0;

	INT8U WriteData = 0x00;

	lock_sem(cLval.Sem);

	if( Blink == BlinkON )
	{
		for( i = 0; i < (cLCDlineSIZE*cLCDlineMAX) && i < (cLval.LineSize * cLval.LineMax); i++ )
		{
			WriteData = *(Ptr + i);	
			
			cLval.lcd_buffersF[i] = WriteData;
			WriteData = *(Ptr +(cLval.LineSize*cLval.LineMax) + i);
			
			cLval.lcd_buffersB[i] = WriteData;
		}
	}
	else
	{
		for( i = 0; i < (cLCDlineSIZE*cLCDlineMAX) && i < (cLval.LineSize * cLval.LineMax); i++ )
		{
			WriteData = *(Ptr + i);	
			
			cLval.lcd_buffersF[i] = WriteData;	
			cLval.lcd_buffersB[i] = WriteData;
		}
	}
	unlock_sem(cLval.Sem);

}

void LcdClear(void)
{
#if 1
	INT32U	i = 0;

	lock_sem(cLval.Sem);

	for( i = 0; i < (cLCDlineSIZE*cLCDlineMAX) && i < cLval.LineSize * cLval.LineMax; i++ )
	{
			cLval.lcd_buffersF[i] = ' ';
			cLval.lcd_buffersB[i] = ' ';
	}

	unlock_sem(cLval.Sem);
#endif	
}
int Lcdsprintf(INT32U Addr, const char *format, ... )
{
	char buf[100];
	va_list argptr;

	va_start(argptr, format);
	/*cnt = */vsnprintf(buf, sizeof(buf), format, argptr);	//semgrep	/*cnt = */vsprintf(buf, format, argptr);
	va_end( argptr );

	ReplaceStr((char *)buf, Addr, strlen(buf));

	return (strlen(buf));
}

#define StrLimit {                                               \
                                                                 \
	if(Addr + Cnt > (cLval.LineSize * cLval.LineMax))            \
	{                                                            \
		if(Addr >= (cLval.LineSize * cLval.LineMax)) return;     \
		else	Cnt = (cLval.LineSize * cLval.LineMax) - Addr;   \
	}                                                            \
	if(strlen(Ptr) < Cnt) Cnt = strlen(Ptr);                     \
}

void ReplaceStr(char *Ptr, INT32U Addr, INT32U Cnt)
{
	INT32U	i;

	INT8U WriteData = 0x00;

	lock_sem(cLval.Sem);

	StrLimit;

	for( i = 0; i < Cnt; i++ )
	{
		WriteData = *(Ptr + i);

		*((char *)cLval.lcd_buffersF+Addr + i) = WriteData;		
		*((char *)cLval.lcd_buffersB+Addr + i) = WriteData;
	}

	unlock_sem(cLval.Sem);
}

void ReplaceOneStr (char *Ptr, INT32U Addr, INT32U Cnt, INT32U FwdOrNot)
{
	INT32U	i = 0;
	char *WrPtr;
	INT8U WriteData = 0x00;

	lock_sem(cLval.Sem);

	StrLimit;

	if(FwdOrNot == FwdWrite)WrPtr = (char *)cLval.lcd_buffersF;
	else					WrPtr = (char *)cLval.lcd_buffersB;

	for( i = 0; i < Cnt; i++ )
	{
		WriteData = *(Ptr + i);

		*((char *)WrPtr+Addr + i) = WriteData;
	}

	unlock_sem(cLval.Sem);
}

void LcdWriting(void)
{
	if ( cLval.LcdBlinkTimer != 0 )
		cLval.LcdBlinkTimer--;
	LcdPutChar();
}

void DispLine1Adrs ( INT8U Addr )
 {
	LcdCommandWrite( DDRAML1addr + Addr );
 }

void DispLine2Adrs ( INT8U Addr )
 {
	LcdCommandWrite( DDRAML2addr + Addr );
 }

void DispLine3Adrs ( INT8U Addr )
 {
	LcdCommandWrite( DDRAML1addr + 0x40 + Addr );
 }

void DispLine4Adrs ( INT8U Addr )
 {
	LcdCommandWrite( DDRAML2addr + 0x40 + Addr );
 }

void LcdPutChar(void)
{
	if(	cLval.LcdOnOff == TRUE )
	{
		if(cLval.LineMax == 2)
		{
			if( cLval.LcdCharCount == cLval.LineSize )
			{
			  	DispLine2Adrs(0);
			}
			else if( cLval.LcdCharCount == cLval.LineSize*2)
			{
				DispLine1Adrs(0);
				cLval.LcdCharCount = 0;
				StringSwitch();
			}
		}
		else	// 4 Line
		{
			if( cLval.LcdCharCount == cLval.LineSize )
			{
			  	DispLine2Adrs(0);
			}
			else if( cLval.LcdCharCount == cLval.LineSize*2)
			{
			  	DispLine3Adrs(0);
			}
			else if( cLval.LcdCharCount == cLval.LineSize*3)
			{
			  	DispLine4Adrs(0);
			}
			else if( cLval.LcdCharCount == cLval.LineSize*4)
			{
				DispLine1Adrs(0);
				cLval.LcdCharCount = 0;
				StringSwitch();
			}
		}
	   	cLval.LcdOnOff = FALSE;
	}
	else
	{
		// VFD_FuncSet = 0x40;
		
		while(cLval.LcdOnOff == FALSE)
		{
			Set_GPIO(VFD_RS, IO_HIGH);	//ExpioBitSet(cLval.LcdA0);
			VfdExpioWriteData( *((INT8U*)(cLval.LcdIntPtr + cLval.LcdCharCount)));
			Set_GPIO(VFD_EN, IO_HIGH);	//ExpioBitSet(cLval.LcdSel);
			sys_sleep(1);
			Set_GPIO(VFD_EN, IO_LOW);	//ExpioBitRst(cLval.LcdSel);
			cLval.LcdCharCount++;

			if((cLval.LcdCharCount%cLval.LineSize) == 0 )cLval.LcdOnOff = TRUE;
		}
	}
}

void StringSwitch ( void )
{
	if( cLval.LcdBlinkTimer == 0 )
	{	cLval.LcdBlinkTimer = cLval.swtime%100;
		if( cLval.LcdIntPtr != cLval.LcdUserPtrB )	cLval.LcdIntPtr = cLval.LcdUserPtrB;
		else					      				cLval.LcdIntPtr = cLval.LcdUserPtrF;
	}
}

#endif /* NEVER */
