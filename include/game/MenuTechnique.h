#ifndef GAME_MENUTECHNIQUE_H
#define GAME_MENUTECHNIQUE_H

// The technique menus (MenuTechnique_Strategy.cpp, MenuTechniqueSub.cpp).
#include "game/RelMenu.h"
#include "game/StateCCP.h"

// A fixed set of N bits.
template <int N>
struct BitArray {
    void Clear() {
        for (int i = sizeof(mBits) - 1; i >= 0; i--) {
            mBits[i] = 0;
        }
    }
    void Set(u32 i, u8 on) {
        if (i >= N) {
            while (true) {
            }
        }
        if (on) {
            mBits[i >> 3] |= 1 << (i & 7);
        } else {
            mBits[i >> 3] &= ~(1 << (i & 7));
        }
    }
    bool Get(u32 i) const {
        if (i >= N) {
            while (true) {
            }
        }
        return (mBits[i >> 3] & (1 << (i & 7))) != 0;
    }

    s8 mBits[(N + 7) / 8];
};

class TechniqueArrayObserver {
public:
    virtual ~TechniqueArrayObserver() = 0;
    virtual void OnChanged() = 0;
};

inline TechniqueArrayObserver::~TechniqueArrayObserver() {}

// The player's techniques (at CControllablePlayer+0x480; unk_08BDC4.cpp).
// Names are placeholders.
struct TechniqueArray {
    void Sort();
    int IndexOf(u8 id) const {
        for (int i = 0; i < mCount; i++) {
            if (id == mIds[i]) {
                return i;
            }
        }
        return -1;
    }
    void AddObserver(TechniqueArrayObserver* observer);
    void RemoveObserver(TechniqueArrayObserver* observer);

    /* 0x00 */ u8 mIds[0x30];
    /* 0x30 */ int mCount;
    /* 0x34 */ TechniqueArrayObserver* mObserver;
};

class CTechniqueUser : public CControllablePlayer {
public:
    u8 CanUseTechnique(int id); // fn_3_1D720 (placeholder)
};

class MenuStrategyVariable : public MenuStrategy {
public:
    typedef int (*SelectHandler)(void* user, int sel);
    typedef int (*CancelHandler)(void* user);

    MenuStrategyVariable(void* user, SelectHandler onSelect, CancelHandler onCancel);

    virtual int Input(int sel, PlayerPad* pad);
    virtual void DrawItem(int index, const MenuPoint& pos, MenuFrame* frame) const;
    virtual bool IsSelectable(int index) const = 0;
    virtual void DrawEntry(int index, const MenuPoint& pos, MenuFrame* frame) const = 0;

    /* 0x08 */ void* mUser;
    /* 0x0C */ SelectHandler mOnSelect;
    /* 0x10 */ CancelHandler mOnCancel;
};

class MenuTechnique : public Menu {
public:
    typedef int (*SelectHandler)(CControllablePlayer* player, MenuTechnique* menu, u8 id);
    typedef int (*CancelHandler)(CControllablePlayer* player);

    class Strategy : public MenuStrategyVariable, public TechniqueArrayObserver {
    public:
        Strategy(MenuTechnique* menu);
        virtual int Input(int sel, PlayerPad* pad);
        virtual bool IsSelectable(int index) const;
        virtual void DrawEntry(int index, const MenuPoint& pos, MenuFrame* frame) const;
        virtual ~Strategy();
        virtual void OnChanged();

        void Init();
        void Refresh(CControllablePlayer* player);
        static int OnSelect(void* user, int sel);
        static int OnCancel(void* user);
        int Count() const;
        int TechAt(int index) const;

        /* 0x14 */ // TechniqueArrayObserver
        /* 0x18 */ TechniqueArray* mTechs;
        /* 0x1C */ BitArray<0xFB> mUsable; // a bit per entry
        /* 0x3C */ MenuTechnique* mMenu;
        /* 0x40 */ u8 mSelected;
    };

    MenuTechnique(CControllablePlayer* player, MenuStack* stack, SelectHandler onSelect, CancelHandler onCancel);
    virtual ~MenuTechnique();
    virtual Strategy* GetStrategy() = 0;
    virtual Strategy* GetStrategy2() = 0;

    /* 0x10 */ SelectHandler mOnSelect;
    /* 0x14 */ CancelHandler mOnCancel;
    /* 0x18 */ CControllablePlayer* mPlayer;
};

inline MenuTechnique::~MenuTechnique() {}

#endif
