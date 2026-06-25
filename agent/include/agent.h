#ifndef _AGENT_H_
#define _AGENT_H_

/* -------------------------------------------------------------------------- */
/* Global Variables                                                           */

/* -------------------------------------------------------------------------- */
/* Enumerator                                                                 */

/* -------------------------------------------------------------------------- */
/* Functions                                                                  */
int    Agent_Start      ( ST_QUEUE **         , 
						  ST_Function_Table **,
						  ST_Command_Table *  );
int    Agent_Stop       ( );
void * Agent_Routine    ( void * );
int    Agent_Stop_Signal( );

int Agent_Lock  ();
int Agent_Unlock();

#endif /* _AGENT_H_ */
