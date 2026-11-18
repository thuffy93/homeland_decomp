// The lightning spells (alone and client): each target is struck after a
// delay that grows with its index; with no target the bolt lands in front
// of the caster. The effect's size depends on the technique. Strike also
// plays a remote caster's lightning on one target (called from CCreature).
// NONMATCHING: Enter (99.7%): the flash pointer gets r28 (r29 in the original)
// and two temporaries swap stack slots. GetHitFrame (96.7%): the target ID is
// loaded as this+offset with a 0xA0 displacement in the original (same
// pattern as MotionStateCCFeatSlashAround).
#include "game/StateCC.h"
#include "game/Effect.h"

void PlaySoundAt(int sound, const Vec3& pos, int volume, int delay); // placeholder name
extern "C" void fn_80008E84(Vec3* out, const Vec2* v); // (x, 0, y) (main.dol)

struct Angle {
    f32 value;
    Vec2 ToVec2() const;
};

// The caster's flash (EffectFlash.cpp). Placeholder.
class EffectFlash : public Effect {
public:
    EffectFlash(int frame, Vec3 pos);
    virtual ~EffectFlash();

    /* 0x10 */ u8 unk10[0x10];
};

static const EffectSpec sSpec = {0x6A7, 0, 0, 1.0f, 0, 1, 1, 0, 1, 0};
static const EffectStdSpec sBoltSpec = {0x6A7, 0, 0, {0.0f, 0.0f, 0.0f}, {1.0f, 1.0f, 1.0f}, 0, 1, 0};
static const EffectSpec sRemoteSpec = {0x6A7, 0, 0, 1.0f, 0, 1, 1, 0, 1, 0};
static const ActionParam sRemoteParam = {1, 0x97};

class MotionStateCCSpellLightning : public MotionStateCCTechnique {
public:
    virtual void Enter(CCreature* owner);
    virtual int GetId();
    virtual int GetHitFrame(CCreature* owner, CCreature* target);
    static void Strike(CCreature* caster, int technique, ActionTargetArray* targets);
};

static inline void SetPos(EffectStdSpec& spec, Vec3 pos) {
    spec.mPos.x = pos.x;
    spec.mPos.y = pos.y;
    spec.mPos.z = pos.z;
}

void MotionStateCCSpellLightning::Enter(CCreature* owner) {
    Prepare(owner);
    EffectSpec spec = sSpec;
    switch (mTechnique) {
    case 0xBA:
    case 0xF2:
    case 0xF3:
        spec.mId = 0x6A7;
        spec.unk6 = 6;
        spec.mVariant = 0;
        break;
    case 0xBB:
    case 0xBD:
        spec.mId = 0x6A6;
        spec.unk6 = 0xC;
        spec.mVariant = 1;
        break;
    case 0x97:
    case 0xBC:
    case 0xBE:
        spec.mId = 0x6A5;
        spec.unk6 = 0xC;
        spec.mVariant = 2;
        break;
    }
    for (u32 i = 0; i < mTargets.mCount; i++) {
        ActionTarget& t = mTargets[i];
        CCreature* target = FindCreature(t.mId);
        int frame = GetHitFrame(owner, target);
        mTargets[i];
        t.Apply(owner, frame, &mParam);
        spec.unk4 = frame;
        DropIfDead(new (4) EffectCCr(&spec, target));
    }
    if (mTargets.mCount != 0 && mTechnique != 0x97) {
        DropIfDead(new (4) EffectFlash(mPlayer.GetFrame(), owner->GetPosition()));
    }
    if (mTargets.mCount == 0) {
        EffectStdSpec bolt = sBoltSpec;
        bolt.unk4 = mPlayer.GetFrame();
        bolt.mId = spec.mId;
        bolt.unk6 = spec.unk6;
        bolt.mVariant = spec.mVariant;
        Vec3 pos;
        fn_80008E84(&pos, &owner->mPos);
        pos.y = owner->GroundHeight() + owner->CenterHeight();
        f32 radius = owner->mRadius;
        Vec2 dir = ((const Angle*)&owner->mFacing)->ToVec2();
        Vec2 offset;
        offset.y = dir.y * radius;
        offset.x = dir.x * radius;
        Vec3 v;
        fn_80008E84(&v, &offset);
        pos.x += v.x;
        pos.y += v.y;
        pos.z += v.z;
        SetPos(bolt, pos);
        DropIfDead(new (4) EffectStd(&bolt));
        PlaySoundAt(0x97, pos, 100, mPlayer.GetFrame());
        DropIfDead(new (4) EffectFlash(mPlayer.GetFrame(), owner->GetPosition()));
    }
}

int MotionStateCCSpellLightning::GetHitFrame(CCreature* owner, CCreature* target) {
    int count = mTargets.mCount;
    for (u32 i = 0; i < count; i++) {
        if ((int)i >= count) {
            HANG();
        }
        if (FindCreature(mTargets.mItems[i].mId) == target) {
            return (s16)(i + (s16)mPlayer.GetFrame());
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
        spec.unk6 = 6;
        spec.mVariant = 0;
        break;
    case 0x98:
        spec.mId = 0x6A6;
        spec.unk6 = 0xC;
        spec.mVariant = 1;
        break;
    case 0x99:
        spec.mId = 0x6A5;
        spec.unk6 = 0xC;
        spec.mVariant = 2;
        break;
    }
    CCreature* target = FindCreature((*targets)[0].mId);
    int frame = player.GetFrame();
    ActionParam param = sRemoteParam;
    (*targets)[0].Apply(caster, frame, &param);
    spec.unk4 = frame;
    DropIfDead(new (4) EffectCCr(&spec, target));
    player.Stop();
}

int MotionStateCCSpellLightning::GetId() {
    return 0x54;
}
