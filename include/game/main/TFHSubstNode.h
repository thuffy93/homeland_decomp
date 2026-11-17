#ifndef GAME_MAIN_TFHSUBSTNODE_H
#define GAME_MAIN_TFHSUBSTNODE_H

#include "game/main/TFHNode.h"

// TFH "substance" nodes: the per-instance objects a TFHNode creates with
// CreateInstance. Class names come from their RTTI; method and member names
// are guesses. TFHSubstNode's out-of-line virtuals are in unk_80039F94,
// which owns its vtable.
class TFHSubstNode : public TFHBase {
public:
    static void operator delete(void*) {
        while (true) {}
    }

    TFHSubstNode() : mFlags(0), mType(9) {}
    virtual ~TFHSubstNode() {}
    virtual u32 GetId() = 0;
    virtual void Update() = 0;
    virtual void Vfunc14(void* owner);
    virtual void Vfunc18(void* arg);
    virtual void Vfunc1C(void* arg, u32 id);
    virtual void Vfunc20();
    virtual void Vfunc24();

    // Shared "set up successfully" flag. It is a real one-byte object in
    // .sdata2 (first emitted in unk_8003F5BC), so mwcc reloads it every time.
    void SetReady() {
        static const u8 ready = 1;
        mFlags |= ready;
    }

    /* 0x4 */ u8 mFlags; // bit 0: set up successfully
    /* 0x5 */ u8 mType;  // the source node's type
};

struct TFHRef;
struct TFHRefTable;
extern "C" void* fn_80042580(TFHRef* ref, TFHRefTable* table, u32 id);

// One f-curve bound to the object it animates, with its playback state
// (unk_80042738).
class TFHSubstFCurve : public TFHBase {
public:
    static void operator delete(void*) {
        while (true) {}
    }

    TFHSubstFCurve(TFHFCurve* curve, u32* heap);
    virtual ~TFHSubstFCurve() {}

    static void CalcSize(u32* size, TFHFCurve* curve);
    int Bind(TFHRefTable* table, u32 id);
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
    int Bind(TFHRefTable* table, u32 id);
    int CollectUnbound(u32* count, u32* ids, u32 max);
    static void CalcSize(u32* size, TFHNodeAnimation* node);

    /* 0x08 */ TFHNodeAnimation* mNode;
    /* 0x0C */ TFHSubstFCurve** mCurves;
    /* 0x10 */ f32 mTime;
    /* 0x14 */ f32 mSpeed;
    /* 0x18 */ bool mLoop;
};

#endif
