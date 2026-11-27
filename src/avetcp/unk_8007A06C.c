/* AVE-TCP: unk_8007A06C (m2c draft; see docs/avetcp.md). Names are placeholders.
 * NONMATCHING: m2c draft. */
#include "avetcp/avetcp.h"

/* still largely m2c output: fields are reached by offset */
#define FIELD(expr, type_ptr, offset) (*(type_ptr)((s8*)(expr) + (offset)))

extern s32 lbl_804D8B68;
extern u8 fn_8007B768[];
extern u8 fn_8007B8C4[];
extern u8 fn_8007BA38[];
extern u8 fn_8007BBBC[];
extern u8 fn_8007C1E0[];
extern u8 lbl_800F543C[];
extern u8 lbl_800F5450[];
extern u8 lbl_804A0BE8[];
extern u8 lbl_804A1FE8[];
extern u8 lbl_804D8B80;
extern u8 lbl_804D8B84;
extern u8 lbl_804D9F30[];

s32 fn_80073DF8();
s32 fn_80074188();
s32 fn_800741A8();
s32 fn_800743CC();
s32 fn_8007614C();
s32 fn_80076E60();
s32 fn_80076E88();
s32 fn_80077188();
s32 fn_80077B3C();
s32 fn_800781F4();
s32 fn_800782AC();
s32 fn_800783BC();
s32 fn_800784B8();
s32 fn_80079160();
s32 fn_8007922C();
s16 fn_800793B0();
s32 fn_8007C45C();
s16 fn_8007C680();
u16 fn_8007C794();
u32 fn_8007C79C();
u16 fn_8007D590();
s32 fn_8007D5B0();
void * fn_8007D5DC();
u8 * fn_8007D5F0();
s32 fn_8007D8B4();
s32 fn_8007D8DC();
s32 fn_8007DB38();
s32 fn_8007FB00();
s32 fn_80080BD4();

s32 fn_8007A06C(u8 *arg0, u8 *arg1, s32 arg2);
s32 fn_8007A1F8(u8 *arg0, u8 *arg1, s32 arg2);
s32 fn_8007A3B8(u8 *arg0, u8 *arg1, u32 arg2);
s16 fn_8007A504(u8 *arg0, u8 *arg1, s32 arg2);
s32 fn_8007A690(s32 arg0, u8 *arg1, u8 *arg2, u8 *arg3, s16 arg4);
u32 fn_8007AC80(u8 *arg0);
void fn_8007AD7C(u8 *arg0, s32 arg1, s16 arg2);
void fn_8007AE44(u8 **arg0, u8 *arg1, s8 arg2, s8 arg3, s32 arg4);
s32 fn_8007AFE8(u8 *arg0);
void fn_8007B0A8(u8 *arg0);
s32 fn_8007B250(u8 *arg0, u8 *arg1);
void fn_8007B494(void);
void fn_8007B498(u8 *arg0);
void fn_8007B5D8(u8 *arg0);
void fn_8007B640(u8 *arg0);
void fn_8007B690(void);
void fn_8007B6B4(u8 *arg0);
void fn_8007B6C4(u8 *arg0);

s32 fn_8007A06C(u8 *arg0, u8 *arg1, s32 arg2) {
    u8 sp14[0x4];
    s32 sp10;
    s16 var_r0_3;
    s16 var_r29;
    s16 var_r30;
    s32 temp_cr0_gt;
    s32 var_r0;
    s32 var_r0_2;
    u8 var_r4;
    u8 var_r4_2;
    u8 *temp_r31;

    sp10 = arg2;
    temp_r31 = FIELD(arg0, u8 **, 0x30);
    var_r30 = FIELD(arg1, s16 *, 2);
    if ((u8) FIELD(arg1, u8 *, 1) != (u8) FIELD(arg0, u8 *, 1)) {
        return -1;
    }
loop_31:
    if ((var_r30 <= 0) || (fn_800793B0(sp14, &sp10) == -1)) {
        return 0;
    }
    var_r30 -= (*(u8 *)(sp14 + 0x1));
    if (var_r30 < 0) {
        return -1;
    }
    var_r4 = (*(u8 *)sp14);
    if (var_r4 < 8U) {

    } else {
        var_r0 = 0;
        if ((var_r4 >= 0x80U) && (var_r4 < 0x90U)) {
            var_r0 = 1;
        }
        if (var_r0 != 0) {
            var_r4 -= 0x78;
        } else {
            var_r4 = 0;
        }
    }
    if (!(FIELD(temp_r31, s16 *, 0x28) & (1 << var_r4))) {
        return -1;
    }
    var_r29 = (*(u8 *)(sp14 + 0x1)) - 2;
loop_21:
    temp_cr0_gt = var_r29 > 0;
    var_r29 -= 1;
    if (temp_cr0_gt == 0) {
        var_r4_2 = (*(u8 *)sp14);
        if (var_r4_2 < 8U) {

        } else {
            var_r0_2 = 0;
            if ((var_r4_2 >= 0x80U) && (var_r4_2 < 0x90U)) {
                var_r0_2 = 1;
            }
            if (var_r0_2 != 0) {
                var_r4_2 -= 0x78;
            } else {
                var_r4_2 = 0;
            }
        }
        FIELD(temp_r31, s16 *, 0x28) = (s16) (FIELD(temp_r31, s16 *, 0x28) & ~(1 << var_r4_2));
        goto loop_31;
    }
    if (fn_8007C680(&sp10, &lbl_804D8B84, 1) != 1) {
        var_r0_3 = -1;
    } else {
        var_r0_3 = (s16) lbl_804D8B84;
    }
    if (var_r0_3 == -1) {
        return -1;
    }
    goto loop_21;
}

