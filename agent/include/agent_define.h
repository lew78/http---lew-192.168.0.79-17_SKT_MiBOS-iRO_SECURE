#ifndef _AGENT_DEFINE_H_
#define _AGENT_DEFINE_H_

/* -------------------------------------------------------------------------- */
/* Define                                                                     */
/* -------------------------------------------------------------------------- */
/* ---------------------------------------- */
/* Setup to nofify a event to agents        */
/* ---------------------------------------- */
#define NOTIFY_NETMON_AGENT AGENT_SYSTEM

#define NOTIFY_FTP_AGENT   AGENT_COMPRESS_DOWNLOAD
#define NOTIFY_UNZIP_AGENT AGENT_COMPRESS_DOWNLOAD

/* USER Define */
#define BIT0  0x0001
#define BIT1  0x0002
#define BIT2  0x0004
#define BIT3  0x0008
#define BIT4  0x0010
#define BIT5  0x0020
#define BIT6  0x0040
#define BIT7  0x0080
#define BIT8  0x0100
#define BIT9  0x0200
#define BIT10 0x0400
#define BIT11 0x0800
#define BIT12 0x1000
#define BIT13 0x2000
#define BIT14 0x4000
#define BIT15 0x8000

#define BitSet( a, b )          a = a | ( 1 << b )
#define BitRst( a, b )          a = a & ( ~( 1 << b ) )
#define BitRead( a, b )         ((a >> b) & 1)
#define BitCountRead( a, b, c ) ((a >> b) & c)  

#define SetAlarm( a, b )    a = a | ( 1 << b )
#define SetNormal( a, b )   a = a & ( ~( 1 << b ) )

#define HBIT( a )        ( ( a >> 4 ) & 0x0F )
#define LBIT( a )        ( a & 0x0F )

#define	hinibble(x)		 (((x) >> 4) & 0xf)
#define	lonibble(x)		 ((x) & 0xf)

#define _UBYTE( a, b )   ( (INT8U)a  << (INT8U) 4  | (INT8U)b  )
#define _SBYTE( a, b )   ( (INT8S)a  << (INT8S) 4  | (INT8S)b  )
#define SDWORD( a, b )   ( (INT32S)a << (INT32S)16 | (INT32S)b )
#define WORD( a, b )     ( (INT16U)a << (INT16U)8  | (INT16U)b )
#define SWORD( a, b )    ( (INT16S)a << (INT16S)8  | (INT16S)b )
#define DWORD( a, b )    ( (INT32U)a << (INT32U)16 | (INT32U)b )
#define SDWORD( a, b )   ( (INT32S)a << (INT32S)16 | (INT32S)b )

#define HIBYTE(x)        (((x) >> 8) & 0xff)
#define LOBYTE(x)        ((x) & 0xff)

#if 1	//2021-09-24	//2021-03-23
#define BYTE1(x) (((x) >> 24) & 0xff)
#define BYTE2(x) (((x) >> 16) & 0xff)
#define BYTE3(x) (((x) >>  8) & 0xff)
#define BYTE4(x) ((x) & 0xff)
#endif /* NEVER */

#define SECTOR_ST_3G(x)  ((x & 0xC0) >> 6)
#define SECTOR_ST_2G(x)  ((x & 0x30) >> 4)
#define SECTOR_ST_WI(x)  ((x & 0x0C) >> 2)
#define SECTOR_ST_LTE(x) ((x & 0x03) >> 0)

#define hiword(x)        ((unsigned short int)((x) >> 16))
#define loword(x)        ((unsigned short int)(x))
#define hibyte(x)        (((x) >> 8) & 0xff)
#define lobyte(x)        ((x) & 0xff)

#define hidword(x)       ((unsigned int)((x) >> 24))
#define mi1dword(x)      ((unsigned int)((x) >> 16))
#define mi2dword(x)      ((unsigned int)((x) >> 8 ))
#define lodword(x)       ((unsigned int)((x)      ))


#define ASC_ENABLE     0x30
#define ASC_DISABLE    0x31
#define ENABLE     0
#define DISABLE    1
#define ON         1
#define OFF        0
#define ALARM      1
#define NORMAL     0
#define ALARM_SOFT 1
#define ALARM_HARD 2
#define TRUE       1
#define FALSE      0
#define SUCCESS    0	// 1
#define FAIL       1	// 0
#define INSERT     0
#define REMOVE     1
#define RVS_SELF_UNUSE		0xFF		//2017-03-13


//#define CNPR_TEST_USE

/* -------------------------------------------------------------------------- */
/* Enumerator                                                                 */
/* AGENT Type */
typedef enum
{
	AGENT_START_INDEX      = MODULE_MAX,
    AGENT_SYSTEM           = AGENT_START_INDEX,
    AGENT_GUI              ,
    AGENT_ALARM            ,
    AGENT_ODU              ,
    AGENT_AMP_SISO         ,
    AGENT_AMP_MIMO         ,
    AGENT_PSU              ,
    AGENT_IRO_DIG_MIMO     ,
    AGENT_UPNODE           ,
    AGENT_QRO_RCU          ,
    AGENT_QRO_DIGITAL      ,
    AGENT_ADDON_RCU        ,
    AGENT_ADDON_DIGITAL    ,
    AGENT_VFD              ,
    AGENT_COMPRESS_DOWNLOAD,
    AGENT_END_INDEX        ,
    
    AGENT_MAX

} AGENT_TYPE;

#endif /* _AGENT_DEFINE_H_ */
