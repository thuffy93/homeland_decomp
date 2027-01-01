// Script arrays of creatures (class "CreatureArray") (alone CreatureArray14A140,
// server CreatureArray14A140). Names are placeholders.
#include "types.h"

struct ScriptValue {
    ScriptValue() {}

    int mRaw; // (n << 2) | 1 for an integer

    static ScriptValue Make(int raw);
    int ToInt() const;
};
struct ScriptObject;
ScriptValue GetScriptSlot(ScriptObject* obj, int index);
ScriptValue GetScriptElement(ScriptObject* obj, int index);
void SetScriptSlot(ScriptObject* obj, int index, ScriptValue value);
void SetScriptElement(ScriptObject* obj, int index, ScriptValue value);

// The slot setter goes through an inline (it decides the stack slots of the
// value temporaries).
static inline void SetSlotRaw(ScriptObject* obj, int index, int raw) {
    SetScriptSlot(obj, index, ScriptValue::Make(raw));
}

struct ScriptClass;
extern u8 gScriptClasses[];
ScriptClass* FindScriptClass(void* registry, const char* name);
void SetScriptClass(ScriptObject* obj, ScriptClass* cls);
int ScriptRawOf(void* p);
const char* ScriptValueText(ScriptValue* v);
void* ScriptNameId(const char* text);
void* WorldLookup(void* a);
void* WorldKeyB(void* p);

void MakeCreatureArray(ScriptObject* obj) {
    ScriptClass* cls = FindScriptClass(gScriptClasses, "CreatureArray");
    if (!cls) {
        while (true) {
        }
    }
    SetScriptClass(obj, cls);
    SetSlotRaw(obj, 0, 1);
}

void FillCreatureArray(ScriptObject* obj, u8** creatures, int count) {
    SetSlotRaw(obj, 0, (count << 2) | 1);
    for (int i = 0; i < count; i++) {
        SetScriptElement(obj, i, ScriptValue::Make(ScriptRawOf(creatures[i] + 0x60)));
    }
}

void ReadCreatureArray(ScriptObject* obj, void** creatures, int* count) {
    for (int i = 0; i < GetScriptSlot(obj, 0).ToInt(); i++) {
        creatures[i] = WorldKeyB(WorldLookup(ScriptNameId(ScriptValueText(&GetScriptElement(obj, i)))));
    }
    *count = GetScriptSlot(obj, 0).ToInt();
}

void CheckScriptZero(ScriptValue* v) {
    if (v->mRaw == 1) {
        return;
    }
    while (true) {
    }
}

