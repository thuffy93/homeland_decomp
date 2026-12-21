// A player's model (alone and client), from a pool of 35 cells (18 in
// alone). It holds:
// - the weapon and shield models, reloaded when the equipment changes
//   (after a delay per slot);
// - the sword trail, a ring of eight tip/base points smoothed into a strip;
// - up to four models attached for motions, and one held model;
// - a 60-frame flash between two model variants.
// Names are placeholders.
// NONMATCHING (alone and client): 26/28 functions match. Close:
// - LoadSlot 98.9% (scheduling around the gItemModels index; slot*2 lands in
//   r0 not r6). Tried: a pointer/reference to the entry, int model, the
//   mSlotItems store before/after both loads, --item; declorder and tricks.
// - UpdateTrail 97.9% (register choice: root r29 not r25, vertices r19 not
//   r26, after/after2 r27/r26 not r30/r31; the tip/base subtractions are
//   scheduled x,y,z where the original interleaves tip.x, base.x, ...).
//   Writing the clamps inline in the k loop (no before/after locals) and the
//   vertex index inline raised it from 97.6. All 720 orders of the six
//   subtractions tried (none better); grouping by component gives the
//   original order but reverses tip's FP registers. Aggregate initialisers,
//   clamps hoisted out of the k loop or done in place, min/max inline
//   helpers, an int k, a TrailGeometry local for the vertices: no better.
#include "game/CCreature.h"
#include "game/main/CellArray.h"
#include "game/main/TFHFCurve.h"
#include "game/main/TFHSubstNode.h"

extern "C" {
TFHModelSubstance* CreateModuleInstance(u32 id, void* buffer, int size, int align); // loads a model (main.dol)
void AddToDrawList(TFHModelSubstance* model);                                 // (main.dol)
void DestroyInstance(TFHModelSubstance* model);                                 // frees a model (main.dol)
void fn_8003A934(TFHModelSubstance* model, int anim);
void ResolveSubstanceRefs(TFHModelSubstance* model, ModelSkeleton* parent, u32 flags);
void BindSubstanceNodes(ModelSkeleton* model, u32 flags, int anim, TFHSubstNodeTransform* node);
void SubstanceNodeWorldMatrix(TFHModelSubstance* model, int joint, Mtx out); // a joint's world matrix
void fn_8003A888(TFHModelSubstance* model, int on);
void TintSubstanceMaterials(TFHModelSubstance* model, const Color* color);
void fn_8003A418(ModelSkeleton* model, u8 variant);
void fn_800091C0(const void* p0, const void* p1, const void* p2, const void* p3, void* out,
                 f32 t); // a Catmull-Rom point (main.dol)
void DCStoreRangeNoSync(void* start, u32 size);
void PSMTXMultVec(const Mtx m, const void* src, void* dst);
long labs(long n);
}
u8 CanSeeHidden(CCreature* player); // (CCreature.cpp, placeholder)
u8 IsDrawn(CCreature* creature);    // (CCreature.cpp, placeholder)
extern const u8 gModelVariants[];   // the model variant of each model ID
int ItemSubtype(int item);
extern CCreature* gLocalPlayer;

struct PlayerMotionInfo {
    /* 0x0 */ u32 mModel;
    /* 0x4 */ u8 mAnim;
};
struct PlayerMotionPose {
    /* 0x00 */ f32 mValues[7];
};
const PlayerMotionInfo* GetPlayerMotion(int i);
const PlayerMotionPose* GetPlayerMotionPose(int i, int kind);

// An equipment model's pose on each player kind (weapons by kind, then the
// shield), and each item's model and animation.
struct ItemPose {
    f32 mPos[3];
    f32 mRot[3];
    f32 mScale;
};
extern const ItemPose gItemPoses[][5];
struct ItemModel {
    u32 mModel;
    int mAnim;
};
extern const ItemModel gItemModels[];

// The sword trail of each weapon (0: none).
struct WeaponTrail {
    int mKind;
    Color mColor;
};
extern const WeaponTrail gWeaponTrails[0x35];

template <class T>
class TCellArray : public CellArray {
public:
    ~TCellArray() {}
};

