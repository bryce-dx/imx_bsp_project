#ifndef __BSP_GPIO_H__
#define __BSP_GPIO_H__

#include "imx6ull.h"

typedef enum
{
    kGPIO_DigitalInput,  		            /* GPIO管脚设置Input */
    kGPIO_DigitalOutput, 		            /* GPIO管脚设置Output */
} gpio_pin_direction_t;

typedef enum
{
    kGPIO_OutputLowLevel,  		            /* GPIO输出低电平 */
    kGPIO_OutputHighLevel, 		            /* GPIO输出高电平 */
} gpio_pin_output_t;

typedef struct
{
    gpio_pin_direction_t direction;         /* GPIO方向 */
    uint8_t outputLogic;                    /* 输出状态下的默认电平 */
} gpio_pin_config_t;

/*
 * @description		: GPIO初始化
 * @param - base	: 要初始化的GPIO组
 * @param - pin		: 要初始化GPIO在组内的编号
 * @param - config	: GPIO配置结构体
 * @return 			: void
 */
void gpio_init(GPIO_Type *gpio_base, uint16_t pin, gpio_pin_config_t *config);
/*
 * @description	    : 读取指定GPIO的电平值
 * @param - base	: 要读取的GPIO组
 * @param - pin	    : 要读取的GPIO脚号
 * @return 		    : 指定GPIO的电平值
 */
int gpio_pinread(GPIO_Type *gpio_base, int pin);
/*
 * @description	    : 指定GPIO输出高或者低电平
 * @param - base	: 要输出的的GPIO组
 * @param - pin	    : 要输出的GPIO脚号
 * @param - value	: 要输出的电平
 * @return 		    : void
 */
void gpio_pinwrite(GPIO_Type *gpio_base, int pin, gpio_pin_output_t value);

#endif // __BSP_GPIO_H__
