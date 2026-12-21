// SSubPlayer (server and alone; type 0x8012): an NPC companion named from
// gCitizenNames who joins hands with its partner player. It is announced
// with message 0x17D (its stats, its partner's mind and its state block),
// and when it stays more than 20 away from its leader for 150 frames one of
// the two is placed next to the other (message 0x214). Placeholder names.
// NONMATCHING: what is left.
// - ~SSubPlayer: the original passes this to ClearPartner (mr r4,r30), so
//   SAccountPlayer::ClearPartner takes an unused SCreature* (a header and
//   SAccountPlayer.cpp change, not made here).
// - SendSubPlayerInfo: m162 goes to HostWriteS8 unextended (the s8 field
//   question in SMonster's and SAbio's notes). The original copies the
//   facing to 8(r1) after the calls and reads it back for the write: a
//   Facing argument by value does that and gets the stack layout, but drops
//   (alone 96.81, server 93.00); here the inline reads mFacing itself. The
//   saved registers still differ: the original colours mind, mask, active,
//   then power, hp (and a, b before x, y), not in argument order. Named
//   locals for power, hp, x and y get those registers but load them before
//   the calls. Locals for every value (the older form) keep a copy of the
//   GetMask result through r0 (alone 97.56, server 94.57). The server loads
//   kind and id right after hp.
// - VAC: the original loads mHp first (into r0), then stores busy's own
//   register through the incoming r4 (li r31,0; stw r31,0(r4)), as SFellow's
//   VAC does under optimization_level 1. Here level 1 gets the store but
//   reloads r3 for V74 and puts the store after the compare (92.56);
//   opt_propagation off gets everything but the store's place (95.12). u8 or
//   int busy, *reason = busy = 0, hp as s16/int/none, levels 2-3 and
//   opt_common_subs off: no better.
// - KeepUp (server): the server loads the id before x and y, alone after
//   (alone is exact with this order; the server's order, id as the last
//   SendPlaced argument, gives server 99.93 and alone 96.25).
#include "types.h"
#include "game/SCreature.h"
#include "game/StateS.h"
#include "game/HostMsg.h"
#include "game/Camera.h"

#ifdef MODULE_SERVER
#define Player490Init SyncTechniquesToLevel
#define Player490SetA RemoveTechniques
#define Player490SetB AddTechniques
#define Player490Save SaveTechniqueList
#else
#define Player490Init SyncTechniquesToLevel
#define Player490SetA RemoveTechniques
#define Player490SetB AddTechniques
#define Player490Save SaveTechniqueList
#endif

extern "C" {
void* memcpy(void* dst, const void* src, u32 n);
void Player490Init(void* obj, SCreature* owner, int a); // the object at SPlayer+0x490 (placeholders)
void Player490SetA(void* obj, int count, const u8* ids);
void Player490SetB(void* obj, int count, const u8* ids);
void Player490Save(void* obj, void* out);
void fn_800087E0(f32* angle, const Vec2* from, const Vec2* to);
void StepAlongAnglePtr(Vec2* pos, const f32* angle, f32 distance); // moves a point along an angle
extern int lbl_804D6DA4;
}
extern const char* gCitizenNames[0x26C];
extern u8 gScriptClasses[];
void* FindScriptClass(void* table, const char* name);
void ScriptInit(void* self, void* cls, SCreature* owner);
u8 WorldQuery1();
f32 CreatureDistance(SCreature* a, SCreature* b);
f32 NormalizeAngle(f32 angle);
int FindFreePos(CCreature* c, Vec2* out, int a, int b, Vec2* center, f32* facing, int c2, int d, f32 size, f32 step, u16 e);


// The facing, copied as a word.
struct Facing {
    f32 v;
};

// The angle from one point to another, returned as a struct (KeepUp's
// stack has the angle's slot below its copy, as for an inline's local).
static inline Facing AngleTo(const Vec2* from, const Vec2* to) {
    Facing a;
    fn_800087E0(&a.v, from, to);
    return a;
}

// A citizen name (checked).
static inline const char* CitizenName(int name) {
    if (name == 0) {
        HANG();
    }
    if (name >= 0x26C) {
        HANG();
    }
    return gCitizenNames[name];
}

SSubPlayer::SSubPlayer(int name, SAccountPlayer* partner)
    : SPlayer(0x8012, name, CitizenName(name)) {
    if (lbl_804D6DA4 != 0) {
        HANG();
    }
    mPartner = partner;
    mPartner->SetHandsLeader(this);
    m4EC = partner->m4EC;
    mApartTime = 0;
    ScriptInit((u8*)this + 0x60, FindScriptClass(gScriptClasses, "SubPlayer"), this);
    Player490Init(m490, this, 0);
    u8 ids[0x2E];
    ids[0] = 2;
    Player490SetA(m490, 1, ids);
    ids[0] = 3;
    Player490SetB(m490, 1, ids);
}

SSubPlayer::~SSubPlayer() {
    mActionStates.Change(0);
    mPartner->ClearPartner(this);
}

// Message 0x17D: a sub player appears. The GetMask and GetBaseMind results
// go straight into saved registers (no copy through r0), so they are passed
// as arguments.
static inline void HostSendSubPlayer(u16 id, f32 x, f32 y, const f32* facing, u16 kind, u32 look, u8 m44,
                                     s8 d, s8 c, f32 a, f32 b, s16 hp, s16 power, u8 mind, u8* state,
                                     u32 mask, s8 active) {
    if (BeginHostMsg(0x17D)) {
        HostWriteU16(id);
        HostWriteFloat(x);
        HostWriteFloat(y);
        HostWriteFloat(*facing);
        HostWriteU16(kind);
        HostWriteU32(look);
        HostWriteU8(m44);
        HostWriteS8(d);
        HostWriteS8(c);
        HostWriteFloat(a);
        HostWriteFloat(b);
        HostWriteS16(hp);
        HostWriteS16(power);
        HostWriteU8(mind);
        HostWriteData(state, 0x2E);
        HostWriteU32(mask);
        HostWriteS8(active);
        EndHostMsg();
    }
}

