#include "Effects.h"
#include "Utils.h"
#include <cmath>
#include <algorithm>

std::vector<Particle> particles;

Sound sounds[3] = {};
bool audioReady = false;

void tone(int i)
{
    if (audioReady && sounds[i].frameCount)
    {
        PlaySound(sounds[i]);
    }
}

void initAudio()
{
    InitAudioDevice();

    audioReady = IsAudioDeviceReady();

    if (!audioReady)
        return;

    for (int j = 0; j < 3; j++)
    {
        std::vector<short> data(6615);

        for (size_t i = 0; i < data.size(); i++)
        {
            float t = i / 44100.f;

            float env = 1.f -
                i / (float)data.size();

            data[i] = (short)(
                6500 * env * env *
                std::sin(
                    PI2 *
                    (j == 0 ? 650 : j == 1 ? 180 : 1000)
                    * t
                )
                );
        }

        Wave w = {};

        w.frameCount = (unsigned int)data.size();
        w.sampleRate = 44100;
        w.sampleSize = 16;
        w.channels = 1;
        w.data = data.data();

        sounds[j] = LoadSoundFromWave(w);
    }
}

void burst(Vector2 p, Color c, int n)
{
    for (int i = 0; i < n && particles.size() < 1200; i++)
    {
        float a = GetRandomValue(0, 628) / 100.f;

        float life = GetRandomValue(30, 85) / 100.f;

        particles.push_back({
            p,
            mul(
                direction(a),
                (float)GetRandomValue(50, 260)
            ),
            life,
            life,
            (float)GetRandomValue(2, 6),
            c
            });
    }
}

void updateFX(float dt)
{
    for (auto& p : particles)
    {
        p.life -= dt;

        p.p = add(p.p, mul(p.v, dt));

        p.v.y += 90 * dt;
    }

    particles.erase(
        std::remove_if(
            particles.begin(),
            particles.end(),
            [](const Particle& p)
            {
                return p.life <= 0;
            }
        ),
        particles.end()
    );
}

void drawFX()
{
    for (auto& p : particles)
    {
        DrawCircleV(
            p.p,
            p.radius,
            Fade(
                p.color,
                std::clamp(
                    p.life / p.maxLife,
                    0.f,
                    1.f
                )
            )
        );
    }
}