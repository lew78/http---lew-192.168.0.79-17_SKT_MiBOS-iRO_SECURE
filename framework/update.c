#include "common_header.h"
#include "agent_define.h"
#include "libsemaphore.h"
#include "queue.h"
#include "framework_conf.h"
#include "core_conf.h"
#include "debug.h"
#include "transport.h"

#include "update.h"

/*////////////////////////////////////////////////////////////////////////////*/
/* Debug                                                                      */
#define D_INFO ( D_UPDATE | D2_INFO )
#define D_ERR  ( D_UPDATE | D2_ERR  )

/*////////////////////////////////////////////////////////////////////////////*/
/* Global Variables                                                           */

/*////////////////////////////////////////////////////////////////////////////*/
/* Local Variables                                                            */
static char * s_Path_APP      = NULL;

static unsigned int s_BootCount = 0;

static PARTITION_TYPE s_Type_Kernel = PARTITION_TYPE_UNKNOWN;
static PARTITION_TYPE s_Type_RFS    = PARTITION_TYPE_UNKNOWN;
static PARTITION_TYPE s_Type_APP    = PARTITION_TYPE_UNKNOWN;

static int s_Is_Update_Kernel = ERR_SUCCESS;
static int s_Is_Update_RFS    = ERR_SUCCESS;
static int s_Is_Update_APP    = ERR_SUCCESS;

static char s_Version_BootStrap[10];
static char s_Version_UBoot    [10];
static char s_Version_Kernel   [10];
static char s_Version_RFS      [10];
static char s_Version_APP      [10];

static int s_UBoot_Swap = 0;

static int s_Recovery_Kernel = 0;
static int s_Recovery_RFS    = 0;

/* -------------------------------------------------------------------------- */
/* Local Functions                                                            */
static int get_system_uboot_info( char * env_name, char * info )
{
	int nReturn = ERR_FAIL;

	int nLoop = 0;

	char output[100];
	char cmdstr[100];
	char * search = NULL;

	int length = 0;
	pid_t cmd_pid = -1;

	FILE * pfp = NULL;

	memset( cmdstr, '\0', sizeof( cmdstr ) );
	memset( output, '\0', sizeof( output ) );

	/* Command */
	snprintf( cmdstr, sizeof(cmdstr), "%s %s", "fw_printenv ", env_name );

	/* Execute Command */
	pfp = sys_cmd_pipe_open( cmdstr, &cmd_pid );	//semgrep	pfp = popen( cmdstr, "r" );

	if( NULL == pfp )
		return nReturn;

	/* Receive response */
	for( nLoop = 0; nLoop < 10; nLoop++ )
	{
		if ( NULL == fgets( output, sizeof( output ), pfp ) )
		{
			sys_sleep( 50 );
			continue;
		}

		/* Check */
		{
		char *saveptr = NULL;
		search = strtok_r(output, "=\n", &saveptr);

		if ( NULL == search || '\0' == search[0] )
			break;

		if ( NULL != ( search = strtok_r(NULL, "=\n", &saveptr) ) )
		{
			if ( 0 == ( length = strlen(search) ) ) break;

			memcpy( info, search, length + 1 );

			nReturn = ERR_SUCCESS;

			break;
		}
		}
	}

	sys_cmd_pipe_close( pfp, cmd_pid );	//semgrep	pclose( pfp );

	return nReturn;
}

static int set_system_uboot_info( char * env_pair )
{
	int nReturn = ERR_FAIL;

	char cmdstr[100];

	memset( cmdstr, '\0', sizeof( cmdstr ) );

	/* Command */
	snprintf( cmdstr, sizeof(cmdstr), "%s %s", "fw_setenv ", env_pair );

	/* Execute Command */
	nReturn = system_cmd( cmdstr );

	return nReturn;
}

static int check_version( void )
{
	int nReturn = ERR_SUCCESS;

	FILE * fp   = NULL;
	char * line = NULL;

	size_t  len  = 0;
	ssize_t read = 0;

	char seps[] = "()";

	char * tr1 = NULL;
	char * tr2 = NULL;

	char temp [ 100 ];
	char szver[ 100 ];

	int total_len = 0;

	memset( s_Version_BootStrap, '\0', sizeof( s_Version_BootStrap ) ) ;
	memset( s_Version_UBoot    , '\0', sizeof( s_Version_UBoot     ) ) ;
	memset( s_Version_Kernel   , '\0', sizeof( s_Version_Kernel    ) ) ;
	memset( s_Version_RFS      , '\0', sizeof( s_Version_RFS       ) ) ;
	memset( s_Version_APP      , '\0', sizeof( s_Version_APP       ) ) ;

	memset( temp, 0, sizeof( temp ) );

	/* Uboot Version */
	get_system_uboot_info( "ver_boot", s_Version_BootStrap );

	/* Uboot Version */
	get_system_uboot_info( "ver_user", s_Version_UBoot );

	/* Kernel Version */
	if ( NULL != ( fp = fopen( "/proc/version", "r" ) ) )
	{
		if ( 0 < ( read = getline( &line, &len, fp ) ) )
		{
			char *saveptr2 = NULL;
			tr1 = strtok_r( line, seps, &saveptr2 );

			if ( NULL != tr1 )
			{
				snprintf( temp, sizeof( temp ), "%s", tr1 );
			}
			else
			{
				fw_dbgf( D_ERR, "Fail to read /rootfs_version\n" );
				nReturn = ERR_FAIL;
			}
		}

		if ( NULL != line ) { free( line ); line = NULL; }
		if ( NULL != fp   ) { fclose( fp ); fp   = NULL; }

		total_len = strlen( temp );

		if ( 2 < total_len )
		{
			tr2 = strstr( temp , "-" );

			memcpy( s_Version_Kernel, tr2 + 1 , ( strlen( tr2 ) - 2 ));
		}
		else
		{
			fw_dbgf( D_ERR, "Fail to get the Kernel Version : Length\n" );
			nReturn = ERR_FAIL;
		}
	}
	else
	{
		fw_dbgf( D_ERR, "Fail to open /proc/version\n" );
		nReturn = ERR_FAIL;
	}

	/* Root File System Version */
	if ( NULL != ( fp = fopen( "/rootfs_version", "r" ) ) )
	{
		if ( 0 < ( read = getline( &line, &len, fp ) ) )
		{
			memcpy( s_Version_RFS, line, strlen( line ) );
		}
		else
		{
			fw_dbgf( D_ERR, "Fail to read /rootfs_version\n" );
			nReturn = ERR_FAIL;
		}

		if ( NULL != line ) { free( line ); line = NULL; }
		if ( NULL != fp   ) { fclose( fp ); fp   = NULL; }
	}
	else
	{
		fw_dbgf( D_ERR, "Fail to open /rootfs_version\n" );
		nReturn = ERR_FAIL;
	}

	/* App File System Version */
	snprintf( szver, sizeof(szver), "%s", APP_VERSION );	//semgrep	sprintf( szver, "%s", APP_VERSION );

	memcpy( s_Version_APP, szver, strlen( szver ) );

	return nReturn ;
}

