/**
  ******************************************************************************
  * @file    project\txw80x\examples\peripherals\adc\example_adc.c
  * @author  TAIXIN-SEMI Application Team
  * @version V1.0.0
  * @date    23-11-2022
  * @brief   This file contains ADC examples.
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
#include "hal/adc.h"
#include "hal/gpio.h"

#ifdef EXAMPLE_ADC

/* Private macro -------------------------------------------------------------*/

#define EXAMPLE_ADC_SAMPLE                                                   (0)

#define EXAMPLE_ADC_USE_IRQ                                                  (1)


/** 
  * @brief  This example shows how to add sample channel to ADC module.
  * @param  none.
  * @param  none.
  * @retval none.
  */
#if EXAMPLE_ADC_SAMPLE
int32 example_adc_sample(void)
{   
    uint32 pa5_voltage=0;
    
    struct adc_device *p_adc = NULL;
    
    /*!
     * Get the handle for the ADC via dev_get()
     */
    p_adc = (struct adc_device*)dev_get(HG_ADC0_DEVID);

    if (!p_adc) {
        return RET_ERR;
    }
    
    /*!
     * Open ADC
     */
    adc_open(p_adc);
    
    /*!
     * Select ADC Channel
     */
    adc_add_channel(p_adc, PA_3);

    while(1){
        
      /*!
       * Obtain  the voltage of the PA5 channel
       */
       adc_get_value(p_adc, PA_3, &pa5_voltage);
    
      /*!
       * Serial port printing
       */
       os_printf("pc5 voltage:%.3f  ",((double)pa5_voltage/4095)*3.3);
       os_sleep_ms(600);
    }
}
#endif

/** 
  * @brief  This example shows how to use ADC interrupt.
  * @param  none.
  * @param  none.
  * @retval none.
  */
#if EXAMPLE_ADC_USE_IRQ

/*!
 * ADC interrupt function.
 */
adc_irq_hdl example_adc_irq_hdl(uint32 irq, uint32 channel, uint32 irq_data)
{
    if (irq == ADC_IRQ_FLAG_SAMPLE_DONE) {
        if (channel == PA_3) {
            os_printf("pa5 voltage:%.3f  ",((double)(irq_data)/4095)*3.3);
        }
    }
}

int32 example_adc_use_irq()
{
    uint32 pa5_voltage=0;
    struct adc_device *p_adc = NULL;
    
    /*!
     * Get the handle for the ADC via dev_get().
     */
    p_adc = (struct adc_device*)dev_get(HG_ADC0_DEVID);

    if (!p_adc) {
        return RET_ERR;
    }
    /*!
     * Open ADC.
     */
    adc_open(p_adc);
    /*!
     * Select ADC Channel.
     */
    adc_add_channel(p_adc, PA_3);
    /*!
     * Request ADC module sample successfully interrupt.
     */
    adc_request_irq(p_adc, ADC_IRQ_FLAG_SAMPLE_DONE, (adc_irq_hdl)example_adc_irq_hdl, 0);
    while(1){
      /*!
       * Get the voltage from the PC5 channel
       */
       adc_get_value(p_adc, PA_3, &pa5_voltage);
      
       os_sleep_ms(1000);
    }
}
#endif

/** 
  * @brief  ADC example main function.
  * @param  none.
  * @param  none.
  * @retval none.
  * @note
  *       ADC example main function.
  *       You need to configure relevant macro that open the specifical example.
  *       Particularly, Ensuring only one macro work is important.
  */
void example_adc(void)
{

/** 
  * @brief  This example shows how to add sample channel to ADC module.
  * @param  none.
  * @param  none.
  * @retval none.
  */
#if EXAMPLE_ADC_SAMPLE
    example_adc_sample();
#endif


/** 
  * @brief  This example shows how to use ADC interrupt
  * @param  none.
  * @param  none.
  * @retval none.
  */
#if EXAMPLE_ADC_USE_IRQ
    example_adc_use_irq();
#endif

}
#endif 
  
  
  
  
  
/*************************** (C) COPYRIGHT 2022 TAIXIN-SEMI ***** END OF FILE *****/