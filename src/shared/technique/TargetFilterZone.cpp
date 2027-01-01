// Targets anywhere in the owner's area (alone and client).
#include "game/TargetFilter.h"

void TargetFilterZone::Collect(CCreature** out, TargetPredicate* predicate) {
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
        if (predicate && !predicate->Test(c)) {
            continue;
        }
        if (!Accept(c)) {
            continue;
        }
        Add(out, c);
    }
}

u8 TargetFilterZone::Unk08() {
    return 1;
}
