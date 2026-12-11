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
    M_STEAM,

    // last member can be used for total material #
    M_COUNT
};

// Flags for material properties
enum materialFlags : uint8_t {
    F_NONE = 0,
    F_FALL = 1 << 0,                // Tries to fall straight down
    F_DIAGONAL = 1 << 1,            // Slides down diagonally if open
    F_SIDEWAYS = 1 << 2,            // Spreads across flat ground if open
    F_DRIFT = 1 << 3,               // Drifts sideways when falling midair
    F_GAS = 1 << 4                  // Moves upward instead of down
};

struct materialProperties {
    const char* name;
    Color color;
    uint8_t flags;
    float density;
    // If/what a material can "condense" into, and chance per frame (1 in x)
    cellMaterial becomes;
    int chance;
};
extern const materialProperties MATS[];