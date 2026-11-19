// Joining a world through the master server (client): runs the MsConnect
// join sequence and records whether it succeeded. Names are placeholders.
#include "game/MsConnect.h"
#include "game/SocketBase.h"

class WorldJoin : public MsConnect {
public:
    WorldJoin(SocketBase* socket, ISocketMS* ms);
    void Start(s32 world, u16 token);
    void Update();
    static void OnJoined(WorldJoin* self, int result);
    void Succeed();
    void Fail();

    /* 0x90 */ SocketBase* mSocket;
    /* 0x94 */ int mJoinState; // 1 joining, 2 joined, 3 failed
};

WorldJoin::WorldJoin(SocketBase* socket, ISocketMS* ms) {
    Init(socket, ms);
    mSocket = socket;
    mJoinState = 0;
}

void WorldJoin::Start(s32 world, u16 token) {
    mJoinState = 1;
    StartJoin(this, (void (*)(void*, int))OnJoined, world, token);
    mKeepWaitFrame = 1;
}

void WorldJoin::Update() {
    switch (mJoinState) {
    case 1:
        MsConnect::Update();
        break;
    }
}

void WorldJoin::OnJoined(WorldJoin* self, int result) {
    if (result == 0) {
        self->Succeed();
        self->mJoinState = 2;
    } else {
        self->Fail();
    }
}

void WorldJoin::Succeed() {
    mSocket->CloseWaitFrame();
    mSocket->ClearDisconnectCallback();
    mSocket->OnError(0);
    mJoinState = 2;
}

void WorldJoin::Fail() {
    mSocket->CloseWaitFrame();
    mJoinState = 3;
}
