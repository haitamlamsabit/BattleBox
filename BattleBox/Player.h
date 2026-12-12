#pragma once
#include "raylib.h"

class Player
{
protected:
    Vector2 position;
    float angle;
    float vitesse;
    float vitesseRotation;
    int touche;
    Color couleur;
    bool vivant = true;

public:
    Player(Vector2 p, float a, float v, float r, int k, Color c);

    virtual ~Player() = default;

    virtual void Update(float dt) = 0;
    virtual void Draw() const = 0;
};