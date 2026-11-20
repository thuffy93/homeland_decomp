// Applying an action's targets on the client (alone and client; the
// splitter's unit name): each kind of target has a handler, run when the
// host's action reaches the frame. Placeholder names.
// NONMATCHING: draft, in progress.
#include "game/StateCC.h"
#include "game/Effect.h"
#include "game/main/mpsStream.h"
#include "game/StateCCP.h"

extern "C" {
void fn_800187B8(mpsStream* s, void* out, u32 size); // reads bytes (main.dol)
int sprintf(char* buf, const char* format, ...);
void fn_3_10944(u8 effect, CCreature* target, int frame); // (placeholder)
void fn_3_DB18(ActionTarget* t, CCreature* actor, int frame, const ActionParam* param);
void fn_3_DEDC(ActionTarget* t, CCreature* actor, int frame, const ActionParam* param);
void fn_3_DFF8(ActionTarget* t, CCreature* actor, int frame, const ActionParam* param);
void fn_3_E240(ActionTarget* t, CCreature* actor, int frame, const ActionParam* param);
void fn_3_E33C(ActionTarget* t, CCreature* actor, int frame, const ActionParam* param);
void fn_3_E438(ActionTarget* t, CCreature* actor, int frame, const ActionParam* param);
void fn_3_E578(ActionTarget* t, CCreature* actor, int frame, const ActionParam* param);
void fn_3_E640(ActionTarget* t, CCreature* actor, int frame, const ActionParam* param);
void fn_3_E724(ActionTarget* t, CCreature* actor, int frame, const ActionParam* param);
void fn_3_E848(ActionTarget* t, CCreature* actor, int frame, const ActionParam* param);
void fn_3_E920(ActionTarget* t, CCreature* actor, int frame, const ActionParam* param);
void fn_3_E9DC(ActionTarget* t, CCreature* actor, int frame, const ActionParam* param);
void fn_3_EA78(ActionTarget* t, CCreature* actor, int frame, const ActionParam* param);
void fn_3_EBF4(ActionTarget* t, CCreature* actor, int frame, const ActionParam* param);
void fn_3_ED38(ActionTarget* t, CCreature* actor, int frame, const ActionParam* param);
void fn_3_EDD4(ActionTarget* t, CCreature* actor, int frame, const ActionParam* param);
void fn_3_EE84(ActionTarget* t, CCreature* actor, int frame, const ActionParam* param);
void fn_3_F038(ActionTarget* t, CCreature* actor, int frame, const ActionParam* param);
void fn_3_F0EC(ActionTarget* t, CCreature* actor, int frame, const ActionParam* param);
void fn_3_F19C(ActionTarget* t, CCreature* actor, int frame, const ActionParam* param);
void fn_3_F26C(ActionTarget* t, CCreature* actor, int frame, const ActionParam* param);
void fn_3_F308(ActionTarget* t, CCreature* actor, int frame, const ActionParam* param);
void fn_3_10454(ActionTarget* t, CCreature* actor, int frame, const ActionParam* param);
void fn_3_F3D8(ActionTarget* t, CCreature* actor, int frame, const ActionParam* param);
void fn_3_F50C(ActionTarget* t, CCreature* actor, int frame, const ActionParam* param);
void fn_3_F680(ActionTarget* t, CCreature* actor, int frame, const ActionParam* param);
void fn_3_F6E8(ActionTarget* t, CCreature* actor, int frame, const ActionParam* param);
void fn_3_F7AC(ActionTarget* t, CCreature* actor, int frame, const ActionParam* param);
void fn_3_F7B0(ActionTarget* t, CCreature* actor, int frame, const ActionParam* param);
void fn_3_F998(ActionTarget* t, CCreature* actor, int frame, const ActionParam* param);
void fn_3_FBFC(ActionTarget* t, CCreature* actor, int frame, const ActionParam* param);
void fn_3_FCBC(ActionTarget* t, CCreature* actor, int frame, const ActionParam* param);
void fn_3_FD40(ActionTarget* t, CCreature* actor, int frame, const ActionParam* param);
void fn_3_FD98(ActionTarget* t, CCreature* actor, int frame, const ActionParam* param);
void fn_3_FE58(ActionTarget* t, CCreature* actor, int frame, const ActionParam* param);
void fn_3_FE80(ActionTarget* t, CCreature* actor, int frame, const ActionParam* param);
void fn_3_FF14(ActionTarget* t, CCreature* actor, int frame, const ActionParam* param);
void fn_3_FF18(ActionTarget* t, CCreature* actor, int frame, const ActionParam* param);
void fn_3_FFA0(ActionTarget* t, CCreature* actor, int frame, const ActionParam* param);
void fn_3_10078(ActionTarget* t, CCreature* actor, int frame, const ActionParam* param);
void fn_3_10154(ActionTarget* t, CCreature* actor, int frame, const ActionParam* param);
void fn_3_1029C(ActionTarget* t, CCreature* actor, int frame, const ActionParam* param);
void fn_3_102A0(ActionTarget* t, CCreature* actor, int frame, const ActionParam* param);
void fn_3_103CC(ActionTarget* t, CCreature* actor, int frame, const ActionParam* param);
void fn_3_10228(ActionTarget* t, CCreature* actor, int frame, const ActionParam* param);
}
extern const char* const gMsgBoomerangMissed;
extern const int lbl_3_rodata_268DC; // (placeholder)
void PlaySoundAt(int sound, const Vec3& pos, int volume, int a);

