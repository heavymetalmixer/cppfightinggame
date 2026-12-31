#include "raylib.h"
#include "game.h"


int main(void)
{
    // test_register_a_combat_state();
    // test_running_a_state_update_on_a_state_machine_processor();
    // test_transitioning_the_state_machine_from_1_state_to_another();
    testing_resizable_array();
    // testing_setting_up_game_data();
    // testing_hitbox_overlapping();

    const int32_t screen_width = 800;
    const int32_t screen_height = 450;

    InitWindow(screen_width, screen_height, "raylib [core] example - basic window");
    SetTargetFPS(60);

    cppfg_game_loop();

    CloseWindow();

    return 0;
}
