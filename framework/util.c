#include "common_header.h"

#include "queue.h"
#include "core_conf.h"
#include "debug.h"
#include "transport.h"
#include "update.h"

#include <wait.h>

#include <ifaddrs.h>
#include <netinet/ip.h>       /* IP_MAXPACKET (which is 65535) */
#include <bits/ioctls.h>      /* defines values for argument "request" of ioctl. */
#include <net/if.h>           /* struct ifreq */
#include <linux/if_ether.h>   /* ETH_P_ARP = 0x0806 */
#include <linux/if_packet.h>  /* struct sockaddr_ll (see man 7 packet) */
#include <net/ethernet.h>

/*////////////////////////////////////////////////////////////////////////////*/
/* Debug                                                                      */
#define D_INFO ( D_FRAMEWORK| D2_INFO )
#define D_ERR  ( D_FRAMEWORK| D2_ERR  )

/*////////////////////////////////////////////////////////////////////////////*/
/* Local Variables                                                            */
static struct sigaction s_sig_act;
static sigset_t s_sigmask;

static int * s_Main_Done = NULL;

//2020-05-06 20pncr		
static pthread_mutex_t s_mutex;

Support_Command;

/* -------------------------------------------------------------------------- */
/* Local Functions                                                            */
static void sig_handler( int signo )
{
	if ( ( SIGTERM == signo ) || ( SIGINT == signo ) )
	{
		if ( SIGINT == signo )
			fw_dbg( D_INFO, "\n  << DMCU : request to stop service. >>\n\n");

		*s_Main_Done = 1;
	}
/* For Debug
	else
	{
		fw_dbg( D_INFO, "Signal NO. = (%d) \n", signo );
	}
*/
}

void * tk_calloc_checked( size_t count, size_t size )
{
	size_t total_size = 0;
	void * ptr = NULL;

	if ( 0 == count || 0 == size )
		return NULL;

	if ( count > ( SIZE_MAX / size ) )
		return NULL;

	total_size = count * size;

	ptr = malloc( total_size );
	if ( NULL != ptr )
		memset( ptr, 0, total_size );

	return ptr;
}

char * tk_strdup_checked( const char * src )
{
	size_t length = 0;
	char * dst = NULL;

	if ( NULL == src )
		return NULL;

	length = strlen( src );
	if ( SIZE_MAX == length )
		return NULL;

	dst = (char *)tk_calloc_checked( length + 1, sizeof(char) );
	if ( NULL != dst )
		memcpy( dst, src, length + 1 );

	return dst;
}

static int sys_cmd_validate( const char * ptrcmd )
{
	const unsigned char * pch = NULL;

	if ( NULL == ptrcmd || '\0' == ptrcmd[0] )
		return ERR_FAIL;

	for ( pch = (const unsigned char *)ptrcmd; '\0' != *pch; pch++ )
	{
		if ( '\n' == *pch || '\r' == *pch )
			return ERR_FAIL;

		if ( !isprint( *pch ) && !isspace( *pch ) )
			return ERR_FAIL;
	}

	return ERR_SUCCESS;
}

FILE * sys_cmd_pipe_open( const char * ptrcmd, pid_t * pid_out )
{
	int pipefd[2] = { -1, -1 };
	pid_t pid = -1;
	FILE * pfp = NULL;

	if ( ERR_SUCCESS != sys_cmd_validate( ptrcmd ) )
		return NULL;

	if ( 0 != pipe( pipefd ) )
		return NULL;

	pid = fork();
	if ( 0 > pid )
	{
		close( pipefd[0] );
		close( pipefd[1] );
		return NULL;
	}

	if ( 0 == pid )
	{
		close( pipefd[0] );

		if ( 0 > dup2( pipefd[1], STDOUT_FILENO ) ||
		     0 > dup2( pipefd[1], STDERR_FILENO ) )
		{
			_exit( 127 );
		}

		close( pipefd[1] );
		// nosemgrep: kisa.kisa-c-dangerous-api-system
		execl( "/bin/sh", "sh", "-c", ptrcmd, (char *)NULL );
		_exit( 127 );
	}

	close( pipefd[1] );

	pfp = fdopen( pipefd[0], "r" );
	if ( NULL == pfp )
	{
		close( pipefd[0] );
		while ( 0 > waitpid( pid, NULL, 0 ) && EINTR == errno ) {}
		return NULL;
	}

	if ( NULL != pid_out )
		*pid_out = pid;

	return pfp;
}

int sys_cmd_pipe_close( FILE * pfp, pid_t pid )
{
	int status = -1;

	if ( NULL != pfp )
		fclose( pfp );

	if ( 0 < pid )
	{
		while ( 0 > waitpid( pid, &status, 0 ) && EINTR == errno ) {}
	}

	return status;
}

static int sys_cmd_wait( const char * ptrcmd )
{
	pid_t pid = -1;
	int status = -1;

	if ( ERR_SUCCESS != sys_cmd_validate( ptrcmd ) )
		return -1;

	pid = fork();
	if ( 0 > pid )
		return -1;

	if ( 0 == pid )
	{
		// nosemgrep: kisa.kisa-c-dangerous-api-system
		execl( "/bin/sh", "sh", "-c", ptrcmd, (char *)NULL );
		_exit( 127 );
	}

	while ( 0 > waitpid( pid, &status, 0 ) && EINTR == errno ) {}

	return status;
}

/* -------------------------------------------------------------------------- */
/* Global Functions                                                           */

/* ---------------------------------------- */
/* init : for sys_sleep, sys_usleep         */
/* ---------------------------------------- */
void init_util( int ** ppMain_Done )
{
	s_Main_Done = *ppMain_Done;

	/* for block */
	sigfillset( &s_sigmask);           /* all init       */
	sigdelset ( &s_sigmask, SIGTERM ); /* except SIGTERM */
	sigdelset ( &s_sigmask, SIGINT  ); /* except SIGINT  */
	sigdelset ( &s_sigmask, SIGQUIT ); /* except SIGQUIT */
	sigdelset ( &s_sigmask, SIGKILL ); /* except SIGKILL */
	sigdelset ( &s_sigmask, SIGUSR1 ); /* except SIGUSR1 */
	sigdelset ( &s_sigmask, SIGTSTP ); /* except SIGTSTP */

	s_sig_act.sa_handler = (void *)sig_handler;
	s_sig_act.sa_mask  = s_sigmask;
	s_sig_act.sa_flags = SA_NOMASK;

	sigaction( SIGTERM, &s_sig_act, 0 );
	sigaction( SIGINT , &s_sig_act, 0 );
	sigaction( SIGQUIT, &s_sig_act, 0 );
	sigaction( SIGKILL, &s_sig_act, 0 );
	sigaction( SIGUSR1, &s_sig_act, 0 );
	sigaction( SIGTSTP, &s_sig_act, 0 );

//2020-05-06 20pncr			
	pthread_mutex_init( &s_mutex, NULL );
}

#if 1 	//2020-05-06 20pncr			//2020-04-21	
void close_util( void )
{
	pthread_mutex_destroy( &s_mutex );
}
#endif /* NEVER */

/* ---------------------------------------- */
/* Setup : Command Call                     */
/* ---------------------------------------- */
void setup_command( ST_Command_Table * command )
{
	/* Command Setup */
	Setup_Command( *command->p_command );
}

void command( COMMAND_TYPE command_type, void * data )
{
	CommandCall( command_type, data );
}

/* ---------------------------------------- */
/* String                                   */
/* ---------------------------------------- */
void ltrim( char * ptrstr )
{
	char *s = ptrstr;
	while( isspace( *s ))
		s++;
	while(( *ptrstr++ = *s++ ));
}

void rtrim( char * ptrstr )
{
	char * s = ptrstr;
	register int i;

	for( i = strlen( s ) -1; isspace( *( s+i ) ); i-- )
		*( s+i ) = '\0';
}

void trim( char * ptrstr )
{
	rtrim( ptrstr );
	ltrim( ptrstr );
}

/*
  function : hexa2byte
  parameter :
             ptrs    : null end
             out_len : output size
             out     : output byte array
 */
int hexa2byte( char * pSZ, int out_len, BYTE * out )
{
	BYTE oneByte = 0;
	BYTE * ByteArr = NULL;

	if ( NULL == pSZ ) return ERR_FAIL;
	if ( NULL == out ) return ERR_FAIL;

	memset( out, 0, out_len );

	ByteArr = out;

	while ( NULL != pSZ && 0 < out_len--)
	{
		oneByte = *pSZ++;
		oneByte -= ( oneByte > '9') ?  ('A' - 10): '0';
		*ByteArr = oneByte << 4; /* place high nibble */

		if ( NULL != pSZ )
		{
			oneByte = *pSZ++;
			oneByte -= ( oneByte > '9') ?  ('A' - 10): '0';
			*ByteArr |= oneByte; /* place low nibble */
		}
		else
			break;

		++ByteArr;
	}

	return ERR_SUCCESS;
}

int byte2hex( BYTE * ByteArr, int byte_len, char * out )
{
	int nCount = 0;

	if ( NULL == ByteArr ) return ERR_FAIL;
	if ( NULL == out     ) return ERR_FAIL;

	nCount = byte_len;

	while ( nCount-- )
	{
		snprintf( out, 3, "%02X",
				(ByteArr[0]) & 0xFF );
		ByteArr++;
		out = out + 2;
	};

	return ERR_SUCCESS;
}

int byte2hex_r( BYTE * ByteArr, int byte_len, char * out )
{
	int nCount = 0;

	if ( NULL == ByteArr ) return ERR_FAIL;
	if ( NULL == out     ) return ERR_FAIL;

	nCount = byte_len;

	ByteArr = ByteArr + nCount;

	while ( nCount-- )
	{
		ByteArr--;
		snprintf( out, 3, "%02X",
				(ByteArr[0]) & 0xFF );
		out = out + 2;
	};

	return ERR_SUCCESS;
}