// Each kind's data size.
static u8 sDataSizes[0x40] = {
    0x01, 0x01, 0x10, 0x10, 0x10, 0x10, 0x10, 0x01, 0x08, 0x08, 0x0C, 0x0A, 0x0C, 0x0C, 0x04, 0x02,
    0x08, 0x04, 0x08, 0x0C, 0x14, 0x08, 0x04, 0x08, 0x0C, 0x01, 0x01, 0x02, 0x02, 0x02, 0x06, 0x02,
    0x02, 0x02, 0x06, 0x01, 0x03, 0x02, 0x02, 0x14, 0x14, 0x10, 0x10, 0x10, 0x10, 0x0C, 0x02, 0x02,
    0x06, 0x05, 0x02, 0x01, 0x10, 0x01, 0x0C, 0x04, 0x14, 0x02, 0x01, 0x01, 0x0C, 0x0C, 0x01, 0x08,
};

void ActionTarget::Read(mpsStream* stream) {
    u8 kind;
    stream->ReadU8(&kind);
    mKind = kind;
    stream->ReadU16(&mId);
    stream->ReadU8(&mFlags);
    stream->ReadU8(&unk7);
    fn_800187B8(stream, &mMove, sDataSizes[mKind]);
}

void ActionTarget::Apply(CCreature* actor, int frame, const ActionParam* param) {
    CCreature* target = FindCreature(mId);
    if (mFlags & 4) {
        return;
    }
    if (mFlags & 2) {
        EffectParam e(0x63, 0x21);
        e.unk4 = frame;
        e.unk8 = 0xAF;
        e.unkC = (int)"";
        target->StartEffect(&e);
    }
    if (mFlags & 1) {
        EffectParam e;
        e.mId = 0x64;
        e.unk4 = frame;
        e.unk8 = lbl_3_rodata_268DC;
        target->StartEffect(&e);
        return;
    }
    switch (mKind) {
    case 0x1:
        fn_3_DB18(this, actor, frame, param);
        break;
    case 0x2:
        fn_3_DEDC(this, actor, frame, param);
        break;
    case 0x5:
        fn_3_DFF8(this, actor, frame, param);
        break;
    case 0x4:
        fn_3_E240(this, actor, frame, param);
        break;
    case 0x6:
        fn_3_E33C(this, actor, frame, param);
        break;
    case 0x3:
        fn_3_E438(this, actor, frame, param);
        break;
    case 0x8:
    case 0x9:
        fn_3_E578(this, actor, frame, param);
        break;
    case 0xa:
        fn_3_E640(this, actor, frame, param);
        break;
    case 0xb:
        fn_3_E724(this, actor, frame, param);
        break;
    case 0xc:
        fn_3_E848(this, actor, frame, param);
        break;
    case 0xd:
        fn_3_E920(this, actor, frame, param);
        break;
    case 0xe:
        fn_3_E9DC(this, actor, frame, param);
        break;
    case 0xf:
        fn_3_EA78(this, actor, frame, param);
        break;
    case 0x10:
        fn_3_EBF4(this, actor, frame, param);
        break;
    case 0x11:
        fn_3_ED38(this, actor, frame, param);
        break;
    case 0x12:
        fn_3_EDD4(this, actor, frame, param);
        break;
    case 0x13:
        fn_3_EE84(this, actor, frame, param);
        break;
    case 0x14:
        fn_3_F038(this, actor, frame, param);
        break;
    case 0x19:
    case 0x1a:
        fn_3_F0EC(this, actor, frame, param);
        break;
    case 0x15:
        fn_3_F19C(this, actor, frame, param);
        break;
    case 0x16:
        fn_3_F26C(this, actor, frame, param);
        break;
    case 0x17:
        fn_3_F308(this, actor, frame, param);
        break;
    case 0x24:
        fn_3_10454(this, actor, frame, param);
        break;
    case 0x1b:
    case 0x1c:
    case 0x1d:
    case 0x1f:
    case 0x20:
    case 0x21:
        fn_3_F3D8(this, actor, frame, param);
        break;
    case 0x1e:
    case 0x22:
        fn_3_F50C(this, actor, frame, param);
        break;
    case 0x23:
        fn_3_F680(this, actor, frame, param);
        break;
    case 0x25:
        fn_3_F6E8(this, actor, frame, param);
        break;
    case 0x26:
        fn_3_F7AC(this, actor, frame, param);
        break;
    case 0x27:
        fn_3_F7B0(this, actor, frame, param);
        break;
    case 0x28:
        fn_3_F998(this, actor, frame, param);
        break;
    case 0x29:
        fn_3_FBFC(this, actor, frame, param);
        break;
    case 0x2a:
        fn_3_FCBC(this, actor, frame, param);
        break;
    case 0x2e:
        fn_3_FD40(this, actor, frame, param);
        break;
    case 0x30:
        fn_3_FD98(this, actor, frame, param);
        break;
    case 0x31:
        fn_3_FE58(this, actor, frame, param);
        break;
    case 0x32:
        fn_3_FE80(this, actor, frame, param);
        break;
    case 0x33:
        fn_3_FF14(this, actor, frame, param);
        break;
    case 0x34:
        fn_3_FF18(this, actor, frame, param);
        break;
    case 0x36:
        fn_3_FFA0(this, actor, frame, param);
        break;
    case 0x37:
        fn_3_10078(this, actor, frame, param);
        break;
    case 0x3a:
        fn_3_10154(this, actor, frame, param);
        break;
    case 0x3c:
        fn_3_1029C(this, actor, frame, param);
        break;
    case 0x3d:
        fn_3_102A0(this, actor, frame, param);
        break;
    case 0x3e:
        fn_3_103CC(this, actor, frame, param);
        break;
    case 0x3f:
        fn_3_10228(this, actor, frame, param);
        break;
    default: {
        char text[0x120];
        sprintf(text, "execute\x82\xaa\x91\xce\x89\x9e\x82\xb5\x82\xc8\x82\xa2Phenomenon\x82\xc5\x82\xb7\x81\x42_type:%d", mKind);
        while (true) {
        }
    }
    }
    fn_3_10944(unk7, target, frame);
}

