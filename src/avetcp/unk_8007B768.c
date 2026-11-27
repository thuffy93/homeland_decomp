/* AVE-TCP: unk_8007B768 (m2c draft; see docs/avetcp.md). Names are placeholders.
 * NONMATCHING: m2c draft. */
#include "avetcp/avetcp.h"

/* still largely m2c output: fields are reached by offset */
#define FIELD(expr, type_ptr, offset) (((type_ptr)(expr))[(offset) / sizeof(*(type_ptr)0)])
#define FIELD_B(expr, type_ptr, offset) (*(type_ptr)((s8*)(expr) + (offset)))

extern s16 lbl_804D8B50;
extern u8 lbl_800F5468[];
extern u8 lbl_800F5478[];
extern u8 lbl_804A0C90[];
extern u8 lbl_804D8B88;
extern u8 lbl_804D8B8C;

s32 fn_800722BC();
s32 fn_800722C0();
s32 fn_80073DF8();
s32 fn_80074940();
s32 fn_8007922C();
s16 fn_800793B0();

s32 fn_8007B768(u8 *arg0, u8 *arg1, s32 arg2);
s32 fn_8007B8C4(u8 *arg0, u8 *arg1, s32 arg2);
s32 fn_8007BA38(u8 *arg0, u8 *arg1, u32 arg2);
s16 fn_8007BBBC(u8 *arg0, u8 *arg1, s32 arg2);
s16 fn_8007BDA8(s32 arg0, u8 *arg1, u8 *arg2, u8 *arg3, s16 arg4);
u32 fn_8007C1E0(u8 *arg0);
void fn_8007C28C(u8 **arg0, u8 *arg1, u8 arg2, u8 arg3, s32 arg4);
s32 fn_8007C45C(u8 *arg0, s16 arg1);
void fn_8007C51C(void);
s32 fn_8007C544(void);
s16 fn_8007C570(u8 *arg0, s32 arg1, u16 arg2);
s32 *fn_8007C5D4(s32 arg0, u16 arg1);
u8 *fn_8007C640(u8 *arg0, s16 arg1);
s16 fn_8007C680(u8 **arg0, u8 *arg1, u16 arg2);
void fn_8007C760(u8 **arg0, u16 arg1);
u16 fn_8007C794(u8 *arg0);
u8 *fn_8007C79C(u16 arg0);
void fn_8007C7E0(u8 *arg0, u8 *arg1);
void fn_8007C96C(u8 *arg0, s32 arg1, u32 arg2);
void fn_8007CA5C(u8 *arg0);
void fn_8007CA9C(u8 *arg0, s32 arg1);
s32 fn_8007D590(u8 *p);
s32 fn_8007D5B0(u8 *p);
u8 *fn_8007D5DC(u8 *p, u16 v);
u8 *fn_8007D5F0(u8 *p, u32 v);

s32 fn_8007B768(u8 *arg0, u8 *arg1, s32 arg2) {
    u8 *st;
    s32 left;
    s16 k;
    s32 cursor;
    u8 opt[2];

    k = 0;
    cursor = arg2;
    st = *(u8 **)(arg0 + 0x30);
    left = *(s16 *)(arg1 + 2);
    if (arg1[1] != arg0[1]) {
        return -1;
    }
    while (left > 0 && fn_800793B0(opt, &cursor) != -1) {
        if ((left -= opt[1]) < 0) {
            return -1;
        }
        if (opt[0] <= 8 && (opt[0] < k || !(*(s16 *)(st + 0x1C) & (1 << opt[0])))) {
            return -1;
        }
        k = opt[1] - 2;
        while (k-- > 0) {
            if ((fn_8007C680((u8 **)&cursor, &lbl_804D8B8C, 1) != 1 ? -1 : (s16)lbl_804D8B8C) == -1) {
                return -1;
            }
        }
        k = opt[0];
        if (opt[0] <= 8 && (opt[0] != 3 || !(*(s16 *)(st + 0x1C) & (1 << opt[0])))) {
            *(s16 *)(st + 0x1C) &= ~(1 << opt[0]);
        }
    }
    return 0;
}

