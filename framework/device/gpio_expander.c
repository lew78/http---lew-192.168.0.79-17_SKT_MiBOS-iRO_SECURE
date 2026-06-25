#include "common_header.h"
#include "framework.h"
#include "queue.h"
#include "core_conf.h"
#include "debug.h"
#include "transport.h"

#include <linux/i2c.h> 
#include <linux/i2c-dev.h>

#include "gpio_expander.h"

/*////////////////////////////////////////////////////////////////////////////*/
/* Debug                                                                      */
#define D_TH   ( D_INTERFACE | D2_DEBUG | D1_THREAD )
#define D_FUNC ( D_INTERFACE | D2_DEBUG | D1_FUNC   )
#define D_ERR  ( D_INTERFACE | D2_ERR  )
#define D_INFO ( D_INTERFACE | D2_INFO )

/*////////////////////////////////////////////////////////////////////////////*/
/* Define                                                                     */

/*////////////////////////////////////////////////////////////////////////////*/
/* Global Variables                                                           */

/*////////////////////////////////////////////////////////////////////////////*/
/* Local Variables                                                            */
static int   s_PCA9534_FD = -1;
static INT8U s_PIN_IO     = 0xFF; /* Initial Value */
static INT8U s_PIN_MODE   = 0x0C; /* Initial Mode */ //0: Output, 1: Input

/* -------------------------------------------------------------------------- */
/* Global Functions                                                           */
int GPIO_Expander_Init( void )
{
	int nReturn = ERR_FAIL;
	
    INT8U outbuf[2];
    struct i2c_rdwr_ioctl_data packets;
    struct i2c_msg messages[1];

	/* ---------------------------------------- */
	/* I2C Device Open                          */
	if ( -1 == ( s_PCA9534_FD = open( TK_DEV_GPIO_EXPANDER, O_RDWR ) ) )
		goto __error_1;

	/* Setup Mode */
    messages[0].addr  = EXPANDER_SLAVE_ID;
    messages[0].flags = 0                ;
    messages[0].len   = sizeof(outbuf)   ;
    messages[0].buf   = outbuf           ;

    outbuf[0] = 0x03      ; /* Configuration Register */
    outbuf[1] = s_PIN_MODE; /* Init Mode              */

    packets.msgs  = messages;
    packets.nmsgs = 1;
    
    if ( 0 > ioctl(s_PCA9534_FD, I2C_RDWR, &packets) )
        goto __error_2;

	/* Write Initial Value */
    Expander_Write( s_PIN_IO, EPD_MASK_OVERWRITE );

	nReturn = ERR_SUCCESS;
	
	fw_dbgf( D_FUNC, "Init - Success \n" );
	
__finally:
	return nReturn;

__error_2:
	fw_dbgf( D_ERR, "Failed to write the PCA9534 Device [%s] \n",
					TK_DEV_GPIO_EXPANDER );	
	goto __finally;	
__error_1:
	fw_dbgf( D_ERR, "Failed to open the PCA9534 Device [%s] \n",
					TK_DEV_GPIO_EXPANDER );	
	goto __finally;	
	
}

int GPIO_Expander_Release( void )
{
	if ( -1 != s_PCA9534_FD ) { close( s_PCA9534_FD ); s_PCA9534_FD = -1; }

	fw_dbgf( D_FUNC, "Release.\n" );
	
	return ERR_SUCCESS;	
}

