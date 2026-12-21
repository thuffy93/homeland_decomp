// The territory game's score window (server; RTTI "FrameJintoriPoint"): the
// five teams' points, each with its team badge. Placeholder names.
// NONMATCHING: Draw (99.3%): `mY + 8 + y` stops the y + 8 reuse and the
// for-init counters fix most registers; the y counters still get r24/r22
// where the original has r29 in both loops (one y shared by both loops,
// declared up front in any order, scores 98.6-98.9; autowrap --pairs found
// nothing).
#include "types.h"
#include "game/main/Frame.h"

struct GXColor {
    u8 r, g, b, a;
};

struct TexRect {
    f32 u0, v0, u1, v1;
};

extern "C" {
void SetScreenProjection(void);
void Setup2DTexturedTinted(void);
void fn_8002FAA4(int n, int texture, GXColor color);
void EmitTexQuadS16(const TexRect* uv, s16 x0, s16 y0, s16 x1, s16 y1, s16 z);
void EndPrims2D(void);
int DrawFullWidthNumber(s16 x, s16 y, int value); // draws a number
extern TextColor lbl_804D5C8C;
// The team badges (main.dol).
extern const TexRect lbl_800F4728, lbl_800F4738, lbl_800F4748, lbl_800F4758, lbl_800F4768;
}
extern const char* const lbl_4_rodata_263AC; // the label
int TeamCall1175A0(int team);                 // the team's points

static const GXColor sBadgeColor = {0xEB, 0xEB, 0xEB, 0xE6};

class FrameJintoriPoint : public FrameText {
public:
    FrameJintoriPoint(s16 x, s16 y, const char* text);
    virtual void Draw();
};


FrameJintoriPoint::FrameJintoriPoint(s16 x, s16 y, const char* text) : FrameText(x, y, text) {}

void FrameJintoriPoint::Draw() {
    SetScreenProjection();
    mRight = mX + 0x78;
    mBottom = mY + 0x92;
    BeginDraw();
    for (int team = 0, y = 0; team < 5; team++, y += 0x1A) {
        s8 points = TeamCall1175A0(team);
        DrawText(0x48, y + 8, lbl_4_rodata_263AC, lbl_804D5C8C, 0x14);
        DrawFullWidthNumber(mX + 0x48, mY + 8 + y, points);
    }
    TexRect badges[5] = {lbl_800F4738, lbl_800F4768, lbl_800F4758, lbl_800F4748, lbl_800F4728};
    Setup2DTexturedTinted();
    fn_8002FAA4(5, 3, sBadgeColor);
    for (int i = 0, y2 = 0; i < 5; i++, y2 += 0x1A) {
        EmitTexQuadS16(&badges[i], mX + 8, mY + y2 + 8, mX + 0x20, mY + y2 + 0x20, 0);
    }
    EndPrims2D();
}
