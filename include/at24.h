#ifndef _AT24_H_
#define _AT24_H_

#include "hardware.h"

/* -------------------------------------------------------------------------- */
/* Define                                                                     */
#define WriteEEprom(a, d)	AT24_Write(a, d)
#define ReadEEprom(a)		AT24_Read(a    )

/* -------------------------------------------------------------------------- */
/* Structure                                                                  */


/* -------------------------------------------------------------------------- */
/* External Function Definition                                               */
int AT24_Init   ( void );
int AT24_Release( void );

int   AT24_Write ( INT16U, INT8U );
INT8U AT24_Read  ( INT16U );
int   AT24_Read_p( INT16U, INT8U * );

#endif /* _AT24_H_ */