static int sys_get_type( SYSTEM_AREA area, PARTITION_TYPE * ptype )
{
	int nReturn = ERR_FAIL;

	char szType[50];

	char * pArea_Type = NULL;

	if ( NULL == ptype ) return nReturn;

	/* Area */
	if      ( AREA_KERNEL == area )
		pArea_Type = STR_TYPE_KERNEL;
	else if ( AREA_RFS == area )
		pArea_Type = STR_TYPE_RFS;
	else if ( AREA_APP == area )
		pArea_Type = STR_TYPE_APP;
	else if ( AREA_CONFIG == area )
		pArea_Type = STR_TYPE_CONFIG;
	else
		goto __error_1;

	if ( ERR_FAIL != ( nReturn = get_system_uboot_info( pArea_Type, szType ) ) )
	{
		if ( 'm' == szType[0] )
			*ptype = PARTITION_TYPE_MASTER;
		else if ( 's' == szType[0] )
			*ptype = PARTITION_TYPE_SLAVE;
		else
			*ptype = PARTITION_TYPE_UNKNOWN;
/* For Debug
		if ( 'm' == szType[0] )
			fw_dbg( D_ERR, "PARTITION_TYPE_MASTER \n" );
		else if ( 's' == szType[0] )
			fw_dbg( D_ERR, "PARTITION_TYPE_SLAVE \n" );
		else
			fw_dbg( D_ERR, "PARTITION_TYPE_UNKNOWN \n" );
*/
	}
	else
	{
		fw_dbgf( D_ERR, "Failed to call get_system_uboot_info \n" );
	}

	nReturn = ERR_SUCCESS;

__finally:
	return nReturn;

__error_1:
	fw_dbgf( D_ERR, "Unknow type of System Area.\n" );

	goto __finally;
}

static int sys_set_type( SYSTEM_AREA area, PARTITION_TYPE type )
{
	int nReturn = ERR_FAIL;

	char pEnvPair[255];

	char * pPartition_Type = NULL;
	char * pArea_Type      = NULL;

	PARTITION_TYPE check_type = PARTITION_TYPE_UNKNOWN;

	/* Partition Type */
	if      ( PARTITION_TYPE_MASTER == type )
		pPartition_Type = STR_MASTER;
	else if ( PARTITION_TYPE_SLAVE == type )
		pPartition_Type = STR_SLAVE;

	/* Area */
	if      ( AREA_KERNEL == area )
		pArea_Type = STR_TYPE_KERNEL;
	else if ( AREA_RFS == area )
		pArea_Type = STR_TYPE_RFS;
	else if ( AREA_APP == area )
		pArea_Type = STR_TYPE_APP;
	else if ( AREA_CONFIG == area )
		pArea_Type = STR_TYPE_CONFIG;
	else
		goto __error_1;

	snprintf( pEnvPair, sizeof(pEnvPair), "%s %s", pArea_Type, pPartition_Type );

	if ( ERR_FAIL != ( nReturn = set_system_uboot_info( pEnvPair ) ) )
	{
		if ( ERR_FAIL != ( nReturn = sys_get_type( area, &check_type ) ) )
		{
			if ( type != check_type )
				goto __error_4;
		}
		else
			goto __error_3;
	}
	else
		goto __error_2;


	nReturn = ERR_SUCCESS;

__finally:
	return nReturn;

__error_4:
	fw_dbgf( D_ERR, "Failed to set a app_type \n" );
	goto __finally;
__error_3:
	fw_dbgf( D_ERR, "Failed to call sys_get_app_type \n" );
	goto __finally;
__error_2:
	fw_dbgf( D_ERR, "Failed to call set_system_uboot_info \n" );
	goto __finally;
__error_1:
	fw_dbgf( D_ERR, "Unknow type of System Area.\n" );
	goto __finally;
}

static int sys_get_swap( SYSTEM_AREA area, PARTITION_SWAP * pswap )
{
	int nReturn = ERR_FAIL;

	char szSwap[50];

	char * pArea_Swap = NULL;

	if ( NULL == pswap ) return nReturn;

	/* Area */
	if      ( AREA_KERNEL == area )
		pArea_Swap = STR_SWAP_KERNEL;
	else if ( AREA_RFS == area )
		pArea_Swap = STR_SWAP_RFS;
	else if ( AREA_APP == area )
		pArea_Swap = STR_SWAP_APP;
	else
		goto __error_1;

	if ( ERR_FAIL != ( nReturn = get_system_uboot_info( pArea_Swap, szSwap ) ) )
	{
		if ( '0' == szSwap[0] )
			*pswap = PARTITION_SWAP_OFF;
		else if ( '1' == szSwap[0] )
			*pswap = PARTITION_SWAP_ON;
		else if ( '2' == szSwap[0] )
			*pswap = PARTITION_SWAP_CHANGED;
		else if ( '3' == szSwap[0] )
			*pswap = PARTITION_SWAP_NO_CLEAR;
		else
			*pswap = PARTITION_SWAP_UNKNOWN;
	}
	else
	{
		fw_dbgf( D_ERR, "Failed to call get_system_uboot_info \n" );
	}

	nReturn = ERR_SUCCESS;

__finally:
	return nReturn;

__error_1:
	fw_dbgf( D_ERR, "Unknow Swap of System Area.\n" );
	goto __finally;
}

static int sys_set_swap( SYSTEM_AREA area, PARTITION_SWAP swap )
{
	int nReturn = ERR_FAIL;

	char pEnvPair[255];

	char * pArea_Swap = NULL;

	PARTITION_SWAP check_swap = PARTITION_SWAP_UNKNOWN;

	if ( PARTITION_SWAP_OFF > swap || PARTITION_SWAP_NO_CLEAR < swap )
		goto __error_1;

	/* Area */
	if      ( AREA_KERNEL == area )
		pArea_Swap = STR_SWAP_KERNEL;
	else if ( AREA_RFS == area )
		pArea_Swap = STR_SWAP_RFS;
	else if ( AREA_APP == area )
		pArea_Swap = STR_SWAP_APP;
	else
		goto __error_2;

	snprintf( pEnvPair, sizeof(pEnvPair), "%s %d",
              pArea_Swap, swap );

	if ( ERR_FAIL != ( nReturn = set_system_uboot_info( pEnvPair ) ) )
	{
		if ( ERR_FAIL != ( nReturn = sys_get_swap( area, &check_swap ) ) )
		{
			if ( swap != check_swap )
				goto __error_5;
		}
		else
			goto __error_4;
	}
	else
		goto __error_3;


	nReturn = ERR_SUCCESS;

__finally:
	return nReturn;

__error_5:
	fw_dbgf( D_ERR, "Failed to set a app_swap \n" );
	goto __finally;
__error_4:
	fw_dbgf( D_ERR, "Failed to call sys_get_app_swap \n" );
	goto __finally;
__error_3:
	fw_dbgf( D_ERR, "Failed to call set_system_uboot_info \n" );
	goto __finally;
__error_2:
	fw_dbgf( D_ERR, "Unknow type of Partition Swap.\n" );
	goto __finally;
__error_1:
	fw_dbgf( D_ERR, "Unknow type of System Area.\n" );
	goto __finally;
}

static int Uboot_Swap( void )
{
	int nReturn = ERR_FAIL;

	char szSwap[50];

	char * pArea_Swap = STR_SWAP_UBOOT;

	s_UBoot_Swap = 0;

	if ( ERR_FAIL != ( nReturn = get_system_uboot_info( pArea_Swap, szSwap ) ) )
	{
		szSwap[1] = '\0';

		if ( '0' <= szSwap[0] && '7' >= szSwap[0] )
		{
			s_UBoot_Swap = atoi( szSwap );
		}
		else
			goto __error_1;
	}
	else
		goto __error_2;

	nReturn = ERR_SUCCESS;

__finally:
	return nReturn;

__error_2:
	fw_dbgf( D_ERR, "Failed to call get_system_uboot_info \n" );
	goto __finally;
__error_1:
	fw_dbgf( D_ERR, "Unknown Swap of Uboot.\n" );
	goto __finally;
}

