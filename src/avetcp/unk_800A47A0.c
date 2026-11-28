/* AVE-TCP: unk_800A47A0 (m2c draft; see docs/avetcp.md). Names are placeholders.
 * NONMATCHING: m2c draft. */
#include "avetcp/avetcp.h"

/* still largely m2c output: fields are reached by offset */
#define FIELD(expr, type_ptr, offset) (((type_ptr)(expr))[(offset) / sizeof(*(type_ptr)0)])
#define FIELD_B(expr, type_ptr, offset) (*(type_ptr)((s8*)(expr) + (offset)))

extern s16 lbl_804D8B5C;
extern s16 lbl_804D8B60;
extern s32 lbl_804D8CE8;
extern s32 lbl_804D8CEC;
extern s32 lbl_804D8CF0;
extern s32 lbl_804D8CF4;
extern s32 lbl_804D8CF8;
extern s32 lbl_804D8D00;
extern s32 lbl_804D8D04;
extern s32 lbl_804D8D08;
extern s32 lbl_804D8D0C;
extern s32 lbl_804D8D10;
extern s32 lbl_804D8D14;
extern s32 lbl_804D8D18;
extern s32 lbl_804D8D20;
extern s32 lbl_804D8D24;
extern s32 lbl_804D8D34;
extern s32 lbl_804D8D38;
extern s32 lbl_804D8D3C;
extern s32 lbl_804D8D40;
extern u32 lbl_804D8D1C;
extern u32 lbl_804D8D28;
extern u32 lbl_804D8D2C;
extern u32 lbl_804D8D30;
extern u8 lbl_800F5730[];
extern u8 lbl_800F57D8[];
extern void *lbl_804A1FE8[]; /* the PPP lock */
extern u8 lbl_804A9118[];
extern u8 lbl_804D9FA4[];

s32 fn_80073DF8();
s32 fn_80074188();
s32 fn_800741A8();
s32 fn_800741C8();
s16 fn_80074290();
s32 fn_800743CC();
s32 fn_80074774();
s32 fn_80074794();
s32 fn_80074880();
s32 fn_800748A0();
s32 fn_800748C0();
s16 fn_800748E0();
s32 fn_80074900();
s32 fn_80074940();
void * fn_80075B6C();
s16 fn_8007E120();
s16 fn_8007E154();
s16 fn_8007E1D4();

s16 fn_800A47A0(u8 *arg0, u8 *arg1);
s32 fn_800A4B40(u8 *arg0);
s16 fn_800A4C08(u8 *arg0);
s16 fn_800A4E10(void);
s32 fn_800A4F88(u8 *arg0);
void fn_800A51A0(s16 arg0, s16 arg1, u8 *arg2, s16 *arg3, s16 *arg4);
s16 fn_800A5298(u8 *arg0, u8 *arg1, u8 **arg2);
s32 fn_800A54AC(s16 arg0);
s16 fn_800A5788(s32 arg0, s16 arg1);
void fn_800A589C(void);
s32 fn_800A58C0(void);
void fn_800A591C(void);

