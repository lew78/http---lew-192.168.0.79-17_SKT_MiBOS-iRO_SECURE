#ifndef _FRAMEWORK_H_
#define _FRAMEWORK_H_

/* -------------------------------------------------------------------------- */
/* Define                                                                     */


/* -------------------------------------------------------------------------- */
/* Structure                                                                  */

/* -------------------------------------------------------------------------- */
/* Global Variables                                                           */
ST_SemaphoreTable * g_framework_SemaphoreTable;

int thread_disable_check;

/* -------------------------------------------------------------------------- */
/* Enumerator                                                                 */

/* -------------------------------------------------------------------------- */
/* External Function Definition                                               */
int Framework_Start( void * );
int Framework_Stop ( );

#endif /* _FRAMEWORK_H_ */
