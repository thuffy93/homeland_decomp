// The wind migration's destination menu (client and alone): a scroll
// list of the allowed destinations; the choice (or a cancel, -1) goes to
// the host when the request came from there, and to the player's wind
// migration state. Placeholder names.

#include "types.h"
#ifdef MODULE_ALONE
#include "alone/MenuWindDestination.h"
#endif
#include "game/RelMenu.h"
#include "game/StateCCP.h"
#include "game/NetMsg.h"
#include "game/common.h"

extern "C" void* memcpy(void* dst, const void* src, u32 n);
extern const char* const gDestinationNames[7]; // the destinations' names

struct MenuSize {
    s16 x;
    s16 y;
};

// Wind destinations allowed (7 bits).
struct WindDestinations {
    WindDestinations() {
        for (int i = sizeof(mBits); i-- > 0;) {
            mBits[i] = 0;
        }
    }
    bool Test(u32 i) const {
        if (i >= 7) {
            while (true) {
            }
        }
        return (1 << (i & 7)) & mBits[i >> 3];
    }

    s8 mBits[1];
};

class StateCCPWindMigration : public ActionStateCCP {
public:
    void Choose(CControllablePlayer* owner, s16 choice);
};

class MenuScroll;
template <class T, class M>
struct TMenuFixDesc;

// A scroll list (main.dol).
class MenuScroll : public Menu {
public:
    typedef int (*Handler)(void* user, MenuScroll* menu, int sel);
    struct Item {
        const char* mLabel;
        Handler mHandler;
    };
    struct Desc {
        MenuGrid mGrid;
        Item* mItems;
        int (*mCancel)(void* user, MenuScroll* menu);
    };

    MenuScroll(const MenuPoint& pos, void* user, MenuStack* stack, const TMenuFixDesc<void, MenuScroll>* desc);

    /* 0x10 */ u8 mStrategy[0x28 - 0x10];
};

extern "C" {
int OnWindDestinationPicked(CControllablePlayer* p, MenuScroll* menu, int sel);
int OnWindDestinationCancel(CControllablePlayer* p, MenuScroll* menu);
}

static MenuScroll::Item sItems[7];
static MenuScroll* sMenu;
static s8 sRemote;
static WindDestinations sDests;

static MenuScroll::Desc sDesc = {{7, 0x14, 0x150, 0xC8, 8, 1}, sItems, (int (*)(void*, MenuScroll*))OnWindDestinationCancel};

void OpenWindMenu(const MenuSize& size, CMyPlayer* owner, void* menu, s8 remote, const WindDestinations* dests) {
    int n = 0;
    memcpy(&sDests, dests, 1);
    for (u32 i = 0; i < 7; i++) {
        if (dests->Test(i)) {
            sItems[n].mLabel = gDestinationNames[i];
            sItems[n].mHandler = (MenuScroll::Handler)OnWindDestinationPicked;
            n++;
        }
    }
    sRemote = remote;
    sDesc.mGrid.mCount = n;
    sMenu = new MenuScroll((const MenuPoint&)size, owner, (MenuStack*)menu,
                           (const TMenuFixDesc<void, MenuScroll>*)&sDesc);
    ((u8*)sMenu->mFrame)[0x36] = 1;
    ((u8*)sMenu->mFrame)[0x60] = 0;
}

extern "C" int OnWindDestinationPicked(CControllablePlayer* p, MenuScroll* menu, int sel) {
    u16 id;
    int k = 0;
    u32 i;
    for (i = 0; i < 7; i++) {
        if (sDests.Test(i)) {
            if (k == sel) {
                break;
            }
            k++;
        }
    }
    if (sRemote) {
        id = p->mId;
        if (NetMsgBegin(0x11F)) {
            NetMsgWriteU16(id);
            NetMsgWriteS32(i);
            NetMsgEnd();
        }
    }
    if (((ActionStateCCP*)p->mStates.Get())->GetId() == 6) {
        ((StateCCPWindMigration*)p->mStates.Get())->Choose(p, sel);
    }
    return 3;
}

extern "C" int OnWindDestinationCancel(CControllablePlayer* p, MenuScroll* menu) {
    if (sRemote) {
        u16 id = p->mId;
        if (NetMsgBegin(0x11F)) {
            NetMsgWriteU16(id);
            NetMsgWriteS32(-1);
            NetMsgEnd();
        }
    }
    if (((ActionStateCCP*)p->mStates.Get())->GetId() == 6) {
        ((StateCCPWindMigration*)p->mStates.Get())->Choose(p, -1);
    }
    return 3;
}
