#include "bsp_key.h"
#include "bsp_gpio.h"
#include "bsp_delay.h"

#define DEBOUNCE_DELAY_MS 10

/*
 * @description	    : 初始化按键
 * @param - key_id	: 初始化的KEY号
 * @return 		    : 无
 */
void key_init(int key_id) {
    gpio_pin_config_t key_config = { 0 };
    key_config.direction = kGPIO_DigitalInput;

    switch (key_id) {
        case KEY_0:
            /* 初始化IO复用, 复用为GPIO5_IO1 */
            IOMUXC_SetPinMux(IOMUXC_SNVS_SNVS_TAMPER1_GPIO5_IO01, 0);
            /* 配置KEY_0的IO属性	
            *bit 16:1 HYS开启
            *bit [15:14]: 00 100K 下拉(无效)
            *bit [13]: 0 Keeper
            *bit [12]: 0 pull/keeper不使能
            *bit [11]: 0 推挽输出
            *bit [7:6]: 10 速度100Mhz
            *bit [5:3]: 000 关闭输出
            *bit [0]: 0 低转换率
            */
            IOMUXC_SetPinConfig(IOMUXC_SNVS_SNVS_TAMPER1_GPIO5_IO01, 0x10080);
            /* 初始化GPIO */
            gpio_init(GPIO5, 1, &key_config);
            break;
        case KEY_1:
            /* 初始化IO复用, 复用为GPIO4_IO14 */
            IOMUXC_SetPinMux(IOMUXC_NAND_CE1_B_GPIO4_IO14, 0);
            /* 配置KEY_0的IO属性	
            *bit 16:1 HYS开启
            *bit [15:14]: 00 100K 下拉(无效)
            *bit [13]: 0 Keeper
            *bit [12]: 0 pull/keeper不使能
            *bit [11]: 0 推挽输出
            *bit [7:6]: 10 速度100Mhz
            *bit [5:3]: 000 关闭输出
            *bit [0]: 0 低转换率
            */
            IOMUXC_SetPinConfig(IOMUXC_NAND_CE1_B_GPIO4_IO14, 0x10080);
            /* 初始化GPIO */
            gpio_init(GPIO4, 14, &key_config);
            break;
        default:
            break;
    }
    return;
}

static volatile unsigned int old_key1_status = KEY_UP;
static volatile unsigned int old_key2_status = KEY_UP;

/*
 * @description	    : 获取KEY按键值 
 * @param - key_id	: 获取的KEY号
 * @return 		    : 按键状态
 */
key_status_t key_status_get(int key_id) {
    key_status_t key_status = KEY_UP;
    int current_level;
    int debounce_level;
    if (key_id == KEY_0) {
        current_level = gpio_pinread(GPIO5, 1);
        delay(DEBOUNCE_DELAY_MS);
        debounce_level = gpio_pinread(GPIO5, 1);
    } else if (key_id == KEY_1) {
        current_level = gpio_pinread(GPIO4, 14);
        delay(DEBOUNCE_DELAY_MS);
        debounce_level = gpio_pinread(GPIO4, 14);
    } else {
        return KEY_INVLAID;
    }

    if (key_id == KEY_0) {
        if (current_level != debounce_level) {
            /* 返回旧状态 */
            return (old_key1_status == KEY_DOWN) ? KEY_DOWN : KEY_UP;
        }
        switch (old_key1_status) {
            case KEY_UP:
                if (current_level == 0) {           /* 检测到按下 */
                    old_key1_status = KEY_DOWN;
                    key_status = KEY_PRESS_DOWN;
                } else {
                    key_status = KEY_UP;
                }
                break;
            case KEY_DOWN:
                if (current_level == 1) {           /* 检测到松开 */
                    old_key1_status = KEY_UP;
                    key_status = KEY_PRESS_UP;
                } else {
                    key_status = KEY_DOWN;
                }
                break;
            default:
                old_key1_status = KEY_UP;           /* 异常状态复位 */
                key_status = KEY_UP;
                break;
        }
    } else if (key_id == KEY_1) {
        if (current_level != debounce_level) {
            /* 返回旧状态 */
            return (old_key2_status == KEY_DOWN) ? KEY_DOWN : KEY_UP;
        }
        switch (old_key2_status) {
            case KEY_UP:
                if (current_level == 0) {           /* 检测到按下 */
                    old_key2_status = KEY_DOWN;
                    key_status = KEY_PRESS_DOWN;
                } else {
                    key_status = KEY_UP;
                }
                break;
            case KEY_DOWN:
                if (current_level == 1) {           /* 检测到松开 */
                    old_key2_status = KEY_UP;
                    key_status = KEY_PRESS_UP;
                } else {
                    key_status = KEY_DOWN;
                }
                break;
            default:
                old_key2_status = KEY_UP;           /* 异常状态复位 */
                key_status = KEY_UP;
                break;
        }
    }

    return key_status;
}