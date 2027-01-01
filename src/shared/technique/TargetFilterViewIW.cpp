// Targets within sight range of the owner, without the line-of-sight test
// (alone and client).
#include "game/TargetFilter.h"

f32 ReachDistance(CCreature* a, CCreature* b); // fn_3_86090 (placeholder)

void TargetFilterViewIW::Collect(CCreature** out, TargetPredicate* predicate) {
    Clear(out);
    for (CreatureIter it = AreaCreatures(mOwner->GetCamera()); it.mCur < it.mEnd; it.Next()) {
        CCreature* c = *it.mCur;
#ifdef TARGETFILTER_HOST
        CCreature* server = AsServerCreature(c);
        if (server && ServerStateId(server) == 2) {
            continue;
        }
#endif
        if (mMode == 0 && c->mHp <= 0) {
            continue;
        }
        if (mMode == 1 && (!c->mActive49 || (c->mFlags22 & 0x80))) {
            continue;
        }
        if (18.0f < ReachDistance(mOwner, c)) {
            continue;
        }
        if (predicate && !predicate->Test(c)) {
            continue;
        }
        if (!Accept(c)) {
            continue;
        }
        Add(out, c);
    }
}

u8 TargetFilterViewIW::Unk08() {
    return 1;
}
