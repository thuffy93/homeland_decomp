#ifndef GAME_SCRIPTVM_H
#define GAME_SCRIPTVM_H
// The script engine's class, image and thread-pool types, for code that
// embeds them (SZone's script image and thread array). The definitions are
// in src/shared/script/ScriptClass11E11C.cpp (alone ScriptClass11E11C),
// ScriptImage119C1C.cpp (alone ScriptImage119C1C) and ScriptThreads11DA24.cpp
// (alone ScriptThreads11DA24); those sources still carry their own copies of these
// declarations. ScriptValue, ScriptObj and ScriptInstance are only declared
// here. Names are placeholders.
#include "types.h"
#include "game/main/CellArray.h"
#include "game/ObjArray.h"

struct ScriptValue;
class ScriptObj;
struct ScriptInstance;
class AmeThread;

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

// The compiled script image a zone loads (only the parts SZone uses).
class ScriptImage {
public:
    enum { CLASS_MAX = 0xC0 };
    ScriptImage() { mBuffer = 0; }
    void SetBuffer(u8* buffer, int size);
    void Load(u8* data);

    /* 0x00 */ u8 unk0[0x24];
    /* 0x24 */ u8* mBuffer;
    /* 0x28 */ int mBufferSize;
    /* 0x2C */ ScriptClass mClasses[CLASS_MAX];
};

// The script thread pool: a TObjArray<AmeThread> (its first member, which
// SZone's ctor constructs inline) of 42 threads (ScriptObj, 0x378 bytes
// each), 0x922C bytes. Not derived: AmeThreadArray has no vtable of its own.
class AmeThreadArray {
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

    /* 0x0000 */ TObjArray<AmeThread> mPool;
    /* 0x001C */ u8 mCellMemory[0x9224 - 0x1C];
    /* 0x9224 */ int mInstances;
    /* 0x9228 */ int mZone;
};

#endif
