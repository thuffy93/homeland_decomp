// CModeStateWorldIn (client): entering the chosen world. Joins it through
// the master server, connects to its server (trying the other address once
// if the first fails), enters with the player's name and password and
// saves the world as the last one. A name already in use asks for another
// (then whether to use it, or whether to give up). Coming back from a
// zone (no world given) connects straight away.
// GetStatus: 1 in, 2 failed. Placeholder names.
#include "types.h"
#include "game/ModeState.h"
#include "game/CSocket.h"
#include "game/MsConnect.h"
#include "game/NetMsg.h"
#include "game/common.h"

class MenuStack;

extern "C" {
char* strcpy(char* dst, const char* src);
void ClientNetUpdate();
void StartLoadingScreen(int a);
void EndLoadingScreen();
void SetLoadingScreenStyle(int a);
int GetOwnAccountId(); // the player's account
MenuStack* MenuStackForPlayer(int player);
void StoreSystemSave(void (*cb)(int result)); // saves the settings
void OpenKtieEditor(int kind, int port, void (*onChange)(), void (*onDone)(int result), int a, char* text, int c,
                 int d);   // start text entry
void CloseKtieEditorForPort(int port); // end text entry
void SetKtiePredictionEnabled(int a);
const char* GetKtieText();  // the text entered so far
extern u8 gCSocketMS[]; // the master-server socket, a CSocketMS
extern int gLoadingScreenKind;
extern int gPickedFigure;     // the mascot figure picked on the shelf, 0xFF none
extern u16 kHostPort;     // the server's port
extern s16 gKtieWindowX;     // text entry window position
extern s16 gKtieWindowY;
extern u8 gKtieWindowMovable;
extern u8 gKtieLearnsText;
extern u8 gKtieWindowPlaced;
extern char gSavedPlayerName[];  // the player's name in the system save
extern const char* const gMsgChooseNameLetter;
extern const char* const gMsgAskUseThisName;
extern const char* const gMsgAskCancelWorldEntry;
void* __nw__4MenuFUl(unsigned long size); // the menu heap
}

// The menus and frames used here (RelMenu.h/RelFrame.h clash with
// SocketBase.h's Frame).
class MenuStack;
struct MenuPoint {
    MenuPoint(u16 px, u16 py) : x(px), y(py) {}
    MenuPoint(const MenuPoint& other) { *(u32*)this = *(const u32*)&other; }
    u16 x;
    u16 y;
};

class MenuYesNo {
public:
    static void* operator new(unsigned long size) { return __nw__4MenuFUl(size); }
    MenuYesNo(const MenuPoint& pos, void* user, MenuStack* stack, int (*callback)(void* user, int choice), int a,
              const char** texts, u8 b, u8 c);

    /* 0x00 */ u8 m0[0x38];
};

// The UI text frame (main/Frame.h), 0x120 bytes; this unit's Frame is the
// network one, so it only borrows Frame's operator new.
class FrameText {
public:
    static void* operator new(unsigned long size) { return Frame::operator new(size); }
    FrameText(s16 x, s16 y, int cols, const char* text);
    void SetCode(int code) { ((Frame*)this)->SetCode(code); }

    u8 m0[0x120];
};

// The world last entered (main.dol, world_entry.cpp).
class WorldEntry {
public:
    static void FormatName(char* dst, const char* name, const char* suffix);

    void Reset() {
        mName[0] = 0;
        mWorld = -1;
        mOwner[0] = 0;
        mServer = 0;
        mToken = 0;
        mFigure = 0xFF;
        mUnsaved = 0;
    }
    void Set(const char* name, u32 a, const char* owner, u32 server, u32 altServer, u16 token, u8 kind) {
        strcpy(mName, name);
        mWorld = a;
        strcpy(mOwner, owner);
        mServer = server;
        mServerAlt = altServer;
        mToken = token;
        mFigure = kind;
        mUnsaved = 0;
    }

