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
        ClearBackground(GetColor(0x526077FF));

        const Color blue = GetColor(0x8B95A5FF);
        renderAmp(screenWidth, screenHeight, dt);

        DrawText("Volume", 130, 140, 24, blue);
        DrawText("Gain", 260, 140, 24, blue);
        EndDrawing();
    }

    CloseWindow();
    return 0;
}
