#include "safe.h"

#include <stdbool.h>
#include "main.h"
#include "button.h"
#include "buzzer.h"
#include "encoder.h"
#include "seg7.h"

#define DIGIT_BASE 10u
#define DIR_CW (+1)
#define DIR_CCW (-1)

volatile SafeState_t g_state = SAFE_ENTERING;
volatile uint8_t g_digit_index = 0u;
volatile uint8_t g_current_digit = 0u;
volatile uint8_t g_entered[SAFE_CODE_LEN] = { 0u };

static void enter_state(SafeState_t state)
{
    g_state = state;
}

static int8_t dial_direction(void)
{
    return ((g_digit_index & 1u) == 0u) ? DIR_CW : DIR_CCW;
}

static void begin_digit(void)
{
    g_current_digit = 0u;
    Seg7_ShowDigit(g_current_digit);
}

static void begin_attempt(void)
{
    g_digit_index = 0u;
    for (uint8_t i = 0u; i < SAFE_CODE_LEN; i++)
    {
        g_entered[i] = 0u;
    }
    begin_digit();
    enter_state(SAFE_ENTERING);
}

static void increment_digit(void)
{
    g_current_digit = (uint8_t)((g_current_digit + 1u) % DIGIT_BASE);   /* 9 → 0 */
    Seg7_ShowDigit(g_current_digit);
}

static void confirm_digit(void)
{
    g_entered[g_digit_index] = g_current_digit;
    g_digit_index++;

    if (g_digit_index >= SAFE_CODE_LEN)
    {
        begin_attempt();
        return;
    }

    begin_digit();
}

static void handle_entering(int32_t detents, bool button_pressed)
{
	if (button_pressed)
	{
		Buzzer_Play(MELODY_RESET);
	}

    while ((detents != 0) && (g_state == SAFE_ENTERING)) {
        const int8_t click = (detents > 0) ? DIR_CW : DIR_CCW;
        detents -= click;

        if (click == dial_direction())
        {
            increment_digit();
        }
        else
        {
            confirm_digit();
        }
    }
}

void Safe_Init(void)
{
    begin_attempt();
}

void Safe_Update(void)
{
    const int32_t detents = Encoder_ReadDetents();
    const bool button_pressed = Button_WasPressed();

    switch (g_state) {
    	case SAFE_ENTERING: handle_entering(detents, button_pressed); break;
    	default: break;
    }
}
