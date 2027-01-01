// MotionPlayer (client and alone): plays a motion on a creature: picks the
// motion's definition for the creature's kind, starts its effects and
// sounds, shows or hides the player's weapon and shield, and counts it
// down a frame at a time. Placeholder names.
#include "types.h"
#ifdef MODULE_ALONE
#include "alone/MotionPlayer.h"
#endif
#include "game/StateCC.h"
#include "game/Effect.h"
#include "game/common.h"

extern "C" {
void* memcpy(void* dst, const void* src, u32 n);
f32 GetColorKeysEnd(const void* keys);                        // a colour fade's start (main.dol)
void SampleColorKeys(Color* out, f32 t, const void* keys);    // the colour along it
extern MotionDef gMotionDefs[];              // gMotionDefs
}
void CreatureEffect(CCreature* c, int anim, u8 priority, int mode, bool hold, int arg, int speed);
void PlaySoundAt(int sound, const Vec3& pos, u8 volume, s16 delay);

// A motion's definitions: the first and how many (one per creature kind).
struct MotionDefRange {
    int mFirst;
    s16 mCount;
};
extern "C" const MotionDefRange gMotionDefRanges[];

void MotionEffectStart(int motion, CCreature* creature);
void MotionEffectSound(int motion, CCreature* creature);

extern "C" MotionDef* MotionDefAt(int index) {
    if (index >= 0x1B0) {
        while (true) {
        }
    }
    return &gMotionDefs[index];
}

// The definition of a motion for a creature kind.
extern "C" int MotionDefForKind(int motion, int kind) {
    if (motion >= 0xE0) {
        while (true) {
        }
    }
    if (kind == 0) {
        while (true) {
        }
    }
    u8 code = gCreatureKindTable[kind];
    const MotionDefRange* r = &gMotionDefRanges[motion];
    if (r->mCount == 1) {
        return r->mFirst;
    }
    for (int i = 0; i < r->mCount; i++) {
        if (code == gMotionDefs[r->mFirst + i].mKind) {
            return r->mFirst + i;
        }
    }
    for (int i = 0; i < r->mCount; i++) {
        if (gMotionDefs[r->mFirst + i].mKind == 0xFF) {
            return r->mFirst + i;
        }
    }
    return r->mFirst;
}

static inline int KindOf(CCreature* c) {
    int kind = c->mModel->mKind;
    return kind ? kind : c->mModelId;
}

extern "C" u8 MotionAnimPriority(MotionPlayer* p) {
    if (p->mIndex >= 0x165) {
        return 1;
    }
    if (p->mMotion == 0 || p->mMotion == 1) {
        return 1;
    }
    return 2;
}

MotionPlayer::MotionPlayer() {}

void MotionPlayer::Start(int motion, CCreature* creature) {
    mMotion = motion;
    mIndex = MotionDefForKind(motion, KindOf(creature));
    mCurFrame = 0;
    const MotionDef* def = MotionDefAt(mIndex);
    memcpy(Def(), def, 0x80);
    mCreature = creature;
    CCreature* c = mCreature;
    if (c->mType & 0x10) {
        switch (Def()->mShow & 3) {
        case 1:
            ((AppearanceCPlayer*)c->mModel)->SetWeaponShow(1);
            break;
        case 2:
            ((AppearanceCPlayer*)c->mModel)->SetWeaponShow(2);
            break;
        case 0:
            ((AppearanceCPlayer*)c->mModel)->SetWeaponShow(0);
            break;
        }
        switch (Def()->mShow & 0xC) {
        case 0:
        case 4:
            ((AppearanceCPlayer*)c->mModel)->SetShieldShow(0);
            break;
        case 8:
            ((AppearanceCPlayer*)c->mModel)->SetShieldShow(1);
            break;
        }
    }
    MotionEffectStart(mMotion, mCreature);
    MotionEffectSound(mMotion, mCreature);
}

