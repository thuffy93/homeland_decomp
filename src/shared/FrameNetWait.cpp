// A network message window (alone and client): "please wait" while an
// operation is pending or, given a close callback, an error that the cancel
// button dismisses (it takes a controller port for that while shown).
#include "game/RelFrame.h"
#include "game/main/Pad.h"

extern "C" {
void fn_80022D50(PlayerPad* pad); // acquire a pad (main.dol)
void fn_80022D90(PlayerPad* pad); // release a pad (main.dol)
void fn_80021F5C(PlayerPad* pad); // (main.dol)
extern s8 lbl_804D70B0;           // frames hidden (main.dol), placeholder
}

typedef void (*FrameCallback)(void* owner);

class FrameNetWait : public FrameText {
public:
    FrameNetWait(int code);
    FrameNetWait(void* owner, FrameCallback onClose, int code);
    void Reset();
    virtual ~FrameNetWait();
    virtual void Update();
    virtual void Draw();

    /* 0x120 */ void* mOwner;
    /* 0x124 */ FrameCallback mOnClose;
    /* 0x128 */ s8 mPadHeld;
    /* 0x129 */ s8 mCanClose;
    /* 0x12A */ s16 mTimer;
};

extern const u8 kFrameNetWaitShown;
const u8 kFrameNetWaitShown = 0x01;
extern const u8 kFrameNetWaitDone;
const u8 kFrameNetWaitDone = 0x40;

static PlayerPad sPad = {0, {0, 0, 0, 0, 0, 0, 5}};

FrameNetWait::FrameNetWait(int code) : FrameText((const char*)code) {
    Reset();
}

FrameNetWait::FrameNetWait(void* owner, FrameCallback onClose, int code) : FrameText((const char*)code) {
    Reset();
    mOwner = owner;
    mOnClose = onClose;
}

void FrameNetWait::Reset() {
    mOwner = 0;
    mOnClose = 0;
    mPadHeld = 0;
    mCanClose = 1;
    mTimer = 0;
    mFlags |= kFrameNetWaitShown;
}

FrameNetWait::~FrameNetWait() {
    if (mPadHeld) {
        fn_80022D90(&sPad);
    }
}

void FrameNetWait::Update() {
    FrameText::Update();
    mTimer++;
    if (mOnClose) {
        if (!mPadHeld) {
            fn_80022D50(&sPad);
            fn_80021F5C(&sPad);
            mPadHeld = 1;
        }
        if (mCanClose && PadCancelHeld(&sPad)) {
            mOnClose(mOwner);
            mFlags |= kFrameNetWaitDone;
        }
    }
}

void FrameNetWait::Draw() {
    if (!lbl_804D70B0 && IsVisible()) {
        FrameText::Draw();
    }
}
