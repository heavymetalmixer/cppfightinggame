#include <stdio.h>
#include <stdint.h>
#include <stdbool.h>
#include "hdsa.h"
#include "raylib.h"
#include "game_simulation.h"
#include "action_states/state_machine.h"
#include "action_states/common_states.h"


int main(void)
{
    test_register_a_combat_state();
    // test_running_a_state_update_on_a_state_machine_processor();
    test_transitioning_the_state_machine_from_1_state_to_another();

    hdsa_Error error_struct;
    error_struct.code = HDSA_ERROR_SUCCESS;

    hdsa_Allocator_Virtual vir;
    hdsa_allocator_virtual_init_static(&vir, 1, 1, &error_struct);

    const int32_t screen_width = 800;
    const int32_t screen_height = 450;
    InitWindow(screen_width, screen_height, "raylib [core] example - basic window");
    SetTargetFPS(60);

    //Our game state
    Game_State game_state = { 0 };

    // Initialize our game object
    game_state.entity_count = DEFAULT_ENTITY_COUNT;
    game_state.physics_components[0].position = (Int_Vector2D) { .x = 400, .y = 200 };

    while (!WindowShouldClose())
    {
        bool pressing_right = false;
        bool pressing_left = false;
        bool pressing_up = false;
        bool pressing_down = false;

        // Movement for when the circle appears
        if (IsWindowFocused() && IsGamepadAvailable(0))
        {
            if (IsGamepadButtonDown(0, GAMEPAD_BUTTON_LEFT_FACE_RIGHT))
            {
                pressing_right = true;
            }

            if (IsGamepadButtonDown(0, GAMEPAD_BUTTON_LEFT_FACE_LEFT))
            {
                pressing_left = true;
            }

            if (IsGamepadButtonDown(0, GAMEPAD_BUTTON_LEFT_FACE_UP))
            {
                pressing_up = true;
            }

            if (IsGamepadButtonDown(0, GAMEPAD_BUTTON_LEFT_FACE_DOWN))
            {
                pressing_down = true;
            }
        }

        // Game simulation
        {
            // Update position of game object based on the player's input
            {
                Physics_Component* const entity = &game_state.physics_components[0];

                if (pressing_right)
                {
                    entity->velocity.x = 1;
                }
                else if (pressing_left)
                {
                    entity->velocity.x = -1;
                }
                else if (pressing_up)
                {
                    entity->velocity.y = -1;
                }
                else if (pressing_down)
                {
                    entity->velocity.y = 1;
                }
                else
                {
                    entity->velocity.x = 0;
                    entity->velocity.y = 0;
                }
            }

            game_simulation_update_game(&game_state);
        }

        // Window drawing
        BeginDrawing();
        ClearBackground(RAYWHITE);

        // Reflect the position of the game object on the screen
        DrawCircle(game_state.physics_components[0].position.x, game_state.physics_components[0].position.y, 50, MAROON);
        EndDrawing();
    }

    CloseWindow();

    return 0;
}
