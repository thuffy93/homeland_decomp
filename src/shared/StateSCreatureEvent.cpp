// A creature running a script event (talking to players, who queue up to
// take part). Placeholder names.
// NONMATCHING: Enter/Exit (99.4-99.8%, the MoveAlgorithmNull temporary and
// two message values get other registers). StopAll/Next read the queue
// count as a u32 in the loop test, so Pop reloads it as in the original.
// Batch 57: `char v` for m14 in Exit fixes its load (lbz r0 then extsb;
// the same fix as STechniqueFeatProvideInt), leaving the MoveAlgorithmNull
// temporary. Tried for that: a local pointer (MoveAlgorithm*/Null*), an owner
// copy, id2 masked/block-scoped/int, the block ids declared up front;
// decomp-permuter on a faithful harness of alone Enter found a zero only by
// reusing id2 as the operator new size plus id/event copies (not adopted).
#include "game/StateS.h"
#include "game/Condition.h"
#include "game/HostMsg.h"

// A script value (as in ScriptValue1204A8.cpp).
struct ScriptValue {
    ScriptValue() {}
    int mRaw;
};

// A running script object (ScriptThread11A5D0.cpp; placeholder layout).
struct ScriptObj {
    /* 0x000 */ void* mTable;
    /* 0x004 */ int mId;
    /* 0x008 */ u8 unk8[0x244 - 0x8];
    /* 0x244 */ int mState;
};
ScriptObj* ScriptFind(void* table, int id);
void ScriptObjStop(ScriptObj* obj);
void ScriptObjStart(ScriptObj* obj);

// Where an event's script lives (placeholder).
struct ScriptRef {
    void* mTable;
    int mId;
};

// The item pool (SItemManager.cpp) and its lookup by ID (main.dol).
extern u8 gIdObjects[];
extern "C" SItem* fn_8001983C(void* objects, u16 id);
#ifndef MODULE_SERVER
extern "C" int lbl_804D6DA4; // chat allowed (main.dol), placeholder
#endif

u8 GiftTransfer(SCreature* from, SCreature* to, SItem* item, int amount); // StateSCreatureShowGift.cpp
void GiftDone(SCreature* giver, SCreature* receiver, int kind);           // StateSCreatureShowGift.cpp

static inline SEventLink* EventLink(SCreature* c) {
    return (SEventLink*)((u8*)c + 0x1C0);
}

// The zone's script objects (placeholder).
static inline void* ZoneScripts(SZone* zone) {
#ifdef MODULE_SERVER
    return (u8*)zone + 0x23FA4;
#else
    return (u8*)zone + 0x23F64;
#endif
}
static inline s8 ZoneEventFlag(SZone* zone) {
#ifdef MODULE_SERVER
    return *(s8*)((u8*)zone + 0x530);
#else
    return *(s8*)((u8*)zone + 0x4F0);
#endif
}

static inline void* PartyOf(SAccountPlayer* player) {
    return *(void**)((u8*)player + 0x4EC);
}

class StateSCreatureEvent;

SAccountPlayer* FirstAccountPlayer();               // alone 0xC9C70 (placeholder)
u32 CreatureEventId(SCreature* creature);           // alone 0xB1D58 (placeholder)
StateSCreatureEvent* CreatureEvent(SCreature* creature); // alone 0xB1D30 (placeholder)
void CreatureEventBegin(SCreature* creature, int a); // alone 0xAD0E8 (placeholder)
void CreatureStopMove(SCreature* creature);         // alone 0xAF63C (placeholder)
void CreatureEventEnd(SCreature* creature);         // alone 0xAF668 (placeholder)
void PlayerEventEnd(SPlayer* player);               // alone 0xBBAE8 (placeholder)
void PlayerEventLeave(SPlayer* player);             // alone 0xB9208 (placeholder)
void PlayerEventTurn(SAccountPlayer* player, int more); // alone 0xC0A38 (placeholder)

