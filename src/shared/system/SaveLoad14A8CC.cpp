// Loading a saved game (alone SaveLoad14A8CC, server SaveLoad14A8CC): reads the
// save's sections (SSystem, SZoneManager, Item, AmeGlobal, BoxStable,
// Jailbreak, Devil, Podium, SSound) and the players (the account player and
// its fellows), opens the zone, places the party there and waits until
// everyone has arrived. Callees without stable names go through
// game/ScriptBuiltinCallees.h. Names are placeholders.
#include "types.h"
#include "game/common.h"
#include "game/ScriptBuiltinCallees.h"

extern "C" void* memset(void* dst, int c, u32 n);

#define HANG() while (true) {}

#ifdef MODULE_SERVER
#define PLAYER_MAX 0x23
#define LOAD_MODE 3
#else
#define PLAYER_MAX 0x12
#endif

class mpsStream {
public:
    void ReadS8(s8* out);
    void ReadU16(u16* out);
    void ReadU32(u32* out);
};

// The host creature, only as far as its vtable (at +0x54, after the
// Creature base's fields): the save reader is slot 0x174. The other slots
// are placeholders (game/SCreature.h has the real ones).
#define SLOT(n) virtual void S##n();
class SCreature {
public:
    void ConnectHands(SCreature* other, f32 a, int b, int c);

    u8 mBase[0x54];
    virtual ~SCreature();
    SLOT(C) SLOT(10) SLOT(14) SLOT(18) SLOT(1C) SLOT(20) SLOT(24) SLOT(28) SLOT(2C) SLOT(30) SLOT(34) SLOT(38) SLOT(3C) SLOT(40) SLOT(44) SLOT(48) SLOT(4C) SLOT(50) SLOT(54) SLOT(58) SLOT(5C) SLOT(60) SLOT(64) SLOT(68) SLOT(6C) SLOT(70) SLOT(74) SLOT(78) SLOT(7C) SLOT(80) SLOT(84) SLOT(88) SLOT(8C) SLOT(90) SLOT(94) SLOT(98) SLOT(9C) SLOT(A0) SLOT(A4) SLOT(A8) SLOT(AC) SLOT(B0) SLOT(B4) SLOT(B8) SLOT(BC) SLOT(C0) SLOT(C4) SLOT(C8) SLOT(CC) SLOT(D0) SLOT(D4) SLOT(D8) SLOT(DC) SLOT(E0) SLOT(E4) SLOT(E8) SLOT(EC) SLOT(F0) SLOT(F4) SLOT(F8) SLOT(FC) SLOT(100) SLOT(104) SLOT(108) SLOT(10C) SLOT(110) SLOT(114) SLOT(118) SLOT(11C) SLOT(120) SLOT(124) SLOT(128) SLOT(12C) SLOT(130) SLOT(134) SLOT(138) SLOT(13C) SLOT(140) SLOT(144) SLOT(148) SLOT(14C) SLOT(150) SLOT(154) SLOT(158) SLOT(15C) SLOT(160) SLOT(164) SLOT(168) SLOT(16C) SLOT(170)
    virtual void Load(mpsStream* s); // slot 0x174
};
#undef SLOT

class SZone {
public:
    void Load();
};

f32 GetDirAngle(s8 dir);
void LoadItemFlags(mpsStream* s);
void ReadState(mpsStream* s);
void Host115B48(void* s);

