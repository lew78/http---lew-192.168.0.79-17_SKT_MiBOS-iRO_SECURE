#include "common_header.h"
#include "agent_define.h"
#include "libsemaphore.h"
#include "queue.h"
#include "framework_conf.h"
#include "agent_define.h"
#include "agent.h"
#include "update.h"

#include "debug.h"
#include "netconf.h"
#include "command.h"

#include "udp_debug.h"
#include "serial.h"
#include "udp.h"
#include "tcp.h"
#include "adc.h" /* for CPU ADC */
#include "spi.h" /* for SPI ADC */
#include "gpio.h"
#include "netmon.h"
#include "at24.h"
#include "gpio_expander.h"
#include "rtc.h"

#include "node_table.h"
#include "transport.h"

#include <sys/socket.h>
#include <netinet/in.h>
#include <arpa/inet.h>

#include "framework.h"

/*////////////////////////////////////////////////////////////////////////////*/
/* Debug                                                                      */
#define D_QUE  ( D_FRAMEWORK | D2_DEBUG | D1_L0     )
#define D_FUNC ( D_FRAMEWORK | D2_DEBUG | D1_FUNC   )
#define D_TH   ( D_FRAMEWORK | D2_DEBUG | D1_THREAD )
#define D_INFO ( D_FRAMEWORK | D2_INFO    )
#define D_WN   ( D_FRAMEWORK | D2_WARNING )
#define D_ERR  ( D_FRAMEWORK | D2_ERR     )

/*////////////////////////////////////////////////////////////////////////////*/
/* Global Variables                                                           */
int thread_disable_check = 0;

ST_SemaphoreTable * g_framework_SemaphoreTable; /* Framework Semaphore */
ST_Debug          * g_Debug                   ; /* Debug Configuration */

/*////////////////////////////////////////////////////////////////////////////*/
/* Local Variables                                                            */

/* Thread */
#define FW_THREAD_COUNT 3
static int s_Is_Kill_Thread  = THREAD_KILL_OFF ;
static int s_Is_Alive_Thread[FW_THREAD_COUNT] = { THREAD_ALIVE_OFF,
                                                  THREAD_ALIVE_OFF,
												  THREAD_ALIVE_OFF };

static pthread_t thread_id[FW_THREAD_COUNT];

static ST_NetConf *         s_NetConf                  = NULL;
static ST_QUEUE *           s_FW_Queue                 = NULL;
static ST_Function_Table ** s_Framework_Function_Table = NULL;
static ST_Command_Table     s_Command_Table                  ;

/* Configuration File */
static int * s_framework_config_is_modify = NULL;
static int   s_Force_Conf_Update          = 0   ;

/* System Reboot Function */
static void (*s_Reboot_func)(void) = NULL;

/* -------------------------------------------------------------------------- */
/* Local Functions                                                            */
static void * Framework_Routine_Conf ( void * );
static void * Framework_Routine_Queue( void * );
static void * Framework_Routine_Cache( void * );

static void Force_Conf_Update( void );
static int Framework_Release( void );

