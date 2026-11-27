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
s32 fn_800753EC(s32 arg0, u8 *arg1, u8 *arg2, u8 *arg3, s16 arg4);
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
    s32 sp18;
    u8 sp14[0x4];
    s32 sp10;
    s16 temp_r3_2;
    s16 var_r29;
    s16 var_r30;
    s32 var_r0;
    u8 temp_r3;
    u8 var_r4;
    u8 *temp_r31;

    var_r29 = 2;
    sp10 = arg2;
    temp_r31 = FIELD_B(arg0, u8 **, 0x30);
    var_r30 = FIELD_B(arg1, s16 *, 2);
    sp18 = 0;
    FIELD_B(temp_r31, s16 *, 0x50) = 0;
loop_20:
    if ((var_r30 <= 0) || (fn_800793B0(sp14, &sp10) == -1)) {
        if (var_r29 == 3) {
            temp_r3 = FIELD_B(arg0, u8 *, 6);
            if (temp_r3 != 0) {
                FIELD_B(arg0, u8 *, 6) = (u8) (temp_r3 - 1);
            } else {
                var_r29 = 4;
                fn_8007922C(arg0, 4U, FIELD_B(arg1, u8 *, 1), sp18);
            }
        }
        if (var_r29 > 3) {
            return (s16) (var_r29 != 2);
        }
        fn_8007922C(arg0, (u8) var_r29, FIELD_B(arg1, u8 *, 1), sp18);
        return (s16) (var_r29 != 2);
    }
    var_r30 -= (*(u8 *)(sp14 + 0x1));
    if (var_r30 < 0) {
        return -1;
    }
    temp_r3_2 = fn_800753EC((s32)((u8*)&sp10), (u8 *)(temp_r31), (u8 *)(temp_r31 + 0x34), (u8 *)((u8*)sp14), (s16)(1));
    if (temp_r3_2 == -1) {
        return -1;
    }
    if (temp_r3_2 >= var_r29) {
        if (temp_r3_2 > var_r29) {
            sp18 = 0;
            var_r29 = temp_r3_2;
        }
        if (temp_r3_2 != 4) {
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
            FIELD_B(temp_r31, s16 *, 0x50) = (s16) (FIELD_B(temp_r31, s16 *, 0x50) | (1 << var_r4));
        }
        fn_800757FC((u8 **)&sp18, temp_r31 + 0x50, (*(u8 *)sp14), (*(u8 *)(sp14 + 0x1)), (s32)&sp10);
        if (temp_r3_2 > 3) {
            fn_8007922C(arg0, (u8) var_r29, FIELD_B(arg1, u8 *, 1), sp18);
        }
    }
    goto loop_20;
}

s32 fn_800753EC(s32 arg0, u8 *arg1, u8 *arg2, u8 *arg3, s16 arg4) {
    s16 var_r0_3;
    s16 var_r31;
    s32 temp_cr0_gt;
    s32 temp_r3;
    s32 var_r0_2;
    s32 var_r30;
    s32 var_r3;
    s32 var_r3_2;
    u16 var_r0;
    u8 temp_r0;
    u8 var_r4;

    var_r30 = 2;
    temp_r0 = FIELD(arg3, u8 *, 0);
    var_r31 = FIELD(arg3, u8 *, 1) - 2;
    switch ((s32) temp_r0) {                        /* irregular */
    case 2:
        if (fn_8007C680(arg0, &lbl_804D8B48, 2) != 2) {
            var_r0 = -1U;
        } else {
            var_r0 = fn_8007D590(&lbl_804D8B48);
        }
        FIELD(arg2, s16 *, 0x30) = (s16) var_r0;
        var_r30 = 4;
        var_r31 -= 2;
        break;
    case 1:
        if (fn_8007C680(arg0, &lbl_804D8B48, 4) != 4) {
            var_r3 = 0;
        } else {
            var_r3 = fn_8007D5B0(&lbl_804D8B48);
        }
        FIELD(arg2, s32 *, 0x20) = var_r3;
        if (fn_8007C680(arg0, &lbl_804D8B48, 4) != 4) {
            var_r3_2 = 0;
        } else {
            var_r3_2 = fn_8007D5B0(&lbl_804D8B48);
        }
        FIELD(arg2, s32 *, 0x24) = var_r3_2;
        var_r31 -= 8;
        if (arg4 == 0) {
            FIELD(arg1, s32 *, 8) = (s32) FIELD(arg2, s32 *, 0x20);
            FIELD(arg1, s32 *, 0xC) = (s32) FIELD(arg2, s32 *, 0x24);
            FIELD(arg1, s32 *, 0x44) = (s32) FIELD(arg2, s32 *, 0x20);
            FIELD(arg1, s32 *, 0x48) = (s32) FIELD(arg2, s32 *, 0x24);
        } else {
            temp_r3 = FIELD(arg2, s32 *, 0x20);
            if ((temp_r3 != 0) || ((s32) FIELD(arg2, s32 *, 0x24) != 0)) {
                FIELD(arg1, s32 *, 0x3C) = temp_r3;
                FIELD(arg1, s32 *, 0x40) = (s32) FIELD(arg2, s32 *, 0x24);
                FIELD(arg1, s32 *, 0x10) = (s32) FIELD(arg2, s32 *, 0x20);
                FIELD(arg1, s32 *, 0x14) = (s32) FIELD(arg2, s32 *, 0x24);
            } else {
                var_r30 = 3;
                FIELD(arg1, s32 *, 0x54) = (s32) FIELD(arg1, s32 *, 0x3C);
                FIELD(arg1, s32 *, 0x58) = (s32) FIELD(arg1, s32 *, 0x40);
            }
        }
        break;
    default:
        var_r30 = 4;
        break;
    }
    var_r4 = FIELD(arg3, u8 *, 0);
    if (var_r4 < 8U) {

    } else {
        var_r0_2 = 0;
        if ((var_r4 >= 0x80U) && (var_r4 < 0x90U)) {
            var_r0_2 = 1;
        }
        if (var_r0_2 != 0) {
            var_r4 -= 0x78;
        } else {
            var_r4 = 0;
        }
    }
    if (!(FIELD(arg2, s16 *, 0) & (1 << var_r4))) {
        var_r30 = 4;
    }
    if (var_r31 < 0) {
        return -1;
    }
    if ((arg4 == 0) && (var_r31 > 0)) {
loop_41:
        temp_cr0_gt = var_r31 > 0;
        var_r31 -= 1;
        if (temp_cr0_gt == 0) {
            goto block_42;
        }
        if (fn_8007C680(arg0, &lbl_804D8B4C, 1) != 1) {
            var_r0_3 = -1;
        } else {
            var_r0_3 = (s16) lbl_804D8B4C;
        }
        if (var_r0_3 == -1) {
            return -1;
        }
        goto loop_41;
    }
block_42:
    return var_r30;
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
