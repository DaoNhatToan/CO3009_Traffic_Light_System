#ifndef GLOBAL_H
#define GLOBAL_H

#include <stdint.h>

#define DEFAULT_TIME_RED       10U
#define DEFAULT_TIME_GREEN      7U
#define DEFAULT_TIME_YELLOW     3U

typedef enum
{
    MODE_AUTOMATIC = 0,
    MODE_MANUAL,
    MODE_TUNING
} SystemMode;

typedef enum
{
    PHASE_RED1_GREEN2 = 0,
    PHASE_RED1_YELLOW2,
    PHASE_GREEN1_RED2,
    PHASE_YELLOW1_RED2
} TrafficPhase;

typedef enum
{
    TUNE_RED = 0,
    TUNE_GREEN,
    TUNE_YELLOW
} TuneTarget;

extern SystemMode current_mode;
extern TrafficPhase current_phase;
extern TuneTarget tune_target;
extern uint8_t time_red;
extern uint8_t time_green;
extern uint8_t time_yellow;

#endif