s32 fn_8007B8C4(u8 *arg0, u8 *arg1, s32 arg2) {
    u8 *st;
    u8 *st2;
    s32 left;
    s16 last;
    s32 cursor;
    u8 opt[2];
    s32 bit;
    s16 r;

    last = 0;
    cursor = arg2;
    st = st2 = *(u8 **)(arg0 + 0x30);
    left = *(s16 *)(arg1 + 2);
    if (arg1[1] != arg0[1]) {
        return -1;
    }
    while (left > 0 && fn_800793B0(opt, &cursor) != -1) {
        if ((left -= opt[1]) < 0) {
            return -1;
        }
        if (opt[0] <= 8) {
            if (opt[0] < last || !(*(s16 *)(st + 0x1C) & (1 << opt[0]))) {
                bit = 1 << opt[0];
                if (*(s16 *)(st + 0x1C) & bit) {
                    return -1;
                }
                *(s16 *)(st + 0x1C) |= bit;
                last = 9;
            } else {
                last = opt[0];
            }
        }
        r = fn_8007BDA8((s32)&cursor, st, st2, opt, 0);
        if (r == -1) {
            return -1;
        }
        if (r == 4 && opt[0] <= 8 && (opt[0] != 3 || !(*(s16 *)(st + 0x1C) & (1 << opt[0])))) {
            *(s16 *)(st + 0x1C) &= ~(1 << opt[0]);
        }
    }
    return 0;
}

s32 fn_8007BA38(u8 *arg0, u8 *arg1, u32 arg2) {
    u8 * sp1C;
    u8 * sp18;
    u32 sp10;
    s16 temp_r25;
    s16 var_r0;
    s16 var_r0_2;
    s16 var_r27;
    s16 var_r31;
    u8 * var_r29;
    u8 *var_r26;
    u8 *temp_r28;

    var_r31 = 0;
    sp10 = arg2;
    if ((u8) FIELD(arg1, u8 *, 1) != (u8) FIELD(arg0, u8 *, 1)) {
        return -1;
    }
    temp_r28 = FIELD(arg0, u8 **, 0x30);
    var_r29 = 0U;
    sp18 = 0U;
    sp18 = fn_8007C79C((u16)(0));
    if (sp18 == 0U) {

    } else {
        temp_r25 = FIELD(temp_r28, s16 *, 0x1C);
        var_r27 = 1;
        var_r26 = lbl_800F5468 + 1;
loop_8:
        if (var_r27 <= 8) {
            if (temp_r25 & (1 << var_r27)) {
                fn_8007C28C((u8 **)((u8*)&sp18), (u8 *)(temp_r28 + 0x1C), (u8) var_r27, (u8)(*var_r26), (s32)(0));
            }
            var_r26 += 1;
            var_r27 += 1;
            goto loop_8;
        }
        var_r29 = sp18;
    }
    sp1C = var_r29;
    if ((s16) FIELD(arg1, s16 *, 2) != (s32) fn_8007C794((u8 *)(sp1C))) {
        var_r31 = 1;
    } else {
loop_18:
        if (fn_8007C680((u8 **)((u8*)&sp1C), (u8 *)(&lbl_804D8B8C), (u16)(1)) != 1) {
            var_r0 = -1;
        } else {
            var_r0 = (s16) lbl_804D8B8C;
        }
        if (var_r0 != -1) {
            if (fn_8007C680((u8 **)((u8*)&sp10), (u8 *)(&lbl_804D8B8C), (u16)(1)) != 1) {
                var_r0_2 = -1;
            } else {
                var_r0_2 = (s16) lbl_804D8B8C;
            }
            if ((var_r0_2 == -1) || (var_r0_2 != var_r0)) {
                var_r31 = 1;
            } else {
                goto loop_18;
            }
        }
    }
    if (var_r31 != 0) {
        return -1;
    }
    return 0;
}

s16 fn_8007BBBC(u8 *arg0, u8 *arg1, s32 arg2) {
    u8 *st;
    s32 left;
    s16 res;
    u8 *self;
    u8 *pkt;
    s16 i;
    u8 *p;
    s16 mask;
    u8 *out;
    s32 cursor;
    u8 opt[2];
    s16 r;

    i = 0;
    self = arg0;
    pkt = arg1;
    res = 2;
    cursor = arg2;
    st = *(u8 **)(arg0 + 0x30);
    left = *(s16 *)(arg1 + 2);
    out = 0;
    *(s16 *)(st + 0x50) = i;
    out = fn_8007C79C(1);
    if (st[0x4D] != 0) {
        *(s16 *)(st + 0x58) = i;
        *(s16 *)(st + 0x50) |= 8;
    }
    while (left > 0 && fn_800793B0(opt, &cursor) != -1) {
        if ((left -= opt[1]) < 0) {
            return -1;
        }
        r = fn_8007BDA8((s32)&cursor, st, st + 0x34, opt, 1);
        if (r == -1) {
            return -1;
        }
        if (r < res) {
            continue;
        }
        if (r > res) {
            out = 0;
            res = r;
        }
        if (r != 4 && opt[0] <= 8) {
            *(s16 *)(st + 0x50) |= 1 << opt[0];
        }
        fn_8007C28C(&out, st + 0x50, opt[0], opt[1], (s32)&cursor);
    }
    mask = *(s16 *)(st + 0x38) & ~*(s16 *)(st + 0x50);
    if (res == 3) {
        if (self[6] != 0) {
            p = lbl_800F5468 + 1;
            for (i = 1; i <= 8; i++, p++) {
                if (mask & (1 << i)) {
                    fn_8007C28C(&out, st + 0x50, i, *p, 0);
                }
            }
            self[6]--;
        } else {
            res = 4;
        }
    }
    fn_8007922C(self, (u8)res, pkt[1], out);
    return (s16)(res != 2);
}

