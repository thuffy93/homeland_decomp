/* AVE-TCP: unk_80081C8C (m2c draft; see docs/avetcp.md). Names are placeholders.
 * NONMATCHING: m2c draft. */
#include "avetcp/avetcp.h"

/* still largely m2c output: fields are reached by offset */
#define FIELD(expr, type_ptr, offset) (((type_ptr)(expr))[(offset) / sizeof(*(type_ptr)0)])
#define FIELD_B(expr, type_ptr, offset) (*(type_ptr)((s8*)(expr) + (offset)))

extern s16 lbl_804D8BD0;
extern s16 lbl_804D8BDC;
extern s16 lbl_804D8BDE;
extern s16 lbl_804D8BE0;
extern s16 lbl_804D8BEC;
extern u8 * lbl_804D8BE4;
extern u8 * lbl_804D8BE8;
extern u8 lbl_804A21F8[];
extern u8 lbl_804D8BD4[4];

s16 GetEtherLinkState();
s32 dix_init();
s32 dix_term();
s32 fn_80073504();
s32 fn_80073514();
s16 fn_800736B4();
s32 fn_80074920();
s32 fn_80074940();
s32 fn_800818FC();
s32 fn_80081BF8();
void * fn_80081C44();
s32 fn_80084B30();
s16 fn_80084E00();
s16 fn_80084E84();
s32 fn_80085010(s16 n, s32 a);
s32 fn_80085090(s16 n, s32 a, s32 b, s32 c);
s32 fn_80094C80();
s32 fn_80094D08();
s32 fn_80094F64();
s32 fn_80094FD4();

s32 fn_80081C8C(s16 arg0);
void fn_80081DA0(void);
s32 fn_800821D4(void);
void fn_80082234(void);
s32 fn_80082254(s16 arg0, s32 arg1);
s32 fn_80082274(s16 arg0, s32 arg1);
s32 fn_80082294(s16 arg0);
s16 fn_80082344(s16 arg0, u8 *arg1, u8 *arg2);
s16 fn_80082364(s16 arg0, s16 arg1, s16 arg2, s16 arg3, s16 arg4, u32 arg5, s8 arg6, u32 arg7);
s32 fn_80082384(void);
s32 fn_800824DC(u8 *arg0, s16 arg1, s16 arg2, s16 arg3);
void fn_80082750(void);
s16 fn_80082838(s16 arg0, u8 *arg1, u8 *arg2);
s32 fn_80082AFC(s16 arg0, s32 arg1);
s32 fn_80082C34(s16 arg0, s32 arg1);
s16 fn_80082DBC(s16 arg0, s16 arg1, s16 arg2, s16 arg3, s16 arg4, u32 arg5, s8 arg6, u32 arg7);
void fn_80082F70(u8 *arg0, u8 *arg1);
u8 *fn_800830D0(u8 *arg0, u8 *arg1);
s16 fn_800831BC(u8 *arg0, u8 *arg1, s32 arg2);
s32 fn_80083298(s16 arg0);
u8 *fn_80083338(u8 *arg0, s16 arg1);
u8 *fn_800833C0(s32 arg0, s32 arg1, u8 arg2, u32 arg3, u8 arg4, u32 arg5, s16 arg6);
u8 *fn_8008364C(s16 arg0);
u8 *fn_800836B0(void);
void fn_800836E4(void);
void fn_80083704(void);

s32 fn_80081C8C(s16 arg0) {
    s16 temp_r31;
    s16 var_r0;
    u8 *var_r4;

    if ((s16) lbl_804D8BE0 == 3) {
        fn_80094C80(fn_80081DA0);
        return -9;
    }
    if (arg0 != (s16) lbl_804D8BD0) {
        return -2;
    }
    if ((s16) lbl_804D8BE0 != 2) {
        if ((s16) lbl_804D8BE0 < 2) {

        }
    } else {
        temp_r31 = lbl_804D8BDE;
        if ((temp_r31 >= 0) && (temp_r31 < (s16) FIELD(lbl_804A21F8, s16 *, 2))) {
            var_r0 = 1;
        } else {
            var_r0 = -1;
        }
        if (var_r0 >= 0) {
            var_r4 = (u8 *) (FIELD(lbl_804A21F8, s32 *, 0x14) + (temp_r31 << 5));
        } else {
            var_r4 = NULL;
        }
        if ((var_r4 != NULL) && ((s16) FIELD(var_r4, s16 *, 0) != 0)) {
            fn_80085010(FIELD(var_r4, s16 *, 2), FIELD(var_r4, s16 *, 6));
            fn_80083298(temp_r31);
        }
    }
    lbl_804D8BD8(-0xA, 0);
    lbl_804D8BE0 = 3;
    fn_80094C80(fn_80081DA0);
    return 0;
}