void toupper_str( char * ptrstr )
{
	char *ptr = ptrstr;

	while( *ptr )
	{
		if( islower( *ptr ) )
			*ptr = toupper( *ptr );
		ptr++;
	}
}
void tolower_str( char * ptrstr )
{
	char *ptr = ptrstr;

	while( *ptr )
	{
		if( isupper( *ptr ) )
			*ptr = tolower( *ptr );
		ptr++;
	}
}

void Wordto2Byte( INT8U * reval, INT16U wval )
{
	reval[0] = (wval >> 8) & 0xFF;
	reval[1] = (INT8U)wval & 0xFF;
}

void Wordto2ByteInstall( INT8U * reval, INT16U wval )
{
	reval[0] = (INT8U)wval & 0xFF;
	reval[1] = (wval >> 8) & 0xFF;
}


void little_BytetoWord( INT8U * val, INT16U * wval )
{
	INT16U temp;

	temp = (INT16U)val[0] | ((INT16U)val[1] << 8) ;

	* wval = temp;
}

void big_BytetoWord( INT8U * val, INT16U * wval )
{
	INT16U temp;

	temp = (INT16U)val[1] | ((INT16U)val[0] << 8) ;

	* wval = temp;
}

INT8U atoh( INT8U value )
{
    INT8U num = 0;

    if     ( (value >= '0') && (value <= '9') ) num = value -'0';
    else if( (value >= 'a') && (value <= 'f') ) num = 10 + value - 'a';
    else if( (value >= 'A') && (value <= 'F') ) num = 10 + value - 'A';
    else num = ' ';

    return num;
}

INT8U AtoHex2( INT8U *_d )
{
    INT8U Value;

    Value = ( ( atoh( _d[0] ) << 4 ) & 0xF0 ) | ( atoh( _d[1] ) & 0x0F );

    return Value;
}

INT16U AtoHex4( INT8U *_d )
{
    INT16U Value;

    Value = ( ( atoh( _d[0] ) << 12 ) & 0xF000 ) |
    		( ( atoh( _d[1] ) << 8  ) & 0x0F00 ) |
    		( ( atoh( _d[2] ) << 4  ) & 0x00F0 ) |
    		(   atoh( _d[3] )         & 0x000F );

    return Value;
}
INT32U AtoHex6( INT8U *_d )
{
    INT32U Value;

    Value = ( ( atoh( _d[0] ) << 20 ) & 0xF00000 ) |
    		( ( atoh( _d[1] ) << 16 ) & 0x0F0000 ) |
    		( ( atoh( _d[2] ) << 12 ) & 0x00F000 ) |
    		( ( atoh( _d[3] ) << 8  ) & 0x000F00 ) |
    		( ( atoh( _d[5] ) << 4  ) & 0x0000F0 ) |
    		(   atoh( _d[6] )         & 0x00000F );

    return Value;
}
INT32U AtoHex8( INT8U *_d )
{
    INT32U Value;

    Value = ( ( atoh( _d[0] ) << 28 ) & 0xF0000000 ) |
    		( ( atoh( _d[1] ) << 24 ) & 0x0F000000 ) |
    		( ( atoh( _d[2] ) << 20 ) & 0x00F00000 ) |
    		( ( atoh( _d[3] ) << 16 ) & 0x000F0000 ) |
    		( ( atoh( _d[4] ) << 12 ) & 0x0000F000 ) |
    		( ( atoh( _d[5] ) << 8  ) & 0x00000F00 ) |
    		( ( atoh( _d[6] ) << 4  ) & 0x000000F0 ) |
    		(   atoh( _d[7] )         & 0x0000000F );

    return Value;
}

INT16U convPauPwr( INT8U int_val, INT8U point_val )
{
	INT16U ret_val=0;

	ret_val = point_val;
	ret_val += ((INT16U)int_val * 10);

	return ret_val;
}

size_t u_strlen( unsigned char * str )
{
	return strlen((const char*)str);
}


/* ---------------------------------------- */
/* Time                                     */
/* ---------------------------------------- */
void sys_sleep( int msec )
{
	struct timespec timeout;

	timeout.tv_sec = msec / 1000;
	timeout.tv_nsec = (msec % 1000) * (1000 * 1000);

    pselect( 0, (fd_set *)0, (fd_set *)0, (fd_set *)0, &timeout, &s_sigmask );
}

void sys_usleep( int usec )
{
	struct timespec timeout;

	timeout.tv_sec = usec / 1000000;
	timeout.tv_nsec = ( usec % 1000000 ) * ( 1000 );

    pselect( 0, (fd_set *)0, (fd_set *)0, (fd_set *)0, &timeout, &s_sigmask );
}

unsigned int get_tickcount( void )
{
    INT32U tick = 0;
    struct timespec now;
    int flag = 0;

tick_retry:
    /* overflow of about 49day */
    if( 0 == clock_gettime( CLOCK_MONOTONIC, &now ) )
    {
        tick =  now.tv_sec*1000 + now.tv_nsec/1000000;
    }
    else
    {
        if( flag == 0 )
        {
            flag = 1;
            fw_dbg( D_ERR, "Fail to Read TICK COUNT \n ");
            sys_sleep( 1 );
            goto tick_retry;
        }
    }

    /* return milesec */
    return tick;
}

/* ---------------------------------------- */
/* System                                   */
/* ---------------------------------------- */

#if 1	//2020-05-06 20pncr		
int system_cmd( char * ptrcmd )
{
	int nReturn = ERR_FAIL;
	int status = -1;
	
	if ( ptrcmd == NULL )
		return ERR_FAIL;

	status = sys_cmd_wait( ptrcmd );	//semgrep	nReturn = system( ptrcmd );

	if ( -1 == status || ( WIFEXITED( status ) && 127 == WEXITSTATUS( status ) ) )
		goto __error_1;
	
	if ( WIFSIGNALED(status) && ( WTERMSIG(status) == SIGINT  || 
	                               WTERMSIG(status) == SIGQUIT ) )
	{
		goto __error_2;
	}
	
	sys_sleep( 10 );

	nReturn = ERR_SUCCESS;

__finally:
	return nReturn;
	
__error_2:
	fw_dbgf( D_ERR, "failed a [%s] command. return [%d]\n", ptrcmd, status );
	goto __finally;
__error_1:
	fw_dbgf( D_ERR, "Exit with signal. [%s] command. return [%d]\n", ptrcmd, status );
	goto __finally;
	
}
#endif

#if 1	//2020-05-06 20pncr			#else	//2020-04-21	
int rsps_system_cmd( char * ptrcmd )
{
	return sys_cmd_raw( ptrcmd, 1 );
}

int sys_cmd_raw( char * ptrcmd, int option )
{
	int nReturn = ERR_FAIL;

	FILE * pfp = NULL;
	pid_t cmd_pid = -1;
	int result = 0;

	char * output = NULL;

	size_t len = 0;

	int cmd_print = 0;

	if ( NULL == ptrcmd ) goto __error_1;

	pthread_mutex_lock( &s_mutex );

	/* Open a shell command */
	if ( NULL == ( pfp = sys_cmd_pipe_open( ptrcmd, &cmd_pid ) ) )	//semgrep	if ( NULL == ( pfp = popen( ptrcmd, "r" ) ) )
		goto __error_2;

	while ( -1 != getline( &output, &len, pfp ) )
	{
		if ( NULL == strstr( ptrcmd, "/dev/null" ) )
		{
			if ( 0 == cmd_print )
			{
				cmd_print = 1;
				if ( option & 0x01 )
					fw_dbg( D_ERR, VT_YELLOW "CMD   : %s\nOutput: %s" VT_END, ptrcmd, output );
				else
					printf( VT_YELLOW "CMD   : %s\nOutput: %s" VT_END, ptrcmd, output );
			}
			else
			{
				if ( option )
					fw_dbg( D_ERR, VT_YELLOW "Output: %s" VT_END, output );
				else
					printf( VT_YELLOW "Output: %s" VT_END, output );
			}
		}
	}

	if ( NULL == strstr( ptrcmd, "/dev/null" ) &&
		 0 == cmd_print                        &&
		 (option & 0x02) )
	{
		if ( option )
			fw_dbg( D_ERR, VT_YELLOW "CMD   : %s\n" VT_END, ptrcmd );
		else
			printf( VT_YELLOW "CMD   : %s\n" VT_END, ptrcmd );
	}

	TK_FREE( output );

	result = sys_cmd_pipe_close( pfp, cmd_pid );	//semgrep	result = pclose( pfp );
	pfp = NULL;
	cmd_pid = -1;

	if ( 0 != WEXITSTATUS(result) ) goto __error_3;

	pthread_mutex_unlock( &s_mutex );

	nReturn = ERR_SUCCESS;

__finally:
	return nReturn;

__error_3:
	pthread_mutex_unlock( &s_mutex );

	if ( NULL == strstr( ptrcmd, "/dev/null" ) )
	{
		if ( option )
			fw_dbgf( D_ERR, VT_RED "Failed to excute command:[%s]\n"
							VT_END, ptrcmd );
		else
			printf( VT_RED "Failed to excute command:[%s]\n"
					VT_END, ptrcmd );
	}
	goto __finally;
__error_2:
	pthread_mutex_unlock( &s_mutex );

	if ( NULL == strstr( ptrcmd, "/dev/null" ) )
	{
		if ( option )
			fw_dbgf( D_ERR, VT_RED "Failed to excute popen. command:[%s]\n"
							VT_END, ptrcmd );
		else
			printf( VT_RED "Failed to excute popen. command:[%s]\n"
					VT_END, ptrcmd );
	}
	goto __finally;
__error_1:
	if ( NULL == strstr( ptrcmd, "/dev/null" ) )
	{
		if ( option )
			fw_dbgf( D_ERR, VT_RED "Invalid Parameter]\n" VT_END );
		else
			fputs( VT_RED "Invalid Parameter\n" VT_END, stdout );	//semgrep	printf( VT_RED "Invalid Parameter\n" VT_END );
	}
	goto __finally;
}
#endif

