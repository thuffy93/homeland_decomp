// God-system script helpers (server GodScript131B6C; alone GodScript131B6C keeps
// the same functions as empty stubs): acting flags in the acting list,
// 0x146 god flag bits (set/cleared through the acting list's transport,
// which starts or stops the god's event), and two option bits. Callees
// keep their address names. Names are placeholders.
#include "types.h"
#include "game/common.h"
#ifdef MODULE_SERVER
#include "game/GodState.h"
#endif

#define HANG() while (true) {}

#ifdef MODULE_SERVER
// The god event an id starts (vtable at +4; slot 0x8 is its deleting
// destructor).
extern "C" {
void AddClearPoints(void);
void QueueSound(int screen, int a, int b, int c, int d, int e);
}
extern u8 sMarked[]; // the god flag bits (SZoneManager.cpp)
extern s32 gClearPoints;
extern u8 gSavedPlayerName[];
extern u8 gGodMapOverlayFlags;

#define GOD_FLAG_MAX 0x146
#endif

u8 IsActing(int id) {
#ifdef MODULE_SERVER
    return gActingList.mHandler.HasFlag(id);
#else
    return 0;
#endif
}

void SetActing(int id) {
#ifdef MODULE_SERVER
    gActingList.mHandler.ClearFlag(id);
#endif
}

void ClearGodFlag(int id) {
#ifdef MODULE_SERVER
    s16 i = id;
    if ((u32)i >= GOD_FLAG_MAX) {
        HANG();
    }
    sMarked[(u32)i >> 3] &= ~(1 << (i & 7));
    if (((GodState*)gActingList.mHandler.mState)->GetId() == 1) {
        GodAreaTile* tile = FindMapTile(id);
        if (tile != 0) {
            RemoveLines(tile);
            delete tile;
        }
    }
#endif
}

void SetGodFlag(int id) {
#ifdef MODULE_SERVER
    s16 i = id;
    if ((u32)i >= GOD_FLAG_MAX) {
        HANG();
    }
    sMarked[(u32)i >> 3] |= 1 << (i & 7);
    GodAreaTile* tile;
    if (((GodState*)gActingList.mHandler.mState)->GetId() == 1 && (tile = ShowMapTile(id)) != 0) {
        AddLines(tile);
    }
#endif
}

int ActingQuery(int a) {
#ifdef MODULE_SERVER
    return gActingList.mHandler.AddPoints(a);
#else
    return 0;
#endif
}

int GodValue() {
#ifdef MODULE_SERVER
    AddClearPoints();
    return gClearPoints;
#else
    return 0;
#endif
}

const char* GodText() {
#ifdef MODULE_SERVER
    return (const char*)gSavedPlayerName;
#else
    return 0;
#endif
}

void GodScreen(int screen) {
#ifdef MODULE_SERVER
    QueueSound(screen, 0x64, 0x40, 0, 0, 0);
#endif
}

void GodScreenWith(int screen, int a) {
#ifdef MODULE_SERVER
    QueueSound(screen, 0x64, 0x40, a, 0, 1);
#endif
}

void SetGodOption(u8 which, int on) {
#ifdef MODULE_SERVER
    if (which >= 2) {
        HANG();
    }
    if (on != 0) {
        gGodMapOverlayFlags |= 1 << which;
    } else {
        gGodMapOverlayFlags &= ~(1 << which);
    }
#endif
}
