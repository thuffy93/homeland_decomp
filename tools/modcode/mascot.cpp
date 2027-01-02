// A mascot of our own beside the original 14: the bedroom, and all play without a network.
// mascot_online.cpp has what play over a network needs.
//
// The original has 15 figures (0 to 13 the mascots, 14 the god), and most of its code stops
// at another number. So the new one, NEW_FIGURE, is known only here: where the original's
// code needs a figure it is shown the one the mascot is like (gMascotLike), and the few
// calls that make or draw the character go through the functions below.
//
// In the world the mascot is a creature kind of the story's (gMascotKind), whose rows in
// the game's tables are exchanged for the mascot's while the story isn't played.
// tools/mascot.py makes the tables, and says which calls go where.
#include "game/CCreature.h"
#include "game/BitArray.h"
#include "game/Effect.h"
#include "game/PlayerMotionPose.h"
#include "game/main/Pad.h"
#include "game/main/SerLoader.h"
#include "game/main/TFHSubstNode.h"

#define NEW_FIGURE 15
#define NONE 0xFF
#define STAY_HEAP 2 // where the models are that stay loaded
#define STAND_IN 0x975 // what stands in the place of a figure that is away

struct Spot { // FigureSpot of CModeGameFigure.cpp
    u32 mModel;
    u32 mAnim;
    f32 mPos[3];
    f32 mEmpty[3];
    f32 mAngle;
    f32 mScale;
    f32 mLabel[2];
    const char* mComment;
};

struct ScreenFigure { // FigureModel of CModeGameAccessory.cpp
    u32 mModel;
    u32 mAnim;
    f32 mScale;
};

struct FigureName { // FigureInfo of FigureNameTable.cpp
    const char* mName;
    const char* mDescription;
    int mPrice;
};

struct Shelf { // CModeGameFigure, as far as it is used here
    u8 unk0[0x410];
    /* 0x410 */ int mState; // 2: choosing
    u8 unk414[0x420 - 0x414];
    /* 0x420 */ PlayerPad mPad;
    /* 0x428 */ int mCursor;
    /* 0x42C */ BitArray<15> mOwned;
    u8 unk42E[0x434 - 0x42E];
    /* 0x434 */ EffectModel* mCamera;
    u8 unk438[0x450 - 0x438];
    /* 0x450 */ EffectModel* mFigures[15];
    /* 0x48C */ EffectModelGroup* mAnims[15];
    u8 unk4C8[0x500 - 0x4C8];
    /* 0x500 */ s16 mLabelDelay;
};

struct ShelfCamera {
    u8 unk0[0x18];
    f32 mDistance;
    f32 mFov;
    f32 mTarget[3];
};

struct SavedPlayer { // SaveEntry of SaveLoad14A8CC.cpp
    u16* mPlayer; // its id, its kind, ..
};

// Bytes of one of the game's tables that are exchanged with the mascot's.
struct Exchange {
    u8* mTable;
    u8* mMine;
    u32 mSize;
};

// Modules behind the contents of one of the disc's files.
struct Tail {
    int mFile;
    u32 mOffset;
    u32 mSize;
};

