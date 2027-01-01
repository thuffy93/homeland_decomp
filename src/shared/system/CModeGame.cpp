// CModeGame (client and alone): the play mode. Enter starts the game systems and the
// game tasks and watches the connection; Update runs the creatures, and
// leaving (to the title, a lost connection or another zone) fades out and
// moves to the next mode. Alone also opens the figure and accessory
// modes (states 1, 2). Placeholder names.
#include "types.h"
#ifdef MODULE_ALONE
#include "alone/CModeGame.h"
#endif
#include "game/Mode.h"
#include "game/TaskManager.h"
#include "game/CSocket.h"
#include "game/NetMsg.h"
#include "game/Camera.h"
#include "game/CCreature.h"
#include "game/common.h"

extern "C" {
char* strcpy(char* dst, const char* src);
void RecheckParticleMesh(const char* name); // recomputes the mesh's checksum
void SetClearColor(const Color* color); // fades to a colour
void fn_80030934();
void SetLayerBlack(int a);
void SetLayerWhite(int a);
void InitMessageLog();
void ResetMessageLog();
void StartSpecialFade(int a);
void EndSpecialFade();
void ClearSystemMessages(void* log);
void SetNextScene(int mode, int a); // the next mode (main.dol)
void ApplyClearRewards(int index, int a, int b, int c, int d); // c, d stored as bytes
void StoreSystemSave(void (*cb)(int result)); // saves the settings (main.dol)
void CloseKtieEditor();
void RandomRangeU8(void* a, int b, int c);
u8 IsDiscDriveFatal();
u8 IsDiscDriveError();
void fn_3_9E5D8();
void ClearPooledObjects();
void InitZoneBanner();
void HideZoneBanner();
void ClientNetLinkStart(void* ctx, void (*onError)(void* ctx, u8 lost)); // the network watch
void ClientNetLinkStop();
void ClientNetUpdate();
void ClearPlayZone(int mode);   // clears the zone (GameModeSystems.cpp)
void UpdateZoneScene();
void UpdateLobbyTimer();
void StartLobbyTimer();
void StopLobbyTimer();           // stops the lobby timer (LobbyTimer.cpp)
void WaitForHostCountdown();
void FadeOutMusic(int time);
void CloseHostWindows(CCreature* player);
extern int gLobbyTimerState;  // the lobby timer's state (LobbyTimer.cpp)
extern int gScreenLayers;     // the system state (main.dol)
extern int gScene;     // the current scene number
extern u8 gCardInGameMode;      // in the game
extern u8 gForceFieldSwitch;
extern u8* gSystemMessageFrame;     // the message log
extern u8 gRandom[];
}
void UpdateCreatures();
void WaitForHost();
int GetModeIndex();
void SetNextMode(Mode* mode);
extern Mode* gCurrentMode;
#ifdef MODULE_ALONE
void HostA05B0(); // the host's game enter (SSystem::onGameEnter)
void StartUnkTimer();
void SetModeUpdateType(u8 type);
extern u8 gModeUpdateType;
extern "C" {
void UpdateLevelUpLog();
void HostNetUpdate();
extern int gNotFirstPlay; // 0: the first-play adventure, 1: every other scene
}
#define CAMERA_FADE 0x1BC
#else
#define CAMERA_FADE 0x200
#endif
extern CCreature* gLocalPlayer;

// Unreferenced file statics (as in FrameMenuShopMoney).
static u32 sRed = 0xA40025FF;
static u32 sYellow = 0xFFD63FFF;
static u32 sGreen = 0x67CC67FF;
static u8 sUnkC = 1;
static f64 sUnk10 = 3.0;
static f64 sUnk18 = 0.5;

// The link settings (main.dol; 0x30 bytes).
struct LinkState {
    /* 0x00 */ char mName[0x10];
    /* 0x10 */ int mWorldId;
    /* 0x14 */ char mOwner[0x10];
    /* 0x24 */ u32 mServer;
    /* 0x28 */ u32 mServerAlt;
    /* 0x2C */ u16 mToken;
    /* 0x2E */ u8 mFigure;
    /* 0x2F */ u8 mUnsaved;

