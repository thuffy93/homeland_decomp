/* AVE-TCP: unk_8008B3BC (m2c draft; see docs/avetcp.md). Names are placeholders.
 * NONMATCHING: m2c draft. */
#include "avetcp/avetcp.h"

/* still largely m2c output: fields are reached by offset */
#define FIELD(expr, type_ptr, offset) (*(type_ptr)((s8*)(expr) + (offset)))

extern u8 lbl_804A22B8[];
extern u8 lbl_804A22F8[];

s32 fn_800732BC();
s32 fn_800732C0();
s32 fn_80073344();
s32 fn_80073348();
s32 fn_800734B8();
s32 fn_800734BC();
s32 fn_800738A0();
u32 fn_800738D8();
s32 fn_80074920();
s32 fn_80074940();
u16 fn_8008150C();
s32 fn_800818FC();
s32 fn_80081BF8();
void * fn_80081C44();
s32 fn_80084B30();
s32 fn_80084CC8();
s32 fn_80084D64();
s32 fn_80084E00();
s16 fn_80084E84();
s16 fn_80084F54();
s32 fn_80085010();
s16 fn_80085090();
s16 fn_8008510C();
s16 fn_80085188();
s32 fn_800851E8();
s16 fn_80085248();
s32 fn_800852A8();
s16 fn_800882E4();
s32 fn_800886D4();
s32 fn_80090C08();
s32 fn_80090F04();
s32 fn_80090FB8();
s32 fn_80093AD4();
void * fn_80093B3C();
u16 fn_80094760();
s32 fn_80094C80();
s32 fn_80094D08();
s32 fn_80094F64();
s32 fn_80094FD4();
s16 fn_80096910();
s16 fn_8009C528();
s32 fn_8009D138();
s16 fn_8009F444();

s32 fn_8008B3BC(void);
s32 fn_8008B408(void);
s32 fn_8008B4A8(u8 *arg0, s16 arg1, s32 arg2);
s32 fn_8008BA90(u8 *arg0, s32 arg1, s16 arg2, s32 arg3);
s32 fn_8008BE08(u8 *arg0, s16 arg1, s32 arg2, s32 arg3, s32 arg4);
s32 fn_8008BF48(s32 arg0, u8 *arg1, u8 *arg2, u8 *arg3, s8 arg4);
s16 fn_8008C058(u8 *arg0, u8 *arg1, s32 arg2, s32 arg3);
s16 fn_8008C21C(u8 *arg0, u8 *arg1, s32 arg2, s32 arg3, u32 arg4);
u16 fn_8008C4F0(s32 arg0, s32 arg1, s8 arg2, u8 *arg3, s16 arg4);
s32 fn_8008C5DC(void);
s32 fn_8008C63C(void);
s32 fn_8008C6EC(s32 arg0, s32 arg1, s16 arg2);
s32 fn_8008C768(s32 arg0, s32 arg1, s16 arg2);
void fn_8008C7E4(void);
s32 fn_8008CAB4(s16 arg0, u32 arg1, u8 *arg2);
void fn_8008D098(void);
s16 fn_8008D0F4(u8 *arg0, s16 arg1);
s32 fn_8008D29C(s32 arg0, s16 arg1);
s16 fn_8008D37C(s16 arg0);
s32 fn_8008D3CC(s32 arg0, s32 arg1, s16 arg2);
s32 fn_8008D508(s16 arg0, s32 arg1, s16 arg2, s32 arg3);
s32 fn_8008D6C0(s16 arg0);
s16 fn_8008DAC8(u8 *arg0, s16 arg1);
s16 fn_8008E154(u8 *arg0, s16 arg1, s16 arg2, s16 arg3, s32 arg4);
s32 fn_8008E6E0(void);
u8 *fn_8008E714(u8 *arg0, s32 arg1);
s32 fn_8008E92C(s32 arg0, s16 arg1, u8 *arg2, s16 arg3, s16 arg4, s16 arg5);
s32 fn_8008EB5C(s32 n);
s32 fn_8008EB7C(s32 n);
s16 fn_8008EB9C(s32 arg0);
s32 fn_8008ECAC(s32 arg0, s16 arg1);
s32 fn_8008EDE4(s32 arg0, s16 arg1);
s32 fn_8008EF50(s32 arg0, s16 arg1);
s32 fn_8008F0BC(s32 arg0, s16 arg1);
s32 fn_8008F228(u8 *arg0, s16 arg1);
s32 fn_8008F3BC(u8 *arg0, s16 arg1);
s32 fn_8008F540(u8 *arg0, s16 arg1);
s32 fn_8008F6C8(u8 *arg0, u8 *arg1);
s32 fn_8008F86C(u8 *arg0);
s16 fn_8008F9B4(s32 arg0, s16 arg1, s16 arg2);
s32 fn_8008FA84(u8 *arg0, s16 arg1);
u8 *fn_8008FBCC(s16 arg0);
s32 fn_8008FC14(u8 *arg0, u8 *arg1);
s32 fn_8008FC78(u8 *arg0, s8 arg1);
s32 fn_8008FCCC(u8 *arg0, s8 arg1);
s32 fn_8008FD20(u8 *arg0);
s32 fn_8008FD58(u8 *arg0);
s32 fn_8008FEA0(u8 *arg0);
s32 fn_8008FEBC(u8 *arg0);
s32 fn_80090004(s32 unused0, s32 unused1);
void fn_80090048(u8 *arg0, s16 arg1, u8 *arg2);
s32 fn_80090204(u8 *arg0, u8 *arg1, s16 arg2);
s32 fn_800903A8(u8 *arg0, u8 *arg1, s16 arg2);
s32 fn_8009054C(void);
s32 fn_8009058C(void);
s32 fn_80090698(u8 *arg0);
s32 fn_80090850(u8 *arg0, s32 arg1, s16 arg2);

s32 fn_8008B3BC(void) {
    fn_80094F64(0x86DD);
    fn_800732BC(lbl_804A22B8);
    FIELD(lbl_804A22B8, s16 *, 0) = 0;
    return 0;
}

s32 fn_8008B408(void) {
    s16 var_r8;
    u8 temp_r0;
    u8 *var_r9;

    fn_800732C0(lbl_804A22B8);
    var_r9 = FIELD(lbl_804A22B8, u8 **, 4);
    var_r8 = 0;
loop_2:
    if (var_r8 < (s16) FIELD(lbl_804A22B8, s16 *, 0)) {
        FIELD(var_r9, s8 *, 0) = 0x49;
        temp_r0 = (u8) var_r8;
        var_r8 += 1;
        FIELD(var_r9, s8 *, 1) = 0x50;
        FIELD(var_r9, s8 *, 2) = 0x36;
        FIELD(var_r9, u8 *, 3) = temp_r0;
        FIELD(var_r9, s16 *, 4) = 0;
        var_r9 += 0x34;
        goto loop_2;
    }
    FIELD(lbl_804A22B8, s32 *, 8) = 1;
    fn_80094FD4(0x86DD, fn_8008B4A8);
    return 0;
}

s32 fn_8008B4A8(u8 *arg0, s16 arg1, s32 arg2) {
    s32 sp4C;
    s32 sp48;
    s32 sp38;
    s32 sp34;
    s32 sp30;
    s8 sp2D;
    s8 sp2C;
    s32 sp28;
    s8 sp25;
    s8 sp24;
    s32 sp20;
    s8 sp1D;
    s8 sp1C;
    s32 sp8;
    s16 temp_r3_2;
    s16 temp_r5_2;
    s16 var_r0;
    s16 var_r0_2;
    s16 var_r0_3;
    s16 var_r19;
    s16 var_r22;
    s16 var_r27_2;
    s16 var_r28;
    s32 temp_r0;
    s32 temp_r5;
    u16 temp_r3;
    u8 var_r20;
    u8 *var_r21;
    u8 *var_r23;
    u8 *var_r24;
    u8 *var_r27;
    u8 *var_r28_2;
    u8 *var_r3;

    var_r23 = 0 /* saved_reg_r23 */;
    if ((arg1 >= 0x28) && (fn_8008FBCC(arg2) != 0U)) {
        if ((s32) (FIELD(arg0, u8 *, 0) & 0xF0) != 0x60) {
            return -1;
        }
        var_r0 = FIELD(arg0, u16 *, 4) + 0x28;
        if (var_r0 < arg1) {

        } else {
            var_r0 = arg1;
        }
        if ((fn_8008EB7C(arg2) == 0) && (fn_8008EB9C((s32)(arg0 + 0x18)) < 0) && (fn_8008FEA0((u8 *)(arg0 + 0x18)) == 0)) {
            if (fn_8008BA90((u8 *)(arg0), (s32)(arg0), (s16)(var_r0), (s32)(arg2)) == 0) {
                return 0;
            }
            return -1;
        }
        sp48 = 6;
        fn_80074960(&sp4C, arg0 + 8, 0x10);
        sp34 = 6;
        fn_80074960(&sp38, arg0 + 0x18, 0x10);
        var_r20 = FIELD(arg0, u8 *, 6);
        var_r28 = var_r0 - 0x28;
        var_r27 = arg0 + 0x28;
        var_r24 = arg0 + 6;
        var_r22 = 0;
        var_r19 = 0;
loop_14:
        if (var_r20 == 0x3B) {
            return 0;
        }
        if (var_r28 < 8) {
            sp2C = 4;
            sp2D = 1;
            sp30 = var_r24 - arg0;
            fn_800886D4(&sp2C, arg0, var_r0, arg2);
            goto block_85;
        }
        switch (var_r20) {                          /* switch 1 */
        case 0x1:                                   /* switch 1 */
        case 0x4:                                   /* switch 1 */
        case 0x32:                                  /* switch 1 */
        case 0x33:                                  /* switch 1 */
            goto block_85;
        case 0x0:                                   /* switch 1 */
            if (var_r0 != (s32) (var_r28 + 0x28)) {
                sp24 = 4;
                sp25 = 1;
                sp28 = var_r24 - arg0;
                fn_800886D4(&sp24, arg0, var_r0, arg2);
                var_r0_2 = -1;
            } else if ((s16) (((FIELD(var_r27, u8 *, 1) + 1) * 8) - 2) > var_r28) {
                var_r0_2 = -1;
            } else if (fn_8008BE08(var_r27 + 2, var_r0, (s32)arg0, arg1, arg2) /* TODO: r4..r7 from the asm */ < 0) {
                var_r0_2 = -1;
            } else {
                var_r0_2 = 0;
            }
            if (var_r0_2 >= 0) {
            case 0x2B:                              /* switch 1 */
block_44:
                var_r24 = var_r27;
                var_r20 = FIELD(var_r27, u8 *, 0);
                temp_r0 = (FIELD(var_r27, u8 *, 1) + 1) * 8;
                var_r28 -= temp_r0;
                var_r27 += temp_r0;
                goto loop_14;
            }
            goto block_85;
        case 0x2C:                                  /* switch 1 */
            temp_r3 = FIELD(var_r27, u16 *, 2);
            if ((temp_r3 & 1) && ((var_r28 - 8) & 7)) {
                if ((u32) ((temp_r3 >> 3U) & 0x1FFF) == 0) {
                    sp1C = 4;
                    sp1D = 0;
                    sp20 = 4;
                    fn_800886D4(&sp1C, arg0, var_r0, arg2);
                }
                var_r3 = NULL;
            } else {
                sp8 = arg2;
                temp_r5 = var_r28 - 8;
                var_r3 = fn_80093B3C(arg0, var_r0 - temp_r5, temp_r5, 0x3C, FIELD(var_r27, s32 *, 4), &sp48);
            }
            var_r23 = var_r3;
            if (var_r3 == NULL) {
                return -1;
            }
            var_r20 = FIELD(var_r27, u8 *, 0);
            var_r22 = 1;
        default:                                    /* switch 1 */
            if (var_r22 == 0) {
                var_r21 = fn_80081C44();
                if (var_r21 == NULL) {
                    var_r21 = NULL;
                } else {
                    FIELD(var_r21, s32 *, 4) = 0;
                    temp_r5_2 = var_r0 - var_r28;
                    FIELD(var_r21, s32 *, 8) = (s32) var_r0;
                    FIELD((var_r21 + (FIELD(var_r21, s32 *, 4) * 0xC)), s16 *, 0xC) = temp_r5_2;
                    fn_800818FC(var_r21 + ((FIELD(var_r21, s32 *, 4) * 0xC) + 0x10), arg0, temp_r5_2);
                    FIELD(var_r21, s32 *, 4) = (s32) (FIELD(var_r21, s32 *, 4) + 1);
                    FIELD((var_r21 + (FIELD(var_r21, s32 *, 4) * 0xC)), s16 *, 0xC) = var_r28;
                    fn_800818FC(var_r21 + ((FIELD(var_r21, s32 *, 4) * 0xC) + 0x10), var_r27);
                    FIELD(var_r21, s32 *, 4) = (s32) (FIELD(var_r21, s32 *, 4) + 1);
                }
                var_r23 = var_r21;
                if (var_r21 == NULL) {
                    return -0x101;
                }
                goto block_51;
            }
block_51:
            switch ((s32) var_r20) {                /* switch 2; irregular */
            case 0x3A:                              /* switch 2 */
                if (fn_800882E4(var_r23, &sp4C, &sp38, FIELD(arg0, u8 *, 7), arg2) >= 0) {
                    var_r19 = 1;
                default:                            /* switch 2 */
                    var_r28_2 = FIELD(lbl_804A22B8, u8 **, 4);
                    var_r27_2 = 0;
loop_75:
                    if (var_r27_2 < (s16) FIELD(lbl_804A22B8, s16 *, 0)) {
                        if (((u16) FIELD(var_r28_2, u16 *, 4) == 1) && ((u8) FIELD(var_r28_2, u8 *, 0x30) == var_r20) && ((u32) FIELD(var_r28_2, u32 *, 0x28) != 0U) && ((fn_8008FEBC((u8 *)(var_r28_2 + 6)) != 0) || (fn_80090004((s32)(var_r28_2 + 6), (s32)((u8*)&sp4C)) == 0)) && ((fn_8008FEBC((u8 *)(var_r28_2 + 0x16)) != 0) || (fn_80090004((s32)(var_r28_2 + 0x16), (s32)((u8*)&sp38)) == 0))) {
                            fn_8009D138(var_r23, &sp4C, &sp38, FIELD(var_r28_2, u32 *, 0x28), var_r27_2);
                            var_r19 = 1;
                        }
                        var_r27_2 += 1;
                        var_r28_2 += 0x34;
                        goto loop_75;
                    }
                    if (var_r19 == 1) {
block_77:
                        if (var_r22 == 1) {
                            fn_80093AD4(var_r23);
                        }
                        fn_80081BF8(var_r23);
                        return 0;
                    }
                    if (var_r22 != 1) {
                        sp2C = 4;
                        sp2D = 1;
                        sp30 = var_r24 - arg0;
                        fn_800886D4(&sp2C, arg0, var_r0, arg2);
                    }
                    goto block_82;
                }
block_82:
                if (var_r22 == 1) {
                    fn_80093AD4(var_r23);
                }
                fn_80081BF8(var_r23);
                goto block_85;
            case 0x6:                               /* switch 2 */
                if (fn_80096910(var_r23, &sp48, &sp34) >= 0) {
                    goto block_77;
                }
                goto block_82;
            case 0x11:                              /* switch 2 */
                temp_r3_2 = fn_8009C528(var_r23, &sp48, &sp34, arg2);
                if (temp_r3_2 < 0) {
                    if (temp_r3_2 != -2) {

                    } else {
                        sp2C = 1;
                        sp2D = 4;
                        sp30 = 0;
                        fn_800886D4(&sp2C, arg0, var_r0, arg2);
                    }
                    goto block_82;
                }
                goto block_77;
            }
            break;
        case 0x3C:                                  /* switch 1 */
            if ((s16) (((FIELD(var_r27, u8 *, 1) + 1) * 8) - 2) > var_r28) {
                var_r0_3 = -1;
            } else if (fn_8008BE08(var_r27 + 2, var_r0, (s32)arg0, arg1, arg2) /* TODO: r4..r7 from the asm */ < 0) {
                var_r0_3 = -1;
            } else {
                var_r0_3 = 0;
            }
            if (var_r0_3 >= 0) {
                goto block_44;
            }
            goto block_85;
        }
    } else {
block_85:
        return -1;
    }
}

s32 fn_8008BA90(u8 *arg0, s32 arg1, s16 arg2, s32 arg3) {
    u8 sp4B;
    u8 sp4A;
    u16 sp48;
    s32 sp44;
    s32 sp34;
    s32 sp24;
    s32 sp20;
    s8 sp1D;
    s8 sp1C;
    u8 * sp18;
    s8 sp15;
    s8 sp14;
    s16 temp_r0;
    s16 temp_r30;
    s16 temp_r3_3;
    s16 var_r0;
    s16 var_r27;
    s16 var_r29;
    s32 temp_r0_2;
    s32 var_r21;
    u32 var_r26;
    u8 temp_r3;
    u8 var_r4;
    u8 * temp_r3_2;
    u8 *temp_r3_4;
    u8 * var_r25;
    u8 *var_r28;
    u8 *var_r6;

    var_r25 = 0 /* saved_reg_r25 */;
    var_r26 = 0 /* saved_reg_r26 */;
    temp_r30 = arg2 - 0x28;
    var_r29 = temp_r30;
    var_r28 = (u8 *) (arg1 + 0x28);
    var_r6 = (u8 *) (arg1 + 6);
    var_r27 = 0;
    sp44 = FIELD(arg0, s32 *, 0);
    sp48 = (u16) FIELD(arg0, s32 *, 0);
    sp4B = FIELD(arg0, u8 *, 6);
    sp4A = FIELD(arg0, u8 *, 7);
    var_r4 = FIELD(arg0, u8 *, 6);
loop_17:
    if (var_r29 < 8) {
        if ((sp4A == 0) || (temp_r3 = sp4A - 1, sp4A = temp_r3, ((temp_r3 == 0) != 0))) {
            if ((var_r27 == 0) || (var_r26 == 0)) {
                sp1C = 3;
                sp1D = 0;
                sp20 = 0;
                fn_800886D4(&sp1C, arg1, arg2, arg3);
            }
            return -1;
        }
        temp_r3_2 = fn_8008E714((u8 *)(arg0 + 0x18), (s32)(arg0 + 8));
        if (temp_r3_2 == NULL) {
            if ((var_r27 == 0) || (var_r26 == 0)) {
                sp1C = 1;
                sp1D = 0;
                sp20 = 0;
                fn_800886D4(&sp1C, arg1, arg2, arg3);
            }
            return -1;
        }
        temp_r0 = FIELD(temp_r3_2, s16 *, 2);
        if (temp_r0 != 1) {
            if ((temp_r0 >= 1) && (temp_r0 < 4)) {
                var_r25 = temp_r3_2 + 0x18;
            }
        } else {
            var_r25 = arg0 + 0x18;
        }
        temp_r3_3 = fn_8008D37C(FIELD(temp_r3_2, s16 *, 6));
        if (arg2 > temp_r3_3) {
            if ((var_r27 == 0) || (var_r26 == 0)) {
                sp1C = 2;
                sp1D = 0;
                sp20 = (s32) temp_r3_3;
                fn_800886D4(&sp1C, arg1, arg2, arg3);
            }
            return -1;
        }
        temp_r3_4 = fn_80081C44();
        if (temp_r3_4 == NULL) {
            return -1;
        }
        FIELD(temp_r3_4, s32 *, 4) = 0;
        FIELD(temp_r3_4, s32 *, 8) = (s32) temp_r30;
        FIELD((temp_r3_4 + (FIELD(temp_r3_4, s32 *, 4) * 0xC)), s16 *, 0xC) = temp_r30;
        fn_800818FC(temp_r3_4 + ((FIELD(temp_r3_4, s32 *, 4) * 0xC) + 0x10), arg1 + 0x28, temp_r30);
        FIELD(temp_r3_4, s32 *, 4) = (s32) (FIELD(temp_r3_4, s32 *, 4) + 1);
        fn_80074960(&sp24, arg0 + 8, 0x10);
        fn_80074960(&sp34, arg0 + 0x18, 0x10);
        if ((fn_8008FEA0((u8 *)(var_r25)) == 0) && (fn_8008EB5C((s32)(FIELD(temp_r3_2, s16 *, 6))) != 0)) {
            var_r21 = fn_80090C08(temp_r3_4, var_r25, &sp24, FIELD(temp_r3_2, s16 *, 6));
        } else {
            var_r21 = fn_8008C058((u8 *)(temp_r3_4), (u8 *)((u8*)&sp24), (s32)(FIELD(temp_r3_2, s16 *, 6)), (s32)(0));
        }
        fn_80081BF8(temp_r3_4);
        return var_r21;
    }
    switch ((s32) var_r4) {                         /* irregular */
    case 0:
        if (arg2 != (s32) (var_r29 + 0x28)) {
            sp14 = 4;
            sp15 = 1;
            sp18 = var_r6 - arg1;
            fn_800886D4(&sp14, arg1, arg2, arg3);
            var_r0 = -1;
        } else if ((s16) (((FIELD(var_r28, u8 *, 1) + 1) * 8) - 2) > var_r29) {
            var_r0 = -1;
        } else if (fn_8008BE08(var_r28 + 2, arg1, arg2, arg3, 0 /* arity */) < 0) {
            var_r0 = -1;
        } else {
            var_r0 = 0;
        }
        if (var_r0 < 0) {
            return -1;
        }
        var_r6 = var_r28;
        var_r4 = FIELD(var_r28, u8 *, 0);
        temp_r0_2 = (FIELD(var_r28, u8 *, 1) + 1) * 8;
        var_r29 -= temp_r0_2;
        var_r28 += temp_r0_2;
        goto loop_17;
    case 44:
        var_r27 = 1;
        var_r26 = FIELD(var_r28, u16 *, 2) & 0xFFF8;
        /* fallthrough */
    default:
        var_r29 = 0;
        goto loop_17;
    }
}

