// A script class loaded from the compiled script image (alone ScriptClass11E11C,
// server ScriptClass11E11C): its name, parent class and tables of fields, methods
// and member variables, and lookups that fall back to the parent class.
// Names are placeholders.
#include "types.h"
#include "game/main/mpsStream.h"

class MemReader : public mpsStream {
public:
    MemReader(void* buf, int size) { Init(buf, size); }
    void Init(void* buf, int size);
    virtual ~MemReader();
};

const char* ScriptName(void* context, u32 id);       // alone 0x11A044
int ScriptNameId(void* context, const char* name);   // alone 0x11A098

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

class ScriptClass {
public:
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

ScriptClass* FindScriptClass(void* context, const char* name);

void ScriptClass::Load(void* context, void* data) {
    mContext = context;
    MemReader reader(data, -1);
    u32 v;
    reader.ReadU32(&v);
    mName = ScriptName(context, v);
    reader.ReadU32(&v);
    if (v != 0xFFFFFFFF) {
        mParent = FindScriptClass(context, ScriptName(context, v));
        if (mParent == 0) {
            while (true) {
            }
        }
    } else {
        mParent = 0;
    }
    reader.ReadU32(&v);
    mFlags = v;
    reader.ReadU32(&v);
    mFieldCount = v;
    mFields = (u32*)reader.mCur;
    reader.mCur += mFieldCount * 4;
    reader.ReadU32(&v);
    mMethodCount = v;
    mMethods = (ScriptMember*)reader.mCur;
    reader.mCur += mMethodCount * 12;
    reader.ReadU32(&v);
    mInheritedVariables = v;
    reader.ReadU32(&v);
    mVariableCount = v;
    mVariables = (ScriptMember*)reader.mCur;
    reader.mCur += mVariableCount * 12;
    reader.ReadU32(&mCodeSize);
    mCode = reader.mCur;
}

bool ScriptClass::FindMethodByName(const char* name, ScriptMemberRef* out) {
    int id = ScriptNameId(mContext, name);
    if (id < 0) {
        return false;
    }
    return FindMethod(id, out);
}

bool ScriptClass::FindMethod(u32 id, ScriptMemberRef* out) {
    for (ScriptMember* m = mMethods; m < mMethods + mMethodCount; m++) {
        if (id == m->mId) {
            out->mName = ScriptName(mContext, id);
            out->mCode = mCode + m->mOffset;
            out->mValue = m->mValue;
            return true;
        }
    }
    if (mParent) {
        return mParent->FindMethod(id, out);
    }
    return false;
}

bool ScriptClass::HasMethod(const char* name) {
    ScriptMemberRef ref;
    return FindMethodByName(name, &ref);
}

bool ScriptClass::FindVariableByName(const char* name, ScriptMemberRef* out) {
    int id = ScriptNameId(mContext, name);
    if (id < 0) {
        return false;
    }
    return FindVariable(id, out);
}

bool ScriptClass::FindVariable(u32 id, ScriptMemberRef* out) {
    if (FindLocalVariable(id, out)) {
        return true;
    }
    if (mParent) {
        return mParent->FindVariable(id, out);
    }
    return false;
}

bool ScriptClass::FindLocalVariable(u32 id, ScriptMemberRef* out) {
    for (ScriptMember* m = mVariables; m < mVariables + mVariableCount; m++) {
        if (id == m->mId) {
            out->mName = ScriptName(mContext, id);
            out->mCode = mCode + m->mOffset;
            out->mValue = m->mValue;
            return true;
        }
    }
    return false;
}

bool ScriptClass::GetVariable(int index, ScriptMemberRef* out) {
    if (index >= mInheritedVariables + mVariableCount) {
        while (true) {
        }
    }
    if (index >= mInheritedVariables) {
        ScriptMember* m = &mVariables[index - mInheritedVariables];
        out->mName = ScriptName(mContext, m->mId);
        out->mCode = mCode + m->mOffset;
        out->mValue = m->mValue;
        return true;
    }
    if (mParent) {
        return mParent->GetVariable(index, out);
    }
    return false;
}
