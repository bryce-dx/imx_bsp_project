#include "bsp_led.h"
#include "bsp_gpio.h"

/*
 * @description	    : 初始化LED引脚，就是把它设置为输出引脚
 * @param 		    : void
 * @return 		    : void
 */
void led_init(void) {
    /* 初始化IO复用 */
    IOMUXC_SetPinMux(IOMUXC_SNVS_SNVS_TAMPER3_GPIO5_IO03, 0);
	/* 配置GPIO5_IO03的电气属性	
     *bit [16]:0 HYS关闭
     *bit [15:14]: 00 默认下拉
     *bit [13]: 0 kepper功能
     *bit [12]: 1 pull/keeper使能
     *bit [11]: 0 推挽输出
     *bit [7:6]: 10 速度100Mhz
     *bit [5:3]: 110 R0/6驱动能力
     *bit [0]: 0 低转换率
     */
    IOMUXC_SetPinConfig(IOMUXC_SNVS_SNVS_TAMPER3_GPIO5_IO03, 0X10B0);
    /* 设置GPIO5_IO03作为输出引脚 */
    gpio_pin_config_t gpio5_io3_config;
    gpio5_io3_config.direction = kGPIO_DigitalOutput;
    gpio5_io3_config.outputLogic = kGPIO_OutputHighLevel;
    gpio_init(GPIO5, 3, &gpio5_io3_config);
    return;
}

/*
 * @description		: LED控制函数，控制LED打开还是关闭
 * @param - led		: 要控制的LED灯编号
 * @param - status	: 0，关闭LED0，1 打开LED0
 * @return 			: void
 */
void led_switch(int led, int status) {
    switch (led)
    {
        case LED0:
            if (status == LED_ON) {
                gpio_pinwrite(GPIO5, 3, kGPIO_OutputLowLevel);
            } else if (status == LED_OFF) {
                gpio_pinwrite(GPIO5, 3, kGPIO_OutputHighLevel);
            }
            break;
        default:
            break;
    }
    return;
}