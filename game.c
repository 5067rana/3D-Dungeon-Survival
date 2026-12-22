
#include "game.h"
#include <math.h>

#define ENEMY_COUNT 3

void InitGame(Game *game)
{
    game->score = 0;
    game->level = 1;
    game->gameOver = false;
    game->victory = false;

    InitDungeon(&game->dungeon);
    InitPlayer(&game->player);

    InitEnemy(&game->enemies[0], (Vector3){10.0f, 0.0f, 10.0f});
    InitEnemy(&game->enemies[1], (Vector3){20.0f, 0.0f, 10.0f});
    InitEnemy(&game->enemies[2], (Vector3){10.0f, 0.0f, 20.0f});
}

void UpdateGame(Game *game, float deltaTime)
{
    if (game->gameOver || game->victory)
    {
        if (IsKeyPressed(KEY_R))
        {
            InitGame(game);
        }
        return;
    }

    UpdatePlayer(&game->player, deltaTime);

    for (int i = 0; i < ENEMY_COUNT; i++)
    {
        if (game->enemies[i].alive)
        {
            UpdateEnemy(
                &game->enemies[i],
                game->player.position,
                deltaTime
            );

            float dx = game->player.position.x -
                       game->enemies[i].position.x;

            float dz = game->player.position.z -
                       game->enemies[i].position.z;

            float distance = sqrtf(dx * dx + dz * dz);

            if (game->enemies[i].attacking && distance <= 1.5f)
            {
                game->player.health -=
                    game->enemies[i].attackDamage * deltaTime;
            }

            if (game->player.attacking && distance <= 2.0f)
            {
                game->enemies[i].health -= 40.0f * deltaTime;

                if (game->enemies[i].health <= 0.0f)
                {
                    game->enemies[i].health = 0.0f;
                    game->enemies[i].alive = false;
                    game->score += 100;
                }
            }
        }
    }

    if (game->player.health <= 0.0f)
    {
        game->player.health = 0.0f;
        game->player.alive = false;
        game->gameOver = true;
    }

    bool allEnemiesDefeated = true;

    for (int i = 0; i < ENEMY_COUNT; i++)
    {
        if (game->enemies[i].alive)
        {
            allEnemiesDefeated = false;
            break;
        }
    }

    if (allEnemiesDefeated)
    {
        game->victory = true;
    }
}

void DrawGame(Game *game)
{
    BeginDrawing();
    ClearBackground(BLACK);

    Camera3D camera = {0};

    camera.position = (Vector3){
        game->player.position.x + 8.0f,
        10.0f,
        game->player.position.z + 8.0f
    };

    camera.target = game->player.position;
    camera.up = (Vector3){0.0f, 1.0f, 0.0f};
    camera.fovy = 45.0f;
    camera.projection = CAMERA_PERSPECTIVE;

    BeginMode3D(camera);

    DrawDungeon(&game->dungeon);
    DrawPlayer(&game->player);

    for (int i = 0; i < ENEMY_COUNT; i++)
    {
        if (game->enemies[i].alive)
        {
            DrawEnemy(&game->enemies[i]);
        }
    }

    EndMode3D();

    DrawText(
        TextFormat("Health: %.0f", game->player.health),
        20, 20, 25, RED
    );

    DrawText(
        TextFormat("Score: %d", game->score),
        20, 55, 25, GOLD
    );

    DrawText("WASD: Move | SPACE: Attack | R: Restart",
             20, 650, 20, WHITE);

    if (game->gameOver)
    {
        DrawText("GAME OVER - Press R to Restart",
                 250, 300, 30, RED);
    }

    if (game->victory)
    {
        DrawText("DUNGEON CLEARED!",
                 300, 300, 35, GREEN);
        DrawText("Press R to Play Again",
                 330, 350, 20, WHITE);
    }

    EndDrawing();
}
