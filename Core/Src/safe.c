#include "safe.h"

#include <stdbool.h>
#include <stddef.h>
#include "main.h"
#include "button.h"
#include "buzzer.h"
#include "encoder.h"
#include "seg7.h"

#define DIGIT_BASE 10u
#define DIR_CW (+1)
#define DIR_CCW (-1)

static const uint8_t SECRET[SAFE_CODE_LEN] = { 1u, 2u, 3u, 4u };

typedef struct {
	uint8_t symbol;
	Melody_t melody;
	SafeState_t show_state;
	uint32_t show_ms;
} Failure_t;

static const Failure_t FAILURE_WRONG_CODE = {
	SEG7_SYM_FAIL,
	MELODY_FAIL,
	SAFE_SHOW_FAIL,
	SAFE_FAIL_SHOW_MS,
};
static const Failure_t FAILURE_RESET = {
	SEG7_SYM_MINUS,
	MELODY_RESET,
	SAFE_SHOW_RESET,
	SAFE_RESET_SHOW_MS,
};

volatile SafeState_t g_state = SAFE_ENTERING;
volatile uint8_t g_digit_index = 0u;
volatile uint8_t g_current_digit = 0u;
volatile uint8_t g_entered[SAFE_CODE_LEN] = { 0u };
volatile uint8_t g_attempts_used = 0u;

static uint32_t s_state_since = 0u;
static const Failure_t *s_failure = NULL;

static void enter_state(SafeState_t state)
{
    g_state = state;
    s_state_since = HAL_GetTick();
}

static bool state_elapsed(uint32_t duration_ms)
{
	return (HAL_GetTick() - s_state_since) >= duration_ms;
}

static int8_t dial_direction(void)
{
    return ((g_digit_index & 1u) == 0u) ? DIR_CW : DIR_CCW;
}

static bool code_matches(void)
{
	for (uint8_t i = 0u; i < SAFE_CODE_LEN; i++)
	{
		if (g_entered[i] != SECRET[i])
		{
			return false;
		}
	}
	return true;
}

static void begin_digit(void)
{
    g_current_digit = 0u;
    Seg7_ShowDigit(g_current_digit);
}

static void enter_alarm(void)
{
	Seg7_ShowPattern(SEG7_SYM_ALARM);
	Buzzer_Play(MELODY_ALERT);
	enter_state(SAFE_ALARM);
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

static void fail_attempt(const Failure_t *failure)
{
    g_attempts_used++;

    if (g_attempts_used >= SAFE_MAX_ATTEMPTS)
    {
    	enter_alarm();
    	return;
    }

    s_failure = failure;
    Seg7_ShowPattern(failure->symbol);
    Buzzer_Play(failure->melody);
    enter_state(failure->show_state);
}

static void open_safe(void)
{
    g_attempts_used = 0u;

    Seg7_ShowPattern(SEG7_SYM_OPEN);
    Buzzer_Play(MELODY_SUCCESS);
    enter_state(SAFE_OPEN);
}

static void check_code(void)
{
    if (code_matches())
    {
        open_safe();
    }
    else
    {
        fail_attempt(&FAILURE_WRONG_CODE);
    }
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
        check_code();
        return;
    }

    begin_digit();
}

static void handle_entering(int32_t detents, bool button_pressed)
{
	if (button_pressed)
	{
		fail_attempt(&FAILURE_RESET);
		return;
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

static void handle_show_failure(void)
{
    if (state_elapsed(s_failure->show_ms)) {
        begin_attempt();
    }
}

static void handle_open(bool button_pressed)
{
	if (button_pressed) {
		begin_attempt();
	}
}

static void handle_alarm(void)
{
#if SAFE_ALARM_MS > 0u
	if (state_elapsed(SAFE_ALARM_MS)) {
		Buzzer_Stop();
	}
#endif
}

void Safe_Init(void)
{
	g_attempts_used = 0u;
    begin_attempt();
}

void Safe_Update(void)
{
    const int32_t detents = Encoder_ReadDetents();
    const bool button_pressed = Button_WasPressed();

    switch (g_state) {
    	case SAFE_ENTERING:
    		handle_entering(detents, button_pressed);
    		break;
    	case SAFE_SHOW_FAIL:
    	case SAFE_SHOW_RESET:
    		handle_show_failure();
    		break;
    	case SAFE_OPEN:
    		handle_open(button_pressed);
    		break;
    	case SAFE_ALARM:
    		handle_alarm();
    		break;
    	default: break;
    }
}
