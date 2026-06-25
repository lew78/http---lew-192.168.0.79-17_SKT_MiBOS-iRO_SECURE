#ifndef _FRAMEWORK_DEFINE_H_
#define _FRAMEWORK_DEFINE_H_

#include "libsemaphore.h"

/* -------------------------------------------------------------------------- */
/* Framework Operation Parameters                                             */
/* -------------------------------------------------------------------------- */
/* Frequency = FW_TRD_Check_Count * FW_TRD_Check_Sleep_Time */
#define FW_TRD_Check_Count            100
#define FW_TRD_Check_Sleep_Time       100

/* Frequency = FW_TRD_Check_Debug_Count * FW_TRD_Check_Debug_Sleep_Time */
#define FW_TRD_Check_Debug_Count      100
#define FW_TRD_Check_Debug_Sleep_Time 100

/* Queue Limit */
#define FW_QUEUE_PACKET_LIMIT         50
#define FW_QUEUE_PACKET_LIMIT_PRINT   1

/* Configuration File Save Time */
#define FW_CONFIG_SAVE_TIME           10000 /* 10 Second */

/* MAX Print Buffer */
#define MAX_PRINT_SIZE                (1024 * 10)
#define MAX_PRINT_UNIT_SIZE           (512)

/* Network IP Type and USB Ethernet */
#define NET_IP_TYPE        4 /* IP4 : 4, IP6 : 6 */
#define NET_USB_ENABLE     0
#define NET_RESTART_ENABLE 0
#define NET_GARP_ENABLE    1

/* Before ETH Interface is changed, let it do down. */
#define ETH_DOWN_WHEN_CHANGING 1

/* DHCP Daemon */
#define DHCP_DAEMON_ENABLE 0

/* ADC */
/*
 * 0 : CPU ADC
 * 1 : External SPI-ADC
 */
#define ADC_SPI 0

/* AT24 */
#define AT24_EEPEOM 1

/* GPIO Expander */
#define GPIO_EXPANDER 1

/* SNMP */
#define SNMP_ENABLE 0

/* GPIO */
#define GPIO_ENABLE_ALARM_LED 0 /* GPIO Alarm LED Thread      */
#define GPIO_ENABLE_RUN_LED   0 /* GPIO Run LED Thread        */
#define GPIO_ENABLE_TX_LED    0 /* GPIO Network TX LED Thread */
#define GPIO_ENABLE_RX_LED    0 /* GPIO Network RX LED Thread */

/* -------------------------------------------------------------------------- */
/* Define                                                                     */
/* -------------------------------------------------------------------------- */
/* Application Title */
#define APP_NAME                "arbiter"

/* Debug Printf : __FUNCTION__ */
#define FUNC_S  "[%-20s] "
#define FUNC_SL "[%-20s:%-6d] "

/* ERR CODE */
#define ERR_CLOSE               ( 8  & 0xFF0000FF) /* NO Error */
#define ERR_NO_DATA             ( 7  & 0xFF0000FF) /* NO Error */
#define ERR_NOT_FOUND           ( 6  & 0xFF0000FF) /* NO Error */
#define ERR_FTPGET_PROCESS      ( 5  & 0xFF0000FF) /* NO Error */
#define ERR_CONF_SUCCESS_SLAVE  ( 4  & 0xFF0000FF) /* NO Error */
#define ERR_CONF_SUCCESS_MASTER ( 3  & 0xFF0000FF) /* NO Error */
#define ERR_CONF_UPDATE         ( 2  & 0xFF0000FF) /* Need a Update */
#define ERR_BOARDCAST_IP        ( 1  & 0xFF0000FF) /* Broadcast IP */
#define ERR_SUCCESS             ( 0  & 0xFF0000FF) /* NO Error */
#define ERR_FAIL                (-1  & 0xFF0000FF) /* Error */
#define ERR_BUSY                (-2  & 0xFF0000FF) /* Error */
#define ERR_TIMEOUT             (-3  & 0xFF0000FF) /* Timeout or Error */
#define ERR_INTERRUPT           (-4  & 0xFF0000FF) /* Interrupt or Error */
#define ERR_INIT                (-5  & 0xFF0000FF) /* Not Initialized */
#define ERR_UPDATE_FAIL         (-6  & 0xFF0000FF) /* Failed to update */
#define ERR_NOT_INSTALL         (-7  & 0xFF0000FF) /* device not install */
#define ERR_FULL                (-8  & 0xFF0000FF) /* FULL */
#define ERR_EMPTY               (-9  & 0xFF0000FF) /* EMPTY */
#define ERR_INCOMPLETE          (-10 & 0xFF0000FF) /* Incomplete data */

#define ERR_FAIL_CRC            (-11 & 0xFF0000FF) /* CRC Error */
#define ERR_NOT_FOUND_FILE      (-12 & 0xFF0000FF) /* Not found a file */
#define ERR_NOT_FOUND_HOST      (-13 & 0xFF0000FF) /* Not found for host */
#define ERR_NOT_SERVICE         (-14 & 0xFF0000FF) /* The Network service is not available */
#define ERR_INVALID_TYPE        (-15 & 0xFF0000FF) /* Invalid Type */

#define ERR_NOT_CONNECTED       (-27 & 0xFF0000FF)
#define ERR_LOOKUP_ERROR        (-28 & 0xFF0000FF)
#define ERR_NOT_OPEN            (-29 & 0xFF0000FF)
#define ERR_FILE_MOVED          (-30 & 0xFF0000FF)
#define ERR_FATAL               (-31 & 0xFF0000FF)
#define ERR_STORE_FAILED        (-32 & 0xFF0000FF)
#define ERR_LOGIN_FAILED        (-33 & 0xFF0000FF)
#define ERR_NOT_SUPP            (-34 & 0xFF0000FF)

#define EOF_STATE               (10  & 0xFF0000FF) /* control connection is open, idle state */
#define INITIAL_STATE           (11  & 0xFF0000FF) /* all connections are closed */
#define CONNECTING_STATE        (12  & 0xFF0000FF) /* we are connecting the control socket */
#define HTTP_PROXY_CONNECTED    (13  & 0xFF0000FF) /* connected to http proxy, but have no reply yet */
#define CONNECTED_STATE         (14  & 0xFF0000FF) /* just after connect */
#define WAITING_STATE           (15  & 0xFF0000FF) /* we're waiting for a response with data */
#define ACCEPTING_STATE         (16  & 0xFF0000FF) /* we're waiting for an incoming data connection */
#define DATA_OPEN_STATE         (17  & 0xFF0000FF) /* data connection is open, for read or write */
#define CWD_CWD_WAITING_STATE   (18  & 0xFF0000FF) /* waiting until 'CWD $cwd' finishes */
#define USER_RESP_WAITING_STATE (19  & 0xFF0000FF) /* waiting until 'USER $user' finishes */
#define DATASOCKET_CONNECTING_STATE (20 & 0xFF0000FF) /* waiting for data_sock to connect */
#define WAITING_150_STATE       (21  & 0xFF0000FF) /* waiting for 150 message */
#define WAITING_CCC_SHUTDOWN    (22  & 0xFF0000FF) /* waiting for the server to shutdown SSL connection */

