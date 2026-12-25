// The zone's camera-side helpers (client and alone; gCamera is the
// zone): its map, the zone cells (32 points with an ID and a value), the
// route nodes' flags, and the nearest creature in the way of a point.
// Placeholder names. The alone and server units also hold the
// host's FindSpotNear and the places' names.
#include "types.h"
#ifdef MODULE_SERVER
#include "server/ZoneCameraHelpers.h"
#endif
#ifdef MODULE_ALONE
#include "alone/ZoneCameraHelpers.h"
#endif
#include "game/Zone.h"
#include "game/CCreature.h"
#include "game/TargetFilter.h"
#include "game/common.h"

extern "C" {
u8 IsCreatureBlockingAt(CCreature* self, const Vec2* to, CCreature* other, int mode); // whether other is in the way
f32 Vec2Distance(const Vec2* a, const Vec2* b); // the distance between two points
}
u8 RouteLink(CameraField* f, u16 node, u16* to, u16* how); // SerLoader.cpp


// Zone::mLoader's offset.
static const int kLoaderOffset = ZONE_SLOTS * 4 + 4;

static inline Zone* ZoneOf(Camera* camera) {
    return (Zone*)camera;
}


static inline u32 NodeCount(CameraField* f) {
    return f->mRoute.mPointCount + f->mRoute.mMarkerCount + f->mRoute.mAreaCount + f->mRoute.mSpotCount;
}

CameraField* Camera::GetField() {
    // The loaded flag is read as a byte of the zone (as an offset, not
    // through the map member, which would fold into one lbzu).
    if (!((u8*)this)[kLoaderOffset]) {
        return 0;
    }
    return &ZoneOf(this)->mLoader;
}

extern "C" {
u8 AddZoneTargetPoint(Camera* camera, const Vec3* pos, u16 id, f32 value) {
    Zone* zone = ZoneOf(camera);
    if (zone->mCellCount < 0x20) {
        *(Vec3*)&zone->mCells[zone->mCellCount].m0 = *pos;
        zone->mCells[zone->mCellCount].mC = id;
        zone->mCells[zone->mCellCount].m10 = value;
        zone->mCellCount++;
        return 1;
    }
    return 0;
}

u8 RemoveZoneTargetPoint(Camera* camera, u16 id) {
    Zone* zone = ZoneOf(camera);
    for (int i = 0; i < zone->mCellCount; i++) {
        if (zone->mCells[i].mC == id) {
            for (i++; i < zone->mCellCount; i++) {
                zone->mCells[i - 1].m0 = zone->mCells[i].m0;
                zone->mCells[i - 1].m4 = zone->mCells[i].m4;
                zone->mCells[i - 1].m8 = zone->mCells[i].m8;
                zone->mCells[i - 1].mC = zone->mCells[i].mC;
                zone->mCells[i - 1].m10 = zone->mCells[i].m10;
            }
            zone->mCellCount--;
            return 1;
        }
    }
    return 0;
}

void SetZoneRouteNode(Camera* camera, u16 node, u8 used, u32 kind) {
    CameraField* f = &ZoneOf(camera)->mLoader;
    if (node >= NodeCount(f)) {
        while (true) {
        }
    }
    f->mRoute.mNodes[node].mUsed = used;
    f->mRoute.mNodes[node].mKind = kind;
}

// Clears the nodes without a link.
void ClearUnlinkedRouteNodes(Camera* camera) {
    Zone* zone = ZoneOf(camera);
    u32 n = NodeCount(&zone->mLoader);
    for (u32 i = 0; i < n; i++) {
        u16 to;
        u16 how;
        if (!RouteLink(&zone->mLoader, i, &to, &how)) {
            zone->mLoader.mRoute.mNodes[(u16)i].mUsed = 0;
        }
    }
}

// The nearest creature in the way of at.
#ifndef MODULE_SERVER // (not in the server's copy)
CCreature* FindNearestBlockingCreature(Camera* camera, CCreature* self, const Vec2* at, int level) {
    CreatureIter it = CreatureIter(camera);
    CCreature* c;
    CCreature* best = 0;
    f32 bestDist = -1.0f;
    while (it.mCur < it.mEnd) {
        c = *it.mCur;
        if (c != self && IsCreatureBlockingAt(self, at, c, level)) {
            f32 d = Vec2Distance(&c->mPos, at);
            if (bestDist < 0.0f || bestDist > d) {
                bestDist = d;
                best = c;
            }
        }
        it.Next();
    }
    return best;
}
#endif
}

#if defined(MODULE_ALONE) || defined(MODULE_SERVER)
class SZone;
class SCreature;
u8 CanWalkTo(SCreature* c, SZone* zone, const Vec2* to, int flag); // Creature_2.cpp
extern "C" int FindFreePos__FP9CCreatureP4Vec2iiP4Vec2PfiiffUs(CCreature* c, Vec2* out, int a, SZone* area, const Vec2* from, const f32* angle, int tries, int b, f32 range,
                f32 step, u16 exclude); // Creature_2.cpp

