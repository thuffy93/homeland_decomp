// The players' HP and power gauges (client PlayerGauges, alone SerLoader_2):
// the local player's top left, the sub player's bottom right; a frame,
// the numbers in digit sprites, the bars (coloured by side, grey when
// undead), and the charge meter. Also the small HP/power bar other menus
// draw. Placeholder names.
#ifdef MODULE_ALONE
#define gClientFrame gAloneFrame // link-all: the alone name (tools/linkall/map_nowhere.py)
#endif
#include "types.h"
#ifdef MODULE_ALONE
#include "alone/PlayerGauges.h"
#endif
#include "game/StateCCP.h"
#include "game/RelMenu.h"
#include "game/common.h"

// A screen position.
struct GaugePoint {
    s16 x;
    s16 y;
};

// Unreferenced in this unit; kept as in the original (see HostRodata.h).
static const u16 sRodataHead[12] = {0xEBEB, 0xEBE6, 0x1010, 0x1010, 0, 0, 0, 0, 0, 6, 0, 0};
// Where things go, for the local player and the sub player.
static const GaugePoint sFramePos[2] = {{0x20, 0x28}, {0x17E, 0x186}};
static const GaugePoint sHpDigitPos[2] = {{0x70, 0x28}, {0x1CE, 0x186}};
static const GaugePoint sPowerDigitPos[2] = {{0x70, 0x40}, {0x1CE, 0x19E}};
static const GaugePoint sHpBarPos[2] = {{0x9D, 0x28}, {0x1FB, 0x186}};
static const GaugePoint sPowerBarPos[2] = {{0x9D, 0x40}, {0x1FB, 0x19E}};
// The charge meter's icon, digits and bar.
static const GaugePoint sChargeIconPos = {0x58, 0x58};
static const GaugePoint sChargeDigitPos = {0x70, 0x58};
static const GaugePoint sChargeBarPos = {0x9D, 0x5E};

// The small bar's colours.
static const Color sBarFrame(0, 0, 0, 0xFF);
static const Color sBarHp(0x80, 0xFF, 0x80, 0xFF);
static const Color sBarHpBack(0xFF, 0x80, 0x80, 0xFF);
static const Color sBarPower(0x3A, 0x61, 0xDB, 0xFF);
static const Color sBarPowerBack(0xFF, 0xFF, 0xFF, 0xFF);

// The HP bar of a friendly player.
static TextColor sHpFriend = {0x67, 0xCC, 0x67, 0xFF};

// The gauges are shown.
extern "C" {
u8 gPlayerGaugesShown = 1;
}

// A texture rectangle (main.dol; 0x10 bytes).
struct TexRect {
    f32 u0, v0, u1, v1;
};

