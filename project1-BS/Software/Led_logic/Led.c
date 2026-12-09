#include <Led_I.h>
#include "FreeRTOS.h"
#include "task.h"
#include "queue.h"

uint8_t led_state = 0;
uint32_t last_toggle_time = 0;

void Led_Init(void)
{
    HAL_GPIO_WritePin(LD2_GPIO_Port, LD2_Pin, GPIO_PIN_RESET);

    led_state = 0;
    last_toggle_time = (uint32_t)xTaskGetTickCount();
}

void Led_Blink()
{
    led_state = !led_state;

    if(led_state == 0)
    {
        HAL_GPIO_WritePin(LD2_GPIO_Port, LD2_Pin, GPIO_PIN_RESET);
    }
    else
    {
        last_toggle_time = (uint32_t)xTaskGetTickCount();
    }
}

void Led_Manager(void)
{
    if(led_state == 1)
    {
        if(((uint32_t)xTaskGetTickCount() - last_toggle_time) >= Led_HALF)
        {
            HAL_GPIO_TogglePin(LD2_GPIO_Port,LD2_Pin);
            last_toggle_time = (uint32_t)xTaskGetTickCount();
        }
    }
}

void Led_Task(void *argument)
{
    QueueHandle_t led_queue = (QueueHandle_t)argument;
    uint8_t led_toggle_event;

    Led_Init();

    for (;;)
    {
        if (led_queue != NULL &&
            xQueueReceive(led_queue, &led_toggle_event, pdMS_TO_TICKS(1U)) == pdPASS)
        {
            Led_Blink();
        }

        Led_Manager();
        vTaskDelay(pdMS_TO_TICKS(10U));
    }
}
