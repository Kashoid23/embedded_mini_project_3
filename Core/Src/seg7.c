#include "seg7.h"

#include <stdbool.h>
#include "main.h"

#define SEG7_SEGMENT_COUNT 7u
#define SEG7_DIGIT_COUNT 10u

#if SEG7_COMMON_ANODE
#define SEG7_LEVEL_ON GPIO_PIN_RESET
#define SEG7_LEVEL_OFF GPIO_PIN_SET
#else
#define SEG7_LEVEL_ON GPIO_PIN_SET
#define SEG7_LEVEL_OFF GPIO_PIN_RESET
#endif

typedef struct {
	GPIO_TypeDef *port;
	uint16_t pin;
} Seg7Pin_t;

static const Seg7Pin_t SEGMENT_PINS[SEG7_SEGMENT_COUNT] = {
	{SEG_A_GPIO_Port, SEG_A_Pin}, /* a → PB12 */
	{SEG_B_GPIO_Port, SEG_B_Pin}, /* b → PB13 */
	{SEG_C_GPIO_Port, SEG_C_Pin}, /* c → PB14 */
	{SEG_D_GPIO_Port, SEG_D_Pin}, /* d → PB15 */
	{SEG_E_GPIO_Port, SEG_E_Pin}, /* e → PA8 */
	{SEG_F_GPIO_Port, SEG_F_Pin}, /* f → PA9 */
	{SEG_G_GPIO_Port, SEG_G_Pin}  /* g → PA10 */
};

static const uint8_t DIGITS[SEG7_DIGIT_COUNT] = {
	0x3Fu, /* 0 */
	0x06u, /* 1 */
	0x5Bu, /* 2 */
	0x4Fu, /* 3 */
	0x66u, /* 4 */
	0x6Du, /* 5 */
	0x7Du, /* 6 */
	0x07u, /* 7 */
	0x7Fu, /* 8 */
	0x6Fu  /* 9 */
};

volatile uint8_t g_seg_pattern = SEG7_SYM_BLANK;

static void write_pattern(uint8_t pattern)
{
	for (uint8_t bit = 0u; bit < SEG7_SEGMENT_COUNT; bit++)
	{
		const bool is_on = ((pattern >> bit) & 1u) != 0u;
		HAL_GPIO_WritePin(SEGMENT_PINS[bit].port, SEGMENT_PINS[bit].pin, is_on ? SEG7_LEVEL_ON : SEG7_LEVEL_OFF);
	}
	g_seg_pattern = pattern;
}

void Seg7_Init(void)
{
	write_pattern(SEG7_SYM_BLANK);
}

void Seg7_ShowPattern(uint8_t pattern)
{
	if (pattern != g_seg_pattern)
	{
		write_pattern(pattern);
	}
}

void Seg7_ShowDigit(uint8_t digit)
{
	if (digit < SEG7_DIGIT_COUNT)
	{
		Seg7_ShowPattern(DIGITS[digit]);
	}
}
