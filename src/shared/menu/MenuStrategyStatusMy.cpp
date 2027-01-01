// The local player's status menu (alone and client): pages of the party,
// the player's stats and level, and their conditions, switched with the
// shoulder buttons and slid in and out. Placeholder names.
#include "game/RelMenu.h"
#include "game/CCreature.h"
#include "game/main/Pad.h"
#include "game/common.h"
#include "game/CameraOfs.h"
#ifdef MODULE_ALONE
#include "alone/MenuStrategyStatusMy.h"
#endif

extern "C" {
char* strcpy(char* dst, const char* src);
unsigned long strlen(const char* s);
int PrintfFontText(s16 x, s16 y, int color, const char* format, ...);
void Setup2DTexturedTinted();
void SetupScreenFont();
void BeginTexQuadsColored(int count, int a, TextColor color);
struct TexRect;
void EmitTexQuadS16(const TexRect* uv, s16 x0, s16 y0, s16 x1, s16 y1, s16 z);
void EmitScreenMappedQuad(const TexRect* uv, s16 x0, s16 y0, s16 x1, s16 y1, s16 z, f32 scale);
void EndPrims2D();
void GXSetScissor(u32 x, u32 y, u32 w, u32 h);
void FormatFullWidthNumberRight(int value, char* out, int size); // a number as text (main.dol)
void DrawWindow__9MenuFrameFv(MenuFrame* frame); // MenuFrame::DrawWindow (not in RelMenu.h)
extern s16 gFontGlyphSize; // text layout (main.dol), placeholder
extern s16 gFontLineSpacing;
extern TextColor gUnfocusedWindowColor; // mark colour, unfocused
extern TextColor gFocusedWindowColor; // mark colour, focused
extern TextColor gTextColorBlack;
extern int gNotFirstPlay; // 0: the first-play adventure, 1: every other scene
extern int gClearPoints; // the clear points
extern MenuPoint gWindowBorderSize; // the menu padding (main.dol)
extern u16 gRenderMode[4]; // the screen (x, y, w, h)
extern const TexRect kRectWholeTexture; // the window's inside
extern const TexRect kRectWindowTopLeft; // its corners and edges
extern const TexRect kRectWindowTopRight;
extern const TexRect kRectWindowBottomRight;
extern const TexRect kRectWindowBottomLeft;
extern const TexRect kRectWindowLeft;
extern const TexRect kRectWindowTop;
extern const TexRect kRectWindowRight;
extern const TexRect kRectWindowBottom;
extern const TexRect kRectPageArrowLeft; // the page arrows
extern const TexRect kRectPageArrowRight;
}

// Unreferenced file statics (as in MenuStatusSub_Strategy).
static u32 sRed = 0xA40025FF;
static u32 sYellow = 0xFFD63FFF;
static u32 sGreen = 0x67CC67FF;
static u8 sUnkC = 1;
static f64 sUnk10 = 3.0;
static f64 sUnk18 = 0.5;

#define CAM(T, off) (*(T*)((u8*)&gCamera + CAM_OFS(off)))
extern u8 gCamera[];

// The party walk (ObjectIters00B71C).
class PartyList {
public:
    PartyList();
    CCreature* Get();
    u8 IsDone();
    void Next();

    /* 0x00 */ s8 mCount;
    /* 0x04 */ CCreature* mObjects[4];
    /* 0x14 */ s8 mIndex;
};

// The status screens' base (MenuStrategyStatus.cpp).
class MenuStrategyStatus : public MenuStrategy {
public:
    virtual int Input(int sel, PlayerPad* pad);

    void SetCompareColor(int now, int before);
    void DrawLabel(const char* text, const MenuPoint& pos);
    void DrawLine(const MenuPoint& pos, int width);
    void SetColor(TextColor color);

    /* 0x08 */ MenuFrame* mFrame;
};

class MenuStrategyStatusMy : public MenuStrategyStatus {
public:
    MenuStrategyStatusMy(CCreature* player);
    virtual int Input(int sel, PlayerPad* pad);
    virtual void DrawItem(int index, const MenuPoint& pos, MenuFrame* frame) const;

    /* 0x0C */ s8 mPartyCount;
    /* 0x0D */ s8 mPage;
    /* 0x0E */ s8 mOutPage;  // the page sliding out (-1: none)
    /* 0x10 */ int mOutDir;
    /* 0x14 */ s8 mOutFrame;
    /* 0x15 */ s8 mInPage;   // the page sliding in (-1: none)
    /* 0x18 */ int mInDir;
    /* 0x1C */ s8 mInFrame;
    /* 0x1D */ s8 mCurve;    // the slide's curve
    /* 0x1E */ s8 mInputDelay;
    /* 0x20 */ s16 mRightAlpha;
    /* 0x22 */ s16 mLeftAlpha;
    /* 0x24 */ CCreature* mPlayer;
};

class MenuStatusMy : public Menu {
public:
    MenuStatusMy(CCreature* player, MenuStack* stack);

    /* 0x10 */ MenuStrategyStatusMy mStrategy;
};

class MenuFrameStatusMy : public MenuFrame {
public:
    virtual void Draw();
};

// The condition slots a creature reports (CCreature::V4C).
struct ConditionState {
    bool Has(int slot, u8 value) const { return value == mSlots[slot]; }
    bool IsShaky() const { return mSlots[0] == 0; }
    bool IsConfused() const;
    bool IsSlow() const;
    bool IsBound() const;
    bool IsAsleep() const;
    bool IsInvisible() const;
    bool IsBlind() const;
    bool IsDeaf() const;
    bool IsHellEared() const;
    bool IsMouthSealed() const;
    bool IsLetterSealed() const;
    bool IsPoisoned() const;
    bool IsBadlyPoisoned() const;