void fn_80081DA0(void) {
    s32 sp30;
    u8 *sp14;
    u8 *sp18;
    u8 *sp1C;
    u8 *sp24;
    s16 sp10;
    s16 temp_r29;
    s16 temp_r29_2;
    s16 temp_r30;
    s16 temp_r3;
    s16 var_r0;
    s16 var_r0_3;
    s16 var_r0_4;
    s16 var_r0_5;
    u8 * temp_r3_2;
    u8 *temp_r30_2;
    u32 var_r0_2;
    u8 *var_r4;
    u8 *var_r4_2;
    u8 *var_r4_3;

    switch ((s16) lbl_804D8BE0) {                   /* irregular */
    case 0:
        lbl_804D8BEC = 0xFA0;
        lbl_804D8BE0 = 1;
        /* fallthrough */
    case 1:
        if (GetEtherLinkState() == 1) {
            temp_r3 = fn_80082DBC((s16)(lbl_804D8BD0), (s16)(-1), (s16)(1), (s16)(0x800), (s16)(-1), (u32)(0), (s8)(4), (u32)(lbl_804D8BD4));
            if (temp_r3 < 0) {
                lbl_804D8BD8(-2, NULL);
                lbl_804D8BE0 = 3;
                return;
            }
            lbl_804D8BDE = temp_r3;
            if ((temp_r3 >= 0) && (temp_r3 < (s16) FIELD(lbl_804A21F8, s16 *, 2))) {
                var_r0 = 1;
            } else {
                var_r0 = -1;
            }
            if (var_r0 >= 0) {
                var_r0_2 = (u32) (FIELD(lbl_804A21F8, s32 *, 0x14) + (temp_r3 << 5));
            } else {
                var_r0_2 = NULL;
            }
            lbl_804D8BE4 = (u8 *) (var_r0_2);
            if (var_r0_2 == NULL) {
                lbl_804D8BD8(-0x113, NULL);
                temp_r30 = lbl_804D8BDE;
                if ((temp_r30 >= 0) && (temp_r30 < (s16) FIELD(lbl_804A21F8, s16 *, 2))) {
                    var_r0_3 = 1;
                } else {
                    var_r0_3 = -1;
                }
                if (var_r0_3 >= 0) {
                    var_r4 = (u8 *) (FIELD(lbl_804A21F8, s32 *, 0x14) + (temp_r30 << 5));
                } else {
                    var_r4 = NULL;
                }
                if ((var_r4 != NULL) && ((s16) FIELD(var_r4, s16 *, 0) != 0)) {
                    fn_80085010(FIELD(var_r4, s16 *, 2), FIELD(var_r4, s16 *, 6));
                    fn_80083298(temp_r30);
                }
                lbl_804D8BE0 = 3;
                return;
            }
            fn_80074940(&sp30, 0, 6);
            lbl_804D8BE8 = fn_800833C0((s32)(lbl_804D8BD0), (s32)(FIELD(lbl_804D8BE4, s16 *, 4)), (u8)(FIELD(lbl_804D8BE4, u8 *, 0xF)), (u32)(lbl_804D8BD4), (u8)(FIELD(lbl_804D8BE4, u8 *, 0xE)), (u32)((u8*)&sp30), (s16)(1));
            FIELD(lbl_804D8BE8, s32 *, 8) = 0;
            temp_r30_2 = fn_80083338((u8 *)((u8*)&sp10), (s16)(lbl_804D8BD0));
            if (((u32) sp10 != -1U) && (temp_r30_2 != NULL)) {
                temp_r3_2 = fn_800830D0((u8 *)((u8*)&sp14), (u8 *)(temp_r30_2));
                if (temp_r3_2 != 0U) {
                    FIELD(sp14, s16 *, 6) = 1;
                    fn_80074960(sp1C, temp_r30_2 + 0x18, FIELD(temp_r30_2, u8 *, 0xF));
                    fn_80074960(sp24, temp_r30_2 + 0x18, FIELD(temp_r30_2, u8 *, 0xF));
                    fn_80074960(sp18, temp_r30_2 + 0x12, FIELD(temp_r30_2, u8 *, 0xE));
                    fn_80084B30(FIELD(temp_r30_2, s16 *, 2), FIELD(temp_r30_2, s16 *, 6), 1, 0, temp_r3_2);
                    if (temp_r3_2 != 0U) {
                        fn_80081BF8(temp_r3_2);
                    }
                }
            }
            FIELD(lbl_804D8BE8, s16 *, 2) = (s16) FIELD(lbl_804A21F8, s16 *, 0xC);
            lbl_804D8BE0 = 2;
            lbl_804D8BEC = lbl_804D8BDC;
            return;
        }
        lbl_804D8BEC -= 0xC8;
        if ((s16) lbl_804D8BEC <= 0) {
            lbl_804D8BD8(-0x113, NULL);
            lbl_804D8BE0 = 3;
            return;
        }
        return;
    case 2:
        if ((s16) FIELD(lbl_804D8BE8, s16 *, 0) == 2) {
            lbl_804D8BD8(1, lbl_804D8BE8 + 0xC);
            temp_r29 = lbl_804D8BDE;
            if ((temp_r29 >= 0) && (temp_r29 < (s16) FIELD(lbl_804A21F8, s16 *, 2))) {
                var_r0_4 = 1;
            } else {
                var_r0_4 = -1;
            }
            if (var_r0_4 >= 0) {
                var_r4_2 = (u8 *) (FIELD(lbl_804A21F8, s32 *, 0x14) + (temp_r29 << 5));
            } else {
                var_r4_2 = NULL;
            }
            if ((var_r4_2 != NULL) && ((s16) FIELD(var_r4_2, s16 *, 0) != 0)) {
                fn_80085010(FIELD(var_r4_2, s16 *, 2), FIELD(var_r4_2, s16 *, 6));
                fn_80083298(temp_r29);
            }
            lbl_804D8BE0 = 3;
            return;
        }
        lbl_804D8BEC -= 0xC8;
        if ((s16) lbl_804D8BEC <= 0) {
            lbl_804D8BD8(0, NULL);
            temp_r29_2 = lbl_804D8BDE;
            if ((temp_r29_2 >= 0) && (temp_r29_2 < (s16) FIELD(lbl_804A21F8, s16 *, 2))) {
                var_r0_5 = 1;
            } else {
                var_r0_5 = -1;
            }
            if (var_r0_5 >= 0) {
                var_r4_3 = (u8 *) (FIELD(lbl_804A21F8, s32 *, 0x14) + (temp_r29_2 << 5));
            } else {
                var_r4_3 = NULL;
            }
            if ((var_r4_3 != NULL) && ((s16) FIELD(var_r4_3, s16 *, 0) != 0)) {
                fn_80085010(FIELD(var_r4_3, s16 *, 2), FIELD(var_r4_3, s16 *, 6));
                fn_80083298(temp_r29_2);
            }
            lbl_804D8BE0 = 3;
        }
        break;
    }
}

s32 fn_800821D4(void) {
    u8 *p = lbl_804A21F8;
    u8 *fill; /* frame filler: the original's frame is 8 bytes bigger */

    fn_80094F64(0x806);
    fn_80094C80(fn_80082750);
    fn_80073504(p);
    ((s16 *) p)[0] = 0;
    ((s16 *) p)[1] = 0;
    ((s16 *) p)[2] = 0;
    ((s16 *) p)[4] = 0;
    return 0;
}

void fn_80082234(void) {
    fn_80082384();
}

s32 fn_80082254(s16 arg0, s32 arg1) {
    return fn_80082AFC(arg0, arg1);
}