    LinkState() { Reset(); }
    void Reset() {
        mName[0] = 0;
        mWorldId = -1;
        mOwner[0] = 0;
        mServer = 0;
        mToken = 0;
        mFigure = 0xFF;
        mUnsaved = 0;
    }
    void Copy(const LinkState* src) {
        u8 b;
        u16 port;
        int m;
        u32 server;
        u32 alt;
        b = src->mFigure;
        port = src->mToken;
        alt = src->mServerAlt;
        server = src->mServer;
        m = src->mWorldId;
        strcpy(mName, src->mName);
        mWorldId = m;
        strcpy(mOwner, src->mOwner);
        mServer = server;
        mServerAlt = alt;
        mToken = port;
        mFigure = b;
        mUnsaved = 0;
    }
};
extern LinkState gJoinedWorld;

class CModeGameMoveZone : public Mode {
public:
    CModeGameMoveZone() : Mode(0xC) {}
    virtual ~CModeGameMoveZone();
    virtual void Enter();
    virtual void Exit();
    virtual void Update();
    virtual void Draw();

    /* 0x410 */ int mState;
};

class CModeGame : public Mode {
public:
    CModeGame();
    virtual ~CModeGame() {}
    virtual void Enter();
    virtual void Exit();
    virtual void Update();
    virtual void Draw();

    // 0 playing, 3 saving, 4 saved, 5 leaving, 6 ending, 7 ended, 8 to go, 9 lost
    /* 0x410 */ int mState;
    /* 0x414 */ int mLeave; // how it was left (1 ended, 2 zone)
    /* 0x418 */ int mNext;  // the next mode
    /* 0x41C */ s8 mLost;
    /* 0x41D */ u8 m41D;
};

#ifdef MODULE_ALONE
class CModeGameFigure : public Mode {
public:
    CModeGameFigure();
    virtual void Enter();
    virtual void Exit();
    virtual void Update();
    virtual void Draw();
    /* 0x410 */ u8 m410[0xF4];
};

class CModeGameAccessory : public Mode {
public:
    CModeGameAccessory();
    virtual void Enter();
    virtual void Exit();
    virtual void Update();
    virtual void Draw();
    /* 0x410 */ u8 m410[0xF0];
};
#endif

static CModeGame* sCurrent;
static LinkState sSaved; // alone defines it too, unused there

static inline CSocketPS* Socket() {
    return &gSocketPS;
}

extern "C" {
void GameModeLeaveTo(CModeGame* mode, int next);
void GameModeEnd(CModeGame* mode, int next, int a);
void GameModeEndUnlessDiscError(CModeGame* mode);
void GameModeQuit(CModeGame* mode);
void GameModeOnSettingsSaved(int result);
void GameModeOnLinkReset(int result);
void GameModeOnDisconnect(void* ctx, int a, u8 lost);
void GameModeOnNetLost(void* ctx, u8 lost);
}

CModeGame::CModeGame() : Mode(0xB) {
    mState = 0;
    m41D = 0;
    mLeave = 0;
    sCurrent = this;
}