static int check_Kernel( void )
{
	int nReturn = ERR_FAIL;

	char buf[255] = {0x00,};
	int fd = -1;
	int header = 0;

	/* Dump Kernel */
	snprintf( buf, sizeof(buf), "%s/nanddump %s %s -q -d %d -f %s/dump_%s",
			( PARTITION_TYPE_MASTER == get_Parition_APP( ) )?
						MOUNT_APP_M:MOUNT_APP_S,
			( PARTITION_TYPE_MASTER == get_Parition_Kernel( ) )?
						MTD_KERNEL_S:MTD_KERNEL_M,
			( 0 == KERNEL_DUMP_SIZE_FOR_FULL_CHECK )?"-l 2048":"",
			DUMP_SLEEP_INTERVAL,
			USER_ROOT_PATH,
			KERNEL_FILE );

	//fw_dbgf( D_ERR, VT_GREEN "%s\n" VT_END, buf);
			
	if ( ERR_SUCCESS != rsps_system_cmd( buf ) )	//2020-05-06 20pncr		if ( ERR_SUCCESS != system_cmd( buf ) )
	{
		fw_dbgf( D_ERR, VT_RED "ERROR : Kernel Dump [%s/dump_%s]\n" VT_END,
											USER_ROOT_PATH, KERNEL_FILE );

		goto __finally;
	}
	rsps_system_cmd("sync");	//2020-05-13 20pncr
	sys_sleep(500);				//2020-05-13 20pncr
	/* Check Header */
	snprintf( buf, sizeof(buf), "%s/dump_%s", USER_ROOT_PATH, KERNEL_FILE );

	if ( 0 < ( fd = open( buf, O_RDONLY ) ) )
	{
		if ( 4 == read( fd, &header, 4 ) )
		{
			if ( 0x56190527 != header )
			{
				fw_dbgf( D_ERR, VT_RED "ERROR : Kernel Header [%s/dump_%s]\n" VT_END,
													USER_ROOT_PATH, KERNEL_FILE );
				goto __finally;
			}
		}
		else
		{
			fw_dbgf( D_ERR, VT_RED "ERROR : Kernel Read [%s/dump_%s]\n" VT_END,
												USER_ROOT_PATH, KERNEL_FILE );
			goto __finally;
		}
	}
	else
	{
		fw_dbgf( D_ERR, VT_RED "ERROR : Kernel Open [%s/dump_%s]\n" VT_END,
										USER_ROOT_PATH, KERNEL_FILE );
		goto __finally;
	}

	nReturn = ERR_SUCCESS;

__finally:
	if ( -1 != fd ) close( fd );						//2020-05-12 20pncr
	
	snprintf( buf, sizeof(buf), "rm -f %s/dump_*", USER_ROOT_PATH);	//semgrep
	system_cmd( buf );									//semgrep	system_cmd( "rm -f " USER_ROOT_PATH "/dump_*" );	//2020-05-12 20pncr
	rsps_system_cmd("sync");	//2020-05-13 20pncr
	sys_sleep(500);		//2020-05-13 20pncr

	return nReturn;
}

static int recovery_Kernel( void )
{
	int nReturn = ERR_FAIL;

#if 1
	char buf[255] = {0x00,};
	PARTITION_TYPE current_type = get_Parition_Kernel( );

	/* Dump kernel */
	snprintf( buf, sizeof(buf), "%s/nanddump %s -q -d %d -f %s/dump_%s",
			( PARTITION_TYPE_MASTER == get_Parition_APP( ) )?
						MOUNT_APP_M:MOUNT_APP_S,
			( PARTITION_TYPE_MASTER == current_type )?
						MTD_KERNEL_M:MTD_KERNEL_S,
			DUMP_SLEEP_INTERVAL,
			USER_ROOT_PATH,
			KERNEL_FILE );

	//fw_dbgf( D_ERR, VT_GREEN "%s\n" VT_END, buf);

	if ( ERR_SUCCESS != rsps_system_cmd( buf ) )	//2020-05-06 20pncr		if ( ERR_SUCCESS != system_cmd( buf ) )
	{
		fw_dbgf( D_ERR, VT_RED "ERROR : Kernel[%s] Recovery Dump [%s/dump_%s]\n" VT_END,
				( PARTITION_TYPE_MASTER == current_type )?"Master":"Slave",
				USER_ROOT_PATH, KERNEL_FILE );
		goto __finally;
	}

	/* Erase */
	snprintf( buf, sizeof(buf), "flash_erase -j %s 0 0",
				   ( PARTITION_TYPE_MASTER == current_type )?MTD_KERNEL_S:MTD_KERNEL_M );

	if ( ERR_SUCCESS != system_cmd( buf ) )
	{
		fw_dbgf( D_ERR, VT_RED "ERROR : Kernel[%s] Recovery Erase\n" VT_END,
				( PARTITION_TYPE_MASTER == current_type )?"Slave":"Master" );
		goto __finally;
	}

	rsps_system_cmd("sync");	//2020-05-13 20pncr
	sys_sleep(500);		//2020-05-13 20pncr
	/* Write */
	snprintf( buf, sizeof(buf), "nandwrite -p %s %s/dump_%s",
			( PARTITION_TYPE_MASTER == current_type )?
			 	MTD_KERNEL_S:MTD_KERNEL_M,
			USER_ROOT_PATH,
			KERNEL_FILE );

	if ( ERR_SUCCESS != system_cmd( buf ) )
	{
		fw_dbgf( D_ERR, VT_RED "ERROR : Kernel[%s] Recovery Write [%s/dump_%s]\n" VT_END,
				( PARTITION_TYPE_MASTER == current_type )?"Slave":"Master",
				USER_ROOT_PATH, KERNEL_FILE );
		goto __finally;
	}

	nReturn = ERR_SUCCESS;

__finally:
	snprintf( buf, sizeof(buf), "rm -f %s/dump_*", USER_ROOT_PATH);	//semgrep
	system_cmd( buf );									//semgrep	system_cmd( "rm -f " USER_ROOT_PATH "/dump_*" );
	
	rsps_system_cmd("sync");	//2020-05-13 20pncr
	sys_sleep(500);		//2020-05-13 20pncr
#endif /* NEVER */

	return nReturn;
}

