/**
  ******************************************************************************
  * @file    project\txw80x\examples\peripherals\pdm_iis\example_pdm_iis.c
  * @author  TAIXIN-SEMI Application Team
  * @version V1.0.0
  * @date    05-12-2022
  * @brief   This file contains PDM and IIS examples.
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
#include "osal_file.h"
#include "hal/pdm.h"
#include "hal/auadc.h"
#include "hal/audac.h"
#include "hal/gpio.h"
#include "hal/i2s.h"

#ifdef EXAMPLE_PDM_IIS

/* Private macro -------------------------------------------------------------*/

#define EXAMPLE_PDM_IIS_TEST                                                    (0)
#define EXAMPLE_PDM_USE														  (0)
#define EXAMPLE_AUD_USE														      (0)
#define EXAMPLE_PDM_SDC														  (0)
/** 
  * @brief  This example shows how to configure PDM and IIS to record and play.
  * @param  none.
  * @param  none.
  * @retval none.
  */
#if EXAMPLE_PDM_IIS_TEST

#define BUF_SIZE        10240
#define BUF_NUM         3

uint16 g_data_buf_1[BUF_SIZE] = {0};
uint16 g_data_buf_2[BUF_SIZE] = {0};
uint16 g_data_buf_3[BUF_SIZE] = {0};

struct demo_ctrl {
    struct pdm_device   *p_pdm;
    struct i2s_device   *p_i2s;
    struct sdh_device   *fatfs_sdh;
    uint16              *mic_curr_buf; 
    uint16              *mus_curr_buf;
    uint8               mic_index;
    uint8               mus_index;
    uint32              buf_size;
    uint16              *buf_addr[BUF_NUM];
    uint8               mic_flag : 1,
                        mus_flag : 1,
                        sta_flag : 1,
                        ful_flag : 1;
};

struct os_task g_pdm_fs_task;

/*!
 * mic interrupt handle function
 */
void mic_handler(uint32 flag, uint32 data)
{
    struct demo_ctrl *p_mic_irq_demo = (struct demo_ctrl *)data;

    if (PDM_IRQ_FLAG_DMA_HF == flag)
    {
        p_mic_irq_demo->mic_index++;
        if (BUF_NUM == p_mic_irq_demo->mic_index)
        {
            p_mic_irq_demo->mic_index = 0;
        }
        pdm_read (p_mic_irq_demo->p_pdm, (p_mic_irq_demo->mic_curr_buf + p_mic_irq_demo->mic_index), p_mic_irq_demo->buf_size);
    }else{
        p_mic_irq_demo->mic_flag = 1;
    }
}

/*!
 * music interrupt handle function
 */
void mus_handler(uint32 flag, uint32 data)
{
    struct demo_ctrl *p_mus_irq_demo = (struct demo_ctrl *)data;
    if (I2S_IRQ_FLAG_HALF == flag)
    {
        p_mus_irq_demo->mus_index++;
        if (BUF_NUM == p_mus_irq_demo->mus_index)
        {
            p_mus_irq_demo->mus_index = 0;
        }
        i2s_write(p_mus_irq_demo->p_i2s, (p_mus_irq_demo->mus_curr_buf + p_mus_irq_demo->mus_index), p_mus_irq_demo->buf_size);
    }else{
        p_mus_irq_demo->mus_flag = 1;
    }
}

/*!
 * task function
 */
void demo_fs_wr(uint32 data)
{
    struct demo_ctrl *p_demo = (struct demo_ctrl *)data;

    /*!
     * pdm read data to buf
     */
    pdm_read (p_demo->p_pdm, (p_demo->mic_curr_buf + p_demo->mic_index), p_demo->buf_size);

    while(1)
    {
        if ((p_demo->mic_index > 1) && !p_demo->sta_flag)
        {
            i2s_write(p_demo->p_i2s, (p_demo->mus_curr_buf + p_demo->mus_index), p_demo->buf_size);
            p_demo->sta_flag = !p_demo->sta_flag;
        }
        os_sleep_ms(10);
    }  
}

