#pragma once
#include "raylib.h"

extern Texture2D sumoTex[4];
extern Texture2D carTex[4];
extern Texture2D arenaTex;

extern Texture2D catFloor;
extern Texture2D catArm[4];

extern Texture2D pawTex[4];
extern Texture2D catTex[4];
extern Texture2D clockTex[4];
extern Texture2D knifeTex[4];

extern Texture2D fishTex;
extern Texture2D bombTex;
extern Texture2D wheelTex;
extern Texture2D lightOn;
extern Texture2D lightOff;

int colorIndex(Color c);

void sprite(Texture2D t, Vector2 p, float w,
    float h, float angle = 0);

void background(Color c);
void panel(Rectangle r, Color c);

void knife(Vector2 p, float a, float s, Color c);
void fish(Vector2 p, float s);
void bomb(Vector2 p, float s);
void paw(Vector2 p, float s, Color c);