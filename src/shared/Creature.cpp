// The technique classes (client Creature.cpp, alone unk_01CDAC, server
// unk_0E3168): their table and what a class targets. The unit's Creature
// vtable and RTTI are not written yet (they wait for the shared Creature
// base). Placeholder names.
// The class names and their strings are shared/unk_08BB6C.cpp in all three
// modules (alone unk_01CCC8, linked just before this unit; server unk_0E36F4,
// just after), so the __sinit loads each name by its own symbol.
// NONMATCHING: draft (client, alone).
// - fn_3_84C70: the original addresses the flags as (gTechniqueClass + 4) +
//   idx*8 (addi 4 + lhzx; unk_055370 StartTechniqueTargeting has the same form); ours is add
//   + lhz 4. Tried: u16/int/ref/pointer locals, index casts and locals, helpers
//   returning a reference/pointer/value, the u8-flag shape of
//   MotionStateCCTechnique, sub-struct views, other optimizer pragmas, reading
//   the flags twice (with and without opt_common_subs), a u16 pointer to the
//   first flags indexed by cls * 4 (folds back to add + lhz 4).
//   Nor does unk_055370's TechniqueKind object, passed by value, reference or made
//   at each test (86.5 at best, against 90.2).
#ifdef MODULE_ALONE
#include "alone/Creature.h"
#endif
#ifdef MODULE_SERVER
#include "server/unk_0E3168.h"
#endif
#include "types.h"
#include "game/StateCC.h"
#include "game/common.h"

class CCreature;

extern "C" {
// The class names (shared/unk_08BB6C.cpp).
extern const char* const lbl_3_rodata_4AB78;
extern const char* const lbl_3_rodata_4AB7C;
extern const char* const lbl_3_rodata_4AB80;
extern const char* const lbl_3_rodata_4AB84;
extern const char* const lbl_3_rodata_4AB88;
extern const char* const lbl_3_rodata_4AB8C;
extern const char* const lbl_3_rodata_4AB90;
extern const char* const lbl_3_rodata_4AB94;
extern const char* const lbl_3_rodata_4AB98;
extern const char* const lbl_3_rodata_4AB9C;
extern const char* const lbl_3_rodata_4ABA0;
extern const char* const lbl_3_rodata_4ABA4;
extern const char* const lbl_3_rodata_4ABA8;
extern const char* const lbl_3_rodata_4ABAC;
extern const char* const lbl_3_rodata_4ABB0;
extern const char* const lbl_3_rodata_4ABB4;
extern const char* const lbl_3_rodata_4ABB8;
extern const char* const lbl_3_rodata_4ABBC;
extern const char* const lbl_3_rodata_4ABC0;
extern const char* const lbl_3_rodata_4ABC4;
extern const char* const lbl_3_rodata_4ABC8;
extern const char* const lbl_3_rodata_4ABCC;
extern const char* const lbl_3_rodata_4ABD0;
}

TechniqueClass gTechniqueClass[0x1F] = {
    {lbl_3_rodata_4AB78, 0x4000}, {lbl_3_rodata_4AB7C, 0x4041}, {lbl_3_rodata_4AB7C, 0x4041},
    {lbl_3_rodata_4AB7C, 0x41F2}, {lbl_3_rodata_4AB84, 0x5401}, {lbl_3_rodata_4AB80, 0x5201},
    {lbl_3_rodata_4AB88, 0x5081}, {lbl_3_rodata_4ABA4, 0x6081}, {lbl_3_rodata_4AB9C, 0x6801},
    {lbl_3_rodata_4AB80, 0x5011}, {lbl_3_rodata_4AB8C, 0x5032}, {lbl_3_rodata_4AB90, 0x5052},
    {lbl_3_rodata_4AB94, 0x5022}, {lbl_3_rodata_4AB98, 0x6071}, {lbl_3_rodata_4AB9C, 0x6051},
    {lbl_3_rodata_4ABA0, 0x6021}, {lbl_3_rodata_4AB9C, 0x6011}, {lbl_3_rodata_4ABA8, 0x60B1},
    {lbl_3_rodata_4ABA8, 0xE0F1}, {lbl_3_rodata_4ABA8, 0x6072}, {lbl_3_rodata_4ABA8, 0x60B2},
    {lbl_3_rodata_4ABAC, 0x6052}, {lbl_3_rodata_4ABB0, 0x6022}, {lbl_3_rodata_4ABB8, 0x5023},
    {lbl_3_rodata_4ABBC, 0x6023}, {lbl_3_rodata_4ABB4, 0x7022}, {lbl_3_rodata_4ABC0, 0x9011},
    {lbl_3_rodata_4ABC4, 0xA011}, {lbl_3_rodata_4ABC8, 0xA031}, {lbl_3_rodata_4ABCC, 0xA032},
    {lbl_3_rodata_4ABD0, 0xE012},
};



#ifndef MODULE_SERVER // (not in the server's copy)
// The classes for nobody, the user or everyone.
static inline bool IsUntargeted(const int* cls) {
    int k = *cls;
    return k == 2 || k == 0 || k == 3;
}

// An area class that doesn't face its target.
static inline bool IsArea(const int* cls) {
    u32 flags = gTechniqueClass[*cls].mFlags;
    return (flags & 0x3000) == 0x3000 && (flags & 3) != 1;
}

// Whether a technique class needs a target picked.
#pragma push
#pragma opt_common_subs off
extern "C" bool fn_3_84C70(const int* cls) {
    return !(IsUntargeted(cls) || IsArea(cls));
}
#pragma pop

// The target of a class that needs none picked.
extern "C" CCreature* UnpickedClassTarget(const int* cls, CCreature* user) {
    if (fn_3_84C70(cls)) {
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
