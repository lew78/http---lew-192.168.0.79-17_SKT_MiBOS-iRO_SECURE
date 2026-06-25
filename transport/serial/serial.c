#include "common_header.h"
#include "framework.h"
#include "queue.h"
#include "node_table.h"
#include "core_conf.h"
#include "debug.h"
#include "transport.h"

#include "serial.h"

/*////////////////////////////////////////////////////////////////////////////*/
/* Debug                                                                      */
#define D_FUNC ( D_SERIAL | D2_DEBUG | D1_FUNC   )
#define D_TH   ( D_SERIAL | D2_DEBUG | D1_THREAD )
#define D_WN   ( D_SERIAL | D2_WARNING )
#define D_ERR  ( D_SERIAL | D2_ERR     )

/*////////////////////////////////////////////////////////////////////////////*/
/* Define                                                                     */
#define INDEX_THREAD_RX          0
#define INDEX_THREAD_TX_START    1
#define INDEX_THREAD_TX_END      SERIAL_MAX
#define INDEX_THREAD_TOTAL_COUNT ( INDEX_THREAD_TX_END + 1 )

/*////////////////////////////////////////////////////////////////////////////*/
/* Global Variables                                                           */

/*////////////////////////////////////////////////////////////////////////////*/
/* Local Variables                                                            */
/* Queue */
static ST_QUEUE * s_pQueue = NULL;

/* UDP Received Buffer */
static INT08S * s_Received_Buffer = NULL;

/* Thread Exit Management Flag */
static int s_Is_Alive_Thread[INDEX_THREAD_TOTAL_COUNT];
static int s_Is_Kill       = THREAD_KILL_OFF;

/* Thread Identifier */
static pthread_t s_thread_id[INDEX_THREAD_TOTAL_COUNT];

static ST_Thread_Param s_thread_param[INDEX_THREAD_TOTAL_COUNT];

/* -------------------------------------------------------------------------- */
/* Local Functions                                                            */
static int Serial_Release( void );

static void * Serial_Routine_RX( void * );
static void * Serial_Routine_TX( void * );

static int Serial_Init( ST_QUEUE ** ppQueue )
{
	int nReturn = ERR_FAIL;

	int nLoop = 0;

	ST_QUEUE * pQueue_Temp = NULL;

	/* ---------------------------------------------------------------------- */
	/* Serial Device Open */
	if ( ERR_FAIL == ( nReturn = Serial_Dev_Init( SERIAL_MAX ) ) )
		goto __error_1;

	/* ---------------------------------------------------------------------- */
	/* Allocation */
	if ( NULL == ( s_Received_Buffer = TK_ALLOC( INT08S, BUFFER_MAX ) ) )
		goto __error_2;	

	/* ---------------------------------------------------------------------- */
	/* Queue */
	s_pQueue = *ppQueue;
	
	if ( NULL == s_pQueue ) goto __error_3;	

	/* GUI Serial Queue	*/
	for ( nLoop = FW_SQ_START; nLoop < FW_SQ_COUNT; nLoop++ )
	{
		pQueue_Temp = s_pQueue + nLoop;
		
		if ( ERR_FAIL == 
				( nReturn = Queue_Init( &pQueue_Temp, nLoop ) ) )
			goto __error_4;
	}
	
	nReturn = ERR_SUCCESS;

__finally:
	return nReturn;

__error_4:
	fw_dbgf( D_ERR, "Failed Queue Init \n" );
	goto __clear;
__error_3:
	fw_dbgf( D_ERR, "Queue is NULL. \n" );
	goto __clear;	
__error_2:
	fw_dbgf( D_ERR, "Out of memory \n" );
	goto __clear;	
__error_1:
	fw_dbgf( D_ERR, "Serial_Init Failed \n" );

__clear:
	Serial_Release();
	goto __finally;	
	
}

static int Serial_Release( void )
{
	int nReturn = ERR_FAIL;

	int nLoop = 0;

	ST_QUEUE * pQueue_Temp = NULL;

	if ( ERR_FAIL == ( nReturn = Serial_Dev_Destory( SERIAL_MAX ) ) )
		return nReturn;

	TK_FREE( s_Received_Buffer );

	if ( NULL != s_pQueue )
	{
		for ( nLoop = FW_SQ_START; nLoop < FW_SQ_COUNT; nLoop++ )
		{
			pQueue_Temp = s_pQueue + nLoop;
			Queue_Release( &pQueue_Temp );
		}
	}
	
	nReturn = ERR_SUCCESS;

	return nReturn;	
}

