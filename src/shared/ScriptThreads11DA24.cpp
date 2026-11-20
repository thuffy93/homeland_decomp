// The script thread pool, "AmeThreadArray" (alone unk_11DA24, server
// unk_0B1BA4): a CellArray of 42 threads of 0x378 bytes. Starting a method
// or a member of a script object creates a thread, and the pool runs all
// threads until none is pending. The thread class itself is in another
// unit; names are placeholders.
// NONMATCHING: StopAll (99.8%): code matches but the original frame is
// 0x20, not 0x10, as if the iterator were 16 bytes. Unused locals, an
// inline helper and a while loop don't reproduce it.
#include "types.h"
#include "game/main/CellArray.h"

extern "C" {
void* fn_8001983C(CellArray* array, u16 id); // the cell for an ID (main.dol)
u16 fn_800197F8(CellArray* array, void* p);  // the ID of a cell (main.dol)
}

struct ScriptValue {
    ScriptValue() {}

    int mRaw;
};
extern ScriptValue gScriptEmpty;

struct ScriptMemberRef {
    const char* mName;
    u8* mCode;
    int mArgCount;
};

class ScriptClass {
public:
    bool FindMethodByName(const char* name, ScriptMemberRef* out);
    bool FindVariableByName(const char* name, ScriptMemberRef* out);
};

// A script object instance (its class at 0x8).
struct ScriptInstance {
    u8 unk0[8];
    ScriptClass* mClass;
};

class AmeThreadArray;

// A script thread (alone 0x11A5D0 on).
class ScriptObj {
public:
    static void* operator new(unsigned long size, AmeThreadArray* array);
    ScriptObj(AmeThreadArray* array, const char* name, ScriptClass* cls, u8* code, ScriptValue* args, int argc);
    ScriptObj(AmeThreadArray* array, const char* name, ScriptInstance* self, u8* code, ScriptValue* args, int argc);
    void Run();

    /* 0x000 */ u8 unk0[0x248];
    /* 0x248 */ u8 mPending;
    /* 0x249 */ u8 unk249[0x378 - 0x249];
};

void ScriptObjStop(ScriptObj* obj);
ScriptValue ScriptObjValue(ScriptObj* obj, int a); // alone 0x11AA8C

class AmeThreadArray : public CellArray {
public:
    enum { THREAD_MAX = 42 };

    void Setup(int a, int b);
    void Reset();
    void* Alloc(u32 size);
    void Remove(void* p);
    ScriptObj* StartMethod(ScriptClass* cls, const char* name, ScriptValue* args);
    ScriptObj* StartMethod(ScriptClass* cls, const char* name, int argc, ScriptValue* args);
    ScriptValue CallMethod(ScriptClass* cls, const char* name, ScriptValue* args);
    ScriptValue CallMethod(ScriptClass* cls, const char* name, int argc, ScriptValue* args);
    ScriptObj* StartMember(ScriptInstance* self, const char* name, ScriptMemberRef* ref, int argc, ScriptValue* args);
    ScriptValue CallMember(ScriptInstance* self, const char* name, int argc, ScriptValue* args);
    ScriptValue CallMember(ScriptInstance* self, const char* name, ScriptMemberRef* ref, int argc, ScriptValue* args);
    int IdOf(void* p);
    void RunAll();
    void StopAll();

    /* 0x0018 */ u8 unk18[4];
    /* 0x001C */ u8 mCellMemory[0x9224 - 0x1C];
    /* 0x9224 */ int mB;
    /* 0x9228 */ int mA;
};

// The existing names (ScriptObjects1408A8.cpp): the object is passed as
// const char* and the name as char*.
ScriptObj* ScriptCreate(void* array, const char* self, char* name, int argc, ScriptValue* args);
ScriptObj* ScriptFind(void* array, int id);

void AmeThreadArray::Setup(int a, int b) {
    mB = b;
    mA = a;
    Init(mCellMemory, sizeof(ScriptObj), THREAD_MAX, (int)"AmeThreadArray");
}

void AmeThreadArray::Reset() {
    Release();
}

