// The "spot radiation" feat (alone and client): every target is hit at its
// hit frame, with one radiation effect on the first; the local player is
// frozen meanwhile, and for kind 0x72 casters allied with it the camera
// pulls back to watch.
// NONMATCHING: Enter: register allocation after the loop (the original reuses
// r26/r27 for the player and camera pointers).
#include "game/StateCC.h"
#include "game/StateCCP.h"
#include "game/Camera.h"
#include "game/Effect.h"

extern "C" void fn_80029A78(int sound, int volume, int pan, int a, int b, int c); // play a sound
extern "C" const char* const gMsgSpotRadiation; // placeholder name
extern CCreature* gLocalPlayer;

// Unreferenced in this unit; kept as in the original.
static const u32 sSpotRadiationUnk[6] = {0, 0, 6, 0, 0xEBEBEBE6, 0x10101010};
static const EffectSpec sRadiationSpec = {0xDF3, 0, 0, 2.5f, 0, 1, 1, 0, 1, 0};

class MotionStateCCFeatSpotRadiation : public MotionStateCCTechnique {
public:
    MotionStateCCFeatSpotRadiation(int technique, const ActionTargetList* targets);
    virtual void Update(CCreature* owner);
    virtual void Enter(CCreature* owner);
    virtual void Exit(CCreature* owner);
    virtual int GetId();

    /* 0x3F4 */ s8 mCameraMoved;
};

MotionStateCCFeatSpotRadiation::MotionStateCCFeatSpotRadiation(int technique, const ActionTargetList* targets)
    : MotionStateCCTechnique(technique, targets) {
    mCameraMoved = 0;
}

void MotionStateCCFeatSpotRadiation::Update(CCreature* owner) {
    if ((s16)mPlayer.CurFrame() == 0) {
        FloatText* text = &owner->mFloatText;
        text->ShowParamColored(gMsgSpotRadiation, gFloatTextColor);
    }
    MotionStateCCMES::Update(owner);
}

void MotionStateCCFeatSpotRadiation::Enter(CCreature* owner) {
    Prepare(owner);
    fn_80029A78(0x1EA, 100, 0x40, 0, 0, 0);
    EffectSpec spec = sRadiationSpec;
    spec.unk4 = mPlayer.GetFrame() - 10;
    for (u32 i = 0; i < mTargets.mCount; i++) {
        ActionTarget& t = mTargets[i];
        CCreature* target = FindCreature(t.mId);
        int frame = GetHitFrame(owner, target);
        mTargets[i].Apply(owner, frame, &mParam);
        if (i == 0) {
            DropIfDead(new (4) EffectCCr(&spec, target));
        }
    }
    CCreature* player;
    if ((player = gLocalPlayer) != 0) {
        ((CControllablePlayer*)player)->mWarping = 1;
        ((CControllablePlayer*)player)->CancelInput();
        player->SetControl(0, 0, 0, 0);
    }
    if (owner->Kind() == 0x72 && owner->IsAlly(player)) {
        CameraFollow* follow = &gCamera.mFollow;
        follow->SetDistance(250.0f, 9, -1);
        follow->SetPitch(-40.0f, 9, -1);
        Vec3 offset(0.0f, 5.0f, -10.0f);
        follow->MoveTo(&offset, 9, -1);
        mCameraMoved = 1;
    }
}

void MotionStateCCFeatSpotRadiation::Exit(CCreature* owner) {
    if (mCameraMoved) {
        gCamera.mFollow.Reset();
    }
    if (gLocalPlayer) {
        ((CControllablePlayer*)gLocalPlayer)->mWarping = 0;
    }
    MotionStateCCMES::Exit(owner);
}

int MotionStateCCFeatSpotRadiation::GetId() {
    return 0x4C;
}
