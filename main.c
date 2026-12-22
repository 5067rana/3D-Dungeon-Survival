
#include "raylib.h"

int main(void)
{
    const int screenWidth = 1000;
    const int screenHeight = 700;

    InitWindow(screenWidth, screenHeight, "Dungeon Survival 3D");
    SetTargetFPS(60);

    // 3D camera
    Camera3D camera = { 0 };
    camera.position = (Vector3){ 8.0f, 8.0f, 8.0f };
    camera.target = (Vector3){ 0.0f, 1.0f, 0.0f };
    camera.up = (Vector3){ 0.0f, 1.0f, 0.0f };
    camera.fovy = 45.0f;
    camera.projection = CAMERA_PERSPECTIVE;

    // Player
    Vector3 playerPosition = { 0.0f, 1.0f, 0.0f };
    float playerSpeed = 4.0f;

    // Dungeon floor
    Vector3 floorSize = { 20.0f, 0.5f, 20.0f };

    while (!WindowShouldClose())
    {
        float deltaTime = GetFrameTime();

        // Player movement
        if (IsKeyDown(KEY_W)) playerPosition.z -= playerSpeed * deltaTime;
        if (IsKeyDown(KEY_S)) playerPosition.z += playerSpeed * deltaTime;
        if (IsKeyDown(KEY_A)) playerPosition.x -= playerSpeed * deltaTime;
        if (IsKeyDown(KEY_D)) playerPosition.x += playerSpeed * deltaTime;

        // Camera follows player
        camera.target = playerPosition;
        camera.position = (Vector3){
            playerPosition.x + 8.0f,
            playerPosition.y + 8.0f,
            playerPosition.z + 8.0f
        };

        BeginDrawing();

        ClearBackground(BLACK);

        BeginMode3D(camera);

        // Dungeon floor
        DrawCube(
            (Vector3){ 0.0f, -0.25f, 0.0f },
            floorSize.x,
            floorSize.y,
            floorSize.z,
            DARKGRAY
        );

        // Dungeon walls
        DrawCube((Vector3){ 0.0f, 2.0f, -10.0f },
                 20.0f, 4.0f, 1.0f, GRAY);

        DrawCube((Vector3){ -10.0f, 2.0f, 0.0f },
                 1.0f, 4.0f, 20.0f, GRAY);

        DrawCube((Vector3){ 10.0f, 2.0f, 0.0f },
                 1.0f, 4.0f, 20.0f, GRAY);

        DrawCube((Vector3){ 0.0f, 2.0f, 10.0f },
                 20.0f, 4.0f, 1.0f, GRAY);

        // Player character prototype
        DrawCube(playerPosition, 1.0f, 2.0f, 1.0f, BLUE);
        DrawCubeWires(playerPosition, 1.0f, 2.0f, 1.0f, SKYBLUE);

        // Torch light effect prototype
        DrawSphere((Vector3){ 4.0f, 1.5f, 4.0f },
                   0.5f, ORANGE);

        EndMode3D();

        DrawText("DUNGEON SURVIVAL 3D", 20, 20, 30, GOLD);
        DrawText("WASD: Move Player", 20, 60, 20, WHITE);
        DrawText("ESC: Exit Game", 20, 90, 20, WHITE);

        DrawFPS(900, 20);

        EndDrawing();
    }

    CloseWindow();

    return 0;
}
