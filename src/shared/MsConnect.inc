// MsConnect, shared by client/MsConnect.cpp and server/MsConnect.cpp
// (server: no join path; StartNoAnnounce instead of StartJoin).
#include "types.h"
#include "game/MsConnect.h"

#define HANG() while (true) {}

// The world the player last joined (main.dol 0x8017C660, saved).
struct SavedWorld {
    /* 0x00 */ s8 valid;
    /* 0x01 */ u8 unk1[0xF];
    /* 0x10 */ s32 world;
    /* 0x14 */ char name[0x10];
    /* 0x24 */ u32 ip;
    /* 0x28 */ u32 altIp;
    /* 0x2C */ u16 token;
    /* 0x2E */ u8 figure;
    /* 0x2F */ u8 unsaved;
};

// A pending 0x2007 request (main.dol 0x804D6DC4).
struct Pending2007 {
    s32 a;
    u16 b;
};

// Statistics reported with 0x2011 (main.dol 0x8017C714): a ring of 35
// entries plus three bytes sent with each.
struct StatEntry {
    s32 a;
    s32 b;
};
struct StatRing {
    StatEntry& At(int i) {
        if (i >= count) {
            HANG();
        }
        u32 idx = start + i;
        if (idx >= 35) {
            idx -= 35;
        }
        return entries[idx];
    }
    /* 0x000 */ StatEntry entries[35];
    /* 0x118 */ u32 start;
    /* 0x11C */ s32 count;
};
struct StatLog {
    /* 0x0 */ s8 enabled;
    /* 0x1 */ u8 a;
    /* 0x2 */ u8 b;
    /* 0x3 */ u8 c;
    /* 0x4 */ StatRing ring;
};

// The walk over the ring, as SModeStateWorldClear.cpp (StatRingIter) has it:
// with its destructor the iterator lives on the stack, as in the original.
struct StatIter {
    StatRing* ring;
    int i;

    StatIter(StatRing* r) : ring(r), i(0) {}
    ~StatIter() {}

    bool HasNext() const { return i < ring->count; }
    StatEntry& Get() { return ring->At(i); }
    void Next() {
        if (i < ring->count) {
            i++;
        }
    }
};

// The yes/no question (main.dol MenuYesNo.cpp), as game/RelMenu.h declares it;
// that header's Frame clashes with SocketBase.h's.
class MenuStack;
typedef int (*MenuYesNoCallback)(void* user, int choice);
extern "C" void* __nw__4MenuFUl(u32 size); // Menu's operator new

struct MenuPoint {
    MenuPoint(u16 ax, u16 ay) : x(ax), y(ay) {}
    u16 x;
    u16 y;
};

class MenuYesNo {
public:
    static void* operator new(u32 size) { return __nw__4MenuFUl(size); }
    MenuYesNo(const MenuPoint& pos, void* user, MenuStack* stack, MenuYesNoCallback callback, int a,
              const char** texts, u8 b, u8 c);

    /* 0x00 */ u8 unk0[0x38];
};

extern "C" {
extern s32 gSavedAccountId;          // account ID
extern u8 gDirectIp;           // connecting by a typed-in IP, without the master server
extern SavedWorld gJoinedWorld;
extern u8 gSavedAccountKey[16];       // account key
extern const int gMsgAccessingMatchServer;    // wait frame message
extern const u16 kMasterServerPort;    // master-server port (12417)
extern const char gMasterServerHost[]; // master-server host name
extern const int gMsgWaitingForWorld;
extern Pending2007 gPendingWorldLeave;
extern StatLog gStatLog;
extern s8 gRepeatingWorld;
extern const char* const MS_ANNOUNCE_TITLE;
extern const char* const gMsgVisitedWorldEnded;
extern const char* const gMsgVisitedWorldGone;
extern const char* const gMsgChosenWorldGone;
extern const char* const gMsgWorldSuspended;
extern const char* const gMsgAskWaitForWorld;
extern const char* const gMsgAskRumbleWhenFound;
extern int gPadIdleFrames;
extern const int kMsRequestTimeoutSec;    // request timeout, seconds
s32 GetOwnAccountId();                // saved account ID
int MasterResultToNetError(int result);      // result code -> error code
void ClearPendingRequest(Pending2007* p);
void ClearStatLog(StatLog* log);
void StoreSystemSave(void (*cb)(int));
void ApplyClearRewards(int index, int a, int b, int c, int d); // c, d stored as bytes
MenuStack* MenuStackForPlayer(int player);
void StartPadRumble(int);
void MS_SHOW_MESSAGE(const char* text, int a, const char* title, void* ctx, void (*cb)(MsConnect*));
void MS_SHOW_REWARDS(int a, s32 b, int c, int d, void* ctx, void (*cb)(MsConnect*));
s64 OSGetTime();
char* strcpy(char* dst, const char* src); // strcpy
void* memset(void* p, int c, u32 n);
void* memcpy(void* dst, const void* src, u32 n);
int sprintf(char* buf, const char* fmt, ...);
}

