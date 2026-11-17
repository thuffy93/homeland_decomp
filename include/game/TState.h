#ifndef GAME_TSTATE_H
#define GAME_TSTATE_H

#include "types.h"

// State of an owner object T (TState<CControllablePlayer>,
// TState<CMonster>, ...). The vtable pointer comes first; states add their
// own data after it. Each instantiation's base virtuals are defined in the
// owner's unit (all empty). Slot names are placeholders.
template <class T>
class TState {
public:
    virtual void Update(T* owner); // slot 0x08, per frame
    virtual void Enter(T* owner);  // slot 0x0C
    virtual void Exit(T* owner);   // slot 0x10
};

#endif