// main.dol: the save's section tags, the progress bar and the card.
extern "C" {
void LoadSectionBegin(mpsStream* s, const char* tag);  // a section starts
u8 LoadSectionEnd(mpsStream* s);                     // still readable
void StreamReadU8s(mpsStream* s, void* dst, int n); // reads n bytes
void AddLoadingProgress(int n);                          // progress
void MemoryCardStartLoad(void* card, int mode, void* done);
SCreature* ObjArrayFindById(void* objects, int id);    // a net object by id
#ifdef MODULE_SERVER
void ReadChargeSheet(void* p, mpsStream* s);
#endif
}
#ifdef MODULE_SERVER
// Server-only readers (address names).
extern "C" void LoadGodSystem(void* list, mpsStream* s);
extern u8 gGodChargeSheet[]; // the god charge sheet (server GodChargeSheet.cpp)
extern u8 gActingList[];
#else
// Alone-only callees (address names).
extern "C" SCreature* CreateFellowWithId(u16 a, u16 b);
#endif
extern s32 gNotFirstPlay; // 0: the first-play adventure, 1: every other scene
extern s8 gCardReportSaved;
extern u8 gSaveFileName[];
extern u8 gNetObjects[];

// A loaded player (0x14 bytes; its constructor is in the next unit).
struct SaveEntry {
    SaveEntry();

    SCreature* mCreature;
    s16 mKind;
    u8 unk6[2];
    Vec2 mPos;
    s8 mFollows; // fellows: follows the account player
    s8 mArrived;
    u8 unk12[2];
};

// The party: its members' ids, in hand-connecting order.
struct SaveParty {
    s8 mCount;
    u8 unk1;
    u16 mIds[PLAYER_MAX];
};

// Unreferenced file statics (as in AppearanceCCreature).
static u32 sRed = 0xA40025FF;
static u32 sYellow = 0xFFD63FFF;
static u32 sGreen = 0x67CC67FF;
static u8 sUnkC = 1;
static f64 sUnk10 = 3.0;
static f64 sUnk18 = 0.5;

typedef void (*LoadCallback)(int err);

static int sState; // 1: reading, 2: placing, 3: waiting
SaveEntry sEntries[PLAYER_MAX]; // also read by Host10DBD4.cpp
static int sCount;
static SaveParty sParty;
static LoadCallback sDone;

void ClearSave();
void PlaceParty();
void WaitArrival();
void PlacePartyIfLoaded();
void FinishLoad();
u8 ReadSave(mpsStream* s);
#ifdef MODULE_SERVER
void PlaceLoadedPlayers();
#else
void OpenSaveZone();
#endif
u8 ReadAccountPlayer(SaveEntry* e, mpsStream* s);
u8 ReadFellow(SaveEntry* e, mpsStream* s);
void ReadParty(mpsStream* s);

void ResetSave() {
    ClearSave();
}

#ifndef MODULE_SERVER
int SaveIdle() {
    return sState == 0 ? 1 : 0;
}
#endif

void ClearSave() {
    sState = 0;
    memset(sEntries, 0, sizeof(sEntries));
    sCount = 0;
    sDone = 0;
}

void UpdateSave() {
    switch (sState) {
    case 1:
        break;
    case 2:
        PlacePartyIfLoaded();
        break;
    case 3:
        WaitArrival();
        break;
    }
}

void LoadDone(int err, mpsStream* s);

void StartLoad(LoadCallback done) {
    if (sDone != 0) {
        HANG();
    }
#ifdef MODULE_SERVER
    int mode = LOAD_MODE;
#else
    int mode = 1;
    if (gNotFirstPlay != 0) {
        mode = 2;
    }
#endif
    MemoryCardStartLoad(gSaveFileName, mode, (void*)LoadDone);
    gCardReportSaved = 1;
    sDone = done;
    sState = 1;
}

void LoadDone(int err, mpsStream* s) {
    if (err == 0) {
        AddLoadingProgress(1);
        if (ReadSave(s)) {
#ifdef MODULE_SERVER
            PlaceLoadedPlayers();
#else
            OpenSaveZone();
#endif
            return;
        }
        err = -0x7F;
    }
    sDone(err);
    sDone = 0;
    sState = 0;
}

#ifndef MODULE_SERVER
void OpenSaveZone() {
    SZone* zone = (SZone*)SBC_1018F8(0x12B);
    if (zone == 0) {
        HANG();
    }
    zone->Load();
    sState = 2;
}
#endif