#define ERR_MASK                (      0xFF0000FF)

/* NOTI CODE */
#define NOTIFY_COMMAND_FTPGET   (      0x00000100)

#define NOTIFY_COMMAND_LFTPGET  (      0x00000200)
#define NOTIFY_COMMAND_LFTPPUT  (      0x00000400)

#define NOTIFY_COMMAND_ZIP      (      0x00000800)
#define NOTIFY_COMMAND_UNZIP    (      0x00001000)

#define NOTIFY_COMMAND_IP       (      0x00002000)
#define NOTIFY_COMMAND_GW       (      0x00004000)
#define NOTIFY_COMMAND_LINK     (      0x00008000)

#define NOTIFY_COMMAND_MASK     (      0x0000FF00)


/* Foreground Colours */
#define VT_BLACK             "\x1b[30m"
#define VT_RED               "\x1b[31m"
#define VT_GREEN             "\x1b[32m"
#define VT_YELLOW            "\x1b[33m"
#define VT_BLUE              "\x1b[34m"
#define VT_MAGENTA           "\x1b[35m"
#define VT_CYAN              "\x1b[36m"
#define VT_WHITE             "\x1b[37m"

#define VT_END               "\x1b[0m"

/* MAX */
#define MAX_IP_SIZE          4
#define MAX_MAC_SIZE         20
#define MAX_PACKET_SIZE      ( 8 * 1024 )
#define MAX_PATH_SIZE        256
#define MAX_DN_SIZE          1024

#define PATH_NAME_SIZE_MAX	256
#define FILE_NAME_SIZE_MAX	256

/* Thread on/off value */
#define THREAD_ALIVE_OFF     0
#define THREAD_ALIVE_ON      1

#define THREAD_KILL_OFF      0
#define THREAD_KILL_ON       1

/* Packet Buffer MAX */
#define BUFFER_MAX           ( 1024 * 8 )

/* Support UDP Port Total Count */
#define FW_UDP_PORT_MAX      4

/* SKT Tpype APP File Name */
#define SKT_UBOOT_FILE       "TLAOM00.UBT"
#define SKT_KERNEL_FILE      "TLAOM00.KER"
#define SKT_RFS_FILE         "TLAOM00.RFS"
#define SKT_APP_FILE         "TLAOM??.APP"

/* APP File Name */
#define BOOTSTRAP_FILE       "bootstrap_" PRJ_NAME ".bin"
#define UBOOT_FILE           "u-boot_" PRJ_NAME ".bin"
#define KERNEL_FILE          "uImage_" PRJ_NAME
#define RFS_FILE             "rootfs_" PRJ_NAME ".jffs2"
#define APP_FILE             "appfs_"  PRJ_NAME ".jffs2"
#define APP_NAME_FILE        "arbiter"
#define FIRMWARE_FILE        "firmware.zip"
#define UBOOT_FIRMWARE_FILE  "uboot_app.zip"
#define RCU_FIRMWARE_FILE    "rcu_firmware.zip"
#define CRC_FILE       	     "crc.txt"

/* APP File Path */
#define APP_PARTITION_PATH_M "/mnt/appm"
#define APP_PARTITION_PATH_S "/mnt/apps"
#define APP_FULL_PATH_M      APP_PARTITION_PATH_M "/" APP_NAME_FILE
#define APP_FULL_PATH_S      APP_PARTITION_PATH_S "/" APP_NAME_FILE

/* Configuration File Path */
#define CONF_FILE_PATH_M     "/mnt/configm"
#define CONF_FILE_PATH_S     "/mnt/configs"
#define CONF_DELIMITER       "="

/* USER Root Path */
#define USER_ROOT_PATH       "/mnt/user"

/* Download Path Root */
#define DOWNLOAD_PATH        USER_ROOT_PATH "/download"

/* Dump Path */
#define KERNEL_DUMP_FILE      USER_ROOT_PATH

/* SYSTEM FILE PATH */
#define SYSTEM_PATH          USER_ROOT_PATH "/system"
#define PVS_PATH             SYSTEM_PATH "/pvs"
#define CMS_PATH             SYSTEM_PATH "/cms"
#define BAK_PATH             SYSTEM_PATH "/bak"
#define LOG_PATH             SYSTEM_PATH "/log"
#define DLOG_PATH            SYSTEM_PATH "/dlog"

/* SYSTEM FILE NAME */
#define PVS_FILE_NAME        "pvs.dat"
#define CMS_FILE_NAME        "cms_%02x%02x%02x.dat"
#define BAK_FILE_NAME        "bak_%02x%02x%02x.dat"
#define SYSINFO_FILE_NAME    "podsysinfo.csv"
#define EVLOG_FILE_NAME      "log_event.csv"
#define USRLOG_FILE_NAME     "log_user.csv"
#define SNMPLOG_FILE_NAME    "log_snmp.csv"

/* Download Path for WRCS */
#define DOWNLOAD_UNZIP_PATH  USER_ROOT_PATH "/unzip"

/* Download Path for WRCS GUI */
#define DOWNLOAD_UBOOT_UNZIP_PATH USER_ROOT_PATH "/ubootunzip"

/* Download Path for WRCS GUI */
#define DOWNLOAD_RCUZIP_UNZIP_PATH USER_ROOT_PATH "/rcuzipunzip"

/* FTP Root Path for FTP Service */
#define FTP_ROOT_PATH        USER_ROOT_PATH "/ftproot"

/* FTP ZIP File Path for FTP Service */
#define FTP_ZIP_PATH         FTP_ROOT_PATH "/zip"
#define FTP_ZIP_OLD_PATH     FTP_ROOT_PATH "/zip_old"

/* FTP Firmware Path for FTP Service */
#define FTP_FIRMWARE_PATH    FTP_ROOT_PATH "/fw"

/* Remote Firmware ZIP File Path for FTP client */
#define REMOTE_ZIP_PATH      "/zip"

