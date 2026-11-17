#ifndef GAME_MAIN_TFHNODE_H
#define GAME_MAIN_TFHNODE_H

#include "game/main/TFHFCurve.h"

class TFHModelSubstance;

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
// they constrain to. Load (unk_8003AC5C) is the key function.
class TFHNodeConstraint : public TFHNode {
public:
    TFHNodeConstraint() {
        mType = 1;
    }
    virtual void Load(DataStream* stream, u32* heap);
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

#endif
