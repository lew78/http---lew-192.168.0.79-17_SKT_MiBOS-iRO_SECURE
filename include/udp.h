#ifndef _UDP_H_
#define _UDP_H_

#include "hardware.h"
#include "udp_io.h"

/* -------------------------------------------------------------------------- */
/* Define                                                                     */


/* -------------------------------------------------------------------------- */
/* Structure                                                                  */


/* -------------------------------------------------------------------------- */
/* External Function Definition                                               */
int UDP_Start( ST_QUEUE **, INT32U, INT32U );
int UDP_Stop ( void );
int UDP_Stop_Signal( void );

void UDP_changeLocalIP (INT8U *local_IP);
void UDP_changeModemIP (INT8U *modem_IP);

INT32U UDP_getLocalIP (void);

#endif /* _UDP_H_ */
