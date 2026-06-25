#include "common_header.h"
#include "framework.h"
#include "queue.h"
#include "node_table.h"
#include "core_conf.h"
#include "debug.h"

#include "transport.h"

/*////////////////////////////////////////////////////////////////////////////*/
/* Debug                                                                      */
#define D_ALLOC ( D_TRANSPORT | D2_DEBUG | D1_L0 )
#define D_ERR   ( D_TRANSPORT | D2_ERR  )

/*////////////////////////////////////////////////////////////////////////////*/
/* Global Variables                                                           */

/*////////////////////////////////////////////////////////////////////////////*/
/* Local Variables                                                            */
long long s_Alloc_Count_UDP    = 0;
long long s_Alloc_Count_TCP    = 0;
long long s_Alloc_Count_Serial = 0;

long long s_Free_Count_UDP     = 0;
long long s_Free_Count_TCP     = 0;
long long s_Free_Count_Serial  = 0;

static ST_QUEUE * s_pQueue = NULL;
static ST_Debug * s_pDebug = NULL;

/* -------------------------------------------------------------------------- */
/* Local Functions                                                            */

/* -------------------------------------------------------------------------- */
/* Global Functions                                                           */
/* Setup Transport */
void Transport_Setup( ST_QUEUE ** ppQueue, ST_Debug ** ppDebug )
{
	s_pQueue = *ppQueue;
	s_pDebug = *ppDebug;
}

/* For allocating a packet */
ST_Node_Packet * Alloc_Packet( int    node_packet_type, 
                               INT32U addr            ,
                               int    device_type     )
{
	ST_Node_Packet * node_packet = NULL;
	
	if ( NULL == ( node_packet = TK_ALLOC_SAFE( ST_Node_Packet, 1 ) ) )	//semgrep	node_packet = (ST_Node_Packet *)calloc( 1, sizeof(ST_Node_Packet) );
	{
		fw_dbgf( D_ERR, "ST_Node_Packet ALLOC Error\n");
		return NULL;
	}

	if ( NULL == ( node_packet->packet = TK_ALLOC_SAFE( ST_Packet_Buffer, 1 ) ) )	//semgrep	node_packet->packet = (ST_Packet_Buffer *)calloc( 1, sizeof(ST_Packet_Buffer) );
	{
		TK_FREE(node_packet);
		fw_dbgf( D_ERR, "ST_Packet_Buffer ALLOC Error\n");
		return NULL;
	}

	if ( NP_DEBUG == node_packet_type )
	{
		node_packet->node = g_NodeMappingTable[node_packet_type];
		if ( 0 != addr ) node_packet->node.addr = addr;
		node_packet->packet->source_type = SRC_UDP;
	}
	else
	{
		if ( 0 > node_packet_type || NP_MAX <= node_packet_type )
		{
			TK_FREE( node_packet->packet );
			TK_FREE( node_packet );
			
			fw_dbgf( D_ERR, "node_packet_type [%d]\n", node_packet_type);
			return NULL;
		}
		
		node_packet->node = g_NodeMappingTable[node_packet_type];

		if ( 0 != addr ) node_packet->node.addr = addr;

		if ( SRC_UNKNOWN != device_type )
			node_packet->packet->source_type = device_type;
		else
		{
			if ( FW_SQ_START <= node_packet->node.queue_tx &&
			     FW_SQ_END   >= node_packet->node.queue_tx)
				node_packet->packet->source_type = SRC_SERIAL;
			else if ( FW_UQ_START <= node_packet->node.queue_tx &&
					  FW_UQ_END   >= node_packet->node.queue_tx)
				node_packet->packet->source_type = SRC_UDP;
			else
				node_packet->packet->source_type = SRC_TCP;
		}

		if ( SRC_SERIAL == node_packet->packet->source_type )
			s_Alloc_Count_Serial++;
		else if ( SRC_UDP == node_packet->packet->source_type )
			s_Alloc_Count_UDP++;
		else if ( SRC_TCP == node_packet->packet->source_type )
			s_Alloc_Count_TCP++;

	}

	return node_packet;
	
}

int Free_Packet( ST_Node_Packet * node_packet )
{
	int nReturn = ERR_FAIL;

	int source_type = SRC_SERIAL;

	if ( NULL == node_packet )
	{
		fw_dbgf( D_ERR, "node_packet NULL \n" );
		return nReturn;
	}

	if ( NULL != node_packet->packet )
	{
		source_type = node_packet->packet->source_type;
		TK_FREE( node_packet->packet );
	}

	if ( NP_DEBUG != node_packet->node.np_type)
	{
		if ( SRC_SERIAL == source_type  )
			s_Free_Count_Serial++;
		else if ( SRC_UDP == source_type  )
			s_Free_Count_UDP++;
		else
			s_Free_Count_TCP++;
	}

	TK_FREE( node_packet );	

	return ERR_SUCCESS;	
}

