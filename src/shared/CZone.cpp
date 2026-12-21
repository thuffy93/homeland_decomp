// CZone (client and alone): the zone's destructor, and the cut-scene
// "keep" messages: the players listed are held still (and later let go)
// while the zone plays a scene. gInputLocked says how far along it is.
// Placeholder names.
// NONMATCHING: five functions open.
// - fn_3_825B0: the original's switch keeps an empty `case 3` (cmpwi 3, beq
//   end, bge, cmpwi 5); ours drops it. Tried case 3 with return, braces,
//   an empty if, default, case order, a named switch value, every
//   optimizer pragma: no change or worse.
// - PsOn_02C4, fn_3_82900, PsOn_02C9: the original loads the mode into r3
//   and copies it (mr r28,r3) into the saved register; ours loads straight
//   into it (the load and `mode` coalesce in regalloc; the load is a
//   frontend CSE temp with a higher @ number than `mode`). Tried ModeIf by
//   value, by reference, as a template, with if/else or two returns, a
//   null-check helper, the body in an inline, every optimizer pragma.
// - fn_3_82B0C: 98.6%, i and the set pointer swap r28/r29 (the set's
//   address is a CSE temp, declared after i). Tried decl orders, Count(),
//   a reference, a kind parameter (worse).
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
void fn_3_5A7D4();
void LoginOnZoneDataEnd(ModeState* state);
void GameModeEnteredZone(Mode* mode);
void GameModeMoveZone(Mode* mode);
void fn_3_2CDD8(CMyPlayer* p);
void LeaveByExit(CCreature* c, int kind);
void ArriveByEntrance(CCreature* c, int kind);
}
extern "C" void DeleteCreature(CCreature* creature); // deletes a creature (CCreature.cpp)
CCreature* FindCreature(u16 id);
extern Mode* gCurrentMode;
extern CCreature* gLocalPlayer;
extern int gClientFrame;
extern "C" s8 lbl_3_bss_5B78A;
extern u8 lbl_3_data_1452C; // the gauges are shown
struct SystemMode {
    int mMode;
};
extern SystemMode lbl_804605AC;

static u8 sUnused = 3;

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

// Player IDs without repeats (unk_087B7C.cpp): at most 35 online and 18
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
CPlayerNetIDArray lbl_3_bss_5BB68; // the players kept
int lbl_3_bss_5BBB8;               // the kind
int lbl_3_bss_5BBBC;               // the frame the release was asked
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

extern "C" void fn_3_82588() {
    lbl_3_bss_5BB68.mCount = 0;
    ZoneScene<int>::sId = -1;
    gInputLocked = 0;
}

extern "C" void fn_3_82900();

extern "C" void fn_3_825B0() {
    switch (gInputLocked) {
    case 3:
        break;
    case 4:
        if (lbl_3_bss_5BBBC != gClientFrame) {
            fn_3_82900();
        }
        break;
    }
}

extern "C" void PsOn_02C2() {
    LoginOnZoneDataEnd(ModeState::GetIfId(&gCurrentMode->mState, 4));
}

extern "C" void PsOn_02C3(const u8* msg) {
    PlayMode(11);
    if ((lbl_3_bss_5BBB8 = msg[0]) == 0) {
        FadeLayerOut(0, 0x1E);
        fn_3_5A7D4();
    }
    gInputLocked = 5;
}

extern "C" void PsOn_02C4() {
    Mode* mode = PlayMode(11);
    CControllablePlayer* p = (CControllablePlayer*)gLocalPlayer;
    p->unk48 &= ~2;
    if (p->GetInputMode() == 8) {
        p->ReturnToNormal();
    }
    GameModeEnteredZone(mode);
    gInputLocked = 0;
}

extern "C" void PsOn_02C5(const KeepMsg* msg) {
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
        p->unk48 |= 1;
        LeaveByExit(p, msg->mKind);
    }
    IdSetAssign(&lbl_3_bss_5BB68, msg->mIds, n);
    ZoneScene<int>::sId = msg->mScene;
    gInputLocked = 3;
}

