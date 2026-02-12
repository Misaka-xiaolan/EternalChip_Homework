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
	uint32_t notify_value = 0;
	while (1)
	{
		xTaskNotifyWait(0, 0xFFFFFFFF, &notify_value, portMAX_DELAY);
		if (notify_value == BUFFER1_READY)
		{
//			elog_i(TAG, "Read adc buffer 1");
			elog_v(TAG, "%d", adc_buffer1[0]);
		}
		else
		{
//			elog_i(TAG, "Read adc buffer 2");
			elog_v(TAG, "%d", adc_buffer2[0]);
		}
	}
}