class MoveAlgorithmNull : public MoveAlgorithm {
public:
    MoveAlgorithmNull(SCreature* owner) : MoveAlgorithm(owner) {}
    virtual void Enter();
    virtual void Update();
    virtual int V14();
};

// A player waiting to take part.
struct EventEntry {
    SCreature* mWho;
    int mId;
};

#define QUEUE_MAX 5u

// A ring buffer of waiting players (placeholder names).
struct EventQueue {
    EventEntry& At(int i) {
        if (i >= mCount) {
            HANG();
        }
        u32 k = i + mHead;
        if (k >= QUEUE_MAX) {
            k -= QUEUE_MAX;
        }
        return mItems[k];
    }
    void RemoveAt(int i) {
        if (i >= mCount) {
            HANG();
        }
        u32 k = mHead + i;
        int n = mCount - i;
        if (k >= QUEUE_MAX) {
            k -= QUEUE_MAX;
        }
        mCount--;
        for (n--; n > 0; n--) {
            u32 next = k + 1;
            if (next >= QUEUE_MAX) {
                next = 0;
            }
            mItems[k] = mItems[next];
            k = next;
        }
    }
    EventEntry& Get(int i) {
        if (i >= mCount) {
            HANG();
        }
        u32 k = mHead + i;
        if (k >= QUEUE_MAX) {
            k -= QUEUE_MAX;
        }
        return mItems[k];
    }
    EventEntry& Front() {
        if (mCount <= 0) {
            HANG();
        }
        return mItems[mHead];
    }
    EventEntry Pop() {
        EventEntry& e = Front();
        if (mCount > 0) {
            mCount--;
            if (++mHead >= QUEUE_MAX) {
                mHead = 0;
            }
        }
        return e;
    }

    /* 0x00 */ EventEntry mItems[QUEUE_MAX];
    /* 0x28 */ u32 mHead;
    /* 0x2C */ int mCount;
};

class StateSCreatureEvent : public ActionStateSCreature {
public:
    StateSCreatureEvent(SCreature* owner, ScriptRef* ref, int arg);
    virtual void Update(SCreature* owner);
    virtual void Enter(SCreature* owner);
    virtual void Exit(SCreature* owner);
    virtual int GetId();

    void SetPlayer(SAccountPlayer* player);
    void Start(ScriptObj* obj, int a, int c);
    void Cancel();
    void Leave(SCreature* who);
    void Answer(SPlayer* player, int ok);
    void OpenQueue();
    void Attach(SCreature* partner);
    int Join(ScriptObj* obj, SCreature* who);
    int Remove(SCreature* who);
    ScriptObj* GetScript();
    int GetScriptId();
    void ClearScript();
    void StopAll();
    int Find(SCreature* who);
    void Next(ScriptObj* obj, u8 flag);
    int GiveGift(SCreature* receiver);

    /* 0x04 */ SCreature* mOwner;
    /* 0x08 */ u32 mScriptId;
    /* 0x0C */ void* mScriptTable;
    /* 0x10 */ int mArg;
    /* 0x14 */ s8 m14;
    /* 0x15 */ u8 m15;
    /* 0x18 */ int mMode; // 1: taking a queue, 2: attached to mPartner
    /* 0x1C */ EventQueue mQ;
    /* 0x4C */ SCreature* mPartner;
    /* 0x50 */ int mTimer;
    /* 0x54 */ SAccountPlayer* mPlayer;
    /* 0x58 */ u8 m58;
    /* 0x5A */ u16 mGiftObj;
    /* 0x5C */ int mGiftAmount;
};