s32 fn_8008BE08(u8 *arg0, s16 arg1, s32 arg2, s32 arg3, s32 arg4) {
    u8 * sp1C;
    s8 sp19;
    s8 sp18;
    s16 var_r4;
    s32 temp_r0_2;
    s32 temp_r0_3;
    s32 temp_r0_4;
    u8 temp_r0;
    u8 *var_r28;

    var_r4 = arg1;
    var_r28 = arg0;
loop_20:
    if (var_r4 <= 0) {
        if (var_r4 != 0) {
            return -1;
        }
        return 0;
    }
    temp_r0 = FIELD(var_r28, u8 *, 0);
    switch ((s32) temp_r0) {                        /* switch 1; irregular */
    case 0:                                         /* switch 1 */
        var_r4 -= 1;
        var_r28 += 1;
        goto loop_20;
    case 1:                                         /* switch 1 */
        temp_r0_2 = FIELD(var_r28, u8 *, 1) + 2;
        var_r4 -= temp_r0_2;
        var_r28 += temp_r0_2;
        goto loop_20;
    default:                                        /* switch 1 */
        temp_r0_3 = FIELD(var_r28, u8 *, 0) & 0xC0;
        switch (temp_r0_3) {                        /* switch 2; irregular */
        case 0x0:                                   /* switch 2 */
            temp_r0_4 = FIELD(var_r28, u8 *, 1) + 2;
            var_r4 -= temp_r0_4;
            var_r28 += temp_r0_4;
            goto loop_20;
        case 0xC0:                                  /* switch 2 */
            if (fn_8008FEA0((u8 *)(arg2 + 0x18)) != 0) {
                return -1;
            }
        case 0x80:                                  /* switch 2 */
            sp18 = 4;
            sp19 = 2;
            sp1C = var_r28 - arg2;
            fn_800886D4(&sp18, arg2, arg3, arg4);
        case 0x40:                                  /* switch 2 */
        default:                                    /* switch 2 */
            return -1;
        }
        break;
    }
}

s32 fn_8008BF48(s32 arg0, u8 *arg1, u8 *arg2, u8 *arg3, s8 arg4) {
    s32 sp44;
    s8 sp43;
    u8 sp42;
    s16 sp40;
    s32 sp3C;
    s32 sp2C;
    s32 sp1C;
    u8 * var_r28;
    u8 * temp_r3;
    u8 * var_r30;

    var_r28 = arg3;
    temp_r3 = fn_8008E714((u8 *)(arg1), (s32)(arg2));
    if (temp_r3 == NULL) {
        return -6;
    }
    if ((s16) FIELD(temp_r3, s16 *, 2) == 1) {
        var_r30 = arg1;
    } else {
        var_r30 = temp_r3 + 0x18;
    }
    if (var_r28 == NULL) {
        fn_80074940(&sp44, 0, 0xC);
        var_r28 = (u8*)&sp44;
    }
    sp3C = FIELD(var_r28, s32 *, 4);
    sp40 = (s16) FIELD(var_r28, u8 *, 0);
    sp42 = FIELD(var_r28, u8 *, 8);
    sp43 = arg4;
    fn_80074960(&sp1C, arg2, 0x10);
    fn_80074960(&sp2C, arg1, 0x10);
    if ((fn_8008FEA0((u8 *)(var_r30)) == 0) && (fn_8008EB5C((s32)(FIELD(temp_r3, s16 *, 6))) != 0)) {
        return fn_80090C08(arg0, var_r30, &sp1C, FIELD(temp_r3, s16 *, 6));
    }
    return fn_8008C058((u8 *)(arg0), (u8 *)((u8*)&sp1C), (s32)(FIELD(temp_r3, s16 *, 6)), (s32)(0));
}

s16 fn_8008C058(u8 *arg0, u8 *arg1, s32 arg2, s32 arg3) {
    s16 temp_r3;
    s32 temp_r4;
    u16 temp_r0_2;
    u32 temp_r0;
    u32 temp_r30;
    u8 temp_r0_3;
    u8 *temp_r29;

    temp_r30 = FIELD(arg0, u32 *, 8);
    temp_r29 = lbl_804A22B8 + 0x18;
    if (temp_r30 == 0U) {
        return 0;
    }
    FIELD(lbl_804A22B8, s32 *, 0x18) = 0;
    temp_r0 = FIELD(arg1, u32 *, 0x20);
    if (temp_r0 != 0) {
        FIELD(lbl_804A22B8, s32 *, 0x18) = (s32) (temp_r0 & 0xFFFFF);
    } else {
        FIELD(lbl_804A22B8, s32 *, 0x18) = (s32) FIELD(lbl_804A22B8, s32 *, 0x10);
    }
    temp_r0_2 = FIELD(arg1, u16 *, 0x24);
    if (temp_r0_2 != 0) {
        FIELD(lbl_804A22B8, s32 *, 0x18) = (s16) ((u16) FIELD(lbl_804A22B8, s32 *, 0x18) | (temp_r0_2 & 0xFF0));
    } else {
        FIELD(lbl_804A22B8, s32 *, 0x18) = (s16) ((u16) FIELD(lbl_804A22B8, s32 *, 0x18) | FIELD(lbl_804A22B8, u16 *, 0xC));
    }
    FIELD(lbl_804A22B8, s32 *, 0x18) = 0x60;
    FIELD(temp_r29, s16 *, 4) = (s16) temp_r30;
    FIELD(temp_r29, u8 *, 6) = (u8) FIELD(arg1, u8 *, 0x27);
    temp_r0_3 = FIELD(arg1, u8 *, 0x26);
    if (temp_r0_3 != 0) {
        FIELD(temp_r29, u8 *, 7) = temp_r0_3;
    } else {
        FIELD(temp_r29, u8 *, 7) = (u8) FIELD(lbl_804A22B8, u8 *, 0x14);
    }
    fn_80074960(temp_r29 + 8, arg1, 0x10);
    fn_80074960(temp_r29 + 0x18, arg1 + 0x10, 0x10);
    temp_r3 = fn_8008D0F4(arg1 + 0x10, arg2);
    if (temp_r3 < 0) {
        return temp_r3;
    }
    FIELD(lbl_804A22B8, s32 *, 8) = (s32) (FIELD(lbl_804A22B8, s32 *, 8) + 1);
    if (temp_r30 > (u32) (temp_r3 - 0x28)) {
        return fn_8008C21C(arg0, temp_r29, arg2, arg3, temp_r3 - 0x28);
    }
    FIELD(arg0, u32 *, 8) = (u32) (FIELD(arg0, u32 *, 8) + 0x28);
    FIELD((arg0 + (FIELD(arg0, s32 *, 4) * 0xC)), s16 *, 0xC) = 0x28;
    fn_800818FC(arg0 + ((FIELD(arg0, s32 *, 4) * 0xC) + 0x10), temp_r29, 0x28);
    temp_r4 = FIELD(arg0, s32 *, 4);
    FIELD(arg0, s32 *, 4) = (s32) (temp_r4 + 1);
    if (fn_8008FEA0(arg1 + 0x10) != 0) {
        return fn_8008C768((s32)(arg0), (s32)(arg1 + 0x10), (s16)(arg2));
    }
    return fn_8008C6EC((s32)(arg0), (s32)(arg3), (s16)(arg2));
}

s16 fn_8008C21C(u8 *arg0, u8 *arg1, s32 arg2, s32 arg3, u32 arg4) {
    u32 sp2C;
    s32 sp28;
    s32 sp24;
    s32 sp20;
    u16 sp1E;
    s8 sp1D;
    u8 sp1C;
    s16 temp_r0_2;
    s16 temp_r4;
    s16 var_r26;
    s16 var_r28;
    s16 var_r29;
    s16 var_r5;
    s32 temp_r0_3;
    s32 temp_r4_2;
    s32 var_r27;
    u32 temp_r0;
    u32 temp_r24;
    u32 temp_r3;
    u8 *temp_r20;
    u8 *temp_r5;
    u8 *var_r30;
    u8 *var_r31;
    u8 *var_r3;
    u8 *var_r4;

    var_r3 = arg0;
    temp_r20 = var_r3;
    if (arg4 < 8U) {
        return -6;
    }
    sp1C = FIELD(arg1, u8 *, 6);
    sp1D = 0;
    temp_r24 = (arg4 - 8) & 0xFFF8;
    sp1E = 0;
    var_r27 = 0;
    sp20 = FIELD(lbl_804A22B8, s32 *, 8);
    FIELD(arg1, u8 *, 6) = 0x2CU;
loop_21:
    if ((u32) FIELD(temp_r20, u32 *, 8) != 0U) {
        sp2C = 0;
        sp28 = 0;
        var_r5 = FIELD(temp_r20, s32 *, 4) - 1;
        var_r4 = temp_r20 + (var_r5 * 0xC);
loop_8:
        if (var_r5 >= 0) {
            temp_r0 = sp2C + FIELD(var_r4, s16 *, 0xC);
            if (temp_r0 < temp_r24) {
                sp2C = temp_r0;
                sp28 += 1;
                var_r4 -= 0xC;
                var_r5 -= 1;
                goto loop_8;
            }
            sp2C = temp_r24;
            sp28 += 1;
        }
        var_r29 = sp28 - 1;
        var_r28 = FIELD(temp_r20, s32 *, 4) - 1;
        var_r26 = (s16) sp2C;
        var_r31 = temp_r20 + (var_r28 * 0xC);
        var_r30 = (u8*)&sp24 + (var_r29 * 0xC);
loop_13:
        if ((var_r29 >= 0) && (var_r26 > 0)) {
            fn_80074960(var_r30 + 0x10, var_r31 + 0x10, 8);
            temp_r0_2 = FIELD(var_r31, s16 *, 0xC);
            if (var_r26 < temp_r0_2) {
                *(&sp24 + ((var_r29 * 0xC) + 0xC)) = var_r26;
                FIELD(temp_r20, u32 *, 8) = (u32) (FIELD(temp_r20, u32 *, 8) - var_r26);
                temp_r5 = temp_r20 + (var_r28 * 0xC);
                FIELD(temp_r5, s16 *, 0xC) = (s16) (FIELD(temp_r5, s16 *, 0xC) - var_r26);
                fn_800817EC((BufCursor*)(temp_r5 + 0x10), (u32)(temp_r5));
            } else {
                FIELD(var_r30, s16 *, 0xC) = temp_r0_2;
                var_r30 -= 0xC;
                temp_r4 = FIELD(var_r31, s16 *, 0xC);
                var_r29 -= 1;
                var_r28 -= 1;
                var_r26 -= temp_r4;
                FIELD(temp_r20, u32 *, 8) = (u32) (FIELD(temp_r20, u32 *, 8) - temp_r4);
                FIELD(var_r31, s16 *, 0xC) = 0;
                var_r31 -= 0xC;
                FIELD(temp_r20, s32 *, 4) = (s32) (FIELD(temp_r20, s32 *, 4) - 1);
                goto loop_13;
            }
        }
        sp1E = var_r27 & 0xFFF8;
        if ((u32) FIELD(temp_r20, u32 *, 8) != 0U) {
            sp1E |= 1;
        }
        temp_r3 = sp2C;
        sp2C = temp_r3 + 8;
        var_r27 += (s16) temp_r3;
        *(&sp24 + ((sp28 * 0xC) + 0xC)) = 8;
        fn_800818FC(&sp24 + ((sp28 * 0xC) + 0x10), &sp1C, 8);
        temp_r0_3 = sp28 + 1;
        sp28 = temp_r0_3;
        FIELD(arg1, s16 *, 4) = (s16) sp2C;
        sp2C += 0x28;
        *(&sp24 + ((temp_r0_3 * 0xC) + 0xC)) = 0x28;
        fn_800818FC(&sp24 + ((temp_r0_3 * 0xC) + 0x10), arg1, 0x28);
        temp_r4_2 = sp28;
        sp28 = temp_r4_2 + 1;
        if (fn_8008FEA0(arg1 + 0x18) != 0) {
            var_r3 = (u8 *) (fn_8008C768((s32)((u8*)&sp24), (s32)(arg1 + 0x18), (s16)(arg2)));
        } else {
            var_r3 = (u8 *) (fn_8008C6EC((s32)((u8*)&sp24), (s32)(arg3), (s16)(arg2)));
        }
        if ((s16) var_r3 >= 0) {
            goto loop_21;
        }
    }
    return (s16) var_r3;
}

u16 fn_8008C4F0(s32 arg0, s32 arg1, s8 arg2, u8 *arg3, s16 arg4) {
    s8 sp43;
    s8 sp42;
    s8 sp41;
    s8 sp40;
    s32 sp3C;
    s32 sp2C;
    s32 sp1C;
    s32 temp_r3;
    u16 temp_r31;
    u16 temp_r31_2;
    u32 temp_r3_2;

    fn_80074960((void*)((u8*)&sp1C), (const void*)(arg0), (u32)(0x10));
    fn_80074960((void*)((u8*)&sp2C), (const void*)(arg1), (u32)(0x10));
    sp40 = 0;
    sp41 = 0;
    sp42 = 0;
    sp43 = arg2;
    if (arg4 == 0) {
        sp3C = (s32) (u16) (FIELD(arg3, s32 *, 8) - FIELD(arg3, s16 *, 0xC));
    } else {
        sp3C = (s32) (u16) FIELD(arg3, s32 *, 8);
    }
    temp_r31 = fn_80094760(&sp1C, 0x14);
    temp_r31_2 = temp_r31 + fn_8008150C(arg3, arg4);
    temp_r3_2 = (temp_r31_2 >> 0x10U) + temp_r31_2;
    temp_r3 = temp_r3_2 + (temp_r3_2 >> 0x10U);
    return (u16) ~(temp_r3 | temp_r3);
}

s32 fn_8008C5DC(void) {
    fn_80094C80(fn_8008C7E4, lbl_804A22F8);
    fn_80094C80(fn_8008D098);
    fn_80073344(lbl_804A22F8);
    FIELD(lbl_804A22F8, s16 *, 0) = 0;
    FIELD(lbl_804A22F8, s16 *, 2) = 0;
    FIELD(lbl_804A22F8, s16 *, 4) = 0;
    return 0;
}

s32 fn_8008C63C(void) {
    fn_80073348(lbl_804A22F8);
    fn_80074940(FIELD(lbl_804A22F8, s32 *, 0x18), 0, FIELD(lbl_804A22F8, s16 *, 0) * 0x2A);
    fn_80074940(FIELD(lbl_804A22F8, s32 *, 0x1C), 0, FIELD(lbl_804A22F8, s16 *, 2) * 0x2A);
    fn_80074940(FIELD(lbl_804A22F8, s32 *, 0x20), 0, FIELD(lbl_804A22F8, s16 *, 4) * 0x2C);
    fn_80074940(FIELD(lbl_804A22F8, s32 *, 0x24), 0, FIELD(lbl_804A22F8, s16 *, 0x14) * 0x16);
    fn_80094D08(0x3E8, 1, fn_8008C7E4);
    fn_80094D08(0x3E8, 1, fn_8008D098);
    return 0;
}

s32 fn_8008C6EC(s32 arg0, s32 arg1, s16 arg2) {
    u8 *temp_r3;

    if ((arg2 < 0) || (arg2 >= (s16) FIELD(lbl_804A22F8, s16 *, 2))) {
        return -0x10A;
    }
    temp_r3 = (u8 *) (FIELD(lbl_804A22F8, u8 **, 0x1C) + (arg2 * 0x30));
    if ((s16) FIELD(temp_r3, s16 *, 0) != 1) {
        return -6;
    }
    return fn_80084B30(arg2, FIELD(temp_r3, s16 *, 2), 0, arg1, arg0);
}

s32 fn_8008C768(s32 arg0, s32 arg1, s16 arg2) {
    u8 *temp_r3;

    if ((arg2 < 0) || (arg2 >= (s16) FIELD(lbl_804A22F8, s16 *, 2))) {
        return -0x10A;
    }
    temp_r3 = (u8 *) (FIELD(lbl_804A22F8, u8 **, 0x1C) + (arg2 * 0x30));
    if ((s16) FIELD(temp_r3, s16 *, 0) != 1) {
        return -6;
    }
    return fn_80084B30(arg2, FIELD(temp_r3, s16 *, 2), 2, arg1, arg0);
}

