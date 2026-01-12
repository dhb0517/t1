/**
  ******************************************************************************
  * @file    project\txw80x\examples\example.c
  * @author  TAIXIN-SEMI Application Team
  * @version V1.0.0
  * @date    23-11-2022
  * @brief   This file contains all examples.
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
#include "examples/examples.h"

#ifdef EXAMPLES

/** 
  * @brief  This function contains all examples.
  * @param  none.
  * @param  none.
  * @retval none.
  */
int32 examples(void)
{
/** 
  * @brief  UART example main function.
  * @param  none.
  * @param  none.
  * @retval none.
  */
#ifdef EXAMPLE_UART
    example_uart();
#endif

/** 
  * @brief  ADC example main function.
  * @param  none.
  * @param  none.
  * @retval none.
  */
#ifdef EXAMPLE_ADC
    example_adc();
#endif

/** 
  * @brief  CAPTURE example main function.
  * @param  none.
  * @param  none.
  * @retval none.
  */
#ifdef EXAMPLE_CAPTURE
    example_capture();
#endif

/** 
  * @brief  GPIO example main function.
  * @param  none.
  * @param  none.
  * @retval none.
  */
#ifdef EXAMPLE_GPIO
    example_gpio();
#endif

/** 
  * @brief  I2C example main function.
  * @param  none.
  * @param  none.
  * @retval none.
  */
#ifdef EXAMPLE_I2C
    example_i2c();
#endif

/**
 * @brief SPI example main function
 * @param none.
 * @param none.
 * @retval none.
 */
#ifdef EXAMPLE_SPI
	example_spi();
#endif


/** 
  * @brief  PDM_IIS example main function.
  * @param  none.
  * @param  none.
  * @retval none.
  */
#ifdef EXAMPLE_PDM_IIS
    example_pdm_iis();
#endif

/** 
  * @brief  PWM example main function.
  * @param  none.
  * @param  none.
  * @retval none.
  */
#ifdef EXAMPLE_PWM
    example_pwm();
#endif

/** 
  * @brief  SDHOST example main function.
  * @param  none.
  * @param  none.
  * @retval none.
  */
#ifdef EXAMPLE_SDHOST
    return example_sdhost();
#endif

/** 
  * @brief  TIMER example main function.
  * @param  none.
  * @param  none.
  * @retval none.
  */
#ifdef EXAMPLE_TIMER
    example_timer();
#endif

#ifdef EXAMPLE_RGB
	example_rgb();
#endif

#ifdef EXAMPLE_PDM_SDC
	example_pdm_sdc();
#endif

#ifdef EXAMPLE_PDM_AUDAC
	example_pdm_audac();
#endif

#ifdef EXAMPLE_AUDIO
	example_audio();
#endif

	return 0;
}


  
  
#endif
  
  
/*************************** (C) COPYRIGHT 2022 TAIXIN-SEMI ***** END OF FILE *****/