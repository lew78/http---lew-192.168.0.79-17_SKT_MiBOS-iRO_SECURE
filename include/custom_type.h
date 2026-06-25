#ifndef __CUSTOM_TYPE_H_
#define __CUSTOM_TYPE_H_

typedef unsigned char  BOOLEAN       ;
typedef unsigned char  BOOL          ;
typedef unsigned char  BYTE          ;
typedef unsigned short UINT16        ; /* Unsigned 16 bit quantity */
typedef unsigned int   UINT32        ; /* Unsigned 32 bit quantity */
typedef unsigned long long int UINT64; /* Unsigned 32 bit quantity */

typedef unsigned char  INT8U         ; /* Unsigned  8 bit quantity */
typedef signed   char  INT8S         ; /* Signed    8 bit quantity */
typedef unsigned char  INT08U        ; /* Unsigned  8 bit quantity */
typedef signed   char  INT08S        ; /* Signed    8 bit quantity */
typedef unsigned short INT16U        ; /* Unsigned 16 bit quantity */
typedef signed   short INT16S        ; /* Signed   16 bit quantity */
typedef unsigned int   INT32U        ; /* Unsigned 32 bit quantity */
typedef signed   int   INT32S        ; /* Signed   32 bit quantity */

typedef float			FP32		;
typedef double			FP64		;
#define MIN(val, max)				(((val)<(max))?(val):(max))
#define MAX(val, max)				(((val)>(max))?(val):(max))
#define BOUND(min, val, max)		 MIN(MAX(val, min), max)

#endif /* __CUSTOM_TYPE_H_ */
