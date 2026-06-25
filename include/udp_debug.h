#ifndef _UDP_DEBUG_H_
#define _UDP_DEBUG_H_

#include "hardware.h"

/* -------------------------------------------------------------------------- */
/* Define                                                                     */
typedef struct sockaddr_in ST_SOCK_ADDR;

/* -------------------------------------------------------------------------- */
/* Structure                                                                  */


/* -------------------------------------------------------------------------- */
/* External Function Definition                                               */
int UDP_Debug_Start( ST_QUEUE **, INT32U, INT32U );
int UDP_Debug_Stop ( void );

int UDP_Debug_Stop_Signal( void );

#endif /* _UDP_DEBUG_H_ */