    u8 mSlots[8];
};

typedef bool (ConditionState::*ConditionTest)() const;

struct StatusCondition {
    ConditionTest mTest;
    const char* mName;
};

static inline TextColor MarkColor(const MenuFrame* frame) {
    return (frame->mFrameFlags & 1) ? gFocusedWindowColor : gUnfocusedWindowColor;
}

// The box's lower corners and its edges.
static inline void DrawEdges(s16 x0, s16 y0, s16 x1, s16 y1) {
    EmitTexQuadS16(&kRectWindowBottomLeft, x0, y1 - 8, x0 + 16, y1 + 8, 0);
    EmitTexQuadS16(&kRectWindowBottomRight, x1 - 8, y1 - 8, x1 + 8, y1 + 8, 0);
    EmitTexQuadS16(&kRectWindowTop, x0 + 8, y0, x1 - 8, y0 + 8, 0);
    EmitTexQuadS16(&kRectWindowLeft, x0, y0 + 8, x0 + 8, y1 - 8, 0);
    EmitTexQuadS16(&kRectWindowBottom, x0 + 16, y1 - 8, x1 - 8, y1 + 8, 0);
    EmitTexQuadS16(&kRectWindowRight, x1 - 8, y0 + 16, x1 + 8, y1 - 8, 0);
}

void MenuFrameStatusMy::Draw() {
    if (mOpenTimer) {
        DrawWindow__9MenuFrameFv(this);
        return;
    }
    MenuPoint pos;
    TextColor color = MarkColor(this);
    // Declared in register order, assigned in load order. The edges get the bottom unnarrowed
    // (the original keeps both the int and its s16 copy).
    s16 y0, x0, y1, x1;
    y1 = mBottom;
    int bottom = mBottom;
    y0 = mY;
    x0 = mX;
    x1 = mRight;
    int style = mStyle;
    Setup2DTexturedTinted();
    BeginTexQuadsColored(1, style, color);
    EmitScreenMappedQuad(&kRectWholeTexture, x0 + 8, y0 + 8, x1 - 8, y1 - 8, 0, 2.0f);
    EndPrims2D();
    BeginTexQuadsColored(8, 2, color);
    EmitTexQuadS16(&kRectWindowTopLeft, x0, y0, x0 + 8, y0 + 8, 0);
    EmitTexQuadS16(&kRectWindowTopRight, x1 - 8, y0, x1 + 8, y0 + 16, 0);
    DrawEdges(x0, y0, x1, bottom);
    EndPrims2D();
    pos.x = mX + 8;
    pos.y = mY + 8;
    ((MenuStrategy*)mStrategy)->DrawItem(0, pos, this);
}

// The tests are out-of-line functions (the condition table takes their
// addresses) built without scheduling at optimization level 0: the
// original converts the constant to u8 at run time after the load, and
// the loaded byte goes to r4.
#pragma push
#pragma optimization_level 0
#pragma scheduling off
bool ConditionState::IsBadlyPoisoned() const { return Has(7, 12); }
bool ConditionState::IsPoisoned() const { return Has(7, 11); }
bool ConditionState::IsLetterSealed() const { return Has(6, 9); }
bool ConditionState::IsMouthSealed() const { return Has(6, 10); }
bool ConditionState::IsHellEared() const { return Has(5, 8); }
bool ConditionState::IsDeaf() const { return Has(5, 7); }
bool ConditionState::IsBlind() const { return Has(4, 6); }
bool ConditionState::IsInvisible() const { return Has(3, 5); }
bool ConditionState::IsAsleep() const { return Has(2, 4); }
bool ConditionState::IsBound() const { return Has(2, 3); }
bool ConditionState::IsSlow() const { return Has(2, 2); }
bool ConditionState::IsConfused() const { return Has(1, 1); }
#pragma pop

// The menu's frame, sized for the screen (set at start).
struct RawPoint {
    u16 x;
    u16 y;
};
static const RawPoint sPos = {0xA0, 0x10E};
static const RawPoint sSize = {gWindowBorderSize.x * 2 + 0x122, gWindowBorderSize.y * 2 + 0x8C};

// The conditions the status page lists, by slot.
static StatusCondition sConditions[20] = {
    {&ConditionState::IsShaky, "\x82\xC4\x82\xD4\x82\xEA"},
    {0, 0},
    {&ConditionState::IsConfused, "\x82\xB1\x82\xF1\x82\xE7\x82\xF1"},
    {0, 0},
    {&ConditionState::IsSlow, "\x82\xC7\x82\xF1\x82\xBB\x82\xAD"},
    {&ConditionState::IsBound, "\x82\xA9\x82\xC8\x82\xB5\x82\xCE\x82\xE8"},
    {&ConditionState::IsAsleep, "\x82\xB7\x82\xA2\x82\xDD\x82\xF1"},
    {0, 0},
    {&ConditionState::IsInvisible, "\x82\xC6\x82\xA4\x82\xDF\x82\xA2"},
    {0, 0},
    {&ConditionState::IsBlind, "\x82\xE0\x82\xA4\x82\xE0\x82\xAD"},
    {0, 0},
    {&ConditionState::IsDeaf, "\x82\xC8\x82\xF1\x82\xBF\x82\xE5\x82\xA4"},
    {&ConditionState::IsHellEared, "\x82\xB6\x82\xB2\x82\xAD\x82\xDD\x82\xDD"},
    {0, 0},
    {&ConditionState::IsMouthSealed, "\x82\xAD\x82\xBF\x82\xD3\x82\xA4\x82\xB6"},
    {&ConditionState::IsLetterSealed, "\x82\xE0\x82\xB6\x82\xD3\x82\xA4\x82\xB6"},
    {0, 0},
    {&ConditionState::IsPoisoned, "\x82\xC7\x82\xAD"},
    {&ConditionState::IsBadlyPoisoned, "\x82\xE0\x82\xA4\x82\xC7\x82\xAD"},
};

