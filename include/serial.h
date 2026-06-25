#ifndef _SERIAL_H_
#define _SERIAL_H_

#include "hardware.h"
#include "serial_io.h"

/* -------------------------------------------------------------------------- */
/* Define                                                                     */


/* -------------------------------------------------------------------------- */
/* Structure                                                                  */


/* -------------------------------------------------------------------------- */
/* External Function Definition                                               */
int Serial_Start( ST_QUEUE ** );
int Serial_Stop ( void );

int Serial_Stop_Signal( void );

#endif /* _SERIAL_H_ */