/* -------------------------------------------------------------------------- */
/* Global Functions                                                           */
int Serial_Start( ST_QUEUE ** ppQueue )
{
	int nReturn = ERR_FAIL;
	int nLoop = 0;

	NODE_PACKET_TYPE packet_type;
	QUEUE_INDEX      queue_tx   ;

	fw_dbgf( D_FUNC, "Start \n" );

	if ( ERR_FAIL == ( nReturn = Serial_Init( ppQueue ) ) )
		goto __error_1;

	for ( nLoop = 0; nLoop < INDEX_THREAD_TOTAL_COUNT; nLoop++ )
	{
		s_Is_Alive_Thread[nLoop] = THREAD_ALIVE_OFF;
	}
	
	s_Is_Kill = THREAD_KILL_OFF;
	
	/* ---------------------------------------------------------------------- */
	/* Thread Create */
	pthread_attr_t attr;

	if( 0 != pthread_attr_init( &attr) )
		goto __error_2;
	
	if( 0 != pthread_attr_setdetachstate( &attr, PTHREAD_CREATE_DETACHED ) ) 
		goto __error_3;

	/* Thread : Serial RX */
	s_thread_param[INDEX_THREAD_RX].thread_index = INDEX_THREAD_RX;
	
	if( 0 != pthread_create( &s_thread_id[INDEX_THREAD_RX], 
                             &attr                        ,
                             &Serial_Routine_RX           ,
                             (void *)&s_thread_param[0]   ) )
		goto __error_3;

	/* Thread : Serial TX */
	for ( nLoop = INDEX_THREAD_TX_START; nLoop <= INDEX_THREAD_TX_END; nLoop++ )
	{
		packet_type = g_Serial_Port_Range[nLoop - INDEX_THREAD_TX_START].packet_type;
		queue_tx    = g_NodeMappingTable[packet_type].queue_tx;

		s_thread_param[nLoop].thread_index = nLoop   ;
		s_thread_param[nLoop].queue_index  = queue_tx;
		s_thread_param[nLoop].port_index   = nLoop - INDEX_THREAD_TX_START;
		
		if( 0 != pthread_create( &s_thread_id[nLoop]            ,
	                             &attr                          ,
	                             &Serial_Routine_TX             ,
	                             (void *)&s_thread_param[nLoop] ) )
			goto __error_3;
	}

	nReturn = ERR_SUCCESS;

	pthread_attr_destroy(&attr);

	fw_dbgf( D_FUNC, "End - Success \n" );

__finally:	
	
	return nReturn;

__error_3:
	fw_dbgf( D_ERR, "Failed to create a thread. \n" );
	pthread_attr_destroy(&attr);
	goto __clear;	
__error_2:
	fw_dbgf( D_ERR, "Faild to setup a thread attribute. \n" );
	goto __clear;
__error_1:
	fw_dbgf( D_ERR, "Serial is not intialized. \n" );

__clear:
	Serial_Stop();
	goto __finally;	
	
}

int Serial_Stop( void )
{	
	int nLoopInternal = 0;
	int isKilled = 0;

	int nLoop = 100;

	/* Notify to stop */
	s_Is_Kill = THREAD_KILL_ON;

	do
	{
		nLoopInternal = 0;
		isKilled      = 0;
		
		do 
		{
			if ( THREAD_ALIVE_OFF == s_Is_Alive_Thread[nLoopInternal] )
			{
				if ( INDEX_THREAD_TOTAL_COUNT == ++isKilled )
					break;
			}
			
		} while ( INDEX_THREAD_TOTAL_COUNT > ++nLoopInternal );		

		if ( INDEX_THREAD_TOTAL_COUNT == isKilled ) break;

		sys_sleep( 50 );

	}while ( --nLoop );

	Serial_Release();

	fw_dbgf( D_FUNC, "End - Success \n" );

	return ERR_SUCCESS;
}

int Serial_Stop_Signal( void )
{
	/* Notify to stop */
	s_Is_Kill = THREAD_KILL_ON;

	return ERR_SUCCESS;
}

