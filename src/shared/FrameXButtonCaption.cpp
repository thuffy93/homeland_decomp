// A menu caption with the X-button icon drawn at its left (alone and
// client).
//
// The REL code's view of the frame classes: FrameAttachmentCaption's
// destructor is inline here (the derived destructor inlines it), while the
// main.dol headers (include/game/main/Frame.h) declare it out of line.
#include "types.h"

struct TextColor {
    u8 r, g, b, a;
};

class Menu;

class Frame {
public:
    static void operator delete(void* p);

    /* 0x00 */ s16 m0;
    /* 0x02 */ u8 mFlags;
    /* 0x03 */ u8 _03;
    /* 0x04 */ int mX;
    /* 0x08 */ int mY;
    /* 0x0C */ int mRight;
    /* 0x10 */ int mBottom;
    /* 0x14 */ // vtable

    virtual ~Frame();
    virtual void Update() = 0;
    virtual void Draw() = 0;
    virtual bool IsVisible() const;
};

class FrameText : public Frame {
public:
    virtual void Update();
    virtual void Draw();

    /* 0x018 */ char mText[0x100];
    /* 0x118 */ bool mAutoSize;
    /* 0x11A */ u16 mWidth;
    /* 0x11C */ u16 mHeight;
};

class FrameAttachmentCaption : public FrameText {
public:
    virtual ~FrameAttachmentCaption() {}
    virtual bool IsVisible() const;

    /* 0x120 */ Menu* mMenu;
};

class FrameXButtonCaption : public FrameAttachmentCaption {
public:
    virtual ~FrameXButtonCaption();
    virtual void Draw();
};

extern "C" {
void fn_8002F108();                                      // begin 2D drawing (main.dol)
void fn_8002FAA4(int a, int b, TextColor color);         // (main.dol)
void fn_8002FC3C(u8* texture, s16 x0, s16 y0, s16 x1, s16 y1, int flags); // draw a texture
void fn_8002FC38();                                      // end 2D drawing (main.dol)
extern u8 lbl_800F4818[];                                // the X-button icon
}

void FrameXButtonCaption::Draw() {
    FrameText::Draw();
    int x = mX;
    int y = mY;
    fn_8002F108();
    TextColor color = {0x80, 0x80, 0x80, 0xB4};
    fn_8002FAA4(1, 3, color);
    fn_8002FC3C(lbl_800F4818, x + 0xE, y + 7, x + 0x2E, y + 0x1F, 0);
    fn_8002FC38();
}

FrameXButtonCaption::~FrameXButtonCaption() {}
