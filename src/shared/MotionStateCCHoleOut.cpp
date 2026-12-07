// A creature comes out of a hole (alone and client): a hole effect and
// sounds, then from frame 25 the model rises over 10 frames.
#include "game/StateCC.h"
#include "game/Effect.h"

void CreatureEffect(CCreature* c, int anim, u8 priority, int mode, bool hold, int arg, int speed); // CCreature.cpp
void PlaySoundAt(int sound, const Vec3& pos, int volume, int delay); // placeholder name

static const EffectSpec sHoleSpec = {0x2274, 0, 0, 1.0f, 0, 1, 0, 0, 0, 0};

class MotionStateCCHoleOut : public MotionStateCCreature {
public:
    MotionStateCCHoleOut(int motion);
    virtual void Update(CCreature* owner);
    virtual void Enter(CCreature* owner);
    virtual void Exit(CCreature* owner);
    virtual int GetId();

    /* 0x04 */ s16 mFrame;
    /* 0x08 */ u8 unk8[0xC];
    /* 0x14 */ int mMotion; // 0xFF = none
};

MotionStateCCHoleOut::MotionStateCCHoleOut(int motion) {
    mMotion = motion;
}

void MotionStateCCHoleOut::Enter(CCreature* owner) {
    mFrame = 0;
    if (mMotion != 0xFF) {
        CreatureEffect(owner, mMotion, 2, 0, 0, 0, 1);
    }
    owner->mDodgeFree = 0;
    EffectSpec spec = sHoleSpec;
    EffectCCr* hole = new (4) EffectCCr(&spec, owner);
    if (hole && !hole->mAlive) {
        delete hole;
        hole = 0;
    }
    if (hole) {
        hole->mPersist = 1;
    }
    Vec3 pos = owner->GetPosition();
    PlaySoundAt(0x114, pos, 0x54, 0);
    PlaySoundAt(0x113, pos, 0x4C, 0x32);
    PlaySoundAt(0x11A, pos, 0x57, 0x19);
}

void MotionStateCCHoleOut::Update(CCreature* owner) {
    if (mFrame >= 60) {
        owner->ToIdleMotion();
        return;
    }
    Vec3 pos = owner->GetPosition();
    AppearanceCCreature* model = owner->mModel;
    if (mFrame >= 25) {
        if (mFrame < 35) {
            pos.y -= mFrame - 25;
        } else {
            pos.y -= 10.0f;
            owner->mFlags21 |= 0x10;
        }
    }
    model->SetPosition(&pos);
    mFrame++;
}

void MotionStateCCHoleOut::Exit(CCreature* owner) {
    owner->mFlags21 |= 0x10;
    owner->mFlags22 |= 4;
    owner->mDodgeFree = 1;
    if (mMotion != 0xFF) {
        owner->StopMotionEffect();
    }
}

int MotionStateCCHoleOut::GetId() {
    return 9;
}
