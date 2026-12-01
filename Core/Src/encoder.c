#include "encoder.h"

#include "main.h"

extern TIM_HandleTypeDef htim3;

volatile int32_t g_enc_total = 0;

static uint16_t s_last_count = 0u;
static int32_t s_accum = 0;

static uint16_t read_counter(void)
{
	return (uint16_t)__HAL_TIM_GET_COUNTER(&htim3);
}

void Encoder_Init(void)
{
	HAL_TIM_Encoder_Start(&htim3, TIM_CHANNEL_ALL);
	s_last_count = read_counter();
	s_accum = 0;
}

int32_t Encoder_ReadDetents(void)
{
	const uint16_t now = read_counter();

	/* 0/65535: 2 - 65534 → (uint16_t) 4 → (int16_t) +4;   65534 - 2 → 65532 → (int16_t) -4 */
	const int16_t diff = (int16_t)(uint16_t)(now - s_last_count);
	const int32_t delta = (int32_t)diff * ENC_DIRECTION;
	s_last_count = now;

	g_enc_total += delta;
	s_accum += delta;

	const int32_t steps = s_accum / ENC_COUNT_PER_DETENT;
	s_accum -= steps * ENC_COUNT_PER_DETENT;

	return steps;
}
