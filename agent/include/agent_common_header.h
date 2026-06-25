#ifndef _AGENT_COMMON_HEADER_H_
#define _AGENT_COMMON_HEADER_H_

#include "framework_define.h"
#include "framework_conf.h"
#include "queue.h"
#include "hardware.h"
#include "gpio.h"
#include "update.h"
#include "debug.h"
#include "transport.h"
#include "node_table.h"
#include "netconf.h"
#include "queue.h"
#include "at24.h"
#include "gpio_expander.h"

/* -------------------------------------------------------------------------- */
/* Agents                                                                     */
#include "protocol.h"
#include "aidlen.h"
#include "struct_e2prom.h"
#include "struct_main.h"
#include "struct_amp.h"
#include "struct_odu.h"
#include "struct_psu.h"
#include "struct_broadcast.h"
#include "struct_system.h"

/* -------------------------------------------------------------------------- */
/* Agent Interface                                                            */
#include "agent_interface.h"

/* -------------------------------------------------------------------------- */
// FFT
// Edit by Jeonghyeon Kim. (salmonpeel@gmail.com)
/* -------------------------------------------------------------------------- */
#include "libfft.h"

/* -------------------------------------------------------------------------- */
/* External Functions                                                         */

/* System */
int System_Start       			( ST_QUEUE **, ST_Function_Table ** );
int System_Stop        			( void   );
int System_Stop_Signal 			( void   );

/* GUI */
int GUI_Start          			( ST_QUEUE **, ST_Function_Table ** );
int GUI_Stop           			( void   );
int GUI_Stop_Signal    			( void   );

/* Alarm */
int Alarm_Start					( ST_QUEUE **, ST_Function_Table ** );
int Alarm_Stop					( void   );
int Alarm_Stop_Signal			( void   );

/* AddOn_Digital */
int AddOn_Digital_Start			( ST_QUEUE **, ST_Function_Table ** );
int AddOn_Digital_Stop			( void   );
int AddOn_Digital_Stop_Signal	( void   );

/* AddOn_RCU */
int AddOn_RCU_Start      		( ST_QUEUE **, ST_Function_Table ** );
int AddOn_RCU_Stop       		( void   );
int AddOn_RCU_Stop_Signal		( void   );

/* AMP_MIMO */
int AMP_MIMO_Start			    ( ST_QUEUE **, ST_Function_Table ** );
int AMP_MIMO_Stop			    ( void   );
int AMP_MIMO_Stop_Signal	    ( void   );

/* AMP_SISO */
int AMP_SISO_Start              ( ST_QUEUE **, ST_Function_Table ** );
int AMP_SISO_Stop               ( void   );
int AMP_SISO_Stop_Signal        ( void   );

/* IRO_DIG_MIMO */
int IRO_DIG_MIMO_Start			( ST_QUEUE **, ST_Function_Table ** );
int IRO_DIG_MIMO_Stop			( void   );
int IRO_DIG_MIMO_Stop_Signal	( void   );

/* PSU */
int PSU_Start                   ( ST_QUEUE **, ST_Function_Table ** );
int PSU_Stop                    ( void   );
int PSU_Stop_Signal             ( void   );

/* ODU */
int ODU_Start          			( ST_QUEUE **, ST_Function_Table ** );
int ODU_Stop          			( void   );
int ODU_Stop_Signal    			( void   );

/* QRO_Digital */
int QRO_Digital_Start			( ST_QUEUE **, ST_Function_Table ** );
int QRO_Digital_Stop			( void   );
int QRO_Digital_Stop_Signal			( void   );

/* QRO_RCU */
int QRO_RCU_Start      			( ST_QUEUE **, ST_Function_Table ** );
int QRO_RCU_Stop       			( void   );
int QRO_RCU_Stop_Signal			( void   );

/* UpNode */
int UpNode_Start           		( ST_QUEUE **, ST_Function_Table ** );
int UpNode_Stop            		( void   );
int UpNode_Stop_Signal     		( void   );

/* VFD */
int VFD_Start         			( ST_QUEUE **, ST_Function_Table ** );
int VFD_Stop           			( void   );
int VFD_Stop_Signal    			( void   );

/* Compress_Download */
int Compress_Download_Start      ( ST_QUEUE **, ST_Function_Table ** );
int Compress_Download_Stop       ( void   );
int Compress_Download_Stop_Signal( void   );
/* ----------------------------------------------------------- */
/* Not Agent ( Simple Functioin Implementation )               */
/* ----------------------------------------------------------- */
/* Protocol */
int LIBProtocol_Setup  ( ST_QUEUE ** );
int LIBProtocol_Release( void   );

/* DataTime */
int LIBDatetime_Setup  ( ST_QUEUE ** );
int LIBDatetime_Release( void   );

/* Database */
int LIBDatabase_Setup  ( ST_QUEUE ** );
int LIBDatabase_Release( void   );

/* Download */
int LIBDownload_Setup  ( ST_QUEUE ** );
int LIBDownload_Release( void   );

/* System */
int LIBSystem_Setup    ( ST_QUEUE ** );
int LIBSystem_Release  ( void   );

/* VFD */
int LIBVfd_Setup       ( ST_QUEUE ** );
int LIBVfd_Release     ( void   );

/* FFT */
int LIBFft_Setup       ( ST_QUEUE ** );
int LIBFft_Release     ( void   );

#endif /* _AGENT_COMMON_HEADER_H_ */
