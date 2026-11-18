// Frames a creature takes to drop (by drop kind, 15 kinds). Used by
// MotionStateCCJumpOut. Placeholder names.
#include "types.h"

struct DropInfo {
    int unk0;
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