StateSCreatureEvent::StateSCreatureEvent(SCreature* owner, ScriptRef* ref, int arg) {
    mQ.mHead = 0;
    mQ.mCount = 0;
    mOwner = owner;
    mArg = arg;
#ifdef MODULE_SERVER
    mPlayer = 0;
#else
    if (lbl_804D6DA4 == 0) {
        mPlayer = FirstAccountPlayer();
    } else {
        mPlayer = 0;
    }
#endif
    if (ref) {
        mScriptId = ref->mId;
        mScriptTable = ref->mTable;
    } else {
        mScriptId = 0xFFFF;
        mScriptTable = 0;
    }
    m58 = 0;
    mMode = 0;
    mGiftObj = 0xFFFF;
}

void StateSCreatureEvent::Enter(SCreature* owner) {
    u16 id2;
    mTimer = 1;
    if (owner->mType == 0x8011 || owner->mType == 0x8012) {
        HostSendEscaped(ToPlayer(owner));
        u16 id;
        u32 event;
        event = CreatureEventId(owner);
        id = owner->mId;
        if (BeginHostMsg(0x265)) {
            HostWriteU16(id);
            HostWriteSize(event);
            EndHostMsg();
        }
    }
    owner->mZone->Touch();
    id2 = owner->mId;
    if (BeginHostMsg(0x1E4)) {
        HostWriteU16(id2);
        EndHostMsg();
    }
    CreatureEventBegin(owner, 1);
    m14 = 0;
    m15 = 0;
    CreatureStopMove(owner);
    owner->SetMove(new (owner) MoveAlgorithmNull(owner));
}

void StateSCreatureEvent::Update(SCreature* owner) {
    mOwner->UpdateMove();
    if (mMode == 2) {
        if (owner->mType != 0x8011) {
            HANG();
        }
        SZone* zone = owner->mZone;
        mTimer -= zone->mFrames;
        if (mTimer <= 0) {
            mTimer = 120;
            zone->Touch();
            u16 id = owner->mId;
            if (BeginHostMsg(0x1B1)) {
                HostWriteU16(id);
                EndHostMsg();
            }
        }
    }
    if (mPlayer && !PartyOf(mPlayer)) {
        if (m58) {
            Leave(mPlayer);
        } else {
            EventLink(mOwner)->Finish();
        }
        mPlayer = 0;
    }
}

void StateSCreatureEvent::Exit(SCreature* owner) {
    if (owner->mHp > 0) {
        owner->CallMethod("onEventModeEnd", 0, 0);
    }
    if (ZoneEventFlag(owner->mZone) == 0) {
        owner->unk21 &= ~0x20;
    }
    if ((owner->mType == 0x8011 || owner->mType == 0x8012) && !(owner->mFlags48 & 8)) {
        HostSendEscaped(ToPlayer(owner));
        u16 id;
        char v;
        v = m14;
        id = owner->mId;
        if (BeginHostMsg(0x266)) {
            HostWriteU16(id);
            HostWriteS8(v);
            EndHostMsg();
        }
    }
    if (mGiftObj != 0xFFFF) {
        owner->mZone->Touch();
        u16 id = owner->mId;
        if (BeginHostMsg(0x1DE)) {
            HostWriteU16(id);
            HostWriteS8(0);
            EndHostMsg();
        }
    }
    if (mMode == 2) {
        if (!mPartner) {
            HANG();
        }
        if ((mPartner->mActionStates.Cur() ? mPartner->mActionStates.Cur()->GetId() : 0) == 2) {
            ClearScript();
            CreatureEvent(mPartner)->Remove(ToAccountPlayer(owner));
        }
        CreatureEventEnd(owner);
        SPlayer* player = (owner->mType & 0x10) ? (SPlayer*)owner : 0;
        if (player) {
            PlayerEventEnd(player);
        }
        return;
    }
    if (mMode == 1) {
        StopAll();
    }
    ClearScript();
    CreatureEventEnd(mOwner);
    if (mOwner->mType & 0x10) {
        PlayerEventEnd(ToPlayer(mOwner));
    }
    if (owner->V150() || owner->mType == 0x8012) {
        owner->SetMove(new (owner) MoveAlgorithmNull(owner));
    }
    if ((owner->mType & 0x10) && !m15) {
        PlayerEventLeave(ToPlayer(owner));
    }
    mOwner = 0;
}

