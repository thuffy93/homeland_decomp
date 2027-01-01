// The local player picks a wind-migration destination (alone and client).
// The host sends the destinations the player may use (a 7-bit set). With
// none, a message is shown; otherwise the destination menu opens and the
// choice uses technique 150 (or the item being used). When answering
// another player's request, the choice is sent back instead (0x11F).
#include "game/StateCC.h"
#include "game/StateCCP.h"
extern "C" void* memcpy(void* dst, const void* src, u32 n);

extern "C" {
void CloseAllMenus(void* menu);                            // close the open menus (main.dol)
void ShowSystemMessage(void* window, const char* text, int a); // show a message (main.dol)
extern void* gSystemMessageFrame;                               // the message window (main.dol)
}
extern const char* const gMsgNoWindDestination; // placeholder name

struct CItem;
CItem* FindItem(u16 id); // fn_3_5B744 (placeholder)

struct MenuSize {
    MenuSize(s16 ax, s16 ay) {
        x = ax;
        y = ay;
    }
    s16 x;
    s16 y;
};

// Wind destinations allowed (7 bits).
struct WindDestinations {
    bool None() const {
        for (int i = 1; i-- != 0;) {
            if (mBits[i]) {
                return false;
            }
        }
        return true;
    }
    bool Test(u32 i) const {
        if (i >= 7) {
            HANG();
        }
        return (1 << (i & 7)) & mBits[i >> 3];
    }

    s8 mBits[1];
};

// The destination menu (Menu_2.cpp, fn_3_704BC). Placeholder.
void OpenWindMenu(const MenuSize& size, CMyPlayer* owner, void* menu, s8 remote, const WindDestinations* dests);

class StateCCPWindMigration : public ActionStateCCP {
public:
    virtual void Update(CControllablePlayer* owner);
    virtual void Enter(CControllablePlayer* owner);
    virtual void Exit(CControllablePlayer* owner);
    virtual int GetId();
    void SetDestinations(const WindDestinations* dests);
    void Choose(CControllablePlayer* owner, s16 choice);

    /* 0x4 */ s16 mChoice;
    /* 0x6 */ WindDestinations mDests;
    /* 0x8 */ int mPhase;
    /* 0xC */ s8 mRemote;
    /* 0xE */ u16 mItem; // 0xFFFF: the technique
};

void StateCCPWindMigration::Enter(CControllablePlayer* owner) {
    mChoice = -1;
    if (mRemote) {
        mPhase = 1;
    } else {
        mPhase = 0;
        u16 id = owner->mId;
        if (NetMsgBegin(0x14C)) {
            NetMsgWriteU16(id);
            NetMsgEnd();
        }
    }
}

void StateCCPWindMigration::Update(CControllablePlayer* owner) {
    switch (mPhase) {
    case 0:
        break;
    case 1: {
        CMyPlayer* me = ToMyPlayer(owner);
        if (mDests.None()) {
            ShowSystemMessage(gSystemMessageFrame, gMsgNoWindDestination, 1);
            me->ReturnToNormal();
        } else {
            void* menu = mRemote ? me->mRemoteMenu : me->mMenu;
            OpenWindMenu(MenuSize(0xF0, 0x78), me, menu, mRemote, &mDests);
            mPhase = 2;
        }
        break;
    }
    case 2:
        break;
    }
}

void StateCCPWindMigration::Exit(CControllablePlayer* owner) {
    if (mRemote) {
        int choice = mChoice;
        u16 id = owner->mId;
        if (NetMsgBegin(0x11F)) {
            NetMsgWriteU16(id);
            NetMsgWriteS32(choice);
            NetMsgEnd();
        }
        CloseAllMenus(ToMyPlayer(owner)->mRemoteMenu);
    } else {
        CloseAllMenus(owner->mMenu);
    }
}

void StateCCPWindMigration::SetDestinations(const WindDestinations* dests) {
    memcpy(&mDests, dests, 1);
    mPhase = 1;
}

void StateCCPWindMigration::Choose(CControllablePlayer* owner, s16 choice) {
    if (choice == -1) {
        owner->ReturnToNormal();
        return;
    }
    int c = GetTechnique(0x96).mClass;
    if (c >= 0x1F) {
        HANG();
    }
    int cls = c;
    int n = 0;
    u32 i;
    for (i = 0; i < 7; i++) {
        if (mDests.Test(i)) {
            if (n == choice) {
                break;
            }
            n++;
        }
    }
    if (!mRemote) {
        if (mItem != 0xFFFF) {
            CItem* item = FindItem(mItem);
            if (item) {
                ToMyPlayer(owner)->UseItemTechnique(owner, item, 1, i);
            } else {
                owner->ReturnToNormal();
            }
        } else {
            owner->UseTechnique(0x96, &cls, owner, i);
        }
    } else {
        mChoice = i;
        owner->ReturnToNormal();
    }
}

int StateCCPWindMigration::GetId() {
    return 6;
}
