
#ifndef GAME_H
#define GAME_H

#include "raylib.h"
#include "player.h"
#include "enemy.h"
#include "dungeon.h"

typedef struct
{
    Player player;
    Enemy enemies[MAX_ENEMIES];
    Dungeon dungeon;

    int score;
    int level;
    bool gameOver;
    bool victory;
} Game;

void InitGame(Game *game);
void UpdateGame(Game *game, float deltaTime);
void DrawGame(Game *game);

#endif
