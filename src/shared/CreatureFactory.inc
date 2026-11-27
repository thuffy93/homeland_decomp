// The host's creature pool and factory (server SPlayer.cpp, alone
// unk_0C8F48.cpp): gNetObjects (a TObjArray<SCreature>), the per-creature
// state buffers, the creature constructors by kind, sub-player summoning and
// the player searches (by ID, name and account). Names are placeholders;
// functions other units call keep their address names (C linkage).
#include "types.h"
#include "game/SCreature.h"
#include "game/ObjArray.h"
#include "game/HostMsg.h"

#define HANG() while (true) {}

#ifdef MODULE_SERVER
#define PLAYER_MAX 0x23
#define CREATURE_MAX 0x45B
#define ACTION_BUF 0x78
#define InitCreatures fn_4_13F3C
#define ShutdownCreatures fn_4_13F78
#define DeleteCreatures fn_4_13FA4
#define NewAccountPlayer fn_4_14024
#define NewAccountPlayerWithId fn_4_140B4
#define NewSubPlayer fn_4_14130
#define MakeBoxUnstable fn_4_142C8
#define MakeBoxStable fn_4_14320
#define CountCreatures fn_4_14570
#define CountPlayers fn_4_145F4
#define CountConnected fn_4_14688
#define FindPlayerByName fn_4_1477C
#define FindPlayerByAccount fn_4_1485C
#define CheckNewAccount fn_4_14910
#define LoadAccount fn_4_14A7C
#define CreatureIndex fn_4_14C78
#define AllPlayersDead fn_4_14E08
#define Msg163 fn_4_14F00
#define Msg164 fn_4_14F04
#define Msg165 fn_4_14F08
#define FindSummonSpot fn_4_366B4
#define SubPlayerJoined fn_4_35F14
#define gBoxStates lbl_4_bss_4F66C
#else
#define PLAYER_MAX 0x12
#define CREATURE_MAX 0x6C
#define ACTION_BUF 0x60
#define InitCreatures fn_2_C8F48
#define ShutdownCreatures fn_2_C8F84
#define DeleteCreatures fn_2_C8FB0
#define NewAccountPlayer fn_2_C9030
#define NewAccountPlayerAt fn_2_C90B0
#define NewAccountPlayerWithId fn_2_C9138
#define NewSubPlayer fn_2_C91B4
#define InitFellow fn_2_C9224
#define NewFellowAt fn_2_C92AC
#define NewFellowWithId fn_2_C92F0
#define MakeBoxUnstable fn_2_C945C
#define MakeBoxStable fn_2_C94B4
#define NewNamedPlayer fn_2_C953C
#define CountCreatures fn_2_C98D0
#define CountPlayers fn_2_C9954
#define FindPlayerByName fn_2_C9A28
#define FindPlayerByAccount fn_2_C9B00
#define LocalFellow fn_2_C9CAC
#define CreatureIndex fn_2_C9CD0
#define AllPlayersDead fn_2_C9E5C
#define Msg163 fn_2_C9F54
#define Msg164 fn_2_C9F58
#define Msg165 fn_2_C9F5C
#define FindSummonSpot fn_2_C41F8
#define SubPlayerJoined fn_2_C3B68
#define gBoxStates lbl_2_bss_4C074
#endif
// The fellow with a given ID (it really takes the ID; its callers' symbol
// has no parameters).
#define FellowById PlayerFlagsC9BB4__Fv

