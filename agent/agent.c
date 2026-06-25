#include "common_header.h"
#include "agent_define.h"
#include "agent_common_header.h"

#include "libsemaphore.h"

#include "framework.h"
#include "framework_conf.h"

#include "agent.h"

/*////////////////////////////////////////////////////////////////////////////*/
/* Debug                                                                      */
#define D_ITEM D_AGENT

#define D_FUNC ( D_ITEM | D2_DEBUG | D1_FUNC )
#define D_INFO ( D_ITEM | D2_INFO )
#define D_ERR  ( D_ITEM | D2_ERR )

/*////////////////////////////////////////////////////////////////////////////*/
/* Define                                                                     */
#define SNMP_USE

/*////////////////////////////////////////////////////////////////////////////*/
/* Global Variables                                                           */

/* ######################################## */
/* Agent Definition */
/* ######################################## */
/* Global Memory Definition */
















/*////////////////////////////////////////////////////////////////////////////*/
/* Local Variables                                                            */
/* Queue */
static ST_QUEUE * s_queue = NULL;

/* Framework command Function */
static ST_Command_Table * s_Command_table = NULL;

/* Semaphore */
static sem_t * s_Agent_Sem = NULL;

/* -------------------------------------------------------------------------- */
/* Local Function Define                                                      */

/* -------------------------------------------------------------------------- */
/* Global Functions                                                           */
static int Agent_Release( );

