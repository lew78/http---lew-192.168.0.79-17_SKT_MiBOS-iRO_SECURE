#include "common_header.h"

#include "hash.h"

#define INITIAL_SIZE    (1024)
#define GROWTH_FACTOR   (2   )
#define MAX_LOAD_FACTOR (1   )

/* dictionary initialization code used in both DictCreate and grow */
static int internalDictCreate( Dict * pd, int size )
{
    Dict create_dict = NULL;
    int nLoop = 0;

    // nosemgrep: kisa.kisa-c-null-dereference
    create_dict = (Dict)tk_calloc_checked( 1, sizeof(struct dict) );	//semgrep	create_dict = TK_ALLOC_SAFE( struct dict, 1 );
    if ( NULL == create_dict )
        return ERR_FAIL;

	if ( 0 >= size ) size = INITIAL_SIZE;
	
    create_dict->size = size;
    create_dict->n = 0;
    create_dict->table = (struct elt **)tk_calloc_checked( (size_t)create_dict->size, sizeof(struct elt *) );	//semgrep	create_dict->table = TK_ALLOC_SAFE( struct elt *, create_dict->size );

    if ( NULL == create_dict->table )
    {
        TK_FREE( create_dict );
        return ERR_FAIL;
    }

    for( nLoop = 0; nLoop < create_dict->size; nLoop++ )
    	create_dict->table[nLoop] = 0;

    *pd = create_dict;

    return ERR_SUCCESS;
}

int DictCreate( Dict * pd, int size )
{
    return internalDictCreate( pd, size );
}

int DictDestroy( Dict d )
{    
    struct elt * e    = NULL;
    struct elt * next = NULL;

    int nLoop = 0;

    if ( NULL == d )
    	return ERR_FAIL;

    for( nLoop = 0; nLoop < d->size; nLoop++ )
    {
        for(e = d->table[nLoop]; NULL != e; e = next)
        {
            next = e->next;

            free( e->key   );
            free( e->value );
            free( e        );
        }
    }

    free( d->table );
    free( d        );

    d = NULL;

    return ERR_SUCCESS;
}

#define MULTIPLIER (97)

static unsigned long hash_function( const char * s )
{
    const unsigned char * us = NULL;	//semgrep	unsigned const char * us = NULL;
    unsigned long h = 0;

    //semgrep	for(us = (unsigned const char *) s; *us; us++) {
    for(us = (const unsigned char *) s; *us; us++) {
        h = h * MULTIPLIER + *us;
    }

    return h;
}

static int grow( Dict d )
{
    Dict d2 = NULL;     /* new dictionary we'll create */
    
    struct dict swap;   /* temporary structure for brain transplant */
    
    struct elt * e = NULL;

    int nLoop = 0;

	if ( NULL == d )
		return ERR_FAIL;

    if ( ERR_FAIL == internalDictCreate( &d2, d->size * GROWTH_FACTOR ) )
    	return ERR_FAIL;

    for ( nLoop = 0; nLoop < d->size; nLoop++ ) {
        for ( e = d->table[nLoop]; 0 != e; e = e->next ) {
            /* note: this recopies everything */
            /* a more efficient implementation would
             * patch out the strdups inside DictInsert
             * to avoid this problem */
        	if ( ERR_FAIL == DictInsert( d2, e->key, e->value ) )
        	{
        		DictDestroy( d2 );
        		return ERR_FAIL;
        	}
        }
    }

    /* the hideous part */
    /* We'll swap the guts of d and d2 */
    /* then call DictDestroy on d2 */
    swap = *d  ;
    *d   = *d2 ;
    *d2  = swap;

	if ( ERR_FAIL == DictDestroy( d2 ) )
		return ERR_FAIL;

    return ERR_SUCCESS;
}

