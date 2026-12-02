#include "global.h"

SystemMode current_mode = MODE_AUTOMATIC;
TrafficPhase current_phase = PHASE_RED1_GREEN2;
TuneTarget tune_target = TUNE_RED;
uint8_t time_red = DEFAULT_TIME_RED;
uint8_t time_green = DEFAULT_TIME_GREEN;
uint8_t time_yellow = DEFAULT_TIME_YELLOW;