    /* 0x00 */ char mName[0x10];
    /* 0x10 */ u32 mWorld;
    /* 0x14 */ char mOwner[0x10];
    /* 0x24 */ u32 mServer; // the server
    /* 0x28 */ u32 mServerAlt; // its other address
    /* 0x2C */ u16 mToken;
    /* 0x2E */ u8 mFigure;
    /* 0x2F */ u8 mUnsaved;
};
extern WorldEntry gJoinedWorld;

struct NetSettings {
    u8 mId[4];
    u32 mServer;
};
extern NetSettings gDirectIpLogin;

// Joining a world through the master server (WorldJoin.cpp).
class WorldJoin : public MsConnect {
public:
    WorldJoin(SocketBase* socket, ISocketMS* ms);
    void Start(s32 world, u16 token);
    void Update();

    /* 0x90 */ SocketBase* mSocket;
    /* 0x94 */ int mJoinState; // 1 joining, 2 joined, 3 failed
};

// A listed world (CModeStateSelectWorld.cpp).
struct WorldListItem {
    /* 0x00 */ s32 mId;
    /* 0x04 */ u32 mServer;
    /* 0x08 */ char mName[0xE];
    /* 0x16 */ u16 mToken;
    /* 0x18 */ u8 unk18[8];
    /* 0x20 */ char mPassword[0x11];
};

struct EnterReply {
    /* 0x00 */ int mError;
    /* 0x04 */ u32 mWorldId;
    /* 0x08 */ char mOwner[0xD];
    /* 0x15 */ s8 mKnown;
};

class CModeStateWorldIn : public ModeState {
public:
    CModeStateWorldIn(Mode* owner, int world);
    CModeStateWorldIn(Mode* owner);
    virtual void Update();
    virtual void Enter();
    virtual void Exit();
    virtual void Draw();
    virtual int GetStatus();
    void StartJoin();
    void UpdateJoin();
    void Connect();
    void EnterWorld();
    void AskName();
    void TypeName();

    // 0 join, 1 joining, 2 connect, 3 connecting, 4 enter, 5 entering, 6 ask a name, 7 typing, 8 use it?,
    // 9 give up?, 10 saving, 11 in, 12 failed, 13 lost
    /* 0x0C */ int mState;
    /* 0x10 */ u32 mServer;
    /* 0x14 */ s32 mWorld;
    /* 0x18 */ u16 mToken;
    /* 0x1A */ char mName[0xD];
    /* 0x27 */ char mPassword[0x11];
    /* 0x38 */ FrameText* mCaption;
    /* 0x3C */ FrameText* mNameText;
    /* 0x40 */ WorldJoin mJoin;
    /* 0xD8 */ int mTryAlt; // >0: try the other address on failure; <0: back from a zone
};

struct Point : public MenuPoint {
    Point(u16 px, u16 py) : MenuPoint(px, py) {}
};

static MenuPoint sPos = Point(0x50, 0x78);
static CModeStateWorldIn* sCurrent;
static const char* sAskUse[1] = {gMsgAskUseThisName};
static const char* sAskQuit[1] = {gMsgAskCancelWorldEntry};
static const u8 sClosed = 0x40;

static inline CSocketPS* Socket() {
    return &gSocketPS;
}
static inline void CloseFrame(FrameText* t) {
    ((Frame*)t)->mFlags |= sClosed;
}

extern "C" {
void OnWorldConnectResult(void* ctx, int error);
void OnWorldEnterReply(void* ctx, const void* reply);
void OnWorldInDisconnect(void* ctx, int code, u8 lost);
void OnWorldEntrySaved(int result);
void OnWorldNameTyped(int result);
int OnUseWorldNameAnswer(void* user, int choice);
int OnGiveUpWorldInAnswer(void* user, int choice);
}