#if 1
static int check_RFS( void )
{
	int nReturn = ERR_FAIL;

	char buf[255] = {0x00,};
	int fd = -1;
	int header = 0;

	/* Check mount */
	snprintf( buf, sizeof(buf), "mount -t jffs2 %s %s",
		( PARTITION_TYPE_MASTER == get_Parition_RFS( ) )?
					MTD_BLOCK_ROOTFS_S:MTD_BLOCK_ROOTFS_M,
		MOUNT_ROOTFS_TEMP );

	//fw_dbgf( D_ERR, VT_GREEN "%s\n" VT_END, buf);
	
	if ( ERR_SUCCESS != rsps_system_cmd( buf ) )	//2020-05-06 20pncr		if ( ERR_SUCCESS != system_cmd( buf ) )
	{
		fw_dbgf( D_ERR, VT_RED "ERROR : RFS Mount [%s/dump_%s]\n" VT_END,
											USER_ROOT_PATH, RFS_FILE );
		goto __finally;
	}

	/* Unmount */
	snprintf( buf, sizeof(buf), "umount %s", MOUNT_ROOTFS_TEMP );
	system_cmd( buf );

	/* Dump RootFS */
	snprintf( buf, sizeof(buf), "%s/nanddump %s %s -q -d %d -f %s/dump_%s",
			( PARTITION_TYPE_MASTER == get_Parition_APP( ) )?
						MOUNT_APP_M:MOUNT_APP_S,
			( PARTITION_TYPE_MASTER == get_Parition_RFS( ) )?
						MTD_RFS_S:MTD_RFS_M,
			( 0 == ROOTFS_DUMP_SIZE_FOR_FULL_CHECK )?"-l 2048":"",
			DUMP_SLEEP_INTERVAL,
			USER_ROOT_PATH,
			RFS_FILE );
			
	if ( ERR_SUCCESS != rsps_system_cmd( buf ) )	//2020-05-06 20pncr		if ( ERR_SUCCESS != system_cmd( buf ) )
	{
		fw_dbgf( D_ERR, VT_RED "ERROR : RFS Dump [%s/dump_%s]\n" VT_END,
											USER_ROOT_PATH, RFS_FILE );

		goto __finally;
	}

	rsps_system_cmd("sync");	//2020-05-13 20pncr
	sys_sleep(500);		//2020-05-13 20pncr

	/* Check Header */
	snprintf( buf, sizeof(buf), "%s/dump_%s", USER_ROOT_PATH, RFS_FILE );

	if ( 0 < ( fd = open( buf, O_RDONLY ) ) )
	{
		if ( 4 == read( fd, &header, 4 ) )
		{
			if ( 0xE0011985 != header )
			{
				fw_dbgf( D_ERR, VT_RED "ERROR : RFS Header [%s/dump_%s], [0x%X]\n" VT_END,
													USER_ROOT_PATH, RFS_FILE, header );
				goto __finally;
			}
		}
		else
		{
			fw_dbgf( D_ERR, VT_RED "ERROR : RFS Read [%s/dump_%s]\n" VT_END,
												USER_ROOT_PATH, RFS_FILE );
			goto __finally;
		}
	}
	else
	{
		fw_dbgf( D_ERR, VT_RED "ERROR : RFS Open [%s/dump_%s]\n" VT_END,
										USER_ROOT_PATH, RFS_FILE );
		goto __finally;
	}

	nReturn = ERR_SUCCESS;

__finally:
	if ( -1 != fd ) close( fd );						//2020-05-12 20pncr

	snprintf( buf, sizeof(buf), "rm -f %s/dump_*", USER_ROOT_PATH);	//semgrep
	system_cmd( buf );									//semgrep	system_cmd( "rm -f " USER_ROOT_PATH "/dump_*" );	//2020-05-12 20pncr

	rsps_system_cmd("sync");	//2020-05-13 20pncr
	sys_sleep(500);		//2020-05-13 20pncr

	return nReturn;
}
#else

//semgrep


#endif /* NEVER */



static int recovery_RFS( void )
{
	int nReturn = ERR_FAIL;

	char buf[255] = {0x00,};

	PARTITION_TYPE current_type = get_Parition_RFS( );

	/* Dump RootFS */
	snprintf( buf, sizeof(buf), "%s/nanddump %s -q -d %d -f %s/dump_%s",
			( PARTITION_TYPE_MASTER == get_Parition_APP( ) )?
						MOUNT_APP_M:MOUNT_APP_S,
			( PARTITION_TYPE_MASTER == current_type )?MTD_RFS_M:MTD_RFS_S,
			DUMP_SLEEP_INTERVAL,
			USER_ROOT_PATH,
			RFS_FILE );

	//fw_dbgf( D_ERR, VT_GREEN "%s\n" VT_END, buf);

	if ( ERR_SUCCESS != rsps_system_cmd( buf ) )	//2020-05-06 20pncr		if ( ERR_SUCCESS != system_cmd( buf ) )
	{
		fw_dbgf( D_ERR, VT_RED "ERROR : RFS[%s] Recovery Dump [%s/dump_%s]\n" VT_END,
				( PARTITION_TYPE_MASTER == current_type )?"Master":"Slave",
				USER_ROOT_PATH, RFS_FILE );
		goto __finally;
	}

	/* Erase */
	snprintf( buf, sizeof(buf), "flash_erase -j %s 0 0",
				   ( PARTITION_TYPE_MASTER == current_type )?MTD_RFS_S:MTD_RFS_M );

	if ( ERR_SUCCESS != system_cmd( buf ) )
	{
		fw_dbgf( D_ERR, VT_RED "ERROR : RFS[%s] Recovery Erase\n" VT_END,
				( PARTITION_TYPE_MASTER == current_type )?"Slave":"Master" );
		goto __finally;
	}
	rsps_system_cmd("sync");	//2020-05-13 20pncr
	sys_sleep(500);		//2020-05-13 20pncr

	/* Write */
	snprintf( buf, sizeof(buf), "nandwrite -p %s %s/dump_%s",
			 ( PARTITION_TYPE_MASTER == current_type )?MTD_RFS_S:MTD_RFS_M,
			USER_ROOT_PATH,
			RFS_FILE );

	if ( ERR_SUCCESS != system_cmd( buf ) )
	{
		fw_dbgf( D_ERR, VT_RED "ERROR : RFS[%s] Recovery Write [%s/dump_%s]\n" VT_END,
				( PARTITION_TYPE_MASTER == current_type )?"Slave":"Master",
				USER_ROOT_PATH, RFS_FILE );
		goto __finally;
	}

	nReturn = ERR_SUCCESS;


__finally:
	snprintf( buf, sizeof(buf), "rm -f %s/dump_*", USER_ROOT_PATH);	//semgrep
	system_cmd( buf );									//semgrep	system_cmd( "rm -f " USER_ROOT_PATH "/dump_*" );

	rsps_system_cmd("sync");	//2020-05-13 20pncr
	sys_sleep(500);		//2020-05-13 20pncr

	return nReturn;
}

