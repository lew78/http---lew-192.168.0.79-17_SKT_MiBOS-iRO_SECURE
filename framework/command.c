#include "common_header.h"
#include "agent_define.h"
#include "libsemaphore.h"
#include "queue.h"
#include "framework_conf.h"
#include "agent_define.h"
#include "agent.h"
#include "update.h"

#include "hardware.h"
#include "serial.h"
#include "udp.h"
#include "adc.h"
#include "spi.h"
#include "gpio.h"
#include <sys/socket.h>
#include <netinet/in.h>
#include <arpa/inet.h>
#include <sys/stat.h>

#include "netconf.h"

#include "debug.h"
#include "transport.h"

#include "command.h"
#include "udp_debug.h"

/*////////////////////////////////////////////////////////////////////////////*/
/* Debug                                                                      */
#define D_QUE  ( D_COMMAND | D2_DEBUG | D1_L0   )
#define D_FUNC ( D_COMMAND | D2_DEBUG | D1_FUNC )
#define D_INFO ( D_COMMAND | D2_INFO    )
#define D_WN   ( D_COMMAND | D2_WARNING )
#define D_ERR  ( D_COMMAND | D2_ERR     )

/*////////////////////////////////////////////////////////////////////////////*/
/* Global Variables                                                           */
extern ST_Debug          * g_Debug;

/*////////////////////////////////////////////////////////////////////////////*/
/* Local Variables                                                            */
static ST_COMMAND_FUNC * s_Command_Func = NULL;

static ST_Function_Table ** s_Framework_Function_Table = NULL;

static int s_is_udpate            = 0;

static int s_is_ftpget_processing = 0;
static int s_is_lftp_processing   = 0;

static pthread_t s_thread_id;
static pthread_t s_lftpthread_id;

static ST_QUEUE   * s_FW_Queue = NULL;
static ST_NetConf * s_NetConf  = NULL;

static void (*s_Reboot_func)(void) = NULL;
static void (*s_force_conf_update_func)(void) = NULL;

static int s_rebooting = 0;

/* -------------------------------------------------------------------------- */
/* Global Functions                                                           */
int install_command( ST_Command_Table  *  pCommand_Table         ,
                     ST_Function_Table ** pFunc_Table            ,
                     ST_NetConf        *  pNetConf               ,
                     ST_QUEUE          *  pQueue                 ,
                     void              *  pReboot_func           ,
                     void              *  pforce_conf_update_func)
{
	int nReturn = ERR_FAIL;

	s_Framework_Function_Table = pFunc_Table;
	
	s_Command_Func = TK_ALLOC( ST_COMMAND_FUNC, COMMAND_MAX );

	if ( NULL == s_Command_Func ) 
		goto __error_1;
    
	s_Command_Func[COMMAND_UDP_RESET        ].command_type = COMMAND_UDP_RESET;
    s_Command_Func[COMMAND_UDP_RESET        ].func_command = command_udp_reset;

	s_Command_Func[COMMAND_NET_CONF_SET     ].command_type = COMMAND_NET_CONF_SET;
    s_Command_Func[COMMAND_NET_CONF_SET     ].func_command = command_net_config_set;

	s_Command_Func[COMMAND_NET_CONF_GET     ].command_type = COMMAND_NET_CONF_GET;
    s_Command_Func[COMMAND_NET_CONF_GET     ].func_command = command_net_config_get;

	s_Command_Func[COMMAND_ADC_GET          ].command_type = COMMAND_ADC_GET;
    s_Command_Func[COMMAND_ADC_GET          ].func_command = command_adc_get;

	s_Command_Func[COMMAND_FIRMWARE_UPDATE  ].command_type = COMMAND_FIRMWARE_UPDATE;
    s_Command_Func[COMMAND_FIRMWARE_UPDATE  ].func_command = command_firmware_update;

   	s_Command_Func[COMMAND_REBOOT_CONTROL   ].command_type = COMMAND_REBOOT_CONTROL;
    s_Command_Func[COMMAND_REBOOT_CONTROL   ].func_command = command_reboot_control;

   	s_Command_Func[COMMAND_REBOOT_ETC       ].command_type = COMMAND_REBOOT_ETC;
    s_Command_Func[COMMAND_REBOOT_ETC       ].func_command = command_reboot_etc;    
    
	s_Command_Func[COMMAND_REBOOT_STATUS_SET].command_type = COMMAND_REBOOT_STATUS_SET;
    s_Command_Func[COMMAND_REBOOT_STATUS_SET].func_command = command_reboot_status_set;

	s_Command_Func[COMMAND_REBOOT_STATUS_GET].command_type = COMMAND_REBOOT_STATUS_GET;
    s_Command_Func[COMMAND_REBOOT_STATUS_GET].func_command = command_reboot_status_get;

   	s_Command_Func[COMMAND_FORCE_CONF       ].command_type = COMMAND_FORCE_CONF;
    s_Command_Func[COMMAND_FORCE_CONF       ].func_command = command_force_conf;

   	s_Command_Func[COMMAND_UNZIP            ].command_type = COMMAND_UNZIP;
    s_Command_Func[COMMAND_UNZIP            ].func_command = command_unzip;

   	s_Command_Func[COMMAND_FTPGET           ].command_type = COMMAND_FTPGET;
    s_Command_Func[COMMAND_FTPGET           ].func_command = command_ftpget;    

	s_Command_Func[COMMAND_USBNET_CONF_SET  ].command_type = COMMAND_USBNET_CONF_SET;
    s_Command_Func[COMMAND_USBNET_CONF_SET  ].func_command = command_usbnet_config_set;
	
	s_Command_Func[COMMAND_USBNET_CONF_GET  ].command_type = COMMAND_USBNET_CONF_GET;
    s_Command_Func[COMMAND_USBNET_CONF_GET  ].func_command = command_usbnet_config_get;

	s_Command_Func[COMMAND_LFTPGET          ].command_type = COMMAND_LFTPGET;
    s_Command_Func[COMMAND_LFTPGET          ].func_command = command_lftpget;

	s_Command_Func[COMMAND_LFTPPUT          ].command_type = COMMAND_LFTPPUT;
    s_Command_Func[COMMAND_LFTPPUT          ].func_command = command_lftpput;

	s_Command_Func[COMMAND_ZIP              ].command_type = COMMAND_ZIP;
    s_Command_Func[COMMAND_ZIP              ].func_command = command_zip;
	
    pCommand_Table->command_count = COMMAND_MAX;
    pCommand_Table->p_command = &s_Command_Func;
    
	s_NetConf  = pNetConf;
	s_FW_Queue = pQueue  ;

	s_Reboot_func = pReboot_func;
	s_force_conf_update_func = pforce_conf_update_func;

	nReturn = ERR_SUCCESS;
	
__finally:	
	
	return nReturn;

__error_1:
	s_Command_Func = NULL;
	fw_dbgf( D_ERR, "Failed to allocate a Command Table \n" );

	goto __finally;
}

int uninstall_command( ST_Command_Table * pCommand_Table )
{
	if ( NULL != pCommand_Table )
	{
    	pCommand_Table->command_count = 0;
	    pCommand_Table->p_command = NULL;
	}
    
	TK_FREE( s_Command_Func );

	return ERR_SUCCESS;
}

static int Not_Define_Notify( void * notify )
{
	int nReturn = ERR_SUCCESS;
	int notify_type = 0;

	ST_Notify_Info * notify_info = (ST_Notify_Info*)notify;

	if ( NULL != notify_info )
	{
		notify_type = notify_info->status & NOTIFY_COMMAND_MASK;
		
		     if( NOTIFY_COMMAND_FTPGET != notify_type )
 			fw_dbg( D_INFO, "No define : FTPGET \n" );
		else if( NOTIFY_COMMAND_LFTPGET != notify_type )
 			fw_dbg( D_INFO, "No define : LFTPGET \n" );
		else if( NOTIFY_COMMAND_LFTPPUT != notify_type )
 			fw_dbg( D_INFO, "No define : LFTPPUT \n" );
		else if( NOTIFY_COMMAND_ZIP != notify_type )
 			fw_dbg( D_INFO, "No define : ZIP \n" );
		else if( NOTIFY_COMMAND_UNZIP != notify_type )
 			fw_dbg( D_INFO, "No define : UNZIP \n" );
		else if( NOTIFY_COMMAND_IP != notify_type )
 			fw_dbg( D_INFO, "No define : NETMON - IP \n" );
		else if( NOTIFY_COMMAND_GW != notify_type )
 			fw_dbg( D_INFO, "No define : NETMON - GW \n" );
		else if( NOTIFY_COMMAND_LINK != notify_type )
 			fw_dbg( D_INFO, "No define : NETMON - LINK \n" );
 		else
			fw_dbg( D_INFO, "No define : Unknown Notify \n" );
		if( ERR_SUCCESS != ( notify_info->status & ERR_MASK) )
			fw_dbg( D_INFO, "Check related to notification or "
							"command operation 0x[%0X]\n",
							notify_info->status );
	}
	
	return nReturn;
}

