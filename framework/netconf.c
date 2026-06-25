#include "common_header.h"
#include "libsemaphore.h"
#include "framework_conf.h"
#include "queue.h"
#include "update.h"

#include "core_conf.h"
#include "debug.h"
#include "transport.h"

#include "netconf.h"
#include "hash.h"

/*////////////////////////////////////////////////////////////////////////////*/
/* Define                                                                     */
#define INFO_NAME          "NetConf"
#define LOCAL_CONF_TYPE    CONF_NETCONF

#define SEM_INDEX          FRAMEWORK_SMPR_NETCONF

/* SESSION and KEY Definition */
#define SESSION_NAME "NetConf"

/*////////////////////////////////////////////////////////////////////////////*/
/* Global Variables                                                           */
extern ST_SemaphoreTable * g_framework_SemaphoreTable;

/*////////////////////////////////////////////////////////////////////////////*/
/* Local Variables                                                            */
static ST_SemaphoreTable * sem_key = NULL;

typedef ST_NetConf ST_TYPE;

/* Get, Set Function Define */
IMPL_SAVE_FUNC_IA( CONF_SAVE, INT08U, NetConf, IP          , 4 );
IMPL_SAVE_FUNC_IA( CONF_SAVE, INT08U, NetConf, MAC         , 6 );
IMPL_SAVE_FUNC_IA( CONF_SAVE, INT08U, NetConf, GW          , 4 );
IMPL_SAVE_FUNC_IA( CONF_SAVE, INT08U, NetConf, SM          , 4 );
IMPL_SAVE_FUNC_IA( CONF_SAVE, INT08U, NetConf, USBIP       , 4 );
IMPL_SAVE_FUNC_IA( CONF_SAVE, INT08U, NetConf, USBMAC      , 6 );
IMPL_SAVE_FUNC_IA( CONF_SAVE, INT08U, NetConf, USBGW       , 4 );
IMPL_SAVE_FUNC_IA( CONF_SAVE, INT08U, NetConf, USBSM       , 4 );
IMPL_SAVE_FUNC   ( CONF_SAVE, INT08U, NetConf, RebootStatus, 1 );
IMPL_SAVE_FUNC_IA( CONF_SAVE, INT16U, NetConf, IP6         , 8 );
IMPL_SAVE_FUNC   ( CONF_SAVE, INT08U, NetConf, IP6_PRFX    , 1 );
IMPL_SAVE_FUNC_IA( CONF_SAVE, INT16U, NetConf, GW6         , 8 );

/* Config List */
static ST_CONF_List s_CONF_List [] = 
{
	CONF_ITEM( "IP"          , "192.168.0.198"        , CT_IP    , 4 , NetConf, IP_a         ),
	CONF_ITEM( "MAC"         , "000000E100CC"         , CT_INT08U, 6 , NetConf, MAC_a        ),
	CONF_ITEM( "GW"          , "192.168.0.1"          , CT_IP    , 4 , NetConf, GW_a         ),
	CONF_ITEM( "SM"          , "255.255.0.0"          , CT_IP    , 4 , NetConf, SM_a         ),

	CONF_ITEM( "USBIP"       , "192.168.0.2"          , CT_IP    , 4 , NetConf, USBIP_a      ),
	CONF_ITEM( "USBMAC"      , "0200C0082002"         , CT_INT08U, 6 , NetConf, USBMAC_a     ),
	CONF_ITEM( "USBGW"       , "192.168.0.1"          , CT_IP    , 4 , NetConf, USBGW_a      ),
	CONF_ITEM( "USBSM"       , "255.255.0.0"          , CT_IP    , 4 , NetConf, USBSM_a      ),

	CONF_ITEM( "RebootStatus", "01"                   , CT_INT08U, 1 , NetConf, RebootStatus ),

	CONF_ITEM( "IP6"         , "fe80:0:0:0:0:0:c0a8:2", CT_IP6   , 39, NetConf, IP6_a        ),
	CONF_ITEM( "IP6_PRFX"    , "40"                   , CT_INT08U, 1 , NetConf, IP6_PRFX     ),
	CONF_ITEM( "GW6"         , "fe80:0:0:0:0:0:c0a8:1", CT_IP6   , 39, NetConf, GW6_a        ),

    { NULL, { NULL, "00"},  0, 0, NULL, NULL }
};

