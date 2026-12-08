#include "raylib.h"
#include "simulation.h"
#include "materials.h"

// Physics logic for flags
void updateCell(cellGrid& g, int x, int y) {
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

void Step(cellGrid& g) {
    g.scanLR = !g.scanLR;
    g.clearUpdated();
    for (int y = g.Height() - 1; y >= 0; y--) {
        for (int i = 0; i < g.Width(); i++) {
            int x = g.scanLR ? i : g.Width() - 1 - i;
            if (!g.isUpdated(x, y)) updateCell(g, x, y);
        }
    }
}