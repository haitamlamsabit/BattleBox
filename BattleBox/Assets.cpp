#include "Assets.h"
#include "Utils.h"
#include <algorithm>

Texture2D sumoTex[4];
Texture2D carTex[4];
Texture2D arenaTex;

Texture2D catFloor;
Texture2D catArm[4];

Texture2D pawTex[4];
Texture2D catTex[4];
Texture2D clockTex[4];
Texture2D knifeTex[4];

Texture2D fishTex;
Texture2D bombTex;
Texture2D wheelTex;
Texture2D lightOn;
Texture2D lightOff;

int colorIndex(Color c)
{
    for (int i = 0; i < 4; i++)
    {
        if (c.r == colors[i].r &&
            c.g == colors[i].g &&
            c.b == colors[i].b)
        {
            return i;
        }
    }

    return 0;
}

void sprite(Texture2D t, Vector2 p, float w,
    float h, float angle)
{
    if (!t.id)
    {
        DrawCircleV(p, std::min(w, h) * .4f, ORANGE);
        return;
    }

    DrawTexturePro(
        t,
        { 0, 0, (float)t.width, (float)t.height },
        { p.x, p.y, w, h },
        { w / 2, h / 2 },
        angle,
        WHITE
    );
}

void background(Color c)
{
    ClearBackground(c);

    DrawRectangleGradientV(
        0,
        0,
        GetScreenWidth(),
        GetScreenHeight(),
        c,
        Color{
            (unsigned char)(c.r / 2),
            (unsigned char)(c.g / 2),
            (unsigned char)(c.b / 2),
            255
        }
    );

    for (int y = 0; y < GetScreenHeight(); y += 48)
    {
        for (int x = 0; x < GetScreenWidth(); x += 48)
        {
            DrawCircle(
                x + (y / 48 % 2) * 24,
                y,
                3,
                Fade(WHITE, .08f)
            );
        }
    }
}

void panel(Rectangle r, Color c)
{
    DrawRectangleRounded(
        { r.x, r.y + 8, r.width, r.height },
        .15f,
        12,
        Fade(BLACK, .3f)
    );

    DrawRectangleRounded(r, .15f, 12, c);
}

void knife(Vector2 p, float a, float s, Color c)
{
    sprite(
        knifeTex[colorIndex(c)],
        add(p, mul(direction(a), 15 * s)),
        24 * s,
        44 * s,
        a * 180 / PI1 + 90
    );
}

void fish(Vector2 p, float s)
{
    sprite(
        fishTex,
        p,
        100 * s,
        100 * s
    );
}

void bomb(Vector2 p, float s)
{
    sprite(
        bombTex,
        p,
        90 * s,
        90 * s
    );
}

void paw(Vector2 p, float s, Color c)
{
    sprite(
        pawTex[colorIndex(c)],
        p,
        70 * s,
        70 * s
    );
}