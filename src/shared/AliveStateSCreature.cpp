// Allocation and lookup of a host creature's life states (alone
// AliveStateSCreature, server AliveStateSCreature). Placeholder names.
#include "game/StateS.h"

void* AliveStateSCreature::operator new(u32 size, SCreature* owner) {
    return owner->mAliveStates.FreeBuffer(size);
}

AliveStateSCreature* AliveStateSCreature::Expect(AliveStateSCreatureHandler* machine, int id) {
    AliveStateSCreature* state = machine->Current();
    if (!state || id != state->GetId()) {
        HANG();
    }
    return state;
}