/* -------------------------------------------------------------------------- */
/* Global Functions                                                           */
int Update_Init( void )
{
	int nReturn = ERR_FAIL;

	PARTITION_SWAP swap = PARTITION_SWAP_UNKNOWN;
	PARTITION_TYPE s_Type_Current = PARTITION_TYPE_UNKNOWN;

	if ( NULL == (s_Path_APP = (char *)tk_calloc_checked( 255, sizeof(char) ) ) )	//semgrep	if ( NULL == (s_Path_APP = TK_ALLOC_SAFE( char, 255 ) ) )
		goto __error_1;

	sys_mkdir( MOUNT_ROOTFS_TEMP, 755 );

	/* ---------------------------------------------------------------------- */
	/* Kernel */
	sys_get_swap( AREA_KERNEL, &swap );

	if ( PARTITION_SWAP_CHANGED == swap )
	{
		/* Clear */
		if ( ERR_FAIL == ( nReturn = sys_set_swap( AREA_KERNEL, PARTITION_SWAP_OFF ) ) )
			fw_dbg( D_ERR, "Failed to clear SWAP for Kernel \n" );
	}
	else if ( PARTITION_SWAP_NO_CLEAR == swap )
	{
		/* Failed to Update */
		s_Is_Update_Kernel = ERR_UPDATE_FAIL;
		sys_set_swap( AREA_KERNEL, PARTITION_SWAP_OFF );
	}

	sys_get_type( AREA_KERNEL, &s_Type_Kernel );

	fw_dbg( D_INFO, "----------------------------------------\n" );
	fw_dbg( D_INFO, "  Partition\n" );

	if ( PARTITION_TYPE_MASTER == s_Type_Kernel )
	{
		fw_dbg( D_INFO, "\tKernel      Master : [ %s ] \n", MTD_KERNEL_M);
	}
	else if ( PARTITION_TYPE_SLAVE == s_Type_Kernel )
	{
		fw_dbg( D_INFO, "\tKernel      Slave  : [ %s ] \n", MTD_KERNEL_S);
	}
	else if ( PARTITION_TYPE_UNKNOWN == s_Type_Kernel )
	{
		fw_dbg( D_INFO, "\tKernel      Master : [ %s ] \n", MTD_KERNEL_M);
		s_Type_Kernel = PARTITION_TYPE_MASTER;
		sys_set_type( AREA_KERNEL, s_Type_Kernel );

		/* reboot */
	}

	if ( ERR_SUCCESS != s_Is_Update_Kernel )
		fw_dbg( D_INFO, "\t            Update Failed.\n");

	/* ---------------------------------------------------------------------- */
	/* RFS */
	sys_get_swap( AREA_RFS, &swap );

	if ( PARTITION_SWAP_CHANGED == swap )
	{
		/* Clear */
		if ( ERR_FAIL == ( nReturn = sys_set_swap( AREA_RFS, PARTITION_SWAP_OFF ) ) )
			fw_dbg( D_ERR, "Failed to clear SWAP for RFS \n" );
	}
	else if ( PARTITION_SWAP_NO_CLEAR == swap )
	{
		/* Failed to Update */
		s_Is_Update_RFS = ERR_UPDATE_FAIL;
		sys_set_swap( AREA_RFS, PARTITION_SWAP_OFF );
	}

	sys_get_type( AREA_RFS, &s_Type_RFS );

	if ( PARTITION_TYPE_MASTER == s_Type_RFS )
	{
		fw_dbg( D_INFO, "\tRFS         Master : [ %s ] \n", MTD_RFS_M);
	}
	else if ( PARTITION_TYPE_SLAVE == s_Type_RFS )
	{
		fw_dbg( D_INFO, "\tRFS         Slave  : [ %s ] \n", MTD_RFS_S);
	}
	else if ( PARTITION_TYPE_UNKNOWN == s_Type_RFS )
	{
		fw_dbg( D_INFO, "\tRFS         Master : [ %s ] \n", MTD_RFS_M);
		s_Type_RFS = PARTITION_TYPE_MASTER;
		sys_set_type( AREA_RFS, s_Type_RFS );

		/* reboot */
	}

	if ( ERR_SUCCESS != s_Is_Update_RFS )
		fw_dbg( D_INFO, "\t            Update Failed.\n");

	/* ---------------------------------------------------------------------- */
	/* APP */
	if ( ERR_SUCCESS == sys_get_type( AREA_APP, &s_Type_APP ) )
	{
		char path[256];
	    memset(path, 0x00, sizeof(path));
	    readlink("/proc/self/exe", path, 256);
		if ( 0 == strncmp( path, APP_PARTITION_PATH_M, 9 ) )
		{
			s_Type_Current = PARTITION_TYPE_MASTER;
		}
		else if ( 0 == strncmp( path, APP_PARTITION_PATH_S, 9 ) )
		{
			s_Type_Current = PARTITION_TYPE_SLAVE;
		}

		if( s_Type_Current == PARTITION_TYPE_MASTER && PARTITION_TYPE_SLAVE == s_Type_APP )
		{
			sys_set_type( AREA_APP, PARTITION_TYPE_MASTER );
			s_Type_APP = PARTITION_TYPE_MASTER;
		}
		else if( s_Type_Current == PARTITION_TYPE_SLAVE && PARTITION_TYPE_MASTER == s_Type_APP )
		{
			sys_set_type( AREA_APP, PARTITION_TYPE_SLAVE );
			s_Type_APP = PARTITION_TYPE_SLAVE;
		}
	}

	if ( PARTITION_TYPE_MASTER == s_Type_APP )
	{
		memcpy( s_Path_APP, APP_PARTITION_PATH_M, sizeof(APP_PARTITION_PATH_M) );
		fw_dbg( D_INFO, "\tApplication Master : [ %s ] \n", APP_PARTITION_PATH_M);
	}
	else if ( PARTITION_TYPE_SLAVE == s_Type_APP )
	{
		memcpy( s_Path_APP, APP_PARTITION_PATH_S, sizeof(APP_PARTITION_PATH_S) );
		fw_dbg( D_INFO, "\tApplication Slave  : [ %s ] \n", APP_PARTITION_PATH_S);
	}
	else if ( PARTITION_TYPE_UNKNOWN == s_Type_APP )
	{
		fw_dbg( D_INFO, "\tApplication Master : [ %s ] \n", APP_PARTITION_PATH_M);
		s_Type_APP = PARTITION_TYPE_MASTER;
		sys_set_type( AREA_APP, s_Type_APP );
		memcpy( s_Path_APP, APP_PARTITION_PATH_M, sizeof(APP_PARTITION_PATH_M) );

		/* reboot */
	}

	sys_get_swap( AREA_APP, &swap );

	if ( PARTITION_SWAP_CHANGED == swap )
	{
		if ( s_Type_Current == PARTITION_TYPE_MASTER )
		{
			if ( PARTITION_TYPE_MASTER == s_Type_APP )
			{
				/* Clear */
				if ( ERR_FAIL == ( nReturn = sys_set_swap( AREA_APP, PARTITION_SWAP_OFF ) ) )
					fw_dbgf( D_ERR, "Failed to clear SWAP for APP \n" );
			}
			else
			{
				s_Is_Update_APP = ERR_UPDATE_FAIL;
			}
		}
		else if ( s_Type_Current == PARTITION_TYPE_SLAVE )
		{
			if ( PARTITION_TYPE_SLAVE == s_Type_APP )
			{
				/* Clear */
				if ( ERR_FAIL == ( nReturn = sys_set_swap( AREA_APP, PARTITION_SWAP_OFF ) ) )
					fw_dbgf( D_ERR, "Failed to clear SWAP for APP \n" );
			}
			else
			{
				s_Is_Update_APP = ERR_UPDATE_FAIL;
			}
		}
	}
	else if ( PARTITION_SWAP_NO_CLEAR == swap )
	{
		/* Failed to Update */
		s_Is_Update_APP = ERR_UPDATE_FAIL;
		sys_set_swap( AREA_APP, PARTITION_SWAP_OFF );
	}

	if ( ERR_SUCCESS != s_Is_Update_APP )
		fw_dbg( D_INFO, "\t            Update Failed.\n");

	check_version();

	fw_dbg( D_INFO, "\n" );
	fw_dbg( D_INFO, "----------------------------------------\n" );
	fw_dbg( D_INFO, " [ %-12s ] Ver %s  \n", "BootStrap"  , version_bootstrap() );
	fw_dbg( D_INFO, " [ %-12s ] Ver %s  \n", "UBoot"      , version_uboot    () );
	fw_dbg( D_INFO, " [ %-12s ] Ver %s  \n", "Kernel"     , version_kernel   () );
	fw_dbg( D_INFO, " [ %-12s ] Ver %s  \n", "RFS"        , version_rootfs   () );
	fw_dbg( D_INFO, "----------------------------------------\n" );

	Uboot_Swap();

	fw_dbg( D_INFO, " [ %-12s ]     %d  \n", "Uboot_Swap"        , get_Uboot_Swap   () );

	if ( ERR_FAIL == check_Kernel() )
	{
		if ( ERR_FAIL == recovery_Kernel() )
		{
			fw_dbgf( D_ERR, VT_RED "Failed to recover kernel[%s]\n" VT_END,
			( PARTITION_TYPE_MASTER == get_Parition_Kernel( ) )?"Slave":"Master");
			s_Recovery_Kernel = -1;
		}
		else
		{
			fw_dbgf( D_ERR, VT_YELLOW "Recover kernel[%s]\n" VT_END,
				( PARTITION_TYPE_MASTER == get_Parition_Kernel( ) )?"Slave":"Master");
			s_Recovery_Kernel = 1;
		}
	}
	else
	{
		fw_dbgf( D_ERR, VT_YELLOW "kernel[%s] OK\n" VT_END,
			( PARTITION_TYPE_MASTER == get_Parition_Kernel( ) )?"Slave":"Master");
		s_Recovery_Kernel = 0;
	}

	if ( ERR_FAIL == check_RFS() )
	{
		if ( ERR_FAIL == recovery_RFS() )
		{
			fw_dbgf( D_ERR, VT_RED "Failed to recover rootfs[%s]\n" VT_END,
			( PARTITION_TYPE_MASTER == get_Parition_RFS( ) )?"Slave":"Master");

			s_Recovery_RFS = -1;
		}
		else
		{
			fw_dbgf( D_ERR, VT_YELLOW "Recover rootfs[%s]\n" VT_END,
				( PARTITION_TYPE_MASTER == get_Parition_RFS( ) )?"Slave":"Master");
			s_Recovery_RFS = 1;
		}
	}
	else
	{
		fw_dbgf( D_ERR, VT_YELLOW "rootfs[%s] OK\n" VT_END,
			( PARTITION_TYPE_MASTER == get_Parition_RFS( ) )?"Slave":"Master");
		s_Recovery_RFS = 0;
	}

	nReturn = ERR_SUCCESS;

__finally:
	return nReturn;

__error_1:
	TK_FREE( s_Path_APP );

	fw_dbgf( D_ERR, "failed memory free \n" );
	goto __finally;
}

