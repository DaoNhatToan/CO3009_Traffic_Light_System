#include "software_timer.h"

static volatile uint32_t timer_counter[MAX_TIMERS];

static volatile uint8_t timer_flag[MAX_TIMERS];

void timer_init(void)
{
    for (uint8_t i = 0; i < MAX_TIMERS; i++)
    {
        timer_counter[i] = 0;
        timer_flag[i] = 0;
    }
}

void setTimer(uint8_t index, uint32_t duration_ms)
{
    if (index >= MAX_TIMERS) return;

    timer_counter[index] = duration_ms / TIMER_TICK_MS;
    if (duration_ms % TIMER_TICK_MS != 0)
    {
        timer_counter[index]++;
    }

    timer_flag[index] = (duration_ms == 0);
}

void timer_update_10ms(void)
{
    for (uint8_t i = 0; i < MAX_TIMERS; i++)
    {
        if (timer_counter[i] > 0)
        {
            timer_counter[i]--;

            if (timer_counter[i] == 0)
            {
                timer_flag[i] = 1;
            }
        }
    }
}

uint8_t isTimerExpired(uint8_t index)
{
    if (index >= MAX_TIMERS) return 0;

    return timer_flag[index];
}

uint32_t timer_remaining_seconds(uint8_t index)
{
    if (index >= MAX_TIMERS) return 0;

    uint32_t ticks = timer_counter[index];
    return (ticks + (1000U / TIMER_TICK_MS) - 1U) /
           (1000U / TIMER_TICK_MS);
}

void clearTimer(uint8_t index)
{
    if (index >= MAX_TIMERS) return;

    timer_counter[index] = 0;
    timer_flag[index] = 0;
}
