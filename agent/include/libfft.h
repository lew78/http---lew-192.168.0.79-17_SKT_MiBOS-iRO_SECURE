#ifndef _FFT_H_
#define _FFT_H_

/* -------------------------------------------------------------------------- */
/* Define                                                                     */
#define _GNU_SOURCE
#define ___USE_XOPEN2K

/* -------------------------------------------------------------------------- */
/* Structure                                                                  */

#define FFT_SAMPLE_MIN			1024
#define	FFT_SAMPLE_MAX			4096

#define FFT_PACKET_DATA_CHUNK_SIZE	1024

typedef struct __Real {
	INT8S i;
	INT8S f;
} __attribute__((packed)) REAL;

typedef struct __SpectrumSampleDataPacket {
	INT8U	type;
	INT8U	block;
	INT8U	data[FFT_PACKET_DATA_CHUNK_SIZE];
	REAL	total_power;
} __attribute__((packed)) ST_SPECTRUM_DATA_PACKET;

typedef struct __SpectrumData {
	INT16U *data;
	INT32U	size;
	INT8U	avg_cnt;
	INT8U	data_cnt;
} __attribute__((packed)) ST_SPECTRUM_DATA;

typedef struct {
    FP32 real, imag;
} __attribute__((packed)) COMPLEX;

typedef struct {
	
	//	fft info
	INT16U		fft_ch;
	INT32U		device_id;
	INT32S		fft_size;
	INT32S		fft_len;
	INT32U		fft_save_pos;

	FP32		Windowing[FFT_SAMPLE_MAX];
	COMPLEX		samp_buf[FFT_SAMPLE_MAX];
	INT16U		samp_fpga[FFT_SAMPLE_MAX];
	INT16U		samp_fpga2[FFT_SAMPLE_MAX];
	INT16S		log_mag[FFT_SAMPLE_MAX];
	
	INT32U		fft_start_time;
	INT32U		fft_end_time;

//	t_avg_fft	fft_result[6];

} __attribute__((packed)) tSpectrum;
/* -------------------------------------------------------------------------- */
/* External Function Definition                                               */


/* -------------------------------------------------------------------------- */
/* External Functions Definition                                              */


/* -------------------------------------------------------------------------- */
/* Global Functions                                                           */

void clear_buffer (void);
void set_buffer_size (INT32U size);
void fft_init_buffer (INT32U size);
void fft_clear_buffer (void);
void fft_add_data(INT8U block_id, INT8U* data);
INT32S fft_main(ST_SPECTRUM_DATA_PACKET *pData, INT32U len, INT8U *FftData, INT8U *TotalPwr);
void make_blackman(void);
void init_w_recursive(void);
void run_fft (int forward);
void fft(COMPLEX *x, INT32S m);

#endif /* _FFT_H_ */