void CModeGame::Enter() {
    RecheckParticleMesh("CMG::enter start");
    gCardInGameMode = 1;
#ifdef MODULE_ALONE
    HostA05B0();
#endif
    RecheckParticleMesh("CMG::enter aft SSystem::onGameEnter");
    mNext = 0;
    Color c;
    *(u32*)&c = *(const u32*)((u8*)&gCamera + CAMERA_FADE);
    SetClearColor(&c);
    fn_80030934();
    fn_3_9E5D8();
    ClearPooledObjects();
    RecheckParticleMesh("CMG::enter aft EffectSystem::initialize");
    InitMessageLog();
    InitZoneBanner();
    gForceFieldSwitch = 1;
    RecheckParticleMesh("CMG::enter aft Banner::initialize");
    gSystemMessageFrame[0x1C] = 1;
    gTaskProcessManager.MarkAllEntries();
    gTaskProcessManager.SetupGameTasks();
    gTaskDrawManager.MarkAllEntries();
    gTaskDrawManager.SetupGameTasks();
    gTaskProcessManager.SetState(0, 1);
    gTaskProcessManager.SetState(1, 1);
    gTaskProcessManager.SetState(2, 1);
    gTaskProcessManager.SetState(4, 1);
    gTaskProcessManager.SetState(5, 1);
    gTaskProcessManager.SetState(6, 1);
    gTaskProcessManager.SetState(7, 1);
    gTaskProcessManager.SetState(0xC, 1);
    gTaskProcessManager.SetState(0xE, 1);
    gTaskProcessManager.SetState(0xD, 1);
    gTaskProcessManager.SetState(0x12, 1);
    gTaskProcessManager.SetState(8, 1);
    gTaskProcessManager.SetState(9, 1);
    gTaskDrawManager.SetState(0, 1);
    gTaskDrawManager.SetState(1, 1);
#ifdef MODULE_ALONE
    gTaskDrawManager.SetState(5, 1);
    gTaskDrawManager.SetState(6, 1);
    gTaskDrawManager.SetState(0xD, 1);
    gTaskDrawManager.SetState(7, 1);
    gTaskDrawManager.SetState(8, 1);
    gTaskDrawManager.SetState(4, 1);
    gTaskDrawManager.SetState(9, 1);
    gTaskDrawManager.SetState(0x13, 1);
    gTaskDrawManager.SetState(0x14, 1);
    gTaskDrawManager.SetState(0xF, 1);
#else
    gTaskDrawManager.SetState(3, 1);
    gTaskDrawManager.SetState(4, 1);
    gTaskDrawManager.SetState(9, 1);
    gTaskDrawManager.SetState(5, 1);
    gTaskDrawManager.SetState(6, 1);
    gTaskDrawManager.SetState(2, 1);
    gTaskDrawManager.SetState(7, 1);
    gTaskDrawManager.SetState(0xF, 1);
    gTaskDrawManager.SetState(0x10, 1);
    gTaskDrawManager.SetState(0xB, 1);
#endif
    RecheckParticleMesh("CMG::enter aft setup task");
    CSocketPS* s = Socket();
    if (!s->IsConnected()) {
        while (true) {
        }
    }
#ifndef MODULE_ALONE
    s->SetDisconnectCallback(this, (void*)GameModeOnDisconnect);
    ClientNetLinkStart(this, GameModeOnNetLost);
#endif
    *(int*)((u8*)s + 0x128) = 0;
    RecheckParticleMesh("CMG::enter aft setup network");
    int state = gScreenLayers;
    if (state == 4) {
        SetLayerBlack(0);
    } else if (state == 5) {
        SetLayerWhite(0);
    } else if (state == 0) {
        SetLayerBlack(0);
    }
#ifndef MODULE_ALONE
    if (*(int*)((u8*)&gCamera + 0x104) == 0x102) {
        StartLobbyTimer();
    }
#endif
    RecheckParticleMesh("CMG::enter end");
    mLost = 0;
}

#ifdef MODULE_ALONE
// (alone defines CSocket::IsConnected here; the client in CModeGameMoveZone.cpp)
bool CSocket::IsConnected() {
    return mState == 5;
}
#endif

void CModeGame::Exit() {
    if (mLeave == 0) {
        while (true) {
        }
    }
    Socket()->Unk38();
#ifndef MODULE_ALONE
    ClientNetLinkStop();
#endif
    ClearPlayZone(mLeave);
    Color black;
    *(u32*)&black = *(const u32*)&COLOR_BLACK;
    SetClearColor(&black);
    gCardInGameMode = 0;
}

