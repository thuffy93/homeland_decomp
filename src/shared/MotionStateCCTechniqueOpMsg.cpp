// A technique that shows messages: one when it hits and one when it starts
// (the "operation" message), chosen by technique. Placeholder names.
#ifdef MODULE_ALONE
#include "alone/MotionStateCCTechniqueOpMsg.h"
#endif
#include "game/CCreature.h"
#include "game/StateCC.h"
#include "game/common.h"

extern "C" {
void CopyStringBounded(char* dst, const char* src, int size); // a bounded copy (main.dol)
int sprintf(char* buf, const char* format, ...);
unsigned long strlen(const char* s);
int ItemFormat(char* buf, int size, const char* fmt, ...); // Item.cpp
void FormatTechniqueMessages(MotionStateCCTechniqueOpMsg* state, int technique, const ActionTargetList* targets);
void SetTechniqueHitMessage(MotionStateCCTechniqueOpMsg* state, const char* message);
void SetTechniqueOpMessage(MotionStateCCTechniqueOpMsg* state, const char* message);
extern const u32 gFloatTextColor;
}
extern const char* gItemNames[];

MotionStateCCTechniqueOpMsg::MotionStateCCTechniqueOpMsg(int technique, const ActionTargetList* targets)
    : MotionStateCCTechnique(technique, targets) {
    FormatTechniqueMessages(this, technique, targets);
}

void MotionStateCCTechniqueOpMsg::Enter(CCreature* owner) {
    MotionStateCCTechnique::Enter(owner);
    ShowOpMessage(owner);
}

// The hit message shows on the hit frame (one later for technique 0x60).
void MotionStateCCTechniqueOpMsg::Update(CCreature* owner) {
    if (*(const s8*)mHitMessage) {
        if (mTechnique == 0x60) {
            s16 frame = mPlayer.CurFrame();
            if (frame + 1 == mPlayer.GetFrame()) {
                FloatText* text = &owner->mFloatText;
                text->ShowParamColored((const char*)mHitMessage, gFloatTextColor);
            }
        } else {
            s16 frame = mPlayer.CurFrame();
            if (frame == mPlayer.GetFrame()) {
                FloatText* text = &owner->mFloatText;
                text->ShowParamColored((const char*)mHitMessage, gFloatTextColor);
            }
        }
    }
    MotionStateCCMES::Update(owner);
}

extern "C" void SetTechniqueHitMessage(MotionStateCCTechniqueOpMsg* state, const char* message) {
    CopyStringBounded((char*)state->mHitMessage, message, 0x3E);
}

extern "C" void SetTechniqueOpMessage(MotionStateCCTechniqueOpMsg* state, const char* message) {
    CopyStringBounded(state->mMessage, message, 0x3E);
}

void MotionStateCCTechniqueOpMsg::ShowOpMessage(CCreature* owner) {
    if (*(const s8*)mMessage) {
        FloatText* text = &owner->mFloatText;
        text->ShowParamColored(mMessage, gFloatTextColor);
    }
}

