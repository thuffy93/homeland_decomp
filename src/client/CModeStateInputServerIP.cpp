// CModeStateInputServerIP (client): the server's IP address typed in
// (unk_0896BC.cpp's entry); a changed address is stored (and in the link
// settings), the game ID regenerated and saved. Cancelling asks whether
// to go back. GetStatus: 1 done, 2 back. Placeholder names.
// NONMATCHING: OnAddress (99.2%): the original has `changed` in r6 and the link state's
// address in r4, ours r4 and r3. Not it: the globals used directly, references, other
// types or places for `changed`, inline setters (by result, pointer or reference), tricks.py.
#include "types.h"
#include "game/ModeState.h"
#include "game/RelMenu.h"
#include "game/common.h"

extern "C" {
void fn_8002D19C();
void fn_80006350(void (*done)(int result)); // saves (main.dol)
MenuStack* MenuStackForPlayer(int player);
extern const char* lbl_804D9670; // the title
extern const char* lbl_804D9674; // the question
}

// The IP entry (unk_0896BC.cpp).
struct IpInput {
    u8 unk0[0x20];
};
extern "C" {
IpInput* fn_3_896BC(IpInput* in);
void fn_3_89744(IpInput* in, const char* title, u32 address, void* user, void (*callback)(void* user, int ok, u32 address));
void fn_3_897C8(IpInput* in);
}

// The network settings (main.dol). Placeholder names.
struct NetSettings {
    u8 unk0[4];
    u32 mServer;
};
extern NetSettings lbl_804D6DD0;

// A link's state (main.dol; as in unk_05CA5C.cpp).
struct LinkState {
    /* 0x00 */ s8 mActive;
    /* 0x01 */ u8 unk1[0x23];
    /* 0x24 */ u32 mServer;
};
extern LinkState lbl_8017C660;

namespace GameId {
void Generate();
}

class CModeStateInputServerIP : public ModeState {
public:
    CModeStateInputServerIP(Mode* owner);
    virtual void Update();
    virtual void Enter();
    virtual void Exit();
    virtual void Draw();
    virtual int GetStatus();
    void Start();
    void AskBack();

    /* 0x0C */ int mState; // 0 start, 1 typing, 2 saving, 3 cancelled, 4 asking, 5 done, 6 back
    /* 0x10 */ IpInput mInput;
};

static CModeStateInputServerIP* sCurrent;
static const char* sQuestion[1] = {lbl_804D9674};
static MenuPoint sPos(0xC8, 0xC8);

CModeStateInputServerIP::CModeStateInputServerIP(Mode* owner) : ModeState(3, owner) {
    fn_3_896BC(&mInput);
}

void CModeStateInputServerIP::Enter() {
    sCurrent = this;
    mState = 0;
}

void CModeStateInputServerIP::Exit() {}

void CModeStateInputServerIP::Update() {
    switch (mState) {
    case 0:
        Start();
        break;
    case 1:
        fn_3_897C8(&mInput);
        break;
    case 3:
        AskBack();
        break;
    }
}

void CModeStateInputServerIP::Draw() {}

int CModeStateInputServerIP::GetStatus() {
    switch (mState) {
    case 5:
        return 1;
    case 6:
        return 2;
    }
    return 0;
}

static void OnAddress(void* user, int ok, u32 address);
static void OnAddressSaved(int result);
static int OnBack(void* user, int choice);

void CModeStateInputServerIP::Start() {
    fn_8002D19C();
    fn_3_89744(&mInput, lbl_804D9670, lbl_804D6DD0.mServer, this, OnAddress);
    mState = 1;
}

static void OnAddress(void* user, int ok, u32 address) {
    if ((u8)ok) {
        u8 changed = 0;
        NetSettings* s = &lbl_804D6DD0;
        if (address != s->mServer) {
            s->mServer = address;
            changed = 1;
        }
        LinkState* l = &lbl_8017C660;
        if (l->mActive && address != l->mServer) {
            l->mServer = address;
            changed = 1;
        }
        if (changed) {
            GameId::Generate();
            fn_80006350(OnAddressSaved);
            sCurrent->mState = 2;
        } else {
            sCurrent->mState = 5;
        }
    } else {
        sCurrent->mState = 3;
    }
}

static void OnAddressSaved(int result) {
    if (result == 0) {
        sCurrent->mState = 5;
    } else {
        sCurrent->mState = 6;
    }
}

void CModeStateInputServerIP::AskBack() {
    MenuStack* stack = MenuStackForPlayer(0);
    new MenuYesNo(sPos, this, stack, OnBack, 1, sQuestion, 1, 0);
    mState = 4;
}

static int OnBack(void* user, int choice) {
    if (choice == 1) {
        sCurrent->mState = 6;
    } else {
        sCurrent->mState = 0;
    }
    return 1;
}
