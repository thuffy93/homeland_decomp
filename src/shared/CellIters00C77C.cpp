// Iterators over a cell pool's used cells (alone CellIters00C77C, server
// CellIters00C77C): one over an index range, one that also matches each cell's
// kind (the u16 at +4). Names are placeholders.
#include "types.h"

extern "C" void* GetCellArrayEntry(void* array, int index); // CellArray::Get (main.dol)

struct CellPoolView {
    u8 unk0[0x10];
    int mCount;
};

class CellIter {
public:
    CellIter(void* array, int start, int count);
    CellIter(CellPoolView* array);
    void Next();
    void Reset();

    /* 0x0 */ void* mArray;
    /* 0x4 */ int mStart;
    /* 0x8 */ int mEnd;
    /* 0xC */ int mIndex;
};

CellIter::CellIter(void* array, int start, int count) {
    mArray = array;
    mStart = start;
    mEnd = start + count;
    Reset();
}

CellIter::CellIter(CellPoolView* array) {
    mArray = array;
    mStart = 0;
    mEnd = array->mCount;
    Reset();
}

void CellIter::Next() {
    do {
        mIndex++;
        if (mIndex >= mEnd) {
            return;
        }
    } while (!GetCellArrayEntry(mArray, mIndex));
}

void CellIter::Reset() {
    mIndex = mStart - 1;
    Next();
}

struct KindCell {
    u8 unk0[4];
    u16 mKind;
};

struct PoolIter {
    PoolIter(void* array, int start, int count, int kind);
    void Next();
    void Reset();

    /* 0x00 */ void* mArray;
    /* 0x04 */ int mKind;
    /* 0x08 */ int mStart;
    /* 0x0C */ int mEnd;
    /* 0x10 */ int mIndex;
};

PoolIter::PoolIter(void* array, int start, int count, int kind) {
    mArray = array;
    mKind = kind;
    mStart = start;
    mEnd = start + count;
    Reset();
}

void PoolIter::Next() {
    KindCell* cell;
    do {
        mIndex++;
        if (mIndex >= mEnd) {
            return;
        }
        cell = (KindCell*)GetCellArrayEntry(mArray, mIndex);
    } while (!cell || mKind != cell->mKind);
}

void PoolIter::Reset() {
    mIndex = mStart - 1;
    Next();
}
