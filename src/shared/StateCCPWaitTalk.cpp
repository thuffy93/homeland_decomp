// The local player is typing something to say (alone and client): a text
// window shows the line being typed (main.dol's text entry); when it is
// confirmed, "<name>: [<text>" goes to the host (message 0x123). Until then
// the host is told every 120 frames that the player is still typing (0x144).
// NONMATCHING: Enter (93.5%: the callback addresses are built in different
// registers) and OnDone (99.3%: register choice for the message fields).
#include "game/StateCCP.h"
#include "game/main/Frame.h"

// A message being shown (main.dol). Placeholder.
struct TalkMessage {
    /* 0x000 */ u8 unk0[0x204];
    /* 0x204 */ int mId; // -1: none
    /* 0x208 */ u8 unk208[0x14];
};

// What the player saves of this state (CControllablePlayer+0x4C4).
struct WaitTalkSave {
    /* 0x0 */ u16 mA;
    /* 0x2 */ u16 mB;
    /* 0x4 */ int mC;
    /* 0x8 */ TalkMessage mMessage;
};

extern "C" {
void fn_8001BCF4(int kind, int port, void (*onChange)(), void (*onDone)(int result), int a, int b,
                 int c, int d); // start text entry (main.dol)
void fn_8001BFB8();             // end text entry (main.dol)
const char* fn_8001C28C();      // the text entered so far (main.dol)
void fn_8001BFF0(TalkMessage* msg);
void fn_8001C018(TalkMessage* msg);
void fn_8001BF20(TalkMessage* msg);
char* strcpy(char* dst, const char* src);
char* strcat(char* dst, const char* src);
unsigned long strlen(const char* s);
}

class StateCCPWaitTalk : public ActionStateCCP {
public:
    virtual void Update(CControllablePlayer* owner);
    virtual void Enter(CControllablePlayer* owner);
    virtual void Exit(CControllablePlayer* owner);
    virtual int GetId();
    void Save(WaitTalkSave* out);
    void Load(WaitTalkSave* in);

    /* 0x4 */ s8 mNoEntry; // placeholder
};

static CControllablePlayer* sOwner;
static u16 sA;
static u16 sB;
static FrameText* sFrame;
static int sC;
static s16 sTimer;

extern const u8 kFrameClose;
const u8 kFrameClose = 0x40;

static void OnChange();
static void OnDone(int result);

void StateCCPWaitTalk::Enter(CControllablePlayer* owner) {
    sOwner = owner;
    sFrame = new FrameText(0x44, 0x64, 0x15, 2);
    if (!mNoEntry) {
        fn_8001BCF4(0x2A, owner->mPad.mPort, OnChange, OnDone, 0, 0, -1, 3);
    }
    sTimer = 0;
}

void StateCCPWaitTalk::Update(CControllablePlayer* owner) {
    if (sTimer <= 0) {
        u16 id = owner->mId;
        if (NetMsgBegin(0x144)) {
            NetMsgWriteU16(id);
            NetMsgEnd();
        }
        sTimer = 120;
    }
    sTimer--;
}

void StateCCPWaitTalk::Exit(CControllablePlayer* owner) {
    fn_8001BFB8();
    if (sFrame) {
        sFrame->mFlags |= kFrameClose;
    }
}

static void OnChange() {
    sFrame->SetWrappedText(fn_8001C28C(), 0x2B);
}

static void OnDone(int result) {
    if (result != 3) {
        char line[128];
        strcpy(line, sOwner->GetName());
        strcat(line, "\x81\x46\x81\x75");
        strcat(line, fn_8001C28C());
        if (strlen(line) >= 0x73) {
            while (true) {
            }
        }
        s32 size = strlen(line) + 1;
        u16 id = sOwner->mId;
        u16 b = sB;
        s16 c = sC;
        u16 a = sA;
        if (NetMsgBegin(0x123)) {
            NetMsgWriteU16(id);
            NetMsgWriteS16(c);
            NetMsgWriteU16(a);
            NetMsgWriteU16(b);
            NetMsgWriteS32(size);
            NetMsgWriteData(line, size);
            NetMsgEnd();
        }
    }
    sOwner->ReturnToNormal();
}

void StateCCPWaitTalk::Save(WaitTalkSave* out) {
    out->mA = sA;
    out->mC = sC;
    out->mB = sB;
    fn_8001BFF0(&out->mMessage);
    fn_8001C018(&out->mMessage);
}

void StateCCPWaitTalk::Load(WaitTalkSave* in) {
    sA = in->mA;
    sC = in->mC;
    sB = in->mB;
    if (in->mMessage.mId != -1) {
        fn_8001BF20(&in->mMessage);
    }
}

int StateCCPWaitTalk::GetId() {
    return 0xB;
}
