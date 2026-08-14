#include <stdio.h>
#define ENTITY_SIZE 50
#include "include/bullshit.h"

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
    bsWindowInit(windowWidth, windowHeight, "Test", 60);

    bsEntityPoolInit();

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
    bsWindowEnd();

    return 0;
}