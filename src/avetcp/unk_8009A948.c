/* AVE-TCP: unk_8009A948 (m2c draft; see docs/avetcp.md). Names are placeholders.
 * NONMATCHING: m2c draft. */
#include "avetcp/avetcp.h"

/* still largely m2c output: fields are reached by offset */
#define FIELD(expr, type_ptr, offset) (*(type_ptr)((s8*)(expr) + (offset)))


s32 fn_800818FC();
s32 fn_8009DCDC();
s32 fn_8009DFD8();
s32 fn_8009E410();

s32 fn_8009A948(u8 *arg0, u16 arg1, u8 *arg2);
void fn_8009ADB0(u8 *arg0);
s32 fn_8009B058(u8 *arg0, u16 arg1, u8 *arg2, u8 *arg3);
void fn_8009B4E4(u8 *arg0, s16 arg1, s32 arg2, s32 arg3);
void fn_8009B588(u8 *arg0);
void fn_8009B618(u8 *arg0);
s32 fn_8009B73C(u32 arg0, u8 *arg1);
s32 fn_8009BB54(u16 arg0, u32 arg1, u8 *arg2, u8 *arg3);
s32 fn_8009C314(s32 arg0, u8 *arg1, s32 arg2);

s32 fn_8009A948(u8 *arg0, u16 arg1, u8 *arg2) {
    s32 sp1C;
    s32 sp14;
    s16 temp_r0;
    s16 temp_r0_6;
    u32 temp_r29;
    s16 temp_r6;
    s16 var_r28;
    s32 temp_r3_5;
    u16 var_r27;
    u16 var_r4;
    u32 temp_r0_2;
    u32 temp_r0_3;
    u32 temp_r0_4;
    u32 temp_r0_5;
    u32 temp_r0_7;
    u32 temp_r24;
    u32 temp_r30;
    u32 temp_r3;
    u32 temp_r3_2;
    u32 temp_r3_3;
    u32 temp_r3_4;
    u32 temp_r5;
    u32 temp_r6_2;
    u32 temp_r7;
    u32 var_r30;
    u8 *var_r31;
    u8 *var_r31_2;
    u8 *var_r5;

    var_r4 = arg1;
    temp_r29 = TCB_INDEX((Tcb *) arg2);
    if (!(((u8) FIELD(arg2, u8 *, 0x204) >> 6U) & 1)) {
        temp_r7 = FIELD(arg0, u32 *, 4);
        var_r5 = arg0 + 0xC;
        var_r27 = 0;
        var_r28 = 1;
loop_5:
        if ((u32) var_r28 < temp_r7) {
            temp_r6 = FIELD(var_r5, s16 *, 0xC);
            if ((u16) temp_r6 > var_r4) {
                var_r27 = var_r4;
            } else {
                var_r4 -= temp_r6;
                var_r5 += 0xC;
                var_r28 += 1;
                goto loop_5;
            }
        }
        if ((u32) var_r28 == temp_r7) {
            return 0;
        }
        if ((u8) FIELD(arg2, u8 *, 0xE8) != 0) {
            fn_80074960(&sp1C, arg2 + 0xE4, 8);
            var_r31 = arg0 + (var_r28 * 0xC);
loop_29:
            if ((u32) var_r28 >= (u32) FIELD(arg0, u32 *, 4)) {
                FIELD(arg2, u8 *, 0xE8) = 0U;
                fn_8009DFD8(temp_r29, FIELD(arg2, s32 *, 0x200), (s16) FIELD(arg2, u32 *, 0xF0));
                if ((u8) FIELD(arg2, u8 *, 0xE8) == 0) {

                } else {
                    temp_r0 = FIELD(arg2, s16 *, 6);
                    if ((u32) temp_r0 <= 0xAU) {
                        switch (temp_r0) {          /* switch 2 */
                        case 0:                     /* switch 2 */
                        case 5:                     /* switch 2 */
                        case 7:                     /* switch 2 */
                        case 8:                     /* switch 2 */
                        case 10:                    /* switch 2 */
                            FIELD(arg2, u8 *, 0xE8) = 0U;
                            fn_8009DFD8(temp_r29, FIELD(arg2, s32 *, 0x200), -7);
                            break;
                        }
                    }
                }
            } else {
                fn_80074960(&sp14, var_r31 + 0x10, 8);
                if (var_r27 != 0) {
                    fn_800817EC((BufCursor*)((u8*)&sp14), (u32) var_r27);
                }
                temp_r24 = FIELD(var_r31, s16 *, 0xC) - var_r27;
                temp_r30 = FIELD(arg2, u32 *, 0xEC) - FIELD(arg2, u32 *, 0xF0);
                if (temp_r30 >= temp_r24) {
                    fn_8008190C((BufCursor*)((u8*)&sp1C), (BufCursor*)((u8*)&sp14), (u32)(temp_r24));
                    FIELD(arg2, u32 *, 0xF0) = (u32) (FIELD(arg2, u32 *, 0xF0) + temp_r24);
                    FIELD(arg2, u32 *, 0xDC) = (u32) (FIELD(arg2, u32 *, 0xDC) + temp_r24);
                    temp_r0_2 = FIELD(arg2, u32 *, 0xDC);
                    temp_r3 = FIELD(arg2, u32 *, 0x534);
                    if (temp_r0_2 >= temp_r3) {
                        FIELD(arg2, u32 *, 0xDC) = (u32) (temp_r0_2 - temp_r3);
                    }
                    FIELD(arg2, u32 *, 0xE0) = (u32) (FIELD(arg2, u32 *, 0xE0) + temp_r24);
                    temp_r0_3 = FIELD(arg2, u32 *, 0xE0);
                    temp_r3_2 = FIELD(arg2, u32 *, 0x534);
                    if (temp_r0_3 >= temp_r3_2) {
                        FIELD(arg2, u32 *, 0xE0) = (u32) (temp_r0_3 - temp_r3_2);
                    }
                    fn_800817EC((BufCursor*)((u8*)&sp1C), (u32)(temp_r24));
                    var_r27 = 0;
                    var_r31 += 0xC;
                    var_r28 += 1;
                } else {
                    fn_8008190C((BufCursor*)((u8*)&sp1C), (BufCursor*)((u8*)&sp14), (u32)(temp_r30));
                    FIELD(arg2, u32 *, 0xF0) = (u32) (FIELD(arg2, u32 *, 0xF0) + temp_r30);
                    FIELD(arg2, u32 *, 0xDC) = (u32) (FIELD(arg2, u32 *, 0xDC) + temp_r30);
                    temp_r0_4 = FIELD(arg2, u32 *, 0xDC);
                    temp_r3_3 = FIELD(arg2, u32 *, 0x534);
                    if (temp_r0_4 >= temp_r3_3) {
                        FIELD(arg2, u32 *, 0xDC) = (u32) (temp_r0_4 - temp_r3_3);
                    }
                    FIELD(arg2, u32 *, 0xE0) = (u32) (FIELD(arg2, u32 *, 0xE0) + temp_r30);
                    temp_r0_5 = FIELD(arg2, u32 *, 0xE0);
                    temp_r3_4 = FIELD(arg2, u32 *, 0x534);
                    if (temp_r0_5 >= temp_r3_4) {
                        FIELD(arg2, u32 *, 0xE0) = (u32) (temp_r0_5 - temp_r3_4);
                    }
                    var_r27 += temp_r30;
                }
                if ((u32) FIELD(arg2, u32 *, 0xEC) == (u32) FIELD(arg2, u32 *, 0xF0)) {
                    FIELD(arg2, u8 *, 0xE8) = 0U;
                    fn_8009DFD8(temp_r29, FIELD(arg2, s32 *, 0x200), (s16) FIELD(arg2, u32 *, 0xF0));
                    if ((u8) FIELD(arg2, u8 *, 0xE8) != 0) {
                        fn_80074960(&sp1C, arg2 + 0xE4, 8);
                        if ((u32) var_r28 >= (u32) FIELD(arg0, u32 *, 4)) {
                            temp_r0_6 = FIELD(arg2, s16 *, 6);
                            if ((u32) temp_r0_6 <= 0xAU) {
                                switch (temp_r0_6) { /* switch 1 */
                                case 0:             /* switch 1 */
                                case 5:             /* switch 1 */
                                case 7:             /* switch 1 */
                                case 8:             /* switch 1 */
                                case 10:            /* switch 1 */
                                    FIELD(arg2, u8 *, 0xE8) = 0U;
                                    fn_8009DFD8(temp_r29, FIELD(arg2, s32 *, 0x200), -7);
                                    break;
                                }
                            }
                        } else {
                            goto loop_29;
                        }
                    } else {
                        goto block_36;
                    }
                } else {
                    goto loop_29;
                }
            }
        } else {
block_36:
            fn_80074960(&sp1C, arg2 + 0xC8, 8);
            fn_800817EC((BufCursor*)((u8*)&sp1C), (u32)(FIELD(arg2, u32 *, 0xE0)));
            var_r31_2 = arg0 + (var_r28 * 0xC);
loop_46:
            if ((u32) var_r28 < (u32) FIELD(arg0, u32 *, 4)) {
                fn_80074960(&sp14, var_r31_2 + 0x10, 8);
                if (var_r27 != 0) {
                    fn_800817EC((BufCursor*)((u8*)&sp14), (u32) var_r27);
                }
                var_r30 = FIELD(var_r31_2, s16 *, 0xC) - var_r27;
                temp_r0_7 = FIELD(arg2, u32 *, 0x534) - FIELD(arg2, s32 *, 0xD8);
                if (var_r30 > temp_r0_7) {
                    var_r30 = temp_r0_7;
                }
                FIELD(arg2, s32 *, 0xD8) = (s32) (FIELD(arg2, s32 *, 0xD8) + var_r30);
                temp_r5 = FIELD(arg2, u32 *, 0xE0);
                temp_r6_2 = FIELD(arg2, u32 *, 0x534);
                if ((u32) (temp_r5 + var_r30) >= temp_r6_2) {
                    fn_8008190C((BufCursor*)((u8*)&sp1C), (BufCursor*)((u8*)&sp14), (u32)(temp_r6_2 - temp_r5));
                    fn_80074960(&sp1C, arg2 + 0xC8, 8);
                    fn_800817EC((BufCursor*)((u8*)&sp14), (u32)(FIELD(arg2, u32 *, 0x534) - FIELD(arg2, u32 *, 0xE0)));
                    temp_r3_5 = FIELD(arg2, u32 *, 0x534) - FIELD(arg2, u32 *, 0xE0);
                    FIELD(arg2, u32 *, 0xE0) = 0U;
                    var_r30 -= temp_r3_5;
                }
                if (var_r30 != 0U) {
                    fn_8008190C((BufCursor*)((u8*)&sp1C), (BufCursor*)((u8*)&sp14), (u32)(var_r30));
                    FIELD(arg2, u32 *, 0xE0) = (u32) (FIELD(arg2, u32 *, 0xE0) + var_r30);
                    fn_800817EC((BufCursor*)((u8*)&sp1C), (u32)(var_r30));
                }
                var_r27 = 0;
                var_r31_2 += 0xC;
                var_r28 += 1;
                goto loop_46;
            }
        }
        fn_8009ADB0(arg2);
        return 0;
    }
    return -1;
}

