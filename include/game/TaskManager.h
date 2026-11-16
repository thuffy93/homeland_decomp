#ifndef GAME_TASKMANAGER_H
#define GAME_TASKMANAGER_H

#include "types.h"

// Base for the per-frame task lists. Data is declared before the virtuals,
// so the vtable pointer lands at 0xC.
class TaskManager {
public:
    /* 0x0 */ u8 unk0[0xC];
    /* 0xC */ // vtable

    void fn_2_14B4();
    virtual void Run();
};

class CTaskProcessManager : public TaskManager {
public:
    void fn_2_923BC();
};

class CTaskDrawManager : public TaskManager {
public:
    void fn_2_92170();
};

extern CTaskProcessManager lbl_2_bss_46944;
extern CTaskDrawManager lbl_2_bss_4687C;

#endif
