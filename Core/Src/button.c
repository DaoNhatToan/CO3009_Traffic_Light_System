
#include "button.h"
#include "main.h"

#define DEBOUNCE_TIME 3
#define LONG_PRESS_TIME 100

typedef struct
{
    GPIO_TypeDef *port;
    uint16_t pin;

    uint8_t pressed_level;
    uint8_t state;
    uint8_t counter;

    uint8_t pressed_flag;
    uint8_t long_press_flag;

    uint16_t hold_time;

} Button_t;

static Button_t buttons[BUTTON_COUNT] =
{
    {BTN1_GPIO_Port, BTN1_Pin, GPIO_PIN_RESET, 1, 0, 0, 0, 0},
    {BTN2_GPIO_Port, BTN2_Pin, GPIO_PIN_RESET, 1, 0, 0, 0, 0},
    {BTN3_GPIO_Port, BTN3_Pin, GPIO_PIN_RESET, 1, 0, 0, 0, 0},
    {BTN4_GPIO_Port, BTN4_Pin, GPIO_PIN_RESET, 1, 0, 0, 0, 0},
    {B1_GPIO_Port, B1_Pin, GPIO_PIN_SET, 0, 0, 0, 0, 0}
};

void button_init(void)
{
    for (uint8_t i = 0; i < BUTTON_COUNT; i++)
    {
        buttons[i].state = HAL_GPIO_ReadPin(
            buttons[i].port,
            buttons[i].pin
        );
        buttons[i].counter = 0;
        buttons[i].pressed_flag = 0;
        buttons[i].long_press_flag = 0;
        buttons[i].hold_time = 0;
    }
}

void button_read(void)
{
    for (uint8_t i = 0; i < BUTTON_COUNT; i++)
    {
        uint8_t raw = HAL_GPIO_ReadPin(
            buttons[i].port,
            buttons[i].pin
        );

        // Debouncing
        if (raw != buttons[i].state)
        {
            buttons[i].counter++;

            if (buttons[i].counter >= DEBOUNCE_TIME)
            {
                buttons[i].state = raw;
                buttons[i].counter = 0;

                if (raw == buttons[i].pressed_level)
                {
                    buttons[i].pressed_flag = 1;
                    buttons[i].hold_time = 0;
                    buttons[i].long_press_flag = 0;
                }
                else
                {
                    buttons[i].hold_time = 0;
                }
            }
        }
        else
        {
            buttons[i].counter = 0;
        }

        // Phat hien nhan giu
        if (buttons[i].state == buttons[i].pressed_level)
        {
            if (buttons[i].hold_time < LONG_PRESS_TIME)
            {
                buttons[i].hold_time++;
            }

            if (buttons[i].hold_time == LONG_PRESS_TIME)
            {
                buttons[i].long_press_flag = 1;
            }
        }
    }
}

uint8_t isButtonPressed(uint8_t index)
{
    if (index >= BUTTON_COUNT) return 0;

    if (buttons[index].pressed_flag)
    {
        buttons[index].pressed_flag = 0;
        return 1;
    }

    return 0;
}

uint8_t isButtonLongPressed(uint8_t index)
{
    if (index >= BUTTON_COUNT) return 0;

    if (buttons[index].long_press_flag)
    {
        buttons[index].long_press_flag = 0;
        return 1;
    }

    return 0;
}
