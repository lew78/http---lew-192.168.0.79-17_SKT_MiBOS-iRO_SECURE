#ifndef _GPIO_EXPANDER_H_
#define _GPIO_EXPANDER_H_

#include "hardware.h"

/* -------------------------------------------------------------------------- */
/* Define                                                                     */
#define EXPANDER_SLAVE_ID 0x20 /* I2C Slave ID */

#define EPD_IO_0 0x01 /* Bit 0 */
#define EPD_IO_1 0x02
#define EPD_IO_2 0x04
#define EPD_IO_3 0x08
#define EPD_IO_4 0x10
#define EPD_IO_5 0x20
#define EPD_IO_6 0x40
#define EPD_IO_7 0x80 /* Bit 7 */

#define EPD_MASK_LOW       0x00 /* Mask LOW  */
#define EPD_MASK_HIGH      0x01 /* Mask HIGH */
#define EPD_MASK_OVERWRITE 0xFF /* OverWrite */

/* -------------------------------------------------------------------------- */
/* Structure                                                                  */


/* -------------------------------------------------------------------------- */
/* External Function Definition                                               */
int GPIO_Expander_Init   ( void );
int GPIO_Expander_Release( void );

int   Expander_Write ( /* IN */ INT8U, int );
INT8U Expander_Read  ( /* IN */ INT8U );
INT8U Expander_Read_a( void );
/* This function returns a value through output parameter */
int   Expander_Read_p( /* OUT */ INT8U * );

#endif /* _GPIO_EXPANDER_H_ */
