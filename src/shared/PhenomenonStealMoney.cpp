// A monster steals money from a player: the chance falls with the
// player's agility; the amount is 50-70% of the monster's money, at most
// what the player has. Placeholder names.
#include "game/Phenomenon.h"
#include "game/Random.h"

static const u32 sUnused[4] = {0, 0, 6, 0};
static const f32 sChanceDiff[4] = {-45.0f, -16.0f, 20.0f, 60.0f};
static const f32 sRate[4] = {0.05f, 0.55f, 0.65f, 0.95f};

// gMonsterStats as far as the money (CCreature.h's MonsterStats has no
// field for it yet).
struct MonsterMoney {
    /* 0x00 */ u8 unk0[8];
    /* 0x08 */ int mMoney;
    /* 0x0C */ u8 unkC[0x2C - 0xC];
};

PhenomenonStealMoney::PhenomenonStealMoney(int chance) : Phenomenon(0x5A, 0x21) {
    mChance = chance;
}

void PhenomenonStealMoney::Apply(PhenomenonResult* out) {
    if (!(mSource->mType & 0x20)) {
        HANG();
    }
    if (!(mTarget->mType & 0x10)) {
        HANG();
    }
    Phenomenon::Apply(out);
    if (!mTarget->V150()) {
        out->mFailed = 1;
        return;
    }
    f32 rate = PhenomenonInterp(sChanceDiff, sRate, mChance - (u8)mTarget->Base()->GetAgility());
    if (fn_8001A790(&lbl_801ACAA4, rate)) {
        SAccountPlayer* player = ToAccountPlayer(mTarget);
        int kind = mSource->unk2;
        if (kind < 0x27 || kind > 0x147) {
            HANG();
        }
        const MonsterMoney* all = (const MonsterMoney*)gMonsterStats;
        int base = (f32)all[kind - 0x27].mMoney;
        int amount = base * fn_8001AA98(&lbl_801ACAA4, 0.5f, 0.7f);
        int money = player->GetMoney();
        amount = amount < money ? amount : money;
        amount = amount > 0 ? amount : 0;
        if (amount < 0) {
            HANG();
        }
        if (amount > player->GetMoney()) {
            HANG();
        }
        player->AddMoney(-amount, 0);
        out->mValue = amount;
        out->mValueC = player->GetMoney();
        out->mFailed = 0;
    } else {
        out->mFailed = 1;
    }
}

PHENOMENON_DEFINE_CG(PhenomenonStealMoney, 0xD)