/* Remote Firmware File Path for FTP client */
#define REMOTE_FIRMWARE_PATH "/fw"

#define UPDATE_FIRMWARE_PATH "ftproot/fw"

/* For Compressed File */
#define COMPRESSED_FILE_PATH	"/01_IRO"

/* Log Path for Alarm Logging */
//[m] lew 2016-08-03
#define LOG_PATH_NONE_VOLATILE	FTP_ROOT_PATH "/log"
//#define LOG_PATH_NONE_VOLATILE	LOG_PATH
//[e]
#define LOG_PATH_NV_ALRM		LOG_PATH_NONE_VOLATILE "/alarm"
#define LOG_PATH_ALRMHIS		LOG_PATH_NONE_VOLATILE "/alarmhis"
#define LOG_PATH_NV_RST_EVENT	LOG_PATH_NONE_VOLATILE "/evrst"
#define LOG_PATH_NV_CMD_EVENT	LOG_PATH_NONE_VOLATILE "/evcmd"
#define LOG_PATH_VOLATILE		"/var/log"
/* Use LOG_PATH_VOLATILE instead of this. */
#define LOG_PATH_TMP			"/tmp/log"

/* UBoot */
#define BOOT_STRAP_ADDRESS   	0x00000000
#define BOOT_STRAP_ERASE_BLOCK  1


#define UBOOT_ADDRESS_M      0x00020000
#define UBOOT_ADDRESS_S      0x000A0000
#define UBOOT_ERASE_BLOCK    2 /* ( min:2, max:11 ) */

/* MTD */
#define MTD_BLOCK_ROOTFS_M   "/dev/mtdblock3"
#define MTD_BLOCK_ROOTFS_S   "/dev/mtdblock4"
#define MTD_BLOCK_APP_M      "/dev/mtdblock5"
#define MTD_BLOCK_APP_S      "/dev/mtdblock6"
#define MTD_BLOCK_CONFIG_M   "/dev/mtdblock7"
#define MTD_BLOCK_CONFIG_S   "/dev/mtdblock8"
#define MTD_BLOCK_DOWNLOAD   "/dev/mtdblock9"

#define MTD_UBOOT            "/dev/mtd0"
#define MTD_KERNEL_M         "/dev/mtd1"
#define MTD_KERNEL_S         "/dev/mtd2"
#define MTD_RFS_M            "/dev/mtd3"
#define MTD_RFS_S            "/dev/mtd4"
#define MTD_APP_M            "/dev/mtd5"
#define MTD_APP_S            "/dev/mtd6"
#define MTD_CONFIG_M         "/dev/mtd7"
#define MTD_CONFIG_S         "/dev/mtd8"
#define MTD_DOWNLOAD         "/dev/mtd9"

#define MOUNT_ROOTFS_TEMP    "/mnt/rootfs" /* Rootfs Temparay Mount Path */
#define MOUNT_APP_M          APP_PARTITION_PATH_M
#define MOUNT_APP_S          APP_PARTITION_PATH_S
#define MOUNT_CONFIG_M       CONF_FILE_PATH_M
#define MOUNT_CONFIG_S       CONF_FILE_PATH_S
#define MOUNT_DOWNLOAD       DOWNLOAD_PATH

/* Save Indicator */
#define CONF_NONE 0
#define CONF_SAVE 1

/* CPU Application Firmware Path for WRCS */
#define DOWNLOAD_LOCAL_APP_PATH       FTP_FIRMWARE_PATH "/LOCAL_APP"

/* CPU Kernel Firmware Path for WRCS */
#define DOWNLOAD_LOCAL_KERNEL_PATH    FTP_FIRMWARE_PATH "/LOCAL_KERNEL"

/* CPU Rootfs Firmware Path for WRCS */
#define DOWNLOAD_LOCAL_ROOTFS_PATH    FTP_FIRMWARE_PATH "/LOCAL_ROOTFS"

/* Dump Size for checking Kernel and RootFS */
#define KERNEL_DUMP_SIZE_FOR_FULL_CHECK 1 /* 0 : 1Page, 1 : Full Size */
#define ROOTFS_DUMP_SIZE_FOR_FULL_CHECK 0 /* 0 : 1Page, 1 : Full Size */
#define DUMP_SLEEP_INTERVAL             0 /* Unit : us ( 1000 : 1ms )*/

/* -------------------------------------------------------------------------- */
/* Enumerator                                                                 */
typedef enum __SOURCE_TYPE
{
    SRC_UNKNOWN = -1,
    SRC_UDP     =  0,
    SRC_TCP     =  0,
    SRC_SERIAL  =  1
} SOURCE_TYPE;

typedef enum __RANGE_TYPE
{                         /* Priority, Network Address                    */
	RG_UNIQUE   = 0x0000, /* 2         fix.   fix.   fix.   fix : Unique  */
    RG_D_CLS    = 0x0001, /* 3         fix.   fix.   fix. 1~254 : Range D */
    RG_C_CLS    = 0x0002, /* 4         fix.   fix. 1~254. 1~254 : Range C */
    RG_B_CLS    = 0x0004, /* 5         fix. 1~254. 1~254. 1~254 : Range B */
/*  RG_A_CLS    Not Supported */
    RG_A_ONLY   = 0x0008, /* 6         fix.   255.   255.   255 : Only A  */
    RG_B_ONLY   = 0x0010, /* 7         255.   fix.   255.   255 : Only B  */
    RG_C_ONLY   = 0x0020, /* 8         255.   255.   fix.   255 : Only C  */
    RG_D_ONLY   = 0x0030, /* 10        255.   255.   255.   fix : Only D  */
    RG_PORT     = 0x0100, /* 0         Based Port                         */
    RG_D_CUSTOM = 0x1000, /* 1         Custom IP Range                    */
    RG_C_CUSTOM = 0x2000, /* 2         Custom IP Range                    */
    RG_NONE   = -1,

} RANGE_TYPE;

typedef enum __NOTIFY_TYPE
{
    NOTIFY_CONFIG   , /* Configuration File */
    NOTIFY_KEY      , /* Key Input          */
    NOTIFY_INTERRUPT, /* External Input     */
    NOTIFY_COMMAND  , /* FTP Get Status     */

} NOTIFY_TYPE;

