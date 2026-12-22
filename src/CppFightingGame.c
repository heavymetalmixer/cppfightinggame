#include <stdio.h>
#include <stdint.h>
#include <stdbool.h>
#include "hdsa.h"
#include "raylib.h"
#include "game_simulation.h"
#include "action_states/standing_state.h"

typedef struct Action_State_Funcs
{
    void (*on_start)(void);
    void (*on_update)(void);
    void (*on_end)(void);
} Action_State_Funcs;

void test_on_start(void)
{
    printf("Calling test_on_start()\n");
}

int main(void)
{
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

    Action_State_Funcs test_funcs = { .on_start = &test_on_start };
    test_funcs.on_start();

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
