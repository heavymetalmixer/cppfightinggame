#ifndef CPPFG_COMMON_STATES_H
#define CPPFG_COMMON_STATES_H


#include <stdio.h>

#include "state_machine.h"


// Standing state
typedef struct Common_State_Standing
{
    int dummy;
} Common_State_Standing;

void common_state_standing_on_start(Combat_State_Context* const context);

void common_state_standing_on_update(Combat_State_Context* const context);

void common_state_standing_on_end(Combat_State_Context* const context);


// Crouching state
typedef struct Common_State_Crouching
{
    int dummy;
} Common_State_Crouching;

void common_state_crouching_on_start(Combat_State_Context* const context);

void common_state_crouching_on_update(Combat_State_Context* const context);

void common_state_crouching_on_end(Combat_State_Context* const context);


void common_state_walking_forward_on_start(Combat_State_Context* const context);

void common_state_walking_forward_on_update(Combat_State_Context* const context);

void common_state_walking_forward_on_end(Combat_State_Context* const context);


#endif // CPPFG_COMMON_STATES_H
