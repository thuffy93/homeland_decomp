/* AVE-TCP: unk_80088F2C (m2c draft; see docs/avetcp.md). Names are placeholders.
 * NONMATCHING: m2c draft. */
#include "avetcp/avetcp.h"

/* still largely m2c output: fields are reached by offset */
#define FIELD(expr, type_ptr, offset) (*(type_ptr)((s8*)(expr) + (offset)))

extern u8 lbl_804A2278[];

s32 fn_8007340C();
s32 fn_80073410();
s32 fn_80074940();
u16 fn_8008150C();
s32 fn_800818FC();
s32 fn_80081BF8();
void * fn_80081C44();
s16 fn_80087D08();
s32 fn_8008801C();
s16 fn_8008A310();
s16 fn_8008A42C();
s16 fn_8008A47C();
void * fn_8008AC98();
s16 fn_8008B19C();
s16 fn_8008B250();
s16 fn_8008B2D8();
s16 fn_8008B2F0();
u32 fn_8008B34C();
s32 fn_80093AD4();
void * fn_80093B3C();
u16 fn_80094760();
s32 fn_80094F64();
s32 fn_80094FD4();
s16 fn_80096910();
s16 fn_8009C528();
s32 fn_8009D678();
s32 fn_8009F018();

s32 fn_80088F2C(void);
s32 fn_80088F74(void);
s32 fn_80089010(u8 *arg0, s16 arg1, s16 arg2);
s16 fn_80089518(s32 arg0, s32 arg1, u8 *arg2, s32 arg3, s32 arg4);
s32 fn_80089944(s32 arg0, s16 arg1, s32 arg2, s32 arg3, s32 arg4, s32 arg5, s32 arg6);
s16 fn_80089A10(u8 *arg0, u32 arg1, u32 arg2, u8 arg3, u8 arg4, u8 arg5, s8 arg6);
u16 fn_80089EC8(s32 arg0, s32 arg1, s8 arg2, u8 *arg3, s16 arg4);
u16 fn_80089F7C(void);
s32 fn_80089FB8(s16 arg0);
s32 fn_8008A040(s16 arg0, s32 arg1, s32 arg2, u32 arg3);
s32 fn_8008A0B0(s16 arg0, u32 arg1, u8 arg2);
s16 fn_8008A1D4(void);

s32 fn_80088F2C(void) {
    fn_80094F64(0x800);
    fn_8007340C(lbl_804A2278);
    FIELD(lbl_804A2278, s16 *, 0) = 0;
    return 0;
}

s32 fn_80088F74(void) {
    s16 var_r8;
    u8 temp_r0;
    u8 *var_r9;

    fn_80073410(lbl_804A2278);
    var_r9 = FIELD(lbl_804A2278, u8 **, 4);
    var_r8 = 0;
loop_2:
    if (var_r8 < (s16) FIELD(lbl_804A2278, s16 *, 0)) {
        FIELD(var_r9, s8 *, 0) = 0x49;
        temp_r0 = (u8) var_r8;
        var_r8 += 1;
        FIELD(var_r9, s8 *, 1) = 0x50;
        FIELD(var_r9, s8 *, 2) = 0x34;
        FIELD(var_r9, u8 *, 3) = temp_r0;
        FIELD(var_r9, s16 *, 4) = 0;
        var_r9 += 0x1C;
        goto loop_2;
    }
    FIELD(lbl_804A2278, s16 *, 8) = 1;
    fn_80094FD4(0x800, fn_80089010);
    return 0;
}

