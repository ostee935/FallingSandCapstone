#include "raylib.h"
#include "grid.h"
#include "materials.h"
#include "simulation.h"
#include <cstdint>
#include <vector>
using namespace std;

int main(void)
{
    // --- Initialization ---
    const int scale = 5;
    const int panelWidth = 50;
    const int screenWidth = 1000 + panelWidth ;
    const int screenHeight = 600;
    const int gridWidth = (screenWidth - panelWidth) / scale;
    const int gridHeight = screenHeight / scale;

    InitWindow(screenWidth, screenHeight, "Capstone");
    SetTargetFPS(60);

    cellGrid grid(gridWidth, gridHeight);

    // Window Settings and defaults
    Image image = GenImageColor(gridWidth, gridHeight, DARKGRAY);
    Texture2D texture = LoadTextureFromImage(image);
    Rectangle src = { 0, 0, (float)gridWidth, (float)gridHeight };
    Rectangle dst = { 0, 0, (float)gridWidth * scale, (float)gridHeight * scale };

    cellMaterial current = M_SAND;
    int brushSize = 1;

    // Buttons
    auto buttonRect = [&](int m) {
        return Rectangle{ (float)(screenWidth - panelWidth + 10), (float)(10 + (m - 1) * 40), 30, 30 };
    };
    auto brushRect = [&](int i) {
    return Rectangle{ (float)(screenWidth - panelWidth + 10), (float)(screenHeight - 40 * (3 - i)), 30, 30 };
    };

    // --- Main Gameloop --- 
    while (!WindowShouldClose()) {

    // -- Input --
    int gx = GetMouseX() / scale;
    int gy = GetMouseY() / scale;

    for (int m = 0; m < (int)M_COUNT; m++) {
        if (IsMouseButtonPressed(MOUSE_BUTTON_LEFT) && CheckCollisionPointRec(GetMousePosition(), buttonRect(m))) {
            current = (cellMaterial)m;
        }
    }
    for (int i = 0; i < 3; i++)
        if (IsMouseButtonPressed(MOUSE_BUTTON_LEFT) && CheckCollisionPointRec(GetMousePosition(), brushRect(i)))
            brushSize = i + 1;

    if (gx < gridWidth) {     // blocks painting when the mouse is over the panel
    int off = brushSize / 2;
    for (int dy = -off; dy < brushSize - off; dy++)
        for (int dx = -off; dx < brushSize - off; dx++) {
            if (IsMouseButtonDown(MOUSE_BUTTON_LEFT))  grid.Set(gx + dx, gy + dy, current);
            if (IsMouseButtonDown(MOUSE_BUTTON_RIGHT)) grid.Set(gx + dx, gy + dy, M_EMPTY);
        }
    }

    // -- Simulation --
    Step(grid);

    // Render Grid
    for (int y=0; y<gridHeight; y++)
        for (int x=0; x<gridWidth; x++) {
            Color c = MATS[(int)grid.Get(x, y)].color;
            ImageDrawPixel(&image, x, y, c);
        }

    // -- Draw --
    BeginDrawing();
        ClearBackground(RAYWHITE);

        UpdateTexture(texture, image.data);
        DrawTexturePro(texture, src, dst, Vector2{0,0}, 0.0f, RAYWHITE);

        // Material selection and brush size buttons
        for (int m = 1; m < (int)M_COUNT; m++) {
            Rectangle r = buttonRect(m);
            DrawRectangleRec(r, MATS[m].color);
            if (m == current) DrawRectangleLinesEx(r, 2, BLACK);
        }
        for (int i = 0; i < 3; i++) {
            Rectangle r = brushRect(i);
            DrawRectangleRec(r, RAYWHITE);
            DrawText(TextFormat("%dx", i + 1, i + 1), (int)r.x + 4, (int)r.y + 11, 14, BLACK);
            if (i + 1 == brushSize) DrawRectangleLinesEx(r, 2, BLACK);
        }
        DrawText(TextFormat("Selected %s", MATS[(int)current].name), 10, 10, 20, RAYWHITE);

        // Cursor outline
        int off = brushSize / 2;
        if (grid.inBounds(gx, gy)) {
            DrawRectangleLines((gx - off) * scale, (gy - off) * scale, brushSize * scale, brushSize * scale, BLACK);
        }

    EndDrawing();
    }

    // --- De-Initialization ---
    UnloadImage(image);
    UnloadTexture(texture);
    CloseWindow();
    return 0;
}