// The creature manager (client): the object table, creating and finding
// creatures. RTTI and the table's name call it CCreatureManager; the unit
// keeps the splitter's name. Placeholder names.
// NONMATCHING: draft, in progress.
#include "game/StateCCP.h"
#include "game/StateCMonster.h"
#include "game/Camera.h"
#include "game/main/CellArray.h"

// The object table (main.dol unk_80019524).
class ObjArray : public CellArray {
public:
    ObjArray();
    virtual void Init(void* mem, s32 cellSize, s32 count, int arg);
    virtual void Create(int heap, s32 cellSize, s32 count, int arg);
    virtual void Release();
    virtual void Free(int index);
};

// A walk over the creatures in the object table (ObjectIters00B71C.cpp).
struct ObjectRange {
    ObjectRange(Camera* camera);
    void Next();

    CCreature** mBegin;
    CCreature** mEnd;
    CCreature** mCur;
};

class CCitizen : public CCreature {
public:
    CCitizen(int id, int name, int a, int b, int c, int d, f32 e);
    virtual int VD0();
    u8 unk3B8[0x3D0 - 0x3B8];
};
class CThoughtBeing : public CCreature {
public:
    CThoughtBeing(int id, int a, int b, int c, int d);
    virtual int VD0();
    u8 unk3B8[4];
};
class CAbio : public CCreature {
public:
    CAbio(int id, int a, int b, int c, int d, int e); // fn_3_19434 (CAbio_3.cpp)
    virtual int VD0();
    u8 unk3B8[4];
};
class CNetPlayer : public CPlayer {
public:
    CNetPlayer(int id, int a, int b, int c, int d, int e, int f, int g, int h, int i, u8 j, u8 k, int l); // fn_3_330D8
    virtual int VD0();
    u8 unk404[0x424 - 0x404];
};
class CSubPlayer : public CControllablePlayer {
public:
    CSubPlayer(int id, int a, int b, int c, int d, int e, int f, int type, int g);
    virtual int VD0();
    virtual PlayerData* GetData();
    virtual void StartWalk();
    virtual void Walk(const Vec2* from, const Vec2* to, u8 a);
    virtual Menu* V11C();
    virtual Menu* V120();
    virtual Menu* OpenMainMenu();
    virtual Menu* V128();
};

ObjArray gObjectTable;
CCreature* gLocalPlayer;
CCreature* gSubPlayer;
extern "C" {
CCreature* fn_80019178(ObjArray* table, int index); // the object in a cell (main.dol)
void fn_3_1F6C8(CCreature* creature);              // deletes a creature (CCreature.cpp)
void OSYieldThread();
}

void DeleteCreatures();
void StopMotion(CPlayer* player); // (CPlayer.cpp)
extern "C" {
void fn_8001BFB8();                                         // (main.dol)
void* fn_80017DDC(unsigned long size, void* buf, unsigned long cap); // placement new with a check (main.dol)
void* memset(void* dst, int c, unsigned long n);
}
// The creatures kept across a zone change (CZone.cpp). Placeholder.
struct KeepList {
    /* 0x00 */ u16 mIds[0x24];
    /* 0x48 */ int mCount;
    /* 0x4C */ u8 unk4C[4];
};
extern KeepList lbl_3_bss_5BB68;

// A reflect slot of a creature (0x2C bytes). Placeholder names.
struct ReflectSlot {
    ReflectSlot() { mActive = 0; }
    ~ReflectSlot() {
        mActive = 0;
        mObject = 0;
    }

    /* 0x00 */ void* mObject;
    /* 0x04 */ u8 mActive;
    /* 0x05 */ u8 unk5[0x27];
};
struct ReflectSet {
    static void* operator new(unsigned long size, void* buf, unsigned long cap) { return fn_80017DDC(size, buf, cap); }
    ReflectSet(CCreature* owner) : mOwner(owner) {
        m4 = 0;
        memset(mSlots, 0, sizeof(mSlots));
    }

    /* 0x00 */ CCreature* mOwner;
    /* 0x04 */ int m4;
    /* 0x08 */ ReflectSlot mSlots[8];
};

void InitCreatures() {
    gObjectTable.Create(2, 0x7AC, 0x41, (int)"CCreatureManager");
    gLocalPlayer = 0;
    gSubPlayer = 0;
}

void ReleaseCreatures() {
    DeleteCreatures();
    gObjectTable.Release();
}

void DeleteCreatures() {
    ObjArray* table = &gObjectTable;
    for (int i = table->mCount; i--;) {
        if (table->mUsed[i]) {
            fn_3_1F6C8(fn_80019178(table, i));
        }
    }
}

// Runs every creature; deletes those marked.
void UpdateCreatures() {
    ObjectRange range = ObjectRange(&gCamera);
    while (range.mCur < range.mEnd) {
        CCreature* c = *range.mCur;
        range.Next();
        c->VDC();
        if (c->m369) {
            fn_3_1F6C8(c);
        }
        OSYieldThread();
    }
}

CCreature* CreateMyPlayer(int id, int a, int b, int c, int d, int e, int f, int g, int h, int i) {
    return gLocalPlayer = new CMyPlayer(id, a, b, c, d, e, f, g, h, i);
}

CCreature* CreateSubPlayer(int id, int a, int b, int c, int d, int e, int f, int type, int g) {
    return gSubPlayer = new CSubPlayer(id, a, b, c, d, e, f, type, g);
}

