/* AVE-TCP: unk_80087D08 (m2c draft; see docs/avetcp.md). Names are placeholders.
 * NONMATCHING: m2c draft. */
#include "avetcp/avetcp.h"

/* still largely m2c output: fields are reached by offset */
#define FIELD(expr, type_ptr, offset) (((type_ptr)(expr))[(offset) / sizeof(*(type_ptr)0)])
#define FIELD_B(expr, type_ptr, offset) (*(type_ptr)((s8*)(expr) + (offset)))


s32 fn_800818FC();
s32 fn_80081BF8();
void * fn_80081C44();
s32 fn_80089A10();
s32 fn_80089EC8();
u16 fn_80089F7C();
s16 fn_8008A42C();
s32 fn_8008A47C();
s32 fn_8008AC64();
void * fn_8008AC98();
s32 fn_8008ADD0();
s32 fn_8008B19C();
s16 fn_8008B230();
s16 fn_8008B250();
s16 fn_8008B2D8();
s32 fn_8008B394();
s16 fn_8008BF48();
u16 fn_8008C4F0();
s32 fn_8008D29C();
s16 fn_8008D37C();
s16 fn_8008D3CC();
s32 fn_8008E6E0();
void * fn_8008E714();
s32 fn_8008EB9C();
s16 fn_8008F228();
s16 fn_8008FEA0();
s16 fn_8008FEBC();
s32 fn_80090004();
s16 fn_80091404();
s16 fn_800916C4();
s16 fn_80091D60();
s16 fn_800920B8();
s16 fn_8009269C();
s32 fn_8009C47C();

s16 fn_80087D08(u8 *arg0, s32 arg1, s32 arg2);
s32 fn_8008801C(u8 *arg0, u8 *arg1, s16 arg2, s32 arg3);
s32 fn_800881AC(u8 arg0, s8 arg1, s32 arg2, s32 arg3, u8 *arg4);
s16 fn_800882E4(u8 *arg0, s32 arg1, s32 arg2, u8 arg3, s32 arg4);
s16 fn_800886D4(u8 *arg0, u8 *arg1, s16 arg2, s32 arg3);
s16 fn_800888DC(u8 arg0, s8 arg1, s32 arg2, s32 arg3, u8 *arg4, s32 arg5);
s32 fn_80088A30(u8 *arg1, u8 *arg2, u8 *arg3, s32 arg4, s32 arg5);
s32 fn_80088AB4(u8 *arg0, u8 *arg1);
s32 fn_80088B20(u8 *arg0, u8 *arg1);
s32 fn_80088C18(u8 *arg0, u8 *arg1);
s32 fn_80088C80(u8 *arg0);
s32 fn_80088CF8(u8 *arg0);
s32 fn_80088D58(u8 *arg0);
s32 fn_80088DC0(u8 *arg0, u8 *arg1);
s32 fn_80088E50(u8 *arg0, u8 *arg1);

