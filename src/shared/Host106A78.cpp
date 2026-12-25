// The zone's script task (alone Host106A78, server Host106A78): SZone+0x4E0
// (alone) / +0x520 (server). A creature or event script runs a method on
// the zone's script object while the players' creatures are frozen; the
// task starts once every player in the zone is ready and ends with a
// message to the clients. Callees without a shared name are reached
// through game/ScriptBuiltinCallees.h by their alone address. Names are
// placeholders; SZone.cpp and ScriptThread11A5D0.cpp call them by these
// names.
#include "types.h"
#include "game/ScriptBuiltinCallees.h"
#include "game/HostMsg.h"
#include "game/MaxPlayers.h"

#define HANG() while (true) {}

// The zone's script class list and its ID.
#ifdef MODULE_SERVER
#define ZONE_CLASSES 0x580
#define ZONE_ID 0x104
#else
#define ZONE_CLASSES 0x540
#define ZONE_ID 0xC0
#endif

struct ScriptValue {
    ScriptValue() { mRaw = -1; }

    int mRaw;
};

class SZone;
class Camera;
struct ScriptObj;
struct PoolView {
    u8 mFlags[4];
    u8* mCells;
    u8 mUsed[4];
    int mCellSize;
};
extern PoolView gNetObjects;

// A walk over the creatures in an area (ObjectIters00B71C.cpp).
struct ObjectRange {
    ObjectRange(Camera* area);
    void Next();

    void** mBegin;
    void** mEnd;
    void** mCur;
};
struct CreatureIter {
    CreatureIter(void* table, int from, int count);
    void Next();

    void** mBegin;
    void** mEnd;
    void** mCur;
};
// All net objects (CellIters00C77C.cpp).
struct CellIter {
    CellIter(void* array, int start, int count);
    void Next();
    u8* Get() { return mArray->mCells + mIndex * mArray->mCellSize; }

    PoolView* mArray;
    int mStart;
    int mEnd;
    int mIndex;
};

#ifdef MODULE_SERVER
class GodStateHandler {
public:
    void Remove(u16 id);
};
extern GodStateHandler gActingList;
#endif

// The zone's creatures (SCreature, vtable at +0x54).
struct TaskCreature {
    u8 unk0[0x54];
    virtual void v8();
    virtual void vC();
    virtual void v10();
    virtual void v14();
    virtual void v18();
    virtual void v1C();
    virtual void v20();
    virtual void v24();
    virtual void v28();
    virtual void v2C();
    virtual void v30();
    virtual void v34();
    virtual void v38();
    virtual void v3C();
    virtual void v40();
    virtual void v44();
    virtual void v48();
    virtual void v4C();
    virtual void v50();
    virtual void v54();
    virtual void v58();
    virtual void v5C();
    virtual void v60();
    virtual void v64();
    virtual void v68();
    virtual void v6C();
    virtual void v70();
    virtual void v74();
    virtual void v78();
    virtual void v7C();
    virtual void v80();
    virtual void v84();
    virtual void v88();
    virtual void v8C();
    virtual void v90();
    virtual void v94();
    virtual void v98();
    virtual void v9C();
    virtual void vA0();
    virtual void vA4();
    virtual void vA8();
    virtual void vAC();
    virtual void vB0();
    virtual void vB4();
    virtual void vB8();
    virtual void vBC();
    virtual void vC0();
    virtual void vC4();
    virtual void vC8();
    virtual void vCC();
    virtual void vD0();
    virtual void vD4();
    virtual void vD8();
    virtual void vDC();
    virtual void vE0();
    virtual void vE4();
    virtual void vE8();
    virtual void vEC();
    virtual void vF0();
    virtual void vF4();
    virtual void vF8();
    virtual void vFC();
    virtual void v100();
    virtual void v104();
    virtual void v108();
    virtual void v10C();
    virtual void v110();
    virtual void v114();
    virtual void v118();
    virtual void v11C();
    virtual void v120();
    virtual void v124();
    virtual void v128();
    virtual void v12C();
    virtual void v130();
    virtual void v134();
    virtual void v138();
    virtual void v13C();
    virtual void v140();
    virtual void Freeze(u8* script, int time); // slot 0x144
    virtual void Thaw(); // slot 0x148
};

struct ZoneTask {
    ZoneTask(SZone* zone);

    /* 0x00 */ SZone* mZone;
    /* 0x04 */ int mMode;
    /* 0x08 */ int mState;
    /* 0x0C */ u8* mScript;
    /* 0x10 */ s8 mDone;
    /* 0x14 */ void* mMethod;
    /* 0x18 */ int mArgc;
    /* 0x1C */ ScriptValue mArgs[4];
};

void Host106AE8(void* task);
void Host106F34(ZoneTask* task);