s32 fn_8007A1F8(u8 *arg0, u8 *arg1, s32 arg2) {
    u8 sp14[0x4];
    s32 sp10;
    s16 temp_r3_2;
    s16 var_r29;
    s32 var_r0_2;
    s32 var_r0_3;
    s32 var_r0_4;
    u8 var_r0;
    u8 var_r4;
    u8 var_r5;
    u8 *temp_r30;
    u8 *temp_r31;
    u8 *temp_r3;

    sp10 = arg2;
    temp_r3 = FIELD(arg0, u8 **, 0x30);
    var_r29 = FIELD(arg1, s16 *, 2);
    temp_r31 = temp_r3;
    temp_r30 = temp_r3;
    if ((u8) FIELD(arg1, u8 *, 1) != (u8) FIELD(arg0, u8 *, 1)) {
        return -1;
    }
loop_35:
    if ((var_r29 <= 0) || (fn_800793B0(sp14, &sp10) == -1)) {
        return 0;
    }
    var_r29 -= (*(u8 *)(sp14 + 0x1));
    if (var_r29 < 0) {
        return -1;
    }
    var_r5 = (*(u8 *)sp14);
    if (var_r5 < 8U) {
        var_r0 = var_r5;
    } else {
        var_r0_2 = 0;
        if ((var_r5 >= 0x80U) && (var_r5 < 0x90U)) {
            var_r0_2 = 1;
        }
        if (var_r0_2 != 0) {
            var_r0 = var_r5 - 0x78;
        } else {
            var_r0 = 0;
        }
    }
    if (!(FIELD(temp_r31, s16 *, 0x28) & (1 << var_r0))) {
        if (var_r5 < 8U) {

        } else {
            var_r0_3 = 0;
            if ((var_r5 >= 0x80U) && (var_r5 < 0x90U)) {
                var_r0_3 = 1;
            }
            if (var_r0_3 != 0) {
                var_r5 -= 0x78;
            } else {
                var_r5 = 0;
            }
        }
        FIELD(temp_r31, s16 *, 0x28) = (s16) (FIELD(temp_r31, s16 *, 0x28) | (1 << var_r5));
    }
    temp_r3_2 = fn_8007A690((s32)((u8*)&sp10), (u8 *)(temp_r31), (u8 *)(temp_r30), (u8 *)((u8*)sp14), (s16)(0));
    if (temp_r3_2 == -1) {
        return -1;
    }
    if (temp_r3_2 == 4) {
        var_r4 = (*(u8 *)sp14);
        if (var_r4 < 8U) {

        } else {
            var_r0_4 = 0;
            if ((var_r4 >= 0x80U) && (var_r4 < 0x90U)) {
                var_r0_4 = 1;
            }
            if (var_r0_4 != 0) {
                var_r4 -= 0x78;
            } else {
                var_r4 = 0;
            }
        }
        FIELD(temp_r31, s16 *, 0x28) = (s16) (FIELD(temp_r31, s16 *, 0x28) & ~(1 << var_r4));
    }
    goto loop_35;
}

s32 fn_8007A3B8(u8 *arg0, u8 *arg1, u32 arg2) {
    u32 sp18;
    u32 sp14;
    u32 sp10;
    s16 var_r0;
    s16 var_r0_2;
    s16 var_r28;
    u32 var_r30;
    u8 *temp_r29;

    var_r28 = 0;
    sp10 = arg2;
    if ((u8) FIELD(arg1, u8 *, 1) != (u8) FIELD(arg0, u8 *, 1)) {
        return -1;
    }
    temp_r29 = FIELD(arg0, u8 **, 0x30);
    var_r30 = 0U;
    sp14 = 0U;
    sp14 = fn_8007C79C(0);
    if (sp14 == 0U) {

    } else {
        fn_8007AD7C((u8 *)((u8*)&sp14), (s32)(temp_r29 + 0x28), (s16)(FIELD(temp_r29, s16 *, 0x28)));
        var_r30 = sp14;
    }
    sp18 = var_r30;
    if ((s16) FIELD(arg1, s16 *, 2) != (s32) fn_8007C794(sp18)) {
        var_r28 = 1;
    } else {
loop_13:
        if (fn_8007C680(&sp18, &lbl_804D8B84, 1) != 1) {
            var_r0 = -1;
        } else {
            var_r0 = (s16) lbl_804D8B84;
        }
        if (var_r0 != -1) {
            if (fn_8007C680(&sp10, &lbl_804D8B84, 1) != 1) {
                var_r0_2 = -1;
            } else {
                var_r0_2 = (s16) lbl_804D8B84;
            }
            if ((var_r0_2 == -1) || (var_r0_2 != var_r0)) {
                var_r28 = 1;
            } else {
                goto loop_13;
            }
        }
    }
    if (var_r28 != 0) {
        return -1;
    }
    FIELD(arg0, u8 *, 0xB) = (u8) (FIELD(arg0, u8 *, 0xB) + 1);
    return 0;
}

