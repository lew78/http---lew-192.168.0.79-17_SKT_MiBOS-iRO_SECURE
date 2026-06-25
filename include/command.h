#ifndef _COMMAND_H_
#define _COMMAND_H_

/* -------------------------------------------------------------------------- */
/* Define                                                                     */


/* -------------------------------------------------------------------------- */
/* Structure                                                                  */


/* -------------------------------------------------------------------------- */
/* External Function Definition                                               */
int install_command( ST_Command_Table  *  ,
                     ST_Function_Table ** , 
                     ST_NetConf        *  ,
                     ST_QUEUE          *  ,
                     void              *  ,
                     void              *  );

int uninstall_command( ST_Command_Table * ); 

void * command_udp_reset        ( void * );
void * command_net_config_set   ( void * );
void * command_net_config_get   ( void * );
void * command_adc_get          ( void * );
void * command_firmware_update  ( void * );
void * command_reboot_control   ( void * );
void * command_reboot_etc       ( void * );
void * command_reboot_status_set( void * );
void * command_reboot_status_get( void * );
void * command_force_conf       ( void * );
void * command_ftpget           ( void * );
void * command_lftpget          ( void * );
void * command_lftpput          ( void * );
void * command_unzip            ( void * );
void * command_extio            ( void * );
void * command_zip              ( void * );
void * command_usbnet_config_set( void * );
void * command_usbnet_config_get( void * );

#endif /* _COMMAND_H_ */
