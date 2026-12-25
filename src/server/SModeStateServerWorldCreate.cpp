// The host game mode's world-creation state (server; RTTI
// "SModeStateServerWorldCreate"): offline, sets the world up locally and
// saves it; otherwise shows the world-creation menu (unless the record is
// already set), publishes the world to the master server, starts the god
// system or saves the new world, and reports done (8) or failed (9).
// Placeholder names.
#include "types.h"
#include "game/ModeState.h"
#include "game/SSocketMS.h"

// MenuWorldCreate::MenuWorldCreate (MenuWorldCreateStrategy.cpp), by its symbol.
#define fn_4_A1AEC __ct__15MenuWorldCreateFPvP9MenuStackPFPvPC13MsWorldRecord_vPFPv_vPC13MsWorldRecord
extern "C" {
void HostNetUpdate(); // the network layer's frame (placeholder)
void FadeLayerOut(int a, int b);
void ClearSystemMessages(void* a);
void* __nw__4MenuFUl(u32 size); // allocates (placeholder)
int MenuStackForPlayer(int a);
void SetNextScene(int a, int b);
void ResetWorldRecord(MsWorldRecord* world); // sets the world up offline (placeholder)
void fn_4_A1AEC(void* menu, void* ctx, int a, void (*done)(void*, const MsWorldRecord*), void (*cancel)(void*),
                MsWorldRecord* world); // the world-creation menu (MenuWorldCreateStrategy; placeholder)
void PrepareWorldEnd(); // starts the god system (placeholder)
void UpdateWorldEnd(); // its frame
extern u8 gDirectIp;           // connecting by a typed-in IP, without the master server
extern s8 gRepeatingWorld;           // a repeating world restarts
extern void* gSystemMessageFrame;
extern MsWorldRecord gHostedWorld; // the world's record
}
void StartSave(void (*done)(int result));
extern SSocketMS gSSocketMS; // the master-server socket (SNetStartupTask.cpp)
extern u8 gHostReady;        // the world was continued/published
extern int gWorldEndPhase;       // the world's end, a step 0-13

class SModeStateServerWorldCreate : public ModeState {
public:
    SModeStateServerWorldCreate(Mode* owner);
    virtual void Enter();
    virtual void Exit();
    virtual void Update();
    virtual void Draw();
    virtual int GetStatus();

    void ShowMenu();
    static void OnCreated(void* ctx, const MsWorldRecord* world);
    static void OnCancelled(void* ctx);
    void Publish();
    static void OnPublished(void* ctx, int result);
    void StartGod();
    void WaitGod();
    void Save();
    static void OnSaved(int result);
    void SetUpOffline();

    static SModeStateServerWorldCreate* sInstance;

    /* 0x0C */ int mStep; // 0 menu, 1 publish, 2/3 god, 4/5 save, 6 offline, 7 waiting, 8 done, 9 failed
    /* 0x10 */ WorldPublisher mPublisher;
};

SModeStateServerWorldCreate* SModeStateServerWorldCreate::sInstance;

SModeStateServerWorldCreate::SModeStateServerWorldCreate(Mode* owner)
    : ModeState(7, owner), mPublisher(&gSSocketMS, &gSSocketMS) {
    sInstance = this;
}

void SModeStateServerWorldCreate::Enter() {
    if ((int)gDirectIp == 1) {
        mStep = 6;
        return;
    }
    if (gRepeatingWorld) {
        mStep = 1;
        return;
    }
    mStep = 0;
    FadeLayerOut(0, 0x1E);
}

void SModeStateServerWorldCreate::Exit() {
    ClearSystemMessages(gSystemMessageFrame);
}

void SModeStateServerWorldCreate::Update() {
    HostNetUpdate();
    mPublisher.Update();
    switch (mStep) {
    case 0:
        ShowMenu();
        break;
    case 1:
        Publish();
        break;
    case 2:
        StartGod();
    case 3:
        WaitGod();
        break;
    case 4:
        Save();
        break;
    case 6:
        SetUpOffline();
        break;
    case 7: // waiting for a callback
        break;
    }
}

void SModeStateServerWorldCreate::Draw() {}

int SModeStateServerWorldCreate::GetStatus() {
    switch (mStep) {
    case 8:
        return 1;
    case 9:
        return 2;
    }
    return 0;
}

void SModeStateServerWorldCreate::ShowMenu() {
    void* menu = __nw__4MenuFUl(0x30);
    if (menu) {
        fn_4_A1AEC(menu, this, MenuStackForPlayer(0), OnCreated, OnCancelled, &gHostedWorld);
    }
    mStep = 7;
}

void SModeStateServerWorldCreate::OnCreated(void* ctx, const MsWorldRecord* world) {
    gHostedWorld = *world;
    sInstance->mStep = 1;
}

void SModeStateServerWorldCreate::OnCancelled(void* ctx) {
    SetNextScene(0xB, 0);
}

void SModeStateServerWorldCreate::Publish() {
    mPublisher.Publish(this, OnPublished, &gHostedWorld, 0);
    mStep = 7;
}

void SModeStateServerWorldCreate::OnPublished(void* ctx, int result) {
    if (result == 0) {
        gHostReady = 1;
        if (gHostedWorld.startDelay == 0) {
            sInstance->mStep = 4;
            return;
        }
        sInstance->mStep = 2;
        return;
    }
    sInstance->mStep = 9;
}

void SModeStateServerWorldCreate::StartGod() {
    PrepareWorldEnd();
    mStep = 3;
}

void SModeStateServerWorldCreate::WaitGod() {
    UpdateWorldEnd();
    if (gWorldEndPhase == 2) {
        mStep = 8;
    }
}

void SModeStateServerWorldCreate::Save() {
    StartSave(OnSaved);
    mStep = 5;
}

void SModeStateServerWorldCreate::OnSaved(int result) {
    if (result == 0) {
        sInstance->mStep = 8;
        return;
    }
    sInstance->mStep = 9;
}

void SModeStateServerWorldCreate::SetUpOffline() {
    gHostReady = 1;
    ResetWorldRecord(&gHostedWorld);
    StartSave(OnSaved);
    mStep = 7;
}
