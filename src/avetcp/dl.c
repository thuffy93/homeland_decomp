/* AVE-TCP: the network interfaces: a table of 0x34-byte entries, each
 * with its flags, its MTU and its driver's operations; adding one, and
 * the checked calls into its operations. */
#include "avetcp/avetcp.h"
#include "dl.h"
#include "task.h"

void AT_WaitSemaphore(s32 id);
void AT_SignalSemaphore(s32 id);
void AT_memset(void* dst, s32 c, u32 size); /* fills bytes */
void AT_TASK_SendMessage(void* pkt, s16 len, s16 ifn, s16 h, s16 type);
void AT_DL_Unassign(IfTable* t);
void AT_DL_Assign(IfTable* t);

typedef struct PktList {
    /* 0x0 */ u8 unk0[4];
    /* 0x4 */ s32 mCount;
    /* 0x8 */ s32 mTotal;
} PktList;

s16 AT_DL_Add(IfOps* ops, s16 flags);

#define IF_CHECK(n)                                \
    if ((n) < 0 || (n) > AT_DlParam.mCount) {    \
        return -0x10F;                             \
    }

static IfTable AT_DlParam; /* the interfaces */

/* Takes a received packet of len bytes from interface n: IP, ARP and IPv6 go
 * to the IP task; any other type is given back to the driver. */
void dl_receiver(void* pkt, s16 len, s16 n, s16 h, u16 type) {
    if (n < 0 || !(n < AT_DlParam.mCount)) {
        return;
    }
    switch (type) {
    default:
        AT_DlParam.mEntries[n].mOps.mOutput(h, pkt);
        break;
    case 0x800:
    case 0x806:
    case 0x86DD:
        AT_TASK_SendMessage(pkt, len, n, h, type);
        break;
    }
}



/* The stored total of list if it is n (as an s16), else n.
 * In getrevbufflen and copyrevbufftoflat the original assigns the result to
 * total and returns that (mr r4,r0; mr r3,r4); here it goes to r3 with an
 * extsh. The inline's early return with an s32 result is what gives the
 * original's beq; b. Tried: ternaries and if/else in the callers, s16, s32
 * and u16 results, parameters and totals, assigning to total or to n.
 * An s16 inline taking an s32 n gives all of getrevbufflen plus one extra
 * extsh of n. `if (total == stored) { total = stored; }` in the caller gives
 * the right registers, but bne in place of beq; b. An inline with an int n and
 * an s32 total, `if ((s16)n != stored) return n; n = stored; return n;`, leaves
 * one instruction: extsh r3,r4 where the original has mr r3,r4.
 * In the caller, a goto, do/while (0) with a break, an empty branch, && or ||, a void
 * ternary and an inline taking &total all give the right registers with the bne; about
 * 190 type mixes of eight inline bodies give nothing nearer. */
static inline s32 PktTotal(u8* list, s16 n) {
    if (n != (s16)*(s32*)(list + 8)) {
        return n;
    }
    return (s16)*(s32*)(list + 8);
}

/* A piece list's total length (its stored total if it matches).
 * NONMATCHING (97%): see PktTotal. */
s16 getrevbufflen(u8* list) {
    s16 total;
    s16 i;
    s16* len;

    total = 0;
    i = *(s32*)(list + 4);
    len = (s16*)(list + i * 0xC);

    while (i > 0) {
        total += *len;
        len -= 6;
        i--;
    }
    return PktTotal(list, total);
}


void AT_VP_SetVptrLocal(BufCursor* c, u32 addr);


/* Copies a piece list into a flat buffer; returns the length.
 * NONMATCHING: see PktTotal. */
s16 copyrevbufftoflat(u32 dst, u8* list) {
    s32 unused0; /* sizes the original frame */
    BufCursor c;
    s16 total;
    s16 i;
    u32 p;
    s16* len;

    p = dst;
    total = 0;
    i = *(s32*)(list + 4);
    len = (s16*)(list + i * 0xC);

    while (i > 0) {
        AT_VP_SetVptrLocal(&c, p);
        AT_VP_Vmemcpy(&c, (BufCursor*)(list + (i - 1) * 0xC + 0x10), *len);
        p += *len;
        total += *len;
        len -= 6;
        i--;
    }
    return PktTotal(list, total);
}



/* Removes an interface. */
s32 dl_del(s16 n) {
    s32 result;

    AT_WaitSemaphore(AT_TaskParam.lock);
    if (n < 0 || n > AT_DlParam.mCount) {
        result = -0x10F;
    } else {
        AT_memset(&AT_DlParam.mEntries[n], 0, sizeof(IfEntry));
        result = 0;
    }
    AT_SignalSemaphore(AT_TaskParam.lock);
    return result;
}



/* Adds an interface with the driver's operations. */
s16 dl_add(IfOps* ops, s16 flags) {
    s16 result;

    AT_WaitSemaphore(AT_TaskParam.lock);
    result = AT_DL_Add(ops, flags);
    AT_SignalSemaphore(AT_TaskParam.lock);
    return result;
}



s32 AT_DL_Term(void) {
    AT_DL_Unassign(&AT_DlParam);
    AT_DlParam.mCount = 0;
    return 0;
}



s32 AT_DL_Init(void) {
    s16 i;
    IfEntry* e;

    AT_DL_Assign(&AT_DlParam);
    e = AT_DlParam.mEntries;
    for (i = 0; i < AT_DlParam.mCount; i++, e++) {
        AT_memset(e, 0, sizeof(IfEntry));
    }
    return 0;
}


