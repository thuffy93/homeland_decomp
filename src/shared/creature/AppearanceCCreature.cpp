// A creature's model (alone and client): the skeleton with its animations,
// scale and pose, the creature-level effects drawn with it, and the
// per-frame updates. Names are placeholders.
// What decided the last ones, useful elsewhere in this file:
// - MWCC only reuses a constant already in a register (li rX,0 becomes
//   mr rX,rY) when that register holds a compiler temporary, such as an
//   inline's local, not a named local of the function itself. So StartAnim's
//   zeros and the StoreArena loops come from inlines (LoadAnim, Store).
// - JointPosition, HeadPosition, ScaledSize and PoseOffset (with KindInfo,
//   GetWeaponKind and GetJoint) are const members: their loads through
//   this are scheduled above stack stores, as only a const this allows.
// - V18 and UpdateIdle are exact only with forms ported from mvit/homeland
//   (CC0, at 7f53389) that are probably not the original's text; each is
//   marked MATCHING FORM. V18 also needs opt_dead_assignments off.
#ifdef MODULE_ALONE
#ifdef MODULE_ALONE
#define gCreatureKindInfo lbl_2_rodata_18258 // link-all: the alone name (tools/linkall/map_nowhere.py)
#endif
#include "alone/AppearanceCCreature.h"
#endif
#include "game/CCreature.h"
#include "game/BitArray.h"
#include "game/Effect.h"
#include "game/main/TFHFCurve.h"
#include "game/main/TFHSubstNode.h"
#include "game/main/SerLoader.h"
#include "game/Camera.h"
#include "game/CreatureAnims.h"

// Unreferenced file statics (as in MenuWorldFilterStrategy and
// EffectCCrBeam).
static u32 sRed = 0xA40025FF;
static u32 sYellow = 0xFFD63FFF;
static u32 sGreen = 0x67CC67FF;
static u8 sUnkC = 1;
static f64 sUnk10 = 3.0;
static f64 sUnk18 = 0.5;
static const u32 sUnused[6] = {0xEBEBEBE6, 0x10101010, 0, 0, 6, 0};

f32 GetMassRatio(int a, int b);

// Extra animations of some creature kinds, by animation number.
struct AnimOverride {
    int mAnim;
    int mId;
    s8 mLoop;
};
struct AnimOverrides {
    int mKind;
    const AnimOverride* mItems;
    u32 mCount;
};
extern AnimOverrides gAnimOverrides[]; // defined at the end

extern "C" void* GameHeapAlloc(int heap, u32 size); // allocates from a heap (main.dol)
extern "C" void GameHeapFree(void* p);             // frees from a heap (main.dol)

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
    static void* operator new(unsigned long size, int heap) { return GameHeapAlloc(heap, size); }
    static void operator delete(void* p) { GameHeapFree(p); }
    void Free(void* p);
    void ReleaseIndex(u32 i);
    bool IsLocked(u32 key);
    void* Load(u32 key, int arg);

    /* 0x230160 */ u32 mKeys[80]; // 0xFFFFFFFF: free
    /* 0x2302A0 */ BitArray<80> mLocked;
    /* 0x2302AA */ u8 unk2302AA[0x16]; // as after BlockPool::mUsed
};

static inline TFHSubstNodeTransform* Root(ModelSkeleton* model) {
    return model->mBones ? (TFHSubstNodeTransform*)model->mBones[0] : 0;
}

const AnimOverride* FindAnimOverride(int model, int anim);

// --- A batch from the second half (the bigger functions come later). ---

extern "C" {
int CreatureKindClass(int kind); // the kind's creature class (Creature_2.cpp)
class TFHModelSubstance* CreateModuleInstance(u32 id, void* buffer, int size, int align); // loads a model (main.dol)
int AddToDrawList(class TFHModelSubstance* model);
void DestroyInstance(class TFHModelSubstance* model); // frees a model
}

// A value with a set flag (FlagAndValue.cpp).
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
    /* 0x08 */ JointOffset mJoints[10]; // 5: the head
};
extern const CreatureKindInfo gCreatureKindInfo[];

// A model as main.dol loads it: its size at 0x10.
struct LoadedModel {
    u8 unk0[0x10];
    u32 mSize;
};

extern "C" {
void* LoadModule(u32 key, int arg, void* buffer, int size, int align, int flag); // loads into a buffer (main.dol)
void* __nw__FUli(unsigned long size, int heap); // operator new(size, heap) (main.dol)
void* GameHeapAlloc(int heap, u32 size);          // allocates from a heap (main.dol)
void UnloadModuleById(u32 key);                      // (main.dol)
}
extern "C" bool FacingInArc(CCreature* creature); // (CCreature.cpp)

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
            UnloadModuleById(mKeys[i]);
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
            (LoadedModel*)LoadModule(key, (int)loader, mBase, N - ((u8*)mBase - (u8*)this), 4, 1);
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
    bool Find(u32 key, u32& addr, u32& size) {
        u32 i;
        for (i = 0; i < mCount; i++) {
            if (key == mEntries[i].mKey) {
                break;
            }
        }
        if (i >= mCount) {
            addr = 0;
            size = 0;
            return false;
        }
        addr = mEntries[i].mAddr;
        size = mEntries[i].mSize;
        return true;
    }
    void Store(u32 key, void* data, u32 size); // copies data to ARAM once per key

    ArenaEntry mEntries[256];
    u32 mCount;
    u32 mNext;
};
struct ArenaB {
    ArenaB() {
        mCount = 0;
        mNext = 0xD14000;
    }
    bool Find(u32 key, u32& addr, u32& size) {
        u32 i;
        for (i = 0; i < mCount; i++) {
            if (key == mEntries[i].mKey) {
                break;
            }
        }
        if (i >= mCount) {
            addr = 0;
            size = 0;
            return false;
        }
        addr = mEntries[i].mAddr;
        size = mEntries[i].mSize;
        return true;
    }
    void Store(u32 key, void* data, u32 size); // copies data to ARAM once per key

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

// The model's vertical offset for some kind and pose pairs.
struct PoseOffset {
    int mKind;
    int mPose;
    f32 mOffset;
};

extern "C" {
void DestroyAnimGroup(void* anim);  // frees an animation (main.dol)
void StopSpot(void* object); // (Spot)
void* memcpy(void* dst, const void* src, unsigned long n);
u32 DiscFileSizeAligned(int a, int b); // reads a file (main.dol)
}
class AMemManager {
public:
    static u8 Store(void* src, u32 aramAddr, u32 size);
};

// Reads from a block of memory (SerLoaderLinear.cpp).
class SerLoaderLinear : public SerLoaderBuffered {
public:
    SerLoaderLinear(void* data, u32 size) : SerLoaderBuffered(size, 0) {
        mData = (u8*)data;
        mBuffer = (u8*)data;
    }
    virtual ~SerLoaderLinear() {}
    virtual u32 Tell() {
        return mPos;
    }

