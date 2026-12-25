// Living creatures within 18 and in the owner's line of sight that are
// its friends, or of kind 0x242 (alone and client).
#include "game/TargetFilter.h"
#include "game/Camera.h"

f32 CreatureDistance(CCreature* from, CCreature* to); // fn_3_86054 (placeholder)

static inline const Vec2& PosOf(CCreature* c) { return c->mPos; }

TargetFilterGarlic::TargetFilterGarlic(CCreature* owner) : TargetFilter(owner, 1) {}

// One creature: kept if alive, accepted by the predicate, within 18 units,
// in sight and friendly (or 0x242). As a helper taking the filter, the
// creature gets the original's register.
static inline void Consider(TargetFilterGarlic* f, CCreature** out, TargetPredicate* predicate, CCreature* c) {
    if (c->mHp <= 0) {
        return;
    }
    if (predicate && !predicate->Test(c)) {
        return;
    }
    if (18.0f < CreatureDistance(f->mOwner, c)) {
        return;
    }
    if (f->mOwner->GetCamera()->GetField()->IsBlocked(&PosOf(f->mOwner), &PosOf(c))) {
        return;
    }
    if (!f->mOwner->IsFriendOf(c) && (int)c->mModelId != 0x242) {
        return;
    }
    TargetFilter::Add(out, c);
}

void TargetFilterGarlic::Collect(CCreature** out, TargetPredicate* predicate) {
    Clear(out);
    for (CreatureIter it = AreaCreatures(mOwner->GetCamera()); it.mCur < it.mEnd; it.Next()) {
        Consider(this, out, predicate, *it.mCur);
    }
}

u8 TargetFilterGarlic::Unk08() {
    return 0;
}
