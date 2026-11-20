// A creature's model (alone and client): the skeleton with its animations,
// scale and pose, the creature-level effects drawn with it, and the
// per-frame updates. Names are placeholders.
// NONMATCHING: all 71 functions written (.text 99%), 50 match exactly.
// Close (97-99.9%): UpdateBind, V14, Scale, __sinit (data offsets),
// ModelCache and RefBlockPool constructors, IsState4C, ResetAll,
// UpdateIdle, StoreArenaA/B, SyncModel, JointPosition, GetJoint,
// StartAnim, V18. Further (~90%): PoseOffset, HeadPosition, ScaledSize,
// and BlockPool's Free and Alloc. The .data and .rodata layouts are still
// unsettled.
#include "game/CCreature.h"
#include "game/BitArray.h"
#include "game/Effect.h"
#include "game/main/TFHFCurve.h"
#include "game/main/TFHSubstNode.h"
#include "game/main/SerLoader.h"
#include "game/Camera.h"

f32 GetMassRatio(int a, int b);

// A creature kind's animations: the default one and sixteen by slot.
struct CreatureAnims {
    int mDefault;
    int mIds[16];
};
extern const CreatureAnims gCreatureAnims[];

// Extra animations of some creature kinds, by animation number.
struct AnimOverride {
    int mAnim;
    int mId;
    int unk8;
};
struct AnimOverrides {
    int mKind;
    const AnimOverride* mItems;
    u32 mCount;
};
extern AnimOverrides gAnimOverrides[];

extern "C" void* fn_800182A8(int heap, u32 size); // allocates from a heap (main.dol)
extern "C" void fn_80018378(void* p);             // frees from a heap (main.dol)

// 80 blocks of 0x7000 bytes and which are in use.
class BlockPool {
public:
    int IndexOf(void* p);
    void Free(void* p);
    void* Alloc();
    void* Block(u32 i);

    /* 0x000000 */ u8 mBlocks[80][0x7000];
    /* 0x230000 */ BitArray<80> mUsed;
    /* 0x23000A */ u8 unk23000A[0x16];
};

// The blocks with reference counts.
class RefBlockPool : public BlockPool {
public:
    RefBlockPool();
    int IndexOf(void* p);
    void* Alloc();
    u32 RefCount(u32 i);
    void* AddRef(u32 i);
    u8 Release(u32 i);
    void* Block(u32 i);

    /* 0x230020 */ u32 mRefs[80];
};

// Blocks loaded by key, shared while referenced.
class ModelCache : public RefBlockPool {
public:
    ModelCache();
    static void* operator new(unsigned long size, int heap) { return fn_800182A8(heap, size); }
    static void operator delete(void* p) { fn_80018378(p); }
    void Free(void* p);
    void ReleaseIndex(u32 i);
    bool IsLocked(u32 key);
    void* Load(u32 key, int arg);

    /* 0x230160 */ u32 mKeys[80]; // 0xFFFFFFFF: free
    /* 0x2302A0 */ BitArray<80> mLocked;
};

static inline TFHSubstNodeTransform* Root(ModelSkeleton* model) {
    return model->mBones ? (TFHSubstNodeTransform*)model->mBones[0] : 0;
}

AppearanceCCreature::AppearanceCCreature(CCreature* owner) {
    mBC24 = 0;
    mAnim = 0;
    mEffectModel = 0;
    mEffectAnim = 0;
    mBC34 = 0;
    mBC38 = 0;
    mBC3C = 0;
    mOwner = owner;
    mKind = 0;
    m50 = -1;
    mBC54 = 0;
    mBC56 = 0;
    mBC5A = 0;
    mBC5C = 0;
    mBC5E = 0;
    mBC60 = -1;
    mBC61 = -1;
    mBC62 = -1;
    mBC6E = 1;
    mBC6F = 1;
    mBC78 = 0;
    mShadowOn = 1;
    mBC7E = 0;
    mMarker = 0;
    mBC90 = 0;
}

const AnimOverride* FindAnimOverride(int model, int anim);

// The ID of a model's animation (-1 for the default one).
int AnimationId(int model, int anim) {
    int id = -1;
    if (anim < 16) {
        int kind = gCreatureKindTable[model];
        if (anim == -1) {
            id = gCreatureAnims[kind].mDefault;
        } else {
            id = gCreatureAnims[kind].mIds[anim];
        }
    } else {
        const AnimOverride* item = FindAnimOverride(model, anim);
        if (item) {
            id = item->mId;
        }
    }
    return id;
}

const AnimOverride* FindAnimOverride(int model, int anim) {
    int kind = gCreatureKindTable[model];
    for (const AnimOverrides* table = gAnimOverrides; table->mItems; table++) {
        if (kind == table->mKind) {
            const AnimOverride* item = table->mItems;
            for (u32 i = 0; i < table->mCount; i++, item++) {
                if (anim == item->mAnim) {
                    return item;
                }
            }
            break;
        }
    }
    return 0;
}

void AppearanceCCreature::Sync() {
    SyncModel();
}

void AppearanceCCreature::SetPosition(const Vec3* pos) {
    Appearance::SetPosition(pos);
}

void AppearanceCCreature::SetAngle(f32 angle) {
    if (mMode != 2) {
        Appearance::SetAngle(angle);
    }
}

Vec3 AppearanceCCreature::Position() {
    TFHSubstNodeTransform* root = Root(mSkeleton);
    Vec3 pos;
    pos.x = root->mPos.x;
    pos.y = root->mPos.y;
    pos.z = root->mPos.z;
    return pos;
}

f32 AppearanceCCreature::Scale() {
    if (mKind != 0) {
        if (mOwner->GetStatus()->mState == 0x11 && (mOwner->mType & 0x10)) {
            return GetMassRatio(mOwner->unk2, mKind);
        }
        return gModelInfo[mKind].mScale;
    }
    return 1.0f;
}

void AppearanceCCreature::SetScale(f32 scale) {
    f32 s = scale * Scale();
    TFHSubstNodeTransform* root = Root(mSkeleton);
    root->mScale.x = s;
    root->mScale.y = s;
    root->mScale.z = s;
}

void AppearanceCCreature::ClearFlag69() {
    mBC69 = 0;
    mOwner->SetFlagPair(0, 0);
}

void AppearanceCCreature::Shake(f32 time) {
    if (mMode != 2 && mAnim) {
        TFHSubstNodeAnimation* node = mAnim->mNode;
        node->mTime = time;
        node->WrapTime();
    }
}

void AppearanceCCreature::ShakeToEnd() {
    if (mMode != 2 && mAnim) {
        TFHSubstNodeAnimation* node = mAnim->mNode;
        node->mTime = node->mNode->mEndTime;
        node->WrapTime();
    }
}

void AppearanceCCreature::SetPose(int pose) {
    if (mMode != 2 && mAnim) {
        *(s8*)&mAnim->mNode->mLoop = pose;
    }
}

void AppearanceCCreature::SetGlow(f32 speed) {
    if (mMode != 2 && mAnim) {
        mAnim->mNode->mSpeed = speed;
    }
}

// --- A batch from the second half (the bigger functions come later). ---

extern "C" {
int fn_3_85440(int kind); // the kind's creature class (Creature_2.cpp)
class TFHModelSubstance* fn_80036FB8(u32 id, void* buffer, int size, int align); // loads a model (main.dol)
int fn_80037130(class TFHModelSubstance* model);
void fn_800370C8(class TFHModelSubstance* model); // frees a model
}

// A value with a set flag (unk_00C2A0.cpp).
struct FlagAndValue {
    u8 IsSet();
    u16 Get();
};

// Per creature kind (0xD0 bytes). Placeholder.
// A point relative to a joint: the joint (0: the root), and whether the
// offset is a point in the joint's space (mode 1) or added after rotating
// it by the root (mode 0).
struct JointVec {
    f32 x, y, z;
};
struct JointOffset {
    int mJoint;
    int mMode;
    JointVec mOffset;
};
struct CreatureKindInfo {
    /* 0x00 */ f32 mSize;
    /* 0x04 */ u32 unk4;
    /* 0x08 */ JointOffset mJoints[10]; // 4: the head
};
extern const CreatureKindInfo gCreatureKindInfo[];

bool AppearanceCCreature::HasCondition(int id) {
    CreatureConditions& conditions = mOwner->mConditions;
    return conditions.mIds[conditions.Find(id)] == id;
}

