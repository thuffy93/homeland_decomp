/* AVE-TCP: unk_8007D614 (m2c draft; see docs/avetcp.md). Names are placeholders.
 * NONMATCHING: m2c draft. */
#include "avetcp/avetcp.h"

/* still largely m2c output: fields are reached by offset */
#define FIELD(expr, type_ptr, offset) (((type_ptr)(expr))[(offset) / sizeof(*(type_ptr)0)])
#define FIELD_B(expr, type_ptr, offset) (*(type_ptr)((s8*)(expr) + (offset)))

extern s16 lbl_804D8B52;
extern s16 lbl_804D8B54;
extern s16 lbl_804D8B56;
extern s16 lbl_804D8B58;
extern s16 lbl_804D8B60;
extern s32 lbl_804D8B68;
extern u8 fn_800793A4[];
extern u8 fn_800793AC[];
extern u8 lbl_800F54B8[];
extern u8 lbl_800F54C8[];
extern u8 lbl_800F54E0[];
extern u8 lbl_800F54EC[];
extern u8 lbl_804A0820[];
extern u8 lbl_804A0CC0[];
extern u8 lbl_804A0E08[];
extern u8 lbl_804A1FE8[];
extern u8 lbl_804D8B90;
extern u8 lbl_804D9F38[];

s32 fn_80071F2C();
s32 fn_80072040();
s32 fn_80072044();
s32 fn_80072090();
s32 fn_80072A7C();
s32 fn_80072B0C();
s32 fn_80072B1C();
s32 fn_80072BB4();
s32 fn_80072D04();
s32 fn_80074188();
s32 fn_800741A8();
s32 fn_800743CC();
s32 fn_800748A0();
u32 fn_800748E0();
s16 fn_80074BAC();
s16 fn_80074BD8();
s32 fn_8007614C();
s16 fn_80076BEC();
s32 fn_800770E4();
s32 fn_80077B3C();
s32 fn_800782AC();
s32 fn_800783BC();
s32 fn_800791B8();
s32 fn_8007922C();
s16 fn_8007941C();
s32 fn_800795E8();
s32 fn_8007975C();
s16 fn_800798D8();
s16 fn_80079C98();
s16 fn_80079D14();
s16 fn_80079D4C();
s16 fn_80079D84();
s16 fn_80079DBC();
s16 fn_80079DF4();
s16 fn_80079E2C();
s16 fn_80079E64();
s16 fn_8007AFE8();
s16 fn_8007B250();
s32 fn_8007B5D8();
s16 fn_8007C570();
s8 ** fn_8007C5D4();
s16 fn_8007C680();
s32 fn_8007C760();
s16 fn_8007C794();
void * fn_8007C79C();
s16 fn_8007FA74();
s32 fn_8007FB00();
s32 fn_8007FBCC();
s32 fn_8007FC38();
s32 fn_8007FCEC();
s32 fn_8007FE90();
s32 fn_80080B30();
s32 fn_80080BD4();

void fn_8007D614(void);
s32 fn_8007D63C(void);
s32 fn_8007D668(u8 *arg0);
void fn_8007D780(u8 *arg0);
s32 fn_8007D8B4(u8 *arg0);
void fn_8007D8DC(u8 *arg0);
void fn_8007D908(u8 *arg0, s32 arg1);
s32 fn_8007DA88(u8 *arg0, u8 *arg1, u8 *arg2);
void fn_8007DB38(u8 *arg0);
void fn_8007DBB8(u8 *arg0);
s16 fn_8007DC28(u8 *arg0, u8 *arg1, u8 *arg2);
s16 fn_8007DF54(u8 *arg0, u8 *arg1, s32 arg2);
u8 *fn_8007E058(u8 *arg0);
s32 fn_8007E120(void);
s32 fn_8007E154(u8 *arg0, u16 arg1);
s32 fn_8007E1D4(s32 arg0, s32 arg1);
s32 fn_8007E214(void);
s32 fn_8007E288(void);
s32 fn_8007E318(s32 arg0, s32 arg1, s32 arg2);
s32 fn_8007E3EC(s32 arg0, s32 arg1, s32 arg2, s32 arg3, s32 arg4, s32 arg5, s32 arg6);
s16 fn_8007E528(void);
s16 fn_8007E5A4(void);
s32 fn_8007E634(u8 *arg0);
s32 fn_8007E6FC(s16 arg1, u8 *arg2);
s32 fn_8007E890(u8 *arg0, u8 *arg1);

void fn_8007D614(void) {
    fn_80072040(lbl_804A0E08);
}

s32 fn_8007D63C(void) {
    fn_80072044(lbl_804A0E08);
    return 0;
}

