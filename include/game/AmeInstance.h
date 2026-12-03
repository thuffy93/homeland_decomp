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
    static ScriptValue Make(int raw); // ScriptValue1204A8.cpp
    int ToInt() const;
    bool operator==(ScriptValue other) const { return (u32)mRaw == (u32)other.mRaw; }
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

// A script array (RTTI "AmeArray", class "Array"; AmeInstance_4.cpp): slot 0
// holds the count, the elements follow (up to 0x28).
class AmeArray : public AmeInstance {
public:
    AmeArray(AmeInstanceArray* array);
    AmeArray(int owner, AmeInstanceArray* array);
    void Init();

    /* 0x18 */ ScriptValue mSlotBuf[0x29];
};

void SetScriptClass(ScriptObject* obj, ScriptClass* cls);
void ScriptCall11E770(ScriptObject* obj); // frees it
void ScriptCall11E7A0(void* obj, ScriptManager* manager);
void SetScriptSlot(ScriptObject* obj, int i, ScriptValue value);
ScriptValue GetScriptSlot(ScriptObject* obj, int i);

#endif
