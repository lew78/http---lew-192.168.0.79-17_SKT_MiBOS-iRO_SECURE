#ifndef _TCP_IO_H_
#define _TCP_IO_H_

#include "hardware.h"
#include <sys/epoll.h>

/* -------------------------------------------------------------------------- */
/* Define                                                                     */

/* -------------------------------------------------------------------------- */
/* Structure                                                                  */

/* -------------------------------------------------------------------------- */
/* External Function Definition                                               */
/* Init & Destory */
int TCP_Dev_Init( int );
int TCP_Dev_Destory( void );

/* IO Functions */
int TCP_send( int, INT08S *, int );
int TCP_recv( int, INT08S *, int * );

int TCP_EPoll( struct epoll_event **, int *, int );
int TCP_Accept( int *, int * );

int TCP_Is_Server( int );

#endif /* _TCP_IO_H_ */