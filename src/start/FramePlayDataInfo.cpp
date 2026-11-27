// The first part of the play-data info window (see FramePlayDataInfo_2.cpp).
// Only Frame's weak IsVisible copy (which the REL's frame vtables use) and a
// 0x200-byte buffer survive the link; the rest of this unit was unreferenced
// and dropped. Names are placeholders.
#include "game/RelFrame.h"

u8 lbl_1_bss_C98[0x200];

// Unreferenced (dropped at link); it makes this unit emit the weak
// IsVisible__5FrameCFv the REL keeps.
class FramePlayDataInfoStub : public Frame {
public:
    FramePlayDataInfoStub();
    virtual ~FramePlayDataInfoStub() {}
    virtual void Update() {}
    virtual void Draw() {}
};

FramePlayDataInfoStub::FramePlayDataInfoStub() {}
