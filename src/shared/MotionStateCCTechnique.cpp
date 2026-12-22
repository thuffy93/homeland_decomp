// MotionStateCCTechnique: base of the technique motions (feats, spells,
// ...) (alone and client).
// NONMATCHING: the constructor (99.998%) and Prepare (98.8%).
// - Constructor: the original's switch loads mTechnique (0x3F0) into r3, and the default
//   case loads it again; ours loads mParam.b (0x3E8), the same value. Switching on
//   mTechnique itself (directly, through a local, a u32 cast or a const int& helper)
//   makes MWCC keep the value for the default case and drop that second load (99.23);
//   the technique parameter is worse (98.6), and so is storing mParam.b first (98.7).
// - Prepare: the original keeps the technique class in a
// small object (TechniqueKind, as in unk_055370) on the stack and reloads it for
// the 0x40 test. Ours stores one copy more, IsMagicKind's by-value parameter; by
// reference or as an int the table is no longer addressed from its flags (addi 4 +
// lhzx) and it scores lower. Not it: the bound check in the constructor, CanHit
// taking an int or the object by value, bool results.
#ifdef MODULE_ALONE
#include "alone/Item.h"
#endif
#include "game/StateCC.h"
#include "game/Item.h"

static inline int TechniqueClassIndex(int id) {
    if (id < 1 || id >= 0xFB) {
        HANG();
    }
    return gTechniqueInfo[id].mClass;
}

extern "C" int fn_3_1608(int technique); // Item.cpp: the item that teaches a technique
u8 SameSide(CCreature* a, CCreature* b);  // Creature_2.cpp (placeholder)

static const ActionParam sTechniqueParam = {6, 0};

static inline u8 InRange(int v, int lo, int hi) {
    u8 r = 0;
    if (v >= lo && v <= hi) {
        r = 1;
    }
    return r;
}

// A technique's class number. Placeholder names; the original has such an
// object (Prepare keeps the number on the stack; unk_055370 has it too).
struct TechniqueKind {
    TechniqueKind(int id) : mId(id) {}
    u16 Flags() const { return gTechniqueClass[mId].mFlags; }

    int mId;
};

static inline u8 IsMagicKind(TechniqueKind kind) {
    u32 f = kind.Flags();
    u8 r = 0;
    if ((f & 0x3000) == 0x1000 && (f & 3) == 1) {
        r = 1;
    }
    return r;
}

static inline u8 CanHit(const TechniqueKind& kind) {
    if (kind.mId >= 0x1F) {
        HANG();
    }
    u8 r = 1;
    if (!IsMagicKind(kind) && !(kind.Flags() & 0x40)) {
        r = 0;
    }
    return r;
}

