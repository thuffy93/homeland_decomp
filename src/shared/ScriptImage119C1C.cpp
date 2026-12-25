// The compiled script image, "CNDY" (alone unk_119C1C, server unk_0ADE74):
// a name table (sorted by a one-byte hash), a string table and up to 192
// script classes, loaded into a static buffer. IDs of 1000000 and up refer
// to a second image. Names are placeholders.
// NONMATCHING: Load (99.2%). The class-size bound check branches twice (ble; ble)
// in the original, from one compare. Writing the same test twice, one inside the
// other, makes Load exact (mvit/homeland does that), but it is dead code and is
// not used here. A check made in an inline of its own would explain it, but none
// found does: bool, u8 and int results, value, reference and u32 parameters, four
// bodies, assert-style inlines, if/else and the loop forms give 99.19 or lower.
// The same test joined to itself by && gives 99.87. The shape (ble; ble; b .) is
// also in main.dol's fn_8002C5FC (stream_cache.cpp), and nowhere else.
#include "types.h"
#include "game/main/mpsStream.h"

extern "C" {
int memcmp(const void* a, const void* b, unsigned long n);
void* memcpy(void* dst, const void* src, unsigned long n);
int strcmp(const char* a, const char* b);
void fn_8001878C(mpsStream* stream, void* out, u32 size); // raw bytes (main.dol)
void fn_800187B8(mpsStream* stream, u8* out, u32 count);  // bytes (main.dol)
}

class MemReader : public mpsStream {
public:
    MemReader(void* buf, int size) { Init(buf, size); }
    void Init(void* buf, int size);
    virtual ~MemReader();
};

class ScriptClass {
public:
    ScriptClass() {}
    void Load(void* context, void* data);

    /* 0x00 */ void* mContext;
    /* 0x04 */ const char* mName;
    /* 0x08 */ u8 unk8[0x2C - 8];
};

class ScriptImage {
public:
    enum {
        CLASS_MAX = 0xC0,
        SECOND_IMAGE = 1000000,
    };

    ScriptImage() { mBuffer = 0; }
    void SetBuffer(u8* buffer, int size);
    void Load(u8* data);
    ScriptClass* Find(const char* name);
    ScriptClass* At(int index);
    const char* Name(u32 id);
    int NameId(const char* name) const;
    const char* String(u32 id);

    /* 0x00 */ u8 mClassCount;
    /* 0x04 */ u32 mNameCount;
    /* 0x08 */ u32 mNameBytes;
    /* 0x0C */ char* mNames;
    /* 0x10 */ u8* mNameHashes;
    /* 0x14 */ u32* mNameOffsets;
    /* 0x18 */ u32 mStringCount;
    /* 0x1C */ char* mStrings;
    /* 0x20 */ u32 mStringBytes;
    /* 0x24 */ u8* mBuffer;
    /* 0x28 */ int mBufferSize;
    /* 0x2C */ ScriptClass mClasses[CLASS_MAX];
};

static u8 sScriptBuffer[0x4D800];
ScriptImage gScriptClasses;

void ScriptImage::SetBuffer(u8* buffer, int size) {
    mBuffer = buffer;
    mBufferSize = size;
}

void ScriptImage::Load(u8* data) {
    int total;
    if (memcmp(data, "CNDY", 4) != 0) {
        while (true) {
        }
    }
    MemReader reader(data + 4, -1);
    reader.ReadU32(&mNameCount);
    reader.ReadU32(&mNameBytes);
    if (mNameBytes > mBufferSize) {
        while (true) {
        }
    }
    mNames = (char*)mBuffer;
    fn_8001878C(&reader, mNames, mNameBytes);
    int used = mNameBytes;
    u32 hashBytes = (mNameCount + 3) & ~3;
    mNameHashes = mBuffer + used;
    fn_800187B8(&reader, mNameHashes, hashBytes);
    used += hashBytes;
    mNameOffsets = (u32*)(mBuffer + used);
    reader.ReadU32s(mNameOffsets, mNameCount);
    used += mNameCount * 4;
    reader.ReadU32(&mStringCount);
    reader.ReadU32(&mStringBytes);
    if (used + mStringBytes > mBufferSize) {
        while (true) {
        }
    }
    mStrings = (char*)(mBuffer + used);
    fn_8001878C(&reader, mStrings, mStringBytes);
    used += mStringBytes;
    u32 v;
    reader.ReadU32(&v);
    mClassCount = v;
    if (mClassCount > CLASS_MAX) {
        while (true) {
        }
    }
    int sizes[CLASS_MAX];
    total = 0;
    for (int i = 0; i < mClassCount; i++) {
        reader.ReadU32(&v);
        total += sizes[i] = (u16)v;
    }
    if (mBufferSize < used + total) {
        while (true) {
        }
    }
    memcpy(mBuffer + used, reader.mCur, total);
    data = mBuffer + used;
    for (int i = 0; i < mClassCount; i++) {
        mClasses[i].Load(this, data);
        data += sizes[i];
    }
}

