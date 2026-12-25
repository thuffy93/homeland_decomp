// The god technique chase menu (client and server): the entries the caller
// passes (name, ID, an icon kind and flags), each with a bonded mark and
// either a second mark or its kind's icon. Confirm, cancel and close all
// report to the caller's handler.
#ifdef MODULE_SERVER
// The server's copy defines the citizens' names first (the client's has
// them in a unit of their own, CitizenNames).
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
void BeginTexQuadsColored(int a, int b, TextColor color);
void EndPrims2D();
extern TextColor gItemTextColor; // item colour
extern TextColor gItemTextColorDim; // greyed-out item colour
extern TextColor gUnfocusedWindowColor; // mark colour, unfocused
extern TextColor gFocusedWindowColor; // mark colour, focused
}

// A texture to draw (main.dol). Placeholder.
struct TexDesc {
    u32 mWords[4];
};
extern "C" {
void EmitTexQuadS16(const TexDesc* texture, s16 x0, s16 y0, s16 x1, s16 y1, int flags); // a textured box (main.dol)
extern TexDesc kRectFaceSmiling; // the "bonded" mark
extern TexDesc kRectFaceSleeping; // the "not bonded" mark
extern TexDesc kRectDevilFace; // the flag-2 mark
extern TexDesc kRectTeamRabbit; // the kind icons
extern TexDesc kRectTeamCrab;
extern TexDesc kRectTeamBear;
extern TexDesc kRectTeamFrog;
extern TexDesc kRectTeamTiger;
}

static inline void SetColor(const TextColor& color) {
    GXSetChanMatColor(4, color);
}

static inline int FrameRight(const MenuFrame* frame) {
    return frame->mRight;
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
    MenuGodTechChaseStrategy(MenuGodTechChase* menu, void* user, const ChaseEntry* entries, s16 count);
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

    MenuGodTechChase(const MenuPoint& pos, void* user, MenuStack* stack, const ChaseEntry* entries, s16 count,
                     Handler handler);
    virtual ~MenuGodTechChase();
    virtual int GetResult() { return mStrategy.mResult; }
    static int Notify(MenuGodTechChase* menu, void* user);

    /* 0x10 */ Handler mHandler;
    /* 0x14 */ MenuGodTechChaseStrategy mStrategy;
};

MenuGodTechChaseStrategy::MenuGodTechChaseStrategy(MenuGodTechChase* menu, void* user, const ChaseEntry* entries,
                                                   s16 count) {
    mMenu = menu;
    mUser = user;
    memcpy(mEntries, entries, sizeof(mEntries));
}

int MenuGodTechChaseStrategy::Input(int sel, PlayerPad* pad) {
    if (PadConfirmHeld(pad)) {
        mResult = sel;
        PlaySystemSound(0x10);
        return MenuGodTechChase::Notify(mMenu, mUser);
    }
    if (PadCancelHeld(pad)) {
        PlaySystemSound(3);
        mResult = -1;
        return MenuGodTechChase::Notify(mMenu, mUser);
    }
    return 0;
}

void MenuGodTechChaseStrategy::DrawItem(int index, const MenuPoint& pos, MenuFrame* frame) const {
    if (index < 0) {
        return;
    }
    SetColor((frame->mFrameFlags & 1) ? gItemTextColor : gItemTextColorDim);
    PrintfFontText(pos.x, pos.y, 0, mEntries[index].mName);
    u8 flags = mEntries[index].mFlags;
    u8 second = flags & 2;
    u8 bonded = flags & 1;
    Setup2DTexturedTinted();
    BeginTexQuadsColored(1, 3, (frame->mFrameFlags & 1) ? gFocusedWindowColor : gUnfocusedWindowColor);
    int right = FrameRight(frame);
    EmitTexQuadS16(bonded ? &kRectFaceSmiling : &kRectFaceSleeping, right - 0x48, pos.y - 2, right - 0x34, pos.y + 0x16, 0);
    EndPrims2D();
    if (second) {
        BeginTexQuadsColored(1, 3, (frame->mFrameFlags & 1) ? gFocusedWindowColor : gUnfocusedWindowColor);
        EmitTexQuadS16(&kRectDevilFace, right - 0x30, pos.y - 2, right - 0x1C, pos.y + 0x16, 0);
        EndPrims2D();
        return;
    }
    if (mEntries[index].mKind == -1) {
        return;
    }
    TexDesc icons[5] = {kRectTeamCrab, kRectTeamTiger, kRectTeamFrog, kRectTeamBear, kRectTeamRabbit};
    if (mEntries[index].mKind < 5 && mEntries[index].mKind >= 0) {
        BeginTexQuadsColored(1, 3, (frame->mFrameFlags & 1) ? gFocusedWindowColor : gUnfocusedWindowColor);
        EmitTexQuadS16(&icons[mEntries[index].mKind], right - 0x30, pos.y, right - 0x18, pos.y + 0x18, 0);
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
                                   s16 count, Handler handler)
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
