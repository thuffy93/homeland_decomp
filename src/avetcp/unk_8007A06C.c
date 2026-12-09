/* AVE-TCP: unk_8007A06C (m2c draft; see docs/avetcp.md). Names are placeholders.
 * NONMATCHING: m2c draft. */
#include "avetcp/avetcp.h"

/* still largely m2c output: fields are reached by offset */
#define FIELD(expr, type_ptr, offset) (((type_ptr)(expr))[(offset) / sizeof(*(type_ptr)0)])
#define FIELD_B(expr, type_ptr, offset) (*(type_ptr)((s8*)(expr) + (offset)))

extern s32 lbl_804D8B68;
extern u8 fn_8007B768[];
extern u8 fn_8007B8C4[];
extern u8 fn_8007BA38[];
extern u8 fn_8007BBBC[];
extern u8 fn_8007C1E0[];
extern u8 lbl_800F543C[];
extern u8 lbl_800F5450[];
extern u8 lbl_804A0BE8[];
extern u8 lbl_804A1FE8[];
extern u8 lbl_804D8B80;
extern u8 lbl_804D8B84;
extern const char lbl_804D9F30[4]; // (.sdata2)

s32 fn_80073DF8();
s32 fn_80074188();
s32 fn_800741A8();
s32 fn_800743CC();
s32 fn_8007614C();
s32 fn_80076E60();
s32 fn_80076E88();
s32 fn_80077188();
s32 fn_80077B3C();
s32 fn_800781F4();
s32 fn_800782AC();
s32 fn_800783BC();
s32 fn_800784B8();
s32 fn_80079160();
s32 fn_8007922C();
s16 fn_800793B0();
s32 fn_8007C45C();
s16 fn_8007C680();
u16 fn_8007C794();
u32 fn_8007C79C();
u16 fn_8007D590();
s32 fn_8007D5B0();
void * fn_8007D5DC();
u8 * fn_8007D5F0();
s32 fn_8007D8B4();
s32 fn_8007D8DC();
s32 fn_8007DB38();
s32 fn_8007FB00();
s32 fn_80080BD4();

s32 fn_8007A06C(u8 *arg0, u8 *arg1, s32 arg2);
s32 fn_8007A1F8(u8 *arg0, u8 *arg1, s32 arg2);
s32 fn_8007A3B8(u8 *arg0, u8 *arg1, u32 arg2);
/* The option-negotiation state fn_8007A504 works on (only the fields used). */
typedef struct PppOptCtx {
    u8 unk0[0x4C];
    u8 m4C[0x74 - 0x4C];
    s16 mMask; /* 0x74: the option kinds seen */
} PppOptCtx;


/* IPCP option parsing (fn_8007A690): the negotiated addresses ... */
typedef struct IpcpCtx {
    u8 unk0[0x8];
    s32 m8;   /* 0x08 */
    s32 mC;   /* 0x0C */
    u8 unk10[0x8];
    s32 m18;  /* 0x18 */
    s32 m1C;  /* 0x1C */
    s32 m20;  /* 0x20 */
    s32 m24;  /* 0x24 */
    u8 unk28[0x4];
    s32 m2C;  /* 0x2C */
    s32 m30;  /* 0x30 */
    u8 unk34[0x20];
    s32 m54;  /* 0x54 */
    s32 m58;  /* 0x58 */
    u8 unk5C[0x8];
    s32 m64;  /* 0x64 */
    s32 m68;  /* 0x68 */
    s32 m6C;  /* 0x6C */
    s32 m70;  /* 0x70 */
    u8 unk74[0x4];
    s32 m78;  /* 0x78 */
    s32 m7C;  /* 0x7C */
    u8 unk80[0x8];
    s32 m88;  /* 0x88 */
    s32 m8C;  /* 0x8C */
} IpcpCtx;

