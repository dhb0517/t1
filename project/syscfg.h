#ifndef _PROJECT_SYSCFG_H_
#define _PROJECT_SYSCFG_H_
#include "lib/umac/ieee80211.h"
enum WIFI_WORK_MODE {
    WIFI_MODE_NONE = 0,
    WIFI_MODE_STA,
    WIFI_MODE_AP,
    WIFI_MODE_APSTA,
};

struct system_status {
    uint32 dhcpc_done: 1,
           wifi_connected: 1,
           dbg_heap: 1,
           dbg_top: 2,
           dbg_lmac: 1,
           dbg_umac: 1,
           dbg_irq:1,
           reset_wdt: 1,
           upgrading: 1;
    int8   rssi;
    int8   evm;
    uint8  channel;
    uint8  bssid[6];
    uint8  wifi_mode;
    uint8  wifi_status_code;
    struct {
        uint32 ipaddr, netmask, svrip, router, dns1, dns2;
    } dhcpc_result;
};

struct sys_config {
    uint16 magic_num, crc;
    uint16 size, rev1, rev2, rev3;
    ///////////////////////////////////////

    uint8  wifi_mode, bss_bw, tx_mcs, channel;
    uint8  bssid[6], mac[6];
    uint8  ssid[SSID_MAX_LEN+1];
    uint8  psk[32];
    char   passwd[PASSWD_MAX_LEN+1];
    uint16 bss_max_idle, beacon_int;
    uint16 ack_tmo, dtim_period;
    uint32 key_mgmt;

    uint32 dhcpc_en:1, dhcpd_en:1, use4addr:1, cfg_init:1, ap_hide:1, xxxxxx: 27;
    uint32 ipaddr, netmask, gw_ip;
    uint32 dhcpd_startip, dhcpd_endip, dhcpd_lease_time;
    uint8  ble_pair_status, max_stacnt;

    uint32 uart_baudrate;
    uint8  uart_databits;
    uint8  uart_stopbits;
    uint8  uart_parity;
    uint8  uart_flowcontrol;

    uint8  wifi_hwmode, sntp_enable, r2;

    uint32 sntp_interval;
    int32  sntp_tz;
    uint8  sntp_server[32];
	
	uint32 dhcpd_dns1, dhcpd_dns2, dhcpd_router;

    //快速连接参数
    struct ieee80211_bss_wpadata bss_data;
    uint8  station_channel;

    /*************************************/
    /* add customer parameters from here */
};

extern struct sys_config sys_cfgs;
extern struct system_status sys_status;

void syscfg_set_default_val(void);
int32 wificfg_flush(uint8 ifidx);
void syscfg_dump(void);
void syscfg_save_AP_msg(uint8_t *bssid,uint8_t station_channel,struct ieee80211_bss_wpadata *bss_data);

#endif

