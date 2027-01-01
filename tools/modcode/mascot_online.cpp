// A mascot of our own in play over a network: added to client.rel, which draws the world, and
// to server.rel, which the host runs, by tools/mascot.py. mascot.cpp has the rest of it.
//
// The story's companions are only in alone.rel's story, so here the rows of the one whose
// creature kind the mascot has are simply written over.
#include "game/CCreature.h"
#include "game/PlayerMotionPose.h"

extern "C" {
extern const int gMascotKind;
extern const int gMascotLike;
}

#ifdef MODULE_CLIENT
#define NEW_FIGURE 15 // as in mascot.cpp

// Modules behind the contents of one of the disc's files.
struct Tail {
    int mFile;
    u32 mOffset;
    u32 mSize;
};

typedef void (*ReplyCallback)(void* ctx, void* reply);

extern "C" {
extern const Tail gMascotTail;    // the pack that stays loaded
extern const int gMascotWears;    // whether it has places of its own for the dresser's accessories
extern const PlayerMotionPose gMascotWear[60];

// what the calls and the tables had
void LoadStaticModelPack(int file, int b, void* data);
void LoadModelPack__FPvUli(void* pack, u32 size, int mode);
const PlayerMotionPose* GetPlayerMotionPose__Fii(int i, int kind);
f32 PoseOffset__19AppearanceCCreatureCFv(AppearanceCCreature* self);
void EnterWorld__17CModeStateWorldInFv(void* self);
void EnterWorld__9CSocketPSFPvPFPvPv_vlPvilPv(void* self, void* ctx, ReplyCallback cb, s32 account, void* name,
                                              int kind, s32 world, void* password);

// main.dol
void StoreSystemSave(void (*cb)(int result));
extern int gPickedFigure;
extern u8 gJoinedWorld[];
}

static ReplyCallback sReply; // while the host is asked to let the mascot in
static u8 sEntering;

// A pack of the models that stay loaded.
extern "C" void MascotPack(int file, int b, void* data) {
    if (file == gMascotTail.mFile) {
        LoadModelPack__FPvUli((u8*)data + gMascotTail.mOffset, gMascotTail.mSize, 0);
    }
    LoadStaticModelPack(file, b, data);
}

// The original's code stops at a figure it doesn't know, so while it runs it is told of the
// one the mascot is like.
extern "C" void MascotEnterWorld(void* self) {
    if (gPickedFigure != NEW_FIGURE) {
        EnterWorld__17CModeStateWorldInFv(self);
        return;
    }
    gPickedFigure = gMascotLike;
    sEntering = 1;
    EnterWorld__17CModeStateWorldInFv(self);
    sEntering = 0;
    gPickedFigure = NEW_FIGURE;
}

// The host's answer, when the system save gets the world and who is away in it.
static void MascotReply(void* ctx, void* reply) {
    gPickedFigure = gMascotLike;
    sReply(ctx, reply);
    sReply = 0;
    gPickedFigure = NEW_FIGURE;
    if (gJoinedWorld[0x2E] == gMascotLike) { // without MascotStoreSave, if the host knew the player
        gJoinedWorld[0x2E] = NEW_FIGURE;
    }
}

extern "C" void MascotStoreSave(void (*cb)(int result)) {
    if (sReply && gJoinedWorld[0x2E] == gMascotLike) {
        gJoinedWorld[0x2E] = NEW_FIGURE;
    }
    StoreSystemSave(cb);
}

extern "C" void MascotSendEnter(void* self, void* ctx, ReplyCallback cb, s32 account, void* name, int kind,
                                s32 world, void* password) {
    if (sEntering) {
        sReply = cb;
        cb = MascotReply;
        kind = gMascotKind;
    }
    EnterWorld__9CSocketPSFPvPFPvPv_vlPvilPv(self, ctx, cb, account, name, kind, world, password);
}

// The place of an accessory (tools/modcode/dresser.cpp has this if the dresser has more).
extern "C" const PlayerMotionPose* MascotPose(int i, int kind) {
    if (kind == gMascotKind) {
        if (gMascotWears) {
            return &gMascotWear[i];
        }
        kind = gMascotLike + 1;
    }
    return GetPlayerMotionPose__Fii(i, kind);
}

// How much lower or higher a body is in some poses.
extern "C" f32 MascotPoseOffset(AppearanceCCreature* self) {
    int kind = self->mKind;
    if (kind == gMascotKind) {
        self->mKind = gMascotLike + 1;
    }
    f32 offset = PoseOffset__19AppearanceCCreatureCFv(self);
    self->mKind = kind;
    return offset;
}
#endif

#ifdef MODULE_SERVER
struct SavedPlayer { // SaveEntry of SaveLoad14A8CC.cpp
    u16* mPlayer; // its id, its kind, ..
};

extern "C" {
u8 ReadAccountPlayer__FP9SaveEntryP9mpsStream(SavedPlayer* entry, void* stream);
void VA0__7SPlayerFv(void* player);
}

// The stats of a saved world's player, worked out again as in mascot.cpp.
extern "C" u8 MascotRead(SavedPlayer* entry, void* stream) {
    u8 ok = ReadAccountPlayer__FP9SaveEntryP9mpsStream(entry, stream);
    if (ok && entry->mPlayer[1] == gMascotKind) {
        VA0__7SPlayerFv(entry->mPlayer);
    }
    return ok;
}
#endif
