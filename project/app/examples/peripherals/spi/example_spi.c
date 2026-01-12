/**
  ******************************************************************************
  * @file    project\txw80x\examples\peripherals\spi\example_spi.c
  * @author  TAIXIN-SEMI Application Team
  * @version V1.0.0
  * @date    23-11-2022
  * @brief   This file contains SPI examples.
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
#include "hal/spi.h"

#ifdef EXAMPLE_SPI

/* Private macro -------------------------------------------------------------*/

#define EXAMPLE_SPI_TRANSMIT                                                 (0)

#define EXAMPLE_SPI_USE_IRQ                                                  (0)

#define EXAMPLE_SPI_USE_IOCTL_CMD                                            (0)


void example_spi_flash_addr(struct spi_device *spi, const void *addr_buf, uint32 size)
{
   spi_set_cs(spi, 0, 0);
   spi_write(spi, addr_buf, size);
   spi_set_cs(spi, 0, 1);
}

void example_spi_flash_write(struct spi_device *spi, const void *addr_buf, void *buf, uint32 size)
{
   spi_set_cs(spi, 0, 0);
   spi_write(spi, addr_buf, 4);
   spi_write(spi, buf, size);
   spi_set_cs(spi, 0, 1);
}


void example_spi_flash_read(struct spi_device *spi, const void *addr_buf,  void *buf, uint32 size)
{
   spi_set_cs(spi, 0, 0);
   spi_write(spi, addr_buf, 4);
   spi_read(spi, buf, size);
   spi_set_cs(spi, 0, 1);
}


/** 
  * @brief  This example shows how to configure SPI module through IOCTL_CMD.
  * @param  none.
  * @param  none.
  * @retval none.
  */
#if EXAMPLE_SPI_USE_IOCTL_CMD
int32 example_spi_use_ioctl_cmd(void)
{
    struct spi_device *p_spi = NULL;
    uint8 rx_buf[100]  = {0};
    uint8 tx_buf[100]  = {0};
    uint8 addr_buf[4] = {0};
    uint32 wire_mode=0;
    uint8 i =0;

   /*!
    * Initializes the send and read array.
    */
    memset(tx_buf, 0xaa, 100);
    memset(rx_buf, 0x00, 100);
    
   /*!
    * Gets a handle to SPI0.
    */
    p_spi = (struct spi_device*)dev_get(HG_SPI0_DEVID);

   /*!
    * Determines whether the SPI handle is obtained correctly.
    */
    if (!p_spi) {
        return RET_ERR;
    }
    
   /*!
    * Set the baud rate of SPI to 4000000, host mode, flag line mode, 
    * rising edge sampling and falling edge dividing data.
    */
    spi_open(p_spi, 4000000, SPI_MASTER_MODE, SPI_WIRE_NORMAL_MODE, SPI_CPOL_0_CPHA_0);

    addr_buf[0] = 0x90;
    addr_buf[1] = 0x00;
    addr_buf[2] = 0x00;
    addr_buf[3] = 0x00;

   /*!
    * Read manufacturer ID and driver ID of W25Q32FV .
    */
    example_spi_flash_read(p_spi, addr_buf, rx_buf, 2);

   /*!
    * Print the manufacturer ID and driver ID of W25Q32FV.
    */
    os_printf("Manufacturer ID:%x, Device ID:%x\r\n", rx_buf[0], rx_buf[1]);
    
    addr_buf[0] = 0x06;
    addr_buf[1] = 0x00;
    addr_buf[2] = 0x00;
    addr_buf[3] = 0x10;
    
   /*!
    * Send write enable instruction.
    */
    example_spi_flash_addr(p_spi, addr_buf, 1);
    
   /*!
    * Send zone erase instruction and address.
    */
    addr_buf[0] = 0x20;
    example_spi_flash_addr(p_spi, addr_buf, 4);
    os_sleep_ms(100);

   /*!
    * Send write enable instruction.
    */
    addr_buf[0] = 0x06;
    example_spi_flash_addr(p_spi, addr_buf, 1);
    
   /*!
    * Send data.
    */
    addr_buf[0] = 0x02;
    example_spi_flash_write(p_spi, addr_buf, tx_buf,100);
    os_sleep_ms(100);
    
   /*!
    * Read data.
    */
    addr_buf[0] = 0x03;
    example_spi_flash_read(p_spi, addr_buf, rx_buf,100);

   /*!
    * Comparison of data.
    */
    for(i=0;i<100;i++){
       if(rx_buf[i]!=tx_buf[i]) {
          os_printf("Read and write operations fail:");
          return RET_ERR;
        }
    }
    
   /*!
    * Print the manufacturer ID and driver ID.
    */ 
    os_printf("The read and write operations in standard mode are complete\n\r");
    
   /*!
    * Get the line mode pattern through the spi_ioctl() function.
    */
    wire_mode = spi_ioctl(p_spi,SPI_WIRE_MODE_GET,0,0);

    os_printf("Mode of line:%d\n\r",wire_mode);

    while (1) {
        os_sleep_ms(1);
    }
    return RET_OK;
}
#endif

