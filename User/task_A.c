#include "user_task.h"
#include "adc.h"

#define TAG "taskA"

osThreadId_t Task_A_Handle;
const osThreadAttr_t Task_A_attributes = 
{
  .name = "TaskA",
  .stack_size = 128 * 6,
  .priority = (osPriority_t) osPriorityNormal4,
};

uint32_t* adc_buffer1 = NULL;
uint32_t* adc_buffer2 = NULL;

uint8_t current_buf_flag = 0;

void Task_A(void *argument)
{
	uint32_t notify_data = 0;
	while (1)
	{
		if (current_buf_flag == 0)
		{
			HAL_ADC_Start_DMA(&hadc1, adc_buffer1, ADC_BUFFER_LEN);
			notify_data = BUFFER1_READY;
//			elog_i(TAG, "adc buffer 1 is set");
		}
		else
		{
			HAL_ADC_Start_DMA(&hadc1, adc_buffer2, ADC_BUFFER_LEN);
			notify_data = BUFFER2_READY;
//			elog_i(TAG, "adc buffer 2 is set");
		}
		current_buf_flag = !current_buf_flag;
		xTaskNotifyWait(0, 0xFFFFFFFF, NULL, portMAX_DELAY);
		xTaskNotify(Task_B_Handle, notify_data, eSetValueWithOverwrite);
//		elog_i(TAG, "task B notify send");
	}
}

void HAL_ADC_ConvCpltCallback(ADC_HandleTypeDef* hadc)
{
    BaseType_t xHigherPriorityTaskWoken;
    xHigherPriorityTaskWoken = pdFALSE;
    
    uint32_t dma_pattern_cplt = ADC_DMA_CPLT;
    
    BaseType_t ret_1 = pdPASS;
    
    xTaskNotifyFromISR(Task_A_Handle, dma_pattern_cplt, eSetValueWithOverwrite, &xHigherPriorityTaskWoken);
    
    if( xHigherPriorityTaskWoken )
	{
		taskYIELD ();
	}
}

