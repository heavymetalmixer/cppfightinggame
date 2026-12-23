#include "game_simulation.h"


// Handles moving all entities which have a physics component
static void game_state_physics_system(Game_State* const game_state)
{
    int32_t entity_index = 0;

    while (entity_index < game_state->entity_count)
    {
        Physics_Component* const component = &game_state->physics_components[entity_index];

        // Move position based on the current velocity
        component->position = math_int_vector2d_add(&component->position, &component->velocity);
        component->velocity = math_int_vector2d_add(&component->velocity, &component->acceleration);

        entity_index += 1;
    }
}

void game_simulation_update_game(Game_State* const game_state)
{
    game_state_physics_system(game_state);
    game_state->frame_count += 1;
}
