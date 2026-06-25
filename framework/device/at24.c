#include "common_header.h"
#include "framework.h"
#include "queue.h"
#include "core_conf.h"
#include "debug.h"
#include "transport.h"

#include <linux/i2c.h> 
#include <linux/i2c-dev.h>

#include "at24.h"

/*////////////////////////////////////////////////////////////////////////////*/
/* Debug                                                                      */
#define D_TH   ( D_INTERFACE | D2_DEBUG | D1_THREAD )
#define D_FUNC ( D_INTERFACE | D2_DEBUG | D1_FUNC   )
#define D_ERR  ( D_INTERFACE | D2_ERR  )
#define D_INFO ( D_INTERFACE | D2_INFO )

/*////////////////////////////////////////////////////////////////////////////*/
/* Define                                                                     */
#define CONFIRM_TRY	7

/*////////////////////////////////////////////////////////////////////////////*/
/* Global Variables                                                           */

/*////////////////////////////////////////////////////////////////////////////*/
/* Local Variables                                                            */
static int s_AT24_FD = -1;

/* 
 * none  : 0x00
 * write : 0x01
 * read  : 0x02
 * all   : 0x03
 */
static int s_AT24_Print_IO = 0x01;

/* -------------------------------------------------------------------------- */
/* Global Functions                                                           */
int AT24_Init( void )
{
	int nReturn = ERR_FAIL;

	/* ---------------------------------------------------------------------- */
	/* EEPROM Device Open */
	if ( -1 == ( s_AT24_FD = open( TK_DEV_AT24, O_RDWR ) ) )
		goto __error_1;

	nReturn = ERR_SUCCESS;
	
	fw_dbgf( D_FUNC, "Init - Success \n" );
	
__finally:
	return nReturn;
	
__error_1:
	fw_dbgf( D_ERR, "Failed to open the EEPROM Device [%s] \n",
					TK_DEV_AT24 );	
	goto __finally;	
	
}

int AT24_Release( void )
{
	if ( -1 != s_AT24_FD ) { close( s_AT24_FD ); s_AT24_FD = -1; }

	fw_dbgf( D_FUNC, "Release.\n" );
	
	return ERR_SUCCESS;	
}

/* -------------------------------------------------------------------------- */
/* Global Functions ( Operation )                                             */
int AT24_Write( INT16U ADDR, INT8U Data )
{
	int nReturn = ERR_FAIL;
	INT8U cnt = CONFIRM_TRY;
	INT8U ReadData = 0;

	if ( 0 > s_AT24_FD )
		goto __error_1;
		
	/*
		0: Write Fail
		1: Write Success
	*/

	if ( ERR_SUCCESS == AT24_Read_p( ADDR, &ReadData ) && ReadData == Data )
	{
/* For Debug
		if ( 0x1 & s_AT24_Print_IO )
			fw_dbgf( D_INFO, VT_GREEN "AT24 W : addr[%d]=[%d]\n" VT_END,
									ADDR, Data );
*/
		
		nReturn = ERR_SUCCESS;
		goto __finally;
	}

	lseek( s_AT24_FD, ADDR, SEEK_SET );
	
	if ( 1 != write( s_AT24_FD, &Data, 1 ) )
		goto __error_2;

	/* Confirm Data */
	ReadData = 0;
	while ( cnt-- )
	{		
		if ( ERR_SUCCESS == AT24_Read_p( ADDR, &ReadData ) && ReadData == Data )
		{
			nReturn = ERR_SUCCESS;
			break;
		}
		sys_sleep( 1 );
	}

	if ( 0x1 & s_AT24_Print_IO )
		fw_dbgf( D_INFO, VT_RED "AT24 W : addr[%d]=[%d]\n" VT_END,
								ADDR, Data );

__finally:
	return nReturn;

__error_2:
	fw_dbgf( D_ERR, "Failed to write the EEPROM Device [%s] \n",
					TK_DEV_AT24 );	
	goto __finally;	
__error_1:
	fw_dbgf( D_ERR, "Not be opened EEPROM Device [%s] \n",
					TK_DEV_AT24 );	
	goto __finally;	
}


INT8U AT24_Read( INT16U ADDR )
{
	int nReturn = ERR_FAIL;
	INT8U Data = 0x00;

	if ( ERR_FAIL == ( nReturn = AT24_Read_p( ADDR, &Data ) ) )
		Data = 0x00;

	if ( 0x2 & s_AT24_Print_IO )
		fw_dbgf( D_INFO, VT_RED "AT24 R : addr[%d]=[%d]\n" VT_END,
								ADDR, Data );

	return Data;
}

int AT24_Read_p( INT16U ADDR, INT8U * Data )
{
	int nReturn = ERR_FAIL;
	INT8U buf[10] = {0};

	if ( 0 > s_AT24_FD )
		goto __error_1;

	if ( NULL == Data )
		goto __error_2;

	lseek( s_AT24_FD, ADDR, SEEK_SET );
	read( s_AT24_FD, buf, 1 );

	*Data = buf[0];

	nReturn = ERR_SUCCESS;

__finally:	
	return nReturn;

__error_2:
	fw_dbgf( D_ERR, "Input Parameter is NULL. [%s] \n", TK_DEV_AT24 );
	goto __finally;
__error_1:
	fw_dbgf( D_ERR, "Not be opened EEPROM Device [%s] \n", TK_DEV_AT24 );
	*Data = 0;
	goto __finally;
}
