/* AVE-TCP: unk_80074D74 (m2c draft; see docs/avetcp.md). Names are placeholders.
 * NONMATCHING: m2c draft. */
#include "avetcp/avetcp.h"

/* still largely m2c output: fields are reached by offset */
#define FIELD(expr, type_ptr, offset) (((type_ptr)(expr))[(offset) / sizeof(*(type_ptr)0)])
#define FIELD_B(expr, type_ptr, offset) (*(type_ptr)((s8*)(expr) + (offset)))

extern u8 lbl_80175F80[];
extern u8 lbl_804A9118[];
extern u8 lbl_804D8B48;
extern u8 lbl_804D8B4C;

s32 fn_800727C8();
u32 fn_800748E0();
s32 fn_8007922C();
s16 fn_800793B0();
s16 fn_8007C680();
u16 fn_8007C794();
u32 fn_8007C79C();
u16 fn_8007D590();
s32 fn_8007D5B0();
s8 * fn_8007D5F0();

s32 fn_80074D74(u8 *arg0, u8 *arg1, s32 arg2);
s32 fn_80074F00(u8 *arg0, u8 *arg1, s32 arg2);
s32 fn_800750C0(u8 *arg0, u8 *arg1, u32 arg2);
s16 fn_8007520C(u8 *arg0, u8 *arg1, s32 arg2);
s16 fn_800753EC(s32 arg0, u8 *arg1, u8 *arg2, u8 *arg3, s16 arg4);
u32 fn_80075638(u8 *arg0);
void fn_80075734(u8 *arg0, s32 arg1, s16 arg2);
void fn_800757FC(u8 **arg0, u8 *arg1, s8 arg2, s8 arg3, s32 arg4);
s32 fn_800758FC(u8 *arg0);

s32 fn_80074D74(u8 *arg0, u8 *arg1, s32 arg2) {
    u8 sp14[0x4];
    s32 sp10;
    s16 var_r0_3;
    s16 var_r29;
    s16 var_r30;
    s32 temp_cr0_gt;
    s32 var_r0;
    s32 var_r0_2;
    u8 var_r4;
    u8 var_r4_2;
    u8 *temp_r31;

    sp10 = arg2;
    temp_r31 = FIELD(arg0, u8 **, 0x30);
    var_r30 = FIELD(arg1, s16 *, 2);
    if ((u8) FIELD(arg1, u8 *, 1) != (u8) FIELD(arg0, u8 *, 1)) {
        return -1;
    }
loop_31:
    if ((var_r30 <= 0) || (fn_800793B0(sp14, &sp10) == -1)) {
        return 0;
    }
    var_r30 -= (*(u8 *)(sp14 + 0x1));
    if (var_r30 < 0) {
        return -1;
    }
    var_r4 = (*(u8 *)sp14);
    if (var_r4 < 8U) {

    } else {
        var_r0 = 0;
        if ((var_r4 >= 0x80U) && (var_r4 < 0x90U)) {
            var_r0 = 1;
        }
        if (var_r0 != 0) {
            var_r4 -= 0x78;
        } else {
            var_r4 = 0;
        }
    }
    if (!(FIELD(temp_r31, s16 *, 0x1C) & (1 << var_r4))) {
        return -1;
    }
    var_r29 = (*(u8 *)(sp14 + 0x1)) - 2;
loop_21:
    temp_cr0_gt = var_r29 > 0;
    var_r29 -= 1;
    if (temp_cr0_gt == 0) {
        var_r4_2 = (*(u8 *)sp14);
        if (var_r4_2 < 8U) {

        } else {
            var_r0_2 = 0;
            if ((var_r4_2 >= 0x80U) && (var_r4_2 < 0x90U)) {
                var_r0_2 = 1;
            }
            if (var_r0_2 != 0) {
                var_r4_2 -= 0x78;
            } else {
                var_r4_2 = 0;
            }
        }
        FIELD(temp_r31, s16 *, 0x1C) = (s16) (FIELD(temp_r31, s16 *, 0x1C) & ~(1 << var_r4_2));
        goto loop_31;
    }
    if (fn_8007C680(&sp10, &lbl_804D8B4C, 1) != 1) {
        var_r0_3 = -1;
    } else {
        var_r0_3 = (s16) lbl_804D8B4C;
    }
    if (var_r0_3 == -1) {
        return -1;
    }
    goto loop_21;
}

