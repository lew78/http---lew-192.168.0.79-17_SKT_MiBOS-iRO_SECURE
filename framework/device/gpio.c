#include "common_header.h"
#include "framework.h"
#include "queue.h"
#include "core_conf.h"
#include "debug.h"
#include "transport.h"
#include "agent_define.h"

#include "gpio.h"

/*////////////////////////////////////////////////////////////////////////////*/
/* Debug                                                                      */
#define D_TH_ALIVE ( D_GPIO | D2_DEBUG | D1_L13    )
#define D_TH       ( D_GPIO | D2_DEBUG | D1_THREAD )
#define D_FUNC     ( D_GPIO | D2_DEBUG | D1_FUNC   )
#define D_ERR      ( D_GPIO | D2_ERR  )

/*////////////////////////////////////////////////////////////////////////////*/
/* Define                                                                     */
typedef enum __THREAD_IDX
{
    INDEX_THREAD_MAIN    = 0,
    INDEX_THREAD_ALARM      ,
    INDEX_THREAD_RUN        ,
    INDEX_THREAD_TX         ,
    INDEX_THREAD_RX         ,
    INDEX_THREAD_TOTAL_COUNT
} THREAD_IDX;

/*////////////////////////////////////////////////////////////////////////////*/
/* Global Variables                                                           */
ST_NotifyMappingTable g_GPIOMappingTable[] =
{
	{  VFD_DATA0     , -1           },
	{  VFD_DATA1     , -1           },
	{  VFD_DATA2     , -1           },
	{  VFD_DATA3     , -1           },
	{  VFD_DATA4     , -1           },
	{  VFD_DATA5     , -1           },
	{  VFD_DATA6     , -1           },
	{  VFD_DATA7     , -1           },
	{  CPU_ON        , -1           },
	{  VFD_PWR_EN    , -1           },
	{  PHY_RESET     , -1           },
	{  SIM_KEY       , -1           },
 	{  SIM_LED       , -1           },
 	{  RUN_LED       , -1           },
 	{  VFD_RS        , -1           },
 	{  VFD_EN        , -1           },
 	{  VFD_INSERT    , AGENT_SYSTEM },
 	{  GPIO_KEY_MENU , AGENT_SYSTEM },
 	{  GPIO_KEY_UP   , AGENT_SYSTEM },
 	{  GPIO_KEY_DOWN , AGENT_SYSTEM },
 	{  GPIO_KEY_ESC  , AGENT_SYSTEM },
 	{  GPIO_KEY_ENTER, AGENT_SYSTEM },
 	
	{  -1            , -1           },
};