#define OS_TIMER_CLOCK (*(u32*)0x800000F8 / 4)
#define OSTicksToMilliseconds(ticks) ((ticks) / (OS_TIMER_CLOCK / 1000))

extern const u8 kFrameClosed;
const u8 kFrameClosed = 0x40;

static inline int IsDirectIPMode() {
    return gDirectIp;
}

static MenuPoint sDialogPos(100, 200);
static char sLoginText1[0x101];
static char sLoginText2[0x101];
static MsConnect* sCurrent;
static char sMessage[0x100];
static char sConfirmText[0x100];
static const char* sConfirmTextPtr;
static char sConfirmText2[0x100];
static const char* sConfirmText2Ptr;

void MsConnect::Init(SocketBase* socket, ISocketMS* ms) {
    mSocket = socket;
    mMs = ms;
    mStartCtx = 0;
    mStartCb = 0;
    mErrorFrame = 0;
}

void MsConnect::Reset() {
    mState = 0;
    mPrevState = 0;
    mFailed = 1;
    mLogin = 0;
    mSaved = 0;
    mKeepWaitFrame = 0;
    mTimer = 0;
    memset(&mJoinReply, 0, sizeof(mJoinReply));
    mJoinReply.result = 1;
    memset(&m2012Reply, 0, sizeof(m2012Reply));
    m2012Reply.result = 0x14;
    mStartTime = 0;
    mJoinResult = -1;
    if (gJoinedWorld.valid) {
        strcpy(mWorldName, gJoinedWorld.name);
    } else {
        mWorldName[0] = 0;
    }
    mStatus = 0;
    sLoginText1[0] = 0;
    sLoginText2[0] = 0;
    mCtx = 0;
    mCb = 0;
    if (mErrorFrame) {
        mErrorFrame->mFlags |= kFrameClosed;
        mErrorFrame = 0;
    }
    mJoin = 0;
    mWorld = 0;
    mToken = 0;
    mShowAnnounce = 1;
}

void MsConnect::Start(void* ctx, void (*cb)(void*, int), const s8 login) {
    s32 account = gSavedAccountId;
    s32 saved = GetOwnAccountId();
    if (saved != account) {
        HANG();
    }
    if (IsDirectIPMode() != 0) {
        HANG();
    }
    Reset();
    mCtx = ctx;
    mCb = cb;
    mStartCtx = ctx;
    mStartCb = cb;
    mLogin = login;
    mState = 1;
    mPrevState = 0;
}

#ifdef MODULE_SERVER
// As Start, without the login announcement (the host).
void MsConnect::StartNoAnnounce(void* ctx, void (*cb)(void*, int), const s8 login) {
    s32 account = gSavedAccountId;
    s32 saved = GetOwnAccountId();
    if (saved != account) {
        HANG();
    }
    if (IsDirectIPMode() != 0) {
        HANG();
    }
    Reset();
    mCtx = ctx;
    mCb = cb;
    mStartCtx = ctx;
    mStartCb = cb;
    mLogin = login;
    mState = 1;
    mPrevState = 0;
    mShowAnnounce = 0;
}
#else
void MsConnect::StartJoin(void* ctx, void (*cb)(void*, int), s32 world, u16 token) {
    s32 account = gSavedAccountId;
    s32 saved = GetOwnAccountId();
    if (saved != account) {
        HANG();
    }
    if (IsDirectIPMode() != 0) {
        HANG();
    }
    Reset();
    mCtx = ctx;
    mCb = cb;
    mStartCtx = ctx;
    mStartCb = cb;
    mLogin = 1;
    mJoin = 1;
    mWorld = world;
    mToken = token;
    mState = 1;
    mPrevState = 0;
}
#endif

