// Walks an object table, stopping at objects a filter accepts (alone
// FilteredRange10CD50, server FilteredRange10CD50). Names are placeholders.
#include "types.h"

struct Camera;
struct ObjectRange {
    ObjectRange(void* table, int from, int count);
    ObjectRange(Camera* area); // the whole table (ObjectIters00B71C.cpp)
    void Next();

    /* 0x0 */ void** mBegin;
    /* 0x4 */ void** mEnd;
    /* 0x8 */ void** mCur;
};
u8 RangeFilterRejects(void* filter, void* obj);

class FilteredRange {
public:
    FilteredRange(void* filter, void* table);
    int IsDone();
    void* Get();
    void Next();
    void Skip();

    /* 0x0 */ void* mFilter;
    /* 0x4 */ ObjectRange mRange;
};

FilteredRange::FilteredRange(void* filter, void* table) : mRange(ObjectRange((Camera*)table)) {
    mFilter = filter;
    Skip();
}

int FilteredRange::IsDone() {
    return mRange.mCur >= mRange.mEnd ? 1 : 0;
}

void* FilteredRange::Get() {
    return *mRange.mCur;
}

void FilteredRange::Next() {
    if (mRange.mCur < mRange.mEnd) {
        mRange.Next();
        Skip();
    }
}

void FilteredRange::Skip() {
    while (mRange.mCur < mRange.mEnd) {
        if (!RangeFilterRejects(mFilter, *mRange.mCur)) {
            break;
        }
        mRange.Next();
    }
}
