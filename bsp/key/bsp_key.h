#ifndef __BSP_KEY_H__
#define __BSP_KEY_H__

#include "imx6ull.h"

#define KEY_0 0
#define KEY_1 1

typedef enum {
    KEY_UP,         /* 按键松开 */
    KEY_DOWN,       /* 按键按下 */
    KEY_PRESS_DOWN, /* 按下瞬间（单次触发） */
    KEY_PRESS_UP,   /* 松开瞬间（单次触发） */
    KEY_INVLAID     /* 按键无效 */
} key_status_t;

/*
 * @description	    : 初始化按键
 * @param - key_id	: 初始化的KEY号
 * @return 		    : 无
 */
void key_init(int key_id);
/*
 * @description	    : 获取KEY按键值 
 * @param - key_id	: 获取的KEY号
 * @return 		    : 按键状态
 */
key_status_t key_status_get(int key_id);

#endif // __BSP_KEY_H__