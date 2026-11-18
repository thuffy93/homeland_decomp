// The level-up screen (alone and client): the player's name, the new level,
// the gains in life and power and in force, agility and mind, and (in its
// own frame) the techniques learned. It closes by itself after 90 frames
// or on cancel.
// NONMATCHING: DrawItem (96.6%: the player pointer's load, a loop register
// swap and the order of the x additions in the stat rows).
#include "game/RelMenu.h"
#include "game/CCreature.h"
#include "game/StateCCP.h"
#include "game/main/Pad.h"

extern "C" {
int sprintf(char* s, const char* format, ...);
unsigned long strlen(const char* s);
char* strcpy(char* dst, const char* src);
int fn_8002DF28(s16 x, s16 y, int color, const char* format, ...);
void GXSetChanMatColor(int chan, TextColor color);
void fn_8002FFD4();
void fn_8001B56C(int n, char* out); // formats a number (main.dol)
extern TextColor lbl_804D5C8C;      // label colour
extern TextColor lbl_804D5C98;      // gain colour
extern MenuPoint lbl_804D91A8;      // a window border's size (main.dol), placeholder
MenuStack* fn_80015538(int player); // the player's menu stack (main.dol)
}
extern CCreature* gLocalPlayer;

// Unreferenced file statics (as in MotionStateCCPhRevealForce).
static u32 sRed = 0xA40025FF;
static u32 sYellow = 0xFFD63FFF;
static u32 sGreen = 0x67CC67FF;
static u8 sUnkC = 1;
static f64 sUnk10 = 3.0;
static f64 sUnk18 = 0.5;

// Gains between two levels (CCreature.cpp fn_3_1FB5C). Placeholder.
struct LevelUpInfo {
    /* 0x00 */ s16 mLife;
    /* 0x02 */ s16 mPower;
    /* 0x04 */ s16 mForce;
    /* 0x06 */ s16 mMind;
    /* 0x08 */ s16 mAgility;
    /* 0x0C */ int mTechCount;
    /* 0x10 */ u8 mTechs[0x30];
};

class CLevelUpCreature : public CCreature {
public:
    void GetLevelUp(LevelUpInfo* out, u8 from, u8 to); // fn_3_1FB5C (placeholder)
};

class CMenuOwner : public CCreature {
public:
    void UnlockMenus(); // CMyPlayer_2 fn_3_2C208 (placeholder)
};

// FrameLevelUpTechnique.cpp (a MenuFrameScroll with its own strategy).
class FrameLevelUpTechnique : public MenuFrame {
public:
    FrameLevelUpTechnique();
    void Set(int count, const u8* techs);

    /* 0x44 */ u8 unk44[0x80 - 0x44];
};

class MenuStrategyStatus : public MenuStrategy {
public:
    virtual int Input(int sel, PlayerPad* pad);
    void DrawLabel(const char* text, const MenuPoint& pos);
    void DrawLine(const MenuPoint& pos, int width);

    /* 0x08 */ MenuFrame* mFrame;
};

class MenuLevelUp;

// One line of the stat gains.
struct StatRow {
    const char* mName;
    s16 mValue;
    s16 mX;
    s16 mY;
};
struct StatRows {
    StatRow mRows[3];
};

class MenuLevelUp : public Menu {
public:
    class Strategy : public MenuStrategyStatus {
    public:
        Strategy() {}
        virtual int Input(int sel, PlayerPad* pad);
        virtual void DrawItem(int index, const MenuPoint& pos, MenuFrame* frame) const;

        /* 0x0C */ MenuLevelUp* mMenu;
    };

    MenuLevelUp(MenuStack* stack);
    virtual ~MenuLevelUp();
    void SetLevel(u8 level);

    /* 0x10 */ Strategy mStrategy;
    /* 0x20 */ u8 mFrom;
    /* 0x21 */ u8 mTo;
    /* 0x22 */ s16 mTimer;
    /* 0x24 */ u8 unk24[0xDC - 0x24];
    /* 0xDC */ FrameLevelUpTechnique* mTechFrame;
};

static MenuPoint sPos = MenuPoint(0xA0, 0x10E);
static MenuPoint sSize = MenuPoint(lbl_804D91A8.x * 2 + 0x122, lbl_804D91A8.y * 2 + 0x8C);

static inline void CheckLength(const char* s) {
    if (strlen(s) >= 0x20) {
        while (true) {
        }
    }
}

MenuLevelUp::MenuLevelUp(MenuStack* stack) : Menu(stack) {
    mStrategy.mMenu = this;
    mFrame = new MenuFrame(sPos, sSize, this, &mStrategy, 0x14);
    Show();
    mTimer = 90;
    mTechFrame = new FrameLevelUpTechnique();
}

