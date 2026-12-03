// The object-list pool's members (alone unk_10C27C, server unk_063350):
// its walk, setup ("SZonePassengerGroupArray", 18 cells of 0x34; the
// server's 35), release, the list holding an object and whether a list
// with a value exists. Names are placeholders.
// The walk is an iterator class whose out-of-line constructor (returning
// this) callers copy from.
#include "types.h"
#include "game/common.h"
#include "game/ZonePools.h"

#ifdef MODULE_SERVER
#define PLAYER_MAX 0x23
#else
#define PLAYER_MAX 0x12
#endif

u8 RangeFilterRejects(void* filter, void* obj);

SZonePassengerGroupIter::SZonePassengerGroupIter(SZonePassengerGroupArray* array) : TCellIter(&array->mCells) {}

void SZonePassengerGroupArray::Setup() {
    mCells.Create(2, 0x34, PLAYER_MAX, (int)"SZonePassengerGroupArray");
}

void SZonePassengerGroupArray::Release() {
    ((CellArray*)&mCells)->Release();
}

SZonePassengerGroup* SZonePassengerGroupArray::Find(void* object) {
    TCellIter it = SZonePassengerGroupIter(this);
    for (; !it.IsEnd(); it.Next()) {
        void* list = it.Get();
        if (RangeFilterRejects(list, object)) {
            return (SZonePassengerGroup*)list;
        }
    }
    return 0;
}

u8 SZonePassengerGroupArray::HasValue(s16 value) {
    TCellIter it = SZonePassengerGroupIter(this);
    for (; !it.IsEnd(); it.Next()) {
        if (value == *(s16*)((u8*)it.Get() + 0x2C)) {
            return 1;
        }
    }
    return 0;
}