u8 ActionTarget::IsHit() {
    if ((unkA.unkD & 4) || (unkA.unkD & 0x10)) {
        return 1;
    }
    return 0;
}

// A boomerang that missed: says so and plays its sound.
void ActionTarget::Trigger(CCreature* actor) {
    if (unkA.unkD & 4) {
        FloatText* ft = &actor->mFloatText;
        ft->ShowDefault(gMsgBoomerangMissed);
        PlaySoundAt(0x66, actor->GetPosition(), 100, 0);
    }
}

extern "C" {
void fn_3_1F928(CCreature* c, int a, s16 frame);                          // (CCreature.cpp)
void fn_3_24114(CCreature* c, CCreature* actor, int shown, s16 amount, int frame, int a); // takes the damage
void fn_3_20310(CCreature* c, int element, int frame);                     // the element's effect
}

// The damage figure's effect (kind 0x61), shown value and element filled in
// by the caller.
static inline void InitDamage(EffectParam& e) {
    e.mId = 0x61;
    e.unk8 = 0x9E;
    e.unkC = 0;
    e.unk10 = 0x21;
}

// The damage taken: the creature takes it, and its element shows.
static inline void TakeDamage(ActionTarget* t, CCreature* target, CCreature* actor, int frame) {
    fn_3_24114(target, actor, t->unkA.unk8, (s16)t->unkA.unk4, frame, 1);
    if (t->unkA.unkC != 0x21) {
        fn_3_20310(target, t->unkA.unkC, frame);
    }
}

// Kind 1: a creature knocked down (the 0x33 technique also shows its effect).
extern "C" void fn_3_DB18(ActionTarget* t, CCreature* actor, int frame, const ActionParam* param) {
    CCreature* target = FindCreature(t->mId);
    if (param->a == 2 && param->b == 0x33) {
        if ((s8)t->unkA.unk0) {
            EffectParam e(0x63, 0x21);
            e.unk4 = frame;
            e.unk8 = 0xD8;
            target->StartEffect(&e);
            fn_3_1F928(target, 0, frame + 20);
        } else {
            EffectParam e;
            e.mId = 0x64;
            e.unk4 = frame;
            e.unk8 = lbl_3_rodata_268DC;
            target->StartEffect(&e);
        }
    } else if ((s8)t->unkA.unk0) {
        fn_3_1F928(target, 0, frame);
    }
}

