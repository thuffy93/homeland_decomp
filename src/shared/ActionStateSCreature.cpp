// Allocation and lookup of a host creature's action states (alone
// unk_0D9EF4, server unk_04B818). Placeholder names.
#include "game/StateS.h"

void* ActionStateSCreature::operator new(u32 size, SCreature* owner) {
    return owner->mActionStates.FreeBuffer(size);
}

ActionStateSCreature* ActionStateSCreature::Expect(SStateMachine<ActionStateSCreature>* machine, int id) {
    ActionStateSCreature* state = machine->Current();
    if (!state || id != state->GetId()) {
        HANG();
    }
    return state;
}
