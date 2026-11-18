// Two holders that refresh the creature they point at through its virtual
// 0x7C (placeholder names).
#include "game/CCreature.h"

struct CreatureRef {
    void Refresh();
    CCreature* mCreature;
};

struct CreatureRef2 {
    void Refresh();
    CCreature* mCreature;
};

void CreatureRef::Refresh() {
    if (mCreature) {
        mCreature = mCreature->Resolve(1);
    }
}

void CreatureRef2::Refresh() {
    if (mCreature) {
        mCreature = mCreature->Resolve(1);
    }
}
