// Per-frame update (process) task list. Shared by alone and client; each
// src/<module>/CTaskProcessManager.cpp includes this file.
#include "game/TaskManager.h"

#if defined(MODULE_ALONE)
extern "C" {
void fn_2_256C4(void);
void fn_2_2A1CC(void);
void fn_2_32B34(void);
void fn_2_34950(void);
void fn_2_74CB0(void);
void fn_2_76184(void);
void fn_2_8AB08(void);
void fn_2_90A0(void);
void fn_2_9DFDC(void);
void fn_2_9FC40(void);
void fn_8000A1A8(void);
void fn_8000D768(void);
void fn_800154E4(void);
void fn_8001C124(void);
void fn_8002CBE4(void);
void fn_80030AB0(void);
void fn_80031A0C(void);
void fn_800375F4(void);
void fn_800376C0(void);
}
#define TASK_COUNT 19

static TaskEntry sEntries[TASK_COUNT] = {
    {(void*)fn_2_2A1CC, NULL, 0xAA, 2},
    {(void*)fn_2_32B34, NULL, 0xAF, 2},
    {(void*)fn_2_9DFDC, NULL, 0xB1, 2},
    {(void*)fn_8001C124, NULL, 0xD3, 2},
    {(void*)fn_2_34950, NULL, 0xB9, 2},
    {(void*)fn_2_74CB0, NULL, 0xBA, 2},
    {(void*)fn_2_90A0, NULL, 0xBE, 2},
    {(void*)fn_2_8AB08, NULL, 0xC0, 2},
    {(void*)fn_80031A0C, NULL, 0xC2, 2},
    {(void*)fn_2_76184, NULL, 0xC4, 2},
    {(void*)fn_800154E4, NULL, 0xC8, 2},
    {(void*)fn_8000A1A8, NULL, 0xD2, 2},
    {(void*)fn_800375F4, NULL, 0xDC, 2},
    {(void*)fn_2_256C4, NULL, 0xE6, 2},
    {(void*)fn_800376C0, NULL, 0xEB, 2},
    {(void*)fn_80030AB0, NULL, 0xEF, 2},
    {(void*)fn_8002CBE4, NULL, 0xF0, 2},
    {(void*)fn_8000D768, NULL, 0xF1, 2},
    {(void*)fn_2_9FC40, NULL, 0xFA, 2},
};
#elif defined(MODULE_CLIENT)
extern "C" {
void fn_3_59058(void);
void fn_3_5A52C(void);
void fn_3_73EF0(void);
void fn_3_820EC(void);
void fn_3_8418C(void);
void fn_3_8F4A8(void);
void fn_3_93EDC(void);
void fn_3_9C834(void);
void fn_3_9E24(void);
void fn_3_9E650(void);
void fn_8000A1A8(void);
void fn_8000D768(void);
void fn_800154E4(void);
void fn_8001C124(void);
void fn_8002CBE4(void);
void fn_80030AB0(void);
void fn_80031A0C(void);
void fn_800375F4(void);
void fn_800376C0(void);
}
#define TASK_COUNT 19

static TaskEntry sEntries[TASK_COUNT] = {
    {(void*)fn_3_93EDC, NULL, 0xAA, 2},
    {(void*)fn_3_9C834, NULL, 0xAF, 2},
    {(void*)fn_3_820EC, NULL, 0xB1, 2},
    {(void*)fn_8001C124, NULL, 0xD3, 2},
    {(void*)fn_3_9E650, NULL, 0xB9, 2},
    {(void*)fn_3_59058, NULL, 0xBA, 2},
    {(void*)fn_3_9E24, NULL, 0xBE, 2},
    {(void*)fn_3_73EF0, NULL, 0xC0, 2},
    {(void*)fn_80031A0C, NULL, 0xC2, 2},
    {(void*)fn_3_5A52C, NULL, 0xC4, 2},
    {(void*)fn_800154E4, NULL, 0xC8, 2},
    {(void*)fn_8000A1A8, NULL, 0xD2, 2},
    {(void*)fn_800375F4, NULL, 0xDC, 2},
    {(void*)fn_3_8F4A8, NULL, 0xE6, 2},
    {(void*)fn_800376C0, NULL, 0xEB, 2},
    {(void*)fn_80030AB0, NULL, 0xEF, 2},
    {(void*)fn_8002CBE4, NULL, 0xF0, 2},
    {(void*)fn_8000D768, NULL, 0xF1, 2},
    {(void*)fn_3_8418C, NULL, 0xFA, 2},
};
#endif

CTaskProcessManager gTaskProcessManager;
static TaskEntry* sRunOrder[TASK_COUNT];

void CTaskProcessManager::Setup() {
    Init(sEntries, TASK_COUNT, sRunOrder);
}

void CTaskProcessManager::SetupGameTasks() {
    SetState(10, 1);
    SetState(11, 1);
    SetState(3, 1);
    SetState(15, 1);
    SetState(17, 1);
}

void CTaskProcessManager::SetupResetTasks() {
    SetState(15, 1);
    SetState(17, 1);
}
