// The god technique shop's buy menu (alone): the god techniques (1-21) the
// player does not have yet, greyed out when unaffordable. The focused
// one's description and the money (minus its price once chosen) are
// shown; buying asks for confirmation. Placeholder names.
#include "game/RelMenu.h"
#include "game/RelFrame.h"
#include "game/main/Pad.h"

extern "C" {
char* strcpy(char* dst, const char* src);
char* strcat(char* dst, const char* src);
int PrintfFontText(s16 x, s16 y, int color, const char* format, ...);
int DrawFullWidthNumber(s16 x, s16 y, int value); // draw a number (main.dol)
void GXSetChanMatColor(int chan, TextColor color);
void FormatFullWidthNumber(int value, char* out);         // a number's text
void FormatFullWidthNumberRight(int value, char* out, int width);
u8 IsGodTechniqueLearned(int tech);   // the god technique is known
void LearnGodTechnique(int tech); // learns the god technique
void AddClearPoints(int amount); // adds money
extern int gClearPoints;      // the clear points
extern s16 gFontGlyphSize;      // text layout (main.dol), placeholder
extern s16 gFontLineSpacing;
extern TextColor gItemTextColor; // item colour
extern TextColor gItemTextColorDim; // greyed-out item colour
extern const char* const gMsgMake; // "make"
}

class BackpackOwner;
void BackOutOfShop(BackpackOwner* owner);
extern "C" void SendGodTechniqueBought(BackpackOwner* owner, int tech); // shows the learnt technique (placeholder)

// The god techniques' shop data (alone .rodata tables by technique).
struct GodTechniqueCost {
    /* 0x0 */ s16 mPrice;
    /* 0x2 */ u8 _2[4];
};
extern "C" const char* const gGodTechniqueShopNames[];        // the names
extern "C" const char* const gGodTechniqueShopDescs[];        // the descriptions
extern "C" const GodTechniqueCost gGodTechniquePrices[];   // the prices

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

class MenuGodTechniqueBuyStrategy : public MenuStrategy {
public:
    MenuGodTechniqueBuyStrategy(Menu* menu, BackpackOwner* owner);
    ~MenuGodTechniqueBuyStrategy(); // not virtual: the original vtable has no slot for it
    virtual int Input(int sel, PlayerPad* pad);
    virtual void DrawItem(int index, const MenuPoint& pos, MenuFrame* frame) const;

    void MoneyText(char* out, int cost);
    void Confirm();

    /* 0x08 */ int mTechs[23];
    /* 0x64 */ Menu* mMenu;
    /* 0x68 */ BackpackOwner* mOwner;
    /* 0x6C */ FrameText* mDesc;
    /* 0x70 */ FrameText* mMoney;
};

class MenuGodTechniqueBuy : public Menu {
public:
    MenuGodTechniqueBuy(MenuStack* stack, BackpackOwner* owner);
    virtual ~MenuGodTechniqueBuy() {}

    /* 0x10 */ MenuGodTechniqueBuyStrategy mStrategy;
};

MenuGodTechniqueBuy::MenuGodTechniqueBuy(MenuStack* stack, BackpackOwner* owner) : Menu(stack), mStrategy(this, owner) {
    MenuPoint pos(0x14, 0x8C);
    int count;
    int i;
    for (i = 1, count = 0; i < 0x16; i++) {
        if (!IsGodTechniqueLearned(i)) {
            count++;
        }
    }
    if (count == 0) {
        count = 1;
    }
    MenuGrid grid;
    grid.Set(count, 8, 1, 8, 0x14);
    grid.mWidth = 0x140;
    mFrame = new MenuFrameScroll(pos, &grid, this, &mStrategy);
    Show();
    mFrame->mWrap = 1;
    ((u8*)mFrame)[0x60] = 0;
}