typedef enum __COMMAND_TYPE
{
    COMMAND_UDP_RESET               , /* UDP Module Reset            */
    COMMAND_NET_CONF_SET            , /* Network IP/MAC Set          */
    COMMAND_NET_CONF_GET            , /* Network IP/MAC Get          */
    COMMAND_ADC_GET                 , /* ADC Get                     */
    COMMAND_FIRMWARE_UPDATE         , /* Firmwarm Update ( System )  */
    COMMAND_REBOOT_CONTROL          , /* GPIO Internal Reset ( CPU ) */
    COMMAND_REBOOT_ETC              , /* GPIO Internal Reset ( CPU ) */
    COMMAND_REBOOT_STATUS_SET       , /* Set Reboot Status           */
    COMMAND_REBOOT_STATUS_GET       , /* Get Reboot Status           */
    COMMAND_FORCE_CONF              , /* Force conf                  */
    COMMAND_UNZIP                   ,
    COMMAND_FTPGET                  ,
    COMMAND_USBNET_CONF_SET         , /* USB Network IP/MAC Set      */
    COMMAND_USBNET_CONF_GET         , /* USB Network IP/MAC Get      */
    COMMAND_LFTPGET                 ,
    COMMAND_LFTPPUT                 ,
    COMMAND_ZIP                     ,
    COMMAND_MAX

} COMMAND_TYPE;

/* Semaphore */
typedef enum __FRAMEWROK_SEMAPHORE
{
    FRAMEWORK_SMPR_NETCONF = 0,
    FRAMEWORK_SMPR_DEBUG   = 0,
    FRAMEWORK_SMPR_MAX

} FRAMEWROK_SEMAPHORE;

/* UDP Port */
typedef enum __UDP_PORT
{
    UDP_PORT_20000 = 0,
    UDP_PORT_20001    ,
    UDP_PORT_20002    ,
    UDP_PORT_20003    ,
    UDP_PORT_MAX
} UDP_PORT;

/* TCP Port */
typedef enum __TCP_PORT
{
    TCP_PORT_20010 = 0,
    TCP_PORT_MAX

} TCP_PORT;

/* NODE Packet Type */
typedef enum __NODE_PACKET_TYPE
{
	/* Serial */
    NP_SERIAL_GUI      = 0, /* 0  */
    NP_SERIAL_DTU         , /* 1  */

	/* Network : UDP, TCP */
    NP_NETWORK_START      , /* 2  */

    NP_QSHS_GUI           = NP_NETWORK_START,
    NP_QRO1_GUI           ,
    NP_QRO2_GUI           ,
    NP_BORADCAST          , /* 5  */

    NP_ADDON_QEMHS_RCU    ,
    NP_ADDON_QEMHS_DIGITAL, /* 7  */

    NP_ADDON_QMHS_RCU     ,
    NP_ADDON_QMHS_DIGITAL , /* 9  */

    NP_ADDON_QHUB1_RCU    ,
    NP_ADDON_QHUB1_DIGITAL,
    NP_ADDON_QHUB2_RCU    ,
    NP_ADDON_QHUB2_DIGITAL,
    NP_ADDON_QHUB3_RCU    ,
    NP_ADDON_QHUB3_DIGITAL, /* 15 */

    NP_QEMHS_RCU          ,
    NP_QEMHS_DIGITAL      , /* 17 */

    NP_QMHS_RCU           ,
    NP_QMHS_DIGITAL       , /* 19 */

    NP_QHUB1_RCU          ,
    NP_QHUB1_DIGITAL      ,
    NP_QHUB2_RCU          ,
    NP_QHUB2_DIGITAL      ,
    NP_QHUB3_RCU          ,
    NP_QHUB3_DIGITAL      , /* 25 */

    NP_QRO_RCU            ,
    NP_QRO_DIGITAL        , /* 27 */

    NP_ADDON_RCU          ,
    NP_ADDON_DIGITAL      , /* 29 */

    NP_IRO_DIGITAL_MIMO   , /* 30 */

    NP_AMP_SISO           ,
    NP_AMP_MIMO           , /* 32 */

    NP_PSU                , /* 33 */

    NP_NETWORK_END        = NP_PSU,

    NP_UDP_UNDEFINE       , /* 34 : UDP GUI, Unknown IP Address */

    NP_DEBUG              , /* 35 : UDP Debug Message */

    NP_TCP                , /* 36 : TCP */

    NP_MAX                , /* 37 */

    NP_NONE               , /* 38 */

} NODE_PACKET_TYPE;

