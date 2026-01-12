#include "sys_config.h"
#include "typesdef.h"
#include "list.h"
#include "dev.h"
#include "devid.h"
#include "osal/string.h"
#include "osal/semaphore.h"
#include "osal/mutex.h"
#include "osal/irq.h"
#include "osal/work.h"
#include "osal/sleep.h"
#include "osal/timer.h"
#include "hal/gpio.h"
#include "hal/uart.h"
#include "lib/common/common.h"
#include "lib/common/sysevt.h"
#include "lib/heap/sysheap.h"
#include "lib/syscfg/syscfg.h"
#include "lib/lmac/lmac.h"
#include "lib/lmac/lmac_def.h"
#include "lib/ble/ble_def.h"
#include "lib/ble/ble_demo.h"
#include "lib/ble/uble.h"
#include "lib/skb/skbpool.h"
#include "lib/atcmd/libatcmd.h"
#include "lib/bus/xmodem/xmodem.h"
#include "lib/net/skmonitor/skmonitor.h"
#include "lib/net/dhcpd/dhcpd.h"
#include "lib/net/uhttpd/uhttpd.h"
#include "lib/umac/ieee80211.h"
#include "lib/net/utils.h"
#include "lib/net/dhcpd/dhcpd.h"
#include "lwip/err.h"
#include "lwip/sockets.h"
#include "lwip/netdb.h"
#include "lwip/sys.h"
#include "lwip/ip_addr.h"
#include "lwip/tcpip.h"
#include "lwip/dns.h"
#include "netif/ethernetif.h"
#include "lwip/apps/netbiosns.h"
#include "lwip/ip4_nat.h"
#include "lwip/dns.h"
#include "syscfg.h"

extern int32 sys_ieee80211_event_pairled(uint8 ifidx, uint16 evt, uint32 param1, uint32 param2);

sysevt_hdl_res sys_event_hdl(uint32 event_id, uint32 data, uint32 priv)
{
    struct netif *nif;
    switch (event_id) {
        case SYS_EVENT(SYS_EVENT_WIFI, SYSEVT_WIFI_CONNECTTED):
            sys_status.wifi_connected = 1;
#if WIFI_STA_SUPPORT && SYS_NETWORK_SUPPORT
            if (sys_cfgs.wifi_mode == WIFI_MODE_STA && sys_cfgs.dhcpc_en) {
                sys_status.dhcpc_done = 0;
                dhcpd_stop(NULL);
                lwip_netif_set_dhcp2("w0", 1);
                os_printf("wifi connected, start dhcp client ...\r\n");
                {
                    struct ieee80211_bss_wpadata bss_data;
                    uint8_t bssid[6];
                    ieee80211_conf_get_bssid(WIFI_MODE_STA,bssid);
                    ieee80211_bss_get_wpadata((uint8_t*)bssid,IEEE80211_BAND_2GHZ,&bss_data);
                    int channel = ieee80211_conf_get_channel(WIFI_MODE_STA);
                    syscfg_save_AP_msg((uint8_t*)bssid,channel,&bss_data);
                }
            }
#endif
            break;

        case SYS_EVENT(SYS_EVENT_WIFI, SYSEVT_WIFI_DISCONNECT):
            sys_status.wifi_connected = 0;
            break;
#if SYS_NETWORK_SUPPORT
        case SYS_EVENT(SYS_EVENT_NETWORK, SYSEVT_LWIP_DHCPC_DONE):
            dhcpd_stop(NULL);
			nif = netif_find("w0");
            sys_status.dhcpc_done = 1;
            sys_status.dhcpc_result.ipaddr  = nif->ip_addr.addr;
            sys_status.dhcpc_result.netmask = nif->netmask.addr;
            sys_status.dhcpc_result.svrip   = 0;
            sys_status.dhcpc_result.router  = nif->gw.addr;
            sys_status.dhcpc_result.dns1    = (dns_getserver(0))->addr;
            sys_status.dhcpc_result.dns2    = (dns_getserver(1))->addr;
            os_printf("dhcp done, ip:"IPSTR", mask:"IPSTR", gw:"IPSTR"\r\n",
                      IP2STR_N(nif->ip_addr.addr),
                      IP2STR_N(nif->netmask.addr),
                      IP2STR_N(nif->gw.addr));
            break;
        case SYS_EVENT(SYS_EVENT_NETWORK, SYSEVT_GMAC_LINK_UP):
            if(sys_cfgs.dhcpc_en){
				lwip_netif_set_dhcp2("w0", 1);
            }
            break;
#endif
#if BLE_SUPPORT
        case SYS_EVENT(SYS_EVENT_BLE, SYSEVT_BLE_NETWORK_CONFIGURED):
            wpa_passphrase(sys_cfgs.ssid, sys_cfgs.passwd, sys_cfgs.psk);
            ieee80211_conf_set_ssid(WIFI_MODE_STA, sys_cfgs.ssid);
            ieee80211_conf_set_psk(WIFI_MODE_STA, sys_cfgs.psk);
            ieee80211_conf_set_keymgmt(WIFI_MODE_STA, sys_cfgs.key_mgmt);
            sys_cfgs.wifi_mode = WIFI_MODE_STA;
            syscfg_save();

            ieee80211_iface_stop(WIFI_MODE_AP);
            ieee80211_iface_stop(WIFI_MODE_STA);
            wificfg_flush(WIFI_MODE_STA);
            netdev_set_wifi_mode((struct netdev *)dev_get(HG_WIFI0_DEVID), WIFI_MODE_STA);
            ieee80211_iface_start(WIFI_MODE_STA);

            extern void *g_ops;
            struct lmac_ops *lops = (struct lmac_ops *)g_ops;
            struct bt_ops *bt_ops = (struct bt_ops *)lops->btops;
            ble_demo_stop(bt_ops);
            break;
#endif
    }
    return SYSEVT_CONTINUE;
}

int32 sys_ieee80211_event_cb(uint8 ifidx, uint16 evt, uint32 param1, uint32 param2)
{
    /*
        add other wifi event proc function at here.
        ....
    */

    switch (evt) {
        case IEEE80211_EVENT_CONNECTED:
            sys_status.wifi_status_code = 0;
            os_memcpy(sys_status.bssid, param1, 6);
            sys_status.channel = ieee80211_conf_get_channel(WIFI_MODE_STA);
            break;
		case IEEE80211_EVENT_DISCONNECTED:
			dhcpd_ip_inactive((uint8 *)param1);
            sys_status.channel = 0;
			break;
        case IEEE80211_EVENT_RSSI:
            sys_status.rssi = (int8)param1;
            break;
        case IEEE80211_EVENT_EVM:
            sys_status.evm = (int8)param1;
            break;
        case IEEE80211_EVENT_CONNECT_FAIL:
            sys_status.wifi_status_code = param1;
            break;
        case IEEE80211_EVENT_INTERFACE_ENABLE:
            sys_status.wifi_mode = param1;
            break;
        default:
            break;
    }
    return RET_OK;
}

