// main.dol 0x8000A918-0x8000B738: Frame, the base of the UI windows (its
// set-up, destructor, heap and placement), and the window drawing helpers:
// text in a window, the window background (nine pieces around a shaded
// middle), a background scaled about its center and the scroll bar. Names
// are guesses; the functions other units call keep their fn_ names.
#include "game/main/Frame.h"

extern "C" {
long labs(long x);

// The frame manager (FrameManager.cpp).
void* FrameCellAlloc(unsigned long size);
void FrameCellFree(void* p);
bool RegisterFrame(Frame* frame);
bool UnregisterFrame(Frame* frame);

// Text (Font.cpp).
int TextPixelWidth(const char* text); // width
int FullWidthCharsWidth(int cols);         // width of cols characters
int TextLinesHeight(int lines);        // height of lines lines
int TextPixelHeight(const char* text); // height
void PrintfFontText(s16 x, s16 y, s16 z, const char* format, ...);
extern s16 gFontGlyphSize;
extern s16 gFontLineSpacing;
// Window and icon textures (Font.cpp's .rodata).
extern u8 kRectWholeTexture[];
extern u8 kRectWindowTopLeft[];
extern u8 kRectWindowTopRight[];
extern u8 kRectWindowBottomRight[];
extern u8 kRectWindowBottomLeft[];
extern u8 kRectWindowLeft[];
extern u8 kRectWindowTop[];
extern u8 kRectWindowRight[];
extern u8 kRectWindowBottom[];
extern u8 kRectScrollArrowUp[]; // arrow up
extern u8 kRectScrollArrowDown[]; // arrow down
extern u8 kRectScrollTrackTop[];
extern u8 kRectScrollTrackBottom[];
extern u8 kRectScrollTrackMiddle[];
extern u8 kRectScrollThumbMiddle[];
extern u8 kRectScrollThumbTop[];
extern u8 kRectScrollThumbBottom[];

// 2D drawing (draw_2d.cpp).
void Setup2DTexturedTinted();
void BeginTexQuadsColored(int a, int b, TextColor color);
void EndPrims2D();
void EmitTexQuadS16(u8* texture, s16 x0, s16 y0, s16 x1, s16 y1, int flags);
void EmitScreenMappedQuad(u8* texture, s16 x0, s16 y0, s16 x1, s16 y1, int flags, f32 scale);
void SetScreenProjection();
void SetupScreenFont();
void GXSetChanMatColor(u32 chan, TextColor color);

void DrawTextAtScreenPos(int x, int y, int z, const char* text, TextColor color, int size);
int TextWindowWidth(const char* text);
int TextWindowHeight(const char* text, int size);
void DrawWindowBack(int a, const TextColor& color, int style, const int* rect);
}

static inline void SetFontSize(s16 size) {
    gFontGlyphSize = size << 4;
    gFontLineSpacing = 2;
}

static const TextColor sWindowColor = {0xEB, 0xEB, 0xEB, 0xE6};

void Frame::Init(s16 x, s16 y, s16 id, u16 width, u16 height, int centered) {
    if (centered == 1) {
        mX = x - width / 2;
        mY = y - height / 2;
    } else {
        mX = x;
        mY = y;
    }
    mRight = mX + width;
    mBottom = mY + height;
    mFlags = 0x80;
    RegisterFrame(this);
    mTextZ = id;
    mFrameId = 0;
}

// Centered on the screen.
extern "C" void InitFrameCentered(Frame* frame, s16 id, u16 width, u16 height) {
    frame->Init(320, 240, id, width, height, 1);
}

Frame::~Frame() {
    UnregisterFrame(this);
}

void* Frame::operator new(unsigned long size) {
    return FrameCellAlloc(size);
}

void Frame::operator delete(void* p) {
    FrameCellFree(p);
}

void Frame::Move(s16 x, s16 y) {
    s16 width = mRight - mX;
    s16 height = mBottom - mY;
    int nx = mX = x;
    int ny = mY = y;
    mRight = nx + width;
    mBottom = ny + height;
}

