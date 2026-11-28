// The host game mode's continue state (server and alone; RTTI
// "SModeStateWorldContinue"): loads the saved world and, on the server,
// publishes it to the master server again unless the game runs offline;
// reports done (4) or failed (5). Placeholder names.
#include "types.h"
#include "game/ModeState.h"
#ifdef MODULE_SERVER
#include "game/SSocketMS.h"
#endif

#ifdef MODULE_ALONE
#define lbl_4_bss_54520 lbl_2_bss_49BA0
#define fn_4_6A12C fn_2_A0ED4
#endif
extern "C" {
void fn_4_6A12C(); // the network layer's frame (placeholder)
}
void StartLoad(void (*done)(int result));
void UpdateSave();

#ifdef MODULE_SERVER
extern SSocketMS lbl_4_bss_54548; // the master-server socket (SNetStartupTask.cpp)
extern "C" u8 lbl_804D6DCC;       // offline
extern "C" MsWorldRecord lbl_8017C690; // the world's record
#endif

extern u8 lbl_4_bss_54520; // the world was continued

class SModeStateWorldContinue : public ModeState {
public:
    SModeStateWorldContinue(Mode* owner);
    virtual void Enter();
    virtual void Exit();
    virtual void Update();
    virtual void Draw();
    virtual int GetStatus();

    void StartLoading();
    void UpdateLoading();
    static void OnLoaded(int result);
#ifdef MODULE_SERVER
    void Publish();
    static void OnPublished(void* ctx, int result);
#endif

    static SModeStateWorldContinue* sInstance;

    /* 0x0C */ int mStep; // 0 load, 1 loading, 2 publish, 3 publishing, 4 done, 5 failed
#ifdef MODULE_SERVER
    /* 0x10 */ WorldPublisher mPublisher;
#endif
};

SModeStateWorldContinue* SModeStateWorldContinue::sInstance;

SModeStateWorldContinue::SModeStateWorldContinue(Mode* owner)
    : ModeState(8, owner)
#ifdef MODULE_SERVER
      ,
      mPublisher(&lbl_4_bss_54548, &lbl_4_bss_54548)
#endif
{
    sInstance = this;
}

void SModeStateWorldContinue::Enter() {
    mStep = 0;
}

void SModeStateWorldContinue::Exit() {
    if (mStep == 4) {
        lbl_4_bss_54520 = 1;
    }
}

void SModeStateWorldContinue::Update() {
    fn_4_6A12C();
    switch (mStep) {
    case 0:
        StartLoading();
        break;
    case 1:
        UpdateLoading();
        break;
#ifdef MODULE_SERVER
    case 2:
        Publish();
        break;
    case 3:
        mPublisher.Update();
        break;
#endif
    }
}

void SModeStateWorldContinue::Draw() {}

int SModeStateWorldContinue::GetStatus() {
    switch (mStep) {
    case 4:
        return 1;
    case 5:
        return 2;
    }
    return 0;
}

void SModeStateWorldContinue::StartLoading() {
    StartLoad(OnLoaded);
    mStep = 1;
}

void SModeStateWorldContinue::UpdateLoading() {
    UpdateSave();
}

void SModeStateWorldContinue::OnLoaded(int result) {
    if (result == 0) {
#ifdef MODULE_SERVER
        if ((int)lbl_804D6DCC == 0) {
            sInstance->mStep = 2;
            return;
        }
#endif
        sInstance->mStep = 4;
        return;
    }
    if (result == -3) {
        sInstance->mStep = 5;
        return;
    }
    sInstance->mStep = 5;
}

#ifdef MODULE_SERVER
void SModeStateWorldContinue::Publish() {
    mPublisher.Publish(this, OnPublished, &lbl_8017C690, 1);
    mStep = 3;
}

void SModeStateWorldContinue::OnPublished(void* ctx, int result) {
    if (result == 0) {
        sInstance->mStep = 4;
        return;
    }
    sInstance->mStep = 5;
}
#endif