/* -------------------------------------------------------------------------- */
/* Global Functions ( Operation )                                             */
int Expander_Write( /* INT */ INT8U EPD_IO, /* INT */ int mask_mode )
{
	int nReturn = ERR_FAIL;
	
    INT8U outbuf[2];
    struct i2c_rdwr_ioctl_data packets;
    struct i2c_msg messages[1];

	if ( 0 > s_PCA9534_FD )
		goto __error_1;
		
    messages[0].addr  = EXPANDER_SLAVE_ID;
    messages[0].flags = 0                ;
    messages[0].len   = sizeof(outbuf)   ;
    messages[0].buf   = outbuf           ;

    /* The first byte indicates which register we'll write */
    outbuf[0] = 0x01;

    /* 
     * The second byte indicates the value to write.  Note that for many
     * devices, we can write multiple, sequential registers at once by
     * simply making outbuf bigger.
     */

    outbuf[1] = s_PIN_IO;

    if ( EPD_MASK_LOW == mask_mode )
		outbuf[1] &= ~EPD_IO;
    else if ( EPD_MASK_HIGH == mask_mode )
		outbuf[1] |= EPD_IO;
    else if ( EPD_MASK_OVERWRITE == mask_mode )
		outbuf[1] = EPD_IO;
    else
    	goto __error_2;

    /* Transfer the i2c packets to the kernel and verify it worked */
    packets.msgs  = messages;
    packets.nmsgs = 1;
    
    if ( 0 > ioctl(s_PCA9534_FD, I2C_RDWR, &packets) )
    	goto __error_3;

    s_PIN_IO = outbuf[1];

	nReturn = ERR_SUCCESS;

__finally:
	return nReturn;

__error_3:
	fw_dbgf( D_ERR, "Failed to write the PCA9534 Device [%s] \n",
					TK_DEV_GPIO_EXPANDER);	
	goto __finally;	
__error_2:
	fw_dbgf( D_ERR, "Not Support Mode [%s] \n",
					TK_DEV_GPIO_EXPANDER );	
	goto __finally;	
__error_1:
	fw_dbgf( D_ERR, "Device [%s] is not opened. \n",
					TK_DEV_GPIO_EXPANDER );	
	goto __finally;	
}

INT8U Expander_Read( /* INT */ INT8U extIO )
{
	int nReturn = ERR_FAIL;
	INT8U Data = 0x00;

	if ( ERR_FAIL == ( nReturn = Expander_Read_p( &Data ) ) )
		Data = 0x00;

	return (Data & extIO) > 0?1:0;
}

INT8U Expander_Read_a( void )
{
	int nReturn = ERR_FAIL;
	INT8U Data = 0x00;

	if ( ERR_FAIL == ( nReturn = Expander_Read_p( &Data ) ) )
		Data = 0x00;

	return Data;
}

int Expander_Read_p( /* OUT */ INT8U * Data )
{
	int nReturn = ERR_FAIL;
	
    INT8U inbuf ;
    INT8U outbuf;
    struct i2c_rdwr_ioctl_data packets;
    struct i2c_msg messages[2];

	if ( 0 > s_PCA9534_FD )
		goto __error_1;

    /*
     * In order to read a register, we first do a "dummy write" by writing
     * 0 bytes to the register we want to read from.  This is similar to
     * the packet in set_i2c_register, except it's 1 byte rather than 2.
     */
    outbuf = 0x00;
    messages[0].addr  = EXPANDER_SLAVE_ID;
    messages[0].flags = 0                ;
    messages[0].len   = sizeof(outbuf)   ;
    messages[0].buf   = &outbuf          ;

    /* The data will get returned in this structure */
    messages[1].addr  = EXPANDER_SLAVE_ID;
    messages[1].flags = I2C_M_RD         ; /* | I2C_M_NOSTART*/
    messages[1].len   = sizeof(inbuf)    ;
    messages[1].buf   = &inbuf           ;

    /* Send the request to the kernel and get the result back */
    packets.msgs      = messages;
    packets.nmsgs     = 2       ;
    
    if( 0 > ioctl(s_PCA9534_FD, I2C_RDWR, &packets) ) {    	
        goto __error_2;
    }

	/* Backup */
    s_PIN_IO = *Data = inbuf;

    nReturn = ERR_SUCCESS;

__finally:
	return nReturn;

__error_2:
	fw_dbgf( D_ERR, "Device [%s] 2C_RDWR errno[%d : %s] \n",
					TK_DEV_GPIO_EXPANDER,
					errno               ,
					strerror(errno)     );	
	goto __finally;	
__error_1:
	fw_dbgf( D_ERR, "Device [%s] is not opened. \n",
					TK_DEV_GPIO_EXPANDER );	
	goto __finally;	
}
