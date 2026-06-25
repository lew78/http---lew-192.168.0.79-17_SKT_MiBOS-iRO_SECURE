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

#include "tcp_io.h"

/*////////////////////////////////////////////////////////////////////////////*/
/* Debug */
#define D_ERR ( D_TCP | D2_ERR  )

/*////////////////////////////////////////////////////////////////////////////*/
/* Define */
#define EPOLL_SIZE 100

/*////////////////////////////////////////////////////////////////////////////*/
/* Global Variables */

/*////////////////////////////////////////////////////////////////////////////*/
/* Local Variables */
static int                 s_TCP_FD             = -1 ; /* TCP File Discripter */
static ST_SemaphoreTable * s_TCP_SemaphoreTable = NULL;

static int s_Is_Disable_IO = 1;

/* EPOLL */
static struct epoll_event * s_EP_Events = NULL;
static struct epoll_event   s_Event           ;
static int s_EP_FD       = 0;
static int s_Event_Count = 0;

/* -------------------------------------------------------------------------- */
/* Local Functions */
static int Set_Option( int fd_socket, int non_blocking, int reuse )
{
	int nReturn = ERR_FAIL;
	
	int options   = 0; 
	
	/* Setup Non-Block */
	if ( 0 < non_blocking )
	{
	    if ( 0 > ( options = fcntl( fd_socket, F_GETFL ) )  )
	    	return nReturn;
	    
	    options = ( options | O_NONBLOCK );
	    
	    if ( 0 > fcntl( fd_socket, F_SETFL, options) ) 
	    	return nReturn;
	}

	/* Setup Reuse */
	if ( 0 < reuse )
	{
		reuse = 1;
	    if ( 0 != setsockopt( fd_socket     ,
	                          SOL_SOCKET    ,
	                          SO_REUSEADDR  ,
	                          &reuse        ,
	                          sizeof(reuse) ) )
			return nReturn;
	}
	
	return ERR_SUCCESS;
	
}

/* -------------------------------------------------------------------------- */
// Global Functions
int TCP_send( int fd, INT08S * buffer, int size )
{
	int len = 0;
	int total_sent_len = 0;
	int written_len    = 0;

	len = size;

	while ( 0 < len ) 
	{
		if ( -1 == ( written_len = write( fd, buffer, size ) ) )
		{
			if ( errno == EINTR || errno == EAGAIN )
				continue;
			else if ( errno == ECONNRESET )
			{
				/* TCP Connect Reset */
				epoll_ctl( s_EP_FD, EPOLL_CTL_DEL, fd, NULL );
				close( fd );
				return ERR_CLOSE;
			}
			else
			{
				/* Unknown Error */
				epoll_ctl( s_EP_FD, EPOLL_CTL_DEL, fd, NULL );
				close( fd );
				return ERR_FAIL;
			}
		}

		if ( 1 > written_len )
		    break;

		len    -= written_len;
		buffer += written_len;
		
		total_sent_len += written_len;
	}

	if ( total_sent_len != size ) return ERR_FAIL;

	return ERR_SUCCESS;
}

int TCP_recv( int fd, INT08S * buffer, int * nReadsize )
{
	int nSize = 0;

   	if( NULL == buffer || 0 > fd )
        return ERR_FAIL;

    buffer[0] = '\0';
    *nReadsize = 0;
	
 	if ( 0 == ( nSize = read( fd, buffer, BUFFER_MAX ))) 
	{
		/* close request! */
		
		epoll_ctl( s_EP_FD, EPOLL_CTL_DEL, fd, NULL );
		close( fd );
		return ERR_CLOSE;
	}
	else if ( -1 == nSize)
	{
		if ( errno == EINTR || errno == EAGAIN )
			return ERR_NO_DATA;
		else if ( errno == ECONNRESET )
		{
			/* TCP Connect Reset */
			epoll_ctl( s_EP_FD, EPOLL_CTL_DEL, fd, NULL );
			close( fd );
			return ERR_CLOSE;
		}
		else
		{
			/* Unknown Error */
			epoll_ctl( s_EP_FD, EPOLL_CTL_DEL, fd, NULL );
			close( fd );
			return ERR_FAIL;
		}
	}

	*nReadsize = nSize;

	return ERR_SUCCESS;
}

int TCP_EPoll( struct epoll_event ** ppEP_Events, int * pSize, int timeout )
{
	/* Timeout : 100ms */
	s_Event_Count = epoll_wait( s_EP_FD, s_EP_Events, EPOLL_SIZE, timeout );
	
	if ( 0 > s_Event_Count ) /* Error */
	{
		if ( EINTR == errno ) /* Interrupt */
			return ERR_INTERRUPT;

		/* EBADF, EFAULT, EINVAL */
		if ( EBADF == errno )
			fw_dbgf( D_ERR, "epoll_wait : epfd is not "
							"a valid file descriptor \n" );
		else if ( EFAULT == errno )
			fw_dbgf( D_ERR, "epoll_wait : The memory area pointed to by events "
							"is not accessible with write permissions \n" );
		else if ( EINVAL == errno )
			fw_dbgf( D_ERR, "epoll_wait : epfd is not an epoll file descriptor"
							", or maxevents is less than or equal to zero \n" );
		else		
			fw_dbgf( D_ERR, "Failed to call epoll_wait : unknown error \n" );

		return ERR_FAIL;
	}
	else if ( 0 == s_Event_Count ) /* Timeout */
		return ERR_TIMEOUT;

	*pSize       = s_Event_Count;
	*ppEP_Events = s_EP_Events  ;

	return ERR_SUCCESS;
}

