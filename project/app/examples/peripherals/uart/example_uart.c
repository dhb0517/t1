/**
  ******************************************************************************
  * @file    project\txw80x\examples\peripherals\uart\example_uart.c
  * @author  TAIXIN-SEMI Application Team
  * @version V1.0.0
  * @date    23-11-2022
  * @brief   This file contains UART examples.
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
#include "hal/uart.h"
#include "hal/gpio.h"

#ifdef EXAMPLE_UART

/* Private macro -------------------------------------------------------------*/

#define EXAMPLE_UART_TRANSMIT_BY_CPU                        (0)

#define EXAMPLE_UART_TRANSMIT_BY_DMA                        (0)

#define EXAMPLE_UART_USE_IRQ                                (0) 

#define EXAMPLE_UART_USE_IOCTL_CMD                          (0) 

#define EXAMPLE_UART_RS485                                  (1)

#define EXAMPLE_UART45_RS485                                (0)


/** 
  * @brief  This example shows how to configure UART module through IOCTL_CMD.
  * @param  none.
  * @param  none.
  * @retval none.
  */
#if EXAMPLE_UART_USE_IOCTL_CMD
int32 example_uart_use_ioctl_cmd(void)
{
    struct uart_device *p_uart = NULL;
    uint8 str[] = "TAIXIN-SEMI SDK, UART example test\r\n";

    p_uart = (struct uart_device *)dev_get(HG_UART0_DEVID);

    if (!p_uart) {
        return RET_ERR;
    }

    /*!
     * open UART with 115200 baudrate.
     */
    uart_open(p_uart, 115200);

    /*!
     * configure UART baudrate, using "uart_ioctl" API.
     */
    uart_ioctl(p_uart, UART_IOCTL_CMD_SET_BAUDRATE, 921600, 0);

    uart_puts(p_uart, str, sizeof(str));

    while (1) {
        os_sleep_ms(10);
    }
}
#endif






/** 
  * @brief  This example shows how to use UART interrupt.
  * @param  none.
  * @param  none.
  * @retval none.
  */
#if EXAMPLE_UART_USE_IRQ
uart_irq_hdl example_uart_irq_hdl(uint32 irq, uint32 irq_data, uint32 param1, uint32 param2)
{
    uint8 str_timeout[] = "T OUT\r\n";
    struct uart_device *p_uart = (struct uart_device *)irq_data;
    
    if (irq == UART_IRQ_FLAG_TIME_OUT) {
        uart_puts(p_uart, str_timeout, sizeof(str_timeout));
    }

    return RET_OK;
}

int32 example_uart_use_irq(void)
{
    struct uart_device *p_uart = NULL;

    p_uart = (struct uart_device *)dev_get(HG_UART0_DEVID);

    if (!p_uart) {
        return RET_ERR;
    }

    /*!
     * open UART with 115200 baudrate.
     */
    uart_open(p_uart, 115200);

    /*!
     * request UART received timeout interrupt.
     * note: timeout is vaild until received 1 frame data successfuly.
     */
    uart_request_irq(p_uart, (uart_irq_hdl)example_uart_irq_hdl, UART_IRQ_FLAG_TIME_OUT, (uint32)p_uart);

    /*!
     * configure UART received timeout, using "uart_ioctl" API.
     * note: timeout is vaild until received 1 frame data successfuly.
     * timeout time formula: 11520 * (1/115200) = 0.1(s)
     */
    uart_ioctl(p_uart, UART_IOCTL_CMD_SET_TIME_OUT, 11520, 1);

    while (1) {
        os_sleep_ms(10);
    }
}
#endif


/** 
  * @brief  This example shows how to use DMA to send/get data.
  * @param  none.
  * @param  none.
  * @retval none.
  */
#if EXAMPLE_UART_TRANSMIT_BY_DMA

#define RECEIVE_LENGTH    (1)

volatile uint8 g_rbuf_index = 0;
volatile uint8 g_tbuf_index = 0;

/*!
 * global variable for receiving data.
 */
uint8 g_rec_buf[2][RECEIVE_LENGTH];

/*!
 * semaphore for informing data which has been received successfully by DMA.
 */
struct os_semaphore os_sema_dma_rx_done;