s32 fn_80082274(s16 arg0, s32 arg1) {
    return fn_80082C34(arg0, arg1);
}

s32 fn_80082294(s16 arg0) {
    s16 var_r0;
    u8 *var_r4;

    if ((arg0 >= 0) && (arg0 < (s16) FIELD(lbl_804A21F8, s16 *, 2))) {
        var_r0 = 1;
    } else {
        var_r0 = -1;
    }
    if (var_r0 >= 0) {
        var_r4 = (u8 *) (FIELD(lbl_804A21F8, s32 *, 0x14) + (arg0 << 5));
    } else {
        var_r4 = NULL;
    }
    if (var_r4 == NULL) {
        return -2;
    }
    if ((s16) FIELD(var_r4, s16 *, 0) == 0) {
        return -2;
    }
    fn_80085010(FIELD(var_r4, s16 *, 2), FIELD(var_r4, s16 *, 6));
    fn_80083298(arg0);
    return 0;
}

s16 fn_80082344(s16 arg0, u8 *arg1, u8 *arg2) {
    return fn_80082838(arg0, arg1, arg2);
}

s16 fn_80082364(s16 arg0, s16 arg1, s16 arg2, s16 arg3, s16 arg4, u32 arg5, s8 arg6, u32 arg7) {
    return fn_80082DBC(arg0, arg1, arg2, arg3, arg4, arg5, arg6, arg7);
}

s32 fn_80082384(void) {
    s16 var_r28;
    s16 var_r29_2;
    s16 var_r29_3;
    s16 var_r31_2;
    s32 var_r27;
    u8 *var_r28_2;
    u8 *var_r28_3;
    u8 *var_r29;
    u8 *var_r31;

    if (fn_800736B4(4) != 0) {
        return -9;
    }
    fn_80073514(lbl_804A21F8);
    var_r28 = FIELD(lbl_804A21F8, s16 *, 0);
    var_r29 = FIELD(lbl_804A21F8, u8 **, 0x10);
loop_4:
    if (var_r28 > 0) {
        fn_80074940(var_r29, 0, 0x18);
        FIELD(var_r29, s16 *, 0) = 0;
        var_r28 -= 1;
        FIELD(var_r29, s32 *, 8) = 0;
        var_r29 += 0x18;
        goto loop_4;
    }
    var_r29_2 = FIELD(lbl_804A21F8, s16 *, 2);
    var_r31 = FIELD(lbl_804A21F8, u8 **, 0x14);
loop_7:
    if (var_r29_2 > 0) {
        fn_80074940(var_r31, 0, 0x20);
        var_r31 += 0x20;
        var_r29_2 -= 1;
        goto loop_7;
    }
    var_r29_3 = FIELD(lbl_804A21F8, s16 *, 4);
    var_r28_2 = FIELD(lbl_804A21F8, u8 **, 0x1C);
    var_r27 = FIELD(lbl_804A21F8, s32 *, 0x20);
loop_10:
    if (var_r29_3 > 0) {
        fn_80074940(var_r28_2, 0, 0x10);
        var_r29_3 -= 1;
        FIELD(var_r28_2, s16 *, 8) = (s16) FIELD(lbl_804A21F8, s16 *, 6);
        FIELD(var_r28_2, s32 *, 0xC) = var_r27;
        var_r28_2 += 0x10;
        var_r27 += FIELD(lbl_804A21F8, s16 *, 6);
        goto loop_10;
    }
    var_r31_2 = FIELD(lbl_804A21F8, s16 *, 8);
    var_r28_3 = FIELD(lbl_804A21F8, u8 **, 0x18);
loop_13:
    if (var_r31_2 > 0) {
        fn_80074940(var_r28_3, 0, 0xC);
        var_r28_3 += 0xC;
        var_r31_2 -= 1;
        goto loop_13;
    }
    fn_80094FD4(0x806, fn_800824DC);
    fn_80094D08(0xEA60, 1, fn_80082750);
    lbl_804D8BE0 = 3;
    return 0;
}

