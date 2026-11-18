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

// Base of the frames. The destructor and vtable are in unk_8000A81C, the
// frame heap's operator new and delete too.
class Frame {
public:
    static void* operator new(unsigned long size);
    static void operator delete(void* p);

    /* 0x00 */ u8 _00[2];
    /* 0x02 */ u8 mFlags; // 0x20: hidden
    /* 0x03 */ u8 _03[0x14 - 0x3];
    /* 0x14 */ // vtable (data members are declared first)

    virtual ~Frame();
    virtual void Vfunc0C() = 0;
    virtual void Vfunc10() = 0;
    // Whether the frame is shown (unk_80009CF0).
    virtual bool IsVisible() const;
};

// A frame showing text; its methods are in unk_8000B738. The destructor is
// implicit.
class FrameText : public Frame {
public:
    virtual void Vfunc0C();
    virtual void Vfunc10();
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