s16 fn_80087D08(u8 *arg0, s32 arg1, s32 arg2) {
    s32 sp4C;
    s32 sp48;
    u8 sp44[0x4];
    u8 sp2C[0x12];
    u8 sp24;
    s32 sp20;
    u8 * temp_r4;
    s32 var_r0;
    u8 * var_r28;
    s16 temp_r3;
    u8 * temp_r26;
    s32 var_r3;
    u32 var_r26;
    u8 *temp_r3_2;
    u8 *var_r27;

    temp_r26 = arg0 + 0x18;
    fn_800818FC(&sp4C, sp44);
    fn_8008190C((BufCursor*)((u8*)&sp4C), (BufCursor*)(temp_r26 + 4), (u32)(8));
    if (fn_80089F7C(arg0, 0) != 0) {
        return -1;
    }
    switch (sp44[0]) {                               /* switch 1 */
    case 8:                                         /* switch 1 */
        temp_r3_2 = fn_80081C44();
        if (temp_r3_2 == NULL) {
            return -0x101;
        }
        var_r27 = temp_r3_2;
        var_r26 = 0U;
        FIELD(temp_r3_2, u32 *, 4) = (u32) (FIELD(arg0, s32 *, 4) - 1);
        FIELD(temp_r3_2, s32 *, 8) = (s32) (FIELD(arg0, s32 *, 8) - FIELD(arg0, s16 *, 0xC));
        var_r28 = arg0 + (FIELD(arg0, s32 *, 4) * 0xC);
loop_8:
        if (var_r26 < (u32) FIELD(temp_r3_2, u32 *, 4)) {
            temp_r4 = var_r28 + 4;
            FIELD(var_r27, s16 *, 0xC) = (s16) *var_r28;
            var_r28 -= 0xC;
            fn_80074960(var_r27 + 0x10, temp_r4, 8);
            var_r27 += 0xC;
            var_r26 += 1;
            goto loop_8;
        }
        temp_r3 = fn_800881AC(0, 0, arg2, arg1, temp_r3_2);
        if (temp_r3 < 0) {
            fn_80081BF8(temp_r3_2);
            return temp_r3;
        }
        fn_80081BF8(temp_r3_2);
        return 0;
    case 3:                                         /* switch 1 */
        fn_800817EC((BufCursor*)(temp_r26 + 4), (u32)(8));
        fn_800818FC(&sp4C, sp2C);
        fn_8008190C((BufCursor*)((u8*)&sp4C), (BufCursor*)(temp_r26 + 4), (u32)(0x14));
        fn_800817EC((BufCursor*)(temp_r26 + 4), (u32)((sp2C[0] * 4) & 0x3C));
        switch ((s32) (*(u8 *)(sp2C + 0x9))) {                       /* switch 2; irregular */
        case 6:                                     /* switch 2 */
            break;
        case 17:                                    /* switch 2 */
            fn_800818FC(&sp4C, &sp24);
            fn_8008190C((BufCursor*)((u8*)&sp4C), (BufCursor*)(temp_r26 + 4), (u32)(8));
            fn_8009C47C((u16) sp24, (*(u8 *)(sp44 + 0x1)));
            break;
        }
        return 0;
    case 5:                                         /* switch 1 */
        fn_800817EC((BufCursor*)(temp_r26 + 4), (u32)(8));
        fn_800818FC(&sp4C, sp2C);
        fn_8008190C((BufCursor*)((u8*)&sp4C), (BufCursor*)(temp_r26 + 4), (u32)(0x14));
        switch ((s32) (*(u8 *)(sp44 + 0x1))) {                       /* switch 3; irregular */
        case 2:                                     /* switch 3 */
        case 0:                                     /* switch 3 */
            fn_80074960(&sp20, &sp48, 4);
            if (!((*(u16 *)(sp2C + 0x10)) & 0x80000000)) {
                var_r3 = (*(u16 *)(sp2C + 0x10)) & 0xFF000000;
            } else if ((u32) (((*(u16 *)(sp2C + 0x10)) & 0xC0000000) + 0x80000000) == 0U) {
                var_r3 = (*(u16 *)(sp2C + 0x10)) & 0xFFFF0000;
            } else if ((u32) (((*(u16 *)(sp2C + 0x10)) & 0xE0000000) + 0x40000000) == 0U) {
                var_r3 = (*(u16 *)(sp2C + 0x10)) & 0xFFFFFF00;
            } else {
                var_r3 = 0;
            }
            if (!((*(u16 *)(sp2C + 0x10)) & 0x80000000)) {
                var_r0 = 0xFF000000;
            } else if ((u32) (((*(u16 *)(sp2C + 0x10)) & 0xC0000000) + 0x80000000) == 0U) {
                var_r0 = 0xFFFF0000;
            } else if ((u32) (((*(u16 *)(sp2C + 0x10)) & 0xE0000000) + 0x40000000) == 0U) {
                var_r0 = -0x100;
            } else {
                var_r0 = 0;
            }
            fn_8008ADD0(var_r3, sp20, var_r0, 2, arg1);
            break;
        case 3:                                     /* switch 3 */
            fn_80074960(&sp20, &sp48, 4);
            fn_8008ADD0((*(u16 *)(sp2C + 0x10)), sp20, -1, 6, arg1);
            break;
        }
        return 0;
    default:                                        /* switch 1 */
        return -1;
    case 0:                                         /* switch 1 */
    case 4:                                         /* switch 1 */
    case 11:                                        /* switch 1 */
    case 12:                                        /* switch 1 */
    case 13:                                        /* switch 1 */
    case 14:                                        /* switch 1 */
    case 17:                                        /* switch 1 */
    case 18:                                        /* switch 1 */
        return 0;
    }
}

