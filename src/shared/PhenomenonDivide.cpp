// Splits the source creature: a copy of it appears behind it. Placeholder
// names.
#include "game/HostRodata.h"
#include "game/Phenomenon.h"
#include "game/HostMsg.h"

// Finds a free spot around a position (Creature_2.cpp; placeholder).
int FindFreePos(CCreature* c, Vec2* out, int a, int b, Vec2* pos, f32* facing, int c2, int d, f32 radius, f32 step, u16 e);

// (an inline: its arguments are evaluated first, which computes the radius
// before the virtual call)
static inline int FindBehind(SCreature* src, Vec2* pos, int b, f32* facing, f32 radius) {
    return FindFreePos(src->Base(), pos, 1, b, &src->mPos, facing, 4, 0, radius, 0.3926991f, 0xFFFF);
}

PhenomenonDivide::PhenomenonDivide(s16 time) : Phenomenon(0x5A, 0x21) {
    mTime = time;
}

void PhenomenonDivide::Apply(PhenomenonResult* out) {
    Phenomenon::Apply(out);
    out->mItem = 0xFFFF;
    SCreature* src;
    SCreature* copy = 0;
    src = mSource;
    f32 facing = NormalizeAngle(3.1415927f + src->mFacing);
    Vec2 pos;
    if (FindBehind(src, &pos, src->V84(), &facing, 2.0f * src->Base()->mRadius) != 0) {
        ScriptClass* cls = *(ScriptClass**)((u8*)src + 0x68);
        SZone* zone = src->mZone;
        if (cls) {
            copy = zone->Spawn(cls, src->mModelId, (int)(0.19634955f + 16.0f * src->mFacing / 6.2831855f) % 16, 0,
                                     pos.x, pos.y);
            copy->SetHp(src->mHp);
            copy->mZone->Touch();
#ifdef MODULE_SERVER
            s16 hp = copy->mHp;
            u16 id = copy->mId;
#else
            u16 id;
            s16 hp;
            hp = copy->mHp;
            id = copy->mId;
#endif
            if (BeginHostMsg(0x1F9)) {
                HostWriteU16(id);
                HostWriteS16(hp);
                EndHostMsg();
            }
            copy->mBaseParams[0] = src->mBaseParams[0];
            copy->mBaseParams[1] = src->mBaseParams[1];
            copy->mBaseParams[2] = src->mBaseParams[2];
            copy->SetNoWarp(mTime, 0);
        }
    }
    if (copy) {
        out->mItem = copy->mId;
    }
}

PHENOMENON_DEFINE(PhenomenonDivide, 0x39)
