// Field feats (alone and client): up to three waves of a field effect
// around the caster, each with a screen shake and sound after the first;
// a message names the field at frame 15. Also defines the technique
// motion's default hit frame.
#include "game/StateCC.h"
#include "game/Effect.h"

void CreatureEffect(CCreature* creature, int a, int b, int c, int d, int e, int f); // CCreature.cpp
extern "C" void fn_8002A3F8(int id, const Vec3& pos, int a, int b, int c); // play a positioned effect

// Per field technique: waves and motion (CAbio.cpp, fn_3_C710). Placeholder.
struct FieldInfo {
    /* 0x0 */ u8 mTechnique;
    /* 0x1 */ u8 unk1;
    /* 0x2 */ u8 mWaves;
    /* 0x3 */ u8 unk3;
    /* 0x4 */ int mMotion;
};
const FieldInfo* GetFieldInfo(int technique);

// The field effect (EffectCCrField.cpp). Placeholder.
class EffectCCrField : public EffectCCr {
public:
    EffectCCrField(CCreature* owner, int kind, int a, int b, s16 frames);

    /* 0x30 */ u8 unk30[4];
};

// Field messages (unk_057F10.cpp). Placeholder names.
extern const char* const gMsgField2B_1;
extern const char* const gMsgField2B_2;
extern const char* const gMsgField2B;
extern const char* const gMsgField2C;
extern const char* const gMsgField2D_1;
extern const char* const gMsgField2D_2;
extern const char* const gMsgField2D;
extern const char* const gMsgField2E;
extern const char* const gMsgField2F;
extern const char* const gMsgField30;

static const int sUnk0[2] = {0, 0};
static const int sUnk8[2] = {6, 0};
static const u32 sUnk10[2] = {0xEBEBEBE6, 0x10101010};

struct FieldMessage {
    u8 mTechnique;
    const char* mMessage;
};
static FieldMessage sFieldMessages[] = {
    {0x2B, gMsgField2B_1}, {0x2C, gMsgField2C}, {0x2D, gMsgField2D_1}, {0x2E, gMsgField2E},
    {0x2F, gMsgField2F},   {0x30, gMsgField30}, {0x9E, gMsgField2B_1},
};

class MotionStateCCFeatField : public MotionStateCCTechnique {
public:
    MotionStateCCFeatField(int technique, const ActionTargetList* targets);
    virtual void Update(CCreature* owner);
    virtual void Enter(CCreature* owner);
    virtual void Exit(CCreature* owner);
    virtual int GetId();
    static const char* Message(int technique, s8 level);

    /* 0x3F4 */ s8 mWaves;
    /* 0x3F8 */ EffectCCrField* mEffects[3];
    /* 0x404 */ const char* mMessage;
};

MotionStateCCFeatField::MotionStateCCFeatField(int technique, const ActionTargetList* targets)
    : MotionStateCCTechnique(technique, targets) {
    const FieldInfo* info = GetFieldInfo(technique);
    mMotion = info->mMotion;
    mWaves = info->mWaves;
    for (int i = 0; i < 3; i++) {
        mEffects[i] = 0;
    }
}

void MotionStateCCFeatField::Enter(CCreature* owner) {
    MotionStateCCTechnique::Enter(owner);
    owner->mModel->mShadowOn = 0;
    if (mTargets.mCount != 1) {
        HANG();
    }
    mMessage = Message(mTechnique, mTargets[0].mField.mLevel);
}

void MotionStateCCFeatField::Exit(CCreature* owner) {
    MotionStateCCMES::Exit(owner);
    owner->mModel->mShadowOn = 1;
}

void MotionStateCCFeatField::Update(CCreature* owner) {
    MotionStateCCMES::Update(owner);
    s16 shake[3] = {0, 0x1B, 0x2C};
    s16 spawn[3] = {0xA, 0x17, 0x29};
    s16 next[3] = {0x1B, 0x2D, -1};
    if (mPlayer.mCurFrame == 15) {
        FloatText* text = &owner->mFloatText;
        text->ShowDefault(mMessage);
    }
    s16 frame;
    for (int i = 0; i < mWaves; i++) {
        if (shake[i] == mPlayer.CurFrame() && i > 0) {
            CreatureEffect(owner, 7, 2, 0, 1, 0, 1);
            owner->mModel->Shake(10.0f);
            fn_8002A3F8(0xCA, owner->GetPosition(), 100, 0, 1);
        }
        frame = spawn[i];
        if (frame == mPlayer.mCurFrame) {
            mEffects[i] = new (4) EffectCCrField(owner, mTargets[0].mField.mKind, 0, 0,
                                                 i == mWaves - 1 ? 0 : next[i] - frame);
            EffectCCrField*& e = mEffects[i];
            if (e && !e->mAlive) {
                delete e;
                e = 0;
            }
        }
    }
}

const char* MotionStateCCFeatField::Message(int technique, s8 level) {
    const char* message = 0;
    switch (technique) {
    case 0x2B:
    case 0x9E:
        switch (level) {
        case 1:
            return gMsgField2B_1;
        case 2:
            return gMsgField2B_2;
        case 3:
        default:
            return gMsgField2B;
        }
    case 0x2D:
        switch (level) {
        case 1:
            return gMsgField2D_1;
        case 2:
            return gMsgField2D_2;
        case 3:
        default:
            return gMsgField2D;
        }
    }
    for (int i = 0; i < 7; i++) {
        if (technique == sFieldMessages[i].mTechnique) {
            message = sFieldMessages[i].mMessage;
            break;
        }
    }
    if (!message) {
        HANG();
    }
    return message;
}

int MotionStateCCFeatField::GetId() {
    return 0x38;
}

// In alone this default is in another unit (0x5E2AC).
#ifndef MODULE_ALONE
int MotionStateCCTechnique::GetHitFrame(CCreature* owner, CCreature* target) {
    return mPlayer.GetFrame();
}
#endif