// Centers the window horizontally.
extern "C" void CenterFrameX(Frame* frame) {
    s16 width = frame->mRight - frame->mX;
    frame->mX = 320 - width / 2;
    frame->mRight = frame->mX + width;
}

extern "C" void SetFrameSizeAroundOrigin(Frame* frame, u16 width, u16 height) {
    frame->mX = -width / 2;
    frame->mY = -height / 2;
    frame->mRight = frame->mX + width;
    frame->mBottom = frame->mY + height;
}

void Frame::SetSize(u16 width, u16 height) {
    mRight = mX + width;
    mBottom = mY + height;
}

void Frame::BeginDraw() {
    SetScreenProjection();
    DrawWindowBack(0, sWindowColor, 0, &mX);
}

void Frame::DrawText(int x, int y, const char* text, TextColor color, int size) {
    DrawTextAtScreenPos(mX + x, mY + y, mTextZ, text, color, size);
}

extern "C" void DrawTextAtScreenPos(int x, int y, int z, const char* text, TextColor color, int size) {
    SetupScreenFont();
    GXSetChanMatColor(4, color);
    SetFontSize(size);
    PrintfFontText(x, y, z, text);
}

// Draws text centered across the window.
extern "C" void DrawFrameTextCentered(Frame* frame, int y, const char* text, TextColor color, int size) {
    SetFontSize(size);
    int width = labs(frame->mRight - frame->mX);
    int half = TextPixelWidth(text) / 2;
    frame->DrawText(width / 2 - half, y, text, color, size);
}

// Draws text in a window of its size centered at (x, y).
extern "C" void DrawTextWindowAt(int x, int y, const char* text, TextColor color, int size) {
    int width = TextWindowWidth(text);
    int height = TextWindowHeight(text, 20);
    int rect[4];
    x -= width / 2;
    y -= height / 2;
    rect[0] = x;
    rect[1] = y;
    rect[2] = x + width;
    rect[3] = y + height;
    SetScreenProjection();
    Setup2DTexturedTinted();
    DrawWindowBack(0, sWindowColor, 0, rect);
    DrawTextAtScreenPos(x + 8, y + 8, 0, text, color, size);
}

extern "C" void DrawTextWindowCentered(const char* text, TextColor color, int size) {
    DrawTextWindowAt(320, 240, text, color, size);
}

// The window width for text.
extern "C" int TextWindowWidth(const char* text) {
    SetFontSize(20);
    return TextPixelWidth(text) + 16;
}

extern "C" int TextWindowWidthForCols(int cols, int size) {
    SetFontSize(size);
    return FullWidthCharsWidth(cols) + 16;
}

extern "C" int TextWindowHeightForLines(int lines, int size) {
    SetFontSize(size);
    return TextLinesHeight(lines) + 16;
}

// The window height for text.
extern "C" int TextWindowHeight(const char* text, int size) {
    SetFontSize(size);
    return TextPixelHeight(text) + 16;
}

// Draws a window background over rect.
extern "C" void DrawWindowBack(int a, const TextColor& color, int style, const int* rect) {
    s16 y0 = rect[1];
    s16 y1 = rect[3];
    s16 x0 = rect[0];
    s16 x1 = rect[2];
    TextColor shade;
    f32 k = 0.7f;
    shade.r = color.r * k;
    shade.g = color.g * k;
    shade.b = color.b * k;
    shade.a = color.a * k;
    BeginTexQuadsColored(1, style, shade);
    EmitScreenMappedQuad(kRectWholeTexture, x0 + 8, y0 + 8, x1 - 8, y1 - 8, a, 2.0f);
    EndPrims2D();
    BeginTexQuadsColored(8, 2, shade);
    EmitTexQuadS16(kRectWindowTopLeft, x0, y0, x0 + 8, y0 + 8, a);
    EmitTexQuadS16(kRectWindowTopRight, x1 - 8, y0, x1 + 8, y0 + 16, a);
    EmitTexQuadS16(kRectWindowBottomLeft, x0, y1 - 8, x0 + 16, y1 + 8, a);
    EmitTexQuadS16(kRectWindowBottomRight, x1 - 8, y1 - 8, x1 + 8, y1 + 8, a);
    EmitTexQuadS16(kRectWindowTop, x0 + 8, y0, x1 - 8, y0 + 8, a);
    EmitTexQuadS16(kRectWindowLeft, x0, y0 + 8, x0 + 8, y1 - 8, a);
    EmitTexQuadS16(kRectWindowBottom, x0 + 16, y1 - 8, x1 - 8, y1 + 8, a);
    EmitTexQuadS16(kRectWindowRight, x1 - 8, y0 + 16, x1 + 8, y1 - 8, a);
    EndPrims2D();
}

