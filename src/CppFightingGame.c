#include <stdio.h>
#include <stdint.h>
#include <stdbool.h>

#include "hdsa.h"
#include "raylib.h"
#include "utils/math.h"
#include "character_data.h"
#include "game_simulation.h"
#include "action_states/state_machine.h"
#include "action_states/common_states.h"


int main(void)
{
    // test_register_a_combat_state();
    // test_running_a_state_update_on_a_state_machine_processor();
    // test_transitioning_the_state_machine_from_1_state_to_another();
    testing_resizable_array();
    // testing_setting_up_game_data();
    testing_hitbox_overlapping();

    const int32_t screen_width = 800;
    const int32_t screen_height = 450;
    InitWindow(screen_width, screen_height, "raylib [core] example - basic window");
    SetTargetFPS(60);

    //Our game state
    hdsa_Error error_struct;
    error_struct.code = HDSA_ERROR_SUCCESS;

    hdsa_Allocator_Result alloc_result;
    alloc_result.error = &error_struct;

    hdsa_Allocator_Virtual game_state_allocator;
    hdsa_allocator_virtual_init_static(&game_state_allocator, 1, 1, &alloc_result);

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

    CloseWindow();

    return 0;
}
