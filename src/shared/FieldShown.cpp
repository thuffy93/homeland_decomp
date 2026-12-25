// Hides the field while the local player is in a menu view (client
// CellArray.cpp / alone CellArray.cpp, named by dtk after the
// TCellArray<Particle> RTTI the original emits here): the field is drawn
// unless the player's shown condition is 6, its input mode is 13 or it is
// in the fourth step or later of an action. On a change the field and the
// background colour are switched. Names are placeholders.
// (TCellArray<Particle>'s RTTI and vtable, once split here, are ParticleSystem's.)
#include "types.h"
#include "game/common.h"
#include "game/Camera.h"
#include "game/StateCCP.h"

#define HANG() while (true) {}

#ifdef MODULE_ALONE
#endif

struct GXColor {
    u8 r, g, b, a;
};

extern "C" {
void SetClearColor(const GXColor* color); // the background colour
void SetParticlesShown(u8 on);
}
extern CCreature* gLocalPlayer;
void FieldSetVisible(CameraField* f, u8 on);

#define CAMERA ((u8*)&gCamera)

static inline u8 IsMenuMode(CControllablePlayer* p) {
    u8 menu = p->GetInputMode() == 13;
    return menu;
}

static inline void SetBackground(GXColor c) {
    SetClearColor(&c);
}

static u8 sShown = 1;
// Switch even if nothing changed: a global, as CModeGame sets it on entry.
#ifdef MODULE_ALONE
#define sFirst gForceFieldSwitch
#else
#define sFirst gForceFieldSwitch
#endif
u8 sFirst = 1;

// Whether the field shows: not in a menu view, nor late in an action.
static inline u8 FieldVisible(u8 inMenu, CMyPlayer* pl) {
    u8 shown = 0;
    if (!inMenu) {
        u8 busy = 0;
        if (pl->mBindViewActive && pl->mBindViewFrame >= 4) {
            busy = 1;
        }
        if (!busy) {
            shown = 1;
        }
    }
    return shown;
}

void UpdateFieldShown() {
    CControllablePlayer* p = (CControllablePlayer*)gLocalPlayer;
    CMyPlayer* pl = (CMyPlayer*)p;
    if (p == 0) {
        HANG();
    }
    u8 inMenu = 1;
    if (((u8*)p)[0x308] != 6 && !IsMenuMode(p)) {
        inMenu = 0;
    }
    u8 shown = FieldVisible(inMenu, pl);
    if (sFirst || sShown != shown) {
        if (shown) {
            FieldSetVisible(gCamera.GetField(), 1);
            SetBackground(*(GXColor*)(CAMERA + CAM_OFS(0x200)));
            SetParticlesShown(1);
        } else {
            GXColor black = {0, 0, 0, 0xFF};
            SetClearColor(&black);
            FieldSetVisible(gCamera.GetField(), 0);
            SetParticlesShown(0);
        }
    }
    sShown = shown;
    sFirst = 0;
}