uart_irq_hdl example_uart_irq_hdl(uint32 irq, uint32 irq_data, uint32 param1, uint32 param2)
{

    struct uart_device *p_uart = (struct uart_device *)irq_data;

    if (irq == UART_IRQ_FLAG_DMA_RX_DONE) {
        g_rbuf_index = (g_rbuf_index + 1) % 2;

        /*!
         * for next receive, configure UART DMA rx parameter: address and length.
         */
        uart_gets(p_uart, g_rec_buf[g_rbuf_index], RECEIVE_LENGTH);

        /*!
         * send "os_sema_dma_rx_done" semaphore when data received successfully.
         */
        os_sema_up(&os_sema_dma_rx_done);
    }

    return RET_OK;
}

int32 example_uart_transmit_by_dma(void)
{
    struct uart_device *p_uart = NULL;

    p_uart = (struct uart_device *)dev_get(HG_UART0_DEVID);

    if (!p_uart) {
        return RET_ERR;
    }


    g_rbuf_index = 0;
    g_tbuf_index = 0;
    os_memset((void *)g_rec_buf, 0, sizeof(g_rec_buf)/sizeof(g_rec_buf[0]));

    /*!
     * init semaphore.
     */
    os_sema_init(&os_sema_dma_rx_done, 0);

    /*!
     * open UART with 115200 baudrate.
     */
    uart_open(p_uart, 115200);

    /*!
     * configure UART to get/send data by DMA, using "uart_ioctl" API.
     */
    uart_ioctl(p_uart, UART_IOCTL_CMD_USE_DMA, 1, 0);

    /*!
     * request UART DMA received completely interrupt.
     */
    uart_request_irq(p_uart, (uart_irq_hdl)example_uart_irq_hdl, UART_IRQ_FLAG_DMA_RX_DONE, (uint32)p_uart);

    /*!
     * configure UART DMA rx parameter: address and length.
     */
    uart_gets(p_uart, g_rec_buf[g_rbuf_index], RECEIVE_LENGTH);

    while (1) {
        /*!
         * wait for "os_sema_dma_rx_done" semaphore in the "example_uart_irq_hdl" interrupt function.
         */
        os_sema_down(&os_sema_dma_rx_done, osWaitForever);

        /*!
         * UART DMA send data which has been received .
         */
        uart_puts(p_uart, g_rec_buf[g_tbuf_index], RECEIVE_LENGTH);

        g_tbuf_index = (g_tbuf_index + 1) % 2;
    }
}
#endif


/** 
  * @brief  This example shows how to use CPU to send/get data.
  * @param  none.
  * @param  none.
  * @retval none.
  */
#if EXAMPLE_UART_TRANSMIT_BY_CPU

/*!
 * semaphore for informing data which has been received successfully.
 */
struct os_semaphore os_sema_rx_byte_done;

/*!
 * global variable for receiving data.
 */
volatile uint8      g_rec_buf;

uart_irq_hdl example_uart_irq_hdl(uint32 irq, uint32 irq_data, uint32 param1, uint32 param2)
{
    if (irq == UART_IRQ_FLAG_RX_BYTE) {

        /*!
         * update the "g_rec_buf" buf to next send.
         */
        g_rec_buf = param1;

        /*!
         * send "os_sema_rx_byte_done" semaphore when data received successfully.
         */
        os_sema_up(&os_sema_rx_byte_done);
    }

    return RET_OK;
}

int32 example_uart_transmit_by_cpu(void)
{
    struct uart_device *p_uart = NULL;
    g_rec_buf = 0;

    p_uart = (struct uart_device *)dev_get(HG_UART0_DEVID);

    if (!p_uart) {
        return RET_ERR;
    }

    /*!
     * init semaphore.
     */
    os_sema_init(&os_sema_rx_byte_done, 0);

    /*!
     * open UART with 115200 baudrate.
     */
    uart_open(p_uart, 115200);

    /*!
     * request UART received completely 1 frame data interrupt.
     */
    uart_request_irq(p_uart, (uart_irq_hdl)example_uart_irq_hdl, UART_IRQ_FLAG_RX_BYTE, (uint32)p_uart);
    
    while (1) {
        /*!
         * wait for "os_sema_rx_byte_done" semaphore in the "example_uart_irq_hdl" interrupt function.
         */
        os_sema_down(&os_sema_rx_byte_done, osWaitForever);

        /*!
         * UART send data which has been received.
         */
        uart_putc(p_uart, g_rec_buf);
    }
}
#endif