extern "C" {
extern const int gMascotKind;
extern const int gMascotLike;
extern const Exchange gMascotRows[];
extern const int gMascotRowCount;
extern const Tail gMascotTails[]; // the pack that stays loaded, then the shelf's and the dresser's
extern const Tail gMascotEffects; // behind the first of them: what its own skill shows; no size without one
extern Spot gMascotSpot;
extern const u32 gMascotStand;
extern ScreenFigure gMascotScreen;
extern const int gMascotWears; // whether it has places of its own for the dresser's accessories
extern const PlayerMotionPose gMascotWear[60];
extern const char gMascotName[];
extern const char gMascotAway[];
extern Spot sFigures[15];
extern ScreenFigure sFigureModels[14];
extern FigureName gFigureInfo[15];

// what the calls and the tables had
void LoadStaticModelPack(int file, int b, void* data);
void Enter__15CModeGameFigureFv(Shelf* self);
void Setup__15CModeGameFigureFv(Shelf* self);
void Teardown__15CModeGameFigureFv(Shelf* self);
void Input__15CModeGameFigureFv(Shelf* self);
void Take__15CModeGameFigureFv(Shelf* self);
void UpdateMarker__15CModeGameFigureFUc(Shelf* self, u8 smooth);
void DrawLabels__15CModeGameFigureFv(Shelf* self);
void Enter__18CModeGameAccessoryFv(void* self);
void Exit__18CModeGameAccessoryFv(void* self);
void CreatePlayers__26SModeStateAloneWorldCreateFv(void* self);
void* CreateAccountPlayerAt(int a, int kind, const u8* looks, int b, const char* name);
void* CreateAccountPlayerWithId(u16 id, u16 kind, const u8* looks);
u8 ReadAccountPlayer__FP9SaveEntryP9mpsStream(SavedPlayer* entry, void* stream);
void VA0__7SPlayerFv(void* player);
void PsOn_017C(const u8* msg);
void SetDisguise(CCreature* c, int kind);
int ModeSlot__Fv();
void SetModeSlot__Fi(int slot);
void OpenMenuC__Fv();
void OpenMenuE__Fv();
const PlayerMotionPose* GetPlayerMotionPose__Fii(int i, int kind);
f32 PoseOffset__19AppearanceCCreatureCFv(AppearanceCCreature* self);
void LoadModelPack__FPvUli(void* pack, u32 size, int mode);

// main.dol
u8 IsFigureOwned(int figure);
void* LoadModuleFile(int file, int b, void* data, int heap, u8 must);
void* LoadModule(u32 key, SerLoader* loader, void* buffer, int size, int align, int flag);
EffectModel* CreateModuleInstance(u32 id, int a, int b, int heap);
void AddToDrawList(EffectModel* model);
void DestroyInstance(EffectModel* model);
EffectModelGroup* CreateAnimGroup(u32 id, int a, int b, int heap);
void StartAnimGroup(EffectModelGroup* group);
void DestroyAnimGroup(EffectModelGroup* group);
void ModelGroupBind(EffectModelGroup* group, EffectModel* model);
void PlaySystemSound(int sound);
extern int gPickedFigure;
extern int gSoloWorldFigure;
extern u8 gJoinedWorld[];
}

static u8 sExchanged;   // the tables have the mascot's rows
static u8 sLent;        // the original's code was told of the other figure
static u8 sOnMascot;    // the shelf's cursor
static u8 sAway;        // the mascot is on its adventure
static EffectModel* sFigure;
static EffectModelGroup* sAnim;
static EffectModel* sStand;
static EffectModel* sStandIn;

template <class T>
static inline void Swap(T& a, T& b) {
    T t = a;
    a = b;
    b = t;
}

// --- The models and the tables ---

static void ExchangeRows() {
    for (int i = 0; i < gMascotRowCount; i++) {
        const Exchange& row = gMascotRows[i];
        for (u32 k = 0; k < row.mSize; k++) {
            Swap(row.mTable[k], row.mMine[k]);
        }
    }
    sExchanged = !sExchanged;
}

// A pack of the story's models: its companions need their rows back.
extern "C" void MascotStoryPack(int file, int b, void* data) {
    if (sExchanged) {
        ExchangeRows();
    }
    LoadStaticModelPack(file, b, data);
}

// Loads all modules of a pack. (Of a creature's pack only the first is loaded, and the others,
// its animations, each time they are played.)
static void LoadModules(u32* pack, int heap) {
    for (u32 k = 0; k < pack[0]; k++) {
        u8* module = (u8*)pack + pack[1 + k];
        SerMemSegment segments[2];
        segments[0].mStart = module;
        segments[0].mSize = pack[2 + k] - pack[1 + k];
        segments[1].mStart = 0;
        segments[1].mSize = 0;
        SerLoaderMem loader(segments);
        LoadModule(*(u32*)module, &loader, 0, 0, heap, 1);
    }
}

// A pack of the other modes' models.
extern "C" void MascotPack(int file, int b, void* data) {
    if (!sExchanged) {
        ExchangeRows();
    }
    if (file == gMascotTails[0].mFile) {
        LoadModelPack__FPvUli((u8*)data + gMascotTails[0].mOffset, gMascotTails[0].mSize, 0);
        if (gMascotEffects.mSize) {
            LoadModules((u32*)((u8*)data + gMascotEffects.mOffset), STAY_HEAP);
        }
    }
    LoadStaticModelPack(file, b, data);
}