/*////////////////////////////////////////////////////////////////////////////*/
/* Debug                                                                      */
#define D_ERR ( D_CONFIGURATION | D2_ERR )

/*////////////////////////////////////////////////////////////////////////////*/
/* local variables                                                            */
static ST_Function_Table   s_func_table ;
static ST_NOTIFY_FUNC    * s_arrnotify  ;


/*////////////////////////////////////////////////////////////////////////////*/
/* local functions                                                            */
CONF_LOAD_N_SAVE( ST_NetConf ); /* Import the configuration functions */
static int free_NetConf( ST_NetConf * );
static int config_NetConf( ST_NetConf * );

static ST_NetConf * alloc_NetConf( char * unique_ID )
{
	int nReturn = ERR_FAIL;

	sem_key = g_framework_SemaphoreTable;
	
	ST_NetConf * allocData      = NULL;

	ST_CONF * config = NULL;

	if ( NULL == ( allocData = TK_ALLOC( ST_NetConf, 1 ) ) ) 
		goto __error_1;

	if ( ERR_FAIL == ( nReturn = load_info( &config             , 
											get_Path_Config_m() ,
											unique_ID           ,
											INFO_NAME           ,
											CONF_DELIMITER      ,
											s_CONF_List         ,
											1                   ,
											get_Path_Config_s() ) ) )
		goto __error_2;	

    /* Get, Set member function */	    
	IMPL_MEMBER_ALLOC_A( allocData, NetConf, IP           );
	IMPL_MEMBER_ALLOC_A( allocData, NetConf, MAC          );
	IMPL_MEMBER_ALLOC_A( allocData, NetConf, GW           );
	IMPL_MEMBER_ALLOC_A( allocData, NetConf, SM           );

	IMPL_MEMBER_ALLOC_A( allocData, NetConf, USBIP        );
	IMPL_MEMBER_ALLOC_A( allocData, NetConf, USBMAC       );
	IMPL_MEMBER_ALLOC_A( allocData, NetConf, USBGW        );
	IMPL_MEMBER_ALLOC_A( allocData, NetConf, USBSM        );
	
	IMPL_MEMBER_ALLOC_P( allocData, NetConf, RebootStatus );

	IMPL_MEMBER_ALLOC_A( allocData, NetConf, IP6          );
	IMPL_MEMBER_ALLOC_P( allocData, NetConf, IP6_PRFX     );
	IMPL_MEMBER_ALLOC_A( allocData, NetConf, GW6          );

	memcpy( allocData->Unique_ID, unique_ID, strlen(unique_ID) + 1 );

	allocData->Conf_Type = LOCAL_CONF_TYPE;
	allocData->Conf_List = s_CONF_List    ;
	allocData->Conf      = config         ;

	/* Load form config info to memory( structure object ) */
	if ( ERR_CONF_UPDATE == load_info_to_mem( config     , 
	                                          s_CONF_List,
	                                          allocData  ,
	                                          1          ) )
	{
		config_NetConf( allocData );	
	}
	
__finally:

	return allocData;

__error_2:
	fw_dbgf( D_ERR, "Failed to load the configuration. \n" );
	free_NetConf( allocData );
	goto __finally;
__error_1:
	fw_dbgf( D_ERR, "Failed to allocate memory. \n" );
	goto __finally;	
}

static int free_NetConf( ST_NetConf * freeData )
{
	int nReturn = ERR_FAIL;

	if ( NULL == freeData )
		goto __error_1;

	release_conf( freeData->Conf );

	TK_FREE( freeData );	

	nReturn = ERR_SUCCESS;

__finally:
	return nReturn;
	
__error_1:
	fw_dbgf( D_ERR, "input NULL data. \n" );
	goto __finally;
	
}

