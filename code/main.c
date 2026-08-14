#include <stdio.h>
#include "include/raylib.h"

int main(void)
{
    /*
     * Config variables
     * (for testing)
     */
    const int windowWidth = 640 << 1;
    const int windowHeight = 480 << 1;

    /*
     * Window and game loop
     * (for testing)
     */
    InitWindow(windowWidth, windowHeight, "Test Programme");
    SetTargetFPS(60);

    while (!WindowShouldClose())
    {
        /* Behaviour code goes here ... */

        /* Draw code goes here */
        BeginDrawing();

        ClearBackground(BLACK);
        DrawText("Bullshit Engine Test text", 40, 40, 40, WHITE);

        EndDrawing();
    }

    /*
     * Clean up
     * (for testing)
     */
    CloseWindow();

    return 0;
}