extern "C" {
u16 Get__12FlagAndValueFv(struct FlagAndValue* v); // FlagAndValue::Get
void SetScreenProjection();
void Setup2DColoredDepth();
void Setup2DTexturedTinted();
void BeginTexQuadsColored(int count, int a, TextColor color);
void EmitTexQuadS16(const TexRect* uv, s16 x0, s16 y0, s16 x1, s16 y1, s16 z);
void EndPrims2D();
void BeginLines2D(int count);
void EmitLine2D(s16 x0, s16 y0, s16 z0, s16 x1, s16 y1, s16 z1, Color color); // a line (main.dol)
void DrawFilledRect(s16 x, s16 y, int z, u16 w, u16 h, const Color* color);       // a filled box (main.dol)
int DecimalDigits(int value, s8* digits);                                          // the digits of a number
void GXSetTevOp(int stage, int mode);
void GXSetLineWidth(u8 width, int fmt);
int HurtLook(CCreature* c);  // its side: 0 neutral, 1 enemy, 2 other
u8 IsCreatureUndead(CCreature* c);   // CCreature::IsUndead
int HurtLevel__FP9CCreature(CCreature* c);  // 2: weakened (placeholder)
void UpdateShownCharge(CCreature* p);
void DrawPlayerGauges(CControllablePlayer* p);
int GaugeLength(int max);
int SmallGaugeLength(int max);
void DrawGaugeFrame(s16 x, s16 y, u16 h, TextColor color, int w);
void DrawGaugeBar(int x, int y, int z, int length, int fill, int height, const Color* frame, const Color* fillColor,
                const Color* back);
extern s8 gChargeMeterShown;            // the charge meter is shown
extern u32 gClientFrame;
extern TextColor gUnfocusedWindowColor;        // the tint, unfocused (main.dol)
extern TextColor gFocusedWindowColor;        // the tint, focused (main.dol)
extern const TexRect kRectDigits[];  // the digits
extern const TexRect kRectLifeLabel;    // the word LIFE
extern const TexRect kRectPowerLabel;    // the word POW
extern const TexRect kRectGaugeFrameLeft;    // a bar's left end
extern const TexRect kRectGaugeFrameRight;    // a bar's right end
extern const TexRect kRectGaugeFrameMiddle;    // a bar's middle
extern const TexRect kRectGaugeFillWhite;    // the HP fill
extern const TexRect kRectGaugeFillBlue;    // the power fill
extern const TexRect kRectGaugeFillRed;    // the HP fill, other side
extern const TexRect kRectGaugeFillYellow;    // the HP fill, enemy
extern const TexRect kRectDevilFace;    // the charge icon
}
extern CCreature* gLocalPlayer;
extern CCreature* gSubPlayer;

// The players' shown HP and power catch up.
extern "C" void UpdateShownGauges() {
    CControllablePlayer* players[2] = {(CControllablePlayer*)gLocalPlayer, (CControllablePlayer*)gSubPlayer};
    for (int i = 0; i < 2; i++) {
        CControllablePlayer* p = players[i];
        if (p) {
            p->UpdateShownHp();
            p->UpdateShownPower();
        }
    }
    UpdateShownCharge(gLocalPlayer);
}

// Draws the players' gauges.
extern "C" void DrawPlayersGauges() {
    if (gPlayerGaugesShown) {
        CControllablePlayer* players[2] = {(CControllablePlayer*)gLocalPlayer, (CControllablePlayer*)gSubPlayer};
        for (int i = 0; i < 2; i++) {
            if (players[i]) {
                DrawPlayerGauges(players[i]);
            }
        }
    }
}

// A number's digits at (x, y), right-aligned in three places, d pixels down
// and right (the shadow is the same digits 2 off). Uses the caller's i.
#define DRAW_DIGITS(digits, count, x, y, d)                                                                 \
    for (i = 0; i < (count); i++) {                                                                         \
        int dx = (3 - (count) + i) * 0xE + (d);                                                             \
        EmitTexQuadS16(&kRectDigits[(digits)[i]], (x) + dx, (y) + (d), (x) + dx + 0xF, (y) + (d) + 0x17, 0);  \
    }

