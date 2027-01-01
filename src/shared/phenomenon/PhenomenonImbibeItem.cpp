// Placeholder names.
#include "game/Phenomenon.h"

void PhenomenonImbibeItem::Apply(PhenomenonResult* out) {
    Phenomenon::Apply(out);
    out->mItem = mItem;
}

PHENOMENON_DEFINE_CG(PhenomenonImbibeItem, 0x2E)