bool AppearanceCCreature::IsState4C(s8 state) {
    return mOwner->m4C == state;
}

u8 AppearanceCCreature::IsCharged() {
    if (mOwner->V88()) {
        if (mOwner->V88()->IsSet()) {
            return 1;
        }
        if (mOwner->V88()->Get() >= 100) {
            return 1;
        }
    }
    return 0;
}

void AppearanceCCreature::UpdateAll() {
    AppearanceCPlayer::UpdateAll();
    AppearanceCNpc::UpdateAll();
}

u8 AppearanceCCreature::IsCreatureKind() {
    switch (fn_3_85440(mKind)) {
    case 0x10:
    case 0x12:
    case 0x40:
    case 0x80:
        return 1;
    }
    return 0;
}

void AppearanceCCreature::SetEffect(u32 effect, s16 frames) {
    if (mMode == 2) {
        while (true) {
        }
    }
    if (effect < 0x15) {
        mBC61 = effect;
        mBC58 = frames;
        mBC56 = 0;
    }
}

void AppearanceCCreature::ClearEffect() {
    mBC61 = -1;
    mBC58 = 0;
    mBC56 = 0;
}

int AppearanceCCreature::GetWeaponKind() {
    return gCreatureKindTable[mKind];
}

const CreatureKindInfo* AppearanceCCreature::KindInfo() {
    return &gCreatureKindInfo[GetWeaponKind()];
}

f32 AppearanceCCreature::ScaledSize() {
    TFHSubstNodeTransform* root = Root(mSkeleton);
    return root->mScale.x * KindInfo()->mSize;
}

f32 AppearanceCCreature::MassRatio() {
    if (mKind != 0) {
        return gModelInfo[mKind].mMass / gModelInfo[15].mMass;
    }
    return 1.0f;
}

void AppearanceCCreature::SetShadow(u8 on) {
    if (on) {
        if (!mBC34) {
            mBC34 = fn_80036FB8(0xF6, 0, 0, 4);
            if (mBC34) {
                fn_80037130((TFHModelSubstance*)mBC34);
            }
        }
    } else if (mBC34) {
        fn_800370C8((TFHModelSubstance*)mBC34);
        mBC34 = 0;
    }
}

void AppearanceCCreature::UpdateField() {
    int field = mOwner->mConditions.mIds[0xC];
    if (field != 0x21 && mShadowOn) {
        if (mBC7E-- > 0) {
            return;
        }
        EffectPtr<EffectCCrField> effect;
        effect.Set(new (4) EffectCCrField(mOwner, field, 1, 0, 0));
        mBC7E = 120;
    } else {
        mBC7E = 120;
    }
}

void AppearanceCCreature::SetVisible(u8 on) {
    mSkeleton->mShown = on ? 1 : -1;
}

// --- A third batch. ---

// A model as main.dol loads it: its size at 0x10.
struct LoadedModel {
    u8 unk0[0x10];
    u32 mSize;
};

extern "C" {
void* fn_80036B6C(u32 key, int arg, void* buffer, int size, int align, int flag); // loads into a buffer (main.dol)
void* __nw__FUli(unsigned long size, int heap); // operator new(size, heap) (main.dol)
void* fn_800182A8(int heap, u32 size);          // allocates from a heap (main.dol)
void fn_80036DA8(u32 key);                      // (main.dol)
}
u8 fn_3_2114C(CCreature* creature); // (CCreature.cpp)

// A linear heap of N bytes (mBase is the next free byte) holding the keys
// of up to K models loaded into it.
template <u32 N, int K>
struct KeyHeap {
    KeyHeap() {
        mBase = this;
        mCount = 0;
    }
    ~KeyHeap() { Reset(); }
    static void* operator new(unsigned long size, int heap) { return __nw__FUli(size, heap); }
    void Reset() {
        for (u32 i = 0; i < mCount; i++) {
            fn_80036DA8(mKeys[i]);
        }
        mCount = 0;
        mBase = this;
    }
    // Loads a model once per key into the free space.
    void Load(u32 key, SerLoader* loader, u32 max) {
        for (u32 i = 0; i < mCount; i++) {
            if (mKeys[i] == key) {
                return;
            }
        }
        if (mCount >= max) {
            while (true) {
            }
        }
        LoadedModel* model =
            (LoadedModel*)fn_80036B6C(key, (int)loader, mBase, N - ((u8*)mBase - (u8*)this), 4, 1);
        if (!model) {
            while (true) {
            }
        }
        if (model == mBase) {
            mKeys[mCount] = key;
            mBase = (u8*)mBase + model->mSize;
            mCount++;
        }
    }

    u8 mData[N];
    void* mBase;
    u32 mCount;
    u32 mKeys[K];
};

// Where model data was copied to ARAM: up to 256 (and 192) entries, and
// the next free ARAM address.
struct ArenaEntry {
    u32 mKey;
    u32 mAddr;
    u32 mSize;
};
struct ArenaA {
    ArenaA() {
        mCount = 0;
        mNext = 0xA04000;
    }
    ArenaEntry mEntries[256];
    u32 mCount;
    u32 mNext;
};
struct ArenaB {
    ArenaB() {
        mCount = 0;
        mNext = 0xD14000;
    }
    ArenaEntry mEntries[192];
    u32 mCount;
    u32 mNext;
};
extern ArenaA gArenaA;
extern ArenaB gArenaB;
extern KeyHeap<0x1A4000, 22>* gModelHeapA;
extern KeyHeap<0x13B000, 14>* gModelHeapB;
extern ModelCache* gModelCache;
extern void* gModelScratch;

void ResetArenaA();
void ResetArenaB();

void AppearanceCCreature::InitHeaps() {
    gModelHeapA = new (2) KeyHeap<0x1A4000, 22>;
    gModelHeapB = new (2) KeyHeap<0x13B000, 14>;
    gModelCache = new (2) ModelCache;
    gModelScratch = fn_800182A8(2, 0x7000);
    if (!gModelScratch) {
        while (true) {
        }
    }
    AppearanceCPlayer::InitPool();
    AppearanceCNpc::InitPool();
}

void AppearanceCCreature::SetScale3(f32 x, f32 y, f32 z) {
    f32 scale = Scale();
    TFHSubstNodeTransform* root = Root(mSkeleton);
    root->mScale.x = scale * x;
    root->mScale.y = scale * y;
    root->mScale.z = scale * z;
}

void AppearanceCCreature::PlayAnim(int mode, int anim, u8 priority, u8 hold, int arg, int speed) {
    if (priority < mBC69) {
        return;
    }
    StartAnim(anim, speed, 0);
    mBC69 = priority;
    mBC68 = hold;
    mBC64 = arg;
    if (hold && mAnim) {
        *(s8*)&mAnim->mNode->mLoop = 0;
    }
    if (mode == 2) {
        if (fn_3_2114C(mOwner)) {
            mode = 0;
        } else {
            mode = 1;
        }
    }
    switch (mode) {
    case 0:
        mOwner->SetFlagPair(0, 0);
        break;
    case 1:
        mOwner->SetFlagPair(0, 1);
        break;
    }
}

void AppearanceCCreature::SyncModel() {
    u32 i;
    KeyHeap<0x13B000, 14>* heap = gModelHeapB;
    for (i = 0; i < heap->mCount; i++) {
        fn_80036DA8(heap->mKeys[i]);
    }
    heap->mCount = 0;
    heap->mBase = heap;
    ResetArenaB();
}

void ResetArenaA() {
    gArenaA.mCount = 0;
    gArenaA.mNext = 0xA04000;
}

void ResetArenaB() {
    gArenaB.mCount = 0;
    gArenaB.mNext = 0xD14000;
}

// The model's vertical offset for some kind and pose pairs.
struct PoseOffset {
    int mKind;
    int mPose;
    f32 mOffset;
};