extern "C" {
int strcmp(const char* a, const char* b);
void* fn_80019178(void* array, int index);        // CellArray::Get (main.dol)
void* fn_8001983C(void* objects, u16 id);         // a net object by ID (main.dol)
s32 fn_80005F9C(void);                            // the host's own account
extern char lbl_8017CCD0[];                       // the host player's name
extern int lbl_804D6DA4;                          // nonzero: two players
extern u8 gBoxStates[];                           // SAbioBoxStable.cpp
u8 FindSummonSpot(Vec2* out, SZone* zone, const Vec2* center, const f32* angle, u32 tries, f32 size, f32 dist, f32 step);
void SubPlayerJoined(SSubPlayer* p);
}
#ifndef MODULE_SERVER
extern "C" {
unsigned long strlen(const char* s);
char* strcpy(char* dst, const char* src);
char* strcat(char* dst, const char* src);
int sprintf(char* buf, const char* format, ...);
struct Random;
extern Random lbl_801ACAA4;                       // the game's random generator
u16 fn_8001A8E0(Random* r, u16 lo, u16 hi);
void fn_8001B600(int n, char* buf, int size);     // a number as text
int fn_80006BD0();                                // the local fellow's ID
}
extern const char* gCitizenNames[0x26C];
extern u8 gScriptClasses[];
void* FindScriptClass(void* table, const char* name);
void ScriptInit(void* self, void* cls, SCreature* owner);
struct MapText {
    u8 unk0[4];
    const char* mName;
};
MapText* FindMapText(int name);
#endif
f32 GetModelSize(int kind);
void HostSendEscaped(SPlayer* player);

// Walks a pool's used cells (CellIters00C77C.cpp).
struct CellPoolView;
struct CellIter {
    CellIter(void* array, int start, int count);
    CellIter(CellPoolView* array);
    void Next();
    SCreature* Get() { return (SCreature*)mArray->CellAt(mIndex); }

    /* 0x0 */ CellArray* mArray;
    /* 0x4 */ int mStart;
    /* 0x8 */ int mEnd;
    /* 0xC */ int mIndex;
};
// The same over the cells of one kind.
struct PoolIter {
    PoolIter(void* array, int start, int count, int kind);
    void Next();
    SAccountPlayer* Get() { return (SAccountPlayer*)mArray->CellAt(mIndex); }

    /* 0x00 */ CellArray* mArray;
    /* 0x04 */ int mKind;
    /* 0x08 */ int mStart;
    /* 0x0C */ int mEnd;
    /* 0x10 */ int mIndex;
};

inline void* operator new(u32, void* p) {
    return p;
}

static inline f32 Radius(SCreature* c) {
    return *(f32*)((u8*)c + 8);
}

u8 sActionBuffers[CREATURE_MAX][2][ACTION_BUF];
u8 sAliveBuffers[CREATURE_MAX][2][0x14];
TObjArray<SCreature> gNetObjects;

extern "C" {

void InitCreatures() {
    gNetObjects.Create(2, sizeof(SAccountPlayer), CREATURE_MAX, (int)"SCreatureManager");
}

void DeleteCreatures();

void ShutdownCreatures() {
    DeleteCreatures();
    gNetObjects.Release();
}

void DeleteCreatures() {
    int i = gNetObjects.mCount;
    while (i-- != 0) {
        if (gNetObjects.mUsed[i]) {
            delete (SCreature*)fn_80019178(&gNetObjects, i);
        }
    }
}

SAccountPlayer* FindPlayerByName(const char* name);

static inline void* CheckCell(void* p) {
    if (!p) {
        HANG();
    }
    return p;
}

SAccountPlayer* NewAccountPlayer(int a, const u8* look, int b, const char* name) {
#ifdef MODULE_SERVER
    if (FindPlayerByName(name)) {
        HANG();
    }
#endif
    return ::new (CheckCell(gNetObjects.AllocBefore(sizeof(SAccountPlayer), PLAYER_MAX))) SAccountPlayer(a, look, b, name);
}

#ifndef MODULE_SERVER
SAccountPlayer* NewAccountPlayerAt(u32 index, int a, const u8* look, int b, const char* name) {
    if (index >= PLAYER_MAX) {
        HANG();
    }
    return ::new (CheckCell(gNetObjects.AllocAt(sizeof(SAccountPlayer), index))) SAccountPlayer(a, look, b, name);
}
#endif

SAccountPlayer* NewAccountPlayerWithId(u16 id, int a, const u8* look) {
    return ::new (CheckCell(gNetObjects.AllocId(sizeof(SAccountPlayer), id))) SAccountPlayer(a, look, -1, "\x83\x4E\x83\x47\x83\x58\x83\x5E\x81\x5B");
}

SSubPlayer* NewSubPlayer(int name, SAccountPlayer* partner) {
#ifdef MODULE_SERVER
    return ::new (CheckCell(gNetObjects.AllocBefore(sizeof(SSubPlayer), PLAYER_MAX))) SSubPlayer(name, partner);
#else
    return ::new (CheckCell(gNetObjects.AllocAt(sizeof(SSubPlayer), 1))) SSubPlayer(name, partner);
#endif
}

#ifndef MODULE_SERVER
// A fellow built in a cell, with its script instance.
SFellow* InitFellow(void* cell, int name) {
    SFellow* f = ::new (CheckCell(cell)) SFellow(name);
    void* cls = FindScriptClass(gScriptClasses, FindMapText(name)->mName);
    if (!cls) {
        HANG();
    }
    ScriptInit(&f->mScriptObj, cls, f);
    return f;
}

SFellow* NewFellowAt(int index, int name) {
    return InitFellow(gNetObjects.AllocAt(sizeof(SFellow), index), name);
}

SFellow* NewFellowWithId(u16 id, int name) {
    return InitFellow(gNetObjects.AllocId(sizeof(SFellow), id), name);
}
#endif

}

