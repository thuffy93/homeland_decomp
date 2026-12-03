// The first part of alone's network wait window (the window itself is
// FrameNetWait_2). Only Frame's weak IsVisible copy (which the REL's frame
// vtables use) and a 0x200-byte buffer survive the link; the rest of this
// unit was unreferenced and dropped (as in start's FramePlayDataInfo).
#include "game/RelFrame.h"
#include "game/common.h"

u8 lbl_2_bss_1420[0x200];

// Unreferenced (dropped at link); it makes this unit emit the weak
// IsVisible__5FrameCFv the REL keeps.
class FrameNetWaitStub : public Frame {
public:
    FrameNetWaitStub();
    virtual ~FrameNetWaitStub() {}
    virtual void Update() {}
    virtual void Draw() {}
};

FrameNetWaitStub::FrameNetWaitStub() {}