s32 fn_8007D668(u8 *arg0) {
    u8 *temp_r28;

    temp_r28 = FIELD_B(arg0, u8 **, 0xC);
    FIELD_B(arg0, s16 *, 8) = 0;
loop_11:
    if ((u8) FIELD_B(arg0, u8 *, 0) == 5) {
        FIELD_B(arg0, s16 *, 8) = 0;
        return 0;
    }
    if ((fn_8007614C() != 0) || ((s16) FIELD_B(arg0, s16 *, 8) != 0) || ((u8) *temp_r28 == 4)) {
        fn_800782AC(arg0);
        fn_800782AC(FIELD_B(arg0, u8 **, 0xC) + 4);
        FIELD_B(arg0, s16 *, 8) = 0;
        if ((s16) lbl_804D8B56 != 0) {
            lbl_804D8B58 = 6;
        } else {
            lbl_804D8B58 = 5;
        }
        lbl_804D8B60 = 8;
        return -0x11;
    }
    if ((u8) FIELD_B(lbl_804A0820, u8 *, 4) != 5) {
        return -0x12;
    }
    fn_80074188(lbl_804A1FE8);
    fn_800743CC(0x64);
    fn_8007FB00();
    fn_800741A8(lbl_804A1FE8);
    goto loop_11;
}

void fn_8007D780(u8 *arg0) {
    u8 temp_r5;
    u8 *temp_r4;
    u8 *temp_r6;

    temp_r4 = arg0 + 0x38;
    if ((u32) FIELD(arg0, u32 *, 0x68) == 0U) {
        FIELD(lbl_804A0CC0, void **, 0) = (void *)lbl_804D9F38;
        FIELD(lbl_804A0CC0, s16 *, 4) = 0xC023;
        FIELD(lbl_804A0CC0, s16 *, 6) = 0xE;
        FIELD(lbl_804A0CC0, s8 *, 8) = 1;
        FIELD(lbl_804A0CC0, s8 *, 0xB) = 0;
        FIELD(lbl_804A0CC0, u8 *, 9) = (u8) FIELD(lbl_804A0CC0, u8 *, 0x15A);
        temp_r6 = lbl_804A0CC0 + 0x3C;
        FIELD(lbl_804A0CC0, u8 *, 0xA) = (u8) FIELD(lbl_804A0CC0, u8 *, 0x15B);
        FIELD(lbl_804A0CC0, s32 *, 0xC) = (s32) (FIELD(lbl_804A0CC0, u16 *, 0x15C) * 0x3E8);
        FIELD(lbl_804A0CC0, void **, 0x10) = (void *)fn_800793AC;
        FIELD(lbl_804A0CC0, void **, 0x14) = (void *)fn_800793AC;
        FIELD(lbl_804A0CC0, void **, 0x18) = (void *)fn_800793AC;
        FIELD(lbl_804A0CC0, void **, 0x1C) = (void *)fn_800793AC;
        FIELD(lbl_804A0CC0, void **, 0x20) = (void *)fn_800793AC;
        FIELD(lbl_804A0CC0, void **, 0x24) = (void *)fn_800793AC;
        FIELD(lbl_804A0CC0, void **, 0x28) = (void *)fn_8007E058;
        FIELD(lbl_804A0CC0, void **, 0x2C) = (void *)fn_800793A4;
        FIELD(lbl_804A0CC0, void **, 0x30) = (void *)fn_800793A4;
        FIELD(lbl_804A0CC0, void **, 0x34) = (void *)fn_800793A4;
        FIELD(lbl_804A0CC0, void **, 0x38) = (void *)fn_800793A4;
        FIELD(temp_r4, u8 **, 0xC) = arg0;
        FIELD(temp_r4, void **, 0x2C) = (void *)lbl_804A0CC0;
        FIELD(temp_r4, u8 **, 0x30) = temp_r6;
        FIELD(temp_r4, u8 *, 4) = (u8) FIELD(FIELD(temp_r4, s32 **, 0x2C), u8 *, 9);
        FIELD(temp_r4, u8 *, 7) = (u8) FIELD(FIELD(temp_r4, s32 **, 0x2C), u8 *, 0xA);
        FIELD(temp_r4, u8 *, 5) = (u8) FIELD(FIELD(temp_r4, s32 **, 0x2C), u8 *, 0xB);
        FIELD(arg0, s8 *, 0x38) = 0;
        FIELD(temp_r4, u8 *, 3) = (u8) FIELD(temp_r4, u8 *, 4);
        temp_r5 = FIELD(temp_r4, u8 *, 7);
        FIELD(temp_r4, u8 *, 6) = temp_r5;
        FIELD(temp_r4, void **, 0x20) = (void *)fn_8007DBB8;
        FIELD(temp_r4, u8 **, 0x24) = temp_r4;
        fn_8007FBCC(temp_r4 + 0x10, FIELD(FIELD(temp_r4, s32 **, 0x2C), s32 *, 0xC), temp_r5, temp_r6, fn_800793A4, fn_8007E058, fn_800793AC, FIELD(lbl_804A0CC0, u8 *, 0x15B));
    }
}