void PlacePartyIfLoaded() {
    if (SBC_10749C()) {
        AddLoadingProgress(1);
        PlaceParty();
    }
}

// The creature with a net id.
static inline SCreature* Find(u16 id) {
    return ObjArrayFindById(gNetObjects, id);
}

void PlaceParty() {
    void* zone = (void*)SBC_1017EC((void*)0x12B);
    Vec2* pos;
    SaveEntry* e;
    if (zone == 0) {
        HANG();
    }
    for (int i = 0; i < sCount; i++) {
        SBC_10315C(zone, sEntries[i].mCreature, (void*)&VEC2_ZERO);
    }
    for (int i = 0; i < sCount; i++) {
        SaveEntry* f = &sEntries[i];
        if (f->mFollows) {
            SBC_B96B0((int)sEntries[0].mCreature, (int)f->mCreature);
        }
    }
    SCreature* prev = Find(sParty.mIds[0]);
    for (int i = 0; i < sParty.mCount - 1; i++) {
        SCreature* c = Find(sParty.mIds[i + 1]);
        prev->ConnectHands(c, 1.0f, 0, 1);
        prev = c;
    }
    SBC_108A9C((void*)SBC_1017EC((void*)0x12B), sEntries[0].mKind, 5, 0);
    f32 angle = GetDirAngle(0);
    pos = &sEntries[0].mPos;
    SBC_109084(sEntries[0].mCreature, pos, &angle);
    if (gNotFirstPlay == 0) {
        for (int i = 1; i < sCount; i++) {
            e = &sEntries[i];
            if (e->mFollows) {
                f32 a = GetDirAngle(0);
                SBC_109084(e->mCreature, pos, &a);
            }
        }
    } else {
        for (int i = 1; i < sCount; i++) {
            e = &sEntries[i];
            f32 a = GetDirAngle(0);
            SBC_109084(e->mCreature, &e->mPos, &a);
        }
    }
    SBC_108C1C();
    sState = 3;
}

#ifdef MODULE_SERVER
// The server opens no zone: it places each loaded player at its own spot and waits, as
// PlaceParty does for a party.
void PlaceLoadedPlayers() {
    SaveEntry* e;
    for (int i = 0; i < sCount; i++) {
        e = &sEntries[i];
        SBC_108A9C(0, e->mKind, 5, 0);
        f32 angle = GetDirAngle(0);
        SBC_109084(e->mCreature, &e->mPos, &angle);
        SBC_108C1C();
    }
    sState = 3;
}
#endif

void WaitArrival() {
    for (int i = 0; i < sCount; i++) {
        SaveEntry* e = &sEntries[i];
        if (e->mArrived == 0 && !(*((u8*)e->mCreature + 0x48) & 1)) {
            e->mArrived = 1;
            AddLoadingProgress(1);
        }
    }
    if (SBC_109F80()) {
        if ((u32)sCount < PLAYER_MAX) {
            AddLoadingProgress(PLAYER_MAX - sCount);
        }
        FinishLoad();
    }
}

void FinishLoad() {
    sDone(0);
    ClearSave();
}

