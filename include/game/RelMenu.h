#ifndef GAME_RELMENU_H
#define GAME_RELMENU_H

// The REL code's view of main.dol's menu and frame classes, for REL menus
// built on them. It differs from main.dol's own headers
// (include/game/main/Menu.h, Frame.h) where the REL objects show it:
// Menu::GetResult is inline (its weak copy, GetResult__4MenuFv, fills that
// slot in about forty REL menu vtables) and MenuFrame has an inline
// constructor. The frame classes are in game/RelFrame.h. Do not include it
// together with game/main/Menu.h.

#include "game/RelFrame.h"

struct PlayerPad;

class MenuStack;
class Menu;

extern "C" void* fn_80013694(unsigned long size); // Menu's operator new (main.dol)

// A point or size in screen pixels.
struct MenuPoint {
    MenuPoint() {}
    MenuPoint(u16 ax, u16 ay) {
        x = ax;
        y = ay;
    }
    u16 x;
    u16 y;
};

class MenuFrame : public Frame {
public:
    static void* operator new(unsigned long size);

    MenuFrame() {
        mMenu = 0;
        mStrategy = 0;
        mCaption = 0;
    }
    virtual ~MenuFrame();
    virtual void Update();
    virtual void Draw();
    virtual void SetCursor(int cursor); // slot 0x18
    virtual int Close();                // slot 0x1C
    virtual int Input(PlayerPad* pad);  // slot 0x20

    // Sets the item text size and colour.
    void BeginText() const;

    /* 0x18 */ Menu* mMenu;
    /* 0x1C */ void* mStrategy;
    /* 0x20 */ void* mCaption;
    /* 0x24 */ int mStyle;
    /* 0x28 */ int mPadMode;
    /* 0x2C */ u8 mAnimate;
    /* 0x2D */ u8 mShowArrow;
    /* 0x2E */ s16 mArrowTimer;
    /* 0x30 */ s16 mArrowFrame;
    /* 0x32 */ u16 mFontSize;
    /* 0x34 */ s16 mCursor;
    /* 0x36 */ u8 mWrap;
    /* 0x37 */ u8 mShowCursor;
    /* 0x38 */ s16 mTimeout;
    /* 0x3A */ s16 mTimeLeft;
    /* 0x3C */ u16 mOpenTimer;
    /* 0x3E */ u16 mFrameFlags; // 1: focused
    /* 0x40 */ s8 mTimeoutFixed;
};

class MenuStrategy;

// A row/column layout description.
struct MenuGrid {
    // Sizes the window for count items of chars characters.
    void Set(u16 count, s16 rows, s16 cols, int chars, int fontSize);

    /* 0x0 */ u16 mCount;
    /* 0x2 */ u16 mFontSize;
    /* 0x4 */ u16 mWidth;
    /* 0x6 */ u16 mHeight;
    /* 0x8 */ s16 mRows;
    /* 0xA */ s16 mCols;
};

// A frame laying its items out in rows and columns.
class MenuFrameRowCol : public MenuFrame {
public:
    MenuFrameRowCol() {}
    virtual ~MenuFrameRowCol() {}
    virtual void Draw();
    virtual int Input(PlayerPad* pad);
    virtual void SetCount(int count); // slot 0x24

    /* 0x44 */ u8 _44[0x5C - 0x44];
};

// A row/column frame that scrolls through more items than it shows.
class MenuFrameScroll : public MenuFrameRowCol {
public:
    MenuFrameScroll(const MenuPoint& pos, const MenuGrid* grid, Menu* menu, MenuStrategy* strategy) {
        Init(pos, grid, menu, strategy);
    }
    virtual ~MenuFrameScroll();
    void Init(const MenuPoint& pos, const MenuGrid* grid, Menu* menu, MenuStrategy* strategy);

    /* 0x5C */ u8 _5C[0x68 - 0x5C];
};

// How a menu reacts to the pad: mResult is the chosen item, -1 when
// cancelled.
class MenuStrategy {
public:
    MenuStrategy() : mResult(-2) {}

    /* 0x0 */ int mResult;
    /* 0x4 */ // vtable

    virtual int Input(int sel, PlayerPad* pad);
    virtual void DrawItem(int index, const MenuPoint& pos, MenuFrame* frame) const;
    virtual int Close();
};

class Menu {
public:
    static void* operator new(unsigned long size) { return fn_80013694(size); }
    static void operator delete(void* p);

    Menu(MenuStack* stack);
    void Show();
    // Closes the menu after frames frames (see MenuFrame::SetTimeout).
    void SetTimeout(s16 frames, s8 fixed);

    /* 0x0 */ u32 mFlags;
    /* 0x4 */ MenuStack* mStack;
    /* 0x8 */ MenuFrame* mFrame;
    /* 0xC */ // vtable

    virtual ~Menu();
    virtual void Update();
    virtual int GetResult() { return 0; }
};

class MenuScrollVariable;

// The pad handling of MenuScrollVariable (main.dol unk_80014EE4).
class MenuScrollVariableStrategy : public MenuStrategy {
public:
    typedef bool (*Check)(void* user, MenuScrollVariable* menu, s16 index, const char** label);
    typedef int (*Handler)(void* user, MenuScrollVariable* menu);
    typedef int (*CancelHandler)(void* user, MenuScrollVariable* menu);
    struct Item {
        const char* mLabel;
        Check mCheck;
        Handler mHandler;
    };
    struct Desc {
        /* 0x00 */ MenuGrid mGrid;
        /* 0x0C */ const Item* mItems;
        /* 0x10 */ CancelHandler mCancel;
    };

    virtual int Input(int sel, PlayerPad* pad);
    virtual void DrawItem(int index, const MenuPoint& pos, MenuFrame* frame) const;
    virtual int Close();

    /* 0x08 */ MenuScrollVariable* mMenu;
    /* 0x0C */ void* mUser;
    /* 0x10 */ const Item* mItems;
    /* 0x14 */ CancelHandler mCancel;
};

// A scrolling menu whose items can be disabled or relabelled.
class MenuScrollVariable : public Menu {
public:
    typedef MenuScrollVariableStrategy::Desc Desc;

    MenuScrollVariable(const MenuPoint& pos, void* user, MenuStack* stack, const Desc* desc);
    virtual ~MenuScrollVariable() {}
    virtual int GetResult() { return mStrategy.mResult; }

    /* 0x10 */ MenuScrollVariableStrategy mStrategy;
};

typedef int (*MenuYesNoCallback)(void* user, int result);

// A yes/no question (main.dol unk_800161CC).
class MenuYesNo : public Menu {
public:
    MenuYesNo(const MenuPoint& pos, void* user, MenuStack* stack, MenuYesNoCallback callback, u8 a, u8 b);
    void SetText(const char* text);

    /* 0x10 */ u8 _10[0x38 - 0x10];
};

#endif
