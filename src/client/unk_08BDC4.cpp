// TechniqueArray (client): the player's technique IDs, kept without
// repeats (at most 0x2E) and sorted, with an observer told of changes;
// and the techniques a kind learns between two levels. Placeholder names.
#include "types.h"
#include "game/StateCCP.h"
#include "game/common.h"

extern "C" void qsort(void* base, u32 count, u32 size, int (*compare)(const void*, const void*));
void SortTechniques(u8* techniques, int count); // CAbio.cpp
int CompareTechniques(const void* a, const void* b);

// The techniques a kind learns, by level (lbl_3_rodata_9DFC; id 0 ends).
struct LearnedTechnique {
    u8 mLevel;
    u8 mId;
};
extern "C" const LearnedTechnique* const lbl_3_rodata_9DFC[0x26];

bool TechniqueArray::Add(int count, const u8* ids) {
    int changed = 0;
    int failed = 0;
    for (u32 i = 0; i < (u32)count; i++) {
        u8 ok = AddOne(ids[i]);
        if (ok) {
            changed++;
        }
        if (!ok) {
            failed++;
        }
    }
    if (changed > 0) {
        Notify();
    }
    return failed == 0;
}

bool TechniqueArray::Remove(int count, const u8* ids) {
    int changed = 0;
    int failed = 0;
    for (u32 i = 0; i < (u32)count; i++) {
        u8 ok = RemoveOne(ids[i]);
        if (ok) {
            changed++;
        }
        if (!ok) {
            failed++;
        }
    }
    if (changed > 0) {
        Notify();
    }
    return failed == 0;
}

// Forgets the 19 techniques 0x9D-0xAF.
extern "C" void ForgetTechniques9DToAF(TechniqueArray* a) {
    u8 ids[0x13];
    for (int i = 0; i < 0x13; i++) {
        ids[i] = 0x9D + i;
    }
    a->Remove(0x13, ids);
}

// The techniques kind learns going from level from to level to (or loses
// going back), sorted; returns how many.
extern "C" int TechniquesLearnedBetween(u8* out, int kind, u8 from, u8 to) {
    if (kind < 1 || kind > 0x26) {
        while (true) {
        }
    }
    const LearnedTechnique* e = lbl_3_rodata_9DFC[kind - 1];
    int n = 0;
    if (from < to) {
        for (; e->mId; e++) {
            if (from + 1 <= e->mLevel && e->mLevel <= to) {
                out[n++] = e->mId;
            }
        }
    }
    if (to < from) {
        for (; e->mId; e++) {
            if (to + 1 <= e->mLevel && e->mLevel <= from) {
                out[n++] = e->mId;
            }
        }
    }
    SortTechniques(out, n);
    return n;
}

int TechniqueArray::CountIds(const u8* ids) {
    int n = 0;
    for (int i = 0; i < 0x2E; i++) {
        if (!ids[i]) {
            break;
        }
        n++;
    }
    return n;
}

void TechniqueArray::Sort() {
    qsort(mIds, mCount, 1, CompareTechniques);
}

u8 TechniqueArray::AddOne(u8 id) {
    int count = mCount;
    u8 added;
    if (IndexOf(id) >= 0) {
        added = 0;
    } else if (count < 0x2E) {
        added = 1;
        mIds[mCount++] = id;
    } else {
        added = 0;
    }
    return added;
}

// The index of id in ids (count if absent).
static inline int FindId(const u8* ids, int count, u8 id) {
    int i;
    for (i = 0; i < count; i++) {
        if (id == ids[i]) {
            break;
        }
    }
    return i;
}

// Removes the entry at i (if i < count), closing the gap.
static inline u8 RemoveAt(u8* ids, int& count, int i) {
    if (i < count) {
        count--;
        for (; i < count; i++) {
            ids[i] = ids[i + 1];
        }
        return 1;
    }
    return 0;
}

u8 TechniqueArray::RemoveOne(u8 id) {
    return RemoveAt(mIds, mCount, FindId(mIds, mCount, id));
}

void TechniqueArray::AddObserver(TechniqueArrayObserver* observer) {
    if (!observer) {
        while (true) {
        }
    }
    if (mObserver) {
        while (true) {
        }
    }
    mObserver = observer;
}

void TechniqueArray::RemoveObserver(TechniqueArrayObserver* observer) {
    if (!observer) {
        while (true) {
        }
    }
    if (mObserver != observer) {
        while (true) {
        }
    }
    mObserver = 0;
}

void TechniqueArray::Notify() {
    if (mObserver) {
        mObserver->OnChanged(this);
    }
}
