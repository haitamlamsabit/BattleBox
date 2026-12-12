#include "Sumo.h"
#include "Assets.h"
#include "Utils.h"
#include "Effects.h"
#include <algorithm>
#include <cmath>

Sumo::Sumo(Vector2 p, float a, int k, Color c, float scale)
    : Player(p, a, 150 * scale, 3.5f, k, c)
{
    radius = 24 * scale;
}

void Sumo::Update(float dt)
{
    if (!vivant)
        return;

    if (IsKeyDown(touche))
        angle += vitesseRotation * dt;

    position = add(position,
        mul(add(mul(direction(angle), vitesse), impulse), dt));

    impulse = mul(impulse, std::exp(-4.5f * dt));

    hitFlash = std::max(0.f, hitFlash - dt);
}

bool Sumo::Collide(Sumo& b, bool allowImpact)
{
    if (!vivant || !b.vivant)
        return false;

    Vector2 d = sub(b.position, position);

    float dist = length(d);
    float overlap = radius + b.radius - dist;

    if (overlap <= 0)
        return false;

    Vector2 n = dist > 0.001f
        ? mul(d, 1 / dist)
        : Vector2{ 1, 0 };

    position = sub(position, mul(n, overlap * 0.5f));
    b.position = add(b.position, mul(n, overlap * 0.5f));

    Vector2 va = add(mul(direction(angle), vitesse), impulse);

    Vector2 vb = add(mul(direction(b.angle), b.vitesse),
        b.impulse);

    Vector2 rel = sub(va, vb);

    float closing = rel.x * n.x + rel.y * n.y;

    if (!allowImpact || closing <= vitesse * 0.12f)
        return false;

    Vector2 da = direction(angle);
    Vector2 db = direction(b.angle);

    float attackA = std::max(0.f, da.x * n.x + da.y * n.y);

    float attackB = std::max(0.f, -db.x * n.x - db.y * n.y);

    float scale = radius / 24.f;

    float force = std::clamp(
        350.f * scale + closing * 0.8f,
        350.f * scale,
        850.f * scale
    );

    float share = (attackA + 0.18f)
        / (attackA + attackB + 0.36f);

    impulse = sub(impulse, mul(n, force * (1 - share)));

    b.impulse = add(b.impulse, mul(n, force * share));

    float cap = 950.f * scale;

    if (length(impulse) > cap)
        impulse = mul(impulse, cap / length(impulse));

    if (length(b.impulse) > cap)
        b.impulse = mul(b.impulse, cap / length(b.impulse));

    hitFlash = b.hitFlash = 0.12f;

    burst(mul(add(position, b.position), 0.5f), BEIGE, 15);

    return true;
}

bool Sumo::CheckArena(Vector2 c, float r)
{
    if (vivant && length(sub(position, c)) > r)
    {
        vivant = false;

        burst(position, couleur, 30);
        tone(1);
    }

    return vivant;
}

void Sumo::Draw() const
{
    if (!vivant)
        return;

    if (hitFlash > 0)
        DrawCircleV(position, radius * 1.5f, Fade(WHITE, 0.4f));

    sprite(
        sumoTex[colorIndex(couleur)],
        position,
        radius * 3.1f,
        radius * 3.1f,
        angle * 180 / PI1 + 90
    );
}