// A typed walk over a pool's used cells; see AppearanceCNpc.cpp.
template <class T>
class TCellIterator : public CellArray::Iterator {
public:
    TCellIterator(CellArray* array) : CellArray::Iterator(array) {}
    T* Get() const { return (T*)CellArray::Iterator::Get(); }

    /* 0x8 */ u32 unk8;
};

// Unreferenced constants that open this unit's .rodata, as in
// MotionStateCCUseToolBoomerang.
static const u32 sUnk0[2] = {0xEBEBEBE6, 0x10101010};
static const u32 sUnk8[2] = {0, 0};
static const u32 sUnk10[2] = {6, 0};

// A color copied as one word (a plain struct, unlike Color).
struct TintColor {
    u8 r, g, b, a;
};

// Items that tint the weapon.
struct WeaponTint {
    u16 mItem;
    u8 mColor[4];
};

static const WeaponTint kTints[2] = {{0x30, {0xFF, 0x00, 0x00, 0x00}}, {0x31, {0xFF, 0xFF, 0x00, 0x00}}};

static TCellArray<AppearanceCPlayer> sCells;

static inline TFHSubstNodeTransform* Root(TFHModelSubstance* model) {
    return model->mNodes ? (TFHSubstNodeTransform*)model->mNodes[0] : 0;
}

static inline TFHSubstNodeTransform* Root(ModelSkeleton* model) {
    return model->mBones ? (TFHSubstNodeTransform*)model->mBones[0] : 0;
}

static inline TFHSubstNodeTransform* Child(TFHSubstNodeTransform* node, u32 i) {
    if (i < node->mNode->mRefCountA) {
        return node->mChildren[i];
    }
    return 0;
}

static inline f32 WrapAngle(f32 a) {
    while (a < 0.0f) {
        a += 6.2831855f;
    }
    while (a > 6.2831855f) {
        a -= 6.2831855f;
    }
    return a;
}

// Poses an attached model's first child node.
static inline void PoseChild(TFHSubstNodeTransform* root, const f32* pose) {
    TFHSubstNodeTransform* node = Child(root, 0);
    node->mPos.x = pose[0];
    node->mPos.y = pose[1];
    node->mPos.z = pose[2];
    node->mRot.x = pose[3];
    node->mRot.y = pose[4];
    node->mRot.z = pose[5];
    node->mRot.x = WrapAngle(node->mRot.x);
    node->mRot.y = WrapAngle(node->mRot.y);
    node->mRot.z = WrapAngle(node->mRot.z);
    node->mScale.x = pose[6];
    node->mScale.y = pose[6];
    node->mScale.z = pose[6];
}

AppearanceCPlayer::AppearanceCPlayer(CCreature* owner) : AppearanceCCreature(owner) {
    mEffect = 0;
    mWeaponShow = 0;
    mShieldShow = 0;
    mWeaponVisible = 0;
    mShieldVisible = 1;
    mTrailReset = 1;
    mBlink = 0;
    mHeldKind = 0xFF;
    mHeld = 0;
    for (int i = 0; i < 2; i++) {
        mSlotTimers[i] = 1;
        mSlotItems[i] = 0;
        mSlotModels[i] = 0;
    }
    for (int i = 0; i < 4; i++) {
        mMotionModels[i] = 0;
    }
    mFlash = 0;
    mFlashFrame = 0;
}

AppearanceCPlayer::~AppearanceCPlayer() {
    for (u32 i = 0; i < 2; i++) {
        if (mSlotModels[i]) {
            DestroyInstance(mSlotModels[i]);
            mSlotModels[i] = 0;
        }
    }
    for (u32 i = 0; i < 4; i++) {
        if (mMotionModels[i]) {
            DestroyInstance(mMotionModels[i]);
            mMotionModels[i] = 0;
        }
    }
    if (mEffect) {
        DestroyInstance(mEffect);
        mEffect = 0;
    }
    if (mHeld) {
        DestroyInstance(mHeld);
        mHeld = 0;
    }
}

void* AppearanceCPlayer::operator new(unsigned long size) {
    return sCells.Alloc(size);
}

void AppearanceCPlayer::operator delete(void* p) {
    CellArray& cells = sCells;
    cells.Free(cells.IndexOf(p));
}

