#include "common_header.h"

#include "core_conf.h"

#include "queue.h"
#include "debug.h"
#include "transport.h"

/*////////////////////////////////////////////////////////////////////////////*/
/* Debug                                                                      */
#define D_INFO ( D_CONFIGURATION | D2_INFO    )
#define D_WN   ( D_CONFIGURATION | D2_WARNING )
#define D_ERR  ( D_CONFIGURATION | D2_ERR     )

/*////////////////////////////////////////////////////////////////////////////*/
/* Define                                                                     */
#define MAXBUF_SIZ  (1024 * 4)

/* -------------------------------------------------------------------------- */
/* Local Functions                                                            */
static int save_session_conf_with_buffer( char       * buffer ,
                                          ST_Session * session,
                                          char       * delim  )
{
    char file_tmp[ 1024 ];
    ST_Element * element = NULL;

    tListHead * head = NULL;

    if ( NULL == buffer || NULL == session || NULL == delim )
        return ERR_FAIL;

    if( NULL != session->key && '\x00' != session->key[ 0 ] )
    {
        memset( file_tmp, 0, sizeof( file_tmp ) );
        snprintf( file_tmp, sizeof( file_tmp ), "\n[%s]\n", session->key );
        snprintf( buffer + strlen( buffer ), MAX_FILE_SIZE - strlen( buffer ), "%s", file_tmp );
    }

    head = &session->elem_list;

    while( &session->elem_list != UT_ListNext(&head) )
    {
        // nosemgrep: kisa.kisa-c-null-dereference
        element = UT_ListGetObj( head, ST_Element, list );
        if ( NULL == element )
            continue;

        if( element->key && element->value )
        {
            memset( file_tmp, 0, sizeof( file_tmp ) );
            snprintf( file_tmp, sizeof( file_tmp ), "%s%s%s\n", element->key, delim, element->value );

            snprintf( buffer + strlen( buffer ), MAX_FILE_SIZE - strlen( buffer ), "%s", file_tmp );
        }
    }
    
    return ERR_SUCCESS;
}

static int save_buffer( FILE * fp, char * buffer )
{
    int nReturn = ERR_FAIL;
    
    int len        = 0;
    int write_size = 0;

    if( NULL == fp )
        goto __error_1;

    if ( 0 == ( len = strlen( buffer ) ) )
        goto __error_2;

    write_size = fwrite( buffer, sizeof( char ), len , fp );

    if ( len != write_size )
        goto __error_3;


    fflush( fp );
/*
  fsync( fileno( fp ) );
  fdatasync( fileno( fp ) );
*/

	nReturn = ERR_SUCCESS;

    if ( -1 == fdatasync( fileno( fp ) ) )
    {
        if ( EINVAL == errno )
        {
        	sleep( 10 );
        	
            if ( -1 == fdatasync( fileno( fp ) ) )
            {
                fw_dbgf( D_WN, "Error - fsync. \n" );

                nReturn = ERR_FAIL;
            }
        }
        else
        {
        	nReturn = ERR_FAIL;
        }
    }

__finally:
    
    return nReturn;

__error_3:
    fw_dbgf( D_ERR, "Fail to Save File : File Size[ %d ], Write Size[ %d ]\n", 
                                                               len, write_size);    
    goto __finally;
__error_2:
    fw_dbgf( D_ERR, "Buffer is NULL or zero length. \n" );
    goto __finally;
__error_1:
    fw_dbgf( D_ERR, "file desciptor is NULL. \n" );
    goto __finally;

}