/*////////////////////////////////////////////////////////////////////////////*/
/* Local Variables                                                            */
static ST_GPIO s_IO[] =
{
	{ VFD_DATA0     , "VFD_DATA0"     , IO_OUT, IO_LOW , IO_OUT, IO_LOW , 0, 0 }, /* AT91_PIN_PB0  */
	{ VFD_DATA1     , "VFD_DATA1"     , IO_OUT, IO_LOW , IO_OUT, IO_LOW , 0, 0 }, /* AT91_PIN_PB1  */
	{ VFD_DATA2     , "VFD_DATA2"     , IO_OUT, IO_LOW , IO_OUT, IO_LOW , 0, 0 }, /* AT91_PIN_PB2  */
	{ VFD_DATA3     , "VFD_DATA3"     , IO_OUT, IO_LOW , IO_OUT, IO_LOW , 0, 0 }, /* AT91_PIN_PB3  */
	{ VFD_DATA4     , "VFD_DATA4"     , IO_OUT, IO_LOW , IO_OUT, IO_LOW , 0, 0 }, /* AT91_PIN_PB4  */
	{ VFD_DATA5     , "VFD_DATA5"     , IO_OUT, IO_LOW , IO_OUT, IO_LOW , 0, 0 }, /* AT91_PIN_PB5  */
	{ VFD_DATA6     , "VFD_DATA6"     , IO_OUT, IO_LOW , IO_OUT, IO_LOW , 0, 0 }, /* AT91_PIN_PB6  */
	{ VFD_DATA7     , "VFD_DATA7"     , IO_OUT, IO_LOW , IO_OUT, IO_LOW , 0, 0 }, /* AT91_PIN_PB7  */
	{ CPU_ON        , "CPU_ON"        , IO_OUT, IO_LOW , IO_OUT, IO_LOW , 0, 0 }, /* AT91_PIN_PB18 */
	{ VFD_PWR_EN    , "VFD_PWR_EN"    , IO_OUT, IO_LOW , IO_OUT, IO_LOW , 0, 0 }, /* AT91_PIN_PB21 */
	{ PHY_RESET     , "PHY_RESET"     , IO_OUT, IO_HIGH, IO_OUT, IO_HIGH, 0, 0 }, /* AT91_PIN_PB24 */
	{ SIM_KEY       , "SIM_KEY"       , IO_IN , IO_HIGH, IO_IN , IO_HIGH, 0, 0 }, /* AT91_PIN_PB27 */
	{ SIM_LED       , "SIM_LED"       , IO_OUT, IO_LOW , IO_OUT, IO_LOW , 0, 0 }, /* AT91_PIN_PB28 */
	{ RUN_LED       , "RUN_LED"       , IO_OUT, IO_LOW , IO_OUT, IO_LOW , 0, 0 }, /* AT91_PIN_PB29 */
	{ VFD_RS        , "VFD_RS"        , IO_OUT, IO_LOW , IO_OUT, IO_LOW , 0, 0 }, /* AT91_PIN_PB30 */
	{ VFD_EN        , "VFD_EN"        , IO_OUT, IO_LOW , IO_OUT, IO_LOW , 0, 0 }, /* AT91_PIN_PB31 */
	{ VFD_INSERT    , "VFD_INSERT"    , IO_IN , IO_HIGH, IO_IN , IO_HIGH, 0, 0 }, /* AT91_PIN_PC4  */
	{ GPIO_KEY_MENU , "GPIO_KEY_MENU" , IO_IN , IO_HIGH, IO_IN , IO_HIGH, 0, 0 }, /* AT91_PIN_PC6  */
	{ GPIO_KEY_UP   , "GPIO_KEY_UP"   , IO_IN , IO_HIGH, IO_IN , IO_HIGH, 0, 0 }, /* AT91_PIN_PC7  */
	{ GPIO_KEY_DOWN , "GPIO_KEY_DOWN" , IO_IN , IO_HIGH, IO_IN , IO_HIGH, 0, 0 }, /* AT91_PIN_PC8  */
 	{ GPIO_KEY_ESC  , "GPIO_KEY_ESC"  , IO_IN , IO_HIGH, IO_IN , IO_HIGH, 0, 0 }, /* AT91_PIN_PC9  */
 	{ GPIO_KEY_ENTER, "GPIO_KEY_ENTER", IO_IN , IO_HIGH, IO_IN , IO_HIGH, 0, 0 }, /* AT91_PIN_PC10 */
	{ 0xFF          , ""              , IO_IN , IO_LOW , IO_IN , IO_LOW , 0, 0 }, /*               */
};

static int s_GPIO_FD = -1;

/* Thread */
static int s_Is_Kill_Thread  = THREAD_KILL_OFF ;
static int s_Is_Alive_Thread[INDEX_THREAD_TOTAL_COUNT] = { THREAD_ALIVE_OFF };

static pthread_t thread_id[INDEX_THREAD_TOTAL_COUNT];

/* Framework Function Table */
static ST_Function_Table ** s_Framework_Function_Table = NULL;

/* Initial LED ( Default ) */
#if GPIO_ENABLE_ALARM_LED
static E_GPIO_BLINK_INTERVAL s_Alarm_LED_Blink_Time = BLINK_20_MS * 0.5;
#endif
#if GPIO_ENABLE_RUN_LED
static E_GPIO_BLINK_INTERVAL s_Run_LED_Blink_Time   = BLINK_20_MS * 0.5;
#endif