static int Framework_Init( void )
{
    int nReturn = ERR_FAIL;

    int  nCount      = 0;
    char sem_name[10]   ;

   	INT32U remote_IP = 0;
    INT32U DebugPort = 0;

#if NET_IP_TYPE == 4
/* IP4 */
	char IPAddr [16];
	char GWAddr [16];
	char MACAddr[13];
#else
/* IP6 */
	char IPAddr6 [40];
	char GWAddr6 [40];
	char prefix;

	INT32U * upIPAddr6 = NULL;
	INT32U * upGWAddr6 = NULL;
	INT08U upprefix = 0;
#endif

    pthread_attr_t attr;

	fw_dbgf( D_FUNC, "Start \n" );

    /* ---------------------------------------------------------------------- */
    /* System Semaphore Init */
    /* ---------------------------------------------------------------------- */
    g_framework_SemaphoreTable = TK_ALLOC( ST_SemaphoreTable  ,
                                           FRAMEWORK_SMPR_MAX );

    if ( NULL == g_framework_SemaphoreTable )
        goto __error_1;
    else
    {
        for ( nCount = 0; nCount < (FRAMEWORK_SMPR_MAX); nCount++ )
        {
            snprintf( sem_name, sizeof(sem_name), "fw_sem%d", nCount );	//semgrep	sprintf( sem_name, "fw_sem%d", nCount );

            g_framework_SemaphoreTable[nCount].sem    = create_sem( sem_name );
            g_framework_SemaphoreTable[nCount].index  = nCount                ;

            if ( NULL == g_framework_SemaphoreTable[nCount].sem )
            {
                goto __error_2;
            }
        }
    }

    /* ---------------------------------------------------------------------- */
    /* Queue Init */
    /* ---------------------------------------------------------------------- */
    if ( NULL == ( s_FW_Queue = TK_ALLOC( ST_QUEUE, FW_Q_MAX_COUNT ) ) )
        goto __error_3;

    init_Queue_Limit( g_Queue_Limit_Table );

    /* ---------------------------------------------------------------------- */
    /* Configuration Init */
    /* ---------------------------------------------------------------------- */
    s_framework_config_is_modify = get_config_modify();

	/* ---------------------------------------------------------------------- */
	/* Function Table Init */
	/* ---------------------------------------------------------------------- */
	if ( NULL == ( s_Framework_Function_Table = (ST_Function_Table **)tk_calloc_checked( AGENT_MAX, sizeof(ST_Function_Table *) ) ) )		//semgrep	if ( NULL == ( s_Framework_Function_Table = TK_ALLOC_SAFE( ST_Function_Table *, AGENT_MAX ) ) )
		goto __error_4;

	/* ---------------------------------------------------------------------- */
	/* Debug Setup */
	/* ---------------------------------------------------------------------- */
	if (NULL == ( g_Debug = Debug_Register( s_Framework_Function_Table,
	                                        "info"                    ) ) )
		goto __error_5;

	Transport_Setup( &s_FW_Queue, &g_Debug );

	g_Debug->get_IP_a( g_Debug, (INT08U*)&remote_IP );
    DebugPort = g_Debug->get_Port( g_Debug );

    if ( ERR_FAIL == (nReturn = UDP_Debug_Start( &s_FW_Queue,
                                                 remote_IP  ,
                                                 DebugPort  ) ) )
        goto __error_6;

    /* ---------------------------------------------------------------------- */
    /* System Path Setup */
    /* ---------------------------------------------------------------------- */
	Update_Init();

	/* Print Queue Information */
	fw_dbg( D_INFO, "----------------------------------------\n" );
	fw_dbg( D_INFO, " Queue Count : [ %d ] \n", FW_Q_MAX_COUNT);
	fw_dbg( D_INFO, "----------------------------------------\n" );

	/* ---------------------------------------------------------------------- */
	/* Net Configuration */
	/* ---------------------------------------------------------------------- */
	if (NULL == ( s_NetConf = NetConf_Register( s_Framework_Function_Table,
	                                            1                         ,
	                                            "network"                 ) ) )
		goto __error_7;

	/* ---------------------------------------------------------------------- */
	/* Command Setup */
	/* ---------------------------------------------------------------------- */
	if ( ERR_FAIL == install_command( &s_Command_Table          ,
                                      s_Framework_Function_Table,
                                      s_NetConf                 ,
                                      s_FW_Queue                ,
                                      s_Reboot_func             ,
                                      Force_Conf_Update         ) )
		goto __error_8;

	setup_command( &s_Command_Table );

	/* ---------------------------------------------------------------------- */
	/* Network Setup */
	/* ---------------------------------------------------------------------- */
#if NET_IP_TYPE == 4
	ST_NetConf network_set;
	memset( &network_set,0, sizeof(network_set) );

	command( COMMAND_NET_CONF_GET, &network_set );
	command( COMMAND_NET_CONF_SET, &network_set );

	snprintf( IPAddr, sizeof(IPAddr), "%d.%d.%d.%d",
		network_set.IP[0],
		network_set.IP[1],
		network_set.IP[2],
		network_set.IP[3]);	//semgrep	sprintf( IPAddr, "%d.%d.%d.%d", ... );
	snprintf( GWAddr, sizeof(GWAddr), "%d.%d.%d.%d",
		network_set.GW[0],
		network_set.GW[1],
		network_set.GW[2],
		network_set.GW[3]);	//semgrep	sprintf( GWAddr, "%d.%d.%d.%d", ... );
	byte2hex( network_set.MAC, 6, MACAddr );

	fw_dbg( D_INFO, "----------------------------------------\n" );
	fw_dbg( D_INFO, " Network IP[ %s ] GW[ %s ] MAC [ %s ] \n", IPAddr, GWAddr, MACAddr);
	fw_dbg( D_INFO, "----------------------------------------\n" );
#else
	ST_NetConf network_set;
	memset( &network_set,0, sizeof(network_set) );
	memset( &IPAddr6,0, sizeof(IPAddr6) );
	memset( &GWAddr6,0, sizeof(GWAddr6) );

	command( COMMAND_NET_CONF_GET, &network_set );

	snprintf( IPAddr6, sizeof(IPAddr6), "%x:%x:%x:%x%x:%x:%x:%x",
		network_set.IP6[0], network_set.IP6[1],
		network_set.IP6[2], network_set.IP6[3],
		network_set.IP6[4], network_set.IP6[5],
		network_set.IP6[6], network_set.IP6[7] );	//semgrep	sprintf( IPAddr6,"%x:%x:%x:%x%x:%x:%x:%x", ... );

	snprintf( GWAddr6, sizeof(GWAddr6), "%x:%x:%x:%x%x:%x:%x:%x",
		network_set.GW6[0], network_set.GW6[1],
		network_set.GW6[2], network_set.GW6[3],
		network_set.GW6[4], network_set.GW6[5],
		network_set.GW6[6], network_set.GW6[7] );	//semgrep	sprintf( GWAddr6,"%x:%x:%x:%x%x:%x:%x:%x", ... );

	fw_dbg( D_INFO, "----------------------------------------\n" );
	fw_dbg( D_INFO, " Network IP6[ %s/%d ] GW6 [ %s ] \n",
									IPAddr6, network_set.IP6_PRFX, GWAddr6);
	fw_dbg( D_INFO, "----------------------------------------\n" );

	command( COMMAND_NET_CONF_SET, &network_set );

	memset( &network_set,0, sizeof(network_set) );
	memset( &IPAddr6,0, sizeof(IPAddr6) );
	memset( &GWAddr6,0, sizeof(GWAddr6) );

	command( COMMAND_NET_CONF_GET, &network_set );

	snprintf(IPAddr6, sizeof(IPAddr6), "%x:%x:%x:%x%x:%x:%x:%x",
		network_set.IP6[0], network_set.IP6[1],
		network_set.IP6[2], network_set.IP6[3],
		network_set.IP6[4], network_set.IP6[5],
		network_set.IP6[6], network_set.IP6[7] );	//semgrep	sprintf(IPAddr6,"%x:%x:%x:%x%x:%x:%x:%x", ... );

	snprintf(GWAddr6, sizeof(GWAddr6), "%x:%x:%x:%x%x:%x:%x:%x",
		network_set.GW6[0], network_set.GW6[1],
		network_set.GW6[2], network_set.GW6[3],
		network_set.GW6[4], network_set.GW6[5],
		network_set.GW6[6], network_set.GW6[7] );	//semgrep	sprintf(GWAddr6,"%x:%x:%x:%x%x:%x:%x:%x", ... );

	fw_dbg( D_INFO, "----------------------------------------\n" );
	fw_dbg( D_INFO, " New  Network IP6[ %s/%d ] GW6 [ %s ] \n",
									IPAddr6, network_set.IP6_PRFX, GWAddr6);
	fw_dbg( D_INFO, "----------------------------------------\n" );
#endif /* #if NET_IP_TYPE == 4 */

#if DHCP_DAEMON_ENABLE
/* !! Check NET_USB_ENABLE */
	{
		dhcpclient_daemon("stop",1);

		ST_NetConf network_get;

		command( COMMAND_USBNET_CONF_SET, s_NetConf );

		command( COMMAND_USBNET_CONF_GET, &network_get );

		fw_dbg( D_INFO, "[USB IP/MAC Get] ip [%d.%d.%d.%d] "
		               "MAC [%02x:%02x:%02x:%02x:%02x:%02x]\n",
			network_get.USBIP[0],
			network_get.USBIP[1],
			network_get.USBIP[2],
			network_get.USBIP[3],
			network_get.USBMAC[0],
			network_get.USBMAC[1],
			network_get.USBMAC[2],
			network_get.USBMAC[3],
			network_get.USBMAC[4],
			network_get.USBMAC[5]);

		/*
		command(COMMAND_USBNET_CONF_SET, &network_get);
		dhcpclient_daemon("start",1);
		set_usbnetdev(IPAddr, MACAddr);
		*/
	}
#endif
	/* ---------------------------------------------------------------------- */
	/* FTP Setup */
	/* ---------------------------------------------------------------------- */
	sys_mkdir( FTP_ROOT_PATH             , 755 );
	sys_mkdir( FTP_ZIP_PATH              , 755 );
	sys_mkdir( FTP_FIRMWARE_PATH         , 755 );
	sys_mkdir( DOWNLOAD_PATH             , 755 );
	sys_mkdir( DOWNLOAD_UNZIP_PATH       , 755 );
	sys_mkdir( DOWNLOAD_UBOOT_UNZIP_PATH , 755 );
	sys_mkdir( DOWNLOAD_RCUZIP_UNZIP_PATH, 755 );
	sys_mkdir( FTP_ZIP_OLD_PATH          , 755 );
	sys_mkdir( SYSTEM_PATH               , 755 );
	sys_mkdir( PVS_PATH                  , 755 );
	sys_mkdir( CMS_PATH                  , 755 );
	sys_mkdir( BAK_PATH                  , 777 );
	sys_mkdir( LOG_PATH                  , 755 );
	sys_mkdir( DLOG_PATH                 , 755 );
	sys_mkdir( LOG_PATH_ALRMHIS          , 755 );
	sys_mkdir( LOG_PATH_NV_ALRM          , 755 );
	sys_mkdir( LOG_PATH_NV_RST_EVENT     , 755 );
	sys_mkdir( LOG_PATH_NV_CMD_EVENT     , 755 );
	sys_mkdir( LOG_PATH_TMP              , 755 );

	/* ---------------------------------------------------------------------- */
	/* SPI ADC Setup */
	/* ---------------------------------------------------------------------- */
#if ADC_SPI
	SPI_Init();
#else
	ADC_Init();
#endif

	/* ---------------------------------------------------------------------- */
	/* AT24( EEPROM ) & GPIO Expander Setup */
	/* ---------------------------------------------------------------------- */
#if AT24_EEPEOM
	AT24_Init();
#endif
#if GPIO_EXPANDER
	GPIO_Expander_Init();
#endif

	/* ---------------------------------------------------------------------- */
	/* RTC Setup */
	/* ---------------------------------------------------------------------- */
	RTC_Init();

    /* ---------------------------------------------------------------------- */
    /* Thread Create */
    /* ---------------------------------------------------------------------- */
	if( 0 != pthread_attr_init( &attr ) )
		goto __error_9;

	if( 0 != pthread_attr_setdetachstate( &attr, PTHREAD_CREATE_DETACHED ) )
		goto __error_10;

	if( 0 != pthread_create( &thread_id[0]          ,
                             &attr                  ,
                             &Framework_Routine_Conf,
                             NULL                   ) )
		goto __error_10;

	if( 0 != pthread_create( &thread_id[1]           ,
                             &attr                   ,
                             &Framework_Routine_Queue,
                             NULL                    ) )
		goto __error_10;

	if( 0 != pthread_create( &thread_id[2]           ,
                             &attr                   ,
                             &Framework_Routine_Cache,
                             NULL                    ) )
		goto __error_10;

	pthread_attr_destroy( &attr );

    nReturn = ERR_SUCCESS;

	fw_dbgf( D_FUNC, "End - Success \n" );
__finally:
    return nReturn;

__error_10:
	fw_dbgf( D_ERR, "Not create a thread\n" );
	pthread_attr_destroy( &attr );
	goto __clear;
__error_9:
	fw_dbgf( D_ERR, "A Thread Attribute is not setting. \n" );
	goto __clear;
__error_8:
	fw_dbgf( D_ERR, "Failed to setup Command Install\n" );
	goto __clear;
__error_7:
	fw_dbgf( D_ERR, "Net Configuration is failed.\n" );
	goto __clear;
__error_6:
	fw_dbgf( D_ERR, "Debug(UDP) Register is failed.\n" );
	goto __clear;
__error_5:
	fw_dbgf( D_ERR, "Debug Configuration is failed.\n" );
	goto __clear;
__error_4:
	fw_dbgf( D_ERR, "Function Table free. e(6 or 7)\n" );
__error_3:
__error_2:
__error_1:

__clear:
    Framework_Release();
    g_framework_SemaphoreTable = NULL;
    goto __finally;
}