void fn_8008C7E4(void) {
    s16 spC;
    u8 *sp8;
    s16 temp_r0;
    s16 temp_r3;
    s16 temp_r3_2;
    s16 temp_r3_3;
    s16 var_r29;
    s16 var_r30;
    u32 temp_r3_4;
    u32 temp_r3_5;
    u32 temp_r3_6;
    u8 *var_r27;
    u8 *var_r28;

    var_r30 = 0;
    var_r28 = FIELD(lbl_804A22F8, u8 **, 0x1C);
loop_51:
    if (var_r30 < (s16) FIELD(lbl_804A22F8, s16 *, 2)) {
        if (((s16) FIELD(var_r28, s16 *, 0) == 1) && (var_r30 != 0)) {
            if ((s16) FIELD(var_r28, s16 *, 0x16) != 1) {

            } else if ((s16) FIELD(var_r28, s16 *, 0x1E) > 0) {
                temp_r3 = FIELD(var_r28, s16 *, 0x20);
                if (temp_r3 > 0) {
                    FIELD(var_r28, s16 *, 0x20) = (s16) (temp_r3 - 1);
                } else {
                    fn_80090F04(var_r28 + 4, var_r30);
                    FIELD(var_r28, s16 *, 0x1E) = (s16) (FIELD(var_r28, s16 *, 0x1E) - 1);
                    FIELD(var_r28, s16 *, 0x20) = (s16) FIELD(lbl_804A22F8, s16 *, 0xA);
                }
            } else {
                if ((s16) FIELD(var_r28, s16 *, 0x18) == 0) {
                    FIELD(var_r28, s16 *, 0x16) = 4;
                } else {
                    FIELD(var_r28, s16 *, 0x16) = 3;
                }
                sp8 = var_r28 + 4;
                spC = FIELD(var_r28, s16 *, 0x14);
                fn_8008CAB4((s16)(var_r30), (u32)(0), (u8 *)((u8*)&sp8));
            }
            if (((s16) FIELD(var_r28, s16 *, 0x22) > 0) && ((s16) FIELD(var_r28, s16 *, 0x16) != 0)) {
                temp_r3_2 = FIELD(var_r28, s16 *, 0x24);
                if (temp_r3_2 > 0) {
                    FIELD(var_r28, s16 *, 0x24) = (s16) (temp_r3_2 - 1);
                } else {
                    fn_80090FB8(var_r30);
                    FIELD(var_r28, s16 *, 0x22) = (s16) (FIELD(var_r28, s16 *, 0x22) - 1);
                    FIELD(var_r28, s16 *, 0x24) = (s16) FIELD(lbl_804A22F8, s16 *, 0x10);
                }
            }
            var_r27 = FIELD(var_r28, u8 **, 0x2C);
            var_r29 = 0;
loop_48:
            if ((var_r27 != NULL) && (var_r29 < (s16) FIELD(lbl_804A22F8, s16 *, 4))) {
                temp_r0 = FIELD(var_r27, s16 *, 0x14);
                switch (temp_r0) {                  /* irregular */
                case 4:
                case 0:
                    break;
                case 1:
                    if ((s16) FIELD(var_r27, s16 *, 0x1C) > 0) {
                        temp_r3_3 = FIELD(var_r27, s16 *, 0x1E);
                        if (temp_r3_3 > 0) {
                            FIELD(var_r27, s16 *, 0x1E) = (s16) (temp_r3_3 - 1);
                        } else {
                            fn_80090F04(var_r27 + 2, var_r30);
                            FIELD(var_r27, s16 *, 0x1C) = (s16) (FIELD(var_r27, s16 *, 0x1C) - 1);
                            FIELD(var_r27, s16 *, 0x1E) = (s16) FIELD(lbl_804A22F8, s16 *, 0xA);
                        }
                    } else {
                        if ((s16) FIELD(var_r27, s16 *, 0x16) == 0) {
                            FIELD(var_r27, s16 *, 0x14) = 4;
                        } else {
                            FIELD(var_r27, s16 *, 0x14) = 3;
                        }
                        sp8 = var_r27 + 2;
                        spC = FIELD(var_r27, s16 *, 0x12);
                        fn_8008CAB4((s16)(var_r30), (u32)(0), (u8 *)((u8*)&sp8));
                    }
                    break;
                case 3:
                    temp_r3_4 = FIELD(var_r27, u32 *, 0x24);
                    if (((u32) (temp_r3_4 + 0x10000) != -1U) && (temp_r3_4 != 0U)) {
                        FIELD(var_r27, u32 *, 0x24) = (u32) (temp_r3_4 - 1);
                        if ((u32) FIELD(var_r27, u32 *, 0x24) == 0U) {
                            FIELD(var_r27, s16 *, 0x14) = 2;
                        }
                    }
                    temp_r3_5 = FIELD(var_r27, u32 *, 0x20);
                    if (((u32) (temp_r3_5 + 0x10000) != -1U) && (temp_r3_5 != 0U)) {
                        FIELD(var_r27, u32 *, 0x20) = (u32) (temp_r3_5 - 1);
                        if ((u32) FIELD(var_r27, u32 *, 0x20) == 0U) {
                            FIELD(var_r27, s16 *, 0x14) = 0;
                        }
                    }
                    break;
                case 2:
                    temp_r3_6 = FIELD(var_r27, u32 *, 0x20);
                    if (((u32) (temp_r3_6 + 0x10000) != -1U) && (temp_r3_6 != 0U)) {
                        FIELD(var_r27, u32 *, 0x20) = (u32) (temp_r3_6 - 1);
                        if ((u32) FIELD(var_r27, u32 *, 0x20) == 0U) {
                            FIELD(var_r27, s16 *, 0x14) = 0;
                        }
                    }
                    break;
                }
                var_r27 = FIELD(var_r27, u8 **, 0x28);
                var_r29 += 1;
                goto loop_48;
            }
        }
        var_r30 += 1;
        var_r28 += 0x30;
        goto loop_51;
    }
}

s32 fn_8008CAB4(s16 arg0, u32 arg1, u8 *arg2) {
    s32 sp5C;
    s32 sp44;
    s32 sp34;
    s32 sp24;
    s32 sp14;
    s32 *temp_r25_2;
    s32 *temp_r26;
    s32 *temp_r28;
    s32 *temp_r28_2;
    s16 temp_r28_3;
    s16 temp_r3;
    s16 var_r0;
    s16 var_r0_10;
    s16 var_r0_2;
    s16 var_r0_3;
    s16 var_r0_4;
    s16 var_r0_5;
    s16 var_r0_6;
    s16 var_r0_7;
    s16 var_r0_8;
    s16 var_r0_9;
    s16 var_r25;
    s16 var_r27;
    s16 var_r27_2;
    s16 var_r27_3;
    s16 var_r30;
    s16 var_r3;
    s32 temp_r3_10;
    s32 temp_r3_11;
    s32 temp_r3_2;
    s32 temp_r3_3;
    s32 temp_r3_4;
    s32 temp_r3_5;
    s32 temp_r3_6;
    s32 temp_r3_7;
    s32 temp_r3_8;
    s32 temp_r3_9;
    u8 *temp_r25;
    u8 *var_r26;
    u8 *var_r26_2;
    u8 *var_r26_3;
    u8 *var_r28;
    u8 *var_r29;

    if ((arg0 < 0) || (arg0 >= (s16) FIELD(lbl_804A22F8, s16 *, 2))) {
        return -0x10A;
    }
    temp_r25 = (u8 *) (FIELD(lbl_804A22F8, u8 **, 0x1C) + (arg0 * 0x30));
    if ((s16) FIELD(temp_r25, s16 *, 0) != 1) {
        return -2;
    }
    var_r3 = 1;
    if ((u32) FIELD(temp_r25, u32 *, 0x28) != 0U) {
        var_r3 = fn_8009F444(arg0, arg1, arg2);
    }
    switch (arg1) {
    case 0:
        var_r26 = FIELD(lbl_804A22F8, u8 **, 0x18);
        var_r25 = 0;
loop_29:
        if (var_r25 < (s16) FIELD(lbl_804A22F8, s16 *, 0)) {
            if (((s16) FIELD(var_r26, s16 *, 0) == 1) && ((s16) FIELD(var_r26, s16 *, 2) == 0)) {
                temp_r3 = FIELD(var_r26, s16 *, 0x28);
                if (temp_r3 == (s16) FIELD(arg2, s16 *, 4)) {
                    temp_r3_2 = fn_80074920(var_r26 + 0x18, FIELD(arg2, s32 **, 0), 0x10);
                    if (temp_r3_2 < 0) {
                        var_r0 = -1;
                    } else if (temp_r3_2 > 0) {
                        var_r0 = 1;
                    } else {
                        var_r0 = 0;
                    }
                    if (var_r0 == 0) {
                        FIELD(var_r26, s16 *, 2) = 1;
                    }
                } else if (temp_r3 == 0x80) {
                    temp_r3_3 = fn_80074920(var_r26 + 8, FIELD(arg2, s32 **, 0), 0x10);
                    if (temp_r3_3 < 0) {
                        var_r0_2 = -1;
                    } else if (temp_r3_3 > 0) {
                        var_r0_2 = 1;
                    } else {
                        var_r0_2 = 0;
                    }
                    if (var_r0_2 == 0) {
                        FIELD(var_r26, s16 *, 2) = 1;
                    }
                }
            }
            var_r25 += 1;
            var_r26 += 0x2A;
            goto loop_29;
        }
        break;
    case 1:
        if ((s16) FIELD(temp_r25, s16 *, 0x20) > 0) {
            FIELD(temp_r25, s16 *, 0x20) = 0;
        }
        break;
    case 2:
        if (var_r3 == 1) {
            fn_8008DAC8(arg2, arg0);
        }
        break;
    case 3:
        FIELD(lbl_804A22B8, u8 *, 0x14) = (u8) FIELD(arg2, s16 *, 4);
        break;
    case 4:
        FIELD(temp_r25, s16 *, 0x26) = (s16) (s32) FIELD(arg2, s16 *, 4);
        break;
    case 5:
        if (var_r3 == 1) {
            fn_80074940(&sp5C, 0, 0x10);
            fn_8008E92C((s32)((u8*)&sp5C), (s16)(0), (u8 *)(FIELD(arg2, s32 **, 0)), (s16)(arg0), (s16)(2), (s16)(4));
        }
        break;
    case 6:
        if (var_r3 == 1) {
            fn_80074940(&sp5C, 0, 0x10);
            temp_r28 = FIELD(arg2, s32 **, 0);
            fn_80090048((u8 *)((u8*)&sp44), (s16)(0), (u8 *)((u8*)&sp5C));
            var_r30 = FIELD(lbl_804A22F8, s16 *, 0);
            var_r29 = FIELD(lbl_804A22F8, u8 **, 0x18);
loop_57:
            if (var_r30 <= 0) {

            } else if (((s16) FIELD(var_r29, s16 *, 0) == 1) && ((s16) FIELD(var_r29, s16 *, 0x28) == 0)) {
                temp_r3_4 = fn_80074920(var_r29 + 8, &sp44, 0x10);
                if (temp_r3_4 < 0) {
                    var_r0_3 = -1;
                } else if (temp_r3_4 > 0) {
                    var_r0_3 = 1;
                } else {
                    var_r0_3 = 0;
                }
                if (var_r0_3 == 0) {
                    temp_r3_5 = fn_80074920(var_r29 + 0x18, temp_r28, 0x10);
                    if (temp_r3_5 < 0) {
                        var_r0_4 = -1;
                    } else if (temp_r3_5 > 0) {
                        var_r0_4 = 1;
                    } else {
                        var_r0_4 = 0;
                    }
                    if (var_r0_4 == 0) {
                        FIELD(var_r29, s16 *, 0) = 0;
                    } else {
                        goto block_56;
                    }
                } else {
                    goto block_56;
                }
            } else {
block_56:
                var_r30 -= 1;
                var_r29 += 0x2A;
                goto loop_57;
            }
        }
        break;
    case 7:
        if (var_r3 == 1) {
            fn_80074940(&sp5C, 0, 0x10);
            temp_r26 = FIELD(arg2, s32 **, 0);
            fn_80090048((u8 *)((u8*)&sp34), (s16)(0), (u8 *)((u8*)&sp5C));
            var_r27 = FIELD(lbl_804A22F8, s16 *, 0);
            var_r28 = FIELD(lbl_804A22F8, u8 **, 0x18);
loop_77:
            if (var_r27 > 0) {
                if (((s16) FIELD(var_r28, s16 *, 0) == 1) && ((s16) FIELD(var_r28, s16 *, 0x28) == 0)) {
                    temp_r3_6 = fn_80074920(var_r28 + 8, &sp34, 0x10);
                    if (temp_r3_6 < 0) {
                        var_r0_5 = -1;
                    } else if (temp_r3_6 > 0) {
                        var_r0_5 = 1;
                    } else {
                        var_r0_5 = 0;
                    }
                    if (var_r0_5 == 0) {
                        temp_r3_7 = fn_80074920(var_r28 + 0x18, temp_r26, 0x10);
                        if (temp_r3_7 < 0) {
                            var_r0_6 = -1;
                        } else if (temp_r3_7 > 0) {
                            var_r0_6 = 1;
                        } else {
                            var_r0_6 = 0;
                        }
                        if (var_r0_6 == 0) {
                            FIELD(var_r28, s16 *, 0) = 0;
                        } else {
                            goto block_76;
                        }
                    } else {
                        goto block_76;
                    }
                } else {
block_76:
                    var_r27 -= 1;
                    var_r28 += 0x2A;
                    goto loop_77;
                }
            }
            fn_8008E92C((s32)((u8*)&sp5C), (s16)(0), (u8 *)((s32 *) FIELD(arg2, s16 *, 4)), (s16)(arg0), (s16)(2), (s16)(4));
        }
        break;
    case 9:
        if (var_r3 == 1) {
            fn_80074940(&sp5C, 0, 0x10);
            temp_r28_2 = FIELD(arg2, s32 **, 0);
            fn_80090048((u8 *)((u8*)&sp24), (s16)(0), (u8 *)((u8*)&sp5C));
            var_r27_2 = FIELD(lbl_804A22F8, s16 *, 0);
            var_r26_2 = FIELD(lbl_804A22F8, u8 **, 0x18);
loop_97:
            if (var_r27_2 <= 0) {

            } else if (((s16) FIELD(var_r26_2, s16 *, 0) == 1) && ((s16) FIELD(var_r26_2, s16 *, 0x28) == 0)) {
                temp_r3_8 = fn_80074920(var_r26_2 + 8, &sp24, 0x10);
                if (temp_r3_8 < 0) {
                    var_r0_7 = -1;
                } else if (temp_r3_8 > 0) {
                    var_r0_7 = 1;
                } else {
                    var_r0_7 = 0;
                }
                if (var_r0_7 == 0) {
                    temp_r3_9 = fn_80074920(var_r26_2 + 0x18, temp_r28_2, 0x10);
                    if (temp_r3_9 < 0) {
                        var_r0_8 = -1;
                    } else if (temp_r3_9 > 0) {
                        var_r0_8 = 1;
                    } else {
                        var_r0_8 = 0;
                    }
                    if (var_r0_8 == 0) {
                        FIELD(var_r26_2, s16 *, 0) = 0;
                    } else {
                        goto block_96;
                    }
                } else {
                    goto block_96;
                }
            } else {
block_96:
                var_r27_2 -= 1;
                var_r26_2 += 0x2A;
                goto loop_97;
            }
        }
        break;
    case 10:
        if (var_r3 == 1) {
            temp_r28_3 = FIELD(arg2, s16 *, 4);
            temp_r25_2 = FIELD(arg2, s32 **, 8);
            fn_80090048((u8 *)((u8*)&sp14), (s16)(temp_r28_3), (u8 *)(FIELD(arg2, s32 **, 0)));
            var_r27_3 = FIELD(lbl_804A22F8, s16 *, 0);
            var_r26_3 = FIELD(lbl_804A22F8, u8 **, 0x18);
loop_117:
            if (var_r27_3 > 0) {
                if (((s16) FIELD(var_r26_3, s16 *, 0) == 1) && ((s16) FIELD(var_r26_3, s16 *, 0x28) == temp_r28_3)) {
                    temp_r3_10 = fn_80074920(var_r26_3 + 8, &sp14, 0x10);
                    if (temp_r3_10 < 0) {
                        var_r0_9 = -1;
                    } else if (temp_r3_10 > 0) {
                        var_r0_9 = 1;
                    } else {
                        var_r0_9 = 0;
                    }
                    if (var_r0_9 == 0) {
                        temp_r3_11 = fn_80074920(var_r26_3 + 0x18, temp_r25_2, 0x10);
                        if (temp_r3_11 < 0) {
                            var_r0_10 = -1;
                        } else if (temp_r3_11 > 0) {
                            var_r0_10 = 1;
                        } else {
                            var_r0_10 = 0;
                        }
                        if (var_r0_10 == 0) {
                            FIELD(var_r26_3, s16 *, 0) = 0;
                        } else {
                            goto block_116;
                        }
                    } else {
                        goto block_116;
                    }
                } else {
block_116:
                    var_r27_3 -= 1;
                    var_r26_3 += 0x2A;
                    goto loop_117;
                }
            }
            fn_8008E92C((s32)(FIELD(arg2, s32 **, 0)), (s16)(0x80), (u8 *)(FIELD(arg2, s32 **, 0xC)), (s16)(arg0), (s16)(3), (s16)(4));
        }
        break;
    }
    return 0;
}

/* a 0x16-byte entry of the table at lbl_804A22F8 + 0x24 */
typedef struct AgeEntry {
    /* 0x00 */ s16 mState;
    /* 0x02 */ u8 unk2[0x12];
    /* 0x14 */ s16 mTimer;
} AgeEntry;

/* the state at lbl_804A22F8 (only the fields named so far) */
typedef struct NdState {
    /* 0x00 */ u8 unk0[0x14];
    /* 0x14 */ s16 mAgeCount;
    /* 0x16 */ u8 unk16[0xE];
    /* 0x24 */ AgeEntry* mAges;
} NdState;
#define gNdState (*(NdState*)lbl_804A22F8)

void fn_8008D098(void) {
    s16 i;
    AgeEntry* e = gNdState.mAges;

    for (i = 0; i < gNdState.mAgeCount; i++, e++) {
        if (e->mState == 1) {
            if (e->mTimer > 0) {
                e->mTimer--;
            } else {
                e->mState = 0;
            }
        }
    }
}

