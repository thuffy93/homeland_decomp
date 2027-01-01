// Per-frame task lists. Shared by all four RELs; each
// src/<module>/TaskManager.cpp includes this file.
#include "game/TaskManager.h"

void TaskManager::Init(TaskEntry* entries, u8 count, TaskEntry** runOrder) {
    mCount = count;
    mEntries = entries;
    mRunOrder = runOrder;
    MarkAllEntries();
    Sort();
}

void TaskManager::SetState(u8 index, int state) {
    TaskEntry* entry = &mEntries[index];
    if (entry->state == 0) {
        while (true) {}
    }
    entry->state = state;
    Sort();
}

void TaskManager::MarkAllEntries() {
    for (int i = 0; i < mCount; i++) {
        mEntries[i].state = 2;
    }
}

void TaskManager::Execute() {
    for (int i = 0; i < mCount; i++) {
        TaskEntry* entry = mRunOrder[i];
        if (entry == NULL) {
            break;
        }
        if (entry->ctx == NULL) {
            ((void (*)())entry->func)();
        } else {
            ((void (*)(void*))entry->func)(entry->ctx);
        }
    }
}

void TaskManager::Sort() {
    TaskEntry* entry;
    int priority;
    int i;
    int n = 0;
    int j;
    for (priority = 0; priority < 0x100; priority++) {
        for (i = 0; i < mCount; i++) {
            entry = &mEntries[i];
            if (entry->state == 1 && priority == entry->priority) {
                mRunOrder[n++] = entry;
            }
        }
    }
    for (j = n; j < mCount; j++) {
        mRunOrder[j] = NULL;
    }
}
