#ifndef _NETMON_H_
#define _NETMON_H_

/* -------------------------------------------------------------------------- */
/* Define                                                                     */


/* -------------------------------------------------------------------------- */
/* Structure                                                                  */


/* -------------------------------------------------------------------------- */
/* External Function Definition                                               */
int NETMON_Start      ( ST_Function_Table ** );
int NETMON_Stop       ( void   );
int NETMON_Stop_Signal( void   );

#endif /* _NETMON_H_ */