// The damage shown for a hit (or a miss, a dodge or a guard).
extern "C" void fn_3_DC14(ActionTarget* t, CCreature* actor, int frame, const ActionParam* param) {
    CCreature* target = FindCreature(t->mId);
    u8 flags = t->unkA.unkD;
    int shown = t->unkA.unk8;
    u32 missed = (flags >> 4) & 1;
    if (missed) {
        shown = -1;
    }
    if (flags & 1) {
        shown = -2;
    }
    EffectParam e;
    if (missed) {
        InitDamage(e);
        e.unk8 = 0xAB;
        e.unkC = shown;
        e.unk10 = t->unkA.unkC;
        e.unk4 = frame;
    } else if (t->mFlags & 2) {
        InitDamage(e);
        e.unk8 = 0x9F;
        e.unkC = shown;
        e.unk10 = t->unkA.unkC;
    } else if (flags & 2) {
        InitDamage(e);
        e.unkC = shown;
        e.unk10 = t->unkA.unkC;
        if (t->unkA.unkD & 8) {
            if (actor) {
                u8 moved = 0;
                if (target->mPos.x != actor->mPos.x || target->mPos.y != actor->mPos.y) {
                    moved = 1;
                }
                if (moved) {
                    f32 angle;
                    fn_800087E0(&angle, &target->mPos, &actor->mPos);
                    if (!(((u8*)target)[0x23] & 0x10)) {
                        target->mFacing = angle;
                    }
                }
            }
            e.unk8 = 0xAC;
        } else {
            switch (t->mKind) {
            case 2:
                e.unk8 = 0x9E;
                break;
            case 3:
                e.unk8 = 0xA7;
                break;
            case 4:
                e.unk8 = 0xA6;
                break;
            case 5:
                e.unk8 = 0xA4;
                break;
            case 6:
                e.unk8 = 0xA5;
                break;
            }
        }
    } else {
        if ((flags & 8) && actor) {
            u8 moved = 0;
            if (target->mPos.x != actor->mPos.x || target->mPos.y != actor->mPos.y) {
                moved = 1;
            }
            if (moved) {
                f32 angle;
                fn_800087E0(&angle, &target->mPos, &actor->mPos);
                if (!(((u8*)target)[0x23] & 0x10)) {
                    target->mFacing = angle;
                }
            }
        }
        e.mId = 0x62;
        f32 angle;
        AngleBetween(&angle, target, actor);
        e.unk4 = frame;
        *(f32*)&e.unk8 = angle;
    }
    e.unk4 = frame;
    target->StartEffect(&e);
    TakeDamage(t, target, actor, frame);
}

// Kind 2: a plain hit.
extern "C" void fn_3_DEDC(ActionTarget* t, CCreature* actor, int frame, const ActionParam* param) {
    CCreature* target = FindCreature(t->mId);
    if (t->unkA.unk0 == 1) {
        fn_3_DC14(t, actor, frame, param);
        return;
    }
    int shown = t->unkA.unk8;
    if (t->unkA.unkD & 1) {
        shown = -2;
    }
    u8 show = 1;
    if ((t->unkA.unkD & 1) && param->a == 5) {
        show = 0;
    }
    if (show) {
        EffectParam e;
        InitDamage(e);
        e.unkC = shown;
        e.unk10 = t->unkA.unkC;
        e.unk4 = frame;
        target->StartEffect(&e);
    }
    TakeDamage(t, target, actor, frame);
}

// Kind 5: a technique's hit, shown by the technique.
extern "C" void fn_3_DFF8(ActionTarget* t, CCreature* actor, int frame, const ActionParam* param) {
    if (t->unkA.unk0 == 1) {
        fn_3_DC14(t, actor, frame, param);
        return;
    }
    int shown = t->unkA.unk8;
    if (t->unkA.unkD & 1) {
        shown = -2;
    }
    int type = 0;
    switch (param->a) {
    case 1:
    case 3:
        switch (param->b) {
        case 0xBA:
        case 0xBD:
        case 0xBE:
        case 0xF2:
        case 0xF3:
            type = 1;
            break;
        case 0xBB:
            type = 2;
            break;
        case 0x97:
        case 0xBC:
            type = 3;
            break;
        case 0x83:
            type = 4;
            break;
        }
        break;
    }
    CCreature* target = FindCreature(t->mId);
    EffectParam e;
    if (type == 4) {
        e.mId = 0x69;
        e.unk4 = frame;
        e.unk8 = 0x9E;
        e.unkC = 0;
        e.unk10 = 0x21;
        e.unkC = shown;
        e.unk10 = t->unkA.unkC;
        e.unk8 = 0xA0;
        *(f32*)((u8*)&e + 0x14) = 2.0f;
        *(f32*)((u8*)&e + 0x18) = 0.2f;
        *(s16*)((u8*)&e + 0x1C) = 30;
    } else {
        InitDamage(e);
        e.unk4 = frame;
        e.unkC = shown;
        e.unk10 = t->unkA.unkC;
        switch (type) {
        case 0:
            e.unk8 = 0xA4;
            break;
        case 1:
            e.unk8 = 0xA1;
            break;
        case 2:
            e.unk8 = 0xA2;
            break;
        case 3:
            e.unk8 = 0xA3;
            break;
        case 5:
            e.unk8 = 0xAC;
            break;
        }
    }
    target->StartEffect(&e);
    TakeDamage(t, target, actor, frame);
}