static char * internal_conf_add_value( ST_Session * session, 
                                       const char * key    , 
                                       const char * value  )
{
    ST_Element * element = NULL;

    if( !session ) return NULL;

    if( NULL == session || NULL == key || NULL == value  || 
        !strlen( key ) || !strlen( value                  ) )       
        return NULL;

    if( NULL == ( element = TK_ALLOC( ST_Element, 1 ) ) )
        return NULL;

    if( NULL == ( element->key = (char *)tk_calloc_checked( strlen( key ) + 1, sizeof(char) ) ) )		//semgrep	if( NULL == ( element->key = TK_ALLOC_SAFE( char, strlen( key ) + 1 ) ) )
    {
        release_element( element );
        return NULL;
    }

    memcpy( element->key, key, strlen( key ) + 1 );
    trim( element->key );   

    if( NULL == ( element->value = (char *)tk_calloc_checked( strlen( value ) + 1, sizeof(char) ) ) )		//semgrep	if( NULL == ( element->value = TK_ALLOC_SAFE( char, strlen( value ) + 1 ) ) )
    {
        release_element( element );
        return NULL;
    }

    memcpy( element->value, value, strlen( value ) + 1 );
    trim( element->value );
    UT_ListAddTail( &element->list, &session->elem_list );
/*    
	UT_ListAddTail( &e->list, &conf->pairs );
*/

    return element->value;
}

static char * internal_conf_get_value( ST_Session * session,
                                       const char * key     )
{
    tListHead  * listhead = NULL;
    ST_Element * element  = NULL;

    if ( NULL == session || NULL == key )
        return NULL;

    UT_ListForEach( listhead, &session->elem_list)
    {
        // nosemgrep: kisa.kisa-c-null-dereference
        element = UT_ListGetObj( listhead, ST_Element, list );
        if ( NULL == element || NULL == element->key )
            continue;
        if( !strcasecmp( key, element->key ) )
            return element->value;
    }
    
    return NULL;
}

static char * internal_conf_set_value( ST_Session * session, 
                                       const char * key    , 
                                       const char * value  ,
                                       int *        check  )
{
    tListHead *  listhead = NULL;
    ST_Element * element  = NULL;
    
    char * old_value = NULL;

    if ( NULL == session || NULL == key || NULL == value || NULL == check )
        return NULL;

    *check = 0;
    
    UT_ListForEach( listhead, &session->elem_list )
    {
        // nosemgrep: kisa.kisa-c-null-dereference
        element = UT_ListGetObj( listhead, ST_Element, list );
        if ( NULL == element || NULL == element->key || NULL == element->value )
            continue;
        
        if( !strcasecmp( key, element->key ) )
        {
            if( strlen( element->value ) < strlen( value ) )
            {           
                old_value = element->value;
                element->value = (char *)tk_calloc_checked( strlen( value ) + 1, sizeof(char) );	//semgrep	element->value = TK_ALLOC_SAFE( char, strlen( value ) + 1 );
                if( NULL == element->value )
                {
                    *check = -1;
                    element->value  = old_value;
                    return NULL;
                }
                TK_FREE( old_value );
            }
            
            memcpy( element->value, value, strlen( value ) + 1 );		//semgrep	strcpy( element->value, value );
            element->value[strlen(value)] = '\0';						//semgrep

            return element->value;
        }
    }
    
    *check = -2;
    
    return NULL;
}

static ST_Session * internal_find_session( ST_CONF    * conf   , 
                                           const char * name   ,
                                           int          create )
{
    tListHead *  listhead = NULL;
    ST_Session * element  = NULL;

    if( NULL == conf ) return NULL;

    UT_ListForEach( listhead, &conf->pairs )
    {
        element = UT_ListGetObj( listhead, ST_Session, list );

        if( NULL != name && '\x00' != name[ 0 ] )
        {
            if( 0 == strcmp( element->key, name ) ) return element;
        }
        else
        {
            if( NULL == element->key ) return element;
        }
    }

    /* If not found */
    if( 0 != create )
    {        
        if( NULL == ( element = TK_ALLOC( ST_Session, 1) ) )
            return NULL;

        element->key = NULL;
        
        if( NULL != name && '\0' != name[ 0 ] )
        {
            element->key = (char *)tk_calloc_checked( strlen( name ) + 1, sizeof(char) );	//semgrep	element->key = TK_ALLOC_SAFE( char, strlen( name ) + 1 );
            memcpy( element->key, name, strlen( name ) + 1 );
        }
        
        INIT_LIST_HEAD( &element->list );
        INIT_LIST_HEAD( &element->elem_list );
        UT_ListAddTail( &element->list, &conf->pairs );
        
        return element;
    }
    
    return NULL;
    
}

