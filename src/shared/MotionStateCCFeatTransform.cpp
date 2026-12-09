// The "transform" feats (alone and client): on the message frame the
// caster changes form (or costume, by technique), says its name, and
// wobbles back to full size; a transformation cloud is shown where it
// stands.
// NONMATCHING: Enter (the original copies GetPosition's result word by word into a
// Vec3 local, frame 0x50) and ApplyTransform (owner in r30, not r31).
#include "game/StateCC.h"
#include "game/Effect.h"

extern "C" double sin(double);
f32 GetDirAngle(s8 dir); // game/angle.cpp

// Unreferenced in this unit; kept as in the original.
static const u32 sFeatTransformUnk[6] = {0, 0, 6, 0, 0xEBEBEBE6, 0x10101010};
static const EffectStdSpec sCloudSpec = {0x5CE, 0x20, 0, {0.0f, 0.0f, 0.0f}, {1.0f, 1.0f, 1.0f}, 0};

// What a transform target carries (in ActionTarget's union).
struct TransformTarget {
    u16 mForm;
    u8 unk2;
    s8 mSkip;    // nothing to do (just play the motion)
    s8 mNoCloud; // transform without the cloud
};

class MotionStateCCFeatTransform : public MotionStateCCTechnique {
public:
    MotionStateCCFeatTransform(int technique, const ActionTargetList* targets);
    virtual void Update(CCreature* owner);
    virtual void Enter(CCreature* owner);
    virtual void Exit(CCreature* owner);
    virtual int GetId();
    void Transform(CCreature* owner);

    /* 0x3F4 */ u8 mDone;
};

int ApplyTransform(CCreature* owner, u8 technique, u16 form);

static inline const TransformTarget* Data(const ActionTarget& t) {
    return (const TransformTarget*)t.mRaw;
}

MotionStateCCFeatTransform::MotionStateCCFeatTransform(int technique, const ActionTargetList* targets)
    : MotionStateCCTechnique(technique, targets) {
    mDone = 0;
    if (Data((*targets)[0])->mSkip) {
        mMotion = 0x22;
    }
}

// Places an effect at a point (taken by value).
static inline void SetPos(EffectStdSpec& spec, Vec3 pos) {
    spec.mPos.x = pos.x;
    spec.mPos.y = pos.y;
    spec.mPos.z = pos.z;
}

void MotionStateCCFeatTransform::Enter(CCreature* owner) {
    ActionTarget& t = mTargets[0];
    MotionStateCCTechnique::Enter(owner);
    if (Data(t)->mSkip) {
        return;
    }
    if (Data(t)->mNoCloud) {
        if (!(mTargets[0].mFlags & 1)) {
            Transform(owner);
        }
        return;
    }
    EffectStdSpec spec = sCloudSpec;
    SetPos(spec, owner->GetPosition());
    DropIfDead(new (4) EffectStd(&spec));
}

void MotionStateCCFeatTransform::Update(CCreature* owner) {
    ActionTarget& t = mTargets[0];
    if (Data(t)->mSkip) {
        MotionStateCCMES::Update(owner);
        return;
    }
    if (Data(t)->mNoCloud) {
        return;
    }
    if (mTargets[0].mFlags & 1) {
        return;
    }
    s16 frame = mPlayer.CurFrame();
    if (frame == (s16)mPlayer.GetFrame()) {
        Transform(owner);
    }
    frame = mPlayer.CurFrame();
    if (frame >= (s16)mPlayer.GetFrame()) {
        frame = mPlayer.CurFrame();
        f32 x = frame - (s16)mPlayer.GetFrame();
        f32 wobble = 0.3 * sin(3.1415927f * (30.0 * x / 180.0));
        f32 grow = 0.1 * x;
        if (grow > 1.0) {
            grow = 1.0f;
        }
        owner->mModel->SetScale(wobble + grow);
    }
    MotionStateCCMES::Update(owner);
}

void MotionStateCCFeatTransform::Exit(CCreature* owner) {
    ActionTarget& t = mTargets[0];
    if (!Data(t)->mSkip) {
        if (!(mTargets[0].mFlags & 1)) {
            Transform(owner);
        }
    }
    owner->mModel->SetScale(1.0f);
}

void MotionStateCCFeatTransform::Transform(CCreature* owner) {
    if (mDone == 0) {
        mDone = 1;
        ApplyTransform(owner, mTechnique, Data(mTargets[0])->mForm);
    }
}

int ApplyTransform(CCreature* owner, u8 technique, u16 form) {
    switch (technique) {
    case 0x37:
    case 0x38:
    case 0x3D:
    case 0x3E:
        owner->SetForm(form);
        break;
    case 0x3B: {
        f32 angle = GetDirAngle(0);
        if (!(owner->mFlags23 & 0x10)) {
            owner->mFacing = angle;
        }
        if (!(owner->mFlags23 & 0x10)) {
            owner->mFacing2E8 = owner->mFacing;
        }
        owner->SetCostume(1);
        break;
    }
    case 0x39:
    case 0x3A: {
        f32 angle = GetDirAngle(0);
        if (!(owner->mFlags23 & 0x10)) {
            owner->mFacing = angle;
        }
        if (!(owner->mFlags23 & 0x10)) {
            owner->mFacing2E8 = owner->mFacing;
        }
        owner->SetCostume(0);
        break;
    }
    case 0x3C:
        owner->SetForm(form);
        owner->mModel->PlayAnim(1, 6, 1, 0, 0, 1);
        break;
    default:
        return 0;
    }
    const void* name = owner->GetName();
    owner->GetBalloon()->SetText((const char*)name);
    return 1;
}

int MotionStateCCFeatTransform::GetId() {
    return 0x3A;
}
