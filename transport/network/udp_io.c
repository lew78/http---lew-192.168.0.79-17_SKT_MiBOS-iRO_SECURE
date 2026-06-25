#include "common_header.h"
#include "libsemaphore.h"
#include "node_table.h"
#include "queue.h"
#include "core_conf.h"
#include "debug.h"
#include "transport.h"

#include <sys/param.h>
#include <arpa/inet.h>
#include <sys/types.h>
#include <sys/socket.h>

#include "udp_io.h"

/*////////////////////////////////////////////////////////////////////////////*/
/* Debug                                                                      */
#define D_ERR ( D_UDP | D2_ERR  )

/*////////////////////////////////////////////////////////////////////////////*/
/* Define                                                                     */
#define LOCK_ENABLE 0 /* Semaphore Lock */

/*////////////////////////////////////////////////////////////////////////////*/
/* Global Variables                                                           */

/*////////////////////////////////////////////////////////////////////////////*/
/* Local Variables                                                            */
static int               * s_UDP_FD             = NULL;
static int                 s_MAX_FD             = -1 ;
#if LOCK_ENABLE
static ST_SemaphoreTable * s_UDP_SemaphoreTable = NULL;
#endif

static int s_total_index   = 0;
static int s_is_disable_io = 1;

/* -------------------------------------------------------------------------- */
/* Local Functions                                                            */
static int Set_Option( int fd_socket )
{
	int nReturn = ERR_FAIL;
	
	int options   = 0; 
	int reuse     = 1;
	int broadcast = 1;

	/* Setup Non-Block */
    if ( 0 > ( options = fcntl( fd_socket, F_GETFL ) )  )
    	return nReturn;
    
    options = ( options | O_NONBLOCK );
    
    if ( 0 > fcntl( fd_socket, F_SETFL, options) ) 
    	return nReturn;

	/* Setup boardcast */
    if ( 0 != setsockopt( fd_socket        , 
                          SOL_SOCKET        ,
                          SO_BROADCAST      ,
                          &broadcast        ,
                          sizeof(broadcast) ) )
    {
		return nReturn;
    }

	/* Setup Reuse */
    if ( 0 != setsockopt( fd_socket     ,
                         SOL_SOCKET    ,
                         SO_REUSEADDR  ,
                         &reuse        ,
                         sizeof(reuse) ) )
	{
		return nReturn;
	}

	return ERR_SUCCESS;
	
}
/* -------------------------------------------------------------------------- */
/* Global Functions                                                           */
int UDP_send( int fd_index, INT08S * buffer, int size, INT32U addr )
{
	int len = 0;
	int total_sent_len = 0;
	int written_len    = 0;

	ST_SOCK_ADDR remote_addr;

	if( s_total_index <= fd_index || 0 > s_UDP_FD[fd_index] )
        return ERR_FAIL;

	len = size;

	remote_addr.sin_family      = AF_INET           ;
	remote_addr.sin_addr.s_addr = (in_addr_t)addr   ;
	remote_addr.sin_port        = htons( g_DEV_UDP_Port[fd_index].tx_port);

#if LOCK_ENABLE
	lock_sem( s_UDP_SemaphoreTable[fd_index].sem );
#endif

	while ( 0 < len ) 
	{
		if ( s_is_disable_io ) break;
		
		if ( 0 > ( written_len = sendto( s_UDP_FD[fd_index]                 ,
		                                 buffer                             ,
		                                 len                                ,
		                                 0                                  ,
		                                 ( struct sockaddr*)&remote_addr     ,
		                                 (socklen_t)sizeof( ST_SOCK_ADDR ) ) ) )
		{
			if ( -1 == written_len && ( EINTR == errno || EAGAIN == errno ) )
				continue;
			else
				break;
		}

		if ( 1 > written_len )
		    break;

		len    -= written_len;
		buffer += written_len;
		
		total_sent_len += written_len;
	}

#if LOCK_ENABLE
    unlock_sem( s_UDP_SemaphoreTable[fd_index].sem );
#endif

	if ( total_sent_len != size ) return ERR_FAIL;

	return ERR_SUCCESS;
}

int UDP_recv( int fd_index, INT08S * buffer, int buffer_size, INT32U * addr )
{
    int size = 0;

    socklen_t addr_size = sizeof( ST_SOCK_ADDR );
    
    ST_SOCK_ADDR remote_addr;

   	if( NULL == buffer            || 0 > fd_index              ||
   	    s_total_index <= fd_index || 0 > s_UDP_FD[fd_index]     )
        return ERR_FAIL;

    buffer[0] = '\0';

    if ( s_is_disable_io ) return size;
 
	size = recvfrom( s_UDP_FD[fd_index]             ,
                     buffer                         ,
                     buffer_size                    ,
                     0                              , 
                     (struct sockaddr *)&remote_addr,
                     &addr_size                     );

	if ( size == -1)
		fw_dbgf( D_ERR, VT_RED "[UDP RECV ERR] %s (%d).\n" VT_END,
		         strerror(errno), errno);

    if ( -1 == size && ( EAGAIN == errno || EWOULDBLOCK == errno ) )
    {
#if 0 /* For Debug */
		fw_dbgf( D_ERR, VT_RED "[UDP RECV ERR] %s (%d).\n" VT_END, 
		         strerror(errno), errno);
#endif
    	/* No Data */
		size = 0;
    }

    *addr = (INT32U)remote_addr.sin_addr.s_addr;
            
    return size;
}

