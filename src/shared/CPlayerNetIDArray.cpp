// The player network ID array (alone and client): looks a player up by
// network ID.
#include "game/CCreature.h"

CCreature* FindCreature(u16 id);

class CPlayerNetIDArray {
public:
    CCreature* Find(u16 id);
};

CCreature* CPlayerNetIDArray::Find(u16 id) {
    return FindCreature(id);
}
