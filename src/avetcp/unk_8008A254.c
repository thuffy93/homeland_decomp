/* AVE-TCP: unk_8008A254 (m2c draft; see docs/avetcp.md). Names are placeholders.
 * NONMATCHING: m2c draft. */
#include "avetcp/avetcp.h"

/* still largely m2c output: fields are reached by offset */
#define FIELD(expr, type_ptr, offset) (((type_ptr)(expr))[(offset) / sizeof(*(type_ptr)0)])
#define FIELD_B(expr, type_ptr, offset) (*(type_ptr)((s8*)(expr) + (offset)))

extern u8 lbl_804A22A0[];

s32 fn_80073438();
s32 fn_8007343C();
s32 fn_80074940();
s32 fn_800818FC();
s32 fn_80084B30();
s32 fn_80084BBC();
s32 fn_80084D64();
s32 fn_80084E00(s16 n, s32 a, s32 b);
s32 fn_80084E84(s16 n, s32 a);
s16 fn_80084F54(s16 n, s16 kind);
s32 fn_80085010(s16 n, s32 a);
s16 fn_80085090();
s16 fn_800852A8();

s32 fn_8008A254(void);
s32 fn_8008A29C(void);
s32 fn_8008A310(s32 arg0, u32 arg1, s16 arg2);
s16 fn_8008A42C(s16 arg0);
s32 fn_8008A47C(u8 *arg0, s32 arg1, s16 arg2);
s32 fn_8008A538(s16 arg0, s32 arg1, s16 arg2, s32 arg3);
s32 fn_8008A6CC(s16 arg0);
s16 fn_8008A980(u32 arg0, s32 arg1, u32 arg2, s16 arg3);
s32 fn_8008AC64(u32 arg0, u32 arg1);
u8 *fn_8008AC98(u32 arg0, u32 arg1);
s32 fn_8008ADD0(u32 arg0, u32 arg1, s32 arg2, u16 arg3, u32 arg4);
s16 fn_8008AEF8(u32 arg0, u32 arg1, u32 arg2, s16 arg3, u8 arg4, u16 arg5);
s16 fn_8008B19C(u32 arg0);
s32 fn_8008B230(s32 arg0);
s32 fn_8008B250(u32 arg0, s16 arg1);
s32 fn_8008B2D8(u32 arg0);
s32 fn_8008B2F0(s16 arg0);
s16 *fn_8008B34C(s16 arg0);
s32 fn_8008B394(s32 arg0, s32 arg1);

s32 fn_8008A254(void) {
    fn_80073438(lbl_804A22A0);
    FIELD(lbl_804A22A0, s16 *, 0) = 0;
    FIELD(lbl_804A22A0, s16 *, 2) = 0;
    FIELD(lbl_804A22A0, s16 *, 4) = 0;
    return 0;
}

s32 fn_8008A29C(void) {
    fn_8007343C(lbl_804A22A0);
    fn_80074940(FIELD(lbl_804A22A0, s32 *, 8), 0, FIELD(lbl_804A22A0, s16 *, 0) * 0x14);
    fn_80074940(FIELD(lbl_804A22A0, s32 *, 0xC), 0, FIELD(lbl_804A22A0, s16 *, 2) * 0x14);
    fn_80074940(FIELD(lbl_804A22A0, s32 *, 0x10), 0, FIELD(lbl_804A22A0, s16 *, 4) * 0x18);
    return 0;
}

s32 fn_8008A310(s32 arg0, u32 arg1, s16 arg2) {
    u32 spC;
    s16 var_r0;
    u8 *temp_r30;
    u8 *temp_r3;

    spC = arg1;
    if ((arg2 < 0) || (arg2 >= (s16) FIELD(lbl_804A22A0, s16 *, 2))) {
        return -0x109;
    }
    temp_r30 = (u8 *) (FIELD(lbl_804A22A0, s32 *, 0xC) + (arg2 * 0x1C));
    if ((s16) FIELD(temp_r30, s16 *, 0) != 1) {
        return -6;
    }
    if (spC != 0U) {
        temp_r3 = (u8 *)fn_8008B34C((s16)(arg2));
        if (temp_r3 == NULL) {
            var_r0 = 0;
        } else if (((u32) FIELD(temp_r3, u32 *, 8) == 0U) || ((u32) (spC + 0x10000) == -1U) || (spC == (u32) FIELD(temp_r3, u32 *, 0xC))) {
            var_r0 = 1;
        } else {
            var_r0 = 0;
        }
        if (var_r0 != 0) {
            goto block_14;
        }
        return fn_80084BBC(arg2, FIELD(temp_r30, s16 *, 2), &spC, arg0);
    }
block_14:
    return fn_80084B30(arg2, FIELD(temp_r30, s16 *, 2), 1, &spC, arg0);
}

