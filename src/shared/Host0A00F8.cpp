// The host's game state (alone Host0A00F8, server Host0A00F8): the game
// clock, the play time (total and per world slot), the host flags, the
// zones' activity and the save checks. Callees without a shared name are
// reached through game/ScriptBuiltinCallees.h by their alone address.
// Names are placeholders; the globals keep their map names, which other
// units use.
#include "types.h"
#include "game/ScriptBuiltinCallees.h"
#include "game/HostMsg.h"
#include "game/main/CellArray.h"
#include "game/main/mpsStream.h"

#define HANG() while (true) {}

class PlayTime {
public:
    PlayTime();
    void Reset();
    void Read(mpsStream* stream);
    void Write(mpsStream* stream);

    /* 0x00 */ s64 mTotal;
    /* 0x08 */ s64 mStart;
    /* 0x10 */ s8 mStopped;
};

struct Mode {
    int mId;
};

extern "C" {
extern int lbl_804D6DA4;  // the save state (main.dol)
extern u8 lbl_804D6DA9;
extern int lbl_804D6DAC;
extern int lbl_804D7984;  // nonzero: a save is running (main.dol)
extern u8 lbl_801ACAA4[];
void StoreSystemSave(void (*done)());
void LeaveSavedWorld(void);
u32 RandomTimeSeed(u8* p);
}
extern Mode* gCurrentMode;
extern CellArray sZones;
extern int gWorldId;
void SetModeUpdateType(u8 type);
class SPlayer;
SPlayer* FirstAccountPlayer();
int HostA047C(int music);
int HostA049C(int music);

#ifdef MODULE_SERVER
#define sLastFrame lbl_4_bss_2F14
#define sSaveId lbl_4_bss_2F18
#define gPlayTime lbl_4_bss_2F20
#define sSlotTimes lbl_4_bss_2F38
#define sHostFlags lbl_4_bss_3028
#define sSaveFlags lbl_4_bss_3029
#define sFlag302B lbl_4_bss_302B
#define sFlag302C lbl_4_bss_302C
#define sFlag302D lbl_4_bss_302D
#define sRecent lbl_4_bss_3030
#define MODE_GAME 0x11
#define ZONE_TASK_MODE 0x524
extern int lbl_4_bss_53FAC; // nonzero: the god view is locked
class SModeGame {
public:
    void ClearWorld(int map);
};
#else
#define sLastFrame lbl_2_bss_49924
#define sSaveId lbl_2_bss_49928
#define sSlotTimes lbl_2_bss_49948
#define sHostFlags lbl_2_bss_49A38
#define sSaveFlags lbl_2_bss_49A39
#define sFlag302B lbl_2_bss_49A3B
#define sFlag302C lbl_2_bss_49A3C
#define sFlag302D lbl_2_bss_49A3D
#define sRecent gRecentIds
#define MODE_GAME 0xB
#define ZONE_TASK_MODE 0x4E4
#endif

extern "C" {
u32 sLastFrame;
u32 sSaveId;
int gGameClock; // frames since the last tick (-1 before the first)
}
PlayTime gPlayTime;
PlayTime sSlotTimes[10];
extern "C" {
u8 sHostFlags;
u8 sSaveFlags;
s8 gZonesActive;
u8 sFlag302B;
u8 sFlag302C;
u8 sFlag302D;
int sRecent[30];
}

void HostA00F8() {
    sLastFrame = 0;
    gGameClock = -1;
    gPlayTime.Reset();
    sHostFlags = 0;
    sSaveFlags = 0;
    gZonesActive = 0;
    sFlag302B = 0;
    sFlag302C = 0;
    sFlag302D = 0;
    sSaveId = RandomTimeSeed(lbl_801ACAA4);
    for (int i = 0; i < 30; i++) {
        sRecent[i] = -1;
    }
}

void HostA0188() {
    HostA00F8();
}

PlayTime* HostA01A8(u32 slot) {
    if (slot < 10) {
        return &sSlotTimes[slot];
    }
    return 0;
}

void HostA01CC(u8 flag) {
    if (lbl_804D6DA4 == 0) {
        sFlag302C = flag;
    }
}

void HostA01E8() {
    if (gGameClock == -1) {
        sLastFrame = SBC_F20();
        gGameClock = 0;
        return;
    }
    u32 now = SBC_F20();
    u32 last = sLastFrame;
    sLastFrame = now;
    gGameClock = now - last;
    SBC_A44B8();
    SBC_1016F0();
    SBC_109FB0();
}