f32 AppearanceCCreature::PoseOffset() {
    ::PoseOffset offsets[29] = {
        {1, 6, -2.5f}, {2, 6, -2.5f}, {3, 6, -2.5f}, {4, 6, -2.5f}, {5, 6, -2.5f}, {6, 6, -2.5f},
        {7, 6, -2.5f}, {8, 6, -2.5f}, {9, 6, -2.5f}, {10, 6, -2.5f}, {11, 6, -2.5f}, {12, 6, -2.5f},
        {13, 6, -2.5f}, {16, 109, -3.0f}, {16, 108, -3.0f}, {16, 6, -2.5f}, {16, 107, -3.0f},
        {22, 107, -3.0f}, {148, 109, -3.0f}, {148, 107, -3.0f}, {160, 6, -2.5f}, {151, 107, -3.0f},
        {78, 8, 3.5f}, {185, 107, -3.5f}, {111, 6, -4.0f}, {168, 6, -2.5f}, {205, 109, -2.5f},
        {139, 109, -6.5f}, {139, 116, -3.0f},
    };
    if (mMode != 2) {
        int pose = (u8)mPose48;
        for (u32 i = 0; i < 29; i++) {
            if (offsets[i].mKind == GetWeaponKind() && offsets[i].mPose == pose) {
                return offsets[i].mOffset;
            }
        }
    }
    return 0.0f;
}

// Where the head is: from the kind's head offset raised by the model's
// height, or the head joint when there are no attached models.
u8 AppearanceCCreature::HeadPosition(Vec3* out) {
    if (mMode != 2) {
        JointOffset offset = KindInfo()->mJoints[4];
        offset.mOffset.y += mHeight;
        JointPosition(out, &offset);
        return 1;
    }
    return GetJoint(out, 5);
}

// --- A fourth batch. ---

extern "C" {
void fn_80037360(void* anim);  // frees an animation (main.dol)
void fn_3_9EE00(void* object); // (unk_09ECDC)
void* memcpy(void* dst, const void* src, unsigned long n);
u32 fn_80023394(int a, int b); // reads a file (main.dol)
}
class AMemManager {
public:
    static u8 Store(void* src, u32 aramAddr, u32 size);
};

AppearanceCCreature::~AppearanceCCreature() {
    if (!gModelCache) {
        while (true) {
        }
    }
    if (mBC78) {
        fn_800370C8(mBC78);
        mBC78 = 0;
    }
    if (mSkeleton) {
        fn_800370C8((TFHModelSubstance*)mSkeleton);
        mSkeleton = 0;
    }
    if (mAnim) {
        fn_80037360(mAnim);
        mAnim = 0;
    }
    if (mBC24) {
        gModelCache->Free(mBC24);
        mBC24 = 0;
    }
    if (mEffectModel) {
        fn_800370C8(mEffectModel);
        mEffectModel = 0;
    }
    if (mEffectAnim) {
        fn_80037360(mEffectAnim);
        mEffectAnim = 0;
    }
    if (mBC34) {
        fn_800370C8((TFHModelSubstance*)mBC34);
        mBC34 = 0;
    }
    if (mMarker) {
        fn_3_9EE00(mMarker);
        mMarker = 0;
    }
    if (mBC38) {
        fn_800370C8((TFHModelSubstance*)mBC38);
        mBC38 = 0;
    }
    if (mBC3C) {
        fn_80037360(mBC3C);
        mBC3C = 0;
    }
}

void AppearanceCCreature::ResetAll() {
    u32 i;
    KeyHeap<0x1A4000, 22>* heapA = gModelHeapA;
    for (i = 0; i < heapA->mCount; i++) {
        fn_80036DA8(heapA->mKeys[i]);
    }
    heapA->mCount = 0;
    heapA->mBase = heapA;
    KeyHeap<0x13B000, 14>* heapB = gModelHeapB;
    for (i = 0; i < heapB->mCount; i++) {
        fn_80036DA8(heapB->mKeys[i]);
    }
    heapB->mCount = 0;
    heapB->mBase = heapB;
    ResetArenaA();
    ResetArenaB();
}

// Copies model data to ARAM once per key.
void StoreArenaA(u32 key, void* data, u32 size) {
    for (u32 i = 0; i < gArenaA.mCount; i++) {
        if (key == gArenaA.mEntries[i].mKey) {
            return;
        }
    }
    if (gArenaA.mCount >= 256) {
        while (true) {
        }
    }
    u32 aligned = (size + 31) & ~31;
    if (gArenaA.mNext - 0xA04000 + aligned > 0x310000) {
        return;
    }
    void* copy = 0;
    if ((u32)data & 0x1F) {
        copy = fn_800182A8(4, aligned);
        if (!copy) {
            while (true) {
            }
        }
        memcpy(copy, data, aligned);
        data = copy;
    }
    if (!AMemManager::Store(data, gArenaA.mNext, aligned)) {
        while (true) {
        }
    }
    gArenaA.mEntries[gArenaA.mCount].mKey = key;
    gArenaA.mEntries[gArenaA.mCount].mAddr = gArenaA.mNext;
    gArenaA.mEntries[gArenaA.mCount].mSize = aligned;
    gArenaA.mCount++;
    gArenaA.mNext += aligned;
    if (copy) {
        fn_80018378(copy);
    }
}

void StoreArenaB(u32 key, void* data, u32 size) {
    for (u32 i = 0; i < gArenaB.mCount; i++) {
        if (key == gArenaB.mEntries[i].mKey) {
            return;
        }
    }
    if (gArenaB.mCount >= 192) {
        while (true) {
        }
    }
    u32 aligned = (size + 31) & ~31;
    if (gArenaB.mNext - 0xD14000 + aligned > 0x24C000) {
        return;
    }
    void* copy = 0;
    if ((u32)data & 0x1F) {
        copy = fn_800182A8(4, aligned);
        if (!copy) {
            while (true) {
            }
        }
        memcpy(copy, data, aligned);
        data = copy;
    }
    if (!AMemManager::Store(data, gArenaB.mNext, aligned)) {
        while (true) {
        }
    }
    gArenaB.mEntries[gArenaB.mCount].mKey = key;
    gArenaB.mEntries[gArenaB.mCount].mAddr = gArenaB.mNext;
    gArenaB.mEntries[gArenaB.mCount].mSize = aligned;
    gArenaB.mCount++;
    gArenaB.mNext += aligned;
    if (copy) {
        fn_80018378(copy);
    }
}

// --- An eighth batch. ---

// Reads from a block of memory (SerLoaderLinear.cpp).
class SerLoaderLinear : public SerLoaderBuffered {
public:
    SerLoaderLinear(void* data, u32 size) : SerLoaderBuffered(size, 0) {
        mData = (u8*)data;
        mBuffer = (u8*)data;
    }
    virtual ~SerLoaderLinear() {}
    virtual u32 Tell();

    /* 0x14 */ u8* mData;
};

// Loads a model into one of the key heaps.
void LoadIntoHeap(u32 key, SerLoader* loader, int which) {
    switch (which) {
    case 0:
        gModelHeapA->Load(key, loader, 16);
        break;
    case 1:
        gModelHeapB->Load(key, loader, 12);
        break;
    }
}

// A pack of models: a count, then count + 1 offsets. The first model goes
// into a key heap, the rest to ARAM.
void LoadModelPack(void* pack, u32 size, int mode) {
    u32 count = *(u32*)pack;
    u32* offsets = (u32*)pack + 1;
    for (u32 i = 0; i < count; i++) {
        u32 start = offsets[i];
        u32 length = offsets[i + 1] - start;
        u8* data = (u8*)pack + start;
        u32 key = (data[0] << 24) | (data[1] << 16) | (data[2] << 8) | data[3];
        if (i == 0) {
            SerLoaderLinear loader(data, length);
            LoadIntoHeap(key, &loader, mode);
        } else {
            switch (mode) {
            case 0:
                StoreArenaA(key, data, length);
                break;
            case 1:
                StoreArenaB(key, data, length);
                break;
            }
        }
    }
}


// Reads a model pack file into the buffer and loads it.
void LoadModelPackFile(int a, int b, void* buffer) {
    LoadModelPack(buffer, fn_80023394(a, b), 0);
    fn_80018378(buffer);
}

// --- A fifth batch. ---

extern "C" void PSMTXMultVec(const Mtx m, const void* src, void* dst);
extern "C" void PSMTXMultVecSR(const Mtx m, const void* src, void* dst);

