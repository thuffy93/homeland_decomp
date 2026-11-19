// A timer in mode frames (alone unk_00AE94, server unk_009B48). Names are
// placeholders.
#include "types.h"

int GetModeFrameCount();

struct FrameTimer {
    FrameTimer(s16 frames);
    void Start(s16 frames);
    u8 IsDone();

    u32 mStart;
    s16 mFrames;
};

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