// A field of the target's data, by offset from the target (placeholder for
// the union members not yet named).
#define TD(t, T, off) (*(T*)((u8*)(t) + (off)))

extern const int lbl_3_rodata_2691C; // (placeholder)

// Kinds 4 and 6: hits shown as 0xA6 and 0xA5.
static inline void ShowHit(ActionTarget* t, CCreature* target, CCreature* actor, int frame, int kind) {
    int shown = t->unkA.unk8;
    if (t->unkA.unkD & 1) {
        shown = -2;
    }
    EffectParam e;
    InitDamage(e);
    e.unk8 = kind;
    e.unk4 = frame;
    e.unkC = shown;
    e.unk10 = t->unkA.unkC;
    target->StartEffect(&e);
    TakeDamage(t, target, actor, frame);
}

extern "C" void fn_3_E240(ActionTarget* t, CCreature* actor, int frame, const ActionParam* param) {
    CCreature* target = FindCreature(t->mId);
    if (t->unkA.unk0 == 1) {
        fn_3_DC14(t, actor, frame, param);
        return;
    }
    ShowHit(t, target, actor, frame, 0xA6);
}

extern "C" void fn_3_E33C(ActionTarget* t, CCreature* actor, int frame, const ActionParam* param) {
    CCreature* target = FindCreature(t->mId);
    if (t->unkA.unk0 == 1) {
        fn_3_DC14(t, actor, frame, param);
        return;
    }
    ShowHit(t, target, actor, frame, 0xA5);
}

// Kind 3: a hit (0xA8 for techniques 0xB5-0xB9).
extern "C" void fn_3_E438(ActionTarget* t, CCreature* actor, int frame, const ActionParam* param) {
    CCreature* target = FindCreature(t->mId);
    if (t->unkA.unk0 == 1) {
        fn_3_DC14(t, actor, frame, param);
        return;
    }
    int shown = t->unkA.unk8;
    if (t->unkA.unkD & 1) {
        shown = -2;
    }
    EffectParam e;
    InitDamage(e);
    e.unk4 = frame;
    e.unkC = shown;
    e.unk10 = t->unkA.unkC;
    e.unk8 = 0xA7;
    switch (param->a) {
    case 1:
    case 3:
        if (param->b < 0xBA && param->b >= 0xB5) {
            e.unk8 = 0xA8;
        }
        break;
    }
    target->StartEffect(&e);
    TakeDamage(t, target, actor, frame);
}

// Kinds 8 and 9: a creature drained (0xC4).
extern "C" void fn_3_E578(ActionTarget* t, CCreature* actor, int frame, const ActionParam* param) {
    CCreature* target = FindCreature(t->mId);
    EffectParam e(0x63, 0x21);
    if (TD(t, s8, 0xE)) {
        e.unkC = lbl_3_rodata_2691C;
        e.unk10 = TD(t, int, 0x8);
        fn_3_24114(target, actor, TD(t, int, 0x8), TD(t, s16, 0xC), frame, 1);
    } else {
        e.unkC = lbl_3_rodata_268DC;
    }
    e.unk4 = frame;
    e.unk8 = 0xC4;
    target->StartEffect(&e);
}

// Kind 0xA: a creature drained by another, which gains.
extern "C" void fn_3_E640(ActionTarget* t, CCreature* actor, int frame, const ActionParam* param) {
    CCreature* target = FindCreature(t->mId);
    EffectParam e(0x63, 0x21);
    if (TD(t, s8, 0x12)) {
        e.unk8 = 0xC4;
        e.unkC = lbl_3_rodata_2691C;
        e.unk10 = TD(t, int, 0x8);
        fn_3_24114(target, actor, TD(t, int, 0x8), TD(t, s16, 0xE), frame, 1);
        fn_3_1F928(FindCreature(TD(t, u16, 0xC)), TD(t, s16, 0x10), frame);
    } else {
        e.unk8 = 0xDF;
        e.unkC = lbl_3_rodata_268DC;
    }
    e.unk4 = frame;
    target->StartEffect(&e);
}

