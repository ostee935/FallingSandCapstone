#pragma once
#include "raylib.h"
#include <cstdint>
#include <vector>
using namespace std;

// List of material types
enum class cellMaterial : uint8_t {
    empty,
    wall,
    sand,
    dust,
    water,

    // last member can be used for total material #
    count
};

inline const Color materialColors[(int)cellMaterial::count] = {
    RAYWHITE,
    BLACK,
    BEIGE,
    LIGHTGRAY,
    BLUE
};

struct Cell {
    cellMaterial type = cellMaterial::empty;
    bool updated = false;
};

class cellGrid {
public:
    cellGrid(int w, int h) : width(w), height(h), cells(w * h) {}

    bool scanLR = true;

    bool inBounds(int x, int y) const {
        return x >= 0 && x < width && y >= 0 && y < height;
    }

    cellMaterial Get(int x, int y) const {
        if (!inBounds(x, y)) return cellMaterial::wall;
		return cells[y * width + x].type;
    }

    void Set(int x, int y, cellMaterial m) {
        if (!inBounds(x, y)) return;
        cells[y * width + x].type = m;
    }

    // Gravity/Settling logic for each material
    // copies for now, should move into a new file
    void Step() {
        scanLR = !scanLR;
        for (Cell& c : cells) c.updated = false;
        for (int y = height - 1; y >= 0; y--) {
            for (int i = 0; i < width; i++) {
                int x = scanLR ? i : width - 1 - i;

                // Sand
                if (Get(x, y) == cellMaterial::sand) {
                    // Check each side and the diagonal below it
                    bool dLeftOpen = (Get(x - 1, y + 1) == cellMaterial::empty) && (Get(x - 1, y) == cellMaterial::empty);
                    bool dRightOpen = (Get(x + 1, y + 1) == cellMaterial::empty) && (Get(x + 1, y) == cellMaterial::empty);
                    int dx = 0, dy = 0;
                    
                    // falls down if the bottom is empty,
                    // pick a random side to fall into if both are open, otherwise fall into the open side
                    if (Get(x, y + 1) == cellMaterial::empty) dy = 1;
                    else if (dLeftOpen && dRightOpen) {dx = GetRandomValue(0,1) * 2 - 1; dy = 1;}
                    else if (dRightOpen) {dx = 1; dy = 1;}
                    else if (dLeftOpen) {dx = -1; dy = 1;}

                    if (dx != 0 || dy != 0) {
                        Set(x, y, cellMaterial::empty);
                        Set(x + dx, y + dy, cellMaterial::sand);
                    }
                }

                // Water (modified copy of sand for now)
                if (Get(x, y) == cellMaterial::water) {
                    // updated flag keeps things from moving twice per frame (moving into the next position to be scanned)
                    if (cells[y * width + x].updated) continue;

                    // Check each side and the diagonal below it, seperately
                    bool lOpen = Get(x - 1, y) == cellMaterial::empty;
                    bool rOpen = Get(x + 1, y) == cellMaterial::empty;
                    bool dLeftOpen = (Get(x - 1, y + 1) == cellMaterial::empty);
                    bool dRightOpen = (Get(x + 1, y + 1) == cellMaterial::empty);
                    int dx = 0, dy = 0;

                    // move into open diagonals
                    if (Get(x, y + 1) == cellMaterial::empty) dy = 1;
                    else if (dLeftOpen && dRightOpen) { dx = GetRandomValue(0,1) * 2 - 1; dy = 1;}
                    else if (dRightOpen) {dx = 1; dy = 1;}
                    else if (dLeftOpen) {dx = -1; dy = 1;}

                    // slide on flat ground
                    else if (lOpen && rOpen) dx = GetRandomValue(0,1) * 2 - 1;
                    else if (rOpen) dx = 1;
                    else if (lOpen) dx = -1;

                    if (dx != 0 || dy != 0) {
                        Set(x, y, cellMaterial::empty);
                        Set(x + dx, y + dy, cellMaterial::water);
                        cells[(y + dy) * width + (x + dx)].updated = true;
                    }
                }

                // Dust (also sand copy, moves midair)
                if (Get(x, y) == cellMaterial::dust) {
                    // Check each side and the diagonal below it
                    bool dLeftOpen = (Get(x - 1, y + 1) == cellMaterial::empty) && (Get(x - 1, y) == cellMaterial::empty);
                    bool dRightOpen = (Get(x + 1, y + 1) == cellMaterial::empty) && (Get(x + 1, y) == cellMaterial::empty);
                    int dx = 0, dy = 0;

                    // dx and dy movement being seperate if/else chains allows dust to drift midair
                    if (Get(x, y + 1) == cellMaterial::empty) dy = 1;
                    
                    if (dLeftOpen && dRightOpen) dx = GetRandomValue(0,1) * 2 - 1;
                    else if (dRightOpen) dx = 1;
                    else if (dLeftOpen) dx = -1;

                    if (dx != 0 || dy != 0) {
                        Set(x, y, cellMaterial::empty);
                        Set(x + dx, y + dy, cellMaterial::dust);
                    }
                }
            }
        }
    }

    int Width() const { return width; }
    int Height() const { return height; }

private:
    int width, height;
    vector<Cell> cells;
};