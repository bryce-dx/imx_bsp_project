#include "bsp_gpio.h"

/*
 * @description		: GPIO初始化
 * @param - base	: 要初始化的GPIO组
 * @param - pin		: 要初始化GPIO在组内的编号
 * @param - config	: GPIO配置结构体
 * @return 			: void
 */
void gpio_init(GPIO_Type *gpio_base, uint16_t pin, gpio_pin_config_t *config) {
    if (config->direction == kGPIO_DigitalInput) {
        gpio_base->GDIR &= ~(1 << pin);
    } else {
        gpio_base->GDIR |= (1 << pin);
        gpio_pinwrite(gpio_base, pin, config->outputLogic);
    }
    return;
}

/*
 * @description	    : 读取指定GPIO的电平值
 * @param - base    : 要读取的GPIO组
 * @param - pin	    : 要读取的GPIO脚号
 * @return 		    : 指定GPIO的电平值
 */
int gpio_pinread(GPIO_Type *gpio_base, int pin) {
    return (((gpio_base->DR) >> pin) & 0x1);
}

/*
 * @description	    : 指定GPIO输出高或者低电平
 * @param - base	: 要输出的的GPIO组
 * @param - pin	    : 要输出的GPIO脚号
 * @param - value	: 要输出的电平
 * @return 		    : void
 */
void gpio_pinwrite(GPIO_Type *gpio_base, int pin, gpio_pin_output_t value) {
    if (value == kGPIO_OutputLowLevel) {
        gpio_base->DR &= ~(1 << pin);
    } else {
        gpio_base->DR |= (1 << pin);
    }
    return;
}