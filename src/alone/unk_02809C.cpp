// An alone unit with only the common header's statics (its other code was
// inlined or dropped).
// NONMATCHING (link only): the code matches, but nothing references this
// object, so the REL link (-strip_partial) drops it, as client/unk_091DAC.
#include "types.h"
#include "game/common.h"