s32 fn_80074F00(u8 *arg0, u8 *arg1, s32 arg2) {
    u8 sp14[0x4];
    s32 sp10;
    s16 temp_r3_2;
    s16 var_r29;
    s32 var_r0_2;
    s32 var_r0_3;
    s32 var_r0_4;
    u8 var_r0;
    u8 var_r4;
    u8 var_r5;
    u8 *temp_r30;
    u8 *temp_r31;
    u8 *temp_r3;

    sp10 = arg2;
    temp_r3 = FIELD(arg0, u8 **, 0x30);
    var_r29 = FIELD(arg1, s16 *, 2);
    temp_r31 = temp_r3;
    temp_r30 = temp_r3;
    if ((u8) FIELD(arg1, u8 *, 1) != (u8) FIELD(arg0, u8 *, 1)) {
        return -1;
    }
loop_35:
    if ((var_r29 <= 0) || (fn_800793B0(sp14, &sp10) == -1)) {
        return 0;
    }
    var_r29 -= (*(u8 *)(sp14 + 0x1));
    if (var_r29 < 0) {
        return -1;
    }
    var_r5 = (*(u8 *)sp14);
    if (var_r5 < 8U) {
        var_r0 = var_r5;
    } else {
        var_r0_2 = 0;
        if ((var_r5 >= 0x80U) && (var_r5 < 0x90U)) {
            var_r0_2 = 1;
        }
        if (var_r0_2 != 0) {
            var_r0 = var_r5 - 0x78;
        } else {
            var_r0 = 0;
        }
    }
    if (!(FIELD(temp_r31, s16 *, 0x1C) & (1 << var_r0))) {
        if (var_r5 < 8U) {

        } else {
            var_r0_3 = 0;
            if ((var_r5 >= 0x80U) && (var_r5 < 0x90U)) {
                var_r0_3 = 1;
            }
            if (var_r0_3 != 0) {
                var_r5 -= 0x78;
            } else {
                var_r5 = 0;
            }
        }
        FIELD(temp_r31, s16 *, 0x1C) = (s16) (FIELD(temp_r31, s16 *, 0x1C) | (1 << var_r5));
    }
    temp_r3_2 = fn_800753EC((s32)((u8*)&sp10), (u8 *)(temp_r31), (u8 *)(temp_r30), (u8 *)((u8*)sp14), (s16)(0));
    if (temp_r3_2 == -1) {
        return -1;
    }
    if (temp_r3_2 == 4) {
        var_r4 = (*(u8 *)sp14);
        if (var_r4 < 8U) {

        } else {
            var_r0_4 = 0;
            if ((var_r4 >= 0x80U) && (var_r4 < 0x90U)) {
                var_r0_4 = 1;
            }
            if (var_r0_4 != 0) {
                var_r4 -= 0x78;
            } else {
                var_r4 = 0;
            }
        }
        FIELD(temp_r31, s16 *, 0x1C) = (s16) (FIELD(temp_r31, s16 *, 0x1C) & ~(1 << var_r4));
    }
    goto loop_35;
}