unsigned int getBootCount( void )
{
	return get_BootCount();
}

int ResetBootCount( void )
{
	return Reset_BootCount();
}

char * get_version_bootstrap( void )
{
	return version_bootstrap();
}

char * get_version_uboot( void )
{
	return version_uboot();
}

char * get_version_kernel( void )
{
	return version_kernel();
}

char * get_version_rootfs( void )
{
	return version_rootfs();
}

char * get_version_appfs( void )
{
	return version_appfs();
}

int dhcpclient_daemon( char *cmd, int is_echo )
{
	pid_t  pid ;
	char cmdline[MAX_PRINT_UNIT_SIZE];
	memset(cmdline,'\0',sizeof(cmdline));

	pid = fork();

	if( pid == 0 )
	{
		if ( is_echo )
			snprintf(cmdline, sizeof(cmdline), "%s %s", "/etc/init.d/S81dhcp-client", cmd );	//semgrep	sprintf(cmdline,"%s %s", "/etc/init.d/S81dhcp-client",cmd );
		else
			snprintf(cmdline, sizeof(cmdline), "%s %s >> /dev/null", "/etc/init.d/S81dhcp-client", cmd );	//semgrep	sprintf(cmdline,"%s %s >> /dev/null", "/etc/init.d/S81dhcp-client",cmd );

		system_cmd( cmdline );
		exit( 0 );
	}
	return ERR_SUCCESS;
}

int ftp_restart( int is_echo )
{
	if ( is_echo )
		system_cmd( "/etc/init.d/S70vsftpd restart &" );
	else
		system_cmd( "/etc/init.d/S70vsftpd restart >> /dev/null &" );

	return ERR_SUCCESS;
}

int ftp_state( void )
{
	int nReturn = ERR_FAIL;

	int nLoop = 0;

	char output[100];
	char cmdstr[100];
	pid_t cmd_pid = -1;

	FILE * pfp = NULL;

	memset( cmdstr, '\0', sizeof( cmdstr ) );
	memset( output, '\0', sizeof( output ) );

	/* Command */
	snprintf( cmdstr, sizeof(cmdstr), "%s",
				 "netstat -a | grep ftp");

	/* Execute Command */
	pfp = sys_cmd_pipe_open( cmdstr, &cmd_pid );	//semgrep	pfp = popen( cmdstr, "r" );

	if( NULL == pfp )
		return nReturn;

	/* Receive response */
	for( nLoop = 0; nLoop < 10; nLoop++ )
	{
		if ( NULL == fgets( output, sizeof( output ), pfp ) )
		{
			sys_sleep( 50 );
			continue;
		}

		/* Check */
		if ( NULL != strstr( output, "LISTEN" ) )
		{
			nReturn = ERR_SUCCESS;

			break;
		}
	}

	sys_cmd_pipe_close( pfp, cmd_pid );	//semgrep	pclose( pfp );

	return nReturn;
}

unsigned int getcalctimer( unsigned int starttime )
{
    unsigned int cur_tick = 0;
	unsigned int temp_time = 0;

	temp_time = starttime ;

    cur_tick = get_tickcount();
	if( cur_tick >= temp_time ) return( cur_tick - temp_time );
	else                        return( (0xFFFFFFFF - temp_time ) + cur_tick );
}

int gettimercompare( unsigned int * timer, unsigned int target_time )
{
    unsigned int cur_tick = 0;
    unsigned int cal_time = 0;
	unsigned int temp_time = 0;

	temp_time = *timer;
    cur_tick = get_tickcount();

	if( cur_tick >= temp_time )
		cal_time = cur_tick - temp_time ;
	else
		cal_time = ( (0xFFFFFFFF - temp_time ) + cur_tick );

    if( cal_time >= target_time )
        *timer = get_tickcount();
    else
        return 0;

    return 1;
}

int cpu_load( int * load )
{
	int nReturn = ERR_FAIL;

	char CPU_ID[4] = { 0 };
	int Jiffies[4] = { 0 };

	int temp_load = 0;

	FILE * fp = NULL;

	if ( NULL == ( fp = fopen( "/proc/stat", "r" ) ) )
		goto __error_1;

	fscanf( fp, "%s %d %d %d %d", /* USER, USER_NICE, SYSTEM, IDLE */
			CPU_ID,
			&Jiffies[0],
			&Jiffies[1],
			&Jiffies[2],
			&Jiffies[3] );

	fclose( fp );

	temp_load = (int)( 100.0 * ( 1.0 -  Jiffies[3] /
										(double)(Jiffies[0] + Jiffies[1] +
									 			 Jiffies[2] + Jiffies[3] ) ) );

	if ( NULL == load )
		fw_dbgf( D_INFO, VT_YELLOW "CPU Load [ %d %% ] \n" VT_END, temp_load );
	else
		*load = temp_load;

	nReturn = ERR_SUCCESS;

__finally:
	return nReturn;

__error_1:
	fw_dbgf( D_ERR, "Failed to Read /proc/stat. \n" );
	if ( NULL != load ) *load = 0;
	goto __finally;
}

/* ---------------------------------------- */
/* Network                                  */
/* ---------------------------------------- */
int net_ifconfig( const char * pIFName, int up_down )
{
	int nReturn = ERR_FAIL;

	int socket_FD = -1;
	struct ifreq ifrequest;

	if ( 0 > ( socket_FD = socket( AF_INET, SOCK_DGRAM, 0 ) ) )
		goto __error_1;

	snprintf( ifrequest.ifr_name, IFNAMSIZ, "%s", pIFName );

	if( 0 > ioctl( socket_FD, SIOCGIFFLAGS, &ifrequest ) )
		goto __error_2;

	snprintf(ifrequest.ifr_name, IFNAMSIZ, "%s", pIFName);

	if ( INTERFACE_UP == up_down )
		ifrequest.ifr_flags |= IFF_UP | IFF_RUNNING;
	else if( INTERFACE_DOWN == up_down )
		ifrequest.ifr_flags &= ~IFF_UP;
	else
		goto __error_3;

	if ( 0 > ioctl( socket_FD, SIOCSIFFLAGS, &ifrequest ) )
		goto __error_4;

	nReturn = ERR_SUCCESS;

__finally:
	if ( 0 <= socket_FD ) close( socket_FD );

	return nReturn;

__error_1:
/*
	fw_dbgf( D_ERR, "Failed to create socket. \n" );
*/
__error_2:
/*
	fw_dbgf( D_ERR, "Failed to set a SIOCGIFFLAGS \n" );
*/
__error_3:
/*
	fw_dbgf( D_ERR, "Parameter Error ( INTERFACE_UP or INTERFACE_DOWN ) \n" );
*/
__error_4:
/*
	fw_dbgf( D_ERR, "Failed to set a SIOCSIFFLAGS (UP/DOWN)\n" );
*/
	goto __finally;
}

int net_ifconfig_up( const char * pIFName)
{
	int nReturn = ERR_FAIL;
	int socket_FD = -1;
	struct ifreq ifrequest;

	char cmd[ 150 ];
	memset( cmd, 0, sizeof( cmd ));

	if ( 0 > ( socket_FD = socket( AF_INET, SOCK_DGRAM, 0 ) ) )
		goto __error_1;

	snprintf( ifrequest.ifr_name, IFNAMSIZ, "%s", pIFName );

	if( 0 > ioctl( socket_FD, SIOCGIFFLAGS, &ifrequest ) )
		goto __error_2;

	snprintf(ifrequest.ifr_name, IFNAMSIZ, "%s", pIFName);

	if(!(ifrequest.ifr_flags & IFF_UP))
	{
		ifrequest.ifr_flags |= IFF_UP | IFF_RUNNING;
	}

	if ( 0 > ioctl( socket_FD, SIOCSIFFLAGS, &ifrequest ) )
		goto __error_2;

	nReturn = ERR_SUCCESS;

__finally:
	if ( 0 <= socket_FD ) close( socket_FD );

	return nReturn;

__error_1:
/*
	fw_dbgf( D_ERR, "Failed to create socket. \n" );
*/
__error_2:
	snprintf(cmd, sizeof(cmd), "ifconfig %s up", IF_NAME);	//semgrep	sprintf(cmd , "ifconfig %s up", IF_NAME);
	nReturn = system_cmd( cmd );

	goto __finally;
}

int getMACAddress( const char * pIFName, char * pMAC )
{
	int nReturn = ERR_FAIL;

	int socket_FD = -1;
	struct ifreq ifrequest;

	INT08U pMAC_temp[6];

	if ( 0 > ( socket_FD = socket( AF_INET, SOCK_DGRAM, 0 ) ) )
		goto __error_1;

	memset( &ifrequest, 0, sizeof( ifrequest ) );

	snprintf( ifrequest.ifr_name, IFNAMSIZ, "%s", pIFName );
	if( 0 > ioctl( socket_FD, SIOCGIFHWADDR, &ifrequest ) )
		goto __error_2;

	memcpy( pMAC_temp, ifrequest.ifr_hwaddr.sa_data, ETH_ALEN );

	snprintf( pMAC, 13, "%02X%02X%02X%02X%02X%02X",
					( (int)pMAC_temp[0]) & 0xFF, ((int)pMAC_temp[1] ) & 0xFF,
					( (int)pMAC_temp[2]) & 0xFF, ((int)pMAC_temp[3] ) & 0xFF,
					( (int)pMAC_temp[4]) & 0xFF, ((int)pMAC_temp[5] ) & 0xFF );

	nReturn = ERR_SUCCESS;

__finally:
	if ( 0 <= socket_FD ) close( socket_FD );

	return nReturn;

__error_1:
	fw_dbgf( D_ERR, "Failed to create socket. \n" );
__error_2:
	fw_dbgf( D_ERR, "Failed to get a SIOCGIFHWADDR \n" );
	goto __finally;

}

