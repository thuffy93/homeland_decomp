// Per-frame update (process) task list. Shared by all four RELs; each
// src/<module>/<class>.cpp includes this file.
#include "game/TaskManager.h"
#if defined(MODULE_CLIENT) || defined(MODULE_ALONE)
#include "game/CCreature.h" // AppearanceCCreature::UpdateAll
#endif

#if defined(MODULE_START)
extern "C" {
void UpdateMovie(void);
void fn_8000A1A8(void);
void fn_8000D768(void);
void fn_800154E4(void);
void fn_8001C124(void);
void fn_8002A708(void);
void fn_8002CBE4(void);
void fn_80030AB0(void);
void UpdateAnimGroups(void);
void PrepareFrameDraw(void);
}
#define TASK_COUNT 10

static TaskEntry sEntries[TASK_COUNT] = {
    {(void*)UpdateMovie, NULL, 0x64, 2},
    {(void*)fn_8001C124, NULL, 0xD3, 2},
    {(void*)fn_800154E4, NULL, 0xC8, 2},
    {(void*)fn_8000A1A8, NULL, 0xD2, 2},
    {(void*)UpdateAnimGroups, NULL, 0xDC, 2},
    {(void*)PrepareFrameDraw, NULL, 0xEB, 2},
    {(void*)fn_80030AB0, NULL, 0xEF, 2},
    {(void*)fn_8002CBE4, NULL, 0xF0, 2},
    {(void*)fn_8000D768, NULL, 0xF1, 2},
    {(void*)fn_8002A708, NULL, 0xFA, 2},
};
#elif defined(MODULE_ALONE)
extern "C" {
void UpdatePooledObjects(void);
void fn_2_32B34(void);
void UpdateSpots(void);
void UpdateShownGauges(void);
void fn_2_76184(void);
void UpdateAllFloatText(void);
void fn_2_90A0(void);
void UpdateScreenFades(void);
void UpdateMusicPause(void);
void fn_8000A1A8(void);
void fn_8000D768(void);
void fn_800154E4(void);
void fn_8001C124(void);
void fn_8002CBE4(void);
void fn_80030AB0(void);
void UpdateMessageLog(void);
void UpdateAnimGroups(void);
void PrepareFrameDraw(void);
}
#define TASK_COUNT 19

static TaskEntry sEntries[TASK_COUNT] = {
    {(void*)UpdatePooledObjects, NULL, 0xAA, 2},
    {(void*)fn_2_32B34, NULL, 0xAF, 2},
    {(void*)UpdateScreenFades, NULL, 0xB1, 2},
    {(void*)fn_8001C124, NULL, 0xD3, 2},
    {(void*)UpdateSpots, NULL, 0xB9, 2},
    {(void*)UpdateShownGauges, NULL, 0xBA, 2},
    {(void*)fn_2_90A0, NULL, 0xBE, 2},
    {(void*)UpdateAllFloatText, NULL, 0xC0, 2},
    {(void*)UpdateMessageLog, NULL, 0xC2, 2},
    {(void*)fn_2_76184, NULL, 0xC4, 2},
    {(void*)fn_800154E4, NULL, 0xC8, 2},
    {(void*)fn_8000A1A8, NULL, 0xD2, 2},
    {(void*)UpdateAnimGroups, NULL, 0xDC, 2},
    {(void*)AppearanceCCreature::UpdateAll, NULL, 0xE6, 2},
    {(void*)PrepareFrameDraw, NULL, 0xEB, 2},
    {(void*)fn_80030AB0, NULL, 0xEF, 2},
    {(void*)fn_8002CBE4, NULL, 0xF0, 2},
    {(void*)fn_8000D768, NULL, 0xF1, 2},
    {(void*)UpdateMusicPause, NULL, 0xFA, 2},
};
#elif defined(MODULE_CLIENT)
extern "C" {
void UpdateShownGauges(void);
void fn_3_5A52C(void);
void UpdateAllFloatText(void);
void UpdateScreenFades(void);
void UpdateMusicPause(void);
void UpdatePooledObjects(void);
void fn_3_9C834(void);
void fn_3_9E24(void);
void UpdateSpots(void);
void fn_8000A1A8(void);
void fn_8000D768(void);
void fn_800154E4(void);
void fn_8001C124(void);
void fn_8002CBE4(void);
void fn_80030AB0(void);
void UpdateMessageLog(void);
void UpdateAnimGroups(void);
void PrepareFrameDraw(void);
}
#define TASK_COUNT 19

