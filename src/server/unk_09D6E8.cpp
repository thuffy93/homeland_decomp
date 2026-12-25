// The god's points meter (server): the points as digits on a label and a
// bar whose length grows with their square root, drawn with a shadow.
// Names are placeholders.
// NONMATCHING: DrawGodPoints (98.16): the first (shadow) digits loop: the original
// adds the digit's offset to x (offset first) and forms x + 0x11 before x + 2. Tried:
// the expression orders, x/x+2/x+0x11 and the y's as int/s16/const locals, the
// digit's rect as a pointer, the quad in an inline. An `x + 0x11` const s16 local
// gives the loop but moves the saved registers of the whole function; the same form
// in the second loop, or a digit inline for both, doesn't move them back (1,400
// combinations in round 28).
// 2026-12-24: 800 more pairs of forms for the two loops (a right edge, a ScreenPos copy,
// digit inlines taking x and y): none better.
#include "types.h"
static const u32 sRodataMask[2] = {0xEBEBEBE6, 0x10101010};
#include "game/common.h"
#include "game/SCreature.h"
#include "game/GodState.h"
#include "game/main/Frame.h"

struct TexRect {
    f32 u0, v0, u1, v1;
};
extern "C" {
extern const TexRect lbl_800F4848[]; // the digits
extern const TexRect lbl_800F4958;   // the label
extern const TexRect lbl_800F4968;   // the bar's left end
extern const TexRect lbl_800F4978;   // its right end
extern const TexRect lbl_800F4988;   // its middle
extern const TexRect lbl_800F49A8;   // its fill
int DecimalDigits(u32 value, s8* digits); // a number's digits (their count)
void SetScreenProjection(void);
void Setup2DTexturedTinted(void);
void GXSetTevOp(int stage, int mode);
void fn_8002FAA4(int n, int texture, TextColor color);
void EmitTexQuadS16(const TexRect* uv, s16 x0, s16 y0, s16 x1, s16 y1, int flags);
void EndPrims2D(void);
double __frsqrte(double);
}

static s8 sShowPoints = 1;

// The meter's layout and colours.
static const ScreenPos sLabel = {0x20, 0x28};
static const ScreenPos sDigits = {0x9D, 0x28};
static const ScreenPos sBar = {0xCA, 0x28};
static const u32 sShadow[1] = {0x000000A0};
static const u32 sGreen[1] = {0x67CC67FF};
static const u32 sYellow[1] = {0xCCCC67FF};
static const u32 sWhite[1] = {0xFFFFFFFF};
static const u32 sDarkGreen[1] = {0x799A35FF};
static const u32 sBlue[1] = {0x407C8DFF};

static inline f32 SqrtF(f32 x) {
    volatile f32 y;
    if (x > 0.0f) {
        double guess = __frsqrte((double)x);
        guess = 0.5 * guess * (3.0 - guess * guess * x);
        guess = 0.5 * guess * (3.0 - guess * guess * x);
        guess = 0.5 * guess * (3.0 - guess * guess * x);
        y = (f32)(x * guess);
        return y;
    }
    return x;
}

int PointsBarLength(int points);

void DrawGodPoints() {
    if (!sShowPoints) {
        return;
    }
    s8 digits[0x10];
    int n = DecimalDigits(gActingList.mHandler.mPoints, digits);
    int length = PointsBarLength(gActingList.mHandler.mPoints);
    SetScreenProjection();
    Setup2DTexturedTinted();
    TextColor shadow = *(const TextColor*)sShadow;
    TextColor white = *(const TextColor*)sWhite;
    TextColor blue = *(const TextColor*)sBlue;
    GXSetTevOp(0, 0);
    fn_8002FAA4(n + 1, 3, shadow);
    EmitTexQuadS16(&lbl_800F4958, sLabel.x + 2, sLabel.y + 2, sLabel.x + 0x61, sLabel.y + 0x19, 0);
    for (int i = 0; i < n; i++) {
        int x = (3 - n + i) * 0xE + sDigits.x;
        EmitTexQuadS16(&lbl_800F4848[digits[i]], x + 2, sDigits.y + 2, x + 0x11, sDigits.y + 0x19, 0);
    }
    EndPrims2D();
    fn_8002FAA4(3, 3, blue);
    EmitTexQuadS16(&lbl_800F4968, sBar.x, sBar.y, sBar.x + 6, sBar.y + 0x17, 0);
    EmitTexQuadS16(&lbl_800F4988, sBar.x + 6, sBar.y, sBar.x + 6 + length, sBar.y + 0x17, 0);
    EmitTexQuadS16(&lbl_800F4978, sBar.x + length + 6, sBar.y, sBar.x + length + 0xC, sBar.y + 0x17, 0);
    EndPrims2D();
    fn_8002FAA4(n + 2, 3, white);
    EmitTexQuadS16(&lbl_800F4958, sLabel.x, sLabel.y, sLabel.x + 0x5F, sLabel.y + 0x17, 0);
    for (int i = 0; i < n; i++) {
        int x = sDigits.x + (3 - n + i) * 0xE;
        EmitTexQuadS16(&lbl_800F4848[digits[i]], x, sDigits.y, x + 0xF, sDigits.y + 0x17, 0);
    }
    EmitTexQuadS16(&lbl_800F49A8, sBar.x + 6, sBar.y, sBar.x + 7 + length, sBar.y + 0x17, 0);
    EndPrims2D();
}

int PointsBarLength(int points) {
    return SqrtF(1.5 * points);
}
