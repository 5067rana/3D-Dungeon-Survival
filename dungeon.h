
#ifndef DUNGEON_H
#define DUNGEON_H

#include "raylib.h"

#define DUNGEON_ROWS 15
#define DUNGEON_COLS 15

#define TILE_WALL 1
#define TILE_FLOOR 0

typedef struct
{
    int map[DUNGEON_ROWS][DUNGEON_COLS];
} Dungeon;

void InitDungeon(Dungeon *dungeon);
void DrawDungeon(Dungeon *dungeon);

#endif
