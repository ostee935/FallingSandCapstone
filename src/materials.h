#pragma once
#include "raylib.h"
#include <cstdint>
#include <vector>

// List of material types
enum cellMaterial : uint8_t {
    M_EMPTY,
    M_WALL,
    M_SAND,
    M_DUST,
    M_WATER,
    M_OIL,

    // last member can be used for total material #
    M_COUNT
};

// Flags for material properties
enum materialFlags : uint8_t {
    F_NONE = 0,
    F_FALL = 1 << 0,                // Tries to fall straight down
    F_DIAGONAL = 1 << 1,            // Slides down diagonally if open
    F_SIDEWAYS = 1 << 2,            // Spreads across flat ground if open
    F_DRIFT = 1 << 3                // Drifts sideways if falling
};

struct materialProperties {
    const char* name;
    Color color;
    uint8_t flags;
    float density;
};

// Assigns name, color, flags and density to each material
inline const materialProperties MATS[(int)M_COUNT] = {
    { "empty",  RAYWHITE,   0, 0 },
    { "wall",   BLACK,      0, 999 },
    { "sand",   BEIGE,      F_FALL | F_DIAGONAL, 2 },
    { "dust",   LIGHTGRAY,  F_DRIFT | F_DIAGONAL, 0.5 },
    { "water",  BLUE,       F_FALL | F_DIAGONAL | F_SIDEWAYS, 1 },
    { "oil",    GOLD,     F_FALL | F_DIAGONAL | F_SIDEWAYS, 0.8 }
};

struct Cell {
    cellMaterial type = M_EMPTY;
    bool updated = false;
};

class cellGrid {
public:
    cellGrid(int w, int h) : width(w), height(h), cells(w * h) {}
    bool scanLR = true;

    bool inBounds(int x, int y) const {
        return x >= 0 && x < width && y >= 0 && y < height;
    }
    bool isUpdated(int x, int y) const {
        if (!inBounds(x, y)) return false;
        return cells[y * width + x].updated;
    }

    void markUpdated(int x, int y, bool u) {
        if (!inBounds(x, y)) return;
        cells[y * width + x].updated = u;
    }
    void clearUpdated() {
        for (Cell& c : cells) c.updated = false;
    }

    // Get() and Set()
    cellMaterial Get(int x, int y) const {
        if (!inBounds(x, y)) return M_WALL;
		return cells[y * width + x].type;
    }
    void Set(int x, int y, cellMaterial m) {
        if (!inBounds(x, y)) return;
        cells[y * width + x].type = m;
    }

    int Width() const { return width; }
    int Height() const { return height; }

private:
    int width, height;
    std::vector<Cell> cells;
};

// Physics logic for flags
inline void updateCell(cellGrid& g, int x, int y) {
    cellMaterial self = g.Get(x, y);
    uint8_t f = MATS[(int)self].flags;
    if (f == 0) return; // Do nothing on wall, empty etc

    // 3x3 neighborhood
    cellMaterial n[3][3];
    for (int dy = -1; dy <= 1; dy++) {
        for (int dx = -1; dx <= 1; dx++) {
            n[dy + 1][dx + 1] = g.Get(x + dx, y + dy);
        }
    }
    auto open = [&](int dx, int dy) { return g.inBounds(x + dx, y + dy) && n[dy + 1][dx + 1] == M_EMPTY; };
    auto canEnter = [&](int dx, int dy) {
        return MATS[(int)n[dy + 1][dx + 1]].density < MATS[(int)self].density;
    };

    int r = GetRandomValue(0, 1) * 2 - 1; // either 1 or -1

    // Allow moves if the material has the right flag and the target is open
    bool down = (f & F_FALL) && open(0, 1);
    bool dl = (f & F_DIAGONAL) && canEnter(-1, 1) && canEnter(-1, 0);
    bool dr = (f & F_DIAGONAL) && canEnter(1, 1) && canEnter(1, 0);
    bool sl = (f & F_SIDEWAYS) && open(-1, 0);
    bool sr = (f & F_SIDEWAYS) && open(1, 0);
    // A second check for falling that runs AFTER diagonal checks, so lighter materials can drift and still settle
    bool down2 = (f & F_DRIFT) && open(0, 1);

    int dx = 0, dy = 0;
    if (down) dy = 1;
    else if (dl && dr)  { dx = r; dy = 1; }
    else if (dl)        { dx = -1; dy = 1; }
    else if (dr)        { dx = 1; dy = 1; }
    else if (sl && sr)  { dx = r; }
    else if (sl)        { dx = -1; }
    else if (sr)        { dx = 1; }
    else if (down2)     { dy = 1; }

    if (dx != 0 || dy != 0) {
        cellMaterial target = g.Get(x + dx, y + dy);
        g.Set(x, y, target);
        g.Set(x + dx, y + dy, self);
        g.markUpdated(x + dx, y + dy, true);
        g.markUpdated(x, y, true);
    }
}

inline void Step(cellGrid& g) {
    g.scanLR = !g.scanLR;
    g.clearUpdated();
    for (int y = g.Height() - 1; y >= 0; y--) {
        for (int i = 0; i < g.Width(); i++) {
            int x = g.scanLR ? i : g.Width() - 1 - i;
            if (!g.isUpdated(x, y)) updateCell(g, x, y);
        }
    }
}