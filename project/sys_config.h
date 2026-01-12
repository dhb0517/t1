#ifndef __SDK_SYS_CONFIG_H__
#define __SDK_SYS_CONFIG_H__

#include "project_config.h"

#define PROJECT_TYPE PRO_TYPE_IOT

#define ATCMD_LINK_MAX (8)

#ifndef SYSCFG_ENABLE
#define SYSCFG_ENABLE 1
#endif

#ifndef MPOOL_ALLOC
#define MPOOL_ALLOC 1
#endif

#define __ram    __at_section(".ram.text")
#define __dsleep_text     __at_section(".dsleep.text")
#define __dsleep_date     __at_section(".dsleep.data")

//#define SYS_IRQ_STAT

#define SYS_CACHE_ENABLE                1
#define SYS_FACTORY_PARAM_SIZE          2048

#ifndef HEAP_TAIL_ROOM
#define HEAP_TAIL_ROOM 0
#endif

#define SRAM_POOL_START   (srampool_start)
#define SRAM_POOL_SIZE    (srampool_end - srampool_start - HEAP_TAIL_ROOM)

#ifndef SYS_HEAP_SIZE
#define SYS_HEAP_SIZE (60*1024)
#endif

#ifndef WIFI_RX_BUFF_SIZE
#define WIFI_RX_BUFF_SIZE (36*1024)//(17*1024)
#endif

#ifndef SYS_HEAP_START
#define SYS_HEAP_START    (SRAM_POOL_START)
#endif
#ifndef WIFI_RX_BUFF_ADDR
#define WIFI_RX_BUFF_ADDR (SYS_HEAP_START+SYS_HEAP_SIZE)
#endif
#ifndef SKB_POOL_ADDR
#define SKB_POOL_ADDR     (WIFI_RX_BUFF_ADDR+WIFI_RX_BUFF_SIZE)
#endif
#ifndef SKB_POOL_SIZE
#define SKB_POOL_SIZE     (SRAM_POOL_START+SRAM_POOL_SIZE-SKB_POOL_ADDR)
#endif

#ifndef WIFI_SINGLE_DEV
#define WIFI_SINGLE_DEV 1
#endif

#ifndef SYS_NETWORK_SUPPORT
#define SYS_NETWORK_SUPPORT 1
#endif

#ifndef DEFAULT_SYS_CLK
#define DEFAULT_SYS_CLK   240000000UL
#endif

#ifndef ATCMD_UARTDEV
#define ATCMD_UARTDEV     HG_UART0_DEVID
#endif

#ifndef PIN_UART0_TX
#define PIN_UART0_TX PC_6
#endif

#ifndef PIN_UART0_RX
#define PIN_UART0_RX PC_7
#endif

#ifndef WIFI_RTS_THRESHOLD
#define WIFI_RTS_THRESHOLD              2304
#endif

#ifndef WIFI_RTS_MAX_RETRY
#define WIFI_RTS_MAX_RETRY              2
#endif

#ifndef WIFI_TX_MAX_RETRY
#define WIFI_TX_MAX_RETRY               7
#endif

#ifndef WIFI_TX_MAX_POWER
#define WIFI_TX_MAX_POWER               7
#endif

#ifndef WIFI_TX_SUPP_RATE
#define WIFI_TX_SUPP_RATE               0x0FFFFF    //TX速率支持，每1bit对应一种速率
#endif

#ifndef WIFI_MAX_STA_CNT
#define WIFI_MAX_STA_CNT                8           //最多连接sta的数量。有效值为1~8
#endif

#ifndef WIFI_MULICAST_RETRY
#define WIFI_MULICAST_RETRY             0           //组播帧传输次数
#endif

#ifndef WIFI_ACS_CHAN_LISTS
#define WIFI_ACS_CHAN_LISTS             0x03FF      //要扫描的信道。每1bit对应1个信道(bit 0~11 -> chan 1~12)
#endif

#ifndef WIFI_ACS_SCAN_TIME
#define WIFI_ACS_SCAN_TIME              150         //每个信道的扫描时间，单位ms
#endif

