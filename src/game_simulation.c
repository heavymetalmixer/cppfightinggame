#include "game_simulation.h"


// Handles moving all entities which have a physics component
static void game_simulation_physics_system(Game_State* const game_state)
{
    ptrdiff_t entity_index = 0;

    while (entity_index < game_state->entity_count)
    {
        Physics_Component* const component = &game_state->physics_components[entity_index];

        // Move position based on the current velocity
        component->position = math_int_vector2d_add(&component->position, &component->velocity);
        component->velocity = math_int_vector2d_add(&component->velocity, &component->acceleration);

        entity_index += 1;
    }
}

static void game_simulation_action_system(Game_State* const game_state)
{
    ptrdiff_t entity_index = 0;

    while (entity_index < game_state->entity_count)
    {
        State_Machine_Component* const component = &game_state->state_machine_components[entity_index];
        state_machine_update_state_machine(&component->state_machine);
        entity_index += 1;
    }
}

static void game_simulation_input_command_system(Game_State* const game_state)
{
    game_state->state_machine_components[0].context.input_command = game_state->input_components[0].input_command;

}

/**
 * For now our only test state is a global constant. Gotta move this to
 * somewhere where character specific data is stored.
 */
const Combat_State_Callbacks standing_callbacks =
{
    .on_start = &common_state_standing_on_start,
    .on_update =&common_state_standing_on_update,
    .on_end = &common_state_standing_on_end
};

const Combat_State_Callbacks walking_forward_callbacks =
{
    .on_start = &common_state_walking_forward_on_start,
    .on_update =&common_state_walking_forward_on_update,
    .on_end = &common_state_walking_forward_on_end
};

void game_simulation_game_state_init(Game_State* const self)
{
    // /**
    //  * For now our only test state is a global constant. Gotta move this to
    //  * somewhere where character specific data is stored.
    //  */
    // static const Combat_State_Callbacks standing_callbacks =
    // {
    //     .on_start = &common_state_standing_on_start,
    //     .on_update =&common_state_standing_on_update,
    //     .on_end = &common_state_standing_on_end
    // };

    self->state_machine_components[0].context.physics_component = &self->physics_components[0];

    // Testing initializing with a single entity
    self->state_machine_components[0].state_machine.context = &self->state_machine_components[0].context;

    state_machine_register_common_state(&self->state_machine_components[0].state_machine.registery, COMBAT_STATE_ID_STANDING, &standing_callbacks);
    state_machine_register_common_state(&self->state_machine_components[0].state_machine.registery, COMBAT_STATE_ID_WALKING_FORWARD, &walking_forward_callbacks);
    // state_machine_update_state_machine(&self->state_machine_components[0].state_machine);
}

void game_simulation_update_game(Game_State* const game_state)
{
    game_simulation_input_command_system(game_state);
    game_simulation_action_system(game_state);
    game_simulation_physics_system(game_state);
    game_state->frame_count += 1;
}
