/* AVE-TCP: unk_8008A254 (m2c draft; see docs/avetcp.md). Names are placeholders.
 * NONMATCHING: m2c draft. */
#include "avetcp/avetcp.h"

/* still largely m2c output: fields are reached by offset */
#define FIELD(expr, type_ptr, offset) (*(type_ptr)((s8*)(expr) + (offset)))

extern u8 lbl_804A22A0[];

s32 fn_80073438();
s32 fn_8007343C();
s32 fn_80074940();
s32 fn_800818FC();
s32 fn_80084B30();
s32 fn_80084BBC();
s32 fn_80084D64();
s32 fn_80084E00();
s16 fn_80084E84();
s16 fn_80084F54();
s32 fn_80085010();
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
s32 fn_8008AC64(void);
u8 *fn_8008AC98(u32 arg0, u32 arg1);
s32 fn_8008ADD0(u32 arg0, u32 arg1, s32 arg2, u16 arg3, u32 arg4);
s32 fn_8008AEF8(u32 arg0, u32 arg1, u32 arg2, s16 arg3, u8 arg4, u16 arg5);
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

s32 fn_8008A47C(u8 *arg0, s32 arg1, s16 arg2) {
    s16 var_r8;
    s32 temp_r5;
    s32 temp_r5_2;
    s32 temp_r7_2;
    s32 temp_r8;
    u8 *temp_r7;
    u8 *var_r9;

    if ((arg2 < 0) || (arg2 >= (s16) FIELD(lbl_804A22A0, s16 *, 2))) {
        return -6;
    }
    temp_r7 = (u8 *) (FIELD(lbl_804A22A0, s32 *, 0xC) + (arg2 * 0x1C));
    if ((s16) FIELD(temp_r7, s16 *, 0) == 1) {
        temp_r5 = FIELD(temp_r7, s32 *, 0x14);
        temp_r8 = FIELD(temp_r7, s32 *, 8);
        if ((u32) (temp_r5 & temp_r8) == (u32) (temp_r5 & arg1)) {
            *arg0 = temp_r8;
            return 0;
        }
        var_r9 = FIELD(temp_r7, u8 **, 0x18);
        var_r8 = 0;
loop_10:
        if ((var_r9 == NULL) || (var_r8 >= (s16) FIELD(lbl_804A22A0, s16 *, 4))) {
            /* Duplicate return node #12. Try simplifying control flow for better match */
            return -6;
        }
        temp_r5_2 = FIELD(var_r9, s32 *, 0x10);
        temp_r7_2 = FIELD(var_r9, s32 *, 4);
        if ((u32) (temp_r5_2 & temp_r7_2) == (u32) (temp_r5_2 & arg1)) {
            *arg0 = temp_r7_2;
            return 0;
        }
        var_r9 = FIELD(var_r9, u8 **, 0x14);
        var_r8 += 1;
        goto loop_10;
    }
    return -6;
}

s32 fn_8008A538(s16 arg0, s32 arg1, s16 arg2, s32 arg3) {
    s32 sp2C;
    s32 sp28;
    s32 sp24;
    s32 sp20;
    s32 sp18;
    s16 var_r25;
    s16 var_r28;
    s32 var_r24;
    u8 *temp_r30;
    u8 *var_r23;

    if ((arg0 < 0) || (arg0 >= (s16) FIELD(lbl_804A22A0, s16 *, 2))) {
        return -0x109;
    }
    temp_r30 = (u8 *) (FIELD(lbl_804A22A0, s32 *, 0xC) + (arg0 * 0x1C));
    if ((s16) FIELD(temp_r30, s16 *, 0) != 1) {
        return -2;
    }
    if ((u32) arg2 < 0x1CU) {
        return -2;
    }
    sp20 = 4;
    sp24 = FIELD(temp_r30, s32 *, 8);
    sp28 = FIELD(temp_r30, s32 *, 0x14);
    sp2C = FIELD(temp_r30, s32 *, 0xC);
    fn_800818FC(&sp18, &sp20);
    fn_8008190C((BufCursor*)(arg1), (BufCursor*)((u8*)&sp18), (u32)(0x1C));
    fn_800817EC((BufCursor*)(arg1), (u32)(0x1C));
    var_r23 = FIELD(temp_r30, u8 **, 0x18);
    var_r24 = 1;
    var_r25 = 0;
    var_r28 = arg2 - 0x1C;
loop_9:
    if (((u32) var_r28 >= 0x1CU) && (var_r23 != NULL) && (var_r25 < (s16) FIELD(lbl_804A22A0, s16 *, 4))) {
        sp20 = 4;
        sp24 = FIELD(var_r23, s32 *, 4);
        sp28 = FIELD(var_r23, s32 *, 0x10);
        sp2C = FIELD(var_r23, s32 *, 8);
        fn_800818FC(&sp18, &sp20);
        fn_8008190C((BufCursor*)(arg1), (BufCursor*)((u8*)&sp18), (u32)(0x1C));
        fn_800817EC((BufCursor*)(arg1), (u32)(0x1C));
        var_r23 = FIELD(var_r23, u8 **, 0x14);
        var_r24 += 1;
        var_r25 += 1;
        var_r28 -= 0x1C;
        goto loop_9;
    }
    if (fn_80084E84(arg0, FIELD(temp_r30, s16 *, 2)) <= 6) {
        fn_80084E00(arg0, FIELD(temp_r30, s16 *, 2), arg3);
    }
    return var_r24;
}

