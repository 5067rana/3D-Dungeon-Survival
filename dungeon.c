
#include "dungeon.h"

void InitDungeon(Dungeon *dungeon)
{
    for (int row = 0; row < DUNGEON_ROWS; row++)
    {
        for (int col = 0; col < DUNGEON_COLS; col++)
        {
            if (row == 0 || row == DUNGEON_ROWS - 1 ||
                col == 0 || col == DUNGEON_COLS - 1)
            {
                dungeon->map[row][col] = TILE_WALL;
            }
            else
            {
                dungeon->map[row][col] = TILE_FLOOR;
            }
        }
    }

    // Add internal dungeon walls
    dungeon->map[3][3] = TILE_WALL;
    dungeon->map[3][4] = TILE_WALL;
    dungeon->map[3][5] = TILE_WALL;

    dungeon->map[6][7] = TILE_WALL;
    dungeon->map[7][7] = TILE_WALL;
    dungeon->map[8][7] = TILE_WALL;

    dungeon->map[10][3] = TILE_WALL;
    dungeon->map[10][4] = TILE_WALL;
    dungeon->map[10][5] = TILE_WALL;
}

void DrawDungeon(Dungeon *dungeon)
{
    for (int row = 0; row < DUNGEON_ROWS; row++)
    {
        for (int col = 0; col < DUNGEON_COLS; col++)
        {
            Vector3 position = {
                (float)col * 2.0f,
                0.0f,
                (float)row * 2.0f
            };

            if (dungeon->map[row][col] == TILE_WALL)
            {
                DrawCube(
                    (Vector3){position.x, 1.0f, position.z},
                    2.0f, 2.0f, 2.0f,
                    DARKGRAY
                );

                DrawCubeWires(
                    (Vector3){position.x, 1.0f, position.z},
                    2.0f, 2.0f, 2.0f,
                    BLACK
                );
            }
            else
            {
                DrawCube(
                    (Vector3){position.x, -0.1f, position.z},
                    2.0f, 0.2f, 2.0f,
                    GRAY
                );
            }
        }
    }
}