void fn_8009ADB0(u8 *arg0) {
    s16 temp_r4_3;
    s16 temp_r5;
    s16 var_r31;
    s16 var_r4_2;
    s16 var_r6;
    s16 var_r7_2;
    u8 * temp_r5_3;
    s32 temp_r3_2;
    s32 temp_r4;
    s32 temp_r4_4;
    s32 temp_r5_2;
    s32 temp_r6;
    s32 temp_r6_2;
    s32 temp_r7;
    s32 var_r3_2;
    u32 temp_r0;
    u32 temp_r4_2;
    u8 *temp_r3;
    u8 *var_r3;
    u8 *var_r4;
    u8 *var_r6_2;
    u8 *var_r7;

    temp_r5 = FIELD(arg0, s16 *, 0xF8);
    if (temp_r5 != -1) {
        var_r4 = arg0;
        var_r6 = 0;
loop_4:
        if (var_r6 <= temp_r5) {
            if ((FIELD(arg0, s32 *, 0x228) - FIELD(var_r4, s32 *, 0x100)) >= 0) {
                var_r4 += 8;
                var_r6 += 1;
                goto loop_4;
            }
        }
        if ((var_r6 <= temp_r5) && (temp_r4 = FIELD(arg0, s32 *, 0x228), temp_r3 = arg0 + (var_r6 * 8), (((temp_r4 - FIELD(temp_r3, s32 *, 0xFC)) < 0) == 0))) {
            temp_r3_2 = FIELD(temp_r3, s32 *, 0x100) - temp_r4;
            FIELD(arg0, u32 *, 0xE0) = (u32) (FIELD(arg0, u32 *, 0xE0) + temp_r3_2);
            temp_r0 = FIELD(arg0, u32 *, 0xE0);
            temp_r4_2 = FIELD(arg0, u32 *, 0x534);
            if (temp_r0 >= temp_r4_2) {
                FIELD(arg0, u32 *, 0xE0) = (u32) (temp_r0 - temp_r4_2);
            }
            var_r31 = var_r6 + 1;
            FIELD(arg0, s32 *, 0xD8) = (s32) (FIELD(arg0, s32 *, 0xD8) + temp_r3_2);
            FIELD(arg0, s32 *, 0x228) = (s32) FIELD(temp_r3, s32 *, 0x100);
        } else {
            var_r31 = var_r6;
        }
        fn_8009B588(arg0);
        if (var_r31 > 0) {
            var_r4_2 = 0;
            FIELD(arg0, s16 *, 0xF8) = (s16) (FIELD(arg0, s16 *, 0xF8) - var_r31);
            if (var_r31 > 0) {
                if (var_r31 > 8) {
                    var_r3 = arg0;
loop_16:
                    if (var_r4_2 < (s16) (var_r31 - 8)) {
                        var_r4_2 += 8;
                        FIELD(arg0, s32 *, 0xF4) = (s32) (FIELD(arg0, s32 *, 0xF4) - (FIELD(var_r3, s32 *, 0x100) - FIELD(var_r3, s32 *, 0xFC)));
                        FIELD(arg0, s32 *, 0xF4) = (s32) (FIELD(arg0, s32 *, 0xF4) - (FIELD(var_r3, s32 *, 0x108) - FIELD(var_r3, s32 *, 0x104)));
                        FIELD(arg0, s32 *, 0xF4) = (s32) (FIELD(arg0, s32 *, 0xF4) - (FIELD(var_r3, s32 *, 0x110) - FIELD(var_r3, s32 *, 0x10C)));
                        FIELD(arg0, s32 *, 0xF4) = (s32) (FIELD(arg0, s32 *, 0xF4) - (FIELD(var_r3, s32 *, 0x118) - FIELD(var_r3, s32 *, 0x114)));
                        FIELD(arg0, s32 *, 0xF4) = (s32) (FIELD(arg0, s32 *, 0xF4) - (FIELD(var_r3, s32 *, 0x120) - FIELD(var_r3, s32 *, 0x11C)));
                        FIELD(arg0, s32 *, 0xF4) = (s32) (FIELD(arg0, s32 *, 0xF4) - (FIELD(var_r3, s32 *, 0x128) - FIELD(var_r3, s32 *, 0x124)));
                        FIELD(arg0, s32 *, 0xF4) = (s32) (FIELD(arg0, s32 *, 0xF4) - (FIELD(var_r3, s32 *, 0x130) - FIELD(var_r3, s32 *, 0x12C)));
                        temp_r7 = FIELD(var_r3, s32 *, 0x134);
                        temp_r6 = FIELD(var_r3, s32 *, 0x138);
                        var_r3 += 0x40;
                        FIELD(arg0, s32 *, 0xF4) = (s32) (FIELD(arg0, s32 *, 0xF4) - (temp_r6 - temp_r7));
                        goto loop_16;
                    }
                }
                var_r7 = arg0 + (var_r4_2 * 8);
loop_20:
                if (var_r4_2 < var_r31) {
                    temp_r6_2 = FIELD(var_r7, s32 *, 0xFC);
                    var_r4_2 += 1;
                    temp_r5_2 = FIELD(var_r7, s32 *, 0x100);
                    var_r7 += 8;
                    FIELD(arg0, s32 *, 0xF4) = (s32) (FIELD(arg0, s32 *, 0xF4) - (temp_r5_2 - temp_r6_2));
                    goto loop_20;
                }
            }
            var_r6_2 = arg0;
            var_r3_2 = var_r31 * 8;
            var_r7_2 = 0;
loop_23:
            temp_r4_3 = FIELD(arg0, s16 *, 0xF8);
            if (var_r7_2 <= temp_r4_3) {
                temp_r5_3 = arg0 + (var_r3_2 + 0xFC);
                temp_r4_4 = FIELD(temp_r5_3, s32 *, 0);
                var_r3_2 += 8;
                var_r7_2 += 1;
                FIELD(var_r6_2, s32 *, 0xFC) = temp_r4_4;
                FIELD(var_r6_2, s32 *, 0x100) = (s32) FIELD(temp_r5_3, s32 *, 4);
                var_r6_2 += 8;
                goto loop_23;
            }
            if (temp_r4_3 == -1) {
                FIELD(arg0, s16 *, 0xFA) = -1;
                return;
            }
            FIELD(arg0, s16 *, 0xFA) = 0;
        }
    }
}