/** 
  * @brief  This example shows how to use SPI interrupt.
  * @param  none.
  * @param  none.
  * @retval none.
  */
#if EXAMPLE_SPI_USE_IRQ

spi_irq_hdl example_spi_irq_hdl(uint32 irq, uint32 irq_data)
{
   /*!
    * Check whether the buf transmission is interrupted.
    */
    if (irq == SPI_IRQ_FLAG_TX_DONE) {
       os_printf("Data sending completed\r\n");
    }

   /*!
    * Check whether buf has received the interrupt.
    */
    if (irq == SPI_IRQ_FLAG_RX_DONE) {
       os_printf("Data receiving completed\r\n");
    }
    return 0;
}

int32 example_spi_use_irq(void)
{
    struct spi_device *p_spi = NULL;
    uint8 rx_buf[10]  = {0};
    uint8 addr_buf[4] = {0};

    addr_buf[0] = 0x90;
    addr_buf[1] = 0x00;
    addr_buf[2] = 0x00;
    addr_buf[3] = 0x00;

   /*!
    * Gets a handle to SPI0.
    */
    p_spi = (struct spi_device*)dev_get(HG_SPI0_DEVID);

   /*!
    * Determines whether the SPI handle is obtained correctly.
    */
    if (!p_spi) {
        return RET_ERR;
    }

   /*!
    * Set the baud rate of SPI to 4000000, host mode, flag line mode, 
    * rising edge sampling and falling edge dividing data.
    */
    spi_open(p_spi, 4000000, SPI_MASTER_MODE, SPI_WIRE_NORMAL_MODE, SPI_CPOL_0_CPHA_0);

   /*!
    * Request Tx and Rx interrupt.
    */
    spi_request_irq(p_spi, SPI_IRQ_FLAG_TX_DONE, (spi_irq_hdl) example_spi_irq_hdl,0);
    spi_request_irq(p_spi, SPI_IRQ_FLAG_RX_DONE, (spi_irq_hdl) example_spi_irq_hdl,0);

   
   /*!
    * Read manufacturer ID and driver ID of W25Q32FV .
    */
    example_spi_flash_read(p_spi, addr_buf, rx_buf, 2);

   /*!
    * Print the manufacturer ID and driver ID.
    */
    os_sleep_ms(50);
    os_printf("Manufacturer ID:%x, Device ID:%x\r\n", rx_buf[0], rx_buf[1]);


    while (1) {
        os_sleep_ms(1);
    }
    return RET_OK;
}
#endif


/** 
  * @brief  This example shows how to send/get data.
  * @param  none.
  * @param  none.
  * @retval none.
  */
#if EXAMPLE_SPI_TRANSMIT

/*!
 * @Note:
 * Read/write data over 16byte is automatically transmitted using DMA.
 */
