// The play-data info window (start.rel): the play time of the chosen play
// data. Names are placeholders.
// NONMATCHING: data only (the functions match). This disc's r3 translation
// patch rewrote both strings (see docs/code_scope.md): the English time
// format fills its 0x14-byte slot with no NUL (the following 0.0f constant
// ends it), so .rodata is 8 bytes short of what this source emits.
#include "game/RelFrame.h"

extern "C" {
int sprintf(char* s, const char* format, ...);
extern TextColor lbl_804D5C8C; // normal text colour (main.dol)
}

static const char* sLabel = "  Play Time:";
static const char sTimeFormat[] = "%03d hours %02d mins";

class FramePlayDataInfo : public Frame {
public:
    FramePlayDataInfo();
    virtual ~FramePlayDataInfo() {}
    virtual void Update();
    virtual void Draw();
    void Set(int hours, int mins, int a, u16 b);

    /* 0x18 */ int mHours;
    /* 0x1C */ int mMins;
    /* 0x20 */ int m20;
    /* 0x24 */ u16 m24;
};

FramePlayDataInfo::FramePlayDataInfo() {
    Init(0x118, 0x28, 0, 0x12C, 0x24, 0);
    mHours = 0;
    mMins = 0;
    m20 = 2;
}

void FramePlayDataInfo::Update() {}

void FramePlayDataInfo::Draw() {
    BeginDraw();
    DrawText(8, 8, sLabel, lbl_804D5C8C, 0x14);
    char text[0x100];
    sprintf(text, sTimeFormat, mHours, mMins);
    DrawText(0x8C, 8, text, lbl_804D5C8C, 0x14);
}

void FramePlayDataInfo::Set(int hours, int mins, int a, u16 b) {
    if (hours <= 999) {
        mHours = hours;
        mMins = mins;
    } else {
        mHours = 999;
        mMins = 59;
    }
    m20 = a;
    m24 = b;
}
