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

void fn_8007CA9C(u8 *arg0, s32 arg1) {
    u8 sp10[0x3E];
    s32 *var_r18;
    s32 temp_r0_2;
    s32 temp_r0_4;
    s32 temp_r0_6;
    s32 temp_r10;
    s32 temp_r11;
    s32 temp_r12;
    s32 temp_r12_2;
    s32 temp_r12_3;
    s32 temp_r19_5;
    s32 temp_r19_6;
    s32 temp_r20;
    s32 temp_r20_11;
    s32 temp_r20_13;
    s32 temp_r20_15;
    s32 temp_r20_3;
    s32 temp_r20_5;
    s32 temp_r20_7;
    s32 temp_r20_9;
    s32 temp_r21;
    s32 temp_r21_11;
    s32 temp_r21_13;
    s32 temp_r21_15;
    s32 temp_r21_17;
    s32 temp_r21_3;
    s32 temp_r21_5;
    s32 temp_r21_7;
    s32 temp_r21_9;
    s32 temp_r22;
    s32 temp_r22_11;
    s32 temp_r22_13;
    s32 temp_r22_15;
    s32 temp_r22_3;
    s32 temp_r22_5;
    s32 temp_r22_7;
    s32 temp_r22_9;
    s32 temp_r23;
    s32 temp_r23_11;
    s32 temp_r23_13;
    s32 temp_r23_3;
    s32 temp_r23_5;
    s32 temp_r23_7;
    s32 temp_r23_9;
    s32 temp_r24;
    s32 temp_r24_11;
    s32 temp_r24_13;
    s32 temp_r24_3;
    s32 temp_r24_5;
    s32 temp_r24_7;
    s32 temp_r24_9;
    s32 temp_r25;
    s32 temp_r25_2;
    s32 temp_r25_4;
    s32 temp_r25_6;
    s32 temp_r25_8;
    s32 temp_r4;
    s32 temp_r4_3;
    s32 temp_r4_5;
    s32 temp_r5;
    s32 temp_r5_3;
    s32 temp_r5_5;
    s32 temp_r6;
    s32 temp_r6_3;
    s32 temp_r6_5;
    s32 temp_r7;
    s32 temp_r7_3;
    s32 temp_r7_5;
    s32 temp_r8;
    s32 temp_r8_3;
    s32 temp_r8_5;
    s32 temp_r9;
    s32 temp_r9_3;
    s32 var_ctr;
    s32 var_r12;
    u32 temp_r0;
    u32 temp_r0_3;
    u32 temp_r0_5;
    u32 temp_r0_7;
    u32 temp_r10_2;
    u32 temp_r11_2;
    u32 temp_r19_7;
    u32 temp_r20_10;
    u32 temp_r20_12;
    u32 temp_r20_14;
    u32 temp_r20_16;
    u32 temp_r20_2;
    u32 temp_r20_4;
    u32 temp_r20_6;
    u32 temp_r20_8;
    u32 temp_r21_10;
    u32 temp_r21_12;
    u32 temp_r21_14;
    u32 temp_r21_16;
    u32 temp_r21_18;
    u32 temp_r21_2;
    u32 temp_r21_4;
    u32 temp_r21_6;
    u32 temp_r21_8;
    u32 temp_r22_10;
    u32 temp_r22_12;
    u32 temp_r22_14;
    u32 temp_r22_16;
    u32 temp_r22_2;
    u32 temp_r22_4;
    u32 temp_r22_6;
    u32 temp_r22_8;
    u32 temp_r23_10;
    u32 temp_r23_12;
    u32 temp_r23_14;
    u32 temp_r23_2;
    u32 temp_r23_4;
    u32 temp_r23_6;
    u32 temp_r23_8;
    u32 temp_r24_10;
    u32 temp_r24_12;
    u32 temp_r24_14;
    u32 temp_r24_2;
    u32 temp_r24_4;
    u32 temp_r24_6;
    u32 temp_r24_8;
    u32 temp_r25_3;
    u32 temp_r25_5;
    u32 temp_r25_7;
    u32 temp_r25_9;
    u32 temp_r4_2;
    u32 temp_r4_4;
    u32 temp_r4_6;
    u32 temp_r5_2;
    u32 temp_r5_4;
    u32 temp_r5_6;
    u32 temp_r6_2;
    u32 temp_r6_4;
    u32 temp_r6_6;
    u32 temp_r7_2;
    u32 temp_r7_4;
    u32 temp_r8_2;
    u32 temp_r8_4;
    u32 temp_r9_2;
    u8 *temp_r19;
    u8 *temp_r19_2;
    u8 *temp_r19_3;
    u8 *temp_r19_4;

    var_ctr = 4;
    var_r12 = 0;
    var_r18 = (s32 *) sp10;
    temp_r11 = FIELD(arg0, s32 *, 4);
    temp_r5 = FIELD(arg0, s32 *, 8);
    temp_r6 = FIELD(arg0, s32 *, 0xC);
    do {
        temp_r19 = (u8 *) (arg1 + var_r12);
        temp_r12 = var_r12 + 4;
        temp_r19_2 = (u8 *) (arg1 + temp_r12);
        FIELD(var_r18, s32 *, 0) = (((((FIELD(temp_r19, u8 *, 0) & ~0xFF00) | ((FIELD(temp_r19, u8 *, 1) << 8) & 0xFF00)) & ~0xFF0000) | ((FIELD(temp_r19, u8 *, 2) << 0x10) & 0xFF0000)) & ~0xFF000000) | (FIELD(temp_r19, u8 *, 3) << 0x18);
        temp_r12_2 = temp_r12 + 4;
        temp_r19_3 = (u8 *) (arg1 + temp_r12_2);
        FIELD(var_r18, s32 *, 4) = (s32) ((((((FIELD(temp_r19_2, u8 *, 0) & ~0xFF00) | ((FIELD(temp_r19_2, u8 *, 1) << 8) & 0xFF00)) & ~0xFF0000) | ((FIELD(temp_r19_2, u8 *, 2) << 0x10) & 0xFF0000)) & ~0xFF000000) | (FIELD(temp_r19_2, u8 *, 3) << 0x18));
        temp_r12_3 = temp_r12_2 + 4;
        temp_r19_4 = (u8 *) (arg1 + temp_r12_3);
        FIELD(var_r18, s32 *, 8) = (s32) ((((((FIELD(temp_r19_3, u8 *, 0) & ~0xFF00) | ((FIELD(temp_r19_3, u8 *, 1) << 8) & 0xFF00)) & ~0xFF0000) | ((FIELD(temp_r19_3, u8 *, 2) << 0x10) & 0xFF0000)) & ~0xFF000000) | (FIELD(temp_r19_3, u8 *, 3) << 0x18));
        var_r12 = temp_r12_3 + 4;
        FIELD(var_r18, s32 *, 0xC) = (s32) ((((((FIELD(temp_r19_4, u8 *, 0) & ~0xFF00) | ((FIELD(temp_r19_4, u8 *, 1) << 8) & 0xFF00)) & ~0xFF0000) | ((FIELD(temp_r19_4, u8 *, 2) << 0x10) & 0xFF0000)) & ~0xFF000000) | (FIELD(temp_r19_4, u8 *, 3) << 0x18));
        var_r18 += 0x10;
        var_ctr -= 1;
    } while (var_ctr != 0);
    temp_r0 = (*(s32 *)sp10) + (((temp_r11 & temp_r5) | (temp_r6 & ~temp_r11)) + 0xD76AA478 + FIELD(arg0, s32 *, 0));
    temp_r4 = (((temp_r0 >> 0x19U) & ~0xFFFFFF80) | (temp_r0 << 7)) + temp_r11;
    temp_r6_2 = (*(u16 *)(sp10 + 0x4)) + (((temp_r4 & temp_r11) | (temp_r5 & ~temp_r4)) + 0xE8C7B756 + temp_r6);
    temp_r9 = (((temp_r6_2 >> 0x14U) & ~0xFFFFF000) | (temp_r6_2 << 0xC)) + temp_r4;
    temp_r5_2 = (*(u16 *)(sp10 + 0x8)) + (((temp_r9 & temp_r4) | (temp_r11 & ~temp_r9)) + 0x242070DB + temp_r5);
    temp_r6_3 = (((temp_r5_2 >> 0xFU) & ~0xFFFE0000) | (temp_r5_2 << 0x11)) + temp_r9;
    temp_r11_2 = (*(u16 *)(sp10 + 0xC)) + (((temp_r6_3 & temp_r9) | (temp_r4 & ~temp_r6_3)) + 0xC1BDCEEE + temp_r11);
    temp_r5_3 = (((temp_r11_2 >> 0xAU) & ~0xFFC00000) | (temp_r11_2 << 0x16)) + temp_r6_3;
    temp_r4_2 = (*(u16 *)(sp10 + 0x10)) + (((temp_r5_3 & temp_r6_3) | (temp_r9 & ~temp_r5_3)) + 0xF57C0FAF + temp_r4);
    temp_r0_2 = (((temp_r4_2 >> 0x19U) & ~0xFFFFFF80) | (temp_r4_2 << 7)) + temp_r5_3;
    temp_r9_2 = (*(u16 *)(sp10 + 0x14)) + (((temp_r0_2 & temp_r5_3) | (temp_r6_3 & ~temp_r0_2)) + 0x4787C62A + temp_r9);
    temp_r21 = (((temp_r9_2 >> 0x14U) & ~0xFFFFF000) | (temp_r9_2 << 0xC)) + temp_r0_2;
    temp_r6_4 = (*(u16 *)(sp10 + 0x18)) + (((temp_r21 & temp_r0_2) | (temp_r5_3 & ~temp_r21)) + 0xA8304613 + temp_r6_3);
    temp_r20 = (((temp_r6_4 >> 0xFU) & ~0xFFFE0000) | (temp_r6_4 << 0x11)) + temp_r21;
    temp_r5_4 = (*(u16 *)(sp10 + 0x1C)) + (((temp_r20 & temp_r21) | (temp_r0_2 & ~temp_r20)) + 0xFD469501 + temp_r5_3);
    temp_r22 = (((temp_r5_4 >> 0xAU) & ~0xFFC00000) | (temp_r5_4 << 0x16)) + temp_r20;
    temp_r0_3 = (*(u16 *)(sp10 + 0x20)) + (((temp_r22 & temp_r20) | (temp_r21 & ~temp_r22)) + 0x698098D8 + temp_r0_2);
    temp_r24 = (((temp_r0_3 >> 0x19U) & ~0xFFFFFF80) | (temp_r0_3 << 7)) + temp_r22;
    temp_r21_2 = (*(u16 *)(sp10 + 0x24)) + (((temp_r24 & temp_r22) | (temp_r20 & ~temp_r24)) + 0x8B44F7AF + temp_r21);
    temp_r23 = (((temp_r21_2 >> 0x14U) & ~0xFFFFF000) | (temp_r21_2 << 0xC)) + temp_r24;
    temp_r20_2 = (*(u16 *)(sp10 + 0x28)) + (((temp_r23 & temp_r24) | (temp_r22 & ~temp_r23)) + 0xFFFF5BB1 + temp_r20);
    temp_r21_3 = (((temp_r20_2 >> 0xFU) & ~0xFFFE0000) | (temp_r20_2 << 0x11)) + temp_r23;
    temp_r22_2 = (*(u16 *)(sp10 + 0x2C)) + (((temp_r21_3 & temp_r23) | (temp_r24 & ~temp_r21_3)) + 0x895CD7BE + temp_r22);
    temp_r20_3 = (((temp_r22_2 >> 0xAU) & ~0xFFC00000) | (temp_r22_2 << 0x16)) + temp_r21_3;
    temp_r24_2 = (*(u16 *)(sp10 + 0x30)) + (((temp_r20_3 & temp_r21_3) | (temp_r23 & ~temp_r20_3)) + 0x6B901122 + temp_r24);
    temp_r22_3 = (((temp_r24_2 >> 0x19U) & ~0xFFFFFF80) | (temp_r24_2 << 7)) + temp_r20_3;
    temp_r23_2 = (*(u16 *)(sp10 + 0x34)) + (((temp_r22_3 & temp_r20_3) | (temp_r21_3 & ~temp_r22_3)) + 0xFD987193 + temp_r23);
    temp_r24_3 = (((temp_r23_2 >> 0x14U) & ~0xFFFFF000) | (temp_r23_2 << 0xC)) + temp_r22_3;
    temp_r25 = ~(temp_r24_3 | temp_r24_3);
    temp_r21_4 = (*(u16 *)(sp10 + 0x38)) + (((temp_r24_3 & temp_r22_3) | (temp_r25 & temp_r20_3)) + 0xA679438E + temp_r21_3);
    temp_r23_3 = (((temp_r21_4 >> 0xFU) & ~0xFFFE0000) | (temp_r21_4 << 0x11)) + temp_r24_3;
    temp_r19_5 = ~(temp_r23_3 | temp_r23_3);
    temp_r20_4 = (*(u16 *)(sp10 + 0x3C)) + (((temp_r23_3 & temp_r24_3) | (temp_r19_5 & temp_r22_3)) + 0x49B40821 + temp_r20_3);
    temp_r21_5 = (((temp_r20_4 >> 0xAU) & ~0xFFC00000) | (temp_r20_4 << 0x16)) + temp_r23_3;
    temp_r22_4 = (*(u16 *)(sp10 + 0x4)) + (((temp_r21_5 & temp_r24_3) | (temp_r23_3 & temp_r25)) + 0xF61E2562 + temp_r22_3);
    temp_r20_5 = (((temp_r22_4 >> 0x1BU) & ~0xFFFFFFE0) | (temp_r22_4 << 5)) + temp_r21_5;
    temp_r24_4 = (*(u16 *)(sp10 + 0x18)) + (((temp_r20_5 & temp_r23_3) | (temp_r21_5 & temp_r19_5)) + 0xC040B340 + temp_r24_3);
    temp_r22_5 = (((temp_r24_4 >> 0x17U) & ~0xFFFFFE00) | (temp_r24_4 << 9)) + temp_r20_5;
    temp_r23_4 = (*(u16 *)(sp10 + 0x2C)) + (((temp_r22_5 & temp_r21_5) | (temp_r20_5 & ~temp_r21_5)) + 0x265E5A51 + temp_r23_3);
    temp_r24_5 = (((temp_r23_4 >> 0x12U) & ~0xFFFFC000) | (temp_r23_4 << 0xE)) + temp_r22_5;
    temp_r21_6 = (*(s32 *)sp10) + (((temp_r24_5 & temp_r20_5) | (temp_r22_5 & ~temp_r20_5)) + 0xE9B6C7AA + temp_r21_5);
    temp_r23_5 = (((temp_r21_6 >> 0xCU) & ~0xFFF00000) | (temp_r21_6 << 0x14)) + temp_r24_5;
    temp_r20_6 = (*(u16 *)(sp10 + 0x14)) + (((temp_r23_5 & temp_r22_5) | (temp_r24_5 & ~temp_r22_5)) + 0xD62F105D + temp_r20_5);
    temp_r21_7 = (((temp_r20_6 >> 0x1BU) & ~0xFFFFFFE0) | (temp_r20_6 << 5)) + temp_r23_5;
    temp_r22_6 = (*(u16 *)(sp10 + 0x28)) + (((temp_r21_7 & temp_r24_5) | (temp_r23_5 & ~temp_r24_5)) + 0x02441453 + temp_r22_5);
    temp_r20_7 = (((temp_r22_6 >> 0x17U) & ~0xFFFFFE00) | (temp_r22_6 << 9)) + temp_r21_7;
    temp_r24_6 = (*(u16 *)(sp10 + 0x3C)) + (((temp_r20_7 & temp_r23_5) | (temp_r21_7 & ~temp_r23_5)) + 0xD8A1E681 + temp_r24_5);
    temp_r22_7 = (((temp_r24_6 >> 0x12U) & ~0xFFFFC000) | (temp_r24_6 << 0xE)) + temp_r20_7;
    temp_r23_6 = (*(u16 *)(sp10 + 0x10)) + (((temp_r22_7 & temp_r21_7) | (temp_r20_7 & ~temp_r21_7)) + 0xE7D3FBC8 + temp_r23_5);
    temp_r24_7 = (((temp_r23_6 >> 0xCU) & ~0xFFF00000) | (temp_r23_6 << 0x14)) + temp_r22_7;
    temp_r21_8 = (*(u16 *)(sp10 + 0x24)) + (((temp_r24_7 & temp_r20_7) | (temp_r22_7 & ~temp_r20_7)) + 0x21E1CDE6 + temp_r21_7);
    temp_r23_7 = (((temp_r21_8 >> 0x1BU) & ~0xFFFFFFE0) | (temp_r21_8 << 5)) + temp_r24_7;
    temp_r20_8 = (*(u16 *)(sp10 + 0x38)) + (((temp_r23_7 & temp_r22_7) | (temp_r24_7 & ~temp_r22_7)) + 0xC33707D6 + temp_r20_7);
    temp_r25_2 = (((temp_r20_8 >> 0x17U) & ~0xFFFFFE00) | (temp_r20_8 << 9)) + temp_r23_7;
    temp_r22_8 = (*(u16 *)(sp10 + 0xC)) + (((temp_r25_2 & temp_r24_7) | (temp_r23_7 & ~temp_r24_7)) + 0xF4D50D87 + temp_r22_7);
    temp_r21_9 = (((temp_r22_8 >> 0x12U) & ~0xFFFFC000) | (temp_r22_8 << 0xE)) + temp_r25_2;
    temp_r24_8 = (*(u16 *)(sp10 + 0x20)) + (((temp_r21_9 & temp_r23_7) | (temp_r25_2 & ~temp_r23_7)) + 0x455A14ED + temp_r24_7);
    temp_r22_9 = (((temp_r24_8 >> 0xCU) & ~0xFFF00000) | (temp_r24_8 << 0x14)) + temp_r21_9;
    temp_r23_8 = (*(u16 *)(sp10 + 0x34)) + (((temp_r22_9 & temp_r25_2) | (temp_r21_9 & ~temp_r25_2)) + 0xA9E3E905 + temp_r23_7);
    temp_r24_9 = (((temp_r23_8 >> 0x1BU) & ~0xFFFFFFE0) | (temp_r23_8 << 5)) + temp_r22_9;
    temp_r25_3 = (*(u16 *)(sp10 + 0x8)) + (((temp_r24_9 & temp_r21_9) | (temp_r22_9 & ~temp_r21_9)) + 0xFCEFA3F8 + temp_r25_2);
    temp_r20_9 = (((temp_r25_3 >> 0x17U) & ~0xFFFFFE00) | (temp_r25_3 << 9)) + temp_r24_9;
    temp_r21_10 = (*(u16 *)(sp10 + 0x1C)) + (((temp_r20_9 & temp_r22_9) | (temp_r24_9 & ~temp_r22_9)) + 0x676F02D9 + temp_r21_9);
    temp_r23_9 = (((temp_r21_10 >> 0x12U) & ~0xFFFFC000) | (temp_r21_10 << 0xE)) + temp_r20_9;
    temp_r22_10 = (*(u16 *)(sp10 + 0x30)) + (((temp_r23_9 & temp_r24_9) | (temp_r20_9 & ~temp_r24_9)) + 0x8D2A4C8A + temp_r22_9);
    temp_r25_4 = (((temp_r22_10 >> 0xCU) & ~0xFFF00000) | (temp_r22_10 << 0x14)) + temp_r23_9;
    temp_r24_10 = (*(u16 *)(sp10 + 0x14)) + ((temp_r20_9 ^ (temp_r25_4 ^ temp_r23_9)) + 0xFFFA3942 + temp_r24_9);
    temp_r21_11 = (((temp_r24_10 >> 0x1CU) & ~0xFFFFFFF0) | (temp_r24_10 << 4)) + temp_r25_4;
    temp_r20_10 = (*(u16 *)(sp10 + 0x20)) + ((temp_r23_9 ^ (temp_r21_11 ^ temp_r25_4)) + 0x8771F681 + temp_r20_9);
    temp_r22_11 = (((temp_r20_10 >> 0x15U) & ~0xFFFFF800) | (temp_r20_10 << 0xB)) + temp_r21_11;
    temp_r23_10 = (*(u16 *)(sp10 + 0x2C)) + ((temp_r25_4 ^ (temp_r22_11 ^ temp_r21_11)) + 0x6D9D6122 + temp_r23_9);
    temp_r20_11 = (((temp_r23_10 >> 0x10U) & ~0xFFFF0000) | (temp_r23_10 << 0x10)) + temp_r22_11;
    temp_r25_5 = (*(u16 *)(sp10 + 0x38)) + ((temp_r21_11 ^ (temp_r20_11 ^ temp_r22_11)) + 0xFDE5380C + temp_r25_4);
    temp_r24_11 = (((temp_r25_5 >> 9U) & ~0xFF800000) | (temp_r25_5 << 0x17)) + temp_r20_11;
    temp_r21_12 = (*(u16 *)(sp10 + 0x4)) + ((temp_r22_11 ^ (temp_r24_11 ^ temp_r20_11)) + 0xA4BEEA44 + temp_r21_11);
    temp_r23_11 = (((temp_r21_12 >> 0x1CU) & ~0xFFFFFFF0) | (temp_r21_12 << 4)) + temp_r24_11;
    temp_r22_12 = (*(u16 *)(sp10 + 0x10)) + ((temp_r20_11 ^ (temp_r23_11 ^ temp_r24_11)) + 0x4BDECFA9 + temp_r22_11);
    temp_r25_6 = (((temp_r22_12 >> 0x15U) & ~0xFFFFF800) | (temp_r22_12 << 0xB)) + temp_r23_11;
    temp_r20_12 = (*(u16 *)(sp10 + 0x1C)) + ((temp_r24_11 ^ (temp_r25_6 ^ temp_r23_11)) + 0xF6BB4B60 + temp_r20_11);
    temp_r21_13 = (((temp_r20_12 >> 0x10U) & ~0xFFFF0000) | (temp_r20_12 << 0x10)) + temp_r25_6;
    temp_r24_12 = (*(u16 *)(sp10 + 0x28)) + ((temp_r23_11 ^ (temp_r21_13 ^ temp_r25_6)) + 0xBEBFBC70 + temp_r24_11);
    temp_r22_13 = (((temp_r24_12 >> 9U) & ~0xFF800000) | (temp_r24_12 << 0x17)) + temp_r21_13;
    temp_r23_12 = (*(u16 *)(sp10 + 0x34)) + ((temp_r25_6 ^ (temp_r22_13 ^ temp_r21_13)) + 0x289B7EC6 + temp_r23_11);
    temp_r20_13 = (((temp_r23_12 >> 0x1CU) & ~0xFFFFFFF0) | (temp_r23_12 << 4)) + temp_r22_13;
    temp_r25_7 = (*(s32 *)sp10) + ((temp_r21_13 ^ (temp_r20_13 ^ temp_r22_13)) + 0xEAA127FA + temp_r25_6);
    temp_r24_13 = (((temp_r25_7 >> 0x15U) & ~0xFFFFF800) | (temp_r25_7 << 0xB)) + temp_r20_13;
    temp_r21_14 = (*(u16 *)(sp10 + 0xC)) + ((temp_r22_13 ^ (temp_r24_13 ^ temp_r20_13)) + 0xD4EF3085 + temp_r21_13);
    temp_r23_13 = (((temp_r21_14 >> 0x10U) & ~0xFFFF0000) | (temp_r21_14 << 0x10)) + temp_r24_13;
    temp_r22_14 = (*(u16 *)(sp10 + 0x18)) + ((temp_r20_13 ^ (temp_r23_13 ^ temp_r24_13)) + 0x04881D05 + temp_r22_13);
    temp_r25_8 = (((temp_r22_14 >> 9U) & ~0xFF800000) | (temp_r22_14 << 0x17)) + temp_r23_13;
    temp_r20_14 = (*(u16 *)(sp10 + 0x24)) + ((temp_r24_13 ^ (temp_r25_8 ^ temp_r23_13)) + 0xD9D4D039 + temp_r20_13);
    temp_r21_15 = (((temp_r20_14 >> 0x1CU) & ~0xFFFFFFF0) | (temp_r20_14 << 4)) + temp_r25_8;
    temp_r24_14 = (*(u16 *)(sp10 + 0x30)) + ((temp_r23_13 ^ (temp_r21_15 ^ temp_r25_8)) + 0xE6DB99E5 + temp_r24_13);
    temp_r22_15 = (((temp_r24_14 >> 0x15U) & ~0xFFFFF800) | (temp_r24_14 << 0xB)) + temp_r21_15;
    temp_r23_14 = (*(u16 *)(sp10 + 0x3C)) + ((temp_r25_8 ^ (temp_r22_15 ^ temp_r21_15)) + 0x1FA27CF8 + temp_r23_13);
    temp_r20_15 = (((temp_r23_14 >> 0x10U) & ~0xFFFF0000) | (temp_r23_14 << 0x10)) + temp_r22_15;
    temp_r25_9 = (*(u16 *)(sp10 + 0x8)) + ((temp_r21_15 ^ (temp_r20_15 ^ temp_r22_15)) + 0xC4AC5665 + temp_r25_8);
    temp_r19_6 = (((temp_r25_9 >> 9U) & ~0xFF800000) | (temp_r25_9 << 0x17)) + temp_r20_15;
    temp_r21_16 = (*(s32 *)sp10) + ((temp_r20_15 ^ (temp_r19_6 | ~temp_r22_15)) + 0xF4292244 + temp_r21_15);
    temp_r7 = (((temp_r21_16 >> 0x1AU) & ~0xFFFFFFC0) | (temp_r21_16 << 6)) + temp_r19_6;
    temp_r22_16 = (*(u16 *)(sp10 + 0x1C)) + ((temp_r19_6 ^ (temp_r7 | ~temp_r20_15)) + 0x432AFF97 + temp_r22_15);
    temp_r21_17 = (((temp_r22_16 >> 0x16U) & ~0xFFFFFC00) | (temp_r22_16 << 0xA)) + temp_r7;
    temp_r20_16 = (*(u16 *)(sp10 + 0x38)) + ((temp_r7 ^ (temp_r21_17 | ~temp_r19_6)) + 0xAB9423A7 + temp_r20_15);
    temp_r8 = (((temp_r20_16 >> 0x11U) & ~0xFFFF8000) | (temp_r20_16 << 0xF)) + temp_r21_17;
    temp_r19_7 = (*(u16 *)(sp10 + 0x14)) + ((temp_r21_17 ^ (temp_r8 | ~temp_r7)) + 0xFC93A039 + temp_r19_6);
    temp_r0_4 = (((temp_r19_7 >> 0xBU) & ~0xFFE00000) | (temp_r19_7 << 0x15)) + temp_r8;
    temp_r7_2 = (*(u16 *)(sp10 + 0x30)) + ((temp_r8 ^ (temp_r0_4 | ~temp_r21_17)) + 0x655B59C3 + temp_r7);
    temp_r4_3 = (((temp_r7_2 >> 0x1AU) & ~0xFFFFFFC0) | (temp_r7_2 << 6)) + temp_r0_4;
    temp_r21_18 = (*(u16 *)(sp10 + 0xC)) + ((temp_r0_4 ^ (temp_r4_3 | ~temp_r8)) + 0x8F0CCC92 + temp_r21_17);
    temp_r10 = (((temp_r21_18 >> 0x16U) & ~0xFFFFFC00) | (temp_r21_18 << 0xA)) + temp_r4_3;
    temp_r8_2 = (*(u16 *)(sp10 + 0x28)) + ((temp_r4_3 ^ (temp_r10 | ~temp_r0_4)) + 0xFFEFF47D + temp_r8);
    temp_r7_3 = (((temp_r8_2 >> 0x11U) & ~0xFFFF8000) | (temp_r8_2 << 0xF)) + temp_r10;
    temp_r0_5 = (*(u16 *)(sp10 + 0x4)) + ((temp_r10 ^ (temp_r7_3 | ~temp_r4_3)) + 0x85845DD1 + temp_r0_4);
    temp_r5_5 = (((temp_r0_5 >> 0xBU) & ~0xFFE00000) | (temp_r0_5 << 0x15)) + temp_r7_3;
    temp_r4_4 = (*(u16 *)(sp10 + 0x20)) + ((temp_r7_3 ^ (temp_r5_5 | ~temp_r10)) + 0x6FA87E4F + temp_r4_3);
    temp_r0_6 = (((temp_r4_4 >> 0x1AU) & ~0xFFFFFFC0) | (temp_r4_4 << 6)) + temp_r5_5;
    temp_r10_2 = (*(u16 *)(sp10 + 0x3C)) + ((temp_r5_5 ^ (temp_r0_6 | ~temp_r7_3)) + 0xFE2CE6E0 + temp_r10);
    temp_r8_3 = (((temp_r10_2 >> 0x16U) & ~0xFFFFFC00) | (temp_r10_2 << 0xA)) + temp_r0_6;
    temp_r7_4 = (*(u16 *)(sp10 + 0x18)) + ((temp_r0_6 ^ (temp_r8_3 | ~temp_r5_5)) + 0xA3014314 + temp_r7_3);
    temp_r6_5 = (((temp_r7_4 >> 0x11U) & ~0xFFFF8000) | (temp_r7_4 << 0xF)) + temp_r8_3;
    temp_r5_6 = (*(u16 *)(sp10 + 0x34)) + ((temp_r8_3 ^ (temp_r6_5 | ~temp_r0_6)) + 0x4E0811A1 + temp_r5_5);
    temp_r4_5 = (((temp_r5_6 >> 0xBU) & ~0xFFE00000) | (temp_r5_6 << 0x15)) + temp_r6_5;
    temp_r0_7 = (*(u16 *)(sp10 + 0x10)) + ((temp_r6_5 ^ (temp_r4_5 | ~temp_r8_3)) + 0xF7537E82 + temp_r0_6);
    temp_r7_5 = (((temp_r0_7 >> 0x1AU) & ~0xFFFFFFC0) | (temp_r0_7 << 6)) + temp_r4_5;
    temp_r8_4 = (*(u16 *)(sp10 + 0x2C)) + ((temp_r4_5 ^ (temp_r7_5 | ~temp_r6_5)) + 0xBD3AF235 + temp_r8_3);
    temp_r9_3 = (((temp_r8_4 >> 0x16U) & ~0xFFFFFC00) | (temp_r8_4 << 0xA)) + temp_r7_5;
    temp_r6_6 = (*(u16 *)(sp10 + 0x8)) + ((temp_r7_5 ^ (temp_r9_3 | ~temp_r4_5)) + 0x2AD7D2BB + temp_r6_5);
    temp_r8_5 = (((temp_r6_6 >> 0x11U) & ~0xFFFF8000) | (temp_r6_6 << 0xF)) + temp_r9_3;
    FIELD(arg0, s32 *, 0) = (s32) (FIELD(arg0, s32 *, 0) + temp_r7_5);
    temp_r4_6 = (*(u16 *)(sp10 + 0x24)) + ((temp_r9_3 ^ (temp_r8_5 | ~temp_r7_5)) + 0xEB86D391 + temp_r4_5);
    FIELD(arg0, s32 *, 4) = (s32) (FIELD(arg0, s32 *, 4) + ((((temp_r4_6 >> 0xBU) & ~0xFFE00000) | (temp_r4_6 << 0x15)) + temp_r8_5));
    FIELD(arg0, s32 *, 8) = (s32) (FIELD(arg0, s32 *, 8) + temp_r8_5);
    FIELD(arg0, s32 *, 0xC) = (s32) (FIELD(arg0, s32 *, 0xC) + temp_r9_3);
    fn_80074940(sp10, 0, 0x40, temp_r6_6, temp_r7_5, temp_r8_5, temp_r9_3, temp_r10_2);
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
