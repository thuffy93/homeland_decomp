#ifndef GAME_MAIN_TFHNODE_H
#define GAME_MAIN_TFHNODE_H

#include "game/main/TFHFCurve.h"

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
    virtual void* CreateInstance(u32* heap) = 0;
    virtual void Vfunc18() = 0;

    static void CalcSize(u32* size, DataStream* stream);

    /* 0x4 */ u32 mId;
    /* 0x8 */ u8 mType;
};

class TFHNodeAnimation;

// Per-instance playback state of a TFHNodeAnimation (0x1C bytes, built in
// unk_800429F4). Placeholder: only what TFHNodeAnimation uses is declared.
class TFHAnimInstance : public TFHBase {
public:
    TFHAnimInstance(TFHNodeAnimation* node, u32* heap);
    virtual ~TFHAnimInstance();

    static void CalcSize(u32* heap, TFHNodeAnimation* node);

    /* 0x4 */ u8 mFlags; // bit 0: set up successfully
    /* 0x5 */ u8 _05[0x1C - 0x5];
};

// A node holding the f-curves that animate one object.
class TFHNodeAnimation : public TFHNode {
public:
    TFHNodeAnimation();
    virtual ~TFHNodeAnimation();
    virtual void Load(DataStream* stream, u32* heap);
    virtual void CalcInstanceSize(u32* heap);
    virtual void* CreateInstance(u32* heap);

    static void CalcSize(u32* size, DataStream* stream);

    /* 0x0C */ u32 mCurveCount;
    /* 0x10 */ TFHFCurve** mCurves;
    /* 0x14 */ f32 mEndTime; // the latest end time of the curves
};

#endif
