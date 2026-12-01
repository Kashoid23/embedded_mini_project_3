#include "buzzer.h"

#include <stdbool.h>
#include <stddef.h>
#include <stdint.h>
#include "main.h"

extern TIM_HandleTypeDef htim4;

#define BUZZER_TIMER_HZ 1000000u /* 1 MHz timer clock frequency */
#define BUZZER_CHANNEL TIM_CHANNEL_1

#define ARRAY_LEN(a) (sizeof(a) / sizeof((a)[0]))

#define REST 0u
#define NOTE_C4 262u
#define NOTE_E4 330u
#define NOTE_G4 392u
#define NOTE_A4 440u
#define NOTE_C5 523u
#define NOTE_E5 659u
#define NOTE_G5 784u
#define NOTE_C6 1047u

#define ALERT_HIGH_HZ 960u
#define ALERT_LOW_HZ 770u

typedef struct {
	uint16_t freq_hz;
	uint16_t duration_ms;
} Note_t;

typedef struct {
	const Note_t *notes;
	uint8_t length;
	bool loop;
} MelodyDef_t;

static const Note_t SUCCESS_NOTES[] = {
	{NOTE_C5, 120u},
	{NOTE_E5, 120u},
	{NOTE_G5, 120u},
	{NOTE_C6, 350u}
};

static const Note_t FAIL_NOTES[] = {
	{NOTE_G4, 200u},
	{REST, 60u},
	{NOTE_E4, 200u},
	{REST, 60u},
	{NOTE_C4, 450u},
};

static const Note_t RESET_NOTES[] = {
	{NOTE_A4, 100u},
	{REST, 80u},
	{NOTE_A4, 100u}
};

static const Note_t ALERT_NOTES[] = {
	{ALERT_HIGH_HZ, 300u},
	{ALERT_LOW_HZ, 300u}
};

static const MelodyDef_t MELODIES[] = {
	[MELODY_SUCCESS] = {SUCCESS_NOTES, ARRAY_LEN(SUCCESS_NOTES), false},
	[MELODY_FAIL] = {FAIL_NOTES, ARRAY_LEN(FAIL_NOTES), false},
	[MELODY_RESET] = {RESET_NOTES, ARRAY_LEN(RESET_NOTES), false},
	[MELODY_ALERT] = {ALERT_NOTES, ARRAY_LEN(ALERT_NOTES), true}
};

static const MelodyDef_t *s_melody = NULL;
static uint8_t s_note_index = 0u;
static uint32_t s_note_start = 0u;

static void set_static_compare_value(uint32_t value)
{
	__HAL_TIM_SET_COMPARE(&htim4, BUZZER_CHANNEL, value);
}

static void set_tone(uint16_t freq_hz)
{
	if (freq_hz == REST)
	{
		set_static_compare_value(0u);
		return;
	}
	const uint32_t period = BUZZER_TIMER_HZ / freq_hz;
	__HAL_TIM_SET_AUTORELOAD(&htim4, period - 1u);
	set_static_compare_value(period / 2u);
}

static const Note_t *current_note(void)
{
	return &s_melody->notes[s_note_index];
}

static void start_current_note(void)
{
	set_tone(current_note()->freq_hz);
	s_note_start = HAL_GetTick();
}

void Buzzer_Init(void)
{
	set_static_compare_value(0u);
	HAL_TIM_PWM_Start(&htim4, BUZZER_CHANNEL);
}

void Buzzer_Play(Melody_t melody)
{
	s_melody = &MELODIES[melody];
	s_note_index = 0u;
	start_current_note();
}

void Buzzer_Stop(void)
{
	s_melody = NULL;
	set_tone(REST);
}

void Buzzer_Update(void)
{
	if (s_melody == NULL)
	{
		return;
	}

	if ((HAL_GetTick() - s_note_start) < current_note()->duration_ms)
	{
		return;
	}

	s_note_index++;

	if (s_note_index >= s_melody->length)
	{
		if (!s_melody->loop)
		{
			Buzzer_Stop();
			return;
		}
		s_note_index = 0u;
	}

	start_current_note();
}
