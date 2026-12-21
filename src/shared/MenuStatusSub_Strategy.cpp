// The status sub-screen (alone and client): a creature's name, life and
// power, its force, agility and mind (coloured by whether they are above or
// below their base values), and its attack and defence.
// NONMATCHING: DrawItem (96.6%: the original sign-extends life and power
// again when passing them, and narrows the stat compare's arguments in a
// different order).
// Tried 2026-12-21 on DrawItem:
// - Life/power: our extsh of the lha'd value is removed in the backend's
//   constant-propagation pass (mwcc_debug); the original keeps it. s16, u16,
//   u32 and reused-int locals, a separate max local, s16 and int inline
//   helpers (FormatPair(buf, fmt, s16, s16) evaluates the max first), a
//   const s16& accessor, u16 reads cast to s16, and opt_* pragmas don't.
// - Stat compare: calling SetCompareColor((u8)v, GetBaseX()) directly gives
//   the original's instructions (clrlwi on r3, no copy) but schedules the
//   now clrlwi before mr r3,this (95.5%). Every u8/int/const&/static/const
//   member form of CompareStat lands on one of the two shapes.
#include "game/RelMenu.h"
#include "game/CCreature.h"
#include "game/main/Pad.h"

extern "C" {
int sprintf(char* s, const char* format, ...);
unsigned long strlen(const char* s);
int PrintfFontText(s16 x, s16 y, int color, const char* format, ...);
void GXSetChanMatColor(int chan, TextColor color);
void fn_8002FFD4();
extern TextColor lbl_804D5C8C; // value colour
extern MenuPoint lbl_804D91A8; // a window border's size (main.dol), placeholder
}

// Unreferenced file statics (as in MotionStateCCPhRevealForce).
static u32 sRed = 0xA40025FF;
static u32 sYellow = 0xFFD63FFF;
static u32 sGreen = 0x67CC67FF;
static u8 sUnkC = 1;
static f64 sUnk10 = 3.0;
static f64 sUnk18 = 0.5;

class MenuStrategyStatus : public MenuStrategy {
public:
    virtual int Input(int sel, PlayerPad* pad);
    void SetCompareColor(int now, int before);
    void CompareStat(u8 now, u8 before) { SetCompareColor(now, before); }
    void DrawLabel(const char* text, const MenuPoint& pos);
    void DrawLine(const MenuPoint& pos, int width);

    /* 0x08 */ MenuFrame* mFrame;
};

class MenuStatusSub : public Menu {
public:
    class Strategy : public MenuStrategyStatus {
    public:
        Strategy() {}
        virtual int Input(int sel, PlayerPad* pad);
        virtual void DrawItem(int index, const MenuPoint& pos, MenuFrame* frame) const;

        /* 0x0C */ CCreature* mCreature;
    };

    MenuStatusSub(CCreature* creature, MenuStack* stack);
    virtual ~MenuStatusSub() {}

    /* 0x10 */ Strategy mStrategy;
};

// The window's position (a MenuPoint without its constructors, so that it
// is initialized statically) and size (the content plus the borders).
struct PlainPoint {
    u16 x, y;
};
static const PlainPoint kPos = {0x1D4, 0xFA};
static const PlainPoint sSize = {lbl_804D91A8.x * 2 + 0x8C, lbl_804D91A8.y * 2 + 0x96};

MenuStatusSub::MenuStatusSub(CCreature* creature, MenuStack* stack) : Menu(stack) {
    mStrategy.mCreature = creature;
    MenuFrame* frame = new MenuFrame((const MenuPoint&)kPos, (const MenuPoint&)sSize, this, &mStrategy, 0x14);
    mFrame = frame;
    Show();
    mStrategy.mFrame = frame;
    mFrame->mStyle = 1;
}

int MenuStatusSub::Strategy::Input(int sel, PlayerPad* pad) {
    if (PadConfirmHeld(pad)) {
        return 1;
    }
    return MenuStrategyStatus::Input(sel, pad);
}

void MenuStatusSub::Strategy::DrawItem(int index, const MenuPoint& pos, MenuFrame* frame) const {
    char buf[0x2C];
    int len = strlen(mCreature->GetName());
    MenuPoint label(pos.x + (0x8C - len * 10) / 2, pos.y - 0x1C);
    ((Strategy*)this)->DrawLabel(mCreature->GetName(), label);
    ((Strategy*)this)->DrawLine(MenuPoint(pos.x, pos.y + 0x2B), 0x8C);
    fn_8002FFD4();
    GXSetChanMatColor(4, lbl_804D5C8C);

    int hp = mCreature->mHp;
    sprintf(buf, "\x83\x89\x83\x43\x83\x74:%3d/%3d", (s16)hp, (s16)mCreature->GetMaxHp());
    PrintfFontText(pos.x, pos.y, 0, buf);
    int power = mCreature->mPower;
    sprintf(buf, "  \x83\x70\x83\x45:%3d/%3d", (s16)power, (s16)mCreature->GetMaxPower());
    PrintfFontText(pos.x, pos.y + 0x14, 0, buf);

    int v = mCreature->GetForce();
    sprintf(buf, "           %3d", v & 0xFF);
    ((Strategy*)this)->CompareStat(v, mCreature->GetBaseForce());
    PrintfFontText(pos.x, pos.y + 0x32, 0, buf);
    v = mCreature->GetAgility();
    sprintf(buf, "           %3d", v & 0xFF);
    ((Strategy*)this)->CompareStat(v, mCreature->GetBaseAgility());
    PrintfFontText(pos.x, pos.y + 0x46, 0, buf);
    v = mCreature->GetMind();
    sprintf(buf, "           %3d", v & 0xFF);
    ((Strategy*)this)->CompareStat(v, mCreature->GetBaseMind());
    PrintfFontText(pos.x, pos.y + 0x5A, 0, buf);

    PrintfFontText(pos.x, pos.y + 0x32, 0, "   Force:");
    PrintfFontText(pos.x, pos.y + 0x46, 0, " Agility:");
    PrintfFontText(pos.x, pos.y + 0x5A, 0, "    Mind:");

    sprintf(buf, "  Attack:\0\0\0" "3d", (s16)mCreature->GetAttack(1));
    PrintfFontText(pos.x, pos.y + 0x6E, 0, buf);
    sprintf(buf, "   Defense:", (s16)mCreature->GetDefense());
    PrintfFontText(pos.x, pos.y + 0x82, 0, buf);
}