/*
 Don't call directly, this function should be called from Framework_Stop.
 */
static int Framework_Release( void )
{
    int nReturn = ERR_FAIL;

    int  nCount       = 0;
    char sem_name[10]    ;

    ST_QUEUE * pQueue = NULL;

#if ADC_SPI /* Release SPI ADC or General ADC */
    SPI_Release();
#else
	ADC_Release();
#endif

#if AT24_EEPEOM /* Release AT24 : EEPROM */
	AT24_Release();
#endif
#if GPIO_EXPANDER /* Release GPIO Expander */
	GPIO_Expander_Release();
#endif

	RTC_Release(); /* Release RTC */

	/* Release Semaphoer */
    if ( NULL != g_framework_SemaphoreTable )
    {
        for ( nCount = 0; nCount < FRAMEWORK_SMPR_MAX; nCount++ )
        {
            snprintf( sem_name, sizeof(sem_name), "fw_sem%d", nCount );	//semgrep	sprintf( sem_name, "fw_sem%d", nCount );

            destroy_sem( g_framework_SemaphoreTable[nCount].sem );
        }

        TK_FREE( g_framework_SemaphoreTable );
    }

	/* Release Queue */
    destory_Queue_Limit();

    if ( NULL != s_FW_Queue)
    {
        for ( nCount = 0; nCount < FW_Q_MAX_COUNT; nCount++ )
        {
        	pQueue = s_FW_Queue + nCount;

            if ( NULL == pQueue ) Queue_Release( &pQueue );
        }

    	TK_FREE(s_FW_Queue);
    }

    uninstall_command( &s_Command_Table ); /* Release the Command Table */

    NetConf_Unregister( s_NetConf ); /* Release a netconf */

	Debug_Unregister( g_Debug ); /* Release a debug */

	/* Stop UDP Debug */
	UDP_Debug_Stop_Signal();
	UDP_Debug_Stop();

	/* Release a Nofity & etc Funtion Table */
	TK_FREE( s_Framework_Function_Table );

    nReturn = ERR_SUCCESS;

    return nReturn;
}