s16 fn_8008D0F4(u8 *arg0, s16 arg1) {
    s16 temp_r3_3;
    s16 var_r0;
    s16 var_r0_2;
    s16 var_r26;
    s32 temp_r3_2;
    u8 temp_r3;
    u8 *temp_r30;
    u8 *var_r25;
    u8 *var_r28;
    u8 *var_r29;

    var_r29 = NULL;
    var_r28 = NULL;
    temp_r30 = (u8 *) (FIELD(lbl_804A22F8, u8 **, 0x1C) + (arg1 * 0x30));
    if ((u8) FIELD(arg0, u8 *, 0) != 0xFE) {
        var_r0 = 0;
    } else {
        temp_r3 = FIELD(arg0, u8 *, 1);
        if (!(temp_r3 & 0x80) || (temp_r3 & 0x40)) {
            var_r0 = 0;
        } else {
            var_r0 = 1;
        }
    }
    if (var_r0 != 0) {
        return FIELD(temp_r30, s16 *, 0x26);
    }
    var_r25 = FIELD(lbl_804A22F8, u8 **, 0x24);
    var_r26 = 0;
loop_28:
    if (var_r26 >= (s16) FIELD(lbl_804A22F8, s16 *, 0x14)) {
        if (var_r29 == NULL) {
            var_r29 = var_r28;
        }
        if ((s16) FIELD(temp_r30, s16 *, 0x26) < 0x28) {
            return -6;
        }
        FIELD(var_r29, s16 *, 0) = 1;
        FIELD(var_r29, s16 *, 0x14) = (s16) FIELD(lbl_804A22F8, s16 *, 0x16);
        fn_80074960(var_r29 + 2, arg0, 0x10);
        FIELD(var_r29, s16 *, 0x12) = (s16) FIELD(temp_r30, s16 *, 0x26);
        return FIELD(var_r29, s16 *, 0x12);
    }
    if ((s16) FIELD(var_r25, s16 *, 0) != 1) {
        if (var_r29 == NULL) {
            var_r29 = var_r25;
        }
        goto block_27;
    }
    temp_r3_2 = fn_80074920(var_r25 + 2, arg0, 0x10);
    if (temp_r3_2 < 0) {
        var_r0_2 = -1;
    } else if (temp_r3_2 > 0) {
        var_r0_2 = 1;
    } else {
        var_r0_2 = 0;
    }
    if (var_r0_2 == 0) {
        temp_r3_3 = FIELD(temp_r30, s16 *, 0x26);
        if ((s16) FIELD(var_r25, s16 *, 0x12) > temp_r3_3) {
            if (temp_r3_3 < 0x28) {
                return -6;
            }
            FIELD(var_r25, s16 *, 0x12) = temp_r3_3;
            goto block_22;
        }
block_22:
        FIELD(var_r25, s16 *, 0x14) = (s16) FIELD(lbl_804A22F8, s16 *, 0x16);
        return FIELD(var_r25, s16 *, 0x12);
    }
    if (var_r28 == NULL) {
        var_r28 = var_r25;
    } else if ((s16) FIELD(var_r25, s16 *, 0x14) < (s16) FIELD(var_r28, s16 *, 0x14)) {
        var_r28 = var_r25;
    }
block_27:
    var_r26 += 1;
    var_r25 += 0x16;
    goto loop_28;
}

s32 fn_8008D29C(s32 arg0, s16 arg1) {
    s16 var_r0;
    s16 var_r30;
    s32 temp_r3;
    u8 *var_r29;

    if (arg1 < 0x28) {
        return -1;
    }
    var_r29 = FIELD(lbl_804A22F8, u8 **, 0x24);
    var_r30 = 0;
loop_15:
    if (var_r30 >= (s16) FIELD(lbl_804A22F8, s16 *, 0x14)) {
        return -1;
    }
    if ((s16) FIELD(var_r29, s16 *, 0) == 1) {
        temp_r3 = fn_80074920(var_r29 + 2, arg0, 0x10);
        if (temp_r3 < 0) {
            var_r0 = -1;
        } else if (temp_r3 > 0) {
            var_r0 = 1;
        } else {
            var_r0 = 0;
        }
        if (var_r0 == 0) {
            if ((arg1 >= 0x500) && (arg1 < (s16) FIELD(var_r29, s16 *, 0x12))) {
                FIELD(var_r29, s16 *, 0x12) = arg1;
            }
            FIELD(var_r29, s16 *, 0x14) = (s16) FIELD(lbl_804A22F8, s16 *, 0x16);
            return 0;
        }
        goto block_14;
    }
block_14:
    var_r30 += 1;
    var_r29 += 0x16;
    goto loop_15;
}

s16 fn_8008D37C(s16 arg0) {
    u8 *temp_r3;

    if ((arg0 < 0) || (arg0 >= (s16) FIELD(lbl_804A22F8, s16 *, 2))) {
        return -0x10A;
    }
    temp_r3 = (u8 *) (FIELD(lbl_804A22F8, u8 **, 0x1C) + (arg0 * 0x30));
    if ((s16) FIELD(temp_r3, s16 *, 0) != 1) {
        return -2;
    }
    return FIELD(temp_r3, s16 *, 0x26);
}

s32 fn_8008D3CC(s32 arg0, s32 arg1, s16 arg2) {
    s16 temp_r26;
    s32 temp_r3;
    s32 temp_r3_2;
    s16 var_r25;
    s32 var_r29;
    u8 *temp_r25;
    u8 *var_r24;
    u8 *var_r30;

    var_r30 = NULL;
    var_r29 = 0;
    if ((arg2 < 0) || (arg2 >= (s16) FIELD(lbl_804A22F8, s16 *, 2))) {
        return -6;
    }
    temp_r25 = (u8 *) (FIELD(lbl_804A22F8, u8 **, 0x1C) + (arg2 * 0x30));
    temp_r26 = fn_8008F86C((u8 *)arg1);
    if ((s16) FIELD(temp_r25, s16 *, 0) == 1) {
        if ((s16) FIELD(temp_r25, s16 *, 0x1C) == temp_r26) {
            temp_r3 = fn_8008F6C8((u8 *)(temp_r25 + 4), (u8 *)(arg1));
            if (temp_r3 > 0) {
                var_r29 = temp_r3;
                var_r30 = temp_r25 + 4;
            }
        } else {
            var_r29 = 0;
            var_r30 = temp_r25 + 4;
        }
        var_r24 = FIELD(temp_r25, u8 **, 0x2C);
        var_r25 = 0;
loop_13:
        if ((var_r24 != NULL) && (var_r25 < (s16) FIELD(lbl_804A22F8, s16 *, 4))) {
            if ((s16) FIELD(var_r24, s16 *, 0x1A) == temp_r26) {
                temp_r3_2 = fn_8008F6C8((u8 *)(var_r24 + 2), (u8 *)(arg1));
                if (temp_r3_2 > var_r29) {
                    var_r29 = temp_r3_2;
                    var_r30 = var_r24 + 2;
                }
            }
            var_r24 = FIELD(var_r24, u8 **, 0x28);
            var_r25 += 1;
            goto loop_13;
        }
    }
    if (var_r30 == NULL) {
        return -6;
    }
    fn_80074960((void*)(arg0), (const void*)(var_r30), (u32)(0x10));
    return 0;
}

s32 fn_8008D508(s16 arg0, s32 arg1, s16 arg2, s32 arg3) {
    s32 sp38;
    s16 sp36;
    s16 sp34;
    s32 sp24;
    s32 sp20;
    s32 sp18;
    s16 temp_r5;
    s16 var_r24;
    s16 var_r29;
    s32 var_r28;
    u8 *temp_r27;
    u8 *var_r26;

    if ((arg0 < 0) || (arg0 >= (s16) FIELD(lbl_804A22F8, s16 *, 2))) {
        return -0x10A;
    }
    temp_r27 = (u8 *) (FIELD(lbl_804A22F8, u8 **, 0x1C) + (arg0 * 0x30));
    if ((s16) FIELD(temp_r27, s16 *, 0) != 1) {
        return -2;
    }
    if ((u32) arg2 < 0x1CU) {
        return -2;
    }
    sp20 = 6;
    fn_80074960(&sp24, temp_r27 + 4, 0x10);
    sp34 = FIELD(temp_r27, s16 *, 0x14);
    sp36 = FIELD(temp_r27, s16 *, 0x1A);
    sp38 = FIELD(temp_r27, s32 *, 0x28);
    fn_800818FC(&sp18, &sp20);
    fn_8008190C((BufCursor*)(arg1), (BufCursor*)((u8*)&sp18), (u32)(0x1C));
    fn_800817EC((BufCursor*)(arg1), (u32)(0x1C));
    var_r26 = FIELD(temp_r27, u8 **, 0x2C);
    var_r28 = 1;
    var_r29 = 0;
    var_r24 = arg2 - 0x1C;
loop_9:
    if (((u32) var_r24 >= 0x1CU) && (var_r26 != NULL) && (var_r29 < (s16) FIELD(lbl_804A22F8, s16 *, 4))) {
        sp20 = 6;
        fn_80074960(&sp24, var_r26 + 2, 0x10);
        sp34 = FIELD(var_r26, s16 *, 0x12);
        temp_r5 = FIELD(var_r26, s16 *, 0x18);
        sp36 = temp_r5;
        sp38 = 0;
        fn_800818FC(&sp18, &sp20, temp_r5);
        fn_8008190C((BufCursor*)(arg1), (BufCursor*)((u8*)&sp18), (u32)(0x1C));
        fn_800817EC((BufCursor*)(arg1), (u32)(0x1C));
        var_r26 = FIELD(var_r26, u8 **, 0x28);
        var_r28 += 1;
        var_r29 += 1;
        var_r24 -= 0x1C;
        goto loop_9;
    }
    if (fn_80084E84(arg0, FIELD(temp_r27, s16 *, 2)) <= 6) {
        fn_80084E00(arg0, FIELD(temp_r27, s16 *, 2), arg3);
    }
    return var_r28;
}

s32 fn_8008D6C0(s16 arg0) {
    s32 sp3C;
    s32 sp2C;
    s32 sp1C;
    s32 spC;
    s16 var_r0;
    s16 var_r0_2;
    s16 var_r0_3;
    s16 var_r0_4;
    s16 var_r0_5;
    s16 var_r0_6;
    s16 var_r23;
    s16 var_r24_2;
    s16 var_r28;
    s16 var_r6;
    s32 temp_r3;
    s32 temp_r3_2;
    s32 temp_r3_3;
    s32 temp_r3_4;
    u8 *temp_r23;
    u8 *temp_r27;
    u8 *var_r23_2;
    u8 *var_r24;
    u8 *var_r26;
    u8 *var_r5;

    if ((arg0 < 0) || (arg0 >= (s16) FIELD(lbl_804A22F8, s16 *, 2))) {
        return -0x10A;
    }
    temp_r27 = FIELD(lbl_804A22F8, u8 **, 0x1C) + (arg0 * 0x30);
    if ((s16) FIELD(temp_r27, s16 *, 0) != 1) {
        return 0;
    }
    var_r26 = FIELD(temp_r27, u8 **, 0x2C);
    var_r28 = 0;
loop_32:
    if ((var_r26 != NULL) && (var_r28 < (s16) FIELD(lbl_804A22F8, s16 *, 4))) {
        if (fn_800852A8(arg0) == 0) {
            if ((s16) FIELD(lbl_804A22F8, s16 *, 2) <= 0) {
                var_r0 = 0;
            } else if ((s16) *FIELD(lbl_804A22F8, s16 **, 0x1C) != 1) {
                var_r0 = 0;
            } else {
                fn_80074960(&sp3C, FIELD(lbl_804A22F8, s16 **, 0x1C) + 4, 0x10);
                var_r0 = 1;
            }
            if (var_r0 != 0) {
                fn_80090048((u8 *)((u8*)&sp1C), (s16)(0x80), (u8 *)(var_r26 + 2));
                var_r23 = FIELD(lbl_804A22F8, s16 *, 0);
                var_r24 = FIELD(lbl_804A22F8, u8 **, 0x18);
loop_30:
                if (var_r23 > 0) {
                    if (((s16) FIELD(var_r24, s16 *, 0) == 1) && ((s16) FIELD(var_r24, s16 *, 0x28) == 0x80)) {
                        temp_r3 = fn_80074920(var_r24 + 8, &sp1C, 0x10);
                        if (temp_r3 < 0) {
                            var_r0_2 = -1;
                        } else if (temp_r3 > 0) {
                            var_r0_2 = 1;
                        } else {
                            var_r0_2 = 0;
                        }
                        if (var_r0_2 == 0) {
                            temp_r3_2 = fn_80074920(var_r24 + 0x18, &sp3C, 0x10);
                            if (temp_r3_2 < 0) {
                                var_r0_3 = -1;
                            } else if (temp_r3_2 > 0) {
                                var_r0_3 = 1;
                            } else {
                                var_r0_3 = 0;
                            }
                            if (var_r0_3 == 0) {
                                FIELD(var_r24, s16 *, 0) = 0;
                            } else {
                                goto block_29;
                            }
                        } else {
                            goto block_29;
                        }
                    } else {
block_29:
                        var_r23 -= 1;
                        var_r24 += 0x2A;
                        goto loop_30;
                    }
                }
            }
        }
        fn_80084D64(arg0, FIELD(temp_r27, s16 *, 2), 2, var_r26 + 2);
        fn_8008FC14((u8 *)((u8*)&sp2C), (u8 *)(var_r26 + 2));
        fn_80084CC8(arg0, FIELD(temp_r27, s16 *, 2), 2, &sp2C);
        temp_r23 = FIELD(var_r26, u8 **, 0x28);
        FIELD(var_r26, s16 *, 0) = 0;
        fn_80074940(var_r26 + 2, 0, 0x10);
        FIELD(var_r26, s16 *, 0x12) = 0;
        var_r28 += 1;
        FIELD(var_r26, u8 **, 0x28) = NULL;
        var_r26 = temp_r23;
        goto loop_32;
    }
    if (fn_800852A8(arg0) == 0) {
        if ((s16) FIELD(lbl_804A22F8, s16 *, 2) <= 0) {
            var_r0_4 = 0;
        } else if ((s16) *FIELD(lbl_804A22F8, s16 **, 0x1C) != 1) {
            var_r0_4 = 0;
        } else {
            fn_80074960(&sp3C, FIELD(lbl_804A22F8, s16 **, 0x1C) + 4, 0x10);
            var_r0_4 = 1;
        }
        if (var_r0_4 != 0) {
            fn_80090048((u8 *)((u8*)&spC), (s16)(0x80), (u8 *)(temp_r27 + 4));
            var_r24_2 = FIELD(lbl_804A22F8, s16 *, 0);
            var_r23_2 = FIELD(lbl_804A22F8, u8 **, 0x18);
loop_58:
            if (var_r24_2 > 0) {
                if (((s16) FIELD(var_r23_2, s16 *, 0) == 1) && ((s16) FIELD(var_r23_2, s16 *, 0x28) == 0x80)) {
                    temp_r3_3 = fn_80074920(var_r23_2 + 8, &spC, 0x10);
                    if (temp_r3_3 < 0) {
                        var_r0_5 = -1;
                    } else if (temp_r3_3 > 0) {
                        var_r0_5 = 1;
                    } else {
                        var_r0_5 = 0;
                    }
                    if (var_r0_5 == 0) {
                        temp_r3_4 = fn_80074920(var_r23_2 + 0x18, &sp3C, 0x10);
                        if (temp_r3_4 < 0) {
                            var_r0_6 = -1;
                        } else if (temp_r3_4 > 0) {
                            var_r0_6 = 1;
                        } else {
                            var_r0_6 = 0;
                        }
                        if (var_r0_6 == 0) {
                            FIELD(var_r23_2, s16 *, 0) = 0;
                        } else {
                            goto block_57;
                        }
                    } else {
                        goto block_57;
                    }
                } else {
block_57:
                    var_r24_2 -= 1;
                    var_r23_2 += 0x2A;
                    goto loop_58;
                }
            }
        }
    }
    var_r6 = FIELD(lbl_804A22F8, s16 *, 0);
    var_r5 = FIELD(lbl_804A22F8, u8 **, 0x18);
loop_64:
    if (var_r6 > 0) {
        if (((s16) FIELD(var_r5, s16 *, 0) == 1) && ((s16) FIELD(var_r5, s16 *, 6) == arg0)) {
            FIELD(var_r5, s16 *, 0) = 0;
        }
        var_r6 -= 1;
        var_r5 += 0x2A;
        goto loop_64;
    }
    fn_8008FC14((u8 *)((u8*)&sp2C), (u8 *)(temp_r27 + 4));
    fn_80084CC8(arg0, FIELD(temp_r27, s16 *, 2), 2, &sp2C);
    fn_8008FCCC((u8 *)((u8*)&sp2C), (s8)(2));
    fn_80084CC8(arg0, FIELD(temp_r27, s16 *, 2), 2, &sp2C);
    fn_8008FCCC((u8 *)((u8*)&sp2C), (s8)(1));
    fn_80084CC8(arg0, FIELD(temp_r27, s16 *, 2), 2, &sp2C);
    fn_80085010(arg0, FIELD(temp_r27, s16 *, 2));
    FIELD(temp_r27, s16 *, 0) = 0;
    FIELD(temp_r27, s16 *, 2) = 0;
    FIELD(temp_r27, s16 *, 0x26) = 0;
    fn_80074940(temp_r27 + 4, 0, 0x10);
    FIELD(temp_r27, s16 *, 0x14) = 0;
    FIELD(temp_r27, u8 **, 0x2C) = NULL;
    FIELD(temp_r27, s32 *, 0x28) = 0;
    return 0;
}

