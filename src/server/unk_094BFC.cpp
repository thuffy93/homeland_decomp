// A server unit with only the common header's statics (its other code was
// inlined or dropped). Initializer-only: the REL link drops it when built
// from source, so it stays NonMatching.
#include "types.h"
#include "game/common.h"