#if GPIO_ENABLE_TX_LED
static int s_tx_blink = 0;
#endif
#if GPIO_ENABLE_RX_LED
static int s_rx_blink = 0;
#endif

/* -------------------------------------------------------------------------- */
/* Local Functions Define                                                     */
static void * Thread_Routine      ( void * );
#if GPIO_ENABLE_ALARM_LED
static void * Thread_Alarm_Routine( void * );
#endif
#if GPIO_ENABLE_RUN_LED
static void * Thread_Run_Routine  ( void * );
#endif
#if GPIO_ENABLE_TX_LED
static void * Thread_TX_Routine   ( void * );
#endif
#if GPIO_ENABLE_RX_LED
static void * Thread_RX_Routine   ( void * );
#endif

/* -------------------------------------------------------------------------- */
/* Global Functions                                                           */
int Get_GPIO( E_GPIO_ID gpio_id )
{
	int nReturn = ERR_FAIL;

	int nResult = IO_LOW;

	nResult = ioctl( s_GPIO_FD, IOCTL_GPIO_READ, (unsigned long)&gpio_id ); 

	if ( 0 > nResult ) goto __error_1;

	nReturn = nResult;
	
__finally:	
	
	return nReturn;

__error_1:
	fw_dbgf( D_ERR, "Unknown GPIO Error. GPIO ID : [%d]\n", gpio_id );
	
	goto __finally;		
}

int Set_GPIO( E_GPIO_ID gpio_id, E_GPIO_LEVEL level )
{
	int nReturn = ERR_FAIL;

	if ( IO_OUT == s_IO[gpio_id].dir )
	{
		if ( 0 > ioctl( s_GPIO_FD, 
		                (IO_LOW == level)?IOCTL_GPIO_OUT_LOW:IOCTL_GPIO_OUT_HIGH,
		                (unsigned long)&gpio_id ) )
			goto __error_1;
	}
	else
		goto __error_2;

	nReturn = ERR_SUCCESS;
	
__finally:	
	return nReturn;

__error_2:
	fw_dbgf( D_ERR, "Failed to change a GPIO state "
                    "because this is Input IO. [%s] \n",
	                s_IO[gpio_id].gpio_name            );
	
	goto __finally;		
__error_1:
	fw_dbgf( D_ERR, "Unknown GPIO Error. GPIO ID : [%d]\n", gpio_id );
	goto __finally;		
}

E_GPIO_DIRECTION Get_Direction( E_GPIO_ID gpio_id )
{
	return s_IO[gpio_id].dir;
}

int Set_Direction( E_GPIO_ID        gpio_id  , 
                   E_GPIO_DIRECTION direction,
                   E_GPIO_LEVEL     level    )
{
	int nReturn = ERR_FAIL;

	if ( 0 > ioctl( s_GPIO_FD, 
	                (IO_OUTPUT == direction)?IOCTL_GPIO_DIR_OUT:IOCTL_GPIO_DIR_IN,
	                (unsigned long)&gpio_id ) )
		goto __error_1;
	                

	s_IO[gpio_id].dir = direction;

	if ( 0 > ioctl( s_GPIO_FD, 
	                (IO_LOW == level)?IOCTL_GPIO_OUT_LOW:IOCTL_GPIO_OUT_HIGH,
	                (unsigned long)&gpio_id ) )
	    goto __error_1;

	nReturn = ERR_SUCCESS;

__finally:	
	return nReturn;

__error_1:
	fw_dbgf( D_ERR, "Unknown GPIO Error. GPIO ID : [%d]\n", gpio_id );
	goto __finally;		
}

#if GPIO_ENABLE_TX_LED
int Set_TX_Blink( void )
{
	s_tx_blink = 2;

	return ERR_SUCCESS;
}
#endif

