#include "raylib.h"
#include <cstdint>
#include <vector>
#include "materials.h"
using namespace std;

int main(void)
{
    // --- Initialization ---
    const int scale = 4;
    const int screenWidth = 800;
    const int screenHeight = 450;
    const int gridWidth = screenWidth / scale;
    const int gridHeight = screenHeight / scale;

    InitWindow(screenWidth, screenHeight, "Capstone");
    SetTargetFPS(60);

    cellGrid grid(gridWidth, gridHeight);

    // Window Settings
    Image image = GenImageColor(gridWidth, gridHeight, RAYWHITE);
    Texture2D texture = LoadTextureFromImage(image);
    Rectangle src = { 0, 0, (float)gridWidth, (float)gridHeight };
    Rectangle dst = { 0, 0, (float)gridWidth * scale, (float)gridHeight * scale };


    cellMaterial current = cellMaterial::sand;

    // --- Main Gameloop --- 
    while (!WindowShouldClose()) {

    // Input
    int gx = GetMouseX() / scale;
    int gy = GetMouseY() / scale;


    // Material Selection
    if (IsKeyPressed(KEY_ONE)) current = cellMaterial::sand;
    if (IsKeyPressed(KEY_TWO)) current = cellMaterial::water;
    if (IsKeyPressed(KEY_THREE)) current = cellMaterial::dust;
    if (IsKeyPressed(KEY_FOUR)) current = cellMaterial::wall;

    if (IsMouseButtonDown(MOUSE_BUTTON_LEFT)) {
        grid.Set(gx, gy, current);
    }
    if (IsMouseButtonDown(MOUSE_BUTTON_RIGHT)) {
        grid.Set(gx, gy, cellMaterial::empty);
    }

    // Simulation
    grid.Step();

    // Render Grid
    for (int y=0; y<gridHeight; y++)
        for (int x=0; x<gridWidth; x++) {
            Color c = materialColors[(int)grid.Get(x,y)];
            ImageDrawPixel(&image, x, y, c);
        }

    // Draw
    BeginDrawing();
        ClearBackground(DARKGRAY);

        UpdateTexture(texture, image.data);
        DrawTexturePro(texture, src, dst, Vector2{0,0}, 0.0f, WHITE);

        // Cursor outline
        if (grid.inBounds(gx, gy)) {
            DrawRectangleLines(gx * scale, gy * scale, scale, scale, BLACK);
        }

        if (current == cellMaterial::sand) DrawText("Selected Sand", 10, 10, 20, BLACK);
        if (current == cellMaterial::water) DrawText("Selected Water", 10, 10, 20, BLACK);
        if (current == cellMaterial::wall) DrawText("Selected Wall", 10, 10, 20, BLACK);
        if (current == cellMaterial::dust) DrawText("Selected Dust", 10, 10, 20, BLACK);
         
    EndDrawing();
    }

    // --- De-Initialization ---
    UnloadImage(image);
    UnloadTexture(texture);
    CloseWindow();
    return 0;
}