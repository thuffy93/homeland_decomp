// The money window of the shop menus (alone and client): the player's money
// and, while a purchase or sale is being chosen, the change (red minus or
// green plus) and the amount after it.
#include "game/RelFrame.h"
#include "game/R3Text.h"

extern "C" {
char* strcpy(char* dst, const char* src);
void DrawFullWidthNumber(int x, s16 y, int value);              // draw a number (main.dol)
void PrintfFontText(int x, s16 y, int a, const char* fmt, ...); // draw formatted text (main.dol)
void GXSetChanMatColor(int chan, TextColor color);
extern TextColor gTextColorBlack; // normal text colour (main.dol), placeholder
extern TextColor gTextColorRed; // the colour of a loss, placeholder
}

// Unreferenced file statics (as in MotionStateCCPhRevealForce).
static u32 sRed = 0xA40025FF;
static u32 sYellow = 0xFFD63FFF;
static u32 sGreen = 0x67CC67FF;
static u8 sUnkC = 1;
static f64 sUnk10 = 3.0;
static f64 sUnk18 = 0.5;

FrameMenuShopMoney::FrameMenuShopMoney() : Frame(0x8E, 0x5A, 0, 0, 0, 0) {
    SetSize(0, 0x2C);
}

void FrameMenuShopMoney::Draw() {
    BeginDraw();
    char text[36];
    long zero = 0; // the sign tests compare against a variable (found by decomp-permuter)
    strcpy(text, R3_TEXT("おかね:", " Money:"));
    DrawText(8, 0xC, text, gTextColorBlack, 0x14);
    DrawFullWidthNumber(0x134, mY + 0xC, mMoney);
    if (mMoney == mAfter) {
        strcpy(text, R3_TEXT("ボル", " boru"));
        PrintfFontText(0x134, mY + 0xC, 0, text);
    }
    if (mMoney > mAfter) {
        PrintfFontText(0x14A, mY + 0xC, 0, "－");
    }
    if (mMoney < mAfter) {
        PrintfFontText(0x14A, mY + 0xC, 0, "＋");
    }
    if (mMoney != mAfter) {
        GXSetChanMatColor(4, mAfter < zero ? gTextColorRed : gTextColorBlack);
        DrawFullWidthNumber(0x1B0, mY + 0xC, mMoney - mAfter > zero ? mMoney - mAfter : -(mMoney - mAfter));
        strcpy(text, R3_TEXT("ボル", " boru"));
        GXSetChanMatColor(4, gTextColorBlack);
        PrintfFontText(0x1B0, mY + 0xC, 0, text);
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