int getNetworkIP( const char * pIFName, char * pIPAddr )
{
	int nReturn = ERR_FAIL;

	struct ifreq       ifrequest;
	struct sockaddr_in addr     ;

	int socket_FD = -1;

	if ( 0 > ( socket_FD = socket( AF_INET, SOCK_DGRAM, 0 ) ) )
		goto __error_1;

	snprintf( ifrequest.ifr_name, IFNAMSIZ, "%s", pIFName );

	/* Check if IP address is configured. */
	if ( 0 > ioctl( socket_FD, SIOCGIFADDR, &ifrequest ) )
		goto __error_2;

	memcpy( &addr, &ifrequest.ifr_addr, sizeof( addr ));

	snprintf( pIPAddr, 16, "%s", inet_ntoa( addr.sin_addr ) );

	nReturn = ERR_SUCCESS;

__finally:
	if ( 0 <= socket_FD ) close( socket_FD );

	return nReturn;

__error_1:
	fw_dbgf( D_ERR, "Failed to create socket. \n" );
__error_2:
	fw_dbgf( D_ERR, "Failed to get a SIOCGIFHWADDR \n" );
	goto __finally;
}

int getNetworkIPv6( const char * pIFName, char * pIPAddr )
{
	int nReturn = ERR_FAIL;
	struct ifaddrs *ifaddr, *ifa;
    struct sockaddr_in6 *current_addr;

	if (getifaddrs(&ifaddr) == -1) {
        perror("getifaddrs");
        nReturn = -1;
        goto __error_1;
    }

	for (ifa = ifaddr; ifa != NULL; ifa = ifa->ifa_next)
    {
    	if (strcmp(ifa->ifa_name, pIFName) == 0)
    	{
	        if (ifa->ifa_addr->sa_family != AF_INET6) continue;

	        current_addr = (struct sockaddr_in6 *) ifa->ifa_addr;
			inet_ntop(AF_INET6, current_addr, pIPAddr, INET6_ADDRSTRLEN);
	        nReturn = ERR_SUCCESS;
    	}
    }

__finally:
	freeifaddrs(ifaddr);

	return nReturn;

__error_1:
	fw_dbgf( D_ERR, "Failed to get addrs. \n" );
	goto __finally;
}

int get_Uboot_NetworkIP( unsigned char * pIPAddr )
{
	int nReturn = ERR_FAIL;

	FILE *fp;
	char *line = NULL;
	size_t len = 0;
	ssize_t read;
	char szcmd[ 100 ];
	char *ptr = NULL;
	int index = 0;

	memset( szcmd, 0, sizeof( szcmd ));
	snprintf( szcmd, sizeof(szcmd), "fw_printenv ipaddr | tr -d ipaddr= > /tmp/uboot_ip");	//semgrep	sprintf( szcmd, "fw_printenv ipaddr | tr -d ipaddr= > /tmp/uboot_ip");
	system_cmd( szcmd );

	fp = fopen("/tmp/uboot_ip", "r");
	if (fp == NULL)
		goto __error_1;

	if ((read = getline(&line, &len, fp)) > 0)
	{
		if ( line != NULL )
		{
			snprintf( szcmd, sizeof( szcmd ), "%s", line );
		}
	}

	if(strlen(szcmd) > 0)
	{
		if (pIPAddr != NULL)
		{
			char *saveptr = NULL;
			ptr = strtok_r(szcmd, ".", &saveptr);
			pIPAddr[index++] = atoi(ptr);

			while ((ptr = strtok_r(NULL, ".", &saveptr)) != NULL)
			{
				pIPAddr[index++] = atoi(ptr);
			}
		}
	}

	free(line);
	fclose(fp);

	nReturn = ERR_SUCCESS;

__finally:
	return nReturn;

__error_1:
	fw_dbgf( D_ERR, "Failed to Read IP. \n" );
	goto __finally;
}

int get_Uboot_GatewayIP( unsigned char * pIPAddr )
{
	int nReturn = ERR_FAIL;

	FILE *fp;
	char *line = NULL;
	size_t len = 0;
	ssize_t read;
	char szcmd[ 100 ];
	char *ptr = NULL;
	int index = 0;

	memset( szcmd, 0, sizeof( szcmd ));
	snprintf( szcmd, sizeof(szcmd), "fw_printenv gatewayip | tr -d gatewayip= > /tmp/uboot_gwip");	//semgrep	sprintf( szcmd, "fw_printenv gatewayip | tr -d gatewayip= > /tmp/uboot_gwip");
	system_cmd( szcmd );

	fp = fopen("/tmp/uboot_gwip", "r");
	if (fp == NULL)
		goto __error_1;

	if ((read = getline(&line, &len, fp)) > 0)
	{
		if ( line != NULL )
		{
			snprintf( szcmd, sizeof( szcmd ), "%s", line );
		}
	}

	if(strlen(szcmd) > 0)
	{
		if (pIPAddr != NULL)
		{
			char *saveptr = NULL;
			ptr = strtok_r(szcmd, ".", &saveptr);
			pIPAddr[index++] = atoi(ptr);

			while ((ptr = strtok_r(NULL, ".", &saveptr)) != NULL)
			{
				pIPAddr[index++] = atoi(ptr);
			}
		}
	}

	free(line);
	fclose(fp);

	nReturn = ERR_SUCCESS;

__finally:
	return nReturn;

__error_1:
	fw_dbgf( D_ERR, "Failed to Read IP. \n" );
	goto __finally;
}

int get_Uboot_SubnetIP( unsigned char * pIPAddr )
{
	int nReturn = ERR_FAIL;

	FILE *fp;
	char *line = NULL;
	size_t len = 0;
	ssize_t read;
	char szcmd[ 100 ];
	char *ptr = NULL;
	int index = 0;

	memset( szcmd, 0, sizeof( szcmd ));
	snprintf( szcmd, sizeof(szcmd), "fw_printenv netmask | tr -d netmask= > /tmp/uboot_nmip");	//semgrep	sprintf( szcmd, "fw_printenv netmask | tr -d netmask= > /tmp/uboot_nmip");
	system_cmd( szcmd );

	fp = fopen("/tmp/uboot_nmip", "r");
	if (fp == NULL)
		goto __error_1;

	if ((read = getline(&line, &len, fp)) > 0)
	{
		if ( line != NULL )
		{
			snprintf( szcmd, sizeof( szcmd ), "%s", line );
		}
	}

	if(strlen(szcmd) > 0)
	{
		if (pIPAddr != NULL)
		{
			char *saveptr = NULL;
			ptr = strtok_r(szcmd, ".", &saveptr);
			pIPAddr[index++] = atoi(ptr);

			while ((ptr = strtok_r(NULL, ".", &saveptr)) != NULL)
			{
				pIPAddr[index++] = atoi(ptr);
			}
		}
	}

	free(line);
	fclose(fp);

	nReturn = ERR_SUCCESS;

__finally:
	return nReturn;

__error_1:
	fw_dbgf( D_ERR, "Failed to Read IP. \n" );
	goto __finally;
}

int get_Uboot_MacAddress( unsigned char * pMacAddr )
{
	int nReturn = ERR_FAIL;

	FILE *fp;
	char *line = NULL;
	size_t len = 0;
	ssize_t read;
	char szcmd[ 100 ];
	char *ptr = NULL;
	int index = 0;

	memset( szcmd, 0, sizeof( szcmd ));
	snprintf( szcmd, sizeof(szcmd), "fw_printenv ethaddr | tr -d ethaddr= > /tmp/uboot_mac");	//semgrep	sprintf( szcmd, "fw_printenv ethaddr | tr -d ethaddr= > /tmp/uboot_mac");
	system_cmd( szcmd );

	fp = fopen("/tmp/uboot_mac", "r");
	if (fp == NULL)
		goto __error_1;

	if ((read = getline(&line, &len, fp)) > 0)
	{
		if ( line != NULL )
		{
			snprintf( szcmd, sizeof( szcmd ), "%s", line );
		}
	}

	if(strlen(szcmd) > 0)
	{
		if (pMacAddr != NULL)
		{
			char *saveptr = NULL;
			ptr = strtok_r(szcmd, ":", &saveptr);
			pMacAddr[index++] = strtol(ptr, NULL, 16);

			while ((ptr = strtok_r(NULL, ":", &saveptr)) != NULL)
			{
				pMacAddr[index++] = strtol(ptr, NULL, 16);
			}
		}
	}

	free(line);
	fclose(fp);

	nReturn = ERR_SUCCESS;

__finally:
	return nReturn;

__error_1:
	fw_dbgf( D_ERR, "Failed to Read MacAddress. \n" );
	goto __finally;
}

int get_Uboot_USBMacAddress( unsigned char * pMacAddr )
{
	int nReturn = ERR_FAIL;

	FILE *fp;
	char *line = NULL;
	size_t len = 0;
	ssize_t read;
	char szcmd[ 100 ];
	char *ptr = NULL;
	int index = 0;

	memset( szcmd, 0, sizeof( szcmd ));
	snprintf( szcmd, sizeof(szcmd), "fw_printenv usbethaddr | tr -d usbethaddr= > /tmp/uboot_usbmac");	//semgrep	sprintf( szcmd, "fw_printenv usbethaddr | tr -d usbethaddr= > /tmp/uboot_usbmac");
	system_cmd( szcmd );

	fp = fopen("/tmp/uboot_usbmac", "r");
	if (fp == NULL)
		goto __error_1;

	if ((read = getline(&line, &len, fp)) > 0)
	{
		if ( line != NULL )
		{
			snprintf( szcmd, sizeof( szcmd ), "%s", line );
		}
	}

	if(strlen(szcmd) > 0)
	{
		if (pMacAddr != NULL)
		{
			char *saveptr = NULL;
			ptr = strtok_r(szcmd, ":", &saveptr);
			pMacAddr[index++] = strtol(ptr, NULL, 16);

			while ((ptr = strtok_r(NULL, ":", &saveptr)) != NULL)
			{
				pMacAddr[index++] = strtol(ptr, NULL, 16);
			}
		}
	}

	free(line);
	fclose(fp);

	nReturn = ERR_SUCCESS;

__finally:
	return nReturn;

__error_1:
	fw_dbgf( D_ERR, "Failed to Read USB MacAddress. \n" );
	goto __finally;
}

