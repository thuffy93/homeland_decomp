#ifndef GAME_AMEINSTANCE_H
#define GAME_AMEINSTANCE_H

#include "types.h"
#include "game/ScriptVM.h"

// The script VM's objects (RTTI "AmeInstance"): a script class, its
// variable slots and the instance array it lives in. The script code calls
// it a ScriptObject (the free helpers below keep those names). Data is
// declared before the virtuals, so the vptr lands at 0x14. Placeholder
// names.
struct AmeInstanceArray;
class ScriptObject;
class ScriptManager;

#ifndef GAME_SCRIPTVALUE_DEFINED
#define GAME_SCRIPTVALUE_DEFINED
struct ScriptValue {
    ScriptValue() {}
    int mRaw;
};
#endif

class AmeInstance {
public:
    static void* operator new(u32 size, AmeInstanceArray* array);
    AmeInstance(int owner, AmeInstanceArray* array, ScriptValue* slots, int count);
    bool IsClass(const char* name);

    /* 0x00 */ int mOwner;
    /* 0x04 */ AmeInstanceArray* mArray;
    /* 0x08 */ ScriptClass* mClass;
    /* 0x0C */ ScriptValue* mSlots;
    /* 0x10 */ int mSlotCount;
    /* 0x14 */ // vtable

    virtual void GetClassName(char* out);
};

void SetScriptClass(ScriptObject* obj, ScriptClass* cls);
void ScriptCall11E770(ScriptObject* obj); // frees it
void ScriptCall11E7A0(void* obj, ScriptManager* manager);
void SetScriptSlot(ScriptObject* obj, int i, ScriptValue value);
ScriptValue GetScriptSlot(ScriptObject* obj, int i);

#endif
