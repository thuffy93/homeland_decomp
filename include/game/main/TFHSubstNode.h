#ifndef GAME_MAIN_TFHSUBSTNODE_H
#define GAME_MAIN_TFHSUBSTNODE_H

#include "game/main/TFHNode.h"

// From dolphin/mtx.h (which drags in the SDK's libc headers).
typedef f32 Mtx[3][4];
typedef f32 (*MtxPtr)[4];
typedef struct {
    f32 x, y, z;
} Vec;
extern "C" {
void PSMTXIdentity(Mtx m);
void PSMTXCopy(const Mtx src, Mtx dst);
void PSMTXConcat(const Mtx a, const Mtx b, Mtx ab);
u32 PSMTXInverse(const Mtx src, Mtx inv);
void PSVECScale(const Vec* src, Vec* dst, f32 scale);
void PSVECNormalize(const Vec* src, Vec* dst);
f32 PSVECMag(const Vec* v);
void PSVECCrossProduct(const Vec* a, const Vec* b, Vec* axb);
}

// TFH "substance" nodes: the per-instance objects a TFHNode creates with
// CreateInstance. Class names come from their RTTI; method and member names
// are guesses. TFHSubstNode has no key function: its vtable and inline
// virtuals are weak, and the kept copies are the first ones (unk_80039F94).
// An explicit binding: the node (id, index) to bind to target (index
// 0xFFFFFFFF: any).
struct TFHSubstLink {
    /* 0x0 */ u32 mId;
    /* 0x4 */ u32 mIndex;
    /* 0x8 */ TFHSubstNode* mTarget;
};

// Whether ref names link's node.
inline bool TFHLinkMatches(const TFHReference& ref, const TFHSubstLink* link) {
    return ref.mId == link->mId && (link->mIndex == 0xFFFFFFFF || ref.mIndex == link->mIndex);
}

class TFHSubstNode : public TFHBase {
public:
    static void operator delete(void*) {
        while (true) {}
    }

    TFHSubstNode() : mFlags(0), mType(9) {}
    virtual ~TFHSubstNode() {}
    virtual u32 GetId() = 0;
    virtual void Update() = 0;
    // Resolve references to nodes of the same model / to an explicit
    // target / to nodes of another model with the given id.
    virtual void Vfunc14(TFHModelSubstance* model) {}
    virtual void Vfunc18(TFHSubstLink* link) {}
    virtual void Vfunc1C(TFHModelSubstance* model, u32 id) {}
    virtual void Vfunc20() {
        Vfunc24();
        mFlags &= ~2;
    }
    virtual void Vfunc24() {}

    // Sets the "set up successfully" flag; defined in TFHSubstNodeReady.h.
    inline void SetReady();
    // Sets the "updated" flag; defined in TFHSubstNodeUpdated.h.
    inline void SetUpdated();

    /* 0x4 */ u8 mFlags; // bit 0: set up successfully
    /* 0x5 */ u8 mType;  // the source node's type
};

// One f-curve bound to the object it animates, with its playback state
// (unk_80042738).
class TFHSubstFCurve : public TFHBase {
public:
    static void operator delete(void*) {
        while (true) {}
    }

    TFHSubstFCurve(TFHFCurve* curve, u32* heap);
    virtual ~TFHSubstFCurve();

    static void CalcSize(u32* size, TFHFCurve* curve);
    int Bind(TFHModelSubstance* model, u32 id);
    int CollectUnbound(u32* count, u32* ids, u32 max);

    void Apply(f32 time) {
        if (mTarget != 0) {
            mCurve->Apply(mTarget, mState, time);
        }
    }

    /* 0x4 */ TFHFCurve* mCurve;
    /* 0x8 */ void* mTarget; // resolved from mCurve->mRef
    /* 0xC */ TFHFCurveState* mState;
};

// Playback of a TFHNodeAnimation (unk_800429F4): one TFHSubstFCurve per
// curve of the node, and a clock that stops or loops at the node's end time.
class TFHSubstNodeAnimation : public TFHSubstNode {
public:
    TFHSubstNodeAnimation(TFHNodeAnimation* node, u32* heap);
    virtual ~TFHSubstNodeAnimation();
    virtual u32 GetId();
    virtual void Update();