s16 fn_800A47A0(u8 *arg0, u8 *arg1) {
    s16 sp30;
    s16 sp2E;
    u8 *sp28;
    s32 sp24;
    u16 sp22;
    s32 sp20;
    u16 sp1C;
    s32 sp18;
    u16 sp16;
    s32 sp14;
    u16 sp10;
    s16 var_r21;
    s16 var_r22;
    s16 var_r23;
    s16 var_r24;
    s16 var_r24_2;
    s16 var_r4;
    s32 temp_r23;
    u8 * var_r22_2;
    u8 *var_r27;
    u8 *var_r3;
    u8 *var_r5;
    u8 temp_r0;

    FIELD(FIELD(lbl_804A9118, u8 **, 0), s32 *, 0) = (s32) FIELD(arg1, s32 *, 0x14);
    FIELD(FIELD(lbl_804A9118, u8 **, 0), s32 *, 4) = (s32) FIELD(arg1, s32 *, 0xC);
    FIELD(FIELD(lbl_804A9118, u8 **, 0), s32 *, 8) = (s32) FIELD(arg1, s32 *, 0x10);
    FIELD(FIELD(lbl_804A9118, u8 **, 0), s32 **, 0x10) = (void *)lbl_804D9FA4;
loop_1:
    if ((fn_8007E120(&sp22) == 0) && (sp22 != 0)) {
        if (fn_8007E154(&sp24, 1) == 0) {
            goto loop_1;
        }
    }
    var_r27 = arg0;
loop_5:
    var_r4 = 0;
    var_r5 = var_r27;
    FIELD(FIELD(lbl_804A9118, u8 **, 0x10), s32 *, 0xC) = 0;
    FIELD(FIELD(lbl_804A9118, u8 **, 0x10), s32 *, 8) = 0;
    FIELD(FIELD(lbl_804A9118, u8 **, 0x10), s32 *, 4) = 0;
    FIELD(FIELD(lbl_804A9118, u8 **, 0x10), s32 *, 0) = 0;
    var_r3 = FIELD(lbl_804A9118, u8 **, 0x20);
    if ((u8) *var_r27 == 0) {

    } else {
loop_11:
        temp_r0 = *var_r5;
        var_r5 += 1;
        if (temp_r0 != 0) {
            if (temp_r0 == 0xA) {
                var_r5 += 1;
            } else {
                *var_r3 = temp_r0;
                var_r3 += 1;
                goto loop_11;
            }
        }
        *var_r3 = 0;
        var_r27 = var_r5 - 1;
        var_r4 = 1;
    }
    if (var_r4 != 0) {
        sp28 = FIELD(lbl_804A9118, u8 **, 0x20);
        if (fn_800A5298((u8 *)(sp28), (u8 *)(FIELD(lbl_804A9118, s32 *, 0x24)), (u8 **)((u8*)&sp28)) != 0) {
            var_r24 = 0;
            temp_r23 = FIELD(lbl_804A9118, s32 *, 0x24);
            var_r22_2 = lbl_800F5730 + 0x7C;
loop_18:
            if ((u32) *var_r22_2 != 0U) {
                if (fn_800748A0(temp_r23) != 0) {
                    var_r22_2 += 4;
                    var_r24 += 1;
                    goto loop_18;
                }
            }
            if ((u32) FIELD((lbl_800F5730 + (var_r24 * 4)), u32 *, 0x7C) == 0U) {
                var_r24_2 = -1;
            } else {
                var_r24_2 = (s16) (var_r24 / 2);
            }
            if (var_r24_2 == -1) {
loop_23:
                if ((fn_8007E120(&sp1C) == 0) && (sp1C != 0)) {
                    if (fn_8007E154(&sp20, 1) == 0) {
                        goto loop_23;
                    }
                }
                return 4;
            }
            sp30 = 0;
            var_r21 = 0;
            sp2E = 0;
loop_30:
            if (var_r21 < (s32) *(lbl_800F5730 + (var_r24_2 * 0x14))) {
                if (fn_800A5298((u8 *)(sp28), (u8 *)(FIELD(lbl_804A9118, s32 *, 0x24)), (u8 **)((u8*)&sp28)) != 0) {
                    fn_800A51A0((s16)(var_r24_2), (s16)(var_r21), (u8 *)(FIELD(lbl_804A9118, s32 *, 0x24)), (s16 *)&sp30, (s16 *)&sp2E);
                    var_r21 += 1;
                    goto loop_30;
                }
            }
            switch (var_r24_2) {                    /* irregular */
            case 0:
                var_r22 = fn_800A4F88(arg1 + 0x88);
                break;
            case 1:
                var_r22 = fn_800A4E10();
                break;
            case 2:
                var_r22 = fn_800A4C08(arg1 + 0x88);
                break;
            case 3:
                var_r22 = fn_800A4B40(arg1 + 0x88);
                break;
            case 4:
                lbl_804D8B60 = 9;
                var_r23 = 0;
loop_44:
                if ((s16) lbl_804D8B60 != 2) {
                    if (((s16) lbl_804D8B5C != 0) || ((s16) lbl_804D8B60 != 9)) {
                        var_r23 = 4;
                    } else {
                        fn_80074188(lbl_804A1FE8[0]);
                        fn_800743CC(0x64);
                        fn_800741A8(lbl_804A1FE8[0]);
                        goto loop_44;
                    }
                }
                var_r22 = var_r23;
                break;
            default:
                var_r22 = 4;
                break;
            }
            if (var_r22 != 0) {
loop_52:
                if ((fn_8007E120(&sp16) == 0) && (sp16 != 0)) {
                    if (fn_8007E154(&sp18, 1) == 0) {
                        goto loop_52;
                    }
                }
                return var_r22;
            }
            goto loop_5;
        }
        goto loop_5;
    }
loop_56:
    if ((fn_8007E120(&sp10) == 0) && (sp10 != 0)) {
        if (fn_8007E154(&sp14, 1) == 0) {
            goto loop_56;
        }
    }
    return 0;
}

