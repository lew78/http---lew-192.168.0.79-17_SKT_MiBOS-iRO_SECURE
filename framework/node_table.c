#include "common_header.h"

#include "queue.h"
#include "hash.h"
#include "core_conf.h"
#include "debug.h"
#include "transport.h"

#include "node_table.h"

/*////////////////////////////////////////////////////////////////////////////*/
/* Debug                                                                      */
#define D_INFO ( D_FRAMEWORK | D2_INFO )
#define D_ERR  ( D_FRAMEWORK | D2_ERR  )

/*////////////////////////////////////////////////////////////////////////////*/
/* Global Variables                                                           */

/* UDP Port */
ST_Dev_Info g_DEV_UDP_Port [UDP_PORT_MAX] = 
{
	{ UDP_PORT_20000, "20000", .rx_port = 20000, 20000, 0, -1 },
	{ UDP_PORT_20001, "20001", .rx_port = 20001, 20001, 0, -1 },
	{ UDP_PORT_20002, "20002", .rx_port = 20002, 20002, 0, -1 },
	{ UDP_PORT_20003, "20003", .rx_port = 20003, 20003, 0, -1 },
};

/* TCP Port : support only 1 port */
ST_Dev_Info g_DEV_TCP_Port [TCP_PORT_MAX] = 
{
	{ TCP_PORT_20010, "20010", .port = 20010, -1, -1, -1 },
};

/* Serial Port */
ST_Dev_Info g_DEV_Serial_Name [SERIAL_MAX] = 
{
	{ SERIAL_GUI , "/dev/ttyS4", { -1 }, -1, -1, 38400  },
	{ SERIAL_DTU , "/dev/ttyS6", { -1 }, -1, -1, 115200 },
};

