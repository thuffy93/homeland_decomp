// Item queries for scripts (alone ItemQueries140B6C, server ItemQueries140B6C). Names
// are placeholders.
#include "types.h"
#include "game/Item.h"

struct ItemKindInfo {
    u16 mValue;
    u8 unk2[2];
    u16 mFlags; // 0x80, 0x08
};
extern const ItemKindInfo gItemKind[];
int ItemSubtype(int item);
int ItemQueryA(int item);
int ItemQueryB(int item);

struct IdObject {
    u16 mNetId;
    u16 mId;
};
extern u8 gIdObjects[];
extern "C" IdObject* ObjArrayFindById(void* array, u16 id); // cell by ID (main.dol)

const char* ItemName(int item) {
    if (item < 0 || item >= 0x172) {
        while (true) {
        }
    }
    return gItemNames[item];
}

static inline u8 IsItemId(int item) {
    u8 r;
    if (item >= 1 && item <= 0x75) {
        r = 1;
    } else {
        r = 0;
    }
    return r;
}

int ItemIdValid(int item) {
    return IsItemId(item) ? 1 : 0;
}

int ItemSubtypeOf(int item) {
    return ItemSubtype(item);
}

u8 ItemTestA(int item) {
    return ItemQueryA(item);
}

int ItemFlag80(int item) {
    return (gItemKind[item].mFlags >> 7) & 1;
}

u8 ItemTestB(int item) {
    return ItemQueryB(item);
}

int ItemKindValue(int item) {
    if (gItemKind[item].mFlags & 8) {
        return gItemKind[item].mValue;
    }
    return -1;
}

int IdObjectField(int id) {
    IdObject* obj = ObjArrayFindById(gIdObjects, id);
    return obj ? obj->mId : 0;
}
