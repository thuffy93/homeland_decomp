// main.dol 0x8002BF6C-0x8002CA60: streamed file reads with an ARAM cache.
// Up to eight files (the first 128 KB of each) can be preloaded into ARAM
// slots, one at a time, through two 32 KB staging buffers; a reader (up to
// four open at once) whose file is cached reads from ARAM, otherwise from
// the disc. The BGM streams (bgm_stream.cpp) read through these. Names are
// guesses.

struct DVDCommandBlock;
struct DVDFileInfo {
    /* 0x00 */ u8 _00[0x3C];
};
typedef void (*DVDCallback)(s32 result, DVDFileInfo* fileInfo);

extern "C" {
char* strcpy(char* dst, const char* src);
int strcmp(const char* a, const char* b);
unsigned long strlen(const char* s);

void* GameHeapAlloc(int heap, u32 size); // heap alloc
void GameHeapFree(void* p);             // heap free

void OSYieldThread(void);
int DVDCancelAsync(DVDFileInfo* block, void* callback);
}

int DiscOpen(const char* fileName, DVDFileInfo* fileInfo);
int DiscClose(DVDFileInfo* fileInfo);
u32 DiscGetLength(DVDFileInfo* fileInfo);
int DiscReadAsync(DVDFileInfo* fileInfo, void* addr, s32 length, s32 offset, DVDCallback callback);

typedef void (*AMemCallback)(u32 aramAddr);

class AMemManager {
public:
    static int StoreAsync(void* src, u32 aramAddr, u32 size, AMemCallback cb);
    static int LoadAsync(void* dst, u32 aramAddr, u32 size, AMemCallback cb);
};

// One ARAM cache slot (0x90 bytes).
struct StreamCache {
    /* 0x00 */ int mState; // 0 ready (or empty), 1 queued, 2 loading, 3 read by a reader
    /* 0x04 */ u8 mRelease; // release once the load or read is done
    /* 0x05 */ char mName[0x40];
    /* 0x45 */ char mNext[0x40]; // asked for while busy
    /* 0x88 */ int mSize;
    /* 0x8C */ int mIndex;
};

struct StreamReader;
typedef void (*StreamCallback)(s32 result, StreamReader* reader);

// A file opened for streaming (0x4C bytes).
struct StreamReader {
    /* 0x00 */ DVDFileInfo mFile;
    /* 0x3C */ StreamCallback mAramCallback;
    /* 0x40 */ StreamCallback mDiscCallback;
    /* 0x44 */ StreamCache* mCache;
    /* 0x48 */ int mState; // 1 open, 0 closed, < 0 error
};

extern "C" {
void StreamCacheClear(StreamCache* c);
u32 StreamCacheAramAddr(StreamCache* c);
void StreamCacheLoadDone(StreamCache* c);
StreamCache* FindStreamCache(const char* name);
void StreamCacheStartLoad(StreamCache* c);
void StreamCacheReadBlock();
void OnStreamCacheBlockRead(s32 result, DVDFileInfo* info);
void OnStreamCacheBlockStored(u32 aramAddr);
void StreamCacheStartNext();
void StreamCacheRelease(StreamCache* c);
void StreamCacheDetachReaders(StreamCache* c);
void StreamReaderClearCallbacks(StreamReader* r);
void OnStreamReaderAramRead(u32 aramAddr);
void OnStreamReaderDiscRead(s32 result, DVDFileInfo* info);
}

static StreamReader* sReaders[4];
static StreamCache sCaches[8];
static DVDFileInfo sLoadFile;
static StreamCache* sLoading;
static void* sLoadBuffers[2];
static int sLoadBuffer;
static int sLoadOffset;
static u8 sLoadReady;

extern "C" void InitStreamCaches() {
    sLoadBuffers[0] = GameHeapAlloc(1, 0x8000);
    sLoadBuffers[1] = GameHeapAlloc(1, 0x8000);
    for (int i = 0; i < 4; i++) {
        sReaders[i] = 0;
    }
    for (int i = 0; i < 8; i++) {
        StreamCacheClear(&sCaches[i]);
        sCaches[i].mIndex = i;
    }
    sLoading = 0;
}