#define IF_CALL(n, op, args)                       \
    IfEntry* e;                                    \
    IF_CHECK(n);                                   \
    e = &AT_DlParam.mEntries[n];                 \
    if (e->mUsed == 0) {                           \
        return -2;                                 \
    }                                              \
    if (e->mOps.op == 0) {                         \
        return -2;                                 \
    }                                              \
    return e->mOps.op args;


s32 AT_DL_RawSend(s16 n, s32 a, s32 b, s32 c, s32 d) {
    IF_CALL(n, mOp30, (a, b, c, d));
}



s32 AT_DL_Send(s16 n, s32 a, s32 b, s32 c) {
    IF_CALL(n, mOp2C, (a, b, c));
}



s32 AT_DL_FreeBuff(s16 n, s16 h, void* pkt) {
    IF_CALL(n, mOutput, (h, pkt));
}



s32 AT_DL_Ctl_MultiCast(s16 n, s32 a, s32 b, s32 c) {
    IfEntry* e;

    IF_CHECK(n);
    e = &AT_DlParam.mEntries[n];
    if (e->mUsed == 0) {
        return -2;
    }
    if (!(e->mFlags & 4)) {
        return 0;
    }
    if (e->mOps.mOp24 == 0) {
        return -2;
    }
    return e->mOps.mOp24(a, b, c);
}



s32 AT_DL_Ctl_UniCast(s16 n, s32 a, s32 b, s32 c) {
    IfEntry* e;

    IF_CHECK(n);
    e = &AT_DlParam.mEntries[n];
    if (e->mUsed == 0) {
        return -2;
    }
    if (!(e->mFlags & 4)) {
        return 0;
    }
    if (e->mOps.mOp20 == 0) {
        return -2;
    }
    return e->mOps.mOp20(a, b, c);
}



s32 AT_DL_Get_MacAddress(s16 n, s32 a, s32 b) {
    IF_CALL(n, mOp1C, (a, b));
}



s32 AT_DL_Get_MacAddressLen(s16 n, s32 a) {
    IF_CALL(n, mOp18, (a));
}



/* Sets an interface's MTU (0: the driver's). */
s32 AT_DL_Set_MTU(s16 n, s16 mtu) {
    IfEntry* e;

    IF_CHECK(n);
    e = &AT_DlParam.mEntries[n];
    if (e->mUsed == 0) {
        return -2;
    }
    e->mMtu = mtu;
    return 0;
}



/* An interface's MTU for a kind (-1: the set one), capped by the set one. */
s16 AT_DL_Get_MTU(s16 n, s16 kind) {
    IfEntry* e;
    s16 mtu;

    IF_CHECK(n);
    e = &AT_DlParam.mEntries[n];
    if (e->mUsed == 0) {
        return -2;
    }
    if (e->mOps.mMtu == 0) {
        return -2;
    }
    if (kind == -1) {
        return e->mMtu;
    }
    mtu = ((s16 (*)(s16))e->mOps.mMtu)(kind);
    if (e->mMtu != 0) {
        mtu = (mtu < e->mMtu) ? mtu : e->mMtu;
    }
    return mtu;
}



s32 AT_DL_Close(s16 n, s32 a) {
    IF_CALL(n, mOp10, (a));
}



s32 AT_DL_Open(s16 n, s32 a, s32 b, s32 c) {
    IfEntry* e;
    IF_CHECK(n);
    e = &AT_DlParam.mEntries[n];
    if (e->mUsed == 0) {
        return -2;
    }
    if (e->mOps.mOpC == 0) {
        return -2;
    }
    return ((s32 (*)(s16, s32, s32, s32))e->mOps.mOpC)(n, a, b, c);
}



s32 AT_DL_GetEUI64(s16 n, s32 a) {
    IfEntry* e;
    IF_CHECK(n);
    e = &AT_DlParam.mEntries[n];
    if (e->mUsed == 0) {
        return -2;
    }
    if (e->mOps.mOp8 == 0) {
        return -2;
    }
    return ((s32 (*)(s16, s32))e->mOps.mOp8)(n, a);
}


#define IF_FLAG(n, bit)                                    \
    if ((n) < 0 || (n) > AT_DlParam.mCount) {            \
        return 0;                                          \
    }                                                      \
    if (AT_DlParam.mEntries[n].mUsed == 0) {             \
        return 0;                                          \
    }                                                      \
    if (AT_DlParam.mEntries[n].mFlags & (bit)) {         \
        return 1;                                          \
    }                                                      \
    return 0;


s32 AT_DL_NeedRD(s16 n) {
    IF_FLAG(n, 0x40);
}



s32 AT_DL_NeedND(s16 n) {
    IF_FLAG(n, 0x20);
}



s32 AT_DL_NeedDAD(s16 n) {
    IF_FLAG(n, 0x10);
}



s32 AT_DL_IsLoopback(s16 n) {
    IF_FLAG(n, 1);
}



/* Takes a free entry for the driver (entry 0 is the loopback, flags 1). */
s16 AT_DL_Add(IfOps* ops, s16 flags) {
    IfEntry* e;
    s16 i;

    if (ops == 0 || ops->mOpC == 0) {
        return -2;
    }
    switch (flags) {
    case 1:
        e = AT_DlParam.mEntries;
        if (e->mUsed == 0) {
            AT_memcpy(&e->mOps, ops, sizeof(IfOps));
            e->mMtu = 0;
            e->mFlags = flags;
            e->mUsed = 1;
            return 0;
        }
        return -2;
    default:
        e = AT_DlParam.mEntries + 1;
        for (i = 1; i < AT_DlParam.mCount; i++, e++) {
            if (e->mUsed == 0) {
                AT_memcpy(&e->mOps, ops, sizeof(IfOps));
                e->mMtu = 0;
                e->mFlags = flags;
                e->mUsed = 1;
                return i;
            }
        }
        return -0x10F;
    }
}
