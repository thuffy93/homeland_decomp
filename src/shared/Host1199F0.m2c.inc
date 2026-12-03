// m2c drafts for this unit (tools/codegen/m2cdrive.py); only functions
// that match are kept. Placeholder names (alone address).
#ifndef M2C_FIELD
#define M2C_FIELD(expr, type_ptr, offset) (*(type_ptr)((s8*)(expr) + (offset)))
#endif
#ifndef M2C_BITWISE
#define M2C_BITWISE(type, expr) ((type)(expr))
#endif
#ifndef M2C_UNK
#define M2C_UNK int
#endif
#ifndef NULL
#define NULL 0
#endif

#include "game/MaxPlayers.h"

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

// The number of undead players.
int WorldCall6() {
    int n = 0;
    PoolIter it = PoolIter(&gNetObjects, 0, MAX_PLAYERS, 0x8011);
    for (; it.mIndex < it.mEnd; it.Next()) {
        if ((u8)IsUndead__9CCreatureFv((int)(it.mArray->mCells + it.mIndex * it.mArray->mCellSize))) {
            n++;
        }
    }
    return n;
}

#ifdef MODULE_SERVER
#define fn_2_119AA4 fn_4_ADCFC
#endif
// Reads the random names.
extern "C" void fn_2_119AA4(void* s) {
    fn_8001878C(s, sRandomNames, 0xC);
}

void Host119AD0(void* arg0) {
    SBC_80018B8C((void*)(arg0), (void*)sRandomNames, (u32)(0xCU));
}

void WorldUse1(void* p) {
}

void Host119B00() {
    SBC_119814((void*)sRandomNames, (int)(1));
}

const char* WorldNames() {
    return (const char*)sRandomNames;
}
