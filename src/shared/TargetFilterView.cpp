// Targets the owner can see: within 18 (20 for filters with flags 0x10)
// and in line of sight, unless the owner or the target is a sentinel
// (alone and client).
#include "game/TargetFilter.h"
#include "game/Camera.h"

f32 ReachDistance(CCreature* a, CCreature* b); // fn_3_86090 (placeholder)

static inline const Vec2& PosOf(CCreature* c) { return c->mPos; }

static inline u8 IsSentinel(CCreature* c) {
    return c->mModelId == 0x10E || c->mModelId == 0x10F;
}

void TargetFilterView::Collect(CCreature** out, TargetPredicate* predicate) {
    Clear(out);
    bool sentinel = false;
    if (mOwner->mModelId == 0x10E || mOwner->mModelId == 0x10F) {
        sentinel = true;
    }
    CreatureIter it = AreaCreatures(mOwner->GetCamera());
    f32 range;
    if (mFlags == 0x10) {
        range = 20.0f;
    } else {
        range = 18.0f;
    }
    for (; it.mCur < it.mEnd; it.Next()) {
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
        if (range < ReachDistance(mOwner, c)) {
            continue;
        }
        if (!sentinel && !IsSentinel(c)) {
            if (mOwner->GetCamera()->GetField()->IsBlocked(&PosOf(mOwner), &PosOf(c))) {
                continue;
            }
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

u8 TargetFilterView::Unk08() {
    return 1;
}