s32 fn_8007D8B4(u8 *arg0) {
    FIELD(arg0, s8 *, 0x38) = 2;
    FIELD(arg0, u8 *, 0x3A) = (u8) (FIELD(arg0, u8 *, 0x3A) | 0x20);
    FIELD(arg0, u8 *, 2) = (u8) (FIELD(arg0, u8 *, 2) | 0x20);
    return 0;
}

void fn_8007D8DC(u8 *arg0) {
    FIELD(arg0, s8 *, 0x38) = 1;
    FIELD(arg0, u8 *, 0x3A) = (u8) (FIELD(arg0, u8 *, 0x3A) | 0x10);
    FIELD(arg0, u8 *, 2) = (u8) (FIELD(arg0, u8 *, 2) | 0x10);
    FIELD(arg0, u8 *, 0x3B) = (u8) FIELD(arg0, u8 *, 0x3C);
}

void fn_8007D908(u8 *arg0, s32 arg1) {
    s16 sp12;
    u8 sp10;
    s32 spC;
    u8 *temp_r30;
    u8 *temp_r30_2;
    u8 *temp_r30_3;

    spC = arg1;
    temp_r30 = FIELD(arg0, u8 **, 0x30);
    if (fn_8007941C(&sp10, &spC) == 0) {
        sp12 -= 4;
        fn_8007C760(&spC, (u16) sp12);
        switch ((s32) sp10) {                       /* irregular */
        case 1:
            if (fn_8007DC28((u8 *)(arg0), (u8 *)((u8*)&sp10), (u8 *)(spC)) == 0) {
                temp_r30_2 = FIELD(arg0, u8 **, 0xC);
                FIELD(arg0, u8 *, 2) = (u8) (FIELD(arg0, u8 *, 2) & 0xFFFFFFEF);
                if (!(FIELD(arg0, u8 *, 2) & 0x30)) {
                    FIELD(arg0, s8 *, 0) = 5;
                }
                fn_8007FC38(arg0 + 0x10);
                FIELD(temp_r30_2, u8 *, 2) = (u8) (FIELD(temp_r30_2, u8 *, 2) & 0xFFFFFFEF);
                fn_8007B5D8(temp_r30_2);
                return;
            }
            break;
        case 2:
            if (fn_8007DF54(arg0, &sp10, spC) == 0) {
                temp_r30_3 = FIELD(arg0, u8 **, 0xC);
                FIELD(arg0, u8 *, 2) = (u8) (FIELD(arg0, u8 *, 2) & 0xFFFFFFDF);
                if (!(FIELD(arg0, u8 *, 2) & 0x30)) {
                    FIELD(arg0, s8 *, 0) = 5;
                }
                fn_8007FC38(arg0 + 0x10);
                FIELD(temp_r30_3, u8 *, 2) = (u8) (FIELD(temp_r30_3, u8 *, 2) & 0xFFFFFFDF);
                fn_8007B5D8(temp_r30_3);
                return;
            }
            break;
        case 3:
            if (fn_8007DF54(arg0, &sp10, spC) == 0) {
                fn_8007FC38(arg0 + 0x10);
                FIELD(temp_r30, s32 *, 0) = 0;
                FIELD(temp_r30, s32 *, 4) = 0;
                FIELD(arg0, s16 *, 8) = 1;
                FIELD(arg0, s8 *, 0) = 0;
                lbl_804D8B56 = 1;
            }
            break;
        }
    }
}

s32 fn_8007DA88(u8 *arg0, u8 *arg1, u8 *arg2) {
    u32 var_r29;
    u32 var_r29_2;
    u8 *temp_r30;

    temp_r30 = FIELD(arg2, u8 **, 0x30);
    var_r29 = fn_800748E0(lbl_804A0CC0);
    if (var_r29 >= 0x80U) {
        var_r29 = 0x7FU;
    }
    fn_80074960(lbl_804A0CC0 + 0x48, arg0, var_r29);
    FIELD((lbl_804A0CC0 + var_r29), s8 *, 0x48) = 0;
    var_r29_2 = fn_800748E0(arg1);
    if (var_r29_2 >= 0x80U) {
        var_r29_2 = 0x7FU;
    }
    fn_80074960(lbl_804A0CC0 + 0xC8, arg1, var_r29_2);
    FIELD((lbl_804A0CC0 + var_r29_2), s8 *, 0xC8) = 0;
    FIELD(temp_r30, u8 **, 0) = (void *) (lbl_804A0CC0 + 0x48);
    FIELD(temp_r30, u8 **, 4) = (void *) (lbl_804A0CC0 + 0xC8);
    return 0;
}