// SCreature.h's SMonster (server) and SThoughtBeing are 4 bytes short of
// the sizes the original allocates, so those two give the size by hand.
#ifdef MODULE_SERVER
#define MONSTER_SIZE 0x4BC
#else
#define MONSTER_SIZE 0x4B8
#endif
#define THOUGHT_BEING_SIZE 0x480
#define NEW_SIZED(size) ::new (SCreature::operator new(size))

SCreature* MakeCreature0(int kind) {
    return NEW_SIZED(MONSTER_SIZE) SMonster(kind);
}

SCreature* MakeCreature1(int name) {
    return new SCitizen(name);
}

SCreature* MakeCreature2(int a) {
    return NEW_SIZED(THOUGHT_BEING_SIZE) SThoughtBeing(a);
}

SCreature* MakeCreature3(int a) {
    return new SAbio(a, 0x8080);
}

extern "C" {

SCreature* MakeBoxUnstable(int a, int kind) {
    return new SAbioBoxUnstable(a, kind);
}

SCreature* MakeBoxStable(int a, u8 box, s8 kind, u16 count) {
    if (gBoxStates[box] != 2) {
        return new SAbioBoxStable(a, box, kind, count);
    }
    return 0;
}

u32 CountCreatures();
SAccountPlayer* FindPlayerByAccount(int account);

#ifndef MODULE_SERVER
// The second local player: a free ID, and the citizen name of its kind (with
// a number while it is taken) unless it has its own.
SAccountPlayer* NewNamedPlayer(int kind, const char* name) {
    if (lbl_804D6DA4 == 0) {
        HANG();
    }
    if (CountCreatures() == PLAYER_MAX) {
        return 0;
    }
    u16 id;
    do {
        id = fn_8001A8E0(&lbl_801ACAA4, 0x1000, 0xFFFF);
    } while (FindPlayerByAccount(id));
    char text[0x15] = {0};
    if (name && strlen(name)) {
        strcpy(text, name);
    } else {
        char base[0x15] = {0};
        char number[4];
        if (kind == 0) {
            HANG();
        }
        if (kind >= 0x26C) {
            HANG();
        }
        strcpy(base, gCitizenNames[kind]);
        strcpy(text, base);
        int i = 2;
        do {
            if (!FindPlayerByName(text)) {
                break;
            }
            strcpy(text, base);
            fn_8001B600(i, number, 2);
            strcat(text, number);
        } while (i++ < 10);
    }
    if (FindPlayerByName(text)) {
        sprintf(text, "%d", id);
    }
    return NewAccountPlayer(kind, 0, id, text);
}
#endif

}

