#ifndef _QUEUE_H_
#define _QUEUE_H_

/* -------------------------------------------------------------------------- */
/* Define                                                                     */


/* -------------------------------------------------------------------------- */
/* Structure                                                                  */
typedef struct __List_Node
{
	void * contents;
	
	struct __List_Node * prev;
	struct __List_Node * next;
} ST_List_Node;

typedef struct __QUEUE
{	
	ST_List_Node * head;
	ST_List_Node * tail;

	int is_initialized;

	sem_t * sem;
	
} ST_QUEUE;

typedef void (* FreeFUNC )( void * );

/* -------------------------------------------------------------------------- */
/* External Function Definition                                               */
int init_Queue_Limit( ST_Queue_Limit * );
int destory_Queue_Limit( );
int get_Queue_Limit( QUEUE_INDEX );

int Queue_Init   ( ST_QUEUE **, QUEUE_INDEX );
int Queue_Release( ST_QUEUE ** );

int Queue_Enqueue( ST_QUEUE **, void ** );
int Queue_Dequeue( ST_QUEUE **, void ** );

int Queue_Count  ( ST_QUEUE ** );
int Queue_Flush  ( ST_QUEUE **, FreeFUNC );

#endif /* _QUEUE_H_ */
