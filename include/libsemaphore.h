#ifndef _SEMAPHORE_H_
#define _SEMAPHORE_H_

/* -------------------------------------------------------------------------- */
/* Define                                                                     */
#define _GNU_SOURCE
#define ___USE_XOPEN2K
#include <semaphore.h>

/* -------------------------------------------------------------------------- */
/* Structure                                                                  */


/* -------------------------------------------------------------------------- */
/* External Function Definition                                               */
sem_t * create_sem ( char  * key_name );
int     lock_sem   ( sem_t * sem      );
int     unlock_sem ( sem_t * sem      );
int     destroy_sem( sem_t * sem      );

#endif /* _SEMAPHORE_H_ */