/* Queue Index */
typedef enum __QUEUE_INDEX
{
    /* Serial Queue RX, TX */
	FW_SQ_START               = 0,									/* 0  */
	FW_SQR_GUI                = FW_SQ_START,                        /* 0  */
	FW_SQT_GUI                ,										/* 1  */
	FW_SQR_DTU                ,										/* 2  */
	FW_SQT_DTU                ,										/* 3  */
	FW_SQ_COUNT               = FW_SQT_DTU + 1,                     /* 4  */
	FW_SQ_END                 = FW_SQT_DTU,                         /* 3  */

    /* UDP Queue RX */
	FW_UQ_START               = FW_SQ_END + 1,						/* 4  */
	FW_UQR_START              = FW_UQ_START,                        /* 4  */

	FW_UQR_QSHS_GUI           = FW_UQR_START,						/* 4  */
	FW_UQR_QRO1_GUI           ,                                     /* 5  */
	FW_UQR_QRO2_GUI           ,                                     /* 6  */

	FW_UQR_ADDON_QEMHS_RCU    ,                                     /* 7  */
	FW_UQR_ADDON_QEMHS_DIGITAL,                                     /* 8  */

	FW_UQR_ADDON_QMHS_RCU     ,                                     /* 9  */
	FW_UQR_ADDON_QMHS_DIGITAL ,                                     /* 10 */

	FW_UQR_ADDON_QHUB1_RCU    ,                                     /* 11 */
	FW_UQR_ADDON_QHUB1_DIGITAL,                                     /* 12 */
	FW_UQR_ADDON_QHUB2_RCU    ,                                     /* 13 */
	FW_UQR_ADDON_QHUB2_DIGITAL,                                     /* 14 */
	FW_UQR_ADDON_QHUB3_RCU    ,                                     /* 15 */
	FW_UQR_ADDON_QHUB3_DIGITAL,                                     /* 16 */

	FW_UQR_QEMHS_RCU          ,                                     /* 17 */
	FW_UQR_QEMHS_DIGITAL      ,                                     /* 18 */

	FW_UQR_QMHS_RCU           ,                                     /* 19 */
	FW_UQR_QMHS_DIGITAL       ,                                     /* 20 */

	FW_UQR_QHUB1_RCU          ,                                     /* 21 */
	FW_UQR_QHUB1_DIGITAL      ,                                     /* 22 */
	FW_UQR_QHUB2_RCU          ,                                     /* 23 */
	FW_UQR_QHUB2_DIGITAL      ,                                     /* 24 */
	FW_UQR_QHUB3_RCU          ,                                     /* 25 */
	FW_UQR_QHUB3_DIGITAL      ,                                     /* 26 */

	FW_UQR_QRO_RCU            ,                                     /* 27 */
	FW_UQR_QRO_DIGITAL        ,                                     /* 28 */

	FW_UQR_ADDON_RCU          ,                                     /* 29 */
	FW_UQR_ADDON_DIGITAL      ,                                     /* 30 */

	FW_UQR_IRO_DIGITAL_MIMO   ,                                     /* 31 */

	FW_UQR_AMP_SISO           ,                                     /* 32 */
	FW_UQR_AMP_MIMO           ,                                     /* 33 */

	FW_UQR_PSU                ,                                     /* 34 */

	FW_UQR_UNKNOWN            ,                                     /* 35 */

	FW_UQR_COUNT              = FW_UQR_UNKNOWN - FW_UQR_START + 1,  /* 32 */
	FW_UQR_END                = FW_UQR_UNKNOWN,                     /* 35 */

    /* UDP Queue TX */
	FW_UQT_START              = FW_UQR_END + 1,                     /* 36 */

	FW_UQT_00                 = FW_UQT_START,                       /* 36 */
	FW_UQT_01                 ,                                     /* 37 */
	FW_UQT_02                 ,                                     /* 38 */
	FW_UQT_03                 ,                                     /* 39 */

	FW_UQT_COUNT              = FW_UQT_03 - FW_UQT_START + 1,       /* 4  */
	FW_UQT_END                = FW_UQT_03,                         	/* 39 */

	FW_UQ_COUNT               = FW_UQR_COUNT + FW_UQT_COUNT,        /* 36 */

    /* UDP Queue TX Debug */
	FW_UQT_DEBUG              = FW_UQT_END + 1,                     /* 40 */

	FW_UQ_END                 = FW_UQT_DEBUG,                       /* 40 */

	FW_TQ_START               = FW_UQT_DEBUG + 1,                   /* 40 */
	FW_TQR                    = FW_TQ_START,                        /* 41 */
	FW_TQT                    ,                                     /* 42 */
	FW_TQ_END                 = FW_TQT,                             /* 42 */
	FW_TQ_COUNT               = FW_TQ_END - FW_TQ_START + 1,        /* 2  */

	FW_Q_MAX_COUNT            = FW_TQ_END + 1,						/* 43 */

    FW_NOT_USED               = -1 /* End Indicator */

} QUEUE_INDEX;

/* Configuration File Type */
typedef enum __CONF_TYPE
{
	CONF_NO_TYPE       = 0x00000000,

    CONF_NETCONF       = 0x00000001,
    CONF_DEBUG         = 0x00000002,

    CONF_MAX           = 2        ,

} CONF_TYPE;

/* Module Type */
typedef enum __MODULE_TYPE
{
    MODULE_NETCONF = 0,
    MODULE_DEBUG      ,
    MODULE_MAX

} MODULE_TYPE;

/* File Type : System Update File */
typedef enum __FILE_TYPE
{
    FILE_UBOOT           = 0x00000000,
    FILE_KERNEL          = 0x00000001,
    FILE_RFS             = 0x00000002,
    FILE_APP             = 0x00000003,
    FILE_UBOOT_APP_ZIP   = 0x00000004,
    FILE_RCU_ZIP         = 0x00000005,
    FILE_BOOTSTRAP       = 0x00000006,
    FILE_UPDATE_TYPE_MAX             ,
    FILE_ZIP             = 0x00000100,

} FILE_TYPE;

/* System Reboot Status */
typedef enum __REBOOT_STATUS
{
    REBOOT_CONTROL    = 1,
    REBOOT_DOWNLOAD   = 2,
    REBOOT_POWER_FAIL = 3,
    REBOOT_ETC        = 4,
    REBOOT_PSU_RESET  = 6,

} REBOOT_STATE;

/* IPTable Protocol Type */
typedef enum __IPTABLE_PROTOCOL_TYPE
{
    P_TCP     = 0,
    P_UDP     = 1,
    P_TCPnUDP = 2,

} IPTABLE_PROTOCOL_TYPE;

/* -------------------------------------------------------------------------- */
/* System Tables & Structures                                                 */
/* -------------------------------------------------------------------------- */

/* Node mapping Table */
typedef struct __NodeMappingTable
{
    NODE_PACKET_TYPE np_type;

    union
    {
        char   ip[4];
        INT32U addr ;
    };

    INT8U a_min_rg;
    INT8U a_max_rg;

    INT8U b_min_rg;
    INT8U b_max_rg;

	union
    {
        INT8U c_min_rg;
        INT8S c_idx;
    };
    INT8U c_max_rg;

    union
    {
        INT8U d_min_rg;
        INT8S d_idx;
    };

    INT8U d_max_rg;

	int range_type;
	int range_index; /* 0 - 255 */

    QUEUE_INDEX queue_rx;
    QUEUE_INDEX queue_tx;

} __attribute__((packed)) ST_NodeMappingTable;

/* Queue Limit Table */
typedef struct __Queue_Limit
{
    QUEUE_INDEX queue;
    int         limit;

} __attribute__((packed))ST_Queue_Limit;

/* Network Buffer */
typedef struct __Packet_Buffer
{
    SOURCE_TYPE source_type         ;
    INT08S      buf[MAX_PACKET_SIZE];
    int         length              ;

    int         fd                  ; /* For TCP : File Discriptor */

} __attribute__((packed))ST_Packet_Buffer;

/* Network Packet */
typedef struct __Node_Packet
{
    ST_NodeMappingTable   node  ;
    ST_Packet_Buffer    * packet;

} __attribute__((packed)) ST_Node_Packet;

/* Type Definitions */
typedef int    ( * Notify_func   )( void *           );
typedef void * ( * Command_func  )( void *           );

/* Function Structure : Notify */
typedef struct __NOTIFY_FUNC
{
    int         notify_type;
    Notify_func func_notify;

} __attribute__((packed)) ST_NOTIFY_FUNC;

/* Function Structure : Command */
typedef struct __COMMAND_FUNC
{
    int          command_type;
    Command_func func_command;

} __attribute__((packed)) ST_COMMAND_FUNC;

/* Function Table */
typedef struct __Function_Table
{
    int                 notify_count;
    ST_NOTIFY_FUNC   ** p_notify    ;

} __attribute__((packed)) ST_Function_Table;

