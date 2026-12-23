/* AVE-TCP: ndp (m2c draft; see docs/avetcp.md).
 * NONMATCHING: only AT_NDP_NeighAdd is left. The callees need their real prototypes, and the
 * interface numbers are s16 all the way down: an unprototyped call or an s32
 * parameter adds sign extensions and changes the registers. */
#include "avetcp/avetcp.h"

/* still largely m2c output: fields are reached by offset */
#define FIELD(expr, type_ptr, offset) (((type_ptr)(expr))[(offset) / sizeof(*(type_ptr)0)])
#define FIELD_B(expr, type_ptr, offset) (*(type_ptr)((s8*)(expr) + (offset)))

s32 AT_NDP_Unassign();
s32 AT_NDP_Assign();
s32 AT_memcmp();
s32 AT_memset();
void * AT_VP_GetVptrLocal();
s32 AT_VP_SetVptrLocal();
s32 AT_VP_FreeBuffs();
void * AT_VP_AllocBuffs();
s16 AT_IP6_RawSend(void *list, void *opt, s16 ifn, void *link);
u16 AT_IP6_Chksum(void *src, void *dst, s8 next, void *list, s16 flag);
s32 AT_IP6_RouteIer(s16 ifn, u32 event, void *info);
void * AT_IP6_RouteSearch();
s16 AT_IP6_NeedRD(s16 ifn);
s16 AT_IP6_IsMyIfAddr(void *addr, s16 ifn);
s16 AT_IP6_IsPreferred(void *addr, s16 ifn);
s16 AT_IP6_IsValid(void *addr, s16 ifn);
s16 AT_IP6_IsTentative(void *addr, s16 ifn);
s16 AT_IP6_IsAnycast(void *addr, s16 ifn);
s16 AT_IP6_IsSolicited(void *addr, s16 ifn);
s16 AT_IP6_IsIfSiteLocal(void *addr, s16 ifn);
s16 AT_IP6_GetIfMacAddr(void *out, s16 size, s16 ifn);
s16 AT_IP6_GetIfLinkLocal(void *out, s16 ifn);
s32 AT_IP6_GetSolicited();
s32 AT_IP6_GetAllRouter();
s32 AT_IP6_GetAllNode();
s16 AT_IP6_IsSiteLocal();
s16 AT_IP6_IsMulticast();
s16 AT_IP6_IsUnspecified();
s32 AT_TASK_ResetTimer(void (*task)(void));
s32 AT_TASK_SetTimer();

void AT_NDP_Term(void);
s32 AT_NDP_Init(void);
void AT_NDP_Timer(void);
s16 AT_NDP_Resolve(u8 *arg0, u8 *arg1, u8 *arg2, s16 arg3);
s16 AT_NDP_DAD(u8 *arg0, s16 arg1);
s16 AT_NDP_RD(s16 arg0);
void AT_NDP_DefaultTimer(void);
void AT_NDP_NeighTimer(void);
s16 AT_NDP_RecvRD(u8 *arg0, u8 *arg1, s32 arg2, s16 arg3);
s16 AT_NDP_ProcRDOpt(u8 *arg0, s32 arg1, u8 *arg2, u8 *arg3, s16 *arg4, s16 arg5);
s16 AT_NDP_RecvNA(u8 *arg0, s32 arg1, u8 *arg2, s16 arg3);
s16 AT_NDP_ProcNAOpt(u8 *p, s32 len, u8 **opt, s16 *optlen);
s16 AT_NDP_ProcNA(u8 *arg0, u8 *arg1, s16 arg2, s32 arg3, u8 *arg4, s16 arg5);
s16 AT_NDP_RecvNS(u8 *arg0, u8 *arg1, u8 *arg2, s16 arg3);
s16 AT_NDP_ProcNSOpt(u8 *arg0, s32 arg1, u8 *arg2, s16 arg3);
s16 AT_NDP_ProcNS(u8 *arg0, u8 *arg1, u8 *arg2, s16 arg3);
s16 AT_NDP_RecvRA(u8 *arg0, u8 *arg1, u8 *arg2, s16 arg3);
s16 AT_NDP_ProcRAOpt(u8 *arg0, s32 len, u8 *src, s16 ifn);
s16 AT_NDP_ProcRA(u8 *arg0, u8 *src, s16 ifn);
s16 AT_NDP_RecvRS(u8 *arg0, u8 *arg1, u8 *arg2, s16 arg3);
s16 AT_NDP_ProcRSOpt(u8 *p, s32 len, u8 *addr, s16 arg3);
s16 AT_NDP_SendNA(u8 *arg0, u8 *target, s32 flags, u8 *hdr, s16 ifno);
s16 AT_NDP_SendProbeMulti(u8 *arg0);
s16 AT_NDP_SendProbeUni(u8 *arg0);
s16 AT_NDP_SendNS(u8 *arg0, u8 *arg1, u8 *arg2, s16 arg3, u8 *arg4);
s16 AT_NDP_SendRS(IoList *q, u8 *src, s16 arg2);
u8 *AT_NDP_NeighAdd(u8 *addr, u8 *link, s16 len, s16 ifn);
u8 *AT_NDP_NeighGet(u8 *arg0, u8 *arg1, s16 arg2);
u8 *AT_NDP_DefaultChange(u8 *arg0);
s32 AT_NDP_DefaultAdd(u8 *addr, u8 *arg1, s16 ifn);
u8 *AT_NDP_PendingGet(void);
void AT_NDP_ParamInit(u8 *arg0);

extern u8 AT_NdpParam[0x30]; /* defined at the end: MWCC addresses file-defined .bss above a function from the section base */

void AT_NDP_Term(void) {
    u8 *st = AT_NdpParam;

    AT_TASK_ResetTimer(AT_NDP_Timer);
    AT_NDP_Unassign(st);
    FIELD(st, s16 *, 2) = 0;
    FIELD(st, s16 *, 4) = 0;
}


/* A packet waiting for its neighbour's link address. */
typedef struct Pending {
    /* 0x00 */ u8 unk0[8];
    /* 0x08 */ u8 mHdr[0x28];
    /* 0x30 */ s16 mTotal;
    /* 0x32 */ u8 unk32[2];
    /* 0x34 */ u8 *mData;
} Pending;

/* A neighbour cache entry (0x48 bytes, tagged "NCE"). */
typedef struct Nce {
    /* 0x00 */ u8 mTag[3];
    /* 0x03 */ u8 mUsed;
    /* 0x04 */ s16 mProbe; /* 0..4: the probe state */
    /* 0x06 */ s16 m06;
    /* 0x08 */ s16 mIf;
    /* 0x0A */ s16 mTimer;
    /* 0x0C */ u8 mFlags; /* 0x80: report when dropped */
    /* 0x0D */ u8 unk0D[3];
    /* 0x10 */ u8 *mPending;
    /* 0x14 */ s16 mTries;
    /* 0x16 */ u8 mAddr[16];
    /* 0x26 */ s16 m26;
    /* 0x28 */ u8 mLink[0x20]; /* the link-layer address */
} Nce;

/* The neighbour entry for addr, or NULL. */
static inline Nce *Nd6FindNce(u8 *tab, u8 *addr) {
    s16 i;
    Nce *m;

    for (i = FIELD(tab, s16 *, 2), m = FIELD(tab, Nce **, 0xC); i > 0; i--, m++) {
        if (m->mUsed == 1 && AT_memcmp(m->mAddr, addr, 0x10) == 0) {
            return m;
        }
    }
    return NULL;
}


/* A destination entry (0x24 bytes, tagged "DLE"). */
typedef struct Dle {
    /* 0x00 */ u8 mTag[3];
    /* 0x03 */ u8 mUsed;
    /* 0x04 */ s16 mIf;
    /* 0x06 */ s16 m06;
    /* 0x08 */ s16 mTimer;
    /* 0x0A */ u8 unk0A[2];
    /* 0x0C */ u32 mReachable;
    /* 0x10 */ u32 mRetrans;
    /* 0x14 */ u8 mAddr[16];
} Dle;


/* Sets up the three tables (tagged "PEN", "DLE", "NCE") and starts the
 * one-second ager. */
