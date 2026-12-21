// The god technique chase menu (client and server): the entries the caller
// passes (name, ID, an icon kind and flags), each with a bonded mark and
// either a second mark or its kind's icon. Confirm, cancel and close all
// report to the caller's handler.
// NONMATCHING: DrawItem (96.4%: the right edge is a CSE'd value in the
// original, coloured after frame and pos; as a named local it takes r31,
// and without one it is reloaded after the calls).
#ifdef MODULE_SERVER
// The server's copy defines the citizens' names first (the client's has
// them in a unit of their own, unk_087960).
#include "types.h"
#include "server/CitizenNames.h"
#include "shared/CitizenNames.inc"
#endif
#include "game/RelMenu.h"
#include "game/main/Pad.h"

extern "C" {
void* memcpy(void* dst, const void* src, unsigned long n);
int PrintfFontText(s16 x, s16 y, int color, const char* format, ...);
void GXSetChanMatColor(int chan, TextColor color);
void Setup2DTexturedTinted();
void fn_8002FAA4(int a, int b, TextColor color);
void EndPrims2D();
extern TextColor lbl_804D919C; // item colour
extern TextColor lbl_804D91A0; // greyed-out item colour
extern TextColor lbl_804D91A4; // mark colour, unfocused
extern TextColor lbl_804D5400; // mark colour, focused
}

// A texture to draw (main.dol). Placeholder.
struct TexDesc {
    u32 mWords[4];
};
extern "C" {
void EmitTexQuadS16(const TexDesc* texture, s16 x0, s16 y0, s16 x1, s16 y1, int flags); // a textured box (main.dol)
extern TexDesc lbl_800F47E8; // the "bonded" mark
extern TexDesc lbl_800F47F8; // the "not bonded" mark
extern TexDesc lbl_800F49D8; // the flag-2 mark
extern TexDesc lbl_800F4728; // the kind icons
extern TexDesc lbl_800F4738;
extern TexDesc lbl_800F4748;
extern TexDesc lbl_800F4758;
extern TexDesc lbl_800F4768;
}

static inline void SetColor(const TextColor& color) {
    GXSetChanMatColor(4, color);
}

// An entry the caller passes.
struct ChaseEntry {
    /* 0x00 */ char mName[0xE];
    /* 0x0E */ u16 mId;
    /* 0x10 */ s8 mKind; // icon, -1: none
    /* 0x11 */ u8 mFlags; // 1: bonded, 2: the second mark
};

class MenuGodTechChase;

class MenuGodTechChaseStrategy : public MenuStrategy {
public:
    MenuGodTechChaseStrategy(MenuGodTechChase* menu, void* user, const ChaseEntry* entries, int count);
    virtual int Input(int sel, PlayerPad* pad);
    virtual void DrawItem(int index, const MenuPoint& pos, MenuFrame* frame) const;
    virtual int Close();
    u16 SelectedId() const;

    /* 0x08 */ MenuGodTechChase* mMenu;
    /* 0x0C */ void* mUser;
    /* 0x10 */ ChaseEntry mEntries[35];
};

class MenuGodTechChase : public Menu {
public:
    typedef int (*Handler)(void* user, MenuGodTechChase* menu);

    MenuGodTechChase(const MenuPoint& pos, void* user, MenuStack* stack, const ChaseEntry* entries, int count,
                     Handler handler);
    virtual ~MenuGodTechChase();
    virtual int GetResult() { return mStrategy.mResult; }
    static int Notify(MenuGodTechChase* menu, void* user);

    /* 0x10 */ Handler mHandler;
    /* 0x14 */ MenuGodTechChaseStrategy mStrategy;
};

MenuGodTechChaseStrategy::MenuGodTechChaseStrategy(MenuGodTechChase* menu, void* user, const ChaseEntry* entries,
                                                   int count) {
    mMenu = menu;
    mUser = user;
    memcpy(mEntries, entries, sizeof(mEntries));
}

int MenuGodTechChaseStrategy::Input(int sel, PlayerPad* pad) {
    if (PadConfirmHeld(pad)) {
        mResult = sel;
        fn_80029D18(0x10);
        return MenuGodTechChase::Notify(mMenu, mUser);
    }
    if (PadCancelHeld(pad)) {
        fn_80029D18(3);
        mResult = -1;
        return MenuGodTechChase::Notify(mMenu, mUser);
    }
    return 0;
}

void MenuGodTechChaseStrategy::DrawItem(int index, const MenuPoint& pos, MenuFrame* frame) const {
    if (index < 0) {
        return;
    }
    SetColor((frame->mFrameFlags & 1) ? lbl_804D919C : lbl_804D91A0);
    PrintfFontText(pos.x, pos.y, 0, mEntries[index].mName);
    u8 flags = mEntries[index].mFlags;
    u8 second = flags & 2;
    u8 bonded = flags & 1;
    Setup2DTexturedTinted();
    fn_8002FAA4(1, 3, (frame->mFrameFlags & 1) ? lbl_804D5400 : lbl_804D91A4);
    int right = frame->mRight;
    EmitTexQuadS16(bonded ? &lbl_800F47E8 : &lbl_800F47F8, right - 0x48, pos.y - 2, right - 0x34, pos.y + 0x16, 0);
    EndPrims2D();
    if (second) {
        fn_8002FAA4(1, 3, (frame->mFrameFlags & 1) ? lbl_804D5400 : lbl_804D91A4);
        EmitTexQuadS16(&lbl_800F49D8, right - 0x30, pos.y - 2, right - 0x1C, pos.y + 0x16, 0);
        EndPrims2D();
        return;
    }
    const s8* kind = &mEntries[index].mKind;
    if (*kind == -1) {
        return;
    }
    TexDesc icons[5] = {lbl_800F4738, lbl_800F4768, lbl_800F4758, lbl_800F4748, lbl_800F4728};
    if (*kind < 5 && *kind >= 0) {
        fn_8002FAA4(1, 3, (frame->mFrameFlags & 1) ? lbl_804D5400 : lbl_804D91A4);
        EmitTexQuadS16(&icons[*kind], right - 0x30, pos.y, right - 0x18, pos.y + 0x18, 0);
        EndPrims2D();
    }
}

u16 MenuGodTechChaseStrategy::SelectedId() const {
    if (mResult == -1) {
        return 0xFFFF;
    }
    return mEntries[mResult].mId;
}

int MenuGodTechChaseStrategy::Close() {
    mResult = -1;
    return MenuGodTechChase::Notify(mMenu, mUser);
}

MenuGodTechChase::MenuGodTechChase(const MenuPoint& pos, void* user, MenuStack* stack, const ChaseEntry* entries,
                                   int count, Handler handler)
    : Menu(stack), mStrategy(this, user, entries, count) {
    MenuGrid grid = {count, 0x14, 0x114, 0x124, 12, 1};
    MenuFrame* frame = new MenuFrameScroll(pos, &grid, this, &mStrategy);
    mFrame = frame;
    Show();
    mHandler = handler;
    frame->SetTimeout(300, 0);
    mFrame->SetSize(mFrame->mRight - mFrame->mX + 0x20, mFrame->mBottom - mFrame->mY);
}

int MenuGodTechChase::Notify(MenuGodTechChase* menu, void* user) {
    return menu->mHandler(user, menu);
}

MenuGodTechChase::~MenuGodTechChase() {}