static int init_session_conf_file( const char   *  pFileName       , 
                                   const char   *  pDelimiter      ,
                                   ST_CONF_List *  config_list     ,
                                   int             session_count   ,
                                   ST_CONF      ** ppconf          ,
                                   const char   *  pFileName_backup )
{
    int nReturn = ERR_FAIL;
    
    int nLoop = 0;
    int nLoopWhile = 0;

    char * pValue = NULL;
    char szSession[100];
    
    int save_flag = 0;

    if ( NULL == config_list ) goto __error_1;

    if ( NULL == ( *ppconf = init_conf( pFileName, pDelimiter, pFileName_backup ) ) )
        goto __error_2;

    while ( nLoopWhile < session_count )
    {
        for( nLoop = 0; NULL != config_list[nLoop].session_key; nLoop++ )
        {
			if ( 1 == session_count )
			{
	            snprintf( szSession,
	                      strlen(config_list[nLoop].session_key) + 1,
	                      "%s", config_list[nLoop].session_key );
			}
			else
			{
	            snprintf( szSession,
	                      strlen(config_list[nLoop].session_key) + 4,
	                      "%s_%02d", config_list[nLoop].session_key,
	                      nLoopWhile );
			}

            pValue = conf_session_get_value( 
                                        *ppconf,
                                        szSession,
                                        config_list[nLoop].element.element_key );

            if( NULL == pValue )
            {
                save_flag = 1;
                conf_session_add_value( *ppconf                             , 
                                        szSession                           ,
                                        config_list[nLoop].element.element_key,
                                        config_list[nLoop].element.value      );
            }

        }

        nLoopWhile++;
    }

    if ( 1 == save_flag )
    {
        save_conf( *ppconf );
    }

    nReturn = ERR_SUCCESS;
    
__finally:
    return nReturn;
    
__error_2:
    fw_dbgf( D_ERR, "Cannot load %s...\n", pFileName );
    goto __finally;
__error_1:
    fw_dbgf( D_ERR, "Not found file. [%s] \n", pFileName );
    goto __finally; 
}

static void trace_session_elem( ST_Session * session, char * delim )
{
    tListHead *  listhead = NULL;
    ST_Element * element  = NULL;

    if ( NULL == session || NULL == delim )
        return;

    if( NULL != session->key && '\x00' != session->key[ 0 ] )
    {
        fw_dbg( D_INFO, "[%s]\n", session->key );
    }

    UT_ListForEach( listhead, &session->elem_list )
    {
        // nosemgrep: kisa.kisa-c-null-dereference
        element = UT_ListGetObj( listhead, ST_Element, list );
        if ( NULL == element || NULL == element->key || NULL == element->value )
            continue;
        fw_dbg( D_INFO, "%s%s%s\n", element->key, delim, element->value );
    }
}

/* -------------------------------------------------------------------------- */
/* Global Functions                                                           */
ST_CONF * init_conf( const char * filename       ,
					 const char * delim          ,
					 const char * filename_backup )
{
    ST_CONF * conf = NULL;

    if ( NULL == filename || NULL == delim )
        goto __error_1;
    
    if ( NULL == ( conf = TK_ALLOC_SAFE( ST_CONF, 1 ) ) )	//semgrep	conf = (ST_CONF *)calloc( 1, sizeof(ST_CONF) );
        goto __error_1;

    if ( NULL == ( conf->filename = tk_strdup_checked( filename ) ) )	//semgrep	conf->filename = (char *)calloc( strlen( filename ) + 1, sizeof(char) );
        goto __error_2;

	if ( NULL != filename_backup )
	{
    	if ( NULL == ( conf->filename_backup = tk_strdup_checked( filename_backup ) ) )	//semgrep	conf->filename_backup = (char *)calloc( strlen( filename_backup ) + 1, sizeof(char) );
    	    goto __error_2;
    }

    if ( NULL == ( conf->delim = tk_strdup_checked( delim ) ) )	//semgrep	conf->delim = (char *)calloc( strlen( delim ) + 1, sizeof(char) );
        goto __error_2;

    INIT_LIST_HEAD( &conf->pairs );

__finally:
    return conf;

__error_2:
	if( NULL != conf && NULL != conf->filename_backup )
		TK_FREE( conf->filename_backup );
    if( NULL != conf && NULL != conf->filename )
    	TK_FREE( conf->filename );
    if( NULL != conf && NULL != conf->delim )
    	TK_FREE( conf->delim );
    if( NULL != conf )
    	TK_FREE( conf );
__error_1:
    fw_dbgf( D_ERR, "memory allocation \n" );
    goto __finally;

}