s32 fn_8008801C(u8 *arg0, u8 *arg1, s16 arg2, s32 arg3) {
    s16 temp_r0;
    s16 var_r3;
    s32 temp_r28;
    s32 temp_r5;
    u8 *temp_r3;

    if ((fn_8008B2D8(FIELD(arg1, s32 *, 0xC)) != 0) || (fn_8008B230(FIELD(arg1, s32 *, 0xC)) != 0) || (fn_8008B250(FIELD(arg1, s32 *, 0xC), arg3) != 0)) {
        return -1;
    }
    if (fn_8008B250(FIELD(arg1, s32 *, 0x10), arg3) != 0) {
        return -1;
    }
    temp_r3 = fn_80081C44();
    if (temp_r3 == NULL) {
        return -1;
    }
    var_r3 = arg2;
    temp_r0 = (s16) ((FIELD(arg1, u8 *, 0) * 4) & 0x3C) + 8;
    if (var_r3 < temp_r0) {

    } else {
        var_r3 = temp_r0;
    }
    FIELD(temp_r3, s32 *, 4) = 0;
    FIELD(temp_r3, s32 *, 8) = (s32) var_r3;
    FIELD((temp_r3 + (FIELD(temp_r3, s32 *, 4) * 0xC)), s16 *, 0xC) = var_r3;
    fn_800818FC(temp_r3 + ((FIELD(temp_r3, s32 *, 4) * 0xC) + 0x10), arg1);
    FIELD(temp_r3, s32 *, 4) = (s32) (FIELD(temp_r3, s32 *, 4) + 1);
    FIELD(temp_r3, s32 *, 8) = (s32) (FIELD(temp_r3, s32 *, 8) + 8);
    FIELD((temp_r3 + (FIELD(temp_r3, s32 *, 4) * 0xC)), s16 *, 0xC) = 8;
    fn_800818FC(temp_r3 + ((FIELD(temp_r3, s32 *, 4) * 0xC) + 0x10), arg0, 8);
    temp_r5 = FIELD(temp_r3, s32 *, 4);
    FIELD(temp_r3, s32 *, 4) = (s32) (temp_r5 + 1);
    FIELD(arg0, s16 *, 2) = 0;
    FIELD(arg0, s16 *, 2) = fn_80089F7C(temp_r3, 1, temp_r5);
    temp_r28 = fn_80089A10(temp_r3, FIELD(arg1, s32 *, 0xC), FIELD(arg1, s32 *, 0x10), 0, 0, 0, 1);
    fn_80081BF8(temp_r3);
    return temp_r28;
}

s32 fn_800881AC(u8 arg0, s8 arg1, s32 arg2, s32 arg3, u8 *arg4) {
    s32 sp20;
    s16 sp1A;
    s8 sp19;
    u8 sp18;
    s32 temp_r6;

    if (arg0 != 0) {
        return -1;
    }
    fn_800818FC(&sp20, &sp18);
    fn_8008190C((BufCursor*)((u8*)&sp20), (BufCursor*)(arg4 + (((FIELD(arg4, s32 *, 4) - 1) * 0xC) + 0x10)), (u32)(8));
    fn_800817EC((BufCursor*)(arg4 + (((FIELD(arg4, s32 *, 4) - 1) * 0xC) + 0x10)), (u32)(8));
    temp_r6 = FIELD(arg4, s32 *, 4) * 0xC;
    *(arg4 + temp_r6) = *(arg4 + temp_r6) - 8;
    FIELD((arg4 + (FIELD(arg4, s32 *, 4) * 0xC)), s16 *, 0xC) = 8;
    fn_800818FC(arg4 + ((FIELD(arg4, s32 *, 4) * 0xC) + 0x10), &sp18, 8, temp_r6);
    FIELD(arg4, s32 *, 4) = (s32) (FIELD(arg4, s32 *, 4) + 1);
    sp18 = arg0;
    sp19 = arg1;
    sp1A = 0;
    sp1A = fn_80089F7C(arg4, 1);
    if (fn_80089A10(arg4, arg3, arg2, 0, 0, 0, 1) != 0) {
        return -1;
    }
    return 0;
}

