// Placeholder names.
#include "game/Phenomenon.h"

PhenomenonRevealForce::PhenomenonRevealForce() : Phenomenon(0x5A, 0x21) {}

void PhenomenonRevealForce::Apply(PhenomenonResult* out) {
    Phenomenon::Apply(out);
    out->mSuccess = 1;
}

PHENOMENON_DEFINE(PhenomenonRevealForce, 0x23)