typedef struct IpcpOpts {
    s16 mMask;     /* 0x00: the options allowed */
    u8 unk2[2];
    s16 m4;        /* 0x04 */
    u8 unk6[0xA];
    s16 m10;       /* 0x10: the default compression */
    s16 m12;
    u8 m14;
    u8 unk15[0x13];
    s16 m28;       /* 0x28 */
    u8 unk2A[2];
    s32 mAddr;     /* 0x2C */
    s32 mAddr2;    /* 0x30 */
    s16 mProto;    /* 0x34: the compression protocol (0x2D: VJ) */
    s16 mSlots;    /* 0x36 */
    u8 mCompSlot;  /* 0x38 */
    u8 unk39[3];
    s32 mDns1;     /* 0x3C */
    s32 mDns2;     /* 0x40 */
} IpcpOpts;

#define READ32(rd) ((s16) fn_8007C680((rd), &lbl_804D8B80, 4) != 4 ? 0 : fn_8007D5B0(&lbl_804D8B80))
#define READ16(rd) ((s16) fn_8007C680((rd), &lbl_804D8B80, 2) != 2 ? -1 : (u16) fn_8007D590(&lbl_804D8B80))
#define READ8(rd) ((s16) fn_8007C680((rd), &lbl_804D8B84, 1) != 1 ? -1 : (s16) lbl_804D8B84)

s16 fn_8007A504(u8 *arg0, u8 *arg1, s32 arg2);
s32 fn_8007A690(s32 arg0, IpcpCtx *ctx, IpcpOpts *o, u8 *arg3, s16 arg4);
u32 fn_8007AC80(u8 *arg0);
void fn_8007AD7C(u8 *arg0, s32 arg1, s16 arg2);
void fn_8007AE44(u8 **arg0, u8 *arg1, s32 arg2, s32 arg3, s32 arg4);
s32 fn_8007AFE8(struct PppFsmHead *fsm);
void fn_8007B0A8(u8 *arg0);
s32 fn_8007B250(u8 *arg0, u8 *arg1);
void fn_8007B494(void);
void fn_8007B498(u8 *arg0);
void fn_8007B5D8(u8 *arg0);
void fn_8007B640(u8 *arg0);
void fn_8007B690(void);
void fn_8007B6B4(u8 *arg0);
void fn_8007B6C4(u8 *arg0);

static inline u32 OptKind(u32 k) {
    s32 ok;
    if (k < 8U) {
        return k;
    }
    ok = 0;
    if (k >= 0x80U && k < 0x90U) {
        ok = 1;
    }
    if (ok != 0) {
        return k - 0x78;
    }
    return 0;
}

s32 fn_8007A06C(u8 *arg0, u8 *arg1, s32 arg2) {
    u8 *st;
    s32 left;
    s16 n;
    s16 sfill0;
    u8 opt[4];

    st = FIELD(arg0, u8 **, 0x30);
    left = *(s16 *)(arg1 + 2);
    if (arg1[1] != arg0[1]) {
        return -1;
    }
    while (left > 0 && fn_800793B0(opt, &arg2) != -1) {
        left -= opt[1];
        if (left < 0) {
            return -1;
        }
        if (!(*(s16 *)(st + 0x28) & (1 << OptKind(opt[0])))) {
            return -1;
        }
        n = opt[1] - 2;
        while (n-- > 0) {
            if ((fn_8007C680(&arg2, &lbl_804D8B84, 1) != 1 ? -1 : (s16)lbl_804D8B84) == -1) {
                return -1;
            }
        }
        *(s16 *)(st + 0x28) &= ~(1 << OptKind(opt[0]));
    }
    return 0;
}

