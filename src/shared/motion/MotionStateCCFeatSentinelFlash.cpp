// The sentinel's flash (alone and client): every target is hit (the last
// one 40 frames later), and the screen flashes from black to white and
// back over frames 92-135; the camera pulls back when the local player is
// an ally.
#include "game/StateCC.h"
#include "game/Camera.h"
#include "game/Effect.h"

extern "C" {
void QueueSound(int sound, int volume, int pan, int a, int b, int c); // play a sound
void SetLayerColorMode(int layer, int on);                                 // screen fade on
void SetLayerColor(int layer, const Color* color);                      // screen fade colour
void ClearScreenLayer(int layer);                                          // screen fade off
Color BlendColors(const Color& a, const Color& b, f32 t);             // colour lerp
extern const char* const gMsgSentinelFlash;                               // placeholder name

// System state (main.dol). Placeholder layout.
struct SystemState {
    /* 0x00 */ int mMode;
    /* 0x04 */ u8 unk4[0x84];
    /* 0x88 */ int mFlash;
};
extern SystemState gScreenLayers;
}
extern CCreature* gLocalPlayer;

// Unreferenced in this unit; kept as in the original.
static const u32 sSentinelFlashUnk[6] = {0, 0, 6, 0, 0xEBEBEBE6, 0x10101010};
static const EffectSpec sFlashSpec = {0x67D, 0, 0, 1.0f, 0, 1, 1, 0, 0, 1};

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
    CameraFollow* follow;
    s16 frame = mPlayer.GetFrame();
    last = mTargets.mCount - 1;
    for (u32 i = 0; i < last; i++) {
        mTargets[i].Apply(owner, frame, &mParam);
    }
    mTargets[last].Apply(owner, frame + 40, &mParam);
    gScreenLayers.mFlash = 1;
    SetLayerColorMode(3, 1);
    SetLayerColor(3, &COLOR_BLACK);
    EffectSpec spec = sFlashSpec;
    EffectPtr<EffectCCr> flash;
    flash.Set(new (4) EffectCCr(&spec, owner));
    if (flash.mEffect) {
        flash.mEffect->mFollow = 1;
    }
    QueueSound(0x1E9, 100, 0x40, 0, 0, 0);
    if (owner->V64(gLocalPlayer)) {
        follow = &gCamera.mFollow;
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
        color = BlendColors(COLOR_BLACK, COLOR_WHITE, (frame - 92.0f) / 5.0f);
    } else if (frame <= 100) {
        color = COLOR_WHITE;
    } else if (frame < 135) {
        color = BlendColors(COLOR_WHITE, COLOR_BLACK, (frame - 100.0f) / 35.0f);
    } else {
        color = COLOR_BLACK;
    }
    SetLayerColorMode(3, 1);
    SetLayerColor(3, &color);
    MotionStateCCMES::Update(owner);
}

void MotionStateCCFeatSentinelFlash::Exit(CCreature* owner) {
    ClearScreenLayer(3);
    if (mCameraMoved) {
        gCamera.mFollow.Reset();
    }
    MotionStateCCMES::Exit(owner);
}

int MotionStateCCFeatSentinelFlash::GetId() {
    return 0x4B;
}
