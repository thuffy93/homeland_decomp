// A sentinel reflects an attack with its shield (alone and client): the
// shield bone turns toward the attacker a step at a time; when the
// reflect frame comes, a message, sound and counter effect play.
#include "game/StateCC.h"
#include "game/Effect.h"

void CreatureEffect(CCreature* c, int anim, u8 priority, int mode, bool hold, int arg, int speed); // CCreature.cpp
extern "C" void PlaySoundAtPosition(int id, const Vec3& pos, int a, int b, int c); // play a positioned effect
extern "C" CCreature* ObjArrayFindById(void* objects, u16 id);                  // object by ID (main.dol)
extern "C" double fmod(double x, double y);
extern u8 gObjectTable[];                         // placeholder name
extern const char* const gMsgShieldReflect;       // placeholder name

static const u32 sUnk0[2] = {0xEBEBEBE6, 0x10101010};

static inline f32 WrapAngle(f32 a) {
    while (a < 0.0f) {
        a += 6.2831855f;
    }
    while (a > 6.2831855f) {
        a -= 6.2831855f;
    }
    return a;
}

class MotionStateCCReflectBySentinelShield : public MotionStateCCreature {
public:
    MotionStateCCReflectBySentinelShield(s16 frames, u16 attacker);
    virtual void Update(CCreature* owner);
    virtual void Enter(CCreature* owner);
    virtual void Exit(CCreature* owner);
    virtual int GetId();

    /* 0x4 */ u16 mAttacker;
    /* 0x6 */ s16 mFrame;
    /* 0x8 */ s16 mFrames;
};

MotionStateCCReflectBySentinelShield::MotionStateCCReflectBySentinelShield(s16 frames, u16 attacker) {
    mAttacker = attacker;
    mFrames = frames;
}

void MotionStateCCReflectBySentinelShield::Enter(CCreature* owner) {
    if (owner->Kind() != 0x71) {
        HANG();
    }
    mFrame = 0;
    AppearanceCCreature* model = owner->mModel;
    model->mShieldTurn = 0.0f;
    model->mShieldFade = 0.0f;
    model->mShieldGlow = 1.0f;
}

// The shield bone, filled into the caller's local: that keeps the model in
// r27 and the bone in r26 as in the original.
static inline void GetShieldBone(AppearanceCCreature* m, ModelBone*& out) {
    out = m->mSkeleton->Bone(0x2D);
}

void MotionStateCCReflectBySentinelShield::Update(CCreature* owner) {
    // Held as the base effect: a pointer to the counter itself would make this
    // file emit the counter's implicit destructor, which the client link then
    // keeps in place of the original's.
    EffectPtr<EffectCCr> effect;
    AppearanceCCreature* model = owner->mModel;
    CCreature* attacker = ObjArrayFindById(gObjectTable, mAttacker);
    f32 angle = 0.0f;
    if (attacker) {
        f32 a;
        AngleBetween(&a, owner, attacker);
        angle = a;
        ModelBone* bone;
        GetShieldBone(model, bone);
        BoneRot rot = bone->mRot;
        f32 y = rot.y;
        f32 d = WrapAngle((1.0471976f + a) - y);
        d = fmod(d, 2.0943952f);
        f32 turned = y + d;
        if (d > 0.34906587f) {
            rot.y += 0.34906587f;
        } else {
            rot.y = turned;
        }
        bone->mRot = rot;
        bone->mRot.x = WrapAngle(bone->mRot.x);
        bone->mRot.y = WrapAngle(bone->mRot.y);
        bone->mRot.z = WrapAngle(bone->mRot.z);
    }
    if (mFrame >= mFrames) {
        if (mFrame == mFrames) {
            FloatText* text = &owner->mFloatText;
            text->ShowParamColored(gMsgShieldReflect, gFloatTextColor);
            CreatureEffect(owner, 4, 2, 0, 1, 0, 1);
            PlaySoundAtPosition(0x1E6, attacker->GetPosition(), 100, 0, 1);
            effect.Set(new (4) EffectCCrSentinelCounter(owner, angle));
            if (effect.mEffect) {
                ((EffectCCrSentinelCounter*)effect.mEffect)->mFollow = 1;
            }
        } else if (model->mPose48 != 4) {
            owner->ToIdleMotion();
        }
    }
    mFrame++;
}

void MotionStateCCReflectBySentinelShield::Exit(CCreature* owner) {
    owner->mModel->mShieldGlow = 0.0f;
}

int MotionStateCCReflectBySentinelShield::GetId() {
    return 0x2A;
}
