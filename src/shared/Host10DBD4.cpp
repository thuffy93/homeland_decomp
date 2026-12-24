// A zone's spawn event (alone unk_10DBD4, server unk_065B88; SZone holds
// sixteen, SCreature.h's ZoneEvent): up to five weighted entries (a script
// class and a kind), a timer, and the number spawned so far. Each period
// it asks the zone script ("checkSpawn"), picks an entry by weight, finds
// a free point away from the players and spawns the creature there.
// Names other than ZoneEvent::Init are placeholders.
// NONMATCHING: EventTrySpawn (99.8%): the loop's hoisted `team + 2` and `p` have
// each other's registers (r26, r27). Not it: p declared elsewhere, an accessor on
// ObjectRange for it, the team test or the near test in an inline, the loop in one
// (which loses the hoisted 50.0f), a named team + 2, continue, two returns. mvit/homeland
// gets it exact with p wrapped in a one-member struct; not used, there is no reason for one.
// The server's EventAverageLevel (98%): register order.
#include "types.h"
#include "game/common.h"
#include "game/Angle.h"

#define HANG() while (true) {}

// The head of HostRodata.h's constants only (this unit has no table).
static const u32 sRodataHead[2] = {0, 0};
static const u32 sRodataHead6[2] = {6, 0};

#ifdef MODULE_SERVER
#define ZONE_FRAME 0x518 // SZone: frames since the last update
#define ZONE_MAP 0x104
#define C_SPAWN 0x4 // the server's creature has 4 more bytes before these
#define PLAYER_MAX 0x23
#else
#define C_SPAWN 0
#define PLAYER_MAX 0x12
#define ZONE_FRAME 0x4D8
#define ZONE_MAP 0xC0
#endif

struct ScriptClass;
class SCreature {
public:
    void SetFacing(f32* angle);
};

struct ScriptValue {
    ScriptValue() {}

    int mRaw;

    static ScriptValue Make(int raw);
    int ToInt() const;
};

class SZone {
public:
    ScriptValue CallMethod(const char* name, int argc, ScriptValue* args);
    SCreature* Spawn(ScriptClass* cls, int kind, int a, int b, f32 x, f32 y);
    u8 PickPos(int kind, u16 entry, int flag, Vec2* out);
};

struct ObjectRange {
    ObjectRange(void* table, int from, int count);
    void Next();

    SCreature** mBegin;
    SCreature** mEnd;
    SCreature** mCur;
};

// What FindPlace needs (the place, its size and how to search).
struct PlaceArgs {
    SZone* mZone;
    Vec2 mPos;
    f32 m0C;
    f32 m10;
    f32 mSize;
    f32 mSpread;
    int mTries;
    int m20;
    int m24;
    u16 m28;
    s16 m2A;
};

f32 GetModelSize(int kind);

// Where a spot search stands (as Creature_2.cpp's SpotState).
struct SpotState {
    /* 0x00 */ Vec2 mPos;
    /* 0x08 */ u8 mOutside;
    /* 0x0C */ u32 mRing;
    /* 0x10 */ u32 mStep;
    /* 0x14 */ s8 mRestart;
    /* 0x15 */ s8 mOtherSide;
};
u8 WorldQuery1();
int TeamCall1173DC(s16 map);
f32 NormalizeAngle(f32 angle);

extern "C" {
int fn_8001A938(void* rng, int lo, int hi); // a random int in [lo, hi]
f32 RandomRangeF32(void* rng, f32 lo, f32 hi); // a random float
f32 Vec2Distance(const Vec2* from, const Vec2* to); // the distance
#ifdef MODULE_SERVER
u8 fn_4_E5B24(PlaceArgs* args, SpotState* st, f32 size);
#define FindSpawnPlace fn_4_E5B24
#else
u8 fn_2_1F9DC(PlaceArgs* args, SpotState* st, f32 size);
#define FindSpawnPlace fn_2_1F9DC
#endif
}
extern u8 lbl_801ACAA4[]; // the random generator

#ifndef MODULE_SERVER
// The saved players' positions (SaveLoad14A8CC.cpp).
struct SaveEntry {
    void* mCreature;
    s16 mKind;
    u8 unk6[2];
    Vec2 mPos;
    u8 unk10[4];
};
extern SaveEntry sEntries[];
u8 SaveIdle();
#endif

struct SpawnEntry {
    ScriptClass* mClass;
    int mKind;
    u16 mWeight;
};

struct ZoneEvent {
    void Init(SZone* zone);

    /* 0x00 */ SZone* mZone;
    /* 0x04 */ u16 mId; // 0xFFFF: unused
    /* 0x06 */ u16 mPeriod; // seconds
    /* 0x08 */ u16 mMax;
    /* 0x0A */ u16 mCount;
    /* 0x0C */ int mTimer;
    /* 0x10 */ SpawnEntry mEntries[5];
    /* 0x4C */ int mEntryCount;
};

void ZoneEvent::Init(SZone* zone) {
    mZone = zone;
    mId = 0xFFFF;
    mTimer = 0;
    mEntryCount = 0;
    mCount = 0;
}

bool EventHasEntries(ZoneEvent* ev) {
    return ev->mEntryCount != 0;
}

// The zone script decides whether to spawn now.
u8 EventCheckSpawn(ZoneEvent* ev) {
    ScriptValue arg = ScriptValue::Make((ev->mId << 2) | 1);
    ScriptValue r = ev->mZone->CallMethod("checkSpawn", 1, &arg);
    u8 ok = r.ToInt() != 0;
    return ok;
}

