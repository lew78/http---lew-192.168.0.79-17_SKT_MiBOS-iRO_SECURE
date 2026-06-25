#ifndef _TK_CORE_CONF_H_
#define _TK_CORE_CONF_H_

#include "ut_list.h"

/* -------------------------------------------------------------------------- */
/* Define                                                                     */
#define MAX_FILE_SIZE      ( 1024 * 4 )
#define MAX_FILE_NAME_SIZE ( 256      )

#define SECTION        1
#define PAIR           2
#define ARRAY          3

/* Data Type */
#define CT_INT08U      0
#define CT_INT08S      1
#define CT_INT16U      2
#define CT_INT16S      3
#define CT_INT32U      4
#define CT_INT32S      5
#define CT_INT08U_C    6
#define CT_INT08S_C    7
#define CT_INT16U_C    8
#define CT_INT16S_C    9
#define CT_INT32U_C    10
#define CT_INT32S_C    11
#define CT_INT         12
#define CT_CHAR        13
#define CT_IP          14
#define CT_PORT        15
#define CT_IP6         16

/* -------------------------------------------------------------------------- */
/* Structure                                                                  */
/* Configuration File */
struct _tListHead ;
typedef struct __Element_t
{
	tListHead list ;
	char *    key  ;
	char *    value;
}__attribute__((packed)) ST_Element;

typedef struct __Session_t
{
	tListHead list     ;
    tListHead elem_list;
	char *    key      ;
}__attribute__((packed)) ST_Session;

typedef struct __Conf_t
{
	int       is_created     ;
	tListHead pairs          ;
	char *    filename       ;
	char *    filename_backup;
	char *    delim          ;
}__attribute__((packed)) ST_CONF;

/* Default Session and Element */
typedef struct __CONF_Element_Value
{
	char * element_key;
	char * value;
} ST_CONF_Element_Value;

typedef struct __CONF_Session_Value
{
	char *                session_key;
	ST_CONF_Element_Value element;
} ST_CONF_Session_Value;

typedef struct __CONF_List
{
	char *                session_key;
	ST_CONF_Element_Value element;
	int    ct_data_type; /* INT, 8 16 32, U S  */
	int    ct_data_size;
	void * set_func    ;
	void * get_func    ;
} ST_CONF_List;

/* -------------------------------------------------------------------------- */
/* External Function Definition                                               */
ST_CONF * load_conf        ( const char *, const char *, const char * );
int       save_conf        ( ST_CONF *  );
int       rename_save_conf ( ST_CONF *, const char * );
int       save_conf_release( ST_CONF * );
void      release_conf     ( ST_CONF * );
int       remove_conf      ( char * );

ST_CONF * init_conf( const char *, const char *, const char * );

int  find_session           ( ST_CONF * , const char * );
void release_session_element( ST_Session * );
void release_element        ( ST_Element * );

int  commit_conf( ST_CONF * );
void trace_conf ( ST_CONF * );

char * conf_add_value( ST_CONF *, const char * , const char * );
char * conf_get_value( ST_CONF *, const char * );
char * conf_set_value( ST_CONF *, const char * , const char * );

char * conf_session_add_value( ST_CONF *, const char *, const char *, const char * );
char * conf_session_get_value( ST_CONF *, const char *, const char * );
char * conf_session_set_value( ST_CONF *, const char *, const char *, const char * );

int load_info( ST_CONF      ** , 
               const char    * ,
               const char    * ,
               const char    * ,
               const char    * ,
               ST_CONF_List  * ,
               int             ,
               const char    * );

#endif /* _TK_CORE_CONF_H_ */