// The zone disc loader (alone unk_107200; server SerLoaderLinear.cpp, the
// original file name). Zones to load wait in a queue of three; the first
// one's files are read from the disc one by one (the header, the first
// file, and then each further file through a table of loader methods of
// the zone's map), and when all are in the zone is told. SerLoaderLinear
// (a loader over a block in memory) is defined inline; the server keeps its
// weak destructor and Tell here, alone's copies went to
// AppearanceCCreature. Names are placeholders.
// NONMATCHING: ZoneLoad (89.8%). The iterator's shape is from mvit/homeland: a
// long index passed to an int parameter, which is why the original reloads it.
// Still open: the registers from the index on. Exact only with
// `s8 id = (u8)sZones.IndexOf(zone)`, a cast that changes nothing (IndexOf
// returns int: main's CellArray.cpp matches so), so it isn't used. Tried: u8, s8
// and int for the index, the find's parameter and an inline around IndexOf, and a
// Push method on the queue.
#include "types.h"
#include "game/common.h"
#include "game/main/CellArray.h"
#include "game/main/SerLoader.h"
#include "game/SCreature.h"
#include "game/Camera.h"

#define HANG() while (true) {}

#ifdef MODULE_SERVER
#define ZONE_QUEUE_MAX 0x24
// The server's SZone has 0x44 more bytes before its map fields and 0x40
// before its name.
#define ZONE_MAP_DELTA 0x44
#define ZONE_NAME_DELTA 0x40
#else
#define ZONE_QUEUE_MAX 3
#define ZONE_MAP_DELTA 0
#define ZONE_NAME_DELTA 0
#endif

// Reads from a block of memory.
class SerLoaderLinear : public SerLoaderBuffered {
public:
    SerLoaderLinear(void* data, u32 size) : SerLoaderBuffered(size, 0) {
        mData = (u8*)data;
        mBuffer = (u8*)data;
    }
    virtual ~SerLoaderLinear() {}
    virtual u32 Tell() {
        return mPos;
    }

    /* 0x14 */ u8* mData;
};

// A zone's files in main.dol's table (0x1C bytes each).
struct ZoneFiles {
    u16 mFirst;
    u16 mCount;
    u8 unk4[0x18];
};

typedef void (*DiscCallback)(int a, int b, void* data);

extern "C" {
void BeginDiscReads(void);
u8 AreDiscReadsDone(void);                                         // the disc is free
void QueueDiscRead(int file, int a, DiscCallback done, int b); // reads a file
u32 DiscFileSizeAligned(void);                                        // the size read
void* fn_80019178(CellArray* array, int index);               // CellArray::Get
}
extern CellArray sZones;
extern ZoneFiles lbl_800E2EF8[];
extern s32 lbl_804D6DA4; // nonzero: two players
extern s8 lbl_804D78C3;  // set while nothing is loading

#ifdef MODULE_SERVER
extern "C" void SetScriptedView(void* p, int a, void* b);
extern "C" void LoadScript__5SZoneFPUc(SZone* zone, void* data);
#define ZoneReadName SetScriptedView
#define ZoneReadFile1 LoadScript__5SZoneFPUc
#else
extern "C" void SetScriptedView(void* p, int a, void* b);
extern "C" void LoadScript__5SZoneFPUc(SZone* zone, void* data);
#define ZoneReadName SetScriptedView
#define ZoneReadFile1 LoadScript__5SZoneFPUc
#endif

// Unreferenced file statics (as in SaveLoad14A8CC).
static u32 sRed = 0xA40025FF;
static u32 sYellow = 0xFFD63FFF;
static u32 sGreen = 0x67CC67FF;
static u8 sUnkC = 1;
static f64 sUnk10 = 3.0;
static f64 sUnk18 = 0.5;

// A ring of zone indices.
struct ZoneQueue {
    ZoneQueue() {
        mHead = 0;
        mCount = 0;
    }

    u8 mItems[ZONE_QUEUE_MAX];
    u32 mHead;
    int mCount;
};

