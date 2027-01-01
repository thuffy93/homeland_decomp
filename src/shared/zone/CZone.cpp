// CZone (client and alone): the zone's destructor, and the cut-scene
// "keep" messages: the players listed are held still (and later let go)
// while the zone plays a scene. gInputLocked says how far along it is.
// Placeholder names.
// The mode is tested in place in three functions, not with PlayMode: the original loads it into
// r3 and copies it (mr) to its saved register there.
#ifdef MODULE_ALONE
#define gClientFrame gAloneFrame // link-all: the alone name (tools/linkall/map_nowhere.py)
#endif
#include "game/ZoneScene.h"
#include "types.h"
#ifdef MODULE_ALONE
#include "alone/CZone.h"
#endif
#include "game/Zone.h"
#include "game/CCreature.h"
#include "game/StateCCP.h"
#include "game/Mode.h"
#include "game/ModeState.h"
#include "game/common.h"

class CMyPlayer;
extern "C" {
void FadeLayerOut(int a, s16 b);
void StartSpecialFade(int frames);
void StartZoneBannerIfNewMap();
void LoginOnZoneDataEnd(ModeState* state);
void GameModeEnteredZone(Mode* mode);
void GameModeMoveZone(Mode* mode);
void MarkGatesAtMyPlayer(CMyPlayer* p);
void LeaveByExit(CCreature* c, int kind);
void ArriveByEntrance(CCreature* c, int kind);
}
extern "C" void DeleteCreature(CCreature* creature); // deletes a creature (CCreature.cpp)
CCreature* FindCreature(u16 id);
extern Mode* gCurrentMode;
extern CCreature* gLocalPlayer;
extern int gClientFrame;
extern "C" s8 gPlayerStatusHidden;
extern u8 gPlayerGaugesShown; // the players' gauges are shown
struct SystemMode {
    int mMode;
};
extern SystemMode gScreenLayers;

// The reason the wind items can't be used here, or 0 (set by message 0x279, EventCommands.cpp; read by
// the item menu, CMyPlayer_2.cpp).
extern "C" u8 gZoneEscapeKind = 3;

// The mode between two zones (CModeGameMoveZone.cpp).
class CModeGameMoveZone : public Mode {
public:
    void OnZoneDataEnd();
};

class CZone : public Zone {
public:
    virtual ~CZone();
    virtual void V0C() = 0;
};

CZone::~CZone() {}

ZoneCell::ZoneCell() {}

// Player IDs without repeats (IdSet35.cpp): at most 35 online and 18
// offline. Its Assign is called by its symbol.
#ifdef MODULE_ALONE
#define PLAYER_ID_MAX 18
#define IdSetAssign IdSet18Assign
#else
#define PLAYER_ID_MAX 35
#define IdSetAssign Assign__7IdSet35FPCUsi
#endif
template <class T, int N>
class TUniqueSet {
public:
    // Walks the ids in order.
    class Iter {
    public:
        Iter(const TUniqueSet* set) : mSet(set), mIndex(0) {}
        bool IsEnd() const { return mIndex >= mSet->mCount; }
        const T& operator*() const { return (*mSet)[mIndex]; }
        void operator++() {
            if (mIndex >= mSet->mCount) {
                while (true) {
                }
            }
            mIndex++;
        }

        const TUniqueSet* mSet;
        int mIndex;
    };

    TUniqueSet() { mCount = 0; }
    const T& operator[](int i) const {
        if (i < 0 || i >= mCount) {
            while (true) {
            }
        }
        return mIds[i];
    }

    T mIds[N];
    int mCount;
};
typedef TUniqueSet<u16, PLAYER_ID_MAX> IdSet;
// Instantiated here: MWCC defers an extern "C" function that is the first to use a template member.
template class TUniqueSet<u16, PLAYER_ID_MAX>;
extern "C" void IdSetAssign(IdSet* set, const u16* ids, int count);

class PlayerNetIDArray : public TUniqueSet<u16, PLAYER_ID_MAX> {
public:
    virtual CCreature* Find(u16 id) = 0;
};

