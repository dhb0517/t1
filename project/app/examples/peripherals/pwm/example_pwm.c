/**
  ******************************************************************************
  * @file    project\txw80x\examples\peripherals\pwm\example_pwm.c
  * @author  TAIXIN-SEMI Application Team
  * @version V1.0.0
  * @date    23-11-2022
  * @brief   This file contains PWM examples.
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
#include "hal/pwm.h"

#ifdef EXAMPLE_PWM

/* Private macro -------------------------------------------------------------*/

#define EXAMPLE_PWM_50PERCENT_DUTY_WAVEFORM                                 (0)

#define EXAMPLE_PWM_USE_IRQ                                                 (0)

#define EXAMPLE_PWM_USE_IOCTL_CMD                                           (1)




/** 
  * @brief  This example shows how to configure PWM module through IOCTL_CMD.
  * @param  none.
  * @param  none.
  * @retval none.
  */
#if EXAMPLE_PWM_USE_IOCTL_CMD
int32 example_pwm_use_ioctl_cmd(void)
{
    struct pwm_device *p_pwm = NULL;
    uint32 i = 0;

    p_pwm = (struct pwm_device *)dev_get(HG_PWM0_DEVID);

    if (!p_pwm) {
        return RET_ERR;
    }

    pwm_init(p_pwm, PWM_CHANNEL_1, 10000, 10000/2);
    
    pwm_start(p_pwm, PWM_CHANNEL_1);

    os_sleep_ms(20);

    while (1) {
        if (i%2) {
            pwm_ioctl(p_pwm, PWM_CHANNEL_1, PWM_IOCTL_CMD_SET_PERIOD_DUTY, 10000, 10000/4);
        } else {
            pwm_ioctl(p_pwm, PWM_CHANNEL_1, PWM_IOCTL_CMD_SET_PERIOD_DUTY, 10000, 10000/2);
        }
        i++;
        os_sleep_ms(20);
    }
}
#endif






/** 
  * @brief  This example shows how to use PWM interrupt.
  * @param  none.
  * @param  none.
  * @retval none.
  */
#if EXAMPLE_PWM_USE_IRQ
pwm_irq_hdl example_pwm_irq_hdl(uint32 irq, uint32 irq_data)
{
    
    if (irq == PWM_IRQ_FLAG_COMPARE) {
        os_printf("INT\r\n");
    }

    return RET_OK;
}

int32 example_pwm_use_irq(void)
{
    struct pwm_device *p_pwm = NULL;

    p_pwm = (struct pwm_device *)dev_get(HG_PWM0_DEVID);

    if (!p_pwm) {
        return RET_ERR;
    }

    pwm_init(p_pwm, PWM_CHANNEL_1, 10000, 10000/2);

    pwm_request_irq(p_pwm, PWM_CHANNEL_1, PWM_IRQ_FLAG_COMPARE, (pwm_irq_hdl)example_pwm_irq_hdl, 0);
    
    pwm_start(p_pwm, PWM_CHANNEL_1);

    while (1) {
        os_sleep_ms(10);
    }
}
#endif





/** 
  * @brief  This example shows how to generate 50% duty cycle pwm waveform.
  * @param  none.
  * @param  none.
  * @retval none.
  */
#if EXAMPLE_PWM_50PERCENT_DUTY_WAVEFORM
int32 example_pwm_50percent_duty_waveform(void)
{
    struct pwm_device *p_pwm = NULL;

    p_pwm = (struct pwm_device*)dev_get(HG_PWM0_DEVID);

    if (!p_pwm) {
        return RET_ERR;
    }

    pwm_init(p_pwm, PWM_CHANNEL_1, 10000, 10000/2);

    pwm_start(p_pwm, PWM_CHANNEL_1);

    while (1) {
        os_sleep_ms(10);
    }
}
#endif




/** 
  * @brief  PWM example main function.
  * @param  none.
  * @param  none.
  * @retval none.
  * @note
  *       PWM example main function.
  *       You need to configure relevant macro that open the specifical example.
  *       Particularly, Ensuring only one macro work is important.
  */
void example_pwm(void)
{

/** 
  * @brief  This example shows how to generate 50% duty cycle pwm waveform.
  * @param  none.
  * @param  none.
  * @retval none.
  */
#if EXAMPLE_PWM_50PERCENT_DUTY_WAVEFORM
    example_pwm_50percent_duty_waveform();
#endif


/** 
  * @brief  This example shows how to use PWM interrupt.
  * @param  none.
  * @param  none.
  * @retval none.
  */
#if EXAMPLE_PWM_USE_IRQ
    example_pwm_use_irq();
#endif


/** 
  * @brief  This example shows how to configure PWM module through IOCTL_CMD.
  * @param  none.
  * @param  none.
  * @retval none.
  */
#if EXAMPLE_PWM_USE_IOCTL_CMD
    example_pwm_use_ioctl_cmd();
#endif

}
#endif 
  
  
  
  
  
/*************************** (C) COPYRIGHT 2022 TAIXIN-SEMI ***** END OF FILE *****/