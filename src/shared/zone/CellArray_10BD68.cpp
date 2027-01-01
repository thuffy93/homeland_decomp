// The zone manager's pool instantiations (alone unk_10BD68, server
// CellArray.cpp): TCellArray<T> for the zone moves, the passengers (an
// object list's nodes) and the passenger groups (the object lists), the
// move list's node, and the passenger pool's setup, release and lookup.
// Names are placeholders.
// The instantiations' vtables and RTTI are weak here; the copies the link
// keeps are ZoneManager1088DC.cpp's, just before this unit.
#include "types.h"
#include "game/common.h"
#include "game/ZonePools.h"

#ifdef MODULE_SERVER
#define PLAYER_MAX 0x23
#else
#define PLAYER_MAX 0x12
#endif

extern "C" void* GetCellArrayEntry(CellArray* array, int index); // CellArray::Get

struct CollectList {
    CollectNode* mHead;
    CollectNode mNodes[8];
};
// The zone moves' array: the cells and their list (members, so it has no
// vtable of its own; its destructor ends with the cells').
struct SZoneCollectInfoArray {
    ~SZoneCollectInfoArray();

    TCellArray<SZoneCollectInfo> mCells;
    CollectList mList;
};

SZoneCollectInfoArray::~SZoneCollectInfoArray() {}

CollectNode::~CollectNode() {
    mUsed = 0;
    mNext = 0;
}

CollectNode::CollectNode() {
    mUsed = 0;
}

SZonePassengerArray::~SZonePassengerArray() {}

SZonePassengerGroupArray::~SZonePassengerGroupArray() {}

void SZonePassengerArray::Setup() {
    mCells.Create(2, 0x28, PLAYER_MAX, (int)"SZonePassengerArray");
}

void SZonePassengerArray::Release() {
    ((CellArray*)&mCells)->Release();
}

SZonePassenger* SZonePassengerArray::Find(void* object) {
    for (int i = 0; i < mCells.mCount; i++) {
        void** cell = (void**)GetCellArrayEntry(&mCells, i);
        if (cell != 0 && *cell == object) {
            return (SZonePassenger*)cell;
        }
    }
    return 0;
}