s32 fn_800824DC(u8 *arg0, s16 arg1, s16 arg2, s16 arg3) {
    u8 * sp40;
    u8 *sp3C;
    u8 * sp38;
    u8 * sp34;
    u8 *sp30;
    s32 sp28;
    u8 *sp14;
    u8 *sp18;
    u8 *sp1C;
    u8 *sp20;
    u8 *sp24;
    u8 * temp_r3;
    u8 * temp_r3_2;
    s16 var_r0;
    s16 var_r27;
    s16 var_r7;
    u16 temp_r0;
    u8 * temp_r3_4;
    u8 temp_r26;
    u8 *temp_r3_3;
    u8 *var_r29;
    u8 *var_r31;

    if (arg1 < 8) {
        return -1;
    }
    if (arg2 < 0) {
        return -1;
    }
    if (arg2 < 0) {
        var_r29 = NULL;
    } else {
        var_r29 = FIELD(lbl_804A21F8, u8 **, 0x14);
        var_r7 = 0;
loop_12:
        if (var_r7 >= (s16) FIELD(lbl_804A21F8, s16 *, 2)) {
            var_r29 = NULL;
        } else if (((s16) FIELD(var_r29, s16 *, 0) == 1) && ((s16) FIELD(var_r29, s16 *, 2) == arg2) && ((s16) FIELD(var_r29, s16 *, 6) == arg3)) {

        } else {
            var_r7 += 1;
            var_r29 += 0x20;
            goto loop_12;
        }
    }
    if (var_r29 == NULL) {
        return -1;
    }
    if ((fn_80074920(var_r29 + 0xA, (s32 *)6) == 0) && ((temp_r0 = FIELD(arg0, u16 *, 6), ((temp_r0 == 1) != 0)) || (temp_r0 == 2))) {
        var_r0 = 1;
    } else {
        var_r0 = -1;
    }
    if (var_r0 < 0) {
        return -1;
    }
    sp30 = arg0;
    temp_r3 = arg0 + 8;
    sp34 = temp_r3;
    temp_r3_2 = temp_r3 + FIELD(var_r29, u8 *, 0xE);
    sp38 = temp_r3_2;
    temp_r3_3 = temp_r3_2 + FIELD(var_r29, u8 *, 0xF);
    sp3C = temp_r3_3;
    sp40 = temp_r3_3 + FIELD(var_r29, u8 *, 0xE);
    var_r27 = FIELD(lbl_804A21F8, s16 *, 0);
    temp_r26 = FIELD(var_r29, u8 *, 0xF);
    var_r31 = FIELD(lbl_804A21F8, u8 **, 0x10);
loop_29:
    if (var_r27 <= 0) {
        var_r31 = NULL;
    } else if (((u8) FIELD(var_r31, u8 *, 5) == temp_r26) && ((s16) FIELD(var_r31, s16 *, 0) != 0) && (fn_80074920(var_r31 + 0x12, sp38) == 0)) {

    } else {
        var_r27 -= 1;
        var_r31 += 0x18;
        goto loop_29;
    }
    if (var_r31 != NULL) {
        fn_800833C0((s32)(FIELD(var_r29, s16 *, 2)), (s32)(FIELD(var_r29, s16 *, 4)), (u8)(FIELD(var_r29, u8 *, 0xF)), (u32)(sp38), (u8)(FIELD(var_r29, u8 *, 0xE)), (u32)(sp34), (s16)(2));
    }
    if (((u16) FIELD(arg0, u16 *, 6) == 1) && (fn_800831BC((u8 *)(var_r29), (u8 *)((u8*)&sp30), (s32)((u8*)&sp28)) > 0)) {
        temp_r3_4 = fn_800830D0((u8 *)((u8*)&sp14), (u8 *)(var_r29));
        if (temp_r3_4 != 0U) {
            FIELD(sp14, s16 *, 6) = 2;
            fn_80074960(sp18, &sp28, FIELD(var_r29, u8 *, 0xE));
            fn_80074960(sp20, sp34, FIELD(var_r29, u8 *, 0xE));
            fn_80074960(sp1C, sp40, FIELD(var_r29, u8 *, 0xF));
            fn_80074960(sp24, sp38, FIELD(var_r29, u8 *, 0xF));
            fn_80084B30(FIELD(var_r29, s16 *, 2), arg3, 0, sp34, temp_r3_4);
            if (temp_r3_4 != 0U) {
                fn_80081BF8(temp_r3_4);
            }
        }
    }
    return 0;
}

void fn_80082750(void) {
    s16 temp_r0;
    s16 temp_r3;
    s16 var_r30;
    s32 temp_cr0_eq;
    u8 *temp_r3_2;
    u8 *var_r31;

    var_r30 = FIELD(lbl_804A21F8, s16 *, 0);
    var_r31 = FIELD(lbl_804A21F8, u8 **, 0x10);
loop_13:
    if (var_r30 > 0) {
        if ((s16) FIELD(var_r31, s16 *, 0) != 0) {
            temp_r3 = FIELD(var_r31, s16 *, 2);
            if (temp_r3 != 0) {
                FIELD(var_r31, s16 *, 2) = (s16) (temp_r3 - 1);
            }
            if ((s16) FIELD(var_r31, s16 *, 2) == 0) {
                temp_r0 = FIELD(var_r31, s16 *, 0);
                if ((temp_r0 != 4) && (temp_r0 != 8)) {
                    temp_r3_2 = FIELD(var_r31, u8 **, 8);
                    temp_cr0_eq = temp_r3_2 == NULL;
                    if (temp_cr0_eq == 0) {
                        if (temp_cr0_eq == 0) {
                            FIELD(temp_r3_2, s32 *, 0) = 0;
                            FIELD(FIELD(var_r31, u8 **, 8), s16 *, 6) = 0;
                            FIELD(FIELD(var_r31, u8 **, 8), s16 *, 4) = 0;
                        }
                        FIELD(var_r31, u8 **, 8) = NULL;
                    }
                    FIELD(var_r31, s16 *, 0) = 0;
                    FIELD(var_r31, s16 *, 2) = 0;
                    fn_80074940(var_r31 + 0xC, 0, 6);
                    fn_80074940(var_r31 + 0x12, 0, 4);
                }
            }
        }
        var_r30 -= 1;
        var_r31 += 0x18;
        goto loop_13;
    }
}

