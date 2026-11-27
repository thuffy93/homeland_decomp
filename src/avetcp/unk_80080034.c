/* AVE-TCP: unk_80080034 (m2c draft; see docs/avetcp.md). Names are placeholders.
 * NONMATCHING: m2c draft. */
#include "avetcp/avetcp.h"

/* still largely m2c output: fields are reached by offset */
#define FIELD(expr, type_ptr, offset) (((type_ptr)(expr))[(offset) / sizeof(*(type_ptr)0)])
#define FIELD_B(expr, type_ptr, offset) (*(type_ptr)((s8*)(expr) + (offset)))

extern s16 lbl_804D8B50;
extern s16 lbl_804D8B52;
extern s16 lbl_804D8B60;
extern s32 (*lbl_804D8B64)(s32, s32); // a callback
extern s32 lbl_804D8B68;
extern s32 lbl_804D8BBC;
extern u16 lbl_804D8BC0;
extern u8 * lbl_804D8BB0;
extern u8 * lbl_804D8BB4;
extern u8 * lbl_804D8BB8;
extern u8 lbl_80175F90[];
extern u8 lbl_804A0820[];
extern u8 lbl_804A0AF8[];
extern u8 lbl_804A0C90[];
extern u8 lbl_804A1FE8[];
extern u8 lbl_804A1FF8[];
extern u8 lbl_804D8B6C[];
extern u8 lbl_804D8BA8;
extern u8 lbl_804D8BAC;

u16 fn_80072A80();
s32 fn_80072B1C();
s16 fn_80072BB4();
s32 fn_80073DF8();
s32 fn_80074188();
s32 fn_800741A8();
s32 fn_80074940();
s32 fn_80074A08();
s32 fn_80076D20();
s32 fn_80076EBC();
s32 fn_800783BC();
s32 fn_800784B8();
s32 fn_80078758();
s32 fn_8007922C();
s32 fn_80079AAC();
s32 fn_8007B0A8();
s32 fn_8007B498();
u8 ** fn_8007C640();
s16 fn_8007C680();
s32 fn_8007C760();
s32 fn_8007C794();
s32 fn_8007D590();
s32 fn_8007D5DC();
s32 fn_8007D780();
s32 fn_8007D908();
s16 fn_8007E890();
s16 fn_8007EA24();
s16 fn_8007F22C();
s32 fn_80084800();
s16 fn_800A54AC();

s32 fn_80080034(void);
void fn_800803A8(u8 **arg0);
s32 fn_800809EC(s32 arg0, s16 arg1, u16 arg2);
s32 fn_80080B30(void);
s32 fn_80080BD4(s16 arg0);
s32 fn_80080C5C(s32 arg0, s16 arg1);
s32 fn_80080F58(s32 arg2, s32 arg3);
s16 fn_8008100C(u8 *arg0);