s32 fn_800750C0(u8 *arg0, u8 *arg1, u32 arg2) {
    u32 sp18;
    u32 sp14;
    u32 sp10;
    s16 var_r0;
    s16 var_r0_2;
    s16 var_r28;
    u32 var_r30;
    u8 *temp_r29;

    var_r28 = 0;
    sp10 = arg2;
    if ((u8) FIELD(arg1, u8 *, 1) != (u8) FIELD(arg0, u8 *, 1)) {
        return -1;
    }
    temp_r29 = FIELD(arg0, u8 **, 0x30);
    var_r30 = 0U;
    sp14 = 0U;
    sp14 = fn_8007C79C(0);
    if (sp14 == 0U) {

    } else {
        fn_80075734((u8 *)((u8*)&sp14), (s32)(temp_r29 + 0x1C), (s16)(FIELD(temp_r29, s16 *, 0x1C)));
        var_r30 = sp14;
    }
    sp18 = var_r30;
    if ((s16) FIELD(arg1, s16 *, 2) != (s32) fn_8007C794(sp18)) {
        var_r28 = 1;
    } else {
loop_13:
        if (fn_8007C680(&sp18, &lbl_804D8B4C, 1) != 1) {
            var_r0 = -1;
        } else {
            var_r0 = (s16) lbl_804D8B4C;
        }
        if (var_r0 != -1) {
            if (fn_8007C680(&sp10, &lbl_804D8B4C, 1) != 1) {
                var_r0_2 = -1;
            } else {
                var_r0_2 = (s16) lbl_804D8B4C;
            }
            if ((var_r0_2 == -1) || (var_r0_2 != var_r0)) {
                var_r28 = 1;
            } else {
                goto loop_13;
            }
        }
    }
    if (var_r28 != 0) {
        return -1;
    }
    FIELD(arg0, u8 *, 0xB) = (u8) (FIELD(arg0, u8 *, 0xB) + 1);
    return 0;
}

s16 fn_8007520C(u8 *arg0, u8 *arg1, s32 arg2) {
    u8 *st;
    s32 left;
    s16 res;
    s16 r;
    u8 *pkt;
    u8 *self;
    u8 *out;
    s32 cursor;
    u8 opt[2];
    u32 b;
    s32 inRange;

    self = arg0;
    pkt = arg1;
    res = 2;
    cursor = arg2;
    st = *(u8 **)(arg0 + 0x30);
    left = *(s16 *)(arg1 + 2);
    out = 0;
    *(s16 *)(st + 0x50) = 0;
    while (left > 0 && fn_800793B0(opt, &cursor) != -1) {
        if ((left -= opt[1]) < 0) {
            return -1;
        }
        r = fn_800753EC((s32)&cursor, st, st + 0x34, opt, 1);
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
        if (r != 4) {
            b = opt[0];
            if (b >= 8) {
                inRange = 0;
                if (b >= 0x80 && b < 0x90) {
                    inRange = 1;
                }
                if (inRange) {
                    b -= 0x78;
                } else {
                    b = 0;
                }
            }
            *(s16 *)(st + 0x50) |= 1 << b;
        }
        fn_800757FC(&out, st + 0x50, opt[0], opt[1], (s32)&cursor);
        if (r > 3) {
            fn_8007922C(self, (u8)res, pkt[1], out);
        }
    }
    if (res == 3) {
        if (self[6] != 0) {
            self[6]--;
        } else {
            res = 4;
            fn_8007922C(self, 4, pkt[1], out);
        }
    }
    r = res;
    if (r > 3) {
        return (s16)(r != 2);
    }
    fn_8007922C(self, (u8)res, pkt[1], out);
    return (s16)(r != 2);
}

#define IPCP_GET8(cur) (fn_8007C680((cur), &lbl_804D8B4C, 1) != 1 ? -1 : (s16)lbl_804D8B4C)
#define IPCP_GET16(cur) (fn_8007C680((cur), &lbl_804D8B48, 2) != 2 ? -1 : (u16)fn_8007D590(&lbl_804D8B48))
#define IPCP_GET32(cur) (fn_8007C680((cur), &lbl_804D8B48, 4) != 4 ? 0 : fn_8007D5B0(&lbl_804D8B48))

