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
#include "lib/ble/ble_def.h"
#include "lib/skb/skbpool.h"
#include "lib/atcmd/libatcmd.h"
#include "lib/bus/xmodem/xmodem.h"
#include "lib/net/skmonitor/skmonitor.h"
#include "lib/net/dhcpd/dhcpd.h"
#include "lib/net/uhttpd/uhttpd.h"
#include "lib/umac/ieee80211.h"
#include "lib/net/utils.h"
#include "lib/common/atcmd.h"

#include "lwip/err.h"
#include "lwip/sockets.h"
#include "lwip/netdb.h"
#include "lwip/sys.h"
#include "lwip/ip_addr.h"
#include "lwip/tcpip.h"
#include "netif/ethernetif.h"
#include "atcmd.h"

#include "app/examples/examples.h"


#include "aliyun_demo.h"
#include "syscfg.h"

static struct os_work   main_wk;
struct system_status    sys_status;
extern uint32 srampool_start;
extern uint32 srampool_end;
void *g_ops = NULL;

extern void sys_iot_atcmd_init(void);
extern int32 sys_ieee80211_event_cb(uint8 ifidx, uint16 evt, uint32 param1, uint32 param2);
extern sysevt_hdl_res sys_event_hdl(uint32 event_id, uint32 data, uint32 priv);


__init static void sys_cfg_load(void)
{
    if (syscfg_init(&sys_cfgs, sizeof(sys_cfgs)) == RET_OK) {
        return;
    }

    os_printf("use default params.\r\n");
    syscfg_set_default_val();
    syscfg_save();
}


__init static void sys_lmac_init(void *ops)
{
    int32 ret;
    struct lmac_acs_ctl acs_ctl;

    sys_status.channel = sys_cfgs.channel;
    if (sys_cfgs.channel == 0 && sys_cfgs.wifi_mode == WIFI_MODE_AP) {
        acs_ctl.enable     = 1;
        acs_ctl.scan_ms    = WIFI_ACS_SCAN_TIME;;
        acs_ctl.chn_bitmap = WIFI_ACS_CHAN_LISTS;
        ret = lmac_start_acs(ops, &acs_ctl, 1);  //阻塞式扫描
        if (ret != RET_ERR) {
            sys_status.channel = ret;
        }
    }
#if WIFI_FEM_CHIP != LMAC_FEM_NONE
    lmac_set_fem(ops, WIFI_FEM_CHIP);   //初始化FEM之后，不能进行RF档位选择！
#endif
#if WIFI_MODULE_80211W_EN
    lmac_bgn_module_80211w_init(ops);
#endif
    lmac_set_rts(ops, WIFI_RTS_THRESHOLD);
    lmac_set_retry_cnt(ops, WIFI_TX_MAX_RETRY, WIFI_RTS_MAX_RETRY);
    lmac_set_txpower(ops, WIFI_TX_MAX_POWER);
    lmac_set_supp_rate(ops, WIFI_TX_SUPP_RATE);
    lmac_set_max_sta_cnt(ops, WIFI_MAX_STA_CNT);
    lmac_set_mcast_dup_txcnt(ops, WIFI_MULICAST_RETRY);
    lmac_set_max_ps_frame(ops, WIFI_MAX_PS_CNT);
    lmac_set_tx_duty_cycle(ops, WIFI_TX_DUTY_CYCLE);
#if WIFI_SSID_FILTER_EN
    lmac_set_ssid_filter(ops, sys_cfgs.ssid, strlen(sys_cfgs.ssid));
#endif
#if WIFI_PREVENT_PS_MODE_EN
    lmac_set_prevent_ps_mode(ops, WIFI_PREVENT_PS_MODE_EN);
#endif

#if (WIFI_FEM_CHIP == LMAC_FEM_GSR2701) || (WIFI_FEM_CHIP == LMAC_FEM_KCT8227D) || (WIFI_FEM_CHIP == LMAC_FEM_GSR2701_5V)
    uint8 gain_table[] = {
        96, 96, 96, 96, 88, 88, 64, 64,         // NON HT OFDM
        96, 96, 96, 88, 88, 64, 64, 64,         // HT
        64, 64, 64, 64,                         // DSSS
    };
#else
    uint8 gain_table[] = {
        125, 125, 105, 100, 85, 85, 64, 64,     // NON HT OFDM
        125, 105, 105, 85,  85, 64, 64, 64,     // HT
        80,  80,  80,  80,                      // DSSS
    };
#endif
    lmac_set_tx_modulation_gain(ops, gain_table, sizeof(gain_table));
    lmac_set_temperature_compesate_en(ops, WIFI_TEMPERATURE_COMPESATE_EN);

#if WIFI_HIGH_PRIORITY_TX_MODE_EN
    struct lmac_txq_param txq_max;
    struct lmac_txq_param txq_min;

    txq_max.aifs   = 0xFF;                  //不限制aifs
    txq_max.txop   = 0xFFFF;                //不限制txop
    txq_max.cw_min = 1;                     //cwmin最大值。如果觉得冲突太厉害，可以改成3
    txq_max.cw_max = 3;                     //cwmax最大值。如果觉得冲突太厉害，可以改成7
    lmac_set_edca_max(ops, &txq_max);
    lmac_set_tx_edca_slot_time(ops, 6);     //6us是其他客户推荐的值
    lmac_set_nav_max(ops, 0);               //完全关闭NAV功能

    txq_min.aifs   = 0;
    txq_min.txop   = 100;                   //txop最小值限制为100
    txq_min.cw_min = 0;
    txq_min.cw_max = 0;
    lmac_set_edca_min(ops, &txq_min);
#endif
}