CModeStateWorldIn::CModeStateWorldIn(Mode* owner, int world)
    : ModeState(2, owner), mJoin((CSocketMS*)gCSocketMS, (CSocketMS*)gCSocketMS) {
    WorldListItem* w = (WorldListItem*)world;
    mTryAlt = 1;
    mServer = w->mServer;
    mWorld = w->mId;
    mToken = w->mToken;
    strcpy(mPassword, w->mPassword);
    mState = 0;
}

CModeStateWorldIn::CModeStateWorldIn(Mode* owner)
    : ModeState(2, owner), mJoin((CSocketMS*)gCSocketMS, (CSocketMS*)gCSocketMS) {
    mTryAlt = -1;
    mServer = gDirectIpLogin.mServer;
    mWorld = -1;
    mToken = 0;
    mState = 2;
}

void CModeStateWorldIn::Enter() {
    sCurrent = this;
    strcpy(mName, gSavedPlayerName);
    mCaption = 0;
    mNameText = 0;
}

void CModeStateWorldIn::Exit() {
    if (mState == 0xC) {
        Socket()->OnError(0);
        gJoinedWorld.Reset();
    }
    if (mCaption) {
        CloseFrame(mCaption);
    }
    if (mNameText) {
        CloseFrame(mNameText);
    }
    Socket()->Unk38();
}

void CModeStateWorldIn::Update() {
    ClientNetUpdate();
    switch ((u32)mState) {
    case 0:
        StartJoin();
        break;
    case 1:
        UpdateJoin();
        break;
    case 2:
        Connect();
        break;
    case 3:
        break;
    case 4:
        EnterWorld();
        break;
    case 5:
        break;
    case 6:
        AskName();
        break;
    case 7:
        TypeName();
        break;
    case 8:
    case 9:
    case 10:
        break;
    }
}

void CModeStateWorldIn::Draw() {}

int CModeStateWorldIn::GetStatus() {
    switch (mState) {
    case 0xB:
        return 1;
    case 0xC:
        return 2;
    }
    return 0;
}

void CModeStateWorldIn::StartJoin() {
    mJoin.Start(mWorld, mToken);
    mState = 1;
}

void CModeStateWorldIn::UpdateJoin() {
    mJoin.Update();
    switch (mJoin.mJoinState) {
    case 2:
        mState = 2;
        mServer = gJoinedWorld.mServer;
        break;
    case 3:
        mState = 0xC;
        break;
    }
}

void CModeStateWorldIn::Connect() {
    if (!gLoadingScreenKind) {
        StartLoadingScreen(7);
    }
    CSocketPS* s = Socket();
    if (mTryAlt > 0) {
        s->ConnectToAlt((int)this, (int)OnWorldConnectResult, mServer, kHostPort);
    } else {
        s->ConnectTo((int)this, (int)OnWorldConnectResult, mServer, kHostPort);
    }
    mState = 3;
}

extern "C" void OnWorldConnectResult(void* ctx, int error) {
    if (error == 0) {
        Socket()->SetDisconnectCallback(sCurrent, (void*)OnWorldInDisconnect);
        gSocketPS.mConnectFlag = 0;
        sCurrent->mState = 4;
    } else if (error != 0 && error >= -0x113 && error <= 0x3ED && sCurrent->mTryAlt > 0) {
        sCurrent->mServer = gJoinedWorld.mServerAlt;
        sCurrent->mTryAlt = 0;
        sCurrent->mState = 2;
    } else {
        sCurrent->mState = 0xC;
    }
}

// The world kind (0-13; 14 is the special one).
static inline int WorldKind() {
    int kind = gPickedFigure;
    if ((u8)kind >= 0xF) {
        while (true) {
        }
    }
    bool ok = false;
    if (kind >= 0 && kind <= 0xD) {
        ok = true;
    }
    if (!ok) {
        while (true) {
        }
    }
    return kind;
}