s32 fn_8007A1F8(u8 *arg0, u8 *arg1, s32 arg2) {
    u8 *st;
    u8 *st2;
    s32 left;
    u8 opt[4];
    s16 r;

    st = FIELD(arg0, u8 **, 0x30);
    st2 = st;
    left = *(s16 *)(arg1 + 2);
    if (arg1[1] != arg0[1]) {
        return -1;
    }
    while (left > 0 && fn_800793B0(opt, &arg2) != -1) {
        left -= opt[1];
        if (left < 0) {
            return -1;
        }
        if (!(*(s16 *)(st + 0x28) & (1 << OptKind(opt[0])))) {
            *(s16 *)(st + 0x28) |= 1 << OptKind(opt[0]);
        }
        r = fn_8007A690((s32)&arg2, (IpcpCtx *)st, (IpcpOpts *)st2, opt, 0);
        if (r == -1) {
            return -1;
        }
        if (r == 4) {
            *(s16 *)(st + 0x28) &= ~(1 << OptKind(opt[0]));
        }
    }
    return 0;
}

s32 fn_8007A3B8(u8 *arg0, u8 *arg1, u32 arg2) {
    u32 copy;
    u8 *st;
    s16 bad;
    u32 cur;
    u32 buf;
    s16 c;
    s16 d;

    bad = 0;
    if (arg1[1] != arg0[1]) {
        return -1;
    }
    st = FIELD(arg0, u8 **, 0x30);
    buf = copy = 0;
    buf = fn_8007C79C(0);
    if (buf == 0) {
    } else {
        fn_8007AD7C((u8 *)&buf, (s32)(st + 0x28), *(s16 *)(st + 0x28));
        copy = buf;
    }
    cur = copy;
    if (*(s16 *)(arg1 + 2) != (u16)fn_8007C794(cur)) {
        bad = 1;
    } else {
        while ((c = fn_8007C680(&cur, &lbl_804D8B84, 1) != 1 ? -1 : (s16)lbl_804D8B84) != -1) {
            d = fn_8007C680(&arg2, &lbl_804D8B84, 1) != 1 ? -1 : (s16)lbl_804D8B84;
            if (d == -1 || d != c) {
                bad = 1;
                break;
            }
        }
    }
    if (bad != 0) {
        return -1;
    }
    arg0[0xB] += 1;
    return 0;
}

s16 fn_8007A504(u8 *arg0, u8 *arg1, s32 arg2) {
    s16 best;
    s32 result;
    PppOptCtx *ctx;
    s32 left;
    u8 opt[4];
    s16 rc;
    u32 type;
    s32 inRange;
    u8 n;

    best = 2;
    ctx = FIELD(arg0, PppOptCtx **, 0x30);
    left = FIELD(arg1, s16 *, 2);
    result = 0;
    ctx->mMask = 0;
    while (left > 0 && fn_800793B0(opt, &arg2) != -1) {
        left -= opt[1];
        if (left < 0) {
            return -1;
        }
        rc = fn_8007A690((s32) &arg2, (IpcpCtx *) ctx, (IpcpOpts *) ctx->m4C, opt, 1);
        if (rc == -1) {
            return -1;
        }
        if (rc < best) {
            continue;
        }
        if (rc > best) {
            result = 0;
            best = rc;
        }
        if (rc != 4) {
            type = opt[0];
            if (type < 8) {
            } else {
                inRange = 0;
                if (type >= 0x80 && type < 0x90) {
                    inRange = 1;
                }
                if (inRange) {
                    type -= 0x78;
                } else {
                    type = 0;
                }
            }
            ctx->mMask |= 1 << type;
        }
        fn_8007AE44((u8 **) &result, (u8 *) &ctx->mMask, opt[0], opt[1], (s32) &arg2);
    }
    if (best == 3) {
        n = arg0[6];
        if (n != 0) {
            arg0[6] = n - 1;
        } else {
            best = 4;
        }
    }
    fn_8007922C(arg0, (u8) best, FIELD(arg1, u8 *, 1), result);
    return best != 2;
}

