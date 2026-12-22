#ifndef GAME_EFFECT_H
#define GAME_EFFECT_H

#include "types.h"
#include "game/common.h"

class CCreature;

// Global allocator taking a heap/arena ID (main.dol 0x80017D98).
void* operator new(u32 size, int heap);

// How an effect looks (0x14 bytes); usually copied from a file-static
// template and adjusted. Placeholder names.
struct EffectSpec {
    /* 0x00 */ int mId;
    /* 0x04 */ s16 unk4;
    /* 0x06 */ s16 unk6;
    /* 0x08 */ f32 mScale;
    /* 0x0C */ u8 unkC;
    /* 0x0D */ u8 unkD;
    /* 0x0E */ u8 unkE;
    /* 0x0F */ u8 mVariant;
    /* 0x10 */ u16 unk10;
    /* 0x12 */ u16 unk12;
};

// A plain x/y/z scale (no constructor, so file-static constants stay in
// .rodata).
struct EffectScale {
    f32 x, y, z;
};

// A shot's step toward its target: the difference, scaled.
static inline void SubScale(Vec3* out, const Vec3* a, const EffectScale* b, f32 k) {
    out->x = (a->x - b->x) * k;
    out->y = (a->y - b->y) * k;
    out->z = (a->z - b->z) * k;
}

// A visual effect object (Effect.cpp). Data is declared before the virtuals
// so the vtable pointer lands at +0xC. mAlive is cleared when the effect
// could not start, and the creator then deletes it (EffectPtr::Set).
// A handle on an effect's model (Effect.cpp). Placeholder names.
struct EffectModelRef {
    EffectModelRef(class Effect* effect); // fn_3_94258
    struct EffectModel* Get();            // fn_3_94268
    void Next();                          // to the effect's next model
    u8 HasNext();                         // another model follows this one
    bool Done();                          // Get() == 0

    class Effect* mEffect;
    int mIndex;
};

// An effect model instance (main.dol). Placeholder.
struct EffectModelInstance;
struct EffectModelDef {
    /* 0x0 */ u8 unk0[0xC];
    /* 0xC */ u32 mChildCount;
};
struct EffectModelInstance {
    /* 0x000 */ u8 unk0[0xC];
    /* 0x00C */ EffectModelDef* mDef;
    /* 0x010 */ u8 unk10[4];
    /* 0x014 */ EffectModelInstance** mChildren;
    /* 0x018 */ u8 unk18[8];
    /* 0x020 */ EffectScale mPos;
    /* 0x02C */ EffectScale mRot;
    /* 0x038 */ EffectScale mScale;
    /* 0x044 */ u8 unk44[0xCC];
    /* 0x110 */ u8 mShown;

    EffectModelInstance* Child(u32 i) { return i < mDef->mChildCount ? mChildren[i] : 0; }
};
struct EffectModelData {
    /* 0x0 */ u8 unk0[4];
    /* 0x4 */ int mId;
};
struct EffectModel {
    /* 0x0 */ u8 unk0[4];
    /* 0x4 */ EffectModelData* mData;
    /* 0x8 */ EffectModelInstance** mInstance; // one per part
    /* 0xC */ u32 mCount;
    /* 0x10 */ u8 unk10[5];
    /* 0x15 */ u8 mFlag15; // placeholder

    EffectModelInstance* Instance() { return mInstance ? *mInstance : 0; }
    EffectModelInstance* Part(u32 i) {
        if (i >= mCount) {
            while (true) {
            }
        }
        return mInstance[i];
    }
};
// An animated group of effect models (main.dol). Placeholder.
struct EffectModelGroup {
    /* 0x00 */ u8 unk0[4];
    /* 0x04 */ class TFHSubstNodeAnimation* mAnim;
    /* 0x08 */ u8 unk8[0x28];
    /* 0x30 */ u32 mCount;
    /* 0x34 */ EffectModel* mParts[1];

    EffectModel* Part(u32 i) {
        if (i >= mCount) {
            while (true) {
            }
        }
        return mParts[i];
    }
};

struct EffectStdSpec {
    /* 0x00 */ int mId;
    /* 0x04 */ s16 unk4;
    /* 0x06 */ s16 unk6;
    /* 0x08 */ EffectScale mPos;
    /* 0x14 */ EffectScale mScale;
    /* 0x20 */ u8 mVariant;
    /* 0x21 */ s8 unk21; /* from and into s8 fields (EffectCCrFireShot/IceShot mAdditive, EffectStd::mFlag31) */
    /* 0x22 */ u16 unk22;
};

