#ifndef _DEBUG_H_
#define _DEBUG_H_

/* -------------------------------------------------------------------------- */
/* Define                                                                     */
#define NAME_DEBUG "debug"

typedef enum __Debug_Level_2
{
    D2_DEBUG       = 0x01000000,   /* debug-level messages             */
    D2_INFO        = 0x02000000,   /* informational                    */
    D2_NOTICE      = 0x04000000,   /* normal but significant condition */
    D2_WARNING     = 0x08000000,   /* warning conditions               */
    D2_ERR         = 0x10000000,   /* error conditions                 */
    D2_CRIT        = 0x20000000,   /* critical conditions              */ 
    D2_MSG_MASK    = 0x3E000000,
    D2_SERIAL      = 0x40000000,   /* action must be taken immediately */   
    D2_UDP         = 0x80000000,   /* it is not used for system        */
    D2_OUTPUT_MASK = 0xC0000000,
    D2_MASK        = 0xFF000000

} D_Level_2;

typedef enum __Debug_Level_1
{
    D1_L0     = 0x00000100, /* Custom */
    D1_L1     = 0x00000200, /* Custom */
    D1_L2     = 0x00000400, /* Custom */
    D1_L3     = 0x00000800, /* Custom */
    D1_L4     = 0x00001000, /* Custom */
    D1_L5     = 0x00002000, /* Custom */
    D1_L6     = 0x00004000, /* Custom */
    D1_L7     = 0x00008000, /* Custom */
    D1_L8     = 0x00010000, /* Custom */
    D1_L9     = 0x00020000, /* Custom */
    D1_L10    = 0x00040000, /* Custom */
    D1_L11    = 0x00080000, /* Custom */
    D1_L12    = 0x00100000, /* Custom */
    D1_L13    = 0x00200000, /* Custom */
    D1_THREAD = 0x00400000, /* System */
    D1_FUNC   = 0x00800000, /* System */
    D1_MASK   = 0x00FFFF00

} D_Level_1;

typedef enum __Enable_Level
{
    D_LEVEL_ENABLE  = 0,
    D_LEVEL_DISABLE = 1,
    D_LEVEL_FORCE   = 2
    
} D_Enable_Level;

typedef enum __D_Module
{
/* Debug Moduel Info */
    D_ENABLE        = 0x00000000,
    D_IP            ,
    D_PORT          ,
/* Framework */
    D_MANAGER       = 0x00000003,
    D_FRAMEWORK     ,
    D_UPDATE        ,
    D_TRANSPORT     ,
    D_SERIAL        ,
    D_UDP           ,
    D_TCP           ,
    D_GPIO          ,
    D_INTERFACE     ,
    D_ADC           ,
    D_QUEUE         ,
    D_CONFIGURATION , /* Core_Conf, NetConf, Debug */
    D_SEMAPHORE     ,
    D_COMMAND       ,
    D_AGENT         ,
/* Agent */
    D_SYSTEM        ,
    D_GUI           ,
    D_ALARM         ,
    D_ODU           ,
    D_AMP_SISO      ,
    D_AMP_MIMO      ,
    D_PSU           ,
    D_IRO_DIG_MIMO  ,
    D_QRO_RCU       ,
    D_QRO_DIGITAL   ,
    D_ADDON_RCU     ,
    D_ADDON_DIGITAL ,
    D_UPNODE        ,
	D_VFD           ,
	D_COMPRESS_DOWNLOAD,
/* Agent Library */
    D_LIB_INFO      ,
    D_LIB_DOWNLOAD  ,
    D_LIB_PROTOCOL	,
    D_LIB_DATETIME  ,
    D_LIB_SYSTEM    ,
    D_LIB_DATABASE  ,
//[a] lew 2016-07-18
    D_LIB_VFD       ,
    D_LIB_FFT       ,
//[e]
    D_MODULE_MAX    ,
    D_MODULE_MASK   = 0x000000FF
    
} D_Module;

