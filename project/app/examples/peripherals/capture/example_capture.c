/**
  ******************************************************************************
  * @file    project\txw80x\examples\peripherals\capture\example_capture.c
  * @author  TAIXIN-SEMI Application Team
  * @version V1.0.0
  * @date    23-11-2022
  * @brief   This file contains CAPTURE examples.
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
#include "hal/capture.h"
#include "hal/gpio.h"

#ifdef EXAMPLE_CAPTURE

/* Private macro -------------------------------------------------------------*/

#define EXAMPLE_CAPTURE_RISE                                                 (0)

#define EXAMPLE_CAPTURE_ALL                                                  (1)

#define EXAMPLE_CAPTURE_USE_IOCTL_CMD                              (0)


/** 
  * @brief  This example shows how to configure CAPTURE module through IOCTL_CMD.
  * @param  none.
  * @param  none.
  * @retval none.
  */
#if EXAMPLE_CAPTURE_USE_IOCTL_CMD

#endif

/** 
  * @brief  This example shows how to capture rising and falling edge.
  * @param  none.
  * @param  none.
  * @retval none.
  */
#if EXAMPLE_CAPTURE_ALL
capture_irq_hdl example_capture_irq_hdl(uint32 irq, uint32 irq_data)
{
    if (irq == CAPTURE_IRQ_FLAG_CAPTURE) {
        os_printf("CAP:%d\r\n", irq_data);
    }
}


int32 example_capture_all(void)
{
    struct pwm_device *p_capture = NULL;

    p_capture = (struct p_capture*)dev_get(HG_CAPTURE0_DEVID);

    if (!p_capture) {
        return RET_ERR;
    }

    gpio_set_dir(PA_6, GPIO_DIR_OUTPUT);
    gpio_set_val(PA_6, 1);

    capture_init(p_capture, CAPTURE_CHANNEL_0, CAPTURE_MODE_ALL);

    capture_request_irq(p_capture, CAPTURE_CHANNEL_0, CAPTURE_IRQ_FLAG_CAPTURE, (capture_irq_hdl)example_capture_irq_hdl, 0);

    capture_start(p_capture, CAPTURE_CHANNEL_0);

    while (1) {
        gpio_set_val(PA_6, 0);
        os_sleep_ms(2);
        gpio_set_val(PA_6, 1);
        os_sleep_ms(2);
    }
}
#endif





/** 
  * @brief  This example shows how to capture rising edge. Make sure the well connection between PB_6 and CHANNL_0
  * @param  none.
  * @param  none.
  * @retval none.
  */
#if EXAMPLE_CAPTURE_RISE
capture_irq_hdl example_capture_irq_hdl(uint32 irq, uint32 irq_data)
{
    if (irq == CAPTURE_IRQ_FLAG_CAPTURE) {
        os_printf("CAP:%d\r\n", irq_data);
    }
}


int32 example_capture_rise(void)
{
    struct pwm_device *p_capture = NULL;
	uint32 ret = 0;
    p_capture = (struct p_capture*)dev_get(HG_CAPTURE0_DEVID);

    if (!p_capture) {
        return RET_ERR;
    }

    gpio_set_dir(PA_6, GPIO_DIR_OUTPUT);
    gpio_set_val(PA_6, 1);
    capture_init(p_capture, CAPTURE_CHANNEL_0, CAPTURE_MODE_RISE);
    capture_request_irq(p_capture, CAPTURE_CHANNEL_0, CAPTURE_IRQ_FLAG_CAPTURE, (capture_irq_hdl)example_capture_irq_hdl, 0);
	capture_start(p_capture, CAPTURE_CHANNEL_0);
    while (1) {
        gpio_set_val(PA_6, 0);
        os_sleep_ms(1);
        gpio_set_val(PA_6, 1);
        os_sleep_ms(1);
    }
}
#endif




/** 
  * @brief  CAPTURE example main function.
  * @param  none.
  * @param  none.
  * @retval none.
  * @note
  *       CAPTURE example main function.
  *       You need to configure relevant macro that open the specifical example.
  *       Particularly, Ensuring only one macro work is important.
  */
void example_capture(void)
{

/** 
  * @brief  This example shows how to capture rising edge.
  * @param  none.
  * @param  none.
  * @retval none.
  */
#if EXAMPLE_CAPTURE_RISE
    example_capture_rise();
#endif


/** 
  * @brief  This example shows how to capture falling and rising edge.
  * @param  none.
  * @param  none.
  * @retval none.
  */
#if EXAMPLE_CAPTURE_ALL
    example_capture_all();
#endif


/** 
  * @brief  This example shows how to configure CAPTURE module through IOCTL_CMD.
  * @param  none.
  * @param  none.
  * @retval none.
  */
#if EXAMPLE_CAPTURE_USE_IOCTL_CMD

#endif

}
#endif 
  
  
  
  
  
/*************************** (C) COPYRIGHT 2022 TAIXIN-SEMI ***** END OF FILE *****/