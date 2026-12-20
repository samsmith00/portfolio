#include "raylib.h"
#include "amp_visual.h"

int main()
{
    const int screenWidth = 800;
    const int screenHeight = 450;

    InitWindow(screenWidth, screenHeight, "DSP");
    SetTargetFPS(60);

    while (!WindowShouldClose())
    {
        float dt = GetFrameTime();

        BeginDrawing();
        ClearBackground(RAYWHITE);

        // DrawText("Changing the text", 190, 200, 24, DARKBLUE);
        renderAmp(screenWidth, screenHeight, dt);
        EndDrawing();
    }

    CloseWindow();
    return 0;
}
