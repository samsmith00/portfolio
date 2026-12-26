#include "raylib.h"
#include "freq_visual.h"

#ifdef __EMSCRIPTEN__
#include <emscripten/emscripten.h>
#endif

const int screenWidth = 800;
const int screenHeight = 450;
const auto color = GetColor(0x121212FF);
void UpdateDrawFrame()
{
    float dt = GetFrameTime();

    BeginDrawing();
    ClearBackground(color);

    renderFrequency(screenWidth, screenHeight, dt);

    EndDrawing();
}

int main()
{
    InitWindow(screenWidth, screenHeight, "Frequency Visual");

#ifdef __EMSCRIPTEN__

    emscripten_set_main_loop(UpdateDrawFrame, 0, 1);

#else

    SetTargetFPS(60);

    while (!WindowShouldClose())
    {
        UpdateDrawFrame();
    }

    CloseWindow();

#endif

    return 0;
}