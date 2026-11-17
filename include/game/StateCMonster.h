#ifndef GAME_STATECMONSTER_H
#define GAME_STATECMONSTER_H

#include "types.h"
#include "game/CCreature.h"
#include "game/TState.h"

// A monster on the client (CMonster.cpp).
class CMonster : public CCreature {
public:
};

// An action state of a monster (CMonster.cpp); GetId is 0 by default.
class ActionStateCMonster : public TState<CMonster> {
public:
    virtual int GetId(); // slot 0x14
};

#endif
