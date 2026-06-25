#include <math.h>
#include "common_header.h"
#include "agent_define.h"
#include "agent_common_header.h"
#include "agent.h"
#include <libfft.h>
#include "hanning.h"

/*////////////////////////////////////////////////////////////////////////////*/
/*////////////////////////////////////////////////////////////////////////////*/
/*////////////////////////////////////////////////////////////////////////////*/
/* -------------------------------------------------------------------------- */
/* Definition                                                                 */
#define LOCAL_AGENT_NAME  "LIBfft"
#define D_ITEM            D_LIB_FFT

/* -------------------------------------------------------------------------- */
// Local Function Define
static int Local_Start( ST_QUEUE **);
static int Local_Stop( void );

/* -------------------------------------------------------------------------- */
// External Function Define
int LIBFft_Setup( ST_QUEUE ** ppQueue)
{
	return Local_Start( ppQueue );
}

int LIBFft_Release( void )
{
	return Local_Stop( );
}

/* -------------------------------------------------------------------------- */
/* Debug                                                                      */
#define D_COM_CK   ( D_ITEM | D2_DEBUG | D1_L0     )
#define D_STS_UP   ( D_ITEM | D2_DEBUG | D1_L1     )
#define D_ANL_ID   ( D_ITEM | D2_DEBUG | D1_L2     )
#define D_TH_CK    ( D_ITEM | D2_DEBUG | D1_L3     )
#define D_SET_CTRL ( D_ITEM | D2_DEBUG | D1_L4     )
#define D_PRO_CK   ( D_ITEM | D2_DEBUG | D1_L5     )
#define D_DN_CK    ( D_ITEM | D2_DEBUG | D1_L6     )
#define D_POLL     ( D_ITEM | D2_DEBUG | D1_L7     )
#define D_TH_ALIVE ( D_ITEM | D2_DEBUG | D1_L13    )
#define D_TH       ( D_ITEM | D2_DEBUG | D1_THREAD )
#define D_INFO     ( D_ITEM | D2_INFO )
#define D_ERR      ( D_ITEM | D2_ERR  )
////////////////////////////////////////////////////////////////////////////////
////////////////////////////////////////////////////////////////////////////////
////////////////////////////////////////////////////////////////////////////////

////////////////////////////////////////////////////////////////////////////////
// Local variables
//#define WRCS_ProtocolCheck_DEBUG_USE
// Queue
static ST_QUEUE * s_pQueue = NULL;

/* -------------------------------------------------------------------------- */
// Internal Functions
/* -------------------------------------------------------------------------- */
static int Release( void )
{
	int nReturn = ERR_FAIL;

	nReturn = ERR_SUCCESS;

	return nReturn;
}

static int Init( ST_QUEUE ** ppQueue )
{
	int nReturn = ERR_FAIL;	
	
	// 1. Queue : Mandatory
	{
		if ( NULL == ppQueue || NULL == *ppQueue )
			goto __error_1;
		s_pQueue = *ppQueue;
	}
	
	nReturn = ERR_SUCCESS;

__finally:
	return nReturn;

__error_1:
    fw_dbgf( D_ERR, LOCAL_AGENT_NAME ": " "Queue is NULL. \n" );
    Release();
    goto __finally;
}

/* -------------------------------------------------------------------------- */
/* External Functions                                                         */
/* -------------------------------------------------------------------------- */
int Local_Start( ST_QUEUE ** ppQueue )
{
    int nReturn = ERR_FAIL;

    // Init
    if ( ERR_FAIL == Init( ppQueue ) )
        goto __error_1;

    nReturn = ERR_SUCCESS;

__finally:
    return nReturn;

__error_1:
    fw_dbgf( D_ERR, LOCAL_AGENT_NAME ": " "Init Error. \n" );
    goto __finally;
}

int Local_Stop( void )
{
    int nReturn = ERR_FAIL;
    
    if ( ERR_FAIL == ( nReturn = Release() ) )
        goto __error_1;

    nReturn = ERR_SUCCESS;

__finally:
    return nReturn;

__error_1:
    fw_dbgf( D_ERR, LOCAL_AGENT_NAME ": " "Failed to call the Release()\n" );
    goto __finally;
}

