// A creature offering a gift (an item or money) to another; the receiver
// takes it with Give. Placeholder names.
#include "game/StateS.h"
#include "game/Condition.h"
#include "game/HostMsg.h"
#include "game/Item.h"

extern "C" {
int sprintf(char* buf, const char* format, ...);
unsigned long strlen(const char* s);
}

// The item pool (SItemManager.cpp) and its lookup by ID (main.dol).
extern u8 gIdObjects[];
extern "C" SItem* ObjArrayFindById(void* objects, u16 id);

SItem* MakeItem(int id);                       // SItemManager.cpp
u8 ListHas(void* list, void* p);               // alone 0x20C0 (placeholder)
u8 BagAdd(SBag* bag, SItem* item, int a);      // alone 0x11061C
void BagTake(SBag* bag, SItem* item);          // alone 0x110894 (placeholder)
u32 BagHasRoom(SBag* bag);                     // alone 0x110CE0 (placeholder)
void HostAddressZone(SCreature* creature);     // alone 0xA34EC (placeholder)
void HostAddressParty(SCreature* creature);    // alone 0xA3510 (placeholder)
void GiftPrepare(SCreature* owner);            // alone 0xF526C (placeholder)
void GiftStop(SCreature* owner);               // alone 0xAACCC (placeholder)

// Host notices (the table in alone unk_115184; placeholder names).
extern const char* const gTextGiftTimeout;
extern const char* const gTextGiftRefused;
extern const char* const gTextGiftBagFull;
extern const char* const gTextGiftShow;

static char sGiftText[0x104];

static inline void* PartyOf(SAccountPlayer* player) {
    return *(void**)((u8*)player + 0x4EC);
}

class StateSCreatureShowGift : public ActionStateSCreature {
public:
    StateSCreatureShowGift(u16 obj, int amount, u16 target, s8 party);
    StateSCreatureShowGift(int wait);
    StateSCreatureShowGift(int kind, int amount);
    virtual void Update(SCreature* owner);
    virtual void Enter(SCreature* owner);
    virtual void Exit(SCreature* owner);
    virtual int GetId();
    u8 Give(SCreature* giver, SCreature* receiver);

    /* 0x04 */ u16 mObj;    // the item's object ID (0xFFFF: none)
    /* 0x06 */ u16 mKind;   // the item ID (0x77: money)
    /* 0x08 */ int mAmount;
    /* 0x0C */ u16 mTarget; // 0xFFFF: anyone
    /* 0x10 */ int mWait;
    /* 0x14 */ s16 mTimer;
    /* 0x16 */ s8 mParty;
    /* 0x18 */ int mResend;
};

StateSCreatureShowGift::StateSCreatureShowGift(u16 obj, int amount, u16 target, s8 party) {
    mObj = obj;
    mAmount = amount;
    mTarget = target;
    mWait = 0;
    mParty = party;
    if (obj == 0xFFFF) {
        HANG();
    }
    SItem* item = ObjArrayFindById(gIdObjects, obj);
    if (!item) {
        HANG();
    }
    mKind = item->mId;
    mResend = 0;
}

StateSCreatureShowGift::StateSCreatureShowGift(int wait) {
    mObj = 0xFFFF;
    mAmount = 0;
    mTarget = 0xFFFF;
    mWait = wait;
    if (mWait == 0) {
        HANG();
    }
    mTimer = 15;
}

StateSCreatureShowGift::StateSCreatureShowGift(int kind, int amount) {
    mObj = 0xFFFF;
    mKind = kind;
    mAmount = amount;
    mTarget = 0xFFFF;
    mWait = 0;
}

void StateSCreatureShowGift::Update(SCreature* owner) {
    int frames = owner->mZone->mFrames;
    if (mWait != 0) {
        mTimer -= frames;
        if (mTimer < 0) {
            owner->Run2((s8*)gTextGiftTimeout);
            owner->Escape();
        }
        return;
    }
    SAccountPlayer* player = AsAccountPlayer(owner);
    if (player && !PartyOf(player) && !BagHasRoom(player->GetBag())) {
        owner->Escape();
        return;
    }
    if (owner->mType & 0x10) {
        sprintf(sGiftText, gTextGiftShow, gItemNames[mKind]);
        if (mResend <= 0) {
            if (mParty) {
                HostAddressParty(owner);
            } else {
                HostAddressZone(owner);
            }
            // (the modules allocate the two differently)
#ifdef MODULE_SERVER
            int size;
            u16 id;
#else
            u16 id;
            int size;
#endif
            size = strlen(sGiftText) + 1;
            id = owner->mId;
            if (BeginHostMsg(0x1B0)) {
                HostWriteU16(id);
                HostWriteSize(size);
                HostWriteData(sGiftText, size);
                EndHostMsg();
            }
            mResend = 120;
        }
        mResend -= frames;
    }
}

// Enter's messages. The inline nesting decides the order MWCC numbers their
// temporaries in (each inline depth in statement order), and so the
// registers: server needs target/party, then id, then pid.
static inline void Send1DD(SCreature* o) {
    u16 id = o->mId;
    if (BeginHostMsg(0x1DD)) {
        HostWriteU16(id);
        HostWriteS8(1);
        EndHostMsg();
    }
}

