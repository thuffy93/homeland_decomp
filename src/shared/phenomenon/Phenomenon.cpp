// The phenomenon base class and the cell pool phenomena are allocated from
// (alone and server). Placeholder names.
#include "game/Phenomenon.h"
#include "game/main/CellArray.h"

template <class T>
class TCellArray : public CellArray {
public:
    ~TCellArray() {}
};

// Pool size: 49 phenomena in alone, 66 in server.
#ifdef MODULE_SERVER
#define PHENOMENON_COUNT 0x42
#else
#define PHENOMENON_COUNT 0x31
#endif

static u8 sMemory[((PHENOMENON_COUNT + 3) & ~3) + 0x3C * PHENOMENON_COUNT];
static TCellArray<Phenomenon> sCells;

void Phenomenon::InitPool() {
    sCells.Init(sMemory, 0x3C, PHENOMENON_COUNT, (int)"_phCellArray");
}

void Phenomenon::ReleasePool() {
    sCells.Release();
}

void* Phenomenon::operator new(u32 size) {
    if (size > 0x3C) {
        HANG();
    }
    void* p = sCells.Alloc(size);
    if (!p) {
        HANG();
    }
    return p;
}

void Phenomenon::operator delete(void* p) {
    ((CellArray*)&sCells)->Free(sCells.IndexOf(p));
}

void Phenomenon::Apply(PhenomenonResult* out) {
    if (!mTarget) {
        HANG();
    }
    out->mType = GetId();
    out->mCreatureId = mTarget->mId;
}

void Phenomenon::ApplyAgain(PhenomenonResult* out) {
    Apply(out);
}

void Phenomenon::ApplyQuiet(PhenomenonResult* out) {
    Phenomenon::Apply(out);
    out->mFlags |= (u8)4;
}
