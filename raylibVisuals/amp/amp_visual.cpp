#include <cmath>
#include <array>
#include <numbers>
#include "raylib.h"

static constexpr float pi = std::numbers::pi_v<float>;

static constexpr float startAngle = (4.f * pi) / 6.f;
static constexpr float endAngle = startAngle + ((2 * pi) - (pi / 3.f));

static float volumeAngle = startAngle;
static float gainAngle = startAngle;
static float elapsed = 0.0f;

static void updateAmp(float dt)
{
    const float duration = 3.f;

    elapsed = std::fmod(elapsed + dt, 3.f * duration);

    int stage = static_cast<int>(elapsed / duration);
    float progress = std::fmod(elapsed, duration) / duration;

    float movement;
    if (progress < 0.5f)
    {
        movement = progress * 2.0f;
    }
    else
    {
        movement = (1.0f - progress) * 2.0f;
    }

    float angle = startAngle + movement * (endAngle - startAngle);

    volumeAngle = (stage == 0 || stage == 2) ? angle : startAngle;
    gainAngle = (stage == 1 || stage == 2) ? angle : startAngle;
}

static void drawAmp(int screenWidth, int screenHeight)
{
    const Color blue = GetColor(0x304568FF);

    // Amplifier enclosure
    Rectangle rect = {
        screenWidth * (1.0f / 8.0f),
        screenHeight * (1.0f / 16.0f),
        screenWidth * (3.0f / 4.0f),
        screenHeight * (7.0f / 8.0f)};

    DrawRectangleLinesEx(rect, 3.0f, blue);

    // Knob dimensions and positions
    float radius = 48.0f;
    float padding = 24.0f;
    float gap = 16.0f;

    float leftX = rect.x + padding + radius;
    float centerY = rect.y + rect.height / 2.0f;

    Vector2 volumeCenter = {leftX, centerY};
    Vector2 gainCenter = {leftX + 2 * radius + gap, centerY};

    // Draw knob outlines
    DrawRing(volumeCenter, radius - 3, radius, 0, 360, 64, blue);
    DrawRing(gainCenter, radius - 3, radius, 0, 360, 64, blue);

    // Calculate knob indicator endpoints
    Vector2 volumeEnd = {
        volumeCenter.x + cosf(volumeAngle) * radius,
        volumeCenter.y + sinf(volumeAngle) * radius};

    Vector2 gainEnd = {
        gainCenter.x + cosf(gainAngle) * radius,
        gainCenter.y + sinf(gainAngle) * radius};

    // Draw knob indicators
    DrawLineEx(volumeCenter, volumeEnd, 2.0f, blue);
    DrawLineEx(gainCenter, gainEnd, 2.0f, blue);
}

void renderAmp(int screenWidth, int screenHeight, float dt)
{
    updateAmp(dt);
    drawAmp(screenWidth, screenHeight);
}