#ifndef CPPFG_GAME_SIMULATION_H
#define CPPFG_GAME_SIMULATION_H

#include "utils/math.h"

typedef struct Physics_Component
{
    Int_Vector2D position;
    Int_Vector2D velocity;
    Int_Vector2D acceleration;
} Physics_Component;

#define DEFAULT_ENTITY_COUNT 5
#define PHYSICS_COMPONENT_AMOUNT 10

typedef struct Game_State
{
    int32_t frame_count;
    int32_t entity_count;
    Physics_Component physics_components[PHYSICS_COMPONENT_AMOUNT];
} Game_State;

void game_simulation_update_game(Game_State* game_state);

#endif // CPPFG_GAME_SIMULATION_H