s32 fn_8007A690(s32 arg0, IpcpCtx *ctx, IpcpOpts *o, u8 *arg3, s16 arg4) {
    s32 t;
    s32 rc;
    s16 left;
    s16 v;
    u32 type;
    s32 inRange;

    rc = 2;
    left = arg3[1] - 2;
    switch (arg3[0]) {
    case 1:
        o->mAddr = READ32(arg0);
        o->mAddr2 = READ32(arg0);
        left -= 8;
        if (arg4 == 0) {
            if (ctx->m54 != 0) {
                ctx->m30 = ctx->m54;
            }
            if (ctx->m8 != 0) {
                ctx->m2C = ctx->m8;
            }
        } else {
            t = ctx->m54;
            if (ctx->m78 == t) {
                if (t == 0) {
                    rc = 4;
                }
            } else if (t == 0) {
                ctx->m30 = ctx->m78;
            } else {
                ctx->m78 = t;
                rc = 3;
            }
            t = ctx->m8;
            if (ctx->m7C == t) {
                if (t == 0) {
                    rc = 4;
                }
            } else if (t == 0) {
                ctx->m2C = ctx->m7C;
            } else {
                ctx->m7C = t;
                rc = 3;
            }
        }
        break;
    case 2:
        o->mProto = READ16(arg0);
        left -= 2;
        if (!(o->mMask & 4)) {
            if (o->mProto == 0x2D) {
                v = READ8(arg0);
                if (v == -1) {
                    return -1;
                }
                o->mSlots = v + 1;
                v = READ8(arg0);
                if (v == -1) {
                    return -1;
                }
                o->mCompSlot = v;
            }
            o->m28 = o->m4 | 4;
            rc = 4;
        } else {
            switch (o->mProto) {
            case 0x2D:
                v = READ8(arg0);
                if (v == -1) {
                    return -1;
                }
                v = v + 1;
                o->mSlots = v;
                if ((s16) v < 1) {
                    o->mSlots = 1;
                    rc = 3;
                } else if (o->mSlots > 16) {
                    o->mSlots = 16;
                    rc = 3;
                }
                v = READ8(arg0);
                if (v == -1) {
                    return -1;
                }
                o->mCompSlot = v;
                if ((u8) v > 1) {
                    o->mCompSlot = 1;
                    rc = 3;
                }
                left -= 2;
                break;
            default:
                if (o->m4 & 4) {
                    o->mProto = o->m10;
                    o->mSlots = o->m12;
                    o->mCompSlot = o->m14;
                } else {
                    o->mProto = 0x2D;
                    o->mSlots = 16;
                    o->mCompSlot = 1;
                }
                rc = 3;
                break;
            }
        }
        break;
    case 3:
        o->mAddr = READ32(arg0);
        left -= 4;
        if (arg4 == 0) {
            ctx->m8 = o->mAddr;
            ctx->m58 = o->mAddr;
        } else if (o->mAddr != 0) {
            ctx->m54 = o->mAddr;
            ctx->mC = o->mAddr;
        } else {
            ctx->m78 = ctx->m54;
            rc = 3;
        }
        break;
    case 0x81:
        o->mDns1 = READ32(arg0);
        left -= 4;
        if (arg4 == 0) {
            ctx->m18 = o->mDns1;
            ctx->m6C = o->mDns1;
        } else if (o->mDns1 != 0) {
            ctx->m64 = o->mDns1;
            ctx->m20 = o->mDns1;
        } else {
            ctx->m88 = ctx->m64;
            rc = 3;
        }
        break;
    case 0x83:
        o->mDns2 = READ32(arg0);
        left -= 4;
        if (arg4 == 0) {
            ctx->m1C = o->mDns2;
            ctx->m70 = o->mDns2;
        } else if (o->mDns2 != 0) {
            ctx->m68 = o->mDns2;
            ctx->m24 = o->mDns2;
        } else {
            ctx->m8C = ctx->m68;
            rc = 3;
        }
        break;
    default:
        rc = 4;
        break;
    }
    type = arg3[0];
    if (type < 8) {
    } else {
        inRange = 0;
        if (type >= 0x80 && type < 0x90) {
            inRange = 1;
        }
        if (inRange) {
            type -= 0x78;
        } else {
            type = 0;
        }
    }
    if (!(o->mMask & (1 << type))) {
        rc = 4;
    }
    if (left < 0) {
        return -1;
    }
    if (arg4 == 0 && left > 0) {
        while (left-- > 0) {
            if (READ8(arg0) == -1) {
                return -1;
            }
        }
    }
    return rc;
}