static void * System_Update( void * arg )
{
	ST_APP_Update * upate_info = (ST_APP_Update *)arg;
	int nLoop = 3;

	if ( NULL == upate_info ) goto __error_1;

	fw_dbg( D_INFO, "\n" );

	for ( nLoop = 0; FILE_UPDATE_TYPE_MAX > nLoop; nLoop++ )
	{
		if ( 0 != strcmp(upate_info->file_name[nLoop], "" ) )
		{

			if ( FILE_BOOTSTRAP == nLoop )	//2020-04-03
			{
				fw_dbg( D_INFO, "\n" );
				fw_dbg( D_INFO, "========================================\n" );
				fw_dbg( D_INFO, " BootStrap Fusing Start ... \n" );
				fw_dbg( D_INFO, "========================================\n" );

				if ( ERR_FAIL ==
					( upate_info->update_success[FILE_BOOTSTRAP] = 
						update_BootStrap( upate_info->file_name[FILE_BOOTSTRAP] ) ) )
				{
					goto __error_2;
				}

				fw_dbg( D_INFO, "\n" );
				fw_dbg( D_INFO, "========================================\n" );
				fw_dbg( D_INFO, " BootStrap Fusing End \n" );
				fw_dbg( D_INFO, "========================================\n" );
			}
			else if ( FILE_UBOOT == nLoop )
			{
				fw_dbg( D_INFO, "\n" );
				fw_dbg( D_INFO, "========================================\n" );
				fw_dbg( D_INFO, " UBoot Fusing Start ... \n" );
				fw_dbg( D_INFO, "========================================\n" );

				if ( ERR_FAIL ==
					( upate_info->update_success[FILE_UBOOT] = 
						update_UBoot( upate_info->file_name[FILE_UBOOT] ) ) )
				{
					goto __error_2;
				}

				fw_dbg( D_INFO, "\n" );
				fw_dbg( D_INFO, "========================================\n" );
				fw_dbg( D_INFO, " UBoot Fusing End \n" );
				fw_dbg( D_INFO, "========================================\n" );
			}
			else if ( FILE_KERNEL == nLoop )
			{
				fw_dbg( D_INFO, "\n" );
				fw_dbg( D_INFO, "========================================\n" );
				fw_dbg( D_INFO, " Kernel Fusing Start ... \n" );
				fw_dbg( D_INFO, "========================================\n" );

				PARTITION_TYPE type_result;	

				if ( ERR_FAIL ==
					( upate_info->update_success[FILE_KERNEL] = 
						update_Kernel( upate_info->file_name[FILE_KERNEL], 
									   &type_result ) ) )
				{
					goto __error_2;
				}

				fw_dbg( D_INFO, "\n" );
				fw_dbg( D_INFO, "========================================\n" );
				if ( PARTITION_TYPE_MASTER == type_result )
					fw_dbg( D_INFO, " Kernel MASTER Fusing End \n" );
				else if ( PARTITION_TYPE_SLAVE== type_result )
					fw_dbg( D_INFO, " Kernel SLAVE Fusing End \n" );

				fw_dbg( D_INFO, "========================================\n" );
			}
			else if ( FILE_RFS == nLoop )
			{
				fw_dbg( D_INFO, "\n" );
				fw_dbg( D_INFO, "========================================\n" );
				fw_dbg( D_INFO, " RFS Fusing Start ... \n" );
				fw_dbg( D_INFO, "========================================\n" );

				PARTITION_TYPE type_result;	

				if ( ERR_FAIL == 
					( upate_info->update_success[FILE_RFS] = 
						update_RFS( upate_info->file_name[FILE_RFS],
									&type_result ) ) )
				{
					goto __error_2;
				}

				fw_dbg( D_INFO, "\n" );
				fw_dbg( D_INFO, "========================================\n" );
				if ( PARTITION_TYPE_MASTER == type_result )
					fw_dbg( D_INFO, " RFS MASTER Fusing End \n" );
				else if ( PARTITION_TYPE_SLAVE== type_result )
					fw_dbg( D_INFO, " RFS SLAVE Fusing End \n" );

				fw_dbg( D_INFO, "========================================\n" );
			}
			else if ( FILE_APP == nLoop )
			{
				fw_dbg( D_INFO, "\n" );
				fw_dbg( D_INFO, "========================================\n" );
				fw_dbg( D_INFO, " App Fusing Start ... \n" );
				fw_dbg( D_INFO, "========================================\n" );

				PARTITION_TYPE type_result;	

				if ( ERR_FAIL == 
					( upate_info->update_success[FILE_APP] = 
						update_APP( upate_info->file_name[FILE_APP],
									&type_result ) ) )
				{
					goto __error_2;
				}

				fw_dbg( D_INFO, "\n" );
				fw_dbg( D_INFO, "========================================\n" );
				if ( PARTITION_TYPE_MASTER == type_result )
					fw_dbg( D_INFO, " APP MASTER Fusing End \n" );
				else if ( PARTITION_TYPE_SLAVE == type_result )
					fw_dbg( D_INFO, " APP SLAVE Fusing End \n" );

				fw_dbg( D_INFO, "========================================\n" );
			}
			else
			{
				fw_dbg( D_INFO, " Unknown File Type...\n" );	
			}			
		}
	}
	
	fw_dbg( D_INFO, "========================================\n" );

	s_NetConf->set_RebootStatus( s_NetConf, REBOOT_DOWNLOAD );
	
	s_force_conf_update_func( );

	sys_sleep( 1000 );
		
	if ( 1 == upate_info->is_reboot )
		s_Reboot_func( );
	else
		s_is_udpate = 0;

	system_cmd( "sync" );

	TK_FREE(upate_info);

__finally:	
	
	return NULL;
__error_2:	
	fw_dbgf( D_ERR, "Failed to update a file \n" );
	goto __clear;	
__error_1:	
	fw_dbgf( D_ERR, "Invalid Update Info \n" );	

__clear:
	s_is_udpate = 0;

	goto __finally;
	
}

static void * thread_ftpget( void * arg )
{
	int nReturn = ERR_SUCCESS;

	int nLoop = 0;
	
	char output[256];
	char cmdstr[256];

	FILE * pfp = NULL;
	pid_t cmd_pid = -1;

	int fd = -1;
	fd_set readfd;
	int options = 0;
	struct timeval tv;

	ST_FTPGet_Info * pFTPGet = NULL;

	ST_Function_Table * pFuncTable  = NULL;
	ST_NOTIFY_FUNC    * pNotifyFunc = NULL;

	Notify_func pNotify_func = NULL; 

	int nNotifyCount = 0;

	ST_Notify_Info Notify;

	char * token   = NULL;
	char * saveptr = NULL;
	char * endptr  = NULL;

	pFTPGet = (ST_FTPGet_Info *)arg;

	if ( NULL == pFTPGet )
	{
		fw_dbgf( D_INFO, VT_RED "Parameter is NULL \n" VT_END );

		goto __finally;
	}

	if ( AGENT_START_INDEX > pFTPGet->dst_agent ||
		 AGENT_END_INDEX   < pFTPGet->dst_agent  )
	{
		fw_dbgf( D_INFO, VT_RED "Invalid index of agent destination \n" VT_END );

		goto __finally;
	}

	memset( cmdstr, '\0', sizeof( cmdstr ) );
	memset( output, '\0', sizeof( output ) );

	/* Creating a command */
	snprintf( cmdstr, sizeof(cmdstr), "%s %s %s/%s %s/%s 2>&1" ,
				                      "ftpget"                 ,
				                      pFTPGet->ipaddress       ,
				                      pFTPGet->local_path      ,
				                      pFTPGet->local_file      ,
				                      pFTPGet->remote_path     ,
				                      pFTPGet->remote_file     );

	TK_FREE(pFTPGet);

	fw_dbgf( D_INFO, VT_GREEN "start \n" VT_END );

	fw_dbg( D_INFO, VT_GREEN "[%s]\n" VT_END, cmdstr );
	
	/* Execute the command */
	pfp = sys_cmd_pipe_open( cmdstr, &cmd_pid );	//semgrep	pfp = popen( cmdstr, "r" );

	if ( NULL == pfp )
		goto __finally;

	/* Receive response	output message */
	Notify.status        = ERR_SUCCESS | NOTIFY_COMMAND_FTPGET;
	Notify.total_size    = 0;
	Notify.received_size = 0;

	fd = fileno(pfp);

	/* Notify Function */
	pFuncTable   = s_Framework_Function_Table[pFTPGet->dst_agent];
	nNotifyCount = pFuncTable->notify_count;			
	pNotifyFunc  = *pFuncTable->p_notify;		

	for ( nLoop = 0; nLoop < nNotifyCount; nLoop++ )
	{
		if ( NOTIFY_COMMAND == pNotifyFunc[nLoop].notify_type )
		{			
			pNotify_func = pNotifyFunc[nLoop].func_notify;
		}
	}

	if ( NULL == pNotify_func )
	{
		pNotify_func = Not_Define_Notify;
		fw_dbgf( D_WN, VT_YELLOW "No defined a notify function\n" VT_END );
		
    	Notify.status = ERR_FAIL | NOTIFY_COMMAND_FTPGET;
    	pNotify_func( &Notify );
   		sys_cmd_pipe_close( pfp, cmd_pid );	//semgrep	pclose( pfp );
		pfp = NULL;
		cmd_pid = -1;

    	goto __finally;
	}

	/* Setup Non-Block */
    if ( 0 > ( options = fcntl( fd, F_GETFL ) )  )
    {
    	Notify.status = ERR_FAIL | NOTIFY_COMMAND_FTPGET;
    	pNotify_func( &Notify );
		sys_cmd_pipe_close( pfp, cmd_pid );	//semgrep	pclose( pfp );
		pfp = NULL;
		cmd_pid = -1;

    	goto __finally;
    }
    
    options = ( options | O_NONBLOCK );
    
    if ( 0 > fcntl( fd, F_SETFL, options) ) 
    {
    	Notify.status = ERR_FAIL | NOTIFY_COMMAND_FTPGET;
    	pNotify_func( &Notify );
   		sys_cmd_pipe_close( pfp, cmd_pid );	//semgrep	pclose( pfp );
		pfp = NULL;
		cmd_pid = -1;

    	goto __finally;
    }

	while ( Notify.status & (ERR_SUCCESS | NOTIFY_COMMAND_FTPGET) )
	{
		errno = 0;
		
		FD_ZERO( &readfd );
		FD_SET ( fd, &readfd );

	    /* Select Timeout Hardcode with 1 secs */
	    tv.tv_sec  = 60;
	    tv.tv_usec = 0 ;

	    nReturn = select( fd + 1, &readfd, NULL, NULL, &tv );

	    if ( nReturn < 0)
	    {
	    	Notify.status = ERR_FAIL | NOTIFY_COMMAND_FTPGET;
	    	fw_dbgf( D_ERR, "select failed [%s] \n", strerror(errno) );
	    	break;
	    }
	    else if ( 0 == nReturn )
	    {
	    	system_cmd( "kill $(pgrep ftpget)" );
	    	Notify.status = ERR_TIMEOUT | NOTIFY_COMMAND_FTPGET;	    	
	        break;
	    }
	    else	    
	    {
			if ( FD_ISSET( fd, &readfd ) )
			{
				if ( NULL != fgets( output, sizeof( output ), pfp ) )
				{
					output[strlen(output)] = '\0';
					
					/* Check */
					if ( NULL != strstr( output, "No route to host" ) )
					{
						fw_dbg( D_INFO, VT_RED "%s" VT_END, output );
						Notify.status = ERR_NOT_FOUND_HOST | 
										NOTIFY_COMMAND_FTPGET;			
						break;
					}
					else if ( NULL != strstr( output, "Cannot RETR" ) )
					{
						fw_dbg( D_INFO, VT_RED "%s" VT_END, output );
						Notify.status = ERR_NOT_FOUND_FILE |
										NOTIFY_COMMAND_FTPGET;
						break;
					}
					else if ( NULL != strstr( output, 
											 "RETR: 550 Failed to open file" ) )
					{
						fw_dbg( D_INFO, VT_RED "%s" VT_END, output );
						Notify.status = ERR_NOT_FOUND_FILE |
										NOTIFY_COMMAND_FTPGET;
						break;
					}		
					else if ( NULL != strstr( output, "Connection refused" ) )
					{
						fw_dbg( D_INFO, VT_RED "%s" VT_END, output );
						Notify.status = ERR_NOT_SERVICE |
										NOTIFY_COMMAND_FTPGET;			
						break;
					}
					else if ( NULL != ( token = strtok_r( output   ,
														  "/\n"    ,
														  &saveptr ) ) )
					{
						Notify.status = ERR_FTPGET_PROCESS |
										NOTIFY_COMMAND_FTPGET;

						Notify.received_size = strtoul(token, &endptr, 10);

						if ( NULL != ( token = strtok_r( saveptr  ,
														 "/\n"    ,
														 &saveptr ) ) )
							Notify.total_size = strtoul(token, &endptr, 10);
						else
							Notify.total_size = 0;
						
						pNotify_func( &Notify );
					}					
					else
					{
						fw_dbg( D_INFO, VT_RED "%s" VT_END, output );
						Notify.status = ERR_FAIL | NOTIFY_COMMAND_FTPGET;
						break;		
					}
				}
				else
				{
					/* Check Error */
					if ( 0 == errno || EIO == errno )
					{
						if ( Notify.received_size == Notify.total_size )
						{
							Notify.status = ERR_SUCCESS | NOTIFY_COMMAND_FTPGET;
						}
						else
						{
							fw_dbgf( D_ERR, "fgets failed [%s] \n",
															  strerror(errno) );
							Notify.status = ERR_FAIL | NOTIFY_COMMAND_FTPGET;
						}
					}					
					else if ( 0 != errno )
					{
						fw_dbgf( D_ERR, "fgets failed [%s] \n",
															  strerror(errno) );
						Notify.status = ERR_FAIL | NOTIFY_COMMAND_FTPGET;
					}
					break;
				}
			}
			else
			{
				fw_dbgf( D_ERR, "FD_ISSET failed [%s] \n", strerror(errno) );
				Notify.status = ERR_FAIL | NOTIFY_COMMAND_FTPGET;
				break;
			}
	    }	

	    Notify.status = ERR_SUCCESS | NOTIFY_COMMAND_FTPGET;

	}

	sys_cmd_pipe_close( pfp, cmd_pid );	//semgrep	pclose( pfp );

	fw_dbgf( D_INFO, VT_GREEN "end \n" VT_END );
	
	pNotify_func( &Notify );	

__finally:

	s_is_ftpget_processing = 0;

	return NULL;
}

