// The technique classes (client Creature.cpp, alone TechniqueClass, server
// TechniqueClass): their table and what a class targets. The unit's Creature
// vtable and RTTI are not written yet (they wait for the shared Creature
// base). Placeholder names.
// The class names and their strings are shared/technique/TechniqueClassNames.cpp in all three
// modules (alone TechniqueClassNames, linked just before this unit; server TechniqueClassNames,
// just after), so the __sinit loads each name by its own symbol.
#ifdef MODULE_ALONE
#include "alone/Creature.h"
#endif
#ifdef MODULE_SERVER
#include "server/TechniqueClass.h"
#endif
#include "types.h"
#include "game/StateCC.h"
#include "game/common.h"

class CCreature;

extern "C" {
// The class names (shared/technique/TechniqueClassNames.cpp).
extern const char* const gTargetNameNone;
extern const char* const gTargetNameSelf;
extern const char* const gTargetNameAlly;
extern const char* const gTargetNameEnemy;
extern const char* const gTargetNameMovableRock;
extern const char* const gTargetNameEveryoneAround;
extern const char* const gTargetNameAlliesAround;
extern const char* const gTargetNameEnemiesAround;
extern const char* const gTargetNameDistantTarget;
extern const char* const gTargetNameDistantAlly;
extern const char* const gTargetNameDistantEnemy;
extern const char* const gTargetNameDistantMovableRock;
extern const char* const gTargetNameWholeArea;
extern const char* const gTargetNameWideAllies;
extern const char* const gTargetNameWideEnemies;
extern const char* const gTargetNameAllEnemies;
extern const char* const gTargetNameSomeEnemyAround;
extern const char* const gTargetNameSomeWideEnemy;
extern const char* const gTargetNameFallenAlliesAround;
extern const char* const gTargetNameFallenAlly;
extern const char* const gTargetNameFallenTarget;
extern const char* const gTargetNameFallenAllyArea;
extern const char* const gTargetNameWideAlliesAnyState;
}

TechniqueClass gTechniqueClass[0x1F] = {
    {gTargetNameNone, 0x4000}, {gTargetNameSelf, 0x4041}, {gTargetNameSelf, 0x4041},
    {gTargetNameSelf, 0x41F2}, {gTargetNameEnemy, 0x5401}, {gTargetNameAlly, 0x5201},
    {gTargetNameMovableRock, 0x5081}, {gTargetNameDistantMovableRock, 0x6081}, {gTargetNameDistantAlly, 0x6801},
    {gTargetNameAlly, 0x5011}, {gTargetNameEveryoneAround, 0x5032}, {gTargetNameAlliesAround, 0x5052},
    {gTargetNameEnemiesAround, 0x5022}, {gTargetNameDistantTarget, 0x6071}, {gTargetNameDistantAlly, 0x6051},
    {gTargetNameDistantEnemy, 0x6021}, {gTargetNameDistantAlly, 0x6011}, {gTargetNameWholeArea, 0x60B1},
    {gTargetNameWholeArea, 0xE0F1}, {gTargetNameWholeArea, 0x6072}, {gTargetNameWholeArea, 0x60B2},
    {gTargetNameWideAllies, 0x6052}, {gTargetNameWideEnemies, 0x6022}, {gTargetNameSomeEnemyAround, 0x5023},
    {gTargetNameSomeWideEnemy, 0x6023}, {gTargetNameAllEnemies, 0x7022}, {gTargetNameFallenAlliesAround, 0x9011},
    {gTargetNameFallenAlly, 0xA011}, {gTargetNameFallenTarget, 0xA031}, {gTargetNameFallenAllyArea, 0xA032},
    {gTargetNameWideAlliesAnyState, 0xE012},
};



#ifndef MODULE_SERVER // (not in the server's copy)
// The classes for nobody, the user or everyone.
static inline bool IsUntargeted(const int* cls) {
    int k = *cls;
    return k == 2 || k == 0 || k == 3;
}

