#ifndef GAME_ZONEPOOLS_H
#define GAME_ZONEPOOLS_H
// The zone manager's pools (ZoneManager1088DC.cpp). Each is a struct
// holding a TCellArray<T> (a CellArray of T cells, whose vtable and RTTI
// carry the template's name); CellArray_10BD68.cpp has their destructors
// and the passenger pool's members. The zone moves' array
// (SZoneCollectInfoArray) also lists its cells and is declared by its
// users. Names come from the RTTI and the pools' Create names.
#include "types.h"
#include "game/main/CellArray.h"

template <class T>
class TCellArray : public CellArray {
public:
    TCellArray() {}
    ~TCellArray() {}
};

struct SZonePassenger;      // an object list's node (ListNode10C)
struct SZonePassengerGroup; // an object list (List10C)
class SZoneCollectInfo;     // a zone move

// The object lists' nodes.
struct SZonePassengerArray {
    SZonePassengerArray() { mCells.Clear(); }
    ~SZonePassengerArray();

    void Setup();
    void Release();
    SZonePassenger* Find(void* object);

    TCellArray<SZonePassenger> mCells;
};

// A walk over a pool's cells (a word more than CellArray::Iterator).
struct TCellIter : public CellArray::Iterator {
    TCellIter(CellArray* array) : CellArray::Iterator(array) {}

    u32 unk8;
};

struct SZonePassengerGroupArray;

// A walk over the object lists: its out-of-line constructor returns the
// iterator (Host10C27C.cpp).
struct SZonePassengerGroupIter : public TCellIter {
    SZonePassengerGroupIter(SZonePassengerGroupArray* array);
};

// The object lists (Host10C27C.cpp has the members).
struct SZonePassengerGroupArray {
    ~SZonePassengerGroupArray();

    void Setup();
    void Release();
    SZonePassengerGroup* Find(void* object);
    u8 HasValue(s16 value);

    TCellArray<SZonePassengerGroup> mCells;
};

// A node of the zone moves' list.
struct CollectNode {
    CollectNode();
    ~CollectNode();

    CollectNode* mNext;
    s8 mUsed;
    SZoneCollectInfo* mInfo;
};

#endif