void fn_8007DB38(u8 *arg0) {
    u8 temp_r0;

    if ((u32) FIELD(arg0, u32 *, 0x30) != 0U) {
        FIELD(arg0, s8 *, 2) = 0;
        temp_r0 = FIELD(arg0, u8 *, 0);
        switch ((s32) temp_r0) {                    /* irregular */
        case 2:
            fn_8007FC38(arg0 + 0x10);
            /* fallthrough */
        default:
            FIELD(arg0, u8 *, 0) = 0U;
            break;
        }
    }
}

void fn_8007DBB8(u8 *arg0) {
    u8 *temp_r4;

    temp_r4 = FIELD(arg0, u8 **, 0x30);
    if ((u8) FIELD(arg0, u8 *, 3) != 0) {
        FIELD(temp_r4, void **, 8) = (void *)lbl_800F54B8;
        fn_800791B8(arg0);
        return;
    }
    FIELD(temp_r4, void **, 8) = (void *)lbl_800F54C8;
    fn_800782AC(FIELD(arg0, s32 *, 0xC) + 4);
    FIELD(arg0, s16 *, 8) = 1;
}

s16 fn_8007DC28(u8 *arg0, u8 *arg1, u8 *arg2) {
    u8 *sp10;
    u8 * var_r29_3;
    s16 temp_r3_3;
    s16 var_r0;
    s16 var_r0_3;
    s16 var_r0_5;
    s16 var_r28_3;
    s16 var_r29;
    s32 temp_cr0_gt;
    s32 temp_cr0_gt_2;
    s32 var_r3;
    s32 var_r3_2;
    s32 var_r4;
    s32 var_r4_2;
    s8 **temp_r3_4;
    u8 *temp_r3;
    u8 *temp_r3_2;
    u8 *var_r28_2;
    u8 *var_r29_2;
    u8 *var_r30;
    u8 *var_r31;
    u8 temp_r3_5;
    u8 var_r0_2;
    u8 var_r0_4;
    u8 var_r28;

    var_r31 = NULL;
    var_r30 = NULL;
    sp10 = arg2;
    if (fn_8007C680(&sp10, &lbl_804D8B90, 1) != 1) {
        var_r0 = -1;
    } else {
        var_r0 = (s16) lbl_804D8B90;
    }
    if (var_r0 != -1) {
        var_r31 = FIELD(lbl_804A0E08, u8 **, 0);
        var_r29 = var_r0;
        var_r28_2 = var_r31;
loop_17:
        temp_cr0_gt = var_r29 > 0;
        var_r29 -= 1;
        if (temp_cr0_gt != 0) {
            var_r4 = 0;
            var_r3 = 0;
            if ((&sp10 != NULL) && (sp10 != NULL)) {
                var_r3 = 1;
            }
            if ((var_r3 != 0) && ((u16) FIELD(sp10, u16 *, 4) > 1U)) {
                var_r4 = 1;
            }
            if (var_r4 != 0) {
                FIELD(sp10, u16 *, 4) = (u16) (FIELD(sp10, u16 *, 4) - 1);
                temp_r3 = FIELD(sp10, u8 **, 0);
                FIELD(sp10, u8 **, 0) = (u8 *) (temp_r3 + 1);
                var_r0_2 = *temp_r3;
            } else if (fn_8007C680(&sp10, &lbl_804D8B90, 1) != 1) {
                var_r0_2 = -1U;
            } else {
                var_r0_2 = (u8) (s16) lbl_804D8B90;
            }
            *var_r28_2 = var_r0_2;
            var_r28_2 += 1;
            goto loop_17;
        }
        *var_r28_2 = 0;
    }
    if (fn_8007C680(&sp10, &lbl_804D8B90, 1) != 1) {
        var_r0_3 = -1;
    } else {
        var_r0_3 = (s16) lbl_804D8B90;
    }
    if (var_r0_3 != -1) {
        var_r30 = FIELD(lbl_804A0E08, u8 **, 4);
        var_r28_3 = var_r0_3;
        var_r29_2 = var_r30;
loop_36:
        temp_cr0_gt_2 = var_r28_3 > 0;
        var_r28_3 -= 1;
        if (temp_cr0_gt_2 != 0) {
            var_r4_2 = 0;
            var_r3_2 = 0;
            if ((&sp10 != NULL) && (sp10 != NULL)) {
                var_r3_2 = 1;
            }
            if ((var_r3_2 != 0) && ((u16) FIELD(sp10, u16 *, 4) > 1U)) {
                var_r4_2 = 1;
            }
            if (var_r4_2 != 0) {
                FIELD(sp10, u16 *, 4) = (u16) (FIELD(sp10, u16 *, 4) - 1);
                temp_r3_2 = FIELD(sp10, u8 **, 0);
                FIELD(sp10, u8 **, 0) = (u8 *) (temp_r3_2 + 1);
                var_r0_4 = *temp_r3_2;
            } else if (fn_8007C680(&sp10, &lbl_804D8B90, 1) != 1) {
                var_r0_4 = -1U;
            } else {
                var_r0_4 = (u8) (s16) lbl_804D8B90;
            }
            *var_r29_2 = var_r0_4;
            var_r29_2 += 1;
            goto loop_36;
        }
        *var_r29_2 = 0;
    }
    if (lbl_804D8B68 & 2) {
        if (fn_80071F2C(var_r31) == 0) {
            var_r0_5 = -1;
        } else if (fn_800748A0(var_r30) != 0) {
            var_r0_5 = -1;
        } else {
            goto block_43;
        }
    } else {
block_43:
        var_r0_5 = 0;
    }
    if (var_r0_5 == 0) {
        FIELD(FIELD(arg0, u8 **, 0xC), u8 **, 0x10C) = var_r31;
        var_r29_3 = lbl_800F54E0;
        var_r28 = 2;
    } else {
        var_r29_3 = lbl_800F54EC;
        var_r28 = 3;
    }
    temp_r3_3 = fn_800748E0(var_r29_3);
    temp_r3_4 = fn_8007C5D4(var_r29_3, temp_r3_3);
    **temp_r3_4 = temp_r3_3 - 1;
    fn_8007922C(arg0, var_r28, FIELD(arg1, u8 *, 1), temp_r3_4);
    if ((s16) var_r28 == 3) {
        temp_r3_5 = FIELD(arg0, u8 *, 6);
        if (temp_r3_5 != 0) {
            FIELD(arg0, u8 *, 6) = (u8) (temp_r3_5 - 1);
        } else {
            fn_800782AC(FIELD(arg0, u8 **, 0xC) + 4);
        }
    }
    return (s16) ((s16) var_r28 != 2);
}