struct ZoneQueueIter {
    ZoneQueueIter(ZoneQueue* q) : mQueue(q), mIndex(0) {}
    u8& operator*() { return Get(mIndex); }
    u8& Get(int index) {
        if (index >= mQueue->mCount) {
            HANG();
        }
        u32 i = mQueue->mHead + index;
        if (i >= ZONE_QUEUE_MAX) {
            i -= ZONE_QUEUE_MAX;
        }
        return mQueue->mItems[i];
    }
    ZoneQueueIter operator++(int) {
        ZoneQueueIter old = *this;
        if (mIndex < mQueue->mCount) {
            mIndex++;
        }
        return old;
    }

    ZoneQueue* mQueue;
    long mIndex; // (long, so passing it to Get converts it: the original reloads it there)
};

static ZoneQueue sQueue;
static int sState; // 1: a zone waits, 2: loading
static u16 sLoaded;
static u16 sTotal;
static SZone* sZone;

static void (CameraField::*sFileLoaders[4])(SerLoader*, int) = {
    &CameraField::LoadFile3,
    &CameraField::LoadFile4,
    &CameraField::LoadFile5,
    &CameraField::LoadFile6,
};

void FileLoaded();
void StartZoneLoad();

void ResetZoneLoader() {
    sState = 0;
    sQueue.mHead = 0;
    sQueue.mCount = 0;
    sLoaded = 0;
    sTotal = 0;
    sZone = 0;
}

static inline int QueueFind(ZoneQueue* q, u8 id) {
    int pos = 0;
    for (ZoneQueueIter it(q); it.mIndex < it.mQueue->mCount; it++, pos++) {
        u8 value = *it;
        if (value == id) {
            return pos;
        }
    }
    return -1;
}

void ZoneLoad(SZone* zone) {
    if ((u32)sQueue.mCount >= ZONE_QUEUE_MAX) {
        HANG();
    }
    u8 id = sZones.IndexOf(zone);
    if (QueueFind(&sQueue, id) != -1) {
        HANG();
    }
    if ((u32)sQueue.mCount < ZONE_QUEUE_MAX) {
        u32 i = sQueue.mHead + sQueue.mCount;
        if (i >= ZONE_QUEUE_MAX) {
            i -= ZONE_QUEUE_MAX;
        }
        sQueue.mItems[i] = id;
        sQueue.mCount++;
    }
    lbl_804D78C3 = 0;
    if (sQueue.mCount == 1) {
        if (sState != 0) {
            HANG();
        }
        sState = 1;
    }
}

void UpdateZoneLoader() {
    if (sQueue.mCount != 0) {
        switch (sState) {
        case 0:
            break;
        case 1:
            if (AreDiscReadsDone()) {
                StartZoneLoad();
            }
            break;
        case 2:
            break;
        }
    }
}

void FileLoaded() {
    u16 n = ++sLoaded;
    if (n >= sTotal) {
        if (sZone == 0) {
            HANG();
        }
        sZone->OnDiscLoaded();
        ZoneQueue* q = &sQueue;
        if (q->mCount > 0) {
            q->mCount--;
            if (++q->mHead >= ZONE_QUEUE_MAX) {
                q->mHead = 0;
            }
        }
        sZone = 0;
        sLoaded = 0;
        sTotal = 0;
        if (q->mCount > 0) {
            sState = 1;
        } else {
            sState = 0;
            lbl_804D78C3 = 1;
        }
    }
}

int ZoneLoaderIdle() {
    return sQueue.mCount == 0 ? 1 : 0;
}

void OnZoneHeader(int a, int b, void* data);
void OnZoneFile1(int a, int b, void* data);
void OnZoneFile(int a, int b, void* data);
void OnZoneFileSkipped(int a, int b, void* data);

