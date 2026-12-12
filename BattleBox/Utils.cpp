#include "Utils.h"
#include <cmath>
#include <algorithm>

double pausedTotal = 0;
double pauseStarted = 0;
bool clockPaused = false;

const int keys[4] = {
    KEY_A, KEY_F, KEY_J, KEY_L
};

const Color colors[4] = {
    RED, GREEN, SKYBLUE, GOLD
};

double gameTime()
{
    return (clockPaused ? pauseStarted : GetTime())
        - pausedTotal;
}

Vector2 add(Vector2 a, Vector2 b)
{
    return { a.x + b.x, a.y + b.y };
}

Vector2 sub(Vector2 a, Vector2 b)
{
    return { a.x - b.x, a.y - b.y };
}

Vector2 mul(Vector2 a, float k)
{
    return { a.x * k, a.y * k };
}

float length(Vector2 a)
{
    return std::sqrt(a.x * a.x + a.y * a.y);
}

Vector2 direction(float a)
{
    return { std::cos(a), std::sin(a) };
}

float smooth(float t)
{
    t = std::clamp(t, 0.f, 1.f);

    return t * t * (3 - 2 * t);
}

void centered(const char* s, int y, int size, Color c)
{
    DrawText(
        s,
        (GetScreenWidth() - MeasureText(s, size)) / 2,
        y,
        size,
        c
    );
}

void labelAt(const char* s, Vector2 p, int size, Color c)
{
    DrawText(
        s,
        (int)(p.x - MeasureText(s, size) / 2),
        (int)p.y,
        size,
        c
    );
}