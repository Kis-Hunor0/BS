#ifndef BUTTON_H
#define BUTTON_H

#include <stdint.h>
#include "FreeRTOS.h"
#include "queue.h"

void Button_Init(void);
uint8_t Button_Toggle_Manager(void);
void Button_Task(void *argument);
void Button_SetLedQueue(QueueHandle_t queue);

#endif
