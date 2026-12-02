#include "fsm_manual.h"
#include "button.h"
#include "global.h"
#include "traffic_light.h"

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

void fsm_manual_run(void)
{
    if (current_mode != MODE_MANUAL)
    {
        return;
    }

    if (isButtonPressed(BUTTON_SELECT))
    {
        current_phase = (TrafficPhase)((current_phase + 1) % 4);
        apply_phase();
    }
    else if (isButtonPressed(BUTTON_INCREASE))
    {
        current_phase = (TrafficPhase)((current_phase + 3) % 4);
        apply_phase();
    }
}