#define LCP_GET8(cur) (fn_8007C680((cur), &lbl_804D8B8C, 1) != 1 ? -1 : (s16)lbl_804D8B8C)
#define LCP_GET16(cur) (fn_8007C680((cur), &lbl_804D8B88, 2) != 2 ? -1 : (u16)fn_8007D590(&lbl_804D8B88))
#define LCP_GET32(cur) (fn_8007C680((cur), &lbl_804D8B88, 4) != 4 ? 0 : fn_8007D5B0(&lbl_804D8B88))

/* Checks one received LCP option against our settings (2: ack, 3: nak, 4: reject). */
s16 fn_8007BDA8(s32 arg0, u8 *arg1, u8 *arg2, u8 *arg3, s16 arg4) {
    s32 magic;
    s16 left;
    s16 res;

    res = 2;
    left = arg3[1] - 2;
    switch (arg3[0]) {
    case 1:
        *(s16 *)(arg2 + 0x1E) = LCP_GET16((u8 **)arg0);
        left -= 2;
        if (*(s16 *)(arg2 + 0x1E) < 0x80) {
            *(s16 *)(arg2 + 0x1E) = 0x80;
            res = 3;
        } else if (*(s16 *)(arg2 + 0x1E) > 0x1000) {
            *(s16 *)(arg2 + 0x1E) = 0x1000;
            res = 3;
        }
        if (arg4 != 0 && (*(s16 *)(arg2 + 4) & 2) && *(s16 *)(arg2 + 0x1E) > *(s16 *)(arg2 + 6)) {
            *(s16 *)(arg2 + 0x1E) = *(s16 *)(arg2 + 6);
            res = 3;
        }
        break;
    case 2:
        *(u32 *)(arg2 + 0x20) = LCP_GET32((u8 **)arg0);
        left -= 4;
        if (lbl_804D8B50 != 0) {
            res = 4;
            break;
        }
        if ((arg4 == 0 || (*(s16 *)(arg2 + 4) & 4)) &&
            *(u32 *)(arg2 + 0x20) != (*(u32 *)(arg2 + 0x20) | *(u32 *)(arg2 + 8))) {
            *(u32 *)(arg2 + 0x20) = *(u32 *)(arg2 + 0x20) | *(u32 *)(arg2 + 8);
            res = 3;
        }
        break;
    case 3:
        *(u16 *)(arg2 + 0x24) = LCP_GET16((u8 **)arg0);
        left -= 2;
        if (*(u16 *)(arg2 + 0x24) == 0xC223) {
            *(s8 *)(arg2 + 0x30) = LCP_GET8((u8 **)arg0);
            left -= 1;
        }
        if (arg2[0x19] != 0) {
            if (*(u16 *)(arg2 + 0x24) == 0xC023 || (*(u16 *)(arg2 + 0x24) == 0xC223 && (s32)arg2[0x30] == 5)) {
                *(u16 *)(arg2 + 0xC) = *(u16 *)(arg2 + 0x24);
                arg2[0x18] = arg2[0x30];
                break;
            }
            *(u16 *)(arg2 + 0x24) = 0xC023;
            arg2[0x30] = 0;
            res = 3;
            arg3[1] = 4;
            while (left > 0) {
                left--;
                if (LCP_GET8((u8 **)arg0) == -1) {
                    return -1;
                }
            }
            break;
        }
        if (*(u16 *)(arg2 + 0x24) != *(u16 *)(arg2 + 0xC) ||
            (*(u16 *)(arg2 + 0x24) == 0xC223 && *(s8 *)(arg2 + 0x30) != *(s8 *)(arg2 + 0x18))) {
            *(u16 *)(arg2 + 0x24) = *(u16 *)(arg2 + 0xC);
            res = 3;
            arg2[0x30] = arg2[0x18];
        }
        break;
    case 5:
        *(u32 *)(arg2 + 0x28) = LCP_GET32((u8 **)arg0);
        left -= 4;
        if (*(u32 *)(arg2 + 0x28) == 0 || *(u32 *)(arg1 + 0x5C) == *(u32 *)(arg1 + 0x28)) {
            fn_80073DF8(&magic);
            res = 3;
            *(u32 *)(arg2 + 0x28) += magic;
        }
        break;
    case 7:
        if (!(*(s16 *)arg2 & 0x80)) {
            res = 4;
        }
        break;
    case 8:
        if (lbl_804D8B50 != 0) {
            res = 4;
        } else if (!(*(s16 *)arg2 & 0x100)) {
            res = 4;
        }
        break;
    case 0:
        res = 4;
        break;
    default:
        res = 4;
        break;
    }
    if (arg3[0] > 8 || !(*(s16 *)arg2 & (1 << arg3[0]))) {
        res = 4;
    }
    if (left < 0) {
        return -1;
    }
    if (arg4 == 0 && left > 0) {
        while (left-- > 0) {
            if (LCP_GET8((u8 **)arg0) == -1) {
                return -1;
            }
        }
    }
    return res;
}