s16 fn_8007DF54(u8 *arg0, u8 *arg1, s32 arg2) {
    s32 sp10;
    s16 temp_r27;
    s16 temp_r31;
    s16 var_r0;
    s16 var_r3;
    u8 *temp_r29;

    sp10 = arg2;
    temp_r29 = FIELD(arg0, u8 **, 0x30);
    if ((u8) FIELD(arg1, u8 *, 1) != (u8) FIELD(arg0, u8 *, 1)) {
        return -1;
    }
    if (fn_8007C680(&sp10, &lbl_804D8B90, 1) != 1) {
        var_r0 = -1;
    } else {
        var_r0 = (s16) lbl_804D8B90;
    }
    if (var_r0 != -1) {
        if (var_r0 != 0) {
            temp_r31 = fn_8007C794(sp10);
            temp_r27 = fn_8007C570(sp10, FIELD(lbl_804A0E08, s32 *, 8), var_r0);
            fn_80072090();
            *(s32 *)((u8 *)FIELD(lbl_804A0E08, s32 *, 8) + temp_r27) = 0;
            var_r3 = 1;
            FIELD(temp_r29, s32 *, 8) = (s32) FIELD(lbl_804A0E08, s32 *, 8);
            if ((temp_r27 >= var_r0) && (var_r0 >= temp_r31)) {
                var_r3 = 0;
            }
            return var_r3;
        }
        fn_80072090(0);
        return 0;
    }
    return -1;
}