/* Thread : Serial RX*/
static void * Serial_Routine_RX( void * arg )
{
	int nReturn = ERR_FAIL;

	ST_Thread_Param * pThread_Param = (ST_Thread_Param *)arg;

	int nLoop = 0;

	static INT08U s_Serial_FD_Set[SERIAL_MAX];
	struct timeval Timeout;

	ST_Node_Packet * packet = NULL;
	int Received_Size = 0;

	ST_QUEUE * pQueue_Temp = NULL;
	
	NODE_PACKET_TYPE packet_type;
	QUEUE_INDEX      queue_rx   ;

	if ( THREAD_ALIVE_ON == s_Is_Alive_Thread[pThread_Param->thread_index] ) 
	{	
		fw_dbgf( D_ERR, "Error : Thread is alive already. \n" );
		return NULL;
	}	

	fw_dbgf( D_TH, "Thread Start ( Serial : RX Port ) \n" );
	
	s_Is_Alive_Thread[pThread_Param->thread_index] = THREAD_ALIVE_ON;

    while ( THREAD_KILL_OFF == s_Is_Kill )
    {    
	    Timeout.tv_usec = 0; /* milliseconds */
	    Timeout.tv_sec  = 1; /* seconds      */

		nReturn = Serial_Select( &Timeout, s_Serial_FD_Set );

		if ( ERR_TIMEOUT == nReturn )
		{
			sys_sleep( 10 );
			continue;
		}
		else if ( ERR_FAIL == nReturn )
		{
			fw_dbgf( D_WN, "Failed select operation of device. \n" );

			if ( THREAD_KILL_OFF == s_Is_Kill ) break;
			
			sys_sleep( 1000 );
			continue;
		}
		else
		{
			for ( nLoop = 0; nLoop < SERIAL_MAX; nLoop++ )
			{
				if ( 1 == s_Serial_FD_Set[nLoop] )
				{
					/* ------------------------------------------------------ */
					/* Serial Receive */
					/* ------------------------------------------------------ */
					Received_Size = serial_gets( nLoop            , 
												 s_Received_Buffer,
												 BUFFER_MAX       );
					/* Enqueue */
					if ( 0 < Received_Size )
					{
						packet_type = g_Serial_Port_Range[nLoop].packet_type;
						queue_rx    = g_NodeMappingTable[packet_type].queue_rx;

						packet = Alloc_Packet( packet_type, 0, SRC_SERIAL );
						memcpy( packet->packet->buf, 
								s_Received_Buffer  ,
								Received_Size      );
						packet->packet->length = Received_Size;

						pQueue_Temp = s_pQueue + queue_rx;

						Queue_Enqueue( &pQueue_Temp, (void ** )&packet );
					}

					packet = NULL;
					s_Serial_FD_Set[nLoop] = 0;
					
				}
			}
		}		
	}

	if ( NULL != packet ) Free_Packet( packet );

	fw_dbgf( D_TH, "Stop \n" );
	
	s_Is_Alive_Thread[pThread_Param->thread_index] = THREAD_ALIVE_OFF;
	
	return NULL;
}

/* Thread : GUI Serial TX */
static void * Serial_Routine_TX( void * arg )
{
	ST_Node_Packet * packet      = NULL;
	ST_QUEUE       * pQueue_Temp = NULL;

	ST_Thread_Param * pThread_Param = (ST_Thread_Param *)arg;
	
	if ( THREAD_ALIVE_ON == s_Is_Alive_Thread[pThread_Param->thread_index] ) 
		return NULL;

	fw_dbgf( D_TH, "Thread Start ( Serial : TX [%s] ) \n",
                             g_DEV_Serial_Name[pThread_Param->port_index].name);
	
	s_Is_Alive_Thread[pThread_Param->thread_index] = THREAD_ALIVE_ON;

    while ( THREAD_KILL_OFF == s_Is_Kill )
    {
		/* ------------------------------------------------------ */
		/* Serial Send */
		/* ------------------------------------------------------ */

		/* Dequeue */
		pQueue_Temp = s_pQueue + pThread_Param->queue_index;
		
		if ( ERR_SUCCESS == Queue_Dequeue( &pQueue_Temp, (void **)&packet ) )
		{
			/* Send */
			serial_puts( pThread_Param->port_index  ,
			             (char *)packet->packet->buf,
			             packet->packet->length     );

			Free_Packet( packet );

			sys_sleep( 10 );
		}
		else
			sys_sleep( 10 );

	}

	s_Is_Alive_Thread[pThread_Param->thread_index] = THREAD_ALIVE_OFF;

 	fw_dbgf( D_TH, "Thread Closed ( Serial : TX [%s] ) \n",
                             g_DEV_Serial_Name[pThread_Param->port_index].name);
	
	return NULL;
}