u8 AppearanceCCreature::GetJoint(Vec3* out, int joint) {
    if ((u8)joint >= 11) {
        while (true) {
        }
    }
    if (mMode == 2) {
        if ((u8)(joint - 4) > 2 && (u8)joint != 0) {
            while (true) {
            }
        }
        const JointOffset* offset;
        switch ((u8)joint) {
        case 5: {
            JointOffset head = {0, 0, {0.0f, 1.7f, 0.0f}};
            offset = &head;
            break;
        }
        case 4:
        case 6: {
            JointOffset hand = {0, 0, {0.0f, 0.8f, 0.0f}};
            offset = &hand;
            break;
        }
        case 0: {
            JointOffset root = {0, 0, {0.0f, 0.0f, 0.0f}};
            offset = &root;
            break;
        }
        default:
            while (true) {
            }
        }
        JointPosition(out, offset);
    } else if ((u8)joint < 10) {
        JointPosition(out, &KindInfo()->mJoints[(u8)joint]);
    } else {
        switch ((u8)joint) {
        case 10: {
            Mtx m;
            ((TFHSubstNodeTransform*)mSkeleton->Bone(5))->CalcWorldMatrix(m);
            out->x = m[0][3];
            out->y = m[1][3];
            out->z = m[2][3];
            break;
        }
        default:
            while (true) {
            }
        }
    }
    return 1;
}

void AppearanceCCreature::JointPosition(Vec3* out, const JointOffset* offset) {
    TFHSubstNodeTransform* node;
    if (offset->mJoint == 0) {
        node = Root(mSkeleton);
    } else {
        u32 bone;
        switch (offset->mJoint) {
        case 1:
            bone = 2;
            break;
        case 2:
            bone = 3;
            break;
        case 3:
            bone = 4;
            break;
        case 4:
            bone = 6;
            break;
        case 5:
            bone = 5;
            break;
        }
        node = (TFHSubstNodeTransform*)mSkeleton->Bone(bone);
    }
    JointVec v = offset->mOffset;
    Mtx m;
    if (offset->mMode == 0) {
        node->CalcWorldMatrix(m);
        out->x = m[0][3];
        out->y = m[1][3];
        out->z = m[2][3];
        Root(mSkeleton)->CalcWorldMatrix(m);
        PSMTXMultVecSR(m, &v, &v);
        out->x += v.x;
        out->y += v.y;
        out->z += v.z;
    } else {
        node->CalcWorldMatrix(m);
        PSMTXMultVec(m, &v, out);
    }
}

// --- A sixth batch. ---

extern "C" {
void* fn_8001983C(void* table, u16 id); // the object with an ID (main.dol)
void fn_8003A4E8(ModelSkeleton* model, u32 flags, int anim, TFHSubstNodeTransform* node);
void fn_8003A418(ModelSkeleton* model, int variant);
void* fn_80037250(int id, void* buffer, int size, int align); // loads an animation (main.dol)
void fn_800373BC(void* anim);
void fn_800322AC(void* anim, ModelSkeleton* model);
extern u8 gObjectTable[];
extern int gAppearanceModelId; // the model of a creature without a kind (placeholder)
extern u32 gAppearanceAnimId;  // and its animation
}
extern const u8 gModelVariants[];
int AnimationId(int model, int anim);

void AppearanceCCreature::ReleaseHeaps() {
    AppearanceCNpc::ReleasePool();
    AppearanceCPlayer::ReleasePool();
    ResetAll();
    if (gModelHeapA) {
        delete gModelHeapA;
        gModelHeapA = 0;
    }
    if (gModelHeapB) {
        delete gModelHeapB;
        gModelHeapB = 0;
    }
    if (gModelCache) {
        delete gModelCache;
        gModelCache = 0;
    }
    if (gModelScratch) {
        operator delete(gModelScratch);
        gModelScratch = 0;
    }
}

u8 AppearanceCCreature::Setup(int kind, const Vec3* pos, int mode, f32 angle) {
    mKind = kind;
    mMode = mode;
    mShadowOn2 = 1;
    *(u8*)&mPose48 = 0xFF;
    mBC64 = 0;
    mBC69 = 0;
    mBC6A[0] = 0;
    mBC6A[1] = 0;
    mBC6A[2] = 0;
    mShieldTurn = 0.017453292f;
    mShieldGlow = 0.0f;
    if (kind) {
        u32 id = AnimationId(kind, -1);
        if (id == 0xFFFFFFFF) {
            while (true) {
            }
        }
        mSkeleton = (ModelSkeleton*)fn_80036FB8(id, mModelBuffer, 0x7000, 4);
        if (!mSkeleton) {
            while (true) {
            }
        }
        if (fn_80037130((TFHModelSubstance*)mSkeleton) < 0) {
            while (true) {
            }
        }
        SetPosition(pos);
        SetAngle(angle);
        fn_8003A418(mSkeleton, gModelVariants[mKind]);
        mSkeleton->mShown = 1;
        mSkeleton->mLength = gModelInfo[kind].mLength;
        SetScale(1.0f);
        bool start = false;
        if (mMode == 2 && mKind != 0) {
            start = true;
        }
        if (start) {
            StartAnim(0, 1, 1);
        }
    } else {
        if (mMode != 2) {
            while (true) {
            }
        }
        mSkeleton = (ModelSkeleton*)fn_80036FB8(gAppearanceModelId, mModelBuffer, 0x7000, 4);
        if (!mSkeleton) {
            while (true) {
            }
        }
        if (fn_80037130((TFHModelSubstance*)mSkeleton) < 0) {
            while (true) {
            }
        }
        ((TFHModelSubstance*)mSkeleton)->mLightMask = 2;
        if (gAppearanceAnimId != 0xFFFFFFFF) {
            mAnim = (ModelAnimSlot*)fn_80037250(gAppearanceAnimId, mAnimBuffer, 0x2800, 4);
            if (!mAnim) {
                while (true) {
                }
            }
            fn_800373BC(mAnim);
            fn_800322AC(mAnim, mSkeleton);
            *(s8*)&mAnim->mNode->mLoop = 1;
        }
    }
    return 1;
}

void AppearanceCCreature::Detach(u16 held) {
    if (mMode == 2) {
        while (true) {
        }
    }
    CCreature* other = (CCreature*)fn_8001983C(gObjectTable, held);
    ModelSkeleton* mine = mSkeleton;
    ModelSkeleton* theirs = other->mModel->mSkeleton;
    if (mOwner->mType & 0x80) {
        while (true) {
        }
    }
    fn_8003A4E8(mine, 0x80000000, 4, 0);
    ((TFHSubstNodeTransform*)mine->Bone(7))->SetAnimated(1);
    if (!(other->mType & 0x80)) {
        fn_8003A4E8(theirs, 0x80000000, 5, 0);
        ((TFHSubstNodeTransform*)theirs->Bone(8))->SetAnimated(1);
    }
    if (mBC78) {
        fn_800370C8(mBC78);
        mBC78 = 0;
    }
}

// --- A seventh batch. ---

extern "C" u32 fn_8001A988(void* rng, int lo, int hi); // a random number in [lo, hi] (main.dol)
extern "C" u8 lbl_801ACAA4[];                        // the game's random generator
extern s8 gAnimLoops[16]; // whether each standard animation loops
const AnimOverride* FindAnimOverride(int model, int anim);

