// SCitizen (server and alone; type 0x8040): a townsperson with a name,
// announced with its name (messages 0x180, 0x278). As a capture target of
// the jailbreak event it waits at its post, turning every so often (0x1F3),
// and is freed (0x1E3/0x1E7) once its target's switch is taken. The host
// code also reaches it as WorldNames13F. Placeholder names.
// NONMATCHING: what is left (both need a change outside this file).
// - V90 (alone 99.70%, server 99.77%): only m162. The original passes it to
//   HostWriteS8 unextended from a plain lbz, so the field is an s8
//   (SCreature.h; SAbio's and SMonster's notes say the same). With an s8 field
//   and an s8 parameter here, both modules are exact.
// - WorldNamesQuery: the original loads mCapture ahead of the prologue's
//   stw r0, as MWCC does for a parameter that points to const. Taking a
//   const WorldNames13F* gives that code in both modules, but it renames the
//   function (symbols.txt, WorldName13FAD8.cpp).
#include "types.h"
#include "game/HostRodata.h"
#include "game/SCreature.h"
#include "game/StateS.h"
#include "game/HostMsg.h"

#ifdef MODULE_ALONE
#endif

extern "C" {
void* memcpy(void* dst, const void* src, u32 n);
void fn_8001B72C(char* dst, const char* src, int size); // a bounded copy (main.dol)
f32 CreatureBaseSpeed(SCreature* c);                            // its speed (Creature_2.cpp)
}
extern const char* gCitizenNames[0x26C];
f32 GetDirAngle(s8 dir);
f32 CreatureDistance(SCreature* a, SCreature* b);

struct WorldNames13F; // (the host code's name for a citizen)

// A capture target (Host118864.cpp).
struct CaptureTargetInfo {
    /* 0x0 */ u8 unk0[8];
    /* 0x8 */ s16 mInterval; // frames between turns
    /* 0xA */ u8 unkA[2];
    /* 0xC */ int mSwitch;   // the switch point that frees it, -1 for none
};
const CaptureTargetInfo* GetCaptureTarget(u32 i);
void* FindCaptureTarget(void* self);
void WorldCallF(int a, int b);
extern u8 gCaptureWaiting; // (u8 as in SZone.cpp: tested with cmplwi)

template <int N>
struct HostBits {
    bool Test(u32 i) const {
        if (i >= N) {
            HANG();
        }
        return (mBits[i >> 3] & (1 << (i & 7))) != 0;
    }
    s8 mBits[4];
};
extern HostBits<4> gHostFlags; // the switch points' taken bits (Host118864.cpp)

// Walks a zone's objects of a kind (ObjectIters00B71C.cpp).
struct KindIter {
    KindIter(void* table, int from, int count, int kind);
    void Next();

    SCreature** mBegin;
    SCreature** mEnd;
    SCreature** mCur;
    int mKind;
};

void CitizenReset(void* citizen);
bool WorldNamesQuery(WorldNames13F* w);
extern "C" void FreeCitizenIfTaken(WorldNames13F* w);
extern "C" void FreeCitizen(WorldNames13F* w);

SCitizen::SCitizen(int name) : SCreature(0x8040, name), mCapture(-1), mCaptureTime(0) {
    mActionStates.Change(0);
    if (name == 0) {
        HANG();
    }
    if (name >= 0x26C) {
        HANG();
    }
    fn_8001B72C(mName, gCitizenNames[name], 0x15);
    CitizenReset(this);
}

SCitizen::~SCitizen() {
    mActionStates.Change(0);
}

// The message senders, as in SCreature.cpp: inlines that take the message's
// fields in message order, given getters that return by value (placeholder
// names).
static inline Vec2 PosOf(const SCreature* c) { return c->mPos; }
static inline Angle FacingOf(const SCreature* c) { return *(const Angle*)&c->mFacing; }
static inline s16 HpOf(const SCreature* c) { return c->mHp; }
// An int: other units compare the kind signed (cmpwi on the lhz in
// TargetFilter, MoveAlgorithmRunAway, GodCreature).
static inline int KindOf(const SCreature* c) { return c->unk2; }