    void WrapTime();
    int Bind(TFHModelSubstance* model, u32 id);
    int CollectUnbound(u32* count, u32* ids, u32 max);
    static void CalcSize(u32* size, TFHNodeAnimation* node);

    /* 0x08 */ TFHNodeAnimation* mNode;
    /* 0x0C */ TFHSubstFCurve** mCurves;
    /* 0x10 */ f32 mTime;
    /* 0x14 */ f32 mSpeed;
    /* 0x18 */ bool mLoop;
};

// Substances of the model's scene nodes; mOwner is the model instance.
class TFHSubstNodeModel : public TFHSubstNode {
public:
    TFHSubstNodeModel(TFHModelSubstance* owner) : mOwner(owner) {}
    virtual ~TFHSubstNodeModel() {}

    /* 0x8 */ TFHModelSubstance* mOwner;
};

// The substance of a transform node (unk_80049620). Placeholder layout.
class TFHSubstNodeTransform : public TFHSubstNodeModel {
public:
    TFHSubstNodeTransform(TFHNodeTransform* node, u32* heap, TFHModelSubstance* owner);
    virtual ~TFHSubstNodeTransform();
    virtual u32 GetId();
    virtual void Update();
    static void CalcSize(u32* size, TFHNodeTransform* node);
    void CalcWorldMatrix(MtxPtr out);

    /* 0x0C */ u8 _0C[0x48 - 0xC];
    /* 0x48 */ Mtx mMtx; // local matrix
    /* 0x78 */ u8 _78[0x114 - 0x78];
};

class TFHSubstNodeTransformJoint : public TFHSubstNodeTransform {
public:
    TFHSubstNodeTransformJoint(TFHNodeTransformJoint* node, u32* heap, TFHModelSubstance* owner)
        : TFHSubstNodeTransform(node, heap, owner), mSkinValid(0) {}
    virtual void Update();

    // The skinning matrix, computed on first use each frame (unk_8004AB40).
    void CalcSkinMatrix();
    MtxPtr GetSkinMatrix() {
        if (!mSkinValid) {
            CalcSkinMatrix();
            mSkinValid = 1;
        }
        return mSkinMtx;
    }

    /* 0x114 */ u8 mSkinValid;
    /* 0x118 */ Mtx mSkinMtx;
};

class TFHSubstNodeConstraint : public TFHSubstNodeModel {
public:
    TFHSubstNodeConstraint(TFHModelSubstance* owner) : TFHSubstNodeModel(owner) {}
    virtual ~TFHSubstNodeConstraint() {}
    virtual int Vfunc28() = 0;
    virtual int Vfunc2C() = 0;
    // Applies the constraint to mtx (the target's world matrix if world).
    virtual void Vfunc30(MtxPtr mtx, u8 world) const = 0;
};

// One per TFHNodeConstraint* class (unk_80043010 .. unk_800442F8): the node
// and the transform substance it constrains to.
#define TFH_SUBST_NODE_CONSTRAINT(name, node, v2c, extra)                       \
    class name : public TFHSubstNodeConstraint {                           \
    public:                                                                \
        name(node* n, u32* heap, TFHModelSubstance* owner);                \
        virtual u32 GetId() {                                              \
            return mNode->mId;                                             \
        }                                                                  \
        virtual void Update() {}                                           \
        virtual void Vfunc14(TFHModelSubstance* model);                    \
        virtual void Vfunc18(TFHSubstLink* link);                          \
        virtual void Vfunc1C(TFHModelSubstance* model, u32 id);            \
        virtual int Vfunc28();                                             \
        virtual int Vfunc2C() {                                            \
            v2c                                                            \
        }                                                                  \
        virtual void Vfunc30(MtxPtr mtx, u8 world) const;                      \
                                                                           \
        TFHSubstNodeTransform* GetTarget() const {                             \
            if (mTarget == 0) {                                            \
                while (true) {}                                            \
            }                                                              \
            return mTarget;                                                \
        }                                                                  \
                                                                           \
        extra                                                              \
                                                                           \
        /* 0x0C */ node* mNode;                                            \
        /* 0x10 */ TFHSubstNodeTransform* mTarget;                         \
    };

