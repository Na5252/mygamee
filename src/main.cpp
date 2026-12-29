#include "raylib.h"
#include <math.h>

const int WIDTH = 800;
const int HEIGHT = 450;

Texture2D slimeImage;

int gameState = 0; // 0 menu, 1 playing, 2 game over, 3 ending
int level = 1;
int health = 100;
int pathChoice = 0;

Vector2 player = {100, 250};
Vector2 cube = {650, 220};
Vector2 key = {620, 350};

bool hasKey = false;
float damageTimer = 0;
float cubeSpeed = 90;

Rectangle plants[5] = {
    {190, 130, 30, 35},
    {350, 270, 30, 35},
    {520, 120, 30, 35},
    {650, 260, 30, 35},
    {430, 370, 30, 35}
};

// SECTION 1: SMALL GAME FUNCTIONS

void DrawSlime(Vector2 position)
{
    Rectangle source = {0, 0, (float)slimeImage.width, (float)slimeImage.height};
    Rectangle dest = {position.x - 28, position.y - 22, 56, 44};
    DrawTexturePro(slimeImage, source, dest, {0, 0}, 0, WHITE);
}

void DrawNightSky(void)
{
    ClearBackground((Color){28, 27, 55, 255});
    DrawCircle(690, 75, 34, (Color){245, 232, 190, 255});
    DrawCircle(704, 65, 30, (Color){28, 27, 55, 255});

    DrawCircle(90, 75, 3, WHITE);
    DrawCircle(230, 115, 2, WHITE);
    DrawCircle(410, 55, 3, WHITE);
    DrawCircle(550, 125, 2, WHITE);
    DrawCircle(755, 175, 3, WHITE);

    DrawCircle(150, 380, 20, (Color){48, 55, 83, 255});
    DrawCircle(175, 380, 24, (Color){48, 55, 83, 255});
    DrawCircle(200, 380, 18, (Color){48, 55, 83, 255});
}

void DrawPlant(Rectangle plant)
{
    // A simple glowing flower plant.
    DrawRectangle((int)(plant.x + 13), (int)(plant.y + 17), 5, 18, DARKGREEN);
    DrawCircle((int)(plant.x + 8), (int)(plant.y + 22), 7, GREEN);
    DrawCircle((int)(plant.x + 22), (int)(plant.y + 22), 7, LIME);
    DrawCircle((int)(plant.x + 15), (int)(plant.y + 9), 8, (Color){180, 150, 255, 255});
    DrawCircle((int)(plant.x + 15), (int)(plant.y + 9), 3, YELLOW);
}

void ResetGame(void)
{
    gameState = 1;
    level = 1;
    health = 100;
    pathChoice = 0;
    player = (Vector2){100, 250};
    cube = (Vector2){650, 220};
    key = (Vector2){620, 350};
    hasKey = false;
    damageTimer = 0;
    cubeSpeed = 90;
}

void MovePlayer(float dt)
{
    float speed = 190;

    if (IsKeyDown(KEY_RIGHT) || IsKeyDown(KEY_D)) player.x += speed * dt;
    if (IsKeyDown(KEY_LEFT) || IsKeyDown(KEY_A)) player.x -= speed * dt;
    if (IsKeyDown(KEY_UP) || IsKeyDown(KEY_W)) player.y -= speed * dt;
    if (IsKeyDown(KEY_DOWN) || IsKeyDown(KEY_S)) player.y += speed * dt;

    if (player.x < 25) player.x = 25;
    if (player.x > WIDTH - 25) player.x = WIDTH - 25;
    if (player.y < 75) player.y = 75;
    if (player.y > HEIGHT - 25) player.y = HEIGHT - 25;
}

// SECTION 2: LEVEL 1 - CHOOSE A PATH

void UpdateLevel1(void)
{
    if (IsKeyPressed(KEY_ONE))
    {
        pathChoice = 1;
        health = 100;
        level = 2;
        player = (Vector2){70, 90};
    }

    if (IsKeyPressed(KEY_TWO))
    {
        pathChoice = 2;
        health = 80;
        level = 2;
        player = (Vector2){70, 90};
    }
}

void DrawLevel1(void)
{
    DrawNightSky();
    DrawText("LEVEL 1: TWO PATHS", 275, 25, 25, WHITE);
    DrawText("You find two paths under the moon.", 210, 100, 20, LIGHTGRAY);

    // Two simple paths.
    DrawRectangle(90, 205, 250, 95, (Color){75, 65, 90, 255});
    DrawRectangle(460, 205, 250, 95, (Color){75, 65, 90, 255});
    DrawText("1. THE QUIET PATH", 115, 235, 19, WHITE);
    DrawText("2. THE DARK PATH", 490, 235, 19, WHITE);
    DrawText("Press 1 or 2 to choose", 285, 355, 20, YELLOW);

    DrawCircle(215, 180, 7, (Color){210, 190, 255, 255});
    DrawCircle(585, 180, 7, (Color){210, 190, 255, 255});
}

// SECTION 3: LEVEL 2 - THE GARDEN

