#include "user_task.h"
#define TAG "taskB"

osThreadId_t Task_B_Handle;
const osThreadAttr_t Task_B_attributes = 
{
  .name = "TaskB",
  .stack_size = 128 * 6,
  .priority = (osPriority_t) osPriorityNormal4,
};

void Task_B(void *argument)
{
	uint32_t taskB_evt_mask = 0;
	while (1)
	{
		xTaskNotifyWait(0, 0, &taskB_evt_mask, portMAX_DELAY);
		for (int i = 0; i < ADC_BUFFER_LEN; i++)
		{
			if (taskB_evt_mask & PRODUCED(i))
			{
				xSemaphoreTake(task_AB_mutex, portMAX_DELAY);
				xTaskNotify(Task_A_Handle, CONSUMING(i), eSetBits);
				log_d("buffer %d, adc code is %d", i, adc_buffer[i]);
				xSemaphoreGive(task_AB_mutex);
			}
		}
		
	}
}
