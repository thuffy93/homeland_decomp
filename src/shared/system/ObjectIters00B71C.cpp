// Iterators over the world's object table (alone ObjectIters00B71C, server
// ObjectIters00B71C, client ObjectIters00B71C): 48 slots of object pointers (65 in the server
// and client; the client has only some of the iterators). Each iterator keeps
// [begin - 1, end) and a cursor; First moves to the first slot that passes
// its filter, Next to the following one. Filters: present and active
// (CreatureIter), of one kind, present (ObjectRange), within a radius of a
// point, and within reach of a creature. Names are placeholders.
#include "types.h"
#include "game/common.h"

extern "C" f32 Vec2Distance(const Vec2* a, const Vec2* b); // distance (main.dol)

class CCreature;
struct Camera;
f32 ReachDistance(CCreature* a, CCreature* b);

#if defined(MODULE_SERVER) || defined(MODULE_CLIENT)
enum { OBJECT_SLOTS = 65 };
#else
enum { OBJECT_SLOTS = 48 };
#endif

struct WorldObject {
    /* 0x00 */ u8 unk0[4];
    /* 0x04 */ u16 mKind;
    /* 0x06 */ u8 unk6[0x28 - 6];
    /* 0x28 */ Vec2 mPos;
    /* 0x30 */ u8 unk30[0x48 - 0x30];
    /* 0x48 */ u8 mInactive;
};

struct CreatureIter {
    CreatureIter(void* table, int from, int count);
    CreatureIter(Camera* area);
    void Next();
    void First();

    WorldObject** mBegin;
    WorldObject** mEnd;
    WorldObject** mCur;
};

struct KindIter {
    KindIter(void* table, int from, int count, int kind);
    void Next();
    void First();

    WorldObject** mBegin;
    WorldObject** mEnd;
    WorldObject** mCur;
    int mKind;
};

struct ObjectRange {
    ObjectRange(void* table, int from, int count);
    ObjectRange(Camera* area);
    void Next();
    void First();

    WorldObject** mBegin;
    WorldObject** mEnd;
    WorldObject** mCur;
};

struct KindRange {
    KindRange(void* table, int from, int count, int kind);
    void Next();
    void First();

    WorldObject** mBegin;
    WorldObject** mEnd;
    WorldObject** mCur;
    int mKind;
};

struct NearIter {
    NearIter(const Vec2* center, f32 radius, void* table);
    void Next();
    void First();

    Vec2 mCenter;
    f32 mRadius;
    WorldObject** mBegin;
    WorldObject** mEnd;
    WorldObject** mCur;
};

struct ReachIter {
    ReachIter(CCreature* center, f32 range, void* table);
    void Next();
    void First();

    CCreature* mCenter;
    f32 mRange;
    WorldObject** mBegin;
    WorldObject** mEnd;
    WorldObject** mCur;
};

#ifndef MODULE_CLIENT
CreatureIter::CreatureIter(void* table, int from, int count) {
    WorldObject** p = (WorldObject**)table + from;
    mBegin = p - 1;
    mEnd = p + count;
    First();
}

#endif

CreatureIter::CreatureIter(Camera* area) {
    mBegin = (WorldObject**)area - 1;
    mEnd = (WorldObject**)area + OBJECT_SLOTS;
    First();
}

void CreatureIter::Next() {
    WorldObject* o;
    do {
        mCur++;
        o = *mCur;
        if (mCur >= mEnd) {
            return;
        }
    } while (o == 0 || o->mInactive != 0);
}

void CreatureIter::First() {
    mCur = mBegin;
    Next();
}

#ifndef MODULE_CLIENT
KindIter::KindIter(void* table, int from, int count, int kind) {
    WorldObject** p = (WorldObject**)table + from;
    mBegin = p - 1;
    mEnd = p + count;
    mKind = kind;
    First();
}

void KindIter::Next() {
    WorldObject* o;
    do {
        mCur++;
        o = *mCur;
        if (mCur >= mEnd) {
            return;
        }
    } while (o == 0 || mKind != o->mKind || o->mInactive != 0);
}

void KindIter::First() {
    mCur = mBegin;
    Next();
}

#endif

ObjectRange::ObjectRange(void* table, int from, int count) {
    WorldObject** p = (WorldObject**)table + from;
    mBegin = p - 1;
    mEnd = p + count;
    First();
}

ObjectRange::ObjectRange(Camera* area) {
    mBegin = (WorldObject**)area - 1;
    mEnd = (WorldObject**)area + OBJECT_SLOTS;
    First();
}

void ObjectRange::Next() {
    do {
        mCur++;
        if (mCur >= mEnd) {
            return;
        }
    } while (*mCur == 0);
}

void ObjectRange::First() {
    mCur = mBegin;
    Next();
}

KindRange::KindRange(void* table, int from, int count, int kind) {
    WorldObject** p = (WorldObject**)table + from;
    mBegin = p - 1;
    mEnd = p + count;
    mKind = kind;
    First();
}

void KindRange::Next() {
    WorldObject* o;
    do {
        mCur++;
        o = *mCur;
        if (mCur >= mEnd) {
            return;
        }
    } while (o == 0 || mKind != o->mKind);
}

void KindRange::First() {
    mCur = mBegin;
    Next();
}

#ifndef MODULE_CLIENT
NearIter::NearIter(const Vec2* center, f32 radius, void* table) {
    mCenter = *center;
    mRadius = radius;
    mBegin = (WorldObject**)table - 1;
    mEnd = (WorldObject**)table + OBJECT_SLOTS;
    First();
}

void NearIter::Next() {
    while (true) {
        mCur++;
        if (mCur >= mEnd) {
            return;
        }
        WorldObject* o = *mCur;
        if (o == 0 || o->mInactive != 0) {
            continue;
        }
        if (Vec2Distance(&o->mPos, &mCenter) > mRadius) {
            continue;
        }
        return;
    }
}

void NearIter::First() {
    mCur = mBegin;
    Next();
}

ReachIter::ReachIter(CCreature* center, f32 range, void* table) {
    mCenter = center;
    mRange = range;
    mBegin = (WorldObject**)table - 1;
    mEnd = (WorldObject**)table + OBJECT_SLOTS;
    First();
}

void ReachIter::Next() {
    while (true) {
        mCur++;
        if (mCur >= mEnd) {
            return;
        }
        WorldObject* o = *mCur;
        if (o == 0 || o->mInactive != 0) {
            continue;
        }
        if (ReachDistance((CCreature*)o, mCenter) > mRange) {
            continue;
        }
        return;
    }
}

void ReachIter::First() {
    mCur = mBegin;
    Next();
}
#endif