s32 AT_NDP_Init(void) {
    s16 step;
    u8 *both[2];
    u8 *one[2];
    s16 i;
    s32 buf;
    u8 *e;
    Nce *n;
    u8 *found;
    u8 *tab = AT_NdpParam;

    AT_memset(tab, 0, 0x30);
    AT_NDP_Assign(tab);
    AT_NDP_ParamInit(tab);
    step = FIELD(tab, s16 *, 0x14);
    for (i = FIELD(tab, s16 *, 0), e = FIELD(tab, u8 **, 8), buf = FIELD(tab, s32 *, 0x18);
         i > 0; i--, e += 0x38) {
        e[0] = 'P';
        e[1] = 'E';
        e[2] = 'N';
        FIELD(e, s32 *, 0x34) = buf;
        buf += step;
        e[3] = 0;
    }
    for (i = FIELD(tab, s16 *, 4), e = FIELD(tab, u8 **, 0x10); i > 0; i--, e += 0x24) {
        e[0] = 'D';
        e[1] = 'L';
        e[2] = 'E';
        e[3] = 0;
        FIELD(e, s16 *, 6) = 0;
    }
    for (i = FIELD(tab, s16 *, 2), n = FIELD(tab, Nce **, 0xC); i > 0; i--, n++) {
        n->mTag[0] = 'N';
        n->mTag[1] = 'C';
        n->mTag[2] = 'E';
        n->mFlags = 0;
        n->mPending = NULL;
        if (n->mPending != NULL) {
            n->mPending[3] = 0;
            n->mPending = NULL;
        }
        if (n->mFlags & 0x80) {
            found = AT_NDP_DefaultChange(n->mAddr);
            if (found == NULL) {
                one[0] = n->mAddr;
                AT_IP6_RouteIer(n->mIf, 6, one);
            } else {
                both[1] = found + 0x14;
                both[0] = n->mAddr;
                AT_IP6_RouteIer(n->mIf, 7, both);
            }
        }
        n->mUsed = 0;
        n->m26 = 0;
    }
    AT_TASK_SetTimer(0x3E8, 1, AT_NDP_Timer);
    return 0;
}



void AT_NDP_Timer(void) {
    AT_NDP_NeighTimer();
    AT_NDP_DefaultTimer();
}


/* Drops a neighbour entry's pending packet and reports the address. */
static inline void NdDrop(Nce *e) {
    u8 *one[2];
    u8 *two[2];
    u8 *r;
    u8 *q;

    if ((q = e->mPending) != NULL) {
        q[3] = 0;
        e->mPending = NULL;
    }
    if (e->mFlags & 0x80) {
        if ((r = AT_NDP_DefaultChange(e->mAddr)) == NULL) {
            one[0] = e->mAddr;
            AT_IP6_RouteIer(e->mIf, 6, one);
        } else {
            two[1] = r + 0x14;
            two[0] = e->mAddr;
            AT_IP6_RouteIer(e->mIf, 7, two);
        }
    }
    e->mUsed = 0;
    e->m26 = 0;
}


/* Copies list's pieces into the pending packet pend, the last one first.
 * -0x10E when they don't fit. */
static inline s16 NdPutPending(Nce *e, u8 *list, u8 *tab) {
    IoVec *v;
    s16 n;
    Pending *pend = (Pending *)e->mPending;
    u32 i;
    u8 *data;
    BufCursor cur;

    i = *(u32 *)(list + 4);
    data = pend->mData;
    pend->mTotal = 0;
    for (v = (IoVec *)(list + i * 0xC); i != 0; v--, i--) {
        n = v->mLen;
        pend->mTotal += n;
        if (pend->mTotal > FIELD(tab, s16 *, 0x14)) {
            return -0x10E;
        }
        AT_VP_SetVptrLocal(&cur, data);
        AT_VP_Vmemcpy(&cur, &((IoList *)list)->mVecs[i - 1].mCur, n);
        data += n;
    }
    return 0;
}

/* Sends a packet to an IPv6 neighbour, resolving its link address first. */
s16 AT_NDP_Resolve(u8 *arg0, u8 *arg1, u8 *arg2, s16 arg3) {
    u8 *g = AT_NdpParam;
    Nce *e;
    s16 ret;

    if (AT_IP6_IsMulticast(arg1) != 0) {
        return -2;
    }
    if ((e = (Nce *)AT_NDP_NeighGet(arg1, 0, 0)) == NULL) {
        return -0x10E;
    }
    switch (e->m06) {
    case 2:
        switch (e->mProbe) {
        case 2:
            e->mIf = arg3;
            e->mProbe = 3;
            e->mTimer = *(s16 *)(g + 0x2C);
        case 1:
        case 3:
        case 4:
            return AT_IP6_RawSend(arg0, arg2, arg3, e->mLink);
        case 0:
            break;
        }
        break;
    case 0:
    case 1:
    case 3:
        NdDrop(e);
        e->mUsed = 1;
        e->mIf = arg3;
        AT_memcpy(e->mAddr, arg1, 0x10);
        e->mProbe = 0;
        break;
    default:
        return -0x10E;
    }
    if (e->mPending == NULL) {
        e->mPending = AT_NDP_PendingGet();
    }
    if ((ret = NdPutPending(e, arg0, g)) < 0) {
        NdDrop(e);
        return ret;
    }
    AT_memcpy(e->mPending + 8, arg2, 0x28);
    e->mTimer = *(s16 *)(g + 0x2A);
    *(s16 *)(e->mPending + 4) = e->mTimer;
    e->mTries = 0;
    return AT_NDP_SendProbeMulti((u8 *)e);
}



s16 AT_NDP_DAD(u8 *arg0, s16 arg1) {
    u8 sp20[0x18];
    u8 sp10[0x10];
    s16 temp_r31;
    u8 *temp_r3;

    if (AT_IP6_IsAnycast(arg0, arg1) != 0) {
        return -0x10E;
    }
    temp_r3 = AT_VP_AllocBuffs();
    if (temp_r3 == NULL) {
        return -0x10E;
    }
    FIELD(temp_r3, s32 *, 4) = 0;
    FIELD(temp_r3, s32 *, 8) = 0;
    AT_memset(sp10, 0, 0x10);
    AT_IP6_GetSolicited(sp20, arg0);
    temp_r31 = AT_NDP_SendNS(temp_r3, arg0, sp10, arg1, NULL);
    AT_VP_FreeBuffs(temp_r3);
    return temp_r31;
}



s16 AT_NDP_RD(s16 arg0) {
    u8 pad[0x18]; /* unused (the original's frame has it) */
    s32 sp1C;
    u8 spC[0x10];
    s16 temp_r31;
    u8 *temp_r3;

    temp_r3 = AT_VP_AllocBuffs();
    if (temp_r3 == NULL) {
        return -0x10E;
    }
    FIELD(temp_r3, s32 *, 4) = 0;
    FIELD(temp_r3, s32 *, 8) = 0;
    AT_IP6_GetAllRouter(&sp1C, 2);
    if (AT_IP6_GetIfLinkLocal(spC, arg0) < 0) {
        AT_memset(spC, 0, 0x10);
    }
    temp_r31 = AT_NDP_SendRS((IoList *)temp_r3, spC, arg0);
    AT_VP_FreeBuffs(temp_r3);
    return temp_r31;
}



/* Ages the timed entries: the last one still counting and the last one
 * that ran out (whose matching entry loses bit 7) are reported. */
void AT_NDP_DefaultTimer(void) {
    u8 *tab = AT_NdpParam;
    Nce *m;
    s16 i;
    Dle *e;
    Dle *live = NULL;
    u8 *one[1];
    u8 *both[2];
    Dle *expired = NULL;

    for (i = FIELD(tab, s16 *, 4), e = FIELD(tab, Dle **, 0x10); i > 0; i--, e++) {
        if (e->mUsed == 1) {
            if (e->mTimer > 1) {
                e->mTimer--;
                live = e;
            } else {
                e->mUsed = 0;
                expired = e;
                e->m06 = 0;
            }
        }
    }
    if (expired != NULL) {
        m = Nd6FindNce(tab, expired->mAddr);
        if (m != NULL) {
            m->mFlags &= ~0x80;
        }
        if (live != NULL) {
            both[0] = expired->mAddr;
            both[1] = live->mAddr;
            AT_IP6_RouteIer(live->mIf, 7, both);
            return;
        }
        one[0] = expired->mAddr;
        AT_IP6_RouteIer(expired->mIf, 6, one);
    }
}



/* Runs the neighbour entries' timers: a probe is resent until its tries
 * run out, then the entry is dropped (and its address reported). */
