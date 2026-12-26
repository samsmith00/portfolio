#include "nn_and_compare.h"
#include "raylib.h"
#include <array>
#include <cmath>
#include <numbers>
#include <random>
#include <vector>

static float pi = std::numbers::pi_v<float>;
static constexpr int sampleCount = 256;
static float displayScale = 30.f;

struct Signal
{
    float amplitude;
    float frequency;
    std::vector<float> samples = std::vector<float>(sampleCount);
};

struct SignalGenerator
{
    std::array<Signal, 4> Signals;
    std::array<float, sampleCount> signal{};
    float t = 0.f;
    float speed = 0.3f;
    std::array<float, sampleCount> pred{};
    std::array<float, sampleCount> noise{};
};

void updateSignals(SignalGenerator &generator, float dt)
{

    float windowDuration = 1.f;
    generator.t += dt * generator.speed;

    for (Signal &signal : generator.Signals)
    {
        for (size_t i = 0; i < signal.samples.size(); ++i)
        {

            float x = static_cast<float>(i) / (signal.samples.size() - 1);
            float sampleTime = generator.t + x * windowDuration;
            signal.samples[i] = signal.amplitude * sinf(2.f * pi * signal.frequency * sampleTime);
        }
    }

    for (size_t i = 0; i < generator.signal.size(); ++i)
    {
        generator.signal[i] = 0.f;
        for (size_t j = 0; j < generator.Signals.size(); ++j)
        {
            generator.signal[i] += generator.Signals[j].samples[i];
        }
    }

    for (size_t i = 0; i < generator.pred.size(); ++i)
    {
        generator.pred[i] = generator.signal[i] + generator.noise[i];
    }
}

void drawSignals(SignalGenerator &generator, int screenWidth, int screenHeight)
{
    const Color blue = GetColor(0x304568FF);
    const Color mutedOrange = GetColor(0xA72906FF);

    Rectangle rect = {
        screenWidth * (1.0f / 8.0f),
        screenHeight * (1.0f / 16.0f),
        screenWidth * (3.0f / 4.0f),
        screenHeight * (7.0f / 8.0f)};

    float centerY = rect.y + rect.height / 2.0f;

    // DrawRectangleLinesEx(rect, 3.0f, blue);

    // Draw Signal
    float signalX = rect.x;
    float signalWidth = rect.width;

    float dx = signalWidth / (generator.signal.size() - 1);

    for (size_t i = 0; i < generator.signal.size() - 1; i++)
    {
        Vector2 start = {
            signalX + i * dx,
            centerY - displayScale * generator.signal[i]};

        Vector2 end = {
            signalX + (i + 1) * dx,
            centerY - displayScale * generator.signal[i + 1]};

        DrawLineEx(start, end, 2.f, blue);
    }

    Vector2 previous{};
    for (size_t i = 0; i < generator.pred.size(); i += 8)
    {
        Vector2 point = {
            signalX + i * dx,
            centerY - displayScale * generator.pred[i]};
        if (i > 0)
            DrawLineEx(previous, point, 1.f, mutedOrange);
        previous = point;
        DrawCircleV(point, 1.5f, mutedOrange);
    }
};

static SignalGenerator initializeSignals()
{
    SignalGenerator generator = {
        .Signals = {{
            // Amplitude, frequency (Hz)
            {1.f, 2.f},
            {2.f, 1.f},
            {1.f, 0.3f},
            {1.f, 4.f},
        }}};

    std::mt19937 gen(std::random_device{}());
    std::normal_distribution<float> dist(0.f, 0.25f);
    for (float &offset : generator.noise)
        offset = dist(gen);

    return generator;
}

void renderSignals(int screenWidth, int screenHeight, float dt)
{
    static SignalGenerator generator = initializeSignals();
    updateSignals(generator, dt);

    drawSignals(generator, screenWidth, screenHeight);
}
