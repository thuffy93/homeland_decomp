// A connected client's record (alone/server StateClientNone): its
// allocation in the client pool, its state machine (TState<Client>'s base
// virtuals are here), the network queue figures, the per-frame update (the
// server also times clients out and keeps per-connection statistics), the
// messages a client may send before it has logged in, the switches between
// its login steps, closing it, its 0x108-0x10C message handlers and the
// idle state StateClientNone. Names are placeholders.
// NONMATCHING (server only): Close (96%): `this` has 29 interference
// neighbours (the log line's stack buffer adds r1), so it is allocated
// before the state pointer and the two swap r30/r31.
#include "types.h"
#include "game/common.h"
#include "game/HostClient.h"
#include "game/HostMsg.h"
#include "game/ObjArray.h"
#include "game/SCreature.h"
#include "game/ModeState.h"

#define HANG() while (true) {}

// (dolphin/os.h pulls in stdio.)
extern "C" s64 OSGetTime(void);
#define OS_TIMER_CLOCK (*(u32*)0x800000F8 / 4)
#define OSTicksToMilliseconds(ticks) ((ticks) / (OS_TIMER_CLOCK / 1000))

extern "C" int sprintf(char* out, const char* fmt, ...);
int HostSay(const char* text, bool a, int b); // alone 0xA07F0 (placeholder)
void MarkArrived(SCreature* c);
void MarkReady(SCreature* c);

extern ObjArray gClientRecords;
extern void* gClientsActive; // the network connection set

// The connection set's figures for one client (alone: the local link;
// server: the socket).
#ifdef MODULE_SERVER
#define NetQueued fn_4_EAB98
#define NetCapacity fn_4_EAC2C
#define NetDisconnect fn_4_EB34C
#define NetAddress fn_4_EB29C
#define ClientStatsFor ClientDelayLogFor
#define gClientTimeout lbl_804D9578
#define gClientLateMs lbl_804D9574
#define ClientMode Get__9SModeGameFv
#define ModeOnMsg10B OnPlayerGone__20SModeStateWorldClearFPv
#define ModeOnMsg10C OnClientDone__20SModeStateWorldClearFPv
#else
#define NetQueued fn_2_1B5C0
#define NetCapacity fn_2_1B598
#endif

extern "C" {
u32 NetQueued(void* net, u16 id, int a);
u32 NetCapacity(void* net, u16 id, int a);
u8 fn_80005C64(void);
#ifdef MODULE_SERVER
void NetDisconnect(void* net, u16 id);
void NetAddress(void* net, u16 id, u32* a, u32* b);
ClientStats* ClientStatsFor(u32 account);
extern int gClientTimeout;
extern int gClientLateMs;
void* ClientMode(void);
void ModeOnMsg10B(void* mode, void* msg);
void ModeOnMsg10C(void* mode, void* msg);
#endif
}
void HostAddressAccount(Client* c);

// Before its player has joined, a client may only send these.
static const u16 sAllowed[] = {0x107, 0x108, 0x109, 0x10A, 0x112, 0x12F, 0x130, 0x140, 0xFFFF};

void* Client::operator new(u32 size, int id) {
    void* p = gClientRecords.AllocAt(size, id);
    if (!p) {
        HANG();
    }
    return p;
}

static inline ObjArray* Records() {
    return &gClientRecords;
}

void Client::operator delete(void* p) {
    Records()->Free(gClientRecords.IndexOf(p));
}

Client::Client() {
    mId = gClientRecords.IndexOf(this);
    mPlayer = 0;
    mGone = 0;
    mHandler.mOwner = this;
    mHandler.mState = 0;
    mHandler.Change(new (this) StateClientNone);
    mTime = OSGetTime();
    if (fn_80005C64()) {
        return;
    }
#ifdef MODULE_SERVER
    NetAddress(gClientsActive, mId, &mAC, &mB0);
    mStats = 0;
#endif
}

template <>
void TState<Client>::Enter(Client* client) {}

template <>
void TState<Client>::Exit(Client* client) {}

Client::~Client() {
    if (mHandler.mState) {
        mHandler.mState->Exit(mHandler.mOwner);
    }
    mHandler.mState = 0;
}

u32 ClientQueued(Client* client) {
    return NetQueued(gClientsActive, client->mId, 0);
}

u8 Client::Room() {
    void* net = (void*)gClientsActive;
    f32 capacity = NetCapacity(net, mId, 0);
    f32 queued = NetQueued(net, mId, 0);
    return 100.0f * (queued / capacity);
}

#ifdef MODULE_SERVER
u32 Client::Elapsed() {
    u32 then = mTime;
    return OSTicksToMilliseconds((u32)OSGetTime() - then);
}

int Client::Ping(u8* late) {
    int ms = Elapsed();
    if (ms >= gClientLateMs * 1000 + 1000) {
        *late = 1;
    } else {
        *late = 0;
    }
    return ms;
}
#endif

void Client::Update() {
    if (CheckTimeout() && CheckGone()) {
        if (mHandler.mState) {
            mHandler.mState->Update(mHandler.mOwner);
        }
#ifdef MODULE_SERVER
        UpdateStats();
#endif
    }
}

template <>
void TState<Client>::Update(Client* client) {}

