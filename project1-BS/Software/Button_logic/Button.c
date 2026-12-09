#include <Button_I.h>
#include "FreeRTOS.h"
#include "task.h"
#include "queue.h"

uint32_t last_change;
uint8_t button_state1;
uint8_t button_state2;
uint8_t stable_state;
static QueueHandle_t led_queue;
/*
  void Button_Toggle_Manager()
  {
	  if(wait && button_state1) wait=0;
	  if(!button_state1)
	  {
	 	button_state2 = HAL_GPIO_ReadPin(GPIOC, GPIO_PIN_13);
	 	if(button_state1 == button_state2 && !wait)
	 	{
	 		HAL_GPIO_TogglePin(GPIOA,GPIO_PIN_5);
		 	wait=1;
	 	}
	  }

  }

*/

void Button_SetLedQueue(QueueHandle_t queue)
{
    led_queue = queue;
}

void Button_Init(void)
{
    button_state1 = HAL_GPIO_ReadPin(GPIOC, GPIO_PIN_13);
    button_state2 = button_state1;
    stable_state = button_state1;
    last_change = (uint32_t)xTaskGetTickCount();
}

uint8_t Button_Toggle_Manager(void)
{
    button_state1 = HAL_GPIO_ReadPin(GPIOC, GPIO_PIN_13);
    if (button_state1 != button_state2)
    {
        button_state2 = button_state1;
        last_change = (uint32_t)xTaskGetTickCount();
    }

    if (((uint32_t)xTaskGetTickCount() - last_change) >= 60U)
    {
        if (button_state2 != stable_state)
        {
            stable_state = button_state2;
            if (stable_state == 0)
            {
                return 1;
            }
        }
    }

    return 0;
}

void Button_Task(void *argument)
{
    (void)argument;

    Button_Init();

    for (;;)
    {
        if (Button_Toggle_Manager() != 0U && led_queue != NULL)
        {
            const uint8_t led_toggle_event = 1U;
            (void)xQueueSend(led_queue, &led_toggle_event, 0U);
        }

        vTaskDelay(pdMS_TO_TICKS(10U));
    }
}