MotionStateCCTechnique::MotionStateCCTechnique(int technique, const ActionTargetList* targets)
    : MotionStateCCAction(targets, &sTechniqueParam, 0xE1, 0) {
    mTechnique = technique;
    mParam.a = 1;
    mParam.b = mTechnique;
    switch (mParam.b) {
    case 0x5:
    case 0x6:
    case 0x7:
    case 0xB:
    case 0xA1:
    case 0xA2:
        mMotion = 0x3D;
        break;
    case 0x8:
    case 0x9:
        mMotion = 0x3E;
        break;
    case 0xB3:
    case 0xB4:
        mMotion = 0x81;
        break;
    case 0xA:
        mMotion = 0x3F;
        break;
    case 0xB5:
    case 0xB6:
    case 0xB7:
    case 0xB8:
    case 0xB9:
        mMotion = 0x77;
        break;
    case 0xBA:
    case 0xBB:
    case 0xBC:
    case 0xBD:
    case 0xBE:
        mMotion = 0x78;
        break;
    case 0x97:
        mMotion = 0x75;
        break;
    case 0x9C:
        mMotion = 0x76;
        break;
    case 0xC1:
        mMotion = 0x79;
        break;
    case 0xC2:
        mMotion = 0x7A;
        break;
    case 0xC3:
        mMotion = 0x7B;
        break;
    case 0xC4:
        mMotion = 0x7C;
        break;
    case 0xC5:
        mMotion = 0x7D;
        break;
    case 0xC6:
        mMotion = 0x7E;
        break;
    case 0xC7:
        mMotion = 0x7F;
        break;
    case 0xC8:
        mMotion = 0x80;
        break;
    case 0xD1:
    case 0xD3:
    case 0xD5:
    case 0xD8:
    case 0xD9:
    case 0xDB:
        mMotion = 0x88;
        break;
    case 0xE2:
        mMotion = 0x82;
        break;
    case 0xAE:
    case 0xE0:
    case 0xE1:
        mMotion = 0x84;
        break;
    case 0x8A:
        mMotion = 0x71;
        break;
    case 0x11:
        mMotion = 8;
        break;
    case 0xD:
        mMotion = 4;
        break;
    case 0xE:
        mMotion = 5;
        break;
    case 0xF:
        mMotion = 6;
        break;
    case 0x10:
        mMotion = 7;
        break;
    case 0x12:
    case 0x13:
    case 0x14:
    case 0x15:
    case 0x16:
    case 0x17:
    case 0xA3:
        mMotion = 0xA;
        break;
    case 0x1F:
        mMotion = 0x11;
        break;
    case 0x73:
        mMotion = 0x10;
        break;
    case 0x72:
        mMotion = 0x12;
        break;
    case 0x71:
        mMotion = 0x14;
        break;
    case 0x1B:
    case 0x1C:
    case 0xA4:
    case 0xAB:
    case 0xAC:
        mMotion = 0xD;
        break;
    case 0x1D:
        mMotion = 0xF;
        break;
    case 0x1E:
    case 0xAD:
        mMotion = 0xE;
        break;
    case 0x45:
    case 0x46:
    case 0x47:
    case 0x48:
    case 0x49:
    case 0x4A:
    case 0x4B:
    case 0x4C:
    case 0x4D:
    case 0x4E:
        mMotion = 0x13;
        break;
    case 0x50:
        mMotion = 0x35;
        break;
    case 0x4F:
    case 0x51:
        mMotion = 0x34;
        break;
    case 0x52:
        mMotion = 0x25;
        break;
    case 0x53:
        mMotion = 0x26;
        break;
    case 0x54:
        mMotion = 0x27;
        break;
    case 0x55:
        mMotion = 0x28;
        break;
    case 0x56:
        mMotion = 0x29;
        break;
    case 0x57:
        mMotion = 0x2A;
        break;
    case 0x58:
        mMotion = 0x2B;
        break;
    case 0x59:
        mMotion = 0x2C;
        break;
    case 0x5A:
        mMotion = 0x2E;
        break;
    case 0x5B:
        mMotion = 0x2D;
        break;
    case 0x7D:
    case 0x7E:
    case 0x7F:
    case 0x80:
        mMotion = 0x32;
        break;
    case 0x69:
    case 0x6A:
        mMotion = 0x36;
        break;
    case 0x6B:
        mMotion = 0x37;
        break;
    case 0x6C:
        mMotion = 0x38;
        break;
    case 0x6D:
        mMotion = 0x39;
        break;
    case 0x6E:
        mMotion = 0x3A;
        break;
    case 0x6F:
        mMotion = 0x3B;
        break;
    case 0x70:
        mMotion = 0x3C;
        break;
    case 0x26:
    case 0xA7:
        mMotion = 0xB;
        break;
    case 0x27:
        mMotion = 0xC;
        break;
    case 0xC:
    case 0x9D:
        mMotion = 9;
        break;
    case 0x22:
        mMotion = 0x15;
        break;
    case 0x21:
        mMotion = 0x16;
        break;
    case 0x23:
        mMotion = 0x17;
        break;
    case 0x24:
        mMotion = 0x18;
        break;
    case 0x25:
        mMotion = 0x19;
        break;
    case 0x37:
    case 0x38:
    case 0x39:
    case 0x3A:
    case 0x3B:
    case 0x3C:
    case 0x3D:
    case 0x3E:
        mMotion = 0x21;
        break;
    case 0x3F:
        mMotion = 0x23;
        break;
    case 0x40:
        mMotion = 0x24;
        break;
    case 0x41:
    case 0xA5:
        mMotion = 0x47;
        break;
    case 0x43:
    case 0xA6:
        mMotion = 0x4A;
        break;
    case 0x44:
        mMotion = 0x4B;
        break;
    case 0x31:
    case 0x9F:
        mMotion = 0x46;
        break;
    case 0x74:
        mMotion = 0x4C;
        break;
    case 0x75:
        mMotion = 0x4E;
        break;
    case 0x76:
        mMotion = 0x4D;
        break;
    case 0x77:
        mMotion = 0x4F;
        break;
    case 0x78:
        mMotion = 0x50;
        break;
    case 0x79:
        mMotion = 0x51;
        break;
    case 0x7A:
        mMotion = 0x52;
        break;
    case 0x7B:
        mMotion = 0x53;
        break;
    case 0x90:
        mMotion = 0x6D;
        break;
    case 0x7C:
        mMotion = 0x6B;
        break;
    case 0x32:
        mMotion = 0x54;
        break;
    case 0x33:
        mMotion = 0x55;
        break;
    case 0x34:
    case 0xA0:
        mMotion = 0x56;
        break;
    case 0x35:
        mMotion = 0x58;
        break;
    case 0x36:
        mMotion = 0x59;
        break;
    case 0x65:
    case 0x66:
    case 0x67:
    case 0x68:
        mMotion = 0x33;
        break;
    case 0x8F:
        mMotion = 0x6E;
        break;
    case 0x5C:
        mMotion = 0x2F;
        break;
    case 0x81:
        mMotion = 0x5A;
        break;
    case 0x82:
        mMotion = 0x5B;
        break;
    case 0x83:
        mMotion = 0x5C;
        break;
    case 0x84:
        mMotion = 0x5D;
        break;
    case 0x85:
        mMotion = 0x5E;
        break;
    case 0x86:
        mMotion = 0x5F;
        break;
    case 0x87:
        mMotion = 0x60;
        break;
    case 0x88:
        mMotion = 0x61;
        break;
    case 0x19:
    case 0xA8:
        mMotion = 0x64;
        break;
    case 0x1A:
    case 0xA9:
        mMotion = 0x65;
        break;
    case 0x96:
        mMotion = 0x70;
        break;
    case 0xD6:
    case 0xD7:
        mMotion = 0x83;
        break;
    case 0x89:
        mMotion = 0x66;
        break;
    case 0x8C:
        mMotion = 0x67;
        break;
    case 0x8D:
        mMotion = 0x68;
        break;
    case 0x29:
    case 0xAF:
        mMotion = 0x6A;
        break;
    case 0x8E:
        mMotion = 0x69;
        break;
    case 0x91:
        mMotion = 0x6C;
        break;
    case 0x5E:
        mMotion = 0x30;
        break;
    case 0x5F:
        mMotion = 0x30;
        break;
    case 0x60:
        mMotion = 0x31;
        break;
    case 0x20:
        mMotion = 0x1A;
        break;
    case 0x94:
        mMotion = 0x72;
        break;
    case 0xEE:
    case 0xEF:
        mMotion = 0x87;
        break;
    case 0xF1:
        mMotion = 0x8A;
        break;
    case 0xF2:
    case 0xF3:
        mMotion = 0x8B;
        break;
    case 0xF4:
        mMotion = 0x8C;
        break;
    default:
        if (InRange(mTechnique, 0xB0, 0xF0)) {
            mMotion = 0x89;
        } else if (InRange(mTechnique, 1, 0xAF)) {
            mMotion = 2;
        }
        break;
    }
    if ((u32)(TechniqueClassFlags(TechniqueClassIndex(mTechnique)) & 3) == 1) {
        mMode = 1;
    }
}

