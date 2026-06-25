#include "common_header.h"
#include "agent_define.h"
#include "libsemaphore.h"
#include "framework.h"
#include "queue.h"

#include "core_conf.h"
#include "debug.h"
#include "transport.h"

#include "framework_conf.h"

/*////////////////////////////////////////////////////////////////////////////*/
/* Debug                                                                      */
#define D_CHECK1 ( D_CONFIGURATION | D2_DEBUG | D1_L0 )
#define D_CHECK2 ( D_CONFIGURATION | D2_DEBUG | D1_L1 )

/* For Configuration Modify Flag */
static int s_config_is_modify = 0;

ST_NotifyMappingTable g_ConfMappingTable[] =
{
	{ CONF_NETCONF           , MODULE_NETCONF      },
	{ CONF_DEBUG             , MODULE_DEBUG        },
};

ST_NotifyMappingTable g_ConfMappingTable_FW[] =
{
	{ 0, 0 },
};

int * get_config_modify( void )
{
	return &s_config_is_modify;
}

int Conf_load_to_memory( ST_CONF      * st_config     , 
                         ST_CONF_List * conf_list     , 
                         void         * obj_current   ,
                         char         * ssession_name )
{
	int nReturn = ERR_FAIL;

	int is_update = 0;

	char * pValue = NULL;
	INT32S sValue = 0   ;
	INT32U uValue = 0   ;
	char * endptr = NULL;

	BYTE * byteValue = NULL;	

	set_v_INT08U set_INT08U = NULL;
	set_v_INT08S set_INT08S = NULL;
	set_v_INT16U set_INT16U = NULL;
	set_v_INT16S set_INT16S = NULL;
	set_v_INT32U set_INT32U = NULL;
	set_v_INT32S set_INT32S = NULL;

	set_v_INT08U_a set_INT08U_a = NULL;
	set_v_INT08S_a set_INT08S_a = NULL;
	set_v_INT16U_a set_INT16U_a = NULL;
	set_v_INT16S_a set_INT16S_a = NULL;
	set_v_INT32U_a set_INT32U_a = NULL;
	set_v_INT32S_a set_INT32S_a = NULL;

	set_int_func    set_int  = NULL;

	pValue = conf_session_get_value( st_config                     ,
	                                 ssession_name                 ,
	                                 conf_list->element.element_key );
#if 0 /* For Debugging */
	printf( "Load Config S[%-*s] K[%-*s] V[%-*s]\n"                    ,
                                      20,ssession_name                 , 
                                      20,conf_list->element.element_key,
                                      20,pValue                         );
#endif

	if( NULL == pValue )
	{
		pValue = conf_session_set_value( st_config                     ,
						                 ssession_name                 ,
						                 conf_list->element.element_key,
						                 conf_list->element.value      );
		is_update = 1;
	}
	
	if( NULL != pValue )
	{
		if ( 0 == conf_list->ct_data_size || 1 == conf_list->ct_data_size )
		{
			if ( CT_INT08U == conf_list->ct_data_type )
			{
				set_INT08U = conf_list->set_func;
				uValue = (INT08U)strtoul(pValue, &endptr, 16);
				set_INT08U( obj_current, (void*)&uValue );	
			}
			else if ( CT_INT08S == conf_list->ct_data_type )
			{
				set_INT08S = conf_list->set_func;
				sValue = (INT08S)strtol(pValue, &endptr, 16);
				set_INT08S( obj_current, (void*)&sValue );
			}
			else if ( CT_INT16U == conf_list->ct_data_type )
			{
				set_INT16U = conf_list->set_func;
				uValue = (INT16U)strtoul(pValue, &endptr, 16);
				set_INT16U( obj_current, (void*)&uValue );
			}
			else if ( CT_INT16S == conf_list->ct_data_type )
			{
				set_INT16S = conf_list->set_func;
				sValue = (INT16S)strtol(pValue, &endptr, 16);
				set_INT16S( obj_current, (void*)&sValue );
			}
			else if ( CT_INT32U == conf_list->ct_data_type )
			{
				set_INT32U = conf_list->set_func;
				uValue = (INT32U)strtoul(pValue, &endptr, 16);
				set_INT32U( obj_current, (void*)&uValue );
			}
			else if ( CT_INT32S == conf_list->ct_data_type )
			{
				set_INT32S = conf_list->set_func;
				sValue = (INT32S)strtol(pValue, &endptr, 16);
				set_INT32S( obj_current, (void*)&sValue );
			}
			else if ( CT_INT == conf_list->ct_data_type )
			{
				set_int = conf_list->set_func;
				sValue = (int)strtol(pValue, &endptr, 16);
				set_int( obj_current, sValue );
			}
			else if ( CT_INT08U_C == conf_list->ct_data_type )
			{
				set_INT08U = conf_list->set_func;
				uValue = (INT08U)strtoul(pValue, &endptr, 10);
				set_INT08U( obj_current, (void*)&uValue );	
			}
			else if ( CT_INT08S_C == conf_list->ct_data_type )
			{
				set_INT08S = conf_list->set_func;
				sValue = (INT08S)strtol(pValue, &endptr, 10);
				set_INT08S( obj_current, (void*)&sValue );
			}
			else if ( CT_INT16U_C == conf_list->ct_data_type )
			{
				set_INT16U = conf_list->set_func;
				uValue = (INT16U)strtoul(pValue, &endptr, 10);
				set_INT16U( obj_current, (void*)&uValue );
			}
			else if ( CT_INT16S_C == conf_list->ct_data_type )
			{
				set_INT16S = conf_list->set_func;
				sValue = (INT16S)strtol(pValue, &endptr, 10);
				set_INT16S( obj_current, (void*)&sValue );
			}
			else if ( CT_INT32U_C == conf_list->ct_data_type )
			{				
				set_INT32U = conf_list->set_func;
				uValue = (INT32U)strtoul(pValue, &endptr, 10);
				set_INT32U( obj_current, (void*)&uValue );
			}
			else if ( CT_INT32S_C == conf_list->ct_data_type )
			{
				set_INT32S = conf_list->set_func;
				sValue = (INT32S)strtol(pValue, &endptr, 10);
				set_INT32S( obj_current, (void*)&sValue );
			}
		}
		else if ( 1 < conf_list->ct_data_size )
		{
#if 0 /* For Debugging */
	printf( "Array [%s]\n", pValue );  				
#endif			
			if ( CT_INT08U == conf_list->ct_data_type )
			{
				byteValue = TK_ALLOC( BYTE, conf_list->ct_data_size );
				hexa2byte( pValue, conf_list->ct_data_size, byteValue );
				set_INT08U_a = conf_list->set_func;
				set_INT08U_a( obj_current, ( void * )byteValue );
			}
			else if ( CT_INT08S == conf_list->ct_data_type )
			{
				byteValue = TK_ALLOC( BYTE, conf_list->ct_data_size );				
				hexa2byte( pValue, conf_list->ct_data_size, byteValue );
				set_INT08S_a = conf_list->set_func;
				set_INT08S_a( obj_current, ( void * )byteValue );	
			}
			else if ( CT_INT16U == conf_list->ct_data_type )
			{
				byteValue = TK_ALLOC( BYTE, conf_list->ct_data_size * sizeof(INT16U) );
				hexa2byte( pValue, conf_list->ct_data_size * sizeof(INT16U), byteValue );
				set_INT16U_a = conf_list->set_func;
				set_INT16U_a( obj_current, ( void * )byteValue );	
			}
			else if ( CT_INT16S == conf_list->ct_data_type )
			{
				byteValue = TK_ALLOC( BYTE, conf_list->ct_data_size * sizeof(INT16S) );
				hexa2byte( pValue, conf_list->ct_data_size * sizeof(INT16S), byteValue );			
				set_INT16S_a = conf_list->set_func;
				set_INT16S_a( obj_current, ( void * )byteValue );	
			}
			else if ( CT_INT32U == conf_list->ct_data_type )
			{
				byteValue = TK_ALLOC( BYTE, conf_list->ct_data_size * sizeof(INT32U) );
				hexa2byte( pValue, conf_list->ct_data_size * sizeof(INT32U), byteValue );			
				set_INT32U_a = conf_list->set_func;
				set_INT32U_a( obj_current, ( void * )byteValue );	
			}
			else if ( CT_INT32S == conf_list->ct_data_type )
			{
				byteValue = TK_ALLOC( BYTE, conf_list->ct_data_size * sizeof(INT32S) );
				hexa2byte( pValue, conf_list->ct_data_size * sizeof(INT32S), byteValue );			
				set_INT32S_a = conf_list->set_func;
				set_INT32S_a( obj_current, ( void * )byteValue );	
			}
			else if ( CT_IP == conf_list->ct_data_type )
			{
				char workValue[256] ;
				char * token   = NULL;
				char * saveptr2 = NULL;
				INT08U * puValue = (INT08U*)&uValue;				

				set_INT08U_a = conf_list->set_func;

				memset( workValue, '\0'  , 256 );
				memcpy( workValue, pValue, strlen(pValue) );
				
				if ( NULL != ( token = strtok_r( workValue, ".", &saveptr2 ) ) )
					puValue[0] = (INT08U)strtoul(token, &endptr, 10);
									
				if ( NULL != ( token = strtok_r( NULL, ".", &saveptr2 ) ) )
					puValue[1] = (INT08U)strtoul(token, &endptr, 10);
					
				if ( NULL != ( token = strtok_r( NULL, ".", &saveptr2 ) ) )
					puValue[2] = (INT08U)strtoul(token, &endptr, 10);
					
				if ( NULL != ( token = strtok_r( NULL, ".", &saveptr2 ) ) )
					puValue[3] = (INT08U)strtoul(token, &endptr, 10);

				set_INT08U_a( obj_current, ( void * )puValue );

			}			
			else if ( CT_IP6 == conf_list->ct_data_type )
			{
				char workValue[256] ;
				char * token   = NULL;				
				char * saveptr2 = NULL;
				unsigned long long ulValue = 0;
				
				INT16U * puValue = (INT16U*)&ulValue;
				set_INT16U_a = conf_list->set_func;
				
				int index=0;
				memset( workValue, '\0'  , 256 );
				memcpy( workValue, pValue, strlen(pValue) );
				
				token = strtok_r( workValue, ":", &saveptr2 );				
				while (token != NULL) {
					puValue[index] =(INT16U)strtoul(token, &endptr, 16);	
					token = strtok_r(NULL, ":", &saveptr2);
					index++;
				}
				
				set_INT16U_a( obj_current, ( void * )puValue );
				
			}			
			else if ( CT_CHAR == conf_list->ct_data_type )
			{
				set_INT08S_a = conf_list->set_func;
				set_INT08S_a( obj_current, ( char * )pValue );
			}

			if ( CT_CHAR != conf_list->ct_data_type )
			{
				TK_FREE( byteValue );
			}
		}
	}

	if ( is_update )
		nReturn = ERR_CONF_UPDATE;
	else	
		nReturn = ERR_SUCCESS;

	return nReturn;

}

