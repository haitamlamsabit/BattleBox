#include "KnifeBattle.h"
#include "Utils.h"
#include "Assets.h"
#include "Effects.h"
#include <cmath>
#include <algorithm>

KnifeBattle::KnifeBattle(int n) : MiniGame(n)
{
}

void KnifeBattle::Update(float dt)
{
    if (finished)
        return;

    speed += (targetSpeed - speed) * std::min(1.f, dt * 4);

    angle = std::remainder(angle + speed * dt, PI2);

    change -= dt;

    if (change <= 0)
    {
        targetSpeed = GetRandomValue(10, 30) / 10.f *
            (GetRandomValue(0, 1) ? 1 : -1);

        change = GetRandomValue(150, 350) / 100.f;
    }

    for (int i = 0; i < count; i++)
    {
        if (alive[i])
        {
            if (flight[i] < 0)
            {
                if (IsKeyPressed(keys[i]))
                {
                    flight[i] = 0;
                    tone(0);
                }
            }
            else
            {
                flight[i] += dt;

                if (flight[i] >= .14f)
                {
                    flight[i] = -1;

                    float a = PI2 * i / count - angle;
                    bool hit = false;

                    const float scale =
                        GetScreenHeight() * .22f / 140.f;

                    const float guardWidth =
                        24.f * scale * 87.f / 256.f;

                    const float guardRadius =
                        (155.f + 44.f * (165.f - 128.f)
                            / 256.f) * scale;

                    const float minAngle =
                        2.f * std::atan2(
                            guardWidth * .5f,
                            guardRadius
                        );

                    for (const auto& b : blades)
                    {
                        if (std::fabs(
                            std::remainder(a - b.local, PI2)
                        ) < minAngle)
                        {
                            hit = true;
                            break;
                        }
                    }

                    Vector2 c = {
                        GetScreenWidth() / 2.f,
                        GetScreenHeight() / 2.f
                    };

                    burst(
                        add(c, mul(
                            direction(PI2 * i / count),
                            GetScreenHeight() * .22f
                        )),
                        hit ? RED : BEIGE,
                        18
                    );

                    if (hit)
                    {
                        alive[i] = false;
                        tone(1);
                    }
                    else
                    {
                        blades.push_back({ a, i });
                    }
                }
            }
        }
    }

    int n = 0;

    for (int i = 0; i < count; i++)
    {
        if (alive[i])
        {
            n++;
            winner = i;
        }
    }

    if (n <= 1)
    {
        finished = true;

        if (!n)
            winner = -1;
    }
}

void KnifeBattle::Draw() const
{
    background({ 32, 36, 61, 255 });

    centered(
        "KNIFE BATTLE - Avoid other blades",
        20, 28, GOLD
    );

    Vector2 c = {
        GetScreenWidth() / 2.f,
        GetScreenHeight() / 2.f
    };

    float r = GetScreenHeight() * .22f;
    float s = r / 140;

    sprite(
        wheelTex,
        c,
        r * 2.15f,
        r * 2.15f,
        angle * 180 / PI1
    );

    for (auto b : blades)
    {
        float a = b.local + angle;

        knife(
            add(c, mul(direction(a), r + 30 * s)),
            a + PI1,
            s,
            colors[b.owner]
        );
    }

    for (int i = 0; i < count; i++)
    {
        float a = PI2 * i / count;

        float d = flight[i] < 0
            ? 100
            : 100 - 70 * smooth(flight[i] / .14f);

        if (alive[i])
        {
            knife(
                add(c, mul(direction(a), r + d * s)),
                a + PI1,
                s,
                colors[i]
            );
        }

        labelAt(
            TextFormat(
                "P%d %s",
                i + 1,
                alive[i] ? "" : "OUT"
            ),
            add(c, mul(direction(a), r + 145 * s)),
            20,
            colors[i]
        );
    }
}