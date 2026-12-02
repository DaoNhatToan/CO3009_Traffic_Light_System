#ifndef FSM_AUTOMATIC_H
#define FSM_AUTOMATIC_H

#include <stdint.h>

void fsm_automatic_start(void);
void fsm_automatic_start_safe(void);
void fsm_automatic_run(void);
uint8_t fsm_automatic_is_waiting_safe(void);

#endif
