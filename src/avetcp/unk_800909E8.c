/* AVE-TCP: unk_800909E8 (m2c draft; see docs/avetcp.md). Names are placeholders.
 * NONMATCHING: m2c draft. */
#include "avetcp/avetcp.h"

/* still largely m2c output: fields are reached by offset */
#define FIELD(expr, type_ptr, offset) (*(type_ptr)((s8*)(expr) + (offset)))

extern u8 lbl_804A2330[];

s32 fn_800733C0();
s32 fn_800733C4();
s32 fn_80074920();
s32 fn_80074940();
void * fn_80081840();
s32 fn_800818FC();
s32 fn_80081BF8();
void * fn_80081C44();
s16 fn_8008C058();
s16 fn_8008C4F0();
s32 fn_8008CAB4();
void * fn_8008E714();
s16 fn_8008EB5C();
s16 fn_8008ECAC();
s16 fn_8008EDE4();
s16 fn_8008EF50();
s16 fn_8008F0BC();
s16 fn_8008F228();
s16 fn_8008F3BC();
s16 fn_8008F540();
s16 fn_8008F9B4();
s16 fn_8008FA84();
s32 fn_8008FC14();
s32 fn_8008FC78();
s32 fn_8008FCCC();
s16 fn_8008FD20();
s16 fn_8008FEA0();
s16 fn_8008FEBC();
s32 fn_80094C80();
s32 fn_80094D08();

void fn_800909E8(void);
s32 fn_80090A34(void);
void fn_80090BE4(void);
s16 fn_80090C08(u8 *arg0, s32 arg1, s32 arg2, s16 arg3);
s32 fn_80090F04(s32 arg0, s32 arg1);
s32 fn_80090FB8(s32 arg0);
void fn_80091058(void);
void fn_800911A0(void);
s16 fn_80091404(u8 *arg0, u8 *arg1, s32 arg3);
s32 fn_80091574(s32 arg0, s32 arg1, s32 arg2, s32 arg3, u8 *arg4, s32 arg5);
s16 fn_800916C4(u8 *arg0, s32 arg1, u8 *arg2, s32 arg3);
s16 fn_800917D0(u8 *p, s32 len, u8 **opt, s16 *optlen);
s32 fn_80091890(u8 *arg0, u8 *arg1, s16 arg2, s32 arg3, u8 *arg4, s32 arg5);
s16 fn_80091D60(u8 *arg0, s32 arg1, s32 arg2, s32 arg3);
s32 fn_80091E54(s32 arg0, s32 arg1, s32 arg2, s32 arg3);
s32 fn_80091F24(s32 arg0, s32 arg1, s32 arg2, s32 arg3);
s16 fn_800920B8(u8 *arg0, s32 arg1, s32 arg3);
s32 fn_80092190(s32 arg0, s32 arg1, u8 *arg2, s32 arg3);
s32 fn_80092390(u8 *arg0, s32 arg1, s16 arg2);
s16 fn_8009269C(u8 *arg0, s32 arg1, s32 arg3);
s32 fn_80092764(u8 *p, s32 len, u8 *addr, s32 arg3);
s16 fn_800928A0(u8 *arg0, u8 *arg1, u8 arg2, u8 *arg3, s16 arg4);
s32 fn_80092C18(u8 *arg0);
s32 fn_80092D5C(u8 *arg0);
s16 fn_80092EA4(u8 *arg0, s32 arg1, u8 *arg2, s32 arg3, s32 arg4);
s32 fn_80093054(u8 *arg0, u8 *arg1, s32 arg2);
u8 *fn_800931D8(u32 arg0, u32 arg1, s16 arg2, s16 arg3);
u8 *fn_800933D8(s32 arg0, s32 arg1, s16 arg2);
u8 *fn_8009356C(s32 arg0);
s32 fn_80093630(s32 arg0, u8 *arg1, s16 arg2);
u8 *fn_800937E0(void);
void fn_800938A8(u8 *arg0);

void fn_800909E8(void) {
    fn_80094C80(fn_80090BE4, lbl_804A2330);
    fn_800733C0(lbl_804A2330);
    FIELD(lbl_804A2330, s16 *, 2) = 0;
    FIELD(lbl_804A2330, s16 *, 4) = 0;
}

s32 fn_80090A34(void) {
    u8 * sp14;
    u8 *sp10;
    u8 *sp8;
    s16 var_r30;
    s16 var_r7;
    s16 var_r8;
    s32 var_r9;
    u8 * temp_r3_2;
    u8 *temp_r3;
    u8 *var_r10;
    u8 *var_r31;
    u8 *var_r8_2;

    fn_80074940(lbl_804A2330, 0, 0x30);
    fn_800733C4(lbl_804A2330);
    fn_800938A8(lbl_804A2330);
    var_r8 = FIELD(lbl_804A2330, s16 *, 0);
    var_r10 = FIELD(lbl_804A2330, u8 **, 8);
    var_r9 = FIELD(lbl_804A2330, s32 *, 0x18);
loop_2:
    if (var_r8 > 0) {
        FIELD(var_r10, s8 *, 0) = 0x50;
        var_r8 -= 1;
        FIELD(var_r10, s8 *, 1) = 0x45;
        FIELD(var_r10, s8 *, 2) = 0x4E;
        FIELD(var_r10, s32 *, 0x34) = var_r9;
        var_r9 += FIELD(lbl_804A2330, s16 *, 0x14);
        FIELD(var_r10, s8 *, 3) = 0;
        var_r10 += 0x38;
        goto loop_2;
    }
    var_r7 = FIELD(lbl_804A2330, s16 *, 4);
    var_r8_2 = FIELD(lbl_804A2330, u8 **, 0x10);
loop_5:
    if (var_r7 > 0) {
        FIELD(var_r8_2, s8 *, 0) = 0x44;
        var_r7 -= 1;
        FIELD(var_r8_2, s8 *, 1) = 0x4C;
        FIELD(var_r8_2, s8 *, 2) = 0x45;
        FIELD(var_r8_2, s8 *, 3) = 0;
        FIELD(var_r8_2, s16 *, 6) = 0;
        var_r8_2 += 0x24;
        goto loop_5;
    }
    var_r30 = FIELD(lbl_804A2330, s16 *, 2);
    var_r31 = FIELD(lbl_804A2330, u8 **, 0xC);
loop_14:
    if (var_r30 > 0) {
        FIELD(var_r31, s8 *, 0) = 0x4E;
        FIELD(var_r31, s8 *, 1) = 0x43;
        FIELD(var_r31, s8 *, 2) = 0x45;
        FIELD(var_r31, u8 *, 0xC) = 0U;
        FIELD(var_r31, u8 **, 0x10) = NULL;
        temp_r3 = FIELD(var_r31, u8 **, 0x10);
        if (temp_r3 != NULL) {
            FIELD(temp_r3, s8 *, 3) = 0;
            FIELD(var_r31, u8 **, 0x10) = NULL;
        }
        if (FIELD(var_r31, u8 *, 0xC) & 0x80) {
            temp_r3_2 = fn_8009356C((s32)(var_r31 + 0x16));
            if (temp_r3_2 == 0U) {
                sp8 = var_r31 + 0x16;
                fn_8008CAB4(FIELD(var_r31, s16 *, 8), 6, &sp8);
            } else {
                sp14 = temp_r3_2 + 0x14;
                sp10 = var_r31 + 0x16;
                fn_8008CAB4(FIELD(var_r31, s16 *, 8), 7, &sp10);
            }
        }
        FIELD(var_r31, s8 *, 3) = 0;
        var_r30 -= 1;
        FIELD(var_r31, s16 *, 0x26) = 0;
        var_r31 += 0x48;
        goto loop_14;
    }
    fn_80094D08(0x3E8, 1, fn_80090BE4);
    return 0;
}

void fn_80090BE4(void) {
    fn_800911A0();
    fn_80091058();
}

