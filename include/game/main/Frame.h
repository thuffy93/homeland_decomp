#ifndef GAME_MAIN_FRAME_H
#define GAME_MAIN_FRAME_H

// The UI frames (windows) of main.dol, unk_80009CF0 through unk_800135C0.
// Class names come from their RTTI; method and member names are guesses.
// The REL code's view of Frame is in include/game/SocketBase.h.
//
// Hierarchy: Frame <- FrameText <- FrameAttachmentCaption, FrameTextArray,
// FrameSystemMessage, FrameNotice; Frame <- MenuFrame <- MenuFrameRowCol <-
// MenuFrameScroll, MenuFrameDiscrete, ...; MenuStrategy <-
// MenuStrategyShortcut.

#include "game/main/Pad.h"

// fn_800138D0 (unk_800135C0): whether the menu's strategy is active.
extern "C" bool fn_800138D0(void* menu);

// A text color (passed by value).
struct TextColor {
    u8 r, g, b, a;
};

// Base of the frames. The destructor and vtable are in unk_8000A81C, the
// frame heap's operator new and delete too.
class Frame {
public:
    static void* operator new(unsigned long size);
    static void operator delete(void* p);

    Frame() {}

    // Sets up the window (unk_8000A81C): at (x, y), or centered there.
    void Init(s16 x, s16 y, s16 id, u16 width, u16 height, int centered);
    void SetSize(u16 width, u16 height);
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
    /* 0x14 */ // vtable (data members are declared first)

    virtual ~Frame();
    virtual void Update() = 0;
    virtual void Draw() = 0;
    // Whether the frame is shown (unk_80009CF0).
    virtual bool IsVisible() const;
};

// A frame showing text; its methods are in unk_8000B738. The destructor is
// implicit.
class FrameText : public Frame {
public:
    virtual void Update();
    virtual void Draw();
};

// A caption attached to a menu (unk_8000BF78): visible only while the
// menu's strategy is active.
class FrameAttachmentCaption : public FrameText {
public:
    virtual ~FrameAttachmentCaption();
    virtual bool IsVisible() const;

    /* 0x018 */ u8 _018[0x120 - 0x18];
    /* 0x120 */ void* mMenu;
};

// A one-line notice shown for mTimer frames (unk_8000D380).
class FrameNotice : public Frame {
public:
    FrameNotice();
    virtual ~FrameNotice();
    virtual void Update();
    virtual void Draw();

    void Reset();

    /* 0x18 */ char mText[0x80];
    /* 0x98 */ int mTimer;
};

// A window listing lines of text (unk_8000C100).
class FrameTextArray : public Frame {
public:
    FrameTextArray(s16 x, s16 y, const char** lines, int count);
    virtual ~FrameTextArray();
    virtual void Update();
    virtual void Draw();

    void SetLines(const char** lines, int count);
    int CalcWidth(int length);
    int CalcHeight();

    /* 0x18 */ const char** mLines;
    /* 0x1C */ int mCount;
};

// How a menu reacts to the pad (unk_80012F64): mResult is the chosen item,
// -1 when cancelled.
class MenuStrategy {
public:
    /* 0x0 */ int mResult;
    /* 0x4 */ // vtable (data members are declared first)

    // Confirm chooses sel, cancel gives -1; true when either happened.
    virtual bool Input(int sel, PlayerPad* pad);
    virtual void Vfunc0C(); // unk_8000DAF0
    virtual bool Close();
};

#endif
