#ifndef __LIB_TK_ALGORITHM_H 
#define __LIB_TK_ALGORITHM_H
#include "tk_config.h"

extern volatile unsigned char 	__tk_confirm_cnt[TK_CH_USE]; 
extern volatile unsigned char 	__tk_leave_cnt[TK_CH_USE]; 	
extern volatile unsigned char 	__tk_tp_cnt[TK_CH_USE] ;
extern volatile unsigned char 	__tk_ch_index[TK_CH_USE]; 	
extern volatile unsigned char 	__tk_update_n_cnt[TK_CH_USE];
extern volatile unsigned char 	__tk_update_p_cnt[TK_CH_USE];
extern volatile unsigned short 	__tk_baseline[TK_CH_USE]; 	
extern volatile unsigned short 	__tk_raw_data[TK_CH_USE]; 	
extern volatile unsigned short 	__tk_ch_fth[TK_CH_USE]; 		
extern volatile unsigned short 	__tk_i_set[TK_CH_USE]; 		
extern volatile unsigned char  	__tk_nm_cm_cnt ;
extern volatile unsigned char   __tk_nm_cm_value;




extern uint32 __tk_scan(void *arg);
extern int8 __tk_handler(uint32 irq_data);
extern void __tk_ms_handler(void);
extern void __tk_filt_handler(void *dev);
extern unsigned int tk_ch_en;

extern unsigned int __tk_key_debug_flag;
extern unsigned char __tk_long_key_flag;
#endif
