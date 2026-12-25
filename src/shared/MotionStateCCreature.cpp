// The base of a creature's motion states: their allocator (two buffers in
// the creature's motion machine, used in turn) and the host's motion
// messages' factory. Placeholder names.
// NONMATCHING: CreateMotionStateFromHost (CreateMotionStateFromHost in alone) at 99.7%. What is left:
// - Dodged's and ParamChanged's results get r27/r26 where the original has
//   r30 (ParamChanged's four saved arguments then r26-r29, not r27-r30).
//   Tried without effect or worse: member-initialiser lists, the
//   constructors out of the class, value/reference parameters, int reaction,
//   char* format, the arguments as named locals (either order), a typed
//   message struct, other optimizer/scheduling pragmas, the result in a
//   local of the base or the derived type, a Set() inline in the constructor,
//   a factory inline for these two or for the two Ph ones (worse), a common
//   base for the Ph ones, each argument read through a pass-through inline
//   (moves the argument registers only). So these two "this" pointers are coloured before
//   their arguments, where PhAddExpMoney's and PhRevealForce's are not.
//   ParamChanged's arguments read through a by-value inline (99.81%) do put
//   both results in r30, but then its four arguments come out in reverse
//   (r26-r29). With that: const parameters, a second inline level, PhAddExpMoney
//   read the same way, factories: no better.
//   mvit/homeland gets it exact by declaring a local of an empty class with an
//   empty destructor in these two constructors and PhAddExpMoney's (it makes MWCC
//   save the new object in a temporary before the arguments; the two alone give
//   99.86, and every constructor having one is exact too). Nothing shows such a
//   class in the original, so it isn't used. Statements that fold away (constant
//   ifs, empty loops, a label, a nested block, return) don't have that effect.
#ifdef MODULE_ALONE
#include "alone/MotionStateCCreature.h"
#endif
#include "game/CCreature.h"
#include "game/StateCC.h"
#include "game/common.h"

// Motion states come from the creature's two buffers: the one not in use.
void* operator new(unsigned long size, CCreature* owner) {
    u8* a = *(u8**)((u8*)owner + 0x3A0);
    u8* b = *(u8**)((u8*)owner + 0x3A4);
    if (size > (u32)(b - a)) {
        while (true) {
        }
    }
    if ((u8*)owner->mMotions.mCurrent != a) {
        return a;
    }
    return b;
}

// The motion states the host can start (their own units; inline ones only
// set their vtables).
class MotionStateCCNormal : public MotionStateCCreature {
public:
    virtual int GetId();
};
struct MotionRequest;
class MotionStateCCMotion : public MotionStateCCreature {
public:
    MotionStateCCMotion(const MotionRequest& request);
    u8 unk4[8];
};
class MotionStateCCBlown : public MotionStateCCreature {
public:
    MotionStateCCBlown(s8 a, const Vec2& to, const f32& height, s16 b, s8 c, s16 d, u8 e, s16 f);
    u8 unk4[0x20];
};
class MotionStateCCSmallJump : public MotionStateCCreature {
public:
    MotionStateCCSmallJump(const Vec2& to, const f32& height, s16 frames);
    u8 unk4[0x20];
};
class MotionStateCCRetreat : public MotionStateCCreature {
public:
    MotionStateCCRetreat(const Vec2& to, const f32& height, s16 frames);
    u8 unk4[0x20];
};
class MotionStateCCPlasmaDash : public MotionStateCCMES {
public:
    MotionStateCCPlasmaDash(int motion, const f32& facing, const Vec2& to);
    u8 unk98[0x18];
};
class MotionStateCCDamaged : public MotionStateCCMES {
public:
    MotionStateCCDamaged(int motion, int damage, int reaction);
    u8 unk98[8];
};
class MotionStateCCDamagedZapWidely : public MotionStateCCMES {
public:
    MotionStateCCDamagedZapWidely(int motion, int damage, int reaction, f32 a, f32 b, s16 frames);
    u8 unk98[0x14];
};
class MotionStateCCDodged : public MotionStateCCMES {
public:
    MotionStateCCDodged(const f32& angle) : MotionStateCCMES(0xAD) { mAngle = angle; }
    virtual int GetId();
    f32 mAngle;
    u8 unk9C[4];
};
class MotionStateCCParamChanged : public MotionStateCCMES {
public:
    MotionStateCCParamChanged(int motion, const char* format, int value, u8 reaction, int flag)
        : MotionStateCCMES(motion) {
        mFormat = format;
        mValue = value;
        mReaction = reaction;
        mReactionFlag = flag;
    }
    virtual int GetId();
    const char* mFormat;
    int mValue;
    u8 mReaction;
    int mReactionFlag;
};
class MotionStateCCParamNotChanged : public MotionStateCCreature {
public:
    MotionStateCCParamNotChanged(int kind) { mKind = kind; }
    virtual int GetId();
    int mKind;
};
class MotionStateCCPhAddExpMoney : public MotionStateCCMES {
public:
    MotionStateCCPhAddExpMoney(int exp, int money) : MotionStateCCMES(0xB5) {
        mExp = exp;
        mMoney = money;
    }
    virtual int GetId();
    int mExp;
    int mMoney;
};
class MotionStateCCPhImbibeItem : public MotionStateCCreature {
public:
    MotionStateCCPhImbibeItem(u16 item) { mItem = item; }
    virtual int GetId();
    u16 mItem;
};
class MotionStateCCPhRevealForce : public MotionStateCCMES {
public:
    MotionStateCCPhRevealForce(int motion) : MotionStateCCMES(motion) {}
    virtual int GetId();
};
class MotionStateCSPReturn : public MotionStateCCreature {
public:
    virtual int GetId();
    u8 unk4[4];
};
class MotionStateCCYMove : public MotionStateCCreature {
public:
    MotionStateCCYMove(f32 height, s16 frames, f32 c, f32 d, u8 a, int b);
    u8 unk4[0x14];
};
class MotionStateCCSpellAbsorbReflected : public MotionStateCCreature {
public:
    MotionStateCCSpellAbsorbReflected(int a, u8 b) {
        mA = a;
        mB = b;
    }
    virtual int GetId();
    int mA;
    u8 mB;
};
class MotionStateCCFearsomeBlocked : public MotionStateCCMES {
public:
    MotionStateCCFearsomeBlocked(int a, int b);
    u8 unk98[4];
};
class MotionStateCCRevive : public MotionStateCCMES {
public:
    MotionStateCCRevive();
    u8 unk98[4];
};
class MotionStateCCDevilTransform : public MotionStateCCreature {
public:
    MotionStateCCDevilTransform(s8 toDevil);
    u8 unk4[4];
};