char * get_Path_APP( void )
{
	return s_Path_APP;
}

const char * get_Path_Config_m( void )
{
	return CONF_FILE_PATH_M;
}

const char * get_Path_Config_s( void )
{
	return CONF_FILE_PATH_S;
}

const char * get_Path_Download( void )
{
	return DOWNLOAD_PATH;
}

PARTITION_TYPE get_Parition_Kernel( void )
{
	return s_Type_Kernel;
}

PARTITION_TYPE get_Parition_RFS( void )
{
	return s_Type_RFS;
}

PARTITION_TYPE get_Parition_APP( void )
{
	return s_Type_APP;
}

unsigned int get_BootCount( void )
{
	int nReturn = ERR_FAIL;

	char szBootCount[50];
	char * endptr = NULL;

	char * pBootCount = STR_BOOTCOUNT;

	if ( ERR_FAIL != ( nReturn = get_system_uboot_info( pBootCount, szBootCount ) ) )
	{
		szBootCount[1] = '\0';
		s_BootCount = (unsigned int)strtoul(szBootCount, &endptr, 10);
	}
	else
	{
		s_BootCount = -1;

		fw_dbgf( D_ERR, "Failed to call get_system_uboot_info \n" );
	}

	nReturn = ERR_SUCCESS;

	return s_BootCount;
}

int Reset_BootCount( void )
{
	int nReturn = ERR_FAIL;

	char pEnvPair[255];

	snprintf( pEnvPair, sizeof(pEnvPair), "%s 0", STR_BOOTCOUNT );

	if ( ERR_FAIL == ( nReturn = set_system_uboot_info( pEnvPair ) ) )
		goto __error_1;

	s_BootCount = 0;

	nReturn = ERR_SUCCESS;

__finally:
	return nReturn;

__error_1:
	fw_dbgf( D_ERR, "Failed to set a bootcount \n" );
	goto __finally;
}

int get_Update( SYSTEM_AREA area )
{
	if ( AREA_KERNEL == area )
		return s_Is_Update_Kernel;
	else if ( AREA_RFS == area )
		return s_Is_Update_RFS;
	else if ( AREA_APP == area )
		return s_Is_Update_APP;
	else
		return 0;
}

int update_BootStrap( char * file_name )
{
	int nReturn = ERR_FAIL;

	char szWriteCMD [255];

	snprintf( szWriteCMD, sizeof(szWriteCMD), "%s/%s",
	                                                 DOWNLOAD_PATH, file_name );

	if ( ERR_FAIL == is_exist_file( szWriteCMD ) )
		goto __error_1;

	memset( szWriteCMD, '\0', sizeof(szWriteCMD) );

	/* Erase */
	snprintf( szWriteCMD, sizeof(szWriteCMD), "%s %s 0x%08x %d" ,
                                              "flash_erase"     ,
                                              MTD_UBOOT         ,
                                              BOOT_STRAP_ADDRESS,
                                              BOOT_STRAP_ERASE_BLOCK);

	if ( ERR_FAIL == ( nReturn = system_cmd(szWriteCMD ) ) )
		goto __error_2;

	sys_sleep( 1000 );

	/* Write */
	snprintf( szWriteCMD, sizeof(szWriteCMD), "%s 0x%08x %s %s/%s",
                                              "nandwrite -p -s"   ,
                                              BOOT_STRAP_ADDRESS  ,
                                              MTD_UBOOT           ,
                                              DOWNLOAD_PATH       ,
                                              file_name           );

	if ( ERR_FAIL == ( nReturn = system_cmd( szWriteCMD ) ) )
		goto __error_3;

	sys_sleep( 1000 );

	nReturn = ERR_SUCCESS;

__finally:
	return nReturn;

__error_3:
	fw_dbgf( D_ERR, "Failed to Write \n" );
	goto __finally;
__error_2:
	fw_dbgf( D_ERR, "Failed to Erase \n" );
	goto __finally;
__error_1:
	fw_dbgf( D_ERR, "Not found [%s] \n", szWriteCMD );
	goto __finally;
}

