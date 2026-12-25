// A technique (feat or spell) on the host. Placeholder names.
#include "game/STechnique.h"

struct ScriptClass;
ScriptClass* FindScriptClass(void* image, const char* name);

// Finds a free spot around a position (Creature_2.cpp; placeholder).
int FindFreePos(CCreature* c, Vec2* out, int a, int b, Vec2* pos, f32* facing, int c2, int d, f32 radius, f32 step, u16 e);

// Spots around the owner (an inline: its arguments are evaluated first,
// right to left, which computes the radius before the virtual call).
static inline int FindSpot(SCreature* owner, Vec2* out, int b, f32 radius) {
    return FindFreePos(owner->Base(), out, 1, b, &owner->mPos, &owner->mFacing, 8, 0, radius, 0.3926991f, 0xFFFF);
}

// Unreferenced (a file static common to many units).
static const u32 sUnused[4] = {0, 0, 6, 0};

// Summons a golem next to the owner.
STECHNIQUE_CLASS(STechniqueSpellSummonGolem);

STechniqueSpellSummonGolem::STechniqueSpellSummonGolem(int id, int kind, u16 target) : STechnique(id, kind, target) {}

void STechniqueSpellSummonGolem::Execute(SCreature* owner, s16* time) {
    Broadcast(owner);
    *time = VariantB(0x89, owner->mModelId);
}

void STechniqueSpellSummonGolem::ApplyTo(SCreature* owner, SCreature* target, TechniqueMsg* msg) {
    int kinds[9] = {0x93, 0x96, 0x97, 0x98, 0x9F, 0x9A, 0x9C, 0xA0, 0xA4};
    Vec2 pos;
    SCreature* golem;
    if (mId < 0xE5 || mId > 0xED) {
        HANG();
    }
    int kind = kinds[mId - 0xE5];
    golem = 0;
    if (FindSpot(owner, &pos, owner->V84(), 2.0f * owner->Base()->mRadius)) {
        SZone* zone = owner->mZone;
        ScriptClass* cls = FindScriptClass(zone->ScriptImage(), "MonsterSummonedGolem");
        if (cls) {
            golem = zone->Spawn(cls, kind, 0, 9, pos.x, pos.y);
        }
    }
    PhenomenonGeneric phenomenon(mId, golem != 0);
    PhenomenonResult result;
    result.mFlags = 0;
    result.mDamageResult = 0;
    owner->Receive(&phenomenon, &result, owner);
    msg->Add(&result);
}