// One player's gauges.
extern "C" void DrawPlayerGauges(CControllablePlayer* p) {
    int maxPower = p->GetDelayedMaxPower();
    s8 hpDigits[4];
    int hpCount = DecimalDigits(p->GetDelayedHp(), hpDigits);
    s8 powerDigits[4];
    int powerCount = DecimalDigits(p->GetDelayedPower(), powerDigits);
    int i;
    int side = HurtLook(p);
    u8 undead = IsCreatureUndead(p);
    HurtLook(p);
    int sub = p->mType == 0x4011 ? 0 : 1;
    int hpLength = GaugeLength(p->mDelayedMaxHp);
    int hpFill = hpLength * p->mShownHp / p->mDelayedMaxHp;
    int powerLength = GaugeLength(maxPower);
    int powerFill = powerLength * p->mShownPower / maxPower;
    if (p->mType == 0x4012) {
        powerFill /= 3;
        hpFill /= 3;
        hpLength /= 3;
        powerLength /= 3;
    }
    SetScreenProjection();
    Setup2DTexturedTinted();
    const TextColor grey = {0x50, 0x50, 0x50, 0xFF};
    const TextColor brown = {0x64, 0x28, 0x50, 0xFF};
    const TextColor shadow = {0, 0, 0, 0xA0};
    const TextColor white = {0xFF, 0xFF, 0xFF, 0xFF};
    const TextColor green = {0x79, 0x9A, 0x35, 0xFF};
    const TextColor blue = {0x40, 0x7C, 0x8D, 0xFF};
    const TextColor purple = {0x50, 0x14, 0x50, 0xFF};
    const TextColor red = {0xDD, 0x14, 0x3C, 0xFF};
    GXSetTevOp(0, 0);
    bool blink = side == 2 && (gClientFrame & 4);
    BeginTexQuadsColored(1, 3, shadow);
    EmitTexQuadS16(&kRectLifeLabel, sFramePos[sub].x + 2, sFramePos[sub].y + 2, sFramePos[sub].x + 0x55,
                sFramePos[sub].y + 0x19, 0);
    EndPrims2D();
    BeginTexQuadsColored(1, 3, !undead ? sHpFriend : grey);
    EmitTexQuadS16(&kRectLifeLabel, sFramePos[sub].x, sFramePos[sub].y, sFramePos[sub].x + 0x53, sFramePos[sub].y + 0x17, 0);
    EndPrims2D();
    if (!blink) {
        BeginTexQuadsColored(hpCount, 3, shadow);
        DRAW_DIGITS(hpDigits, hpCount, sHpDigitPos[sub].x, sHpDigitPos[sub].y, 2);
        EndPrims2D();
        BeginTexQuadsColored(hpCount, 3, white);
        DRAW_DIGITS(hpDigits, hpCount, sHpDigitPos[sub].x, sHpDigitPos[sub].y, 0);
        EndPrims2D();
    }
    BeginTexQuadsColored(3, 3, !undead ? green : grey);
    EmitTexQuadS16(&kRectGaugeFrameLeft, sHpBarPos[sub].x, sHpBarPos[sub].y, sHpBarPos[sub].x + 6, sHpBarPos[sub].y + 0x17, 0);
    EmitTexQuadS16(&kRectGaugeFrameMiddle, sHpBarPos[sub].x + 6, sHpBarPos[sub].y, hpLength + (sHpBarPos[sub].x + 6),
                sHpBarPos[sub].y + 0x17, 0);
    EmitTexQuadS16(&kRectGaugeFrameRight, sHpBarPos[sub].x + 6 + hpLength, sHpBarPos[sub].y, sHpBarPos[sub].x + 0xC + hpLength,
                sHpBarPos[sub].y + 0x17, 0);
    EndPrims2D();
    TextColor fill;
    if (undead) {
        fill.r = brown.r;
        fill.g = brown.g;
        fill.b = brown.b;
        fill.a = brown.a;
    } else if (side == 0) {
        fill.r = sHpFriend.r;
        fill.g = sHpFriend.g;
        fill.b = sHpFriend.b;
        fill.a = sHpFriend.a;
    } else {
        fill.r = white.r;
        fill.g = white.g;
        fill.b = white.b;
        fill.a = white.a;
    }
    BeginTexQuadsColored(1, 3, fill);
    switch (side) {
    case 1:
        EmitTexQuadS16(&kRectGaugeFillYellow, sHpBarPos[sub].x + 6, sHpBarPos[sub].y, sHpBarPos[sub].x + 7 + hpFill,
                    sHpBarPos[sub].y + 0x17, 0);
        break;
    case 2:
        EmitTexQuadS16(&kRectGaugeFillRed, sHpBarPos[sub].x + 6, sHpBarPos[sub].y, sHpBarPos[sub].x + 7 + hpFill,
                    sHpBarPos[sub].y + 0x17, 0);
        break;
    case 0:
    default:
        EmitTexQuadS16(&kRectGaugeFillWhite, sHpBarPos[sub].x + 6, sHpBarPos[sub].y, sHpBarPos[sub].x + 7 + hpFill,
                    sHpBarPos[sub].y + 0x17, 0);
        break;
    }
    EndPrims2D();
    if (maxPower >= 1) {
        BeginTexQuadsColored(powerCount + 1, 3, shadow);
        EmitTexQuadS16(&kRectPowerLabel, sFramePos[sub].x + 2, sFramePos[sub].y + 0x1A, sFramePos[sub].x + 0x55,
                    sFramePos[sub].y + 0x31, 0);
        DRAW_DIGITS(powerDigits, powerCount, sPowerDigitPos[sub].x, sPowerDigitPos[sub].y, 2);
        EndPrims2D();
        DrawGaugeFrame(sPowerBarPos[sub].x, sPowerBarPos[sub].y, 0x17, blue, powerLength);
        BeginTexQuadsColored(powerCount + 2, 3, white);
        EmitTexQuadS16(&kRectPowerLabel, sFramePos[sub].x, sFramePos[sub].y + 0x18, sFramePos[sub].x + 0x53,
                    sFramePos[sub].y + 0x2F, 0);
        DRAW_DIGITS(powerDigits, powerCount, sPowerDigitPos[sub].x, sPowerDigitPos[sub].y, 0);
        EmitTexQuadS16(&kRectGaugeFillBlue, sPowerBarPos[sub].x + 6, sPowerBarPos[sub].y, sPowerBarPos[sub].x + 7 + powerFill,
                    sPowerBarPos[sub].y + 0x17, 0);
        EndPrims2D();
    }
    if (blink) {
        BeginTexQuadsColored(hpCount, 3, *(const TextColor*)&COLOR_DARK_RED);
        DRAW_DIGITS(hpDigits, hpCount, sHpDigitPos[sub].x, sHpDigitPos[sub].y, 0);
        EndPrims2D();
    }
    if (gChargeMeterShown && !IsCreatureUndead(p)) {
        FlagAndValue* charge = p->V88();
        if (charge && Get__12FlagAndValueFv(charge)) {
            int value = ((CMyPlayer*)gLocalPlayer)->mShownCharge;
            s8 digits[4];
            int count = DecimalDigits(value, digits);
            BeginTexQuadsColored(1, 3, white);
            EmitTexQuadS16(&kRectDevilFace, sChargeIconPos.x, sChargeIconPos.y, sChargeIconPos.x + 0x18,
                        sChargeIconPos.y + 0x18, 0);
            EndPrims2D();
            DrawGaugeFrame(sChargeBarPos.x, sChargeBarPos.y, 0xB, purple, 0x98);
            BeginTexQuadsColored(1, 3, red);
            EmitTexQuadS16(&kRectGaugeFillWhite, sChargeBarPos.x + 6, sChargeBarPos.y,
                        sChargeBarPos.x + 7 + (int)(152.0f * value / 100.0f), sChargeBarPos.y + 0xB, 0);
            EndPrims2D();
            BeginTexQuadsColored(count, 3, shadow);
            DRAW_DIGITS(digits, count, sChargeDigitPos.x + 2, sChargeDigitPos.y, 2);
            EndPrims2D();
            BeginTexQuadsColored(count, 3, white);
            for (i = 0; i < count; i++) {
                int x = (3 - count + i) * 0xE + 2 + sChargeDigitPos.x;
                EmitTexQuadS16(&kRectDigits[digits[i]], x, sChargeDigitPos.y, x + 0xF, sChargeDigitPos.y + 0x17, 0);
            }
            EndPrims2D();
        }
    }
}