void MotionEffectStart(int motion, CCreature* creature) {
    const MotionDef* def = MotionDefAt(MotionDefForKind(motion, KindOf(creature)));
    for (u32 i = 0; i < 2; i++) {
        const EffectSpec* spec = (const EffectSpec*)def->mEffects[i];
        EffectPtr<EffectCCr> e;
        e.mEffect = 0;
        if ((u32)spec->mId == 0xFFFFFFFF) {
            break;
        }
        e.Set(new (4) EffectCCr(spec, creature));
    }
}

void MotionEffectSound(int motion, CCreature* creature) {
    MotionDef* def = MotionDefAt(MotionDefForKind(motion, KindOf(creature)));
    for (u32 i = 0; i < 2; i++) {
        if (def->mSounds[i].mId != -1) {
            PlaySoundAt(def->mSounds[i].mId, creature->GetPosition(), def->mSounds[i].mVolume, def->mSounds[i].mDelay);
        }
    }
}

extern "C" void PlayMotionDefEffect(MotionPlayer* p, MotionDef* def);

#pragma push
#pragma opt_common_subs off
u8 MotionPlayer::IsDone() {
    if (!mCreature) {
        return 0;
    }
    PlayMotionDefEffect(this, Def());
    if (GetColorKeysEnd(Def()->mColorKeys) >= 0.0f) {
        Color color;
        Appearance* model = mCreature->mModel;
        SampleColorKeys(&color, mCurFrame, Def()->mColorKeys);
        model->SetColor(Def()->mColorSlot, &color);
    }
    mCurFrame++;
    Def()->mEnd--;
    Def()->mLength--;
    Def()->mFrame--;
    if (Def()->mLength == 0) {
        return 1;
    }
    return 0;
}
#pragma pop

// The definition's creature effect, when its end frame comes.
extern "C" void PlayMotionDefEffect(MotionPlayer* p, MotionDef* def) {
    if (def->mEnd == 0 && def->mEffect) {
        if (((CreatureStatus*)p->mCreature->GetStatus())->unk2[0] == 3 && p->mMotion >= 0x77 && p->mMotion <= 0x89) {
            return;
        }
        s16 a = def->mEffectFrames;
        CreatureEffect(p->mCreature, def->mEffect, MotionAnimPriority(p), def->mEffectMode, a == 0, a, 1);
    }
}

void MotionPlayer::Stop() {
    CCreature* c = mCreature;
    if (c) {
        if ((c->mType & 0x10) && c->mModel) {
            ((AppearanceCPlayer*)c->mModel)->SetWeaponShow(0);
            ((AppearanceCPlayer*)c->mModel)->SetShieldShow(0);
        }
        if (GetColorKeysEnd(Def()->mColorKeys) >= 0.0f) {
            mCreature->mModel->SetColor(0, &COLOR_WHITE);
        }
        mCreature = 0;
    }
}

s16 MotionPlayer::GetFrame() {
    return gMotionDefs[mIndex].mFrame;
}

s16 MotionPlayer::GetLength() {
    return gMotionDefs[mIndex].mLength;
}

int MotionPlayer::GetEndFrame() {
    return gMotionDefs[mIndex].mEnd;
}

s16 MotionLength(int motion, int kind) {
    return MotionDefAt(MotionDefForKind(motion, kind))->mFrame;
}

int MotionParam6(int motion, int kind) {
    return MotionDefAt(MotionDefForKind(motion, kind))->mCameraFrames;
}

int MotionParam8(int motion, int kind) {
    return MotionDefAt(MotionDefForKind(motion, kind))->mBandTopColor;
}

int MotionParamC(int motion, int kind) {
    return MotionDefAt(MotionDefForKind(motion, kind))->mBandMiddleColor;
}

int MotionParam10(int motion, int kind) {
    return MotionDefAt(MotionDefForKind(motion, kind))->mBandBottomColor;
}
