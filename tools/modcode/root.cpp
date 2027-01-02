// A mascot's own skill: it takes root, and heals itself and the allies around it bit by bit.
//
// It is built on the original's Meditate. Being hit, the B button and the scripts end that
// (SCreature::EndActing), and the player can do nothing else meanwhile; so all of it holds
// here too. Two things differ: what happens as time passes (RootTick instead of TickPower),
// and what is seen (RootMotion instead of MotionStateCCFeatMeditate).
//
// It is only for play without a network, where the world and what is shown of it are one
// program and share the variables below. tools/spell.py makes the tables' rows.
#include "game/CCreature.h"
#include "game/Effect.h"
#include "game/HostMsg.h"
#include "game/SCreature.h"
#include "game/STechnique.h"
#include "game/StateCC.h"
#include "game/TargetFilter.h"
#include "game/main/TFHSubstNode.h"

#define SLOT 14         // of a body's animations: no mascot of the original's has one there
#define MEDITATING 0x39 // the id of Meditate's motion
#define INPUT_MEDITATES 13 // the player's input state meanwhile; for it nothing else is drawn
#define INPUT_ROOTED 15    // so it says it is this one, which the original doesn't have
#define EVERY 75        // frames from one healing to the next
#define MOST 16         // healings
#define CLASS_AROUND 0x13 // the technique class of the healing lights: the allies around
#define CANT_HERE 0x12  // the error of Green Healing on bare ground

extern "C" {
extern const int gRootsModel; // the animations of the two effects
extern const int gRootPulse;
extern const f32 gRootLoop[2];  // of the body's animation: where the loop begins, and its length, in parts of all
extern const f32 gRootsGrown;   // the part of the roots' animation after which they only draw back in
extern const f32 gRootPower[3]; // the healing: least, and for 255 wisdom, and how much it varies

extern const f32 gGroundRecoverRate[17];
int TechniqueFilterKind__Fi(int technique);
void PsOn_01C2(CCreature* c);
void PsOn_01C3(CCreature* c);
int ItemFormat(char* buf, int size, const char* fmt, ...);
CCreature* ObjArrayFindById(void* objects, u16 id);
extern u8 gObjectTable[];
void TintSubstanceMaterials(EffectModel* model, Color* color, int additive);
}
void CreatureEffect(CCreature* c, int anim, u8 priority, int mode, bool hold, int arg, int speed);
void MotionEffectSound(int motion, CCreature* creature);

// Builds an object in the buffer for techniques, as STechnique.cpp does.
inline void* operator new(u32 size, void* buf, int cap) {
    return PlacementAlloc(size, buf, cap);
}

static u16 sRooted = 0xFFFF; // who has taken root
static int sTimer;
static int sHealings;
static u8 sPulse; // a healing that isn't shown yet

static inline f32 Length(TFHSubstNodeAnimation* anim) {
    return *(f32*)((u8*)anim->mNode + 0x14);
}

// --- What is seen ---

static inline bool IsRooted(CCreature* c) {
    MotionStateCCreature* state = c->mMotions.Current();
    return sRooted == c->mId && state && state->GetId() == MEDITATING;
}

// The roots: they grow, stay as long as it lasts, and draw back in.
class RootsEffect : public EffectCCr {
public:
    RootsEffect(const EffectSpec* spec, CCreature* on) : EffectCCr(spec, on) {}
    virtual ~RootsEffect() {}
    virtual u8 IsDone();
};

u8 RootsEffect::IsDone() {
    CCreature* c = Owner();
    if (!c || !mModel) {
        return 1;
    }
    TFHSubstNodeAnimation* anim = mModel->mAnim;
    f32 grown = Length(anim) * gRootsGrown;
    if (IsRooted(c)) {
        if (anim->mTime >= grown) {
            anim->mTime = grown;
            anim->mSpeed = 0.0f;
        }
        return 0;
    }
    if (anim->mTime < grown) {
        anim->mTime = grown;
    }
    anim->mSpeed = 1.0f;
    return anim->mTime + 2.0f >= Length(anim);
}

// The light of a healing, which fades as it spreads.
class PulseEffect : public EffectCCr {
public:
    PulseEffect(const EffectSpec* spec, CCreature* on) : EffectCCr(spec, on) {}
    virtual ~PulseEffect() {}
    virtual u8 IsDone();
};

u8 PulseEffect::IsDone() {
    if (!mModel) {
        return 1;
    }
    TFHSubstNodeAnimation* anim = mModel->mAnim;
    f32 left = 1.0f - anim->mTime / Length(anim);
    u8 light = left <= 0.0f ? 0 : left >= 0.5f ? 255 : (int)(510.0f * left);
    Color color;
    color.r = 255;
    color.g = 255;
    color.b = 255;
    color.a = light;
    for (EffectModelRef it = EffectModelRef(this); !it.Done(); it.Next()) {
        TintSubstanceMaterials(it.Get(), &color, 1);
    }
    return 0;
}

class RootMotion : public MotionStateCCMES {
public:
    RootMotion() : MotionStateCCMES(0xE1) {} // no motion of the original's
    virtual void Update(CCreature* owner);
    virtual void Enter(CCreature* owner);
    virtual void Exit(CCreature* owner);
    virtual int GetId() { return MEDITATING; }
};

void RootMotion::Enter(CCreature* owner) {
    CreatureEffect(owner, SLOT, 2, 1, 0, 0, 1);
    EffectSpec spec = {0, 8, -1, 1.0f, 0, 1, 1, 0, 0, 1};
    spec.mId = gRootsModel;
    EffectPtr<RootsEffect> roots;
    roots.Set(new (4) RootsEffect(&spec, owner));
}

