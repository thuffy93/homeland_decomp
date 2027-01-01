// A white screen flash (alone and client): at its start frame the camera
// shakes around the point, then the screen fades from white over three
// frames.
#include "game/Effect.h"
#include "game/Camera.h"

extern "C" {
void SetLayerColorMode(int layer, int on);            // screen fade on (main.dol)
void SetLayerColor(int layer, const Color* color); // screen fade colour (main.dol)
void ClearScreenLayer(int layer);                    // screen fade off (main.dol)

// System state (main.dol). Placeholder layout.
struct SystemState {
    /* 0x00 */ int mMode;
    /* 0x04 */ u8 unk4[0x84];
    /* 0x88 */ int mFlash;
};
extern SystemState gScreenLayers;
}

EffectFlash::EffectFlash(s16 frame, Vec3 pos) {
    Setup(frame, &pos);
}

EffectFlash::~EffectFlash() {
    ClearScreenLayer(3);
}

void EffectFlash::Setup(s16 start, const Vec3* pos) {
    mStart = start;
    mPos = *pos;
}

u8 EffectFlash::Update() {
    u8 done = 0;
    if (mTime >= mStart) {
        if (mTime == mStart && Begin(&mPos)) {
            return 1;
        }
        done = Draw();
    }
    mTime++;
    return done;
}

u8 EffectFlash::Draw() {
    u32 t = (s16)(mTime - mStart);
    if (t >= 3) {
        ClearScreenLayer(3);
        return 1;
    }
    u8 level = (3 - t) * 0xFF / 3;
    Color color(level, level, level, 0xFF);
    gScreenLayers.mFlash = 1;
    SetLayerColorMode(3, 1);
    SetLayerColor(3, &color);
    return 0;
}

bool EffectFlash::Begin(const Vec3* pos) {
    Vec2 at(pos->x, pos->z);
    return gCamera.mFollow.ShakeAt(&at, 37.5f);
}
