
#include "player.h"
#include <math.h>

void InitPlayer(Player *player)
{
    player->position = (Vector3){15.0f, 0.0f, 15.0f};
    player->velocity = (Vector3){0.0f, 0.0f, 0.0f};

    player->speed = 5.0f;

    player->health = 100.0f;
    player->maxHealth = 100.0f;

    player->stamina = 100.0f;
    player->maxStamina = 100.0f;

    player->alive = true;
    player->attacking = false;

    player->attackTimer = 0.0f;
    player->animationTimer = 0.0f;
}

void UpdatePlayer(Player *player, float deltaTime)
{
    if (!player->alive)
        return;

    player->animationTimer += deltaTime;

    player->velocity = (Vector3){0.0f, 0.0f, 0.0f};

    if (IsKeyDown(KEY_W))
        player->velocity.z -= 1.0f;

    if (IsKeyDown(KEY_S))
        player->velocity.z += 1.0f;

    if (IsKeyDown(KEY_A))
        player->velocity.x -= 1.0f;

    if (IsKeyDown(KEY_D))
        player->velocity.x += 1.0f;

    float length = sqrtf(
        player->velocity.x * player->velocity.x +
        player->velocity.z * player->velocity.z
    );

    if (length > 0.0f)
    {
        player->velocity.x /= length;
        player->velocity.z /= length;
    }

    player->position.x +=
        player->velocity.x * player->speed * deltaTime;

    player->position.z +=
        player->velocity.z * player->speed * deltaTime;

    if (player->position.x < 1.0f)
        player->position.x = 1.0f;

    if (player->position.x > 27.0f)
        player->position.x = 27.0f;

    if (player->position.z < 1.0f)
        player->position.z = 1.0f;

    if (player->position.z > 27.0f)
        player->position.z = 27.0f;

    if (IsKeyPressed(KEY_SPACE) && player->stamina >= 10.0f)
    {
        player->attacking = true;
        player->attackTimer = 0.25f;
        player->stamina -= 10.0f;
    }

    if (player->attackTimer > 0.0f)
    {
        player->attackTimer -= deltaTime;
    }
    else
    {
        player->attacking = false;
    }

    if (!player->attacking && player->stamina < player->maxStamina)
    {
        player->stamina += 20.0f * deltaTime;

        if (player->stamina > player->maxStamina)
            player->stamina = player->maxStamina;
    }

    if (player->health <= 0.0f)
    {
        player->health = 0.0f;
        player->alive = false;
    }
}

void DrawPlayer(Player *player)
{
    float bob = sinf(player->animationTimer * 8.0f) * 0.08f;

    Vector3 bodyPosition = {
        player->position.x,
        1.0f + bob,
        player->position.z
    };

    Vector3 headPosition = {
        player->position.x,
        2.0f + bob,
        player->position.z
    };

    DrawCube(bodyPosition, 0.8f, 1.2f, 0.5f, BLUE);
    DrawCubeWires(bodyPosition, 0.8f, 1.2f, 0.5f, DARKBLUE);

    DrawSphere(headPosition, 0.35f, BEIGE);

    if (player->attacking)
    {
        Vector3 swordPosition = {
            player->position.x + 0.7f,
            1.0f + bob,
            player->position.z
        };

        DrawCube(swordPosition, 1.0f, 0.12f, 0.15f, LIGHTGRAY);
    }
}