ZoneTask::ZoneTask(SZone* zone) {
    mZone = zone;
    Host106AE8(this);
}

// Clears the task.
void Host106AE8(void* p) {
    ZoneTask* task = (ZoneTask*)p;
    task->mMode = 0;
    task->mState = 0;
    task->mScript = 0;
    task->mMethod = 0;
    task->mDone = 0;
}

// A creature's action state (SCreature+0x244).
struct TaskState {
    virtual void v08();
    virtual void v0C();
    virtual void v10();
    virtual int GetId(); // slot 0x14
};

#define IS_AWAY(c) ((*(u16*)((u8*)(c) + 4) & 0x10) && *(s8*)((u8*)SBC_BD92C((int)(c)) + 0x4FC))

// Starts a script task: freezes the zone's creatures.
void Host106B04(ZoneTask* task, int mode, u8* script) {
    if (task->mMode != 0) {
        return;
    }
    task->mMode = mode;
    task->mScript = script;
    task->mMethod = 0;
    *(int*)(task->mScript + 0x244) = 2;
    task->mState = 1;
    ObjectRange it = ObjectRange((Camera*)task->mZone);
    for (; it.mCur < it.mEnd; it.Next()) {
        void* c = *it.mCur;
        if (IS_AWAY(c)) {
            continue;
        }
        TaskState* state = *(TaskState**)((u8*)c + 0x244);
        int id = state ? state->GetId() : 0;
        if (id == 2) {
            SBC_B1CC8(c);
        }
    }
    it = ObjectRange((Camera*)task->mZone);
    for (; it.mCur < it.mEnd; it.Next()) {
        void* c = *it.mCur;
        if (IS_AWAY(c)) {
            continue;
        }
        ((TaskCreature*)c)->Freeze(task->mScript, 100000);
#ifdef MODULE_SERVER
        gActingList.Remove(*(u16*)c);
#endif
    }
    Host106F34(task);
}

// Ends the task: thaws the creatures and tells the clients.
void Host106C88(ZoneTask* task, int unused, int result) {
    if (task->mMode == 0) {
        return;
    }
    for (ObjectRange it = ObjectRange((Camera*)task->mZone); it.mCur < it.mEnd; it.Next()) {
        ((TaskCreature*)*it.mCur)->Thaw();
    }
    if (!task->mDone) {
        SBC_105614((int)task->mZone, 0, 0);
    }
    SBC_A341C((int)task->mZone);
    s8 done = task->mDone;
    if (BeginHostMsg(0x285)) {
        HostWriteS8(done);
        HostWriteS8(result);
        EndHostMsg();
    }
    Host106AE8(task);
}

void Host106D88(void* p) {
    ZoneTask* task = (ZoneTask*)p;
    if (task->mScript) {
        SBC_11CE28(task->mScript);
    }
}

// Sets the method to call (args[0] its name) and its arguments.
void Host106DB4(void* p, int argc, ScriptValue* args) {
    ZoneTask* task = (ZoneTask*)p;
    if (argc < 1) {
        task->mMethod = 0;
        return;
    }
    if (argc >= 5) HANG();
    task->mMethod = (void*)SBC_1206C4(args, (u8*)task->mZone + ZONE_CLASSES);
    task->mArgc = argc - 1;
    for (int i = 0; i < task->mArgc; i++) {
        task->mArgs[i] = args[i + 1];
    }
}

// Calls the method once the task has started.
void ClockCall106E58(void* p) {
    ZoneTask* task = (ZoneTask*)p;
    if (task->mMethod == 0) {
        return;
    }
    if (!task->mDone) HANG();
    for (CreatureIter it = CreatureIter(task->mZone, 0, MAX_PLAYERS); it.mCur < it.mEnd; it.Next()) {
        SBC_B1CC8(*it.mCur);
    }
    int result;
    SBC_10300C(&result, task->mZone, (u32)task->mMethod, task->mArgc, task->mArgs);
}

void Host106F04(ZoneTask* task) {
    switch (task->mState) {
    case 1:
        Host106F34(task);
        break;
    }
}

// Starts the task once no player here is still busy.
void Host106F34(ZoneTask* task) {
    for (CellIter it = CellIter(&gNetObjects, 0, MAX_PLAYERS); it.mIndex < it.mEnd; it.Next()) {
        u8* c = it.Get();
        int zone = SBC_1090C0(c);
        if (zone == *(int*)((u8*)task->mZone + ZONE_ID)) {
            if (task->mMode == 1) {
                if (c[0x48] != 0) {
                    return;
                }
            } else if (c[0x48] & 2) {
                return;
            }
        }
    }
    task->mState = 2;
    SBC_A341C((int)task->mZone);
    if (BeginHostMsg(0x284)) {
        EndHostMsg();
    }
    SBC_11AD3C(task->mScript);
}
