// The sentinel's flash (alone and client): every target is hit (the last
// one 40 frames later), and the screen flashes from black to white and
// back over frames 92-135; the camera pulls back when the local player is
// an ally.
// NONMATCHING: Enter (99.9%): the camera pointer goes in r25 here, r27 in the
// original (as in MotionStateCCFeatSentinelZapWidely).
#include "game/StateCC.h"
#include "game/Camera.h"
#include "game/Effect.h"

extern "C" {
void fn_80029A78(int sound, int volume, int pan, int a, int b, int c); // play a sound
void fn_80030CE8(int layer, int on);                                 // screen fade on
void fn_80030D6C(int layer, const Color* color);                      // screen fade colour
void fn_800309F4(int layer);                                          // screen fade off
Color fn_80007D08(const Color& a, const Color& b, f32 t);             // colour lerp
extern const char* const gMsgSentinelFlash;                               // placeholder name

// System state (main.dol). Placeholder layout.
struct SystemState {
    /* 0x00 */ int mMode;
    /* 0x04 */ u8 unk4[0x84];
    /* 0x88 */ int mFlash;
};
extern SystemState lbl_804605AC;
}
extern CCreature* gLocalPlayer;

// Unreferenced in this unit; kept as in the original.
static const u32 sSentinelFlashUnk[6] = {0, 0, 6, 0, 0xEBEBEBE6, 0x10101010};
static const EffectSpec sFlashSpec = {0x67D, 0, 0, 1.0f, 0, 1, 1, 0, 1, 0};

class MotionStateCCFeatSentinelFlash : public MotionStateCCTechnique {
public:
    MotionStateCCFeatSentinelFlash(int technique, const ActionTargetList* targets);
    virtual void Update(CCreature* owner);
    virtual void Enter(CCreature* owner);
    virtual void Exit(CCreature* owner);
    virtual int GetId();

    /* 0x3F4 */ s8 mCameraMoved;
};

MotionStateCCFeatSentinelFlash::MotionStateCCFeatSentinelFlash(int technique, const ActionTargetList* targets)
    : MotionStateCCTechnique(technique, targets) {
    mCameraMoved = 0;
}

void MotionStateCCFeatSentinelFlash::Enter(CCreature* owner) {
    Prepare(owner);
    u32 last;
    int frame = mPlayer.GetFrame();
    last = mTargets.mCount - 1;
    for (u32 i = 0; i < last; i++) {
        mTargets[i].Apply(owner, frame, &mParam);
    }
    mTargets[last].Apply(owner, (s16)(frame + 40), &mParam);
    lbl_804605AC.mFlash = 1;
    fn_80030CE8(3, 1);
    fn_80030D6C(3, &COLOR_BLACK);
    EffectSpec spec = sFlashSpec;
    EffectPtr<EffectCCr> flash;
    flash.Set(new (4) EffectCCr(&spec, owner));
    if (flash.mEffect) {
        flash.mEffect->mFollow = 1;
    }
    fn_80029A78(0x1E9, 100, 0x40, 0, 0, 0);
    if (owner->IsAlly(gLocalPlayer)) {
        CameraFollow* follow = &gCamera.mFollow;
        follow->SetDistance(250.0f, 9, -1);
        follow->SetPitch(-40.0f, 9, -1);
        Vec3 offset(0.0f, 5.0f, -10.0f);
        follow->MoveTo(&offset, 9, -1);
        mCameraMoved = 1;
    }
}

void MotionStateCCFeatSentinelFlash::Update(CCreature* owner) {
    if ((s16)mPlayer.CurFrame() == 0) {
        FloatText* text = &owner->mFloatText;
        text->ShowParamColored(gMsgSentinelFlash, gFloatTextColor);
    }
    Color color;
    color.r = 0;
    color.g = 0;
    color.b = 0;
    color.a = 0;
    int cur = mPlayer.CurFrame();
    s16 frame = cur;
    if (cur <= 92) {
        color = COLOR_BLACK;
    } else if (frame < 97) {
        color = fn_80007D08(COLOR_BLACK, COLOR_WHITE, (frame - 92.0f) / 5.0f);
    } else if (frame <= 100) {
        color = COLOR_WHITE;
    } else if (frame < 135) {
        color = fn_80007D08(COLOR_WHITE, COLOR_BLACK, (frame - 100.0f) / 35.0f);
    } else {
        color = COLOR_BLACK;
    }
    fn_80030CE8(3, 1);
    fn_80030D6C(3, &color);
    MotionStateCCMES::Update(owner);
}

void MotionStateCCFeatSentinelFlash::Exit(CCreature* owner) {
    fn_800309F4(3);
    if (mCameraMoved) {
        gCamera.mFollow.Reset();
    }
    MotionStateCCMES::Exit(owner);
}

int MotionStateCCFeatSentinelFlash::GetId() {
    return 0x4B;
}
