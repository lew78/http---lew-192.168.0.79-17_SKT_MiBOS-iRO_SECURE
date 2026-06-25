#include "common_header.h"
#include "framework.h"
#include "queue.h"
#include "core_conf.h"
#include "debug.h"
#include "transport.h"

#include <linux/rtc.h>

/*////////////////////////////////////////////////////////////////////////////*/
/* Debug                                                                      */
#define D_TH   ( D_INTERFACE | D2_DEBUG | D1_THREAD )
#define D_FUNC ( D_INTERFACE | D2_DEBUG | D1_FUNC   )
#define D_ERR  ( D_INTERFACE | D2_ERR  )

/*////////////////////////////////////////////////////////////////////////////*/
/* Define                                                                     */

/*////////////////////////////////////////////////////////////////////////////*/
/* Global Variables                                                           */

/*////////////////////////////////////////////////////////////////////////////*/
/* Local Variables                                                            */
static int s_RTC_FD = -1;

/* -------------------------------------------------------------------------- */
/* Local Functions                                                            */

/* -------------------------------------------------------------------------- */
/* Global Functions                                                           */
int RTC_Init( void )
{
	int nReturn = ERR_FAIL;

	/* ---------------------------------------- */
	/* Serial Devie Open */
	if ( -1 == ( s_RTC_FD = open( TK_DEV_RTC, O_RDWR ) ) )
		goto __error_1;

	nReturn = ERR_SUCCESS;

	fw_dbgf( D_FUNC, "Init - Success \n" );
__finally:
	return nReturn;

__error_1:
	fw_dbgf( D_ERR, VT_RED "Failed to open the RTC Device [%s: %s] \n" VT_END, 
					TK_DEV_RTC, strerror(errno) );
	
	goto __finally;	
	
}

int RTC_Release( void )
{
	if ( -1 != s_RTC_FD ) { close( s_RTC_FD ); s_RTC_FD = -1; }

	fw_dbgf( D_FUNC, "Release.\n" );
	
	return ERR_SUCCESS;	
}

/* -------------------------------------------------------------------------- */
/* Global Functions ( Operation )                                             */
void systohc (void)
{
	struct timeval tv;
	struct tm tm_time;

	gettimeofday(&tv, NULL);

	if (sizeof(time_t) == sizeof(tv.tv_sec))
	{
		gmtime_r((const time_t *)&tv.tv_sec, &tm_time);
	}
	else
	{
		gmtime_r(&tv.tv_sec, &tm_time);
	}

	tm_time.tm_isdst = 0;

	if (ioctl(s_RTC_FD, RTC_SET_TIME, &tm_time) == -1)
	{
		fw_dbgfl(D_FUNC, VT_RED "Error [%s]\n" VT_END, strerror(errno));
	}
}
