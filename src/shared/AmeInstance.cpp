// The script object base (server and alone AmeInstance; see
// game/AmeInstance.h). Placeholder names.
#include "types.h"
#ifdef MODULE_ALONE
#include "alone/Ame.h"
#endif
#include "game/AmeInstance.h"

#define HANG() while (true) {}

extern ScriptValue gScriptNil;

extern "C" {
char* strcpy(char* dst, const char* src);
int strcmp(const char* a, const char* b);
// AmeInstance_3.cpp (by address name).
void* AllocAmeInstance(AmeInstanceArray* array, u32 size);   // allocates a cell
void FreeAmeInstance(AmeInstanceArray* array, AmeInstance* obj); // frees it
void SetAmeInstanceOwner(AmeInstanceArray* array, void* obj, ScriptManager* manager);
}

void* AmeInstance::operator new(u32 size, AmeInstanceArray* array) {
    return AllocAmeInstance(array, size);
}

AmeInstance::AmeInstance(int owner, AmeInstanceArray* array, ScriptValue* slots, int count) {
    mOwner = owner;
    mArray = array;
    mSlots = slots;
    for (int i = 0; i < count; i++) {
        mSlots[i] = gScriptNil;
    }
    mSlotCount = count;
    mClass = 0;
}

void SetScriptClass(ScriptObject* obj, ScriptClass* cls) {
    ((AmeInstance*)obj)->mClass = cls;
}

void ScriptCall11E770(ScriptObject* obj) {
    AmeInstance* o = (AmeInstance*)obj;
    if (o->mArray) {
        FreeAmeInstance(o->mArray, o);
    }
}

void ScriptCall11E7A0(void* obj, ScriptManager* manager) {
    AmeInstanceArray* array = ((AmeInstance*)obj)->mArray;
    if (array == NULL) {
        HANG();
    }
    SetAmeInstanceOwner(array, obj, manager);
}

void SetScriptSlot(ScriptObject* obj, int i, ScriptValue value) {
    AmeInstance* o = (AmeInstance*)obj;
    if (i > o->mClass->mFlags + o->mClass->mFieldCount) {
        HANG();
    }
    o->mSlots[i] = value;
}

ScriptValue GetScriptSlot(ScriptObject* obj, int i) {
    AmeInstance* o = (AmeInstance*)obj;
    if (i > o->mClass->mFlags + o->mClass->mFieldCount) {
        HANG();
    }
    return o->mSlots[i];
}

bool AmeInstance::IsClass(const char* name) {
    return strcmp(name, mClass->mName) == 0;
}

// The variable of this name (the result is not used by the callers).
extern "C" bool ScriptRelease__FPv(const AmeInstance* obj, const char* name) {
    ScriptMemberRef ref;
    return obj->mClass->FindVariableByName(name, &ref);
}

void AmeInstance::GetClassName(char* out) {
    strcpy(out, mClass->mName);
}
