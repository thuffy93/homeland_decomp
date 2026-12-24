/* AVE-TCP: the buffer allocator, a buddy system over one pool. Blocks are
 * multiples of 32 bytes with a 32-byte header; a level's size is
 * sBlockUnits[level] units, and a block of level l splits into levels l-1
 * and l-2. Six free lists (levels 0-5); the pool starts as level-5 blocks.
 * */
#include "types.h"

int OSDisableInterrupts(void);
int OSRestoreInterrupts(int level);

typedef struct Block {
    /* 0x00 */ s32 mUsed;
    /* 0x04 */ u32 mSize;    /* the size asked for */
    /* 0x08 */ s32 mLevel;
    /* 0x0C */ s32 mSplits;  /* how often this block was split (it's a left half) */
    /* 0x10 */ struct Block* mPrev;
    /* 0x14 */ struct Block* mNext;
    /* 0x18 */ void* mData;
} Block;

typedef struct FreeList {
    Block* mHead;
    Block* mTail;
    u32 unk8;
} FreeList;

typedef struct PoolConfig {
    u8 unk0[0x1C];
    u16 mBlocks; /* level-5 blocks wanted */
} PoolConfig;

#define sFree AvailList
#define sBlockUnits BufSize

#define LIST_REMOVE(b, list)                      \
    {                                             \
        s32 li = (list);                          \
        if ((b)->mPrev) {                         \
            (b)->mPrev->mNext = (b)->mNext;       \
        } else {                                  \
            sFree[li].mHead = (b)->mNext;         \
        }                                         \
        if ((b)->mNext) {                         \
            (b)->mNext->mPrev = (b)->mPrev;       \
        } else {                                  \
            sFree[li].mTail = (b)->mPrev;         \
        }                                         \
    }

#define LIST_APPEND(b, list)                      \
    {                                             \
        s32 li = (list);                          \
        (b)->mNext = 0;                           \
        if (sFree[li].mTail) {                    \
            sFree[li].mTail->mNext = (b);         \
            (b)->mPrev = sFree[li].mTail;         \
        } else {                                  \
            sFree[li].mHead = (b);                \
            (b)->mPrev = 0;                       \
        }                                         \
        sFree[li].mTail = (b);                    \
    }

void div_buffer(Block* b, Block** left, Block** right); static FreeList AvailList[6]; /* by level */
static u32 BlockNum; /* the pool's size in units */
static u8* PacketBuffer; /* the pool */
static u8 BufSize[6] = {3, 8, 0xB, 0x13, 0x1E, 0x31}; /* each level's size in 32-byte units */

/* splits a block */

s32 AT_CheckGCBufferParam(PoolConfig* cfg) {
    u32 n = cfg->mBlocks * sBlockUnits[5];

    if (n < 0x31 || n > 0x3100) {
        return -1;
    }
    return 0;
}



u32 AT_GetGCBufferBuffSize(PoolConfig* cfg) {
    return ((cfg->mBlocks * sBlockUnits[5]) << 5) + 0x20;
}



u8* AT_SetGCBufferBuff(PoolConfig* cfg, u32 base, u32 end) {
    u32 n = cfg->mBlocks * sBlockUnits[5];
    u8* p;

    if (n < 0x31 || n > 0x3100) {
        return 0;
    }
    p = (u8*)((base & ~0x1F) + 0x20);
    if ((u32)p > end) {
        return 0;
    }
    PacketBuffer = p;
    p += n << 5;
    if ((u32)p > end) {
        PacketBuffer = 0;
        return 0;
    }
    BlockNum = n;
    return p;
}


