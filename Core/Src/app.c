#include "app.h"
#include <stdio.h>
#include "button.h"
#include "dht20.h"
#include "fsm_automatic.h"
#include "fsm_manual.h"
#include "fsm_tuning.h"
#include "global.h"
#include "lcd.h"
#include "scheduler.h"
#include "software_timer.h"
#include "traffic_light.h"
#include "main.h"

static DHT20_Data sensor_data;
static uint8_t sensor_ready;
static uint8_t sensor_pending;
static uint8_t sensor_valid;
static uint8_t sensor_error;
static uint8_t lcd_ready;
static uint8_t emergency_stop;

static uint8_t display_phase_duration(void)
{
    return (current_phase == PHASE_RED1_GREEN2 ||
            current_phase == PHASE_GREEN1_RED2) ?
            time_green : time_yellow;
}

static void add_task(void (*task)(void), uint32_t delay, uint32_t period)
{
    if (SCH_Add_Task(task, delay, period) == 0)
    {
        Error_Handler();
    }
}

static void timer_task(void)
{
    timer_update_10ms();
}

static void button_task(void)
{
    button_read();
}

static void clear_control_button_events(void)
{
    (void)isButtonPressed(BUTTON_MODE);
    (void)isButtonPressed(BUTTON_SELECT);
    (void)isButtonPressed(BUTTON_DECREASE);
    (void)isButtonPressed(BUTTON_INCREASE);
}

static void emergency_task(void)
{
    if (!isButtonPressed(BUTTON_USER))
    {
        if (emergency_stop)
        {
            clear_control_button_events();
        }
        return;
    }

    if (!emergency_stop && current_mode == MODE_TUNING)
    {
        fsm_tuning_reset_defaults();
        clear_control_button_events();
        return;
    }

    if (!emergency_stop)
    {
        emergency_stop = 1;
        clearTimer(0);
        traffic_set(1, RED);
        traffic_set(2, RED);
        clear_control_button_events();
        return;
    }

    emergency_stop = 0;
    current_mode = MODE_AUTOMATIC;
    clear_control_button_events();
    fsm_automatic_start_safe();
}

static void mode_task(void)
{
    if (emergency_stop)
    {
        return;
    }

    if (!isButtonPressed(BUTTON_MODE))
    {
        return;
    }

    if (current_mode == MODE_AUTOMATIC)
    {
        current_mode = MODE_MANUAL;
        clearTimer(0);
    }
    else if (current_mode == MODE_MANUAL)
    {
        current_mode = MODE_TUNING;
        clearTimer(0);
        traffic_set(1, RED);
        traffic_set(2, RED);
        fsm_tuning_begin();
    }
    else
    {
        current_mode = MODE_AUTOMATIC;
        fsm_automatic_start_safe();
    }
}

static void automatic_task(void)
{
    if (!emergency_stop)
    {
        fsm_automatic_run();
    }
}

static void manual_task(void)
{
    if (!emergency_stop)
    {
        fsm_manual_run();
    }
}

static void tuning_task(void)
{
    if (!emergency_stop)
    {
        fsm_tuning_run();
    }
}

static void sensor_read_task(void)
{
    sensor_pending = 0;
    sensor_valid = (DHT20_Read(&sensor_data) == HAL_OK);
    sensor_error = !sensor_valid;
}

static void sensor_task(void)
{
    if (!sensor_ready || sensor_pending)
    {
        return;
    }

    if (DHT20_StartMeasurement() != HAL_OK)
    {
        sensor_valid = 0;
        sensor_error = 1;
        return;
    }

    sensor_pending = 1;
    if (SCH_Add_Task(sensor_read_task, 10, 0) == 0)
    {
        sensor_pending = 0;
        sensor_valid = 0;
        sensor_error = 1;
    }
}

