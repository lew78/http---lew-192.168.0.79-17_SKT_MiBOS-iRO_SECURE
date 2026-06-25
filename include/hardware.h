#ifndef _HARDWARE_H_
#define _HARDWARE_H_

#include "linux/ioctl.h"

/* =============================================================================
 * Define
 */
/* Normal Definition */
#define IO_IN               1
#define IO_OUT              2

#define TK_PIO_DEV_NAME      "tk_pio"
#define TK_SPIDEV_DEV_NAME   "spidev"
#define TK_WTD_DEV_NAME      "watchdog"
#define TK_EXTIO_DEV_NAME    "tk_extio"
#define TK_MDIO_DEV_NAME     "tk_mdio_gpio"

#define TK_DEV_PIO           "/dev/" TK_PIO_DEV_NAME
#define TK_DEV_SPIDEV_1      "/dev/" TK_SPIDEV_DEV_NAME "1.0"
#define TK_DEV_ADC           "/sys/bus/iio/devices/iio:device0/in_voltage%d_raw"
#define TK_DEV_EXTIO         "/dev/" TK_EXTIO_DEV_NAME
#define TK_DEV_AT24          "/sys/devices/platform/i2c-gpio.0/i2c-0/0-0057/eeprom"

/* GPIO Expander */
#define TK_DEV_GPIO_EXPANDER "/dev/i2c-0"   /* PCA9534 */
#define TK_DEV_TTYACM0       "/dev/ttyACM0" /* ACM CDC */

#define TK_DEV_MDIO          "/dev/" TK_MDIO_DEV_NAME
#define TK_DEV_RTC           "/dev/rtc0"

#define TK_DEV_FB            "/dev/fb0"

/* -----------------------------------------------------------------------------
 * TK_GPIO
 */
/* iocontrol code */
#define IOCTL_GPIO_OUT_LOW  _IOW( 'I', 1, int )
#define IOCTL_GPIO_OUT_HIGH _IOW( 'I', 2, int )
#define IOCTL_GPIO_READ     _IOR( 'I', 3, int )
#define IOCTL_GPIO_DIR_OUT  _IOW( 'I', 4, int )
#define IOCTL_GPIO_DIR_IN   _IOW( 'I', 5, int )
#define IOCTL_GPIO_RESET    _IOW( 'I', 6, int )
#define IOCTL_GPIO_RESET_SR _IOW( 'I', 7, int )
#define IOCTL_GPIO_MAX      7 /* GPIO IO Control MAX Count */

typedef enum __GPIO_ID
{
	VFD_DATA0     = 0,
	VFD_DATA1     ,
	VFD_DATA2     ,
	VFD_DATA3     ,
	VFD_DATA4     ,
	VFD_DATA5     ,
	VFD_DATA6     ,
	VFD_DATA7     ,
	CPU_ON        ,
	VFD_PWR_EN    ,
	PHY_RESET     ,
	SIM_KEY       ,
	SIM_LED       ,
	RUN_LED       ,
	VFD_RS        ,
	VFD_EN        ,
	VFD_INSERT    ,
	GPIO_KEY_MENU ,
	GPIO_KEY_UP   ,
	GPIO_KEY_DOWN ,
	GPIO_KEY_ESC  ,
	GPIO_KEY_ENTER,	
	
	GPIO_ID_MAX
} E_GPIO_ID;

typedef enum __GPIO_LEVEL
{
	IO_LOW  = 0,
	IO_HIGH = 1
} E_GPIO_LEVEL;

typedef enum __GPIO_DIRECTION
{
	IO_INPUT  = 1,
	IO_OUTPUT = 2
} E_GPIO_DIRECTION;

typedef enum __GPIO_BLINK_INTERVAL
{
	NOT_BLINK_OFF  =    0, /* NO Blink LED Off */
	NOT_BLINK_ON   =    1, /* NO Blink LED ON  */
	BLINK_20_MS    =   20,
	BLINK_40_MS    =   40,
	BLINK_60_MS    =   60,
	BLINK_80_MS    =   80,
	BLINK_100_MS   =  100,
	BLINK_500_MS   =  500,
	BLINK_1000_MS  = 1000
	
} E_GPIO_BLINK_INTERVAL;

/* -----------------------------------------------------------------------------
 * TK_EXTIO
 */
/* EXTIO Operation */
#define IOCTL_EXTIO_WRITE _IOW( 'I', ( 1 + IOCTL_GPIO_MAX ), int )
#define IOCTL_EXTIO_READ  _IOW( 'I', ( 2 + IOCTL_GPIO_MAX ), int )