    /* 0x14 */ u8* mData;
};

extern "C" void PSMTXMultVec(const Mtx m, const void* src, void* dst);
extern "C" void PSMTXMultVecSR(const Mtx m, const void* src, void* dst);

extern "C" {
void* ObjArrayFindById(void* table, u16 id); // the object with an ID (main.dol)
void BindSubstanceNodes(ModelSkeleton* model, u32 flags, int anim, TFHSubstNodeTransform* node);
void SetSubstanceVariant(ModelSkeleton* model, int variant);
void* CreateAnimGroup(int id, void* buffer, int size, int align); // loads an animation (main.dol)
void StartAnimGroup(void* anim);
void ModelGroupBind(void* anim, ModelSkeleton* model);
extern u8 gObjectTable[];
extern int gAppearanceModelId; // the model of a creature without a kind (placeholder)
extern u32 gAppearanceAnimId;  // and its animation
}
extern const u8 gModelVariants[];
int AnimationId(int model, int anim);

extern "C" u32 RandomRangeU32(void* rng, int lo, int hi); // a random number in [lo, hi] (main.dol)
extern "C" u8 gRandom[];                        // the game's random generator
extern s8 gAnimLoops[16]; // whether each standard animation loops
const AnimOverride* FindAnimOverride(int model, int anim);

extern "C" {
void* FirstInHandChain(CCreature* creature);           // the first creature of a chain (Creature_2.cpp)
CCreature* GetLinkedCreature(CCreature* creature, int a); // the creature holding it (CCreature.cpp)
void QueueSound(int sound, u8 volume, u8 pan, int delay, int fade, s8 force); // plays a sound (main.dol)
}

// One-pointer holders (PointerSlot.cpp, CreatureRef.cpp).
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

extern "C" {
f32 EffectiveWalkSpeed(CCreature* creature);  // the creature's walking speed (placeholder)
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

extern "C" {
u8 RandomRangeU8(void* rng, u8 lo, u8 hi);   // a random number in [lo, hi] (main.dol)
s16 RandomRangeS16(void* rng, s16 lo, s16 hi); // a random number in [lo, hi] (main.dol)
}
extern "C" void PlaySoundAtPosition(int sound, const Vec3& pos, u8 volume, s16 a, u8 attenuate); // plays a sound at a place (main.dol)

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

// A marker placed at a joint (Spot). Placeholder names.
struct JointMarker {
    /* 0x00 */ Vec3 mPos;
    /* 0x0C */ u8 unkC[0x10];
};

extern "C" {
void* SpotAlloc(u32 size);           // Spot.cpp
JointMarker* InitSpot(JointMarker* m); // Spot.cpp
Vec2* Vec3ToVec2XZ(Vec2* out, const Vec3* in);  // (x, z) (main.dol)
f32 Vec2Distance(const Vec2* a, const Vec2* b); // the distance (main.dol)
void SubstanceNodeWorldMatrix(ModelSkeleton* model, int index, MtxPtr out); // a node's world matrix (main.dol)
void SetSubstanceColorMode(ModelSkeleton* model, int mode);
void TintSubstanceMaterials(ModelSkeleton* model, const TFHColor& color);
u8 fn_80005C64();
double acos(double);
double sin(double);
int abs(int);
}
CCreature* GetLinkedCreature(CCreature* creature, int a);
extern "C" u8 HiddenFromLocal(CCreature* creature); // hidden from the local player (CCreature.cpp, placeholder)
u8 CanSeeHidden(CCreature* player); // (CCreature.cpp, placeholder)
u8 IsDrawn(CCreature* creature);    // (CCreature.cpp, placeholder)
extern CCreature* gLocalPlayer;
extern s8 gSpotlightsOn;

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

// --- The model block cache. Placeholder names. ---

extern "C" {
void UnloadModuleById(u32 key);                                                          // (main.dol)
void* LoadModule(u32 key, int arg, void* buffer, int size, int align, int flag); // loads into a block (main.dol)
}

AppearanceCCreature::AppearanceCCreature(CCreature* owner) {
    mAnimBlock = 0;
    mAnim = 0;
    mEffectModel = 0;
    mEffectAnim = 0;
    mShadowModel = 0;
    mBC38 = 0;
    mBC3C = 0;
    mOwner = owner;
    mKind = 0;
    mConditionTint = -1;
    mTintTimer = 0;
    mTestEffectTimer = 0;
    mEffectHideTimer = 0;
    mHumTimer = 0;
    mBlinkTimer = 0;
    mTestEffect = -1;
    mTimedEffect = -1;
    mShownEffect = -1;
    mEyesClosed = 1;
    mDoubleBlinked = 1;
    mHandAnchor = 0;
    mShadowOn = 1;
    mFieldTimer = 0;
    mMarker = 0;
    mBC90 = 0;
}

AppearanceCCreature::~AppearanceCCreature() {
    if (!gModelCache) {
        while (true) {
        }
    }
    if (mHandAnchor) {
        DestroyInstance(mHandAnchor);
        mHandAnchor = 0;
    }
    if (mSkeleton) {
        DestroyInstance((TFHModelSubstance*)mSkeleton);
        mSkeleton = 0;
    }
    if (mAnim) {
        DestroyAnimGroup(mAnim);
        mAnim = 0;
    }
    if (mAnimBlock) {
        gModelCache->Free(mAnimBlock);
        mAnimBlock = 0;
    }
    if (mEffectModel) {
        DestroyInstance(mEffectModel);
        mEffectModel = 0;
    }
    if (mEffectAnim) {
        DestroyAnimGroup(mEffectAnim);
        mEffectAnim = 0;
    }
    if (mShadowModel) {
        DestroyInstance((TFHModelSubstance*)mShadowModel);
        mShadowModel = 0;
    }
    if (mMarker) {
        StopSpot(mMarker);
        mMarker = 0;
    }
    if (mBC38) {
        DestroyInstance((TFHModelSubstance*)mBC38);
        mBC38 = 0;
    }
    if (mBC3C) {
        DestroyAnimGroup(mBC3C);
        mBC3C = 0;
    }
}

u8 AppearanceCCreature::Setup(int kind, const Vec3* pos, int mode, f32 angle) {
    mKind = kind;
    mMode = mode;
    mShadowOn2 = 1;
    *(u8*)&mPose48 = 0xFF;
    mAnimTimer = 0;
    mAnimPriority = 0;
    mWalkAnim[0] = 0;
    mWalkAnim[1] = 0;
    mWalkAnim[2] = 0;
    mShieldTurn = 0.017453292f;
    mShieldGlow = 0.0f;
    if (kind) {
        u32 id = AnimationId(kind, -1);
        if (id == 0xFFFFFFFF) {
            while (true) {
            }
        }
        mSkeleton = (ModelSkeleton*)CreateModuleInstance(id, mModelBuffer, 0x7000, 4);
        if (!mSkeleton) {
            while (true) {
            }
        }
        if (AddToDrawList((TFHModelSubstance*)mSkeleton) < 0) {
            while (true) {
            }
        }
        SetPosition(pos);
        SetAngle(angle);
        SetSubstanceVariant(mSkeleton, gModelVariants[mKind]);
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
        mSkeleton = (ModelSkeleton*)CreateModuleInstance(gAppearanceModelId, mModelBuffer, 0x7000, 4);
        if (!mSkeleton) {
            while (true) {
            }
        }
        if (AddToDrawList((TFHModelSubstance*)mSkeleton) < 0) {
            while (true) {
            }
        }
        ((TFHModelSubstance*)mSkeleton)->mLightMask = 2;
        if (gAppearanceAnimId != 0xFFFFFFFF) {
            mAnim = (ModelAnimSlot*)CreateAnimGroup(gAppearanceAnimId, mAnimBuffer, 0x2800, 4);
            if (!mAnim) {
                while (true) {
                }
            }
            StartAnimGroup(mAnim);
            ModelGroupBind(mAnim, mSkeleton);
            *(s8*)&mAnim->mNode->mLoop = 1;
        }
    }
    return 1;
}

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

void AppearanceCCreature::InitHeaps() {
    gModelHeapA = new (2) KeyHeap<0x1A4000, 22>;
    gModelHeapB = new (2) KeyHeap<0x13B000, 14>;
    gModelCache = new (2) ModelCache;
    gModelScratch = GameHeapAlloc(2, 0x7000);
    if (!gModelScratch) {
        while (true) {
        }
    }
    AppearanceCPlayer::InitPool();
    AppearanceCNpc::InitPool();
}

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

#pragma push
#pragma opt_dead_assignments off
f32 AppearanceCCreature::Scale() {
    if (mKind != 0) {
        if (((CreatureStatus*)mOwner->GetStatus())->mState == 0x11 && (mOwner->mType & 0x10)) {
            return GetMassRatio(mOwner->mModelId, mKind);
        }
        int kind = mKind;
        return gModelInfo[kind].mScale;
    }
    return 1.0f;
}
#pragma pop

void AppearanceCCreature::SetScale(f32 scale) {
    f32 s = scale * Scale();
    TFHSubstNodeTransform* root = Root(mSkeleton);
    root->mScale.x = s;
    root->mScale.y = s;
    root->mScale.z = s;
}

void AppearanceCCreature::SetScale3(f32 x, f32 y, f32 z) {
    f32 scale = Scale();
    TFHSubstNodeTransform* root = Root(mSkeleton);
    root->mScale.x = scale * x;
    root->mScale.y = scale * y;
    root->mScale.z = scale * z;
}

void AppearanceCCreature::PlayAnim(int mode, int anim, u8 priority, bool hold, int arg, int speed) {
    if (priority < mAnimPriority) {
        return;
    }
    StartAnim(anim, speed, 0);
    mAnimPriority = priority;
    mPlayOnce = hold;
    mAnimTimer = arg;
    if (hold && mAnim) {
        *(s8*)&mAnim->mNode->mLoop = 0;
    }
    if (mode == 2) {
        if (FacingInArc(mOwner)) {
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

void AppearanceCCreature::ClearFlag69() {
    mAnimPriority = 0;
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

// Loads one of the standard animations from ARAM through the cache.
static inline void LoadAnim(u32 id, void*& buffer) {
    u32 addr;
    u32 size;
    bool found;
    found = gArenaA.Find(id, addr, size);
    if (!found) {
        gArenaB.Find(id, addr, size);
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
    buffer = gModelCache->Load(id, (int)&loader);
    if (!buffer) {
        while (true) {
        }
    }
    if (!gModelCache->IsLocked(id)) {
        while (true) {
        }
    }
}

// A function that isn't in the binary left its 7.0f in the constant pool here (placeholder).
static f32 UnusedSeven() {
    return 7.0f;
}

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
        DestroyAnimGroup(mAnim);
        mAnim = 0;
    }
    if (mAnimBlock) {
        gModelCache->Free(mAnimBlock);
        mAnimBlock = 0;
    }
    *(u8*)&mPose48 = anim;
    mHeight = PoseOffset();
    u32 id = AnimationId(mKind, anim);
    if (id == 0xFFFFFFFF) {
        return;
    }
    if (anim < 16) {
        LoadAnim(id, mAnimBlock);
    }
    mAnim = (ModelAnimSlot*)CreateAnimGroup(id, mAnimBuffer, 0x2800, 4);
    if (!mAnim) {
        return;
    }
    StartAnimGroup(mAnim);
    ModelGroupBind(mAnim, mSkeleton);
    if ((u8)randomize) {
        u32 frames = mAnim->mNode->mNode->mEndTime;
        if (frames) {
            u32 frame = RandomRangeU32(gRandom, 0, frames - 1);
            TFHSubstNodeAnimation* node = mAnim->mNode;
            node->mTime = frame;
            node->WrapTime();
        }
    }
    if (anim < 16) {
        *(s8*)&mAnim->mNode->mLoop = gAnimLoops[anim] != 0;
    } else {
        *(s8*)&mAnim->mNode->mLoop = FindAnimOverride(mKind, anim)->mLoop != 0;
    }
    if (anim == 0 || anim == 1) {
        mBlinkTimer = 0;
        mEyesClosed = 1;
        mDoubleBlinked = 1;
    }
}

static inline f32 CosF(f32 x) {
    return cos(x);
}

void AppearanceCCreature::UpdateIdle() {
    CCreature* owner = mOwner;
    CCondition* conditions = &owner->mShownCondition;
    int anim;
    int moveMode = 0;
    int random = 0;
    bool reverse = false;
    f32 speed = -1.0f;
    if (owner->mAnimOverride != 0xFF) {
        anim = owner->mAnimOverride;
    } else if ((!(owner->mFlags23 & 1) && (s16)owner->mDelayedHp == 0) ||
               conditions->Id(conditions->Find(4)) == 4) {
        anim = 6;
    } else if (conditions->mSlots[2] == 3) {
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
        pos.x += 0.05f * CosF(mBobPhase);
        SetRootPosition(mSkeleton, pos);
    } else if (mOwner->mWasTurning) {
        speed = 0.0f;
        anim = 1;
    } else if (mWalkAnim[0]) {
        anim = 1;
        moveMode = 2;
        reverse = mWalkAnim[1];
    } else if (mOwner->CanGuard() || ((mOwner->mType & 0x20) && mOwner->V70())) {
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
            if (mOwner->mMover.mActive) {
                v = mOwner->mMover.Speed(mOwner);
            } else {
                v = EffectiveWalkSpeed(mOwner);
            }
            // MATCHING FORM: an empty check, perhaps an assert compiled out (gModelInfo has 620
            // rows). It keeps the division apart from the rounding (from mvit/homeland, CC0).
            if (!(mOwner != 0 && mOwner->mModelId < 620)) {
            }
            v /= gModelInfo[mOwner->mModelId].mWalkSpeed;
            v += 0.25f;
            f32 rate = 0.5f * (f32)floor(v / 0.5f);
            speed = 3.0f;
            if (rate < speed) {
                speed = rate;
            }
            speed = speed > 0.5f ? speed : 0.5f;
            break;
        }
        }
        if (reverse) {
            speed = -speed;
        }
        SetGlow(speed);
    }
    mAnimPriority = 0;
}

// Opens or closes a model's eyes (its three eye materials).
static inline void SetEyes(ModelSkeleton* model, int closed) {
    TFHSubstNodeMaterial* eye2;
    TFHSubstNodeMaterial* eye1;
    TFHSubstNodeMaterial* eye0;
    eye0 = (TFHSubstNodeMaterial*)model->Bone(9);
    eye1 = (TFHSubstNodeMaterial*)model->Bone(10);
    eye2 = (TFHSubstNodeMaterial*)model->Bone(11);
    if (eye0->mType == 5 && eye1->mType == 5 && eye2->mType == 5) {
        eye0->Vfunc2C(closed);
        eye1->Vfunc2C(closed);
        eye2->Vfunc2C(closed);
    }
}

void AppearanceCCreature::V14() {
    CCondition& conditions = mOwner->mShownCondition;
    if (mMode == 2) {
        return;
    }
    if (conditions.mSlots[2] != 3) {
        mBobPhase = 0.0f;
    }
    if (mAnimPriority) {
        if (mPlayOnce) {
            if (mAnim) {
                bool done = false;
                TFHSubstNodeAnimation* node = mAnim->mNode;
                if (!node->mLoop && node->mTime >= node->mNode->mEndTime) {
                    done = true;
                }
                if (done) {
                    ClearFlag69();
                }
            } else {
                ClearFlag69();
            }
        } else if (mAnimTimer > 0 && --mAnimTimer <= 0) {
            ClearFlag69();
        }
    }
    if (!mAnimPriority) {
        UpdateIdle();
    }

    // a hum for three kinds while they stand
    if (*(u8*)&mPose48 == 1) {
        if (mKind == 0x25E || mKind == 0x25F || mKind == 0x260) {
            if (--mHumTimer <= 0) {
                PlaySoundAtPosition(0x120, mOwner->GetPosition(), 100, 0, 1);
                mHumTimer = 40;
            }
        }
    } else {
        mHumTimer = 0;
    }

    // blinking
    if (*(u8*)&mPose48 == 0 || *(u8*)&mPose48 == 1) {
        if (mOwner->mFlags23 & 4) {
            mEyesClosed = 1;
            mBlinkTimer = 0;
            mDoubleBlinked = 1;
        } else if (--mBlinkTimer <= 0) {
            if (mEyesClosed) {
                mEyesClosed = 0;
                if (!mDoubleBlinked && !RandomRangeU8(gRandom, 0, 9)) {
                    mBlinkTimer = 2;
                    mDoubleBlinked = 1;
                } else {
                    mBlinkTimer = RandomRangeS16(gRandom, 30, 150);
                    mDoubleBlinked = 0;
                }
            } else {
                mEyesClosed = 1;
                mBlinkTimer = 3;
            }
        }
        int closed = mEyesClosed ? 1 : 0;
        if ((mKind >= 1 && mKind <= 0x20) || (mKind >= 0x148 && mKind <= 0x24B)) {
            SetEyes(mSkeleton, closed);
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
            step = 0.0017453294f;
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
    if (mTimedEffect != -1 && mTimedEffectTimer >= 0) {
        if (mTimedEffectTimer-- <= 0) {
            mTimedEffect = -1;
        }
    }
    if (mTimedEffect == -1) {
        if (mTestEffect != -1 && mTestEffectTimer > 0) {
            EffectOverlay* effect = &gEffectOverlays[mTestEffect];
            if (!effect->mTest || !(this->*effect->mTest)(effect->mArg)) {
                mTestEffect = -1;
                mTestEffectTimer = 0;
            }
        }
        if (mTestEffectTimer <= 0) {
            int i = (mTestEffect + 1) % EFFECT_TESTS;
            u32 n;
            for (n = 0; n < EFFECT_TESTS; n++) {
                EffectOverlay* effect = &gEffectOverlays[i];
                if (effect->mTest && (this->*effect->mTest)(effect->mArg)) {
                    mTestEffect = i;
                    mTestEffectTimer = 20;
                    break;
                }
                i = (i + 1) % EFFECT_TESTS;
            }
            if (n >= EFFECT_TESTS) {
                mTestEffect = -1;
                mTestEffectTimer = 0;
            }
        }
        if (mTestEffectTimer > 0) {
            mTestEffectTimer--;
        }
    }
    s8 shown = mTimedEffect != -1 ? mTimedEffect : mTestEffect;
    if (mShownEffect == shown) {
        return;
    }
    mShownEffect = shown;
    if (mEffectModel) {
        DestroyInstance(mEffectModel);
        mEffectModel = 0;
    }
    if (mEffectAnim) {
        DestroyAnimGroup(mEffectAnim);
        mEffectAnim = 0;
    }
    if (mShownEffect == -1) {
        return;
    }
    EffectOverlay* effect = &gEffectOverlays[mShownEffect];
    if (effect->mModel == 0xFFFFFFFF) {
        return;
    }
    mEffectModel = CreateModuleInstance(effect->mModel, mEffectBuffer, 0xC00, 4);
    if (!mEffectModel) {
        return;
    }
    ((ModelSkeleton*)mEffectModel)->mShown15 = 1;
    SetSubstanceVariant((ModelSkeleton*)mEffectModel, effect->mVariant);
    AddToDrawList(mEffectModel);
    if (effect->mAnim == 0xFFFFFFFF) {
        return;
    }
    mEffectAnim = (ModelAnimSlot*)CreateAnimGroup(effect->mAnim, mEffectAnimBuffer, 0x400, 4);
    if (!mEffectAnim) {
        return;
    }
    StartAnimGroup(mEffectAnim);
    ModelGroupBind(mEffectAnim, (ModelSkeleton*)mEffectModel);
    *(s8*)&mEffectAnim->mNode->mLoop = effect->mLoop != 0;
}

bool AppearanceCCreature::HasCondition(int id) {
    CCondition& conditions = mOwner->mShownCondition;
    return conditions.mSlots[conditions.Find(id)] == id;
}

#pragma push
#pragma opt_propagation off
bool AppearanceCCreature::IsState4C(s8 state) {
    int m = mOwner->mTeam;
    return state == m;
}
#pragma pop

#ifdef MODULE_ALONE
// (FlagAndValue::IsSet and Get in alone)
u8 HostBD10(u8* charge);
u16 HostBD40(void* charge);
#define FlagIsSet(v) HostBD10((u8*)(v))
#define FlagGet(v) HostBD40(v)
#else
#define FlagIsSet(v) (v)->IsSet()
#define FlagGet(v) (v)->Get()
#endif

u8 AppearanceCCreature::IsCharged() {
    if (mOwner->V88()) {
        if (FlagIsSet(mOwner->V88())) {
            return 1;
        }
        if (FlagGet(mOwner->V88()) >= 100) {
            return 1;
        }
    }
    return 0;
}

void AppearanceCCreature::UpdateAll() {
    AppearanceCPlayer::UpdateAll();
    AppearanceCNpc::UpdateAll();
}

// Whether a creature shows a condition.
static inline bool ShowsCondition(CCondition* conditions, int id) {
    return conditions->Id(conditions->Find(id)) == id;
}

#pragma push
#pragma opt_dead_assignments off
void AppearanceCCreature::V18() {
    if (mSkeleton) {
        // the name fades in near the camera
        Vec2 camera;
        Vec3ToVec2XZ(&camera, &gCamera.mFollow.mCur.mTarget);
        f32 distance = Vec2Distance(&mOwner->mPos, &camera) - mOwner->mRadius;
        CCreature* owner = mOwner;
        if (owner->mNameShowCount && distance <= 30.0f) {
            int alpha = owner->mNameAlpha + 0x40;
            owner->mNameAlpha = alpha < 0xFF ? alpha : 0xFF;
        } else {
            int alpha = owner->mNameAlpha - 0x40;
            owner->mNameAlpha = alpha > 0 ? alpha : 0;
        }

        // the arm reaches for the creature it holds
        if (mMode != 2 && mOwner->V78()) {
            CCreature* held = GetLinkedCreature(mOwner, 1);
            f32 reach = ScaledSize();
            f32 size = held->mModel->ScaledSize();
            ModelSkeleton* other = held->mModel->mSkeleton;
            Mtx hand;
            Mtx target;
            SubstanceNodeWorldMatrix(mSkeleton, 7, hand);
            if (!(held->mType & 0x80)) {
                SubstanceNodeWorldMatrix(other, 8, target);
            } else {
                SubstanceNodeWorldMatrix(other, 2, target);
                size = 0.0f;
            }
            Vec d;
            Vec pos;
            f32 hy = hand[1][3];
            f32 ty = target[1][3];
            f32 hz = hand[2][3];
            f32 tz = target[2][3];
            d.x = target[0][3] - hand[0][3];
            d.y = ty - hy;
            d.z = tz - hz;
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
                PlaceAt(mHandAnchor, *(Vec3*)&pos);
            }
        }

        // MATCHING FORM: the one-member structs (conditions, shown, local) only change which
        // registers the loop below gets (from mvit/homeland, CC0, at 7f53389).
        struct { CCondition* p; } conditions;
        conditions.p = &mOwner->mShownCondition;
        struct { u8 v; } shown;
        shown.v = 0;
        if (mShadowOn2 && IsDrawn(mOwner)) {
            shown.v = 1;
        }
        Root(mSkeleton)->mVisible = shown.v;
        if (mShadowModel) {
            Vec3 joint;
            GetJoint(&joint, 8);
            PlaceAt(mShadowModel, joint);
            Root((ModelSkeleton*)mShadowModel)->mVisible = shown.v;
        }

        // the tint of the conditions, cycled through
        struct { CCreature* p; } local;
        local.p = gLocalPlayer;
        if (mOwner != local.p && HiddenFromLocal(mOwner)) {
            mConditionTint = 5;
            mTintTimer = 0;
        } else if (mTintTimer == 0) {
            const ConditionTint* table = gConditionTints;
            int i = (mConditionTint + 1) % CONDITION_TINTS;
            u32 n;
            for (n = 0; n < CONDITION_TINTS; n++) {
                if (ShowsCondition(conditions.p, table[i].mCondition)) {
                    if (table[i].mCondition != 5) {
                        mConditionTint = i;
                        mTintTimer = 20;
                    } else {
                        mConditionTint = i;
                        mTintTimer = 20;
                    }
                    break;
                }
                i = (i + 1) % CONDITION_TINTS;
            }
            if (n >= CONDITION_TINTS) {
                mConditionTint = -1;
            }
        } else {
            int condition = gConditionTints[mConditionTint].mCondition;
            if (!ShowsCondition(conditions.p, condition)) {
                mConditionTint = -1;
                mTintTimer = 0;
            }
        }
        if (mConditionTint == -1 && mTintTimer != 0) {
            while (true) {
            }
        }
        if (mKind != 0x12 && !mTinted) {
            TFHColor color = {0xFF, 0xFF, 0xFF, 0xFF};
            int mode = 0;
            if (mConditionTint != -1) {
                f32 t = 1.0f - (f32)abs(mTintTimer - 10) / 10.0f;
                const u8* rgb = gConditionTints[mConditionTint].mColor;
                color.r = rgb[0];
                color.g = rgb[1];
                color.b = rgb[2];
                if (mConditionTint != 5) {
                    mode = 1;
                    color.a = 200.0f * t;
                } else {
                    color.a = 0xFF;
                    if (!CanSeeHidden(local.p)) {
                        color.a = 0;
                    }
                    mode = 0;
                }
            }
            if (mTintTimer) {
                mTintTimer--;
            }
            SetSubstanceColorMode(mSkeleton, mode);
            TintSubstanceMaterials(mSkeleton, color);
        }

        if (mMode != 2 && mEffectModel) {
            Vec3 joint;
            GetJoint(&joint, 5);
            PlaceAt(mEffectModel, joint);
            u8 on = 0;
            if (shown.v && mEffectHideTimer == 0) {
                on = 1;
            }
            Root((ModelSkeleton*)mEffectModel)->mVisible = on;
        }
        if (mMode != 2 && mBC38) {
            Vec3 joint;
            GetJoint(&joint, 5);
            PlaceAt(mBC38, joint);
            Root((ModelSkeleton*)mBC38)->mVisible = shown.v;
        }
        UpdateField();

        // the shadow fades with height
        f32 height = mOwner->GroundHeight();
        height = height < 30.0f ? height : 30.0f;
        mSkeleton->mShadow = (30.0f - (height > 10.0f ? height : 10.0f)) / 20.0f;

        if (!fn_80005C64()) {
            if (gSpotlightsOn && mOwner->mAbsentFlags == 0 && !((mOwner->mFlags21 >> 7) & 1) && (mOwner->mFlags22 & 0x40)) {
                if (!mMarker) {
                    JointMarker* m = (JointMarker*)SpotAlloc(sizeof(JointMarker));
                    if (m) {
                        m = InitSpot(m);
                    }
                    mMarker = m;
                }
            } else if (mMarker) {
                StopSpot(mMarker);
                mMarker = 0;
            }
        }
        if (mMarker) {
            Vec3 joint;
            GetJoint(&joint, 6);
            mMarker->mPos = joint;
        }
    }
    int left = mEffectHideTimer - 1;
    mEffectHideTimer = left > 0 ? left : 0;
}
#pragma pop

#ifdef MODULE_ALONE
// In alone these CCreature defaults live here (client: CAbio_3.cpp).
bool CCreature::V78() const {
    return mHolding != 0xFFFF;
}
#endif

u8 AppearanceCCreature::IsCreatureKind() {
    switch (CreatureKindClass(mKind)) {
    case 0x10:
    case 0x12:
    case 0x40:
    case 0x80:
        return 1;
    }
    return 0;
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
    CCreature* other = (CCreature*)ObjArrayFindById(gObjectTable, target);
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
    mHandAnchor = CreateModuleInstance(0x70000009, mHeldBuffer, 0x400, 4);
    AddToDrawList(mHandAnchor);
    Root((ModelSkeleton*)mHandAnchor)->mVisible = 0;
    if (mOwner->mType & 0x80) {
        while (true) {
        }
    }
    UpdateBind(1);
    other->mModel->UpdateBind(1);
    if (effect && !(other->mType & 0x80)) {
        EffectSpec spec = {0x5ED, 0xF, 0, 1.0f, 10, 0, 1, 0, 1, 1};
        DropIfDead(new (4) EffectCCr(&spec, mOwner));
        spec.mJoint = 4;
        spec.mStart += 30;
        PointerSlot chain;
        for (chain.Set(FirstInHandChain(mOwner)); chain.mPtr; ((CreatureRef*)&chain)->Refresh()) {
            DropIfDead(new (4) EffectCCr(&spec, (CCreature*)chain.Get()));
        }
        QueueSound(7, 100, 0x40, 0, 0, 0);
    }
}

void AppearanceCCreature::Detach(u16 held) {
    if (mMode == 2) {
        while (true) {
        }
    }
    CCreature* other = (CCreature*)ObjArrayFindById(gObjectTable, held);
    ModelSkeleton* mine = mSkeleton;
    ModelSkeleton* theirs = other->mModel->mSkeleton;
    if (mOwner->mType & 0x80) {
        while (true) {
        }
    }
    BindSubstanceNodes(mine, 0x80000000, 4, 0);
    ((TFHSubstNodeTransform*)mine->Bone(7))->SetAnimated(1);
    if (!(other->mType & 0x80)) {
        BindSubstanceNodes(theirs, 0x80000000, 5, 0);
        ((TFHSubstNodeTransform*)theirs->Bone(8))->SetAnimated(1);
    }
    if (mHandAnchor) {
        DestroyInstance(mHandAnchor);
        mHandAnchor = 0;
    }
}

void AppearanceCCreature::UpdateBind(u8 force) {
    CCreature* owner = mOwner;
    if (owner->mType & 0x80) {
        return;
    }
    if (mMode == 2) {
        return;
    }
    bool bound = NoneSet(&owner->mBinds, 1) && !(owner->mFlags21 & 0x80);
    if (!force && mBound == bound) {
        return;
    }
    mBound = bound;
    if (mBound) {
        TFHSubstNodeTransform* hand;
        if (mOwner->V74()) {
            AppearanceCCreature* holder = GetLinkedCreature(mOwner, 0)->mModel;
            if (!holder->mHandAnchor) {
                while (true) {
                }
            }
            BindSubstanceNodes(mSkeleton, 0x80000000, 5, Root((ModelSkeleton*)holder->mHandAnchor));
            hand = (TFHSubstNodeTransform*)mSkeleton->Bone(8);
            hand->SetAnimated(0);
            hand->ResetPose();
        }
        if (mOwner->V78()) {
            if (!mHandAnchor) {
                while (true) {
                }
            }
            BindSubstanceNodes(mSkeleton, 0x80000000, 4, Root((ModelSkeleton*)mHandAnchor));
            hand = (TFHSubstNodeTransform*)mSkeleton->Bone(7);
            hand->SetAnimated(0);
            hand->ResetPose();
        }
    } else {
        if (mOwner->V74()) {
            BindSubstanceNodes(mSkeleton, 0x80000000, 5, 0);
            ((TFHSubstNodeTransform*)mSkeleton->Bone(8))->SetAnimated(1);
        }
        if (mOwner->V78()) {
            BindSubstanceNodes(mSkeleton, 0x80000000, 4, 0);
            ((TFHSubstNodeTransform*)mSkeleton->Bone(7))->SetAnimated(1);
        }
    }
}

#ifdef MODULE_ALONE
bool CCreature::V74() const {
    return mHeldBy != 0xFFFF;
}
#endif

void AppearanceCCreature::SetEffect(u32 effect, int frames) {
    if (mMode == 2) {
        while (true) {
        }
    }
    if (effect < 0x15) {
        mTimedEffect = effect;
        mTimedEffectTimer = frames;
        mTestEffectTimer = 0;
    }
}

void AppearanceCCreature::ClearEffect() {
    mTimedEffect = -1;
    mTimedEffectTimer = 0;
    mTestEffectTimer = 0;
}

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

void AppearanceCCreature::SyncModel() {
    gModelHeapB->Reset();
    ResetArenaB();
}

void AppearanceCCreature::ResetAll() {
    gModelHeapA->Reset();
    gModelHeapB->Reset();
    ResetArenaA();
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

static inline u32 Align32(u32 size) {
    return (size + 31) & ~31;
}

// A temporary block from the game heap.
static inline void* TempAlloc(u32 size) {
    return GameHeapAlloc(4, size);
}

// Copies model data to ARAM once per key.
inline void ArenaA::Store(u32 key, void* data, u32 size) {
    u8* src = (u8*)data;
    for (u32 i = 0; i < mCount; i++) {
        if (key == mEntries[i].mKey) {
            return;
        }
    }
    if (mCount >= 256) {
        while (true) {
        }
    }
    u32 aligned = Align32(size);
    if (mNext - 0xA04000 + aligned > 0x310000) {
        return;
    }
    void* copy = 0;
    if ((u32)src & 0x1F) {
        copy = TempAlloc(aligned);
        if (!copy) {
            while (true) {
            }
        }
        memcpy(copy, src, aligned);
        src = (u8*)copy;
    }
    if (!AMemManager::Store(src, mNext, aligned)) {
        while (true) {
        }
    }
    mEntries[mCount].mKey = key;
    mEntries[mCount].mAddr = mNext;
    mEntries[mCount].mSize = aligned;
    mCount++;
    mNext += aligned;
    if (copy) {
        GameHeapFree(copy);
    }
}

inline void ArenaB::Store(u32 key, void* data, u32 size) {
    u8* src = (u8*)data;
    for (u32 i = 0; i < mCount; i++) {
        if (key == mEntries[i].mKey) {
            return;
        }
    }
    if (mCount >= 192) {
        while (true) {
        }
    }
    u32 aligned = Align32(size);
    if (mNext - 0xD14000 + aligned > 0x24C000) {
        return;
    }
    void* copy = 0;
    if ((u32)src & 0x1F) {
        copy = TempAlloc(aligned);
        if (!copy) {
            while (true) {
            }
        }
        memcpy(copy, src, aligned);
        src = (u8*)copy;
    }
    if (!AMemManager::Store(src, mNext, aligned)) {
        while (true) {
        }
    }
    mEntries[mCount].mKey = key;
    mEntries[mCount].mAddr = mNext;
    mEntries[mCount].mSize = aligned;
    mCount++;
    mNext += aligned;
    if (copy) {
        GameHeapFree(copy);
    }
}

void StoreArenaA(u32 key, void* data, u32 size) {
    gArenaA.Store(key, data, size);
}

void StoreArenaB(u32 key, void* data, u32 size) {
    gArenaB.Store(key, data, size);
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

int AppearanceCCreature::GetWeaponKind() const {
    return gCreatureKindTable[mKind];
}

#ifdef MODULE_ALONE
// A creature kind's info, by kind (alone's figure menu).
extern "C" const CreatureKindInfo* CreatureKindInfoOf(int kind) {
    return &gCreatureKindInfo[gCreatureKindTable[kind]];
}
#endif

const CreatureKindInfo* AppearanceCCreature::KindInfo() const {
    return &gCreatureKindInfo[GetWeaponKind()];
}

// Reads a model pack file into the buffer and loads it.
void LoadModelPackFile(int a, int b, void* buffer) {
    LoadModelPack(buffer, DiscFileSizeAligned(a, b), 0);
    GameHeapFree(buffer);
}

u8 AppearanceCCreature::GetJoint(Vec3* out, int joint) const {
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
        default:
            while (true) {
            }
        case 0: {
            JointOffset root = {0, 0, {0.0f, 0.0f, 0.0f}};
            offset = &root;
            break;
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

void AppearanceCCreature::JointPosition(Vec3* out, const JointOffset* offset) const {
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

f32 AppearanceCCreature::PoseOffset() const {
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
            if (offsets[i].mKind == GetWeaponKind()) {
                int entryPose = offsets[i].mPose;
                if (entryPose == pose) {
                    return offsets[i].mOffset;
                }
            }
        }
    }
    return 0.0f;
}

// Where the head is: from the kind's head offset raised by the model's
// height, or the head joint when there are no attached models.
u8 AppearanceCCreature::HeadPosition(Vec3* out) const {
    if (mMode != 2) {
        JointOffset offset = KindInfo()->mJoints[5];
        offset.mOffset.y += mHeight;
        JointPosition(out, &offset);
        return 1;
    }
    return GetJoint(out, 5);
}

f32 AppearanceCCreature::ScaledSize() const {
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
        if (!mShadowModel) {
            mShadowModel = CreateModuleInstance(0xF6, 0, 0, 4);
            if (mShadowModel) {
                AddToDrawList((TFHModelSubstance*)mShadowModel);
            }
        }
    } else if (mShadowModel) {
        DestroyInstance((TFHModelSubstance*)mShadowModel);
        mShadowModel = 0;
    }
}

void AppearanceCCreature::UpdateField() {
    int field = mOwner->mShownCondition.mSlots[0xC];
    if (field != 0x21 && mShadowOn) {
        if (mFieldTimer-- > 0) {
            return;
        }
        EffectPtr<EffectCCrField> effect;
        effect.Set(new (4) EffectCCrField(mOwner, field, 1, 0, 0));
        mFieldTimer = 120;
    } else {
        mFieldTimer = 120;
    }
}

void AppearanceCCreature::SetVisible(u8 on) {
    mSkeleton->mShown = on ? 1 : -1;
}

#ifdef MODULE_ALONE
// MATCHING FORM: alone has the inline Tell here, so a function that isn't in the binary called
// it at this place (placeholder; from mvit/homeland, CC0, at 7f53389).
#pragma push
#pragma dont_inline on
static u32 UnusedTell(SerLoaderLinear* loader) {
    return loader->SerLoaderLinear::Tell();
}
#pragma pop
#endif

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
        UnloadModuleById(mKeys[i]);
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
    if (LoadModule(key, arg, block, 0x7000, 4, 1) != block) {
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
    bool used = mUsed.Get(i);
    if (used == 0) {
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
        bool used = mUsed.Get(i);
        if (used == 0) {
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

// --- The animation tables (after the functions, as in the original). ---

// Extra animations by creature kind (the arrays gAnimOverrides points to).
static const AnimOverride sOverrides4AF34[13] = {{0x65, 0x581, 0}, {0x64, 0x57C, 0}, {0x66, 0x57A, 0}, {0x67, 0x57B, 0}, {0x6A, 0x572, 1}, {0x6D, 0x578, 0}, {0x6B, 0x582, 0}, {0x6C, 0x575, 0}, {0x75, 0x739, 0}, {0x68, 0xDE4, 0}, {0x69, 0xDE5, 0}, {0x95, 0x384, 0}, {0x96, 0x385, 0}};
static const AnimOverride sOverrides4AFD0[8] = {{0x65, 0x531, 0}, {0x64, 0x52C, 0}, {0x66, 0x52A, 0}, {0x67, 0x52B, 0}, {0x6A, 0x523, 1}, {0x6B, 0x532, 0}, {0x6C, 0x526, 0}, {0x77, 0x535, 0}};
static const AnimOverride sOverrides4B030[7] = {{0x65, 0x569, 0}, {0x64, 0x564, 0}, {0x66, 0x562, 0}, {0x67, 0x563, 0}, {0x6A, 0x55B, 1}, {0x6B, 0x56A, 0}, {0x6C, 0x55E, 0}};
static const AnimOverride sOverrides4B084[3] = {{0x64, 0xB45, 0}, {0x66, 0xB44, 0}, {0x6D, 0xB43, 0}};
static const AnimOverride sOverrides4B0A8[1] = {{0x6B, 0xB35, 0}};
static const AnimOverride sOverrides4B0B4[2] = {{0x76, 0x1B7C, 0}, {0x9D, 0x229F, 0}};
static const AnimOverride sOverrides4B0CC[4] = {{0x64, 0x1B5F, 0}, {0x66, 0x1B5D, 0}, {0x67, 0x1B5E, 0}, {0x70, 0x1B5A, 0}};
static const AnimOverride sOverrides4B0FC[4] = {{0x65, 0x1B4B, 0}, {0x64, 0x1B48, 0}, {0x6D, 0x1B47, 0}, {0x6B, 0x1B4C, 0}};
static const AnimOverride sOverrides4B12C[5] = {{0x97, 0x2030, 0}, {0x98, 0x2031, 1}, {0x99, 0x2032, 1}, {0x9A, 0x2033, 1}, {0x9B, 0x2034, 0}};
static const AnimOverride sOverrides4B168[2] = {{0x65, 0xA58, 0}, {0x64, 0xA53, 0}};
static const AnimOverride sOverrides4B180[2] = {{0x65, 0xA4F, 0}, {0x64, 0xA4C, 0}};
static const AnimOverride sOverrides4B198[1] = {{0x9C, 0x12F3, 1}};
static const AnimOverride sOverrides4B1A4[1] = {{0x64, 0x20B, 0}};
static const AnimOverride sOverrides4B1B0[2] = {{0x7F, 0x166A, 1}, {0x83, 0xDC3, 0}};
static const AnimOverride sOverrides4B1C8[5] = {{0x65, 0x53E, 0}, {0x64, 0x53B, 0}, {0x66, 0x53A, 0}, {0x6D, 0x539, 0}, {0x68, 0xDD7, 0}};
static const AnimOverride sOverrides4B204[7] = {{0x65, 0xB14, 0}, {0x64, 0xB0F, 0}, {0x66, 0xB0E, 0}, {0x74, 0x17B5, 1}, {0x75, 0x17BB, 0}, {0x89, 0x1308, 0}, {0x68, 0x1307, 0}};
static const AnimOverride sOverrides4B258[5] = {{0x65, 0xB2D, 0}, {0x64, 0xB28, 0}, {0x66, 0xB27, 0}, {0x73, 0xB24, 0}, {0x68, 0x1312, 0}};
static const AnimOverride sOverrides4B294[2] = {{0x6D, 0xB65, 0}, {0x6B, 0xB68, 1}};
static const AnimOverride sOverrides4B2AC[20] = {{0x65, 0x1137, 0}, {0x64, 0x1132, 0}, {0x66, 0x1130, 0}, {0x67, 0x1131, 0}, {0x6D, 0x112E, 0}, {0x6B, 0x1138, 0}, {0x71, 0x1127, 1}, {0x78, 0x112B, 1}, {0x81, 0x7DB, 0}, {0x82, 0x7DC, 0}, {0x75, 0x7DD, 0}, {0x68, 0x150C, 0}, {0x69, 0x150D, 0}, {0x90, 0x150E, 0}, {0x91, 0x150F, 1}, {0x92, 0x1510, 0}, {0x93, 0x1509, 0}, {0x94, 0x150A, 0}, {0x6E, 0x150B, 0}, {0x6F, 0x1511, 1}};
static const AnimOverride sOverrides4B39C[20] = {{0x65, 0x111F, 0}, {0x64, 0x111A, 0}, {0x66, 0x1118, 0}, {0x67, 0x1119, 0}, {0x6D, 0x1116, 0}, {0x6B, 0x1120, 0}, {0x71, 0x1110, 1}, {0x78, 0x1113, 1}, {0x81, 0x1A47, 0}, {0x82, 0x7D9, 0}, {0x75, 0x7DA, 0}, {0x68, 0x1503, 0}, {0x69, 0x1504, 0}, {0x90, 0x1505, 0}, {0x91, 0x1506, 1}, {0x92, 0x1507, 0}, {0x93, 0x1500, 0}, {0x94, 0x1501, 0}, {0x6E, 0x1502, 0}, {0x6F, 0x1508, 1}};
static const AnimOverride sOverrides4B48C[1] = {{0x72, 0x1572, 0}};
static const AnimOverride sOverrides4B498[1] = {{0x6D, 0x1593, 0}};
static const AnimOverride sOverrides4B4A4[1] = {{0x6D, 0x1599, 0}};
static const AnimOverride sOverrides4B4B0[3] = {{0x6D, 0x1CD3, 0}, {0x74, 0x1CD2, 0}, {0x79, 0x1CD5, 1}};
static const AnimOverride sOverrides4B4D4[16] = {{0xAC, 0x420, 0}, {0xAE, 0x421, 0}, {0xAD, 0x422, 0}, {0xA8, 0x423, 0}, {0xA7, 0x424, 0}, {0xA1, 0x426, 1}, {0xA0, 0x427, 1}, {0xA2, 0x428, 0}, {0xA4, 0x429, 0}, {0xA3, 0x42A, 0}, {0xA6, 0x42B, 0}, {0xA5, 0x42C, 0}, {0xA9, 0x42D, 1}, {0xAB, 0x42E, 1}, {0xAA, 0x42F, 1}, {0x81, 0xDD4, 0}};
static const AnimOverride sOverrides4B594[1] = {{0x6B, 0xBBB, 0}};
static const AnimOverride sOverrides4B5A0[1] = {{0x7A, 0x17B8, 1}};
static const AnimOverride sOverrides4B5AC[3] = {{0x75, 0x7F6, 0}, {0x74, 0x7F5, 1}, {0x7B, 0x7F4, 1}};
static const AnimOverride sOverrides4B5D0[2] = {{0x9E, 0x2175, 0}, {0x9F, 0x2176, 1}};
static const AnimOverride sOverrides4B5E8[1] = {{0xAF, 0x21BB, 0}};
static const AnimOverride sOverrides4B5F4[1] = {{0x7C, 0x21D5, 1}};
static const AnimOverride sOverrides4B600[2] = {{0x7D, 0x227B, 0}, {0x84, 0x12F4, 0}};
static const AnimOverride sOverrides4B618[3] = {{0x7E, 0x226B, 1}, {0x80, 0x226C, 0}, {0x6D, 0x26A, 0}};
static const AnimOverride sOverrides4B63C[9] = {{0x6C, 0x12AE, 0}, {0x6D, 0x12AF, 0}, {0x66, 0xDDA, 0}, {0x8E, 0xDD8, 0}, {0x8F, 0xDD9, 0}, {0x8A, 0xDDD, 1}, {0x8B, 0x22DD, 0}, {0x8C, 0xDDB, 1}, {0x8D, 0xDDC, 0}};
static const AnimOverride sOverrides4B6A8[1] = {{0x6B, 0x22AD, 0}};
static const AnimOverride sOverrides4B6B4[1] = {{0x6B, 0x1702, 0}};
static const AnimOverride sOverrides4B6C0[1] = {{0x6C, 0xDD3, 0}};
static const AnimOverride sOverrides4B6CC[11] = {{0x6C, 0x1647, 0}, {0x6D, 0x1648, 0}, {0x66, 0x1649, 0}, {0x67, 0x164A, 0}, {0x64, 0x164B, 0}, {0x65, 0x164C, 0}, {0x88, 0xDE2, 0}, {0x6A, 0xDDF, 1}, {0x75, 0xDE3, 0}, {0x68, 0xDE0, 0}, {0x69, 0xDE1, 0}};
static const AnimOverride sOverrides4B750[2] = {{0x6C, 0x1671, 0}, {0x6D, 0x1672, 0}};
static const AnimOverride sOverrides4B768[7] = {{0x66, 0x130C, 0}, {0x8E, 0x1309, 0}, {0x8F, 0x130A, 0}, {0x8A, 0x1310, 1}, {0x8B, 0x130D, 0}, {0x8C, 0x130E, 1}, {0x8D, 0x130F, 0}};
static const AnimOverride sOverrides4B7BC[3] = {{0x85, 0x16AB, 0}, {0x86, 0x16AC, 0}, {0x87, 0x16AD, 0}};

// Whether each standard animation loops.
s8 gAnimLoops[16] = {1, 1, 1, 0, 1, 1, 1, 0, 1, 0, 1, 1, 1, 1, 1, 1};

AnimOverrides gAnimOverrides[] = {
    {0x10, sOverrides4AF34, 0xD},
    {0xC5, sOverrides4AFD0, 8},
    {0xC6, sOverrides4B030, 7},
    {0x8D, sOverrides4B084, 3},
    {0x97, sOverrides4B0A8, 1},
    {0xB, sOverrides4B0B4, 2},
    {0x11, sOverrides4B0CC, 4},
    {0xB8, sOverrides4B0FC, 4},
    {0x15, sOverrides4B168, 2},
    {0x1B, sOverrides4B180, 2},
    {0x1A, sOverrides4B1A4, 1},
    {0xC9, sOverrides4B1C8, 5},
    {0x90, sOverrides4B204, 7},
    {0x92, sOverrides4B258, 5},
    {0x94, sOverrides4B294, 2},
    {0xE, sOverrides4B2AC, 0x14},
    {0xF, sOverrides4B39C, 0x14},
    {0xAB, sOverrides4B48C, 1},
    {0xAA, sOverrides4B498, 1},
    {0xA9, sOverrides4B4A4, 1},
    {0x8B, sOverrides4B4B0, 3},
    {0xD9, sOverrides4B4D4, 0x10},
    {0x16, sOverrides4B594, 1},
    {0x19, sOverrides4B5A0, 1},
    {0x70, sOverrides4B5AC, 3},
    {0x72, sOverrides4B5D0, 2},
    {0xD1, sOverrides4B5E8, 1},
    {0x6E, sOverrides4B5F4, 1},
    {0x64, sOverrides4B600, 2},
    {0x13, sOverrides4B618, 3},
    {0xC8, sOverrides4B63C, 9},
    {0xB6, sOverrides4B6A8, 1},
    {0x73, sOverrides4B6C0, 1},
    {0xC7, sOverrides4B6CC, 0xB},
    {0xCD, sOverrides4B750, 2},
    {0xA0, sOverrides4B1B0, 2},
    {0xB9, sOverrides4B6B4, 1},
    {0x93, sOverrides4B768, 7},
    {0x4E, sOverrides4B7BC, 3},
    {0x12, sOverrides4B12C, 5},
    {1, sOverrides4B198, 1},
    {0xFF, 0, 0},
};

// Defined here, after their uses.
ArenaA gArenaA;
ArenaB gArenaB;
KeyHeap<0x1A4000, 22>* gModelHeapA;
KeyHeap<0x13B000, 14>* gModelHeapB;
ModelCache* gModelCache;
void* gModelScratch;
