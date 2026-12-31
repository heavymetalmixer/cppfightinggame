#include "collision_system.h"


static bool collision_system_do_hitboxes_overlap(const Hitbox* const a, const Hitbox* const b)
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
static Hitbox collision_system_translate_hitbox(const Hitbox* const hitbox, const Int_Vector2D* const offset)
{
    return (Hitbox)
    {
        .left =     (hitbox->left + offset->x),
        .top =      (hitbox->top + offset->y),
        .right =    (hitbox->right + offset->x),
        .bottom =   (hitbox->bottom + offset->y)
    };
}

static Hitbox_Group* collision_system_get_active_attack_hitboxes(Game_State* const game_state, ptrdiff_t entity)
{
    // game_state->game_data.character_properties[entity].
    return (Hitbox_Group*)0;
}

void collision_system(Game_State* const game_state)
{
    // ptrdiff_t entity = 0;

    // // Preprocesing setp. Generated hitboxes used to actually check collision.
    // while (entity < game_state->entity_count)
    // {
    //     // Get active attack hitboxes and offset them
    //     // get_active_attack_hitboxes(entity);
    //     // Loop through all active boxes and offset them
    //     Int_Vector2D entity_offset = game_state->physics_components[entity].position;
    //     collision_system_translate_hitbox()

    //     entity += 1;
    // }

    Hitbox_Group attack_boxes[10];
    Hitbox_Group vulnerable_boxes[10];

    ptrdiff_t attack_entity = 0;

    while (attack_entity < game_state->entity_count)
    {
        Hitbox_Group attack_box = attack_boxes[attack_entity];
        ptrdiff_t defending_entity = 0;

        while (defending_entity < game_state->entity_count)
        {
            // Don't check an attacker against itself
            if (attack_entity == defending_entity)
            {
                continue;
            }

            Hitbox_Group vulnerable_box = vulnerable_boxes[defending_entity];

            if (collision_system_do_hitboxes_overlap(&attack_box, &vulnerable_box))
            {
                // Generate hit event
            }

            defending_entity += 1;
        }

        attack_entity += 1;
    }
}