s32 fn_8009B058(u8 *arg0, u16 arg1, u8 *arg2, u8 *arg3) {
    s32 sp2C;
    s32 sp24;
    s16 temp_r4;
    s16 temp_r6;
    s16 temp_r6_2;
    s16 temp_r7_2;
    s16 temp_r7_4;
    s16 temp_r8_4;
    s16 temp_r9_2;
    s16 var_r11;
    s16 var_r11_2;
    s16 var_r30_3;
    s32 temp_r0_3;
    s32 temp_r0_4;
    s32 temp_r11;
    s32 temp_r28;
    s32 temp_r3;
    s32 temp_r3_2;
    s32 temp_r3_3;
    s32 temp_r3_4;
    s32 temp_r7_3;
    s32 temp_r7_5;
    s32 temp_r8_2;
    s32 temp_r8_3;
    s32 temp_r8_5;
    s32 temp_r9;
    s32 var_r28;
    u16 temp_r0;
    u16 var_r29;
    u16 var_r30;
    u16 var_r4;
    u32 temp_r0_2;
    u32 temp_r5;
    u32 temp_r7;
    u32 temp_r8;
    u32 var_ctr;
    u32 var_r30_2;
    u32 var_r31;
    u8 *temp_r4_2;
    u8 *temp_r4_3;
    u8 *temp_r4_4;
    u8 *temp_r5_2;
    u8 *var_r12;
    u8 *var_r12_2;
    u8 *var_r24;
    u8 *var_r3;
    u8 *var_r5;
    u8 *var_r9;
    u8 *var_r9_2;

    var_r4 = arg1;
    if (!(((u8) FIELD(arg2, u8 *, 0x204) >> 6U) & 1)) {
        var_r30 = 0;
        var_r28 = 0;
        temp_r9 = FIELD(arg3, s32 *, 4) - FIELD(arg2, s32 *, 0x228);
        if (temp_r9 <= 0) {
            return 0;
        }
        temp_r8 = FIELD(arg2, u32 *, 0x534);
        if ((u32) (temp_r9 + (FIELD(arg0, s32 *, 8) - var_r4)) > (u32) (temp_r8 - FIELD(arg2, s32 *, 0xD8))) {
            return 0;
        }
        temp_r7 = FIELD(arg0, u32 *, 4);
        var_r5 = arg0;
        var_r31 = 0;
        var_ctr = temp_r7;
        if (temp_r7 > 0U) {
loop_6:
            temp_r6 = FIELD(var_r5, s16 *, 0xC);
            if ((u16) temp_r6 > var_r4) {
                var_r30 = var_r4;
            } else {
                var_r4 -= temp_r6;
                var_r5 += 0xC;
                var_r31 += 1;
                var_ctr -= 1;
                if (var_ctr != 0U) {
                    goto loop_6;
                }
            }
        }
        if (var_r31 == temp_r7) {
            return 0;
        }
        temp_r0 = FIELD(arg2, s32 *, 0xE0) + temp_r9;
        var_r29 = temp_r0;
        if (temp_r0 > temp_r8) {
            var_r29 -= temp_r8;
        }
        fn_80074960(&sp2C, arg2 + 0xC8, 8);
        fn_800817EC((BufCursor*)((u8*)&sp2C), (u32)(var_r29));
        var_r24 = arg0 + (var_r31 * 0xC);
loop_23:
        if (var_r31 < (u32) FIELD(arg0, u32 *, 4)) {
            fn_80074960(&sp24, var_r24 + 0x10, 8);
            if (var_r30 != 0) {
                fn_800817EC((BufCursor*)((u8*)&sp24), (u32)(var_r30));
            }
            temp_r5 = FIELD(arg2, u32 *, 0x534);
            var_r30_2 = FIELD(var_r24, s16 *, 0xC) - var_r30;
            temp_r0_2 = temp_r5 - FIELD(arg2, s32 *, 0xD8);
            if (var_r30_2 > temp_r0_2) {
                var_r30_2 = temp_r0_2;
            }
            var_r28 += var_r30_2;
            if ((u32) (var_r29 + var_r30_2) >= temp_r5) {
                fn_8008190C((BufCursor*)((u8*)&sp2C), (BufCursor*)((u8*)&sp24), (u32)(temp_r5 - var_r29));
                fn_80074960(&sp2C, arg2 + 0xC8, 8);
                fn_800817EC((BufCursor*)((u8*)&sp24), (u32)(FIELD(arg2, u32 *, 0x534) - var_r29));
                var_r30_2 -= FIELD(arg2, u32 *, 0x534) - var_r29;
            }
            if (var_r30_2 != 0U) {
                fn_8008190C((BufCursor*)((u8*)&sp2C), (BufCursor*)((u8*)&sp24), (u32)(var_r30_2));
                fn_800817EC((BufCursor*)((u8*)&sp2C), (u32)((u16) (s16) var_r30_2));
            }
            var_r30 = 0;
            var_r24 += 0xC;
            var_r31 += 1;
            goto loop_23;
        }
        temp_r4 = FIELD(arg2, s16 *, 0xF8);
        temp_r0_3 = FIELD(arg3, s32 *, 4);
        temp_r28 = temp_r0_3 + var_r28;
        if (temp_r4 == -1) {
            fn_8009B4E4(arg2, 0, temp_r0_3, temp_r28);
            FIELD(arg2, s16 *, 0xFA) = 0;
        } else {
            if ((temp_r0_3 - FIELD(arg2, s32 *, 0xFC)) <= 0) {
                fn_8009B4E4(arg2, 0, temp_r0_3, temp_r28);
                var_r30_3 = 0;
                goto block_41;
            }
            var_r3 = arg2 + 8;
            var_r30_3 = 1;
loop_35:
            if (var_r30_3 > temp_r4) {
                goto block_36;
            }
            if ((temp_r0_3 - FIELD(var_r3, s32 *, 0xFC)) <= 0) {
                temp_r4_2 = arg2 + (var_r30_3 * 8);
                temp_r3 = FIELD(temp_r4_2, s32 *, 0xF8);
                if ((temp_r0_3 - temp_r3) <= 0) {
                    temp_r3_2 = temp_r28 - temp_r3;
                    if (temp_r3_2 >= 0) {
                        var_r30_3 -= 1;
                        FIELD(arg2, s32 *, 0xF4) = (s32) (FIELD(arg2, s32 *, 0xF4) + temp_r3_2);
                        FIELD(temp_r4_2, s32 *, 0xF8) = temp_r28;
                        goto block_36;
                    }
                } else {
                    fn_8009B4E4(arg2, var_r30_3, temp_r0_3, temp_r28);
block_36:
                    if (var_r30_3 == (s32) (FIELD(arg2, s16 *, 0xF8) + 1)) {
                        temp_r4_3 = arg2 + (var_r30_3 * 8);
                        temp_r3_3 = FIELD(temp_r4_3, s32 *, 0xF8);
                        if ((temp_r0_3 - temp_r3_3) <= 0) {
                            temp_r3_4 = temp_r28 - temp_r3_3;
                            if (temp_r3_4 >= 0) {
                                var_r30_3 -= 1;
                                FIELD(arg2, s32 *, 0xF4) = (s32) (FIELD(arg2, s32 *, 0xF4) + temp_r3_4);
                                FIELD(temp_r4_3, s32 *, 0xF8) = temp_r28;
                                goto block_41;
                            }
                        } else {
                            fn_8009B4E4(arg2, var_r30_3, temp_r0_3, temp_r28);
                            goto block_41;
                        }
                    } else {
block_41:
                        FIELD(arg2, s16 *, 0xFA) = var_r30_3;
                        temp_r6_2 = var_r30_3 + 1;
                        temp_r0_4 = temp_r6_2 * 8;
                        temp_r4_4 = arg2 + (var_r30_3 * 8);
                        temp_r5_2 = arg2 + temp_r0_4;
loop_57:
                        temp_r9_2 = FIELD(arg2, s16 *, 0xF8);
                        if (temp_r6_2 <= temp_r9_2) {
                            temp_r8_2 = FIELD(temp_r4_4, s32 *, 0x100);
                            if ((temp_r8_2 - FIELD(temp_r4_4, s32 *, 0x104)) >= 0) {
                                temp_r11 = FIELD(temp_r4_4, s32 *, 0x108);
                                if ((temp_r8_2 - temp_r11) >= 0) {
                                    if ((temp_r6_2 >= 0) && (temp_r9_2 >= 0) && (temp_r6_2 <= temp_r9_2)) {
                                        var_r12 = arg2 + temp_r0_4;
                                        var_r11 = temp_r6_2;
                                        FIELD(arg2, s32 *, 0xF4) = (s32) (FIELD(arg2, s32 *, 0xF4) - (FIELD(temp_r5_2, s32 *, 0x100) - FIELD(temp_r5_2, s32 *, 0xFC)));
                                        var_r9 = var_r12;
loop_48:
                                        temp_r7_2 = FIELD(arg2, s16 *, 0xF8);
                                        if (var_r11 < temp_r7_2) {
                                            temp_r8_3 = FIELD(var_r12, s32 *, 0x104);
                                            var_r11 += 1;
                                            temp_r7_3 = FIELD(var_r12, s32 *, 0x108);
                                            var_r12 += 8;
                                            FIELD(var_r9, s32 *, 0xFC) = temp_r8_3;
                                            FIELD(var_r9, s32 *, 0x100) = temp_r7_3;
                                            var_r9 += 8;
                                            goto loop_48;
                                        }
                                        FIELD(arg2, s16 *, 0xF8) = (s16) (temp_r7_2 - 1);
                                    }
                                } else {
                                    FIELD(arg2, s32 *, 0xF4) = (s32) (FIELD(arg2, s32 *, 0xF4) + (temp_r11 - temp_r8_2));
                                    FIELD(temp_r4_4, s32 *, 0x100) = (s32) FIELD(temp_r4_4, s32 *, 0x108);
                                    if (temp_r6_2 >= 0) {
                                        temp_r8_4 = FIELD(arg2, s16 *, 0xF8);
                                        if ((temp_r8_4 >= 0) && (temp_r6_2 <= temp_r8_4)) {
                                            var_r12_2 = arg2 + temp_r0_4;
                                            var_r11_2 = temp_r6_2;
                                            FIELD(arg2, s32 *, 0xF4) = (s32) (FIELD(arg2, s32 *, 0xF4) - (FIELD(temp_r5_2, s32 *, 0x100) - FIELD(temp_r5_2, s32 *, 0xFC)));
                                            var_r9_2 = var_r12_2;
loop_55:
                                            temp_r7_4 = FIELD(arg2, s16 *, 0xF8);
                                            if (var_r11_2 < temp_r7_4) {
                                                temp_r8_5 = FIELD(var_r12_2, s32 *, 0x104);
                                                var_r11_2 += 1;
                                                temp_r7_5 = FIELD(var_r12_2, s32 *, 0x108);
                                                var_r12_2 += 8;
                                                FIELD(var_r9_2, s32 *, 0xFC) = temp_r8_5;
                                                FIELD(var_r9_2, s32 *, 0x100) = temp_r7_5;
                                                var_r9_2 += 8;
                                                goto loop_55;
                                            }
                                            FIELD(arg2, s16 *, 0xF8) = (s16) (temp_r7_4 - 1);
                                        }
                                    }
                                }
                                goto loop_57;
                            }
                        }
                    }
                }
            } else {
                var_r3 += 8;
                var_r30_3 += 1;
                goto loop_35;
            }
        }
        fn_8009B618(arg2);
        return 0;
    }
    return -1;
}