s16 fn_80082838(s16 arg0, u8 *arg1, u8 *arg2) {
    s32 sp3C;
    u8 *sp28;
    u8 *sp2C;
    u8 *sp30;
    u8 *sp34;
    u8 *sp38;
    u8 *sp14;
    u8 *sp18;
    u8 *sp1C;
    u8 *sp20;
    u8 *sp24;
    s16 var_r0;
    s16 var_r25;
    s32 temp_cr0_eq;
    s32 var_r28;
    u8 temp_r24;
    u8 * temp_r25;
    u8 *temp_r3;
    u8 *temp_r3_2;
    u8 *temp_r3_3;
    u8 *var_r30;
    u8 *var_r3;

    if ((arg0 >= 0) && (arg0 < (s16) FIELD(lbl_804A21F8, s16 *, 2))) {
        var_r0 = 1;
    } else {
        var_r0 = -1;
    }
    if (var_r0 >= 0) {
        var_r3 = (u8 *) (FIELD(lbl_804A21F8, s32 *, 0x14) + (arg0 << 5));
    } else {
        var_r3 = NULL;
    }
    if (var_r3 == NULL) {
        return -2;
    }
    temp_r24 = FIELD(var_r3, u8 *, 0xF);
    var_r28 = 0;
    var_r25 = FIELD(lbl_804A21F8, s16 *, 0);
    var_r30 = FIELD(lbl_804A21F8, u8 **, 0x10);
loop_15:
    if (var_r25 <= 0) {
        var_r30 = NULL;
    } else if (((u8) FIELD(var_r30, u8 *, 5) == temp_r24) && ((s16) FIELD(var_r30, s16 *, 0) != 0) && (fn_80074920(var_r30 + 0x12, arg1) == 0)) {

    } else {
        var_r25 -= 1;
        var_r30 += 0x18;
        goto loop_15;
    }
    if (var_r30 != NULL) {
        FIELD(var_r30, s16 *, 2) = (s16) FIELD(lbl_804A21F8, s16 *, 0xA);
        if ((s16) FIELD(var_r30, s16 *, 0) != 1) {
            var_r28 = fn_80084B30(FIELD(var_r3, s16 *, 2), FIELD(var_r3, s16 *, 4), 0, var_r30 + 0xC, arg2);
        } else {
            temp_r3 = FIELD(var_r30, u8 **, 8);
            temp_cr0_eq = temp_r3 == NULL;
            if (temp_cr0_eq == 0) {
                if (temp_cr0_eq == 0) {
                    FIELD(temp_r3, s32 *, 0) = 0;
                    FIELD(FIELD(var_r30, u8 **, 8), s16 *, 6) = 0;
                    FIELD(FIELD(var_r30, u8 **, 8), s16 *, 4) = 0;
                }
                FIELD(var_r30, u8 **, 8) = NULL;
            }
            fn_80082F70(var_r30, arg2);
            temp_r3_2 = fn_800830D0((u8 *)((u8*)&sp28), (u8 *)(var_r3));
            if (temp_r3_2 != NULL) {
                FIELD(sp28, s16 *, 6) = 1;
                fn_80074960(sp2C, var_r3 + 0x12, FIELD(var_r3, u8 *, 0xE));
                fn_80074960(sp30, var_r3 + 0x18, FIELD(var_r3, u8 *, 0xF));
                fn_80074940(sp34, 0, FIELD(var_r3, u8 *, 0xE));
                fn_80074960(sp38, arg1, FIELD(var_r3, u8 *, 0xF));
                fn_80084B30(FIELD(var_r3, s16 *, 2), FIELD(var_r3, s16 *, 6), 1, NULL, temp_r3_2);
                if (temp_r3_2 != NULL) {
                    fn_80081BF8(temp_r3_2);
                }
            }
            FIELD(var_r30, s16 *, 2) = (s16) FIELD(lbl_804A21F8, s16 *, 0xC);
        }
    } else {
        fn_80074940(&sp3C, 0, 6U);
        temp_r25 = fn_800833C0((s32)(FIELD(var_r3, s16 *, 2)), (s32)(FIELD(var_r3, s16 *, 4)), (u8)(FIELD(var_r3, u8 *, 0xF)), (u32)(arg1), (u8)(FIELD(var_r3, u8 *, 0xE)), (u32)((u8*)&sp3C), (s16)(1));
        fn_80082F70(arg2, arg1 /* arity */);
        temp_r3_3 = fn_800830D0((u8 *)((u8*)&sp14), (u8 *)(var_r3));
        if (temp_r3_3 != NULL) {
            FIELD(sp14, s16 *, 6) = 1;
            fn_80074960(sp18, var_r3 + 0x12, FIELD(var_r3, u8 *, 0xE));
            fn_80074960(sp1C, var_r3 + 0x18, FIELD(var_r3, u8 *, 0xF));
            fn_80074940(sp20, 0, FIELD(var_r3, u8 *, 0xE));
            fn_80074960(sp24, arg1, FIELD(var_r3, u8 *, 0xF));
            fn_80084B30(FIELD(var_r3, s16 *, 2), FIELD(var_r3, s16 *, 6), 1, NULL, temp_r3_3);
            if (temp_r3_3 != NULL) {
                fn_80081BF8(temp_r3_3);
            }
        }
        FIELD(temp_r25, s16 *, 2) = (s16) FIELD(lbl_804A21F8, s16 *, 0xC);
    }
    return var_r28;
}

s32 fn_80082AFC(s16 arg0, s32 arg1) {
    s32 *temp_r0;
    s32 *var_r28;
    s32 *var_r31;
    s16 var_r0;
    s16 var_r27;
    u8 *var_r29;

    var_r31 = 0 /* saved_reg_r31 */;
    if ((arg0 >= 0) && (arg0 < (s16) FIELD(lbl_804A21F8, s16 *, 2))) {
        var_r0 = 1;
    } else {
        var_r0 = -1;
    }
    if (var_r0 >= 0) {
        var_r29 = (u8 *) (FIELD(lbl_804A21F8, s32 *, 0x14) + (arg0 << 5));
    } else {
        var_r29 = NULL;
    }
    if (var_r29 == NULL) {
        return -1;
    }
    if ((s16) FIELD(var_r29, s16 *, 0) == 0) {
        return -1;
    }
    temp_r0 = FIELD(var_r29, s32 **, 0x1C);
    if (temp_r0 == NULL) {
        return -1;
    }
    var_r28 = temp_r0;
    var_r27 = 0;
loop_22:
    if ((s32 *) FIELD(var_r28, s32 **, 0) == NULL) {
        return -1;
    }
    var_r27 += 1;
    if ((s16) FIELD(lbl_804A21F8, s16 *, 8) <= var_r27) {
        return -1;
    }
    if (fn_80074920(var_r28 + 6, arg1, 4) == 0) {
        if ((s32 *) FIELD(var_r29, s32 **, 0x1C) == var_r28) {
            FIELD(var_r29, s32 **, 0x1C) = (s32 *) FIELD(var_r28, s32 **, 0);
        } else {
            *var_r31 = (s32) FIELD(var_r28, s32 **, 0);
        }
        FIELD(var_r28, s32 **, 0) = NULL;
        FIELD(var_r28, s16 *, 4) = 0;
        return 0;
    }
    var_r31 = var_r28;
    var_r28 = FIELD(var_r28, s32 **, 0);
    goto loop_22;
}

