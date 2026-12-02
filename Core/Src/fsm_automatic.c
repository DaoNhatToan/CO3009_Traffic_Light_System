#include "fsm_automatic.h"
#include "global.h"
#include "software_timer.h"
#include "traffic_light.h"

static uint8_t waiting_all_red;

static void apply_phase(void)
{
    switch (current_phase)
    {
        case PHASE_RED1_GREEN2:
            traffic_set(1, RED);
            traffic_set(2, GREEN);
            break;
        case PHASE_RED1_YELLOW2:
            traffic_set(1, RED);
            traffic_set(2, YELLOW);
            break;
        case PHASE_GREEN1_RED2:
            traffic_set(2, RED);
            traffic_set(1, GREEN);
            break;
        default:
            traffic_set(2, RED);
            traffic_set(1, YELLOW);
            break;
    }
}

static uint8_t phase_duration(void)
{
    return (current_phase == PHASE_RED1_GREEN2 ||
            current_phase == PHASE_GREEN1_RED2) ?
            time_green : time_yellow;
}

void fsm_automatic_start(void)
{
    waiting_all_red = 0;
    current_phase = PHASE_RED1_GREEN2;
    apply_phase();
    setTimer(0, (uint32_t)time_green * 1000U);
}

void fsm_automatic_start_safe(void)
{
    traffic_set(1, RED);
    traffic_set(2, RED);
    waiting_all_red = 1;
    setTimer(0, 1000U);
}

uint8_t fsm_automatic_is_waiting_safe(void)
{
    return waiting_all_red;
}

void fsm_automatic_run(void)
{
    if (current_mode != MODE_AUTOMATIC || !isTimerExpired(0))
    {
        return;
    }

    clearTimer(0);
    if (waiting_all_red)
    {
        waiting_all_red = 0;
        current_phase = PHASE_RED1_GREEN2;
        apply_phase();
        setTimer(0, (uint32_t)time_green * 1000U);
        return;
    }

    switch (current_phase)
    {
        case PHASE_RED1_GREEN2:
            current_phase = PHASE_RED1_YELLOW2;
            break;
        case PHASE_RED1_YELLOW2:
            current_phase = PHASE_GREEN1_RED2;
            break;
        case PHASE_GREEN1_RED2:
            current_phase = PHASE_YELLOW1_RED2;
            break;
        case PHASE_YELLOW1_RED2:
        default:
            current_phase = PHASE_RED1_GREEN2;
            break;
    }
    apply_phase();
    setTimer(0, (uint32_t)phase_duration() * 1000U);
}