s16 fn_8007A504(u8 *arg0, u8 *arg1, s32 arg2) {
    s32 sp18;
    u8 sp14[0x4];
    s32 sp10;
    s16 temp_r3_2;
    s16 var_r29;
    s16 var_r30;
    s32 var_r0;
    u8 temp_r3;
    u8 var_r4;
    u8 *temp_r31;

    var_r29 = 2;
    sp10 = arg2;
    temp_r31 = FIELD(arg0, u8 **, 0x30);
    var_r30 = FIELD(arg1, s16 *, 2);
    sp18 = 0;
    FIELD(temp_r31, s16 *, 0x74) = 0;
loop_19:
    if ((var_r30 <= 0) || (fn_800793B0(sp14, &sp10) == -1)) {
        if (var_r29 == 3) {
            temp_r3 = FIELD(arg0, u8 *, 6);
            if (temp_r3 != 0) {
                FIELD(arg0, u8 *, 6) = (u8) (temp_r3 - 1);
            } else {
                var_r29 = 4;
            }
        }
        fn_8007922C(arg0, (u8) var_r29, FIELD(arg1, u8 *, 1), sp18);
        return (s16) (var_r29 != 2);
    }
    var_r30 -= (*(u8 *)(sp14 + 0x1));
    if (var_r30 < 0) {
        return -1;
    }
    temp_r3_2 = fn_8007A690((s32)((u8*)&sp10), (u8 *)(temp_r31), (u8 *)(temp_r31 + 0x4C), (u8 *)((u8*)sp14), (s16)(1));
    if (temp_r3_2 == -1) {
        return -1;
    }
    if (temp_r3_2 >= var_r29) {
        if (temp_r3_2 > var_r29) {
            sp18 = 0;
            var_r29 = temp_r3_2;
        }
        if (temp_r3_2 != 4) {
            var_r4 = (*(u8 *)sp14);
            if (var_r4 < 8U) {

            } else {
                var_r0 = 0;
                if ((var_r4 >= 0x80U) && (var_r4 < 0x90U)) {
                    var_r0 = 1;
                }
                if (var_r0 != 0) {
                    var_r4 -= 0x78;
                } else {
                    var_r4 = 0;
                }
            }
            FIELD(temp_r31, s16 *, 0x74) = (s16) (FIELD(temp_r31, s16 *, 0x74) | (1 << var_r4));
        }
        fn_8007AE44((u8 **) &sp18, temp_r31 + 0x74, (*(u8 *)sp14), (*(u8 *)(sp14 + 0x1)), (s32) &sp10);
    }
    goto loop_19;
}

