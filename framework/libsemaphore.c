#include "common_header.h"
#include "libsemaphore.h"
#include <time.h>
#include <assert.h>
#include <errno.h>

#include "queue.h"
#include "core_conf.h"
#include "debug.h"
#include "transport.h"

/*////////////////////////////////////////////////////////////////////////////*/
/* Debug                                                                      */
#define D_ERR ( D_SEMAPHORE | D2_ERR )

/* -------------------------------------------------------------------------- */
/* Global Functions                                                           */
sem_t * create_sem( char * key_name )
{
    sem_t * sem;
    sem_unlink( key_name );
    if( NULL == ( sem = sem_open( key_name, O_CREAT, 0777, 1) ) )
    {        
        return NULL;
    }

	return sem;
}

int lock_sem( sem_t * sem )
{
	int nReturn = 0;

	struct timespec ts;

    if ( -1 == clock_gettime(CLOCK_REALTIME, &ts) )
        fw_dbgf( D_ERR, "clock_gettime error \n" );

    ts.tv_sec += 1;

    while ( -1 == ( nReturn = sem_timedwait( sem, &ts ) ) && EINTR == errno )
        continue; /* Restart if interrupted by handler */

	if ( 0 != nReturn )
	{
		if ( ETIMEDOUT == nReturn)
	    	fw_dbgf( D_ERR, "sem_timedwait() timed out. \n" );
       	else
	       	fw_dbgf( D_ERR, "Unkown Error. \n"  );

	    nReturn = ERR_FAIL;
	}
	
	return nReturn;
}

int unlock_sem( sem_t * sem )
{
	int nReturn = 0;
	
	nReturn = sem_post(sem);

	if ( 0 != nReturn )
	{
		if ( EINVAL == nReturn)
	    	fw_dbgf( D_ERR, "sem is not a valid semaphore. \n");
	    else if ( EINVAL == nReturn)
	    	fw_dbgf( D_ERR, "The maximum allowable value for a semaphore would be exceeded. \n");
       	else
	       	fw_dbgf( D_ERR, "Unkown Error. \n" );

        nReturn = ERR_FAIL;
	}
	
	return nReturn;
}

int destroy_sem( sem_t * sem )
{
	int nReturn = 0;
	
	nReturn = sem_destroy(sem);

	if ( 0 != nReturn )
	{
		if ( EINVAL == nReturn)
	    	fw_dbgf( D_ERR, "sem is not a valid semaphore. \n");
       	else
	       	fw_dbgf( D_ERR, "Unkown Error. \n" );

	    nReturn = ERR_FAIL;
	}
	
	return nReturn;
}

int unlink_sem( char * key_name )
{
	int nReturn = 0;
	
	nReturn = sem_unlink( key_name );

	if ( 0 != nReturn )
	{
		if ( EINVAL == nReturn)
	    	fw_dbgf( D_ERR, "sem is not a valid semaphore. \n");
       	else
	       	fw_dbgf( D_ERR, "Unkown Error. \n" );

	    nReturn = ERR_FAIL;
	}
	
	return nReturn;
}