int lftp_output_override(char* output)
{
	int nStatus = ERR_SUCCESS;

	if ( NULL != strstr( output, "No route to host" ) )
		nStatus |= ERR_NOT_FOUND_HOST;			
	else if ( NULL != strstr( output, "Cannot RETR" ) )
		nStatus |= ERR_NOT_FOUND_FILE;
	else if ( NULL != strstr( output, "RETR: 550 Failed to open file" ) )
		nStatus |= ERR_NOT_FOUND_FILE;
	else if ( NULL != strstr( output, "Connection refused" ) )
		nStatus |= ERR_NOT_SERVICE;

	else if ( NULL != strstr( output, "Class is not Open" ) )
		nStatus |= ERR_NOT_OPEN;	
	else if ( NULL != strstr( output, "File cannot be accessed" ) )
		nStatus |= ERR_NOT_FOUND_FILE;
	else if ( NULL != strstr( output, "Access failed" ) )
		nStatus |= ERR_NOT_FOUND_FILE;
	else if ( NULL != strstr( output, "No such file or directory" ) )
		nStatus |= ERR_NOT_FOUND_FILE;	
	
	else if ( NULL != strstr( output, "Not connected" ) )
		nStatus |= ERR_NOT_CONNECTED;
	else if ( NULL != strstr( output, "Fatal error" ) )
		nStatus |= ERR_FATAL;
	else if ( NULL != strstr( output, "Store failed" ) )
		nStatus |= ERR_STORE_FAILED;
	else if ( NULL != strstr( output, "Login failed" ) )
		nStatus |= ERR_LOGIN_FAILED;
	else if ( NULL != strstr( output, "Operation not supported" ) )
		nStatus |= ERR_NOT_SUPP;
 	else if ( NULL != strstr( output, "File moved" ) )
		nStatus |= ERR_FILE_MOVED;

	else if ( NULL != strstr( output, "FEAT negotiation..." ) )
		nStatus |= INITIAL_STATE;
	else if ( NULL != strstr( output, "Sending commands..." ) )
		nStatus |= EOF_STATE;
	else if ( NULL != strstr( output, "Waiting for response..." ) )
		nStatus |= EOF_STATE;
	else if ( NULL != strstr( output, "Delaying before retry" ) )
		nStatus |= EOF_STATE;
	else if ( NULL != strstr( output, "Connection idle" ) )
		nStatus |= EOF_STATE;

	else if ( NULL != strstr( output, "Resolving host address..." ) )
		nStatus |= INITIAL_STATE;
	else if ( NULL != strstr( output, "Connecting..." ) )
		nStatus |= CONNECTING_STATE;
	else if ( NULL != strstr( output, "TLS negotiation..." ) )
		nStatus |= CONNECTED_STATE;
	else if ( NULL != strstr( output, "Connected" ) )
		nStatus |= CONNECTED_STATE;
	else if ( NULL != strstr( output, "Logging in..." ) )
		nStatus |= USER_RESP_WAITING_STATE;
/*
    else if ( NULL != strstr( output, "Waiting for response..." ) )
		nStatus |= DATASOCKET_CONNECTING_STATE;
*/
	else if ( NULL != strstr( output, "Making data connection..." ) )
		nStatus |= DATASOCKET_CONNECTING_STATE;
	else if ( NULL != strstr( output, "Changing remote directory..." ) )
		nStatus |= CWD_CWD_WAITING_STATE;
	else if ( NULL != strstr( output, "cd ok, cwd=" ) )
		nStatus |= CWD_CWD_WAITING_STATE;
	else if ( NULL != strstr( output, "lcd ok, local cwd=" ) )
		nStatus |= CWD_CWD_WAITING_STATE;
	else if ( NULL != strstr( output, "Getting directory contents" ) )
		nStatus |= CWD_CWD_WAITING_STATE;
 	else if ( NULL != strstr( output, "Waiting for other copy peer..." ) )
		nStatus |= WAITING_STATE;
	else if ( NULL != strstr( output, "Waiting for transfer to complete" ) )
		nStatus |= WAITING_STATE;
/*
 	else if ( NULL != strstr( output, "Waiting for response..." ) )
		nStatus |= WAITING_150_STATE;
*/
	else if ( NULL != strstr( output, "Waiting for TLS shutdown..." ) )
		nStatus |= WAITING_CCC_SHUTDOWN;
	else if ( NULL != strstr( output, "Waiting for data connection..." ) )
		nStatus |= ACCEPTING_STATE;
	else if ( NULL != strstr( output, "Sending data" ) )
		nStatus |= DATA_OPEN_STATE;
	else if ( NULL != strstr( output, "Receiving data" ) )
		nStatus |= DATA_OPEN_STATE;
	else if ( NULL != strstr( output, "Waiting for transfer to complete" ) )
		nStatus |= DATA_OPEN_STATE;
	else if ( NULL != strstr( output, "Verifying..." ) )
		nStatus |= DATA_OPEN_STATE;
 	
 	if ( ERR_SUCCESS != nStatus )
	{
/*
		fw_dbg( D_INFO, VT_RED "%s" VT_END, output );
*/
	}

	return nStatus;	
}