void AT_NDP_NeighTimer(void) {
    u8 *both[2];
    u8 *one[2];
    u8 *both2[2];
    u8 *one2[2];
    s16 i;
    Nce *e;
    u8 *found;
    u8 *tab = AT_NdpParam;

    for (i = FIELD(tab, s16 *, 2), e = FIELD(tab, Nce **, 0xC); i > 0; i--, e++) {
        if (e->mUsed == 1) {
            if (e->mTimer > 1) {
                e->mTimer--;
                if (e->mPending != NULL) {
                    FIELD(e->mPending, s16 *, 4)--;
                }
            } else {
                switch (e->mProbe) {
                case 0:
                    if (++e->mTries < FIELD(tab, s16 *, 0x1C)) {
                        AT_NDP_SendProbeMulti((u8 *)e);
                        e->mTimer = FIELD(tab, s16 *, 0x28);
                    } else {
                        if (e->mPending != NULL) {
                            e->mPending[3] = 0;
                            e->mPending = NULL;
                        }
                        if (e->mFlags & 0x80) {
                            found = AT_NDP_DefaultChange(e->mAddr);
                            if (found == NULL) {
                                one[0] = e->mAddr;
                                AT_IP6_RouteIer(e->mIf, 6, one);
                            } else {
                                both[1] = found + 0x14;
                                both[0] = e->mAddr;
                                AT_IP6_RouteIer(e->mIf, 7, both);
                            }
                        }
                        e->mUsed = 0;
                        e->m26 = 0;
                    }
                    break;
                case 1:
                    e->mProbe = 2;
                    e->mTimer = FIELD(tab, s16 *, 0x24);
                    break;
                case 2:
                    e->mTimer = 0;
                    break;
                case 3:
                    AT_NDP_SendProbeUni((u8 *)e);
                    e->mProbe = 4;
                    e->mTimer = FIELD(tab, s16 *, 0x28);
                    e->mTries = 0;
                    break;
                case 4:
                    if (++e->mTries < FIELD(tab, s16 *, 0x1E)) {
                        AT_NDP_SendProbeUni((u8 *)e);
                        e->mTimer = FIELD(tab, s16 *, 0x28);
                    } else {
                        if (e->mPending != NULL) {
                            e->mPending[3] = 0;
                            e->mPending = NULL;
                        }
                        if (e->mFlags & 0x80) {
                            found = AT_NDP_DefaultChange(e->mAddr);
                            if (found == NULL) {
                                one2[0] = e->mAddr;
                                AT_IP6_RouteIer(e->mIf, 6, one2);
                            } else {
                                both2[1] = found + 0x14;
                                both2[0] = e->mAddr;
                                AT_IP6_RouteIer(e->mIf, 7, both2);
                            }
                        }
                        e->mUsed = 0;
                        e->m26 = 0;
                    }
                    break;
                }
            }
        }
    }
}



s16 AT_NDP_RecvRD(u8 *arg0, u8 *arg1, s32 arg2, s16 arg3) {
    u8 *e;
    u8 *src;
    u8 *tgt;
    u32 len;
    u8 *cur;
    s16 r;
    u32 sub[2];
    u8 srcbuf[0x10];
    u8 tgtbuf[0x10];
    u32 hdr[2];
    u8 opts[0x38];
    s16 optlen;
    struct {
        u8 *mSrc;
        s16 mLen;
        u8 *mLink;
        u8 *mTgt;
    } ev;

    cur = arg0 + 0x18;
    optlen = 0x38;
    len = *(s16 *)(arg0 + 0x18);
    if (len < 0x28U) {
        return -1;
    }
    if (AT_IP6_IsSiteLocal(arg1) == 0) {
        return -1;
    }
    AT_VP_SetVptrLocal(sub, hdr);
    AT_VP_Vmemcpy((BufCursor *)sub, (BufCursor *)(cur + 4), 0x28);
    src = srcbuf;
    if (AT_IP6_IsMulticast(src) != 0) {
        return -1;
    }
    tgt = tgtbuf;
    if (AT_IP6_IsSiteLocal(tgt) == 0 && AT_memcmp(tgt, src, 0x10) != 0) {
        return -1;
    }
    e = AT_IP6_RouteSearch(src, arg1);
    if (e == NULL || AT_memcmp(e + 0x18, arg1, 0x10) != 0) {
        return -1;
    }
    len -= 0x28;
    if (len >= 8U) {
        AT_VP_IncVptr((BufCursor *)(cur + 4), 0x28);
        r = AT_NDP_ProcRDOpt(cur, len, (u8 *)hdr, opts, &optlen, arg3);
        if (r < 0) {
            return r;
        }
    }
    ev.mSrc = src;
    ev.mLen = *(s16 *)(e + 0x28);
    ev.mLink = e + 0x18;
    ev.mTgt = tgt;
    AT_IP6_RouteIer(arg3, 0xA, &ev);
    return 0;
}



s16 AT_NDP_ProcRDOpt(u8 *arg0, s32 arg1, u8 *arg2, u8 *arg3, s16 *arg4, s16 arg5) {
    u8 *opt;
    s16 len;
    u8 *lla;
    s16 llalen;
    u8 *e;
    u32 sub[2];

    while (arg1 >= 8) {
        opt = AT_VP_GetVptrLocal(arg0 + 4);
        if (opt[1] == 0) {
            return -0x10E;
        }
        len = opt[1] * 8;
        if ((arg1 -= len) < 0) {
            return -0x10E;
        }
        switch ((s32)opt[0]) {
        default:
        case 3:
        case 5:
        case 1:
            AT_VP_IncVptr((BufCursor *)(arg0 + 4), len);
            break;
        case 4:
            *arg4 = *arg4 < len ? *arg4 : len;
            AT_VP_SetVptrLocal(sub, arg3);
            AT_VP_Vmemcpy((BufCursor *)sub, (BufCursor *)(arg0 + 4), *arg4);
            AT_VP_IncVptr((BufCursor *)(arg0 + 4), len);
            break;
        case 2:
            lla = opt + 2;
            llalen = len - 2;
            e = AT_NDP_NeighAdd(arg2 + 8, lla, llalen, arg5);
            if (e != NULL && AT_memcmp(arg2 + 8, arg2 + 0x18, 0x10) != 0) {
                e[0xC] |= 0x80;
            }
            AT_VP_IncVptr((BufCursor *)(arg0 + 4), len);
            break;
        }
    }
    return 0;
}



s16 AT_NDP_RecvNA(u8 *arg0, s32 arg1, u8 *arg2, s16 arg3) {
    BufCursor cur;
    u8 hdr[0x18];
    u8 *opt;
    s16 optlen;
    u8 *p;
    s32 len;
    s16 r;

    p = arg0 + 0x18;
    opt = 0;
    optlen = 0;
    len = *(s16 *)(arg0 + 0x18);
    if ((u32)len < 0x18U) {
        return -1;
    }
    AT_VP_SetVptrLocal(&cur, hdr);
    AT_VP_Vmemcpy(&cur, (BufCursor *)(p + 4), 0x18);
    if (AT_IP6_IsMulticast(hdr + 8) != 0) {
        return -1;
    }
    len -= 0x18;
    if ((u32)len >= 8U) {
        AT_VP_IncVptr((BufCursor *)(p + 4), 0x18);
        r = AT_NDP_ProcNAOpt(p, len, &opt, &optlen);
        if (r < 0) {
            return r;
        }
    }
    if (AT_IP6_IsMulticast(arg2) != 0 && ((hdr[4] & 0x40) || optlen == 0)) {
        return -1;
    }
    return AT_NDP_ProcNA(hdr, opt, optlen, arg1, arg2, arg3);
}



s16 AT_NDP_ProcNAOpt(u8 *p, s32 len, u8 **opt, s16 *optlen) {
    u8 *o;
    s16 n;

    while (len >= 8) {
        o = AT_VP_GetVptrLocal((BufCursor *)(p + 4));
        if (o[1] == 0) {
            return -0x10E;
        }
        n = o[1] * 8;
        len -= n;
        if (len < 0) {
            return -0x10E;
        }
        if ((s32)o[0] != 2) {
            AT_VP_IncVptr((BufCursor *)(p + 4), n);
        } else {
            *opt = o + 2;
            *optlen = n - 2;
            AT_VP_IncVptr((BufCursor *)(p + 4), n);
        }
    }
    return 0;
}



/* A neighbour advertisement (ICMPv6 type 0x88): its fixed part. */
typedef struct NaMsg {
    /* 0x00 */ u8 mType;
    /* 0x01 */ u8 mCode;
    /* 0x02 */ s16 mSum;
    /* 0x04 */ u8 mFlags; /* 0x40: solicited */
    /* 0x05 */ u8 mRsv[3];
    /* 0x08 */ u8 mTarget[16];
} NaMsg;

typedef struct Nd6Router {
    /* 0x00 */ u8 unk0[3];
    /* 0x03 */ u8 mUsed;
    /* 0x04 */ s16 mIf;
    /* 0x06 */ s16 m06;
    /* 0x08 */ s16 mLifetime; /* seconds left */
    /* 0x0A */ u8 unkA[2];
    /* 0x0C */ s32 mReachable;
    /* 0x10 */ s32 mRetrans;
    /* 0x14 */ u8 mAddr[0x10];
} Nd6Router;

