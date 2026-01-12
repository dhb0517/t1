/**
  ******************************************************************************
  * @file    project\txw80x\examples\peripherals\example.h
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
  
/* Define to prevent recursive inclusion -------------------------------------*/
#ifndef __EXAMPLES_H
#define __EXAMPLES_H

#ifdef __cplusplus
extern "C" {
#endif

/* Includes ------------------------------------------------------------------*/
#include "peripherals/uart/example_uart.h"
#include "peripherals/adc/example_adc.h"
#include "peripherals/capture/example_capture.h"
#include "peripherals/gpio/example_gpio.h"
#include "peripherals/i2c/example_i2c.h"
#include "peripherals/pwm/example_pwm.h"
#include "peripherals/spi/example_spi.h"
#include "peripherals/timer/example_timer.h"
#include "peripherals/sdhost/example_sdhost.h"
#include "peripherals/pdm_iis/example_pdm_iis.h"
#include "peripherals/audio/example_audio.h"
#include "peripherals/pdm_audac/example_pdm_audac.h"
#include "peripherals/pdm_sdc/example_pdm_sdc.h"
#include "peripherals/rgb_led/example_rgb_led.h"


int32 examples(void);




#ifdef __cplusplus
}
#endif
#endif
/*************************** (C) COPYRIGHT 2022 TAIXIN-SEMI ***** END OF FILE *****/