// The play mode's set-up and tear-down (client and alone): the system,
// sound and network parts, the creatures, items, models and task managers
// started in order and stopped again. Placeholder names.
// NONMATCHING: draft.
#include "types.h"
#ifdef MODULE_ALONE
#include "alone/unk_05CA5C.h"
#endif
#include "game/CCreature.h"
#include "game/TaskManager.h"
#include "game/RelFrame.h"
#include "game/common.h"

extern "C" {
void InitDraw2D();
void fn_8000C980(int a);
void fn_80029564();
void fn_80028CE0(u8 a);
void fn_80028DB4(u8 a);
void InitRenderer(u32 size, int count);
void fn_80006C14();
void fn_80029764();
void fn_80029400();
void fn_80029594();
void fn_80036DA8(int id);
void fn_80036ACC();
void fn_80036EAC(int a);
void SetScreenFade(f32 a);
void fn_80030938();
int fn_80021388(void* settings);
void fn_8000ADF0(int message, TextColor* color, int size);
void fn_3_74310(); // the network start task (CNetStartupTask.cpp)
void fn_3_74360();
u8 fn_3_746C8();
void fn_3_7FD90(); // unk_07FD90.cpp
void fn_3_80260();
void fn_3_81FD0();
void fn_3_82588(); // CZone.cpp
void fn_3_83008(); // unk_083008.cpp
void fn_3_8381C(); // unk_08381C.cpp
void fn_3_83878();
void CreateItemPool(); // the item manager (unk_05B558.cpp)
void DestroyItemPool();
void CreateSpotSystem(); // unk_09E530.cpp
void DestroySpotSystem();
void FinishShrinkingSpots();
void FreeStaticPack(); // CStaticDiscLoader.cpp
void PooledObjectsOnLeave(); // unk_093C34.cpp
extern int lbl_804D6FB8;
extern u8 lbl_804D6E00;
extern u8 lbl_804D6E01;
extern int lbl_804D6D48;
extern u8 lbl_804D78C2;
extern u8 lbl_8017C848[]; // the network settings (main.dol)
extern TextColor lbl_804D5C8C;
extern int lbl_804D9664;
}
void InitCreatures();
void ReleaseCreatures();
void ClearCreatures(int mode);
void InvalidateCaches();
void EndFrame();
#ifdef MODULE_ALONE
void HostA05E8();
#endif

// A link's state (main.dol). Placeholder names.
struct LinkState {
    /* 0x00 */ s8 mActive;
    /* 0x01 */ u8 unk1[0xF];
    /* 0x10 */ int m10;
    /* 0x14 */ u8 m14;
    /* 0x15 */ u8 unk15[0xF];
    /* 0x24 */ int m24;
    /* 0x28 */ u8 unk28[4];
    /* 0x2C */ s16 m2C;
    /* 0x2E */ u8 m2E;
    /* 0x2F */ s8 m2F;
};
extern LinkState lbl_8017C660;

static inline void ResetLink() {
    LinkState* s = &lbl_8017C660;
    if (s->mActive && s->m2F) {
        s->mActive = 0;
        s->m10 = -1;
        s->m14 = 0;
        s->m24 = 0;
        s->m2C = 0;
        s->m2E = 0xFF;
        s->m2F = 0;
    }
}

#ifndef MODULE_ALONE
// Waits out a network error message before going on.
static inline void WaitNetError(void* settings) {
    if (fn_3_746C8() && fn_80021388(settings) == 1) {
        InvalidateCaches();
        TextColor color = lbl_804D5C8C;
        fn_8000ADF0(lbl_804D9664, &color, 0x14);
        EndFrame();
    }
}
#endif

extern "C" void fn_3_5CA5C() {
    InitDraw2D();
    fn_8000C980(lbl_804D6FB8);
    fn_80029564();
    fn_80028CE0(lbl_804D6E00);
    fn_80028DB4(lbl_804D6E01);
    InitRenderer(0xC00000, 10000);
    fn_3_74310();
    fn_3_7FD90();
    fn_3_82588();
#ifndef MODULE_ALONE
    fn_3_83008();
#endif
    fn_3_8381C();
    lbl_804D78C2 = 0;
    if (lbl_804D6D48 == 11) {
        fn_80006C14();
    }
    InitCreatures();
    CreateItemPool();
    AppearanceCCreature::InitHeaps();
    CreateSpotSystem();
    gTaskProcessManager.Setup();
    gTaskDrawManager.Setup();
}

extern "C" void fn_3_5CB18() {
    ResetLink();
    fn_80029764();
    fn_80029400();
    fn_80029594();
    ReleaseCreatures();
    DestroyItemPool();
    DestroySpotSystem();
    FreeStaticPack();
#ifndef MODULE_ALONE
    void* settings = lbl_8017C848;
    WaitNetError(settings);
#endif
    fn_3_74360();
    fn_80036DA8(0xF7);
    fn_80036DA8(0xF8);
    fn_80036ACC();
    lbl_804D78C2 = 1;
}

extern "C" void fn_3_5CC1C(int mode) {
#ifdef MODULE_ALONE
    if (mode == 1) {
        HostA05E8();
    }
#endif
    ClearCreatures(mode);
    AppearanceCCreature::Sync();
    fn_3_80260();
    fn_80036EAC(5);
    SetScreenFade(0.0f);
    PooledObjectsOnLeave();
    FinishShrinkingSpots();
    fn_80030938();
    fn_3_83878();
}

extern "C" void fn_3_5CC68() {
    ResetLink();
    fn_3_81FD0();
    fn_80029764();
    fn_80029400();
    fn_80029594();
#ifndef MODULE_ALONE
    void* settings = lbl_8017C848;
    WaitNetError(settings);
#endif
    fn_3_74360();
    fn_80036DA8(0xF7);
    fn_80036DA8(0xF8);
    fn_80036ACC();
}
