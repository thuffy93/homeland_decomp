// CModeStateLoginServer (client and alone): loads the static disc pack, connects to
// the server (trying the other address once if the first fails), logs in,
// loads the first field and tells the host; then waits for its zone data.
// GetStatus: 1 done, 2 failed. Placeholder names.
#ifdef MODULE_ALONE
#define lbl_3_bss_497F4 lbl_2_bss_44F24 // link-all: the alone name (tools/linkall/map_nowhere.py)
#endif
#include "types.h"
#ifdef MODULE_ALONE
#include "alone/CModeStateLoginServer.h"
#endif
#include "game/ModeState.h"
#include "game/TaskManager.h"
#include "game/CSocket.h"
#include "game/PackDiscLoader.h"
#include "game/NetMsg.h"
#include "game/common.h"

extern "C" {
void ClientNetUpdate();
void ClearPlayZone(int mode);  // clears the zone (GameModeSystems.cpp)
void SetLoadingScreenStyle(int a);
void AddLoadingProgress(int n);    // the progress (main.dol)
void SetLayerBlack(int a);
int GetOwnAccountId();          // the own account ID (main.dol)
extern u8 lbl_3_bss_54BE0[]; // the socket, a CSocketPS (NetMsg.cpp)
extern u8 lbl_3_bss_497F4;   // the field is loaded
extern u8 lbl_804D6E02;      // who may bind (main.dol)
extern u16 lbl_804D9532;     // the server's port
}
#ifdef MODULE_ALONE
extern "C" {
void HostNetUpdate();
extern u8 lbl_8017CCD0[]; // the alone login settings (main.dol)
}
#endif
void SetFieldLoaded();
void StartFieldLoad(int map);
void UpdateFieldLoad();

// A link's state (main.dol; as in GameModeSystems.cpp).
struct LinkState {
    /* 0x00 */ s8 mActive;
    /* 0x01 */ u8 unk1[0xF];
    /* 0x10 */ int m10;
    /* 0x14 */ u8 unk14[0x10];
    /* 0x24 */ u32 mServer;
    /* 0x28 */ u32 mServerAlt;
};
extern LinkState lbl_8017C660;

// The static disc pack loader (CStaticDiscLoader.cpp).
class CStaticDiscLoader : public PackDiscLoader {
public:
    CStaticDiscLoader();
    virtual ~CStaticDiscLoader() {}
    virtual void OnFinished();
};

// The login reply.
struct LoginReply {
    u8 unk0[4];
    int mError;
    u8 unk8[4];
    int mMap;
};

class CModeStateLoginServer : public ModeState {
public:
    CModeStateLoginServer(Mode* owner);
    virtual void Update();
    virtual void Enter();
    virtual void Exit();
    virtual void Draw();
    virtual int GetStatus();
    void StartLoad();
    void Load();
    void Connect();
    void LoadField();

    /* 0x0C */ int mState; // 0 start, 1 loading, 2 connecting, 3 waiting, 4 logging in, 5 field, 6 told, 7 done, 8 failed, 9 lost
    /* 0x10 */ CStaticDiscLoader mLoader;
    /* 0x1C */ u32 mServer;
    /* 0x20 */ u8 unk20[4];
    /* 0x24 */ u8 mTryAlt;
};

static CModeStateLoginServer* sCurrent;

static inline CSocketPS* Socket() {
    return (CSocketPS*)lbl_3_bss_54BE0;
}

static void OnLoginDisconnect(void* ctx, int a, u8 lost);
static void OnLoginConnected(void* ctx, int error);
static void OnLoggedIn(void* ctx, void* reply);

CModeStateLoginServer::CModeStateLoginServer(Mode* owner) : ModeState(4, owner) {
#ifdef MODULE_ALONE
    mServer = 0;
#else
    LinkState* l = &lbl_8017C660;
    mServer = l->mServer;
    if (mServer != l->mServerAlt) {
        mTryAlt = 1;
    } else {
        mTryAlt = 0;
    }
#endif
}

