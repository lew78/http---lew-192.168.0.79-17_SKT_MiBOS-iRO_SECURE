#include "common_header.h"
#include "agent_define.h"
#include "agent_common_header.h"
#include "agent.h"


/*////////////////////////////////////////////////////////////////////////////*/
/*////////////////////////////////////////////////////////////////////////////*/
/*////////////////////////////////////////////////////////////////////////////*/
/* -------------------------------------------------------------------------- */
/* Definition                                                                 */
#define LOCAL_AGENT_NAME  "LIBDatabase"
#define D_ITEM            D_LIB_DATABASE

/* -------------------------------------------------------------------------- */
// Local Function Define
static int Local_Start( ST_QUEUE **);
static int Local_Stop( void );

/* -------------------------------------------------------------------------- */
// External Function Define
int LIBDatabase_Setup( ST_QUEUE ** ppQueue)
{
	return Local_Start( ppQueue );
}

int LIBDatabase_Release( void )
{
	return Local_Stop( );
}

/* -------------------------------------------------------------------------- */
/* Debug                                                                      */
#define D_COM_CK   ( D_ITEM | D2_DEBUG | D1_L0     )
#define D_STS_UP   ( D_ITEM | D2_DEBUG | D1_L1     )
#define D_ANL_ID   ( D_ITEM | D2_DEBUG | D1_L2     )
#define D_TH_CK    ( D_ITEM | D2_DEBUG | D1_L3     )
#define D_SET_CTRL ( D_ITEM | D2_DEBUG | D1_L4     )
#define D_PRO_CK   ( D_ITEM | D2_DEBUG | D1_L5     )
#define D_DN_CK    ( D_ITEM | D2_DEBUG | D1_L6     )
#define D_POLL     ( D_ITEM | D2_DEBUG | D1_L7     )
#define D_TH_ALIVE ( D_ITEM | D2_DEBUG | D1_L13    )
#define D_TH       ( D_ITEM | D2_DEBUG | D1_THREAD )
#define D_INFO     ( D_ITEM | D2_INFO )
#define D_ERR      ( D_ITEM | D2_ERR  )
////////////////////////////////////////////////////////////////////////////////
////////////////////////////////////////////////////////////////////////////////
////////////////////////////////////////////////////////////////////////////////

////////////////////////////////////////////////////////////////////////////////
// Local variables
//#define WRCS_ProtocolCheck_DEBUG_USE
// Queue
static ST_QUEUE * s_pQueue = NULL;

/* -------------------------------------------------------------------------- */
// Internal Functions
/* -------------------------------------------------------------------------- */
static int Release( void )
{
	int nReturn = ERR_FAIL;

	nReturn = ERR_SUCCESS;

	return nReturn;
}

static int Init( ST_QUEUE ** ppQueue )
{
	int nReturn = ERR_FAIL;	
	
	// 1. Queue : Mandatory
	{
		if ( NULL == ppQueue || NULL == *ppQueue )
			goto __error_1;
		s_pQueue = *ppQueue;
	}
	
	nReturn = ERR_SUCCESS;

__finally:
	return nReturn;

__error_1:
    fw_dbgf( D_ERR, LOCAL_AGENT_NAME ": " "Queue is NULL. \n" );
    Release();
    goto __finally;
}

/* -------------------------------------------------------------------------- */
/* External Functions                                                         */
/* -------------------------------------------------------------------------- */
int Local_Start( ST_QUEUE ** ppQueue )
{
    int nReturn = ERR_FAIL;

    // Init
    if ( ERR_FAIL == Init( ppQueue ) )
        goto __error_1;

    nReturn = ERR_SUCCESS;

__finally:
    return nReturn;

__error_1:
    fw_dbgf( D_ERR, LOCAL_AGENT_NAME ": " "Init Error. \n" );
    goto __finally;
}

int Local_Stop( void )
{
    int nReturn = ERR_FAIL;
    
    if ( ERR_FAIL == ( nReturn = Release() ) )
        goto __error_1;

    nReturn = ERR_SUCCESS;

__finally:
    return nReturn;

__error_1:
    fw_dbgf( D_ERR, LOCAL_AGENT_NAME ": " "Failed to call the Release()\n" );
    goto __finally;
}

/*////////////////////////////////////////////////////////////////////////////*/
/*////////////////////////////////////////////////////////////////////////////*/
/* -------------------------------------------------------------------------- */
/* Implement                                                                  */
/* -------------------------------------------------------------------------- */
/*////////////////////////////////////////////////////////////////////////////*/
/*////////////////////////////////////////////////////////////////////////////*/

/* -------------------------------------------------------------------------- */
/* External Variables Definition                                              */



/* -------------------------------------------------------------------------- */
/* Local Variables Definition                                                 */



/* -------------------------------------------------------------------------- */
/* Local Functions Pre-Definition                                             */



/* -------------------------------------------------------------------------- */
/* Local Functions Definition                                                 */



/* -------------------------------------------------------------------------- */
/* External Functions Definition                                              */



