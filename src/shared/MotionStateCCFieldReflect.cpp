// Field reflect (alone and client): a creature standing in a reflecting
// field turns an attack back. It runs beside the motion states
// (creature+0x3B0) from a per-creature pool; at the reflect frame the
// field shows and, by field kind, a message, effect and sound play.
// NONMATCHING (client): every function is exact, but the client link needs
// EffectCCrFieldReflectSingle's destructor to be a strong copy in its own file: the
// weak copy emitted here comes first in the client's link order and replaces it.
// Declaring that destructor in Effect.h and defining it there links (5/5 SHA-1).
#include "game/StateCC.h"
#include "game/Effect.h"
#include "game/main/CellArray.h"

void PlaySoundAt(int sound, const Vec3& pos, int volume, int delay); // placeholder name
extern "C" CCreature* fn_8001983C(void* objects, u16 id);            // object by ID (main.dol)
extern "C" void* PlacementAlloc(u32 size, void* buffer, u32 bufferSize); // placement allocation (main.dol)
extern CellArray gObjectTable;
int TotalAbsorbed(const ActionTargetList* targets); // MotionStateCCSpellAbsorb.cpp

extern const char* const gMsgFieldReflectEnd; // placeholder names
extern const char* const gMsgFieldReflect13;
extern const char* const gMsgFieldReflect14;
extern const char* const gMsgFieldReflect15;
extern const char* const gMsgFieldReflect16;

inline void* operator new(u32 size, void* p) {
    return p;
}

static const ActionParam sParam = {3, 0};
static const EffectSpec sSpec15 = {0x681, 0, 0, 1.0f, 0, 1, 1, 0, 0, 1};
static const EffectSpec sSpec16 = {0x682, 0, 0, 1.0f, 0, 1, 1, 0, 0, 1};

class MotionStateCCFieldReflect : public MotionStateCCreature {
public:
    MotionStateCCFieldReflect(CCreature* owner, int kind, int technique, CCreature* caster, s8 show,
                              const ActionTargetList* targets);
    virtual void Update(CCreature* owner);
    virtual void Enter(CCreature* owner);
    virtual void Exit(CCreature* owner);
    virtual int GetId();
    static void Start(CCreature* owner, int technique, CCreature* caster, s8 show, ActionTargetList* targets);
    static int Delay(CCreature* owner, CCreature* target);
    static s16 HitFrame(CCreature* target, CCreature* caster, u32 technique);
    static int ReflectFrame(s16 hit);
    static void Reflect(CCreature* owner, u16 source, int kind, int delay);

    /* 0x04 */ int mKind;
    /* 0x08 */ int mTechnique;
    /* 0x0C */ u16 mCaster;
    /* 0x0E */ u16 mSource; // 0xFFFF: none
    /* 0x10 */ s16 mFrame;
    /* 0x14 */ int mAbsorbed;
    /* 0x18 */ s16 mHitFrame;
    /* 0x1A */ s8 mShow;
};

// One slot per creature (65 in client, 48 in alone).
#ifdef MODULE_ALONE
static u32 sPool[48][7];
#else
static u32 sPool[65][7];
#endif

MotionStateCCFieldReflect::MotionStateCCFieldReflect(CCreature* owner, int kind, int technique, CCreature* caster,
                                                     s8 show, const ActionTargetList* targets) {
    mKind = kind;
    mTechnique = technique;
    mCaster = caster->mBeamNode;
    mShow = show;
    mFrame = 0;
    if (targets->mCount == 1) {
        mSource = FindCreature((*targets)[0].mId)->mBeamNode;
    } else {
        mSource = 0xFFFF;
    }
    mHitFrame = HitFrame(owner, caster, mTechnique);
    switch (mTechnique) {
    case 0xC9:
    case 0xCA:
    case 0xCB:
    case 0xCC: {
        mAbsorbed = TotalAbsorbed(targets);
        CCreature* caster = fn_8001983C(&gObjectTable, mCaster);
        EffectParam param;
        param.unk4 = mHitFrame + 0x32;
        param.mId = 0x6A;
        param.unk8 = mAbsorbed;
        param.mTechnique = mTechnique;
        caster->StartEffect(&param);
        break;
    }
    }
}

void MotionStateCCFieldReflect::Enter(CCreature* owner) {}

void MotionStateCCFieldReflect::Exit(CCreature* owner) {
    owner->mModel->mShadowOn = 1;
    if (mShow) {
        FloatText* text = &owner->mFloatText;
        text->ShowColored(gMsgFieldReflectEnd, gFloatTextColor);
    }
}