ST_CONF * load_conf( const char * filename, const char * delim, const char * filename_backup )
{
    FILE * fp        = NULL;
    char * tok       = NULL;
    char * ptr       = NULL;
    char * szSession = NULL;

    int len_session = 0;
    
    static char name [ MAXBUF_SIZ ];
    static char key  [ MAXBUF_SIZ ];
    static char value[ MAXBUF_SIZ ];
    
    char read_buf[ MAXBUF_SIZ * 2 ];

    ST_CONF * conf = NULL;

    if ( NULL == ( conf = init_conf( filename, delim, filename_backup ) ) )
        goto __error_1;

    if ( NULL == ( fp = fopen( filename, "r" ) ) )
        goto __error_2;

    memset( read_buf, 0, sizeof( read_buf ));

    while( fgets( read_buf, sizeof( read_buf ) - 1, fp ) )
    {
        memset( key  , 0, sizeof( key   ) );
        memset( value, 0, sizeof( value ) );

        trim( read_buf );
        
        if( 0 == strlen( read_buf ) || 
            '#'  == read_buf[0]     ||
            '\n' == read_buf[0]      )
            continue; /* Skip */

        /* Remvoe a tail comment */
        ptr = read_buf;
        tok = strchr( ptr, '#' );
        
        if( tok ) *tok = '\0';

        trim( ptr );

        /* Exact Key or Session */
        tok = (char *)strsep( &ptr, delim );
        trim( tok );
        snprintf( key, MAXBUF_SIZ, "%s", tok );

        /* Check if it is a Key or a Session */
        if( ptr )
        {
            tok = (char *)strsep( &ptr, delim );
            trim( tok );
            snprintf( value, MAXBUF_SIZ, "%s", tok );
        }
        else
        {
            len_session = strlen( key );

            if( '[' == key[ 0 ] && ']' == key[ len_session - 1 ] )
            {
                memset( name, 0, sizeof( name ) );
                snprintf( name, MAXBUF_SIZ, "%s", key + 1 );
                name[ len_session - 2 ] = '\x00';
                trim( name );
                szSession = name;
            }
            else
                goto __error_3;
        }

        if( strlen( key ) && strlen( value ) )
        {
            if( !conf_session_add_value( conf, szSession, key, value ) )
                goto __error_4;
        }

        memset( read_buf, 0, sizeof( read_buf ));
    }

__finally:
    if ( NULL != fp )
    {
        fflush( fp );   
        fsync( fileno( fp ) );
        fclose( fp );
    }
    
    return conf;
    
__error_4:  
    fw_dbgf( D_ERR, "Broken File. [ %s ] \n", filename );
    release_conf( conf );
    conf = NULL;
    goto __finally;
__error_3:
    fw_dbgf( D_ERR, "Broken File. [ %s ] \n", filename );
    release_conf( conf );
    conf = NULL;
    goto __finally;
__error_2:
    fw_dbgf( D_ERR, "can not find file [ %s ] \n", filename );
    release_conf( conf );
    conf = NULL;
    goto __finally;
__error_1:
    fw_dbgf( D_ERR, "faild init \n" );
    conf = NULL;
    goto __finally;
}

