#include "MiniGames.h"
MiniGame::MiniGame(int n) : count(n) {}
bool MiniGame::ApplyResult(int scores[], int tournamentScores[], bool tournament, int& roundWinner)
{
    if (!finished) return false;
    roundWinner = winner;
    if (winner >= 0 && winner < count) {
        scores[winner]++;
        if (tournament) tournamentScores[winner]++;
    }
    return true;
}
