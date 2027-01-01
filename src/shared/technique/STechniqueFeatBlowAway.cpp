// A technique (feat or spell) on the host. Placeholder names.
#include "game/STechnique.h"
#include "game/StateCC.h"

// This unit's .rodata starts with the {0, 0, 6, 0} words only.
static const u32 sRodataHead[4] = {0, 0, 6, 0};
#define GAME_HOSTRODATA_H
#include "shared/technique/STechniqueDirectAttack.inc"

// A script value (as in the script VM sources).
struct ScriptValue {
    ScriptValue() : mRaw(-1) {}
    int mRaw;
    static ScriptValue Make(int raw);
};

// A monster's list at +0x480 (placeholder).
struct MonsterList480 {
    void Clear(); // alone 0xCA85C
};

// What PhenomenonBlow reports past the common result (placeholder).
struct BlowAwayResult {
    /* 0x00 */ u8 unk0[0x19];
    /* 0x19 */ u8 mFlags; // 1: moved
};

// The blow-away feats: the target is knocked away (and the 0xAB-0xAD ones
// tell its script).
class STechniqueFeatBlowAway : public STechnique {
public:
    STechniqueFeatBlowAway(int id, int kind, u16 target);
    virtual void ApplyTo(SCreature* owner, SCreature* target, TechniqueMsg* msg);
    virtual void Execute(SCreature* owner, s16* time);
    virtual int V20(SCreature* owner, SCreature* target, bool flag);
    Phenomenon* MakePhenomenon(SCreature* owner, int id, SCreature* target, int arg);
    void Report(SCreature* target, bool moved);
    int Variant(SCreature* owner);
    int Rate(SCreature* owner, bool flag);

    /* 0x10 */ int mWait; // how long the target is knocked away
};

STechniqueFeatBlowAway::STechniqueFeatBlowAway(int id, int kind, u16 target) : STechnique(id, kind, target) {}

void STechniqueFeatBlowAway::Execute(SCreature* owner, s16* time) {
    Broadcast(owner);
    *time = VariantB(Variant(owner), owner->mModelId);
}

static void OnBlowEnd(SCreature* creature);

static inline bool BlowMoved(PhenomenonResult* r) {
    bool moved = false;
    if (!(r->mFlags & 1) && (((BlowAwayResult*)r)->mFlags & 1)) {
        moved = true;
    }
    return moved;
}

static inline bool StrokeMoved(PhenomenonResult* r) {
    bool moved = false;
    if (!(r->mFlags & 1) && (((BlowResult*)r)->mFlags & BlowResult::kMoved)) {
        moved = true;
    }
    return moved;
}

static inline int MaxInt(int a, int b) {
    return a > b ? a : b;
}

void STechniqueFeatBlowAway::ApplyTo(SCreature* owner, SCreature* target, TechniqueMsg* msg) {
    owner->OnTechniqueTarget(target);
    PhenomenonResult result;
    result.mFlags = 0;
    result.mDamageResult = 0;
    Phenomenon* phenomenon = MakePhenomenon(owner, mId, target, 0);
    target->Receive(phenomenon, &result, owner);
    delete phenomenon;
    msg->Add(&result);
    switch (mId) {
    case 0x1B:
    case 0x1C:
    case 0x1D:
    case 0xA4:
        if (owner->Base()->mPower >= (s16)AttackCost(owner->mRank, (u8)owner->mLevel)) {
            ((CCreature*)owner)->AddPower(-(s16)AttackCost(owner->mRank, (u8)owner->mLevel));
        }
        break;
    }
    int variant = Variant(owner);
    s16 frames = VariantA(variant, owner->mModelId);
    bool moved;
    if (mId != 0x70) {
        moved = BlowMoved(&result);
    } else {
        moved = StrokeMoved(&result);
    }
    if (moved) {
        mWait = frames + ((BlowResult*)&result)->mSteps;
        if (target->mHp > 0) {
            SMonster* monster = AsMonster(target);
            if (monster) {
                ((MonsterList480*)((u8*)monster + 0x480))->Clear();
            }
            mWait = MaxInt(mWait, VariantB(variant, owner->mModelId));
            target->SetNoWarp(mWait, OnBlowEnd);
        }
    }
    Report(target, moved);
}

Phenomenon* STechniqueFeatBlowAway::MakePhenomenon(SCreature* owner, int id, SCreature* target, int arg) {
    f32 distance = 0.0f;
    switch (id) {
    case 0x1E:
    case 0x47:
        return new PhenomenonBlow(mId, -30.0f, -1, 0, 2);
    case 0x1B:
    case 0xA4:
        return new PhenomenonBlow(mId, 20.0f, 0.18f * (s16)owner->Base()->GetAttack(0), 0, 2);
    case 0x1C:
        return new PhenomenonBlow(mId, 30.0f, 0.4f * (s16)owner->Base()->GetAttack(0), 0, 2);
    case 0x1D:
        return new PhenomenonBlow(mId, 20.0f, 0.45f * (s16)owner->Base()->GetAttack(0), 0, 2);
    case 0xAD:
        if ((int)target->mModelId != 0x258) {
            distance = -20.0f;
        }
        return new PhenomenonBlow(mId, distance, -1, 0, 2);
    case 0xAC:
        if ((int)target->mModelId == 0x258) {
            return new PhenomenonBlow(mId, distance, -1, 0, 2);
        }
    case 0xAB:
        return new PhenomenonBlow(mId, 20.0f, -1, 0, 2);
    case 0x70: {
        int variant = Variant(owner);
        return new PhenomenonStrokeBlow(0.75f * (s16)owner->Base()->GetAttack(1), VariantB(variant, owner->mModelId), 20.0f);
    }
    default:
        HANG();
    }
}

// When the knock-back ends.
static void OnBlowEnd(SCreature* creature) {
    creature->OnEscaped();
}

void STechniqueFeatBlowAway::Report(SCreature* target, bool moved) {
    ScriptValue args[2];
    switch (mId) {
    case 0xAB:
    case 0xAC:
    case 0xAD:
        args[0] = ScriptValue::Make((moved << 2) | 1);
        args[1] = ScriptValue::Make((mId << 2) | 1);
        target->StartOwnScript("onCTBlowAway", 2, args);
        break;
    }
}

int STechniqueFeatBlowAway::Variant(SCreature* owner) {
    switch (mId) {
    case 0x1B:
    case 0x1C:
    case 0xA4:
    case 0xAB:
    case 0xAC:
        return 0xD;
    case 0x1D:
        return 0xF;
    case 0x1E:
    case 0xAD:
        return 0xE;
    case 0x47:
    case 0x49:
    case 0x4A:
        return 0x13;
    case 0x70:
        return 0x3C;
    default:
        HANG();
    }
}

int STechniqueFeatBlowAway::V20(SCreature* owner, SCreature* target, bool flag) {
    Phenomenon* p = MakePhenomenon(owner, mId, 0, 0);
    int result = target->WouldReceive(owner, mId, p, flag ? 1 : 0);
    delete p;
    return result;
}

int STechniqueFeatBlowAway::Rate(SCreature* owner, bool flag) {
    return RateImpl(owner, flag);
}

// The AI's rating of these feats (TechniqueRates145B70.cpp).
int RateBlowAway(SCreature* owner, int id, SCreature* target, bool flag) {
    u16 targetId = 0xFFFF;
    if (target) {
        targetId = target->mId;
    }
    if (id < 1 || id >= 0xFB) {
        HANG();
    }
    STechniqueFeatBlowAway technique(id, gTechniqueInfo[id].mClass, targetId);
    return technique.Rate(owner, flag);
}