// The aim constraint's extra member builds the rotation that points axis
// aimAxis along aim, with axis upAxis towards up (axes 3-5: negated 0-2).
TFH_SUBST_NODE_CONSTRAINT(TFHSubstNodeConstraintAim, TFHNodeConstraintAim, int kind = 0; if (mTarget != 0) kind = 2; return kind;,
    void CalcAimMatrix(MtxPtr out, const Vec& aim, const Vec& up, int aimAxis, int upAxis) const;)
TFH_SUBST_NODE_CONSTRAINT(TFHSubstNodeConstraintChild, TFHNodeConstraintChild, int kind = 0; if (mTarget != 0) kind = 4; return kind;, )
TFH_SUBST_NODE_CONSTRAINT(TFHSubstNodeConstraintOrient, TFHNodeConstraintOrient, int kind = 0; if (mTarget != 0) kind = 2; return kind;, )
TFH_SUBST_NODE_CONSTRAINT(TFHSubstNodeConstraintPoint, TFHNodeConstraintPoint, return mTarget != 0 ? 1 : 0;, )
TFH_SUBST_NODE_CONSTRAINT(TFHSubstNodeConstraintScale, TFHNodeConstraintScale, int kind = 0; if (mTarget != 0) kind = 3; return kind;, )


class TFHSubstNodeTexture : public TFHSubstNodeModel {
public:
    TFHSubstNodeTexture(TFHNodeTexture* node, u32* heap, TFHModelSubstance* owner)
        : TFHSubstNodeModel(owner), mNode(node), mImage(0xFFFFFFFF), mPalette(0xFFFFFFFF) {
        mType = mNode->mType;
        SetReady();
    }
    virtual u32 GetId();
    virtual void Update();

    // Loads image `image` with palette `palette` into texture map `map`
    // (unk_80049388); the GX objects are rebuilt only when they change.
    void Load(u32 map, u32 image, u32 palette);

    /* 0x0C */ TFHNodeTexture* mNode;
    /* 0x10 */ GXTexObj mTexObj;
    /* 0x30 */ GXTlutObj mTlutObj;
    /* 0x3C */ u32 mImage;
    /* 0x40 */ u32 mPalette;
};

// Substances of the material nodes. TFHSubstNodeMaterial has no key
// function; the kept copies of its weak vtable, GetId and destructor are in
// unk_8003E6B8. The pure virtuals' signatures are placeholders.
class TFHSubstNodeMaterial : public TFHSubstNodeModel {
public:
    TFHSubstNodeMaterial(TFHModelSubstance* owner) : TFHSubstNodeModel(owner) {}
    // Declared before the destructor: mwcc emits the weak copies in
    // declaration order.
    virtual u32 GetId() {
        return mNode->mId;
    }
    virtual ~TFHSubstNodeMaterial() {}
    virtual void Vfunc28() = 0;
    virtual void Vfunc2C() = 0;
    virtual void Vfunc30() = 0;
    virtual void Vfunc34() = 0;
    virtual void Vfunc38() = 0;
    virtual void Vfunc3C() = 0;
    virtual void Vfunc40() = 0;
    virtual void Vfunc44() = 0;
    virtual void Vfunc48() = 0;
    virtual void Vfunc4C() = 0;
    virtual void Vfunc50() = 0;
    virtual void Vfunc54() = 0;
    virtual void Vfunc58() = 0;
    virtual void Vfunc5C() = 0;

    // The draw pass (0: opaque, 1: translucent), cached (unk_800446DC).
    int GetPass();
    // Sets up GX for drawing with this material (unk_800446DC).
    void Apply();

    /* 0x0C */ TFHNodeMaterial* mNode;
};

