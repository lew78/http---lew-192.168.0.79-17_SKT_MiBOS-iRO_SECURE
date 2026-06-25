#include "common_header.h"
#include "framework.h"
#include "queue.h"
#include "node_table.h"
#include "core_conf.h"
#include "debug.h"
#include "transport.h"

#include "gpio.h"

#include "tcp.h"
#include "hash.h"

/*////////////////////////////////////////////////////////////////////////////*/
/* Debug */
#define D_FUNC ( D_TCP | D2_DEBUG | D1_FUNC   )
#define D_TH   ( D_TCP | D2_DEBUG | D1_THREAD )
#define D_WN   ( D_TCP | D2_WARNING )
#define D_INFO ( D_TCP | D2_INFO    )
#define D_ERR  ( D_TCP | D2_ERR     )

/*////////////////////////////////////////////////////////////////////////////*/
/* Define */
#define INDEX_THREAD_RX          ( 0 )
#define INDEX_THREAD_TX          ( 1 )
#define INDEX_THREAD_TOTAL_COUNT ( 2 ) // RX 1, TX 1 Port

/*////////////////////////////////////////////////////////////////////////////*/
/* Local structure */

/*////////////////////////////////////////////////////////////////////////////*/
/* Global Variables */

/*////////////////////////////////////////////////////////////////////////////*/
/* Local Variables                                                            */
/* Queue */
static ST_QUEUE * s_pQueue = NULL;

/* Thread Exit Management Flag */
static int s_Is_Alive_Thread[INDEX_THREAD_TOTAL_COUNT];
static int s_Is_Kill       = THREAD_KILL_OFF;

/* Thread Identifier */
static pthread_t s_thread_id[INDEX_THREAD_TOTAL_COUNT];

static ST_Thread_Param s_thread_param[INDEX_THREAD_TOTAL_COUNT];

/* Client List */
Dict s_Client_list = NULL;

/* -------------------------------------------------------------------------- */
/* Local Functions                                                            */
static int    TCP_Release   ( void   );
static void * TCP_Routine_RX( void * );
static void * TCP_Routine_TX( void * );

static int TCP_Init( ST_QUEUE ** ppQueue )
{
	int nReturn = ERR_FAIL;

	int nLoop = 0;

	ST_QUEUE * pQueue_Temp = NULL;

	/* ---------------------------------------------------------------------- */
	/* TCP Devie Open */
	if ( ERR_FAIL == ( nReturn = TCP_Dev_Init( g_DEV_TCP_Port[0].port ) ) )
		goto __error_1;

	/* ---------------------------------------------------------------------- */
	/* Queue */
	if ( NULL == ( s_pQueue = *ppQueue ) ) goto __error_2;

	/* TCP Queue */
	for ( nLoop = 0; nLoop < FW_TQ_COUNT ; nLoop++ )
	{
		pQueue_Temp = s_pQueue + ( FW_TQ_START + nLoop );
		
		if ( ERR_FAIL == ( nReturn = Queue_Init( &pQueue_Temp,
		                   			             FW_TQ_START + nLoop ) ) )
			goto __error_3;
	}

	/* Client List */
	if ( ERR_SUCCESS != DictCreate( &s_Client_list, 0 ) )
		goto __error_4;
	
	nReturn = ERR_SUCCESS;

__finally:
	return nReturn;

__error_4:
	fw_dbgf( D_ERR, "Failed to create a dict table \n" );
	goto __clear;	
__error_3:
	fw_dbgf( D_ERR, "Failed Queue Init \n" );
	goto __clear;	
__error_2:
	fw_dbgf( D_ERR, "Queue is NULL. \n" );
	goto __clear;
__error_1:
	fw_dbgf( D_ERR, "TCP_Init Failed \n" );

__clear:
	TCP_Release();
	goto __finally;	
	
}

static int TCP_Release( void )
{
	int nReturn = ERR_FAIL;

	int nLoop = 0;

	ST_QUEUE * pQueue_Temp = NULL;

	/* Close Device */
	if ( ERR_FAIL == ( nReturn = TCP_Dev_Destory( ) ) )
		return nReturn;

	/* Queue : TCP Queue */
	for ( nLoop = 0; NULL != s_pQueue && nLoop < FW_TQ_COUNT ; nLoop++ )
	{
		pQueue_Temp = s_pQueue + (FW_TQ_START + nLoop);
		Queue_Release( &pQueue_Temp );
	}

	s_pQueue = NULL;

	DictDestroy( s_Client_list );

	nReturn = ERR_SUCCESS;

	return nReturn;
	
}

