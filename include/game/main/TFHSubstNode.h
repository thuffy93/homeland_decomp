#ifndef GAME_MAIN_TFHSUBSTNODE_H
#define GAME_MAIN_TFHSUBSTNODE_H

#include "game/main/TFHNode.h"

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

class TFHSubstNodeConstraint : public TFHSubstNodeModel {
public:
    TFHSubstNodeConstraint(TFHModelSubstance* owner) : TFHSubstNodeModel(owner) {}
    virtual ~TFHSubstNodeConstraint() {}
    virtual void Vfunc28() = 0;
    virtual void Vfunc2C() = 0;
    virtual void Vfunc30() = 0;
};

// One per TFHNodeConstraint* class (unk_80043010 .. unk_800442F8).
#define TFH_SUBST_NODE_CONSTRAINT(name, node)                              \
    class name : public TFHSubstNodeConstraint {                           \
    public:                                                                \
        name(node* n, u32* heap, TFHModelSubstance* owner);                \
        virtual u32 GetId();                                               \
        virtual void Update();                                             \
        virtual void Vfunc28();                                            \
        virtual void Vfunc2C();                                            \
        virtual void Vfunc30();                                            \
                                                                           \
        /* 0x0C */ node* mNode;                                            \
        /* 0x10 */ void* mTarget;                                          \
    };

TFH_SUBST_NODE_CONSTRAINT(TFHSubstNodeConstraintAim, TFHNodeConstraintAim)
TFH_SUBST_NODE_CONSTRAINT(TFHSubstNodeConstraintChild, TFHNodeConstraintChild)
TFH_SUBST_NODE_CONSTRAINT(TFHSubstNodeConstraintOrient, TFHNodeConstraintOrient)
TFH_SUBST_NODE_CONSTRAINT(TFHSubstNodeConstraintPoint, TFHNodeConstraintPoint)
TFH_SUBST_NODE_CONSTRAINT(TFHSubstNodeConstraintScale, TFHNodeConstraintScale)

// Substances of the object nodes. Placeholder layouts.
class TFHSubstNodeObjectCamera : public TFHSubstNodeModel {
public:
    TFHSubstNodeObjectCamera(TFHNodeObjectCamera* node, u32* heap, TFHModelSubstance* owner);
    virtual ~TFHSubstNodeObjectCamera();
    virtual u32 GetId();
    virtual void Update();

    /* 0x0C */ u8 _0C[0x30 - 0xC];
};

class TFHSubstNodeObject : public TFHSubstNodeModel {
public:
    TFHSubstNodeObject(TFHModelSubstance* owner) : TFHSubstNodeModel(owner) {}
    virtual ~TFHSubstNodeObject() {}
    virtual void Vfunc28() {}
    virtual void Vfunc2C() {}
    virtual int Vfunc30() {
        return 0;
    }
};

class TFHSubstNodeObjectLight : public TFHSubstNodeObject {
public:
    TFHSubstNodeObjectLight(TFHModelSubstance* owner, TFHColor color, u8 kind)
        : TFHSubstNodeObject(owner), mColor(color), mKind(kind) {}
    virtual ~TFHSubstNodeObjectLight() {}
    virtual void Vfunc34() = 0;
    virtual int Vfunc38() {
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
    virtual int Vfunc30();
    virtual void Vfunc34();

    /* 0x14 */ TFHNodeObjectLightAmbient* mNode;
};

class TFHSubstNodeObjectLightPoint : public TFHSubstNodeObjectLight {
public:
    TFHSubstNodeObjectLightPoint(TFHNodeObjectLightPoint* node, u32* heap, TFHModelSubstance* owner);
    virtual u32 GetId();
    virtual void Update();
    virtual int Vfunc30();
    virtual void Vfunc34();

    /* 0x14 */ TFHNodeObjectLightPoint* mNode;
    /* 0x18 */ f32 m18;
};

#endif