void Free_Packet_Any( void * any )
{
	Free_Packet( (ST_Node_Packet *)any );
}

int Alloc_Packet_Reset_Node_Type( ST_Node_Packet ** pp_node_packet ,
                                  int               reset_node_type,
                                  int               device_type    )
{
	ST_Node_Packet * node_packet = *pp_node_packet;
	
	if ( NULL == node_packet || NULL == node_packet->packet )
		return ERR_FAIL;
		
	if ( 0 > reset_node_type || NP_MAX <= reset_node_type )
		return ERR_FAIL;
	
	node_packet->node = g_NodeMappingTable[reset_node_type];

	node_packet->packet->source_type = device_type;

	return ERR_SUCCESS;
	
}

SOURCE_TYPE Get_Source_Type( ST_Node_Packet * p_node_packet )
{
	if ( NULL == p_node_packet ) return SRC_UNKNOWN;
	
	return p_node_packet->packet->source_type;
}

/* For Debug */
void Trace_Alloc()
{
	fw_dbg( D_ALLOC, "# UDP IN[%llu] OUT[%llu] D[%lld]" "    "
	                  "# Serial IN[%llu] OUT[%llu] D[%lld]\n",
	s_Alloc_Count_UDP   , s_Free_Count_UDP   , s_Alloc_Count_UDP    - s_Free_Count_UDP   ,
	s_Alloc_Count_Serial, s_Free_Count_Serial, s_Alloc_Count_Serial - s_Free_Count_Serial);
}

/* -------------------------------------------------------------------------- */
/* Transport Function */
int transport_send(	/* IN */ ST_QUEUE **      ppQueue    ,
                    /* IN */ INT08S *         packet_buf , 
                    /* IN */ int              length     ,
                    /* IN */ NODE_PACKET_TYPE packet_type,
                    /* IN */ INT32U           addr       )
{
	int nReturn = ERR_FAIL;

	ST_Node_Packet * send_packet = NULL;
	ST_QUEUE * pQueue_Buffer_TX = NULL;

	QUEUE_INDEX qIndex = FW_NOT_USED;
	
	if ( NULL == packet_buf                  ) goto __error_1;
	if ( NULL == ppQueue || NULL == *ppQueue ) goto __error_2;

	if ( 0 > packet_type || NP_MAX <= packet_type ) goto __error_3;

	if ( NULL == ( send_packet = Alloc_Packet( packet_type ,
	                                           addr        ,
	                                           SRC_UNKNOWN ) ) )
		goto __error_4;

	/* Check a IP Address that is invalid */
	if ( NP_DEBUG != packet_type                      && 
		 SRC_UDP  == send_packet->packet->source_type &&
		 0        == send_packet->node.ip[3]           ) goto __error_5;

	qIndex = send_packet->node.queue_tx;
	pQueue_Buffer_TX = *ppQueue + (int)qIndex;

	if ( FW_NOT_USED == qIndex ) goto __error_6;

	memcpy( send_packet->packet->buf, packet_buf, length);
	send_packet->packet->length = length;

	if ( ERR_SUCCESS != ( nReturn = Queue_Enqueue( &pQueue_Buffer_TX     , 
												   (void **)&send_packet ) ) )
		goto __error_7;

	nReturn = ERR_SUCCESS;

__finally:
	if ( ERR_FAIL == nReturn && NULL != send_packet )
		Free_Packet( send_packet );

	return nReturn;

__error_7:
	if ( ERR_INIT == nReturn )
		fw_dbgf( D_ERR, "Not Initialized.\n" );
	else		
		fw_dbgf( D_ERR, "Unknown Queue Error.\n" );		
	goto __finally;
__error_6:
	fw_dbgf( D_ERR, "Unknown Queue Index.\n" );
	goto __finally;
__error_5:
/* for debug
	if ( send_packet->packet->source_type == SRC_UDP )
		fw_dbgf( D_ERR, "Invalid IP Address [%d.%d.%d.%d] Node Type[%d] \n",
									 send_packet->node.ip[0],
									 send_packet->node.ip[1],
									 send_packet->node.ip[2],
									 send_packet->node.ip[3],
									 packet_type            );
	else if ( send_packet->packet->source_type == SRC_TCP )
		fw_dbgf( D_ERR, "Invalid File Description [%d] Node Type[%d] \n",
									 send_packet->packet->fd,
									 packet_type            );
	else
		fw_dbgf( D_ERR, "Unknown Packet Type \n" );
*/
#ifdef NEVER	//2021-09-24 : 10-15

	if ( send_packet->packet->source_type == SRC_UDP )
		fw_dbgf( D_ERR, "Invalid IP Address [%d.%d.%d.%d] Node Type[%d] \n",
									 send_packet->node.ip[0],
									 send_packet->node.ip[1],
									 send_packet->node.ip[2],
									 send_packet->node.ip[3],
									 packet_type            );
	else if ( send_packet->packet->source_type == SRC_TCP )
		fw_dbgf( D_ERR, "Invalid File Description [%d] Node Type[%d] \n",
									 send_packet->packet->fd,
									 packet_type            );
	else
		fw_dbgf( D_ERR, "Unknown Packet Type \n" );
#endif /* NEVER */

	goto __finally;
__error_4:
	fw_dbgf( D_ERR, "Failed to allocate a packet.\n" );
	goto __finally;
__error_3:
	fw_dbgf( D_ERR, "Parameter is invalid.\n" );	
	goto __finally;	
__error_2:
	fw_dbgf( D_ERR, "Queue is NULL.\n" );
	goto __finally;	
__error_1:
	fw_dbgf( D_ERR, "Buffer is NULL.\n" );
	goto __finally;	
}

