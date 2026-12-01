#ifndef BUZZER_H
#define BUZZER_H

typedef enum {
	MELODY_SUCCESS, /* 0 */
	MELODY_FAIL,    /* 1 */
	MELODY_RESET,   /* 2 */
	MELODY_ALERT,   /* 3 */
} Melody_t;

void Buzzer_Init(void);
void Buzzer_Play(Melody_t melody);
void Buzzer_Stop(void);
void Buzzer_Update(void);

#endif /* BUZZER_H */
