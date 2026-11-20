// Teams (alone unk_116BA8, server unk_0AADA8): up to 13 teams in a pool
// with an intrusive list, the team members (player ids) in one list, and
// the five-team assignment of the players. Callees without stable names go
// through game/ScriptBuiltinCallees.h. Names are placeholders.
// NONMATCHING: TeamCall117194, TeamCall1173DC, TeamCall1174EC, ResetTeams, CountTeamPlayers,
// TeamScores and PickSmallestTeam (90-99%: register choice and ordering);
// the larger functions (the assignment, the Jintori zone scoring, the
// stream read/write) are not written yet.
#include "types.h"
#include "game/HostRodata.h"
#define SBD_DECLARE
#include "game/ScriptBuiltinCallees.h"

#define HANG() while (true) {}

#ifdef MODULE_SERVER
#define PLAYER_MAX 0x23
#else
#define PLAYER_MAX 0x12
#endif

// A team's settings (a pool node's bytes 5-8).
struct TeamInfo {
    s8 mLeader;   // -2: absent, -1: invalid
    s8 mLevel;
    s8 mFirst;    // its first member in sTeamMembers
    s8 mCount;
};

// A pool node (12 bytes; constructor and destructor in unk_118864.cpp).
struct TeamNode {
    TeamNode* mNext;
    s8 mUsed;
    TeamInfo mInfo;
    u8 unk9[3];
};

struct TeamPool;

// A list position: the pool and a node (0: the end).
struct TeamIter {
    TeamIter(TeamPool* pool, TeamNode* node) {
        mPool = pool;
        mNode = node;
    }

    TeamPool* mPool;
    TeamNode* mNode;
};

struct TeamPool {
    u32 Count() {
        u32 n = 0;
        for (TeamNode* t = mHead; t != 0;) {
            if (t != 0) {
                t = t->mNext;
            }
            n++;
        }
        return n;
    }
    TeamNode* Alloc() {
        TeamNode* n = mNodes;
        for (int i = 0; i < 13; i++, n++) {
            if (n->mUsed == 0) {
                return n;
            }
        }
        return 0;
    }
    TeamIter End() { return TeamIter(this, 0); }
    // Links a new node in before pos; returns it (0: the pool is full).
    TeamNode* Insert(TeamIter pos, s8 level, s8 first, s8 count) {
        TeamNode** link = &mHead;
        while (true) {
            if (*link == pos.mNode) {
                TeamNode* n = Alloc();
                if (n != 0) {
                    n->mUsed = 1;
                    n->mInfo.mLeader = -2;
                    n->mInfo.mLevel = level;
                    n->mInfo.mFirst = first;
                    n->mInfo.mCount = count;
                    n->mNext = *link;
                    *link = n;
                }
                return n;
            }
            if (*link == 0) {
                return 0;
            }
            link = &(*link)->mNext;
        }
    }

    TeamNode* mHead;
    TeamNode mNodes[13];
};

struct TeamMembers {
    int IndexOf(s16 id) {
        for (int i = 0; i < mCount; i++) {
            if (mIds[i] == id) {
                return i;
            }
        }
        return -1;
    }

    int mCount;
    s16 mIds[58];
};

// A list position handed to the script builtins (TeamScript144AD0.cpp).
struct MemberList {
    MemberList() {}

    TeamPool* mPool;
    TeamNode* mHead;
};

// The message stream: direct calls in alone, virtual in the server.
#ifdef MODULE_SERVER
struct HostStream {
    virtual void V8();
    virtual void VC();
    virtual void WriteS16(s16 v);
    virtual void V14();
    virtual void V18();
    virtual void V1C();
    virtual void WriteS8(s8 v);
};
#define SEND_S16(x) ((HostStream*)SBD_4ACB8)->WriteS16(x)
#define SEND_S8(x) ((HostStream*)SBD_4ACB8)->WriteS8(x)
#else
#define SEND_S16(x) SBC_80018A94(SBD_4ACB8, x)
#define SEND_S8(x) SBC_80018A64((void*)SBD_4ACB8, x)
#endif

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

// The players' fields used here.
struct TeamPlayer {
    u16 mId;
    u8 unk2[0x4C - 2];
    s8 mTeam;
    u8 unk4D[0x110 - 0x4D];
    void* mZone;
};

struct Random;
extern Random lbl_801ACAA4; // the game's random generator (main.dol)