MenuStatusMy::MenuStatusMy(CCreature* player, MenuStack* stack) : Menu(stack), mStrategy(player) {
    MenuFrame* frame = new MenuFrame;
    frame->Init(*(const MenuPoint*)&sPos, *(const MenuPoint*)&sSize, this, &mStrategy, 0x14);
    mFrame = frame;
    Show();
    mStrategy.mFrame = mFrame;
    mFrame->mOpenTimer = 4;
}

MenuStrategyStatusMy::MenuStrategyStatusMy(CCreature* player) {
    mPage = 0;
    mOutPage = -1;
    mInPage = -1;
    mPlayer = player;
    mPartyCount = 0;
    for (PartyList list; !list.IsDone(); list.Next()) {
        mPartyCount++;
    }
    mInputDelay = 5;
    mLeftAlpha = 0;
    mRightAlpha = 0xFF;
}

extern "C" {
u8 StatusMyIsTerritoryBattle(const MenuStrategyStatusMy* s);
int StatusMyPageCount(const MenuStrategyStatusMy* s);
u8 StatusMyHasPageRight(const MenuStrategyStatusMy* s);
u8 StatusMyHasPageLeft(const MenuStrategyStatusMy* s);
u8 StatusMyHasNextPage(const MenuStrategyStatusMy* s);
u8 StatusMyHasPrevPage(const MenuStrategyStatusMy* s);
void StatusMyPageRight(MenuStrategyStatusMy* s);
void StatusMyPageLeft(MenuStrategyStatusMy* s);
void StatusMyUpdatePageOut(MenuStrategyStatusMy* s);
void StatusMyUpdatePageIn(MenuStrategyStatusMy* s);
void StatusMyUpdateArrows(MenuStrategyStatusMy* s);
void StatusMyDrawPageOut(const MenuStrategyStatusMy* s, const MenuPoint& pos);
void StatusMyDrawPageIn(const MenuStrategyStatusMy* s, const MenuPoint& pos);
void StatusMyDrawPage(const MenuStrategyStatusMy* s, s8 page, const MenuPoint& pos);
void StatusMyDrawConditionsPage(const MenuStrategyStatusMy* s, const MenuPoint& pos);
void StatusMyDrawPartyPage(const MenuStrategyStatusMy* s, const MenuPoint& pos);
void StatusMyDrawStatsPage(const MenuStrategyStatusMy* s, const MenuPoint& pos);
void StatusMyDrawLevelPage(const MenuStrategyStatusMy* s, const MenuPoint& pos);
void StatusMyDrawName(const MenuStrategyStatusMy* s, const MenuPoint& pos);
void StatusMyDrawHeader(const MenuStrategyStatusMy* s, const MenuPoint& pos);
void StatusMyDrawPartyRow(const MenuStrategyStatusMy* s, const MenuPoint& pos, const CCreature* c);
u8 StatusMyButtonDownOrHeld(const MenuStrategyStatusMy* s, u32 mask, PlayerPad* pad);
}

int MenuStrategyStatusMy::Input(int sel, PlayerPad* pad) {
    if (mFrame->mOpenTimer) {
        return 0;
    }
    if (StatusMyButtonDownOrHeld(this, 0x2000000, pad) && StatusMyHasNextPage(this) && mInPage == -1) {
        PlaySystemSound(4);
        StatusMyPageRight(this);
    }
    if (StatusMyButtonDownOrHeld(this, 0x1000000, pad) && StatusMyHasPrevPage(this) && mInPage == -1) {
        PlaySystemSound(4);
        StatusMyPageLeft(this);
    }
    if (PadButtonsHeld(pad, 0x140) && mInPage == -1) {
        if (StatusMyHasNextPage(this)) {
            PlaySystemSound(4);
            StatusMyPageRight(this);
        } else {
            PlaySystemSound(0x10);
            return 3;
        }
    }
    if (PadCancelHeld(pad)) {
        PlaySystemSound(3);
        mResult = -1;
        return 1;
    }
    if (mInputDelay > 0) {
        mInputDelay--;
    }
    StatusMyUpdatePageOut(this);
    StatusMyUpdatePageIn(this);
    StatusMyUpdateArrows(this);
    return 0;
}

// The slide curves (by mCurve; DrawItem sets the third).
static s16 sCurves[5][11] = {
    {0x0000, 0x0091, 0x00D9, 0x00FD, 0x010F, 0x0118, 0x011C, 0x011E, 0x011F, 0x0122, 0x0122},
    {0x0000, 0x0003, 0x0004, 0x0006, 0x000A, 0x0013, 0x0025, 0x0049, 0x0091, 0x0122, 0x0122},
    {0x0000, 0x0064, 0x00B4, 0x00F0, 0x010E, 0x0118, 0x011D, 0x0122, 0x0122, 0x0122, 0x0122},
    {0x0000, 0x0005, 0x000A, 0x000F, 0x0028, 0x0046, 0x0069, 0x0091, 0x00BE, 0x00F0, 0x0122},
    {0x0000, 0x001D, 0x003A, 0x0057, 0x0074, 0x0091, 0x00AE, 0x00CB, 0x00E8, 0x0105, 0x0122},
};