void LoadScriptImage(u8* data) {
    gScriptClasses.SetBuffer(sScriptBuffer, sizeof(sScriptBuffer));
    gScriptClasses.Load(data);
}

static inline ScriptClass* FindIn(ScriptClass* cls, void* image, const char* name) {
    if (cls != 0) {
        return cls;
    }
    return ((ScriptImage*)image)->Find(name);
}

ScriptClass* FindScriptClass(void* image, const char* name) {
    ScriptClass* cls = gScriptClasses.Find(name);
    if (image != &gScriptClasses) {
        cls = FindIn(cls, image, name);
    }
    return cls;
}

ScriptClass* ScriptImage::Find(const char* name) {
    for (int i = 0; i < mClassCount; i++) {
        if (strcmp(name, mClasses[i].mName) == 0) {
            return &mClasses[i];
        }
    }
    return 0;
}

static inline ScriptClass* AtIn(ScriptClass* cls, void* image, int index) {
    if (cls != 0) {
        return cls;
    }
    return ((ScriptImage*)image)->At(index - gScriptClasses.mClassCount);
}

ScriptClass* ScriptClassAt(void* image, int index) {
    ScriptClass* cls = gScriptClasses.At(index);
    if (image != &gScriptClasses) {
        cls = AtIn(cls, image, index);
    }
    return cls;
}

ScriptClass* ScriptImage::At(int index) {
    if (index < mClassCount) {
        return &mClasses[index];
    }
    return 0;
}

const char* ScriptName(void* image, u32 id) {
    if ((int)id < ScriptImage::SECOND_IMAGE) {
        return gScriptClasses.Name(id);
    }
    return ((ScriptImage*)image)->Name(id - ScriptImage::SECOND_IMAGE);
}

const char* ScriptImage::Name(u32 id) {
    return mNames + id;
}

int ScriptNameId(void* image, const char* name) {
    int id = gScriptClasses.NameId(name);
    if (id != -1) {
        return id;
    }
    id = ((ScriptImage*)image)->NameId(name);
    return id == -1 ? -1 : id + ScriptImage::SECOND_IMAGE;
}

int ScriptImage::NameId(const char* name) const {
    u32 count;
    u32 offset2;
    char* names2;
    u32* offsets;
    u32* offsets2;
    char* names;
    u32 k;
    int j;
    u32 offset;
    const u8* hashes;
    const u8* hashes2;
    const u8* p = (const u8*)name;
    u32 h = 0;
    while (*p != 0) {
        u32 m = h * 0x53;
        h = m + *p++;
        h ^= h >> 8;
        h &= 0xFF;
    }
    u8 hash = h;
    int lo = 0;
    int hi = mNameCount;
    int mid;
    while (lo < hi) {
        mid = (lo + hi) / 2;
        if (hash == mNameHashes[mid]) {
            break;
        }
        if (mNameHashes[mid] < hash) {
            lo = mid + 1;
        } else {
            hi = mid;
        }
    }
    if (lo >= hi) {
        return -1;
    }
    hashes = mNameHashes;
    offsets = mNameOffsets;
    names = mNames;
    j = mid;
    do {
        offset = offsets[j];
        if (strcmp(names + offset, name) == 0) {
            return offset;
        }
    } while (j-- > 0 && hash == hashes[j]);
    hashes2 = mNameHashes;
    offsets2 = mNameOffsets;
    names2 = mNames;
    count = mNameCount;
    k = mid + 1;
    while (hash == hashes2[k]) {
        offset2 = offsets2[k];
        if (strcmp(names2 + offset2, name) == 0) {
            return offset2;
        }
        if (++k >= count) {
            break;
        }
    }
    return -1;
}

const char* ScriptStringById(void* image, u32 id) {
    if ((int)id < ScriptImage::SECOND_IMAGE) {
        return gScriptClasses.String(id);
    }
    return ((ScriptImage*)image)->String(id - ScriptImage::SECOND_IMAGE);
}

const char* ScriptImage::String(u32 id) {
    return mStrings + id;
}