/* -------------------------------------------------------------------------- */
/* Global Functions */
int TCP_Start( ST_QUEUE ** ppQueue )
{
	int nReturn = ERR_FAIL;
	int nLoop = 0;

	fw_dbgf( D_FUNC, "Start \n" );	

	if ( ERR_FAIL == ( nReturn = TCP_Init( ppQueue ) ) )
		goto __error_1;

	for ( nLoop = 0; nLoop < INDEX_THREAD_TOTAL_COUNT; nLoop++ )
		s_Is_Alive_Thread[nLoop] = THREAD_ALIVE_OFF;
	
	s_Is_Kill = THREAD_KILL_OFF;

	/* ---------------------------------------------------------------------- */
	/* Thread Create */
	pthread_attr_t attr;

	if( 0 != pthread_attr_init( &attr) )
		goto __error_2;
	
	if( 0 != pthread_attr_setdetachstate( &attr, PTHREAD_CREATE_DETACHED ) ) 
		goto __error_3;

	/* Thread : TCP RX */
	s_thread_param[INDEX_THREAD_RX].thread_index = INDEX_THREAD_RX;
	if( 0 != pthread_create( &s_thread_id[INDEX_THREAD_RX], 
                             &attr           ,
                             &TCP_Routine_RX ,
                             (void *)&s_thread_param[INDEX_THREAD_RX] ) )
		goto __error_3;

	/* Thread : TCP TX */
	s_thread_param[INDEX_THREAD_TX].thread_index = INDEX_THREAD_TX;
	s_thread_param[INDEX_THREAD_TX].port_index   = g_DEV_TCP_Port[0].port;
	s_thread_param[INDEX_THREAD_TX].queue_index  = g_TCP_Port_Range[0].queue_index;
		
	if( 0 != pthread_create( &s_thread_id[INDEX_THREAD_TX]            ,
                             &attr                                      ,
                             &TCP_Routine_TX                            ,
                             (void *)&s_thread_param[INDEX_THREAD_TX] ) )
		goto __error_3;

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
	fw_dbgf( D_ERR, "TCP is not intialized. \n" );

__clear:
	TCP_Stop();
	goto __finally;	
	
}

int TCP_Stop( void )
{
	/* Check Thread */
	int nLoop = 100;
	int nLoopInternal = 0;
	int isKilled = 0;

	/* Thread Kill */
	s_Is_Kill = THREAD_KILL_ON;

	nLoop = 100;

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
	
	TCP_Release();

	fw_dbgf( D_FUNC, "End - Success \n" );

	return ERR_SUCCESS;
}

int TCP_Stop_Signal( void )
{
	/* Thread Kill */
	s_Is_Kill = THREAD_KILL_ON;

	return ERR_SUCCESS;
}