void AppearanceCPlayer::InitPool() {
#ifdef MODULE_ALONE
    sCells.Create(2, sizeof(AppearanceCPlayer), 18, (int)"AppearanceCPlayer");
#else
    sCells.Create(2, sizeof(AppearanceCPlayer), 35, (int)"AppearanceCPlayer");
#endif
}

void AppearanceCPlayer::ReleasePool() {
    sCells.Release();
}

void AppearanceCPlayer::V14() {
    AppearanceCCreature::V14();
    if (mMode == 0) {
        UpdateSlotTimers();
        UpdateVisibility();
    }
    if (mMode != 2 && mHeld) {
        static const TrailPoint kHeldOffset = {0.0f, 3.0f, 50.0f};
        TrailPoint pos = kHeldOffset;
        Mtx m;
        Root(mSkeleton)->CalcWorldMatrix(m);
        PSMTXMultVec(m, &pos, &pos);
        TFHSubstNodeTransform* held = Root(mHeld);
        held->mPos.x = pos.x;
        held->mPos.y = pos.y;
        held->mPos.z = pos.z;
        Root(mHeld)->mVisible = 0;
    }
    UpdateFlash();
}

void AppearanceCPlayer::UpdateAll() {
    for (TCellIterator<AppearanceCPlayer> it(&sCells); !it.IsEnd(); it.Next()) {
        it.Get()->V18();
    }
}

void AppearanceCPlayer::V18() {
    AppearanceCCreature::V18();
    if (mMode != 2) {
        bool shown;
        bool hidden = false;
        if (m50 == 5 && !CanSeeHidden(gLocalPlayer)) {
            hidden = true;
        }
        shown = false;
        if (mShadowOn2 && IsDrawn(mOwner)) {
            shown = true;
        }
        if (mSlotModels[0]) {
            Root(mSlotModels[0])->mVisible = mWeaponVisible && shown && !hidden;
        }
        if (mSlotModels[1]) {
            Root(mSlotModels[1])->mVisible = mShieldVisible && shown && !hidden;
        }
        for (int i = 0; i < 4; i++) {
            if (mMotionModels[i]) {
                TFHSubstNodeTransform* root = Root(mMotionModels[i]);
                root->mVisible = shown && !hidden;
            }
        }
    }
    UpdateTint();
    UpdateTrail();
}

// A weapon's pose on a player kind, by the weapon's kind.
static inline const f32* WeaponPose(int kind, int weaponKind) {
    switch (weaponKind) {
    case 5:
        return (const f32*)&gItemPoses[kind][1];
    case 0x10:
        return (const f32*)&gItemPoses[kind][2];
    case 0xC:
        return (const f32*)&gItemPoses[kind][4];
    default:
        return (const f32*)&gItemPoses[kind][0];
    }
}

void AppearanceCPlayer::LoadSlot(int item) {
    if (mMode == 2) {
        while (true) {
        }
    }
    int slot = ItemSubtype(item);
    if (slot == 2) {
        return;
    }
    if (mSlotModels[slot]) {
        while (true) {
        }
    }
    int anim = gItemModels[item - 1].mAnim;
    mSlotItems[slot] = item;
    u32 model = gItemModels[item - 1].mModel;
    switch (slot) {
    case 0:
        mSlotModels[slot] = CreateModuleInstance(model, mSlotBuffers[0], 0x1400, 4);
        if (!mSlotModels[slot]) {
            while (true) {
            }
        }
        break;
    case 1:
        mSlotModels[slot] = CreateModuleInstance(model, mSlotBuffers[1], 0x1400, 4);
        if (!mSlotModels[slot]) {
            while (true) {
            }
        }
        break;
    default:
        while (true) {
        }
    }
    AddToDrawList(mSlotModels[slot]);
    fn_8003A934(mSlotModels[slot], anim);
    ResolveSubstanceRefs(mSlotModels[slot], mSkeleton, 0x80000003);
    int kind = gCreatureKindTable[mKind];
    const f32* pose;
    switch (slot) {
    case 0:
        pose = WeaponPose(kind, gItemTable[item - 1].mWeaponKind);
        break;
    case 1:
        pose = (const f32*)&gItemPoses[kind][3];
        break;
    }
    PoseChild(Root(mSlotModels[slot]), pose);
}

