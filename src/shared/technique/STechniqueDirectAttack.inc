// Shared by the direct attack units (STechniqueFeatDirectAttack.cpp,
// STechniqueFeatDirectAttackNTimes.cpp). Placeholder names.

extern "C" double pow(double x, double y);

// The constants that start host units' .rodata (unreferenced, except that
// StateSCreatureAttack's constructor copies its first two words as an
// action key's kind and argument).
#include "game/HostRodata.h"

struct ActionKindArg {
    int mKind;
    int mArg;
};
#define sAttackKind (*(const ActionKindArg*)sRodataHead)

// Whether a technique is a plain physical attack that costs power
// (Creature.cpp; placeholder).
u8 IsPowerAttack(int id); // fn_2_C1B4

SItem* PlayerEquipped(SAccountPlayer* player, int slot); // fn_2_AAD48

// The power a direct attack costs: from the owner's level and skill
// (placeholder names).
inline int AttackCost(int skill, u8 level) {
    int base;
    if (skill == 0) {
        return 0;
    }
    switch (level) {
    case 1:
    case 2:
    case 3:
        base = 14;
        break;
    default:
        base = 13.5 * (level - 1) - 23.5;
        break;
    }
    f32 p = pow((f32)((skill - 1) / 33.0), 0.26f);
    int cost = base * (1.0 + skill / 12.0f) / (3.0 + 37.0 * (1.0 - p));
    return cost < 1 ? 1 : cost;
}

// Whether the result is a hit, and its damage.
inline u8 ResultHit(PhenomenonResult* r) {
    if (r->mFlags & 1) {
        return 0;
    }
    if (r->mFlags & 4) {
        return 0;
    }
    switch (r->mType) {
    case 0x28:
        return (r->mBlowDamageFlags[0] >> 1) & 1;
    case 2:
    case 3:
    case 4:
    case 5:
    case 6:
        return (r->mDamageFlags >> 1) & 1;
    }
    return 0;
}

inline int ResultDamage(PhenomenonResult* r) {
    if (r->mFlags & 1) {
        return 0;
    }
    if (r->mFlags & 4) {
        return 0;
    }
    switch (r->mType) {
    case 0x28:
        return *(s16*)&r->mDamage;
    case 2:
    case 3:
    case 4:
    case 5:
    case 6:
        return r->mDamage;
    }
    return 0;
}
