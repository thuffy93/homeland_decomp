#ifndef AVETCP_TASK_H
#define AVETCP_TASK_H

#include "avetcp/avetcp.h"

/* A periodic timer of the stack's timer thread (0x14 bytes, from
   AT_TaskParam + 0x2C). */
typedef struct NetTimer {
    /* 0x00 */ s16 mUsed;
    /* 0x02 */ s16 mUnlock;    /* run the handler outside the stack lock */
    /* 0x04 */ s32 mPeriod;
    /* 0x08 */ u32 mLast;
    /* 0x0C */ u32 mNext;
    /* 0x10 */ void (*mFunc)(void);
} NetTimer;

typedef void (*IpMsgHandler)(s32 a, s16 b, s16 c, s16 d);

/* The handlers by message type (3 of 8 bytes at AT_TaskParam + 0x14). */
typedef struct IpMsgSlot {
    /* 0x0 */ s16 mUsed;
    /* 0x2 */ u16 mType;
    /* 0x4 */ IpMsgHandler mFunc;
} IpMsgSlot;

/* The stack's globals (AT_TaskParam, 0x108 bytes): its lock, the IP input
   mailbox, the two thread handles, the timer tick, the message handlers and
   the timers. The original takes member addresses (&AVT.mbox), which
   MWCC keeps in registers as base + offset. */
typedef struct AvtGlobals {
    /* 0x00 */ s32 lock;
    /* 0x04 */ s32 mbox;
    /* 0x08 */ s32 task8;     /* the IP input thread */
    /* 0x0C */ s32 taskC;     /* the timer thread */
    /* 0x10 */ s32 tick;      /* ms between runs of the timer thread */
    /* 0x14 */ IpMsgSlot slots[3];
    /* 0x2C */ NetTimer timers[11];
} AvtGlobals;

extern AvtGlobals AT_TaskParam;

#endif