// A file of the shelf's or the dresser's.
extern "C" void MascotScreenFile(int file, int b, void* data) {
    for (int i = 1; i < 3; i++) {
        if (file == gMascotTails[i].mFile) {
            LoadModules((u32*)((u8*)data + gMascotTails[i].mOffset), 5);
        }
    }
    LoadModuleFile(file, b, data, 5, 1);
}

// --- The shelf ---

// While it lasts, the shelf has the mascot in the place of the figure it is like.
class InPlace {
public:
    InPlace(Shelf* shelf) : mShelf(shelf) {
        mSolo = gSoloWorldFigure;
        mJoined = gJoinedWorld[0x2E];
        mName = gFigureInfo[gMascotLike].mName;
        mOwned = shelf->mOwned.Get(gMascotLike);
        gSoloWorldFigure = NONE;
        gJoinedWorld[0x2E] = NONE;
        gFigureInfo[gMascotLike].mName = gMascotName;
        shelf->mOwned.Set(gMascotLike, !sAway);
        Exchange();
    }
    ~InPlace() {
        Exchange();
        mShelf->mOwned.Set(gMascotLike, mOwned);
        gFigureInfo[gMascotLike].mName = mName;
        gJoinedWorld[0x2E] = mJoined;
        gSoloWorldFigure = mSolo;
    }

private:
    void Exchange() {
        Swap(sFigures[gMascotLike], gMascotSpot);
        Swap(mShelf->mFigures[gMascotLike], sFigure);
        Swap(mShelf->mAnims[gMascotLike], sAnim);
    }
    Shelf* mShelf;
    int mSolo;
    const char* mName;
    u8 mJoined;
    u8 mOwned;
};

// The original's code asks for the figure under the cursor.
extern "C" u8 MascotOwned(int figure) {
    return sOnMascot || IsFigureOwned(figure);
}

// While it lasts, the original's code doesn't know that the mascot is away, alone or in
// somebody's world.
class Hidden {
public:
    Hidden() : mSolo(gSoloWorldFigure == NEW_FIGURE), mJoined(gJoinedWorld[0x2E] == NEW_FIGURE) {
        if (mSolo) {
            gSoloWorldFigure = NONE;
        }
        if (mJoined) {
            gJoinedWorld[0x2E] = NONE;
        }
    }
    ~Hidden() {
        if (mSolo) {
            gSoloWorldFigure = NEW_FIGURE;
        }
        if (mJoined) {
            gJoinedWorld[0x2E] = NEW_FIGURE;
        }
    }
    u8 Any() { return mSolo || mJoined; }

private:
    u8 mSolo;
    u8 mJoined;
};

extern "C" void MascotEnter(Shelf* self) {
    sOnMascot = 0;
    Hidden hidden;
    sAway = hidden.Any();
    Enter__15CModeGameFigureFv(self);
}

static void Place(EffectModel* model, const f32* pos, f32 scale) {
    AddToDrawList(model);
    EffectModelInstance* at = model->Instance();
    at->mPos.x = pos[0];
    at->mPos.y = pos[1];
    at->mPos.z = pos[2];
    at->mScale.x = scale;
    at->mScale.y = scale;
    at->mScale.z = scale;
}