static TaskEntry sEntries[TASK_COUNT] = {
    {(void*)UpdatePooledObjects, NULL, 0xAA, 2},
    {(void*)fn_3_9C834, NULL, 0xAF, 2},
    {(void*)UpdateScreenFades, NULL, 0xB1, 2},
    {(void*)fn_8001C124, NULL, 0xD3, 2},
    {(void*)UpdateSpots, NULL, 0xB9, 2},
    {(void*)UpdateShownGauges, NULL, 0xBA, 2},
    {(void*)fn_3_9E24, NULL, 0xBE, 2},
    {(void*)UpdateAllFloatText, NULL, 0xC0, 2},
    {(void*)UpdateMessageLog, NULL, 0xC2, 2},
    {(void*)fn_3_5A52C, NULL, 0xC4, 2},
    {(void*)fn_800154E4, NULL, 0xC8, 2},
    {(void*)fn_8000A1A8, NULL, 0xD2, 2},
    {(void*)UpdateAnimGroups, NULL, 0xDC, 2},
    {(void*)AppearanceCCreature::UpdateAll, NULL, 0xE6, 2},
    {(void*)PrepareFrameDraw, NULL, 0xEB, 2},
    {(void*)fn_80030AB0, NULL, 0xEF, 2},
    {(void*)fn_8002CBE4, NULL, 0xF0, 2},
    {(void*)fn_8000D768, NULL, 0xF1, 2},
    {(void*)UpdateMusicPause, NULL, 0xFA, 2},
};
#elif defined(MODULE_SERVER)
extern "C" {
void UpdateGodSystemTask(void);
void fn_8000A1A8(void);
void fn_8000D768(void);
void fn_800154E4(void);
void fn_8001C124(void);
void fn_8002CBE4(void);
void fn_80030AB0(void);
}
#define TASK_COUNT 7

static TaskEntry sEntries[TASK_COUNT] = {
    {(void*)UpdateGodSystemTask, NULL, 0xB4, 2},
    {(void*)fn_8001C124, NULL, 0xBE, 2},
    {(void*)fn_8000D768, NULL, 0xDC, 2},
    {(void*)fn_80030AB0, NULL, 0xD3, 2},
    {(void*)fn_800154E4, NULL, 0xC8, 2},
    {(void*)fn_8000A1A8, NULL, 0xD2, 2},
    {(void*)fn_8002CBE4, NULL, 0xD7, 2},
};
#endif

TASK_PROCESS_MANAGER gTaskProcessManager;
static TaskEntry* sRunOrder[TASK_COUNT];

void TASK_PROCESS_MANAGER::Setup() {
    Init(sEntries, TASK_COUNT, sRunOrder);
}

void TASK_PROCESS_MANAGER::SetupGameTasks() {
#if defined(MODULE_START)
    SetState(2, 1);
    SetState(3, 1);
    SetState(1, 1);
    SetState(6, 1);
    SetState(9, 1);
    SetState(8, 1);
#elif defined(MODULE_ALONE)
    SetState(10, 1);
    SetState(11, 1);
    SetState(3, 1);
    SetState(15, 1);
    SetState(17, 1);
#elif defined(MODULE_CLIENT)
    SetState(10, 1);
    SetState(11, 1);
    SetState(3, 1);
    SetState(15, 1);
    SetState(17, 1);
#elif defined(MODULE_SERVER)
    SetState(1, 1);
    SetState(4, 1);
    SetState(5, 1);
    SetState(3, 1);
    SetState(2, 1);
#endif
}

void TASK_PROCESS_MANAGER::SetupResetTasks() {
#if defined(MODULE_START)
    SetState(6, 1);
    SetState(8, 1);
#elif defined(MODULE_ALONE)
    SetState(15, 1);
    SetState(17, 1);
#elif defined(MODULE_CLIENT)
    SetState(15, 1);
    SetState(17, 1);
#elif defined(MODULE_SERVER)
    SetState(2, 1);
#endif
}