s32 fn_80080034(void) {
    u16 sp8;
    u16 temp_r5_2;
    u8 *temp_r3;
    u8 *temp_r5;
    u8 temp_r4;
    u8 var_r29;
    u8 var_r7;

    if ((s16) lbl_804D8B60 == 0xA) {
        if (fn_800A54AC(0x7FFF) == 0) {
            lbl_804D8B60 = 1;
        }
        return 0;
    }
    if ((s16) lbl_804D8B50 != 0) {
loop_6:
        lbl_804D8BB0 = FIELD(lbl_804A0C90, u8 **, 0x18);
        FIELD(lbl_804D8BB0, u8 **, 0) = (u8 *) (FIELD(lbl_804A0C90, u8 **, 0x18) + ((FIELD(lbl_804A0C90, s32 *, 0) + 0x83) & 0xFFFFFFFC));
        FIELD(lbl_804D8BB0, u16 *, 4) = 0U;
        if ((fn_80072B1C(0x5D6, FIELD(lbl_804D8BB0, u8 **, 0), lbl_804D8BB0 + 4, FIELD(lbl_804A0C90, u8 **, 0x18)) == 0) && ((u16) FIELD(lbl_804D8BB0, u16 *, 4) >= 1U)) {
            fn_80073DF8(lbl_804D8B6C);
            temp_r5 = FIELD(lbl_804D8BB0, u8 **, 0);
            temp_r4 = FIELD(temp_r5, u8 *, 0);
            var_r29 = temp_r4;
            if (!(temp_r4 & 1)) {
                var_r29 = (FIELD(temp_r5, u8 *, 1) & ~0xFFFFFF00) | (temp_r4 << 8);
            }
            fn_800803A8(0 /* arity */);
            if (((u16) var_r29 == 0x21) || ((u16) var_r29 == 0x2D) || ((u16) var_r29 == 0x2F)) {
                goto loop_6;
            }
        }
        if (((s16) lbl_804D8B60 == 4) && (fn_80072A80() == 0)) {
            lbl_804D8B60 = 5;
        }
        return 0;
    }
    if ((u8 *) lbl_804D8BB4 == NULL) {
        lbl_804D8BB4 = lbl_804A1FF8;
        lbl_804D8BB0 = NULL;
        lbl_804D8BC0 = 0xFFFF;
        lbl_804D8BBC = 0;
        lbl_804D8BB8 = lbl_804A1FF8;
    }
loop_20:
    if ((u8 *) lbl_804D8BB4 == (u8 *) lbl_804D8BB8) {
        if ((fn_80072B1C(0x200, lbl_804A1FF8, &sp8) == 0) && (sp8 >= 1U)) {
            lbl_804D8BB4 = lbl_804A1FF8;
            lbl_804D8BB8 = &(lbl_804A1FF8)[sp8];
            goto block_24;
        }
        if (((u16) (lbl_804D8B60 - 3) <= 1U) && (fn_80072A80() == 0)) {
            if ((lbl_804D8B64 != NULL) && ((s16) lbl_804D8B60 == 4)) {
                fn_80074188(lbl_804A1FE8);
                lbl_804D8B64(-1, 0);
                fn_800741A8(lbl_804A1FE8);
            }
            lbl_804D8B60 = 5;
        }
        return 0;
    }
block_24:
    temp_r3 = lbl_804D8BB4;
    lbl_804D8BB4 = temp_r3 + 1;
    var_r7 = *temp_r3;
    if (var_r7 == 0x7E) {
        if (((void *) lbl_804D8BB0 != NULL) && ((u16) FIELD(lbl_804D8BB0, u16 *, 4) < 0x800U) && ((u16) lbl_804D8BC0 == -0xF48U)) {
            fn_8007C760(&lbl_804D8BB0, fn_8007C794() - 2);
            fn_80073DF8(lbl_804D8B6C);
            fn_800803A8((u8 **)(lbl_804D8BB0));
            lbl_804D8BB0 = NULL;
            return 1;
        }
        lbl_804D8BB0 = NULL;
        goto loop_20;
    }
    if (var_r7 == 0x7D) {
        lbl_804D8BBC |= 1;
    } else {
        if ((void *) lbl_804D8BB0 == NULL) {
            lbl_804D8BB0 = FIELD(lbl_804A0C90, u8 **, 0x18);
            FIELD(lbl_804D8BB0, u8 **, 0) = (u8 *) (FIELD(lbl_804A0C90, u8 **, 0x18) + ((FIELD(lbl_804A0C90, s32 *, 0) + 0x83) & 0xFFFFFFFC));
            FIELD(lbl_804D8BB0, u16 *, 4) = 0U;
            lbl_804D8BBC = 0;
            lbl_804D8BC0 = 0xFFFF;
        }
        if (lbl_804D8BBC & 1) {
            lbl_804D8BBC &= 0xFFFFFFFE;
            var_r7 ^= 0x20;
        }
        temp_r5_2 = FIELD(lbl_804D8BB0, u16 *, 4);
        if (temp_r5_2 < 0x800U) {
            FIELD(lbl_804D8BB0, u16 *, 4) = (u16) (temp_r5_2 + 1);
            FIELD(lbl_804D8BB0, u8 **, 0)[temp_r5_2] = var_r7;
            lbl_804D8BC0 = ((s32) lbl_804D8BC0 >> 8) ^ *(lbl_80175F90 + (((lbl_804D8BC0 ^ var_r7) * 2) & 0x1FE));
        }
    }
    goto loop_20;
}