struct demo_ctrl  demo;
int32 example_pdm_iis_test(void)
{
    struct demo_ctrl  *p_demo = &demo;
    p_demo->p_i2s     = NULL;
    p_demo->p_pdm     = NULL;

    /*!
     * initialization parameter
     */
    p_demo->p_pdm        = (struct pdm_device *)dev_get(HG_PDM_DEVID);
    p_demo->p_i2s        = (struct i2s_device *)dev_get(HG_IIS0_DEVID);
    p_demo->sta_flag     = 0;
    p_demo->mic_index    = 0;
    p_demo->mus_index    = 0;
    p_demo->mic_flag     = 0;
    p_demo->mus_flag     = 0;
    p_demo->ful_flag     = 0;
    p_demo->buf_size     = BUF_SIZE;
    p_demo->buf_addr[0]  = g_data_buf_1;
    p_demo->buf_addr[1]  = g_data_buf_2;
    p_demo->buf_addr[2]  = g_data_buf_3;
    p_demo->mic_curr_buf = p_demo->buf_addr[p_demo->mic_index];
    p_demo->mus_curr_buf = p_demo->buf_addr[p_demo->mus_index];
    
    if (!p_demo->p_pdm || !p_demo->p_i2s)
    {
        return RET_ERR;
    }

    /*!
     * init the module PDM
     */
    pdm_open(p_demo->p_pdm, PDM_SAMPLE_FREQ_16K, PDM_CHANNEL_STEREO);

    /**
     * request interrupt for the module PDM
     */
    pdm_request_irq(p_demo->p_pdm, PDM_IRQ_FLAG_DMA_OV | PDM_IRQ_FLAG_DMA_HF, mic_handler, (uint32)p_demo);

    /*!
     * init the module IIS
     */
    i2s_open(p_demo->p_i2s, I2S_MODE_MASTER, I2S_SAMPLE_FREQ_16K, I2S_SAMPLE_BITS_16BITS);

    /*!
     * config the module IIS
     * note : I2S_IOCTL_CMD_SET_DATA_FMT : config IIS data format
     *        I2S_DATA_FMT_LSB : IIS left justified format
     */
    i2s_ioctl(p_demo->p_i2s, I2S_IOCTL_CMD_SET_DATA_FMT, I2S_DATA_FMT_LSB);

    /**
     * request interrupt for the module IIS
     */
    i2s_request_irq(p_demo->p_i2s, I2S_IRQ_FLAG_FULL | I2S_IRQ_FLAG_HALF, mus_handler, (uint32)p_demo);

    OS_TASK_INIT("demo_fs_task",  &g_pdm_fs_task, demo_fs_wr, (uint32)p_demo, OS_TASK_PRIORITY_NORMAL, 5120);

    while (1) {
        os_sleep_ms(100);
    }

}
#endif


#if EXAMPLE_PDM_USE
uint16  __attribute__((aligned(4))) g_buf[2][2048];
volatile uint16 *r_buf;
volatile uint16 *w_buf;
volatile uint32 s_flag = 0;
void *audio_pdm_irq(uint32 irq, uint32 irq_data)
{
	
	struct pdm_device* p_pdm = irq_data;
	if(irq == PDM_IRQ_FLAG_DMA_HF) {
		r_buf = w_buf;
		pdm_read(p_pdm, r_buf, 2048*2);
	} else if(irq == PDM_IRQ_FLAG_DMA_OV) {
		if(r_buf != g_buf[0]) {
			w_buf = g_buf[0];
		} else {
			w_buf = g_buf[1];
		}
		s_flag = 1;
	}
}

