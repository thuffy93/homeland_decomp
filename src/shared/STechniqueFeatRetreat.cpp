// A technique (feat or spell) on the host. Placeholder names.
// NONMATCHING: ApplyTo: the wait is extended into r5 (the original: r3, then
// the callback address straight into r5); scheduling.
#include "game/STechnique.h"
#include "game/Random.h"

// Unreferenced (a file static common to many units).
static const u32 sUnused[4] = {0, 0, 6, 0};

// Whether another creature stands within a distance of a spot (Creature_2.cpp;
// placeholder name).
#ifdef MODULE_SERVER
#define IsCrowded fn_4_E5F64
#else
#define IsCrowded fn_2_1FE1C
#endif
extern "C" u8 IsCrowded(CCreature* c, const Vec2* at, f32 distance);

// Where a spot search stands (FindSpot's third argument; Creature_2.cpp).
struct RetreatSpot {
    /* 0x00 */ Vec2 mPos;
    /* 0x08 */ u8 mOutside;
    /* 0x0C */ u32 mRing;
    /* 0x10 */ u32 mStep;
    /* 0x14 */ s8 mRestart;
    /* 0x15 */ s8 mOtherSide;
};

// Makes the target fall back to a free spot behind it.
STECHNIQUE_CLASS(STechniqueFeatRetreat);

STechniqueFeatRetreat::STechniqueFeatRetreat(int id, int kind, u16 target) : STechnique(id, kind, target) {}

void STechniqueFeatRetreat::Execute(SCreature* owner, s16* time) {
    Broadcast(owner);
    *time = VariantB(0x73, owner->unk2);
}

static void OnRetreatEnd(SCreature* creature);

void STechniqueFeatRetreat::ApplyTo(SCreature* owner, SCreature* target, TechniqueMsg* msg) {
    Phenomenon* phenomenon;
    s16 frames;
    int wait;
    owner->OnTechniqueTarget(target);
    PhenomenonResult result;
    result.mFlags = 0;
    result.mDamageResult = 0;
    SpotSearch search;
    search.mZone = target->mZone;
    search.mPos = target->mPos;
    search.mDistance = 10.0f;
    search.mAngle = NormalizeAngle(3.1415927f + target->mFacing);
    search.mSpread = 10.0f;
    search.mStep = 0.17453294f;
    search.mTries = 5;
    search.m20 = 0x12;
    search.m24 = 0;
    search.m28 = 0xFFFF;
    search.m2A = -1;
    RetreatSpot st;
    st.mRestart = 1;
    Vec2 spots[10];
    u32 n;
    st.mRestart = 1;
    for (n = 0; n < 10;) {
        if (!FindSpot(target, &search, &st.mPos)) {
            break;
        }
        if (!IsCrowded(target->Base(), &st.mPos, 8.0f)) {
            spots[n] = st.mPos;
            n++;
        }
    }
    if (n == 0) {
        st.mRestart = 1;
        for (n = 0; n < 10; n++) {
            if (!FindSpot(target, &search, &st.mPos)) {
                break;
            }
            spots[n] = st.mPos;
        }
    }
    if (n == 0) {
        search.m24 = 3;
        st.mRestart = 1;
        for (n = 0; n < 10; n++) {
            if (!FindSpot(target, &search, &st.mPos)) {
                break;
            }
            spots[n] = st.mPos;
        }
    }
    if (n != 0) {
        u8 i = fn_8001A830(&lbl_801ACAA4, 0, n - 1);
        phenomenon = new PhenomenonRetreat(spots[i]);
    } else {
        phenomenon = new PhenomenonRetreat();
    }
    if (phenomenon) {
        target->Receive(phenomenon, &result, owner);
        if (result.mCondition == 0) {
            frames = VariantA(0x73, owner->unk2);
            wait = frames;
            target->SetNoWarp((s16)wait + 0xF, OnRetreatEnd);
        }
        msg->Add(&result);
        delete phenomenon;
    }
}

// When the retreat ends.
static void OnRetreatEnd(SCreature* creature) {
    creature->OnEscaped();
}
