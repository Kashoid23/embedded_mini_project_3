#include "buzzer.h"

#include "main.h"

extern TIM_HandleTypeDef htim4;

void Buzzer_Init(void)
{
	HAL_TIM_PWM_Start(&htim4, TIM_CHANNEL_1);
	__HAL_TIM_SET_COMPARE(&htim4, TIM_CHANNEL_1, 500); /* 50% Duty Cycle */
}
