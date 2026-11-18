// The technique menu (alone and client): the player's techniques, sorted,
// with the ones the player cannot use now greyed out. It follows changes
// to the technique list, keeping the cursor on the chosen technique.
// NONMATCHING: the strategy's constructor (99.4%) and Refresh (99.8%) (the
// bit array's zero is loaded one instruction later), and DrawEntry (98.9%:
// the original copies the green colour as a word through the pointer
// Color's constructor returns).
#include "game/RelMenu.h"
#include "game/StateCCP.h"
#include "game/common.h"

extern "C" {
Menu* fn_80015AAC(MenuStack* stack, Menu* menu, s16 offset); // the menu offset places above (main.dol)
void fn_800159E8(MenuStack* stack, Menu* menu);                // closes menus down to menu (main.dol)
int fn_8002DF28(s16 x, s16 y, int color, const char* format, ...);
void GXSetChanMatColor(int chan, TextColor color);
extern TextColor lbl_804D919C; // item colour
extern TextColor lbl_804D91A0; // greyed-out item colour
}
extern const char* const gMsgNoTechniques; // placeholder name
const char* AbioName(int id);

static inline void SetColor(const TextColor& color) {
    GXSetChanMatColor(4, color);
}

// Techniques 0x9D-0xAF are drawn in green when usable.
static inline bool IsSpecialTechnique(int id) {
    return id >= 0x9D && id <= 0xAF;
}

static inline const TextColor& AsTextColor(const Color& color) {
    return *(const TextColor*)&color;
}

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

MenuTechnique::Strategy::Strategy(MenuTechnique* menu) : MenuStrategyVariable(this, OnSelect, OnCancel) {
    mUsable.Clear();
    mMenu = menu;
    mTechs = (TechniqueArray*)((u8*)mMenu->mPlayer + 0x480);
    mSelected = 0;
}

MenuTechnique::Strategy::~Strategy() {
    mTechs->RemoveObserver(this);
}

void MenuTechnique::Strategy::Init() {
    Refresh(mMenu->mPlayer);
    mTechs->AddObserver(this);
}

void MenuTechnique::Strategy::OnChanged() {
    Refresh(mMenu->mPlayer);
    int found = mTechs->IndexOf(mSelected);
    if (found != -1) {
        mMenu->mFrame->SetCursor(found);
    } else {
        Menu* above = fn_80015AAC(mMenu->mStack, mMenu, 1);
        if (above) {
            fn_800159E8(mMenu->mStack, above);
        }
    }
}

void MenuTechnique::Strategy::Refresh(CControllablePlayer* player) {
    if (!player) {
        while (true) {
        }
    }
    mTechs->Sort();
    mUsable.Clear();
    int n = Count();
    for (int i = 0; i < n; i++) {
        mUsable.Set(i, ((CTechniqueUser*)player)->CanUseTechnique(TechAt(i)));
    }
    ((MenuFrameRowCol*)mMenu->mFrame)->SetCount(Count());
}

int MenuTechnique::Strategy::OnSelect(void* user, int sel) {
    Strategy* self = (Strategy*)user;
    MenuTechnique* menu = self->mMenu;
    if (menu->mOnSelect) {
        return menu->mOnSelect(menu->mPlayer, menu, self->TechAt(sel));
    }
    return 0;
}

int MenuTechnique::Strategy::OnCancel(void* user) {
    MenuTechnique* menu = ((Strategy*)user)->mMenu;
    if (menu->mOnCancel) {
        return menu->mOnCancel(menu->mPlayer);
    }
    return 1;
}

int MenuTechnique::Strategy::Count() const {
    return mTechs->mCount;
}

int MenuTechnique::Strategy::TechAt(int index) const {
    if (Count() == 0) {
        return 0;
    }
    TechniqueArray* techs = mTechs;
    if (index < 0 || index >= techs->mCount) {
        while (true) {
        }
    }
    return techs->mIds[index];
}

int MenuTechnique::Strategy::Input(int sel, PlayerPad* pad) {
    if (Count() > 0) {
        mSelected = TechAt(sel);
    } else {
        mSelected = 0;
    }
    return MenuStrategyVariable::Input(sel, pad);
}

void MenuTechnique::Strategy::DrawEntry(int index, const MenuPoint& pos, MenuFrame* frame) const {
    if (Count() == 0 && index == -1) {
        SetColor((frame->mFrameFlags & 1) ? lbl_804D919C : lbl_804D91A0);
        fn_8002DF28(pos.x, pos.y, 0, gMsgNoTechniques);
        return;
    }
    int id = TechAt(index);
    if (!id) {
        fn_8002DF28(pos.x, pos.y, 0, "UNKNOWN");
        return;
    }
    if (IsSpecialTechnique(id) && IsSelectable(index)) {
        TextColor color = AsTextColor(Color(0, 0x80, 0, 0xFF));
        GXSetChanMatColor(4, color);
    }
    const char* name = AbioName(id);
    fn_8002DF28(pos.x, pos.y, 0, name);
}

bool MenuTechnique::Strategy::IsSelectable(int index) const {
    if (Count() == 0) {
        return 0;
    }
    return mUsable.Get(index);
}

MenuTechnique::MenuTechnique(CControllablePlayer* player, MenuStack* stack, SelectHandler onSelect,
                             CancelHandler onCancel)
    : Menu(stack) {
    mPlayer = player;
    mOnSelect = onSelect;
    mOnCancel = onCancel;
}

MenuTechnique::~MenuTechnique() {}