s32 fn_80082C34(s16 arg0, s32 arg1) {
    s32 *temp_r0;
    s32 *temp_r4;
    s32 *var_r29;
    s32 *var_r5;
    s16 var_r0;
    s16 var_r3;
    s16 var_r6;
    u8 *var_r30;

    if ((arg0 >= 0) && (arg0 < (s16) FIELD(lbl_804A21F8, s16 *, 2))) {
        var_r0 = 1;
    } else {
        var_r0 = -1;
    }
    if (var_r0 >= 0) {
        var_r30 = (u8 *) (FIELD(lbl_804A21F8, s32 *, 0x14) + (arg0 << 5));
    } else {
        var_r30 = NULL;
    }
    if (var_r30 == NULL) {
        return -1;
    }
    if ((s16) FIELD(var_r30, s16 *, 0) == 0) {
        return -1;
    }
    var_r29 = FIELD(lbl_804A21F8, s32 **, 0x18);
    var_r3 = FIELD(lbl_804A21F8, s16 *, 8);
loop_15:
    if (var_r3 <= 0) {
        var_r29 = NULL;
    } else if ((s16) FIELD(var_r29, s16 *, 4) == 0) {
        FIELD(var_r29, s16 *, 4) = 1;
        FIELD(var_r29, s32 **, 0) = NULL;
        fn_80074940(var_r29 + 6, 0, 4);
    } else {
        var_r3 -= 1;
        var_r29 += 0xC;
        goto loop_15;
    }
    if (var_r29 == NULL) {
        return -1;
    }
    fn_80074960((void*)(var_r29 + 6), (const void*)(arg1), (u32)(4));
    FIELD(var_r29, s16 *, 4) = 1;
    FIELD(var_r29, s32 **, 0) = NULL;
    temp_r0 = FIELD(var_r30, s32 **, 0x1C);
    if (temp_r0 == NULL) {
        FIELD(var_r30, s32 **, 0x1C) = var_r29;
        goto block_27;
    }
    var_r5 = temp_r0;
    var_r6 = 0;
loop_25:
    temp_r4 = (s32 *) *var_r5;
    if (temp_r4 == NULL) {
        *var_r5 = (s32) var_r29;
block_27:
        return 0;
    }
    var_r6 += 1;
    if ((s16) FIELD(lbl_804A21F8, s16 *, 8) <= var_r6) {
        return -1;
    }
    var_r5 = temp_r4;
    goto loop_25;
}

s16 fn_80082DBC(s16 arg0, s16 arg1, s16 arg2, s16 arg3, s16 arg4, u32 arg5, s8 arg6, u32 arg7) {
    s16 *var_r31;
    s16 temp_r3;
    s16 temp_r3_2;
    s16 var_r4;
    s32 temp_r0;

    if (fn_800736B4(4) == 0) {
        return -0x10D;
    }
    if (arg0 < 0) {
        return -1;
    }
    temp_r3 = fn_80085090(arg0, 0x806, arg6, arg7);
    if (temp_r3 < 0) {
        return temp_r3;
    }
    var_r4 = 0;
    var_r31 = FIELD(lbl_804A21F8, s16 **, 0x14);
loop_10:
    if (var_r4 >= (s16) FIELD(lbl_804A21F8, s16 *, 2)) {
        var_r31 = NULL;
    } else if ((s16) *var_r31 == 0) {

    } else {
        var_r4 += 1;
        var_r31 += 0x20;
        goto loop_10;
    }
    if (var_r31 == NULL) {
        fn_80085010(arg0, temp_r3);
        return -0x10D;
    }
    FIELD(var_r31, s16 *, 0) = 1;
    FIELD(var_r31, s16 *, 2) = arg0;
    temp_r0 = (s32) (var_r31 - FIELD(lbl_804A21F8, s16 **, 0x14)) / 32;
    FIELD(var_r31, s16 *, 4) = arg1;
    FIELD(var_r31, s16 *, 6) = temp_r3;
    FIELD(var_r31, s16 *, 8) = (s16) temp_r0;
    FIELD(var_r31, s16 *, 0xA) = arg2;
    FIELD(var_r31, s16 *, 0xC) = arg3;
    if (arg4 < 0) {
        temp_r3_2 = fn_80084E84(arg0, temp_r3);
        if (temp_r3_2 < 0) {
            return -0x10D;
        }
        FIELD(var_r31, s8 *, 0xE) = (s8) temp_r3_2;
        goto block_19;
    }
    FIELD(var_r31, s8 *, 0xE) = (s8) arg4;
block_19:
    FIELD(var_r31, s8 *, 0xF) = arg6;
    FIELD(var_r31, s16 *, 0x10) = 0;
    if (arg5 == 0U) {
        if (fn_80084E00(arg0, temp_r3, var_r31 + 0x12) < 0) {
            return -0x10D;
        }
        goto block_23;
    }
    fn_80074960((void*)(var_r31 + 0x12), (const void*)(arg5), (u32)(arg4));
block_23:
    fn_80074960((void*)(var_r31 + 0x18), (const void*)(arg7), (u32)((s16) arg6));
    FIELD(var_r31, s32 *, 0x1C) = 0;
    return (s16) temp_r0;
}

void fn_80082F70(u8 *arg0, u8 *arg1) {
    s32 sp10;
    u8 * var_r27;
    s16 temp_r0;
    s16 var_r26;
    s16 var_r30;
    s16 var_r7;
    s32 var_r25;
    u8 **var_r31;
    u8 **var_r5;
    u8 **var_r6;
    u8 *temp_r3;
    u8 *temp_r4;

    var_r30 = 0;
    var_r31 = NULL;
    var_r6 = FIELD(lbl_804A21F8, u8 ***, 0x1C);
    var_r7 = FIELD(lbl_804A21F8, s16 *, 4);
    var_r5 = NULL;
loop_8:
    if (var_r7 > 0) {
        if ((s16) FIELD(var_r6, s16 *, 4) == 0) {
            var_r31 = var_r6;
        } else {
            if (var_r5 == NULL) {
                var_r5 = var_r6;
            } else if ((s16) FIELD(FIELD(var_r6, u8 **, 0), s16 *, 2) < (s16) FIELD(*var_r5, s16 *, 2)) {
                var_r5 = var_r6;
            }
            var_r6 += 0x10;
            var_r7 -= 1;
            goto loop_8;
        }
    }
    if (var_r31 == NULL) {
        temp_r4 = *var_r5;
        temp_r3 = FIELD(temp_r4, u8 **, 8);
        if (temp_r3 != NULL) {
            FIELD(temp_r3, s32 *, 0) = 0;
            FIELD(FIELD(temp_r4, u8 **, 8), s16 *, 6) = 0;
            FIELD(FIELD(temp_r4, u8 **, 8), s16 *, 4) = 0;
        }
        FIELD(temp_r4, u8 **, 8) = NULL;
        var_r31 = var_r5;
    }
    if ((s16) FIELD(var_r31, s16 *, 8) >= (s16) FIELD(arg1, s32 *, 8)) {
        FIELD(var_r31, s16 *, 4) = 1;
        var_r25 = FIELD(var_r31, s32 *, 0xC);
        var_r26 = (s16) FIELD(arg1, s32 *, 4);
        var_r27 = arg1 + (var_r26 * 0xC);
loop_16:
        if (var_r26 > 0) {
            fn_800818FC(&sp10, var_r25);
            fn_8008190C((BufCursor*)((u8*)&sp10), (BufCursor*)(arg1 + (((var_r26 - 1) * 0xC) + 0x10)), (u32)(*var_r27));
            temp_r0 = *var_r27;
            var_r27 -= 0xC;
            var_r26 -= 1;
            var_r25 += temp_r0;
            var_r30 += temp_r0;
            goto loop_16;
        }
        FIELD(var_r31, s16 *, 6) = var_r30;
        FIELD(var_r31, u8 **, 0) = arg0;
        FIELD(arg0, u8 ***, 8) = var_r31;
    }
}

