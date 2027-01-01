// A creature dodges (alone and client): shows the "dodged" message and, for
// the first five frames, sways the model sideways from its position.
#include "game/StateCC.h"

f32 NormalizeAngle(f32 angle);
extern "C" void MovePointAlongAngle(Vec3* pos, const f32* angle, f32 distance); // move along an angle
extern "C" const char* const gMsgDodged; // placeholder name

// Unreferenced in this unit; kept as in the original.
static const u32 sDodgedUnk[2] = {0xEBEBEBE6, 0x10101010};
static const f32 sSway[5] = {0.5f, 1.0f, 1.0f, 0.5f, 0.0f};

class MotionStateCCDodged : public MotionStateCCMES {
public:
    virtual void Update(CCreature* owner);
    virtual void Enter(CCreature* owner);
    virtual void Exit(CCreature* owner);
    virtual int GetId();
    virtual void ShowMessage(CCreature* owner);

    /* 0x98 */ f32 mAngle;
    /* 0x9C */ f32 mStartFacing;
};

void MotionStateCCDodged::Enter(CCreature* owner) {
    MotionStateCCMES::Enter(owner);
    ShowMessage(owner);
    owner->mDodgeFree = 0;
    mStartFacing = owner->mFacing;
}

// The frames played, as the s16 it is stored as.
static inline s16 FrameOf(const MotionPlayer& player) {
    return player.mCurFrame;
}

void MotionStateCCDodged::Update(CCreature* owner) {
    bool skip = owner->mModelId == 0x10E || owner->mModelId == 0x10F;
    if (!skip) {
        int frame = FrameOf(mPlayer);
        if ((s16)frame >= 0 && (s16)frame < 5) {
            Vec3 pos = owner->GetPosition();
            f32 angle = NormalizeAngle(mAngle + NormalizeAngle(1.5707964f));
            MovePointAlongAngle(&pos, &angle, 3.0f * sSway[(s16)frame]);
            owner->mModel->SetPosition(&pos);
        }
    }
    MotionStateCCMES::Update(owner);
}

void MotionStateCCDodged::Exit(CCreature* owner) {
    owner->mDodgeFree = 1;
}

void MotionStateCCDodged::ShowMessage(CCreature* owner) {
    FloatText* text = &owner->mFloatText;
    text->ShowColored(gMsgDodged, gFloatTextColor);
}

int MotionStateCCDodged::GetId() {
    return 0x62;
}