void fn_800803A8(u8 **arg0) {
    u8 **sp30;
    u8 **sp8;
    s32 var_r3;
    s32 var_r3_2;
    s32 var_r4;
    s32 var_r4_2;
    u16 var_r30;
    u8 **temp_r3_4;
    u8 **temp_r3_6;
    u8 *temp_r3;
    u8 *temp_r3_2;
    u8 *temp_r3_3;
    u8 *temp_r3_5;
    u8 *temp_r3_7;
    u8 var_r0;
    u8 var_r3_3;

    sp8 = arg0;
    if (sp8 != NULL) {
        if ((s16) lbl_804D8B50 == 0) {
            temp_r3 = FIELD(sp8, u8 **, 0);
            if (((u8) FIELD(temp_r3, u8 *, 0) == 0xFF) && ((u8) FIELD(temp_r3, u8 *, 1) == 3) && (fn_8007C680(&sp8, &lbl_804D8BA8, 2) == 2)) {
                fn_8007D590(&lbl_804D8BA8);
            }
        }
        var_r4 = 0;
        var_r3 = 0;
        if ((&sp8 != NULL) && (sp8 != NULL)) {
            var_r3 = 1;
        }
        if ((var_r3 != 0) && ((u16) FIELD(sp8, u16 *, 4) > 1U)) {
            var_r4 = 1;
        }
        if (var_r4 != 0) {
            FIELD(sp8, u16 *, 4) = (u16) (FIELD(sp8, u16 *, 4) - 1);
            temp_r3_2 = FIELD(sp8, u8 **, 0);
            FIELD(sp8, u8 **, 0) = temp_r3_2 + 1;
            var_r0 = *temp_r3_2;
        } else if (fn_8007C680(&sp8, &lbl_804D8BAC, 1) != 1) {
            var_r0 = -1U;
        } else {
            var_r0 = (u8) (s16) lbl_804D8BAC;
        }
        var_r30 = (u16) var_r0;
        if (!(var_r0 & 1)) {
            var_r4_2 = 0;
            var_r3_2 = 0;
            if ((&sp8 != NULL) && (sp8 != NULL)) {
                var_r3_2 = 1;
            }
            if ((var_r3_2 != 0) && ((u16) FIELD(sp8, u16 *, 4) > 1U)) {
                var_r4_2 = 1;
            }
            if (var_r4_2 != 0) {
                FIELD(sp8, u16 *, 4) = (u16) (FIELD(sp8, u16 *, 4) - 1);
                temp_r3_3 = FIELD(sp8, u8 **, 0);
                FIELD(sp8, u8 **, 0) = temp_r3_3 + 1;
                var_r3_3 = *temp_r3_3;
            } else if (fn_8007C680(&sp8, &lbl_804D8BAC, 1) != 1) {
                var_r3_3 = -1U;
            } else {
                var_r3_3 = (u8) (s16) lbl_804D8BAC;
            }
            var_r30 = (var_r30 << 8) | var_r3_3;
        }
        switch ((s32) var_r30) {                    /* irregular */
        case 0x21:
            if ((u8) FIELD(lbl_804A0820, u8 *, 0x6C) != 5) {
                FIELD(lbl_804A0820, s16 *, 0x140) = (s16) (FIELD(lbl_804A0820, s16 *, 0x140) + 1);
                return;
            }
            fn_800809EC((s32)(FIELD(sp8, u8 **, 0)), (s16)(FIELD(sp8, u16 *, 4)), (u16)(0x800));
            return;
        case 0x57:
            if ((u8) FIELD(lbl_804A0820, u8 *, 0xD4) != 5) {
                FIELD(lbl_804A0820, s16 *, 0x140) = (s16) (FIELD(lbl_804A0820, s16 *, 0x140) + 1);
                return;
            }
            fn_800809EC((s32)(FIELD(sp8, u8 **, 0)), (s16)(FIELD(sp8, u16 *, 4)), (u16)(-0x7923));
            return;
        case 0x2D:
            if ((u8) FIELD(lbl_804A0820, u8 *, 0x6C) != 5) {
                FIELD(lbl_804A0820, s16 *, 0x140) = (s16) (FIELD(lbl_804A0820, s16 *, 0x140) + 1);
                return;
            }
            if (!(FIELD(FIELD(lbl_804A0820, u8 **, 0x9C), s16 *, 0x28) & 4)) {
                FIELD(lbl_804A0820, s16 *, 0x140) = (s16) (FIELD(lbl_804A0820, s16 *, 0x140) + 1);
                return;
            }
            if (fn_8007EA24(FIELD(FIELD(lbl_804A0820, u8 **, 0x9C), s32 *, 0x98), &sp8) <= 0) {
                FIELD(lbl_804A0820, s16 *, 0x140) = (s16) (FIELD(lbl_804A0820, s16 *, 0x140) + 1);
                return;
            }
            fn_800809EC((s32)(FIELD(sp8, u8 **, 0)), (s16)(FIELD(sp8, u16 *, 4)), (u16)(0x800));
            return;
        case 0x2F:
            if ((u8) FIELD(lbl_804A0820, u8 *, 0x6C) != 5) {
                FIELD(lbl_804A0820, s16 *, 0x140) = (s16) (FIELD(lbl_804A0820, s16 *, 0x140) + 1);
                return;
            }
            if (!(FIELD(FIELD(lbl_804A0820, u8 **, 0x9C), s16 *, 0x28) & 4)) {
                FIELD(lbl_804A0820, s16 *, 0x140) = (s16) (FIELD(lbl_804A0820, s16 *, 0x140) + 1);
                return;
            }
            if (fn_8007E890(FIELD(FIELD(lbl_804A0820, u8 **, 0x9C), s32 *, 0x98), &sp8) <= 0) {
                FIELD(lbl_804A0820, s16 *, 0x140) = (s16) (FIELD(lbl_804A0820, s16 *, 0x140) + 1);
                return;
            }
            fn_800809EC((s32)(FIELD(sp8, u8 **, 0)), (s16)(FIELD(sp8, u16 *, 4)), (u16)(0x800));
            return;
        case 0xC021:
            FIELD(lbl_804A0820, s16 *, 0x130) = (s16) (FIELD(lbl_804A0820, s16 *, 0x130) + 1);
            fn_80078758(lbl_804A0820 + 4, sp8);
            return;
        case 0xC023:
            if (((u8) FIELD(lbl_804A0820, u8 *, 0) != 2) && ((u8) FIELD(lbl_804A0820, u8 *, 0) != 3)) {
                FIELD(lbl_804A0820, s16 *, 0x140) = (s16) (FIELD(lbl_804A0820, s16 *, 0x140) + 1);
                if ((u8) FIELD(lbl_804A0820, u8 *, 0) == 0) {
                    fn_8007B498(lbl_804A0820 + 4);
                    return;
                }
            } else {
                FIELD(lbl_804A0820, s16 *, 0x132) = (s16) (FIELD(lbl_804A0820, s16 *, 0x132) + 1);
                fn_8007D908(lbl_804A0820 + 0x38, sp8);
                return;
            }
            break;
        case 0xC223:
            if (((u8) FIELD(lbl_804A0820, u8 *, 0) != 2) && ((u8) FIELD(lbl_804A0820, u8 *, 0) != 3)) {
                FIELD(lbl_804A0820, s16 *, 0x140) = (s16) (FIELD(lbl_804A0820, s16 *, 0x140) + 1);
                if ((u8) FIELD(lbl_804A0820, u8 *, 0) == 0) {
                    fn_8007B498(lbl_804A0820 + 4);
                    return;
                }
            } else {
                FIELD(lbl_804A0820, s16 *, 0x136) = (s16) (FIELD(lbl_804A0820, s16 *, 0x136) + 1);
                fn_80076EBC(lbl_804A0820 + 0xA0, sp8);
                return;
            }
            break;
        case 0x8021:
            if ((u8) FIELD(lbl_804A0820, u8 *, 0) != 3) {
                FIELD(lbl_804A0820, s16 *, 0x140) = (s16) (FIELD(lbl_804A0820, s16 *, 0x140) + 1);
                return;
            }
            FIELD(lbl_804A0820, s16 *, 0x134) = (s16) (FIELD(lbl_804A0820, s16 *, 0x134) + 1);
            fn_80078758(lbl_804A0820 + 0x6C, sp8);
            return;
        case 0x8057:
            if ((u8) FIELD(lbl_804A0820, u8 *, 0) != 3) {
                FIELD(lbl_804A0820, s16 *, 0x140) = (s16) (FIELD(lbl_804A0820, s16 *, 0x140) + 1);
                return;
            }
            if (((s16) lbl_804D8B52 != 6) && ((s16) lbl_804D8B52 != 0)) {
                FIELD(lbl_804A0820, s16 *, 0x13A) = (s16) (FIELD(lbl_804A0820, s16 *, 0x13A) + 1);
                temp_r3_4 = fn_8007C640(sp8, 4);
                temp_r3_5 = *temp_r3_4;
                FIELD(temp_r3_5, u8 *, 0) = 0xFF;
                FIELD(temp_r3_5, s8 *, 1) = 3;
                fn_8007D5DC(temp_r3_5 + 2, var_r30);
                sp30 = temp_r3_4;
                if (temp_r3_4 == NULL) {
                    FIELD(lbl_804A0820, s16 *, 0x142) = (s16) (FIELD(lbl_804A0820, s16 *, 0x142) + 1);
                    return;
                }
                if (fn_8007C680(&sp30, &lbl_804D8BA8, 2) == 2) {
                    fn_8007D590(&lbl_804D8BA8);
                }
                fn_8007922C(lbl_804A0820 + 4, 8, 0, sp30);
                return;
            }
            FIELD(lbl_804A0820, s16 *, 0x138) = (s16) (FIELD(lbl_804A0820, s16 *, 0x138) + 1);
            fn_80078758(lbl_804A0820 + 0xD4, sp8);
            return;
        default:
            FIELD(lbl_804A0820, s16 *, 0x13A) = (s16) (FIELD(lbl_804A0820, s16 *, 0x13A) + 1);
            temp_r3_6 = fn_8007C640(sp8, 4);
            temp_r3_7 = *temp_r3_6;
            FIELD(temp_r3_7, u8 *, 0) = 0xFF;
            FIELD(temp_r3_7, s8 *, 1) = 3;
            fn_8007D5DC(temp_r3_7 + 2, var_r30);
            sp30 = temp_r3_6;
            if (temp_r3_6 == NULL) {
                FIELD(lbl_804A0820, s16 *, 0x142) = (s16) (FIELD(lbl_804A0820, s16 *, 0x142) + 1);
                return;
            }
            if (fn_8007C680(&sp30, &lbl_804D8BA8, 2) == 2) {
                fn_8007D590(&lbl_804D8BA8);
            }
            fn_8007922C(lbl_804A0820 + 4, 8, 0, sp30);
            break;
        }
    }
}

