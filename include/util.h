#ifndef _UTIL_H_
#define _UTIL_H_

#define Time1mSec      1
#define Time10mSec     10
#define Time100mSec    100
#define Time1Sec       1000L
#define	Time1Min       60000L
#define	Time1Hour      3600000L

#define IF_NAME         "eth0"
#define USB_IF_NAME     "eth1"
#define IF_NETMASK      "255.255.0.0" /* Not Used */
/*
#define USB_IF_NETMASK  "255.0.0.0"
*/
#define INTERFACE_UP   1
#define INTERFACE_DOWN 2

#define TK_ALLOC(type, count) (type *)calloc( count, sizeof(type) )
#define TK_ALLOC_SAFE(type, count) (type *)tk_calloc_checked( (size_t)(count), sizeof(type) )
#define TK_ALLOC_NO_TYPE(type, count) (type )calloc( count, 1 )

#define TK_FREE(pointer) { if ( NULL != pointer ) { free( pointer ); pointer = NULL; } }

typedef struct __Str_Name{
    int    index;
    char * name ;
} ST_Str_Name;

/* -------------------------------------------------------------------------- */
/* Safe Memory                                                                */
void * tk_calloc_checked( size_t, size_t );
char * tk_strdup_checked( const char * );

/* -------------------------------------------------------------------------- */
/* Util Init & command                                                        */
void init_util ( int ** );
//2020-05-06 20pncr		
void close_util( void );
void setup_command( ST_Command_Table * );
void command( COMMAND_TYPE , void * );

/* -------------------------------------------------------------------------- */
/* String                                                                     */
void ltrim( char * );
void rtrim( char * );
void trim ( char * );

int hexa2byte ( char * , int , BYTE * );
int byte2hex  ( BYTE * , int , char * );
int byte2hex_r( BYTE * , int , char * );

void Wordto2Byte( INT8U *, INT16U );
void Wordto2ByteInstall( INT8U * , INT16U  );
void little_BytetoWord( INT8U * val, INT16U * wval );
void big_BytetoWord( INT8U * val, INT16U * wval );
INT8U atoh( INT8U value );
INT8U AtoHex2( INT8U *_d );
INT16U AtoHex4( INT8U *_d );
INT32U AtoHex6( INT8U *_d );
INT32U AtoHex8( INT8U *_d );

/* -------------------------------------------------------------------------- */
/* etc                                                                        */
INT16U convPauPwr( INT8U int_val, INT8U point_val );
size_t u_strlen( unsigned char * str );

/* -------------------------------------------------------------------------- */
/* Time                                                                       */
void sys_usleep( int );
void sys_sleep ( int );

/* -------------------------------------------------------------------------- */
/* System                                                                     */
int system_cmd( char * );
int rsps_system_cmd( char * ptrcmd );
//2020-05-06 20pncr		
int sys_cmd_raw( char *, int );
FILE * sys_cmd_pipe_open( const char *, pid_t * );
int sys_cmd_pipe_close( FILE *, pid_t );
unsigned int getBootCount( void );
int ResetBootCount( void );

char * get_version_bootstrap( void );
char * get_version_uboot ( void );
char * get_version_kernel( void );
char * get_version_rootfs( void );
char * get_version_appfs ( void );

int dhcpclient_daemon( char *, int );
int ftp_restart( int );
int ftp_state( void );

unsigned int get_tickcount( void );
unsigned int getcalctimer( unsigned int );
int gettimercompare( unsigned int * , unsigned int );

int is_observer_alive (void);

int cpu_load( int * );

/* -------------------------------------------------------------------------- */
/* Network                                                                    */
int net_ifconfig ( const char *, int );
int net_ifconfig_up( const char *);
int getMACAddress( const char *, char * );
int getNetworkIP ( const char *, char * );
int getNetworkIPv6( const char * , char * );
int get_Uboot_NetworkIP( unsigned char * );
int get_Uboot_GatewayIP( unsigned char * );
int get_Uboot_SubnetIP( unsigned char *  );
int get_Uboot_MacAddress( unsigned char *);
int get_Uboot_USBMacAddress( unsigned char *);

int set_DHCPServer_net (int group_id_current, int enable);
int changeIP     ( char * , char * );
int changeGW     ( char * , char * );
int changeMAC    ( char *, int );
int changeUSBEtherIP ( char * , char * );
int changeUSBEtherGW ( char * );
int changeUSBEtherMAC( char *, int );
int changeUSBEtherIPv6 ( char * , char * );
int changeUSBEtherGWv6 ( char * , char * );

int check_arp( char * );
int send_garp( INT8U *, INT8U *, char * );

int convert_IP   ( unsigned int, char * );

int add_IPTables(ST_PortFwd_Info *, INT8U *);
int add_PortFwd_Masquerade( void );
int flush_IPTables(void);
/* -------------------------------------------------------------------------- */
/* File IO                                                                    */
int is_exist_file( char * );
int sys_mkdir    ( char * , mode_t );
int sys_rm       ( char *, char *, int );
int sys_mv       ( char *, char *, char *, int );
int sys_cp       ( char *, char *, char *, int );
int sys_unzip    ( char *, char *, char * );
int sys_filefind ( char *, char * );
int is_empty_dir ( char *, char * );
int get_file_size (int fd);

int get_file_size_byte(char *filename);

#endif /* _UTIL_H_ */