void fn_8009B4E4(u8 *arg0, s16 arg1, s32 arg2, s32 arg3) {
    s16 temp_r8;
    s16 var_r10;
    s32 temp_r4;
    s32 temp_r7;
    u8 *temp_r4_2;
    u8 *var_r8;
    u8 *var_r9;

    if (arg1 >= 0) {
        temp_r8 = FIELD(arg0, s16 *, 0xF8);
        if ((arg1 <= (s32) (temp_r8 + 1)) && (arg1 <= 0x1F)) {
            if (temp_r8 >= 0x1F) {
                FIELD(arg0, s16 *, 0xF8) = 0x1E;
            }
            var_r10 = FIELD(arg0, s16 *, 0xF8);
            var_r8 = arg0 + (var_r10 * 8);
            var_r9 = var_r8;
loop_7:
            if (var_r10 >= arg1) {
                temp_r7 = FIELD(var_r8, s32 *, 0xFC);
                var_r10 -= 1;
                temp_r4 = FIELD(var_r8, s32 *, 0x100);
                var_r8 -= 8;
                FIELD(var_r9, s32 *, 0x104) = temp_r7;
                FIELD(var_r9, s32 *, 0x108) = temp_r4;
                var_r9 -= 8;
                goto loop_7;
            }
            temp_r4_2 = arg0 + (arg1 * 8);
            FIELD(temp_r4_2, s32 *, 0xFC) = arg2;
            FIELD(temp_r4_2, s32 *, 0x100) = arg3;
            FIELD(arg0, s16 *, 0xF8) = (s16) (FIELD(arg0, s16 *, 0xF8) + 1);
            FIELD(arg0, s32 *, 0xF4) = (s32) (FIELD(arg0, s32 *, 0xF4) + (arg3 - arg2));
        }
    }
}