u8 *fn_8007E058(u8 *arg0) {
    s8 *temp_r29;
    u8 * temp_r29_3;
    s8 temp_r3_2;
    s8 temp_r3_3;
    u8 *temp_r29_2;
    u8 *temp_r31;
    u8 *temp_r3;

    temp_r31 = FIELD(arg0, u8 **, 0x30);
    if (((u32) FIELD(temp_r31, u32 *, 0) == 0U) || ((u32) FIELD(temp_r31, u32 *, 4) == 0U)) {
        return NULL;
    }
    temp_r3 = fn_8007C79C(0);
    if (temp_r3 == NULL) {
        return NULL;
    }
    temp_r29 = FIELD(temp_r3, s8 **, 0);
    temp_r3_2 = fn_800748E0(FIELD(temp_r31, u32 *, 0));
    *temp_r29 = temp_r3_2;
    temp_r29_2 = (u8 *) temp_r29 + 1;
    fn_80074960((void*)(temp_r29_2), (const void*)(FIELD(temp_r31, u32 *, 0)), (u32)(temp_r3_2));
    temp_r29_3 = temp_r29_2 + temp_r3_2;
    temp_r3_3 = fn_800748E0(FIELD(temp_r31, u32 *, 4));
    *temp_r29_3 = temp_r3_3;
    fn_80074960((void*)(temp_r29_3 + 1), (const void*)(FIELD(temp_r31, u32 *, 4)), (u32)(temp_r3_3));
    FIELD(temp_r3, u16 *, 4) = (u16) (temp_r3_2 + temp_r3_3 + FIELD(temp_r3, u16 *, 4) + 2);
    return temp_r3;
}

s32 fn_8007E120(void) {
    if (fn_80072B0C() != 0) {
        return -1;
    }
    return 0;
}

s32 fn_8007E154(u8 *arg0, u16 arg1) {
    u8 sp10;
    u16 spE;
    u16 var_r31;
    u8 *var_r30;

    var_r31 = arg1;
    var_r30 = arg0;
loop_5:
    if (var_r31 == 0) {
        return 0;
    }
    if ((fn_80072B1C(1, &sp10, &spE) != 0) && (spE != 1)) {
        return -1;
    }
    var_r31 -= 1;
    *var_r30 = sp10;
    var_r30 += 1;
    goto loop_5;
}

s32 fn_8007E1D4(s32 arg0, s32 arg1) {
    if (fn_80072BB4(arg1, arg0) != 0) {
        return -1;
    }
    return 0;
}

s32 fn_8007E214(void) {
    fn_800783BC(lbl_804A0820 + 0xD4);
    fn_800783BC(lbl_804A0820 + 0x6C);
    fn_800783BC(lbl_804A0820 + 0x38);
    fn_800783BC(lbl_804A0820 + 0xA0);
    fn_800783BC(lbl_804A0820 + 4);
    FIELD(lbl_804A0820, u8 *, 0) = 0;
    if (fn_8007FA74() == 0) {
        fn_80080B30(0);
    }
    return 0;
}

s32 fn_8007E288(void) {
    u8 *temp_r31;

    if ((((s16) lbl_804D8B52 == 6) || ((s16) lbl_804D8B52 == 0)) && (fn_80079E64(lbl_804A0820 + 0xD4) != 0)) {
        return -0x11;
    }
    temp_r31 = lbl_804A0820 + 0x6C;
    if (fn_80079E64(temp_r31) != 0) {
        return -0x11;
    }
    if (fn_800798D8(temp_r31) != 0) {
        return -0x11;
    }
    return 0;
}

s32 fn_8007E318(s32 arg0, s32 arg1, s32 arg2) {
    s32 temp_r31;
    u8 *temp_r6;

    temp_r6 = lbl_804A0820 + 0xD4;
    temp_r31 = FIELD(temp_r6, s32 *, 0x30);
    fn_80077B3C(temp_r6, temp_r6);
    if (fn_80074BAC(arg0, temp_r31) != 0) {
        return -0x11;
    }
    if (fn_80074BAC(arg0, temp_r31 + 0x34) != 0) {
        return -0x11;
    }
    if (fn_80074BD8(temp_r31, arg1) != 0) {
        return -0x11;
    }
    if (fn_80074BD8(temp_r31 + 0x34, arg2) != 0) {
        return -0x11;
    }
    return 0;
}

s32 fn_8007E3EC(s32 arg0, s32 arg1, s32 arg2, s32 arg3, s32 arg4, s32 arg5, s32 arg6) {
    s32 temp_r31;
    u8 *temp_r10;

    temp_r10 = lbl_804A0820 + 0x6C;
    temp_r31 = FIELD(temp_r10, s32 *, 0x30);
    fn_80077B3C(temp_r10, temp_r10);
    if (fn_80079C98(arg0, temp_r31) != 0) {
        return -0x11;
    }
    if (fn_80079C98(arg0, temp_r31 + 0x4C) != 0) {
        return -0x11;
    }
    if (fn_80079E2C(temp_r31, arg1) != 0) {
        return -0x11;
    }
    if (fn_80079DBC(temp_r31, arg3) != 0) {
        return -0x11;
    }
    if (fn_80079D84(temp_r31, arg4) != 0) {
        return -0x11;
    }
    if (fn_80079DF4(temp_r31 + 0x4C, arg2) != 0) {
        return -0x11;
    }
    if (fn_80079D4C(temp_r31 + 0x4C, arg5) != 0) {
        return -0x11;
    }
    if (fn_80079D14(temp_r31 + 0x4C, arg6) != 0) {
        return -0x11;
    }
    return 0;
}

