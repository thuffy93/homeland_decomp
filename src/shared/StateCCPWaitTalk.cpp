// The local player is typing something to say (alone and client): a text
// window shows the line being typed (main.dol's text entry); when it is
// confirmed, "<name>: [<text>" goes to the host (message 0x123). Until then
// the host is told every 120 frames that the player is still typing (0x144).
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
    /* 0x0 */ u16 mItem;
    /* 0x2 */ u16 mTo;
    /* 0x4 */ int mKind;
    /* 0x8 */ TalkMessage mMessage;
};

extern "C" {
void OpenKtieEditor(int kind, int port, void (*onChange)(), void (*onDone)(int result), int a, int b,
                 int c, int d); // start text entry (main.dol)
void CloseKtieEditor();             // end text entry (main.dol)
const char* GetKtieText();      // the text entered so far (main.dol)
void ClearSuspendedKtieEntry(TalkMessage* msg);
void SuspendKtieEditor(TalkMessage* msg);
void ResumeKtieEditor(TalkMessage* msg);
char* strcpy(char* dst, const char* src);
char* strcat(char* dst, const char* src);
unsigned long strlen(const char* s);
}

static CControllablePlayer* sOwner;
u16 StateCCPWaitTalk::sA;
u16 StateCCPWaitTalk::sB;
FrameText* StateCCPWaitTalk::sFrame;
int StateCCPWaitTalk::sC;
static s16 sTimer;

extern const u8 kFrameClose;
const u8 kFrameClose = 0x40;

static void OnChange();
static void OnDone(int result);

// The pad port, read through a by-value getter (as the original).
static inline const u8 PortOf(u8 port) {
    return port;
}

void StateCCPWaitTalk::Enter(CControllablePlayer* owner) {
    sOwner = owner;
    sFrame = new FrameText(0x44, 0x64, 0x15, 2);
    if (!mNoEntry) {
        OpenKtieEditor(0x2A, PortOf(owner->mPad.mPort), OnChange, OnDone, 0, 0, -1, 3);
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
    CloseKtieEditor();
    if (sFrame) {
        sFrame->mFlags |= kFrameClose;
    }
}

static void OnChange() {
    StateCCPWaitTalk::sFrame->SetWrappedText(GetKtieText(), 0x2B);
}

static void OnDone(int result) {
    if (result != 3) {
        char line[128];
        strcpy(line, sOwner->GetName());
        strcat(line, "\x81\x46\x81\x75");
        strcat(line, GetKtieText());
        if (strlen(line) >= 0x73) {
            while (true) {
            }
        }
        s16 c;
        u16 a;
        u16 b;
        s32 size;
        u16 id;
        size = strlen(line) + 1;
        id = sOwner->mId;
        b = StateCCPWaitTalk::sB;
        c = StateCCPWaitTalk::sC;
        a = StateCCPWaitTalk::sA;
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
    out->mItem = sA;
    out->mKind = sC;
    out->mTo = sB;
    ClearSuspendedKtieEntry(&out->mMessage);
    SuspendKtieEditor(&out->mMessage);
}

void StateCCPWaitTalk::Load(WaitTalkSave* in) {
    sA = in->mItem;
    sC = in->mKind;
    sB = in->mTo;
    if (in->mMessage.mId != -1) {
        ResumeKtieEditor(&in->mMessage);
    }
}

int StateCCPWaitTalk::GetId() {
    return 0xB;
}