s32 fn_800A4B40(u8 *arg0) {
    s32 sp10;
    s32 spC;
    s16 *temp_r3;
    u32 var_r30;
    s32 var_r29;

    var_r29 = 0;
    fn_80073DF8(&sp10);
    temp_r3 = *FIELD(lbl_804A9118, s16 ***, 0x10);
    if (temp_r3 == NULL) {
        var_r30 = FIELD(arg0, s16 *, 4) * 0x3E8;
    } else {
        var_r30 = *temp_r3 * 0x3E8;
    }
loop_4:
    if ((s16) lbl_804D8B5C != 0) {
        var_r29 = 4;
    } else {
        fn_80073DF8(&spC);
        if ((u32) (spC - sp10) <= var_r30) {
            fn_80074188(lbl_804A1FE8[0]);
            fn_800743CC(0x64);
            fn_800741A8(lbl_804A1FE8[0]);
            goto loop_4;
        }
    }
    return var_r29;
}

s16 fn_800A4C08(u8 *arg0) {
    s16 *temp_r3;
    s16 var_r0;
    s16 var_r23_2;
    s16 var_r26_2;
    s32 temp_r23;
    s32 var_r23;
    s32 var_r26;
    s32 var_r27;
    u8 * temp_r24;
    u8 * var_r24;
    s8 *temp_r25;
    u8 temp_r0;

    var_r27 = 0;
    var_r26 = 0;
    *FIELD(lbl_804A9118, s8 **, 0x30) = 0;
loop_8:
    if ((u8) *(u8 *)((u8 *)FIELD(FIELD(lbl_804A9118, u8 **, 0x10), s32 *, 0) + var_r26) != 0) {
        var_r23 = 0;
        var_r24 = lbl_800F57D8;
loop_4:
        if ((s8 *) *var_r24 != NULL) {
            if (fn_80074880(*var_r24, FIELD(FIELD(lbl_804A9118, u8 **, 0x10), s32 *, 0) + var_r26, fn_800748E0()) != 0) {
                var_r24 += 4;
                var_r23 += 1;
                goto loop_4;
            }
        }
        temp_r23 = var_r23 * 4;
        temp_r24 = &(lbl_800F57D8)[var_r23];
        if ((s8 *) *temp_r24 == NULL) {
            temp_r0 = *(s32 *)((u8 *)FIELD(FIELD(lbl_804A9118, u8 **, 0x10), s32 *, 0) + var_r26);
            var_r26 += 1;
            *(FIELD(lbl_804A9118, s8 **, 0x30) + var_r27) = temp_r0;
            var_r27 += 1;
        } else {
            fn_80074774(FIELD(lbl_804A9118, s8 **, 0x30) + var_r27, *(s32 *)((u8 *)FIELD(lbl_804A9118, s32 *, 0) + temp_r23));
            var_r27 += fn_800748E0(*(s32 *)((u8 *)FIELD(lbl_804A9118, s32 *, 0) + temp_r23));
            var_r26 += fn_800748E0(*temp_r24);
        }
        goto loop_8;
    }
    *(FIELD(lbl_804A9118, s8 **, 0x30) + var_r27) = 0;
    temp_r3 = FIELD(FIELD(lbl_804A9118, u8 **, 0x10), s16 **, 4);
    if (temp_r3 == NULL) {
        var_r23_2 = FIELD(arg0, s16 *, 4);
    } else {
        var_r23_2 = *temp_r3;
    }
    temp_r25 = FIELD(lbl_804A9118, s8 **, 0x30);
    var_r26_2 = fn_800748E0(FIELD(lbl_804A9118, s8 **, 0x30));
    fn_80073DF8(&lbl_804D8CE8);
    lbl_804D8CEC = var_r23_2 * 0x3E8;
    if (var_r26_2 > (s16) FIELD(lbl_804A9118, s16 *, 0x46)) {
        var_r26_2 = FIELD(lbl_804A9118, s16 *, 0x46);
    }
    if (fn_800A5788(FIELD(lbl_804A9118, s32 *, 0x34), var_r26_2) != 0) {
        var_r0 = -1;
    } else {
loop_18:
        if (fn_80074794(FIELD(lbl_804A9118, s32 *, 0x34), temp_r25, var_r26_2) == 0) {
            var_r0 = 0;
        } else {
            fn_80074900(FIELD(lbl_804A9118, s32 *, 0x34), FIELD(lbl_804A9118, s32 *, 0x34) + 1, var_r26_2 - 1);
            if (fn_800A5788(FIELD(lbl_804A9118, s32 *, 0x34) + (var_r26_2 - 1), 1) != 0) {
                var_r0 = -1;
            } else {
                goto loop_18;
            }
        }
    }
    if (var_r0 != 0) {
        return 4;
    }
    return 0;
}