s32 fn_80089010(u8 *arg0, s16 arg1, s16 arg2) {
    u32 sp44;
    s32 sp40;
    u32 sp30;
    s32 sp2C;
    s32 sp28;
    s8 sp25;
    s8 sp24;
    s32 sp8;
    s32 var_r10;
    s16 temp_r25;
    s16 temp_r3_6;
    s16 var_r24;
    s16 var_r25;
    s16 var_r28;
    s32 temp_r23;
    s32 temp_r3_3;
    u16 temp_r27;
    u16 temp_r28;
    u16 temp_r3;
    u16 temp_r3_4;
    u32 temp_r3_2;
    u32 temp_r3_5;
    u8 temp_r0;
    u8 temp_r0_2;
    u8 *var_r26;
    u8 *var_r27;

    if (arg1 < 5) {
        return -1;
    }
    if (fn_8008B34C(arg2) == 0U) {
        return -1;
    }
    sp40 = 4;
    fn_80074960(&sp44, arg0 + 0xC, 4);
    sp2C = 4;
    fn_80074960(&sp30, arg0 + 0x10, 4);
    temp_r0 = FIELD(arg0, u8 *, 0);
    temp_r28 = FIELD(arg0, u16 *, 2);
    temp_r27 = (temp_r0 * 4) & 0x3C;
    temp_r25 = temp_r28 - temp_r27;
    if (temp_r27 < 0x14U) {
        return -1;
    }
    if ((s32) ((s32) temp_r0 >> 4) != 4) {
        return -1;
    }
    temp_r3 = fn_80094760(arg0, (s16) ((s32) temp_r27 >> 1));
    temp_r3_2 = (temp_r3 >> 0x10U) + temp_r3;
    temp_r3_3 = temp_r3_2 + (temp_r3_2 >> 0x10U);
    if ((u16) ~(temp_r3_3 | temp_r3_3) != 0) {
        return -1;
    }
    if (temp_r28 < temp_r27) {
        return -1;
    }
    if ((arg2 != 0) && (fn_8008B19C(sp30) < 0) && (fn_8008B250(sp30, arg2) == 0) && (fn_8008B2F0(arg2) != 0)) {
        if (fn_80089518(sp30, sp44, arg0, arg1, arg2) < 0) {
            return -1;
        }
        return -1;
    }
    temp_r3_4 = FIELD(arg0, u16 *, 6);
    if (temp_r3_4 & 0xFFFFBFFF) {
        if (temp_r3_4 & 0x2000) {
            var_r10 = 1;
        } else {
            var_r10 = 0;
        }
        sp8 = (s32) arg2;
        var_r26 = fn_80093B3C(arg0, temp_r27, temp_r25, FIELD(arg0, u8 *, 8), FIELD(arg0, u16 *, 4), &sp40, temp_r3_4 & 0x1FFF, var_r10);
        if (var_r26 == NULL) {
            return 0;
        }
        var_r25 = 1;
        goto block_29;
    }
    var_r26 = fn_80081C44();
    if (var_r26 == NULL) {
        return -0x101;
    }
    FIELD(var_r26, s32 *, 4) = 0;
    FIELD(var_r26, s32 *, 8) = (s32) temp_r28;
    FIELD((var_r26 + (FIELD(var_r26, s32 *, 4) * 0xC)), u16 *, 0xC) = temp_r27;
    fn_800818FC(var_r26 + ((FIELD(var_r26, s32 *, 4) * 0xC) + 0x10), arg0);
    FIELD(var_r26, s32 *, 4) = (s32) (FIELD(var_r26, s32 *, 4) + 1);
    FIELD((var_r26 + (FIELD(var_r26, s32 *, 4) * 0xC)), s16 *, 0xC) = temp_r25;
    fn_800818FC(var_r26 + ((FIELD(var_r26, s32 *, 4) * 0xC) + 0x10), arg0 + temp_r27);
    var_r25 = 0;
    FIELD(var_r26, s32 *, 4) = (s32) (FIELD(var_r26, s32 *, 4) + 1);
block_29:
    temp_r0_2 = FIELD(arg0, u8 *, 9);
    switch ((s32) temp_r0_2) {                      /* irregular */
    case 1:
        var_r24 = 1;
        if (fn_80087D08(var_r26, sp44, sp30) < 0) {
            if (var_r25 == 1) {
                fn_80093AD4(var_r26);
            }
            fn_80081BF8(var_r26);
            return -1;
        }
        if (var_r25 == 1) {
            fn_80093AD4(var_r26);
        }
        fn_80081BF8(var_r26);
block_62:
        var_r27 = FIELD(lbl_804A2278, u8 **, 4);
        var_r28 = 0;
loop_70:
        if (var_r28 < (s16) FIELD(lbl_804A2278, s16 *, 0)) {
            if (((u16) FIELD(var_r27, u16 *, 4) == 1) && ((temp_r3_5 = FIELD(var_r27, u32 *, 8), ((temp_r3_5 == 0U) != 0)) || (temp_r3_5 == sp44)) && ((u8) FIELD(var_r27, u8 *, 0x18) == (u8) FIELD(arg0, u8 *, 9)) && ((u32) FIELD(var_r27, u32 *, 0x10) != 0U)) {
                fn_8009D678(var_r26, sp44, sp30, var_r28);
                var_r24 = 1;
            }
            var_r27 += 0x1C;
            var_r28 += 1;
            goto loop_70;
        }
        if (var_r24 == 1) {
            if (var_r25 == 1) {
                fn_80093AD4(var_r26);
            }
            fn_80081BF8(var_r26);
            return 0;
        }
        sp24 = 3;
        sp25 = 2;
        sp28 = 0;
        fn_8008801C(&sp24, arg0, arg1, arg2);
        if (var_r25 == 1) {
            fn_80093AD4(var_r26);
        }
        fn_80081BF8(var_r26);
        return -1;
    case 6:
        if (fn_80096910(var_r26, &sp40, &sp2C) < 0) {
            if (var_r25 == 1) {
                fn_80093AD4(var_r26);
            }
            fn_80081BF8(var_r26);
            return -1;
        }
        if (var_r25 == 1) {
            fn_80093AD4(var_r26);
        }
        fn_80081BF8(var_r26);
        return 0;
    case 17:
        temp_r3_6 = fn_8009C528(var_r26, &sp40, &sp2C, arg2);
        if (temp_r3_6 < 0) {
            if (temp_r3_6 != -2) {
                if (var_r25 == 1) {
                    fn_80093AD4(var_r26);
                }
                fn_80081BF8(var_r26);
                return -1;
            }
            sp24 = 3;
            sp25 = 3;
            sp28 = 0;
            temp_r23 = fn_8008801C(&sp24, arg0, arg1, arg2);
            if (var_r25 == 1) {
                fn_80093AD4(var_r26);
            }
            fn_80081BF8(var_r26);
            return temp_r23;
        }
        if (var_r25 == 1) {
            fn_80093AD4(var_r26);
        }
        fn_80081BF8(var_r26);
        return 0;
    default:
        var_r24 = 0;
        goto block_62;
    }
}

