// Fire damage. Placeholder names.
#include "game/Phenomenon.h"

PhenomenonFire::PhenomenonFire(int type, int amount, s16 power) : PhenomenonDamage(type, 1, amount, power) {}

PHENOMENON_DAMAGE_DEFINE(PhenomenonFire, 3)