s16 fn_800A4E10(void) {
    s32 spC;
    u16 sp8;
    s32 temp_r24;
    s32 var_r24;
    s32 var_r26;
    s32 var_r27;
    u8 * temp_r25;
    u8 * var_r25;
    u8 temp_r0;

    var_r27 = 0;
    var_r26 = 0;
    *FIELD(lbl_804A9118, s8 **, 0x2C) = 0;
loop_8:
    if ((u8) *(u8 *)((u8 *)*FIELD(lbl_804A9118, s32 **, 0x10) + var_r26) != 0) {
        var_r24 = 0;
        var_r25 = lbl_800F57D8;
loop_4:
        if ((s8 *) *var_r25 != NULL) {
            if (fn_80074880(*var_r25, *FIELD(lbl_804A9118, s32 **, 0x10) + var_r26, fn_800748E0()) != 0) {
                var_r25 += 4;
                var_r24 += 1;
                goto loop_4;
            }
        }
        temp_r24 = var_r24 * 4;
        temp_r25 = &(lbl_800F57D8)[var_r24];
        if ((s8 *) *temp_r25 == NULL) {
            temp_r0 = *(s32 *)((u8 *)*FIELD(lbl_804A9118, s32 **, 0x10) + var_r26);
            var_r26 += 1;
            *(FIELD(lbl_804A9118, s8 **, 0x2C) + var_r27) = temp_r0;
            var_r27 += 1;
        } else {
            fn_80074774(FIELD(lbl_804A9118, s8 **, 0x2C) + var_r27, *(s32 *)((u8 *)FIELD(lbl_804A9118, s32 *, 0) + temp_r24));
            var_r27 += fn_800748E0(*(s32 *)((u8 *)FIELD(lbl_804A9118, s32 *, 0) + temp_r24));
            var_r26 += fn_800748E0(*temp_r25);
        }
        goto loop_8;
    }
    *(FIELD(lbl_804A9118, s8 **, 0x2C) + var_r27) = 0;
loop_10:
    if ((fn_8007E120(&sp8) == 0) && (sp8 != 0)) {
        if (fn_8007E154(&spC, 1) == 0) {
            goto loop_10;
        }
    }
    if (fn_8007E1D4(FIELD(lbl_804A9118, s8 **, 0x2C), fn_800748E0(FIELD(lbl_804A9118, s8 **, 0x2C))) != 0) {
        return 4;
    }
    return 0;
}