void StartZoneLoad() {
    BeginDiscReads();
    sZone = (SZone*)fn_80019178(&sZones, (s8)sQueue.mItems[sQueue.mHead]);
    int map = *(int*)((u8*)sZone + 0xC0 + ZONE_MAP_DELTA);
    if (map == -1) {
        HANG();
    }
    sLoaded = 0;
    ZoneFiles* files = &lbl_800E2EF8[map];
    sTotal = files->mCount;
    for (int i = 0; i < sTotal; i++) {
        switch (i) {
        case 0:
            QueueDiscRead(files->mFirst + i, 0, OnZoneHeader, 3);
            break;
        case 1:
            if (lbl_804D6DA4 == 0) {
                QueueDiscRead(files->mFirst + i, 0, OnZoneFile1, 3);
            } else {
                QueueDiscRead(files->mFirst + i, 0, OnZoneFileSkipped, 3);
            }
            break;
        case 2:
            if (lbl_804D6DA4 == 1) {
                QueueDiscRead(files->mFirst + i, 0, OnZoneFile1, 3);
            } else {
                QueueDiscRead(files->mFirst + i, 0, OnZoneFileSkipped, 3);
            }
            break;
        default:
            QueueDiscRead(files->mFirst + i, 0, OnZoneFile, 3);
            break;
        }
    }
    sState = 2;
}

// A zone file's header (only the fields read here).
struct ZoneHeader {
    u8 mName[0xC];
    u8 unkC[4];
    Color mColors[4];
    u8 unk20[9];
    u8 mNameKind;
    u8 unk2A[2];
    u8 mNameData[0x38];
    u32 m64;
};

// The zone fields the header fills.
struct ZoneHeaderView {
    u8 unk0[0x50E + ZONE_NAME_DELTA];
    Color mColors[4];
    Color mBaseColors[4];
    u8 unk52E[0x539 - 0x52E];
    u8 mFlag539;
};
#define ZONE_VIEW ((ZoneHeaderView*)sZone)

// Sets a colour. (The parameters' order is a guess from the order the bytes are loaded in.)
static inline Color& SetColor(Color& dst, u8 r, u8 a, u8 b, u8 g) {
    dst.r = r;
    dst.g = g;
    dst.b = b;
    dst.a = a;
    return dst;
}

// The zone header: its name, its four palettes and a flag.
void OnZoneHeader(int a, int b, void* data) {
    ZoneHeader* hdr = (ZoneHeader*)data;
    for (int i = 0; i < 0xC; i++) {
        sZone->unk23D[i] = hdr->mName[i];
    }
    ZoneReadName((u8*)sZone + 0xCC + ZONE_MAP_DELTA, hdr->mNameKind, hdr->mNameData);
    ZONE_VIEW->mColors[0] = SetColor(ZONE_VIEW->mBaseColors[0], hdr->mColors[0].r, hdr->mColors[0].a, hdr->mColors[0].b, hdr->mColors[0].g);
    ZONE_VIEW->mColors[1] = SetColor(ZONE_VIEW->mBaseColors[1], hdr->mColors[1].r, hdr->mColors[1].a, hdr->mColors[1].b, hdr->mColors[1].g);
    ZONE_VIEW->mColors[2] = SetColor(ZONE_VIEW->mBaseColors[2], hdr->mColors[2].r, hdr->mColors[2].a, hdr->mColors[2].b, hdr->mColors[2].g);
    ZONE_VIEW->mColors[3] = SetColor(ZONE_VIEW->mBaseColors[3], hdr->mColors[3].r, hdr->mColors[3].a, hdr->mColors[3].b, hdr->mColors[3].g);
    if (hdr->m64 != 0xFFFFFFFF) { // -1: none
        ZONE_VIEW->mFlag539 = 1;
    }
    fn_80018378(data);
    FileLoaded();
}

void OnZoneFile1(int a, int b, void* data) {
    ZoneReadFile1(sZone, data);
    fn_80018378(data);
    FileLoaded();
}

void OnZoneFile(int a, int b, void* data) {
    SerLoaderLinear loader(data, DiscFileSizeAligned());
    CameraField* map = (CameraField*)((u8*)sZone + 0xC4 + ZONE_MAP_DELTA);
    (map->*sFileLoaders[sLoaded - 3])(&loader, 3);
    fn_80018378(data);
    FileLoaded();
}

void OnZoneFileSkipped(int a, int b, void* data) {
    fn_80018378(data);
    FileLoaded();
}
