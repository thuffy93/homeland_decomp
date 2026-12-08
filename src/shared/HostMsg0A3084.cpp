// The host's message routing (alone unk_0A3084, server unk_06CE00): the
// outgoing message, its recipients (player account ids), the begin/end pair
// and the global SManualMsgSender. BeginHostMsg, EndHostMsg and gHostStream
// keep their address names (game/HostMsg.h maps them per module). Names are
// placeholders.
// NONMATCHING: CloseHostMsg (95-99%), __sinit (95%); alone's first function
// (SManualMsgRecver's deleting
// destructor) is not written.
#include "types.h"
#include "game/common.h"
#include "game/HostMsg.h"
#include "game/ManualMsgSender.h"
#include "game/SCreature.h"
#include "game/HostClient.h"
#include "game/ScriptBuiltinCallees.h"

#define HANG() while (true) {}

#ifdef MODULE_SERVER
#define PLAYER_MAX 0x23
#else
#define PLAYER_MAX 0x12
#endif

class SManualMsgSender : public ManualMsgSender {
public:
    ~SManualMsgSender();
    SManualMsgSender();
    virtual u8 BeginMsg(u16 id);
    virtual void EndMsg();
    virtual void WriteU16(u16 value);
    virtual void WriteU32(u32 value);
    virtual void WriteData(void* data, u32 size);
};

class SPlayer;

// A player's account: its client record (game/HostClient.h).
typedef Client HostAccount;

// The recipients of the next message.
struct HostRecipients {
    u16 mIds[PLAYER_MAX];
    int mCount;

    void Add(HostAccount* a);
};

struct PoolView {
    u8 unk0[4];
    u8* mCells;
    u8 unk8[4];
    int mCellSize;
};

struct PoolIter {
    PoolIter(void* array, int start, int count, int kind);
    void Next();
    void* Get() { return mArray->mCells + mIndex * mArray->mCellSize; }

    PoolView* mArray;
    int unk4;
    int unk8;
    int mEnd;
    int mIndex;
};

struct ObjectRange {
    ObjectRange(void* table, int from, int count);
    void Next();

    void** mBegin;
    void** mEnd;
    void** mCur;
};

static inline HostAccount* AccountOf(void* player) {
    return *(HostAccount**)((u8*)player + 0x4EC);
}

extern u8 gNetObjects[];

// The outgoing message: alone's are message wrappers, the server's
// mpsMessage (the callee table pairs them).
struct HostMessage;
#ifdef MODULE_SERVER
struct ClientMessages {
    virtual void V8();
    virtual HostMessage* Get(int a);
    virtual void Release();
};
struct ClientsActive {
    u8 unk0[0x9C];
    ClientMessages* mMessages;
};
extern ClientsActive* gClientsActive;
#define MSG_ID 0x4
#define MSG_REPLY 0x54
#else
class LocalLink;
extern LocalLink* gClientsActive; // SNetStartupTask.cpp
extern u8 lbl_2_bss_2954[]; // alone's message (unk_01B184.cpp)
#define MSG_ID 0x0
#define MSG_REPLY 0x2
#endif

static HostRecipients sRecipients;
static HostMessage* sMessage;
extern "C" {
HostStream* gHostStream;
}
SManualMsgSender gSManualMsgSender;

void HostAddressAll();

void ResetHostMsg() {
    sMessage = 0;
    sRecipients.mCount = 0;
    gHostStream = 0;
}

void ResetHostMsg2() {
    ResetHostMsg();
}

void OpenHostMsg() {
#ifdef MODULE_SERVER
    sMessage = gClientsActive->mMessages->Get(0);
#else
    SBC_1B1AC(lbl_2_bss_2954);
    sMessage = (HostMessage*)lbl_2_bss_2954;
#endif
}