extern "C" void FreeStreamCacheBuffers() {
    GameHeapFree(sLoadBuffers[1]);
    GameHeapFree(sLoadBuffers[0]);
}

extern "C" void StreamCacheClear(StreamCache* c) {
    c->mState = 0;
    c->mRelease = 0;
    c->mName[0] = 0;
    c->mNext[0] = 0;
    c->mSize = 0;
}

extern "C" u32 StreamCacheAramAddr(StreamCache* c) {
    return c->mIndex * 0x20000 + 0x904000;
}

// A load finished: start the file asked for meanwhile, if any.
extern "C" void StreamCacheLoadDone(StreamCache* c) {
    if (c->mRelease) {
        c->mRelease = 0;
        StreamCacheRelease(c);
    }
    if (c->mNext[0]) {
        strcpy(c->mName, c->mNext);
        c->mNext[0] = 0;
        c->mState = 1;
    } else {
        c->mState = 0;
    }
}

extern "C" StreamCache* FindStreamCache(const char* name) {
    for (int i = 0; i < 8; i++) {
        if (strcmp(sCaches[i].mName, name) == 0) {
            return &sCaches[i];
        }
    }
    return 0;
}

// Caches a file in slot index.
extern "C" void CacheStreamFile(const char* name, int index) {
    if (strlen(name) >= 0x40) {
        while (true) {}
    }
    if (index < 0 || index >= 8) {
        while (true) {}
    }
    StreamCache* c = &sCaches[index];
    if (strcmp(c->mName, name) == 0) {
        c->mRelease = 0;
        c->mNext[0] = 0;
        return;
    }
    if (c->mState == 2 || c->mState == 3 || c->mNext[0] || c->mRelease) {
        strcpy(c->mNext, name);
        return;
    }
    StreamCacheDetachReaders(c);
    strcpy(c->mName, name);
    c->mState = 1;
    c->mIndex = index;
    if (!sLoading) {
        StreamCacheStartLoad(c);
    }
}

extern "C" void StreamCacheStartLoad(StreamCache* c) {
    if (!c) {
        while (true) {}
    }
    if (c->mState != 1) {
        while (true) {}
    }
    c->mState = 2;
    sLoading = c;
    sLoadOffset = 0;
    sLoadBuffer = 0;
    sLoadReady = 1;
    DiscOpen(c->mName, &sLoadFile);
    u32 length = DiscGetLength(&sLoadFile);
    if (length < 0x20000) {
        c->mSize = (length + 0x1F) & ~0x1F;
    } else {
        c->mSize = 0x20000;
    }
    StreamCacheReadBlock();
}

extern "C" void StreamCacheReadBlock() {
    s32 size = sLoading->mSize - sLoadOffset;
    if (size > 0x8000) {
        size = 0x8000;
    }
    DiscReadAsync(&sLoadFile, sLoadBuffers[sLoadBuffer], size, sLoadOffset, OnStreamCacheBlockRead);
}

extern "C" void OnStreamCacheBlockRead(s32 result, DVDFileInfo* info) {
    if (result < 0) {
        sLoading->mName[0] = 0;
        StreamCacheLoadDone(sLoading);
        sLoading = 0;
        DiscClose(info);
        StreamCacheStartNext();
        return;
    }
    while (!sLoadReady) {
        OSYieldThread();
    }
    sLoadReady = 0;
    s32 left = sLoading->mSize - sLoadOffset;
    s32 size = left;
    if (size > 0x8000) {
        size = 0x8000;
    }
    AMemManager::StoreAsync(sLoadBuffers[sLoadBuffer], sLoadOffset + StreamCacheAramAddr(sLoading), size, OnStreamCacheBlockStored);
    sLoadBuffer ^= 1;
    sLoadOffset += 0x8000;
    if (left <= 0x8000) {
        DiscClose(info);
    } else {
        StreamCacheReadBlock();
    }
}

extern "C" void OnStreamCacheBlockStored(u32 aramAddr) {
    sLoadReady = 1;
    if (sLoadOffset >= sLoading->mSize) {
        StreamCacheLoadDone(sLoading);
        sLoading = 0;
        StreamCacheStartNext();
    }
}