void AppearanceCCreature::StartAnim(int anim, int force, int randomize) {
    bool noModel = false;
    if (mMode == 2 && mKind == 0) {
        noModel = true;
    }
    if (noModel) {
        return;
    }
    if (!(u8)force && anim == *(u8*)&mPose48) {
        return;
    }
    if (mAnim) {
        fn_80037360(mAnim);
        mAnim = 0;
    }
    if (mBC24) {
        gModelCache->Free(mBC24);
        mBC24 = 0;
    }
    *(u8*)&mPose48 = anim;
    mHeight = PoseOffset();
    u32 id = AnimationId(mKind, anim);
    if (id == 0xFFFFFFFF) {
        return;
    }
    if (anim < 16) {
        u32 addr;
        u32 size;
        bool found;
        u32 i;
        for (i = 0; i < gArenaA.mCount; i++) {
            if (id == gArenaA.mEntries[i].mKey) {
                break;
            }
        }
        if (i >= gArenaA.mCount) {
            addr = 0;
            size = addr;
            found = addr;
        } else {
            found = true;
            addr = gArenaA.mEntries[i].mAddr;
            size = gArenaA.mEntries[i].mSize;
        }
        if (!found) {
            for (i = 0; i < gArenaB.mCount; i++) {
                if (id == gArenaB.mEntries[i].mKey) {
                    break;
                }
            }
            if (i >= gArenaB.mCount) {
                addr = 0;
                size = addr;
            } else {
                addr = gArenaB.mEntries[i].mAddr;
                size = gArenaB.mEntries[i].mSize;
            }
        }
        if (size == 0) {
            while (true) {
            }
        }
        if (size > 0x7000) {
            while (true) {
            }
        }
        SerLoaderAMem loader(addr, size, gModelScratch, 0);
        mBC24 = gModelCache->Load(id, (int)&loader);
        if (!mBC24) {
            while (true) {
            }
        }
        if (!gModelCache->IsLocked(id)) {
            while (true) {
            }
        }
    }
    mAnim = (ModelAnimSlot*)fn_80037250(id, mAnimBuffer, 0x2800, 4);
    if (!mAnim) {
        return;
    }
    fn_800373BC(mAnim);
    fn_800322AC(mAnim, mSkeleton);
    if ((u8)randomize) {
        u32 frames = mAnim->mNode->mNode->mEndTime;
        if (frames) {
            u32 frame = fn_8001A988(lbl_801ACAA4, 0, frames - 1);
            TFHSubstNodeAnimation* node = mAnim->mNode;
            node->mTime = frame;
            node->WrapTime();
        }
    }
    if (anim < 16) {
        *(s8*)&mAnim->mNode->mLoop = gAnimLoops[anim] != 0;
    } else {
        *(s8*)&mAnim->mNode->mLoop = (s8)FindAnimOverride(mKind, anim)->unk8 != 0;
    }
    if (anim == 0 || anim == 1) {
        mBC5E = 0;
        mBC6E = 1;
        mBC6F = 1;
    }
}

// --- A ninth batch. ---

extern "C" {
void* fn_3_875A0(CCreature* creature);           // the first creature of a chain (Creature_2.cpp)
CCreature* fn_3_22EC0(CCreature* creature, int a); // the creature holding it (CCreature.cpp)
void fn_80029A78(int sound, u8 volume, u8 pan, int delay, int fade, s8 force); // plays a sound (main.dol)
}

// One-pointer holders (unk_0385AC.cpp, unk_00CB2C.cpp).
struct PointerSlot {
    void Set(void* p);
    void* Get();

    void* mPtr;
};
struct CreatureRef {
    void Refresh();
    CCreature* mCreature;
};

static inline bool NoneSet(const s8* flags, int count) {
    while (count--) {
        if (flags[count]) {
            return false;
        }
    }
    return true;
}

void AppearanceCCreature::UpdateBind(u8 force) {
    CCreature* owner = mOwner;
    if (owner->mType & 0x80) {
        return;
    }
    if (mMode == 2) {
        return;
    }
    bool bound = NoneSet(owner->m364, 1) && !(owner->mFlags21 & 0x80);
    if (!force && mBound == bound) {
        return;
    }
    mBound = bound;
    if (mBound) {
        if (mOwner->V74()) {
            AppearanceCCreature* holder = fn_3_22EC0(mOwner, 0)->mModel;
            if (!holder->mBC78) {
                while (true) {
                }
            }
            fn_8003A4E8(mSkeleton, 0x80000000, 5, Root((ModelSkeleton*)holder->mBC78));
            TFHSubstNodeTransform* hand = (TFHSubstNodeTransform*)mSkeleton->Bone(8);
            hand->SetAnimated(0);
            hand->ResetPose();
        }
        if (mOwner->V78()) {
            if (!mBC78) {
                while (true) {
                }
            }
            fn_8003A4E8(mSkeleton, 0x80000000, 4, Root((ModelSkeleton*)mBC78));
            TFHSubstNodeTransform* hand = (TFHSubstNodeTransform*)mSkeleton->Bone(7);
            hand->SetAnimated(0);
            hand->ResetPose();
        }
    } else {
        if (mOwner->V74()) {
            fn_8003A4E8(mSkeleton, 0x80000000, 5, 0);
            ((TFHSubstNodeTransform*)mSkeleton->Bone(8))->SetAnimated(1);
        }
        if (mOwner->V78()) {
            fn_8003A4E8(mSkeleton, 0x80000000, 4, 0);
            ((TFHSubstNodeTransform*)mSkeleton->Bone(7))->SetAnimated(1);
        }
    }
}

void AppearanceCCreature::Hold(u16 target, u8 effect) {
    if (mMode == 2) {
        while (true) {
        }
    }
    if (!IsCreatureKind()) {
        while (true) {
        }
    }
    CCreature* other = (CCreature*)fn_8001983C(gObjectTable, target);
    if (!other->mModel->IsCreatureKind()) {
        while (true) {
        }
    }
    if (mOwner->mType & 0x10) {
        ((AppearanceCPlayer*)this)->Release();
    }
    if (other->mType & 0x10) {
        ((AppearanceCPlayer*)other->mModel)->Release();
    }
    mBC78 = fn_80036FB8(0x70000009, mHeldBuffer, 0x400, 4);
    fn_80037130(mBC78);
    Root((ModelSkeleton*)mBC78)->mVisible = 0;
    if (mOwner->mType & 0x80) {
        while (true) {
        }
    }
    UpdateBind(1);
    other->mModel->UpdateBind(1);
    if (effect && !(other->mType & 0x80)) {
        EffectSpec spec = {0x5ED, 0xF, 0, 1.0f, 10, 0, 1, 0, 0x101, 0};
        DropIfDead(new (4) EffectCCr(&spec, mOwner));
        spec.unkC = 4;
        spec.unk4 += 30;
        PointerSlot chain;
        for (chain.Set(fn_3_875A0(mOwner)); chain.mPtr; ((CreatureRef*)&chain)->Refresh()) {
            DropIfDead(new (4) EffectCCr(&spec, (CCreature*)chain.Get()));
        }
        fn_80029A78(7, 100, 0x40, 0, 0, 0);
    }
}

// --- A tenth batch. ---

extern "C" {
f32 fn_3_3848C(CreatureMover* mover); // the mover's speed (placeholder)
f32 fn_3_20644(CCreature* creature);  // the creature's walking speed (placeholder)
}
extern "C" double cos(double);
extern "C" double floor(double);

// The root's position, by value.
static inline Vec3 RootPosition(ModelSkeleton* model) {
    TFHSubstNodeTransform* root = Root(model);
    Vec3 pos;
    pos.x = root->mPos.x;
    pos.y = root->mPos.y;
    pos.z = root->mPos.z;
    return pos;
}
static inline void SetRootPosition(ModelSkeleton* model, Vec3 pos) {
    TFHSubstNodeTransform* root = Root(model);
    root->mPos.x = pos.x;
    root->mPos.y = pos.y;
    root->mPos.z = pos.z;
}

void AppearanceCCreature::UpdateIdle() {
    CCreature* owner = mOwner;
    CreatureConditions* conditions = &owner->mConditions;
    int anim;
    int moveMode = 0;
    int random = 0;
    u8 reverse = 0;
    f32 speed = -1.0f;
    if (owner->mAnimOverride != 0xFF) {
        anim = owner->mAnimOverride;
    } else if ((!(owner->mFlags23 & 1) && (s16)owner->mConditions.mCount == 0) ||
               conditions->Id(conditions->Find(4)) == 4) {
        anim = 6;
    } else if (conditions->mIds[2] == 3) {
        anim = 0;
        moveMode = 1;
        f32 phase = mBobPhase + 1.5707964f;
        while (phase < 0.0f) {
            phase += 6.2831855f;
        }
        while (phase > 6.2831855f) {
            phase -= 6.2831855f;
        }
        mBobPhase = phase;
        Vec3 pos = RootPosition(mSkeleton);
        pos.x += 0.05f * (f32)cos(mBobPhase);
        SetRootPosition(mSkeleton, pos);
    } else if (mOwner->m385) {
        speed = 0.0f;
        anim = 1;
    } else if (mBC6A[0]) {
        anim = 1;
        moveMode = 2;
        reverse = mBC6A[1] != 0;
    } else if (mOwner->V6C() || ((mOwner->mType & 0x20) && mOwner->V70())) {
        anim = 2;
        moveMode = 1;
        random = 1;
    } else {
        anim = 0;
        moveMode = 1;
        random = 1;
    }
    if (*(u8*)&mPose48 != 0xFF) {
        random = 0;
    }
    StartAnim(anim, 0, random);
    if (speed >= 0.0f) {
        Shake(speed);
    } else {
        speed = 1.0f;
        switch (moveMode) {
        case 1:
            if (conditions->Id(conditions->Find(2)) == 2) {
                speed = 0.5f;
            }
            if (conditions->Id(conditions->Find(3)) == 3) {
                speed = 0.0f;
            }
            break;
        case 2: {
            f32 v;
            if (mOwner->mMoving) {
                v = fn_3_3848C(&mOwner->mMover);
            } else {
                v = fn_3_20644(mOwner);
            }
            f32 rate = 0.5f * (f32)floor((v / gModelInfo[mOwner->unk2].mWalkSpeed + 0.25f) / 0.5f);
            speed = 3.0f;
            if (rate < speed) {
                speed = rate;
            }
            if (speed > 0.5f) {
            } else {
                speed = 0.5f;
            }
            break;
        }
        }
        if (reverse) {
            speed = -speed;
        }
        SetGlow(speed);
    }
    mBC69 = 0;
}