s16 fn_80090C08(u8 *arg0, s32 arg1, s32 arg2, s16 arg3) {
    u8 * sp3C;
    u8 *sp38;
    u8 *sp30;
    s32 sp28;
    u8 * sp24;
    u8 *sp20;
    u8 *sp18;
    u8 * var_r24;
    s16 temp_r0;
    s16 temp_r0_2;
    s16 temp_r23;
    s16 temp_r5;
    s16 var_r25;
    s32 var_r25_2;
    u8 * temp_r3_3;
    u8 * temp_r3_5;
    u32 var_r27;
    u8 *temp_r29;
    u8 *temp_r3;
    u8 *temp_r3_2;
    u8 *temp_r3_4;
    u8 *temp_r4;

    if (fn_8008FEA0(arg1, lbl_804A2330) != 0) {
        return -2;
    }
    temp_r3 = fn_800933D8(arg1, 0, 0);
    if (temp_r3 == NULL) {
        return -0x10E;
    }
    temp_r0 = FIELD(temp_r3, s16 *, 6);
    switch (temp_r0) {                              /* switch 1; irregular */
    case 2:                                         /* switch 1 */
        temp_r0_2 = FIELD(temp_r3, s16 *, 4);
        switch (temp_r0_2) {                        /* switch 2; irregular */
        case 2:                                     /* switch 2 */
            FIELD(temp_r3, s16 *, 8) = arg3;
            FIELD(temp_r3, s16 *, 4) = 3;
            FIELD(temp_r3, s16 *, 0xA) = (s16) FIELD(lbl_804A2330, s16 *, 0x2C);
        default:                                    /* switch 2 */
            return fn_8008C058(arg0, arg2, arg3, temp_r3 + 0x28);
        case 0:                                     /* switch 2 */
block_27:
            if ((void *) FIELD(temp_r3, u8 **, 0x10) == NULL) {
                FIELD(temp_r3, u8 **, 0x10) = fn_800937E0();
            }
            temp_r29 = FIELD(temp_r3, u8 **, 0x10);
            var_r27 = FIELD(arg0, u32 *, 4);
            var_r25_2 = FIELD(temp_r29, s32 *, 0x34);
            FIELD(temp_r29, s16 *, 0x30) = 0;
            var_r24 = arg0 + (var_r27 * 0xC);
loop_33:
            if (var_r27 == 0) {
                var_r25 = 0;
            } else {
                temp_r23 = *var_r24;
                FIELD(temp_r29, s16 *, 0x30) = (s16) (FIELD(temp_r29, s16 *, 0x30) + temp_r23);
                if ((s16) FIELD(temp_r29, s16 *, 0x30) > (s16) FIELD(lbl_804A2330, s16 *, 0x14)) {
                    var_r25 = -0x10E;
                } else {
                    fn_800818FC(&sp28, var_r25_2);
                    fn_8008190C((BufCursor*)((u8*)&sp28), (BufCursor*)(arg0 + (((var_r27 - 1) * 0xC) + 0x10)), (u32)(temp_r23));
                    var_r25_2 += temp_r23;
                    var_r24 -= 0xC;
                    var_r27 -= 1;
                    goto loop_33;
                }
            }
            if (var_r25 < 0) {
                temp_r3_2 = FIELD(temp_r3, u8 **, 0x10);
                if (temp_r3_2 != NULL) {
                    FIELD(temp_r3_2, s8 *, 3) = 0;
                    FIELD(temp_r3, u8 **, 0x10) = NULL;
                }
                if (FIELD(temp_r3, u8 *, 0xC) & 0x80) {
                    temp_r3_3 = fn_8009356C((s32)(temp_r3 + 0x16));
                    if (temp_r3_3 == 0U) {
                        sp18 = temp_r3 + 0x16;
                        fn_8008CAB4(FIELD(temp_r3, s16 *, 8), 6, &sp18);
                    } else {
                        sp24 = temp_r3_3 + 0x14;
                        sp20 = temp_r3 + 0x16;
                        fn_8008CAB4(FIELD(temp_r3, s16 *, 8), 7, &sp20);
                    }
                }
                FIELD(temp_r3, s8 *, 3) = 0;
                FIELD(temp_r3, s16 *, 0x26) = 0;
                return var_r25;
            }
            fn_80074960((void*)(FIELD(temp_r3, u8 **, 0x10) + 8), (const void*)(arg2), (u32)(0x28));
            FIELD(temp_r3, s16 *, 0xA) = (s16) FIELD(lbl_804A2330, s16 *, 0x2A);
            temp_r5 = FIELD(temp_r3, s16 *, 0xA);
            temp_r4 = FIELD(temp_r3, u8 **, 0x10);
            FIELD(temp_r4, s16 *, 4) = temp_r5;
            FIELD(temp_r3, s16 *, 0x14) = 0;
            return fn_80092C18(temp_r3);
        }
        break;
    case 3:                                         /* switch 1 */
        temp_r3_4 = FIELD(temp_r3, u8 **, 0x10);
        if (temp_r3_4 != NULL) {
            FIELD(temp_r3_4, s8 *, 3) = 0;
            FIELD(temp_r3, u8 **, 0x10) = NULL;
        }
        if (FIELD(temp_r3, u8 *, 0xC) & 0x80) {
            temp_r3_5 = fn_8009356C((s32)(temp_r3 + 0x16));
            if (temp_r3_5 == 0U) {
                sp30 = temp_r3 + 0x16;
                fn_8008CAB4(FIELD(temp_r3, s16 *, 8), 6, &sp30);
            } else {
                sp3C = temp_r3_5 + 0x14;
                sp38 = temp_r3 + 0x16;
                fn_8008CAB4(FIELD(temp_r3, s16 *, 8), 7, &sp38);
            }
        }
        FIELD(temp_r3, s8 *, 3) = 0;
        FIELD(temp_r3, s16 *, 0x26) = 0;
        FIELD(temp_r3, s8 *, 3) = 1;
        FIELD(temp_r3, s16 *, 8) = arg3;
        fn_80074960((void*)(temp_r3 + 0x16), (const void*)(arg1), (u32)(0x10));
        FIELD(temp_r3, s16 *, 4) = 0;
        goto block_27;
    default:                                        /* switch 1 */
        return -0x10E;
    }
}

s32 fn_80090F04(s32 arg0, s32 arg1) {
    s32 sp20;
    s32 sp10;
    s32 temp_r31;
    u8 *temp_r3;

    if (fn_8008F228() != 0) {
        return -0x10E;
    }
    temp_r3 = fn_80081C44();
    if (temp_r3 == NULL) {
        return -0x10E;
    }
    FIELD(temp_r3, s32 *, 4) = 0;
    FIELD(temp_r3, s32 *, 8) = 0;
    fn_80074940(&sp10, 0, 0x10);
    fn_8008FC14(&sp20, arg0);
    temp_r31 = fn_80092EA4((u8 *)(temp_r3), (s32)(arg0), (u8 *)((u8*)&sp10), (s32)(arg1), (s32)(0));
    fn_80081BF8(temp_r3);
    return temp_r31;
}

s32 fn_80090FB8(s32 arg0) {
    s32 sp1C;
    s32 spC;
    s32 temp_r31;
    u8 *temp_r3;

    temp_r3 = fn_80081C44();
    if (temp_r3 == NULL) {
        return -0x10E;
    }
    FIELD(temp_r3, s32 *, 4) = 0;
    FIELD(temp_r3, s32 *, 8) = 0;
    fn_8008FC78(&sp1C, 2);
    if (fn_8008FA84(&spC, arg0) < 0) {
        fn_80074940(&spC, 0, 0x10);
    }
    temp_r31 = fn_80093054((u8 *)(temp_r3), (u8 *)((u8*)&spC), (s32)(arg0));
    fn_80081BF8(temp_r3);
    return temp_r31;
}

void fn_80091058(void) {
    u8 *sp10;
    u8 *spC;
    u8 *sp8;
    s16 temp_r4;
    s16 var_r28;
    s16 var_r6;
    u8 *var_r29;
    u8 *var_r30;
    u8 *var_r31;
    u8 *var_r7;

    var_r31 = NULL;
    var_r30 = NULL;
    var_r6 = FIELD(lbl_804A2330, s16 *, 4);
    var_r7 = FIELD(lbl_804A2330, u8 **, 0x10);
loop_6:
    if (var_r6 > 0) {
        if ((u8) FIELD(var_r7, u8 *, 3) == 1) {
            temp_r4 = FIELD(var_r7, s16 *, 8);
            if (temp_r4 > 1) {
                FIELD(var_r7, s16 *, 8) = (s16) (temp_r4 - 1);
                var_r31 = var_r7;
            } else {
                FIELD(var_r7, u8 *, 3) = 0U;
                var_r30 = var_r7;
                FIELD(var_r7, s16 *, 6) = 0;
            }
        }
        var_r6 -= 1;
        var_r7 += 0x24;
        goto loop_6;
    }
    if (var_r30 != NULL) {
        var_r28 = FIELD(lbl_804A2330, s16 *, 2);
        var_r29 = FIELD(lbl_804A2330, u8 **, 0xC);
loop_13:
        if (var_r28 <= 0) {
            var_r29 = NULL;
        } else if (((u8) FIELD(var_r29, u8 *, 3) == 1) && (fn_80074920(var_r29 + 0x16, var_r30 + 0x14, 0x10) == 0)) {

        } else {
            var_r28 -= 1;
            var_r29 += 0x48;
            goto loop_13;
        }
        if (var_r29 != NULL) {
            FIELD(var_r29, u8 *, 0xC) = (u8) (FIELD(var_r29, u8 *, 0xC) & 0xFFFFFF7F);
        }
        if (var_r31 != NULL) {
            sp8 = var_r30 + 0x14;
            spC = var_r31 + 0x14;
            fn_8008CAB4(FIELD(var_r31, s16 *, 4), 7, &sp8);
            return;
        }
        sp10 = var_r30 + 0x14;
        fn_8008CAB4(FIELD(var_r30, s16 *, 4), 6, &sp10);
    }
}

void fn_800911A0(void) {
    u8 * sp24;
    u8 *sp20;
    u8 *sp18;
    u8 * sp14;
    u8 *sp10;
    u8 *sp8;
    s16 temp_r0;
    s16 temp_r0_2;
    s16 temp_r0_3;
    s16 temp_r3;
    s16 var_r30;
    u8 * temp_r3_3;
    u8 * temp_r3_5;
    u8 *temp_r3_2;
    u8 *temp_r3_4;
    u8 *temp_r4;
    u8 *var_r29;

    var_r30 = FIELD(lbl_804A2330, s16 *, 2);
    var_r29 = FIELD(lbl_804A2330, u8 **, 0xC);
loop_35:
    if (var_r30 > 0) {
        if ((u8) FIELD(var_r29, u8 *, 3) == 1) {
            temp_r3 = FIELD(var_r29, s16 *, 0xA);
            if (temp_r3 > 1) {
                FIELD(var_r29, s16 *, 0xA) = (s16) (temp_r3 - 1);
                temp_r4 = FIELD(var_r29, u8 **, 0x10);
                if (temp_r4 != NULL) {
                    FIELD(temp_r4, s16 *, 4) = (s16) (FIELD(temp_r4, s16 *, 4) - 1);
                }
            } else {
                temp_r0 = FIELD(var_r29, s16 *, 4);
                switch (temp_r0) {                  /* irregular */
                case 0:
                    temp_r0_2 = FIELD(var_r29, s16 *, 0x14) + 1;
                    FIELD(var_r29, s16 *, 0x14) = temp_r0_2;
                    if (temp_r0_2 < (s16) FIELD(lbl_804A2330, s16 *, 0x1C)) {
                        fn_80092C18(var_r29);
                        FIELD(var_r29, s16 *, 0xA) = (s16) FIELD(lbl_804A2330, s16 *, 0x28);
                    } else {
                        temp_r3_2 = FIELD(var_r29, u8 **, 0x10);
                        if (temp_r3_2 != NULL) {
                            FIELD(temp_r3_2, s8 *, 3) = 0;
                            FIELD(var_r29, u8 **, 0x10) = NULL;
                        }
                        if (FIELD(var_r29, u8 *, 0xC) & 0x80) {
                            temp_r3_3 = fn_8009356C((s32)(var_r29 + 0x16));
                            if (temp_r3_3 == 0U) {
                                sp18 = var_r29 + 0x16;
                                fn_8008CAB4(FIELD(var_r29, s16 *, 8), 6, &sp18);
                            } else {
                                sp24 = temp_r3_3 + 0x14;
                                sp20 = var_r29 + 0x16;
                                fn_8008CAB4(FIELD(var_r29, s16 *, 8), 7, &sp20);
                            }
                        }
                        FIELD(var_r29, u8 *, 3) = 0U;
                        FIELD(var_r29, s16 *, 0x26) = 0;
                    }
                    break;
                case 1:
                    FIELD(var_r29, s16 *, 4) = 2;
                    FIELD(var_r29, s16 *, 0xA) = (s16) FIELD(lbl_804A2330, s16 *, 0x24);
                    break;
                case 2:
                    FIELD(var_r29, s16 *, 0xA) = 0;
                    break;
                case 3:
                    fn_80092D5C(var_r29);
                    FIELD(var_r29, s16 *, 4) = 4;
                    FIELD(var_r29, s16 *, 0xA) = (s16) FIELD(lbl_804A2330, s16 *, 0x28);
                    FIELD(var_r29, s16 *, 0x14) = 0;
                    break;
                case 4:
                    temp_r0_3 = FIELD(var_r29, s16 *, 0x14) + 1;
                    FIELD(var_r29, s16 *, 0x14) = temp_r0_3;
                    if (temp_r0_3 < (s16) FIELD(lbl_804A2330, s16 *, 0x1E)) {
                        fn_80092D5C(var_r29);
                        FIELD(var_r29, s16 *, 0xA) = (s16) FIELD(lbl_804A2330, s16 *, 0x28);
                    } else {
                        temp_r3_4 = FIELD(var_r29, u8 **, 0x10);
                        if (temp_r3_4 != NULL) {
                            FIELD(temp_r3_4, s8 *, 3) = 0;
                            FIELD(var_r29, u8 **, 0x10) = NULL;
                        }
                        if (FIELD(var_r29, u8 *, 0xC) & 0x80) {
                            temp_r3_5 = fn_8009356C((s32)(var_r29 + 0x16));
                            if (temp_r3_5 == 0U) {
                                sp8 = var_r29 + 0x16;
                                fn_8008CAB4(FIELD(var_r29, s16 *, 8), 6, &sp8);
                            } else {
                                sp14 = temp_r3_5 + 0x14;
                                sp10 = var_r29 + 0x16;
                                fn_8008CAB4(FIELD(var_r29, s16 *, 8), 7, &sp10);
                            }
                        }
                        FIELD(var_r29, u8 *, 3) = 0U;
                        FIELD(var_r29, s16 *, 0x26) = 0;
                    }
                    break;
                }
            }
        }
        var_r30 -= 1;
        var_r29 += 0x48;
        goto loop_35;
    }
}

