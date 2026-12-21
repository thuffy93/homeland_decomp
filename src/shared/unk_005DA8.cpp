// The world picker (client): the 49 world groups in a scroll menu, then
// the chosen group's worlds (unless it has just one), calling back with
// the world. Placeholder names.
// NONMATCHING: draft.
#ifdef MODULE_SERVER
#include "server/unk_005DA8.h"
#endif
#include "types.h"
#include "game/RelMenu.h"
#include "game/RelFrame.h"
#include "game/common.h"

extern "C" {
int fn_3_84644(int group);             // the group's first world (unk_084644.cpp)
u32 fn_3_8469C(int group);             // its world count
const char* fn_3_8473C(int world);     // a world's name
const char* fn_3_84774(int group);     // a group's name
Menu* MenuAtOffset(MenuStack* stack, Menu* menu, int offset); // a menu beside it on the stack (main.dol)
}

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

    /* 0x10 */ int mCursor;
    /* 0x14 */ u8 unk14[0x28 - 0x14];
};

typedef void (*WorldCallback)(void* user, int world);

extern "C" {
int fn_3_5E64(void* user, MenuScroll* menu, int sel);
int fn_3_5F80(void* user, MenuScroll* menu);
int fn_3_5F98(void* user, MenuScroll* menu, int sel);
int SelectedWorld(MenuScroll* menu);
}

static MenuScroll::Item sGroups[0x31];
static MenuScroll::Item sWorlds[0xD9];
static WorldCallback sCallback;

static MenuScroll::Desc sGroupDesc = {{0x31, 0x14, 0x114, 0xF6, 10, 1}, sGroups, fn_3_5F80};
static MenuScroll::Desc sWorldDesc = {{1, 0x14, 0x178, 0xF6, 10, 1}, sWorlds, 0};
static u8 sCancellable[8] = {1};

extern "C" MenuScroll* fn_3_5DA8(const MenuPoint& pos, void* user, MenuStack* stack, WorldCallback callback,
                                 u8 cancellable) {
    sCallback = callback;
    sCancellable[0] = cancellable;
    for (u32 i = 0; i < 0x31; i++) {
        sGroups[i].mLabel = fn_3_84774((s16)i);
        sGroups[i].mHandler = fn_3_5E64;
    }
    return new MenuScroll(pos, user, stack, (const TMenuFixDesc<void, MenuScroll>*)&sGroupDesc);
}

extern "C" int fn_3_5E64(void* user, MenuScroll* menu, int sel) {
    s16 group = sel;
    int first = fn_3_84644(group);
    u32 n = fn_3_8469C(group);
    if (n > 1) {
        sWorldDesc.mGrid.mCount = n;
        for (u32 i = 0; i < n; i++) {
            sWorlds[i].mLabel = fn_3_8473C((s16)(first + i));
            sWorlds[i].mHandler = fn_3_5F98;
        }
        MenuPoint pos(menu->mFrame->mX + 0x14, menu->mFrame->mY + 0x14);
        new MenuScroll(pos, user, menu->mStack, (const TMenuFixDesc<void, MenuScroll>*)&sWorldDesc);
        return 0;
    }
    sCallback(user, first);
    return 1;
}

extern "C" int fn_3_5F80(void* user, MenuScroll* menu) {
    return sCancellable[0] ? 1 : 0;
}

extern "C" int fn_3_5F98(void* user, MenuScroll* menu, int sel) {
    int choice = SelectedWorld(menu);
    sCallback(user, choice);
    return 2;
}

// The world chosen in the world menu (its group from the menu below).
extern "C" int SelectedWorld(MenuScroll* menu) {
    MenuScroll* groups = (MenuScroll*)MenuAtOffset(menu->mStack, menu, -1);
    if (!groups) {
        while (true) {
        }
    }
    int group = groups->mCursor;
    u32 sel = menu->mCursor;
    if (sel >= fn_3_8469C((s16)group)) {
        while (true) {
        }
    }
    return (s16)(fn_3_84644((s16)group) + sel);
}