s32 fn_800809EC(s32 arg0, s16 arg1, u16 arg2) {
    u8 * var_r6;
    s16 *var_r8;
    s16 var_r0;
    s16 var_r31;
    s16 var_r5;
    s16 var_r7;
    s32 var_r30;

    var_r31 = 0 /* saved_reg_r31 */;
    var_r6 = lbl_804A0AF8;
    var_r5 = 0;
loop_5:
    if (var_r5 < 2) {
        if (((s16) FIELD_B(var_r6, s16 *, 2) != 0) && ((u16) FIELD_B(var_r6, u16 *, 4) == arg2)) {
            var_r31 = var_r5;
        } else {
            var_r6 += 4;
            var_r5 += 1;
            goto loop_5;
        }
    }
    if (var_r5 >= 2) {
        return 0;
    }
    var_r8 = FIELD_B(lbl_804A0AF8, s16 **, 0xC);
    var_r30 = FIELD_B(lbl_804A0AF8, s32 *, 0x10);
    var_r7 = 0;
loop_15:
    if (var_r7 >= (s16) FIELD_B(lbl_804A0AF8, s16 *, 0x16)) {
        return 0;
    }
    if ((s16) *var_r8 == 0) {
        *var_r8 = 1;
        var_r0 = arg1;
        if (var_r0 < (s16) FIELD_B(lbl_804A0AF8, s16 *, 0x14)) {

        } else {
            var_r0 = FIELD_B(lbl_804A0AF8, s16 *, 0x14);
        }
        fn_80074960((void*)(var_r30), (const void*)(arg0), (u32)(var_r0));
        fn_80084800(var_r30, var_r0, FIELD_B(lbl_804A0AF8, s16 *, 0), var_r31, FIELD_B((lbl_804A0AF8 + (var_r31 * 4)), u16 *, 4));
        return 0;
    }
    var_r30 += FIELD_B(lbl_804A0AF8, s16 *, 0x14);
    var_r7 += 1;
    var_r8 += 2;
    goto loop_15;
}

