// The host's game mode (server; RTTI "SModeGame", mode 0x11; see
// game/SModeGame.h): starts the god system's world view and the network,
// reports the world to the master server every so often, and clears the
// world (SModeStateWorldClear) when the game ends. Placeholder names.
#include "types.h"
#include "game/SModeGame.h"
#include "game/ModeState.h"
#include "game/TaskManager.h"
#include "game/SSocketMS.h"
#include "game/GodState.h"
#include "game/SCreature.h"

class SModeStateWorldClear : public ModeState {
public:
    SModeStateWorldClear(Mode* owner, int kind);
    virtual void Draw();
    virtual int GetStatus();
    u8 unk[0x20 - 0xC];
};

extern "C" {
extern int gScene;  // the current scene number
extern s8 gGodMusicOn;   // (the music is on)
extern u8 gCardInGameMode;   // the game runs
void SetNextScene(int, int);
void ClearScreenLayer(int a);
void FadeLayerOut(int a, int b);
s32 WorldStartDelayFrames(MsWorldRecord* world); // the world's start delay
void StopSound(int id);
void QueueSound(int id, int a, int b, int c, int d, int e);
void DeleteUserFrames();
int MasterResultToNetError(int result); // result code -> error code
void HostNetUpdate(); // the network layer's frame (SNetStartupTask.cpp)
void ServerNetLinkStart(void* ctx, void (*callback)(void* ctx, bool ok)); // starts it
void ServerNetLinkStop(); // stops it
void MpsDisconnectAllClients(void* sys);
void GameLeaverUpdate(void* clock); // the clock's frame (placeholder)
void UpdateWorldEnd();  // the god system's frame
void StartWorldEndCountdown(int time);
int CountAccountPlayers();
int CountConnectedPlayers();
SAccountPlayer* FindPlayerByAccountId(int account); // the player with an account id (placeholder)
void HostSayToAll(const char* text, int a); // shows a notice (placeholder)
extern MsWorldRecord gHostedWorld; // the world's record
}
void HostA05B0();
void HostA05E8();
extern SSocketMS gSSocketMS; // the master-server socket (SNetStartupTask.cpp)
extern u8 gHostReady;        // the world was continued/published
extern int gWorldEndPhase;       // the world's end, a step 0-13
extern s8 gWorldEndFailed;        // it failed
extern void* gClientsActive;
extern Mode* gCurrentMode;
extern const char* const gMsgUrgentNoticeTitle; // the notice title

// The master server's player list (0x2008).
struct PlayerListReply {
    /* 0x0 */ int mResult;
    /* 0x4 */ s8 mCount;
    /* 0x8 */ int mAccounts[1];
};

struct NoticeReply {
    /* 0x0 */ int unk0;
    /* 0x4 */ int mAccount;
};

void SModeGame::Enter() {
    HostA05B0();
    gCardInGameMode = 1;
    gActingList.mHandler.ToWorldView();
    mSocket = &gSSocketMS;
    mReporting = 1;
    mReportTimer = 1;
    mPlayersAsked = 0;
    ServerNetLinkStart(this, OnNetStartup);
    ClearScreenLayer(0);
    if (mSocket->IsConnected()) {
        if (gWorldEndPhase == 0) {
            mSocket->mUnk148 = 1;
            SetStep(1);
        } else {
            StartWorldEndCountdown(WorldStartDelayFrames(&gHostedWorld));
            SetStep(0);
        }
        mSocket->SetNoticeCallbacks(this, OnText, (MsReplyCallback)OnNotice);
    } else {
        SetStep(1);
    }
    if (gGodMusicOn) {
        StopSound(0x21C);
        QueueSound(0x21C, 100, 0x40, 0, 0, 0);
    }
    gTaskProcessManager.SetState(0, 1);
    gTaskDrawManager.SetState(0, 1);
    gTaskDrawManager.SetState(1, 1);
    gTaskProcessManager.SetState(6, 2);
    gTaskDrawManager.SetState(5, 2);
    FadeLayerOut(0, 0x2D);
}