extern const char* const gMsgStoleMoney; // (placeholder)
extern const char* const gMsgStoleItem; // (placeholder)
extern const char* const gMsgCannotStealMore; // (placeholder)
extern const char* const gMsgStealFailed; // (placeholder)
extern const char* const gMsgStripFailed; // (placeholder)
extern const char* const gMsgSmellyGel; // (placeholder)
extern const char* const gMsgStickyGel; // (placeholder)
extern const char* const gMsgSourGel; // (placeholder)
extern const char* const gMsgFireBreath; // (placeholder)
extern const char* const gMsgScorchingBreath; // (placeholder)
extern const char* const gMsgIceBreath; // (placeholder)
extern const char* const gMsgThunderousRoar; // (placeholder)
extern const char* const gMsgTerrifyingRoar; // (placeholder)
extern const char* const gMsgRoarOfPower; // (placeholder)
extern const char* const gMsgCopiedStrength; // (placeholder)
extern const char* const gMsgCopiedAgility; // (placeholder)
extern const char* const gMsgCopiedIntelligence; // (placeholder)
extern const char* const gMsgPhased; // (placeholder)
extern const char* const gMsgForceFieldRaised; // (placeholder)
extern const char* const gMsgAwkwardBeam; // (placeholder)
extern const char* const gMsgSplitFriendsBeam; // (placeholder)
extern const char* const gMsgMuscleRelaxBeam; // (placeholder)
extern const char* const gMsgRinseBeam; // (placeholder)
extern const char* const gMsgCalledFriends; // (placeholder)
extern const char* const gMsgConfusionGasSpray; // (placeholder)
extern const char* const gMsgConfusionGasSpread; // (placeholder)
extern const char* const gMsgBlindingGasSpray; // (placeholder)
extern const char* const gMsgBlindingGasSpread; // (placeholder)
extern const char* const gMsgSleepGasSpread; // (placeholder)
extern const char* const gMsgMouthSealGasSpread; // (placeholder)
extern const char* const gMsgPoisonGasSpread; // (placeholder)
extern const char* const gMsgDeadlyPoisonGasSpread; // (placeholder)
extern const char* const gMsgShuffleRay; // (placeholder)
extern const char* const gMsgShiftAwayRay; // (placeholder)
extern const char* const gMsgSwapPlacesRay; // (placeholder)
extern const char* const gMsgPullCloserRay; // (placeholder)
extern const char* const gMsgBlowAwayRay; // (placeholder)
extern const char* const gMsgSeparateRay; // (placeholder)
extern const char* const gMsgPoisonAttack; // (placeholder)
extern const char* const gMsgDeadlyPoisonAttack; // (placeholder)
extern const char* const gMsgFireAttack; // (placeholder)
extern const char* const gMsgLightningAttack; // (placeholder)
extern const char* const gMsgFreezingAttack; // (placeholder)
extern const char* const gMsgSureHitAttack; // (placeholder)
extern const char* const gMsgBlowAwayAttack; // (placeholder)
extern const char* const gMsgRummagedPockets; // (placeholder)
extern const char* const gMsgRummagedBags; // (placeholder)
extern const char* const gMsgSlippedHandIn; // (placeholder)
extern const char* const gMsgDimensionBeam; // (placeholder)
extern const char* const gMsgLetterSealCurse; // (placeholder)
extern const char* const gMsgRaisedLoudVoice; // (placeholder)
extern const char* const gMsgStrengthDrainCurse; // (placeholder)
extern const char* const gMsgEvilPrayer; // (placeholder)
extern const char* const gMsgDivideFailed; // (placeholder)
extern const char* const gMsgMultipliedItem; // (placeholder)
extern const char* const gMsgCouldNotMultiplyItem; // (placeholder)

#define T0(T, off) (*(const T*)((const u8*)&(*targets)[0] + (off)))

