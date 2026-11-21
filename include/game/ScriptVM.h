#ifndef GAME_SCRIPTVM_H
#define GAME_SCRIPTVM_H
// The script engine's class and thread-pool types, for code that embeds
// them (SZone's script image and thread array). The definitions are in
// src/shared/ScriptClass11E11C.cpp (alone unk_11E11C) and
// ScriptThreads11DA24.cpp (alone unk_11DA24); those sources still carry
// their own copies of these declarations. ScriptValue, ScriptObj and
// ScriptInstance are only declared here. Names are placeholders.
#include "types.h"
#include "game/main/CellArray.h"

struct ScriptValue;
class ScriptObj;
struct ScriptInstance;

// One method or member entry: the name's ID, a value and a code offset.
struct ScriptMember {
    u32 mId;
    u32 mValue;
    u32 mOffset;
};

// A member found by a lookup.
struct ScriptMemberRef {
    const char* mName;
    u8* mCode;
    u32 mValue;
};

// A script class loaded from the compiled script image (0x2C bytes).
class ScriptClass {
public:
    ScriptClass() {}
    void Load(void* context, void* data);

    bool FindMethodByName(const char* name, ScriptMemberRef* out);
    bool FindMethod(u32 id, ScriptMemberRef* out);
    bool HasMethod(const char* name);
    bool FindVariableByName(const char* name, ScriptMemberRef* out);
    bool FindVariable(u32 id, ScriptMemberRef* out);
    bool FindLocalVariable(u32 id, ScriptMemberRef* out);
    bool GetVariable(int index, ScriptMemberRef* out);

    /* 0x00 */ void* mContext;
    /* 0x04 */ const char* mName;
    /* 0x08 */ ScriptClass* mParent;
    /* 0x0C */ u16 mFlags;
    /* 0x0E */ u16 mFieldCount;
    /* 0x10 */ u32* mFields;
    /* 0x14 */ u16 mMethodCount;
    /* 0x18 */ ScriptMember* mMethods;
    /* 0x1C */ u16 mInheritedVariables;
    /* 0x1E */ u16 mVariableCount;
    /* 0x20 */ ScriptMember* mVariables;
    /* 0x24 */ u32 mCodeSize;
    /* 0x28 */ u8* mCode;
};

// The script thread pool: a CellArray of 42 threads (ScriptObj, 0x378
// bytes each), 0x922C bytes.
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

#endif
