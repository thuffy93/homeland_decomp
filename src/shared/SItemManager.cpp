// The host's item manager (alone unk_10F9B0, server unk_073B64): the pool
// of items (gIdObjects), item creation by ID, and the per-item flags of the
// unique items (IDs 0x77-0x171; bit 0: still available, bit 1: known).
// Names are placeholders.
// NONMATCHING: HostCallA (99.7%): the original frame is 0x10 bigger (an
// extra 4-byte slot below the second notice buffer).
#include "game/SCreature.h"
#include "game/Item.h"
#include "game/StateCC.h"
#include "game/main/CellArray.h"
#include "game/main/mpsStream.h"

#define HANG() while (true) {}

extern "C" {
int sprintf(char* buf, const char* format, ...);
unsigned long strlen(const char* s);
void* fn_80019178(void* array, int index); // CellArray::Get (main.dol)
}

void fn_800187B8(mpsStream* stream, u8* out, u32 count); // bytes (main.dol)

// A CellArray addressed by 16-bit IDs (main.dol unk_80019524.cpp).
class ObjArray : public CellArray {
public:
    ObjArray();

    virtual void Init(void* mem, s32 cellSize, s32 count, int arg);
    virtual void Create(int heap, s32 cellSize, s32 count, int arg);
    virtual void Release();
    virtual void Free(int index);

    /* 0x18 */ u8* mGenerations;
};

template <class T>
class TObjArray : public ObjArray {
public:
    TObjArray() {}
};

// The items (alone 0x10F068 and on: SItem.cpp and the item class units).
class SMoneyItem : public SItem {
public:
    SMoneyItem(int id);
    u8 unk10[8];
};
class SWeapon : public SItem {
public:
    SWeapon(int id);
    u8 unk10[4];
};
class SShield : public SItem {
public:
    SShield(int id);
};
class SNecklace : public SItem {
public:
    SNecklace(int id);
};
class SBondItem : public SItem {
public:
    SBondItem(int id);
    u8 unk10[8];
};
class SToolItem : public SItem {
public:
    SToolItem(int id);
    virtual void V8();
    u8 unk10[4];
};
class SToolBoomerang : public SItem {
public:
    SToolBoomerang(int id);
    u8 unk10[4];
};
class SToolZoneJumpOut : public SItem {
public:
    SToolZoneJumpOut(int id);
    u8 unk10[8];
};
class SToolGolemEgg : public SToolItem {
public:
    SToolGolemEgg(int id) : SToolItem(id) {}
    virtual void V8();
};
class SToolGolemEggAce : public SToolItem {
public:
    SToolGolemEggAce(int id) : SToolItem(id) {}
    virtual void V8();
};

// Host notices (a table of format strings, alone unk_115184).
extern const char* const gHostText9;
extern const char* const gHostText10;
extern const char* const gHostText11;
extern const char* const gHostText12;

int HostSay(const char* text, bool a, int b); // alone 0xA07F0 (placeholder)
u8 ListHas(void* list, void* p);              // alone 0x20C0 (placeholder)
void BagRemove(SBag* bag, SItem* item);       // alone 0x110798

extern "C" int lbl_804D6DA4; // chat allowed (main.dol), placeholder

// A cell pool walk (as in HostWorldState1431C8.cpp).
struct CellArrayView {
    u8 unk0[4];
    u8* mCells;
    u8 unk8[4];
    s32 mCellSize;
};
struct PoolIter {
    PoolIter(void* array, int start, int count, int kind); // CellIters00C77C.cpp

    CellArrayView* mArray;
    int unk4;
    int unk8;
    int mEnd;
    int mIndex;

    void Next();
};
extern u8 gNetObjects[];

#ifdef MODULE_SERVER
#define PLAYER_MAX 35
#else
#define PLAYER_MAX 18
#endif

// The item pool's capacity.
#ifdef MODULE_SERVER
#define ITEM_POOL 0x230
#else
#define ITEM_POOL 0x120
#endif

#define ITEM_FIRST 0x77
#define ITEM_LAST 0x171
#define ITEM_COUNT (ITEM_LAST - ITEM_FIRST + 1)

struct ItemFlagBits {
    static const u8 kKnown = 2;
};

TObjArray<SItem> gIdObjects;
u8 gItemFlags[ITEM_COUNT];
s8 gItemNotice;

static inline u8* FlagsOf(int id) {
    return &gItemFlags[id - ITEM_FIRST];
}
static inline u8& FlagsRef(int id) {
    return gItemFlags[id - ITEM_FIRST];
}

static inline void ClearFlags(int id) {
    gItemFlags[id - ITEM_FIRST] &= ~1;
    gItemFlags[id - ITEM_FIRST] &= ~2;
}

// Whether a unique item is taken (no longer available).
static inline u8 IsItemTaken(int id) {
    u8 taken = 0;
    if (id >= ITEM_FIRST && id <= ITEM_LAST && !(gItemFlags[id - ITEM_FIRST] & 1)) {
        taken = 1;
    }
    return taken;
}

static inline void Notice(const char* format, int id) {
    char text[0x80];
    sprintf(text, format, gItemNames[id]);
    if (strlen(text) >= 0x80) {
        HANG();
    }
    HostSay(text, 1, 0);
}