#if GPIO_ENABLE_RX_LED
int Set_RX_Blink( void )
{
	s_rx_blink = 2;

	return ERR_SUCCESS;
}
#endif

/* -------------------------------------------------------------------------- */
/* Local Functions                                                            */
static int Init( void )
{
	int nReturn = ERR_FAIL;

	/* GPIO Device Open */
	if ( 0 > ( s_GPIO_FD = open( TK_DEV_PIO, O_RDWR ) ) )
		goto __error_1;
	
	memset( s_Is_Alive_Thread, THREAD_ALIVE_OFF, INDEX_THREAD_TOTAL_COUNT );

	/* GPIO Pin Init */
	/*                          Direction, Init Value */
#if GPIO_ENABLE_ALARM_LED
	Set_Direction( ALARM_GREEN, IO_OUT   , IO_LOW );
	Set_Direction( ALARM_RED  , IO_OUT   , IO_LOW );
#endif
#if GPIO_ENABLE_RUN_LED
	Set_Direction( RUN_LED_OFF, IO_OUT   , IO_HIGH );
#endif
#if GPIO_ENABLE_TX_LED
	Set_Direction( TX_LED     , IO_OUT   , IO_LOW );
#endif
#if GPIO_ENABLE_RX_LED
	Set_Direction( RX_LED     , IO_OUT   , IO_LOW );
#endif

	nReturn = ERR_SUCCESS;

__finally:
	return nReturn;

__error_1:
	fw_dbgf( D_ERR, "Failed to open the GPIO Device [%s] \n", TK_DEV_PIO );
	
	goto __finally;
}

static int Release( void )
{
	if ( -1 != s_GPIO_FD ) { close( s_GPIO_FD ); s_GPIO_FD = -1; }

	fw_dbgf( D_FUNC, "Release.\n" );
	
	return ERR_SUCCESS;	
}

/* -------------------------------------------------------------------------- */
/* Main Thread                                                                */
/* -------------------------------------------------------------------------- */
static void * Thread_Routine( void * arg )
{
	/* For Modify Flag */
	int is_modify = 0;
	int nNotifyCount = 0;	

	ST_Function_Table ** ppFrameworkFT = (ST_Function_Table **)arg;
	ST_Function_Table * pFucTable      = NULL;
	ST_NOTIFY_FUNC    * pNotifyFunc    = NULL;	

	ST_NotifyMappingTable * pNMT  = NULL;
	ST_GPIO               * pGPIO = NULL;

	INT08U value = 0;

	int nLoop = 0;
	int nLoop_modify = 0;
	int nLoop_notify = 0;

	fw_dbgf( D_TH, "Thread Start ( GPIO : Main ) \n" );

	s_Is_Alive_Thread[INDEX_THREAD_MAIN] = THREAD_ALIVE_ON;
	
    while ( THREAD_KILL_OFF == s_Is_Kill_Thread )
    {
		/* Sleep */
		sys_sleep( 1 );

		is_modify = 0;

		/* Check GPIO */
		for ( nLoop = 0; 0xFF != s_IO[nLoop].num; nLoop++ )
		{
			if ( THREAD_KILL_ON == s_Is_Kill_Thread ) break;

			/* Only Input */
			if ( IO_IN == s_IO[nLoop].dir )
			{				
				value = Get_GPIO( s_IO[nLoop].num ); /* Read */

				if ( 0 < s_IO[nLoop].inteval )
				{
					if ( s_IO[nLoop].value_default != value )
					{
						if ( 0 == s_IO[nLoop].tickcount )
							s_IO[nLoop].tickcount = get_tickcount();
					}
					else if ( 0 != s_IO[nLoop].tickcount && 
					          s_IO[nLoop].inteval <
					          			getcalctimer(s_IO[nLoop].tickcount) )
					{
						is_modify |= (1 << nLoop);
						s_IO[nLoop].tickcount = 0;
					}
					else
						s_IO[nLoop].tickcount = 0;
				}
				else if ( value != s_IO[nLoop].value )
				{
					is_modify |= (1 << nLoop);
				}

				s_IO[nLoop].value = value;
			}
		}

		/* Call Nofify Function */
		nLoop_modify = 0;
		
		while ( 0    != is_modify             &&
		        32   >  nLoop_modify          && 
		        0xFF != s_IO[nLoop_modify].num  )
		{
			if ( THREAD_KILL_ON == s_Is_Kill_Thread ) break;

			pNMT  = &g_GPIOMappingTable[nLoop_modify];
			pGPIO = &s_IO[nLoop_modify];
			
			if ( ( is_modify & (1 << nLoop_modify) ) &&
			     IO_IN == pGPIO->dir                 &&
			     -1 != pNMT->module_type             &&
			     NULL != ( pFucTable = ppFrameworkFT[pNMT->module_type] ) )
			{
				nNotifyCount = pFucTable->notify_count;
    			pNotifyFunc = *pFucTable->p_notify;

				for ( nLoop_notify = 0;
				      nLoop_notify < nNotifyCount;
				      nLoop_notify++ )
				{
					if ( THREAD_KILL_ON == s_Is_Kill_Thread ) break;

					if ( NOTIFY_KEY      == pNotifyFunc[nLoop_notify].notify_type ||
						 NOTIFY_INTERRUPT== pNotifyFunc[nLoop_notify].notify_type )
					{
						pNotifyFunc[nLoop_notify].func_notify( (void*)pGPIO );
                        break;
                    }
				}
			}

			is_modify &= ~( 1 << nLoop_modify );
			nLoop_modify++;
		}
	}

	s_Is_Alive_Thread[INDEX_THREAD_MAIN] = THREAD_ALIVE_OFF;

	fw_dbgf( D_TH, "Thread Closed ( GPIO : Main ) \n" );
	
	return NULL;
}