// The substance of an extended material (unk_80046844). Placeholder layout.
class TFHSubstNodeMaterialEx : public TFHSubstNodeMaterial {
public:
    TFHSubstNodeMaterialEx(TFHNodeMaterialEx* node, u32* heap, TFHModelSubstance* owner);
    virtual void Update();
    virtual void Vfunc14(TFHModelSubstance* model);
    virtual void Vfunc18(TFHSubstLink* link);
    virtual void Vfunc1C(TFHModelSubstance* model, u32 id);
    virtual void Vfunc24();
    virtual void Vfunc28();
    virtual void Vfunc2C();
    virtual void Vfunc30();
    virtual void Vfunc34();
    virtual void Vfunc38();
    virtual void Vfunc3C();
    virtual void Vfunc40();
    virtual void Vfunc44();
    virtual void Vfunc48();
    virtual void Vfunc4C();
    virtual void Vfunc50();
    virtual void Vfunc54();
    virtual void Vfunc58();
    virtual void Vfunc5C();
    static void CalcSize(u32* size, TFHNodeMaterialEx* node);

    /* 0x10 */ u8 _10[0x34 - 0x10];
};

// Placeholder: the real base is TFHSubstNodeMaterial.
class TFHSubstNodeMaterialStandard : public TFHSubstNodeModel {
public:
    TFHSubstNodeMaterialStandard(TFHNodeMaterialStandard* node, u32* heap, TFHModelSubstance* owner);
    virtual ~TFHSubstNodeMaterialStandard();
    virtual u32 GetId();
    virtual void Update();
    static void CalcSize(u32* size, TFHNodeMaterialStandard* node);

    /* 0x0C */ u8 _0C[0x3C - 0xC];
};

class TFHSubstNodeObject : public TFHSubstNodeModel {
public:
    TFHSubstNodeObject(TFHModelSubstance* owner) : TFHSubstNodeModel(owner) {}
    virtual ~TFHSubstNodeObject() {}
    // The transform node the object hangs from (called by unk_80049620).
    virtual void SetTransform(TFHSubstNodeTransform* transform) {}
    virtual void ClearTransform() {}
    // Called for each object hanging from a drawn transform node.
    virtual int Submit(TFHSubstNodeTransform* transform) {
        return 0;
    }
};

// The substance of a camera (unk_800476E8): it looks down the -Z axis of
// its transform node, or at mTarget if mHasTarget.
class TFHSubstNodeObjectCamera : public TFHSubstNodeObject {
public:
    TFHSubstNodeObjectCamera(TFHNodeObjectCamera* node, u32* heap, TFHModelSubstance* owner);
    virtual ~TFHSubstNodeObjectCamera();
    virtual u32 GetId();
    virtual void Update();
    virtual void SetTransform(TFHSubstNodeTransform* transform);
    virtual void ClearTransform();

    // Sets the renderer's projection and view matrices.
    void Apply();
    // The (normalized) view direction.
    void GetDirection(Vec* out, u8 world);

    /* 0x0C */ TFHNodeObjectCamera* mNode;
    /* 0x10 */ TFHSubstNodeTransform* mTransform;
    /* 0x14 */ int mProjection; // 1: orthographic
    /* 0x18 */ f32 mDistance;   // orthographic: the view plane's distance
    /* 0x1C */ f32 mFov;        // vertical, in radians
    /* 0x20 */ Vec mTarget;
    /* 0x2C */ u8 mHasTarget;
};

class TFHSubstNodeObjectPolygon;

// The instance of one primitive of a polygon mesh (unk_8004ADE4). Its
// destructor, the key function, is in unk_80048174.
class TFHSubstPrimitive : public TFHBase {
public:
    static void operator delete(void*) {
        while (true) {}
    }

    TFHSubstPrimitive(TFHPrimitive* prim, u32* heap);
    virtual ~TFHSubstPrimitive();
    bool IsInPass(int pass, TFHSubstNodeObjectPolygon* mesh);
    void Draw(TFHSubstNodeObjectPolygon* mesh);
    static void CalcSize(u32* size, TFHPrimitive* prim);