// Tells the clients about it (SPlayer.cpp calls this).
extern "C" void SendSubPlayerInfo(SSubPlayer* p) {
    u32 look = 0;
    memcpy(&look, &p->unk21, 3);
    u8 state[0x2E];
    Player490Save(p->m490, state);
    SCreature* leader = p->GetHandsLeader();
    if (!leader) {
        HANG();
    }
    HostSendSubPlayer(p->mId, p->mPos.x, p->mPos.y, &p->mFacing, p->unk2, look, p->m44, p->m161, p->m162,
                      p->m58, p->m5C, p->mHp, p->mPower, leader->Base()->GetBaseMind(), state,
                      p->mParams.GetMask(), p->mActive49);
    if (WorldQuery1()) {
        s8 team = p->mTeam4C;
        u16 id2 = p->mId;
        if (BeginHostMsg(0x1F4)) {
            HostWriteU16(id2);
            HostWriteS8(team);
            EndHostMsg();
        }
    }
}

static inline const NpcStats& Bonus(int kind) {
    if (kind < 0x21 || kind > 0x26) {
        HANG();
    }
    const NpcStats* base = gNpcStats - 0x21;
    return base[kind];
}

int SSubPlayer::GetHitBonus() {
    return *(const s8*)&Bonus(unk2).unk7[0xC - 7];
}

int SSubPlayer::GetEvadeBonus() {
    return *(const s8*)&Bonus(unk2).unk7[0xD - 7];
}

u8 SSubPlayer::VAC(int* reason) {
    int hp = mHp;
    int busy = 0;
    *reason = busy;
    if (hp <= 0) {
        return 0;
    }
    if (V74() && V78()) {
        busy = 1;
    }
    if ((u8)busy) {
        *reason = 2;
        return 0;
    }
    return 1;
}

SCreature* SSubPlayer::GetHandsLeader() {
    return (SCreature*)mPartner;
}

void SSubPlayer::V94() {
    SPlayer::V94();
    KeepUp();
}

// Message 0x214: a creature placed.
static inline void SendPlaced(u16 id, f32 x, f32 y, Facing facing) {
    if (BeginHostMsg(0x214)) {
        HostWriteU16(id);
        HostWriteFloat(x);
        HostWriteFloat(y);
        HostWriteFloat(facing.v);
        EndHostMsg();
    }
}

// When it has been more than 20 from its leader for 150 frames, one of the
// two (the one that can move) is placed next to the other.
void SSubPlayer::KeepUp() {
    SCreature* other = GetHandsLeader();
    if (!other) {
        HANG();
    }
    if (CreatureDistance(this, other) > 20.0f) {
        mApartTime += mZone->mFrames;
        if (mApartTime > 150) {
            f32 x;
            f32 y;
            SCreature* mover;
            SCreature* stay;
            if (CanGuard() && !other->CanGuard()) {
                mover = other;
                stay = this;
            } else {
                mover = this;
                stay = other;
            }
            if (mover->CanGuard()) {
                mover->OnEscaped();
            }
            f32 size = mover->mRadius + stay->mRadius;
            Vec2 pos;
            if (FindFreePos(mover->Base(), &pos, 1, V84(), &stay->mPos, &stay->mFacing, 16, 0, size, 0.19634955f, 0xFFFF) <= 0) {
                FindFreePos(mover->Base(), &pos, 1, V84(), &stay->mPos, &stay->mFacing, 16, 3, size, 0.19634955f, 0xFFFF);
            }
            mZone->Touch();
            Facing facing = AngleTo(&pos, &stay->mPos);
            x = pos.x;
            y = pos.y;
            SendPlaced(mover->mId, x, y, facing);
            mover->mPos = pos;
        }
    } else {
        mApartTime = 0;
    }
}

// A free spot dist away from center along angle, or turned by step, 2*step,
// ... either way (up to tries times); 1 when found.
extern "C" u8 FindFreeSpotAround(Vec2* out, SZone* zone, const Vec2* center, const f32* angle, u32 tries, f32 size, f32 dist, f32 step) {
    *out = *center;
    StepAlongAnglePtr(out, angle, dist);
    if (zone->IsFreeSpot(out, 0, size) && !((Camera*)zone)->GetField()->IsBlocked(center, out)) {
        return 1;
    }
    for (u32 i = 1; i <= tries; i++) {
        *out = *center;
        f32 turn = step * (f32)i;
        f32 a = NormalizeAngle(*angle + NormalizeAngle(turn));
        StepAlongAnglePtr(out, &a, dist);
        if (zone->IsFreeSpot(out, 0, size) && !((Camera*)zone)->GetField()->IsBlocked(center, out)) {
            return 1;
        }
        *out = *center;
        f32 b = NormalizeAngle(*angle - NormalizeAngle(turn));
        StepAlongAnglePtr(out, &b, dist);
        if (zone->IsFreeSpot(out, 0, size) && !((Camera*)zone)->GetField()->IsBlocked(center, out)) {
            return 1;
        }
    }
    return 0;
}