int save_conf_release( ST_CONF * conf )
{
    int nReturn = ERR_FAIL;
    
    char file_buf[ MAX_FILE_SIZE      ];
    char szfile  [ MAX_FILE_NAME_SIZE ];

    ST_Session * session = NULL;
    FILE * fp = NULL;

    if( NULL == conf )
        goto __error_1;

    memset( file_buf, 0, sizeof( file_buf ) );
    memset( szfile  , 0, sizeof( szfile   ) );
    
    memcpy( szfile, conf->filename , strlen( conf->filename ));

    while( !UT_ListIsEmpty( &conf->pairs ) )
    {
        session = UT_ListGetObj( conf->pairs.Next, ST_Session, list );

        save_session_conf_with_buffer( file_buf, session, conf->delim );

        UT_ListDel( &session->list );

        release_session_element( session );
    }

    TK_FREE( conf->filename );
    TK_FREE( conf->delim    );
    TK_FREE( conf           );

    if( NULL == ( fp = fopen( szfile, "w" ) ) )
        goto __error_2;

    nReturn = save_buffer( fp, file_buf );

    if( 0 != fclose( fp ) )
        goto __error_3;

    nReturn = ERR_SUCCESS;

__finally:

    return nReturn;

__error_3:
    fw_dbgf( D_ERR, "Failed to close a file. \n" );    
    goto __finally;
__error_2:
    fw_dbgf( D_ERR, "File Open failed. \n" );
    goto __finally;
__error_1:
    fw_dbgf( D_ERR, "file desciptor is NULL. \n" );
    goto __finally;
}

int save_conf( ST_CONF * conf )
{
    int nReturn = ERR_FAIL;
    
    char file_buf[ MAX_FILE_SIZE      ];
    char szfile  [ MAX_FILE_NAME_SIZE ];

    tListHead * head = NULL;

    ST_Session * session = NULL;
    FILE * fp = NULL;

    if( NULL == conf )
        goto __error_1;

    memset( file_buf, 0, sizeof( file_buf ) );
    memset( szfile  , 0, sizeof( szfile   ) );
    
    memcpy( szfile, conf->filename , strlen( conf->filename ));

    head = &conf->pairs;

    while( &conf->pairs != UT_ListNext(&head) )
    {
        session = UT_ListGetObj( head, ST_Session, list );

        save_session_conf_with_buffer( file_buf, session, conf->delim );
    }

    if( NULL == ( fp = fopen( szfile, "w" ) ) )
        goto __error_2;

    nReturn = save_buffer( fp, file_buf );

    if ( ERR_SUCCESS == nReturn && NULL != conf->filename_backup )
    {
	    if( 0 != fclose( fp ) )
    	    goto __error_3;

    	fp = NULL;
        
	    memset( szfile  , 0, sizeof( szfile   ) );	    
	    memcpy( szfile, conf->filename_backup , strlen( conf->filename_backup ));

	    if( NULL == ( fp = fopen( szfile, "w" ) ) )
	        goto __error_2;

	    nReturn = save_buffer( fp, file_buf );
    }

    if( 0 != fclose( fp ) )
        goto __error_3;

    nReturn = ERR_SUCCESS;

__finally:

    return nReturn;

__error_3:
    fw_dbgf( D_ERR, "Failed to close a file. \n" );    
    goto __finally;
__error_2:
    fw_dbgf( D_ERR, "File Open failed. \n" );
    goto __finally;
__error_1:
    fw_dbgf( D_ERR, "file desciptor is NULL. \n" );
    goto __finally;
}