typedef enum __EXTIO_CS
{
	CS0SEL   = 0,
	CS2SEL      ,
	CS4SEL      ,
	CS6SEL      ,
	CS8SEL      ,
	CS10SEL     ,
	CS12SEL     ,
	CS14SEL     ,
	EXTIO_CS_MAX
} E_EXTIO_CS;

typedef enum __EXTIO_PIN
{
	PSU_ID_0          = 0, /* ncs 0 */
	PSU_ID_1             ,
	L2_1ST_STATUS0       ,
	L2_1ST_STATUS1       ,
	L2_2ND_STATUS0       ,
	L2_2ND_STATUS1       ,

    EXT_INPUT0        = 8, /* ncs 2 */
    EXT_INPUT1           ,
    EXT_INPUT2           ,
    EXT_INPUT3           ,

	HEAD_LED_R        =16, /* ncs 4 */
	HEAD_LED_G           ,
	RU_LED_R             ,
	RU_LED_G             ,
	
	L2_1ST_RESET      =24, /* ncs 6 */
	L2_2ND_RESET         ,
	WIFI_RESET           ,
	WIFI_PWR_EN          ,
	WIFI_HW_TRIGGER      ,

	EXT_OUTPUT0       =32, /* ncs 8 */
	EXT_OUTPUT1          ,
	EXT_OUTPUT2          ,
	EXT_OUTPUT3          ,
	EXTIO_PIN_MAX
} E_EXTIO_PIN;

/* -----------------------------------------------------------------------------
 * ADC ( CPU )
 */
#if ADC_SPI
#define EX_ADC_RESOLUTION 4095 /* 12bit */
#else
#define EX_ADC_RESOLUTION 1023 /* 10bit */
#endif

typedef enum __ADC_Channel
{	
	ADC_CH_START   = 0,
	ADC_CH_TEMP    = ADC_CH_START,
	ADC_CH_3_3VD   = 1,
	ADC_CH_1_0VD   = 2,
	ADC_CH_5_6VA   = 3,     
	ADC_CH_END     = ADC_CH_5_6VA,
	ADC_CH_MAX     = ADC_CH_END + 1,	
} E_ADC_Channel;

/* -----------------------------------------------------------------------------
 * Serial Port
 */
#define SERIAL_BAUDRATE 115200

typedef enum __Serial
{
	SERIAL_START = 0,
	SERIAL_GUI   = SERIAL_START,
	SERIAL_DTU   ,
	SERIAL_END   = SERIAL_DTU,
	SERIAL_MAX
} E_SERIAL;

/* -----------------------------------------------------------------------------
 * L2 Port
 */
typedef enum __L2_PORT
{
	L2_PORT_0 = 0,
    L2_PORT_1,
	L2_PORT_2,
	L2_PORT_3,
    L2_PORT_4,
    L2_PORT_5,
    L2_PORT_MAX

} L2_PORT;

/* -----------------------------------------------------------------------------
 * MDIO
 */
#define MDIO_WRITE_CMD               0
#define MDIO_READ_CMD                1

#define L2_WRITE					 0
#define L2_READ						 1

/* Mac learning table */
#define MAX_MAC_TABLE_COUNT          2048

/* 
L2 Switch PHY and Register Address 
*/
/* PHY Address */
#define L2_PHY_P0                    0x02
#define L2_PHY_P1                    0x03
#define L2_PHY_P2                    0x04
#define L2_PHY_P3                    0x05
#define L2_PHY_P4                    0x06
#define L2_PHY_P5                    0x07

#define L2_PHY_SWITCH_P0             0x08
#define L2_PHY_SWITCH_P1             0x09
#define L2_PHY_SWITCH_P2             0x0A
#define L2_PHY_SWITCH_P3             0x0B
#define L2_PHY_SWITCH_P4             0x0C
#define L2_PHY_SWITCH_P5             0x0D

#define L2_PHY_SWITCH                0x10
#define L2_PHY_ADD_VLAN_VALID        0x11
#define L2_PHY_ADD_VLAN_ID           0x12
#define L2_PHY_ADD_VLAN_MEMBER       0x13
#define L2_PHY_ADD_TBL               0x15

/* Register Address */
#define L2_REG_BMC                   0x00 /* L2_PHY_P0 ~ L2_PHY_P5 */

#define L2_REG_ADD_TBL_C_N_S         0x10 /* L2_PHY_ADD_TBL */
#define L2_REG_ADD_TBL_DATA_0        0x11 /* L2_PHY_ADD_TBL */
#define L2_REG_ADD_TBL_DATA_1        0x12 /* L2_PHY_ADD_TBL */
#define L2_REG_ADD_TBL_DATA_2        0x13 /* L2_PHY_ADD_TBL */
#define L2_REG_ADD_TBL_DATA_3        0x14 /* L2_PHY_ADD_TBL */
#define L2_REG_ADD_TBL_DATA_4        0x15 /* L2_PHY_ADD_TBL */

