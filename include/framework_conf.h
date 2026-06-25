#ifndef _FRAMEWORK_CONF_H_
#define _FRAMEWORK_CONF_H_

#include "core_conf.h"

extern ST_NotifyMappingTable g_ConfMappingTable[];

int * get_config_modify( void      );
int   config_save      ( CONF_TYPE );
int   config_backup_all( void      );
int   config_restore   ( char *    );

/* Configuration */
int Conf_load_to_memory  ( ST_CONF      *,
                           ST_CONF_List *,
                           void         *,
                           char         * );
                                                 
int Conf_save_from_memory( ST_CONF      *,
                           ST_CONF_List *,
                           void         *,
                           char         * );

#define CONF_LOAD_N_SAVE( OBJ_TYPE )                                                                      \
static int load_info_to_mem( ST_CONF       * config        ,                                              \
		                     ST_CONF_List  * config_list   ,                                              \
		                     OBJ_TYPE      * obj           ,                                              \
		                     int             nObject_Count )                                              \
{                                                                                                         \
	int nReturn = ERR_FAIL;                                                                               \
	int nLoop = 0;                                                                                        \
	int nLoopWhile = 0;                                                                                   \
	char szSession[100];                                                                                  \
                                                                                                          \
    int is_update = 0;                                                                                    \
                                                                                                          \
	OBJ_TYPE * obj_current = obj;                                                                         \
                                                                                                          \
	if( NULL == config || NULL == config_list ) goto __error_1;                                           \
                                                                                                          \
	while ( nLoopWhile < nObject_Count )                                                                  \
	{                                                                                                     \
		nLoop = 0;                                                                                        \
		if ( 1 == nObject_Count )                                                                         \
		{                                                                                                 \
			snprintf( szSession,                                                                          \
			          strlen(config_list[nLoop].session_key) + 1,                                         \
			          "%s", config_list[nLoop].session_key );                                             \
        }                                                                                                 \
        else                                                                                              \
        {                                                                                                 \
			snprintf( szSession,                                                                          \
			          strlen(config_list[nLoop].session_key) + 4,                                         \
			          "%s_%02d", config_list[nLoop].session_key,                                          \
			          nLoopWhile );                                                                       \
        }                                                                                                 \
		for( nLoop = 0; NULL != config_list[nLoop].session_key; nLoop++ )                                 \
		{                                                                                                 \
			obj_current = obj + nLoopWhile;	                                                              \
			nReturn = Conf_load_to_memory( config, &config_list[nLoop], (void*)obj_current, szSession );  \
                                                                                                          \
			if ( ERR_CONF_UPDATE == nReturn ) { is_update = 1; }			                              \
		}                                                                                                 \
                                                                                                          \
		nLoopWhile++;                                                                                     \
	}                                                                                                     \
                                                                                                          \
    if ( is_update ) return ERR_CONF_UPDATE ;                                                             \
                                                                                                          \
	nReturn = ERR_SUCCESS;                                                                                \
                                                                                                          \
__finally:                                                                                                \
	return nReturn;                                                                                       \
__error_1:                                                                                                \
	printf( "Error parameter. [conf_list or st_config]\n" );                                              \
	goto __finally;	                                                                                      \
}                                                                                                         \
                                                                                                          \
static int save_to_file( ST_CONF       * config        ,                                                  \
		                 ST_CONF_List  * config_list   ,                                                  \
		                 OBJ_TYPE      * obj           ,                                                  \
		                 int             nObject_Count )                                                  \
{                                                                                                         \
	int nReturn = ERR_FAIL;                                                                               \
	int nLoop = 0;                                                                                        \
	int nLoopWhile = 0;                                                                                   \
	char szSession[100];                                                                                  \
                                                                                                          \
	OBJ_TYPE * obj_current = obj;                                                                         \
                                                                                                          \
	if( NULL == config || NULL == config_list ) goto __error_1;                                           \
                                                                                                          \
	while ( nLoopWhile < nObject_Count )                                                                  \
	{                                                                                                     \
		nLoop = 0;                                                                                        \
		if ( 1 == nObject_Count )                                                                         \
		{                                                                                                 \
			snprintf( szSession,                                                                          \
			          strlen(config_list[nLoop].session_key) + 1,                                         \
			          "%s", config_list[nLoop].session_key );                                             \
        }                                                                                                 \
        else                                                                                              \
        {                                                                                                 \
			snprintf( szSession,                                                                          \
			          strlen(config_list[nLoop].session_key) + 4,                                         \
			          "%s_%02d", config_list[nLoop].session_key,                                          \
			          nLoopWhile );                                                                       \
        }                                                                                                 \
		for( nLoop = 0; NULL != config_list[nLoop].session_key; nLoop++ )                                 \
		{                                                                                                 \
			obj_current = obj + nLoopWhile;	                                                              \
                                                                                                          \
			nReturn = Conf_save_from_memory( config             ,                                         \
			                                 &config_list[nLoop],                                         \
			                                 (void*)obj_current ,                                         \
			                                 szSession          );                                        \
		}                                                                                                 \
                                                                                                          \
		nLoopWhile++;                                                                                     \
	}                                                                                                     \
                                                                                                          \
	save_conf( config );                                                                                  \
                                                                                                          \
	nReturn = ERR_SUCCESS;                                                                                \
    printf( VT_RED "Conf File Save\n" VT_END );                                                           \
__finally:                                                                                                \
	return nReturn;                                                                                       \
__error_1:                                                                                                \
	printf( "Error parameter. [conf_list or st_config]\n" );                                              \
	goto __finally;	                                                                                      \
}

#endif /* _FRAMEWORK_CONF_H_ */