s16 fn_8008A42C(s16 arg0) {
    u8 *temp_r3;

    if ((arg0 < 0) || (arg0 >= (s16) FIELD(lbl_804A22A0, s16 *, 2))) {
        return -0x109;
    }
    temp_r3 = (u8 *) (FIELD(lbl_804A22A0, s32 *, 0xC) + (arg0 * 0x1C));
    if ((s16) FIELD(temp_r3, s16 *, 0) != 1) {
        return -2;
    }
    return FIELD(temp_r3, s16 *, 4);
}

/* An IPv4 interface address (0x18 bytes). */
typedef struct In4Addr {
    /* 0x00 */ s16 mState;
    /* 0x02 */ u8 unk2[2];
    /* 0x04 */ u32 mAddr;
    /* 0x08 */ u32 m8;
    /* 0x0C */ u32 mC;
    /* 0x10 */ u32 m10;
    /* 0x14 */ struct In4Addr *mNext;
} In4Addr;

/* An IPv4 interface (0x1C bytes). */
typedef struct In4If {
    /* 0x00 */ s16 mState;
    /* 0x02 */ s16 mIf;
    /* 0x04 */ s16 m4;
    /* 0x06 */ u8 unk6[2];
    /* 0x08 */ u32 mAddr;
    /* 0x0C */ u32 mC;
    /* 0x10 */ u32 m10;
    /* 0x14 */ u32 m14;
    /* 0x18 */ In4Addr *mAddrs;
} In4If;

/* An IPv4 route (0x14 bytes). */
typedef struct In4Route {
    /* 0x00 */ u16 mFlags;   /* in use 1 */
    /* 0x02 */ s16 mIf;
    /* 0x04 */ u32 mDst;
    /* 0x08 */ u32 mMask;
    /* 0x0C */ u32 mGate;
    /* 0x10 */ u8 unk10[2];
    /* 0x12 */ s16 mFlags2;  /* host route 1 */
} In4Route;

/* The IPv4 state (lbl_804A22A0) as used here. */
typedef struct In4State {
    /* 0x00 */ s16 mRouteCount;
    /* 0x02 */ s16 mIfCount;
    /* 0x04 */ s16 mAddrMax;
    /* 0x06 */ u8 unk6[2];
    /* 0x08 */ In4Route *mRoutes;
    /* 0x0C */ In4If *mIfs;
} In4State;

/* Finds interface idx's address on dst's network into *out. */
s32 fn_8008A47C(u8 *out, s32 dst, s16 idx) {
    In4State *st = (In4State *)lbl_804A22A0;
    In4If *ifp;
    s16 max;
    s16 k;
    In4Addr *a;

    if (idx < 0 || idx >= st->mIfCount) {
        return -6;
    }
    ifp = &st->mIfs[idx];
    if (ifp->mState == 1) {
        if ((ifp->m14 & ifp->mAddr) == (ifp->m14 & dst)) {
            *(u32 *)out = ifp->mAddr;
            return 0;
        }
        a = ifp->mAddrs;
        k = 0;
        max = st->mAddrMax;
        for (; a != 0 && k < max; a = a->mNext, k++) {
            if ((a->m10 & a->mAddr) == (a->m10 & dst)) {
                *(u32 *)out = a->mAddr;
                return 0;
            }
        }
    }
    return -6;
}

/* Copies interface idx's addresses (family, address, mask, broadcast) to
 * the cursor out while room lasts; returns how many. */
