// NONMATCHING: fn_4_3C92C (scheduling of the loop set-up).
// The server game mode's leave-and-save machine (SModeGame::mClock): it
// collects the account players who may leave, waits until they are gone,
// lets the god system finish its save, then reports their accounts to the
// master server (request 2015). The functions keep their address names, as
// SModeGame calls them. Placeholder names.
#include "types.h"
#include "game/SCreature.h"
#include "game/SSocketMS.h"
#include "game/GodState.h"
#include "game/common.h"

extern "C" {
void* fn_4_1485C(int account); // the player with an account id
void fn_4_60FC0(SAccountPlayer* player); // sends the player off
extern int lbl_804D7984;        // nonzero: a save is running (main.dol)
}
extern u8 gNetObjects[];
extern int lbl_4_bss_53FAC;       // nonzero: the god system is busy
extern SSocketMS lbl_4_bss_54548; // the master-server socket (SNetStartupTask.cpp)

struct PoolView {
    u8 unk0[4];
    u8* mCells;
    u8 unk8[4];
    int mCellSize;
};

struct PoolIter {
    PoolIter(void* array, int start, int count, int kind);
    void Next();
    void* Get() { return mArray->mCells + mIndex * mArray->mCellSize; }

    PoolView* mArray;
    int unk4;
    int unk8;
    int mEnd;
    int mIndex;
};

// Up to 35 account IDs.
struct AccountIds {
    void Push(int id) {
        mItems[mCount++] = id;
        if (mCount > 0x23) {
            while (true) {
            }
        }
    }
    int Get(int i) {
        if (i >= mCount) {
            while (true) {
            }
        }
        return mItems[i];
    }

    /* 0x0 */ int mCount;
    /* 0x4 */ int mItems[0x23];
};

// A walk over the list.
struct AccountIdIter {
    AccountIdIter(AccountIds* ids) : mIds(ids), mIndex(0) {}
    bool IsValid() { return mIndex < mIds->mCount; }
    int Get() { return mIds->Get(mIndex); }
    void Next() { mIndex++; }

    AccountIds* mIds;
    int mIndex;
};

struct GameLeaver {
    /* 0x0 */ int mState;
    /* 0x4 */ AccountIds mIds;
};

extern "C" {

void GameLeaverSendOff(GameLeaver* l);
void GameLeaverWaitGone(GameLeaver* l);
void GameLeaverWaitSave(GameLeaver* l);
void fn_4_3C92C(GameLeaver* l);

void GameLeaverReset(GameLeaver* l) {
    l->mIds.mCount = 0;
    l->mState = 0;
}

void fn_4_3C710(GameLeaver* l) {
    switch (l->mState) {
    case 0:
        GameLeaverSendOff(l);
        break;
    case 1:
        GameLeaverWaitGone(l);
        break;
    case 2:
        GameLeaverWaitSave(l);
        break;
    case 3:
        fn_4_3C92C(l);
        break;
    }
}

// Sends off every account player who may leave.
void GameLeaverSendOff(GameLeaver* l) {
    for (PoolIter it = PoolIter(gNetObjects, 0, 0x23, 0x8011); it.mIndex < it.mEnd; it.Next()) {
        SAccountPlayer* p = (SAccountPlayer*)it.Get();
        if (p->CanLeave()) {
            l->mIds.Push(p->m5B8);
            fn_4_60FC0(p);
            l->mState = 1;
        }
    }
}

// Waits until they are all gone, then for the god system.
void GameLeaverWaitGone(GameLeaver* l) {
    for (AccountIdIter it(&l->mIds); it.IsValid(); it.Next()) {
        if (fn_4_1485C(it.Get())) {
            return;
        }
    }
    if (lbl_4_bss_53FAC == 0) {
        gActingList.mHandler.ClearAutoSave();
        l->mState = 2;
    } else {
        l->mIds.mCount = 0;
        l->mState = 0;
    }
}

// Waits for the save to start.
void GameLeaverWaitSave(GameLeaver* l) {
    if (lbl_804D7984) {
        l->mState = 3;
    }
}

// Once the save is done, reports the accounts.
#pragma push
#pragma opt_propagation off
void fn_4_3C92C(GameLeaver* l) {
    if (lbl_804D7984 == 0) {
        SSocketMS* socket = &lbl_4_bss_54548;
        AccountIds* list = &l->mIds;
        s32 ids[0x24];
        int i = 0;
        int n = i;
        for (; i < list->mCount; i++) {
            ids[n++] = list->Get(i);
        }
        socket->Request2015(n, ids);
        l->mIds.mCount = 0;
        l->mState = 0;
    }
}
#pragma pop

}