void InitItems() {
    for (int i = 0; i < ITEM_COUNT; i++) {
        gItemFlags[i] = 1;
    }
    gIdObjects.Create(2, 0x54, ITEM_POOL, (int)"SItemManager");
    gItemNotice = 0;
}

void DeleteItems();

void ShutdownItems() {
    DeleteItems();
    gIdObjects.Release();
}

void DeleteItems() {
    int i = gIdObjects.mCount;
    while (i-- != 0) {
        if (gIdObjects.mUsed[i]) {
            delete (SItem*)fn_80019178(&gIdObjects, i);
        }
    }
}

SItem* MakeItem(int id) {
    SItem* item = 0;
    if (id == 0x76) {
        HANG();
    }
    if (id == 0x77) {
        item = new SMoneyItem(id);
    } else if (id >= 1 && id <= 0x35) {
        item = new SWeapon(id);
    } else if (id >= 0x36 && id <= 0x55) {
        item = new SShield(id);
    } else if (id >= 0x56 && id <= 0x75) {
        item = new SNecklace(id);
    } else if (id == 0x91) {
        if (!IsItemTaken(id)) {
            item = new SBondItem(id);
        }
    } else if ((u32)(id - 0x93) <= 3 || id == 0x97) {
        item = new SToolBoomerang(id);
    } else if (id == 0x91 || (u32)(id - 0x8D) <= 2 || id == 0x90) {
        item = new SToolZoneJumpOut(id);
    } else if ((u32)(id - 0x84) <= 4 || id == 0x89) {
        if (lbl_804D6DA4) {
            return 0;
        }
        item = new SToolGolemEgg(id);
    } else if (id == 0x8A) {
        item = new SToolGolemEggAce(0x8A);
    } else if (id >= ITEM_FIRST && id <= ITEM_LAST) {
        if (!IsItemTaken(id)) {
            gItemFlags[id - ITEM_FIRST] = 1;
            item = new SToolItem(id);
        } else {
            Notice(gHostText10, id);
            HostSay(gHostText11, 1, 0);
        }
    }
    return item;
}

void SetItemKnown(int id) {
    if (id >= ITEM_FIRST && id <= ITEM_LAST) {
        if (!(gItemFlags[id - ITEM_FIRST] & 2) && (gItemKind[id].mFlags & 0x80) && gItemNotice) {
            Notice(gHostText9, id);
        }
        gItemFlags[id - ITEM_FIRST] |= ItemFlagBits::kKnown;
    }
}

void TakeItemFromOwner(SItem* item);

void HostCallA(void* p, int notice) {
    int id = (int)p;
    CellArray::Iterator it(&gIdObjects);
    if (id < ITEM_FIRST || id > ITEM_LAST) {
        HANG();
    }
    if ((gItemFlags[id - ITEM_FIRST] & 2) && !IsItemTaken(id) && (s8)notice) {
        Notice(gHostText12, id);
        notice = 0;
    }
    for (; !it.IsEnd(); it.Next()) {
        SItem* item = (SItem*)it.Get();
        if (id == item->mId) {
            if (!IsItemTaken(id) && (s8)notice) {
                Notice(gHostText12, id);
            }
            TakeItemFromOwner(item);
        }
    }
    gItemFlags[id - ITEM_FIRST] &= ~1;
    gItemFlags[id - ITEM_FIRST] &= ~2;
}

void ClearItemFlags(int id) {
    if (id < ITEM_FIRST || id > ITEM_LAST) {
        HANG();
    }
    gItemFlags[id - ITEM_FIRST] &= ~1;
    gItemFlags[id - ITEM_FIRST] &= ~2;
}

void HostCallC(void* p) {
    gItemFlags[(int)p - ITEM_FIRST] |= 1;
}

// Removes the item from whichever player holds it.
void TakeItemFromOwner(SItem* item) {
    PoolIter it = PoolIter(gNetObjects, 0, PLAYER_MAX, 0x8011);
    for (; it.mIndex < it.mEnd; it.Next()) {
        u8* cell = it.mArray->mCells + it.mIndex * it.mArray->mCellSize;
        SCreature* creature = (SCreature*)cell;
        if (ListHas((u8*)((SCreature*)cell)->GetBag() + 0x4C, item)) {
            BagRemove(creature->GetBag(), item);
            break;
        }
    }
}

// The first known unique item that is still available (0: none).
int HostCallB(void*) {
    for (int i = 0; i < ITEM_COUNT; i++) {
        int id = i + ITEM_FIRST;
        if ((gItemKind[id].mFlags & 0x80) && (gItemFlags[i] & 3) == 3) {
            return id;
        }
    }
    return 0;
}

int HostCallD(void* p) {
    gItemNotice = 0;
    SetItemKnown((int)p);
    return 1;
}

void HostCallE(void*) {
    for (int i = 0; i < ITEM_COUNT; i++) {
        int id = i + ITEM_FIRST;
        if (gItemKind[id].mFlags & 0x80) {
            gItemFlags[i] &= ~2;
        }
    }
}

void SaveItemFlags(mpsStream* stream) {
    stream->WriteData(gItemFlags, ITEM_COUNT);
}

void LoadItemFlags(mpsStream* stream) {
    fn_800187B8(stream, gItemFlags, ITEM_COUNT);
}
