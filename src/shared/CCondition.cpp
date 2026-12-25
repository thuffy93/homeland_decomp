// CCondition, the client's status conditions (client and alone): a
// creature's conditions, the text that floats up when one starts or ends,
// and the conditions' names. Placeholder names.
#include "types.h"
#ifdef MODULE_ALONE
#include "alone/CCondition.h"
#endif
#include "game/CCreature.h"
#include "game/StateCC.h"
#include "game/common.h"

extern "C" {
int ItemFormat(char* buf, int size, const char* fmt, ...);
void CreatureWarpConditionOn(CCreature* c, int id); // a condition started (CCreature.cpp)
void CreatureWarpConditionOff(CCreature* c, int id); // a condition ended (CCreature.cpp)
extern const u32 gFloatTextGreen; // green (FloatText.cpp)
extern const u32 gFloatTextMagenta; // magenta (FloatText.cpp)

// The messages (ClientTexts.cpp).
extern const char* const gMsgTremorStart;
extern const char* const gMsgConfusionStart;
extern const char* const gMsgSlowStart;
extern const char* const gMsgBindStart;
extern const char* const gMsgSleepStart;
extern const char* const gMsgSeeInvisibleStart;
extern const char* const gMsgBlindStart;
extern const char* const gMsgHardOfHearingStart;
extern const char* const gMsgSharpHearingStart;
extern const char* const gMsgMouthSealStart;
extern const char* const gMsgLetterSealStart;
extern const char* const gMsgPoisonStart;
extern const char* const gMsgDeadlyPoisonStart;
extern const char* const gMsgTransformStart16;
extern const char* const gMsgTransformStart17;
extern const char* const gMsgTransformStart18;
extern const char* const gMsgStrengthUp;
extern const char* const gMsgAgilityUp;
extern const char* const gMsgIntelligenceUp;
extern const char* const gMsgStrengthDown;
extern const char* const gMsgAgilityDown;
extern const char* const gMsgIntelligenceDown;
extern const char* const gMsgTremorEnd;
extern const char* const gMsgConfusionEnd;
extern const char* const gMsgSlowEnd;
extern const char* const gMsgBindEnd;
extern const char* const gMsgSleepEnd;
extern const char* const gMsgInvisibleEnd;
extern const char* const gMsgSeeInvisibleEnd;
extern const char* const gMsgBlindEnd;
extern const char* const gMsgHardOfHearingEnd;
extern const char* const gMsgSharpHearingEnd;
extern const char* const gMsgMouthSealEnd;
extern const char* const gMsgLetterSealEnd;
extern const char* const gMsgPoisonEnd;
extern const char* const gMsgDeadlyPoisonEnd;
extern const char* const gMsgTransformEnd16;
extern const char* const gMsgTransformEnd17;
extern const char* const gMsgTransformEnd18;
extern const char* const gMsgStrengthNormal;
extern const char* const gMsgAgilityNormal;
extern const char* const gMsgIntelligenceNormal;
extern const char* const gMsgTremorResisted;
extern const char* const gMsgConfusionResisted;
extern const char* const gMsgSlowResisted;
extern const char* const gMsgBindResisted;
extern const char* const gMsgSleepResisted;
extern const char* const gMsgInvisibleNoEffect;
extern const char* const gMsgSeeInvisibleNoEffect;
extern const char* const gMsgBlindResisted;
extern const char* const gMsgHardOfHearingResisted;
extern const char* const gMsgSharpHearingNoEffect;
extern const char* const gMsgMouthSealResisted;
extern const char* const gMsgLetterSealResisted;
extern const char* const gMsgPoisonResisted;
extern const char* const gMsgDeadlyPoisonResisted;
extern const char* const gMsgNumbnessResisted;
extern const char* const gMsgTremorSlotText;
extern const char* const gMsgConfusionSlotText;
extern const char* const gMsgSlowSlotText;
extern const char* const gMsgBindSlotText;
extern const char* const gMsgSleepSlotText;
extern const char* const gMsgSeeInvisibleSlotText;
extern const char* const gMsgBlindSlotText;
extern const char* const gMsgMouthSealSlotText;
extern const char* const gMsgPoisonSlotText;
extern const char* const gMsgDeadlyPoisonSlotText;
}

CCondition::CCondition(CCreature* owner) {
    mOwner = owner;
}

void CCondition::Add(int id) {
    Set(Find(id), id);
}

void CCondition::Drop(int id) {
    Remove(Find(id));
}

void CCondition::DropAll() {
    for (int i = 0; i < 0x11; i++) {
        if (mSlots[i] != CONDITION_NONE) {
            Drop(mSlots[i]);
        }
    }
}

// A condition's text, with whether it's a bad one (shown magenta).
struct ConditionText {
    const char* mText;
    u8 mBad;
};