static void * thread_lftp( void * arg )
{
	int nReturn = ERR_SUCCESS;

	int nLoop = 0;
	
	char output[MAX_PATH_SIZE*2];
	char cmdstr[MAX_PATH_SIZE*2];

	FILE * pfp = NULL;
	pid_t cmd_pid = -1;

	int fd = -1;
	fd_set readfd;
	int options = 0;
	struct timeval tv;

	ST_LFTP_Info * pLFTP = NULL;

	ST_Function_Table * pFuncTable  = NULL;
	ST_NOTIFY_FUNC    * pNotifyFunc = NULL;

	Notify_func pNotify_func = NULL; 

	int nNotifyCount = 0;
	int parse_status = 0;

	ST_Notify_Info Notify;

	char * token   = NULL;
	char * saveptr = NULL;
	char * endptr  = NULL;

	unsigned long ul_size;
	unsigned long ul_total_size;
	int bGettotal = 0;
	int prv_prcnt = -1;
	int percentage = 0;
	int retry = 0;
	int nNotify_type = 0;

	pLFTP = (ST_LFTP_Info *)arg;

	if ( NULL == pLFTP )
	{
		fw_dbgf( D_INFO, VT_RED "Parameter is NULL \n" VT_END );
		goto __finally;
	}

	if ( AGENT_START_INDEX > pLFTP->dst_agent ||
		 AGENT_END_INDEX   < pLFTP->dst_agent  )
	{
		fw_dbgf( D_INFO, VT_RED "Invalid index of agent destination \n" VT_END );
		goto __finally;
	}

	memset( cmdstr, '\0', sizeof( cmdstr ) );
	memset( output, '\0', sizeof( output ) );
	memset( &Notify, 0, sizeof( Notify ) );

	nNotify_type = pLFTP->status;

	fw_dbgf(D_INFO, "%s Start", __FUNCTION__);
	
	/* Creating a command */
	if ( NOTIFY_COMMAND_LFTPGET == nNotify_type )
	{
		if ( 0 < pLFTP->target_port )
		{		
			snprintf( cmdstr, sizeof(cmdstr), 
							  "lftp %s:%s@%s -p %d -e "
							  "'set xfer:clobber on;du -b %s/%s;get "
							  "-e %s/%s -o %s/%s;bye' 2>&1",
							  pLFTP->user_name  ,
							  pLFTP->password   ,
							  pLFTP->ipaddress  ,
							  pLFTP->target_port,
							  pLFTP->remote_dir ,
							  pLFTP->remote_file,
							  pLFTP->remote_dir ,
							  pLFTP->remote_file,
							  pLFTP->local_dir  ,
							  pLFTP->local_file );
		}
		else
		{
			snprintf( cmdstr, sizeof(cmdstr),
							  "lftp %s:%s@%s -e "
							  "'set xfer:clobber on;du -b %s/%s;get "
							  "-e %s/%s -o %s/%s;bye' 2>&1",
					          pLFTP->user_name  ,
					          pLFTP->password   ,
					          pLFTP->ipaddress  ,
					          pLFTP->remote_dir ,
					          pLFTP->remote_file,
					          pLFTP->remote_dir ,
					          pLFTP->remote_file,
					          pLFTP->local_dir  ,
					          pLFTP->local_file );
		}
	}
	else if ( NOTIFY_COMMAND_LFTPPUT == nNotify_type )
	{
		if ( 0 < pLFTP->target_port )
		{
			snprintf( cmdstr, sizeof(cmdstr),
							  "lftp %s:%s@%s -p %d "
							  "-e 'put -O %s/ %s/%s;bye' 2>&1",
					          pLFTP->user_name  ,
					          pLFTP->password   ,
					          pLFTP->ipaddress  ,				                                
					          pLFTP->target_port,
					          pLFTP->remote_dir ,
					          pLFTP->local_dir  ,
					          pLFTP->local_file );
		}
		else
		{
			snprintf( cmdstr, sizeof(cmdstr),
							  "lftp %s:%s@%s "
							  "-e 'put -O %s/ %s/%s;bye' 2>&1",
					          pLFTP->user_name  ,
					          pLFTP->password   ,
					          pLFTP->ipaddress  ,				                                
					          pLFTP->remote_dir ,
					          pLFTP->local_dir  ,
					          pLFTP->local_file );
		}

	}

	/* do not free until execute get command */
	/*
	TK_FREE(pLFTP);
	*/

	fw_dbgf( D_INFO, VT_GREEN "lftp %s start \n" VT_END,
						(nNotify_type == NOTIFY_COMMAND_LFTPPUT)?"put":"get" );
	fw_dbgf( D_INFO, VT_GREEN "[%s]\n" VT_END, cmdstr );

	/* Execute the command */
	if ( NULL == ( pfp = sys_cmd_pipe_open( cmdstr, &cmd_pid ) ) ) goto __finally;	//semgrep	if ( NULL == ( pfp = popen( cmdstr, "r" ) ) ) goto __finally;

	/* Receive response	output message */
	Notify.status        = ERR_SUCCESS | nNotify_type;
	Notify.total_size    = 0;
	Notify.received_size = 0;

	fd = fileno(pfp);

	/* Notify Function */
	pFuncTable   = s_Framework_Function_Table[pLFTP->dst_agent];
	nNotifyCount = pFuncTable->notify_count;	
	pNotifyFunc  = *pFuncTable->p_notify;

	fw_dbgfl(D_INFO, VT_YELLOW"nNotifyCount = %d, "
					 "pNotifyFunc[0].notify_type = %d\n"VT_END,
					 nNotifyCount               ,
					 pNotifyFunc[0].notify_type );

	for ( nLoop = 0; nLoop < nNotifyCount; nLoop++ )
	{
		if ( NOTIFY_COMMAND == pNotifyFunc[nLoop].notify_type )
		{			
			pNotify_func = pNotifyFunc[nLoop].func_notify;
		}
	}

	if ( NULL == pNotify_func ) 
	{
		pNotify_func = Not_Define_Notify;
		fw_dbgf( D_WN, VT_YELLOW "No defined a notify function\n" VT_END );
		
    	Notify.status = ERR_FAIL | nNotify_type;
    	pNotify_func( &Notify );
   		sys_cmd_pipe_close( pfp, cmd_pid );	//semgrep	pclose( pfp );
		pfp = NULL;
		cmd_pid = -1;
   		
    	goto __finally;
	}

	/* Setup Non-Block */
    if ( 0 > ( options = fcntl( fd, F_GETFL ) )  )
    {
    	Notify.status = ERR_FAIL | nNotify_type;
    	pNotify_func( &Notify );
		sys_cmd_pipe_close( pfp, cmd_pid );	//semgrep	pclose( pfp );
		pfp = NULL;
		cmd_pid = -1;

    	goto __finally;
    }

    options = ( options | O_NONBLOCK );
    
    if ( 0 > fcntl( fd, F_SETFL, options) ) 
    {
    	Notify.status = ERR_FAIL | nNotify_type;
    	pNotify_func( &Notify );
   		sys_cmd_pipe_close( pfp, cmd_pid );	//semgrep	pclose( pfp );
		pfp = NULL;
		cmd_pid = -1;

    	goto __finally;
    }

    if ( NOTIFY_COMMAND_LFTPPUT == nNotify_type )
    {
    	memset( cmdstr, '\0', sizeof( cmdstr ) );
		snprintf( cmdstr, sizeof(cmdstr), "%s/%s", pLFTP->local_dir, pLFTP->local_file );	//semgrep	sprintf( cmdstr,"%s/%s", pLFTP->local_dir, pLFTP->local_file );
		Notify.total_size = get_file_size_byte(cmdstr);

		memset( cmdstr, '\0', sizeof( cmdstr ) );
		snprintf( cmdstr, sizeof(cmdstr), "`%s/%s'",  pLFTP->local_dir,pLFTP->local_file );	//semgrep	sprintf( cmdstr,"`%s/%s'",  pLFTP->local_dir,pLFTP->local_file );		
    }
	else
	{	 	
		memset( cmdstr, '\0', sizeof( cmdstr ) );
		snprintf( cmdstr, sizeof(cmdstr), "`%s/%s'", pLFTP->remote_dir,pLFTP->remote_file );	//semgrep	sprintf( cmdstr,"`%s/%s'", pLFTP->remote_dir,pLFTP->remote_file );
	}

	fw_dbgfl( D_INFO, VT_YELLOW"CMD STR = %s............noti.status = %08X, "
					 "size = %d, recv_size = %d\n"VT_END,
					 cmdstr               ,
					 Notify.status        ,
					 Notify.total_size    ,
					 Notify.received_size );

	while ( Notify.status & (ERR_SUCCESS | nNotify_type) )
	{
		errno = 0;
		
		FD_ZERO( &readfd );
		FD_SET ( fd, &readfd );

	    /* Select Timeout Hardcode with 1 secs */
	    tv.tv_sec = 60;
	    tv.tv_usec = 0;

	    nReturn = select( fd + 1, &readfd, NULL, NULL, &tv );
/*
	    fw_dbgfl(D_INFO, "              return = %d\n", nReturn);
*/

	    if ( nReturn < 0)
	    {
	    	Notify.status = ERR_FAIL | nNotify_type;
	    	fw_dbgf( D_ERR, "select failed [%s] \n", strerror(errno) );
	    	break;
	    }
	    else if ( 0 == nReturn )
	    {
	    	system_cmd( "kill $(pgrep lftp)" );
	    	Notify.status = ERR_TIMEOUT | nNotify_type;
	        break;
	    }
	    else	    
	    {
	    	fw_dbgfl(D_INFO, "parse_status = %08X, recv size = %lu, recv total size = %lu, total size = %lu  \n",
	    		parse_status, Notify.received_size, Notify.received_total_size, Notify.total_size);
	    		
			if ( FD_ISSET( fd, &readfd ) )
			{
				if ( NULL != fgets( output, sizeof( output ), pfp ) )
				{
					output[strlen(output)] = '\0';					

					/* Check */
					parse_status = lftp_output_override(output);
					if ( parse_status == ERR_SUCCESS)
						parse_status = EOF_STATE;
					
					if ( 0 > parse_status )
					{
						if ( ERR_NOT_CONNECTED == parse_status )
						{
							retry++;
							if(retry < 5)
								continue;
						}
						
						Notify.status = parse_status| nNotify_type;			
						break;
					}
					else if ( 0 <= parse_status )
					{	
						switch( parse_status )
						{
							case DATA_OPEN_STATE: /* progress parsing */
							{
								Notify.status = ERR_FTPGET_PROCESS | nNotify_type;
								retry = 0;

								token = strtok_r( output, " ", &saveptr );
								if ( bGettotal && 0 == strcmp(token,cmdstr) )
								{
									token = strtok_r( saveptr, " ", &saveptr ); /* at */
									if ( 0 == strncmp( token, "at", 2 ) )
									{							
										token = strtok_r( saveptr, " ", &saveptr ); /* received size */
										ul_size = strtoul(token, &endptr, 10);
										
										token = strtok_r( saveptr, " ", &saveptr ); /* percentage */
										percentage = (int)strtoul(token+1, &endptr, 10);
										if ( 0 == strncmp( endptr, "%", 1 ) )
										{
											if ( prv_prcnt != percentage )
											{												
												Notify.received_size = ul_size;
												Notify.percentage = (unsigned char)percentage;
												prv_prcnt = percentage;

												pNotify_func( &Notify );
											}									
										}
									}							
								}
								else if ( bGettotal && 
								          ( NULL != strstr( saveptr, "bytes transferred" ) ) )
								          /* small file,1 shot */
								{
									ul_total_size = strtoul( token, &endptr, 10 );				
									if ( 0 != ul_total_size )
									{													
										bGettotal = 2;
										Notify.received_total_size = ul_total_size;
										fw_dbg( D_INFO, 
										        VT_RED "file received total size: %d \r\n" VT_END,
										        ul_total_size );
									}
								}									
							}
							break;
								
							case EOF_STATE:							
							{
								Notify.status = ERR_FTPGET_PROCESS | nNotify_type;
								retry = 0;
								
								token = strtok_r( output, " ", &saveptr );								
								if ( NULL != token )
									trim(token);
								if ( 2 < strlen( token ))
								{								
									if(bGettotal == 0)
									{	
										if ( NOTIFY_COMMAND_LFTPGET == nNotify_type )
    									{
											/* file size or open... */
											ul_size = strtoul(token, &endptr, 10);																								
											if(ul_size != 0) /* file size parsing */
											{									
												memset( cmdstr, '\0', sizeof( cmdstr ) );
												snprintf( cmdstr, sizeof(cmdstr), "%s/%s", pLFTP->remote_dir, pLFTP->remote_file );	//semgrep	sprintf( cmdstr,"%s/%s", pLFTP->remote_dir, pLFTP->remote_file );/* du result */
												
												token = strtok_r( endptr, " ", &saveptr );
												if ( NULL != token )
												{
													trim( token );
													if ( 0 == strcmp( token, cmdstr ) ) /* 1st filesize 2nd filename */
													{												
														bGettotal = 1;										
														memset( cmdstr, '\0', sizeof( cmdstr ) );
														snprintf( cmdstr, sizeof(cmdstr), "`%s/%s'", pLFTP->remote_dir, pLFTP->remote_file );	//semgrep	sprintf( cmdstr,"`%s/%s'", pLFTP->remote_dir, pLFTP->remote_file );
														
														Notify.total_size = ul_size;
														Notify.received_size = 0;
														pNotify_func( &Notify );
														/* fw_dbg( D_INFO, VT_RED "file total size: %d \r\n" VT_END, ul_size ); */
													}
												}
											}
										}
										else if( NOTIFY_COMMAND_LFTPPUT == nNotify_type )
										{
											/* file size or open... */
											if ( 0 < Notify.total_size )
											{
												bGettotal = 1;
												Notify.received_size = 0;
												fw_dbgfl( D_INFO, VT_RED "file total size: %d \r\n" VT_END, Notify.total_size );
												pNotify_func( &Notify );
											}
										}
									}
									else /* after get totalsize */
									{
										/* check received total size */
										if ( NULL != saveptr     && 
										     2 < strlen( token ) && 
										     bGettotal            )
										{
											if ( NULL != strstr( saveptr, "bytes transferred in" ) )
											{
												ul_total_size = strtoul( token, &endptr, 10 );
												if ( 0 != ul_total_size )
												{													
													bGettotal = 2;
													Notify.received_total_size = ul_total_size;
													fw_dbgfl( D_INFO, VT_RED "file received total size: %d \r\n" VT_END, ul_total_size );
												}
											}
											else if ( NULL != strstr( saveptr, "bytes transferred" ) )
											{
												ul_total_size = strtoul( token, &endptr, 10 );
												if ( 0 != ul_total_size )
												{													
													bGettotal = 2;
													Notify.received_total_size = ul_total_size;
													fw_dbg( D_INFO, VT_RED "file received total size: %d \r\n" VT_END, ul_total_size );
												}
											}
											else
												Notify.status = parse_status | NOTIFY_COMMAND_LFTPPUT;/* EOF_STATE */
										}
										else
											Notify.status = parse_status | NOTIFY_COMMAND_LFTPPUT;/* EOF_STATE */

											fw_dbgfl(D_INFO, "bGettotal = %d, parse_status= %08X, Notify.status =%08X \n",
												bGettotal,parse_status,Notify.status);
										
										pNotify_func( &Notify );
									}									
								}
							}
							break;
							default:
								Notify.status = parse_status| nNotify_type;
								pNotify_func( &Notify );
							break;
						}							
					}					
				}
				else
				{
					fw_dbgfl(D_INFO, "err no = %d, recv size = %lu, recv total size = %lu, total size = %lu  \n",
	    			errno, Notify.received_size, Notify.received_total_size, Notify.total_size);
	    		
					if ( 0 == errno || EIO == errno )
					{
						if ( Notify.received_size == Notify.total_size )
						{
							Notify.status = ERR_SUCCESS | nNotify_type;
						}
						else
						{
							fw_dbgfl( D_ERR, "lftp failed [%s] \n", strerror(errno) );
							Notify.status = ERR_FAIL | nNotify_type;
						}
					}
					else if ( 0 != errno)
					{
						fw_dbgfl( D_ERR, "fgets failed [%s] \n", strerror(errno) );
						Notify.status = ERR_FAIL | nNotify_type;
					}
					break;
				}
			}
			else
			{
				fw_dbgfl( D_ERR, "FD_ISSET failed [%s] \n", strerror(errno) );
				Notify.status = ERR_FAIL | nNotify_type;
				break;
			}
	    }	

	    Notify.status = ERR_SUCCESS | nNotify_type;

	}

	fw_dbgfl(D_INFO, VT_MAGENTA"Notify.status = %08X, nNoti_type = %08X\n"VT_END, Notify.status, nNotify_type);

	sys_cmd_pipe_close( pfp, cmd_pid );	//semgrep	pclose( pfp );

	fw_dbgf( D_INFO, VT_GREEN "end \n" VT_END, (nNotify_type == NOTIFY_COMMAND_LFTPPUT)?"put":"get" );
	
	pNotify_func( &Notify );	

__finally:
	s_is_lftp_processing = 0;

	return NULL;
}