s32 fn_8008A6CC(s16 arg0) {
    s16 var_r0;
    s16 var_r0_2;
    s16 var_r28;
    s16 var_r4;
    s16 var_r4_2;
    s16 var_r6;
    u32 var_r25;
    u8 *temp_r27;
    u8 *temp_r3;
    u8 *var_r26;
    u8 *var_r3;
    u8 *var_r3_2;
    u8 *var_r5;

    var_r25 = 0 /* saved_reg_r25 */;
    if ((arg0 < 0) || (arg0 >= (s16) FIELD(lbl_804A22A0, s16 *, 2))) {
        return -0x109;
    }
    temp_r27 = FIELD(lbl_804A22A0, u8 **, 0xC) + (arg0 * 0x1C);
    if ((s16) FIELD(temp_r27, s16 *, 0) != 1) {
        return 0;
    }
    var_r26 = FIELD(temp_r27, u8 **, 0x18);
    var_r28 = 0;
loop_22:
    if ((var_r26 != NULL) && (var_r28 < (s16) FIELD(lbl_804A22A0, s16 *, 4))) {
        if (fn_800852A8(arg0) == 0) {
            if ((s16) FIELD(lbl_804A22A0, s16 *, 2) <= 0) {
                var_r0 = 0;
            } else if ((s16) FIELD(FIELD(lbl_804A22A0, u8 **, 0xC), s16 *, 0) != 1) {
                var_r0 = 0;
            } else {
                var_r25 = FIELD(FIELD(lbl_804A22A0, u8 **, 0xC), u32 *, 8);
                var_r0 = 1;
            }
            if (var_r0 != 0) {
                var_r4 = 0;
                var_r3 = FIELD(lbl_804A22A0, u8 **, 8);
loop_20:
                if (var_r4 < (s16) FIELD(lbl_804A22A0, s16 *, 0)) {
                    if ((FIELD(var_r3, u16 *, 0) & 1) && ((u32) FIELD(var_r3, u32 *, 4) == (u32) FIELD(var_r26, u32 *, 4)) && ((u32) FIELD(var_r3, u32 *, 0xC) == var_r25) && ((s32) (FIELD(var_r3, s16 *, 0x12) & 1) == 1)) {
                        FIELD(var_r3, u16 *, 0) = 0U;
                    } else {
                        var_r4 += 1;
                        var_r3 += 0x14;
                        goto loop_20;
                    }
                }
            }
        }
        fn_80084D64(arg0, FIELD(temp_r27, s16 *, 2), 2, var_r26 + 4);
        temp_r3 = FIELD(var_r26, u8 **, 0x14);
        var_r28 += 1;
        FIELD(var_r26, s16 *, 0) = 0;
        FIELD(var_r26, u32 *, 4) = 0U;
        FIELD(var_r26, s32 *, 0xC) = 0;
        FIELD(var_r26, s32 *, 8) = 0;
        FIELD(var_r26, s32 *, 0x10) = 0;
        FIELD(var_r26, u8 **, 0x14) = NULL;
        var_r26 = temp_r3;
        goto loop_22;
    }
    if (fn_800852A8(arg0) == 0) {
        if ((s16) FIELD(lbl_804A22A0, s16 *, 2) <= 0) {
            var_r0_2 = 0;
        } else if ((s16) FIELD(FIELD(lbl_804A22A0, u8 **, 0xC), s16 *, 0) != 1) {
            var_r0_2 = 0;
        } else {
            var_r25 = FIELD(FIELD(lbl_804A22A0, u8 **, 0xC), u32 *, 8);
            var_r0_2 = 1;
        }
        if (var_r0_2 != 0) {
            var_r4_2 = 0;
            var_r3_2 = FIELD(lbl_804A22A0, u8 **, 8);
loop_38:
            if (var_r4_2 < (s16) FIELD(lbl_804A22A0, s16 *, 0)) {
                if ((FIELD(var_r3_2, u16 *, 0) & 1) && ((u32) FIELD(var_r3_2, u32 *, 4) == (u32) FIELD(temp_r27, u32 *, 8)) && ((u32) FIELD(var_r3_2, u32 *, 0xC) == var_r25) && ((s32) (FIELD(var_r3_2, s16 *, 0x12) & 1) == 1)) {
                    FIELD(var_r3_2, u16 *, 0) = 0U;
                } else {
                    var_r4_2 += 1;
                    var_r3_2 += 0x14;
                    goto loop_38;
                }
            }
        }
    }
    var_r6 = FIELD(lbl_804A22A0, s16 *, 0);
    var_r5 = FIELD(lbl_804A22A0, u8 **, 8);
loop_44:
    if (var_r6 > 0) {
        if ((FIELD(var_r5, u16 *, 0) & 1) && ((s16) FIELD(var_r5, s16 *, 2) == arg0)) {
            FIELD(var_r5, u16 *, 0) = 0U;
        }
        var_r6 -= 1;
        var_r5 += 0x14;
        goto loop_44;
    }
    fn_80085010(arg0, FIELD(temp_r27, s16 *, 2));
    FIELD(temp_r27, s16 *, 0) = 0;
    FIELD(temp_r27, s16 *, 2) = 0;
    FIELD(temp_r27, s16 *, 4) = 0;
    FIELD(temp_r27, u32 *, 8) = 0U;
    FIELD(temp_r27, s32 *, 0x10) = 0;
    FIELD(temp_r27, s32 *, 0xC) = 0;
    FIELD(temp_r27, s32 *, 0x14) = 0;
    FIELD(temp_r27, u8 **, 0x18) = NULL;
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

s32 fn_8008AC64(void) {
    if (fn_8008AC98(0, 0 /* arity */) != 0U) {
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

s32 fn_8008ADD0(u32 arg0, u32 arg1, s32 arg2, u16 arg3, u32 arg4) {
    s16 var_r11;
    s16 var_r12;
    u16 temp_r4;
    u16 var_r6;
    u32 temp_r9;
    u8 *var_r31;

    var_r6 = arg3;
    var_r12 = 0;
    var_r11 = 0;
    var_r31 = FIELD(lbl_804A22A0, u8 **, 8);
loop_13:
    if (var_r11 >= (s16) FIELD(lbl_804A22A0, s16 *, 0)) {
        if ((var_r12 != 0) && (fn_8008AEF8(arg2, arg1, 1, 2, var_r6, 0 /* arity */) != 0)) {
            return -1;
        }
        return 0;
    }
    temp_r4 = FIELD(var_r31, u16 *, 0);
    if ((temp_r4 & 1) && ((u32) FIELD(var_r31, u32 *, 0xC) == arg4)) {
        temp_r9 = FIELD(var_r31, u32 *, 4);
        if (temp_r9 == 0) {
            var_r6 |= 2;
            var_r12 = 1;
            goto block_12;
        }
        if (var_r6 & 4) {
            if (!((temp_r4 == 0) & 4) && (temp_r9 == arg0)) {
                FIELD(var_r31, u16 *, 0) = (u16) (var_r6 | 0x20);
                FIELD(var_r31, u32 *, 0xC) = arg1;
                return 0;
            }
            goto block_12;
        }
        if (!(temp_r4 & 4) && ((u32) (arg0 & FIELD(var_r31, s32 *, 8)) == (u32) (temp_r9 & arg2))) {
            FIELD(var_r31, u16 *, 0) = (u16) (var_r6 | 0x10);
            FIELD(var_r31, u32 *, 0xC) = arg1;
            return 0;
        }
        goto block_12;
    }
block_12:
    var_r11 += 1;
    var_r31 += 0x14;
    goto loop_13;
}

s32 fn_8008AEF8(u32 arg0, u32 arg1, u32 arg2, s16 arg3, u8 arg4, u16 arg5) {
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

s16 fn_8008B19C(u32 arg0) {
    s16 var_r6;
    s16 var_r7;
    u8 *var_r8;
    u8 *var_r9;

    var_r8 = FIELD(lbl_804A22A0, u8 **, 0xC);
    var_r6 = 0;
loop_11:
    if (var_r6 >= (s16) FIELD(lbl_804A22A0, s16 *, 2)) {
        return -1;
    }
    if ((s16) FIELD(var_r8, s16 *, 0) == 1) {
        if ((u32) FIELD(var_r8, u32 *, 8) == arg0) {
            return var_r6;
        }
        var_r9 = FIELD(var_r8, u8 **, 0x18);
        var_r7 = 0;
loop_8:
        if ((var_r9 == NULL) || (var_r7 >= (s16) FIELD(lbl_804A22A0, s16 *, 4))) {
            goto block_10;
        }
        if ((u32) FIELD(var_r9, u32 *, 4) == arg0) {
            return var_r6;
        }
        var_r9 = FIELD(var_r9, u8 **, 0x14);
        var_r7 += 1;
        goto loop_8;
    }
block_10:
    var_r6 += 1;
    var_r8 += 0x1C;
    goto loop_11;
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