// The labels. The target is the English r3 translation, which rewrote the
// alone module's copies in place (a leading NUL blanks a label); the
// client's stay Japanese, one of them blanked.
#ifdef MODULE_ALONE
#define STR_CLEAR_POINTS "Clear Points"
#define STR_POINTS " points"
#define STR_POWER1 "  Life:"
#define STR_POWER2 " Power:"
#define STR_OF "\0 "
#define STR_NEXT_LEVEL "Until Next Level:"
#define STR_COMPLETION "Current Completion:"
#define STR_EXP "     Exp:"
#else
#define STR_CLEAR_POINTS "\x83\x4E\x83\x8A\x83\x41\x83\x7C\x83\x43\x83\x93\x83\x67"
#define STR_POINTS "\x82\xC4\x82\xF1"
#define STR_POWER1 " Power:"
#define STR_POWER2 "\0@\x83\x70\x83\x45:" // a leading NUL: the line draws empty
#define STR_OF "/ "
#define STR_NEXT_LEVEL "\x82\xC2\x82\xAC\x82\xCC\x83\x8C\x83\x78\x83\x8B\x82\xDC\x82\xC5:"
#define STR_COMPLETION "\x82\xB1\x82\xF1\x82\xA9\x82\xA2\x82\xCC\x82\xB0\x82\xF1\x82\xC4\x82\xF1:"
#define STR_EXP "\x82\xAF\x82\xA2\x82\xAF\x82\xF1:"
#endif

// Scales a colour by t (each channel times t's over 255).
static inline void Scale(Color& c, TextColor t) {
    c.r = c.r * t.r / 0xFF;
    c.g = c.g * t.g / 0xFF;
    c.b = c.b * t.b / 0xFF;
    c.a = c.a * t.a / 0xFF;
}

void MenuStrategyStatusMy::DrawItem(int index, const MenuPoint& pos, MenuFrame* frame) const {
    sCurves[2][1] = 0x64;
    sCurves[2][2] = 0xB4;
    sCurves[2][3] = 0xF0;
    sCurves[2][4] = 0x10E;
    sCurves[2][5] = 0x118;
    sCurves[2][6] = 0x11D;
    sCurves[2][7] = 0x122;
    sCurves[2][8] = 0x122;
    sCurves[2][9] = 0x122;
    sCurves[2][10] = 0x122;
    StatusMyDrawName(this, pos);
    if (StatusMyIsTerritoryBattle(this)) {
        SetupScreenFont();
        gFontGlyphSize = 0x140;
        gFontLineSpacing = 2;
        ((MenuStrategyStatus*)this)->SetColor(gTextColorBlack);
        char text[0x20];
        strcpy(text, STR_CLEAR_POINTS);
        int x = PrintfFontText(pos.x + 0x12, pos.y + 0x46, 0, text);
        FormatFullWidthNumberRight(gClearPoints, text, 12);
        x += PrintfFontText(pos.x + 0x12 + x, pos.y + 0x46, 0, text);
        if (strlen(text) >= 0x20) {
            while (true) {
            }
        }
        PrintfFontText(pos.x + 0x12 + x, pos.y + 0x46, 0, STR_POINTS);
        return;
    }
    StatusMyDrawHeader(this, pos);
    ((MenuStrategyStatus*)this)->DrawLine(MenuPoint(pos.x, pos.y + 0x17), 0x122);
    GXSetScissor(pos.x, 0, 0x122, 0x1E0);
    if (mOutPage != -1 || mInPage != -1) {
        if (mOutPage != -1) {
            StatusMyDrawPageOut(this, pos);
        }
        if (mInPage != -1) {
            StatusMyDrawPageIn(this, pos);
        }
    } else {
        if (mPage == -1) {
            while (true) {
            }
        }
        StatusMyDrawPage(this, mPage, pos);
    }
    GXSetScissor(0, 0, gRenderMode[2], gRenderMode[3]);
    // The page arrows: white faded in, darkened when not focused. Written out
    // twice: the original computes the corners after the colour calls.
    if (mLeftAlpha > 0) {
        Color c(0xFF, 0xFF, 0xFF, mLeftAlpha);
        if (!(mFrame->mFrameFlags & 1)) {
            Scale(c, (mFrame->mFrameFlags & 1) ? gFocusedWindowColor : gUnfocusedWindowColor);
        }
        Setup2DTexturedTinted();
        BeginTexQuadsColored(1, 3, *(TextColor*)&c);
        EmitTexQuadS16(&kRectPageArrowLeft, pos.x - 0x18, pos.y + 0x3C, pos.x, pos.y + 0x54, 0);
        EndPrims2D();
    }
    if (mRightAlpha > 0) {
        Color c(0xFF, 0xFF, 0xFF, mRightAlpha);
        if (!(mFrame->mFrameFlags & 1)) {
            Scale(c, (mFrame->mFrameFlags & 1) ? gFocusedWindowColor : gUnfocusedWindowColor);
        }
        Setup2DTexturedTinted();
        BeginTexQuadsColored(1, 3, *(TextColor*)&c);
        EmitTexQuadS16(&kRectPageArrowRight, pos.x + 0x122, pos.y + 0x3C, pos.x + 0x13A, pos.y + 0x54, 0);
        EndPrims2D();
    }
}

// The territory battle's screen.
extern "C" u8 StatusMyIsTerritoryBattle(const MenuStrategyStatusMy* s) {
    if (gNotFirstPlay == 1 && CAM(int, 0x104) == 2) {
        return 1;
    }
    return 0;
}

// The pages: the party's (with a party), the stats and the conditions.
extern "C" int StatusMyPageCount(const MenuStrategyStatusMy* s) {
    if (StatusMyIsTerritoryBattle(s)) {
        return 1;
    }
    return (s->mPartyCount > 0) + 2;
}

