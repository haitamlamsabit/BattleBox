#pragma once
#include "MiniGames.h"
#include "Sumo.h"
#include <vector>

class SumoGame : public MiniGame
{
private:
    Vector2 center;
    float radius;
    std::vector<Sumo> players;
    float cooldown[4][4]{};
    float shake = 0;

public:
    SumoGame(int n);

    void Update(float dt) override;
    void Draw() const override;
};