void* SummonSubPlayer(int kind, SAccountPlayer* owner) {
    if (lbl_804D6DA4 != 0) {
        HANG();
    }
    if (CountCreatures() == PLAYER_MAX || owner->GetHandsLeader()) {
        HostSendEscaped(owner);
        if (BeginHostMsg(0x172)) {
            HostWriteSize(7);
            EndHostMsg();
        }
        return 0;
    }
    f32 size = GetModelSize(kind);
    Vec2 pos;
    if (!FindSummonSpot(&pos, (SZone*)owner->V84(), &owner->mPos, &owner->mFacing, 4, size, 0.1f + (size + Radius(owner)), 0.7853982f)) {
        HostSendEscaped(owner);
        if (BeginHostMsg(0x172)) {
            HostWriteSize(8);
            EndHostMsg();
        }
        return 0;
    }
    SSubPlayer* sub = NewSubPlayer(kind, owner);
    owner->mZone->AddCreature(sub, &pos);
    sub->Escape();
    sub->BlockWarp(0xC);
    HostSendEscaped(owner);
    SubPlayerJoined(sub);
    return sub;
}

#ifdef MODULE_SERVER
int SCreature::V84() {
    return (int)mZone;
}
#endif

extern "C" {

// The used cells in the players' range.
u32 CountCreatures() {
    u32 n = 0;
    CellIter it = CellIter(&gNetObjects, 0, PLAYER_MAX);
    for (; it.mIndex < it.mEnd; it.Next()) {
        n++;
    }
    return n;
}

// The account players (registered).
int CountPlayers() {
    int n = 0;
    PoolIter it = PoolIter(&gNetObjects, 0, PLAYER_MAX, 0x8011);
    for (; it.mIndex < it.mEnd; it.Next()) {
        n++;
    }
    return n;
}

#ifdef MODULE_SERVER
// The account players with a client (connected).
int CountConnected() {
    int n = 0;
    PoolIter it = PoolIter(&gNetObjects, 0, PLAYER_MAX, 0x8011);
    for (; it.mIndex < it.mEnd; it.Next()) {
        if (it.Get()->m4EC) {
            n++;
        }
    }
    return n;
}
#endif

}

SAccountPlayer* FindPlayer(u16 id) {
    SCreature* c = (SCreature*)fn_8001983C(&gNetObjects, id);
    if (c) {
        return ToAccountPlayer(c);
    }
    return 0;
}

extern "C" {

SAccountPlayer* FindPlayerByName(const char* name) {
    PoolIter it = PoolIter(&gNetObjects, 0, PLAYER_MAX, 0x8011);
    for (; it.mIndex < it.mEnd; it.Next()) {
        SAccountPlayer* p = it.Get();
        if (strcmp(p->GetName(), name) == 0) {
            return p;
        }
    }
    return 0;
}

}

#ifdef MODULE_SERVER
const char* SPlayer::GetName() {
    return mName;
}
#endif

