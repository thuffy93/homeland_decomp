// Throwing a boomerang (alone and client): it flies to the target, which is
// hit on arrival; the life boomerang (tool 0x96) drains life and shows it
// above the thrower when it comes back. Bigger boomerangs fly bigger.
#include "game/StateCC.h"
#include "game/Effect.h"

int MotionLength(int motion, u16 kind); // fn_3_5B094 (placeholder)
extern "C" int ItemFormat(char* buf, int size, const char* fmt, ...); // Item.cpp
extern "C" const char* const gMsgAbsorbLife;
extern "C" const char* const gMsgBoomerangMissed; // placeholder name

// Unreferenced in this unit; kept as in the original.
static const u32 sBoomerangUnk[2] = {0, 0};
static const ActionParam sBoomerangParam = {6, 0};
static const u32 sBoomerangUnk2[2] = {0xEBEBEBE6, 0x10101010};
static const EffectSpec sDrainSpec = {0x597, 0, 0, 1.0f, 5, 0, 1, 4, 0x101, 0};
static const EffectSpec sBoomerangSpec = {0x58F, 0, -1, 1.0f, 4, 1, 1, 0, 1, 0};

// What a drained target carries (in ActionTarget's union).
struct DrainTarget {
    int mAmount;
    u8 unk4[6];
    s8 mGave;
};

class MotionStateCCUseToolBoomerang : public MotionStateCCAction {
public:
    MotionStateCCUseToolBoomerang(int tool, const ActionTargetList* targets);
    virtual void Update(CCreature* owner);
    virtual void Enter(CCreature* owner);
    virtual int GetId();

    /* 0x3F0 */ int mTool;
    /* 0x3F4 */ s16 mReturnFrame; // -1: nothing comes back
    /* 0x3F8 */ int mDrained;
};

MotionStateCCUseToolBoomerang::MotionStateCCUseToolBoomerang(int tool, const ActionTargetList* targets)
    : MotionStateCCAction(targets, &sBoomerangParam, 0x96, 1) {
    mTool = tool;
    mParam.a = 2;
    mParam.b = mTool;
}

void MotionStateCCUseToolBoomerang::Enter(CCreature* owner) {
    CCreature* target = FindCreature(mTargets[0].GetId());
    FaceTarget(owner);
    int start = MotionLength(0, owner->unk2);
    s16 travel = EffectCCrShotBoomerang::TravelFrames(owner, target);
    if (mTargets.mCount != 1) {
        HANG();
    }
    mTargets[0].Apply(owner, (s16)((s16)start + travel), &mParam);
    mReturnFrame = -1;
    mDrained = 0;
    if (mTool == 0x96) {
        const DrainTarget* drained = (const DrainTarget*)mTargets[0].mRaw;
        if (drained->mGave) {
            mReturnFrame = (s16)start + travel * 2;
            mDrained = drained->mAmount;
            EffectSpec drain = sDrainSpec;
            drain.unk4 = mReturnFrame;
            DropIfDead(new (4) EffectCCr(&drain, owner));
        }
    } else if (mTargets[0].mRaw[0xD] & 4) {
        FloatText* text = &owner->mFloatText;
        text->ShowColored(gMsgBoomerangMissed, gFloatTextColor);
    }
    EffectSpec spec = sBoomerangSpec;
    spec.unk4 = start;
    switch (mTool) {
    case 0x93:
        spec.mScale = 1.0f;
        spec.mVariant = 0;
        break;
    case 0x94:
        spec.mScale = 1.25f;
        spec.mVariant = 1;
        break;
    case 0x95:
        spec.mScale = 1.5f;
        spec.mVariant = 2;
        break;
    case 0x96:
        spec.mScale = 1.75f;
        spec.mVariant = 3;
        break;
    case 0x97:
        spec.mScale = 2.0f;
        spec.mVariant = 4;
        break;
    }
    EffectPtr<EffectCCrShotBoomerang> boomerang;
    boomerang.Set(new (4) EffectCCrShotBoomerang(&spec, owner, target, 4));
}

void MotionStateCCUseToolBoomerang::Update(CCreature* owner) {
    int ret = mReturnFrame;
    if ((s16)ret > 0 && ret == mPlayer.mCurFrame) {
        char text[0x40];
        ItemFormat(text, 0x40, gMsgAbsorbLife, mDrained);
        FloatText* ft = &owner->mFloatText;
        ft->unk90 = 0;
        u32 color = gFloatTextColor;
        ft->Show(text, &color);
    }
    MotionStateCCMES::Update(owner);
}

int MotionStateCCUseToolBoomerang::GetId() {
    return 0x26;
}
