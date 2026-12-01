#ifndef ENCODER_H
#define ENCODER_H

#include <stdint.h>

#define ENC_COUNT_PER_DETENT 4
#define ENC_DIRECTION (+1)

extern volatile int32_t g_enc_total;

void Encoder_Init(void);
int32_t Encoder_ReadDetents(void); /* >0 — CW, <0 — CCW, 0 — null */

#endif /* ENCODER_H */