int TCP_Accept( int * pClient_FD, int * nAddr )
{
	struct epoll_event EP_Event;
	
	/* Client Information */
	struct sockaddr_in client_Addr;
	socklen_t          client_Size;
	
	*pClient_FD = accept( s_TCP_FD                      , 
	                     (struct sockaddr*)&client_Addr,
	                     &client_Size                  );

	if ( 0 > *pClient_FD )
	{
		fw_dbgf( D_ERR, "Failed accept operation. \n" );
		return ERR_FAIL;
	}

	// Setting Non Block option
	if ( ERR_FAIL == Set_Option( *pClient_FD, 1, 0 ) )
		return ERR_FAIL;

	*nAddr = (int)client_Addr.sin_addr.s_addr;

	/* Reregister a FD of client */	
	EP_Event.events  = EPOLLIN    ;
	EP_Event.data.fd = *pClient_FD;
	
	if ( 0 == epoll_ctl( s_EP_FD, EPOLL_CTL_ADD, *pClient_FD, &EP_Event ) )
		return ERR_SUCCESS;
	else
		return ERR_FAIL;
}

int TCP_Is_Server( int nFD )
{
	if ( nFD == s_TCP_FD )
		return ERR_SUCCESS;
	else
		return ERR_FAIL;
}

int TCP_Dev_Init( int port )
{
	int nReturn = ERR_FAIL;

	char sem_name[10];

	struct sockaddr_in local_addr;	

	/* ---------------------------------------------------------------------- */
	/* Semaphore Init */
	if ( NULL == ( s_TCP_SemaphoreTable = TK_ALLOC( ST_SemaphoreTable, 1 ) ) )
		goto __error_1;
		
   	snprintf( sem_name, sizeof(sem_name), "tcp_sem%d", 0 );	//semgrep	sprintf( sem_name, "tcp_sem%d", 0 );
    	
	s_TCP_SemaphoreTable->sem   = create_sem( sem_name );
	s_TCP_SemaphoreTable->index = 0                     ;

	if ( NULL == s_TCP_SemaphoreTable->sem )
		goto __error_2;

	/* ---------------------------------------------------------------------- */
	/* Setup Socket */
	if ( 0 > ( s_TCP_FD = socket( AF_INET, SOCK_STREAM, IPPROTO_TCP ) ) )
		goto __error_3;

	/* Setting Non Block option & Reuse */
	if ( ERR_FAIL == Set_Option( s_TCP_FD, 1, 1 ) )
		goto __error_3;

	memset( (void *)&local_addr, 0x00, sizeof(local_addr) );
	
	local_addr.sin_family      = AF_INET           ;
	local_addr.sin_addr.s_addr = htonl( INADDR_ANY );
	local_addr.sin_port        = htons( port       );

	/* Binding and Listen */
    if ( 0 > bind( s_TCP_FD                      ,
                   (struct sockaddr *)&local_addr,
                   sizeof(struct sockaddr)       ) )
    	goto __error_3;

	if( 0 > listen( s_TCP_FD, 10 ) )
    	goto __error_4;

	/* ---------------------------------------------------------------------- */
	/* Setup EPOLL */
	s_EP_FD = epoll_create( EPOLL_SIZE );
	if ( NULL == ( s_EP_Events = (struct epoll_event *)tk_calloc_checked( EPOLL_SIZE, sizeof(struct epoll_event) ) ) )		//semgrep	if ( NULL == ( s_EP_Events = TK_ALLOC_SAFE( struct epoll_event, EPOLL_SIZE ) ) )
		goto __error_1;
	
	/* Register a FD of server */
	s_Event.events  = EPOLLIN ;
	s_Event.data.fd = s_TCP_FD;
	epoll_ctl( s_EP_FD, EPOLL_CTL_ADD, s_TCP_FD, &s_Event );
    	
	/* Eable IO Operations */
	s_Is_Disable_IO = 0;

	nReturn = ERR_SUCCESS;

__finally:
	return nReturn;

__error_4:
	fw_dbgf( D_ERR, "Failed to listen a TCP Socket. \n" );
	goto __clear;	
__error_3:
	fw_dbgf( D_ERR, "Failed to open a TCP Socket. \n" );
	goto __clear;	
__error_2:
	fw_dbgf( D_ERR, "Failed to create semaphore. \n" );
	goto __clear;	
__error_1:
	fw_dbgf( D_ERR, "Failed calloc. \n" );
__clear:
	TCP_Dev_Destory();

	goto __finally;	
	
}

int TCP_Dev_Destory( void )
{
	int nReturn = ERR_FAIL;

	char sem_name[10];

	// Disable IO Operations
	s_Is_Disable_IO = 1;

	if ( -1 != s_TCP_FD ) close( s_TCP_FD );

	if ( NULL != s_TCP_SemaphoreTable )
	{
    	snprintf( sem_name, sizeof(sem_name), "tcp_sem%d", 0 );	//semgrep	sprintf( sem_name, "tcp_sem%d", 0 );

    	if ( NULL != s_TCP_SemaphoreTable[0].sem )
    	{
    		if ( ERR_FAIL == ( nReturn = destroy_sem( s_TCP_SemaphoreTable[0].sem ) ) )
		    	fw_dbgf( D_ERR, "Error : destroy_sem. \n" );    		
    	}
    }

	TK_FREE( s_TCP_SemaphoreTable );

	TK_FREE( s_EP_Events );

	return ERR_SUCCESS;	
}