void CloseHostMsg() {
#ifdef MODULE_SERVER
    if (gClientsActive != 0 && sMessage != 0) {
        gClientsActive->mMessages->Release();
        sMessage = 0;
    }
#else
    if (gClientsActive != 0 && sMessage != 0) {
        sMessage = 0;
    }
#endif
}

void HostAddressAccount(HostAccount* a) {
    sRecipients.mCount = 0;
    sRecipients.Add(a);
}

void HostSendEscaped(SPlayer* player) {
    sRecipients.mCount = 0;
    sRecipients.Add(AccountOf(player));
}

void HostAddressPlayers(SPlayer** players, int count) {
    sRecipients.mCount = 0;
    for (int i = 0; i < count; i++) {
        sRecipients.Add(AccountOf(players[i]));
    }
}

void HostAddressAll() {
    sRecipients.mCount = 0;
    PoolIter it = PoolIter(gNetObjects, 0, PLAYER_MAX, 0x8011);
    for (; it.mIndex < it.mEnd; it.Next()) {
        sRecipients.Add(AccountOf(it.Get()));
    }
}

void HostAddressOthers(SPlayer* player) {
    HostAccount* mine = AccountOf(player);
    if (mine == 0) {
        HostAddressAll();
        return;
    }
    sRecipients.mCount = 0;
    PoolIter it = PoolIter(gNetObjects, 0, PLAYER_MAX, 0x8011);
    for (; it.mIndex < it.mEnd; it.Next()) {
        HostAccount* a = AccountOf(it.Get());
        if (a != mine) {
            sRecipients.Add(a);
        }
    }
}

void SZone::Touch() {
    sRecipients.mCount = 0;
    if (this != 0) {
        ObjectRange r = ObjectRange(this, 0, PLAYER_MAX);
        int n = 0;
        for (; r.mCur < r.mEnd; r.Next()) {
            void* o = *r.mCur;
            if (*(u16*)((u8*)o + 4) == 0x8011) {
                sRecipients.Add(AccountOf(o));
                n++;
            }
        }
        if (n == 0 && sRecipients.mCount != 0) {
            HANG();
        }
    }
}

void HostAddressZone(SCreature* c) {
    (*(SZone**)((u8*)c + 0x110))->Touch();
}

void HostAddressParty(SCreature* c) {
    SZone* zone = *(SZone**)((u8*)c + 0x110);
    HostAccount* mine = AccountOf(c);
    if (zone == 0) {
        HANG();
    }
    if (mine == 0) {
        zone->Touch();
        return;
    }
    sRecipients.mCount = 0;
    ObjectRange r = ObjectRange(zone, 0, PLAYER_MAX);
    for (; r.mCur < r.mEnd; r.Next()) {
        void* o = *r.mCur;
        if (*(u16*)((u8*)o + 4) == 0x8011) {
            HostAccount* a = AccountOf(o);
            if (a != 0 && a != mine) {
                sRecipients.Add(a);
            }
        }
    }
}

extern "C" u8 BeginHostMsg(u16 id) {
    if (sMessage == 0) {
        return 0;
    }
    SBC_1B1AC(sMessage);
    *(u16*)((u8*)sMessage + MSG_ID) = id;
    *(u16*)((u8*)sMessage + MSG_REPLY) = 0xFFFF;
    gHostStream = (HostStream*)SBC_1B184(sMessage);
    return 1;
}

extern "C" void EndHostMsg() {
    if (sMessage != 0) {
        SBC_1B198(sMessage);
        int count = sRecipients.mCount;
        void* clients = (void*)gClientsActive;
        if (count > 0) {
            SBC_1B4F8(clients, sRecipients.mIds, (u16)count, sMessage);
        }
        gHostStream = 0;
    }
}

void HostRecipients::Add(HostAccount* a) {
    if ((u32)mCount >= PLAYER_MAX) {
        HANG();
    }
    if (a != 0 && a->mGone == 0) {
        mIds[mCount++] = a->mId;
    }
}