extern "C" u8 StatusMyHasPageRight(const MenuStrategyStatusMy* s) {
    if (s->mInPage != -1) {
        return s->mInPage + 1 < StatusMyPageCount(s);
    }
    return StatusMyHasNextPage(s);
}

extern "C" u8 StatusMyHasPageLeft(const MenuStrategyStatusMy* s) {
    if (s->mInPage != -1) {
        return s->mInPage > 0;
    }
    return StatusMyHasPrevPage(s);
}

#pragma push
#pragma scheduling off
extern "C" u8 StatusMyHasNextPage(const MenuStrategyStatusMy* s) {
    return s->mPage + 1 < StatusMyPageCount(s);
}
#pragma pop

extern "C" u8 StatusMyHasPrevPage(const MenuStrategyStatusMy* s) {
    return s->mPage > 0;
}

// Pages right: the page slides out left and the next comes in.
extern "C" void StatusMyPageRight(MenuStrategyStatusMy* s) {
    s->mOutPage = s->mPage;
    s->mOutDir = 0;
    s->mOutFrame = 0;
    s->mInPage = (s->mPage + 1) % StatusMyPageCount(s);
    s->mInDir = 1;
    s->mInFrame = 0;
    s->mCurve = 2;
}

extern "C" void StatusMyPageLeft(MenuStrategyStatusMy* s) {
    s->mOutPage = s->mPage;
    s->mOutDir = 1;
    s->mOutFrame = 0;
    int count = StatusMyPageCount(s);
    s->mInPage = (s->mPage + StatusMyPageCount(s) - 1) % count;
    s->mInDir = 0;
    s->mInFrame = 0;
    s->mCurve = 2;
}

extern "C" void StatusMyUpdatePageOut(MenuStrategyStatusMy* s) {
    if (s->mOutPage == -1) {
        return;
    }
    s->mOutFrame++;
    if (s->mOutFrame == 6) {
        s->mOutPage = -1;
        s->mInputDelay = 5;
    }
}

extern "C" void StatusMyUpdatePageIn(MenuStrategyStatusMy* s) {
    if (s->mInPage == -1) {
        return;
    }
    s->mInFrame++;
    if (s->mInFrame == 6) {
        s->mPage = s->mInPage;
        s->mInPage = -1;
        s->mInputDelay = 5;
    }
}

static inline s16 Min16(s16 a, s16 b) { return a < b ? a : b; }
static inline s16 Max16(s16 a, s16 b) { return a > b ? a : b; }
static inline s16 ClampAlpha(s16 a) {
    return Max16(Min16(a, 0xFF), 0);
}

// The arrows fade in while there is a page that way.
extern "C" void StatusMyUpdateArrows(MenuStrategyStatusMy* s) {
    if (StatusMyHasPageRight(s)) {
        s->mRightAlpha += 0x55;
    } else {
        s->mRightAlpha -= 0x55;
    }
    if (StatusMyHasPageLeft(s)) {
        s->mLeftAlpha += 0x55;
    } else {
        s->mLeftAlpha -= 0x55;
    }
    s->mRightAlpha = ClampAlpha(s->mRightAlpha);
    s->mLeftAlpha = ClampAlpha(s->mLeftAlpha);
}

// A frame of a slide curve (the curves end at 10).
static inline s8 ClampFrame(int frame) { return frame > 10 ? 10 : frame; }
// The frames left of a slide (6 long).
static inline s8 FramesLeft(s8 frame) { return 6 - frame; }

// How far a slide has gone.
static inline s16 SlideOffset(const MenuStrategyStatusMy* s, const s8 frame) {
    s16 off = sCurves[s->mCurve][ClampFrame(frame)];
    if (s->mCurve == 3) {
        off = 0x122 - sCurves[2][ClampFrame(FramesLeft(frame))];
    }
    return off;
}

// The page sliding out.
extern "C" void StatusMyDrawPageOut(const MenuStrategyStatusMy* s, const MenuPoint& pos) {
    if (s->mOutPage == -1) {
        while (true) {
        }
    }
    MenuPoint p = pos;
    s16 off = SlideOffset(s, s->mOutFrame);
    switch (s->mOutDir) {
    case 0:
        GXSetScissor(pos.x, 0, 0x122, 0x1E0);
        p.x -= off;
        StatusMyDrawPage(s, s->mOutPage, p);
        break;
    case 1:
        GXSetScissor(pos.x, 0, 0x122, 0x1E0);
        p.x += off;
        StatusMyDrawPage(s, s->mOutPage, p);
        break;
    case 2:
        GXSetScissor(pos.x, 0, (s16)(0x122 - off), 0x1E0);
        StatusMyDrawPage(s, s->mOutPage, p);
        break;
    case 3: {
        s16 w = 0x122 - off;
        GXSetScissor(pos.x + w, 0, 0x122 - w, 0x1E0);
        StatusMyDrawPage(s, s->mOutPage, p);
        break;
    }
    }
    GXSetScissor(0, 0, gRenderMode[2], gRenderMode[3]);
}

// The page sliding in.
extern "C" void StatusMyDrawPageIn(const MenuStrategyStatusMy* s, const MenuPoint& pos) {
    if (s->mOutPage == -1) {
        while (true) {
        }
    }
    MenuPoint p = pos;
    s16 off = SlideOffset(s, s->mInFrame);
    switch (s->mInDir) {
    case 0:
        GXSetScissor(pos.x, 0, 0x122, 0x1E0);
        p.x = p.x - 0x122 + off;
        StatusMyDrawPage(s, s->mInPage, p);
        break;
    case 1:
        GXSetScissor(pos.x, 0, 0x122, 0x1E0);
        p.x += 0x122 - off;
        StatusMyDrawPage(s, s->mInPage, p);
        break;
    case 2: {
        s16 w = 0x122 - off;
        GXSetScissor(pos.x + w, 0, 0x122 - w, 0x1E0);
        StatusMyDrawPage(s, s->mInPage, p);
        break;
    }
    case 3:
        GXSetScissor(pos.x, 0, off, 0x1E0);
        StatusMyDrawPage(s, s->mInPage, p);
        break;
    }
    GXSetScissor(0, 0, gRenderMode[2], gRenderMode[3]);
}

