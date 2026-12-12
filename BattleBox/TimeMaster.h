#pragma once
#include "MiniGames.h"
#include "raylib.h"

class TimeMaster : public MiniGame
{
private:
    double startTime = 0;
    double elapsed = -3;
    double target = GetRandomValue(1, 18);
    double times[4] = {};
    bool stopped[4] = {};

public:
    TimeMaster(int n);

    void Update(float dt) override;
    void Draw() const override;
};