static inline s32 OptCode(s32 k) {
    if (k < 8) {
        return k;
    }
    if (k < 0x20) {
        return k + 0x78;
    }
    return 0;
}

static inline void OptAddAll(u32 *buf, s32 maskp, s16 mask) {
    s16 i;
    s32 m;
    u8 *len;

    if (*buf == 0) {
        *buf = fn_8007C79C(0);
        if (*buf == 0) {
            return;
        }
    }
    len = lbl_800F543C + 1;
    m = mask;
    for (i = 1; i < 0x20; i++, len++) {
        if (m & (1 << i)) {
            fn_8007AE44((u8 **)buf, (u8 *)maskp, OptCode(i), *len, 0);
        }
    }
}

u32 fn_8007AC80(u8 *arg0) {
    u32 buf;
    u8 *st;

    st = FIELD(arg0, u8 **, 0x30);
    buf = 0;
    buf = fn_8007C79C(0);
    if (buf == 0) {
        return 0;
    }
    OptAddAll(&buf, (s32)(st + 0x28), *(s16 *)(st + 0x28));
    return buf;
}

void fn_8007AD7C(u8 *arg0, s32 arg1, s16 arg2) {
    OptAddAll((u32 *)arg0, arg1, arg2);
}

void fn_8007AE44(u8 **arg0, u8 *arg1, s32 arg2, s32 arg3, s32 arg4) {
    u8 *p;
    u8 *blk;
    s16 n;
    u8 *q;

    n = arg3 - 2;
    if (*arg0 != 0) {
        blk = *arg0;
    } else {
        blk = (u8 *)fn_8007C79C(0);
        if (blk == 0) {
            return;
        }
        *arg0 = blk;
    }
    p = *(u8 **)blk + *(u16 *)(blk + 4);
    p[0] = arg2;
    p[1] = arg3;
    p += 2;
    switch (arg2) {
    case 1:
        p = (u8 *)fn_8007D5F0(p, *(u32 *)(arg1 + 4));
        p = (u8 *)fn_8007D5F0(p, *(u32 *)(arg1 + 8));
        n -= 8;
        break;
    case 2:
        if (*(s16 *)(arg1 + 0xC) == 0x2D) {
            q = (u8 *)fn_8007D5DC(p, *(s16 *)(arg1 + 0xC));
            p = q;
            *p++ = *(s16 *)(arg1 + 0xE) - 1;
            *p++ = arg1[0x10];
            n -= 4;
        }
        break;
    case 3:
        p = (u8 *)fn_8007D5F0(p, *(u32 *)(arg1 + 4));
        n -= 4;
        break;
    case 0x81:
        p = (u8 *)fn_8007D5F0(p, *(u32 *)(arg1 + 0x14));
        n -= 4;
        break;
    case 0x83:
        p = (u8 *)fn_8007D5F0(p, *(u32 *)(arg1 + 0x18));
        n -= 4;
        break;
    }
    while (n-- > 0) {
        *p++ = fn_8007C680(arg4, &lbl_804D8B84, 1) != 1 ? -1 : (s16)lbl_804D8B84;
    }
    *(u16 *)(blk + 4) += arg3;
}

/* The start of a PPP FSM (an LCP, PAP or IPCP state). */
typedef struct PppFsmHead {
    u8 mState;
    u8 unk1[7];
    s16 mFailed;   /* 0x8 */
    u8 unkA[2];
    u8 *mPeer;     /* 0xC */
} PppFsmHead;

