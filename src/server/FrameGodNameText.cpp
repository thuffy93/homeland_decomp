// The god view's creature name frame (server): the name tinted by the
// creature's condition, with an icon when it is a player. Names are
// placeholders.
// DrawWindowBack's colour is passed by reference here (the same ABI as by
// value): the original passes the switch's local without a copy.
#include "types.h"
static const u32 sRodataMask[2] = {0xEBEBEBE6, 0x10101010}; // its first word is the icon's tint
static const u32 sRodataHead[2] = {0, 0};
static const u32 sRodataHead6[2] = {6, 0};
#include "game/common.h"
#include "game/SCreature.h"
#include "game/GodFrames.h"

struct TexRect {
    f32 u0, v0, u1, v1;
};
extern TextColor gTextColorBlack;       // normal text
extern const TexRect kRectFaceSmiling;   // the player icons
extern const TexRect kRectFaceSleeping;
extern "C" {
void SetScreenProjection(void);
void DrawWindowBack(int a, const TextColor& color, int style, const int* rect);
void Setup2DTexturedTinted(void);
void BeginTexQuadsColored(int n, int texture, TextColor color);
void EmitTexQuadS16(const TexRect* uv, s16 x0, s16 y0, s16 x1, s16 y1, int flags);
void EndPrims2D(void);
}
int HurtLevel(SCreature* c);

FrameGodNameText::FrameGodNameText(s16 x, s16 y, const char* text) : FrameText(x, y, text) {
    mCreature = 0;
}

void FrameGodNameText::Widen() {
    if (mCreature != 0 && (mCreature->mType & 0x10)) {
        mX -= 0xC;
        mRight += 0xC;
    }
}

void FrameGodNameText::Draw() {
    // The name's tint by condition (placeholders). Only yellow is a local
    // copy; grey and red are read in place from .rodata.
    static const TextColor grey = {0xB4, 0xB4, 0xB4, 0x5A};
    TextColor yellow = {0xB4, 0xB4, 0x6E, 0x5A};
    static const TextColor red = {0xB4, 0x5A, 0x5A, 0x5A};
    if (mCreature == 0) {
        FrameText::Draw();
        return;
    }
    SetScreenProjection();
    TextColor color;
    switch (HurtLevel(mCreature)) {
    case 0:
        color = grey;
        break;
    case 1:
        color = yellow;
        break;
    case 2:
        color = red;
        break;
    }
    DrawWindowBack(0, color, 0, &mX);
    DrawText(8, 8, mText, gTextColorBlack, 0x14);
    SCreature* c = (mCreature->mType & 0x10) ? mCreature : 0;
    if (c != 0) {
        Setup2DTexturedTinted();
        BeginTexQuadsColored(1, 3, *(const TextColor*)sRodataMask);
        const TexRect* uv = ((SAccountPlayer*)c)->mClient != 0 ? &kRectFaceSmiling : &kRectFaceSleeping;
        EmitTexQuadS16(uv, mRight - 0x20, mY + 4, mRight - 8, mY + 0x1C, 0);
        EndPrims2D();
    }
}

FrameGodNameText::~FrameGodNameText() {}
