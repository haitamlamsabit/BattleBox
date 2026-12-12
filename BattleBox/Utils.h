#pragma once
#include "raylib.h"

constexpr float PI2 = 6.283185307f;
constexpr float PI1 = PI2 / 2;

extern const int keys[4];
extern const Color colors[4];

extern double pausedTotal;
extern double pauseStarted;
extern bool clockPaused;

double gameTime();

Vector2 add(Vector2 a, Vector2 b);
Vector2 sub(Vector2 a, Vector2 b);
Vector2 mul(Vector2 a, float k);

float length(Vector2 a);
Vector2 direction(float a);

float smooth(float t);

void centered(const char* s, int y, int size, Color c);
void labelAt(const char* s, Vector2 p, int size, Color c);