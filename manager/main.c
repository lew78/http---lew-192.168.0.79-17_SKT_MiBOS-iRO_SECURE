#include "common_header.h"
#include "libsemaphore.h"
#include "framework.h"
#include "gpio.h"
#include "util.h"

/*/////////////////////////////////////////////////////////////////////////// */
/* Define                                                                     */
#define MAIN_PROCESS_LOOP_TIME 1000 /* 1 second */

/*/////////////////////////////////////////////////////////////////////////// */
/* Global Variables                                                           */

/*/////////////////////////////////////////////////////////////////////////// */
/* Local Variables                                                            */
int * s_Main_Done = NULL;
int   s_Reboot    = 0   ;

/*
   Reboot
 */
static void Reboot( void )
{
	printf("\n       [ %s ] : System Reboot .... >>\n\n", PRJ_NAME);

	s_Reboot     = 1;
	*s_Main_Done = 1;
}

/*
   Main Loop
 */
static int main_loop( void )
{
	while ( 0 == *s_Main_Done )
	{
		sys_sleep( MAIN_PROCESS_LOOP_TIME );
	}

	////lew 2016-08-12
	///*  HW Watchdog Disable */
	//system_cmd( "echo none > /sys/class/leds/ds2/trigger" );


	fputc('\n', stdout);	//semgrep	printf("\n" );
	fputs("     ================================\n", stdout);	//semgrep	printf("     ================================\n" );
	printf("       [ %s ] : Stopping .....  \n", PRJ_NAME );
	fputs("     ================================\n", stdout);	//semgrep	printf("     ================================\n" );

	Framework_Stop( );

	sys_sleep( 100 );

	return 0;
}

/* -------------------------------------------------------------------------- */
/* Manager                                                                    */
/* -------------------------------------------------------------------------- */
static int manager_init()
{
	/* ---------------------------------------------------------------------- */
	/* 1. Configure a basic job for initialization                            */
	init_util( &s_Main_Done );

	net_ifconfig_up( IF_NAME );

	/* ---------------------------------------------------------------------- */
	/* 2. HW Watchdog Enable                                                  */
	system_cmd( "echo heartbeat > /sys/class/leds/ds2/trigger" );

	/* ---------------------------------------------------------------------- */
	/* 3. Drive the Framework	                                              */
	Framework_Start( (void *)Reboot );

	/* ---------------------------------------------------------------------- */
	/* 4. Notify application mode to the external MCU                         */


	/* ---------------------------------------------------------------------- */
	/* 5. Main Looping                                                        */
	main_loop();

//2020-05-06 20pncr	
	close_util();

	return ERR_SUCCESS;
}

/*////////////////////////////////////////////////////////////////////////////*/
/* Main                                                                       */
/*////////////////////////////////////////////////////////////////////////////*/

int main( int argc, char *argv[] )
{
	s_Main_Done = (int *)tk_calloc_checked( 1, sizeof(int) ); 		//semgrep	s_Main_Done = TK_ALLOC_SAFE( int, 1 );

	fputc('\n', stdout);	//semgrep	printf( "\n" );
	fputs( "     ================================\n", stdout );	//semgrep	printf( "     ================================\n" );
	printf( "       [ Agent ]   Ver %s \n", APP_VERSION );
	fputs( "     ================================\n", stdout );	//semgrep	printf( "     ================================\n" );

	manager_init();

	TK_FREE(s_Main_Done);

	if ( 1 == s_Reboot )
	{
		if (ERR_SUCCESS != is_observer_alive())
		{
			fputc('\n', stdout);	//semgrep	printf("\n" );
			fputs("     ================================\n", stdout);	//semgrep	printf("     ================================\n" );
			printf("       [ %s ] : Reboot ..... \n", PRJ_NAME );
			fputs("     ================================\n", stdout);	//semgrep	printf("     ================================\n" );

			/*  HW Watchdog Disable */
			system_cmd( "echo none > /sys/class/leds/ds2/trigger" );

			/* Reboot */
			system_cmd( "reboot" );
		}
		else
		{
			fputc('\n', stdout);	//semgrep	printf("\n" );
			fputs("     ================================\n", stdout);	//semgrep	printf("     ================================\n" );
			printf("       [ %s ] : Exit .....   \n", PRJ_NAME );
			fputs("     ================================\n", stdout);	//semgrep	printf("     ================================\n" );
		}
	}
	else
	{
		fputc('\n', stdout);	//semgrep	printf("\n" );
		fputs("     ================================\n", stdout);	//semgrep	printf("     ================================\n" );
		printf("       [ %s ] : Exit .....   \n", PRJ_NAME );
		fputs("     ================================\n", stdout);	//semgrep	printf("     ================================\n" );
	}

	return 0;
}

