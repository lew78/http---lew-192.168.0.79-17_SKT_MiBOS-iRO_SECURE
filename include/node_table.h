#ifndef _NODE_TABLE_H_
#define _NODE_TABLE_H_

/* -------------------------------------------------------------------------- */
/* Define                                                                     */
#define NODE_UPDATE_LOCK 1

/* -------------------------------------------------------------------------- */
/* Structure                                                                  */


/* -------------------------------------------------------------------------- */
/* External Function Definition                                               */
extern ST_Dev_Info          g_DEV_UDP_Port     [];
extern ST_Dev_Info          g_DEV_TCP_Port     [];
extern ST_Dev_Info          g_DEV_Serial_Name  [];
extern ST_NodeMappingTable  g_NodeMappingTable [];
extern ST_Port_Range        g_UDP_Port_Range   [];
extern ST_Port_Range        g_TCP_Port_Range   [];
extern ST_Serial_Port_Range g_Serial_Port_Range[];
extern ST_Queue_Limit       g_Queue_Limit_Table[];

int Node_table_Start( void );
int Node_table_Stop ( void );
ST_NodeMappingTable * fw_search_node_table    ( int, INT32U );
ST_NodeMappingTable * fw_search_node_table_tcp( INT32U      );

#endif /* _NODE_TABLE_H_ */