s32 fn_800A4F88(u8 *arg0) {
    s32 sp10;
    u16 spC;
    s32 temp_r22;
    s32 var_r22;
    s32 var_r25;
    u16 var_r26;
    u8 * temp_r23;
    u8 * var_r23;
    u8 temp_r0;
    u8 temp_r4;
    u8 *temp_r3;

    temp_r3 = fn_80075B6C(lbl_804A9118);
    if (temp_r3 == NULL) {
        return -3;
    }
    *FIELD(lbl_804A9118, u8 **, 0x28) = 0;
    if ((s16) FIELD(arg0, s16 *, 0) == 0) {
        if ((u32) FIELD(temp_r3, u32 *, 0xC) != 0U) {
            fn_800748C0(FIELD(lbl_804A9118, u8 **, 0x28));
        }
    } else if ((u32) FIELD(temp_r3, u32 *, 0x10) != 0U) {
        fn_800748C0(FIELD(lbl_804A9118, u8 **, 0x28));
    }
    if ((s16) FIELD(arg0, s16 *, 2) != 0) {
        fn_80074774(FIELD(lbl_804A9118, u8 **, 0x28), FIELD(arg0, s32 *, 0xC));
    }
    var_r26 = fn_800748E0(FIELD(lbl_804A9118, u8 **, 0x28));
    var_r25 = 0;
loop_17:
    if ((u8) *(u8 *)((u8 *)*FIELD(lbl_804A9118, s32 **, 0x10) + var_r25) != 0) {
        var_r22 = 0;
        var_r23 = lbl_800F57D8;
loop_13:
        if ((u8 *) *var_r23 != NULL) {
            if (fn_80074880(*var_r23, *FIELD(lbl_804A9118, s32 **, 0x10) + var_r25, fn_800748E0()) != 0) {
                var_r23 += 4;
                var_r22 += 1;
                goto loop_13;
            }
        }
        temp_r22 = var_r22 * 4;
        temp_r23 = &(lbl_800F57D8)[var_r22];
        if ((u8 *) *temp_r23 == NULL) {
            temp_r0 = *(s32 *)((u8 *)*FIELD(lbl_804A9118, s32 **, 0x10) + var_r25);
            var_r25 += 1;
            FIELD(lbl_804A9118, u8 **, 0x28)[var_r26] = temp_r0;
            var_r26 += 1;
        } else {
            fn_80074774(&FIELD(lbl_804A9118, u8 **, 0x28)[var_r26], *(s32 *)((u8 *)FIELD(lbl_804A9118, s32 *, 0) + temp_r22));
            var_r26 += fn_800748E0(*(s32 *)((u8 *)FIELD(lbl_804A9118, s32 *, 0) + temp_r22));
            var_r25 += fn_800748E0(*temp_r23);
        }
        goto loop_17;
    }
    if ((s32) var_r26 > 0) {
        temp_r4 = FIELD(temp_r3, u8 *, 0x38);
        if (temp_r4 != (u8) FIELD(&FIELD(lbl_804A9118, u8 **, 0x28)[var_r26], u8 *, -1)) {
            FIELD(lbl_804A9118, u8 **, 0x28)[var_r26] = temp_r4;
            var_r26 += 1;
        }
    }
    FIELD(lbl_804A9118, u8 **, 0x28)[var_r26] = 0;
loop_22:
    if ((fn_8007E120(&spC) == 0) && (spC != 0)) {
        if (fn_8007E154(&sp10, 1) == 0) {
            goto loop_22;
        }
    }
    if (fn_8007E1D4(FIELD(lbl_804A9118, u8 **, 0x28), fn_800748E0(FIELD(lbl_804A9118, u8 **, 0x28))) != 0) {
        return 4;
    }
    return fn_800A54AC(FIELD(arg0, s16 *, 4));
}

void fn_800A51A0(s16 arg0, s16 arg1, u8 *arg2, s16 *arg3, s16 *arg4) {
    s16 temp_r26;
    s16 temp_r6;
    s16 var_r3;
    s16 var_r7;
    s32 temp_r25;
    s32 temp_r31;
    s32 temp_r5;
    u8 temp_r0;
    u8 *temp_r27;

    temp_r31 = arg1 * 4;
    temp_r27 = lbl_800F5730 + (arg0 * 0x14) + temp_r31;
    if ((s32) FIELD(temp_r27, s32 *, 4) == 0) {
        temp_r26 = *arg3;
        temp_r25 = FIELD(lbl_804A9118, s32 *, 8) + (temp_r26 * FIELD(lbl_804A9118, s16 *, 0xE));
        fn_800748C0(temp_r25, arg2);
        *(s32 *)((u8 *)FIELD(lbl_804A9118, s32 *, 0x10) + temp_r31) = temp_r25;
        *arg3 = temp_r26 + 1;
    }
    if ((s32) FIELD(temp_r27, s32 *, 4) == 1) {
        temp_r6 = *arg4;
        var_r3 = 0;
        var_r7 = 0;
loop_5:
        temp_r0 = *(arg2 + var_r3);
        if (temp_r0 != 0) {
            var_r7 = (temp_r0 + (var_r7 * 0xA)) - 0x30;
            var_r3 += 1;
            goto loop_5;
        }
        temp_r5 = temp_r6 * 2;
        *(s16 *)((u8 *)FIELD(lbl_804A9118, s32 *, 0x18) + temp_r5) = var_r7;
        *(s32 *)((u8 *)FIELD(lbl_804A9118, s32 *, 0x10) + temp_r31) = FIELD(lbl_804A9118, s32 *, 0x18) + temp_r5;
        *arg4 = temp_r6 + 1;
    }
}