void AT_GC_FreeBuffer(void* data) {
    int level = OSDisableInterrupts();
    Block* b = (Block*)((u8*)data - 0x20);
    Block* buddy;
    s32 unused[4]; /* the original left these: they size the frame */

    for (;;) {
        if (b->mLevel == 5) {
            LIST_APPEND(b, b->mLevel);
            b->mUsed = 0;
            b->mSize = 0;
            OSRestoreInterrupts(level);
            return;
        }
        if (b->mSplits != 0) {
            buddy = (Block*)((u8*)b + (sBlockUnits[b->mLevel] << 5));
            if (buddy->mUsed != 0 || buddy->mLevel != b->mLevel - 1) {
                break;
            }
            LIST_REMOVE(buddy, buddy->mLevel);
            buddy->mUsed = 1;
            b->mLevel++;
            b->mSplits--;
        } else {
            buddy = (Block*)((u8*)b - (sBlockUnits[b->mLevel + 1] << 5));
            if (buddy->mUsed != 0 || buddy->mLevel != b->mLevel + 1) {
                break;
            }
            LIST_REMOVE(buddy, buddy->mLevel);
            buddy->mUsed = 1;
            b = buddy;
            b->mLevel++;
            b->mSplits--;
        }
    }
    LIST_APPEND(b, b->mLevel);
    b->mUsed = 0;
    b->mSize = 0;
    OSRestoreInterrupts(level);
}



void* AT_GC_AllocBuffer(u32 size) {
    Block* left;
    s32 i;
    Block* right;
    s32 l;
    Block* found = 0;
    Block* b;
    int level;

    if (size > 0x600) {
        return 0;
    }
    level = OSDisableInterrupts();
    for (i = 0; i < 6; i++) {
        if (size <= (u32)((sBlockUnits[i] - 1) << 5)) {
            break;
        }
    }
    l = i;
    if (sFree[l].mHead) {
        found = sFree[l].mHead;
    } else {
        for (i = l + 1; i < 6; i++) {
            if (sFree[i].mHead) {
                b = sFree[i].mHead;
                break;
            }
        }
        if (i < 6) {
            if (i == 1) {
                found = b;
            } else {
                for (;;) {
                    div_buffer(b, &left, &right);
                    if (!left || !right) {
                        break;
                    }
                    if (right->mLevel == l) {
                        found = right;
                        break;
                    }
                    if (left->mLevel == l) {
                        found = left;
                        break;
                    }
                    if (right->mLevel != 1) {
                        b = right;
                    } else {
                        b = left;
                    }
                }
            }
        }
    }
    if (found) {
        LIST_REMOVE(found, found->mLevel);
        found->mUsed = 1;
        found->mSize = size;
        OSRestoreInterrupts(level);
        return found->mData;
    }
    OSRestoreInterrupts(level);
    return 0;
}



Block* AT_GC_SeekBufstr(void* data) {
    return (Block*)((u8*)data - 0x20);
}



void AT_GC_BufferTerm(void) {
}



s32 AT_GC_BufferInit(void) {
    u32 i;
    Block* b;
    u32 step;

    if (PacketBuffer == 0 || BlockNum == 0) {
        return -1;
    }
    for (i = 0; i < 6; i++) {
        sFree[i].mHead = 0;
        sFree[i].mTail = 0;
    }
    step = sBlockUnits[5];
    for (i = 0; i < BlockNum; i += step) {
        b = (Block*)(PacketBuffer + (i << 5));
        b->mLevel = 5;
        b->mSplits = 0;
        b->mData = PacketBuffer + ((i + 1) << 5);
        LIST_APPEND(b, b->mLevel);
        b->mUsed = 0;
        b->mSize = 0;
    }
    return 0;
}



void div_buffer(Block* b, Block** left, Block** right) {
    int l = b->mLevel;
    Block* r;

    if (l < 2) {
        *left = 0;
        *right = 0;
        return;
    }
    LIST_REMOVE(b, l);
    b->mUsed = 1;
    b->mLevel = l - 1;
    b->mSplits++;
    LIST_APPEND(b, b->mLevel);
    b->mUsed = 0;
    b->mSize = 0;
    *left = b;
    r = (Block*)((u8*)b + (sBlockUnits[l - 1] << 5));
    r->mData = (u8*)r + 0x20;
    r->mLevel = l - 2;
    r->mSplits = 0;
    LIST_APPEND(r, r->mLevel);
    r->mUsed = 0;
    r->mSize = 0;
    *right = r;
}
