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
#include "lib/common/common.h"
#include "lib/common/sysevt.h"
#include "lib/syscfg/syscfg.h"

#if SYS_APP_ALIYUN

//dhcp分配ip成功后,led要闪烁
static struct os_work connect_led_wk;
static uint16 led_timer = 2000;
struct os_task     aliyun_task;
int modify_led_event_timer(int msec)
{
	led_timer = msec;
	return 0;
}

static int32 connect_led_loop(struct os_work *work)
{
	static uint8 led_status = 0;
	gpio_set_val(CONNECT_LED,led_status);
	if(led_status)
	{
		led_status = 0;
	}
	else
	{
		led_status = 1;
	}
	aliyun_led_ctrl(led_status&0x01);
	os_run_work_delay(&connect_led_wk, led_timer);
	return 0;

}
sysevt_hdl_res dhcp_client_get_ip(uint32 event_id, uint32 data, uint32 priv)
{
	static uint8_t is_get_ip = 0; 
	printf("%s:%d!!!!!!!!!!!\n",__FUNCTION__,__LINE__);
	if(!is_get_ip)
	{
		is_get_ip = 1;
		//k_task_handle_t aliyun_task;
		
		extern int aliyun_demo();
		//获取到ip后,创建led的闪烁功能
		
		//csi_kernel_task_new((k_task_entry_t)aliyun_demo, "aliyun", 0, 10, 0, NULL, 8192, &aliyun_task);
		OS_TASK_INIT("aliyun", &aliyun_task, aliyun_demo, NULL, OS_TASK_PRIORITY_NORMAL, 8192);
	}
	return 0;
}
extern int aliyun_demo(void *arg);
extern void tk_handle(void *d);
int aliyun_main_init(uint32 ip)
{
	gpio_iomap_output(CONNECT_LED,GPIO_IOMAP_OUTPUT);
	gpio_set_val(CONNECT_LED,0);
	OS_WORK_INIT(&connect_led_wk, connect_led_loop, 0);
	os_run_work_delay(&connect_led_wk, 100);
	printf("%s:%d\tip:%X\n",__FUNCTION__,__LINE__,ip);

	//配置阿里云的三元码
	aliyun_demo_register_key("a1o5fJPGUdz","Wv1WfMkdAmYfHtAdBVT8","77e495267141085495c17ad0507d3109");
	
	if(!ip)
	{
		sys_event_take(SYS_EVENT(SYS_EVENT_NETWORK, SYSEVT_LWIP_DHCPC_DONE),dhcp_client_get_ip,0);
	}
	else
	{
		modify_led_event_timer(1000);
		OS_TASK_INIT("aliyun", &aliyun_task, aliyun_demo, NULL, OS_TASK_PRIORITY_NORMAL, 8192);
	}

	#if 0

	//触摸按键
	k_task_handle_t tk_task;
	void *tk_dev = (void*)dev_get(HG_TOUCHKEY0_DEVID);
	csi_kernel_task_new((k_task_entry_t)tk_handle, "tk_handle", tk_dev, 10, 0, NULL, 8192, &tk_task);

	#endif


	return 0;
}

#endif