s16 fn_800A5298(u8 *arg0, u8 *arg1, u8 **arg2) {
    s16 var_r6;
    s16 var_r6_2;
    s32 var_r7_2;
    s32 var_r8;
    u8 *temp_r3;
    u8 *var_r3;
    u8 *var_r3_2;
    u8 *var_r4;
    u8 *var_r4_2;
    u8 *var_r7;
    u8 temp_r0;
    u8 temp_r0_2;
    u8 temp_r0_3;
    u8 temp_r0_4;
    u8 temp_r6;

    var_r4 = arg1;
    var_r7 = arg0;
    var_r6 = 0;
loop_2:
    temp_r0 = *var_r7;
    var_r7 += 1;
    if (temp_r0 == 0x20) {
        var_r6 += 1;
        goto loop_2;
    }
    var_r3 = arg0 + var_r6;
    temp_r0_2 = *var_r3;
    if (temp_r0_2 == 0) {
        return 0;
    }
    if (temp_r0_2 == 0x22) {
        var_r7_2 = 0;
        var_r8 = 0;
        var_r3 += 1;
loop_34:
        temp_r6 = *var_r3;
        var_r3 += 1;
        if (temp_r6 != 0) {
            if (temp_r6 == 0xA) {

            } else {
                if (var_r8 != 0) {
                    if ((temp_r6 >= 0x30U) && (temp_r6 <= 0x39U)) {
                        var_r8 -= 1;
                        if (var_r8 == 0) {
                            *var_r4 = temp_r6;
                            var_r4 += 1;
                        }
                    } else if ((temp_r6 >= 0x61U) && (temp_r6 <= 0x66U)) {
                        var_r8 -= 1;
                        if (var_r8 == 0) {
                            *var_r4 = temp_r6;
                            var_r4 += 1;
                        }
                    } else {
                        var_r8 = 0;
                    }
                    goto loop_34;
                }
                if (var_r7_2 != 0) {
                    switch (temp_r6) {              /* irregular */
                    case 0x72:
                        *var_r4 = 0xD;
                        var_r4 += 1;
                        break;
                    case 0x6E:
                        *var_r4 = 0xA;
                        var_r4 += 1;
                        break;
                    case 0x5C:
                        *var_r4 = 0x5C;
                        var_r4 += 1;
                        break;
                    case 0x22:
                        *var_r4 = 0x22;
                        var_r4 += 1;
                        break;
                    case 0x78:
                        var_r8 = 2;
                        break;
                    }
                    var_r7_2 = 0;
                    goto loop_34;
                }
                if (temp_r6 == 0x5C) {
                    var_r7_2 = 1;
                    goto loop_34;
                }
                if (temp_r6 == 0x22) {
                    var_r3 += 1;
                } else {
                    *var_r4 = temp_r6;
                    var_r4 += 1;
                    goto loop_34;
                }
            }
        }
    } else {
loop_42:
        temp_r0_3 = *var_r3;
        var_r3 += 1;
        if ((temp_r0_3 != 0) && (temp_r0_3 != 0xA)) {
            if ((temp_r0_3 != 0x20) && (temp_r0_3 != 0x2C) && (temp_r0_3 != 0x22)) {
                *var_r4 = temp_r0_3;
                var_r4 += 1;
                goto loop_42;
            }
        }
    }
    var_r6_2 = 0;
    *var_r4 = 0;
    temp_r3 = var_r3 - 1;
    var_r4_2 = temp_r3;
loop_46:
    temp_r0_4 = *var_r4_2;
    var_r4_2 += 1;
    if (temp_r0_4 == 0x20) {
        var_r6_2 += 1;
        goto loop_46;
    }
    var_r3_2 = temp_r3 + var_r6_2;
    if ((u8) *var_r3_2 == 0x2C) {
        var_r3_2 += 1;
    }
    *arg2 = var_r3_2;
    return 1;
}

