#include "main.h"
#include "scheduler.h"
#include "software_timer.h"
#include "button.h"
#include "traffic_light.h"
#include "dht20.h"
#include "lcd.h"

void timer_task(void)
{
    timer_update_10ms();
}

void button_task(void)
{
    button_read();
}

void sensor_task(void)
{
    // Doc DHT20 theo chu ky
}

void main_display_task(void)
{
    // Cap nhat LCD
}