// --- An eleventh batch. ---

extern "C" {
u8 fn_8001A830(void* rng, u8 lo, u8 hi);   // a random number in [lo, hi] (main.dol)
s16 fn_8001A888(void* rng, s16 lo, s16 hi); // a random number in [lo, hi] (main.dol)
}
extern "C" void fn_8002A3F8(int sound, const Vec3& pos, u8 volume, s16 a, u8 attenuate); // plays a sound at a place (main.dol)

// An effect overlay: shown while its test holds (the first 11, cycled
// through) or for a while once set (the rest).
typedef bool (AppearanceCCreature::*EffectTest)(int arg);
struct EffectOverlay {
    /* 0x00 */ EffectTest mTest;
    /* 0x0C */ int mArg;
    /* 0x10 */ u32 mModel; // 0xFFFFFFFF: none
    /* 0x14 */ u32 mAnim;  // 0xFFFFFFFF: none
    /* 0x18 */ int mVariant;
    /* 0x1C */ s8 mLoop;
};

#define EFFECT_TESTS 11
EffectOverlay gEffectOverlays[] = {
    {&AppearanceCCreature::HasCondition, 1, 0x59E, 0x59F, 0, 1},
    {&AppearanceCCreature::HasCondition, 4, 0x5AF, 0x5B0, 0, 1},
    {&AppearanceCCreature::HasCondition, 9, 0x5A7, 0x5A8, 0, 1},
    {&AppearanceCCreature::HasCondition, 10, 0x5A3, 0x5A4, 0, 1},
    {(EffectTest)&AppearanceCCreature::IsState4C, 0, 0x5B6, 0xFFFFFFFF, 0, 0},
    {(EffectTest)&AppearanceCCreature::IsState4C, 1, 0x5B8, 0xFFFFFFFF, 0, 0},
    {(EffectTest)&AppearanceCCreature::IsState4C, 2, 0x5B5, 0xFFFFFFFF, 0, 0},
    {(EffectTest)&AppearanceCCreature::IsState4C, 3, 0x5B7, 0xFFFFFFFF, 0, 0},
    {(EffectTest)&AppearanceCCreature::IsState4C, 4, 0x5B9, 0xFFFFFFFF, 0, 0},
    {(EffectTest)&AppearanceCCreature::IsState4C, -2, 0x5B4, 0xFFFFFFFF, 0, 0},
    {(EffectTest)&AppearanceCCreature::IsCharged, 0, 0x5A0, 0xFFFFFFFF, 0, 0},
    {0, 0, 0xFFFFFFFF, 0xFFFFFFFF, 0, 0},
    {0, 0, 0x59C, 0x59D, 0, 0},
    {0, 0, 0x5A5, 0x5A6, 0, 1},
    {0, 0, 0x5B1, 0x5B2, 0, 0},
    {0, 0, 0x5AD, 0x5AE, 0, 1},
    {0, 0, 0x5A9, 0x5AA, 0, 0},
    {0, 0, 0x5A1, 0x5A2, 0, 0},
    {0, 0, 0x5AB, 0x5AC, 0, 0},
    {0, 0, 0x1614, 0x1615, 0, 0},
    {0, 0, 0x1612, 0x1613, 0, 0},
};

static inline f32 WrapAngle(f32 a) {
    while (a < 0.0f) {
        a += 6.2831855f;
    }
    while (a > 6.2831855f) {
        a -= 6.2831855f;
    }
    return a;
}

void AppearanceCCreature::V14() {
    CCreature* owner = mOwner;
    if (mMode == 2) {
        return;
    }
    if (owner->mConditions.mIds[2] != 3) {
        mBobPhase = 0.0f;
    }
    if (mBC69) {
        if (mBC68) {
            if (mAnim) {
                TFHSubstNodeAnimation* node = mAnim->mNode;
                bool done = false;
                if (!node->mLoop && node->mTime >= node->mNode->mEndTime) {
                    done = true;
                }
                if (done) {
                    ClearFlag69();
                }
            } else {
                ClearFlag69();
            }
        } else if (mBC64 > 0 && --mBC64 <= 0) {
            ClearFlag69();
        }
    }
    if (!mBC69) {
        UpdateIdle();
    }

    // a hum for three kinds while they stand
    if (*(u8*)&mPose48 == 1) {
        if (mKind == 0x25E || mKind == 0x25F || mKind == 0x260) {
            if (--mBC5C <= 0) {
                fn_8002A3F8(0x120, mOwner->GetPosition(), 100, 0, 1);
                mBC5C = 40;
            }
        }
    } else {
        mBC5C = 0;
    }

    // blinking
    if (*(u8*)&mPose48 == 0 || *(u8*)&mPose48 == 1) {
        TFHSubstNodeMaterial* eye0;
        TFHSubstNodeMaterial* eye1;
        TFHSubstNodeMaterial* eye2;
        if (mOwner->mFlags23 & 4) {
            mBC6E = 1;
            mBC5E = 0;
            mBC6F = 1;
        } else if (--mBC5E <= 0) {
            if (mBC6E) {
                mBC6E = 0;
                if (!mBC6F && !fn_8001A830(lbl_801ACAA4, 0, 9)) {
                    mBC5E = 2;
                    mBC6F = 1;
                } else {
                    mBC5E = fn_8001A888(lbl_801ACAA4, 30, 150);
                    mBC6F = 0;
                }
            } else {
                mBC6E = 1;
                mBC5E = 3;
            }
        }
        int closed = mBC6E ? 1 : 0;
        if ((mKind >= 1 && mKind <= 0x20) || (mKind >= 0x148 && mKind <= 0x24B)) {
            eye0 = (TFHSubstNodeMaterial*)mSkeleton->Bone(9);
            eye1 = (TFHSubstNodeMaterial*)mSkeleton->Bone(10);
            eye2 = (TFHSubstNodeMaterial*)mSkeleton->Bone(11);
            if (eye0->mType == 5 && eye1->mType == 5 && eye2->mType == 5) {
                eye0->Vfunc2C(closed);
                eye1->Vfunc2C(closed);
                eye2->Vfunc2C(closed);
            }
        }
    }

    // the shield spins
    if (GetWeaponKind() == 0x71) {
        f32 target;
        f32 step;
        if (mShieldGlow != 0.0f) {
            step = mShieldGlow;
            target = mShieldFade;
        } else {
            step = 0.0017453292f;
            switch (*(u8*)&mPose48) {
            case 0:
            case 1:
                target = 0.017453292f;
                break;
            default:
                target = 0.034906585f;
                break;
            }
        }
        if (mShieldTurn < target - step) {
            mShieldTurn += step;
        } else if (mShieldTurn > target + step) {
            mShieldTurn -= step;
        } else {
            mShieldTurn = target;
        }
        ModelBone* shield = mSkeleton->Bone(45);
        BoneRot rot = shield->mRot;
        rot.y += mShieldTurn;
        shield->mRot = rot;
        shield->mRot.x = WrapAngle(shield->mRot.x);
        shield->mRot.y = WrapAngle(shield->mRot.y);
        shield->mRot.z = WrapAngle(shield->mRot.z);
    }

    // the effect overlay: a timed one, else the next test that holds
    if (mBC61 != -1 && mBC58 >= 0) {
        if (mBC58-- <= 0) {
            mBC61 = -1;
        }
    }
    if (mBC61 == -1) {
        if (mBC60 != -1 && mBC56 > 0) {
            EffectOverlay* effect = &gEffectOverlays[mBC60];
            if (!effect->mTest || !(this->*effect->mTest)(effect->mArg)) {
                mBC60 = -1;
                mBC56 = 0;
            }
        }
        if (mBC56 <= 0) {
            int i = (mBC60 + 1) % EFFECT_TESTS;
            u32 n;
            for (n = 0; n < EFFECT_TESTS; n++) {
                EffectOverlay* effect = &gEffectOverlays[i];
                if (effect->mTest && (this->*effect->mTest)(effect->mArg)) {
                    mBC60 = i;
                    mBC56 = 20;
                    break;
                }
                i = (i + 1) % EFFECT_TESTS;
            }
            if (n >= EFFECT_TESTS) {
                mBC60 = -1;
                mBC56 = 0;
            }
        }
        if (mBC56 > 0) {
            mBC56--;
        }
    }
    s8 shown = mBC61 != -1 ? mBC61 : mBC60;
    if (mBC62 == shown) {
        return;
    }
    mBC62 = shown;
    if (mEffectModel) {
        fn_800370C8(mEffectModel);
        mEffectModel = 0;
    }
    if (mEffectAnim) {
        fn_80037360(mEffectAnim);
        mEffectAnim = 0;
    }
    if (mBC62 == -1) {
        return;
    }
    EffectOverlay* effect = &gEffectOverlays[mBC62];
    if (effect->mModel == 0xFFFFFFFF) {
        return;
    }
    mEffectModel = fn_80036FB8(effect->mModel, mEffectBuffer, 0xC00, 4);
    if (!mEffectModel) {
        return;
    }
    ((ModelSkeleton*)mEffectModel)->mShown15 = 1;
    fn_8003A418((ModelSkeleton*)mEffectModel, effect->mVariant);
    fn_80037130(mEffectModel);
    if (effect->mAnim == 0xFFFFFFFF) {
        return;
    }
    mEffectAnim = (ModelAnimSlot*)fn_80037250(effect->mAnim, mEffectAnimBuffer, 0x400, 4);
    if (!mEffectAnim) {
        return;
    }
    fn_800373BC(mEffectAnim);
    fn_800322AC(mEffectAnim, (ModelSkeleton*)mEffectModel);
    *(s8*)&mEffectAnim->mNode->mLoop = effect->mLoop != 0;
}