MenuLevelUp::~MenuLevelUp() {
    static const u8 kRemove = 0x40;
    if (gLocalPlayer) {
        ((CMenuOwner*)gLocalPlayer)->UnlockMenus();
    } else {
        u8* stack = (u8*)fn_80015538(0);
        stack[0x84] = 1; // menus unlocked
    }
    if (mTechFrame) {
        mTechFrame->mFlags |= kRemove;
        mTechFrame = 0;
    }
}

void MenuLevelUp::SetLevel(u8 level) {
    LevelUpInfo info;
    if (level <= mFrom) {
        Close();
    }
    mTo = level;
    ((CLevelUpCreature*)gLocalPlayer)->GetLevelUp(&info, mFrom, mTo);
    mTechFrame->Set(info.mTechCount, info.mTechs);
    mTimer = 90;
}

int MenuLevelUp::Strategy::Input(int sel, PlayerPad* pad) {
    if (PadCancelHeld(pad)) {
        fn_80029D18(3);
        return 1;
    }
    if (mMenu->mTimer-- <= 0) {
        return 1;
    }
    return 0;
}

static const StatRows kStatRows = {{
    {"\x81\x40\x82\xBF\x82\xA9\x82\xE7", 0, 10, 0x50},
    {"\x82\xB7\x82\xCE\x82\xE2\x82\xB3", 0, 10, 0x64},
    {"\x82\xA9\x82\xB5\x82\xB1\x82\xB3", 0, 10, 0x78},
}};

void MenuLevelUp::Strategy::DrawItem(int index, const MenuPoint& pos, MenuFrame* frame) const {
    CCreature* player = gLocalPlayer;
    LevelUpInfo info;
    char buf[0x20];
    ((CLevelUpCreature*)player)->GetLevelUp(&info, mMenu->mFrom, mMenu->mTo);
    int len = strlen(player->GetName());
    MenuPoint label(pos.x + (0x122 - len * 10) / 2, pos.y - 0x14);
    ((Strategy*)this)->DrawLabel(player->GetName(), label);
    ((Strategy*)this)->DrawLine(MenuPoint(pos.x, pos.y + 0x17), 0x122);
    ((Strategy*)this)->DrawLine(MenuPoint(pos.x, pos.y + 0x49), 0x122);
    fn_8002FFD4();

    GXSetChanMatColor(4, lbl_804D5C8C);
    strcpy(buf, " Level");
    fn_8001B56C(mMenu->mTo, buf + 6);
    fn_8002DF28(pos.x + 10, pos.y, 0, buf);
    CheckLength(buf);

    GXSetChanMatColor(4, lbl_804D5C8C);
    strcpy(buf, "Life\0t");
    fn_8002DF28(pos.x + 0x1B, pos.y + 0x1E, 0, buf);
    CheckLength(buf);
    strcpy(buf, "  \x82\xB3\x82\xA2\x82\xBE\x82\xA2");
    fn_8002DF28(pos.x + 0x8E, pos.y + 0x1E, 0, buf);
    CheckLength(buf);
    GXSetChanMatColor(4, lbl_804D5C98);
    sprintf(buf, "%+4d", info.mLife);
    if (buf[0] == ' ') {
        buf[0] = ':';
    }
    fn_8002DF28(pos.x + 0xF2, pos.y + 0x1E, 0, buf);
    CheckLength(buf);

    GXSetChanMatColor(4, lbl_804D5C8C);
    strcpy(buf, " Pow");
    fn_8002DF28(pos.x + 0x1B, pos.y + 0x32, 0, buf);
    CheckLength(buf);
    strcpy(buf, "  \x82\xB3\x82\xA2\x82\xBE\x82\xA2");
    fn_8002DF28(pos.x + 0x8E, pos.y + 0x32, 0, buf);
    CheckLength(buf);
    GXSetChanMatColor(4, lbl_804D5C98);
    sprintf(buf, "%+4d", info.mPower);
    if (buf[0] == ' ') {
        buf[0] = ':';
    }
    fn_8002DF28(pos.x + 0xF2, pos.y + 0x32, 0, buf);
    CheckLength(buf);

    StatRows rows = kStatRows;
    rows.mRows[0].mValue = info.mForce;
    rows.mRows[1].mValue = info.mAgility;
    rows.mRows[2].mValue = info.mMind;
    for (int i = 0; i < 3; i++) {
        GXSetChanMatColor(4, lbl_804D5C8C);
        StatRow* row = &rows.mRows[i];
        int x = fn_8002DF28(pos.x + row->mX, pos.y + row->mY, 0, row->mName);
        if (row->mValue < 100) {
            x += fn_8002DF28(pos.x + (row->mX + x), pos.y + row->mY, 0, ":");
        }
        GXSetChanMatColor(4, lbl_804D5C98);
        if (row->mValue < 100) {
            sprintf(buf, "%+3d", row->mValue);
        } else {
            sprintf(buf, "%+4d", row->mValue);
        }
        fn_8002DF28(pos.x + (row->mX + x), pos.y + row->mY, 0, buf);
        CheckLength(buf);
    }
}
