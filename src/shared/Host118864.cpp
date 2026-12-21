// The jailbreak-capture mode's state (alone unk_118864, server unk_0ACABC):
// which switch points are taken, the doors they open, the prisoners'
// random names, and the onJailbreakCapture* script calls. The tables are
// this unit's .rodata (referenced by their labels for now). Callees without
// stable names go through game/ScriptBuiltinCallees.h. Names are
// placeholders.
// NONMATCHING: WorldCallG (99.7%) and FindCaptureTarget (98.6%), register
// numbering only. WorldCallG: the zone list's Add gets the added value and its
// result in r10/r9 where the original has r9/r10; tricks.py's identity wrapper
// on the argument (zones.Add(Id(CAPTURE_ZONES[i]))) makes it exact, so the
// value reached Add through some inline. Not found: u8 Add (the MapSet of
// ZoneManager1088DC.cpp), const T& parameters, a named value or result, a
// pointer walk. FindCaptureTarget: c should be coloured before field, pt and
// i; wrapping both FieldMark calls in an inline (field, pt->mArea, &c->mPos)
// gives 99.1% but nothing in the code shows such a helper. Declaring the
// locals at the top in other orders did not help. The .rodata is generated
// (Host118864.rodata.inc) and matches.
#include "types.h"
#include "game/common.h"
#include "game/TeamPool.h"
#include "game/SCreature.h"
#include "game/ScriptBuiltinCallees.h"

// main.dol: reads size bytes from a stream (declared through its alone
// address so renames follow)
extern "C" void SBC_8001878C(class mpsStream* s, void* dst, int size);

#define HANG() while (true) {}

#ifdef MODULE_SERVER
#define PLAYER_MAX 0x23
#else
#define PLAYER_MAX 0x12
#endif

struct Camera;
class mpsStream {
public:
    void ReadU8(u8* out);
    void WriteU8(u8 value);
    void WriteData(void* data, u32 size);
};
struct ScriptObj {
    void AddWait(void* fn, void* arg);
};
struct ScriptValue {
    ScriptValue() {}
    int mRaw;
    void Make(int raw);
};

struct CreatureIter {
    CreatureIter(Camera* area);
    CreatureIter(void* table, int from, int count);
    void Next();

    void** mBegin;
    void** mEnd;
    void** mCur;
};

struct PoolView {
    u8 unk0[4];
    u8* mCells;
    u8 unk8[4];
    int mCellSize;
};

struct PoolIter {
    PoolIter(void* array, int start, int count, int kind);
    void Next();
    void* Get() { return mArray->mCells + mIndex * mArray->mCellSize; }

    PoolView* mArray;
    int unk4;
    int unk8;
    int mEnd;
    int mIndex;
};

struct CellIter {
    CellIter(void* array, int start, int count);
    void Next();
    void* Get() { return mArray->mCells + mIndex * mArray->mCellSize; }

    PoolView* mArray;
    int unk4;
    int mEnd;
    int mIndex;
};

// Up to N values, each added once.
template <typename T, int N>
struct UniqueList {
    UniqueList() { mCount = 0; }
    int IndexOf(T v) {
        for (int i = 0; i < mCount; i++) {
            if (v == mItems[i]) {
                return i;
            }
        }
        return -1;
    }
    bool Add(T v) {
        if (IndexOf(v) >= 0) {
            return false;
        }
        if (mCount < N) {
            mItems[mCount++] = v;
            return true;
        }
        return false;
    }

    T mItems[N];
    int mCount;
};


struct RandomName {
    char mText[0xC];
};
void MakeRandomNames(RandomName* names, int count);
void ClearItemFlags(int id);
f32 GetDirAngle(s8 dir);
bool IsAngleNear(f32 a, f32 b, f32 tolerance);
class CCreature;
void AngleBetween(f32* out, CCreature* from, CCreature* to);
u8 FieldMark(CameraField* field, u16 node, Vec2* pos); // SerLoader.cpp

// A capture setting (rodata 5F9F0, indexed by gHostValue).
struct HostEntry {
    int m0;
    u16 m4;
    u8 unk6[2];
    int m8;
};

// A point of a capture target (0x18 bytes).
struct TargetPoint {
    int mDir;         // facing (one of the 8 directions)
    u16 mArea;
    u8 unk6[2];
    int* mPartners;   // prisoner ids that must not reach it as well
    u32 mPartnerCount;
    int mDoor;        // -1: none
    u8 mDoorOpen;     // the door state it needs
    u8 unk15[3];
};

