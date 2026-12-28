#ifndef CPPFG_GAME_SIMULATION_H
#define CPPFG_GAME_SIMULATION_H

#include <stdint.h>

#include "utils/math.h"
#include "input.h"
#include "character_data.h"
#include "component.h"
#include "action_states/state_machine.h"
#include "action_states/common_states.h"

// typedef struct Physics_Component
// {
//     Int_Vector2D position;
//     Int_Vector2D velocity;
//     Int_Vector2D acceleration;
// } Physics_Component;


typedef struct Input_Component
{
    Input_Command input_command;
} Input_Component;


typedef struct Game_Data
{
    Hitbox_Group hitbox_group;
} Game_Data;

void game_simulation_initialize_game_data(Game_Data* const game_data, hdsa_Allocator_Virtual* const allocator, hdsa_Error* const error_out);

void testing_setting_up_game_data(void);

void testing_hitbox_overlapping(void);


typedef struct State_Machine_Component
{
    Combat_State_Context context;
    Combat_State_Machine_Processor state_machine;
} State_Machine_Component;


#define DEFAULT_ENTITY_COUNT 1
#define PHYSICS_COMPONENT_AMOUNT 10

typedef struct Game_State
{
    int32_t frame_count;
    int32_t entity_count;
    Physics_Component physics_components[PHYSICS_COMPONENT_AMOUNT];
    State_Machine_Component state_machine_components[10];
    Input_Component input_components[2];
    hdsa_Allocator_Virtual* allocator;
    Game_Data game_data;
} Game_State;




extern const Combat_State_Callbacks standing_callbacks;
extern const Combat_State_Callbacks walking_forward_callbacks;



void game_simulation_game_state_init(Game_State* const self);

void game_simulation_update_game(Game_State* const game_state);

#endif // CPPFG_GAME_SIMULATION_H
