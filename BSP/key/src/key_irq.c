/****************************************************************************
 * Copyright (c) 2026 Misaka or its affiliates. 
 * All Rights Reserved. 
 * 
 * @file: key_irq.c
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

#include "key_irq.h"


osThreadId_t keyTaskHandle;
const osThreadAttr_t keyTask_attributes = 
{
  .name = "keyTask",
  .stack_size = 128 * 4,
  .priority = (osPriority_t) osPriorityHigh,
};

QueueHandle_t key_queue;
QueueHandle_t irq_key_queue;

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
    key_event_t key_event = {0};
    uint32_t first_trigger_tick = 0;
    uint32_t event_idx = 0;
    key_queue = xQueueCreate(10, sizeof(key_press_status_t));
    irq_key_queue = xQueueCreate(10, sizeof(key_event_t));
    if (key_queue == NULL || irq_key_queue == NULL)
    {
        printf("key_queue failed!\r\n");
    }
    else
    {
        printf("key_queue created!\r\n");
    }
    
    while (1)
    {
        if (xQueueReceive(irq_key_queue, &key_event, portMAX_DELAY) == pdTRUE)
        {
            if (key_event.edge == KEY_RISING && event_idx == 0)
            {
                printf("invaild rising edge!\r\n");
            }
            else if (key_event.edge == KEY_FALLING && event_idx == 0)
            {
                if ((uint32_t)(key_event.tick - first_trigger_tick) < 20)
                {
                    printf("key falling debouncing...\r\n");
                }
                else
                {
                    printf("falling edge received\r\n");
                    first_trigger_tick = key_event.tick;
                    event_idx = 1;
                }
                
            }
            else if (key_event.edge == KEY_RISING && event_idx == 1)
            {
                if ((uint32_t)(key_event.tick - first_trigger_tick) < 10)
                {
                    printf("key rising debouncing...\r\n");
                }
                else
                {
                    if ((uint32_t)(key_event.tick - first_trigger_tick) > SHORT_PRESS_TIME)
                    {
                        key_value = KEY_LONG_PRESSED;
                        xQueueSend(key_queue, &key_value, portMAX_DELAY);
                    }
                    else
                    {
                        key_value = KEY_SHORT_PRESSED;
                        xQueueSend(key_queue, &key_value, portMAX_DELAY);
                    }
                    event_idx = 0;
                    first_trigger_tick = key_event.tick;
                }
                
            }
        }
        // osDelay(1);
    }
    
}

KEY_CALLBACK
{
    BaseType_t xHigherPrioritTaskWoken;
    static key_edge_t key_edge = KEY_FALLING;
    GPIO_InitTypeDef GPIO_InitStruct = {0};
    if (key_edge == KEY_FALLING)
    {
        key_event_t key_event = 
        {
            .edge = KEY_FALLING,
            .tick = HAL_GetTick()
        };
        // printf("key falling detected\r\n");
        xQueueSendFromISR(irq_key_queue, &key_event, &xHigherPrioritTaskWoken);
        GPIO_InitStruct.Pin = KEY_Pin;
        GPIO_InitStruct.Mode = GPIO_MODE_IT_RISING;
        GPIO_InitStruct.Pull = GPIO_PULLUP;
        HAL_GPIO_Init(KEY_GPIO_Port, &GPIO_InitStruct);
        key_edge = KEY_RISING;
    }
    else if (key_edge == KEY_RISING)
    {
        key_event_t key_event = 
        {
            .edge = KEY_RISING,
            .tick = HAL_GetTick()
        };
        // printf("key rising detected\r\n");
        xQueueSendFromISR(irq_key_queue, &key_event, &xHigherPrioritTaskWoken);
        GPIO_InitStruct.Pin = KEY_Pin;
        GPIO_InitStruct.Mode = GPIO_MODE_IT_FALLING;
        GPIO_InitStruct.Pull = GPIO_PULLUP;
        HAL_GPIO_Init(KEY_GPIO_Port, &GPIO_InitStruct);
        key_edge = KEY_FALLING;
    }
    
}
