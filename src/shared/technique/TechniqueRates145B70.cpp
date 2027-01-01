// Script-side technique rating (alone TechniqueRates145B70, server TechniqueRates145B70): the
// host's AI asks how good a technique would be against a target. Each
// entry looks up the creatures by ID and calls the technique's Rate
// routine (homeland-decomp-39's STechnique code). The callees are reached
// through game/ScriptBuiltinCallees.h by alone address (SBC_<address>), so
// their renames need no change here. Names are placeholders.

#include "types.h"
#include "game/Phenomenon.h"
#include "game/ScriptBuiltinCallees.h"

extern "C" int sprintf(char* out, const char* format, ...);

void* WorldLookup(void* id);
extern const char* const gTechniqueNames[];

// "予想に対応しない技です:%s 0を返します": no rating for this technique: %s,
// returning 0.
#define NO_RATE "\227\134\221z\202\311\221\316\211\236\202\265\202\310\202\242\213Z\202\305\202\267:%s 0\202\360\225\324\202\265\202\334\202\267"

int RateB2358(void* a, void* b, int flag) {
    void* src = WorldLookup(a);
    return SBC_B2358(src, WorldLookup(b), flag != 0);
}

int RateTechnique(void* a, int tech, void* b, int flag);
int RateFB098Wrap(void* a, int tech, int flag);
int RateFC3E0Wrap(void* a, int tech, void* b, int flag);
int RateFCA24Wrap(void* a, int tech, void* b, int flag);
int RateF5A18_8C(void* a, int flag);
int RateF5A18_8D(void* a, int flag);
int RateF7C58Wrap(void* a, void* b, int flag);
int RateEAB50_70(void* a, int flag);
int RateEC2C4Wrap(void* a, int flag);

int RateTechnique(void* a, int tech, void* b, int flag) {
    if (b == 0) {
        return 0;
    }
    void* src = WorldLookup(a);
    void* target = WorldLookup(b);
    bool f = flag != 0;
    switch (tech) {
    case 0xF5:
        return RateB2358(a, b, f);
    case 0xC9:
    case 0xCA:
        return SBC_FDAD0(src, tech, target, f);
    case 0xB5:
    case 0xB6:
    case 0xB7:
    case 0xB8:
    case 0xB9:
        return SBC_FCEB0(src, tech, target, f);
    case 0xC1:
    case 0xC2:
    case 0xC3:
        return RateFC3E0Wrap(a, tech, b, flag);
    case 0xC4:
    case 0xC5:
    case 0xC6:
    case 0xC7:
    case 0xC8:
        return RateFCA24Wrap(a, tech, b, flag);
    case 0xBA:
    case 0xBB:
    case 0xBC:
    case 0xBD:
    case 0xBE:
        return RateFB098Wrap(a, tech, flag);
    case 0x52:
    case 0x53:
    case 0x54:
        return SBC_FA11C(src, tech, target, f);
    case 0x56:
    case 0x57:
    case 0x58:
    case 0x59:
        return SBC_EB2DC(src, tech, target, f);
    case 0x69:
    case 0x6A:
    case 0x6B:
    case 0x6C:
    case 0x6D:
    case 0x6E:
        return SBC_F0964(src, tech, target, f);
    case 0x6F:
        return SBC_F0F84(src, tech, target, f);
    case 0x70:
        return RateEAB50_70(a, flag);
    case 0x62:
    case 0x63:
    case 0x64:
        return SBC_EBE94(src, tech, target, f);
    case 0x61:
        return SBC_E9538(src, target, f);
    case 0x85:
        return SBC_F63E0(src, target, f);
    case 0x28:
        return SBC_F9A00(src, target, f);
    case 0x18:
        return SBC_F263C(src, target, f);
    case 0x92:
        return SBC_F1540(src, target, f);
    case 0x84:
        return SBC_E983C(src, target, f);
    case 0x2A:
        return SBC_F41D8(src, target, f);
    case 0x8C:
        return RateF5A18_8C(a, flag);
    case 0x8D:
        return RateF5A18_8D(a, flag);
    case 0x29:
        return RateF7C58Wrap(a, b, flag);
    case 0x55:
        return RateEC2C4Wrap(a, flag);
    default: {
        char text[0x100];
        sprintf(text, NO_RATE, gTechniqueNames[tech]);
        return 0;
    }
    }
}

#define RATE4(name, callee)                                        \
    int name(void* a, int tech, void* b, int flag) {               \
        void* src = WorldLookup(a);                                \
        return callee(src, tech, WorldLookup(b), flag != 0);       \
    }

// The technique is read into a const local after the first lookup here and in the condition
// rates: the original keeps it as a local (its register comes after b's and flag's, and
// Rate100130Alone copies it before the switch).
#define RATE4_OPT(name, callee)                                    \
    int name(void* a, int tech, void* b, int flag) {               \
        void* src = WorldLookup(a);                                \
        const int technique = tech;                                \
        void* target = 0;                                          \
        if (b != 0) {                                              \
            target = WorldLookup(b);                               \
        }                                                          \
        return callee(src, technique, target, flag != 0);          \
    }