s16 fn_80091404(u8 *arg0, u8 *arg1, s32 arg3) {
    s32 sp8C;
    s32 sp7C;
    s32 sp6C;
    s32 sp64;
    s32 sp2C;
    s16 sp28;
    s32 *sp24;
    u8 *sp20;
    s16 sp1C;
    s32 *sp18;
    s16 temp_r28;
    s16 temp_r3;
    s16 temp_r6;
    u8 * temp_r27;
    u32 temp_r28_2;
    u8 *temp_r3_2;

    temp_r27 = arg0 + 0x18;
    sp28 = 0x38;
    temp_r28 = FIELD(arg0, s16 *, 0x18);
    if ((u32) temp_r28 < 0x28U) {
        return -1;
    }
    if (fn_8008FD20(arg1) == 0) {
        return -1;
    }
    fn_800818FC(&sp8C, &sp64);
    fn_8008190C((BufCursor*)((u8*)&sp8C), (BufCursor*)(temp_r27 + 4), (u32)(0x28));
    if (fn_8008FEA0(&sp7C) != 0) {
        return -1;
    }
    if ((fn_8008FD20(&sp6C) == 0) && (fn_80074920(&sp6C, &sp7C, 0x10) != 0)) {
        return -1;
    }
    temp_r3_2 = fn_8008E714(&sp7C, arg1);
    if ((temp_r3_2 == NULL) || (fn_80074920(temp_r3_2 + 0x18, arg1, 0x10) != 0)) {
        return -1;
    }
    temp_r28_2 = temp_r28 - 0x28;
    if (temp_r28_2 >= 8U) {
        fn_800817EC((BufCursor*)(temp_r27 + 4), (u32)(0x28));
        temp_r3 = fn_80091574((s32)(temp_r27), (s32)(temp_r28_2), (s32)((u8*)&sp64), (s32)((u8*)&sp2C), (u8 *)((u8*)&sp28), (s32)(arg3));
        if (temp_r3 < 0) {
            return temp_r3;
        }
    }
    sp18 = &sp7C;
    temp_r6 = FIELD(temp_r3_2, s16 *, 0x28);
    sp1C = temp_r6;
    sp20 = temp_r3_2 + 0x18;
    sp24 = &sp6C;
    fn_8008CAB4(arg3, 0xA, &sp18, temp_r6);
    return 0;
}

s32 fn_80091574(s32 arg0, s32 arg1, s32 arg2, s32 arg3, u8 *arg4, s32 arg5) {
    s32 sp20;
    s16 temp_r0_2;
    s16 var_r0;
    s32 var_r25;
    u8 temp_r0;
    u8 temp_r0_3;
    u8 *temp_r3;
    u8 * temp_r3_2;

    var_r25 = arg1;
loop_22:
    if (var_r25 < 8) {
        return 0;
    }
    temp_r3 = fn_80081840(arg0 + 4);
    temp_r0 = FIELD(temp_r3, u8 *, 1);
    if (temp_r0 == 0) {
        return -0x10E;
    }
    temp_r0_2 = temp_r0 * 8;
    var_r25 -= temp_r0_2;
    if (var_r25 < 0) {
        return -0x10E;
    }
    temp_r0_3 = FIELD(temp_r3, u8 *, 0);
    switch ((s32) temp_r0_3) {                      /* irregular */
    default:
    case 3:
    case 5:
    case 1:
        fn_800817EC((BufCursor*)(arg0 + 4), (u32)(temp_r0_2));
        break;
    case 4:
        var_r0 = *arg4;
        if (var_r0 < temp_r0_2) {

        } else {
            var_r0 = temp_r0_2;
        }
        *arg4 = var_r0;
        fn_800818FC(&sp20, arg3);
        fn_8008190C((BufCursor*)((u8*)&sp20), (BufCursor*)(arg0 + 4), (u32)(*arg4));
        fn_800817EC((BufCursor*)(arg0 + 4), (u32)(temp_r0_2));
        break;
    case 2:
        temp_r3_2 = fn_800931D8((u32)(arg2 + 8), (u32)(temp_r3 + 2), (s16)(temp_r0_2 - 2), (s16)(arg5));
        if ((temp_r3_2 != NULL) && (fn_80074920(arg2 + 8, arg2 + 0x18, 0x10) != 0)) {
            FIELD(temp_r3_2, u8 *, 0xC) = (u8) (FIELD(temp_r3_2, u8 *, 0xC) | 0x80);
        }
        fn_800817EC((BufCursor*)(arg0 + 4), (u32)(temp_r0_2));
        break;
    }
    goto loop_22;
}

s16 fn_800916C4(u8 *arg0, s32 arg1, u8 *arg2, s32 arg3) {
    BufCursor cur;
    u8 hdr[0x18];
    u8 *opt;
    s16 optlen;
    u8 *p;
    s32 len;
    s16 r;

    p = arg0 + 0x18;
    opt = 0;
    optlen = 0;
    len = *(s16 *)(arg0 + 0x18);
    if ((u32)len < 0x18U) {
        return -1;
    }
    fn_800818FC(&cur, hdr);
    fn_8008190C(&cur, (BufCursor *)(p + 4), 0x18);
    if (fn_8008FEA0(hdr + 8) != 0) {
        return -1;
    }
    len -= 0x18;
    if ((u32)len >= 8U) {
        fn_800817EC((BufCursor *)(p + 4), 0x18);
        r = fn_800917D0(p, len, &opt, &optlen);
        if (r < 0) {
            return r;
        }
    }
    if (fn_8008FEA0(arg2) != 0 && ((hdr[4] & 0x40) || optlen == 0)) {
        return -1;
    }
    return fn_80091890(hdr, opt, optlen, arg1, arg2, arg3);
}

s16 fn_800917D0(u8 *p, s32 len, u8 **opt, s16 *optlen) {
    u8 *o;
    s16 n;

    while (len >= 8) {
        o = fn_80081840((BufCursor *)(p + 4));
        if (o[1] == 0) {
            return -0x10E;
        }
        n = o[1] * 8;
        len -= n;
        if (len < 0) {
            return -0x10E;
        }
        if (o[0] != 2) {
            fn_800817EC((BufCursor *)(p + 4), n);
        } else {
            *opt = o + 2;
            *optlen = n - 2;
            fn_800817EC((BufCursor *)(p + 4), n);
        }
    }
    return 0;
}