void MotionStateCCFieldReflect::Update(CCreature* owner) {
    mFrame++;
    if (mFrame == (s16)ReflectFrame(mHitFrame)) {
        owner->mModel->mShadowOn = 0;
        DropIfDead(new (4) EffectCCrField(owner, mKind, 0, 0, 0));
        switch (mKind) {
        case 0x13: {
            FloatText* text = &owner->mFloatText;
            text->ShowColored(gMsgFieldReflect13, gFloatTextColor);
            break;
        }
        case 0x14: {
            CCreature* source = fn_8001983C(&gObjectTable, mSource);
            if (source && owner != source) {
                FloatText* text = &owner->mFloatText;
                text->ShowColored(gMsgFieldReflect14, gFloatTextColor);
            }
            break;
        }
        case 0x15: {
            FloatText* text = &owner->mFloatText;
            text->ShowColored(gMsgFieldReflect15, gFloatTextColor);
            break;
        }
        case 0x16: {
            FloatText* text = &owner->mFloatText;
            text->ShowColored(gMsgFieldReflect16, gFloatTextColor);
            break;
        }
        }
    }
    if (mFrame == mHitFrame) {
        Reflect(owner, mSource, mKind, 0);
    }
    if (mFrame >= mHitFrame + 30) {
        owner->EndFieldReflect();
    }
}

// The kind of field the creature stands in.
static inline int FieldKindOf(CCreature* c) {
    return ((CreatureStatus*)c->GetStatus())->mFieldKind;
}

void MotionStateCCFieldReflect::Start(CCreature* owner, int technique, CCreature* caster, s8 show,
                                      ActionTargetList* targets) {
    int kind = FieldKindOf(owner);
    s16 frame = HitFrame(owner, caster, technique);
    ActionParam param = sParam;
    param.b = technique;
    for (int i = 0; i < targets->mCount; i++) {
        CCreature* target = FindCreature((*targets)[i].GetId());
        s16 at = frame + (s16)Delay(owner, target);
        (*targets)[i].Apply(owner, at, &param);
    }
    if (show) {
        owner->ShowFieldReflect(kind, frame);
    }
    int index = gObjectTable.IndexOf(owner);
    owner->EndFieldReflect();
    void* memory = PlacementAlloc(0x1C, sPool[index], 0x1C);
    owner->mReflect = new (memory)
        MotionStateCCFieldReflect(owner, kind, technique, caster, show, targets);
    owner->mReflect->Enter(owner);
}

int MotionStateCCFieldReflect::Delay(CCreature* owner, CCreature* target) {
    return 30;
}

s16 MotionStateCCFieldReflect::HitFrame(CCreature* target, CCreature* caster, u32 technique) {
    MotionStateCCreature* state = caster->mMotions.Current();
    s16 frame = 0;
    if (state && state->GetId() >= 0x2B && state->GetId() <= 0x5C) {
        MotionStateCCTechnique* action = (MotionStateCCTechnique*)state;
        if (action->mParam.a == 1 && technique == action->mParam.b) {
            frame = action->GetHitFrame(caster, target);
        }
    }
    return frame;
}

// In alone the technique motion's default hit frame is here (in client it
// is with MotionStateCCFeatField).
#ifdef MODULE_ALONE
s16 MotionStateCCTechnique::GetHitFrame(CCreature* owner, CCreature* target) {
    return mPlayer.GetFrame();
}
#endif

int MotionStateCCFieldReflect::ReflectFrame(s16 hit) {
    s16 frame = (s16)hit - 10;
    return frame & ~(frame >> 31); // max(frame, 0)
}

void MotionStateCCFieldReflect::Reflect(CCreature* owner, u16 source, int kind, int delay) {
    switch (kind) {
    case 0x13:
    case 0x14: {
        CCreature* from = fn_8001983C(&gObjectTable, source);
        if (from && owner != from) {
            DropIfDead(new (4) EffectCCrFieldReflectSingle(owner, from, kind, delay));
            PlaySoundAt(0x8E, owner->GetPosition(), 100, delay);
        }
        break;
    }
    case 0x15: {
        EffectSpec spec = sSpec15;
        spec.mStart = delay;
        DropIfDead(new (4) EffectCCr(&spec, owner));
        PlaySoundAt(0x8D, owner->GetPosition(), 100, delay);
        break;
    }
    case 0x16: {
        EffectSpec spec = sSpec16;
        spec.mStart = delay;
        DropIfDead(new (4) EffectCCr(&spec, owner));
        PlaySoundAt(0x8D, owner->GetPosition(), 100, delay);
        break;
    }
    }
}

int MotionStateCCFieldReflect::GetId() {
    return 0x5F;
}
