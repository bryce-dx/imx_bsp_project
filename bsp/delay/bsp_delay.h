#ifndef __BSP_DELAY_H__
#define __BSP_DELAY_H__

/*
 * @description	: 延时函数,在396Mhz的主频下
 * 			  	  延时时间大约为1ms
 * @param - n	: 要延时的ms数
 * @return 		: void
 */
void delay(volatile unsigned int n);

#endif // __BSP_DELAY_H__