// Draws a window background over rect scaled by scale about its center
// (nothing while smaller than 16 pixels both ways).
extern "C" void DrawWindowBackScaled(int a, const TextColor& color, int style, const int* rect, f32 scale) {
    f32 width = scale * labs(rect[2] - rect[0]);
    f32 height = scale * labs(rect[3] - rect[1]);
    f32 cx = 0.5f * (rect[0] + rect[2]);
    f32 cy = 0.5f * (rect[1] + rect[3]);
    if (width >= 16.0f || height >= 16.0f) {
        if (width < 16.0f) {
            width = 16.0f;
        }
        if (height < 16.0f) {
            height = 16.0f;
        }
        int w = width;
        int h = height;
        int x = cx - 0.5f * width;
        int y = cy - 0.5f * height;
        int r[4];
        r[0] = x;
        r[1] = y;
        r[2] = x + w;
        r[3] = y + h;
        DrawWindowBack(a, color, style, r);
    }
}

// Draws a scroll bar along the right edge of rect: rows visible of total,
// from top.
extern "C" void DrawWindowScrollBar(s16 visible, s16 total, s16 top, u8 arrows, const int* rect, TextColor color) {
    int end;
    int left;
    int right;
    int y0;
    int len;
    int barTop;
    int barBottom;
    int style;
    right = rect[2] - 8;
    left = right - 16;
    end = top + visible;
    y0 = rect[1] + 8;
    len = rect[3] - rect[1] - 16;
    s16 count = total > (s16)end ? total : (s16)end;
    f32 n = count;
    f32 above = top / n;
    f32 below = (n - end) / n;
    barTop = (y0 + 16) + (len - 32) * above;
    barBottom = (rect[3] - 24) - (len - 32) * below;
    style = 6;
    if (arrows) {
        if (top != 0) {
            style = 7;
        }
        if (end < total) {
            style++;
        }
    }
    Setup2DTexturedTinted();
    BeginTexQuadsColored(style, 3, color);
    EmitTexQuadS16(kRectScrollTrackTop, left, y0, right, y0 + 16, 0);
    EmitTexQuadS16(kRectScrollTrackBottom, left, y0 + len - 16, right, y0 + len, 0);
    EmitTexQuadS16(kRectScrollTrackMiddle, left, y0 + 16, right, rect[3] - 16, 0);
    EmitTexQuadS16(kRectScrollThumbMiddle, left, barTop, right, barBottom, 0);
    EmitTexQuadS16(kRectScrollThumbTop, left, barTop - 16, right, barTop, 0);
    EmitTexQuadS16(kRectScrollThumbBottom, left, barBottom, right, barBottom + 16, 0);
    if (arrows) {
        if (top != 0) {
            s16 x = rect[0] + (rect[2] - rect[0]) / 2 - 12;
            s16 y = rect[1] - 12;
            EmitTexQuadS16(kRectScrollArrowUp, x, y, x + 24, y + 24, 0);
        }
        if (end < total) {
            s16 x = rect[0] + (rect[2] - rect[0]) / 2 - 12;
            s16 y = rect[3] - 12;
            EmitTexQuadS16(kRectScrollArrowDown, x, y, x + 24, y + 24, 0);
        }
    }
    EndPrims2D();
}
