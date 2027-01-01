// The play-data info window (start.rel): the play time of the chosen play
// data. Names are placeholders.
#include "game/R3Text.h"
#include "game/RelFrame.h"

extern "C" {
int sprintf(char* s, const char* format, ...);
extern TextColor gTextColorBlack; // normal text colour (main.dol)
}

static const char* sLabel = R3_TEXT("プレイじかん：", "  Play Time:");
#ifdef VERSION_GHEE91
// r3 filled the whole 20-byte slot, leaving no NUL (the 0.0f after it ends
// the string); see docs/game/code_scope.md.
static const char sTimeFormat[20] = {'%', '0', '3', 'd', ' ', 'h', 'o', 'u', 'r', 's', ' ', '%', '0', '2', 'd', ' ', 'm', 'i', 'n', 's'};
#else
static const char sTimeFormat[] = "%03dじかん %02dふん";
#endif

class FramePlayDataInfo : public Frame {
public:
    FramePlayDataInfo();
    virtual ~FramePlayDataInfo() {}
    virtual void Update();
    virtual void Draw();
    void Set(int hours, int mins, int a, u16 b);

    /* 0x18 */ int mHours;
    /* 0x1C */ int mMins;
    /* 0x20 */ int mNotFirstPlay;
    /* 0x24 */ u16 mPlayerKind;
};

FramePlayDataInfo::FramePlayDataInfo() {
    Init(0x118, 0x28, 0, 0x12C, 0x24, 0);
    mHours = 0;
    mMins = 0;
    mNotFirstPlay = 2;
}

void FramePlayDataInfo::Update() {}

void FramePlayDataInfo::Draw() {
    BeginDraw();
    DrawText(8, 8, sLabel, gTextColorBlack, 0x14);
    char text[0x100];
    sprintf(text, sTimeFormat, mHours, mMins);
    DrawText(0x8C, 8, text, gTextColorBlack, 0x14);
}

void FramePlayDataInfo::Set(int hours, int mins, int a, u16 b) {
    if (hours <= 999) {
        mHours = hours;
        mMins = mins;
    } else {
        mHours = 999;
        mMins = 59;
    }
    mNotFirstPlay = a;
    mPlayerKind = b;
}
