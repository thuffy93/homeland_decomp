// The territory game's score window (server; RTTI "FrameJintoriPoint"): the
// five teams' points, each with its team badge. Placeholder names.
// NONMATCHING: Draw (94%): ours reuses y + 8 for the number's position and
// allocates the badge loop's counters differently.
#include "types.h"
#include "game/main/Frame.h"

struct GXColor {
    u8 r, g, b, a;
};

struct TexRect {
    f32 u0, v0, u1, v1;
};

extern "C" {
void fn_8002FF78(void);
void fn_8002F108(void);
void fn_8002FAA4(int n, int texture, GXColor color);
void fn_8002FC3C(const TexRect* uv, s16 x0, s16 y0, s16 x1, s16 y1, s16 z);
void fn_8002FC38(void);
int fn_8002DFF0(s16 x, s16 y, int value); // draws a number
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
    fn_8002FF78();
    mRight = mX + 0x78;
    mBottom = mY + 0x92;
    BeginDraw();
    int y = 0;
    for (int team = 0; team < 5; team++) {
        s8 points = TeamCall1175A0(team);
        DrawText(0x48, y + 8, lbl_4_rodata_263AC, lbl_804D5C8C, 0x14);
        fn_8002DFF0(mX + 0x48, mY + y + 8, points);
        y += 0x1A;
    }
    TexRect badges[5] = {lbl_800F4738, lbl_800F4768, lbl_800F4758, lbl_800F4748, lbl_800F4728};
    fn_8002F108();
    fn_8002FAA4(5, 3, sBadgeColor);
    y = 0;
    for (int i = 0; i < 5; i++) {
        fn_8002FC3C(&badges[i], mX + 8, mY + y + 8, mX + 0x20, mY + y + 0x20, 0);
        y += 0x1A;
    }
    fn_8002FC38();
}
