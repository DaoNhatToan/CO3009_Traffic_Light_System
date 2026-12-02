#ifndef BUTTON_H
#define BUTTON_H

#include <stdint.h>

#define BUTTON_COUNT 5

typedef enum
{
    BUTTON_MODE = 0,
    BUTTON_SELECT,
    BUTTON_DECREASE,
    BUTTON_INCREASE,
    BUTTON_USER
} ButtonIndex;

void button_init(void);

void button_read(void);

uint8_t isButtonPressed(uint8_t index);

uint8_t isButtonLongPressed(uint8_t index);

#endif