void UpdateLevel2(float dt)
{
    MovePlayer(dt);

    if (damageTimer > 0) damageTimer -= dt;

    // Touching a flower takes a little health.
    for (int i = 0; i < 5; i++)
    {
        if (CheckCollisionCircleRec(player, 13, plants[i]) && damageTimer <= 0)
        {
            health -= 5;
            damageTimer = 1.0f;
        }
    }

    if (!hasKey && CheckCollisionCircles(player, 13, key, 10))
    {
        hasKey = true;
    }

    if (health <= 0) gameState = 2;

    if (hasKey && player.x > 735 && player.y > 340)
    {
        level = 3;
        player = (Vector2){70, 220};
        cube = (Vector2){700, 220};
        damageTimer = 0;
    }
}

void DrawLevel2(void)
{
    DrawNightSky();
    DrawRectangle(0, 50, WIDTH, 400, (Color){39, 58, 52, 255});
    DrawText("LEVEL 2: THE MOON GARDEN", 225, 15, 23, WHITE);

    // Soft bushes and small stars.
    for (int i = 0; i < 7; i++)
    {
        int x = 35 + i * 115;
        DrawCircle(x, 420, 28, (Color){28, 48, 45, 255});
        DrawCircle(x + 22, 420, 22, (Color){35, 57, 51, 255});
    }

    for (int i = 0; i < 5; i++) DrawPlant(plants[i]);

    if (!hasKey)
    {
        DrawCircleV(key, 9, GOLD);
        DrawText("KEY", (int)key.x - 14, (int)key.y - 28, 14, WHITE);
    }

    DrawRectangle(735, 345, 50, 70, (Color){190, 160, 220, 255});
    DrawText("EXIT", 738, 325, 15, WHITE);
    DrawSlime(player);

    DrawText(TextFormat("HEALTH: %d", health), 20, 20, 18, WHITE);
    DrawText("Find the key, then reach the exit!", 20, 425, 16, YELLOW);
}

// SECTION 4: LEVEL 3, MENU AND MAIN

void UpdateLevel3(float dt)
{
    MovePlayer(dt);

    float dx = player.x - cube.x;
    float dy = player.y - cube.y;
    float distance = sqrtf(dx * dx + dy * dy);

    if (distance > 1)
    {
        cube.x += dx / distance * cubeSpeed * dt;
        cube.y += dy / distance * cubeSpeed * dt;
    }

    if (damageTimer > 0) damageTimer -= dt;

    if (CheckCollisionCircleRec(player, 14, (Rectangle){cube.x - 22, cube.y - 22, 44, 44}) && damageTimer <= 0)
    {
        health -= 10;
        damageTimer = 1;
    }

    if (health <= 0) gameState = 2;

    if (player.x > 745 && player.y > 175 && player.y < 280)
    {
        gameState = 3;
    }
}

void DrawLevel3(void)
{
    DrawNightSky();
    DrawText("LEVEL 3: RUN!", 330, 20, 25, WHITE);
    DrawText("The gelatinous cube is chasing you!", 215, 55, 18, LIGHTGRAY);

    // Gelatinous cube monster.
    DrawRectangle((int)cube.x - 24, (int)cube.y - 24, 48, 48, (Color){135, 105, 220, 210});
    DrawRectangleLines((int)cube.x - 24, (int)cube.y - 24, 48, 48, (Color){220, 205, 255, 255});
    DrawCircle((int)cube.x - 9, (int)cube.y - 4, 4, DARKPURPLE);
    DrawCircle((int)cube.x + 9, (int)cube.y - 4, 4, DARKPURPLE);

    DrawRectangle(750, 175, 35, 100, GOLD);
    DrawText("HOME", 745, 150, 16, WHITE);
    DrawSlime(player);
    DrawText(TextFormat("HEALTH: %d", health), 20, 20, 18, WHITE);
}

void DrawMenu(void)
{
    DrawNightSky();
    DrawText("LITTLE MOON", 270, 110, 42, WHITE);
    DrawText("THE JOURNEY HOME", 290, 165, 20, LIGHTGRAY);
    DrawText("PRESS ENTER TO START", 265, 290, 22, YELLOW);
    DrawSlime((Vector2){400, 245});
}

int main(void)
{
    InitWindow(WIDTH, HEIGHT, "Little Moon");
    SetTargetFPS(60);
    slimeImage = LoadTexture("little_moon_slime.png");

    while (!WindowShouldClose())
    {
        float dt = GetFrameTime();

        if (gameState == 0 && IsKeyPressed(KEY_ENTER)) ResetGame();
        else if (gameState == 1)
        {
            if (level == 1) UpdateLevel1();
            else if (level == 2) UpdateLevel2(dt);
            else if (level == 3) UpdateLevel3(dt);
        }
        else if (gameState == 2 && IsKeyPressed(KEY_R)) ResetGame();
        else if (gameState == 3 && IsKeyPressed(KEY_ENTER)) gameState = 0;

        BeginDrawing();

        if (gameState == 0) DrawMenu();
        else if (gameState == 1)
        {
            if (level == 1) DrawLevel1();
            else if (level == 2) DrawLevel2();
            else if (level == 3) DrawLevel3();
        }
        else if (gameState == 2)
        {
            DrawNightSky();
            DrawText("GAME OVER", 310, 150, 40, RED);
            DrawText("Press R to try again", 290, 230, 20, WHITE);
        }
        else if (gameState == 3)
        {
            DrawNightSky();
            DrawText("LITTLE MOON IS HOME", 210, 160, 30, GOLD);
            DrawText("Press ENTER for the menu", 270, 230, 20, WHITE);
        }

        EndDrawing();
    }

    UnloadTexture(slime.png);
    CloseWindow();
    return 0;
}