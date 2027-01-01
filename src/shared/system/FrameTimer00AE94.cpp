// A timer in mode frames (alone FrameTimer00AE94, server FrameTimer00AE94). Names are
// placeholders.
#include "game/FrameTimer.h"

int GetModeFrameCount();


FrameTimer::FrameTimer(s16 frames) {
    Start(frames);
}

void FrameTimer::Start(s16 frames) {
    mStart = GetModeFrameCount();
    mFrames = frames;
}

u8 FrameTimer::IsDone() {
    if (mStart == 0xFFFFFFFF) {
        while (true) {
        }
    }
    if (GetModeFrameCount() - mStart >= (u32)mFrames) {
        return 1;
    }
    return 0;
}
