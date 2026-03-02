#include "bsp_delay.h"

/*
 * @description	: 延时函数,在396Mhz的主频下的延时函数
 * @param - n	: 要延时的ms数
 * @return 		: void
 */
void delay(volatile unsigned int n)
{
	while(n--)
	{
		volatile unsigned int loop_1ms_times = 0x7ff;
		while(loop_1ms_times--) {}
	}
    return;
}