s32 fn_80091890(u8 *arg0, u8 *arg1, s16 arg2, s32 arg3, u8 *arg4, s32 arg5) {
    u8 *sp34;
    u8 *sp30;
    u8 *sp2C;
    s16 temp_r0;
    s16 var_r0;
    s16 var_r0_2;
    s16 var_r0_3;
    s16 var_r21;
    s16 var_r24;
    s32 temp_r5;
    s32 var_r22;
    u8 *temp_r3;
    u8 *var_r22_2;
    u8 *var_r23;
    u8 *var_r30;

    if (fn_8008F0BC(arg0 + 8, arg5) != 0) {
        sp34 = arg0 + 8;
        fn_8008CAB4(arg5, 1, &sp34);
        return 0;
    }
    if (fn_8008EF50(arg0 + 8, arg5) != 0) {
        return 0;
    }
    var_r24 = FIELD(lbl_804A2330, s16 *, 2);
    var_r30 = FIELD(lbl_804A2330, u8 **, 0xC);
loop_9:
    if (var_r24 <= 0) {
        var_r30 = NULL;
    } else if (((u8) FIELD(var_r30, u8 *, 3) == 1) && (fn_80074920(var_r30 + 0x16, arg0 + 8, 0x10) == 0)) {

    } else {
        var_r24 -= 1;
        var_r30 += 0x48;
        goto loop_9;
    }
    if (var_r30 == NULL) {
        return 0;
    }
    if (((FIELD(var_r30, u8 *, 0xC) ^ FIELD(arg0, u8 *, 4)) & 0x80) && ((arg2 == 0) || (arg1 == NULL) || (((s16) FIELD(var_r30, s16 *, 0x26) == arg2) && (fn_80074920(var_r30 + 0x28, arg1) == 0)) || (FIELD(arg0, u8 *, 4) & 0x20))) {
        if (FIELD(arg0, u8 *, 4) & 0x80) {
            FIELD(var_r30, u8 *, 0xC) = (u8) (FIELD(var_r30, u8 *, 0xC) | 0x80);
            sp34 = arg0 + 8;
            fn_8008CAB4(arg5, 8, &sp34);
        } else {
            var_r23 = NULL;
            FIELD(var_r30, u8 *, 0xC) = (u8) (FIELD(var_r30, u8 *, 0xC) | 0xFF7F);
            var_r21 = FIELD(lbl_804A2330, s16 *, 4);
            var_r22_2 = FIELD(lbl_804A2330, u8 **, 0x10);
loop_27:
            if (var_r21 > 0) {
                if ((u8) FIELD(var_r22_2, u8 *, 3) == 1) {
                    if (fn_80074920(var_r22_2 + 0x14, arg0 + 8, 0x10) == 0) {
                        FIELD(var_r22_2, u8 *, 3) = 0U;
                        FIELD(var_r22_2, s16 *, 6) = 0;
                    } else {
                        var_r23 = var_r22_2;
                    }
                }
                var_r21 -= 1;
                var_r22_2 += 0x24;
                goto loop_27;
            }
            if (var_r23 == NULL) {
                sp34 = arg0 + 8;
                fn_8008CAB4(arg5, 9, &sp34);
            } else {
                sp30 = var_r23 + 0x14;
                sp2C = arg0 + 8;
                fn_8008CAB4(arg5, 7, &sp2C);
            }
        }
    }
    temp_r0 = FIELD(var_r30, s16 *, 4);
    if (temp_r0 != 1) {
        if (temp_r0 < 1) {
            if (temp_r0 < 0) {
                goto block_72;
            }
            if ((arg2 != 0) && (arg1 != NULL)) {
                var_r0 = arg2;
                if ((u32) var_r0 > 0x20U) {
                    var_r0 = 0x20;
                }
                FIELD(var_r30, s16 *, 0x26) = var_r0;
                fn_80074960(var_r30 + 0x28, arg1, FIELD(var_r30, s16 *, 0x26));
                if (FIELD(arg0, u8 *, 4) & 0x40) {
                    FIELD(var_r30, s16 *, 4) = 1;
                    FIELD(var_r30, s16 *, 0xA) = (s16) FIELD(lbl_804A2330, s16 *, 0x26);
                } else {
                    FIELD(var_r30, s16 *, 4) = 2;
                    FIELD(var_r30, s16 *, 0xA) = (s16) FIELD(lbl_804A2330, s16 *, 0x24);
                }
                FIELD(var_r30, u8 *, 0xC) = (u8) FIELD(arg0, u8 *, 4);
                if ((void *) FIELD(var_r30, u8 **, 0x10) != NULL) {
                    temp_r3 = fn_80081C44();
                    if (temp_r3 == NULL) {
                        var_r22 = -0x10E;
                    } else {
                        FIELD(temp_r3, s32 *, 4) = 0;
                        FIELD(temp_r3, s32 *, 8) = (s32) FIELD(FIELD(var_r30, u8 **, 0x10), s16 *, 0x30);
                        FIELD((temp_r3 + (FIELD(temp_r3, s32 *, 4) * 0xC)), s16 *, 0xC) = (s16) FIELD(FIELD(var_r30, u8 **, 0x10), s16 *, 0x30);
                        temp_r5 = FIELD(temp_r3, s32 *, 4) * 0xC;
                        fn_800818FC(temp_r3 + (temp_r5 + 0x10), FIELD(FIELD(var_r30, u8 **, 0x10), s32 *, 0x34), temp_r5);
                        FIELD(temp_r3, s32 *, 4) = (s32) (FIELD(temp_r3, s32 *, 4) + 1);
                        var_r22 = fn_8008C058(temp_r3, FIELD(var_r30, u8 **, 0x10) + 8, FIELD(var_r30, s16 *, 8), var_r30 + 0x28);
                        fn_80081BF8(temp_r3);
                    }
                    FIELD(FIELD(var_r30, u8 **, 0x10), s8 *, 3) = 0;
                    FIELD(var_r30, u8 **, 0x10) = NULL;
                    return var_r22;
                }
                goto block_72;
            }
            goto block_72;
        }
        if (temp_r0 < 5) {
            if ((arg2 != 0) && (arg1 != NULL) && (((s16) FIELD(var_r30, s16 *, 0x26) != arg2) || (fn_80074920(var_r30 + 0x28, arg1) != 0))) {
                if (FIELD(arg0, u8 *, 4) & 0x20) {
                    var_r0_2 = arg2;
                    if ((u32) var_r0_2 > 0x20U) {
                        var_r0_2 = 0x20;
                    }
                    FIELD(var_r30, s16 *, 0x26) = var_r0_2;
                    fn_80074960(var_r30 + 0x28, arg1, FIELD(var_r30, s16 *, 0x26));
                    if (FIELD(arg0, u8 *, 4) & 0x40) {
                        FIELD(var_r30, s16 *, 4) = 1;
                        FIELD(var_r30, s16 *, 0xA) = (s16) FIELD(lbl_804A2330, s16 *, 0x26);
                    } else {
                        FIELD(var_r30, s16 *, 4) = 2;
                        FIELD(var_r30, s16 *, 0xA) = (s16) FIELD(lbl_804A2330, s16 *, 0x24);
                    }
                    FIELD(var_r30, u8 *, 0xC) = (u8) FIELD(arg0, u8 *, 4);
                }
            } else if (FIELD(arg0, u8 *, 4) & 0x40) {
                FIELD(var_r30, s16 *, 4) = 1;
                FIELD(var_r30, s16 *, 0xA) = (s16) FIELD(lbl_804A2330, s16 *, 0x26);
                FIELD(var_r30, u8 *, 0xC) = (u8) FIELD(arg0, u8 *, 4);
            }
        }
        goto block_72;
    }
    if ((arg2 != 0) && (arg1 != NULL) && (((s16) FIELD(var_r30, s16 *, 0x26) != arg2) || (fn_80074920(var_r30 + 0x28, arg1) != 0))) {
        if (FIELD(arg0, u8 *, 4) & 0x20) {
            var_r0_3 = arg2;
            if ((u32) var_r0_3 > 0x20U) {
                var_r0_3 = 0x20;
            }
            FIELD(var_r30, s16 *, 0x26) = var_r0_3;
            fn_80074960(var_r30 + 0x28, arg1, FIELD(var_r30, s16 *, 0x26));
            FIELD(var_r30, u8 *, 0xC) = (u8) FIELD(arg0, u8 *, 4);
            if (FIELD(arg0, u8 *, 4) & 0x40) {
                FIELD(var_r30, s16 *, 4) = 1;
                FIELD(var_r30, s16 *, 0xA) = (s16) FIELD(lbl_804A2330, s16 *, 0x26);
            } else {
                goto block_58;
            }
        } else {
block_58:
            FIELD(var_r30, s16 *, 4) = 2;
            FIELD(var_r30, s16 *, 0xA) = (s16) FIELD(lbl_804A2330, s16 *, 0x24);
        }
    }
block_72:
    return 0;
}

s16 fn_80091D60(u8 *arg0, s32 arg1, s32 arg2, s32 arg3) {
    s32 sp30;
    s32 sp20;
    s32 sp18;
    s16 temp_r31;
    u8 * temp_r3;
    u8 * temp_r30;
    u32 temp_r31_2;

    temp_r30 = arg0 + 0x18;
    temp_r31 = FIELD(arg0, s16 *, 0x18);
    if ((u32) temp_r31 < 0x18U) {
        return -1;
    }
    if ((fn_8008FEBC(arg1) != 0) && (fn_8008F3BC(arg2, arg3) == 0)) {
        return -1;
    }
    fn_800818FC(&sp30, &sp18);
    fn_8008190C((BufCursor*)((u8*)&sp30), (BufCursor*)(temp_r30 + 4), (u32)(0x18));
    if (fn_8008FEA0(&sp20) != 0) {
        return -1;
    }
    temp_r31_2 = temp_r31 - 0x18;
    if (temp_r31_2 >= 8U) {
        fn_800817EC((BufCursor*)(temp_r30 + 4), (u32)(0x18));
        temp_r3 = (u8 *) (fn_80091E54((s32)(temp_r30), (s32)(temp_r31_2), (s32)(arg1), (s32)(arg3)));
        if ((s32) temp_r3 < 0) {
            return (s32) temp_r3;
        }
    }
    return fn_80091F24((s32)((u8*)&sp18), (s32)(arg1), (s32)(arg2), (s32)(arg3));
}

s32 fn_80091E54(s32 arg0, s32 arg1, s32 arg2, s32 arg3) {
    s16 temp_r0_2;
    s32 var_r27;
    u8 temp_r0;
    u8 *temp_r3;

    var_r27 = arg1;
loop_10:
    if (var_r27 < 8) {
        return 0;
    }
    temp_r3 = fn_80081840(arg0 + 4);
    temp_r0 = FIELD(temp_r3, u8 *, 1);
    if (temp_r0 == 0) {
        return -0x10E;
    }
    temp_r0_2 = temp_r0 * 8;
    var_r27 -= temp_r0_2;
    if (var_r27 < 0) {
        return -0x10E;
    }
    if ((s32) FIELD(temp_r3, u8 *, 0) != 1) {
        fn_800817EC((BufCursor*)(arg0 + 4), (u32)(temp_r0_2));
        goto loop_10;
    }
    if (fn_8008FEBC(arg2) != 0) {
        return -0x10E;
    }
    fn_800931D8((u32)(arg2), (u32)(temp_r3 + 2), (s16)(temp_r0_2 - 2), (s16)(arg3));
    fn_800817EC((BufCursor*)(arg0 + 4), (u32)(temp_r0_2));
    goto loop_10;
}

s32 fn_80091F24(s32 arg0, s32 arg1, s32 arg2, s32 arg3) {
    s32 sp4A;
    s8 sp49;
    s8 sp48;
    s32 sp30;
    s32 sp20;
    s32 sp18;
    s32 var_r30;
    s16 temp_r3_2;
    s16 temp_r5;
    u8 * temp_r28;
    u8 *temp_r3;

    var_r30 = 0;
    if (fn_8008F0BC(arg0 + 8, arg3) != 0) {
        sp18 = arg0 + 8;
        fn_8008CAB4(arg3, 1, &sp18);
        return 0;
    }
    if (fn_8008EF50(arg0 + 8, arg3) == 0) {
        return 0;
    }
    fn_80074960((void*)((u8*)&sp20), (const void*)(arg0 + 8), (u32)(0x10));
    temp_r3 = fn_80081C44();
    if (temp_r3 == NULL) {
        return -0x10E;
    }
    FIELD(temp_r3, s32 *, 4) = 0;
    FIELD(temp_r3, s32 *, 8) = 0;
    if (fn_8008FEBC(arg1) != 0) {
        fn_8008FCCC(&sp30, 2);
    } else {
        fn_80074960((void*)((u8*)&sp30), (const void*)(arg1), (u32)(0x10));
    }
    if (fn_8008FEA0(arg2) != 0) {
        temp_r3_2 = fn_8008F9B4(&sp4A, 0x20, arg3);
        if (temp_r3_2 > 0) {
            temp_r5 = temp_r3_2 + 2;
            sp48 = 2;
            sp49 = (s8) (temp_r5 >> 3);
            FIELD(temp_r3, s32 *, 8) = (s32) (FIELD(temp_r3, s32 *, 8) + temp_r5);
            FIELD((temp_r3 + (FIELD(temp_r3, s32 *, 4) * 0xC)), s16 *, 0xC) = temp_r5;
            fn_800818FC(temp_r3 + ((FIELD(temp_r3, s32 *, 4) * 0xC) + 0x10), &sp48, temp_r5);
            var_r30 = 0x20;
            FIELD(temp_r3, s32 *, 4) = (s32) (FIELD(temp_r3, s32 *, 4) + 1);
        }
    }
    temp_r28 = (u8 *) (fn_800928A0((u8 *)(temp_r3), (u8 *)(arg0 + 8), (u8)(var_r30), (u8 *)((u8*)&sp20), (s16)(arg3)));
    fn_80081BF8(temp_r3);
    return (s32) temp_r28;
}

