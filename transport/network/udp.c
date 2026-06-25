#include "common_header.h"
#include "framework.h"
#include "queue.h"
#include "node_table.h"
#include "core_conf.h"
#include "debug.h"
#include "transport.h"

#include "gpio.h"
#include "udp.h"

/*////////////////////////////////////////////////////////////////////////////*/
/* Debug                                                                      */
#define D_FUNC ( D_UDP | D2_DEBUG | D1_FUNC   )
#define D_TH   ( D_UDP | D2_DEBUG | D1_THREAD )
#define D_WN   ( D_UDP | D2_WARNING )
#define D_INFO ( D_UDP | D2_INFO    )
#define D_ERR  ( D_UDP | D2_ERR     )

/*////////////////////////////////////////////////////////////////////////////*/
/* Define                                                                     */
#define INDEX_THREAD_RX          0
#define INDEX_THREAD_TX_START    1
#define INDEX_THREAD_TX_END      UDP_PORT_MAX
/* RX 1 + TX UDP_PORT_MAX Port */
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

static int s_UDP_FD[UDP_PORT_MAX];

static INT32U s_local_IP = 0;
static INT32U s_modem_IP = 0;

/* -------------------------------------------------------------------------- */
/* Local Functions                                                            */
static int UDP_Release( void );

static void * UDP_Routine_RX( void * );
static void * UDP_Routine_TX( void * );

