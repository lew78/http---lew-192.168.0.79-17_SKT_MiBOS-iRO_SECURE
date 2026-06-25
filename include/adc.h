#ifndef _ADC_H_
#define _ADC_H_

#include "hardware.h"

/* -------------------------------------------------------------------------- */
/* Define                                                                     */


/* -------------------------------------------------------------------------- */
/* Structure                                                                  */


/* -------------------------------------------------------------------------- */
/* External Function Definition                                               */
int ADC_Init   ( void );
int ADC_Release( void );

int Get_ADC( ST_ADC * );

#endif /* _ADC_H_ */