static inline void SendCitizen(u16 id, const Vec2& pos, const Angle& facing, f32 speed, u16 kind, u32 look, u8 m44, s8 m161, u8 m162, f32 m58, f32 m5C, u8 noWarp, s16 hp, u16 m3E, u32 mask, u16 m24, u8 m160, s8 dying, s8 active) {
    if (BeginHostMsg(0x180)) {
        HostWriteU16(id);
        HostWriteFloat(pos.x);
        HostWriteFloat(pos.y);
        HostWriteFloat(facing.value);
        HostWriteFloat(speed);
        HostWriteU16(kind);
        HostWriteU32(look);
        HostWriteU8(m44);
        HostWriteS8(m161);
        HostWriteS8(m162);
        HostWriteFloat(m58);
        HostWriteFloat(m5C);
        HostWriteU8(noWarp);
        HostWriteS16(hp);
        HostWriteU16(m3E);
        HostWriteU32(mask);
        HostWriteU16(m24);
        HostWriteU8(m160);
        HostWriteS8(dying);
        HostWriteS8(active);
        EndHostMsg();
    }
}

static inline void SendName(u16 id, char* name) {
    if (BeginHostMsg(0x278)) {
        HostWriteU16(id);
        HostWriteData(name, 0x15);
        EndHostMsg();
    }
}

static inline void SendState(u16 id, u8 state) {
    if (BeginHostMsg(0x1E3)) {
        HostWriteU16(id);
        HostWriteU8(state);
        EndHostMsg();
    }
}

static inline void SendEffect(u16 id, u32 effect) {
    if (BeginHostMsg(0x1E7)) {
        HostWriteU16(id);
        HostWriteU32(effect);
        HostWriteS16(0);
        HostWriteS16(0);
        HostWriteFloat(1.0f);
        HostWriteU8(4);
        HostWriteU8(0);
        HostWriteU8(0);
        HostWriteU8(0);
        HostWriteS8(0);
        HostWriteS8(0);
        EndHostMsg();
    }
}

static inline void SendMotion(u16 id, u32 motion) {
    if (BeginHostMsg(0x1F3)) {
        HostWriteU16(id);
        HostWriteSize(motion);
        HostWriteU8(100);
        HostWriteS16(0);
        EndHostMsg();
    }
}

// Tells the clients about it, then its name.
void SCitizen::V90(int noWarp) {
    u32 look = 0;
    memcpy(&look, &unk21, 3);
    u8 dying = 0;
    if ((mActionStates.Cur() ? mActionStates.Cur()->GetId() : 0) == 3) {
        dying = 1;
    }
    SendCitizen(Base()->GetId(), PosOf(this), FacingOf(this), CreatureBaseSpeed(this), KindOf(this), look, m44, m161, m162, m58, m5C, noWarp, HpOf(this), m3EU, mParams.GetMask(), m24, m160, dying, mActive49);
    SendName(Base()->GetId(), mName);
}

// Renames it and tells the clients.
void WorldNamesSet(WorldNames13F* w, const char* name) {
    SCitizen* c = (SCitizen*)w;
    fn_8001B72C(c->mName, name, 0x15);
    c->mZone->Touch();
    SendName(c->Base()->GetId(), c->mName);
}

// A frame.
void SCitizen::V94() {
    UpdateCapture();
    if (mActionStates.mCurrent) {
        mActionStates.mCurrent->Update(mActionStates.mOwner);
    }
    mEventLink.Update();
    TickTimers();
}

// Back to standing (unless it already is).
void SCitizen::Escape() {
    if ((mActionStates.Cur() ? mActionStates.Cur()->GetId() : 0) != 1) {
        SetAction(new (this) StateSCreatureNormal);
    }
}

