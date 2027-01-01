// A server unit with only the common header's statics (its other code was
// inlined or dropped), plus the zone sort's order global. Defining that
// global keeps the unit in the REL link (an initializer-only object is dropped).
#include "types.h"
#include "game/common.h"

// The order SZone's qsort compares by (set in src/shared/zone/SZone.cpp).
void* gZoneCreatureOrder;