int rename_save_conf( ST_CONF * conf, const char * pFilePath )
{
    int nReturn = ERR_FAIL;
    
    char file_buf[ MAX_FILE_SIZE      ];
    char szfile  [ MAX_FILE_NAME_SIZE ];

    tListHead * head = NULL;

    ST_Session * session = NULL;
    FILE * fp = NULL;
    char * new_filename = NULL;

    if( NULL == conf || NULL == conf->filename || NULL == pFilePath )
        goto __error_1;

    memset( file_buf, 0, sizeof( file_buf ) );
    memset( szfile  , 0, sizeof( szfile   ) );

	TK_FREE( conf->filename_backup );
    conf->filename_backup = tk_strdup_checked( conf->filename );	//semgrep	conf->filename_backup = (char *)calloc( strlen( conf->filename ) + 1, sizeof(char) );
    if ( NULL == conf->filename_backup )
        goto __error_2;

    new_filename = tk_strdup_checked( pFilePath );	//semgrep	memcpy( conf->filename, pFilePath, strlen( pFilePath ) );
    if ( NULL == new_filename )
        goto __error_2;

    TK_FREE( conf->filename );
    conf->filename = new_filename;

    head = &conf->pairs;
    
    while( &conf->pairs != UT_ListNext(&head) )
    {
        session = UT_ListGetObj( head, ST_Session, list );

        save_session_conf_with_buffer( file_buf, session, conf->delim );
    }

    if( NULL == ( fp = fopen( pFilePath, "w" ) ) )
        goto __error_3;

    nReturn = save_buffer( fp, file_buf );

    if( 0 != fclose( fp ) )
        goto __error_4;

    nReturn = ERR_SUCCESS;

__finally:

    return nReturn;

__error_4:
    fw_dbgf( D_ERR, "Failed to close a file. \n" );    
    goto __finally;
__error_3:
    fw_dbgf( D_ERR, "File Open failed. \n" );
    goto __finally;
__error_2:
    fw_dbgf( D_ERR, "Failed allocation. \n" );
    goto __finally;   
__error_1:
    fw_dbgf( D_ERR, "file desciptor is NULL. \n" );
    goto __finally;
}

int remove_conf( char * filename )
{
    int nReturn = ERR_FAIL;
    
	char szWriteCMD [255];

	snprintf( szWriteCMD, sizeof(szWriteCMD), "rm -f %s", filename );

	nReturn = system_cmd( szWriteCMD );

	return nReturn;
}

void release_conf( ST_CONF * conf )
{
    ST_Session * element = NULL;

    if( NULL == conf )
        goto __error_1;

    if( NULL == conf->filename || NULL == conf->pairs.Next ) return;

    while( !UT_ListIsEmpty( &conf->pairs ) )
    {
        element = UT_ListGetObj( conf->pairs.Next, ST_Session, list );

        UT_ListDel( &element->list );
        release_session_element( element );
    }

__finally:
    if( NULL != conf ) TK_FREE( conf->filename );
    if( NULL != conf ) TK_FREE( conf->delim    );
    TK_FREE( conf );
    
    return;
    
__error_1:
    fw_dbgf( D_ERR, "Parameter is NULL. \n" ); 
    goto __finally;
    
}

void release_session_element( ST_Session * session )
{
    ST_Element * element = NULL;

    if ( NULL == session ) return;

    while( !UT_ListIsEmpty( &session->elem_list ) )
    {
        element = UT_ListGetObj( session->elem_list.Next, ST_Element, list );

        UT_ListDel( &element->list );
        release_element( element );
    }

    TK_FREE( session->key );
    TK_FREE( session );
}

void release_element( ST_Element * element )
{
    if( NULL == element ) return;

    TK_FREE( element->key   );
    TK_FREE( element->value );
    
    UT_ListDel( &element->list );
    
    TK_FREE( element );
}

void trace_conf( ST_CONF * conf )
{
    tListHead *  listhead = NULL;
    ST_Session * session  = NULL;

    if( NULL == conf ) return;

    fw_dbg( D_INFO, "\n\"%s\"\n", conf->filename );

    UT_ListForEach( listhead, &conf->pairs )
    {
        session = UT_ListGetObj( listhead, ST_Session, list );
        trace_session_elem( session, conf->delim );
    }
}

int find_session( ST_CONF * conf, const char * name )
{
    ST_Session * session = NULL;
    
    if( NULL == ( session = internal_find_session( conf, name, 0 ) ) )
        return ERR_FAIL;
        
    return ERR_SUCCESS;
}

char * conf_session_add_value( ST_CONF    * conf  ,
                               const char * name  ,
                               const char * key   ,
                               const char * value )
{
    ST_Session * session = NULL;

    if( NULL != ( session = internal_find_session( conf, name, 1 ) ) )
        return internal_conf_add_value( session, key, value );

    return NULL;
}

char * conf_add_value( ST_CONF    * conf ,
                       const char * key  ,
                       const char * value )
{
    return conf_session_add_value( conf, NULL, key, value );
}

