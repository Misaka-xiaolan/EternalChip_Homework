#include "Key.h"

KeyState g_E_key_state = KEY_RELEASED;

static uint8_t Key_GetState(void)
{
    if (HAL_GPIO_ReadPin(GPIOA, GPIO_PIN_0) == 0)
    {
        return 1;
    }
    else
    {
        return 0;
    }
}

void key_task_runnable(void)
{
    uint8_t key_state = 0;
    key_state = Key_GetState();
    if (key_state == 0)
    {
        HAL_Delay(KEY_FILTER_TIME);
        key_state = Key_GetState();
        if (key_state == 0)
        {
            g_E_key_state = KEY_PRESSED;
        }
        else
        {
            g_E_key_state = KEY_RELEASED;
        }
    }
    else
    {
        g_E_key_state = KEY_RELEASED;
    } 
}




