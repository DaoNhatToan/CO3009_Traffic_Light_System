#ifndef SOFTWARE_TIMER_H
#define SOFTWARE_TIMER_H

#include <stdint.h>

#define MAX_TIMERS 10
#define TIMER_TICK_MS 10

void timer_init(void);

void setTimer(uint8_t index, uint32_t duration_ms);

void timer_update_10ms(void);

uint8_t isTimerExpired(uint8_t index);

uint32_t timer_remaining_seconds(uint8_t index);

void clearTimer(uint8_t index);

#endif
