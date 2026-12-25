// The offline game mode's world-creation state (alone; RTTI
// "SModeStateAloneWorldCreate"): loads the shared zone 0x12B and sets up the
// creatures its map texts list (with their onInitialize scripts), creates
// the players (story chapter or chosen map, their looks) and loads the start
// zone, moves the first player there and reports done (6). Placeholder
// names.
#include "types.h"
#include "game/ModeState.h"
#include "game/SCreature.h"

#define HANG() while (true) {}

// A script value (as in ScriptValue1204A8.cpp).
struct ScriptValue {
    ScriptValue() {}
    int mRaw;
};

extern "C" {
void HostNetUpdate(); // the network layer's frame (placeholder)
void AddLoadingProgress(int a);
SZone* RequestZoneOfMap(s16 map);                     // the zone of a map (placeholder)
void GetWorldStartEntry(ZoneEntry* entry);              // the start zone (placeholder)
SCreature* CreateFellowAt(int index, int name);      // makes a creature at an object index (placeholder)
void CreateAccountPlayerAt(int a, int map, const u8* looks, int b, void* c); // creates the players (placeholder)
extern s32 gNotFirstPlay; // 0: the first-play adventure, 1: every other scene
extern s32 gScene; // the current scene number
extern s32 gPickedFigure; // the mascot figure picked on the shelf, 0xFF none
extern s32 gSoloWorldFigure; // the figure away on the solo adventure, 0xFF none
extern u16 gSavedPlayerKind; // the player's character kind (15 or 16)
extern s32 gWornAccessories[4]; // the four worn accessories, 0xFF none
extern u8 gSavedPlayerName[];
}

// A walk over the zone's map texts (placeholder).
struct MapTextIter {
    bool IsEnd();
    int* Get();
    void Next();
    /* 0x0 */ void* mCur;
};
void BeginMapTexts(MapTextIter* it);
// FindPlace seen as returning its spot (the out pointer is the hidden return slot), as in SZone.cpp.
extern "C" Vec2 FindPlace__FP4Vec2P6CameraPC4Vec2P11PlaceObjectUc(struct Camera* area, const Vec2* pos,
                                                                 struct PlaceObject* obj, u8 strict);
SAccountPlayer* FirstAccountPlayer();
void StartList4(SZone* zone, int obj, int kind, int d);
void AddToListHere(SCreature* c, u16 v, f32 f);
void CommitList();
bool ListsIdle();

class SModeStateAloneWorldCreate : public ModeState {
public:
    SModeStateAloneWorldCreate(Mode* owner);
    virtual void Enter();
    virtual void Exit();
    virtual void Update();
    virtual void Draw();
    virtual int GetStatus();

    void LoadShared();
    void SetUpShared();
    void CreatePlayers();
    void PlacePlayer();
    void WaitPlaced();

    bool ZoneReady() const {
        int state = *(int*)((u8*)mZone + 0x4D0);
        return state >= 2 && state <= 3;
    }

    /* 0x0C */ int mStep; // 0 load shared, 1 set it up, 2 players, 3 place, 4 wait, 6 done
    /* 0x10 */ SZone* mZone;
    /* 0x14 */ ZoneEntry mEntry; // the start zone
};

SModeStateAloneWorldCreate::SModeStateAloneWorldCreate(Mode* owner) : ModeState(6, owner) {}

void SModeStateAloneWorldCreate::Enter() {
    mZone = 0;
    GetWorldStartEntry(&mEntry);
    if (gNotFirstPlay == 0) {
        mStep = 0;
    } else {
        mStep = 2;
    }
}

void SModeStateAloneWorldCreate::Exit() {}

void SModeStateAloneWorldCreate::Update() {
    HostNetUpdate();
    switch (mStep) {
    case 0:
        LoadShared();
    case 1:
        SetUpShared();
        break;
    case 2:
        CreatePlayers();
    case 3:
        PlacePlayer();
        break;
    case 4:
        WaitPlaced();
        break;
    }
}

void SModeStateAloneWorldCreate::Draw() {}

int SModeStateAloneWorldCreate::GetStatus() {
    switch (mStep) {
    case 6:
        return 1;
    }
    return 0;
}

void SModeStateAloneWorldCreate::LoadShared() {
    mZone = RequestZoneOfMap(0x12B);
    mZone->Load();
    mStep = 1;
}

// Sets up the creatures the shared zone's map texts list.
void SModeStateAloneWorldCreate::SetUpShared() {
    Vec2 at;
    if (ZoneReady()) {
        AddLoadingProgress(10);
        MapTextIter it;
        MapTextIter begin;
        BeginMapTexts(&begin);
        int index = 2;
        for (it = begin; !it.IsEnd(); it.Next()) {
            int name = *it.Get();
            if (name != 0x12) {
                SCreature* c = CreateFellowAt(index, name);
                at = FindPlace__FP4Vec2P6CameraPC4Vec2P11PlaceObjectUc((struct Camera*)mZone, &VEC2_ZERO,
                                                                       (struct PlaceObject*)c, 0);
                mZone->AddCreature(c, &at);
                c->CallMethod("_onInitialize", 0, 0);
                c->CallMethod("onInitialize", 0, 0);
                index++;
            }
        }
        mStep = 2;
    }
}

// Creates the players and loads the start zone.
void SModeStateAloneWorldCreate::CreatePlayers() {
    int map;
    int chapter;
    int players = gNotFirstPlay;
    if (players == 1 && gScene == 0xC) {
        chapter = gPickedFigure;
        if ((u8)chapter >= 15) {
            HANG();
        }
        u8 ok = 0;
        if (chapter >= 0 && chapter <= 13) {
            ok = 1;
        }
        if (!ok) {
            HANG();
        }
        if ((u8)chapter >= 15) {
            HANG();
        }
        map = chapter == 14 ? 0x1F3 : chapter + 1;
        gSoloWorldFigure = chapter;
    } else {
        map = gSavedPlayerKind;
    }
    u8 looks[4];
    if (players == 0) {
        for (int i = 0; i < 4; i++) {
            looks[i] = 0xFF;
        }
    } else {
        for (int i = 0; i < 4; i++) {
            if (i >= 4) {
                HANG();
            }
            looks[i] = gWornAccessories[i];
        }
    }
    CreateAccountPlayerAt(0, map, looks, 0, gSavedPlayerName);
    mZone = RequestZoneOfMap(mEntry.mMap);
    mZone->Load();
    mStep = 3;
}

// Moves the first player to the start point.
void SModeStateAloneWorldCreate::PlacePlayer() {
    if (ZoneReady()) {
        AddLoadingProgress(10);
        SAccountPlayer* p = FirstAccountPlayer();
        StartList4(*(SZone**)((u8*)p + 0x110), mEntry.mMap, 1, 0);
        int point = mEntry.mPoint;
        AddToListHere((SCreature*)p, point, 0.5f);
        CommitList();
        mStep = 4;
    }
}

void SModeStateAloneWorldCreate::WaitPlaced() {
    if (ListsIdle()) {
        mStep = 6;
    }
}
