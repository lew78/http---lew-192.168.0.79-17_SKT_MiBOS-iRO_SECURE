#include "common_header.h"
#include "libsemaphore.h"
#include "framework_conf.h"
#include "queue.h"
#include "update.h"

#include "debug.h"

#include "transport.h"

/*////////////////////////////////////////////////////////////////////////////*/
/* Define                                                                     */
#define INFO_NAME          "Debug"
#define LOCAL_CONF_TYPE    CONF_DEBUG

#define SEM_INDEX          FRAMEWORK_SMPR_DEBUG

/* SESSION and KEY Definition */
#define SESSION_NAME "Debug"

/*////////////////////////////////////////////////////////////////////////////*/
/* Global Variables                                                           */
extern ST_SemaphoreTable * g_framework_SemaphoreTable;

/*////////////////////////////////////////////////////////////////////////////*/
/* Local Variables                                                            */
static ST_SemaphoreTable * sem_key = NULL;

typedef ST_Debug ST_TYPE;

/* Get, Set Function Define */
IMPL_SAVE_FUNC   ( CONF_SAVE, INT08U, Debug, Enable        , 0 );
IMPL_SAVE_FUNC_IA( CONF_SAVE, INT08U, Debug, IP            , 4 );
IMPL_SAVE_FUNC   ( CONF_SAVE, INT32U, Debug, Port          , 0 );
IMPL_SAVE_FUNC   ( CONF_SAVE, INT32U, Debug, Manager       , 0 );
IMPL_SAVE_FUNC   ( CONF_SAVE, INT32U, Debug, Framework     , 0 );
IMPL_SAVE_FUNC   ( CONF_SAVE, INT32U, Debug, Update        , 0 );
IMPL_SAVE_FUNC   ( CONF_SAVE, INT32U, Debug, Transport     , 0 );
IMPL_SAVE_FUNC   ( CONF_SAVE, INT32U, Debug, Serial        , 0 );
IMPL_SAVE_FUNC   ( CONF_SAVE, INT32U, Debug, UDP           , 0 );
IMPL_SAVE_FUNC   ( CONF_SAVE, INT32U, Debug, TCP           , 0 );
IMPL_SAVE_FUNC   ( CONF_SAVE, INT32U, Debug, GPIO          , 0 );
IMPL_SAVE_FUNC   ( CONF_SAVE, INT32U, Debug, Interface     , 0 );
IMPL_SAVE_FUNC   ( CONF_SAVE, INT32U, Debug, ADC           , 0 );
IMPL_SAVE_FUNC   ( CONF_SAVE, INT32U, Debug, Queue         , 0 );
IMPL_SAVE_FUNC   ( CONF_SAVE, INT32U, Debug, Configuration , 0 );
IMPL_SAVE_FUNC   ( CONF_SAVE, INT32U, Debug, Semaphore     , 0 );
IMPL_SAVE_FUNC   ( CONF_SAVE, INT32U, Debug, Command       , 0 );
IMPL_SAVE_FUNC   ( CONF_SAVE, INT32U, Debug, Agent         , 0 );
IMPL_SAVE_FUNC   ( CONF_SAVE, INT32U, Debug, System        , 0 );
IMPL_SAVE_FUNC   ( CONF_SAVE, INT32U, Debug, GUI           , 0 );
IMPL_SAVE_FUNC   ( CONF_SAVE, INT32U, Debug, Alarm         , 0 );
IMPL_SAVE_FUNC   ( CONF_SAVE, INT32U, Debug, AMP_SISO      , 0 );
IMPL_SAVE_FUNC   ( CONF_SAVE, INT32U, Debug, AMP_MISO      , 0 );
IMPL_SAVE_FUNC   ( CONF_SAVE, INT32U, Debug, PSU           , 0 );
IMPL_SAVE_FUNC   ( CONF_SAVE, INT32U, Debug, AMP_26G_MISO  , 0 );
IMPL_SAVE_FUNC   ( CONF_SAVE, INT32U, Debug, QRO_RCU       , 0 );
IMPL_SAVE_FUNC   ( CONF_SAVE, INT32U, Debug, QRO_DIGITAL   , 0 );
IMPL_SAVE_FUNC   ( CONF_SAVE, INT32U, Debug, AddOn_RCU     , 0 );
IMPL_SAVE_FUNC   ( CONF_SAVE, INT32U, Debug, AddOn_DIGITAL , 0 );
IMPL_SAVE_FUNC   ( CONF_SAVE, INT32U, Debug, ODU           , 0 );
IMPL_SAVE_FUNC   ( CONF_SAVE, INT32U, Debug, UpNode        , 0 );
IMPL_SAVE_FUNC   ( CONF_SAVE, INT32U, Debug, VFD           , 0 );
IMPL_SAVE_FUNC   ( CONF_SAVE, INT32U, Debug, Compress_Download, 0 );
IMPL_SAVE_FUNC   ( CONF_SAVE, INT32U, Debug, Lib_Info      , 0 );
IMPL_SAVE_FUNC   ( CONF_SAVE, INT32U, Debug, Lib_Download  , 0 );
IMPL_SAVE_FUNC   ( CONF_SAVE, INT32U, Debug, Lib_Protocol  , 0 );
IMPL_SAVE_FUNC   ( CONF_SAVE, INT32U, Debug, Lib_Datetime  , 0 );
IMPL_SAVE_FUNC   ( CONF_SAVE, INT32U, Debug, Lib_System    , 0 );
IMPL_SAVE_FUNC   ( CONF_SAVE, INT32U, Debug, Lib_Database  , 0 );

