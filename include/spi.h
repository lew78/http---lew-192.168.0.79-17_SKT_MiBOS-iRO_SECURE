#ifndef _SPI_H_
#define _SPI_H_

#include "hardware.h"

/* -------------------------------------------------------------------------- */
/* Define                                                                     */


/* -------------------------------------------------------------------------- */
/* Structure                                                                  */


/* -------------------------------------------------------------------------- */
/* External Function Definition                                               */
int SPI_Init   ( void );
int SPI_Release( void );

int Get_SPI_ADC( ST_ADC * );

#endif /* _SPI_H_ */