u32 fn_8007C1E0(u8 *arg0) {
    u8 * sp10;
    s16 temp_r28;
    s16 var_r30;
    u8 *var_r29;
    u8 *temp_r27;

    temp_r27 = FIELD(arg0, u8 **, 0x30);
    sp10 = 0U;
    sp10 = fn_8007C79C((u16)(0));
    if (sp10 == 0U) {
        return 0U;
    }
    temp_r28 = FIELD(temp_r27, s16 *, 0x1C);
    var_r30 = 1;
    var_r29 = lbl_800F5468 + 1;
loop_6:
    if (var_r30 <= 8) {
        if (temp_r28 & (1 << var_r30)) {
            fn_8007C28C((u8 **)((u8*)&sp10), (u8 *)(temp_r27 + 0x1C), (u8) var_r30, (u8)(*var_r29), (s32)(0));
        }
        var_r29 += 1;
        var_r30 += 1;
        goto loop_6;
    }
    return (s32) sp10;
}

void fn_8007C28C(u8 **arg0, u8 *arg1, u8 arg2, u8 arg3, s32 arg4) {
    s16 var_r0;
    s16 var_r30;
    s32 temp_cr0_gt;
    u8 *var_r27;
    u8 var_r28;
    u8 *temp_r27;
    u8 *temp_r31;

    var_r28 = arg3;
    var_r30 = arg3 - 2;
    if (((void *) *arg0 != NULL) || (*arg0 = fn_8007C79C(1), (((void *) *arg0 == NULL) == 0))) {
        temp_r31 = *arg0;
        temp_r27 = (u8 *) (FIELD(temp_r31, s32 *, 0) + FIELD(temp_r31, u16 *, 4));
        FIELD(temp_r27, u8 *, 0) = arg2;
        FIELD(temp_r27, u8 *, 1) = var_r28;
        var_r27 = temp_r27 + 1 + 1;
        switch ((s32) arg2) {                       /* irregular */
        case 4:
            break;
        case 1:
            var_r27 = fn_8007D5DC(var_r27, FIELD(arg1, u16 *, 2));
            var_r30 -= 2;
            break;
        case 2:
            var_r27 = fn_8007D5F0(var_r27, FIELD(arg1, s32 *, 4));
            var_r30 -= 4;
            break;
        case 3:
            var_r27 = fn_8007D5DC(var_r27, FIELD(arg1, u16 *, 8));
            var_r30 -= 2;
            if ((u16) FIELD(arg1, u16 *, 8) == -0x3DDDU) {
                FIELD(temp_r27, u8 *, 1) = 5U;
                *var_r27 = FIELD(arg1, u8 *, 0x14);
                var_r27 += 1;
                if (var_r28 == 4) {
                    var_r28 += 1;
                }
                var_r30 = 0;
            }
            if ((u16) FIELD(arg1, u16 *, 8) == -0x3FDDU) {
                FIELD(temp_r27, u8 *, 1) = 4U;
                if (var_r28 == 5) {
                    var_r28 -= 1;
                }
                var_r30 = 0;
            }
            break;
        case 5:
            var_r27 = fn_8007D5F0(var_r27, FIELD(arg1, s32 *, 0xC));
            var_r30 -= 4;
            break;
        }
loop_26:
        temp_cr0_gt = var_r30 > 0;
        var_r30 -= 1;
        if (temp_cr0_gt != 0) {
            if (fn_8007C680((u8 **)(arg4), (u8 *)(&lbl_804D8B8C), (u16)(1)) != 1) {
                var_r0 = -1;
            } else {
                var_r0 = (s16) lbl_804D8B8C;
            }
            *var_r27 = (u8) var_r0;
            var_r27 += 1;
            goto loop_26;
        }
        FIELD(temp_r31, u16 *, 4) = (u16) (FIELD(temp_r31, u16 *, 4) + var_r28);
    }
}

