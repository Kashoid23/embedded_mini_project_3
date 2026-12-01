#ifndef BUTTON_H
#define BUTTON_H

#include <stdbool.h>

#define BUTTON_DEBOUNCE_MS 30u

void Button_Init(void);
bool Button_WasPressed(void);

#endif /* BUTTON_H */
