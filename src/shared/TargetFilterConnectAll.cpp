// The owner and every creature linked from it (alone and client).
#include "game/TargetFilter.h"

void TargetFilterConnectAll::Collect(CCreature** out, TargetPredicate* predicate) {
    Clear(out);
    CCreature* c = 0;
    for (;;) {
        if (c) {
            c = c->Resolve(1);
        } else {
            c = mOwner;
        }
        if (!c) {
            break;
        }
#ifdef TARGETFILTER_HOST
        CCreature* server = AsServerCreature(c);
        if (server && ServerStateId(server) == 2) {
            continue;
        }
        // Reads the type through the host-creature pointer even when the
        // creature is not one (the original does the same).
        if (server->mType & 0x80) {
            continue;
        }
#endif
        if (predicate && !predicate->Test(c)) {
            continue;
        }
        if (!Accept(c)) {
            continue;
        }
        Add(out, c);
    }
}

u8 TargetFilterConnectAll::Unk08() {
    return 0;
}