s16 fn_80089518(s32 arg0, s32 arg1, u8 *arg2, s32 arg3, s32 arg4) {
    u16 sp2E;
    s16 sp2C;
    s16 sp24;
    s16 sp22;
    s16 temp_r21;
    s16 temp_r25;
    s16 temp_r6;
    s16 var_r17;
    s16 var_r19;
    s16 var_r20;
    s16 var_r26;
    s16 var_r29;
    s16 var_r31;
    s32 temp_r29;
    s32 temp_r3_6;
    s32 temp_r3_9;
    s32 var_r24;
    u16 temp_r0;
    u16 temp_r22;
    u16 temp_r30;
    u16 temp_r3_4;
    u16 temp_r3_7;
    u32 temp_r3_5;
    u32 temp_r3_8;
    u8 temp_r3;
    u8 var_r27;
    u8 var_r28;
    u8 *temp_r3_10;
    u8 *temp_r3_2;
    u8 *temp_r3_3;
    u8 *var_r17_2;

    var_r28 = (FIELD(arg2, u8 *, 0) * 4) & 0x3C;
    if (var_r28 == 0x14) {
        var_r17 = arg3 - 0x14;
    } else {
        var_r17 = arg3 - var_r28;
    }
    if (var_r17 <= 0) {
        return -1;
    }
    fn_80074960(&sp2E, arg2 + 6, 2);
    temp_r0 = sp2E;
    temp_r22 = temp_r0 & 0xFFFFE000;
    sp2E = temp_r22;
    var_r27 = (u8) temp_r0;
    temp_r3 = FIELD(arg2, u8 *, 8) - 1;
    if (temp_r3 < 1U) {
        return -1;
    }
    FIELD(arg2, u8 *, 8) = temp_r3;
    temp_r3_2 = fn_8008AC98(arg0, arg1);
    if (temp_r3_2 == NULL) {
        return -6;
    }
    temp_r25 = FIELD(temp_r3_2, s16 *, 2);
    if ((s16) FIELD(temp_r3_2, s16 *, 0x12) == 1) {
        var_r24 = arg0;
    } else {
        var_r24 = FIELD(temp_r3_2, s32 *, 0xC);
    }
    var_r26 = fn_8008A42C(temp_r25);
    if (var_r26 < 0) {
        return var_r26;
    }
    if (var_r26 < (s32) (var_r28 + var_r17)) {
        if ((u8) (temp_r0 & 0x4000) != 0) {
            return -1;
        }
        temp_r3_3 = fn_80081C44();
        if (temp_r3_3 == NULL) {
            return -0x101;
        }
        var_r19 = var_r17;
        var_r17_2 = arg2 + var_r28;
        temp_r21 = (s16) ((s32) (var_r26 - var_r28) / 8);
loop_20:
        if (var_r26 > (s32) (var_r19 + var_r28)) {
            sp2E = temp_r22;
            var_r26 = var_r19;
            var_r29 = var_r19 % 8;
            var_r20 = (s16) (var_r19 / 8);
        } else {
            var_r20 = temp_r21;
            var_r29 = 0;
            sp2E |= 0x2000;
        }
        sp24 = (s16) var_r27;
        temp_r6 = sp24;
        sp24 = temp_r6 | sp2E;
        fn_80074960(arg2 + 6, &sp24, 2);
        temp_r29 = var_r20 * 8;
        temp_r30 = var_r29 + temp_r29;
        sp22 = var_r28 + temp_r30;
        fn_80074960(arg2 + 2, &sp22, 2);
        fn_80074940(arg2 + 0xA, 0, 2);
        temp_r3_4 = fn_80094760(arg2, (s16) ((s32) var_r28 / 2));
        temp_r3_5 = (temp_r3_4 >> 0x10U) + temp_r3_4;
        temp_r3_6 = temp_r3_5 + (temp_r3_5 >> 0x10U);
        sp2C = ~(temp_r3_6 | temp_r3_6);
        fn_80074960(arg2 + 0xA, &sp2C, 2);
        FIELD(temp_r3_3, s32 *, 4) = 0;
        FIELD(temp_r3_3, s32 *, 8) = (s32) temp_r30;
        *(temp_r3_3 + ((FIELD(temp_r3_3, s32 *, 4) * 0xC) + 0xC)) = (s16) temp_r30;
        fn_800818FC(temp_r3_3 + ((FIELD(temp_r3_3, s32 *, 4) * 0xC) + 0x10), var_r17_2, (s16) temp_r30);
        FIELD(temp_r3_3, s32 *, 4) = (s32) (FIELD(temp_r3_3, s32 *, 4) + 1);
        FIELD(temp_r3_3, s32 *, 8) = (s32) (FIELD(temp_r3_3, s32 *, 8) + var_r28);
        *(temp_r3_3 + ((FIELD(temp_r3_3, s32 *, 4) * 0xC) + 0xC)) = (s16) var_r28;
        fn_800818FC(temp_r3_3 + ((FIELD(temp_r3_3, s32 *, 4) * 0xC) + 0x10), arg2, (s16) var_r28);
        FIELD(temp_r3_3, s32 *, 4) = (s32) (FIELD(temp_r3_3, s32 *, 4) + 1);
        var_r31 = fn_8008A310(temp_r3_3, var_r24, temp_r25);
        if (var_r31 < 0) {
            fn_80081BF8(temp_r3_3);
        } else {
            var_r27 += var_r20;
            var_r17_2 += temp_r29;
            var_r28 = 0x14;
            if (var_r26 == var_r19) {
                var_r19 = 0;
            } else {
                var_r19 -= temp_r30;
            }
            if (var_r19 > 0) {
                goto loop_20;
            }
        }
        fn_80081BF8(temp_r3_3);
        goto block_33;
    }
    fn_80074940(arg2 + 0xA, 0, 2);
    temp_r3_7 = fn_80094760(arg2, (s16) ((s32) var_r28 / 2));
    temp_r3_8 = (temp_r3_7 >> 0x10U) + temp_r3_7;
    temp_r3_9 = temp_r3_8 + (temp_r3_8 >> 0x10U);
    sp2C = ~(temp_r3_9 | temp_r3_9);
    fn_80074960(arg2 + 0xA, &sp2C, 2);
    temp_r3_10 = fn_80081C44();
    if (temp_r3_10 == NULL) {
        return -0x101;
    }
    FIELD(temp_r3_10, s32 *, 4) = 0;
    FIELD(temp_r3_10, s32 *, 8) = (s32) var_r17;
    FIELD((temp_r3_10 + (FIELD(temp_r3_10, s32 *, 4) * 0xC)), s16 *, 0xC) = var_r17;
    fn_800818FC(temp_r3_10 + ((FIELD(temp_r3_10, s32 *, 4) * 0xC) + 0x10), arg2 + var_r28);
    FIELD(temp_r3_10, s32 *, 4) = (s32) (FIELD(temp_r3_10, s32 *, 4) + 1);
    FIELD(temp_r3_10, s32 *, 8) = (s32) (FIELD(temp_r3_10, s32 *, 8) + var_r28);
    FIELD((temp_r3_10 + (FIELD(temp_r3_10, s32 *, 4) * 0xC)), s16 *, 0xC) = (s16) var_r28;
    fn_800818FC(temp_r3_10 + ((FIELD(temp_r3_10, s32 *, 4) * 0xC) + 0x10), arg2);
    FIELD(temp_r3_10, s32 *, 4) = (s32) (FIELD(temp_r3_10, s32 *, 4) + 1);
    var_r31 = fn_8008A310(temp_r3_10, var_r24, temp_r25);
    fn_80081BF8(temp_r3_10);
block_33:
    return var_r31;
}

