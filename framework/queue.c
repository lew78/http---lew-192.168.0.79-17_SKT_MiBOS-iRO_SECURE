#include "common_header.h"
#include "libsemaphore.h"

#include "queue.h"
#include "hash.h"

#include "core_conf.h"
#include "debug.h"
#include "transport.h"

/*////////////////////////////////////////////////////////////////////////////*/
/* Linked List - Queue                                                        */
/*////////////////////////////////////////////////////////////////////////////*/

/*////////////////////////////////////////////////////////////////////////////*/
/* Debug                                                                      */
#define D_ERR ( D_FRAMEWORK| D2_ERR )

/*////////////////////////////////////////////////////////////////////////////*/
/* Define                                                                     */
#define QUEUE_LIMIT_DEFAULT 50

/*////////////////////////////////////////////////////////////////////////////*/
/* Global Variables                                                           */


/*////////////////////////////////////////////////////////////////////////////*/
/* Local Variables                                                            */
/* Client List */
static Dict s_Queue_Limit = NULL;


/* -------------------------------------------------------------------------- */
/* Global Functions                                                           */
int init_Queue_Limit( ST_Queue_Limit * limit )
{
	int nReturn = ERR_FAIL;
	int nLoop = 0;

	if ( NULL == limit )
		goto __error_1;
		
	/* Queue List */
	if ( ERR_SUCCESS != ( nReturn = DictCreate( &s_Queue_Limit, 0 ) ) )
		goto __error_2;

	while ( FW_NOT_USED != limit[nLoop++].queue )
	{
		/* Add queue limit at Dict Table */
		if ( ERR_SUCCESS != ( nReturn = DictInsertInt( s_Queue_Limit ,
					                        		   limit->queue  ,
					                        		   limit->limit  ) ) )
			goto __error_3;
	}

	nReturn = ERR_SUCCESS;
	
__finally:
	return nReturn;

__error_3:
	fw_dbgf( D_ERR, "Failed to add an item.\n" );
	goto __finally;
__error_2:
	s_Queue_Limit = NULL;
	fw_dbgf( D_ERR, "Failed to create a hash table.\n" );
	goto __finally;
__error_1:
	fw_dbgf( D_ERR, "Queue Limit Table is NULL. \n" );
	goto __finally;
}

int destory_Queue_Limit( void )
{
	if ( NULL != s_Queue_Limit && ERR_FAIL == DictDestroy( s_Queue_Limit ) )
		return ERR_FAIL;

	return ERR_SUCCESS;
}

int get_Queue_Limit( QUEUE_INDEX index )
{
	int nLimit = 0;
	if ( ERR_NOT_FOUND == DictSearchInt( s_Queue_Limit,
	                                     index        ,
    	                                 &nLimit       ) )
		return QUEUE_LIMIT_DEFAULT;
	return nLimit;
}

int Queue_Init( ST_QUEUE ** pp_queue, QUEUE_INDEX queue_index )
{
	char sem_name[10];
	
	ST_QUEUE * queue = *pp_queue;
	
	if ( NULL == pp_queue || NULL == queue )
	{
		fw_dbgf( D_ERR, "Parameter is NULL. \n" );
		return ERR_FAIL;
	}
	
    queue->head = TK_ALLOC( ST_List_Node, 1 );
    queue->tail = TK_ALLOC( ST_List_Node, 1 );
    queue->head->prev = queue->head;
    queue->head->next = queue->tail;
    queue->tail->prev = queue->head;
    queue->tail->next = queue->tail;

	snprintf( sem_name, sizeof(sem_name), "tkq_sem%02d", queue_index );	//semgrep	sprintf( sem_name, "tkq_sem%02d", queue_index );
            
    queue->sem = create_sem( sem_name );

    queue->is_initialized = 1;

    return ERR_SUCCESS;
}

int Queue_Release( ST_QUEUE ** pp_queue )
{
	ST_List_Node * pop    = NULL;
	ST_List_Node * remove = NULL;

	ST_QUEUE * queue = *pp_queue;

	if ( NULL == pp_queue || NULL == queue )
	{
		fw_dbgf( D_ERR, "Parameter is NULL. \n" );
		return ERR_FAIL;
	}

	lock_sem( queue->sem );
	
	queue->is_initialized = 0;	
	
	pop = queue->head->next;
	while ( pop != queue->tail )
	{
		remove = pop;
		pop = pop->next;
		TK_FREE(remove);
	}

	TK_FREE( queue->head );
	TK_FREE( queue->tail );

	unlock_sem( queue->sem );

	destroy_sem( queue->sem );

	return ERR_SUCCESS;
	
}

int Queue_Enqueue( ST_QUEUE ** pp_queue, void ** pp_contents )
{
	ST_List_Node * attach = NULL;

	ST_QUEUE * queue = *pp_queue;

	if ( NULL == pp_queue || NULL == queue )
	{
		fw_dbgf( D_ERR, "Parameter is NULL. \n" );
		return ERR_FAIL;
	}

	/* Check if this is initialized. */
	if ( 0 == queue->is_initialized )
		return ERR_INIT;
	
	if ( NULL == (attach = TK_ALLOC( ST_List_Node, 1 ) ) )
	{
		fw_dbgf( D_ERR, "Out of memory. \n" );
		
		return ERR_FAIL;
	}

	lock_sem( queue->sem );
	
	attach->contents = *pp_contents;
	
	queue->tail->prev->next = attach;
	attach->prev = queue->tail->prev;
	queue->tail->prev = attach;
	attach->next = queue->tail;

	unlock_sem( queue->sem );
	
	return ERR_SUCCESS;
	
}

int Queue_Dequeue( ST_QUEUE ** pp_queue, void ** pp_contents )
{
	ST_List_Node * dettach = NULL;

	ST_QUEUE * queue = *pp_queue;

	if ( NULL == pp_queue || NULL == queue )
	{
		fw_dbgf( D_ERR, "Parameter is NULL. \n" );
		return ERR_FAIL;
	}

	if ( 0 == queue->is_initialized )
		return ERR_INIT;

	lock_sem( queue->sem );	
	
	dettach = queue->head->next;
	
	if ( dettach == queue->tail )
	{
/*
		fw_dbgf( D_ERR, "Queue underflow. \n" );
*/
		unlock_sem( queue->sem );
		return ERR_FAIL;
	}

	*pp_contents = dettach->contents;
	
	queue->head->next = dettach->next;
	dettach->next->prev = queue->head;
	
	TK_FREE( dettach );

	unlock_sem( queue->sem );
	
	return ERR_SUCCESS;
}

int Queue_Count( ST_QUEUE ** pp_queue )
{
	int nCount = 0;
	
	ST_List_Node * count = NULL;

	ST_QUEUE * queue = *pp_queue;

	if ( NULL == pp_queue || NULL == queue )
	{
		fw_dbgf( D_ERR, "Parameter is NULL. \n" );
		return 0;
	}

	if ( 0 == queue->is_initialized )
		return ERR_INIT;

	lock_sem( queue->sem );
	
	count = queue->head->next;	
	
	while ( NULL != count && count != queue->tail)
	{
		count = count->next;
		nCount++;
	}

	unlock_sem( queue->sem );

	return nCount;
}

int Queue_Flush( ST_QUEUE ** pp_queue, FreeFUNC free_func )
{
	int nCount = 0;
	
	void * p_contents = NULL;
	
	while ( ERR_FAIL != Queue_Dequeue( pp_queue, &p_contents ) )
	{
		nCount++;
		free_func( p_contents );
	}
	
	return nCount;
}
