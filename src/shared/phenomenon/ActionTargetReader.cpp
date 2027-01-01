// Reads a list of action targets from a message (client and alone; in alone
// this unit also has ActionTargetList::Add and ActionTarget::operator=).
#include "game/StateCC.h"
#include "game/ManualMsgRecver.h"
#include "game/main/mpsStream.h"

// The action targets in a buffer of a given size.
class ActionTargetReader {
public:
    ActionTargetReader(void* buf, u32 size);
    u8 Next(ActionTarget* target);

    /* 0x00 */ MemReader mReader;
    /* 0x10 */ u32 mSize;
};

ActionTargetReader::ActionTargetReader(void* buf, u32 size) : mReader(buf, -1), mSize(size) {}

u8 ActionTargetReader::Next(ActionTarget* target) {
    if ((u32)(mReader.mCursor - mReader.mBase) >= mSize) {
        return 0;
    }
    target->Read((mpsStream*)&mReader);
    return 1;
}

// Reads the targets into the list, which already holds their count.
u32 ReadActionTargets(ActionTargetList* list, void* buf, u32 size) {
    ActionTarget target;
    u32 count = 0;
    ActionTargetReader reader(buf, size);
    while (reader.Next(&target)) {
        list->Add(target);
        count++;
    }
    if (count > 30) {
        HANG();
    }
    if (count != list->mCount) {
        HANG();
    }
    return count;
}

#ifdef MODULE_ALONE
#include "shared/phenomenon/ActionTargetCopy.inc"
#endif
