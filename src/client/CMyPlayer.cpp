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
