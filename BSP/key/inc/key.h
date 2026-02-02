/****************************************************************************
 * Copyright (c) 2026 Misaka or its affiliates. 
 * All Rights Reserved. 
 * 
 * @file: key.h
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


key_status_t Key_Scan(key_press_status_t* key_value);
key_status_t Key_Scan_Short_Long(key_press_status_t* key_value, uint32_t long_press_tick);
void key_task_func(void *args);

extern osThreadId_t keyTaskHandle;
extern QueueHandle_t key_queue;
extern const osThreadAttr_t keyTask_attributes;



#endif // !__KEY_H_

