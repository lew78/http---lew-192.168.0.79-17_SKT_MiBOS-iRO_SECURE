#ifndef _RTC_H_
#define _RTC_H_

#include "hardware.h"

/* -------------------------------------------------------------------------- */
/* Define                                                                     */


/* -------------------------------------------------------------------------- */
/* Structure                                                                  */


/* -------------------------------------------------------------------------- */
/* External Function Definition                                               */
int RTC_Init   ( void );
int RTC_Release( void );

int systohc (void);

#endif /* _RTC_H_ */