void* AmeThreadArray::Alloc(u32 size) {
    void* p = CellArray::Alloc(size);
    if (p == 0) {
        while (true) {
        }
    }
    return p;
}

void AmeThreadArray::Remove(void* p) {
    Free(IndexOf(p));
}

ScriptObj* AmeThreadArray::StartMethod(ScriptClass* cls, const char* name, ScriptValue* args) {
    ScriptMemberRef ref;
    if (!cls->FindMethodByName(name, &ref)) {
        while (true) {
        }
    }
    return new (this) ScriptObj(this, name, cls, ref.mCode, args, ref.mArgCount);
}

ScriptObj* AmeThreadArray::StartMethod(ScriptClass* cls, const char* name, int argc, ScriptValue* args) {
    ScriptMemberRef ref;
    if (!cls->FindMethodByName(name, &ref)) {
        while (true) {
        }
    }
    if (ref.mArgCount >= 0 && ref.mArgCount != argc) {
        while (true) {
        }
    }
    return new (this) ScriptObj(this, name, cls, ref.mCode, args, argc);
}

ScriptValue AmeThreadArray::CallMethod(ScriptClass* cls, const char* name, ScriptValue* args) {
    ScriptObj* obj = StartMethod(cls, name, args);
    if (obj == 0) {
        return gScriptEmpty;
    }
    return ScriptObjValue(obj, 0);
}

ScriptValue AmeThreadArray::CallMethod(ScriptClass* cls, const char* name, int argc, ScriptValue* args) {
    ScriptObj* obj = StartMethod(cls, name, argc, args);
    if (obj == 0) {
        return gScriptEmpty;
    }
    return ScriptObjValue(obj, 0);
}

ScriptObj* ScriptCreate(void* array, const char* self, char* name, int argc, ScriptValue* args) {
    ScriptMemberRef ref;
    if (!((ScriptInstance*)self)->mClass->FindVariableByName(name, &ref)) {
        while (true) {
        }
    }
    if (ref.mArgCount >= 0 && ref.mArgCount != argc) {
        while (true) {
        }
    }
    return new ((AmeThreadArray*)array) ScriptObj((AmeThreadArray*)array, name, (ScriptInstance*)self, ref.mCode, args, argc);
}

ScriptObj* AmeThreadArray::StartMember(ScriptInstance* self, const char* name, ScriptMemberRef* ref, int argc, ScriptValue* args) {
    return new (this) ScriptObj(this, name, self, ref->mCode, args, argc);
}

ScriptValue AmeThreadArray::CallMember(ScriptInstance* self, const char* name, int argc, ScriptValue* args) {
    return ScriptObjValue(ScriptCreate(this, (const char*)self, (char*)name, argc, args), 0);
}

ScriptValue AmeThreadArray::CallMember(ScriptInstance* self, const char* name, ScriptMemberRef* ref, int argc, ScriptValue* args) {
    return ScriptObjValue(StartMember(self, name, ref, argc, args), 0);
}

ScriptObj* ScriptFind(void* array, int id) {
    if ((u32)id == 0xFFFF) {
        return 0;
    }
    return (ScriptObj*)fn_8001983C((CellArray*)array, id);
}

int AmeThreadArray::IdOf(void* p) {
    u16 id = fn_800197F8(this, p);
    if (id == 0xFFFF) {
        return 0xFFFF;
    }
    return id;
}

void AmeThreadArray::RunAll() {
    Iterator it(this);
    for (; !it.IsEnd(); it.Next()) {
        ((ScriptObj*)it.Get())->Run();
    }
    bool again;
    do {
        again = false;
        for (it.First(); !it.IsEnd(); it.Next()) {
            ScriptObj* obj = (ScriptObj*)it.Get();
            if (obj->mPending) {
                again = true;
                obj->Run();
            }
        }
    } while (again);
}

void AmeThreadArray::StopAll() {
    Iterator it(this);
    for (; !it.IsEnd(); it.Next()) {
        ScriptObjStop((ScriptObj*)it.Get());
    }
}
