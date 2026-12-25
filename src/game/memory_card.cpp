// main.dol 0x80024F80-0x800255B4: the memory card front end. Each request
// constructs its MemoryCardState in the one state buffer and records which
// operation is running (gMemoryCardOp); UpdateMemoryCardOp steps it. Also the save
// slot table and writers over a slot of the save data buffer. The RELs and
// other units call these by address; names are guesses.
#include "game/main/MemoryCard.h"
#include "game/ManualMsgSender.h"

extern "C" {
typedef s64 OSTime;
OSTime OSGetTime(void);
void* memset(void* dst, int c, unsigned long n);
extern u8 gSaveBuffer[]; // the save data buffer (save_buffer.cpp)
extern u8 gCardReportSaved;   // a successful save shows "Adventure has been saved"
void InitMemoryCardDriver(void);
void FillSaveHeader(int a, int b, u8* save);
void fn_80028368(int slot);
}

u8* SaveGetSlot(int slot);

enum {
    OP_NONE,
    OP_FIND,
    OP_CREATE,
    OP_REMOVE,
    OP_SAVE,
    OP_LOAD,
    OP_FORMAT,
    OP_NET_CONFIG_LOAD,
};

// The save file's identification (padded to 16 bytes, which gives the
// original's 8-byte alignment), and where each slot lives in it.
extern const char kSaveVersion[0x10] = "VER0.65.OO";
extern const char gSaveFilePrefix[0x10] = "HomeLand";
extern const char gSaveFileTitle[0x20] = "\x83\x7A\x81\x5B\x83\x80\x83\x89\x83\x93\x83\x68"; // ホームランド
struct SlotArea {
    u32 mOffset;
    u32 mSize;
};
extern const SlotArea gSaveSlotAreas[4] = {
    {0x6000, 0x6000},
    {0xC000, 0x4000},
    {0x10000, 0x4000},
    {0x14000, 0xC000},
};

static u8 sStateBuffer[0x1D4];
static int sSlot;
int gMemoryCardOp; // the running operation (OP_*)
int gMemoryCardChannel; // the card channel
s8 gMemoryCardEnabled;  // a card is in use
static OSTime sStartTime;

#define REQUIRE_IDLE()           \
    if (gMemoryCardOp != OP_NONE) { \
        while (true) {           \
        }                        \
    }

extern "C" {
void InitMemoryCard(void);
void* MemoryCardStateNew(void);
void MemoryCardStateDelete(void* p);
void ClearMemoryCardOp(void);
MsgWriter MemoryCardBeginCreate(int a, int b);
void MemoryCardCreateSave(const char* name, MemoryCardStateCreate::Callback cb);
void MemoryCardStartCreate(const char* name, MemoryCardStateCreate::Callback cb);
MsgWriter MemoryCardBeginSave(int a, int b);
MsgWriter MemoryCardBeginSlot(int slot);
MsgWriter MemoryCardSlotWriter(int slot);
void MemoryCardStartSave(const char* name, MemoryCardStateSave::Callback cb);
void MemoryCardStartLoad(const char* name, int slot, MemoryCardStateLoad::Callback cb);
void UpdateMemoryCardOp(void);
void MemoryCardStartFind(const char* name, MemoryCardStateFind::Callback cb);
void MemoryCardStartRemove(const char* name, MemoryCardStateRemove::Callback cb);
void MemoryCardStartFormat(MemoryCardStateFormat::Callback cb);
void MemoryCardStartNetConfigLoad(MemoryCardStateNetConfigLoad::Callback cb);
u32 MemoryCardOpSeconds(void);
}

extern "C" void InitMemoryCard(void) {
    InitMemoryCardDriver();
    gMemoryCardChannel = 0;
    gMemoryCardOp = OP_NONE;
    gMemoryCardEnabled = 1;
    sStartTime = 0;
}

// MemoryCardState::operator new.
extern "C" void* MemoryCardStateNew(void) {
    sStartTime = OSGetTime();
    return sStateBuffer;
}

