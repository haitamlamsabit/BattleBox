#pragma once
#include "Player.h"

class Car : public Player
{
private:
    Vector2 center;
    float trackRadius;
    float lane;
    float scale;
    float progress = 0;
    float theta;
    float heading;

public:
    Car(Vector2 c, float r, float l, int k, Color col, float s);

    void Update(float dt) override;
    void Draw() const override;

    bool IsAheadOf(const Car& other) const;
    bool HasFinished() const;
    void DrawProgress(int number, int x, int y) const;
};