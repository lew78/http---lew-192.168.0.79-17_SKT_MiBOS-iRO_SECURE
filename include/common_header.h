#ifndef _COMMON_HEADER_H_
#define _COMMON_HEADER_H_

#ifndef _GNU_SOURCE
#define _GNU_SOURCE
#endif

#include <stdlib.h>
#include <unistd.h>
#include <stdio.h>
#include <stdint.h>
#include <stdlib.h>
#include <string.h> 
#include <fcntl.h>
#include <errno.h>
#include <time.h>
#include <signal.h>
#include <sys/types.h>
#include <sys/socket.h>
#include <sys/stat.h>
#include <netinet/in.h>
#include <arpa/inet.h>
#include <ctype.h>
#include <termios.h>
#include <netdb.h>
#include <sys/ioctl.h>
#include <sys/time.h>
#include <sys/syscall.h>
#include <stdarg.h>
#include <dirent.h>
#include <pthread.h>

#include "custom_type.h"
#include "framework_define.h"
#include "hardware.h"

#include "util.h"

//semgrep #ifdef DEBUG_MEM_CHECK /* Cheking for a Memory Leak */
//semgrep #include "memwatch.h"
//semgrep #endif

//#define CNPR_TEST_USE 	//2021-09-24	//2014-06-26

//#ifdef CNPR_TEST_USE	//2018-11-16
//	#define STATS_TEST
//#endif

//#define	PNCR21_TEST_USE	//2021-09-24	


#endif /* _COMMON_HEADER_H_ */