u8 SCitizen::VAC(int* reason) {
    *reason = 0;
    u8 busy = 0;
    if (V74() && V78()) {
        busy = 1;
    }
    if (busy) {
        *reason = 2;
        return 0;
    }
    return 1;
}

// Makes it a capture target.
void WorldNamesSetB(WorldNames13F* w, void* target) {
    SCitizen* c = (SCitizen*)w;
    if ((u32)target >= 30) {
        HANG();
    }
    c->mCapture = (int)target;
    c->mCaptureTime = 0;
    FreeCitizenIfTaken(w);
}

// Frees it if its switch is already taken.
extern "C" void FreeCitizenIfTaken(WorldNames13F* w) {
    if (WorldNamesQuery(w)) {
        FreeCitizen(w);
    }
}

// Frees it: tells the clients it is free (0x1E3) and plays its effect (0x1E7).
extern "C" void FreeCitizen(WorldNames13F* w) {
    SCitizen* c = (SCitizen*)w;
    c->mZone->Touch();
    c->m44 = 0x6D;
    SendState(c->Base()->GetId(), c->m44);
    SendEffect(c->Base()->GetId(), 0x6A3);
}

// Whether its switch is taken.
bool WorldNamesQuery(WorldNames13F* w) {
    int sw = GetCaptureTarget(((SCitizen*)w)->mCapture)->mSwitch;
    if (sw == -1) {
        return 0;
    }
    if ((u32)sw >= 4) {
        HANG();
    }
    return gHostFlags.Test(sw);
}

// While captured: keeps checking its target and turns every so often.
void SCitizen::UpdateCapture() {
    if (mCapture == -1) {
        return;
    }
    if (gCaptureWaiting) {
        return;
    }
    if ((mActionStates.Cur() ? mActionStates.Cur()->GetId() : 0) == 2) {
        return;
    }
    if (WorldNamesQuery((WorldNames13F*)this)) {
        return;
    }
    int found = (int)FindCaptureTarget(this);
    if (found) {
        WorldCallF((int)this, found);
    }
    if (gCaptureWaiting) {
        return;
    }
    s16 interval = GetCaptureTarget(mCapture)->mInterval;
    if (interval <= 0) {
        return;
    }
    mCaptureTime += mZone->mFrames;
    if (mCaptureTime < interval) {
        return;
    }
    mCaptureTime -= interval;
    s8 dir = (int)(0.19634955f + 16.0f * mFacing / 6.2831855f) % 16;
    f32 to;
    f32 angle = GetDirAngle((dir + 12) % 16 / 4 * 4);
    *(u32*)&to = *(u32*)&angle; // copied as a word (as SZone::Search does)
    SendPlace(&to);
    mZone->Touch();
    SendMotion(Base()->GetId(), 0xCE);
}

// The citizen behind a creature (type flag 0x40).
WorldNames13F* WorldKeyA(void* creature) {
    if (!(((SCreature*)creature)->mType & 0x40)) {
        HANG();
    }
    return (WorldNames13F*)creature;
}


void CitizenReset(void* citizen) {
    SCitizen* c = (SCitizen*)citizen;
    c->m4A1 = 0;
    c->m4A0 = 0;
}

// A player (flag 0x40 at 0x22) within 17 of it, if any. The server has 0x23
// player slots, the others 0x12 (as PLAYER_MAX in Host116BA8.cpp).
SCreature* CitizenNearPlayer(void* citizen) {
#ifdef MODULE_SERVER
    KindIter it = KindIter(((SCitizen*)citizen)->mZone, 0, 0x23, 0x8011);
#else
    KindIter it = KindIter(((SCitizen*)citizen)->mZone, 0, 0x12, 0x8011);
#endif
    while (it.mCur < it.mEnd) {
        SCreature* p = *it.mCur;
        if ((p->mFlags22 & 0x40) && CreatureDistance(p, (SCreature*)citizen) < 17.0f) {
            return p;
        }
        it.Next();
    }
    return 0;
}