__init static void sys_wifi_ap_init(void)
{
    ieee80211_iface_create_ap(WIFI_MODE_AP, IEEE80211_BAND_2GHZ);
    if (sys_cfgs.wifi_mode == WIFI_MODE_AP || sys_cfgs.wifi_mode == WIFI_MODE_APSTA) {
        wificfg_flush(WIFI_MODE_AP);
        ieee80211_iface_start(WIFI_MODE_AP);
    }
}

__init static void sys_wifi_sta_init(void)
{
    ieee80211_iface_create_sta(WIFI_MODE_STA, IEEE80211_BAND_2GHZ);
    if (sys_cfgs.wifi_mode == WIFI_MODE_STA || sys_cfgs.wifi_mode == WIFI_MODE_APSTA) {
        wificfg_flush(WIFI_MODE_STA);
        //ieee80211_conf_set_use4addr(WIFI_MODE_STA, (sys_cfgs.wifi_mode == WIFI_MODE_APSTA));
        //ieee80211_conf_stabr_table(WIFI_MODE_STA, 256, 10 * 60);
        ieee80211_iface_start(WIFI_MODE_STA);
    }
}

__init static void sys_wifi_test_mode_init(void *ops)
{
    uint8 default_gain_table[] = {          //gain默认值
        64, 64, 64, 64, 64, 64, 64, 64,     //OFDM
        64, 64, 64, 64, 64, 64, 64, 64,     //HT
        64, 64, 64, 64,                     //DSSS
    };

#if WIFI_FEM_CHIP != LMAC_FEM_NONE
    lmac_set_fem(ops, WIFI_FEM_CHIP);   //初始化FEM之后，不能进行RF档位选择！
#endif
    lmac_set_tx_modulation_gain(ops, default_gain_table, sizeof(default_gain_table));
}

__init static void sys_wifi_init(void)
{
    struct lmac_init_param lparam;
    struct ieee80211_initparam param;

#if DCDC_EN
    pmu_dcdc_open();
#endif

    skbpool_init(SKB_POOL_ADDR, (uint32)SKB_POOL_SIZE, 80, 0);

    lparam.rxbuf      = WIFI_RX_BUFF_ADDR;
    lparam.rxbuf_size = WIFI_RX_BUFF_SIZE;
    g_ops = lmac_bgn_init(&lparam);
#ifdef CONFIG_SLEEP
	void *bgn_dsleep_init(void *ops);
    bgn_dsleep_init(g_ops);
#endif
    // enter wifi test mode
    if(system_is_wifi_test_mode()) {
        sys_wifi_test_mode_init(g_ops);
        return;
    }
    sys_lmac_init(g_ops);

#if BLE_SUPPORT
    ble_ll_init(g_ops);
#endif

#if WPA_CRYPTO_OPS
#ifdef CONFIG_SAE
    ieee80211_crypto_bignum_support();
    ieee80211_crypto_ec_support();
#endif

#ifdef CONFIG_OWE
    ieee80211_crypto_ecdh_support();
#endif
    
#ifdef CONFIG_WPS
    ieee80211_crypto_aes_support();
#endif
#endif

    os_memset(&param, 0, sizeof(param));
    param.vif_maxcnt = 4;
    param.sta_maxcnt = 8;
    param.bss_maxcnt = 32;
    param.bss_lifetime = 300; //300 seconds
    param.evt_cb = sys_ieee80211_event_cb;
    ieee80211_init(&param);
    ieee80211_support_txw80x(g_ops);

#if WIFI_AP_SUPPORT
    sys_wifi_ap_init();
#endif

#if WIFI_STA_SUPPORT
    sys_wifi_sta_init();
#endif

    netdev_set_wifi_mode((struct netdev *)dev_get(HG_WIFI0_DEVID), sys_cfgs.wifi_mode);
}

__init static void sys_network_wifi_init(void)
{
    ip_addr_t ipaddr, netmask, gw;
    struct netdev *ndev = (struct netdev *)dev_get(HG_WIFI0_DEVID);
    if (ndev) {
        ipaddr.addr  = sys_cfgs.ipaddr;
        netmask.addr = sys_cfgs.netmask;
        gw.addr      = sys_cfgs.gw_ip;
        lwip_netif_add(ndev, "w0", &ipaddr, &netmask, &gw);
        lwip_netif_set_default(ndev);
        os_printf("add w0 interface! "IPSTR","IPSTR","IPSTR"\r\n", IP2STR_N(ipaddr.addr), IP2STR_N(netmask.addr), IP2STR_N(gw.addr));
        if (sys_cfgs.dhcpc_en) {
            sys_status.dhcpc_done = 0;
            lwip_netif_set_dhcp2("w0", 1);
            os_printf("start dhcp client on w0 ...\r\n");
        }
    }
}

