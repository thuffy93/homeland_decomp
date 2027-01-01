// An NPC's model (alone and client): allocated from a pool of 30 cells,
// updated together once a frame. Names are placeholders.
#include "game/CCreature.h"
#include "game/main/CellArray.h"

template <class T>
class TCellArray : public CellArray {
public:
    ~TCellArray() {}
};

// A typed walk over a pool's used cells. Its third word is inferred from
// UpdateAll's 0x20-byte frame.
template <class T>
class TCellIterator : public CellArray::Iterator {
public:
    TCellIterator(CellArray* array) : CellArray::Iterator(array) {}
    T* Get() const { return (T*)CellArray::Iterator::Get(); }

    /* 0x8 */ u32 unk8;
};

static TCellArray<AppearanceCNpc> sCells;

AppearanceCNpc::AppearanceCNpc(CCreature* owner) : AppearanceCCreature(owner) {}

void* AppearanceCNpc::operator new(unsigned long size) {
    return sCells.Alloc(size);
}

void AppearanceCNpc::operator delete(void* p) {
    CellArray& cells = sCells;
    cells.Free(cells.IndexOf(p));
}

void AppearanceCNpc::InitPool() {
    sCells.Create(2, sizeof(AppearanceCNpc), 30, (int)"AppearanceCNpc");
}

void AppearanceCNpc::ReleasePool() {
    sCells.Release();
}

void AppearanceCNpc::UpdateAll() {
    for (TCellIterator<AppearanceCNpc> it(&sCells); !it.IsEnd(); it.Next()) {
        it.Get()->V18();
    }
}

AppearanceCNpc::~AppearanceCNpc() {}