extern "C" char* strcpy(char* dst, const char* src);

// A free spot for c near to, searching rings step apart up to range: to
// itself if c can walk there, else the first free position on a ring.
// FindSpotNear(SZone*, Vec2*, SCreature*, const Vec2*, f32*, f32, f32), defined
// with C linkage so that it stays in address order with the fn_3_ ones.
extern "C" u8 FindSpotNear__FP5SZoneP4Vec2P9SCreaturePC4Vec2Pfff(SZone* zone, Vec2* out, SCreature* c, const Vec2* to, f32* angle, f32 range, f32 step) {
    f32 r;
    for (r = 0.0f; r <= range; r += step) {
        if (r == 0.0f) {
            if (CanWalkTo(c, zone, to, 0)) {
                *out = *to;
                return 1;
            }
        } else if (FindFreePos__FP9CCreatureP4Vec2iiP4Vec2PfiiffUs((CCreature*)c, out, 1, zone, to, angle, 8, 0, r, 0.3926991f, 0xFFFF)) {
            return 1;
        }
    }
    return 0;
}

// The places' names, by number (generated from the original's data; the last two are null and
// not used by PlaceName).
extern "C" const char* sPlaceNames[0x148] = {
    "かり",
    "かり",
    "かり",
    "かり",
    "かり",
    "かり",
    "かり",
    "クローツむら",
    "かり",
    "クローツむら",
    "クローツむら",
    "クローツむら",
    "クローツむら",
    "クローツむら",
    "クローツむら",
    "クローツむら",
    "クローツへいげん",
    "かり",
    "きよめのいずみ",
    "きよめのいずみ",
    "いずみのどうくつ",
    "かり",
    "トコヤミのおくち",
    "トコヤミのどうくつ",
    "ホロのこみち",
    "ホロのもりのおく",
    "カネルへいげん",
    "カネルはんとう",
    "カネルかいどう",
    "にじのいせき",
    "いやしのもり",
    "もりのおく",
    "もりのどうくつ １かい",
    "もりのどうくつ ２かい",
    "どうくつ おくち",
    "めいかいのもり １かい",
    "めいかいのもり ２かい",
    "かり",
    "カネルのまち",
    "カネルのまち",
    "カネルのまち",
    "カネルのまち",
    "カネルのまち",
    "カネルのまち",
    "カネルのまち",
    "カネルのまち",
    "カネルのまち",
    "カネルのまち",
    "カネルのまち",
    "カネルとしょかん １かい",
    "カネルとしょかん ２かい",
    "カネルとしょかん ちか１かい",
    "カネルとしょかん ちかどう",
    "カネルのまち",
    "カネルのまち",
    "ちかどう カネルがわ",
    "ちかどう しょもつこ",
    "ちかどう ウルがわ",
    "かり",
    "ウルいせき",
    "ウルいせき",
    "ウルいせき",
    "ウルいせき",
    "ウルいせき",
    "ウルいせき",
    "ウルいせき",
    "ウルいせき",
    "ウルいせき",
    "ウルいせき",
    "ウルめいきゅう いりぐち",
    "ウルめいきゅう １かい",
    "ウルめいきゅう ２かい",
    "ウルめいきゅう ３かい",
    "ウルめいきゅう ４かい",
    "ウルめいきゅう ５かい",
    "ウルめいきゅう ６かい",
    "ウルめいきゅう ７かい",
    "ウルめいきゅう ８かい",
    "イルミナかいどう",
    "トモダチのほこら",
    "かり",
    "イルミナのまち",
    "イルミナのまち",
    "イルミナのまち",
    "イルミナのまち",
    "イルミナのまち",
    "イルミナのまち",
    "イルミナのまち",
    "かり",
    "かり",
    "かり",
    "かり",
    "かり",
    "かぜのみさき",
    "かり",
    "キロのまち",
    "キロのまち",
    "キロのまち",
    "キロのまち",
    "キロのまち",
    "キロのまち",
    "キロのまち",
    "キロのまち",
    "キロのまち",
    "キロのまち",
    "キロのまち",
    "バケモノやしき",
    "キロへいげん",
    "キロのいわば",
    "キロのぬまち",
    "エルドローラ",
    "かり",
    "かり",
    "エルドローラ",
    "エルドローラ",
    "かり",
    "かり",
    "バルクかいどう",
    "かり",
    "キロかいどう",
    "アプリカントかいどう",
    "キロこうざん あと",
    "キロこうざん １かい",
    "キロこうざん ２かい",
    "キロこうざん ３かい",
    "キロこうざん ４かい",
    "だいくうどう",
    "キロこうざん おくち",
    "アプリカントへいげん",
    "パルマーラへいげん",
    "おうけのたに",
    "ググールのどうくつ １かい",
    "ググールのどうくつ ２かい",
    "アプリカント",
    "ちびっこ アプリカント",
    "アプリカント",
    "アプリカント そうこ",
    "アプリカントタワー",
    "チビッコめいろ",
    "パルマーラ",
    "かり",
    "トレックやま",
    "１かい ぬけみち",
    "２かい ぬけみち",
    "３かい ぬけみち",
    "トレックやま さんぷく",
    "トレックやま ５かい",
    "トレックやま ６かい",
    "トレックやま ７かい",
    "トレックやま ちょうじょう",
    "トレックやま",
    "ポルカへつづくみち",
    "ポルカのもり きた",
    "ポルカのもり みなみ",
    "ポルカのむら",
    "ポルカのみさき",
    "ついらくげんば",
    "バルクさばく",
    "とうぞくだんアジト",
    "さばくのいせき １かい",
    "さばくのいせき ２かい",
    "ぎしきのま",
    "かり",
    "バルクのまち",
    "バルクのまち",
    "バルクのまち",
    "バルクのまち",
    "バルクのまち",
    "バルクのまち",
    "バルクのまち",
    "バルクのまち",
    "バルクのまち",
    "バルクのまち",
    "バルクのまち",
    "バルクのまち",
    "バルクのまち",
    "バルクのまち",
    "バルクのまち",
    "バルクのまち",
    "バルクのしろ",
    "エントランス",
    "えっけんのま",
    "ほうもつこ",
    "ちかろう",
    "かくしつうろ",
    "ココットのもり",
    "ココットむら いりぐち",
    "ココットむら",
    "アリジジのどうくつ",
    "アリジジホール",
    "エルザ",
    "エルザ",
    "エルザ",
    "エルザ いりぐち",
    "エルザ ひろま",
    "コントロールルーム",
    "エルザタワー １かい",
    "エルザタワー ２かい",
    "エルザタワー ３かい",
    "エルザタワー ４かい",
    "エルザタワー ５かい",
    "エルザタワー ６かい",
    "エルザタワー ７かい",
    "エルザタワー ８かい",
    "エルザタワー ９かい",
    "エルザタワー １０かい",
    "ロムサイト",
    "ロムサイト ないぶ",
    "レムル",
    "ハカセのいえ",
    "レムルのたに １かい",
    "レムルのたに ２かい",
    "レムルのたに ３かい",
    "レムルのたに ４かい",
    "かり",
    "クジラじま",
    "クジラじま",
    "クジラじま",
    "ユメのせかい",
    "ユメのせかい",
    "ユメのせかい",
    "ユメのせかい",
    "ユメのせかい",
    "ユメのせかい",
    "ユメのせかい",
    "ユメのせかい",
    "ユメのせかい",
    "ユメのせかい",
    "ユメのせかい",
    "ユメのせかい",
    "ユメのせかい",
    "ユメのせかい",
    "ユメダマリへつづくみち",
    "ユメダマリ",
    "ユメダマリへのみち みずいろ",
    "ユメダマリへのみち きいろ",
    "ユメダマリへのみち あお",
    "ユメダマリへのみち むらさき",
    "ユメダマリへのみち あか",
    "ユメダマリへのみち みどり",
    "ユメダマリへのみち いりぐち",
    "かり",
    "かり",
    "かり",
    "かり",
    "かり",
    "かり",
    "かり",
    "かり",
    "かり",
    "かり",
    "かり",
    "ムゲンソウのどうくつ １かい",
    "ムゲンソウのどうくつ ２かい",
    "ムゲンソウのどうくつ ３かい",
    "かり",
    "ドラクロのせいち",
    "かり",
    "はこぶね",
    "クエスターパーク",
    "ビッグかみさまのま",
    "ドラクロおうのま",
    "かり",
    "かり",
    "かり",
    "かり",
    "かり",
    "かり",
    "かり",
    "かり",
    "かり",
    "かり",
    "かり",
    "かり",
    "かり",
    "かり",
    "かり",
    "かり",
    "かり",
    "かり",
    "かり",
    "かり",
    "かり",
    "かり",
    "かり",
    "かり",
    "かり",
    "かり",
    "かり",
    "かり",
    "かり",
    "かり",
    "かり",
    "かり",
    "かり",
    "かり",
    "かり",
    "かり",
    "かり",
    "かり",
    "かり",
    "かり",
    "かり",
    "かり",
    "かり",
    "かり",
    "かり",
    "かり",
    "かり",
    "かり",
    "かり",
    "かり",
    "かり",
    "かり",
    "かり",
    "かり",
    "かり",
    "かり",
    "かり",
    "かり",
    "かり",
    "かり",
    "かり",
    "かり",
    "かり",
    "かり",
};
#endif
static char sPlaceName[0x2C]; // PlaceName's (the client's copy has it too, without the function)

#if defined(MODULE_ALONE) || defined(MODULE_SERVER)
// The name of a place (-1: none).
extern "C" const char* PlaceName(int id) {
    sPlaceName[0] = 0;
    if (id == -1) {
        return sPlaceName;
    }
    if (id >= 0x146) {
        for (;;) {
        }
    }
    if (id < 0) {
        for (;;) {
        }
    }
    strcpy(sPlaceName, sPlaceNames[id]);
    return sPlaceName;
}
#endif