s16 fn_8008DAC8(u8 *arg0, s16 arg1) {
    s32 sp5C;
    s32 sp54;
    s32 sp44;
    s32 sp34;
    s32 sp20;
    s32 sp10;
    s32 *temp_r20;
    s32 var_r21_2;
    s16 temp_r0_2;
    s16 temp_r21;
    s16 temp_r23;
    s16 temp_r3;
    s16 var_r0;
    s16 var_r0_2;
    s16 var_r0_3;
    s16 var_r0_4;
    s16 var_r0_5;
    s16 var_r0_6;
    s16 var_r0_7;
    s16 var_r21;
    s16 var_r21_3;
    s16 var_r21_4;
    s16 var_r22;
    s16 var_r22_2;
    s16 var_r4;
    s16 var_r4_2;
    s32 temp_r0;
    s32 temp_r3_2;
    s32 temp_r3_3;
    s32 temp_r3_6;
    s32 temp_r3_7;
    s32 temp_r3_8;
    s32 temp_r3_9;
    s32 temp_r4;
    u32 temp_r0_4;
    u32 temp_r3_4;
    u8 *temp_r6;
    u8 *temp_r0_3;
    u8 *temp_r0_5;
    u8 *temp_r0_6;
    u8 *temp_r30;
    u8 *temp_r3_5;
    u8 *var_r20;
    u8 *var_r20_2;
    u8 *var_r25;
    u8 *var_r29;
    u8 *var_r31;

    var_r29 = 0 /* saved_reg_r29 */;
    if ((arg1 <= 0) || (arg1 >= (s16) FIELD(lbl_804A22F8, s16 *, 2))) {
        return -0x10A;
    }
    temp_r30 = FIELD(lbl_804A22F8, u8 **, 0x1C) + (arg1 * 0x30);
    if ((s16) FIELD(temp_r30, s16 *, 0) != 1) {
        return -2;
    }
    fn_80074940(&sp54, 0, 8);
    temp_r3 = fn_8008510C(arg1, &sp5C);
    if (temp_r3 < 0) {
        return temp_r3;
    }
    temp_r21 = FIELD(arg0, s16 *, 4);
    temp_r20 = FIELD(arg0, s32 **, 0);
    if (temp_r21 > 0) {
        temp_r0 = temp_r21 / 8;
        fn_80074960(&sp54, temp_r20, (s16) temp_r0);
        temp_r0_2 = FIELD(arg0, s16 *, 4) % 8;
        if (temp_r0_2 != 0) {
            temp_r6 = (u8*)&sp54 + (s16) temp_r0;
            temp_r4 = 0xFF >> temp_r0_2;
            *temp_r6 = ((u8) temp_r4 & *temp_r6) | (*(temp_r20 + (s16) temp_r0) & ~(u8) temp_r4);
        }
    }
    temp_r3_2 = fn_80074920(&sp54, temp_r30 + 4, 0x10);
    if (temp_r3_2 < 0) {
        var_r0 = -1;
    } else if (temp_r3_2 > 0) {
        var_r0 = 1;
    } else {
        var_r0 = 0;
    }
    if (var_r0 == 0) {
        return 0;
    }
    temp_r0_3 = FIELD(temp_r30, u8 **, 0x2C);
    if (temp_r0_3 != NULL) {
        var_r25 = temp_r0_3;
        var_r21 = 0;
        var_r22_2 = 0;
loop_36:
        if ((var_r25 != NULL) && (var_r22_2 < (s16) FIELD(lbl_804A22F8, s16 *, 4))) {
            if ((s16) FIELD(var_r25, s16 *, 0x16) == 0) {
                temp_r3_3 = fn_80074920(&sp54, var_r25 + 2, 0x10);
                if (temp_r3_3 < 0) {
                    var_r0_2 = -1;
                } else if (temp_r3_3 > 0) {
                    var_r0_2 = 1;
                } else {
                    var_r0_2 = 0;
                }
                if (var_r0_2 == 0) {
                    var_r21 = 1;
                }
            } else if (((s16) FIELD(arg0, s16 *, 4) == (s16) FIELD(var_r25, s16 *, 0x12)) && (fn_800903A8(FIELD(arg0, u8 **, 0), var_r25 + 2, FIELD(arg0, s16 *, 4)) == 0)) {
                temp_r0_4 = FIELD(arg0, u32 *, 0xC);
                var_r21 = 1;
                if ((temp_r0_4 > 0x1C20U) || (temp_r3_4 = FIELD(var_r25, u32 *, 0x20), ((temp_r0_4 > temp_r3_4) != 0))) {
                    FIELD(var_r25, u32 *, 0x20) = temp_r0_4;
                    FIELD(var_r25, s32 *, 0x24) = (s32) FIELD(arg0, s32 *, 8);
                } else if ((temp_r3_4 > 0x1C20U) || (temp_r0_4 > temp_r3_4)) {
                    FIELD(var_r25, u32 *, 0x20) = 0x1C20U;
                }
            }
            var_r25 = FIELD(var_r25, u8 **, 0x28);
            var_r22_2 += 1;
            goto loop_36;
        }
        if (var_r21 != 0) {
            return 0;
        }
        goto block_40;
    }
block_40:
    var_r31 = FIELD(lbl_804A22F8, u8 **, 0x20);
    var_r4 = 0;
loop_44:
    if (var_r4 < (s16) FIELD(lbl_804A22F8, s16 *, 4)) {
        if ((s16) FIELD(var_r31, s16 *, 0) == 0) {
            FIELD(var_r31, s16 *, 0) = 1;
        } else {
            var_r4 += 1;
            var_r31 += 0x2C;
            goto loop_44;
        }
    }
    if (var_r4 >= (s16) FIELD(lbl_804A22F8, s16 *, 4)) {
        return -0x10A;
    }
    var_r22 = fn_80084D64(arg1, FIELD(temp_r30, s16 *, 2), 1, &sp54);
    if (var_r22 < 0) {
        FIELD(var_r31, s16 *, 0) = 0;
        return var_r22;
    }
    fn_80074960(var_r31 + 2, &sp54, 0x10);
    FIELD(var_r31, s16 *, 0x12) = (s16) FIELD(arg0, s16 *, 4);
    FIELD(var_r31, s16 *, 0x16) = 1;
    FIELD(var_r31, s16 *, 0x18) = 0;
    FIELD(var_r31, s16 *, 0x1A) = fn_8008F86C((u8 *)((u8*)&sp54));
    if (fn_80085248(arg1) != 0) {
        FIELD(var_r31, s16 *, 0x14) = 1;
        var_r21_2 = 0;
        FIELD(var_r31, s16 *, 0x1C) = (s16) FIELD(lbl_804A22F8, s16 *, 8);
        FIELD(var_r31, s16 *, 0x1E) = (s16) FIELD(lbl_804A22F8, s16 *, 6);
    } else {
        FIELD(var_r31, s16 *, 0x14) = 3;
        var_r21_2 = 1;
        FIELD(var_r31, s16 *, 0x1C) = 0;
        FIELD(var_r31, s16 *, 0x1E) = 0;
    }
    var_r4_2 = 0;
    FIELD(var_r31, u32 *, 0x20) = (u32) FIELD(arg0, u32 *, 0xC);
    FIELD(var_r31, s32 *, 0x24) = (s32) FIELD(arg0, s32 *, 8);
    FIELD(var_r31, s32 *, 0x28) = 0;
    temp_r0_5 = FIELD(temp_r30, u8 **, 0x2C);
    if (temp_r0_5 == NULL) {
        FIELD(temp_r30, u8 **, 0x2C) = var_r31;
    } else {
        var_r29 = temp_r0_5;
loop_57:
        if (var_r4_2 < (s16) FIELD(lbl_804A22F8, s16 *, 4)) {
            temp_r0_6 = FIELD(var_r29, u8 **, 0x28);
            if (temp_r0_6 != NULL) {
                var_r29 = temp_r0_6;
                var_r4_2 += 1;
                goto loop_57;
            }
        }
        if ((void *) FIELD(var_r29, u8 **, 0x28) == NULL) {
            FIELD(var_r29, u8 **, 0x28) = var_r31;
        }
    }
    if ((s16) FIELD(lbl_804A22F8, s16 *, 2) <= 0) {
        var_r0_3 = 0;
    } else if ((s16) *FIELD(lbl_804A22F8, s16 **, 0x1C) != 1) {
        var_r0_3 = 0;
    } else {
        fn_80074960(&sp44, FIELD(lbl_804A22F8, s16 **, 0x1C) + 4, 0x10);
        var_r0_3 = 1;
    }
    if ((var_r0_3 == 0) || (var_r22 = fn_8008E92C((s32)((u8*)&sp54), (s16)(0x80), (u8 *)((u8*)&sp44), (s16)(0), (s16)(3), (s16)(1)), ((var_r22 < 0) == 0))) {
        temp_r3_5 = fn_8008E714((u8 *)((u8*)&sp54), (s32)((u8*)&sp54));
        if ((temp_r3_5 != NULL) && ((s16) FIELD(temp_r3_5, s16 *, 0x28) == (s16) FIELD(arg0, s16 *, 4))) {
            if ((s16) FIELD(temp_r3_5, s16 *, 6) == arg1) {
                goto block_72;
            }
            goto block_92;
        }
        var_r22 = fn_8008E92C((s32)((u8*)&sp54), (s16)(FIELD(arg0, s16 *, 4)), (u8 *)((u8*)&sp54), (s16)(arg1), (s16)(var_r21_2), (s16)(1));
        if (var_r22 >= 0) {
block_72:
            fn_8008FC14((u8 *)((u8*)&sp34), (u8 *)((u8*)&sp54));
            var_r22 = fn_80084CC8(arg1, FIELD(temp_r30, s16 *, 2), 1, &sp34);
            if (var_r22 >= 0) {
                return 0;
            }
            temp_r23 = FIELD(arg0, s16 *, 4);
            fn_80090048((u8 *)((u8*)&sp20), (s16)(temp_r23), (u8 *)((u8*)&sp54));
            var_r21_3 = FIELD(lbl_804A22F8, s16 *, 0);
            var_r20 = FIELD(lbl_804A22F8, u8 **, 0x18);
loop_91:
            if (var_r21_3 > 0) {
                if (((s16) FIELD(var_r20, s16 *, 0) == 1) && ((s16) FIELD(var_r20, s16 *, 0x28) == temp_r23)) {
                    temp_r3_6 = fn_80074920(var_r20 + 8, &sp20, 0x10);
                    if (temp_r3_6 < 0) {
                        var_r0_4 = -1;
                    } else if (temp_r3_6 > 0) {
                        var_r0_4 = 1;
                    } else {
                        var_r0_4 = 0;
                    }
                    if (var_r0_4 == 0) {
                        temp_r3_7 = fn_80074920(var_r20 + 0x18, &sp54, 0x10);
                        if (temp_r3_7 < 0) {
                            var_r0_5 = -1;
                        } else if (temp_r3_7 > 0) {
                            var_r0_5 = 1;
                        } else {
                            var_r0_5 = 0;
                        }
                        if (var_r0_5 == 0) {
                            FIELD(var_r20, s16 *, 0) = 0;
                        } else {
                            goto block_90;
                        }
                    } else {
                        goto block_90;
                    }
                } else {
block_90:
                    var_r21_3 -= 1;
                    var_r20 += 0x2A;
                    goto loop_91;
                }
            }
            goto block_92;
        }
block_92:
        if (fn_800852A8(arg1) == 0) {
            fn_80090048((u8 *)((u8*)&sp10), (s16)(0x80), (u8 *)((u8*)&sp54));
            var_r21_4 = FIELD(lbl_804A22F8, s16 *, 0);
            var_r20_2 = FIELD(lbl_804A22F8, u8 **, 0x18);
loop_110:
            if (var_r21_4 > 0) {
                if (((s16) FIELD(var_r20_2, s16 *, 0) == 1) && ((s16) FIELD(var_r20_2, s16 *, 0x28) == 0x80)) {
                    temp_r3_8 = fn_80074920(var_r20_2 + 8, &sp10, 0x10);
                    if (temp_r3_8 < 0) {
                        var_r0_6 = -1;
                    } else if (temp_r3_8 > 0) {
                        var_r0_6 = 1;
                    } else {
                        var_r0_6 = 0;
                    }
                    if (var_r0_6 == 0) {
                        temp_r3_9 = fn_80074920(var_r20_2 + 0x18, &sp44, 0x10);
                        if (temp_r3_9 < 0) {
                            var_r0_7 = -1;
                        } else if (temp_r3_9 > 0) {
                            var_r0_7 = 1;
                        } else {
                            var_r0_7 = 0;
                        }
                        if (var_r0_7 == 0) {
                            FIELD(var_r20_2, s16 *, 0) = 0;
                        } else {
                            goto block_109;
                        }
                    } else {
                        goto block_109;
                    }
                } else {
block_109:
                    var_r21_4 -= 1;
                    var_r20_2 += 0x2A;
                    goto loop_110;
                }
            }
        }
        goto block_111;
    }
block_111:
    fn_80084D64(arg1, FIELD(temp_r30, s16 *, 2), 2, &sp54);
    if ((void *) FIELD(temp_r30, u8 **, 0x2C) == var_r31) {
        FIELD(temp_r30, u8 **, 0x2C) = NULL;
    } else {
        FIELD(var_r29, s32 *, 0x28) = 0;
    }
    return var_r22;
}

s16 fn_8008E154(u8 *arg0, s16 arg1, s16 arg2, s16 arg3, s32 arg4) {
    s32 sp6B;
    s32 sp64;
    s32 sp5C;
    s32 sp4C;
    s32 sp3C;
    s32 sp28;
    s32 sp18;
    s32 var_r25;
    s16 temp_r0_2;
    s16 temp_r3;
    s16 temp_r3_2;
    s16 var_r0;
    s16 var_r0_2;
    s16 var_r0_3;
    s16 var_r0_4;
    s16 var_r23;
    s16 var_r24_2;
    s16 var_r25_2;
    s16 var_r26;
    s32 temp_r0;
    s32 temp_r3_3;
    s32 temp_r3_4;
    s32 temp_r3_5;
    s32 temp_r3_6;
    s32 temp_r4;
    u8 *temp_r6;
    u8 *temp_r31;
    u8 *var_r23_2;
    u8 *var_r24;

    if ((arg3 < 0) || (arg3 >= (s16) FIELD(lbl_804A22F8, s16 *, 2))) {
        return -0x10A;
    }
    temp_r31 = FIELD(lbl_804A22F8, u8 **, 0x1C) + (arg3 * 0x30);
    if ((s16) FIELD(temp_r31, s16 *, 0) == 1) {
        return -2;
    }
    FIELD(temp_r31, s16 *, 0) = 1;
    fn_80074940(&sp5C, 0, 0x10);
    if (fn_80090204((u8 *)((u8*)&sp6B), (u8 *)(arg0 + 0xF), (s16)(0x80 - arg1)) != 0) {
        fn_80074960(&sp5C, arg0, 0x10);
        goto block_12;
    }
    temp_r3 = fn_8008510C(arg3, &sp64);
    if (temp_r3 < 0) {
        FIELD(temp_r31, s16 *, 0) = 0;
        return temp_r3;
    }
    if (arg1 > 0) {
        temp_r0 = arg1 / 8;
        fn_80074960(&sp5C, arg0, (s16) temp_r0);
        temp_r0_2 = arg1 % 8;
        if (temp_r0_2 != 0) {
            temp_r6 = (u8*)&sp5C + (s16) temp_r0;
            temp_r4 = 0xFF >> temp_r0_2;
            *temp_r6 = ((u8) temp_r4 & *temp_r6) | (*(arg0 + (s16) temp_r0) & ~(u8) temp_r4);
        }
    }
block_12:
    FIELD(temp_r31, s16 *, 2) = fn_80085090(arg3, 0x86DD, 0x10, &sp5C);
    if ((s16) FIELD(temp_r31, s16 *, 2) < 0) {
        FIELD(temp_r31, s16 *, 0) = 0;
        return FIELD(temp_r31, s16 *, 2);
    }
    temp_r3_2 = fn_80084F54(arg3);
    if (temp_r3_2 < (s16) FIELD(lbl_804A22F8, s16 *, 0x12)) {
        FIELD(temp_r31, s16 *, 0) = 0;
        return -6;
    }
    FIELD(temp_r31, s16 *, 0x26) = temp_r3_2;
    fn_80074960(temp_r31 + 4, &sp5C, 0x10);
    FIELD(temp_r31, s16 *, 0x14) = arg1;
    FIELD(temp_r31, s16 *, 0x18) = 0;
    FIELD(temp_r31, s16 *, 0x1A) = arg2;
    FIELD(temp_r31, s16 *, 0x1C) = fn_8008F86C((u8 *)((u8*)&sp5C));
    if (fn_80085248(arg3) != 0) {
        FIELD(temp_r31, s16 *, 0x16) = 1;
        var_r25 = 0;
        FIELD(temp_r31, s16 *, 0x1E) = (s16) FIELD(lbl_804A22F8, s16 *, 8);
        FIELD(temp_r31, s16 *, 0x20) = (s16) FIELD(lbl_804A22F8, s16 *, 6);
    } else {
        FIELD(temp_r31, s16 *, 0x16) = 4;
        var_r25 = 1;
        FIELD(temp_r31, s16 *, 0x1E) = 0;
        FIELD(temp_r31, s16 *, 0x20) = 0;
    }
    if (fn_80085188(arg3) != 0) {
        FIELD(temp_r31, s16 *, 0x22) = (s16) FIELD(lbl_804A22F8, s16 *, 0xE);
        FIELD(temp_r31, s16 *, 0x24) = (s16) FIELD(lbl_804A22F8, s16 *, 0xC);
    } else {
        FIELD(temp_r31, s16 *, 0x22) = 0;
        FIELD(temp_r31, s16 *, 0x24) = 0;
    }
    FIELD(temp_r31, s32 *, 0x28) = arg4;
    var_r23 = 0;
    FIELD(temp_r31, s32 *, 0x2C) = 0;
    if (fn_800852A8(arg3) == 0) {
        if ((s16) FIELD(lbl_804A22F8, s16 *, 2) <= 0) {

        } else if ((s16) *FIELD(lbl_804A22F8, s16 **, 0x1C) != 1) {

        } else {
            fn_80074960(&sp4C, FIELD(lbl_804A22F8, s16 **, 0x1C) + 4, 0x10);
            var_r23 = 1;
        }
        if ((var_r23 == 0) || (var_r26 = fn_8008E92C((s32)((u8*)&sp5C), (s16)(0x80), (u8 *)((u8*)&sp4C), (s16)(0), (s16)(3), (s16)(1)), ((var_r26 < 0) == 0))) {
            var_r26 = fn_8008E92C((s32)((u8*)&sp5C), (s16)(arg1), (u8 *)((u8*)&sp5C), (s16)(arg3), (s16)(var_r25), (s16)(1));
            if (var_r26 >= 0) {
                goto block_33;
            }
            goto block_55;
        }
        goto block_74;
    }
    var_r26 = fn_8008E92C((s32)((u8*)&sp5C), (s16)(arg1), (u8 *)((u8*)&sp5C), (s16)(arg3), (s16)(var_r25), (s16)(1));
    if (var_r26 >= 0) {
block_33:
        fn_8008FCCC((u8 *)((u8*)&sp3C), (s8)(1));
        var_r26 = fn_80084CC8(arg3, FIELD(temp_r31, s16 *, 2), 1, &sp3C);
        if (var_r26 >= 0) {
            fn_8008FCCC((u8 *)((u8*)&sp3C), (s8)(2));
            var_r26 = fn_80084CC8(arg3, FIELD(temp_r31, s16 *, 2), 1, &sp3C);
            if (var_r26 >= 0) {
                fn_8008FC14((u8 *)((u8*)&sp3C), (u8 *)((u8*)&sp5C));
                var_r26 = fn_80084CC8(arg3, FIELD(temp_r31, s16 *, 2), 1, &sp3C);
                if (var_r26 >= 0) {
                    return 0;
                }
            }
        }
        fn_80090048((u8 *)((u8*)&sp28), (s16)(arg1), (u8 *)((u8*)&sp5C));
        var_r25_2 = FIELD(lbl_804A22F8, s16 *, 0);
        var_r24 = FIELD(lbl_804A22F8, u8 **, 0x18);
loop_54:
        if (var_r25_2 > 0) {
            if (((s16) FIELD(var_r24, s16 *, 0) == 1) && ((s16) FIELD(var_r24, s16 *, 0x28) == arg1)) {
                temp_r3_3 = fn_80074920(var_r24 + 8, &sp28, 0x10);
                if (temp_r3_3 < 0) {
                    var_r0 = -1;
                } else if (temp_r3_3 > 0) {
                    var_r0 = 1;
                } else {
                    var_r0 = 0;
                }
                if (var_r0 == 0) {
                    temp_r3_4 = fn_80074920(var_r24 + 0x18, &sp5C, 0x10);
                    if (temp_r3_4 < 0) {
                        var_r0_2 = -1;
                    } else if (temp_r3_4 > 0) {
                        var_r0_2 = 1;
                    } else {
                        var_r0_2 = 0;
                    }
                    if (var_r0_2 == 0) {
                        FIELD(var_r24, s16 *, 0) = 0;
                    } else {
                        goto block_53;
                    }
                } else {
                    goto block_53;
                }
            } else {
block_53:
                var_r25_2 -= 1;
                var_r24 += 0x2A;
                goto loop_54;
            }
        }
        goto block_55;
    }
block_55:
    if (fn_800852A8(arg3) == 0) {
        fn_80090048((u8 *)((u8*)&sp18), (s16)(0x80), (u8 *)((u8*)&sp5C));
        var_r24_2 = FIELD(lbl_804A22F8, s16 *, 0);
        var_r23_2 = FIELD(lbl_804A22F8, u8 **, 0x18);
loop_73:
        if (var_r24_2 > 0) {
            if (((s16) FIELD(var_r23_2, s16 *, 0) == 1) && ((s16) FIELD(var_r23_2, s16 *, 0x28) == 0x80)) {
                temp_r3_5 = fn_80074920(var_r23_2 + 8, &sp18, 0x10);
                if (temp_r3_5 < 0) {
                    var_r0_3 = -1;
                } else if (temp_r3_5 > 0) {
                    var_r0_3 = 1;
                } else {
                    var_r0_3 = 0;
                }
                if (var_r0_3 == 0) {
                    temp_r3_6 = fn_80074920(var_r23_2 + 0x18, &sp4C, 0x10);
                    if (temp_r3_6 < 0) {
                        var_r0_4 = -1;
                    } else if (temp_r3_6 > 0) {
                        var_r0_4 = 1;
                    } else {
                        var_r0_4 = 0;
                    }
                    if (var_r0_4 == 0) {
                        FIELD(var_r23_2, s16 *, 0) = 0;
                    } else {
                        goto block_72;
                    }
                } else {
                    goto block_72;
                }
            } else {
block_72:
                var_r24_2 -= 1;
                var_r23_2 += 0x2A;
                goto loop_73;
            }
        }
    }
block_74:
    fn_80085010(arg3, FIELD(temp_r31, s16 *, 2));
    FIELD(temp_r31, s16 *, 0) = 0;
    FIELD(temp_r31, s16 *, 2) = 0;
    FIELD(temp_r31, s16 *, 0x26) = 0;
    fn_80074940(temp_r31 + 4, 0, 0x10);
    FIELD(temp_r31, s16 *, 0x14) = 0;
    return var_r26;
}