class Effect {
public:
    /* 0x0 */ struct EffectModel* mPlain;     // a single unanimated model, or
    /* 0x4 */ struct EffectModelGroup* mModel; // an animated model group (main.dol), placeholder
    /* 0x8 */ s16 mTime; // frames since start (placeholder)
    /* 0xA */ s8 mAlive;
    /* 0xB */ s8 mPersist; // set to keep the effect after its creator ends (placeholder)
    /* 0xC */ // vtable
    Effect(); // fn_3_94164
    virtual ~Effect();
    virtual u8 Update() = 0; // slot 0x0C: per frame; nonzero when finished (placeholder)
};

class EffectCCr : public Effect {
public:
    EffectCCr(const EffectSpec* spec, CCreature* on); // a plain effect on a creature
    EffectCCr() {                                      // set up later with Init
        mColor.r = 0;
        mColor.g = 0;
        mColor.b = 0;
        mColor.a = 0;
    }
    void Init(const EffectSpec* spec, CCreature* on);  // fn_3_949B0 (placeholder)
    virtual ~EffectCCr() {}
    // Placeholder names for the virtuals after the destructor.
    virtual u8 Update();   // slot 0x0C
    virtual u8 Draw(void* scene); // slot 0x10
    virtual u8 GetRotation(EffectScale* out); // slot 0x14
    virtual u8 GetScale(EffectScale* out);  // slot 0x18
    virtual u8 IsDone();   // slot 0x1C
    virtual u8 V20(const Vec3* pos); // slot 0x20: shakes the camera near pos
    CCreature* Owner() const; // fn_3_94B50 (placeholder)
    u8 GetPosition(Vec3* out); // the owner's joint
    u8 Expired();          // the owner gone or the time/animation over

    /* 0x10 */ u16 mOwner;  // the creature's object ID
    /* 0x14 */ int mId;     // the model
    /* 0x18 */ s16 mStart; // placeholder
    /* 0x1A */ s16 mEnd;   // placeholder (0: until the animation ends, <0: never)
    /* 0x1C */ f32 mScale;
    /* 0x20 */ u8 mOwnerJoint; // placeholder
    /* 0x21 */ u8 mMode;   // placeholder (0, 2: follows the joint; 2: and turns)
    /* 0x22 */ u8 mScaleMode; // 0/3: the owner's scale and mass, 1: plain, 2: the owner's
    /* 0x23 */ u8 mLayer;
    /* 0x24 */ s8 mAdditive;
    /* 0x25 */ s8 mCheckField; // only while the creature passes FieldCheckB (placeholder)
    /* 0x26 */ u8 unk26[2];
    /* 0x28 */ u8 mFollow; // follows the creature (placeholder)
    /* 0x29 */ Color mColor; // placeholder
    /* 0x2D */ u8 unk2D[3];
};

// Shots and beams between two creatures (EffectCCr*.cpp).
class EffectCCrShot : public EffectCCr {
public:
    EffectCCrShot(const EffectSpec* spec, CCreature* from, CCreature* to, int joint, int frames);
#ifdef EFFECTCCRSHOT_OWN_DTOR
    virtual ~EffectCCrShot(); // EffectCCrShot.cpp has the strong copy (the original kept it)
#else
    virtual ~EffectCCrShot() {}
#endif
    virtual u8 IsDone();
    virtual u8 V20(const Vec3* pos) { return 0; }
    void Move(EffectModel* model, const Vec3* to, f32 t);

    /* 0x30 */ u16 mTarget; // object ID of the creature hit
    /* 0x34 */ int mJoint;  // the joint it flies to
    /* 0x38 */ int mFrames; // flight time
};

// An effect on one creature facing another (EffectCCrDirForCr.cpp).
class EffectCCrDirForCr : public EffectCCr {
public:
    EffectCCrDirForCr(const EffectSpec* spec, CCreature* on, CCreature* toward);
    virtual ~EffectCCrDirForCr();
    virtual u8 GetRotation(EffectScale* out);

    /* 0x30 */ u16 mToward;
};

// A healing shot (EffectCCrShotHeal.cpp).
class EffectCCrShotHeal : public EffectCCr {
public:
    EffectCCrShotHeal(const EffectSpec* spec, CCreature* from, CCreature* to, int joint);
    virtual ~EffectCCrShotHeal();
    virtual u8 IsDone();
    virtual u8 V20(const Vec3* pos);
    static int TravelFrames(CCreature* from, CCreature* to);

