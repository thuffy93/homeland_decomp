#ifndef GAME_STATECCP_H
#define GAME_STATECCP_H

#include "types.h"

class CControllablePlayer;

// State of an owner object T (the player's action states use
// TState<CControllablePlayer>). Objects are only the vtable pointer; the
// base virtuals are defined in CControllablePlayer.cpp (all empty).
// Slot names are placeholders.
template <class T>
class TState {
public:
    virtual void Update(); // slot 0x08
    virtual void Enter();  // slot 0x0C
    virtual void Exit();   // slot 0x10
};

// An action state of the local player (CControllablePlayer.cpp). GetId
// identifies the state (0 by default); e.g. 8 = StateCCPWaitMessage, which
// the client sits in while waiting for the host's answer to a request.
class ActionStateCCP : public TState<CControllablePlayer> {
public:
    virtual int GetId(); // slot 0x14
};

#endif
