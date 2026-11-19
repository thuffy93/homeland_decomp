// A creature kind's base stats (client): its HP, MP and three stats from
// the player level table, the NPC table or the monster table by its
// class, plus its speed and size from the model table. Placeholder names.
#include "game/CCreature.h"

extern "C" int fn_3_85440(int kind); // the kind's creature class (Creature_2.cpp)

struct LevelStats {
    s16 mHp;
    s16 mMp;
    u8 mA;
    u8 mB;
    u8 mC;
    u8 pad;
};
void GetLevelStats(int cls, u8 level, LevelStats* out);

struct NpcStats {
    /* 0x00 */ s16 mHp;
    /* 0x02 */ s16 mMp;
    /* 0x04 */ u8 mA;
    /* 0x05 */ u8 mB;
    /* 0x06 */ u8 mC;
    /* 0x07 */ u8 unk7[0x1C - 7];
};
extern const NpcStats gNpcStats[6]; // kinds 0x21-0x26 (unk_00CEE4)

struct MonsterStats {
    /* 0x00 */ u8 unk0[0xC];
    /* 0x0C */ s16 mHp;
    /* 0x0E */ s16 mMp;
    /* 0x10 */ u8 unk10;
    /* 0x11 */ u8 mA;
    /* 0x12 */ u8 mB;
    /* 0x13 */ u8 mC;
    /* 0x14 */ u8 unk14[0x2C - 0x14];
};
extern const MonsterStats gMonsterStats[]; // kinds 0x27-0x147

struct CreatureBaseStats {
    /* 0x0 */ f32 mSize;
    /* 0x4 */ f32 mSpeed;
    /* 0x8 */ s16 mHp;
    /* 0xA */ s16 mMp;
    /* 0xC */ u8 mA;
    /* 0xD */ u8 mB;
    /* 0xE */ u8 mC;
};

f32 GetModelSize(int kind);

void GetBaseStats(int kind, CreatureBaseStats* out) {
    switch (fn_3_85440(kind)) {
    case 0x10: {
        LevelStats stats;
        GetLevelStats(kind, 1, &stats);
        out->mHp = stats.mHp;
        out->mMp = stats.mMp;
        out->mA = stats.mA;
        out->mB = stats.mB;
        out->mC = stats.mC;
        break;
    }
    case 0x20: {
        if (kind < 0x27 || kind > 0x147) {
            while (true) {
            }
        }
        MonsterStats stats = gMonsterStats[(u32)(kind - 0x27)];
        out->mHp = stats.mHp;
        out->mMp = stats.mMp;
        out->mA = stats.mA;
        out->mB = stats.mB;
        out->mC = stats.mC;
        break;
    }
    case 0x12: {
        if (kind < 0x21 || kind > 0x26) {
            while (true) {
            }
        }
        NpcStats stats = gNpcStats[(u32)(kind - 0x21)];
        out->mHp = stats.mHp;
        out->mMp = stats.mMp;
        out->mA = stats.mA;
        out->mB = stats.mB;
        out->mC = stats.mC;
        break;
    }
    default:
        out->mHp = 999;
        out->mMp = 999;
        out->mA = 0xFF;
        out->mB = 0xFF;
        out->mC = 0xFF;
        break;
    }
    out->mSpeed = gModelInfo[kind].mSpeed;
    out->mSize = GetModelSize(kind);
}

f32 GetModelSize(int kind) {
    return gModelInfo[kind].mSize * gModelInfo[kind].mScale;
}

f32 GetMassRatio(int a, int b) {
    return gModelInfo[a].mMass / gModelInfo[b].mMass;
}
