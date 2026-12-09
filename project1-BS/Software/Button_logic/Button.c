#include <Button_I.h>

uint32_t last_change;
uint8_t button_state1;
uint8_t button_state2;
uint8_t stable_state;
/*
  void Button_Toggle_Manager()
  {
	  if(wait && button_state1) wait=0;
	  if(!button_state1)
	  {
	 	HAL_Delay(50);
	 	button_state2 = HAL_GPIO_ReadPin(GPIOC, GPIO_PIN_13);
	 	if(button_state1 == button_state2 && !wait)
	 	{
	 		HAL_GPIO_TogglePin(GPIOA,GPIO_PIN_5);
		 	wait=1;
	 	}
	  }

  }

*/

void Button_Init(void)
{
    button_state1 = HAL_GPIO_ReadPin(GPIOC, GPIO_PIN_13);
    button_state2 = button_state1;
    stable_state = button_state1;
    last_change = HAL_GetTick();
}

uint8_t Button_Toggle_Manager(void)
{
    button_state1 = HAL_GPIO_ReadPin(GPIOC, GPIO_PIN_13);
    if (button_state1 != button_state2)
    {
        button_state2 = button_state1;
        last_change = HAL_GetTick();
    }

    if ((HAL_GetTick() - last_change) >= 60)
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
