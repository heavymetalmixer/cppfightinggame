#ifndef CPPFG_STATE_MACHINE_H
#define CPPFG_STATE_MACHINE_H

#include <stdint.h>
#include <stdbool.h>
#include "asserts.h"



// Identifies common character states
typedef enum Combat_State_ID
{
    COMBAT_STATE_ID_STANDING = 0,
    COMBAT_STATE_ID_CROUCHING,
    COMBAT_STATE_ID_WALKING_FORWARD,
    COMBAT_STATE_ID_WALKING_BACKWARDS,
    COMBAT_STATE_ID_JUMP
} Combat_State_ID;

// Provides an interface for combat states to respond for various events
typedef struct Combat_State_Callbacks
{
    void (*on_start)(void);         // Called when starting an action
    void (*on_update)(void);        // Called every frame
    void (*on_end)(void);           // Called when finishing an action
} Combat_State_Callbacks;

void state_machine_on_start(void);

void state_machine_on_update(void);

void state_machine_on_end(void);


#define MAX_COMBAT_STATES 256

typedef struct Combat_State_Registery
{
    Combat_State_Callbacks combat_states[MAX_COMBAT_STATES];
} Combat_State_Registery;

void state_machine_register_common_state(Combat_State_Registery* const self, Combat_State_ID state_id, const Combat_State_Callbacks* const state_callbacks);


typedef struct State_Executor
{
    Combat_State_Registery state_registery;
} State_Executor;


void test_register_a_combat_state(void);


#endif // CPPFG_STATE_MACHINE_H