s32 fn_8008A538(s16 idx, s32 out, s16 room, s32 arg) {
    struct {
        u32 mFamily;
        u32 mAddr;
        u32 mMask;
        u32 mBcast;
        u8 unk10[0xC];
    } rec;
    BufCursor c;
    In4State *st = (In4State *)lbl_804A22A0;
    In4If *ifp;
    s16 k;
    s32 n;
    In4Addr *a;

    if (idx < 0 || idx >= st->mIfCount) {
        return -0x109;
    }
    ifp = st->mIfs;
    ifp += idx;
    if (ifp->mState != 1) {
        return -2;
    }
    if (room < sizeof(rec)) {
        return -2;
    }
    rec.mFamily = 4;
    rec.mAddr = ifp->mAddr;
    rec.mMask = ifp->m14;
    rec.mBcast = ifp->mC;
    fn_800818FC(&c, &rec);
    fn_8008190C((BufCursor *)out, &c, sizeof(rec));
    fn_800817EC((BufCursor *)out, sizeof(rec));
    a = ifp->mAddrs;
    n = 1;
    k = 0;
    room -= sizeof(rec);
    while (room >= sizeof(rec) && a != 0 && k < st->mAddrMax) {
        rec.mFamily = 4;
        rec.mAddr = a->mAddr;
        rec.mMask = a->m10;
        rec.mBcast = a->m8;
        fn_800818FC(&c, &rec);
        fn_8008190C((BufCursor *)out, &c, sizeof(rec));
        fn_800817EC((BufCursor *)out, sizeof(rec));
        a = a->mNext;
        n++;
        k++;
        room -= sizeof(rec);
    }
    if ((s16)fn_80084E84(idx, ifp->mIf) <= 6) {
        fn_80084E00(idx, ifp->mIf, arg);
    }
    return n;
}

/* Removes interface idx's addresses and its routes. */
s32 fn_8008A6CC(s16 idx) {
    s32 unused0; /* frame filler */
    s32 unused1; /* frame filler */
    In4State *st = (In4State *)lbl_804A22A0;
    In4If *ifp;
    In4Addr *a;
    In4Addr *next;
    In4Route *r;
    u32 gate;
    u32 dst;
    s16 i;
    s16 n;
    s16 k;
    s16 ok;

    if (idx < 0 || idx >= st->mIfCount) {
        return -0x109;
    }
    ifp = &st->mIfs[idx];
    if (ifp->mState != 1) {
        return 0;
    }
    a = ifp->mAddrs;
    k = 0;
    while (a != 0 && k < st->mAddrMax) {
        if (fn_800852A8(idx) == 0) {
            if (st->mIfCount <= 0) {
                ok = 0;
            } else if (st->mIfs[0].mState != 1) {
                ok = 0;
            } else {
                gate = st->mIfs[0].mAddr;
                ok = 1;
            }
            if (ok != 0) {
                dst = a->mAddr;
                for (i = 0, r = st->mRoutes; i < st->mRouteCount; i++, r++) {
                    if ((r->mFlags & 1) && r->mDst == dst && r->mGate == gate && (r->mFlags2 & 1) == 1) {
                        r->mFlags = 0;
                        break;
                    }
                }
            }
        }
        fn_80084D64(idx, ifp->mIf, 2, &a->mAddr);
        next = a->mNext;
        a->mState = 0;
        a->mAddr = 0;
        a->mC = 0;
        a->m8 = 0;
        a->m10 = 0;
        k++;
        a->mNext = 0;
        a = next;
    }
    if (fn_800852A8(idx) == 0) {
        if (st->mIfCount <= 0) {
            ok = 0;
        } else if (st->mIfs[0].mState != 1) {
            ok = 0;
        } else {
            gate = st->mIfs[0].mAddr;
            ok = 1;
        }
        if (ok != 0) {
            dst = ifp->mAddr;
            for (i = 0, r = st->mRoutes; i < st->mRouteCount; i++, r++) {
                if ((r->mFlags & 1) && r->mDst == dst && r->mGate == gate && (r->mFlags2 & 1) == 1) {
                    r->mFlags = 0;
                    break;
                }
            }
        }
    }
    n = st->mRouteCount;
    r = st->mRoutes;
    while (n > 0) {
        if ((r->mFlags & 1) && r->mIf == idx) {
            r->mFlags = 0;
        }
        n--;
        r++;
    }
    fn_80085010(idx, ifp->mIf);
    ifp->mState = 0;
    ifp->mIf = 0;
    ifp->m4 = 0;
    ifp->mAddr = 0;
    ifp->m10 = 0;
    ifp->mC = 0;
    ifp->m14 = 0;
    ifp->mAddrs = 0;
    return 0;
}

