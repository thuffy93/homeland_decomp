// The lightning spells (alone and client): each target is struck after a
// delay that grows with its index; with no target the bolt lands in front
// of the caster. The effect's size depends on the technique. Strike also
// plays a remote caster's lightning on one target (called from CCreature).
// NONMATCHING: Enter (99.8%): one extsh. PlaySoundAt (unk_08381C.cpp) really takes
// (int, const Vec3&, u8 volume, s16 delay), like the main.dol function it calls: with that
// declared Enter is exact. It needs the other files' declarations changed with it, and
// unk_05A9F0.cpp's MotionDef pointers and table without const (which keeps
// MotionEffectSound exact).
#include "game/StateCC.h"
#include "game/Effect.h"

void PlaySoundAt(int sound, const Vec3& pos, int volume, int delay); // placeholder name
extern "C" void Vec2ToXZ(Vec3* out, const Vec2* v); // (x, 0, y) (main.dol)
extern "C" f32 CreatureGroundYKeepCells(CCreature* c); // CCreature.cpp

struct Angle {
    f32 value;
    Vec2 ToVec2() const;
};

static const EffectSpec sSpec = {0x6A7, 0, 0, 1.0f, 0, 1, 1, 0, 0, 1};
static const EffectStdSpec sBoltSpec = {0x6A7, 0, 0, {0.0f, 0.0f, 0.0f}, {1.0f, 1.0f, 1.0f}, 0, 1};
static const EffectSpec sRemoteSpec = {0x6A7, 0, 0, 1.0f, 0, 1, 1, 0, 0, 1};
static const ActionParam sRemoteParam = {1, 0x97};

class MotionStateCCSpellLightning : public MotionStateCCTechnique {
public:
    virtual void Enter(CCreature* owner);
    virtual int GetId();
    virtual s16 GetHitFrame(CCreature* owner, CCreature* target);
    static void Strike(CCreature* caster, int technique, ActionTargetArray* targets);
};

static inline void SetPos(EffectStdSpec& spec, Vec3 pos) {
    spec.mPos.x = pos.x;
    spec.mPos.y = pos.y;
    spec.mPos.z = pos.z;
}

// Moves a point along the ground.
static inline void Step(Vec3& at, const Vec2& by) {
    Vec3 v;
    Vec2ToXZ(&v, &by);
    at.x += v.x;
    at.y += v.y;
    at.z += v.z;
}

static inline void DropBolt(EffectStdSpec& bolt, const Vec3& pos) {
    SetPos(bolt, pos);
    DropIfDead(new (4) EffectStd(&bolt));
}

static inline void Flash(MotionPlayer& player, CCreature* at) {
    DropIfDead(new (4) EffectFlash(player.GetFrame(), at->GetPosition()));
}

void MotionStateCCSpellLightning::Enter(CCreature* owner) {
    Prepare(owner);
    EffectSpec spec = sSpec;
    switch (mTechnique) {
    case 0xBA:
    case 0xF2:
    case 0xF3:
        spec.mId = 0x6A7;
        spec.mDuration = 6;
        spec.mVariant = 0;
        break;
    case 0xBB:
    case 0xBD:
        spec.mId = 0x6A6;
        spec.mDuration = 0xC;
        spec.mVariant = 1;
        break;
    case 0x97:
    case 0xBC:
    case 0xBE:
        spec.mId = 0x6A5;
        spec.mDuration = 0xC;
        spec.mVariant = 2;
        break;
    }
    for (u32 i = 0; i < mTargets.mCount; i++) {
        ActionTarget& t = mTargets[i];
        CCreature* target = FindCreature(t.mId);
        s16 frame = GetHitFrame(owner, target);
        mTargets[i].Apply(owner, frame, &mParam);
        spec.mStart = frame;
        DropIfDead(new (4) EffectCCr(&spec, target));
    }
    if (mTargets.mCount != 0 && mTechnique != 0x97) {
        Flash(mPlayer, owner);
    }
    if (mTargets.mCount == 0) {
        EffectStdSpec bolt = sBoltSpec;
        bolt.mStart = mPlayer.GetFrame();
        bolt.mId = spec.mId;
        bolt.mDuration = spec.mDuration;
        bolt.mVariant = spec.mVariant;
        Vec3 pos;
        Vec2ToXZ(&pos, &owner->mPos);
        pos.y = CreatureGroundYKeepCells(owner) + owner->GroundHeight();
        f32 radius = owner->mRadius;
        Vec2 dir = ((const Angle*)&owner->mFacing)->ToVec2();
        Vec2 offset;
        offset.y = dir.y * radius;
        offset.x = dir.x * radius;
        Step(pos, offset);
        DropBolt(bolt, pos);
        PlaySoundAt(0x97, pos, 100, mPlayer.GetFrame());
        Flash(mPlayer, owner);
    }
}

// A target with the bounds check against the count read before the loop.
static inline ActionTarget& TargetAt(ActionTargetArray& a, int i, int count) {
    if (i >= count) {
        HANG();
    }
    return a.mItems[i];
}

s16 MotionStateCCSpellLightning::GetHitFrame(CCreature* owner, CCreature* target) {
    int count = mTargets.mCount;
    for (u32 i = 0; i < count; i++) {
        if (FindCreature(TargetAt(mTargets, i, count).GetId()) == target) {
            return i + mPlayer.GetFrame();
        }
    }
    return 0;
}

void MotionStateCCSpellLightning::Strike(CCreature* caster, int technique, ActionTargetArray* targets) {
    MotionPlayer player;
    player.Start(0x75, caster);
    EffectSpec spec = sRemoteSpec;
    switch (technique) {
    case 0x97:
        spec.mId = 0x6A7;
        spec.mDuration = 6;
        spec.mVariant = 0;
        break;
    case 0x98:
        spec.mId = 0x6A6;
        spec.mDuration = 0xC;
        spec.mVariant = 1;
        break;
    case 0x99:
        spec.mId = 0x6A5;
        spec.mDuration = 0xC;
        spec.mVariant = 2;
        break;
    }
    CCreature* target = FindCreature((*targets)[0].mId);
    s16 frame = player.GetFrame();
    ActionParam param = sRemoteParam;
    (*targets)[0].Apply(caster, frame, &param);
    spec.mStart = frame;
    DropIfDead(new (4) EffectCCr(&spec, target));
    player.Stop();
}

int MotionStateCCSpellLightning::GetId() {
    return 0x54;
}