    /* 0x30 */ u16 mTarget; // object ID of the creature healed
    /* 0x34 */ int mJoint;  // the joint it flies to
    /* 0x38 */ int mFrames; // flight time
};

// The counter flash of a sentinel's shield, turned to an angle
// (EffectCCrSentinelCounter.cpp).
class EffectCCrSentinelCounter : public EffectCCr {
public:
    EffectCCrSentinelCounter(CCreature* owner, f32 angle);
    virtual u8 Draw(void* scene);

    /* 0x30 */ f32 mAngle;
};

// Field effects (EffectCCrField.cpp, EffectCCrFieldReflectSingle.cpp).
// gFieldVariants gives the effect variant for field kinds 0x13-0x16.
extern const u8 gFieldVariants[4];

class EffectCCrField : public EffectCCr {
public:
    EffectCCrField(CCreature* owner, int kind, int show, int start, s16 frames);
    virtual ~EffectCCrField();
    virtual u8 IsDone();

    /* 0x30 */ s8 mShow;
};

class EffectCCrFieldReflectSingle : public EffectCCr {
public:
    EffectCCrFieldReflectSingle(CCreature* owner, CCreature* source, int kind, int delay);
    virtual u8 IsDone();

    /* 0x30 */ CCreature* mSource;
};

// A white screen flash with a camera shake at a point (EffectFlash.cpp).
class EffectFlash : public Effect {
public:
    EffectFlash(int frame, Vec3 pos);
    virtual ~EffectFlash();
    virtual u8 Update();
    virtual u8 Draw();                   // slot 0x10
    virtual u8 Begin(const Vec3* pos);   // slot 0x14
    void Setup(int start, const Vec3* pos);

    /* 0x10 */ s16 mStart;
    /* 0x14 */ Vec3 mPos;
};

// The meditation aura (EffectCCrMeditate.cpp).
class EffectCCrMeditate : public EffectCCr {
public:
    EffectCCrMeditate(CCreature* on);
    virtual ~EffectCCrMeditate();
    virtual u8 IsDone();
};

// Warp-out sparkles (EffectCCrWarpOut.cpp).
class EffectCCrWarpOut : public EffectCCr {
public:
    EffectCCrWarpOut(const EffectSpec* spec, CCreature* on, int frames);
    virtual ~EffectCCrWarpOut();
    virtual u8 IsDone();

    /* 0x30 */ EffectScale mGrow;
    /* 0x3C */ s16 mFrames;
};

// A fireball (EffectCCrFireShot.cpp).
class EffectCCrFireShot : public EffectCCr {
public:
    EffectCCrFireShot(const EffectSpec* spec, CCreature* from, CCreature* to, const Vec3* scale);
    virtual ~EffectCCrFireShot();
    virtual u8 Draw(void* scene);
    virtual u8 IsDone();
    virtual u8 V20(const Vec3* pos);
    static int TravelFrames(CCreature* from, CCreature* to); // fn_3_96B9C (placeholder)

    /* 0x30 */ u16 mTarget;
    /* 0x34 */ int mFrames;
    /* 0x38 */ EffectScale mScale;
    /* 0x44 */ Vec3 mPos;          // where the fire runs along the ground
    /* 0x50 */ EffectStdSpec mFire; // each burst left behind
};

// A weapon / shield shown on a creature when an item is used
// (EffectCCrWeapon.cpp, EffectCCrShield.cpp).
class EffectCCrWeapon : public EffectCCr {
public:
    EffectCCrWeapon(const EffectSpec* spec, CCreature* on);
    virtual ~EffectCCrWeapon();
    virtual u8 IsDone();
    void GetWeaponPos(Vec3* out);
    void GetWeaponScale(Vec3* out);
    EffectModel* WeaponModel();
};
class EffectCCrShield : public EffectCCr {
public:
    EffectCCrShield(const EffectSpec* spec, CCreature* on);
    virtual ~EffectCCrShield();
    virtual u8 IsDone();
    void GetShieldPos(Vec3* out);
    void GetShieldScale(Vec3* out);
    EffectModel* ShieldModel();
};

// A thrown object, at a creature or at a point (EffectCCrShotThrow.cpp).
class EffectCCrShotThrow : public EffectCCrShot {
public:
    EffectCCrShotThrow(const EffectSpec* spec, CCreature* from, CCreature* to, int joint);
    EffectCCrShotThrow(const EffectSpec* spec, CCreature* from, const Vec3* to);
    EffectCCrShotThrow(const EffectSpec* spec, CCreature* from, const Vec3* to, int frames);
    virtual u8 IsDone();
    static int TravelFrames(CCreature* from, CCreature* to);
    static int TravelFrames(CCreature* from, const Vec3* to);
    static int FramesFor(f32 distance); // 20 per 25 units, 4..20
    virtual ~EffectCCrShotThrow();

