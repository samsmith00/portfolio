#include "raylib.h"
#include "visuals.cpp"

int main()
{
  const int screenWidth = 800;
  const int screenHeight = 450;

  InitWindow(screenWidth, screenHeight, "DSP");
  SetTargetFPS(60);

  while (!WindowShouldClose())
  {
    BeginDrawing();
    ClearBackground(RAYWHITE);

    // DrawText("Changing the text", 190, 200, 24, DARKBLUE);
    DrawVisuals();

    EndDrawing();
  }

  CloseWindow();
  return 0;
}
