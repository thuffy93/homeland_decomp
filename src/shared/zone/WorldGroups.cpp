// The worlds (client): 49 groups of worlds, by name; a world's group,
// a group's first world and size, and "group:world". World 5000 is
// "any". Placeholder names.
#ifdef MODULE_SERVER
#include "server/WorldGroups.h"
#endif
#ifdef MODULE_ALONE
#include "alone/WorldGroups.h"
#endif
#include "types.h"
#include "game/common.h"

extern "C" {
char* strcpy(char* dst, const char* src);
char* strcat(char* dst, const char* src);
}

struct WorldGroup {
    const char* mName;
    int mCount;
};
extern "C" {
extern const WorldGroup gWorldGroups[0x31]; // the groups
extern const char* const gWorldNames[0xB7E]; // the worlds' names
extern const char gWorldNameNationwide[];          // "nationwide"
}
// The "any" world's name (Shift-JIS); the tables are a data-only unit
// (<module>/WorldNameTable.cpp).
extern "C" const char gWorldNameNationwide[12] = "\x82\xBA\x82\xF1\x82\xB1\x82\xAD";

#if !defined(MODULE_SERVER) && !defined(MODULE_ALONE)
static char sSeparator[8] = ":";
#endif
static char sFullName[0x54];

extern "C" s16 WorldGroupFirstWorld(int group) {
    s16 g = group;
    if (g == 5000) {
        return 5000;
    }
    u32 count = g;
    if (count >= 0x31) {
        while (true) {
        }
    }
    s16 first = 0;
    for (u32 i = 0; i < count; i++) {
        first += gWorldGroups[i].mCount;
    }
    return first;
}

extern "C" int WorldGroupWorldCount(int group) {
    s16 g = group;
    if (g == 5000) {
        return 1;
    }
    if ((u32)g >= 0x31) {
        while (true) {
        }
    }
    return gWorldGroups[g].mCount;
}

#ifndef MODULE_ALONE // (not in alone's copy)
extern "C" int FindWorldGroup(int world) {
    s16 w = world;
    if (w != 5000) {
        if ((u32)w >= 0xB7E) {
            while (true) {
            }
        }
        s16 end = 0;
        for (int i = 0; (u32)(s16)i < 0x31; i++) {
            end += gWorldGroups[(s16)i].mCount;
            if (w < end) {
                return i;
            }
        }
        while (true) {
        }
    }
    return 5000;
}
#endif

extern "C" const char* GetWorldName(int world) {
    s16 w = world;
    if (w == 5000) {
        return gWorldNameNationwide;
    }
    if ((u32)w >= 0xB7E) {
        while (true) {
        }
    }
    return gWorldNames[w];
}

extern "C" const char* GetWorldGroupName(int group) {
    s16 g = group;
    if (g == 5000) {
        return gWorldNameNationwide;
    }
    if ((u32)g >= 0x31) {
        while (true) {
        }
    }
    return gWorldGroups[g].mName;
}

#if !defined(MODULE_SERVER) && !defined(MODULE_ALONE) // (client only)
extern "C" const char* FormatWorldFullName(int world) {
    strcpy(sFullName, GetWorldGroupName(FindWorldGroup(world)));
    strcat(sFullName, sSeparator);
    strcat(sFullName, GetWorldName(world));
    return sFullName;
}
#endif
