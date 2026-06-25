#include "common_header.h"
#include "framework.h"
#include "queue.h"
#include "node_table.h"
#include "core_conf.h"
#include "debug.h"
#include "transport.h"

#include "gpio.h"

#include "udp_debug.h"

/*////////////////////////////////////////////////////////////////////////////*/
/* Define                                                                     */

/*////////////////////////////////////////////////////////////////////////////*/
/* Global Variables                                                           */

/*////////////////////////////////////////////////////////////////////////////*/
/* Local Variables                                                            */
/* Queue */
static ST_QUEUE * s_pQueue = NULL;

/* Thread Exit Management Flag */
static int s_Is_Alive = THREAD_ALIVE_OFF;
static int s_Is_Kill  = THREAD_KILL_OFF;

/* Thread Identifier */
static pthread_t s_thread_Debug;

/* UDP File Descriptor & Remote Address(IP) */
static int s_UDP_FD;
static ST_SOCK_ADDR s_Remote_Addr;

/* -------------------------------------------------------------------------- */
/* Local Functions                                                            */
static int UDP_Debug_Release( void );
static void * UDP_Debug_Routine_TX( void * );

static int UDP_Debug_Init( int port, ST_QUEUE ** ppQueue )
{
	int nReturn = ERR_FAIL;

	int options = 0; 
	int reuse   = 1;
	struct sockaddr_in local_addr;
	int local_addr_len = sizeof(struct sockaddr);	

	ST_QUEUE * pQueue_Temp = NULL;

	/* ---------------------------------------------------------------------- */
	/* UDP Devie Open */
	/* ---------------------------------------------------------------------- */
	/* Socket Open */
	if ( -1 == ( s_UDP_FD = socket( AF_INET, SOCK_DGRAM, IPPROTO_UDP ) ) )
		goto __error_1;

	/* Setting Non Block option */
    if ( 0 > ( options = fcntl( s_UDP_FD, F_GETFL ) ) )
    	goto __error_2;
    
    options = ( options | O_NONBLOCK );
    
    if ( 0 < fcntl( s_UDP_FD, F_SETFL, options) ) 
    	goto __error_2;

	setsockopt(s_UDP_FD, SOL_SOCKET, SO_REUSEADDR, &reuse, sizeof(reuse));

	memset( (void *)&local_addr, 0x00, sizeof(local_addr) );
	
	local_addr.sin_family      = AF_INET           ;
	local_addr.sin_addr.s_addr = htonl( INADDR_ANY );
	local_addr.sin_port        = htons( port       );

	/* Binding */
    if ( 0 > bind( s_UDP_FD, (struct sockaddr *)&local_addr, local_addr_len) )
    {
    	nReturn = ERR_FAIL;
    	goto __error_3;
    }

	/* ---------------------------------------------------------------------- */
	/* Queue */
	if ( NULL == ( s_pQueue = *ppQueue ) ) goto __error_3;

	/* UDP Queue */
	pQueue_Temp = s_pQueue + FW_UQT_DEBUG;
		
	if ( ERR_FAIL == ( nReturn = Queue_Init( &pQueue_Temp,
                                             FW_UQT_DEBUG ) ) )
		goto __error_4;
	
	nReturn = ERR_SUCCESS;

__finally:
	return nReturn;

__error_4:
	printf( FUNC_S "Failed to init queue buffer. \n", __FUNCTION__ );
	goto __clear;
__error_3:
	printf( FUNC_S "Not bind a socket. \n", __FUNCTION__ );
	goto __clear;	

__error_2:
	printf( FUNC_S "Failed to setup a socket. \n", __FUNCTION__ );
	goto __clear;

__error_1:
	printf( FUNC_S "Failed to open a UDP Socket. \n", __FUNCTION__ );

__clear:
	UDP_Debug_Release();
	goto __finally;	
	
}

static int UDP_Debug_Release( void )
{
	ST_QUEUE * pQueue_Temp = NULL;

	if ( -1 != s_UDP_FD ) close( s_UDP_FD );

	pQueue_Temp = s_pQueue + FW_UQT_DEBUG;	

	return Queue_Release( &pQueue_Temp );	
}

