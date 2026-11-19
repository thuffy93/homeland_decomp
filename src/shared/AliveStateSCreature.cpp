// Allocation and lookup of a host creature's life states (alone
// unk_0DA074, server unk_04B998). Placeholder names.
#include "game/StateS.h"

void* AliveStateSCreature::operator new(u32 size, SCreature* owner) {
    return owner->mAliveStates.FreeBuffer(size);
}

AliveStateSCreature* AliveStateSCreature::Expect(SStateMachine<AliveStateSCreature>* machine, int id) {
    AliveStateSCreature* state = machine->Current();
    if (!state || id != state->GetId()) {
        HANG();
    }
    return state;
}