s16 fn_800882E4(u8 *arg0, s32 arg1, s32 arg2, u8 arg3, s32 arg4) {
    s32 sp50;
    s32 sp40;
    u8 sp28[0x8];
    u8 sp20[0x6];
    u8 sp18;
    u8 * var_r27;
    s16 temp_r26;
    s16 temp_r3;
    s16 temp_r3_2;
    s16 temp_r3_3;
    s16 temp_r3_4;
    s16 temp_r3_5;
    u32 var_r25;
    u8 *temp_r25;
    u8 *temp_r3_6;
    u8 *temp_r4;
    u8 *var_r26;

    if (fn_8008C4F0(arg1, arg2, 0x3A, arg0, 0) != 0) {
        return -1;
    }
    temp_r25 = arg0 + 0x18;
    fn_800818FC(&sp50, sp20);
    fn_8008190C((BufCursor*)((u8*)&sp50), (BufCursor*)(temp_r25 + 4), (u32)(8));
    if ((s32) (*(u8 *)sp20) != 0x81) {
        if ((s32) (*(u8 *)sp20) < 0x81) {
            if ((s32) (*(u8 *)sp20) != 2) {
                if ((s32) (*(u8 *)sp20) < 2) {
                    if ((s32) (*(u8 *)sp20) < 1) {
                        goto block_70;
                    }
                    fn_800817EC((BufCursor*)(temp_r25 + 4), (u32)(8));
                    fn_800818FC(&sp50, sp28);
                    fn_8008190C((BufCursor*)((u8*)&sp50), (BufCursor*)(temp_r25 + 4), (u32)(0x28));
                    fn_800817EC((BufCursor*)(temp_r25 + 4), (u32)(0x28));
                    switch ((s32) (*(u16 *)(sp28 + 0x6))) {           /* switch 2; irregular */
                    case 6:                         /* switch 2 */
                        break;
                    case 17:                        /* switch 2 */
                        fn_800818FC(&sp50, &sp18);
                        fn_8008190C((BufCursor*)((u8*)&sp50), (BufCursor*)(temp_r25 + 4), (u32)(8));
                        fn_8009C47C((u16) sp18, (*(u8 *)(sp20 + 0x1)));
                        break;
                    }
                    return 0;
                }
                if ((s32) (*(u8 *)sp20) < 0x80) {
                    if ((s32) (*(u8 *)sp20) < 5) {
                        goto block_71;
                    }
block_70:
                    return 0;
                }
                temp_r3_6 = fn_80081C44();
                if (temp_r3_6 == NULL) {
                    return -0x101;
                }
                var_r26 = temp_r3_6;
                var_r25 = 0U;
                FIELD(temp_r3_6, u32 *, 4) = (u32) (FIELD(arg0, s32 *, 4) - 1);
                FIELD(temp_r3_6, s32 *, 8) = (s32) (FIELD(arg0, s32 *, 8) - FIELD(arg0, s16 *, 0xC));
                var_r27 = arg0 + (FIELD(arg0, s32 *, 4) * 0xC);
loop_23:
                if (var_r25 < (u32) FIELD(temp_r3_6, u32 *, 4)) {
                    temp_r4 = var_r27 + 4;
                    FIELD(var_r26, s16 *, 0xC) = (s16) *var_r27;
                    var_r27 -= 0xC;
                    fn_80074960(var_r26 + 0x10, temp_r4, 8);
                    var_r26 += 0xC;
                    var_r25 += 1;
                    goto loop_23;
                }
                temp_r26 = fn_800888DC(0x81, 0, arg2, arg1, temp_r3_6, arg4);
                fn_80081BF8(temp_r3_6);
                return temp_r26;
            }
            if (((*(u16 *)(sp20 + 0x4)) > 0) && ((*(u16 *)(sp20 + 0x4)) < 0x8000)) {
                fn_800817EC((BufCursor*)(temp_r25 + 4), (u32)(8));
                fn_800818FC(&sp50, sp28);
                fn_8008190C((BufCursor*)((u8*)&sp50), (BufCursor*)(temp_r25 + 4), (u32)(0x28));
                fn_8008D29C(&sp40, (s16) (*(u16 *)(sp20 + 0x4)));
            }
            return 0;
        }
        switch ((s32) (*(u8 *)sp20)) {                       /* switch 1; irregular */
        case 0x85:                                  /* switch 1 */
            if (arg3 != 0xFF) {
                return -1;
            }
            if ((s32) (*(u8 *)(sp20 + 0x1)) != 0) {
                goto block_41;
            }
            temp_r3 = fn_8009269C(arg0, arg1, arg2, arg4);
            if (temp_r3 < 0) {
                return temp_r3;
            }
block_41:
            return 0;
        case 0x86:                                  /* switch 1 */
            if (arg3 != 0xFF) {
                return -1;
            }
            if ((s32) (*(u8 *)(sp20 + 0x1)) != 0) {
                goto block_48;
            }
            temp_r3_2 = fn_800920B8(arg0, arg1, arg2, arg4);
            if (temp_r3_2 < 0) {
                return temp_r3_2;
            }
block_48:
            return 0;
        case 0x87:                                  /* switch 1 */
            if (arg3 != 0xFF) {
                return -1;
            }
            if ((s32) (*(u8 *)(sp20 + 0x1)) != 0) {
                goto block_55;
            }
            temp_r3_3 = fn_80091D60(arg0, arg1, arg2, arg4);
            if (temp_r3_3 < 0) {
                return temp_r3_3;
            }
block_55:
            return 0;
        case 0x88:                                  /* switch 1 */
            if (arg3 != 0xFF) {
                return -1;
            }
            if ((s32) (*(u8 *)(sp20 + 0x1)) != 0) {
                goto block_62;
            }
            temp_r3_4 = fn_800916C4(arg0, arg1, arg2, arg4);
            if (temp_r3_4 < 0) {
                return temp_r3_4;
            }
block_62:
            return 0;
        case 0x89:                                  /* switch 1 */
            if (arg3 != 0xFF) {
                return -1;
            }
            if ((s32) (*(u8 *)(sp20 + 0x1)) != 0) {
                goto block_69;
            }
            temp_r3_5 = fn_80091404(arg0, arg1, arg2, arg4);
            if (temp_r3_5 < 0) {
                return temp_r3_5;
            }
block_69:
            return 0;
        }
    } else {
block_71:
        return 0;
    }
}