int UDP_Select( struct timeval * wait_timeout, INT08U * UDP_FD_Set )
{
	int nReturn = ERR_FAIL;
	
	int nLoop = 0;
	fd_set read_fs;

	if ( NULL == UDP_FD_Set ) return nReturn;

	FD_ZERO(&read_fs);

	/* FD Setting */
	for ( nLoop = 0; nLoop < s_total_index; nLoop++ )
	{
		if ( s_is_disable_io ) return nReturn;

		FD_SET( s_UDP_FD[nLoop], &read_fs );
	}

	if ( s_is_disable_io ) return nReturn;
	
	/* Block until input becomes available */
	if ( 0 == ( nReturn = select( s_MAX_FD + 1 ,
	                              &read_fs     ,
	                              NULL         ,
	                              NULL         ,
	                              wait_timeout ) ) )
		return ERR_TIMEOUT;
	else if ( ERR_FAIL == nReturn )
		return nReturn;

	/* Check if FD is set */
	for ( nLoop = 0; nLoop < s_total_index; nLoop++ )
	{
		if ( s_is_disable_io ) return nReturn;
		
		if ( FD_ISSET( s_UDP_FD[nLoop], &read_fs ) )
			UDP_FD_Set[nLoop] = 1;
		else
			UDP_FD_Set[nLoop] = 0;
	}

	return ERR_SUCCESS;

}

int UDP_Dev_Init( int total_socket, int * udp_fd )
{
	int nReturn = ERR_FAIL;

#if LOCK_ENABLE
	char sem_name[10];
#endif
	int nLoop = 0;

	struct sockaddr_in local_addr;
	int local_addr_len = sizeof(struct sockaddr);

	s_total_index = total_socket;
	s_UDP_FD      = udp_fd      ;
#if LOCK_ENABLE
	/* ---------------------------------------------------------------------- */
	/* Allocation */
	if ( NULL == ( s_UDP_SemaphoreTable = TK_ALLOC( ST_SemaphoreTable,
	                                                total_socket     ) ) )
		goto __error_1;

	/* ---------------------------------------------------------------------- */
	/* Semaphore Init */
    for ( nLoop = 0; nLoop < s_total_index; nLoop++ )
    {
    	snprintf( sem_name, sizeof(sem_name), "udp_sem%d", nLoop );	//semgrep	sprintf( sem_name, "udp_sem%d", nLoop );
    	
		s_UDP_SemaphoreTable[nLoop].sem   = create_sem( sem_name );
		s_UDP_SemaphoreTable[nLoop].index = nLoop                 ;

		if ( NULL == s_UDP_SemaphoreTable[nLoop].sem )
		{
			goto __error_2;
		}
    }
#endif
	/* ---------------------------------------------------------------------- */
	/* Socket Open */
	for ( nLoop = 0; nLoop < s_total_index ; nLoop++ )
	{		
		if ( 0 > ( s_UDP_FD[nLoop] = socket( AF_INET    ,
		                                     SOCK_DGRAM ,
		                                     IPPROTO_UDP ) ) )
			goto __error_3;

		/* Setting Non Block option */
		if ( ERR_FAIL == Set_Option( s_UDP_FD[nLoop] ) )
			goto __error_3;

		/* Check if port is read ( bind ) */
		memset( (void *)&local_addr, 0x00, sizeof(local_addr) );
			
		local_addr.sin_family      = AF_INET                            ;
		local_addr.sin_addr.s_addr = htonl( INADDR_ANY                 );
		local_addr.sin_port        = htons( g_DEV_UDP_Port[nLoop].rx_port );

		/* Binding */
	    if ( 0 > bind( s_UDP_FD[nLoop]                 , 
	                   ( struct sockaddr * )&local_addr,
	                   local_addr_len                  )  )
	    {
	    	goto __error_3;
	    }
	    
		/* For Select ( ASync ) */
		if ( 0 == nLoop )
			s_MAX_FD = s_UDP_FD[nLoop];
		else
			s_MAX_FD = MAX( s_UDP_FD[nLoop], s_MAX_FD );
	}

	/* Eable IO Operations */
	s_is_disable_io = 0;

	nReturn = ERR_SUCCESS;

__finally:
	return nReturn;

__error_3:
	fw_dbgf( D_ERR, "Failed to open a UDP Socket. \n" );
	goto __clear;	
#if LOCK_ENABLE
__error_2:
	fw_dbgf( D_ERR, "Failed to create semaphore. \n" );
	goto __clear;	
__error_1:
	fw_dbgf( D_ERR, "Failed calloc. \n" );
#endif
__clear:
	UDP_Dev_Destory();

	goto __finally;	
	
}

int UDP_Dev_Destory( )
{
	int nReturn = ERR_SUCCESS;

	int nLoop = 0;
#if LOCK_ENABLE
	char sem_name[10];
#endif

	/* Eable IO Operations */
	s_is_disable_io = 1;	

	for ( nLoop = 0; nLoop < s_total_index ; nLoop++ )
	{
		if ( -1 != s_UDP_FD[nLoop] ) close( s_UDP_FD[nLoop] );		
	}
#if LOCK_ENABLE
	if ( NULL != s_UDP_SemaphoreTable )
	{
	    for ( nLoop = 0; nLoop < s_total_index; nLoop++ )
	    {
	    	snprintf( sem_name, sizeof(sem_name), "udp_sem%d", nLoop );	//semgrep	sprintf( sem_name, "udp_sem%d", nLoop );

	    	if ( NULL != s_UDP_SemaphoreTable[nLoop].sem )
	    	{
	    		if ( ERR_FAIL == ( nReturn = 
	    					  destroy_sem( s_UDP_SemaphoreTable[nLoop].sem ) ) )
	    		{
			    	fw_dbgf( D_ERR, "Error : destroy_sem. \n" );	
	    			break;
	    		}
	    	}
	    }
	}

	TK_FREE( s_UDP_SemaphoreTable );
#endif
	return nReturn;	
}
