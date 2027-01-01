// A client making a new account (server only): the server checks the
// client's version, the world's password and the host, makes the account's
// player and puts it in the world's starting zone (the god zone while the
// world is being made, where it is confirmed at once). Names are
// placeholders.
#include "types.h"
#include "game/common.h"
#include "game/HostClient.h"
#include "game/HostMsg.h"
#include "game/SCreature.h"

#define HANG() while (true) {}

extern "C" int strcmp(const char* a, const char* b);
void HostAddressAccount(Client* c);
u8 CanStartList(int id, s16 value);
void StartList4(SZone* zone, int obj, int kind, int d);
void AddToListHere(SCreature* c, u16 v, f32 f);
void CommitList();
bool Host13508(int account);    // (Host0A00F8.cpp)
int Host13430();                // (Host0A00F8.cpp)

struct WorldRecord {
    u8 unk0[2];
    char mPassword[1];
};

struct ModeHeader {
    /* 0x0 */ int mId;
};
extern ModeHeader* gCurrentMode;

#define AccountInUse Host13508
#define ClientMode Get__9SModeGameFv
#define ZoneById FindZoneOfMap

extern "C" {
extern s8 gHostReady;
extern u8 gDirectIp;
extern WorldRecord gHostedWorld; // the world record
extern char gSavedPlayerName[];       // the player's name in the system save
extern u8 sSaveFlags;
extern int gWorldEndPhase;       // the world's end, a step 0-13
extern int gWorldId;
s32 GetOwnAccountId(void);
int CheckAccountCanJoin(u32 account, ClientName* name);
SAccountPlayer* CreateAccountPlayer(u16 a, int* b, u32 account, ClientName* name);
void GetWorldStartEntry(ZoneEntry* exit);
u8* ClientMode(void);
SZone* ZoneById(int map);
}

static inline bool InMode(ModeHeader* mode, int id) {
    return mode ? mode->mId == id : false;
}

static inline void SendResult(int code, s8 god) {
    char* host = gSavedPlayerName;
    s32 check = GetOwnAccountId();
    if (BeginHostMsg(0x16F)) {
        HostWriteSize(code);
        HostWriteSize(check);
        HostWriteData(host, 0xD);
        HostWriteS8(god);
        EndHostMsg();
    }
}

StateClientCreateAccount::StateClientCreateAccount(Client* client, const CreateAccountInfo* info)
    : mPhase(0), mClient(client), mPlayer(0), mVersion(info->mVersion),
      mAccount(info->mAccount), mName(info->mName),
      mKind(info->mKind), mLook(info->mLook),
      mHostAccount(info->mHostAccount), mPassword(info->mPassword) {}

void StateClientCreateAccount::Enter(Client* client) {}

void StateClientCreateAccount::Exit(Client* client) {}

void StateClientCreateAccount::Update(Client* client) {
    switch (mPhase) {
    case 0:
        Start();
        break;
    case 1:
        break;
    }
}

// Identity inline: passing a value through it changes MWCC's register allocation (docs/guides/permuter.md).
template <class T> static inline const T PassConst(const T v) { return v; }
void StateClientCreateAccount::Start() {
    if (!gHostReady) {
        Fail(0x3F2);
        return;
    }
    // The client must use the same connection mode (direct IP or master server).
    if ((int)mVersion != (int)gDirectIp) {
        Fail(0x3F1);
        return;
    }
    if (((s8*)&gHostedWorld)[2] && strcmp(gHostedWorld.mPassword, mPassword.mText) != 0) {
        Fail(0x3FE);
        return;
    }
    if ((int)gDirectIp == 0 && mHostAccount != GetOwnAccountId()) {
        Fail(0x3F3);
        return;
    }
    if (AccountInUse(mAccount)) {
        Fail(0x407);
        return;
    }
    if (sSaveFlags != 0) {
        int e = Host13430();
        Fail(e);
        return;
    }
    if (gWorldId != -1) {
        Fail(0x3FF);
        return;
    }
    int error = CheckAccountCanJoin(mAccount, &mName);
    if (error) {
        Fail(error);
        return;
    }
    int map;
    if (gWorldEndPhase == 0) {
        ZoneEntry exit;
        GetWorldStartEntry(&exit);
        map = exit.mMap;
    } else {
        map = 0x102;
    }
    if (IsBusy(map)) {
        return;
    }
    mPlayer = CreateAccountPlayer(mKind, &mLook, mAccount, &mName);
    if (gWorldEndPhase == 0) {
        ZoneEntry exit;
        GetWorldStartEntry(&exit);
        StartList4(0, map, 1, 0);
        AddToListHere(mPlayer, PassConst(exit.mPoint), 0.5f);
        CommitList();
    } else {
        StartList4(0, map, 1, 0);
        AddToListHere(mPlayer, 1, 0.5f);
        CommitList();
    }
    HostAddressAccount(mClient);
    SendResult(0, map == 0x102);
    if (map == 0x102) {
        Confirm();
    } else {
        mPhase = 1;
    }
}

void StateClientCreateAccount::Fail(int code) {
    HostAddressAccount(mClient);
    SendResult(code, 0);
    StateClientNone* s = new (mClient) StateClientNone;
    mClient->mHandler.Change(s);
}

// The player cannot be put in the world yet.
u8 StateClientCreateAccount::IsBusy(int map) {
    ModeHeader* mode = gCurrentMode;
    if (!InMode(mode, 0x11)) {
        return 1;
    }
    if (gWorldEndPhase != 0 && gWorldEndPhase != 3) {
        return 1;
    }
    if (*(int*)(ClientMode() + 0x420) != 0) {
        return 1;
    }
    SZone* zone = ZoneById(map);
    if ((zone && *(int*)((u8*)zone + 0x524) != 0) || !CanStartList(map, -1)) {
        return 1;
    }
    return 0;
}

void StateClientCreateAccount::Confirm() {
    mClient->mHandler.Change(new (mClient) StateClientNone);
}

void StateClientCreateAccount::OnClose(Client* client) {
    if (mPlayer) {
        mPlayer->SetLeft();
    }
}

int StateClientCreateAccount::GetId() {
    return 1;
}