// A page by number (without a party there is no party page).
extern "C" void StatusMyDrawPage(const MenuStrategyStatusMy* s, s8 page, const MenuPoint& pos) {
    if (s->mPartyCount > 0) {
        switch (page) {
        case 0:
            StatusMyDrawPartyPage(s, pos);
            break;
        case 1:
            StatusMyDrawStatsPage(s, pos);
            break;
        case 2:
            StatusMyDrawConditionsPage(s, pos);
            break;
        }
    } else {
        switch (page) {
        case 0:
            StatusMyDrawStatsPage(s, pos);
            break;
        case 1:
            StatusMyDrawConditionsPage(s, pos);
            break;
        default:
            while (true) {
            }
        }
    }
}

#ifdef MODULE_ALONE
extern "C" void StatusMyDrawConditionsOnly(const MenuStrategyStatusMy* s, const MenuPoint& pos);
#endif

// The conditions page (alone, in its own game, shows only the conditions).
extern "C" void StatusMyDrawConditionsPage(const MenuStrategyStatusMy* s, const MenuPoint& pos) {
#ifdef MODULE_ALONE
    if (gNotFirstPlay == 0) {
        StatusMyDrawConditionsOnly(s, pos);
    } else {
        StatusMyDrawLevelPage(s, pos);
    }
#else
    StatusMyDrawLevelPage(s, pos);
#endif
}

// Moves p down to the party page's row i.
static inline void SetRow(MenuPoint& p, const MenuPoint& pos, int i) {
    p.y = pos.y + 0x1E + i * 0x1C;
}

// The party page: the player (when the party has room) and each member.
extern "C" void StatusMyDrawPartyPage(const MenuStrategyStatusMy* s, const MenuPoint& pos) {
    PartyList list;
    int i = 0;
    if (s->mPartyCount < 4) {
        MenuPoint p = pos;
        SetRow(p, pos, i++);
        StatusMyDrawPartyRow(s, p, s->mPlayer);
    }
    for (; !list.IsDone(); list.Next(), i++) {
        MenuPoint p = pos;
        SetRow(p, pos, i);
        StatusMyDrawPartyRow(s, p, list.Get());
    }
}

#define PF(p, T, off) (*(T*)((u8*)(p) + (off)))

extern "C" {
void FormatNumberRight(int value, char* out, int digits); // a number as text, padded (main.dol)
void FormatFullWidthNumber(int value, char* out);            // a level as text (main.dol)
int FormatNumber(int value, char* out);             // a number as text: its length (main.dol)
int TextPixelWidth(const char* text);                 // its width (main.dol)
int FullWidthCharsWidth(int length);                       // the width of length digits (main.dol)
int sprintf(char* out, const char* format, ...);
int HurtLevel__FP9CCreature(CCreature* c);                      // how hurt (Creature_2.cpp)
void DrawSmallHpPowerBars(int x, int y, CCreature* c, int alpha, MenuFrame* frame); // an HP bar
void StatusMyDrawConditions(const MenuStrategyStatusMy* s, const MenuPoint& pos);
void fn_3_6DAA0(const MenuStrategyStatusMy* s, const MenuPoint& pos);
extern s8 gChargeMeterShown;
extern const char* const gMsgStatusNormal; // no condition
extern const char* const gMsgStatusFainted; // inactive
extern const char* const gMsgStatusResistFire; // the buffs
extern const char* const gMsgStatusResistCold;
extern const char* const gMsgStatusResistWind;
extern const char* const gMsgStatusResistLightning;
extern const char* const gMsgStatusNoSleep;
extern const char* const gMsgStatusNoPoison;
}
extern const u32 gLevelExp[32][50];

static inline void CheckText(const char* text) {
    if (strlen(text) >= 0x20) {
        while (true) {
        }
    }
}

// A stat as text.
static inline void FormatStat(u8 stat, char* text) { FormatNumberRight(stat, text, 3); }