int set_DHCPServer_net (int group_id_current, int enable)
{
	int nReturn = ERR_FAIL;

	char cmd[ 150 ];

	memset( cmd, 0, sizeof( cmd ));

	if ( 0 > group_id_current)
		goto __error_1;

	snprintf(cmd, sizeof(cmd), "/etc/init.d/S80dhcp-server %s %c", (enable == 0) ? "start" : "stop", group_id_current+65 );	//semgrep	sprintf(cmd , "/etc/init.d/S80dhcp-server %s %c", (enable == 0) ? "start" : "stop", group_id_current+65 );

	nReturn = system_cmd( cmd );

	sys_sleep( 100 );

__finally:

	return nReturn;

__error_1:
	fw_dbgf( D_ERR, "Parameter is NULL. \n" );
	goto __finally;

}

int changeIP( char * pAddr, char * pNetmask )
{
	int nReturn = ERR_FAIL;

	char cmd[ 150 ];

	memset( cmd, 0, sizeof( cmd ));

	if ( NULL == pAddr || NULL == pNetmask )
		goto __error_1;

	snprintf(cmd, sizeof(cmd), "ifconfig %s %s netmask %s", IF_NAME, pAddr, pNetmask );	//semgrep	sprintf(cmd , "ifconfig %s %s netmask %s", IF_NAME, pAddr, pNetmask );

	nReturn = system_cmd( cmd );

	memset( cmd, 0, sizeof( cmd ));
	snprintf(cmd, sizeof(cmd), "fw_setenv ipaddr %s", pAddr );	//semgrep	sprintf(cmd , "fw_setenv ipaddr %s", pAddr );
	nReturn = system_cmd( cmd );
	sys_sleep( 100 );

	memset( cmd, 0, sizeof( cmd ));
	snprintf(cmd, sizeof(cmd), "fw_setenv netmask %s", pNetmask );	//semgrep	sprintf(cmd , "fw_setenv netmask %s", pNetmask );
	nReturn = system_cmd( cmd );

__finally:

	return nReturn;

__error_1:
	fw_dbgf( D_ERR, "Parameter is NULL. \n" );
	goto __finally;

}

int changeGW( char * pGWAddr, char * pNetmask )
{
	int nReturn = ERR_FAIL;

	char cmd[ 150 ];

	memset( cmd, 0, sizeof( cmd ));

	if ( NULL == pGWAddr )
		goto __error_1;
	snprintf(cmd, sizeof(cmd), "route del default 2> /dev/null" );	//semgrep	sprintf(cmd , "route del default 2> /dev/null" );
	nReturn = system_cmd( cmd );

	snprintf(cmd, sizeof(cmd), "route add default gw %s dev %s", pGWAddr, IF_NAME);	//semgrep	sprintf(cmd , "route add default gw %s dev %s", pGWAddr, IF_NAME);
	nReturn = system_cmd( cmd );

	memset( cmd, 0, sizeof( cmd ));
	snprintf(cmd, sizeof(cmd), "fw_setenv gatewayip %s", pGWAddr );	//semgrep	sprintf(cmd , "fw_setenv gatewayip %s", pGWAddr );
	nReturn = system_cmd( cmd );

__finally:

	return nReturn;

__error_1:
	fw_dbgf( D_ERR, "Parameter is NULL. \n" );
	goto __finally;

}

int changeMAC( char * pMAC, int is_updown )
{
	int nReturn = ERR_FAIL;

	char CunnrentMAC[13];
	char cmd[ 100 ];

	if ( NULL == pMAC || 12 > strlen( pMAC ) )
		goto __error_1;

	if ( ERR_FAIL == ( nReturn = getMACAddress( IF_NAME, CunnrentMAC ) ) )
		goto __error_2;

	toupper_str( CunnrentMAC );
	toupper_str( pMAC        );

	memset( cmd, 0, sizeof( cmd ));

	if ( NULL != pMAC )
	{
		if( 0 != strcmp( CunnrentMAC, pMAC ) )
		{
			if ( is_updown )
				net_ifconfig( IF_NAME, INTERFACE_DOWN );

			snprintf( cmd, sizeof(cmd), "ifconfig %s hw ether %s", IF_NAME, pMAC );	//semgrep	sprintf( cmd, "ifconfig %s hw ether %s", IF_NAME, pMAC );

			nReturn = system_cmd( cmd );

			if ( is_updown )
				net_ifconfig( IF_NAME, INTERFACE_UP );

			memset( cmd, 0, sizeof( cmd ));

			snprintf( cmd, sizeof(cmd), "fw_setenv ethaddr %c%c:%c%c:%c%c:%c%c:%c%c:%c%c",
	                         ( (int)pMAC[0 ]) & 0xFF, ((int)pMAC[1 ] ) & 0xFF,
	                         ( (int)pMAC[2 ]) & 0xFF, ((int)pMAC[3 ] ) & 0xFF,
	                         ( (int)pMAC[4 ]) & 0xFF, ((int)pMAC[5 ] ) & 0xFF,
	                         ( (int)pMAC[6 ]) & 0xFF, ((int)pMAC[7 ] ) & 0xFF,
	                         ( (int)pMAC[8 ]) & 0xFF, ((int)pMAC[9 ] ) & 0xFF,
	                         ( (int)pMAC[10]) & 0xFF, ((int)pMAC[11] ) & 0xFF );	//semgrep	sprintf( cmd, "fw_setenv ethaddr %c%c:%c%c:%c%c:%c%c:%c%c:%c%c", ... );
			nReturn = system_cmd( cmd );
		}
	}

__finally:

	return nReturn;

__error_2:
	fw_dbgf( D_ERR, "Failed to get current MAC. \n" );
	goto __finally;
__error_1:
	fw_dbgf( D_ERR, "Parameter is NULL or length error. \n" );
	goto __finally;
}

int changeUSBEtherIP( char * pAddr, char * pNetmask )
{
	int nReturn = ERR_FAIL;
	char cmd[ 150 ];
	memset( cmd, 0, sizeof( cmd ));

	if ( NULL == pAddr || NULL == pNetmask )
		goto __error_1;

	snprintf(cmd, sizeof(cmd), "ifconfig %s %s netmask %s", USB_IF_NAME, pAddr, pNetmask );	//semgrep	sprintf(cmd , "ifconfig %s %s netmask %s", USB_IF_NAME, pAddr, pNetmask );
	nReturn = system_cmd( cmd );

	sys_sleep( 100 );

__finally:

	return nReturn;

__error_1:
	fw_dbgf( D_ERR, "Parameter is NULL. \n" );
	goto __finally;

}

int changeUSBEtherGW( char * pGWAddr )
{
	int nReturn = ERR_FAIL;
	char cmd[ 150 ];
	memset( cmd, 0, sizeof( cmd ));

	if ( NULL == pGWAddr )
		goto __error_1;

	snprintf(cmd, sizeof(cmd), "route del default dev %s 2> /dev/null", USB_IF_NAME );	//semgrep	sprintf(cmd , "route del default dev %s 2> /dev/null", USB_IF_NAME );
	nReturn = system_cmd( cmd );

	sys_sleep( 1000 );

	snprintf(cmd, sizeof(cmd), "route add default gw %s dev %s", pGWAddr, USB_IF_NAME );	//semgrep	sprintf(cmd , "route add default gw %s dev %s", pGWAddr, USB_IF_NAME );
	nReturn = system_cmd( cmd );

	sys_sleep( 100 );

__finally:
	return nReturn;

__error_1:
	fw_dbgf( D_ERR, "Parameter is NULL. \n" );
	goto __finally;
}


int changeUSBEtherMAC( char * pMAC, int is_updown )
{
	int nReturn = ERR_FAIL;

	char CunnrentMAC[13];
	char cmd[ 100 ];

	if ( NULL == pMAC || 12 > strlen( pMAC ) )
		goto __error_1;

	if ( ERR_FAIL == ( nReturn = getMACAddress( USB_IF_NAME, CunnrentMAC ) ) )
		goto __error_2;

	toupper_str( CunnrentMAC );
	toupper_str( pMAC        );

	memset( cmd, 0, sizeof( cmd ));

	if ( NULL != pMAC )
	{
		if( 0 != strcmp( CunnrentMAC, pMAC ) )
		{
			if ( is_updown )
				net_ifconfig( USB_IF_NAME, INTERFACE_DOWN );

			snprintf( cmd, sizeof(cmd), "ifconfig %s hw ether %s", USB_IF_NAME, pMAC );	//semgrep	sprintf( cmd, "ifconfig %s hw ether %s", USB_IF_NAME, pMAC );
			nReturn = system_cmd( cmd );
			if ( is_updown )
				net_ifconfig( USB_IF_NAME, INTERFACE_UP );

			/* save to Uboot Environment variable */
			memset( cmd, 0, sizeof( cmd ));
			snprintf( cmd, sizeof(cmd), "fw_setenv usbethaddr %c%c:%c%c:%c%c:%c%c:%c%c:%c%c",
	                         ( (int)pMAC[0 ]) & 0xFF, ((int)pMAC[1 ] ) & 0xFF,
	                         ( (int)pMAC[2 ]) & 0xFF, ((int)pMAC[3 ] ) & 0xFF,
	                         ( (int)pMAC[4 ]) & 0xFF, ((int)pMAC[5 ] ) & 0xFF,
	                         ( (int)pMAC[6 ]) & 0xFF, ((int)pMAC[7 ] ) & 0xFF,
	                         ( (int)pMAC[8 ]) & 0xFF, ((int)pMAC[9 ] ) & 0xFF,
	                         ( (int)pMAC[10]) & 0xFF, ((int)pMAC[11] ) & 0xFF );	//semgrep	sprintf( cmd, "fw_setenv usbethaddr %c%c:%c%c:%c%c:%c%c:%c%c:%c%c", ... );
			nReturn = system_cmd( cmd );
		}
	}

__finally:

	return nReturn;

__error_2:
	fw_dbgf( D_ERR, "Failed to get current MAC. \n" );
	goto __finally;
__error_1:
	fw_dbgf( D_ERR, "Parameter is NULL or length error. \n" );
	goto __finally;
}