s32 fn_8007C45C(u8 *arg0, s16 arg1) {
    switch (arg1) {                                 /* irregular */
    case 0:
        FIELD(arg0, s16 *, 4) = (s16) (FIELD(arg0, s16 *, 4) | 8);
        FIELD(arg0, s16 *, 0xC) = 0xC023;
        return 0;
    case 1:
        FIELD(arg0, s16 *, 4) = (s16) (FIELD(arg0, s16 *, 4) & 0xFFFFFFF7);
        FIELD(arg0, s8 *, 0x19) = 0;
        /* Duplicate return node #9. Try simplifying control flow for better match */
        return 0;
    case 2:
        FIELD(arg0, s16 *, 4) = (s16) (FIELD(arg0, s16 *, 4) | 8);
        FIELD(arg0, s16 *, 0xC) = 0xC223;
        FIELD(arg0, s8 *, 0x18) = 5;
        FIELD(arg0, s8 *, 0x19) = 0;
        /* Duplicate return node #9. Try simplifying control flow for better match */
        return 0;
    case 4:
        FIELD(arg0, s16 *, 4) = (s16) (FIELD(arg0, s16 *, 4) | 8);
        FIELD(arg0, s16 *, 0xC) = 0xC223;
        FIELD(arg0, s8 *, 0x18) = 5;
        FIELD(arg0, s8 *, 0x19) = 1;
        /* Duplicate return node #9. Try simplifying control flow for better match */
        return 0;
    default:
        return 1;
    }
}

void fn_8007C51C(void) {
    fn_800722BC(lbl_804A0C90);
}

s32 fn_8007C544(void) {
    fn_800722C0(lbl_804A0C90);
    return 0;
}

s16 fn_8007C570(u8 *arg0, s32 arg1, u16 arg2) {
    u16 var_r4;

    if (arg1 == 0) {
        return 0;
    }
    var_r4 = FIELD(arg0, u16 *, 4);
    if (var_r4 < arg2) {

    } else {
        var_r4 = arg2;
    }
    fn_80074960((void*)(arg1), (const void*)(FIELD(arg0, s32 *, 0)), (u32)((s16) var_r4));
    return (s16) var_r4;
}

s32 *fn_8007C5D4(s32 arg0, u16 arg1) {
    s32 *temp_r31;

    FIELD(FIELD(lbl_804A0C90, s32 **, 0xC), s32 *, 0) = (s32) ((u8 *) FIELD(lbl_804A0C90, s32 **, 0xC) + ((FIELD(lbl_804A0C90, s32 *, 0) + 0x83) & 0xFFFFFFFC));
    temp_r31 = FIELD(lbl_804A0C90, s32 **, 0xC);
    fn_80074960((void *) FIELD(temp_r31, s32 *, 0), (const void *) arg0, arg1);
    FIELD(temp_r31, u16 *, 4) = arg1;
    return temp_r31;
}

u8 *fn_8007C640(u8 *arg0, s16 arg1) {
    u32 temp_r6;

    if (arg0 != NULL) {
        temp_r6 = FIELD(arg0, s32 *, 0);
        if ((s32) (temp_r6 - (u32) (arg0 + 8)) >= arg1) {
            FIELD(arg0, s32 *, 0) = (s32) (temp_r6 - arg1);
            FIELD(arg0, u16 *, 4) = (u16) (FIELD(arg0, u16 *, 4) + arg1);
            return arg0;
        }
    }
    return NULL;
}

typedef struct BufPiece {
    u8 *mData;
    u16 mLen;
} BufPiece;

/* Reads len bytes from a list of pieces into dst (NULL: skip them); returns the count. */
s16 fn_8007C680(u8 **arg0, u8 *arg1, u16 arg2) {
    BufPiece **list = (BufPiece **)arg0;
    u16 n;
    BufPiece *p;
    s16 total = 0;

    if (list == NULL) {
        return 0;
    }
    while (arg2 != 0 && (p = *list) != NULL) {
        n = (arg2 < p->mLen) ? arg2 : p->mLen;
        if (arg1 != NULL) {
            if ((s16)n == 1) {
                *arg1 = *p->mData;
            } else if ((s16)n > 1) {
                fn_80074960(arg1, p->mData, (s16)n);
            }
            arg1 += (s16)n;
        }
        total += n;
        p->mData += (s16)n;
        arg2 -= n;
        p->mLen -= n;
        if (p->mLen == 0) {
            arg2 = 0;
        }
    }
    return total;
}

void fn_8007C760(u8 **arg0, u16 arg1) {
    u8 *temp_r5;

    if (arg0 != NULL) {
        temp_r5 = *arg0;
        if (temp_r5 == NULL) {
            return;
        }
        if ((arg1 != 0) && ((u16) FIELD(temp_r5, u16 *, 4) >= arg1)) {
            FIELD(temp_r5, u16 *, 4) = arg1;
        }
    }
}

u16 fn_8007C794(u8 *arg0) {
    return FIELD(arg0, u16 *, 4);
}

