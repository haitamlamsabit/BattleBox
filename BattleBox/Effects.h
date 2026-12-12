#pragma once
#include "raylib.h"
#include <vector>

struct Particle
{
    Vector2 p;
    Vector2 v;
    float life;
    float maxLife;
    float radius;
    Color color;
};

extern std::vector<Particle> particles;

extern Sound sounds[3];
extern bool audioReady;

void tone(int i);
void initAudio();

void burst(Vector2 p, Color c, int n = 24);

void updateFX(float dt);
void drawFX();