__init static void sys_network_init(void)
{
    tcpip_init(NULL, NULL);
    sock_monitor_init();
    sys_network_wifi_init();
    sys_status.dhcpc_result.ipaddr  = sys_cfgs.ipaddr;
    sys_status.dhcpc_result.netmask = sys_cfgs.netmask;
    sys_status.dhcpc_result.router  = sys_cfgs.gw_ip;
}

__init static void sys_dhcpd_start()
{
    struct dhcpd_param param;

    if (sys_cfgs.dhcpd_en) {
        os_memset(&param, 0, sizeof(param));
        param.start_ip   = sys_cfgs.dhcpd_startip;
        param.end_ip     = sys_cfgs.dhcpd_endip;
        param.netmask    = sys_cfgs.netmask;
        param.lease_time = sys_cfgs.dhcpd_lease_time;
        param.dns1       = sys_cfgs.ipaddr;
        param.dns2       = sys_cfgs.ipaddr;
        param.router     = sys_cfgs.ipaddr;
        if (dhcpd_start("w0", &param)) {
            os_printf("dhcpd start error\r\n");
        }
    }
}

__init static void sys_app_init(void)
{
#if SYS_APP_DHCPD
    sys_dhcpd_start();
#endif

#if SYS_APP_SNTP
    sntp_client_init("ntp.aliyun.com", 60);
#endif

#if SYS_APP_ALIYUN
    aliyun_main_init(lwip_netif_get_ip2("w0").addr);
#endif

#if USB_EN
#if USB_HOST_EN
	hg_usbh_register(HG_USB_HOST_CONTROLLER_DEVID);
#else
    rt_usbd_class_list_init();
    rt_usbd_vcom_class_register();
    hg_usbd_register(HG_USB_DEV_CONTROLLER_DEVID);
#endif
#endif
    /*
        ...
    */
}

static void sys_dhcpc_check(void)
{
    static uint8 detect_interval = 0;
    if (sys_status.wifi_connected && sys_cfgs.dhcpc_en && !sys_status.dhcpc_done) {
        if(detect_interval++ > 6){
            lwip_netif_set_dhcp2("w0", 1);
            //os_printf(KERN_NOTICE"start dhcpc on %s ...\r\n", dhcp_if);
            detect_interval = 0;
        }
    }
}


static void sys_dbginfo_print(void)
{
    static uint32 _print_buf[128];
    static int8  print_interval = 0;
    if (print_interval++ >= 5) {
        if (sys_status.dbg_top) {
            cpu_loading_print(sys_status.dbg_top == 2, (struct os_task_info *)_print_buf, sizeof(_print_buf)/sizeof(struct os_task_info));
        }
        
        if (sys_status.dbg_heap) {
            sysheap_status(&sram_heap, (uint32 *)_print_buf, sizeof(_print_buf)/4, 0);
#ifdef PSRAM_HEAP
            sysheap_status(&psram_heap, (uint32 *)_print_buf, sizeof(_print_buf)/4, 0);
#endif
            skbpool_status((uint32 *)_print_buf, sizeof(_print_buf)/4, 0);
        }

        if (sys_status.dbg_umac) {
            ieee80211_status((uint8 *)_print_buf, sizeof(_print_buf));
        }

#if SYS_APP_SNTP
        do {
            struct timeval tv;
            gettimeofday(&tv, 0);
            tv.tv_sec  += 8 * 3600; //时区
            os_printf("system time: %s\r\n", ctime((const time_t *)&tv.tv_sec));
        } while (0);
#endif
        print_interval= 0;
    }
}

static int32 sys_main_loop(struct os_work *work)
{
    sys_dbginfo_print();

#if SYS_NETWORK_SUPPORT
    sys_dhcpc_check();
#endif

    /*
        ....
    */

    /*run again after 1000 ms.*/
    os_run_work_delay(&main_wk, 1000);
    return 0;
}


#ifndef EXAMPLES
__init int main(void)
{
    mcu_watchdog_timeout(5);
    sys_cfg_load();
    sys_event_init(32);
    sys_event_take(0xffffffff, sys_event_hdl, 0);
    sys_atcmd_init();
    sys_wifi_init();
    // enter wifi test mode
    if(system_is_wifi_test_mode()) {
        system_reboot_normal_mode();
    } else {
        sys_network_init();
        sys_app_init();
        OS_WORK_INIT(&main_wk, sys_main_loop, 0);
        os_run_work_delay(&main_wk, 1000);
    }
    pmu_clr_deadcode_pending();
    return 0;
}
#else

struct os_task examples_task;
void examples_main(void)
{
    examples();
}

int main(void)
{
    OS_TASK_INIT("EXAMPLES", &examples_task, examples_main, NULL, OS_TASK_PRIORITY_NORMAL, 1024);
    OS_WORK_INIT(&main_wk, sys_main_loop, 0);
    os_run_work_delay(&main_wk, 1000);

}
#endif