/* Config List */
static ST_CONF_List s_CONF_List [] = 
{
    CONF_ITEM   ( "enable"       , "1"             , CT_INT08U_C, 0, Debug, Enable        ),
    CONF_ITEM_IA( "ip"           , "192.168.0.220" , CT_IP      , 4, Debug, IP            ),
    CONF_ITEM   ( "port"         , "20005"         , CT_INT32U_C, 0, Debug, Port          ),
    CONF_ITEM   ( "manager"      , "FFFFFF00"      , CT_INT32U  , 0, Debug, Manager       ),
    CONF_ITEM   ( "framework"    , "FFFFFF00"      , CT_INT32U  , 0, Debug, Framework     ),
    CONF_ITEM   ( "update"       , "FFFFFF00"      , CT_INT32U  , 0, Debug, Update        ),
    CONF_ITEM   ( "transport"    , "FFFFFF00"      , CT_INT32U  , 0, Debug, Transport     ),
    CONF_ITEM   ( "serial"       , "FFFFFF00"      , CT_INT32U  , 0, Debug, Serial        ),
    CONF_ITEM   ( "udp"          , "FFFFFF00"      , CT_INT32U  , 0, Debug, UDP           ),
    CONF_ITEM   ( "tcp"          , "FFFFFF00"      , CT_INT32U  , 0, Debug, TCP           ),
    CONF_ITEM   ( "gpio"         , "FFFFFF00"      , CT_INT32U  , 0, Debug, GPIO          ),
    CONF_ITEM   ( "interface"    , "FFFFFF00"      , CT_INT32U  , 0, Debug, Interface     ),
    CONF_ITEM   ( "adc"          , "FFFFFF00"      , CT_INT32U  , 0, Debug, ADC           ),
    CONF_ITEM   ( "queue"        , "FFFFFF00"      , CT_INT32U  , 0, Debug, Queue         ),
    CONF_ITEM   ( "configuration", "FFFFFF00"      , CT_INT32U  , 0, Debug, Configuration ),
    CONF_ITEM   ( "semaphore"    , "FFFFFF00"      , CT_INT32U  , 0, Debug, Semaphore     ),
    CONF_ITEM   ( "command"      , "FFFFFF00"      , CT_INT32U  , 0, Debug, Command       ),
    CONF_ITEM   ( "agent"        , "FFFFFF00"      , CT_INT32U  , 0, Debug, Agent         ),
    CONF_ITEM   ( "system"       , "FFFFFF00"      , CT_INT32U  , 0, Debug, System        ),
    CONF_ITEM   ( "gui"          , "FFFFFF00"      , CT_INT32U  , 0, Debug, GUI           ),
    CONF_ITEM   ( "alarm"        , "FFFFFF00"      , CT_INT32U  , 0, Debug, Alarm         ),
    CONF_ITEM   ( "amp_siso"     , "FFFFFF00"      , CT_INT32U  , 0, Debug, AMP_SISO      ),
    CONF_ITEM   ( "amp_miso"     , "FFFFFF00"      , CT_INT32U  , 0, Debug, AMP_MISO      ),
    CONF_ITEM   ( "psu"          , "FFFFFF00"      , CT_INT32U  , 0, Debug, PSU           ),
    CONF_ITEM   ( "amp_26g_miso" , "FFFFFF00"      , CT_INT32U  , 0, Debug, AMP_26G_MISO  ),
    CONF_ITEM   ( "qro_rcu"      , "FFFFFF00"      , CT_INT32U  , 0, Debug, QRO_RCU       ),
    CONF_ITEM   ( "qro_digital"  , "FFFFFF00"      , CT_INT32U  , 0, Debug, QRO_DIGITAL   ),
    CONF_ITEM   ( "addon_rcu"    , "FFFFFF00"      , CT_INT32U  , 0, Debug, AddOn_RCU     ),
    CONF_ITEM   ( "addon_digital", "FFFFFF00"      , CT_INT32U  , 0, Debug, AddOn_DIGITAL ),
    CONF_ITEM   ( "odu"          , "FFFFFF00"      , CT_INT32U  , 0, Debug, ODU           ),
    CONF_ITEM   ( "upnode"       , "FFFFFF00"      , CT_INT32U  , 0, Debug, UpNode        ),
    CONF_ITEM   ( "vfd"          , "FFFFFF00"      , CT_INT32U  , 0, Debug, VFD           ),  
    CONF_ITEM   ( "Compress_Download", "FFFFFF00"  , CT_INT32U  , 0, Debug, Compress_Download ),
    CONF_ITEM   ( "lib_info"     , "FFFFFF00"      , CT_INT32U  , 0, Debug, Lib_Info      ),
    CONF_ITEM   ( "lib_download" , "FFFFFF00"      , CT_INT32U  , 0, Debug, Lib_Download  ),
    CONF_ITEM   ( "lib_protocol" , "FFFFFF00"      , CT_INT32U  , 0, Debug, Lib_Protocol  ),
    CONF_ITEM   ( "lib_datetime" , "FFFFFF00"      , CT_INT32U  , 0, Debug, Lib_Datetime  ),
    CONF_ITEM   ( "lib_system"   , "FFFFFF00"      , CT_INT32U  , 0, Debug, Lib_System    ),
    CONF_ITEM   ( "lib_database" , "FFFFFF00"      , CT_INT32U  , 0, Debug, Lib_Database  ),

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
CONF_LOAD_N_SAVE( ST_Debug ); /* Import the configuration functions */
static int free_Debug( ST_Debug * );
static int config_Debug( ST_Debug * );

/* -------------------------------------------------------------------------- */
/* Allocation & Free                                                          */
/* -------------------------------------------------------------------------- */
static ST_Debug * alloc_Debug( char * unique_ID )
{
	int nReturn = ERR_FAIL;

	sem_key = g_framework_SemaphoreTable;
	
	ST_Debug * allocData = NULL;

	ST_CONF * config = NULL;

	if ( NULL == ( allocData = TK_ALLOC( ST_Debug, 1 ) ) ) 
		goto __error_1;

	if ( ERR_FAIL == ( nReturn = load_info( &config             , 
											get_Path_Config_m() ,
											unique_ID           ,
											NAME_DEBUG          ,
											CONF_DELIMITER      ,
											s_CONF_List         ,
											1                   ,
											get_Path_Config_s() ) ) )
		goto __error_2;	

	allocData->module = (INT32U *)allocData;

    /* Get, Set member function */
    IMPL_MEMBER_ALLOC_P( allocData, Debug, Enable        );    
	IMPL_MEMBER_ALLOC_A( allocData, Debug, IP            );
	IMPL_MEMBER_ALLOC_P( allocData, Debug, Port          );    
	IMPL_MEMBER_ALLOC_P( allocData, Debug, Manager       );
	IMPL_MEMBER_ALLOC_P( allocData, Debug, Framework     );
	IMPL_MEMBER_ALLOC_P( allocData, Debug, Update        );
	IMPL_MEMBER_ALLOC_P( allocData, Debug, Transport     );
	IMPL_MEMBER_ALLOC_P( allocData, Debug, Serial        );
	IMPL_MEMBER_ALLOC_P( allocData, Debug, UDP           );
	IMPL_MEMBER_ALLOC_P( allocData, Debug, TCP           );
	IMPL_MEMBER_ALLOC_P( allocData, Debug, GPIO          );
	IMPL_MEMBER_ALLOC_P( allocData, Debug, Interface     );
	IMPL_MEMBER_ALLOC_P( allocData, Debug, ADC           );
	IMPL_MEMBER_ALLOC_P( allocData, Debug, Queue         );
	IMPL_MEMBER_ALLOC_P( allocData, Debug, Configuration );
	IMPL_MEMBER_ALLOC_P( allocData, Debug, Semaphore     );
	IMPL_MEMBER_ALLOC_P( allocData, Debug, Command       );
	IMPL_MEMBER_ALLOC_P( allocData, Debug, Agent         );
	IMPL_MEMBER_ALLOC_P( allocData, Debug, System        );
	IMPL_MEMBER_ALLOC_P( allocData, Debug, GUI           );
	IMPL_MEMBER_ALLOC_P( allocData, Debug, Alarm         );
	IMPL_MEMBER_ALLOC_P( allocData, Debug, AMP_SISO      );
	IMPL_MEMBER_ALLOC_P( allocData, Debug, AMP_MISO      );
	IMPL_MEMBER_ALLOC_P( allocData, Debug, PSU  );
	IMPL_MEMBER_ALLOC_P( allocData, Debug, AMP_26G_MISO  );
	IMPL_MEMBER_ALLOC_P( allocData, Debug, QRO_RCU       );
	IMPL_MEMBER_ALLOC_P( allocData, Debug, QRO_DIGITAL   );
	IMPL_MEMBER_ALLOC_P( allocData, Debug, AddOn_RCU     );
	IMPL_MEMBER_ALLOC_P( allocData, Debug, AddOn_DIGITAL );
	IMPL_MEMBER_ALLOC_P( allocData, Debug, ODU           );
	IMPL_MEMBER_ALLOC_P( allocData, Debug, UpNode        );
	IMPL_MEMBER_ALLOC_P( allocData, Debug, VFD           );	
	IMPL_MEMBER_ALLOC_P( allocData, Debug, Compress_Download );
	IMPL_MEMBER_ALLOC_P( allocData, Debug, Lib_Info      );
	IMPL_MEMBER_ALLOC_P( allocData, Debug, Lib_Download  );
	IMPL_MEMBER_ALLOC_P( allocData, Debug, Lib_Protocol  );
	IMPL_MEMBER_ALLOC_P( allocData, Debug, Lib_Datetime  );
	IMPL_MEMBER_ALLOC_P( allocData, Debug, Lib_System    );
	IMPL_MEMBER_ALLOC_P( allocData, Debug, Lib_Database  );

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
		config_Debug( allocData );
	}	

__finally:

	return allocData;

__error_2:
	printf( FUNC_S "Failed to load the configuration. \n", __FUNCTION__ );
	free_Debug( allocData );
	goto __finally;
__error_1:
	printf( FUNC_S "Failed to allocate memory. \n", __FUNCTION__ );
	goto __finally;	
}

