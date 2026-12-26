#include <cmath>
#include <vector>
#include <numbers>
#include <iostream>
#include "raylib.h"

static float pi = std::numbers::pi_v<float>;

static const float duration = 3.f;
static float startAngle = (4.f * pi) / 6.f;
static float endAngle = startAngle + ((2 * pi) - (pi / 3.f));

static float gainFactor = 1.f;
static float maxGain = 8.f;
static float volumeFactor = 1.f;
static float minVolume = 1.f;
static float maxVolume = 2.5f;

static float volumeAngle = startAngle;
static float gainAngle = startAngle;
static float elapsed = 0.0f;

struct Signal
{
    float amplitude;
    float frequency;
    float t;
    float speed;
    std::vector<float> samples;
};

static void updateAmp(Signal *signal, float dt)
{
    // update dials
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

    // Update Signal
    signal->t += dt * signal->speed;

    float windowDuration = 1.0f;

    for (size_t i = 0; i < signal->samples.size(); i++)
    {
        float x = static_cast<float>(i) / (signal->samples.size() - 1);

        float sampleTime = signal->t + x * windowDuration;
        float x_n = sinf(2.f * pi * signal->frequency * sampleTime);
        float y = signal->amplitude * std::tanh(gainFactor * x_n);

        // signal->samples[i] = signal->amplitude * sinf(2.f * pi * signal->frequency * sampleTime);
        signal->samples[i] = volumeFactor * y;
    }

    // Update Gain
    gainFactor = 1.f + ((maxGain - 1.f) / (endAngle - startAngle)) * (gainAngle - startAngle);

    // Update Volume
    volumeFactor = minVolume + ((maxVolume - minVolume) / (endAngle - startAngle)) * (volumeAngle - startAngle);
}

static void drawAmp(int screenWidth, int screenHeight, Signal *signal)
{
    const Color blue = GetColor(0x304568FF);

    Rectangle rect = {
        screenWidth * (1.0f / 8.0f),
        screenHeight * (1.0f / 16.0f),
        screenWidth * (3.0f / 4.0f),
        screenHeight * (7.0f / 8.0f)};

    DrawRectangleLinesEx(rect, 3.0f, blue);

    Vector2 topDivide = {rect.x + rect.width / 2, rect.y};
    Vector2 bottomDivide = {rect.x + rect.width / 2, rect.y + rect.height};

    DrawLineEx(topDivide, bottomDivide, 3.0, blue);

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

    Vector2 volumeEnd = {
        volumeCenter.x + cosf(volumeAngle) * radius,
        volumeCenter.y + sinf(volumeAngle) * radius};

    Vector2 gainEnd = {
        gainCenter.x + cosf(gainAngle) * radius,
        gainCenter.y + sinf(gainAngle) * radius};

    // Draw knob indicators
    DrawLineEx(volumeCenter, volumeEnd, 2.0f, blue);
    DrawLineEx(gainCenter, gainEnd, 2.0f, blue);

    // Draw knob labels
    DrawText("Volume", 130, 140, 24, blue);
    DrawText("Gain", 260, 140, 24, blue);

    // Draw Signal
    float signalX = rect.x + rect.width / 2.f + padding;
    float signalWidth = rect.width / 2.f - 2.f * padding;

    float dx = signalWidth / (signal->samples.size() - 1);

    for (size_t i = 0; i < signal->samples.size() - 1; i++)
    {
        Vector2 start = {
            signalX + i * dx,
            centerY - signal->samples[i]};

        Vector2 end = {
            signalX + (i + 1) * dx,
            centerY - signal->samples[i + 1]};

        DrawLineEx(start, end, 2.f, blue);
    }
}

void renderAmp(int screenWidth, int screenHeight, float dt)
{
    static Signal signal = {
        40.f,
        4.f,
        0.f,
        0.25,
        std::vector<float>(256)};
    updateAmp(&signal, dt);
    drawAmp(screenWidth, screenHeight, &signal);
}