/* Checks one received IPCP option (2: ack, 3: nak, 4: reject). */
s16 fn_800753EC(s32 arg0, u8 *arg1, u8 *arg2, u8 *arg3, s16 arg4) {
    s16 left;
    s16 res;
    u32 b;
    s32 inRange;
    s32 a;

    res = 2;
    left = arg3[1] - 2;
    switch (arg3[0]) {
    case 2:
        *(s16 *)(arg2 + 0x30) = IPCP_GET16((u8 **)arg0);
        res = 4;
        left -= 2;
        break;
    case 1:
        *(u32 *)(arg2 + 0x20) = IPCP_GET32((u8 **)arg0);
        *(u32 *)(arg2 + 0x24) = IPCP_GET32((u8 **)arg0);
        left -= 8;
        if (arg4 == 0) {
            *(u32 *)(arg1 + 0x8) = *(u32 *)(arg2 + 0x20);
            *(u32 *)(arg1 + 0xC) = *(u32 *)(arg2 + 0x24);
            *(u32 *)(arg1 + 0x44) = *(u32 *)(arg2 + 0x20);
            *(u32 *)(arg1 + 0x48) = *(u32 *)(arg2 + 0x24);
            break;
        }
        if ((a = *(s32 *)(arg2 + 0x20)) != 0 || *(s32 *)(arg2 + 0x24) != 0) {
            *(u32 *)(arg1 + 0x3C) = a;
            *(u32 *)(arg1 + 0x40) = *(u32 *)(arg2 + 0x24);
            *(u32 *)(arg1 + 0x10) = *(u32 *)(arg2 + 0x20);
            *(u32 *)(arg1 + 0x14) = *(u32 *)(arg2 + 0x24);
        } else {
            res = 3;
            *(u32 *)(arg1 + 0x54) = *(u32 *)(arg1 + 0x3C);
            *(u32 *)(arg1 + 0x58) = *(u32 *)(arg1 + 0x40);
        }
        break;
    default:
        res = 4;
        break;
    }
    b = arg3[0];
    if (b < 8) {
    } else {
        inRange = 0;
        if (b >= 0x80 && b < 0x90) {
            inRange = 1;
        }
        if (inRange) {
            b -= 0x78;
        } else {
            b = 0;
        }
    }
    if (!(*(s16 *)arg2 & (1 << b))) {
        res = 4;
    }
    if (left < 0) {
        return -1;
    }
    if (arg4 == 0 && left > 0) {
        while (left-- > 0) {
            if (IPCP_GET8((u8 **)arg0) == -1) {
                return -1;
            }
        }
    }
    return res;
}

u32 fn_80075638(u8 *arg0) {
    u32 spC;
    s16 temp_r30;
    s16 var_r31;
    s16 var_r5;
    s32 temp_cr0_eq;
    u8 *var_r29;
    u8 *temp_r28;

    temp_r28 = FIELD(arg0, u8 **, 0x30);
    spC = 0U;
    spC = fn_8007C79C(0);
    temp_cr0_eq = spC == 0U;
    if (temp_cr0_eq != 0) {
        return 0U;
    }
    temp_r30 = FIELD(temp_r28, s16 *, 0x1C);
    if ((temp_cr0_eq == 0) || (spC = fn_8007C79C(0), ((spC == 0U) == 0))) {
        var_r29 = lbl_80175F80 + 1;
        var_r31 = 1;
loop_13:
        if (var_r31 < 0x20) {
            var_r5 = var_r31;
            if (temp_r30 & (1 << var_r5)) {
                if (var_r5 < 8) {

                } else if (var_r5 < 0x20) {
                    var_r5 += 0x78;
                } else {
                    var_r5 = 0;
                }
                fn_800757FC((u8 **)((u8*)&spC), (u8 *)(temp_r28 + 0x1C), (s8)(var_r5), (s8)(*var_r29), (s32)(0));
            }
            var_r29 += 1;
            var_r31 += 1;
            goto loop_13;
        }
    }
    return spC;
}

