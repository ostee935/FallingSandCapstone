#pragma once
#include "materials.h"
#include <vector>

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