// The "combo" feats (alone and client): techniques 0x62-0x64 each with its
// own motion; hits up to two targets on frames 13 and 22.
// NONMATCHING: HitFrame (90%): the original restores r31 after the lhax
// (same as MotionStateCCFeatBarrage; exact with an s16 GetFrame).
#include "game/StateCC.h"

extern "C" const char* const gMsgCombo1; // placeholder names; defined
extern "C" const char* const gMsgCombo2; // elsewhere, so the table is
extern "C" const char* const gMsgCombo3; // filled in at static init

struct ComboInfo {
    u8 mTechnique;
    int mMotion;
    const char* mMessage;
};

static ComboInfo sCombos[3] = {
    {0x62, 0x1E, gMsgCombo1},
    {0x63, 0x1F, gMsgCombo2},
    {0x64, 0x20, gMsgCombo3},
};

class MotionStateCCFeatCombo : public MotionStateCCTechnique {
public:
    MotionStateCCFeatCombo(int technique, const ActionTargetList* targets);
    virtual void Update(CCreature* owner);
    virtual void Enter(CCreature* owner);
    virtual void Exit(CCreature* owner);
    virtual int GetId();
    int HitFrame(int i);
};

MotionStateCCFeatCombo::MotionStateCCFeatCombo(int technique, const ActionTargetList* targets)
    : MotionStateCCTechnique(technique, targets) {
    for (int i = 0; i < 3; i++) {
        if (technique == sCombos[i].mTechnique) {
            mMotion = sCombos[i].mMotion;
            break;
        }
    }
}

void MotionStateCCFeatCombo::Enter(CCreature* owner) {
    Prepare(owner);
    for (int i = 0; i < mTargets.mCount; i++) {
        mTargets[i].Apply(owner, HitFrame(i), &mParam);
    }
}

void MotionStateCCFeatCombo::Exit(CCreature* owner) {}

void MotionStateCCFeatCombo::Update(CCreature* owner) {
    for (int i = 0; i < (mTargets.mCount > 2 ? 2 : mTargets.mCount); i++) {
        s16 frame = mPlayer.CurFrame();
        if (frame == (s16)HitFrame(i)) {
            mTargets[i].Trigger(owner);
        }
    }
    MotionStateCCMES::Update(owner);
}

int MotionStateCCFeatCombo::HitFrame(int i) {
    s16 frames[3] = {13, 22, 0};
    frames[2] = mPlayer.GetFrame();
    return frames[i];
}

int MotionStateCCFeatCombo::GetId() {
    return 0x37;
}
