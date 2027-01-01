// Technique helpers (client, alone Creature.cpp and server SAbio.cpp):
// names, the MP cost after the equipment's discount, the sort order (not
// in the server) and the field feats, plus the per-weapon-kind tables
// CControllablePlayer reads. Placeholder names.
#ifdef MODULE_SERVER
#include "game/SCreature.h"
typedef SCreature AbioCreature;
struct TechniqueInfo {
    /* 0x00 */ u8 unk0[0x14];
};
extern const TechniqueInfo gTechniqueInfo[];
#else
#include "game/StateCC.h"
typedef CCreature AbioCreature;
#endif

#if defined(MODULE_ALONE) || defined(MODULE_SERVER)
#define IsTechniqueFlagged IsPowerAttack // (alone's name, as STechniqueDirectAttack)
#define HAS_TECHNIQUE_C14C
#define gTechniqueNames gTechniqueMasks // (the host modules' name for the table)
#endif

extern "C" {
char* strcpy(char* dst, const char* src);
char* strcat(char* dst, const char* src);
void qsort(void* base, unsigned long count, unsigned long size, int (*compare)(const void*, const void*));
extern const char* gMsgSpellNameSuffix; // the suffix of spell names (main.dol)
}
extern const char* const gTechniqueNames[]; // (CAbio_2.cpp)
int SumItemBonus(const u16* items, int kind);

struct FieldInfo {
    /* 0x0 */ u8 mTechnique;
    /* 0x1 */ u8 mField;
    /* 0x2 */ u8 mWaves;
    /* 0x3 */ u8 unk3;
    /* 0x4 */ int mMotion;
};

#ifndef MODULE_SERVER
// The sort key of each technique (SortTechniques).
static const u8 sTechniqueOrder[252] = {
    0x00, 0xFA, 0x8C, 0x01, 0x02, 0x17, 0x18, 0x19, 0x1A, 0x1B, 0x1C, 0x1D, 0x1E, 0x1F, 0x20, 0x21,
    0x22, 0x23, 0x24, 0x25, 0x26, 0x27, 0x28, 0x29, 0x2A, 0x2B, 0x2C, 0x2D, 0x2E, 0x2F, 0x30, 0x31,
    0x32, 0x33, 0x34, 0x35, 0x36, 0x37, 0x38, 0x39, 0x3A, 0x3B, 0x3C, 0x3D, 0x3E, 0x3F, 0x40, 0x41,
    0x42, 0x43, 0x44, 0x45, 0x46, 0x47, 0x48, 0x49, 0x4A, 0x4B, 0x4C, 0x4D, 0x4E, 0x50, 0x4F, 0x51,
    0x52, 0x53, 0x54, 0x55, 0x56, 0x8D, 0x8E, 0x8F, 0x90, 0x91, 0x92, 0x93, 0x94, 0x95, 0x96, 0x97,
    0x98, 0x99, 0x9A, 0x9B, 0x9C, 0x9D, 0x9E, 0x9F, 0xA0, 0xA1, 0xA3, 0xA2, 0xA4, 0xA5, 0xA6, 0xA7,
    0xA8, 0xA9, 0xAA, 0xAB, 0xAC, 0xAD, 0xAE, 0xAF, 0xB0, 0xB1, 0xB2, 0xB3, 0xB4, 0xB5, 0xB6, 0xB7,
    0xB8, 0xB9, 0xBA, 0xBB, 0xBC, 0xBD, 0xBE, 0xBF, 0xC0, 0xC1, 0xC2, 0xC3, 0xC4, 0xC5, 0xC6, 0xC7,
    0xC8, 0xC9, 0xCA, 0xCB, 0xCC, 0xCD, 0xCE, 0xCF, 0xD0, 0xD1, 0xD2, 0xD3, 0xD4, 0xD5, 0xD6, 0xD7,
    0xD8, 0xD9, 0xDA, 0xDB, 0xDF, 0xDC, 0x57, 0xE0, 0xE1, 0xE2, 0xE3, 0xE4, 0xE5, 0x05, 0x06, 0x07,
    0x08, 0x09, 0x0A, 0x0B, 0x0C, 0x0D, 0x0E, 0x0F, 0x10, 0x11, 0x12, 0x13, 0x14, 0x15, 0x16, 0x04,
    0x58, 0x59, 0x5A, 0x5B, 0x5C, 0x5D, 0x5E, 0x5F, 0x60, 0x61, 0x62, 0x63, 0x64, 0x65, 0x66, 0x67,
    0x68, 0x69, 0x6A, 0x6B, 0x6C, 0x6D, 0x6E, 0x6F, 0x70, 0x71, 0x72, 0x73, 0x74, 0x75, 0x76, 0x77,
    0x78, 0x79, 0x7A, 0x7B, 0x7C, 0x7D, 0x7E, 0x7F, 0x80, 0x81, 0x82, 0x83, 0x84, 0x85, 0x86, 0x87,
    0x88, 0x89, 0x8A, 0x8B, 0xE6, 0xE7, 0xE8, 0xE9, 0xEA, 0xEB, 0xEC, 0xED, 0xEE, 0xEF, 0xDD, 0xDE,
    0x03, 0xF0, 0xF1, 0xF2, 0xF3, 0xF4, 0xF5, 0xF6, 0xF7, 0xF8, 0xF9, 0x00,
};
#endif

