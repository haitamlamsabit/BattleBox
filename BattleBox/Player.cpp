#include "Player.h"

Player::Player(Vector2 p, float a, float v, float r, int k, Color c)
{
    position = p;
    angle = a;
    vitesse = v;
    vitesseRotation = r;
    touche = k;
    couleur = c;
    vivant = true;
}