/**
  ******************************************************************************
  * @file    project\txw80x\examples\peripherals\gpio\example_gpio.c
  * @author  TAIXIN-SEMI Application Team
  * @version V1.0.0
  * @date    01-12-2022
  * @brief   This file contains GPIO examples.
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
#include "hal/gpio.h"

#ifdef EXAMPLE_GPIO 

/* Private macro -------------------------------------------------------------*/

#define EXAMPLE_GPIO_INPUT_OUTPUT                                            (0)

#define EXAMPLE_GPIO_USE_IRQ                                                       (1)


/** 
  * @brief  This example shows how to configure the input and output of the GPIO module.
  * @param  none.
  * @param  none.
  * @retval none.
  */
#if EXAMPLE_GPIO_INPUT_OUTPUT
void example_gpio_input_output(void)
{   
    uint32 flag=0;

    /*!
     * Set PA15 to output mode.
     */
    gpio_set_dir(PA_15, GPIO_DIR_OUTPUT);

    /*!
     * Configure PC5 for the key input I/O port
     */
    gpio_set_dir(PC_5, GPIO_DIR_INPUT);

    while(1){
       if(gpio_get_val(PC_5)==0){
		   _os_printf("trig\r\n");
           os_sleep_ms(10);
          /*!
           * Check again to see if any keys are pressed
           */
           if(gpio_get_val(PC_5)==0){
              /*!
               * Waiting for the button to release
               */
               while(!gpio_get_val(PC_5));

               if (flag==0) {
                 flag=1;
               } else {
                 flag=0;
               } 
           }  
       }
      if(flag==0)  
         gpio_set_val(PA_15, 0);
      else
         gpio_set_val(PA_15, 1);
       
    }
}
#endif

/** 
  * @brief  This example shows how to use GPIO interrupt.
  * @param  none.
  * @param  none.
  * @retval none.
  */
#if EXAMPLE_GPIO_USE_IRQ

volatile int32 g_flag=0;

/*!
 * IO interrupt function.
 */
gpio_irq_hdl example_gpio_irq_hdl()
{
    /*!
     * Flip the IO through the gpio_set_val() function.
     */
	 os_printf("it");
    if(g_flag>0) {  
       gpio_set_val(PA_0, 0);
       g_flag=0;
    }else {
       gpio_set_val(PA_0, 1);
       g_flag=1;
    }
    return 0;
}

void example_gpio_use_irq()
{
    /*!
     * Set PA15 to output mode and do not pull up.
     */
    gpio_set_dir(PA_0, GPIO_DIR_OUTPUT);
    gpio_set_mode( PA_0,GPIO_PULL_UP,GPIO_PULL_LEVEL_NONE);

    /*!
     * Configure PC5 as the key input I/O port
     */
    gpio_set_dir(PC_5, GPIO_DIR_INPUT);

    /*!
     * Request GPIO PIN interrupt, its IO port and interrupt type
     */
    gpio_request_pin_irq(PC_5, (gpio_irq_hdl)example_gpio_irq_hdl, 0, GPIO_IRQ_EVENT_RISE);

    while(1){
        os_sleep_ms(200);
    }
}
#endif


/** 
  * @brief  GPIO example main function.
  * @param  none.
  * @param  none.
  * @retval none.
  * @note
  *       GPIO example main function.
  *       You need to configure relevant macro that open the specifical example.
  *       Particularly, Ensuring only one macro work is important.
  */
void example_gpio(void)
{

/** 
  * @brief  This example shows how to configure the input and output of the GPIO module.
  * @param  none.
  * @param  none.
  * @retval none.
  */
#if EXAMPLE_GPIO_INPUT_OUTPUT
    example_gpio_input_output();
#endif


/** 
  * @brief  This example shows how to use GPIO interrupt
  * @param  none.
  * @param  none.
  * @retval none.
  */
#if EXAMPLE_GPIO_USE_IRQ
    example_gpio_use_irq();
#endif

}
#endif 
  
  
  
  
  
/*************************** (C) COPYRIGHT 2022 TAIXIN-SEMI ***** END OF FILE *****/