void fn_80075734(u8 *arg0, s32 arg1, s16 arg2) {
    s16 var_r29;
    s16 var_r5;
    u8 *var_r31;

    if (((u32) *arg0 != 0U) || (*arg0 = fn_8007C79C(0), (((u32) *arg0 == 0U) == 0))) {
        var_r31 = lbl_80175F80 + 1;
        var_r29 = 1;
loop_11:
        if (var_r29 < 0x20) {
            var_r5 = var_r29;
            if (arg2 & (1 << var_r5)) {
                if (var_r5 < 8) {

                } else if (var_r5 < 0x20) {
                    var_r5 += 0x78;
                } else {
                    var_r5 = 0;
                }
                fn_800757FC((u8 **)(arg0), (u8 *)(arg1), (s8)(var_r5), (s8)(*var_r31), (s32)(0));
            }
            var_r31 += 1;
            var_r29 += 1;
            goto loop_11;
        }
    }
}

void fn_800757FC(u8 **arg0, u8 *arg1, s8 arg2, s8 arg3, s32 arg4) {
    s16 var_r0;
    s16 var_r29;
    s32 temp_cr0_gt;
    u8 * var_r31;
    u8 *temp_r0;
    u8 *temp_r31;
    u8 *var_r30;

    var_r29 = arg3 - 2;
    temp_r0 = *arg0;
    if (temp_r0 != NULL) {
        var_r30 = temp_r0;
        goto block_4;
    }
    var_r30 = (u8 *) (fn_8007C79C(0));
    if (var_r30 != NULL) {
        *arg0 = var_r30;
block_4:
        temp_r31 = (u8 *) (FIELD(var_r30, s32 *, 0) + FIELD(var_r30, u16 *, 4));
        FIELD(temp_r31, s8 *, 0) = arg2;
        FIELD(temp_r31, s8 *, 1) = arg3;
        var_r31 = temp_r31 + 2;
        switch (arg2) {                             /* irregular */
        case 2:
            break;
        case 1:
            fn_8007D5F0(var_r31, FIELD(arg1, s32 *, 4));
            var_r31 = (u8 *)fn_8007D5F0(FIELD(arg1, s8 **, 8));
            var_r29 -= 8;
            break;
        }
loop_13:
        temp_cr0_gt = var_r29 > 0;
        var_r29 -= 1;
        if (temp_cr0_gt != 0) {
            if (fn_8007C680(arg4, &lbl_804D8B4C, 1) != 1) {
                var_r0 = -1;
            } else {
                var_r0 = (s16) lbl_804D8B4C;
            }
            *var_r31 = (s8) var_r0;
            var_r31 += 1;
            goto loop_13;
        }
        FIELD(var_r30, u16 *, 4) = (u16) (FIELD(var_r30, u16 *, 4) + arg3);
    }
}

s32 fn_800758FC(u8 *arg0) {
    u8 *temp_r28;
    u8 *temp_r31;
    u32 temp_r29;
    u32 temp_r3;

    temp_r28 = FIELD(lbl_804A9118, u8 **, 0x28);
    if ((u32) FIELD(arg0, u32 *, 0x14) == 0U) {
        return 1;
    }
    temp_r29 = fn_800748E0();
    if (((s16) FIELD(arg0, s16 *, 0x8A) == 1) && ((u32) FIELD(arg0, u32 *, 0x94) != 0U)) {
        temp_r3 = fn_800748E0();
        if ((u32) (temp_r3 + temp_r29) > 0x3BU) {
            return 1;
        }
        fn_80074960((void*)(temp_r28), (const void*)(FIELD(arg0, u32 *, 0x94)), (u32)(temp_r3));
        temp_r31 = temp_r28 + temp_r3;
        fn_80074960((void*)(temp_r31), (const void*)(FIELD(arg0, u32 *, 0x14)), (u32)(temp_r29));
        *(temp_r31 + temp_r29) = 0;
        goto block_10;
    }
    if (temp_r29 > 0x3BU) {
        return 1;
    }
    fn_80074960((void*)(temp_r28), (const void*)(FIELD(arg0, u32 *, 0x14)), (u32)(temp_r29));
    *(temp_r28 + temp_r29) = 0;
block_10:
    if (fn_800727C8(FIELD(lbl_804A9118, s32 *, 0x28), FIELD(arg0, s16 *, 0x88)) < 0) {
        return 1;
    }
    return 0;
}