#define L2_REG_VLAN_TAG_INFO         0x16 /* L2_PHY_ADD_P0 ~ L2_PHY_ADD_P5 */
#define L2_REG_VLAN_VALID            0x1F /* L2_PHY_ADD_VLAN_VALID */
#define L2_REG_VLAN_ID_MEMBER_0      0x10 /* L2_PHY_ADD_VLAN_ID or L2_PHY_ADD_VLAN_MEMBER */
#define L2_REG_VLAN_ID_MEMBER_1      0x11 /* L2_PHY_ADD_VLAN_ID or L2_PHY_ADD_VLAN_MEMBER */
#define L2_REG_VLAN_ID_MEMBER_2      0x12 /* L2_PHY_ADD_VLAN_ID or L2_PHY_ADD_VLAN_MEMBER */

#define L2_REG_SWITCH_RESET          0x11 /* L2_PHY_SWITCH */

/* L2_PHY_ADD_TBL & L2_REG_ADD_TBL_C_N_S */
#define L2_REG_ATB_S_AVAILABLE       0
#define L2_REG_ATB_S_BUSY            1
#define L2_REG_ATB_S
#define L2_REG_ATB_S_SHIFT           ( 15 )
#define L2_REG_ATB_S_MASK            ( 0xFFFF & ( 0x1 << L2_REG_ATB_S_SHIFT ) )

#define L2_REG_ATB_CR_OK_NO_ENTRY    0
#define L2_REG_ATB_CR_OK_ENTRY       1
#define L2_REG_ATB_CR
#define L2_REG_ATB_CR_SHIFT          ( 13 )
#define L2_REG_ATB_CR_MASK           ( 0xFFFF & ( 0x3 << L2_REG_ATB_CR_SHIFT ) )

#define L2_REG_ATB_CLSE_FID_DISABLE  0
#define L2_REG_ATB_CLSE_FID_ENABLE   1
#define L2_REG_ATB_CLSE_FID
#define L2_REG_ATB_CLSE_FID_SHIFT    ( 6 )
#define L2_REG_ATB_CLSE_FID_MASK     ( 0xFFFF & ( 0x1 << L2_REG_ATB_CLSE_FID_SHIFT ) )

#define L2_REG_ATB_CLSE_PORT_DISABLE 0
#define L2_REG_ATB_CLSE_PORT_ENABLE  1
#define L2_REG_ATB_CLSE_PORT
#define L2_REG_ATB_CLSE_PORT_SHIFT   ( 5 )
#define L2_REG_ATB_CLSE_PORT_MASK    ( 0xFFFF & ( 0x1 << L2_REG_ATB_CLSE_PORT_SHIFT ) )

#define L2_REG_ATB_CMD_READ          0
#define L2_REG_ATB_CMD_WRITE         1
#define L2_REG_ATB_CMD_DELETE        2
#define L2_REG_ATB_CMD_SEARCH        3
#define L2_REG_ATB_CMD_CLEAR         4
#define L2_REG_ATB_CMD
#define L2_REG_ATB_CMD_SHIFT         ( 2 )
#define L2_REG_ATB_CMD_MASK          ( 0xFFFF & ( 0x7 << L2_REG_ATB_CMD_SHIFT ) )

#define L2_REG_ATB_INDEX_UNICAST     0
#define L2_REG_ATB_INDEX_MULTICAST   1
#define L2_REG_ATB_INDEX_IGMP        2
#define L2_REG_ATB_INDEX
#define L2_REG_ATB_INDEX_SHIFT       ( 0 )
#define L2_REG_ATB_INDEX_MASK        ( 0xFFFF & ( 0x3 << L2_REG_ATB_INDEX_SHIFT ) )

/* L2_PHY_P0 ~ L2_PHY_P5 & L2_REG_BMC */
#define L2_REG_BMC_POWERDOWN_OFF     0
#define L2_REG_BMC_POWERDOWN_ON      1
#define L2_REG_BMC_POWERDOWN
#define L2_REG_BMC_POWERDOWN_SHIFT   ( 11 )
#define L2_REG_BMC_POWERDOWN_MASK    ( 0xFFFF & ( 0x1 << L2_REG_BMC_POWERDOWN_SHIFT ) )

/* L2_PHY_ADD_TBL & L2_REG_ADD_TBL_DATA_0 */
#define L2_REG_ATB_FID
#define L2_REG_ATB_FID_SHIFT         ( 8 )
#define L2_REG_ATB_FID_MASK          ( 0xFFFF & ( 0xF << L2_REG_ATB_FID_SHIFT ) )

