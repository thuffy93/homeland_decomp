// Per-frame draw task list. Shared by all four RELs; each
// src/<module>/<class>.cpp includes this file.
#include "game/TaskManager.h"

#if defined(MODULE_START)
extern "C" {
void DrawPickedCharLabel(void);
void DrawMovieFrame(void);
void DrawFramesBelowMenus(void);
void DrawFramesAboveMenus(void);
void fn_8000D818(void);
void fn_8001C254(void);
void fn_8002CBF4(void);
void DrawTextureOverlay(void);
void fn_80030BE0(void);
void fn_80037E6C(void);
void fn_800390B0(void);
}
#define TASK_COUNT 11

static TaskEntry sEntries[TASK_COUNT] = {
    {(void*)DrawTextureOverlay, NULL, 0x64, 2},
    {(void*)DrawMovieFrame, NULL, 0x6E, 2},
    {(void*)fn_800390B0, NULL, 0x96, 2},
    {(void*)fn_80037E6C, NULL, 0xAA, 2},
    {(void*)DrawPickedCharLabel, NULL, 0xAC, 2},
    {(void*)fn_8001C254, NULL, 0xDC, 2},
    {(void*)DrawFramesBelowMenus, NULL, 0xD2, 2},
    {(void*)fn_80030BE0, NULL, 0xE6, 2},
    {(void*)fn_8002CBF4, NULL, 0xF0, 2},
    {(void*)DrawFramesAboveMenus, NULL, 0xF1, 2},
    {(void*)fn_8000D818, NULL, 0xF2, 2},
};
#elif defined(MODULE_ALONE)
void DrawNames(); // the names over the creatures (CMyPlayer.cpp)
extern "C" {
void DrawSpots(void);
void DrawPlayersGauges(void);
void fn_2_762D0(void);
void DrawNearbyFloatText(void);
void FigureDrawBackdrop(void);
void FigureDrawLabelsTask(void);
void DrawAccessoryBackdrop(void);
void DrawAccessoryScreenTask(void);
void AloneNetDrawStatus(void);
void fn_2_95A4(void);
void fn_2_9DF08(void);
void DrawFramesBelowMenus(void);
void DrawFramesAboveMenus(void);
void fn_8000D818(void);
void fn_8001C254(void);
void fn_8002CBF4(void);
void fn_80030B20(void);
void fn_80030B80(void);
void fn_80030BE0(void);
void DrawMessageLog(void);
void fn_80037E6C(void);
void fn_800390B0(void);
void DrawTakeBackBalloon(void*);
extern u8 lbl_2_bss_6F0C[];
extern u8 lbl_2_data_1B05C;
}
#define UNK_DRAW_TASK_FN DrawTakeBackBalloon
#define UNK_DRAW_TASK_OBJ lbl_2_bss_6F0C
#define DRAW_SETUP_FLAG lbl_2_data_1B05C
static void UnkDrawTask();
#define TASK_COUNT 24

static TaskEntry sEntries[TASK_COUNT] = {
    {(void*)fn_800390B0, NULL, 0x96, 2},
    {(void*)fn_2_9DF08, NULL, 0xA0, 2},
    {(void*)FigureDrawBackdrop, NULL, 0xA1, 2},
    {(void*)DrawAccessoryBackdrop, NULL, 0xA1, 2},
    {(void*)fn_80037E6C, NULL, 0xAA, 2},
    {(void*)DrawSpots, NULL, 0xB6, 2},
    {(void*)fn_2_95A4, NULL, 0xC0, 2},
    {(void*)DrawNearbyFloatText, NULL, 0xBE, 2},
    {(void*)DrawNames, NULL, 0xC3, 2},
    {(void*)DrawPlayersGauges, NULL, 0xBD, 2},
    {(void*)FigureDrawLabelsTask, NULL, 0xC9, 2},
    {(void*)DrawAccessoryScreenTask, NULL, 0xC9, 2},
    {(void*)fn_8001C254, NULL, 0xDC, 2},
    {(void*)UnkDrawTask, NULL, 0xCD, 2},
    {(void*)DrawFramesBelowMenus, NULL, 0xD2, 2},
    {(void*)AloneNetDrawStatus, NULL, 0xD7, 2},
    {(void*)fn_80030B20, NULL, 0xB9, 2},
    {(void*)fn_80030B80, NULL, 0xC8, 2},
    {(void*)fn_80030BE0, NULL, 0xE6, 2},
    {(void*)DrawMessageLog, NULL, 0xEF, 2},
    {(void*)fn_2_762D0, NULL, 0xEF, 2},
    {(void*)fn_8002CBF4, NULL, 0xF0, 2},
    {(void*)DrawFramesAboveMenus, NULL, 0xF1, 2},
    {(void*)fn_8000D818, NULL, 0xF2, 2},
};
#elif defined(MODULE_CLIENT)
void DrawNames(); // the names over the creatures (CMyPlayer.cpp)
extern "C" {
void DrawPlayersGauges(void);
void fn_3_5A678(void);
void DrawNearbyFloatText(void);
void fn_3_74964(void);
void fn_3_82018(void);
void DrawSpots(void);
void fn_3_A328(void);
void DrawFramesBelowMenus(void);
void DrawFramesAboveMenus(void);
void fn_8000D818(void);
void fn_8001C254(void);
void fn_8002CBF4(void);
void fn_80030B20(void);
void fn_80030B80(void);
void fn_80030BE0(void);
void DrawMessageLog(void);
void fn_80037E6C(void);
void fn_800390B0(void);
void DrawTakeBackBalloon(void*);
extern u8 lbl_3_bss_5C12C[];
extern u8 lbl_3_data_1452C;
}
#define UNK_DRAW_TASK_FN DrawTakeBackBalloon
#define UNK_DRAW_TASK_OBJ lbl_3_bss_5C12C
#define DRAW_SETUP_FLAG lbl_3_data_1452C
static void UnkDrawTask();
#define TASK_COUNT 20