s16 fn_800886D4(u8 *arg0, u8 *arg1, s16 arg2, s32 arg3) {
    s32 sp14;
    s16 temp_r28;
    s16 temp_r3;
    s16 temp_r4;
    u8 * temp_r31;
    s32 temp_r3_3;
    u8 temp_r0;
    u8 *temp_r3_2;

    if ((fn_8008FEBC(arg1 + 8) != 0) || (fn_8008FEA0(arg1 + 8) != 0) || (fn_8008F228(arg1 + 8, arg3) != 0)) {
        return -1;
    }
    if (fn_8008FEA0(arg1 + 0x18) != 0) {
        temp_r0 = FIELD(arg0, u8 *, 0);
        switch ((s32) temp_r0) {                    /* irregular */
        case 3:
        default:
            return -1;
        case 4:
            temp_r3 = fn_8008D3CC(&sp14, arg1 + 8, arg3);
            if (temp_r3 < 0) {
                return temp_r3;
            }
            goto block_15;
        }
    } else {
        fn_80074960(&sp14, arg1 + 0x18, 0x10);
block_15:
        temp_r31 = arg1 + 8;
        temp_r3_2 = fn_80081C44();
        if (temp_r3_2 == NULL) {
            return -1;
        }
        FIELD(temp_r3_2, s32 *, 4) = 0;
        FIELD(temp_r3_2, s32 *, 8) = (s32) arg2;
        FIELD((temp_r3_2 + (FIELD(temp_r3_2, s32 *, 4) * 0xC)), s16 *, 0xC) = arg2;
        fn_800818FC(temp_r3_2 + ((FIELD(temp_r3_2, s32 *, 4) * 0xC) + 0x10), arg1);
        FIELD(temp_r3_2, s32 *, 4) = (s32) (FIELD(temp_r3_2, s32 *, 4) + 1);
        FIELD(temp_r3_2, s32 *, 8) = (s32) (FIELD(temp_r3_2, s32 *, 8) + 8);
        FIELD((temp_r3_2 + (FIELD(temp_r3_2, s32 *, 4) * 0xC)), s16 *, 0xC) = 8;
        fn_800818FC(temp_r3_2 + ((FIELD(temp_r3_2, s32 *, 4) * 0xC) + 0x10), arg0, 8);
        FIELD(temp_r3_2, s32 *, 4) = (s32) (FIELD(temp_r3_2, s32 *, 4) + 1);
        temp_r3_3 = FIELD(temp_r3_2, s32 *, 8);
        if ((u32) (temp_r3_3 + 0x28) > 0x500U) {
            temp_r4 = temp_r3_3 - 0x4D8;
            if (temp_r4 > (s16) FIELD(temp_r3_2, s16 *, 0xC)) {
                return -1;
            }
            FIELD(temp_r3_2, s32 *, 8) = (s32) (temp_r3_3 - temp_r4);
            FIELD(temp_r3_2, s16 *, 0xC) = (s16) (FIELD(temp_r3_2, s16 *, 0xC) - temp_r4);
            goto block_21;
        }
block_21:
        FIELD(arg0, s16 *, 2) = 0;
        FIELD(arg0, s16 *, 2) = fn_8008C4F0(&sp14, temp_r31, 0x3A, temp_r3_2, 1);
        temp_r28 = fn_8008BF48(temp_r3_2, temp_r31, &sp14, 0, 0x3A);
        fn_80081BF8(temp_r3_2);
        return temp_r28;
    }
}

