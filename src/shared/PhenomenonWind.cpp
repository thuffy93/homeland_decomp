// Wind damage; it may also cause condition 6. Placeholder names.
#include "game/Phenomenon.h"

PhenomenonWind::PhenomenonWind(int type, int amount, s16 power, u8 withCondition, int condB,
                               const AttackInfo& info)
    : PhenomenonDamage(type, 2, amount, power) {
    if (withCondition) {
        SetCondition(6, info, 0, condB);
    }
}

PHENOMENON_DAMAGE_DEFINE(PhenomenonWind, 4)
