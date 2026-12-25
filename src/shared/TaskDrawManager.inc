// Per-frame draw task list. Shared by all four RELs; each
// src/<module>/<class>.cpp includes this file.
#include "game/TaskManager.h"

#if defined(MODULE_START)
extern "C" {
void DrawPickedCharLabel(void);
void DrawMovieFrame(void);
void DrawFramesBelowMenus(void);
void DrawFramesAboveMenus(void);
void DrawMessageBox(void);
void DrawOpenKtieEditor(void);
void DrawLoadingScreen(void);
void DrawTextureOverlay(void);
void DrawScreenLayersGroup0(void);
void DrawSubmittedPolygons(void);
void RenderShadowTexture(void);
}
#define TASK_COUNT 11

static TaskEntry sEntries[TASK_COUNT] = {
    {(void*)DrawTextureOverlay, NULL, 0x64, 2},
    {(void*)DrawMovieFrame, NULL, 0x6E, 2},
    {(void*)RenderShadowTexture, NULL, 0x96, 2},
    {(void*)DrawSubmittedPolygons, NULL, 0xAA, 2},
    {(void*)DrawPickedCharLabel, NULL, 0xAC, 2},
    {(void*)DrawOpenKtieEditor, NULL, 0xDC, 2},
    {(void*)DrawFramesBelowMenus, NULL, 0xD2, 2},
    {(void*)DrawScreenLayersGroup0, NULL, 0xE6, 2},
    {(void*)DrawLoadingScreen, NULL, 0xF0, 2},
    {(void*)DrawFramesAboveMenus, NULL, 0xF1, 2},
    {(void*)DrawMessageBox, NULL, 0xF2, 2},
};
#elif defined(MODULE_ALONE)
void DrawNames(); // the names over the creatures (CMyPlayer.cpp)
extern "C" {
void DrawSpots(void);
void DrawPlayersGauges(void);
void DrawZoneBanner(void);
void DrawNearbyFloatText(void);
void FigureDrawBackdrop(void);
void FigureDrawLabelsTask(void);
void DrawAccessoryBackdrop(void);
void DrawAccessoryScreenTask(void);
void AloneNetDrawStatus(void);
void DrawAllBalloons(void);
void DrawLocalBindViewShade(void);
void DrawFramesBelowMenus(void);
void DrawFramesAboveMenus(void);
void DrawMessageBox(void);
void DrawOpenKtieEditor(void);
void DrawLoadingScreen(void);
void DrawScreenLayersGroup1(void);
void DrawScreenLayersGroup2(void);
void DrawScreenLayersGroup0(void);
void DrawMessageLog(void);
void DrawSubmittedPolygons(void);
void RenderShadowTexture(void);
void DrawTakeBackBalloon(void*);
extern u8 gTakeBackBalloon[];
extern u8 gPlayerGaugesShown;
}
#define UNK_DRAW_TASK_FN DrawTakeBackBalloon
#define UNK_DRAW_TASK_OBJ gTakeBackBalloon
#define DRAW_SETUP_FLAG gPlayerGaugesShown
static void UnkDrawTask();
#define TASK_COUNT 24

static TaskEntry sEntries[TASK_COUNT] = {
    {(void*)RenderShadowTexture, NULL, 0x96, 2},
    {(void*)DrawLocalBindViewShade, NULL, 0xA0, 2},
    {(void*)FigureDrawBackdrop, NULL, 0xA1, 2},
    {(void*)DrawAccessoryBackdrop, NULL, 0xA1, 2},
    {(void*)DrawSubmittedPolygons, NULL, 0xAA, 2},
    {(void*)DrawSpots, NULL, 0xB6, 2},
    {(void*)DrawAllBalloons, NULL, 0xC0, 2},
    {(void*)DrawNearbyFloatText, NULL, 0xBE, 2},
    {(void*)DrawNames, NULL, 0xC3, 2},
    {(void*)DrawPlayersGauges, NULL, 0xBD, 2},
    {(void*)FigureDrawLabelsTask, NULL, 0xC9, 2},
    {(void*)DrawAccessoryScreenTask, NULL, 0xC9, 2},
    {(void*)DrawOpenKtieEditor, NULL, 0xDC, 2},
    {(void*)UnkDrawTask, NULL, 0xCD, 2},
    {(void*)DrawFramesBelowMenus, NULL, 0xD2, 2},
    {(void*)AloneNetDrawStatus, NULL, 0xD7, 2},
    {(void*)DrawScreenLayersGroup1, NULL, 0xB9, 2},
    {(void*)DrawScreenLayersGroup2, NULL, 0xC8, 2},
    {(void*)DrawScreenLayersGroup0, NULL, 0xE6, 2},
    {(void*)DrawMessageLog, NULL, 0xEF, 2},
    {(void*)DrawZoneBanner, NULL, 0xEF, 2},
    {(void*)DrawLoadingScreen, NULL, 0xF0, 2},
    {(void*)DrawFramesAboveMenus, NULL, 0xF1, 2},
    {(void*)DrawMessageBox, NULL, 0xF2, 2},
};
#elif defined(MODULE_CLIENT)
void DrawNames(); // the names over the creatures (CMyPlayer.cpp)
extern "C" {
void DrawPlayersGauges(void);
void DrawZoneBanner(void);
void DrawNearbyFloatText(void);
void DrawNetStatusIcon(void);
void DrawLocalBindViewShade(void);
void DrawSpots(void);
void DrawAllBalloons(void);
void DrawFramesBelowMenus(void);
void DrawFramesAboveMenus(void);
void DrawMessageBox(void);
void DrawOpenKtieEditor(void);
void DrawLoadingScreen(void);
void DrawScreenLayersGroup1(void);
void DrawScreenLayersGroup2(void);
void DrawScreenLayersGroup0(void);
void DrawMessageLog(void);
void DrawSubmittedPolygons(void);
void RenderShadowTexture(void);
void DrawTakeBackBalloon(void*);
extern u8 gTakeBackBalloon[];
extern u8 gPlayerGaugesShown;
}
#define UNK_DRAW_TASK_FN DrawTakeBackBalloon
#define UNK_DRAW_TASK_OBJ gTakeBackBalloon
#define DRAW_SETUP_FLAG gPlayerGaugesShown
static void UnkDrawTask();
#define TASK_COUNT 20

