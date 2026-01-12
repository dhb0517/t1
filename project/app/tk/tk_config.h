#ifndef __TK_CONFIG_H
#define __TK_CONFIG_H

/*
*******************************************************************************************
*************************用户配置区：user configuration area*******************************
*******************************************************************************************
*/
#define TK_RES_GEAR				(6)		// 放电电阻	
#define TK_CURR_GEAR			(64)	// 充电电流
#define TK_CT_GEAR				(4)		// Analog signal tk_ct control bits
#define TK_VOLT_REF_GEAR		(6)		// 参考电压
#define TK_PSR_CNT				(120)	// 预分频配置 TKPSRCNT (Tk_psr_cnt+1)*Tclk Tclk = 1/(SYSCLK) ->2us 
#define TK_PRE_CHARGE			(80)	// 预充电时间(us)
#define TK_PRE_DISCHARGE		(40)	// 预放电时间(us)
#define TK_CONV_CNT				(162)	// 单次转换时间
#define TK_WORK_MODE			(0)		// 单通道为0，并联模式为1
#define TK_PSR_DIV				(4)		// FRE = SYSCLK/(cmp_clk_div_sel+1)
#define TK_SCAN_FRE_DIV			(40)	// 扫描时钟分频FRE = SYSCLK/(tk_base_div1+1)
/****************************************************************************************
**按键系统配置
****************************************************************************************/
#define TK_DEBUG_EN				(1)					// 1: 开启调试功能;  0: 关闭调试功能
#define TK_CH_MAX				(31)				// 配置最大按键个数
#define TK_CH_USE				(6)					// 需要使用的按键个数	
#define TK_WATER_MODE			(0)					// 1防水模式（单按键模式），0组合键模式
#define TK_DATA_LINE            (7000)  			// 按键目标线
#define TK_ADJUST_TIME          (2000)   			// 按键初始化时间(单位：1ms)
#define TK_MAX_DIFF_VALU        (1000)   			// 初始化最大差值
/****************************************************************************************
**按键通道使能、按键灵敏度配置
*****************************************************************************************/
#define TK0_CH_EN				(1)
#define	TK0_THR_DATA			(200)      

#define TK1_CH_EN				(1)	
#define	TK1_THR_DATA			(250)      

#define TK2_CH_EN				(1)	
#define	TK2_THR_DATA			(250)      

#define TK3_CH_EN				(1)	
#define	TK3_THR_DATA			(350)      

#define TK4_CH_EN				(1)	
#define	TK4_THR_DATA			(250)      

#define TK5_CH_EN				(1)	
#define	TK5_THR_DATA			(250)     

#define TK6_CH_EN				(0)
#define	TK6_THR_DATA			(350)    

#define TK7_CH_EN				(0)
#define	TK7_THR_DATA			(350)

#define TK8_CH_EN				(0)
#define	TK8_THR_DATA			(350)

#define TK9_CH_EN				(0)
#define	TK9_THR_DATA			(350)

#define TK10_CH_EN				(0)
#define	TK10_THR_DATA			(350)

#define TK11_CH_EN				(0)
#define	TK11_THR_DATA			(350)

#define TK12_CH_EN				(0)	
#define	TK12_THR_DATA			(350)      

#define TK13_CH_EN				(0)	
#define	TK13_THR_DATA			(350)       

#define TK14_CH_EN				(0)	
#define	TK14_THR_DATA			(350)      

#define TK15_CH_EN				(0)	
#define	TK15_THR_DATA			(350)       

#define TK16_CH_EN				(0)	
#define	TK16_THR_DATA			(350)      

#define TK17_CH_EN				(0)
#define	TK17_THR_DATA			(350)    

#define TK18_CH_EN				(0)
#define	TK18_THR_DATA			(350)     

#define TK19_CH_EN				(0)
#define	TK19_THR_DATA			(350)    

#define TK20_CH_EN				(0)
#define	TK20_THR_DATA			(350)     

#define TK21_CH_EN				(0)
#define	TK21_THR_DATA			(350)

#define TK22_CH_EN				(0)
#define	TK22_THR_DATA			(350)

#define TK23_CH_EN				(0)
#define	TK23_THR_DATA			(350)

#define TK24_CH_EN				(0)
#define	TK24_THR_DATA			(350)

#define TK25_CH_EN				(0)
#define	TK25_THR_DATA			(350)

#define TK26_CH_EN				(0)	
#define	TK26_THR_DATA			(350)      

#define TK27_CH_EN				(0)
#define	TK27_THR_DATA			(350)    

#define TK28_CH_EN				(0)
#define	TK28_THR_DATA			(350)    

#define TK29_CH_EN				(0)
#define	TK29_THR_DATA			(350)    

#define TK30_CH_EN				(0)
#define	TK30_THR_DATA			(350)    

#define TK31_CH_EN				(0)
#define	TK31_THR_DATA			(350)


/*
*******************************************************************************************
*************************调试配置区：debug configuration area******************************
*******************************************************************************************
*/
/****************************************************************************************
**
****************************************************************************************/
/* CS 参数配置 */
#define TK_CS_EN				(0)		// 1: 开启CS功能;  0: 关闭CS功能
#define TK_CS_NOISE_VALUE       (400)   // 
#define TK_CS_FILT_CNT          (5)
/* LP 参数配置 */
#define TK_LP_EN				(0)		// 1: 开启LP功能;  0: 关闭LP功能
#define TK_LP_FTH				(200)	// LP 模式手指阈值
#define TK_LP_P_CNT				(20)	// LP 模式p_noise 更新CNT
#define TK_LP_N_CNT				(20)	// LP 模式N_noise 更新CNT
/* MU 参数配置 */
#define	TK_MU_CNT 				(2)		// MU 判断个数
/* NM 参数配置 */
#define	TK_NM_CM_CNT 			(15) 	// NM comfirm cnt
#define	TL_NM_LEAVE_CNT 		(5)		// NM leave cnt

/* TP 参数配置 */
#define	TK_TP_EN				(0)		// 1: 开启TP功能;  0: 关闭TP功能
#define	TK_LONG_KEY_TIME        (5000)  // 长按键时间单位ms
#define TK_NOISE_VAL			(100)	// 按键噪声值


#endif

