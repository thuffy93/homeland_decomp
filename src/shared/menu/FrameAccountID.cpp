// The account ID frame (client and server): shows the player's account
// code.
#include "game/RelFrame.h"

extern "C" {
s32 GetOwnAccountId();                         // the account ID (main.dol)
void FormatFullWidthLetters(char** out, long value);  // formats a number (main.dol)
extern TextColor gTextColorBlack;             // text colour
}

class FrameAccountID : public Frame {
public:
    FrameAccountID();
    virtual ~FrameAccountID();
    virtual void Update();
    virtual void Draw();
};

FrameAccountID::FrameAccountID() {
#ifdef MODULE_SERVER
    Init(0xDF, 0x12C, 0, 0xC3, 0x3B, 0);
#else
    Init(0xDF, 0xF1, 0, 0xC3, 0x3B, 0);
#endif
}

void FrameAccountID::Update() {}

void FrameAccountID::Draw() {
    char text[0x100];
    char* out = text;
    FormatFullWidthLetters(&out, GetOwnAccountId());
    BeginDraw();
    DrawText(8, 8, "\x82\xB1\x82\xD7\x82\xC2\x83R\x81[\x83h", gTextColorBlack, 0x14);
    DrawText(8, 0x1F, text, gTextColorBlack, 0x14);
}

FrameAccountID::~FrameAccountID() {}
