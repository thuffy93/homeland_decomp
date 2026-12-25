// A technique (feat or spell) on the host. Placeholder names.
#include "game/STechnique.h"
#include "game/TargetFilter.h"

#ifdef MODULE_SERVER
#define PLAYER_MAX 0x23
#else
#define PLAYER_MAX 0x12
#endif

void SendTechniqueAs(SCreature* owner, int id, TechniqueMsg* msg); // STechnique.cpp (placeholder)
int TechniqueFilterKind(int id); // alone 0x1CEB8: the TargetFilter kind (placeholder)
void StartList4(SZone* zone, int obj, int kind, int d); // ZoneManager1088DC.cpp
void AddToListHere(SCreature* c, u16 v, f32 f);
void CommitList();

// Walks the non-empty entries of a TargetFilter list.
struct FilterListIter {
    FilterListIter(CCreature** list) : mList(list), mCur(list) {
        if (!*mCur) {
            Next();
        }
    }
    bool More() { return mCur < mList + TargetFilter::kMax; }
    void Next() {
        do {
            if (*++mCur) {
                break;
            }
        } while (mCur < mList + TargetFilter::kMax);
    }

    CCreature** mList;
    CCreature** mCur;
};

// The members of a party (SAccountPlayer.cpp; placeholder names).
struct PlayerParty {
    PlayerParty() {
        int i = PLAYER_MAX;
        while (i--) {
            mMembers[i] = 0;
        }
    }
    SCreature* mMembers[PLAYER_MAX];
};

struct PartyIter {
    PartyIter(PlayerParty* party) {
        mParty = party;
        mCur = party->mMembers;
        if (!*mCur) {
            Next();
        }
    }
    bool Valid() { return mCur < mParty->mMembers + PLAYER_MAX; }
    void Next() {
        while (!*++mCur && Valid()) {
        }
    }
    SCreature** mCur;
    PlayerParty* mParty;
};

// The creatures already sent out (at most 30).
struct CreatureSet {
    int IndexOf(SCreature* c) {
        for (int i = 0; i < mCount; i++) {
            if (mList[i] == c) {
                return i;
            }
        }
        return -1;
    }
    void Add(SCreature* c) {
        if (IndexOf(c) < 0 && mCount < 30) {
            mList[mCount++] = c;
        }
    }
    SCreature* mList[30];
    int mCount;
};

static inline int StateIdOf(SCreature* c) {
    return c->mActionStates.Cur() ? c->mActionStates.Cur()->GetId() : 0;
}

// Sends the players around the owner (and their parties) out of the zone.
class STechniqueFeatGetoutOther : public STechnique {
public:
    STechniqueFeatGetoutOther(TechniqueParam& param);
    virtual void Execute(SCreature* owner, s16* time);
    virtual void V18(SCreature* owner);

    /* 0x10 */ s8 mStarted;
};

STechniqueFeatGetoutOther::STechniqueFeatGetoutOther(TechniqueParam& param) : STechnique(param) {
    mStarted = 0;
}

void STechniqueFeatGetoutOther::Execute(SCreature* owner, s16* time) {
    TechniqueMsg msg;
    int id = mId;
    switch (id) {
    case 0x8A:
        *time = VariantB(0x71, owner->mModelId);
        break;
    }
    SendTechniqueAs(owner, id, &msg);
    mStarted = 1;
}

void STechniqueFeatGetoutOther::V18(SCreature* owner) {
    if (mStarted) {
        CCreature* list[TargetFilter::kMax];
        TargetFilter::Clear(list);
        TargetFilter* filter = TargetFilter::Create(TechniqueFilterKind(mKind), (CCreature*)owner, 3);
        if (!filter) {
            HANG();
        }
        filter->Collect(list, 0);
        delete filter;
        ZonePoint pt;
        owner->mZone->GetJumpOutPoint(&pt);
        StartList4(owner->mZone, pt.mMap, 0, 8);
        CreatureSet sent;
        sent.mCount = 0;
        u8 count = 0;
        for (FilterListIter it(list); it.More(); it.Next(), count++) {
            if (count >= 30) {
                break;
            }
            SCreature* c = (SCreature*)*it.mCur;
            SAccountPlayer* player = c->mType == 0x8011 ? (SAccountPlayer*)c : 0;
            if (sent.IndexOf(player) < 0 && player && !player->mAbsentFlags && StateIdOf(player) != 2) {
                PlayerParty party;
                player->CollectParty(&party);
                for (PartyIter i(&party); i.Valid(); i.Next()) {
                    AddToListHere(*i.mCur, pt.mEntry, 0.5f);
                    sent.Add(*i.mCur);
                }
            }
        }
        CommitList();
    }
}