// Up, down or level.
static inline int CompareKind(s16 a, s16 b) {
    if (a > b) {
        return 0xD5;
    }
    if (a < b) {
        return 0xD6;
    }
    return 0xD7;
}

// Kind 0xB: two creatures' values swapped.
extern "C" void fn_3_E724(ActionTarget* t, CCreature* actor, int frame, const ActionParam* param) {
    CCreature* target = FindCreature(t->mId);
    EffectParam e(0x63, 0x21);
    e.unk8 = CompareKind(TD(t, s16, 0xC), TD(t, s16, 0x10));
    e.unk4 = frame;
    e.unkC = (int)"\x83\x89\x83\x43\x83\x74\x82\xaa \x82\xa2\x82\xea\x82\xa9\x82\xed\x82\xc1\x82\xbd\x81\x49";
    target->StartEffect(&e);
    fn_3_1F928(target, TD(t, s16, 0xC), frame);
    target = FindCreature(TD(t, u16, 0x8));
    e.unk8 = CompareKind(TD(t, s16, 0xA), TD(t, s16, 0xE));
    target->StartEffect(&e);
    fn_3_1F928(target, TD(t, s16, 0xA), frame);
}

extern const int lbl_3_rodata_26920; // (placeholder)
extern const int lbl_3_rodata_26948;
extern const int lbl_3_rodata_2694C;
extern const int lbl_3_rodata_26950;
extern const int lbl_3_rodata_26C7C;
extern const int lbl_3_rodata_26C80;
extern "C" {
void fn_3_85F64(CCreature* c, s16 value); // (placeholder)
}

// Kind 0xC: two creatures' stats exchanged.
extern "C" void fn_3_E848(ActionTarget* t, CCreature* actor, int frame, const ActionParam* param) {
    CCreature* target = FindCreature(t->mId);
    CCreature* other = FindCreature(TD(t, u16, 0xC));
    EffectParam e(0x63, 0x21);
    if (TD(t, s8, 0x12)) {
        e.unkC = lbl_3_rodata_26920;
        e.unk10 = TD(t, int, 0x8);
        fn_3_85F64(target, TD(t, s16, 0xE));
        fn_3_85F64(other, TD(t, s16, 0x10));
        e.unk8 = 0xC0;
    } else {
        e.unkC = lbl_3_rodata_268DC;
    }
    e.unk4 = frame;
    target->StartEffect(&e);
}

extern "C" {
void fn_3_2C568(CMyPlayer* p, int amount, s16 delay); // sets the money (CMyPlayer_2.cpp)
void fn_3_2CF58(CMyPlayer* p, Item* item, s16 frames); // takes an item off (CMyPlayer_2.cpp)
CNetPlayer* fn_3_33654(CCreature* c);                  // as a remote player (CNetPlayer.cpp)
void fn_3_33318(CNetPlayer* p, int item, s16 frames);  // takes an item off (CNetPlayer.cpp)
}
CMyPlayer* ToMyPlayer(CControllablePlayer* player);


// Kind 0xD: money taken (0xB8; the local player's is set) or not (0xB9).
extern "C" void fn_3_E920(ActionTarget* t, CCreature* actor, int frame, const ActionParam* param) {
    CCreature* target = FindCreature(t->mId);
    EffectParam e(0x63, 0x21);
    e.unkC = (int)"";
    if (TD(t, u8, 0x10) == 0) {
        if (target->mType == 0x4011) {
            fn_3_2C568((CMyPlayer*)target, TD(t, int, 0xC), frame);
        }
        e.unk8 = 0xB8;
    } else {
        e.unk8 = 0xB9;
    }
    e.unk4 = frame;
    target->StartEffect(&e);
}

// Kind 0xE: 0xBA or 0xBB.
extern "C" void fn_3_E9DC(ActionTarget* t, CCreature* actor, int frame, const ActionParam* param) {
    CCreature* target = FindCreature(t->mId);
    EffectParam e(0x63, 0x21);
    e.unkC = (int)"";
    if (TD(t, u8, 0xA) == 0) {
        e.unk8 = 0xBA;
    } else {
        e.unk8 = 0xBB;
    }
    e.unk4 = frame;
    target->StartEffect(&e);
}

