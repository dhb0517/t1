/**
  ******************************************************************************
  * @file    project\txw80x\examples\peripherals\timer\example_timer.c
  * @author  TAIXIN-SEMI Application Team
  * @version V1.0.0
  * @date    23-11-2022
  * @brief   This file contains TIMER examples.
  ******************************************************************************
  * @attention
  *
  * COPYRIGHT 2022 TAIXIN-SEMI
  *
  ******************************************************************************
  */ 
  
/* Includes ------------------------------------------------------------------*/
#include "project_config.h"
#include "tx_platform.h"
#include "typesdef.h"
#include "list.h"
#include "dev.h"
#include "devid.h"
#include "osal/string.h"
#include "osal/semaphore.h"
#include "osal/mutex.h"
#include "osal/msgqueue.h"
#include "osal/irq.h"
#include "osal/task.h"
#include "osal/sleep.h"
#include "hal/timer_device.h"

#ifdef EXAMPLE_TIMER

/* Private macro -------------------------------------------------------------*/

#define EXAMPLE_TIMER_COUNTS_ONCE                                           (0)

#define EXAMPLE_TIMER_COUNTS_PERIODIC                                       (0)

#define EXAMPLE_TIMER_USE_IOCTL_CMD                                         (1)




/** 
  * @brief  This example shows how to configure TIMER module through IOCTL_CMD.
  * @param  none.
  * @param  none.
  * @retval none.
  */
#if EXAMPLE_TIMER_USE_IOCTL_CMD
timer_cb_hdl example_timer_irq_hdl(uint32 cb_data, uint32 irq_flag)
{
    os_printf("ioctl cmd\r\n");
}

int32 example_timer_use_ioctl_cmd(void)
{
    struct timer_device *p_timer = NULL;

    p_timer = (struct timer_device*)dev_get(HG_TIMER0_DEVID);

    if (!p_timer) {
        return RET_ERR;
    }

    timer_device_open(p_timer, TIMER_TYPE_PERIODIC, 0);

    timer_device_ioctl(p_timer, TIMER_SET_CLK_PSC, 5, 0);

    timer_device_start(p_timer, 12000000, (timer_cb_hdl)example_timer_irq_hdl, 0);

    while (1) {
        os_sleep_ms(10);
    }

}
#endif




/** 
  * @brief  This example shows how to use TIMER counts periodic.
  * @param  none.
  * @param  none.
  * @retval none.
  */
#if EXAMPLE_TIMER_COUNTS_PERIODIC
timer_cb_hdl example_timer_irq_hdl(uint32 cb_data, uint32 irq_flag)
{
    os_printf("period cnt: \r\n", );
}

int32 example_timer_counts_periodic(void)
{
    struct timer_device *p_timer = NULL;

    p_timer = (struct timer_device*)dev_get(HG_TIMER0_DEVID);

    if (!p_timer) {
        return RET_ERR;
    }

    timer_device_open(p_timer, TIMER_TYPE_PERIODIC, 0);

    timer_device_start(p_timer, 100000, (timer_cb_hdl)example_timer_irq_hdl, 0);

    while (1) {
        os_sleep_ms(10);
    }

}
#endif





/** 
  * @brief  This example shows how to use TIMER counts once.
  * @param  none.
  * @param  none.
  * @retval none.
  */
#if EXAMPLE_TIMER_COUNTS_ONCE

timer_cb_hdl example_timer_irq_hdl(uint32 cb_data, uint32 irq_flag)
{
    os_printf("once\r\n");
}

int32 example_timer_counts_once(void)
{
    struct timer_device *p_timer = NULL;

    p_timer = (struct timer_device*)dev_get(HG_TIMER0_DEVID);

    if (!p_timer) {
        return RET_ERR;
    }

    timer_device_open(p_timer, TIMER_TYPE_ONCE, 0);

    timer_device_start(p_timer, 100000, (timer_cb_hdl)example_timer_irq_hdl, 0);

    while (1) {
        os_sleep_ms(10);
    }
}
#endif




/** 
  * @brief  TIMER example main function.
  * @param  none.
  * @param  none.
  * @retval none.
  * @note
  *       TIMER example main function.
  *       You need to configure relevant macro that open the specifical example.
  *       Particularly, Ensuring only one macro work is important.
  */
void example_timer(void)
{

/** 
  * @brief  This example shows how to use TIMER counts once.
  * @param  none.
  * @param  none.
  * @retval none.
  */
#if EXAMPLE_TIMER_COUNTS_ONCE
    example_timer_counts_once();
#endif


/** 
  * @brief  This example shows how to use TIMER counts periodic.
  * @param  none.
  * @param  none.
  * @retval none.
  */
#if EXAMPLE_TIMER_COUNTS_PERIODIC
    example_timer_counts_periodic();
#endif


/** 
  * @brief  This example shows how to configure TIMER module through IOCTL_CMD.
  * @param  none.
  * @param  none.
  * @retval none.
  */
#if EXAMPLE_TIMER_USE_IOCTL_CMD
    example_timer_use_ioctl_cmd();
#endif

}
#endif 
  
  
  
  
  
/*************************** (C) COPYRIGHT 2022 TAIXIN-SEMI ***** END OF FILE *****/