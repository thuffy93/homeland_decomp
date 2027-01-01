/* AVE-TCP: ppp_task, PPP's task and its timers (see docs/libraries/avetcp.md). */
#include "avetcp/avetcp.h"
#include "ppp_api.h"
#include "ppp_task.h"

/* The saved TCP/IP headers (0x84 bytes), copied as one struct. */
typedef struct VjSave {
    u32 w[0x21];
} VjSave;

/* still largely m2c output: fields are reached by offset */
#define FIELD(expr, type_ptr, offset) (((type_ptr)(expr))[(offset) / sizeof(*(type_ptr)0)])
#define FIELD_B(expr, type_ptr, offset) (*(type_ptr)((s8*)(expr) + (offset)))

s32 AT_PPP_TASK_UnAssign();
s32 AT_PPP_TASK_Assign();
s32 AT_GetCurrentMiliSec();
s32 AT_SignalSemaphore();
s32 AT_WaitSemaphore();
s32 AT_WaitTaskWithMiliSec();
s32 AT_memcmp();
s32 ppp_close_sub();
s32 ppp_open_sub();
u16 PP_cksum();
s32 PP_ntohip();
s8 ** PP_htonip();
s8 ** PP_pushdown();
u16 PP_pullup();
u16 PP_len_p();
u8 * PP_put16();
s32 AT_PPP_Recv();

s32 PP_slhc_compress(u8 *arg0, s8 ***arg1, s16 arg2);
void PP_slhc_free(u32 arg0);
s32 *PP_slhc_init(s16 arg0, s16 arg1);
void AT_PPP_TASK_Term(void);
s32 AT_PPP_TASK_Init(void);
s32 PP_TimerDriverInitialize(void);
void AT_PppTimerTaskFunc(void);
void PP_timerproc(void);
void PP_set_timer(u8 *arg0, s32 arg1);
void PP_stop_timer(u8 *arg0);
void PP_start_timer(u8 *arg0);
u16 PP_ntohtcp(u8 *arg0, u8 *arg1);
u16 **PP_htontcp(u8 *arg0, s32 arg1, u8 *arg2);

/* VJ compression state (RFC 1144's struct slcompress). */
typedef struct VjCstate {
    /* 0x00 */ u8 mId;
    /* 0x04 */ struct VjCstate* mNext;
    /* 0x08 */ u8 unk8[0x84];
} VjCstate;

typedef struct VjComp {
    /* 0x000 */ VjCstate* mTstate; /* the send states (a ring) */
    /* 0x004 */ VjCstate* mRstate; /* the receive states */
    /* 0x008 */ u8 mTslotLimit;
    /* 0x009 */ u8 mRslotLimit;
    /* 0x00A */ u8 mLastRecv;
    /* 0x00B */ u8 mLastXmit;
    /* 0x00C */ u8 mFlags;
    /* 0x00D */ u8 unkD[0x2B];
    /* 0x038 */ VjCstate mRstates[16];
    /* 0x8F8 */ VjCstate mTstates[16];
} VjComp;

extern TimerTask AT_PppTaskParam; /* defined at the end: MWCC addresses file-defined .bss above a function from the section base */

/* A timer in the list. */
typedef struct PppTimer {
    /* 0x00 */ struct PppTimer *mNext;
    /* 0x04 */ u32 mTimeout;   /* ms */
    /* 0x08 */ u32 mPeriod;    /* the time out it was started with */
    /* 0x0C */ s32 mStart;
    /* 0x10 */ void (*mFunc)(void *arg);
    /* 0x14 */ void *mArg;
    /* 0x18 */ u8 mState;      /* 0 stopped, 1 running, 2 due */
} PppTimer;

static PppTimer *Timer_list_top;

void AT_PPP_TASK_Term(void) {
    AT_PPP_TASK_UnAssign(&AT_PppTaskParam);
}



s32 AT_PPP_TASK_Init(void) {
    AT_PPP_TASK_Assign(&AT_PppTaskParam);
    return 0;
}



s32 PP_TimerDriverInitialize(void) {
    Timer_list_top = NULL;
    return 0;
}



void AT_PppTimerTaskFunc(void) {
loop_1:
    if ((s16) PPP_CloseRequest != 0) {
        AT_WaitSemaphore(FIELD(&AT_PppTaskParam, s32 *, 0));
        ppp_close_sub();
        AT_SignalSemaphore(FIELD(&AT_PppTaskParam, s32 *, 0));
        goto loop_1;
    }
    if ((s16) PPP_OpenRequest != 0) {
        AT_WaitSemaphore(FIELD(&AT_PppTaskParam, s32 *, 0));
        ppp_open_sub();
        AT_SignalSemaphore(FIELD(&AT_PppTaskParam, s32 *, 0));
        goto loop_1;
    }
    AT_WaitTaskWithMiliSec(FIELD(&AT_PppTaskParam, s16 *, 8));
    if ((s16) PPP_Executing == 0) {
        goto loop_1;
    }
    PP_timerproc();
    goto loop_1;
}



/* Receives, then runs the timers that are due. */
void PP_timerproc(void) {
    s32 now;
    PppTimer *t;

    AT_WaitSemaphore(AT_PppTaskParam.mLock);
    AT_PPP_Recv();
    AT_GetCurrentMiliSec(&now);
    for (t = Timer_list_top; t != NULL; t = t->mNext) {
        if (t->mState == 1 && now - t->mStart > t->mPeriod) {
            if (t != NULL && t->mState == 1) {
                t->mState = 0;
            }
            t->mState = 2;
            if (t->mFunc != NULL) {
                t->mState = 0;
                t->mFunc(t->mArg);
            }
        }
    }
    AT_SignalSemaphore(AT_PppTaskParam.mLock);
}




void PP_set_timer(u8 *arg0, s32 arg1) {
    PppTimer* n = (PppTimer*)arg0;
    PppTimer* p;

    if (n == NULL) {
        return;
    }
    n->mTimeout = arg1;
    if (Timer_list_top == NULL) {
        Timer_list_top = n;
        n->mNext = NULL;
    } else {
        for (p = Timer_list_top; p->mNext != NULL; p = p->mNext) {
            if (p == n) {
                n->mState = 0;
                return;
            }
        }
        p->mNext = n;
        n->mNext = NULL;
    }
    n->mState = 0;
}



/* Stops timer arg0 if it is running. */
void PP_stop_timer(u8 *arg0) {
    if (arg0 == NULL || arg0[0x18] != 1) {
        return;
    }
    arg0[0x18] = 0;
}



static inline void PppTimerStop(PppTimer *t) {
    if (t != NULL) {
        if (t->mState == 1) {
            t->mState = 0;
        }
    }
}


void PP_start_timer(u8 *arg0) {
    PppTimer *t = (PppTimer *) arg0;

    if (t != NULL) {
        if (t->mState == 1) {
            PppTimerStop(t);
        }
        if (t->mTimeout != 0U) {
            t->mPeriod = t->mTimeout;
            if (t->mPeriod == 0U) {
                t->mPeriod = 1U;
            }
            AT_GetCurrentMiliSec(&t->mStart);
            if (t->mFunc != NULL) {
                t->mState = 1;
            }
        }
    }
}

TimerTask AT_PppTaskParam;