// The system states of a stop (main.dol's, inlined).
static inline bool IsResetting(int s) {
    bool r = true;
    if (!((u32)(s - 4) <= 1)) {
        r = false;
    }
    return r;
}
static inline bool IsResettingOr6(int s) {
    bool r = true;
    if (!IsResetting(s) && s != 6) {
        r = false;
    }
    return r;
}
static inline bool IsResettingOr7(int s) {
    bool r = true;
    if (!IsResettingOr6(s) && s != 7) {
        r = false;
    }
    return r;
}
static inline bool IsStopping(int s) {
    bool r = true;
    if (!IsResettingOr7(s) && s != 8) {
        r = false;
    }
    return r;
}

#ifdef MODULE_ALONE
void CModeGame::Update() {
    ClientNetUpdate();
    switch ((u32)mState) {
    case 0:
        UpdateZoneScene();
        UpdateCreatures();
        if (!gNotFirstPlay) {
            UpdateLevelUpLog();
        }
        break;
    case 1:
        mLeave = 3;
        SetNextMode(new CModeGameFigure);
        break;
    case 2:
        mLeave = 3;
        SetNextMode(new CModeGameAccessory);
        break;
    case 6:
        GameModeEndUnlessDiscError(this);
        break;
    case 7: {
        int state = gScreenLayers;
        if (!IsStopping(state)) {
            HideZoneBanner();
            mState = 8;
        }
        break;
    }
    case 8:
        SetModeUpdateType(0);
        GameModeLeaveTo(this, mNext);
        ((TaskManager*)&gTaskProcessManager)->Execute();
        return;
    }
    ((TaskManager*)&gTaskProcessManager)->Execute();
    if (gModeUpdateType != 6) {
        HostNetUpdate();
    }
}
#else
void CModeGame::Update() {
    ClientNetUpdate();
    UpdateLobbyTimer();
    switch ((u32)mState) {
    case 0:
        UpdateZoneScene();
        UpdateCreatures();
        break;
    case 3:
    case 4:
        break; // saving, saved: the callbacks move on
    case 6:
        GameModeEndUnlessDiscError(this);
        break;
    case 7: {
        int state = gScreenLayers;
        if (!IsStopping(state)) {
            HideZoneBanner();
            if (!gLobbyTimerState) {
                mState = 8;
            }
        }
        break;
    }
    case 8:
        GameModeLeaveTo(this, mNext);
        ((TaskManager*)&gTaskProcessManager)->Execute();
        return;
    }
    ((TaskManager*)&gTaskProcessManager)->Execute();
}

#endif

void CModeGame::Draw() {
    ((TaskManager*)&gTaskDrawManager)->Execute();
}

// Leaves to the next mode.
extern "C" void GameModeLeaveTo(CModeGame* mode, int next) {
    mode->mLeave = 1;
    ClearSystemMessages(gSystemMessageFrame);
    Color black;
    *(u32*)&black = *(const u32*)&COLOR_BLACK;
    SetClearColor(&black);
    SetNextScene(next, mode->mLost != 0);
}

// Ends the game: disconnects, waits for the host and saves.
extern "C" void GameModeEnd(CModeGame* mode, int next, int save) {
    mode->mNext = next;
    Socket()->OnError(0);
#ifndef MODULE_ALONE
    StopLobbyTimer();
#endif
    WaitForHost();
    CloseHostWindows(gLocalPlayer);
    CloseKtieEditor();
    if (save && gScreenLayers != 1) {
        RandomRangeU8(gRandom, 0, 4);
        if (!IsDiscDriveError()) {
            StartSpecialFade(0x1E);
        }
    }
    mode->mState = 7;
}

extern "C" void GameModeEndUnlessDiscError(CModeGame* mode) {
    if (!IsDiscDriveFatal()) {
        if (gScene == 0xB) {
            GameModeEnd(mode, 2, 1);
        } else {
            GameModeEnd(mode, 0xB, 1);
        }
    }
}

// Leaves the game (the menu's "quit").
extern "C" void GameModeQuit(CModeGame* mode) {
    if (gScene != 0xB) {
        GameModeEndUnlessDiscError(mode);
    } else {
#ifdef MODULE_ALONE
        mode->mState = 6;
        StartUnkTimer();
#else
        GameModeEndUnlessDiscError(mode);
#endif
    }
    ClearSystemMessages(gSystemMessageFrame);
}

