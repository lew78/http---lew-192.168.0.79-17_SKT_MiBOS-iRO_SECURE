#include "common_header.h"
#include "framework.h"
#include "queue.h"
#include "core_conf.h"
#include "debug.h"
#include "transport.h"
#include "agent_define.h"

#include "netmon.h"

#include <sys/socket.h>
#include <ifaddrs.h>
#include <net/if.h>
#include <netdb.h>
#include <netinet/in.h>
#include <linux/netlink.h>
#include <linux/rtnetlink.h>

/*////////////////////////////////////////////////////////////////////////////*/
/* Debug                                                                      */
#define D_TH_ALIVE ( D_INTERFACE | D2_DEBUG | D1_L13    )
#define D_TH       ( D_INTERFACE | D2_DEBUG | D1_THREAD )
#define D_FUNC     ( D_INTERFACE | D2_DEBUG | D1_FUNC   )
#define D_ERR      ( D_INTERFACE | D2_ERR  )

/*////////////////////////////////////////////////////////////////////////////*/
/* Define                                                                     */

/*////////////////////////////////////////////////////////////////////////////*/
/* Global Variables                                                           */

/*////////////////////////////////////////////////////////////////////////////*/
/* Local Variables                                                            */

/* Thread */
static int s_Is_Kill_Thread  = THREAD_KILL_OFF ;
static int s_Is_Alive_Thread = THREAD_ALIVE_OFF;

static pthread_t thread_id;

/* Framework Function Table */
static ST_Function_Table ** s_Framework_Function_Table = NULL;

/* -------------------------------------------------------------------------- */
/* Local Functions Define                                                     */
static void * Thread_Routine( void * );