void MsConnect::Update() {
    int state;
    do {
        state = mState;
        switch (state) {
        case 1:
            StateShowWait();
            break;
        case 2:
            StateWait();
            break;
        case 3:
            StateConnect();
            break;
        case 6:
            StateDisconnect();
            break;
        case 7:
            StateWaitDisconnect();
            break;
        case 8:
            StateReconnect();
            break;
        case 10:
            StateLogin();
            break;
        case 12:
            StateLoginNew();
            break;
        case 29:
            StateConfirm();
            break;
        case 31:
            StateConfirm2();
            break;
        case 34:
            mErrorFrame = new FrameNetWait(this, (void (*)(void*))OnErrorClosed, gMsgWaitingForWorld);
            StateRejoin();
            break;
        case 35:
            StateRejoin();
            break;
        case 37:
            StateErrorWait();
            break;
        case 14:
            StateIdle();
            break;
        case 15:
            StateJoin();
            break;
        case 18:
            State2007();
            break;
        case 20:
            State2011();
            break;
        case 22:
            StateCloseWait();
            break;
        case 24:
            StateAnnounce();
            break;
        case 26:
            StateMessage();
            break;
        case 38:
            StateGuidance();
            break;
        case 40:
            StateRelogin();
            break;
        case 42:
            StateWaitPing();
            break;
        }
    } while (mState != state);
}

void MsConnect::StateShowWait() {
    mSocket->ShowWaitFrame(gMsgAccessingMatchServer);
    mTimer = 30;
    mState = 2;
}

void MsConnect::StateWait() {
    if (--mTimer <= 0) {
        mState = 3;
    }
}

void MsConnect::StateConnect() {
    u16 port = kMasterServerPort;
    mSocket->Connect((int)this, (int)OnConnected, gMasterServerHost, port);
    mState = 4;
}

void MsConnect::OnConnected(MsConnect* self, int result) {
    if (result == 0) {
        self->mSocket->SetDisconnectCallback(self, (void*)OnDisconnected);
        self->mMs->GetMatchingServer(self, (MsReplyCallback)OnMatchingServer);
        self->mState = 5;
    } else {
        self->Finish(1);
    }
}

void MsConnect::OnMatchingServer(MsConnect* self, const MsMatchReplyData* reply) {
    if (reply->result == 0) {
        self->unk10 = reply->result;
        self->mServerIp = reply->ip;
        self->mServerPort = reply->port;
        self->mState = 6;
    } else {
        self->mSocket->OnError(MasterResultToNetError(reply->result));
    }
}

void MsConnect::StateDisconnect() {
    mSocket->OnError(0);
    mState = 7;
}

void MsConnect::StateWaitDisconnect() {
    if (!mSocket->Unk10()) {
        mState = 8;
    }
}

void MsConnect::StateReconnect() {
    mSocket->ConnectTo((int)this, (int)OnReconnected, mServerIp, mServerPort);
    mState = 9;
}

void MsConnect::OnReconnected(MsConnect* self, int result) {
    if (result == 0) {
        self->mSocket->SetDisconnectCallback(self, (void*)OnDisconnected);
        if (self->mLogin) {
            self->mState = 10;
        } else {
            self->mState = 40;
        }
    } else {
        self->Finish(1);
    }
}

void MsConnect::StateLogin() {
    mMs->Login(this, (MsReplyCallback)OnLogin, GetOwnAccountId(), gSavedAccountKey, 1);
    mState = 11;
}

void MsConnect::StateLoginNew() {
    mMs->Login(this, (MsReplyCallback)OnLogin, -1, gSavedAccountKey, 0);
    mState = 13;
}

// The original reloads reply->result for the error path instead of keeping
// the switch value: common subexpressions are off here.
#pragma push
#pragma opt_common_subs off
void MsConnect::OnLogin(MsConnect* self, const MsLoginReplyData* reply) {
    switch (reply->result) {
    case 0:
        self->mSaved = 1;
        s32 saved = GetOwnAccountId();
        if (saved != reply->account) {
            gSavedAccountId = reply->account;
            memcpy(gSavedAccountKey, reply->key, 0x10);
        }
        if (!self->mJoin) {
            self->mStatus = reply->status;
            strcpy(sLoginText1, reply->text1);
        } else {
            self->mStatus = 0;
            sLoginText1[0] = 0;
        }
        self->mState = 14;
        break;
    case 3:
        if (self->mState == 11) {
            self->mState = 12;
            break;
        }
        goto error;
    case 21:
        self->mStatus = 3;
        strcpy(sLoginText2, reply->text2);
        strcpy(sLoginText1, reply->text1);
        self->mState = 14;
        break;
    case 23:
        self->mStatus = 4;
        strcpy(sLoginText2, reply->text2);
        strcpy(sLoginText1, reply->text1);
        self->mState = 14;
        break;
    default:
    error:
        self->mSocket->OnError(MasterResultToNetError(reply->result));
        break;
    }
}
#pragma pop

