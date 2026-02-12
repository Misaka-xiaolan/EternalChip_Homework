#ifndef __USER_TASK_H
#define __USER_TASK_H

#include "main.h"
#include "FreeRTOS.h"
#include "task.h"
#include "cmsis_os.h"

#define ADC_BUFFER_LEN	1

#define ADC_DMA_CPLT	0x01
#define BUFFER1_READY	0x02
#define BUFFER2_READY	0x03

extern osThreadId_t Task_A_Handle;
extern osThreadId_t Task_B_Handle;
extern const osThreadAttr_t Task_A_attributes;
extern const osThreadAttr_t Task_B_attributes;
extern uint32_t* adc_buffer1;
extern uint32_t* adc_buffer2;
extern uint8_t current_buf_flag;

void Task_A(void *argument);
void Task_B(void *argument);

#endif