int changeUSBEtherIPv6( char * pAddr, char * prefixlength )
{
	int nReturn = ERR_FAIL;

	char cmd[ 150 ];

	memset( cmd, 0, sizeof( cmd ));

	if ( NULL == pAddr || NULL == prefixlength )
		goto __error_1;

	snprintf(cmd, sizeof(cmd), "ip -6 addr flush dev %s", USB_IF_NAME);	//semgrep	sprintf(cmd , "ip -6 addr flush dev %s", USB_IF_NAME);
	nReturn = system_cmd( cmd );

	snprintf(cmd, sizeof(cmd), "ifconfig %s add %s/%s", USB_IF_NAME, pAddr, prefixlength );	//semgrep	sprintf(cmd , "ifconfig %s add %s/%s", USB_IF_NAME, pAddr, prefixlength );
	nReturn = system_cmd( cmd );

	sys_sleep( 100 );

__finally:

	return nReturn;

__error_1:
	fw_dbgf( D_ERR, "Parameter is NULL. \n" );
	goto __finally;

}

int changeUSBEtherGWv6( char * pGWAddr, char * prefixlength )
{
	int nReturn = ERR_FAIL;

	char cmd[ 150 ];

	memset( cmd, 0, sizeof( cmd ));

	if ( NULL == pGWAddr )
		goto __error_1;

	snprintf(cmd, sizeof(cmd), "route -A inet6 del %s/%s dev %s", pGWAddr, prefixlength, USB_IF_NAME);	//semgrep	sprintf(cmd , "route -A inet6 del %s/%s dev %s", pGWAddr, prefixlength, USB_IF_NAME);

	snprintf(cmd, sizeof(cmd), "route -A inet6 add %s/%s dev %s", pGWAddr, prefixlength, USB_IF_NAME);	//semgrep	sprintf(cmd , "route -A inet6 add %s/%s dev %s", pGWAddr, prefixlength, USB_IF_NAME);
	nReturn = system_cmd( cmd );

	sys_sleep( 100 );

__finally:

	return nReturn;

__error_1:
	fw_dbgf( D_ERR, "Parameter is NULL. \n" );
	goto __finally;

}

int check_arp( char * ip_addr )
{
	int nReturn = ERR_FAIL;

	char output[ 200 ];
	char cmdstr[ 500 ];
	int  len = 0;
	pid_t cmd_pid = -1;

	FILE * pcmd = NULL;

	memset( output, '\0', sizeof( output ) );
	memset( cmdstr, '\0', sizeof( cmdstr ) );

	if ( NULL != ip_addr )
	{
		/* -f : quit on first reply */
		snprintf( cmdstr, sizeof(cmdstr), "arping -f -w 1 -c 1 %s | grep 'Received 1' ", ip_addr );	//semgrep	sprintf( cmdstr, "arping -f -w 1 -c 1 %s | grep 'Received 1' ", ip_addr );

		pcmd = sys_cmd_pipe_open( cmdstr, &cmd_pid );	//semgrep	pcmd = popen( cmdstr, "r" );

		if( NULL != pcmd )
		{
			while(NULL != fgets( output, sizeof( output ), pcmd ) )
			{
				len = strlen( output );
				printf("output[%s]\n", output);

				if ( len >= 200 )
					output[ 199 ] = 0x00;
				else
					output[ len ] = 0x00;

				output[ len -1 ] = 0x00;

				if ( len > 10 )
				{
					nReturn = ERR_SUCCESS;
				}
			}
		}
		else
			goto __error_1;
	}
	else
		goto __error_2;

__finally:

	if ( NULL != pcmd ) sys_cmd_pipe_close( pcmd, cmd_pid );	//semgrep	if ( NULL != pcmd ) pclose( pcmd );

	return nReturn;

__error_2:
	fw_dbgf( D_ERR, "Parameter error. \n" );
__error_1:
	fw_dbgf( D_ERR, "Not Open ARP Result \n" );
	goto __finally;
}

/* Define a struct for ARP header */
typedef struct _ARP_HEADER {
	INT16U htype        ;
	INT16U ptype        ;
	INT8U  hlen         ;
	INT8U  plen         ;
	INT16U opcode       ;
	INT8U  sender_mac[6];
	INT8U  sender_ip [4];
	INT8U  target_mac[6];
	INT8U  target_ip [4];
} ARP_HEADER;

/* Define some constants. */
#define ETH_HDRLEN    14 /* Ethernet header length      */
#define IP4_HDRLEN    20 /* IPv4 header length          */
#define ARP_HDRLEN    28 /* ARP header length           */
#define ARPOP_REQUEST 1  /* Taken from <linux/if_arp.h> */

int send_garp( INT8U * pAddr,
			   INT8U * pMAC ,
			   char  * pIF  )
{
	int nReturn = ERR_FAIL;

	int sock_FD = -1;
	ARP_HEADER arp_header;
	struct sockaddr_ll dev;

	int nFrameLength = 0;

	INT8U dst_MAC[6];
	INT8U Ethernet_Frame[IP_MAXPACKET];

	/* ---------------------------------------------------------------------- */
	/* Device Info                                                            */
	/* ---------------------------------------------------------------------- */
	/* Fill out sockaddr_ll. */
	dev.sll_family = AF_PACKET;
	memcpy( dev.sll_addr, pMAC, 6 * sizeof(INT8U) );
	dev.sll_halen = htons(6);

	/* Find interface index from interface name and store index in
	 * struct sockaddr_ll device, which will be used as an argument of sendto().
	 */
	if ( 0 == ( dev.sll_ifindex = if_nametoindex ( pIF ) ) )
		goto __error_1;

	/* ---------------------------------------------------------------------- */
	/* ARP header                                                             */
	/* ---------------------------------------------------------------------- */
	/* Set destination MAC address: broadcast address */
	memset( dst_MAC, 0xFF, 6 * sizeof(INT8U) );

	/* Source IP address == Destination IP address */
	memcpy( &arp_header.sender_ip, pAddr, 4 * sizeof(INT8U) );
	memcpy( &arp_header.target_ip, pAddr, 4 * sizeof(INT8U) );

	/* Hardware type (16 bits): 1 for ethernet */
	arp_header.htype = htons( 1 );

	/* Protocol type (16 bits): 2048 for IP */
	arp_header.ptype = htons( ETH_P_IP );

	/* Hardware address length (8 bits): 6 bytes for MAC address */
	arp_header.hlen = 6;

	/* Protocol address length (8 bits): 4 bytes for IPv4 address */
	arp_header.plen = 4;

	/* OpCode: 1 for ARP request */
	arp_header.opcode = htons( ARPOP_REQUEST );

	/* Sender hardware address (48 bits): MAC address */
	memcpy( &arp_header.sender_mac, pMAC, 6 * sizeof(INT8U) );

	/* Target hardware address (48 bits): zero */
	memset( &arp_header.target_mac, 0, 6 * sizeof(INT8U) );

	/* ---------------------------------------------------------------------- */
	/* Fill out ethernet frame header.                                        */
	/* ---------------------------------------------------------------------- */
	/* Ethernet frame length = ethernet header (MAC + MAC + ethernet type) +
	 *                         ethernet data   (ARP header               )
	 */
	nFrameLength = 6 + 6 + 2 + ARP_HDRLEN;

	/* Destination and Source MAC addresses */
	memcpy( Ethernet_Frame    , dst_MAC, 6 * sizeof(INT8U) );
	memcpy( Ethernet_Frame + 6, pMAC   , 6 * sizeof(INT8U) );

	/* Next is ethernet type code (ETH_P_ARP for ARP).
	 * http://www.iana.org/assignments/ethernet-numbers
	 */
	Ethernet_Frame[12] = ETH_P_ARP / 256;
	Ethernet_Frame[13] = ETH_P_ARP % 256;

	/*
	   Next is ethernet frame data (ARP header).
	 */
	/* ARP header */
	memcpy( Ethernet_Frame + ETH_HDRLEN,
			&arp_header                ,
			ARP_HDRLEN * sizeof(INT8U) );

	/* ---------------------------------------------------------------------- */
	/* Send Ethernet Frame.                                                   */
	/* ---------------------------------------------------------------------- */
	/* Submit request for a raw socket descriptor. */
	if ( 0 > ( sock_FD = socket( PF_PACKET, SOCK_RAW, htons( ETH_P_ALL ) ) ) )
		goto __error_2;

	/* Send ethernet frame to socket. */
	if ( 0 >= sendto( sock_FD                ,
					  Ethernet_Frame         ,
					  nFrameLength           ,
					  0                      ,
					  (struct sockaddr *)&dev,
					  sizeof(dev)            ) )
		goto __error_3;

	/* Close socket descriptor. */
	close( sock_FD );

	nReturn = ERR_SUCCESS;

__finally:

	return nReturn;

__error_3:
	fw_dbgf( D_ERR, "sendto() failed. \n" );
	close( sock_FD );
	goto __finally;
__error_2:
	fw_dbgf( D_ERR, "socket() failed. \n" );
	goto __finally;
__error_1:
	fw_dbgf( D_ERR, "if_nametoindex() failed to obtain interface index \n" );
	goto __finally;
}