s32 fn_8007A690(s32 arg0, u8 *arg1, u8 *arg2, u8 *arg3, s16 arg4) {
    s16 temp_r3_3;
    s16 var_r0_2;
    s16 var_r0_4;
    s16 var_r0_5;
    s16 var_r0_6;
    s16 var_r0_7;
    s16 var_r29;
    s32 temp_cr0_gt;
    s32 temp_r0_2;
    s32 temp_r0_3;
    s32 temp_r0_4;
    s32 temp_r0_5;
    s32 temp_r0_6;
    s32 temp_r0_7;
    s32 temp_r0_8;
    s32 temp_r3;
    s32 temp_r3_2;
    s32 var_r0;
    s32 var_r28;
    s32 var_r3;
    s32 var_r3_2;
    s32 var_r3_3;
    s32 var_r3_4;
    s32 var_r3_5;
    u16 var_r0_3;
    u8 temp_r0;
    u8 var_r4;

    var_r28 = 2;
    temp_r0 = FIELD(arg3, u8 *, 0);
    var_r29 = FIELD(arg3, u8 *, 1) - 2;
    switch ((s32) temp_r0) {                        /* irregular */
    case 0x1:
        if (fn_8007C680(arg0, &lbl_804D8B80, 4) != 4) {
            var_r3 = 0;
        } else {
            var_r3 = fn_8007D5B0(&lbl_804D8B80);
        }
        FIELD(arg2, s32 *, 0x2C) = var_r3;
        if (fn_8007C680(arg0, &lbl_804D8B80, 4) != 4) {
            var_r3_2 = 0;
        } else {
            var_r3_2 = fn_8007D5B0(&lbl_804D8B80);
        }
        FIELD(arg2, s32 *, 0x30) = var_r3_2;
        var_r29 -= 8;
        if (arg4 == 0) {
            temp_r0_2 = FIELD(arg1, s32 *, 0x54);
            if (temp_r0_2 != 0) {
                FIELD(arg1, s32 *, 0x30) = temp_r0_2;
            }
            temp_r0_3 = FIELD(arg1, s32 *, 8);
            if (temp_r0_3 != 0) {
                FIELD(arg1, s32 *, 0x2C) = temp_r0_3;
            }
        } else {
            temp_r3 = FIELD(arg1, s32 *, 0x78);
            temp_r0_4 = FIELD(arg1, s32 *, 0x54);
            if (temp_r3 == temp_r0_4) {
                if (temp_r0_4 == 0) {
                    var_r28 = 4;
                }
            } else if (temp_r0_4 == 0) {
                FIELD(arg1, s32 *, 0x30) = temp_r3;
            } else {
                FIELD(arg1, s32 *, 0x78) = temp_r0_4;
                var_r28 = 3;
            }
            temp_r3_2 = FIELD(arg1, s32 *, 0x7C);
            temp_r0_5 = FIELD(arg1, s32 *, 8);
            if (temp_r3_2 == temp_r0_5) {
                if (temp_r0_5 == 0) {
                    var_r28 = 4;
                }
            } else if (temp_r0_5 == 0) {
                FIELD(arg1, s32 *, 0x2C) = temp_r3_2;
            } else {
                FIELD(arg1, s32 *, 0x7C) = temp_r0_5;
                var_r28 = 3;
            }
        }
block_98:
        var_r4 = FIELD(arg3, u8 *, 0);
        if (var_r4 < 8U) {

        } else {
            var_r0 = 0;
            if ((var_r4 >= 0x80U) && (var_r4 < 0x90U)) {
                var_r0 = 1;
            }
            if (var_r0 != 0) {
                var_r4 -= 0x78;
            } else {
                var_r4 = 0;
            }
        }
        if (!(FIELD(arg2, s16 *, 0) & (1 << var_r4))) {
            var_r28 = 4;
        }
        if (var_r29 < 0) {
            return -1;
        }
        if ((arg4 == 0) && (var_r29 > 0)) {
loop_118:
            temp_cr0_gt = var_r29 > 0;
            var_r29 -= 1;
            if (temp_cr0_gt == 0) {
                goto block_119;
            }
            if (fn_8007C680(arg0, &lbl_804D8B84, 1) != 1) {
                var_r0_2 = -1;
            } else {
                var_r0_2 = (s16) lbl_804D8B84;
            }
            if (var_r0_2 == -1) {
                return -1;
            }
            goto loop_118;
        }
block_119:
        return var_r28;
    case 0x2:
        if (fn_8007C680(arg0, &lbl_804D8B80, 2) != 2) {
            var_r0_3 = -1U;
        } else {
            var_r0_3 = fn_8007D590(&lbl_804D8B80);
        }
        FIELD(arg2, s16 *, 0x34) = (s16) var_r0_3;
        var_r29 -= 2;
        if (!(FIELD(arg2, s16 *, 0) & 4)) {
            if ((s16) FIELD(arg2, s16 *, 0x34) == 0x2D) {
                if (fn_8007C680(arg0, &lbl_804D8B84, 1) != 1) {
                    var_r0_4 = -1;
                } else {
                    var_r0_4 = (s16) lbl_804D8B84;
                }
                if (var_r0_4 == -1) {
                    return -1;
                }
                FIELD(arg2, s16 *, 0x36) = (s16) (var_r0_4 + 1);
                if (fn_8007C680(arg0, &lbl_804D8B84, 1) != 1) {
                    var_r0_5 = -1;
                } else {
                    var_r0_5 = (s16) lbl_804D8B84;
                }
                if (var_r0_5 == -1) {
                    return -1;
                }
                FIELD(arg2, u8 *, 0x38) = (u8) var_r0_5;
                goto block_49;
            }
block_49:
            var_r28 = 4;
            FIELD(arg2, s16 *, 0x28) = (s16) (FIELD(arg2, s16 *, 4) | 4);
            goto block_98;
        }
        if ((s16) FIELD(arg2, s16 *, 0x34) != 0x2D) {
            if (FIELD(arg2, s16 *, 4) & 4) {
                FIELD(arg2, s16 *, 0x34) = (s16) FIELD(arg2, s16 *, 0x10);
                FIELD(arg2, s16 *, 0x36) = (s16) FIELD(arg2, s16 *, 0x12);
                FIELD(arg2, u8 *, 0x38) = (u8) FIELD(arg2, u8 *, 0x14);
            } else {
                FIELD(arg2, s16 *, 0x34) = 0x2D;
                FIELD(arg2, s16 *, 0x36) = 0x10;
                FIELD(arg2, u8 *, 0x38) = 1U;
            }
            var_r28 = 3;
            goto block_98;
        }
        if (fn_8007C680(arg0, &lbl_804D8B84, 1) != 1) {
            var_r0_6 = -1;
        } else {
            var_r0_6 = (s16) lbl_804D8B84;
        }
        if (var_r0_6 == -1) {
            return -1;
        }
        temp_r3_3 = var_r0_6 + 1;
        FIELD(arg2, s16 *, 0x36) = temp_r3_3;
        if (temp_r3_3 < 1) {
            FIELD(arg2, s16 *, 0x36) = 1;
            var_r28 = 3;
        } else if ((s16) FIELD(arg2, s16 *, 0x36) > 0x10) {
            FIELD(arg2, s16 *, 0x36) = 0x10;
            var_r28 = 3;
        }
        if (fn_8007C680(arg0, &lbl_804D8B84, 1) != 1) {
            var_r0_7 = -1;
        } else {
            var_r0_7 = (s16) lbl_804D8B84;
        }
        if (var_r0_7 == -1) {
            return -1;
        }
        FIELD(arg2, u8 *, 0x38) = (u8) var_r0_7;
        if ((u8) var_r0_7 > 1U) {
            FIELD(arg2, u8 *, 0x38) = 1U;
            var_r28 = 3;
        }
        var_r29 -= 2;
        goto block_98;
    case 0x3:
        if (fn_8007C680(arg0, &lbl_804D8B80, 4) != 4) {
            var_r3_3 = 0;
        } else {
            var_r3_3 = fn_8007D5B0(&lbl_804D8B80);
        }
        FIELD(arg2, s32 *, 0x2C) = var_r3_3;
        var_r29 -= 4;
        if (arg4 == 0) {
            FIELD(arg1, s32 *, 8) = (s32) FIELD(arg2, s32 *, 0x2C);
            FIELD(arg1, s32 *, 0x58) = (s32) FIELD(arg2, s32 *, 0x2C);
        } else {
            temp_r0_6 = FIELD(arg2, s32 *, 0x2C);
            if (temp_r0_6 != 0) {
                FIELD(arg1, s32 *, 0x54) = temp_r0_6;
                FIELD(arg1, s32 *, 0xC) = (s32) FIELD(arg2, s32 *, 0x2C);
            } else {
                var_r28 = 3;
                FIELD(arg1, s32 *, 0x78) = (s32) FIELD(arg1, s32 *, 0x54);
            }
        }
        goto block_98;
    case 0x81:
        if (fn_8007C680(arg0, &lbl_804D8B80, 4) != 4) {
            var_r3_4 = 0;
        } else {
            var_r3_4 = fn_8007D5B0(&lbl_804D8B80);
        }
        FIELD(arg2, s32 *, 0x3C) = var_r3_4;
        var_r29 -= 4;
        if (arg4 == 0) {
            FIELD(arg1, s32 *, 0x18) = (s32) FIELD(arg2, s32 *, 0x3C);
            FIELD(arg1, s32 *, 0x6C) = (s32) FIELD(arg2, s32 *, 0x3C);
        } else {
            temp_r0_7 = FIELD(arg2, s32 *, 0x3C);
            if (temp_r0_7 != 0) {
                FIELD(arg1, s32 *, 0x64) = temp_r0_7;
                FIELD(arg1, s32 *, 0x20) = (s32) FIELD(arg2, s32 *, 0x3C);
            } else {
                var_r28 = 3;
                FIELD(arg1, s32 *, 0x88) = (s32) FIELD(arg1, s32 *, 0x64);
            }
        }
        goto block_98;
    case 0x83:
        if (fn_8007C680(arg0, &lbl_804D8B80, 4) != 4) {
            var_r3_5 = 0;
        } else {
            var_r3_5 = fn_8007D5B0(&lbl_804D8B80);
        }
        FIELD(arg2, s32 *, 0x40) = var_r3_5;
        var_r29 -= 4;
        if (arg4 == 0) {
            FIELD(arg1, s32 *, 0x1C) = (s32) FIELD(arg2, s32 *, 0x40);
            FIELD(arg1, s32 *, 0x70) = (s32) FIELD(arg2, s32 *, 0x40);
        } else {
            temp_r0_8 = FIELD(arg2, s32 *, 0x40);
            if (temp_r0_8 != 0) {
                FIELD(arg1, s32 *, 0x68) = temp_r0_8;
                FIELD(arg1, s32 *, 0x24) = (s32) FIELD(arg2, s32 *, 0x40);
            } else {
                var_r28 = 3;
                FIELD(arg1, s32 *, 0x8C) = (s32) FIELD(arg1, s32 *, 0x68);
            }
        }
        goto block_98;
    default:
        var_r28 = 4;
        goto block_98;
    }
}