s32 fn_80089944(s32 arg0, s16 arg1, s32 arg2, s32 arg3, s32 arg4, s32 arg5, s32 arg6) {
    s32 var_r26;
    s32 var_r27;
    u8 *temp_r31;

    var_r26 = arg2;
    var_r27 = arg3;
    if ((arg1 >= (s16) FIELD(lbl_804A2278, s16 *, 0)) || (arg1 < 0)) {
        return -4;
    }
    temp_r31 = (u8 *) (FIELD(lbl_804A2278, s32 *, 4) + (arg1 * 0x1C));
    if ((u16) FIELD(temp_r31, u16 *, 4) == 0) {
        return -4;
    }
    if (fn_8008B2D8(FIELD(temp_r31, s32 *, 0xC)) == 0) {
        var_r26 = FIELD(temp_r31, s32 *, 0xC);
    }
    if (fn_8008B2D8(FIELD(temp_r31, s32 *, 8)) == 0) {
        var_r27 = FIELD(temp_r31, s32 *, 8);
    }
    return fn_80089A10((u8 *)(arg0), (u32)(var_r27), (u32)(var_r26), (u8)(arg6), (u8)(arg4), (u8)(arg5), (s8)(FIELD(temp_r31, u8 *, 0x18)));
}

s16 fn_80089A10(u8 *arg0, u32 arg1, u32 arg2, u8 arg3, u8 arg4, u8 arg5, s8 arg6) {
    s32 sp28;
    s32 sp24;
    s32 sp20;
    u32 sp10;
    u32 spC;
    s16 temp_r0_2;
    s16 temp_r0_3;
    s16 temp_r0_4;
    s16 temp_r19;
    s16 temp_r23;
    s16 temp_r26;
    s16 temp_r3;
    s16 temp_r3_2;
    s16 temp_r3_3;
    s16 temp_r3_4;
    s16 temp_r5;
    s16 var_r20;
    s16 var_r28;
    s16 var_r5;
    s16 var_r6;
    s32 temp_r0;
    s32 temp_r3_11;
    s32 temp_r3_8;
    s32 temp_r4;
    s32 var_r17;
    s32 var_r18;
    s32 var_r19;
    s32 var_r22;
    s32 var_r27;
    s32 var_r7;
    u16 temp_r3_6;
    u16 temp_r3_9;
    u16 temp_r6;
    u8 * temp_r29;
    u32 temp_r3_10;
    u32 temp_r3_7;
    u32 var_r24;
    u8 *temp_r15;
    u8 *temp_r16;
    u8 *temp_r25;
    u8 *temp_r3_5;
    u8 *var_r3;

    spC = arg1;
    sp10 = arg2;
    temp_r3_5 = fn_8008AC98(spC, sp10, lbl_804A2278);
    if (temp_r3_5 == NULL) {
        return -6;
    }
    if (sp10 == 0U) {
        temp_r3_4 = fn_8008A47C(&sp10, FIELD(temp_r3_5, u32 *, 0xC), FIELD(temp_r3_5, s16 *, 2));
        if (temp_r3_4 < 0) {
            return temp_r3_4;
        }
    }
    if (fn_8008B250(sp10, FIELD(temp_r3_5, s16 *, 2)) != 0) {
        temp_r3_3 = fn_8008A47C(&sp10, FIELD(temp_r3_5, u32 *, 0xC), FIELD(temp_r3_5, s16 *, 2));
        if (temp_r3_3 < 0) {
            return temp_r3_3;
        }
    }
    temp_r26 = FIELD(temp_r3_5, s16 *, 2);
    if ((s16) FIELD(temp_r3_5, s16 *, 0x12) == 1) {
        var_r24 = spC;
    } else {
        var_r24 = FIELD(temp_r3_5, u32 *, 0xC);
    }
    FIELD(lbl_804A2278, u8 *, 0xC) = 0x40U;
    temp_r25 = lbl_804A2278 + 0xC;
    FIELD(lbl_804A2278, u8 *, 0xC) = (u8) (FIELD(lbl_804A2278, u8 *, 0xC) | 5);
    if (arg4 != 0) {
        FIELD(temp_r25, u8 *, 1) = arg4;
    } else {
        FIELD(temp_r25, u8 *, 1) = (u8) FIELD(lbl_804A2278, u8 *, 0xA);
    }
    if (arg3 != 0) {
        FIELD(temp_r25, u8 *, 8) = arg3;
    } else {
        FIELD(temp_r25, u8 *, 8) = (u8) FIELD(lbl_804A2278, u8 *, 0xB);
    }
    temp_r0 = FIELD(arg0, s32 *, 8);
    if ((s16) temp_r0 == 0) {
        return 0;
    }
    temp_r19 = (s16) temp_r0 + 0x14;
    FIELD(temp_r25, s16 *, 2) = temp_r19;
    temp_r6 = FIELD(lbl_804A2278, u16 *, 8);
    FIELD(lbl_804A2278, u16 *, 8) = (u16) (temp_r6 + 1);
    FIELD(temp_r25, s8 *, 9) = arg6;
    FIELD(temp_r25, u16 *, 4) = (u16) FIELD(lbl_804A2278, u16 *, 8);
    fn_80074960(temp_r25 + 0xC, &sp10, 4);
    fn_80074960(temp_r25 + 0x10, &spC, 4);
    temp_r3_2 = fn_8008A42C(temp_r26);
    if (temp_r3_2 < 0) {
        return temp_r3_2;
    }
    if (temp_r19 <= temp_r3_2) {
        FIELD(temp_r25, u16 *, 6) = 0U;
        if (arg5 != 0) {
            FIELD(temp_r25, u16 *, 6) = 0x4000U;
        }
        FIELD(temp_r25, s16 *, 0xA) = 0;
        temp_r3_6 = fn_80094760(temp_r25, 0xA);
        temp_r3_7 = (temp_r3_6 >> 0x10U) + temp_r3_6;
        temp_r3_8 = temp_r3_7 + (temp_r3_7 >> 0x10U);
        FIELD(temp_r25, s16 *, 0xA) = (s16) ~(temp_r3_8 | temp_r3_8);
        FIELD(arg0, s32 *, 8) = (s32) (FIELD(arg0, s32 *, 8) + 0x14);
        FIELD((arg0 + (FIELD(arg0, s32 *, 4) * 0xC)), s16 *, 0xC) = 0x14;
        fn_800818FC(arg0 + ((FIELD(arg0, s32 *, 4) * 0xC) + 0x10), temp_r25, 0x14);
        FIELD(arg0, s32 *, 4) = (s32) (FIELD(arg0, s32 *, 4) + 1);
        return fn_8008A310(arg0, var_r24, temp_r26);
    }
    var_r22 = 0;
    if (arg5 != 0) {
        return -2;
    }
    temp_r23 = (s16) ((s32) (temp_r3_2 - 0x14) / 8) * 8;
    FIELD(temp_r25, u16 *, 6) = 0U;
loop_28:
    sp24 = 0;
    var_r5 = temp_r23;
    var_r6 = 0;
    sp28 = 0;
    temp_r4 = FIELD(arg0, s32 *, 4) - 1;
    var_r7 = temp_r4;
    var_r3 = arg0 + (var_r7 * 0xC);
loop_30:
    if ((var_r5 > 0) && (var_r7 >= 0)) {
        temp_r0_2 = FIELD(var_r3, s16 *, 0xC);
        var_r6 += 1;
        var_r3 -= 0xC;
        var_r5 -= temp_r0_2;
        var_r7 -= 1;
        goto loop_30;
    }
    var_r19 = temp_r4;
    var_r27 = var_r6 - 1;
    var_r17 = var_r19 * 0xC;
    var_r18 = var_r27 * 0xC;
    var_r28 = temp_r23;
    var_r20 = 0;
loop_39:
    if ((var_r28 > 0) && (var_r27 >= 0)) {
        temp_r15 = arg0 + var_r17;
        temp_r16 = (u8*)&sp20 + var_r18;
        temp_r29 = temp_r15 + 0x10;
        fn_80074960(temp_r16 + 0x10, temp_r29, 8);
        temp_r0_3 = FIELD(temp_r15, s16 *, 0xC);
        if (temp_r0_3 > var_r28) {
            FIELD(temp_r16, s16 *, 0xC) = var_r28;
            sp28 += var_r28;
            FIELD(temp_r15, s16 *, 0xC) = (s16) (FIELD(temp_r15, s16 *, 0xC) - var_r28);
            FIELD(arg0, s32 *, 8) = (s32) (FIELD(arg0, s32 *, 8) - var_r28);
            fn_800817EC((BufCursor*)temp_r29, (u32)var_r28);
            var_r28 = 0;
        } else {
            FIELD(temp_r16, s16 *, 0xC) = temp_r0_3;
            sp28 += FIELD(temp_r15, s16 *, 0xC);
            FIELD(arg0, s32 *, 8) = (s32) (FIELD(arg0, s32 *, 8) - FIELD(temp_r15, s16 *, 0xC));
            temp_r0_4 = FIELD(temp_r15, s16 *, 0xC);
            var_r28 -= temp_r0_4;
            if (var_r19 == 0) {
                var_r28 = temp_r0_4;
                var_r20 = 1;
                var_r27 -= 1;
                var_r18 -= 0xC;
                var_r19 -= 1;
                var_r17 -= 0xC;
            } else {
                var_r19 -= 1;
                var_r17 -= 0xC;
                FIELD(arg0, s32 *, 4) = (s32) (FIELD(arg0, s32 *, 4) - 1);
                var_r27 -= 1;
                var_r18 -= 0xC;
            }
        }
        sp24 += 1;
        goto loop_39;
    }
    if (var_r20 == 1) {
        FIELD(temp_r25, u16 *, 6) = 0U;
    } else {
        FIELD(temp_r25, u16 *, 6) = 0x2000U;
    }
    FIELD(temp_r25, u16 *, 6) = (u16) (FIELD(temp_r25, u16 *, 6) | var_r22);
    temp_r5 = sp28 + 0x14;
    FIELD(temp_r25, s16 *, 2) = temp_r5;
    FIELD(temp_r25, s16 *, 0xA) = 0;
    temp_r3_9 = fn_80094760(temp_r25, 0xA, temp_r5);
    temp_r3_10 = (temp_r3_9 >> 0x10U) + temp_r3_9;
    temp_r3_11 = temp_r3_10 + (temp_r3_10 >> 0x10U);
    FIELD(temp_r25, s16 *, 0xA) = (s16) ~(temp_r3_11 | temp_r3_11);
    sp28 += 0x14;
    *(&sp20 + ((sp24 * 0xC) + 0xC)) = 0x14;
    fn_800818FC(&sp20 + ((sp24 * 0xC) + 0x10), temp_r25, 0x14);
    sp24 += 1;
    temp_r3 = fn_8008A310(&sp20, var_r24, temp_r26);
    if (temp_r3 < 0) {
        return temp_r3;
    }
    var_r22 += temp_r23 / 8;
    if (var_r20 == 1) {
        return 0;
    }
    goto loop_28;
}