    /* 0x4 */ TFHPrimitive* mPrim;
    /* 0x8 */ void* mDList; // a copy in the second heap, if the primitive asks
};

// The substance of a polygon mesh (unk_80048174): the bound materials and
// joints, morphed vertex arrays and the skinning matrices.
class TFHSubstNodeObjectPolygon : public TFHSubstNodeObject {
public:
    TFHSubstNodeObjectPolygon(TFHNodeObjectPolygon* node, u32* heap, TFHModelSubstance* owner);
    virtual ~TFHSubstNodeObjectPolygon();
    virtual u32 GetId();
    virtual void Update();
    virtual void Vfunc14(TFHModelSubstance* model);
    virtual void Vfunc18(TFHSubstLink* link);
    virtual void Vfunc1C(TFHModelSubstance* model, u32 id);
    virtual void Vfunc24();
    virtual int Submit(TFHSubstNodeTransform* transform);

    bool IsInPass(int pass);
    void Draw(int pass);
    // Loads the skinning matrices of group into matrix slot `slot`.
    void LoadGroupMtx(u32 slot, u16 group);
    static void CalcSize(u32* size, TFHNodeObjectPolygon* node);

    /* 0x0C */ TFHNodeObjectPolygon* mNode;
    /* 0x10 */ TFHSubstNodeMaterial** mMaterials; // from mNode->mRefsA
    /* 0x14 */ TFHSubstNodeTransformJoint** mJoints; // from mNode->mRefsB
    /* 0x18 */ TFHSubstPrimitive** mPrims;
    /* 0x1C */ f32* mMorphWeights;
    /* 0x20 */ TFHVec3* mPositions; // morphed copies in the second heap
    /* 0x24 */ TFHVec3* mNormals;
    /* 0x28 */ Mtx* mGroupMtx; // per group: position and normal matrix
};

class TFHSubstNodeObjectLight : public TFHSubstNodeObject {
public:
    TFHSubstNodeObjectLight(TFHModelSubstance* owner, TFHColor color, u8 kind)
        : TFHSubstNodeObject(owner), mColor(color), mKind(kind) {}
    virtual ~TFHSubstNodeObjectLight() {}
    // Sets up a GX light at transform's position (in view space).
    virtual void InitLightObj(GXLightObj* obj, TFHSubstNodeTransform* transform) = 0;
    // Loads a specular light towards eye as GX light `light`.
    virtual int LoadSpecular(TFHSubstNodeTransform* transform, f32 shininess, u32 light, const Vec* eye) {
        return -1;
    }

    /* 0x0C */ TFHColor mColor;
    /* 0x10 */ u8 mKind; // 3
};

// Methods in unk_80047BB0.
class TFHSubstNodeObjectLightAmbient : public TFHSubstNodeObjectLight {
public:
    TFHSubstNodeObjectLightAmbient(TFHNodeObjectLightAmbient* node, u32* heap, TFHModelSubstance* owner)
        : TFHSubstNodeObjectLight(owner, node->mColor, 3), mNode(node) {
        mType = mNode->mType;
        SetReady();
    }
    virtual u32 GetId();
    virtual void Update();
    virtual int Submit(TFHSubstNodeTransform* transform);
    virtual void InitLightObj(GXLightObj* obj, TFHSubstNodeTransform* transform);

    /* 0x14 */ TFHNodeObjectLightAmbient* mNode;
};

class TFHSubstNodeObjectLightPoint : public TFHSubstNodeObjectLight {
public:
    TFHSubstNodeObjectLightPoint(TFHNodeObjectLightPoint* node, u32* heap, TFHModelSubstance* owner);
    virtual u32 GetId();
    virtual void Update();
    virtual int Submit(TFHSubstNodeTransform* transform);
    virtual void InitLightObj(GXLightObj* obj, TFHSubstNodeTransform* transform);
    virtual int LoadSpecular(TFHSubstNodeTransform* transform, f32 shininess, u32 light, const Vec* eye);

    /* 0x14 */ TFHNodeObjectLightPoint* mNode;
    /* 0x18 */ f32 mCutoff;
};

#endif
