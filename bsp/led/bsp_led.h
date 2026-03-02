#ifndef __BSP_LED_H__
#define __BSP_LED_H__

#include "imx6ull.h"

#define LED0 0
#define LED_OFF 0
#define LED_ON 1

/*
 * @description	    : 初始化LED引脚，就是把它设置为输出引脚
 * @param 		    : void
 * @return 		    : void
 */
void led_init(void);
/*
 * @description		: LED控制函数，控制LED打开还是关闭
 * @param - led		: 要控制的LED灯编号
 * @param - status	: 0，关闭LED0，1 打开LED0
 * @return 			: void
 */
void led_switch(int led, int status);

#endif // __BSP_LED_H__