s32 fn_80080B30(void) {
    lbl_804D8BB4 = 0;
    fn_80074940(lbl_804A0820, 0, 0x144);
    FIELD(lbl_804A0820, u8 *, 0) = 0;
    fn_8007B0A8(lbl_804A0820);
    fn_8007D780(lbl_804A0820);
    fn_80076D20(lbl_804A0820);
    fn_80079AAC(lbl_804A0820);
    fn_80074A08(lbl_804A0820);
    if ((u8) lbl_804A0820 == 0) {
        FIELD(lbl_804A0820, u8 *, 0) = 1;
    }
    fn_800784B8(lbl_804A0820 + 4);
    return 0;
}

s32 fn_80080BD4(s16 arg0) {
    switch (arg0) {                                 /* irregular */
    case 0x82:
        if ((u8) lbl_804A0820 == 0) {
            FIELD(lbl_804A0820, u8 *, 0) = 1;
        }
        fn_800784B8(lbl_804A0820 + 4);
        return 0;
    case 0x81:
        fn_800783BC(lbl_804A0820 + 4);
        FIELD(lbl_804A0820, u8 *, 0) = 0;
        return 0;
    default:
        return -1;
    }
}

s32 fn_80080C5C(s32 arg0, s16 arg1) {
    s32 sp40;
    s32 var_r6;
    s16 temp_r3_6;
    s16 temp_r3_7;
    u8 **temp_r3;
    u8 **temp_r3_2;
    u8 **temp_r3_3;
    u8 *temp_r3_4;
    u8 *temp_r3_5;
    u8 *temp_r3_8;

    var_r6 = 0x21;
    sp40 = arg0;
    if (arg1 == -0x7923) {
        if ((u8) FIELD(lbl_804A0820, u8 *, 0xD4) != 5) {
            FIELD(lbl_804A0820, s16 *, 0x122) = (s16) (FIELD(lbl_804A0820, s16 *, 0x122) + 1);
            return -1;
        }
        if ((u8) FIELD(lbl_804A0820, u8 *, 0) == 0) {
            FIELD(lbl_804A0820, s16 *, 0x122) = (s16) (FIELD(lbl_804A0820, s16 *, 0x122) + 1);
            return -1;
        }
        temp_r3_3 = fn_8007C640(4);
        temp_r3_4 = *temp_r3_3;
        FIELD(temp_r3_4, s8 *, 0) = 0xFF;
        FIELD(temp_r3_4, s8 *, 1) = 3;
        fn_8007D5DC(temp_r3_4 + 2, 0x57);
        if (temp_r3_3 == NULL) {
            FIELD(lbl_804A0820, s16 *, 0x124) = (s16) (FIELD(lbl_804A0820, s16 *, 0x124) + 1);
            return -1;
        }
        return fn_8008100C((u8 *)(temp_r3_3));
    }
    if ((u8) FIELD(lbl_804A0820, u8 *, 0x6C) != 5) {
        FIELD(lbl_804A0820, s16 *, 0x122) = (s16) (FIELD(lbl_804A0820, s16 *, 0x122) + 1);
        return -1;
    }
    if ((u32) arg1 == -0x7923U) {
        if ((u8) FIELD(lbl_804A0820, u8 *, 0) == 0) {
            FIELD(lbl_804A0820, s16 *, 0x122) = (s16) (FIELD(lbl_804A0820, s16 *, 0x122) + 1);
            return -1;
        }
        temp_r3_2 = fn_8007C640(4);
        temp_r3_5 = *temp_r3_2;
        FIELD(temp_r3_5, s8 *, 0) = 0xFF;
        FIELD(temp_r3_5, s8 *, 1) = 3;
        fn_8007D5DC(temp_r3_5 + 2, 0x57);
        if (temp_r3_2 == NULL) {
            FIELD(lbl_804A0820, s16 *, 0x124) = (s16) (FIELD(lbl_804A0820, s16 *, 0x124) + 1);
            return -1;
        }
        return fn_8008100C((u8 *)(temp_r3_2));
    }
    if (lbl_804D8B68 & 2) {
        if (FIELD(FIELD(lbl_804A0820, u8 **, 0x9C), s16 *, 0x28) & 4) {
            temp_r3_6 = fn_8007F22C(FIELD(FIELD(lbl_804A0820, u8 **, 0x9C), s32 *, 0x98), &sp40, FIELD(FIELD(lbl_804A0820, u8 **, 0x9C), u8 *, 0x84));
            switch (temp_r3_6) {                    /* switch 1; irregular */
            case 0x40:                              /* switch 1 */
                var_r6 = 0x21;
                goto block_39;
            case 0x80:                              /* switch 1 */
                var_r6 = 0x2D;
                goto block_39;
            case 0x70:                              /* switch 1 */
                var_r6 = 0x2F;
                goto block_39;
            default:                                /* switch 1 */
                FIELD(lbl_804A0820, s16 *, 0x122) = (s16) (FIELD(lbl_804A0820, s16 *, 0x122) + 1);
                return -1;
            }
        } else {
            goto block_39;
        }
    } else if (FIELD(FIELD(lbl_804A0820, u8 **, 0x9C), s16 *, 0x74) & 4) {
        temp_r3_7 = fn_8007F22C(FIELD(FIELD(lbl_804A0820, u8 **, 0x9C), s32 *, 0x98), &sp40, FIELD(FIELD(lbl_804A0820, u8 **, 0x9C), u8 *, 0x84));
        switch (temp_r3_7) {                        /* switch 2; irregular */
        case 0x40:                                  /* switch 2 */
            var_r6 = 0x21;
            goto block_39;
        case 0x80:                                  /* switch 2 */
            var_r6 = 0x2D;
            goto block_39;
        case 0x70:                                  /* switch 2 */
            var_r6 = 0x2F;
            goto block_39;
        default:                                    /* switch 2 */
            FIELD(lbl_804A0820, s16 *, 0x122) = (s16) (FIELD(lbl_804A0820, s16 *, 0x122) + 1);
            return -1;
        }
    } else {
block_39:
        if ((u8) FIELD(lbl_804A0820, u8 *, 0) == 0) {
            FIELD(lbl_804A0820, s16 *, 0x122) = (s16) (FIELD(lbl_804A0820, s16 *, 0x122) + 1);
            return -1;
        }
        temp_r3 = fn_8007C640(sp40, 4);
        temp_r3_8 = *temp_r3;
        FIELD(temp_r3_8, s8 *, 0) = 0xFF;
        FIELD(temp_r3_8, s8 *, 1) = 3;
        fn_8007D5DC(temp_r3_8 + 2, var_r6);
        if (temp_r3 == NULL) {
            FIELD(lbl_804A0820, s16 *, 0x124) = (s16) (FIELD(lbl_804A0820, s16 *, 0x124) + 1);
            return -1;
        }
        return fn_8008100C((u8 *)(temp_r3));
    }
}