/* -------------------------------------------------------------------------- */
/* Global Functions                                                           */
int Framework_Start( void * rebootfunc )
{
    int nReturn = ERR_FAIL;

    INT32U local_IP  = 0;
    INT32U modem_IP  = 0;

    /* ---------------------------------------------------------------------- */
    /* Init */
    /* ---------------------------------------------------------------------- */
    s_Reboot_func = (void (*)(void))rebootfunc;

    fw_dbgf( D_FUNC, "Start \n" );

#if 1
    /* ---------------------------------------------------------------------- */
    /* Framework Init */
    if ( ERR_FAIL == ( nReturn = Framework_Init( ) ) )
        goto __error_1;
#endif
#if 1
    /* ---------------------------------------------------------------------- */
    /* Serial Start */
    if ( ERR_FAIL == (nReturn = Serial_Start( &s_FW_Queue ) ) )
        goto __error_2;
#endif
#if 1
    /* ---------------------------------------------------------------------- */
    /* Network Start */
    Node_table_Start();

    s_NetConf->get_IP_a   ( s_NetConf, (INT08U *)&local_IP );
#if NET_USB_ENABLE
	s_NetConf->get_USBIP_a( s_NetConf, (INT08U *)&modem_IP );
#else
	modem_IP = 0;
#endif
    if ( ERR_FAIL == (nReturn = UDP_Start( &s_FW_Queue, local_IP, modem_IP ) ) )
        goto __error_3;

    if ( ERR_FAIL == (nReturn = TCP_Start( &s_FW_Queue ) ) )
        goto __error_4;
#endif
#if 1
    /* ---------------------------------------------------------------------- */
    /* GPIO Start */
    if ( ERR_FAIL == ( nReturn = GPIO_Start( s_Framework_Function_Table ) ) )
        goto __error_5;
#endif
#if 1
    /* ---------------------------------------------------------------------- */
    /* Network Monitor Start */
    if ( ERR_FAIL == ( nReturn = NETMON_Start( s_Framework_Function_Table ) ) )
        goto __error_6;
#endif
#if 1
    /* ---------------------------------------------------------------------- */
    /* Agent Start */
    if ( ERR_FAIL == (nReturn = Agent_Start( &s_FW_Queue               ,
                                             s_Framework_Function_Table,
                                             &s_Command_Table          ) ) )
        goto __error_7;
#endif

    config_backup_all();

    nReturn = ERR_SUCCESS;

    fw_dbgf( D_FUNC, "End - Success\n" );

__finally:
    return nReturn;

__error_7:
	fw_dbgf( D_ERR, "Failed to start a Agent Service. \n" );
	goto __clear;
__error_6:
	fw_dbgf( D_ERR, "Failed to start a Network Monitor. \n" );
	goto __clear;
__error_5:
	fw_dbgf( D_ERR, "Failed to start a GPIO Service. \n" );
	goto __clear;
__error_4:
    fw_dbgf( D_ERR, "Failed to start a TCP Middle Layer. \n" );
	goto __clear;
__error_3:
    fw_dbgf( D_ERR, "Failed to start a UDP Middle Layer. \n" );
	goto __clear;
__error_2:
    fw_dbgf( D_ERR, "Failed to start a Serial Middle Layer. \n" );
	goto __clear;
__error_1:
    fw_dbgf( D_ERR, "Framework_Init Failed \n" );

__clear:
    Framework_Stop( );
    goto __finally;
}

