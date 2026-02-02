/****************************************************************************
 * Copyright (c) 2026 Misaka or its affiliates. 
 * All Rights Reserved. 
 * 
 * @file: led.c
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
 * @date: 2026-01-29 21:12:54
 * 
 * @version V1.0
 * 
 * @note 1 tab == 4 spaces!
 * 
 ****************************************************************************/

#include "led.h"

static uint32_t g_blink_times = 0;
static uint32_t g_blink_order = 0;

osThreadId_t ledTaskHandle;
const osThreadAttr_t ledTask_attributes = 
{
  .name = "ledTask",
  .stack_size = 128 * 4,
  .priority = (osPriority_t) osPriorityNormal,
};

QueueHandle_t led_queue;

led_status_t led_action(led_operation_t led_operation)
{
    led_status_t status = LED_OK;
    if (led_operation == LED_ON)
    {
        HAL_GPIO_WritePin(LED_GPIO_Port, LED_Pin, GPIO_PIN_RESET);
    }
    else if (led_operation == LED_OFF)
    {
        HAL_GPIO_WritePin(LED_GPIO_Port, LED_Pin, GPIO_PIN_SET);
    }
    else if (led_operation == LED_TOGGLE)
    {
        HAL_GPIO_TogglePin(LED_GPIO_Port, LED_Pin);
    }
    else if (led_operation == LED_BLINK_3)
    {
        for(int i = 0; i < 6; i++)
        {
            HAL_GPIO_TogglePin(LED_GPIO_Port, LED_Pin);
            vTaskDelay(300);
        }
    }
    return status;
}

led_status_t led_action_irq(led_operation_t led_operation)
{
    led_status_t status = LED_OK;
    if (led_operation == LED_BLINK_1)
    {
        g_blink_times = 1;
        g_blink_order = 0;
    }
    else if (led_operation == LED_BLINK_5)
    {
        g_blink_times = 5;
        g_blink_order = 0;
    }
    return status;
}

void led_task_func(void* args)
{
    led_status_t status = LED_OK;
    led_operation_t op = LED_OFF;
    led_queue = xQueueCreate(10, sizeof(led_operation_t));
    if (led_queue == NULL)
    {
        printf("led_queue failed!\r\n");
    }
    else
    {
        printf("led_queue created!\r\n");
    }
    while (1)
    {
        if (xQueueReceive(led_queue, &op, portMAX_DELAY) == pdTRUE)
        {
            // if (op == LED_OFF)
            // {
            //     printf("led is off\r\n");
            //     status = led_action(op);
            // }
            // else if (op == LED_ON)
            // {
            //     printf("led is on\r\n");
            //     status = led_action(op);
            // }
            // else if (op == LED_TOGGLE)
            // {
            //     printf("led is toggled\r\n");
            //     status = led_action(op);
            // }
            // else if (op == LED_BLINK_3)
            // {
            //     printf("led is blinking\r\n");
            //     status = led_action(op);
            // }
            if (op == LED_BLINK_1)
            {
                led_action_irq(op);
                printf("led is blinking 1\r\n");
            }
            else if (op == LED_BLINK_5)
            {
                led_action_irq(op);
                printf("led is blinking 5\r\n");
            }
        }
        osDelay(1);
    }
    
}

led_status_t led_timer_callback(void)
{
    if (g_blink_times > 0)
    {
        if (g_blink_order % 2 == 0)
        {
            led_action(LED_ON);
        }
        else
        {
            led_action(LED_OFF);
            g_blink_times--;
        }
        g_blink_order++;
    }
    else
    {
        g_blink_order = 0;
    }
    return LED_OK;
}