static void display_line(uint8_t row, const char *text)
{
    char line[17];
    uint8_t i = 0;

    while (i < 16 && text[i] != '\0')
    {
        line[i] = text[i];
        i++;
    }
    while (i < 16)
    {
        line[i++] = ' ';
    }
    line[16] = '\0';

    if (LCD_SetCursor(row, 0) != HAL_OK ||
        LCD_SendString(line) != HAL_OK)
    {
        lcd_ready = 0;
    }
}

static void display_mode(void)
{
    char line1[17];
    char line2[17];

    if (current_mode == MODE_MANUAL)
    {
        (void)snprintf(line1, sizeof(line1), "MANUAL PHASE %u",
                       (unsigned)(current_phase + 1));
        (void)snprintf(line2, sizeof(line2), "B2 NEXT B4 PREV");
    }
    else
    {
        const char *name = tune_target == TUNE_RED ? "RED" :
                           tune_target == TUNE_GREEN ? "GREEN" : "YELLOW";
        uint8_t value = tune_target == TUNE_RED ? fsm_tuning_pending_red() :
                        tune_target == TUNE_GREEN ? fsm_tuning_pending_green() :
                        fsm_tuning_pending_yellow();
        (void)snprintf(line1, sizeof(line1), "TUNE %s %us",
                       name, value);
        (void)snprintf(line2, sizeof(line2), "%s",
                       fsm_tuning_values_saved() ?
                       "SAVED HOLD B2" : "B3-/B4+ HOLD B2");
    }

    display_line(0, line1);
    display_line(1, line2);
}

static void display_automatic(void)
{
    char line1[17];
    char line2[17];

    if (fsm_automatic_is_waiting_safe())
    {
        (void)snprintf(line1, sizeof(line1), "AUTO ALL RED 1s");
    }
    else
    {
        (void)snprintf(line1, sizeof(line1), "AUTO P%u L%02lu/%02us",
                       (unsigned)(current_phase + 1),
                       (unsigned long)timer_remaining_seconds(0),
                       (unsigned)display_phase_duration());
    }

    if (!sensor_valid)
    {
        (void)snprintf(line2, sizeof(line2), "%s",
                       !sensor_ready ? "DHT20 NOT FOUND" :
                       sensor_error ? "DHT20 READ ERROR" :
                                      "DHT20 WAITING");
    }
    else
    {
        int16_t temperature = (int16_t)(sensor_data.temperature * 10.0f);
        uint16_t absolute_temperature = (uint16_t)(temperature < 0 ?
                                          -temperature : temperature);
        uint16_t humidity = (uint16_t)(sensor_data.humidity * 10.0f + 0.5f);
        uint16_t temp_fraction = absolute_temperature % 10U;

        (void)snprintf(line2, sizeof(line2), "T%s%u.%uC H%u.%u%%",
                       temperature < 0 ? "-" : "",
                       (unsigned)(absolute_temperature / 10U),
                       (unsigned)temp_fraction,
                       (unsigned)(humidity / 10U),
                       (unsigned)(humidity % 10U));
    }

    display_line(0, line1);
    display_line(1, line2);
}

static void display_task(void)
{
    if (!lcd_ready)
    {
        return;
    }

    if (emergency_stop)
    {
        display_line(0, "EMERGENCY STOP");
        display_line(1, "PC13 TO RESUME");
        return;
    }

    if (current_mode == MODE_AUTOMATIC)
    {
        display_automatic();
        return;
    }

    display_mode();
}

void app_init(void)
{
    emergency_stop = 0;
    timer_init();
    button_init();
    traffic_init();

    lcd_ready = (LCD_Init() == HAL_OK);
    sensor_ready = (DHT20_Init() == HAL_OK);
    fsm_automatic_start();

    add_task(timer_task, 1, 1);
    add_task(button_task, 1, 1);
    add_task(emergency_task, 1, 1);
    add_task(mode_task, 1, 10);
    add_task(automatic_task, 1, 10);
    add_task(manual_task, 1, 10);
    add_task(tuning_task, 1, 10);
    add_task(display_task, 10, 50);

    if (sensor_ready)
    {
        add_task(sensor_task, 10, 200);
    }
}
