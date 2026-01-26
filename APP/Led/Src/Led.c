#include "Led.h"

static void led_toggle(void)
{
    HAL_GPIO_TogglePin(GPIOB, GPIO_PIN_2);
}

void led_task_runnable(void)
{
    static uint16_t key_press_cnt = 0;
    static uint8_t cnt_state = 0;
    if (g_E_key_state == KEY_PRESSED)
    {
        cnt_state = 1;
    }
    else
    {
        cnt_state = 0;
    }
    
    if (cnt_state == 1)
    {
        key_press_cnt++;
    }
    else
    {
        if (key_press_cnt > LED_FLIP_EVENT_FILTER_TIME)
        {
            led_toggle();
        }
        key_press_cnt = 0;
    }
    
}


