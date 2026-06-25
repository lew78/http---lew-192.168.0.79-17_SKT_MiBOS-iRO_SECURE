#include "common_header.h"
#include "framework.h"
#include "queue.h"
#include "core_conf.h"
#include "debug.h"
#include "transport.h"

#include <linux/spi/spidev.h>

#include "spi.h"

/*////////////////////////////////////////////////////////////////////////////*/
/* Debug                                                                      */
#define D_TH   ( D_ADC | D2_DEBUG | D1_THREAD )
#define D_FUNC ( D_ADC | D2_DEBUG | D1_FUNC   )
#define D_ERR  ( D_ADC | D2_ERR  )

/*////////////////////////////////////////////////////////////////////////////*/
/* Define                                                                     */

/*////////////////////////////////////////////////////////////////////////////*/
/* Global Variables                                                           */

/*////////////////////////////////////////////////////////////////////////////*/
/* Local Variables                                                            */
static int s_SPI_FD = -1;

/* -------------------------------------------------------------------------- */
/* Local Functions                                                            */

/* -------------------------------------------------------------------------- */
/* Global Functions                                                           */
int SPI_Init( void )
{
	int nReturn = ERR_FAIL;

	INT08U spi_mode = 0;

	/* ---------------------------------------------------------------------- */
	/* ADC Device Driver Open */
	if ( -1 == ( s_SPI_FD = open( TK_DEV_SPIDEV_1, O_RDWR ) ) )
		goto __error_1;

	/* Setup Mode */
	spi_mode = SPI_MODE_0;
	if ( -1 == ioctl( s_SPI_FD , SPI_IOC_WR_MODE , ( unsigned long) &spi_mode ) )
		goto __error_2;

	nReturn = ERR_SUCCESS;

	fw_dbgf( D_FUNC, "Init - Success \n" );
__finally:
	return nReturn;

__error_2:
	fw_dbgf( D_ERR, "A spi mode is not changed.\n" );
	SPI_Release();
__error_1:
	fw_dbgf( D_ERR, "Failed to open the SPI Device [%s] \n", TK_DEV_SPIDEV_1 );
	
	goto __finally;	
	
}

int SPI_Release( void )
{
	/* Close Device File */
	if ( -1 != s_SPI_FD ) { close( s_SPI_FD ); s_SPI_FD = -1; }
		return ERR_FAIL;	

	fw_dbgf( D_FUNC, "Release.\n" );
	
	return ERR_SUCCESS;	
}

/* -------------------------------------------------------------------------- */
/* Global Functions ( Operation )                                             */
int Get_SPI_ADC( ST_ADC * pADC )
{
	int nReturn = ERR_FAIL;

	int nLoop = 0;

	struct spi_ioc_transfer xfer[2];
	
	unsigned char cmd[ 2 ];
	unsigned char rx[ 2 ];

	long value = 0;
	int status = 0;

	memset(xfer, 0, sizeof(xfer) );
	memset(cmd , 0, sizeof(cmd ) );
	memset(rx  , 0, sizeof(rx  ) );	

	if ( NULL == pADC )
		goto __error_1;
		
	if ( -1 == s_SPI_FD )
		goto __error_2;
	

	for ( nLoop = 0; nLoop < ADC_CH_MAX ; nLoop++ )
	{
		cmd[ 0 ] = ((nLoop) << 3);

		xfer[ 0 ].tx_buf = ( unsigned long )&cmd[ 0 ];
		xfer[ 0 ].len = 2;
		xfer[ 1 ].rx_buf = ( unsigned long )&rx[ 0 ];
		xfer[ 1 ].len = 2;    

		status = ioctl( s_SPI_FD , SPI_IOC_MESSAGE(2), xfer ); 
		if ( 0 > status )
		{
			fw_dbgf( D_ERR, "Fail to Read ADC. Chenel( %d ), Status( %d ) \n",
			                nLoop  ,
			                status );
		}
		else
		{
			value = (long)( (rx[ 0 ] << 8) | rx[ 1 ] );

            if( EX_ADC_RESOLUTION <= value )
            {
                value = EX_ADC_RESOLUTION;
            }
            else if ( 0 >= value )
            {
                value = 0;
            }

            pADC->ADC[nLoop] = value;
		}		
	}

	nReturn = ERR_SUCCESS;
	
__finally:	
	
	return nReturn;

__error_2:
	fw_dbgf( D_ERR, "ADC is not intialized. \n" );
	goto __finally;
__error_1:
	fw_dbgf( D_ERR, "Invalid Parameter. \n" );
	goto __finally;	
	
}
