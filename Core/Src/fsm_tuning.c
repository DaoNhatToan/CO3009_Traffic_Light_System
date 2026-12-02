#include "fsm_tuning.h"
#include "button.h"
#include "global.h"

static uint8_t pending_red;
static uint8_t pending_green;
static uint8_t pending_yellow;
static uint8_t values_saved;

void fsm_tuning_begin(void)
{
    pending_red = time_red;
    pending_green = time_green;
    pending_yellow = time_yellow;
    values_saved = 0;
    tune_target = TUNE_RED;
}

void fsm_tuning_reset_defaults(void)
{
    pending_red = DEFAULT_TIME_RED;
    pending_green = DEFAULT_TIME_GREEN;
    pending_yellow = DEFAULT_TIME_YELLOW;

    time_red = DEFAULT_TIME_RED;
    time_green = DEFAULT_TIME_GREEN;
    time_yellow = DEFAULT_TIME_YELLOW;

    tune_target = TUNE_RED;
    values_saved = 1;
}

static void adjust_time(int8_t direction)
{
    if (tune_target == TUNE_RED)
    {
        if (direction > 0 && pending_red < 99)
        {
            pending_red++;
            pending_green++;
        }
        else if (direction < 0 && pending_red > pending_yellow + 1U)
        {
            pending_red--;
            pending_green--;
        }
    }
    else if (tune_target == TUNE_GREEN)
    {
        if (direction > 0 && pending_red < 99)
        {
            pending_green++;
            pending_red++;
        }
        else if (direction < 0 && pending_green > 1)
        {
            pending_green--;
            pending_red--;
        }
    }
    else if (direction > 0 && pending_red < 99)
    {
        pending_yellow++;
        pending_red++;
    }
    else if (direction < 0 && pending_yellow > 1)
    {
        pending_yellow--;
        pending_red--;
    }

    values_saved = 0;
}

void fsm_tuning_run(void)
{
    if (current_mode != MODE_TUNING)
    {
        return;
    }

    uint8_t long_select = isButtonLongPressed(BUTTON_SELECT);
    uint8_t select_pressed = isButtonPressed(BUTTON_SELECT);

    if (long_select)
    {
        /* Keep the four-button layout: hold Select to commit the draft. */
        if (pending_green >= 1U && pending_yellow >= 1U &&
            pending_red <= 99U &&
            pending_red == (pending_green + pending_yellow))
        {
            time_red = pending_red;
            time_green = pending_green;
            time_yellow = pending_yellow;
            values_saved = 1;
        }
    }
    else if (select_pressed)
    {
        tune_target = (TuneTarget)((tune_target + 1U) % 3U);
    }

    if (isButtonPressed(BUTTON_INCREASE))
    {
        adjust_time(1);
    }
    if (isButtonPressed(BUTTON_DECREASE))
    {
        adjust_time(-1);
    }
}

uint8_t fsm_tuning_values_saved(void)
{
    return values_saved;
}

uint8_t fsm_tuning_pending_red(void) { return pending_red; }
uint8_t fsm_tuning_pending_green(void) { return pending_green; }
uint8_t fsm_tuning_pending_yellow(void) { return pending_yellow; }
