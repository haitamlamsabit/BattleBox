#include "TimeMaster.h"
#include "Utils.h"
#include "Assets.h"
#include "Effects.h"
#include <cmath>
#include <algorithm>

TimeMaster::TimeMaster(int n) : MiniGame(n)
{
    startTime = gameTime();
}

void TimeMaster::Update(float dt)
{
    if (finished)
        return;

    elapsed = gameTime() - startTime;

    if (elapsed < 0)
        return;

    int done = 0;

    for (int i = 0; i < count; i++)
    {
        if (!stopped[i] &&
            (IsKeyPressed(keys[i]) || elapsed >= target + 5.0))
        {
            stopped[i] = true;
            times[i] = elapsed;
            tone(0);
        }

        if (stopped[i])
            done++;
    }

    if (done == count)
    {
        finished = true;
        double best = 100;

        for (int i = 0; i < count; i++)
        {
            double e = std::fabs(times[i] - target);

            if (e < best - .0001f)
            {
                best = e;
                winner = i;
            }
            else if (std::fabs(e - best) < .0001f)
            {
                winner = -1;
            }
        }
    }
}

void TimeMaster::Draw() const
{
    background({ 32, 36, 61, 255 });

    centered(
        TextFormat("TIME MASTER - Stop at %.0f seconds", target),
        20, 30, GOLD
    );

    float w = GetScreenWidth();
    float h = GetScreenHeight();

    for (int i = 0; i < count; i++)
    {
        Vector2 c = {
            w * (i + .5f) / count,
            h * .47f
        };

        float r = std::min(
            w / count * .35f,
            h * .19f
        );

        sprite(clockTex[i], c, r * 2.15f, r * 2.15f);

        const char* t;

        if (finished)
            t = TextFormat("%.3f", times[i]);

        else if (stopped[i])
            t = "STOP";

        else if (elapsed < 0)
            t = TextFormat("%d", (int)std::ceil(-elapsed));

        else if (elapsed <= std::min(3.0, target * .30))
            t = TextFormat("%.3f", elapsed);

        else
            t = "?.??";

        labelAt(
            t,
            { c.x, c.y - 15 },
            (int)(r * .32f),
            DARKBLUE
        );

        labelAt(
            TextFormat("PLAYER %d", i + 1),
            { c.x, c.y + r + 20 },
            24,
            colors[i]
        );

        if (finished)
        {
            labelAt(
                TextFormat("Error %.0f ms",
                    1000 * std::fabs(times[i] - target)),
                { c.x, c.y + r + 50 },
                20,
                i == winner ? GOLD : RAYWHITE
            );
        }
    }
}