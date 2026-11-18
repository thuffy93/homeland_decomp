// Living allies of the owner, other than the owner (alone and client).
#include "game/TargetFilter.h"

TargetFilterBind::TargetFilterBind(CCreature* owner) : TargetFilter(owner, 1) {}

void TargetFilterBind::Collect(CCreature** out, TargetPredicate* predicate) {
    Clear(out);
    for (CreatureIter it = AreaCreatures(mOwner->GetCamera()); it.mCur < it.mEnd; it.Next()) {
        CCreature* c = *it.mCur;
        if (c == mOwner) {
            continue;
        }
        if (c->mHp <= 0) {
            continue;
        }
        if (predicate && !predicate->Test(c)) {
            continue;
        }
        if (!mOwner->IsAlly(c)) {
            continue;
        }
        Add(out, c);
    }
}

u8 TargetFilterBind::Unk08() {
    return 0;
}