s16 fn_8008A980(u32 arg0, s32 arg1, u32 arg2, s16 arg3) {
    u32 sp8;
    s16 temp_r3;
    s16 temp_r3_2;
    s16 temp_r3_3;
    s16 var_r23;
    s16 var_r28;
    s16 var_r4;
    u32 var_r26;
    u8 *temp_r27;
    u8 *var_r3;

    sp8 = arg0;
    if ((arg3 < 0) || (arg3 >= (s16) FIELD(lbl_804A22A0, s16 *, 2))) {
        return -0x109;
    }
    temp_r27 = FIELD(lbl_804A22A0, u8 **, 0xC) + (arg3 * 0x1C);
    if ((s16) FIELD(temp_r27, s16 *, 0) == 1) {
        return -2;
    }
    FIELD(temp_r27, s16 *, 0) = 1;
    FIELD(temp_r27, s16 *, 2) = fn_80085090(arg3, 0x800, 4, &sp8);
    if ((s16) FIELD(temp_r27, s16 *, 2) < 0) {
        FIELD(temp_r27, s16 *, 0) = 0;
        return FIELD(temp_r27, s16 *, 2);
    }
    if ((sp8 == 0) && ((u32) (arg1 + 0x10000) == -1U)) {
        var_r28 = 1;
    } else {
        var_r28 = 0;
    }
    FIELD(temp_r27, u32 *, 8) = sp8;
    FIELD(temp_r27, s32 *, 0x10) = (s32) (sp8 & arg1);
    if (arg2 != 0) {
        FIELD(temp_r27, u32 *, 0xC) = arg2;
    } else {
        FIELD(temp_r27, u32 *, 0xC) = (u32) (FIELD(temp_r27, s32 *, 0x10) | ~arg1);
    }
    FIELD(temp_r27, s32 *, 0x14) = arg1;
    temp_r3_3 = fn_80084F54(arg3, FIELD(temp_r27, s16 *, 2));
    if (temp_r3_3 < (s16) FIELD(lbl_804A22A0, s16 *, 6)) {
        FIELD(temp_r27, s16 *, 0) = 0;
        return -6;
    }
    FIELD(temp_r27, s16 *, 4) = temp_r3_3;
    var_r23 = 0;
    FIELD(temp_r27, s32 *, 0x18) = 0;
    var_r26 = -1U;
    if ((fn_800852A8(arg3) == 0) && (var_r28 == 0)) {
        if ((s16) FIELD(lbl_804A22A0, s16 *, 2) <= 0) {

        } else if ((s16) FIELD(FIELD(lbl_804A22A0, u8 **, 0xC), s16 *, 0) != 1) {

        } else {
            var_r26 = FIELD(FIELD(lbl_804A22A0, u8 **, 0xC), u32 *, 8);
            var_r23 = 1;
        }
        if (var_r23 != 0) {
            temp_r3_2 = fn_8008AEF8(sp8, -1, var_r26, 0, 1, 0);
            if (temp_r3_2 < 0) {
                fn_80085010(arg3, FIELD(temp_r27, s16 *, 2));
                FIELD(temp_r27, s16 *, 0) = 0;
                FIELD(temp_r27, s16 *, 2) = 0;
                FIELD(temp_r27, s16 *, 4) = 0;
                FIELD(temp_r27, u32 *, 8) = 0U;
                FIELD(temp_r27, s32 *, 0x10) = 0;
                FIELD(temp_r27, u32 *, 0xC) = 0U;
                FIELD(temp_r27, s32 *, 0x14) = 0;
                return temp_r3_2;
            }
        }
        goto block_26;
    }
block_26:
    temp_r3 = fn_8008AEF8(sp8 & arg1, arg1, sp8, 0, 1, 0);
    if (temp_r3 < 0) {
        if ((fn_800852A8(arg3) == 0) && ((u32) (var_r26 + 0x10000) != -1U) && (var_r28 == 0)) {
            var_r4 = 0;
            var_r3 = FIELD(lbl_804A22A0, u8 **, 8);
loop_37:
            if (var_r4 < (s16) FIELD(lbl_804A22A0, s16 *, 0)) {
                if ((FIELD(var_r3, u16 *, 0) & 1) && ((u32) FIELD(var_r3, u32 *, 4) == sp8) && ((u32) FIELD(var_r3, u32 *, 0xC) == var_r26) && ((s32) (FIELD(var_r3, s16 *, 0x12) & 1) == 1)) {
                    FIELD(var_r3, u16 *, 0) = 0U;
                } else {
                    var_r4 += 1;
                    var_r3 += 0x14;
                    goto loop_37;
                }
            }
        }
        fn_80085010(arg3, FIELD(temp_r27, s16 *, 2));
        FIELD(temp_r27, s16 *, 0) = 0;
        FIELD(temp_r27, s16 *, 2) = 0;
        FIELD(temp_r27, s16 *, 4) = 0;
        FIELD(temp_r27, u32 *, 8) = 0U;
        FIELD(temp_r27, s32 *, 0x10) = 0;
        FIELD(temp_r27, u32 *, 0xC) = 0U;
        FIELD(temp_r27, s32 *, 0x14) = 0;
        return temp_r3;
    }
    return 0;
}

