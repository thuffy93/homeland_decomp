// Living creatures within 2 of the owner that can be connected to (alone
// and client).
#include "game/TargetFilter.h"

f32 ReachDistance(CCreature* a, CCreature* b); // fn_3_86090 (placeholder)

void TargetFilterConnectable::Collect(CCreature** out, TargetPredicate* predicate) {
    Clear(out);
    for (CreatureIter it = AreaCreatures(mOwner->GetCamera()); it.mCur < it.mEnd; it.Next()) {
        CCreature* c = *it.mCur;
#ifdef TARGETFILTER_HOST
        CCreature* server = AsServerCreature(c);
        if (server && ServerStateId(server) == 2) {
            continue;
        }
#endif
        if (c == mOwner) {
            continue;
        }
        if (c->mHp <= 0) {
            continue;
        }
        if (predicate && !predicate->Test(c)) {
            continue;
        }
        if (ReachDistance(mOwner, c) > 2.0f) {
            continue;
        }
        if (!c->CanConnect()) {
            continue;
        }
        Add(out, c);
    }
}

u8 TargetFilterConnectable::Unk08() {
    return 0;
}