/* -------------------------------------------------------------------------- */
/* Local Functions                                                            */
static void * Thread_Routine( void * arg )
{
	struct sockaddr_nl addr;
	int sock = 0;
	int len  = 0;
	char buffer[4096];
	
	struct nlmsghdr * nlh = NULL;
	
	int nLoop    = 0;
	int msg_type = 0;
	int options  = 0;

	ST_Function_Table * pFucTable   = NULL;
	ST_NOTIFY_FUNC    * pNotifyFunc = NULL;

	int nNotifyCount = 0;
	ST_Notify_Info Notify;

	fw_dbgf( D_TH, "Thread Start ( NETMON ) \n" );

	s_Is_Alive_Thread = THREAD_ALIVE_ON;

	if ((sock = socket(PF_NETLINK, SOCK_RAW, NETLINK_ROUTE)) == -1)
	{
		perror("Couldn't open NETLINK_ROUTE socket");
		return NULL;
	}

	/* Setup Non-Block */
    options = fcntl( sock, F_GETFL );
    options = ( options | O_NONBLOCK );
	fcntl( sock, F_SETFL, options);

	memset(&addr, 0, sizeof(addr));
	addr.nl_family = AF_NETLINK;
	addr.nl_groups = RTMGRP_LINK | RTMGRP_IPV4_ROUTE | RTMGRP_IPV6_ROUTE;

	if ( -1 == bind( sock, (struct sockaddr *)&addr, sizeof( addr ) ) )
	{
		perror("Couldn't bind");
		return NULL;
	}

	while ( THREAD_KILL_OFF == s_Is_Kill_Thread )
	{
		nlh = (struct nlmsghdr *)buffer;
		len = recv( sock, nlh, 4096, 0 );

		if ( 0 > len && ( errno == EINTR || errno == EAGAIN ) )
			sys_sleep( 200 );
		else if ( 0 == len )
			sys_sleep( 200 );

		if ( THREAD_KILL_ON == s_Is_Kill_Thread ) break;

		while ( ( NLMSG_OK( nlh, len ) ) && ( NLMSG_DONE != nlh->nlmsg_type ) )
		{
			if ( THREAD_KILL_ON == s_Is_Kill_Thread ) break;

			if ( NLMSG_DONE == nlh->nlmsg_type )
				break;
			else if ( NLMSG_NOOP == nlh->nlmsg_type )
			{
				nlh = NLMSG_NEXT(nlh, len);
				continue;
			}
			else if ( NLMSG_ERROR   == nlh->nlmsg_type || 
			          NLMSG_OVERRUN == nlh->nlmsg_type )
				break;

			msg_type = 0;
			
			if ( RTM_NEWROUTE == nlh->nlmsg_type )
			{
				// nosemgrep: kisa.kisa-c-null-dereference
				struct rtmsg *rtMsg = (struct rtmsg *)NLMSG_DATA(nlh);
				struct rtattr *rth = NULL;
				int rtl = 0;
				char name[IFNAMSIZ] = { 0, };
				struct ifaddrs *ifaddr;
				unsigned int data = 0;
				unsigned int netmask = 0;

				if ( NULL == rtMsg )
					goto __next_nlh;

				// nosemgrep: kisa.kisa-c-null-dereference
				rth = RTM_RTA(rtMsg);
				rtl = RTM_PAYLOAD(nlh);
				if ( NULL == rth )
					goto __next_nlh;

				if ( RT_TABLE_MAIN == rtMsg->rtm_table )
				{

#if 0 /* For Debug */
	fw_dbgfl(D_TH, "!! rtl       = %d, %d \n", rtl, RTA_OK(rth, rtl) );
	fw_dbgfl(D_TH, "!! seq num   = %d     \n", nlh->nlmsg_seq        );
	fw_dbgfl(D_TH, "!! rtm_table = %d     \n", rtMsg->rtm_table      );
#endif
					while (rtl && RTA_OK(rth, rtl))
					{
#if 0 /* For Debug */
	fw_dbgfl(D_TH, "!! rta_type = %d, RTA_OIF(%d),RTA_GATEWAY(%d), RTA_PREFSRC(%d)\n",
				   rth->rta_type, RTA_OIF, RTA_GATEWAY, RTA_PREFSRC);
#endif					
						switch (rth->rta_type)
						{
						case RTA_OIF:
							if ( NULL == if_indextoname( *(int *)RTA_DATA(rth), name ) )
								name[0] = '\0';
							break;
						case RTA_GATEWAY:
							data = *(unsigned int *)RTA_DATA( rth );
							msg_type = NOTIFY_COMMAND_GW;
							break;
						case RTA_PREFSRC:
							data = *(unsigned int *)RTA_DATA( rth );
							msg_type = NOTIFY_COMMAND_IP;
							break;
						}
					
						rth = RTA_NEXT(rth, rtl);
					}

					if ( '\0' == name[0] )
						goto __next_nlh;

					if ( -1 != getifaddrs( &ifaddr ) )
					{
						char buf[32];
						struct ifaddrs *ifa;
						
						for ( ifa = ifaddr; ifa != NULL; ifa = ifa->ifa_next )
						{
							if ( NULL == ifa->ifa_addr || NULL == ifa->ifa_name || NULL == ifa->ifa_netmask )
								continue;
							if ( strcmp( ifa->ifa_name, name ) )
								continue;
							if ( AF_INET != ifa->ifa_addr->sa_family )
								continue;

							getnameinfo( ifa->ifa_netmask          ,
							             sizeof(struct sockaddr_in),
							             buf                       ,
							             sizeof(buf)               ,
							             NULL                      ,
							             0                         ,
							             NI_NUMERICHOST            );
							netmask = inet_addr( buf );
#if 0 /* For Debug */
	printf( "netmask: %08x\r\n",netmask );
#endif
						}

						freeifaddrs(ifaddr);
					}
#ifdef NOTIFY_NETMON_AGENT
					pFucTable = s_Framework_Function_Table[NOTIFY_NETMON_AGENT];

					if ( NULL != pFucTable )
					{
						nNotifyCount = pFucTable->notify_count;
						pNotifyFunc = *pFucTable->p_notify;

						if ( NULL != pNotifyFunc )
						{
							for ( nLoop = 0; nLoop < nNotifyCount; nLoop++ )
							{
								if ( NOTIFY_COMMAND == pNotifyFunc[nLoop].notify_type )
								{
									Notify.status = ERR_SUCCESS | msg_type;
									Notify.ipaddr = data;
									snprintf(Notify.ifname, sizeof(Notify.ifname), "%s", name);
									Notify.netmask = netmask;
									pNotifyFunc[nLoop].func_notify( &Notify );
								}
							}
						}
					}
#endif
				}
			}
			else if ( RTM_NEWLINK == nlh->nlmsg_type )
			{
				// nosemgrep: kisa.kisa-c-null-dereference
				struct ifinfomsg *ifi = (struct ifinfomsg *)NLMSG_DATA( nlh );  
				int index = if_nametoindex("eth1");

				if ( NULL == ifi )
					goto __next_nlh;

				fw_dbgf( D_TH, "ifi_index = %d, index = %d\n", 
							   ifi->ifi_index, index );
				
				if(ifi->ifi_index == index)
				{
					fw_dbgf( D_TH, "NETLINK::ifi_index %d, eth1 index %d\n", 
								   ifi->ifi_index,index);
					fw_dbgf( D_TH, "NETLINK::Cable %s\n", 
						(ifi->ifi_flags & IFF_RUNNING) ? "plugged" : "pulled");
					if(ifi->ifi_flags & IFF_UP)
						fw_dbgf( D_TH, "NETLINK::%s\n", 
									   "IFF_UP Interface is running");
					else
						fw_dbgf( D_TH, "NETLINK::%s\n",
									   "IFF_UP Interface is not running");
					
					if(ifi->ifi_flags & IFF_RUNNING)
					{
/*
						if dhcp
							system_cmd("/etc/init.d/S81dhcp-client renew");
						else {
							if(ifi->ifi_flags & IFF_UP)
								set static ip
							 else
								ifconfig eth1 up
						}
*/
#ifdef NOTIFY_NETMON_AGENT
						pFucTable = s_Framework_Function_Table[NOTIFY_NETMON_AGENT];

						if ( NULL != pFucTable )
						{
							nNotifyCount = pFucTable->notify_count;			
							pNotifyFunc = *pFucTable->p_notify;		

							if ( NULL != pNotifyFunc )
							{
								for ( nLoop = 0; nLoop < nNotifyCount; nLoop++ )
								{
									if ( NOTIFY_COMMAND == pNotifyFunc[nLoop].notify_type )
									{
										Notify.status = ERR_SUCCESS | NOTIFY_COMMAND_LINK;
										pNotifyFunc[nLoop].func_notify( &Notify );
									}
								}
							}
						}
#endif
					}
				}
            }

__next_nlh:
			nlh = NLMSG_NEXT(nlh, len);
		}
	}

	close(sock);

	s_Is_Alive_Thread = THREAD_ALIVE_OFF;

	fw_dbgf( D_TH, "Thread Closed ( NETMON ) \n" );
	
	return NULL;
}