/* insert a new key-value pair into an existing dictionary */
int DictInsert( Dict d, const char * key, const char * value )
{
    struct elt * e = NULL;
    unsigned long h = 0;

	if ( NULL == key || NULL == value )
    	return ERR_FAIL;

	if ( NULL == ( e = malloc( sizeof( *e ) ) ) )
    	return ERR_FAIL;

    e->key   = strdup(key  );
    e->value = strdup(value);

    h = hash_function(key) % d->size;

    e->next = d->table[h];
    d->table[h] = e;

    d->n++;

    /* grow table if there is not enough room */
    if( d->n >= ( d->size * MAX_LOAD_FACTOR ) ) 
    {
		if ( ERR_FAIL == grow( d ) )
			return ERR_FAIL;        
    }

    return ERR_SUCCESS;
}

int DictInsertInt( Dict d, int key, int value )
{
	char buf_key  [512];
	char buf_value[512];

	snprintf( buf_key, sizeof(buf_key), "%d", key );	//semgrep	sprintf( buf_key  , "%d", key   );
	snprintf( buf_value, sizeof(buf_value), "%d", value );	//semgrep	sprintf( buf_value, "%d", value );

	return DictInsert( d, buf_key, buf_value );
}

int DictInsertTwoKeyInt( Dict d, int key1, int key2, int value )
{
	char buf_key  [512];
	char buf_value[512];

	snprintf( buf_key, sizeof(buf_key), "%d%d", key1, key2 );	//semgrep	sprintf( buf_key  , "%d%d", key1, key2 );
	snprintf( buf_value, sizeof(buf_value), "%d", value );	//semgrep	sprintf( buf_value, "%d", value      );

	return DictInsert( d, buf_key, buf_value );
}

/* return the most recently inserted value associated with a key */
/* or 0 if no matching key is present */
const char * DictSearch( Dict d, const char * key )
{
    struct elt *e;

    for ( e = d->table[hash_function(key) % d->size]; 0 != e; e = e->next ) {
        if ( !strcmp( e->key, key ) )
        {
            /* got it */
            return e->value;
        }
    }

    return NULL;
}

int DictSearchInt( Dict d, int key, int * value )
{
	const char * sz_value = NULL;
	char buf[512];

	snprintf( buf, sizeof(buf), "%d", key );	//semgrep	sprintf( buf, "%d", key );
	
	sz_value = DictSearch( d, buf );

	if ( NULL == sz_value )
		return ERR_NOT_FOUND;
	
	*value = atoi(sz_value);

	return ERR_SUCCESS;
}

int DictSearchTwoKeyInt( Dict d, int key1, int key2, int * value )
{
	const char * sz_value = NULL;
	char buf_key[512];

	snprintf( buf_key, sizeof(buf_key), "%d%d", key1, key2 );	//semgrep	sprintf( buf_key, "%d%d", key1, key2 );
	
	sz_value = DictSearch( d, buf_key );

	if ( NULL == sz_value )
		return ERR_NOT_FOUND;
	
	*value = atoi(sz_value);

	return ERR_SUCCESS;
}

/* delete the most recently inserted record with the given key */
/* if there is no such record, has no effect */
void DictDelete( Dict d, const char * key )
{
    struct elt ** prev = NULL; /* what to change when elt is deleted */
    struct elt *  e    = NULL; /* what to delete */

    for ( prev = &(d->table[hash_function(key) % d->size] ); 
          0 != *prev; 
          prev = &( (*prev)->next ) )
    {
        if ( !strcmp( (*prev)->key, key ) )
        {
            /* got it */
            e = *prev;
            *prev = e->next;

            free( e->key   );
            free( e->value );
            free( e        );

            return;
        }
    }
}

void DictDeleteInt( Dict d, int key )
{
	char buf_key[512];
	
	snprintf( buf_key, sizeof(buf_key), "%d", key );	//semgrep	sprintf( buf_key, "%d", key );
	
	DictDelete( d, buf_key );

	return;
}

void DictDeleteTowKeyInt( Dict d, int key1, int key2 )
{
	char buf_key[512];
	
	snprintf( buf_key, sizeof(buf_key), "%d%d", key1, key2 );	//semgrep	sprintf( buf_key  , "%d%d", key1, key2 );
	
	DictDelete( d, buf_key );

	return;
}