ST_NodeMappingTable g_NodeMappingTable[] = 
{
/*    Node Packet           , IP Address                  , Min, Max, Min, Max, Min          , Max, Min          , Max, Range      , Index, RX Queue                  , TX Queue     */
    { NP_SERIAL_GUI         , .ip = {   0,   0,   0,   0 },   0,   0,   0,   0, .c_min_rg = 0,   0, .d_min_rg = 0,   0, RG_NONE    ,     0, FW_SQR_GUI                , FW_SQT_GUI   },
    { NP_SERIAL_DTU         , .ip = {   0,   0,   0,   0 },   0,   0,   0,   0, .c_min_rg = 0,   0, .d_min_rg = 0,   0, RG_NONE    ,     0, FW_SQR_DTU                , FW_SQT_DTU   },
    
    { NP_QSHS_GUI           , .ip = { 192, 168,   1, 253 },   0,   0,   0,   0, .c_min_rg = 0,   0, .d_min_rg = 0,   0, RG_UNIQUE  ,     0, FW_UQR_QSHS_GUI           , FW_UQT_00    },
    { NP_QRO1_GUI           , .ip = { 192, 168,   0, 150 },   0,   0,   0,   0, .c_min_rg = 0,   0, .d_min_rg = 0,   0, RG_UNIQUE  ,     0, FW_UQR_QRO1_GUI           , FW_UQT_00    },
    { NP_QRO2_GUI           , .ip = { 192, 168,   0, 151 },   0,   0,   0,   0, .c_min_rg = 0,   0, .d_min_rg = 0,   0, RG_UNIQUE  ,     0, FW_UQR_QRO2_GUI           , FW_UQT_00    },    
    { NP_BORADCAST          , .ip = { 255, 255, 255, 255 },   0,   0,   0,   0, .c_min_rg = 0,   0, .d_min_rg = 0,   0, RG_NONE    ,     0, FW_NOT_USED               , FW_UQT_00    },
    
    { NP_ADDON_QEMHS_RCU    , .ip = { 192, 168,  63, 251 },   0,   0,   0,   0, .c_min_rg = 0,   0, .d_min_rg = 0,   0, RG_UNIQUE  ,     0, FW_UQR_ADDON_QEMHS_RCU    , FW_UQT_00    },
    { NP_ADDON_QEMHS_DIGITAL, .ip = { 192, 168,  63, 252 },   0,   0,   0,   0, .c_min_rg = 0,   0, .d_min_rg = 0,   0, RG_UNIQUE  ,     0, FW_UQR_ADDON_QEMHS_DIGITAL, FW_UQT_00    },
    
    { NP_ADDON_QMHS_RCU     , .ip = { 192, 168,  15, 251 },   0,   0,   0,   0, .c_min_rg = 0,   0, .d_min_rg = 0,   0, RG_UNIQUE  ,     0, FW_UQR_ADDON_QMHS_RCU     , FW_UQT_00    },
    { NP_ADDON_QMHS_DIGITAL , .ip = { 192, 168,  15, 252 },   0,   0,   0,   0, .c_min_rg = 0,   0, .d_min_rg = 0,   0, RG_UNIQUE  ,     0, FW_UQR_ADDON_QMHS_DIGITAL , FW_UQT_00    },

    { NP_ADDON_QHUB1_RCU    , .ip = { 192, 168,  30, 251 },   0,   0,   0,   0, .c_min_rg = 0,   0, .d_min_rg = 0,   0, RG_UNIQUE  ,     0, FW_UQR_ADDON_QHUB1_RCU    , FW_UQT_00    },
    { NP_ADDON_QHUB1_DIGITAL, .ip = { 192, 168,  30, 252 },   0,   0,   0,   0, .c_min_rg = 0,   0, .d_min_rg = 0,   0, RG_UNIQUE  ,     0, FW_UQR_ADDON_QHUB1_DIGITAL, FW_UQT_00    },
    { NP_ADDON_QHUB2_RCU    , .ip = { 192, 168,  46, 251 },   0,   0,   0,   0, .c_min_rg = 0,   0, .d_min_rg = 0,   0, RG_UNIQUE  ,     0, FW_UQR_ADDON_QHUB2_RCU    , FW_UQT_00    },
    { NP_ADDON_QHUB2_DIGITAL, .ip = { 192, 168,  46, 252 },   0,   0,   0,   0, .c_min_rg = 0,   0, .d_min_rg = 0,   0, RG_UNIQUE  ,     0, FW_UQR_ADDON_QHUB2_DIGITAL, FW_UQT_00    },
    { NP_ADDON_QHUB3_RCU    , .ip = { 192, 168,  62, 251 },   0,   0,   0,   0, .c_min_rg = 0,   0, .d_min_rg = 0,   0, RG_UNIQUE  ,     0, FW_UQR_ADDON_QHUB3_RCU    , FW_UQT_00    },
    { NP_ADDON_QHUB3_DIGITAL, .ip = { 192, 168,  62, 252 },   0,   0,   0,   0, .c_min_rg = 0,   0, .d_min_rg = 0,   0, RG_UNIQUE  ,     0, FW_UQR_ADDON_QHUB3_DIGITAL, FW_UQT_00    },

    { NP_QEMHS_RCU          , .ip = { 192, 168,  63, 253 },   0,   0,   0,   0, .c_min_rg = 0,   0, .d_min_rg = 0,   0, RG_UNIQUE  ,     0, FW_UQR_QEMHS_RCU          , FW_UQT_00    },
    { NP_QEMHS_DIGITAL      , .ip = { 192, 168,  63, 254 },   0,   0,   0,   0, .c_min_rg = 0,   0, .d_min_rg = 0,   0, RG_UNIQUE  ,     0, FW_UQR_QEMHS_DIGITAL      , FW_UQT_00    },

    { NP_QMHS_RCU           , .ip = { 192, 168,  15, 253 },   0,   0,   0,   0, .c_min_rg = 0,   0, .d_min_rg = 0,   0, RG_UNIQUE  ,     0, FW_UQR_QMHS_RCU           , FW_UQT_00    },
    { NP_QMHS_DIGITAL       , .ip = { 192, 168,  15, 254 },   0,   0,   0,   0, .c_min_rg = 0,   0, .d_min_rg = 0,   0, RG_UNIQUE  ,     0, FW_UQR_QMHS_DIGITAL       , FW_UQT_00    },
    
    { NP_QHUB1_RCU          , .ip = { 192, 168,  30, 253 },   0,   0,   0,   0, .c_min_rg = 0,   0, .d_min_rg = 0,   0, RG_UNIQUE  ,     0, FW_UQR_QHUB1_RCU          , FW_UQT_00    },
    { NP_QHUB1_DIGITAL      , .ip = { 192, 168,  30, 254 },   0,   0,   0,   0, .c_min_rg = 0,   0, .d_min_rg = 0,   0, RG_UNIQUE  ,     0, FW_UQR_QHUB1_DIGITAL      , FW_UQT_00    },
    { NP_QHUB2_RCU          , .ip = { 192, 168,  46, 253 },   0,   0,   0,   0, .c_min_rg = 0,   0, .d_min_rg = 0,   0, RG_UNIQUE  ,     0, FW_UQR_QHUB2_RCU          , FW_UQT_00    },
    { NP_QHUB2_DIGITAL      , .ip = { 192, 168,  46, 254 },   0,   0,   0,   0, .c_min_rg = 0,   0, .d_min_rg = 0,   0, RG_UNIQUE  ,     0, FW_UQR_QHUB2_DIGITAL      , FW_UQT_00    },
    { NP_QHUB3_RCU          , .ip = { 192, 168,  62, 253 },   0,   0,   0,   0, .c_min_rg = 0,   0, .d_min_rg = 0,   0, RG_UNIQUE  ,     0, FW_UQR_QHUB3_RCU          , FW_UQT_00    },
    { NP_QHUB3_DIGITAL      , .ip = { 192, 168,  62, 254 },   0,   0,   0,   0, .c_min_rg = 0,   0, .d_min_rg = 0,   0, RG_UNIQUE  ,     0, FW_UQR_QHUB3_DIGITAL      , FW_UQT_00    },
    
    { NP_QRO_RCU            , .ip = { 192, 168,   0,   0 },   0,   0,   0,   0, .c_idx    = 0,   0, .d_idx    = 0,   0, RG_C_CUSTOM,     0, FW_UQR_QRO_RCU            , FW_UQT_00    },
    { NP_QRO_DIGITAL        , .ip = { 192, 168,   0,   0 },   0,   0,   0,   0, .c_idx    = 0,   0, .d_idx    = 1,   0, RG_C_CUSTOM,     0, FW_UQR_QRO_DIGITAL        , FW_UQT_00    },
    
    { NP_ADDON_RCU          , .ip = { 192, 168,   0,   0 },   0,   0,   0,   0, .c_idx    = 0,   0, .d_idx    = 2,   0, RG_C_CUSTOM,     0, FW_UQR_ADDON_RCU          , FW_UQT_00    },
    { NP_ADDON_DIGITAL      , .ip = { 192, 168,   0,   0 },   0,   0,   0,   0, .c_idx    = 0,   0, .d_idx    = 3,   0, RG_C_CUSTOM,     0, FW_UQR_ADDON_DIGITAL      , FW_UQT_00    },
    
    { NP_IRO_DIGITAL_MIMO   , .ip = { 192, 168,   0,   0 },   0,   0,   0,   0, .c_idx    = 0,   0, .d_idx    = 4,   0, RG_C_CUSTOM,     0, FW_UQR_IRO_DIGITAL_MIMO   , FW_UQT_00    },

    { NP_AMP_SISO           , .ip = { 192, 168,   0,   0 },   0,   0,   0,   0, .c_idx    = 0,   0, .d_idx    = 5,   0, RG_C_CUSTOM,     0, FW_UQR_AMP_SISO           , FW_UQT_01    },
    { NP_AMP_MIMO           , .ip = { 192, 168,   0,   0 },   0,   0,   0,   0, .c_idx    = 0,   0, .d_idx    = 5,   0, RG_C_CUSTOM,     0, FW_UQR_AMP_MIMO           , FW_UQT_02    },

    { NP_PSU                , .ip = { 192, 168,   0,   0 },   0,   0,   0,   0, .c_idx    = 0,   0, .d_idx    = 3,   0, RG_C_CUSTOM,     0, FW_UQR_PSU                , FW_UQT_03    },

    { NP_UDP_UNDEFINE       , .ip = {   0,   0,   0,   0 },   0,   0,   0,   0, .c_min_rg = 0,   0, .d_min_rg = 0,   0, RG_NONE    ,     0, FW_UQR_UNKNOWN            , FW_UQT_00    },

    { NP_DEBUG              , .ip = {   0,   0,   0,   0 },   0,   0,   0,   0, .c_min_rg = 0,   0, .d_min_rg = 0,   0, RG_NONE    ,     0, FW_NOT_USED               , FW_UQT_DEBUG },

	{ NP_TCP                , .ip = {   0,   0,   0,   0 },   0,   0,   0,   0, .c_min_rg = 0,   0, .d_min_rg = 0,   0, RG_NONE    ,     0, FW_TQR                    , FW_TQT       },

    { NP_NONE               , .ip = {   0,   0,   0,   0 },   0,   0,   0,   0, .c_min_rg = 0,   0, .d_min_rg = 0,   0, RG_NONE    ,     0, FW_NOT_USED               , FW_NOT_USED  }, 
};

