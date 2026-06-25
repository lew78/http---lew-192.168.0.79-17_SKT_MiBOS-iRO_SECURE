#ifndef _GPIO_H_
#define _GPIO_H_

#include "hardware.h"

/* -------------------------------------------------------------------------- */
/* Define                                                                     */


/* -------------------------------------------------------------------------- */
/* Structure                                                                  */


/* -------------------------------------------------------------------------- */
/* External Function Definition                                               */
int GPIO_Start      ( ST_Function_Table ** );
int GPIO_Stop       ( void   );
int GPIO_Stop_Signal( void   );

int GPIO_Test_Start ( void );
int GPIO_Test_Stop  ( void );

/* Command */
int Get_GPIO( E_GPIO_ID );
int Set_GPIO( E_GPIO_ID , E_GPIO_LEVEL );

E_GPIO_DIRECTION Get_Direction( E_GPIO_ID );
int Set_Direction( E_GPIO_ID, E_GPIO_DIRECTION, E_GPIO_LEVEL );

#if GPIO_ENABLE_TX_LED
int Set_TX_Blink( void );
#endif

#if GPIO_ENABLE_RX_LED
int Set_RX_Blink( void );
#endif

#endif /* _GPIO_H_ */