u8 *fn_800830D0(u8 *arg0, u8 *arg1) {
    s16 temp_r27;
    s32 temp_r29;
    s32 temp_r4;
    s32 temp_r4_2;
    s32 temp_r4_3;
    u8 *temp_r3;

    temp_r27 = (FIELD(arg1, u8 *, 0xE) * 2) + 8 + (FIELD(arg1, u8 *, 0xF) * 2);
    if ((u32) temp_r27 > 0x1CU) {
        return NULL;
    }
    temp_r3 = fn_80081C44();
    if (temp_r3 == NULL) {
        return NULL;
    }
    FIELD(temp_r3, s32 *, 4) = 1;
    FIELD(temp_r3, s32 *, 8) = (s32) temp_r27;
    FIELD(temp_r3, s16 *, 0xC) = temp_r27;
    fn_800818FC(temp_r3 + 0x10, FIELD(lbl_804A21F8, s32 *, 0x24));
    temp_r29 = FIELD(lbl_804A21F8, s32 *, 0x24);
    fn_80074940(temp_r29, 0, temp_r27);
    fn_80074960((void*)(temp_r29), (const void*)(arg1 + 0xA), (u32)(6));
    FIELD(arg0, s32 *, 0) = temp_r29;
    temp_r4 = temp_r29 + 8;
    FIELD(arg0, s32 *, 4) = temp_r4;
    temp_r4_2 = temp_r4 + FIELD(arg1, u8 *, 0xE);
    FIELD(arg0, s32 *, 8) = temp_r4_2;
    temp_r4_3 = temp_r4_2 + FIELD(arg1, u8 *, 0xF);
    FIELD(arg0, s32 *, 0xC) = temp_r4_3;
    FIELD(arg0, s32 *, 0x10) = (s32) (temp_r4_3 + FIELD(arg1, u8 *, 0xE));
    return temp_r3;
}

s16 fn_800831BC(u8 *arg0, u8 *arg1, s32 arg2) {
    s32 *temp_r0;
    s32 *var_r29;
    s16 var_r30;

    if (fn_80074920(arg0 + 0x18, FIELD(arg1, s32 *, 0x10), FIELD(arg0, u8 *, 0xF)) == 0) {
        fn_80074960((void*)(arg2), (const void*)(arg0 + 0x12), (u32)(FIELD(arg0, u8 *, 0xE)));
        return 1;
    }
    temp_r0 = FIELD(arg0, s32 **, 0x1C);
    if (temp_r0 != NULL) {
        var_r29 = temp_r0;
        var_r30 = 0;
loop_9:
        if (var_r29 == NULL) {
            goto block_10;
        }
        var_r30 += 1;
        if ((s16) FIELD(lbl_804A21F8, s16 *, 8) <= var_r30) {
            return -1;
        }
        if (fn_80074920(var_r29 + 6, FIELD(arg1, s32 *, 0x10), FIELD(arg0, u8 *, 0xF)) == 0) {
            fn_80074960((void*)(arg2), (const void*)(arg0 + 0x12), (u32)(FIELD(arg0, u8 *, 0xE)));
            return 1;
        }
        var_r29 = (s32 *) *var_r29;
        goto loop_9;
    }
block_10:
    return -1;
}

s32 fn_80083298(s16 arg0) {
    s16 var_r0;
    u8 *temp_r4;
    u8 *temp_r5;
    u8 *var_r3;

    if ((arg0 >= 0) && (arg0 < (s16) FIELD(lbl_804A21F8, s16 *, 2))) {
        var_r0 = 1;
    } else {
        var_r0 = -1;
    }
    if (var_r0 >= 0) {
        temp_r5 = (u8 *) (FIELD(lbl_804A21F8, s32 *, 0x14) + (arg0 << 5));
        var_r3 = FIELD(temp_r5, u8 **, 0x1C);
loop_7:
        if (var_r3 != NULL) {
            temp_r4 = FIELD(var_r3, u8 **, 0);
            FIELD(var_r3, u8 **, 0) = NULL;
            FIELD(var_r3, s16 *, 4) = 0;
            var_r3 = temp_r4;
            goto loop_7;
        }
        fn_80074940(temp_r5, 0, 0x20);
        return 1;
    }
    return -1;
}

u8 *fn_80083338(u8 *arg0, s16 arg1) {
    u8 *var_r7;

    if (arg1 < 0) {
        return NULL;
    }
    var_r7 = FIELD(lbl_804A21F8, u8 **, 0x14);
    *arg0 = 0;
loop_8:
    if ((s16) *arg0 >= (s16) FIELD(lbl_804A21F8, s16 *, 2)) {
        *arg0 = -1;
        return NULL;
    }
    if (((s16) FIELD(var_r7, s16 *, 0) == 1) && ((s16) FIELD(var_r7, s16 *, 2) == arg1) && ((u16) FIELD(var_r7, u16 *, 0xC) == 0x800)) {
        return var_r7;
    }
    var_r7 += 0x20;
    *arg0 += 1;
    goto loop_8;
}

