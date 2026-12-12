#include "raylib.h"
#include "MiniGames.h"
#include "SumoGame.h"
#include "RaceGame.h"
#include "CatSnack.h"
#include "TimeMaster.h"
#include "NitroStart.h"
#include "KnifeBattle.h"
#include "Utils.h"
#include "Assets.h"
#include "Effects.h"

#include <cmath>
#include <vector>
#include <memory>
#include <algorithm>
#include <array>

int main()
{
    SetConfigFlags(FLAG_FULLSCREEN_MODE | FLAG_MSAA_4X_HINT);

    InitWindow(0, 0, "BattleBox");

    SetTargetFPS(144);
    SetExitKey(KEY_NULL);

    initAudio();

    particles.reserve(1200);

    auto load = [](const char* path)
        {
            Texture2D t = LoadTexture(path);

            if (t.id)
                SetTextureFilter(t, TEXTURE_FILTER_BILINEAR);

            return t;
        };

    for (int i = 0; i < 4; i++)
    {
        sumoTex[i] = load(TextFormat("assets/sumo%d.png", i));
        carTex[i] = load(TextFormat("assets/car%d.png", i));
        pawTex[i] = load(TextFormat("assets/paw%d.png", i));
        catTex[i] = load(TextFormat("assets/cat%d.png", i));
        clockTex[i] = load(TextFormat("assets/clock%d.png", i));
        knifeTex[i] = load(TextFormat("assets/knife%d.png", i));
        catArm[i] = load(TextFormat("assets/cat_arm%d.png", i));
    }

    arenaTex = load("assets/arena.png");
    catFloor = load("assets/cat_floor.png");

    fishTex = load("assets/fish.png");
    bombTex = load("assets/bomb.png");
    wheelTex = load("assets/wheel.png");

    lightOn = load("assets/light_on.png");
    lightOff = load("assets/light_off.png");

    Texture2D nitroIcon = load("assets/nitro_icon.png");

    bool paused = false;

    int pending = 0;

    double readyUntil = 0;

    float podiumTime = 0;

    bool tournament = false;
    bool podium = false;

    int round = 0;
    int tournamentScores[4] = {};

    int count = 4;
    int mode = 0;

    int wins[4] = {};

    bool recorded = false;
    int roundWinner = -1;

    float transition = 0;
    float victoryTime = 0;
    float hover[6] = {};

    std::unique_ptr<MiniGame> game;

    auto launch = [&](int m)
        {
            mode = m;
            recorded = false;
            roundWinner = -1;
            transition = .12f;
            victoryTime = 0;

            particles.clear();

            switch (m)
            {
            case 1:
                game = std::make_unique<SumoGame>(count);
                break;

            case 2:
                game = std::make_unique<RaceGame>(count);
                break;

            case 3:
                game = std::make_unique<CatSnack>(count);
                break;

            case 4:
                game = std::make_unique<TimeMaster>(count);
                break;

            case 5:
                game = std::make_unique<NitroStart>(count);
                break;

            case 6:
                game = std::make_unique<KnifeBattle>(count);
                break;
            }
        };

    auto start = [&](int m)
        {
            game.reset();

            pending = m;
            readyUntil = GetTime() + 3;

            paused = false;
            clockPaused = false;
            pausedTotal = 0;

            particles.clear();

            tone(0);
        };

    int lastCount = 3;

    while (!WindowShouldClose())
    {
        float dt = std::min(GetFrameTime(), .05f);

        updateFX(dt);

        transition = std::max(0.f, transition - dt);

        if (pending)
        {
            int left = (int)std::ceil(
                readyUntil - GetTime()
            );

            if (left != lastCount && left > 0)
                tone(0);

            lastCount = left;

            if (IsKeyPressed(KEY_ESCAPE))
            {
                pending = 0;
                tournament = false;
            }
            else if (left <= 0)
            {
                int m = pending;

                pending = 0;

                launch(m);

                tone(2);
            }
        }
        else if (paused)
        {
            if (IsKeyPressed(KEY_ESCAPE) ||
                IsKeyPressed(KEY_ENTER))
            {
                pausedTotal += GetTime() - pauseStarted;

                clockPaused = false;
                paused = false;
            }
            else if (IsKeyPressed(KEY_M))
            {
                paused = false;
                clockPaused = false;

                game.reset();

                tournament = false;
            }
            else if (IsKeyPressed(KEY_R))
            {
                start(mode);
            }
        }
        else if (podium)
        {
            if (IsKeyPressed(KEY_ENTER) ||
                IsKeyPressed(KEY_ESCAPE))
            {
                podium = false;
                tournament = false;

                game.reset();
            }
        }
        else if (!game)
        {
            if (IsKeyPressed(KEY_TWO))
                count = 2;

            if (IsKeyPressed(KEY_THREE))
                count = 3;

            if (IsKeyPressed(KEY_FOUR))
                count = 4;

            if (IsKeyPressed(KEY_P))
            {
                tournament = true;
                round = 1;

                for (int& v : tournamentScores)
                    v = 0;

                start(1);
            }

            const int menuKeys[] = {
                KEY_S, KEY_R, KEY_C,
                KEY_T, KEY_N, KEY_K
            };

            for (int i = 0; i < 6 && !game && !pending; i++)
            {
                if (IsKeyPressed(menuKeys[i]))
                {
                    start(i + 1);
                    break;
                }
            }

            for (int i = 0; i < 6 && !game && !pending; i++)
            {
                Rectangle r = {
                    GetScreenWidth() *
                        (.08f + .285f * (i % 3)),

                    GetScreenHeight() *
                        (.32f + .26f * (i / 3)),

                    GetScreenWidth() * .27f,
                    GetScreenHeight() * .23f
                };

                if (CheckCollisionPointRec(
                    GetMousePosition(), r
                ) && IsMouseButtonPressed(MOUSE_BUTTON_LEFT))
                {
                    start(i + 1);
                }
            }

            if (IsKeyPressed(KEY_ESCAPE))
                break;
        }
        else if (IsKeyPressed(KEY_ESCAPE))
        {
            if (recorded)
            {
                game.reset();

                tournament = false;
            }
            else
            {
                paused = true;

                pauseStarted = GetTime();

                clockPaused = true;
            }
        }
        else if (recorded && IsKeyPressed(KEY_ENTER))
        {
            if (tournament)
            {
                if (round == 6)
                {
                    podium = true;
                    podiumTime = 0;

                    particles.clear();
                }
                else
                {
                    ++round;

                    start(round);
                }
            }
            else
            {
                start(mode);
            }
        }
        else
        {
            game->Update(
                mode == 4 || mode == 5
                ? GetFrameTime()
                : std::min(GetFrameTime(), .033f)
            );
        }

        if (!paused && game)
        {
            if (!recorded && game->ApplyResult(
                wins, tournamentScores, tournament, roundWinner))
            {
                recorded = true;

                if (roundWinner >= 0)
                {
                    tone(2);
                    burst(
                        { GetScreenWidth() / 2.f,
                          GetScreenHeight() / 2.f },
                        colors[roundWinner], 100
                    );
                }
            }

            if (recorded)
                victoryTime += dt;
        }

        BeginDrawing();

        if (pending)
        {
            background({ 32, 36, 61, 255 });

            float h = GetScreenHeight();
            float w = GetScreenWidth();

            centered(
                "GET READY!",
                (int)(h * .14f),
                (int)(h * .07f),
                GOLD
            );

            for (int i = 0; i < count; i++)
            {
                float x = w * (i + .5f) / count;

                panel(
                    {
                        x - w * .075f,
                        h * .32f,
                        w * .15f,
                        h * .14f
                    },
                    colors[i]
                );

                labelAt(
                    TextFormat(
                        "P%d  [%c]",
                        i + 1,
                        "AFJL"[i]
                    ),
                    { x, h * .36f },
                    (int)(h * .04f),
                    DARKBLUE
                );
            }

            centered(
                TextFormat(
                    "%d",
                    std::max(
                        1,
                        (int)std::ceil(readyUntil - GetTime())
                    )
                ),
                (int)(h * .54f),
                (int)(h * .20f),
                RAYWHITE
            );
        }
        else if (podium)
        {
            background({ 32, 36, 61, 255 });

            float w = GetScreenWidth();
            float h = GetScreenHeight();

            podiumTime += dt;

            centered(
                "TOURNAMENT RESULTS",
                (int)(h * .07f),
                (int)(h * .065f),
                GOLD
            );

            std::array<int, 4> order = { 0, 1, 2, 3 };

            std::stable_sort(
                order.begin(),
                order.begin() + count,
                [&](int a, int b)
                {
                    return tournamentScores[a] >
                        tournamentScores[b];
                }
            );

            int best = tournamentScores[order[0]];
            int leaders = 0;

            for (int i = 0; i < count; i++)
            {
                if (tournamentScores[i] == best)
                    leaders++;
            }

            centered(
                leaders > 1
                ? "TIED CHAMPIONS"
                : TextFormat(
                    "PLAYER %d - CHAMPION",
                    order[0] + 1
                ),
                (int)(h * .17f),
                (int)(h * .04f),
                RAYWHITE
            );

            for (int k = 0; k < count; k++)
            {
                int i = order[k];
                int rank = 1;

                for (int j = 0; j < count; j++)
                {
                    if (tournamentScores[j] >
                        tournamentScores[i])
                    {
                        rank++;
                    }
                }

                float x = w *
                    (.12f + .76f * (k + .5f) / count);

                float bw = w * .65f / count;

                float bh = h *
                    (.16f + .08f * (count - rank)) *
                    smooth(podiumTime / .7f);

                float y = h * .78f - bh;

                panel(
                    { x - bw / 2, y, bw, bh },
                    colors[i]
                );

                labelAt(
                    TextFormat("#%d", rank),
                    { x, y + 12 },
                    (int)(h * .05f),
                    DARKBLUE
                );

                labelAt(
                    TextFormat("P%d", i + 1),
                    { x, y - h * .08f },
                    (int)(h * .045f),
                    colors[i]
                );

                labelAt(
                    TextFormat(
                        "%d WINS",
                        tournamentScores[i]
                    ),
                    { x, h * .80f },
                    (int)(h * .028f),
                    RAYWHITE
                );
            }

            if (podiumTime < 3 && GetRandomValue(0, 3) == 0)
            {
                burst(
                    {
                        (float)GetRandomValue(0, (int)w),
                        h * .12f
                    },
                    colors[GetRandomValue(0, count - 1)],
                    8
                );
            }

            drawFX();

            centered(
                "ENTER / ESC - Main menu",
                (int)(h * .89f),
                24,
                RAYWHITE
            );
        }
        else if (!game)
        {
            background({ 32, 36, 61, 255 });

            float w = GetScreenWidth();
            float h = GetScreenHeight();

            int fs = (int)(h * .09f);

            centered(
                "BATTLEBOX",
                (int)(h * .07f),
                fs,
                GOLD
            );

            centered(
                "THE PARTY ARENA",
                (int)(h * .18f),
                (int)(h * .035f),
                RAYWHITE
            );

            centered(
                TextFormat(
                    "%d PLAYERS   |   Press 2 / 3 / 4",
                    count
                ),
                (int)(h * .25f),
                (int)(h * .035f),
                RAYWHITE
            );

            const char* titles[] = {
                "S - SUMO",
                "R - RACING",
                "C - CAT SNACK",
                "T - TIME MASTER",
                "N - NITRO START",
                "K - KNIFE BATTLE"
            };

            const Color cards[] = {
                { 255, 229, 183, 255 },
                { 183, 224, 255, 255 },
                { 255, 205, 205, 255 },
                { 205, 220, 255, 255 },
                { 205, 245, 205, 255 },
                { 240, 215, 255, 255 }
            };

            for (int i = 0; i < 6; i++)
            {
                Rectangle r = {
                    w * (.08f + .285f * (i % 3)),
                    h * (.32f + .26f * (i / 3)),
                    w * .27f,
                    h * .23f
                };

                bool over = CheckCollisionPointRec(
                    GetMousePosition(), r
                );

                hover[i] +=
                    (float(over) - hover[i]) *
                    std::min(1.f, dt * 12);

                r.x -= 5 * hover[i];
                r.y -= 5 * hover[i];

                r.width += 10 * hover[i];
                r.height += 10 * hover[i];

                panel(r, cards[i]);

                Vector2 c = {
                    r.x + r.width / 2,
                    r.y + r.height * .42f
                };

                float z = std::min(
                    r.width * .35f,
                    r.height * .55f
                );

                if (i == 0)
                {
                    sprite(
                        arenaTex,
                        c,
                        z * 1.5f,
                        z * 1.5f
                    );

                    sprite(
                        sumoTex[0],
                        c,
                        z * .75f,
                        z * .75f
                    );
                }
                else if (i == 1)
                {
                    sprite(
                        carTex[0],
                        { c.x - z * .3f, c.y },
                        z * .6f,
                        z,
                        20
                    );

                    sprite(
                        carTex[2],
                        { c.x + z * .3f, c.y },
                        z * .6f,
                        z,
                        -20
                    );
                }
                else if (i == 2)
                {
                    fish(c, z / 65);

                    paw(
                        {
                            c.x + z * .5f,
                            c.y + z * .25f
                        },
                        z / 80,
                        RED
                    );
                }
                else if (i == 3)
                {
                    sprite(
                        clockTex[2],
                        c,
                        z * 1.3f,
                        z * 1.3f
                    );
                }
                else if (i == 4)
                {
                    sprite(
                        nitroIcon,
                        c,
                        z * 1.5f,
                        z * 1.5f
                    );
                }
                else
                {
                    sprite(wheelTex, c, z, z);

                    knife(
                        { c.x, c.y + z * .65f },
                        -PI1 / 2,
                        z / 65,
                        RED
                    );
                }

                labelAt(
                    titles[i],
                    { c.x, r.y + r.height * .78f },
                    std::max(12, (int)(h * .025f)),
                    DARKBLUE
                );
            }

            centered(
                TextFormat(
                    "SESSION WINS  |  P1 %d   P2 %d   P3 %d   P4 %d",
                    wins[0],
                    wins[1],
                    wins[2],
                    wins[3]
                ),
                (int)(h * .85f),
                (int)(h * .025f),
                LIGHTGRAY
            );

            centered(
                "P - TOURNAMENT  |  Click a card  |  ESC - Quit",
                (int)(h * .90f),
                (int)(h * .021f),
                LIGHTGRAY
            );
        }
        else
        {
            game->Draw();

            drawFX();

            if (recorded)
            {
                DrawRectangle(
                    0,
                    0,
                    GetScreenWidth(),
                    GetScreenHeight(),
                    Fade(
                        BLACK,
                        (mode == 4 ? .25f : .7f) *
                        smooth(victoryTime / .35f)
                    )
                );

                int y = mode == 4
                    ? (int)(GetScreenHeight() * .76f)
                    : GetScreenHeight() / 2;

                centered(
                    roundWinner < 0
                    ? "DRAW"
                    : TextFormat(
                        "PLAYER %d WINS!",
                        roundWinner + 1
                    ),
                    y - 45,
                    45,
                    GOLD
                );

                const char* message;

                if (tournament)
                {
                    if (round == 6)
                        message = "ENTER - Final results";
                    else
                        message = "ENTER - Next round";
                }
                else
                {
                    message = "ENTER - Replay   |   ESC - Menu";
                }

                centered(
                    message,
                    y + 25,
                    25,
                    RAYWHITE
                );
            }
        }

        if (paused)
        {
            float w = GetScreenWidth();
            float h = GetScreenHeight();

            DrawRectangle(
                0, 0,
                (int)w, (int)h,
                Fade(BLACK, .8f)
            );

            panel(
                {
                    w * .27f,
                    h * .24f,
                    w * .46f,
                    h * .48f
                },
                { 40, 49, 75, 255 }
            );

            centered(
                "PAUSED",
                (int)(h * .29f),
                48,
                GOLD
            );

            centered(
                "ENTER / ESC - Resume",
                (int)(h * .43f),
                26,
                RAYWHITE
            );

            centered(
                "R - Restart round",
                (int)(h * .51f),
                26,
                RAYWHITE
            );

            centered(
                "M - Main menu",
                (int)(h * .59f),
                26,
                RAYWHITE
            );
        }

        if (tournament && !podium && !pending)
        {
            centered(
                TextFormat(
                    "TOURNAMENT %d/6 | P1 %d  P2 %d  P3 %d  P4 %d",
                    round,
                    tournamentScores[0],
                    tournamentScores[1],
                    tournamentScores[2],
                    tournamentScores[3]
                ),
                GetScreenHeight() - 65,
                20,
                GOLD
            );
        }

        centered(
            "P1: A     P2: F     P3: J     P4: L",
            GetScreenHeight() - 35,
            22,
            RAYWHITE
        );

        if (transition > 0 &&
            mode != 3 &&
            mode != 4 &&
            mode != 5)
        {
            DrawRectangle(
                0,
                0,
                GetScreenWidth(),
                GetScreenHeight(),
                Fade(BLACK, transition / .12f)
            );
        }

        EndDrawing();
    }

    game.reset();

    UnloadTexture(nitroIcon);
    UnloadTexture(catFloor);

    for (int i = 0; i < 4; i++)
    {
        UnloadTexture(catArm[i]);
        UnloadTexture(pawTex[i]);
        UnloadTexture(catTex[i]);
        UnloadTexture(clockTex[i]);
        UnloadTexture(knifeTex[i]);
        UnloadTexture(sumoTex[i]);
        UnloadTexture(carTex[i]);
    }

    for (auto t : {
        fishTex,
        bombTex,
        wheelTex,
        lightOn,
        lightOff
        })
    {
        UnloadTexture(t);
    }

    UnloadTexture(arenaTex);

    if (audioReady)
    {
        for (auto sound : sounds)
        {
            if (sound.frameCount)
                UnloadSound(sound);
        }

        CloseAudioDevice();
    }

    CloseWindow();

    return 0;
}