u16 fn_80089EC8(s32 arg0, s32 arg1, s8 arg2, u8 *arg3, s16 arg4) {
    s16 sp26;
    s8 sp25;
    s8 sp24;
    s32 sp20;
    s32 sp1C;
    s32 temp_r3;
    u16 temp_r31;
    u16 temp_r31_2;
    u32 temp_r3_2;

    sp1C = arg0;
    sp20 = arg1;
    sp24 = 0;
    sp25 = arg2;
    if (arg4 == 0) {
        sp26 = FIELD(arg3, s32 *, 8) - FIELD(arg3, s16 *, 0xC);
    } else {
        sp26 = (s16) FIELD(arg3, s32 *, 8);
    }
    temp_r31 = fn_80094760(&sp1C, 6);
    temp_r31_2 = temp_r31 + fn_8008150C(arg3, arg4);
    temp_r3_2 = (temp_r31_2 >> 0x10U) + temp_r31_2;
    temp_r3 = temp_r3_2 + (temp_r3_2 >> 0x10U);
    return (u16) ~(temp_r3 | temp_r3);
}

u16 fn_80089F7C(void) {
    s32 temp_r3;
    u16 temp_r3_2;
    u32 temp_r3_3;

    temp_r3_2 = fn_8008150C();
    temp_r3_3 = (temp_r3_2 >> 0x10U) + temp_r3_2;
    temp_r3 = temp_r3_3 + (temp_r3_3 >> 0x10U);
    return (u16) ~(temp_r3 | temp_r3);
}