#if GPIO_ENABLE_ALARM_LED
static void * Thread_Alarm_Routine( void * arg )
{
	fw_dbgf( D_TH, "Thread Start ( GPIO : Alarm LED ) \n" );

	s_Is_Alive_Thread[INDEX_THREAD_ALARM] = THREAD_ALIVE_ON;

    while ( THREAD_KILL_OFF == s_Is_Kill_Thread )
    {
		if ( NOT_BLINK_OFF == s_Alarm_LED_Blink_Time )
		{
			Set_GPIO( ALARM_RED, IO_HIGH );
			sys_sleep( 100 );
			continue;
		}
		else if ( NOT_BLINK_ON == s_Alarm_LED_Blink_Time )
		{
			Set_GPIO( ALARM_RED, IO_LOW );
			sys_sleep( 100 );
			continue;
		}
		
		Set_GPIO( ALARM_RED, IO_HIGH );

		sys_sleep( s_Alarm_LED_Blink_Time );		

		Set_GPIO( ALARM_RED, IO_LOW  );

		sys_sleep( s_Alarm_LED_Blink_Time );

		sys_sleep( 100 );
	}

	s_Is_Alive_Thread[INDEX_THREAD_ALARM] = THREAD_ALIVE_OFF;

	fw_dbgf( D_TH, "Thread Closed ( GPIO : Alarm LED ) \n" );
	
	return NULL;
}
#endif