// Kind 0xF: an equipped item knocked off (0xBC) or not (0xBD).
extern "C" void fn_3_EA78(ActionTarget* t, CCreature* actor, int frame, const ActionParam* param) {
    CCreature* target = FindCreature(t->mId);
    EffectParam e(0x63, 0x21);
    if (TD(t, u8, 0x9) == 0) {
        switch (TD(t, u8, 0x8)) {
        case 0:
            e.unkC = lbl_3_rodata_26948;
            break;
        case 1:
            e.unkC = lbl_3_rodata_2694C;
            break;
        case 2:
            e.unkC = lbl_3_rodata_26950;
            break;
        }
        if (target->mType == 0x4011) {
            CMyPlayer* me = ToMyPlayer((CControllablePlayer*)target);
            fn_3_2CF58(me, me->GetEquipped(TD(t, u8, 0x8)), frame);
        } else if (target->mType == 0x4013) {
            CNetPlayer* other = fn_3_33654(target);
            fn_3_33318(other, ((u16*)((CCreature*)other)->GetWeapon())[TD(t, u8, 0x8)], frame);
        } else {
            while (true) {
            }
        }
        e.unk8 = 0xBC;
    } else {
        e.unk8 = 0xBD;
        e.unkC = (int)"";
    }
    e.unk4 = frame;
    target->StartEffect(&e);
}

// A remote player's equipment (at +0x418).
extern "C" void* fn_3_EBEC(u8* p) {
    return p + 0x418;
}

// Kind 0x10: healed (0xC1; 0xC2 for the 0x33 technique), or hurt when negative.
extern "C" void fn_3_EBF4(ActionTarget* t, CCreature* actor, int frame, const ActionParam* param) {
    CCreature* target = FindCreature(t->mId);
    int value = TD(t, int, 0x8);
    if (value >= 0) {
        EffectParam e(0x63, 0x21);
        e.unk4 = frame;
        e.unk8 = 0xC1;
        if (param->a == 1 && param->b == 0x33) {
            e.unk8 = 0xC2;
        }
        e.unkC = lbl_3_rodata_26C7C;
        e.unk10 = TD(t, int, 0x8);
        target->StartEffect(&e);
        fn_3_1F928(target, (s16)TD(t, int, 0xC), frame);
    } else {
        EffectParam e;
        InitDamage(e);
        e.unk8 = 0xAA;
        e.unkC = -value;
        e.unk4 = frame;
        target->StartEffect(&e);
        fn_3_24114(target, actor, -TD(t, int, 0x8), (s16)TD(t, int, 0xC), frame, 1);
    }
}

// Kind 0x11: power restored (0xC3).
extern "C" void fn_3_ED38(ActionTarget* t, CCreature* actor, int frame, const ActionParam* param) {
    CCreature* target = FindCreature(t->mId);
    EffectParam e(0x63, 0x21);
    e.unk4 = frame;
    e.unk8 = 0xC3;
    e.unkC = lbl_3_rodata_26C80;
    target->StartEffect(&e);
    fn_3_1F928(target, (s16)TD(t, int, 0x8), frame);
}

extern const int lbl_3_rodata_26918; // (placeholders)
extern const int lbl_3_rodata_26C84;
extern const int lbl_3_rodata_26C88;
extern const int lbl_3_rodata_26C8C;
extern const int lbl_3_rodata_26C94;
extern const int lbl_3_rodata_26C98;
extern const int lbl_3_rodata_26C9C;
extern "C" {
void fn_3_1F99C(CCreature* c, s16 value, s16 frame); // (CCreature.cpp)
void fn_3_1F9F8(CCreature* c, int value, s16 frame); // (CCreature.cpp)
}

// Kind 0x12: HP and power restored.
extern "C" void fn_3_EDD4(ActionTarget* t, CCreature* actor, int frame, const ActionParam* param) {
    CCreature* target = FindCreature(t->mId);
    EffectParam e(0x63, 0x21);
    e.unk4 = frame;
    e.unk8 = 0xC3;
    e.unkC = lbl_3_rodata_26C84;
    target->StartEffect(&e);
    fn_3_1F928(target, (s16)TD(t, int, 0x8), frame);
    fn_3_1F99C(target, (s16)TD(t, int, 0xC), frame);
}