s32 fn_80080F58(s32 arg2, s32 arg3) {
    u8 **temp_r3;
    u8 *temp_r3_2;

    if ((u8) FIELD(lbl_804A0820, u8 *, 0) == 0) {
        FIELD(lbl_804A0820, s16 *, 0x122) = (s16) (FIELD(lbl_804A0820, s16 *, 0x122) + 1);
        return -1;
    }
    temp_r3 = fn_8007C640(arg3, 4);
    temp_r3_2 = *temp_r3;
    FIELD(temp_r3_2, s8 *, 0) = 0xFF;
    FIELD(temp_r3_2, s8 *, 1) = 3;
    fn_8007D5DC(temp_r3_2 + 2, arg2);
    if (temp_r3 == NULL) {
        FIELD(lbl_804A0820, s16 *, 0x124) = (s16) (FIELD(lbl_804A0820, s16 *, 0x124) + 1);
        return -1;
    }
    return fn_8008100C((u8 *)(temp_r3));
}

s16 fn_8008100C(u8 *arg0) {
    u8 *sp8;
    s32 temp_r3_3;
    s32 temp_r6;
    s32 temp_r6_2;
    s32 var_r0;
    s32 var_r25;
    s32 var_r26;
    s32 var_r3;
    s32 var_r4;
    s32 var_r4_2;
    s32 var_r4_4;
    s32 var_r5;
    s8 **temp_r29;
    s8 *temp_r28_2;
    u8 * var_r28_3;
    u16 temp_r27;
    u16 temp_r3;
    u16 var_r27;
    u8 *temp_r3_2;
    u8 *var_r4_3;
    u8 temp_r29_2;
    u8 temp_r31;
    u8 var_r4_5;
    u8 *temp_r28;
    u8 *temp_r4;
    u8 *var_r28;
    u8 *var_r28_2;

    var_r27 = 0xFFFF;
    var_r26 = -1;
    var_r25 = 4;
    sp8 = arg0;
    temp_r28 = FIELD(lbl_804A0820, u8 **, 0x34);
    FIELD(lbl_804A0820, s32 *, 0x110) = (s32) (fn_8007C794(arg0) + FIELD(lbl_804A0820, s32 *, 0x110) + 2);
    if ((arg0 == NULL) || ((u16) FIELD(arg0, u16 *, 4) < 4U)) {
        FIELD(lbl_804A0820, s16 *, 0x122) = (s16) (FIELD(lbl_804A0820, s16 *, 0x122) + 1);
        return -1;
    }
    temp_r4 = FIELD(arg0, u8 **, 0);
    temp_r31 = FIELD(temp_r4, u8 *, 0);
    temp_r29_2 = FIELD(temp_r4, u8 *, 1);
    temp_r3 = fn_8007D590(temp_r4 + 2, temp_r4);
    temp_r6 = temp_r3 == 0xC021;
    if ((temp_r3 != -0x3FDFU) && (FIELD(temp_r28, s16 *, 0x50) & 4)) {
        var_r26 = FIELD(temp_r28, s32 *, 0x54);
    }
    var_r5 = 1;
    var_r4 = 1;
    if ((temp_r6 == 0) && (FIELD(temp_r28, s16 *, 0x50) & 0x80)) {
        var_r4 = 0;
    }
    if ((var_r4 == 0) && (temp_r3 < 0xFFU)) {
        var_r5 = 0;
    }
    if (var_r5 == 0) {
        var_r25 = 3;
    }
    if ((s16) lbl_804D8B50 != 0) {
        var_r0 = 0;
    } else {
        var_r4_2 = 1;
        if ((temp_r6 == 0) && (FIELD(temp_r28, s16 *, 0x50) & 0x100)) {
            var_r4_2 = 0;
        }
        var_r0 = var_r4_2;
    }
    if (var_r0 == 0) {
        var_r25 -= 2;
    }
    temp_r6_2 = 4 - var_r25;
    FIELD(sp8, u16 *, 4) = (u16) (FIELD(sp8, u16 *, 4) - temp_r6_2);
    FIELD(sp8, u8 **, 0) = (u8 *) (FIELD(sp8, u8 **, 0) + temp_r6_2);
    var_r4_3 = FIELD(sp8, u8 **, 0);
    if (var_r0 != 0) {
        FIELD(var_r4_3, u8 *, 0) = temp_r31;
        FIELD(var_r4_3, u8 *, 1) = temp_r29_2;
        var_r4_3 += 2;
    }
    if (var_r5 != 0) {
        *var_r4_3 = (u8) (temp_r3 >> 8U);
        var_r4_3 += 1;
    }
    *var_r4_3 = (u8) temp_r3;
    temp_r29 = FIELD(lbl_804A0C90, s8 ***, 0x10);
    FIELD(temp_r29, s8 **, 0) = (s8 *) ((u8 *) temp_r29 + ((FIELD(lbl_804A0C90, s32 *, 0) + 3) & 0xFFFFFFFC));
    temp_r28_2 = FIELD(temp_r29, s8 **, 0);
    if ((s16) lbl_804D8B50 != 0) {
        fn_80074960(temp_r28_2 + 0x14, FIELD(sp8, u8 **, 0), FIELD(sp8, u16 *, 4));
        FIELD(temp_r29, u16 *, 4) = (u16) FIELD(sp8, u16 *, 4);
    } else {
        *temp_r28_2 = 0x7E;
        var_r28 = (u8 *) temp_r28_2 + 1;
        FIELD(lbl_804A0820, s32 *, 0x114) = (s32) (FIELD(lbl_804A0820, s32 *, 0x114) + 1);
loop_34:
        var_r4_4 = 0;
        var_r3 = 0;
        if ((&sp8 != NULL) && (sp8 != NULL)) {
            var_r3 = 1;
        }
        if ((var_r3 != 0) && ((u16) FIELD(sp8, u16 *, 4) > 1U)) {
            var_r4_4 = 1;
        }
        if (var_r4_4 != 0) {
            FIELD(sp8, u16 *, 4) = (u16) (FIELD(sp8, u16 *, 4) - 1);
            temp_r3_2 = FIELD(sp8, u8 **, 0);
            FIELD(sp8, u8 **, 0) = (u8 *) (temp_r3_2 + 1);
            var_r4_5 = *temp_r3_2;
        } else if (fn_8007C680(&sp8, &lbl_804D8BAC, 1) != 1) {
            var_r4_5 = -1U;
        } else {
            var_r4_5 = (u8) (s16) lbl_804D8BAC;
        }
        if ((s32) var_r4_5 != -1) {
            var_r27 = (u8) (var_r27 >> 8U) ^ *(lbl_80175F90 + (((var_r27 ^ var_r4_5) * 2) & 0x1FE));
            if ((((s32) var_r4_5 < 0x20) && (var_r26 & (1 << var_r4_5))) || ((u32) (var_r4_5 - 0x7D) <= 1U)) {
                FIELD(var_r28, u8 *, 0) = 0x7DU;
                FIELD(var_r28, s8 *, 1) = (s8) (var_r4_5 ^ 0x20);
                var_r28 += 2;
            } else {
                FIELD(var_r28, u8 *, 0) = var_r4_5;
                var_r28 += 1;
            }
            goto loop_34;
        }
        temp_r27 = var_r27 ^ 0xFFFF;
        if ((((s32) (u8) temp_r27 < 0x20) && (var_r26 & (1 << (u8) temp_r27))) || ((u32) ((u8) temp_r27 - 0x7D) <= 1U)) {
            FIELD(var_r28, u8 *, 0) = 0x7DU;
            FIELD(var_r28, s8 *, 1) = (s8) ((u8) temp_r27 ^ 0x20);
            var_r28_2 = var_r28 + 2;
        } else {
            FIELD(var_r28, u8 *, 0) = (u8) temp_r27;
            var_r28_2 = var_r28 + 1;
        }
        temp_r3_3 = (s32) temp_r27 >> 8;
        if (((temp_r3_3 < 0x20) && (var_r26 & (1 << temp_r3_3))) || ((u32) (temp_r3_3 - 0x7D) <= 1U)) {
            FIELD(var_r28_2, s8 *, 0) = 0x7D;
            FIELD(var_r28_2, s8 *, 1) = (s8) (temp_r3_3 ^ 0x20);
            var_r28_3 = var_r28_2 + 2;
        } else {
            FIELD(var_r28_2, s8 *, 0) = (s8) temp_r3_3;
            var_r28_3 = var_r28_2 + 1;
        }
        *var_r28_3 = 0x7E;
        FIELD(temp_r29, u16 *, 4) = (u16) (((u8 *) var_r28_3 + 1) - (u8 *) FIELD(temp_r29, s8 **, 0));
    }
    if (((s16) lbl_804D8B60 == 7) || ((s16) lbl_804D8B60 == 0)) {
        return 0;
    }
    fn_80073DF8(lbl_804D8B6C);
    return fn_80072BB4(FIELD(temp_r29, u16 *, 4), FIELD(temp_r29, s8 **, 0));
}