extern TeamPool sTeams;
extern TeamMembers sTeamMembers;
struct TeamBasePos {
    s16 mZone;
    u16 mPoint;
};
// The default teams: each one's level and members.
static const s8 sDefaultLevels[13] = {3, 2, 3, 3, 4, 4, 4, 5, 5, 6, 5, 7, 5};
static const s16 sDefaultTeam0[2] = {22, 23};
static const s16 sDefaultTeam1[1] = {16};
static const s16 sDefaultTeam2[2] = {26, 28};
static const s16 sDefaultTeam3[4] = {55, 56, 57, 52};
static const s16 sDefaultTeam4[5] = {73, 69, 70, 71, 72};
static const s16 sDefaultTeam5[1] = {93};
static const s16 sDefaultTeam6[1] = {108};
static const s16 sDefaultTeam7[2] = {132, 131};
static const s16 sDefaultTeam8[6] = {126, 121, 122, 123, 124, 125};
static const s16 sDefaultTeam9[4] = {145, 142, 143, 144};
static const s16 sDefaultTeam10[2] = {156, 155};
static const s16 sDefaultTeam11[3] = {161, 159, 160};
static const s16 sDefaultTeam12[3] = {195, 193, 194};

// Each team's zone and base point.
static const u16 sTeamZones[13] = {9, 4, 5, 8, 17, 2, 10, 3, 2, 2, 3, 29, 14};
static const TeamBasePos sTeamBases[13] = {
    {23, 4}, {7, 28}, {28, 13}, {51, 12}, {69, 5}, {81, 48}, {107, 30},
    {131, 6}, {121, 14}, {142, 8}, {155, 16}, {159, 18}, {193, 2},
};
int TeamCall1175A0(s8 leader);

extern "C" void* memset(void* dst, int c, unsigned long n);

TeamInfo* GetTeam(s8 team);
int TeamCall117150();
u8 TeamCall11739C(s8 team);
int TeamCall11745C(s8 team);
int TeamCall1174EC(s16 id);

int MemberIdOf(void* player) {
    int i = *(int*)((u8*)player + 4);
    if (i >= sTeamMembers.mCount) {
        HANG();
    }
    return sTeamMembers.mIds[i];
}

void ClearTeams() {
    sTeams.mHead = 0;
    memset(sTeams.mNodes, 0, sizeof(sTeams.mNodes));
    sTeamMembers.mCount = 0;
}

void Host116C18() {}

int TeamCall117150() {
    int n = 0;
    for (TeamNode* t = sTeams.mHead; t != 0;) {
        if (t != 0) {
            t = t->mNext;
        }
        n++;
    }
    return n;
}

MemberList TeamCall117180() {
    MemberList list;
    list.mPool = &sTeams;
    list.mHead = sTeams.mHead;
    return list;
}

static inline s16 MemberAt(int i) {
    if (i >= sTeamMembers.mCount) {
        HANG();
    }
    return sTeamMembers.mIds[i];
}

int TeamCall117304(s8 team) {
    return MemberAt(GetTeam(team)->mFirst);
}

int TeamCall117350(s8 team, s8 level) {
    if (level < 1) {
        HANG();
    }
    TeamInfo* t = GetTeam(team);
    if (t == 0) {
        HANG();
    }
    t->mLevel = level;
}

u8 TeamCall11739C(s8 team) {
    if (team == -1) {
        HANG();
    }
    TeamInfo* t = GetTeam(team);
    if (t == 0) {
        HANG();
    }
    return t->mLevel;
}

int TeamCall1173DC(s16 id) {
    int team = TeamCall1174EC(id);
    if ((s8)team != -1) {
        return TeamCall11745C(team);
    }
    return -1;
}

int TeamCall117414(s8 team, int leader) {
    if (leader == -1) {
        HANG();
    }
    TeamInfo* t = GetTeam(team);
    if (t == 0) {
        HANG();
    }
    t->mLeader = leader;
}

int TeamCall11745C(s8 team) {
    TeamInfo* t = GetTeam(team);
    if (t != 0) {
        return t->mLeader;
    }
    return -1;
}

TeamInfo* GetTeam(s8 team) {
    TeamPool* pool = &sTeams;
    TeamNode* t = pool->mHead;
    u32 n = team;
    while (n != 0 && t != 0) {
        n--;
        if (t != 0) {
            t = t->mNext;
        }
    }
    if (pool != 0) {
        if (t == 0) {
            HANG();
        }
        return &t->mInfo;
    }
    return 0;
}

int TeamCall1174EC(s16 id) {
    int index = sTeamMembers.IndexOf(id);
    if (index != -1) {
        TeamPool* pool = &sTeams;
        int team = 0;
        for (TeamNode* t = pool->mHead; t != 0; team++) {
            if (t == 0) {
                HANG();
            }
            if (t->mInfo.mFirst <= index && index < t->mInfo.mFirst + t->mInfo.mCount) {
                return team;
            }
            if (t != 0) {
                t = t->mNext;
            }
        }
    }
    return -1;
}

int TeamCall1175A0() {
    s8 sum = 0;
    for (s8 t = 0; t < TeamCall117150(); t++) {
        if (TeamCall11745C(t) == -2) {
            sum += TeamCall11739C(t);
        }
    }
    return sum;
}

// Tells the clients a player's team.
static inline void SendTeam(TeamPlayer* p) {
    SBC_A341C((int)p->mZone);
    u16 id = p->mId;
    s8 team = p->mTeam;
    if ((u8)SBC_A35EC(0x1F4)) {
        SEND_S16((s16)id);
        SEND_S8(team);
        SBC_A3668();
    }
}