CCreature* CreateNetPlayer(int id, int a, int b, int c, int d, int e, int f, int g, int h, int i, u8 j, u8 k, int l) {
    return new CNetPlayer(id, a, b, c, d, e, f, g, h, i, j, k, l);
}

CCreature* CreateMonster(int id, int a, int b, int c, int d, int e, f32 f) {
    return new CMonster(id, a, b, c, d, e, f);
}

CCreature* CreateCitizen(int id, int name, int a, int b, int c, int d, f32 e) {
    return new CCitizen(id, name, a, b, c, d, e);
}

CCreature* CreateThoughtBeing(int id, int a, int b, int c, int d) {
    return new CThoughtBeing(id, a, b, c, d);
}

CCreature* CreateAbio(int id, int a, int b, int c, int d, int e) {
    return new CAbio(id, a, b, c, d, e);
}

// The number of players.
int CountPlayers() {
    int count = 0;
    ObjectRange range = ObjectRange(&gCamera);
    while (range.mCur < range.mEnd) {
        if ((*range.mCur)->mType & 0x10) {
            count++;
        }
        range.Next();
    }
    return count;
}

int CountNonPlayers() {
    int count = 0;
    ObjectRange range = ObjectRange(&gCamera);
    while (range.mCur < range.mEnd) {
        if (!((*range.mCur)->mType & 0x10)) {
            count++;
        }
        range.Next();
    }
    return count;
}

CCreature* FindCreature(u16 id) {
    ObjectRange range = ObjectRange(&gCamera);
    while (range.mCur < range.mEnd) {
        CCreature* c = *range.mCur;
        range.Next();
        if (c->mId == id) {
            return c;
        }
    }
    return 0;
}

// The local players wait for the host.
void WaitForHost() {
    ChangeState((CControllablePlayer*)gLocalPlayer, new ((CControllablePlayer*)gLocalPlayer) StateCCPWaitMessage);
    if (gSubPlayer) {
        ChangeState((CControllablePlayer*)gSubPlayer, new ((CControllablePlayer*)gSubPlayer) StateCCPWaitMessage);
    }
}

void ResetPlayerView() {
    ObjectRange range = ObjectRange(&gCamera);
    while (range.mCur < range.mEnd) {
        CCreature* c = *range.mCur;
        c->GetBalloon()->Clear();
        c->mFloatText.Clear();
        range.Next();
    }
    fn_8001BFB8();
}

// Clears the creatures for a zone change: all of them (modes 1 and 3), or
// all but the kept players.
void ClearCreatures(int mode) {
    KeepList* keep = &lbl_3_bss_5BB68;
    ObjectRange range = ObjectRange(&gCamera);
    while (range.mCur < range.mEnd) {
        CCreature* c = *range.mCur;
        if (mode == 1 || mode == 3) {
            fn_3_1F6C8(c);
        } else {
            int found;
            int i;
            for (i = 0; i < keep->mCount; i++) {
                if (c->mId == keep->mIds[i]) {
                    break;
                }
            }
            found = i < keep->mCount ? i : -1;
            if (found >= 0) {
                if (!(c->mType & 0x10)) {
                    while (true) {
                    }
                }
                StopMotion((CPlayer*)c);
            } else {
                if (c->mType == 0x4011) {
                    while (true) {
                    }
                }
                if (c->mType == 0x4012) {
                    while (true) {
                    }
                }
                fn_3_1F6C8(c);
            }
        }
        range.Next();
    }
    if (mode == 1 || mode == 3) {
        gLocalPlayer = 0;
        gSubPlayer = 0;
    }
}

static u8 sMotionBuffers[0x41][0x910];
static u8 sReflectBuffers[0x41][0x168];
static u8 sStateBuffers[0x41][0x20];

// Gives a creature its motion state buffers.
extern "C" void fn_3_29058(CCreature* c) {
    int i = gObjectTable.IndexOf(c);
    c->mMotions.mOwner = c;
    c->mMotions.mCurrent = 0;
    u8* buf = sMotionBuffers[i];
    *(u8**)&c->mMotions.unk8[0] = buf;
    *(u8**)&c->mMotions.unk8[4] = buf + 0x488;
}

extern "C" void fn_3_290B8(CCreature* c) {
    if (c->mMotions.mCurrent) {
        c->mMotions.mCurrent->Exit(c->mMotions.mOwner);
    }
    c->mMotions.mCurrent = 0;
}

// Gives a creature its reflect set.
extern "C" void fn_3_29108(CCreature* c) {
    int i = gObjectTable.IndexOf(c);
    c->m3AC = new (sReflectBuffers[i], 0x168) ReflectSet(c);
}

extern "C" void fn_3_29200(CCreature* c) {
    if (c->m3AC) {
        ((ReflectSet*)c->m3AC)->~ReflectSet();
    }
}

// Gives a player its action state buffers.
extern "C" void fn_3_29248(CControllablePlayer* p) {
    int i = gObjectTable.IndexOf(p);
    p->mStates.mOwner = p;
    p->mStates.mState = 0;
    u8* buf = sStateBuffers[i];
    p->mStates.mBufA = buf;
    *(u8**)p->mStates.mBufB0 = buf + 0x10;
}

extern "C" void fn_3_292A8(CControllablePlayer* p) {
    if (p->mStates.mState) {
        p->mStates.mState->Exit(p->mStates.mOwner);
    }
    p->mStates.mState = 0;
}
