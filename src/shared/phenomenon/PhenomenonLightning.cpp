// Lightning damage, with condition 3. Placeholder names.
#include "game/Phenomenon.h"

PhenomenonLightning::PhenomenonLightning(int type, int amount, s16 power, int condB, const AttackInfo& info)
    : PhenomenonDamage(type, 3, amount, power) {
    SetCondition(3, info, 0, condB);
}

PHENOMENON_DAMAGE_DEFINE(PhenomenonLightning, 5)