u8 *fn_8007C79C(u16 arg0) {
    u8 *temp_r5;

    temp_r5 = (u8 *) (FIELD(lbl_804A0C90, s32 *, 4) + (arg0 * FIELD(lbl_804A0C90, s16 *, 0xA) * 4));
    FIELD(temp_r5, s32 *, 0) = (s32) (temp_r5 + ((FIELD(lbl_804A0C90, s32 *, 0) + 0x83) & 0xFFFFFFFC));
    FIELD(temp_r5, s16 *, 4) = 0;
    return temp_r5;
}

void fn_8007C7E0(u8 *arg0, u8 *arg1) {
    s8 sp17;
    u8 sp16;
    u8 sp15;
    s8 sp14;
    s8 sp13;
    u8 sp12;
    u8 sp11;
    s8 sp10;
    s32 var_r0;
    u32 temp_r0;

    sp10 = (s8) FIELD(arg1, u32 *, 0x10);
    sp11 = (u8) ((u32) FIELD(arg1, u32 *, 0x10) >> 8U);
    sp12 = (u8) ((u32) FIELD(arg1, u32 *, 0x10) >> 0x10U);
    sp13 = (s8) ((u32) FIELD(arg1, u32 *, 0x10) >> 0x18U);
    sp14 = (s8) FIELD(arg1, u32 *, 0x14);
    sp15 = (u8) ((u32) FIELD(arg1, u32 *, 0x14) >> 8U);
    sp16 = (u8) ((u32) FIELD(arg1, u32 *, 0x14) >> 0x10U);
    sp17 = (s8) ((u32) FIELD(arg1, u32 *, 0x14) >> 0x18U);
    temp_r0 = ((u32) FIELD(arg1, u32 *, 0x10) >> 3U) & 0x3F;
    if (temp_r0 < 0x38U) {
        var_r0 = 0x38 - temp_r0;
    } else {
        var_r0 = 0x78 - temp_r0;
    }
    fn_8007C96C((u8 *)(arg1), (s32)(lbl_800F5478), (u32)(var_r0));
    fn_8007C96C((u8 *)(arg1), (s32)((u8*)&sp10), (u32)(8));
    FIELD(arg0, s8 *, 0) = (s8) FIELD(arg1, u32 *, 0);
    FIELD(arg0, u8 *, 1) = (u8) ((u32) FIELD(arg1, u32 *, 0) >> 8U);
    FIELD(arg0, u8 *, 2) = (u8) ((u32) FIELD(arg1, u32 *, 0) >> 0x10U);
    FIELD(arg0, s8 *, 3) = (s8) ((u32) FIELD(arg1, u32 *, 0) >> 0x18U);
    FIELD(arg0, s8 *, 4) = (s8) FIELD(arg1, u32 *, 4);
    FIELD(arg0, u8 *, 5) = (u8) ((u32) FIELD(arg1, u32 *, 4) >> 8U);
    FIELD(arg0, u8 *, 6) = (u8) ((u32) FIELD(arg1, u32 *, 4) >> 0x10U);
    FIELD(arg0, s8 *, 7) = (s8) ((u32) FIELD(arg1, u32 *, 4) >> 0x18U);
    FIELD(arg0, s8 *, 8) = (s8) FIELD(arg1, u32 *, 8);
    FIELD(arg0, u8 *, 9) = (u8) ((u32) FIELD(arg1, u32 *, 8) >> 8U);
    FIELD(arg0, u8 *, 0xA) = (u8) ((u32) FIELD(arg1, u32 *, 8) >> 0x10U);
    FIELD(arg0, s8 *, 0xB) = (s8) ((u32) FIELD(arg1, u32 *, 8) >> 0x18U);
    FIELD(arg0, s8 *, 0xC) = (s8) FIELD(arg1, u32 *, 0xC);
    FIELD(arg0, u8 *, 0xD) = (u8) ((u32) FIELD(arg1, u32 *, 0xC) >> 8U);
    FIELD(arg0, u8 *, 0xE) = (u8) ((u32) FIELD(arg1, u32 *, 0xC) >> 0x10U);
    FIELD(arg0, s8 *, 0xF) = (s8) ((u32) FIELD(arg1, u32 *, 0xC) >> 0x18U);
    fn_80074940(arg1, 0, 0x58);
}

