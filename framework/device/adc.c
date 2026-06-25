#include "common_header.h"
#include "framework.h"
#include "queue.h"
#include "core_conf.h"
#include "debug.h"
#include "transport.h"

/*////////////////////////////////////////////////////////////////////////////*/
/* Debug                                                                      */
#define D_TH   ( D_ADC | D2_DEBUG | D1_THREAD )
#define D_FUNC ( D_ADC | D2_DEBUG | D1_FUNC   )
#define D_ERR  ( D_ADC | D2_ERR  )

/*////////////////////////////////////////////////////////////////////////////*/
/* Define                                                                     */
#define ADC_REQUEST     _IOW( 'I', 1, int )
#define ADC_READ        _IOW( 'I', 2, int )
#define ADC_FREE        _IOR( 'I', 3, int )

/*////////////////////////////////////////////////////////////////////////////*/
/* Global Variables                                                           */

/*////////////////////////////////////////////////////////////////////////////*/
/* Local Variables                                                            */
static FILE * s_ADC_FD[ADC_CH_MAX] = { NULL, };

/* -------------------------------------------------------------------------- */
/* Local Functions                                                            */
int ADC_Init( void )
{
	int nReturn = ERR_FAIL;
	int nLoop = 0;

	char device_name[ 100 ];

	/* ---------------------------------------------------------------------- */
	/* ADC Device Open                                                        */
	for ( nLoop = 0; nLoop < ADC_CH_MAX ; nLoop++ )
	{
		snprintf( device_name, sizeof(device_name), TK_DEV_ADC, nLoop );	//semgrep	sprintf( device_name, TK_DEV_ADC, nLoop );

		if ( NULL == ( s_ADC_FD[nLoop] = fopen( device_name, "r" ) ) )
			goto __error_1;	
	}

	nReturn = ERR_SUCCESS;

	fw_dbgf( D_FUNC, "Init - Success \n" );
__finally:
	return nReturn;

__error_1:
	fw_dbgf( D_ERR, "Failed to open the ADC Device [%s] \n", TK_DEV_ADC );
	
	goto __finally;	
	
}

int ADC_Release( void )
{
	int nLoop = 0;
	
	/* Close Device */
	for ( nLoop = 0; nLoop < ADC_CH_MAX ; nLoop++ )
	{
		if ( NULL != s_ADC_FD[nLoop] )
		{
			fclose( s_ADC_FD[nLoop] ); s_ADC_FD[nLoop] = NULL;
		}
	}

	fw_dbgf( D_FUNC, "Release.\n" );
	
	return ERR_SUCCESS;	
}

/* -------------------------------------------------------------------------- */
/* Global Functions                                                           */
int Get_ADC( ST_ADC * pADC )
{
	int nReturn = ERR_FAIL;
	int nLoop = 0;
	
    char value[10];

	if ( NULL == pADC )
		goto __error_1;
		
	for ( nLoop = 0; nLoop < ADC_CH_MAX ; nLoop++ )
	{
		if ( NULL == s_ADC_FD[nLoop] )
			goto __error_2;

		memset( value, 0, 10 );
		fread( &value, 9, 9, s_ADC_FD[nLoop]);
		fseek( s_ADC_FD[nLoop], 0, SEEK_SET);

		pADC->ADC[nLoop] = strtol( value, NULL, 0 );

        if( EX_ADC_RESOLUTION <= pADC->ADC[nLoop] )
        {
            pADC->ADC[nLoop] = EX_ADC_RESOLUTION;
        }
        else if ( 0 >= pADC->ADC[nLoop] )
        {
            pADC->ADC[nLoop] = 0;
        }		
#if 0 /* For Debug */
		fw_dbgf( D_INFO, "ADC-[%d] %li\n", nLoop, pADC->ADC[nLoop] );
#endif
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
