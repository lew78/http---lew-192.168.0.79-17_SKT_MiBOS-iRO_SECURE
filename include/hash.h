#ifndef __HASH_H_
#define __HASH_H_

/* -------------------------------------------------------------------------- */
/* Define                                                                     */


/* -------------------------------------------------------------------------- */
/* Structure                                                                  */
struct elt {
    struct elt *next;
    char *key;
    char *value;
};

typedef struct dict {
    int size;           /* size of the pointer table */
    int n;              /* number of elements stored */
    struct elt **table;
} *Dict;


/* -------------------------------------------------------------------------- */
/* External Function Definition                                               */
/* create a new empty dictionary */
int DictCreate( Dict *, int );

/* destroy a dictionary */
int DictDestroy( Dict );

/* insert a new key-value pair into an existing dictionary */
int DictInsert( Dict, const char *, const char * );
int DictInsertInt( Dict, int , int );
int DictInsertTwoKeyInt( Dict, int, int, int );

/* return the most recently inserted value associated with a key */
/* or 0 if no matching key is present */
const char *DictSearch( Dict, const char * );
int DictSearchInt( Dict, int, int * );
int DictSearchTwoKeyInt( Dict, int, int, int * );

/* delete the most recently inserted record with the given key */
/* if there is no such record, has no effect */
void DictDelete(Dict, const char * );
void DictDeleteInt( Dict, int );
void DictDeleteTwoKeyInt( Dict, int, int );

#endif /* __HASH_H_ */