// A capture target (rodata 60D70, 30 of them).
struct CaptureTarget {
    TargetPoint* mPoints;
    u32 mCount;
    int unk8;
    int mSwitch; // the switch point that alerts these prisoners
};

// A switch point (rodata 60F50) and a door (rodata 60F70).
struct SwitchPoint {
    int mZone;
    u16 mEvent;
    u8 unk6[2];
};
struct Door {
    int mZone;
    u16 mOpen;
    u16 mClosed;
};


extern u8 gNetObjects[];

void WorldCallH(void* a);
void* WorldObject13C(void* o);
int ScriptRawOf(void* p);
void StartCaptureScript(void* a, int b);
void CaptureDone();
void CallCaptureSub(SZone* zone);
void ClearDoorFlags();
void ResetCapture();
void InitRandomNames();
void ApplyDoor(u32 door, void* zone, int quiet);
HostEntry* WorldEntry();
const CaptureTarget* GetCaptureTarget(u32 i);

static inline bool BitTest(const s8* bits, u32 i) {
    return (1 << (i & 7)) & (s8)bits[i >> 3];
}

// N bits with checked access.
template <int N>
struct BitSet {
    BitSet() {
        for (int i = (N + 7) / 8 - 1; i >= 0; i--) {
            mBits[i] = 0;
        }
    }
    u8 Test(u32 i) const {
        if (i >= N) {
            HANG();
        }
        return (mBits[i >> 3] & (1 << (i & 7))) != 0;
    }
    void Set(u32 i, bool on) {
        if (i >= N) {
            HANG();
        }
        if (on) {
            mBits[i >> 3] |= 1 << (i & 7);
        } else {
            mBits[i >> 3] &= ~(1 << (i & 7));
        }
    }
    void Toggle(u32 i) {
        if (i >= N) {
            HANG();
        }
        Set(i, !Test(i));
    }

    s8 mBits[(N + 31) / 32 * 4]; // whole words; only (N + 7) / 8 bytes used
};

// This unit's .rodata (generated), read through these.
#include "shared/Host118864.rodata.inc"
#define CAPTURE_ZONES (sCaptureZones.typed)
#define CAPTURE_SETTINGS (sCaptureSettings.typed)
#define CAPTURE_TARGETS (sCaptureTargets.typed)
#define SWITCH_POINTS (sSwitchPoints.typed)
#define DOORS (sDoors.typed)

// This unit's .bss after game/common.h's statics and the REL prefix block.
static u8 sUnused[0xC]; // unreferenced (fills the .bss before the names)
static RandomName sPrisonerNames[4];
BitSet<4> gHostFlags;            // the 4 switch points' taken bits
static BitSet<12> sDoorBits;     // the 12 doors' open bits
int gHostValue;                  // the current capture setting (0-2)
s8 gCaptureWaiting;              // waiting for onJailbreakCaptureMain

// The team pool's destructor and its nodes' (game/TeamPool.h).
TeamPool::~TeamPool() {}

TeamNode::~TeamNode() {
    mUsed = 0;
    mNext = 0;
}

TeamNode::TeamNode() {
    mUsed = 0;
}

void WorldCallA(void* a) {
    InitRandomNames();
    gHostFlags.mBits[0] = 0;
    WorldCallH(0);
    ClearDoorFlags();
    ResetCapture();
    ClearItemFlags(0x91);
}

void ClearDoorFlags() {
    for (int i = 1; i >= 0; i--) {
        sDoorBits.mBits[i] = -1;
    }
}

void ResetCapture() {
    SBC_A5788();
}

int IsCaptureZone(int zone) {
    for (int i = 0; i < 10; i++) {
        if (zone == CAPTURE_ZONES[i]) {
            return 1;
        }
    }
    return 0;
}

static inline u8 IsSwitchTaken(u32 i) {
    if (i >= 4) {
        HANG();
    }
    return gHostFlags.Test(i);
}

static inline void ApplySwitch(u32 i, SZone* zone) {
    const SwitchPoint* s = &SWITCH_POINTS[i];
    if (s->mZone == zone->mMap) {
        if (IsSwitchTaken(i)) {
            zone->SlotOn(s->mEvent, 0, 0, 0);
        } else {
            zone->OnTimer(s->mEvent);
        }
    }
}