s16 fn_800888DC(u8 arg0, s8 arg1, s32 arg2, s32 arg3, u8 *arg4, s32 arg5) {
    s16 sp1E;
    s8 sp1D;
    u8 sp1C;
    s16 temp_r3;
    s32 temp_r6;

    if ((fn_8008FEA0(arg2) != 0) || (fn_8008FEBC(arg2) != 0)) {
        temp_r3 = fn_8008D3CC(arg2, arg3, arg5);
        if (temp_r3 < 0) {
            return temp_r3;
        }
    }
    if ((s32) arg0 != 0x81) {
        return -1;
    }
    fn_800817EC((BufCursor*)(arg4 + (((FIELD(arg4, s32 *, 4) - 1) * 0xC) + 0x10)), (u32)(4));
    temp_r6 = FIELD(arg4, s32 *, 4) * 0xC;
    *(arg4 + temp_r6) = *(arg4 + temp_r6) - 4;
    FIELD((arg4 + (FIELD(arg4, s32 *, 4) * 0xC)), s16 *, 0xC) = 4;
    fn_800818FC(arg4 + ((FIELD(arg4, s32 *, 4) * 0xC) + 0x10), &sp1C, 4, temp_r6);
    FIELD(arg4, s32 *, 4) = (s32) (FIELD(arg4, s32 *, 4) + 1);
    sp1C = arg0;
    sp1D = arg1;
    sp1E = 0;
    sp1E = fn_8008C4F0(arg2, arg3, 0x3A, arg4, 1);
    if (fn_8008BF48(arg4, arg3, arg2, 0, 0x3A) != 0) {
        return -1;
    }
    return 0;
}

s32 fn_80088A30(u8 *arg1, u8 *arg2, u8 *arg3, s32 arg4, s32 arg5) {
    s32 temp_r0;

    temp_r0 = FIELD(arg2, s32 *, 0);
    switch (temp_r0) {                              /* irregular */
    case 4:
        return fn_80089A10(FIELD(arg1, s32 *, 4), FIELD(arg2, s32 *, 4), FIELD(arg3, u8 *, 0), FIELD(arg3, u8 *, 1), FIELD(arg3, u8 *, 2), arg5);
    case 6:
        return fn_8008BF48(arg1 + 4, arg2 + 4, arg4, arg5);
    case 0:
        /* fallthrough */
    default:
        return -2;
    }
}

s32 fn_80088AB4(u8 *arg0, u8 *arg1) {
    s32 temp_r0;

    temp_r0 = FIELD(arg0, s32 *, 0);
    switch (temp_r0) {                              /* irregular */
    case 4:
        return fn_80089EC8(FIELD(arg0, s32 *, 4), FIELD(arg1, s32 *, 4));
    case 6:
        return fn_8008C4F0(arg0 + 4, arg1 + 4);
    case 0:
        /* fallthrough */
    default:
        return 0xFFFE;
    }
}

s32 fn_80088B20(u8 *arg0, u8 *arg1) {
    s32 temp_r0;
    u8 *temp_r3;
    u8 *temp_r3_2;

    temp_r0 = FIELD(arg1, s32 *, 0);
    switch (temp_r0) {                              /* irregular */
    case 4:
        if ((u32) FIELD(arg0, u32 *, 4) != 0U) {
            return 0;
        }
        temp_r3 = fn_8008AC98(FIELD(arg1, s32 *, 4));
        if (temp_r3 == NULL) {
            return -6;
        }
        FIELD(arg0, s32 *, 0) = 4;
        return fn_8008A47C(arg0 + 4, FIELD(temp_r3, s32 *, 0xC), FIELD(temp_r3, s16 *, 2));
    case 6:
        if (fn_8008FEBC(arg0 + 4) == 0) {
            return 0;
        }
        temp_r3_2 = fn_8008E714(arg1 + 4, arg0 + 4);
        if (temp_r3_2 == NULL) {
            return -6;
        }
        FIELD(arg0, s32 *, 0) = 6;
        return fn_8008D3CC(arg0 + 4, arg1 + 4, FIELD(temp_r3_2, s16 *, 6));
    case 0:
        /* fallthrough */
    default:
        return -2;
    }
}

