// An area's or a dungeon's mark on the god's world map (server): its map
// record (the areas' and the dungeons' tables), hit testing within 16
// pixels, and drawing it with the number of players in its zones (an
// area counts all the zones of its tile). Names are placeholders.
// NONMATCHING: HitTest (93%) loads at->x early; Draw (99.6%): mInfo should
// stay in r3 (x r4, y r5); ours gives it r5. Batch 60 tried: an info local
// (pointer or reference), separate x/y and pos stores, chained or comma
// declarations, pos.x/pos.y tests without x/y, and autowrap --pairs.
#include "types.h"
static const u32 sRodataMask[2] = {0xEBEBEBE6, 0x10101010};
#include "game/common.h"
#include "game/SCreature.h"
#include "game/GodState.h"

#define HANG() while (true) {}

extern const GodAreaInfo lbl_4_rodata_26BB8[]; // the areas
extern const GodAreaInfo lbl_4_rodata_27A90[]; // the dungeons
extern const int lbl_4_rodata_266A0[];         // each map's area tile
extern "C" {
GodZone* fn_4_57FA4(int zone);
#define fn_4_E6C7C ZonePlayerCount__FP4Zone
int fn_4_E6C7C(GodZone* zone); // its player count
}
extern "C" double __frsqrte(double);

static inline f32 SqrtF(f32 x) {
    volatile f32 y;
    if (x > 0.0f) {
        double guess = __frsqrte((double)x);
        guess = 0.5 * guess * (3.0 - guess * guess * x);
        guess = 0.5 * guess * (3.0 - guess * guess * x);
        guess = 0.5 * guess * (3.0 - guess * guess * x);
        y = (f32)(x * guess);
        return y;
    }
    return x;
}

void GodDrawMarker(int kind, ScreenPos* at, u32 count, u8 blink, u8 occupied); // unk_0A4860

void GodAreaTile::GetPos(ScreenPos* out) {
    if (mInfo == 0) {
        HANG();
    }
    out->x = mInfo->mX;
    out->y = mInfo->mY;
}

GodAreaTile::GodAreaTile(int area) {
    mInfo = &lbl_4_rodata_26BB8[area];
    mTile = area;
    mIsArea = 1;
}

GodAreaTile::GodAreaTile(u32 dungeon) {
    mInfo = &lbl_4_rodata_27A90[dungeon];
    mTile = dungeon;
    mIsArea = 0;
}

u8 GodAreaTile::HitTest(ScreenPos* at) {
    Vec2 p(mInfo->mX, mInfo->mY);
    f32 dx = p.x - at->x;
    f32 dy = p.y - at->y;
    return SqrtF(dx * dx + dy * dy) < 16.0f;
}

void GodAreaTile::Draw() {
    s8 occupied = 0;
    int count = 0;
    ScreenPos pos;
    s16 x = pos.x = mInfo->mX;
    s16 y = pos.y = mInfo->mY;
    if (x == 0 && y == 0) {
        return;
    }
    if (mInfo->mZone != -1) {
        if (!mIsArea) {
            GodZone* zone = fn_4_57FA4(mInfo->mZone);
            if (zone != 0 && (count = fn_4_E6C7C(zone)) > 0) {
                occupied = 1;
            }
        } else {
            GodZone* mine = fn_4_57FA4(mInfo->mZone);
            int tile = lbl_4_rodata_266A0[mInfo->mZone];
            for (int i = 0; i < 0x146; i++) {
                if (tile == lbl_4_rodata_266A0[i]) {
                    GodZone* z = fn_4_57FA4(i);
                    if (z != 0) {
                        count += fn_4_E6C7C(z);
                        if (mine == z && fn_4_E6C7C(z) != 0) {
                            occupied = 1;
                        }
                    }
                }
            }
            if (mInfo->mKind == 2 && count > 0) {
                occupied = 1;
            }
        }
    }
    ScreenPos at = pos;
    GodDrawMarker(mInfo->mKind, &at, count, mBlink != 0, occupied != 0);
    mBlink = 0;
}

int GodAreaTile::GetZone() {
    return mInfo->mZone;
}

GodAreaTile::~GodAreaTile() {}

const char* GodAreaTile::Label() {
    return mInfo->mName;
}
