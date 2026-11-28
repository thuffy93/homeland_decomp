// The host game mode's connection test (server; RTTI
// "SModeStateConnectTest"): connects to the network, gets the local
// address, logs on to the master server and asks it for a matching server,
// then connects to that one and asks it to test this host (0x2014), and
// shows the outcome in a dialog; done (11) when it closes. Placeholder names.
// NONMATCHING: OnMatchingServer (80.6%) loads sInstance in another order;
// the weak SSocketMS::Unk10 emitted here (73.8%) wants a bool return (its
// declarations in SocketBase.h, CSocket.h, SSocketMS.h, NetMsg.inc,
// CMyPlayer_2.cpp and MIRingGameComment.cpp say u8).
#include "types.h"
#include "game/ModeState.h"
#include "game/SSocketMS.h"
#include "game/NetConnectTask.h"

extern "C" {
void fn_4_6A12C(); // the network layer's frame (placeholder)
void fn_8002D19C();
int fn_800214A8(int result); // result code -> error code
void* memset(void* p, int c, u32 n);
char* strcpy(char* dst, const char* src);
// Shows the test's outcome (placeholder signature).
void OpenFormDialog(u8 connected, u8 tested, const char* addr, void* ctx, void (*done)(void* ctx));
extern const char lbl_800E2D10[]; // the master server's host
extern const u16 lbl_804D9530;    // its port
}
extern SSocketMS lbl_4_bss_54548; // the master-server socket (SNetStartupTask.cpp)
extern mpsPlayerServerSystem* gClientsActive;
// mpsPlayerServerSystem::GetLocalAddressString, by its symbol (SSocketMS.h's
// partial class lacks it, and mpsServerSystem.h clashes with SSocketMS.h).
extern "C" void GetLocalAddressString__21mpsPlayerServerSystemFPc(mpsPlayerServerSystem* sys, char* out);

// The master server's matching-server reply.
struct MatchingReply {
    /* 0x0 */ int mResult;
    /* 0x4 */ u32 mIp;
    /* 0x8 */ u16 mPort;
};

class SModeStateConnectTest : public ModeState {
public:
    SModeStateConnectTest(Mode* owner);
    virtual void Enter();
    virtual void Exit();
    virtual void Update();
    virtual void Draw();
    virtual int GetStatus();

    static void OnConnected(void* ctx, bool ok);
    void ConnectMaster();
    static void OnMasterConnected(void* ctx, int result);
    static void OnMatchingServer(void* ctx, void* reply);
    void CloseMaster();
    void WaitClosed();
    void ConnectServer();
    static void OnServerConnected(void* ctx, int result);
    static void OnTested(void* ctx, int result);
    void ShowResult();
    static void OnDialogClosed(void* ctx);
    static void OnDisconnected(void* ctx, int code, u8 flag);

    static SModeStateConnectTest* sInstance;

    /* 0x0C */ int mStep; // 0 network, 1-3 master, 4/5 close it, 6-8 server, 9 result, 10 dialog, 11 done, 12 failed
    /* 0x10 */ NetConnectTask mConnect;
    /* 0xD0 */ SSocketMS* mSocket;
    /* 0xD4 */ MatchingReply mServer; // the matching server
    /* 0xE0 */ s8 mConnected; // to it
    /* 0xE1 */ s8 mTested;    // it reached this host
    /* 0xE2 */ char mAddr[0x100]; // the local address
};

SModeStateConnectTest* SModeStateConnectTest::sInstance;

SModeStateConnectTest::SModeStateConnectTest(Mode* owner) : ModeState(0xB, owner) {
    sInstance = this;
    mSocket = &lbl_4_bss_54548;
}

void SModeStateConnectTest::Enter() {
    mStep = 0;
    mConnect.Start(this, OnConnected, 1, 1);
    mConnected = 0;
    mTested = 0;
    memset(mAddr, 0, sizeof(mAddr));
    strcpy(mAddr, "0.0.0.0");
}