void example_pdm_use()
{
	uint16* pdm16 = NULL;
	struct pdm_device* p_pdm = (struct pdm_device*) dev_get(HG_PDM0_DEVID);
	struct audac_device* p_audac = (struct audac_device*)dev_get(HG_AUDAC_DEVID);
	audac_open(p_audac, AUDAC_SAMPLE_RATE_16K);
	pdm_open(p_pdm, PDM_SAMPLE_FREQ_16K, PDM_CHANNEL_LEFT);
	r_buf = g_buf[0];
	w_buf = g_buf[1];
	pdm_request_irq(p_pdm, PDM_IRQ_FLAG_DMA_OV, (pdm_irq_hdl)audio_pdm_irq, (uint32_t)p_pdm);
	pdm_request_irq(p_pdm, PDM_IRQ_FLAG_DMA_HF, (pdm_irq_hdl)audio_pdm_irq, (uint32_t)p_pdm);  
	pdm_read(p_pdm, r_buf, 2048*2);
	while(1)
	{
		while(!s_flag)
			;
		s_flag = 0;
		audac_write(p_audac, w_buf, 2048*2);
	}
}
#endif




#if EXAMPLE_PDM_SDC
extern bool fatfs_register();
uint16  __attribute__((aligned(4))) g_buf[2][1024];
uint16 *r_buf;
uint16 *w_buf;
volatile uint32 s_flag =0;
void *audio_pdm_irq(uint32 irq, uint32 irq_data)
{
	struct pdm_device* p_pdm =irq_data;
	if(irq == PDM_IRQ_FLAG_DMA_HF) {
		r_buf = w_buf;
		pdm_read(p_pdm, r_buf, 2048);
	} else if(irq == PDM_IRQ_FLAG_DMA_OV) {
		if(r_buf != g_buf[0]) {
			w_buf = g_buf[0];
		} else {
			w_buf = g_buf[1];
		}
		s_flag = 1;
		_os_printf("%d",s_flag);
	}	
}

#define RECORD_TIME (12000)   
void example_pdm_sdc()
{
	F_FILE *fd = NULL;
	struct pdm_device* p_pdm = (struct pdm_device*) dev_get(HG_PDM0_DEVID);
	pdm_open(p_pdm, PDM_SAMPLE_FREQ_16K, PDM_CHANNEL_LEFT);
	pdm_request_irq(p_pdm, PDM_IRQ_FLAG_DMA_OV, (pdm_irq_hdl)audio_pdm_irq, (uint32_t)p_pdm);
	pdm_request_irq(p_pdm, PDM_IRQ_FLAG_DMA_HF, (pdm_irq_hdl)audio_pdm_irq, (uint32_t)p_pdm);  
    fatfs_register();
	fd = osal_fopen("pdm1.pcm", "w");
	r_buf = g_buf[0];
	w_buf = g_buf[1];
	pdm_read(p_pdm, r_buf, 2048);
	uint32 st = os_jiffies();
	_os_printf("start: %d\r\n", st);
	while(1)
	{
		if(RECORD_TIME < (os_jiffies() - st)) {
			pdm_release_irq(p_pdm, PDM_IRQ_FLAG_DMA_OV);
			pdm_release_irq(p_pdm, PDM_IRQ_FLAG_DMA_HF);
			pdm_close(p_pdm);
			break;
		}
		while(!s_flag)
			;
		s_flag = 0;
		osal_fwrite(w_buf, 1024, 2, fd);
	}
	_os_printf("end：%d\r\n", os_jiffies());
	osal_fclose(fd);
	while(1)
		;
}


#endif


/** 
  * @brief  PDM and IIS example main function.
  * @param  none.
  * @param  none.
  * @retval none.
  * @note
  *       PDM and IIS example main function.
  *       You need to configure relevant macro that open the specifical example.
  *       Particularly, Ensuring only one macro work is important.
  */
void example_pdm_iis(void)
{
/** 
  * @brief  This example shows how to configure PDM and IIS to record and play
  * @param  none.
  * @param  none.
  * @retval none.
  */
#if EXAMPLE_PDM_IIS_TEST
    example_pdm_iis_test();
#endif

#if EXAMPLE_PDM_USE
	example_pdm_use();
#endif

#if EXAMPLE_AUD_USE
	example_aud_use();
#endif

#if EXAMPLE_PDM_SDC
	example_pdm_sdc();
#endif

}
#endif 
  
  
  
  
  
/*************************** (C) COPYRIGHT 2022 TAIXIN-SEMI ***** END OF FILE *****/