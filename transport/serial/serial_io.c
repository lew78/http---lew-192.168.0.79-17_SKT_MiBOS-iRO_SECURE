#include "common_header.h"
#include "libsemaphore.h"
#include "node_table.h"
#include "queue.h"
#include "core_conf.h"
#include "debug.h"
#include "transport.h"

#include <sys/param.h>

#include "serial_io.h"

/*////////////////////////////////////////////////////////////////////////////*/
/* Debug                                                                      */
#define D_ERR ( D_SERIAL | D2_ERR  )

/*////////////////////////////////////////////////////////////////////////////*/
/* Define                                                                     */
#define LOCK_ENABLE 0

/*////////////////////////////////////////////////////////////////////////////*/
/* Global Variables                                                           */

/*////////////////////////////////////////////////////////////////////////////*/
/* Local Variables                                                            */
static int                 * s_Serial_FD             = NULL;
static int                   s_MAX_FD                = -1  ;
#if LOCK_ENABLE
static ST_SemaphoreTable   * s_Serial_SemaphoreTable = NULL;
#endif
static ST_Terminal_IO_Mode * s_Serial_IO_Mode_Old    = NULL;

/* -------------------------------------------------------------------------- */
/* Local Functions                                                            */
static int Set_Terminal( int fd_index, int baudrate )
{
	ST_Terminal_IO_Mode io_mode;

	/* Port Settig */
	tcgetattr( s_Serial_FD[fd_index], &s_Serial_IO_Mode_Old[fd_index] );
	bzero(&io_mode, sizeof(io_mode));

	if      ( baudrate == 57600  ) io_mode.c_cflag |= B57600 ;
	else if ( baudrate == 38400  ) io_mode.c_cflag |= B38400 ;
	else if ( baudrate == 19200  ) io_mode.c_cflag |= B19200 ;
	else if ( baudrate == 9600   ) io_mode.c_cflag |= B9600  ;
	else if ( baudrate == 4800   ) io_mode.c_cflag |= B4800  ;
	else if ( baudrate == 2400   ) io_mode.c_cflag |= B2400  ;
	else if ( baudrate == 1200   ) io_mode.c_cflag |= B1200  ;
	else if ( baudrate == 115200 ) io_mode.c_cflag |= B115200;
	else
	{
		fw_dbgf( D_ERR, "Failed to open a Serial Port. \n" );
		return ERR_FAIL; 
	}

	io_mode.c_cflag |= CS8 | CLOCAL | CREAD;
	io_mode.c_iflag = IGNPAR | IGNBRK;
	io_mode.c_oflag = 0;
	io_mode.c_lflag = ISIG;

	io_mode.c_cc[VINTR] = 0; /* WRCS Protocol Problem Cause. 0x3; Control+C */

	tcflush  ( s_Serial_FD[fd_index], TCIFLUSH           );
	tcsetattr( s_Serial_FD[fd_index], TCSANOW , &io_mode );

	return ERR_SUCCESS;	
}

/* -------------------------------------------------------------------------- */
/* Global Functions                                                           */
int serial_putc( int fd_index, const char data )
{
	int len = 0;	
	int written_len = 0;

	if( SERIAL_MAX <= fd_index || 0 > s_Serial_FD[fd_index] )
        return ERR_FAIL;

	len = 1;
#if LOCK_ENABLE
    lock_sem( s_Serial_SemaphoreTable[fd_index].sem );
#endif
	while ( 0 < len ) 
	{        
		if ( 0 > ( written_len = write( s_Serial_FD[fd_index], &data, len) ) )
		{    
			if ( errno == EINTR || errno == EAGAIN )
				continue;
			else		
				break;
		}

		if( 1 > written_len )
		    break;

		len -= written_len;
	}
#if LOCK_ENABLE
	unlock_sem( s_Serial_SemaphoreTable[fd_index].sem );
#endif
	if ( len )
	    return ERR_FAIL;

	return ERR_SUCCESS;
}

int serial_puts( int fd_index, const char * data, int size )
{
	int len = 0;
	int total_sent_len = 0;
	int written_len    = 0;

	if( SERIAL_MAX <= fd_index || 0 > s_Serial_FD[fd_index] )
        return ERR_FAIL;

	len = size;
#if LOCK_ENABLE
	lock_sem( s_Serial_SemaphoreTable[fd_index].sem );
#endif
	while ( 0 < len ) 
	{
		if ( 0 > ( written_len = write( s_Serial_FD[fd_index], data, len) ) )
		{    
			if ( EINTR == errno || EAGAIN == errno )
				continue;
			else
				break;
		}

		if ( 1 > written_len )
		    break;

		len  -= written_len;
		data += written_len;
		
		total_sent_len += written_len;
	}
#if LOCK_ENABLE
    unlock_sem( s_Serial_SemaphoreTable[fd_index].sem );
#endif
	if ( total_sent_len != size ) return ERR_FAIL;

	return ERR_SUCCESS;
	
}

int serial_getc( int fd_index )
{
    char debug_buf[1];

    debug_buf[0] = '\0';    
    
	if( SERIAL_MAX <= fd_index || 0 > s_Serial_FD[fd_index] )
        return ERR_FAIL;

    read( s_Serial_FD[fd_index], debug_buf, 1 );
            
    return debug_buf[0];
}

int serial_gets( int fd_index, INT08S * buffer, int buffer_size )
{
    int size = 0;

   	if( NULL == buffer || SERIAL_MAX <= fd_index || 0 > s_Serial_FD[fd_index] )
        return ERR_FAIL;

    buffer[0] = '\0';

    size = read( s_Serial_FD[fd_index], buffer, buffer_size );

    if ( -1 == size && ( EINTR == errno || EAGAIN == errno ) )
		size = 0;
            
    return size;
}