int Framework_Stop( )
{
	/* Check Thread */
	int nLoop = 100;
	int nLoopInternal = 0;
	int isKilled = 0;

	s_Is_Kill_Thread = THREAD_KILL_ON;

	do
	{
		nLoopInternal = 0;
		isKilled      = 0;

		do
		{
			if ( THREAD_ALIVE_OFF == s_Is_Alive_Thread[nLoopInternal] )
			{
				if ( FW_THREAD_COUNT == ++isKilled )
					break;
			}

		} while ( FW_THREAD_COUNT > ++nLoopInternal );

		if ( FW_THREAD_COUNT == isKilled ) break;

		sys_sleep( 50 );

	}while ( --nLoop );

	/* Stop Signal */
	Agent_Stop_Signal ();
	NETMON_Stop_Signal();
	GPIO_Stop_Signal  ();
	Serial_Stop_Signal();
	TCP_Stop_Signal   ();
	UDP_Stop_Signal   ();

	/* Stop */
	Agent_Stop ();
	NETMON_Stop();
    GPIO_Stop  ();
    Serial_Stop();
    TCP_Stop   ();
    UDP_Stop   ();
    Node_table_Stop();

   	fw_dbgf( D_FUNC, "End.\n" );

    /* Release */
    Framework_Release();

    return ERR_SUCCESS;
}