void RootMotion::Update(CCreature* owner) {
    AppearanceCCreature* model = owner->mModel;
    if (model->mPose48 == SLOT && model->mAnim) {
        // After it has gone in, only the rest of the animation is repeated.
        TFHSubstNodeAnimation* anim = model->mAnim->mNode;
        f32 all = Length(anim);
        if (anim->mTime + 1.5f >= all) {
            anim->mTime -= all * gRootLoop[1];
        }
    }
    if (sPulse) {
        sPulse = 0;
        EffectSpec spec = {0, 0, 0, 1.0f, 0, 1, 1, 0, 1, 1};
        spec.mId = gRootPulse;
        EffectPtr<PulseEffect> pulse;
        pulse.Set(new (4) PulseEffect(&spec, owner));
        MotionEffectSound(0x54, owner); // Green Healing's
    }
}

void RootMotion::Exit(CCreature* owner) {
    sRooted = 0xFFFF;
    sPulse = 0;
    owner->StopMotionEffect();
}

// The message that somebody meditates.
extern "C" void RootShown(CCreature* c) {
    PsOn_01C2(c);
    if (sRooted == c->mId) {
        c->mMotions.Change(new (c) RootMotion);
    }
}

// The message that it is over. The player's input state is only left if it is Meditate's.
extern "C" void RootOver(CCreature* c) {
    if (sRooted == c->mId) {
        sRooted = 0xFFFF;
    }
    PsOn_01C3(c);
}

// In the vtable of Meditate's input state (StateCCPMeditate::GetId).
extern "C" int RootInput() {
    return sRooted != 0xFFFF ? INPUT_ROOTED : INPUT_MEDITATES;
}

// --- What happens in the world ---

static u8 HealAround(SCreature* self);

class STechniqueRoot : public STechnique {
public:
    STechniqueRoot(TechniqueParam& param) : STechnique(param) { mError = 0; }
    virtual u8 CanUse(SCreature* owner, int arg);
    virtual void OnStart(SCreature* owner);
    virtual void Execute(SCreature* owner, s16* time);

    /* 0x10 */ u8 mError;
};

static f32 GroundRate(SCreature* c) {
    return gGroundRecoverRate[GroundType(c->Base())];
}

u8 STechniqueRoot::CanUse(SCreature* owner, int arg) {
    // Unlike Meditate also in a fight, where a hit ends it (SCreature::Receive ends any meditation).
    if (!CanUseImpl(owner, arg, 0)) {
        return 0;
    }
    if (GroundRate(owner) <= 0.0f) {
        mError = CANT_HERE;
        return 0;
    }
    return 1;
}

void STechniqueRoot::OnStart(SCreature* owner) {
    SendTechniqueError(owner, mError);
}

void STechniqueRoot::Execute(SCreature* owner, s16* time) {
    sRooted = owner->mId;
    sTimer = 0;
    sHealings = 0;
    owner->mMeditating = 1;
    owner->SetPowerTo(owner->mPower); // shows what it cost; Meditate costs nothing
    owner->mZone->Touch();
    if (BeginHostMsg(0x1C2)) {
        HostWriteU16(owner->mId);
        EndHostMsg();
    }
    HealAround(owner); // at once, as in a fight the monsters hit in the same moment, which ends it
    *time = VariantB(9, owner->mModelId);
}

extern "C" STechnique* RootCreate(int id, int kind, u16 target, int arg, void* buf, int size) {
    TechniqueParam param;
    param.mId = id;
    param.mKind = kind;
    param.mTarget = target;
    return new (buf, size) STechniqueRoot(param);
}

// Heals one, if it is hurt. A Phenomenon would end the meditation and everybody's motions, so
// the life is changed directly, and the number shown.
static u8 HealOne(SCreature* c, int amount) {
    int hp = c->mHp;
    int max = c->Base()->GetMaxHp();
    if (hp <= 0 || hp >= max) {
        return 0;
    }
    if (amount > max - hp) {
        amount = max - hp;
    }
    c->SetHp(hp + amount);
    CCreature* shown = ObjArrayFindById(gObjectTable, c->mId);
    if (shown) {
        shown->CCreature::SetHp(hp + amount);
        char text[0x20];
        ItemFormat(text, 0x20, "Recovered %d", amount);
        FloatText* ft = &shown->mFloatText;
        ft->mNextDelay = 0;
        u32 color = gFloatTextColor;
        ft->ShowParam(text, &color);
    }
    return hp + amount < max;
}

// Heals it and its allies around; whether anybody is still hurt.
static u8 HealAround(SCreature* self) {
    f32 wise = gRootPower[0] + gRootPower[1] * self->Base()->GetMind() / 255.0f;
    int amount = wise * GroundRate(self) + RandomRangeU8(&gRandom, 0, (int)gRootPower[2]);
    u8 hurt = HealOne(self, amount);

    CCreature* list[TargetFilter::kMax];
    TargetFilter::Clear(list);
    TargetFilter* filter = TargetFilter::Create(TechniqueFilterKind__Fi(CLASS_AROUND), (CCreature*)self, 3);
    filter->Collect(list, 0);
    delete filter;
    for (int i = 0; i < TargetFilter::kMax; i++) {
        if (list[i] && list[i] != (CCreature*)self) {
            hurt |= HealOne((SCreature*)list[i], amount);
        }
    }
    sPulse = 1;
    sHealings++;
    return hurt;
}

extern "C" void RootTick(SCreature* self) {
    if (self->mId != sRooted) {
        self->TickPower();
        return;
    }
    sTimer += self->mZone->mFrames;
    if (sTimer < EVERY) {
        return;
    }
    sTimer -= EVERY;
    u8 hurt = HealAround(self);
    if (sHealings >= MOST || (sHealings >= 2 && !hurt)) {
        self->EndActing(true);
    }
}