extern "C" void MascotSetup(Shelf* self) {
    {
        Hidden hidden;
        Setup__15CModeGameFigureFv(self);
    }

    sFigure = CreateModuleInstance(gMascotSpot.mModel, 0, 0, 5);
    Place(sFigure, gMascotSpot.mPos, gMascotSpot.mScale);
    sFigure->Instance()->mShown = !sAway;
    sAnim = CreateAnimGroup(gMascotSpot.mAnim, 0, 0, 5);
    StartAnimGroup(sAnim);
    ModelGroupBind(sAnim, sFigure);
    sAnim->mAnim->mLoop = true;
    sStand = CreateModuleInstance(gMascotStand, 0, 0, 5);
    f32 floor[3] = {gMascotSpot.mPos[0], 0.0f, gMascotSpot.mPos[2]};
    Place(sStand, floor, 1.0f);
    sStandIn = 0;
    if (sAway) {
        sStandIn = CreateModuleInstance(STAND_IN, 0, 0, 5);
        Place(sStandIn, gMascotSpot.mPos, 1.0f);
    }

    // The mascot stands on the right of the shelf, so the camera goes there and back a
    // little. tools/mascot.py has moved the labels for it.
    static const f32 kRight = 3.2f;
    static const f32 kDistance = 200.0f;
    ShelfCamera* camera = (ShelfCamera*)self->mCamera->Part(4);
    EffectModelInstance* eye = self->mCamera->Instance();
    f32 further = kDistance / camera->mDistance;
    eye->mPos.x = kRight;
    eye->mPos.y = camera->mTarget[1] + (eye->mPos.y - camera->mTarget[1]) * further;
    eye->mPos.z = camera->mTarget[2] + (eye->mPos.z - camera->mTarget[2]) * further;
    camera->mTarget[0] = kRight;
    camera->mDistance = kDistance;
}

static void Remove(EffectModel*& model) {
    if (model) {
        DestroyInstance(model);
        model = 0;
    }
}

extern "C" void MascotTeardown(Shelf* self) {
    if (sAnim) {
        DestroyAnimGroup(sAnim);
        sAnim = 0;
    }
    Remove(sFigure);
    Remove(sStand);
    Remove(sStandIn);
    Teardown__15CModeGameFigureFv(self); // it also unloads the modules
}

extern "C" void MascotInput(Shelf* self) {
    if (sOnMascot) {
        {
            InPlace mine(self);
            Input__15CModeGameFigureFv(self);
        }
        if (self->mState != 2) { // it has just been picked, or nothing was
            if (gPickedFigure == gMascotLike) {
                gPickedFigure = NEW_FIGURE;
            }
        } else if (self->mCursor != gMascotLike) {
            sOnMascot = 0;
        }
        return;
    }
    // From the shelf's right column, right goes to the mascot.
    if (sFigures[self->mCursor].mPos[0] > 10.0f && IsPadUsable(&self->mPad) &&
        !PadConfirmHeld(&self->mPad) && !PadCancelHeld(&self->mPad) &&
        (gPads[self->mPad.mPort].mRepeat >> 25) & 1) {
        PlaySystemSound(4);
        sOnMascot = 1;
        self->mCursor = gMascotLike;
        self->mLabelDelay = 10;
        return;
    }
    Input__15CModeGameFigureFv(self);
}

extern "C" void MascotTake(Shelf* self) {
    if (sOnMascot) {
        InPlace mine(self);
        Take__15CModeGameFigureFv(self);
        return;
    }
    Take__15CModeGameFigureFv(self);
}

extern "C" void MascotMarker(Shelf* self, u8 smooth) {
    if (sOnMascot) {
        InPlace mine(self);
        UpdateMarker__15CModeGameFigureFUc(self, smooth);
        return;
    }
    UpdateMarker__15CModeGameFigureFUc(self, smooth);
}

extern "C" void MascotLabels(Shelf* self) {
    if (sOnMascot) {
        const char* comment = gMascotSpot.mComment;
        if (sAway) {
            gMascotSpot.mComment = gMascotAway;
        }
        {
            InPlace mine(self);
            DrawLabels__15CModeGameFigureFv(self);
        }
        gMascotSpot.mComment = comment;
        return;
    }
    DrawLabels__15CModeGameFigureFv(self);
}

// --- The dresser's screen, which has the figure for as long as it is open ---

extern "C" void MascotDresserEnter(void* self) {
    if (gPickedFigure == NEW_FIGURE) {
        gPickedFigure = gMascotLike;
        sLent = 1;
        Swap(sFigureModels[gMascotLike], gMascotScreen);
    }
    Enter__18CModeGameAccessoryFv(self);
}

extern "C" void MascotDresserExit(void* self) {
    Exit__18CModeGameAccessoryFv(self);
    if (sLent) {
        gPickedFigure = NEW_FIGURE;
        sLent = 0;
        Swap(sFigureModels[gMascotLike], gMascotScreen);
    }
}

// --- The bedroom and the world ---

