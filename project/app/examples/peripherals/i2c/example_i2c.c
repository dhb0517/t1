/**
  ******************************************************************************
  * @file    project\txw80x\examples\peripherals\iic\example_i2c.c
  * @author  TAIXIN-SEMI Application Team
  * @version V1.0.0
  * @date    23-11-2022
  * @brief   This file contains I2C examples.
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
#include "hal/i2c.h"

#ifdef EXAMPLE_I2C

/* Private macro -------------------------------------------------------------*/

#define EXAMPLE_I2C_TRANSMIT                                                 (0)

#define EXAMPLE_I2C_USE_IRQ                                                    (0)

#define EXAMPLE_I2C_USE_IOCTL_CMD                                        (1)


/** 
  * @brief  This example shows how to configure I2C module through IOCTL_CMD.
  * @param  none.
  * @param  none.
  * @retval none.
  */
#if EXAMPLE_I2C_USE_IOCTL_CMD
int32 example_i2c_use_ioctl_cmd(void)
{
    struct i2c_device *p_i2c = NULL;
    int8 addr_buf[1] = {0x14};
    int8 data_buf[4] = {0x55, 0x55, 0x55, 0x55};

    p_i2c = (struct i2c_device*)dev_get(HG_I2C1_DEVID);

    if (!p_i2c) {
        return RET_ERR;
    }

    i2c_open(p_i2c, IIC_MODE_MASTER, IIC_ADDR_7BIT, 0x20);
    i2c_set_baudrate(p_i2c, 300000);
    i2c_ioctl(p_i2c, IIC_SET_DEVICE_ADDR, 0x30);

    i2c_write(p_i2c, addr_buf, 1, data_buf, 4);

    while (1) {
        os_sleep_ms(1);
    }
}
#endif





/** 
  * @brief  This example shows how to use I2C interrupt.
  * @param  none.
  * @param  none.
  * @retval none.
  */
#if EXAMPLE_I2C_USE_IRQ
i2c_irq_hdl example_i2c_irq_hdl(uint32 irq, uint32 irq_data, uint32 param)
{
    if (irq == I2C_IRQ_FLAG_TX_DONE) {
        os_printf("I2C Tx Done\r\n");
    }
    
    
    return 0;
}

int32 example_i2c_use_irq(void)
{
    struct i2c_device *p_i2c = NULL;
    int8 addr_buf[1] = {0x14};
    int8 data_buf[4] = {0x55, 0x55, 0x55, 0x55};

    p_i2c = (struct i2c_device*)dev_get(HG_I2C1_DEVID);

    if (!p_i2c) {
        return RET_ERR;
    }

    i2c_open(p_i2c, IIC_MODE_MASTER, IIC_ADDR_7BIT, 0x20);
    i2c_set_baudrate(p_i2c, 300000);
    i2c_request_irq(p_i2c, (i2c_irq_hdl)example_i2c_irq_hdl, (uint32)p_i2c, I2C_IRQ_FLAG_TX_DONE);

    i2c_write(p_i2c, addr_buf, 1, data_buf, 4);

    while (1) {
        os_sleep_ms(1);
    }
}
#endif




/** 
  * @brief  This example shows how to use I2C to tansmit.0x20->device addr, 0x14->reg addr, 0x55*4->data
  * @param  none.
  * @param  none.
  * @retval none.
  */
#if EXAMPLE_I2C_TRANSMIT
int32 example_i2c_transmit(void)
{
    struct i2c_device *p_i2c = NULL;
    int8 addr_buf[1] = {0x14};
    int8 data_buf[4] = {0x55, 0x55, 0x55, 0x55};

    p_i2c = (struct i2c_device*)dev_get(HG_I2C1_DEVID);

    if (!p_i2c) {
        return RET_ERR;
    }

    i2c_open(p_i2c, IIC_MODE_MASTER, IIC_ADDR_7BIT, 0x20);
    i2c_set_baudrate(p_i2c, 300000);

    i2c_write(p_i2c, addr_buf, 1, data_buf, 4);

    while (1) {
        os_sleep_ms(1);
    }
}
#endif




/** 
  * @brief  I2C example main function.
  * @param  none.
  * @param  none.
  * @retval none.
  * @note
  *       I2C example main function.
  *       You need to configure relevant macro that open the specifical example.
  *       Particularly, Ensuring only one macro work is important.
  */
void example_i2c(void)
{

/** 
  * @brief  This example shows how to use I2C to tansmit.
  * @param  none.
  * @param  none.
  * @retval none.
  */
#if EXAMPLE_I2C_TRANSMIT
    example_i2c_transmit();
#endif


/** 
  * @brief  This example shows how to use I2C interrupt.
  * @param  none.
  * @param  none.
  * @retval none.
  */
#if EXAMPLE_I2C_USE_IRQ
    example_i2c_use_irq();
#endif


/** 
  * @brief  This example shows how to configure I2C module through IOCTL_CMD.
  * @param  none.
  * @param  none.
  * @retval none.
  */
#if EXAMPLE_I2C_USE_IOCTL_CMD
    example_i2c_use_ioctl_cmd();
#endif

}
#endif 
  
  
  
  
  
/*************************** (C) COPYRIGHT 2022 TAIXIN-SEMI ***** END OF FILE *****/