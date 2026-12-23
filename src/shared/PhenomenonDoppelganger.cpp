// Placeholder names.
#include "game/HostRodata.h"
#include "game/Phenomenon.h"
#include "game/Angle.h"
#include "game/Random.h"
#include "game/HostMsg.h"

extern "C" void StepAlongAnglePtr(Vec2* pos, const f32* angle, f32 distance); // moves pos along angle (main.dol)
int BrainKind(void* brain);                                  // alone 0xC7B7C (placeholder)
struct ScriptClass;
ScriptClass* ScriptClassAt(void* image, int index);

PhenomenonDoppelganger::PhenomenonDoppelganger(s16 kind, s16 power) : Phenomenon(0x5A, 0x21) {
    mKind10 = kind;
    mPower12 = power;
}

// Getters, read by value (the message's fields are passed in its order).
static inline SZone* ZoneOf(const SCreature* c) { return c->mZone; }
static inline s16 HpOf(const SCreature* c) { return c->mHp; }
static inline s16 PowerOf(const SCreature* c) { return c->mPower; }
static inline s8 SkillOf(const SCreature* c) { return c->mSkill20; }

// Message 0x1DC: a creature's skill, HP and power.
static inline void SendPoints(u16 id, s8 skill, s16 hp, s16 power, s8 flag) {
    if (BeginHostMsg(0x1DC)) {
        HostWriteU16(id);
        HostWriteS8(skill);
        HostWriteS16(hp);
        HostWriteS16(power);
        HostWriteS8(flag);
        EndHostMsg();
    }
}

// The source jumps next to the target and (a monster with brain 0x1B or
// 0x1C) leaves 2 or 3 copies of itself around it.
void PhenomenonDoppelganger::Apply(PhenomenonResult* out) {
    Phenomenon::Apply(out);
    f32 x = mTarget->mPos.x;
    Angle dir;
    f32 y = mTarget->mPos.y;
    u16 deg = RandomRangeU16(&lbl_801ACAA4, 0, 360);
    dir.value = NormalizeAngle(6.2831855f * deg / 360.0f);
    f32 toX;
    f32 toY;
    for (int i = 0; i < 0x48; i++) {
        Vec2 to(x, y);
        StepAlongAnglePtr(&to, &dir.value, 15.0f);
        if (mSource->V58((void*)mSource->V84(), &to)) {
            toX = to.x;
            toY = to.y;
            break;
        }
        if (i == 0x47) {
            return;
        }
        dir += 0.08726647f;
    }
    Vec2 spots[3];
    switch (mKind10) {
    default:
        HANG();
    case 2: {
        spots[0] = Vec2(x, y);
        spots[1] = Vec2(x, y);
        Angle a;
        a.value = NormalizeAngle(dir.value + NormalizeAngle(2.0943952f));
        StepAlongAnglePtr(&spots[0], &a.value, 15.0f);
        Angle b;
        b.value = NormalizeAngle(dir.value + NormalizeAngle(-2.0943952f));
        StepAlongAnglePtr(&spots[1], &b.value, 15.0f);
        break;
    }
    case 3: {
        spots[0] = Vec2(x, y);
        spots[1] = Vec2(x, y);
        spots[2] = Vec2(x, y);
        Angle a;
        a.value = NormalizeAngle(dir.value + NormalizeAngle(1.5707964f));
        StepAlongAnglePtr(&spots[0], &a.value, 15.0f);
        Angle b;
        b.value = NormalizeAngle(dir.value + NormalizeAngle(-1.5707964f));
        StepAlongAnglePtr(&spots[1], &b.value, 15.0f);
        Angle c;
        c.value = NormalizeAngle(dir.value + NormalizeAngle(3.1415927f));
        StepAlongAnglePtr(&spots[2], &c.value, 15.0f);
        break;
    }
    }
    DoppelgangerResult* r = (DoppelgangerResult*)out;
    for (int i = 0; i < 3; i++) {
        r->mCopies[i] = 0xFFFF;
    }
    SMonster* monster = AsMonster(mSource);
    if (!monster) {
        return;
    }
    if (BrainKind(monster) != 0x1B && BrainKind(monster) != 0x1C) {
        return;
    }
    for (int i = 0; i < mKind10; i++) {
        r->mCopies[i] = 0xFFFF;
        if (mSource->V58((void*)mSource->V84(), &spots[i])) {
            SZone* zone = ZoneOf(mSource);
            ScriptClass* cls = ScriptClassAt(zone->ScriptImage(), monster->mCopyClass);
            if (cls) {
                SCreature* copy = zone->Spawn(cls, monster->mCopyKind, 0, 0, spots[i].x, spots[i].y);
                if (copy) {
                    copy->SetNoWarp(mPower12, 0);
                    copy->Face(mTarget);
                    copy->SetHp(HpOf(mSource));
                    copy->mZone->Touch();
                    SendPoints(copy->Base()->GetId(), SkillOf(copy), HpOf(copy), PowerOf(copy), 0);
                    r->mCopies[i] = copy->mId;
                }
            }
        }
    }
    r->mPos.x = x;
    r->mPos.y = y;
    r->mDir = dir.value;
    mSource->mPos = Vec2(toX, toY);
}

PHENOMENON_DEFINE(PhenomenonDoppelganger, 0x38)
