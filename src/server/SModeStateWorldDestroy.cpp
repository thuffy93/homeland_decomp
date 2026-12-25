// The host game mode's world-destroy state (server; RTTI
// "SModeStateWorldDestroy"): withdraws the world from the master server
// (unless offline), then deletes the saved world; reports done (4) or failed
// (5). Placeholder names.
#include "types.h"
#include "game/ModeState.h"
#include "game/SSocketMS.h"
#include "game/WorldWithdrawer.h"

extern "C" {
void HostNetUpdate(); // the network layer's frame (placeholder)
void AddLoadingProgress(int a);
void StoreSystemSave(void (*done)(int result), MsWorldRecord* world); // deletes a saved world (placeholder)
extern u8 gDirectIp;           // connecting by a typed-in IP, without the master server
extern MsWorldRecord gHostedWorld; // the world's record
}
extern SSocketMS gSSocketMS; // the master-server socket (SNetStartupTask.cpp)


class SModeStateWorldDestroy : public ModeState {
public:
    SModeStateWorldDestroy(Mode* owner);
    virtual void Enter();
    virtual void Exit();
    virtual void Update();
    virtual void Draw();
    virtual int GetStatus();

    static void OnWithdrawn(void* ctx, int result);
    static void OnDeleted(int result);

    static SModeStateWorldDestroy* sInstance;

    /* 0x0C */ int mStep; // 0 withdraw, 1 withdrawing, 2 delete, 3 deleting, 4 done, 5 failed
    /* 0x10 */ WorldWithdrawer mWithdrawer;
};

SModeStateWorldDestroy* SModeStateWorldDestroy::sInstance;

SModeStateWorldDestroy::SModeStateWorldDestroy(Mode* owner)
    : ModeState(9, owner), mWithdrawer(&gSSocketMS, &gSSocketMS) {
    sInstance = this;
    if ((int)gDirectIp == 0) {
        mStep = 0;
    } else {
        mStep = 2;
    }
}

void SModeStateWorldDestroy::Enter() {}

void SModeStateWorldDestroy::Exit() {}

void SModeStateWorldDestroy::Update() {
    HostNetUpdate();
    switch (mStep) {
    case 0:
        mWithdrawer.Withdraw(this, OnWithdrawn, 0);
        mStep = 1;
        break;
    case 1:
        mWithdrawer.Update();
        break;
    case 2:
        ((u8*)&gHostedWorld)[0x81] = 0; // (past MsWorldRecord's known fields)
        StoreSystemSave(OnDeleted, &gHostedWorld);
        mStep = 3;
        break;
    case 3: // deleting (its callback finishes)
        break;
    }
}

void SModeStateWorldDestroy::Draw() {}

int SModeStateWorldDestroy::GetStatus() {
    switch (mStep) {
    case 4:
        return 1;
    case 5:
        return 2;
    }
    return 0;
}

void SModeStateWorldDestroy::OnWithdrawn(void* ctx, int result) {
    if (result == 0) {
        AddLoadingProgress(1);
        sInstance->mStep = 2;
        return;
    }
    sInstance->mStep = 5;
}

void SModeStateWorldDestroy::OnDeleted(int result) {
    if (result == 0) {
        sInstance->mStep = 4;
        return;
    }
    sInstance->mStep = 5;
}