class CPlayerNetIDArray : public PlayerNetIDArray {
public:
    virtual CCreature* Find(u16 id);
};

// A keep message: the scene, its kind and the players.
struct KeepMsg {
    /* 0x0 */ s16 mScene;
    /* 0x2 */ u8 mKind;
    /* 0x4 */ int mCount;
    /* 0x8 */ u16 mIds[1];
};
struct KindMsg {
    /* 0x0 */ u8 mKind;
    /* 0x4 */ int mCount;
    /* 0x8 */ u16 mIds[1];
};
struct IdsMsg {
    /* 0x0 */ int mCount;
    /* 0x4 */ u16 mIds[1];
};

int gInputLocked;
CPlayerNetIDArray gKeptPlayers; // the players kept
int sArrivalKind;               // the kind
int sKeptPlayersReleaseFrame;               // the frame the release was asked
template <class T>
int ZoneScene<T>::sId = -1;

static inline Mode* ModeIf(Mode** current, int id) {
    return (*current)->mId == id ? *current : 0;
}

static inline Mode* PlayMode(int id) {
    Mode* mode = ModeIf(&gCurrentMode, id);
    if (!mode) {
        while (true) {
        }
    }
    return mode;
}

static inline CPlayer* ToPlayer(CCreature* c) {
    return (c->mType & 0x10) ? (CPlayer*)c : 0;
}

