#ifndef GAME_MAIN_TFHNODE_H
#define GAME_MAIN_TFHNODE_H

#include "game/main/TFHFCurve.h"

class TFHModelSubstance;

// A plain RGBA color (like GXColor). Unlike Color it has no constructors,
// so mwcc copies it as one word.
struct TFHColor {
    u8 r, g, b, a;
};

// TFH scene-graph nodes. Class names come from their RTTI; method and member
// names are guesses. TFHNode's key function is Load (unk_8003B73C), which
// therefore owns its vtable.
class TFHNode : public TFHBase {
public:
    static void operator delete(void*) {
        while (true) {}
    }

    TFHNode() : mId(0xFFFFFFFF), mType(9) {}
    virtual ~TFHNode() {}
    virtual void Load(DataStream* stream, u32* heap);
    virtual void CalcInstanceSize(u32* heap) = 0;
    // Builds the node's TFHSubstNode in the instance heap (0 on failure).
    virtual void* CreateInstance(u32* heap, TFHModelSubstance* owner) = 0;

    static void CalcSize(u32* size, DataStream* stream);

    /* 0x4 */ u32 mId;
    /* 0x8 */ u8 mType;
};

// A node holding the f-curves that animate one object.
class TFHNodeAnimation : public TFHNode {
public:
    TFHNodeAnimation();
    virtual ~TFHNodeAnimation();
    virtual void Load(DataStream* stream, u32* heap);
    virtual void CalcInstanceSize(u32* heap);
    virtual void* CreateInstance(u32* heap, TFHModelSubstance* owner);

    static void CalcSize(u32* size, DataStream* stream);

    /* 0x0C */ u32 mCurveCount;
    /* 0x10 */ TFHFCurve** mCurves;
    /* 0x14 */ f32 mEndTime; // the latest end time of the curves
};

// Constraint nodes: a TFHNode type 1 whose subclasses reference the object
// they constrain to. It has no key function; the kept copies of its weak
// vtable and Load are in unk_8003AC5C.
class TFHNodeConstraint : public TFHNode {
public:
    TFHNodeConstraint() {
        mType = 1;
    }
    virtual void Load(DataStream* stream, u32* heap) {
        TFHNode::Load(stream, heap);
    }
};

#define TFH_NODE_CONSTRAINT(name)                                         \
    class name : public TFHNodeConstraint {                               \
    public:                                                               \
        virtual void Load(DataStream* stream, u32* heap);                 \
        virtual void CalcInstanceSize(u32* heap);                         \
        virtual void* CreateInstance(u32* heap, TFHModelSubstance* owner); \
        static void CalcSize(u32* size, DataStream* stream);              \
                                                                          \
        /* 0x0C */ TFHReference mTarget;                                  \
    };

TFH_NODE_CONSTRAINT(TFHNodeConstraintChild)
TFH_NODE_CONSTRAINT(TFHNodeConstraintOrient)
TFH_NODE_CONSTRAINT(TFHNodeConstraintPoint)
TFH_NODE_CONSTRAINT(TFHNodeConstraintScale)

// The aim constraint also stores two words (axes?).
class TFHNodeConstraintAim : public TFHNodeConstraint {
public:
    virtual void Load(DataStream* stream, u32* heap);
    virtual void CalcInstanceSize(u32* heap);
    virtual void* CreateInstance(u32* heap, TFHModelSubstance* owner);
    static void CalcSize(u32* size, DataStream* stream);

    /* 0x0C */ TFHReference mTarget;
    /* 0x18 */ u32 m18;
    /* 0x1C */ u32 m1C;
};

// Material nodes: TFHNode type 5 with a word and a color (white on load).
class TFHNodeMaterial : public TFHNode {
public:
    TFHNodeMaterial() {
        mType = 5;
    }
    virtual void Load(DataStream* stream, u32* heap);

    static void CalcSize(u32* size, DataStream* stream);

    /* 0x0C */ u32 m0C;
    /* 0x10 */ Color mColor;
};

// Placeholder layouts below: only the sizes (which TFHModule::Load and
// CalcSize allocate) and the constructors are known so far.
#define TFH_NODE_METHODS                                                  \
    virtual void Load(DataStream* stream, u32* heap);                     \
    virtual void CalcInstanceSize(u32* heap);                             \
    virtual void* CreateInstance(u32* heap, TFHModelSubstance* owner);    \
    static void CalcSize(u32* size, DataStream* stream);

class TFHNodeMaterialStandard : public TFHNodeMaterial {
public:
    TFHNodeMaterialStandard();
    virtual ~TFHNodeMaterialStandard();
    TFH_NODE_METHODS

    /* 0x14 */ u8 _14[0x48 - 0x14];
};

class TFHNodeMaterialEx : public TFHNodeMaterial {
public:
    TFH_NODE_METHODS

    /* 0x14 */ u8 _14[0x34 - 0x14];
};

// Object nodes (camera, lights, polygon meshes); Load is in unk_8003AC5C.
class TFHNodeObject : public TFHNode {
public:
    virtual void Load(DataStream* stream, u32* heap);
};

class TFHNodeObjectCamera : public TFHNodeObject {
public:
    TFHNodeObjectCamera();
    TFH_NODE_METHODS

    /* 0x0C */ f32 m0C; // three camera parameters (fov, near, far?)
    /* 0x10 */ f32 m10;
    /* 0x14 */ f32 m14;
};

class TFHNodeObjectLight : public TFHNodeObject {
public:
    TFHNodeObjectLight();
    virtual void Load(DataStream* stream, u32* heap);
    static void CalcSize(u32* size, DataStream* stream);

    /* 0x0C */ TFHColor mColor;
};

class TFHNodeObjectLightAmbient : public TFHNodeObjectLight {
public:
    virtual void Load(DataStream* stream, u32* heap) {
        TFHNodeObjectLight::Load(stream, heap);
    }
    virtual void CalcInstanceSize(u32* heap);
    virtual void* CreateInstance(u32* heap, TFHModelSubstance* owner);
};

class TFHNodeObjectLightPoint : public TFHNodeObjectLight {
public:
    TFH_NODE_METHODS

    /* 0x10 */ u32 m10;
    /* 0x14 */ f32 m14; // overwritten with 20.0f after loading
    /* 0x18 */ u32 m18;
    /* 0x1C */ u32 m1C;
    /* 0x20 */ f32 m20;
};

class TFHNodeObjectPolygon : public TFHNodeObject {
public:
    TFHNodeObjectPolygon();
    TFH_NODE_METHODS

    /* 0x0C */ u8 _0C[0x58 - 0xC];
};

class TFHNodeTexture : public TFHNode {
public:
    TFHNodeTexture();
    TFH_NODE_METHODS

    /* 0x0C */ u8 _0C[0x4C - 0xC];
};

class TFHNodeTransform : public TFHNode {
public:
    TFHNodeTransform();
    virtual ~TFHNodeTransform();
    TFH_NODE_METHODS

    /* 0x0C */ u8 _0C[0x54 - 0xC];
};

class TFHNodeTransformJoint : public TFHNodeTransform {
public:
    TFH_NODE_METHODS

    /* 0x54 */ u8 _54[0xB4 - 0x54];
};

// A module: the node list of one model file.
class TFHModule : public TFHBase {
public:
    static void operator delete(void*) {
        while (true) {}
    }

    virtual ~TFHModule();
    void Load(DataStream* stream, u32* heap);
    static void CalcSize(u32* size, DataStream* stream);

    /* 0x4 */ u32 mId;
    /* 0x8 */ u32 mCount;
    /* 0xC */ TFHNode** mNodes;
};

#endif
