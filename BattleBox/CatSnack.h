#pragma once
#include "MiniGames.h"
#include "raylib.h"

class CatSnack : public MiniGame
{
private:
    int scores[4] = {};
    double next = 0;
    double expires = 0;
    double strike[4] = { -10, -10, -10, -10 };

    bool visible = false;
    bool trap = false;
    int grab = -1;

    Vector2 corner(int i) const;

public:
    CatSnack(int n);

    void Update(float dt) override;
    void Draw() const override;
};