s32 fn_80088C18(u8 *arg0, u8 *arg1) {
    s32 temp_r0;

    temp_r0 = FIELD(arg0, s32 *, 0);
    switch (temp_r0) {                              /* irregular */
    case 4:
        return fn_8008AC64(FIELD(arg0, s32 *, 4), FIELD(arg1, s32 *, 4));
    case 6:
        return fn_8008E6E0(arg0 + 4, arg1 + 4);
    case 0:
        /* fallthrough */
    default:
        return -2;
    }
}

s32 fn_80088C80(u8 *arg0) {
    s32 temp_r0;

    temp_r0 = FIELD(arg0, s32 *, 0);
    switch (temp_r0) {                              /* irregular */
    case 0:
        return 0;
    case 4:
        if ((u32) FIELD(arg0, u32 *, 4) != 0U) {
            return fn_8008B19C();
        }
        return 0;
    case 6:
        return fn_8008EB9C(arg0 + 4);
    default:
        return -2;
    }
}

s32 fn_80088CF8(u8 *arg0) {
    s32 temp_r0;

    temp_r0 = FIELD(arg0, s32 *, 0);
    switch (temp_r0) {                              /* irregular */
    case 4:
        return fn_8008B250(FIELD(arg0, s32 *, 4));
    case 6:
        return fn_8008FEA0(arg0 + 4);
    case 0:
        /* fallthrough */
    default:
        return 0;
    }
}

s32 fn_80088D58(u8 *arg0) {
    s32 temp_r0;

    temp_r0 = FIELD(arg0, s32 *, 0);
    switch (temp_r0) {                              /* irregular */
    case 0:
        return 1;
    case 4:
        return fn_8008B2D8(FIELD(arg0, s32 *, 4));
    case 6:
        return fn_8008FEBC(arg0 + 4);
    default:
        return 0;
    }
}

s32 fn_80088DC0(u8 *arg0, u8 *arg1) {
    s32 temp_r0;

    temp_r0 = FIELD(arg0, s32 *, 0);
    switch (temp_r0) {                              /* irregular */
    case 4:
        if ((u32) FIELD(arg1, u32 *, 0) != 4U) {
            return -1;
        }
        return fn_8008B394(FIELD(arg0, s32 *, 4), FIELD(arg1, s32 *, 4));
    case 6:
        if ((u32) FIELD(arg1, u32 *, 0) != 6U) {
            return -1;
        }
        return fn_80090004(arg0 + 4, arg1 + 4);
    case 0:
        /* fallthrough */
    default:
        return -1;
    }
}

s32 fn_80088E50(u8 *arg0, u8 *arg1) {
    s16 temp_r3;
    s16 temp_r3_2;
    u32 temp_r5;
    u8 *temp_r3_3;
    u8 *temp_r3_4;

    temp_r5 = FIELD(arg0, u32 *, 0);
    if ((u32) FIELD(arg1, u32 *, 0) != temp_r5) {
        return -2;
    }
    switch ((s32) temp_r5) {                        /* irregular */
    case 4:
        temp_r3_3 = fn_8008AC98(FIELD(arg0, s32 *, 4), FIELD(arg1, s32 *, 4));
        if (temp_r3_3 == NULL) {
            return -6;
        }
        temp_r3 = fn_8008A42C(FIELD(temp_r3_3, s16 *, 2));
        if (temp_r3 < 0x28) {
            return -6;
        }
        return temp_r3 - 0x28;
    case 6:
        temp_r3_4 = fn_8008E714(arg0 + 4, arg1 + 4);
        if (temp_r3_4 == NULL) {
            return -6;
        }
        temp_r3_2 = fn_8008D37C(FIELD(temp_r3_4, s16 *, 6));
        if (temp_r3_2 < 0x3C) {
            return -6;
        }
        return temp_r3_2 - 0x3C;
    case 0:
        /* fallthrough */
    default:
        return -2;
    }
}
