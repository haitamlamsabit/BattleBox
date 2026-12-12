#include "CatSnack.h"
#include "Utils.h"
#include "Assets.h"
#include "Effects.h"
#include <cmath>
#include <algorithm>

CatSnack::CatSnack(int n) : MiniGame(n)
{
    next = gameTime() + .45;
}

Vector2 CatSnack::corner(int i) const
{
    float w = GetScreenWidth();
    float h = GetScreenHeight();

    if (count == 2)
        return i == 0 ? Vector2{ 0, h } : Vector2{ w, 0 };

    if (count == 3)
        return i == 0 ? Vector2{ 0, h } :
        i == 1 ? Vector2{ w, h } :
        Vector2{ w * .5f, 0 };

    const Vector2 corners[] = {
        { 0, h },
        { w, h },
        { w, 0 },
        { 0, 0 }
    };

    return corners[i];
}

void CatSnack::Update(float dt)
{
    (void)dt;

    if (finished)
        return;

    double now = gameTime();

    int hit = -1;
    int hits = 0;

    for (int i = 0; i < count; i++)
    {
        if (IsKeyPressed(keys[i]))
        {
            strike[i] = now;
            hit = i;
            hits++;
        }
    }

    if (visible && hits)
    {
        if (hits == 1)
        {
            scores[hit] += trap ? -1 : 1;
            grab = hit;

            burst(
                { GetScreenWidth() / 2.f,
                 GetScreenHeight() / 2.f },
                trap ? ORANGE : GOLD,
                35
            );

            tone(trap ? 1 : 0);

            if (scores[hit] >= 5)
            {
                winner = hit;
                finished = true;
            }
        }
        else
        {
            grab = -1;
        }

        visible = false;
        next = now + GetRandomValue(35, 110) / 100.0;
    }
    else if (visible && now >= expires)
    {
        visible = false;
        next = now + .25;
    }
    else if (!visible && now >= next)
    {
        visible = true;
        trap = GetRandomValue(1, 100) <= 30;
        expires = now + 1.5;
        grab = -1;
    }
}

void CatSnack::Draw() const
{
    float w = GetScreenWidth();
    float h = GetScreenHeight();
    float u = std::min(w, h);

    Vector2 c = { w / 2, h / 2 };

    double now = gameTime();

    ClearBackground(BROWN);

    if (catFloor.id)
    {
        DrawTexturePro(
            catFloor,
            { 0, 0, (float)catFloor.width,
                   (float)catFloor.height },
            { 0, 0, w, h },
            { 0, 0 },
            0,
            WHITE
        );
    }

    DrawCircleV(c, u * .145f, Fade(DARKBROWN, .20f));
    DrawCircleV(c, u * .13f, { 245, 218, 172, 255 });

    DrawCircleLines(
        (int)c.x, (int)c.y, u * .115f, BROWN
    );

    for (int i = 0; i < count; i++)
    {
        Vector2 a = corner(i);
        Vector2 v = sub(c, a);

        float dist = length(v);

        Vector2 d = mul(v, 1.f / dist);

        float t = (float)(now - strike[i]);

        float reach = t < .065f
            ? smooth(t / .065f)
            : t < .20f
            ? 1 - smooth((t - .065f) / .135f)
            : 0;

        float idle = dist * .38f;

        float travel = idle +
            (dist - idle - u * .055f) * reach;

        Vector2 tip = add(a, mul(d, travel));

        float armLength = travel + u * .32f;
        float armWidth = u * .23f;

        Vector2 mid = add(
            tip, mul(d, -armLength * .5f)
        );

        sprite(
            catArm[i],
            mid,
            armWidth,
            armLength,
            std::atan2(d.y, d.x) * 180 / PI1 + 90
        );

        Vector2 badge = add(a, mul(d, u * .19f));

        float bw = u * .15f;
        float bh = u * .09f;

        Rectangle box = {
            badge.x - bw / 2,
            badge.y - bh / 2,
            bw,
            bh
        };

        DrawRectangleRounded(
            { box.x - 3, box.y - 3, bw + 6, bh + 6 },
            .35f, 12, RAYWHITE
        );

        DrawRectangleRounded(
            box, .35f, 12, { 30, 25, 30, 255 }
        );

        int fs = (int)(u * .055f);

        labelAt(
            TextFormat("%d", scores[i]),
            { badge.x, badge.y - fs * .5f },
            fs,
            colors[i]
        );

        labelAt(
            TextFormat("P%d [%c]", i + 1, "AFJL"[i]),
            { badge.x, badge.y + bh * .65f },
            (int)(u * .024f),
            DARKBROWN
        );
    }

    if (visible)
    {
        float pulse = 1.f +
            .035f * std::sin((float)now * 12);

        if (trap)
            bomb(c, u / 550.f * pulse);
        else
            fish(c, u / 550.f * pulse);
    }
    else
    {
        labelAt(
            "GET READY",
            { c.x, c.y - u * .018f },
            (int)(u * .036f),
            DARKBROWN
        );
    }

    DrawRectangleRounded(
        { w * .35f, 10, w * .30f, u * .09f },
        .4f, 12, { 45, 30, 25, 255 }
    );

    centered("CAT SNACK",
        (int)(u * .018f),
        (int)(u * .04f), GOLD);

    centered("FIRST TO 5",
        (int)(u * .06f),
        (int)(u * .022f), RAYWHITE);
}