// The script object pool (server and alone AmeInstance_3; RTTI
// "AmeInstanceArray"): 32 cells of 0xBC bytes (TObjArray<AmeInstance>) and
// each cell's owning script manager; creates arrays, creature arrays and
// words, and frees a manager's objects. Placeholder names.
// NONMATCHING: .data only (the original's ends in a padding word).
#include "types.h"
#ifdef MODULE_ALONE
#include "alone/Ame.h"
#endif
#include "game/AmeInstance.h"
#include "game/ObjArray.h"

#define HANG() while (true) {}

extern "C" void* fn_80019178(CellArray* cells, int index); // ObjArray::Get

class AmeWord : public AmeInstance {
public:
    AmeWord(AmeInstanceArray* array);
    void Init(const char* text);
    u8 unk18[0x48 - 0x18];
};

// A creature array (RTTI "AmeCreatureArray").
class AmeCreatureArray : public AmeArray {
public:
    AmeCreatureArray(AmeInstanceArray* array) : AmeArray(1, array) {}
};

void MakeCreatureArray(ScriptObject* obj);

struct AmeInstanceArray {
    void Setup();
    void Release();

    /* 0x0000 */ TObjArray<AmeInstance> mArray;
    /* 0x001C */ u8 mCells[0x17DC - 0x1C];
    /* 0x17DC */ ScriptManager* mOwners[0x20];
};

// (Other units call these by their address names.)
#define AmeAlloc fn_4_B2F98
#define AmeFree fn_4_B2FC4
#define AmeSetOwner fn_4_B3158
#define AmeFreeOwned fn_4_B319C
extern "C" {
void* AmeAlloc(AmeInstanceArray* array, u32 size);
void AmeFree(AmeInstanceArray* array, AmeInstance* obj);
void AmeSetOwner(AmeInstanceArray* array, void* obj, ScriptManager* owner);
void AmeFreeOwned(AmeInstanceArray* array, ScriptManager* owner);
}

void AmeInstanceArray::Setup() {
    mArray.Init(mCells, 0xBC, 0x20, (int)"AmeInstanceArray");
    for (int i = 0; i < 0x20; i++) {
        mOwners[i] = 0;
    }
}

void AmeInstanceArray::Release() {
    mArray.Release();
}

void* AmeAlloc(AmeInstanceArray* array, u32 size) {
    void* p = array->mArray.Alloc(size);
    if (p == NULL) {
        HANG();
    }
    return p;
}

static inline void SetOwnerOf(AmeInstanceArray* array, void* obj, ScriptManager* owner) {
    array->mOwners[array->mArray.IndexOf(obj)] = owner;
}

void AmeFree(AmeInstanceArray* array, AmeInstance* obj) {
    int i = array->mArray.IndexOf(obj);
    array->mOwners[i] = 0;
    i = array->mArray.IndexOf(obj);
    array->mArray.Free(i);
}

AmeArray* ScriptCall11EEB0(void* array) {
    AmeArray* a = new ((AmeInstanceArray*)array) AmeArray((AmeInstanceArray*)array);
    a->Init();
    return a;
}

AmeArray* ScriptObjArrayAlloc(void* array) {
    AmeArray* a = new ((AmeInstanceArray*)array) AmeCreatureArray((AmeInstanceArray*)array);
    MakeCreatureArray((ScriptObject*)a);
    return a;
}

AmeWord* ScriptWordNew(void* array, int text) {
    AmeWord* w = new ((AmeInstanceArray*)array) AmeWord((AmeInstanceArray*)array);
    w->Init((const char*)text);
    return w;
}

void AmeSetOwner(AmeInstanceArray* array, void* obj, ScriptManager* owner) {
    SetOwnerOf(array, obj, owner);
}

void AmeFreeOwned(AmeInstanceArray* array, ScriptManager* owner) {
    for (int i = 0; i < 0x20; i++) {
        if (array->mOwners[i] == owner) {
            ScriptCall11E770((ScriptObject*)fn_80019178(&array->mArray, i));
        }
    }
}
