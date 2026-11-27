/* AVE-TCP: unk_8009A948 (m2c draft; see docs/avetcp.md). Names are placeholders.
 * NONMATCHING: m2c draft. */
#include "avetcp/avetcp.h"

/* still largely m2c output: fields are reached by offset */
#define FIELD(expr, type_ptr, offset) (((type_ptr)(expr))[(offset) / sizeof(*(type_ptr)0)])
#define FIELD_B(expr, type_ptr, offset) (*(type_ptr)((s8*)(expr) + (offset)))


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
s32 fn_8009BB54(u32 off, u32 len, IoList* out, Tcb* t);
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
    if (!(((u8) FIELD_B(arg2, u8 *, 0x204) >> 6U) & 1)) {
        temp_r7 = FIELD_B(arg0, u32 *, 4);
        var_r5 = arg0 + 0xC;
        var_r27 = 0;
        var_r28 = 1;
loop_5:
        if ((u32) var_r28 < temp_r7) {
            temp_r6 = FIELD_B(var_r5, s16 *, 0xC);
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
        if ((u8) FIELD_B(arg2, u8 *, 0xE8) != 0) {
            fn_80074960(&sp1C, arg2 + 0xE4, 8);
            var_r31 = arg0 + (var_r28 * 0xC);
loop_29:
            if ((u32) var_r28 >= (u32) FIELD_B(arg0, u32 *, 4)) {
                FIELD_B(arg2, u8 *, 0xE8) = 0U;
                fn_8009DFD8(temp_r29, FIELD_B(arg2, s32 *, 0x200), (s16) FIELD_B(arg2, u32 *, 0xF0));
                if ((u8) FIELD_B(arg2, u8 *, 0xE8) == 0) {

                } else {
                    temp_r0 = FIELD_B(arg2, s16 *, 6);
                    if ((u32) temp_r0 <= 0xAU) {
                        switch (temp_r0) {          /* switch 2 */
                        case 0:                     /* switch 2 */
                        case 5:                     /* switch 2 */
                        case 7:                     /* switch 2 */
                        case 8:                     /* switch 2 */
                        case 10:                    /* switch 2 */
                            FIELD_B(arg2, u8 *, 0xE8) = 0U;
                            fn_8009DFD8(temp_r29, FIELD_B(arg2, s32 *, 0x200), -7);
                            break;
                        }
                    }
                }
            } else {
                fn_80074960(&sp14, var_r31 + 0x10, 8);
                if (var_r27 != 0) {
                    fn_800817EC((BufCursor*)((u8*)&sp14), (u32) var_r27);
                }
                temp_r24 = FIELD_B(var_r31, s16 *, 0xC) - var_r27;
                temp_r30 = FIELD_B(arg2, u32 *, 0xEC) - FIELD_B(arg2, u32 *, 0xF0);
                if (temp_r30 >= temp_r24) {
                    fn_8008190C((BufCursor*)((u8*)&sp1C), (BufCursor*)((u8*)&sp14), (u32)(temp_r24));
                    FIELD_B(arg2, u32 *, 0xF0) = (u32) (FIELD_B(arg2, u32 *, 0xF0) + temp_r24);
                    FIELD_B(arg2, u32 *, 0xDC) = (u32) (FIELD_B(arg2, u32 *, 0xDC) + temp_r24);
                    temp_r0_2 = FIELD_B(arg2, u32 *, 0xDC);
                    temp_r3 = FIELD_B(arg2, u32 *, 0x534);
                    if (temp_r0_2 >= temp_r3) {
                        FIELD_B(arg2, u32 *, 0xDC) = (u32) (temp_r0_2 - temp_r3);
                    }
                    FIELD_B(arg2, u32 *, 0xE0) = (u32) (FIELD_B(arg2, u32 *, 0xE0) + temp_r24);
                    temp_r0_3 = FIELD_B(arg2, u32 *, 0xE0);
                    temp_r3_2 = FIELD_B(arg2, u32 *, 0x534);
                    if (temp_r0_3 >= temp_r3_2) {
                        FIELD_B(arg2, u32 *, 0xE0) = (u32) (temp_r0_3 - temp_r3_2);
                    }
                    fn_800817EC((BufCursor*)((u8*)&sp1C), (u32)(temp_r24));
                    var_r27 = 0;
                    var_r31 += 0xC;
                    var_r28 += 1;
                } else {
                    fn_8008190C((BufCursor*)((u8*)&sp1C), (BufCursor*)((u8*)&sp14), (u32)(temp_r30));
                    FIELD_B(arg2, u32 *, 0xF0) = (u32) (FIELD_B(arg2, u32 *, 0xF0) + temp_r30);
                    FIELD_B(arg2, u32 *, 0xDC) = (u32) (FIELD_B(arg2, u32 *, 0xDC) + temp_r30);
                    temp_r0_4 = FIELD_B(arg2, u32 *, 0xDC);
                    temp_r3_3 = FIELD_B(arg2, u32 *, 0x534);
                    if (temp_r0_4 >= temp_r3_3) {
                        FIELD_B(arg2, u32 *, 0xDC) = (u32) (temp_r0_4 - temp_r3_3);
                    }
                    FIELD_B(arg2, u32 *, 0xE0) = (u32) (FIELD_B(arg2, u32 *, 0xE0) + temp_r30);
                    temp_r0_5 = FIELD_B(arg2, u32 *, 0xE0);
                    temp_r3_4 = FIELD_B(arg2, u32 *, 0x534);
                    if (temp_r0_5 >= temp_r3_4) {
                        FIELD_B(arg2, u32 *, 0xE0) = (u32) (temp_r0_5 - temp_r3_4);
                    }
                    var_r27 += temp_r30;
                }
                if ((u32) FIELD_B(arg2, u32 *, 0xEC) == (u32) FIELD_B(arg2, u32 *, 0xF0)) {
                    FIELD_B(arg2, u8 *, 0xE8) = 0U;
                    fn_8009DFD8(temp_r29, FIELD_B(arg2, s32 *, 0x200), (s16) FIELD_B(arg2, u32 *, 0xF0));
                    if ((u8) FIELD_B(arg2, u8 *, 0xE8) != 0) {
                        fn_80074960(&sp1C, arg2 + 0xE4, 8);
                        if ((u32) var_r28 >= (u32) FIELD_B(arg0, u32 *, 4)) {
                            temp_r0_6 = FIELD_B(arg2, s16 *, 6);
                            if ((u32) temp_r0_6 <= 0xAU) {
                                switch (temp_r0_6) { /* switch 1 */
                                case 0:             /* switch 1 */
                                case 5:             /* switch 1 */
                                case 7:             /* switch 1 */
                                case 8:             /* switch 1 */
                                case 10:            /* switch 1 */
                                    FIELD_B(arg2, u8 *, 0xE8) = 0U;
                                    fn_8009DFD8(temp_r29, FIELD_B(arg2, s32 *, 0x200), -7);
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
            fn_800817EC((BufCursor*)((u8*)&sp1C), (u32)(FIELD_B(arg2, u32 *, 0xE0)));
            var_r31_2 = arg0 + (var_r28 * 0xC);
loop_46:
            if ((u32) var_r28 < (u32) FIELD_B(arg0, u32 *, 4)) {
                fn_80074960(&sp14, var_r31_2 + 0x10, 8);
                if (var_r27 != 0) {
                    fn_800817EC((BufCursor*)((u8*)&sp14), (u32) var_r27);
                }
                var_r30 = FIELD_B(var_r31_2, s16 *, 0xC) - var_r27;
                temp_r0_7 = FIELD_B(arg2, u32 *, 0x534) - FIELD_B(arg2, s32 *, 0xD8);
                if (var_r30 > temp_r0_7) {
                    var_r30 = temp_r0_7;
                }
                FIELD_B(arg2, s32 *, 0xD8) = (s32) (FIELD_B(arg2, s32 *, 0xD8) + var_r30);
                temp_r5 = FIELD_B(arg2, u32 *, 0xE0);
                temp_r6_2 = FIELD_B(arg2, u32 *, 0x534);
                if ((u32) (temp_r5 + var_r30) >= temp_r6_2) {
                    fn_8008190C((BufCursor*)((u8*)&sp1C), (BufCursor*)((u8*)&sp14), (u32)(temp_r6_2 - temp_r5));
                    fn_80074960(&sp1C, arg2 + 0xC8, 8);
                    fn_800817EC((BufCursor*)((u8*)&sp14), (u32)(FIELD_B(arg2, u32 *, 0x534) - FIELD_B(arg2, u32 *, 0xE0)));
                    temp_r3_5 = FIELD_B(arg2, u32 *, 0x534) - FIELD_B(arg2, u32 *, 0xE0);
                    FIELD_B(arg2, u32 *, 0xE0) = 0U;
                    var_r30 -= temp_r3_5;
                }
                if (var_r30 != 0U) {
                    fn_8008190C((BufCursor*)((u8*)&sp1C), (BufCursor*)((u8*)&sp14), (u32)(var_r30));
                    FIELD_B(arg2, u32 *, 0xE0) = (u32) (FIELD_B(arg2, u32 *, 0xE0) + var_r30);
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

    temp_r5 = FIELD_B(arg0, s16 *, 0xF8);
    if (temp_r5 != -1) {
        var_r4 = arg0;
        var_r6 = 0;
loop_4:
        if (var_r6 <= temp_r5) {
            if ((FIELD_B(arg0, s32 *, 0x228) - FIELD_B(var_r4, s32 *, 0x100)) >= 0) {
                var_r4 += 8;
                var_r6 += 1;
                goto loop_4;
            }
        }
        if ((var_r6 <= temp_r5) && (temp_r4 = FIELD_B(arg0, s32 *, 0x228), temp_r3 = arg0 + (var_r6 * 8), (((temp_r4 - FIELD_B(temp_r3, s32 *, 0xFC)) < 0) == 0))) {
            temp_r3_2 = FIELD_B(temp_r3, s32 *, 0x100) - temp_r4;
            FIELD_B(arg0, u32 *, 0xE0) = (u32) (FIELD_B(arg0, u32 *, 0xE0) + temp_r3_2);
            temp_r0 = FIELD_B(arg0, u32 *, 0xE0);
            temp_r4_2 = FIELD_B(arg0, u32 *, 0x534);
            if (temp_r0 >= temp_r4_2) {
                FIELD_B(arg0, u32 *, 0xE0) = (u32) (temp_r0 - temp_r4_2);
            }
            var_r31 = var_r6 + 1;
            FIELD_B(arg0, s32 *, 0xD8) = (s32) (FIELD_B(arg0, s32 *, 0xD8) + temp_r3_2);
            FIELD_B(arg0, s32 *, 0x228) = (s32) FIELD_B(temp_r3, s32 *, 0x100);
        } else {
            var_r31 = var_r6;
        }
        fn_8009B588(arg0);
        if (var_r31 > 0) {
            var_r4_2 = 0;
            FIELD_B(arg0, s16 *, 0xF8) = (s16) (FIELD_B(arg0, s16 *, 0xF8) - var_r31);
            if (var_r31 > 0) {
                if (var_r31 > 8) {
                    var_r3 = arg0;
loop_16:
                    if (var_r4_2 < (s16) (var_r31 - 8)) {
                        var_r4_2 += 8;
                        FIELD_B(arg0, s32 *, 0xF4) = (s32) (FIELD_B(arg0, s32 *, 0xF4) - (FIELD_B(var_r3, s32 *, 0x100) - FIELD_B(var_r3, s32 *, 0xFC)));
                        FIELD_B(arg0, s32 *, 0xF4) = (s32) (FIELD_B(arg0, s32 *, 0xF4) - (FIELD_B(var_r3, s32 *, 0x108) - FIELD_B(var_r3, s32 *, 0x104)));
                        FIELD_B(arg0, s32 *, 0xF4) = (s32) (FIELD_B(arg0, s32 *, 0xF4) - (FIELD_B(var_r3, s32 *, 0x110) - FIELD_B(var_r3, s32 *, 0x10C)));
                        FIELD_B(arg0, s32 *, 0xF4) = (s32) (FIELD_B(arg0, s32 *, 0xF4) - (FIELD_B(var_r3, s32 *, 0x118) - FIELD_B(var_r3, s32 *, 0x114)));
                        FIELD_B(arg0, s32 *, 0xF4) = (s32) (FIELD_B(arg0, s32 *, 0xF4) - (FIELD_B(var_r3, s32 *, 0x120) - FIELD_B(var_r3, s32 *, 0x11C)));
                        FIELD_B(arg0, s32 *, 0xF4) = (s32) (FIELD_B(arg0, s32 *, 0xF4) - (FIELD_B(var_r3, s32 *, 0x128) - FIELD_B(var_r3, s32 *, 0x124)));
                        FIELD_B(arg0, s32 *, 0xF4) = (s32) (FIELD_B(arg0, s32 *, 0xF4) - (FIELD_B(var_r3, s32 *, 0x130) - FIELD_B(var_r3, s32 *, 0x12C)));
                        temp_r7 = FIELD_B(var_r3, s32 *, 0x134);
                        temp_r6 = FIELD_B(var_r3, s32 *, 0x138);
                        var_r3 += 0x40;
                        FIELD_B(arg0, s32 *, 0xF4) = (s32) (FIELD_B(arg0, s32 *, 0xF4) - (temp_r6 - temp_r7));
                        goto loop_16;
                    }
                }
                var_r7 = arg0 + (var_r4_2 * 8);
loop_20:
                if (var_r4_2 < var_r31) {
                    temp_r6_2 = FIELD_B(var_r7, s32 *, 0xFC);
                    var_r4_2 += 1;
                    temp_r5_2 = FIELD_B(var_r7, s32 *, 0x100);
                    var_r7 += 8;
                    FIELD_B(arg0, s32 *, 0xF4) = (s32) (FIELD_B(arg0, s32 *, 0xF4) - (temp_r5_2 - temp_r6_2));
                    goto loop_20;
                }
            }
            var_r6_2 = arg0;
            var_r3_2 = var_r31 * 8;
            var_r7_2 = 0;
loop_23:
            temp_r4_3 = FIELD_B(arg0, s16 *, 0xF8);
            if (var_r7_2 <= temp_r4_3) {
                temp_r5_3 = arg0 + (var_r3_2 + 0xFC);
                temp_r4_4 = FIELD_B(temp_r5_3, s32 *, 0);
                var_r3_2 += 8;
                var_r7_2 += 1;
                FIELD_B(var_r6_2, s32 *, 0xFC) = temp_r4_4;
                FIELD_B(var_r6_2, s32 *, 0x100) = (s32) FIELD_B(temp_r5_3, s32 *, 4);
                var_r6_2 += 8;
                goto loop_23;
            }
            if (temp_r4_3 == -1) {
                FIELD_B(arg0, s16 *, 0xFA) = -1;
                return;
            }
            FIELD_B(arg0, s16 *, 0xFA) = 0;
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
    Tcb *t;
    s16 i;

    t = (Tcb *) arg0;
    if (arg1 < 0) {
        return;
    }
    if (arg1 > t->mOooCount + 1) {
        return;
    }
    if (arg1 > 0x1F) {
        return;
    }
    if (t->mOooCount >= 0x1F) {
        t->mOooCount = 0x1E;
    }
    for (i = t->mOooCount; i >= arg1; i--) {
        t->mOoo[i + 1] = t->mOoo[i];
    }
    t->mOoo[arg1].mStart = arg2;
    t->mOoo[arg1].mEnd = arg3;
    t->mOooCount++;
    t->mOooBytes += arg3 - arg2;
}

void fn_8009B588(u8 *arg0) {
    Tcb *t;
    s16 i;
    s16 j;

    t = (Tcb *) arg0;
    i = 0;
    while (i < 5) {
        if (t->mSack[i].mStart == t->mSack[i].mEnd) {
            return;
        }
        if ((s32) (t->mSack[i].mEnd - t->mRcvNext) <= 0) {
            for (j = i; j < 4; j++) {
                t->mSack[j] = t->mSack[j + 1];
            }
            t->mSack[4].mStart = 0;
            t->mSack[4].mEnd = 0;
        } else {
            i++;
        }
    }
}

void fn_8009B618(u8 *arg0) {
    Tcb *t;
    u32 start;
    u32 end;
    s16 i;
    s16 j;
    s16 k;

    t = (Tcb *) arg0;
    if (t->mOooLast == -1) {
        return;
    }
    start = t->mOoo[t->mOooLast].mStart;
    end = t->mOoo[t->mOooLast].mEnd;
    for (i = 4; i > 0; i--) {
        t->mSack[i] = t->mSack[i - 1];
    }
    t->mSack[0].mStart = start;
    t->mSack[0].mEnd = end;
    for (i = 4; i > 0; i--) {
        if (t->mSack[i].mStart == t->mSack[i].mEnd) {
            continue;
        }
        for (j = i - 1; j >= 0; j--) {
            if ((s32) (t->mSack[i].mStart - t->mSack[j].mStart) >= 0 &&
                (s32) (t->mSack[i].mEnd - t->mSack[j].mEnd) <= 0) {
                for (k = i; k < 5; k++) {
                    t->mSack[k] = t->mSack[k + 1];
                }
                t->mSack[4].mStart = 0;
                t->mSack[4].mEnd = 0;
                break;
            }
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

/* A record of a record-mode send ring (0x10 bytes). */
typedef struct SendRec {
    /* 0x0 */ BufCursor mCur;
    /* 0x8 */ s16 mLen;
    /* 0xA */ s16 mOff;
    /* 0xC */ u8 unkC[4];
} SendRec;

/* Gathers len bytes of t's send data from off on into out's pieces: from
 * the record ring (record mode), or from the byte ring and then the user
 * segments queued after it. */
s32 fn_8009BB54(u32 off, u32 len, IoList* out, Tcb* t) {
    SendRec rec;
    BufCursor c30;
    BufCursor c28;
    BufCursor c20;
    BufCursor c18;
    u32 left;
    s32 idx;
    s32 start;
    s32 n;
    s32 i;
    s32 j;
    s16 tmp;
    IoVec* src;
    IoVec* dst;
    u32 uoff;
    s32 seg;
    s32 k;
    u32 pos;
    u32 cnt;
    IoVec* p;
    IoVec* v;
    s32 first;
    u32 got;
    s16 l;

    if ((u32)((t->mFlags2 >> 7) & 1) == 1) {
        c30.mKind = 1;
        left = len;
        c28.mKind = 1;
        c20.mKind = 1;
        if (len != 0 && t->mSendCount != 0) {
        fn_800818FC(&c20, &rec);
        idx = t->mSendRead;
        fn_80074960(&c30, &t->mSendBuf, 8);
        if (idx != 0) {
            fn_800817EC(&c30, idx << 4);
        }
        fn_8008190C(&c20, &c30, 0x10);
        if (off != 0) {
            while (rec.mLen <= off) {
                off -= rec.mLen;
                if (idx < 0x40) {
                    idx++;
                } else {
                    idx = 0;
                }
                fn_80074960(&c30, &t->mSendBuf, 8);
                if (idx != 0) {
                    fn_800817EC(&c30, idx << 4);
                }
                fn_8008190C(&c20, &c30, 0x10);
            }
            fn_80074960(&c28, &rec, 8);
            rec.mLen -= (s16)off;
            fn_800817EC(&c28, rec.mOff);
            fn_800817EC(&c28, off);
        } else {
            fn_80074960(&c28, &rec, 8);
            fn_800817EC(&c28, rec.mOff);
        }
        start = out->mCount;
        while (left != 0) {
            v = &out->mVecs[out->mCount];
            if (left >= (l = rec.mLen)) {
                out->unk8 += (v->mLen = l);
                left -= rec.mLen;
            } else {
                v->mLen = left;
                out->unk8 += left;
                left = 0;
            }
            fn_80074960(&v->mCur, &c28, 8);
            out->mCount++;
            if (left != 0) {
                if (idx < 0x40) {
                    idx++;
                } else {
                    idx = 0;
                }
                fn_80074960(&c30, &t->mSendBuf, 8);
                if (idx != 0) {
                    fn_800817EC(&c30, idx << 4);
                }
                fn_8008190C(&c20, &c30, 0x10);
                fn_80074960(&c28, &rec, 8);
            }
        }
        n = out->mCount - start;
        i = (n - 2) / 2;
        j = (n + 1) / 2;
        while (i >= 0 && j < n) {
            fn_80074960(&c18, &out->mVecs[j].mCur, 8);
            fn_80074960(&out->mVecs[j].mCur, &out->mVecs[i].mCur, 8);
            fn_80074960(&out->mVecs[i].mCur, &c18, 4);
            tmp = out->mVecs[j].mLen;
            out->mVecs[j].mLen = out->mVecs[i].mLen;
            out->mVecs[i].mLen = tmp;
            i--;
            j++;
        }
        return 0;
        }
        return -1;
    }

    cnt = t->mSendCount;
    uoff = (u16)off;
    seg = -1;
    pos = uoff + t->mSendRead;
    k = 0;
    if (off >= cnt + t->mSegBytes) {
        return -1;
    }
    if (off < cnt) {
        if (len + off <= cnt) {
            if (t->mSendRead + off < t->mSendSize) {
                if (len + (t->mSendRead + off) <= t->mSendSize) {
                    out->mCount = 1;
                    fn_80074960(&out->mVecs[0].mCur, &t->mSendBuf, 8);
                    fn_800817EC(&out->mVecs[0].mCur, pos);
                    out->mVecs[0].mLen = len;
                } else {
                    out->mCount = 2;
                    fn_80074960(&out->mVecs[0].mCur, &t->mSendBuf, 8);
                    fn_80074960(&out->mVecs[1].mCur, &t->mSendBuf, 8);
                    fn_800817EC(&out->mVecs[1].mCur, pos);
                    got = t->mSendSize - pos;
                    out->mVecs[1].mLen = got;
                    out->mVecs[0].mLen = len - got;
                }
            } else {
                out->mCount = 1;
                fn_80074960(&out->mVecs[0].mCur, &t->mSendBuf, 8);
                fn_800817EC(&out->mVecs[0].mCur, pos - t->mSendSize);
                out->mVecs[0].mLen = len;
            }
            out->unk8 = len;
            return 0;
        }
        len -= cnt - uoff;
    } else {
        off -= cnt;
        p = t->mSegs;
        for (k = 0; k < t->mSegCount; k++, p++) {
            if (off < p->mLen) {
                out->mCount = 1;
                first = k;
                uoff = (u16)off;
                fn_80074960(&out->mVecs[0].mCur, &p->mCur, 8);
                fn_800817EC(&out->mVecs[0].mCur, uoff);
                out->unk8 = len;
                out->mVecs[0].mLen = len;
                if (len + off <= p->mLen) {
                    out->unk8 = len;
                    out->mVecs[0].mLen = len;
                    return 0;
                }
                got = p->mLen - uoff;
                out->unk8 = got;
                out->mVecs[0].mLen = got;
                k++;
                while (k < t->mSegCount) {
                    i = k - first;
                    src = &out->mVecs[i - 1];
                    dst = &out->mVecs[i];
                    for (; i > 0; i--) {
                        fn_80074960(&dst->mCur, &src->mCur, 8);
                        dst->mLen = src->mLen;
                        src--;
                        dst--;
                    }
                    len -= got;
                    out->mCount++;
                    fn_80074960(&out->mVecs[0].mCur, &(++p)->mCur, 8);
                    if ((s32)len <= p->mLen) {
                        out->mVecs[0].mLen = len;
                        out->unk8 += len;
                        return 0;
                    }
                    out->mVecs[0].mLen = p->mLen;
                    k++;
                    out->unk8 += p->mLen;
                    got = p->mLen;
                }
                out->unk8 = 0;
                out->mVecs[0].mLen = 0;
                out->mVecs[1].mLen = 0;
                return 0;
            }
            off -= p->mLen;
        }
        return 0;
    }

    p = &t->mSegs[i = 0];
    for (; i < t->mSegCount; i++, p++) {
        if (len <= p->mLen) {
            out->mCount = 1;
            fn_80074960(&out->mVecs[0].mCur, &p->mCur, 8);
            out->unk8 = len;
            out->mVecs[0].mLen = len;
            k = 1;
            break;
        }
        len -= p->mLen;
    }
    v = &out->mVecs[k];
    p--;
    i--;
    while (i > -1) {
        out->mCount++;
        fn_80074960(&v->mCur, &p->mCur, 8);
        k++;
        v->mLen = p->mLen;
        out->unk8 += p->mLen;
        p--;
        i--;
        v++;
    }
    v = &out->mVecs[k];
    if (seg < 0) {
        pos = uoff + t->mSendRead;
        if (pos < t->mSendSize) {
            if (t->mSendRead + t->mSendCount <= t->mSendSize) {
                out->mCount++;
                fn_80074960(&v->mCur, &t->mSendBuf, 8);
                fn_800817EC(&v->mCur, pos);
                v->mLen = t->mSendCount - uoff;
            } else {
                out->mCount += 2;
                fn_80074960(&v->mCur, &t->mSendBuf, 8);
                fn_80074960(&v[1].mCur, &t->mSendBuf, 8);
                fn_800817EC(&v[1].mCur, pos);
                l = t->mSendSize - pos;
                v[1].mLen = l;
                v->mLen = (t->mSendCount - uoff) - l;
            }
        } else {
            out->mCount++;
            fn_80074960(&v->mCur, &t->mSendBuf, 8);
            fn_800817EC(&v->mCur, pos - t->mSendSize);
            v->mLen = t->mSendCount - uoff;
        }
        out->unk8 += t->mSendCount - uoff;
    } else {
        out->mCount++;
        fn_80074960(&v->mCur, &t->mSegs[seg].mCur, 4);
        fn_800817EC(&v->mCur, uoff);
        l = t->mSegFirstLen - uoff;
        v->mLen = l;
        out->unk8 += l;
    }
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
