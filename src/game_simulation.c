#include "game_simulation.h"


void game_simulation_initialize_game_data(Game_Data* const game_data, hdsa_Allocator_Virtual* const allocator, hdsa_Error* const error_out)
{
    if (!hdsa_dynamic_array_init(&game_data->hitbox_group.hitboxes, allocator, 10, (ptrdiff_t)sizeof(Hitbox), (ptrdiff_t)_Alignof(Hitbox), error_out))
    {
        puts(error_out->description);
        exit(1);
    }

    hdsa_Dynamic_Array_Result result;
    result.error = error_out;

    hdsa_dynamic_array_push(&game_data->hitbox_group.hitboxes, (void*)&((Hitbox){ .top = 200, .left = 300, .bottom = 0, .right = 600 }), &result);
}

// void testing_setting_up_game_data(void)
// {
//     Game_Data game_data = { 0 };

//     hdsa_Error error_struct;
//     error_struct.code = HDSA_ERROR_SUCCESS;

//     hdsa_Allocator_Result alloc_result;
//     alloc_result.error = &error_struct;

//     hdsa_Dynamic_Array_Result dyn_result;
//     dyn_result.error = &error_struct;

//     hdsa_allocator_virtual_init_static(&game_data.allocator, 1, 1, &alloc_result);

//     if (!hdsa_dynamic_array_init(&game_data.hitbox_group.hitboxes, &game_data.allocator, 1, (ptrdiff_t)sizeof(Hitbox), (ptrdiff_t)_Alignof(Hitbox), &error_struct))
//     {
//         puts(error_struct.description);
//         exit(1);
//     }

//     hdsa_dynamic_array_push(&game_data.hitbox_group.hitboxes, (void*)&((Hitbox){ .top = 200, .left = -300, .bottom = 0, .right = 300 }), &dyn_result);

//     Hitbox temp_hitbox = *(Hitbox*)(dyn_result.data);
//     HDSA_BASIC_ASSERT((temp_hitbox.right == 300), "temp_hitbox's right isn't 300");
// }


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

static bool game_simulation_do_hitboxes_overlap(const Hitbox* const a, const Hitbox* const b)
{
    const bool is_not_overlapping =
    (
        (a->left > b->right) ||
        (b->left > a->right) ||
        (a->bottom > b->top) ||
        (b->bottom > a->top)
    );

    return !is_not_overlapping;
}

void testing_hitbox_overlapping(void)
{
    const Hitbox a = { .left = -100, .top = 200, .right = 300, .bottom = 0 };
    const Hitbox b = { .left = 150, .top = 200, .right = 600, .bottom = 0 };

    if (game_simulation_do_hitboxes_overlap(&a, &b))
    {
        printf("The hitboxes overlap!\n");
    }
    else
    {
        printf("The hitboxes DO NOT overlap.\n");
    }
}

// Create a new hitbox translated by the offset provided
static Hitbox game_simulation_translate_hitbox(const Hitbox* const hitbox, const Int_Vector2D* const offset)
{
    return (Hitbox)
    {
        .left =     (hitbox->left + offset->x),
        .top =      (hitbox->top + offset->y),
        .right =    (hitbox->right + offset->x),
        .bottom =   (hitbox->bottom + offset->y)
    };
}

static void game_simulation_collision_system(Game_State* const game_state)
{
    // Hitbox translated_box_a = game_simulation_translate_hitbox(&hitbox_a, &entity_a->position);
    // Hitbox translated_box_b = game_simulation_translate_hitbox(&hitbox_b, &entity_b->position);
    // bool hitboxes_overlap = game_simulation_do_hitboxes_overlap(&translated_box_a, &translated_box_b);
    // Assign hit flags


    /*
    We have 2 characters: entity_a and entity_b. Check if entity_a's attack hitboxes
    overlap with entity_b's vulnerable boxes.

    for (all attacks in entity_a as hitbox_a)
    {
        for (all vulnerable boxes in entity_b as hitbox_b)
        {
            bool is_overlapping(Hitbox* a, Hitbox* b)
            {
                // [   B   ]      [   A   ]
                if (a->left > b->right) { return false; }

                // [   A   ]      [   B   ]
                if (b->left > a->right) { return false; }

                if (a->bottom > b->top) { return false; }
                if (b->bottom > a->top) { return false; }

                return true;
            }

            if (is_overlapping(hitbox_a, hitbox_b))
            {
                entity_a->did_hit_opponent = true;
                entity_a->the_hit_opponent = entity_b;
                entity_b->was_hit_by_opponent = true;
                entity_b->hit_by = entity_a;
            }
        }
    }
    */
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
    // Game data initialization
    hdsa_Error error_struct;
    error_struct.code = HDSA_ERROR_SUCCESS;
    game_simulation_initialize_game_data(&self->game_data, self->allocator, &error_struct);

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
