
#ifndef PLAYER_H
#define PLAYER_H

#include "raylib.h"

typedef struct
{
    Vector3 position;
    Vector3 velocity;

    float speed;

    float health;
    float maxHealth;

    float stamina;
    float maxStamina;

    bool alive;
    bool attacking;

    float attackTimer;
    float animationTimer;

} Player;

void InitPlayer(Player *player);

void UpdatePlayer(Player *player, float deltaTime);

void DrawPlayer(Player *player);

#endif