int transport_recv( /* IN  */ ST_QUEUE         ** ppQueue    ,
                    /* IN  */ NODE_PACKET_TYPE    packet_type,
                    /* OUT */ ST_Node_Packet   ** recv_packet )
{
	int nReturn = ERR_FAIL;

	QUEUE_INDEX qIndex = FW_NOT_USED;

	ST_QUEUE * pQueue_Buffer_RX = NULL;

	if ( NULL == ppQueue || NULL == *ppQueue ) goto __error_1;

	if ( 0 > packet_type || NP_MAX <= packet_type ) goto __error_2;

	qIndex = g_NodeMappingTable[packet_type].queue_rx;
	
	if ( FW_NOT_USED != qIndex )
	{ 
		pQueue_Buffer_RX = *ppQueue + (int)qIndex;

		if ( ERR_SUCCESS != ( nReturn = Queue_Dequeue( &pQueue_Buffer_RX,
										(void **)recv_packet            ) ) )
			goto __error_3;

		nReturn = ERR_SUCCESS;
	}

__finally:
	return nReturn;

__error_3:
#if 0 /* For Debug */
	if ( ERR_INIT == nReturn )
		fw_dbgf( D_ERR, "Not Initialized.\n" );
	else		
		fw_dbgf( D_ERR, "Unknown Queue Error.\n" );		
#endif
	goto __finally;
__error_2:
	fw_dbgf( D_ERR, "Parameter is invalid.\n" );	
	goto __finally;		

__error_1:
	fw_dbgf( D_ERR, "Queue is NULL.\n" );
	goto __finally;	
}

int transport_free( /* IN  */ ST_QUEUE         ** ppQueue     ,
                    /* IN  */ NODE_PACKET_TYPE    packet_type )
{
	int nReturn = ERR_FAIL;

	ST_QUEUE * pQueue_Buffer_RX = NULL;

	if ( NULL == ppQueue || NULL == *ppQueue ) goto __error_1;

	pQueue_Buffer_RX = *ppQueue + (int)g_NodeMappingTable[packet_type].queue_rx;

	if ( 0 > ( nReturn = Queue_Flush( &pQueue_Buffer_RX, Free_Packet_Any ) ) )
		goto __error_2;

__finally:
	return nReturn;
	
__error_2:
#if 0 /* For Debug */
	if ( ERR_INIT == nReturn )
		fw_dbgf( D_ERR, "Not Initialized.\n" );
	else		
		fw_dbgf( D_ERR, "Unknown Queue Error.\n" );		
#endif
	goto __finally;	
__error_1:
	fw_dbgf( D_ERR, "Queue is NULL.\n" );
	goto __finally;	
}