static void * thread_zip( void * arg )
{
	int nReturn = ERR_SUCCESS;

	int nLoop = 0;
	
	char output[256];
	char cmdstr[256];

	FILE * pfp = NULL;
	pid_t cmd_pid = -1;

	ST_zip_Info * pzip = NULL;

	ST_Function_Table * pFucTable   = NULL;
	ST_NOTIFY_FUNC    * pNotifyFunc = NULL;	

	int nNotifyCount = 0;
	ST_Notify_Info Notify;
	
	pzip = (ST_zip_Info *)arg;

	if ( NULL == pzip )
	{
		fw_dbgf( D_INFO, VT_RED "Parameter is NULL \n" VT_END );
		return NULL;
	}

	if ( AGENT_START_INDEX > pzip->dst_agent ||
		 AGENT_END_INDEX   < pzip->dst_agent  )
	{
		fw_dbgf( D_INFO, VT_RED "Invalid index of agent destination \n" VT_END );
		return NULL;
	}

	memset( cmdstr, '\0', sizeof( cmdstr ) );
	memset( output, '\0', sizeof( output ) );
	memset( &Notify, 0, sizeof( ST_Notify_Info ) );

	/* Creating a command */
	snprintf( cmdstr, sizeof(cmdstr), "cd %s;zip -rv %s/%s * 2>&1;cd -",
				                      pzip->dst_path  ,
				                      pzip->src_path  ,
				                      pzip->src_file  );
	TK_FREE(pzip);

	fw_dbgf( D_INFO, VT_GREEN "start \n" VT_END );

	fw_dbg( D_INFO, VT_GREEN "[%s]\n" VT_END, cmdstr );
	
	/* Execute the command */
	pfp = sys_cmd_pipe_open( cmdstr, &cmd_pid );	//semgrep	pfp = popen( cmdstr, "r" );

	if ( NULL == pfp ) return NULL;

	/* Receive response	output message */
	nReturn = ERR_SUCCESS | NOTIFY_COMMAND_ZIP;
	
	while ( NULL != fgets( output, sizeof( output ), pfp ) )
	{
		fw_dbg( D_INFO, VT_GREEN "%s" VT_END, output );
		
		/* Check */
		if ( NULL != strstr( output, "  adding:" ) )
			continue; /* Skip */
		else if ( NULL != strstr( output, "updating:" ) )
			continue; /* Skip */
		else if ( NULL != strstr( output, "total bytes=" ) )
			break; /* Skip */
		else if ( NULL != strstr( output, "can't open" ) )
		{
			nReturn = ERR_NOT_FOUND_FILE | NOTIFY_COMMAND_ZIP;
			break;
		}
		else if ( NULL != strstr( output, "crc error" ) )
		{
			nReturn = ERR_FAIL_CRC | NOTIFY_COMMAND_ZIP;		
			break;
		}
		else if ( NULL != strstr( output, "can't find file table" ) )
		{
			nReturn = ERR_INVALID_TYPE | NOTIFY_COMMAND_ZIP;
			break;
		}
		else if ( NULL != strstr( output, "inflate error" ) )
		{
			nReturn = ERR_INCOMPLETE | NOTIFY_COMMAND_ZIP;		
			break;
		}
		else if ( NULL != strstr( output, "invalid zip magic" ) )
		{
			nReturn = ERR_INCOMPLETE | NOTIFY_COMMAND_ZIP;			
			break;
		}
		else if ( NULL != strstr( output, "bad length" ) )
		{
			nReturn = ERR_INCOMPLETE | NOTIFY_COMMAND_ZIP;
			break;
		}
		else if ( NULL != strstr( output, "unsupported method" ) )
		{
			nReturn = ERR_INCOMPLETE | NOTIFY_COMMAND_ZIP;			
			break;
		}
		else if ( NULL != strstr( output, "exists but is not directory" ) )
		{
			nReturn = ERR_INCOMPLETE | NOTIFY_COMMAND_ZIP;	
			break;
		}
		else if ( NULL != strstr( output, "can't stat" ) )
		{
			nReturn = ERR_INCOMPLETE | NOTIFY_COMMAND_ZIP;
			break;
		}
		else if ( NULL != strstr( output, "can't read input" ) )
		{
			nReturn = ERR_INCOMPLETE | NOTIFY_COMMAND_ZIP;
			break;
		}
		else if ( NULL != strstr( output, "exists but is not regular file" ) )
		{
			nReturn = ERR_INCOMPLETE | NOTIFY_COMMAND_ZIP;
			break;
		}
		else if ( NULL != strstr( output, "short read" ) )
		{
			nReturn = ERR_INCOMPLETE | NOTIFY_COMMAND_ZIP;
			break;
		}
		else if ( NULL != strstr( output, "zip flags 1 and 8 are not supported" ) )
		{
			nReturn = ERR_NOT_SERVICE | NOTIFY_COMMAND_ZIP;
			break;
		}
		else if ( NULL != strstr( output, "zip flag 1 (encryption) is not supported" ) )
		{
			nReturn = ERR_NOT_SERVICE | NOTIFY_COMMAND_ZIP;		
			break;
		}
		else if ( NULL != strstr( output, "allocating temp filename" ) )
		{ 
			nReturn = ERR_INCOMPLETE | NOTIFY_COMMAND_ZIP;
			break;
		}
		else if ( NULL != strstr( output, "adding file" ) )
		{ 
			nReturn = ERR_INCOMPLETE | NOTIFY_COMMAND_ZIP;
			break;
		}
		else if ( NULL != strstr( output, "Out of memory" ) )
		{ 
			nReturn = ERR_INCOMPLETE | NOTIFY_COMMAND_ZIP;
			break;
		}
		else if ( NULL != strstr( output, "Interrupted" ) )
		{ 
			nReturn = ERR_INCOMPLETE | NOTIFY_COMMAND_ZIP;
			break;
		}
		else if ( NULL != strstr( output, "Temporary file failure" ) )
		{ 
			nReturn = ERR_INCOMPLETE | NOTIFY_COMMAND_ZIP;
			break;
		}
		else if ( NULL != strstr( output, "Input file read failure" ) )
		{ 
			nReturn = ERR_INCOMPLETE | NOTIFY_COMMAND_ZIP;
			break;
		}
		else if ( NULL != strstr( output, "Output file write failure" ) )
		{ 
			nReturn = ERR_INCOMPLETE | NOTIFY_COMMAND_ZIP;
			break;
		}
		else if ( NULL != strstr( output, "Could not create output file" ) )
		{ 
			nReturn = ERR_INCOMPLETE | NOTIFY_COMMAND_ZIP;
			break;
		}
		else if ( NULL != strstr( output, "cannot write" ) )
		{ 
			nReturn = ERR_INCOMPLETE | NOTIFY_COMMAND_ZIP;
			break;
		}
		else if ( NULL != strstr( output, "File not found or no read permission" ) )
		{ 
			nReturn = ERR_NOT_FOUND_FILE | NOTIFY_COMMAND_ZIP;
			break;
		}
		else
		{
			nReturn = ERR_FAIL | NOTIFY_COMMAND_ZIP;;
			break;		
		}
	}

	pFucTable = s_Framework_Function_Table[pzip->dst_agent];
	nNotifyCount = pFucTable->notify_count;			
	pNotifyFunc = *pFucTable->p_notify;		

	for ( nLoop = 0; nLoop < nNotifyCount; nLoop++ )
	{
		if ( NOTIFY_COMMAND == pNotifyFunc[nLoop].notify_type )
		{		
			Notify.status = nReturn;

			/* Notify */
			if ( NULL != pNotifyFunc[nLoop].func_notify )
				pNotifyFunc[nLoop].func_notify( &Notify );
		}
	}

	fw_dbgf( D_INFO, VT_GREEN "end \n" VT_END );

	sys_cmd_pipe_close( pfp, cmd_pid );	//semgrep	pclose( pfp );

	return NULL;
}

