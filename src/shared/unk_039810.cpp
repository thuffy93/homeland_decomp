// The local player's HUD tracker (client and alone): each frame it picks
// the creature or place in front of the player (the nearest within a
// cone, keeping the current one in a wider cone) and puts the marker on it.
// Placeholder names.
// NONMATCHING: Update (97.3): the two `mTarget = best.mTarget` copies.
// The original moves word 0 alone and words 1-2 as a pair (r3/r0); ours moves
// the three words one by one through r0. Tried: copying through a pointer
// (*&best.mTarget, a HudTarget* local), a local copy before the switch
// (worse), best/c declared at the top, mMode as u32 and mPlace without the
// m8 union in StateCCP.h (both worse). .rodata is 0x34 here, 0x38 in the
// original (8 zero bytes after the floats, not 4).
#include "types.h"
#ifdef MODULE_ALONE
#include "alone/unk_039810.h"
#endif

// Unreferenced in this unit; kept as in the original (see HostRodata.h).
static const u32 sRodataMask[2] = {0xEBEBEBE6, 0x10101010};
static const u32 sRodataHead[2] = {0, 0};
static const u32 sRodataHead6[2] = {6, 0};

#include "game/StateCCP.h"
#include "game/StateCC.h"
#include "game/Camera.h"
#include "game/common.h"

extern "C" {
void* fn_8001983C(void* table, u16 id); // the object with an ID (main.dol)
Vec2* Vec3ToVec2XZ(Vec2* out, const void* in);           // (x, z) of a Vec3
f32 Vec2Distance(const Vec2* a, const Vec2* b);          // the distance between two points
void StepAlongAnglePtr(Vec2* pos, const f32* angle, f32 distance); // move along an angle
f32 Distance__5AngleCFRC5Angle(const f32* a, const f32* b);
f32 ReachDistance__FP9CCreatureP9CCreature(CCreature* a, CCreature* b);
f32 NormalizeAngle__Ff(f32 angle);
u8 IsLineClearGround(const Vec2* from, const f32* angle, f32 length, s16 cell); // clear ground ahead
void HudScanFrontCreatures(PlayerHud* hud, struct HudCandidate* best);
void fn_3_39D74(PlayerHud* hud, struct HudCandidate* best);
void HudKeepBetterTarget(PlayerHud* hud, const HudTarget* target, struct HudCandidate* best, f32 distance, f32 angle);
void HudClearNamedCreature(PlayerHud* hud);
u8 HudCreatureShowsName(PlayerHud* hud, CCreature* c);
}
extern u8 gObjectTable[];

struct ObjectRange {
    ObjectRange(Camera* area);
    void Next();

    CCreature** mBegin;
    CCreature** mEnd;
    CCreature** mCur;
};

// One of the zone's places (gCamera+0x290, the count at +0x510).
struct ZonePlace {
    /* 0x00 */ Vec3 mPos;
    /* 0x0C */ u16 mId;
    /* 0x10 */ f32 mRadius;
};

#define CAM(T, off) (*(T*)((u8*)&gCamera + CAM_OFS(off)))

struct ZonePlaces {
    u8 unk0[CAM_OFS(0x290)];
    ZonePlace mPlaces[32];
    u32 mCount;
};

static inline ZonePlace* GetPlace(u32 i) {
    ZonePlaces* z = (ZonePlaces*)&gCamera;
    if (i >= z->mCount) {
        while (true) {
        }
    }
    return &z->mPlaces[i];
}

// A target with how far it is and how far off the facing.
struct HudCandidate {
    HudTarget mTarget;
    f32 mDistance;
    f32 mAngle;
};

static inline CCreature* GetObject(u16 id) {
    return (CCreature*)fn_8001983C(gObjectTable, id);
}

// Whether the player is on its way out (asked to leave, four frames on).
static inline u8 Leaving(CMyPlayer* p) {
    return p->unk72D && p->unk730 >= 4;
}
// The creature as the local player (0 if it isn't).
static inline CMyPlayer* AsMyPlayer(CCreature* c) {
    return c->mType == 0x4011 ? (CMyPlayer*)c : 0;
}

PlayerHud::PlayerHud() {
    fn_3_18F54(&mMarker);
}

PlayerHud::~PlayerHud() {
    fn_3_19100(&mMarker, -1);
}

void PlayerHud::Init(CControllablePlayer* owner) {
    mOwner = owner;
    mTarget.mMode = 0;
    mEnabled = 1;
    mNamed = 0xFFFF;
}

void PlayerHud::Update() {
    if (!mEnabled || (mOwner->mType == 0x4011 && Leaving((CMyPlayer*)mOwner))) {
        Close();
        return;
    }
    CMyPlayer* me = AsMyPlayer(mOwner);
    if (me && Leaving(me)) {
        Close();
        return;
    }
    CreatureStatus* status = (CreatureStatus*)mOwner->GetStatus();
    if (mOwner->V74() || ((Condition*)(status))->IsActionLocked() || ((u8*)status)[2] == 3) {
        Close();
        return;
    }
    HudCandidate best;
    best.mTarget.mMode = 0;
    HudScanFrontCreatures(this, &best);
    fn_3_39D74(this, &best);
    switch (best.mTarget.mMode) {
    case 1: {
        CCreature* c = GetObject(best.mTarget.mId);
        fn_3_19160(&mMarker, c);
        if (mTarget.mMode != 1 || mTarget.mId != c->mBeamNode) {
            HudClearNamedCreature(this);
            if (HudCreatureShowsName(this, c)) {
                if (c->m36B < 0xFF) {
                    c->m36B++;
                }
                mNamed = c->mBeamNode;
            }
        }
        mTarget = best.mTarget;
        break;
    }
    case 2:
        HudClearNamedCreature(this);
        mTarget = best.mTarget;
        fn_3_191C8(&mMarker, &GetPlace(mTarget.mIndex)->mPos);
        break;
    default:
        Close();
        break;
    }
}