static int Agent_Init( ST_QUEUE ** ppQueue, ST_Function_Table ** func_table )
{
	int nReturn = ERR_FAIL;

    /* ---------------------------------------- */
    /* Semaphore Init for agent                 */
    /* ---------------------------------------- */
	if ( NULL == ( s_Agent_Sem = create_sem( "agent" ) ) )
		goto __error_1;		
    
    /* ---------------------------------------- */
    /* Global Memory Init                       */
    /* ---------------------------------------- */
	if ( ERR_FAIL == alloc_Memory_Root() )
		goto __error_2;
	
    /* ---------------------------------------- */
    /* Setup a queue                            */
    /* ---------------------------------------- */
	s_queue = *ppQueue;

    /* ---------------------------------------- */
    /* Agent start & Function Table Init        */
    /* ---------------------------------------- */
	if ( NULL == func_table || NULL == *func_table )
		goto __error_3;

    /* ######################################## */
    /* Agent Library Start                      */
    /* ######################################## */
#if 1

#if 1 /* LIB Database */
		if ( ERR_FAIL == ( nReturn = LIBDatabase_Setup( &s_queue ) ) )
			goto __error_4;
#endif
#if 1 /* LIB Datetime */
		if ( ERR_FAIL == ( nReturn = LIBDatetime_Setup( &s_queue ) ) )
			goto __error_4;
#endif
#if 1 /* LIB Download */
		if ( ERR_FAIL == ( nReturn = LIBDownload_Setup( &s_queue ) ) )
			goto __error_4;
#endif
#if 1 /* LIB System */
		if ( ERR_FAIL == ( nReturn = LIBSystem_Setup  ( &s_queue ) ) )
			goto __error_4;
#endif
#if 1 /* LIB Protocol */
		if ( ERR_FAIL == ( nReturn = LIBProtocol_Setup( &s_queue ) ) )
			goto __error_4;
#endif
#if 1 /* LIB Vfd */
		if ( ERR_FAIL == ( nReturn = LIBVfd_Setup( &s_queue ) ) )
			goto __error_4;
#endif
#if 1 /* LIB Fft */	
		if ( ERR_FAIL == ( nReturn = LIBFft_Setup( &s_queue ) ) )
			goto __error_4;			
#endif

#endif /* Agent Library Start */
			
	/* ######################################## */		
	/* Agents Start                             */
	/* ######################################## */
#if 1

#if 1 /* System */
        if ( ERR_FAIL == ( nReturn = System_Start       ( &s_queue, func_table ) ) )
            goto __error_5;
#endif
#if 1 /* GUI */        
        if ( ERR_FAIL == ( nReturn = GUI_Start          ( &s_queue, func_table ) ) )
            goto __error_5;
#endif
#if 1 /* Alarm */        
        if ( ERR_FAIL == ( nReturn = Alarm_Start        ( &s_queue, func_table ) ) )
            goto __error_5;
#endif
#if 1 /* AddOn_Digital */
        if ( ERR_FAIL == ( nReturn = AddOn_Digital_Start( &s_queue, func_table ) ) )
            goto __error_5;
#endif
#if 1 /* AddOn_RCU */
        if ( ERR_FAIL == ( nReturn = AddOn_RCU_Start    ( &s_queue, func_table ) ) )
            goto __error_5;
#endif
#if 1 /* AMP_MIMO */
        if ( ERR_FAIL == ( nReturn = AMP_MIMO_Start ( &s_queue, func_table ) ) )
            goto __error_5;
#endif
#if 1 /* AMP_SISO */
        if ( ERR_FAIL == ( nReturn = AMP_SISO_Start ( &s_queue, func_table ) ) )
            goto __error_5;
#endif
#if 1 /* IRO_DIG_MIMO */
        if ( ERR_FAIL == ( nReturn = IRO_DIG_MIMO_Start ( &s_queue, func_table ) ) )
            goto __error_5;
#endif
#if 1 /* PSU */
        if ( ERR_FAIL == ( nReturn = PSU_Start          ( &s_queue, func_table ) ) )
            goto __error_5;
#endif
#if 1 /* ODU */
        if ( ERR_FAIL == ( nReturn = ODU_Start          ( &s_queue, func_table ) ) )
            goto __error_5;
#endif
#if 1 /* QRO_Digital */
        if ( ERR_FAIL == ( nReturn = QRO_Digital_Start  ( &s_queue, func_table ) ) )
            goto __error_5;
#endif
#if 1 /* QRO_RCU */
        if ( ERR_FAIL == ( nReturn = QRO_RCU_Start      ( &s_queue, func_table ) ) )
            goto __error_5;
#endif
#if 1 /* UpNode */
        if ( ERR_FAIL == ( nReturn = UpNode_Start       ( &s_queue, func_table ) ) )
            goto __error_5;
#endif
#if 1 /* Compress_Download */
		if ( ERR_FAIL == ( nReturn = Compress_Download_Start( &s_queue, func_table ) ) )
			goto __error_4;
#endif
#if 1 /* VFD */
        if ( ERR_FAIL == ( nReturn = VFD_Start          ( &s_queue, func_table ) ) )
            goto __error_5;
#endif

#endif /* Agent Start */

#if 1
	fw_dbg( D_INFO, "BootCount : [ %d ] \n", getBootCount() );
	
	/* Reset BootCount to '0' */
	ResetBootCount();	
#endif

	nReturn = ERR_SUCCESS;

__finally:
	return nReturn;
__error_5:
	fw_dbgf( D_ERR, "Error : Start agents. \n" );
	goto __clear;
__error_4:
	fw_dbgf( D_ERR, "Error : Start agent libaray. \n" );
	goto __clear;
__error_3:
	fw_dbgf( D_ERR, "Error : Init a funtion table \n" );
	goto __clear;
__error_2:
	fw_dbgf( D_ERR, "Error : Global Memory Init \n" );
	goto __clear;
__error_1:
	fw_dbgf( D_ERR, "Error : Semaphore Init \n" );
	goto __clear;

__clear:
	Agent_Release( );	
	goto __finally;	
}

