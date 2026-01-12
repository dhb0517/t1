#ifndef __TK_DEBUG__
#define __TK_DEBUG__

#define TX_TOUCH_DEBUG                                     	(1) 
#define tk_send_byte(ch)									uart_putc(uart, ch)					

/**************************************************************************/ 

typedef struct _packheader
{
	uint8  pack_header;	        // 包头码
    uint8  pack_curr_index;        // 包通道索引
	uint8  data_len;               // 数据长度
} TYPE_PACK_HEADER;

typedef struct _packstrcut
{
	uint16 baseline;   
	uint16 raw_data; 
} TYPE_PACK_STRCUT;

typedef struct __packtail
{
    uint8 tk_flag;
} TYPE_PACK_TAIL;

//#pragma pack()

// 大端模式转换成小端模式
#define htol16(num) (((uint16)(num) >> 8) | ((uint16)(num) << 8))
#define htol32(num)	(((uint32)(num) >> 24) | 									\
										(((uint32)(num) >> 8) & 0x0000FF00) | \
										(((uint32)(num) << 8) & 0x00FF0000) | \
										(((uint32)(num) << 24)))
                                        

#define TK_THIS_TIME_VALID_FLAG(index)  ((__tk_key_flag >> (index << 2)) & 0x0F)                               

// 最终发送函数					
#define tk_send_start(pack_header)	\
	{uint8 __check_sum = 0;\
	uint8 _i;\
	uint8 *__buf_point;\
	__buf_point = (uint8*)&pack_header;\
	for(_i = 0;_i < sizeof(pack_header);_i++,__buf_point++) {\
		tk_send_byte(*__buf_point);\
		__check_sum ^= *__buf_point;\
	}
	
#define tk_send_next(pack_strcut) \
	__buf_point = (uint8*)&pack_strcut;\
	for(_i = 0;_i < sizeof(pack_strcut);_i++,__buf_point++) {\
		tk_send_byte(*__buf_point);\
		__check_sum ^= *__buf_point;\
	}

#define tk_send_end(pack_stop)	\
    __buf_point = (uint8*)&pack_stop;\
    for(_i = 0;_i < sizeof(pack_stop);_i++,__buf_point++) {\
		tk_send_byte(*__buf_point);\
		__check_sum ^= *__buf_point;\
	}                           \
	tk_send_byte(__check_sum);}

void tk_debug_func(void);
void debug_uart_config(void);
#endif