void fn_8009B588(u8 *arg0) {
    s16 var_r8;
    s16 var_r9;
    s32 temp_r0;
    s32 temp_r4_2;
    u32 temp_r4;
    u8 *var_r5;
    u8 *var_r6;
    u8 *var_r7;

    var_r7 = arg0;
    var_r8 = 0;
loop_8:
    if (var_r8 >= 5) {
        return;
    }
    temp_r4 = FIELD(var_r7, u32 *, 0x2FC);
    if ((u32) FIELD(var_r7, u32 *, 0x2F8) != temp_r4) {
        if ((temp_r4 - FIELD(arg0, s32 *, 0x228)) <= 0) {
            var_r5 = arg0 + (var_r8 * 8);
            var_r9 = var_r8;
            var_r6 = var_r5;
loop_5:
            if (var_r9 < 4) {
                temp_r4_2 = FIELD(var_r5, s32 *, 0x300);
                var_r9 += 1;
                temp_r0 = FIELD(var_r5, s32 *, 0x304);
                var_r5 += 8;
                FIELD(var_r6, s32 *, 0x2F8) = temp_r4_2;
                FIELD(var_r6, s32 *, 0x2FC) = temp_r0;
                var_r6 += 8;
                goto loop_5;
            }
            FIELD(arg0, s32 *, 0x318) = 0;
            FIELD(arg0, s32 *, 0x31C) = 0;
        } else {
            var_r7 += 8;
            var_r8 += 1;
        }
        goto loop_8;
    }
}

void fn_8009B618(u8 *arg0) {
    s16 temp_r0;
    s16 var_r8;
    s16 var_r8_2;
    s16 var_r9;
    s16 var_r9_2;
    s32 temp_r0_2;
    s32 temp_r0_3;
    s32 temp_r4_2;
    s32 temp_r4_3;
    u8 *temp_r4;
    u8 *var_r5;
    u8 *var_r5_2;
    u8 *var_r5_3;
    u8 *var_r6;
    u8 *var_r6_2;
    u8 *var_r7;

    temp_r0 = FIELD(arg0, s16 *, 0xFA);
    if (temp_r0 != -1) {
        temp_r4 = arg0 + (temp_r0 * 8);
        var_r5 = arg0 + 0x20;
        var_r6 = var_r5;
        var_r8 = 4;
loop_3:
        if (var_r8 > 0) {
            temp_r4_2 = FIELD(var_r5, s32 *, 0x2F0);
            var_r8 -= 1;
            temp_r0_2 = FIELD(var_r5, s32 *, 0x2F4);
            var_r5 -= 8;
            FIELD(var_r6, s32 *, 0x2F8) = temp_r4_2;
            FIELD(var_r6, s32 *, 0x2FC) = temp_r0_2;
            var_r6 -= 8;
            goto loop_3;
        }
        FIELD(arg0, s32 *, 0x2F8) = (s32) FIELD(temp_r4, s32 *, 0xFC);
        var_r7 = arg0 + 0x20;
        var_r8_2 = 4;
        FIELD(arg0, s32 *, 0x2FC) = (s32) FIELD(temp_r4, s32 *, 0x100);
loop_16:
        if (var_r8_2 > 0) {
            if ((u32) FIELD(var_r7, u32 *, 0x2F8) != (u32) FIELD(var_r7, u32 *, 0x2FC)) {
                var_r9 = var_r8_2 - 1;
                var_r5_2 = arg0 + (var_r9 * 8);
loop_14:
                if (var_r9 >= 0) {
                    if (((FIELD(var_r7, u32 *, 0x2F8) - FIELD(var_r5_2, s32 *, 0x2F8)) >= 0) && ((FIELD(var_r7, u32 *, 0x2FC) - FIELD(var_r5_2, s32 *, 0x2FC)) <= 0)) {
                        var_r9_2 = var_r8_2;
                        var_r5_3 = arg0 + (var_r8_2 * 8);
                        var_r6_2 = arg0 + (var_r8_2 * 8);
loop_11:
                        if (var_r9_2 < 5) {
                            temp_r4_3 = FIELD(var_r5_3, s32 *, 0x300);
                            var_r9_2 += 1;
                            temp_r0_3 = FIELD(var_r5_3, s32 *, 0x304);
                            var_r5_3 += 8;
                            FIELD(var_r6_2, s32 *, 0x2F8) = temp_r4_3;
                            FIELD(var_r6_2, s32 *, 0x2FC) = temp_r0_3;
                            var_r6_2 += 8;
                            goto loop_11;
                        }
                        FIELD(arg0, s32 *, 0x318) = 0;
                        FIELD(arg0, s32 *, 0x31C) = 0;
                    } else {
                        var_r5_2 -= 8;
                        var_r9 -= 1;
                        goto loop_14;
                    }
                }
            }
            var_r7 -= 8;
            var_r8_2 -= 1;
            goto loop_16;
        }
    }
}

