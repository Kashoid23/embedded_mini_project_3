#ifndef SAFE_H
#define SAFE_H

#include <stdint.h>

#define SAFE_CODE_LEN 4u
#define SAFE_MAX_ATTEMPTS 3u
#define SAFE_FAIL_SHOW_MS 1500u
#define SAFE_RESET_SHOW_MS 600u
#define SAFE_ALARM_MS 0u

typedef enum {
    SAFE_ENTERING,
    SAFE_SHOW_FAIL,
    SAFE_SHOW_RESET,
    SAFE_OPEN,
    SAFE_ALARM,
} SafeState_t;

extern volatile SafeState_t g_state;
extern volatile uint8_t g_digit_index;
extern volatile uint8_t g_current_digit;
extern volatile uint8_t g_entered[SAFE_CODE_LEN];
extern volatile uint8_t g_attempts_used;

void Safe_Init(void);
void Safe_Update(void);

#endif /* SAFE_H */