static void * thread_unzip( void * arg )
{
	int nReturn = ERR_SUCCESS;

	int nLoop = 0;
	
	char output[256];
	char cmdstr[256];

	FILE * pfp = NULL;
	pid_t cmd_pid = -1;

	ST_zip_Info * pUnzip = NULL;

	ST_Function_Table * pFucTable   = NULL;
	ST_NOTIFY_FUNC    * pNotifyFunc = NULL;	

	int nNotifyCount = 0;

	ST_Notify_Info Notify;

	pUnzip = (ST_zip_Info *)arg;

	if ( NULL == pUnzip )
	{
		fw_dbgf( D_INFO, VT_RED "Parameter is NULL \n" VT_END );
		return NULL;
	}

	if ( AGENT_START_INDEX > pUnzip->dst_agent ||
		 AGENT_END_INDEX   < pUnzip->dst_agent  )
	{
		fw_dbgf( D_INFO, VT_RED "Invalid index of agent destination \n" VT_END );
		return NULL;
	}

	memset( cmdstr, '\0', sizeof( cmdstr ) );
	memset( output, '\0', sizeof( output ) );

	fw_dbgf( D_INFO, VT_GREEN "Unzip start \n" VT_END );

	memset( &Notify, 0, sizeof( ST_Notify_Info ) );

	/* Creating a command */
	snprintf( cmdstr, sizeof(cmdstr), "%s -oqd %s %s/%s 2>&1",
				                      "unzip"                ,
				                      pUnzip->dst_path       ,
				                      pUnzip->src_path       ,
				                      pUnzip->src_file       );

	fw_dbgf( D_INFO, VT_GREEN "start \n" VT_END );

	fw_dbg( D_INFO, VT_GREEN "[%s]\n" VT_END, cmdstr );
	
	/* Execute the command */
	pfp = sys_cmd_pipe_open( cmdstr, &cmd_pid );	//semgrep	pfp = popen( cmdstr, "r" );

	if ( NULL == pfp )
	{
		TK_FREE(pUnzip);
		return NULL;
	}

	/* Receive response	output message */
	nReturn = ERR_SUCCESS | NOTIFY_COMMAND_UNZIP;
	
	while ( NULL != fgets( output, sizeof( output ), pfp ) )
	{
		fw_dbg( D_INFO, VT_GREEN "%s" VT_END, output );
		
		/* Check */
		if ( NULL != strstr( output, "can't open" ) )
		{
			nReturn = ERR_NOT_FOUND_FILE | NOTIFY_COMMAND_UNZIP;
			break;
		}
		else if ( NULL != strstr( output, "crc error" ) )
		{
			nReturn = ERR_FAIL_CRC | NOTIFY_COMMAND_UNZIP;		
			break;
		}
		else if ( NULL != strstr( output, "can't find file table" ) )
		{
			nReturn = ERR_INVALID_TYPE | NOTIFY_COMMAND_UNZIP;
			break;
		}
		else if ( NULL != strstr( output, "inflate error" ) )
		{
			nReturn = ERR_INCOMPLETE | NOTIFY_COMMAND_UNZIP;		
			break;
		}
		else if ( NULL != strstr( output, "invalid zip magic" ) )
		{
			nReturn = ERR_INCOMPLETE | NOTIFY_COMMAND_UNZIP;			
			break;
		}
		else if ( NULL != strstr( output, "bad length" ) )
		{
			nReturn = ERR_INCOMPLETE | NOTIFY_COMMAND_UNZIP;
			break;
		}
		else if ( NULL != strstr( output, "unsupported method" ) )
		{
			nReturn = ERR_INCOMPLETE | NOTIFY_COMMAND_UNZIP;			
			break;
		}
		else if ( NULL != strstr( output, "exists but is not directory" ) )
		{
			nReturn = ERR_INCOMPLETE | NOTIFY_COMMAND_UNZIP;	
			break;
		}
		else if ( NULL != strstr( output, "can't stat" ) )
		{
			nReturn = ERR_INCOMPLETE | NOTIFY_COMMAND_UNZIP;
			break;
		}
		else if ( NULL != strstr( output, "can't read input" ) )
		{
			nReturn = ERR_INCOMPLETE | NOTIFY_COMMAND_UNZIP;
			break;
		}
		else if ( NULL != strstr( output, "exists but is not regular file" ) )
		{
			nReturn = ERR_INCOMPLETE | NOTIFY_COMMAND_UNZIP;
			break;
		}
		else if ( NULL != strstr( output, "short read" ) )
		{
			nReturn = ERR_INCOMPLETE | NOTIFY_COMMAND_UNZIP;
			break;
		}
		else if ( NULL != strstr( output, "zip flags 1 and 8 are not supported" ) )
		{
			nReturn = ERR_NOT_SERVICE | NOTIFY_COMMAND_UNZIP;
			break;
		}
		else if ( NULL != strstr( output, "zip flag 1 (encryption) is not supported" ) )
		{
			nReturn = ERR_NOT_SERVICE | NOTIFY_COMMAND_UNZIP;		
			break;
		}
		else if ( NULL != strstr( output, "Archive: " ) )
		{
			/* Skip */
			break;
		}		
		else
		{
			nReturn = ERR_FAIL | NOTIFY_COMMAND_UNZIP;;
			break;		
		}
	}

	pFucTable = s_Framework_Function_Table[pUnzip->dst_agent];

	nNotifyCount = pFucTable->notify_count;
	pNotifyFunc = *pFucTable->p_notify;		

	for ( nLoop = 0; nLoop < nNotifyCount; nLoop++ )
	{
		if ( NOTIFY_COMMAND == pNotifyFunc[nLoop].notify_type )
		{	
			Notify.status = nReturn;

			/* Notify */
			if ( NULL != pNotifyFunc[nLoop].func_notify )
				pNotifyFunc[nLoop].func_notify( &Notify );
		}
	}

	fw_dbgf( D_INFO, VT_GREEN "end \n" VT_END );

	sys_cmd_pipe_close( pfp, cmd_pid );	//semgrep	pclose( pfp );

	TK_FREE(pUnzip);

	return NULL;
}


/* -------------------------------------------------------------------------- */
/* Command Functions */
void * command_udp_reset( void * arg )
{
	INT32U local_IP = 0;
	INT32U modem_IP = 0;
	
	fw_dbg( D_INFO, "\n" );
	fw_dbg( D_INFO, "     ================================\n" );
	fw_dbg( D_INFO, "       [ Network ] : UDP Stop \n" );
	fw_dbg( D_INFO, "     ================================\n" );

	/* UDP Reset */
	UDP_Stop_Signal();
    UDP_Stop();

	sys_sleep( 1000 );

	fw_dbg( D_INFO, "\n" );
	fw_dbg( D_INFO, "     ================================\n" );
	fw_dbg( D_INFO, "       [ Network ] : UDP Restart \n" );
	fw_dbg( D_INFO, "     ================================\n" );

	s_NetConf->get_IP_a( s_NetConf, (INT08U *)&local_IP );
#if NET_USB_ENABLE
	s_NetConf->get_USBIP_a( s_NetConf, (INT08U *)&modem_IP );
#else
	modem_IP = 0;
#endif
    UDP_Start( &s_FW_Queue, local_IP, modem_IP );

	return NULL;
}

void * command_net_config_set( void * arg )
{
	ST_NetConf * pNetConf = (ST_NetConf *)arg;

	char IPAddr [16];
	char MACAddr[13];
	char GWAddr [16];
	char SMAddr [16];
#if NET_IP_TYPE == 6
	char IP6Addr [40];
	INT08U IP6_PRFX;
	char GW6Addr [40];
#endif

#if NET_RESTART_ENABLE
    INT32U remote_IP = 0;
    INT32U DebugPort = 0;
#endif

	snprintf( IPAddr, sizeof(IPAddr), "%d.%d.%d.%d", pNetConf->IP[0], pNetConf->IP[1],
									pNetConf->IP[2], pNetConf->IP[3] );	//semgrep	sprintf( IPAddr, "%d.%d.%d.%d", pNetConf->IP[0], pNetConf->IP[1], pNetConf->IP[2], pNetConf->IP[3] );
	
	byte2hex(pNetConf->MAC, 6, MACAddr );

	snprintf( GWAddr, sizeof(GWAddr), "%d.%d.%d.%d", pNetConf->GW[0], pNetConf->GW[1],
									pNetConf->GW[2], pNetConf->GW[3] );	//semgrep	sprintf( GWAddr, "%d.%d.%d.%d", pNetConf->GW[0], pNetConf->GW[1], pNetConf->GW[2], pNetConf->GW[3] );

	snprintf( SMAddr, sizeof(SMAddr), "%d.%d.%d.%d", pNetConf->SM[0], pNetConf->SM[1],
									pNetConf->SM[2], pNetConf->SM[3] );	//semgrep	sprintf( SMAddr, "%d.%d.%d.%d", pNetConf->SM[0], pNetConf->SM[1], pNetConf->SM[2], pNetConf->SM[3] );
#if NET_USB_ENABLE
	snprintf(IP6Addr, sizeof(IP6Addr), "%04x:%04x:%04x:%04x:%04x:%04x:%04x:%04x", 
		pNetConf->IP6[0], pNetConf->IP6[1], pNetConf->IP6[2], pNetConf->IP6[3],
		pNetConf->IP6[4], pNetConf->IP6[5], pNetConf->IP6[6], pNetConf->IP6[7]);	//semgrep	sprintf(IP6Addr,"%04x:%04x:%04x:%04x:%04x:%04x:%04x:%04x", ...);
	
	IP6_PRFX = pNetConf->IP6_PRFX;

	snprintf(GW6Addr, sizeof(GW6Addr), "%04x:%04x:%04x:%04x:%04x:%04x:%04x:%04x",
		pNetConf->GW6[0], pNetConf->GW6[1], pNetConf->GW6[2], pNetConf->GW6[3],
		pNetConf->GW6[4], pNetConf->GW6[5], pNetConf->GW6[6], pNetConf->GW6[7]);	//semgrep	sprintf(GW6Addr,"%04x:%04x:%04x:%04x:%04x:%04x:%04x:%04x", ...);
#endif /* NET_USB_ENABLE */

	fw_dbg( D_INFO, "\n" );
	fw_dbg( D_INFO, "========================================\n"   );
	fw_dbg( D_INFO, " [ Network ] : Change  IP  [%s] \n", IPAddr   );
	fw_dbg( D_INFO, "               Gateway IP  [%s] \n", GWAddr   );
	fw_dbg( D_INFO, "               MAC         [%s] \n", MACAddr  );
	fw_dbg( D_INFO, "               SubnetMask  [%s] \n", SMAddr   );
#if NET_IP_TYPE == 6
	fw_dbg( D_INFO, "               IPv6        [%s] \n", IP6Addr  );
	fw_dbg( D_INFO, "               IPv6 Gateway[%s] \n", GW6Addr  );
	fw_dbg( D_INFO, "               Prefix      [%d] \n", IP6_PRFX );
#endif
	fw_dbg( D_INFO, "========================================\n" );

#if NET_RESTART_ENABLE
	/* UDP Reset */
	UDP_Stop_Signal();
    UDP_Stop(); 

    UDP_Debug_Stop();
#endif

	/* netconf */
	s_NetConf->set_IP_a ( s_NetConf, pNetConf->IP  );	
	s_NetConf->set_MAC_a( s_NetConf, pNetConf->MAC );
	s_NetConf->set_GW_a ( s_NetConf, pNetConf->GW  );
#if NET_IP_TYPE == 6
	s_NetConf->set_IP6_a   ( s_NetConf, pNetConf->IP6      );	
	s_NetConf->set_IP6_PRFX( s_NetConf, pNetConf->IP6_PRFX );
	s_NetConf->set_GW6_a   ( s_NetConf, pNetConf->GW6      );
#endif

	/* ifconfig */
#if ETH_DOWN_WHEN_CHANGING
	net_ifconfig( IF_NAME, INTERFACE_DOWN );
	changeMAC( MACAddr, 0 );
	changeIP ( IPAddr, SMAddr );
	net_ifconfig( IF_NAME, INTERFACE_UP );
#else
	changeMAC( MACAddr, 1 );
	changeIP ( IPAddr, SMAddr );
#endif
	changeGW ( GWAddr, SMAddr );
	

#if NET_RESTART_ENABLE
	g_Debug->get_IP_a( g_Debug, (INT08U*)&remote_IP );
    DebugPort = g_Debug->get_Port( g_Debug );
	
    UDP_Debug_Start( &s_FW_Queue, remote_IP, DebugPort );

	fw_dbg( D_INFO, "\n" );
	fw_dbg( D_INFO, "========================================\n" );
	fw_dbg( D_INFO, " [ Network ] : UDP Restart \n" );
	fw_dbg( D_INFO, "========================================\n" );
        
    UDP_Start( &s_FW_Queue, *((INT32U)&pNetConf->IP   ) ,
    						*((INT32U)&pNetConf->USBIP) );
#else
	UDP_changeLocalIP( pNetConf->IP );
#endif

#if NET_GARP_ENABLE
	send_garp( pNetConf->IP, pNetConf->MAC, IF_NAME );
#endif

    s_force_conf_update_func( );

/* usb mac test code */
#if 0
	get_Uboot_USBMacAddress(MACAddr);
	fw_dbg( D_INFO, "               USB MAC [%s] \n", MACAddr );

	char str[17];
	snprintf( str, sizeof(str), "000B0B0C0D03");	//semgrep	sprintf( str, "000B0B0C0D03");
                                           
	fw_dbg( D_INFO, "               USB MAC to [%s] \n", str );
	changeUSBEtherMAC(str, 1);

	get_Uboot_USBMacAddress(MACAddr);
	fw_dbg( D_INFO, "               Changed USB MAC [%s] \n", MACAddr );
#endif
	
	return NULL;
}

