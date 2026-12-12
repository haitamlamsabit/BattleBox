#pragma once
#include "MiniGames.h"
#include "Car.h"
#include <vector>

class RaceGame : public MiniGame
{
private:
    Vector2 center;
    float radius;
    float width;
    float scale;
    std::vector<Car> cars;
    float elapsed = 0;

public:
    RaceGame(int n);

    void Update(float dt) override;
    void Draw() const override;
};