void Force_Conf_Update( void )
{
	s_Force_Conf_Update = 1;
}

/* -------------------------------------------------------------------------- */
/* Main Thread                                                                */
static void * Framework_Routine_Conf( void * arg )
{
	/* Notify of configuration save */
	int nNotifyCount = 0;

	ST_Function_Table * pFucTable   = NULL;
	ST_NOTIFY_FUNC    * pNotifyFunc = NULL;

	/* For save of configuration files */
	int configCheckCount = FW_TRD_Check_Count;

	int config_is_modify   = 0;
	int ca_map_table_index = 0;

	int once_write_config  = 0;

	/* For backup of configuration file */
	INT32U backup_duration = get_tickcount();

	int nLoop = 0;

    fw_dbgf( D_TH, "Thread Start ( Framework Conf ) \n" );

	s_Is_Alive_Thread[0] = THREAD_ALIVE_ON;
#if 0
/*
	Sample : File Save
*/
	*s_framework_config_is_modify = 0x00000008;
#endif
    while ( THREAD_KILL_OFF == s_Is_Kill_Thread )
    {
    	if ( !s_Force_Conf_Update )
    	{
	    	/* Backup for configuration files */
	    	if( FW_CONFIG_SAVE_TIME < getcalctimer( backup_duration ) )
	    	{
				backup_duration = get_tickcount();

				if ( once_write_config )
					config_backup_all();

				once_write_config = 0;
	    	}

			/* Sleep */
			sys_sleep( FW_TRD_Check_Sleep_Time );

			/* Save for configuration files */
			if ( NULL == s_framework_config_is_modify )
				continue;

			if ( 0 != configCheckCount-- )
				continue;

			if ( 0 == configCheckCount &&  0 == *s_framework_config_is_modify )
			{
				configCheckCount = FW_TRD_Check_Count;
				continue;
			}
		}

		configCheckCount = FW_TRD_Check_Count;

		config_is_modify = 1;
		ca_map_table_index = 0;

		while ( 0 != config_is_modify )
		{
			if ( *s_framework_config_is_modify & config_is_modify )
			{
	        	pFucTable = s_Framework_Function_Table[g_ConfMappingTable[ca_map_table_index].module_type];
				nNotifyCount = pFucTable->notify_count;
				pNotifyFunc = *pFucTable->p_notify;

				for ( nLoop = 0; nLoop < nNotifyCount; nLoop++ )
				{
					if ( NOTIFY_CONFIG == pNotifyFunc[nLoop].notify_type )
					{
						if ( MODULE_NETCONF == g_ConfMappingTable[ca_map_table_index].module_type )
							pNotifyFunc[nLoop].func_notify( s_NetConf );
						else
							pNotifyFunc[nLoop].func_notify(&g_ConfMappingTable[ca_map_table_index].source_notify );

						*s_framework_config_is_modify = *s_framework_config_is_modify & ( ~config_is_modify );

						once_write_config++;
					}
				}
			}

			config_is_modify = config_is_modify << 1;

			ca_map_table_index++;

			if ( CONF_MAX == ca_map_table_index ) break;
		}


		if ( s_Force_Conf_Update )
		{
			s_Force_Conf_Update = 0;

			if ( once_write_config )
			{
				config_backup_all();
				once_write_config = 0;
			}
		}
	}

	s_Is_Alive_Thread[0] = THREAD_ALIVE_OFF;

	fw_dbgf( D_TH, "Thread Closed ( Framework Conf ) \n" );

	return NULL;
}

