// The "search treasure" feat (alone and client): marks every target with a
// pointer effect and a sound, then on the message frame says how many
// treasures were found (or that there are none, or that it can't search).
// NONMATCHING: Enter (98.6%): register allocation (the static spec address
// is held in r31 in the original).
#include "game/StateCC.h"
#include "game/Effect.h"

extern "C" int sprintf(char* buf, const char* fmt, ...);
extern "C" void FormatFullWidthNumber(int n, char* out); // formats a count
void PlaySoundAt(int sound, const Vec3& pos, int volume, int delay); // placeholder name
extern "C" const char* const gMsgTreasureFound; // placeholder names
extern "C" const char* const gMsgTreasureNone;
extern "C" const char* const gMsgTreasureCant;

static EffectSpec sMarkSpec = {0x661, 0, 0, 1.0f, 4, 2, 1, 1, 0x101, 0};

class MotionStateCCFeatSearchTreasure : public MotionStateCCTechnique {
public:
    MotionStateCCFeatSearchTreasure(int technique, const ActionTargetList* targets);
    virtual void Update(CCreature* owner);
    virtual void Enter(CCreature* owner);
    virtual int GetId();

    /* 0x3F4 */ s8 mSearched;
    /* 0x3F5 */ u8 mFound;
};

MotionStateCCFeatSearchTreasure::MotionStateCCFeatSearchTreasure(int technique, const ActionTargetList* targets)
    : MotionStateCCTechnique(technique, targets) {
    mSearched = 0;
}

void MotionStateCCFeatSearchTreasure::Enter(CCreature* owner) {
    Prepare(owner);
    sMarkSpec.unk4 = mPlayer.GetFrame();
    if (mTargets.mCount == 1 && mTargets[0].mKind == 0x3F) {
        return;
    }
    for (u32 i = 0; i < mTargets.mCount; i++) {
        CCreature* target = FindCreature(mTargets[i].mId);
        if (!target) {
            HANG();
        }
        if (mTargets[i].mKind != 0) {
            HANG();
        }
        EffectPtr<EffectCCrDirForCr> mark;
        mark.Set(new (4) EffectCCrDirForCr(&sMarkSpec, owner, target));
    }
    if (mTargets.mCount >= 1) {
        PlaySoundAt(0xCC, owner->GetPosition(), 100, sMarkSpec.unk4);
    }
    mSearched = 1;
    mFound = mTargets.mCount;
}

void MotionStateCCFeatSearchTreasure::Update(CCreature* owner) {
    s16 frame = mPlayer.CurFrame();
    if (frame == (s16)mPlayer.GetFrame()) {
        if (mSearched) {
            if (mFound) {
                char count[8];
                char text[0x40];
                FormatFullWidthNumber(mFound, count);
                sprintf(text, gMsgTreasureFound, count);
                FloatText* ft = &owner->mFloatText;
                ft->unk90 = 0;
                u32 color = gFloatTextColor;
                ft->Show(text, &color);
            } else {
                FloatText* ft = &owner->mFloatText;
                ft->ShowColored(gMsgTreasureNone, gFloatTextColor);
            }
        } else {
            FloatText* ft = &owner->mFloatText;
            ft->ShowColored(gMsgTreasureCant, gFloatTextColor);
        }
    }
    MotionStateCCMES::Update(owner);
}

int MotionStateCCFeatSearchTreasure::GetId() {
    return 0x43;
}
