/****************************************************************************
 * Copyright (c) 2026 Misaka or its affiliates. 
 * All Rights Reserved. 
 * 
 * @file: led.h
 * 
 * @par dependencies
 * 
 * @author: Misaka | 御坂晓岚 | skinme01@163.com
 * 
 * @brief: led
 * 
 * Processing flow: 
 * 
 * call directly
 * 
 * @date: 2026-01-29 21:13:02
 * 
 * @version V1.0
 * 
 * @note 1 tab == 4 spaces!
 * 
 ****************************************************************************/

#ifndef __LED_H
#define __LED_H

#include "main.h"

typedef enum
{
    LED_OK,
    LED_ERROR,
} led_status_t;

typedef enum
{
    LED_ON,
    LED_OFF,
    LED_TOGGLE,
    LED_BLINK_3,
    LED_BLINK_1,
    LED_BLINK_5,
} led_operation_t;

void led_task_func(void* args);
led_status_t led_timer_callback(void);
extern QueueHandle_t led_queue;
extern osThreadId_t ledTaskHandle;
extern const osThreadAttr_t ledTask_attributes;

#endif // !__LED_H 