/* -------------------------------------------------------------------------- */
/* Global Functions                                                           */
int NETMON_Start( ST_Function_Table ** func_table )
{
	int nReturn = ERR_FAIL;

	pthread_attr_t attr;

	s_Framework_Function_Table = func_table;

	/* Thread Create */
	if( 0 != pthread_attr_init( &attr ) )
	{
		fw_dbgf( D_ERR, "Failed to call pthread_attr_init \n" );

		goto __error_1;	
	}

	if( 0 != pthread_attr_setdetachstate( &attr, PTHREAD_CREATE_DETACHED ) ) 
	{
		fw_dbgf( D_ERR, "Failed to call pthread_attr_setdetachstate \n" );
		
		goto __error_2;	
	}

	if( 0 != pthread_create( &thread_id                        , 
                             &attr                             ,
                             &Thread_Routine                   ,
                             (void*)s_Framework_Function_Table ) )
	{
		fw_dbgf( D_ERR, "Failed to call pthread_create "
						"for Thread_Routine thread. \n" );
		
		goto __error_2;	
	}

	pthread_attr_destroy( &attr );

	nReturn = ERR_SUCCESS;

	fw_dbgf( D_FUNC, "Init - Success \n" );

__finally:
	return nReturn;

__error_2:
	pthread_attr_destroy( &attr );
__error_1:
	goto __finally;
}

int NETMON_Stop( void )
{
	int nReturn = ERR_FAIL;

	int nLoop = 100;

	/* Notify to stop */
	s_Is_Kill_Thread = THREAD_KILL_ON;

	do
	{
		if ( THREAD_ALIVE_OFF == s_Is_Alive_Thread )
			break;

		sys_sleep( 50 );

	} while ( --nLoop );

	fw_dbgf( D_FUNC, "End. \n" );
		
	nReturn = ERR_SUCCESS;

	return nReturn;
}

int NETMON_Stop_Signal( void )
{
	/* Notify to stop */
	s_Is_Kill_Thread = THREAD_KILL_ON;

	return ERR_SUCCESS;
}
