// Calls on the current world's name holder (alone WorldName13FAD8, server
// WorldName13FAD8). Names are placeholders.
#include "types.h"

extern "C" unsigned long strlen(const char* s);

struct WorldNames13F {
    u8 unk0[0x480];
    int mCapture;
};
void* CurrentWorld13C();           // see HostCall13C158.cpp
WorldNames13F* WorldKeyA(void* p); // see HostWrappers1447D4.cpp
void WorldNamesSet(WorldNames13F* w, const char* name);
void WorldNamesSetB(WorldNames13F* w, void* value);
int WorldNamesQuery(const WorldNames13F* w);

void SetWorldName(const char* name) {
    if (strlen(name) + 1 > 0x15) {
        while (true) {
        }
    }
    WorldNames13F* w = WorldKeyA(CurrentWorld13C());
    if (!w) {
        while (true) {
        }
    }
    WorldNamesSet(w, name);
}

void SetWorldNameB(void* value) {
    WorldNames13F* w = WorldKeyA(CurrentWorld13C());
    if (!w) {
        while (true) {
        }
    }
    WorldNamesSetB(w, value);
}

u8 QueryWorldName() {
    WorldNames13F* w = WorldKeyA(CurrentWorld13C());
    if (!w) {
        while (true) {
        }
    }
    return w->mCapture != -1 ? WorldNamesQuery(w) : 0;
}
