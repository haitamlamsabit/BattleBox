#pragma once
#include "Player.h"

class Sumo : public Player
{
private:
    Vector2 impulse{ 0, 0 };
    float radius;
    float hitFlash = 0;

public:
    Sumo(Vector2 p, float a, int k, Color c, float scale);

    void Update(float dt) override;
    void Draw() const override;

    bool Collide(Sumo& b, bool hit);
    bool CheckArena(Vector2 c, float r);
};