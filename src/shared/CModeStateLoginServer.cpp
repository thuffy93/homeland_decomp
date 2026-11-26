// CModeStateLoginServer (client and alone): loads the static disc pack, connects to
// the server (trying the other address once if the first fails), logs in,
// loads the first field and tells the host; then waits for its zone data.
// GetStatus: 1 done, 2 failed. Placeholder names.
// NONMATCHING: draft.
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
void fn_3_74918();
void fn_3_5CC1C(int mode);  // clears the zone (unk_05CA5C.cpp)
void fn_8002D210(int a);
void fn_8002D1BC(int n);    // the progress (main.dol)
void fn_80030964(int a);
int fn_80005F9C();          // the player's name (main.dol)
extern u8 lbl_3_bss_54BE0[]; // the socket, a CSocketPS (NetMsg.cpp)
extern u8 lbl_3_bss_497F4;   // the field is loaded
extern u8 lbl_804D6E02;      // who may bind (main.dol)
extern u16 lbl_804D9532;     // the server's port
}
#ifdef MODULE_ALONE
extern "C" {
void fn_2_74118(); // SerLoaderLinear's, unnamed in alone
void fn_2_74128(int map);
void fn_2_741A0();
void fn_2_A0ED4();
extern u8 lbl_8017CCD0[]; // the alone login settings (main.dol)
}
#define SetFieldLoaded fn_2_74118
#define StartFieldLoad fn_2_74128
#define UpdateFieldLoad fn_2_741A0
#else
void SetFieldLoaded();
void StartFieldLoad(int map);
void UpdateFieldLoad();
#endif

// A link's state (main.dol; as in unk_05CA5C.cpp).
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
        fn_3_5CC1C(1);
    }
}

void CModeStateLoginServer::Update() {
    fn_3_74918();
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
    }
#ifdef MODULE_ALONE
    fn_2_A0ED4();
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
    fn_8002D210(2);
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
        CSocketPS* s = Socket();
        s->SetDisconnectCallback(sCurrent, (void*)OnLoginDisconnect);
        u8 bind = lbl_804D6E02;
        lbl_3_bss_54BE0[0] = 0;
#ifdef MODULE_ALONE
        s->Send105(sCurrent, OnLoggedIn, fn_80005F9C(), lbl_8017CCD0, fn_80005F9C(), bind);
#else
        int name = fn_80005F9C();
        LinkState* l = &lbl_8017C660;
        s->Send105(sCurrent, OnLoggedIn, name, l, l->m10, bind);
#endif
        fn_8002D1BC(10);
        sCurrent->mState = 4;
    } else if (error >= -0x113 && error <= 0x3ED && sCurrent->mTryAlt) {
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
        fn_8002D1BC(10);
        sCurrent->mState = 5;
    } else {
        s->OnError(r->mError);
    }
}

void CModeStateLoginServer::LoadField() {
    if (lbl_3_bss_497F4) {
        fn_8002D1BC(10);
        if (NetMsgBegin(0x109)) {
            NetMsgEnd();
        }
        fn_80030964(0);
        mState = 6;
    } else {
        UpdateFieldLoad();
    }
}

// The host's zone data end (CZone.cpp; the state's id is 4).
extern "C" void fn_3_60F74(CModeStateLoginServer* state) {
    if (state->mState != 9) {
        *(int*)(lbl_3_bss_54BE0 + 0x128) = 2;
        fn_8002D1BC(10);
        state->mState = 7;
    }
}