char * conf_session_get_value( ST_CONF    * conf ,
                               const char * name ,
                               const char * key  )
{
    ST_Session * session = NULL;

    session = internal_find_session( conf, name, 0 );
    
    if( NULL !=  session )
        return internal_conf_get_value( session, key );
        
    return NULL;
}

char * conf_get_value( ST_CONF * conf, const char * key )
{
    return conf_session_get_value( conf, NULL, key );
}

char * conf_session_set_value( ST_CONF    * conf  , 
                               const char * name  ,
                               const char * key   ,
                               const char * value )
{
    int error_check = 0;
    
    char       * set_value = NULL;    
    ST_Session * session   = NULL;

    session = internal_find_session( conf, name, 0 );

    /* udpate */
    if( NULL != session )
    {
        set_value = internal_conf_set_value( session      ,
        									 key          ,
        									 value        ,
        									 &error_check );

        if( NULL != set_value )
            return set_value;
    }

    /* New */
    return conf_session_add_value( conf, name, key, value );
}

char * conf_set_value( ST_CONF    * conf  ,
                       const char * key   ,
                       const char * value )
{
    return conf_session_set_value( conf, NULL, key, value );
}

int load_info( ST_CONF      ** ppconfig         , 
               const char    * pFilePath        ,
               const char    * pID              ,
               const char    * pFileName        ,
               const char    * pDelimiter       ,
               ST_CONF_List  * conf_list        ,
               int             session_count    ,
               const char    * pFilePath_backup )
{
    int nReturn = ERR_FAIL;

    char szPath[256];
    char szPath_backup[256];
    
    memset( szPath, 0, sizeof( szPath ) );
    snprintf( szPath, sizeof(szPath), "%s/%s-%s.conf", pFilePath, pFileName, pID );	//semgrep	sprintf( szPath, "%s/%s-%s.conf", pFilePath, pFileName, pID );

	if ( NULL != pFilePath_backup )
	{
    	memset( szPath_backup, 0, sizeof( szPath_backup ) );
    	snprintf( szPath_backup, sizeof(szPath_backup), "%s/%s-%s.conf" ,
    							pFilePath_backup,
    							pFileName       ,
    							pID             );	//semgrep	sprintf( szPath_backup, "%s/%s-%s.conf" , ... );
    }

    if( NULL == ppconfig ) goto __error_1;

    *ppconfig = load_conf( szPath, pDelimiter, szPath_backup );

    if( NULL == *ppconfig && NULL != pFilePath_backup )
    {
        if ( ERR_FAIL == ( nReturn = load_info( ppconfig        , 
                                                pFilePath_backup, 
                                                pID             , 
                                                pFileName       , 
                                                pDelimiter      , 
                                                conf_list       ,
                                                session_count   ,
                                                NULL            ) ) )
        {
              if ( ERR_FAIL == ( nReturn = 
              						init_session_conf_file( szPath       , 
                                                            pDelimiter   , 
                                                            conf_list    ,
                                                            session_count,   
                                                            ppconfig     ,
                                                            szPath_backup) ) )
                goto __error_2;     


            fw_dbgf( D_INFO, "[%s] is initialized... \n", szPath );

            nReturn = ERR_CONF_SUCCESS_MASTER;
        }
        else
        {       
            rename_save_conf( *ppconfig, szPath );

            fw_dbgf( D_INFO, "[%s] is recovery from [%s]\n",
            				 szPath        ,
            				 szPath_backup ); 
            
            nReturn = ERR_CONF_SUCCESS_SLAVE;
        }
    }
    else if( NULL == *ppconfig )
    {
        goto __error_3;     
    }
    else
    {
		nReturn = ERR_CONF_SUCCESS_MASTER;
    }

__finally:
    return nReturn;

__error_3:
    fw_dbgf( D_ERR, "Failed to recovery form slave. master[%s] slave[%s]\n",
    				pFilePath_backup,
    				szPath          );   
    goto __finally;
__error_2:
    fw_dbgf( D_ERR, "Init Failed and not created. [%s] \n", pFileName );   
    goto __finally; 
__error_1:
    fw_dbgf( D_ERR, "Paramter is NULL. [%s] \n", pFileName );
    goto __finally;
}
