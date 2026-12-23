// Script arrays (server and alone AmeInstance_4; RTTI "AmeArray", script
// class "Array"; see game/AmeInstance.h): slot 0 holds the count (a script
// int) and slots 1.. the elements. Placeholder names.
// NONMATCHING: ScriptArrayContains (87%): exact with a non-const value parameter (the original
// reloads it for each compare) and GetScriptSlot(obj, 0).ToInt() for Count(obj), but the symbol
// name, ZoneApi132450 and script_callees.tsv say const.
#include "types.h"
#ifdef MODULE_ALONE
#include "alone/Ame.h"
#endif
#include "game/AmeInstance.h"

#define HANG() while (true) {}

extern ScriptValue gScriptNil;
extern u8 gScriptClasses[];
ScriptClass* FindScriptClass(void* registry, const char* name);

// A script int's raw value.
static inline ScriptValue IntValue(int n) {
    return ScriptValue::Make(n << 2 | 1);
}

static inline int Count(ScriptObject* obj) {
    return GetScriptSlot(obj, 0).ToInt();
}

// Writes a slot. The value goes by reference: the original keeps the setter's by-value copy
// below the caller's temporaries, which a direct call does not.
static inline void SetSlot(ScriptObject* obj, int i, const ScriptValue& value) {
    SetScriptSlot(obj, i, value);
}

static inline void SetCount(ScriptObject* obj, int n) {
    SetSlot(obj, 0, IntValue(n));
}

AmeArray::AmeArray(AmeInstanceArray* array) : AmeInstance(0, array, mSlotBuf, 0x29) {}

AmeArray::AmeArray(int owner, AmeInstanceArray* array) : AmeInstance(owner, array, mSlotBuf, 0x29) {}

void AmeArray::Init() {
    ScriptClass* cls = FindScriptClass(gScriptClasses, "Array");
    if (cls == NULL) {
        HANG();
    }
    if ((int)cls->mFieldCount != 0x29) {
        HANG();
    }
    SetScriptClass((ScriptObject*)this, cls);
    SetCount((ScriptObject*)this, 0);
}

// Sets element i, growing the array with nils.
void SetScriptElement(ScriptObject* obj, int i, ScriptValue value) {
    if (i < 0 || i >= 0x28) {
        HANG();
    }
    int n = GetScriptSlot(obj, 0).ToInt();
    if (n <= i) {
        for (int j = n; j < i; j++) {
            SetSlot(obj, j, gScriptNil);
        }
        SetSlot(obj, 0, IntValue(i + 1));
    }
    SetSlot(obj, i + 1, value);
}

ScriptValue GetScriptElement(ScriptObject* obj, int i) {
    int n = Count(obj);
    if (i < 0 || i >= n) {
        HANG();
    }
    return GetScriptSlot(obj, i + 1);
}

bool ScriptArrayContains(ScriptObject* obj, const ScriptValue* value) {
    int n = Count(obj);
    for (int i = 0; i < n; i++) {
        if (GetScriptSlot(obj, i + 1) == *value) {
            return true;
        }
    }
    return false;
}

// The elements as shorts.
void ScriptArrayBytes(ScriptObject* obj, s8* out) {
    for (int i = 0; i < Count(obj); i++) {
        ((s16*)out)[i] = ((AmeArray*)obj)->mSlotBuf[i + 1].ToInt();
    }
}

void GetScriptInts(ScriptObject* obj, int* out) {
    for (int i = 0; i < Count(obj); i++) {
        out[i] = ((AmeArray*)obj)->mSlotBuf[i + 1].ToInt();
    }
}

void ScriptArrayCopy(void* dst, ScriptObject* src) {
    SetCount((ScriptObject*)dst, Count(src));
    for (int i = 0; i < Count(src); i++) {
        SetSlot((ScriptObject*)dst, i + 1, GetScriptSlot(src, i + 1));
    }
}

// (Checks the object is an array: owner kind 0 or 1.)
void GetScriptObject(void* obj) {
    int owner = ((AmeInstance*)obj)->mOwner;
    if (owner != 0 && owner != 1) {
        HANG();
    }
}

