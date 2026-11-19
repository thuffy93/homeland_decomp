// Frames a creature takes to drop (by drop kind, 15 kinds; client, alone
// and server). Used by
// MotionStateCCJumpOut. Placeholder names.
#include "types.h"

struct DropInfo {
    int mDelay;
    int mFrames;
};

static const DropInfo sDrops[15] = {
    {0, 0},    {0x1E, 0x1E}, {0x1E, 0x1E}, {0x69, 0x69}, {0x4B, 0x4B}, {0x4B, 0x1E}, {0x1E, 0x4B}, {0, 0x1E},
    {0x4B, 0x3C}, {0, 0x2D}, {0, 0xF},     {0, 0},       {0, 0x2D},    {0, 0x5A},    {0, 0},
};

int DropFrames(int kind) {
    if (kind < 15) {
        return sDrops[kind].mFrames;
    }
    return 0;
}

#if defined(MODULE_ALONE) || defined(MODULE_SERVER)
// The hosts also read each kind's delay, and its drop time at least 30
// frames (none for kinds 11 and 14).
int DropDelay(int kind) {
    if (kind < 15) {
        return sDrops[kind].mDelay;
    }
    return 0;
}

int DropFramesAtLeast30(int kind) {
    if (kind == 11 || kind == 14) {
        return 0;
    }
    int frames = DropFrames(kind);
    return frames > 30 ? frames : 30;
}

int DropDelay2(int kind) {
    return DropDelay(kind);
}
#endif
