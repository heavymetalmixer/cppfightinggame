#include "../libs/hdsa/src/c/hdsa.h"
#include "raylib.h"

int main(void)
{
    hdsa_Error error_struct;
    error_struct.code = HDSA_ERROR_SUCCESS;

    hdsa_Allocator_Virtual vir;
    hdsa_allocator_virtual_init_static(&vir, 1, 1, &error_struct);

    printf("It works now.\n\n");

    InitWindow(800, 450, "raylib [core] example - basic window");

    while (!WindowShouldClose())
    {
        BeginDrawing();
            ClearBackground(RAYWHITE);
            DrawText("Congrats! You created your first window!", 190, 200, 20, LIGHTGRAY);
        EndDrawing();
    }

    CloseWindow();

    return 0;
}