// Picks an entry by weight.
int EventPick(ZoneEvent* ev) {
    int total = 0;
    for (int i = 0; i < ev->mEntryCount; i++) {
        total += ev->mEntries[i].mWeight;
    }
    int r = fn_8001A938(lbl_801ACAA4, 0, total - 1);
    for (int j = 0; j < ev->mEntryCount; j++) {
        if (r < ev->mEntries[j].mWeight) {
            return j;
        }
        r -= ev->mEntries[j].mWeight;
    }
    HANG();
}

void Host10DD30(void* p, s16 id, u16 period, s16 max) {
    ZoneEvent* ev = (ZoneEvent*)p;
    ev->mId = id;
    ev->mPeriod = period;
    ev->mMax = max;
    ev->mTimer = ev->mPeriod * 30;
}

void EventAddEntry(ZoneEvent* ev, ScriptClass* cls, int kind, u16 weight) {
    if (ev->mEntryCount >= 5) {
        return;
    }
    SpawnEntry* e = &ev->mEntries[ev->mEntryCount];
    e->mClass = cls;
    e->mKind = kind;
    e->mWeight = weight;
    ev->mEntryCount++;
}

void EventTrySpawn(ZoneEvent* ev);

void Host10DD80(void* p) {
    ZoneEvent* ev = (ZoneEvent*)p;
    if (ev->mCount < ev->mMax) {
        EventTrySpawn(ev);
    }
}

// Spawns an entry near a position.
SCreature* EventSpawnAt(ZoneEvent* ev, const Vec2* pos, int b) {
    SpawnEntry* e = &ev->mEntries[EventPick(ev)];
    f32 size = GetModelSize(e->mKind);
    SpotState st;
    PlaceArgs args;
    args.mZone = ev->mZone;
    args.mPos.x = pos->x;
    args.mPos.y = pos->y;
    args.m0C = 0.0f;
    args.m10 = 0.0f;
    args.mSize = 2.0f;
    args.mSpread = 0.34906587f;
    args.mTries = 2;
    args.m20 = 9;
    args.m24 = 3;
    args.m28 = 0xFFFF;
    args.m2A = -1;
    st.mRestart = 1;
    if (FindSpawnPlace(&args, &st, size) == 0) {
        return 0;
    }
    return ev->mZone->Spawn(e->mClass, e->mKind, 0, b, st.mPos.x, st.mPos.y);
}

// A random facing.
static inline Angle RandomFacing() {
    Angle a;
    a.value = NormalizeAngle(RandomRangeF32(lbl_801ACAA4, 0.0f, 6.2831855f));
    return a;
}

// Spawns an entry at a free zone point, away from the players (and from
// the players of the zone's team).
void EventTrySpawn(ZoneEvent* ev) {
    if (!EventCheckSpawn(ev)) {
        return;
    }
    u8* p;
    SpawnEntry* e = &ev->mEntries[EventPick(ev)];
    Vec2 pos;
    if (!ev->mZone->PickPos(e->mKind, ev->mId, 0, &pos)) {
        return;
    }
    int team = -1;
    if (WorldQuery1()) {
        team = TeamCall1173DC(*(int*)((u8*)ev->mZone + ZONE_MAP));
    }
#ifndef MODULE_SERVER
    if (!SaveIdle() && Vec2Distance(&pos, &sEntries[0].mPos) <= 50.0f) {
        return;
    }
#endif
    ObjectRange r = ObjectRange(ev->mZone, 0, PLAYER_MAX);
    for (; r.mCur < r.mEnd; r.Next()) {
        p = (u8*)*r.mCur;
        if (*(void**)(p + 0x4EC) != 0 && Vec2Distance(&pos, (Vec2*)(p + 0x28)) <= 50.0f) {
            if (team == -1 || team == -2 || team != (s8)p[0x4C]) {
                return;
            }
        }
    }
    SCreature* c = ev->mZone->Spawn(e->mClass, e->mKind, 0, 0, pos.x, pos.y);
    if (c == 0) {
        return;
    }
    if (!(*(u16*)((u8*)c + 4) & 0x20)) { // spawned creatures always have it
        HANG();
    }
    Angle angle = RandomFacing();
    c->SetFacing(&angle.value);
    *(u16*)((u8*)c + 0x494 + C_SPAWN) = ev->mId;
    *(f32*)((u8*)c + 0x498 + C_SPAWN) = pos.x;
    *(f32*)((u8*)c + 0x49C + C_SPAWN) = pos.y;
    ((u8*)c)[0x48F + C_SPAWN] = 1;
    ev->mCount++;
}

void Host10E0B0(void* p) {
    ZoneEvent* ev = (ZoneEvent*)p;
    if (ev->mCount != 0) {
        ev->mCount--;
    }
}

void EventTick(ZoneEvent* ev) {
    if (ev->mId != 0xFFFF) {
        ev->mTimer -= *(int*)((u8*)ev->mZone + ZONE_FRAME);
        if (ev->mTimer <= 0) {
            Host10DD80(ev);
            ev->mTimer = ev->mPeriod * 30;
        }
    }
}

#ifdef MODULE_SERVER
struct MonsterStats {
    u8 unk0[4];
    int mLevel;
    u8 unk8[0x24];
};
extern const MonsterStats gMonsterStats[]; // kinds 0x27-0x147

// The entries' average monster level (server only).
int EventAverageLevel(ZoneEvent* ev) {
    int sum = 0;
    for (int i = 0; i < ev->mEntryCount; i++) {
        int kind = ev->mEntries[i].mKind;
        if (kind < 0x27 || kind > 0x147) {
            HANG();
        }
        sum = (f32)sum + (f32)gMonsterStats[kind - 0x27].mLevel;
    }
    return sum / ev->mEntryCount;
}
#endif