s16 fn_800920B8(u8 *arg0, s32 arg1, s32 arg3) {
    s32 sp28;
    s32 sp18;
    s16 temp_r31;
    u8 * temp_r3;
    u8 * temp_r30;
    u32 temp_r31_2;

    temp_r30 = arg0 + 0x18;
    temp_r31 = FIELD(arg0, s16 *, 0x18);
    if ((u32) temp_r31 < 0x10U) {
        return -1;
    }
    if (fn_8008FD20(arg1) == 0) {
        return -1;
    }
    fn_800818FC(&sp28, &sp18);
    fn_8008190C((BufCursor*)((u8*)&sp28), (BufCursor*)(temp_r30 + 4), (u32)(0x10));
    temp_r31_2 = temp_r31 - 0x10;
    if (temp_r31_2 >= 8U) {
        fn_800817EC((BufCursor*)(temp_r30 + 4), (u32)(0x10));
        temp_r3 = (u8 *) (fn_80092190((s32)(temp_r30), (s32)(temp_r31_2), (u8 *)(arg1), (s32)(arg3)));
        if ((s32) temp_r3 < 0) {
            return (s32) temp_r3;
        }
    }
    return fn_80092390((u8 *)((u8*)&sp18), (s32)(arg1), (s16)(arg3));
}

s32 fn_80092190(s32 arg0, s32 arg1, u8 *arg2, s32 arg3) {
    BufCursor sp58;
    u8 sp38[0x20];
    s32 sp34;
    s32 sp30;
    s16 sp2C;
    u8 *sp28;
    u8 sp20[8];
    s32 sp1C;
    u8 * sp18;
    s16 temp_r0_2;
    s16 var_r27;
    s32 var_r28;
    u8 temp_r0;
    u8 temp_r0_3;
    u8 *temp_r3;
    u8 * temp_r3_2;
    u8 *var_r26;
    u8 *var_r31;

    var_r28 = arg1;
    var_r31 = NULL;
loop_18:
    if (var_r28 < 8) {
        if (var_r31 == NULL) {
            var_r27 = FIELD(lbl_804A2330, s16 *, 2);
            var_r26 = FIELD(lbl_804A2330, u8 **, 0xC);
loop_25:
            if (var_r27 <= 0) {
                var_r26 = NULL;
            } else if (((u8) FIELD(var_r26, u8 *, 3) == 1) && (fn_80074920(var_r26 + 0x16, arg2, 0x10) == 0)) {

            } else {
                var_r27 -= 1;
                var_r26 += 0x48;
                goto loop_25;
            }
            if (var_r26 != NULL) {
                FIELD(var_r26, u8 *, 0xC) = (u8) (FIELD(var_r26, u8 *, 0xC) | 0x80);
            }
        }
        return 0;
    }
    temp_r3 = fn_80081840(arg0 + 4);
    temp_r0 = FIELD(temp_r3, u8 *, 1);
    if (temp_r0 == 0) {
        return -0x10E;
    }
    temp_r0_2 = temp_r0 * 8;
    var_r28 -= temp_r0_2;
    if (var_r28 < 0) {
        return -0x10E;
    }
    temp_r0_3 = FIELD(temp_r3, u8 *, 0);
    switch ((s32) temp_r0_3) {                      /* irregular */
    default:
        fn_800817EC((BufCursor*)(arg0 + 4), (u32)(temp_r0_2));
        break;
    case 1:
        var_r31 = temp_r3 + 2;
        temp_r3_2 = fn_800931D8((u32)(arg2), (u32)(var_r31), (s16)(temp_r0_2 - 2), (s16)(arg3));
        FIELD(temp_r3_2, u8 *, 0xC) = (u8) (FIELD(temp_r3_2, u8 *, 0xC) | 0x80);
        fn_800817EC((BufCursor*)(arg0 + 4), (u32)(temp_r0_2));
        break;
    case 3:
        if ((u32) temp_r0_2 == 0x20U) {
            fn_800818FC(&sp58, sp38);
            fn_8008190C((BufCursor*)((u8*)&sp58), (BufCursor*)(arg0 + 4), (u32)(0x20));
            sp28 = sp38 + 0x10;
            sp2C = sp38[2];
            sp30 = *(u32 *)(sp38 + 8);
            sp34 = *(u32 *)(sp38 + 4);
            fn_8008CAB4(arg3, 2, &sp28, *(u32 *)(sp38 + 8));
        }
        fn_800817EC((BufCursor*)(arg0 + 4), (u32)(temp_r0_2));
        break;
    case 5:
        if ((u32) temp_r0_2 == 8U) {
            fn_800818FC(&sp58, sp20);
            fn_8008190C((BufCursor*)((u8*)&sp58), (BufCursor*)(arg0 + 4), (u32)(8));
            sp18 = arg2;
            sp1C = *(u32 *)(sp20 + 4);
            fn_8008CAB4(arg3, 4, &sp18);
        }
        fn_800817EC((BufCursor*)(arg0 + 4), (u32)(temp_r0_2));
        break;
    }
    goto loop_18;
}

s32 fn_80092390(u8 *arg0, s32 arg1, s16 arg2) {
    s32 sp2C;
    u8 *sp28;
    s32 sp24;
    u8 sp20;
    s32 sp1C;
    s16 var_r24;
    s16 var_r28;
    s16 var_r30_2;
    s16 var_r31;
    u32 temp_r0;
    u32 temp_r0_2;
    u8 *var_r24_2;
    u8 *var_r24_3;
    u8 *var_r24_4;
    u8 *var_r30;
    u8 *var_r30_3;

    var_r24 = FIELD(lbl_804A2330, s16 *, 4);
    var_r30 = FIELD(lbl_804A2330, u8 **, 0x10);
loop_5:
    if (var_r24 <= 0) {
        var_r30 = NULL;
    } else if (((u8) FIELD(var_r30, u8 *, 3) == 1) && (fn_80074920(var_r30 + 0x14, arg1, 0x10) == 0)) {

    } else {
        var_r24 -= 1;
        var_r30 += 0x24;
        goto loop_5;
    }
    if (var_r30 == NULL) {
        if ((u16) FIELD(arg0, u16 *, 6) != 0) {
            fn_80093630(arg1, arg0, arg2);
            sp2C = arg1;
            fn_8008CAB4(arg2, 5, &sp2C);
        } else {
            var_r28 = FIELD(lbl_804A2330, s16 *, 2);
            var_r24_2 = FIELD(lbl_804A2330, u8 **, 0xC);
loop_15:
            if (var_r28 <= 0) {
                var_r24_2 = NULL;
            } else if (((u8) FIELD(var_r24_2, u8 *, 3) == 1) && (fn_80074920(var_r24_2 + 0x16, arg1, 0x10) == 0)) {

            } else {
                var_r28 -= 1;
                var_r24_2 += 0x48;
                goto loop_15;
            }
            if (var_r24_2 != NULL) {
                FIELD(var_r24_2, u8 *, 0xC) = (u8) (FIELD(var_r24_2, u8 *, 0xC) & 0xFFFFFF7F);
            }
            sp2C = arg1;
            fn_8008CAB4(arg2, 6, &sp2C);
        }
    } else if ((u16) FIELD(arg0, u16 *, 6) != 0) {
        sp2C = arg1;
        fn_8008CAB4(arg2, 5, &sp2C);
        FIELD(var_r30, s16 *, 4) = arg2;
        FIELD(var_r30, s16 *, 8) = (s16) FIELD(arg0, u16 *, 6);
        temp_r0 = FIELD(arg0, u32 *, 8);
        if (temp_r0 != 0) {
            FIELD(var_r30, u32 *, 0xC) = temp_r0;
            FIELD(lbl_804A2330, s16 *, 0x26) = (s16) (FIELD(var_r30, u32 *, 0xC) / 1000);
        }
        temp_r0_2 = FIELD(arg0, u32 *, 0xC);
        if (temp_r0_2 != 0) {
            FIELD(var_r30, u32 *, 0x10) = temp_r0_2;
            FIELD(lbl_804A2330, s16 *, 0x28) = (s16) (FIELD(var_r30, u32 *, 0x10) / 1000);
            FIELD(lbl_804A2330, s16 *, 0x2A) = (s16) ((FIELD(var_r30, u32 *, 0x10) / 1000) + 1);
        }
    } else {
        var_r30_2 = FIELD(lbl_804A2330, s16 *, 2);
        var_r24_3 = FIELD(lbl_804A2330, u8 **, 0xC);
loop_30:
        if (var_r30_2 <= 0) {
            var_r24_3 = NULL;
        } else if (((u8) FIELD(var_r24_3, u8 *, 3) == 1) && (fn_80074920(var_r24_3 + 0x16, arg1, 0x10) == 0)) {

        } else {
            var_r30_2 -= 1;
            var_r24_3 += 0x48;
            goto loop_30;
        }
        if (var_r24_3 != NULL) {
            FIELD(var_r24_3, u8 *, 0xC) = (u8) (FIELD(var_r24_3, u8 *, 0xC) & 0xFFFFFF7F);
        }
        var_r24_4 = NULL;
        var_r31 = FIELD(lbl_804A2330, s16 *, 4);
        var_r30_3 = FIELD(lbl_804A2330, u8 **, 0x10);
loop_40:
        if (var_r31 > 0) {
            if ((u8) FIELD(var_r30_3, u8 *, 3) == 1) {
                if (fn_80074920(var_r30_3 + 0x14, arg1, 0x10) == 0) {
                    FIELD(var_r30_3, u8 *, 3) = 0U;
                    FIELD(var_r30_3, s16 *, 6) = 0;
                } else {
                    var_r24_4 = var_r30_3;
                }
            }
            var_r31 -= 1;
            var_r30_3 += 0x24;
            goto loop_40;
        }
        if (var_r24_4 == NULL) {
            sp2C = arg1;
            fn_8008CAB4(arg2, 6, &sp2C);
        } else {
            sp28 = var_r24_4 + 0x14;
            sp24 = arg1;
            fn_8008CAB4(arg2, 7, &sp24);
        }
    }
    if ((u8) FIELD(arg0, u8 *, 4) != 0) {
        sp1C = arg1;
        sp20 = FIELD(arg0, u8 *, 4);
        fn_8008CAB4(arg2, 3, &sp1C);
    }
    return 0;
}