// Entered a zone (CZone.cpp).
extern "C" void GameModeEnteredZone(CModeGame* mode) {
    mode->mState = 0;
    RecheckParticleMesh("onEnterZone");
}

// Moves to another zone (CZone.cpp).
extern "C" void GameModeMoveZone(CModeGame* mode) {
    mode->mLeave = 2;
    SetNextMode(new CModeGameMoveZone);
}

#ifdef MODULE_ALONE
// Ends the game to the title, unsaved.
extern "C" void GameModeEndToTitle(CModeGame* mode) {
    GameModeEnd(mode, 5, 0);
}
#endif

struct Mode11Reply {
    int a;
    int b;
    u8 c;
    u8 d;
};

// The host's message 11 (CSocketPS.cpp): the settings to save.
extern "C" void GameModeOnSaveSettings(CModeGame* mode, const Mode11Reply* reply) {
    SetLayerBlack(0);
    ResetMessageLog();
#ifndef MODULE_ALONE
    sSaved.Copy(&gJoinedWorld);
#endif
    ApplyClearRewards(GetModeIndex(), reply->a, reply->b, reply->c, reply->d);
    if (NetMsgBegin(0x10B)) {
        NetMsgEnd();
    }
    StoreSystemSave(GameModeOnSettingsSaved);
    mode->mState = 3;
}

extern "C" void GameModeOnSettingsSaved(int result) {
    CModeGame* mode = sCurrent;
    if (mode->mState == 9) {
        return;
    }
#ifdef MODULE_ALONE
    GameModeLeaveTo(mode, 0xB);
#else
    if (result == 0) {
        gJoinedWorld.Copy(&sSaved);
        gJoinedWorld.mUnsaved = 1;
        if (NetMsgBegin(0x10C)) {
            NetMsgEnd();
        }
        WaitForHostCountdown();
        sCurrent->mState = 4;
    } else {
        GameModeLeaveTo(mode, 0xB);
    }
#endif
}

#ifdef MODULE_ALONE
// Opens the figure mode.
extern "C" void GameModeOpenFigure(CModeGame* mode) {
    Socket()->OnError(0);
    mode->mState = 1;
}

// Opens the accessory mode.
extern "C" void GameModeOpenAccessory(CModeGame* mode) {
    Socket()->OnError(0);
    mode->mState = 2;
}
#else

// Resets the link settings (the player left the game for good).
extern "C" void GameModeResetLink(CModeGame* mode) {
    ResetMessageLog();
    CloseKtieEditor();
    gJoinedWorld.Reset();
    StoreSystemSave(GameModeOnLinkReset);
    mode->mState = 5;
}

extern "C" void GameModeOnLinkReset(int result) {
    u16 id = gLocalPlayer->mId;
    if (NetMsgBegin(0x12F)) {
        NetMsgWriteU16(id);
        NetMsgEnd();
    }
    GameModeEnd(sCurrent, 0xB, 1);
}

extern "C" void GameModeOnDisconnect(void* ctx, int a, u8 lost) {
    GameModeOnNetLost(ctx, lost);
}

extern "C" void GameModeOnNetLost(void* ctx, u8 lost) {
    sCurrent->mLost = 1;
    if (lost) {
        sCurrent->mState = 9;
        if (gLobbyTimerState) {
            StopLobbyTimer();
        }
        EndSpecialFade();
        FadeOutMusic(2000);
    } else {
        GameModeQuit(sCurrent);
    }
}

#endif

// The play mode (asserts the current mode is it).
extern "C" CModeGame* CurrentGameMode() {
    Mode* m = gCurrentMode;
    if (m->mId != 0xB) {
        while (true) {
        }
    }
    return (CModeGame*)m;
}


#ifdef MODULE_ALONE
extern "C" CModeGame* ToGameMode(Mode* m) {
    if (m->mId != 0xB) {
        while (true) {
        }
    }
    return (CModeGame*)m;
}

#endif