s32 fn_8009B73C(u32 arg0, u8 *arg1) {
    u8 sp3E[0x4];
    s16 sp3C;
    s32 sp34;
    s8 sp30;
    s32 sp2C;
    s8 sp20;
    s32 sp1C;
    s32 sp14;
    u8 * var_r27;
    u8 * var_r29;
    s16 temp_r0_4;
    s16 temp_r27_2;
    u32 temp_r31;
    s16 temp_r3_3;
    s16 var_r30_2;
    s16 var_r30_3;
    s32 temp_r0;
    s32 temp_r0_3;
    s32 temp_r29;
    s32 temp_r3;
    u32 temp_r0_2;
    u32 temp_r27;
    u32 temp_r3_2;
    u32 temp_r4;
    u32 temp_r6;
    u32 var_r30;
    u32 var_r3;

    temp_r31 = TCB_INDEX((Tcb *) arg1);
    if ((u32) (((u8) FIELD(arg1, u8 *, 0x204) >> 7U) & 1) == 1) {
        sp30 = 1;
        var_r30 = arg0;
        sp20 = 1;
        if ((arg0 != 0U) && ((u32) FIELD(arg1, u32 *, 0x20) != 0U)) {
            fn_800818FC(&sp1C, &sp34);
            fn_80074960(&sp2C, arg1 + 0x10, 8);
            temp_r0 = FIELD(arg1, s32 *, 0x24);
            if (temp_r0 != 0) {
                fn_800817EC((BufCursor*)((u8*)&sp2C), (u32)(temp_r0 * 0x10));
            }
            fn_8008190C((BufCursor*)((u8*)&sp1C), (BufCursor*)((u8*)&sp2C), (u32)(0x10U));
loop_14:
            if (((u32) sp3C <= var_r30) && ((u32) FIELD(arg1, u32 *, 0x20) != 0U)) {
                FIELD(arg1, u32 *, 0x20) = (u32) (FIELD(arg1, u32 *, 0x20) - 1);
                var_r30 -= sp3C;
                FIELD(arg1, u32 *, 0x34) = (u32) (FIELD(arg1, u32 *, 0x34) - sp3C);
                temp_r3 = FIELD(arg1, s32 *, 0x24);
                if ((u32) temp_r3 < 0x40U) {
                    FIELD(arg1, s32 *, 0x24) = (s32) (temp_r3 + 1);
                } else {
                    FIELD(arg1, s32 *, 0x24) = 0;
                }
                if ((u32) FIELD(arg1, u32 *, 0x20) == 0U) {
                    FIELD(arg1, s32 *, 0x28) = 0;
                    FIELD(arg1, s32 *, 0x24) = 0;
                    FIELD(arg1, u8 *, 0x204) = (u8) (FIELD(arg1, u8 *, 0x204) & ~0x80);
                }
                fn_8009DCDC(temp_r31, (*(u16 *)(sp3E + 0x2)), 0, &sp34);
                temp_r29 = FIELD(arg1, s32 *, 0x24);
                fn_80074960(&sp2C, arg1 + 0x10, 8);
                if (temp_r29 != 0) {
                    fn_800817EC((BufCursor*)((u8*)&sp2C), (u32)(temp_r29 * 0x10));
                }
                fn_8008190C((BufCursor*)((u8*)&sp1C), (BufCursor*)((u8*)&sp2C), (u32)(0x10U));
                goto loop_14;
            }
            if ((var_r30 != 0U) && ((u32) FIELD(arg1, u32 *, 0x20) != 0U)) {
                FIELD(arg1, u32 *, 0x34) = (u32) (FIELD(arg1, u32 *, 0x34) - var_r30);
                sp3C -= (s16) var_r30;
                (*(s16 *)sp3E) += (s16) var_r30;
                fn_8008190C((BufCursor*)&sp2C, (BufCursor*)&sp1C, 0x10U);
            }
        }
        return 0;
    }
    if (arg0 != 0U) {
        temp_r0_2 = FIELD(arg1, u32 *, 0x20);
        if (arg0 <= temp_r0_2) {
            FIELD(arg1, u32 *, 0x20) = (u32) (temp_r0_2 - arg0);
            FIELD(arg1, s32 *, 0x24) = (s32) (FIELD(arg1, s32 *, 0x24) + arg0);
            temp_r0_3 = FIELD(arg1, s32 *, 0x24);
            temp_r3_2 = FIELD(arg1, u32 *, 0x530);
            if ((u32) temp_r0_3 >= temp_r3_2) {
                FIELD(arg1, s32 *, 0x24) = (s32) (temp_r0_3 - temp_r3_2);
            }
        } else {
            FIELD(arg1, u32 *, 0x20) = 0U;
            var_r3 = arg0 - temp_r0_2;
            var_r27 = arg1 + 0x38;
            var_r30_2 = 0;
            FIELD(arg1, s32 *, 0x24) = (s32) FIELD(arg1, s32 *, 0x28);
            FIELD(arg1, u32 *, 0x34) = (u32) (FIELD(arg1, u32 *, 0x34) - var_r3);
loop_29:
            if (((u32) var_r30_2 < (u32) FIELD(arg1, u32 *, 0x30)) && (var_r3 != 0)) {
                temp_r0_4 = *var_r27;
                if (var_r3 >= (u32) temp_r0_4) {
                    *var_r27 = 0;
                    var_r3 -= temp_r0_4;
                } else {
                    *var_r27 = temp_r0_4 - var_r3;
                    fn_800817EC((BufCursor*)(var_r27 + 4), (u32)(var_r3));
                    var_r3 = 0;
                }
                var_r27 += 0xC;
                var_r30_2 += 1;
                goto loop_29;
            }
        }
    }
    temp_r4 = FIELD(arg1, u32 *, 0x34);
    if ((temp_r4 != 0U) && (temp_r4 <= (u32) (FIELD(arg1, u32 *, 0x530) - FIELD(arg1, u32 *, 0x20)))) {
        fn_80074960(&sp14, arg1 + 0x10, 8);
        fn_800817EC((BufCursor*)((u8*)&sp14), (u32) FIELD(arg1, s32 *, 0x28));
        var_r29 = arg1 + 0x38;
        var_r30_3 = 0;
loop_39:
        if ((u32) var_r30_3 < (u32) FIELD(arg1, u32 *, 0x30)) {
            temp_r3_3 = *var_r29;
            if (temp_r3_3 > 0) {
                FIELD(arg1, u32 *, 0x20) = (u32) (FIELD(arg1, u32 *, 0x20) + temp_r3_3);
                temp_r27 = FIELD(arg1, u32 *, 0x530) - FIELD(arg1, s32 *, 0x28);
                if ((u32) *var_r29 > temp_r27) {
                    fn_8008190C((BufCursor*)((u8*)&sp14), (BufCursor*)(var_r29 + 4), (u32)(temp_r27));
                    fn_800817EC((BufCursor*)(var_r29 + 4), (u32)(temp_r27));
                    *var_r29 -= temp_r27;
                    temp_r6 = FIELD(arg1, u32 *, 0x34) - temp_r27;
                    FIELD(arg1, u32 *, 0x34) = temp_r6;
                    FIELD(arg1, s32 *, 0x28) = 0;
                    fn_80074960(&sp14, arg1 + 0x10, 8);
                }
                temp_r27_2 = *var_r29;
                fn_8008190C((BufCursor*)((u8*)&sp14), (BufCursor*)(var_r29 + 4), (u32) temp_r27_2);
                FIELD(arg1, s32 *, 0x28) = (s32) (FIELD(arg1, s32 *, 0x28) + temp_r27_2);
                fn_800817EC((BufCursor*)((u8*)&sp14), (u32) temp_r27_2);
                FIELD(arg1, u32 *, 0x34) = (u32) (FIELD(arg1, u32 *, 0x34) - temp_r27_2);
                *var_r29 = 0;
            }
            var_r29 += 0xC;
            var_r30_3 += 1;
            goto loop_39;
        }
        if ((u32) FIELD(arg1, u32 *, 0x34) != 0U) {
            return 0;
        }
        FIELD(arg1, u32 *, 0x34) = 0U;
        FIELD(arg1, u32 *, 0x30) = 0U;
        fn_8009E410(temp_r31, FIELD(arg1, s32 *, 0x1FC), 0);
        goto block_45;
    }
    if (temp_r4 == 0U) {
        fn_8009E410(temp_r31, FIELD(arg1, s32 *, 0x1FC), 0);
    }
block_45:
    return 0;
}