s16 fn_8009269C(u8 *arg0, s32 arg1, s32 arg3) {
    s32 sp28;
    s32 sp20;
    s32 sp18;
    s16 temp_r31;
    u8 * temp_r3;
    u8 * temp_r30;
    u32 temp_r31_2;

    temp_r30 = arg0 + 0x18;
    temp_r31 = FIELD(arg0, s16 *, 0x18);
    if ((u32) temp_r31 < 8U) {
        return -1;
    }
    fn_800818FC(&sp28, &sp20);
    fn_8008190C((BufCursor*)((u8*)&sp28), (BufCursor*)(temp_r30 + 4), (u32)(8));
    temp_r31_2 = temp_r31 - 8;
    if (temp_r31_2 >= 8U) {
        fn_800817EC((BufCursor*)(temp_r30 + 4), (u32)(8));
        temp_r3 = (u8 *) (fn_80092764((u8 *)(temp_r30), (s32)(temp_r31_2), (u8 *)(arg1), (s32)(arg3)));
        if ((s32) temp_r3 < 0) {
            return (s32) temp_r3;
        }
    }
    sp18 = arg1;
    fn_8008CAB4(arg3, 0xC, &sp18);
    return 0;
}

s32 fn_80092764(u8 *p, s32 len, u8 *addr, s32 arg3) {
    s16 n;
    u8 *found;
    u8 *o;

    found = NULL;
    while (len >= 8) {
        o = fn_80081840((BufCursor *)(p + 4));
        if (o[1] == 0) {
            return -0x10E;
        }
        n = o[1] * 8;
        len -= n;
        if (len < 0) {
            return -0x10E;
        }
        if ((s32)o[0] != 1) {
            fn_800817EC((BufCursor *)(p + 4), n);
        } else {
            if (fn_8008FEBC(addr) == 0) {
                found = o + 2;
                fn_800931D8((u32)addr, (u32)found, n - 2, arg3);
            }
            fn_800817EC((BufCursor *)(p + 4), n);
        }
    }
    if (found != NULL) {
        n = *(s16 *)(lbl_804A2330 + 2);
        o = *(u8 **)(lbl_804A2330 + 0xC);
        for (; n > 0; n--, o += 0x48) {
            if (o[3] == 1 && fn_80074920(o + 0x16, addr, 0x10) == 0) {
                goto done;
            }
        }
        o = NULL;
    done:
        if (o != NULL) {
            o[0xC] &= ~0x80;
        }
    }
    return 0;
}

s16 fn_800928A0(u8 *arg0, u8 *arg1, u8 arg2, u8 *arg3, s16 arg4) {
    s32 sp3C;
    s32 sp39;
    u8 sp38;
    s16 sp36;
    s8 sp35;
    s8 sp34;
    s32 sp2C;
    u8 * sp28;
    u8 *sp24;
    u8 *sp1C;
    u8 * var_r24;
    s16 temp_r0;
    s16 temp_r23;
    s16 temp_r3_2;
    s16 var_r26;
    s8 *var_r29;
    u8 * temp_r3_4;
    u32 var_r31;
    u8 *temp_r25;
    u8 * temp_r3;
    u8 *temp_r3_3;
    u8 *var_r6;

    if (fn_8008FEA0(arg1) != 0) {
        return -0x10E;
    }
    if (fn_8008FEBC(arg3) != 0) {
        temp_r3_2 = fn_8008FA84(arg3, arg4);
        if (temp_r3_2 < 0) {
            return temp_r3_2;
        }
        goto block_7;
    }
    if (fn_8008EDE4(arg3, arg4) == 0) {
        return -0x10E;
    }
block_7:
    FIELD(arg3, s16 *, 0x24) = 0;
    FIELD(arg3, s32 *, 0x20) = 0;
    FIELD(arg3, u8 *, 0x27) = 0x3AU;
    FIELD(arg3, s8 *, 0x26) = 0xFF;
    FIELD(arg0, s32 *, 8) = (s32) (FIELD(arg0, s32 *, 8) + 0x18);
    FIELD((arg0 + (FIELD(arg0, u32 *, 4) * 0xC)), s16 *, 0xC) = 0x18;
    fn_800818FC(arg0 + ((FIELD(arg0, u32 *, 4) * 0xC) + 0x10), &sp34, 0x18);
    FIELD(arg0, u32 *, 4) = (u32) (FIELD(arg0, u32 *, 4) + 1);
    sp34 = 0x88;
    sp35 = 0;
    sp38 = arg2;
    fn_80074940(&sp39, 0, 3);
    fn_80074960(&sp3C, arg1, 0x10);
    if ((fn_8008FEA0(arg3 + 0x10) != 0) || (fn_8008EB5C(arg4) == 0)) {
        sp38 |= 0xFFBF;
        sp36 = 0;
        sp36 = fn_8008C4F0(arg3, arg3 + 0x10, FIELD(arg3, u8 *, 0x27), arg0, 1);
        var_r6 = NULL;
        goto block_34;
    }
    temp_r3 = fn_800933D8((s32)(arg3 + 0x10), (s32)(0), (s16)(0));
    if (temp_r3 == NULL) {
        return -0x10E;
    }
    sp38 |= 0x40;
    sp36 = 0;
    sp36 = fn_8008C4F0(arg3, arg3 + 0x10, FIELD(arg3, u8 *, 0x27), arg0, 1);
    temp_r0 = FIELD(temp_r3, s16 *, 6);
    if (temp_r0 != 2) {
        if (temp_r0 < 2) {

        }
        FIELD(temp_r3, s16 *, 8) = arg4;
        FIELD(temp_r3, s16 *, 4) = 0;
        FIELD(temp_r3, s16 *, 0xA) = (s16) FIELD(lbl_804A2330, s16 *, 0x2A);
        FIELD(temp_r3, s16 *, 0x14) = 0;
        fn_80074960(temp_r3 + 0x16, arg3 + 0x10, 0x10);
        if ((void *) FIELD(temp_r3, u8 **, 0x10) == NULL) {
            FIELD(temp_r3, u8 **, 0x10) = fn_800937E0();
        }
        temp_r25 = FIELD(temp_r3, u8 **, 0x10);
        var_r31 = FIELD(arg0, u32 *, 4);
        var_r29 = FIELD(temp_r25, s8 **, 0x34);
        FIELD(temp_r25, s16 *, 0x30) = 0;
        var_r24 = arg0 + (var_r31 * 0xC);
loop_23:
        if (var_r31 == 0) {
            var_r26 = 0;
        } else {
            temp_r23 = *var_r24;
            FIELD(temp_r25, s16 *, 0x30) = (s16) (FIELD(temp_r25, s16 *, 0x30) + temp_r23);
            if ((s16) FIELD(temp_r25, s16 *, 0x30) > (s16) FIELD(lbl_804A2330, s16 *, 0x14)) {
                var_r26 = -0x10E;
            } else {
                fn_800818FC(&sp2C, var_r29);
                fn_8008190C((BufCursor*)((u8*)&sp2C), (BufCursor*)(arg0 + (((var_r31 - 1) * 0xC) + 0x10)), (u32)(temp_r23));
                var_r29 = &var_r29[temp_r23];
                var_r24 -= 0xC;
                var_r31 -= 1;
                goto loop_23;
            }
        }
        if (var_r26 < 0) {
            temp_r3_3 = FIELD(temp_r3, u8 **, 0x10);
            if (temp_r3_3 != NULL) {
                FIELD(temp_r3_3, s8 *, 3) = 0;
                FIELD(temp_r3, u8 **, 0x10) = NULL;
            }
            if (FIELD(temp_r3, u8 *, 0xC) & 0x80) {
                temp_r3_4 = fn_8009356C((s32)(temp_r3 + 0x16));
                if (temp_r3_4 == 0U) {
                    sp1C = temp_r3 + 0x16;
                    fn_8008CAB4(FIELD(temp_r3, s16 *, 8), 6, &sp1C);
                } else {
                    sp28 = temp_r3_4 + 0x14;
                    sp24 = temp_r3 + 0x16;
                    fn_8008CAB4(FIELD(temp_r3, s16 *, 8), 7, &sp24);
                }
            }
            FIELD(temp_r3, s8 *, 3) = 0;
            FIELD(temp_r3, s16 *, 0x26) = 0;
            return var_r26;
        }
        fn_80074960(FIELD(temp_r3, u8 **, 0x10) + 8, arg3, 0x28);
        return fn_80092C18(temp_r3);
    }
    var_r6 = temp_r3 + 0x28;
block_34:
    return fn_8008C058(arg0, arg3, arg4, var_r6);
}

s32 fn_80092C18(u8 *arg0) {
    s32 sp2C;
    s32 sp1C;
    u8 * sp18;
    u8 *sp14;
    u8 *spC;
    s16 temp_r31;
    u8 * temp_r3_3;
    u8 *temp_r3;
    u8 *temp_r3_2;
    u8 *temp_r3_4;

    temp_r3 = fn_80081C44();
    if (temp_r3 == NULL) {
        temp_r3_2 = FIELD(arg0, u8 **, 0x10);
        if (temp_r3_2 != NULL) {
            FIELD(temp_r3_2, s8 *, 3) = 0;
            FIELD(arg0, u8 **, 0x10) = NULL;
        }
        if (FIELD(arg0, u8 *, 0xC) & 0x80) {
            temp_r3_3 = fn_8009356C((s32)(arg0 + 0x16));
            if (temp_r3_3 == 0U) {
                spC = arg0 + 0x16;
                fn_8008CAB4(FIELD(arg0, s16 *, 8), 6, &spC);
            } else {
                sp18 = temp_r3_3 + 0x14;
                sp14 = arg0 + 0x16;
                fn_8008CAB4(FIELD(arg0, s16 *, 8), 7, &sp14);
            }
        }
        FIELD(arg0, s8 *, 3) = 0;
        FIELD(arg0, s16 *, 0x26) = 0;
        return -0x10E;
    }
    FIELD(temp_r3, s32 *, 4) = 0;
    FIELD(temp_r3, s32 *, 8) = 0;
    temp_r3_4 = FIELD(arg0, u8 **, 0x10);
    if ((temp_r3_4 != NULL) && (fn_8008ECAC(temp_r3_4 + 8, FIELD(arg0, s16 *, 8)) != 0)) {
        fn_80074960(&sp1C, FIELD(arg0, u8 **, 0x10) + 8, 0x10);
    } else {
        fn_8008FA84(&sp1C, FIELD(arg0, s16 *, 8));
    }
    fn_8008FC14(&sp2C, arg0 + 0x16);
    temp_r31 = fn_80092EA4((u8 *)(temp_r3), (s32)(arg0 + 0x16), (u8 *)((u8*)&sp1C), (s32)(FIELD(arg0, s16 *, 8)), (s32)(0));
    fn_80081BF8(temp_r3);
    return temp_r31;
}