#if GPIO_ENABLE_RUN_LED
static void * Thread_Run_Routine( void * arg )
{
	fw_dbgf( D_TH, "Thread Start ( GPIO : Run LED ) \n" );

	s_Is_Alive_Thread[INDEX_THREAD_RUN] = THREAD_ALIVE_ON;

    while ( THREAD_KILL_OFF == s_Is_Kill_Thread )
    {
		if ( NOT_BLINK_OFF == s_Run_LED_Blink_Time )
		{
			Set_GPIO( ALARM_GREEN, IO_HIGH );
			sys_sleep( 100 );
			continue;
		}
		else if ( NOT_BLINK_ON == s_Run_LED_Blink_Time )
		{
			Set_GPIO( ALARM_GREEN, IO_LOW );
			sys_sleep( 100 );
			continue;
		}
		
		Set_GPIO( ALARM_GREEN, IO_HIGH );

		/*
		sys_sleep( s_Run_LED_Blink_Time );
		*/
		if ( THREAD_KILL_OFF == s_Is_Kill_Thread ) break;
		sys_sleep( 500 );		
		
		Set_GPIO( ALARM_GREEN, IO_LOW  );

		if ( THREAD_KILL_OFF == s_Is_Kill_Thread ) break;
		sys_sleep( 500 );
	}

	s_Is_Alive_Thread[INDEX_THREAD_RUN] = THREAD_ALIVE_OFF;

	fw_dbgf( D_TH, "Thread Closed ( GPIO : Run LED ) \n" );
	
	return NULL;
}
#endif

#if GPIO_ENABLE_TX_LED
static void * Thread_TX_Routine( void * arg )
{
	fw_dbgf( D_TH, "Thread Start ( GPIO : TX ) \n" );
	
	s_Is_Alive_Thread[INDEX_THREAD_TX] = THREAD_ALIVE_ON;

    while ( THREAD_KILL_OFF == s_Is_Kill_Thread )
    {
		if (s_tx_blink > 0)
		{
			s_tx_blink--;
			Set_GPIO( TX_LED, IO_HIGH );
		}
		else if ( 0 == s_tx_blink )
		{
			Set_GPIO( TX_LED, IO_LOW );
			s_tx_blink = -1;
		}

		sys_sleep( 10 );
	}

	s_Is_Alive_Thread[INDEX_THREAD_TX] = THREAD_ALIVE_OFF;

	fw_dbgf( D_TH, "Thread Closed ( GPIO : TX ) \n" );
	
	return NULL;
}
#endif

#if GPIO_ENABLE_RX_LED
static void * Thread_RX_Routine( void * arg )
{
	fw_dbgf( D_TH, "Thread Start ( GPIO : RX ) \n" );
	
	s_Is_Alive_Thread[INDEX_THREAD_RX] = THREAD_ALIVE_ON;

    while ( THREAD_KILL_OFF == s_Is_Kill_Thread )
    {
		if (s_rx_blink > 0)
		{
			s_rx_blink--;
			Set_GPIO( RX_LED, IO_HIGH );
		}
		else if ( 0 == s_rx_blink )
		{
			Set_GPIO( RX_LED, IO_LOW );
			s_rx_blink = -1;
		}

		sys_sleep( 10 );
	}

	s_Is_Alive_Thread[INDEX_THREAD_RX] = THREAD_ALIVE_OFF;

	fw_dbgf( D_TH, "Thread Closed ( GPIO : RX ) \n" );
	
	return NULL;
}
#endif