// --- A twelfth batch. ---

// A marker placed at a joint (unk_09ECDC). Placeholder names.
struct JointMarker {
    static void* operator new(unsigned long size);
    JointMarker();

    /* 0x00 */ Vec3 mPos;
    /* 0x0C */ u8 unkC[0x10];
};

extern "C" {
Vec2* fn_80008738(Vec2* out, const Vec3* in);  // (x, z) (main.dol)
f32 fn_8000874C(const Vec2* a, const Vec2* b); // the distance (main.dol)
void fn_8003A9B4(ModelSkeleton* model, int index, MtxPtr out); // a node's world matrix (main.dol)
void fn_8003A888(ModelSkeleton* model, int mode);
void fn_8003A8D0(ModelSkeleton* model, TFHColor color);
u8 fn_80005C64();
double acos(double);
double sin(double);
int abs(int);
}
CCreature* fn_3_22EC0(CCreature* creature, int a);
extern "C" u8 fn_3_22F28(CCreature* creature); // hidden from the local player (CCreature.cpp, placeholder)
u8 CanSeeHidden(CCreature* player); // (CCreature.cpp, placeholder)
u8 IsDrawn(CCreature* creature);    // (CCreature.cpp, placeholder)
extern CCreature* gLocalPlayer;
extern s8 lbl_3_bss_5B78C;

// The tint of each condition, cycled through.
struct ConditionTint {
    int mCondition;
    u8 mColor[4];
};
const ConditionTint gConditionTints[9] = {
    {0, {0xFF, 0xFF, 0x80, 0}},  {3, {0xFF, 0x40, 0x40, 0}}, {6, {0x40, 0x40, 0xFF, 0}},
    {0xB, {0xAA, 0x3C, 0xFF, 0}}, {0xC, {0x64, 0x1E, 0x8C, 0}}, {5, {0xFF, 0xFF, 0xFF, 0}},
    {0x18, {0xA0, 0x28, 0, 0}},  {0x19, {0, 0xA0, 0x28, 0}},   {0x1A, {0xFF, 0xFF, 0xFF, 0}},
};
#define CONDITION_TINTS 9

#define IsBadFloat(x) ((*(u32*)&(x) & 0x7FFFFFFF) == 0x7FFFFFFF)

static inline void PlaceAt(TFHModelSubstance* model, const Vec3& pos) {
    TFHSubstNodeTransform* root = Root((ModelSkeleton*)model);
    root->mPos.x = pos.x;
    root->mPos.y = pos.y;
    root->mPos.z = pos.z;
}

