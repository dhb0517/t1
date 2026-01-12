#include "sys_config.h"
#include "basic_include.h"
#include "lib/common/common.h"
#include "lib/common/sysevt.h"
#include "lib/heap/sysheap.h"
#include "lib/syscfg/syscfg.h"
#include "lib/lmac/lmac.h"
#include "lib/skb/skbpool.h"
#include "lib/atcmd/libatcmd.h"
#include "lib/atcmd/iot_atcmd.h"
#include "lib/common/atcmd.h"
#include "lib/bus/xmodem/xmodem.h"
#include "lib/net/skmonitor/skmonitor.h"
#include "lib/net/dhcpd/dhcpd.h"
#include "lib/umac/ieee80211.h"
#include "lwip/err.h"
#include "lwip/sockets.h"
#include "lwip/netdb.h"
#include "lwip/sys.h"
#include "lwip/ip_addr.h"
#include "lwip/tcpip.h"
#include "netif/ethernetif.h"
#include "syscfg.h"

#if SYS_IOT_ATCMD
struct iot_atcmd_mgr *iot_atcmd;
static int32 sys_iot_atcmd_dumplink()
{
    int32 i = 0;

    os_printf("LINK MAX:%d\r\n", iot_atcmd->link_max);
    for (i = 0; i < ATCMD_LINK_MAX; i++) {
        if (iot_atcmd->links[i].sock == -1) {
            os_printf("  link %d, idle\r\n", i);
        } else {
            if (iot_atcmd->links[i].svr) {
                os_printf("  link %d, SERVER, %d connections\r\n", i, iot_atcmd->links[i].connection_cnt);
            } else {
                os_printf("  link %d, %s, remote:%s,%d\r\n", i,
                          iot_atcmd->links[i].type == SOCK_STREAM ? "TCP" : "UDP",
                          inet_ntoa(iot_atcmd->links[i].remote_ip), iot_atcmd->links[i].remote_port);
            }
        }
    }
    return 0;
}
#endif

static int32 sys_atcmd_sysdbg(const char *cmd, char *argv[], uint32 argc)
{
    extern struct system_status sys_status;
    char *arg = argv[0];
    if (argc == 2) {
        if (os_strcasecmp(arg, "heap") == 0) {
            sys_status.dbg_heap = (os_atoi(argv[1]) == 1);
        }
        if (os_strcasecmp(arg, "top") == 0) {
            sys_status.dbg_top = os_atoi(argv[1]);
        }
        if (os_strcasecmp(arg, "umac") == 0) {
            sys_status.dbg_umac = (os_atoi(argv[1]) == 1);
        }
        if (os_strcasecmp(arg, "irq") == 0) {
            sys_status.dbg_irq = (os_atoi(argv[1]) == 1);
        }
        return ATCMD_RESULT_OK;
    } else {
        return ATCMD_RESULT_ERR;
    }
}