/* Command Table */
typedef struct __Command_Table
{
    int                command_count;
    ST_COMMAND_FUNC ** p_command    ;

} __attribute__((packed)) ST_Command_Table;

/* NODE Mapping Table */
typedef struct __NotifyMappingTable
{
    int source_notify;
    int module_type  ;

} __attribute__((packed)) ST_NotifyMappingTable;

/* Network Information Configuration File */
typedef struct __Conf_Network
{
    int  system_identity;
    char system_ip     [ MAX_IP_SIZE  ];
    char system_gateway[ MAX_IP_SIZE  ];
    char system_netmask[ MAX_IP_SIZE  ];
    char system_mac    [ MAX_MAC_SIZE ];

}__attribute__ ((packed)) ST_CONF_Network;

/* IP-MAC */
typedef struct __IP_N_MAC
{
    INT08U pIP [4];
    INT08U pMAC[6];

} __attribute__((packed)) ST_IP_N_MAC;

/* Semaphore */
typedef struct __SemaphoreTable
{
    int     index;
    sem_t * sem  ;

} __attribute__((packed)) ST_SemaphoreTable;

/* UDP/TCP IP Range */
typedef struct __IP_Range
{
    int index;

    int node_start;
    int node_end  ;

    int index_port; /* UDP/TCP Port Index */

} __attribute__((packed)) ST_IP_Range;

/* UDP/TCP Port Range */
typedef struct __PORT_Range
{
    int index_port; /* UDP/TCP Port Index */

    QUEUE_INDEX queue_index;

} __attribute__((packed)) ST_Port_Range;

/* Serial Port Range */
typedef struct __Serial_PORT_Range
{
    int port;
    NODE_PACKET_TYPE packet_type;

} __attribute__((packed)) ST_Serial_Port_Range;

/* Remote Update Information Command Parameter */
typedef struct __APP_Update
{
    int    is_reboot;
    char   file_name[FILE_UPDATE_TYPE_MAX][PATH_NAME_SIZE_MAX];
    int    update_success[FILE_UPDATE_TYPE_MAX];

} __attribute__((packed)) ST_APP_Update;

/* Terminal IO Mode */
typedef struct termios ST_Terminal_IO_Mode;

/* Notify Information */
typedef struct __NOTIFY_Info
{
	int           status             ; /* Common Attribute */

	unsigned long total_size         ; /* for ftpget, lftp */
	unsigned long received_size      ; /* for ftpget, lftp */
	unsigned long received_total_size; /* for ftpget, lftp */
	unsigned char percentage         ; /* for ftpget, lftp */

	unsigned int  ipaddr             ; /* Network Monitor  */
	unsigned int  netmask            ; /* Network Monitor  */
	char          ifname[32]         ; /* Network Monitor  */
} ST_Notify_Info;

/* FTP Command Parameter */
typedef struct __FTPGet_Info
{
	char ipaddress  [MAX_PATH_SIZE];
	char local_path [MAX_PATH_SIZE];
	char local_file [MAX_PATH_SIZE];
	char remote_path[MAX_PATH_SIZE];
	char remote_file[MAX_PATH_SIZE];
	int  dst_agent                 ;

} ST_FTPGet_Info;

/* LFTP Command Parameter */
typedef struct __LFTP_Info
{
    int            status                         ;
    char           user_name  [FILE_NAME_SIZE_MAX];
    char           password   [FILE_NAME_SIZE_MAX];
    char           ipaddress  [16]                ;
    unsigned short target_port                    ;
    char           remote_dir [MAX_PATH_SIZE]     ;
    char           remote_file[MAX_PATH_SIZE/2]   ;
    char           local_dir  [MAX_PATH_SIZE]     ;
    char           local_file [MAX_PATH_SIZE/2]   ;
	int            dst_agent;
} ST_LFTP_Info;

typedef struct __zip_Info
{
	char dst_path[MAX_PATH_SIZE];
	char src_path[MAX_PATH_SIZE];
	char src_file[MAX_PATH_SIZE];
    int  dst_agent;
} ST_zip_Info;

typedef struct __THREAD_PRAM
{
	int thread_index;
	int queue_index ;
	int port_index  ;

} ST_Thread_Param;

typedef struct __Str_Dev_Info{
    int    index   ;
    char * name    ;
    union
    {
	    int rx_port; /* For UDP */
        int port   ; /* For TCP */
    };
    int    tx_port ; /* For UDP */
	int    bcast   ;
	int    baudrate; /* for Serial */
} ST_Dev_Info;

#define PORT_FWD_TBL_STS		0x00
#define PORT_FWD_TBL_ADD		0x01
#define PORT_FWD_TBL_DEL		0x02
#define PORT_FWD_TBL_MOD		0x03

typedef struct __Str_PortFwd_Info{
	unsigned char  status		:4;
	unsigned char  index		:4;
    char           name[16];
	unsigned char inet_port[2];
	unsigned char  local_addr[4];
	unsigned char local_port[2];
	unsigned char  protocol;
} __attribute__ ((packed)) ST_PortFwd_Info;

/* -------------------------------------------------------------------------- */
/* Macro                                                                      */
/* -------------------------------------------------------------------------- */
/* Macro : Command */
#define Support_Command \
    static ST_COMMAND_FUNC * s_command_list = NULL; \
    static Command_func      s_command_func = NULL;

#define Setup_Command( list ) \
    s_command_list = list;

#define CommandCall( Command_Type, Data ) \
    s_command_func = s_command_list[Command_Type].func_command; \
    s_command_func( (void*)Data );

/* -------------------------------------------------------------------------- */
/* Structure Get Set Definition and Implementation                            */
/* -------------------------------------------------------------------------- */
/* Header File                                                                */
/* -------------------------------------------------------------------------- */

/* Save */
#define HIMPL_FUNC( st_type, type, prefix, property )        \
type get_##prefix##_##property( st_type * obj );             \
                                                             \
int set_##prefix##_##property( st_type * obj, type val );

#define HIMPL_FUNC_IA( st_type, type, prefix, property )                      \
type get_##prefix##_##property##_i( st_type * obj, int index );               \
                                                                              \
int set_##prefix##_##property##_i( st_type * obj, type val, int index );      \
                                                                              \
int get_##prefix##_##property##_a( st_type * obj, type * arr );               \
                                                                              \
int set_##prefix##_##property##_a( st_type * obj, type * arr );

/* Non-Save */
#define HIMPL_SAVE_FUNC( st_type, type, prefix, property )   \
type get_##prefix##_##property( st_type * obj );             \
                                                             \