/* -------------------------------------------------------------------------- */
/* External Functions                                                         */
/* -------------------------------------------------------------------------- */
int GPIO_Start( ST_Function_Table ** func_table )
{
	int nReturn = ERR_FAIL;

	pthread_attr_t attr;

	s_Framework_Function_Table = func_table;

	/* Init */
	if ( ERR_FAIL == Init( ) )
		goto __error_1;

	/* Thread Create */
	if( 0 != pthread_attr_init( &attr ) )
	{
		fw_dbgf( D_ERR, "Failed to call pthread_attr_init \n" );

		goto __error_2;	
	}

	if( 0 != pthread_attr_setdetachstate( &attr, PTHREAD_CREATE_DETACHED ) ) 
	{
		fw_dbgf( D_ERR, "Failed to call pthread_attr_setdetachstate \n" );
		
		goto __error_3;	
	}

	if( 0 != pthread_create( &thread_id[INDEX_THREAD_MAIN]     , 
                             &attr                             ,
                             &Thread_Routine                   ,
                             (void*)s_Framework_Function_Table ) )
	{
		fw_dbgf( D_ERR, "Failed to call pthread_create "
						"for Thread_Routine thread. \n" );
		
		goto __error_3;	
	}
#if GPIO_ENABLE_ALARM_LED
	if( 0 != pthread_create( &thread_id[INDEX_THREAD_ALARM], 
	                             &attr                         ,
	                             &Thread_Alarm_Routine         ,
	                             NULL                          ) )
	{
		fw_dbgf( D_ERR, "Failed to call pthread_create "
		                "for Thread_Blink_Routine thread. \n" );
		
		goto __error_3;	
	}
#endif
#if GPIO_ENABLE_RUN_LED
	if( 0 != pthread_create( &thread_id[INDEX_THREAD_RUN], 
                             &attr                       ,
                             &Thread_Run_Routine         ,
                             NULL                        ) )
	{
		fw_dbgf( D_ERR, "Failed to call pthread_create "
		                "for Thread_Blink_Routine thread. \n" );
		
		goto __error_3;	
	}
#endif
#if GPIO_ENABLE_TX_LED	
	if( 0 != pthread_create( &thread_id[INDEX_THREAD_TX], 
	                             &attr                      ,
	                             &Thread_TX_Routine         ,
	                             NULL                       ) )
	{
		fw_dbgf( D_ERR, "Failed to call pthread_create "
		                "for Thread_TX_Routine thread. \n" );
		
		goto __error_3;	
	}
#endif
#if GPIO_ENABLE_RX_LED
	if( 0 != pthread_create( &thread_id[INDEX_THREAD_RX], 
                             &attr                      ,
                             &Thread_RX_Routine         ,
                             NULL                       ) )
	{
		fw_dbgf( D_ERR, "Failed to call pthread_create "
		                "for Thread_RX_Routine thread. \n" );
		
		goto __error_3;	
	}
#endif

	pthread_attr_destroy( &attr );

	nReturn = ERR_SUCCESS;

	fw_dbgf( D_FUNC, "Init - Success \n" );

__finally:
	return nReturn;

__error_3:
	pthread_attr_destroy( &attr );
__error_2:
	goto __finally;
__error_1:
	fw_dbgf( D_ERR, "Init Error. \n" );
	goto __finally;
}

int GPIO_Stop( void )
{
	int nReturn = ERR_FAIL;

	int nLoop = 100;
	int nLoopInternal = 0;
	int isKilled = 0;

	/* Notify to stop */
	s_Is_Kill_Thread = THREAD_KILL_ON;

	nLoop = 100;

	do
	{
		nLoopInternal = 0;
		isKilled      = 0;
		
		do 
		{
			if ( THREAD_ALIVE_OFF == s_Is_Alive_Thread[nLoopInternal] )
			{
				if ( INDEX_THREAD_TOTAL_COUNT == ++isKilled )
					break;
			}
			
		} while ( INDEX_THREAD_TOTAL_COUNT > ++nLoopInternal );		

		if ( INDEX_THREAD_TOTAL_COUNT == isKilled ) break;

		sys_sleep( 50 );

	}while ( --nLoop );

	if ( ERR_FAIL == ( nReturn = Release() ) )
		goto __error_1;

	fw_dbgf( D_FUNC, "End. \n" );		
		
	nReturn = ERR_SUCCESS;

__finally:
	return nReturn;

__error_1:
	fw_dbgf( D_ERR, "Failed to call the Release()\n" );
	goto __finally;
}

int GPIO_Stop_Signal( void )
{
	/* Notify to stop */
	s_Is_Kill_Thread = THREAD_KILL_ON;

	return ERR_SUCCESS;
}

