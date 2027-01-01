// Cold damage, with condition 4. Placeholder names.
#include "game/Phenomenon.h"

PhenomenonCold::PhenomenonCold(int type, int amount, s16 power, int condB, const AttackInfo& info)
    : PhenomenonDamage(type, 4, amount, power) {
    SetCondition(4, info, 0, condB);
}

PHENOMENON_DAMAGE_DEFINE(PhenomenonCold, 6)