int set_##prefix##_##property( st_type * obj, type val );    \
                                                             \
type get_v_##prefix##_##property( void * v_obj );            \
                                                             \
int set_v_##prefix##_##property( void * v_obj, void * v_val );

#define HIMPL_SAVE_FUNC_IA( st_type, type, prefix, property )                 \
type get_##prefix##_##property##_i( st_type * obj, int index );               \
                                                                              \
int set_##prefix##_##property##_i( st_type * obj, type val, int index );      \
                                                                              \
int get_##prefix##_##property##_a( st_type * obj, type * arr );               \
                                                                              \
int set_##prefix##_##property##_a( st_type * obj, type * arr );               \
                                                                              \
type get_v_##prefix##_##property##_i( void * v_obj, int index );              \
                                                                              \
int set_v_##prefix##_##property##_i( void * v_obj, void * v_val, int index ); \
                                                                              \
int get_v_##prefix##_##property##_a( void * v_obj, void * v_arr );            \
                                                                              \
int set_v_##prefix##_##property##_a( void * v_obj, void * v_arr );

/* -------------------------------------------------------------------------- */
/* Source File                                                                */
/* -------------------------------------------------------------------------- */
/* 1. Normal Base */
#define CONF_ITEM( key, init_value, type, count, prefix, property )      \
	{ SESSION_NAME, { key, init_value }, type, count, (void *)           \
	set_v_##prefix##_##property , (void *) get_v_##prefix##_##property }

#define CONF_ITEM_IA( key, init_value, type, count, prefix, property )      \
	{ SESSION_NAME, { key, init_value }, type, count, (void *)           \
	set_v_##prefix##_##property##_a , (void *) get_v_##prefix##_##property##_a }

/* Non-Save */
#define IMPL_FUNC( type, prefix, property, size )             \
type get_##prefix##_##property( ST_TYPE * obj )               \
{                                                             \
    type val = 0;                                             \
    val = obj->property;                                      \
    return val ;                                              \
}                                                             \
int set_##prefix##_##property( ST_TYPE * obj, type val )      \
{                                                             \
    if ( val != obj->property )                               \
    {                                                         \
        obj->property = val;                                  \
    }                                                         \
    return ERR_SUCCESS;                                       \
}                                                             \

/* Save */
#define IMPL_SAVE_FUNC( save, type, prefix, property, size )  \
type get_##prefix##_##property( ST_TYPE * obj )               \
{                                                             \
    type val = 0;                                             \
    lock_sem( sem_key[SEM_INDEX].sem );                       \
    val = obj->property;                                      \
    unlock_sem( sem_key[SEM_INDEX].sem );                     \
    return val ;                                              \
}                                                             \
int set_##prefix##_##property( ST_TYPE * obj, type val )      \
{                                                             \
    lock_sem( sem_key[SEM_INDEX].sem );                       \
    if ( val != obj->property )                               \
    {                                                         \
        obj->property = val;                                  \
        if ( save ) config_save( LOCAL_CONF_TYPE );           \
    }                                                         \
    unlock_sem( sem_key[SEM_INDEX].sem );                     \
    return ERR_SUCCESS;                                       \
}                                                             \
type get_v_##prefix##_##property( void * v_obj )              \
{                                                             \
    ST_TYPE * obj = (ST_TYPE *)v_obj;                         \
    type val = 0;                                             \
    lock_sem( sem_key[SEM_INDEX].sem );                       \
    val = obj->property;                                      \
    unlock_sem( sem_key[SEM_INDEX].sem );                     \
    return val ;                                              \
}                                                             \
int set_v_##prefix##_##property( void * v_obj, void * v_val ) \
{                                                             \
    ST_TYPE * obj = (ST_TYPE *)v_obj;                         \
    type * val = (type*)v_val;                                \
    lock_sem( sem_key[SEM_INDEX].sem );                       \
    if ( *val != obj->property )                              \
    {                                                         \
        obj->property = *val;                                 \
    }                                                         \
    unlock_sem( sem_key[SEM_INDEX].sem );                     \
    return ERR_SUCCESS;                                       \
}


/* 2. index or array base */
/* Non-Save */
#define IMPL_FUNC_IA( type, prefix, property, size )                         \
type get_##prefix##_##property##_i( ST_TYPE * obj, int index )               \
{                                                                            \
    type val = 0;                                                            \
    if ( size < index )                                                      \
    {                                                                        \
        printf( "[%s] index error.", __FUNCTION__ );                         \
        return 0;                                                            \
    }                                                                        \
    val = obj->property[index];                                              \
    return val ;                                                             \
}                                                                            \
int set_##prefix##_##property##_i( ST_TYPE * obj, type val, int index )      \
{                                                                            \
    if ( val != obj->property[index] )                                       \
    {                                                                        \
        obj->property[index] = val;                                          \
    }                                                                        \
    return ERR_SUCCESS;                                                      \
}                                                                            \
int get_##prefix##_##property##_a( ST_TYPE * obj, type * arr )               \
{                                                                            \
    if ( NULL == arr ) return ERR_FAIL;                                      \
    memcpy( arr, obj->property, size * sizeof(type) );                       \
    return ERR_SUCCESS;                                                      \
}                                                                            \
int set_##prefix##_##property##_a( ST_TYPE * obj, type * arr )               \
{                                                                            \
    if ( NULL == arr ) return ERR_FAIL;                                      \
    if ( 0 != memcmp( obj->property, arr, size * sizeof(type) ) )            \
    {                                                                        \
        memcpy( obj->property, arr, size * sizeof(type) );                   \
    }                                                                        \
    return ERR_SUCCESS;                                                      \
}                                                                            \

/* Save */
#define IMPL_SAVE_FUNC_IA( save, type, prefix, property, size )              \
type get_##prefix##_##property##_i( ST_TYPE * obj, int index )               \
{                                                                            \
    type val = 0;                                                            \
    if ( size < index )                                                      \
    {                                                                        \
        printf( "[%s] index error.", __FUNCTION__ );                         \
        return 0;                                                            \
    }                                                                        \
    lock_sem( sem_key[SEM_INDEX].sem );                                      \
    val = obj->property[index];                                              \
    unlock_sem( sem_key[SEM_INDEX].sem );                                    \
    return val ;                                                             \
}                                                                            \
int set_##prefix##_##property##_i( ST_TYPE * obj, type val, int index )      \
{                                                                            \
    lock_sem( sem_key[SEM_INDEX].sem );                                      \
    if ( val != obj->property[index] )                                       \
    {                                                                        \
        obj->property[index] = val;                                          \
        if ( save ) config_save( LOCAL_CONF_TYPE );                          \
    }                                                                        \
    unlock_sem( sem_key[SEM_INDEX].sem );                                    \
    return ERR_SUCCESS;                                                      \
}                                                                            \
int get_##prefix##_##property##_a( ST_TYPE * obj, type * arr )               \
{                                                                            \
    if ( NULL == arr ) return ERR_FAIL;                                      \
    lock_sem( sem_key[SEM_INDEX].sem );                                      \
    memcpy( arr, obj->property, size * sizeof(type) );                       \
    unlock_sem( sem_key[SEM_INDEX].sem );                                    \
    return ERR_SUCCESS;                                                      \
}                                                                            \
int set_##prefix##_##property##_a( ST_TYPE * obj, type * arr )               \
{                                                                            \
    if ( NULL == arr ) return ERR_FAIL;                                      \
    lock_sem( sem_key[SEM_INDEX].sem );                                      \
    if ( 0 != memcmp( obj->property, arr, size * sizeof(type) ) )            \
    {                                                                        \
        memcpy( obj->property, arr, size * sizeof(type) );                   \
        if ( save ) config_save( LOCAL_CONF_TYPE );                          \
    }                                                                        \
    unlock_sem( sem_key[SEM_INDEX].sem );                                    \
    return ERR_SUCCESS;                                                      \
}                                                                            \
type get_v_##prefix##_##property##_i( void * v_obj, int index )              \
{                                                                            \
    ST_TYPE * obj = (ST_TYPE *)v_obj;                                        \
    type val = 0;                                                            \
    if ( size < index )                                                      \
    {                                                                        \
        printf( "[%s] index error.", __FUNCTION__ );                         \
        return 0;                                                            \
    }                                                                        \
    lock_sem( sem_key[SEM_INDEX].sem );                                      \
    val = obj->property[index];                                              \
    unlock_sem( sem_key[SEM_INDEX].sem );                                    \
    return val ;                                                             \
}                                                                            \
int set_v_##prefix##_##property##_i( void * v_obj, void * v_val, int index ) \
{                                                                            \
    ST_TYPE * obj = (ST_TYPE *)v_obj;                                        \
    type * val = (type*)v_val;                                               \
    lock_sem( sem_key[SEM_INDEX].sem );                                      \
    if ( *val != obj->property[index] )                                      \
    {                                                                        \
        obj->property[index] = *val;                                         \
    }                                                                        \
    unlock_sem( sem_key[SEM_INDEX].sem );                                    \
    return ERR_SUCCESS;                                                      \
}                                                                            \
int get_v_##prefix##_##property##_a( void * v_obj, void * v_arr )            \
{                                                                            \
    ST_TYPE * obj = (ST_TYPE *)v_obj;                                        \
    type * arr = (type *)v_arr;                                              \
    if ( NULL == arr ) return ERR_FAIL;                                      \
    lock_sem( sem_key[SEM_INDEX].sem );                                      \
    memcpy( arr, obj->property, size * sizeof(type) );                       \
    unlock_sem( sem_key[SEM_INDEX].sem );                                    \
    return ERR_SUCCESS;                                                      \
}                                                                            \
int set_v_##prefix##_##property##_a( void * v_obj, void * v_arr )            \
{                                                                            \
    ST_TYPE * obj = (ST_TYPE *)v_obj;                                        \
    type * arr = (type *)v_arr;                                              \
    if ( NULL == arr ) return ERR_FAIL;                                      \
    lock_sem( sem_key[SEM_INDEX].sem );                                      \
    if ( 0 != memcmp( obj->property, arr, size * sizeof(type) ) )            \
    {                                                                        \
        memcpy( obj->property, arr, size * sizeof(type) );                   \
    }                                                                        \
    unlock_sem( sem_key[SEM_INDEX].sem );                                    \
    return ERR_SUCCESS;                                                      \
}

/* -------------------------------------------------------------------------- */
/* Convenient Definitions                                                     */
/* -------------------------------------------------------------------------- */
#define IMPL_MEMBER_ALLOC_P( obj, prefix, member ) \
{                                                  \
    obj->set_##member = set_##prefix##_##member ;  \
    obj->get_##member = get_##prefix##_##member ;  \
}

#define IMPL_MEMBER_ALLOC_A( obj, prefix, member ) \
{                                                        \
    obj->set_##member     = set_##prefix##_##member##_i; \
    obj->get_##member     = get_##prefix##_##member##_i; \
    obj->set_##member##_a = set_##prefix##_##member##_a; \
    obj->get_##member##_a = get_##prefix##_##member##_a; \
}

/* -------------------------------------------------------------------------- */
/* Config Call Functions                                                      */
/* -------------------------------------------------------------------------- */
typedef INT08U (*get_v_INT08U   )( void * );
typedef INT08S (*get_v_INT08S   )( void * );
typedef int    (*set_v_INT08U   )( void *, void * );
typedef int    (*set_v_INT08S   )( void *, void * );
typedef INT16U (*get_v_INT16U   )( void * );
typedef INT16S (*get_v_INT16S   )( void * );
typedef int    (*set_v_INT16U   )( void *, void * );
typedef int    (*set_v_INT16S   )( void *, void * );
typedef INT32U (*get_v_INT32U   )( void * );
typedef INT32S (*get_v_INT32S   )( void * );
typedef int    (*set_v_INT32U   )( void *, void * );
typedef int    (*set_v_INT32S   )( void *, void * );
typedef int    (*get_v_INT08U_a )( void *, void * );
typedef int    (*get_v_INT08S_a )( void *, void * );
typedef int    (*get_v_INT16U_a )( void *, void * );
typedef int    (*get_v_INT16S_a )( void *, void * );
typedef int    (*get_v_INT32U_a )( void *, void * );
typedef int    (*get_v_INT32S_a )( void *, void * );
typedef int    (*set_v_INT08U_a )( void *, void * );
typedef int    (*set_v_INT08S_a )( void *, void * );
typedef int    (*set_v_INT16U_a )( void *, void * );
typedef int    (*set_v_INT16S_a )( void *, void * );
typedef int    (*set_v_INT32U_a )( void *, void * );
typedef int    (*set_v_INT32S_a )( void *, void * );
typedef int    (*get_int_func   )( void * );
typedef int    (*set_int_func   )( void *, int    );
typedef int    (*get_char_a_func)( void *, char * );
typedef int    (*set_char_a_func)( void *, char * );


#endif /* _FRAMEWORK_DEFINE_H_ */
