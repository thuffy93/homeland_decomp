// CModeGameMoveZone (client and alone): the mode between two zones. Loads
// the new zone's field, tells the host (0x109), waits for its zone data,
// then moves on to CModeGame; a lost connection or an error ends the game
// (client). Alone first waits for the players to settle.
// Placeholder names.
// NONMATCHING: draft.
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
void fn_8001818C(int a, int b);
void fn_80018048(int a, int b);
void fn_8002D1BC(int n);        // the progress (main.dol)
void fn_800307AC(const Color* color); // fades to a colour
void fn_8000C980(void* log);
void fn_8000586C(int mode, int a); // the next mode (main.dol)
void fn_80031268();
void fn_3_74820(void* ctx, void (*onError)(void* ctx, u8 ok)); // the network watch (CNetStartupTask.cpp)
void fn_3_74868();
void fn_3_74918();
void fn_3_5CC1C(int mode);   // clears the zone (unk_05CA5C.cpp)
void fn_3_83068();           // stops the lobby timer (unk_083008.cpp)
void fn_3_9CF10(const char* name); // marks a profile point
extern u8 lbl_3_bss_54BE0[]; // the socket, a CSocket (NetMsg.cpp)
extern int lbl_3_data_1B130;    // the zone (CZone.cpp)
extern int lbl_3_bss_5BC14;     // the lobby timer's state (unk_083008.cpp)
extern u8 lbl_3_bss_497F4;      // the field is loaded
extern int lbl_804605AC;        // the system state (main.dol)
extern void* lbl_804D6FB8;      // the message log
}
#ifdef MODULE_ALONE
extern "C" {
void fn_2_74118(); // SerLoaderLinear's, unnamed in alone
void fn_2_74128(int map);
void fn_2_741A0();
void fn_2_A0ED4();
}
#define SetFieldLoaded fn_2_74118
#define StartFieldLoad fn_2_74128
#define UpdateFieldLoad fn_2_741A0
u8 PlayersSettled();
#else
void SetFieldLoaded();
void StartFieldLoad(int map);
void UpdateFieldLoad();
#endif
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
    fn_8001818C(4, 0);
    fn_80018048(4, -1);
    SetFieldLoaded();
#ifdef MODULE_ALONE
    mState = 0;
#else
    CSocket* s = (CSocket*)lbl_3_bss_54BE0;
    if (s->IsConnected()) {
        s->SetDisconnectCallback(this, (void*)OnDisconnect);
    }
    fn_3_74820(this, OnNetError);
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
u8 CSocket::IsConnected() {
    return mState == 5;
}
#endif

void CModeGameMoveZone::Exit() {
#ifndef MODULE_ALONE
    fn_3_74868();
    ((CSocket*)lbl_3_bss_54BE0)->ClearDisconnectCallback();
#endif
    NetMsgClearFlag();
}

void CModeGameMoveZone::Update() {
    fn_3_74918();
    switch (mState) {
#ifdef MODULE_ALONE
    case 0:
        if (!PlayersSettled()) {
            break;
        }
        mState = 1;
#endif
    case 1:
        StartFieldLoad(lbl_3_data_1B130);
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
        fn_800307AC(&black);
        fn_8000C980(lbl_804D6FB8);
        fn_3_5CC1C(1);
        fn_8000586C(11, 0);
    }
#endif
    ((TaskManager*)&gTaskProcessManager)->Execute();
#ifdef MODULE_ALONE
    fn_2_A0ED4();
#endif
}

void CModeGameMoveZone::Draw() {
    ((TaskManager*)&gTaskDrawManager)->Execute();
}

void CModeGameMoveZone::Load() {
    if (!lbl_3_bss_497F4) {
        UpdateFieldLoad();
    } else {
        fn_8002D1BC(1);
        mState = 3;
    }
}

void CModeGameMoveZone::Notify() {
    if (lbl_804605AC != 8) {
        fn_8002D1BC(1);
        if (NetMsgBegin(0x109)) {
            NetMsgEnd();
        }
        mState = 4;
    }
}

void CModeGameMoveZone::OnZoneDataEnd() {
    fn_8002D1BC(1);
    fn_3_9CF10("CModeGameMoveZone::recvZoneDataEnd");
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
            fn_3_83068();
        }
        if (lbl_804605AC == 8) {
            fn_80031268();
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
