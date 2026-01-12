#include "sys_config.h"
#include "typesdef.h"
#include "list.h"
#include "dev.h"
#include "devid.h"
#include "osal/string.h"
#include "osal/semaphore.h"
#include "osal/mutex.h"
#include "osal/timer.h"
#include "osal/task.h"

#include "hal/uart.h"
#include "hal/i2c.h"
#include "hal/timer_device.h"
#include "hal/pwm.h"
#include "hal/capture.h"
#include "hal/dma.h"
#include "hal/netdev.h"
#include "hal/spi.h"
#include "hal/spi_nor.h"
#include "lib/ota/fw.h"
#include "lib/syscfg/syscfg.h"
#include "lib/net/ethphy/eth_mdio_bus.h"
#include "lib/net/ethphy/eth_phy.h"
#include "lib/net/ethphy/phy/ip101g.h"

#include "dev/uart/hguart_v2.h"
#include "dev/uart/hguart_v4.h"
#include "dev/dma/dw_dmac.h"
#include "dev/gpio/hggpio_v4.h"
#include "dev/dma/hg_m2m_dma.h"
#include "dev/usb/hgusb20_v1_dev_api.h"
#include "dev/emac/hg_gmac_eva_v2.h"
#include "dev/crc/hg_crc.h"
#include "dev/timer/hgtimer_v4.h"
#include "dev/timer/hgtimer_v5.h"
#include "dev/timer/hgtimer_v7.h"
#include "dev/spi/hgspi_v3.h"
#include "dev/spi/hgspi_xip.h"
#include "dev/adc/hgadc_v0.h"
#include "dev/i2c/hgi2c_v1.h"
#include "dev/sysaes/hg_sysaes_v3.h"
#include "dev/xspi/hg_xspi.h"
#include "dev/xspi/hg_xspi_psram.h"
#include "syscfg.h"

extern struct dma_device *m2mdma;
extern void *console_handle;

struct hgusb20_os_dev usb20_os_dev;
struct hgusb20_dev usb20_dev = {
    .usb_hw = (void *)HG_USB20_DEVICE_BASE,
	.usb_os_msg = &usb20_os_dev,
    .ep_irq_num = USB20MC_IRQn,
    .dma_irq_num = USB20DMA_IRQn,
};

struct hg_crc crc32_module = {
    .hw = (void *)HG_CRC32_BASE,
    .irq_num = CRC_IRQn,
};

struct hg_sysaes_v3 sysaes = {
    .hw = (void *)HG_SYSAES_BASE,
    .irq_num = SPACC_PKA_IRQn,
};

struct hguart_v2 uart0 = {
    .hw      = HG_UART0_BASE,
    .irq_num = UART0_IRQn
};

struct hguart_v4 uart4 = {
    .hw           = HG_UART4_BASE,
    .irq_num      = UART4_IRQn,
    .comm_irq_num = UART45_IRQn,
};

struct hguart_v4 uart5 = {
    .hw           = HG_UART5_BASE,
    .irq_num      = UART5_IRQn,
    .comm_irq_num = UART45_IRQn,
};

struct hggpio_v4 gpioa = {
    .hw           = HG_GPIOA_BASE,
    .comm_irq_num = GPIOABCE_IRQn,
    .irq_num      = GPIOA_IRQn,
    .pin_num      = {PA_0, PA_15},
};

struct hggpio_v4 gpiob = {
    .hw           = HG_GPIOB_BASE,
    .comm_irq_num = GPIOABCE_IRQn,
    .irq_num      = GPIOB_IRQn,
    .pin_num      = {PB_0, PB_15},
};

struct hggpio_v4 gpioc = {
    .hw           = HG_GPIOC_BASE,
    .comm_irq_num = GPIOABCE_IRQn,
    .irq_num      = GPIOC_IRQn,
    .pin_num = {PC_0, PC_15},
};

struct hggpio_v4 gpioe = {
    .hw           = HG_GPIOE_BASE,
    .comm_irq_num = GPIOABCE_IRQn,
    .irq_num      = GPIOE_IRQn,
    .pin_num      = {PE_0, PE_15},
};


struct mem_dma_dev mem_dma = {
    .hw      = (void *)M2M_DMA_BASE,
    .irq_num = M2M0_IRQn,	
};

struct hgtimer_v4 timer0 = {
    .hw      = TIMER0_BASE,
    .irq_num = TIM0_IRQn,
};

struct hgtimer_v4 timer1 = {
    .hw      = TIMER1_BASE,
    .irq_num = TIM1_IRQn,
};

struct hgtimer_v4 timer2 = {
    .hw      = TIMER2_BASE,
    .irq_num = TIM2_IRQn,
};

struct hgtimer_v7 simtimer0 = {
    .hw      = SIMPLE_TIMER0_BASE,
    .irq_num = STMR012345_IRQn,
};

struct hgadc_v0 adc = {
    .hw      = ADKEY_BASE,
    .irq_num = ADKEY01_IRQn,
};


struct hgcqspi cqspi = {
    .hw = (void *)QSPI_BASE,
    .irq_num = QSPI_IRQn,
    .opened = 0,
};

struct hg_xspi xspi = {
    .hw = (void *)HG_OSPI_BASE,
    .irq_num = OSPI_IRQn,
    .opened = 0,
};


struct hgspi_v3 spi0 = {
    .hw      = SPI0_BASE,
    .irq_num = SPI0_IRQn,
};

struct hgspi_v3 spi1 = {
    .hw      = SPI1_BASE,
    .irq_num = SPI1_IRQn,
};