/* For UDP RX */
#define UNDEFINE_UDP_IP 4
ST_IP_Range g_UDP_IP_Range[] = 
{
/*    Index          , Start Node     , End Node           , UDP Port Index */
	{ 0              , NP_QSHS_GUI    , NP_IRO_DIGITAL_MIMO, UDP_PORT_20000 },
	{ 1              , NP_AMP_SISO    , NP_AMP_SISO        , UDP_PORT_20001 },
	{ 2              , NP_AMP_MIMO    , NP_AMP_MIMO        , UDP_PORT_20002 },
	{ 3              , NP_PSU         , NP_PSU             , UDP_PORT_20003 },

	{ UNDEFINE_UDP_IP, NP_UDP_UNDEFINE, -1                 , -1             },
};

/* For UDP TX & Port Index Arrange */
ST_Port_Range g_UDP_Port_Range[UDP_PORT_MAX] = 
{
/*    UDP Port      , UDP TX Queue	*/
	{ UDP_PORT_20000, FW_UQT_00 },
	{ UDP_PORT_20001, FW_UQT_01 },
	{ UDP_PORT_20002, FW_UQT_02 },
	{ UDP_PORT_20003, FW_UQT_03 },
};

/* For TCP RX */
#define UNDEFINE_TCP_IP 1
ST_IP_Range g_TCP_IP_Range[] = 
{
/*    Index          , Start Node, End Node, UDP Port Index */
    { 0              , NP_TCP    , NP_TCP  , TCP_PORT_20010 },
	{ UNDEFINE_TCP_IP, -1        , -1      , -1             },
};