s32 fn_8008E6E0(void) {
    if (fn_8008E714(0, 0 /* arity */) != 0U) {
        return 1;
    }
    return 0;
}

u8 *fn_8008E714(u8 *arg0, s32 arg1) {
    s16 temp_r0;
    s16 var_r0;
    s16 var_r0_2;
    s16 var_r30;
    u8 temp_r3;
    u8 *var_r26;
    u8 *var_r27;
    u8 *var_r28;
    u8 *var_r29;

    var_r28 = NULL;
    var_r27 = NULL;
    var_r26 = NULL;
    var_r30 = 0;
    var_r29 = FIELD(lbl_804A22F8, u8 **, 0x18);
loop_38:
    if (var_r30 >= (s16) FIELD(lbl_804A22F8, s16 *, 0)) {
        if (var_r28 != NULL) {
            return var_r28;
        }
        if (var_r27 != NULL) {
            return var_r27;
        }
        if (var_r26 != NULL) {
            return var_r26;
        }
        return NULL;
    }
    if ((s16) FIELD(var_r29, s16 *, 0) == 1) {
        temp_r0 = FIELD(var_r29, s16 *, 2);
        switch (temp_r0) {                          /* irregular */
        case 3:
            if (fn_800903A8(var_r29 + 8, arg0, FIELD(var_r29, s16 *, 0x28)) == 0) {
                return var_r29;
            }
            goto block_37;
        case 1:
            if ((u8) FIELD(arg0, u8 *, 0) == 0xFF) {
                var_r0 = 1;
            } else {
                var_r0 = 0;
            }
            if (var_r0 != 0) {
                if (fn_8008ECAC(arg1, FIELD(var_r29, s16 *, 6)) != 0) {
                    var_r28 = var_r29;
                }
            } else if (fn_800903A8(var_r29 + 8, arg0, FIELD(var_r29, s16 *, 0x28)) == 0) {
                if ((u8) FIELD(arg0, u8 *, 0) != 0xFE) {
                    var_r0_2 = 0;
                } else {
                    temp_r3 = FIELD(arg0, u8 *, 1);
                    if (!(temp_r3 & 0x80) || (temp_r3 & 0x40)) {
                        var_r0_2 = 0;
                    } else {
                        var_r0_2 = 1;
                    }
                }
                if (var_r0_2 != 0) {
                    if (fn_8008ECAC(arg1, FIELD(var_r29, s16 *, 6)) != 0) {
                        var_r28 = var_r29;
                    }
                } else if (var_r28 == NULL) {
                    var_r28 = var_r29;
                } else if ((s16) FIELD(var_r29, s16 *, 0x28) > (s16) FIELD(var_r28, s16 *, 0x28)) {
                    var_r28 = var_r29;
                }
            }
            goto block_37;
        case 2:
            if (fn_8008FEBC(var_r29 + 8) != 0) {
                if (var_r26 == NULL) {
                    var_r26 = var_r29;
                }
            } else if (fn_800903A8(var_r29 + 8, arg0, FIELD(var_r29, s16 *, 0x28)) == 0) {
                if (var_r27 == NULL) {
                    var_r27 = var_r29;
                } else if ((s16) FIELD(var_r29, s16 *, 0x28) > (s16) FIELD(var_r27, s16 *, 0x28)) {
                    var_r27 = var_r29;
                }
            }
            goto block_37;
        }
    } else {
block_37:
        var_r30 += 1;
        var_r29 += 0x2A;
        goto loop_38;
    }
}

s32 fn_8008E92C(s32 arg0, s16 arg1, u8 *arg2, s16 arg3, s16 arg4, s16 arg5) {
    u8 sp1C;
    s16 var_r0;
    s16 var_r0_2;
    s16 var_r0_3;
    s16 var_r29;
    s32 temp_r3;
    s32 temp_r3_2;
    u8 *var_r27;
    u8 *var_r28;

    if ((arg1 < 0) || (arg1 > 0x80)) {
        return -2;
    }
    if ((arg3 < 0) || (arg3 >= (s16) FIELD(lbl_804A22F8, s16 *, 2))) {
        return -2;
    }
    if ((arg4 != 1) && (arg4 != 2) && (arg4 != 3) && (arg4 != 0)) {
        return -2;
    }
    if ((arg5 != 1) && (arg5 != 2) && (arg5 != 3) && (arg5 != 4)) {
        return -2;
    }
    fn_80090048((u8 *)((u8*)&sp1C), (s16)(arg1), (u8 *)(arg0));
    var_r28 = FIELD(lbl_804A22F8, u8 **, 0x18);
    var_r27 = NULL;
    var_r29 = 0;
loop_41:
    if (var_r29 >= (s16) FIELD(lbl_804A22F8, s16 *, 0)) {
        goto block_42;
    }
    if ((s16) FIELD(var_r28, s16 *, 0) == 1) {
        if ((s16) FIELD(var_r28, s16 *, 0x28) == arg1) {
            temp_r3 = fn_80074920(var_r28 + 8, &sp1C, 0x10);
            if (temp_r3 < 0) {
                var_r0 = -1;
            } else if (temp_r3 > 0) {
                var_r0 = 1;
            } else {
                var_r0 = 0;
            }
            if (var_r0 == 0) {
                if (sp1C != 0xFE) {
                    var_r0_2 = 0;
                } else if (!(((u8*)&sp1C)[1] & 0x80) || (((u8*)&sp1C)[1] & 0x40)) {
                    var_r0_2 = 0;
                } else {
                    var_r0_2 = 1;
                }
                if (var_r0_2 != 0) {
                    temp_r3_2 = fn_80074920(var_r28 + 0x18, arg2, 0x10);
                    if (temp_r3_2 < 0) {
                        var_r0_3 = -1;
                    } else if (temp_r3_2 > 0) {
                        var_r0_3 = 1;
                    } else {
                        var_r0_3 = 0;
                    }
                    if (var_r0_3 == 0) {
                        goto block_38;
                    }
                    goto block_40;
                }
block_38:
                return -2;
            }
            goto block_40;
        }
block_40:
        var_r29 += 1;
        var_r28 += 0x2A;
        goto loop_41;
    }
    var_r27 = var_r28;
block_42:
    if (var_r27 == NULL) {
        return -0x108;
    }
    FIELD(var_r27, s16 *, 0) = 1;
    fn_80074960(var_r27 + 8, &sp1C, 0x10);
    fn_80074960(var_r27 + 0x18, arg2, 0x10);
    FIELD(var_r27, s16 *, 2) = arg4;
    FIELD(var_r27, s16 *, 4) = arg5;
    FIELD(var_r27, s16 *, 0x28) = arg1;
    FIELD(var_r27, s16 *, 6) = arg3;
    return 0;
}

s32 fn_8008EB5C(s32 n) {
    return fn_800851E8(n);
}

s32 fn_8008EB7C(s32 n) {
    return fn_800852A8(n);
}

s16 fn_8008EB9C(s32 arg0) {
    s16 var_r0;
    s16 var_r0_2;
    s16 var_r29;
    s16 var_r30;
    s32 temp_r3;
    s32 temp_r3_2;
    u8 *var_r27;
    u8 *var_r28;

    var_r30 = 0;
    var_r28 = FIELD(lbl_804A22F8, u8 **, 0x1C);
loop_21:
    if (var_r30 >= (s16) FIELD(lbl_804A22F8, s16 *, 2)) {
        return -6;
    }
    if ((s16) FIELD(var_r28, s16 *, 0) == 1) {
        temp_r3 = fn_80074920(var_r28 + 4, arg0, 0x10);
        if (temp_r3 < 0) {
            var_r0 = -1;
        } else if (temp_r3 > 0) {
            var_r0 = 1;
        } else {
            var_r0 = 0;
        }
        if (var_r0 == 0) {
            return var_r30;
        }
        var_r27 = FIELD(var_r28, u8 **, 0x2C);
        var_r29 = 0;
loop_18:
        if ((var_r27 == NULL) || (var_r29 >= (s16) FIELD(lbl_804A22F8, s16 *, 4))) {
            goto block_20;
        }
        temp_r3_2 = fn_80074920(var_r27 + 2, arg0, 0x10);
        if (temp_r3_2 < 0) {
            var_r0_2 = -1;
        } else if (temp_r3_2 > 0) {
            var_r0_2 = 1;
        } else {
            var_r0_2 = 0;
        }
        if (var_r0_2 == 0) {
            return var_r30;
        }
        var_r27 = FIELD(var_r27, u8 **, 0x28);
        var_r29 += 1;
        goto loop_18;
    }
block_20:
    var_r30 += 1;
    var_r28 += 0x30;
    goto loop_21;
}

s32 fn_8008ECAC(s32 arg0, s16 arg1) {
    s16 var_r0;
    s16 var_r0_2;
    s16 var_r30;
    s32 temp_r3;
    s32 temp_r3_2;
    u8 *temp_r30;
    u8 *var_r29;

    if ((arg1 < 0) || (arg1 >= (s16) FIELD(lbl_804A22F8, s16 *, 2))) {
        return 0;
    }
    temp_r30 = (u8 *) (FIELD(lbl_804A22F8, u8 **, 0x1C) + (arg1 * 0x30));
    if ((s16) FIELD(temp_r30, s16 *, 0) != 1) {
        return 0;
    }
    temp_r3 = fn_80074920(temp_r30 + 4, arg0, 0x10);
    if (temp_r3 < 0) {
        var_r0 = -1;
    } else if (temp_r3 > 0) {
        var_r0 = 1;
    } else {
        var_r0 = 0;
    }
    if (var_r0 == 0) {
        return 1;
    }
    var_r29 = FIELD(temp_r30, u8 **, 0x2C);
    var_r30 = 0;
loop_21:
    if ((var_r29 == NULL) || (var_r30 >= (s16) FIELD(lbl_804A22F8, s16 *, 4))) {
        return 0;
    }
    temp_r3_2 = fn_80074920(var_r29 + 2, arg0, 0x10);
    if (temp_r3_2 < 0) {
        var_r0_2 = -1;
    } else if (temp_r3_2 > 0) {
        var_r0_2 = 1;
    } else {
        var_r0_2 = 0;
    }
    if (var_r0_2 == 0) {
        return 1;
    }
    var_r29 = FIELD(var_r29, u8 **, 0x28);
    var_r30 += 1;
    goto loop_21;
}

s32 fn_8008EDE4(s32 arg0, s16 arg1) {
    u8 * var_r30;
    s16 var_r0;
    s16 var_r0_2;
    s16 var_r30_2;
    s32 temp_r3;
    s32 temp_r3_2;
    u8 *var_r29;

    if ((arg1 < 0) || (arg1 >= (s16) FIELD(lbl_804A22F8, s16 *, 2))) {
        var_r30 = NULL;
    } else {
        var_r30 = FIELD(lbl_804A22F8, u8 **, 0x1C) + (arg1 * 0x30);
        if ((s16) *var_r30 != 1) {
            var_r30 = NULL;
        }
    }
    if (var_r30 == NULL) {
        return 0;
    }
    temp_r3 = fn_80074920(var_r30 + 4, arg0, 0x10);
    if (temp_r3 < 0) {
        var_r0 = -1;
    } else if (temp_r3 > 0) {
        var_r0 = 1;
    } else {
        var_r0 = 0;
    }
    if (var_r0 == 0) {
        if ((s16) FIELD(var_r30, s16 *, 0x16) < 3) {
            return 0;
        }
        return 1;
    }
    var_r29 = FIELD(var_r30, u8 **, 0x2C);
    var_r30_2 = 0;
loop_27:
    if ((var_r29 == NULL) || (var_r30_2 >= (s16) FIELD(lbl_804A22F8, s16 *, 4))) {
        return 0;
    }
    temp_r3_2 = fn_80074920(var_r29 + 2, arg0, 0x10);
    if (temp_r3_2 < 0) {
        var_r0_2 = -1;
    } else if (temp_r3_2 > 0) {
        var_r0_2 = 1;
    } else {
        var_r0_2 = 0;
    }
    if (var_r0_2 == 0) {
        if ((s16) FIELD(var_r29, s16 *, 0x14) < 3) {
            return 0;
        }
        return 1;
    }
    var_r29 = FIELD(var_r29, u8 **, 0x28);
    var_r30_2 += 1;
    goto loop_27;
}

s32 fn_8008EF50(s32 arg0, s16 arg1) {
    u8 * var_r30;
    s16 var_r0;
    s16 var_r0_2;
    s16 var_r30_2;
    s32 temp_r3;
    s32 temp_r3_2;
    u8 *var_r29;

    if ((arg1 < 0) || (arg1 >= (s16) FIELD(lbl_804A22F8, s16 *, 2))) {
        var_r30 = NULL;
    } else {
        var_r30 = FIELD(lbl_804A22F8, u8 **, 0x1C) + (arg1 * 0x30);
        if ((s16) *var_r30 != 1) {
            var_r30 = NULL;
        }
    }
    if (var_r30 == NULL) {
        return 0;
    }
    temp_r3 = fn_80074920(var_r30 + 4, arg0, 0x10);
    if (temp_r3 < 0) {
        var_r0 = -1;
    } else if (temp_r3 > 0) {
        var_r0 = 1;
    } else {
        var_r0 = 0;
    }
    if (var_r0 == 0) {
        if ((s16) FIELD(var_r30, s16 *, 0x16) < 2) {
            return 0;
        }
        return 1;
    }
    var_r29 = FIELD(var_r30, u8 **, 0x2C);
    var_r30_2 = 0;
loop_27:
    if ((var_r29 == NULL) || (var_r30_2 >= (s16) FIELD(lbl_804A22F8, s16 *, 4))) {
        return 0;
    }
    temp_r3_2 = fn_80074920(var_r29 + 2, arg0, 0x10);
    if (temp_r3_2 < 0) {
        var_r0_2 = -1;
    } else if (temp_r3_2 > 0) {
        var_r0_2 = 1;
    } else {
        var_r0_2 = 0;
    }
    if (var_r0_2 == 0) {
        if ((s16) FIELD(var_r29, s16 *, 0x14) < 2) {
            return 0;
        }
        return 1;
    }
    var_r29 = FIELD(var_r29, u8 **, 0x28);
    var_r30_2 += 1;
    goto loop_27;
}

s32 fn_8008F0BC(s32 arg0, s16 arg1) {
    u8 * var_r30;
    s16 var_r0;
    s16 var_r0_2;
    s16 var_r30_2;
    s32 temp_r3;
    s32 temp_r3_2;
    u8 *var_r29;

    if ((arg1 < 0) || (arg1 >= (s16) FIELD(lbl_804A22F8, s16 *, 2))) {
        var_r30 = NULL;
    } else {
        var_r30 = FIELD(lbl_804A22F8, u8 **, 0x1C) + (arg1 * 0x30);
        if ((s16) *var_r30 != 1) {
            var_r30 = NULL;
        }
    }
    if (var_r30 == NULL) {
        return 0;
    }
    temp_r3 = fn_80074920(var_r30 + 4, arg0, 0x10);
    if (temp_r3 < 0) {
        var_r0 = -1;
    } else if (temp_r3 > 0) {
        var_r0 = 1;
    } else {
        var_r0 = 0;
    }
    if (var_r0 == 0) {
        if ((s16) FIELD(var_r30, s16 *, 0x16) == 1) {
            return 1;
        }
        return 0;
    }
    var_r29 = FIELD(var_r30, u8 **, 0x2C);
    var_r30_2 = 0;
loop_27:
    if ((var_r29 == NULL) || (var_r30_2 >= (s16) FIELD(lbl_804A22F8, s16 *, 4))) {
        return 0;
    }
    temp_r3_2 = fn_80074920(var_r29 + 2, arg0, 0x10);
    if (temp_r3_2 < 0) {
        var_r0_2 = -1;
    } else if (temp_r3_2 > 0) {
        var_r0_2 = 1;
    } else {
        var_r0_2 = 0;
    }
    if (var_r0_2 == 0) {
        if ((s16) FIELD(var_r29, s16 *, 0x14) == 1) {
            return 1;
        }
        return 0;
    }
    var_r29 = FIELD(var_r29, u8 **, 0x28);
    var_r30_2 += 1;
    goto loop_27;
}

s32 fn_8008F228(u8 *arg0, s16 arg1) {
    u8 * var_r29;
    s16 var_r0;
    s16 var_r0_2;
    s16 var_r0_3;
    s16 var_r29_2;
    s32 temp_r3;
    s32 temp_r3_2;
    u8 *var_r28;

    if ((u8) *arg0 == 0xFF) {
        var_r0 = 1;
    } else {
        var_r0 = 0;
    }
    if (var_r0 != 0) {
        return 0;
    }
    if ((arg1 < 0) || (arg1 >= (s16) FIELD(lbl_804A22F8, s16 *, 2))) {
        var_r29 = NULL;
    } else {
        var_r29 = FIELD(lbl_804A22F8, u8 **, 0x1C) + (arg1 * 0x30);
        if ((s16) *var_r29 != 1) {
            var_r29 = NULL;
        }
    }
    if (var_r29 == NULL) {
        return 0;
    }
    temp_r3 = fn_80074920(var_r29 + 4, arg0, 0x10);
    if (temp_r3 < 0) {
        var_r0_2 = -1;
    } else if (temp_r3 > 0) {
        var_r0_2 = 1;
    } else {
        var_r0_2 = 0;
    }
    if (var_r0_2 == 0) {
        if (!(FIELD(var_r29, s16 *, 0x1A) & 1)) {
            return 0;
        }
        return 1;
    }
    var_r28 = FIELD(var_r29, u8 **, 0x2C);
    var_r29_2 = 0;
loop_32:
    if ((var_r28 == NULL) || (var_r29_2 >= (s16) FIELD(lbl_804A22F8, s16 *, 4))) {
        return 0;
    }
    temp_r3_2 = fn_80074920(var_r28 + 2, arg0, 0x10);
    if (temp_r3_2 < 0) {
        var_r0_3 = -1;
    } else if (temp_r3_2 > 0) {
        var_r0_3 = 1;
    } else {
        var_r0_3 = 0;
    }
    if (var_r0_3 == 0) {
        if (!(FIELD(var_r28, s16 *, 0x18) & 1)) {
            return 0;
        }
        return 1;
    }
    var_r28 = FIELD(var_r28, u8 **, 0x28);
    var_r29_2 += 1;
    goto loop_32;
}