/* -------------------------------------------------------------------------- */
/* ST_Net_Conf                                                                */
/* -------------------------------------------------------------------------- */

typedef struct __Debug
{
    INT08U Enable       ;
    INT08U Reserved_0   ;
    INT08U Reserved_1   ;
    INT08U Reserved_2   ;
        
    INT08U IP[4]        ;
    INT32U Port         ;
    
    INT32U Manager      ;
    INT32U Framework    ;
    INT32U Update       ;
    INT32U Transport    ;
    INT32U Serial       ;
    INT32U UDP          ;
    INT32U TCP          ;
    INT32U GPIO         ;
    INT32U Interface    ;
    INT32U ADC          ;
    INT32U Queue        ;
    INT32U Configuration;
    INT32U Semaphore    ;
    INT32U Command      ;
    INT32U Agent        ;
    INT32U System       ;
    INT32U GUI          ;
    INT32U Alarm        ;
    INT32U AMP_SISO     ;
    INT32U AMP_MISO     ;
    INT32U PSU          ;
    INT32U AMP_26G_MISO ;
    INT32U QRO_RCU      ;
    INT32U QRO_DIGITAL  ;
    INT32U AddOn_RCU    ;
    INT32U AddOn_DIGITAL;
    INT32U ODU          ;
    INT32U UpNode       ;
    INT32U VFD          ;
	INT32U Compress_Download;
	INT32U Lib_Info     ;
    INT32U Lib_Download ;
    INT32U Lib_Protocol ;
    INT32U Lib_Datetime ;
    INT32U Lib_System   ;
    INT32U Lib_Database ;

    INT32U * module     ;

    /* Get/Set Index */
    int ( * set_Enable        )( struct __Debug *, INT08U );
    
    int ( * set_IP            )( struct __Debug *, INT08U , int );
    int ( * set_Port          )( struct __Debug *, INT32U );

    int ( * set_Manager       )( struct __Debug *, INT32U );
    int ( * set_Framework     )( struct __Debug *, INT32U );
    int ( * set_Update        )( struct __Debug *, INT32U );
    int ( * set_Transport     )( struct __Debug *, INT32U );
    int ( * set_Serial        )( struct __Debug *, INT32U );
    int ( * set_UDP           )( struct __Debug *, INT32U );
    int ( * set_TCP           )( struct __Debug *, INT32U );
    int ( * set_GPIO          )( struct __Debug *, INT32U );
    int ( * set_Interface     )( struct __Debug *, INT32U );
    int ( * set_ADC           )( struct __Debug *, INT32U );
    int ( * set_Queue         )( struct __Debug *, INT32U );
    int ( * set_Configuration )( struct __Debug *, INT32U );
    int ( * set_Semaphore     )( struct __Debug *, INT32U );
    int ( * set_Command       )( struct __Debug *, INT32U );
    int ( * set_Agent         )( struct __Debug *, INT32U );
    int ( * set_System        )( struct __Debug *, INT32U );
    int ( * set_GUI           )( struct __Debug *, INT32U );
    int ( * set_Alarm         )( struct __Debug *, INT32U );
    int ( * set_AMP_SISO      )( struct __Debug *, INT32U );
    int ( * set_AMP_MISO      )( struct __Debug *, INT32U );
    int ( * set_PSU           )( struct __Debug *, INT32U );
    int ( * set_AMP_26G_MISO  )( struct __Debug *, INT32U );
    int ( * set_QRO_RCU       )( struct __Debug *, INT32U );
    int ( * set_QRO_DIGITAL   )( struct __Debug *, INT32U );
    int ( * set_AddOn_RCU     )( struct __Debug *, INT32U );
    int ( * set_AddOn_DIGITAL )( struct __Debug *, INT32U );
    int ( * set_ODU           )( struct __Debug *, INT32U );
    int ( * set_UpNode        )( struct __Debug *, INT32U );
    int ( * set_VFD           )( struct __Debug *, INT32U );
    int ( * set_Compress_Download )( struct __Debug *, INT32U );   
    int ( * set_Lib_Info      )( struct __Debug *, INT32U );
    int ( * set_Lib_Download  )( struct __Debug *, INT32U );
    int ( * set_Lib_Protocol  )( struct __Debug *, INT32U );
    int ( * set_Lib_Datetime  )( struct __Debug *, INT32U );
    int ( * set_Lib_System    )( struct __Debug *, INT32U );
    int ( * set_Lib_Database  )( struct __Debug *, INT32U );

    INT08U ( * get_Enable        )( struct __Debug * );
    
    INT08U ( * get_IP            )( struct __Debug *, int );
    INT32U ( * get_Port          )( struct __Debug * );
    
    INT32U ( * get_Manager       )( struct __Debug * );
    INT32U ( * get_Framework     )( struct __Debug * );
    INT32U ( * get_Update        )( struct __Debug * );
    INT32U ( * get_Transport     )( struct __Debug * );
    INT32U ( * get_Serial        )( struct __Debug * );
    INT32U ( * get_UDP           )( struct __Debug * );
    INT32U ( * get_TCP           )( struct __Debug * );
    INT32U ( * get_GPIO          )( struct __Debug * );
    INT32U ( * get_Interface     )( struct __Debug * );
    INT32U ( * get_ADC           )( struct __Debug * );
    INT32U ( * get_Queue         )( struct __Debug * );
    INT32U ( * get_Configuration )( struct __Debug * );
    INT32U ( * get_Semaphore     )( struct __Debug * );
    INT32U ( * get_Command       )( struct __Debug * );
    INT32U ( * get_Agent         )( struct __Debug * );
    INT32U ( * get_System        )( struct __Debug * );
    INT32U ( * get_GUI           )( struct __Debug * );
    INT32U ( * get_Alarm         )( struct __Debug * );
    INT32U ( * get_AMP_SISO      )( struct __Debug * );
    INT32U ( * get_AMP_MISO      )( struct __Debug * );
    INT32U ( * get_PSU           )( struct __Debug * );
    INT32U ( * get_AMP_26G_MISO  )( struct __Debug * );
    INT32U ( * get_QRO_RCU       )( struct __Debug * );
    INT32U ( * get_QRO_DIGITAL   )( struct __Debug * );
    INT32U ( * get_AddOn_RCU     )( struct __Debug * );
    INT32U ( * get_AddOn_DIGITAL )( struct __Debug * );
    INT32U ( * get_ODU           )( struct __Debug * );
    INT32U ( * get_UpNode        )( struct __Debug * );
    INT32U ( * get_VFD           )( struct __Debug * );    
    INT32U ( * get_Compress_Download )( struct __Debug * );   
    INT32U ( * get_Lib_Info      )( struct __Debug * );
    INT32U ( * get_Lib_Download  )( struct __Debug * );
    INT32U ( * get_Lib_Protocol  )( struct __Debug * );
    INT32U ( * get_Lib_Datetime  )( struct __Debug * );
    INT32U ( * get_Lib_System    )( struct __Debug * );
    INT32U ( * get_Lib_Database  )( struct __Debug * );

    /* Get/Set Array */
    int (*set_IP_a)( struct __Debug *, INT08U * );
    int (*get_IP_a)( struct __Debug *, INT08U * );
    
    /* For configuration */
    CONF_TYPE      Conf_Type;
    ST_CONF_List * Conf_List;
    ST_CONF      * Conf     ;
    char           Unique_ID[50];

} __attribute__((packed)) ST_Debug;