#ifndef WIFI_MAX_PS_CNT
#define WIFI_MAX_PS_CNT                 10          //底层为休眠sta缓存的帧最大数量。0代表sta休眠由umac全程管理，底层不缓存
#endif

#ifndef WIFI_TX_DUTY_CYCLE
#define WIFI_TX_DUTY_CYCLE              100         //tx发送占空比，单位是%，范围是0~100
#endif

#ifndef WIFI_SSID_FILTER_EN
#define WIFI_SSID_FILTER_EN             0           //是否使能SSID过滤功能。使能后，只有隐藏SSID和指定SSID的beacon才会上传
#endif

#ifndef WIFI_PREVENT_PS_MODE_EN
#define WIFI_PREVENT_PS_MODE_EN         0           //是否尽可能的阻止sta进入休眠
#endif

#ifndef WIFI_MODULE_80211W_EN
#define WIFI_MODULE_80211W_EN           1           //是否使能802.11w功能
#endif

#ifndef WIFI_MODULE_MULTI_MAC_EN
#define WIFI_MODULE_MULTI_MAC_EN        1           //是否使能多MAC地址支持功能
#endif

#ifndef DCDC_EN
#define DCDC_EN                         0           //是否使能DCDC功能。选错会导致芯片重启
#endif

#ifndef WIFI_FEM_CHIP
#define WIFI_FEM_CHIP                   LMAC_FEM_NONE   //FEM芯片类型。LMAC_FEM_NONE以外的值会进行对应的FEM初始化
#endif

#define HG_GMAC_IO_SIMULATION

#ifndef WIFI_BRIDGE_EN
#define WIFI_BRIDGE_EN 0
#endif

#ifndef WIFI_AP_SUPPORT
#define WIFI_AP_SUPPORT 1
#endif

#ifndef WIFI_STA_SUPPORT
#define WIFI_STA_SUPPORT 1
#endif

#ifndef SYS_APP_DHCPD
#define SYS_APP_DHCPD 0
#endif

#ifndef SYS_APP_SNTP
#define SYS_APP_SNTP 0
#endif

#ifndef SYS_DISABLE_PRINT
#define SYS_DISABLE_PRINT (0)
#endif

#ifndef SYS_DHCPD_EN
#define SYS_DHCPD_EN 0
#endif

#ifndef SYS_DHCPC_EN
#define SYS_DHCPC_EN 0
#endif

#ifndef SYS_APP_POWER_CTRL
#define SYS_APP_POWER_CTRL 0
#endif

#ifndef IP_ADDR_DEFAULT
#define IP_ADDR_DEFAULT 0x017BA8C0  //192.168.123.1
#endif

#ifndef NET_MASK_DEFAULT
#define NET_MASK_DEFAULT 0x00FFFFFF  //255.255.255.0
#endif

#ifndef GW_IP_DEFAULT
#define GW_IP_DEFAULT 0x017BA8C0  //192.168.123.1
#endif

#ifndef DHCP_START_IP_DEFAULT
#define DHCP_START_IP_DEFAULT 0x027BA8C0  //192.168.123.2
#endif

#ifndef DHCP_END_IP_DEFAULT
#define DHCP_END_IP_DEFAULT 0xFE7BA8C0  //192.168.123.254
#endif

#ifndef RATE_CONTROL_SELECT
#define RATE_CONTROL_SELECT     3
#endif

#ifndef WIFI_HW_HT_CAP
#define WIFI_HW_HT_CAP      0x00000130  //support HT GF, HT MF SGI 20M, RX STBC1
#endif

#ifndef WIFI_TEMPERATURE_COMPESATE_EN
#define WIFI_TEMPERATURE_COMPESATE_EN   1           //是否使能温度补偿
#endif

#ifndef WIFI_HIGH_PRIORITY_TX_MODE_EN
#define WIFI_HIGH_PRIORITY_TX_MODE_EN   0           //是否使能无线高优线发送模式
#endif

#ifndef BLE_UUID_128
#define BLE_UUID_128 1
#endif

#ifndef BLE_METER_TEST_EN
#define BLE_METER_TEST_EN              0           //是否使能BLE量产测试命令 
#endif

#endif