u32 fn_8007AC80(u8 *arg0) {
    u32 spC;
    s16 temp_r30;
    s16 var_r31;
    s16 var_r5;
    s32 temp_cr0_eq;
    u8 *var_r29;
    u8 *temp_r28;

    temp_r28 = FIELD(arg0, u8 **, 0x30);
    spC = 0U;
    spC = fn_8007C79C(0);
    temp_cr0_eq = spC == 0U;
    if (temp_cr0_eq != 0) {
        return 0U;
    }
    temp_r30 = FIELD(temp_r28, s16 *, 0x28);
    if ((temp_cr0_eq == 0) || (spC = fn_8007C79C(0), ((spC == 0U) == 0))) {
        var_r29 = lbl_800F543C + 1;
        var_r31 = 1;
loop_13:
        if (var_r31 < 0x20) {
            var_r5 = var_r31;
            if (temp_r30 & (1 << var_r5)) {
                if (var_r5 < 8) {

                } else if (var_r5 < 0x20) {
                    var_r5 += 0x78;
                } else {
                    var_r5 = 0;
                }
                fn_8007AE44((u8 **)((u8*)&spC), (u8 *)(temp_r28 + 0x28), (s8)(var_r5), (s8)(*var_r29), (s32)(0));
            }
            var_r29 += 1;
            var_r31 += 1;
            goto loop_13;
        }
    }
    return spC;
}

void fn_8007AD7C(u8 *arg0, s32 arg1, s16 arg2) {
    s16 var_r29;
    s16 var_r5;
    u8 *var_r31;

    if (((u32) *arg0 != 0U) || (*arg0 = fn_8007C79C(0), (((u32) *arg0 == 0U) == 0))) {
        var_r31 = lbl_800F543C + 1;
        var_r29 = 1;
loop_11:
        if (var_r29 < 0x20) {
            var_r5 = var_r29;
            if (arg2 & (1 << var_r5)) {
                if (var_r5 < 8) {

                } else if (var_r5 < 0x20) {
                    var_r5 += 0x78;
                } else {
                    var_r5 = 0;
                }
                fn_8007AE44((u8 **)(arg0), (u8 *)(arg1), (s8)(var_r5), (s8)(*var_r31), (s32)(0));
            }
            var_r31 += 1;
            var_r29 += 1;
            goto loop_11;
        }
    }
}

void fn_8007AE44(u8 **arg0, u8 *arg1, s8 arg2, s8 arg3, s32 arg4) {
    s16 var_r0;
    s16 var_r30;
    s32 temp_cr0_gt;
    u8 * var_r27;
    u8 *temp_r0;
    u8 *temp_r27;
    u8 *temp_r3;
    u8 *var_r31;

    var_r30 = arg3 - 2;
    temp_r0 = *arg0;
    if (temp_r0 != NULL) {
        var_r31 = temp_r0;
        goto block_4;
    }
    var_r31 = (u8 *) (fn_8007C79C(0));
    if (var_r31 != NULL) {
        *arg0 = var_r31;
block_4:
        temp_r27 = (u8 *) (FIELD(var_r31, s32 *, 0) + FIELD(var_r31, u16 *, 4));
        FIELD(temp_r27, s8 *, 0) = arg2;
        FIELD(temp_r27, s8 *, 1) = arg3;
        var_r27 = temp_r27 + 2;
        switch (arg2) {                             /* irregular */
        case 0x1:
            fn_8007D5F0(var_r27, FIELD(arg1, s32 *, 4));
            var_r27 = fn_8007D5F0(FIELD(arg1, s8 **, 8));
            var_r30 -= 8;
            break;
        case 0x2:
            if ((s16) FIELD(arg1, s16 *, 0xC) == 0x2D) {
                temp_r3 = fn_8007D5DC(var_r27);
                var_r27 = temp_r3 + 1 + 1;
                FIELD(temp_r3, s8 *, 0) = (s8) (FIELD(arg1, s16 *, 0xE) - 1);
                var_r30 -= 4;
                FIELD(temp_r3, u8 *, 1) = (u8) FIELD(arg1, u8 *, 0x10);
            }
            break;
        case 0x3:
            var_r27 = fn_8007D5F0(var_r27, FIELD(arg1, s32 *, 4));
            var_r30 -= 4;
            break;
        case 0x81:
            var_r27 = fn_8007D5F0(var_r27, FIELD(arg1, s32 *, 0x14));
            var_r30 -= 4;
            break;
        case 0x83:
            var_r27 = fn_8007D5F0(var_r27, FIELD(arg1, s32 *, 0x18));
            var_r30 -= 4;
            break;
        }
loop_24:
        temp_cr0_gt = var_r30 > 0;
        var_r30 -= 1;
        if (temp_cr0_gt != 0) {
            if (fn_8007C680(arg4, &lbl_804D8B84, 1) != 1) {
                var_r0 = -1;
            } else {
                var_r0 = (s16) lbl_804D8B84;
            }
            *var_r27 = (s8) var_r0;
            var_r27 += 1;
            goto loop_24;
        }
        FIELD(var_r31, u16 *, 4) = (u16) (FIELD(var_r31, u16 *, 4) + arg3);
    }
}

