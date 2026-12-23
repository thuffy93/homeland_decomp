// A client logging in (alone/server StateClientLogin): the server checks
// the client's version, the direct-IP mode and the world, then loads the
// account's player (alone takes the first account player); the player
// rejoins the world, waits for the client to load it (message 0x109) and
// then for a few frames before it becomes playable. Names are
// placeholders.
// NONMATCHING: .data: the original emits the base classes' type names and
// RTTI (TState<Client>, StateClient) before StateClientLogin's; ours puts
// the derived name first. Start (99.9%, both): the login result's
// client and map ids (server) and the 0x1FB block's id (alone) take each other's registers. Each copy
// has an exact form, but not the same one (2026-12-23):
//   server: SendResult(ClientIdOf(mClient), 0, IdOf(mPlayer), ...) with getters returning u16
//           (alone falls to 99.7);
//   alone:  the same getters returning const u16&, and the 0x1FB block sent through an inline
//           taking (u16 id, s8 on) (server falls to 99.8).
// About 240 combinations of getter, parameter and inline forms gave no common one.
// Server Join (96.5%): `this` has only 27 interference neighbours (it needs 29), so the id is
// allocated before it (r31/r30 swap). A getter for mZone adds one; an inline sender or id getter,
// the shared `kind` local of the alone copy and named results add none.
#include "types.h"
#include "game/common.h"
#include "game/HostClient.h"
#include "game/HostMsg.h"
#include "game/SCreature.h"
#include "game/StateS.h"

#define HANG() while (true) {}

extern "C" int sprintf(char* out, const char* fmt, ...);
int HostSay(const char* text, bool a, int b); // alone 0xA07F0 (placeholder)
void HostAddressAccount(Client* c);
void HostAddressParty(SCreature* c);
int DropFramesAtLeast30(int a);
SAccountPlayer* FirstAccountPlayer(); // alone 0xC9C70 (placeholder)

struct GameClock {
    int mTicks;
};
extern GameClock gGameClock;

#ifdef MODULE_SERVER
#define PlayerSetLook fn_4_27040
#define ZoneSendJoin fn_4_5E8B0
#define gHostReady lbl_4_bss_54520
#define LoadAccount fn_4_14A7C
#define AccountInUse fn_4_13508
#define WorldOpen fn_4_14688
#define gDirectIp lbl_804D6DCC
#define gAutoSave lbl_804D6DFD
#define SaveWorld fn_80021BFC
#else
#define PlayerSetLook fn_2_B5D0C
#define ZoneSendJoin fn_2_107AB8
#define gHostReady lbl_2_bss_49BA0
#endif

extern "C" {
int PlayerSetLook(SAccountPlayer* p, u8 look);
void ZoneSendJoin(SZone* zone, SAccountPlayer* player); // (SerLoader_3)
extern s8 gHostReady;
extern int lbl_804D6D48; // the scene
extern s8 lbl_804D6DF7;
extern u8 lbl_804D6DF9;
#ifdef MODULE_SERVER
SAccountPlayer* LoadAccount(u32 account, ClientName* name, int* error);
u8 AccountInUse(u32 account);
int WorldOpen(void);
extern u8 gDirectIp;
extern s8 gAutoSave;
void SaveWorld(int a);
s32 fn_80005F9C(void);
extern int gWorldId;
#endif
}

#ifdef MODULE_SERVER
u8 CanStartList(int id, s16 value);

struct ModeHeader {
    /* 0x0 */ int mId;
};
extern ModeHeader* gCurrentMode;

static inline bool InMode(ModeHeader* mode, int id) {
    return mode ? mode->mId == id : false;
}

static inline int ActionId(SCreature* c) {
    return c->mActionStates.Cur() ? c->mActionStates.Cur()->GetId() : 0;
}
#endif

StateClientLogin::StateClientLogin(Client* client, const LoginInfo* info)
    : mPhase(0), mClient(client), mPlayer(0), mVersion(info->mVersion), mAccount(info->mAccount),
      mName(info->mName), m28(info->m18), m2C(info->m1C), mTimer(0), mBusySent(0) {
#ifndef MODULE_SERVER
    switch (lbl_804D6D48) {
    case 9:
        mAloneStart = 1;
        break;
    case 12:
        mAloneStart = 1;
        break;
    case 11:
        mAloneStart = !lbl_804D6DF7;
        if ((int)lbl_804D6DF9 == 1) {
            mAloneStart = 1;
        }
        break;
    default:
        mAloneStart = 0;
        break;
    }
#endif
}

void StateClientLogin::Enter(Client* client) {}

void StateClientLogin::Update(Client* client) {
    switch (mPhase) {
    case 0:
        Start();
        break;
    case 2:
        Join();
        break;
    case 3:
        Wait();
        break;
    }
}

void StateClientLogin::Exit(Client* client) {}

static inline void SendResult(u16 client, u32 code, u16 player, u32 map) {
    if (BeginHostMsg(0x170)) {
        HostWriteU16(client);
        HostWriteSize(code);
        HostWriteU16(player);
        HostWriteSize(map);
        EndHostMsg();
    }
}