int convert_IP( unsigned int internet_addr, char * pIPAddr )
{
	struct sockaddr_in addr;

	if ( NULL == pIPAddr ) return ERR_FAIL;

	addr.sin_addr.s_addr = internet_addr;

	snprintf( pIPAddr, 16, "%s", inet_ntoa( addr.sin_addr ) );

	return ERR_SUCCESS;
}

int add_IPTables(ST_PortFwd_Info *info, INT8U *system_addr)
{
    int nReturn = ERR_FAIL;
	char *ptr=NULL;
	char cmd[ 150 ];
	unsigned short inet_port = (unsigned short)((info->inet_port[0] << 8) | info->inet_port[1]);
	unsigned short local_port = (unsigned short)((info->local_port[0] << 8) | info->local_port[1]);

	memset( cmd, 0, sizeof( cmd ));

	if ( NULL == info )
		goto __error_1;

	if(info->protocol == P_TCPnUDP)
	{
		/* DNAT */
		snprintf(cmd, sizeof(cmd), "iptables -t nat -A PREROUTING "
					  "-p tcp -d %d.%d.%d.%d --dport %d "
					  "-j DNAT --to %d.%d.%d.%d:%d" ,
                      system_addr[0]     ,
                      system_addr[1]     ,
                      system_addr[2]     ,
                      system_addr[3]     ,
                      inet_port          ,
                      info->local_addr[0],
                      info->local_addr[1],
                      info->local_addr[2],
                      info->local_addr[3],
                      local_port         );	//semgrep	sprintf(cmd , "iptables -t nat -A PREROUTING ...");
		fw_dbgf(D_INFO, VT_CYAN "%s\n" VT_END, cmd);
		nReturn = system_cmd( cmd );

		/* SNAT */
		memset( cmd, 0, sizeof( cmd ));
		snprintf(cmd, sizeof(cmd), "iptables -t nat -A POSTROUTING "
					  "-p tcp -s %d.%d.%d.%d --sport %d "
					  "-j SNAT --to %d.%d.%d.%d:%d" ,
                      info->local_addr[0],
                      info->local_addr[1],
                      info->local_addr[2],
                      info->local_addr[3],
                      local_port         ,
                      system_addr[0]     ,
                      system_addr[1]     ,
                      system_addr[2]     ,
                      system_addr[3]     ,
                      inet_port          );	//semgrep	sprintf(cmd , "iptables -t nat -A POSTROUTING ...");
		fw_dbgf(D_INFO, VT_CYAN "%s\n" VT_END, cmd);
		nReturn = system_cmd( cmd );

		/* DNAT */
		memset( cmd, 0, sizeof( cmd ));
		snprintf(cmd, sizeof(cmd), "iptables -t nat -A PREROUTING "
					  "-p udp -d %d.%d.%d.%d --dport %d "
					  "-j DNAT --to %d.%d.%d.%d:%d" ,
                      system_addr[0]     ,
                      system_addr[1]     ,
                      system_addr[2]     ,
                      system_addr[3]     ,
                      inet_port          ,
                      info->local_addr[0],
                      info->local_addr[1],
                      info->local_addr[2],
                      info->local_addr[3],
                      local_port         );	//semgrep	sprintf(cmd , "iptables -t nat -A PREROUTING ...");
		fw_dbgf(D_INFO, VT_CYAN "%s\n" VT_END, cmd);
		nReturn = system_cmd( cmd );

		/* SNAT */
		memset( cmd, 0, sizeof( cmd ));
		snprintf(cmd, sizeof(cmd), "iptables -t nat -A POSTROUTING "
					  "-p udp -s %d.%d.%d.%d --sport %d "
					  "-j SNAT --to %d.%d.%d.%d:%d" ,
                      info->local_addr[0],
                      info->local_addr[1],
                      info->local_addr[2],
                      info->local_addr[3],
                      local_port         ,
                      system_addr[0]     ,
                      system_addr[1]     ,
                      system_addr[2]     ,
                      system_addr[3]     ,
                      inet_port          );	//semgrep	sprintf(cmd , "iptables -t nat -A POSTROUTING ...");
		fw_dbgf(D_INFO, VT_CYAN "%s\n" VT_END, cmd);
		nReturn = system_cmd( cmd );

	}
	else
	{
		if(info->protocol == P_TCP)
			ptr = "tcp";
		else if(info->protocol == P_UDP)
			ptr = "udp";

		/* DNAT */
		snprintf(cmd, sizeof(cmd), "iptables -t nat -A PREROUTING "
					  "-p %s -d %d.%d.%d.%d --dport %d "
					  "-j DNAT --to %d.%d.%d.%d:%d" ,
					  ptr                ,
	                  system_addr[0]     ,
	                  system_addr[1]     ,
	                  system_addr[2]     ,
	                  system_addr[3]     ,
	                  inet_port          ,
	                  info->local_addr[0],
	                  info->local_addr[1],
	                  info->local_addr[2],
	                  info->local_addr[3],
	                  local_port         );	//semgrep	sprintf(cmd , "iptables -t nat -A PREROUTING ...");
		fw_dbgf(D_INFO, VT_CYAN "%s\n" VT_END, cmd);
		nReturn = system_cmd( cmd );

		/* SNAT */
		memset( cmd, 0, sizeof( cmd ));
		snprintf(cmd, sizeof(cmd), "iptables -t nat -A POSTROUTING "
					  "-p %s -s %d.%d.%d.%d --sport %d "
					  "-j SNAT --to %d.%d.%d.%d:%d" ,
					  ptr,
	                  info->local_addr[0],
	                  info->local_addr[1],
	                  info->local_addr[2],
	                  info->local_addr[3],
	                  local_port         ,
	                  system_addr[0]     ,
	                  system_addr[1]     ,
	                  system_addr[2]     ,
	                  system_addr[3]     ,
	                  inet_port          );	//semgrep	sprintf(cmd , "iptables -t nat -A POSTROUTING ...");
		fw_dbgf(D_INFO, VT_CYAN "%s\n" VT_END, cmd);
		nReturn = system_cmd( cmd );
	}

	sys_sleep( 10 );
__finally:

	return nReturn;

__error_1:
	fw_dbgf( D_ERR, "Parameter is NULL. \n" );
	goto __finally;

}

int add_PortFwd_Masquerade( void )
{
	int nReturn = ERR_FAIL;
	char cmd[ 150 ];

	snprintf(cmd, sizeof(cmd), "iptables -t nat -A POSTROUTING -o eth0 -j MASQUERADE");	//semgrep	sprintf(cmd , "iptables -t nat -A POSTROUTING -o eth0 -j MASQUERADE");
	fw_dbgf(D_INFO, VT_CYAN "%s\n" VT_END, cmd);
			nReturn = system_cmd( cmd );

	return nReturn;
}

int flush_IPTables(void)
{
    int nReturn = ERR_FAIL;
	char cmd[ 150 ];

	memset( cmd, 0, sizeof( cmd ));
	snprintf(cmd, sizeof(cmd), "iptables -F");	//semgrep	sprintf(cmd , "iptables -F");
	fw_dbgf(D_INFO, VT_CYAN "%s\n" VT_END, cmd);
	nReturn = system_cmd( cmd );

	memset( cmd, 0, sizeof( cmd ));
	snprintf(cmd, sizeof(cmd), "iptables -t nat -F");	//semgrep	sprintf(cmd , "iptables -t nat -F");
	fw_dbgf(D_INFO, VT_CYAN "%s\n" VT_END, cmd);
	nReturn = system_cmd( cmd );

	sys_sleep( 10 );

	return nReturn;
}

/* -------------------------------------------------------------------------- */
/* File IO                                                                    */
/* -------------------------------------------------------------------------- */
int is_exist_file( char * pFile )
{
	int nReturn = ERR_FAIL;

	FILE * ptrfp = NULL;

	if ( NULL == pFile )
		return nReturn;

	if( NULL == ( ptrfp = fopen( pFile ,  "r" ) ) )
		return nReturn;

	fclose( ptrfp );

	nReturn = ERR_SUCCESS;

	return nReturn;
}

static int command_processing( char * cmdstr )
{
	int nReturn = ERR_FAIL;

	char output[256];
	pid_t cmd_pid = -1;

	FILE * pfp = NULL;

	memset( output, '\0', sizeof( output ) );

	/* Execute the command */
	pfp = sys_cmd_pipe_open( cmdstr, &cmd_pid );	//semgrep	pfp = popen( cmdstr, "r" );

	if ( NULL == pfp ) return nReturn;

	/* Receive response	output message */
	while ( NULL != fgets( output, sizeof( output ), pfp ) )
	{
		fw_dbg( D_INFO, VT_RED "%s" VT_END, output );

		nReturn = ERR_FAIL;
	}

	sys_cmd_pipe_close( pfp, cmd_pid );	//semgrep	pclose( pfp );

	return nReturn;
}

int sys_mkdir( char * path, mode_t mode )
{
	int nReturn = ERR_FAIL;

	char cmdstr[256];

	memset( cmdstr, '\0', sizeof( cmdstr ) );

	/* Creating a command */
	snprintf( cmdstr, sizeof(cmdstr), "%s -p -m%d %s", "mkdir", mode, path);

	nReturn = command_processing( cmdstr );

	return nReturn;
}