/* Thread : TCP RX */
static void * TCP_Routine_RX( void * arg )
{
	int nReturn = ERR_FAIL;
	int nLoop = 0;

	ST_Thread_Param * pThread_Param = (ST_Thread_Param *)arg;	

	ST_NodeMappingTable * pNode  = NULL;
	ST_Node_Packet      * packet = NULL;
	ST_QUEUE            * pQueue = NULL;

	int client_FD   = 0;
	int client_Addr = 0;

	struct epoll_event * pEP_Events = NULL;	
	int nEvent_Count = 0;

	if ( THREAD_ALIVE_ON == s_Is_Alive_Thread[pThread_Param->thread_index] ) 
	{	
		fw_dbgf( D_ERR, "Error : Thread is alive already. \n" );
		return NULL;
	}

	s_Is_Alive_Thread[pThread_Param->thread_index] = THREAD_ALIVE_ON;

	fw_dbgf( D_TH, "Thread Start ( TCP : RX Port ) \n" );

	while ( THREAD_KILL_OFF == s_Is_Kill )
	{
		if ( ERR_FAIL == ( nReturn = TCP_EPoll( &pEP_Events  , 
		                                        &nEvent_Count,
		                                        1000         ) ) )
		{
			/* Unknown Error */
			fw_dbgf( D_ERR, "Failed epoll_wait operation. \n" );
			break;
		}
		else if ( ERR_TIMEOUT == nReturn ) /* Timeout */
			continue;
		else if ( ERR_INTERRUPT == nReturn )  /* Interrupt */
			continue;

		for ( nLoop = 0; 
		      nLoop < nEvent_Count && THREAD_KILL_OFF == s_Is_Kill;
		      nLoop++ )
		{
			client_FD = (int)pEP_Events[nLoop].data.fd;
			
			/* Server Socket */
			if ( ERR_SUCCESS == TCP_Is_Server( client_FD ) )
			{
				if ( ERR_SUCCESS == TCP_Accept( &client_FD, &client_Addr ) )
				{
					/* Add client at Dict Table */
					if ( ERR_SUCCESS != DictInsertInt( s_Client_list,
					                                   client_FD    ,
					                                   client_Addr  ) )
						fw_dbgf( D_ERR, "DictInsertInt Error \n" );

					fw_dbgf( D_INFO, "Client is connected. "
					                 "FD [%d] Addr[%d.%d.%d.%d]\n"
					                 , client_FD
                                     , *(((INT08U *)&client_Addr) + 0)
                                     , *(((INT08U *)&client_Addr) + 1)
                                     , *(((INT08U *)&client_Addr) + 2)
                                     , *(((INT08U *)&client_Addr) + 3));
				}
			}
			/* Client Socket */
			else
			{
				if ( ERR_NOT_FOUND == DictSearchInt( s_Client_list,
				                                     client_FD    ,
				                                     &client_Addr ) )
				{
					continue;
				}

				// nosemgrep: kisa.kisa-c-null-dereference
				pNode = fw_search_node_table_tcp( client_Addr );

				if ( NULL == pNode )
				{
					fw_dbgf( D_INFO, "Not Found : Node \n" );
					continue;
				}
				
					
				packet = Alloc_Packet( pNode->np_type, client_Addr, SRC_TCP );
				if ( NULL == packet || NULL == packet->packet )
				{
					if ( NULL != packet )
						Free_Packet( packet );
					continue;
				}

				packet->packet->fd = client_FD;				

				/* close request! */
				if ( ERR_SUCCESS == ( 
				         nReturn = TCP_recv( packet->packet->fd     ,
				                             packet->packet->buf    ,
				                             &packet->packet->length )))
				{
					/* Queue */
					pQueue = s_pQueue + pNode->queue_rx;
					Queue_Enqueue( &pQueue, (void ** )&packet );
				}
				else if ( ERR_NO_DATA == nReturn )
				{
					/* Skip */
					Free_Packet( packet );
				}
				else
				{
					/* Delete client at Dict Table */
					DictDeleteInt( s_Client_list, client_FD );

					Free_Packet( packet );

					fw_dbgf( D_INFO, "Client is closed.    "
					                 "FD [%d] Addr[%d.%d.%d.%d]\n"
					                 , client_FD
                                     , *(((INT08U *)&client_Addr) + 0)
                                     , *(((INT08U *)&client_Addr) + 1)
                                     , *(((INT08U *)&client_Addr) + 2)
                                     , *(((INT08U *)&client_Addr) + 3));
				}
				
				packet = NULL;
	
			}
		}

#if GPIO_ENABLE_TX_LED
		Set_TX_Blink();
#endif
	}	

	if ( NULL != packet ) Free_Packet( packet );

	fw_dbgf( D_TH, "Thread Closed ( TCP : RX ) \n" );
	
	s_Is_Alive_Thread[pThread_Param->thread_index] = THREAD_ALIVE_OFF;
	
	return NULL;
}

/* Thread : TCP TX */
static void * TCP_Routine_TX( void * arg )
{
	int nReturn = ERR_FAIL;
	
	ST_Node_Packet * pPacket = NULL;
	ST_QUEUE       * pQueue  = NULL;

	ST_Thread_Param * pThread_Param = (ST_Thread_Param *)arg;

	if ( THREAD_ALIVE_ON == s_Is_Alive_Thread[pThread_Param->thread_index] ) 
		return NULL;

	fw_dbgf( D_TH, "Thread Start ( TCP : TX Port[%d] ) \n",
                                                    pThread_Param->port_index );
			
	s_Is_Alive_Thread[pThread_Param->thread_index] = THREAD_ALIVE_ON;

    while ( THREAD_KILL_OFF == s_Is_Kill )
    {
		/* ------------------------------------------------------ */
		/* TCP Send                                               */
		/* ------------------------------------------------------ */
				
		/* Dequeue */
		pQueue = s_pQueue + pThread_Param->queue_index;
		
		if ( ERR_SUCCESS == Queue_Dequeue( &pQueue, (void **)&pPacket ) )
		{
			/* TX Send */
			if ( ERR_SUCCESS != ( 
			          nReturn = TCP_send( pPacket->packet->fd     , 
			                              pPacket->packet->buf    ,
			                              pPacket->packet->length ) ) )
			{
				DictDeleteInt( s_Client_list, pPacket->packet->fd );
#if GPIO_ENABLE_RX_LED
				Set_RX_Blink();
#endif
			}			

			Free_Packet( pPacket );

			if ( THREAD_KILL_ON == s_Is_Kill ) break;
		}
		else
		{
			if ( THREAD_KILL_ON == s_Is_Kill ) break;
			
			sys_sleep( 10 );
		}		
	}

	s_Is_Alive_Thread[pThread_Param->thread_index] = THREAD_ALIVE_OFF;

	fw_dbgf( D_TH, "Thread Closed ( TCP : TX Port[%d] ) \n",
                                                    pThread_Param->port_index );
	
	return NULL;
}

