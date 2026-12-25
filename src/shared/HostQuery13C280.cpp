// Asks the current world about an object (alone HostQuery13C280, server
// HostQuery13C280). Names are placeholders.
#include "types.h"

void* WorldLookup(void* a);   // see HostWrappers1447D4.cpp
void* CurrentWorld13C();      // see HostCall13C158.cpp
class SCreature;
class SAccountPlayer;
SAccountPlayer* ToAccountPlayer(SCreature* creature); // homeland-decomp-28's name
void* WorldState13C(void* world);
int WorldStateQuery13C(void* state, void* obj, int a, u16 b, s16 c);

u8 QueryWorldObject(void* id, int a, int b, int c) {
    void* obj = ToAccountPlayer((SCreature*)WorldLookup(id));
    return WorldStateQuery13C(WorldState13C(CurrentWorld13C()), obj, a, b, c);
}

void QueryWorldNop() {}
