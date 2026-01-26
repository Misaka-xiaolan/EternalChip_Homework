#ifndef _KEY_H_
#define _KEY_H_

#include "main.h"

// 定义按键状态
typedef enum
{
    KEY_RELEASED = 0,
    KEY_PRESSED
} KeyState;

//按键滤波时间
#define KEY_FILTER_TIME             10      //MS


extern KeyState g_E_key_state;
extern void key_task_runnable(void);


#endif
