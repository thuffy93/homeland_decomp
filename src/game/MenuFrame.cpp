// main.dol 0x8000DAF0-0x8000E38C: MenuFrame, the window of a menu: its
// opening animation, item text setup, caption and auto-close timeout.
#include "game/main/Menu.h"

extern "C" {
void* FrameCellAlloc(unsigned long size); // the frame heap (FrameManager.cpp)
// Draws a window background (Frame.cpp).
void DrawWindowBack(int a, TextColor color, int style, const int* rect);
// 2D drawing (Font.cpp, unk_8002EF60).
void InitFontCaption(int a, int width, int height);
void Setup2DTexturedTinted();
void BeginTexQuadsColored(int a, int b, TextColor color);
void EndPrims2D();
void EmitTexQuadS16(u8* texture, s16 x0, s16 y0, s16 x1, s16 y1, int flags);
void SetScreenProjection();
long labs(long x);
extern s16 gFontGlyphSize;
extern s16 gFontLineSpacing;
extern u8 kRectNextArrow[]; // the arrow icon
}

static const TextColor sFocusedColor = {0xEB, 0xEB, 0xEB, 0xE6};
extern const TextColor gItemTextColor = {0x00, 0x00, 0x00, 0xFF}; // lit item
extern const TextColor gItemTextColorDim = {0x40, 0x40, 0x64, 0xFF}; // unlit item
extern const TextColor gUnfocusedWindowColor = {0xBF, 0xBF, 0xBF, 0x99}; // unfocused window
extern const MenuPoint gWindowBorderSize = {8, 8}; // a window border's size (the RELs read it; Draw's 8s are constants)

extern const TextColor gFocusedWindowColor = sFocusedColor; // focused window

// The window color: lighter when focused.
static inline const TextColor& WindowColor(const MenuFrame* frame) {
    return *((frame->mFrameFlags & 1) ? &gFocusedWindowColor : &gUnfocusedWindowColor);
}

// Sets the 2D text size (Font.cpp's state).
static inline void SetTextSize(s16 size) {
    gFontLineSpacing = 2;
    gFontGlyphSize = size << 4;
}

MenuFrame::~MenuFrame() {
    if (mCaption) {
        static const u8 closed = 0x40;
        mCaption->mFlags |= closed;
        mCaption = 0;
    }
}

void* MenuFrame::operator new(unsigned long size) {
    return FrameCellAlloc(size);
}

void MenuFrame::Init(const MenuPoint& pos, const MenuPoint& size, Menu* menu,
                     MenuStrategy* strategy, u16 fontSize) {
    Frame::Init(pos.x, pos.y, 0, size.x, size.y, 0);
    mFontSize = fontSize;
    mFrameFlags = 1;
    mCursor = 0;
    mAnimate = 1;
    mShowArrow = 0;
    mOpenTimer = 0;
    mArrowTimer = 6;
    mArrowFrame = 0;
    mPadMode = 0;
    mStyle = 0;
    mMenu = menu;
    mStrategy = strategy;
    mCaption = 0;
    SetTimeout(0, 0);
    mShowCursor = 1;
}

void MenuFrame::DrawWindow() {
    SetScreenProjection();
    if (mAnimate) {
        if (mOpenTimer != 0 && --mOpenTimer != 0) {
            int hw = labs(mRight - mX) / 8;
            int hh = labs(mBottom - mY) / 8;
            int rect[4];
            rect[0] = 320 - hw;
            rect[1] = 240 - hh;
            rect[2] = 320 + hw;
            rect[3] = 240 + hh;
            int t = 3 - mOpenTimer;
            rect[0] = rect[0] + t * (mX - rect[0]) / 3;
            rect[1] = rect[1] + t * (mY - rect[1]) / 3;
            rect[2] = rect[2] + t * (mRight - rect[2]) / 3;
            rect[3] = rect[3] + t * (mBottom - rect[3]) / 3;
            DrawWindowBack(0, WindowColor(this), mStyle, rect);
            return;
        }
        int style = mStyle;
        DrawWindowBack(0, WindowColor(this), style, &mX);
        if (mShowArrow) {
            s16 x = (mX + mRight) / 2;
            s16 y = mBottom + 4;
            SetScreenProjection();
            Setup2DTexturedTinted();
            static const TextColor arrow = {0xFF, 0xFF, 0xFF, 0xC8};
            BeginTexQuadsColored(1, 3, arrow);
            EmitTexQuadS16(kRectNextArrow, x - 12, y - 12 + mArrowFrame, x + 12, y + 12 + mArrowFrame, 0);
            EndPrims2D();
        }
    }
    SetTextSize(mFontSize);
    BeginText();
}

void MenuFrame::BeginText() const {
    f32 size = mFontSize;
    f32 scale = 24.0f / size;
    InitFontCaption(1, 640.0f * scale, 480.0f * scale);
    MenuSetItemColor(mFrameFlags & 1);
}

void MenuFrame::DrawIcon(u8* texture, s16 x0, s16 y0, s16 x1, s16 y1, int flags) {
    Setup2DTexturedTinted();
    BeginTexQuadsColored(1, 3, WindowColor(this));
    EmitTexQuadS16(texture, x0, y0, x1, y1, flags);
    EndPrims2D();
}

void MenuFrame::SetTimeout(s16 frames, s8 fixed) {
    mTimeout = frames;
    mTimeLeft = frames;
    mTimeoutFixed = fixed;
}

void MenuFrame::ResetTimeout() {
    if (!mTimeoutFixed) {
        mTimeLeft = mTimeout;
    }
}

int MenuFrame::CheckTimeout(PlayerPad* pad) {
    if (mTimeout <= 0) {
        return 0;
    }
    if (PadGetStatus(pad)->mPressed) {
        ResetTimeout();
        return 0;
    }
    if (--mTimeLeft > 0) {
        return 0;
    }
    mTimeout = 0;
    return Close();
}

int MenuFrame::Close() {
    return mStrategy->Close();
}

void MenuFrame::SetCaption(s16 x, s16 y, const char* text) {
    if (!mCaption) {
        mCaption = new FrameText(x, y, text);
    }
}

int MenuFrame::Input(PlayerPad* pad) {
    if (mShowArrow) {
        if (--mArrowTimer < 0) {
            mArrowTimer = 6;
            if (++mArrowFrame > 2) {
                mArrowFrame = 0;
            }
        }
    }
    return mStrategy->Input(0, pad);
}

void MenuFrame::Draw() {
    DrawWindow();
    if (mOpenTimer == 0) {
        MenuPoint pos;
        pos.x = mX + 8;
        pos.y = mY + 8;
        mStrategy->DrawItem(0, pos, this);
    }
}

void MenuStrategy::DrawItem(int index, const MenuPoint& pos, MenuFrame* frame) const {}

bool MenuFrame::IsVisible() const {
    bool visible;
    if (mMenu) {
        visible = false;
        if (!(mFlags & 0x20) && mMenu->IsShown()) {
            visible = true;
        }
    } else {
        visible = (mFlags & 0x20) ? false : true;
    }
    return visible;
}

void MenuFrame::SetCursor(int cursor) {
    mCursor = cursor;
}

void MenuFrame::Update() {}