void MsConnect::StateIdle() {
    switch (mPrevState) {
    case 0:
        mSocket->ClearDisconnectCallback();
        mSocket->SetDisconnectCallback(this, (void*)OnDisconnectReset);
        if (mStatus == 3 || mStatus == 1) {
            mFailed = 0;
        } else {
            mFailed = 1;
        }
        mState = 15;
        break;
    case 15:
        mState = 18;
        break;
    case 18:
        mState = 20;
        break;
    case 20:
        mState = 22;
        break;
    case 22:
        mState = 24;
        break;
    case 24:
        mState = 26;
        break;
    case 26:
        mSocket->OnError(0);
        mState = 38;
        break;
    case 38:
        if (mFailed) {
            Finish(0);
        } else {
            Finish(1);
        }
        return;
    }
    if (!mSocket->IsConnected() || mStatus == 1 || mStatus == 3) {
        switch (mState) {
        case 15:
        case 18:
        case 20:
            mState = 22;
            break;
        }
    }
    mPrevState = mState;
}

void MsConnect::OnDisconnectReset(MsConnect* self, int code, u8 flag) {
    if (flag) {
        self->mState = 43;
    } else {
        self->mState = 22;
        self->mFailed = 0;
    }
}

#ifdef MODULE_SERVER
void MsConnect::StateJoin() {
    mState = 14; // the host joins no world
}
#else
void MsConnect::StateJoin() {
    if (!mJoin) {
        const SavedWorld* saved = &gJoinedWorld;
        if (!saved->valid) {
            mState = 14;
        } else {
            mMs->JoinWorld(this, (MsReplyCallback)OnJoin, saved->world, saved->token);
            mState = 16;
        }
    } else {
        mMs->JoinWorld(this, (MsReplyCallback)OnJoin, mWorld, mToken);
        mState = 16;
    }
}

void MsConnect::OnJoin(MsConnect* self, const MsJoinReplyData* reply) {
    self->mJoinReply = *reply;
    SavedWorld* saved = &gJoinedWorld;
    switch (reply->result) {
    case 0:
        self->mJoinResult = 0;
        saved->ip = reply->ip;
        saved->altIp = reply->altIp;
        self->mState = 14;
        break;
    case 12: // 0x0C: this Homeland is stopped (error 21040)
        self->mJoinResult = 3;
        self->mState = 14;
        break;
    default:
        self->mJoinResult = 2;
        if (!self->mJoin && saved) {
            saved->valid = 0;
            saved->world = -1;
            saved->name[0] = 0;
            saved->ip = 0;
            saved->token = 0;
            saved->figure = 0xFF;
            saved->unsaved = 0;
        }
        self->mSaved = 1;
        self->mMs->Request2012(self, (MsReplyCallback)On2012);
        self->mState = 17;
        break;
    }
}

void MsConnect::On2012(MsConnect* self, const Ms2012ReplyData* reply) {
    self->m2012Reply = *reply;
    if (reply->result == 0) {
        self->mJoinResult = 1;
        ApplyClearRewards(2, reply->b, reply->c, reply->d, reply->e);
    }
    self->mState = 14;
}
#endif

void MsConnect::State2007() {
    const Pending2007* p = &gPendingWorldLeave;
    if (p->a == -1) {
        mState = 14;
    } else {
        mMs->Request2007(this, (MsResultCallback)On2007, GetOwnAccountId(), p->a, p->b);
        mState = 19;
    }
}

void MsConnect::On2007(MsConnect* self, int result) {
    ClearPendingRequest(&gPendingWorldLeave);
    self->mSaved = 1;
    self->mState = 14;
}

void MsConnect::State2011() {
    StatLog* log = &gStatLog;
    if (!log->enabled) {
        mState = 14;
    } else {
        for (StatIter it(&log->ring); it.HasNext(); it.Next()) {
            StatEntry& e = it.Get();
            mMs->Request2011(e.a, log->a, e.b, log->b, log->c);
        }
        mMs->Request2005(this, (MsResultCallback)On2005, 1);
        mState = 21;
    }
}

void MsConnect::On2005(MsConnect* self, int result) {
    ClearStatLog(&gStatLog);
    self->mSaved = 1;
    self->mState = 14;
}