int Conf_save_from_memory( ST_CONF      * st_config     ,
                           ST_CONF_List * conf_list     , 
                           void         * obj_current   ,
                           char         * ssession_name )
{
	int nReturn = ERR_FAIL;

	char * pValue = NULL;

	BYTE * byteValue = NULL;

	char buffer[1024];

	get_v_INT08U get_INT08U = NULL;
	get_v_INT08S get_INT08S = NULL;
	get_v_INT16U get_INT16U = NULL;
	get_v_INT16S get_INT16S = NULL;
	get_v_INT32U get_INT32U = NULL;
	get_v_INT32S get_INT32S = NULL;

	get_v_INT08U_a get_INT08U_a = NULL;
	get_v_INT08S_a get_INT08S_a = NULL;
	get_v_INT16U_a get_INT16U_a = NULL;
	get_v_INT16S_a get_INT16S_a = NULL;
	get_v_INT32U_a get_INT32U_a = NULL;
	get_v_INT32S_a get_INT32S_a = NULL;

	get_int_func    get_int  = NULL;

	INT08U temp_INT08U = 0;
	INT08S temp_INT08S = 0;
	INT16U temp_INT16U = 0;
	INT16S temp_INT16S = 0;	
	INT32U temp_INT32U = 0;
	INT32S temp_INT32S = 0;	

	pValue = conf_session_get_value( st_config                     ,
	                                 ssession_name                 ,
	                                 conf_list->element.element_key );	
	
#if 0 /* For Debugging */
	fw_dbg( D_CHECK2, "\n\n 1 save Config S[%-*s] K[%-*s] V[%-*s]\n"          ,
                                            20, ssession_name                 , 
                                            20, conf_list->element.element_key,
                                            20, pValue                        );        
#endif

	if( NULL == pValue )
	{
		pValue = conf_session_set_value( st_config                     ,
					                     ssession_name                 ,
					                     conf_list->element.element_key,
					                     conf_list->element.value      );
	}
	
	if( NULL != pValue )
	{
		if ( 0 == conf_list->ct_data_size || 1 == conf_list->ct_data_size )
		{
			if ( CT_INT08U == conf_list->ct_data_type )
			{
				get_INT08U = conf_list->get_func;
				temp_INT08U = get_INT08U( obj_current );
				byte2hex( (BYTE*)&temp_INT08U, sizeof(temp_INT08U), buffer );
#if 0 /* For Debugging */
fw_dbg( D_CHECK2, " 2 save Config S[%-*s] K[%-*s] V[%-*s]\n"       ,
                                  20,conf_list->session_key        , 
                                  20,conf_list->element.element_key,
                                  20,buffer                        );  
#endif
			}
			else if ( CT_INT08S == conf_list->ct_data_type )
			{
				get_INT08S = conf_list->get_func;
				temp_INT08S = get_INT08S( obj_current );
				byte2hex( (BYTE*)&temp_INT08S, sizeof(temp_INT08S), buffer );

#if 0 /* For Debugging */
fw_dbg( D_CHECK2, " 2 save Config S[%-*s] K[%-*s] V[%-*s]\n"       ,
                                  20,conf_list->session_key        , 
                                  20,conf_list->element.element_key,
                                  20,buffer                        );  
#endif
			}
			else if ( CT_INT16U == conf_list->ct_data_type )
			{
				get_INT16U = conf_list->get_func;
				temp_INT16U = get_INT16U( obj_current );
				byte2hex_r( (BYTE*)&temp_INT16U, sizeof(temp_INT16U), buffer );
			}
			else if ( CT_INT16S == conf_list->ct_data_type )
			{
				get_INT16S = conf_list->get_func;
				temp_INT16S = get_INT16S( obj_current );
				byte2hex_r( (BYTE*)&temp_INT16S, sizeof(temp_INT16S), buffer );
			}
			else if ( CT_INT32U == conf_list->ct_data_type )
			{
				get_INT32U = conf_list->get_func;
				temp_INT32U = get_INT32U( obj_current );
				byte2hex_r( (BYTE*)&temp_INT32U, sizeof(temp_INT32U), buffer );
			}
			else if ( CT_INT32S == conf_list->ct_data_type )
			{
				get_INT32S = conf_list->get_func;
				temp_INT32S = get_INT32S( obj_current );
				byte2hex_r( (BYTE*)&temp_INT32S, sizeof(temp_INT32S), buffer );
			}
			else if ( CT_INT == conf_list->ct_data_type )
			{
				get_int = conf_list->get_func;
				temp_INT32S = get_int( obj_current );
				byte2hex_r( (BYTE*)&temp_INT32S, sizeof(temp_INT32S), buffer );
			}
			else if ( CT_INT08U_C == conf_list->ct_data_type )
			{
				get_INT08U = conf_list->get_func;
				temp_INT08U = get_INT08U( obj_current );
				snprintf( buffer, sizeof(buffer), "%u", temp_INT08U );	//semgrep	sprintf( buffer, "%u", temp_INT08U );
			}
			else if ( CT_INT08S_C == conf_list->ct_data_type )
			{
				get_INT08S = conf_list->get_func;
				temp_INT08S = get_INT08S( obj_current );
				snprintf( buffer, sizeof(buffer), "%d", temp_INT08S );	//semgrep	sprintf( buffer, "%d", temp_INT08S );
			}
			else if ( CT_INT16U_C == conf_list->ct_data_type )
			{
				get_INT16U = conf_list->get_func;
				temp_INT16U = get_INT16U( obj_current );
				snprintf( buffer, sizeof(buffer), "%u", temp_INT16U );	//semgrep	sprintf( buffer, "%u", temp_INT16U );
			}
			else if ( CT_INT16S_C == conf_list->ct_data_type )
			{
				get_INT16S = conf_list->get_func;
				temp_INT16S = get_INT16S( obj_current );
				snprintf( buffer, sizeof(buffer), "%d", temp_INT16S );	//semgrep	sprintf( buffer, "%d", temp_INT16S );
			}
			else if ( CT_INT32U_C == conf_list->ct_data_type )
			{
				get_INT32U = conf_list->get_func;
				temp_INT32U = get_INT32U( obj_current );
				snprintf( buffer, sizeof(buffer), "%u", temp_INT32U );	//semgrep	sprintf( buffer, "%u", temp_INT32U );
			}
			else if ( CT_INT32S_C == conf_list->ct_data_type )
			{
				get_INT32S = conf_list->get_func;
				temp_INT32S = get_INT32S( obj_current );
				snprintf( buffer, sizeof(buffer), "%d", temp_INT32S );	//semgrep	sprintf( buffer, "%d", temp_INT32S );
			}
		
		}
		else if ( 1 < conf_list->ct_data_size )
		{
			if ( CT_INT08U == conf_list->ct_data_type )
			{
				byteValue = TK_ALLOC( BYTE, conf_list->ct_data_size );	
				get_INT08U_a = conf_list->get_func;
				get_INT08U_a( obj_current, ( INT08U * )byteValue );
				byte2hex( byteValue, conf_list->ct_data_size, buffer );
			}
			else if ( CT_INT08S == conf_list->ct_data_type )
			{
				byteValue = TK_ALLOC( BYTE, conf_list->ct_data_size );
				get_INT08S_a = conf_list->get_func;
				get_INT08S_a( obj_current, ( INT08S * )byteValue );	
				byte2hex( byteValue, conf_list->ct_data_size, buffer );
			}
			else if ( CT_INT16U == conf_list->ct_data_type )
			{
				byteValue = TK_ALLOC( BYTE, conf_list->ct_data_size * sizeof(INT16U) );
				get_INT16U_a = conf_list->get_func;
				get_INT16U_a( obj_current, ( INT16U * )byteValue );
				byte2hex( byteValue, conf_list->ct_data_size * sizeof(INT16U), buffer );
			}
			else if ( CT_INT16S == conf_list->ct_data_type )
			{
				byteValue = TK_ALLOC( BYTE, conf_list->ct_data_size * sizeof(INT16S) );
				get_INT16S_a = conf_list->get_func;
				get_INT16S_a( obj_current, ( INT16S * )byteValue );
				byte2hex( byteValue, conf_list->ct_data_size * sizeof(INT16S), buffer );
			}
			else if ( CT_INT32U == conf_list->ct_data_type )
			{
				byteValue = TK_ALLOC( BYTE, conf_list->ct_data_size * sizeof(INT32U) );
				get_INT32U_a = conf_list->get_func;
				get_INT32U_a( obj_current, ( INT32U * )byteValue );
				byte2hex( byteValue, conf_list->ct_data_size * sizeof(INT32U), buffer );
			}
			else if ( CT_INT32S == conf_list->ct_data_type )
			{
				byteValue = TK_ALLOC( BYTE, conf_list->ct_data_size * sizeof(INT32S) );
				get_INT32S_a = conf_list->get_func;
				get_INT32S_a( obj_current, ( INT32S * )byteValue );
				byte2hex( byteValue, conf_list->ct_data_size * sizeof(INT32S), buffer );
			}
			else if ( CT_IP == conf_list->ct_data_type )
			{
				byteValue = TK_ALLOC( BYTE, conf_list->ct_data_size );	
				get_INT08U_a = conf_list->get_func;
				get_INT08U_a( obj_current, ( INT08U * )byteValue );

				snprintf( buffer, sizeof(buffer), "%d.%d.%d.%d", byteValue[0], 
				                                byteValue[1],
				                                byteValue[2],
				                                byteValue[3] );	//semgrep	sprintf( buffer, "%d.%d.%d.%d", ... );
			}
			else if ( CT_CHAR == conf_list->ct_data_type )
			{
				byteValue = TK_ALLOC( BYTE, conf_list->ct_data_size );
				get_INT08S_a = conf_list->get_func;
				get_INT08S_a( obj_current, ( char * )byteValue );

				if ( ( sizeof( buffer ) ) > conf_list->ct_data_size )
					memcpy( buffer, byteValue, conf_list->ct_data_size );
				else
					memcpy( buffer, byteValue, ( sizeof( buffer ) -1 ) );
			}
			else if ( CT_IP6 == conf_list->ct_data_type )
			{
				byteValue = TK_ALLOC( BYTE, conf_list->ct_data_size * sizeof(INT16U) );
				get_INT16U_a = conf_list->get_func;
				get_INT16U_a( obj_current, ( INT16U * )byteValue );
				
				snprintf( buffer, sizeof(buffer), "%04x:%04x:%04x:%04x:%04x:%04x:%04x:%04x", byteValue[0], 
				                                byteValue[1],
				                                byteValue[2],
				                                byteValue[3],
				                                byteValue[4], 
				                                byteValue[5],
				                                byteValue[6],
				                                byteValue[7] );	//semgrep	sprintf( buffer, "%04x:%04x:%04x:%04x:%04x:%04x:%04x:%04x", ... );
			}
			
			TK_FREE( byteValue );
#if 0 /* For Debugging */
fw_dbg( D_CHECK2, " 3 save Config S[%-*s] K[%-*s] V[%-*s]\n"       ,
                                  20,conf_list->session_key        , 
                                  20,conf_list->element.element_key,
                                  20,buffer                        );  
#endif
			
		}

		pValue = conf_session_set_value( st_config         ,
		                     ssession_name                 ,
		                     conf_list->element.element_key,
		                     buffer                        );
	}

	nReturn = ERR_SUCCESS;

	return nReturn;
	
}
/* -------------------------------------------------------------------------- */
/* config Functions                                                           */
int config_save( CONF_TYPE conf_type )
{
	s_config_is_modify = s_config_is_modify | conf_type;
	
	return ERR_SUCCESS;
}

int config_backup_all( void )
{
	char szWriteCMD [255];

	snprintf( szWriteCMD, sizeof(szWriteCMD), 
						  "cp -rf %s/* %s/" ,
						  CONF_FILE_PATH_M  ,
						  CONF_FILE_PATH_S  );
	
	return system_cmd( szWriteCMD );
}

int config_restore( char * pFile )
{
	int nReturn = ERR_FAIL;

	char szWriteCMD [255];

	snprintf( szWriteCMD, sizeof(szWriteCMD),
						  "cp -rf %s/%s %s/",
						  CONF_FILE_PATH_S  ,
						  pFile             ,
						  CONF_FILE_PATH_M  );

	if ( ERR_FAIL == ( nReturn = system_cmd( szWriteCMD ) ) )
	{
		return nReturn;
	}

	snprintf( szWriteCMD, sizeof(szWriteCMD), "sync" );	
	
	return system_cmd( szWriteCMD );
}