s32 fn_8007AFE8(u8 *arg0) {
    u8 *temp_r30;

    temp_r30 = FIELD(arg0, u8 **, 0xC);
    FIELD(arg0, s16 *, 8) = 0;
loop_6:
    if ((u8) FIELD(arg0, u8 *, 0) == 5) {
        FIELD(arg0, s16 *, 8) = 0;
        return 0;
    }
    if ((fn_8007614C() != 0) || ((s16) FIELD(arg0, s16 *, 8) != 0) || ((u8) *temp_r30 == 4)) {
        fn_800782AC(arg0);
        FIELD(arg0, s16 *, 8) = 0;
        return -1;
    }
    fn_80074188(lbl_804A1FE8);
    fn_800743CC(0x64);
    fn_8007FB00();
    fn_800741A8(lbl_804A1FE8);
    goto loop_6;
}

void fn_8007B0A8(u8 *arg0) {
    u8 *temp_r8;
    u8 *temp_r9;

    FIELD(lbl_804A0BE8, void **, 0) = (void *)lbl_804D9F30;
    FIELD(lbl_804A0BE8, s16 *, 4) = 0xC021;
    FIELD(lbl_804A0BE8, s16 *, 6) = 0xFFE;
    FIELD(lbl_804A0BE8, s8 *, 8) = 0;
    FIELD(lbl_804A0BE8, s8 *, 9) = 0x14;
    FIELD(lbl_804A0BE8, s8 *, 0xA) = 0xA;
    FIELD(lbl_804A0BE8, s8 *, 0xB) = 3;
    FIELD(lbl_804A0BE8, s32 *, 0xC) = 0x3E8;
    FIELD(lbl_804A0BE8, void **, 0x10) = (void *)fn_8007B494;
    FIELD(lbl_804A0BE8, void **, 0x14) = (void *)fn_8007B6C4;
    FIELD(lbl_804A0BE8, void **, 0x18) = (void *)fn_8007B6B4;
    FIELD(lbl_804A0BE8, void **, 0x1C) = (void *)fn_8007B498;
    FIELD(lbl_804A0BE8, void **, 0x20) = (void *)fn_8007B640;
    FIELD(lbl_804A0BE8, void **, 0x24) = (void *)fn_8007B690;
    FIELD(lbl_804A0BE8, void **, 0x28) = (void *)fn_8007C1E0;
    temp_r8 = arg0 + 4;
    FIELD(lbl_804A0BE8, void **, 0x2C) = (void *)fn_8007BBBC;
    temp_r9 = lbl_804A0BE8 + 0x3C;
    FIELD(lbl_804A0BE8, void **, 0x30) = (void *)fn_8007BA38;
    FIELD(lbl_804A0BE8, void **, 0x34) = (void *)fn_8007B8C4;
    FIELD(lbl_804A0BE8, void **, 0x38) = (void *)fn_8007B768;
    FIELD(arg0, u8 **, 0x10) = arg0;
    FIELD(temp_r8, void **, 0x2C) = (void *)lbl_804A0BE8;
    FIELD(temp_r8, u8 **, 0x30) = temp_r9;
    FIELD(temp_r9, s32 *, 4) = (s32) FIELD(lbl_800F5450, s32 *, 0);
    FIELD(temp_r9, s32 *, 8) = (s32) FIELD(lbl_800F5450, s32 *, 4);
    FIELD(temp_r9, s32 *, 0xC) = (s32) FIELD(lbl_800F5450, s32 *, 8);
    FIELD(temp_r9, s32 *, 0x10) = (s32) FIELD(lbl_800F5450, s32 *, 0xC);
    FIELD(temp_r9, s32 *, 0x14) = (s32) FIELD(lbl_800F5450, s32 *, 0x10);
    FIELD(temp_r9, s32 *, 0x18) = (s32) FIELD(lbl_800F5450, s32 *, 0x14);
    FIELD(lbl_804A0BE8, s16 *, 0x3C) = 0x1AE;
    FIELD(temp_r9, s32 *, 0x38) = (s32) FIELD(lbl_800F5450, s32 *, 0);
    FIELD(temp_r9, s32 *, 0x3C) = (s32) FIELD(lbl_800F5450, s32 *, 4);
    FIELD(temp_r9, s32 *, 0x40) = (s32) FIELD(lbl_800F5450, s32 *, 8);
    FIELD(temp_r9, s32 *, 0x44) = (s32) FIELD(lbl_800F5450, s32 *, 0xC);
    FIELD(temp_r9, s32 *, 0x48) = (s32) FIELD(lbl_800F5450, s32 *, 0x10);
    FIELD(temp_r9, s32 *, 0x4C) = (s32) FIELD(lbl_800F5450, s32 *, 0x14);
    FIELD(temp_r9, s32 *, 0x50) = (s32) FIELD(lbl_800F5450, s32 *, 0);
    FIELD(temp_r9, s32 *, 0x54) = (s32) FIELD(lbl_800F5450, s32 *, 4);
    FIELD(temp_r9, s32 *, 0x58) = (s32) FIELD(lbl_800F5450, s32 *, 8);
    FIELD(temp_r9, s32 *, 0x5C) = (s32) FIELD(lbl_800F5450, s32 *, 0xC);
    FIELD(temp_r9, s32 *, 0x60) = (s32) FIELD(lbl_800F5450, s32 *, 0x10);
    FIELD(temp_r9, s32 *, 0x64) = (s32) FIELD(lbl_800F5450, s32 *, 0x14);
    FIELD(temp_r9, s16 *, 0x34) = 0x1AE;
    fn_800781F4(temp_r8, FIELD(lbl_800F5450, s32 *, 0x10), 0x1AE, fn_8007B8C4, lbl_800F5450, temp_r8, temp_r9, lbl_800F5450);
}

