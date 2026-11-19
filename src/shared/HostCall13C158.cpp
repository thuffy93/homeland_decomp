// Looks up an object of the current world and hands it a value; the lookup
// must succeed (alone unk_13C158, server unk_0D0AB8). Names are placeholders.
#include "types.h"

void* CurrentWorld13C();
void* WorldObject13C(void* world);
void WorldObjectUse13C(void* obj, void* value);

void UseWorldObject(void* value) {
    void* obj = WorldObject13C(CurrentWorld13C());
    if (!obj) {
        while (true) {
        }
    }
    WorldObjectUse13C(obj, value);
}