s16 fn_8007E528(void) {
    s16 temp_r3;
    u8 *temp_r30;

    temp_r30 = lbl_804A0820 + 0xA0;
    fn_800770E4(temp_r30);
    temp_r3 = fn_80076BEC(temp_r30);
    if (temp_r3 != 0) {
        return temp_r3;
    }
    fn_80077B3C(lbl_804A0820 + 0x6C);
    if (((s16) lbl_804D8B52 == 6) || ((s16) lbl_804D8B52 == 0)) {
        fn_80077B3C(lbl_804A0820 + 0xD4);
    }
    return 0;
}

s16 fn_8007E5A4(void) {
    s16 temp_r3;
    u8 *temp_r30;

    temp_r30 = lbl_804A0820 + 0x38;
    if (lbl_804D8B68 & 1) {
        fn_8007DA88(temp_r30, 0, 0 /* arity */);
        fn_800791B8(temp_r30);
    }
    temp_r3 = fn_8007D668(temp_r30);
    if (temp_r3 != 0) {
        return temp_r3;
    }
    fn_80077B3C(lbl_804A0820 + 0x6C);
    if (((s16) lbl_804D8B52 == 6) || ((s16) lbl_804D8B52 == 0)) {
        fn_80077B3C(lbl_804A0820 + 0xD4);
    }
    return 0;
}

s32 fn_8007E634(u8 *arg0) {
    u8 *temp_r31;
    u8 *temp_r3;
    u8 *var_r3;

    fn_80072A7C();
    temp_r31 = lbl_804A0820 + 4;
    if (fn_8007B250(temp_r31, arg0) != 0) {
        return -0x11;
    }
    if (fn_8007AFE8(temp_r31) != 0) {
        return -0x11;
    }
    if ((u16) FIELD(arg0, u16 *, 6) == 4) {
        temp_r3 = FIELD(temp_r31, u8 **, 0x30);
        var_r3 = temp_r3 + 0x34;
        if (lbl_804D8B68 & 2) {
            var_r3 = temp_r3;
        }
        if ((u16) FIELD(var_r3, u16 *, 0x24) == -0x3FDDU) {
            FIELD(arg0, u16 *, 6) = 0x80U;
        }
        if ((u16) FIELD(var_r3, u16 *, 0x24) == -0x3DDDU) {
            FIELD(arg0, u16 *, 6) = 0x82U;
        }
    }
    return 0;
}

s32 fn_8007E6FC(s16 arg1, u8 *arg2) {
    s32 sp34;
    s32 sp30;
    s32 sp2C;
    s16 sp2A;
    s16 sp28;
    s32 sp24;
    s32 sp20;
    s32 sp1C;
    s32 sp18;
    s32 sp14;
    s32 sp10;
    s16 temp_r6;
    s16 temp_r7;
    s16 temp_r8;
    s32 var_r0;
    s32 var_r3;
    s32 var_r3_2;
    s32 var_r3_3;

    temp_r6 = FIELD(arg2, s16 *, 0x80);
    temp_r7 = FIELD(arg2, s16 *, 0x7E);
    temp_r8 = FIELD(arg2, s16 *, 0x7C);
    if (arg1 == 0) {
        var_r3 = 0;
    } else if (arg1 == 1) {
        var_r3 = 1;
    } else {
        var_r3 = 0;
    }
    sp10 = var_r3;
    switch (temp_r6) {                              /* switch 1; irregular */
    case 0:                                         /* switch 1 */
        var_r3_2 = 2;
        break;
    case 1:                                         /* switch 1 */
        var_r3_2 = 1;
        break;
    case 2:                                         /* switch 1 */
        var_r3_2 = 0;
        break;
    default:                                        /* switch 1 */
        var_r3_2 = 2;
        break;
    }
    sp14 = var_r3_2;
    if (temp_r7 == 0) {
        var_r0 = 0;
    } else if (temp_r7 == 1) {
        var_r0 = 2;
    } else {
        var_r0 = 0;
    }
    sp18 = var_r0;
    var_r3_3 = 1;
    sp1C = 1;
    switch (temp_r8) {                              /* switch 2; irregular */
    case 0:                                         /* switch 2 */
        var_r3_3 = 0;
        break;
    case 2:                                         /* switch 2 */
        var_r3_3 = 2;
        break;
    case 3:                                         /* switch 2 */
        var_r3_3 = 3;
        break;
    case 4:                                         /* switch 2 */
        var_r3_3 = 4;
        break;
    case 5:                                         /* switch 2 */
        var_r3_3 = 5;
        break;
    case 6:                                         /* switch 2 */
        var_r3_3 = 6;
        break;
    default:                                        /* switch 2 */
        var_r3_3 = 2;
        break;
    }
    sp20 = var_r3_3;
    sp24 = 1;
    sp28 = 0;
    sp2C = FIELD(arg2, s32 *, 0x64);
    sp2A = FIELD(arg2, u16 *, 0) & 4;
    sp30 = FIELD(arg2, s32 *, 0xD0);
    sp34 = FIELD(arg2, s32 *, 0xD4);
    if (fn_80072D04(&sp10) != 0) {
        return -1;
    }
    lbl_804D8B54 = 1;
    fn_80080BD4(0x82);
    return 0;
}