void SModeStateConnectTest::Exit() {}

void SModeStateConnectTest::Update() {
    fn_4_6A12C();
    switch (mStep) {
    case 0:
        mConnect.Update();
        break;
    case 1:
        ConnectMaster();
        break;
    case 2:
    case 3:
        break;
    case 4:
        CloseMaster();
        break;
    case 5:
        WaitClosed();
        break;
    case 6:
        ConnectServer();
        break;
    case 7:
    case 8:
        break;
    case 9:
        ShowResult();
        break;
    case 10:
        break;
    }
}

void SModeStateConnectTest::Draw() {}

int SModeStateConnectTest::GetStatus() {
    switch (mStep) {
    case 0xB:
        return 1;
    }
    return 0;
}

void SModeStateConnectTest::OnConnected(void* ctx, bool ok) {
    if (ok) {
        sInstance->mStep = 1;
        memset(sInstance->mAddr, 0, sizeof(sInstance->mAddr));
        GetLocalAddressString__21mpsPlayerServerSystemFPc(gClientsActive, sInstance->mAddr);
        return;
    }
    sInstance->mStep = 9;
}

void SModeStateConnectTest::ConnectMaster() {
    u16 port = lbl_804D9530;
    mSocket->Connect((int)this, (int)OnMasterConnected, lbl_800E2D10, port);
    mStep = 2;
}

void SModeStateConnectTest::OnMasterConnected(void* ctx, int result) {
    if (result == 0) {
        sInstance->mSocket->SetDisconnectCallback(sInstance, (void*)OnDisconnected);
        sInstance->mSocket->GetMatchingServer(sInstance, OnMatchingServer);
        sInstance->mStep = 3;
        return;
    }
    sInstance->mStep = 9;
}

void SModeStateConnectTest::OnMatchingServer(void* ctx, void* reply) {
    MatchingReply* r = (MatchingReply*)reply;
    int result = r->mResult;
    if (result == 0) {
        u32 ip = r->mIp;
        u16 port = r->mPort;
        MatchingReply& s = sInstance->mServer;
        s.mResult = result;
        s.mIp = ip;
        s.mPort = port;
        sInstance->mStep = 4;
        return;
    }
    sInstance->mSocket->OnError(fn_800214A8(result));
}

void SModeStateConnectTest::CloseMaster() {
    mSocket->OnError(0);
    mStep = 5;
}

void SModeStateConnectTest::WaitClosed() {
    if (!mSocket->Unk10()) {
        mStep = 6;
    }
}

void SModeStateConnectTest::ConnectServer() {
    mSocket->ConnectTo((int)this, (int)OnServerConnected, mServer.mIp, mServer.mPort);
    mStep = 7;
}

void SModeStateConnectTest::OnServerConnected(void* ctx, int result) {
    if (result == 0) {
        sInstance->mConnected = 1;
        sInstance->mSocket->SetDisconnectCallback(sInstance, (void*)OnDisconnected);
        sInstance->mSocket->Request2014(sInstance, OnTested);
        sInstance->mStep = 8;
        return;
    }
    sInstance->mStep = 9;
}

void SModeStateConnectTest::OnTested(void* ctx, int result) {
    sInstance->mSocket->OnError(fn_800214A8(result));
    if (result == 0) {
        sInstance->mTested = 1;
        sInstance->mStep = 9;
        return;
    }
    sInstance->mStep = 0xC;
}

void SModeStateConnectTest::ShowResult() {
    fn_8002D19C();
    OpenFormDialog(mConnected != 0, mTested != 0, mAddr, this, OnDialogClosed);
    mStep = 0xA;
}

void SModeStateConnectTest::OnDialogClosed(void* ctx) {
    sInstance->mStep = 0xB;
}

void SModeStateConnectTest::OnDisconnected(void* ctx, int code, u8 flag) {
    if (flag) {
        sInstance->mStep = 0xC;
        return;
    }
    sInstance->mStep = 9;
}