#if 0
/* -------------------------------------------------------------------------- */
/* GPIO Test                                                                  */
static void * Thread_Test( void * arg )
{
	int onoff = 1;
	int nLoop = 0;
	
	fw_dbgf( D_TH, "Thread Start ( GPIO : Thread_Test ) \n" );
	
	s_Is_Alive_Thread[INDEX_THREAD_RX] = THREAD_ALIVE_ON;

	for( nLoop = 0; nLoop < GPIO_ID_MAX; nLoop++ )
	{
		s_IO[nLoop].dir = IO_OUT;
		if ( 0 > ioctl( s_GPIO_FD, IOCTL_GPIO_DIR_OUT, (unsigned long)&nLoop ) )
		{
			fw_dbgf( D_TH, "Unknown Error!! \n" );
			fw_dbgf( D_TH, "Thread Closed ( GPIO : Thread_Test ) \n" );
			
			return NULL;
		}
	}

    while ( THREAD_KILL_OFF == s_Is_Kill_Thread )
    {
		if (onoff)
		{
			onoff = 0;
			
			for( nLoop = 0; nLoop < GPIO_ID_MAX; nLoop++ )
			{		
				Set_GPIO( nLoop , IO_HIGH );
			}
		}
		else	
		{
			onoff = 1;
			
			for( nLoop = 0; nLoop < GPIO_ID_MAX; nLoop++ )
			{		
				Set_GPIO( nLoop , IO_LOW );
			}
		}

		sys_sleep( 500 );
	}

	s_Is_Alive_Thread[INDEX_THREAD_RX] = THREAD_ALIVE_OFF;

	fw_dbgf( D_TH, "Thread Closed ( GPIO : Thread_Test ) \n" );
	
	return NULL;
}

int GPIO_Test_Start( void )
{
	int nReturn = ERR_FAIL;

	pthread_attr_t attr;

	fw_dbgf( D_FUNC, "Start. \n" );

	/* GPIO Devie Open */
	if ( -1 == ( s_GPIO_FD = open( TK_DEV_PIO, O_RDWR ) ) )
		goto __error_1;

	/* Thread Create */
	if( 0 != pthread_attr_init( &attr ) )
	{
		fw_dbgf( D_ERR, "Failed to call pthread_attr_init \n" );

		goto __error_2;	
	}

 	if( 0 != pthread_attr_setdetachstate( &attr, PTHREAD_CREATE_DETACHED ) ) 
	{
		fw_dbgf( D_ERR, "Failed to call pthread_attr_setdetachstate \n" );
		
		goto __error_3;	
	}

	if( 0 != pthread_create( &thread_id[INDEX_THREAD_MAIN], 
                             &attr                        ,
                             &Thread_Test                 ,
                             (void*)NULL )                )
	{
		fw_dbgf( D_ERR, "Failed to call pthread_create for "
		                "Thread_Routine thread. \n" );
		
		goto __error_3;	
	}

	pthread_attr_destroy( &attr );

	nReturn = ERR_SUCCESS;

__finally:
	return nReturn;

__error_3:
	pthread_attr_destroy( &attr );
__error_2:
	goto __finally;
__error_1:
	fw_dbgf( D_ERR, "Failed to open the GPIO Device [%s] \n", TK_DEV_PIO );
	
	goto __finally;	
	
}

int GPIO_Test_Stop( void )
{
	int nReturn = ERR_FAIL;

	int nLoop = 100;
	int isKilled = 0;

	/* Notify to stop */
	s_Is_Kill_Thread = THREAD_KILL_ON;

	nLoop = 100;

	do
	{
		isKilled = 0;
		
		if ( THREAD_ALIVE_OFF == s_Is_Alive_Thread[INDEX_THREAD_MAIN] )
			isKilled++;

		if ( isKilled ) break;

		sys_sleep( 50 );

	}while ( --nLoop );

	if ( ERR_FAIL == ( nReturn = Release() ) )
		goto __error_1;

	fw_dbgf( D_FUNC, "End. \n" );		
		
	nReturn = ERR_SUCCESS;

__finally:
	return nReturn;

__error_1:
	fw_dbgf( D_ERR, "Failed to call the Release()\n" );
	goto __finally;
}
#endif