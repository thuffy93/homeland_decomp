// Living creatures within 18 and in the owner's line of sight that are
// its friends, or of kind 0x242 (alone and client).
// NONMATCHING: Collect (99.5%): the creature pointer and the owner-position
// temporary swap r27/r28 (the creature has 27 allocation neighbours and
// needs 29 to win).
#include "game/TargetFilter.h"
#include "game/Camera.h"

f32 CreatureDistance(CCreature* from, CCreature* to); // fn_3_86054 (placeholder)

static inline const Vec2& PosOf(CCreature* c) { return c->mPos; }

TargetFilterGarlic::TargetFilterGarlic(CCreature* owner) : TargetFilter(owner, 1) {}

void TargetFilterGarlic::Collect(CCreature** out, TargetPredicate* predicate) {
    Clear(out);
    for (CreatureIter it = AreaCreatures(mOwner->GetCamera()); it.mCur < it.mEnd; it.Next()) {
        CCreature* c = *it.mCur;
        if (c->mHp <= 0) {
            continue;
        }
        if (predicate && !predicate->Test(c)) {
            continue;
        }
        if (18.0f < CreatureDistance(mOwner, c)) {
            continue;
        }
        if (mOwner->GetCamera()->GetField()->IsBlocked(&PosOf(mOwner), &PosOf(c))) {
            continue;
        }
        if (!mOwner->IsFriendOf(c) && (int)c->unk2 != 0x242) {
            continue;
        }
        Add(out, c);
    }
}

u8 TargetFilterGarlic::Unk08() {
    return 0;
}