void AppearanceCPlayer::FreeSlot(int slot) {
    if (slot != 2 && mSlotModels[slot]) {
        mSlotItems[slot] = 0;
        DestroyInstance(mSlotModels[slot]);
        mSlotModels[slot] = 0;
    }
}

void AppearanceCPlayer::SetSlotTimer(int slot, s16 frames) {
    if (slot != 2) {
        mSlotTimers[slot] = frames;
        if (mSlotTimers[slot] == 0) {
            RefreshSlot(slot);
        }
    }
}

void AppearanceCPlayer::UpdateSlotTimers() {
    for (u8 i = 0; i < 2; i++) {
        if (mSlotTimers[i] > 0) {
            if (--mSlotTimers[i] == 0) {
                RefreshSlot(i);
            }
        }
    }
}

void AppearanceCPlayer::RefreshSlot(int slot) {
    int item;
    if (mOwner->GetWeapon()) {
        item = ((u16*)mOwner->GetWeapon())[slot];
    } else {
        return;
    }
    if (mSlotItems[slot] != item) {
        if (item != 0) {
            if (mSlotItems[slot] != 0) {
                FreeSlot(slot);
            }
            LoadSlot(item);
        } else {
            FreeSlot(slot);
        }
    }
}

void AppearanceCPlayer::SetWeaponShow(int show) {
    if (show >= 3) {
        while (true) {
        }
    }
    mWeaponShow = show;
}

void AppearanceCPlayer::SetShieldShow(int show) {
    mShieldShow = show;
}

// Only players have a trail; the motion states call these on any model.
void Appearance::EffectOn() {
    AppearanceCPlayer* self = (AppearanceCPlayer*)this;
    if (self->mEffect) {
        DestroyInstance(self->mEffect);
        self->mEffect = 0;
    }
    if (!self->mSlotModels[0]) {
        return;
    }
    u32 index = self->mSlotItems[0] - 1;
    if (index >= 0x35) {
        while (true) {
        }
    }
    const WeaponTrail* trail = &gWeaponTrails[index];
    u32 id;
    if (trail->mKind == 0) {
        return;
    }
    switch (trail->mKind) {
    case 1:
        id = 0x70000003;
        break;
    case 2:
        id = 0x70000002;
        break;
    case 3:
        id = 0x70000001;
        break;
    }
    self->mEffect = CreateModuleInstance(id, 0, 0, 4);
    if (self->mEffect) {
        AddToDrawList(self->mEffect);
        TintSubstanceMaterials(self->mEffect, &trail->mColor);
    }
}

void Appearance::EffectOff() {
    AppearanceCPlayer* self = (AppearanceCPlayer*)this;
    if (self->mEffect) {
        DestroyInstance(self->mEffect);
        self->mEffect = 0;
    }
}

void AppearanceCPlayer::UpdateVisibility() {
    switch (mWeaponShow) {
    case 0:
        mWeaponVisible = mOwner->CanGuard();
        break;
    case 1:
        mWeaponVisible = 1;
        break;
    case 2:
        mWeaponVisible = 0;
        break;
    }
    switch (mShieldShow) {
    case 0:
        mShieldVisible = 1;
        break;
    case 1:
        mShieldVisible = 0;
        break;
    }
    if (mKind == 6 && (u8)mPose48 == 7) {
        mWeaponVisible = 0;
        mShieldVisible = 0;
    }
}

// The trail strip's geometry node: its vertex count and vertices.
struct TrailGeometryDef {
    u8 unk0[0x3C];
    u16 mVertexCount;
};
struct TrailGeometry {
    u8 unk0[0xC];
    TrailGeometryDef* mDef;
    u8 unk10[0x10];
    AppearanceCPlayer::TrailPoint* mVertices;
};