// The stats page: force, agility and mind (coloured against their base),
// attack, defense, and the HP and power with their maximums.
extern "C" void StatusMyDrawStatsPage(const MenuStrategyStatusMy* s, const MenuPoint& pos) {
    MenuStrategyStatus* base = (MenuStrategyStatus*)s;
    MenuPoint line(pos.x, pos.y + 0x49);
    base->DrawLine(line, 0x122);
    SetupScreenFont();
    gFontGlyphSize = 0x140;
    gFontLineSpacing = 2;
    char text[0x20];
    int v = s->mPlayer->GetForce();
    FormatStat(v, text);
    base->SetCompareColor(v & 0xFF, s->mPlayer->GetBaseForce());
    PrintfFontText(pos.x + 10 + TextPixelWidth("   Force:"), pos.y + 0x50, 0, text);
    CheckText(text);
    v = s->mPlayer->GetAgility();
    FormatStat(v, text);
    base->SetCompareColor(v & 0xFF, s->mPlayer->GetBaseAgility());
    PrintfFontText(pos.x + 10 + TextPixelWidth(" Agility:"), pos.y + 0x64, 0, text);
    CheckText(text);
    v = s->mPlayer->GetMind();
    FormatStat(v, text);
    base->SetCompareColor(v & 0xFF, s->mPlayer->GetBaseMind());
    PrintfFontText(pos.x + 10 + TextPixelWidth("    Mind:"), pos.y + 0x78, 0, text);
    CheckText(text);
    base->SetColor(gTextColorBlack);
    PrintfFontText(pos.x + 10, pos.y + 0x50, 0, "   Force:");
    PrintfFontText(pos.x + 10, pos.y + 0x64, 0, " Agility:");
    PrintfFontText(pos.x + 10, pos.y + 0x78, 0, "    Mind:");
    strcpy(text, "  Attack:");
    PrintfFontText(pos.x + 0xA0, pos.y + 0x50, 0, text);
    int before = s->mPlayer->GetAttack(1);
    base->SetCompareColor((s16)s->mPlayer->GetAttack(0), before);
    FormatNumberRight((s16)s->mPlayer->GetAttack(0), text, 3);
    PrintfFontText(pos.x + 0xA0 + TextPixelWidth("  Attack:"), pos.y + 0x50, 0, text);
    base->SetColor(gTextColorBlack);
    CheckText(text);
    strcpy(text, " Defense:");
    FormatNumberRight((s16)s->mPlayer->GetDefense(), text + 9, 3);
    PrintfFontText(pos.x + 0xA0, pos.y + 0x64, 0, text);
    CheckText(text);
    strcpy(text, STR_POWER1);
    char* number = text + 7;
    FormatNumberRight(PF(s->mPlayer, s16, 0x334), number, 3);
    PrintfFontText(pos.x + 0x1B, pos.y + 0x1E, 0, text);
    CheckText(text);
    strcpy(text, STR_POWER2);
    FormatNumberRight(PF(s->mPlayer, s16, 0x338), number, 3);
    PrintfFontText(pos.x + 0x1B, pos.y + 0x32, 0, text);
    CheckText(text);
    strcpy(text, STR_OF);
    int w = PrintfFontText(pos.x + 0x8E, pos.y + 0x1E, 0, text);
    before = PF(s->mPlayer, s16, 0xC);
    base->SetCompareColor(PF(s->mPlayer, s16, 0x336), before);
    FormatNumberRight(PF(s->mPlayer, s16, 0x336), text, 3);
    PrintfFontText(pos.x + 0x8E + w, pos.y + 0x1E, 0, text);
    CheckText(text);
    base->SetColor(gTextColorBlack);
    strcpy(text, STR_OF);
    w = PrintfFontText(pos.x + 0x8E, pos.y + 0x32, 0, text);
    before = PF(s->mPlayer, s16, 0x18);
    base->SetCompareColor(PF(s->mPlayer, s16, 0x33A), before);
    FormatNumberRight(PF(s->mPlayer, s16, 0x33A), text, 3);
    PrintfFontText(pos.x + 0x8E + w, pos.y + 0x32, 0, text);
    CheckText(text);
}

// The experience the level after level needs.
static inline u32 NextLevelExp(int kind, u8 level) {
    if (kind < 1 || kind > 0x20) {
        while (true) {
        }
    }
    level++;
    if (level < 1 || level > 50) {
        while (true) {
        }
    }
    return gLevelExp[kind - 1][(u32)(level - 1)];
}

#ifdef MODULE_ALONE
extern "C" void StatusMyDrawConditionsOnly(const MenuStrategyStatusMy* s, const MenuPoint& pos) {
    MenuPoint at(pos.x, pos.y + 0x1E);
    StatusMyDrawConditions(s, at);
}
#endif

// The level page: the experience to the next level and this round's
// points, then the conditions.
extern "C" void StatusMyDrawLevelPage(const MenuStrategyStatusMy* s, const MenuPoint& pos) {
    MenuStrategyStatus* base = (MenuStrategyStatus*)s;
    MenuPoint line(pos.x, pos.y + 0x49);
    base->DrawLine(line, 0x122);
    SetupScreenFont();
    base->SetColor(gTextColorBlack);
    gFontGlyphSize = 0x140;
    gFontLineSpacing = 2;
    char text[0x20];
    strcpy(text, STR_NEXT_LEVEL);
    PrintfFontText(pos.x + 0x24, pos.y + 0x1E, 0, text);
    CCreature* p = s->mPlayer;
    int left = 0;
    if (p->mLevel < 50) {
        u32 exp = p->mExp;
        left = NextLevelExp(p->mModelId, p->mLevel) - exp;
    }
    FormatNumberRight(left, text, 8);
    PrintfFontText(pos.x + 0x118 - TextPixelWidth(text), pos.y + 0x1E, 0, text);
    CheckText(text);
    strcpy(text, STR_COMPLETION);
    PrintfFontText(pos.x + 0x12, pos.y + 0x32, 0, text);
    FormatFullWidthNumberRight(PF(s->mPlayer, s16, 0x780), text, 6);
    strcpy(text + 6, "\x81\x93");
    PrintfFontText(pos.x + 0x118 - TextPixelWidth(text), pos.y + 0x32, 0, text);
    CheckText(text);
    StatusMyDrawConditions(s, MenuPoint(pos.x, pos.y + 0x50));
    if (gChargeMeterShown) {
        fn_3_6DAA0(s, MenuPoint(pos.x, pos.y + 0x50));
    }
}

// Where the conditions are listed.
static const RawPoint sConditionGrid[8] = {
    {0x00, 0x00}, {0x00, 0x14}, {0x00, 0x28}, {0x63, 0x00}, {0x63, 0x14}, {0x63, 0x28}, {0xC6, 0x00}, {0xC6, 0x14},
};

// The conditions a creature shows, as the tests read them.
static inline const ConditionState* ShownConditions(CCreature* c) {
    return (const ConditionState*)&c->mShownCondition;
}