/* For TCP TX & Port Index Arrange */
ST_Port_Range g_TCP_Port_Range[TCP_PORT_MAX] = 
{
	{ TCP_PORT_20010, FW_TQT },
};

/* For Serial RX TX & Port Index Arrange */
ST_Serial_Port_Range g_Serial_Port_Range[SERIAL_MAX] = 
{
/*    Serial Port, Node Packet Type */
	{ SERIAL_GUI , NP_SERIAL_GUI },
	{ SERIAL_DTU , NP_SERIAL_DTU },
};

/* Queue Limit Table : for queue flush */
ST_Queue_Limit g_Queue_Limit_Table[] =
{
	{ FW_NOT_USED, 0 },
};

/*////////////////////////////////////////////////////////////////////////////*/
/* Local Variables                                                            */
/* IP Table */
static Dict s_IP_Table = NULL;

#define MAX_C_IP_TABLE  ( 1 )
static int s_Custom_IP_C_range [MAX_C_IP_TABLE][255] =
{
	{  16,  32,  48,  64,  80,  96, 112, 128,
	   17,  18,  19,  20,  21,  22,  23,  24,
	   33,  34,  35,  36,  37,  38,  39,  40,
	   49,  50,  51,  52,  53,  54,  55,  56,
	  145, 146, 147, 148, 149, 150, 151, 152,
	  161, 162, 163, 164, 165, 166, 167, 168,
	  177, 178, 179, 180, 181, 182, 183, 184,
	  -1, 
	} /* NP_QRO_RCU NP_QRO_DIGITAL NP_ADDON_RCU NP_ADDON_DIGITAL */
};

#define MAX_D_IP_TABLE ( 6 )
static int s_Custom_IP_D_range [MAX_D_IP_TABLE][255] =
{
	{  1,  2,  3,  4,  5,  6,  7,  8, 21, 22, 23, 24, 25, 26, 27, 28, -1, }, /* NP_QRO_RCU          */
	{ 51, 52, 53, 54, 55, 56, 57, 58, 71, 72, 73, 74, 75, 76, 77, 78, -1, }, /* NP_QRO_DIGITAL      */
	{ 11, 12, 13, 14, 15, 16, 17, 18, 31, 32, 33, 34, 35, 36, 37, 38, -1, }, /* NP_ADDON_RCU        */
	{ 61, 62, 63, 64, 65, 66, 67, 68, 81, 82, 83, 84, 85, 86, 87, 88, -1, }, /* NP_ADDON_DIGITAL    */
	{ 91, 92, 93, 94, 95, 96, 97, 98,                                 -1, }, /* NP_IRO_DIGITAL_MIMO */
	{ 61, 62, 63, 64, 65, 66, 67, 68, 81, 82, 83, 84, 85, 86, 87, 88,        	
	  91, 92, 93, 94, 95, 96, 97, 98,                                 -1, }
};