s32 fn_8008F3BC(u8 *arg0, s16 arg1) {
    s32 sp10;
    u8 * var_r29;
    s16 var_r0;
    s16 var_r0_2;
    s16 var_r0_3;
    s16 var_r29_2;
    s32 temp_r3;
    s32 temp_r3_2;
    u8 *var_r28;

    if ((u8) *arg0 == 0xFF) {
        var_r0 = 1;
    } else {
        var_r0 = 0;
    }
    if (var_r0 == 0) {
        return 0;
    }
    if ((arg1 < 0) || (arg1 >= (s16) FIELD(lbl_804A22F8, s16 *, 2))) {
        var_r29 = NULL;
    } else {
        var_r29 = FIELD(lbl_804A22F8, u8 **, 0x1C) + (arg1 * 0x30);
        if ((s16) *var_r29 != 1) {
            var_r29 = NULL;
        }
    }
    if (var_r29 == NULL) {
        return 0;
    }
    fn_8008FC14((u8 *)((u8*)&sp10), (u8 *)(var_r29 + 4));
    temp_r3 = fn_80074920(&sp10, arg0, 0x10);
    if (temp_r3 < 0) {
        var_r0_2 = -1;
    } else if (temp_r3 > 0) {
        var_r0_2 = 1;
    } else {
        var_r0_2 = 0;
    }
    if (var_r0_2 == 0) {
        return 1;
    }
    var_r28 = FIELD(var_r29, u8 **, 0x2C);
    var_r29_2 = 0;
loop_28:
    if ((var_r28 == NULL) || (var_r29_2 >= (s16) FIELD(lbl_804A22F8, s16 *, 4))) {
        return 0;
    }
    fn_8008FC14((u8 *)((u8*)&sp10), (u8 *)(var_r28 + 2));
    temp_r3_2 = fn_80074920(&sp10, arg0, 0x10);
    if (temp_r3_2 < 0) {
        var_r0_3 = -1;
    } else if (temp_r3_2 > 0) {
        var_r0_3 = 1;
    } else {
        var_r0_3 = 0;
    }
    if (var_r0_3 == 0) {
        return 1;
    }
    var_r28 = FIELD(var_r28, u8 **, 0x28);
    var_r29_2 += 1;
    goto loop_28;
}

s32 fn_8008F540(u8 *arg0, s16 arg1) {
    u8 * var_r29;
    s16 var_r0;
    s16 var_r0_2;
    s16 var_r0_3;
    s16 var_r29_2;
    s32 temp_r3_2;
    s32 temp_r3_3;
    u8 temp_r3;
    u8 *var_r28;

    if ((u8) FIELD(arg0, u8 *, 0) != 0xFE) {
        var_r0 = 0;
    } else {
        temp_r3 = FIELD(arg0, u8 *, 1);
        if (!(temp_r3 & 0x80) || (temp_r3 & 0x40)) {
            var_r0 = 0;
        } else {
            var_r0 = 1;
        }
    }
    if (var_r0 == 0) {
        return 0;
    }
    if ((arg1 < 0) || (arg1 >= (s16) FIELD(lbl_804A22F8, s16 *, 2))) {
        var_r29 = NULL;
    } else {
        var_r29 = FIELD(lbl_804A22F8, u8 **, 0x1C) + (arg1 * 0x30);
        if ((s16) *var_r29 != 1) {
            var_r29 = NULL;
        }
    }
    if (var_r29 == NULL) {
        return 0;
    }
    temp_r3_2 = fn_80074920(var_r29 + 4, arg0, 0x10);
    if (temp_r3_2 < 0) {
        var_r0_2 = -1;
    } else if (temp_r3_2 > 0) {
        var_r0_2 = 1;
    } else {
        var_r0_2 = 0;
    }
    if (var_r0_2 == 0) {
        return 1;
    }
    var_r28 = FIELD(var_r29, u8 **, 0x2C);
    var_r29_2 = 0;
loop_31:
    if ((var_r28 == NULL) || (var_r29_2 >= (s16) FIELD(lbl_804A22F8, s16 *, 4))) {
        return 0;
    }
    temp_r3_3 = fn_80074920(var_r28 + 2, arg0, 0x10);
    if (temp_r3_3 < 0) {
        var_r0_3 = -1;
    } else if (temp_r3_3 > 0) {
        var_r0_3 = 1;
    } else {
        var_r0_3 = 0;
    }
    if (var_r0_3 == 0) {
        return 1;
    }
    var_r28 = FIELD(var_r28, u8 **, 0x28);
    var_r29_2 += 1;
    goto loop_31;
}

s32 fn_8008F6C8(u8 *arg0, u8 *arg1) {
    s16 var_r6;
    s16 var_r7;
    s32 var_r8;
    u8 *var_r3;
    u8 *var_r4;

    var_r3 = arg0;
    var_r4 = arg1;
    var_r8 = 0;
    var_r6 = 0;
loop_31:
    if (var_r6 >= 0x10) {
        return var_r8;
    }
    var_r7 = 0;
loop_29:
    if (var_r7 >= 8) {
        var_r6 += 1;
        var_r3 += 1;
        var_r4 += 1;
        goto loop_31;
    }
    if ((u32) var_r7 <= 7U) {
        switch (var_r7) {
        case 0:
            if ((s32) (*var_r3 & 0x80) != (s32) (*var_r4 & 0x80)) {
                return var_r8;
            }
            var_r8 += 1;
            goto block_28;
        case 1:
            if ((s32) (*var_r3 & 0x40) != (s32) (*var_r4 & 0x40)) {
                return var_r8;
            }
            var_r8 += 1;
            goto block_28;
        case 2:
            if ((s32) (*var_r3 & 0x20) != (s32) (*var_r4 & 0x20)) {
                return var_r8;
            }
            var_r8 += 1;
            goto block_28;
        case 3:
            if ((s32) (*var_r3 & 0x10) != (s32) (*var_r4 & 0x10)) {
                return var_r8;
            }
            var_r8 += 1;
            goto block_28;
        case 4:
            if ((s32) (*var_r3 & 8) != (s32) (*var_r4 & 8)) {
                return var_r8;
            }
            var_r8 += 1;
            goto block_28;
        case 5:
            if ((s32) (*var_r3 & 4) != (s32) (*var_r4 & 4)) {
                return var_r8;
            }
            var_r8 += 1;
            goto block_28;
        case 6:
            if ((s32) (*var_r3 & 2) != (s32) (*var_r4 & 2)) {
                return var_r8;
            }
            var_r8 += 1;
            goto block_28;
        case 7:
            if ((s32) (*var_r3 & 1) != (s32) (*var_r4 & 1)) {
                return var_r8;
            }
            var_r8 += 1;
            goto block_28;
        }
    } else {
block_28:
        var_r7 += 1;
        goto loop_29;
    }
}

s32 fn_8008F86C(u8 *arg0) {
    s16 var_r0;
    s16 var_r0_2;
    s16 var_r0_3;
    s16 var_r0_4;
    s32 temp_r0;
    u8 temp_r4;
    u8 temp_r4_2;
    u8 temp_r5;

    temp_r5 = FIELD(arg0, u8 *, 0);
    if (temp_r5 != 0xFE) {
        var_r0 = 0;
    } else {
        temp_r4 = FIELD(arg0, u8 *, 1);
        if (!(temp_r4 & 0x80) || (temp_r4 & 0x40)) {
            var_r0 = 0;
        } else {
            var_r0 = 1;
        }
    }
    if (var_r0 != 0) {
        return 2;
    }
    if (temp_r5 != 0xFE) {
        var_r0_2 = 0;
    } else {
        temp_r4_2 = FIELD(arg0, u8 *, 1);
        if (!(temp_r4_2 & 0x80) || !(temp_r4_2 & 0x40)) {
            var_r0_2 = 0;
        } else {
            var_r0_2 = 1;
        }
    }
    if (var_r0_2 != 0) {
        return 3;
    }
    if ((s32) (temp_r5 & 0xE0) != 0x20) {
        var_r0_3 = 0;
    } else {
        var_r0_3 = 1;
    }
    if (var_r0_3 != 0) {
        return 4;
    }
    if (temp_r5 == 0xFF) {
        var_r0_4 = 1;
    } else {
        var_r0_4 = 0;
    }
    if (var_r0_4 != 0) {
        temp_r0 = FIELD(arg0, u8 *, 1) & 0xF;
        switch (temp_r0) {                          /* irregular */
        case 2:
            return 2;
        case 5:
            return 3;
        case 1:
            return 1;
        default:
            return 4;
        }
    } else {
        if (fn_8008FD58(arg0 /* arity */) != 0) {
            return 1;
        }
        return 0;
    }
}

s16 fn_8008F9B4(s32 arg0, s16 arg1, s16 arg2) {
    u8 * var_r31;
    s16 temp_r3;

    if ((arg2 < 0) || (arg2 >= (s16) FIELD(lbl_804A22F8, s16 *, 2))) {
        var_r31 = NULL;
    } else {
        var_r31 = FIELD(lbl_804A22F8, u8 **, 0x1C) + (arg2 * 0x30);
        if ((s16) *var_r31 != 1) {
            var_r31 = NULL;
        }
    }
    if (var_r31 == NULL) {
        return -0x10A;
    }
    temp_r3 = fn_80084E84(arg2, FIELD(var_r31, s16 *, 2));
    if (temp_r3 < 0) {
        return temp_r3;
    }
    if (temp_r3 > arg1) {
        return -2;
    }
    fn_80084E00(arg2, FIELD(var_r31, s16 *, 2), arg0);
    return temp_r3;
}

s32 fn_8008FA84(u8 *arg0, s16 arg1) {
    u8 * var_r4;
    s16 var_r0;
    s16 var_r0_2;
    s16 var_r6;
    u8 temp_r4;
    u8 temp_r6;
    u8 *var_r7;

    if ((arg1 < 0) || (arg1 >= (s16) FIELD(lbl_804A22F8, s16 *, 2))) {
        var_r4 = NULL;
    } else {
        var_r4 = FIELD(lbl_804A22F8, u8 **, 0x1C) + (arg1 * 0x30);
        if ((s16) *var_r4 != 1) {
            var_r4 = NULL;
        }
    }
    if (var_r4 == NULL) {
        return -0x10A;
    }
    if ((u8) FIELD(var_r4, u8 *, 4) != 0xFE) {
        var_r0 = 0;
    } else {
        temp_r6 = FIELD((var_r4 + 4), u8 *, 1);
        if (!(temp_r6 & 0x80) || (temp_r6 & 0x40)) {
            var_r0 = 0;
        } else {
            var_r0 = 1;
        }
    }
    if (var_r0 != 0) {
        fn_80074960(arg0, var_r4 + 4, 0x10);
        return 0;
    }
    var_r7 = FIELD(var_r4, u8 **, 0x2C);
    var_r6 = 0;
loop_25:
    if ((var_r7 == NULL) || (var_r6 >= (s16) FIELD(lbl_804A22F8, s16 *, 4))) {
        return -0x10A;
    }
    if ((u8) FIELD(var_r7, u8 *, 2) != 0xFE) {
        var_r0_2 = 0;
    } else {
        temp_r4 = FIELD((var_r7 + 2), u8 *, 1);
        if (!(temp_r4 & 0x80) || (temp_r4 & 0x40)) {
            var_r0_2 = 0;
        } else {
            var_r0_2 = 1;
        }
    }
    if (var_r0_2 != 0) {
        fn_80074960(arg0, var_r7 + 2, 0x10);
        return 0;
    }
    var_r7 = FIELD(var_r7, u8 **, 0x28);
    var_r6 += 1;
    goto loop_25;
}

u8 *fn_8008FBCC(s16 arg0) {
    u8 * temp_r3;

    if ((arg0 < 0) || (arg0 >= (s16) FIELD(lbl_804A22F8, s16 *, 2))) {
        return NULL;
    }
    temp_r3 = FIELD(lbl_804A22F8, u8 **, 0x1C) + (arg0 * 0x30);
    if ((s16) *temp_r3 != 1) {
        return NULL;
    }
    return temp_r3;
}

s32 fn_8008FC14(u8 *arg0, u8 *arg1) {
    FIELD(arg0, s8 *, 0) = 0xFF;
    FIELD(arg0, s8 *, 1) = 2;
    FIELD(arg0, s8 *, 2) = 0;
    FIELD(arg0, s8 *, 3) = 0;
    FIELD(arg0, s8 *, 4) = 0;
    FIELD(arg0, s8 *, 5) = 0;
    FIELD(arg0, s8 *, 6) = 0;
    FIELD(arg0, s8 *, 7) = 0;
    FIELD(arg0, s8 *, 8) = 0;
    FIELD(arg0, s8 *, 9) = 0;
    FIELD(arg0, s8 *, 0xA) = 0;
    FIELD(arg0, s8 *, 0xB) = 1;
    FIELD(arg0, s8 *, 0xC) = 0xFF;
    FIELD(arg0, u8 *, 0xD) = (u8) FIELD(arg1, u8 *, 0xD);
    FIELD(arg0, u8 *, 0xE) = (u8) FIELD(arg1, u8 *, 0xE);
    FIELD(arg0, u8 *, 0xF) = (u8) FIELD(arg1, u8 *, 0xF);
    return 0;
}

s32 fn_8008FC78(u8 *arg0, s8 arg1) {
    FIELD(arg0, s8 *, 0) = 0xFF;
    FIELD(arg0, s8 *, 1) = arg1;
    FIELD(arg0, s8 *, 2) = 0;
    FIELD(arg0, s8 *, 3) = 0;
    FIELD(arg0, s8 *, 4) = 0;
    FIELD(arg0, s8 *, 5) = 0;
    FIELD(arg0, s8 *, 6) = 0;
    FIELD(arg0, s8 *, 7) = 0;
    FIELD(arg0, s8 *, 8) = 0;
    FIELD(arg0, s8 *, 9) = 0;
    FIELD(arg0, s8 *, 0xA) = 0;
    FIELD(arg0, s8 *, 0xB) = 0;
    FIELD(arg0, s8 *, 0xC) = 0;
    FIELD(arg0, s8 *, 0xD) = 0;
    FIELD(arg0, s8 *, 0xE) = 0;
    FIELD(arg0, s8 *, 0xF) = 2;
    return 0;
}

s32 fn_8008FCCC(u8 *arg0, s8 arg1) {
    FIELD(arg0, s8 *, 0) = 0xFF;
    FIELD(arg0, s8 *, 1) = arg1;
    FIELD(arg0, s8 *, 2) = 0;
    FIELD(arg0, s8 *, 3) = 0;
    FIELD(arg0, s8 *, 4) = 0;
    FIELD(arg0, s8 *, 5) = 0;
    FIELD(arg0, s8 *, 6) = 0;
    FIELD(arg0, s8 *, 7) = 0;
    FIELD(arg0, s8 *, 8) = 0;
    FIELD(arg0, s8 *, 9) = 0;
    FIELD(arg0, s8 *, 0xA) = 0;
    FIELD(arg0, s8 *, 0xB) = 0;
    FIELD(arg0, s8 *, 0xC) = 0;
    FIELD(arg0, s8 *, 0xD) = 0;
    FIELD(arg0, s8 *, 0xE) = 0;
    FIELD(arg0, s8 *, 0xF) = 1;
    return 0;
}

s32 fn_8008FD20(u8 *arg0) {
    u8 temp_r3;

    if ((u8) FIELD(arg0, u8 *, 0) != 0xFE) {
        return 0;
    }
    temp_r3 = FIELD(arg0, u8 *, 1);
    if (!(temp_r3 & 0x80) || (temp_r3 & 0x40)) {
        return 0;
    }
    return 1;
}

s32 fn_8008FD58(u8 *arg0) {
    if ((u8) FIELD(arg0, u8 *, 0) != 0) {
        return 0;
    }
    if ((u8) FIELD(arg0, u8 *, 1) != 0) {
        return 0;
    }
    if ((u8) FIELD(arg0, u8 *, 2) != 0) {
        return 0;
    }
    if ((u8) FIELD(arg0, u8 *, 3) != 0) {
        return 0;
    }
    if ((u8) FIELD(arg0, u8 *, 4) != 0) {
        return 0;
    }
    if ((u8) FIELD(arg0, u8 *, 5) != 0) {
        return 0;
    }
    if ((u8) FIELD(arg0, u8 *, 6) != 0) {
        return 0;
    }
    if ((u8) FIELD(arg0, u8 *, 7) != 0) {
        return 0;
    }
    if ((u8) FIELD(arg0, u8 *, 8) != 0) {
        return 0;
    }
    if ((u8) FIELD(arg0, u8 *, 9) != 0) {
        return 0;
    }
    if ((u8) FIELD(arg0, u8 *, 0xA) != 0) {
        return 0;
    }
    if ((u8) FIELD(arg0, u8 *, 0xB) != 0) {
        return 0;
    }
    if ((u8) FIELD(arg0, u8 *, 0xC) != 0) {
        return 0;
    }
    if ((u8) FIELD(arg0, u8 *, 0xD) != 0) {
        return 0;
    }
    if ((u8) FIELD(arg0, u8 *, 0xE) != 0) {
        return 0;
    }
    if ((u8) FIELD(arg0, u8 *, 0xF) == 1) {
        return 1;
    }
    return 0;
}

s32 fn_8008FEA0(u8 *arg0) {
    if ((u8) *arg0 == 0xFF) {
        return 1;
    }
    return 0;
}

s32 fn_8008FEBC(u8 *arg0) {
    if ((u8) FIELD(arg0, u8 *, 0) != 0) {
        return 0;
    }
    if ((u8) FIELD(arg0, u8 *, 1) != 0) {
        return 0;
    }
    if ((u8) FIELD(arg0, u8 *, 2) != 0) {
        return 0;
    }
    if ((u8) FIELD(arg0, u8 *, 3) != 0) {
        return 0;
    }
    if ((u8) FIELD(arg0, u8 *, 4) != 0) {
        return 0;
    }
    if ((u8) FIELD(arg0, u8 *, 5) != 0) {
        return 0;
    }
    if ((u8) FIELD(arg0, u8 *, 6) != 0) {
        return 0;
    }
    if ((u8) FIELD(arg0, u8 *, 7) != 0) {
        return 0;
    }
    if ((u8) FIELD(arg0, u8 *, 8) != 0) {
        return 0;
    }
    if ((u8) FIELD(arg0, u8 *, 9) != 0) {
        return 0;
    }
    if ((u8) FIELD(arg0, u8 *, 0xA) != 0) {
        return 0;
    }
    if ((u8) FIELD(arg0, u8 *, 0xB) != 0) {
        return 0;
    }
    if ((u8) FIELD(arg0, u8 *, 0xC) != 0) {
        return 0;
    }
    if ((u8) FIELD(arg0, u8 *, 0xD) != 0) {
        return 0;
    }
    if ((u8) FIELD(arg0, u8 *, 0xE) != 0) {
        return 0;
    }
    if ((u8) FIELD(arg0, u8 *, 0xF) != 0) {
        return 0;
    }
    return 1;
}

