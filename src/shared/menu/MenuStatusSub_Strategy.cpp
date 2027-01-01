// The status sub-screen (alone and client): a creature's name, life and
// power, its force, agility and mind (coloured by whether they are above or
// below their base values), and its attack and defence.
#include "game/RelMenu.h"
#include "game/R3Text.h"
#include "game/CCreature.h"
#include "game/main/Pad.h"

extern "C" {
int sprintf(char* s, const char* format, ...);
unsigned long strlen(const char* s);
int PrintfFontText(s16 x, s16 y, int color, const char* format, ...);
void GXSetChanMatColor(int chan, TextColor color);
void SetupScreenFont();
extern TextColor gTextColorBlack; // value colour
extern MenuPoint gWindowBorderSize; // a window border's size (main.dol), placeholder
}

// The shown life and power. Passed straight from an s16 getter, the values
// are sign-extended at the call, as in the original.
static inline s16 HpOf(const CCreature* c) { return c->mHp; }
static inline s16 PowerOf(const CCreature* c) { return c->mPower; }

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
    // Colours a stat (its low byte) against its base value.
    void CompareStat(int now, int before) { SetCompareColor(now & 0xFF, before); }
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
static const PlainPoint sSize = {gWindowBorderSize.x * 2 + 0x8C, gWindowBorderSize.y * 2 + 0x96};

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
    SetupScreenFont();
    GXSetChanMatColor(4, gTextColorBlack);

    sprintf(buf, "ライフ:%3d/%3d", HpOf(mCreature), (s16)mCreature->GetMaxHp());
    PrintfFontText(pos.x, pos.y, 0, buf);
    sprintf(buf, "  パウ:%3d/%3d", PowerOf(mCreature), (s16)mCreature->GetMaxPower());
    PrintfFontText(pos.x, pos.y + 0x14, 0, buf);

    u32 v = mCreature->GetForce();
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

    PrintfFontText(pos.x, pos.y + 0x32, 0, R3_TEXT("    ちから:", "   Force:"));
    PrintfFontText(pos.x, pos.y + 0x46, 0, R3_TEXT("  すばやさ:", " Agility:"));
    PrintfFontText(pos.x, pos.y + 0x5A, 0, R3_TEXT("  かしこさ:", "    Mind:"));

    sprintf(buf, R3_TEXT("  こうげき:%3d", "  Attack:\0\0\0" "3d"), (s16)mCreature->GetAttack(1));
    PrintfFontText(pos.x, pos.y + 0x6E, 0, buf);
    sprintf(buf, R3_TEXT("  ぼうぎょ:%3d", "   Defense:\0\0\0"), (s16)mCreature->GetDefense());
    PrintfFontText(pos.x, pos.y + 0x82, 0, buf);
}