/* The neighbour-discovery state (AT_NdpParam) as used here. */
typedef struct Nd6Glob {
    /* 0x00 */ u8 unk0[4];
    /* 0x04 */ s16 mRouterMax;
    /* 0x06 */ u8 unk6[0xA];
    /* 0x10 */ Nd6Router *mRouters;
    /* 0x14 */ u8 unk14[0x10];
    /* 0x24 */ s16 m24; /* the stale timer; DefaultAdd's starting preference */
    /* 0x26 */ s16 mReachableSec;
    /* 0x28 */ s16 mRetransSec;
    /* 0x2A */ s16 mRetransSec1;
} Nd6Glob;

/* The neighbour entry for addr (0: none). */
static inline u8 *Nd6FindByAddr(u8 *addr) {
    s16 n;
    u8 *o;

    n = *(s16 *)(AT_NdpParam + 2);
    o = *(u8 **)(AT_NdpParam + 0xC);
    for (; n > 0; n--, o += 0x48) {
        if (o[3] == 1 && AT_memcmp(o + 0x16, addr, 0x10) == 0) {
            return o;
        }
    }
    return 0;
}

/* Takes addr off the default router list; returns another router left on
 * it (NULL: none). */
static inline Nd6Router *Nd6RouterDrop(Nd6Glob *g, u8 *addr) {
    s16 k;
    Nd6Router *r;
    Nd6Router *other = NULL;

    for (k = FIELD(g, s16 *, 0x04), r = FIELD(g, Nd6Router **, 0x10); k > 0; k--, r++) {
        if (r->mUsed == 1) {
            if (AT_memcmp(r->mAddr, addr, 0x10) == 0) {
                r->mUsed = 0;
                r->m06 = 0;
            } else {
                other = r;
            }
        }
    }
    return other;
}

/* A neighbour advertisement arrived (RFC 4861 7.2.5): arg0 is the message,
 * link/linklen its target link-address option. Updates the target's
 * neighbour entry and its router flag, and sends the packet that waited for
 * the address. */
s16 AT_NDP_ProcNA(u8 *arg0, u8 *link, s16 linklen, s32 arg3, u8 *arg4, s16 ifc) {
    Nd6Router *r;
    NaMsg *na = (NaMsg *)arg0;
    Nd6Glob *g = (Nd6Glob *)AT_NdpParam;
    u8 *one;
    u8 *both[2];
    Nce *n;
    Nd6Router *other;
    IoList *io;
    s16 ret;
    s16 k;

    if (AT_IP6_IsTentative(na->mTarget, ifc) != 0) {
        one = na->mTarget;
        AT_IP6_RouteIer(ifc, 1, &one);
        return 0;
    }
    if (AT_IP6_IsValid(na->mTarget, ifc) != 0) {
        return 0;
    }
    if ((n = (Nce *)Nd6FindByAddr(na->mTarget)) == NULL) {
        return 0;
    }
    if (((n->mFlags ^ na->mFlags) & 0x80)
        && (linklen == 0 || link == NULL
            || (n->m26 == linklen && AT_memcmp(n->mLink, link, linklen) == 0)
            || (na->mFlags & 0x20))) {
        if (na->mFlags & 0x80) {
            n->mFlags |= 0x80;
            one = na->mTarget;
            AT_IP6_RouteIer(ifc, 8, &one);
        } else {
            /* no longer a router: off the default router list. (The
             * original ORs here, setting every flag, where clearing 0x80
             * looks meant.) */
            n->mFlags |= 0xFF7F;
            other = Nd6RouterDrop(g, na->mTarget);
            if (other == NULL) {
                one = na->mTarget;
                AT_IP6_RouteIer(ifc, 9, &one);
            } else {
                both[1] = other->mAddr;
                both[0] = na->mTarget;
                AT_IP6_RouteIer(ifc, 7, both);
            }
        }
    }

    switch (n->mProbe) {
    case 0: /* incomplete */
        if (linklen != 0 && link != NULL) {
            n->m26 = linklen > sizeof(n->mLink) ? sizeof(n->mLink) : linklen;
            AT_memcpy(n->mLink, link, n->m26);
            if (na->mFlags & 0x40) {
                n->mProbe = 1;
                n->mTimer = g->mReachableSec;
            } else {
                n->mProbe = 2;
                n->mTimer = g->m24;
            }
            n->mFlags = na->mFlags;
            if (n->mPending != NULL) {
                io = AT_VP_AllocBuffs();
                if (io == NULL) {
                    ret = -0x10E;
                } else {
                    io->mCount = 0;
                    io->unk8 = ((Pending *)n->mPending)->mTotal;
                    io->mVecs[io->mCount].mLen = ((Pending *)n->mPending)->mTotal;
                    AT_VP_SetVptrLocal(&io->mVecs[io->mCount].mCur, ((Pending *)n->mPending)->mData);
                    io->mCount++;
                    ret = AT_IP6_RawSend(io, ((Pending *)n->mPending)->mHdr, n->mIf, n->mLink);
                    AT_VP_FreeBuffs(io);
                }
                n->mPending[3] = 0;
                n->mPending = NULL;
                return ret;
            }
        }
        break;
    case 1: /* reachable */
        if (linklen != 0 && link != NULL
            && (n->m26 != linklen || AT_memcmp(n->mLink, link, linklen) != 0)) {
            if (na->mFlags & 0x20) {
                n->m26 = linklen > sizeof(n->mLink) ? sizeof(n->mLink) : linklen;
                AT_memcpy(n->mLink, link, n->m26);
                n->mFlags = na->mFlags;
                if (na->mFlags & 0x40) {
                    n->mProbe = 1;
                    n->mTimer = g->mReachableSec;
                    break;
                }
            }
            n->mProbe = 2;
            n->mTimer = g->m24;
        }
        break;
    case 2: /* stale, delay, probe */
    case 3:
    case 4:
        if (linklen != 0 && link != NULL
            && (n->m26 != linklen || AT_memcmp(n->mLink, link, linklen) != 0)) {
            if (na->mFlags & 0x20) {
                n->m26 = linklen > sizeof(n->mLink) ? sizeof(n->mLink) : linklen;
                AT_memcpy(n->mLink, link, n->m26);
                if (na->mFlags & 0x40) {
                    n->mProbe = 1;
                    n->mTimer = g->mReachableSec;
                } else {
                    n->mProbe = 2;
                    n->mTimer = g->m24;
                }
                n->mFlags = na->mFlags;
            }
        } else if (na->mFlags & 0x40) {
            n->mProbe = 1;
            n->mTimer = g->mReachableSec;
            n->mFlags = na->mFlags;
        }
        break;
    }
    return 0;
}



s16 AT_NDP_RecvNS(u8 *arg0, u8 *arg1, u8 *arg2, s16 arg3) {
    u32 sp30[1];
    u32 sp20[4];
    u32 sp18[2];
    s16 temp_r31;
    s16 temp_r3;
    u8 * temp_r30;
    u32 temp_r31_2;

    temp_r30 = arg0 + 0x18;
    temp_r31 = FIELD(arg0, s16 *, 0x18);
    if ((u32) temp_r31 < 0x18U) {
        return -1;
    }
    if ((AT_IP6_IsUnspecified(arg1) != 0) && (AT_IP6_IsSolicited(arg2, arg3) == 0)) {
        return -1;
    }
    AT_VP_SetVptrLocal(&sp30, &sp18);
    AT_VP_Vmemcpy((BufCursor*)((u8*)&sp30), (BufCursor*)(temp_r30 + 4), (u32)(0x18));
    if (AT_IP6_IsMulticast(&sp20) != 0) {
        return -1;
    }
    temp_r31_2 = temp_r31 - 0x18;
    if (temp_r31_2 >= 8U) {
        AT_VP_IncVptr((BufCursor*)(temp_r30 + 4), (u32)(0x18));
        temp_r3 = AT_NDP_ProcNSOpt(temp_r30, temp_r31_2, arg1, arg3);
        if (temp_r3 < 0) {
            return temp_r3;
        }
    }
    return AT_NDP_ProcNS((u8 *)&sp18, arg1, arg2, arg3);
}



s16 AT_NDP_ProcNSOpt(u8 *arg0, s32 arg1, u8 *arg2, s16 arg3) {
    u8 *opt;
    s16 len;
    u8 *lla;
    s16 llalen;

    while (arg1 >= 8) {
        opt = AT_VP_GetVptrLocal(arg0 + 4);
        if (opt[1] == 0) {
            return -0x10E;
        }
        len = opt[1] * 8;
        if ((arg1 -= len) < 0) {
            return -0x10E;
        }
        if ((s32)opt[0] != 1) {
            AT_VP_IncVptr((BufCursor *)(arg0 + 4), len);
            continue;
        }
        if (AT_IP6_IsUnspecified(arg2) != 0) {
            return -0x10E;
        }
        lla = opt + 2;
        llalen = len - 2;
        AT_NDP_NeighAdd(arg2, lla, llalen, arg3);
        AT_VP_IncVptr((BufCursor *)(arg0 + 4), len);
    }
    return 0;
}