void fw_dbg( int debug, const char * fmt, ...)
{	
	va_list args;
	char printbuffer[MAX_PRINT_SIZE];
	char * temp_pb = NULL;
	char backup_end = 0;
	
	int count_total       = 0;
	int count_send        = 0;
	int count_remain_data = 0;

	INT32U debug_msg    = 0;
	INT32U debug_l2     = 0;
	INT32U debug_custom = 0;	

	INT32U debug_module  = 0;
	INT32U module        = 0;
	INT32U output_serial = 0;
	INT32U output_udp    = 0;

	int nLoop = 0;

	if ( NULL != s_pDebug )
	{
		debug_module  = ( debug & D_MODULE_MASK );
		module        = s_pDebug->module[debug_module];
		output_serial = ( module & D2_SERIAL ); 
		output_udp    = ( module & D2_UDP    );

		if ( D_PORT       < debug_module     && 
		     D_MODULE_MAX > debug_module     &&
		     ( output_serial || output_udp ) &&
		     0 < s_pDebug->Enable              )
		{
			debug_msg    = ( debug & D2_MSG_MASK   );
			debug_l2     = ( debug & D2_DEBUG      );
			debug_custom = ( debug & D1_MASK       );
		
			if ( ( module & debug_msg     ) ||
			     ( module & debug_l2     && 
			       module & debug_custom  ) )
			{
				memset(printbuffer, 0, sizeof( printbuffer ));
			    
				va_start(args, fmt);

				/* For this to work, printbuffer must be larger than
				 * anything we ever want to print.
				 */
				vsnprintf(printbuffer, sizeof(printbuffer), fmt, args);	//semgrep	vsprintf(printbuffer, fmt, args);
				va_end(args);

				count_total = strlen(printbuffer);
				count_send = ( count_total + ( MAX_PRINT_UNIT_SIZE - 1 ) ) / 
				                                            MAX_PRINT_UNIT_SIZE;
				count_remain_data = count_total % MAX_PRINT_UNIT_SIZE;

				temp_pb = printbuffer;

				for ( nLoop = 0; nLoop < count_send; nLoop++ )
				{
					if ( nLoop == ( count_send - 1 ) && 0 < count_remain_data )
					{						
						/* Print the string */
						if ( 0 < output_serial )
							printf( "%s", temp_pb );

						temp_pb[( nLoop + 1 ) * MAX_PRINT_UNIT_SIZE] = backup_end;

						if ( 0 < output_udp && NULL != s_pDebug )
						{
							transport_send( &s_pQueue           , 
					                        (INT8S *)temp_pb    , 
					                        count_remain_data   , 
					                        NP_DEBUG            ,
					                        0                   );
						}					
					}
					else
					{
						backup_end = temp_pb[( nLoop + 1 ) * MAX_PRINT_UNIT_SIZE];
						temp_pb[( nLoop + 1 ) * MAX_PRINT_UNIT_SIZE] = 0;
						
						/* Print the string */
						if ( 0 < output_serial )
							printf( "%s", temp_pb );

						temp_pb[( nLoop + 1 ) * MAX_PRINT_UNIT_SIZE] = backup_end;

						if ( 0 < output_udp && NULL != s_pDebug )
						{
							transport_send( &s_pQueue           , 
					                        (INT8S *)temp_pb    , 
					                        MAX_PRINT_UNIT_SIZE , 
					                        NP_DEBUG            ,
					                        0                   );
						}
					}

					temp_pb = temp_pb + MAX_PRINT_UNIT_SIZE;
				}
			}
		}
	}
	else
	{
		memset(printbuffer, 0, sizeof( printbuffer ));
	    
		va_start(args, fmt);

		/* For this to work, printbuffer must be larger than
		 * anything we ever want to print.
		 */
		vsnprintf(printbuffer, sizeof(printbuffer), fmt, args);	//semgrep	vsprintf(printbuffer, fmt, args);
		va_end(args);

		count_total = strlen(printbuffer);
		count_send = ( count_total + ( MAX_PRINT_UNIT_SIZE - 1 ) ) / 
		                                            MAX_PRINT_UNIT_SIZE;
		count_remain_data = count_total % MAX_PRINT_UNIT_SIZE;

		temp_pb = printbuffer;

		for ( nLoop = 0; nLoop < count_send; nLoop++ )
		{						
			if ( nLoop == ( count_send - 1 ) && 0 < count_remain_data )
			{
				/* Print the string */
				printf( "%s", temp_pb );

				temp_pb[( nLoop + 1 ) * MAX_PRINT_UNIT_SIZE] = backup_end;
			}
			else
			{
				backup_end = temp_pb[( nLoop + 1 ) * MAX_PRINT_UNIT_SIZE];
				temp_pb[( nLoop + 1 ) * MAX_PRINT_UNIT_SIZE] = 0;
				
				/* Print the string */
				printf( "%s", temp_pb );

				temp_pb[( nLoop + 1 ) * MAX_PRINT_UNIT_SIZE] = backup_end;
			}

			temp_pb = temp_pb + MAX_PRINT_UNIT_SIZE;
		}
	}
}