static TaskEntry sEntries[TASK_COUNT] = {
    {(void*)fn_800390B0, NULL, 0x96, 2},
    {(void*)fn_3_82018, NULL, 0xA0, 2},
    {(void*)fn_80037E6C, NULL, 0xAA, 2},
    {(void*)DrawSpots, NULL, 0xB6, 2},
    {(void*)fn_3_A328, NULL, 0xC0, 2},
    {(void*)DrawNearbyFloatText, NULL, 0xBE, 2},
    {(void*)DrawNames, NULL, 0xC3, 2},
    {(void*)DrawPlayersGauges, NULL, 0xBD, 2},
    {(void*)fn_8001C254, NULL, 0xDC, 2},
    {(void*)UnkDrawTask, NULL, 0xCD, 2},
    {(void*)DrawFramesBelowMenus, NULL, 0xD2, 2},
    {(void*)fn_3_74964, NULL, 0xD7, 2},
    {(void*)fn_80030B20, NULL, 0xB9, 2},
    {(void*)fn_80030B80, NULL, 0xC8, 2},
    {(void*)fn_80030BE0, NULL, 0xE6, 2},
    {(void*)DrawMessageLog, NULL, 0xEF, 2},
    {(void*)fn_3_5A678, NULL, 0xEF, 2},
    {(void*)fn_8002CBF4, NULL, 0xF0, 2},
    {(void*)DrawFramesAboveMenus, NULL, 0xF1, 2},
    {(void*)fn_8000D818, NULL, 0xF2, 2},
};
#elif defined(MODULE_SERVER)
extern "C" {
void fn_4_6A18C(void);
void fn_4_A49F0(void);
void DrawFramesBelowMenus(void);
void DrawFramesAboveMenus(void);
void fn_8000D818(void);
void fn_8001C254(void);
void fn_8002CBF4(void);
void fn_80030BE0(void);
}
#define TASK_COUNT 8

static TaskEntry sEntries[TASK_COUNT] = {
    {(void*)fn_4_A49F0, NULL, 0x96, 2},
    {(void*)fn_4_6A18C, NULL, 0xA0, 2},
    {(void*)fn_8001C254, NULL, 0xB4, 2},
    {(void*)DrawFramesBelowMenus, NULL, 0xAA, 2},
    {(void*)fn_80030BE0, NULL, 0xBE, 2},
    {(void*)fn_8002CBF4, NULL, 0xC8, 2},
    {(void*)DrawFramesAboveMenus, NULL, 0xD2, 2},
    {(void*)fn_8000D818, NULL, 0xDC, 2},
};
#endif

TASK_DRAW_MANAGER gTaskDrawManager;
static TaskEntry* sRunOrder[TASK_COUNT];

#if defined(MODULE_ALONE) || defined(MODULE_CLIENT)
static void UnkDrawTask() {
    UNK_DRAW_TASK_FN(UNK_DRAW_TASK_OBJ);
}
#endif

void TASK_DRAW_MANAGER::Setup() {
    Init(sEntries, TASK_COUNT, sRunOrder);
#if defined(MODULE_ALONE) || defined(MODULE_CLIENT)
    DRAW_SETUP_FLAG = 1;
#endif
}

void TASK_DRAW_MANAGER::SetupGameTasks() {
#if defined(MODULE_START)
    SetState(6, 1);
    SetState(9, 1);
    SetState(5, 1);
    SetState(7, 1);
    SetState(10, 1);
#elif defined(MODULE_ALONE)
    SetState(14, 1);
    SetState(22, 1);
    SetState(12, 1);
    SetState(16, 1);
    SetState(17, 1);
    SetState(18, 1);
    SetState(23, 1);
#elif defined(MODULE_CLIENT)
    SetState(10, 1);
    SetState(18, 1);
    SetState(8, 1);
    SetState(12, 1);
    SetState(13, 1);
    SetState(14, 1);
    SetState(19, 1);
#elif defined(MODULE_SERVER)
    SetState(2, 1);
    SetState(3, 1);
    SetState(6, 1);
    SetState(4, 1);
    SetState(7, 1);
#endif
}

void TASK_DRAW_MANAGER::SetupResetTasks() {
#if defined(MODULE_START)
    SetState(7, 1);
    SetState(10, 1);
#elif defined(MODULE_ALONE)
    SetState(18, 1);
    SetState(23, 1);
#elif defined(MODULE_CLIENT)
    SetState(14, 1);
    SetState(19, 1);
#elif defined(MODULE_SERVER)
    SetState(4, 1);
    SetState(7, 1);
#endif
}

extern "C" {
extern s8 lbl_804D7D60;
void ApplyClearColor(u8);
void fn_80030BE0(void);
}

void TASK_DRAW_MANAGER::Execute() {
#if !defined(MODULE_START)
    ApplyClearColor(lbl_804D7D60 != 0);
#endif
    if (lbl_804D7D60) {
        fn_80030BE0();
    } else {
        TaskManager::Execute();
    }
}