void StateSCreatureEvent::SetPlayer(SAccountPlayer* player) {
    mPlayer = player;
}

void StateSCreatureEvent::Start(ScriptObj* obj, int a, int c) {
    SAccountPlayer* player = 0;
    if (mPlayer) {
        player = mPlayer;
    }
#ifndef MODULE_SERVER
    else if (lbl_804D6DA4 == 0) {
        player = FirstAccountPlayer();
    }
#endif
    if (player) {
        ScriptObj* script = GetScript();
        if (script && script != obj) {
            HANG();
        }
        if (PartyOf(player)) {
            EventLink(mOwner)->Start(obj, player, a, m58, c);
            return;
        }
    }
    EventLink(mOwner)->Start(obj, 0, a, 0, c);
}

void StateSCreatureEvent::Cancel() {
    if (mMode == 1 && mQ.mCount > 0) {
        if (m58 && mPlayer) {
            Leave(mPlayer);
        } else {
            EventLink(mOwner)->Finish();
        }
    } else {
        EventLink(mOwner)->Cancel();
    }
}

void StateSCreatureEvent::Leave(SCreature* who) {
    if (mPlayer == who) {
        if (m58) {
            EventLink(mOwner)->Close();
        }
    } else if (mMode == 1) {
        Remove(who);
    }
}

void StateSCreatureEvent::Answer(SPlayer* player, int ok) {
    if (mMode == 2) {
        mMode = 0;
    }
    HostSendEscaped(player);
    u16 id = player->mId;
    if (BeginHostMsg(0x242)) {
        HostWriteU16(id);
        HostWriteS8(ok);
        EndHostMsg();
    }
}

void StateSCreatureEvent::OpenQueue() {
    if (mMode == 1) {
        return;
    }
    if (mMode == 2) {
        HANG();
    }
    mMode = 1;
    mQ.mHead = 0;
    mQ.mCount = 0;
}

void StateSCreatureEvent::Attach(SCreature* partner) {
    if (mMode != 0) {
        HANG();
    }
    if (!GetScript()) {
        HANG();
    }
    mMode = 2;
    mPartner = partner;
}

int StateSCreatureEvent::Join(ScriptObj* obj, SCreature* who) {
    if (mMode != 1) {
        HANG();
    }
    if ((u32)mQ.mCount >= QUEUE_MAX) {
        ScriptObjStop(obj);
        HostSendEscaped((SPlayer*)who);
        if (BeginHostMsg(0x172)) {
            HostWriteSize(0);
            EndHostMsg();
        }
        return 0;
    }
    if (mPlayer == who || Find(who) != -1) {
        ScriptObjStop(obj);
        return 0;
    }
    EventEntry e;
    e.mWho = who;
    e.mId = obj->mId;
    if ((u32)mQ.mCount < QUEUE_MAX) {
        u32 k = mQ.mHead + mQ.mCount;
        if (k >= QUEUE_MAX) {
            k -= QUEUE_MAX;
        }
        mQ.mItems[k] = e;
        mQ.mCount++;
    }
    if (mPlayer) {
        HostSendEscaped((SPlayer*)mPlayer);
        u16 id = mPlayer->mId;
        if (BeginHostMsg(0x243)) {
            HostWriteU16(id);
            HostWriteS8(1);
            EndHostMsg();
        }
    }
    obj->mState = 2;
    return 1;
}

