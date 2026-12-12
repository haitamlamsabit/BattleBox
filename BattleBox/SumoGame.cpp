#include "SumoGame.h"
#include "Assets.h"
#include "Utils.h"
#include <algorithm>
#include <cmath>

SumoGame::SumoGame(int n) : MiniGame(n)
{
    center = {
        GetScreenWidth() / 2.f,
        GetScreenHeight() / 2.f + 25
    };

    radius = std::min(GetScreenWidth() * 0.39f,
        GetScreenHeight() * 0.36f);

    float s = radius / 260;

    for (int i = 0; i < n; i++)
    {
        float a = PI2 * i / n;

        players.emplace_back(
            add(center, mul(direction(a), radius * 0.55f)),
            a + PI1,
            keys[i],
            colors[i],
            s
        );
    }
}

void SumoGame::Update(float dt)
{
    if (finished)
        return;

    shake = std::max(0.f, shake - dt);

    for (auto& p : players)
    {
        p.Update(dt);
    }

    for (int i = 0; i < count; i++)
    {
        for (int j = i + 1; j < count; j++)
        {
            cooldown[i][j] = std::max(
                0.f, cooldown[i][j] - dt
            );

            if (players[i].Collide(
                players[j], cooldown[i][j] <= 0))
            {
                cooldown[i][j] = 0.15f;
                shake = 0.08f;
            }
        }
    }

    int alive = 0;

    for (int i = 0; i < count; i++)
    {
        if (players[i].CheckArena(center, radius))
        {
            alive++;
            winner = i;
        }
    }

    if (alive <= 1)
    {
        finished = true;

        if (alive == 0)
            winner = -1;
    }
}

void SumoGame::Draw() const
{
    background({ 36, 112, 87, 255 });

    Camera2D cam{};
    cam.zoom = 1;

    float amplitude = 5.f * radius / 260.f
        * shake / 0.08f;

    cam.offset = {
        amplitude * std::sin(shake * 210.f),
        amplitude * std::cos(shake * 170.f)
    };

    BeginMode2D(cam);

    sprite(
        arenaTex,
        center,
        radius * 2.14f,
        radius * 2.14f
    );

    for (const auto& p : players)
    {
        p.Draw();
    }

    EndMode2D();

    centered("SUMO - Hold your key to turn",
        20, 26, RAYWHITE);
}