// The status colours.
static Color sColorDark(0, 0, 0, 0xFF);
static Color sColorUp(0x80, 0xFF, 0x80, 0xFF);
static Color sColorDown(0xFF, 0x80, 0x80, 0xFF);
static Color sColorBlue(0x3A, 0x61, 0xDB, 0xFF);
static Color sColorWhite(0xFF, 0xFF, 0xFF, 0xFF);

// The player's conditions (or, with none, whether it is well, inactive or
// buffed).
extern "C" void StatusMyDrawConditions(const MenuStrategyStatusMy* s, const MenuPoint& pos) {
    SetupScreenFont();
    ((MenuStrategyStatus*)s)->SetColor(gTextColorBlack);
    const ConditionState* state = ShownConditions(s->mPlayer);
    gFontGlyphSize = 0x140;
    gFontLineSpacing = 2;
    MenuPoint base = pos;
    const RawPoint* at = sConditionGrid;
    s8 shown = 0;
    if (!state) {
        while (true) {
        }
    }
    u16 x = base.x;
    u16 y = base.y;
    for (u32 i = 0; i < 20; i++) {
        ConditionTest test = sConditions[i].mTest;
        if (test) {
            if ((state->*test)()) {
                PrintfFontText(x + at->x, y + at->y, 0, sConditions[i].mName);
                shown++;
            }
        } else {
            at++;
        }
    }
    if (shown == 0) {
        const char* text;
        CCreature* p = s->mPlayer;
        if (!p->mActive49) {
            text = gMsgStatusNormal;
            int kind = p->mModelId;
            if (kind == 1 && (p->mBuffs & 0x3F)) {
                static const char* sBuffs[6] = {gMsgStatusResistFire, gMsgStatusResistCold, gMsgStatusResistWind,
                                                gMsgStatusResistLightning, gMsgStatusNoSleep, gMsgStatusNoPoison};
                for (int i = 0; i < 6; i++) {
                    if ((1 << i) & s->mPlayer->mBuffs) {
                        text = sBuffs[i];
                        break;
                    }
                }
            }
        } else {
            text = gMsgStatusFainted;
        }
        PrintfFontText(pos.x + sConditionGrid[0].x, pos.y + sConditionGrid[0].y, 0, text);
    }
}

extern "C" void fn_3_6DAA0(const MenuStrategyStatusMy* s, const MenuPoint& pos) {
}

// The player's name, centred over the window.
extern "C" void StatusMyDrawName(const MenuStrategyStatusMy* s, const MenuPoint& pos) {
    int length = strlen(s->mPlayer->GetName());
    MenuPoint p(pos.x + (0x122 - length * 10) / 2, pos.y - 0x1C);
    ((MenuStrategyStatus*)s)->DrawLabel(s->mPlayer->GetName(), p);
}

// The header: the level and the experience.
extern "C" void StatusMyDrawHeader(const MenuStrategyStatusMy* s, const MenuPoint& pos) {
    SetupScreenFont();
    gFontGlyphSize = 0x140;
    gFontLineSpacing = 2;
    ((MenuStrategyStatus*)s)->SetColor(gTextColorBlack);
    char text[0x20];
    strcpy(text, " Level");
    FormatFullWidthNumber(PF(s->mPlayer, u8, 0x346), text + 6);
    PrintfFontText(pos.x + 10, pos.y, 0, text);
    CheckText(text);
    int length = FormatNumber(PF(s->mPlayer, int, 0x340), text);
    PrintfFontText(pos.x + 0x118 - FullWidthCharsWidth(length) / 2, pos.y, 0, text);
    CheckText(text);
    if (length < 3) {
        length = 3;
    }
    PrintfFontText(pos.x + 0x118 - FullWidthCharsWidth(length + 9) / 2, pos.y, 0, STR_EXP);
}

// A party member's row: the name (dark red when badly hurt), the level
// and the HP bar. The member is const (its level is read ahead of the text
// size stores), but what it is passed to is not declared so.
extern "C" void StatusMyDrawPartyRow(const MenuStrategyStatusMy* s, const MenuPoint& pos, const CCreature* c) {
    SetupScreenFont();
    gFontGlyphSize = 0x140;
    gFontLineSpacing = 2;
    if (HurtLevel__FP9CCreature((CCreature*)c) == 2) {
        ((MenuStrategyStatus*)s)->SetColor(*(const TextColor*)&COLOR_DARK_RED);
    } else {
        ((MenuStrategyStatus*)s)->SetColor(gTextColorBlack);
    }
    PrintfFontText(pos.x + 10, pos.y + 3, 0, ((CCreature*)c)->GetName());
    gFontGlyphSize = 0x100;
    gFontLineSpacing = 2;
    int w = PrintfFontText(pos.x + 0x78, pos.y + 6, 0, "LV");
    gFontGlyphSize = 0x140;
    gFontLineSpacing = 2;
    char text[0x20];
    u8 level = c->mLevel;
    sprintf(text, "%d", level);
    PrintfFontText(pos.x + 0x78 + w, pos.y + 3, 0, text);
    DrawSmallHpPowerBars(pos.x + 0xA0, pos.y, (CCreature*)c, 0xFF, s->mFrame);
}

// Whether a pad button went down (after the input delay) or is held.
extern "C" u8 StatusMyButtonDownOrHeld(const MenuStrategyStatusMy* s, u32 mask, PlayerPad* pad) {
    if (!(s->mInputDelay > 0) && PadButtonsPressed(pad, mask)) {
        return 1;
    }
    return IsPadUsable(pad) ? (u8)((mask & gPads[pad->mPort].mButtons) != 0) : (u8)0;
}
