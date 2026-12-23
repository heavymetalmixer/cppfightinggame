#ifndef CPPFG_COMMON_STATES_H
#define CPPFG_COMMON_STATES_H


#include <stdio.h>


// Standing state
typedef struct Common_State_Standing
{
    int dummy;
} Common_State_Standing;

void common_state_standing_on_start(Common_State_Standing* const self);

void common_state_standing_on_update(Common_State_Standing* const self);

void common_state_standing_on_end(Common_State_Standing* const self);


// Crouching state
typedef struct Common_State_Crouching
{
    int dummy;
} Common_State_Crouching;

void common_state_crouching_on_start(Common_State_Crouching* const self);

void common_state_crouching_on_update(Common_State_Crouching* const self);

void common_state_crouching_on_end(Common_State_Crouching* const self);


#endif // CPPFG_COMMON_STATES_H