void CModeStateWorldIn::EnterWorld() {
    int kind = WorldKind();
    if ((u8)kind >= 0xF) {
        while (true) {
        }
    }
    int code = kind == 0xE ? 0x1F3 : kind + 1;
    Socket()->EnterWorld(this, (MsReplyCallback)OnWorldEnterReply, GetOwnAccountId(), mName, code, mWorld, mPassword);
    SetLoadingScreenStyle(2);
    mState = 5;
}

extern "C" void OnWorldEnterReply(void* ctx, const void* reply) {
    Socket()->CloseWaitFrame();
    const EnterReply* r = (const EnterReply*)reply;
    switch (r->mError) {
    case 0: {
        int kind = WorldKind();
        WorldEntry* e = &gJoinedWorld;
        CModeStateWorldIn* st = sCurrent;
        e->Set(st->mName, r->mWorldId, r->mOwner, st->mServer, st->mTryAlt >= 0 ? e->mServerAlt : st->mServer, st->mToken, kind);
        if (r->mKnown) {
            e->mUnsaved = 1;
            sCurrent->mState = 0xB;
        } else {
            e->mUnsaved = 0;
            StoreSystemSave(OnWorldEntrySaved);
            sCurrent->mState = 0xA;
        }
        break;
    }
    default:
        Socket()->OnError(r->mError);
        break;
    }
}

extern "C" void OnWorldInDisconnect(void* ctx, int code, u8 lost) {
    if (lost) {
        sCurrent->mState = 0xD;
        return;
    }
    switch (code) {
    case 0x3F7:
        sCurrent->mState = 6;
        return;
    }
    sCurrent->mState = 0xC;
}

extern "C" void OnWorldEntrySaved(int result) {
    CModeStateWorldIn* st = sCurrent;
    if (st->mState == 0xD) {
        return;
    }
    if (result == 0) {
        if (NetMsgBegin(0x104)) {
            NetMsgEnd();
        }
        sCurrent->mState = 0xB;
    } else {
        st->mState = 0xC;
    }
}

void CModeStateWorldIn::AskName() {
    EndLoadingScreen();
    strcpy(mName, gSavedPlayerName);
    OpenKtieEditor(1, 0, 0, OnWorldNameTyped, 1, 0, -1, 3);
    gKtieLearnsText = 0;
    SetKtiePredictionEnabled(0);
    gKtieWindowX = 0x50;
    gKtieWindowY = 0x50;
    gKtieWindowPlaced = 1;
    gKtieWindowMovable = 0;
    mCaption = new FrameText(0x50, 0x28, 0, gMsgChooseNameLetter);
    mNameText = new FrameText(0x50, 0xC8, 0, mName);
    mState = 7;
}

void CModeStateWorldIn::TypeName() {
    WorldEntry::FormatName(mName, gSavedPlayerName, GetKtieText());
    mNameText->SetCode((int)mName);
}

extern "C" void OnWorldNameTyped(int result) {
    MenuStack* stack = MenuStackForPlayer(0);
    if (result == 2) {
        WorldEntry::FormatName(sCurrent->mName, gSavedPlayerName, GetKtieText());
        new MenuYesNo(sPos, sCurrent, stack, OnUseWorldNameAnswer, 1, sAskUse, 1, 0);
        sCurrent->mState = 8;
    } else {
        new MenuYesNo(sPos, sCurrent, stack, OnGiveUpWorldInAnswer, 1, sAskQuit, 1, 0);
        CloseFrame(sCurrent->mNameText);
        sCurrent->mState = 9;
    }
    CloseFrame(sCurrent->mCaption);
    CloseKtieEditorForPort(0);
}

extern "C" int OnUseWorldNameAnswer(void* user, int choice) {
    if (choice == 1) {
        sCurrent->mState = 2;
    } else {
        sCurrent->mState = 6;
    }
    CloseFrame(sCurrent->mNameText);
    return 1;
}

extern "C" int OnGiveUpWorldInAnswer(void* user, int choice) {
    if (choice == 1) {
        sCurrent->mState = 0xC;
    } else {
        sCurrent->mState = 6;
    }
    return 1;
}
