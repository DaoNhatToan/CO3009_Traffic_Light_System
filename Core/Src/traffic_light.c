#include "traffic_light.h"
#include "main.h"

typedef struct
{
    GPIO_TypeDef *port;
    uint16_t pin;
} TrafficPin;

static const TrafficPin traffic_pins[4] =
{
    {TL1_A_GPIO_Port, TL1_A_Pin},
    {TL1_B_GPIO_Port, TL1_B_Pin},
    {TL2_A_GPIO_Port, TL2_A_Pin},
    {TL2_B_GPIO_Port, TL2_B_Pin}
};

void traffic_init(void)
{
    /* Start in a safe state while the other peripherals initialize. */
    traffic_set(1, RED);
    traffic_set(2, RED);
}

static void traffic_write(
    uint8_t index,
    GPIO_PinState state)
{
    HAL_GPIO_WritePin(
        traffic_pins[index].port,
        traffic_pins[index].pin,
        state
    );
}

void traffic_all_off(void)
{
    for (uint8_t i = 0; i < 4; i++)
    {
        traffic_write(i, GPIO_PIN_RESET);
    }
}

void traffic_set(uint8_t route, TrafficState state)
{
    if (route < 1 || route > 2)
        return;

    uint8_t pattern;
    switch (state)
    {
        case RED:
            pattern = 0x03;
            break;
        case GREEN:
            pattern = 0x02;
            break;
        case YELLOW:
            pattern = 0x01;
            break;
        case OFF:
            pattern = 0x00;
            break;
        default:
            return;
    }

    uint8_t index = (route - 1) * 2;
    traffic_write(index, (pattern & 0x02) ? GPIO_PIN_SET : GPIO_PIN_RESET);
    traffic_write(index + 1, (pattern & 0x01) ? GPIO_PIN_SET : GPIO_PIN_RESET);
}