s32 fn_800A54AC(s16 arg0) {
    s16 var_r4;
    s32 temp_r3_2;
    s32 temp_r3_3;
    s32 temp_r3_4;
    s32 temp_r3_5;
    s32 temp_r3_6;
    s32 temp_r3_7;
    s32 var_r28;
    u8 *var_r3;
    u8 *var_r4_2;
    u8 temp_r0;
    u8 temp_r3_8;
    u8 *temp_r3;

    temp_r3 = fn_80075B6C();
    if (temp_r3 == NULL) {
        return 1;
    }
    fn_80073DF8(&lbl_804D8CE8);
    if (arg0 == 0x7FFF) {
        lbl_804D8CEC = -1;
    } else {
        lbl_804D8CEC = arg0 * 0x3E8;
    }
    fn_80074940(FIELD(lbl_804A9118, u8 **, 0x38), 0, FIELD(lbl_804A9118, s16 *, 0x48));
loop_6:
    fn_80074900(FIELD(lbl_804A9118, u8 **, 0x38), FIELD(lbl_804A9118, u8 **, 0x38) + 1, FIELD(lbl_804A9118, s16 *, 0x48) - 1);
    if (fn_800A5788((s32)(&FIELD(&FIELD(lbl_804A9118, u8 **, 0x38)[FIELD(lbl_804A9118, s16 *, 0x48)], u8 *, -1)), (s16)(1)) != 0) {
        return 4;
    }
    temp_r3_2 = fn_800748E0(FIELD(temp_r3, s32 *, 0x1C));
    if (fn_80074794(&FIELD(lbl_804A9118, u8 **, 0x38)[FIELD(lbl_804A9118, s16 *, 0x48)] - temp_r3_2, FIELD(temp_r3, s32 *, 0x1C), temp_r3_2) != 0) {
        temp_r3_3 = fn_800748E0(FIELD(temp_r3, s32 *, 0x20));
        if (fn_80074794(&FIELD(lbl_804A9118, u8 **, 0x38)[FIELD(lbl_804A9118, s16 *, 0x48)] - temp_r3_3, FIELD(temp_r3, s32 *, 0x20), temp_r3_3) == 0) {
            return 2;
        }
        temp_r3_4 = fn_800748E0(FIELD(temp_r3, s32 *, 0x24));
        if (fn_80074794(&FIELD(lbl_804A9118, u8 **, 0x38)[FIELD(lbl_804A9118, s16 *, 0x48)] - temp_r3_4, FIELD(temp_r3, s32 *, 0x24), temp_r3_4) == 0) {
            return 2;
        }
        temp_r3_5 = fn_800748E0(FIELD(temp_r3, s32 *, 0x28));
        if (fn_80074794(&FIELD(lbl_804A9118, u8 **, 0x38)[FIELD(lbl_804A9118, s16 *, 0x48)] - temp_r3_5, FIELD(temp_r3, s32 *, 0x28), temp_r3_5) == 0) {
            return 2;
        }
        temp_r3_6 = fn_800748E0(FIELD(temp_r3, s32 *, 0x2C));
        if (fn_80074794(&FIELD(lbl_804A9118, u8 **, 0x38)[FIELD(lbl_804A9118, s16 *, 0x48)] - temp_r3_6, FIELD(temp_r3, s32 *, 0x2C), temp_r3_6) == 0) {
            return 3;
        }
        temp_r3_7 = fn_800748E0(FIELD(temp_r3, s32 *, 0x30));
        if (fn_80074794(&FIELD(lbl_804A9118, u8 **, 0x38)[FIELD(lbl_804A9118, s16 *, 0x48)] - temp_r3_7, FIELD(temp_r3, s32 *, 0x30), temp_r3_7) == 0) {
            return 3;
        }
        goto loop_6;
    }
    if ((s16) FIELD(temp_r3, s16 *, 8) != 0) {
        lbl_804D8CF4 = 0;
        var_r28 = 0;
loop_25:
        if (var_r28 >= (s32) (FIELD(lbl_804A9118, s16 *, 0x48) - 1)) {
            goto block_26;
        }
        if (fn_800A5788((s32)(&FIELD(lbl_804A9118, u8 **, 0x38)[var_r28]), (s16)(1)) != 0) {
            return 4;
        }
        if ((u8) FIELD(temp_r3, u8 *, 0x38) != (u8) FIELD(lbl_804A9118, u8 **, 0x38)[var_r28]) {
            var_r28 += 1;
            goto loop_25;
        }
block_26:
        var_r4 = 0;
        FIELD(lbl_804A9118, u8 **, 0x38)[var_r28] = 0;
        var_r3 = FIELD(lbl_804A9118, u8 **, 0x38);
loop_28:
        temp_r0 = *var_r3;
        var_r3 += 1;
        if (temp_r0 == 0x20) {
            var_r4 += 1;
            goto loop_28;
        }
        var_r4_2 = &FIELD(lbl_804A9118, u8 **, 0x38)[var_r4];
loop_30:
        temp_r3_8 = *var_r4_2;
        var_r4_2 += 1;
        if (((s32) temp_r3_8 >= 0x30) && ((s32) temp_r3_8 <= 0x39)) {
            lbl_804D8CF4 = (temp_r3_8 + (lbl_804D8CF4 * 0xA)) - 0x30;
            goto loop_30;
        }
        goto block_33;
    }
block_33:
    lbl_804D8CF0 = lbl_804D8CF4;
    return 0;
}