int update_UBoot( char * file_name )
{
	int nReturn = ERR_FAIL;

	char szWriteCMD [255];

	snprintf( szWriteCMD, sizeof(szWriteCMD), "%s/%s",
	                                                 DOWNLOAD_PATH, file_name );

	if ( ERR_FAIL == is_exist_file( szWriteCMD ) )
		goto __error_1;

	memset( szWriteCMD, '\0', sizeof(szWriteCMD) );

	/* Erase */
	snprintf( szWriteCMD, sizeof(szWriteCMD), "%s %s 0x%08x %d" ,
                                              "flash_erase"     ,
                                              MTD_UBOOT         ,
                                              UBOOT_ADDRESS_M   ,
                                              UBOOT_ERASE_BLOCK );

	if ( ERR_FAIL == ( nReturn = system_cmd(szWriteCMD ) ) )
		goto __error_2;

	sys_sleep( 1000 );

	/* Write */
	snprintf( szWriteCMD, sizeof(szWriteCMD), "%s 0x%08x %s %s/%s",
                                              "nandwrite -p -s"   ,
                                              UBOOT_ADDRESS_M     ,
                                              MTD_UBOOT           ,
                                              DOWNLOAD_PATH       ,
                                              file_name           );

	if ( ERR_FAIL == ( nReturn = system_cmd( szWriteCMD ) ) )
		goto __error_3;

	sys_sleep( 1000 );

	/* Erase */
	snprintf( szWriteCMD, sizeof(szWriteCMD), "%s %s 0x%08x %d" ,
                                              "flash_erase"     ,
                                              MTD_UBOOT         ,
                                              UBOOT_ADDRESS_S   ,
                                              UBOOT_ERASE_BLOCK );

	if ( ERR_FAIL == ( nReturn = system_cmd(szWriteCMD ) ) )
		goto __error_2;

	sys_sleep( 1000 );

	/* Write */
	snprintf( szWriteCMD, sizeof(szWriteCMD), "%s 0x%08x %s %s/%s",
                                              "nandwrite -p -s"   ,
                                              UBOOT_ADDRESS_S     ,
                                              MTD_UBOOT           ,
                                              DOWNLOAD_PATH       ,
                                              file_name           );

	if ( ERR_FAIL == ( nReturn = system_cmd( szWriteCMD ) ) )
		goto __error_3;

	sys_sleep( 1000 );

	nReturn = ERR_SUCCESS;

__finally:
	return nReturn;

__error_3:
	fw_dbgf( D_ERR, "Failed to Write \n" );
	goto __finally;
__error_2:
	fw_dbgf( D_ERR, "Failed to Erase \n" );
	goto __finally;
__error_1:
	fw_dbgf( D_ERR, "Not found [%s] \n", szWriteCMD );
	goto __finally;
}

int update_Kernel( char * file_name, PARTITION_TYPE * p_Type )
{
	int nReturn = ERR_FAIL;

	char szWriteCMD [255];

	*p_Type = PARTITION_TYPE_UNKNOWN;

	snprintf( szWriteCMD, sizeof(szWriteCMD), "%s/%s",
				 DOWNLOAD_PATH, file_name );

	if ( ERR_FAIL == is_exist_file( szWriteCMD ) )
		goto __error_1;

	memset( szWriteCMD, '\0', sizeof(szWriteCMD) );

	PARTITION_TYPE current_type = get_Parition_Kernel( );

	/* Erase */
	if ( PARTITION_TYPE_MASTER == current_type )
	{
		snprintf( szWriteCMD, sizeof(szWriteCMD), "%s %s 0 0",
											   "flash_erase -j", MTD_KERNEL_S );
	}
	else
	{
		snprintf( szWriteCMD, sizeof(szWriteCMD), "%s %s 0 0",
											   "flash_erase -j", MTD_KERNEL_M );
	}

	if ( ERR_FAIL == ( nReturn = system_cmd(szWriteCMD ) ) )
		goto __error_2;

	sys_sleep( 1000 );

	/* Write */
	if ( PARTITION_TYPE_MASTER == current_type )
	{
		snprintf( szWriteCMD, sizeof(szWriteCMD), "%s %s %s/%s",
					 "nandwrite -p", MTD_KERNEL_S, DOWNLOAD_PATH, file_name );
	}
	else
	{
		snprintf( szWriteCMD, sizeof(szWriteCMD), "%s %s %s/%s",
					 "nandwrite -p", MTD_KERNEL_M, DOWNLOAD_PATH, file_name );
	}

	if ( ERR_FAIL == ( nReturn = system_cmd( szWriteCMD ) ) )
		goto __error_3;

	sys_sleep( 1000 );

	/* Env */
	if ( ERR_FAIL == sys_set_swap( AREA_KERNEL, PARTITION_SWAP_ON ) )
		goto __error_4;

	if ( PARTITION_TYPE_MASTER == current_type )
		*p_Type = PARTITION_TYPE_SLAVE;
	else
		*p_Type = PARTITION_TYPE_MASTER;


	if ( PARTITION_TYPE_MASTER == current_type )
		*p_Type = PARTITION_TYPE_SLAVE;
	else
		*p_Type = PARTITION_TYPE_MASTER;

	nReturn = ERR_SUCCESS;

__finally:
	return nReturn;

__error_4:
	fw_dbgf( D_ERR, "Failed to set a kernel_type : s \n" );
	goto __finally;
__error_3:
	fw_dbgf( D_ERR, "Failed to Write at [%d] \n", current_type );
	goto __finally;
__error_2:
	fw_dbgf( D_ERR, "Failed to Erase at [%d] \n", current_type );
	goto __finally;
__error_1:
	fw_dbgf( D_ERR, "Not found [%s] \n", szWriteCMD );
	goto __finally;
}

int update_RFS( char * file_name, PARTITION_TYPE * p_Type )
{
	int nReturn = ERR_FAIL;

	char szWriteCMD [255];

	*p_Type = PARTITION_TYPE_UNKNOWN;

	snprintf( szWriteCMD, sizeof(szWriteCMD), "%s/%s",
				 DOWNLOAD_PATH, file_name );

	if ( ERR_FAIL == is_exist_file( szWriteCMD ) )
		goto __error_1;

	memset( szWriteCMD, '\0', sizeof(szWriteCMD) );

	PARTITION_TYPE current_type = get_Parition_RFS( );

	/* Erase */
	if ( PARTITION_TYPE_MASTER == current_type )
	{
		snprintf( szWriteCMD, sizeof(szWriteCMD), "%s %s 0 0",
											   "flash_erase -j", MTD_RFS_S );
	}
	else
	{
		snprintf( szWriteCMD, sizeof(szWriteCMD), "%s %s 0 0",
											   "flash_erase -j", MTD_RFS_M );
	}

	if ( ERR_FAIL == ( nReturn = system_cmd( szWriteCMD ) ) )
		goto __error_2;

	sys_sleep( 1000 );

	/* Write */
	if ( PARTITION_TYPE_MASTER == current_type )
	{
		snprintf( szWriteCMD, sizeof(szWriteCMD), "%s %s %s/%s",
					 "nandwrite -p", MTD_RFS_S, DOWNLOAD_PATH, file_name );
	}
	else
	{
		snprintf( szWriteCMD, sizeof(szWriteCMD), "%s %s %s/%s",
					 "nandwrite -p", MTD_RFS_M, DOWNLOAD_PATH, file_name );
	}

	if ( ERR_FAIL == ( nReturn = system_cmd( szWriteCMD ) ) )
		goto __error_3;

	sys_sleep( 1000 );

	/* Env */
	if ( ERR_FAIL == sys_set_swap( AREA_RFS, PARTITION_SWAP_ON ) )
		goto __error_4;

	if ( PARTITION_TYPE_MASTER == current_type )
		*p_Type = PARTITION_TYPE_SLAVE;
	else
		*p_Type = PARTITION_TYPE_MASTER;

	nReturn = ERR_SUCCESS;

__finally:
	return nReturn;

__error_4:
	fw_dbgf( D_ERR, "Failed to set a RFS_type : s \n" );
	goto __finally;
__error_3:
	fw_dbgf( D_ERR, "Failed to Write at [%d] \n", current_type );
	goto __finally;
__error_2:
	fw_dbgf( D_ERR, "Failed to Erase at [%d] \n", current_type );
	goto __finally;
__error_1:
	fw_dbgf( D_ERR, "Not found [%s] \n", szWriteCMD );
	goto __finally;
}

