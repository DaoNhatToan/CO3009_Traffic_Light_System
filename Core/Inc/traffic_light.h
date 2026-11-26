#ifndef TRAFFIC_LIGHT_H
#define TRAFFIC_LIGHT_H

#include <stdint.h>

typedef enum
{
    RED = 0,
    GREEN,
    YELLOW,
    OFF
} TrafficState;

void traffic_init(void);

void traffic_set(uint8_t route, TrafficState state);

void traffic_all_off(void);

#endif
