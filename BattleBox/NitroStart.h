#pragma once
#include "MiniGames.h"
#include "raylib.h"

class NitroStart : public MiniGame
{
private:
    bool ready = false;
    bool signal = false;
    bool out[4] = {};

    double armedAt = 0;
    double elapsed = 0;
    double delay = 0;

    int scores[4] = {};
    float pause = 0;
    int roundWinner = -1;

public:
    NitroStart(int n);

    void Update(float dt) override;
    void Draw() const override;
};