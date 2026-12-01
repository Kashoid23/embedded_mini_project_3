#include "button.h"

#include <stdint.h>
#include "main.h"

#define BUTTON_LEVEL_PRESSED GPIO_PIN_RESET

static GPIO_PinState s_raw_level = GPIO_PIN_SET;
static GPIO_PinState s_stable_level = GPIO_PIN_SET;
static uint32_t s_raw_since = 0u;

static GPIO_PinState read_pin(void)
{
	return HAL_GPIO_ReadPin(ENC_SW_GPIO_Port, ENC_SW_Pin);
}

void Button_Init(void)
{
	s_raw_level = read_pin();
	s_stable_level = s_raw_level;
	s_raw_since = HAL_GetTick();
}

bool Button_WasPressed(void)
{
	const GPIO_PinState raw = read_pin();
	const uint32_t now = HAL_GetTick();

	if (raw != s_raw_level)
	{
		s_raw_level = raw;
		s_raw_since = now;
		return false;
	}

	const bool is_settled = (now - s_raw_since) >= BUTTON_DEBOUNCE_MS;
	if (!is_settled || (raw == s_stable_level))
	{
		return false;
	}

	s_stable_level = raw;
	return s_stable_level == BUTTON_LEVEL_PRESSED;
}
