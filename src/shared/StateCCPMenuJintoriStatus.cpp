// The local player has the territory-battle ("jintori") status window open
// (alone and client): asks the host for the status on entry; closing the
// window returns the player to normal.
#include "game/StateCCP.h"
#include "game/NetMsg.h"

extern "C" void* __nw__4MenuFUl(u32 size); // menu object allocator (main.dol)
extern "C" void CloseAllMenus(void* menu); // close the open menus (main.dol)

typedef void (*MenuCallback)(void* user);

// The status window (MenuJintoriStatus.cpp). Placeholder names.
class MenuJintoriStatus {
public:
    static void* operator new(u32 size) { return __nw__4MenuFUl(size); }
    MenuJintoriStatus(void* user, void* menu, MenuCallback onClose, MenuCallback onCancel);
    void Open(int a, int b); // fn_3_7160C

    /* 0x00 */ u8 unk0[0x1C];
};

class StateCCPMenuJintoriStatus : public ActionStateCCP {
public:
    virtual void Update(CControllablePlayer* owner);
    virtual void Enter(CControllablePlayer* owner);
    virtual void Exit(CControllablePlayer* owner);
    virtual int GetId();
    void OpenWindow(CControllablePlayer* owner, int a, int b);
    static void OnClose(void* user);
    static void OnCancel(void* user);

    /* 0x4 */ CControllablePlayer* mOwner;
};

void StateCCPMenuJintoriStatus::Enter(CControllablePlayer* owner) {
    mOwner = owner;
    u16 id = owner->mId;
    if (NetMsgBegin(0x14D)) {
        NetMsgWriteU16(id);
        NetMsgEnd();
    }
}

void StateCCPMenuJintoriStatus::Update(CControllablePlayer* owner) {}

void StateCCPMenuJintoriStatus::Exit(CControllablePlayer* owner) {
    CloseAllMenus(owner->mMenu);
}

void StateCCPMenuJintoriStatus::OpenWindow(CControllablePlayer* owner, int a, int b) {
    MenuJintoriStatus* window = new MenuJintoriStatus(this, owner->mMenu, OnClose, OnCancel);
    window->Open(a, b);
}

void StateCCPMenuJintoriStatus::OnClose(void* user) {
    ((StateCCPMenuJintoriStatus*)user)->mOwner->ReturnToNormal();
}

void StateCCPMenuJintoriStatus::OnCancel(void* user) {
    ((StateCCPMenuJintoriStatus*)user)->mOwner->ReturnToNormal();
}

int StateCCPMenuJintoriStatus::GetId() {
    return 0xE;
}
