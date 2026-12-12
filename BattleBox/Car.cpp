#include "Car.h"
#include "Assets.h"
#include "Utils.h"
#include <cmath>
#include <algorithm>

Car::Car(Vector2 c, float r, float l, int k, Color col, float s)
    : Player({}, 0, 1, 1, k, col)
{
    center = c;
    trackRadius = r;
    lane = l;
    scale = s;
    progress = 0;
    theta = -PI1 / 2;
    heading = 0;

    position = add(center, mul(direction(theta), trackRadius + lane));
}

void Car::Update(float dt)
{
    float target = IsKeyDown(touche) ? 1.65f : 0.45f;

    vitesse += (target - vitesse) * std::min(1.0f, dt * 4);

    float step = vitesse * dt;

    theta += step;
    progress += step;

    position = add(center, mul(direction(theta), trackRadius + lane));

    heading = theta + PI1 / 2;
}

void Car::Draw() const
{
    sprite(
        carTex[colorIndex(couleur)],
        position,
        30 * scale,
        49 * scale,
        heading * 180 / PI1 + 90
    );
}

bool Car::IsAheadOf(const Car& other) const
{
    return progress > other.progress;
}

bool Car::HasFinished() const
{
    return progress >= 3 * PI2;
}

void Car::DrawProgress(int number, int x, int y) const
{
    int laps = std::min(3, (int)(progress / PI2));

    DrawText(
        TextFormat("P%d: %d/3 laps", number, laps),
        x,
        y,
        20,
        couleur
    );
}