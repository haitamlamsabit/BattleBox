#include "NitroStart.h"
#include "Utils.h"
#include "Assets.h"
#include "Effects.h"
#include <algorithm>

NitroStart::NitroStart(int n) : MiniGame(n)
{
}

void NitroStart::Update(float dt)
{
    if (finished)
        return;

    if (pause > 0)
    {
        pause -= dt;

        if (pause <= 0)
        {
            ready = false;
            signal = false;
            elapsed = 0;
            roundWinner = -1;

            for (int i = 0; i < count; i++)
                out[i] = false;
        }

        return;
    }

    if (!ready)
    {
        bool all = true;

        for (int i = 0; i < count; i++)
            all = all && IsKeyDown(keys[i]);

        if (all)
        {
            ready = true;
            armedAt = gameTime();
            delay = 5.0 + GetRandomValue(50, 250) / 100.0;
        }

        return;
    }

    elapsed = gameTime() - armedAt;

    bool wasSignal = signal;

    if (elapsed >= delay)
    {
        signal = true;

        if (!wasSignal)
            tone(0);
    }

    int hit = -1;
    int hits = 0;
    int alive = 0;

    for (int i = 0; i < count; i++)
    {
        if (!out[i] && !IsKeyDown(keys[i]))
        {
            if (wasSignal)
            {
                hit = i;
                hits++;
            }
            else
            {
                out[i] = true;
                tone(1);
            }
        }

        if (!out[i])
            alive++;
    }

    if (hits || !alive || elapsed > delay + 5)
    {
        roundWinner = hits == 1 ? hit : -1;

        pause = .85f;

        if (roundWinner >= 0)
            tone(2);

        if (roundWinner >= 0 &&
            ++scores[roundWinner] >= 5)
        {
            winner = roundWinner;
            finished = true;
        }
    }
}

void NitroStart::Draw() const
{
    background({ 32, 36, 61, 255 });

    float w = GetScreenWidth();
    float h = GetScreenHeight();

    centered("NITRO START", 20, 30, GOLD);

    int lights = ready && !signal
        ? std::min(5, 1 + (int)elapsed)
        : 0;

    float r = h * .016f;

    for (int i = 0; i < 5; i++)
    {
        float x = w / 2 + (i - 2) * r * 2.8f;
        float y = h * .10f;

        DrawRectangleRounded(
            {
                x - r * 1.2f,
                y - r * 1.2f,
                r * 2.4f,
                r * 9.3f
            },
            .2f, 8, BLACK
        );

        for (int j = 0; j < 4; j++)
        {
            Vector2 p = {
                x,
                y + j * r * 2.3f
            };

            Color lightColor = DARKGRAY;

            if (signal && j < 2)
                lightColor = GREEN;

            else if (!signal && j >= 2 && i < lights)
                lightColor = RED;

            DrawCircleV(p, r, lightColor);

            if (!signal && j >= 2 && i < lights)
            {
                DrawCircleV(
                    p,
                    r * .55f,
                    { 255, 100, 100, 255 }
                );
            }

            if (signal && j < 2)
            {
                DrawCircleV(
                    p,
                    r * .55f,
                    { 150, 255, 150, 255 }
                );
            }
        }
    }

    const char* message;

    if (pause > 0)
    {
        if (roundWinner < 0)
            message = "NO WINNER";
        else
            message = TextFormat(
                "PLAYER %d WINS ROUND",
                roundWinner + 1
            );
    }
    else if (!ready)
        message = "HOLD YOUR KEY";

    else if (signal)
        message = "GO! RELEASE!";

    else
        message = "WAIT FOR GREEN LIGHTS";

    centered(
        message,
        (int)(h * .25f),
        26,
        signal && pause <= 0 ? GREEN : RAYWHITE
    );

    for (int i = 0; i < count; i++)
    {
        float y = h * .35f + i * h * .48f / count;

        DrawRectangleRounded(
            {
                w * .12f,
                y,
                w * .76f,
                h * .43f / count
            },
            .2f, 8, DARKGRAY
        );

        float cy = y + h * .215f / count;

        DrawLineEx(
            { w * .34f, y },
            { w * .34f, y + h * .43f / count },
            4,
            WHITE
        );

        float x = roundWinner == i
            ? .25f + .47f * smooth((.85f - pause) / .40f)
            : .25f;

        sprite(
            carTex[i],
            { w * x, cy },
            h * .045f,
            h * .075f,
            90
        );

        DrawText(
            TextFormat(
                "P%d: %d %s",
                i + 1,
                scores[i],
                out[i] ? "FALSE START" : ""
            ),
            (int)(w * .13f),
            (int)y,
            20,
            colors[i]
        );
    }
}