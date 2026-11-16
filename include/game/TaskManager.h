#ifndef GAME_TASKMANAGER_H
#define GAME_TASKMANAGER_H

#include "types.h"

// One slot of a task list. Tasks run in ascending priority order.
struct TaskEntry {
    /* 0x0 */ void* func; // void (*)() or void (*)(void* ctx)
    /* 0x4 */ void* ctx;
    /* 0x8 */ u8 priority;
    /* 0xC */ int state; // 0: unused, 1: active, 2: inactive
};

// Base for the per-frame task lists. Data is declared before the virtuals,
// so the vtable pointer lands at 0xC.
class TaskManager {
public:
    /* 0x0 */ TaskEntry* mEntries;
    /* 0x4 */ TaskEntry** mRunOrder; // active entries sorted by priority
    /* 0x8 */ u8 mCount;
    /* 0xC */ // vtable

    void Init(TaskEntry* entries, u8 count, TaskEntry** runOrder);
    void SetState(u8 index, int state);
    TaskManager() {}

    void MarkAllEntries(); // marks every entry inactive
    void Sort();
    virtual void Execute(); // runs the active tasks in priority order
};

// Each module has its own process/draw manager classes.
#if defined(MODULE_START)
#define TASK_PROCESS_MANAGER StartTaskProcessManager
#define TASK_DRAW_MANAGER StartTaskDrawManager
#elif defined(MODULE_SERVER)
#define TASK_PROCESS_MANAGER STaskProcessManager
#define TASK_DRAW_MANAGER STaskDrawManager
#else
#define TASK_PROCESS_MANAGER CTaskProcessManager
#define TASK_DRAW_MANAGER CTaskDrawManager
#endif

class TASK_PROCESS_MANAGER : public TaskManager {
public:
    void Setup();
    void SetupGameTasks();
    void SetupResetTasks();
};

class TASK_DRAW_MANAGER : public TaskManager {
public:
    void Setup();
    void SetupGameTasks();
    void SetupResetTasks();
    virtual void Execute();
};

extern TASK_PROCESS_MANAGER gTaskProcessManager;
extern TASK_DRAW_MANAGER gTaskDrawManager;

#endif