// The field feats.
static const FieldInfo sFieldInfo[7] = {
    {0x2B, 0x13, 1, 3, 0x40},
    {0x2C, 0x13, 3, 3, 0x41},
    {0x2D, 0x14, 1, 3, 0x42},
    {0x2E, 0x14, 3, 3, 0x43},
    {0x2F, 0x15, 1, 1, 0x44},
    {0x30, 0x16, 1, 1, 0x45},
    {0x9E, 0x13, 1, 3, 0x40},
};

// Per weapon kind (CControllablePlayer.cpp). Placeholder names.
extern const s8 gGroundRevival[17] = {80, 80, 20, -1, -1, -1, 20, -1, -1, -1, -1, -1, -1, -1, -1, -1, -1};
extern const f32 gGroundRecoverRate[17] = {1.5f, 1.0f, 1.5f, 0.625f, 0.625f, 1.0f, 1.5f, 0.5f, -1.0f,
                                      0.5f, -1.0f, -1.0f, -1.0f, -1.0f, -1.0f, -1.0f, -1.0f};
extern const f32 gGroundRecoverAllRate[17] = {-1.0f, -1.0f, -1.0f, -1.0f, -1.0f, 0.5f, 1.0f, 0.2f, -1.0f,
                                      -1.0f, -1.0f, -1.0f, -1.0f, -1.0f, -1.0f, -1.0f, -1.0f};
extern const int gGroundBlindness[17] = {-1, -1, 5, 10, 0, -1, -1, -1, -1, -1, -1, -1, -1, -1, -1, -1, -1};
extern const f32 gGroundShotRate[17] = {-1.0f, -1.0f, -1.0f, -1.0f, -1.0f, 0.7f, 1.0f, 0.3f, -1.0f,
                                      -1.0f, 0.3f, -1.0f, -1.0f, -1.0f, -1.0f, -1.0f, -1.0f};

static char sNameBuffer[0x84];

static inline bool IsSpell(int technique) {
    bool spell = false;
    if (technique >= 0xB0 && technique <= 0xF0) {
        spell = true;
    }
    return spell;
}

const char* AbioName(int id) {
    if (IsSpell(id)) {
        strcpy(sNameBuffer, gTechniqueNames[id]);
        strcat(sNameBuffer, gMsgSpellNameSuffix);
        return sNameBuffer;
    }
    return gTechniqueNames[id];
}

#ifdef HAS_TECHNIQUE_C14C
// Whether the technique is a spell or one of 0xF1-0xF4, other than 0xE2,
// 0xEE and 0xEF (SCreature.cpp).
static inline bool IsF1ToF4(int technique) {
    bool in = false;
    if (technique >= 0xF1 && technique <= 0xF4) {
        in = true;
    }
    return in;
}

u8 TechniqueC14C(int technique) {
    if (IsSpell(technique) || IsF1ToF4(technique)) {
        if (technique != 0xE2 && technique != 0xEE && technique != 0xEF) {
            return 1;
        }
    }
    return 0;
}
#endif

u8 IsTechniqueFlagged(int id) {
    switch (id) {
    case 0x18:
    case 0x1B:
    case 0x1C:
    case 0x1D:
    case 0x28:
    case 0x29:
    case 0x2A:
    case 0xA4:
    case 0xAA:
    case 0xAF:
        return 1;
    }
    return 0;
}

s16 AddClamped(s16* value, int delta, s16 min, s16 max);

// The technique's MP cost for the creature: spells cost less with
// equipment that lowers it (bonus 13), but at least 1.
s16 TechniqueCost(AbioCreature* creature, int technique) {
    if (technique < 1 || technique >= 0xFB) {
        HANG();
    }
    s16 cost = gTechniqueInfo[technique].unk0[1];
    if (IsSpell(technique) && creature->V48()) {
        int discount = SumItemBonus(creature->V48(), 0xD);
        if (cost > 0) {
            AddClamped(&cost, -discount, 1, 999);
        }
    }
    return cost;
}

#ifdef MODULE_SERVER
u16* Creature::V48() {
    return 0;
}
#else
u16* Creature::V48() {
    return 0;
}

int CompareTechniques(const void* a, const void* b);

void SortTechniques(u8* techniques, int count) {
    qsort(techniques, count, 1, CompareTechniques);
}

int CompareTechniques(const void* a, const void* b) {
    u8 x = sTechniqueOrder[*(const u8*)a];
    u8 y = sTechniqueOrder[*(const u8*)b];
    if (x < y) {
        return -1;
    }
    return x > y;
}
#endif

const FieldInfo* GetFieldInfo(int technique) {
    const FieldInfo* found = 0;
    for (int i = 0; i < 7; i++) {
        if (technique == sFieldInfo[i].mTechnique) {
            found = &sFieldInfo[i];
            break;
        }
    }
    if (!found) {
        while (true) {
        }
    }
    return found;
}

s16 AddClamped(s16* value, int delta, s16 min, s16 max) {
    int n = *value + delta;
    if (delta < 0) {
        if (n < min) {
            n = min;
        }
    } else if (n > max) {
        n = max;
    }
    *value = n;
    return *value;
}