/** 
  * @brief  UART example main function.
  * @param  none.
  * @param  none.
  * @retval none.
  */
#if EXAMPLE_UART_RS485
#define RECEIVE_LENGTH    (2047)

volatile uint8 g_rbuf_index = 0;
volatile uint8 g_tbuf_index = 0;

/*!
 * global variable for receiving data.
 */
uint8 g_rec_buf[2][RECEIVE_LENGTH];

/*!
 * semaphore for informing data which has been received successfully by DMA.
 */
struct os_semaphore os_sema_dma_rx_done;

/*!
 * semaphore for informing data which has been received successfully by DMA.
 */
struct os_semaphore os_sema_dma_tx_done;

uart_irq_hdl example_uart_irq_hdl(uint32 irq, uint32 irq_data, uint32 param1, uint32 param2)
{
    struct uart_device *p_uart = (struct uart_device *)irq_data;

    if (irq == UART_IRQ_FLAG_DMA_TX_DONE) {
        os_printf("TX_DONE\n");

        /*!
         * send "os_sema_dma_rx_done" semaphore when data received successfully.
         */
        os_sema_up(&os_sema_dma_tx_done);
    }

    if (irq == UART_IRQ_FLAG_DMA_RX_DONE) {
        os_printf("RX_DONE\n");

        /*!
         * send "os_sema_dma_rx_done" semaphore when data received successfully.
         */
        os_sema_up(&os_sema_dma_rx_done);
    }

    if (irq == UART_IRQ_FLAG_TIME_OUT) {
        os_printf("TIME_OUT\n");

        g_rbuf_index = (g_rbuf_index + 1) % 2;
        /*!
         * for next receive, configure UART DMA rx parameter: address and length.
         */
        uart_gets(p_uart, g_rec_buf[g_rbuf_index], RECEIVE_LENGTH);
    }

    if (irq == UART_IRQ_FLAG_FRAME_ERR) {
        os_printf("FRAME_ERR\n");

    }
    return RET_OK;
}

int32 example_uart0_rs485_by_dma(void)
{
    struct uart_device *p_uart = NULL;

    p_uart = (struct uart_device *)dev_get(HG_UART0_DEVID);

    if (!p_uart) {
        return RET_ERR;
    }

    g_rbuf_index = 0;
    g_tbuf_index = 1;
    os_memset((void *)g_rec_buf, 0, sizeof(g_rec_buf)/sizeof(g_rec_buf[0]));
    os_memset((void *)g_rec_buf, 0, sizeof(g_rec_buf)/sizeof(g_rec_buf[1]));
    
    g_rec_buf[0][0] = 0x01;
    g_rec_buf[1][0] = 0x01;
    /*!
     * init semaphore.
     */
    os_sema_init(&os_sema_dma_rx_done, 0);
    os_sema_init(&os_sema_dma_tx_done, 0);

    /*!
     * open UART with 115200 baudrate.
     */
    uart_open(p_uart, 115200);
    
    /*!
     * configure UART send parity by EVEN, using "uart_ioctl" API.
     */
//    uart_ioctl(p_uart, UART_IOCTL_CMD_SET_PARITY, 2, 0);

    /*!
     * configure UART to get/send data by DMA, using "uart_ioctl" API.
     */
    uart_ioctl(p_uart, UART_IOCTL_CMD_USE_DMA, 1, 0);
    
    /*!
     * configure UART to RS485 mode, using "uart_ioctl" API.
     */
    uart_ioctl(p_uart, UART_IOCTL_CMD_SET_RS485_EN, 1, 0);

    /*!
     * request UART DMA received completely interrupt.
     */
    uart_request_irq(p_uart, (uart_irq_hdl)example_uart_irq_hdl, UART_IRQ_FLAG_DMA_RX_DONE, (uint32)p_uart);
    
    /*!
     * request UART DMA received completely interrupt.
     */
    uart_request_irq(p_uart, (uart_irq_hdl)example_uart_irq_hdl, UART_IRQ_FLAG_DMA_TX_DONE, (uint32)p_uart);

    /*!
     * request UART frame error interrupt.
     * note: frame error is vaild until received 3.5 bytes data successfuly.
     */
    uart_request_irq(p_uart, (uart_irq_hdl)example_uart_irq_hdl, UART_IRQ_FLAG_FRAME_ERR, (uint32)p_uart);

    /*!
     * request UART received timeout interrupt.
     * note: timeout is vaild until received 1 frame data successfuly.
     */
    uart_request_irq(p_uart, (uart_irq_hdl)example_uart_irq_hdl, UART_IRQ_FLAG_TIME_OUT, (uint32)p_uart);

    /*!
     * configure UART received timeout, using "uart_ioctl" API.
     * note: timeout is vaild until received 1 frame data successfuly.
     * timeout time formula: 11520 * (1/115200) = 0.1(s)
     */
    uart_ioctl(p_uart, UART_IOCTL_CMD_SET_TIME_OUT, 11520, 1);

    /*!
     * configure UART DMA rx parameter: address and length.
     */
    uart_gets(p_uart, g_rec_buf[g_rbuf_index], RECEIVE_LENGTH);
    uart_puts(p_uart, g_rec_buf[g_tbuf_index], RECEIVE_LENGTH);
    
    while (1) {
        /*!
         * wait for "os_sema_dma_rx_done" semaphore in the "example_uart_irq_hdl" interrupt function.
         */
        os_sema_down(&os_sema_dma_rx_done, osWaitForever);

        os_sleep_ms(10);
    }
}
#endif