// A bar's frame: its left end, middle (w wide) and right end.
extern "C" void DrawGaugeFrame(s16 x, s16 y, u16 h, TextColor color, int w) {
    BeginTexQuadsColored(3, 3, color);
    EmitTexQuadS16(&kRectGaugeFrameLeft, x, y, x + 6, y + h, 0);
    EmitTexQuadS16(&kRectGaugeFrameMiddle, x + 6, y, x + 6 + w, y + h, 0);
    EmitTexQuadS16(&kRectGaugeFrameRight, x + 6 + w, y, x + 0xC + w, y + h, 0);
    EndPrims2D();
}

// A gauge's length for a maximum (longer, less steeply, the higher it is).
extern "C" int GaugeLength(int max) {
    return 0.9f * max + -0.00044f * max * max;
}

static inline void Tint(Color* c, MenuFrame* frame) {
    TextColor t = (frame->mFrameFlags & 1) ? gFocusedWindowColor : gUnfocusedWindowColor;
    c->r = c->r * t.r / 0xFF;
    c->g = c->g * t.g / 0xFF;
    c->b = c->b * t.b / 0xFF;
    c->a = c->a * t.a / 0xFF;
}

// A creature's small HP and power bars (in a menu frame, tinted when it
// isn't focused).
extern "C" void DrawSmallHpPowerBars(int x, int y, CCreature* c, u8 alpha, MenuFrame* frame) {
    int hpLength = SmallGaugeLength(c->GetMaxHp());
    int hpFill = hpLength * c->mHp / c->GetMaxHp();
    int powerLength = SmallGaugeLength((s16)c->GetMaxPower());
    int powerFill = powerLength * c->mPower / (s16)c->GetMaxPower();
    // The colours are copied as words (the original's Color copies are).
    Color border;
    Color hp;
    Color weak;
    Color hpBack;
    Color power;
    Color powerBack;
    *(u32*)&border = *(const u32*)&sBarFrame;
    *(u32*)&hp = *(const u32*)&sBarHp;
    *(u32*)&weak = *(const u32*)&COLOR_DARK_RED;
    *(u32*)&hpBack = *(const u32*)&sBarHpBack;
    *(u32*)&power = *(const u32*)&sBarPower;
    *(u32*)&powerBack = *(const u32*)&sBarPowerBack;
    border.a = alpha;
    hp.a = alpha;
    weak.a = alpha;
    hpBack.a = alpha;
    power.a = alpha;
    powerBack.a = alpha;
    if (frame && !(frame->mFrameFlags & 1)) {
        Tint(&border, frame);
        Tint(&hp, frame);
        Tint(&weak, frame);
        Tint(&hpBack, frame);
        Tint(&power, frame);
        Tint(&powerBack, frame);
    }
    DrawGaugeBar(x, y + 3, 0, hpLength, hpFill, 10, &border, HurtLevel__FP9CCreature(c) == 2 ? &weak : &hp, &hpBack);
    if ((s16)c->GetMaxPower() > 0) {
        DrawGaugeBar(x, y + 0x11, 0, powerLength, powerFill, 3, &border, &power, &powerBack);
    }
}

// A bar: a border, then the fill and the rest.
extern "C" void DrawGaugeBar(int x, int y, int z, int length, int fill, int height, const Color* frame,
                           const Color* fillColor, const Color* back) {
    Setup2DColoredDepth();
    GXSetLineWidth(6, 0);
    BeginLines2D(4);
    EmitLine2D(x, y + 1, 0, x + length + 2, y + 1, 0, *frame);
    EmitLine2D(x, y + height + 2, 0, x + length + 2, y + height + 2, 0, *frame);
    EmitLine2D(x + 1, y + 1, 0, x + 1, y + height + 2, 0, *frame);
    EmitLine2D(x + length + 2, y + 1, 0, x + length + 2, y + height + 2, 0, *frame);
    EndPrims2D();
    DrawFilledRect(x + 1 + fill, y + 1, 0, length - fill, height, back);
    DrawFilledRect(x + 1, y + 1, 0, fill, height, fillColor);
}

// The small bar's length.
extern "C" int SmallGaugeLength(int max) {
    return 0.28f * GaugeLength(max);
}
