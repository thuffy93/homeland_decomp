// main.dol 0x80009DEC-0x8000A918: FrameManager (the name its cell pool is
// given), the heap the frames are allocated from (TCellArray<Frame>, named
// by its RTTI) and the list of live frames, which it updates and draws every
// frame and deletes once closed. The first two frames are the message window
// (FrameSystemMessage) and the notice line, which are created at startup and
// handled apart from the others. Names are guesses; the functions the RELs
// call keep their fn_ names.
#include "game/main/Frame.h"
#include "game/main/FrameList.h"
#include "game/main/CellArray.h"

template <class T>
class TCellArray : public CellArray {
public:
    ~TCellArray() {}
};

// The message window (FrameSystemMessage.cpp).
class FrameSystemMessage : public Frame {
public:
    FrameSystemMessage(s16 lines, u8 flag);
    virtual void Update();
    virtual void Draw();

    /* 0x0018 */ u8 _18[0x2AD4 - 0x18];
};

extern "C" {
void UpdateMenus();  // updates the menus (MenuManager.cpp)
void Setup2DTexturedTinted();  // draw_2d.cpp
extern int g2DVertexSetup; // draw_2d.cpp

void DeleteClosedFrames();
void DrawFrameIfVisible(Frame* frame);
}

static u8 sUnused[0x24];
static u8 sFrameMemory[0x2AD4 * 15 + 16];
static TCellArray<Frame> sFrameCells;
static FrameList sFrames;
static u8 sUpdateEnabled = 1;
static u8 sDrawEnabled = 1;
extern "C" {
FrameSystemMessage* gSystemMessageFrame; // the message window
}
static FrameNotice* sNotice;
static int sUnk;

extern "C" void* FrameCellAlloc(unsigned long size) {
    void* p = sFrameCells.Alloc(size);
    if (!p) {
        while (true) {}
    }
    return p;
}

extern "C" void FrameCellFree(void* p) {
    CellArray* cells = &sFrameCells; // Free is a virtual call, not devirtualized
    cells->Free(sFrameCells.IndexOf(p));
}

extern "C" void InitFrameManager() {
    if (gSystemMessageFrame) {
        while (true) {}
    }
    if (sNotice) {
        while (true) {}
    }
    u32 count = 0;
    for (FrameList::Iterator it = sFrames.Begin(); !it.IsEnd(); ++it, count++) {
    }
    if (count != 0) {
        while (true) {}
    }
    sFrameCells.Init(sFrameMemory, 0x2AD4, 15, (int)"FrameManager");
    gSystemMessageFrame = new FrameSystemMessage(4, 0);
    sNotice = new FrameNotice();
    sUnk = 0;
    sDrawEnabled = 1;
}

// Moves it n nodes on (back if negative). Past either end it gives the end
// (or, with wrap, stays at the end going forward / gives the first node
// going back).
FrameList::Iterator FrameList::Advance(Iterator it, s16 n, bool wrap) {
    if (n == 0) {
        return it;
    }
    if (n > 0) {
        ++it;
        while (--n != 0 && !it.AtEnd()) {
            ++it;
        }
        if (n == 0 || wrap) {
            return it;
        }
        return Iterator();
    }
    u32 back = -n;
    u32 index = IndexOf(it);
    if (back > index) {
        if (wrap) {
            return Begin();
        }
        return Iterator();
    }
    index -= back;
    return At(index);
}

// The first frame after the message window and the notice.
static FrameList::Iterator FirstUserFrame() {
    FrameList::Iterator it = sFrames.Begin();
    ++it;
    ++it;
    return it;
}

// Deletes every frame but the message window and the notice.
extern "C" void DeleteUserFrames() {
    FrameList::Iterator it = FirstUserFrame();
    while (!it.IsEnd()) {
        FrameList::Iterator next = sFrames.Advance(it, 1, true);
        Frame* frame = *it;
        delete frame;
        it = next;
    }
}

extern "C" void UpdateFrames() {
    gSystemMessageFrame->Update();
    UpdateMenus();
    if (sUpdateEnabled) {
        for (FrameList::Iterator it = sFrames.Begin(); !it.IsEnd(); ++it) {
            Frame* frame = *it;
            if (frame != gSystemMessageFrame && !(frame->mFlags & 0xD0)) {
                frame->Update();
            }
        }
        DeleteClosedFrames();
    }
}

// Deletes the closed frames.
extern "C" void DeleteClosedFrames() {
    FrameList::Iterator it = FirstUserFrame();
    while (!it.IsEnd()) {
        FrameList::Iterator next = sFrames.Advance(it, 1, true);
        Frame* frame = *it;
        if (frame->mFlags & 0x40) {
            delete frame;
            it = next;
        } else {
            ++it;
        }
    }
}

extern "C" Frame* FindFrameById(int id) {
    for (FrameList::Iterator it = FirstUserFrame(); !it.IsEnd(); ++it) {
        if (id == (*it)->mFrameId) {
            return *it;
        }
    }
    return 0;
}

// Draws the frames below the menus (and the notice).
extern "C" void DrawFramesBelowMenus() {
    if (sDrawEnabled) {
        g2DVertexSetup = 0;
        for (FrameList::Iterator it = FirstUserFrame(); !it.IsEnd(); ++it) {
            Frame* frame = *it;
            if (!(frame->mFlags & 1)) {
                DrawFrameIfVisible(frame);
            }
        }
        DrawFrameIfVisible(sNotice);
    }
}

// Draws the frames above the menus (and the message window).
extern "C" void DrawFramesAboveMenus() {
    for (FrameList::Iterator it = FirstUserFrame(); !it.IsEnd(); ++it) {
        Frame* frame = *it;
        if (frame->mFlags & 1) {
            DrawFrameIfVisible(frame);
        }
    }
    DrawFrameIfVisible(gSystemMessageFrame);
}

extern "C" void DrawFrameIfVisible(Frame* frame) {
    if (frame) {
        Setup2DTexturedTinted();
        if (frame->mFlags & 0x80) {
            frame->mFlags &= 0x7F;
            return;
        }
        if (frame->IsVisible() && !(frame->mFlags & 0x40)) {
            frame->Draw();
        }
    }
}

bool Frame::IsVisible() const {
    return (mFlags >> 5) & 1 ? false : true;
}

extern "C" bool RegisterFrame(Frame* frame) {
    return sFrames.PushBack(frame);
}

extern "C" bool UnregisterFrame(Frame* frame) {
    return sFrames.Remove(frame);
}