    /* 0x3C */ EffectScale mDest;   // where it lands
    /* 0x48 */ f32 mStartY;         // hand height at the throw
    /* 0x4C */ f32 mHeight;         // arc height: half the distance
};


// An ice bolt (EffectCCrIceShot.cpp).
class EffectCCrIceShot : public EffectCCr {
public:
    EffectCCrIceShot(const EffectSpec* spec, CCreature* from, CCreature* to, const EffectScale* scale);
    virtual ~EffectCCrIceShot();
    virtual u8 Draw(void* scene);
    virtual u8 IsDone();
    virtual u8 V20(const Vec3* pos);
    static int TravelFrames(CCreature* from, CCreature* to); // fn_3_971EC (placeholder)

    /* 0x30 */ u16 mTarget;
    /* 0x34 */ int mFrames;
    /* 0x38 */ EffectScale mScale;
    /* 0x44 */ Vec3 mPos;            // where the ice runs along the ground
    /* 0x50 */ Vec3 mWobble;         // a random sideways offset
    /* 0x5C */ EffectStdSpec mBurst; // each shard left behind
    /* 0x80 */ s8 mFirst;
};

// A ranged attack shot (EffectCCrShotRemoteAttack.cpp).

// A ranged attack shot (EffectCCrShotRemoteAttack.cpp): launched ahead of
// the attacker, steered onto the target's joint, then flying on past it
// and fading.
class EffectCCrShotRemoteAttack : public EffectCCrShot {
public:
    EffectCCrShotRemoteAttack(const EffectSpec* spec, CCreature* from, CCreature* to, int joint);
    virtual ~EffectCCrShotRemoteAttack();
    virtual u8 IsDone();
    static int TravelFrames(CCreature* from, CCreature* to); // fn_3_983E8 (placeholder)

    void Launch(Vec3* pos, f32* angle);
    void Steer(const Vec3* aim, f32 t);
    EffectScale TargetPosition();
    void Place(const EffectScale* pos, const EffectScale* rot);
    void SetColor(void* color);
    u8 Passed();

    /* 0x3C */ Vec3 mPos;
    /* 0x48 */ f32 mAngle;
    /* 0x4C */ int mPhase; // 0: flying to the target, 1: past it
    /* 0x50 */ f32 mSpeed;
};

// A boomerang (EffectCCrShotBoomerang.cpp).
class EffectCCrShotBoomerang : public EffectCCrShot {
public:
    EffectCCrShotBoomerang(const EffectSpec* spec, CCreature* from, CCreature* to, int joint);
    virtual u8 Draw(void* scene);
    virtual u8 IsDone();
    static int TravelFrames(CCreature* from, CCreature* to);
    virtual ~EffectCCrShotBoomerang();

    /* 0x3C */ f32 mSpin;      // turn about its own axis
    /* 0x40 */ f32 mSpeedOut;  // speed along the throw, in the throw's frame
    /* 0x44 */ f32 mSpeedSide; // sideways speed of the curve
    /* 0x48 */ Vec3 mTargetPos;
};

// A free-standing effect at a position (EffectStd.cpp) and its spec.

// An effect that shows a model's camera (EffectCamera.cpp): from its delay
// on, the game camera looks through the camera node of the model (played
// backwards when mPersist is set) until the animation ends.
class EffectCamera : public Effect {
public:
    EffectCamera(const EffectSpec* spec);
    virtual ~EffectCamera();
    virtual u8 Update();
    virtual void Start(); // slot 0x10: creates the model
    virtual u8 IsDone();  // slot 0x14
    void Init(const EffectSpec* spec);
    u8 Finished();

    /* 0x10 */ int mId;
    /* 0x14 */ s16 mDelay;
};

// An effect kept in front of the camera (EffectScreen.cpp), facing it.
struct EffectScreenSpec {
    /* 0x0 */ int mId;
    /* 0x4 */ s16 mDelay;
    /* 0x6 */ s16 mDuration;
    /* 0x8 */ u8 mVariant;
};
class EffectScreen : public Effect {
public:
    EffectScreen(const EffectScreenSpec* spec);
    virtual ~EffectScreen() {}
    virtual u8 Update();
    virtual void Start(); // slot 0x10: creates the model
    virtual u8 IsDone();  // slot 0x14
    void Init(const EffectScreenSpec* spec);
    u8 Finished();
    void Place();

