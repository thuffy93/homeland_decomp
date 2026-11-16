#ifndef GAME_TASKMANAGER_H
#define GAME_TASKMANAGER_H

#include "types.h"

// Base for the per-frame task lists. Data is declared before the virtuals,
// so the vtable pointer lands at 0xC.
class TaskManager {
public:
    /* 0x0 */ u8 unk0[0xC];
    /* 0xC */ // vtable

    // Sets every entry's state (+0xC of each 0x10-byte entry) to 2.
    void MarkAllEntries();
    virtual void Run();
};

class CTaskProcessManager : public TaskManager {
public:
    void SetupGameTasks();
    void SetupResetTasks(); // registers tasks 0xF and 0x11
};

class CTaskDrawManager : public TaskManager {
public:
    void SetupGameTasks();
    void SetupResetTasks();
};

extern CTaskProcessManager gTaskProcessManager;
extern CTaskDrawManager gTaskDrawManager;

#endif