static inline int Min(int a, int b) {
    return a < b ? a : b;
}

void ResetTeams() {
    if (SBC_109F80()) {
        ClearTeams();
        PoolIter it = PoolIter(&gNetObjects, 0, PLAYER_MAX, 0x8011);
        for (; it.mIndex < it.mEnd; it.Next()) {
            TeamPlayer* p = (TeamPlayer*)it.Get();
            p->mTeam = -1;
            SendTeam(p);
        }
    }
}

int CountTeamPlayers(int team) {
    int n = 0;
    PoolIter it = PoolIter(&gNetObjects, 0, PLAYER_MAX, 0x8011);
    for (; it.mIndex < it.mEnd; it.Next()) {
        TeamPlayer* p = (TeamPlayer*)it.Get();
        if (team == p->mTeam) {
            n++;
        }
    }
    return n;
}

// Up to 5 team numbers.
struct TeamChoice {
    void Add(s8 team) {
        mItems[mCount++] = team;
        if (mCount > 5) {
            HANG();
        }
    }

    int mCount;
    s8 mItems[5];
};

int PickSmallestTeam() {
    int counts[5];
    int least = 0x7FFFFFFF;
    for (int i = 0; i < 5; i++) {
        counts[i] = CountTeamPlayers(i);
        least = Min(least, counts[i]);
    }
    TeamChoice choice;
    choice.mCount = 0;
    for (s8 t = 0; t < 5; t++) {
        if (least == counts[t]) {
            choice.Add(t);
        }
    }
    int r = SBC_8001A938((int*)&lbl_801ACAA4, 0, choice.mCount - 1);
    if (r >= choice.mCount) {
        HANG();
    }
    return choice.mItems[r];
}

void TeamScores(s8* out) {
    for (s8 i = 0; i < 5; i++) {
        out[i] = TeamCall1175A0(i);
    }
}

s8 TeamRank(s8 team) {
    s8 scores[5];
    TeamScores(scores);
    s8 rank = 1;
    s8 mine = scores[team];
    for (s8 i = 0; i < 5; i++) {
        if (scores[i] > mine) {
            rank++;
        }
    }
    return rank;
}

s8 TeamCall1178DC(s8* out, s8 rank) {
    s8 n = 0;
    for (s8 i = 0; i < 5; i++) {
        if (rank == TeamRank(i)) {
            out[n++] = i;
        }
    }
    return n;
}

void TeamStartPoint(s8 team, int* zone, u16* point) {
    *zone = 0xB3;
    *point = 0xE;
}

u16 TeamZone(s8 team) {
    return sTeamZones[team];
}

void TeamBase(s8 team, s16* out) {
    if (team >= 13) {
        HANG();
    }
    out[0] = sTeamBases[team].mZone;
    out[1] = sTeamBases[team].mPoint;
}

int TeamCall117194(s8 level, s8 count, s8* members) {
    if (sTeams.Count() >= 13) {
        HANG();
    }
    if (level > 10) {
        HANG();
    }
    if (level < 2) {
        HANG();
    }
    s8 first = sTeamMembers.mCount;
    sTeams.Insert(sTeams.End(), level, first, count);
    if (count + sTeamMembers.mCount >= 50) {
        HANG();
    }
    for (int i = 0; i < count; i++) {
        sTeamMembers.mIds[sTeamMembers.mCount++] = ((s16*)members)[i];
        if (sTeamMembers.mCount > 50) {
            HANG();
        }
    }
}

int TeamCall116EE4() {
    TeamCall117194(sDefaultLevels[0], 2, (s8*)sDefaultTeam0);
    TeamCall117194(sDefaultLevels[1], 1, (s8*)sDefaultTeam1);
    TeamCall117194(sDefaultLevels[2], 2, (s8*)sDefaultTeam2);
    TeamCall117194(sDefaultLevels[3], 4, (s8*)sDefaultTeam3);
    TeamCall117194(sDefaultLevels[4], 5, (s8*)sDefaultTeam4);
    TeamCall117194(sDefaultLevels[5], 1, (s8*)sDefaultTeam5);
    TeamCall117194(sDefaultLevels[6], 1, (s8*)sDefaultTeam6);
    TeamCall117194(sDefaultLevels[7], 2, (s8*)sDefaultTeam7);
    TeamCall117194(sDefaultLevels[8], 6, (s8*)sDefaultTeam8);
    TeamCall117194(sDefaultLevels[9], 4, (s8*)sDefaultTeam9);
    TeamCall117194(sDefaultLevels[10], 2, (s8*)sDefaultTeam10);
    TeamCall117194(sDefaultLevels[11], 3, (s8*)sDefaultTeam11);
    TeamCall117194(sDefaultLevels[12], 3, (s8*)sDefaultTeam12);
}
