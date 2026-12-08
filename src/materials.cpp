#include "materials.h"

// Assigns name, color, flags and density to each material
const materialProperties MATS[(int)M_COUNT] = {
    { "empty",  RAYWHITE,   0, 0 },
    { "wall",   BLACK,      0, 999 },
    { "sand",   BEIGE,      F_FALL | F_DIAGONAL, 2 },
    { "dust",   LIGHTGRAY,  F_DRIFT | F_DIAGONAL, 0.5 },
    { "water",  BLUE,       F_FALL | F_DIAGONAL | F_SIDEWAYS, 1 },
    { "oil",    GOLD,     F_FALL | F_DIAGONAL | F_SIDEWAYS, 0.8 }
};