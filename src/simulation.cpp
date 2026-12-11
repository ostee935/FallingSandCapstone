#include "raylib.h"
#include "simulation.h"
#include "materials.h"

// Physics logic for flags
void updateCell(cellGrid& g, int x, int y) {
    cellMaterial self = g.Get(x, y);
    uint8_t f = MATS[(int)self].flags;
    if (f == 0) return;

    // 3x3 neighborhood
    cellMaterial n[3][3];
    for (int dy = -1; dy <= 1; dy++) {
        for (int dx = -1; dx <= 1; dx++) {
            n[dy + 1][dx + 1] = g.Get(x + dx, y + dy);
        }
    }
    auto wall = [&](int dx, int dy) { return n[dy + 1][dx + 1] == M_WALL; };
    auto canEnter = [&](int dx, int dy) {
        cellMaterial t = n[dy + 1][dx + 1];
        return MATS[(int)n[dy + 1][dx + 1]].density < MATS[(int)self].density;
    };

    int r = GetRandomValue(0, 1) * 2 - 1; // either 1 or -1
    int vdir = (f & F_GAS) ? -1 : 1; 

    // Condensation
    const materialProperties& p = MATS[(int)self];
    if (p.chance > 0 && GetRandomValue(0, p.chance - 1) == 0) {
        g.Set(x, y, p.becomes);
        g.markUpdated(x, y, true);
        return;
    }
    
    // Allow moves if the material has the right flag and the target is open
    bool down = (f & F_FALL) && canEnter(0, vdir);
    bool dl = (f & F_DIAGONAL) && canEnter(-1, vdir) && !wall(-1, 0);
    bool dr = (f & F_DIAGONAL) && canEnter(1, vdir) && !wall(1, 0);
    bool sl = (f & F_SIDEWAYS) && canEnter(-1, 0);
    bool sr = (f & F_SIDEWAYS) && canEnter(1, 0);
    // A second check for falling that runs AFTER diagonal checks, so lighter materials can drift while falling
    bool drift = (f & F_DRIFT) && canEnter(0, vdir);

    int dx = 0, dy = 0;
    if (down)           { dy = vdir; }
    else if (dl && dr)  { dx = r;  dy = vdir; }
    else if (dl)        { dx = -1; dy = vdir; }
    else if (dr)        { dx = 1;  dy = vdir; }
    else if (sl && sr)  { dx = r; }
    else if (sl)        { dx = -1; }
    else if (sr)        { dx = 1; }
    else if (drift)     { dy = vdir; }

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