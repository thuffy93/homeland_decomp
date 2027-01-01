// The host's player network ID array (server and alone): looks a player up
// by network ID among the network objects (the client's is
// CPlayerNetIDArray).
#include "types.h"
#include "game/common.h"

class SCreature;

extern "C" SCreature* ObjArrayFindById(void* objects, u16 id); // the object with an ID (main.dol)
extern u8 gNetObjects[];

// A set of up to N unique values (main.dol). Placeholder.
template <class T, int N>
class TUniqueSet {};

#ifdef MODULE_ALONE
#define PLAYER_ID_MAX 18
#else
#define PLAYER_ID_MAX 35
#endif
class PlayerNetIDArray : public TUniqueSet<u16, PLAYER_ID_MAX> {
public:
    virtual SCreature* Find(u16 id) = 0;
};

class SPlayerNetIDArray : public PlayerNetIDArray {
public:
    virtual SCreature* Find(u16 id);
};

SCreature* SPlayerNetIDArray::Find(u16 id) {
    return ObjArrayFindById(gNetObjects, id);
}
