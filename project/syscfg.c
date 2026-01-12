#include "sys_config.h"
#include "typesdef.h"
#include "list.h"
#include "dev.h"
#include "devid.h"
#include "osal/string.h"
#include "osal/semaphore.h"
#include "osal/mutex.h"
#include "osal/irq.h"
#include "osal/task.h"
#include "osal/sleep.h"
#include "osal/timer.h"
#include "hal/gpio.h"
#include "hal/uart.h"
#include "hal/netdev.h"
#include "lib/common/common.h"
#include "lib/umac/ieee80211.h"
#include "lib/syscfg/syscfg.h"
#include "lib/atcmd/libatcmd.h"
#include "lwip/ip_addr.h"
#include "lwip/netdb.h"
#include "netif/ethernetif.h"
#include "osal/work.h"
#include "syscfg.h"

#define SYSCFG_WIFI_MODE(mode) ((mode) == WIFI_MODE_STA ? "sta" : ((mode) == WIFI_MODE_AP ? "ap" : "apsta"))

struct sys_config sys_cfgs = {
    .wifi_mode     = WIFI_MODE_STA,
    .channel       = 0,
    .key_mgmt      = WPA_KEY_MGMT_PSK,
    .dhcpc_en      = 1,
    .dhcpd_en      = 0,
    .dhcpd_startip = 0x6401A8C0,
    .dhcpd_endip   = 0xFE01A8C0,
    .dhcpd_lease_time = 3600,
    .dhcpd_router   = 0x6401A8C0,    
};

int32 syscfg_save(void)
{
    return syscfg_write(&sys_cfgs, sizeof(sys_cfgs));
}

void syscfg_save_AP_msg(uint8_t *bssid,uint8_t station_channel,struct ieee80211_bss_wpadata *bss_data)
{
    //原来参数一样,需要重新保存
    if(memcmp(bssid,sys_cfgs.bssid,6) == 0 && station_channel == sys_cfgs.station_channel && memcmp(bss_data,&sys_cfgs.bss_data,sizeof(struct ieee80211_bss_wpadata)) == 0)
    {
        return;
    }
    else
    {
        memcpy(sys_cfgs.bssid,bssid,6);
        sys_cfgs.station_channel = station_channel;
        memcpy(&sys_cfgs.bss_data,bss_data,sizeof(struct ieee80211_bss_wpadata));
        syscfg_save();
        return;
    }
}

void syscfg_set_default_val()
{
    sysctrl_efuse_mac_addr_calc(sys_cfgs.mac);
    os_strcpy(sys_cfgs.ssid, "mxd33022");
    os_strcpy(sys_cfgs.passwd, "12345678");
    wpa_passphrase(sys_cfgs.ssid, sys_cfgs.passwd, sys_cfgs.psk);
}

int32 wificfg_flush(uint8 ifidx)
{
    if(!sys_cfgs.dhcpc_en){
        ip_addr_t ipaddr, netmask, gw;
        ipaddr.addr  = sys_cfgs.ipaddr;
        netmask.addr = sys_cfgs.netmask;
        gw.addr      = sys_cfgs.gw_ip;
        lwip_netif_set_ip2("w0", &ipaddr, &netmask, &gw);
    }

    if(WIFI_MODE_STA == ifidx)
    {
        if(sys_cfgs.station_channel)
        {
            ieee80211_bss_add_manualAP(sys_cfgs.ssid,sys_cfgs.bssid,sys_cfgs.station_channel,IEEE80211_BAND_2GHZ,&sys_cfgs.bss_data);
        }
    }
    ieee80211_conf_set_mac(ifidx, sys_cfgs.mac);
    ieee80211_conf_set_hwmode(ifidx, sys_cfgs.wifi_hwmode);
    ieee80211_conf_set_ssid(ifidx, sys_cfgs.ssid);
    ieee80211_conf_set_keymgmt(ifidx, sys_cfgs.key_mgmt);
    ieee80211_conf_set_psk(ifidx, sys_cfgs.psk);
    ieee80211_conf_set_passwd(ifidx, sys_cfgs.passwd);
    if(ifidx == WIFI_MODE_AP){
        if(sys_cfgs.channel==0 && sys_status.channel){
            ieee80211_conf_set_channel(ifidx, sys_status.channel);
        }else{
            ieee80211_conf_set_channel(ifidx, sys_cfgs.channel);
        }
    }
    return 0;
}

void syscfg_dump()
{
    _os_printf("SYSCFG:\r\n");
    _os_printf("  mac:"MACSTR", bssid:"MACSTR"\r\n", MAC2STR(sys_cfgs.mac), MAC2STR(sys_cfgs.bssid));
    _os_printf("  mode:%s, bss_bw:%d, tx_mcs:%d, channel:%d\r\n", SYSCFG_WIFI_MODE(sys_cfgs.wifi_mode), sys_cfgs.bss_bw, sys_cfgs.tx_mcs, sys_cfgs.channel);
    _os_printf("  ssid:%s, passwd:%s, key_mgmt:0x%x\r\n", sys_cfgs.ssid, sys_cfgs.passwd, sys_cfgs.key_mgmt);
    _os_printf("  bss_max_idle:%d, beacon_int:%d, dtim_period:%d\r\n", 
        sys_cfgs.bss_max_idle, sys_cfgs.beacon_int, sys_cfgs.dtim_period);
    _os_printf("  dhcpc_en:%d, dhcpd_en:%d\n", sys_cfgs.dhcpc_en, sys_cfgs.dhcpd_en);
    _os_printf("  ipaddr:"IPSTR", netmask:"IPSTR", gw:"IPSTR"\n", 
        IP2STR_N(sys_cfgs.ipaddr), IP2STR_N(sys_cfgs.netmask), IP2STR_N(sys_cfgs.gw_ip));
    _os_printf("  dhcpd_startip:"IPSTR", dhcpd_endip:"IPSTR", dhcpd_lease_time:%d\n", 
        IP2STR_N(sys_cfgs.dhcpd_startip), IP2STR_N(sys_cfgs.dhcpd_endip), sys_cfgs.dhcpd_lease_time);
}

