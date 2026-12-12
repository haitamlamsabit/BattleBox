#pragma once
#include "MiniGames.h"
#include "raylib.h"
#include <vector>

class KnifeBattle : public MiniGame
{
private:
    struct Blade
    {
        float local;
        int owner;
    };

    std::vector<Blade> blades;

    float angle = 0;
    float speed = 1.5f;
    float targetSpeed = 1.5f;
    float change = 2;

    bool alive[4] = { true, true, true, true };
    float flight[4] = { -1, -1, -1, -1 };

public:
    KnifeBattle(int n);

    void Update(float dt) override;
    void Draw() const override;
};