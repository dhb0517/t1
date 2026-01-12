#ifndef __SYS_PROJECT_CONFIG_H__
#define __SYS_PROJECT_CONFIG_H__

#define PROJECT_ID 2
/*
 * PROJECT_ID :
 * 2 IOT_AT
*/

#if (PROJECT_ID == 2)
#define PIN_UART0_TX        PA_1
#define PIN_UART0_RX        PA_2
#define ATCMD_UARTDEV       HG_UART0_DEVID
#define SYS_IOT_ATCMD       1
#define SYS_APP_DHCPD		0
#define LWIP_RAW            1
#define DCDC_EN             1
#define USB_HOST_EN			1
#define USB_EN              0

#define RT_USBH   
#define RT_USBH_MSTORAGE

#define RT_USING_USB_DEVICE
#define RT_USB_DEVICE_CDC

//启动外设总开关demo的宏
//#define EXAMPLES

//每次只能开一个demo测试
//#define EXAMPLE_UART
//#define EXAMPLE_ADC
//#define EXAMPLE_CAPTURE
//#define EXAMPLE_GPIO
//#define EXAMPLE_I2C
//#define EXAMPLE_PDM_IIS
//#define EXAMPLE_PWM
//#define EXAMPLE_SDHOST
//#define EXAMPLE_TIMER

///////////////ble enable////////////
#define BLE_SUPPORT        1          //BLE配网
#define BLE_METER_TEST_EN  0

#define WIFI_MODULE_80211W_EN   1
#define CONFIG_IEEE80211W
#define CONFIG_SAE
#define CONFIG_OWE
#define WPA_CRYPTO_OPS 1

#endif
#endif
