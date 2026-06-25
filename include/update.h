#ifndef _UPDATE_H_
#define _UPDATE_H_

/* -------------------------------------------------------------------------- */
/* Define                                                                     */
/* Uboot Envirionment Variables */
#define STR_BOOTCOUNT   "bootcount"

#define STR_TYPE_KERNEL "kernel_type"
#define STR_TYPE_RFS    "rfs_type"
#define STR_TYPE_APP    "app_type"
#define STR_TYPE_CONFIG "config_type"
#define STR_TYPE_WEBSYS "websys_type"
#define STR_TYPE_WEBAPP "webapp_type"

#define STR_SWAP_KERNEL "kernel_swap"
#define STR_SWAP_RFS    "rfs_swap"
#define STR_SWAP_APP    "app_swap"
#define STR_SWAP_WEBSYS "websys_swap"
#define STR_SWAP_WEBAPP "webapp_swap"

#define STR_SWAP_UBOOT  "uboot_swap"

#define STR_MASTER      "m"
#define STR_SLAVE       "s"

/* -------------------------------------------------------------------------- */
/* Structure                                                                  */


/* -------------------------------------------------------------------------- */
/* Enumerator                                                                 */
typedef enum __SYSTEM_AREA
{
	AREA_KERNEL = 0,
	AREA_RFS       ,
	AREA_APP       ,
	AREA_CONFIG    ,
	AREA_WEBSYS    ,
	AREA_WEBAPP    ,
	AREA_DOWNLOAD
} SYSTEM_AREA;

typedef enum __PARTITION_TYPE
{
	PARTITION_TYPE_UNKNOWN = -1,
	PARTITION_TYPE_MASTER  =  0,
	PARTITION_TYPE_SLAVE   =  1
} PARTITION_TYPE;

typedef enum __PARTITION_SWAP
{
	PARTITION_SWAP_UNKNOWN  = -1,
	PARTITION_SWAP_OFF      =  0,
	PARTITION_SWAP_ON       =  1,
	PARTITION_SWAP_CHANGED  =  2,
	PARTITION_SWAP_NO_CLEAR =  3,

} PARTITION_SWAP;

/* -------------------------------------------------------------------------- */
/* External Function Definition                                               */
int Update_Init( void );

PARTITION_TYPE get_Parition_Kernel( void );
PARTITION_TYPE get_Parition_RFS   ( void );
PARTITION_TYPE get_Parition_APP   ( void );

int get_Update( SYSTEM_AREA );

char       * get_Path_APP     ( void );
const char * get_Path_Config_m( void );
const char * get_Path_Config_s( void );
const char * get_Path_Web     ( void );
const char * get_Path_Download( void );

int update_BootStrap( char * );
int update_UBoot    ( char * );
int update_Kernel   ( char *, PARTITION_TYPE * );
int update_RFS      ( char *, PARTITION_TYPE * );
int update_APP      ( char *, PARTITION_TYPE * );
int update_WEBSYS   ( char *, PARTITION_TYPE * );
int update_WEBAPP   ( char *, PARTITION_TYPE * );

int config_backup_all( void );

unsigned int get_BootCount( void );
int Reset_BootCount( void );

char * version_bootstrap( void );
char * version_uboot    ( void );
char * version_kernel   ( void );
char * version_rootfs   ( void );
char * version_appfs    ( void );

int get_Recovery_Kernel( void );
int get_Recovery_RFS   ( void );
int get_Uboot_Swap     ( void );

int mtd_read( const char * );

#endif /* _UPDATE_H_ */
