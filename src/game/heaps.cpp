// main.dol 0x80017D84-0x80018648: the game heaps. Six OS heaps carved from
// the arena (5 shares heap 4's handle; its blocks are tracked and capped at
// 3 MiB), operator new/delete, and placement allocation. The REL sources
// call GameHeapAlloc (allocate) and GameHeapFree (free) by address, and
// DiscLoad.cpp sets gHeapAllocFromTail; other names are guesses.

typedef int OSHeapHandle;

extern "C" {
void* OSGetArenaLo(void);
void* OSGetArenaHi(void);
void OSSetArenaLo(void* addr);
void* OSInitAlloc(void* lo, void* hi, int maxHeaps);
OSHeapHandle OSCreateHeap(void* start, void* end);
void OSDestroyHeap(OSHeapHandle heap);
OSHeapHandle OSSetCurrentHeap(OSHeapHandle heap);
void* OSAllocFromHeap(OSHeapHandle heap, u32 size);
void* OSAllocFromHeapTail(OSHeapHandle heap, u32 size);
void OSFreeToHeap(OSHeapHandle heap, void* ptr);
long OSReferentCellSize(void* ptr);

void* HeapAllocFailed(void);
void* PlacementAlloc(u32 size, void* buffer, u32 bufferSize);
void GameHeapFreeWrapper(void* p);
void InitGameHeaps(void);
u8 IsHeapBusy(void);
void RelayoutHeaps(int layout);
int CreateArenaHeap(int heap, u32 size);
int DestroyArenaHeap(int heap, u8 clearTable);
u8 IsInHeap(void* p, int heap);
void* GameHeapAlloc(int heap, u32 size);
void GameHeapFree(void* p);
void ClearTrackedAllocs(void);
void TrackHeapAlloc(void* p);
void UntrackHeapAlloc(void* p);
bool IsTrackedAlloc(void* p);
}

#define HEAP_COUNT 6
#define TRACKED_HEAP 5
#define TABLE_SIZE 4000
#define ARENA_END 0x81800000

// The bss block is addressed from one base; the words before the handles
// are not referenced.
static u8 sUnused[0x24];
static OSHeapHandle sHeaps[HEAP_COUNT];
static u32 sHeapLo[HEAP_COUNT];
static u32 sHeapHi[HEAP_COUNT];
static void* sTracked[TABLE_SIZE]; // the blocks of heap 5
static s8 sInitialized;
s8 gHeapAllocFromTail; // allocate from the tail of the heap
static s8 sBusy;
static s32 sTrackedSize;

// Allocation failed.
extern "C" void* HeapAllocFailed(void) {
    InitGameHeaps();
    while (true) {
    }
}

void* operator new(unsigned long size, int heap) {
    InitGameHeaps();
    return GameHeapAlloc(heap, size);
}

// Placement allocation into a caller's buffer.
extern "C" void* PlacementAlloc(u32 size, void* buffer, u32 bufferSize) {
    if (buffer) {
        if (size > bufferSize) {
            while (true) {
            }
        }
        return buffer;
    }
    return HeapAllocFailed();
}

void operator delete(void* p) {
    GameHeapFree(p);
}

extern "C" void GameHeapFreeWrapper(void* p) {
    GameHeapFree(p);
}

extern "C" void InitGameHeaps(void) {
    if (!sInitialized) {
        for (int i = 0; i < HEAP_COUNT; i++) {
            sHeaps[i] = -1;
            sHeapLo[i] = 0;
            sHeapHi[i] = 0;
        }
        ClearTrackedAllocs();
        void* lo = OSGetArenaLo();
        void* hi = OSGetArenaHi();
        if ((u32)hi > ARENA_END) {
            hi = (void*)ARENA_END;
        }
        OSSetArenaLo(OSInitAlloc(lo, hi, HEAP_COUNT));
        CreateArenaHeap(0, 0x100);
        CreateArenaHeap(1, 0xA0000);
        CreateArenaHeap(2, 0xE10000);
        CreateArenaHeap(3, 0x64000);
        CreateArenaHeap(4, 0xFFFFFFFF);
        sInitialized = 1;
    }
}

extern "C" u8 IsHeapBusy(void) {
    return sBusy != 0;
}

// Re-lays out heaps 2-4.
extern "C" void RelayoutHeaps(int layout) {
    switch (layout) {
    case 0x3C0F:
        CreateArenaHeap(2, 0x120000);
        CreateArenaHeap(3, 0);
        CreateArenaHeap(4, 0xFFFFFFFF);
        break;
    case 0x3C10:
        CreateArenaHeap(2, 0xE10000);
        CreateArenaHeap(3, 0x64000);
        CreateArenaHeap(4, 0xFFFFFFFF);
        break;
    case 0x3C11:
        CreateArenaHeap(2, 0xD80000);
        CreateArenaHeap(3, 0);
        CreateArenaHeap(4, 0xFFFFFFFF);
        break;
    case 0x3C12:
        CreateArenaHeap(2, 0x1080000);
        CreateArenaHeap(3, 0xFFFFFFFF);
        CreateArenaHeap(4, 0);
        break;
    default:
        while (true) {
        }
    }
}