int sys_rm( char * path, char * file, int is_internal_files )
{
	int nReturn = ERR_FAIL;

	char cmdstr[256];

	memset( cmdstr, '\0', sizeof( cmdstr ) );

	/* Creating a command */
	if ( NULL != file )
		snprintf( cmdstr, sizeof(cmdstr), "%s -f %s/%s", "rm", path, file);
	else
		if ( 0 == is_internal_files )
			snprintf( cmdstr, sizeof(cmdstr), "%s -rf %s", "rm", path);
		else
			snprintf( cmdstr, sizeof(cmdstr), "%s -rf %s/*", "rm", path);

	nReturn = command_processing( cmdstr );

	return nReturn;
}

int sys_mv( char * dst_path, char * src_path, char * file, int is_internal_files )
{
	int nReturn = ERR_FAIL;

	char cmdstr[256];

	memset( cmdstr, '\0', sizeof( cmdstr ) );

	/* Creating a command */
	if ( NULL != file )
		snprintf( cmdstr, sizeof(cmdstr), "%s -f %s/%s %s",
					                      "mv", src_path, file, dst_path);
	else
		if ( 0 == is_internal_files )
			snprintf( cmdstr, sizeof(cmdstr), "%s -f %s %s",
						                      "mv", src_path, dst_path);
		else
			snprintf( cmdstr, sizeof(cmdstr), "%s -f %s/* %s",
						                      "mv", src_path, dst_path);

	nReturn = command_processing( cmdstr );

	return nReturn;
}


int sys_cp( char * dst_path, char * src_path, char * file, int is_internal_files )
{
	int nReturn = ERR_FAIL;

	char cmdstr[256];

	memset( cmdstr, '\0', sizeof( cmdstr ) );

	/* Creating a command */
	if ( NULL != file )
		snprintf( cmdstr, sizeof(cmdstr), "%s -f %s/%s %s",
					                      "cp", src_path, file, dst_path);
	else
		if ( 0 == is_internal_files )
			snprintf( cmdstr, sizeof(cmdstr), "%s -rf %s %s",
						                      "cp", src_path, dst_path);
		else
			snprintf( cmdstr, sizeof(cmdstr), "%s -rf %s/* %s",
						                      "cp", src_path, dst_path);

	nReturn = command_processing( cmdstr );

	return nReturn;
}

int sys_unzip( char * dst_path, char * src_path, char * filename )
{
	char output[256];
	char cmdstr[256];
	pid_t cmd_pid = -1;

	FILE * pfp = NULL;

	int nReturn = ERR_SUCCESS;

	memset( cmdstr, '\0', sizeof( cmdstr ) );
	memset( output, '\0', sizeof( output ) );

	/* Creating a command */
	snprintf( cmdstr, sizeof(cmdstr), "%s -od %s %s/%s 2>&1",
				                      "unzip", dst_path, src_path, filename );

	fw_dbg( D_INFO, VT_GREEN "=== Unzip start ====\n" VT_END );

	/* Execute the command */
	pfp = sys_cmd_pipe_open( cmdstr, &cmd_pid );	//semgrep	pfp = popen( cmdstr, "r" );

	if ( NULL == pfp ) nReturn = ERR_FAIL;
	else
	{
		/* Receive response	output message */
		while ( NULL != fgets( output, sizeof( output ), pfp ) )
		{
			fw_dbg( D_INFO, VT_RED "%s" VT_END, output );

			/* Check */
			if ( NULL != strstr( output, "can't open" ) )
			{
				nReturn = ERR_NOT_FOUND_FILE;
				break;
			}
			else if ( NULL != strstr( output, "crc error" ) )
			{
				nReturn = ERR_FAIL_CRC;
				break;
			}
			else if ( NULL != strstr( output, "can't find file table" ) )
			{
				nReturn = ERR_FAIL;
				break;
			}
			else if ( NULL != strstr( output, "inflate error" ) )
			{
				nReturn = ERR_INCOMPLETE;
				break;
			}
			else if ( NULL != strstr( output, "invalid zip magic" ) )
			{
				nReturn = ERR_INVALID_TYPE;
				break;
			}
			else if ( NULL != strstr( output, "bad length" ) )
			{
				nReturn = ERR_INCOMPLETE;
				break;
			}
			else if ( NULL != strstr( output, "unsupported method" ) )
			{
				nReturn = ERR_INCOMPLETE;
				break;
			}
			else if ( NULL != strstr( output, "exists but is not directory" ) )
			{
				nReturn = ERR_INCOMPLETE;
				break;
			}
			else if ( NULL != strstr( output, "can't stat" ) )
			{
				nReturn = ERR_INCOMPLETE;
				break;
			}
			else if ( NULL != strstr( output, "can't read input" ) )
			{
				nReturn = ERR_INCOMPLETE;
				break;
			}
			else if ( NULL != strstr( output, "exists but is not regular file" ) )
			{
				nReturn = ERR_INCOMPLETE;
				break;
			}
			else if ( NULL != strstr( output, "short read" ) )
			{
				nReturn = ERR_INCOMPLETE;
				break;
			}
			else if ( NULL != strstr( output, "zip flags 1 and 8 are not supported" ) )
			{
				nReturn = ERR_NOT_SERVICE;
				break;
			}
			else if ( NULL != strstr( output, "zip flag 1 (encryption) is not supported" ) )
			{
				nReturn = ERR_NOT_SERVICE;
				break;
			}
		}

		sys_cmd_pipe_close( pfp, cmd_pid );	//semgrep	pclose( pfp );
	}

	fw_dbg( D_INFO, VT_GREEN "=== Unzip end ====\n" VT_END );

	return nReturn;
}

int is_empty_dir (char *dir_base, char *dir_name)
{
	int n = 0, ret = 1; /* ret == 1 is empty. */
	struct dirent *d = NULL;
	DIR *dir = NULL;
	char strDirName[PATH_NAME_SIZE_MAX] = {0,};

	if (dir_base != NULL)
		snprintf(strDirName, sizeof(strDirName), "%s%s", dir_base, dir_name);	//semgrep	sprintf(strDirName, "%s%s", dir_base, dir_name);
	else
		snprintf(strDirName, sizeof(strDirName), "%s", dir_name);	//semgrep	sprintf(strDirName, "%s", dir_name);

	dir = opendir(strDirName);
	fw_dbgf(D_INFO, VT_CYAN "[EMPTY DIR CHECK] %s\n" VT_END, strDirName);

	/* Not a directory or doesn't exist */
	if (dir == NULL)
		ret = -1;
	else
	{
		while ((d = readdir(dir)) != NULL)
		{
			if (++n > 2)
			{
				ret = 0;
				break;
			}
		}

		closedir(dir);
	}

	return ret;
}

int get_file_size (int fd)
{
	int ret = 0;
	ret = lseek(fd, 0, SEEK_END);
	lseek(fd, 0, SEEK_SET);

	return ret;
}

int get_file_size_byte(char *filename)
{
	FILE *fp= NULL;
	long length=0;

	if(filename == NULL)
		return 0;

	fp=fopen(filename,"rb");

	if(fp==NULL) {
		fputs("file not found!\n", stdout);	//semgrep	printf("file not found!\n");
	}
	else {
		fseek(fp,0L,SEEK_END);
		length=ftell(fp);
/*
		printf("the file's length is %1ldB\n",length);
*/
		fclose(fp);
	}
	return length;
}

int sys_filefind(char *dst_path, char *retfileName)
{
	int nReturn = ERR_NOT_FOUND_FILE;

	char cmdstr[256] = {0,};
	char output[256] = {0,};
	pid_t cmd_pid = -1;

	FILE * pfp = NULL;

	memset( cmdstr, '\0', sizeof( cmdstr ) );
	memset( output, '\0', sizeof( output ) );

	fw_dbg( D_INFO, VT_GREEN "=== File find start ====\n" VT_END );

	snprintf( cmdstr, sizeof(cmdstr), "ls %s", dst_path);

	fw_dbg( D_INFO, VT_BLUE "%s" VT_END, cmdstr );

	pfp = sys_cmd_pipe_open( cmdstr, &cmd_pid );	//semgrep	pfp = popen( cmdstr, "r" );

	if ( NULL == pfp ) return ERR_FAIL;

	/* Receive response	output message */
	while ( NULL != fgets( output, sizeof( output ), pfp ) )
	{
		fw_dbg( D_INFO, VT_GREEN "%s" VT_END, output );

		/* Check */
		if ( NULL != output)
		{
			memcpy(retfileName, output, 14); /* 14 : Filename Length, ammp */
			fw_dbg( D_INFO, VT_BLUE "%s" VT_END, retfileName );
			nReturn = ERR_SUCCESS;
			break;
		}
		else
			nReturn = ERR_NOT_FOUND_FILE;
	}

	fw_dbg( D_INFO, VT_GREEN "=== File find end ====\n" VT_END );

	sys_cmd_pipe_close( pfp, cmd_pid );	//semgrep	pclose( pfp );

	return nReturn;
}

int is_observer_alive (void)
{
    int p_pid = 0;
    int fd = 0;
    int res = 0;
    int ret = ERR_FAIL;
    char file_name[256] = {0,};
    char buf[128] = {0,};
    if ((p_pid = getppid()) == 1)
    {
		printf("PPID [ %d ] \n", p_pid);
        ret = ERR_FAIL;
    }
    else
    {
        snprintf(file_name, 256, "/proc/%d/comm", p_pid);
		printf("File Name = %s\n", file_name);
        if (access(file_name, F_OK) == 0)
        {
            if ((fd = open(file_name, O_RDONLY)) > 0)
            {
                if ((res = read(fd, buf, 128)) > 0)
                {
					printf("Process Name = %s\n", buf);
                    if (strncmp(buf, "observer", 8) == 0)
                    {
                        ret = ERR_SUCCESS;
                    }
                    else
                    {
                        ret = ERR_FAIL;
                    }
                }
                else
                {
                    ret = ERR_INCOMPLETE;
                }
                close(fd);
            }
        }
        else
        {
            printf("Not found %s file\n", file_name);
            ret = ERR_NOT_FOUND_FILE;
        }
    }
    return ret;
}
