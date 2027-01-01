// The player motion table (client PlayerMotionTable, alone PlayerMotionTable): the 60 player
// motions, and the lookup of their poses (PlayerMotionPoses.cpp).
#include "game/CCreature.h"
#include "game/PlayerMotionPose.h"

extern "C" int CreatureKindClass(int kind); // the kind's creature class (Creature_2.cpp)

// One player motion. Names are placeholders.
struct PlayerMotionInfo {
    /* 0x0 */ int mMotion;
    /* 0x4 */ u8 mVariant;
    /* 0x8 */ int mIndex; // into the pose table
};

static const PlayerMotionInfo sMotions[60] = {
    {27, 0, 0},
    {27, 1, 1},
    {27, 2, 2},
    {27, 3, 3},
    {27, 4, 4},
    {28, 0, 5},
    {28, 1, 6},
    {28, 2, 7},
    {28, 3, 8},
    {28, 4, 9},
    {26, 0, 10},
    {26, 1, 11},
    {26, 2, 12},
    {26, 3, 13},
    {26, 4, 14},
    {23, 0, 15},
    {23, 1, 16},
    {23, 2, 17},
    {23, 3, 18},
    {23, 4, 19},
    {24, 0, 20},
    {24, 1, 21},
    {24, 2, 22},
    {24, 3, 23},
    {24, 4, 24},
    {25, 0, 25},
    {25, 1, 26},
    {25, 2, 27},
    {25, 3, 28},
    {25, 4, 29},
    {22, 0, 30},
    {22, 1, 31},
    {22, 2, 32},
    {22, 3, 33},
    {22, 4, 34},
    {20, 0, 35},
    {20, 1, 36},
    {20, 2, 37},
    {20, 3, 38},
    {20, 4, 39},
    {21, 0, 40},
    {21, 1, 41},
    {21, 2, 42},
    {21, 3, 43},
    {21, 4, 44},
    {18, 0, 45},
    {18, 1, 46},
    {18, 2, 47},
    {18, 3, 48},
    {18, 4, 49},
    {17, 0, 50},
    {17, 1, 51},
    {17, 2, 52},
    {17, 3, 53},
    {17, 4, 54},
    {19, 0, 55},
    {19, 1, 56},
    {19, 2, 57},
    {19, 3, 58},
    {19, 4, 59},
};

const PlayerMotionInfo* GetPlayerMotion(int i) {
    return &sMotions[i];
}

// The motion's pose for a player creature kind.
const PlayerMotionPose* GetPlayerMotionPose(int i, int kind) {
    if (kind < 1 || kind > 14) {
        while (true) {
        }
    }
    if (CreatureKindClass(kind) != 0x10) {
        while (true) {
        }
    }
    u32 k = gCreatureKindTable[kind];
    if (k >= 14) {
        while (true) {
        }
    }
    return &gPlayerMotionPoses[k][sMotions[i].mIndex];
}
