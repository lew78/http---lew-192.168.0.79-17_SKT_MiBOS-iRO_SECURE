#ifndef _NETCONF_H_
#define _NETCONF_H_

#include "core_conf.h"

/* -------------------------------------------------------------------------- */
/* Define                                                                     */


/* -------------------------------------------------------------------------- */
/* Enumerator                                                                 */


/* -------------------------------------------------------------------------- */
/* Structure                                                                  */
typedef struct __NetConf
{
    INT08U IP     [4];    
    INT08U MAC    [6];
    INT08U GW     [4];
    INT08U SM     [4];

	INT08U USBIP  [4];
    INT08U USBGW  [4];
	INT08U USBSM  [4];
    INT08U USBMAC [6];
    INT08U RebootStatus;

    INT16U IP6    [8];
    INT16U GW6    [8];
    INT08U IP6_PRFX;

	/* Get/Set Index */
	int    (*set_IP           )( struct __NetConf *, INT08U , int );
	int    (*set_MAC          )( struct __NetConf *, INT08U , int );
	int    (*set_GW           )( struct __NetConf *, INT08U , int );
	int    (*set_SM           )( struct __NetConf *, INT08U , int );
	int    (*set_USBIP        )( struct __NetConf *, INT08U , int );
	int    (*set_USBMAC       )( struct __NetConf *, INT08U , int );
	int    (*set_USBGW        )( struct __NetConf *, INT08U , int );
	int    (*set_USBSM        )( struct __NetConf *, INT08U , int );
	int    (*set_RebootStatus )( struct __NetConf *, INT08U );

	int    (*set_IP6          )( struct __NetConf *, INT16U , int );
	int    (*set_IP6_PRFX     )( struct __NetConf *, INT08U );
	int    (*set_GW6          )( struct __NetConf *, INT16U , int );

	INT16U (*get_IP6          )( struct __NetConf *, int );
	INT08U (*get_IP6_PRFX     )( struct __NetConf * );
	INT16U (*get_GW6          )( struct __NetConf *, int );

	INT08U (*get_IP           )( struct __NetConf *, int );
	INT08U (*get_MAC          )( struct __NetConf *, int );
	INT08U (*get_GW           )( struct __NetConf *, int );
	INT08U (*get_SM           )( struct __NetConf *, int );
	INT08U (*get_USBIP        )( struct __NetConf *, int );
	INT08U (*get_USBMAC       )( struct __NetConf *, int );
	INT08U (*get_USBGW        )( struct __NetConf *, int );
	INT08U (*get_USBSM        )( struct __NetConf *, int );
	INT08U (*get_RebootStatus )( struct __NetConf * );

	/* Get/Set Array */
	int (*set_IP_a     )( struct __NetConf *, INT08U * );
	int (*set_MAC_a    )( struct __NetConf *, INT08U * );
	int (*set_GW_a     )( struct __NetConf *, INT08U * );
	int (*set_SM_a     )( struct __NetConf *, INT08U * );
	
	int (*get_IP_a     )( struct __NetConf *, INT08U * );
	int (*get_MAC_a    )( struct __NetConf *, INT08U * );
	int (*get_GW_a     )( struct __NetConf *, INT08U * );
	int (*get_SM_a     )( struct __NetConf *, INT08U * );

	int (*set_IP6_a    )( struct __NetConf *, INT16U * );
	int (*set_GW6_a    )( struct __NetConf *, INT16U * );
	
	int (*get_IP6_a    )( struct __NetConf *, INT16U * );
	int (*get_GW6_a    )( struct __NetConf *, INT16U * );

	int (*set_USBIP_a     )( struct __NetConf *, INT08U * );
	int (*set_USBMAC_a    )( struct __NetConf *, INT08U * );
	int (*set_USBGW_a     )( struct __NetConf *, INT08U * );
	int (*set_USBSM_a     )( struct __NetConf *, INT08U * );
	
	int (*get_USBIP_a     )( struct __NetConf *, INT08U * );
	int (*get_USBMAC_a    )( struct __NetConf *, INT08U * );
	int (*get_USBGW_a     )( struct __NetConf *, INT08U * );
	int (*get_USBSM_a     )( struct __NetConf *, INT08U * );


	/* For configuration */
	CONF_TYPE      Conf_Type;
	ST_CONF_List * Conf_List;
	ST_CONF      * Conf     ;
	char           Unique_ID[50];

} __attribute__((packed)) ST_NetConf;

/* -------------------------------------------------------------------------- */
/* Get/Set Funtions : Primitive Member Variable */
HIMPL_SAVE_FUNC_IA( ST_NetConf, INT08U, NetConf, IP           );
HIMPL_SAVE_FUNC_IA( ST_NetConf, INT08U, NetConf, MAC          );
HIMPL_SAVE_FUNC_IA( ST_NetConf, INT08U, NetConf, GW           );
HIMPL_SAVE_FUNC_IA( ST_NetConf, INT08U, NetConf, SM           );
HIMPL_SAVE_FUNC_IA( ST_NetConf, INT08U, NetConf, USBIP        );
HIMPL_SAVE_FUNC_IA( ST_NetConf, INT08U, NetConf, USBMAC       );
HIMPL_SAVE_FUNC_IA( ST_NetConf, INT08U, NetConf, USBGW        );
HIMPL_SAVE_FUNC   ( ST_NetConf, INT08U, NetConf, RebootStatus );
HIMPL_SAVE_FUNC_IA( ST_NetConf, INT16U, NetConf, IP6          );
HIMPL_SAVE_FUNC   ( ST_NetConf, INT08U, NetConf, IP6_PRFX     );
HIMPL_SAVE_FUNC_IA( ST_NetConf, INT16U, NetConf, GW6          );
/* -------------------------------------------------------------------------- */
/* external functions                                                         */
ST_NetConf * NetConf_Register( ST_Function_Table ** ,
			                   int                  ,
			                   char              *  );

int NetConf_Unregister( ST_NetConf * );

#endif /* _NETCONF_H_ */
