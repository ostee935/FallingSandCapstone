#include "raylib.h"
#include <cstdint>
#include <vector>
#include "materials.h"
using namespace std;

int main(void)
{
    // --- Initialization ---
    const int scale = 4;
    const int panelWidth = 50;
    const int screenWidth = 800 + panelWidth;
    const int screenHeight = 450;
    const int gridWidth = (screenWidth - panelWidth) / scale;
    const int gridHeight = screenHeight / scale;

    InitWindow(screenWidth, screenHeight, "Capstone");
    SetTargetFPS(60);

    cellGrid grid(gridWidth, gridHeight);

    // Window Settings
    Image image = GenImageColor(gridWidth, gridHeight, RAYWHITE);
    Texture2D texture = LoadTextureFromImage(image);
    Rectangle src = { 0, 0, (float)gridWidth, (float)gridHeight };
    Rectangle dst = { 0, 0, (float)gridWidth * scale, (float)gridHeight * scale };

    cellMaterial current = M_SAND;

    auto buttonRect = [&](int m) {
        return Rectangle{ (float)(screenWidth - panelWidth + 10), (float)(10 + (m - 1) * 40), 30, 30 };
    };

    // --- Main Gameloop --- 
    while (!WindowShouldClose()) {

    // Input
    int gx = GetMouseX() / scale;
    int gy = GetMouseY() / scale;

    for (int m = 0; m < (int)M_COUNT; m++) {
        if (IsMouseButtonPressed(MOUSE_BUTTON_LEFT) && CheckCollisionPointRec(GetMousePosition(), buttonRect(m))) {
            current = (cellMaterial)m;
        }
    }

    // Material Selection
    if (IsKeyPressed(KEY_ONE)) current = M_SAND;
    if (IsKeyPressed(KEY_TWO)) current = M_WATER;
    if (IsKeyPressed(KEY_THREE)) current = M_DUST;
    if (IsKeyPressed(KEY_FOUR)) current = M_WALL;
    if (IsKeyPressed(KEY_FIVE)) current = M_OIL;

    if (IsMouseButtonDown(MOUSE_BUTTON_LEFT)) {
        grid.Set(gx, gy, current);
    }
    if (IsMouseButtonDown(MOUSE_BUTTON_RIGHT)) {
        grid.Set(gx, gy, M_EMPTY);
    }

    // Simulation
    Step(grid);

    // Render Grid
    for (int y=0; y<gridHeight; y++)
        for (int x=0; x<gridWidth; x++) {
            Color c = MATS[(int)grid.Get(x, y)].color;
            ImageDrawPixel(&image, x, y, c);
        }

    // Draw
    BeginDrawing();
        ClearBackground(DARKGRAY);

        UpdateTexture(texture, image.data);
        DrawTexturePro(texture, src, dst, Vector2{0,0}, 0.0f, WHITE);

        // Material selection buttons
        for (int m = 1; m < (int)M_COUNT; m++) {
            Rectangle r = buttonRect(m);
            DrawRectangleRec(r, MATS[m].color);
            if (m == current) DrawRectangleLinesEx(r, 2, BLACK);
        }

        // Cursor outline
        if (grid.inBounds(gx, gy)) {
            DrawRectangleLines(gx * scale, gy * scale, scale, scale, BLACK);
        }

        if (current == M_SAND) DrawText("Selected Sand", 10, 10, 20, BLACK);
        if (current == M_WATER) DrawText("Selected Water", 10, 10, 20, BLACK);
        if (current == M_WALL) DrawText("Selected Wall", 10, 10, 20, BLACK);
        if (current == M_DUST) DrawText("Selected Dust", 10, 10, 20, BLACK);
        if (current == M_OIL) DrawText("Selected Oil", 10, 10, 20, BLACK);
    EndDrawing();
    }

    // --- De-Initialization ---
    UnloadImage(image);
    UnloadTexture(texture);
    CloseWindow();
    return 0;
}