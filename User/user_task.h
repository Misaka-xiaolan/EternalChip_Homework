#ifndef __USER_TASK_H
#define __USER_TASK_H

#include "main.h"
#include "FreeRTOS.h"
#include "task.h"
#include "semphr.h"
#include "list.h"
#include "cmsis_os.h"

#define ADC_BUFFER_LEN	2

#define ADC_DMA_CPLT	0x01
#define BUFFER1_READY	0x02
#define BUFFER2_READY	0x03

#define BIT(x) (1 << (x))
#define PRODUCED(x) BIT(x)
#define CONSUMING(x) BIT(x)
#define BIT_DMA BIT(8)

extern osThreadId_t Task_A_Handle;
extern osThreadId_t Task_B_Handle;
extern QueueHandle_t adc_value_queue;
extern SemaphoreHandle_t task_AB_mutex;
extern const osThreadAttr_t Task_A_attributes;
extern const osThreadAttr_t Task_B_attributes;
extern uint32_t* adc_buffer;
extern uint8_t w_ch, r_ch;

void Task_A(void *argument);
void Task_B(void *argument);

#endif
