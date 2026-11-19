// Placeholder names.
#include "game/Phenomenon.h"

PhenomenonCallEnemy::PhenomenonCallEnemy(SCreature* caller, u16 id, s8 near)
    : Phenomenon(0x5A, 0x21), mCaller(caller), mCalledId(id), mNear(near) {}

void PhenomenonCallEnemy::Apply(PhenomenonResult* out) {
    Phenomenon::Apply(out);
    SCreature* called = mCaller->mZone->Find(mCalledId);
    if (called) {
        if (mNear) {
            MoveAlgorithm::Call(mCaller, called, mNear, 50.0f);
        } else {
            MoveAlgorithm::Call(mCaller, called, mNear, 50000.0f);
        }
    }
}

PHENOMENON_DEFINE(PhenomenonCallEnemy, 0x3B)
