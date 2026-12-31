#include "game.h"


void cppfg_game_loop(void)
{
    /**
     * These 2 constants are the amounts of bytes for reserved and committed
     * persistent memory for the game to use on characters, sprites, hitboxes,
     * etc, that will be rounded up to hdsa_virtual_granularity_size() and
     * hdsa_virtual_page_size() respectively.
     */
    #define PERSISTENT_DATA_RESERVED_MEMORY 1ll
    #define PERSISTENT_DATA_COMMITTED_MEMORY 1ll

    //Our game state
    hdsa_Error error_struct;
    error_struct.code = HDSA_ERROR_SUCCESS;

    hdsa_Allocator_Result alloc_result;
    alloc_result.error = &error_struct;

    hdsa_Allocator_Virtual game_state_allocator;
    hdsa_allocator_virtual_init_static(&game_state_allocator, PERSISTENT_DATA_RESERVED_MEMORY, PERSISTENT_DATA_COMMITTED_MEMORY, &alloc_result);

    Game_State game_state = { .allocator = &game_state_allocator, .game_data.hitbox_group.duration = 1 };
    game_simulation_game_state_init(&game_state);

    // Initialize our game object
    game_state.entity_count = DEFAULT_ENTITY_COUNT;
    game_state.physics_components[0].position = (Int_Vector2D) { .x = 400 * 1000, .y = 200 * 1000 };

    while (!WindowShouldClose())
    {
        // Reset input to not held down before polling
        input_reset(&game_state.input_components[0].input_command);

        // Movement for when the circle appears
        if (IsWindowFocused() && IsGamepadAvailable(0))
        {
            if (IsGamepadButtonDown(0, GAMEPAD_BUTTON_LEFT_FACE_UP))
            {
                game_state.input_components[0].input_command.up = true;
            }

            if (IsGamepadButtonDown(0, GAMEPAD_BUTTON_LEFT_FACE_DOWN))
            {
                game_state.input_components[0].input_command.down = true;
            }

            if (IsGamepadButtonDown(0, GAMEPAD_BUTTON_LEFT_FACE_LEFT))
            {
                game_state.input_components[0].input_command.left = true;
            }

            if (IsGamepadButtonDown(0, GAMEPAD_BUTTON_LEFT_FACE_RIGHT))
            {
                game_state.input_components[0].input_command.right = true;
            }
        }

        // Game simulation
        {
            game_simulation_update_game(&game_state);
        }

        // Window drawing
        BeginDrawing();
        ClearBackground(RAYWHITE);

        int32_t screen_x = math_world_to_screen(game_state.physics_components[0].position.x);
        int32_t screen_y = math_world_to_screen(game_state.physics_components[0].position.y);

        Hitbox hitbox = *(Hitbox*)hdsa_dynamic_array_object_at(&game_state.game_data.hitbox_group.hitboxes, 0);
        DrawRectangleLines(hitbox.left, hitbox.top, hitbox.right - hitbox.left, hitbox.top - hitbox.bottom, RED);

        // Reflect the position of the game object on the screen
        DrawCircle(screen_x, screen_y, 50, MAROON);
        EndDrawing();
    }



    // Free all memory used by the allocator at once
    hdsa_allocator_virtual_give_back_memory(&game_state_allocator);
}