/* A neighbour solicitation's addresses and its link-address option. */
typedef struct NsInfo {
    /* 0x00 */ u8 mDst[16];
    /* 0x10 */ u8 mSrc[16];
    /* 0x20 */ u8 unk20[8];
    /* 0x28 */ u8 mOptType;
    /* 0x29 */ u8 mOptLen; /* in 8-byte units */
    /* 0x2A */ u8 mOptData[0x20];
} NsInfo;


s16 AT_NDP_ProcNS(u8 *arg0, u8 *arg1, u8 *arg2, s16 arg3) {
    NsInfo info;
    u8 *one[2];
    IoList *buf;
    s32 flags;
    s16 len;
    s16 ret;

    flags = 0;
    if (AT_IP6_IsTentative(arg0 + 8, arg3) != 0) {
        one[0] = arg0 + 8;
        AT_IP6_RouteIer(arg3, 1, one);
        return 0;
    }
    if (AT_IP6_IsValid(arg0 + 8, arg3) == 0) {
        return 0;
    }
    AT_memcpy(info.mDst, arg0 + 8, 0x10);
    buf = (IoList *)AT_VP_AllocBuffs();
    if (buf == NULL) {
        return -0x10E;
    }
    buf->mCount = 0;
    buf->unk8 = 0;
    if (AT_IP6_IsUnspecified(arg1) != 0) {
        AT_IP6_GetAllNode(info.mSrc, 2);
    } else {
        AT_memcpy(info.mSrc, arg1, 0x10);
    }
    if (AT_IP6_IsMulticast(arg2) != 0) {
        len = AT_IP6_GetIfMacAddr(info.mOptData, 0x20, arg3);
        if (len > 0) {
            s16 n = len + 2;
            info.mOptType = 2;
            info.mOptLen = n >> 3;
            buf->unk8 += n;
            buf->mVecs[buf->mCount].mLen = n;
            AT_VP_SetVptrLocal(&buf->mVecs[buf->mCount].mCur, &info.mOptType);
            flags |= 0x20;
            buf->mCount++;
        }
    }
    ret = AT_NDP_SendNA((u8 *)buf, arg0 + 8, flags, info.mDst, arg3);
    AT_VP_FreeBuffs((u8 *)buf);
    return ret;
}



s16 AT_NDP_RecvRA(u8 *arg0, u8 *arg1, u8 *arg2, s16 arg3) {
    u32 sp28[2];
    u32 sp18[4];
    s16 temp_r31;
    s16 temp_r3;
    u8 * temp_r30;
    u32 temp_r31_2;

    temp_r30 = arg0 + 0x18;
    temp_r31 = FIELD(arg0, s16 *, 0x18);
    if ((u32) temp_r31 < 0x10U) {
        return -1;
    }
    if (AT_IP6_IsSiteLocal(arg1) == 0) {
        return -1;
    }
    AT_VP_SetVptrLocal(&sp28, &sp18);
    AT_VP_Vmemcpy((BufCursor*)((u8*)&sp28), (BufCursor*)(temp_r30 + 4), (u32)(0x10));
    temp_r31_2 = temp_r31 - 0x10;
    if (temp_r31_2 >= 8U) {
        AT_VP_IncVptr((BufCursor*)(temp_r30 + 4), (u32)(0x10));
        temp_r3 = AT_NDP_ProcRAOpt(temp_r30, temp_r31_2, arg1, arg3);
        if (temp_r3 < 0) {
            return temp_r3;
        }
    }
    return AT_NDP_ProcRA((u8 *)sp18, arg1, arg3);
}



/* Runs a router advertisement's options: the source link-layer address,
 * the prefixes and the MTU; without a link-layer address, the router's
 * neighbour entry is marked as one too. */
s16 AT_NDP_ProcRAOpt(u8 *arg0, s32 len, u8 *src, s16 ifn) {
    BufCursor c;
    struct {
        u8 mType;
        u8 mOptLen;
        u8 mLen;
        u8 mFlags;
        u32 mValid;
        u32 mPref;
        u32 mRsv;
        u8 mAddr[0x10];
    } pre;
    struct {
        u8 *mAddr;
        u16 mLen;
        u32 mPref;
        u32 mValid;
    } pi;
    struct {
        u8 mType;
        u8 mOptLen;
        u16 mRsv;
        u32 mMtu;
    } mtu;
    struct {
        u8 *mSrc;
        u32 mMtu;
    } mi;
    u8 *pkt = arg0;
    s16 olen;
    s16 llalen;
    u8 *o;
    u8 *lla;
    u8 *e;

    lla = 0;
    while (len >= 8) {
        o = AT_VP_GetVptrLocal(pkt + 4);
        if (o[1] == 0) {
            return -0x10E;
        }
        olen = o[1] << 3;
        if ((len -= olen) < 0) {
            return -0x10E;
        }
        switch (o[0]) {
        default:
            AT_VP_IncVptr((BufCursor *)(pkt + 4), olen);
            break;
        case 1:
            lla = o + 2;
            llalen = olen - 2;
            AT_NDP_NeighAdd(src, lla, llalen, ifn)[0xC] |= 0x80;
            AT_VP_IncVptr((BufCursor *)(pkt + 4), olen);
            break;
        case 3:
            if (olen == sizeof(pre)) {
                AT_VP_SetVptrLocal(&c, &pre);
                AT_VP_Vmemcpy(&c, (BufCursor *)(pkt + 4), 0x20);
                pi.mAddr = pre.mAddr;
                pi.mLen = pre.mLen;
                pi.mPref = pre.mPref;
                pi.mValid = pre.mValid;
                AT_IP6_RouteIer(ifn, 2, &pi);
            }
            AT_VP_IncVptr((BufCursor *)(pkt + 4), olen);
            break;
        case 5:
            if (olen == sizeof(mtu)) {
                AT_VP_SetVptrLocal(&c, &mtu);
                AT_VP_Vmemcpy(&c, (BufCursor *)(pkt + 4), 8);
                mi.mSrc = src;
                mi.mMtu = mtu.mMtu;
                AT_IP6_RouteIer(ifn, 4, &mi);
            }
            AT_VP_IncVptr((BufCursor *)(pkt + 4), olen);
            break;
        }
    }
    if (lla == 0) {
        e = (u8 *)Nd6FindNce(AT_NdpParam, src);
        if (e != 0) {
            e[0xC] |= 0x80;
        }
    }
    return 0;
}



/* The parts of a router advertisement used here. */
typedef struct Nd6Ra {
    /* 0x0 */ u8 unk0[4];
    /* 0x4 */ u8 mHops;     /* Cur Hop Limit (RFC 4861 4.2) */
    /* 0x5 */ u8 mFlags;
    /* 0x6 */ u16 mLifetime; /* Router Lifetime */
    /* 0x8 */ u32 mReachable;
    /* 0xC */ u32 mRetrans;
} Nd6Ra;

/* The default router entry for addr (0: none). */
static inline Nd6Router *Nd6FindRouter(Nd6Glob *g, u8 *addr) {
    s16 k;
    Nd6Router *r;

    for (k = FIELD(g, s16 *, 0x04), r = FIELD(g, Nd6Router **, 0x10); k > 0; k--, r++) {
        if (r->mUsed == 1 && AT_memcmp(r->mAddr, addr, 0x10) == 0) {
            return r;
        }
    }
    return 0;
}

/* A router advertisement ra from src on interface ifn: adds, refreshes or
 * drops the default router, reports it (events 5, 6, 7) and the hop limit
 * (event 3). The router list is read by offset (FIELD) in Nd6FindRouter/Nd6RouterDrop, which keeps
 * &g->mRouterMax and &g->mRouters in registers as the original does. */
