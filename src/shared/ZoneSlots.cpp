// A zone's object-table slots (alone unk_020CA0, server unk_0E6C28): the
// free-slot search SZone::AddCreature uses, the player and monster counts
// and SZone::IsFull. The player count is stripped from alone's link.
// Placeholder names.
#include "types.h"
#include "game/common.h"
#include "game/Zone.h"

#ifndef HANG
#define HANG() while (true) {}
#endif

#ifdef MODULE_SERVER
#define ZONE_PLAYER_MAX 0x23
#else
#define ZONE_PLAYER_MAX 0x12
#endif
#define ZONE_MONSTER_MAX (ZONE_SLOTS - ZONE_PLAYER_MAX)

class SCreature;
class SZone : public Zone {
public:
    bool IsFull();
};

// Puts c in the first free slot of [from, to); -1 if none.
int TakeZoneSlot(Zone* zone, SCreature* c, int from, int to) {
    if (from < 0 || (u32)to > ZONE_SLOTS) {
        HANG();
    }
    for (int i = from; i < to; i++) {
        if (zone->mTable.mSlots[i] == 0) {
            zone->mTable.mSlots[i] = c;
            return i;
        }
    }
    return -1;
}

int ZonePlayerCount(Zone* zone) {
    int n = 0;
    for (int i = 0; i < ZONE_PLAYER_MAX; i++) {
        if (zone->mTable.mSlots[i] != 0) {
            n++;
        }
    }
    return n;
}

int ZoneMonsterCount(Zone* zone) {
    int n = 0;
    for (int i = ZONE_PLAYER_MAX; i < ZONE_SLOTS; i++) {
        if (zone->mTable.mSlots[i] != 0) {
            n++;
        }
    }
    return n;
}

bool SZone::IsFull() {
    return ZoneMonsterCount(this) == ZONE_MONSTER_MAX;
}