/* -------------------------------------------------------------------------- */
/* Global Functions                                                           */
/* !!!!!!!!!!!!!!!!!!!!!!!!! Check !!!!!!!!!!!!!!!!!!!!!!!!! */
#define IP_HASH_TABLE_SIZE ( 8 * 1024 )
/* !!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!! */

int Node_table_Start( )
{
	int nReturn = ERR_FAIL;

	int nLoop   = 0;
	int nLoop_c = 0;
	int nLoop_d = 0;

	int * ip_c = NULL;
	int * ip_d = NULL;

	INT32U uIPAddress = 0;
	INT32U uPortIndex = 0xFFFFFFFF;
	INT32U uRange_index = 0x00000000;
	

	ST_NodeMappingTable * pNode = NULL;

	/* Create a table of ip */
	if ( ERR_SUCCESS != DictCreate( &s_IP_Table, IP_HASH_TABLE_SIZE ) )
		goto __error_1;	

	pNode = g_NodeMappingTable;

	while ( NP_NONE != pNode->np_type )
	{
		switch ( pNode->range_type )
		{
			case RG_UNIQUE:
				uIPAddress = pNode->addr;
				break;
			case RG_D_CLS:
				uIPAddress = pNode->addr & 0x00FFFFFF;
				break;
			case RG_C_CLS:
				uIPAddress = pNode->addr & 0x0000FFFF;
				break;
			case RG_B_CLS:
				uIPAddress = pNode->addr & 0x000000FF;
				break;
			case RG_B_ONLY:
				uIPAddress = pNode->addr & 0x0000FF00;
				break;
			case RG_C_ONLY:
				uIPAddress = pNode->addr & 0x00FF0000;
				break;
			case RG_D_ONLY:
				uIPAddress = pNode->addr & 0xFF000000;
				break;
			case RG_D_CUSTOM:
				uIPAddress = pNode->addr & 0x00FFFFFF;
				break;
			case RG_C_CUSTOM:
				uIPAddress = pNode->addr & 0x0000FFFF;
				break;
			case RG_PORT:
				uIPAddress = 0xFFFFFFFF;
				break;
			case RG_NONE:
			default:
				pNode++;
				continue;
		}

		if ( RG_UNIQUE == pNode->range_type )
			uRange_index = 0;
		else
			uRange_index = pNode->range_index << 24;
		
		nLoop = 0;
		uPortIndex = 0xFFFFFFFF;

		while ( -1 != g_UDP_IP_Range[nLoop].index_port )
		{
			if ( pNode->np_type >= g_UDP_IP_Range[nLoop].node_start &&
				 pNode->np_type <= g_UDP_IP_Range[nLoop].node_end    )
			{
				uPortIndex = g_UDP_IP_Range[nLoop].index_port;
				break;
			}
			nLoop++;
		}

		if ( 0xFFFFFFFF == uPortIndex )
			fw_dbgf( D_ERR, VT_RED "Not found a port.\n" VT_END );
		else
		{
			if ( RG_D_CUSTOM == pNode->range_type )
			{
				if ( 0              >  pNode->d_idx || 
				     MAX_D_IP_TABLE <= pNode->d_idx  )
				{
					fw_dbgf( D_ERR, VT_RED "Index : Invalid\n" VT_END );
				}
				else
				{
					ip_d = s_Custom_IP_D_range[pNode->d_idx];					

					nLoop_d = 0;
					while ( -1 != ip_d[nLoop_d] )
					{
						uIPAddress &= 0x00FFFFFF;
						uIPAddress |= ( ip_d[nLoop_d] << 24 );
						
						/* Add the ipaddress and index of port 
						 * at Dict Table
						 */
						if ( ERR_SUCCESS != 
							 ( nReturn = DictInsertTwoKeyInt(
							 			  s_IP_Table               ,
										  uIPAddress               ,
										  uRange_index + uPortIndex,
										  pNode->np_type           ) ) )
							goto __error_2;

						nLoop_d++;
					}
				}

			}
			else if ( RG_C_CUSTOM == pNode->range_type  )
			{				
				if ( 0              >  pNode->c_idx || 
				     MAX_C_IP_TABLE <= pNode->c_idx  )
				{
					fw_dbgf( D_ERR, VT_RED "Index : Invalid\n" VT_END );				
				}
				else
				{
					ip_c = s_Custom_IP_C_range[pNode->c_idx];

					nLoop_c = 0;
					while ( -1 != ip_c[nLoop_c] )
					{
						uIPAddress &= 0x0000FFFF;
						uIPAddress |= ( ip_c[nLoop_c] << 16 );

						if ( 0              >  pNode->d_idx || 
						     MAX_D_IP_TABLE <= pNode->d_idx  )
						{
							fw_dbgf( D_ERR, VT_RED "Index : Invalid\n" VT_END );
						}
						else
						{
							ip_d = s_Custom_IP_D_range[pNode->d_idx];

							nLoop_d = 0;
							while ( -1 != ip_d[nLoop_d] )
							{
								uIPAddress &= 0x00FFFFFF;
								uIPAddress |= ( ip_d[nLoop_d] << 24 );
								
								/* Add the ipaddress and index of port 
								 * at Dict Table
								 */
								if ( ERR_SUCCESS != 
									 ( nReturn = DictInsertTwoKeyInt(
									 			  s_IP_Table               ,
												  uIPAddress               ,
												  uRange_index + uPortIndex,
												  pNode->np_type           ) ) )
									goto __error_2;

								nLoop_d++;
/* For Debug
					if ( 1 == uPortIndex )
					fw_dbgf( D_INFO, "Addr[%d.%d.%d.%d] Range Index[%d] Node[%d]\n"
                                     *(((INT08U *)&uIPAddress) + 0),
                                     *(((INT08U *)&uIPAddress) + 1),
                                     *(((INT08U *)&uIPAddress) + 2),
                                     *(((INT08U *)&uIPAddress) + 3),
									 uRange_index                  ,
									 pNode->np_type                );
*/
							}
						}
						
						nLoop_c++;
					}
				}
			}
			else
			{
				/* Add the ipaddress and index of port 
				 * at Dict Table
				 */
				if ( ERR_SUCCESS != ( nReturn = DictInsertTwoKeyInt(
					 							 s_IP_Table               ,
												 uIPAddress               ,
												 uRange_index + uPortIndex,
												 pNode->np_type           ) ) )
					goto __error_2;					
			}
		}

		pNode++;		
	}

	nReturn = ERR_SUCCESS;

__finally:
	return nReturn;

__error_2:
	fw_dbgf( D_ERR, "Failed to add an item.\n" );
	DictDestroy( s_IP_Table );
	goto __finally;
__error_1:
	fw_dbgf( D_ERR, "Failed to create a ip table \n" );
	goto __clear;	
__clear:
	goto __finally;	
}

