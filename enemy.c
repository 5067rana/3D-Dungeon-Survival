
#include "enemy.h"
#include <math.h>

void InitEnemy(Enemy *enemy, Vector3 spawnPosition)
{
    enemy->position = spawnPosition;

    enemy->health = 100.0f;
    enemy->maxHealth = 100.0f;

    enemy->speed = 2.0f;
    enemy->attackDamage = 10.0f;

    enemy->attackCooldown = 1.5f;
    enemy->attackTimer = 0.0f;

    enemy->animationTimer = 0.0f;

    enemy->alive = true;
    enemy->attacking = false;
}

void UpdateEnemy(Enemy *enemy, Vector3 playerPosition, float deltaTime)
{
    if (!enemy->alive)
        return;

    float dx = playerPosition.x - enemy->position.x;
    float dz = playerPosition.z - enemy->position.z;

    float distance = sqrtf(dx * dx + dz * dz);

    enemy->animationTimer += deltaTime * 6.0f;

    if (enemy->attackTimer > 0.0f)
    {
        enemy->attackTimer -= deltaTime;
    }

    if (distance > 1.5f)
    {
        enemy->attacking = false;

        if (distance > 0.0f)
        {
            enemy->position.x +=
                (dx / distance) * enemy->speed * deltaTime;

            enemy->position.z +=
                (dz / distance) * enemy->speed * deltaTime;
        }
    }
    else
    {
        enemy->attacking = true;
    }

    if (enemy->health <= 0.0f)
    {
        enemy->health = 0.0f;
        enemy->alive = false;
        enemy->attacking = false;
    }
}

void DrawEnemy(Enemy *enemy)
{
    if (!enemy->alive)
        return;

    float bob = sinf(enemy->animationTimer) * 0.08f;

    Vector3 bodyPosition = {
        enemy->position.x,
        enemy->position.y + bob,
        enemy->position.z
    };

    // Goblin body
    DrawCube(bodyPosition, 1.2f, 2.0f, 1.2f, GREEN);

    DrawCubeWires(bodyPosition, 1.2f, 2.0f, 1.2f, DARKGREEN);

    // Goblin head
    DrawSphere(
        (Vector3){
            enemy->position.x,
            enemy->position.y + 1.3f + bob,
            enemy->position.z
        },
        0.4f,
        LIME
    );

    // Goblin eyes
    DrawSphere(
        (Vector3){
            enemy->position.x - 0.15f,
            enemy->position.y + 1.4f + bob,
            enemy->position.z - 0.32f
        },
        0.06f,
        RED
    );

    DrawSphere(
        (Vector3){
            enemy->position.x + 0.15f,
            enemy->position.y + 1.4f + bob,
            enemy->position.z - 0.32f
        },
        0.06f,
        RED
    );

    // Enemy health bar
    DrawCube(
        (Vector3){
            enemy->position.x,
            enemy->position.y + 2.0f,
            enemy->position.z
        },
        1.5f * (enemy->health / enemy->maxHealth),
        0.12f,
        0.12f,
        RED
    );
}
