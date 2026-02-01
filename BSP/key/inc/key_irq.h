/****************************************************************************
 * Copyright (c) 2026 Misaka or its affiliates. 
 * All Rights Reserved. 
 * 
 * @file: key_irq.h
 * 
 * @par dependencies
 * - main.h
 * 
 * @author: Misaka | 御坂晓岚 | skinme01@163.com
 * 
 * @brief: key
 * 
 * Processing flow: 
 * 
 * call directly
 * 
 * @date: 2026-01-29 20:04:29
 * 
 * @version V1.0
 * 
 * @note 1 tab == 4 spaces!
 * 
 ****************************************************************************/

#ifndef __KEY_H_
#define __KEY_H_

#include "main.h"

#define SHORT_PRESS_TIME    (500)              // Specify the short press time
#define KEY_CALLBACK    void HAL_GPIO_EXTI_Callback(uint16_t GPIO_Pin)

typedef enum 
{
    KEY_OK,
    KEY_TIMEOUT,

} key_status_t;

typedef enum
{
  KEY_PRESSED           = 0,
  KEY_SHORT_PRESSED,
  KEY_LONG_PRESSED,
  KEY_NOT_PRESSED,
} key_press_status_t;

typedef enum
{
   KEY_RISING = 0,
   KEY_FALLING, 
} key_edge_t;

typedef struct
{
   key_edge_t edge;
   uint32_t tick;
} key_event_t;

key_status_t Key_Scan(key_press_status_t* key_value);
key_status_t Key_Scan_Short_Long(key_press_status_t* key_value, uint32_t long_press_tick);
void key_task_func(void *args);

extern osThreadId_t keyTaskHandle;
extern QueueHandle_t key_queue;
extern QueueHandle_t irq_key_queue;
extern const osThreadAttr_t keyTask_attributes;



#endif // !__KEY_H_