MenuGodTechniqueBuyStrategy::MenuGodTechniqueBuyStrategy(Menu* menu, BackpackOwner* owner) {
    mOwner = owner;
    mMenu = menu;
    for (int i = 0; i < 23; i++) {
        mTechs[i] = 0;
    }
    int i;
    int count;
    for (i = 1, count = 0; i < 0x16; i++) {
        if (!IsGodTechniqueLearned(i)) {
            mTechs[count++] = i;
        }
    }
    mResult = 0;
    mDesc = new FrameText(0x24, 0x184, sEmpty);
    mMoney = new FrameText(0x62, 0x5A, sEmpty);
}

MenuGodTechniqueBuyStrategy::~MenuGodTechniqueBuyStrategy() {
    if (mDesc) {
        mDesc->mFlags |= sClosed;
        mDesc = 0;
    }
    if (mMoney) {
        mMoney->mFlags |= sClosed;
        mMoney = 0;
    }
}

void MenuGodTechniqueBuyStrategy::MoneyText(char* out, int cost) {
    char num[100];
    FormatFullWidthNumber(gClearPoints, num);
    strcpy(out, sMoneyLabel);
    strcat(out, num);
    if (cost) {
        FormatFullWidthNumberRight(cost, num, 10);
        strcat(out, sMinus);
        strcat(out, num);
    }
}

void MenuGodTechniqueBuyStrategy::DrawItem(int index, const MenuPoint& pos, MenuFrame* frame) const {
    if (index == -1) {
        return;
    }
    int id = mTechs[index];
    int price = gGodTechniquePrices[id].mPrice; // read before the layout stores
    gFontGlyphSize = 0x140;
    gFontLineSpacing = 2;
    if (id == 0) {
        SetColor(gItemTextColorDim);
    } else if (IsGodTechniqueLearned(id)) {
        SetColor(gItemTextColorDim);
    } else if (gClearPoints >= price && (mMenu->mFlags & 1)) {
        SetColor(gItemTextColor);
    } else {
        SetColor(gItemTextColorDim);
    }
    PrintfFontText(pos.x, pos.y, 0, gGodTechniqueShopNames[id]);
    DrawFullWidthNumber(pos.x + 0x103, pos.y, price);
}

int MenuGodTechniqueBuyStrategy::Input(int sel, PlayerPad* pad) {
    char text[100];
    if (mMenu->mFlags & 1) {
        MoneyText(text, 0);
        mMoney->SetCode((int)text);
    }
    int id = mTechs[sel];
    if (mDesc) {
        mDesc->mFlags &= ~0x20;
        mDesc->SetCode((int)gGodTechniqueShopDescs[id]);
    } else if (mDesc) {
        mDesc->mFlags |= sHidden;
    }
    if (PadConfirmHeld(pad)) {
        int price = gGodTechniquePrices[id].mPrice;
        if (id != 0 && !IsGodTechniqueLearned(id) && gClearPoints >= price) {
            PlaySystemSound(0x10);
            mResult = sel;
            Confirm();
            MoneyText(text, price);
            mMoney->SetCode((int)text);
            return 0;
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
static int CancelGodTechniqueBuy(void* user, MenuScrollVariable* menu);

// Learns the chosen god technique.
static int BuyGodTechnique(void* user, MenuScrollVariable* menu) {
    MenuGodTechniqueBuyStrategy* s = (MenuGodTechniqueBuyStrategy*)user;
    int id = s->mTechs[s->mResult];
    LearnGodTechnique(id);
    AddClearPoints(-gGodTechniquePrices[id].mPrice);
    SendGodTechniqueBought(s->mOwner, id);
    return 3;
}

void MenuGodTechniqueBuyStrategy::Confirm() {
    static MenuScrollVariableStrategy::Item sItems[1] = {{gMsgMake, 0, BuyGodTechnique}};
    static const MenuScrollVariable::Desc sDesc = {{1, 0x14, 0x9C, 0x27, 1, 1}, sItems, CancelGodTechniqueBuy};
    new MenuScrollVariable(MenuPoint(0x140, 0x8C), this, StackOf(mMenu), &sDesc);
}

static int CancelGodTechniqueBuy(void* user, MenuScrollVariable* menu) {
    return 1;
}
