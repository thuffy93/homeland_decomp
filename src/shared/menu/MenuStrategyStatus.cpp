// The base strategy of the status screens (alone and client): helpers to
// colour a value by whether it went up or down, to draw a boxed label and a
// separator line, and to set a text colour (brightened when the frame is
// not focused).
#include "game/RelMenu.h"
#include "game/common.h"

extern "C" {
int PrintfFontText(s16 x, s16 y, int color, const char* format, ...);
int TextPixelWidth(const char* text); // text width (main.dol)
void GXSetChanMatColor(int chan, TextColor color);
void Setup2DColoredDepth();
void SetupScreenFont();
void DrawFilledRectFadeBorder(s16 x, s16 y, int z, u16 w, int h, int r, const Color* color); // a filled box (main.dol)
void DrawFilledRect(s16 x, s16 y, int z, u16 w, int h, const Color* color);        // a line (main.dol)
extern s16 gFontGlyphSize; // text layout (main.dol), placeholder
extern s16 gFontLineSpacing;
extern TextColor gItemTextColor; // item colour
extern TextColor gItemTextColorDim; // greyed-out item colour
extern TextColor gTextColorWhite; // label colour
extern TextColor gTextColorBlack; // unchanged value
extern TextColor gTextColorRed; // raised value
extern TextColor gTextColorBlue; // lowered value
}

class MenuStrategyStatus : public MenuStrategy {
public:
    virtual int Input(int sel, PlayerPad* pad);

    void SetCompareColor(int now, int before);
    void DrawLabel(const char* text, const MenuPoint& pos);
    void DrawLine(const MenuPoint& pos, int width);
    void SetColor(TextColor color);

    /* 0x08 */ MenuFrame* mFrame;
};

static inline u8 Brighten(int v) {
    v = v < 0xFF ? v : 0xFF;
    return v > 0 ? v : 0;
}

int MenuStrategyStatus::Input(int sel, PlayerPad* pad) {
    return MenuStrategy::Input(sel, pad);
}

void MenuStrategyStatus::SetCompareColor(int now, int before) {
    if (now == before) {
        SetColor(gTextColorBlack);
    } else if (now < before) {
        SetColor(gTextColorRed);
    } else {
        SetColor(gTextColorBlue);
    }
}

void MenuStrategyStatus::DrawLabel(const char* text, const MenuPoint& pos) {
    static Color sBox(0, 0, 0x40, 0x80);
    gFontGlyphSize = 0x140;
    gFontLineSpacing = 2;
    int width = TextPixelWidth(text);
    Setup2DColoredDepth();
    DrawFilledRectFadeBorder(pos.x, pos.y, 0, width, 0x14, 8, &sBox);
    SetupScreenFont();
    GXSetChanMatColor(4, gTextColorWhite);
    PrintfFontText(pos.x, pos.y, 0, text);
}

void MenuStrategyStatus::DrawLine(const MenuPoint& pos, int width) {
    static Color sLine(0x80, 0x80, 0x80, 0xFF);
    Setup2DColoredDepth();
    DrawFilledRect(pos.x, pos.y, 0, width, 4, &sLine);
}

void MenuStrategyStatus::SetColor(TextColor color) {
    if (color.r == 0 && color.g == 0 && color.b == 0) {
        if (mFrame->mFrameFlags & 1) {
            GXSetChanMatColor(4, gItemTextColor);
        } else {
            GXSetChanMatColor(4, gItemTextColorDim);
        }
    } else if (mFrame->mFrameFlags & 1) {
        GXSetChanMatColor(4, color);
    } else {
        color.r = Brighten(color.r + 0x40);
        color.g = Brighten(color.g + 0x40);
        color.b = Brighten(color.b + 0x64);
        GXSetChanMatColor(4, color);
    }
}
