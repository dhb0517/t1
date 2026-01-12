/**
  ******************************************************************************
  * @file    project\txw80x\examples\peripherals\sdhost\example_sdhost.c
  * @author  TAIXIN-SEMI Application Team
  * @version V1.0.0
  * @date    02-12-2022
  * @brief   This file contains SDHOST examples.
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
#include "lib/sdhost/sdhost.h"


#ifdef EXAMPLE_SDHOST

/* Private macro -------------------------------------------------------------*/

#define EXAMPLE_SDHOST_WRITE_AND_READ_DAT                                    (1)




/** 
  * @brief  This example shows how to configure SDHOST module to complete data transmission.
  * @param  none.
  * @param  none.
  * @retval none.
  */
#if EXAMPLE_SDHOST_WRITE_AND_READ_DAT

volatile uint8 g_send_dat[1024];
volatile uint8 g_rece_dat[1024];

int32 example_sdhost_write_and_read_dat(void)
{
    int32 err;
    struct sdh_device *p_sdhost = NULL;
    p_sdhost = (struct sdh_device *)dev_get(HG_SDIOHOST_DEVID);
	sd_init(p_sdhost, 4000000);
    if (!p_sdhost)
    {
        return RET_ERR;
    }
	_os_printf("init ok\r\n");

    /*!
     * initialize the array.
     */
    for (int32 i = 0; i < 1024; i++)
    {
        g_send_dat[i] = i;
    }
    /*!
     * initialize the sdhost.
     * note: the default mode is first-line mode. The clock frequency is 24MHz
     */
//    err = sdhost_init(8000000);
//    if (err)
//    {
//        return RET_ERR;
//    }
	
    /*!
     * write data. 
     */
    err = sd_multiple_write(p_sdhost, 0, 1024, (void *)g_send_dat);
    if (err)
    {
        return RET_ERR;
    }
    /*!
     * read data. 
     */
    err = sd_multiple_read(p_sdhost, 0, 1024, (void *)g_rece_dat);
    if (err)
    {
        return RET_ERR;
    }
    /*!
     * check the rece date. 
     */
    for (int32 i = 0; i < 1024; i++)
    {
        if (g_send_dat[i] != g_rece_dat[i])
        {
			os_printf("test err i : %d\r\n", i);
            __BKPT();
        }
    }
    os_printf("SDHOST test success!\t\n");

    while (1) {
        os_sleep_ms(10);
    }
}
#endif






/** 
  * @brief  SDHOST example main function.
  * @param  none.
  * @param  none.
  * @retval none.
  * @note
  *       SDHOST example main function.
  *       You need to configure relevant macro that open the specifical example.
  *       Particularly, Ensuring only one macro work is important.
  */
int32 example_sdhost(void)
{

/** 
  * @brief  This example shows how to use CPU to write or read data .
  * @param  none.
  * @param  none.
  * @retval none.
  */
#if EXAMPLE_SDHOST_WRITE_AND_READ_DAT
    return example_sdhost_write_and_read_dat();
#endif


}
#endif 
  
  
  
  
  
/*************************** (C) COPYRIGHT 2022 TAIXIN-SEMI ***** END OF FILE *****/