static const struct hgic_atcmd static_atcmds[] = {
    { "AT+RST", sys_atcmd_reset },
    { "AT+GOTOBOOT", sys_atcmd_goto_boot},
    { "AT+SYSDBG", sys_atcmd_sysdbg },
    { "AT+JTAG", sys_atcmd_jtag },
    { "AT+SYSCFG", sys_syscfg_dump_hdl },
    { "AT+FWUPG", xmodem_fwupgrade_hdl },
    { "AT+REBOOT_TEST", sys_wifi_atcmd_reboot_test_mode },
    //{ "AT+BLENC", sys_ble_atcmd_blenc },
    { "AT+PING", sys_atcmd_ping },
    { "AT+IPERF2", sys_atcmd_iperf2},

    /*TESTMODE ATCMD*/
    { "AT+BSS_BW", atcmd_bss_bw_hdl },
    { "AT+CCA", at_cmd_cca_hdl },
    { "AT+CFG_RX_AGC", at_cmd_cfg_rx_agc_hdl },
    { "AT+CLR_RX_CNT", atcmd_rx_cnt_clr_hdl },
    { "AT+DBG_LEVEL", atcmd_dbg_level_hdl },
    { "AT+EDCA_AIFS", atcmd_edca_aifs_hdl },
    { "AT+EDCA_CW", atcmd_edca_cw_hdl },
    { "AT+EDCA_TXOP", atcmd_edca_txop_hdl },
//   { "AT+FCC", atcmd_fcc_hdl },
    { "AT+TX_FRM_TYPE", atcmd_tx_frm_type_hdl },
    { "AT+TX_GAIN", atcmd_tx_gain_hdl },
    { "AT+GET_RX_CNT", atcmd_rx_cnt_get_hdl },
    { "AT+LO_FREQ", atcmd_lo_freq_hdl },
    { "AT+MAC_ADDR", atcmd_mac_addr_hdl },
    { "AT+PRINT_PERIOD", atcmd_lmac_print_period_hdl },
    { "AT+REG_RD", atcmd_reg_rd_hdl },
    { "AT+REG_WT", atcmd_reg_wt_hdl },
    { "AT+SET_XOSC", atcmd_set_xosc_hdl },
    { "AT+SET_TX_DPD_GAIN", atcmd_set_tx_dpd_gain_hdl },
    { "AT+TEST_START", atcmd_test_start_hdl },
    { "AT+TEST_ADDR", atcmd_test_addr_hdl },
    { "AT+TEMP_EN", atcmd_temp_en_hdl },
    { "AT+TX_CONT", atcmd_tx_cont_hdl },
    { "AT+TX_DELAY", atcmd_tx_delay_hdl },
    { "AT+TX_MCS", atcmd_tx_mcs_hdl },
//    { "AT+TX_PROBE", atcmd_tx_probe_hdl },
#ifdef CONFIG_SLEEP
    { "AT+SLEEP_DBG", atcmd_sleep_dbg_hdl },
    { "AT+SLEEP", atcmd_sleep_hdl },
    { "AT+DTIM", atcmd_dtim_hdl },
#endif
//    { "AT+TX_DUTY_CYCLE", atcmd_tx_duty_cycle_hdl },
//    { "AT+BSS_SCAN", atcmd_bss_scan_hdl },
    { "AT+TX_PHA_AMP", atcmd_tx_pha_amp_hdl },
//    { "AT+TX_PWR_SUPER", atcmd_tx_pwr_super_hdl },
    { "AT+TX_START", atcmd_tx_start_hdl },
    { "AT+TX_STEP", atcmd_tx_step_hdl },
    { "AT+TX_TRIG", atcmd_tx_trig_hdl },
    { "AT+TX_TYPE", atcmd_tx_type_hdl },
    { "AT+WAVE_DUMP", atcmd_wave_dump_hdl },
    { "AT+WRITE_MAC_ADDR", atcmd_write_mac_addr_hdl },
    { "AT+WRITE_TX_DPD_GAIN", atcmd_write_tx_dpd_gain_hdl },
    { "AT+WRITE_XOSC", atcmd_write_xosc_hdl },
//    { "AT+DUP_FILTER", atcmd_dup_filter_hdl },
//   { "AT+RX_REORDER", atcmd_rx_reorder_hdl },
    { "AT+CCA_CERT", atcmd_set_cca_cert_hdl },
    { "AT+SRRC", atcmd_set_srrc_hdl},

    { "AT+SSID", sys_wifi_atcmd_set_ssid},
    { "AT+KEY", sys_wifi_atcmd_set_key },
    { "AT+ENCRYPT", sys_wifi_atcmd_set_encrypt },
    { "AT+WIFIMODE", sys_wifi_atcmd_set_wifimode },
    { "AT+CHANNEL", sys_wifi_atcmd_set_channel },
    { "AT+APHIDE", sys_wifi_atcmd_aphide },
    { "AT+SCAN", sys_wifi_atcmd_scan },
    { "AT+PAIR", sys_wifi_atcmd_pair },
    { "AT+HWMODE", sys_wifi_atcmd_hwmode },

#if SYS_IOT_ATCMD /*Iot App ATCMD*/
    { "AT", atcmd_TEST},
    { "AT+RST", atcmd_RESET},
    { "AT+GMR", atcmd_GMR},
    //{ "AT+GSLP", atcmd_GSLP},
    //{ "ATE", atcmd_ATE},
    { "AT+RESTORE", atcmd_RESTOR},
    { "AT+UART_CUR", atcmd_UART_CUR},
    { "AT+UART_DEF", atcmd_UART_DEF},
    //{ "AT+SLEEP", atcmd_SLEEP},
    //{ "AT+WAKEUPGPIO", atcmd_WAKEUPGPIO},
    //{ "AT+RFPOWER", atcmd_RFPOWER},
    //{ "AT+RFVDD", atcmd_RFVDD},
    //{ "AT+SYSRAM", atcmd_SYSRAM},
    //{ "AT+SYSADC", atcmd_SYSADC},
    //{ "AT+SYSIOSETCFG", atcmd_SYSIOSETCFG},
    //{ "AT+SYSIOGETCFG", atcmd_SYSIOGETCFG},
    //{ "AT+SYSGPIODIR", atcmd_SYSGPIODIR},
    //{ "AT+SYSGPIOWRITE", atcmd_SYSGPIOWRITE},
    //{ "AT+SYSGPIOREAD", atcmd_SYSGPIOREAD},

    { "AT+DUMPLINK", sys_iot_atcmd_dumplink},
    //{ "AT+CIPSTATUS", atcmd_CIPSTATUS},
    //{ "AT+CIPDOMAIN", atcmd_CIPDOMAIN},
    { "AT+CIPSTART", atcmd_CIPSTART},
    //{ "AT+CIPSSLSIZE", atcmd_CIPSSLSIZE},
    //{ "AT+CIPSSLCCONF", atcmd_CIPSSLCCONF},
    { "AT+CIPSEND", atcmd_CIPSEND},
    //{ "AT+CIPSENDEX", atcmd_CIPSENDEX},
    //{ "AT+CIPSENDBUF", atcmd_CIPSENDBUF},
    //{ "AT+CIPBUFRESET", atcmd_CIPBUFRESET},
    //{ "AT+CIPBUFSTATUS", atcmd_CIPBUFSTATUS},
    //{ "AT+CIPCHECKSEQ", atcmd_CIPCHECKSEQ},
    { "AT+CIPCLOSE", atcmd_CIPCLOSE},
    { "AT+CIFSR", atcmd_CIFSR},
    { "AT+CIPMUX", atcmd_CIPMUX},
    { "AT+CIPSERVER", atcmd_CIPSERVER},
    { "AT+CIPSERVERMAXCONN", atcmd_CIPSERVERMAXCONN},
    { "AT+CIPMODE", atcmd_CIPMODE},
    //{ "AT+SAVETRANSLINK", atcmd_SAVETRANSLINK},
    //{ "AT+CIPSTO", atcmd_CIPSTO},
    //{ "AT+PING", atcmd_PING},
    //{ "AT+CIUPDATE", atcmd_CIUPDATE},
    //{ "AT+CIPDINFO", atcmd_CIPDINFO},
    { "AT+CIPRECVMODE", atcmd_CIPRECVMODE},
    { "AT+CIPRECVDATA", atcmd_CIPRECVDATA},
    //{ "AT+CIPRECVLEN", atcmd_CIPRECVLEN},
    //{ "AT+CIPSNTPCFG", atcmd_CIPSNTPCFG},
    //{ "AT+CIPSNTPTIME", atcmd_CIPSNTPTIME},
    //{ "AT+CIPDNS_CUR", atcmd_CIPDNS_CUR},
    //{ "AT+CIPDNS_DEF", atcmd_CIPDNS_DEF},

    { "AT+CWJAP", atcmd_CWJAP},
    { "AT+CWMODE", atcmd_CWMODE},
    //{ "AT+CWJAP_CUR", atcmd_CWJAP_CUR},
    //{ "AT+CWJAP_DEF", atcmd_CWJAP_DEF},
    //{ "AT+CWLAPOPT", atcmd_CWLAPOPT},
    //{ "AT+CWLAP", atcmd_CWLAP},
    //{ "AT+CWQAP", atcmd_CWQAP},
    //{ "AT+CWSAP_CUR", atcmd_CWSAP_CUR},
    //{ "AT+CWSAP_DEF", atcmd_CWSAP_DEF},
    //{ "AT+CWLIF", atcmd_CWLIF},
    //{ "AT+CWDHCP_CUR", atcmd_CWDHCP_CUR},
    //{ "AT+CWDHCP_DEF", atcmd_CWDHCP_DEF},
    //{ "AT+CWDHCPS_CUR", atcmd_CWDHCPS_CUR},
    //{ "AT+CWDHCPS_DEF", atcmd_CWDHCPS_DEF},
    //{ "AT+CWAUTOCONN", atcmd_CWAUTOCONN},
    //{ "AT+CIPSTAMAC_CUR", atcmd_CIPSTAMAC_CUR},
    //{ "AT+CIPSTAMAC_DEF", atcmd_CIPSTAMAC_DEF},
    //{ "AT+CIPAPMAC_CUR", atcmd_CIPAPMAC_CUR},
    //{ "AT+CIPAPMAC_DEF", atcmd_CIPAPMAC_DEF},
    //{ "AT+CIPSTA_CUR", atcmd_CIPSTA_CUR},
    //{ "AT+CIPSTA_DEF", atcmd_CIPSTA_DEF},
    //{ "AT+CIPAP_CUR", atcmd_CIPAP_CUR},
    //{ "AT+CIPAP_DEF", atcmd_CIPAP_DEF},
    //{ "AT+CWHOSTNAME", atcmd_CWHOSTNAME},
    //{ "AT+CWCOUNTRY_CUR", atcmd_CWCOUNTRY_CUR},
    //{ "AT+CWCOUNTRY_DEF", atcmd_CWCOUNTRY_DEF},
#endif
#if BLE_METER_TEST_EN    
    {"AT+BLE_START", atcmd_ble_start_hdl},
    {"AT+BLE_TX", atcmd_ble_tx_hdl},
    {"AT+BLE_RX", atcmd_ble_rx_hdl},
    {"AT+BLE_TX_DELAY", atcmd_ble_tx_delay_hdl},
    {"AT+BLE_CLR_RX_CNT", atcmd_ble_rx_cnt_clr_hdl},
    {"AT+BLE_GET_RX_CNT", atcmd_ble_rx_cnt_get_hdl},
    {"AT+BLE_RX_TIMEOUT", atcmd_ble_rx_timeout_hdl},
    {"AT+BLE_CHAN", atcmd_ble_chan_hdl},
    {"AT+BLE_TX_GAIN", atcmd_ble_tx_gain_hdl},
    {"AT+WRITE_BLE_TX_GAIN", atcmd_write_ble_tx_gain_hdl},
    {"AT+IO_TEST", atcmd_io_test_hdl},
    {"AT+GET_IO_TEST_RES", atcmd_io_test_res_get_hdl},
#endif
};