extern "C" void PsOn_02C6() {
    PlayMode(11);
    if (gInputLocked != 3) {
        while (true) {
        }
    }
    int mode = (&lbl_804605AC)->mMode;
    if ((u32)(mode - 1) <= 1 || mode == 8) {
        fn_3_82900();
    } else {
        StartSpecialFade(0x1E);
        lbl_3_bss_5BBBC = gClientFrame;
        gInputLocked = 4;
    }
}

// Each kept player is let go. The loops over the kept players sit in
// helpers: inlined, they start the index offset as a copy of i, as the
// original does.
static inline void ReleaseAll(CPlayerNetIDArray* keep) {
    for (int i = 0; i < keep->mCount; i++) {
        CPlayer* p = ToPlayer(FindCreature((*keep)[i]));
        if (!p) {
            while (true) {
            }
        }
        p->V10C();
        if (i >= keep->mCount) {
            while (true) {
            }
        }
    }
}

extern "C" void fn_3_82900() {
    Mode* mode = PlayMode(11);
    ReleaseAll(&lbl_3_bss_5BB68);
    GameModeMoveZone(mode);
    gInputLocked = 1;
}

extern "C" void PsOn_02C7() {
    ((CModeGameMoveZone*)PlayMode(12))->OnZoneDataEnd();
    fn_3_2CDD8((CMyPlayer*)gLocalPlayer);
    *(bool*)&lbl_3_data_1452C = lbl_3_bss_5B78A == 0;
}

extern "C" void fn_3_82B0C();

extern "C" void PsOn_02C8(const KindMsg* msg) {
    PlayMode(11);
    IdSetAssign(&lbl_3_bss_5BB68, msg->mIds, msg->mCount);
    if ((lbl_3_bss_5BBB8 = msg->mKind) == 11) {
        gInputLocked = 2;
    } else {
        FadeLayerOut(0, 0x1E);
        fn_3_5A7D4();
        fn_3_82B0C();
    }
}

// Each kept player arrives by the entrance of the stored kind.
static inline void ArriveAll(CPlayerNetIDArray* keep) {
    for (int i = 0; i < keep->mCount; i++) {
        CCreature* c = FindCreature((*keep)[i]);
        if (!c) {
            while (true) {
            }
        }
        if (!(c->mType & 0x10)) {
            while (true) {
            }
        }
        ArriveByEntrance(c, lbl_3_bss_5BBB8);
        if (i >= keep->mCount) {
            while (true) {
            }
        }
    }
}

extern "C" void fn_3_82B0C() {
    ArriveAll(&lbl_3_bss_5BB68);
    gInputLocked = 2;
}

// Each kept player is freed and returns to normal control.
static inline void FreeAll(CPlayerNetIDArray* keep) {
    for (int i = 0; i < keep->mCount; i++) {
        CCreature* c = FindCreature((*keep)[i]);
        c->unk48 &= ~1;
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
        if (i >= keep->mCount) {
            while (true) {
            }
        }
    }
}

extern "C" void PsOn_02C9() {
    Mode* mode = PlayMode(11);
    FreeAll(&lbl_3_bss_5BB68);
    GameModeEnteredZone(mode);
    gInputLocked = 6;
}

extern "C" void PsOn_02CA() {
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

extern "C" void PsOn_02CB(const KindMsg* msg) {
    for (int i = 0; i < msg->mCount; i++) {
        CCreature* c = FindNpc(msg->mIds[i]);
        LeaveByExit(c, msg->mKind);
        c->unk48 |= 1;
    }
}

extern "C" void PsOn_02CC(const IdsMsg* msg) {
    int n = msg->mCount;
    for (int i = 0; i < n; i++) {
        DeleteCreature(FindNpc(msg->mIds[i]));
    }
}

extern "C" void PsOn_02CD(const KindMsg* msg) {
    int n = msg->mCount;
    for (int i = 0; i < n; i++) {
        ArriveByEntrance(FindNpc(msg->mIds[i]), msg->mKind);
    }
}

extern "C" void PsOn_02CE(const IdsMsg* msg) {
    int n = msg->mCount;
    for (int i = 0; i < n; i++) {
        CCreature* c = FindNpc(msg->mIds[i]);
        c->mFlags36D &= ~1;
        c->unk48 &= ~1;
    }
}