s32 fn_8008AC64(u32 arg0, u32 arg1) {
    if (fn_8008AC98(arg0, arg1) != 0U) {
        return 1;
    }
    return 0;
}

u8 *fn_8008AC98(u32 arg0, u32 arg1) {
    s16 var_r9;
    u16 temp_r8;
    u32 temp_r0;
    u32 temp_r6;
    u8 *var_r10;
    u8 *var_r11;
    u8 *var_r12;
    u8 *var_r31;

    var_r11 = NULL;
    var_r10 = FIELD(lbl_804A22A0, u8 **, 8);
    var_r12 = NULL;
    var_r31 = NULL;
    var_r9 = 0;
loop_21:
    if (var_r9 >= (s16) FIELD(lbl_804A22A0, s16 *, 0)) {
        if (var_r11 != NULL) {
            return var_r11;
        }
        if (var_r12 != NULL) {
            return var_r12;
        }
        if (var_r31 != NULL) {
            return var_r31;
        }
        return NULL;
    }
    temp_r8 = FIELD(var_r10, u16 *, 0);
    temp_r6 = arg0 & FIELD(var_r10, s32 *, 8);
    if (temp_r8 & 1) {
        if ((temp_r8 & 4) && ((u32) FIELD(var_r10, u32 *, 4) == arg0)) {
            return var_r10;
        }
        if ((temp_r8 & 8) && ((s16) FIELD(var_r10, s16 *, 0x12) == 1)) {
            if (((u32) (arg0 + 0x10000) == -1U) || (arg0 == 0)) {
                if ((u32) FIELD(var_r10, u32 *, 0xC) == arg1) {
                    var_r11 = var_r10;
                } else {
                    goto block_13;
                }
            } else if ((u32) FIELD(var_r10, u32 *, 4) == temp_r6) {
                var_r11 = var_r10;
            } else {
                goto block_13;
            }
        } else {
block_13:
            if (temp_r8 & 2) {
                temp_r0 = FIELD(var_r10, u32 *, 4);
                if (temp_r0 == 0U) {
                    if (var_r31 == NULL) {
                        var_r31 = var_r10;
                    }
                } else if ((temp_r0 == temp_r6) && (var_r12 == NULL)) {
                    var_r12 = var_r10;
                }
            }
        }
        goto block_20;
    }
block_20:
    var_r9 += 1;
    var_r10 += 0x14;
    goto loop_21;
}

/* Applies an ICMP redirect: the routes through oldgw to dst (a host route
 * with flags & 4, else a network one) go through gw instead; a default
 * route through oldgw gets a new host route. */
s32 fn_8008ADD0(u32 dst, u32 gw, s32 mask, u16 flags, u32 oldgw) {
    In4State *st = (In4State *)lbl_804A22A0;
    s16 n;
    s16 i;
    s16 dflt;
    In4Route *r;

    dflt = 0;
    i = 0;
    r = st->mRoutes;
    n = st->mRouteCount;
    for (; i < n; i++, r++) {
        if (!(r->mFlags & 1) || r->mGate != oldgw) {
            continue;
        }
        if (r->mDst == 0) {
            flags |= 2;
            dflt = 1;
            continue;
        }
        if (flags & 4) {
            if (!r->mFlags & 4) {
                continue;
            }
            if (r->mDst != dst) {
                continue;
            }
            r->mFlags = flags | 0x20;
            r->mGate = gw;
            return 0;
        }
        if (r->mFlags & 4) {
            continue;
        }
        if ((dst & r->mMask) != (r->mDst & mask)) {
            continue;
        }
        r->mFlags = flags | 0x10;
        r->mGate = gw;
        return 0;
    }
    if (dflt != 0 && (s16)fn_8008AEF8(dst, mask, gw, 1, 2, flags) != 0) {
        return -1;
    }
    return 0;
}