void CModeStateLoginServer::Enter() {
#ifdef MODULE_ALONE
    gTaskDrawManager.SetState(0x15, 1);
#else
    gTaskDrawManager.SetState(0x11, 1);
#endif
    gTaskProcessManager.SetState(0x10, 1);
    sCurrent = this;
    SetFieldLoaded();
    CSocketPS* s = Socket();
    if (s->IsConnected()) {
        s->SetDisconnectCallback(this, (void*)OnLoginDisconnect);
    }
    mState = 0;
}

void CModeStateLoginServer::Exit() {
    Socket()->Unk38();
    if (mState == 8) {
        ClearPlayZone(1);
    }
}

void CModeStateLoginServer::Update() {
    ClientNetUpdate();
    switch (mState) {
    case 0:
        StartLoad();
    case 1:
        Load();
        break;
    case 2:
        Connect();
        break;
    case 5:
        LoadField();
        break;
    case 6:
        break;
    }
#ifdef MODULE_ALONE
    HostNetUpdate();
#endif
}

void CModeStateLoginServer::Draw() {}

int CModeStateLoginServer::GetStatus() {
    switch (mState) {
    case 7:
        return 1;
    case 8:
        return 2;
    }
    return 0;
}

void CModeStateLoginServer::StartLoad() {
    mLoader.Start();
    mState = 1;
}

void CModeStateLoginServer::Load() {
    if (mLoader.IsDone()) {
        mState = 2;
    } else {
        mLoader.Update();
    }
}

void CModeStateLoginServer::Connect() {
    SetLoadingScreenStyle(2);
    CSocketPS* s = Socket();
    if (s->IsConnected()) {
        OnLoginConnected(this, 0);
        return;
    }
    if (mTryAlt) {
        s->ConnectToAlt((int)this, (int)OnLoginConnected, mServer, lbl_804D9532);
    } else {
        s->ConnectTo((int)this, (int)OnLoginConnected, mServer, lbl_804D9532);
    }
    mState = 3;
}

static void OnLoginConnected(void* ctx, int error) {
    if (error == 0) {
        Socket()->SetDisconnectCallback(sCurrent, (void*)OnLoginDisconnect);
        lbl_3_bss_54BE0[0] = 0;
        u8 bind = lbl_804D6E02;
#ifdef MODULE_ALONE
        Socket()->Send105(sCurrent, OnLoggedIn, GetOwnAccountId(), lbl_8017CCD0, GetOwnAccountId(), bind);
#else
        Socket()->Send105(sCurrent, OnLoggedIn, GetOwnAccountId(), &lbl_8017C660, lbl_8017C660.m10, bind);
#endif
        AddLoadingProgress(10);
        sCurrent->mState = 4;
    } else if (error != 0 && error >= -0x113 && error <= 0x3ED && sCurrent->mTryAlt) {
        sCurrent->mServer = lbl_8017C660.mServerAlt;
        sCurrent->mTryAlt = 0;
        sCurrent->mState = 2;
    } else {
        sCurrent->mState = 8;
    }
}

static void OnLoginDisconnect(void* ctx, int a, u8 lost) {
    if (lost) {
        sCurrent->mState = 9;
    } else {
        sCurrent->mState = 8;
    }
}

static void OnLoggedIn(void* ctx, void* reply) {
    CSocketPS* s = Socket();
    s->CloseWaitFrame();
    LoginReply* r = (LoginReply*)reply;
    if (r->mError == 0) {
        StartFieldLoad(r->mMap);
        AddLoadingProgress(10);
        sCurrent->mState = 5;
    } else {
        s->OnError(r->mError);
    }
}

void CModeStateLoginServer::LoadField() {
    if (lbl_3_bss_497F4) {
        AddLoadingProgress(10);
        if (NetMsgBegin(0x109)) {
            NetMsgEnd();
        }
        SetLayerBlack(0);
        mState = 6;
    } else {
        UpdateFieldLoad();
    }
}

// The host's zone data end (CZone.cpp; the state's id is 4).
extern "C" void LoginOnZoneDataEnd(CModeStateLoginServer* state) {
    if (state->mState != 9) {
        *(int*)(lbl_3_bss_54BE0 + 0x128) = 2;
        AddLoadingProgress(10);
        state->mState = 7;
    }
}
