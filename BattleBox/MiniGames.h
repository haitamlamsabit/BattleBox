#pragma once

class MiniGame
{
protected:
    int count;
    int winner = -1;
    bool finished = false;

public:
    MiniGame(int n);

    virtual ~MiniGame() = default;

    virtual void Update(float dt) = 0;
    virtual void Draw() const = 0;

    bool ApplyResult(int scores[], int tournamentScores[], bool tournament, int& roundWinner);
};