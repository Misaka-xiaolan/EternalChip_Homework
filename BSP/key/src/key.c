/****************************************************************************
 * Copyright (c) 2026 Misaka or its affiliates. 
 * All Rights Reserved. 
 * 
 * @file: key.c
 * 
 * @par dependencies
 * - key.h
 * 
 * @author: Misaka | 御坂晓岚 | skinme01@163.com
 * 
 * @brief: key
 * 
 * Processing flow: 
 * 
 * call directly
 * 
 * @date: 2026-01-29 20:04:22
 * 
 * @version V1.0
 * 
 * @note 1 tab == 4 spaces!
 * 
 ****************************************************************************/

#include "key.h"


osThreadId_t keyTaskHandle;
const osThreadAttr_t keyTask_attributes = 
{
  .name = "keyTask",
  .stack_size = 128 * 4,
  .priority = (osPriority_t) osPriorityHigh,
};

QueueHandle_t key_queue;

key_status_t Key_Scan(key_press_status_t* key_value)
{
    uint32_t counter = 0;
    key_press_status_t key_press_value = KEY_NOT_PRESSED;
    while (counter < 1000)
    {
        if (HAL_GPIO_ReadPin(KEY_GPIO_Port, KEY_Pin) == GPIO_PIN_RESET)
        {
            key_press_value = KEY_PRESSED;
            *key_value = key_press_value;
            return KEY_OK;
        }
        counter++;
    }
    *key_value = key_press_value;
    return KEY_TIMEOUT;
}

key_status_t Key_Scan_Short_Long(key_press_status_t* key_value, uint32_t long_press_tick)
{
    static uint32_t key_press_time = 0;
    if (HAL_GPIO_ReadPin(KEY_GPIO_Port, KEY_Pin) == GPIO_PIN_RESET)
    {
        key_press_time++;
    }
    else
    {
        if (key_press_time == 0)
        {
            *key_value = KEY_NOT_PRESSED;
            return KEY_TIMEOUT;
        }
        else if (key_press_time > long_press_tick)
        {
            *key_value = KEY_LONG_PRESSED;
        }
        else
        {
            *key_value = KEY_SHORT_PRESSED;
        }
        key_press_time = 0;
    }
    vTaskDelay(50);
    return KEY_OK;
}

void key_task_func(void *args)
{
    key_status_t key_ret = KEY_OK;
    key_press_status_t key_value = KEY_NOT_PRESSED;
    key_queue = xQueueCreate(10, sizeof(key_press_status_t));
    if (key_queue == NULL)
    {
        printf("key_queue failed!\r\n");
    }
    else
    {
        printf("key_queue created!\r\n");
    }
    
    while (1)
    {
        key_ret = Key_Scan_Short_Long(&key_value, 10);
        if (key_ret == KEY_OK)
        {
            if (key_value != KEY_NOT_PRESSED)
            {
                printf("key pressed\r\n");
                if (xQueueSend(key_queue, &key_value, portMAX_DELAY) == pdTRUE)
                {
                    printf("key_value send!\r\n");
                }
                else
                {
                    printf("key_value FAIL!\r\n");
                }
                
            }
        }
        else
        {
           printf("key NOT pressed\r\n"); 
        }
        
        osDelay(1);
    }
    
}