    /* 0x10 */ int mId;
    /* 0x14 */ s16 mDelay;
    /* 0x16 */ s16 mDuration; // 0: until the animation ends; <0: forever
    /* 0x18 */ u8 mVariant;
};

class EffectStd : public Effect {
public:
    EffectStd(const EffectStdSpec* spec);
    void Init(const EffectStdSpec* spec);
    virtual u8 Update();
    virtual void Start(const Vec3* pos);    // slot 0x10: creates the model
    u8 Finished();
    virtual u8 IsDone();                    // slot 0x14
    virtual u8 Shake(const Vec3* pos);      // slot 0x18: shakes the camera near pos
    virtual ~EffectStd();

    /* 0x10 */ u32 mId;
    /* 0x14 */ s16 mDelay;
    /* 0x16 */ s16 mDuration; // 0: until the animation ends; <0: forever
    /* 0x18 */ EffectScale mPos;
    /* 0x24 */ EffectScale mScale;
    /* 0x30 */ u8 mVariant;
    /* 0x31 */ s8 mFlag31;
    /* 0x32 */ u8 unk32[2];
    /* 0x34 */ s8 mNoShake; // placeholder
};

// A beam from a creature to a point on another (EffectCCrBeam.cpp).
class EffectCCrBeam : public EffectCCr {
public:
    EffectCCrBeam(const EffectSpec* spec, CCreature* from, u16 target, int joint);
    virtual ~EffectCCrBeam();
    virtual u8 Draw(void* scene);
    virtual u8 IsDone();

    /* 0x30 */ u16 mTarget; // object ID the beam reaches to
    /* 0x34 */ int mJoint;  // the target's joint
    /* 0x38 */ EffectModel* mBeam;
};

// The sentinel's beam (EffectCCrSentinelBeam.cpp): a two-part beam
// stretched from the sentinel to the target, turned with the sentinel.
class EffectCCrSentinelBeam : public EffectCCrBeam {
public:
    EffectCCrSentinelBeam(const EffectSpec* spec, CCreature* from, u16 target, int joint);
    virtual ~EffectCCrSentinelBeam();
    virtual u8 IsDone();
};

// A shot that drains life back to the caster (EffectCCrShotExploitToRecover.cpp).
class EffectCCrShotExploitToRecover : public EffectCCr {
public:
    EffectCCrShotExploitToRecover(const EffectSpec* spec, CCreature* from, CCreature* to, int kind);
    virtual ~EffectCCrShotExploitToRecover();
    virtual u8 IsDone();
    virtual u8 V20(const Vec3* pos);
    static int TravelFrames(CCreature* from, CCreature* to); // fn_3_999B4 (placeholder)

    /* 0x30 */ u16 mTarget;
    /* 0x34 */ int mJoint;  // the target's joint
    /* 0x38 */ int mFrames; // flight time
};

// A gas that drifts from one creature to another's chest (EffectCCrFeatBlockGas.cpp,
// the feat block's hit): every fifth frame it closes a share of the distance
// and leaves a puff (an EffectStd).
class EffectCCrFeatBlockGas : public EffectCCr {
public:
    EffectCCrFeatBlockGas(const EffectSpec* spec, CCreature* from, CCreature* to, const Vec3* scale);
    virtual ~EffectCCrFeatBlockGas();
    virtual u8 Draw(void* scene);
    virtual u8 IsDone();
    virtual u8 V20(const Vec3* pos);
    static int TravelFrames(CCreature* from, CCreature* to);

    /* 0x30 */ u16 mTarget;
    /* 0x34 */ int mFrames;
    /* 0x38 */ EffectScale mScale;
    /* 0x44 */ Vec3 mPos;
    /* 0x50 */ EffectStdSpec mPuff;
    /* 0x74 */ s8 mFirst;
};

// Holds a newly created effect and deletes it at once if it could not
// start. It has a (trivial) destructor, which keeps it on the stack: the
// original stores the pointer, and its clearing, to memory.
// The same check on a plain local pointer (no store to the stack).
template <class T>
inline void DropIfDead(T* effect) {
    if (effect && !effect->mAlive) {
        delete effect;
    }
}

template <class T>
class EffectPtr {
public:
    EffectPtr() {}
    ~EffectPtr() {}
    void Set(T* effect) {
        mEffect = effect;
        if (mEffect && !mEffect->mAlive) {
            delete mEffect;
            mEffect = 0;
        }
    }

    T* mEffect;
};

#endif