// MemoryCardState::operator delete.
extern "C" void MemoryCardStateDelete(void* p) {
    if (p != sStateBuffer) {
        while (true) {
        }
    }
    gMemoryCardOp = OP_NONE;
    sStartTime = 0;
    gCardReportSaved = 0;
}

extern "C" void ClearMemoryCardOp(void) {
    gMemoryCardOp = OP_NONE;
}

extern "C" MsgWriter MemoryCardBeginCreate(int a, int b) {
    REQUIRE_IDLE();
    return MemoryCardBeginSave(a, b);
}

extern "C" void MemoryCardCreateSave(const char* name, MemoryCardStateCreate::Callback cb) {
    MemoryCardStartCreate(name, cb);
}

extern "C" void MemoryCardStartCreate(const char* name, MemoryCardStateCreate::Callback cb) {
    REQUIRE_IDLE();
    new MemoryCardStateCreate(gMemoryCardChannel, name, cb);
    gMemoryCardOp = OP_CREATE;
}

extern "C" MsgWriter MemoryCardBeginSave(int a, int b) {
    FillSaveHeader(a, b, gSaveBuffer);
    return MemoryCardBeginSlot(0);
}

extern "C" MsgWriter MemoryCardBeginSlot(int slot) {
    REQUIRE_IDLE();
    sSlot = slot;
    return MemoryCardSlotWriter(slot);
}

// A writer over the cleared slot area.
extern "C" MsgWriter MemoryCardSlotWriter(int slot) {
    fn_80028368(slot);
    memset(SaveGetSlot(slot), 0, gSaveSlotAreas[slot].mSize);
    return MsgWriter(SaveGetSlot(slot), gSaveSlotAreas[slot].mSize);
}

extern "C" void MemoryCardStartSave(const char* name, MemoryCardStateSave::Callback cb) {
    REQUIRE_IDLE();
    new MemoryCardStateSave(gMemoryCardChannel, name, cb);
    gMemoryCardOp = OP_SAVE;
}

extern "C" void MemoryCardStartLoad(const char* name, int slot, MemoryCardStateLoad::Callback cb) {
    REQUIRE_IDLE();
    fn_80028368(slot);
    sSlot = slot;
    new MemoryCardStateLoad(gMemoryCardChannel, name, slot, cb);
    gMemoryCardOp = OP_LOAD;
}

extern "C" void UpdateMemoryCardOp(void) {
    if (gMemoryCardOp != OP_NONE) {
        ((MemoryCardState*)sStateBuffer)->Update();
    }
}

extern "C" void MemoryCardStartFind(const char* name, MemoryCardStateFind::Callback cb) {
    REQUIRE_IDLE();
    new MemoryCardStateFind(gMemoryCardChannel, name, cb, 0);
    gMemoryCardOp = OP_FIND;
}

extern "C" void MemoryCardStartRemove(const char* name, MemoryCardStateRemove::Callback cb) {
    REQUIRE_IDLE();
    new MemoryCardStateRemove(gMemoryCardChannel, name, cb);
    gMemoryCardOp = OP_REMOVE;
}

extern "C" void MemoryCardStartFormat(MemoryCardStateFormat::Callback cb) {
    REQUIRE_IDLE();
    new MemoryCardStateFormat(cb);
    gMemoryCardOp = OP_FORMAT;
}

extern "C" void MemoryCardStartNetConfigLoad(MemoryCardStateNetConfigLoad::Callback cb) {
    new MemoryCardStateNetConfigLoad(gMemoryCardChannel, cb);
    gMemoryCardOp = OP_NET_CONFIG_LOAD;
}

// Seconds since the running operation started.
extern "C" u32 MemoryCardOpSeconds(void) {
    if (gMemoryCardOp == OP_NONE) {
        return 0;
    }
    return ((u32)OSGetTime() - (u32)sStartTime) / (*(u32*)0x800000F8 / 4);
}