static TaskEntry sEntries[TASK_COUNT] = {
    {(void*)RenderShadowTexture, NULL, 0x96, 2},
    {(void*)DrawLocalBindViewShade, NULL, 0xA0, 2},
    {(void*)DrawSubmittedPolygons, NULL, 0xAA, 2},
    {(void*)DrawSpots, NULL, 0xB6, 2},
    {(void*)DrawAllBalloons, NULL, 0xC0, 2},
    {(void*)DrawNearbyFloatText, NULL, 0xBE, 2},
    {(void*)DrawNames, NULL, 0xC3, 2},
    {(void*)DrawPlayersGauges, NULL, 0xBD, 2},
    {(void*)DrawOpenKtieEditor, NULL, 0xDC, 2},
    {(void*)UnkDrawTask, NULL, 0xCD, 2},
    {(void*)DrawFramesBelowMenus, NULL, 0xD2, 2},
    {(void*)DrawNetStatusIcon, NULL, 0xD7, 2},
    {(void*)DrawScreenLayersGroup1, NULL, 0xB9, 2},
    {(void*)DrawScreenLayersGroup2, NULL, 0xC8, 2},
    {(void*)DrawScreenLayersGroup0, NULL, 0xE6, 2},
    {(void*)DrawMessageLog, NULL, 0xEF, 2},
    {(void*)DrawZoneBanner, NULL, 0xEF, 2},
    {(void*)DrawLoadingScreen, NULL, 0xF0, 2},
    {(void*)DrawFramesAboveMenus, NULL, 0xF1, 2},
    {(void*)DrawMessageBox, NULL, 0xF2, 2},
};
#elif defined(MODULE_SERVER)
extern "C" {
void ServerNetDrawStatus(void);
void DrawGodScreen(void);
void DrawFramesBelowMenus(void);
void DrawFramesAboveMenus(void);
void DrawMessageBox(void);
void DrawOpenKtieEditor(void);
void DrawLoadingScreen(void);
void DrawScreenLayersGroup0(void);
}
#define TASK_COUNT 8

static TaskEntry sEntries[TASK_COUNT] = {
    {(void*)DrawGodScreen, NULL, 0x96, 2},
    {(void*)ServerNetDrawStatus, NULL, 0xA0, 2},
    {(void*)DrawOpenKtieEditor, NULL, 0xB4, 2},
    {(void*)DrawFramesBelowMenus, NULL, 0xAA, 2},
    {(void*)DrawScreenLayersGroup0, NULL, 0xBE, 2},
    {(void*)DrawLoadingScreen, NULL, 0xC8, 2},
    {(void*)DrawFramesAboveMenus, NULL, 0xD2, 2},
    {(void*)DrawMessageBox, NULL, 0xDC, 2},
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
extern s8 gSpecialFadeDrawn;
void ApplyClearColor(u8);
void DrawScreenLayersGroup0(void);
}

void TASK_DRAW_MANAGER::Execute() {
#if !defined(MODULE_START)
    ApplyClearColor(gSpecialFadeDrawn != 0);
#endif
    if (gSpecialFadeDrawn) {
        DrawScreenLayersGroup0();
    } else {
        TaskManager::Execute();
    }
}