void AppearanceCPlayer::UpdateTrail() {
    TFHModelSubstance* weapon = mSlotModels[0];
    if (!mEffect || !weapon || !Root(weapon)->mVisible) {
        mTrailReset = 1;
        if (mEffect) {
            Root(mEffect)->mVisible = 0;
        }
        return;
    }
    TFHSubstNodeTransform* root = Root(mSkeleton);
    Mtx tipMtx;
    Mtx baseMtx;
    SubstanceNodeWorldMatrix(weapon, 2, tipMtx);
    SubstanceNodeWorldMatrix(weapon, 1, baseMtx);
    TrailPoint tip;
    TrailPoint base;
    tip.z = tipMtx[2][3] - root->mPos.z;
    tip.y = tipMtx[1][3] - root->mPos.y;
    tip.x = tipMtx[0][3] - root->mPos.x;
    base.x = baseMtx[0][3] - root->mPos.x;
    base.y = baseMtx[1][3] - root->mPos.y;
    base.z = baseMtx[2][3] - root->mPos.z;
    if (mTrailReset) {
        mTrailReset = 0;
        for (int i = 0; i < 8; i++) {
            mTrailTip[i] = tip;
            mTrailBase[i] = base;
        }
    } else {
        for (int i = 6; i >= 0; i--) {
            mTrailBase[i + 1] = mTrailBase[i];
            mTrailTip[i + 1] = mTrailTip[i];
        }
        mTrailTip[0] = tip;
        mTrailBase[0] = base;
    }
    TrailPoint* vertices = ((TrailGeometry*)mEffect->GetNode(1))->mVertices;
    for (u32 seg = 0; seg < 8; seg++) {
        f32 t = 0.0f;
        for (u32 k = 0; k < 4; k++) {
            int prev = (int)seg - 1 > 0 ? (int)seg - 1 : 0;
            int next = (int)seg + 1 >= 8 ? 8 : (int)seg + 1;
            int next2 = (int)seg + 2 >= 8 ? 8 : (int)seg + 2;
            fn_800091C0(&mTrailTip[prev], &mTrailTip[seg], &mTrailTip[next], &mTrailTip[next2],
                        &vertices[(k + seg * 4) * 2], t);
            fn_800091C0(&mTrailBase[prev], &mTrailBase[seg], &mTrailBase[next], &mTrailBase[next2],
                        &vertices[(k + seg * 4) * 2 + 1], t);
            t += 0.25f;
        }
    }
    TrailGeometry* geometry = (TrailGeometry*)mEffect->GetNode(1);
    DCStoreRangeNoSync(geometry->mVertices, geometry->mDef->mVertexCount * 0xC);
    TFHSubstNodeTransform* effect = Root(mEffect);
    effect->mPos.x = root->mPos.x;
    effect->mPos.y = root->mPos.y;
    effect->mPos.z = root->mPos.z;
    Root(mEffect)->mVisible = 1;
}

void AppearanceCPlayer::UpdateTint() {
    TFHModelSubstance* weapon = mSlotModels[0];
    if (!weapon || !Root(weapon)->mVisible) {
        return;
    }
    if (!mOwner->GetCharge()) {
        while (true) {
        }
    }
    static const TintColor kDefaultTint = {0xFF, 0xFF, 0xFF, 0x00};
    TintColor color = kDefaultTint;
    for (u32 i = 0; i < 2; i++) {
        if (kTints[i].mItem == mOwner->GetWeapon()->mItem) {
            color.r = kTints[i].mColor[0];
            color.g = kTints[i].mColor[1];
            color.b = kTints[i].mColor[2];
            color.a = kTints[i].mColor[3];
            break;
        }
    }
    int charge = *mOwner->GetCharge();
    f32 glow = 0.0f;
    if (charge > 0) {
        int a = labs(mBlink - 10);
        f32 d = a;
        glow = 1.0f - d / 10.0f;
        mBlink++;
        if (mBlink >= 20) {
            mBlink = 0;
        }
    } else {
        mBlink = 0;
    }
    color.a = 200.0f * glow;
    fn_8003A888(weapon, 1);
    TintSubstanceMaterials(weapon, (const Color*)&color);
}