void MsConnect::StateCloseWait() {
    mSocket->CloseWaitFrame();
    if (!mSaved) {
        mState = 14;
    } else {
        StoreSystemSave(OnSaveDone);
        mState = 23;
        sCurrent = this;
    }
}

void MsConnect::OnSaveDone(int result) {
    if (sCurrent->mState != 43) {
        if (result == 0) {
            sCurrent->mSaved = 0;
            sCurrent->mState = 14;
        } else {
            sCurrent->Finish(1);
        }
    }
}

void MsConnect::StateAnnounce() {
    if (mStatus == 0) {
        mState = 14;
    } else if ((gRepeatingWorld && mStatus == 2) || !mShowAnnounce) {
        mState = 14;
    } else {
        if (sLoginText2[0]) {
            MS_SHOW_MESSAGE(sLoginText2, 0, MS_ANNOUNCE_TITLE, this, OnAnnounceClosed);
        } else {
            MS_SHOW_MESSAGE(sLoginText1, 0, MS_ANNOUNCE_TITLE, this, OnAnnounceClosed2);
        }
        mState = 25;
    }
}

void MsConnect::OnAnnounceClosed(MsConnect* self) {
    sLoginText2[0] = 0;
    if (!sLoginText1[0]) {
        self->mState = 14;
    } else {
        self->mState = 24;
    }
}

void MsConnect::OnAnnounceClosed2(MsConnect* self) {
    self->mState = 14;
}

#ifdef MODULE_SERVER
void MsConnect::StateMessage() {
    if (!mJoin && !mWorldName[0]) {
        mState = 14;
        return;
    }
    const char* fmt = 0;
    if (!mJoin) {
        if (mJoinResult == 1) {
            fmt = gMsgVisitedWorldEnded;
        } else if (mJoinResult == 2) {
            fmt = gMsgVisitedWorldGone;
        }
    } else if (mJoinResult == 2) {
        fmt = gMsgChosenWorldGone;
    }
    if (fmt) {
        if (!mJoin) {
            sprintf(sMessage, fmt, mWorldName);
        } else {
            sprintf(sMessage, fmt);
        }
        MS_SHOW_MESSAGE(sMessage, 0, 0, this, OnMessageClosed);
        mState = 27;
    } else {
        mState = 14;
    }
}
#else
void MsConnect::StateMessage() {
    if (!mJoin && !mWorldName[0]) {
        mState = 14;
        return;
    }
    const char* fmt = 0;
    if (!mJoin) {
        if (mJoinResult == 1) {
            fmt = gMsgVisitedWorldEnded;
        } else if (mJoinResult == 2) {
            fmt = gMsgVisitedWorldGone;
        }
    } else if (mJoinResult == 2) {
        fmt = gMsgChosenWorldGone;
    }
    u8 confirm = 0;
    if (mJoinResult == 3) {
        if (!mWorldName[0]) {
            mJoinResult = 2;
            fmt = gMsgChosenWorldGone;
        } else {
            confirm = 1;
            fmt = gMsgWorldSuspended;
        }
    }
    if (fmt) {
        mFailed = 0;
    }
    if (fmt) {
        if (!mJoin) {
            sprintf(sMessage, fmt, mWorldName);
        } else {
            sprintf(sMessage, fmt);
        }
        if (!confirm) {
            MS_SHOW_MESSAGE(sMessage, 0, 0, this, OnMessageClosed);
            mState = 27;
        } else {
            MS_SHOW_MESSAGE(sMessage, 0, 0, this, OnMessageClosed2);
            mState = 28;
        }
    } else {
        mState = 14;
    }
}
#endif

void MsConnect::StateConfirm() {
    MenuStack* stack = MenuStackForPlayer(0);
    strcpy(sConfirmText, gMsgAskWaitForWorld);
    sConfirmTextPtr = sConfirmText;
    new MenuYesNo(sDialogPos, this, stack, (MenuYesNoCallback)OnConfirm, 1, &sConfirmTextPtr, 1, 0);
    mState = 30;
}

void MsConnect::OnMessageClosed(MsConnect* self) {
    self->mState = 14;
}

#ifndef MODULE_SERVER
void MsConnect::OnMessageClosed2(MsConnect* self) {
    self->mState = 29;
}
#endif

int MsConnect::OnConfirm(MsConnect* self, int choice) {
    if (choice == 1) {
        self->mState = 31;
    } else {
        self->mSocket->OnError(0);
        self->mFailed = 0;
        self->mPrevState = 26;
        self->mState = 14;
    }
    return 1;
}