void fw_dbgh( int    debug      , 
              BYTE * bData      ,
              int    size       ,
              int    per_line   ,
              const char * fmt  ,
              ... )
{	
	va_list args;
	char printbuffer[MAX_PRINT_SIZE];
	char * temp_data = NULL;
	
	int byte_remain_size = 0;
	
	char * hexbuffer_start = NULL;
	char * hexbuffer       = NULL;
	
	int remain_size = 0;
	int line_count = 0;

	INT32U debug_msg    = 0;
	INT32U debug_l2     = 0;
	INT32U debug_custom = 0;	

	INT32U debug_module  = 0;
	INT32U module        = 0;
	INT32U output_serial = 0;
	INT32U output_udp    = 0;

	if ( NULL != s_pDebug )
	{
		debug_module  = ( debug & D_MODULE_MASK );
		module        = s_pDebug->module[debug_module];
		output_serial = ( module & D2_SERIAL ); 
		output_udp    = ( module & D2_UDP    );

		if ( D_PORT       < debug_module     && 
		     D_MODULE_MAX > debug_module     &&
		     ( output_serial || output_udp ) &&
		     0 < s_pDebug->Enable              )
		{
			debug_msg    = ( debug & D2_MSG_MASK   );
			debug_l2     = ( debug & D2_DEBUG      );
			debug_custom = ( debug & D1_MASK       );
		
			if ( ( module & debug_msg     ) ||
			     ( module & debug_l2     && 
			       module & debug_custom  ) )
			{
				if ( NULL != fmt )
				{
					memset(printbuffer, 0, sizeof( printbuffer ));
				    
					va_start(args, fmt);

					/* For this to work, printbuffer must be larger than
					 * anything we ever want to print.
					 */
					vsnprintf(printbuffer, sizeof(printbuffer), fmt, args);	//semgrep	vsprintf(printbuffer, fmt, args);
					va_end(args);

					/* Print the string */
					if ( 0 < output_serial )
						printf( "%s", printbuffer );

					if ( 0 < output_udp && NULL != s_pDebug )
					{
						transport_send( &s_pQueue           , 
				                        (INT8S *)printbuffer, 
				                        strlen(printbuffer) , 
				                        NP_DEBUG            ,
			                            0                   );
					}
				}

				byte_remain_size = size;

				temp_data = (char*)bData;

				hexbuffer_start = (char *)tk_calloc_checked( ( MAX_PRINT_UNIT_SIZE * 3 ) + 1, sizeof(char) );	//semgrep	hexbuffer_start = TK_ALLOC_SAFE( char, ( MAX_PRINT_UNIT_SIZE * 3 ) + 1 );
				if ( NULL == hexbuffer_start )
					return;

				while ( 0 < byte_remain_size && NULL != bData )
				{
					remain_size = (MAX_PRINT_UNIT_SIZE > byte_remain_size)?
					                       byte_remain_size:MAX_PRINT_UNIT_SIZE;

					hexbuffer = hexbuffer_start;

					while ( 0 < remain_size )
					{
						if ( 4 < ( remain_size ) )
						{
							snprintf( hexbuffer, 10, "%02X%02X%02X%02X ",
							                         temp_data[0],
							                         temp_data[1],
							                         temp_data[2],
							                         temp_data[3] );
							hexbuffer = hexbuffer + 9;
						}
						else
						{
							if( 1 == remain_size )
							{
								snprintf( hexbuffer, 3, "%02X",
								                         temp_data[0] );
								hexbuffer = hexbuffer + 2;
							}
							else if( 2 == remain_size )
							{
								snprintf( hexbuffer, 5, "%02X%02X",
								                         temp_data[0],
								                         temp_data[1] );
					                         
								hexbuffer = hexbuffer + 4;
							}
							else if( 3 == remain_size )
							{
								snprintf( hexbuffer, 7, "%02X%02X%02X",
								                         temp_data[0],
								                         temp_data[1],
								                         temp_data[2] );
								hexbuffer = hexbuffer + 6;
							}
							else if( 4 == remain_size )
							{
								snprintf( hexbuffer, 9, "%02X%02X%02X%02X",
								                         temp_data[0],
								                         temp_data[1],
								                         temp_data[2],
								                         temp_data[3]);
								hexbuffer = hexbuffer + 8;
							}

							hexbuffer[0] = '\n';
							hexbuffer[1] = '\0';

							temp_data = temp_data + remain_size;
							
							break;
							
						}

						if ( 0 == ( (++line_count)%per_line ) )
						{
							hexbuffer[0] = '\n';
							hexbuffer++;
						}
						
						remain_size = remain_size - 4;

						temp_data = temp_data + 4;				
					}

					/* Print the string */
					if ( 0 < output_serial )
						printf( "%s", hexbuffer_start );

					if ( 0 < output_udp && NULL != s_pDebug )
					{
						transport_send( &s_pQueue               , 
				                        (INT8S *)hexbuffer_start, 
				                        strlen(hexbuffer_start) , 
				                        NP_DEBUG                ,
			                            0                       );
					}					

					if ( MAX_PRINT_UNIT_SIZE >= byte_remain_size )
						break;

					byte_remain_size = byte_remain_size - MAX_PRINT_UNIT_SIZE;

					line_count = 0;
					
				}
				
				TK_FREE( hexbuffer_start );
				
			}
		}
	}
	else
	{
		if ( NULL != fmt )
		{
			memset(printbuffer, 0, sizeof( printbuffer ));
		    
			va_start(args, fmt);

			/* For this to work, printbuffer must be larger than
			 * anything we ever want to print.
			 */
			vsnprintf(printbuffer, sizeof(printbuffer), fmt, args);	//semgrep	vsprintf(printbuffer, fmt, args);
			va_end(args);

			/* Print the string */
			printf( "%s", printbuffer );
		}

		byte_remain_size = size;

		temp_data = (char*)bData;

		hexbuffer_start = (char *)tk_calloc_checked( ( MAX_PRINT_UNIT_SIZE * 3 ) + 1, sizeof(char) );	//semgrep	hexbuffer_start = TK_ALLOC_SAFE( char, ( MAX_PRINT_UNIT_SIZE * 3 ) + 1 );
		if ( NULL == hexbuffer_start )
			return;

		while ( 0 < byte_remain_size && NULL != bData )
		{
			remain_size = (MAX_PRINT_UNIT_SIZE > byte_remain_size)?
			                       byte_remain_size:MAX_PRINT_UNIT_SIZE;

			hexbuffer = hexbuffer_start;

			while ( 0 < remain_size )
			{
				if ( 4 < ( remain_size ) )
				{
					snprintf( hexbuffer, 10, "%02X%02X%02X%02X ",
					                         temp_data[0],
					                         temp_data[1],
					                         temp_data[2],
					                         temp_data[3] );
					hexbuffer = hexbuffer + 9;
				}
				else
				{
					if( 1 == remain_size )
					{
						snprintf( hexbuffer, 3, "%02X",
						                         temp_data[0] );
						hexbuffer = hexbuffer + 2;
					}
					else if( 2 == remain_size )
					{
						snprintf( hexbuffer, 5, "%02X%02X",
						                         temp_data[0],
						                         temp_data[1] );
			                         
						hexbuffer = hexbuffer + 4;
					}
					else if( 3 == remain_size )
					{
						snprintf( hexbuffer, 7, "%02X%02X%02X",
						                         temp_data[0],
						                         temp_data[1],
						                         temp_data[2] );
						hexbuffer = hexbuffer + 6;
					}
					else if( 4 == remain_size )
					{
						snprintf( hexbuffer, 9, "%02X%02X%02X%02X",
						                         temp_data[0],
						                         temp_data[1],
						                         temp_data[2],
						                         temp_data[3]);
						hexbuffer = hexbuffer + 8;
					}

					hexbuffer[0] = '\n';
					hexbuffer[1] = '\0';

					temp_data = temp_data + remain_size;
					
					break;
					
				}

				if ( 0 == ( (++line_count)%per_line ) )
				{
					hexbuffer[0] = '\n';
					hexbuffer++;
				}
				
				remain_size = remain_size - 4;

				temp_data = temp_data + 4;				
			}

			/* Print the string */
			printf( "%s", hexbuffer_start );

			if ( MAX_PRINT_UNIT_SIZE >= byte_remain_size )
				break;

			byte_remain_size = byte_remain_size - MAX_PRINT_UNIT_SIZE;

			line_count = 0;
			
		}
		
		TK_FREE( hexbuffer_start );
	}
}
