// The player controlled from this console (client): input, menus, action
// states and techniques. Placeholder names.
// NONMATCHING: draft, in progress.
#include "game/StateCCP.h"
#include "game/StateCMonster.h"
#include "game/MenuTechnique.h"

extern "C" {
void fn_3_29248(CControllablePlayer* player); // (CMyPlayer.cpp)
void fn_3_292A8(CControllablePlayer* player); // (CMyPlayer.cpp)
}

// Gains between two levels (CCreature.cpp).
struct LevelUpInfo {
    /* 0x00 */ s16 mLife;
    /* 0x02 */ s16 mPower;
    /* 0x04 */ s16 mForce;
    /* 0x06 */ s16 mMind;
    /* 0x08 */ s16 mAgility;
    /* 0x0C */ int mTechCount;
    /* 0x10 */ u8 mTechs[0x30];
};
class CLevelUpCreature : public CCreature {
public:
    void GetLevelUp(LevelUpInfo* out, u8 from, u8 to);
};

class StateCCPNormal : public ActionStateCCP {
public:
    virtual void Update(CControllablePlayer* owner);
    virtual void Enter(CControllablePlayer* owner);
    virtual void Exit(CControllablePlayer* owner);
    virtual int GetId();
};

// Takes the action-state buffer not in use.
void* operator new(u32 size, CControllablePlayer* owner) {
    u8* a = owner->mStates.mBufA;
    u8* b = owner->mStates.BufB();
    if (size > (u32)(b - a)) {
        while (true) {
        }
    }
    if ((u8*)owner->mStates.mState == a) {
        return b;
    }
    return a;
}

CControllablePlayer::CControllablePlayer(int id, int type, int a, int b, int c, int d, int e, s16 f,
                                         const u8* techs)
    : CPlayer(id, type, a, b, c, d, e, f) {
    mMenu = 0;
    m420 = 0.0f;
    m442 = 0;
    m43D = 0;
    mControlDelay = 8;
    mWarping = 0;
    mShownHp = mHp;
    mShownPower = mPower;
    mTarget42E = 0xFFFF;
    mPowerStep = 0;
    mHpStep = 0;
    m434 = mFacing;
    m444 = 0;
    mTechs.Add(TechniqueArray::CountIds(techs), techs);
    mTechsShown = mTechs;
    m4B8 = 0;
    m4BC = 0;
    m430 = 0;
    m4C0 = 0;
    fn_3_29248(this);
    ChangeState(this, new (this) StateCCPNormal);
}

void CControllablePlayer::V90() {
    fn_3_292A8(this);
    CCreature::V90();
}

void CControllablePlayer::UpdateShownHp() {
    if (mShownHp < mConditions.mCount) {
        if (mHpStep == 0) {
            mHpStep = (mConditions.mCount - mShownHp) / 30;
            if (mHpStep == 0) {
                mHpStep = 1;
            }
        }
        mShownHp += mHpStep;
        if (mShownHp > mConditions.mCount) {
            mShownHp = mConditions.mCount;
            mHpStep = 0;
        }
    } else if (mShownHp > mConditions.mCount) {
        if (mHpStep == 0) {
            mHpStep = (mShownHp - mConditions.mCount) / 7;
            if (mHpStep == 0) {
                mHpStep = 1;
            }
        }
        mShownHp -= mHpStep;
        if (mShownHp < mConditions.mCount) {
            mShownHp = mConditions.mCount;
            mHpStep = 0;
        }
    } else {
        mHpStep = 0;
    }
    if (mShownHp > mConditionMax) {
        mShownHp = mConditionMax;
        mHpStep = 0;
    }
}

void CControllablePlayer::UpdateShownPower() {
    if (mShownPower < mPower338) {
        if (mPowerStep == 0) {
            mPowerStep = (mPower338 - mShownPower) / 30;
            if (mPowerStep == 0) {
                mPowerStep = 1;
            }
        }
        mShownPower += mPowerStep;
        if (mShownPower > mPower338) {
            mShownPower = mPower338;
            mPowerStep = 0;
        }
    } else if (mShownPower > mPower338) {
        if (mPowerStep == 0) {
            mPowerStep = (mShownPower - mPower338) / 7;
            if (mPowerStep == 0) {
                mPowerStep = 1;
            }
        }
        mShownPower -= mPowerStep;
        if (mShownPower < mPower338) {
            mShownPower = mPower338;
            mPowerStep = 0;
        }
    } else {
        mPowerStep = 0;
    }
    if (mShownPower > mPowerMax33A) {
        mShownPower = mPowerMax33A;
        mPowerStep = 0;
    }
}

// Level changes: learns or forgets the techniques of the levels between.
void CControllablePlayer::SetStats(int a, int b, s16 c) {
    CPlayer::SetStats(a, b, c);
    LevelUpInfo info;
    ((CLevelUpCreature*)this)->GetLevelUp(&info, a, b);
    if ((u8)b > (u8)a) {
        mTechs.Add(info.mTechCount, info.mTechs);
    } else {
        mTechs.Remove(info.mTechCount, info.mTechs);
    }
    if (c != -1) {
        m4B8 = c;
    } else {
        mTechsShown = mTechs;
    }
}

void CControllablePlayer::SetControl(int a, int b, int c, int d) {
    mControlDelay = 7;
    CCreature::SetControl(a, b, c, d);
}

void CControllablePlayer::SetControlLater(int a, int b) {
    if (mControlDelay) {
        mControlDelay--;
    } else {
        SetControl(a, b, 0, 0);
    }
}