s32 fn_8009BB54(u16 arg0, u32 arg1, u8 *arg2, u8 *arg3) {
    u8 sp40[0x4];
    s32 sp38;
    s8 sp34;
    s32 sp30;
    s8 sp2C;
    s32 sp28;
    s8 sp24;
    s32 sp20;
    s32 sp18;
    u8 * temp_r4_3;
    u8 * temp_r3;
    u8 * var_r27_3;
    u8 * var_r27_4;
    u8 * var_r29;
    s16 temp_r0_10;
    s16 temp_r0_2;
    s16 temp_r0_4;
    s16 temp_r0_5;
    s16 temp_r0_6;
    s16 temp_r0_8;
    s16 temp_r0_9;
    s16 temp_r31;
    s16 temp_r3_2;
    s16 temp_r3_6;
    s16 temp_r3_7;
    s32 temp_r24;
    s32 temp_r26;
    s32 temp_r3_5;
    s32 temp_r3_8;
    s32 temp_r4;
    s32 var_r22;
    s32 var_r27_2;
    s32 var_r28;
    s32 var_r28_2;
    s32 var_r28_3;
    s32 var_r31;
    s32 var_r31_2;
    s32 var_r31_3;
    u16 var_r27;
    u16 var_r27_5;
    u32 temp_r0;
    u32 temp_r0_3;
    u32 temp_r0_7;
    u32 temp_r24_2;
    u32 temp_r3_3;
    u32 temp_r3_4;
    u32 temp_r4_2;
    u32 var_ctr;
    u32 var_ctr_2;
    u32 var_r23;
    u32 var_r24;
    u32 var_r24_3;
    u32 var_r28_4;
    u32 var_r30;
    u8 *temp_r27;
    u8 *var_r24_2;
    u8 *var_r24_4;
    u8 *var_r25;
    u8 *var_r27_6;
    u8 *var_r30_2;

    var_r27 = arg0;
    var_r24 = arg1;
    if ((u32) (((u8) FIELD(arg3, u8 *, 0x204) >> 7U) & 1) == 1) {
        sp34 = 1;
        var_r30 = var_r24;
        sp2C = 1;
        sp24 = 1;
        if ((var_r24 != 0U) && ((u32) FIELD(arg3, u32 *, 0x20) != 0U)) {
            fn_800818FC(&sp20, &sp38);
            var_r31 = FIELD(arg3, s32 *, 0x24);
            fn_80074960(&sp30, arg3 + 0x10, 8);
            if (var_r31 != 0) {
                fn_800817EC((BufCursor*)((u8*)&sp30), (u32)(var_r31 * 0x10));
            }
            fn_8008190C((BufCursor*)((u8*)&sp20), (BufCursor*)((u8*)&sp30), (u32)(0x10));
            if (var_r27 != 0) {
loop_13:
                if ((u32) (*(s16 *)sp40) <= var_r27) {
                    var_r27 -= (*(s16 *)sp40);
                    if (var_r31 < 0x40) {
                        var_r31 += 1;
                    } else {
                        var_r31 = 0;
                    }
                    fn_80074960(&sp30, arg3 + 0x10, 8);
                    if (var_r31 != 0) {
                        fn_800817EC((BufCursor*)((u8*)&sp30), (u32)(var_r31 * 0x10));
                    }
                    fn_8008190C((BufCursor*)((u8*)&sp20), (BufCursor*)((u8*)&sp30), (u32)(0x10));
                    goto loop_13;
                }
                fn_80074960(&sp28, &sp38, 8);
                (*(s16 *)sp40) -= (s16) var_r27;
                fn_800817EC((BufCursor*)&sp28, (*(u16 *)(sp40 + 0x2)));
                fn_800817EC((BufCursor*)((u8*)&sp28), (u32)((s16) var_r27));
            } else {
                fn_80074960(&sp28, &sp38, 8);
                fn_800817EC((BufCursor*)&sp28, (*(u16 *)(sp40 + 0x2)));
            }
            temp_r24 = FIELD(arg2, s32 *, 4);
loop_27:
            if (var_r30 != 0U) {
                temp_r3 = arg2 + ((FIELD(arg2, s32 *, 4) * 0xC) + 0xC);
                if (var_r30 >= (u32) (*(s16 *)sp40)) {
                    *temp_r3 = (*(s16 *)sp40);
                    FIELD(arg2, u32 *, 8) = (u32) (FIELD(arg2, u32 *, 8) + (*(s16 *)sp40));
                    var_r30 -= (*(s16 *)sp40);
                } else {
                    *temp_r3 = (s16) var_r30;
                    FIELD(arg2, u32 *, 8) = (u32) (FIELD(arg2, u32 *, 8) + var_r30);
                    var_r30 = 0U;
                }
                fn_80074960(temp_r3 + 4, &sp28, 8);
                FIELD(arg2, s32 *, 4) = (s32) (FIELD(arg2, s32 *, 4) + 1);
                if (var_r30 != 0U) {
                    if (var_r31 < 0x40) {
                        var_r31 += 1;
                    } else {
                        var_r31 = 0;
                    }
                    fn_80074960(&sp30, arg3 + 0x10, 8);
                    if (var_r31 != 0) {
                        fn_800817EC((BufCursor*)((u8*)&sp30), (u32)(var_r31 * 0x10));
                    }
                    fn_8008190C((BufCursor*)((u8*)&sp20), (BufCursor*)((u8*)&sp30), (u32)(0x10));
                    fn_80074960(&sp28, &sp38, 8);
                }
                goto loop_27;
            }
            temp_r26 = FIELD(arg2, s32 *, 4) - temp_r24;
            var_r27_2 = (s32) (temp_r26 - 2) / 2;
            var_r28 = (s32) (temp_r26 + 1) / 2;
            var_r24_2 = arg2 + (var_r28 * 0xC);
            var_r25 = arg2 + (var_r27_2 * 0xC);
loop_30:
            if ((var_r27_2 >= 0) && (var_r28 < temp_r26)) {
                fn_80074960(&sp18, var_r24_2 + 0x10, 8);
                fn_80074960(var_r24_2 + 0x10, var_r25 + 0x10, 8);
                fn_80074960(var_r25 + 0x10, &sp18, 4);
                temp_r3_2 = FIELD(var_r24_2, s16 *, 0xC);
                var_r27_2 -= 1;
                var_r28 += 1;
                var_r24_2 += 0xC;
                FIELD(var_r24_2, s16 *, 0xC) = (s16) FIELD(var_r25, s16 *, 0xC);
                FIELD(var_r25, s16 *, 0xC) = temp_r3_2;
                var_r25 -= 0xC;
                goto loop_30;
            }
            return 0;
        }
        return -1;
    }
    temp_r3_3 = FIELD(arg3, u32 *, 0x20);
    temp_r4 = FIELD(arg3, s32 *, 0x24);
    temp_r31 = var_r27 + temp_r4;
    var_r28_2 = 0;
    if (var_r27 >= (u32) (temp_r3_3 + FIELD(arg3, s32 *, 0x34))) {
        return -1;
    }
    if (var_r27 < temp_r3_3) {
        if ((u32) (var_r24 + var_r27) <= temp_r3_3) {
            temp_r3_4 = FIELD(arg3, u32 *, 0x530);
            temp_r0 = temp_r4 + var_r27;
            if (temp_r0 < temp_r3_4) {
                if ((u32) (var_r24 + temp_r0) <= temp_r3_4) {
                    FIELD(arg2, s32 *, 4) = 1;
                    fn_80074960(arg2 + 0x10, arg3 + 0x10, 8);
                    fn_800817EC((BufCursor*)(arg2 + 0x10), (u32)(temp_r31));
                    FIELD(arg2, s16 *, 0xC) = (s16) var_r24;
                } else {
                    FIELD(arg2, s32 *, 4) = 2;
                    fn_80074960(arg2 + 0x10, arg3 + 0x10, 8);
                    fn_80074960(arg2 + 0x1C, arg3 + 0x10, 8);
                    fn_800817EC((BufCursor*)(arg2 + 0x1C), (u32)(temp_r31));
                    temp_r0_2 = FIELD(arg3, u32 *, 0x530) - temp_r31;
                    FIELD(arg2, s16 *, 0x18) = temp_r0_2;
                    FIELD(arg2, s16 *, 0xC) = (s16) (var_r24 - temp_r0_2);
                }
            } else {
                FIELD(arg2, s32 *, 4) = 1;
                fn_80074960(arg2 + 0x10, arg3 + 0x10, 8);
                fn_800817EC((BufCursor*)(arg2 + 0x10), (u32)(temp_r31 - FIELD(arg3, u32 *, 0x530)));
                FIELD(arg2, s16 *, 0xC) = (s16) var_r24;
            }
            FIELD(arg2, u32 *, 8) = var_r24;
            return 0;
        }
        var_r24_3 = var_r24 - (temp_r3_3 - var_r27);
        var_r31_2 = 0;
        temp_r0_3 = FIELD(arg3, u32 *, 0x30);
        var_ctr = temp_r0_3;
        var_r27_3 = arg3 + ((0 * 0xC) + 0x38);
        if (temp_r0_3 > 0U) {
loop_61:
            temp_r0_4 = *var_r27_3;
            if (var_r24_3 <= (u32) temp_r0_4) {
                FIELD(arg2, s32 *, 4) = 1;
                fn_80074960(arg2 + 0x10, var_r27_3 + 4, 8);
                FIELD(arg2, u32 *, 8) = var_r24_3;
                var_r28_2 = 1;
                FIELD(arg2, s16 *, 0xC) = (s16) var_r24_3;
            } else {
                var_r24_3 -= temp_r0_4;
                var_r27_3 += 0xC;
                var_r31_2 += 1;
                var_ctr -= 1;
                if (var_ctr != 0U) {
                    goto loop_61;
                }
            }
        }
        var_r24_4 = arg2 + (var_r28_2 * 0xC);
        var_r27_4 = var_r27_3 - 0xC;
        var_r31_3 = var_r31_2 - 1;
loop_66:
        if (var_r31_3 > -1) {
            FIELD(arg2, s32 *, 4) = (s32) (FIELD(arg2, s32 *, 4) + 1);
            fn_80074960(var_r24_4 + 0x10, var_r27_4 + 4, 8);
            temp_r0_5 = *var_r27_4;
            var_r28_2 += 1;
            var_r27_4 -= 0xC;
            var_r31_3 -= 1;
            FIELD(var_r24_4, s16 *, 0xC) = temp_r0_5;
            var_r24_4 += 0xC;
            FIELD(arg2, u32 *, 8) = (u32) (FIELD(arg2, u32 *, 8) + temp_r0_5);
            goto loop_66;
        }
        temp_r27 = arg2 + ((var_r28_2 * 0xC) + 0xC);
        if (-1 < 0) {
            temp_r3_5 = FIELD(arg3, s32 *, 0x24);
            temp_r4_2 = FIELD(arg3, u32 *, 0x530);
            temp_r24_2 = var_r27 + temp_r3_5;
            if (temp_r24_2 < temp_r4_2) {
                if ((u32) (temp_r3_5 + FIELD(arg3, u32 *, 0x20)) <= temp_r4_2) {
                    FIELD(arg2, s32 *, 4) = (s32) (FIELD(arg2, s32 *, 4) + 1);
                    fn_80074960(temp_r27 + 4, arg3 + 0x10, 8);
                    fn_800817EC((BufCursor*)(temp_r27 + 4), (u32)((s16) temp_r24_2));
                    FIELD(temp_r27, s16 *, 0) = (s16) (FIELD(arg3, u32 *, 0x20) - var_r27);
                } else {
                    FIELD(arg2, s32 *, 4) = (s32) (FIELD(arg2, s32 *, 4) + 2);
                    fn_80074960(temp_r27 + 4, arg3 + 0x10, 8);
                    fn_80074960(temp_r27 + 0x10, arg3 + 0x10, 8);
                    fn_800817EC((BufCursor*)(temp_r27 + 0x10), (u32)((s16) temp_r24_2));
                    temp_r0_6 = FIELD(arg3, u32 *, 0x530) - temp_r24_2;
                    FIELD(temp_r27, s16 *, 0xC) = temp_r0_6;
                    FIELD(temp_r27, s16 *, 0) = (s16) ((FIELD(arg3, u32 *, 0x20) - var_r27) - temp_r0_6);
                }
            } else {
                FIELD(arg2, s32 *, 4) = (s32) (FIELD(arg2, s32 *, 4) + 1);
                fn_80074960(temp_r27 + 4, arg3 + 0x10, 8);
                fn_800817EC((BufCursor*)(temp_r27 + 4), (u32)(temp_r24_2 - FIELD(arg3, u32 *, 0x530)));
                FIELD(temp_r27, s16 *, 0) = (s16) (FIELD(arg3, u32 *, 0x20) - var_r27);
            }
            FIELD(arg2, u32 *, 8) = (u32) (FIELD(arg2, u32 *, 8) + (FIELD(arg3, u32 *, 0x20) - var_r27));
        } else {
            FIELD(arg2, s32 *, 4) = (s32) (FIELD(arg2, s32 *, 4) + 1);
            fn_80074960(temp_r27 + 4, arg3 + ((-1 * 0xC) + 0x3C), 4);
            fn_800817EC((BufCursor*)(temp_r27 + 4), (u32)((s16) var_r27));
            temp_r3_6 = FIELD(arg3, s16 *, 0x2C) - var_r27;
            FIELD(temp_r27, s16 *, 0) = temp_r3_6;
            FIELD(arg2, u32 *, 8) = (u32) (FIELD(arg2, u32 *, 8) + temp_r3_6);
        }
        return 0;
    }
    temp_r0_7 = FIELD(arg3, u32 *, 0x30);
    var_r27_5 = var_r27 - temp_r3_3;
    var_r29 = arg3 + 0x38;
    var_ctr_2 = temp_r0_7;
    var_r28_3 = 0;
    if (temp_r0_7 > 0U) {
loop_46:
        temp_r0_8 = *var_r29;
        if (var_r27_5 < (u32) temp_r0_8) {
            FIELD(arg2, s32 *, 4) = 1;
            fn_80074960(arg2 + 0x10, var_r29 + 4, 8);
            fn_800817EC((BufCursor*)(arg2 + 0x10), (u32)((s16) var_r27_5));
            FIELD(arg2, u32 *, 8) = var_r24;
            FIELD(arg2, s16 *, 0xC) = (s16) var_r24;
            temp_r3_7 = *var_r29;
            if ((u32) (var_r24 + var_r27_5) <= (u32) temp_r3_7) {
                FIELD(arg2, u32 *, 8) = var_r24;
                FIELD(arg2, s16 *, 0xC) = (s16) var_r24;
                return 0;
            }
            var_r23 = temp_r3_7 - var_r27_5;
            FIELD(arg2, u32 *, 8) = var_r23;
            var_r28_4 = var_r28_3 + 1;
            FIELD(arg2, s16 *, 0xC) = (s16) var_r23;
loop_56:
            if (var_r28_4 >= (u32) FIELD(arg3, u32 *, 0x30)) {
                FIELD(arg2, u32 *, 8) = 0U;
                FIELD(arg2, s16 *, 0xC) = 0;
                FIELD(arg2, s16 *, 0x18) = 0;
                goto block_59;
            }
            temp_r3_8 = var_r28_4 - var_r28_3;
            var_r22 = temp_r3_8;
            var_r27_6 = arg2 + ((temp_r3_8 - 1) * 0xC);
            var_r30_2 = arg2 + (var_r22 * 0xC);
loop_52:
            if (var_r22 > 0) {
                fn_80074960(var_r30_2 + 0x10, var_r27_6 + 0x10, 8);
                temp_r0_9 = FIELD(var_r27_6, s16 *, 0xC);
                var_r22 -= 1;
                var_r27_6 -= 0xC;
                FIELD(var_r30_2, s16 *, 0xC) = temp_r0_9;
                var_r30_2 -= 0xC;
                goto loop_52;
            }
            temp_r4_3 = var_r29 + 0x10;
            var_r24 -= var_r23;
            FIELD(arg2, s32 *, 4) = (s32) (FIELD(arg2, s32 *, 4) + 1);
            var_r29 += 0xC;
            fn_80074960(arg2 + 0x10, temp_r4_3, 8);
            temp_r0_10 = *var_r29;
            if ((s32) var_r24 <= temp_r0_10) {
                FIELD(arg2, s16 *, 0xC) = (s16) var_r24;
                FIELD(arg2, u32 *, 8) = (u32) (FIELD(arg2, u32 *, 8) + var_r24);
                return 0;
            }
            FIELD(arg2, s16 *, 0xC) = temp_r0_10;
            var_r28_4 += 1;
            FIELD(arg2, u32 *, 8) = (u32) (FIELD(arg2, u32 *, 8) + *var_r29);
            var_r23 = (u32) *var_r29;
            goto loop_56;
        }
        var_r27_5 -= temp_r0_8;
        var_r29 += 0xC;
        var_r28_3 += 1;
        var_ctr_2 -= 1;
        if (var_ctr_2 == 0U) {
            goto block_59;
        }
        goto loop_46;
    }
block_59:
    return 0;
}

s32 fn_8009C314(s32 arg0, u8 *arg1, s32 arg2) {
    u32 temp_r0;
    u32 var_r0;

    temp_r0 = ((u8) FIELD(arg1, u8 *, 0x204) >> 7U) & 1;
    if (temp_r0 == 1) {
        if (temp_r0 != 0) {
            var_r0 = FIELD(arg1, u32 *, 0x34);
        } else {
            var_r0 = FIELD(arg1, s32 *, 0x20) + FIELD(arg1, u32 *, 0x34);
        }
        if (var_r0 != 0U) {
            return -1;
        }
        goto block_6;
    }
block_6:
    FIELD(arg1, s32 *, 0x1FC) = arg2;
    fn_80074960((void*)(arg1 + 0x2C), (const void*)(arg0), (u32)(0x9C));
    FIELD(arg1, u8 *, 0x204) = (u8) (FIELD(arg1, u8 *, 0x204) & ~0x80);
    return 0;
}