void fn_8007C96C(u8 *arg0, s32 arg1, u32 arg2) {
    s32 var_r5;
    u32 temp_r0;
    u32 temp_r3;
    u32 temp_r4;
    u32 temp_r5;
    u32 var_r31;

    temp_r5 = arg2 * 8;
    temp_r3 = FIELD(arg0, u32 *, 0x10);
    temp_r0 = temp_r3 + temp_r5;
    FIELD(arg0, u32 *, 0x10) = temp_r0;
    var_r5 = (temp_r3 >> 3U) & 0x3F;
    if (temp_r0 < temp_r5) {
        FIELD(arg0, s32 *, 0x14) = (s32) (FIELD(arg0, s32 *, 0x14) + 1);
    }
    temp_r4 = 0x40 - var_r5;
    FIELD(arg0, s32 *, 0x14) = (s32) (FIELD(arg0, s32 *, 0x14) + (arg2 >> 0x1DU));
    var_r31 = temp_r4;
    if (arg2 >= temp_r4) {
        fn_80074960((void*)(arg0 + (var_r5 + 0x18)), (const void*)(arg1), (u32)(var_r31));
        fn_8007CA9C((u8 *)(arg0), (s32)(arg0 + 0x18));
loop_5:
        if ((u32) (var_r31 + 0x3F) < arg2) {
            fn_8007CA9C(arg0, arg1 + var_r31);
            var_r31 += 0x40;
            goto loop_5;
        }
        var_r5 = 0;
    } else {
        var_r31 = 0U;
    }
    fn_80074960((void*)(arg0 + (var_r5 + 0x18)), (const void*)(arg1 + var_r31), (u32)(arg2 - var_r31));
}

void fn_8007CA5C(u8 *arg0) {
    FIELD(arg0, s32 *, 0x14) = 0;
    FIELD(arg0, s32 *, 0x10) = 0;
    FIELD(arg0, s32 *, 0) = 0x67452301;
    FIELD(arg0, s32 *, 4) = 0xEFCDAB89;
    FIELD(arg0, s32 *, 8) = 0x98BADCFE;
    FIELD(arg0, s32 *, 0xC) = 0x10325476;
}

/* MD5 (RFC 1321), for CHAP: the round functions and steps. */
#define MD5_F(x, y, z) (((x) & (y)) | ((~x) & (z)))
#define MD5_G(x, y, z) (((x) & (z)) | ((y) & (~z)))
#define MD5_H(x, y, z) ((x) ^ (y) ^ (z))
#define MD5_I(x, y, z) ((y) ^ ((x) | (~z)))
#define MD5_ROL(x, n) (((x) << (n)) | ((x) >> (32 - (n))))
#define MD5_FF(a, b, c, d, x, s, ac) { (a) += MD5_F((b), (c), (d)) + (x) + (u32)(ac); (a) = MD5_ROL((a), (s)); (a) += (b); }
#define MD5_GG(a, b, c, d, x, s, ac) { (a) += MD5_G((b), (c), (d)) + (x) + (u32)(ac); (a) = MD5_ROL((a), (s)); (a) += (b); }
#define MD5_HH(a, b, c, d, x, s, ac) { (a) += MD5_H((b), (c), (d)) + (x) + (u32)(ac); (a) = MD5_ROL((a), (s)); (a) += (b); }
#define MD5_II(a, b, c, d, x, s, ac) { (a) += MD5_I((b), (c), (d)) + (x) + (u32)(ac); (a) = MD5_ROL((a), (s)); (a) += (b); }