/*////////////////////////////////////////////////////////////////////////////*/
/*////////////////////////////////////////////////////////////////////////////*/
/* -------------------------------------------------------------------------- */
/* Implement                                                                  */
/* -------------------------------------------------------------------------- */
/*////////////////////////////////////////////////////////////////////////////*/
/*////////////////////////////////////////////////////////////////////////////*/

/* -------------------------------------------------------------------------- */
/* External Variables Definition                                              */

////////////////////////////////////////////////////////////////////////////////

/* -------------------------------------------------------------------------- */
/* Local Variables Definition                                                 */
#define PI						3.141592

#define BUFF_SIZE				4096
//#define BUFF_SIZE				2048
//#define BUFF_SIZE				1024
#if (BUFF_SIZE == 4096)
/*****************************************************************
 * SAMPLE [4096]
 ****************************************************************/
	#define	FFT_POW_OF_2_SIZE		12		// 4096 samples
	#define CUTOFF_VAL				24
	#define DOWN_SAMPLE_CNT			4
	#define RESULT_CAL_CNT_MAX		8
	#define FWD_CUTOFF				614
	#define FWD_DOWNSP_FACTOR		1.64
#elif (BUFF_SIZE == 2048)
/*****************************************************************
 * SAMPLE [2048]
 ****************************************************************/
	#define	FFT_POW_OF_2_SIZE		11		// 1024 samples
	#define CUTOFF_VAL				12
	#define DOWN_SAMPLE_CNT			2
	#define RESULT_CAL_CNT_MAX		4
	#define FWD_CUTOFF				102
	#define FWD_DOWNSP_FACTOR		1.64
#elif (BUFF_SIZE == 1024)
/*****************************************************************
 * SAMPLE [1024]
 ****************************************************************/
	#define	FFT_POW_OF_2_SIZE		10		// 1024 samples
	#define CUTOFF_VAL				6
	#define DOWN_SAMPLE_CNT			1
	#define RESULT_CAL_CNT_MAX		2
#endif


tSpectrum		SpecBase;
COMPLEX	fft_w[FFT_SAMPLE_MAX];

ST_SPECTRUM_DATA spectrum_data = {NULL, 0, 1, 0};
/* -------------------------------------------------------------------------- */
/* Local Functions Pre-Definition                                             */


/* -------------------------------------------------------------------------- */
/* Local Functions Definition                                                 */

/* -------------------------------------------------------------------------- */
/* External Functions Definition                                              */


/* -------------------------------------------------------------------------- */
/* Global Functions                                                           */


void clear_buffer (void)
{
	if (spectrum_data.data != NULL)
	{
		free (spectrum_data.data);
		spectrum_data.data = NULL;
	}

	spectrum_data.size = 0;
	spectrum_data.avg_cnt = 1;
	spectrum_data.data_cnt = 0;

	memset((INT8U *)SpecBase.log_mag, 0, (FFT_SAMPLE_MAX * sizeof(INT16S)));
}

void set_buffer_size (INT32U size)
{
	spectrum_data.size = BOUND(FFT_SAMPLE_MIN, size, FFT_SAMPLE_MAX);
}

void fft_init_buffer (INT32U size)
{
	clear_buffer();

	set_buffer_size(size);
	spectrum_data.data = TK_ALLOC_SAFE( INT16U, spectrum_data.size );	//semgrep	spectrum_data.data = (INT16U *)calloc(spectrum_data.size,  sizeof(INT16U));
}

void fft_clear_buffer ()
{
	if (NULL == spectrum_data.data)
	{
		spectrum_data.data_cnt = 0;
		return;
	}

	memset((char *)spectrum_data.data, 0, sizeof(INT16U) * spectrum_data.size);
	spectrum_data.data_cnt = 0;
}

