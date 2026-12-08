// Script builtins on the current script array (alone unk_140F24, server
// unk_0D5C54): count, append, filter through a script predicate, drop
// nils and remove values. Names are placeholders.
// NONMATCHING:
// - ScriptArrayFilter (90%): register allocation and declaration order.
#include "types.h"

struct ScriptValue {
    ScriptValue() { mRaw = -1; } // nil; the out-of-line copy is alone 0x106ADC

    int mRaw;

    static ScriptValue Make(int raw);
    int ToInt() const;
    bool IsNil() const { return (u32)mRaw == 0xFFFFFFFF; }
    bool operator==(ScriptValue other) const { return (u32)mRaw == (u32)other.mRaw; }
};
extern ScriptValue gScriptNil;

struct ScriptMemberRef {
    const char* mName;
    u8* mCode;
    int mArgCount;
};
class ScriptClass {
public:
    bool HasMethod(const char* name);
    bool FindVariableByName(const char* name, ScriptMemberRef* out);
};
struct ScriptInstance {
    u8 unk0[8];
    ScriptClass* mClass;
};
class AmeThreadArray {
public:
    ScriptValue CallMethod(ScriptClass* cls, const char* name, int argc, ScriptValue* args);
    ScriptValue CallMember(ScriptInstance* self, const char* name, ScriptMemberRef* ref, int argc, ScriptValue* args);
};
struct ScriptManager {
    AmeThreadArray* mThreads;
    u8 unk4[4];
    void* mStrings;
};
extern ScriptManager* gScriptManager;
static inline ScriptManager* Mgr() { return gScriptManager; }

struct ScriptObject;
ScriptObject* GetScriptObject(void* id);
ScriptObject* CurrentScriptArray();               // alone 0x11A9B8
ScriptValue GetScriptSlot(ScriptObject* obj, int index);
ScriptValue GetScriptElement(ScriptObject* obj, int index);
void SetScriptSlot(ScriptObject* obj, int index, ScriptValue value);
void SetScriptElement(ScriptObject* obj, int index, ScriptValue value);
void* ScriptValueText(ScriptValue* v);
const char* ScriptValueString(const ScriptValue* v, void* context);

void* ScriptCall11A8EC(ScriptManager* mgr);
void* ScriptCall11EEB0(void* p);
void ScriptCall11E7A0(void* p, ScriptManager* mgr);
void ScriptCall11E770(ScriptObject* obj);

static inline int ScriptCount(ScriptObject* obj) {
    return GetScriptSlot(obj, 0).ToInt();
}

static inline void SetSlotRaw(ScriptObject* obj, int index, int raw) {
    SetScriptSlot(obj, index, ScriptValue::Make(raw));
}

static inline ScriptValue SlotAt(ScriptObject* obj, int index) {
    return GetScriptSlot(obj, index);
}

static inline void PutSlot(ScriptObject* obj, int index, ScriptValue v) {
    SetScriptSlot(obj, index, v);
}

void* ScriptArrayNew() {
    ScriptManager* mgr = Mgr();
    void* p = ScriptCall11EEB0(ScriptCall11A8EC(mgr));
    ScriptCall11E7A0(p, mgr);
    return p;
}

void ScriptArrayRelease(void* id) {
    if (id) {
        ScriptCall11E770(GetScriptObject(id));
    }
}

int ScriptArrayCount() {
    ScriptObject* obj = CurrentScriptArray();
    return ScriptCount(obj);
}

void ScriptArraySetCount(int n) {
    SetSlotRaw(CurrentScriptArray(), 0, (n << 2) | 1);
}

void ScriptArrayAppend(int n, ScriptValue* values) {
    ScriptObject* obj = CurrentScriptArray();
    int count = ScriptCount(obj);
    if (count + n >= 40) {
        while (true) {
        }
    }
    for (int i = 0; i < n; i++, count++) {
        SetScriptElement(obj, count, values[i]);
    }
}

// Keeps the elements for which the named method or member of argv[0]
// returns true (or false, with a '!' before the name). The element is
// passed as the first argument, then argv[2..].
#pragma push
#pragma opt_propagation off
void ScriptArrayFilter(int argc, ScriptValue* argv) {
    int i;
    if (argc < 2) {
        while (true) {
        }
    }
    ScriptObject* obj = CurrentScriptArray();
    ScriptInstance* self = (ScriptInstance*)ScriptValueText(&argv[0]);
    ScriptClass* cls = self->mClass;
    const char* name = ScriptValueString(&argv[1], gScriptManager->mStrings);
    u8 keep = 1;
    if (*name == '!') {
        keep = 0;
        name++;
    }
    u8 isMethod = 0;
    if (cls->HasMethod(name)) {
        isMethod = 1;
    }
    argc--;
    ScriptValue args[0x40];
    for (i = 1; i < argc; i++) {
        args[i] = argv[i + 1];
    }
    ScriptMemberRef ref;
    ScriptManager* mgr = gScriptManager;
    if (!isMethod) {
        if (!cls->FindVariableByName(name, &ref)) {
            while (true) {
            }
        }
    }
    int nKept = 0;
    ScriptValue kept[40];
    int count = ScriptCount(obj);
    for (i = 0; i < count; i++) {
        args[0] = GetScriptElement(obj, i);
        ScriptValue result;
        if (isMethod) {
            result = mgr->mThreads->CallMethod(cls, name, argc, args);
        } else {
            result = mgr->mThreads->CallMember(self, name, &ref, argc, args);
        }
        if (keep == (u8)(result.ToInt() != 0)) {
            kept[nKept++] = args[0];
        }
    }
    SetSlotRaw(obj, 0, (nKept << 2) | 1);
    for (i = 0; i < nKept; i++) {
        SetScriptElement(obj, i, kept[i]);
    }
}
#pragma pop

static inline void DropNils(ScriptObject* obj, int count) {
    int out;
    out = 0;
    for (int i = 0; i < count; i++) {
        ScriptValue v = GetScriptSlot(obj, i + 1);
        if (!v.IsNil()) {
            SetScriptSlot(obj, ++out, v);
        }
    }
    SetSlotRaw(obj, 0, (out << 2) | 1);
}

void ScriptArrayDropNils() {
    ScriptObject* obj = CurrentScriptArray();
    int count = ScriptCount(obj);
    int out = 0;
    for (int i = 0; i < count; i++) {
        ScriptValue v = GetScriptSlot(obj, i + 1);
        if (!v.IsNil()) {
            PutSlot(obj, ++out, v);
        }
    }
    SetSlotRaw(obj, 0, (out << 2) | 1);
}

void ScriptArrayRemove(int n, ScriptValue* values) {
    ScriptObject* obj = CurrentScriptArray();
    int count = ScriptCount(obj);
    for (int j = 0; j < n; j++) {
        for (int i = 0; i < count; i++) {
            if (GetScriptSlot(obj, i + 1) == values[j]) {
                PutSlot(obj, i + 1, gScriptNil);
            }
        }
    }
    int out = 0;
    for (int i = 0; i < count; i++) {
        ScriptValue v = GetScriptSlot(obj, i + 1);
        if (!v.IsNil()) {
            PutSlot(obj, ++out, v);
        }
    }
    SetSlotRaw(obj, 0, (out << 2) | 1);
}
