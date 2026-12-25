// A creature on the god view (server): its speech balloon (the server's
// Balloon, which has no Draw), a map position that follows the creature
// (at up to its walking speed, or an eighth of the way when far behind),
// hit testing and drawing on the map. The gActingList creature calls
// forward to the balloon. Names are placeholders.
#include "types.h"
static const u32 sRodataHead[2] = {0, 0};
static const u32 sRodataHead6[2] = {6, 0};
static const u32 sRodataMask[2] = {0xEBEBEBE6, 0x10101010};
#include "game/common.h"
#include "game/SCreature.h"
#include "game/GodState.h"

#define HANG() while (true) {}

extern "C" {
f32 Vec2Distance(const Vec2* from, const Vec2* to);              // the distance
void fn_800087E0(f32* angle, const Vec2* from, const Vec2* to); // the angle from one point to another
void StepAlongAnglePtr(Vec2* pos, const f32* angle, f32 distance);    // moves pos along an angle
void UpdateBalloonTimers(Balloon* b, SCreature* owner);                   // the server balloon's update
void ClearBalloonLog(Balloon* b);
void FinishBalloonMessage(Balloon* b);
void FinishBalloonTyping(Balloon* b);
void StartBalloonMessage(Balloon* b, s16 a, const void* msg, int c, int d, u8 e);
void ClearBalloonMessage(Balloon* b);
}
void GodDrawCreature(SCreature* c, ScreenPos* at); // GodMapScreen
void DrawMapBalloon(Balloon* b, const Vec2* pos, SCreature* owner); // GodBalloon

// Hidden on the map (the flags at +0x21).
#define IS_HIDDEN(f) ((((f) >> 4) & 1) || ((f) & 0x20) || ((f) & 0x40))

GodCreature::GodCreature(SCreature* creature) {
    mCreature = creature;
    mId = creature->mId;
    creature->mHitTimer = 0;
    mPos = mCreature->mPos;
}

const char* GodCreature::Label() {
    SCreature* c = mCreature;
    if ((int)c->mModelId != 0x248) {
        if (IS_HIDDEN(c->mFlags21)) {
            return 0;
        }
    }
    return c->GetName();
}

u8 GodCreature::HitTest(ScreenPos* at) {
    f32 dx = mPos.x - at->x;
    f32 dy = mPos.y - at->y;
    if (dx < 5.0f && dx > -5.0f && dy < 2.0f && dy > -9.0f) {
        return 1;
    }
    return 0;
}

void GodCreature::Draw() {
    if (IS_HIDDEN(mCreature->mFlags21)) {
        return;
    }
    ScreenPos at;
    at.x = mPos.x;
    at.y = mPos.y;
    ScreenPos copy = at;
    GodDrawCreature(mCreature, &copy);
}

void GodCreature::DrawBalloon() {
    SCreature* c = mCreature;
    if ((int)c->mModelId != 0x248) {
        if (IS_HIDDEN(c->mFlags21)) {
            return;
        }
    }
    Vec2 pos;
    pos.x = mPos.x;
    pos.y = mPos.y;
    DrawMapBalloon(&mBalloon, &pos, mCreature);
}

void GodCreature::GetPos(ScreenPos* out) {}

u16 GodCreature::GetId() {
    return mId;
}

// The creature's id read through an inline: the original compares it as the
// second operand.
static inline u16 IdOf(const SCreature* c) {
    return c->mId;
}

void GodCreature::Update() {
    if (IdOf(mCreature) != mId) {
        HANG();
    }
    Vec2 to(mCreature->mPos.x, mCreature->mPos.y);
    f32 x0 = mPos.x;
    f32 y0 = mPos.y;
    f32 dist = Vec2Distance(&mPos, &to);
    if (dist > 8.0f * mCreature->Base()->WalkSpeed(0)) {
        f32 angle;
        fn_800087E0(&angle, &mPos, &to);
        StepAlongAnglePtr(&mPos, &angle, dist / 8.0f);
    } else if (dist > mCreature->Base()->WalkSpeed(0)) {
        f32 speed = mCreature->Base()->WalkSpeed(0);
        f32 angle;
        fn_800087E0(&angle, &mPos, &to);
        StepAlongAnglePtr(&mPos, &angle, speed);
    } else {
        mPos.x = to.x;
        mPos.y = to.y;
    }
    mDelta = Vec2(mPos.x - x0, mPos.y - y0);
    SAccountPlayer* p = AsAccountPlayer(mCreature);
    if (p != 0) {
        mBalloon.mWidth = p->mClient != 0 ? 0x14 : mBalloon.Width();
    }
    UpdateBalloonTimers(&mBalloon, mCreature);
}

void GodCreature::Say(const void* msg, int unused) {
    ClearBalloonMessage(&mBalloon);
    mBalloon.Set(msg);
}

void GodCreature::SetIcons(const u16* ids) {
    for (int i = 0; ids[i] != 0; i++) {
        if (ids[i] == 0xFFFF) {
            mBalloon.ClearIcon();
        } else {
            mBalloon.AddIcon(ids[i]);
        }
    }
}

void GodCreature::Balloon8FC8() {
    ClearBalloonLog(&mBalloon);
}

// A bool cast (not `!= 0`) gives the original's subic/subfe + clrlwi.
void GodCreature::Show(const void* msg, int a, int b) {
    StartBalloonMessage(&mBalloon, (s16)a, msg, 1, 0, (bool)(s8)b);
}

void GodCreature::Open() {
    mBalloon.mShown = 1;
    mBalloon.mShowTimer = 0;
    mBalloon.Set("");
    mBalloon.mShowTimer = 0;
}

void GodCreature::Balloon923C() {
    FinishBalloonMessage(&mBalloon);
}

void GodCreature::Balloon9270() {
    FinishBalloonTyping(&mBalloon);
}

void GodCreature::Balloon93F4() {
    ClearBalloonMessage(&mBalloon);
}

void GodCreature::ClearTimer() {
    mBalloon.mShowTimer = 0;
}

void GodCreature::Close() {
    mBalloon.Set("");
    mBalloon.mShown = 0;
}

void GodCreature::Clear() {
    mBalloon.Clear();
}

GodCreature::~GodCreature() {}