void fft_add_data(INT8U block_id, INT8U* data)
{
#define _DATA_BLOCK_SIZE	512
	INT16U data_index = 0;
	INT16U cnt = _DATA_BLOCK_SIZE;
	INT16U buffer_index = 0;
	INT16U *pData = NULL;

	off_t offset = 0;
	
	switch (spectrum_data.size)
	{
	case 1024:
		block_id %= 2;
		break;
	case 2048:
		block_id %= 4;
		break;
	case 4096:
		block_id %= 8;
		break;
	default:
		block_id = 0;
		return;
	}

	offset = block_id * _DATA_BLOCK_SIZE;

	if (DebugCheckFunc(DEBUG_3TH_FFT, DEBUG_2ND_TX_ENABLE))
		fw_dbgf(D_INFO, "size=%d, block_id=%d, offset=%d\n", spectrum_data.size, block_id, offset);
	if (offset < spectrum_data.size)
		pData = (INT16U *)(spectrum_data.data + offset);

	if (pData != NULL)
	{
		while (cnt--)
		{
			*((INT8U *)pData + data_index++) = data[buffer_index + 1];
			*((INT8U *)pData + data_index++) = data[buffer_index];
			buffer_index += 2;
		}
	}
}

// return
// -1: err
// 0: normal
// 1: result data ready
INT32S fft_main(ST_SPECTRUM_DATA_PACKET *pData, INT32U len, INT8U *FftData, INT8U *TotalPwr)
{
	INT32S ret = 0;
	struct timeval tv1, tv2;
	int i = 0;
	int forward = FALSE;

	ST_SPECTRUM_DATA_PACKET packet;
	memcpy((INT8U *)&packet, (INT8U *)pData, len);

	if (spectrum_data.size == 0)
		fft_init_buffer(BUFF_SIZE);
 
	if (DebugCheckFunc(DEBUG_3TH_FFT, DEBUG_2ND_TX_ENABLE))
		fw_dbgf(D_INFO, "block id = %d\n", packet.block);

	if (packet.block == 0)
	{
		fft_clear_buffer();
	}

	fft_add_data(packet.block, (INT8U *)packet.data);
	
//	if (packet.block == 7)
	if (++spectrum_data.data_cnt == RESULT_CAL_CNT_MAX)
	{
		spectrum_data.data_cnt = 0;

		//	init
		SpecBase.fft_size 	= FFT_POW_OF_2_SIZE;
		SpecBase.fft_len	= spectrum_data.size;

		gettimeofday(&tv1, NULL);
		//	calc window
		make_blackman();
		init_w_recursive();

		if ((packet.type == 0x0A) || (packet.type == 0x0B) ||
				(packet.type == 0x0E) || (packet.type == 0x0F))
		{
			forward = TRUE;
		}
		else
		{
			forward = FALSE;
		}

		//	fft
		run_fft(forward);
	
		//	average <= FFT 결과 값을 Average 하는 코드 추가.

		gettimeofday(&tv2, NULL);


#if 1
		if (DebugCheckFunc(DEBUG_3TH_FFT, DEBUG_2ND_TX_ENABLE)) 
		{
			fw_dbgf(D_INFO, "Output:\n");
			fw_dbgf(D_INFO, "cal time = %ld us\n", (tv2.tv_sec*1000000 + tv2.tv_usec) - (tv1.tv_sec*1000000 + tv1.tv_usec));
		}

		for (i=0; i<500; i++)
		{
			//fw_dbgf(D_INFO, "%d\n", SpecBase.log_mag[i]);

			if (forward == FALSE)
				FftData[i] = (INT8S)BOUND(-99, SpecBase.log_mag[i], 127);
			else
				FftData[i] = (INT8S)BOUND(-99, SpecBase.log_mag[i] - 180, 127);
			//FftData[i] = SpecBase.log_mag[i];
		}

		TotalPwr[0] = packet.total_power.i;
		TotalPwr[1] = packet.total_power.f;
#endif
#if 0
		for (i=0; i<spectrum_data.size; i++)
		{
			fw_dbgf(D_INFO, "%#04x\n", (INT16S)(*((INT16U *)(spectrum_data.data+i))));
		}
#endif
		if (DebugCheckFunc(DEBUG_3TH_FFT, DEBUG_2ND_TX_ENABLE)) fw_dbgf(D_INFO, "done\n");
			
	}

	return ret;
}