void ReadState(mpsStream* s) {
    for (int i = 0; i < 4; i++) {
        SBC_8001878C(s, &sPrisonerNames[i], sizeof(RandomName));
    }
    SBC_8001878C(s, &gHostFlags, 1);
    SBC_8001878C(s, &sDoorBits, 2);
    u8 v;
    s->ReadU8(&v);
    gHostValue = v;
}

void WriteState(mpsStream* s) {
    for (int i = 0; i < 4; i++) {
        s->WriteData(&sPrisonerNames[i], sizeof(RandomName));
    }
    s->WriteData(&gHostFlags, 1);
    s->WriteData(&sDoorBits, 2);
    s->WriteU8(gHostValue);
}

void WorldCallB(void* p) {
    u32 i;
    for (i = 0; i < 4; i++) {
        ApplySwitch(i, (SZone*)p);
    }
    for (i = 0; i < 12; i++) {
        const Door* d = &DOORS[i];
        if (d->mZone == ((SZone*)p)->mMap) {
            ApplyDoor(i, p, 0);
        }
    }
}

void InitRandomNames() {
    MakeRandomNames(sPrisonerNames, 4);
}

void* WorldCallC(void* a) {
    return &sPrisonerNames[(int)a];
}

void* FindPrisoner(Camera* area, int id) {
    CreatureIter it = CreatureIter(area);
    for (; it.mCur < it.mEnd; it.Next()) {
        void* o = *it.mCur;
        if (*((u8*)o + 0x23) & 8) {
            void* c = WorldObject13C(o);
            if (id == *(int*)((u8*)c + 0x480)) {
                return c;
            }
        }
    }
    return 0;
}

static inline void ApplyEntry(void* player, const HostEntry* e) {
    SBC_C0148((int)player, e->m0, e->m4, e->m8, 1);
}

void WorldCallH(void* a) {
    if ((u32)a < 3) {
        gHostValue = (int)a;
        HostEntry* e = WorldEntry();
        PoolIter it = PoolIter(gNetObjects, 0, PLAYER_MAX, 0x8011);
        for (; it.mIndex < it.mEnd; it.Next()) {
            ApplyEntry(it.Get(), e);
        }
    }
}

HostEntry* WorldEntry() {
    return (HostEntry*)&CAPTURE_SETTINGS[gHostValue];
}

const CaptureTarget* GetCaptureTarget(u32 i) {
    if (i >= 30) {
        HANG();
    }
    return &CAPTURE_TARGETS[i];
}

void* FindCaptureTarget(void* p) {
    SCitizen* self = (SCitizen*)p;
    CameraField* field = ((Camera*)self->mZone)->GetField();
    const CaptureTarget* t = GetCaptureTarget(self->mCapture);
    TargetPoint* pt = t->mPoints;
    for (u32 i = 0; i < t->mCount; i++, pt++) {
        Angle dir;
        dir.value = GetDirAngle(pt->mDir);
        if (IsAngleNear(self->mFacing, dir.value, *(const f32*)&sJail5F9A0)) {
            if (pt->mDoor == -1 || pt->mDoorOpen != sDoorBits.Test(pt->mDoor)) {
                CreatureIter it = CreatureIter(self->mZone, 0, PLAYER_MAX);
                for (; it.mCur < it.mEnd; it.Next()) {
                    CCreature* c = (CCreature*)*it.mCur;
                    if (FieldMark(field, pt->mArea, &c->mPos)) {
                        u32 k;
                        for (k = 0; k < pt->mPartnerCount; k++) {
                            CCreature* other = (CCreature*)FindPrisoner((Camera*)self->mZone, pt->mPartners[k]);
                            if (other == 0) {
                                HANG();
                            }
                            if (other != 0 && FieldMark(field, pt->mArea, &other->mPos)) {
                                f32 angle;
                                AngleBetween(&angle, other, c);
                                if (IsAngleNear(angle, dir.value, *(const f32*)&sJail5F9A4)) {
                                    break;
                                }
                            }
                        }
                        if (k >= pt->mPartnerCount) {
                            return c;
                        }
                    }
                }
            }
        }
    }
    return 0;
}

// The creature as a citizen (type bit 0x40), else 0.
static inline SCitizen* AsCitizen(Creature* c) {
    return (c->mType & 0x40) ? (SCitizen*)c : 0;
}