u8 Client::CheckTimeout() {
#ifdef MODULE_SERVER
    void* net = gClientsActive;
    s64 time = mTime;
    if (time != 0) {
        if ((int)OSTicksToMilliseconds((u32)OSGetTime() - (u32)time) >= gClientTimeout * 1000) {
            NetDisconnect(net, mId);
            return 0;
        }
    }
#endif
    return 1;
}

u8 Client::CheckGone() {
#ifdef MODULE_SERVER
    void* net = gClientsActive;
    if (mGone) {
        NetDisconnect(net, mId);
        return 0;
    }
#else
    if (mGone) {
        HANG();
    }
#endif
    return 1;
}

static void ClientRefused(Client* client, int id);

u8 ClientMayReceive(Client* client, int id) {
    if (client->mPlayer && (client->mPlayer->mFlags48 & 1)) {
        for (int i = 0; i < 8; i++) {
            if ((u16)id == sAllowed[i]) {
                return 1;
            }
        }
        ClientRefused(client, id);
        return 0;
    }
    return 1;
}

#ifdef MODULE_SERVER
void Client::UpdateStats() {
    if (mStats) {
        u8 late;
        mStats->mPing = Ping(&late);
        if (late) {
            if (!mStats->mLate) {
                mStats->mLateCount++;
                mStats->mLate = 1;
            }
        } else {
            mStats->mLate = 0;
        }
        if (mStats->mPing > mStats->mMaxPing) {
            mStats->mMaxPing = mStats->mPing;
        }
        mStats->mQueued = ClientQueued(this);
        mStats->mRoom = Room();
        if (mStats->mRoom < mStats->mMinRoom) {
            mStats->mMinRoom = Room();
        }
        if (mStats->mRoom < 30) {
            mStats->mTightCount++;
        }
    }
}
#endif

static void ClientRefused(Client* client, int id) {}

void Client::SetA(int value) {
#ifdef MODULE_SERVER
    if (State()->GetId() != 0) {
        HANG();
    }
    mHandler.Change(new (this) StateClientCreateAccount(this, (const CreateAccountInfo*)value));
#else
    HANG();
#endif
}

void Client::SetB(int value) {
#ifdef MODULE_SERVER
    StateClient* s = State();
    if (s->GetId() != 1) {
        HANG();
    }
    ((StateClientCreateAccount*)s)->Confirm();
#else
    HANG();
#endif
}

void Client::SetC(LoginInfo* info) {
    if (State()->GetId() != 0) {
        HANG();
    }
    mHandler.Change(new (this) StateClientLogin(this, info));
#ifdef MODULE_SERVER
    mStats = ClientStatsFor(info->mAccount);
#endif
}

#ifdef MODULE_SERVER
static inline void LogOut(SAccountPlayer* player) {
    char buf[0x100];
    sprintf(buf, "%s\x82\xB3\x82\xF1\x82\xAA \x83\x8D\x83\x4F\x83\x41\x83\x45\x83\x67\x82\xB5\x82\xDC\x82\xB5\x82\xBD\x81\x42", ((SCreature*)player)->GetName());
    HostSay(buf, 0, 0);
}
#endif

void Client::Close() {
    StateClient* s = State();
    if (s->GetId() != 0) {
        s->OnClose(this);
        mHandler.Change(new (this) StateClientNone);
    }
    if (mPlayer) {
#ifdef MODULE_SERVER
        char buf[0x100];
        sprintf(buf, "%s\x82\xB3\x82\xF1\x82\xAA \x83\x8D\x83\x4F\x83\x41\x83\x45\x83\x67\x82\xB5\x82\xDC\x82\xB5\x82\xBD\x81\x42", ((SCreature*)mPlayer)->GetName());
        HostSay(buf, 0, 0);
#endif
        mPlayer->ClearPending();
        mPlayer = 0;
    }
    delete this;
}

// 0x108: a keep-alive.
void ClientOnMsg108(Client* client, void* msg) {
    client->mTime = OSGetTime();
    HostAddressAccount(client);
    if (BeginHostMsg(0x16E)) {
        EndHostMsg();
    }
}

// 0x109: the client has loaded the world.
void ClientOnMsg109(Client* client, void* msg) {
    StateClient* s = client->State();
    if (s->GetId() == 2) {
        ((StateClientLogin*)s)->Ready();
    } else if (client->mPlayer) {
        MarkArrived((SCreature*)client->mPlayer);
    }
}

// 0x10A: the client's player is ready.
void ClientOnMsg10A(Client* client, void* msg) {
    if (client->mPlayer) {
        MarkReady((SCreature*)client->mPlayer);
    }
}

void ClientOnMsg10B(Client* client, void* msg) {
#ifdef MODULE_SERVER
    void* mode = ModeState::GetIfId((ModeState**)((u8*)ClientMode() + 4), 10);
    if (mode) {
        ModeOnMsg10B(mode, msg);
    }
#endif
}

void ClientOnMsg10C(Client* client, void* msg) {
#ifdef MODULE_SERVER
    void* mode = ModeState::GetIfId((ModeState**)((u8*)ClientMode() + 4), 10);
    if (mode) {
        ModeOnMsg10C(mode, msg);
    }
#endif
}

void StateClientNone::Enter(Client* client) {}

void StateClientNone::Update(Client* client) {}

void StateClientNone::Exit(Client* client) {}

int StateClientNone::GetId() {
    return 0;
}

void StateClientNone::OnClose(Client* client) {}
