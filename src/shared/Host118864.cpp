// The jailbreak-capture mode's state (alone unk_118864, server unk_0ACABC):
// which switch points are taken, the doors they open, the prisoners'
// random names, and the onJailbreakCapture* script calls. The tables are
// this unit's .rodata (referenced by their labels for now). Callees without
// stable names go through game/ScriptBuiltinCallees.h. Names are
// placeholders.
// NONMATCHING: WorldCallB (91%: register numbering), WorldCallD (89%) and
// WorldCallE (91%): the original materializes the door/switch bit tests as
// bools (subic/subfe) where these inline them; FindCaptureTarget and
// WorldCallG are not written yet.
#include "types.h"
#include "game/common.h"
#include "game/ScriptBuiltinCallees.h"

// main.dol: reads size bytes from a stream (declared through its alone
// address so renames follow)
extern "C" void SBC_8001878C(class mpsStream* s, void* dst, int size);

#define HANG() while (true) {}

#ifdef MODULE_SERVER
#define PLAYER_MAX 0x23
#define ZONE_ID 0x104   // CCreature: the zone it is in
#define ZONE_STATE 0x510
#else
#define PLAYER_MAX 0x12
#define ZONE_ID 0xC0
#define ZONE_STATE 0x4D0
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

class SZone {
public:
    ScriptObj* CallScript(const char* name, int count, ScriptValue* args, int mode);

    u8 unk0[ZONE_STATE];
    int mState; // 3: the capture is running
};

struct RandomName {
    char mText[0xC];
};
void MakeRandomNames(RandomName* names, int count);
void ClearItemFlags(int id);

// A capture setting (rodata 5F9F0, indexed by gHostValue).
struct HostEntry {
    int m0;
    u16 m4;
    u8 unk6[2];
    int m8;
};

// A capture target (rodata 60D70, 30 of them).
struct CaptureTarget {
    void* mList;
    int mCount;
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

// A 12-byte slot with its own constructor and destructor; a 13-slot holder
// is destroyed by the deleting destructor below.
struct CaptureSlot {
    CaptureSlot();
    ~CaptureSlot();

    int m0;
    u8 m4;
    u8 unk5[7];
};

struct CaptureSlots {
    ~CaptureSlots();

    int m0;
    CaptureSlot mSlots[13];
};

extern const int sCaptureZones[10];      // capture zone ids
extern const HostEntry sCaptureSettings[3];
extern const CaptureTarget sCaptureTargets[30];
extern const SwitchPoint sSwitchPoints[4];
extern const Door sDoors[12];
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

    s8 mBits[(N + 7) / 8];
};

// This unit's .bss after game/common.h's statics and the REL prefix block.
static u8 sUnused[0xC]; // unreferenced (fills the .bss before the names)
static RandomName sPrisonerNames[4];
BitSet<4> gHostFlags;            // the 4 switch points' taken bits
static BitSet<12> sDoorBits;     // the 12 doors' open bits
int gHostValue;                  // the current capture setting (0-2)
s8 gCaptureWaiting;              // waiting for onJailbreakCaptureMain

CaptureSlots::~CaptureSlots() {}

CaptureSlot::~CaptureSlot() {
    m4 = 0;
    m0 = 0;
}

CaptureSlot::CaptureSlot() {
    m4 = 0;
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
        if (zone == sCaptureZones[i]) {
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

static inline void ApplySwitch(u32 i, void* p) {
    const SwitchPoint* s = &sSwitchPoints[i];
    if (s->mZone == *(int*)((u8*)p + ZONE_ID)) {
        if (IsSwitchTaken(i)) {
            SBC_105F00((int)p, s->mEvent, 0, 0, 0);
        } else {
            SBC_10621C((int)p, s->mEvent);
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
        ApplySwitch(i, p);
    }
    for (i = 0; i < 12; i++) {
        if (sDoors[i].mZone == *(int*)((u8*)p + ZONE_ID)) {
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
    return (HostEntry*)&sCaptureSettings[gHostValue];
}

const CaptureTarget* GetCaptureTarget(u32 i) {
    if (i >= 30) {
        HANG();
    }
    return &sCaptureTargets[i];
}

void WorldCallD(void* a) {
    u32 i = (u32)a;
    if (!IsSwitchTaken(i)) {
        void* zone = (void*)SBC_1017EC((void*)sSwitchPoints[i].mZone);
        if (zone != 0) {
            gHostFlags.Set(i, 1);
            SBC_105F00((int)zone, sSwitchPoints[i].mEvent, 0, 0, 0);
            CreatureIter it = CreatureIter((Camera*)zone);
            for (; it.mCur < it.mEnd; it.Next()) {
                u8* o = (u8*)*it.mCur;
                u8* c = (*(u16*)(o + 4) & 0x40) ? o : 0;
                if (c != 0 && *(int*)(c + 0x480) != -1 && GetCaptureTarget(*(int*)(c + 0x480))->mSwitch == i) {
                    SBC_C8428(c);
                }
            }
        }
    }
}

void WorldCallF(int a, int b) {
    StartCaptureScript((void*)a, b);
    void* zone = *(void**)((u8*)a + 0x110);
    for (int i = 0; i < 10; i++) {
        void* z = (void*)SBC_1017EC((void*)sCaptureZones[i]);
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
    if (zone->mState == 3) {
        zone->CallScript("onJailbreakCaptureSub", 0, 0, 2);
    }
}

void WorldCallE(void* a, void* p) {
    u32 door = (u32)a;
    if (door >= 12) {
        HANG();
    }
    if (sDoors[door].mZone == *(int*)((u8*)p + ZONE_ID)) {
        sDoorBits.Toggle(door);
        ApplyDoor(door, p, 1);
    }
}

void ApplyDoor(u32 door, void* zone, int quiet) {
    if (door >= 12) {
        HANG();
    }
    const Door* d = &sDoors[door];
    if (d->mZone == *(int*)((u8*)zone + ZONE_ID)) {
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
            SBC_105F00((int)zone, on, quiet, 0, 0);
        }
        if (off != 0xFFFF) {
            SBC_10621C((int)zone, off);
        }
    }
}
