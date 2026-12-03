// The god's kick menu (server MenuScroll unit; RTTI "MenuGodKick"): lists
// the connected players and calls back with the one chosen; with nobody
// connected it only logs a notice. Placeholder names.
// NONMATCHING: Open (95%): the menu position goes through a copied
// temporary (main.dol's MenuPoint has no constructor).
#include "types.h"
#include "game/main/Menu.h"
#include "game/GodState.h"

struct PoolView {
    u8 unk0[4];
    u8* mCells;
    u8 unk8[4];
    int mCellSize;
};

struct CellIter {
    CellIter(void* array, int start, int count);
    void Next();
    void* Get() { return mArray->mCells + mIndex * mArray->mCellSize; }

    PoolView* mArray;
    int unk4;
    int mEnd;
    int mIndex;
};

// A player as seen here: its ID, its name (vtable at 0x54) and its client.
class KickPlayer {
public:
    /* 0x000 */ u16 mId;
    /* 0x002 */ u8 unk2[0x52];
    /* 0x054 */ // vtable
    virtual void V08();
    virtual void V0C();
    virtual const char* GetName();
    u8 unk58[0x4EC - 0x58];
    /* 0x4EC */ void* mClient;
};

extern u8 gNetObjects[];
extern "C" {
void* fn_80013694(u32 size); // allocates
void* fn_8001983C(void* array, u16 id); // ObjArray: the object with an ID
void fn_8000C728(void* log, const char* text, int a); // adds a line to the message log
extern void* lbl_804D6FB8; // the message log
}
void* WorldKeyB(void* creature);

static inline MenuPoint Point(s16 x, s16 y) {
    MenuPoint p;
    p.x = x;
    p.y = y;
    return p;
}

typedef void (*KickCallback)(void* ctx, void* player);

class MenuGodKick : public MenuScroll {
public:
    MenuGodKick(const MenuPoint& pos, void* user, MenuStack* stack, const Desc* desc);
    static MenuGodKick* Open(s16 x, s16 y, void* ctx, KickCallback cb);
    static int OnChosen(void* user, MenuScroll* menu, int sel);
    static int OnCancel(void* user, MenuScroll* menu);

    /* 0x28 */ void* mCtx;
    /* 0x2C */ KickCallback mCb;
    /* 0x30 */ u16 mIds[0x23];
};

static MenuScroll::Strategy::Item sItems[0x23];
// MenuScroll::Desc as a plain aggregate (it derives from MenuGrid).
struct KickDesc {
    MenuGrid mGrid;
    const MenuScroll::Strategy::Item* mItems;
    MenuScroll::Strategy::CancelHandler mCancel;
};
static KickDesc sDesc = {{0x23, 0x14, 0x100, 0x335, 0x23, 1}, sItems, MenuGodKick::OnCancel};

MenuGodKick* MenuGodKick::Open(s16 x, s16 y, void* ctx, KickCallback cb) {
    KickPlayer* players[0x23];
    int count = 0;
    int k = 0;
    int j = 0;
    for (CellIter it = CellIter(gNetObjects, 0, 0x23); it.mIndex < it.mEnd; it.Next()) {
        KickPlayer* p = (KickPlayer*)it.Get();
        if (p->mClient) {
            count++;
            sItems[j].mLabel = p->GetName();
            sItems[j].mHandler = OnChosen;
            players[k] = p;
            k++;
            j++;
        }
    }
    if (count == 0) {
        fn_8000C728(lbl_804D6FB8, "\x82\xBD\x82\xA2\x82\xB5\x82\xE5\x82\xA4\x82\xC6\x82\xC8\x82\xE9 "
                                  "\x83\x76\x83\x8C\x83\x43\x83\x84\x81\x5B\x82\xAA\x82\xA2\x82\xDC\x82\xB9\x82\xF1",
                    1);
        return NULL;
    }
    sDesc.mGrid.Set(count, 10, 1, 0xD, 0x14);
    MenuGodKick* menu = new
        MenuGodKick(Point(x, y), NULL, (MenuStack*)gActingList.m1BC, (const Desc*)&sDesc);
    menu->mCtx = ctx;
    menu->mCb = cb;
    for (int i = 0; i < count; i++) {
        menu->mIds[i] = players[i]->mId;
    }
    return menu;
}

MenuGodKick::MenuGodKick(const MenuPoint& pos, void* user, MenuStack* stack, const Desc* desc)
    : MenuScroll(pos, user, stack, desc) {}

int MenuGodKick::OnChosen(void* user, MenuScroll* menu, int sel) {
    MenuGodKick* m = (MenuGodKick*)menu;
    void* p = fn_8001983C(gNetObjects, m->mIds[sel]);
    if (p) {
        m->mCb(m->mCtx, WorldKeyB(p));
    }
    return 1;
}

int MenuGodKick::OnCancel(void* user, MenuScroll* menu) {
    return 1;
}