void AppearanceCPlayer::SetMotionModel(int slot, int motion) {
    if (mMotionModels[slot]) {
        DestroyInstance(mMotionModels[slot]);
        mMotionModels[slot] = 0;
    }
    if (motion == 0xFF) {
        return;
    }
    const PlayerMotionInfo* info = GetPlayerMotion(motion);
    mMotionModels[slot] = CreateModuleInstance(info->mModel, mMotionBuffers[slot], 0x1400, 4);
    if (!mMotionModels[slot]) {
        return;
    }
    AddToDrawList(mMotionModels[slot]);
    ResolveSubstanceRefs(mMotionModels[slot], mSkeleton, 0x80000003);
    const PlayerMotionPose* pose = GetPlayerMotionPose(motion, mKind);
    TFHModelSubstance* model = mMotionModels[slot];
    TFHSubstNodeTransform* root = Root(model);
    TFHSubstNodeTransform* node = Child(root, 0);
    fn_8003A934(model, info->mAnim);
    node->mPos.x = pose->mValues[0];
    node->mPos.y = pose->mValues[1];
    node->mPos.z = pose->mValues[2];
    node->mRot.x = pose->mValues[3];
    node->mRot.y = pose->mValues[4];
    node->mRot.z = pose->mValues[5];
    node->mRot.x = WrapAngle(node->mRot.x);
    node->mRot.y = WrapAngle(node->mRot.y);
    node->mRot.z = WrapAngle(node->mRot.z);
    node->mScale.z = node->mScale.y = node->mScale.x = pose->mValues[6];
}

void AppearanceCPlayer::Hold(u8 which) {
    if (mMode == 2) {
        while (true) {
        }
    }
    TFHSubstNodeTransform* hand;
    int anim;
    switch (which) {
    case 1:
        hand = (TFHSubstNodeTransform*)mSkeleton->Bone(7);
        anim = 4;
        break;
    case 0:
        hand = (TFHSubstNodeTransform*)mSkeleton->Bone(8);
        anim = 5;
        break;
    default:
        while (true) {
        }
    }
    mHeld = CreateModuleInstance(0x70000009, mHeldBuffer, 0x400, 4);
    AddToDrawList(mHeld);
    mHeldKind = which;
    BindSubstanceNodes(mSkeleton, 0x80000000, anim, Root(mHeld));
    hand->SetAnimated(0);
    hand->ResetPose();
}

void AppearanceCPlayer::Release() {
    if (mMode == 2) {
        while (true) {
        }
    }
    TFHSubstNodeTransform* hand;
    int anim;
    switch (mHeldKind) {
    case 1:
        hand = (TFHSubstNodeTransform*)mSkeleton->Bone(7);
        anim = 4;
        break;
    case 0:
        hand = (TFHSubstNodeTransform*)mSkeleton->Bone(8);
        anim = 5;
        break;
    default:
        return;
    }
    BindSubstanceNodes(mSkeleton, 0x80000000, anim, 0);
    hand->SetAnimated(1);
    hand->ResetPose();
    mHeldKind = 0xFF;
    if (mHeld) {
        DestroyInstance(mHeld);
        mHeld = 0;
    }
}

void AppearanceCPlayer::StartFlash(int) {
    mFlash = 1;
    mFlashFrame = 0;
}

void AppearanceCPlayer::UpdateFlash() {
    static const s8 kFlashPattern[60] = {
        1, 0, 0, 0, 0, 0, 1, 0, 0, 0, 0, 0, 1, 0, 0, 0, 0, 0, 1, 0, 0, 0, 0, 1, 0, 0, 0, 1, 0, 0, 1, 0, 1, 0, 1, 1, 0, 1, 1, 1, 0, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1,
    };
    if (!mFlash) {
        return;
    }
    if (mFlashFrame < 0) {
        while (true) {
        }
    }
    if (mFlashFrame >= 60) {
        while (true) {
        }
    }
    mKind = 0x11;
    int model = mOwner->unk2;
    if (model == 0x12) {
        if (kFlashPattern[mFlashFrame]) {
            mKind = 0x12;
        }
    } else if (!kFlashPattern[mFlashFrame]) {
        mKind = 0x12;
    }
    fn_8003A418(mSkeleton, gModelVariants[mKind]);
    mSkeleton->mLength = gModelInfo[mKind].mLength;
    mFlashFrame++;
    if (mFlashFrame >= 60) {
        mFlash = 0;
    }
}
