// The "revert disguise" feat (alone and client): on the message frame the
// caster's model parts are restored (with a sound for kinds 0x6B-0x75) and
// it wobbles back to full size.
// NONMATCHING: Revert (97.8%): the original copies the owner to another
// saved register before the part loop.
#include "game/StateCC.h"

extern "C" double sin(double);
void PlaySoundAt(int sound, const Vec3& pos, int volume, int delay); // placeholder name
extern "C" const char* const gMsgRevertDisguise;                     // placeholder name

// Unreferenced in this unit; kept as in the original.
static const u32 sRevertDisguiseUnk[6] = {0, 0, 6, 0, 0xEBEBEBE6, 0x10101010};

class MotionStateCCFeatRevertDisguise : public MotionStateCCTechnique {
public:
    MotionStateCCFeatRevertDisguise(int technique, const ActionTargetList* targets);
    virtual void Update(CCreature* owner);
    virtual void Enter(CCreature* owner);
    virtual void Exit(CCreature* owner);
    virtual int GetId();
    void Revert(CCreature* owner);

    /* 0x3F4 */ u8 mReverted;
};

MotionStateCCFeatRevertDisguise::MotionStateCCFeatRevertDisguise(int technique, const ActionTargetList* targets)
    : MotionStateCCTechnique(technique, targets) {
    mReverted = 0;
}

void MotionStateCCFeatRevertDisguise::Enter(CCreature* owner) {
    MotionStateCCTechnique::Enter(owner);
    if (mTargets[0].mDisguise.mRevert && !(mTargets[0].mFlags & 1)) {
        FloatText* text = &owner->mFloatText;
        text->ShowParamColored(gMsgRevertDisguise, gFloatTextColor);
        Revert(owner);
    }
}

void MotionStateCCFeatRevertDisguise::Update(CCreature* owner) {
    if (mTargets[0].mDisguise.mRevert || (mTargets[0].mFlags & 1)) {
        owner->ChangeMotion(0);
        return;
    }
    s16 frame = mPlayer.CurFrame();
    if (frame == (s16)mPlayer.GetFrame()) {
        FloatText* text = &owner->mFloatText;
        text->ShowParamColored(gMsgRevertDisguise, gFloatTextColor);
        Revert(owner);
    }
    frame = mPlayer.CurFrame();
    if (frame >= (s16)mPlayer.GetFrame()) {
        frame = mPlayer.CurFrame();
        f32 t = frame - (s16)mPlayer.GetFrame();
        f32 wobble = 0.3 * sin(3.1415927f * (30.0 * t / 180.0));
        f32 grow = 0.1 * t;
        if (grow > 1.0) {
            grow = 1.0f;
        }
        owner->mModel->SetScale(wobble + grow);
    }
    MotionStateCCMES::Update(owner);
}

void MotionStateCCFeatRevertDisguise::Exit(CCreature* owner) {
    if (mTargets[0].mDisguise.mRevert || (mTargets[0].mFlags & 1)) {
        Revert(owner);
    }
    owner->mModel->SetScale(1.0f);
}

void MotionStateCCFeatRevertDisguise::Revert(CCreature* owner) {
    if (mReverted == 0) {
        mReverted = 1;
        owner->ResetModel();
        if (mTargets[0].mDisguise.mRevert) {
            switch (owner->unk2) {
            case 0x6B:
            case 0x6C:
            case 0x6D:
            case 0x6E:
            case 0x6F:
            case 0x70:
            case 0x71:
            case 0x72:
            case 0x73:
            case 0x74:
            case 0x75:
                PlaySoundAt(0xAB, owner->GetPosition(), 100, 0);
                break;
            }
        }
        if (owner->mType & 0x10) {
            const u8* parts = mTargets[0].mDisguise.mParts;
            for (u32 i = 0; i < 4; i++) {
                owner->SetPart(i, parts[i]);
            }
        }
    }
}

int MotionStateCCFeatRevertDisguise::GetId() {
    return 0x3B;
}