s32 fn_80092D5C(u8 *arg0) {
    s32 sp2C;
    s32 sp1C;
    u8 * sp18;
    u8 *sp14;
    u8 *spC;
    s16 temp_r31;
    u8 * temp_r3_3;
    u8 *temp_r3;
    u8 *temp_r3_2;
    u8 *temp_r3_4;

    temp_r3 = fn_80081C44();
    if (temp_r3 == NULL) {
        temp_r3_2 = FIELD(arg0, u8 **, 0x10);
        if (temp_r3_2 != NULL) {
            FIELD(temp_r3_2, s8 *, 3) = 0;
            FIELD(arg0, u8 **, 0x10) = NULL;
        }
        if (FIELD(arg0, u8 *, 0xC) & 0x80) {
            temp_r3_3 = fn_8009356C((s32)(arg0 + 0x16));
            if (temp_r3_3 == 0U) {
                spC = arg0 + 0x16;
                fn_8008CAB4(FIELD(arg0, s16 *, 8), 6, &spC);
            } else {
                sp18 = temp_r3_3 + 0x14;
                sp14 = arg0 + 0x16;
                fn_8008CAB4(FIELD(arg0, s16 *, 8), 7, &sp14);
            }
        }
        FIELD(arg0, s8 *, 3) = 0;
        FIELD(arg0, s16 *, 0x26) = 0;
        return -0x10E;
    }
    FIELD(temp_r3, s32 *, 4) = 0;
    FIELD(temp_r3, s32 *, 8) = 0;
    temp_r3_4 = FIELD(arg0, u8 **, 0x10);
    if ((temp_r3_4 != NULL) && (fn_8008ECAC(temp_r3_4 + 8, FIELD(arg0, s16 *, 8)) != 0)) {
        fn_80074960(&sp1C, FIELD(arg0, u8 **, 0x10) + 8, 0x10);
    } else {
        fn_8008FA84(&sp1C, FIELD(arg0, s16 *, 8));
    }
    fn_80074960(&sp2C, arg0 + 0x16, 0x10);
    temp_r31 = fn_80092EA4((u8 *)(temp_r3), (s32)(arg0 + 0x16), (u8 *)((u8*)&sp1C), (s32)(FIELD(arg0, s16 *, 8)), (s32)(arg0 + 0x28));
    fn_80081BF8(temp_r3);
    return temp_r31;
}

s16 fn_80092EA4(u8 *arg0, s32 arg1, u8 *arg2, s32 arg3, s32 arg4) {
    s32 sp48;
    s32 sp44;
    s16 sp42;
    s8 sp41;
    s8 sp40;
    s32 sp1E;
    s8 sp1D;
    s8 sp1C;
    s16 temp_r3;
    s16 temp_r3_2;
    s16 temp_r5;
    s32 var_r30;

    var_r30 = arg4;
    if (fn_8008FEA0(arg1) != 0) {
        return -0x10E;
    }
    if (fn_8008FEA0(arg2 + 0x10) != 0) {
        var_r30 = 0;
    }
    if (fn_8008FEBC(arg2) == 0) {
        temp_r3 = fn_8008F540(arg2, arg3);
        if (temp_r3 < 0) {
            return temp_r3;
        }
        temp_r3_2 = fn_8008F9B4(&sp1E, 0x20, arg3);
        if (temp_r3_2 > 0) {
            temp_r5 = temp_r3_2 + 2;
            sp1C = 1;
            sp1D = (s8) (temp_r5 >> 3);
            FIELD(arg0, s32 *, 8) = (s32) (FIELD(arg0, s32 *, 8) + temp_r5);
            FIELD((arg0 + (FIELD(arg0, s32 *, 4) * 0xC)), s16 *, 0xC) = temp_r5;
            fn_800818FC(arg0 + ((FIELD(arg0, s32 *, 4) * 0xC) + 0x10), &sp1C, temp_r5);
            FIELD(arg0, s32 *, 4) = (s32) (FIELD(arg0, s32 *, 4) + 1);
        }
        goto block_9;
    }
block_9:
    FIELD(arg2, s16 *, 0x24) = 0;
    FIELD(arg2, s32 *, 0x20) = 0;
    FIELD(arg2, u8 *, 0x27) = 0x3AU;
    FIELD(arg2, s8 *, 0x26) = 0xFF;
    FIELD(arg0, s32 *, 8) = (s32) (FIELD(arg0, s32 *, 8) + 0x18);
    FIELD((arg0 + (FIELD(arg0, s32 *, 4) * 0xC)), s16 *, 0xC) = 0x18;
    fn_800818FC(arg0 + ((FIELD(arg0, s32 *, 4) * 0xC) + 0x10), &sp40, 0x18);
    FIELD(arg0, s32 *, 4) = (s32) (FIELD(arg0, s32 *, 4) + 1);
    sp40 = 0x87;
    sp41 = 0;
    sp44 = 0;
    fn_80074960((void*)((u8*)&sp48), (const void*)(arg1), (u32)(0x10));
    sp42 = 0;
    sp42 = fn_8008C4F0(arg2, arg2 + 0x10, FIELD(arg2, u8 *, 0x27), arg0, 1);
    return fn_8008C058(arg0, arg2, arg3, var_r30);
}

s32 fn_80093054(u8 *arg0, u8 *arg1, s32 arg2) {
    s32 sp3C;
    s16 sp3A;
    s8 sp39;
    s8 sp38;
    s32 sp16;
    s8 sp15;
    s8 sp14;
    s16 temp_r3;
    s16 temp_r5;

    if (fn_8008FEA0(arg1 + 0x10) == 0) {
        return -0x10E;
    }
    if (fn_8008FEBC(arg1) == 0) {
        temp_r3 = fn_8008F9B4(&sp16, 0x20, arg2);
        if (temp_r3 > 0) {
            temp_r5 = temp_r3 + 2;
            sp14 = 1;
            sp15 = (s8) (temp_r5 >> 3);
            FIELD(arg0, s32 *, 8) = (s32) (FIELD(arg0, s32 *, 8) + temp_r5);
            FIELD((arg0 + (FIELD(arg0, s32 *, 4) * 0xC)), s16 *, 0xC) = temp_r5;
            fn_800818FC(arg0 + ((FIELD(arg0, s32 *, 4) * 0xC) + 0x10), &sp14, temp_r5);
            FIELD(arg0, s32 *, 4) = (s32) (FIELD(arg0, s32 *, 4) + 1);
        }
    }
    FIELD(arg1, s16 *, 0x24) = 0;
    FIELD(arg1, s32 *, 0x20) = 0;
    FIELD(arg1, u8 *, 0x27) = 0x3AU;
    FIELD(arg1, s8 *, 0x26) = 0xFF;
    FIELD(arg0, s32 *, 8) = (s32) (FIELD(arg0, s32 *, 8) + 8);
    FIELD((arg0 + (FIELD(arg0, s32 *, 4) * 0xC)), s16 *, 0xC) = 8;
    fn_800818FC(arg0 + ((FIELD(arg0, s32 *, 4) * 0xC) + 0x10), &sp38, 8);
    FIELD(arg0, s32 *, 4) = (s32) (FIELD(arg0, s32 *, 4) + 1);
    sp38 = 0x85;
    sp39 = 0;
    sp3C = 0;
    sp3A = 0;
    sp3A = fn_8008C4F0(arg1, arg1 + 0x10, FIELD(arg1, u8 *, 0x27), arg0, 1);
    return fn_8008C058(arg0, arg1, arg2, 0);
}

u8 *fn_800931D8(u32 arg0, u32 arg1, s16 arg2, s16 arg3) {
    s16 temp_r0;
    s16 var_r0;
    s16 var_r0_2;
    s32 temp_r5;
    u8 *temp_r3;
    u8 *temp_r3_2;

    if (arg0 == 0U) {
        return NULL;
    }
    if ((arg2 == 0) || (arg1 == 0U)) {
        return NULL;
    }
    temp_r3 = fn_800933D8(arg0, arg1, arg2);
    if (temp_r3 == NULL) {
        return NULL;
    }
    temp_r0 = FIELD(temp_r3, s16 *, 6);
    switch (temp_r0) {                              /* irregular */
    case 0:
        FIELD(temp_r3, s8 *, 3) = 1;
        /* fallthrough */
    case 1:
        fn_80074960((void*)(temp_r3 + 0x16), (const void*)(arg0), (u32)(0x10));
        var_r0 = arg2;
        if ((u32) var_r0 > 0x20U) {
            var_r0 = 0x20;
        }
        FIELD(temp_r3, s16 *, 0x26) = var_r0;
        fn_80074960((void*)(temp_r3 + 0x28), (const void*)(arg1), (u32)(FIELD(temp_r3, s16 *, 0x26)));
        FIELD(temp_r3, s16 *, 4) = 2;
        FIELD(temp_r3, s16 *, 0xA) = (s16) FIELD(lbl_804A2330, s16 *, 0x24);
        FIELD(temp_r3, s16 *, 8) = arg3;
        break;
    case 2:
        var_r0_2 = arg2;
        if ((u32) var_r0_2 > 0x20U) {
            var_r0_2 = 0x20;
        }
        FIELD(temp_r3, s16 *, 0x26) = var_r0_2;
        fn_80074960((void*)(temp_r3 + 0x28), (const void*)(arg1), (u32)(FIELD(temp_r3, s16 *, 0x26)));
        if (((s16) FIELD(temp_r3, s16 *, 4) == 0) && ((void *) FIELD(temp_r3, u8 **, 0x10) != NULL)) {
            temp_r3_2 = fn_80081C44();
            if (temp_r3_2 == NULL) {

            } else {
                FIELD(temp_r3_2, s32 *, 4) = 0;
                FIELD(temp_r3_2, s32 *, 8) = (s32) FIELD(FIELD(temp_r3, u8 **, 0x10), s16 *, 0x30);
                FIELD((temp_r3_2 + (FIELD(temp_r3_2, s32 *, 4) * 0xC)), s16 *, 0xC) = (s16) FIELD(FIELD(temp_r3, u8 **, 0x10), s16 *, 0x30);
                temp_r5 = FIELD(temp_r3_2, s32 *, 4) * 0xC;
                fn_800818FC(temp_r3_2 + (temp_r5 + 0x10), FIELD(FIELD(temp_r3, u8 **, 0x10), s32 *, 0x34), temp_r5);
                FIELD(temp_r3_2, s32 *, 4) = (s32) (FIELD(temp_r3_2, s32 *, 4) + 1);
                fn_8008C058(temp_r3_2, FIELD(temp_r3, u8 **, 0x10) + 8, FIELD(temp_r3, s16 *, 8), temp_r3 + 0x28);
                fn_80081BF8(temp_r3_2);
            }
            FIELD(FIELD(temp_r3, u8 **, 0x10), s8 *, 3) = 0;
            FIELD(temp_r3, u8 **, 0x10) = NULL;
        }
        FIELD(temp_r3, s16 *, 4) = 2;
        FIELD(temp_r3, s16 *, 0xA) = (s16) FIELD(lbl_804A2330, s16 *, 0x24);
        FIELD(temp_r3, s16 *, 8) = arg3;
        break;
    case 3:
        FIELD(temp_r3, s16 *, 8) = arg3;
        break;
    }
    return temp_r3;
}