void MsConnect::StateConfirm2() {
    MenuStack* stack = MenuStackForPlayer(0);
    strcpy(sConfirmText2, gMsgAskRumbleWhenFound);
    sConfirmText2Ptr = sConfirmText2;
    new MenuYesNo(sDialogPos, this, stack, (MenuYesNoCallback)OnConfirm2, 1, &sConfirmText2Ptr, 1, 0);
    mState = 32;
}

int MsConnect::OnConfirm2(MsConnect* self, int choice) {
    if (choice == 1) {
        self->mDisconnectOnError = 1;
    } else {
        self->mDisconnectOnError = 0;
    }
    self->mState = 34;
    return 1;
}

void MsConnect::OnErrorClosed(MsConnect* self) {
    self->mErrorFrame = 0;
    self->mSocket->OnError(0);
    self->mFailed = 0;
    self->mPrevState = 26;
    self->mState = 14;
    gPadIdleFrames = 0;
}

void MsConnect::StateRejoin() {
    const SavedWorld* saved = &gJoinedWorld;
    mMs->JoinWorld(this, (MsReplyCallback)OnRejoin, saved->world, saved->token);
    mState = 36;
}

void MsConnect::OnRejoin(MsConnect* self, const MsJoinReplyData* reply) {
    switch (reply->result) {
    case 0:
        if (self->mErrorFrame) {
            self->mErrorFrame->mFlags |= kFrameClosed;
            self->mErrorFrame = 0;
        }
        if (self->mDisconnectOnError) {
            StartPadRumble(0);
        }
        gPadIdleFrames = 0;
        self->mSocket->OnError(0);
        self->Reset();
        self->mCtx = self->mStartCtx;
        self->mCb = self->mStartCb;
        self->mState = 1;
        self->mPrevState = 0;
        break;
    case 12:
        self->mErrorTimer = 0;
        self->mState = 37;
        break;
    default:
        if (self->mDisconnectOnError) {
            StartPadRumble(0);
        }
        self->mSocket->OnError(0);
        self->Reset();
        self->mCtx = self->mStartCtx;
        self->mCb = self->mStartCb;
        self->mLogin = 1;
        self->mState = 1;
        self->mPrevState = 0;
        break;
    }
}

void MsConnect::StateErrorWait() {
    mErrorTimer++;
    if (mErrorTimer == 900) {
        mState = 35;
    }
}

void MsConnect::StateGuidance() {
    if (mJoinReply.result != 13 || m2012Reply.result != 0) {
        mState = 14;
    } else {
        MS_SHOW_REWARDS(m2012Reply.b, m2012Reply.c, m2012Reply.d, m2012Reply.e, this, OnGuidanceClosed);
        mState = 39;
    }
}

void MsConnect::OnGuidanceClosed(MsConnect* self) {
    self->mState = 14;
}

void MsConnect::StateRelogin() {
    mMs->Login(this, (MsReplyCallback)OnRelogin, GetOwnAccountId(), gSavedAccountKey, 1);
    mState = 41;
}

// As OnLogin: common subexpressions off, so the error path reloads the result.
#pragma push
#pragma opt_common_subs off
void MsConnect::OnRelogin(MsConnect* self, const MsLoginReplyData* reply) {
    int result = reply->result;
    if (result == 0 && reply->status == 1) {
        self->mSocket->OnError(0x419);
    } else if (result == 0 || result == 23) {
#ifdef MODULE_SERVER
        // The server waits for the ping (StateWaitPing) before finishing.
        self->mState = 42;
        self->mStartTime = OSGetTime();
#else
        self->Finish(0);
#endif
    } else {
        self->mSocket->OnError(MasterResultToNetError(reply->result));
    }
}
#pragma pop

void MsConnect::StateWaitPing() {
    if (mMs->Unk24()) {
        Finish(0);
    } else {
        s32 start = (s32)mStartTime;
        if ((s32)OSTicksToMilliseconds((s32)OSGetTime() - start) >= kMsRequestTimeoutSec * 1000) {
            mSocket->OnError(0x41A);
        }
    }
}

void MsConnect::Finish(int result) {
    mSocket->ClearDisconnectCallback();
    if (!mKeepWaitFrame) {
        mSocket->CloseWaitFrame();
    }
    mCb(mCtx, result);
    Reset();
}

void MsConnect::OnDisconnected(MsConnect* self, int code, u8 flag) {
    if (flag) {
        self->mState = 43;
    } else {
        self->Finish(1);
    }
}