void PlayerHud::Close() {
    HideHudMarker(&mMarker);
    HudClearNamedCreature(this);
    mTarget.mMode = 0;
}

extern "C" {

// The creatures in front of the player.
void HudScanFrontCreatures(PlayerHud* hud, HudCandidate* best) {
    for (ObjectRange r = ObjectRange(&gCamera); r.mCur < r.mEnd; r.Next()) {
        CCreature* c = *r.mCur;
        if (c == hud->mOwner) {
            continue;
        }
        if (c->mFlags22 & 1) {
            continue;
        }
        if (c->unk48) {
            continue;
        }
        if (c->mType & 0x100) {
            continue;
        }
        if ((c->mType & 0x20) && c->mHp <= 0) {
            continue;
        }
        if (hud->mOwner->mCondition.mSlots[0xD] != 0x17 && c->mCondition.mSlots[3] == 5) {
            continue;
        }
        if (c->mCondition.mSlots[0xB] == 0x10) {
            continue;
        }
        f32 angle;
        f32 a;
        AngleBetween(&a, hud->mOwner, c);
        angle = a;
        f32 limit = hud->mTarget.mMode == 1 && hud->mTarget.mId != c->mBeamNode ? 0.7853982f : 1.5707964f;
        f32 off = Distance__5AngleCFRC5Angle(&hud->mOwner->m434, &angle);
        if (!(off < limit)) {
            continue;
        }
        f32 d = ReachDistance__FP9CCreatureP9CCreature(hud->mOwner, c);
        if (!(d < 12.0f)) {
            continue;
        }
        if (d > 1.0f && d >= 2.0f) {
            Vec2 pos = hud->mOwner->mPos;
            StepAlongAnglePtr(&pos, &angle, hud->mOwner->mRadius);
            if (!IsLineClearGround(&pos, &angle, d, hud->mOwner->mCells[0])) {
                continue;
            }
        }
        HudTarget t;
        t.mMode = 1;
        t.mId = c->mBeamNode;
        HudKeepBetterTarget(hud, &t, best, d, off);
    }
}

// The zone's places in front of the player.
#pragma push
#pragma opt_loop_invariants off
void fn_3_39D74(PlayerHud* hud, HudCandidate* best) {
    u32 count = CAM(u32, 0x510);
    Vec2 pos = hud->mOwner->mPos;
    for (u32 i = 0; i < count; i++) {
        ZonePlace* p = GetPlace(i);
        Vec2 at;
        Vec3ToVec2XZ(&at, p);
        f32 radius = hud->mOwner->mRadius;
        f32 d = Vec2Distance(&pos, &at) - radius;
        if (d < p->mRadius) {
            f32 limit = hud->mTarget.mMode == 2 && p->mId != hud->mTarget.mPlace ? 0.7853982f : 1.5707964f;
            f32 angle;
            f32 a;
            fn_800087E0(&a, &pos, &at);
            angle = a;
            f32 off = Distance__5AngleCFRC5Angle(&hud->mOwner->m434, &angle);
            if (off < limit) {
                HudTarget t;
                t.mMode = 2;
                t.mPlace = p->mId;
                t.mIndex = i;
                HudKeepBetterTarget(hud, &t, best, d, off);
            }
        }
    }
}
#pragma pop

// Keeps the better of a target and the best so far: the nearer when
// they're within 10 degrees of each other, else the one more ahead.
void HudKeepBetterTarget(PlayerHud* hud, const HudTarget* target, HudCandidate* best, f32 distance, f32 angle) {
    if (best->mTarget.mMode != 0) {
        u8 better;
        if (NormalizeAngle__Ff(best->mAngle - angle) < 0.17453294f) {
            better = distance < best->mDistance;
        } else {
            better = angle < best->mAngle;
        }
        if (!better) {
            return;
        }
    }
    best->mTarget = *target;
    best->mDistance = distance;
    best->mAngle = angle;
}

// Stops showing the pointed-at creature's name.
void HudClearNamedCreature(PlayerHud* hud) {
    if (hud->mTarget.mMode == 1) {
        CCreature* c = GetObject(hud->mNamed);
        if (c && c->m36B) {
            c->m36B--;
        }
        hud->mNamed = 0xFFFF;
        hud->mTarget.mMode = 0;
    }
}

// Whether a creature's name shows when pointed at.
u8 HudCreatureShowsName(PlayerHud* hud, CCreature* c) {
    u8 shows = 0;
    if (c->mType & 0x10) {
        shows = 1;
        CNetPlayer* p = c->mType == 0x4013 ? (CNetPlayer*)c : 0;
        if (p && p->mNamed && !p->mShowLevelUp) {
            shows = 0;
        }
    }
    return shows;
}

} // extern "C"

#pragma push
#pragma opt_dead_assignments off
CCreature* PlayerHud::Target() {
    if (mTarget.mMode == 1) {
        return GetObject(mTarget.mId);
    }
    return 0;
}
#pragma pop