void AppearanceCCreature::V18() {
    if (mSkeleton) {
        // the name fades in near the camera
        Vec2 camera;
        fn_80008738(&camera, &gCamera.mFollow.mTarget);
        f32 distance = fn_8000874C(&mOwner->mPos, &camera) - mOwner->mRadius;
        CCreature* owner = mOwner;
        if (owner->m36B && distance <= 30.0f) {
            int alpha = owner->m36C + 0x40;
            owner->m36C = alpha < 0xFF ? alpha : 0xFF;
        } else {
            int alpha = owner->m36C - 0x40;
            owner->m36C = alpha > 0 ? alpha : 0;
        }

        // the arm reaches for the creature it holds
        if (mMode != 2 && mOwner->V78()) {
            CCreature* held = fn_3_22EC0(mOwner, 1);
            f32 reach = ScaledSize();
            f32 size = held->mModel->ScaledSize();
            ModelSkeleton* other = held->mModel->mSkeleton;
            Mtx hand;
            Mtx target;
            fn_8003A9B4(mSkeleton, 7, hand);
            if (!(held->mType & 0x80)) {
                fn_8003A9B4(other, 8, target);
            } else {
                fn_8003A9B4(other, 2, target);
                size = 0.0f;
            }
            Vec pos;
            Vec d;
            d.y = target[1][3] - hand[1][3];
            d.z = target[2][3] - hand[2][3];
            d.x = target[0][3] - hand[0][3];
            f32 length = PSVECMag(&d);
            if (reach + size >= length) {
                f32 c = (length * length + reach * reach - size * size) / (2.0f * length * reach);
                if (c > 1.0f) {
                    c = 1.0f;
                } else if (c < -1.0f) {
                    c = -1.0f;
                }
                f32 angle = acos(c);
                Vec dir = d;
                Vec up = {0.0f, 1.0f, 0.0f};
                Vec side;
                PSVECNormalize(&dir, &dir);
                PSVECCrossProduct(&dir, &up, &side);
                PSVECNormalize(&side, &side);
                PSVECCrossProduct(&side, &dir, &up);
                Mtx m;
                m[0][0] = dir.x;
                m[1][0] = dir.y;
                m[2][0] = dir.z;
                m[0][1] = up.x;
                m[1][1] = up.y;
                m[2][1] = up.z;
                m[0][2] = side.x;
                m[1][2] = side.y;
                m[2][2] = side.z;
                m[0][3] = hand[0][3];
                m[1][3] = hand[1][3];
                m[2][3] = hand[2][3];
                pos.x = reach * (f32)cos(angle);
                pos.y = -(reach * (f32)sin(angle));
                pos.z = 0.0f;
                PSMTXMultVec(m, &pos, &pos);
            } else {
                pos.x = 0.5f * (hand[0][3] + target[0][3]);
                pos.y = 0.5f * (hand[1][3] + target[1][3]);
                pos.z = 0.5f * (hand[2][3] + target[2][3]);
            }
            if (!IsBadFloat(pos.x) && !IsBadFloat(pos.y) && !IsBadFloat(pos.z)) {
                PlaceAt(mBC78, *(Vec3*)&pos);
            }
        }

        u8 shown = 0;
        CreatureConditions* conditions = &mOwner->mConditions;
        if (mShadowOn2 && IsDrawn(mOwner)) {
            shown = 1;
        }
        Root(mSkeleton)->mVisible = shown;
        if (mBC34) {
            Vec3 joint;
            GetJoint(&joint, 8);
            PlaceAt(mBC34, joint);
            Root((ModelSkeleton*)mBC34)->mVisible = shown;
        }

        // the tint of the conditions, cycled through
        CCreature* local = gLocalPlayer;
        if (mOwner != local && fn_3_22F28(mOwner)) {
            m50 = 5;
            mBC54 = 0;
        } else if (mBC54 == 0) {
            int i = (m50 + 1) % CONDITION_TINTS;
            u32 n;
            for (n = 0; n < CONDITION_TINTS; n++) {
                int condition = gConditionTints[i].mCondition;
                if (conditions->Id(conditions->Find(condition)) == condition) {
                    if (condition == 5) {
                        m50 = i;
                        mBC54 = 20;
                    } else {
                        m50 = i;
                        mBC54 = 20;
                    }
                    break;
                }
                i = (i + 1) % CONDITION_TINTS;
            }
            if (n >= CONDITION_TINTS) {
                m50 = -1;
            }
        } else {
            int condition = gConditionTints[m50].mCondition;
            if (conditions->Id(conditions->Find(condition)) != condition) {
                m50 = -1;
                mBC54 = 0;
            }
        }
        if (m50 == -1 && mBC54 != 0) {
            while (true) {
            }
        }
        if (mKind != 0x12 && !mTinted) {
            TFHColor color = {0xFF, 0xFF, 0xFF, 0xFF};
            int mode = 0;
            if (m50 != -1) {
                f32 t = 1.0f - (f32)abs(mBC54 - 10) / 10.0f;
                const u8* rgb = gConditionTints[m50].mColor;
                color.r = rgb[0];
                color.g = rgb[1];
                color.b = rgb[2];
                if (m50 != 5) {
                    mode = 1;
                    color.a = 200.0f * t;
                } else {
                    color.a = 0xFF;
                    if (!CanSeeHidden(local)) {
                        color.a = 0;
                    }
                    mode = 0;
                }
            }
            if (mBC54) {
                mBC54--;
            }
            fn_8003A888(mSkeleton, mode);
            fn_8003A8D0(mSkeleton, color);
        }

        if (mMode != 2 && mEffectModel) {
            Vec3 joint;
            GetJoint(&joint, 5);
            PlaceAt(mEffectModel, joint);
            u8 on = 0;
            if (shown && mBC5A == 0) {
                on = 1;
            }
            Root((ModelSkeleton*)mEffectModel)->mVisible = on;
        }
        if (mMode != 2 && mBC38) {
            Vec3 joint;
            GetJoint(&joint, 5);
            PlaceAt(mBC38, joint);
            Root((ModelSkeleton*)mBC38)->mVisible = shown;
        }
        UpdateField();

        // the shadow fades with height
        f32 height = mOwner->GroundHeight();
        height = height < 30.0f ? height : 30.0f;
        height = height > 10.0f ? height : 10.0f;
        mSkeleton->mShadow = (30.0f - height) / 20.0f;

        if (!fn_80005C64()) {
            CCreature* o = mOwner;
            if (lbl_3_bss_5B78C && o->unk48 == 0 && !(o->mFlags21 & 0x80) && (o->mFlags22 & 0x40)) {
                if (!mMarker) {
                    mMarker = new JointMarker;
                }
            } else if (mMarker) {
                fn_3_9EE00(mMarker);
                mMarker = 0;
            }
        }
        if (mMarker) {
            Vec3 joint;
            GetJoint(&joint, 6);
            mMarker->mPos = joint;
        }
    }
    int left = mBC5A - 1;
    mBC5A = left > 0 ? left : 0;
}

// --- The model block cache (the end of this unit). Placeholder names. ---

extern "C" {
void fn_80036DA8(u32 key);                                                          // (main.dol)
void* fn_80036B6C(u32 key, int arg, void* buffer, int size, int align, int flag); // loads into a block (main.dol)
}

void ModelCache::Free(void* p) {
    if (p) {
        int i = IndexOf(p);
        if (i < 0) {
            while (true) {
            }
        }
        ReleaseIndex(i);
    }
}

int RefBlockPool::IndexOf(void* p) {
    return BlockPool::IndexOf(p);
}

int BlockPool::IndexOf(void* p) {
    if (!p) {
        return -1;
    }
    if (p < this) {
        while (true) {
        }
    }
    if (p > mBlocks[79]) {
        while (true) {
        }
    }
    u32 offset = (u8*)p - (u8*)this;
    if (offset % 0x7000 != 0) {
        while (true) {
        }
    }
    return (int)offset / 0x7000;
}

void ModelCache::ReleaseIndex(u32 i) {
    if (i >= 80) {
        while (true) {
        }
    }
    if (RefCount(i) == 1) {
        fn_80036DA8(mKeys[i]);
    }
    if (Release(i)) {
        mKeys[i] = 0xFFFFFFFF;
        mLocked.Set(i, 0);
    }
}

bool ModelCache::IsLocked(u32 key) {
    for (u32 i = 0; i < 80; i++) {
        if (mKeys[i] == key) {
            return mLocked.Get(i);
        }
    }
    return 0;
}

void* ModelCache::Load(u32 key, int arg) {
    for (u32 i = 0; i < 80; i++) {
        if (mKeys[i] == key) {
            return AddRef(i);
        }
    }
    void* block = Alloc();
    if (!block) {
        return 0;
    }
    int index = IndexOf(block);
    mKeys[index] = key;
    if (fn_80036B6C(key, arg, block, 0x7000, 4, 1) != block) {
        while (true) {
        }
    }
    mLocked.Set(index, 1);
    return block;
}

ModelCache::ModelCache() {
    mLocked.Clear();
    for (int i = 0; i < 80; i++) {
        mKeys[i] = 0xFFFFFFFF;
    }
}

void* RefBlockPool::Alloc() {
    void* block = BlockPool::Alloc();
    if (block) {
        if (mRefs[IndexOf(block)] != 0) {
            while (true) {
            }
        }
        mRefs[IndexOf(block)]++;
    }
    return block;
}

u32 RefBlockPool::RefCount(u32 i) {
    if (i >= 80) {
        while (true) {
        }
    }
    return mRefs[i];
}

void* RefBlockPool::AddRef(u32 i) {
    if (i >= 80) {
        while (true) {
        }
    }
    if (mRefs[i] == 0) {
        while (true) {
        }
    }
    mRefs[i]++;
    return Block(i);
}

u8 RefBlockPool::Release(u32 i) {
    if (i >= 80) {
        while (true) {
        }
    }
    if (mRefs[i] == 0) {
        while (true) {
        }
    }
    mRefs[i]--;
    if (mRefs[i] != 0) {
        return 0;
    }
    BlockPool::Free(Block(i));
    return 1;
}

void BlockPool::Free(void* p) {
    if (!p) {
        return;
    }
    if (p < this) {
        while (true) {
        }
    }
    if (p > mBlocks[79]) {
        while (true) {
        }
    }
    u32 offset = (u8*)p - (u8*)this;
    if (offset % 0x7000 != 0) {
        while (true) {
        }
    }
    u32 i = (int)offset / 0x7000;
    if (!mUsed.Get(i)) {
        while (true) {
        }
    }
    mUsed.Set(i, 0);
}

void* BlockPool::Alloc() {
    for (u32 i = 0; i < 80; i++) {
        if (i >= 80) {
            while (true) {
            }
        }
        if (!mUsed.Get(i)) {
            mUsed.Set(i, 1);
            return mBlocks[i];
        }
    }
    return 0;
}

RefBlockPool::RefBlockPool() {
    mUsed.Clear();
    for (int i = 0; i < 80; i++) {
        mRefs[i] = 0;
    }
}

void* RefBlockPool::Block(u32 i) {
    return BlockPool::Block(i);
}

void* BlockPool::Block(u32 i) {
    if (i >= 80) {
        while (true) {
        }
    }
    return mBlocks[i];
}

// Defined here, after their uses.
ArenaA gArenaA;
ArenaB gArenaB;
KeyHeap<0x1A4000, 22>* gModelHeapA;
KeyHeap<0x13B000, 14>* gModelHeapB;
ModelCache* gModelCache;
void* gModelScratch;
