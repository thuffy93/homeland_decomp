// The teletalk menu (alone and client): the names of the players that can
// be transported to (up to 18 alone, 35 online); while the player waits to teletransport (input mode
// 12), the choice goes to StateCCPWaitTeleTransport.
#include "game/RelMenu.h"
#include "game/StateCCP.h"

extern "C" {
int PrintfFontText(s16 x, s16 y, int color, const char* format, ...);
void GXSetChanMatColor(int chan, TextColor color);
extern s16 gFontGlyphSize; // text layout (main.dol), placeholder
extern s16 gFontLineSpacing;
extern TextColor gItemTextColor; // item colour
extern TextColor gItemTextColorDim; // greyed-out item colour
}

class StateCCPWaitTeleTransport {
public:
    static int OnPick(void* unused, int index);
    static int OnPickCancel();
};

// The player's action state machine (at 0x404). Placeholder.
struct PlayerStates {
    /* 0x00 */ u8 unk0[0x10];
    /* 0x10 */ // vtable
    virtual StateCCPWaitTeleTransport* Current();
};

static inline PlayerStates* StatesOf(CMyPlayer* player) {
    return (PlayerStates*)((u8*)player + 0x404);
}

// The most names listed.
#ifdef MODULE_ALONE
#define kMaxNames 18
#else
#define kMaxNames 35
#endif

class MenuTeletalkStrategy : public MenuStrategy {
public:
    MenuTeletalkStrategy(Menu* menu, CMyPlayer* player, u32 count, char (*names)[13]);
    ~MenuTeletalkStrategy();
    virtual int Input(int sel, PlayerPad* pad);
    virtual void DrawItem(int index, const MenuPoint& pos, MenuFrame* frame) const;

    /* 0x08 */ Menu* mMenu;
    /* 0x0C */ CMyPlayer* mPlayer;
    /* 0x10 */ char (*mNames)[13];
};

class MenuTeletalk : public Menu {
public:
    MenuTeletalk(void* stack, CMyPlayer* player, u32 count, char (*names)[13]);
    virtual ~MenuTeletalk() {}

    /* 0x10 */ MenuTeletalkStrategy mStrategy;
};

MenuTeletalk::MenuTeletalk(void* stack, CMyPlayer* player, u32 count, char (*names)[13])
    : Menu((MenuStack*)stack), mStrategy(this, player, count, names) {
    MenuPoint pos(0xF0, 0x78);
    MenuGrid grid;
    grid.Set(count, 8, 1, 8, 0x14);
    mFrame = new MenuFrameScroll(pos, &grid, this, &mStrategy);
    Show();
}

MenuTeletalkStrategy::MenuTeletalkStrategy(Menu* menu, CMyPlayer* player, u32 count, char (*names)[13]) {
    mPlayer = player;
    mMenu = menu;
    mNames = names;
    mResult = 0;
}

MenuTeletalkStrategy::~MenuTeletalkStrategy() {}

void MenuTeletalkStrategy::DrawItem(int index, const MenuPoint& pos, MenuFrame* frame) const {
    if (index < 0) {
        return;
    }
    if ((u32)index >= kMaxNames) {
        while (true) {
        }
    }
    gFontGlyphSize = 0x140;
    gFontLineSpacing = 2;
    if (mMenu->mFlags & 1) {
        GXSetChanMatColor(4, gItemTextColor);
    } else {
        GXSetChanMatColor(4, gItemTextColorDim);
    }
    PrintfFontText(pos.x, pos.y, 0, mNames[index]);
}

int MenuTeletalkStrategy::Input(int sel, PlayerPad* pad) {
    if (PadConfirmHeld(pad)) {
        PlaySystemSound(0x10);
        mResult = sel;
        if (((CControllablePlayer*)mPlayer)->GetInputMode() == 12) {
            StateCCPWaitTeleTransport* state = StatesOf(mPlayer)->Current();
            return state->OnPick(state, sel);
        }
        return 3;
    }
    if (PadCancelHeld(pad)) {
        PlaySystemSound(3);
        mResult = -1;
        if (((CControllablePlayer*)mPlayer)->GetInputMode() == 12) {
            return StatesOf(mPlayer)->Current()->OnPickCancel();
        }
        return 1;
    }
    return 0;
}

