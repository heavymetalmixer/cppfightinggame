#ifndef CPPFG_STATE_MACHINE_H
#define CPPFG_STATE_MACHINE_H

#include <stdint.h>
#include <stdbool.h>

#include "asserts.h"
#include "../input.h"
#include "../component.h"


// Identifies common character states
typedef enum Combat_State_ID
{
    COMBAT_STATE_ID_STANDING = 0,
    COMBAT_STATE_ID_CROUCHING,
    COMBAT_STATE_ID_WALKING_FORWARD,
    COMBAT_STATE_ID_WALKING_BACKWARDS,
    COMBAT_STATE_ID_JUMP
} Combat_State_ID;


typedef struct Combat_State_Context
{
    bool transition;                // Indicates that a state transition has been triggered.
    Combat_State_ID next_state;     // Next state to transition to.
    Input_Command input_command;
    Physics_Component* physics_component;
} Combat_State_Context;


typedef struct Combat_State_Callbacks Combat_State_Callbacks;

// Provides an interface for combat states to respond for various events
typedef struct Combat_State_Callbacks
{
    void (*on_start)(Combat_State_Context* const context);         // Called when starting an action
    void (*on_update)(Combat_State_Context* const context);        // Called every frame
    void (*on_end)(Combat_State_Context* const context);           // Called when finishing an action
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

// Runs and keeps track of a state machine
typedef struct Combat_State_Machine_Processor
{
    Combat_State_Registery registery;
    Combat_State_ID current_state;
    Combat_State_Context* context;
} Combat_State_Machine_Processor;

void state_machine_update_state_machine(Combat_State_Machine_Processor* const self);


void test_register_a_combat_state(void);

void test_running_a_state_update_on_a_state_machine_processor(void);
void test_transitioning_the_state_machine_from_1_state_to_another(void);


#endif // CPPFG_STATE_MACHINE_H