s16 AT_NDP_ProcRA(u8 *arg0, u8 *src, s16 ifn) {
    Nce *n;
    Nd6Ra *ra = (Nd6Ra *)arg0;
    Nd6Router *r;
    u8 *one[1];
    u8 *both[2];
    Nd6Glob *g = (Nd6Glob *)AT_NdpParam;
    struct {
        u8 *mAddr;
        u8 mValue;
    } note;
    Nd6Router *other;

    r = Nd6FindRouter(g, src);
    if (r == NULL) {
        if (ra->mLifetime != 0) {
            AT_NDP_DefaultAdd(src, arg0, ifn);
            one[0] = src;
            AT_IP6_RouteIer(ifn, 5, one);
        } else {
            n = Nd6FindNce((u8 *)g, src);
            if (n != NULL) {
                n->mFlags &= ~0x80;
            }
            one[0] = src;
            AT_IP6_RouteIer(ifn, 6, one);
        }
    } else if (ra->mLifetime != 0) {
        one[0] = src;
        AT_IP6_RouteIer(ifn, 5, one);
        r->mIf = ifn;
        r->mLifetime = ra->mLifetime;
        if (ra->mReachable != 0) {
            r->mReachable = ra->mReachable;
            g->mReachableSec = r->mReachable / 1000;
        }
        if (ra->mRetrans != 0) {
            r->mRetrans = ra->mRetrans;
            g->mRetransSec = r->mRetrans / 1000;
            g->mRetransSec1 = r->mRetrans / 1000 + 1;
        }
    } else {
        n = Nd6FindNce((u8 *)g, src);
        if (n != NULL) {
            n->mFlags &= ~0x80;
        }
        other = Nd6RouterDrop(g, src);
        if (other == NULL) {
            one[0] = src;
            AT_IP6_RouteIer(ifn, 6, one);
        } else {
            both[1] = other->mAddr;
            both[0] = src;
            AT_IP6_RouteIer(ifn, 7, both);
        }
    }
    if (ra->mHops != 0) {
        note.mAddr = src;
        note.mValue = ra->mHops;
        AT_IP6_RouteIer(ifn, 3, &note);
    }
    return 0;
}



s16 AT_NDP_RecvRS(u8 *arg0, u8 *arg1, u8 *arg2, s16 arg3) {
    u32 sp28[2];
    u32 sp20[2];
    u8 *sp18[2];
    s16 temp_r31;
    s16 temp_r3;
    u8 * temp_r30;
    u32 temp_r31_2;

    temp_r30 = arg0 + 0x18;
    temp_r31 = FIELD(arg0, s16 *, 0x18);
    if ((u32) temp_r31 < 8U) {
        return -1;
    }
    AT_VP_SetVptrLocal(&sp28, &sp20);
    AT_VP_Vmemcpy((BufCursor*)((u8*)&sp28), (BufCursor*)(temp_r30 + 4), (u32)(8));
    temp_r31_2 = temp_r31 - 8;
    if (temp_r31_2 >= 8U) {
        AT_VP_IncVptr((BufCursor*)(temp_r30 + 4), (u32)(8));
        temp_r3 = AT_NDP_ProcRSOpt(temp_r30, temp_r31_2, arg1, arg3);
        if (temp_r3 < 0) {
            return temp_r3;
        }
    }
    sp18[0] = arg1;
    AT_IP6_RouteIer(arg3, 0xC, sp18);
    return 0;
}




/* An option's length in bytes (its second byte counts units of 8). */
static inline s16 NdOptLen(u8 *o) {
    return o[1] * 8;
}

s16 AT_NDP_ProcRSOpt(u8 *p, s32 len, u8 *addr, s16 arg3) {
    s16 n;
    s16 llalen;
    u8 *found;
    u8 *o;

    found = NULL;
    while (len >= 8) {
        o = AT_VP_GetVptrLocal((BufCursor *)(p + 4));
        if (o[1] == 0) {
            return -0x10E;
        }
        n = NdOptLen(o);
        if ((len -= n) < 0) {
            return -0x10E;
        }
        if ((s32)o[0] != 1) {
            AT_VP_IncVptr((BufCursor *)(p + 4), n);
        } else {
            if (AT_IP6_IsUnspecified(addr) == 0) {
                found = o + 2;
                llalen = n - 2;
                AT_NDP_NeighAdd(addr, found, llalen, arg3);
            }
            AT_VP_IncVptr((BufCursor *)(p + 4), n);
        }
    }
    if (found != NULL) {
        o = Nd6FindByAddr(addr);
        if (o != NULL) {
            o[0xC] &= ~0x80;
        }
    }
    return 0;
}




/* Sends a neighbour advertisement for target to the destination in hdr
 * (an IPv6 header); a unicast one waits in the destination's neighbour
 * entry until its link address is known. */
s16 AT_NDP_SendNA(u8 *arg0, u8 *target, s32 flags, u8 *hdr, s16 ifno) {
    IoList *list = (IoList *)arg0;
    NaMsg na;
    u8 *hop;
    Nce *e;
    s16 ret;

    if (AT_IP6_IsMulticast(target) != 0) {
        return -0x10E;
    }
    if (AT_IP6_IsUnspecified(hdr) != 0) {
        ret = AT_IP6_GetIfLinkLocal(hdr, ifno);
        if (ret < 0) {
            return ret;
        }
    } else if (AT_IP6_IsPreferred(hdr, ifno) == 0) {
        return -0x10E;
    }
    FIELD(hdr, s16 *, 0x24) = 0;
    FIELD(hdr, s32 *, 0x20) = 0;
    hdr[0x27] = 0x3A;
    hdr[0x26] = 0xFF;
    list->unk8 += 0x18;
    list->mVecs[list->mCount].mLen = 0x18;
    AT_VP_SetVptrLocal(&list->mVecs[list->mCount].mCur, &na);
    list->mCount++;
    na.mType = 0x88;
    na.mCode = 0;
    na.mFlags = flags;
    AT_memset(na.mRsv, 0, 3);
    AT_memcpy(na.mTarget, target, 0x10);
    if (AT_IP6_IsMulticast(hdr + 0x10) != 0 || AT_IP6_NeedRD(ifno) == 0) {
        na.mFlags |= 0xFFBF; /* (sic: clearing the solicited bit was meant) */
        na.mSum = 0;
        na.mSum = AT_IP6_Chksum(hdr, hdr + 0x10, hdr[0x27], arg0, 1);
        hop = NULL;
    } else {
        e = (Nce *)AT_NDP_NeighGet(hdr + 0x10, 0, 0);
        if (e == NULL) {
            return -0x10E;
        }
        na.mFlags |= 0x40;
        na.mSum = 0;
        na.mSum = AT_IP6_Chksum(hdr, hdr + 0x10, hdr[0x27], arg0, 1);
        switch (e->m06) {
        case 0:
        case 1:
        case 3:
            break;
        case 2:
            hop = (u8 *)e + 0x28;
            goto send;
        }
        e->mIf = ifno;
        e->mProbe = 0;
        e->mTimer = FIELD(AT_NdpParam, s16 *, 0x2A);
        e->mTries = 0;
        AT_memcpy(e->mAddr, hdr + 0x10, 0x10);
        if (e->mPending == NULL) {
            e->mPending = AT_NDP_PendingGet();
        }
        ret = NdPutPending(e, arg0, AT_NdpParam);
        if (ret < 0) {
            NdDrop(e);
            return ret;
        }
        AT_memcpy(e->mPending + 8, hdr, 0x28);
        return AT_NDP_SendProbeMulti((u8 *)e);
    }
send:
    return AT_IP6_RawSend(arg0, hdr, ifno, hop);
}


/* A neighbour cache entry (0x48 bytes; only the fields used here). */
typedef struct Nd6Neigh {
    /* 0x00 */ u8 unk0[3];
    /* 0x03 */ u8 mUsed;
    /* 0x04 */ s16 mState;
    /* 0x06 */ s16 mHow;
    /* 0x08 */ s16 mIf;
    /* 0x0A */ s16 mTime;
    /* 0x0C */ u8 mFlags; /* 0x80: a router */
    /* 0x0D */ u8 unkD[3];
    /* 0x10 */ u8 *mPending;
    /* 0x14 */ u8 unk14[2];
    /* 0x16 */ u8 mAddr[0x10];
    /* 0x26 */ s16 mLinkLen;
    /* 0x28 */ u8 mLink[0x20];
} Nd6Neigh;


s16 AT_NDP_SendProbeMulti(u8 *arg0) {
    s16 ret;
    Nd6Neigh *e;
    u8 *r;
    u8 *q;
    s32 pad[3];
    u8 dst[0x10];
    u8 src[0x10];
    u8 *two[2];
    s16 sfill0;
    u8 *one[1];

    e = (Nd6Neigh *)arg0;
    q = AT_VP_AllocBuffs();
    if (q == NULL) {
        if (e->mPending != NULL) {
            e->mPending[3] = 0;
            e->mPending = NULL;
        }
        if (e->mFlags & 0x80) {
            r = AT_NDP_DefaultChange(e->mAddr);
            if (r == NULL) {
                one[0] = e->mAddr;
                AT_IP6_RouteIer(e->mIf, 6, one);
            } else {
                two[1] = r + 0x14;
                two[0] = e->mAddr;
                AT_IP6_RouteIer(e->mIf, 7, two);
            }
        }
        e->mUsed = 0;
        e->mLinkLen = 0;
        return -0x10E;
    }
    *(s32 *)(q + 4) = 0;
    *(s32 *)(q + 8) = 0;
    if (e->mPending != NULL && AT_IP6_IsMyIfAddr(e->mPending + 8, e->mIf) != 0) {
        AT_memcpy(src, e->mPending + 8, 0x10);
    } else {
        AT_IP6_GetIfLinkLocal(src, e->mIf);
    }
    AT_IP6_GetSolicited(dst, e->mAddr);
    ret = AT_NDP_SendNS(q, e->mAddr, src, e->mIf, NULL);
    AT_VP_FreeBuffs(q);
    return ret;
}