s32 fn_8007B250(u8 *arg0, u8 *arg1) {
    u16 temp_r4;
    u16 temp_r4_2;
    u32 temp_r3_2;
    u32 temp_r4_3;
    u8 *temp_r3;
    u8 *temp_r3_3;

    fn_80079160();
    fn_80077B3C(arg0);
    *FIELD(arg0, u8 **, 0xC) = 1;
    if ((u8) *FIELD(arg0, u8 **, 0xC) >= 1U) {
        temp_r4 = FIELD(arg1, u16 *, 0xC);
        temp_r3 = FIELD(arg0, u8 **, 0x30);
        if (((s16) temp_r4 >= 0x80) && ((s16) temp_r4 <= 0x1000)) {
            FIELD(temp_r3, s16 *, 4) = (s16) (FIELD(temp_r3, s16 *, 4) | 2);
            FIELD(temp_r3, u16 *, 6) = temp_r4;
        }
        FIELD(temp_r3, s32 *, 8) = (s32) FIELD(arg1, s32 *, 0);
        if ((u32) (FIELD(temp_r3, s32 *, 8) + 0x10000) != -1U) {
            FIELD(temp_r3, s16 *, 4) = (s16) (FIELD(temp_r3, s16 *, 4) | 4);
            FIELD(temp_r3, s16 *, 0) = (s16) (FIELD(temp_r3, s16 *, 0) | 4);
        } else {
            FIELD(temp_r3, s16 *, 4) = (s16) (FIELD(temp_r3, s16 *, 4) & 0xFFFFFFFB);
            FIELD(temp_r3, s16 *, 0) = (s16) (FIELD(temp_r3, s16 *, 0) & 0xFFFFFFFB);
        }
        temp_r4_2 = FIELD(arg1, u16 *, 6);
        if ((temp_r4_2 & 0x80) || (temp_r4_2 == 4)) {
            fn_8007C45C(temp_r3 + 0x34, temp_r4_2 & 0x7F);
            if (lbl_804D8B68 & 2) {
                fn_8007C45C(temp_r3, FIELD(arg1, u16 *, 6) & 0x7F);
            }
        } else {
            fn_8007C45C(temp_r3 + 0x34);
            fn_8007C45C(temp_r3, (s16) FIELD(arg1, u16 *, 6));
        }
        temp_r3_2 = FIELD(arg1, u32 *, 8);
        if (temp_r3_2 != 0U) {
            FIELD(temp_r3, s16 *, 4) = (s16) (FIELD(temp_r3, s16 *, 4) | 0x20);
        } else {
            FIELD(temp_r3, s16 *, 4) = (s16) (FIELD(temp_r3, s16 *, 4) & 0xFFFFFFDF);
        }
        FIELD(temp_r3, u32 *, 0x10) = temp_r3_2;
        if ((s16) FIELD(arg1, s16 *, 0xE) == 0) {
            FIELD(temp_r3, s16 *, 0) = (s16) (FIELD(temp_r3, s16 *, 0) | 0x80);
        } else {
            FIELD(temp_r3, s16 *, 0) = (s16) (FIELD(temp_r3, s16 *, 0) & 0xFFFFFF7F);
        }
        if ((s16) FIELD(arg1, s16 *, 4) == 0) {
            FIELD(temp_r3, s16 *, 0) = (s16) (FIELD(temp_r3, s16 *, 0) | 0x100);
        } else {
            FIELD(temp_r3, s16 *, 0) = (s16) (FIELD(temp_r3, s16 *, 0) & 0xFFFFFEFF);
        }
        temp_r4_3 = FIELD(arg1, u32 *, 8);
        temp_r3_3 = temp_r3 + 0x34;
        if (temp_r4_3 != 0U) {
            FIELD(temp_r3_3, s16 *, 4) = (s16) (FIELD(temp_r3_3, s16 *, 4) | 0x20);
        } else {
            FIELD(temp_r3_3, s16 *, 4) = (s16) (FIELD(temp_r3_3, s16 *, 4) & 0xFFFFFFDF);
        }
        FIELD(temp_r3_3, u32 *, 0x10) = temp_r4_3;
        if ((s16) FIELD(arg1, s16 *, 0xE) == 0) {
            FIELD(temp_r3, s16 *, 0x34) = (s16) (FIELD(temp_r3, s16 *, 0x34) | 0x80);
        } else {
            FIELD(temp_r3, s16 *, 0x34) = (s16) (FIELD(temp_r3, s16 *, 0x34) & 0xFFFFFF7F);
        }
        if ((s16) FIELD(arg1, s16 *, 4) == 0) {
            FIELD(temp_r3, s16 *, 0x34) = (s16) (FIELD(temp_r3, s16 *, 0x34) | 0x100);
        } else {
            FIELD(temp_r3, s16 *, 0x34) = (s16) (FIELD(temp_r3, s16 *, 0x34) & 0xFFFFFEFF);
        }
        fn_800784B8(arg0);
    }
    return 0;
}