void StateClientLogin::Start() {
    if (!gHostReady) {
        Fail(0x3F2);
        return;
    }
#ifdef MODULE_SERVER
    if ((int)mVersion != (int)gDirectIp) {
        Fail(0x3F1);
        return;
    }
    if (m28 != fn_80005F9C()) {
        Fail(0x3F3);
        return;
    }
    if (AccountInUse(mAccount)) {
        Fail(0x408);
        return;
    }
    if (gWorldId != -1) {
        Fail(0x3FF);
        return;
    }
    int error = 0;
    mPlayer = LoadAccount(mAccount, &mName, &error);
    if (error) {
        Fail(error);
        return;
    }
    if (IsBusy()) {
        if (!mBusySent) {
            mBusySent = 1;
            HostAddressAccount(mClient);
            if (BeginHostMsg(0x175)) {
                EndHostMsg();
            }
        }
        return;
    }
#else
    mPlayer = FirstAccountPlayer();
#endif
    PlayerSetLook(mPlayer, m2C);
    HostAddressAccount(mClient);
    SendResult(mClient->mId, 0, mPlayer->mId, mPlayer->mZone->MapId());
    char buf[0x100];
    sprintf(buf, "%s\x82\xB3\x82\xF1\x82\xAA \x83\x8D\x83\x4F\x83\x43\x83\x93\x82\xB5\x82\xDC\x82\xB5\x82\xBD\x81\x42", &mName);
    HostSay(buf, 0, 0);
#ifdef MODULE_SERVER
    if (WorldOpen() == 0 && gAutoSave) {
        SaveWorld(0);
    }
#endif
    mPlayer->Rejoin();
    mPlayer->mFlags48 |= 2;
    HostAddressParty(mPlayer);
    {
        u16 id = mPlayer->mId;
        if (BeginHostMsg(0x1FB)) {
            HostWriteU16(id);
            HostWriteS8(1);
            EndHostMsg();
        }
    }
    mPhase = 1;
}

void StateClientLogin::Ready() {
    mPhase = 2;
    Join();
}

void StateClientLogin::Join() {
    if (mClient->Room() > 50) {
        HostAddressParty(mPlayer);
        {
            u16 id = mPlayer->mId;
            if (BeginHostMsg(0x1FC)) {
                HostWriteU16(id);
                HostWriteS8(1);
                EndHostMsg();
            }
        }
        mClient->mPlayer = mPlayer;
        mPlayer->SetPending(mClient);
        ZoneSendJoin(mPlayer->mZone, mPlayer);
        HostAddressAccount(mClient);
        if (BeginHostMsg(0x2C2)) {
            EndHostMsg();
        }
#ifdef MODULE_SERVER
        HostAddressAccount(mClient);
        if (BeginHostMsg(0x2C3)) {
            HostWriteU8(0);
            EndHostMsg();
        }
        mTimer = DropFramesAtLeast30(0);
#else
        int kind = 0;
        if (mAloneStart) {
            kind = 11;
        }
        HostAddressAccount(mClient);
        if (BeginHostMsg(0x2C3)) {
            HostWriteU8(kind);
            EndHostMsg();
        }
        mTimer = DropFramesAtLeast30(kind);
#endif
        mPhase = 3;
    }
}

void StateClientLogin::Wait() {
    mTimer -= gGameClock.mTicks;
    if (mTimer <= 0) {
        mPlayer->mFlags48 &= ~2;
        HostAddressAccount(mClient);
        if (BeginHostMsg(0x2C4)) {
            EndHostMsg();
        }
        HostAddressParty(mPlayer);
        {
            u16 id = mPlayer->mId;
            if (BeginHostMsg(0x1FB)) {
                HostWriteU16(id);
                HostWriteS8(0);
                EndHostMsg();
            }
        }
        mPlayer->Nop41C();
#ifndef MODULE_SERVER
        if (mAloneStart) {
            mPlayer->mZone->CallScript("onAloneStart", 0, 0, 1);
            if (lbl_804D6D48 == 11) {
                lbl_804D6DF7 = 1;
            }
        }
#endif
        mClient->mHandler.Change(new (mClient) StateClientNone);
    }
}

void StateClientLogin::OnClose(Client* client) {
    if (mPlayer && (mPlayer->mFlags48 & 2)) {
        *(volatile u8*)&mPlayer->mFlags48 &= ~2;
        mPlayer->CallEscape();
        HostAddressParty(mPlayer);
        u16 id = mPlayer->mId;
        if (BeginHostMsg(0x1FB)) {
            HostWriteU16(id);
            HostWriteS8(0);
            EndHostMsg();
        }
    }
}

void StateClientLogin::Fail(int code) {
    OnClose(mClient);
    HostAddressAccount(mClient);
    if (BeginHostMsg(0x170)) {
        HostWriteU16(0xFFFF);
        HostWriteSize(code);
        HostWriteU16(0xFFFF);
        HostWriteSize(-1);
        EndHostMsg();
    }
    mClient->mHandler.Change(new (mClient) StateClientNone);
}

#ifdef MODULE_SERVER
// The player cannot rejoin yet (it is still busy in the world).
u8 StateClientLogin::IsBusy() {
    ModeHeader* mode = gCurrentMode;
    if (!InMode(mode, 0x11)) {
        return 1;
    }
    if (mPlayer->mFlags48 != 0 || ActionId(mPlayer) == 2 ||
        !(mPlayer->mHp > 0 || mPlayer->mActive49) || mPlayer->AliveStateId() == 3) {
        return 1;
    }
    SZone* zone = mPlayer->mZone;
    if (!zone) {
        HANG();
    }
    if (*(int*)((u8*)zone + 0x524) != 0 || !CanStartList(zone->MapId(), -1)) {
        return 1;
    }
    return 0;
}
#else
// Alone's IsBusy is a stub returning 0; the linker folded
// AliveStateSCreature::GetId (SCreature.cpp's vtable) into it, so it has
// that name. Defined by its mangled name so that this unit does not emit
// AliveStateSCreature's vtable.
extern "C" int GetId__19AliveStateSCreatureFv(void* self) {
    return 0;
}
#endif

int StateClientLogin::GetId() {
    return 2;
}