// The player in the bedroom, who looks like the picked figure.
extern "C" void MascotArrives(const u8* msg) {
    if (gPickedFigure != NEW_FIGURE) {
        PsOn_017C(msg);
        return;
    }
    gPickedFigure = gMascotLike;
    sLent = 1;
    PsOn_017C(msg);
    sLent = 0;
    gPickedFigure = NEW_FIGURE;
}

extern "C" void MascotDisguise(CCreature* c, int kind) {
    SetDisguise(c, sLent ? gMascotKind : kind);
}

// A solo adventure's player.
extern "C" void MascotCreatePlayers(void* self) {
    if (gPickedFigure != NEW_FIGURE) {
        CreatePlayers__26SModeStateAloneWorldCreateFv(self);
        return;
    }
    gPickedFigure = gMascotLike;
    sLent = 1;
    CreatePlayers__26SModeStateAloneWorldCreateFv(self);
    if (gSoloWorldFigure == gMascotLike) {
        gSoloWorldFigure = NEW_FIGURE;
    }
    sLent = 0;
    gPickedFigure = NEW_FIGURE;
}

// A player learns its first skills when it is made, which is before the models are loaded, so
// the tables are needed already. In the story no player is of the mascot's kind.
static void MascotLearns(int kind) {
    if (kind == gMascotKind && !sExchanged) {
        ExchangeRows();
    }
}

extern "C" void* MascotCreatePlayer(int a, int kind, const u8* looks, int b, const char* name) {
    if (sLent && kind == gMascotLike + 1) {
        kind = gMascotKind;
    }
    MascotLearns(kind);
    return CreateAccountPlayerAt(a, kind, looks, b, name);
}

// The player of a saved adventure.
extern "C" void* MascotRestorePlayer(u16 id, u16 kind, const u8* looks) {
    MascotLearns(kind);
    return CreateAccountPlayerWithId(id, kind, looks);
}

// Its stats are saved, and the world only works them out again at the next level. Doing it now
// lets a save follow a change of the mascot's levels and skills.
extern "C" u8 MascotRead(SavedPlayer* entry, void* stream) {
    u8 ok = ReadAccountPlayer__FP9SaveEntryP9mpsStream(entry, stream);
    if (ok && entry->mPlayer[1] == gMascotKind) {
        VA0__7SPlayerFv(entry->mPlayer);
    }
    return ok;
}

// The place of an accessory, in the world and on the dresser's screen (tools/modcode/dresser.cpp
// has this if the dresser has more).
extern "C" const PlayerMotionPose* MascotPose(int i, int kind) {
    if (gMascotWears && (kind == gMascotKind || (sLent && kind == gMascotLike + 1))) {
        return &gMascotWear[i];
    }
    return GetPlayerMotionPose__Fii(i, kind == gMascotKind ? gMascotLike + 1 : kind);
}

// How much lower or higher a body is in some poses.
extern "C" f32 MascotPoseOffset(AppearanceCCreature* self) {
    int kind = self->mKind;
    if (sExchanged && kind == gMascotKind) {
        self->mKind = gMascotLike + 1;
    }
    f32 offset = PoseOffset__19AppearanceCCreatureCFv(self);
    self->mKind = kind;
    return offset;
}

// The bedroom's script asks which figure is picked, and may give the number back.
static u8 sTold;

extern "C" int MascotModeSlot() {
    sTold = gPickedFigure == NEW_FIGURE;
    return sTold ? gMascotLike : ModeSlot__Fv();
}

extern "C" void MascotSetModeSlot(int slot) {
    if (sTold && slot == gMascotLike) {
        gPickedFigure = NEW_FIGURE;
        return;
    }
    SetModeSlot__Fi(slot);
}

extern "C" void MascotOpenAdventure() {
    if (gPickedFigure != NEW_FIGURE) {
        OpenMenuC__Fv();
        return;
    }
    gPickedFigure = gMascotLike;
    OpenMenuC__Fv();
    gPickedFigure = NEW_FIGURE;
}

extern "C" void MascotOpenNetwork() {
    if (gPickedFigure != NEW_FIGURE) {
        OpenMenuE__Fv();
        return;
    }
    gPickedFigure = gMascotLike;
    OpenMenuE__Fv();
    gPickedFigure = NEW_FIGURE;
}
