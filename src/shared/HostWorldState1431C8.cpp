// World-state accessors and two script builtins of the host (alone
// unk_1431C8, server unk_0D7EF8). The callees are not decompiled yet; all
// names are placeholders.
// NONMATCHING: SelectNthLargest (99.9%): code and frame match; the first
// slot write's value temporaries and the second loop's count temporary
// sit in swapped stack slots. The slot write goes through an inline (as in
// CreatureArray14A140.cpp), which fixed the rest.
#include "types.h"

#define HANG() while (true) {}

extern "C" {
void fn_8001B72C(char* dst, const char* src, int size); // bounded copy (main.dol)
void qsort(void* base, unsigned long count, unsigned long size, int (*compare)(const void*, const void*));
}

// A cell pool walk (alone unk_00C880).
struct CellArrayView {
    u8 unk0[4];
    u8* mCells;
    u8 unk8[4];
    s32 mCellSize;
};
struct PoolIter {
    PoolIter(void* array, int start, int count, int kind); // CellIters00C77C.cpp

    CellArrayView* mArray;
    int unk4;
    int unk8;
    int mEnd;
    int mIndex;

    void Next();
};

#ifdef MODULE_SERVER
#define PLAYER_MAX 35
#else
#define PLAYER_MAX 18
#endif

// A script value: an integer tagged as (n << 2) | 1.
struct ScriptValue {
    ScriptValue() {}

    int mRaw;

    static ScriptValue Make(int raw);
    int ToInt() const;
};
struct ScriptObject;
ScriptObject* GetScriptObject(void* id);
void GetScriptInts(ScriptObject* obj, int* out);
ScriptValue GetScriptSlot(ScriptObject* obj, int index);
ScriptValue GetScriptElement(ScriptObject* obj, int index);
void SetScriptSlot(ScriptObject* obj, int index, ScriptValue value);
void SetScriptElement(ScriptObject* obj, int index, ScriptValue value);

void WorldSetFlag(u8 on);
void WorldCall1();
void WorldCall2();
void WorldCall3();
u8 WorldQuery1();
void WorldCall4();
void* WorldGet1();
void WorldUse1(void* p);
void WorldCall5();
void WorldCall6();
const char* WorldNames();
u8 WorldQuery2();
u8 PlayerIsActive(void* player, int arg);
void PlayerRefresh(void* player);

extern s8 gWorldFlagA;
extern int gWorldId;
extern s8 gWorldFlagB;
extern s8 gWorldFlagC;
extern u8 gNetObjects[];

static char sNameChar[0x24];

void SetWorldFlag(int on) {
    WorldSetFlag(on != 0);
}

u8 WorldFlagA() {
    return gWorldFlagA != 0;
}

int HasWorld() {
    return gWorldId != -1 ? 1 : 0;
}

int IsWorld(int id) {
    return gWorldId == id ? 1 : 0;
}

void WorldWrap1() {
    WorldCall1();
}

static inline const int& WorldId() {
    return gWorldId;
}

int GetWorldId() {
    return WorldId();
}

void WorldWrap2() {
    WorldCall2();
}

void WorldWrap3() {
    WorldCall3();
}

int WorldQueryWrap1() {
    return WorldQuery1() != 0 ? 1 : 0;
}

void WorldWrap4() {
    WorldCall4();
}

void WorldWrap5() {
    WorldUse1(WorldGet1());
}

void WorldWrap6() {
    WorldCall5();
}

int WorldFlagB() {
    return gWorldFlagB != 0 ? 1 : 0;
}

void RefreshActivePlayers() {
    PoolIter it = PoolIter(gNetObjects, 0, PLAYER_MAX, 0x8011);
    for (; it.mIndex < it.mEnd; it.Next()) {
        void* player = it.mArray->mCells + it.mIndex * it.mArray->mCellSize;
        if (PlayerIsActive(player, 0)) {
            PlayerRefresh(player);
        }
    }
}

void WorldWrap7() {
    WorldCall6();
}

const char* WorldNamesWrap() {
    return WorldNames();
}

const char* WorldNameChar(int i) {
    if (i >= 4) {
        HANG();
    }
    fn_8001B72C(sNameChar, WorldNames() + i * 2, 3);
    return sNameChar;
}

void SetWorldFlagC(int on) {
    gWorldFlagC = on != 0;
}

int WorldFlagC() {
    return gWorldFlagC != 0 ? 1 : 0;
}

int WorldQueryWrap2() {
    return WorldQuery2() != 0 ? 1 : 0;
}

// qsort order: descending.
static int CompareDescending(const void* a, const void* b) {
    int x = *(const int*)a;
    int y = *(const int*)b;
    if (x < y) {
        return 1;
    }
    return -(x != y);
}

static inline void SetSlotRaw(ScriptObject* obj, int index, int raw) {
    SetScriptSlot(obj, index, ScriptValue::Make(raw));
}

static inline int ScriptCount(ScriptObject* obj) {
    return GetScriptSlot(obj, 0).ToInt();
}

static inline int ScriptElementInt(ScriptObject* obj, int i) {
    return GetScriptElement(obj, i).ToInt();
}

static inline ScriptValue ScriptInt(int n) {
    return ScriptValue::Make((n << 2) | 1);
}

// Script builtin: in dst, list the indices of src's elements that hold
// src's n-th largest distinct value (each as a script integer), after a
// count of 0.
void SelectNthLargest(void* dstId, void* srcId, int n) {
    ScriptObject* dst = GetScriptObject(dstId);
    ScriptObject* src = GetScriptObject(srcId);
    int values[40];
    GetScriptInts(src, values);
    qsort(values, ScriptCount(src), 4, CompareDescending);
    u8 found = 0;
    int value;
    if (ScriptCount(src) > 0) {
        value = values[0];
        int distinct = 1;
        for (int i = 0; i < ScriptCount(src); i++) {
            if (value != values[i]) {
                value = values[i];
                distinct++;
            }
            if (distinct == n) {
                found = 1;
                break;
            }
        }
    }
    SetSlotRaw(dst, 0, 1);
    if (found) {
        int count = 0;
        for (int i = 0; i < ScriptCount(src); i++) {
            if (value == GetScriptElement(src, i).ToInt()) {
                SetScriptElement(dst, count++, ScriptInt(i));
            }
        }
    }
}