void sys_iot_atcmd_init(void)
{
#if SYS_IOT_ATCMD
    int32 i = 0;

    iot_atcmd = (struct iot_atcmd_mgr *)os_zalloc(sizeof(struct iot_atcmd_mgr) + sizeof(struct iot_atcmd_link) * ATCMD_LINK_MAX);
    ASSERT(iot_atcmd);
    iot_atcmd->cur_txlink = 0xff;
    iot_atcmd->svr_link = 0xff;
    iot_atcmd->link_max = ATCMD_LINK_MAX;
    iot_atcmd->max_connection = 1;
    iot_atcmd->uart = (struct uart_device *)dev_get(ATCMD_UARTDEV);
    iot_atcmd->uart_baudrate = sys_cfgs.uart_baudrate;
    iot_atcmd->uart_databits = sys_cfgs.uart_databits;
    iot_atcmd->uart_stopbits = sys_cfgs.uart_stopbits;
    iot_atcmd->uart_parity   = sys_cfgs.uart_parity;
    iot_atcmd->uart_flowcontrol = sys_cfgs.uart_flowcontrol;
    for (i = 0; i < ATCMD_LINK_MAX; i++) {
        iot_atcmd->links[i].sock = -1;
    }
#endif
}

__init void sys_atcmd_init(void)
{
    struct atcmd_settings setting;
    os_memset(&setting, 0, sizeof(setting));
    setting.args_count = ATCMD_ARGS_COUNT;
    setting.printbuf_size = ATCMD_PRINT_BUF_SIZE;
    setting.static_atcmds = static_atcmds;
    setting.static_cmdcnt = ARRAY_SIZE(static_atcmds);
    atcmd_uart_init(ATCMD_UARTDEV, 115200, 5, &setting);
    sys_iot_atcmd_init();
}