static inline void Touch1DD(SCreature* o) {
    o->mZone->Touch();
    Send1DD(o);
}

static inline u16 PlayerId(SAccountPlayer* p) {
    return p->mId;
}

static inline void Send248b(u16 pid, u16 target, s8 party) {
    if (BeginHostMsg(0x248)) {
        HostWriteU16(pid);
        HostWriteU16(target);
        HostWriteS8(party);
        EndHostMsg();
    }
}

static inline void Send248(SAccountPlayer* p, StateSCreatureShowGift* s) {
    u16 pid = PlayerId(p);
    s8 party = s->mParty;
    u16 target = s->mTarget;
    Send248b(pid, target, party);
}

void StateSCreatureShowGift::Enter(SCreature* owner) {
    GiftPrepare(owner);
    GiftStop(owner);
    Touch1DD(owner);
    SAccountPlayer* player = AsAccountPlayer(owner);
    if (player) {
        HostSendEscaped((SPlayer*)player);
#ifdef MODULE_SERVER
        Send248(player, this);
#else
        u16 target;
        s8 party;
        u16 pid;
        party = mParty;
        target = mTarget;
        pid = player->mId;
        if (BeginHostMsg(0x248)) {
            HostWriteU16(pid);
            HostWriteU16(target);
            HostWriteS8(party);
            EndHostMsg();
        }
#endif
    }
}

void StateSCreatureShowGift::Exit(SCreature* owner) {
    owner->mZone->Touch();
    u16 id = owner->mId;
    if (BeginHostMsg(0x1DE)) {
        HostWriteU16(id);
        HostWriteS8(0);
        EndHostMsg();
    }
    SAccountPlayer* player = AsAccountPlayer(owner);
    if (player) {
        HostSendEscaped((SPlayer*)player);
        u16 pid = player->mId;
        if (BeginHostMsg(0x249)) {
            HostWriteU16(pid);
            EndHostMsg();
        }
    }
}

u8 GiftTransfer(SCreature* from, SCreature* to, SItem* item, int amount);
void GiftDone(SCreature* giver, SCreature* receiver, int kind);

u8 StateSCreatureShowGift::Give(SCreature* giver, SCreature* receiver) {
    SAccountPlayer* to;
    u8 done = 1;
    int got = 0;
    SAccountPlayer* from = ToAccountPlayer(giver);
    if (receiver->mType == 0x8011) {
        to = (SAccountPlayer*)receiver;
    } else {
        to = 0;
    }
    SItem* item = 0;
    if (mWait != 0) {
        return 0;
    }
    if (mObj != 0xFFFF) {
        SItem* found = ObjArrayFindById(gIdObjects, mObj);
        item = found;
        if (!found) {
            return 0;
        }
    }
    if (!ListHas((u8*)from->GetBag() + 0x4C, item)) {
        return 0;
    }
    if (mTarget != 0xFFFF && mTarget != receiver->mId) {
        receiver->Run2((s8*)gTextGiftRefused);
        return 0;
    }
    if (receiver->mHp <= 0 || receiver->mParams.IsActionBlocked()) {
        return 0;
    }
    switch (mKind) {
    case 0x77:
        if (to) {
            got = to->AddMoney(mAmount, 1);
        }
        if (mAmount == got) {
            return 0;
        }
        from->AddMoney(got - mAmount, 1);
        if (got != 0) {
            done = 0;
        }
        break;
    default:
        if (mObj == 0xFFFF) {
            item = MakeItem(mKind);
            if (!item) {
                return 0;
            }
        }
        if (!GiftTransfer(giver, receiver, item, 0)) {
            if (mObj == 0xFFFF) {
                if (item) {
                    delete item;
                }
            }
            return 0;
        }
        break;
    }
    GiftDone(giver, receiver, mKind);
    if (done) {
        giver->Escape();
    }
    return done;
}

u8 GiftTransfer(SCreature* from, SCreature* to, SItem* item, int amount) {
    if (!item) {
        HANG();
    }
    SAccountPlayer* player = AsAccountPlayer(to);
    if (item->mKind == 1) {
        int got = 0;
        if (to->mType == 0x8011) {
            got = ((SAccountPlayer*)to)->AddMoney(amount, 1);
        }
        if (amount == got) {
            return 0;
        }
        if (from->mType == 0x8011) {
            ((SAccountPlayer*)from)->AddMoney(got - amount, 1);
        }
    } else {
        if (item->mState & 1) {
            ((SAccountPlayer*)from)->Unequip(item, 1);
        }
        if (player && !BagAdd(player->GetBag(), item, 1)) {
            to->Run2((s8*)gTextGiftBagFull);
            return 0;
        }
        if (from->mType == 0x8011) {
            BagTake(from->GetBag(), item);
        }
        if (!player) {
            delete item;
        }
    }
    return 1;
}

void GiftDone(SCreature* giver, SCreature* receiver, int kind) {
    giver->Face(receiver);
    receiver->Face(giver);
    SAccountPlayer* player = AsAccountPlayer(receiver);
    if (player) {
        HostAddressZone(player);
        u16 id = player->mId;
        if (BeginHostMsg(0x1DF)) {
            HostWriteU16(id);
            HostWriteU16(kind);
            EndHostMsg();
        }
    }
}

int StateSCreatureShowGift::GetId() {
    return 3;
}