void * command_net_config_get( void * arg )
{
	ST_NetConf * pNetConf = (ST_NetConf *)arg;

	if ( NULL == pNetConf )
	{
		fw_dbgf( D_ERR, "Invalid Parameter. ( ST_NetConf ) \n" );
		return NULL; 
	}

	memcpy( pNetConf->IP , s_NetConf->IP , sizeof( s_NetConf->IP ) );
	memcpy( pNetConf->MAC, s_NetConf->MAC, sizeof( s_NetConf->MAC) );
	memcpy( pNetConf->GW , s_NetConf->GW , sizeof( s_NetConf->GW ) );
	memcpy( pNetConf->SM , s_NetConf->SM , sizeof( s_NetConf->SM ) );

	memcpy( pNetConf->IP6 , s_NetConf->IP6 , sizeof( s_NetConf->IP6 ) );
	pNetConf->IP6_PRFX = s_NetConf->IP6_PRFX;
	memcpy( pNetConf->GW6 , s_NetConf->GW6 , sizeof( s_NetConf->GW6 ) );
	
	return NULL;
}

void * command_adc_get( void * arg )
{
	ST_ADC * pADC = (ST_ADC *)arg;

	if ( NULL == pADC )
	{
		fw_dbgf( D_ERR, "Invalid Parameter. ( ST_ADC ) \n" );
		return NULL; 
	}

//semgrep	#if ADC_SPI
//semgrep		if ( ERR_FAIL == Get_SPI_ADC( pADC ) )	
//semgrep	#else
	if ( ERR_FAIL == Get_ADC( pADC ) )
//semgrep	#endif
	{
		fw_dbgf( D_ERR, "Please check a adc interface. \n" );
		return NULL; 
	}
	
	return NULL;
}

void * command_firmware_update( void * arg )
{
	pthread_attr_t attr;
	ST_APP_Update * upate_info = NULL;

	if ( 1 == s_is_udpate ) return NULL;

	s_is_udpate = 1;

	if ( NULL == ( upate_info = TK_ALLOC( ST_APP_Update, 1 ) ) )
		goto __error_1;

	memcpy( upate_info, arg, sizeof( ST_APP_Update) );

	/* ---------------------------------------------------------------------- */
	/* Thread : System Update */
	if( 0 != pthread_attr_init( &attr) )
		goto __error_2;
	
	if( 0 != pthread_attr_setdetachstate( &attr, PTHREAD_CREATE_DETACHED ) ) 
		goto __error_3;
	
	if( 0 != pthread_create( &s_thread_id  , 
                             &attr         ,
                             &System_Update,
                             upate_info    ) )
		goto __error_3;

	pthread_attr_destroy(&attr);

__finally:	
	
	return NULL;
	
__error_3:	
	pthread_attr_destroy(&attr);
	fw_dbgf( D_ERR, "Failed to create a thread. \n" );	
	goto __clear;
__error_2:	
	fw_dbgf( D_ERR, "Failed to setup a thread attribution. \n" );	
	goto __clear;
__error_1:
	fw_dbgf( D_ERR, "Failed to Alloc. \n" );

__clear:
	TK_FREE(upate_info);
	s_is_udpate = 0;
	
	goto __finally;
}

void * command_reboot_control( void * arg )
{
	if ( 1 == s_rebooting ) return NULL;

	s_rebooting = 1;
	
	s_NetConf->set_RebootStatus( s_NetConf, REBOOT_CONTROL );

	s_force_conf_update_func( );
	
	s_Reboot_func( );

	return NULL;
}

void * command_reboot_etc( void * arg )
{
	if ( 1 == s_rebooting ) return NULL;

	s_rebooting = 1;
	
	s_NetConf->set_RebootStatus( s_NetConf, REBOOT_ETC );

	s_force_conf_update_func( );
	
	s_Reboot_func( );

	return NULL;
}

void * command_reboot_status_set( void * arg )
{
	INT08U * reboot_status = (INT08U * )arg;

	s_NetConf->set_RebootStatus( s_NetConf, *reboot_status );

	s_force_conf_update_func( );

	return NULL;
}

void * command_reboot_status_get( void * arg )
{
	INT08U * reboot_status = (INT08U * )arg;

	*reboot_status = s_NetConf->get_RebootStatus( s_NetConf );

	return NULL;
}

/*
void * command_reboot_status_report_set( void * arg )
{
	INT08U * reboot_status_report = (INT08U * )arg;

	s_NetConf->set_RebootStatusReport( s_NetConf, *reboot_status_report );

	s_force_conf_update_func( );

	return NULL;
}

void * command_reboot_status_report_get( void * arg )
{
	INT08U * reboot_status_report = (INT08U * )arg;

	*reboot_status_report = s_NetConf->get_RebootStatusReport( s_NetConf );

	return NULL;
}
*/

void * command_force_conf( void * arg )
{
	s_force_conf_update_func( );

	return NULL;
}

void * command_ftpget( void * arg )
{
	pthread_attr_t attr;
	ST_FTPGet_Info * pFTPGet = NULL;

	if ( 1 == s_is_ftpget_processing )
		goto __error_1;

	s_is_ftpget_processing = 1;	

	pFTPGet = TK_ALLOC( ST_FTPGet_Info, 1 );

	memcpy( pFTPGet, (ST_FTPGet_Info *)arg, sizeof(ST_FTPGet_Info) );

	/* ---------------------------------------------------------------------- */
	/* Thread Create : FTP Get */
	if( 0 != pthread_attr_init( &attr) )
		goto __error_2;
	
	if( 0 != pthread_attr_setdetachstate( &attr, PTHREAD_CREATE_DETACHED ) ) 
		goto __error_3;

	if( 0 != pthread_create( &s_thread_id  , 
                             &attr         ,
                             &thread_ftpget,
                             pFTPGet  ) )
		goto __error_3;

	pthread_attr_destroy(&attr);

__finally:	
	
	return NULL;
	
__error_3:	
	pthread_attr_destroy(&attr);
	fw_dbgf( D_ERR, "Failed to create a thread. \n" );	
	goto __clear;
__error_2:	
	fw_dbgf( D_ERR, "Failed to setup a thread attribution. \n" );	
	goto __clear;
__error_1:
	fw_dbgf( D_ERR, "The 'FTP Get' is processing currently. \n" );

__clear:
	TK_FREE(pFTPGet);
	s_is_ftpget_processing = 0;
	
	goto __finally;
}

void * command_lftpget( void * arg )
{
	pthread_attr_t attr;
	ST_LFTP_Info * pLFTP = NULL;

	if ( 1 == s_is_lftp_processing )
		goto __error_1;

	s_is_lftp_processing = 1;	

	pLFTP = TK_ALLOC( ST_LFTP_Info, 1 );
	memcpy( pLFTP, (ST_LFTP_Info *)arg, sizeof(ST_LFTP_Info) );

	/* ---------------------------------------------------------------------- */
	/* Thread Create : LFTP Get */
	if( 0 != pthread_attr_init( &attr) )
		goto __error_2;
	
	if( 0 != pthread_attr_setdetachstate( &attr, PTHREAD_CREATE_DETACHED ) ) 
		goto __error_3;

	if( 0 != pthread_create( &s_lftpthread_id  , 
                             &attr         ,
                             &thread_lftp,
                             pLFTP  ) )
		goto __error_3;

	pthread_attr_destroy(&attr);

__finally:	
	
	return NULL;
	
__error_3:	
	pthread_attr_destroy(&attr);
	fw_dbgf( D_ERR, "Failed to create a thread. \n" );	
	goto __clear;
__error_2:	
	fw_dbgf( D_ERR, "Failed to setup a thread attribution. \n" );	
	goto __clear;
__error_1:
	fw_dbgf( D_ERR, "The 'FTP Get' is processing currently. \n" );

__clear:
	TK_FREE(pLFTP);
	s_is_lftp_processing = 0;
	
	goto __finally;
}

