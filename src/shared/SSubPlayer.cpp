// SSubPlayer (server and alone; type 0x8012): an NPC companion named from
// gCitizenNames who joins hands with its partner player. It is announced
// with message 0x17D (its stats, its partner's mind and its state block),
// and when it stays more than 20 away from its leader for 150 frames one of
// the two is placed next to the other (message 0x214). Placeholder names.
// NONMATCHING: draft.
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

static inline f32 Radius(SCreature* c) {
    return *(f32*)((u8*)c + 8);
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
    mPartner->ClearPartner();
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
    s8 active = p->mActive49;
    u32 mask = p->mParams.GetMask();
    u8 mind = leader->Base()->GetBaseMind();
    u8 m44 = p->m44;
    s16 m1A = *(s16*)((u8*)p + 0x1A);
    s16 hp = p->mHp;
    Facing facing = *(const Facing*)&p->mFacing;
    f32 a;
    f32 b = p->m5C;
    a = p->m58;
    u8 c = p->m162;
    s8 d = p->m161;
    u32 lookWord = look;
    u16 kind = p->unk2;
    f32 x = p->mPos.x;
    f32 y = p->mPos.y;
    u16 id = p->mId;
    if (BeginHostMsg(0x17D)) {
        HostWriteS16(id);
        HostWriteFloat(x);
        HostWriteFloat(y);
        HostWriteFloat(facing.v);
        HostWriteS16(kind);
        HostWriteU32(lookWord);
        HostWriteU8(m44);
        HostWriteS8(d);
        HostWriteS8(c);
        HostWriteFloat(a);
        HostWriteFloat(b);
        HostWriteS16(hp);
        HostWriteS16(m1A);
        HostWriteU8(mind);
        HostWriteData(state, 0x2E);
        HostWriteU32(mask);
        HostWriteS8(active);
        EndHostMsg();
    }
    if (WorldQuery1()) {
        s8 team = p->mTeam4C;
        u16 id2 = p->mId;
        if (BeginHostMsg(0x1F4)) {
            HostWriteS16(id2);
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
            SCreature* mover;
            if (CanGuard() && !other->CanGuard()) {
                mover = other;
                other = this;
            } else {
                mover = this;
            }
            if (mover->CanGuard()) {
                mover->OnEscaped();
            }
            f32 size = Radius(mover) + Radius(other);
            Vec2 pos;
            if (FindFreePos(mover->Base(), &pos, 1, V84(), &other->mPos, &other->mFacing, 16, 0, size, 0.19634955f, 0xFFFF) <= 0) {
                FindFreePos(mover->Base(), &pos, 1, V84(), &other->mPos, &other->mFacing, 16, 3, size, 0.19634955f, 0xFFFF);
            }
            mZone->Touch();
            f32 angle;
            fn_800087E0(&angle, &pos, &other->mPos);
            Facing facing = *(const Facing*)&angle;
            f32 x = pos.x;
            f32 y = pos.y;
            u16 id = mover->mId;
            if (BeginHostMsg(0x214)) {
                HostWriteU16(id);
                HostWriteFloat(x);
                HostWriteFloat(y);
                HostWriteFloat(facing.v);
                EndHostMsg();
            }
            mover->mPos.x = pos.x;
            mover->mPos.y = pos.y;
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
    f32 base = *angle;
    f32 cy = center->y;
    f32 cx = center->x;
    for (u32 i = 1; i <= tries; i++) {
        out->x = cx;
        out->y = cy;
        f32 turn = step * (f32)i;
        f32 a = NormalizeAngle(base + NormalizeAngle(turn));
        StepAlongAnglePtr(out, &a, dist);
        if (zone->IsFreeSpot(out, 0, size) && !((Camera*)zone)->GetField()->IsBlocked(center, out)) {
            return 1;
        }
        out->x = cx;
        out->y = cy;
        f32 b = NormalizeAngle(base - NormalizeAngle(turn));
        StepAlongAnglePtr(out, &b, dist);
        if (zone->IsFreeSpot(out, 0, size) && !((Camera*)zone)->GetField()->IsBlocked(center, out)) {
            return 1;
        }
    }
    return 0;
}