#define RATE3(name, callee)                                        \
    int name(void* a, void* b, int flag) {                         \
        void* src = WorldLookup(a);                                \
        return callee(src, WorldLookup(b), flag != 0);             \
    }

#define RATE2(name, callee)                                        \
    int name(void* a, int flag) {                                  \
        return callee(WorldLookup(a), flag != 0);                  \
    }

RATE4(RateFA11CWrap, SBC_FA11C)
RATE4(RateEB2DCWrap, SBC_EB2DC)
RATE4(RateFCEB0Wrap, SBC_FCEB0)
RATE4_OPT(RateFCA24Wrap, SBC_FCA24)

int RateFC3E0Wrap(void* a, int tech, void* b, int flag) {
    void* src = WorldLookup(a);
    if (b == 0) {
        while (true) {
        }
    }
    return SBC_FC3E0(src, tech, WorldLookup(b), flag != 0);
}

int RateFB098Wrap(void* a, int tech, int flag) {
    return SBC_FB098(WorldLookup(a), tech, 0, flag != 0);
}

RATE4_OPT(RateEAB50Wrap, SBC_EAB50)
RATE4(RateF0964Wrap, SBC_F0964)
RATE3(RateE9538Wrap, SBC_E9538)
RATE4(RateEBE94Wrap, SBC_EBE94)
RATE3(RateE983CWrap, SBC_E983C)
RATE2(RateFA8B4Wrap, SBC_FA8B4)
RATE3(RateF63E0Wrap, SBC_F63E0)
RATE2(RateF6FF0Wrap, SBC_F6FF0)
RATE4(RateFF2D4Wrap, SBC_FF2D4)
RATE4(RateE9F48Wrap, SBC_E9F48)
RATE3(RateEE94CWrap, SBC_EE94C)
RATE4_OPT(RateFDF0CWrap, SBC_FDF0C)

int Rate100130(void* a, int tech, void* b, int flag) {
    void* src = WorldLookup(a);
    const int technique = tech;
    void* target = WorldLookup(b);
    bool f = flag != 0;
    switch (technique) {
    case 0x23:
    case 0xDA:
        return SBC_100130(src, technique, target, f);
    default: {
        char text[0x100];
        sprintf(text, NO_RATE, gTechniqueNames[technique]);
        return 0;
    }
    }
}

int Rate100130Alone(void* a, int tech, int flag) {
    void* src = WorldLookup(a);
    const int technique = tech;
    bool f = flag != 0;
    switch (technique) {
    case 0x24:
    case 0x25:
    case 0xD8:
    case 0xD9:
    case 0xDB:
        return SBC_100130(src, technique, 0, f);
    default: {
        char text[0x100];
        sprintf(text, NO_RATE, gTechniqueNames[technique]);
        return 0;
    }
    }
}

int RateFD678Wrap(void* a, int tech) {
    void* src = WorldLookup(a);
    switch (tech) {
    case 0x32:
        return SBC_EECE8(src);
    default:
        return SBC_FD678(src, tech);
    }
}

int RateF5A18_8C(void* a, int flag) {
    return SBC_F5A18(WorldLookup(a), 0x8C, 0, flag != 0);
}

int RateF5A18_8D(void* a, int flag) {
    return SBC_F5A18(WorldLookup(a), 0x8D, 0, flag != 0);
}

int RateF7C58Wrap(void* a, void* b, int flag) {
    void* src = WorldLookup(a);
    if (b == 0) {
        while (true) {
        }
    }
    return SBC_F7C58(src, WorldLookup(b), flag != 0);
}

int RateEAB50_70(void* a, int flag) {
    return SBC_EAB50(WorldLookup(a), 0x70, 0, flag != 0);
}

int RateEC2C4Wrap(void* a, int flag) {
    return SBC_EC2C4(WorldLookup(a), flag != 0);
}

#define DAMAGE(name, decl)                                         \
    int name(void* a, int type, int amount, void* b, int flag) {   \
        void* src = WorldLookup(a);                                \
        if (b == 0) {                                              \
            while (true) {                                         \
            }                                                      \
        }                                                          \
        void* target = WorldLookup(b);                             \
        decl;                                                      \
        return SBC_B23F0(target, &damage, src, flag != 0);         \
    }

DAMAGE(DamageNormal, PhenomenonDamageNormal damage(type, amount, 0))
DAMAGE(DamageFire, PhenomenonFire damage(type, amount, 0))
DAMAGE(DamageWind, AttackInfo info; PhenomenonWind damage(type, amount, 0, 0, 0, info))
DAMAGE(DamageCold, AttackInfo info; PhenomenonCold damage(type, amount, 0, 0, info))
DAMAGE(DamageLightning, AttackInfo info; PhenomenonLightning damage(type, amount, 0, 0, info))