int32 example_spi_transmit(void)
{
    struct spi_device *p_spi = NULL;
    uint8 rx_buf[256] = {0};
    uint8 tx_buf[256] = {0};
    uint8 addr_buf[4] = {0};
    uint16 i = 0;

   /*!
    * Initializes the send and read array.
    */
    memset(tx_buf, 0x55, 256);
    memset(rx_buf, 0x00, 256);
    
   /*!
    * Get a handle to SPI0.
    */
    p_spi = (struct spi_device*)dev_get(HG_SPI0_DEVID);

   /*!
    * Determine whether the SPI handle is obtained correctly.
    */
    if (!p_spi) {
        return RET_ERR;
    }
    
   /*!
    * Set the baud rate of SPI to 4000000, host mode, flag line mode, 
    * rising edge sampling and falling edge dividing data.
    */
    spi_open(p_spi, 4000000, SPI_MASTER_MODE, SPI_WIRE_NORMAL_MODE, SPI_CPOL_0_CPHA_0);

    addr_buf[0] = 0x90;
    addr_buf[1] = 0x00;
    addr_buf[2] = 0x00;
    addr_buf[3] = 0x00;

   /*!
    * Read manufacturer ID and driver ID.
    */
    example_spi_flash_read(p_spi, addr_buf, rx_buf, 2);

   /*!
    * Print the manufacturer ID and driver ID.
    */
    os_printf("Manufacturer ID:%x, Device ID:%x\r\n", rx_buf[0], rx_buf[1]);
    
    addr_buf[0] = 0x06;
    addr_buf[1] = 0x00;
    addr_buf[2] = 0x00;
    addr_buf[3] = 0x00;
    
   /*!
    * Send write enable instruction.
    */
    example_spi_flash_addr(p_spi, addr_buf, 1);

   /*!
    * Send zone erase instruction and address.
    */
    addr_buf[0] = 0x20;
    example_spi_flash_addr(p_spi, addr_buf, 4);
    os_sleep_ms(100);

   /*!
    * Send write enable instruction.
    */
    addr_buf[0] = 0x06;
    example_spi_flash_addr(p_spi, addr_buf, 1);

   /*!
    * Send the page encoding instruction and address.
    */
    addr_buf[0] = 0x02;
    addr_buf[1] = 0x00;
    addr_buf[2] = 0x00;
    addr_buf[3] = 0x00;
    
   /*!
    * Send data.
    */
    example_spi_flash_write(p_spi, addr_buf, tx_buf, 256);
    os_sleep_ms(200);

   /*!
    * Send the read data instruction and address.
    */
    addr_buf[0] = 0x03;
    addr_buf[1] = 0x00;
    addr_buf[2] = 0x00;
    addr_buf[3] = 0x00;
    
   /*!
    * Read data.
    */   
    example_spi_flash_read(p_spi, addr_buf, rx_buf, 256);

   /*!
    * Comparison of data.
    */
    for(i=0;i<256;i++){
       if(rx_buf[i]!=tx_buf[i]) {
          os_printf("Read and write operations fail:");
          return RET_ERR;
        }
    }
    
   os_printf("Read and write operations succeeded by DMA\n\r");
    
    while (1) {
        os_sleep_ms(1);
    }
    return RET_OK;
}
#endif


/** 
  * @brief  SPI example main function.
  * @param  none.
  * @param  none.
  * @retval none.
  * @note
  *       SPI example main function.
  *       You need to configure relevant macro that open the specifical example.
  *       Particularly, Ensuring only one macro work is important.
  */
void example_spi(void)
{

/** 
  * @brief  This example shows how to send/get data.
  * @param  none.
  * @param  none.
  * @retval none.
  */
#if EXAMPLE_SPI_TRANSMIT
    example_spi_transmit();
#endif


/** 
  * @brief  This example shows how to use SPI interrupt.
  * @param  none.
  * @param  none.
  * @retval none.
  */
#if EXAMPLE_SPI_USE_IRQ
    example_spi_use_irq();
#endif


/** 
  * @brief  This example shows how to configure SPI module through IOCTL_CMD.
  * @param  none.
  * @param  none.
  * @retval none.
  */
#if EXAMPLE_SPI_USE_IOCTL_CMD
    example_spi_use_ioctl_cmd();
#endif
}
#endif 
  
  
  
  
  
/*************************** (C) COPYRIGHT 2022 TAIXIN-SEMI ***** END OF FILE *****/