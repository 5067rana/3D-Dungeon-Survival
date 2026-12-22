
#ifndef ENEMY_H
#define ENEMY_H

#include "raylib.h"

#define MAX_ENEMIES 10

typedef struct
{
    Vector3 position;
    float health;
    float maxHealth;
    float speed;
    float attackDamage;
    float attackCooldown;
    float attackTimer;
    float animationTimer;
    bool alive;
    bool attacking;
} Enemy;

void InitEnemy(Enemy *enemy, Vector3 spawnPosition);
void UpdateEnemy(Enemy *enemy, Vector3 playerPosition, float deltaTime);
void DrawEnemy(Enemy *enemy);

#endif