s32 fn_80089FB8(s16 arg0) {
    u8 *temp_r31;

    if ((arg0 >= (s16) FIELD(lbl_804A2278, s16 *, 0)) || (arg0 < 0)) {
        return -4;
    }
    temp_r31 = (u8 *) (FIELD(lbl_804A2278, s32 *, 4) + (arg0 * 0x1C));
    if ((u16) FIELD(temp_r31, u16 *, 4) == 0) {
        return -4;
    }
    fn_8009F018(FIELD(temp_r31, s32 *, 0x14), 1, 0xFF);
    FIELD(temp_r31, u16 *, 4) = 0U;
    return 0;
}

s32 fn_8008A040(s16 arg0, s32 arg1, s32 arg2, u32 arg3) {
    u8 *temp_r7;

    if ((arg0 >= (s16) FIELD(lbl_804A2278, s16 *, 0)) || (arg0 < 0)) {
        return -4;
    }
    temp_r7 = (u8 *) (FIELD(lbl_804A2278, s32 *, 4) + (arg0 * 0x1C));
    if ((u16) FIELD(temp_r7, u16 *, 4) == 0) {
        return -4;
    }
    if ((u32) FIELD(temp_r7, u32 *, 0x10) != 0U) {
        return -4;
    }
    FIELD(temp_r7, s32 *, 8) = arg1;
    FIELD(temp_r7, s32 *, 0x14) = arg2;
    FIELD(temp_r7, u32 *, 0x10) = arg3;
    return 0;
}

