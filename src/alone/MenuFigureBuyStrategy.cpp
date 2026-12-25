// The figure shop's buy menu (alone): the figures for sale that the player
// does not own yet, cheapest first, greyed out when unaffordable. The
// focused figure's description and the money (minus its price once
// chosen) are shown; buying asks for confirmation. Placeholder names.
#include "game/RelMenu.h"
#include "game/RelFrame.h"
#include "game/main/Pad.h"

extern "C" {
char* strcpy(char* dst, const char* src);
char* strcat(char* dst, const char* src);
void qsort(void* base, unsigned long count, unsigned long size, int (*compare)(const void*, const void*));
int PrintfFontText(s16 x, s16 y, int color, const char* format, ...);
int DrawFullWidthNumber(s16 x, s16 y, int value); // draw a number (main.dol)
void GXSetChanMatColor(int chan, TextColor color);
void FormatFullWidthNumber(int value, char* out);         // a number's text
void FormatFullWidthNumberRight(int value, char* out, int width);
u8 IsFigureUnlocked(int figure); // the figure is for sale
u8 IsFigureOwned(int figure); // the figure is owned
void SetFigureOwned(int figure); // owns the figure
void AddClearPoints(int amount); // adds money
extern int lbl_804D6DB0;      // the clear points
extern s16 lbl_804D7CDC;      // text layout (main.dol), placeholder
extern s16 lbl_804D7CE6;
extern TextColor lbl_804D919C; // item colour
extern TextColor lbl_804D91A0; // greyed-out item colour
extern const char* const lbl_2_rodata_3A9E8; // "buy"
}

class BackpackOwner;
void BackOutOfShop(BackpackOwner* owner);
extern "C" void SendFigureBought(BackpackOwner* owner, int figure); // shows the bought figure (placeholder)

// A figure's shop data (12 bytes).
struct FigureInfo {
    /* 0x0 */ const char* mName;
    /* 0x4 */ const char* mDesc;
    /* 0x8 */ int mPrice;
};
extern "C" const FigureInfo lbl_2_rodata_420C[15];

// A figure's fields, each through a bounds-checked accessor that returns
// the value: the original indexes the table again at every read (in
// CompareFigures both prices load from one table+8 base, which a reference
// to the entry does not give).
static inline const char* Name(int id) {
    if ((u8)id >= 15) {
        while (true) {
        }
    }
    return lbl_2_rodata_420C[id].mName;
}

static inline const char* Desc(int id) {
    if ((u8)id >= 15) {
        while (true) {
        }
    }
    return lbl_2_rodata_420C[id].mDesc;
}

static inline int Price(int id) {
    if ((u8)id >= 15) {
        while (true) {
        }
    }
    return lbl_2_rodata_420C[id].mPrice;
}

static inline MenuStack* StackOf(Menu* menu) {
    return menu->mStack;
}

static inline void SetColor(const TextColor& color) {
    GXSetChanMatColor(4, color);
}

static char sEmpty[4] = "";
static char sMoneyLabel[] = "\x83\x4E\x83\x8A\x83\x41\x83\x7C\x83\x43\x83\x93\x83\x67\x81\x46";
static char sMinus[] = " \x81\x7C ";
static const u8 sClosed = 0x40;
static const u8 sHidden = 0x20;

class MenuFigureBuyStrategy : public MenuStrategy {
public:
    MenuFigureBuyStrategy(Menu* menu, BackpackOwner* owner);
    ~MenuFigureBuyStrategy(); // not virtual: the original vtable has no slot for it
    virtual int Input(int sel, PlayerPad* pad);
    virtual void DrawItem(int index, const MenuPoint& pos, MenuFrame* frame) const;

    void MoneyText(char* out, int cost);
    void Confirm();

    /* 0x08 */ int mFigures[15];
    /* 0x44 */ Menu* mMenu;
    /* 0x48 */ BackpackOwner* mOwner;
    /* 0x4C */ FrameText* mDesc;
    /* 0x50 */ FrameText* mMoney;
};

class MenuFigureBuy : public Menu {
public:
    MenuFigureBuy(MenuStack* stack, BackpackOwner* owner);
    virtual ~MenuFigureBuy() {}

    /* 0x10 */ MenuFigureBuyStrategy mStrategy;
};

MenuFigureBuy::MenuFigureBuy(MenuStack* stack, BackpackOwner* owner) : Menu(stack), mStrategy(this, owner) {
    MenuPoint pos(0x14, 0x8C);
    int i;
    int count;
    for (i = 0, count = 0; i < 15; i++) {
        if (IsFigureUnlocked(i) && !IsFigureOwned(i)) {
            count++;
        }
    }
    MenuGrid grid;
    grid.Set(count, 8, 1, 8, 0x14);
    grid.mWidth = 0x140;
    mFrame = new MenuFrameScroll(pos, &grid, this, &mStrategy);
    Show();
    mFrame->mWrap = 1;
    ((u8*)mFrame)[0x60] = 0;
}

