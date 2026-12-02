#ifndef FSM_TUNING_H
#define FSM_TUNING_H

#include <stdint.h>

void fsm_tuning_begin(void);
void fsm_tuning_reset_defaults(void);
void fsm_tuning_run(void);
uint8_t fsm_tuning_values_saved(void);
uint8_t fsm_tuning_pending_red(void);
uint8_t fsm_tuning_pending_green(void);
uint8_t fsm_tuning_pending_yellow(void);

#endif
