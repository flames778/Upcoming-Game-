
#include "raylib.h"
#include <math.h>
#include "raymath.h"

int main() {
    // Initialization
    const int screenWidth = 1024;
    const int screenHeight = 768;
    InitWindow(screenWidth, screenHeight, "3D Shooter Starter (Raylib)");

    // Camera setup
    Camera camera = { 0 };
    camera.position = (Vector3){ 4.0f, 2.0f, 4.0f };
    camera.target = (Vector3){ 0.0f, 1.0f, 0.0f };
    camera.up = (Vector3){ 0.0f, 1.0f, 0.0f };
    camera.fovy = 60.0f;
    camera.projection = CAMERA_PERSPECTIVE;

    // Player setup
    Vector3 playerPos = { 0.0f, 1.0f, 0.0f };
    float playerSpeed = 0.2f;
    int playerHealth = 100;

    // Enemy setup (placeholder cubes)
    #define MAX_ENEMIES 20
    Vector3 enemyPos[MAX_ENEMIES];
    int enemyHealth[MAX_ENEMIES];
    bool enemyAlive[MAX_ENEMIES];
    for (int i = 0; i < MAX_ENEMIES; i++) {
        float angle = (float)i / MAX_ENEMIES * 2 * PI;
        float radius = 10.0f + (i % 4) * 5.0f;
        enemyPos[i] = (Vector3){ cosf(angle) * radius, 1.0f, sinf(angle) * radius };
        enemyHealth[i] = 50;
        enemyAlive[i] = true;
    }

    // Bullet setup
    Vector3 bulletPos = { 0 };
    Vector3 bulletDir = { 0 };
    bool bulletActive = false;
    float bulletSpeed = 0.6f;

    SetTargetFPS(60);

    // Main game loop
    while (!WindowShouldClose()) {
        // Player movement (WASD)
        Vector3 move = { 0 };
        if (IsKeyDown(KEY_W)) move.z -= playerSpeed;
        if (IsKeyDown(KEY_S)) move.z += playerSpeed;
        if (IsKeyDown(KEY_A)) move.x -= playerSpeed;
        if (IsKeyDown(KEY_D)) move.x += playerSpeed;
        playerPos.x += move.x;
        playerPos.z += move.z;
        camera.position.x += move.x;
        camera.position.z += move.z;
        camera.target.x = playerPos.x;
        camera.target.z = playerPos.z;

        // Shooting (SPACE)
        if (IsKeyPressed(KEY_SPACE) && !bulletActive) {
            bulletPos = playerPos;
            bulletDir = Vector3Subtract(camera.target, camera.position);
            float len = sqrtf(bulletDir.x*bulletDir.x + bulletDir.y*bulletDir.y + bulletDir.z*bulletDir.z);
            bulletDir.x /= len; bulletDir.y /= len; bulletDir.z /= len;
            bulletActive = true;
        }
        if (bulletActive) {
            bulletPos.x += bulletDir.x * bulletSpeed;
            bulletPos.y += bulletDir.y * bulletSpeed;
            bulletPos.z += bulletDir.z * bulletSpeed;
            // Check collision with enemies
            for (int i = 0; i < MAX_ENEMIES; i++) {
                if (enemyAlive[i] &&
                    fabs(bulletPos.x - enemyPos[i].x) < 1.0f &&
                    fabs(bulletPos.y - enemyPos[i].y) < 1.0f &&
                    fabs(bulletPos.z - enemyPos[i].z) < 1.0f) {
                    enemyHealth[i] -= 25;
                    if (enemyHealth[i] <= 0) enemyAlive[i] = false;
                    bulletActive = false;
                }
            }
            // Bullet out of range
            if (fabs(bulletPos.x) > 50 || fabs(bulletPos.z) > 50) bulletActive = false;
        }

        // Enemy AI: move toward player
        for (int i = 0; i < MAX_ENEMIES; i++) {
            if (enemyAlive[i]) {
                Vector3 dir = Vector3Subtract(playerPos, enemyPos[i]);
                float dist = sqrtf(dir.x*dir.x + dir.y*dir.y + dir.z*dir.z);
                if (dist > 1.5f) {
                    enemyPos[i].x += dir.x/dist*0.05f;
                    enemyPos[i].z += dir.z/dist*0.05f;
                } else {
                    playerHealth -= 1;
                }
            }
        }

        // Draw
        BeginDrawing();
        ClearBackground(RAYWHITE);
        BeginMode3D(camera);

        // Draw ground
        DrawPlane((Vector3){0,0,0}, (Vector2){40,40}, LIGHTGRAY);

        // Draw player (cube placeholder)
        DrawCube(playerPos, 1.0f, 2.0f, 1.0f, BLUE);

        // Draw enemies
        for (int i = 0; i < MAX_ENEMIES; i++) {
            if (enemyAlive[i]) {
                DrawCube(enemyPos[i], 1.0f, 2.0f, 1.0f, RED);
            }
        }

        // Draw bullet
        if (bulletActive) {
            DrawSphere(bulletPos, 0.2f, BLACK);
        }

        EndMode3D();

        // UI
        DrawText("3D Shooter Starter (Raylib)", 10, 10, 20, DARKGRAY);
        DrawText(TextFormat("Player Health: %d", playerHealth), 10, 40, 18, GREEN);
        DrawText("WASD to move, SPACE to shoot", 10, 70, 18, GRAY);

        EndDrawing();
    }

    // De-Initialization
    CloseWindow();
    return 0;
}