s32 fn_8008A0B0(s16 arg0, u32 arg1, u8 arg2) {
    s16 var_r5;
    u8 *temp_r6;
    u8 *var_r7;

    if ((arg0 >= (s16) FIELD(lbl_804A2278, s16 *, 0)) || (arg0 < 0)) {
        return -4;
    }
    if ((arg2 == 6) || (arg2 == 0x11)) {
        return -3;
    }
    if ((arg1 != 0U) && (fn_8008B19C(arg1) < 0)) {
        return -4;
    }
    temp_r6 = FIELD(lbl_804A2278, u8 **, 4) + (arg0 * 0x1C);
    if ((u16) FIELD(temp_r6, u16 *, 4) == 0) {
        return -4;
    }
    var_r7 = FIELD(lbl_804A2278, u8 **, 4);
    var_r5 = 0;
loop_16:
    if (var_r5 >= (s16) FIELD(lbl_804A2278, s16 *, 0)) {
        FIELD(temp_r6, u32 *, 0xC) = arg1;
        FIELD(temp_r6, u8 *, 0x18) = arg2;
        return 0;
    }
    if (((u16) FIELD(var_r7, u16 *, 4) != 0) && ((u8) FIELD(var_r7, u8 *, 0x18) == arg2)) {
        return -3;
    }
    var_r5 += 1;
    var_r7 += 0x1C;
    goto loop_16;
}

s16 fn_8008A1D4(void) {
    s16 var_r3;
    u8 *var_r5;

    var_r5 = FIELD(lbl_804A2278, u8 **, 4);
    var_r3 = 0;
loop_4:
    if (var_r3 >= (s16) FIELD(lbl_804A2278, s16 *, 0)) {
        return -0x105;
    }
    if ((u16) FIELD(var_r5, u16 *, 4) == 0) {
        FIELD(var_r5, s8 *, 0) = 0x49;
        FIELD(var_r5, s8 *, 1) = 0x50;
        FIELD(var_r5, s8 *, 2) = 0x34;
        FIELD(var_r5, s8 *, 3) = (s8) var_r3;
        FIELD(var_r5, u16 *, 4) = 1U;
        FIELD(var_r5, s32 *, 8) = 0;
        FIELD(var_r5, s32 *, 0xC) = 0;
        FIELD(var_r5, s8 *, 0x18) = 0;
        FIELD(var_r5, s32 *, 0x10) = 0;
        FIELD(var_r5, s32 *, 0x14) = 0;
        return var_r3;
    }
    var_r5 += 0x1C;
    var_r3 += 1;
    goto loop_4;
}
