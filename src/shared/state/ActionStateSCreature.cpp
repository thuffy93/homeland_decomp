// Allocation and lookup of a host creature's action states (alone
// ActionStateSCreature, server ActionStateSCreature). Placeholder names.
#include "game/StateS.h"

void* ActionStateSCreature::operator new(u32 size, SCreature* owner) {
    return owner->mActionStates.FreeBuffer(size);
}

ActionStateSCreature* ActionStateSCreature::Expect(ActionStateSCreatureHandler* machine, int id) {
    ActionStateSCreature* state = machine->Current();
    if (!state || id != state->GetId()) {
        HANG();
    }
    return state;
}