void fn_8007B494(void) {

}

void fn_8007B498(u8 *arg0) {
    s32 spC;
    s8 *temp_r30;
    s8 *temp_r4;
    u16 temp_r4_2;
    u16 temp_r4_3;
    u8 *temp_r31;

    temp_r31 = FIELD(arg0, u8 **, 0x30);
    *FIELD(arg0, s8 **, 0xC) = 2;
    temp_r4 = FIELD(arg0, s8 **, 0xC);
    FIELD(temp_r4, u8 *, 2) = (u8) (FIELD(temp_r4, u8 *, 2) & 0xFFFFFFCF);
    FIELD(FIELD(arg0, s8 **, 0xC), s32 *, 0x10C) = 0;
    if (FIELD(temp_r31, s16 *, 0x1C) & 8) {
        temp_r4_2 = FIELD(temp_r31, u16 *, 0x24);
        switch ((s32) temp_r4_2) {                  /* switch 1; irregular */
        case 0xC023:                                /* switch 1 */
            fn_8007D8DC(FIELD(arg0, s8 **, 0xC));
            break;
        case 0xC223:                                /* switch 1 */
            fn_80076E88(FIELD(arg0, s8 **, 0xC));
            fn_80076E60(FIELD(arg0, s8 **, 0xC));
            break;
        }
    }
    if (FIELD(temp_r31, s16 *, 0x50) & 8) {
        temp_r4_3 = FIELD(temp_r31, u16 *, 0x58);
        switch ((s32) temp_r4_3) {                  /* switch 2; irregular */
        case 0xC023:                                /* switch 2 */
            fn_8007D8B4(FIELD(arg0, s8 **, 0xC));
            break;
        case 0xC223:                                /* switch 2 */
            fn_80076E60(FIELD(arg0, s8 **, 0xC));
            fn_80076E88(FIELD(arg0, s8 **, 0xC));
            break;
        }
    }
    temp_r30 = FIELD(arg0, s8 **, 0xC);
    if (!(FIELD(temp_r30, u8 *, 2) & 0x30)) {
        FIELD(temp_r30, s8 *, 0) = 3;
        fn_80073DF8(&spC);
        FIELD(temp_r30, s32 *, 0x108) = (s32) (s16) (spC / 1000);
        fn_800784B8(temp_r30 + 0x6C);
    }
}

void fn_8007B5D8(u8 *arg0) {
    s32 spC;

    if (!(FIELD(arg0, u8 *, 2) & 0x30)) {
        FIELD(arg0, s8 *, 0) = 3;
        fn_80073DF8(&spC);
        FIELD(arg0, s32 *, 0x108) = (s32) (s16) (spC / 1000);
        fn_800784B8(arg0 + 0x6C);
    }
}

void fn_8007B640(u8 *arg0) {
    s8 *temp_r31;

    temp_r31 = FIELD(arg0, s8 **, 0xC);
    *temp_r31 = 4;
    fn_800783BC(temp_r31 + 0x6C);
    fn_800783BC(temp_r31 + 0xD4);
    fn_8007DB38(temp_r31 + 0x38);
    fn_80077188(temp_r31 + 0xA0);
}

void fn_8007B690(void) {
    fn_80080BD4(0x81);
}

void fn_8007B6B4(u8 *arg0) {
    *FIELD(arg0, s8 **, 0xC) = 1;
}

void fn_8007B6C4(u8 *arg0) {
    s32 spC;
    u8 *temp_r31;

    temp_r31 = FIELD(arg0, u8 **, 0x30);
    if (FIELD(temp_r31, s16 *, 4) & 0x20) {
        fn_80073DF8(&spC);
        FIELD(temp_r31, s32 *, 0x10) = (s32) (FIELD(temp_r31, s32 *, 0x10) + spC);
    }
    FIELD(temp_r31, s32 *, 0x1C) = (s32) FIELD(temp_r31, s16 *, 4);
    FIELD(temp_r31, s32 *, 0x20) = (s32) FIELD(temp_r31, s32 *, 8);
    FIELD(temp_r31, s32 *, 0x24) = (s32) FIELD(temp_r31, s32 *, 0xC);
    FIELD(temp_r31, s32 *, 0x28) = (s32) FIELD(temp_r31, s32 *, 0x10);
    FIELD(temp_r31, s32 *, 0x2C) = (s32) FIELD(temp_r31, s32 *, 0x14);
    FIELD(temp_r31, s32 *, 0x30) = (s32) FIELD(temp_r31, s32 *, 0x18);
    FIELD(temp_r31, s16 *, 0) = (s16) (FIELD(temp_r31, s16 *, 0) | FIELD(temp_r31, s16 *, 4));
    FIELD(temp_r31, s16 *, 0x50) = 0;
    FIELD(temp_r31, s16 *, 0x34) = (s16) (FIELD(temp_r31, s16 *, 0x34) | FIELD(temp_r31, s16 *, 0x38));
}
