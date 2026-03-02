#include "bsp_clk.h"
#include "bsp_delay.h"
#include "bsp_led.h"
#include "common.h"

int main(void)
{
	/* 时钟初始化 */
	clk_enable();
	/* LED引脚初始化 */
    led_init();

	while(TRUE) {
        led_switch(LED0, LED_ON);
        delay(DELAY_500MS);
        led_switch(LED0, LED_OFF);
        delay(DELAY_500MS);
    }
	
	return 0;
}