s32 fn_8007E890(u8 *arg0, u8 *arg1) {
    u8 sp6A[0x2A];
    u8 sp54[0x16];
    s32 sp10;
    s32 sp8;
    u8 * temp_r6;
    u8 *temp_r5;

    fn_800795E8(sp54);
    fn_8007FCEC(&sp10, arg1);
    if ((*(u8 *)sp6A) > (u8) FIELD(arg0, u8 *, 9)) {
        FIELD(arg0, s32 *, 0x30) = (s32) (FIELD(arg0, s32 *, 0x30) + 1);
        if (arg0 == NULL) {
            return 0;
        }
        FIELD(arg0, u8 *, 0xD) = (u8) (FIELD(arg0, u8 *, 0xD) | 1);
        return 0;
    }
    FIELD(arg0, u8 *, 0xC) = (*(u8 *)sp6A);
    temp_r5 = (u8 *) (FIELD(arg0, s32 *, 4) + ((*(u8 *)sp6A) * 0x8C));
    FIELD(arg0, u8 *, 0xD) = (u8) (FIELD(arg0, u8 *, 0xD) & 0xFFFFFFFE);
    temp_r6 = temp_r5 + 0x40;
    (*(u8 *)sp6A) = 6;
    FIELD(temp_r5, s32 *, 8) = (*(s32 *)sp54);
    FIELD(temp_r5, s32 *, 0xC) = (*(s32 *)(sp54 + 0x4));
    FIELD(temp_r5, s32 *, 0x10) = (*(s32 *)(sp54 + 0x8));
    FIELD(temp_r5, s32 *, 0x14) = (*(s32 *)(sp54 + 0xC));
    FIELD(temp_r5, s32 *, 0x18) = (*(s32 *)(sp54 + 0x10));
    FIELD(temp_r5, s32 *, 0x1C) = (s32) (*(u16 *)(sp54 + 0x14));
    FIELD(temp_r5, s32 *, 0x20) = (*(s32 *)(sp6A + 0x2));
    FIELD(temp_r5, s32 *, 0x24) = (*(s32 *)(sp6A + 0x6));
    FIELD(temp_r5, s32 *, 0x28) = (*(s32 *)(sp6A + 0xA));
    FIELD(temp_r5, s32 *, 0x2C) = (*(s32 *)(sp6A + 0xE));
    FIELD(temp_r5, s32 *, 0x30) = (*(s32 *)(sp6A + 0x12));
    FIELD(temp_r5, s32 *, 0x34) = (*(s32 *)(sp6A + 0x16));
    FIELD(temp_r5, s32 *, 0x38) = (*(s32 *)(sp6A + 0x1A));
    FIELD(temp_r5, s32 *, 0x3C) = (*(s32 *)(sp6A + 0x1E));
    FIELD(temp_r5, s32 *, 0x40) = (*(s32 *)(sp6A + 0x22));
    FIELD(temp_r5, s32 *, 0x44) = (*(s32 *)(sp6A + 0x26));
    M2C_STRUCT_COPY(temp_r6 + 8, (s32) &sp8 + 8, 0x40);
    FIELD((temp_r6 + 0x40), s32 *, 8) = (s32) FIELD((&sp8 + 0x40), s32 *, 8);
    *arg1 = fn_8007FE90(&sp10, *arg1, 0);
    *arg1 = fn_8007975C(sp54, *arg1, 1);
    FIELD(arg0, s32 *, 0x28) = (s32) (FIELD(arg0, s32 *, 0x28) + 1);
    return fn_8007C794(*arg1);
}
