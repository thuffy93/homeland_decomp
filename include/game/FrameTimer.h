#ifndef GAME_FRAMETIMER_H
#define GAME_FRAMETIMER_H

#include "types.h"

// A timer in mode frames (alone FrameTimer00AE94, server FrameTimer00AE94). Names are
// placeholders.
struct FrameTimer {
    FrameTimer() { mStart = 0xFFFFFFFF; } // not started
    FrameTimer(s16 frames);
    void Start(s16 frames);
    u8 IsDone();

    /* 0x0 */ u32 mStart;
    /* 0x4 */ s16 mFrames;
};

#endif