void SModeGame::Exit() {
    StopSound(0x21C);
    gHostReady = 0;
    ServerNetLinkStop();
    MpsDisconnectAllClients(gClientsActive);
    mSocket->OnError(0);
    HostA05E8();
    gActingList.mHandler.Shutdown();
    DeleteUserFrames();
    gCardInGameMode = 0;
}

void SModeGame::Update() {
    HostNetUpdate();
    if (mState != NULL) {
        mState->Update();
    }
    GameLeaverUpdate(mClock);
    UpdateWorldEnd();
    switch (mStep) {
    case 0:
        UpdateWait();
        break;
    case 1:
        UpdatePlay();
        break;
    case 2:
        UpdateClear();
        break;
    case 4:
        Exit();
        SetNextScene(0xB, 1);
        return;
    }
    TaskManager* process = &gTaskProcessManager;
    process->Execute();
}

void SModeGame::Draw() {
    TaskManager* draw = &gTaskDrawManager;
    draw->Execute();
}

void SModeGame::SetStep(int step) {
    if (mStep != step) {
        switch (step) {
        case 1:
            gActingList.mHandler.Forward4();
            break;
        case 2:
            gActingList.mHandler.Forward5();
            break;
        }
        mStep = step;
    }
}

// Waits for the god system to start.
void SModeGame::UpdateWait() {
    if (gWorldEndPhase == 0) {
        if (gWorldEndFailed) {
            SetStep(4);
            return;
        }
        mSocket->mUnk148 = 1;
        SetStep(1);
    }
}

void SModeGame::UpdatePlay() {
    if (mSocket->IsConnected()) {
        if (gScene == 0x12 && !mPlayersAsked) {
            mSocket->Request2008(this, OnPlayerList);
            mPlayersAsked = 1;
        }
        if (mReporting) {
            if (mReportTimer > 0) {
                if (--mReportTimer == 0) {
                    s8 b = CountAccountPlayers();
                    s8 a = CountConnectedPlayers();
                    mSocket->Request2004(this, OnReported, a, b);
                }
            }
        }
    }
}

// The players the master server still lists leave.
void SModeGame::OnPlayerList(void* ctx, void* reply) {
    PlayerListReply* r = (PlayerListReply*)reply;
    if (r->mResult == 0) {
        int n = (s8)r->mCount;
        for (int i = 0; i < n; i++) {
            SAccountPlayer* p = FindPlayerByAccountId(r->mAccounts[i]);
            if (p) {
                p->SetLeft();
            }
        }
    }
}

void SModeGame::OnReported(void* ctx, int result) {
    SModeGame* self = (SModeGame*)ctx;
    if (result == 0) {
        self->mReportTimer = self->mSocket->GetUnk144Seconds();
        return;
    }
    if (result == 2) {
        self->mSocket->OnError(MasterResultToNetError(result));
        return;
    }
    self->mSocket->OnError(0);
}

void SModeGame::OnText(void* ctx, const char* text) {
    HostSayToAll(gMsgUrgentNoticeTitle, 10);
    HostSayToAll(text, 10);
}

int SModeGame::OnNotice(void* ctx, const void* reply) {
    SAccountPlayer* p = FindPlayerByAccountId(((const NoticeReply*)reply)->mAccount);
    if (p) {
        p->SetLeft();
    }
    return 0;
}

void SModeGame::StopReporting() {
    if (mSocket->IsConnected()) {
        mSocket->Request2005(0, 0, 2);
        mReporting = 0;
    }
}

void SModeGame::ClearWorld(int kind) {
    mSocket->ClearCallbacks();
    ChangeState(new (this) SModeStateWorldClear(this, kind));
    SetStep(2);
}

void SModeGame::UpdateClear() {}

void SModeGame::OnNetStartup(void* ctx, bool ok) {
    SModeGame* self = (SModeGame*)ctx;
    if (ok) {
        self->SetStep(3);
        gTaskProcessManager.SetState(0, 2);
        StopSound(0x21C);
        return;
    }
    self->SetStep(4);
}

SModeGame* SModeGame::Get() {
    Mode* mode = gCurrentMode;
    if (mode->mId != 0x11) {
        while (true) {
        }
    }
    return (SModeGame*)mode;
}

