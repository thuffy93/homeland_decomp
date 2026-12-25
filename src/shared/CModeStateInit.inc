// First state of CModeGameInit: waits for the network layer to come up.
// Shared by alone and client; each src/<module>/CModeStateInit.cpp includes
// this file.
#include "game/ModeState.h"
#include "game/NetConnectTask.h"

extern "C" {
#if defined(MODULE_ALONE)
void AloneNetUpdate(void); // CNetStartupTask.cpp
#define NetStartupUpdate AloneNetUpdate
#elif defined(MODULE_CLIENT)
void ClientNetUpdate(void); // CNetStartupTask.cpp
#define NetStartupUpdate ClientNetUpdate
#endif
}

class CModeStateInit : public ModeState {
public:
    CModeStateInit(Mode* owner);
    virtual void Update();
    virtual void Enter();
    virtual void Exit();
    virtual void Draw();
    virtual int GetStatus();

    static void OnResult(void* ctx, bool ok);
    void Unk();

    static CModeStateInit* sInstance;

    /* 0x0C */ int mResult; // 0: pending, 1: ok, 2: failed
    /* 0x10 */ NetConnectTask mConnect;
};

CModeStateInit* CModeStateInit::sInstance;

CModeStateInit::CModeStateInit(Mode* owner) : ModeState(0, owner) {
    sInstance = this;
}

void CModeStateInit::Enter() {
    mResult = 0;
    mConnect.Start(this, OnResult, 0, 0);
    Unk();
}

void CModeStateInit::Exit() {}

void CModeStateInit::Update() {
    NetStartupUpdate();
    switch (mResult) {
    case 0:
        mConnect.Update();
        break;
    }
}

void CModeStateInit::Draw() {}

int CModeStateInit::GetStatus() {
    switch (mResult) {
    case 1:
        return 1;
    case 2:
        return 2;
    }
    return 0;
}

void CModeStateInit::OnResult(void* ctx, bool ok) {
    if (ok) {
        sInstance->mResult = 1;
    } else {
        sInstance->mResult = 2;
    }
}

void CModeStateInit::Unk() {}