int update_APP( char * file_name, PARTITION_TYPE * p_APP_Type )
{
	int nReturn = ERR_FAIL;

	char szWriteCMD [255];

	*p_APP_Type = PARTITION_TYPE_UNKNOWN;

	snprintf( szWriteCMD, sizeof(szWriteCMD), "%s/%s",
				 DOWNLOAD_PATH, file_name );

	if ( ERR_FAIL == is_exist_file( szWriteCMD ) )
		goto __error_1;

	memset( szWriteCMD, '\0', sizeof(szWriteCMD) );

	PARTITION_TYPE current_type = get_Parition_APP( );

	/* UMOUNT */
	if ( PARTITION_TYPE_MASTER == current_type )
	{
		snprintf( szWriteCMD, sizeof(szWriteCMD), "%s %s",
											   "umount", MOUNT_APP_S );
	}
	else
	{
		snprintf( szWriteCMD, sizeof(szWriteCMD), "%s %s",
											   "umount", MOUNT_APP_M );
	}

	if ( ERR_FAIL == ( nReturn = system_cmd( szWriteCMD ) ) )
		goto __error_2;

	sys_sleep( 1000 );

	/* Erase */
	if ( PARTITION_TYPE_MASTER == current_type )
	{
		snprintf( szWriteCMD, sizeof(szWriteCMD), "%s %s 0 0",
											   "flash_erase -j", MTD_APP_S );
	}
	else
	{
		snprintf( szWriteCMD, sizeof(szWriteCMD), "%s %s 0 0",
											   "flash_erase -j", MTD_APP_M );
	}

	if ( ERR_FAIL == ( nReturn = system_cmd( szWriteCMD ) ) )
		goto __error_3;

	sys_sleep( 1000 );

	/* Write */
	if ( PARTITION_TYPE_MASTER == current_type )
	{
		snprintf( szWriteCMD, sizeof(szWriteCMD), "%s %s %s/%s",
					 "nandwrite -p", MTD_APP_S, DOWNLOAD_PATH, file_name );
	}
	else
	{
		snprintf( szWriteCMD, sizeof(szWriteCMD), "%s %s %s/%s",
					 "nandwrite -p", MTD_APP_M, DOWNLOAD_PATH, file_name );
	}

	if ( ERR_FAIL == ( nReturn = system_cmd( szWriteCMD ) ) )
		goto __error_4;

	sys_sleep( 1000 );

	/* MOUNT */
	if ( PARTITION_TYPE_MASTER == current_type )
	{
		snprintf( szWriteCMD, sizeof(szWriteCMD), "%s %s %s",
												"mount -t jffs2",
												MTD_BLOCK_APP_S, MOUNT_APP_S );
	}
	else
	{
		snprintf( szWriteCMD, sizeof(szWriteCMD), "%s %s %s",
												"mount -t jffs2",
												MTD_BLOCK_APP_M, MOUNT_APP_M );
	}

	if ( ERR_FAIL == ( nReturn = system_cmd( szWriteCMD ) ) )
		goto __error_5;

	sys_sleep( 1000 );

	/* Env */
	if ( ERR_FAIL == sys_set_swap( AREA_APP, PARTITION_SWAP_ON ) )
		goto __error_6;

	if ( PARTITION_TYPE_MASTER == current_type )
		*p_APP_Type = PARTITION_TYPE_SLAVE;
	else
		*p_APP_Type = PARTITION_TYPE_MASTER;

	nReturn = ERR_SUCCESS;

__finally:
	return nReturn;

__error_6:
	fw_dbgf( D_ERR, "Failed to set a app_type : s \n" );
	goto __finally;
__error_5:
	fw_dbgf( D_ERR, "Failed to mount at [%d] \n", current_type );
	goto __finally;
__error_4:
	fw_dbgf( D_ERR, "Failed to Write at [%d] \n", current_type );
	if ( PARTITION_TYPE_MASTER == current_type )
	{
		snprintf( szWriteCMD, sizeof(szWriteCMD), "%s %s %s",
							   "mount -t jffs2", MTD_BLOCK_APP_S, MOUNT_APP_S );
		system_cmd( szWriteCMD );
	}
	else if ( PARTITION_TYPE_SLAVE == current_type )
	{
		snprintf( szWriteCMD, sizeof(szWriteCMD), "%s %s %s",
							   "mount -t jffs2", MTD_BLOCK_APP_M, MOUNT_APP_M );
		system_cmd( szWriteCMD );
	}
	goto __finally;
__error_3:
	fw_dbgf( D_ERR, "Failed to Erase at [%d] \n", current_type );
	if ( PARTITION_TYPE_MASTER == current_type )
	{
		snprintf( szWriteCMD, sizeof(szWriteCMD), "%s %s %s",
							   "mount -t jffs2", MTD_BLOCK_APP_S, MOUNT_APP_S );
		system_cmd( szWriteCMD );
	}
	else if ( PARTITION_TYPE_SLAVE == current_type )
	{
		snprintf( szWriteCMD, sizeof(szWriteCMD), "%s %s %s",
							   "mount -t jffs2", MTD_BLOCK_APP_M, MOUNT_APP_M );
		system_cmd( szWriteCMD );
	}
	goto __finally;
__error_2:
	fw_dbgf( D_ERR, "Failed to umount at [%d]\n", current_type );
	goto __finally;
__error_1:
	fw_dbgf( D_ERR, "Not found [%s]\n", szWriteCMD );
	goto __finally;
}

char * version_bootstrap( void )
{
	return s_Version_BootStrap;
}

char * version_uboot( void )
{
	return s_Version_UBoot;
}

char * version_kernel( void )
{
	return s_Version_Kernel;
}

char * version_rootfs( void )
{
	return s_Version_RFS;
}

char * version_appfs( void )
{
	return s_Version_APP;
}

int get_Recovery_Kernel( void )
{
	return s_Recovery_Kernel;
}

int get_Recovery_RFS( void )
{
	return s_Recovery_RFS;
}

/**
	0 : Old Version
	1 : Master/Slave Normal ( ECC OK )
	2 : U-boot is recovered from CONFIG_SLAVE to CONFIG_MASTER
	3 : U-boot is failed to recover from CONFIG_SLAVE to CONFIG_MASTER ( Failed to read )
	4 : U-boot is failed to recover from CONFIG_SLAVE to CONFIG_MASTER ( Failed to write & erase )
	5 : U-boot is recovered from CONFIG_MASTER to CONFIG_SLAVE
	6 : U-boot is failed to recover from CONFIG_MASTER to CONFIG_SLAVE ( Failed to read )
	7 : U-boot is failed to recover from CONFIG_MASTER to CONFIG_SLAVE ( Failed to write & erase )
 **/
int get_Uboot_Swap( void )
{
	return s_UBoot_Swap;
}

int mtd_read( const char * mtd )
{
	char buf[255];

	snprintf( buf, sizeof(buf), "%s/nanddump %s -q -d %d -r",
			( PARTITION_TYPE_MASTER == get_Parition_APP( ) )?
						MOUNT_APP_M:MOUNT_APP_S,
			mtd,
			DUMP_SLEEP_INTERVAL );

	//fw_dbgf( D_ERR, VT_GREEN "%s\n" VT_END, buf);

	if ( ERR_SUCCESS != rsps_system_cmd( buf ) )//2020-05-06 20pncr	if ( ERR_SUCCESS != system_cmd( buf ) )
	{
		fw_dbgf( D_ERR, VT_RED "ERROR : Read MTD[%s]\n" VT_END, mtd );

		return ERR_FAIL;
	}

	return ERR_SUCCESS;
}