/* Waits for an FSM to open, polling the link with the lock let go; gives
 * up when the line drops, the FSM fails or its peer closes. */
s32 fn_8007AFE8(PppFsmHead *fsm) {
    u8 *peer = fsm->mPeer;

    fsm->mFailed = 0;
    while (fsm->mState != 5) {
        if (fn_8007614C() != 0 || fsm->mFailed != 0 || *peer == 4) {
            fn_800782AC((u8 *)fsm);
            fsm->mFailed = 0;
            return -1;
        }
        fn_80074188(*(u32 *)lbl_804A1FE8);
        fn_800743CC(0x64);
        fn_8007FB00();
        fn_800741A8(*(u32 *)lbl_804A1FE8);
    }
    fsm->mFailed = 0;
    return 0;
}

// LCP's FSM definition (lbl_804A0BE8): name, protocol, timers, callbacks, option sets.
typedef struct LcpTmpl {
    u32 w[6];
} LcpTmpl;

typedef struct LcpOptSet {
    s16 mCount;
    LcpTmpl mWant;
    LcpTmpl mAllow;
} LcpOptSet;

typedef struct LcpFsmDef {
    void *mName;
    u16 mProto;
    s16 mMaxCode;
    s8 m8;
    s8 m9;
    s8 mA;
    s8 mB;
    s32 mTimeout;
    void *mFuncs[11];
    LcpOptSet mLocal;
    LcpOptSet mPeer;
} LcpFsmDef;

void fn_8007B0A8(u8 *arg0) {
    u8 *gb = (u8 *)lbl_800F5450;
    LcpFsmDef *d = (LcpFsmDef *)lbl_804A0BE8;
    u8 *fsm = arg0 + 4;

    d->mName = (void *)lbl_804D9F30;
    d->mProto = 0xC021;
    d->mMaxCode = 0xFFE;
    d->m8 = 0;
    d->m9 = 0x14;
    d->mA = 0xA;
    d->mB = 3;
    d->mTimeout = 0x3E8;
    d->mFuncs[0] = (void *)fn_8007B494;
    d->mFuncs[1] = (void *)fn_8007B6C4;
    d->mFuncs[2] = (void *)fn_8007B6B4;
    d->mFuncs[3] = (void *)fn_8007B498;
    d->mFuncs[4] = (void *)fn_8007B640;
    d->mFuncs[5] = (void *)fn_8007B690;
    d->mFuncs[6] = (void *)fn_8007C1E0;
    d->mFuncs[7] = (void *)fn_8007BBBC;
    d->mFuncs[8] = (void *)fn_8007BA38;
    d->mFuncs[9] = (void *)fn_8007B8C4;
    d->mFuncs[10] = (void *)fn_8007B768;
    FIELD(arg0, u8 **, 0x10) = arg0;
    FIELD(fsm, void **, 0x2C) = d;
    FIELD(fsm, void **, 0x30) = &d->mLocal;
    d->mLocal.mWant = *(LcpTmpl *)gb;
    d->mLocal.mCount = 0x1AE;
    d->mPeer.mWant = *(LcpTmpl *)gb;
    d->mPeer.mAllow = *(LcpTmpl *)gb;
    d->mPeer.mCount = 0x1AE;
    fn_800781F4(fsm);
}