s16 fn_8008AEF8(u32 arg0, u32 arg1, u32 arg2, s16 arg3, u8 arg4, u16 arg5) {
    s16 var_r11;
    s16 var_r12;
    s16 var_r28;
    s16 var_r29;
    s16 var_r29_2;
    s16 var_r30_2;
    u8 *var_r10;
    u8 *var_r28_2;
    u8 *var_r28_3;
    u8 *var_r29_3;
    u8 *var_r30;
    u8 *var_r31;

    var_r28 = 0;
    var_r10 = FIELD(lbl_804A22A0, u8 **, 0xC);
    var_r30 = var_r10;
loop_11:
    if (var_r28 >= (s16) FIELD(lbl_804A22A0, s16 *, 2)) {
        var_r28 = -1;
    } else if ((s16) FIELD(var_r30, s16 *, 0) == 1) {
        if ((u32) FIELD(var_r30, u32 *, 8) == arg2) {

        } else {
            var_r31 = FIELD(var_r30, u8 **, 0x18);
            var_r29 = 0;
loop_8:
            if ((var_r31 == NULL) || (var_r29 >= (s16) FIELD(lbl_804A22A0, s16 *, 4))) {
                goto block_10;
            }
            if ((u32) FIELD(var_r31, u32 *, 4) == arg2) {

            } else {
                var_r31 = FIELD(var_r31, u8 **, 0x14);
                var_r29 += 1;
                goto loop_8;
            }
        }
    } else {
block_10:
        var_r28 += 1;
        var_r30 += 0x1C;
        goto loop_11;
    }
    var_r12 = var_r28;
    if (var_r28 < 0) {
        var_r30_2 = 0;
loop_25:
        if (var_r30_2 >= (s16) FIELD(lbl_804A22A0, s16 *, 2)) {
            var_r30_2 = -1;
        } else if ((s16) FIELD(var_r10, s16 *, 0) == 1) {
            if ((u32) FIELD(var_r10, u32 *, 0x10) == (u32) (FIELD(var_r10, s32 *, 0x14) & arg2)) {

            } else {
                var_r28_2 = FIELD(var_r10, u8 **, 0x18);
                var_r29_2 = 0;
loop_22:
                if ((var_r28_2 == NULL) || (var_r29_2 >= (s16) FIELD(lbl_804A22A0, s16 *, 4))) {
                    goto block_24;
                }
                if ((u32) FIELD(var_r28_2, u32 *, 0xC) == (u32) (FIELD(var_r28_2, s32 *, 0x10) & arg2)) {

                } else {
                    var_r28_2 = FIELD(var_r28_2, u8 **, 0x14);
                    var_r29_2 += 1;
                    goto loop_22;
                }
            }
        } else {
block_24:
            var_r30_2 += 1;
            var_r10 += 0x1C;
            goto loop_25;
        }
        var_r12 = var_r30_2;
        if (var_r30_2 < 0) {
            return -2;
        }
        goto block_29;
    }
block_29:
    var_r28_3 = FIELD(lbl_804A22A0, u8 **, 8);
    var_r29_3 = NULL;
    var_r11 = 0;
loop_39:
    if (var_r11 >= (s16) FIELD(lbl_804A22A0, s16 *, 0)) {
        goto block_40;
    }
    if (FIELD(var_r28_3, u16 *, 0) & 1) {
        if (((u32) FIELD(var_r28_3, u32 *, 4) == arg0) && ((arg0 != 0U) || (arg1 != 0U) || (arg2 != 0) || (arg4 != 1))) {
            return -2;
        }
        var_r11 += 1;
        var_r28_3 += 0x14;
        goto loop_39;
    }
    var_r29_3 = var_r28_3;
block_40:
    if (var_r29_3 == NULL) {
        return -0x107;
    }
    FIELD(var_r29_3, u32 *, 4) = arg0;
    FIELD(var_r29_3, u32 *, 0xC) = arg2;
    FIELD(var_r29_3, s16 *, 0x12) = (s16) arg4;
    FIELD(var_r29_3, s16 *, 0x10) = arg3;
    FIELD(var_r29_3, s16 *, 2) = var_r12;
    switch ((s32) arg4) {                           /* irregular */
    case 1:
        if ((u32) (arg1 + 0x10000) == -1U) {
            FIELD(var_r29_3, s16 *, 0) = 0xD;
        } else {
            FIELD(var_r29_3, s16 *, 0) = 9;
        }
        FIELD(var_r29_3, u32 *, 8) = arg1;
        break;
    case 2:
        FIELD(var_r29_3, s16 *, 0) = (s16) (arg5 | 1);
        if (arg5 & 4) {
            FIELD(var_r29_3, u32 *, 8) = -1U;
        } else {
            FIELD(var_r29_3, u32 *, 8) = arg1;
        }
        break;
    case 3:
        FIELD(var_r29_3, s16 *, 0) = 0xB;
        FIELD(var_r29_3, u32 *, 8) = arg1;
        break;
    default:
        if ((u32) (arg1 + 0x10000) == -1U) {
            FIELD(var_r29_3, s16 *, 0) = 0xF;
        } else {
            FIELD(var_r29_3, s16 *, 0) = 0xB;
        }
        FIELD(var_r29_3, u32 *, 8) = arg1;
        break;
    }
    return 0;
}

