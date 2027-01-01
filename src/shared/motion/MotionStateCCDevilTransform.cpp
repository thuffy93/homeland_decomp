// A creature transforms into a devil or back (alone and client): an
// effect and sound, with the camera pulled back to watch; on exit the new
// form is set, announced, and the camera returns to the local player.
#include "game/StateCC.h"
#include "game/Camera.h"
#include "game/Effect.h"

extern "C" void PlaySoundAtPosition(int id, const Vec3& pos, int a, int b, int c); // play a positioned effect
extern "C" const char* const gMsgBecameDevil; // placeholder names
extern "C" const char* const gMsgBecameHuman;
extern CCreature* gLocalPlayer;

// Unreferenced in this unit; kept as in the original.
static const u32 sDevilTransformUnk[6] = {0xEBEBEBE6, 0x10101010, 0, 0, 6, 0};
static const EffectSpec sTransformSpec = {0x167A, 0, 0, 1.0f, 0, 2, 2, 0, 0, 0};

class MotionStateCCDevilTransform : public MotionStateCCreature {
public:
    MotionStateCCDevilTransform(s8 toDevil);
    virtual void Update(CCreature* owner);
    virtual void Enter(CCreature* owner);
    virtual void Exit(CCreature* owner);
    virtual int GetId();
    virtual void ShowMessage(CCreature* owner);

    /* 0x4 */ s8 mToDevil;
    /* 0x6 */ s16 mTimer;
};

MotionStateCCDevilTransform::MotionStateCCDevilTransform(s8 toDevil) {
    mToDevil = toDevil;
}

void MotionStateCCDevilTransform::Enter(CCreature* owner) {
    owner->mFlags36D |= 1;
    EffectSpec spec = sTransformSpec;
    if (mToDevil) {
        spec.mId = 0x1679;
        mTimer = 0x90;
        PlaySoundAtPosition(0x19D, owner->GetPosition(), 100, 0, 1);
    } else {
        mTimer = 0x7B;
        PlaySoundAtPosition(0x19C, owner->GetPosition(), 100, 0, 1);
    }
    EffectCCr* effect = new (4) EffectCCr(&spec, owner);
    if (effect && !effect->mAlive) {
        delete effect;
        effect = 0;
    }
    if (effect) {
        effect->mFollow = 1;
    }
    Vec3 focus;
    CameraFollow* follow = &gCamera.mFollow;
    focus.x = owner->mPos.x;
    focus.z = owner->mPos.y;
    focus.y = 5.5f;
    follow->MoveTo(&focus, 0x1A, -1);
    follow->SetDistance(120.0f, 0x1A, -1);
    follow->SetPitch(-24.0f, 0x1A, -1);
}

void MotionStateCCDevilTransform::Update(CCreature* owner) {
    if (mTimer == 0) {
        owner->ToIdleMotion();
    } else {
        mTimer--;
    }
}

void MotionStateCCDevilTransform::Exit(CCreature* owner) {
    if (mToDevil) {
        owner->SetForm(0x68);
        FloatText* ft = &owner->mFloatText;
        ft->ShowColored(gMsgBecameDevil, gFloatTextColor);
    } else {
        owner->SetForm(0x67);
        FloatText* ft = &owner->mFloatText;
        ft->ShowColored(gMsgBecameHuman, gFloatTextColor);
    }
    owner->mFlags36D &= ~1;
    CameraFollow* follow = &gCamera.mFollow;
    if (gLocalPlayer) {
        follow->Track(gLocalPlayer, 0, 0);
        follow->SetDistance(follow->mSaved.mDistance, 0, 0);
        follow->SetPitch(follow->mSaved.mPitch, 0, 0);
        follow->SetRoll(0.0f, 0, 0);
    }
}

void MotionStateCCDevilTransform::ShowMessage(CCreature* owner) {}

int MotionStateCCDevilTransform::GetId() {
    return 4;
}