s32 fn_8007B250(u8 *arg0, u8 *arg1) {
    u16 temp_r4;
    u16 temp_r4_2;
    u32 temp_r3_2;
    u32 temp_r4_3;
    u8 *temp_r3;
    u8 *temp_r3_3;

    fn_80079160();
    fn_80077B3C(arg0);
    *FIELD(arg0, u8 **, 0xC) = 1;
    if ((u8) *FIELD(arg0, u8 **, 0xC) >= 1U) {
        temp_r4 = FIELD(arg1, u16 *, 0xC);
        temp_r3 = FIELD(arg0, u8 **, 0x30);
        if (((s16) temp_r4 >= 0x80) && ((s16) temp_r4 <= 0x1000)) {
            FIELD(temp_r3, s16 *, 4) |= 2;
            FIELD(temp_r3, u16 *, 6) = temp_r4;
        }
        FIELD(temp_r3, s32 *, 8) = (s32) FIELD(arg1, s32 *, 0);
        if ((u32) (FIELD(temp_r3, s32 *, 8)) != 0xFFFFFFFF) {
            FIELD(temp_r3, s16 *, 4) |= 4;
            FIELD(temp_r3, s16 *, 0) |= 4;
        } else {
            FIELD(temp_r3, s16 *, 4) &= 0xFFFFFFFB;
            FIELD(temp_r3, s16 *, 0) &= 0xFFFFFFFB;
        }
        temp_r4_2 = FIELD(arg1, u16 *, 6);
        if ((temp_r4_2 & 0x80) || (temp_r4_2 == 4)) {
            fn_8007C45C(temp_r3 + 0x34, temp_r4_2 & 0x7F);
            if (lbl_804D8B68 & 2) {
                fn_8007C45C(temp_r3, FIELD(arg1, u16 *, 6) & 0x7F);
            }
        } else {
            fn_8007C45C(temp_r3 + 0x34);
            fn_8007C45C(temp_r3, (s16) FIELD(arg1, u16 *, 6));
        }
        temp_r3_2 = FIELD(arg1, u32 *, 8);
        if (temp_r3_2 != 0U) {
            FIELD(temp_r3, s16 *, 4) |= 0x20;
        } else {
            FIELD(temp_r3, s16 *, 4) = (s16) (FIELD(temp_r3, s16 *, 4) & 0xFFFFFFDF);
        }
        FIELD(temp_r3, u32 *, 0x10) = temp_r3_2;
        if ((s16) FIELD(arg1, s16 *, 0xE) == 0) {
            FIELD(temp_r3, s16 *, 0) |= 0x80;
        } else {
            FIELD(temp_r3, s16 *, 0) &= 0xFFFFFF7F;
        }
        if ((s16) FIELD(arg1, s16 *, 4) == 0) {
            FIELD(temp_r3, s16 *, 0) |= 0x100;
        } else {
            FIELD(temp_r3, s16 *, 0) &= 0xFFFFFEFF;
        }
        temp_r4_3 = FIELD(arg1, u32 *, 8);
        temp_r3_3 = temp_r3 + 0x34;
        if (temp_r4_3 != 0U) {
            FIELD(temp_r3_3, s16 *, 4) |= 0x20;
        } else {
            FIELD(temp_r3_3, s16 *, 4) &= 0xFFFFFFDF;
        }
        FIELD(temp_r3_3, u32 *, 0x10) = temp_r4_3;
        if ((s16) FIELD(arg1, s16 *, 0xE) == 0) {
            FIELD(temp_r3, s16 *, 0x34) |= 0x80;
        } else {
            FIELD(temp_r3, s16 *, 0x34) &= 0xFFFFFF7F;
        }
        if ((s16) FIELD(arg1, s16 *, 4) == 0) {
            FIELD(temp_r3, s16 *, 0x34) |= 0x100;
        } else {
            FIELD(temp_r3, s16 *, 0x34) &= 0xFFFFFEFF;
        }
        fn_800784B8(arg0);
    }
    return 0;
}

void fn_8007B494(void) {

}

