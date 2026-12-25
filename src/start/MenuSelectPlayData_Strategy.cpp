// The play-data select menu (start.rel): a fixed list (TMenuStrategyFix, the
// REL's copy of main.dol's template, game/main/Menu.h) on a shortcut grid
// whose cells are the items with a label. Names are placeholders.
#include "game/RelMenu.h"
#include "game/main/Pad.h"

extern "C" {
unsigned long strlen(const char* s);
int PrintfFontText(s16 x, s16 y, int color, const char* format, ...);
}

// The REL's view of a shortcut menu's description: the grid and which
// cells can be chosen (as in client MenuWorldFilterStrategy.cpp).
struct MenuShortcutDesc {
    MenuGrid mGrid;
    const s8* mCells;
};

class MenuFrameDiscrete : public MenuFrameRowCol {
public:
    MenuFrameDiscrete(const MenuPoint& pos, const MenuShortcutDesc* desc, Menu* menu, MenuStrategy* strategy) {
        Init(pos, desc, menu, strategy);
    }
    virtual ~MenuFrameDiscrete();
    void Init(const MenuPoint& pos, const MenuShortcutDesc* desc, Menu* menu, MenuStrategy* strategy);

    /* 0x5C */ u8 unk5C[0x70 - 0x5C];
};

template <class T, class M>
struct TMenuFixDesc;

// The pad handling of a fixed list menu (main.dol's template).
template <class T, class M>
class TMenuStrategyFix : public MenuStrategy {
public:
    typedef int (*Handler)(T* user, M* menu, int sel);
    typedef int (*CancelHandler)(T* user, M* menu);
    struct Item {
        const char* mLabel;
        Handler mHandler;
    };

    TMenuStrategyFix(M* menu, T* user, const TMenuFixDesc<T, M>* desc) {
        mMenu = menu;
        mUser = user;
        mItems = desc->mItems;
        mCancel = desc->mCancel;
    }

    virtual int Input(int sel, PlayerPad* pad);
    virtual int Close();
    virtual void DrawItem(int index, const MenuPoint& pos, MenuFrame* frame) const;

    /* 0x08 */ M* mMenu;
    /* 0x0C */ T* mUser;
    /* 0x10 */ const Item* mItems;
    /* 0x14 */ CancelHandler mCancel;
};

template <class T, class M>
int TMenuStrategyFix<T, M>::Input(int sel, PlayerPad* pad) {
    if (PadConfirmHeld(pad)) {
        mResult = sel;
        PlaySystemSound(0x10);
        if (mItems[sel].mHandler) {
            return mItems[sel].mHandler(mUser, mMenu, sel);
        }
        return 3;
    }
    if (PadCancelHeld(pad)) {
        int result = mCancel ? mCancel(mUser, mMenu) : 1;
        if (result) {
            PlaySystemSound(3);
        }
        mResult = -1;
        return result;
    }
    return 0;
}

template <class T, class M>
int TMenuStrategyFix<T, M>::Close() {
    mResult = -3;
    return mCancel ? mCancel(mUser, mMenu) : 1;
}

template <class T, class M>
void TMenuStrategyFix<T, M>::DrawItem(int index, const MenuPoint& pos, MenuFrame* frame) const {
    if (index >= 0) {
        PrintfFontText(pos.x, pos.y, 0, mItems[index].mLabel);
    }
}

template <class T, class M>
struct TMenuFixDesc : MenuGrid {
    /* 0x0C */ const typename TMenuStrategyFix<T, M>::Item* mItems;
    /* 0x10 */ typename TMenuStrategyFix<T, M>::CancelHandler mCancel;
};

class MenuSelectPlayData : public Menu {
public:
    typedef TMenuFixDesc<void, MenuSelectPlayData> Desc;

    class Strategy : public TMenuStrategyFix<void, MenuSelectPlayData> {
    public:
        Strategy(MenuSelectPlayData* menu, void* user, const Desc* desc)
            : TMenuStrategyFix<void, MenuSelectPlayData>(menu, user, desc) {}
        virtual void DrawItem(int index, const MenuPoint& pos, MenuFrame* frame) const;
    };

    MenuSelectPlayData(const MenuPoint& pos, void* user, MenuStack* stack, const Desc* desc);
    virtual ~MenuSelectPlayData() {}

    /* 0x10 */ Strategy mStrategy;
    /* 0x28 */ MenuShortcutDesc mShortcut;
    /* 0x38 */ s8 mCells[0x40]; // whether each item has a label
};

void MenuSelectPlayData::Strategy::DrawItem(int index, const MenuPoint& pos, MenuFrame* frame) const {
    if (index >= 0) {
        PrintfFontText(pos.x, pos.y, 0, mItems[index].mLabel);
    }
}

MenuSelectPlayData::MenuSelectPlayData(const MenuPoint& pos, void* user, MenuStack* stack, const Desc* desc)
    : Menu(stack), mStrategy(this, user, desc) {
    for (int i = 0; i < desc->mCount; i++) {
        if (strlen(desc->mItems[i].mLabel)) {
            mCells[i] = 1;
        } else {
            mCells[i] = 0;
        }
    }
    mShortcut.mGrid.mCount = desc->mCount;
    mShortcut.mGrid.mFontSize = desc->mFontSize;
    mShortcut.mGrid.mWidth = desc->mWidth;
    mShortcut.mGrid.mHeight = desc->mHeight;
    mShortcut.mGrid.mRows = desc->mRows;
    mShortcut.mGrid.mCols = desc->mCols;
    mShortcut.mCells = mCells;
    mFrame = new MenuFrameDiscrete(pos, &mShortcut, this, &mStrategy);
    Show();
}