// Kind 0x13: experience gained or lost.
extern "C" void fn_3_EE84(ActionTarget* t, CCreature* actor, int frame, const ActionParam* param) {
    CCreature* target = FindCreature(t->mId);
    EffectParam e(0x63, 0x21);
    e.unk4 = frame;
    int value = TD(t, int, 0x8);
    if (value > 0) {
        if (param->a == 1 && param->b == 0x11) {
            e.unk8 = 0xB6;
            e.unkC = lbl_3_rodata_26C94;
            e.unk10 = value;
        } else {
            e.unk8 = 0xB5;
            e.unkC = lbl_3_rodata_26C94;
            e.unk10 = TD(t, int, 0x8);
        }
    } else if (value < 0) {
        if (param->a == 1 && param->b == 0x11) {
            e.unk8 = 0xDF;
            e.unkC = lbl_3_rodata_26C98;
            e.unk10 = -value;
        } else if (param->a == 2 && param->b == 0x33) {
            e.unk8 = 0xDF;
            e.unkC = lbl_3_rodata_26C9C;
            e.unk10 = -TD(t, int, 0x8);
        } else {
            e.unk8 = 0xDF;
            e.unkC = lbl_3_rodata_26C98;
            e.unk10 = -TD(t, int, 0x8);
        }
    } else {
        return;
    }
    target->StartEffect(&e);
    fn_3_1F9F8(target, TD(t, int, 0xC), frame);
    int later = (s16)frame + 3;
    fn_3_1F928(target, TD(t, s16, 0x10), later);
    fn_3_1F99C(target, TD(t, s16, 0x12), later);
}

// Kind 0x14: a level change, with its stats (and the local player's money).
extern "C" void fn_3_F038(ActionTarget* t, CCreature* actor, int frame, const ActionParam* param) {
    CCreature* target = FindCreature(t->mId);
    EffectParam e;
    e.mId = 0x66;
    e.unk4 = frame;
    e.unk8 = TD(t, int, 0x8);
    e.unkC = TD(t, int, 0x14);
    target->StartEffect(&e);
    fn_3_1F9F8(target, TD(t, int, 0xC), frame);
    if (target->mType == 0x4011) {
        fn_3_2C568((CMyPlayer*)target, TD(t, int, 0x18), frame);
    }
    fn_3_1F928(target, TD(t, s16, 0x10), frame + 3);
    fn_3_1F99C(target, TD(t, s16, 0x12), frame);
}

// Kinds 0x19 and 0x1A: 0x6B, or 0xDF when it failed.
extern "C" void fn_3_F0EC(ActionTarget* t, CCreature* actor, int frame, const ActionParam* param) {
    CCreature* target = FindCreature(t->mId);
    if (t->mKind == 0x1A || TD(t, s8, 0x8)) {
        EffectParam e;
        e.unk4 = frame;
        e.mId = 0x6B;
        target->StartEffect(&e);
    } else {
        EffectParam e(0x63, 0x21);
        e.unkC = lbl_3_rodata_26918;
        e.unk8 = 0xDF;
        e.unk4 = frame;
        target->StartEffect(&e);
    }
}

// Kind 0x15: power gained (0xBE; 0xBF for the 0x33 technique).
extern "C" void fn_3_F19C(ActionTarget* t, CCreature* actor, int frame, const ActionParam* param) {
    CCreature* target = FindCreature(t->mId);
    EffectParam e(0x63, 0x21);
    e.unk4 = frame;
    e.unk8 = 0xBE;
    if (param->a == 1 && param->b == 0x33) {
        e.unk8 = 0xBF;
    }
    e.unkC = lbl_3_rodata_26C88;
    e.unk10 = TD(t, int, 0x8);
    target->StartEffect(&e);
    fn_3_1F99C(target, (s16)TD(t, int, 0xC), frame);
}

// Kind 0x16: power set.
extern "C" void fn_3_F26C(ActionTarget* t, CCreature* actor, int frame, const ActionParam* param) {
    CCreature* target = FindCreature(t->mId);
    EffectParam e(0x63, 0x21);
    e.unk4 = frame;
    e.unk8 = 0xBE;
    e.unkC = lbl_3_rodata_26C80;
    target->StartEffect(&e);
    fn_3_1F99C(target, (s16)TD(t, int, 0x8), frame);
}

// Kind 0x17: power drained (0xC0; 0xDF for the 0x10 technique).
extern "C" void fn_3_F308(ActionTarget* t, CCreature* actor, int frame, const ActionParam* param) {
    CCreature* target = FindCreature(t->mId);
    EffectParam e(0x63, 0x21);
    e.unk4 = frame;
    e.unk8 = 0xC0;
    if (param->a == 1 && param->b == 0x10) {
        e.unk8 = 0xDF;
    }
    e.unkC = lbl_3_rodata_26C8C;
    e.unk10 = TD(t, int, 0x8);
    target->StartEffect(&e);
    fn_3_1F99C(target, (s16)TD(t, int, 0xC), frame);
}