void fn_8007B498(u8 *arg0) {
    u16 temp_r4_3;
    s8 *temp_r30;
    s8 *temp_r4;
    u16 temp_r4_2;
    s32 spC;
    u8 *temp_r31;

    temp_r31 = FIELD(arg0, u8 **, 0x30);
    *FIELD(arg0, s8 **, 0xC) = 2;
    temp_r4 = FIELD(arg0, s8 **, 0xC);
    FIELD(temp_r4, u8 *, 2) &= 0xFFFFFFCF;
    FIELD(FIELD(arg0, s8 **, 0xC), s32 *, 0x10C) = 0;
    if (FIELD(temp_r31, s16 *, 0x1C) & 8) {
        temp_r4_2 = FIELD(temp_r31, u16 *, 0x24);
        switch ((s32) temp_r4_2) {                  /* switch 1; irregular */
        case 0xC023:                                /* switch 1 */
            fn_8007D8DC(FIELD(arg0, s8 **, 0xC));
            break;
        case 0xC223:                                /* switch 1 */
            fn_80076E88(FIELD(arg0, s8 **, 0xC));
            fn_80076E60(FIELD(arg0, s8 **, 0xC));
            break;
        }
    }
    if (FIELD(temp_r31, s16 *, 0x50) & 8) {
        temp_r4_3 = FIELD(temp_r31, u16 *, 0x58);
        switch ((s32) temp_r4_3) {                  /* switch 2; irregular */
        case 0xC023:                                /* switch 2 */
            fn_8007D8B4(FIELD(arg0, s8 **, 0xC));
            break;
        case 0xC223:                                /* switch 2 */
            fn_80076E60(FIELD(arg0, s8 **, 0xC));
            fn_80076E88(FIELD(arg0, s8 **, 0xC));
            break;
        }
    }
    temp_r30 = FIELD(arg0, s8 **, 0xC);
    if (!(FIELD(temp_r30, u8 *, 2) & 0x30)) {
        FIELD(temp_r30, s8 *, 0) = 3;
        fn_80073DF8(&spC);
        FIELD(temp_r30, s32 *, 0x108) = (s32) (s16) (spC / 1000);
        fn_800784B8(temp_r30 + 0x6C);
    }
}

void fn_8007B5D8(u8 *arg0) {
    u32 spC;

    if (!(FIELD(arg0, u8 *, 2) & 0x30)) {
        FIELD(arg0, s8 *, 0) = 3;
        fn_80073DF8(&spC);
        FIELD(arg0, s32 *, 0x108) = (s32) (s16) (spC / 1000);
        fn_800784B8(arg0 + 0x6C);
    }
}

void fn_8007B640(u8 *arg0) {
    s8 *temp_r31;

    temp_r31 = FIELD(arg0, s8 **, 0xC);
    *temp_r31 = 4;
    fn_800783BC(temp_r31 + 0x6C);
    fn_800783BC(temp_r31 + 0xD4);
    fn_8007DB38(temp_r31 + 0x38);
    fn_80077188(temp_r31 + 0xA0);
}

void fn_8007B690(void) {
    fn_80080BD4(0x81);
}

void fn_8007B6B4(u8 *arg0) {
    *FIELD(arg0, s8 **, 0xC) = 1;
}

/* the negotiated options, copied whole into the acknowledged set */
typedef struct LcpOptBlock {
    s32 m[6];
} LcpOptBlock;

void fn_8007B6C4(u8 *arg0) {
    s32 spC;
    u8 *temp_r31;

    temp_r31 = FIELD(arg0, u8 **, 0x30);
    if (FIELD(temp_r31, s16 *, 4) & 0x20) {
        fn_80073DF8(&spC);
        FIELD(temp_r31, s32 *, 0x10) += spC;
    }
    *(LcpOptBlock *) (temp_r31 + 0x1C) = *(LcpOptBlock *) (temp_r31 + 4);
    FIELD(temp_r31, s16 *, 0) |= FIELD(temp_r31, s16 *, 4);
    FIELD(temp_r31, s16 *, 0x50) = 0;
    FIELD(temp_r31, s16 *, 0x34) |= FIELD(temp_r31, s16 *, 0x38);
}
