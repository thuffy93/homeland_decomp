// The sentinel's beam (alone and client): the beam effect fires at the
// target while bone 8 (the head) eases round from straight ahead to the
// target, holds, then eases back; the camera pulls back when the local
// player is an ally.
// NONMATCHING: Update (99.7%): float register choices in the ease computation
// (the int-to-float constant and pi swap registers; case 3's distance gets f29).
#include "game/StateCC.h"
#include "game/Camera.h"
#include "game/Effect.h"

extern "C" void fn_80029A78(int sound, int volume, int pan, int a, int b, int c); // play a sound
extern "C" double cos(double x);
extern CCreature* gLocalPlayer;
f32 GetDirAngle(s8 dir);     // game/angle.cpp
f32 NormalizeAngle(f32 angle);

struct Angle {
    Angle() {}
    Angle(f32 v) : value(v) {}
    f32 Distance(const Angle& other) const;
    f32 Direction(const Angle& other) const;

    f32 value;
};

// The beam (EffectCCrSentinelBeam.cpp). Placeholder.
class EffectCCrSentinelBeam : public EffectCCr {
public:
    EffectCCrSentinelBeam(const EffectSpec* spec, CCreature* owner, u16 target, int a);

    /* 0x30 */ u8 unk30[0xC];
};

static const u32 sUnk[6] = {0, 0, 6, 0, 0xEBEBEBE6, 0x10101010};
static const EffectSpec sBeamSpec = {0x67B, 0, 0, 1.0f, 0, 1, 2, 0, 0x101, 0};

static inline f32 WrapAngle(f32 a) {
    while (a < 0.0f) {
        a += 6.2831855f;
    }
    while (a > 6.2831855f) {
        a -= 6.2831855f;
    }
    return a;
}

static inline void ResetHead(ModelBone* bone) {
    bone->mRot.x = 0.0f;
    bone->mRot.y = 0.0f;
    bone->mRot.z = 0.0f;
    bone->mRot.x = WrapAngle(bone->mRot.x);
    bone->mRot.y = WrapAngle(bone->mRot.y);
    bone->mRot.z = WrapAngle(bone->mRot.z);
}

static inline void SetHead(ModelBone* bone, const BoneRot& rot) {
    bone->mRot = rot;
    bone->mRot.x = WrapAngle(bone->mRot.x);
    bone->mRot.y = WrapAngle(bone->mRot.y);
    bone->mRot.z = WrapAngle(bone->mRot.z);
}

class MotionStateCCFeatSentinelBeam : public MotionStateCCTechnique {
public:
    MotionStateCCFeatSentinelBeam(int technique, const ActionTargetList* targets);
    virtual void Update(CCreature* owner);
    virtual void Enter(CCreature* owner);
    virtual void Exit(CCreature* owner);
    virtual int GetId();

    /* 0x3F4 */ int mPhase;
    /* 0x3F8 */ Angle mFrom;
    /* 0x3FC */ Angle mTo;
    /* 0x400 */ s16 mStart;
    /* 0x402 */ s16 mEnd;
    /* 0x404 */ s8 mCameraMoved;
};

MotionStateCCFeatSentinelBeam::MotionStateCCFeatSentinelBeam(int technique, const ActionTargetList* targets)
    : MotionStateCCTechnique(technique, targets) {
    mCameraMoved = 0;
}

void MotionStateCCFeatSentinelBeam::Enter(CCreature* owner) {
    bool sentinel = owner->unk2 == 0x10E || owner->unk2 == 0x10F;
    if (!sentinel) {
        HANG();
    }
    MotionStateCCTechnique::Enter(owner);
    CCreature* target = FindCreature(mTargets[0].mId);
    if (!target) {
        HANG();
    }
    ResetHead(owner->mModel->mSkeleton->Bone(8));
    EffectSpec spec = sBeamSpec;
    EffectPtr<EffectCCrSentinelBeam> beam;
    beam.Set(new (4) EffectCCrSentinelBeam(&spec, owner, target->mBeamNode, 4));
    if (beam.mEffect) {
        beam.mEffect->mFollow = 1;
    }
    fn_80029A78(0x1E7, 100, 0x40, 0, 0, 0);
    if (owner->IsAlly(gLocalPlayer)) {
        CameraFollow* follow = &gCamera.mFollow;
        follow->SetDistance(250.0f, 9, -1);
        follow->SetPitch(-40.0f, 9, -1);
        Vec3 offset(0.0f, 5.0f, -10.0f);
        follow->MoveTo(&offset, 9, -1);
        mCameraMoved = 1;
    }
    mPhase = 0;
}

void MotionStateCCFeatSentinelBeam::Exit(CCreature* owner) {
    ResetHead(owner->mModel->mSkeleton->Bone(8));
    if (mCameraMoved) {
        gCamera.mFollow.Reset();
    }
    MotionStateCCMES::Exit(owner);
}

void MotionStateCCFeatSentinelBeam::Update(CCreature* owner) {
    ModelBone* bone = owner->mModel->mSkeleton->Bone(8);
    BoneRot rot = {0.0f, 0.0f, 0.0f};
    switch (mPhase) {
    case 0: {
        CCreature* target = FindCreature(mTargets[0].mId);
        if (!target) {
            HANG();
        }
        Angle to;
        f32 a;
        AngleBetween(&a, owner, target);
        to = a;
        Angle ahead = GetDirAngle(0);
        f32 dist = ahead.Distance(to);
        s16 frames = 60.0f * ((1.5707964f - dist) / 1.5707964f);
        if (frames < 0) {
            frames = 0;
        }
        if (mPlayer.mCurFrame >= frames - 1) {
            mFrom = GetDirAngle(0);
            mTo = to;
            mStart = frames;
            mEnd = 60;
            mPhase = 1;
        }
        break;
    }
    case 1: {
        f32 dist = mFrom.Distance(mTo);
        f32 from;
        f32 c = cos(3.1415927f * ((f32)(mPlayer.mCurFrame - mStart) / (f32)(mEnd - mStart)));
        f32 ease = 0.5f - 0.5f * c;
        if (mPlayer.mCurFrame < mEnd) {
            from = mFrom.value;
            rot.y = from + dist * ease * mFrom.Direction(mTo);
        } else {
            rot.y = mTo.value;
            mPhase = 2;
        }
        SetHead(bone, rot);
        break;
    }
    case 2:
        if (mPlayer.mCurFrame >= 0x6D) {
            mFrom = NormalizeAngle(bone->mRot.y);
            mTo = GetDirAngle(0);
            mStart = 0x6E;
            mEnd = 0xB4;
            mPhase = 3;
        }
        break;
    case 3: {
        f32 dist = 6.2831855f - mFrom.Distance(mTo);
        f32 from;
        f32 c = cos(3.1415927f * ((f32)(mPlayer.mCurFrame - mStart) / (f32)(mEnd - mStart)));
        f32 ease = 0.5f - 0.5f * c;
        if (mPlayer.mCurFrame < mEnd) {
            from = mFrom.value;
            rot.y = from - dist * ease * mFrom.Direction(mTo);
        } else {
            rot.y = mTo.value;
            mPhase = 4;
        }
        SetHead(bone, rot);
        break;
    }
    case 4:
        break;
    }
    MotionStateCCMES::Update(owner);
}

int MotionStateCCFeatSentinelBeam::GetId() {
    return 0x49;
}