/* -------------------------------------------------------------------------- */
/* Global Functions                                                           */
int UDP_Debug_Start( ST_QUEUE ** ppQueue, INT32U addr, INT32U port )
{
	int nReturn = ERR_FAIL;

	printf( FUNC_S "Start \n", __FUNCTION__ );
	
	s_Remote_Addr.sin_family      = AF_INET        ;
	s_Remote_Addr.sin_addr.s_addr = (in_addr_t)addr;
	s_Remote_Addr.sin_port        = htons( port )  ;

	if ( ERR_FAIL == ( nReturn = UDP_Debug_Init( port, ppQueue ) ) )
		goto __error_1;

	s_Is_Alive = THREAD_ALIVE_OFF;	
	s_Is_Kill  = THREAD_KILL_OFF ;

	/* ---------------------------------------------------------------------- */
	/* Thread Create */
	pthread_attr_t attr;

	if( 0 != pthread_attr_init( &attr) )
		goto __error_2;
	
	if( 0 != pthread_attr_setdetachstate( &attr, PTHREAD_CREATE_DETACHED ) ) 
		goto __error_3;

	/* Thread : UDP TX */
	if( 0 != pthread_create( &s_thread_Debug      ,
	                         &attr                ,
	                         &UDP_Debug_Routine_TX,
	                         (void *)NULL         ) )
		goto __error_3;

	nReturn = ERR_SUCCESS;

	pthread_attr_destroy(&attr);

	printf( FUNC_S "End - Success \n", __FUNCTION__ );

__finally:	
	
	return nReturn;

__error_3:
	printf( FUNC_S "Failed to create a thread. \n", __FUNCTION__ );
	pthread_attr_destroy(&attr);
	goto __clear;
__error_2:	
	printf( FUNC_S "Faild to setup a thread attribute. \n", __FUNCTION__ );
	goto __clear;
__error_1:
	printf( FUNC_S "UDP is not intialized. \n", __FUNCTION__ );

__clear:
	UDP_Debug_Stop();
	goto __finally;	
	
}

int UDP_Debug_Stop( void )
{
	int nLoop = 0;

	/* Notify to stop */
	s_Is_Kill = THREAD_KILL_ON;

	nLoop = 100;

	while ( --nLoop && THREAD_ALIVE_ON == s_Is_Alive)
		sys_sleep( 50 );
	
	UDP_Debug_Release();

	printf( FUNC_S "End. \n", __FUNCTION__ );

	return ERR_SUCCESS;
}

int UDP_Debug_Stop_Signal( void )
{
	/* Notify to stop */
	s_Is_Kill = THREAD_KILL_ON;

	return ERR_SUCCESS;
}

/* Thread : GUI UDP TX */
static void * UDP_Debug_Routine_TX( void * arg )
{
	ST_Node_Packet * pPacket = NULL;
	ST_QUEUE * pQueue_Temp = NULL;

	int len = 0;
	int total_sent_len = 0;
	int written_len    = 0;

	INT08S * buffer = NULL;

	if ( THREAD_ALIVE_ON == s_Is_Alive ) return NULL;

	if( 0 > s_UDP_FD ) return NULL;

	printf( FUNC_S "Thread Start ( UDP_Debug : TX ) \n", __FUNCTION__ );
	
	s_Is_Alive = THREAD_ALIVE_ON;

	pQueue_Temp = s_pQueue + FW_UQT_DEBUG;

    while ( THREAD_KILL_OFF == s_Is_Kill )
    {
		/* ------------------------------------------------------ */
		/* UDP_Debug Send */
		/* ------------------------------------------------------ */				
		if ( 0 == s_Remote_Addr.sin_addr.s_addr ) 
		{
			sys_sleep(10);
			continue;
		}
		
		if ( ERR_SUCCESS != Queue_Dequeue( &pQueue_Temp, (void **)&pPacket ) )
		{
			sys_sleep(10);
			continue;
		}
		
		len = pPacket->packet->length;
		buffer = (INT08S *)pPacket->packet->buf;
		
		while ( 0 < len ) 
		{
			if ( 0 > ( written_len = 
			               sendto( s_UDP_FD                          ,
			                       buffer                            ,
			                       len                               ,
			                       0                                 ,
			                       ( struct sockaddr*)&s_Remote_Addr ,
			                       (socklen_t)sizeof( ST_SOCK_ADDR ) ) ) )
			{
				if ( -1 == written_len                     && 
				     ( EINTR == errno || EAGAIN == errno )   )
				{
					sys_sleep(10);
					continue;
				}
				else
				{
					sys_sleep(10);
					break;
				}
			}

			if ( 1 > written_len )
			    break;

			len    -= written_len;
			buffer += written_len;
			
			total_sent_len += written_len;
		}

		Free_Packet( pPacket );		

	}

	s_Is_Alive = THREAD_ALIVE_OFF;

	printf( FUNC_S "Thread Closed ( UDP_Debug : TX ) \n", __FUNCTION__ );
	
	return NULL;
}