u8 *fn_800833C0(s32 arg0, s32 arg1, u8 arg2, u32 arg3, u8 arg4, u32 arg5, s16 arg6) {
    s16 var_r21_2;
    s32 temp_cr0_eq;
    u8 *temp_r3;
    u8 *temp_r3_2;
    u8 *temp_r3_3;
    u8 *var_r21;
    u8 *var_r30;

    var_r21_2 = FIELD(lbl_804A21F8, s16 *, 0);
    var_r30 = FIELD(lbl_804A21F8, u8 **, 0x10);
loop_6:
    if (var_r21_2 <= 0) {
        var_r30 = NULL;
    } else if (((u8) FIELD(var_r30, u8 *, 5) == arg2) && ((s16) FIELD(var_r30, s16 *, 0) != 0) && (fn_80074920(var_r30 + 0x12, arg3) == 0)) {

    } else {
        var_r21_2 -= 1;
        var_r30 += 0x18;
        goto loop_6;
    }
    if (var_r30 != NULL) {
        FIELD(var_r30, s16 *, 2) = (s16) FIELD(lbl_804A21F8, s16 *, 0xA);
        if (arg5 == 0U) {
            return var_r30;
        }
        if ((s16) FIELD(var_r30, s16 *, 0) != 1) {
            if (fn_80074920(var_r30 + 0xC, arg5, arg4) != 0) {
                fn_80074960((void*)(var_r30 + 0xC), (const void*)(arg5), (u32)(arg4));
                FIELD(var_r30, s16 *, 0) = arg6;
            }
            return var_r30;
        }
        fn_80074960((void*)(var_r30 + 0xC), (const void*)(arg5), (u32)(arg4));
        FIELD(var_r30, s16 *, 0) = arg6;
        if ((void *) FIELD(var_r30, u8 **, 8) != NULL) {
            temp_r3 = fn_80081C44();
            if (temp_r3 != NULL) {
                FIELD(temp_r3, s32 *, 4) = 1;
                FIELD(temp_r3, s32 *, 8) = (s32) FIELD(FIELD(var_r30, u8 **, 8), s16 *, 6);
                FIELD(temp_r3, s16 *, 0xC) = (s16) FIELD(FIELD(var_r30, u8 **, 8), s16 *, 6);
                fn_800818FC(temp_r3 + 0x10, FIELD(FIELD(var_r30, u8 **, 8), s32 *, 0xC));
                fn_80084B30(arg0, arg1, 0, var_r30 + 0xC, temp_r3);
                fn_80081BF8(temp_r3);
            }
        }
        temp_r3_2 = FIELD(var_r30, u8 **, 8);
        if (temp_r3_2 != NULL) {
            FIELD(temp_r3_2, s32 *, 0) = 0;
            FIELD(FIELD(var_r30, u8 **, 8), s16 *, 6) = 0;
            FIELD(FIELD(var_r30, u8 **, 8), s16 *, 4) = 0;
        }
        FIELD(var_r30, u8 **, 8) = NULL;
        return var_r30;
    }
    if (arg5 == 0U) {
        return NULL;
    }
    var_r21 = fn_800836B0();
    if (var_r21 == NULL) {
        var_r21 = fn_8008364C((s16)(4));
        if (var_r21 == NULL) {
            var_r21 = fn_8008364C((s16)(0));
        }
        temp_r3_3 = FIELD(var_r21, u8 **, 8);
        temp_cr0_eq = temp_r3_3 == NULL;
        if (temp_cr0_eq == 0) {
            if (temp_cr0_eq == 0) {
                FIELD(temp_r3_3, s32 *, 0) = 0;
                FIELD(FIELD(var_r21, u8 **, 8), s16 *, 6) = 0;
                FIELD(FIELD(var_r21, u8 **, 8), s16 *, 4) = 0;
            }
            FIELD(var_r21, u8 **, 8) = NULL;
        }
        FIELD(var_r21, s16 *, 0) = 0;
        FIELD(var_r21, s16 *, 2) = 0;
        fn_80074940(var_r21 + 0xC, 0, 6);
        fn_80074940(var_r21 + 0x12, 0, 4);
    }
    if (arg5 != 0U) {
        fn_80074960((void*)(var_r21 + 0xC), (const void*)(arg5), (u32)(arg4));
    }
    fn_80074960((void*)(var_r21 + 0x12), (const void*)(arg3), (u32)(arg2));
    FIELD(var_r21, u8 *, 4) = arg4;
    FIELD(var_r21, u8 *, 5) = arg2;
    FIELD(var_r21, s16 *, 0) = arg6;
    FIELD(var_r21, s16 *, 2) = (s16) FIELD(lbl_804A21F8, s16 *, 0xA);
    FIELD(var_r21, s32 *, 8) = 0;
    return var_r21;
}

u8 *fn_8008364C(s16 arg0) {
    s16 temp_r4;
    s16 var_r7;
    u8 *var_r3;
    u8 *var_r6;

    var_r7 = FIELD(lbl_804A21F8, s16 *, 0);
    var_r6 = FIELD(lbl_804A21F8, u8 **, 0x10);
    var_r3 = NULL;
    while (var_r7 > 0) {
        temp_r4 = FIELD(var_r6, s16 *, 0);
        if ((temp_r4 != 0) && (temp_r4 != arg0)) {
            if (var_r3 == NULL) {
                var_r3 = var_r6;
            } else if ((s16) FIELD(var_r3, s16 *, 2) > (s16) FIELD(var_r6, s16 *, 2)) {
                var_r3 = var_r6;
            }
        }
        var_r7 -= 1;
        var_r6 += 0x18;
    }
    return var_r3;
}

u8 *fn_800836B0(void) {
    s16 *var_r3;
    s16 var_r4;

    var_r4 = FIELD(lbl_804A21F8, s16 *, 0);
    var_r3 = FIELD(lbl_804A21F8, s16 **, 0x10);
loop_3:
    if (var_r4 <= 0) {
        return NULL;
    }
    if ((s16) *var_r3 != 0) {
        var_r4 -= 1;
        var_r3 += 0x18;
        goto loop_3;
    }
    return (u8 *) var_r3;
}

void fn_800836E4(void) {
    dix_term();
}

void fn_80083704(void) {
    dix_init();
}