struct JumpParams {
    Vec2 mTo;
    f32 mHeight;
    s16 mFrames;
};

#define P(T, off) (*(T*)((u8*)params + (off)))

// A motion state the host started on the creature, from its message.
// The message comes as a plain (non-const) pointer: read through a const one,
// the argument loads are scheduled differently (90.3% -> 97.8%).
extern "C" MotionStateCCreature* CreateMotionStateFromHost(CCreature* c, int kind, void* params) {
    switch (kind) {
    case 1:
        return new (c) MotionStateCCNormal;
    case 0x15: {
        const MotionRequest& request = *(const MotionRequest*)params;
        return new (c) MotionStateCCMotion(request);
    }
    case 0x16:
        return new (c) MotionStateCCMES(P(int, 0));
    case 0x1D:
        return new (c) MotionStateCCBlown(P(s8, 0), P(Vec2, 4), P(f32, 0xC), P(s16, 0x10), P(s8, 0x12), P(s16, 0x14),
                                          P(u8, 0x16), P(s16, 0x18));
    case 0x1E: {
        const JumpParams& jump = *(const JumpParams*)params;
        return new (c) MotionStateCCSmallJump(jump.mTo, jump.mHeight, jump.mFrames);
    }
    case 0x1F: {
        const JumpParams& jump = *(const JumpParams*)params;
        return new (c) MotionStateCCRetreat(jump.mTo, jump.mHeight, jump.mFrames);
    }
    case 0x21:
        return new (c) MotionStateCCPlasmaDash(P(int, 0), P(f32, 4), P(Vec2, 8));
    case 0x61:
        return new (c) MotionStateCCDamaged(P(int, 0), P(int, 4), P(int, 8));
    case 0x69:
        return new (c) MotionStateCCDamagedZapWidely(P(int, 0), P(int, 4), P(int, 8), P(f32, 0xC), P(f32, 0x10), P(s16, 0x14));
    case 0x62:
        return new (c) MotionStateCCDodged(P(f32, 0));
    case 0x63:
        return new (c) MotionStateCCParamChanged(P(int, 0), (const char*)P(int, 4), P(int, 8), P(u8, 0xC), P(int, 0x10));
    case 0x64:
        return new (c) MotionStateCCParamNotChanged(P(int, 0));
    case 0x66:
        return new (c) MotionStateCCPhAddExpMoney(P(int, 0), P(int, 4));
    case 0x67:
        return new (c) MotionStateCCPhImbibeItem(P(u16, 0));
    case 0x68:
        return new (c) MotionStateCCPhRevealForce(P(int, 0));
    case 0x1C:
        return new (c) MotionStateCSPReturn;
    case 3:
        return new (c) MotionStateCCYMove(P(f32, 0), P(s16, 4), P(f32, 8), P(f32, 0xC), P(u8, 0x10), P(int, 0x14));
    case 0x6A:
        return new (c) MotionStateCCSpellAbsorbReflected(P(int, 0), P(u8, 4));
    case 0x5E:
        return new (c) MotionStateCCFearsomeBlocked(P(int, 0), P(int, 4));
    case 0x6B:
        return new (c) MotionStateCCRevive;
    case 4:
        return new (c) MotionStateCCDevilTransform(P(s8, 0));
    default:
        while (true) {
        }
    }
}

void MotionStateCCreature::ShowMessage(CCreature* owner) {
    while (true) {
    }
}

int MotionStateCCreature::Unk18() {
    return 0;
}
