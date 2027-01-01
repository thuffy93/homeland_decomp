// The player network ID array (alone and client): looks a player up by
// network ID.
#include "game/CCreature.h"

CCreature* FindCreature(u16 id);

// A set of up to N unique values (main.dol). Placeholder.
template <class T, int N>
class TUniqueSet {};

// Players by network ID (the host's is SPlayerNetIDArray), at most 35
// online and 18 offline.
#ifdef MODULE_ALONE
#define PLAYER_ID_MAX 18
#else
#define PLAYER_ID_MAX 35
#endif
class PlayerNetIDArray : public TUniqueSet<u16, PLAYER_ID_MAX> {
public:
    virtual CCreature* Find(u16 id) = 0;
};

class CPlayerNetIDArray : public PlayerNetIDArray {
public:
    virtual CCreature* Find(u16 id);
};

CCreature* CPlayerNetIDArray::Find(u16 id) {
    return FindCreature(id);
}
