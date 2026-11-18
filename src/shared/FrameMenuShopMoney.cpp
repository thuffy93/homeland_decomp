// The money window of the shop menus (alone and client): the player's money
// and, while a purchase or sale is being chosen, the change (red minus or
// green plus) and the amount after it.
// NONMATCHING: Draw (98.9%): the original computes the difference twice for
// the absolute value, and loads the two amounts into other registers.
#include "game/RelFrame.h"

extern "C" {
char* strcpy(char* dst, const char* src);
void fn_8002DFF0(int x, s16 y, int value);              // draw a number (main.dol)
void fn_8002DF28(int x, s16 y, int a, const char* fmt, ...); // draw formatted text (main.dol)
void GXSetChanMatColor(int chan, TextColor color);
extern TextColor lbl_804D5C8C; // normal text colour (main.dol), placeholder
extern TextColor lbl_804D5C90; // the colour of a loss, placeholder
}

// Unreferenced file statics (as in MotionStateCCPhRevealForce).
static u32 sRed = 0xA40025FF;
static u32 sYellow = 0xFFD63FFF;
static u32 sGreen = 0x67CC67FF;
static u8 sUnkC = 1;
static f64 sUnk10 = 3.0;
static f64 sUnk18 = 0.5;

class FrameMenuShopMoney : public Frame {
public:
    FrameMenuShopMoney();
    virtual void Draw();
    void Set(int money, int after);
    virtual ~FrameMenuShopMoney();
    virtual void Update();

    /* 0x18 */ int mMoney;
    /* 0x1C */ int mAfter;
};

FrameMenuShopMoney::FrameMenuShopMoney() : Frame(0x8E, 0x5A, 0, 0, 0, 0) {
    SetSize(0, 0x2C);
}

void FrameMenuShopMoney::Draw() {
    BeginDraw();
    char text[36];
    strcpy(text, " Money:");
    DrawText(8, 0xC, text, lbl_804D5C8C, 0x14);
    fn_8002DFF0(0x134, mY + 0xC, mMoney);
    if (mMoney == mAfter) {
        strcpy(text, " boru");
        fn_8002DF28(0x134, mY + 0xC, 0, text);
    }
    if (mMoney > mAfter) {
        fn_8002DF28(0x14A, mY + 0xC, 0, "\x81\x7C");
    }
    if (mMoney < mAfter) {
        fn_8002DF28(0x14A, mY + 0xC, 0, "\x81\x7B");
    }
    if (mMoney != mAfter) {
        GXSetChanMatColor(4, mAfter < 0 ? lbl_804D5C90 : lbl_804D5C8C);
        fn_8002DFF0(0x1B0, mY + 0xC, mMoney - mAfter > 0 ? mMoney - mAfter : -(mMoney - mAfter));
        strcpy(text, " boru");
        GXSetChanMatColor(4, lbl_804D5C8C);
        fn_8002DF28(0x1B0, mY + 0xC, 0, text);
    }
    if (mMoney == mAfter) {
        SetSize(0xED, 0x2C);
    } else {
        SetSize(0x16E, 0x2C);
    }
}

void FrameMenuShopMoney::Set(int money, int after) {
    mMoney = money;
    mAfter = after;
}

FrameMenuShopMoney::~FrameMenuShopMoney() {}

void FrameMenuShopMoney::Update() {}