extern "C" {

SAccountPlayer* FindPlayerByAccount(int account) {
    PoolIter it = PoolIter(&gNetObjects, 0, PLAYER_MAX, 0x8011);
    for (; it.mIndex < it.mEnd; it.Next()) {
        SAccountPlayer* p = it.Get();
        if (account == p->m5B8) {
            return p;
        }
    }
    return 0;
}

#ifdef MODULE_SERVER
// Whether a new account may join: 0, or the error.
int CheckNewAccount(int account, const char* name) {
    if (account == fn_80005F9C()) {
        return 0x3FD;
    }
    if (strcmp(name, lbl_8017CCD0) == 0) {
        return 0x3F7;
    }
    u32 n = 0;
    CellIter it = CellIter(&gNetObjects, 0, PLAYER_MAX);
    for (; it.mIndex < it.mEnd; it.Next()) {
        SAccountPlayer* p = AsAccountPlayer(it.Get());
        if (p) {
            bool sameAccount = account == p->m5B8;
            bool sameName = strcmp(p->GetName(), name) == 0;
            if (sameAccount && sameName) {
                return 0x3F5;
            }
            if (sameName) {
                return 0x3F7;
            }
            if (sameAccount) {
                return 0x3F6;
            }
        }
        n++;
    }
    int error = 0;
    if (n >= PLAYER_MAX) {
        error = 0x3F4;
    }
    return error;
}

// The saved player of an account, or 0 with the error.
SAccountPlayer* LoadAccount(int account, const char* name, int* error) {
    if (account == fn_80005F9C()) {
        *error = 0x3FD;
        return 0;
    }
    PoolIter it = PoolIter(&gNetObjects, 0, PLAYER_MAX, 0x8011);
    for (; it.mIndex < it.mEnd; it.Next()) {
        SAccountPlayer* p = it.Get();
        if (strcmp(p->GetName(), name) == 0 && account == p->m5B8) {
            if (p->m4EC || (p->mFlags48 & 2)) {
                *error = 0x3FC;
                return 0;
            }
            *error = 0;
            return p;
        }
    }
    *error = 0x3F8;
    return 0;
}
#endif

SFellow* FellowById(int id) {
    CellIter it = CellIter((CellPoolView*)&gNetObjects);
    while (it.mIndex < it.mEnd) {
        SFellow* f = FellowOf(it.Get());
        it.Next();
        if (f && id == ((SCreature*)f)->unk2) {
            return f;
        }
    }
    HANG();
    return 0;
}

#ifndef MODULE_SERVER
}

SAccountPlayer* FirstAccountPlayer() {
    SCreature* c = (SCreature*)fn_80019178(&gNetObjects, 0);
    if (!c) {
        HANG();
    }
    return ToAccountPlayer(c);
}

extern "C" {

SFellow* LocalFellow() {
    return FellowById(fn_80006BD0());
}
#endif

int CreatureIndex(SCreature* c) {
    return gNetObjects.IndexOf(c);
}

}

static inline void InitHandler(TStateHandlerExtBuf<SCreature>* h, SCreature* owner, u8* buf, u32 size) {
    h->mOwner = owner;
    h->mCurrent = 0;
    h->mBufA = buf;
    h->mBufB = buf + size;
}

void SCreature::InitActionStates() {
    InitHandler(&mActionStates, this, sActionBuffers[gNetObjects.IndexOf(this)][0], ACTION_BUF);
}

void SCreature::FreeActionStates() {
    if (mActionStates.mCurrent) {
        mActionStates.mCurrent->Exit(mActionStates.mOwner);
    }
    mActionStates.mCurrent = 0;
}

#ifdef MODULE_SERVER
void TState<SCreature>::Exit(SCreature*) {}
#endif

void SCreature::InitAliveStates() {
    InitHandler(&mAliveStates, this, sAliveBuffers[gNetObjects.IndexOf(this)][0], 0x14);
}

void SCreature::FreeAliveStates() {
    if (mAliveStates.mCurrent) {
        mAliveStates.mCurrent->Exit(mAliveStates.mOwner);
    }
    mAliveStates.mCurrent = 0;
}

extern "C" {

// Whether every account player is undead and one of them has m65D clear.
bool AllPlayersDead() {
    PoolIter it = PoolIter(&gNetObjects, 0, PLAYER_MAX, 0x8011);
    if (it.mIndex >= it.mEnd) {
        return 0;
    }
    u8 all = 1;
    for (; it.mIndex < it.mEnd; it.Next()) {
        if (!it.Get()->Base()->IsUndead()) {
            return 0;
        }
        if (!it.Get()->m65D) {
            all = 0;
        }
    }
    return !all;
}

void Msg163() {}
void Msg164() {}
void Msg165() {}

}