int Node_table_Stop( )
{
	int nReturn = ERR_FAIL;

	if ( NULL != s_IP_Table )
		nReturn = DictDestroy( s_IP_Table );
	else
		nReturn = ERR_SUCCESS;
		
	return nReturn;
}

ST_NodeMappingTable * fw_search_node_table( int index_port, INT32U addr )
{
	ST_NodeMappingTable * pNode = NULL;
	
	int np_type = -1;
	int search_addr = 0;
	INT32U uRange_index = 0x00000000;

	INT8U b_class = 0;
	INT8U c_class = 0;
	INT8U d_class = 0;

	/* Search for RG_PORT */
	search_addr = 0xFFFFFFFF;
	if ( ERR_SUCCESS == DictSearchTwoKeyInt( s_IP_Table ,
											 search_addr,
											 index_port ,
											 &np_type   ) )
	{
		if ( NP_NETWORK_START > np_type || NP_NETWORK_END < np_type )
		{
			fw_dbgf( D_ERR, VT_RED "Error : Invalid IP Table.\n" VT_END );
			
			return NULL;
		}
		
		goto __found_;
	}
	
	/* Search for RG_UNIQUE */
	search_addr = addr;
	if ( ERR_SUCCESS == DictSearchTwoKeyInt( s_IP_Table ,
											 search_addr,
											 index_port ,
											 &np_type   ) )
	{
		if ( NP_NETWORK_START > np_type || NP_NETWORK_END < np_type )
		{
			fw_dbgf( D_ERR, VT_RED "Error : Invalid IP Table.\n" VT_END );
			
			return NULL;
		}
		
		goto __found_;
	}

	d_class = ((addr & 0xFF000000) >> 24);

	/* Search for RG_D_CLS */	
	uRange_index = 0x00000000;
	search_addr  = addr & 0x00FFFFFF;
	do {
		if ( ERR_SUCCESS == DictSearchTwoKeyInt( s_IP_Table               ,
												 search_addr              ,
												 uRange_index + index_port,
												 &np_type                 ) )
		{
			if ( NP_NETWORK_START > np_type || NP_NETWORK_END < np_type )
			{
				fw_dbgf( D_ERR, VT_RED "Error : Invalid IP Table.\n" VT_END );
				
				return NULL;
			}

			pNode = &g_NodeMappingTable[np_type];
			/* Check ip range */
			if ( d_class >= pNode->d_min_rg && d_class <= pNode->d_max_rg )
				goto __found_;
		}
		else
			break;

		uRange_index = uRange_index + 0x01000000;
	} while ( 0xFF000000 > uRange_index );

	c_class = ((addr & 0x00FF0000) >> 16);

	/* Search for RG_C_CLS */
	uRange_index = 0x00000000;
	search_addr  = addr & 0x0000FFFF;
	do {
		if ( ERR_SUCCESS == DictSearchTwoKeyInt( s_IP_Table               ,
												 search_addr              ,
												 uRange_index + index_port,
												 &np_type                 ) )
		{
			if ( NP_NETWORK_START > np_type || NP_NETWORK_END < np_type )
			{
				fw_dbgf( D_ERR, VT_RED "Error : Invalid IP Table.\n" VT_END );
				
				return NULL;
			}

			pNode = &g_NodeMappingTable[np_type];
			
			/* Check ip range */
			if ( d_class >= pNode->d_min_rg && d_class <= pNode->d_max_rg &&
			 	 c_class >= pNode->c_min_rg && c_class <= pNode->c_max_rg  )
				goto __found_;
		}
		else
			break;

		uRange_index = uRange_index + 0x01000000;
	} while ( 0xFF000000 > uRange_index );

	b_class = ((addr & 0x0000FF00) >>  8);

	/* Search for RG_B_CLS */
	uRange_index = 0x00000000;
	search_addr  = addr & 0x0000FFFF;
	do {
		if ( ERR_SUCCESS == DictSearchTwoKeyInt( s_IP_Table               ,
												 search_addr              ,
												 uRange_index + index_port,
												 &np_type                 ) )
		{
			if ( NP_NETWORK_START > np_type || NP_NETWORK_END < np_type )
			{
				fw_dbgf( D_ERR, VT_RED "Error : Invalid IP Table.\n" VT_END );
				
				return NULL;
			}

			pNode = &g_NodeMappingTable[np_type];
			
			/* Check ip range */
			if ( d_class >= pNode->d_min_rg && d_class <= pNode->d_max_rg &&
			 	 c_class >= pNode->c_min_rg && c_class <= pNode->c_max_rg &&
			 	 b_class >= pNode->b_min_rg && b_class <= pNode->b_max_rg )
				goto __found_;
		}
		else
			break;

		uRange_index = uRange_index + 0x01000000;
	} while ( 0xFF000000 > uRange_index );

	/* Search for RG_B_ONLY, RG_B_ONLY, RG_C_ONLY, RG_D_ONLY */
	search_addr = addr & 0x000000FF;
	do {
		if ( ERR_SUCCESS == DictSearchTwoKeyInt( s_IP_Table  ,
												 search_addr ,
												 index_port  ,
												 &np_type    ) )
		{
			if ( NP_NETWORK_START > np_type || NP_NETWORK_END < np_type )
			{
				fw_dbgf( D_ERR, VT_RED "Error : Invalid IP Table.\n" VT_END );
				
				return NULL;
			}

			goto __found_;
		}
		else
			break;

		search_addr = search_addr << 8;
	} while ( 0x00000000 != search_addr );

	/* Check a unknown IP Address */
	if ( -1         == g_UDP_IP_Range[UNDEFINE_UDP_IP].index_port ||
	     index_port == g_UDP_IP_Range[UNDEFINE_UDP_IP].index_port )
		np_type = g_UDP_IP_Range[UNDEFINE_UDP_IP].node_start;

__found_:
	pNode = &g_NodeMappingTable[np_type];
	
	return pNode;
}

ST_NodeMappingTable * fw_search_node_table_tcp( INT32U addr )
{
	return &g_NodeMappingTable[NP_TCP];
}