s16 fn_800A5788(s32 arg0, s16 arg1) {
    u16 sp18;
    s32 sp14;
    s16 var_r29;
    s32 var_r28;
    u16 var_r30;

    var_r29 = arg1;
    var_r28 = arg0;
loop_13:
    if (var_r29 <= 0) {
        return 0;
    }
    fn_8007E120(&sp18);
    var_r30 = sp18;
    if (var_r30 != 0) {
        if (var_r29 < (s32) var_r30) {
            var_r30 = (u16) var_r29;
        }
        if (fn_8007E154(var_r28, var_r30) == 0) {
            var_r28 += var_r30;
            var_r29 -= var_r30;
            goto loop_13;
        }
        goto block_6;
    }
block_6:
    fn_80073DF8(&sp14);
    if (((s16) lbl_804D8B5C != 0) || ((u32) lbl_804D8CEC == 0U)) {
        lbl_804D8CEC = 0U;
        return -1;
    }
    if (((u32) (lbl_804D8CEC + 0x10000) != -1U) && ((u32) (sp14 - lbl_804D8CE8) > (u32) lbl_804D8CEC)) {
        lbl_804D8CEC = 0U;
        return -1;
    }
    fn_80074188(lbl_804A1FE8[0]);
    fn_800743CC(0x64);
    fn_800741A8(lbl_804A1FE8[0]);
    goto loop_13;
}

void fn_800A589C(void) {
    fn_800741C8(lbl_804D8D18);
}

s32 fn_800A58C0(void) {
    lbl_804D8D04 = lbl_804D8CF8;
    lbl_804D8D08 = lbl_804D8CF8;
    lbl_804D8D0C = lbl_804D8CF8;
    lbl_804D8D10 = lbl_804D8CF8 + lbl_804D8D00;
    lbl_804D8D14 = lbl_804D8D00;
    if (fn_80074290(&lbl_804D8D18, lbl_804D8CF8, lbl_804D8D00) < 0) {
        return -1;
    }
    fn_800A591C();
    return 0;
}

void fn_800A591C(void) {
    lbl_804D8D24 = 0;
    lbl_804D8D3C = 0;
    lbl_804D8D40 = 0;
    if ((u32) lbl_804D8D1C != 0U) {
        lbl_804D8D28 = lbl_804D8D1C;
        lbl_804D8D2C = lbl_804D8D1C;
        lbl_804D8D30 = lbl_804D8D1C;
        lbl_804D8D34 = lbl_804D8D1C + lbl_804D8D20;
        lbl_804D8D38 = lbl_804D8D20;
        return;
    }
    lbl_804D8D28 = 0U;
    lbl_804D8D2C = 0U;
    lbl_804D8D30 = 0U;
    lbl_804D8D34 = 0;
    lbl_804D8D38 = 0;
}
