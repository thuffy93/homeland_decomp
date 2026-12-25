// CModeStateInputServerIP (client): the server's IP address typed in
// (IpAddressEntry.cpp's entry); a changed address is stored (and in the link
// settings), the game ID regenerated and saved. Cancelling asks whether
// to go back. GetStatus: 1 done, 2 back. Placeholder names.
#include "types.h"
#include "game/ModeState.h"
#include "game/RelMenu.h"
#include "game/common.h"

extern "C" {
void EndLoadingScreen();
void StoreSystemSave(void (*done)(int result)); // saves (main.dol)
MenuStack* MenuStackForPlayer(int player);
extern const char* gMsgEnterServerIp; // the title
extern const char* gMsgAskStopConnecting; // the question
}

// The IP entry (IpAddressEntry.cpp).
struct IpInput {
    u8 unk0[0x20];
};
extern "C" {
IpInput* ConstructIpInput(IpInput* in);
void StartIpInput(IpInput* in, const char* title, u32 address, void* user, void (*callback)(void* user, int ok, u32 address));
void UpdateIpInput(IpInput* in);
}

// The network game ID (main.dol, random_id.cpp's class): a random ID and the
// server address typed in.
class GameId {
public:
    void Generate();

    /* 0x0 */ u32 mId;
    /* 0x4 */ u32 mServer;
};
extern GameId gDirectIpLogin;

// A link's state (main.dol; as in GameModeSystems.cpp).
struct LinkState {
    /* 0x00 */ s8 mActive;
    /* 0x01 */ u8 unk1[0x23];
    /* 0x24 */ u32 mServer;
};
extern LinkState gJoinedWorld;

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
static const char* sQuestion[1] = {gMsgAskStopConnecting};
static MenuPoint sPos(0xC8, 0xC8);

CModeStateInputServerIP::CModeStateInputServerIP(Mode* owner) : ModeState(3, owner) {
    ConstructIpInput(&mInput);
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
        UpdateIpInput(&mInput);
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
    EndLoadingScreen();
    StartIpInput(&mInput, gMsgEnterServerIp, gDirectIpLogin.mServer, this, OnAddress);
    mState = 1;
}

static void OnAddress(void* user, int ok, u32 address) {
    if ((u8)ok) {
        u8 changed = 0;
        GameId* id = &gDirectIpLogin;
        if (address != id->mServer) {
            id->mServer = address;
            changed = 1;
        }
        LinkState* l = &gJoinedWorld;
        if (l->mActive && address != l->mServer) {
            l->mServer = address;
            changed = 1;
        }
        if (changed) {
            id->Generate();
            StoreSystemSave(OnAddressSaved);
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