int CompareFigures(const void* a, const void* b);

MenuFigureBuyStrategy::MenuFigureBuyStrategy(Menu* menu, BackpackOwner* owner) {
    mOwner = owner;
    mMenu = menu;
    for (int i = 0; i < 15; i++) {
        mFigures[i] = 0xFF;
    }
    int i;
    int count;
    for (i = 0, count = 0; i < 15; i++) {
        if (IsFigureUnlocked(i) && !IsFigureOwned(i)) {
            mFigures[count++] = i;
        }
    }
    qsort(mFigures, count, 4, CompareFigures);
    mResult = 0;
    mDesc = new FrameText(0x24, 0x184, sEmpty);
    mMoney = new FrameText(0x62, 0x5A, sEmpty);
}

MenuFigureBuyStrategy::~MenuFigureBuyStrategy() {
    if (mDesc) {
        mDesc->mFlags |= sClosed;
        mDesc = 0;
    }
    if (mMoney) {
        mMoney->mFlags |= sClosed;
        mMoney = 0;
    }
}

// Cheapest first, then by number.
int CompareFigures(const void* a, const void* b) {
    int fa = *(const int*)a;
    int pa = Price(fa);
    int fb = *(const int*)b;
    int pb = Price(fb);
    if (pa < pb) {
        return -1;
    }
    if (pa > pb) {
        return 1;
    }
    if (fa < fb) {
        return -1;
    }
    return fa > fb;
}

void MenuFigureBuyStrategy::MoneyText(char* out, int cost) {
    char num[100];
    FormatFullWidthNumber(lbl_804D6DB0, num);
    strcpy(out, sMoneyLabel);
    strcat(out, num);
    if (cost) {
        FormatFullWidthNumberRight(cost, num, 10);
        strcat(out, sMinus);
        strcat(out, num);
    }
}

void MenuFigureBuyStrategy::DrawItem(int index, const MenuPoint& pos, MenuFrame* frame) const {
    if (index == -1) {
        return;
    }
    int id = mFigures[index];
    if (id == 0xFF) {
        return;
    }
    int price = Price(id);
    lbl_804D7CDC = 0x140;
    lbl_804D7CE6 = 2;
    if (lbl_804D6DB0 >= price && (mMenu->mFlags & 1)) {
        SetColor(lbl_804D919C);
    } else {
        SetColor(lbl_804D91A0);
    }
    PrintfFontText(pos.x, pos.y, 0, Name(id));
    DrawFullWidthNumber(pos.x + 0x103, pos.y, Price(id));
}

int MenuFigureBuyStrategy::Input(int sel, PlayerPad* pad) {
    char text[100];
    int id = mFigures[sel];
    if (id != 0xFF) {
        if (mDesc) {
            mDesc->mFlags &= ~0x20;
            mDesc->SetCode((int)Desc(id));
        }
    } else if (mDesc) {
        mDesc->mFlags |= sHidden;
    }
    if (mMenu->mFlags & 1) {
        MoneyText(text, 0);
        mMoney->SetCode((int)text);
    }
    if (PadConfirmHeld(pad)) {
        if (id != 0xFF) {
            int money = lbl_804D6DB0; // read before the price's bounds check
            if (money >= Price(id)) {
                PlaySystemSound(0x10);
                mResult = sel;
                Confirm();
                MoneyText(text, Price(id));
                mMoney->SetCode((int)text);
                return 0;
            }
        }
        PlaySystemSound(0x12);
    } else if (PadCancelHeld(pad)) {
        PlaySystemSound(3);
        mResult = -1;
        BackOutOfShop(mOwner);
        return 1;
    }
    return 0;
}

// Defined after Confirm, where the original has it.
static int CancelFigureBuy(void* user, MenuScrollVariable* menu);

// Buys the chosen figure.
static int BuyFigure(void* user, MenuScrollVariable* menu) {
    MenuFigureBuyStrategy* s = (MenuFigureBuyStrategy*)user;
    int id = s->mFigures[s->mResult];
    SetFigureOwned(id);
    AddClearPoints(-Price(id));
    SendFigureBought(s->mOwner, id);
    return 3;
}

void MenuFigureBuyStrategy::Confirm() {
    static MenuScrollVariableStrategy::Item sItems[1] = {{lbl_2_rodata_3A9E8, 0, BuyFigure}};
    static const MenuScrollVariable::Desc sDesc = {{1, 0x14, 0x9C, 0x27, 1, 1}, sItems, CancelFigureBuy};
    new MenuScrollVariable(MenuPoint(0x140, 0x8C), this, StackOf(mMenu), &sDesc);
}

static int CancelFigureBuy(void* user, MenuScrollVariable* menu) {
    return 1;
}
