// Changes the target into another model. Placeholder names.
#include "game/Phenomenon.h"
#include "game/Random.h"
#include "game/Zone.h"

#ifdef MODULE_SERVER
#define TRANSFORM_PLAYERS 0x23
#else
#define TRANSFORM_PLAYERS 0x12
#endif

#ifdef MODULE_SERVER
#endif
extern "C" int CountAccountPlayers(void); // the number of players (placeholder)
extern "C" s16 RandomRangeS16(Random* r, s16 lo, s16 hi); // lo..hi

// The net objects, a kind at a time (CellIters00C77C.cpp).
struct PoolView {
    u8 mFlags[4];
    u8* mCells;
    u8 mUsed[4];
    int mCellSize;
};

struct PoolIter {
    PoolIter(void* array, int start, int count, int kind);
    void Next();
    void* Get() { return mArray->mCells + mIndex * mArray->mCellSize; }

    PoolView* mArray;
    int mKind;
    int mStart;
    int mEnd;
    int mIndex;
};

extern int gNetObjects;

// The filled slots of a zone list (the original inlines this count).
static inline int CountSlots(ZoneTable& t) {
    u16 n = 0;
    for (int i = 0; i < ZONE_SLOTS; i++) {
        if (t.mSlots[i]) {
            n++;
        }
    }
    return n;
}

// A predicate for SZone::Collect (= CreaturePredicate).
struct SZone::FilterObj {
    virtual u8 Test(SCreature* creature) const = 0;
};

// The creatures of the same kind as the owner (placeholder).
struct FriendKindFilterObj : public SZone::FilterObj {
    FriendKindFilterObj(SCreature* owner) : mOwner(owner) {}
    virtual u8 Test(SCreature* creature) const;

    SCreature* mOwner;
};

PhenomenonTransform::PhenomenonTransform(u8 kind, SCreature* source, SCreature* target, u16 model)
    : Phenomenon(target, source, 0x5A, 0x21) {
    mModel = model;
    mKind14 = kind;
}

#pragma push
#pragma opt_propagation off // without it one compare in the 0x3D loop has its operands swapped
void PhenomenonTransform::Apply(PhenomenonResult* out) {
    ZoneTable list;
    u16 model = mSource->mModelId;
    Phenomenon::Apply(out);
    TransformResult* result = (TransformResult*)out;
    result->mFailed = 0;
    SCreature* source = mSource;
    SCondition* cond = &source->mParams;
    if (cond->mSlots[0xB] != 0x21) {
        out->mFlags |= 1;
        mKind14 = 0x3F;
    } else {
        switch (mKind14) {
        case 0x39:
        case 0x3A:
        case 0x3B:
            if (*(s8*)&source->mZone->m539) {
                cond->Add10(0x7FFF);
                model = 0;
            } else {
                result->mFailed = 1;
                mKind14 = 0x3F;
            }
            break;
        case 0x37:
        case 0x38:
            switch (mModel) {
            case 0x10E:
            case 0x10F:
            case 0x110:
                out->mFlags |= 1;
                mKind14 = 0x3F;
                break;
            default:
                cond->Add11(0x7FFF);
                model = mModel;
                break;
            }
            break;
        case 0x3C: {
            int count = CountAccountPlayers();
            if (count) {
                int pick = RandomRangeS16(&gRandom, 0, count - 1);
                PoolIter it = PoolIter(&gNetObjects, 0, TRANSFORM_PLAYERS, 0x8011);
                int i = 0;
                for (; it.mIndex < it.mEnd; it.Next()) {
                    SCreature* c = (SCreature*)it.Get();
                    if (i == pick) {
                        mSource->mParams.Add12(0x7FFF);
                        model = c->mModelId;
                        break;
                    }
                    i++;
                }
            } else {
                out->mFlags |= 1;
                mKind14 = 0x3F;
            }
            break;
        }
        case 0x3D: {
            FriendKindFilterObj filter(source);
            list = source->mZone->Collect((CreaturePredicate*)&filter, 0);
            int n = CountSlots(list);
            if (n) {
                mSource->mParams.Add11(0x7FFF);
                SCreature* c;
                for (int tries = 0; tries < 10; tries++) {
                    u16 idx = RandomRangeS16(&gRandom, 0, n - 1);
                    if (idx >= ZONE_SLOTS) {
                        HANG();
                    }
                    c = (SCreature*)list.mSlots[idx];
                    int mine = mSource->mModelId;
                    if (c->mModelId != mine) {
                        break;
                    }
                }
                model = c->mModelId;
            } else {
                out->mFlags |= 1;
                mKind14 = 0x3F;
            }
            break;
        }
        case 0x3E:
            model = mModel;
            cond->Add12(0x7FFF);
            break;
        }
    }
    mTarget = mSource;
    mTarget->mForm = model;
    mTarget->mTransformKind = mKind14;
    out->mItem = model; // unsigned: a sign extension here moves the epilogue
    result->mKind = mKind14;
}
#pragma pop

u8 FriendKindFilterObj::Test(SCreature* creature) const {
    if ((int)mOwner->mModelId == (int)creature->mModelId) {
        return 0;
    }
    return mOwner->IsFriendOf(creature);
}

PHENOMENON_DEFINE_CG(PhenomenonTransform, 0x30)
