// CModeGameMoveZone (client and alone): the mode between two zones. Loads
// the new zone's field, tells the host (0x109), waits for its zone data,
// then moves on to CModeGame; a lost connection or an error ends the game
// (client). Alone first waits for the players to settle.
// Placeholder names.
#ifdef MODULE_ALONE
#define lbl_3_bss_497F4 lbl_2_bss_44F24 // link-all: the alone name (tools/linkall/map_nowhere.py)
#endif
#include "game/ZoneScene.h"
#include "types.h"
#ifdef MODULE_ALONE
#include "alone/CModeGameMoveZone.h"
#endif
#include "game/Mode.h"
#include "game/TaskManager.h"
#include "game/CSocket.h"
#include "game/NetMsg.h"
#include "game/common.h"

extern "C" {
void DestroyArenaHeap(int a, int b);
void CreateArenaHeap(int a, int b);
void AddLoadingProgress(int n);        // the progress (main.dol)
void SetClearColor(const Color* color); // fades to a colour
void ClearSystemMessages(void* log);
void SetNextScene(int mode, int a); // the next mode (main.dol)
void EndSpecialFade();
void ClientNetLinkStart(void* ctx, void (*onError)(void* ctx, u8 ok)); // the network watch (CNetStartupTask.cpp)
void ClientNetLinkStop();
void ClientNetUpdate();
void ClearPlayZone(int mode);   // clears the zone (GameModeSystems.cpp)
void StopLobbyTimer();           // stops the lobby timer (LobbyTimer.cpp)
void RecheckParticleMesh(const char* name); // recomputes the mesh's checksum
extern u8 lbl_3_bss_54BE0[]; // the socket, a CSocket (NetMsg.cpp)
extern int lbl_3_bss_5BC14;     // the lobby timer's state (LobbyTimer.cpp)
extern u8 lbl_3_bss_497F4;      // the field is loaded
extern int lbl_804605AC;        // the system state (main.dol)
extern void* lbl_804D6FB8;      // the message log
}
#ifdef MODULE_ALONE
extern "C" {
void HostNetUpdate();
}
u8 PlayersSettled();
#endif
void SetFieldLoaded();
void StartFieldLoad(int map);
void UpdateFieldLoad();
void SetNextMode(Mode* mode);
void NetMsgSetFlag();
void NetMsgClearFlag();

class CModeGame : public Mode {
public:
    CModeGame();
    virtual void Enter();
    virtual void Exit();
    virtual void Update();
    virtual void Draw();

    /* 0x410 */ u8 unk410[0x10]; // (CModeGame.cpp)
};

class CModeGameMoveZone : public Mode {
public:
    virtual ~CModeGameMoveZone();
    virtual void Enter();
    virtual void Exit();
    virtual void Update();
    virtual void Draw();
    void Load();
    void Notify();
    void OnZoneDataEnd();

    /* 0x410 */ int mState; // 0 settling (alone), 1 start, 2 loading, 3 loaded, 4 told, 5 done, 6 lost, 7 error
};

static CModeGameMoveZone* sCurrent;

#ifndef MODULE_ALONE
static void OnDisconnect(void* ctx, int a, u8 lost);
static void OnNetError(void* ctx, u8 ok);
#endif

void CModeGameMoveZone::Enter() {
    sCurrent = this;
    DestroyArenaHeap(4, 0);
    CreateArenaHeap(4, -1);
    SetFieldLoaded();
#ifdef MODULE_ALONE
    mState = 0;
#else
    CSocket* s = (CSocket*)lbl_3_bss_54BE0;
    if (s->IsConnected()) {
        s->SetDisconnectCallback(this, (void*)OnDisconnect);
    }
    ClientNetLinkStart(this, OnNetError);
    mState = 1;
#endif
    gTaskProcessManager.MarkAllEntries();
    gTaskProcessManager.SetupGameTasks();
    gTaskDrawManager.MarkAllEntries();
    gTaskDrawManager.SetupGameTasks();
    gTaskProcessManager.SetState(8, 1);
#ifdef MODULE_ALONE
    gTaskDrawManager.SetState(0x13, 1);
    gTaskDrawManager.SetState(0x15, 1);
#else
    gTaskDrawManager.SetState(0xF, 1);
    gTaskDrawManager.SetState(0x11, 1);
#endif
    gTaskProcessManager.SetState(0x10, 1);
    gTaskProcessManager.SetState(3, 2);
    NetMsgSetFlag();
}

#ifndef MODULE_ALONE
bool CSocket::IsConnected() {
    return mState == 5;
}
#endif

void CModeGameMoveZone::Exit() {
#ifndef MODULE_ALONE
    ClientNetLinkStop();
    ((CSocket*)lbl_3_bss_54BE0)->ClearDisconnectCallback();
#endif
    NetMsgClearFlag();
}

void CModeGameMoveZone::Update() {
    ClientNetUpdate();
    switch (mState) {
#ifdef MODULE_ALONE
    case 0:
        if (!PlayersSettled()) {
            break;
        }
        mState = 1;
#endif
    case 1:
        StartFieldLoad(ZoneScene<int>::sId);
        mState = 2;
    case 2:
        Load();
        if (mState != 3) {
            break;
        }
    case 3:
        Notify();
        break;
    }
#ifndef MODULE_ALONE
    if (mState == 7) {
        Color black;
        *(u32*)&black = *(const u32*)&COLOR_BLACK;
        SetClearColor(&black);
        ClearSystemMessages(lbl_804D6FB8);
        ClearPlayZone(1);
        SetNextScene(11, 0);
    }
#endif
    ((TaskManager*)&gTaskProcessManager)->Execute();
#ifdef MODULE_ALONE
    HostNetUpdate();
#endif
}

void CModeGameMoveZone::Draw() {
    ((TaskManager*)&gTaskDrawManager)->Execute();
}

void CModeGameMoveZone::Load() {
    if (!lbl_3_bss_497F4) {
        UpdateFieldLoad();
    } else {
        AddLoadingProgress(1);
        mState = 3;
    }
}

void CModeGameMoveZone::Notify() {
    if (lbl_804605AC != 8) {
        AddLoadingProgress(1);
        if (NetMsgBegin(0x109)) {
            NetMsgEnd();
        }
        mState = 4;
    }
}

void CModeGameMoveZone::OnZoneDataEnd() {
    AddLoadingProgress(1);
    RecheckParticleMesh("CModeGameMoveZone::recvZoneDataEnd");
    *(int*)(lbl_3_bss_54BE0 + 0x128) = 2;
    if (NetMsgBegin(0x10A)) {
        NetMsgEnd();
    }
    SetNextMode(new CModeGame());
    mState = 5;
}

#ifndef MODULE_ALONE
static void OnDisconnect(void* ctx, int a, u8 lost) {
    if (lost) {
        sCurrent->mState = 6;
        if (lbl_3_bss_5BC14) {
            StopLobbyTimer();
        }
        if (lbl_804605AC == 8) {
            EndSpecialFade();
        }
    } else {
        sCurrent->mState = 7;
    }
}

static void OnNetError(void* ctx, u8 ok) {
    if (ok) {
        sCurrent->mState = 6;
    } else {
        sCurrent->mState = 7;
    }
}
#endif

CModeGameMoveZone::~CModeGameMoveZone() {}
