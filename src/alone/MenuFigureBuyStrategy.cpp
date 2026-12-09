// The figure shop's buy menu (alone): the figures for sale that the player
// does not own yet, cheapest first, greyed out when unaffordable. The
// focused figure's description and the money (minus its price once
// chosen) are shown; buying asks for confirmation. Placeholder names.
// NONMATCHING: draft.
#include "game/RelMenu.h"
#include "game/RelFrame.h"
#include "game/main/Pad.h"

extern "C" {
char* strcpy(char* dst, const char* src);
char* strcat(char* dst, const char* src);
void qsort(void* base, unsigned long count, unsigned long size, int (*compare)(const void*, const void*));
int fn_8002DF28(s16 x, s16 y, int color, const char* format, ...);
int fn_8002DFF0(s16 x, s16 y, int value); // draw a number (main.dol)
void GXSetChanMatColor(int chan, TextColor color);
void fn_8001B56C(int value, char* out);         // a number's text
void fn_8001B600(int value, char* out, int width);
u8 fn_80006D98(int figure); // the figure is for sale
u8 fn_80006D30(int figure); // the figure is owned
void fn_80006D68(int figure); // owns the figure
void fn_80006A80(int amount); // adds money
extern int lbl_804D6DB0;      // the money
extern s16 lbl_804D7CDC;      // text layout (main.dol), placeholder
extern s16 lbl_804D7CE6;
extern TextColor lbl_804D919C; // item colour
extern TextColor lbl_804D91A0; // greyed-out item colour
extern const char* const lbl_2_rodata_3A9E8; // "buy"
}

class BackpackOwner;
void BackOutOfShop(BackpackOwner* owner);
extern "C" void fn_2_4B554(BackpackOwner* owner, int figure); // shows the bought figure (placeholder)

// A figure's shop data (12 bytes).
struct FigureInfo {
    /* 0x0 */ const char* mName;
    /* 0x4 */ const char* mDesc;
    /* 0x8 */ int mPrice;
};
extern "C" const FigureInfo lbl_2_rodata_420C[15];

static inline const FigureInfo& Figure(int id) {
    if ((u8)id >= 15) {
        while (true) {
        }
    }
    return lbl_2_rodata_420C[id];
}

static inline void SetColor(const TextColor& color) {
    GXSetChanMatColor(4, color);
}

static inline bool IsBuyable(int id) {
    return fn_80006D98(id) && !fn_80006D30(id);
}

static char sEmpty[4] = "";
static char sMoneyLabel[] = "\x83\x4E\x83\x8A\x83\x41\x83\x7C\x83\x43\x83\x93\x83\x67\x81\x46";
static char sMinus[] = " \x81\x7C ";
static const u8 sClosed = 0x40;
static const u8 sHidden = 0x20;

class MenuFigureBuyStrategy : public MenuStrategy {
public:
    MenuFigureBuyStrategy(Menu* menu, BackpackOwner* owner);
    virtual ~MenuFigureBuyStrategy();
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
    u16 count = 0;
    for (int i = 0; i < 15; i++) {
        if (IsBuyable(i)) {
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
    int count = 0;
    for (int i = 0; i < 15; i++) {
        if (IsBuyable(i)) {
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
    int pa = Figure(fa).mPrice;
    int fb = *(const int*)b;
    int pb = Figure(fb).mPrice;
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
    fn_8001B56C(lbl_804D6DB0, num);
    strcpy(out, sMoneyLabel);
    strcat(out, num);
    if (cost) {
        fn_8001B600(cost, num, 10);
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
    const FigureInfo& f = Figure(id);
    lbl_804D7CDC = 0x140;
    lbl_804D7CE6 = 2;
    if (lbl_804D6DB0 >= f.mPrice && (mMenu->mFlags & 1)) {
        SetColor(lbl_804D919C);
    } else {
        SetColor(lbl_804D91A0);
    }
    fn_8002DF28(pos.x, pos.y, 0, Figure(id).mName);
    fn_8002DFF0(pos.x + 0x103, pos.y, Figure(id).mPrice);
}

int MenuFigureBuyStrategy::Input(int sel, PlayerPad* pad) {
    char text[100];
    int id = mFigures[sel];
    if (id != 0xFF) {
        if (mDesc) {
            mDesc->mFlags &= ~0x20;
            mDesc->SetCode((int)Figure(id).mDesc);
        }
    } else if (mDesc) {
        mDesc->mFlags |= sHidden;
    }
    if (mMenu->mFlags & 1) {
        MoneyText(text, 0);
        mMoney->SetCode((int)text);
    }
    if (PadConfirmHeld(pad)) {
        if (id != 0xFF && lbl_804D6DB0 >= Figure(id).mPrice) {
            fn_80029D18(0x10);
            mResult = sel;
            Confirm();
            MoneyText(text, Figure(id).mPrice);
            mMoney->SetCode((int)text);
            return 0;
        }
        fn_80029D18(0x12);
    } else if (PadCancelHeld(pad)) {
        fn_80029D18(3);
        mResult = -1;
        BackOutOfShop(mOwner);
        return 1;
    }
    return 0;
}

// Buys the chosen figure.
static int BuyFigure(void* user, MenuScrollVariable* menu) {
    MenuFigureBuyStrategy* s = (MenuFigureBuyStrategy*)user;
    int id = s->mFigures[s->mResult];
    fn_80006D68(id);
    if ((u8)id >= 15) { // Figure(id) written out, as in BuyAccessory
        while (true) {
        }
    }
    fn_80006A80(-lbl_2_rodata_420C[id].mPrice);
    fn_2_4B554(s->mOwner, id);
    return 3;
}

static int CancelFigureBuy(void* user, MenuScrollVariable* menu) {
    return 1;
}

void MenuFigureBuyStrategy::Confirm() {
    static MenuScrollVariableStrategy::Item sItems[1] = {{lbl_2_rodata_3A9E8, 0, BuyFigure}};
    static const MenuScrollVariable::Desc sDesc = {{1, 0x14, 0x9C, 0x27, 1, 1}, sItems, CancelFigureBuy};
    new MenuScrollVariable(MenuPoint(0x140, 0x8C), this, mMenu->mStack, &sDesc);
}
