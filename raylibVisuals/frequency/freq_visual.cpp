#include "freq_visual.h"
#include <array>
#include <cmath>
#include <complex>
#include <vector>
#include <numbers>
#include <iostream>
#include "raylib.h"

static float pi = std::numbers::pi_v<float>;
static constexpr int sampleCount = 256;
static float displayScale = 30.f;

struct Complex
{
    float re;
    float im;
};

struct Signal
{
    float amplitude;
    float frequency;
    std::vector<Complex> samples = std::vector<Complex>(sampleCount);
};

struct SignalGenerator
{
    std::array<Signal, 4> Signals;
    std::vector<Complex> signal = std::vector<Complex>(sampleCount);
    float t = 0.f;
    float speed = 0.3f;
};

Complex complexAdd(const Complex &a, const Complex &b)
{
    return {a.re + b.re, a.im + b.im};
}

Complex complexSubtract(const Complex &a, const Complex &b)
{
    return {a.re - b.re, a.im - b.im};
}

Complex complexMultiply(const Complex &a, const Complex &b)
{
    return {a.re * b.re - a.im * b.im,
            a.re * b.im + a.im * b.re};
}

std::vector<Complex> FFT(const std::vector<Complex> &samples)
{

    std::size_t N = samples.size();

    if (std::fmod(std::log2(static_cast<float>(N)), 1.0) != 0)
    {
        throw std::invalid_argument("Array length is not a power of 2");
    }

    if (N <= 1)
    {
        return samples;
    }

    std::size_t M = N / 2;
    std::vector<Complex> even(M);
    std::vector<Complex> odd(M);

    for (std::size_t n = 0; n < M; ++n)
    {
        even[n] = samples[2 * n + 0];
        odd[n] = samples[2 * n + 1];
    }

    even = FFT(even);
    odd = FFT(odd);

    std::vector<Complex> output(N);

    for (std::size_t k = 0; k < M; ++k)
    {
        Complex twiddleFactor{
            std::cos(2.f * pi * static_cast<float>(k) / static_cast<float>(N)),
            -std::sin(2.f * pi * static_cast<float>(k) / static_cast<float>(N))};

        Complex twiddledOdd = complexMultiply(twiddleFactor, odd[k]);

        output[k] = complexAdd(even[k], twiddledOdd);
        output[k + M] = complexSubtract(even[k], twiddledOdd);
    }

    return output;
}

void updateSignals(SignalGenerator &generator, std::vector<Complex> &fft, float dt)
{

    float windowDuration = 1.f;
    generator.t += dt * generator.speed;

    for (Signal &signal : generator.Signals)
    {
        for (size_t i = 0; i < signal.samples.size(); ++i)
        {

            float x = static_cast<float>(i) / (signal.samples.size() - 1);
            float sampleTime = generator.t + x * windowDuration;
            signal.samples[i].re = signal.amplitude * sinf(2.f * pi * signal.frequency * sampleTime);
        }
    }

    for (size_t i = 0; i < generator.signal.size(); ++i)
    {
        generator.signal[i].re = 0.f;
        for (size_t j = 0; j < generator.Signals.size(); ++j)
        {
            generator.signal[i].re += generator.Signals[j].samples[i].re;
        }
    }

    fft = FFT(generator.signal);
}

void drawSignals(SignalGenerator &generator, std::vector<Complex> &fft, int screenWidth, int screenHeight)
{
    const Color blue = GetColor(0x304568FF);
    const Color mutedOrange = GetColor(0xA72906FF);

    Rectangle rect = {
        screenWidth * (1.0f / 8.0f),
        screenHeight * (1.0f / 16.0f),
        screenWidth * (3.0f / 4.0f),
        screenHeight * (7.0f / 8.0f)};

    float centerY = rect.y + rect.height / 2.0f;
    float padding = 20.f;

    // Draw Signal
    float signalX = rect.x;
    float signalWidth = rect.width / 2.f - (2.f * padding);

    float dx = signalWidth / (generator.signal.size() - 1);

    for (size_t i = 0; i < generator.signal.size() - 1; i++)
    {
        Vector2 start = {
            signalX + i * dx,
            centerY - displayScale * generator.signal[i].re};

        Vector2 end = {
            signalX + (i + 1) * dx,
            centerY - displayScale * generator.signal[i + 1].re};

        DrawLineEx(start, end, 2.f, blue);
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

    return generator;
}

void renderFrequency(int screenWidth, int screenHeight, float dt)
{
    static SignalGenerator generator = initializeSignals();
    std::vector<Complex> fftResult = std::vector<Complex>(sampleCount);

    updateSignals(generator, fftResult, dt);

    drawSignals(generator, fftResult, screenWidth, screenHeight);
}