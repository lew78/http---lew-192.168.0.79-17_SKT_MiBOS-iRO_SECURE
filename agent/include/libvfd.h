#ifndef _VFD_H_
#define _VFD_H_

/* -------------------------------------------------------------------------- */
/* Define                                                                     */
#define _GNU_SOURCE
#define ___USE_XOPEN2K


#ifdef BlinkON
	#undef BlinkON
#endif

#ifdef BlinkOFF
	#undef BlinkOFF
#endif

#define	 BlinkON			1
#define	 BlinkOFF			2

#ifdef LCDlineSIZE
	#undef	LCDlineSIZE
#endif

#ifdef LCDlineMAX
	#undef	LCDlineMAX
#endif

#define	LCDlineSIZE			16
#define	LCDlineMAX  		2

#ifdef FwdWrite
	#undef	FwdWrite
#endif

#ifdef BwdWrite
	#undef	BwdWrite
#endif

#define FwdWrite			1
#define BwdWrite			0



#define cLCDlineSIZE		16	//20
#define cLCDlineMAX			2	// 4

// LCD INSTRUCION DEFINE
#define  CLEAR_DISP			0x01
#define  CURSOR_HOME		0x02
#define  DEC_MODE			0x04	// cursor direction left
#define  INC_MODE			0x06	// cursor direction right
#define  CURSOR_OFF			0x0C
#define  CURSOR_ON			0x0E
#define  DISP_SFT			0x14	// cursor right shift
#define  FUNC_SET			0x38	// data length: 2byte, 2 line, 5*7dot
#define  CG_RAM				0x40
#define  DD_RAM				0x80
#define  DISP_OFF			0x08
#define  DISP_ON			0x0C

#define	 DDRAML1addr		cLval.Line1stAddr//0x80	// DD RAM Address Line1
#define	 DDRAML2addr		cLval.Line2ndAddr//0xC0	// DD RAM Address Line2
/* -------------------------------------------------------------------------- */
/* Structure                                                                  */


struct cLcdStr {
	void (*init)(INT32U bAddr, INT16U _A0, INT16U _Sel, INT8U LineSize, INT8U LineMax, INT8U swtime, char *init);
	void (*write)(void);
	void (*printf)(char *Ptr, INT8U Blink );
	int  (*sprintf)(INT32U Addr, const char *format, ... );
	void (*Clear)(void);
	void (*Replace)(char *Ptr, INT32U Addr, INT32U Cnt);
	void (*ReplaceOne)(char *Ptr, INT32U Addr, INT32U Cnt, INT32U FwdOrNot);

};


typedef struct {
	INT8U LcdOnOff;
	INT8U BlankCnt;
	INT8U lcd_buffersF[cLCDlineSIZE*cLCDlineMAX];
	INT8U lcd_buffersB[cLCDlineSIZE*cLCDlineMAX];
	INT8U LcdBlinkTimer;
	INT8U LcdCharCount;

	INT8U *LcdUserPtrF;
	INT8U *LcdUserPtrB;
	INT8U *LcdIntPtr;

	sem_t *Sem;
	INT32U cs;
	INT32U Sel;
	INT8U LcdSel;
	INT8U LcdA0;
	INT8U LineSize;
	INT8U LineMax;
	INT8U Line1stAddr;
	INT8U Line2ndAddr;
	INT8U swtime;		// default 20, max 100

} cLcdVar;

cLcdVar cLval;


void DispLine1Adrs(INT8U Addr);
void DispLine2Adrs(INT8U Addr);
void DispLine3Adrs(INT8U Addr);
void DispLine4Adrs(INT8U Addr);

void LcdInit(INT32U bAddr, INT16U _A0, INT16U _Sel, INT8U LineSize, INT8U LineMax, INT8U swtime, char *init);
void LcdClear(void);
void LcdCommandWrite (INT8U Comm );
void Lcdprintf (char *Ptr, INT8U Blink );
void LcdPutChar(void);
void LcdWriting(void);
void ReplaceOneStr (char *Ptr, INT32U Addr, INT32U Cnt, INT32U FwdOrNot);
void ReplaceStr(char *Ptr, INT32U Addr, INT32U Cnt);
void StringSwitch ( void );

int Lcdsprintf(INT32U Addr, const char *format, ... );
/* -------------------------------------------------------------------------- */
/* External Function Definition                                               */




/* -------------------------------------------------------------------------- */
/* External Functions Definition                                              */



/* -------------------------------------------------------------------------- */
/* Global Functions                                                           */



//extern struct cLcdStr *cLcd;

#endif /* _VFD_ */