/* The interface that has address addr (-1: none). */
s16 fn_8008B19C(u32 addr) {
    In4State *st = (In4State *)lbl_804A22A0;
    s16 max;
    s16 i;
    s16 n;
    s16 k;
    In4If *ifp;
    In4Addr *a;

    ifp = st->mIfs;
    i = 0;
    max = st->mAddrMax;
    n = st->mIfCount;
    for (; i < n; i++, ifp++) {
        if (ifp->mState == 1) {
            if (ifp->mAddr == addr) {
                return i;
            }
            for (a = ifp->mAddrs, k = 0; a != 0 && k < max; a = a->mNext, k++) {
                if (a->mAddr == addr) {
                    return i;
                }
            }
        }
    }
    return -1;
}

s32 fn_8008B230(s32 arg0) {
    if ((u32) ((arg0 & 0xFF000000) + 0x81000000) == 0U) {
        return 1;
    }
    return 0;
}

s32 fn_8008B250(u32 arg0, s16 arg1) {
    s16 *var_r4;

    if ((arg1 < 0) || (arg1 >= (s16) FIELD(lbl_804A22A0, s16 *, 2))) {
        var_r4 = NULL;
    } else {
        var_r4 = (s16 *)(FIELD(lbl_804A22A0, s32 *, 0xC) + (arg1 * 0x1C));
        if ((s16) *var_r4 != 1) {
            var_r4 = NULL;
        }
    }
    if (var_r4 == NULL) {
        return 0;
    }
    if (((u32) FIELD(var_r4, u32 *, 8) == 0U) || ((u32) (arg0 + 0x10000) == -1U) || (arg0 == (u32) FIELD(var_r4, u32 *, 0xC))) {
        return 1;
    }
    return 0;
}

s32 fn_8008B2D8(u32 arg0) {
    if (arg0 == 0U) {
        return 1;
    }
    return 0;
}

s32 fn_8008B2F0(s16 arg0) {
    s16 *var_r3;

    if ((arg0 < 0) || (arg0 >= (s16) FIELD(lbl_804A22A0, s16 *, 2))) {
        var_r3 = NULL;
    } else {
        var_r3 = (s16 *)(FIELD(lbl_804A22A0, s32 *, 0xC) + (arg0 * 0x1C));
        if ((s16) *var_r3 != 1) {
            var_r3 = NULL;
        }
    }
    if (var_r3 != NULL) {
        return 1;
    }
    return 0;
}

s16 *fn_8008B34C(s16 arg0) {
    s16 *temp_r3;

    if ((arg0 < 0) || (arg0 >= (s16) FIELD(lbl_804A22A0, s16 *, 2))) {
        return NULL;
    }
    temp_r3 = (s16 *)(FIELD(lbl_804A22A0, s32 *, 0xC) + (arg0 * 0x1C));
    if ((s16) *temp_r3 != 1) {
        return NULL;
    }
    return temp_r3;
}

s32 fn_8008B394(s32 arg0, s32 arg1) {
    s32 temp_r0;

    temp_r0 = arg0 - arg1;
    if (temp_r0 < 0) {
        return -1;
    }
    if (temp_r0 > 0) {
        return 1;
    }
    return 0;
}