// The technique's main and operation messages, by technique.
#pragma push
#pragma opt_propagation off
extern "C" void FormatTechniqueMessages(MotionStateCCTechniqueOpMsg* state, int technique, const ActionTargetList* targets) {
    char text[0x40];
    char opText[0x40];
    text[0] = 0;
    const char* message = text;
    opText[0] = 0;
    const char* op = opText;
    const char* format;
    switch (technique) {
    case 0x73:
        op = gMsgRummagedPockets;
        if (targets->mCount != 1) {
            while (true) {
            }
        }
        if (T0(int, 0) != 0xD) {
            while (true) {
            }
        }
        if (T0(u8, 6) & 1) {
            break;
        }
        if (T0(u8, 6) & 4) {
            break;
        }
        switch (T0(u8, 0x10)) {
        case 0:
            ItemFormat(text, 0x3E, gMsgStoleMoney, T0(int, 8));
            break;
        case 1:
            sprintf(text, gMsgStealFailed);
            break;
        default:
            while (true) {
            }
        }
        break;
    case 0x1F:
        op = gMsgRummagedBags;
        if (targets->mCount != 1) {
            while (true) {
            }
        }
        if (T0(int, 0) != 0xE) {
            while (true) {
            }
        }
        if (T0(u8, 6) & 1) {
            break;
        }
        if (T0(u8, 6) & 4) {
            break;
        }
        switch (T0(u8, 0xA)) {
        case 0:
            sprintf(text, gMsgStoleItem, gItemNames[T0(u16, 8)]);
            break;
        case 1:
            sprintf(text, gMsgCannotStealMore);
            break;
        case 2:
            sprintf(text, gMsgStealFailed);
            break;
        default:
            while (true) {
            }
        }
        break;
    case 0x72:
        op = gMsgSlippedHandIn;
        if (T0(u8, 6) & 1) {
            break;
        }
        if (T0(u8, 6) & 4) {
            break;
        }
        if (T0(u8, 9) == 1) {
            sprintf(text, gMsgStripFailed);
        }
        break;
    case 0x8E:
        if (T0(u16, 8) == 0xFFFF) {
            sprintf(text, gMsgDivideFailed);
        }
        break;
    case 0x52:
        op = gMsgSmellyGel;
        break;
    case 0x53:
        op = gMsgStickyGel;
        break;
    case 0x54:
        op = gMsgSourGel;
        break;
    case 0x56:
        op = gMsgFireBreath;
        break;
    case 0x57:
        op = gMsgScorchingBreath;
        break;
    case 0x58:
        op = gMsgIceBreath;
        break;
    case 0x5E:
        op = gMsgThunderousRoar;
        break;
    case 0x5F:
        op = gMsgTerrifyingRoar;
        break;
    case 0x60:
        op = gMsgRoarOfPower;
        break;
    case 0x7D:
        format = gMsgCopiedStrength;
        goto named;
    case 0x7E:
        format = gMsgCopiedAgility;
        goto named;
    case 0x7F:
        format = gMsgCopiedIntelligence;
    named: {
        CCreature* target = FindCreature(T0(u16, 4));
        if (!target) {
            while (true) {
            }
        }
        sprintf(text, format, target->GetName());
        message = text;
        break;
    }
    case 0x5A:
        op = gMsgPhased;
        break;
    case 0x5B:
        op = gMsgForceFieldRaised;
        break;
    case 0x5C:
        op = gMsgDimensionBeam;
        break;
    case 0x65:
        op = gMsgAwkwardBeam;
        break;
    case 0x66:
        op = gMsgSplitFriendsBeam;
        break;
    case 0x67:
        op = gMsgMuscleRelaxBeam;
        break;
    case 0x68:
        op = gMsgRinseBeam;
        break;
    case 0x89:
        message = gMsgCalledFriends;
        break;
    case 0x74:
        op = gMsgConfusionGasSpray;
        break;
    case 0x75:
        op = gMsgConfusionGasSpread;
        break;
    case 0x76:
        op = gMsgBlindingGasSpray;
        break;
    case 0x77:
        op = gMsgBlindingGasSpread;
        break;
    case 0x78:
        op = gMsgSleepGasSpread;
        break;
    case 0x79:
        op = gMsgMouthSealGasSpread;
        break;
    case 0x7A:
        op = gMsgPoisonGasSpread;
        break;
    case 0x7B:
        op = gMsgDeadlyPoisonGasSpread;
        break;
    case 0x48:
        op = gMsgShuffleRay;
        break;
    case 0x45:
        op = gMsgShiftAwayRay;
        break;
    case 0x46:
        op = gMsgSwapPlacesRay;
        break;
    case 0x47:
        op = gMsgPullCloserRay;
        break;
    case 0x49:
    case 0x4B:
    case 0x4C:
    case 0x4D:
    case 0x4E:
        op = gMsgBlowAwayRay;
        break;
    case 0x4A:
        op = gMsgSeparateRay;
        break;
    case 0x4F:
        op = gMsgLetterSealCurse;
        break;
    case 0x50:
        op = gMsgRaisedLoudVoice;
        break;
    case 0x69:
        op = gMsgPoisonAttack;
        break;
    case 0x6A:
        op = gMsgDeadlyPoisonAttack;
        break;
    case 0x6B:
        op = gMsgFireAttack;
        break;
    case 0x6C:
        op = gMsgLightningAttack;
        break;
    case 0x6D:
        op = gMsgFreezingAttack;
        break;
    case 0x6E:
        op = gMsgSureHitAttack;
        break;
    case 0x6F:
        op = gMsgBlowAwayAttack;
        break;
    case 0x27:
        if (targets->mCount != 1) {
            while (true) {
            }
        }
        if (T0(int, 0) != 0x2F) {
            while (true) {
            }
        }
        if (!(T0(u8, 6) & 1) && !(T0(u8, 6) & 4) && T0(u16, 8) == 0) {
            op = gMsgCouldNotMultiplyItem;
            break;
        }
        sprintf(opText, gMsgMultipliedItem, gItemNames[T0(u16, 8)]);
        if (strlen(opText) >= 0x3E) {
            while (true) {
            }
        }
        break;
    case 0x81:
        op = gMsgStrengthDrainCurse;
        break;
    case 0x82:
        op = gMsgEvilPrayer;
        break;
    }
    SetTechniqueHitMessage(state, message);
    SetTechniqueOpMessage(state, op);
}
#pragma pop

int MotionStateCCTechniqueOpMsg::GetId() {
    return 0x2C;
}
