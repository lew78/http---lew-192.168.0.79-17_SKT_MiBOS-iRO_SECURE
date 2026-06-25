#ifndef _TCP_H_
#define _TCP_H_

#include "hardware.h"
#include "tcp_io.h"

/* -------------------------------------------------------------------------- */
// Define

/* -------------------------------------------------------------------------- */
// Function
int TCP_Start( ST_QUEUE ** );
int TCP_Stop ( void );

int TCP_Stop_Signal( void );

#endif // _TCP_H_