static int free_Debug( ST_Debug * freeData )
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
	printf( FUNC_S "input NULL data. \n", __FUNCTION__ );
	goto __finally;
	
}

static int config_Debug( ST_Debug * configData )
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
	printf( FUNC_S "Failed to save config \n", __FUNCTION__ );
	goto __finally;
}

/* -------------------------------------------------------------------------- */
/* Module Init & Release                                                      */
/* -------------------------------------------------------------------------- */
/* Notify Callback Config */
static int callback_notify_config( void * pObject )
{
	int nReturn = ERR_SUCCESS;

	ST_Debug * pDebug = (ST_Debug * )pObject;

	/* Save configuration file */
	if ( NULL != pDebug && LOCAL_CONF_TYPE == pDebug->Conf_Type )
	{
		config_Debug( pDebug );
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

		s_arrnotify[0].notify_type = LOCAL_CONF_TYPE;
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
	printf( FUNC_S "Failed to allocate memory.\n", __FUNCTION__ );	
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
	
	fun_tbl[MODULE_DEBUG] = &s_func_table;

	return ERR_SUCCESS;
}

/* -------------------------------------------------------------------------- */
/* Module Register                                                            */
/* -------------------------------------------------------------------------- */
ST_Debug * Debug_Register( ST_Function_Table ** fun_tbl  ,
                           char              *  unique_ID )
{
	ST_Debug * allocData = NULL;	

	if ( NULL == ( allocData = alloc_Debug( unique_ID ) ) )
		goto __error_1;

	if ( ERR_FAIL == Init() )
		goto __error_2;
		
	/* Function Table Register */
	if ( ERR_FAIL == Set_Function_Table( fun_tbl ) )
		goto __error_3;	

__finally:
	return allocData;

__error_3:
	printf( FUNC_S "Failed to set a function table. \n", __FUNCTION__ );	
	Release();
	TK_FREE( allocData );
	goto __finally;
__error_2:
	printf( FUNC_S "Init failed. \n", __FUNCTION__ );	
	TK_FREE( allocData );
	goto __finally;	
__error_1:
	printf( FUNC_S "calloc failed. \n", __FUNCTION__ );
	allocData = NULL;
	goto __finally;
}

int Debug_Unregister( ST_Debug * freeData )
{
	if ( NULL == freeData ) 
		printf( FUNC_S "Parameter is NULL. \n", __FUNCTION__ );
	else
		TK_FREE( freeData );

	Release();
	
	return ERR_SUCCESS;	
}

/* -------------------------------------------------------------------------- */
/* External Functions                                                         */
/* -------------------------------------------------------------------------- */

