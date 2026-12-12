#include "RaceGame.h"
#include "Assets.h"
#include "Utils.h"
#include <algorithm>
#include <cmath>

RaceGame::RaceGame(int n) : MiniGame(n)
{
    center = {
        GetScreenWidth() / 2.f,
        GetScreenHeight() / 2.f + 25
    };

    radius = std::min(GetScreenWidth() * 0.33f,
        GetScreenHeight() * 0.29f);

    width = radius * 0.46f;
    scale = width / 100;

    for (int i = 0; i < n; i++)
    {
        cars.emplace_back(
            center,
            radius,
            -width / 2 + width * (i + 0.5f) / n,
            keys[i],
            colors[i],
            scale
        );
    }
}

void RaceGame::Update(float dt)
{
    if (finished)
        return;

    elapsed += dt;

    bool brake = std::fmod(elapsed, 6.f) > 4.f;

    for (int i = 0; i < count; i++)
    {
        float factor = brake && IsKeyDown(keys[i])
            ? 0.25f : 1.f;

        cars[i].Update(dt * factor);
    }

    int best = 0;

    for (int i = 1; i < count; i++)
    {
        if (cars[i].IsAheadOf(cars[best]))
        {
            best = i;
        }
    }

    if (cars[best].HasFinished())
    {
        finished = true;
        winner = best;
    }
}

void RaceGame::Draw() const
{
    background({ 48, 126, 82, 255 });

    DrawCircleV(center, radius + width / 2 + 10, ORANGE);

    DrawCircleV(center, radius + width / 2, DARKGRAY);

    DrawCircleV(center, radius - width / 2, RAYWHITE);

    DrawCircleV(center, radius - width / 2 - 5,
        { 48, 126, 82, 255 });

    for (int i = 1; i < count; i++)
    {
        DrawCircleLines(
            (int)center.x,
            (int)center.y,
            radius - width / 2 + width * i / count,
            GRAY
        );
    }

    DrawLineEx(
        { center.x, center.y - radius - width / 2 },
        { center.x, center.y - radius + width / 2 },
        5,
        RAYWHITE
    );

    for (const auto& c : cars)
    {
        c.Draw();
    }

    bool brake = std::fmod(elapsed, 6.f) > 4.f;

    centered(
        brake ? "RELEASE! Speed limit" : "HOLD TO ACCELERATE",
        20, 28, brake ? ORANGE : RAYWHITE
    );

    centered("RACE - 3 laps",
        (int)center.y - 20, 25, RAYWHITE);

    for (int i = 0; i < count; i++)
    {
        cars[i].DrawProgress(i + 1, 20, 65 + i * 28);
    }
}