// An area class that doesn't face its target.
static inline bool IsArea(const int* cls) {
    // The classes' flags as one u16 table with a stride of 4: the original adds the field's
    // offset to the table's address before the index.
    const u16* table = &gTechniqueClass->mFlags;
    u32 flags = table[*cls * 4];
    return (flags & 0x3000) == 0x3000 && (flags & 3) != 1;
}

// Whether a technique class needs a target picked.
#pragma push
#pragma optimization_level 1
#pragma opt_common_subs off
extern "C" bool TechniqueClassNeedsTarget(const int* cls) {
    int k = *cls;
    return !(k == 2 || k == 0 || k == 3 || IsArea(cls));
}
#pragma pop

// The target of a class that needs none picked.
extern "C" CCreature* UnpickedClassTarget(const int* cls, CCreature* user) {
    if (TechniqueClassNeedsTarget(cls)) {
        while (true) {
        }
    }
    switch (*cls) {
    case 0:
        return 0;
    case 2:
        return user;
    case 3:
        return 0;
    default:
        while (true) {
        }
    }
}

#endif

// A technique's target filter kind (TargetFilter::Create).
extern "C" int TechniqueFilterKind__Fi(int technique) {
    int kind = 0xFF;
    if (technique == 1) {
        return 0;
    }
    if (technique == 3) {
        return 0x15;
    }
    if (technique == 4) {
        return 0x13;
    }
    if (technique == 5) {
        return 0x16;
    }
    if (technique == 2) {
        return 0x13;
    }
    if (technique == 6) {
        return 6;
    }
    if (technique == 7) {
        return 0xC;
    }
    if (technique == 8) {
        return 0x17;
    }
    if (technique == 0x12) {
        return 0xE;
    }
    u16 flags = gTechniqueClass[technique].mFlags;
    switch (flags & 0x3000) {
    case 0x1000:
        switch (flags & 0xFF0) {
        case 0x50:
            switch (flags & 0xC000) {
            case 0x4000:
                kind = 2;
                break;
            }
            break;
        case 0x10:
            switch (flags & 0xC000) {
            case 0x4000:
                kind = 4;
                break;
            case 0x8000:
                kind = 0x19;
                break;
            }
            break;
        case 0x20:
            switch (flags & 0xC000) {
            case 0x4000:
                kind = 0x13;
                break;
            }
            break;
        case 0x70:
            switch (flags & 0xC000) {
            case 0x4000:
                kind = 1;
                break;
            }
            break;
        case 0x30:
            switch (flags & 0xC000) {
            case 0x4000:
                kind = 5;
                break;
            case 0x8000:
                kind = 0x18;
                break;
            }
            break;
        }
        break;
    case 0x2000:
        switch (flags & 0xFF0) {
        case 0x50:
            kind = 8;
            break;
        case 0x10:
            switch (flags & 0xC000) {
            case 0x4000:
                kind = 0xA;
                break;
            case 0x8000:
                kind = 0x1B;
                break;
            case 0xC000:
                kind = 0xF;
                break;
            }
            break;
        case 0x20:
            kind = 9;
            break;
        case 0x70:
            kind = 7;
            break;
        case 0x30:
            switch (flags & 0xC000) {
            case 0x4000:
                kind = 0xB;
                break;
            case 0x8000:
                kind = 0x1A;
                break;
            }
            break;
        case 0xB0:
            kind = 0xD;
            break;
        case 0x400:
            kind = 0x13;
            break;
        }
        break;
    case 0x3000:
        switch (flags & 0xFF0) {
        case 0x50:
            kind = 0x11;
            break;
        case 0x20:
            kind = 0x12;
            break;
        case 0x70:
            kind = 0x10;
            break;
        }
        break;
    }
    if (kind == 0xFF) {
        while (true) {
        }
    }
    return kind;
}
