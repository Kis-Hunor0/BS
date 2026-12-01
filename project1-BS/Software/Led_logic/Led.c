#include <Led_I.h>

uint8_t led_state = 0;
uint32_t last_toggle_time = 0;

void Led_Init()
{
    HAL_GPIO_WritePin(LD2_GPIO_Port, LD2_Pin, GPIO_PIN_RESET);

    led_state = 0;
    last_toggle_time = HAL_GetTick();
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
        last_toggle_time = HAL_GetTick();
    }
}

void Led_Manager()
{
    if(led_state == 1)
    {
        if((HAL_GetTick() - last_toggle_time) >= Led_HALF)
        {
            HAL_GPIO_TogglePin(LD2_GPIO_Port,LD2_Pin);
            last_toggle_time = HAL_GetTick();
        }
    }
}