/** 
  * @brief  Simple UART example main function.
  * @param  none.
  * @param  none.
  * @retval none.
  */
#if EXAMPLE_UART45_RS485
#define RECEIVE_LENGTH    (2)

volatile uint8 g_rbuf_index = 0;
volatile uint8 g_tbuf_index = 0;

/*!
 * global variable for receiving data.
 */
uint8 g_rec_buf[2][RECEIVE_LENGTH];

/*!
 * semaphore for informing data which has been received successfully by DMA.
 */
struct os_semaphore os_sema_dma_rx_done;

uart_irq_hdl example_simple_uart_irq_hdl(uint32 irq, uint32 irq_data, uint32 param1, uint32 param2)
{
    struct uart_device *p_uart = (struct uart_device *)irq_data;

    if (irq == UART_IRQ_FLAG_DMA_TX_DONE) {
        os_printf("TX_DONE\n");
    }

    if (irq == UART_IRQ_FLAG_FRAME_ERR) {
        os_printf("FRAME_ERR\n");
    }

    if (irq == UART_IRQ_FLAG_DMA_RX_DONE) {
        os_printf("RX_DONE\n");
		
        /*!
         * send "os_sema_dma_rx_done" semaphore when data received successfully.
         */
        os_sema_up(&os_sema_dma_rx_done);
    }

    if (irq == UART_IRQ_FLAG_TIME_OUT) {
        os_printf("TIME_OUT\n");
        g_rbuf_index = (g_rbuf_index + 1) % 2;
        
        /*!
         * for next receive, configure UART DMA rx parameter: address and length.
         */
        uart_gets(p_uart, g_rec_buf[g_rbuf_index], RECEIVE_LENGTH);
    }
    
    return RET_OK;
}

