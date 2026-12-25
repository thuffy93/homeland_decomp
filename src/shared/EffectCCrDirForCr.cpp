// An effect on one creature turned toward another (alone and client).
#include "game/Effect.h"
#include "game/StateCC.h"

extern "C" CCreature* ObjArrayFindById(void* objects, u16 id); // object by ID (main.dol)
extern u8 gObjectTable[];

static inline CCreature* CreatureById(const u16& id) {
    return ObjArrayFindById(gObjectTable, id);
}

EffectCCrDirForCr::EffectCCrDirForCr(const EffectSpec* spec, CCreature* on, CCreature* toward)
    : EffectCCr(spec, on) {
    if (!on) {
        HANG();
    }
    if (!toward) {
        HANG();
    }
    mToward = toward->mBeamNode;
}

u8 EffectCCrDirForCr::GetRotation(EffectScale* out) {
    u8 ok = 0;
    out->x = out->y = out->z = 0.0f;
    CCreature* owner = Owner();
    CCreature* toward = CreatureById(mToward);
    if (owner && toward) {
        f32 a;
        AngleBetween(&a, owner, toward);
        ok = 1;
        out->y = a;
    }
    return ok;
}

EffectCCrDirForCr::~EffectCCrDirForCr() {}