struct hgspi_v3 spi2 = {
    .hw      = SPI2_BASE,
    .irq_num = SPI2_IRQn,
};


struct hgspi_xip spi7 = {
    .hw      = QSPI_BASE,
};

struct hgi2c_v1 iic1 = {
    .hw      = IIC1_BASE,
    .irq_num = SPI1_IRQn,
};

struct hgi2c_v1 iic2 = {
    .hw      = IIC2_BASE,
    .irq_num = SPI2_IRQn,
};

#ifdef PSRAM_EN
struct spi_nor_flash flash0 = {
    .spidev      = (struct spi_device *) &spi0,
    .spi_config  = {12000000, SPI_CLK_MODE_0, SPI_WIRE_NORMAL_MODE, 0},
    .vendor_id   = 0,
    .product_id  = 0,
    .size        = 0x200000, /* Special External-Flash Size */
    .block_size  = 0x10000,
    .sector_size = 0x1000,
    .page_size   = 256,
    .mode        = SPI_NOR_NORMAL_SPI_MODE,
};
#else
struct spi_nor_flash flash0 = {
    .spidev      = (struct spi_device *) &spi7,
    .spi_config  = {12000000, SPI_CLK_MODE_0, SPI_WIRE_NORMAL_MODE, 0},
    .vendor_id   = 0,
    .product_id  = 0,
    .size        = 0x200000,     /* Special External-Flash Size */
    .block_size  = 0x10000,
    .sector_size = 0x1000,
    .page_size   = 4096,
    .mode        = SPI_NOR_XIP_MODE,
};
#endif

void device_init(void)
{
    int32 flash_size = sysctrl_get_chip_flash_size();
    if (flash_size > 0) {
        flash0.size = flash_size;
    }

    hggpio_v4_attach(HG_GPIOA_DEVID, &gpioa);
    hggpio_v4_attach(HG_GPIOB_DEVID, &gpiob);
    hggpio_v4_attach(HG_GPIOC_DEVID, &gpioc);
    hggpio_v4_attach(HG_GPIOE_DEVID, &gpioe);
    hgadc_v0_attach(HG_ADC0_DEVID, &adc);
    hguart_v2_attach(HG_UART0_DEVID, &uart0);
    hguart_v4_attach(HG_UART4_DEVID, &uart4);
    hguart_v4_attach(HG_UART5_DEVID, &uart5);
    hg_m2m_dma_dev_attach(HG_M2MDMA_DEVID, &mem_dma);
    hgtimer_v4_attach(HG_TIMER0_DEVID, &timer0);
    hg_crc_attach(HG_CRC_DEVID, &crc32_module);
    hg_sysaes_v3_attach(HG_HWAES0_DEVID, &sysaes);
    hgspi_v3_attach(HG_SPI0_DEVID, &spi0);
    hgspi_xip_attach(HG_SPI7_DEVID, &spi7);
    spi_nor_attach(&flash0, HG_FLASH0_DEVID);
    hgi2c_v1_attach(HG_I2C1_DEVID, &iic1);
    hgi2c_v1_attach(HG_I2C2_DEVID, &iic2);
#if USB_EN
#if USB_HOST_EN
    hgusb20_host_attach(HG_USBDEV_DEVID, &usb20_dev);
#else
    hgusb20_dev_attach(HG_USBDEV_DEVID, &usb20_dev);
#endif
#endif
    uart_open((struct uart_device *)&uart0, 921600);
    m2mdma = (struct dma_device *)&mem_dma;
    console_handle = &uart0;
}

struct gpio_device *gpio_get(uint32 pin)
{
    if (pin >= gpioa.pin_num[0] && pin <= gpioa.pin_num[1]) {
        return (struct gpio_device *)&gpioa;
    } else if (pin >= gpiob.pin_num[0] && pin <= gpiob.pin_num[1]) {
        return (struct gpio_device *)&gpiob;
    } else if (pin >= gpioc.pin_num[0] && pin <= gpioc.pin_num[1]) {
        return (struct gpio_device *)&gpioc;
    } else if (pin >= gpioe.pin_num[0] && pin <= gpioe.pin_num[1]) {
        return (struct gpio_device *)&gpioe;
    }
    return NULL;
}

int32 syscfg_info_get(struct syscfg_info *pinfo)
{
#if SYSCFG_ENABLE
    pinfo->flash1 = &flash0;
    pinfo->flash2 = &flash0;
    pinfo->size  = pinfo->flash1->sector_size;
    pinfo->addr1 = pinfo->flash1->size - (2 * pinfo->size);
    pinfo->addr2 = pinfo->flash1->size - pinfo->size;
    pinfo->erase_mode = SYSCFG_ERASE_MODE_SECTOR;
    ASSERT((pinfo->addr1 & ~(pinfo->flash1->sector_size - 1)) == pinfo->addr1);
    ASSERT((pinfo->addr2 & ~(pinfo->flash2->sector_size - 1)) == pinfo->addr2);
    ASSERT((pinfo->size >= sizeof(struct sys_config)) &&
           (pinfo->size == (pinfo->size & ~(pinfo->flash1->sector_size - 1))));
    return 0;
#else
    return -1;
#endif
}

int32 ota_fwinfo_get(struct ota_fwinfo *pinfo)
{
#if 1
    pinfo->flash0 = &flash0;
    pinfo->flash1 = &flash0;
    pinfo->addr0  = 0;
    pinfo->addr1  = flash0.size / 2;
    return 0;
#else
    return -1;
#endif
}

