#ifndef _SERIAL_IO_H_
#define _SERIAL_IO_H_

#include "hardware.h"

/* -------------------------------------------------------------------------- */
/* Define                                                                     */


/* -------------------------------------------------------------------------- */
/* Structure                                                                  */


/* -------------------------------------------------------------------------- */
/* External Function Definition                                               */
/* Init & Destory */
int Serial_Dev_Init   ( int );
int Serial_Dev_Destory( int );

/* IO Functions */
int serial_puts  ( int, const char *, int );
int serial_putc  ( int, const char        );

int serial_gets  ( int, INT08S *, int );

int Serial_Select( struct timeval *, INT08U * );

#endif /* _SERIAL_IO_H_ */