s32 fn_80090004(s32 unused0, s32 unused1) {
    s32 temp_r3;

    temp_r3 = fn_80074920(0x10);
    if (temp_r3 < 0) {
        return -1;
    }
    if (temp_r3 > 0) {
        return 1;
    }
    return 0;
}

void fn_80090048(u8 *arg0, s16 arg1, u8 *arg2) {
    s16 temp_r6;
    s16 var_r4;
    s16 var_r7;
    u8 *var_r3;
    u8 *var_r5;
    u8 temp_r0;
    u8 temp_r6_2;

    var_r3 = arg0;
    var_r5 = arg2;
    if (arg1 >= 0) {
        if (arg1 > 0x80) {
            return;
        }
        var_r4 = (s16) (arg1 / 8);
        temp_r6 = arg1 % 8;
        var_r7 = 0;
        if (var_r4 > 0) {
            if (var_r4 > 8) {
loop_7:
                if (var_r7 < (s16) (var_r4 - 8)) {
                    var_r7 += 8;
                    FIELD(var_r3, u8 *, 0) = FIELD(var_r5, u8 *, 0);
                    FIELD(var_r3, u8 *, 1) = (u8) FIELD(var_r5, u8 *, 1);
                    FIELD(var_r3, u8 *, 2) = (u8) FIELD(var_r5, u8 *, 2);
                    FIELD(var_r3, u8 *, 3) = (u8) FIELD(var_r5, u8 *, 3);
                    FIELD(var_r3, u8 *, 4) = (u8) FIELD(var_r5, u8 *, 4);
                    FIELD(var_r3, u8 *, 5) = (u8) FIELD(var_r5, u8 *, 5);
                    FIELD(var_r3, u8 *, 6) = (u8) FIELD(var_r5, u8 *, 6);
                    temp_r6_2 = FIELD(var_r5, u8 *, 7);
                    var_r5 += 8;
                    FIELD(var_r3, u8 *, 7) = temp_r6_2;
                    var_r3 += 8;
                    goto loop_7;
                }
            }
loop_10:
            if (var_r7 < var_r4) {
                temp_r0 = *var_r5;
                var_r5 += 1;
                var_r7 += 1;
                *var_r3 = temp_r0;
                var_r3 += 1;
                goto loop_10;
            }
        }
        if ((u32) temp_r6 <= 7U) {
            switch (temp_r6) {
            case 7:
                var_r4 += 1;
                *var_r3 = *var_r5 & 0xFE;
                var_r3 += 1;
                break;
            case 6:
                var_r4 += 1;
                *var_r3 = *var_r5 & 0xFC;
                var_r3 += 1;
                break;
            case 5:
                var_r4 += 1;
                *var_r3 = *var_r5 & 0xF8;
                var_r3 += 1;
                break;
            case 4:
                var_r4 += 1;
                *var_r3 = *var_r5 & 0xF0;
                var_r3 += 1;
                break;
            case 3:
                var_r4 += 1;
                *var_r3 = *var_r5 & 0xE0;
                var_r3 += 1;
                break;
            case 2:
                var_r4 += 1;
                *var_r3 = *var_r5 & 0xC0;
                var_r3 += 1;
                break;
            case 1:
                var_r4 += 1;
                *var_r3 = *var_r5 & 0x80;
                var_r3 += 1;
                break;
            }
        }
loop_22:
        if (var_r4 < 0x10) {
            *var_r3 = 0;
            var_r3 += 1;
            var_r4 += 1;
            goto loop_22;
        }
    }
}

s32 fn_80090204(u8 *arg0, u8 *arg1, s16 arg2) {
    s16 temp_r5_2;
    s16 var_r6;
    s32 temp_r0_2;
    s32 temp_r0_3;
    s32 temp_r0_4;
    s32 temp_r0_5;
    s32 temp_r0_6;
    s32 temp_r0_7;
    s32 temp_r0_8;
    s32 temp_r3;
    s32 temp_r3_2;
    s32 temp_r3_3;
    s32 temp_r3_4;
    s32 temp_r3_5;
    s32 temp_r3_6;
    s32 temp_r3_7;
    u8 *var_r3;
    u8 *var_r4;
    u8 temp_r0;
    u8 temp_r5;

    var_r3 = arg0;
    var_r4 = arg1;
    if (arg2 <= 0) {
        return 0;
    }
    temp_r5_2 = arg2 % 8;
    var_r6 = (s16) (arg2 / 8);
loop_6:
    if (var_r6 <= 0) {
        if ((u32) temp_r5_2 <= 7U) {
            switch (temp_r5_2) {
            case 0:
                return 0;
            case 1:
                temp_r3 = *var_r3 & 1;
                temp_r0_2 = *var_r4 & 1;
                if (temp_r3 != temp_r0_2) {
                    return temp_r3 - temp_r0_2;
                }
                return 0;
            case 2:
                temp_r3_2 = *var_r3 & 3;
                temp_r0_3 = *var_r4 & 3;
                if (temp_r3_2 != temp_r0_3) {
                    return temp_r3_2 - temp_r0_3;
                }
                return 0;
            case 3:
                temp_r3_3 = *var_r3 & 7;
                temp_r0_4 = *var_r4 & 7;
                if (temp_r3_3 != temp_r0_4) {
                    return temp_r3_3 - temp_r0_4;
                }
                return 0;
            case 4:
                temp_r3_4 = *var_r3 & 0xF;
                temp_r0_5 = *var_r4 & 0xF;
                if (temp_r3_4 != temp_r0_5) {
                    return temp_r3_4 - temp_r0_5;
                }
                return 0;
            case 5:
                temp_r3_5 = *var_r3 & 0x1F;
                temp_r0_6 = *var_r4 & 0x1F;
                if (temp_r3_5 != temp_r0_6) {
                    return temp_r3_5 - temp_r0_6;
                }
                return 0;
            case 6:
                temp_r3_6 = *var_r3 & 0x3F;
                temp_r0_7 = *var_r4 & 0x3F;
                if (temp_r3_6 != temp_r0_7) {
                    return temp_r3_6 - temp_r0_7;
                }
                return 0;
            case 7:
                temp_r3_7 = *var_r3 & 0x7F;
                temp_r0_8 = *var_r4 & 0x7F;
                if (temp_r3_7 != temp_r0_8) {
                    return temp_r3_7 - temp_r0_8;
                }
                return 0;
            }
        } else {
            return 0;
        }
    } else {
        temp_r5 = *var_r3;
        temp_r0 = *var_r4;
        if (temp_r5 != temp_r0) {
            return temp_r5 - temp_r0;
        }
        var_r3 -= 1;
        var_r4 -= 1;
        var_r6 -= 1;
        goto loop_6;
    }
}

s32 fn_800903A8(u8 *arg0, u8 *arg1, s16 arg2) {
    s16 temp_r5_2;
    s16 var_r6;
    s32 temp_r0_2;
    s32 temp_r0_3;
    s32 temp_r0_4;
    s32 temp_r0_5;
    s32 temp_r0_6;
    s32 temp_r0_7;
    s32 temp_r0_8;
    s32 temp_r3;
    s32 temp_r3_2;
    s32 temp_r3_3;
    s32 temp_r3_4;
    s32 temp_r3_5;
    s32 temp_r3_6;
    s32 temp_r3_7;
    u8 *var_r3;
    u8 *var_r4;
    u8 temp_r0;
    u8 temp_r5;

    var_r3 = arg0;
    var_r4 = arg1;
    if (arg2 <= 0) {
        return 0;
    }
    temp_r5_2 = arg2 % 8;
    var_r6 = (s16) (arg2 / 8);
loop_6:
    if (var_r6 <= 0) {
        if ((u32) temp_r5_2 <= 7U) {
            switch (temp_r5_2) {
            case 0:
                return 0;
            case 1:
                temp_r3 = *var_r3 & 0x80;
                temp_r0_2 = *var_r4 & 0x80;
                if (temp_r3 != temp_r0_2) {
                    return temp_r3 - temp_r0_2;
                }
                return 0;
            case 2:
                temp_r3_2 = *var_r3 & 0xC0;
                temp_r0_3 = *var_r4 & 0xC0;
                if (temp_r3_2 != temp_r0_3) {
                    return temp_r3_2 - temp_r0_3;
                }
                return 0;
            case 3:
                temp_r3_3 = *var_r3 & 0xE0;
                temp_r0_4 = *var_r4 & 0xE0;
                if (temp_r3_3 != temp_r0_4) {
                    return temp_r3_3 - temp_r0_4;
                }
                return 0;
            case 4:
                temp_r3_4 = *var_r3 & 0xF0;
                temp_r0_5 = *var_r4 & 0xF0;
                if (temp_r3_4 != temp_r0_5) {
                    return temp_r3_4 - temp_r0_5;
                }
                return 0;
            case 5:
                temp_r3_5 = *var_r3 & 0xF8;
                temp_r0_6 = *var_r4 & 0xF8;
                if (temp_r3_5 != temp_r0_6) {
                    return temp_r3_5 - temp_r0_6;
                }
                return 0;
            case 6:
                temp_r3_6 = *var_r3 & 0xFC;
                temp_r0_7 = *var_r4 & 0xFC;
                if (temp_r3_6 != temp_r0_7) {
                    return temp_r3_6 - temp_r0_7;
                }
                return 0;
            case 7:
                temp_r3_7 = *var_r3 & 0xFE;
                temp_r0_8 = *var_r4 & 0xFE;
                if (temp_r3_7 != temp_r0_8) {
                    return temp_r3_7 - temp_r0_8;
                }
                return 0;
            }
        } else {
            return 0;
        }
    } else {
        temp_r5 = *var_r3;
        temp_r0 = *var_r4;
        if (temp_r5 != temp_r0) {
            return temp_r5 - temp_r0;
        }
        var_r3 += 1;
        var_r4 += 1;
        var_r6 -= 1;
        goto loop_6;
    }
}

s32 fn_8009054C(void) {
    fn_800734B8(&gPktTable);
    gPktTable.mCount = 0;
    return 0;
}

s32 fn_8009058C(void) {
    s16 i;
    u32 addr;
    u8* b;

    fn_800734BC(&gPktTable);
    addr = gPktTable.mPool;
    b = gPktTable.mBufs;
    for (i = 0; i < gPktTable.mCount; i++, b += 0x3C) {
        FIELD(b, u32 *, 0) = addr;
        FIELD(b, s32 *, 4) = 8;
        addr += (u16) gPktTable.mBufSize;
        FIELD(b, s32 *, 8) = gPktTable.mBufSize;
        FIELD(b, s16 *, 0xC) = -1;
        FIELD(b, s16 *, 0xE) = 0;
        FIELD(b, u16 *, 0x10) = gPktTable.mBufSize;
        FIELD(b, s16 *, 0x12) = 0;
        FIELD(b, u16 *, 0x14) = gPktTable.mBufSize;
        FIELD(b, s16 *, 0x16) = 0;
        FIELD(b, s16 *, 0x18) = 0;
        FIELD(b, u16 *, 0x1A) = gPktTable.mBufSize;
        FIELD(b, s16 *, 0x1C) = 0;
        FIELD(b, s16 *, 0x1E) = 0;
        FIELD(b, u16 *, 0x20) = gPktTable.mBufSize;
        FIELD(b, s16 *, 0x22) = 0;
        FIELD(b, s16 *, 0x24) = 0;
        FIELD(b, u16 *, 0x26) = gPktTable.mBufSize;
        FIELD(b, s16 *, 0x28) = 0;
        FIELD(b, s16 *, 0x2A) = 0;
        FIELD(b, u16 *, 0x2C) = gPktTable.mBufSize;
        FIELD(b, s16 *, 0x2E) = 0;
        FIELD(b, s16 *, 0x30) = 0;
        FIELD(b, u16 *, 0x32) = gPktTable.mBufSize;
        FIELD(b, s16 *, 0x34) = 0;
        FIELD(b, s16 *, 0x36) = 0;
        FIELD(b, u16 *, 0x38) = gPktTable.mBufSize;
        FIELD(b, s16 *, 0x3A) = 0;
    }
    return 0;
}

s32 fn_80090698(u8 *arg0) {
    s16 temp_r3_4;
    s16 var_r7;
    s32 temp_r4;
    u32 temp_r0;
    u32 temp_r3;
    u8 temp_r6;
    u8 var_r0;
    u8 *temp_r3_2;
    u8 *temp_r3_3;
    u8 *temp_r8;
    u8 *var_r5;
    u8 *var_r6;

    if ((u8) FIELD(arg0, u8 *, 4) == 4) {
        fn_800738A0(FIELD(arg0, u32 *, 0));
        return 0;
    }
    temp_r3 = FIELD(arg0, u32 *, 0);
    temp_r0 = temp_r3 >> 0x18U;
    temp_r6 = (u8) (temp_r3 >> 0x10U);
    if (((s16) temp_r0 < 0) || ((s16) temp_r6 < 0)) {
        return -1;
    }
    if ((s16) temp_r0 > (s16) FIELD(&lbl_804A2320, s16 *, 0)) {
        return -1;
    }
    if ((s16) temp_r6 > 8) {
        return -1;
    }
    temp_r4 = (s16) temp_r6 * 6;
    temp_r8 = (u8 *) (FIELD(&lbl_804A2320, s32 *, 4) + ((s16) temp_r0 * 0x3C));
    temp_r3_2 = temp_r8 + temp_r4;
    if ((s16) FIELD(temp_r3_2, s16 *, 0xC) == -1) {
        return -1;
    }
    FIELD(temp_r3_2, s16 *, 0xC) = -1;
    temp_r3_3 = temp_r8 + temp_r4;
    FIELD(temp_r8, s32 *, 4) = (s32) (FIELD(temp_r8, s32 *, 4) + 1);
    FIELD(temp_r8, s32 *, 8) = (s32) (FIELD(temp_r8, s32 *, 8) + FIELD(temp_r3_3, u16 *, 0x10));
    if (((s16) temp_r6 == 7) || ((s16) FIELD(temp_r3_3, s16 *, 0x12) != -1)) {
        var_r0 = temp_r6;
    } else {
        var_r0 = (s16) temp_r6 + 1;
    }
    var_r7 = (s16) var_r0 - 1;
    var_r5 = temp_r8 + (var_r7 * 6);
    var_r6 = temp_r8 + ((s16) var_r0 * 6);
loop_21:
    if (var_r7 >= 0) {
        temp_r3_4 = FIELD(var_r5, s16 *, 0xC);
        if (temp_r3_4 <= 0) {
            if (temp_r3_4 == 0) {
                FIELD(var_r5, s16 *, 0xC) = -1;
                FIELD(var_r6, s16 *, 0xC) = 0;
                FIELD(var_r5, u16 *, 0xE) = (u16) FIELD(var_r6, u16 *, 0xE);
                FIELD(var_r5, u16 *, 0x10) = (u16) FIELD(var_r6, u16 *, 0x10);
                FIELD(var_r6, u16 *, 0xE) = (u16) (FIELD(var_r6, u16 *, 0xE) + FIELD(var_r5, u16 *, 0x10));
                FIELD(var_r6, u16 *, 0x10) = 0U;
                goto block_20;
            }
            if (temp_r3_4 == -1) {
                FIELD(var_r6, s16 *, 0xC) = 0;
                FIELD(var_r5, u16 *, 0x10) = (u16) (FIELD(var_r5, u16 *, 0x10) + FIELD(var_r6, u16 *, 0x10));
                FIELD(var_r6, u16 *, 0x10) = 0U;
                FIELD(var_r6, u16 *, 0xE) = (u16) (FIELD(var_r5, u16 *, 0xE) + FIELD(var_r5, u16 *, 0x10));
block_20:
                var_r6 -= 6;
                var_r5 -= 6;
                var_r7 -= 1;
                goto loop_21;
            }
        }
    }
    return 0;
}

s32 fn_80090850(u8 *arg0, s32 arg1, s16 arg2) {
    s16 temp_r9;
    s16 var_r10;
    s16 var_r11;
    s32 temp_r9_2;
    s32 var_r4;
    u32 temp_r3;
    u8 *temp_r7;
    u8 *var_r3;
    u8 *var_r6;

    var_r4 = arg1;
    if (arg2 == 1) {
        temp_r3 = fn_800738D8(var_r4);
        if (temp_r3 == 0U) {
            return -1;
        }
        FIELD(arg0, s8 *, 4) = 4;
        FIELD(arg0, u32 *, 0) = temp_r3;
        return 0;
    }
    if (var_r4 < 0x400) {
        var_r4 = 0x400;
    }
    var_r6 = FIELD(&lbl_804A2320, u8 **, 4);
    var_r10 = 0;
loop_21:
    if (var_r10 >= (s16) FIELD(&lbl_804A2320, s16 *, 0)) {
        return -1;
    }
    if (((s32) FIELD(var_r6, s32 *, 4) != 0) && (var_r4 <= (s32) FIELD(var_r6, s32 *, 8))) {
        var_r3 = var_r6;
        var_r11 = 0;
loop_19:
        if (var_r11 >= 8) {
            goto block_20;
        }
        temp_r9 = FIELD(var_r3, s16 *, 0xC);
        if ((temp_r9 != 0) && (temp_r9 == -1) && ((u16) FIELD(var_r3, u16 *, 0x10) >= (u16) var_r4)) {
            FIELD(arg0, u32 *, 0) = (u32) ((var_r10 << 0x18) + (var_r11 << 0x10));
            temp_r9_2 = var_r11 * 6;
            FIELD(arg0, s8 *, 4) = 2;
            temp_r7 = var_r6 + temp_r9_2;
            FIELD(temp_r7, s16 *, 0xC) = arg2;
            if (((s32) (var_r11 + 1) < 8) && ((FIELD(temp_r7, u16 *, 0x10) - (u16) var_r4) != 0) && ((s16) FIELD(temp_r7, s16 *, 0x12) == 0)) {
                FIELD(temp_r7, s16 *, 0x14) = (s16) (FIELD(temp_r7, u16 *, 0xE) + var_r4);
                FIELD(temp_r7, s16 *, 0x16) = (s16) (FIELD(temp_r7, u16 *, 0x10) - var_r4);
                FIELD(temp_r7, s16 *, 0x12) = -1;
                FIELD(temp_r7, u16 *, 0x10) = (u16) var_r4;
            }
            FIELD(var_r6, s32 *, 4) = (s32) (FIELD(var_r6, s32 *, 4) - 1);
            FIELD(var_r6, s32 *, 8) = (s32) (FIELD(var_r6, s32 *, 8) - FIELD((var_r6 + temp_r9_2), u16 *, 0x10));
            return 0;
        }
        var_r3 += 6;
        var_r11 += 1;
        goto loop_19;
    }
block_20:
    var_r10 += 1;
    var_r6 += 0x3C;
    goto loop_21;
}