u8 *fn_800933D8(s32 arg0, s32 arg1, s16 arg2) {
    s16 temp_r3;
    s16 temp_r3_2;
    s16 var_r22;
    s16 var_r23;
    s16 var_r27;
    u8 *var_r24;
    u8 *var_r25;
    u8 *var_r26;
    u8 *var_r31;

    var_r26 = 0 /* saved_reg_r26 */;
    var_r25 = NULL;
    var_r24 = NULL;
    var_r23 = FIELD(lbl_804A2330, s16 *, 0x24);
    var_r22 = FIELD(lbl_804A2330, s16 *, 0x24);
    if (arg0 == 0) {
        return NULL;
    }
    var_r27 = FIELD(lbl_804A2330, s16 *, 2);
    var_r31 = FIELD(lbl_804A2330, u8 **, 0xC);
loop_23:
    if (var_r27 <= 0) {
        if (var_r24 != NULL) {
            FIELD(var_r24, s16 *, 6) = 0;
            return var_r24;
        }
        if (var_r25 != NULL) {
            FIELD(var_r25, s16 *, 6) = 1;
            return var_r25;
        }
        FIELD(var_r26, s16 *, 6) = 1;
        return var_r26;
    }
    if ((u8) FIELD(var_r31, u8 *, 3) != 1) {
        if (var_r24 == NULL) {
            var_r24 = var_r31;
        }
        goto block_22;
    }
    if (fn_80074920(var_r31 + 0x16, arg0, 0x10) == 0) {
        if (arg2 == 0) {
            if ((s16) FIELD(var_r31, s16 *, 0x26) != 0) {
                FIELD(var_r31, s16 *, 6) = 2;
            } else {
                FIELD(var_r31, s16 *, 6) = 3;
            }
        } else if (((s16) FIELD(var_r31, s16 *, 0x26) != arg2) || (fn_80074920(var_r31 + 0x28, arg1) != 0)) {
            FIELD(var_r31, s16 *, 6) = 2;
        } else {
            FIELD(var_r31, s16 *, 6) = 3;
        }
        return var_r31;
    }
    if ((s16) FIELD(var_r31, s16 *, 4) != 2) {
        temp_r3 = FIELD(var_r31, s16 *, 0xA);
        if (temp_r3 < var_r23) {
            var_r26 = var_r31;
            var_r23 = temp_r3;
        }
    } else {
        temp_r3_2 = FIELD(var_r31, s16 *, 0xA);
        if (temp_r3_2 < var_r22) {
            var_r25 = var_r31;
            var_r22 = temp_r3_2;
        }
    }
block_22:
    var_r27 -= 1;
    var_r31 += 0x48;
    goto loop_23;
}

u8 *fn_8009356C(s32 arg0) {
    s16 var_r31;
    u8 *var_r28;
    u8 *var_r29;
    u8 *var_r30;

    var_r29 = NULL;
    var_r28 = NULL;
    var_r31 = FIELD(lbl_804A2330, s16 *, 4);
    var_r30 = FIELD(lbl_804A2330, u8 **, 0x10);
loop_9:
    if (var_r31 > 0) {
        if ((u8) FIELD(var_r30, u8 *, 3) == 1) {
            if (fn_80074920(var_r30 + 0x14, arg0, 0x10) == 0) {
                var_r29 = var_r30;
                FIELD(var_r30, s16 *, 6) = (s16) (FIELD(var_r30, s16 *, 6) + 1);
            } else if (var_r28 == NULL) {
                var_r28 = var_r30;
            } else if ((s16) FIELD(var_r30, s16 *, 6) <= (s16) FIELD(var_r28, s16 *, 6)) {
                var_r28 = var_r30;
            }
        }
        var_r31 -= 1;
        var_r30 += 0x24;
        goto loop_9;
    }
    if (var_r28 == NULL) {
        return var_r29;
    }
    return var_r28;
}

s32 fn_80093630(s32 arg0, u8 *arg1, s16 arg2) {
    s16 temp_r3;
    s16 var_r25;
    s16 var_r30;
    u32 temp_r0;
    u32 temp_r0_2;
    u32 temp_r0_3;
    u32 temp_r0_4;
    u8 *var_r26;
    u8 *var_r27;
    u8 *var_r28;
    u8 *var_r30_2;

    var_r27 = 0 /* saved_reg_r27 */;
    var_r26 = NULL;
    var_r25 = FIELD(lbl_804A2330, s16 *, 0x24);
    var_r30 = FIELD(lbl_804A2330, s16 *, 4);
    var_r28 = FIELD(lbl_804A2330, u8 **, 0x10);
loop_13:
    if (var_r30 <= 0) {
        if (var_r26 != NULL) {
            FIELD(var_r26, s8 *, 3) = 1;
            var_r30_2 = var_r26;
            goto block_19;
        }
        if (var_r27 != NULL) {
            var_r30_2 = var_r27;
block_19:
            fn_80074960((void*)(var_r30_2 + 0x14), (const void*)(arg0), (u32)(0x10));
            FIELD(var_r30_2, s16 *, 4) = arg2;
            FIELD(var_r30_2, s16 *, 8) = (s16) FIELD(arg1, s16 *, 6);
            temp_r0 = FIELD(arg1, u32 *, 8);
            if (temp_r0 != 0) {
                FIELD(var_r30_2, u32 *, 0xC) = temp_r0;
                FIELD(lbl_804A2330, s16 *, 0x26) = (s16) (FIELD(var_r30_2, u32 *, 0xC) / 1000);
            }
            temp_r0_2 = FIELD(arg1, u32 *, 0xC);
            if (temp_r0_2 != 0) {
                FIELD(var_r30_2, u32 *, 0x10) = temp_r0_2;
                FIELD(lbl_804A2330, s16 *, 0x28) = (s16) (FIELD(var_r30_2, u32 *, 0x10) / 1000);
                FIELD(lbl_804A2330, s16 *, 0x2A) = (s16) ((FIELD(var_r30_2, u32 *, 0x10) / 1000) + 1);
            }
            return 0;
        }
        return -0x10E;
    }
    if ((u8) FIELD(var_r28, u8 *, 3) != 1) {
        if (var_r26 == NULL) {
            var_r26 = var_r28;
        }
        goto block_12;
    }
    if (fn_80074920(var_r28 + 0x14, arg0, 0x10) == 0) {
        FIELD(var_r28, s16 *, 4) = arg2;
        FIELD(var_r28, s16 *, 8) = (s16) FIELD(arg1, s16 *, 6);
        temp_r0_3 = FIELD(arg1, u32 *, 8);
        if (temp_r0_3 != 0) {
            FIELD(var_r28, u32 *, 0xC) = temp_r0_3;
        }
        temp_r0_4 = FIELD(arg1, u32 *, 0xC);
        if (temp_r0_4 != 0) {
            FIELD(var_r28, u32 *, 0x10) = temp_r0_4;
        }
        return 0;
    }
    temp_r3 = FIELD(var_r28, s16 *, 8);
    if (temp_r3 < var_r25) {
        var_r27 = var_r28;
        var_r25 = temp_r3;
    }
block_12:
    var_r30 -= 1;
    var_r28 += 0x24;
    goto loop_13;
}

u8 *fn_800937E0(void) {
    s16 temp_r5;
    s16 var_r5;
    s16 var_r6;
    s16 var_r9;
    u8 *var_r3;
    u8 *var_r3_2;
    u8 *var_r7;
    u8 *var_r8;

    var_r9 = FIELD(lbl_804A2330, s16 *, 0x24);
    var_r3 = NULL;
    var_r6 = FIELD(lbl_804A2330, s16 *, 0);
    var_r7 = FIELD(lbl_804A2330, u8 **, 8);
loop_7:
    if (var_r6 > 0) {
        if ((u8) FIELD(var_r7, u8 *, 3) != 1) {
            if (var_r3 == NULL) {
                var_r3 = var_r7;
            }
        } else {
            temp_r5 = FIELD(var_r7, s16 *, 4);
            if (temp_r5 < var_r9) {
                var_r8 = var_r7;
                var_r9 = temp_r5;
            }
        }
        var_r6 -= 1;
        var_r7 += 0x38;
        goto loop_7;
    }
    if (var_r3 != NULL) {
        FIELD(var_r3, s8 *, 3) = 1;
        return var_r3;
    }
    var_r5 = FIELD(lbl_804A2330, s16 *, 2);
    var_r3_2 = FIELD(lbl_804A2330, u8 **, 0xC);
loop_15:
    if (var_r5 <= 0) {
        var_r3_2 = NULL;
    } else if (((u8) FIELD(var_r3_2, u8 *, 3) == 1) && (FIELD(var_r3_2, u8 **, 0x10) == var_r8)) {

    } else {
        var_r5 -= 1;
        var_r3_2 += 0x48;
        goto loop_15;
    }
    if (var_r3_2 != NULL) {
        FIELD(var_r3_2, s32 *, 0x10) = 0;
    }
    return var_r8;
}

void fn_800938A8(u8 *arg0) {
    if ((s16) FIELD(arg0, s16 *, 0x14) == 0) {
        FIELD(arg0, s16 *, 0x14) = 0x5DC;
    }
    if ((s16) FIELD(arg0, s16 *, 0x1C) == 0) {
        FIELD(arg0, s16 *, 0x1C) = 3;
    }
    if ((s16) FIELD(arg0, s16 *, 0x1E) == 0) {
        FIELD(arg0, s16 *, 0x1E) = 3;
    }
    if ((s16) FIELD(arg0, s16 *, 0x20) == 0) {
        FIELD(arg0, s16 *, 0x20) = 1;
    }
    if ((s16) FIELD(arg0, s16 *, 0x22) == 0) {
        FIELD(arg0, s16 *, 0x22) = 3;
    }
    if ((s16) FIELD(arg0, s16 *, 0x24) == 0) {
        FIELD(arg0, s16 *, 0x24) = 0x1900;
    }
    if ((s16) FIELD(arg0, s16 *, 0x26) == 0) {
        FIELD(arg0, s16 *, 0x26) = 0x1E;
    }
    if ((s16) FIELD(arg0, s16 *, 0x28) == 0) {
        FIELD(arg0, s16 *, 0x28) = 1;
    }
    if ((s16) FIELD(arg0, s16 *, 0x2A) == 0) {
        FIELD(arg0, s16 *, 0x2A) = (s16) (FIELD(arg0, s16 *, 0x28) + 1);
    }
    if ((s16) FIELD(arg0, s16 *, 0x2C) == 0) {
        FIELD(arg0, s16 *, 0x2C) = 6;
    }
}
