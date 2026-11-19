// A creature kind's base stats (client, alone and server): its HP, MP and three stats from
// the player level table, the NPC table or the monster table by its
// class, plus its speed and size from the model table. Placeholder names.
#include "game/CCreature.h"

// The kind's creature class (client Creature_2.cpp).
#if defined(MODULE_ALONE)
extern "C" int fn_2_1D610(int kind);
#define KindClass fn_2_1D610
#elif defined(MODULE_SERVER)
extern "C" int fn_4_E39A4(int kind);
#define KindClass fn_4_E39A4
#else
extern "C" int fn_3_85440(int kind);
#define KindClass fn_3_85440
#endif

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
    /* 0x07 */ u8 unk7[0xE - 7];
    /* 0x0E */ u8 mBase;
    /* 0x0F */ u8 mRates[13];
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
    /* 0x14 */ u8 unk14[0x1A - 0x14];
    /* 0x1A */ u8 mBase;
    /* 0x1B */ u8 mRates[13];
    /* 0x28 */ u8 unk28[0x2C - 0x28];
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
    switch (KindClass(kind)) {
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

#if defined(MODULE_ALONE) || defined(MODULE_SERVER)
// The hosts' per-class tables of a base value and 13 rates.
struct ClassStats {
    u8 mBase;
    u8 mRates[13];
};
extern const ClassStats gClassStats[0x20]; // kinds 1-0x20

// Rate idx (0-12) of a kind, or 100 for kinds without one.
int GetKindRate(int kind, int idx) {
    switch (KindClass(kind)) {
    case 0x10:
        if (kind < 1 || kind > 0x20) {
            while (true) {
            }
        }
        if (idx >= 13) {
            while (true) {
            }
        }
        return gClassStats[kind - 1].mRates[idx];
    case 0x12:
        if (kind < 0x21 || kind > 0x26) {
            while (true) {
            }
        }
        if (idx >= 13) {
            while (true) {
            }
        }
        return gNpcStats[kind - 0x21].mRates[idx];
    case 0x20:
        if (kind < 0x27 || kind > 0x147) {
            while (true) {
            }
        }
        if (idx >= 13) {
            while (true) {
            }
        }
        return gMonsterStats[kind - 0x27].mRates[idx];
    }
    return 100;
}

// A kind's base value.
int GetKindBase(int kind) {
    switch (KindClass(kind)) {
    case 0x10:
        if (kind < 1 || kind > 0x20) {
            while (true) {
            }
        }
        return gClassStats[kind - 1].mBase;
    case 0x12:
        if (kind < 0x21 || kind > 0x26) {
            while (true) {
            }
        }
        return gNpcStats[kind - 0x21].mBase;
    case 0x20:
        if (kind < 0x27 || kind > 0x147) {
            while (true) {
            }
        }
        return gMonsterStats[kind - 0x27].mBase;
    default:
        while (true) {
        }
    }
}
#endif

#ifndef MODULE_SERVER
f32 GetMassRatio(int a, int b) {
    return gModelInfo[a].mMass / gModelInfo[b].mMass;
}
#endif
