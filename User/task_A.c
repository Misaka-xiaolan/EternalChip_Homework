#include "user_task.h"
#include "adc.h"

#define TAG "taskA"

osThreadId_t Task_A_Handle;
const osThreadAttr_t Task_A_attributes = 
{
  .name = "TaskA",
  .stack_size = 128 * 6,
  .priority = (osPriority_t) osPriorityNormal6,
};

uint32_t* adc_buffer = NULL;

uint8_t w_ch = 0, r_ch = 0;

SemaphoreHandle_t task_AB_mutex = {0};


void Task_A(void *argument)
{
	uint32_t taskA_evt_data = 0;
	uint32_t taskB_evt_data = 0;
	HAL_ADC_Start_DMA(&hadc1, &adc_buffer[w_ch], 1);
	while (1)
	{
		xTaskNotifyWait(0, 0xFFFFFFFF, NULL, portMAX_DELAY);
		xTaskNotifyAndQuery(Task_B_Handle, PRODUCED(w_ch), eSetBits, &taskB_evt_data);
		w_ch = !w_ch;
		if (taskB_evt_data & PRODUCED(w_ch))
		{
			while ((taskA_evt_data & CONSUMING(w_ch)) == 0)
			{
				xTaskNotifyWait(0, CONSUMING(w_ch), &taskA_evt_data, portMAX_DELAY);
			}
			
			xSemaphoreTake(task_AB_mutex, portMAX_DELAY);
			xSemaphoreGive(task_AB_mutex);
		}
		else
		{
			ulTaskNotifyValueClear(NULL, CONSUMING(w_ch));
		}
		HAL_ADC_Start_DMA(&hadc1, &adc_buffer[w_ch], 1);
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

