// The backpack menu of the "tele-transport" request (alone and client):
// every item can be chosen; the choice, or cancelling, is passed to the
// player's StateCCPWaitTeleTransport while it is the current state.
#include "game/MenuBackpack.h"


struct BackpackSpec;
struct TeleTransportAnswer;
class CMyPlayer;

class CControllablePlayer {
public:
    int GetInputMode() const;
};

// The player's state machine (CControllablePlayer+0x404); data before the
// vtable at +0x10.
class PlayerStates {
public:
    /* 0x00 */ u8 _0[0x10];
    virtual void* Current(); // slot 0x08
};

class StateCCPWaitTeleTransport {
public:
    static int OnAnswer(void* unused, TeleTransportAnswer* answer);
    static int OnBackpackCancel();
};

static inline PlayerStates* StatesOf(BackpackOwner* owner) {
    return (PlayerStates*)((u8*)owner + 0x404);
}

class MenuBackpackTeleTransportStrategy : public MenuBackpackStrategy {
public:
    MenuBackpackTeleTransportStrategy(Menu* menu, BackpackOwner* owner);
    virtual ~MenuBackpackTeleTransportStrategy() {}
    virtual bool CanChoose(int index) const;
    virtual int Choose(int index);
    virtual int Cancel();
};

class MenuBackpackTeleTransport : public Menu {
public:
    MenuBackpackTeleTransport(const MenuPoint& pos, CMyPlayer* owner, void* stack, const BackpackSpec& spec);
    virtual ~MenuBackpackTeleTransport() {}

    /* 0x10 */ MenuBackpackTeleTransportStrategy mStrategy;
};

MenuBackpackTeleTransport::MenuBackpackTeleTransport(const MenuPoint& pos, CMyPlayer* owner, void* stack,
                                                     const BackpackSpec& spec)
    : Menu((MenuStack*)stack), mStrategy(this, (BackpackOwner*)owner) {
    mFrame = new MenuFrameScroll(pos, (const MenuGrid*)&spec, this, &mStrategy);
    Show();
    mFrame->mOpenTimer = 4;
    int height = labs(mFrame->mBottom - mFrame->mY);
    mFrame->SetSize(0x104, height);
    mFrame->mWrap = 1;
    ((u8*)mFrame)[0x60] = 0;
}

MenuBackpackTeleTransportStrategy::MenuBackpackTeleTransportStrategy(Menu* menu, BackpackOwner* owner)
    : MenuBackpackStrategy(menu, owner) {}

int MenuBackpackTeleTransportStrategy::Cancel() {
    if (((CControllablePlayer*)mOwner)->GetInputMode() == 0xC) {
        return ((StateCCPWaitTeleTransport*)StatesOf(mOwner)->Current())->OnBackpackCancel();
    }
    return 0;
}

bool MenuBackpackTeleTransportStrategy::CanChoose(int index) const {
    return 1;
}

int MenuBackpackTeleTransportStrategy::Choose(int index) {
    Item* item = ItemAt(&mBackpack->mList, index);
    if (!item) {
        while (true) {
        }
    }
    if (((CControllablePlayer*)mOwner)->GetInputMode() == 0xC) {
        return StateCCPWaitTeleTransport::OnAnswer(StatesOf(mOwner)->Current(), (TeleTransportAnswer*)item);
    }
    return 0;
}

