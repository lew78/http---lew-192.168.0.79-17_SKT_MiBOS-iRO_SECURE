#ifndef _UDP_IO_H_
#define _UDP_IO_H_

#include "hardware.h"

/* -------------------------------------------------------------------------- */
/* Define                                                                     */
typedef struct sockaddr_in ST_SOCK_ADDR;

/* -------------------------------------------------------------------------- */
/* Structure                                                                  */


/* -------------------------------------------------------------------------- */
/* External Function Definition                                               */
/* Init & Destory */
int UDP_Dev_Init   ( int, int * );
int UDP_Dev_Destory();

/* IO Functions */
int UDP_send( int, INT08S *, int, INT32U  );
int UDP_recv( int, INT08S *, int, INT32U *);

int UDP_Select( struct timeval *, INT08U * );

#endif /* _SERIAL_IO_H_ */