void make_blackman(void)
{
	INT32U	i;
	FP64	Win_Fucn, pi2N;

    // Windowing
	pi2N = ( 2.0 *(double)PI ) /(double)SpecBase.fft_len;

 	for (i=0; i < SpecBase.fft_len; i++)
	{
		Win_Fucn = (0.42 - 0.5 * cos(pi2N * (double)i ) + 0.08 * cos(2.0 * pi2N * (double)i) );	// blackman window
		SpecBase.Windowing[i] = (FP32)(Win_Fucn/32767.);											// multiplied by window
	}
}

void init_w_recursive(void)
{
	INT32S	n, j, le;
	FP64	arg, w_real, w_imag, wrecur_real, wrecur_imag, wtemp_real;
	COMPLEX	*xj;
	
	// n = 2^m = fft length
	n = spectrum_data.size;
	le = n/2;  			//difference between the upper and lower leg indices
	
	// calculate the w values recursively 계산
	arg = PI/le;		 //  PI/le calculation
	w_real = cos(arg);
	wrecur_real = w_real;
	w_imag = -sin(arg);
	wrecur_imag = w_imag;
	
	xj = fft_w;
	for (j = 1 ; j < le ; j++)
	{
		xj->real = (FP32)wrecur_real;
		xj->imag = (FP32)wrecur_imag;
		xj++;
		wtemp_real	= wrecur_real*w_real - wrecur_imag*w_imag;
		wrecur_imag = wrecur_real*w_imag + wrecur_imag*w_real;
		wrecur_real = wtemp_real;
	}
}

void run_fft (int forward)
{
	INT32U	i = 0, j = 0, k = 0;
	FP32	tempflt=0.0;
	INT16S	tempint=-32768;
//	INT16U	*t;
//	INT16S	*signal;
	COMPLEX *samp = NULL;
	FP32	scale1=20.;
	FP32	scale2=0.01;

	samp	= SpecBase.samp_buf;

	// copy input signal to complex array and do the fft
	for(i=0; i<SpecBase.fft_len; i++)	
	{
		//printf ("1spectrum_data.data[%d]\n", (*((INT16S *)(spectrum_data.data + i))));
	
		samp[i].real = (FP32)(*((INT16S *)(spectrum_data.data + i)));
		samp[i].imag = 0;
		
		//printf ("2spectrum_data.data[%f]\n", samp[i].real);
	}

	if (forward == FALSE)
		for(i=0; i<SpecBase.fft_len; i++)	samp[i].real *= SpecBase.Windowing[i];
	else
		for(i=0; i<SpecBase.fft_len; i++)	samp[i].real *= hanning_tbl[i];

	fft(samp, SpecBase.fft_size);

	// find log magnitude and store for output
	if (forward == FALSE)
	{
		for (i=((spectrum_data.size/2)+CUTOFF_VAL), j=0, k=DOWN_SAMPLE_CNT; i<(spectrum_data.size-CUTOFF_VAL); i++)
		{
			tempflt  = samp[i].real * samp[i].real;
			tempflt += samp[i].imag * samp[i].imag;
			tempflt =  (FP32)sqrt((FP64)tempflt);

			tempint = MAX(tempint, (INT16S)(scale1 * log10( (FP64)MAX(tempflt*scale2, 1.e-14))));

			if (--k == 0)
			{
				SpecBase.log_mag[j] += tempint;

				if (spectrum_data.avg_cnt != 1)
					SpecBase.log_mag[j] /= 2;
				j++;
				k = DOWN_SAMPLE_CNT;
				tempint = -32768;
			}
   		 }
	}
	else
	{
		int s_buf[500] = {0,};
		int s_buf_backup[500] = {0,};
		off_t offset = 0;
		off_t offset_old = 0;
		unsigned int data_cnt = 0;

		for (i=0; i<500; i++)
		{
			s_buf_backup[i] = SpecBase.log_mag[i];
		}

//		for (i=((spectrum_data.size/2)+FWD_CUTOFF), j=0, k=0; i<(spectrum_data.size-FWD_CUTOFF); i++)
		for (i=FWD_CUTOFF, j=0, k=0; i<((spectrum_data.size/2)-FWD_CUTOFF); i++)
		{
			tempflt  = samp[i].real * samp[i].real;
			tempflt += samp[i].imag * samp[i].imag;
			tempflt =  (FP32)sqrt((FP64)tempflt);

			tempint = MAX(tempint, (INT16S)(scale1 * log10( (FP64)MAX(tempflt*scale2, 1.e-14))));

			SpecBase.log_mag[j] = tempint;

			if ((offset = (int)((float)j/FWD_DOWNSP_FACTOR)) >= 499)
				offset = 499;

			if (offset != offset_old)
			{
				s_buf[offset_old] /= data_cnt;
				offset_old = offset;
				data_cnt = 0;
			}

			s_buf[offset] += SpecBase.log_mag[j];
			data_cnt++;

//			if (DebugCheckFunc(DEBUG_3TH_FFT, DEBUG_2ND_TX_ENABLE)) fw_dbg(D_INFO, "%ld, ", offset);

			j++;
			tempint = -32768;
		}

		if (data_cnt != 0)
			s_buf[499] /= data_cnt;

		for (i=0; i<500; i++)
		{
			SpecBase.log_mag[i] = s_buf[i] + s_buf_backup[i];

			if (spectrum_data.avg_cnt != 1)
				SpecBase.log_mag[i] /= 2;
		}
	}

	if (DebugCheckFunc(DEBUG_3TH_FFT, DEBUG_2ND_TX_ENABLE)) fw_dbgf(D_INFO, "avg_cnt = %d\n", spectrum_data.avg_cnt);

	if (++spectrum_data.avg_cnt > 10)
		spectrum_data.avg_cnt = 10;
}

