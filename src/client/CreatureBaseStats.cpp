// A creature kind's base stats (client, alone and server): its HP, MP and three stats from
// the player level table, the NPC table or the monster table by its
// class, plus its speed and size from the model table. Placeholder names.
#include "game/CCreature.h"

// The kind's creature class (client Creature_2.cpp).
#if defined(MODULE_ALONE)
extern "C" int CreatureKindClass(int kind);
#define KindClass CreatureKindClass
#elif defined(MODULE_SERVER)
extern "C" int CreatureKindClass(int kind);
#define KindClass CreatureKindClass
#else
extern "C" int CreatureKindClass(int kind);
#define KindClass CreatureKindClass
#endif

struct LevelStats {
    s16 mHp;
    s16 mMp;
    u8 mForce;
    u8 mAgility;
    u8 mMind;
    u8 pad;
};
void GetLevelStats(int cls, u8 level, LevelStats* out);


struct CreatureBaseStats {
    /* 0x0 */ f32 mSize;
    /* 0x4 */ f32 mSpeed;
    /* 0x8 */ s16 mHp;
    /* 0xA */ s16 mMp;
    /* 0xC */ u8 mForce;
    /* 0xD */ u8 mAgility;
    /* 0xE */ u8 mMind;
};

f32 GetModelSize(int kind);

void GetBaseStats(int kind, CreatureBaseStats* out) {
    switch (KindClass(kind)) {
    case 0x10: {
        LevelStats stats;
        GetLevelStats(kind, 1, &stats);
        out->mHp = stats.mHp;
        out->mMp = stats.mMp;
        out->mForce = stats.mForce;
        out->mAgility = stats.mAgility;
        out->mMind = stats.mMind;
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
        out->mForce = stats.mForce;
        out->mAgility = stats.mAgility;
        out->mMind = stats.mMind;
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
        out->mForce = stats.mForce;
        out->mAgility = stats.mAgility;
        out->mMind = stats.mMind;
        break;
    }
    default:
        out->mHp = 999;
        out->mMp = 999;
        out->mForce = 0xFF;
        out->mAgility = 0xFF;
        out->mMind = 0xFF;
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
