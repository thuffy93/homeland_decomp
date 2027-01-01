// The list of techniques a master can teach (alone and client), sorted,
// with confirm, cancel and close handlers.
#include "game/RelMenu.h"
#include "game/main/Pad.h"

extern "C" {
int PrintfFontText(s16 x, s16 y, int color, const char* format, ...);
void GXSetChanMatColor(int chan, TextColor color);
long labs(long x);
extern TextColor gItemTextColor; // item colour
extern TextColor gItemTextColorDim; // greyed-out item colour
}
extern const char* const gMsgNoMasterTechniques; // placeholder name
const char* AbioName(int id);
void SortTechniques(u8* ids, int count); // CAbio.cpp (placeholder)

static inline void SetColor(const TextColor& color) {
    GXSetChanMatColor(4, color);
}

// MenuFrameScrollView.cpp.
class MenuFrameScrollView : public MenuFrameScroll {
public:
    MenuFrameScrollView(const MenuPoint& pos, const MenuGrid* grid, Menu* menu, MenuStrategy* strategy) {
        Init(pos, grid, menu, strategy);
    }
    void Init(const MenuPoint& pos, const MenuGrid* grid, Menu* menu, MenuStrategy* strategy);
    virtual ~MenuFrameScrollView();
};

class MenuMasterTechList;

class MenuMasterTechListStrategy : public MenuStrategy {
public:
    MenuMasterTechListStrategy(MenuMasterTechList* menu, int count, const u8* ids);
    ~MenuMasterTechListStrategy();
    virtual int Input(int sel, PlayerPad* pad);
    virtual void DrawItem(int index, const MenuPoint& pos, MenuFrame* frame) const;
    virtual int Close();

    /* 0x08 */ MenuMasterTechList* mMenu;
    /* 0x0C */ int mCount;
    /* 0x10 */ u8 mIds[0x30];
};

class MenuMasterTechList : public Menu {
public:
    typedef void (*Handler)(void* user);

    MenuMasterTechList(void* user, MenuStack* stack, int count, const u8* ids, Handler onConfirm,
                       Handler onCancel, Handler onClose);
    virtual ~MenuMasterTechList();

    /* 0x10 */ MenuMasterTechListStrategy mStrategy;
    /* 0x50 */ Handler mOnConfirm;
    /* 0x54 */ Handler mOnCancel;
    /* 0x58 */ Handler mOnClose;
    /* 0x5C */ void* mUser;
};

MenuMasterTechListStrategy::MenuMasterTechListStrategy(MenuMasterTechList* menu, int count, const u8* ids) {
    mMenu = menu;
    mCount = count;
    for (int i = 0; i < count; i++) {
        mIds[i] = *ids++;
    }
    SortTechniques(mIds, count);
}

MenuMasterTechListStrategy::~MenuMasterTechListStrategy() {}

int MenuMasterTechListStrategy::Input(int sel, PlayerPad* pad) {
    if (PadConfirmHeld(pad)) {
        PlaySystemSound(0x10);
        mMenu->mOnConfirm(mMenu->mUser);
        return 1;
    }
    if (PadCancelHeld(pad)) {
        PlaySystemSound(3);
        mMenu->mOnCancel(mMenu->mUser);
        return 1;
    }
    return 0;
}

int MenuMasterTechListStrategy::Close() {
    mMenu->mOnClose(mMenu->mUser);
    return 1;
}

void MenuMasterTechListStrategy::DrawItem(int index, const MenuPoint& pos, MenuFrame* frame) const {
    if (index == -1) {
        SetColor((frame->mFrameFlags & 1) ? gItemTextColor : gItemTextColorDim);
        PrintfFontText(pos.x, pos.y, 0, gMsgNoMasterTechniques);
        return;
    }
    if (frame->mFrameFlags & 1) {
        GXSetChanMatColor(4, gItemTextColor);
    } else {
        GXSetChanMatColor(4, gItemTextColorDim);
    }
    const char* name = AbioName(mIds[index]);
    PrintfFontText(pos.x, pos.y, 0, name);
}

MenuMasterTechList::MenuMasterTechList(void* user, MenuStack* stack, int count, const u8* ids, Handler onConfirm,
                                       Handler onCancel, Handler onClose)
    : Menu(stack), mStrategy(this, count, ids) {
    mUser = user;
    mOnConfirm = onConfirm;
    mOnCancel = onCancel;
    mOnClose = onClose;
    MenuGrid grid = {count, 0x14, 0x13C, 0xF6, 10, 1};
    mFrame = new MenuFrameScrollView(MenuPoint(0x64, 0x64), &grid, this, &mStrategy);
    Show();
    int height = labs(mFrame->mBottom - mFrame->mY);
    mFrame->SetSize(0xD8, height);
    ((MenuFrameScroll*)mFrame)->mPaging = 0;
}

MenuMasterTechList::~MenuMasterTechList() {}