void MotionStateCCTechnique::Enter(CCreature* owner) {
    Prepare(owner);
    ApplyTargets(owner);
}

void MotionStateCCTechnique::Prepare(CCreature* owner) {
    if (mMotion == 0xE1) {
        return;
    }
    u8 hit = 0;
    if (CanHit(TechniqueClassIndex(mTechnique)) && mTargets.mCount > 0) {
        CCreature* target = FindCreature(mTargets[0].mId);
        if (SameSide(owner, target)) {
            hit = 1;
        }
    }
    if (hit) {
        owner->StartAttack(mMotion, FindCreature(mTargets[0].mId));
    }
    FaceTarget(owner);
    if (InRange(mTechnique, 0xF1, 0xF4)) {
        int item = fn_3_1608(mTechnique);
        CToolItem::ShowGot(item, owner, 0);
        switch (ItemSubtype(item)) {
        case 0:
            MotionStateCCUseItem::ShowWeapon(owner);
            break;
        case 1:
            MotionStateCCUseItem::ShowShield(owner, 0);
            break;
        }
    }
}

void MotionStateCCTechnique::ApplyTargetsAtHitFrame(CCreature* owner) {
    for (u32 i = 0; i < mTargets.mCount; i++) {
        ActionTarget& t = mTargets[i];
        CCreature* target = FindCreature(t.mId);
        s16 frame = GetHitFrame(owner, target);
        mTargets[i].Apply(owner, frame, &mParam);
    }
}

int MotionStateCCTechnique::GetId() {
    return 0x2B;
}