void * command_lftpput( void * arg )
{
	pthread_attr_t attr;
	ST_LFTP_Info * pLFTP = NULL;

	if ( 1 == s_is_lftp_processing )
		goto __error_1;

	s_is_lftp_processing = 1;	

	pLFTP = TK_ALLOC( ST_LFTP_Info, 1 );
	memcpy( pLFTP, (ST_LFTP_Info *)arg, sizeof(ST_LFTP_Info) );

	/* ---------------------------------------------------------------------- */
	/* Thread Create : LFTP Put */
	if( 0 != pthread_attr_init( &attr) )
		goto __error_2;
	
	if( 0 != pthread_attr_setdetachstate( &attr, PTHREAD_CREATE_DETACHED ) ) 
		goto __error_3;

	if( 0 != pthread_create( &s_thread_id  , 
                             &attr         ,
                             &thread_lftp,
                             pLFTP  ) )
		goto __error_3;

	pthread_attr_destroy(&attr);

__finally:	
	
	return NULL;
	
__error_3:	
	pthread_attr_destroy(&attr);
	fw_dbgf( D_ERR, "Failed to create a thread. \n" );	
	goto __clear;
__error_2:	
	fw_dbgf( D_ERR, "Failed to setup a thread attribution. \n" );	
	goto __clear;
__error_1:
	fw_dbgf( D_ERR, "The 'FTP Put' is processing currently. \n" );

__clear:
	TK_FREE(pLFTP);
	s_is_lftp_processing = 0;
	
	goto __finally;
}

void * command_zip( void * arg )
{
	pthread_attr_t attr;
	ST_zip_Info * pzip = NULL;

	pzip = TK_ALLOC( ST_zip_Info, 1 );

	memcpy( pzip, (ST_zip_Info *)arg, sizeof(ST_zip_Info) );

	/* ---------------------------------------------------------------------- */
	/* Thread Create : Zip */
	if( 0 != pthread_attr_init( &attr) )
		goto __error_1;
	
	if( 0 != pthread_attr_setdetachstate( &attr, PTHREAD_CREATE_DETACHED ) ) 
		goto __error_2;

	if( 0 != pthread_create( &s_thread_id , 
                             &attr        ,
                             &thread_zip,
                             pzip  ) )
		goto __error_2;

	pthread_attr_destroy(&attr);

__finally:	
	
	return NULL;
	
__error_2:	
	pthread_attr_destroy(&attr);
	fw_dbgf( D_ERR, "Failed to create a thread. \n" );	
	goto __clear;
__error_1:	
	fw_dbgf( D_ERR, "Failed to setup a thread attribution. \n" );	
	goto __clear;

__clear:
	TK_FREE(pzip);
	
	goto __finally;
}

void * command_unzip( void * arg )
{
	pthread_attr_t attr;
	ST_zip_Info * pUnzip = NULL;

	pUnzip = TK_ALLOC( ST_zip_Info, 1 );

	memcpy( pUnzip, (ST_zip_Info *)arg, sizeof(ST_zip_Info) );

	/* ---------------------------------------------------------------------- */
	/* Thread Create : Unzip */
	if( 0 != pthread_attr_init( &attr) )
		goto __error_1;
	
	if( 0 != pthread_attr_setdetachstate( &attr, PTHREAD_CREATE_DETACHED ) ) 
		goto __error_2;

	if( 0 != pthread_create( &s_thread_id , 
                             &attr        ,
                             &thread_unzip,
                             pUnzip  ) )
		goto __error_2;

	pthread_attr_destroy(&attr);

__finally:	
	
	return NULL;
	
__error_2:	
	pthread_attr_destroy(&attr);
	fw_dbgf( D_ERR, "Failed to create a thread. \n" );	
	goto __clear;
__error_1:	
	fw_dbgf( D_ERR, "Failed to setup a thread attribution. \n" );	
	goto __clear;

__clear:
	TK_FREE(pUnzip);
	
	goto __finally;
}

void * command_usbnet_config_set( void * arg )
{
	ST_NetConf * pNetConf = (ST_NetConf *)arg;

	char IPAddr [16];
	char MACAddr[13];
	char GWAddr [16];
	char SMAddr [16];
	char IPv6Addr [50];
	char IPv6Gw   [50];
	char Ipv6Prefx [5];

	fw_dbg(D_INFO, "[USB IP/MAC Get] ip [%d.%d.%d.%d] "
				   "MAC [%02x:%02x:%02x:%02x:%02x:%02x]\n"  ,
				   pNetConf->USBIP[0] , pNetConf->USBIP[1]  ,
				   pNetConf->USBIP[2] , pNetConf->USBIP[3]  , 
				   pNetConf->USBMAC[0], pNetConf->USBMAC[1] ,
				   pNetConf->USBMAC[2], pNetConf->USBMAC[3] ,
				   pNetConf->USBMAC[4], pNetConf->USBMAC[5] ); 
	fw_dbg(D_INFO, "[USB GW Get] ip [%d.%d.%d.%d]\n",
				   pNetConf->USBGW[0], pNetConf->USBGW[1],
				   pNetConf->USBGW[2], pNetConf->USBGW[3]);
	
	snprintf(IPAddr, sizeof(IPAddr), "%d.%d.%d.%d", pNetConf->USBIP[0], pNetConf->USBIP[1],
								  pNetConf->USBIP[2], pNetConf->USBIP[3] );	//semgrep	sprintf(IPAddr,"%d.%d.%d.%d", pNetConf->USBIP[0], pNetConf->USBIP[1], pNetConf->USBIP[2], pNetConf->USBIP[3] );
	
	byte2hex(pNetConf->USBMAC, 6, MACAddr );

	snprintf(GWAddr, sizeof(GWAddr), "%d.%d.%d.%d", pNetConf->USBGW[0], pNetConf->USBGW[1],
								  pNetConf->USBGW[2], pNetConf->USBGW[3] );	//semgrep	sprintf(GWAddr,"%d.%d.%d.%d", pNetConf->USBGW[0], pNetConf->USBGW[1], pNetConf->USBGW[2], pNetConf->USBGW[3] );
	snprintf(SMAddr, sizeof(SMAddr), "%d.%d.%d.%d", pNetConf->USBSM[0], pNetConf->USBSM[1],
								  pNetConf->USBSM[2], pNetConf->USBSM[3] );	//semgrep	sprintf(SMAddr,"%d.%d.%d.%d", pNetConf->USBSM[0], pNetConf->USBSM[1], pNetConf->USBSM[2], pNetConf->USBSM[3] );

	snprintf(IPv6Addr, sizeof(IPv6Addr), "%x:%x:%x:%x:%x:%x:%x:%x", pNetConf->IP6[0],
												pNetConf->IP6[1],
												pNetConf->IP6[2],
												pNetConf->IP6[3],
												pNetConf->IP6[4],
												pNetConf->IP6[5],
												pNetConf->IP6[6],
												pNetConf->IP6[7] );	//semgrep	sprintf(IPv6Addr,"%x:%x:%x:%x:%x:%x:%x:%x", ...);
	snprintf(IPv6Gw, sizeof(IPv6Gw), "%x:%x:%x:%x:%x:%x:%x:%x", pNetConf->GW6[0],
											  pNetConf->GW6[1],
											  pNetConf->GW6[2],
											  pNetConf->GW6[3],
											  pNetConf->GW6[4],
											  pNetConf->GW6[5],
											  pNetConf->GW6[6],
											  pNetConf->GW6[7] );	//semgrep	sprintf(IPv6Gw,"%x:%x:%x:%x:%x:%x:%x:%x", ...);
	snprintf(Ipv6Prefx, sizeof(Ipv6Prefx), "%d", pNetConf->IP6_PRFX );	//semgrep	sprintf(Ipv6Prefx, "%d", pNetConf->IP6_PRFX );
	 

	fw_dbg( D_INFO, "\n" );
	fw_dbg( D_INFO, "========================================\n" );
	fw_dbg( D_INFO, " [ USB Network ] : Change  IP    [%s] \n", IPAddr    );
	fw_dbg( D_INFO, "                           MAC   [%s] \n", MACAddr   );
	fw_dbg( D_INFO, "                           GW    [%s] \n", GWAddr    );
	fw_dbg( D_INFO, "                           SM    [%s] \n", SMAddr    );
	fw_dbg( D_INFO, "                           v6IP  [%s] \n", IPv6Addr  );
	fw_dbg( D_INFO, "                           v6GW  [%s] \n", IPv6Gw    );
	fw_dbg( D_INFO, "                           v6ID  [%s] \n", Ipv6Prefx );
	fw_dbg( D_INFO, "========================================\n" );

	/* netconf */
	s_NetConf->set_USBIP_a ( s_NetConf, pNetConf->USBIP    );	
	s_NetConf->set_USBMAC_a( s_NetConf, pNetConf->USBMAC   );
	s_NetConf->set_USBGW_a ( s_NetConf, pNetConf->USBGW    );
	s_NetConf->set_USBSM_a ( s_NetConf, pNetConf->USBSM    );
	s_NetConf->set_IP6_a   ( s_NetConf, pNetConf->IP6      );
	s_NetConf->set_GW6_a   ( s_NetConf, pNetConf->GW6      );
	s_NetConf->set_IP6_PRFX( s_NetConf, pNetConf->IP6_PRFX );

	/* Apply ifconfig */
	changeUSBEtherIP ( IPAddr, SMAddr );
	UDP_changeModemIP((INT8U *)pNetConf->USBIP);

	sys_sleep( 1000 );
	changeUSBEtherMAC( MACAddr, 1 );
	sys_sleep( 1000 );
	changeUSBEtherGW ( GWAddr  );
	sys_sleep( 1000 );
	changeUSBEtherIPv6( IPv6Addr, Ipv6Prefx );
	sys_sleep( 1000 );
	changeUSBEtherGWv6( IPv6Gw, Ipv6Prefx );

    s_force_conf_update_func( );

/* usb mac test code */
#if 0
	get_Uboot_USBMacAddress(MACAddr);
	fw_dbg( D_INFO, "                        USB MAC [%s] \n", MACAddr );

	char str[17];
	snprintf( str, sizeof(str), "000B0B0C0D03");	//semgrep	sprintf( str, "000B0B0C0D03");
                                           
	fw_dbg( D_INFO, "                        USB MAC to [%s] \n", str );
	changeUSBEtherMAC(str, 1);

	get_Uboot_USBMacAddress(MACAddr);
	fw_dbg( D_INFO, "                   Changed USB MAC [%s] \n", MACAddr );
#endif
	
	return NULL;
}

void * command_usbnet_config_get( void * arg )
{
	ST_NetConf * pNetConf = (ST_NetConf *)arg;

	if ( NULL == pNetConf )
	{
		fw_dbgf( D_ERR, "Invalid Parameter. ( ST_NetConf ) \n" );
		return NULL; 
	}

	memcpy( pNetConf->USBIP , s_NetConf->USBIP , sizeof( s_NetConf->USBIP  ) );
	memcpy( pNetConf->USBMAC, s_NetConf->USBMAC, sizeof( s_NetConf->USBMAC ) );
	memcpy( pNetConf->USBGW , s_NetConf->USBGW , sizeof( s_NetConf->USBGW  ) );

	memcpy( (INT8U *)pNetConf->IP6 ,
			(INT8U *)s_NetConf->IP6,
			sizeof( s_NetConf->IP6 ) );
	memcpy( (INT8U *)pNetConf->GW6 ,
			(INT8U *)s_NetConf->GW6,
			sizeof( s_NetConf->GW6 ) );
	pNetConf->IP6_PRFX = s_NetConf->IP6_PRFX;

	return NULL;
}