static int UDP_Init( ST_QUEUE ** ppQueue )
{
	int nReturn = ERR_FAIL;

	int nLoop = 0;

	ST_QUEUE * pQueue_Temp = NULL;

	/* ---------------------------------------------------------------------- */
	/* UDP Device Open */
	if ( ERR_FAIL == ( nReturn = UDP_Dev_Init( UDP_PORT_MAX, s_UDP_FD ) ) )
		goto __error_1;

	/* ---------------------------------------------------------------------- */
	/* Allocation */
	if ( NULL == ( s_Received_Buffer = TK_ALLOC( INT08S, BUFFER_MAX ) ) )
		goto __error_2;

	/* ---------------------------------------------------------------------- */
	/* Queue */
	if ( NULL == ( s_pQueue = *ppQueue ) ) goto __error_3;

	/* UDP Queue */
	for ( nLoop = 0; nLoop < FW_UQ_COUNT ; nLoop++ )
	{
		pQueue_Temp = s_pQueue + ( FW_UQ_START + nLoop );
		
		if ( ERR_FAIL == ( nReturn = 
		                   Queue_Init( &pQueue_Temp, FW_UQ_START + nLoop ) ) )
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
	fw_dbgf( D_ERR, "UDP_Init Failed \n" );

__clear:
	UDP_Release();
	goto __finally;	
	
}

static int UDP_Release( void )
{
	int nReturn = ERR_FAIL;

	int nLoop = 0;

	ST_QUEUE * pQueue_Temp = NULL;

	sys_sleep( 1000 );

	/* Close Device */
	if ( ERR_FAIL == ( nReturn = UDP_Dev_Destory( UDP_PORT_MAX ) ) )
		return nReturn;

	/* Deallocation */
	TK_FREE( s_Received_Buffer );

	/* Queue : GUI UDP Queue */
	for ( nLoop = 0; NULL != s_pQueue && nLoop < FW_UQ_COUNT ; nLoop++ )
	{
		pQueue_Temp = s_pQueue + (FW_UQ_START + nLoop);
		Queue_Release( &pQueue_Temp );
	}

	s_pQueue = NULL;

	nReturn = ERR_SUCCESS;	

	return nReturn;
	
}

/* -------------------------------------------------------------------------- */
/* Global Functions                                                           */
int UDP_Start( ST_QUEUE ** ppQueue, INT32U local_IP, INT32U modem_IP )
{
	int nReturn = ERR_FAIL;
	int nLoop = 0;

	fw_dbgf( D_FUNC, "Start \n" );

	s_local_IP = local_IP;
	s_modem_IP = modem_IP;

	if ( ERR_FAIL == ( nReturn = UDP_Init( ppQueue ) ) )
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

	/* Thread : UDP RX */
	s_thread_param[INDEX_THREAD_RX].thread_index = INDEX_THREAD_RX;
	if( 0 != pthread_create( &s_thread_id[INDEX_THREAD_RX], 
                             &attr           ,
                             &UDP_Routine_RX ,
                             (void *)&s_thread_param[0] ) )
		goto __error_3;

	/* Thread : UDP TX */
	for ( nLoop = INDEX_THREAD_TX_START; nLoop <= INDEX_THREAD_TX_END; nLoop++ )
	{
		s_thread_param[nLoop].thread_index = nLoop;
		s_thread_param[nLoop].queue_index  = 
		            g_UDP_Port_Range[nLoop - INDEX_THREAD_TX_START].queue_index;
		s_thread_param[nLoop].port_index   = nLoop - INDEX_THREAD_TX_START;

		if ( FW_NOT_USED == s_thread_param[nLoop].queue_index )
			continue;
		
		if( 0 != pthread_create( &s_thread_id[nLoop]            ,
	                             &attr                          ,
	                             &UDP_Routine_TX                ,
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
	fw_dbgf( D_ERR, "UDP is not intialized. \n" );

__clear:
	UDP_Stop();
	goto __finally;	
	
}

int UDP_Stop( void )
{
	int nLoop = 100;
	int nLoopInternal = 0;
	int isKilled = 0;

	/* Notify to stop */
	s_Is_Kill = THREAD_KILL_ON;

	nLoop = 100;

	/* Check Thread */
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

	} while ( --nLoop );
	
	UDP_Release();

	fw_dbgf( D_FUNC, "End - Success \n" );

	return ERR_SUCCESS;
}

int UDP_Stop_Signal( void )
{
	/* Notify to stop */
	s_Is_Kill = THREAD_KILL_ON;

	return ERR_SUCCESS;
}

/* -------------------------------------------------------------------------- */
/* Thread : UDP RX                                                            */
static void * UDP_Routine_RX( void * arg )
{
	int nReturn = ERR_FAIL;

	ST_Thread_Param * pThread_Param = (ST_Thread_Param *)arg;
	int nLoop = 0;

	static INT08U s_UDP_FD_Set[UDP_PORT_MAX];
	struct timeval Timeout;

	ST_Node_Packet * packet = NULL;
	int Received_Size = 0;

	ST_QUEUE * pQueue_Temp = NULL;

	INT08U * temp_addr   = NULL;
	INT32U   remote_addr = 0   ;
	
	ST_NodeMappingTable * pNode;	

	if ( THREAD_ALIVE_ON == s_Is_Alive_Thread[pThread_Param->thread_index] ) 
	{	
		fw_dbgf( D_ERR, "Error : Thread is already alive. \n" );
		return NULL;
	}

	fw_dbgf( D_TH, "Thread Start ( UDP : RX ) \n" );
	
	s_Is_Alive_Thread[pThread_Param->thread_index] = THREAD_ALIVE_ON;	

    while ( THREAD_KILL_OFF == s_Is_Kill )
    {
	    Timeout.tv_usec = 0; /* milliseconds */
	    Timeout.tv_sec  = 1; /* seconds      */

		nReturn = UDP_Select( &Timeout, s_UDP_FD_Set );

		if ( ERR_TIMEOUT == nReturn )
		{
			sys_sleep( 10 );
			continue;
		}
		else if ( ERR_FAIL == nReturn )
		{
			fw_dbgf( D_WN, "Failed select operation of socket. \n" );

			if ( THREAD_KILL_ON == s_Is_Kill ) break;
			
			sys_sleep( 10 );
			continue;
		}
		
		for ( nLoop = 0; nLoop < UDP_PORT_MAX; nLoop++ )
		{
			if ( THREAD_KILL_ON == s_Is_Kill ) break;
			
			if ( 1 == s_UDP_FD_Set[nLoop] )
			{
				/* ------------------------------------------------------ */
				/* UDP Receive */
				/* ------------------------------------------------------ */
				Received_Size = UDP_recv( nLoop            , 
										  s_Received_Buffer,
										  BUFFER_MAX       ,
										  &remote_addr     );
				if ( THREAD_KILL_ON == s_Is_Kill ) break;

				temp_addr = (INT08U *)&remote_addr;

#if 0 /* For Debug */
	fw_dbgf( D_WN, "Received_Size[%d] from 0x%x \n",
	                                  Received_Size, 
	                                  remote_addr  );
	fw_dbgf( D_WN, "local IP: %08x\n", s_local_IP );
	fw_dbgf( D_WN, "modem IP: %08x\n", s_modem_IP );
	fw_dbghf(D_INFO, (BYTE *)s_Received_Buffer, Received_Size, 8, "" );
#endif
				
				if ( 0 < Received_Size )
				{
					/* ---------------------------------------- */
					/* Check broadcast ( Local IP or Modem IP ) */
					/* Skip	except bcast == 1                   */
					/* ---------------------------------------- */
					if ( ( s_local_IP == remote_addr        ) || 
					     ( ( 0 != s_modem_IP           ) && 
					       ( remote_addr == s_modem_IP )    )  )
					{						
						if (  g_DEV_UDP_Port[nLoop].bcast == 0 &&
							  NULL != ( pNode = 
							  fw_search_node_table( nLoop, remote_addr ) ) )
						{
							if ( s_Is_Kill ) break;
							
							/* Enqueue */
							packet = Alloc_Packet( pNode->np_type,
							                       remote_addr   ,
							                       SRC_UDP       );
							
							memcpy( packet->packet->buf, 
									s_Received_Buffer  ,
									Received_Size      );
							packet->packet->length = Received_Size;

							pQueue_Temp = s_pQueue + pNode->queue_rx;
							
							if ( THREAD_KILL_ON == s_Is_Kill )
							{
								 if ( NULL != packet ) Free_Packet( packet );
								 break;
							}
							
							Queue_Enqueue( &pQueue_Temp, (void ** )&packet );
#if 0 /* For Debug */
	fw_dbgf( D_WN, "Local [%d.%d.%d.%d], size [%d], Port [%d] \n"
                                           , temp_addr[0]
                                           , temp_addr[1]
                                           , temp_addr[2]
                                           , temp_addr[3]
                                           , Received_Size
                                           , g_DEV_UDP_Port[nLoop].rx_port);
#endif						
						}	
						else
						{
#if 0 /* For Debug */
	fw_dbgf( D_WN, "Unknown Node, Local [%d.%d.%d.%d], size [%d], Port [%d] \n"
                                           , temp_addr[0]
                                           , temp_addr[1]
                                           , temp_addr[2]
                                           , temp_addr[3]
                                           , Received_Size
                                           , g_DEV_UDP_Port[nLoop].rx_port);
#endif
						}
					}
					else if ( NULL != 
					    ( pNode = fw_search_node_table( nLoop, remote_addr ) ) )
					{
						if ( s_Is_Kill ) break;
						
						/* Enqueue */
						packet = Alloc_Packet( pNode->np_type,
						                       remote_addr   ,
						                       SRC_UDP       );
						
						memcpy( packet->packet->buf, 
								s_Received_Buffer  ,
								Received_Size      );
						packet->packet->length = Received_Size;

						pQueue_Temp = s_pQueue + pNode->queue_rx;
						
						if ( THREAD_KILL_ON == s_Is_Kill )
						{
							 if ( NULL != packet ) Free_Packet( packet );
							 break;
						}
#if 0 /* For Debug */
	fw_dbgf( D_WN, "SRC_UDP, Remote [%d.%d.%d.%d], size [%d], Queue [%d] \n"
                                           , temp_addr[0]
                                           , temp_addr[1]
                                           , temp_addr[2]
                                           , temp_addr[3]
                                           , Received_Size
                                           , pNode->queue_rx);
#endif
						Queue_Enqueue( &pQueue_Temp, (void ** )&packet );
					}
					else
					{
						temp_addr = (INT08U *)&remote_addr;
						fw_dbgf( D_WN, VT_YELLOW"Unkown Remote Address. "
						               "[%d.%d.%d.%d], size = %d, "
						               "port = %d\n"VT_END                                                               
                                        , temp_addr[0]
                                        , temp_addr[1]
                                        , temp_addr[2]
                                        , temp_addr[3]
                                        , Received_Size
                                        , g_DEV_UDP_Port[nLoop].rx_port);

						if ( THREAD_KILL_ON == s_Is_Kill ) break;						
					}
#if GPIO_ENABLE_RX_LED
					Set_RX_Blink();
#endif
				}
				else if ( 0 == Received_Size )
				{
					fw_dbgf( D_WN, "Received data is zero size. \n" );
					sys_sleep( 10 );					
				}
				else
				{
					fw_dbgf( D_WN, "Failed recvfrom operation of socket. \n" );

					if ( THREAD_KILL_ON == s_Is_Kill ) break;
					sys_sleep(100);
				}

				packet = NULL;

				s_UDP_FD_Set[nLoop] = 0;				
			}						
		}
	}

	if ( NULL != packet ) Free_Packet( packet );

	fw_dbgf( D_TH, "Thread Closed ( UDP : RX ) \n" );
	
	s_Is_Alive_Thread[pThread_Param->thread_index] = THREAD_ALIVE_OFF;
	
	return NULL;
}

/* -------------------------------------------------------------------------- */
/* Thread : UDP TX */
static void * UDP_Routine_TX( void * arg )
{
	ST_Node_Packet * pPacket = NULL;
	ST_QUEUE * pQueue_Temp = NULL;

	ST_Thread_Param * pThread_Param = (ST_Thread_Param *)arg;

	if ( THREAD_ALIVE_ON == s_Is_Alive_Thread[pThread_Param->thread_index] ) 
		return NULL;

	fw_dbgf( D_TH, "Thread Start ( UDP : TX Port[%d] ) \n",
                            g_DEV_UDP_Port[pThread_Param->port_index].tx_port );
	
	s_Is_Alive_Thread[pThread_Param->thread_index] = THREAD_ALIVE_ON;

    while ( THREAD_KILL_OFF == s_Is_Kill )
    {
		/* ------------------------------------------------------ */
		/* UDP Send */
		/* ------------------------------------------------------ */
				
		/* Dequeue */
		pQueue_Temp = s_pQueue + pThread_Param->queue_index;
		
		if ( ERR_SUCCESS == Queue_Dequeue( &pQueue_Temp, (void **)&pPacket ) )
		{			
			/* TX Send */
			UDP_send( pThread_Param->port_index     , 
			          (INT08S *)pPacket->packet->buf,
			          pPacket->packet->length       ,
			          pPacket->node.addr            );
				
#if 0 /* For Debug */
	printf("addr[0x%x],port_index[%d]\n",
	          pPacket->node.addr        ,
	          pThread_Param->port_index );
#endif	
			Free_Packet( pPacket );
#if GPIO_ENABLE_TX_LED
			Set_TX_Blink();
#endif
			if ( THREAD_KILL_ON == s_Is_Kill ) break;
		}
		else
		{
			if ( THREAD_KILL_ON == s_Is_Kill ) break;

			sys_sleep( 10 );
		}		
	}

	s_Is_Alive_Thread[pThread_Param->thread_index] = THREAD_ALIVE_OFF;

	fw_dbgf( D_TH, "Thread Closed ( UDP : TX Port[%d] ) \n",
                            g_DEV_UDP_Port[pThread_Param->port_index].tx_port );	
	
	return NULL;
}

void UDP_changeLocalIP (INT8U *local_IP)
{
	memcpy( (unsigned char *)&s_local_IP,
	        (unsigned char *)local_IP   ,
	        sizeof(s_local_IP)          );
}

void UDP_changeModemIP (INT8U *modem_IP)
{
	memcpy( (unsigned char *)&s_modem_IP,
	        (unsigned char *)modem_IP   ,
	        sizeof(s_modem_IP)          );
}

INT32U UDP_getLocalIP (void)
{
	return s_local_IP;
}