// Creates the heap from the arena (size 0xFFFFFFFF: all of it).
extern "C" int CreateArenaHeap(int heap, u32 size) {
    if (sHeaps[heap] != -1) {
        return 0;
    }
    if (size == 0) {
        sHeaps[heap] = -1;
        sHeapLo[heap] = 0;
        sHeapHi[heap] = 0;
        return 0;
    }
    u32 lo = (u32)OSGetArenaLo();
    u32 hi = (u32)OSGetArenaHi();
    if (hi > ARENA_END) {
        hi = ARENA_END;
    }
    lo = (lo + 31) & ~31;
    hi = hi & ~31;
    if (lo >= hi) {
        while (true) {
        }
    }
    if (size == 0xFFFFFFFF) {
        size = hi - lo;
    } else if (size >= hi - lo) {
        size = hi - lo;
    }
    size = (lo + size) & ~31;
    sHeaps[heap] = OSCreateHeap((void*)lo, (void*)size);
    sHeapLo[heap] = lo;
    sHeapHi[heap] = size;
    if (sHeaps[heap] == -1) {
        while (true) {
        }
    }
    OSSetCurrentHeap(sHeaps[heap]);
    OSSetArenaLo((void*)size);
    if (heap == 4) {
        sHeaps[5] = sHeaps[4];
    }
    gHeapAllocFromTail = 0;
    sBusy = 0;
    return 1;
}

// Destroys the heap, which must be the last one carved from the arena.
extern "C" int DestroyArenaHeap(int heap, u8 clearTable) {
    if (sHeaps[heap] == -1) {
        return 0;
    }
    if (clearTable) {
        ClearTrackedAllocs();
    }
    if (sHeapHi[heap] == (u32)OSGetArenaLo()) {
        OSDestroyHeap(sHeaps[heap]);
        sHeaps[heap] = -1;
        OSSetArenaLo((void*)sHeapLo[heap]);
    } else {
        while (true) {
        }
    }
    return 1;
}

// Whether p belongs to the heap.
extern "C" u8 IsInHeap(void* p, int heap) {
    if (IsTrackedAlloc(p)) {
        return heap == TRACKED_HEAP;
    }
    u8 in = 0;
    if (sHeapLo[heap] <= (u32)p && (u32)p < sHeapHi[heap]) {
        in = 1;
    }
    return in;
}

extern "C" void* GameHeapAlloc(int heap, u32 size) {
    if (sBusy) {
        while (true) {
        }
    }
    sBusy = 1;
    if (sHeaps[heap] == -1) {
        sBusy = 0;
        return 0;
    }
    if (heap == TRACKED_HEAP && sTrackedSize + size > 0x300000) {
        sBusy = 0;
        return 0;
    }
    void* p;
    if (gHeapAllocFromTail) {
        p = OSAllocFromHeapTail(sHeaps[heap], size);
    } else {
        p = OSAllocFromHeap(sHeaps[heap], size);
    }
    if (heap == TRACKED_HEAP && p) {
        TrackHeapAlloc(p);
    }
    sBusy = 0;
    return p;
}

extern "C" void GameHeapFree(void* p) {
    int heap;
    if (p == 0) {
        return;
    }
    if (sBusy) {
        while (true) {
        }
    }
    sBusy = 1;
    heap = 0;
    for (int i = 0; i < HEAP_COUNT; heap++, i++) {
        if (sHeapLo[i] <= (u32)p && (u32)p < sHeapHi[i]) {
            if (heap == 4) {
                UntrackHeapAlloc(p);
            }
            OSFreeToHeap(sHeaps[i], p);
            sBusy = 0;
            return;
        }
    }
    while (true) {
    }
}

extern "C" void ClearTrackedAllocs(void) {
    for (int i = 0; i < TABLE_SIZE; i++) {
        sTracked[i] = 0;
    }
}

extern "C" void TrackHeapAlloc(void* p) {
    for (int i = 0; i < TABLE_SIZE; i++) {
        if (sTracked[i] == 0) {
            sTracked[i] = p;
            sTrackedSize += OSReferentCellSize(p);
            return;
        }
    }
    while (true) {
    }
}

extern "C" void UntrackHeapAlloc(void* p) {
    for (int i = 0; i < TABLE_SIZE; i++) {
        if (sTracked[i] == p) {
            sTracked[i] = 0;
            sTrackedSize -= OSReferentCellSize(p);
            if (sTrackedSize < 0) {
                sTrackedSize = 0;
            }
        }
    }
}

extern "C" bool IsTrackedAlloc(void* p) {
    for (int i = 0; i < TABLE_SIZE; i++) {
        if (sTracked[i] == p) {
            return true;
        }
    }
    return false;
}