void fft(COMPLEX *x, INT32S m)
{
	INT32U 	n = 0;            // length of fft stored for future

	COMPLEX u, temp, tm;
	COMPLEX *xi, *xip, *xj, *wptr;

	INT32U	le = 0, i = 0, l = 0, j = 0, k = 0, windex = 0;
//	FP32	arg = 0, w_real = 0, w_imag = 0, wrecur_real = 0, wrecur_imag = 0, wtemp_real = 0;

	if(NULL==x) return;

	// start fft
	n	= SpecBase.fft_len;
	le	= SpecBase.fft_len;
	windex 	= 1;

	for (l = 0 ; l < m ; l++)
	{
		le = le>>1;
		// first iteration with no multiplies
		for(i = 0 ; i < n ; i = i + (le<<1))
		{
			xi = x + i;
			xip = xi + le;
			temp.real = xi->real + xip->real;
			temp.imag = xi->imag + xip->imag;
			xip->real = xi->real - xip->real;
			xip->imag = xi->imag - xip->imag;
			*xi = temp;
		}
		
		// remaining iterations use stored w
		wptr = fft_w + windex - 1;
		for (j = 1 ; j < le ; j++)
		{
			u = *wptr;
			for (i = j ; i < n ; i = i + (le<<1))
			{
				xi = x + i;
				xip = xi + le;
				temp.real 	= xi->real + xip->real;
				temp.imag 	= xi->imag + xip->imag;
				tm.real 	= xi->real - xip->real;
				tm.imag 	= xi->imag - xip->imag;
				xip->real 	= tm.real*u.real - tm.imag*u.imag;
				xip->imag 	= tm.real*u.imag + tm.imag*u.real;
				*xi = temp;
			}
			wptr = wptr + windex;
		}
		windex = windex<<1;
	}

//	OSTimeDlyHMSM(0,0,0,10);

	// rearrange data by bit reversing
	j = 0;
	for (i = 1 ; i < (n-1) ; i++)
	{
		k = n>>1;
		while(k <= j)
		{
			j = j - k;
			k = k>>1;
		}
		j = j + k;
		if (i < j)
		{
			xi = x + i;
			xj = x + j;
			temp = *xj;
			*xj = *xi;
			*xi = temp;
		}
	}
}


