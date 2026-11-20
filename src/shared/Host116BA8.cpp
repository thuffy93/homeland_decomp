// Teams (alone unk_116BA8, server unk_0AADA8): up to 13 teams in a pool
// with an intrusive list, the team members (player ids) in one list, and
// the five-team assignment of the players. Callees without stable names go
// through game/ScriptBuiltinCallees.h. Names are placeholders.
// NONMATCHING: TeamCall1173DC (99%) and TeamCall1174EC (95%): register
// choice; the larger functions are not written yet.
#include "types.h"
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
    u8 mUsed;
    TeamInfo mInfo;
    u8 unk9[3];
};

struct TeamPool {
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

extern TeamPool sTeams;
extern TeamMembers sTeamMembers;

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