// The text when a condition starts (the STR/AGI/INT changes with their
// amount).
void CCondition::Play(int id, s8 amount) {
    ConditionText names[CONDITION_COUNT] = {
        {gMsgTremorStart, 1}, {gMsgConfusionStart, 1}, {gMsgSlowStart, 1}, {gMsgBindStart, 1},
        {gMsgSleepStart, 1}, {"", 0},                 {gMsgBlindStart, 1}, {gMsgHardOfHearingStart, 1},
        {gMsgSharpHearingStart, 0}, {gMsgLetterSealStart, 1}, {gMsgMouthSealStart, 1}, {gMsgPoisonStart, 1},
        {gMsgDeadlyPoisonStart, 1}, {gMsgStrengthUp, 0}, {gMsgAgilityUp, 0}, {gMsgIntelligenceUp, 0},
        {gMsgTransformStart16, 1}, {gMsgTransformStart17, 1}, {gMsgTransformStart18, 1}, {"", 0},
        {"", 0},                 {"", 0},                 {"", 0},                 {gMsgSeeInvisibleStart, 0},
        {"", 0},                 {"", 0},                 {"", 0},
    };
    const char* lowered[3] = {gMsgStrengthDown, gMsgAgilityDown, gMsgIntelligenceDown};
    if (id >= 13 && id <= 15) {
        char text[0x100];
        if (amount >= 0) {
            ItemFormat(text, 0xFF, names[id].mText, amount);
            mOwner->mFloatText.ShowDefault(text);
        } else {
            if (amount == -0x80) {
                amount = 0;
            }
            ItemFormat(text, 0xFF, lowered[id - 13], -amount);
            mOwner->mFloatText.ShowColored(text, gFloatTextMagenta);
        }
    } else if (names[id].mBad) {
        const char* text = names[id].mText;
        mOwner->mFloatText.ShowColored(text, gFloatTextMagenta);
    } else {
        mOwner->mFloatText.ShowDefault(names[id].mText);
    }
}

// The text when a condition ends.
void CCondition::PlayEnd(int id) {
    static const char* sEnded[CONDITION_COUNT] = {
        gMsgTremorEnd, gMsgConfusionEnd, gMsgSlowEnd, gMsgBindEnd, gMsgSleepEnd,
        gMsgInvisibleEnd, gMsgBlindEnd, gMsgHardOfHearingEnd, gMsgSharpHearingEnd, gMsgLetterSealEnd,
        gMsgMouthSealEnd, gMsgPoisonEnd, gMsgDeadlyPoisonEnd, gMsgStrengthNormal, gMsgAgilityNormal,
        gMsgIntelligenceNormal, gMsgTransformEnd16, gMsgTransformEnd17, gMsgTransformEnd18, "",
        "",                 "",                 "",                 gMsgSeeInvisibleEnd, "",
        "",                 "",
    };
    const char* text = sEnded[id];
    mOwner->mFloatText.ShowColored(text, gFloatTextGreen);
}

// A condition's name (in the action list; a kind-4 action of kind 2 has
// its own).
extern "C" const char* ConditionResistedText(int id, const ActionParam* param) {
    const char* names[CONDITION_COUNT] = {
        gMsgTremorResisted, gMsgConfusionResisted, gMsgSlowResisted, gMsgBindResisted, gMsgSleepResisted,
        gMsgInvisibleNoEffect, gMsgBlindResisted, gMsgHardOfHearingResisted, gMsgSharpHearingNoEffect, gMsgLetterSealResisted,
        gMsgMouthSealResisted, gMsgPoisonResisted, gMsgDeadlyPoisonResisted, 0,                  0,
        0,                  0,                  0,                  0,                  0,
        0,                  0,                  0,                  gMsgSeeInvisibleNoEffect, 0,
        0,                  0,
    };
    if (param->a == 4 && (u32)param->b == 2) {
        return gMsgNumbnessResisted;
    }
    return names[id];
}

// The name of the condition in a condition's slot (0: none).
const char* CCondition::SlotText(int id) {
    int now = mSlots[Find(id)];
    if (now == CONDITION_NONE) {
        return 0;
    }
    const char* names[CONDITION_COUNT] = {
        gMsgTremorSlotText, gMsgConfusionSlotText, gMsgSlowSlotText, gMsgBindSlotText, gMsgSleepSlotText,
        0,                  gMsgBlindSlotText, 0,                  0,                  0,
        gMsgMouthSealSlotText, gMsgPoisonSlotText, gMsgDeadlyPoisonSlotText, 0,                  0,
        0,                  0,                  0,                  0,                  0,
        0,                  0,                  0,                  gMsgSeeInvisibleSlotText, 0,
        0,                  0,
    };
    return names[now];
}

void CCondition::OnAdd(int id) {
    if (id < 0 || id >= CONDITION_COUNT) {
        while (true) {
        }
    }
    CreatureWarpConditionOn(mOwner, id);
}

void CCondition::OnRemove(int id) {
    if (id < 0 || id >= CONDITION_COUNT) {
        while (true) {
        }
    }
    CreatureWarpConditionOff(mOwner, id);
}
