#include "materials.h"

// Assigns name, color, flags and density to each material
const materialProperties MATS[(int)M_COUNT] = {
    { "empty",  DARKGRAY,   F_NONE, 0 },
    { "wall",   BLACK,      F_NONE, 999 },
    { "sand",   BEIGE,      F_FALL | F_DIAGONAL, 2 },
    { "dust",   LIGHTGRAY,  F_DRIFT | F_DIAGONAL, 2 },
    { "water",  BLUE,       F_FALL | F_DIAGONAL | F_SIDEWAYS, 1 },
    { "oil",    GOLD,       F_FALL | F_DIAGONAL | F_SIDEWAYS, 0.5 },
    { "steam",  GRAY,       F_DRIFT | F_DIAGONAL | F_SIDEWAYS | F_GAS, 0.1, M_WATER, 1600}
};