extern "C" {
void ResetZoneScene() {
    gKeptPlayers.mCount = 0;
    ZoneScene<int>::sId = -1;
    gInputLocked = 0;
}

void StartKeptPlayersZoneMove();

void UpdateZoneScene() {
    switch (gInputLocked) {
    case 2:
        break;
    case 4:
        if (sKeptPlayersReleaseFrame != gClientFrame) {
            StartKeptPlayersZoneMove();
        }
        break;
    }
}

void PsOn_02C2() {
    LoginOnZoneDataEnd(ModeState::GetIfId(&gCurrentMode->mState, 4));
}

void PsOn_02C3(const u8* msg) {
    PlayMode(11);
    if ((sArrivalKind = msg[0]) == 0) {
        FadeLayerOut(0, 0x1E);
        StartZoneBannerIfNewMap();
    }
    gInputLocked = 5;
}

void PsOn_02C4() {
    CControllablePlayer* p;
    Mode* mode;
    if (gCurrentMode->mId == 11) {
        mode = gCurrentMode;
    } else {
        mode = 0;
    }
    if (!mode) {
        while (true) {
        }
    }
    p = (CControllablePlayer*)gLocalPlayer;
    p->mAbsentFlags &= ~2;
    if (p->GetInputMode() == 8) {
        p->ReturnToNormal();
    }
    GameModeEnteredZone(mode);
    gInputLocked = 0;
}

void PsOn_02C5(const KeepMsg* msg) {
    PlayMode(11);
    int n = msg->mCount;
    for (int i = 0; i < n; i++) {
        CCreature* c = FindCreature(msg->mIds[i]);
        if (!c) {
            while (true) {
            }
        }
        if (!(c->mType & 0x10)) {
            while (true) {
            }
        }
        CPlayer* p = (CPlayer*)c;
        p->V108();
        p->mAbsentFlags |= 1;
        LeaveByExit(p, msg->mKind);
    }
    IdSetAssign(&gKeptPlayers, msg->mIds, n);
    ZoneScene<int>::sId = msg->mScene;
    gInputLocked = 3;
}

void PsOn_02C6() {
    PlayMode(11);
    if (gInputLocked != 3) {
        while (true) {
        }
    }
    int mode = (&gScreenLayers)->mMode;
    if ((u32)(mode - 1) <= 1 || mode == 8) {
        StartKeptPlayersZoneMove();
    } else {
        StartSpecialFade(0x1E);
        sKeptPlayersReleaseFrame = gClientFrame;
        gInputLocked = 4;
    }
}

// Each kept player is let go.
void StartKeptPlayersZoneMove() {
    Mode* mode;
    if (gCurrentMode->mId == 11) {
        mode = gCurrentMode;
    } else {
        mode = 0;
    }
    if (!mode) {
        while (true) {
        }
    }
    for (IdSet::Iter it(&gKeptPlayers); !it.IsEnd(); ++it) {
        CPlayer* p = ToPlayer(FindCreature(*it));
        if (!p) {
            while (true) {
            }
        }
        p->V10C();
    }
    GameModeMoveZone(mode);
    gInputLocked = 1;
}

void PsOn_02C7() {
    ((CModeGameMoveZone*)PlayMode(12))->OnZoneDataEnd();
    MarkGatesAtMyPlayer((CMyPlayer*)gLocalPlayer);
    *(bool*)&gPlayerGaugesShown = gPlayerStatusHidden == 0;
}

void ArriveKeptPlayers();

void PsOn_02C8(const KindMsg* msg) {
    PlayMode(11);
    IdSetAssign(&gKeptPlayers, msg->mIds, msg->mCount);
    if ((sArrivalKind = msg->mKind) == 11) {
        gInputLocked = 2;
    } else {
        FadeLayerOut(0, 0x1E);
        StartZoneBannerIfNewMap();
        ArriveKeptPlayers();
    }
}

// Each kept player arrives by the entrance of the stored kind.
void ArriveKeptPlayers() {
    for (IdSet::Iter it(&gKeptPlayers); !it.IsEnd(); ++it) {
        CCreature* c = FindCreature(*it);
        if (!c) {
            while (true) {
            }
        }
        if (!(c->mType & 0x10)) {
            while (true) {
            }
        }
        ArriveByEntrance(c, sArrivalKind);
    }
    gInputLocked = 2;
}

// Each kept player is freed and returns to normal control.
void PsOn_02C9() {
    Mode* mode;
    if (gCurrentMode->mId == 11) {
        mode = gCurrentMode;
    } else {
        mode = 0;
    }
    if (!mode) {
        while (true) {
        }
    }
    for (IdSet::Iter it(&gKeptPlayers); !it.IsEnd(); ++it) {
        CCreature* c = FindCreature(*it);
        c->mAbsentFlags &= ~1;
        c->mFlags36D &= ~1;
        if (!c) {
            while (true) {
            }
        }
        u8 controllable;
        u16 type = c->mType;
        controllable = 0;
        if (type == 0x4011 || type == 0x4012) {
            controllable = 1;
        }
        if (controllable) {
            ((CControllablePlayer*)c)->V130();
        }
    }
    GameModeEnteredZone(mode);
    gInputLocked = 6;
}

void PsOn_02CA() {
    gInputLocked = 0;
}

static inline CCreature* FindNpc(u16 id) {
    CCreature* c = FindCreature(id);
    if (!c) {
        while (true) {
        }
    }
    if (c->mType != 0x4013) {
        while (true) {
        }
    }
    return c;
}

void PsOn_02CB(const KindMsg* msg) {
    for (int i = 0; i < msg->mCount; i++) {
        CCreature* c = FindNpc(msg->mIds[i]);
        LeaveByExit(c, msg->mKind);
        c->mAbsentFlags |= 1;
    }
}

void PsOn_02CC(const IdsMsg* msg) {
    int n = msg->mCount;
    for (int i = 0; i < n; i++) {
        DeleteCreature(FindNpc(msg->mIds[i]));
    }
}

void PsOn_02CD(const KindMsg* msg) {
    int n = msg->mCount;
    for (int i = 0; i < n; i++) {
        ArriveByEntrance(FindNpc(msg->mIds[i]), msg->mKind);
    }
}

void PsOn_02CE(const IdsMsg* msg) {
    int n = msg->mCount;
    for (int i = 0; i < n; i++) {
        CCreature* c = FindNpc(msg->mIds[i]);
        c->mFlags36D &= ~1;
        c->mAbsentFlags &= ~1;
    }
}
}
