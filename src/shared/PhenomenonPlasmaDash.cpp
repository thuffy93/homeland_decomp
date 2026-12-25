// Dashes the target along a direction: it turns that way and moves in
// steps of 1.5 times its speed for as far as the way is clear and the field
// lets it walk. Placeholder names.
#include "game/Phenomenon.h"

#if defined(MODULE_ALONE)
#define StepClear IsStepFreeOfCreatures
#define CreatureSpeed CreatureBaseSpeed
#define RouteWalk CollectRouteGates
#else
#define StepClear IsStepFreeOfCreatures
#define CreatureSpeed CreatureBaseSpeed
#define RouteWalk CollectRouteGates
#endif

#ifdef MODULE_SERVER
#define gNoDash lbl_4_bss_302D
#else
#define gNoDash lbl_2_bss_49A3D
#endif
extern s8 gNoDash; // HostGame1437C8.cpp's FLAG_B (placeholder)

struct RouteGates {
    u16 mGates[8];
    int mCount;
};

extern "C" {
void StepAlongAnglePtr(Vec2* pos, const f32* angle, f32 distance); // moves pos along angle
// How far the way along angle is clear, up to range (Creature_2.cpp).
u8 StepClear(CCreature* self, Camera* area, const Vec2* from, const f32* angle, f32* outDist, CCreature** outHit,
             int mode, u8 skipAllies, f32 range);
f32 CreatureSpeed(CCreature* c);
void RouteWalk(CameraField* f, const Vec2* pos, s8 dir, RouteGates* gates, f32 radius, f32 speed);
}
u16 RouteFirstStep(CameraField* f, const Vec2* from, const Vec2* to, RouteGates* gates, Vec2* hit);
int VariantB(int id, int kind); // Variants114DA4.cpp (returns an s16; declared int here)
u8 CanWalkTo(SCreature* c, SZone* zone, const Vec2* to, int a); // Creature_2.cpp (placeholder)

PhenomenonPlasmaDash::PhenomenonPlasmaDash(const f32& angle, f32 distance) : Phenomenon(0x5A, 0x21) {
    mAngle = angle;
    mDistance = distance;
}

static inline const f32& FacingOf(const SCreature* c) { return c->mFacing; }

void PhenomenonPlasmaDash::Apply(PhenomenonResult* out) {
    Phenomenon::Apply(out);
    if (mTarget->mHp > 0 && mTarget->GetStatus()->mKind != 4 && !mTarget->CanGuard()) {
        bool busy;
        SCreature* c = mTarget;
        busy = false;
        if (c->V74() || c->V78()) {
            busy = true;
        }
        if (!busy && mTarget->mNoWarp <= 0 && !(mTarget->mFlags22 & 0x10) && !gNoDash) {
            if (!(mTarget->mFlags23 & 0x10)) {
                mTarget->mFacing = mAngle;
            }
            f32 reach;
            CCreature* hit;
            StepClear(mTarget->Base(), (Camera*)mTarget->mZone, &mTarget->mPos, &FacingOf(mTarget), &reach, &hit, 0, 0, mDistance);
            static f32 sStep = 1.5f * CreatureSpeed(mTarget->Base());
            f32 step;
            f32 moved = 0.0f;
            step = sStep;
            while (moved < reach) {
                f32 s = reach - moved;
                if (s > step) {
                    s = step;
                    moved += step;
                } else {
                    moved = reach;
                }
                Vec2 from = mTarget->mPos;
                Vec2 to = from;
                StepAlongAnglePtr(&to, &mTarget->mFacing, s);
                CameraField* field = ((Camera*)mTarget->mZone)->GetField();
                RouteGates gates;
                gates.mCount = 0;
                RouteWalk(field, &from, -1, &gates, mTarget->Base()->mRadius, 0.0f);
                Vec2 at;
                if (RouteFirstStep(field, &from, &to, &gates, &at) != 0xFFFF
                    || !CanWalkTo(mTarget, mTarget->mZone, &to, 3)) {
                    break;
                }
                mTarget->mPos = to;
            }
            out->mSuccess = 1;
            out->mY = mTarget->mFacing;
            *(Vec2*)&out->mSpotY = mTarget->mPos;
            mTarget->SetNoWarp(VariantB(0x82, mTarget->unk2), 0);
            mTarget->ResetTrail();
            return;
        }
    }
    out->mSuccess = 0;
}

PHENOMENON_DEFINE_CG(PhenomenonPlasmaDash, 0x34)
