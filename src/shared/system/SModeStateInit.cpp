// The host game mode's first state (server and alone; RTTI
// "SModeStateInit"): brings the network layer up, then loads the script
// image (two players: 0x39A2, one: 0x39A1) and the field grid, and reports
// done (3) or failed (4). The client's is CModeStateInit.inc. Placeholder
// names.
#include "types.h"
#include "game/ModeState.h"
#include "game/NetConnectTask.h"
#ifdef MODULE_SERVER
#include "game/GodState.h"
#endif

struct GridData;

#ifdef MODULE_ALONE
#endif
extern "C" {
void HostNetUpdate(); // the network layer's frame (placeholder)
void BeginDiscReads();
void QueueDiscReadPartHeap2(int id, void (*done)(int, int, void*), int a, int b, int c); // loads a file by id
void AddLoadingProgress(int a);
void GameHeapFree(void* p); // frees a block
extern s32 gNotFirstPlay;   // 0: the first-play adventure, 1: every other scene
}
void LoadScriptImage(u8* image);
void SetCurrentGrid(GridData* grid);

class SModeStateInit : public ModeState {
public:
    SModeStateInit(Mode* owner);
    virtual void Update();
    virtual void Enter();
    virtual void Exit();
    virtual void Draw();
    virtual int GetStatus();

    static void OnConnected(void* ctx, bool ok);
    void LoadFiles();
    static void OnScript(int id, int size, void* data);
    static void OnGrid(int id, int size, void* data);

    static SModeStateInit* sInstance;

    /* 0x0C */ int mStep; // 0 connecting, 2 loading, 3 done, 4 failed
    /* 0x10 */ NetConnectTask mConnect;
};

SModeStateInit* SModeStateInit::sInstance;

SModeStateInit::SModeStateInit(Mode* owner) : ModeState(5, owner) {
    sInstance = this;
}

void SModeStateInit::Enter() {
#ifdef MODULE_SERVER
    gActingList.mHandler.ToWorldView();
#endif
    mStep = 0;
    mConnect.Start(this, OnConnected, 1, 0);
}

void SModeStateInit::Exit() {}

void SModeStateInit::Update() {
    HostNetUpdate();
    switch (mStep) {
    case 0:
        mConnect.Update();
        break;
    case 1:
        LoadFiles();
        break;
    }
}

void SModeStateInit::Draw() {}

int SModeStateInit::GetStatus() {
    switch (mStep) {
    case 3:
        return 1;
    case 4:
        return 2;
    }
    return 0;
}

void SModeStateInit::OnConnected(void* ctx, bool ok) {
    if (ok) {
        sInstance->mStep = 1;
    } else {
        sInstance->mStep = 4;
    }
}

void SModeStateInit::LoadFiles() {
    BeginDiscReads();
    QueueDiscReadPartHeap2((gNotFirstPlay ? 0 : -1) + 0x39A2, OnScript, 0, 0, 0);
    QueueDiscReadPartHeap2(0x39A3, OnGrid, 0, 0, 0);
    mStep = 2;
}

void SModeStateInit::OnScript(int id, int size, void* data) {
    LoadScriptImage((u8*)data);
    AddLoadingProgress(10);
    GameHeapFree(data);
}

void SModeStateInit::OnGrid(int id, int size, void* data) {
    SetCurrentGrid((GridData*)data);
    AddLoadingProgress(10);
    sInstance->mStep = 3;
}