static void * Framework_Routine_Queue( void * arg )
{
	int nLoop = 0;

	char   out_buffer[1024];
	char * pout_buffer = NULL;

	ST_QUEUE * queue     = NULL;
	int nQueueCount      = 0;
	int nQueueFlushCount = 0;
	int queue_flushed    = 0;

	int buffer_is_not_empty      = 0;
	int buffer_is_not_empty_line = 0;

	int CheckCount = FW_TRD_Check_Debug_Count;

	fw_dbgf( D_TH, "Thread Start ( Framework Queue ) \n" );

	s_Is_Alive_Thread[1] = THREAD_ALIVE_ON;

    while ( THREAD_KILL_OFF == s_Is_Kill_Thread )
    {
		/* Sleep */
		sys_sleep( FW_TRD_Check_Debug_Sleep_Time );

		if ( 0 != CheckCount-- )
			continue;

		CheckCount = FW_TRD_Check_Debug_Count;

		/* Queue Debug */
		pout_buffer = out_buffer;

		for ( nLoop = 0; nLoop < FW_Q_MAX_COUNT; nLoop++ )
		{
			int queue_count_limit = 0;

			if ( THREAD_KILL_ON == s_Is_Kill_Thread ) break;
			queue = s_FW_Queue + nLoop;
			nQueueCount = Queue_Count( &queue );

			queue_count_limit = get_Queue_Limit( nLoop );

			if ( 0 > nQueueCount )
			{
				nQueueCount = 0; break;
			}
			else if ( 0 < nQueueCount )
			{
				nQueueFlushCount = 0;

				if ( queue_count_limit <= nQueueCount )
				{
					/* Queue Flush */
					nQueueFlushCount = Queue_Flush( &queue, Free_Packet_Any );

					snprintf( pout_buffer, sizeof(VT_RED), "%s", VT_RED );

					pout_buffer = pout_buffer + sizeof(VT_RED) - 1;

					queue_flushed = 1;
				}

				snprintf( pout_buffer, 21, "[%02d:%10u:%3u] ",
										   nLoop             ,
										   nQueueCount       ,
										   nQueueFlushCount  );

				pout_buffer = pout_buffer + 20;

				buffer_is_not_empty++;
				buffer_is_not_empty_line++;

				if ( queue_count_limit <= nQueueCount )
				{
					snprintf( pout_buffer, sizeof(VT_END), "%s", VT_END );

					pout_buffer = pout_buffer + sizeof(VT_END) - 1;
				}
			}

			if ( 0 == (( buffer_is_not_empty + 1) % 5 ) &&
			     0 <  buffer_is_not_empty_line     )
			{
				snprintf( pout_buffer, 2, "\n" );
				pout_buffer = pout_buffer + 1;
				buffer_is_not_empty_line = 0;
			}

			sys_sleep(1);
		}

		if ( THREAD_KILL_ON == s_Is_Kill_Thread ) break;

		if ( 0 < buffer_is_not_empty )
		{
			if ( FW_QUEUE_PACKET_LIMIT_PRINT && queue_flushed )
			{
				//semgrep	fw_dbg( D_QUE, "%s\n" VT_RED "\nQueue Flushed...\n" VT_END, out_buffer );
				fw_dbg( D_QUE, "%s\n", out_buffer);						//semgrep
				fw_dbg( D_QUE, VT_RED "\nQueue Flushed...\n" VT_END );	//semgrep
			}
			else
			{
				fw_dbg( D_QUE, "%s\n", out_buffer);
			}
		}

#if 0 /* For Debug */
		Trace_Alloc();
#endif

		buffer_is_not_empty      = 0;
		buffer_is_not_empty_line = 0;
		queue_flushed            = 0;

	}

	fw_dbgf( D_TH, "Thread Closed ( Framework Queue ) \n" );

	s_Is_Alive_Thread[1] = THREAD_ALIVE_OFF;

	return NULL;
}

static void * Framework_Routine_Cache( void * arg )
{
	int nLoopCount = 0;

    fw_dbgf( D_TH, "Thread Start ( Framework Cache ) \n" );

	s_Is_Alive_Thread[2] = THREAD_ALIVE_ON;

    while ( THREAD_KILL_OFF == s_Is_Kill_Thread )
    {
    	/* 1 Hour : 3600 */
    	/* 10 Min : 600  */
    	if ( ( 600 * 2 ) < nLoopCount++ )
    	{
    		system_cmd( "sync; echo 1 > /proc/sys/vm/drop_caches" );
			nLoopCount = 0;
    	}

    	sys_sleep( 500 );
	}

	s_Is_Alive_Thread[2] = THREAD_ALIVE_OFF;

    fw_dbgf( D_TH, "Thread Closed ( Framework Cache ) \n" );

    return NULL;
}