int32 example_uart45_rs485_by_dma(void)
{
    struct uart_device *p_uart4 = NULL;
    struct uart_device *p_uart5 = NULL;
    
    p_uart4 = (struct uart_device *)dev_get(HG_UART4_DEVID);
    p_uart5 = (struct uart_device *)dev_get(HG_UART5_DEVID);

    if (!p_uart4 || !p_uart5) {
        return RET_ERR;
    }

    g_rbuf_index = 0;
    g_tbuf_index = 0;
    os_memset((void *)g_rec_buf, 0, sizeof(g_rec_buf)/sizeof(g_rec_buf[0]));

    g_rec_buf[0][0] = 0x01;
    g_rec_buf[1][0] = 0x01;

    /*!
     * init semaphore.
     */
    os_sema_init(&os_sema_dma_rx_done, 0);

    /*!
     * open UART with 115200 baudrate.
     */
    uart_open(p_uart4, 115200);
    uart_open(p_uart5, 115200);
    
    /*!
     * configure UART to get/send data by DMA, using "uart_ioctl" API.
     */
    uart_ioctl(p_uart4, UART_IOCTL_CMD_USE_DMA, 1, 0);
    uart_ioctl(p_uart5, UART_IOCTL_CMD_USE_DMA, 1, 0);

    /*!
     * configure UART set rs485 DMA send, using "uart_ioctl" API.
     */
    uart_ioctl(p_uart4, UART_IOCTL_CMD_SET_RS485_EN, 1, 0);
//    uart_ioctl(p_uart5, UART_IOCTL_CMD_SET_RS485_EN, 1, 0);

    /*!
     * request UART DMA transmit completely interrupt.
     */
    uart_request_irq(p_uart4, (uart_irq_hdl)example_simple_uart_irq_hdl, UART_IRQ_FLAG_DMA_TX_DONE, (uint32)p_uart4);

    /*!
     * request UART DMA received completely interrupt.
     */
    uart_request_irq(p_uart5, (uart_irq_hdl)example_simple_uart_irq_hdl, UART_IRQ_FLAG_DMA_RX_DONE, (uint32)p_uart5);

    /*!
     * request UART frame error interrupt.
     * note: frame error is vaild until received 3.5 bytes data successfuly.
     */
    uart_request_irq(p_uart5, (uart_irq_hdl)example_simple_uart_irq_hdl, UART_IRQ_FLAG_FRAME_ERR, (uint32)p_uart5);

    /*!
     * request UART received timeout interrupt.
     * note: timeout is vaild until received 1 frame data successfuly.
     */
    uart_request_irq(p_uart5, (uart_irq_hdl)example_simple_uart_irq_hdl, UART_IRQ_FLAG_TIME_OUT, (uint32)p_uart5);

    /*!
     * configure UART received timeout, using "uart_ioctl" API.
     * note: timeout is vaild until received 1 frame data successfuly.
     * timeout time formula: 11520 * (1/115200) = 0.1(s)
     */
    uart_ioctl(p_uart5, UART_IOCTL_CMD_SET_TIME_OUT, 11520, 1);

    /*!
     * configure UART DMA rx parameter: address and length.
     */
    uart_gets(p_uart5, g_rec_buf[g_rbuf_index], RECEIVE_LENGTH);
    uart_puts(p_uart4, g_rec_buf[g_tbuf_index], RECEIVE_LENGTH);

    while (1) {
        /*!
         * wait for "os_sema_dma_rx_done" semaphore in the "example_simple_uart_irq_hdl" interrupt function.
         */
        os_sema_down(&os_sema_dma_rx_done, osWaitForever);
        
        os_sleep_ms(5);
    }
}
#endif


/** 
  * @brief  UART example main function.
  * @param  none.
  * @param  none.
  * @retval none.
  * @note
  *       UART example main function.
  *       You need to configure relevant macro that open the specifical example.
  *       Particularly, Ensuring only one macro work is important.
  */
void example_uart(void)
{

/** 
  * @brief  This example shows how to use CPU to send/get data.
  * @param  none.
  * @param  none.
  * @retval none.
  */
#if EXAMPLE_UART_TRANSMIT_BY_CPU
    example_uart_transmit_by_cpu();
#endif


/** 
  * @brief  This example shows how to use DMA to send/get data.
  * @param  none.
  * @param  none.
  * @retval none.
  */
#if EXAMPLE_UART_TRANSMIT_BY_DMA
    example_uart_transmit_by_dma();
#endif


/** 
  * @brief  This example shows how to use UART interrupt.
  * @param  none.
  * @param  none.
  * @retval none.
  */
#if EXAMPLE_UART_USE_IRQ
    example_uart_use_irq();
#endif


/** 
  * @brief  This example shows how to configure UART module through IOCTL_CMD.
  * @param  none.
  * @param  none.
  * @retval none.
  */
#if EXAMPLE_UART_USE_IOCTL_CMD
    example_uart_use_ioctl_cmd();
#endif

/** 
  * @brief  UART example main function.
  * @param  none.
  * @param  none.
  * @retval none.
  */
#if EXAMPLE_UART_RS485
    example_uart0_rs485_by_dma();
#endif

/** 
  * @brief  Simple UART example main function.
  * @param  none.
  * @param  none.
  * @retval none.
  */
#if EXAMPLE_UART45_RS485
    example_uart45_rs485_by_dma();
#endif

}
#endif 
  
  
  
  
  
/*************************** (C) COPYRIGHT 2022 TAIXIN-SEMI ***** END OF FILE *****/