int Serial_Select( struct timeval * wait_timeout, INT08U * Serial_FD_Set )
{
	int nReturn = ERR_FAIL;
	
	int nLoop = 0;
	fd_set read_fs;

	if ( NULL == Serial_FD_Set ) return nReturn;

	FD_ZERO(&read_fs);

	/* FD Setting */
	for ( nLoop = 0; nLoop < SERIAL_MAX ; nLoop++ )
	{		
		FD_SET( s_Serial_FD[nLoop], &read_fs );
	}
	
	/* Block until input becomes available */
	if ( 0 == ( nReturn = select( s_MAX_FD + 1 ,
	                              &read_fs     ,
	                              NULL         ,
	                              NULL         ,
	                              wait_timeout ) ) )
	{
		return ERR_TIMEOUT;
	}
	else if ( -1 == nReturn )
	{
		return ERR_FAIL;
	}

	/* Check if FD is set */
	for ( nLoop = 0; nLoop < SERIAL_MAX ; nLoop++ )
	{
		if ( FD_ISSET( s_Serial_FD[nLoop], &read_fs ) )
			Serial_FD_Set[nLoop] = 1;
		else
			Serial_FD_Set[nLoop] = 0;
	}

	return ERR_SUCCESS;

}

int Serial_Dev_Init( int total_dev )
{
	int nReturn = ERR_FAIL;
#if LOCK_ENABLE
	char sem_name[10];
#endif
	int nLoop = 0;

	int baudrate = 0;

	/* ---------------------------------------------------------------------- */
	/* Allocation */
#if LOCK_ENABLE
	if ( NULL == ( s_Serial_SemaphoreTable =
	                   TK_ALLOC( ST_SemaphoreTable, total_dev ) ) )
		goto __error_1;
#endif
	if ( NULL == ( s_Serial_FD = (int *)tk_calloc_checked( (size_t)total_dev, sizeof(int) ) ) )		//semgrep	if ( NULL == ( s_Serial_FD = TK_ALLOC_SAFE( int, total_dev ) ) )
		goto __error_1;

	memset( (char*)s_Serial_FD, -1, sizeof(*s_Serial_FD) * total_dev );	//semgrep	memset( (char*)s_Serial_FD, -1, sizeof(total_dev) );

	if ( NULL == ( s_Serial_IO_Mode_Old = 
	                   TK_ALLOC( ST_Terminal_IO_Mode, total_dev) ) )
		goto __error_1;

	/* ---------------------------------------------------------------------- */
	/* Semaphore Init */
#if LOCK_ENABLE
    for ( nLoop = 0; nLoop < total_dev; nLoop++ )
    {
    	snprintf( sem_name, sizeof(sem_name), "ser_sem%d", nLoop );	//semgrep	sprintf( sem_name, "ser_sem%d", nLoop );
    	
		s_Serial_SemaphoreTable[nLoop].sem   = create_sem( sem_name );
		s_Serial_SemaphoreTable[nLoop].index = nLoop                 ;

		if ( NULL == s_Serial_SemaphoreTable[nLoop].sem )
		{
			goto __error_2;
		}
    }
#endif
	/* ---------------------------------------------------------------------- */
	/* Device Open */
	for ( nLoop = 0; nLoop < total_dev ; nLoop++ )
	{
		if ( -1 == ( s_Serial_FD[nLoop] =
		                 open( g_DEV_Serial_Name[nLoop].name, 
		                       O_RDWR | O_NOCTTY | O_NONBLOCK ) ) )
			goto __error_3;

		baudrate = g_DEV_Serial_Name[nLoop].baudrate;
		
		if ( ERR_FAIL == ( nReturn = Set_Terminal( nLoop , baudrate ) ) )
			goto __error_3;

		if ( 0 == nLoop )
			s_MAX_FD = s_Serial_FD[nLoop];
		else
			s_MAX_FD = MAX( s_Serial_FD[nLoop], s_MAX_FD );
	}	

__finally:
	return nReturn;

__error_3:
	fw_dbgf( D_ERR, "Failed to open a Serial Port [%s]. \n",
	                g_DEV_Serial_Name[nLoop].name );
	goto __clear;
#if LOCK_ENABLE
__error_2:
	fw_dbgf( D_ERR, "Failed to create semaphore. \n" );
	goto __clear;
#endif
__error_1:
	fw_dbgf( D_ERR, "Failed calloc. \n" );	

__clear:
	Serial_Dev_Destory( total_dev );
	goto __finally;	
	
}

int Serial_Dev_Destory( int total_dev )
{
	int nReturn = ERR_SUCCESS;

	int nLoop = 0;
#if LOCK_ENABLE	    
	char sem_name[10];
#endif

    for ( nLoop = 0; nLoop < total_dev; nLoop++ )
    {
	    if ( -1 != s_Serial_FD[nLoop] ) close( s_Serial_FD[nLoop] );
#if LOCK_ENABLE	    
    	snprintf( sem_name, sizeof(sem_name), "ser_sem%d", nLoop );	//semgrep	sprintf( sem_name, "ser_sem%d", nLoop );

    	if ( NULL != s_Serial_SemaphoreTable && 
    	     NULL != s_Serial_SemaphoreTable[nLoop].sem )
    	{
    		if ( ERR_FAIL == ( nReturn =
    		               destroy_sem( s_Serial_SemaphoreTable[nLoop].sem ) ) )
    		{
		    	fw_dbgf( D_ERR, "Error : destroy_sem. \n" );	
    			break;
    		}
    	}
#endif
    }
#if LOCK_ENABLE
	TK_FREE( s_Serial_SemaphoreTable );
#endif
	TK_FREE( s_Serial_FD             );
	TK_FREE( s_Serial_IO_Mode_Old    );

	return nReturn;
}
