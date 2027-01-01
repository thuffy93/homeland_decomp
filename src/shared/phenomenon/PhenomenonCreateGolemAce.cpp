// Creates a capsule golem (the golem egg ace tool) in front of the source.
// Placeholder names.
#include "game/Phenomenon.h"
#include "game/Camera.h"

struct ScriptClass;
ScriptClass* FindScriptClass(void* image, const char* name);
f32 GetModelSize(int kind);
extern "C" void StepAlongAnglePtr(Vec2* pos, const f32* angle, f32 distance); // move along an angle

// Unreferenced (a file static common to many units).
static const u32 sUnused[4] = {0, 0, 6, 0};

static u8 FindGolemSpot(Vec2* out, SCreature* src);

PhenomenonCreateGolemAce::PhenomenonCreateGolemAce() : Phenomenon(0x5A, 0x21) {}

void PhenomenonCreateGolemAce::Apply(PhenomenonResult* out) {
    Phenomenon::Apply(out);
    SZone* zone = mSource->mZone;
    Vec2 pos;
    if (FindGolemSpot(&pos, mSource)) {
        ScriptClass* cls = FindScriptClass(zone->ScriptImage(), "MonsterCapsuleGolem");
        if (cls) {
            if (zone->Spawn(cls, 0xA2, 0, 0xD, pos.x, pos.y)) {
                out->mSuccess = 0;
                out->mSpotX = pos.x;
                out->mSpotY = pos.y;
            } else {
                out->mSuccess = 3;
            }
        }
    } else {
        out->mSuccess = 2;
    }
}

// A free spot 15 ahead of the source, stepping back 2 at a time.
static u8 FindGolemSpot(Vec2* out, SCreature* src) {
    Vec2 pos;
    pos = src->mPos;
    StepAlongAnglePtr(&pos, &src->mFacing, 15.0f);
    f32 size = GetModelSize(0x93);
    for (int i = 0; i < 4.0f; i++) {
        if (src->mZone->IsFreeSpot(&pos, 0, size) && !((Camera*)src->mZone)->GetField()->IsBlocked(&src->mPos, &pos)) {
            *out = pos;
            return 1;
        }
        StepAlongAnglePtr(&pos, &src->mFacing, -2.0f);
    }
    return 0;
}

PHENOMENON_DEFINE_CG(PhenomenonCreateGolemAce, 0x36)