int StateSCreatureEvent::Remove(SCreature* who) {
    if (mMode != 1) {
        HANG();
    }
    int i = Find(who);
    if (i == -1) {
        return 0;
    }
    EventEntry e = mQ.Get(i);
    mQ.RemoveAt(i);
    if (mQ.mCount <= 0 && mPlayer) {
        HostSendEscaped((SPlayer*)mPlayer);
        u16 id = mPlayer->mId;
        if (BeginHostMsg(0x243)) {
            HostWriteU16(id);
            HostWriteS8(0);
            EndHostMsg();
        }
    }
    ScriptObj* obj = ScriptFind(ZoneScripts(mOwner->mZone), e.mId);
    if (obj) {
        ScriptObjStop(obj);
    }
    return 1;
}

ScriptObj* StateSCreatureEvent::GetScript() {
    if (!mScriptTable) {
        return 0;
    }
    if (mScriptId == 0xFFFF) {
        return 0;
    }
    return ScriptFind(mScriptTable, mScriptId);
}

int StateSCreatureEvent::GetScriptId() {
    if (mScriptTable == 0) {
        return 0xFFFF;
    } else {
        return mScriptId;
    }
}

void StateSCreatureEvent::ClearScript() {
    mScriptTable = 0;
    mScriptId = 0xFFFF;
}

void StateSCreatureEvent::StopAll() {
    if (mMode != 1) {
        HANG();
    }
    void* scripts = ZoneScripts(mOwner->mZone);
    while ((int)*(u32*)&mQ.mCount > 0) {
        EventEntry e = mQ.Pop();
        ScriptObj* obj = ScriptFind(scripts, e.mId);
        if (obj) {
            ScriptObjStop(obj);
        }
    }
}

int StateSCreatureEvent::Find(SCreature* who) {
    if (mMode != 1) {
        HANG();
    }
    for (int i = 0; i < mQ.mCount; i++) {
        EventEntry* e = &mQ.At(i);
        if (e->mWho == who) {
            return i;
        }
    }
    return -1;
}

void StateSCreatureEvent::Next(ScriptObj* obj, u8 flag) {
    if (obj != GetScript()) {
        HANG();
    }
    if ((mOwner->mActionStates.Cur() ? mOwner->mActionStates.Cur()->GetId() : 0) != 2) {
        HANG();
    }
    mPlayer = 0;
    mScriptTable = 0;
    if (mMode != 1) {
        if (flag) {
            mOwner->V14C();
        } else {
            mOwner->V148();
        }
        return;
    }
    while ((int)*(u32*)&mQ.mCount > 0) {
        EventEntry e = mQ.Pop();
        mScriptTable = obj->mTable;
        mScriptId = e.mId;
        ScriptObj* next = GetScript();
        if (!next) {
            mScriptTable = 0;
            continue;
        }
        if ((e.mWho->mActionStates.Cur() ? e.mWho->mActionStates.Cur()->GetId() : 0) != 2) {
            ScriptObjStop(next);
            mScriptTable = 0;
            continue;
        }
        mPlayer = (SAccountPlayer*)e.mWho;
        ScriptObjStart(next);
        PlayerEventTurn(mPlayer, mQ.mCount > 0);
        break;
    }
    if (!mPlayer) {
        if (flag) {
            mOwner->V14C();
        } else {
            mOwner->V148();
        }
    }
}

int StateSCreatureEvent::GiveGift(SCreature* receiver) {
    if (mGiftObj == 0xFFFF) {
        HANG();
    }
    SItem* item = fn_8001983C(gIdObjects, mGiftObj);
    if (!item) {
        return 0;
    }
    if (receiver->mHp <= 0 || receiver->mParams.IsActionBlocked()) {
        return 0;
    }
    GiftTransfer(mOwner, receiver, item, mGiftAmount);
    GiftDone(mOwner, receiver, item->mId);
    mOwner->mZone->Touch();
    u16 id = mOwner->mId;
    if (BeginHostMsg(0x1DE)) {
        HostWriteU16(id);
        HostWriteS8(0);
        EndHostMsg();
    }
    return 1;
}

int StateSCreatureEvent::GetId() {
    return 2;
}