void HostA0258(int flags) {
    sHostFlags |= flags;
}

void HostA026C(int flags) {
    sHostFlags &= ~flags;
}

static inline bool InGame() {
    return gCurrentMode ? gCurrentMode->mId == MODE_GAME : false;
}

// Whether the host may save now.
int HostA0280() {
    if (lbl_804D7984 != 0) {
        return 0;
    }
#ifdef MODULE_SERVER
    if (lbl_4_bss_53FAC != 0 || !InGame()) {
        return 0;
    }
#else
    if (!InGame()) {
        return 0;
    }
#endif
    for (CellArrayIterator3 it = CellArrayIterator3(&sZones); !it.IsEnd(); it.Next()) {
        if (*(int*)((u8*)it.Get() + ZONE_TASK_MODE) != 0) {
            return 0;
        }
    }
    int ok = 0;
    if (sHostFlags == 0 && SBC_109F80() && gWorldId == -1) {
        ok = 1;
    }
    return ok;
}

void HostA0390(int flags) {
    sSaveFlags |= flags;
}

void HostA03A4(int flags) {
    sSaveFlags &= ~flags;
}

#ifdef MODULE_SERVER
// The error code of the save flags.
int Host13430() {
    u8 flags = sSaveFlags;
    if (flags == 0) {
        return 0;
    }
    if (flags & 1) {
        return 0x3F9;
    }
    int code = 0x3FB;
    if (flags & 2) {
        code = 0x3FA;
    }
    return code;
}

void Host13470(int map) {
    if (InGame()) {
        ((SModeGame*)gCurrentMode)->ClearWorld(map);
    }
}
#else
// Tells the client the account player's score and the zone's music.
void HostA03B8(int music) {
    u8 zone;
    u8 field;
    int player = (int)FirstAccountPlayer();
    SBC_A31D0(player);
    field = HostA049C(music);
    zone = HostA047C(music);
    player = SBC_BF46C(player);
    if (BeginHostMsg(0x178)) {
        HostWriteU32(music);
        HostWriteU32(player);
        HostWriteU8(zone);
        HostWriteU8(field);
        EndHostMsg();
    }
}
#endif

int HostA047C(int music) {
    return SBC_115658(music);
}

int HostA049C(int music) {
    return SBC_115898(music);
}

#ifdef MODULE_SERVER
bool Host13508(int id) {
    for (int i = 0; i < 30; i++) {
        if (id == sRecent[i]) {
            return true;
        }
    }
    return false;
}

void Host13540(int id) {
    int i;
    for (i = 0; i < 30; i++) {
        if (sRecent[i] == -1) {
            sRecent[i] = id;
            return;
        }
    }
    for (i = 0; i < 29; i++) {
        sRecent[i] = sRecent[i + 1];
    }
    sRecent[29] = id;
}
#else
void HostA0518();

void HostA04BC() {
    if (lbl_804D6DA4 != 1) HANG();
    lbl_804D6DA9 = 0;
    lbl_804D6DAC = 0xFF;
    StoreSystemSave(HostA0518);
    SetModeUpdateType(1);
}

void HostA0518() {
    SetModeUpdateType(0);
}

void HostA0570();

void HostA053C() {
    LeaveSavedWorld();
    StoreSystemSave(HostA0570);
    SetModeUpdateType(1);
}

void HostA0570() {
    SetModeUpdateType(0);
}
#endif

void HostA0594(bool flag) {
    if (lbl_804D6DA4 == 0) {
        sFlag302B = flag;
    }
}

void HostA05B0() {
    if (gZonesActive == 0) {
        gZonesActive = 1;
        SBC_101DFC();
    }
}

void HostA05E8() {
    if (gZonesActive != 0) {
        gZonesActive = 0;
    }
}

void HostA0604(mpsStream* stream) {
    stream->WriteU32(sSaveId);
    gPlayTime.Write(stream);
    for (u32 i = 0; i < 10; i++) {
        sSlotTimes[i].Write(stream);
    }
}

void HostA0678(mpsStream* stream) {
    stream->ReadU32(&sSaveId);
    gPlayTime.Read(stream);
    for (u32 i = 0; i < 10; i++) {
        sSlotTimes[i].Read(stream);
    }
}