s16 AT_NDP_SendProbeUni(u8 *arg0) {
    s16 ret;
    Nd6Neigh *e;
    u8 *r;
    u8 *q;
    s32 pad[3];
    u8 dst[0x10];
    u8 src[0x10];
    u8 *two[2];
    s16 sfill0;
    u8 *one[1];

    e = (Nd6Neigh *)arg0;
    q = AT_VP_AllocBuffs();
    if (q == NULL) {
        if (e->mPending != NULL) {
            e->mPending[3] = 0;
            e->mPending = NULL;
        }
        if (e->mFlags & 0x80) {
            r = AT_NDP_DefaultChange(e->mAddr);
            if (r == NULL) {
                one[0] = e->mAddr;
                AT_IP6_RouteIer(e->mIf, 6, one);
            } else {
                two[1] = r + 0x14;
                two[0] = e->mAddr;
                AT_IP6_RouteIer(e->mIf, 7, two);
            }
        }
        e->mUsed = 0;
        e->mLinkLen = 0;
        return -0x10E;
    }
    *(s32 *)(q + 4) = 0;
    *(s32 *)(q + 8) = 0;
    if (e->mPending != NULL && AT_IP6_IsMyIfAddr(e->mPending + 8, e->mIf) != 0) {
        AT_memcpy(src, e->mPending + 8, 0x10);
    } else {
        AT_IP6_GetIfLinkLocal(src, e->mIf);
    }
    AT_memcpy(dst, e->mAddr, 0x10);
    ret = AT_NDP_SendNS(q, e->mAddr, src, e->mIf, e->mLink);
    AT_VP_FreeBuffs(q);
    return ret;
}



s16 AT_NDP_SendNS(u8 *arg0, u8 *arg1, u8 *arg2, s16 arg3, u8 *arg4) {
    u8 *link;
    s16 ifx;
    u8 *src;
    u8 *tgt;
    IoList *q;
    struct {
        u8 mType;
        u8 mCode;
        s16 mSum;
        s32 mRsv;
        u8 mTarget[0x10];
    } ns;
    struct {
        u8 mType;
        u8 mLen;
        u8 mLla[0x22];
    } opt;
    s16 n;
    s16 len;

    q = (IoList *)arg0;
    tgt = arg1;
    src = arg2;
    ifx = arg3;
    link = arg4;
    if (AT_IP6_IsMulticast(tgt) != 0) {
        return -0x10E;
    }
    if (AT_IP6_IsMulticast(src + 0x10) != 0) {
        link = NULL;
    }
    if (AT_IP6_IsUnspecified(src) == 0) {
        n = AT_IP6_IsIfSiteLocal(src, ifx);
        if (n < 0) {
            return n;
        }
        n = AT_IP6_GetIfMacAddr(opt.mLla, 0x20, ifx);
        if (n > 0) {
            len = n + 2;
            opt.mType = 1;
            opt.mLen = len >> 3;
            q->unk8 += len;
            q->mVecs[q->mCount].mLen = len;
            AT_VP_SetVptrLocal(&q->mVecs[q->mCount].mCur, &opt);
            q->mCount++;
        }
    }
    *(s16 *)(src + 0x24) = 0;
    *(s32 *)(src + 0x20) = 0;
    src[0x27] = 0x3A;
    src[0x26] = 0xFF;
    q->unk8 += 0x18;
    q->mVecs[q->mCount].mLen = 0x18;
    AT_VP_SetVptrLocal(&q->mVecs[q->mCount].mCur, &ns);
    q->mCount++;
    ns.mType = 0x87;
    ns.mCode = 0;
    ns.mRsv = 0;
    AT_memcpy(ns.mTarget, tgt, 0x10);
    ns.mSum = 0;
    ns.mSum = AT_IP6_Chksum(src, src + 0x10, src[0x27], q, 1);
    return AT_IP6_RawSend(q, src, ifx, link);
}



s16 AT_NDP_SendRS(IoList *q, u8 *src, s16 arg2) {
    s16 ifx;
    struct {
        u8 mType;
        u8 mCode;
        s16 mSum;
        s32 mRsv;
    } rs;
    struct {
        u8 mType;
        u8 mLen;
        u8 mLla[0x22];
    } opt;
    s16 n;
    s16 len;

    ifx = arg2;
    if (AT_IP6_IsMulticast(src + 0x10) == 0) {
        return -0x10E;
    }
    if (AT_IP6_IsUnspecified(src) == 0) {
        n = AT_IP6_GetIfMacAddr(opt.mLla, 0x20, ifx);
        if (n > 0) {
            len = n + 2;
            opt.mType = 1;
            opt.mLen = len >> 3;
            q->unk8 += len;
            q->mVecs[q->mCount].mLen = len;
            AT_VP_SetVptrLocal(&q->mVecs[q->mCount].mCur, &opt);
            q->mCount++;
        }
    }
    *(s16 *)(src + 0x24) = 0;
    *(s32 *)(src + 0x20) = 0;
    src[0x27] = 0x3A;
    src[0x26] = 0xFF;
    q->unk8 += 8;
    q->mVecs[q->mCount].mLen = 8;
    AT_VP_SetVptrLocal(&q->mVecs[q->mCount].mCur, &rs);
    q->mCount++;
    rs.mType = 0x85;
    rs.mCode = 0;
    rs.mRsv = 0;
    rs.mSum = 0;
    rs.mSum = AT_IP6_Chksum(src, src + 0x10, src[0x27], q, 1);
    return AT_IP6_RawSend(q, src, ifx, 0);
}


/* A queued-packet list (AT_VP_AllocBuffs). */
typedef struct Nd6Queue {
    /* 0x00 */ u8 unk0[4];
    /* 0x04 */ s32 mCount;
    /* 0x08 */ s32 mLen;
    /* 0x0C */ struct {
        /* 0x0 */ s16 mLen;
        /* 0x2 */ u8 unk2[2];
        /* 0x4 */ u8 mData[8];
    } mEnt[1];
} Nd6Queue;

/* Sends the packet held for neighbour e now that its address is known. */
static inline s16 Nd6FlushQueued(u8 *e) {
    Nd6Queue *q;
    s16 ret;

    if ((q = AT_VP_AllocBuffs()) == NULL) {
        return -0x10E;
    }
    q->mCount = 0;
    q->mLen = *(s16 *)(*(u8 **)(e + 0x10) + 0x30);
    q->mEnt[q->mCount].mLen = *(s16 *)(*(u8 **)(e + 0x10) + 0x30);
    AT_VP_SetVptrLocal(q->mEnt[q->mCount].mData, *(s32 *)(*(u8 **)(e + 0x10) + 0x34));
    q->mCount += 1;
    ret = AT_IP6_RawSend(q, *(u8 **)(e + 0x10) + 8, *(s16 *)(e + 8), e + 0x28);
    AT_VP_FreeBuffs(q);
    return ret;
}


/* NONMATCHING (99.1%): one branch. After AT_VP_AllocBuffs in the inlined
 * Nd6FlushQueued the original has `bne` over a `b` to the end; we get one
 * `beq`. It matches when the inline returns s16 and the call is written
 * `(void)Nd6FlushQueued(e);`, but that cast has no other evidence, so it isn't
 * kept. No effect: a void inline, if/else, goto, do/while, for, switch and
 * nested forms, the body written in place, a typed Nce version. Storing the
 * result in a local makes the frame 8 bytes too big. */
