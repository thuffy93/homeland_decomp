// A plain attack (alone and client): swings at the first target, triggering
// it on the motion's first frame, with the weapon's swing sound. Also holds
// CCreature::PlayAttackSound and its weapon sound tables.
#include "game/StateCC.h"

void PlaySoundAt(int sound, const Vec3& pos, int volume, int delay); // placeholder name

static const ActionParam sAttackParam = {0, 0};

class MotionStateCCAttack : public MotionStateCCActionWithMsg {
public:
    MotionStateCCAttack(const ActionTargetList* targets, int mode, const void* message);
    virtual void Update(CCreature* owner);
    virtual void Enter(CCreature* owner);
    virtual void Exit(CCreature* owner);
    virtual int GetId();
};

MotionStateCCAttack::MotionStateCCAttack(const ActionTargetList* targets, int mode, const void* message)
    : MotionStateCCActionWithMsg(targets, &sAttackParam, 0xE1, mode, message) {}

void MotionStateCCAttack::Enter(CCreature* owner) {
    mMotion = owner->UseAltSwing() ? 1 : 0;
    if (mTargets.mCount > 0) {
        if (mTargets[0].IsHit()) {
            owner->StartAttack(mMotion, FindCreature(mTargets[0].GetId()));
        }
    }
    MotionStateCCAction::Enter(owner);
    if (owner->mType & 0x10) {
        owner->mModel->EffectOn();
    }
    owner->PlayAttackSound(mPlayer.GetEndFrame());
}

void MotionStateCCAttack::Exit(CCreature* owner) {
    if (owner->mType & 0x10) {
        owner->mModel->EffectOff();
    }
    MotionStateCCMES::Exit(owner);
}

void MotionStateCCAttack::Update(CCreature* owner) {
    if (mPlayer.mTick == 0 && mTargets.mCount > 0) {
        mTargets[0].Trigger(owner);
    }
    MotionStateCCActionWithMsg::Update(owner);
}

static int WeaponSound(int weaponKind);
static int BareHandSound(int kind);
static int SwingDelay(int kind, u8 alt);

void CCreature::PlayAttackSound(int frame) {
    CreatureWeapon* weapon = GetWeapon();
    if (weapon && ((CreatureStatus*)GetStatus())->mState == 0x21) {
        int item;
        int kind = mModel->GetWeaponKind();
        item = weapon->mItem;
        u8 alt = UseAltSwing();
        if (item != 0) {
            u8 weaponKind = gItemTable[item - 1].mWeaponKind;
            s16 delay = frame + SwingDelay(kind, alt);
            PlaySoundAt(WeaponSound(weaponKind), GetPosition(), 100, delay);
        } else {
            s16 delay = frame + SwingDelay(kind, alt);
            PlaySoundAt(BareHandSound(kind), GetPosition(), 100, delay);
        }
    }
}

// Swing sound by weapon kind (-1 = none).
static const int sWeaponSounds[20] = {
    -1, 0x5B, 0x60, 0x63, 0x56, 0x55, 0x5F, 0x5E, 0x5C, 0x57,
    0x54, 0x62, 0x58, 0x5D, -1, 0x5A, 0x59, 0x60, 0x5F, 0x53,
};

static int WeaponSound(int weaponKind) {
    return sWeaponSounds[weaponKind];
}

struct KindSound {
    int mKind;
    int mSound;
};

// Bare-hand swing sound by creature kind.
static const KindSound sBareHandSounds[27] = {
    {0x00, 0x4E}, {0x01, 0x3A}, {0x02, 0x3B}, {0x03, 0x51}, {0x04, 0x40}, {0x05, 0x37}, {0x06, 0x4F},
    {0x07, 0x33}, {0x08, 0x42}, {0x09, 0x49}, {0x0A, 0x31}, {0x0B, 0x50}, {0x0C, 0x34}, {0x0D, 0x2D},
    {0x0E, 0x40}, {0x0F, 0x40}, {0x10, 0x40}, {0x11, 0x50}, {0x13, 0x31}, {0x8C, 0x51}, {0x16, 0x42},
    {0x17, 0x4F}, {0x19, 0x43}, {0x1A, 0x33}, {0x14, 0x51}, {0x15, 0x3A}, {0x1B, 0x3A},
};

static int BareHandSound(int kind) {
    for (int i = 0; i < 27; i++) {
        if (kind == sBareHandSounds[i].mKind) {
            return sBareHandSounds[i].mSound;
        }
    }
    return 0x4E;
}

struct KindDelay {
    int mKind;
    s16 mDelay;
    s16 mAltDelay;
};

// Frames from the swing's start to its sound, by creature kind.
static const KindDelay sSwingDelays[27] = {
    {0x00, 11, 11}, {0x01, 9, 9}, {0x02, 4, 4}, {0x03, 3, 3}, {0x04, 12, 12}, {0x05, 8, 8},
    {0x06, 8, 8}, {0x07, 7, 7}, {0x08, 5, 5}, {0x09, 9, 9}, {0x0A, 15, 15}, {0x0B, 4, 4},
    {0x0C, 9, 9}, {0x0D, 9, 9}, {0x0E, 12, 12}, {0x0F, 12, 12}, {0x10, 12, 12}, {0x11, 4, 4},
    {0x13, 15, 15}, {0x8C, 0, 0}, {0x16, 0, 0}, {0x17, 0, 0}, {0x19, 0, 0}, {0x1A, 7, 7},
    {0x14, 3, 3}, {0x15, 9, 9}, {0x1B, 9, 9},
};

static int SwingDelay(int kind, u8 alt) {
    for (int i = 0; i < 27; i++) {
        if (kind == sSwingDelays[i].mKind) {
            if (alt) {
                return sSwingDelays[i].mAltDelay;
            }
            return sSwingDelays[i].mDelay;
        }
    }
    return 0;
}

int MotionStateCCAttack::GetId() {
    return 0x1A;
}
