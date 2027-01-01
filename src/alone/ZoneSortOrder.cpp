// An alone unit with only the common header's statics (its other code was
// inlined or dropped).
#include "types.h"
#include "game/common.h"

// The order SZone's qsort compares by (set in src/shared/zone/SZone.cpp).
void* gZoneCreatureOrder;