void WorldCallD(void* a) {
    int i = (int)a;
    u8 taken = IsSwitchTaken(i);
    if (!taken) {
        SZone* zone = (SZone*)SBC_1017EC((void*)SWITCH_POINTS[i].mZone);
        if (zone != 0) {
            gHostFlags.Set(i, 1);
            zone->SlotOn(SWITCH_POINTS[i].mEvent, 0, 0, 0);
            CreatureIter it = CreatureIter((Camera*)zone);
            for (; it.mCur < it.mEnd; it.Next()) {
                SCitizen* c = AsCitizen((Creature*)*it.mCur);
                if (c != 0 && c->mCapture != -1) {
                    int sw = GetCaptureTarget(c->mCapture)->mSwitch;
                    if (sw == i) {
                        SBC_C8428(c);
                    }
                }
            }
        }
    }
}

void WorldCallF(int a, int b) {
    StartCaptureScript((void*)a, b);
    void* zone = *(void**)((u8*)a + 0x110);
    for (int i = 0; i < 10; i++) {
        void* z = (void*)SBC_1017EC((void*)CAPTURE_ZONES[i]);
        if (z != 0 && z != zone) {
            CallCaptureSub((SZone*)z);
        }
    }
}

void StartCaptureScript(void* a, int b) {
    SZone* zone = *(SZone**)((u8*)a + 0x110);
    ScriptValue args[2];
    args[0].mRaw = -1;
    args[1].mRaw = -1;
    ScriptValue v;
    v.Make(ScriptRawOf((u8*)a + 0x60));
    args[0] = v;
    ScriptValue w;
    w.Make(ScriptRawOf((u8*)b + 0x60));
    args[1] = w;
    ScriptObj* obj = zone->CallScript("onJailbreakCaptureMain", 2, args, 2);
    gCaptureWaiting = 1;
    obj->AddWait((void*)CaptureDone, 0);
}

void CaptureDone() {
    gCaptureWaiting = 0;
}

void CallCaptureSub(SZone* zone) {
    if (zone->mState == SZone::kStateRunning) {
        zone->CallScript("onJailbreakCaptureSub", 0, 0, 2);
    }
}

void WorldCallG(void* a) {
    if ((u32)gHostValue < 3) {
        CellIter it = CellIter(gNetObjects, 0, PLAYER_MAX);
        for (; it.mIndex < it.mEnd; it.Next()) {
            SCreature* player = (SCreature*)it.Get();
            player->mParams.ClearAll();
            player->mParams.ShowCC1C0();
        }
        UniqueList<int, 40> zones;
        for (int i = 0; i < 10; i++) {
            if (!zones.Add(CAPTURE_ZONES[i])) {
                HANG();
            }
        }
        SBC_109580(zones.mItems, CAPTURE_SETTINGS[gHostValue].m0, 0, 0, 1, CAPTURE_SETTINGS[gHostValue].m4, 0);
        ClearDoorFlags();
        ResetCapture();
        for (int j = 0; j < 10; j++) {
            SZone* zone = (SZone*)SBC_1017EC((void*)CAPTURE_ZONES[j]);
            if (zone != 0) {
                zone->SetFlag538();
            }
        }
    }
}

#pragma push
#pragma opt_dead_assignments off
void WorldCallE(void* a, void* p) {
    SZone* zone = (SZone*)p;
    u32 door = (u32)a;
    if (door >= 12) {
        HANG();
    }
    const Door* d = &DOORS[door];
    if (d->mZone == zone->mMap) {
        sDoorBits.Toggle(door);
        ApplyDoor(door, zone, 1);
    }
}
#pragma pop

void ApplyDoor(u32 door, void* p, int quiet) {
    SZone* zone = (SZone*)p;
    if (door >= 12) {
        HANG();
    }
    const Door* d = &DOORS[door];
    if (d->mZone == zone->mMap) {
        if (door >= 12) {
            HANG();
        }
        u16 on;
        u16 off;
        if (BitTest(sDoorBits.mBits, door)) {
            on = d->mOpen;
            off = d->mClosed;
        } else {
            on = d->mClosed;
            off = d->mOpen;
        }
        if (on != 0xFFFF) {
            zone->SlotOn(on, quiet, 0, 0);
        }
        if (off != 0xFFFF) {
            zone->OnTimer(off);
        }
    }
}