/* MD5Transform: one 64-byte block into the state. */
void fn_8007CA9C(u8 *arg0, s32 arg1) {
    u32 *state = (u32 *)arg0;
    u8 *block = (u8 *)arg1;
    u32 a = state[0], b = state[1], c = state[2], d = state[3], x[16];
    u32 i, j;

    for (i = 0, j = 0; j < 64; i++, j += 4) {
        x[i] = ((u32)block[j]) | (((u32)block[j + 1]) << 8) | (((u32)block[j + 2]) << 16) | (((u32)block[j + 3]) << 24);
    }

    MD5_FF(a, b, c, d, x[0], 7, 0xd76aa478);
    MD5_FF(d, a, b, c, x[1], 12, 0xe8c7b756);
    MD5_FF(c, d, a, b, x[2], 17, 0x242070db);
    MD5_FF(b, c, d, a, x[3], 22, 0xc1bdceee);
    MD5_FF(a, b, c, d, x[4], 7, 0xf57c0faf);
    MD5_FF(d, a, b, c, x[5], 12, 0x4787c62a);
    MD5_FF(c, d, a, b, x[6], 17, 0xa8304613);
    MD5_FF(b, c, d, a, x[7], 22, 0xfd469501);
    MD5_FF(a, b, c, d, x[8], 7, 0x698098d8);
    MD5_FF(d, a, b, c, x[9], 12, 0x8b44f7af);
    MD5_FF(c, d, a, b, x[10], 17, 0xffff5bb1);
    MD5_FF(b, c, d, a, x[11], 22, 0x895cd7be);
    MD5_FF(a, b, c, d, x[12], 7, 0x6b901122);
    MD5_FF(d, a, b, c, x[13], 12, 0xfd987193);
    MD5_FF(c, d, a, b, x[14], 17, 0xa679438e);
    MD5_FF(b, c, d, a, x[15], 22, 0x49b40821);

    MD5_GG(a, b, c, d, x[1], 5, 0xf61e2562);
    MD5_GG(d, a, b, c, x[6], 9, 0xc040b340);
    MD5_GG(c, d, a, b, x[11], 14, 0x265e5a51);
    MD5_GG(b, c, d, a, x[0], 20, 0xe9b6c7aa);
    MD5_GG(a, b, c, d, x[5], 5, 0xd62f105d);
    MD5_GG(d, a, b, c, x[10], 9, 0x2441453);
    MD5_GG(c, d, a, b, x[15], 14, 0xd8a1e681);
    MD5_GG(b, c, d, a, x[4], 20, 0xe7d3fbc8);
    MD5_GG(a, b, c, d, x[9], 5, 0x21e1cde6);
    MD5_GG(d, a, b, c, x[14], 9, 0xc33707d6);
    MD5_GG(c, d, a, b, x[3], 14, 0xf4d50d87);
    MD5_GG(b, c, d, a, x[8], 20, 0x455a14ed);
    MD5_GG(a, b, c, d, x[13], 5, 0xa9e3e905);
    MD5_GG(d, a, b, c, x[2], 9, 0xfcefa3f8);
    MD5_GG(c, d, a, b, x[7], 14, 0x676f02d9);
    MD5_GG(b, c, d, a, x[12], 20, 0x8d2a4c8a);

    MD5_HH(a, b, c, d, x[5], 4, 0xfffa3942);
    MD5_HH(d, a, b, c, x[8], 11, 0x8771f681);
    MD5_HH(c, d, a, b, x[11], 16, 0x6d9d6122);
    MD5_HH(b, c, d, a, x[14], 23, 0xfde5380c);
    MD5_HH(a, b, c, d, x[1], 4, 0xa4beea44);
    MD5_HH(d, a, b, c, x[4], 11, 0x4bdecfa9);
    MD5_HH(c, d, a, b, x[7], 16, 0xf6bb4b60);
    MD5_HH(b, c, d, a, x[10], 23, 0xbebfbc70);
    MD5_HH(a, b, c, d, x[13], 4, 0x289b7ec6);
    MD5_HH(d, a, b, c, x[0], 11, 0xeaa127fa);
    MD5_HH(c, d, a, b, x[3], 16, 0xd4ef3085);
    MD5_HH(b, c, d, a, x[6], 23, 0x4881d05);
    MD5_HH(a, b, c, d, x[9], 4, 0xd9d4d039);
    MD5_HH(d, a, b, c, x[12], 11, 0xe6db99e5);
    MD5_HH(c, d, a, b, x[15], 16, 0x1fa27cf8);
    MD5_HH(b, c, d, a, x[2], 23, 0xc4ac5665);

    MD5_II(a, b, c, d, x[0], 6, 0xf4292244);
    MD5_II(d, a, b, c, x[7], 10, 0x432aff97);
    MD5_II(c, d, a, b, x[14], 15, 0xab9423a7);
    MD5_II(b, c, d, a, x[5], 21, 0xfc93a039);
    MD5_II(a, b, c, d, x[12], 6, 0x655b59c3);
    MD5_II(d, a, b, c, x[3], 10, 0x8f0ccc92);
    MD5_II(c, d, a, b, x[10], 15, 0xffeff47d);
    MD5_II(b, c, d, a, x[1], 21, 0x85845dd1);
    MD5_II(a, b, c, d, x[8], 6, 0x6fa87e4f);
    MD5_II(d, a, b, c, x[15], 10, 0xfe2ce6e0);
    MD5_II(c, d, a, b, x[6], 15, 0xa3014314);
    MD5_II(b, c, d, a, x[13], 21, 0x4e0811a1);
    MD5_II(a, b, c, d, x[4], 6, 0xf7537e82);
    MD5_II(d, a, b, c, x[11], 10, 0xbd3af235);
    MD5_II(c, d, a, b, x[2], 15, 0x2ad7d2bb);
    MD5_II(b, c, d, a, x[9], 21, 0xeb86d391);

    state[0] += a;
    state[1] += b;
    state[2] += c;
    state[3] += d;
    fn_80074940(x, 0, sizeof(x));
}

/* Big-endian 16-bit read (each byte shifted into place one at a time). */
s32 fn_8007D590(u8 *p) {
    u16 v = *p++;
    v <<= 8;
    return v | *p;
}

/* Big-endian 32-bit read. */
s32 fn_8007D5B0(u8 *p) {
    u32 v = *p++;
    v <<= 8;
    v |= *p++;
    v <<= 8;
    v |= *p++;
    v <<= 8;
    return v | *p;
}

u8 *fn_8007D5DC(u8 *p, u16 v) {
    *p++ = v >> 8;
    *p++ = v;
    return p;
}

u8 *fn_8007D5F0(u8 *p, u32 v) {
    *p++ = v >> 24;
    *p++ = v >> 16;
    *p++ = v >> 8;
    *p++ = v;
    return p;
}