u8 *AT_NDP_NeighAdd(u8 *arg0, u8 *arg1, s16 arg2, s16 arg3) {
    u8 *e;
    s32 len;

    if (arg0 == NULL) {
        return NULL;
    }
    if (arg2 == 0 || arg1 == NULL) {
        return NULL;
    }
    if ((e = AT_NDP_NeighGet(arg0, arg1, arg2)) == NULL) {
        return NULL;
    }
    switch (*(s16 *)(e + 6)) {
    case 0:
        e[3] = 1;
    case 1:
        AT_memcpy(e + 0x16, arg0, 0x10);
        len = arg2;
        if ((u32)len > 0x20U) {
            len = 0x20;
        }
        *(s16 *)(e + 0x26) = (s16)len;
        AT_memcpy(e + 0x28, arg1, *(s16 *)(e + 0x26));
        *(s16 *)(e + 4) = 2;
        *(s16 *)(e + 0xA) = *(s16 *)(AT_NdpParam + 0x24);
        *(s16 *)(e + 8) = arg3;
        break;
    case 2:
        len = arg2;
        if ((u32)len > 0x20U) {
            len = 0x20;
        }
        *(s16 *)(e + 0x26) = (s16)len;
        AT_memcpy(e + 0x28, arg1, *(s16 *)(e + 0x26));
        if (*(s16 *)(e + 4) == 0 && *(u8 **)(e + 0x10) != NULL) {
            Nd6FlushQueued(e);
            (*(u8 **)(e + 0x10))[3] = 0;
            *(u8 **)(e + 0x10) = NULL;
        }
        *(s16 *)(e + 4) = 2;
        *(s16 *)(e + 0xA) = *(s16 *)(AT_NdpParam + 0x24);
        *(s16 *)(e + 8) = arg3;
        break;
    case 3:
        *(s16 *)(e + 8) = arg3;
        break;
    }
    return e;
}



u8 *AT_NDP_NeighGet(u8 *arg0, u8 *arg1, s16 arg2) {
    u8 *e;
    s16 n;
    u8 *best1;
    u8 *best2;
    u8 *free;
    s16 min1;
    s16 min2;
    s16 init;

    best2 = NULL;
    free = NULL;
    init = FIELD(AT_NdpParam, s16 *, 0x24);
    min1 = init;
    min2 = init;
    if (arg0 == 0) {
        return NULL;
    }
    n = FIELD(AT_NdpParam, s16 *, 2);
    e = FIELD(AT_NdpParam, u8 **, 0xC);
    for (; n > 0; n--, e += 0x48) {
        if (e[3] != 1) {
            if (free == NULL) {
                free = e;
            }
            continue;
        }
        if (AT_memcmp(e + 0x16, arg0, 0x10) == 0) {
            if (arg2 == 0) {
                if (*(s16 *)(e + 0x26) != 0) {
                    *(s16 *)(e + 6) = 2;
                } else {
                    *(s16 *)(e + 6) = 3;
                }
            } else if (*(s16 *)(e + 0x26) != arg2 || AT_memcmp(e + 0x28, arg1, arg2) != 0) {
                *(s16 *)(e + 6) = 2;
            } else {
                *(s16 *)(e + 6) = 3;
            }
            return e;
        }
        switch (*(s16 *)(e + 4)) {
        case 2:
            if (*(s16 *)(e + 0xA) < min2) {
                best2 = e;
                min2 = *(s16 *)(e + 0xA);
            }
            break;
        default:
            if (*(s16 *)(e + 0xA) < min1) {
                best1 = e;
                min1 = *(s16 *)(e + 0xA);
            }
            break;
        }
    }
    if (free != NULL) {
        *(s16 *)(free + 6) = 0;
        return free;
    }
    if (best2 != NULL) {
        *(s16 *)(best2 + 6) = 1;
        return best2;
    }
    *(s16 *)(best1 + 6) = 1;
    return best1;
}



u8 *AT_NDP_DefaultChange(u8 *arg0) {
    s16 n;
    u8 *e;
    u8 *match;
    u8 *best;

    match = NULL;
    best = NULL;
    n = FIELD(AT_NdpParam, s16 *, 4);
    e = FIELD(AT_NdpParam, u8 **, 0x10);
    for (; n > 0; n--, e += 0x24) {
        if (e[3] == 1) {
            if (AT_memcmp(e + 0x14, arg0, 0x10) == 0) {
                match = e;
                *(s16 *)(e + 6) += 1;
            } else if (best == NULL) {
                best = e;
            } else if (*(s16 *)(e + 6) <= *(s16 *)(best + 6)) {
                best = e;
            }
        }
    }
    if (best == NULL) {
        return match;
    }
    return best;
}


/* A default router (0x24 bytes). */




/* Adds or refreshes the default router addr (on interface ifn) from
 * advertisement ra: a free slot, else the entry with the least lifetime left. */
s32 AT_NDP_DefaultAdd(u8 *addr, u8 *arg1, s16 ifn) {
    Nd6Glob *g = (Nd6Glob *)AT_NdpParam;
    Nd6Ra *ra = (Nd6Ra *)arg1;
    s16 n;
    Nd6Router *e;
    Nd6Router *lo;
    Nd6Router *fr;
    s16 best;

    fr = 0;
    best = g->m24;
    n = g->mRouterMax;
    e = g->mRouters;
    for (; n > 0; n--, e++) {
        if (e->mUsed != 1) {
            if (fr == 0) {
                fr = e;
            }
            continue;
        }
        if (AT_memcmp(e->mAddr, addr, 0x10) == 0) {
            e->mIf = ifn;
            e->mLifetime = ra->mLifetime;
            if (ra->mReachable != 0) {
                e->mReachable = ra->mReachable;
            }
            if (ra->mRetrans != 0) {
                e->mRetrans = ra->mRetrans;
            }
            return 0;
        }
        if (e->mLifetime < best) {
            lo = e;
            best = e->mLifetime;
        }
    }
    if (fr != 0) {
        fr->mUsed = 1;
        e = fr;
    } else if (lo != 0) {
        e = lo;
    } else {
        return -0x10E;
    }
    AT_memcpy(e->mAddr, addr, 0x10);
    e->mIf = ifn;
    e->mLifetime = ra->mLifetime;
    if (ra->mReachable != 0) {
        e->mReachable = ra->mReachable;
        g->mReachableSec = e->mReachable / 1000;
    }
    if (ra->mRetrans != 0) {
        e->mRetrans = ra->mRetrans;
        g->mRetransSec = e->mRetrans / 1000;
        g->mRetransSec1 = e->mRetrans / 1000 + 1;
    }
    return 0;
}


/* The neighbour entry whose router is r (0: none). */
static inline u8 *Nd6FindByRouter(u8 *st, u8 *r) {
    s16 n;
    u8 *e;

    n = *(s16 *)(st + 2);
    e = *(u8 **)(st + 0xC);
    for (; n > 0; n--, e += 0x48) {
        if (e[3] == 1 && *(u8 **)(e + 0x10) == r) {
            return e;
        }
    }
    return 0;
}


u8 *AT_NDP_PendingGet(void) {
    u8 *st;
    u8 *free;
    s16 n;
    u8 *e;
    u8 *best;
    s16 min;

    st = AT_NdpParam;
    min = *(s16 *)(st + 0x24);
    free = NULL;
    n = *(s16 *)(st + 0);
    e = *(u8 **)(st + 8);
    for (; n > 0; n--, e += 0x38) {
        if (e[3] != 1) {
            if (free == NULL) {
                free = e;
            }
        } else if (*(s16 *)(e + 4) < min) {
            best = e;
            min = *(s16 *)(e + 4);
        }
    }
    if (free != NULL) {
        free[3] = 1;
        return free;
    }
    e = Nd6FindByRouter(st, best);
    if (e != NULL) {
        *(u8 **)(e + 0x10) = 0;
    }
    return best;
}


/* The IPv6 interface settings AT_NDP_ParamInit defaults (only the fields set here). */
typedef struct Nd6Params {
    /* 0x00 */ u8 unk0[0x14];
    /* 0x14 */ s16 mMtu;
    /* 0x16 */ u8 unk16[6];
    /* 0x1C */ s16 m1C;
    /* 0x1E */ s16 m1E;
    /* 0x20 */ s16 m20;
    /* 0x22 */ s16 m22;
    /* 0x24 */ s16 m24;
    /* 0x26 */ s16 m26;
    /* 0x28 */ s16 m28;
    /* 0x2A */ s16 m2A;
    /* 0x2C */ s16 m2C;
} Nd6Params;


void AT_NDP_ParamInit(u8 *arg0) {
    Nd6Params *p = (Nd6Params *)arg0;

    if (p->mMtu == 0) {
        p->mMtu = 0x5DC;
    }
    if (p->m1C == 0) {
        p->m1C = 3;
    }
    if (p->m1E == 0) {
        p->m1E = 3;
    }
    if (p->m20 == 0) {
        p->m20 = 1;
    }
    if (p->m22 == 0) {
        p->m22 = 3;
    }
    if (p->m24 == 0) {
        p->m24 = 0x1900;
    }
    if (p->m26 == 0) {
        p->m26 = 0x1E;
    }
    if (p->m28 == 0) {
        p->m28 = 1;
    }
    if (p->m2A == 0) {
        p->m2A = p->m28 + 1;
    }
    if (p->m2C == 0) {
        p->m2C = 6;
    }
}

u8 AT_NdpParam[0x30];
