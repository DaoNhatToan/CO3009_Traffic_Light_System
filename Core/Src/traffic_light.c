#include "traffic_light.h"
#include "main.h"

typedef struct
{
    GPIO_TypeDef *port;
    uint16_t pin;
} TrafficPin;

// Ví dụ tên User Label trong CubeMX:
// TL1_A, TL1_B, TL2_A, TL2_B

static const TrafficPin traffic_pins[4] =
{
    {TL1_A_GPIO_Port, TL1_A_Pin},
    {TL1_B_GPIO_Port, TL1_B_Pin},
    {TL2_A_GPIO_Port, TL2_A_Pin},
    {TL2_B_GPIO_Port, TL2_B_Pin}
};

void traffic_init(void)
{
    traffic_all_off();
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

    /*
     * TODO:
     * Dien bang ma GPIO theo bang to hop
     * tin hieu den tai muc 3.2 PDF.
     *
     * Khong tu y gan ma den khi chua doi chieu
     * voi mach thuc te.
     */

    switch (route)
    {
        case 1:
            // Dieu khien tuyen 1
            break;

        case 2:
            // Dieu khien tuyen 2
            break;
    }
}
