#ifndef _TRANSPORT_H_
#define _TRANSPORT_H_

/* -------------------------------------------------------------------------- */
/* Define                                                                     */


/* -------------------------------------------------------------------------- */
/* Structure                                                                  */


/* -------------------------------------------------------------------------- */
/* External Function Definition                                               */
void Transport_Setup( ST_QUEUE **, ST_Debug ** );

/* Trace */
void Trace_Alloc();

/* Get Source Type ( UDP, Serial ) */
SOURCE_TYPE Get_Source_Type( ST_Node_Packet * );

/* Allocate or Free ST_Node_Packet */
ST_Node_Packet * Alloc_Packet( int, INT32U, int );
int Free_Packet( ST_Node_Packet * node_packet );
void Free_Packet_Any( void * );

/* Re-setting a node type */
int Alloc_Packet_Reset_Node_Type( ST_Node_Packet ** ,
                                  int               ,
                                  int               );

int transport_send( /* IN */ ST_QUEUE **      ,
					/* IN */ INT08S *         , 
					/* IN */ int              ,
					/* IN */ NODE_PACKET_TYPE ,
					/* IN */ INT32U           );

int transport_recv( /* IN  */ ST_QUEUE **       ,
					/* IN  */ NODE_PACKET_TYPE  ,
					/* OUT */ ST_Node_Packet ** );
					                 
int transport_free( /* IN  */ ST_QUEUE **      ,
				    /* IN  */ NODE_PACKET_TYPE );

void fw_dbg ( int debug, const char * fmt, ...);
void fw_dbgh( int debug         , 
              BYTE * bData      ,
              int    size       ,
              int    per_line   ,
              const char * fmt  , ... );

#define fw_dbgf( debug, fmt, ... ) fw_dbg ( debug, FUNC_S fmt, __FUNCTION__, ##__VA_ARGS__ )
#define fw_dbgfl( debug, fmt, ... ) fw_dbg ( debug, FUNC_SL fmt, __func__, __LINE__, ##__VA_ARGS__ )

#define fw_dbghf( debug, bData, size, per_line, fmt, ... ) \
                       fw_dbgh( debug       ,   \
                                bData       ,   \
                                size        ,   \
                                per_line    ,   \
                                FUNC_S fmt  ,   \
                                __FUNCTION__,   \
                                ##__VA_ARGS__ )

#endif /* _TRANSPORT_H_ */
