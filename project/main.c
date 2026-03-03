#include "bsp_clk.h"
#include "bsp_delay.h"
#include "bsp_led.h"
#include "bsp_key.h"
#include "common.h"

int main(void)
{
    key_status_t key0_status = KEY_UP;
    key_status_t key1_status = KEY_UP;
	/* 时钟初始化 */
	clk_enable();
	/* LED引脚初始化 */
    led_init();
    key_init(KEY_0);
    key_init(KEY_1);

    while(TRUE) {
        key0_status = key_status_get(KEY_0);
        key1_status = key_status_get(KEY_1);
        if (key0_status == KEY_DOWN || key1_status == KEY_DOWN) {
            led_switch(LED0, LED_ON);
        } else if (key0_status == KEY_UP && key1_status == KEY_UP) {
            led_switch(LED0, LED_OFF);
        }
        delay(DELAY_10MS);
    }

	return 0;
}