static int Agent_Release( )
{
	int nReturn = ERR_FAIL;

	/* ######################################## */
	/* Agent Stop                               */
	/* ######################################## */
#if 1 /* Agent Stop */

	/* VFD */
	nReturn = VFD_Stop( );

	/* UpNode */
	nReturn = UpNode_Stop( );

	/* QRO_RCU */
	nReturn = QRO_RCU_Stop( );
	
	/* QRO_Digital */
	nReturn = QRO_Digital_Stop( );

	/* ODU */
	nReturn = ODU_Stop( );

	/* PSU */
	nReturn = PSU_Stop( );

	/* IRO_DIG_MIMO */
	nReturn = IRO_DIG_MIMO_Stop( );

	/* AMP_SISO */
	nReturn = AMP_SISO_Stop( );

	/* AMP_MIMO */
	nReturn = AMP_MIMO_Stop( );

	/* AddOn_RCU */
	nReturn = AddOn_RCU_Stop( );

	/* AddOn_Digital */
	nReturn = AddOn_Digital_Stop( );

	/* Alarm */
	nReturn = Alarm_Stop( );
	
	/* GUI */
	nReturn = GUI_Stop( );

	/* System */
	nReturn = System_Stop( );

	/* Compress_Download */
	nReturn = Compress_Download_Stop( );
	
#endif /* Agent Stop */

	/* ######################################## */
	/* Agent Library Stop                       */
	/* ######################################## */
#if 1 /* Agent Library Stop */
	/* Protocol */
	nReturn = LIBProtocol_Release( );

	/* System */
	nReturn = LIBSystem_Release( );

	/* Download */
	nReturn = LIBDownload_Release( );

	/* Datetime */
	nReturn = LIBDatetime_Release( );

	/* Database */
	nReturn = LIBDatabase_Release( );
#if 1
	/* FFT */
	nReturn = LIBFft_Release( );
#endif
#if 1
	/* Vfd */
	nReturn = LIBVfd_Release( );
#endif

#endif /* Agent Library Stop */

	/* Backup Configuration Files */
	config_backup_all();

	/* ---------------------------------------- */
	/* Release Global Semaphore & Memory        */
	/* ---------------------------------------- */	
	if ( NULL != s_Agent_Sem ) destroy_sem( s_Agent_Sem );
	
	free_Memory_Root();

	nReturn = ERR_SUCCESS;

	return nReturn;
}

int Agent_Start( ST_QUEUE ** ppQueue, ST_Function_Table ** func_table, ST_Command_Table * command )
{
	int nReturn = ERR_FAIL;

	fw_dbgf( D_FUNC, "Start \n" );

	/* Framework Callback Table */
	s_Command_table = command;

	/* ---------------------------------------- */
	/* Initialization */
	nReturn = Agent_Init( ppQueue, func_table );

	fw_dbgf( D_FUNC, "End - Success \n" );

	return nReturn;
}

int Agent_Stop( void )
{
	int nReturn = ERR_FAIL;
	
	nReturn = Agent_Release( );

	fw_dbgf( D_FUNC, "End. \n" );	

	return nReturn;
}

int Agent_Stop_Signal( )
{
	/* ######################################## */
	/* Agent Stop Signal                        */
	/* ######################################## */	

#if 1
//	/* System */
	System_Stop_Signal( );

	/* VFD */
	VFD_Stop_Signal( );

	/* UpNode */
	UpNode_Stop_Signal( );

	/* QRO_RCU */
	QRO_RCU_Stop_Signal( );
	
	/* QRO_Digital */
	QRO_Digital_Stop_Signal( );

	/* ODU */
	ODU_Stop_Signal( );

	/* PSU */
	PSU_Stop_Signal( );

	/* IRO_DIG_MIMO */
	IRO_DIG_MIMO_Stop_Signal( );

	/* AMP_SISO */
	AMP_SISO_Stop_Signal( );

	/* AMP_MIMO */
	AMP_MIMO_Stop_Signal( );

	/* AddOn_RCU */
	AddOn_RCU_Stop_Signal( );

	/* AddOn_Digital */
	AddOn_Digital_Stop_Signal( );

	/* Alarm */
	Alarm_Stop_Signal( );
	
	/* GUI */
	GUI_Stop_Signal( );

	/* System */
	System_Stop_Signal( );

	/* Compress_Download */
	Compress_Download_Stop_Signal( );
#endif /* Agent Stop Signal */
	
	return ERR_SUCCESS;
}

int Agent_Lock  ()
{
	if ( NULL == s_Agent_Sem ) return ERR_FAIL;

	return lock_sem( s_Agent_Sem );
}

int Agent_Unlock()
{
	if ( NULL == s_Agent_Sem ) return ERR_FAIL;

	return unlock_sem( s_Agent_Sem );	
}
