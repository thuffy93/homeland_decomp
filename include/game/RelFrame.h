#ifndef GAME_RELFRAME_H
#define GAME_RELFRAME_H

// The REL code's view of main.dol's frame classes (main.dol's own view is
// include/game/main/Frame.h; do not include both). Where the REL objects
// show it, functions main.dol defines out of line are inline here: Frame's
// IsVisible (its weak REL copy, IsVisible__5FrameCFv, fills that slot in the
// REL frames' vtables), FrameAttachmentCaption's destructor, and the
// implicit Frame constructor.

#include "types.h"

class Menu;

// A text color (passed by value).
struct TextColor {
    u8 r, g, b, a;
};

class Frame {
public:
    static void* operator new(unsigned long size);
    static void operator delete(void* p);

    Frame() {}
    Frame(s16 x, s16 y, s16 a, u16 width, u16 height, int flags) {
        Init(x, y, a, width, height, flags);
    }
    void Init(s16 x, s16 y, s16 a, u16 width, u16 height, int flags);
    void SetSize(u16 width, u16 height);
    void Move(s16 x, s16 y);
    // Really FrameText::SetText(const char*); the REL code names it this way.
    void SetCode(int code);
    // Draws the window background.
    void BeginDraw();
    // Draws text at (x, y) inside the window.
    void DrawText(int x, int y, const char* text, TextColor color, int size);

    /* 0x00 */ s16 m0;
    /* 0x02 */ u8 mFlags; // 0x20: hidden
    /* 0x03 */ u8 _03;
    /* 0x04 */ int mX;
    /* 0x08 */ int mY;
    /* 0x0C */ int mRight;
    /* 0x10 */ int mBottom;
    /* 0x14 */ // vtable

    virtual ~Frame();
    virtual void Update() = 0;
    virtual void Draw() = 0;
    virtual bool IsVisible() const { return !(mFlags & 0x20); }
};

class FrameText : public Frame {
public:
    FrameText(const char* text);
    FrameText(s16 x, s16 y, const char* text);
    virtual void Update();
    virtual void Draw();

    /* 0x018 */ char mText[0x100];
    /* 0x118 */ bool mAutoSize;
    /* 0x11A */ u16 mWidth;
    /* 0x11C */ u16 mHeight;
};

class FrameAttachmentCaption : public FrameText {
public:
    FrameAttachmentCaption(s16 x, s16 y, const char* text, Menu* menu) : FrameText(x, y, text) {
        mMenu = menu;
    }
    virtual ~FrameAttachmentCaption() {}
    virtual bool IsVisible() const;

    /* 0x120 */ Menu* mMenu;
};

// A caption with the X-button icon at its left (FrameXButtonCaption.cpp).
class FrameXButtonCaption : public FrameAttachmentCaption {
public:
    FrameXButtonCaption(s16 x, s16 y, const char* text, Menu* menu)
        : FrameAttachmentCaption(x, y, text, menu) {}
    virtual ~FrameXButtonCaption();
    virtual void Draw();
};

#endif
