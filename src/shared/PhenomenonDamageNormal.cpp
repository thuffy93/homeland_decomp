// Damage with no element. Placeholder names.
#include "game/Phenomenon.h"

PhenomenonDamageNormal::PhenomenonDamageNormal(int type, int amount, s16 power)
    : PhenomenonDamage(type, 0, amount, power) {}

PHENOMENON_DAMAGE_DEFINE(PhenomenonDamageNormal, 2)