// Starts loading the next queued slot.
extern "C" void StreamCacheStartNext() {
    if (sLoading) {
        while (true) {}
    }
    int i;
    for (i = 0; i < 8; i++) {
        if (sCaches[i].mState == 1) {
            break;
        }
    }
    if (i < 8) {
        StreamCacheStartLoad(&sCaches[i]);
    }
}

// Releases a slot (once it is no longer busy).
extern "C" void StreamCacheRelease(StreamCache* c) {
    if (!c) {
        while (true) {}
    }
    c->mNext[0] = 0;
    if (!c->mRelease) {
        if (c->mState == 2 || c->mState == 3) {
            c->mRelease = 1;
        } else {
            StreamCacheClear(c);
            StreamCacheDetachReaders(c);
        }
    }
}

// Detaches the readers using a slot.
extern "C" void StreamCacheDetachReaders(StreamCache* c) {
    for (int i = 0; i < 4; i++) {
        StreamReader* r = sReaders[i];
        if (r && r->mCache == c) {
            r->mCache = 0;
        }
    }
}

extern "C" void StreamReaderClearCallbacks(StreamReader* r) {
    r->mDiscCallback = 0;
    r->mAramCallback = 0;
}

extern "C" u8 StreamReaderOpen(StreamReader* r, const char* path) {
    // The test is doubled in the original (two ble to one target).
    if (r->mState > 0 && r->mState > 0) {
        while (true) {}
    }
    int i;
    for (i = 0; i < 4; i++) {
        if (!sReaders[i]) {
            break;
        }
    }
    if (i >= 4) {
        r->mState = -3;
        return 0;
    }
    if (r->mAramCallback) {
        while (true) {}
    }
    if (r->mDiscCallback) {
        while (true) {}
    }
    if (!DiscOpen(path, &r->mFile)) {
        r->mState = -1;
        return 0;
    }
    r->mCache = FindStreamCache(path);
    sReaders[i] = r;
    r->mState = 1;
    return 1;
}

extern "C" void StreamReaderClose(StreamReader* r) {
    DiscClose(&r->mFile);
    for (int i = 0; i < 4; i++) {
        if (sReaders[i] == r) {
            StreamReaderClearCallbacks(r);
            sReaders[i] = 0;
            r->mState = 0;
            return;
        }
    }
    while (true) {}
}

extern "C" void StreamReaderReadAsync(StreamReader* r, void* dst, s32 size, s32 offset, StreamCallback cb) {
    StreamCache* c = r->mCache;
    if (c && c->mSize >= offset + size && c->mState == 0) {
        r->mAramCallback = cb;
        r->mCache->mState = 3;
        AMemManager::LoadAsync(dst, offset + StreamCacheAramAddr(r->mCache), size, OnStreamReaderAramRead);
    } else {
        r->mDiscCallback = cb;
        DiscReadAsync(&r->mFile, dst, size, offset, OnStreamReaderDiscRead);
    }
}

extern "C" void OnStreamReaderAramRead(u32 aramAddr) {
    for (int i = 0; i < 4; i++) {
        StreamReader* r = sReaders[i];
        if (r && r->mAramCallback && r->mCache) {
            u32 base = StreamCacheAramAddr(r->mCache);
            if (aramAddr >= base && aramAddr < base + r->mCache->mSize) {
                r->mCache->mState = 0;
                r->mAramCallback(0, r);
                if (r->mCache->mRelease) {
                    r->mCache->mRelease = 0;
                    StreamCacheRelease(r->mCache);
                }
                return;
            }
        }
    }
    while (true) {}
}

extern "C" void OnStreamReaderDiscRead(s32 result, DVDFileInfo* info) {
    for (int i = 0; i < 4; i++) {
        StreamReader* r = sReaders[i];
        if (r && &r->mFile == info && r->mDiscCallback) {
            r->mDiscCallback(result, r);
            return;
        }
    }
}

extern "C" u8 StreamReaderCancel(StreamReader* r) {
    return DVDCancelAsync(&r->mFile, 0) != 0;
}