/* -------------------------------------------------------------------------- */
/* Get, Set Function Define                                                   */
HIMPL_SAVE_FUNC   ( ST_Debug, INT08U, Debug, Enable        );
HIMPL_SAVE_FUNC_IA( ST_Debug, INT08U, Debug, IP            );
HIMPL_SAVE_FUNC   ( ST_Debug, INT32U, Debug, Port          );
HIMPL_SAVE_FUNC   ( ST_Debug, INT32U, Debug, Manager       );
HIMPL_SAVE_FUNC   ( ST_Debug, INT32U, Debug, Framework     );
HIMPL_SAVE_FUNC   ( ST_Debug, INT32U, Debug, Update        );
HIMPL_SAVE_FUNC   ( ST_Debug, INT32U, Debug, Transport     );
HIMPL_SAVE_FUNC   ( ST_Debug, INT32U, Debug, Serial        );
HIMPL_SAVE_FUNC   ( ST_Debug, INT32U, Debug, UDP           );
HIMPL_SAVE_FUNC   ( ST_Debug, INT32U, Debug, TCP           );
HIMPL_SAVE_FUNC   ( ST_Debug, INT32U, Debug, GPIO          );
HIMPL_SAVE_FUNC   ( ST_Debug, INT32U, Debug, Interface     );
HIMPL_SAVE_FUNC   ( ST_Debug, INT32U, Debug, ADC           );
HIMPL_SAVE_FUNC   ( ST_Debug, INT32U, Debug, Queue         );
HIMPL_SAVE_FUNC   ( ST_Debug, INT32U, Debug, Configuration );
HIMPL_SAVE_FUNC   ( ST_Debug, INT32U, Debug, Semaphore     );
HIMPL_SAVE_FUNC   ( ST_Debug, INT32U, Debug, Command       );
HIMPL_SAVE_FUNC   ( ST_Debug, INT32U, Debug, Agent         );
HIMPL_SAVE_FUNC   ( ST_Debug, INT32U, Debug, System        );
HIMPL_SAVE_FUNC   ( ST_Debug, INT32U, Debug, GUI           );
HIMPL_SAVE_FUNC   ( ST_Debug, INT32U, Debug, Alarm         );
HIMPL_SAVE_FUNC   ( ST_Debug, INT32U, Debug, AMP_SISO      );
HIMPL_SAVE_FUNC   ( ST_Debug, INT32U, Debug, AMP_MISO      );
HIMPL_SAVE_FUNC   ( ST_Debug, INT32U, Debug, PSU           );
HIMPL_SAVE_FUNC   ( ST_Debug, INT32U, Debug, AMP_26G_MISO  );
HIMPL_SAVE_FUNC   ( ST_Debug, INT32U, Debug, QRO_RCU       );
HIMPL_SAVE_FUNC   ( ST_Debug, INT32U, Debug, QRO_DIGITAL   );
HIMPL_SAVE_FUNC   ( ST_Debug, INT32U, Debug, AddOn_RCU     );
HIMPL_SAVE_FUNC   ( ST_Debug, INT32U, Debug, AddOn_DIGITAL );
HIMPL_SAVE_FUNC   ( ST_Debug, INT32U, Debug, ODU           );
HIMPL_SAVE_FUNC   ( ST_Debug, INT32U, Debug, UpNode        );
HIMPL_SAVE_FUNC   ( ST_Debug, INT32U, Debug, VFD           );
HIMPL_SAVE_FUNC   ( ST_Debug, INT32U, Debug, Compress_Download);
HIMPL_SAVE_FUNC   ( ST_Debug, INT32U, Debug, Lib_Info      );
HIMPL_SAVE_FUNC   ( ST_Debug, INT32U, Debug, Lib_Download  );
HIMPL_SAVE_FUNC   ( ST_Debug, INT32U, Debug, Lib_Protocol  );
HIMPL_SAVE_FUNC   ( ST_Debug, INT32U, Debug, Lib_Datetime  );
HIMPL_SAVE_FUNC   ( ST_Debug, INT32U, Debug, Lib_System    );
HIMPL_SAVE_FUNC   ( ST_Debug, INT32U, Debug, Lib_Database  );

/* -------------------------------------------------------------------------- */
/* external functions                                                         */
ST_Debug * Debug_Register  ( ST_Function_Table ** ,
                             char              *  );
int        Debug_Unregister( ST_Debug * );

#endif /* _DEBUG_H_ */