u8 ReadSave(mpsStream* s) {
    LoadSectionBegin(s, "SSystem");
    SBC_A0678(s);
    if (!LoadSectionEnd(s)) {
        return 0;
    }
    LoadSectionBegin(s, "SZoneManager");
    SBC_101D28(s);
    if (!LoadSectionEnd(s)) {
        return 0;
    }
    LoadSectionBegin(s, "Item");
    LoadItemFlags(s);
    if (!LoadSectionEnd(s)) {
        return 0;
    }
    LoadSectionBegin(s, "AmeGlobal");
    SBC_1475A0(s);
    if (!LoadSectionEnd(s)) {
        return 0;
    }
    LoadSectionBegin(s, "BoxStable");
    SBC_A76B4(s);
    if (!LoadSectionEnd(s)) {
        return 0;
    }
    LoadSectionBegin(s, "Jailbreak");
    ReadState(s);
    if (!LoadSectionEnd(s)) {
        return 0;
    }
    LoadSectionBegin(s, "Devil");
    SBC_119AA4(s);
    if (!LoadSectionEnd(s)) {
        return 0;
    }
    LoadSectionBegin(s, "Podium");
    Host115B48(s);
    if (!LoadSectionEnd(s)) {
        return 0;
    }
    LoadSectionBegin(s, "SSound");
    SBC_1167E4(s);
    if (!LoadSectionEnd(s)) {
        return 0;
    }
#ifdef MODULE_SERVER
    LoadSectionBegin(s, "GodChargeSheet");
    ReadChargeSheet(gGodChargeSheet, s);
    if (!LoadSectionEnd(s)) {
        return 0;
    }
    LoadSectionBegin(s, "GodSystem");
    LoadGodSystem(gActingList, s);
    if (!LoadSectionEnd(s)) {
        return 0;
    }
    s->ReadU32((u32*)&sCount);
    if (gNotFirstPlay != 0) {
        for (int i = 0; i < sCount; i++) {
            if (!ReadAccountPlayer(&sEntries[i], s)) {
                return 0;
            }
        }
    }
#else
    s->ReadU32((u32*)&sCount);
    if (gNotFirstPlay == 0) {
        ReadAccountPlayer(&sEntries[0], s);
        for (int i = 1; i < sCount; i++) {
            if (!ReadFellow(&sEntries[i], s)) {
                return 0;
            }
        }
        ReadParty(s);
    } else {
        for (int i = 0; i < sCount; i++) {
            if (!ReadAccountPlayer(&sEntries[i], s)) {
                return 0;
            }
        }
        ReadParty(s);
    }
#endif
    return 1;
}

struct SaveCreatureVtbl;
static inline void LoadCreature(SCreature* c, mpsStream* s) {
    c->Load(s);
}

u8 ReadAccountPlayer(SaveEntry* e, mpsStream* s) {
    u8 key[4];
    u16 a;
    u16 b;
    LoadSectionBegin(s, "SAccountPlayer-Header");
    s->ReadU16(&a);
    s->ReadU16(&b);
    StreamReadU8s(s, key, 4);
    s->ReadU16((u16*)&e->mKind);
    s->ReadU32((u32*)&e->mPos.x);
    s->ReadU32((u32*)&e->mPos.y);
    s->ReadS8(&e->mFollows);
    if (!LoadSectionEnd(s)) {
        return 0;
    }
    e->mCreature = (SCreature*)SBC_C9138(a, b, key);
    LoadSectionBegin(s, "SAccountPlayer");
    LoadCreature(e->mCreature, s);
    if (!LoadSectionEnd(s)) {
        return 0;
    }
    if (e->mKind == 0x102) {
        HANG();
    }
    return 1;
}

#ifdef MODULE_SERVER
// The server's copy of ReadFellow was stripped from the module (nothing
// calls it), but its tag strings stayed in .data.
static char sFellowHeaderTag[] = "SFellow-Header";
static char sFellowTag[] = "SFellow";
#else
u8 ReadFellow(SaveEntry* e, mpsStream* s) {
    u16 a;
    u16 b;
    LoadSectionBegin(s, "SFellow-Header");
    s->ReadU16(&a);
    s->ReadU16(&b);
    s->ReadU32((u32*)&e->mPos.x);
    s->ReadU32((u32*)&e->mPos.y);
    s->ReadS8(&e->mFollows);
    if (e->mFollows) {
        e->mKind = sEntries[0].mKind;
    } else {
        e->mKind = -1;
    }
    if (!LoadSectionEnd(s)) {
        return 0;
    }
    e->mCreature = CreateFellowWithId(a, b);
    LoadSectionBegin(s, "SFellow");
    LoadCreature(e->mCreature, s);
    return LoadSectionEnd(s) != 0;
}

void ReadParty(mpsStream* s) {
    StreamReadU8s(s, &sParty, sizeof(sParty));
}
#endif