static int config_NetConf( ST_NetConf * configData )
{
	int nReturn = ERR_FAIL;

	if ( ERR_FAIL == ( nReturn = save_to_file( configData->Conf     , 
					                           configData->Conf_List, 
					                           configData           , 
					                           1                    ) ) )
		goto __error_1;

	nReturn = ERR_SUCCESS;

__finally:
	return nReturn;
	
__error_1:
	fw_dbgf( D_ERR, "Failed to save config \n" );
	goto __finally;
}

/* -------------------------------------------------------------------------- */
/* Module Init & Release                                                      */
/* -------------------------------------------------------------------------- */
/* Notify Callback Config */
static int callback_notify_config( void * pObject )
{
	int nReturn = ERR_SUCCESS;

	ST_NetConf * pNetConf = (ST_NetConf * )pObject;

	/* Save configuration file */
	if ( NULL != pNetConf && LOCAL_CONF_TYPE == pNetConf->Conf_Type )
	{
		config_NetConf( pNetConf );
	}

	return nReturn;
}

static int Init( )
{
	int nReturn = ERR_FAIL;	
	
	/* 1. Notify receive function : Optional */
	{
		s_arrnotify = TK_ALLOC( ST_NOTIFY_FUNC, 1 );

		if ( NULL == s_arrnotify ) goto __error_1;

		s_arrnotify[0].notify_type = NOTIFY_CONFIG;
		s_arrnotify[0].func_notify = callback_notify_config;
	}

	/* 2. Set interval callback : Optional */

	/* 3. Packet receive function : Mandatory */

	/* 4. Callback function table : Mandatory */
	{
		s_func_table.p_notify = &s_arrnotify;
		s_func_table.notify_count = 1;
	}
	
	nReturn = ERR_SUCCESS;

__finally:
	return nReturn;

__error_1:
	fw_dbgf( D_ERR, "Failed to allocate memory.\n" );	
	goto __finally;
}

static int Release( )
{
	TK_FREE( s_arrnotify );

	return ERR_SUCCESS;
}

static int Set_Function_Table( ST_Function_Table ** fun_tbl )
{
	int nReturn = ERR_FAIL;

	if ( NULL == fun_tbl ) return nReturn;
	
	fun_tbl[MODULE_NETCONF] = &s_func_table;

	return ERR_SUCCESS;
}

/* -------------------------------------------------------------------------- */
/* Module Register                                                            */
/* -------------------------------------------------------------------------- */
ST_NetConf * NetConf_Register( ST_Function_Table ** fun_tbl     ,
                               int                  nCreateCount,
                               char              *  unique_ID   )
{
	ST_NetConf * allocData = NULL;	

	if ( NULL == ( allocData = alloc_NetConf( unique_ID ) ) )
		goto __error_1;

	if ( ERR_FAIL == Init() )
		goto __error_2;
		
	/* Function Table Register */
	if ( ERR_FAIL == Set_Function_Table( fun_tbl ) )
		goto __error_3;	

__finally:
	return allocData;

__error_3:
	fw_dbgf( D_ERR, "Failed to set a function table. \n" );	
	Release();
	TK_FREE( allocData );
	goto __finally;
__error_2:
	fw_dbgf( D_ERR, "Init failed. \n" );	
	TK_FREE( allocData );
	goto __finally;	
__error_1:
	fw_dbgf( D_ERR, "calloc failed. \n" );
	allocData = NULL;
	goto __finally;
	
}

int NetConf_Unregister( ST_NetConf * freeData )
{
	if ( NULL == freeData ) 
		fw_dbgf( D_ERR, "Parameter is NULL. \n" );
	else
		TK_FREE( freeData );

	Release();
	
	return ERR_SUCCESS;	
}

/* -------------------------------------------------------------------------- */
/* External Functions                                                         */
/* -------------------------------------------------------------------------- */