#define L2_REG_ATB_PORT_SHIFT        ( 0 )
#define L2_REG_ATB_PORT_MASK         ( 0xFFFF & ( 0x1F << L2_REG_ATB_PORT_SHIFT ) )

/* L2_PHY_ADD_TBL & L2_REG_ADD_TBL_DATA_1 */
#define L2_REG_ATB_DW1
#define L2_REG_ATB_DW1_SHIFT         ( 0 )
#define L2_REG_ATB_DW1_MASK          ( 0xFFFF )

/* L2_PHY_ADD_TBL & L2_REG_ADD_TBL_DATA_2 */
#define L2_REG_ATB_DW2
#define L2_REG_ATB_DW2_SHIFT         ( 0 )
#define L2_REG_ATB_DW2_MASK          ( 0xFFFF )

/* L2_PHY_ADD_TBL & L2_REG_ADD_TBL_DATA_3 */
#define L2_REG_ATB_DW3
#define L2_REG_ATB_DW3_SHIFT         ( 0 )
#define L2_REG_ATB_DW3_MASK          ( 0xFFFF )

/* L2_PHY_ADD_TBL & L2_REG_ADD_TBL_DATA_4 */
#define L2_REG_ATB_DW4
#define L2_REG_ATB_DW4_SHIFT         ( 0 )
#define L2_REG_ATB_DW4_MASK          ( 0xFFFF )

/* L2_PHY_ADD_P0 ~ L2_PHY_ADD_P5 & L2_REG_VLAN_TAG_INFO */
#define L2_REG_P0_N_P5_VTI
#define L2_REG_P0_N_P5_VTI_SHIFT     ( 0 )
#define L2_REG_P0_N_P5_VTI_MASK      ( 0xFFF )

/* L2_PHY_ADD_VLAN_VALID & L2_REG_VLAN_VALID */
#define L2_REG_P0_N_P5_VV
#define L2_REG_P0_N_P5_VV_SHIFT      ( 0 )
#define L2_REG_P0_N_P5_VV_MASK       ( 0xFFFF )

/* L2_PHY_ADD_VLAN_ID & L2_REG_VLAN_ID_MEMBER_0 ~ 2 */
#define L2_REG_P0_N_P5_VIM
#define L2_REG_P0_N_P5_VIM_SHIFT     ( 0 )
#define L2_REG_P0_N_P5_VIM_MASK      ( 0xFFF )

/* L2_REG_SWITCH_RESET */
#define L2_REG_RSET_SW
#define L2_REG_RSET_SW_SHIFT         ( 0 )
#define L2_REG_RSET_SW_MASK          ( 0x1 )

#define L2_REG_RSET_ANLG
#define L2_REG_RSET_ANLG_SHIFT       ( 1 )
#define L2_REG_RSET_ANLG_MASK        ( 0xFFFF & ( 0x1 << L2_REG_RSET_ANLG_SHIFT ) )

#define L2_REG_PD_ANLG
#define L2_REG_PD_ANLG_SHIFT         ( 2 )
#define L2_REG_PD_ANLG_MASK          ( 0xFFFF & ( 0x1 << L2_REG_PD_ANLG_SHIFT ) )

#define L2_REG_SET( value, data , field ) \
    do{ value &= (unsigned short)~field##_MASK; value |= ( data << field##_SHIFT ); }while(0)
#define L2_REG_GET( value, data , field ) \
    do{ value = ( ( data & field##_MASK  ) >> field##_SHIFT ); }while(0)

/* =============================================================================
 * Structure
 */
/* SPI */
typedef struct __ADC{
	long ADC[ADC_CH_MAX];	
} __attribute__((packed)) ST_ADC;

/* GPIO */
typedef struct __GPIO
{
	unsigned char num          ;
	char *        gpio_name    ;
	unsigned char dir          ;
	unsigned char value        ;
	unsigned char dir_default  ;
	unsigned char value_default;
	unsigned int  tickcount    ;
	int           inteval      ;
} __attribute__((packed)) ST_GPIO;

/* EXTIO */
typedef struct _extio_msg_t
{
	unsigned char  addr ;
	unsigned char  data ;
}__attribute__((packed)) ST_EXTIO;

typedef struct __EXIO
{
	unsigned char num      ;
	unsigned char dir      ;
	unsigned char value    ;
} __attribute__((packed)) ST_EXIO;

typedef struct __MDIO_MSG
{
	unsigned short phy_addr;
	unsigned short reg_addr;
	unsigned short value   ;
}__attribute__((packed)) ST_MDIO_MSG;

#endif /* _HARDWARE_H_ */
