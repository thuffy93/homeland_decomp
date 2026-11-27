/* AVE-TCP: unk_8007B768 (m2c draft; see docs/avetcp.md). Names are placeholders.
 * NONMATCHING: m2c draft. */
#include "avetcp/avetcp.h"

/* still largely m2c output: fields are reached by offset */
#define FIELD(expr, type_ptr, offset) (((type_ptr)(expr))[(offset) / sizeof(*(type_ptr)0)])
#define FIELD_B(expr, type_ptr, offset) (*(type_ptr)((s8*)(expr) + (offset)))

extern s16 lbl_804D8B50;
extern u8 lbl_800F5468[];
extern u8 lbl_800F5478[];
extern u8 lbl_804A0C90[];
extern u8 lbl_804D8B88;
extern u8 lbl_804D8B8C;

s32 fn_800722BC();
s32 fn_800722C0();
s32 fn_80073DF8();
s32 fn_80074940();
s32 fn_8007922C();
s16 fn_800793B0();

s32 fn_8007B768(u8 *arg0, u8 *arg1, s32 arg2);
s32 fn_8007B8C4(u8 *arg0, u8 *arg1, s32 arg2);
s32 fn_8007BA38(u8 *arg0, u8 *arg1, u32 arg2);
s16 fn_8007BBBC(u8 *arg0, u8 *arg1, s32 arg2);
s32 fn_8007BDA8(s32 arg0, u8 *arg1, u8 *arg2, u8 *arg3, s16 arg4);
u32 fn_8007C1E0(u8 *arg0);
void fn_8007C28C(u8 **arg0, u8 *arg1, u8 arg2, u8 arg3, s32 arg4);
s32 fn_8007C45C(u8 *arg0, s16 arg1);
void fn_8007C51C(void);
s32 fn_8007C544(void);
s16 fn_8007C570(u8 *arg0, s32 arg1, u16 arg2);
s32 *fn_8007C5D4(s32 arg0, u16 arg1);
u8 *fn_8007C640(u8 *arg0, s16 arg1);
s32 fn_8007C680(u8 **arg0, u8 *arg1, u16 arg2);
void fn_8007C760(u8 **arg0, u16 arg1);
u16 fn_8007C794(u8 *arg0);
u8 *fn_8007C79C(u16 arg0);
void fn_8007C7E0(u8 *arg0, u8 *arg1);
void fn_8007C96C(u8 *arg0, s32 arg1, u32 arg2);
void fn_8007CA5C(u8 *arg0);
void fn_8007CA9C(u8 *arg0, s32 arg1);
s32 fn_8007D590(u8 *p);
s32 fn_8007D5B0(u8 *p);
u8 *fn_8007D5DC(u8 *p, u16 v);
u8 *fn_8007D5F0(u8 *p, u32 v);

s32 fn_8007B768(u8 *arg0, u8 *arg1, s32 arg2) {
    u8 sp14[0x4];
    s32 sp10;
    s16 var_r0;
    s16 var_r29;
    s16 var_r29_2;
    s16 var_r30;
    s32 temp_cr0_gt;
    u8 *temp_r31;

    var_r29 = 0;
    sp10 = arg2;
    temp_r31 = FIELD_B(arg0, u8 **, 0x30);
    var_r30 = FIELD_B(arg1, s16 *, 2);
    if ((u8) FIELD_B(arg1, u8 *, 1) != (u8) FIELD_B(arg0, u8 *, 1)) {
        return -1;
    }
loop_20:
    if ((var_r30 <= 0) || (fn_800793B0(sp14, &sp10) == -1)) {
        return 0;
    }
    var_r30 -= (*(u8 *)(sp14 + 0x1));
    if (var_r30 < 0) {
        return -1;
    }
    if (((*(u8 *)sp14) <= 8U) && (((s32) (*(u8 *)sp14) < var_r29) || !(FIELD_B(temp_r31, s16 *, 0x1C) & (1 << (*(u8 *)sp14))))) {
        return -1;
    }
    var_r29_2 = (*(u8 *)(sp14 + 0x1)) - 2;
loop_15:
    temp_cr0_gt = var_r29_2 > 0;
    var_r29_2 -= 1;
    if (temp_cr0_gt == 0) {
        var_r29 = (s16) (*(u8 *)sp14);
        if (((u32) var_r29 <= 8U) && (((u32) var_r29 != 3U) || !(FIELD_B(temp_r31, s16 *, 0x1C) & (1 << var_r29)))) {
            FIELD_B(temp_r31, s16 *, 0x1C) = (s16) (FIELD_B(temp_r31, s16 *, 0x1C) & ~(1 << (*(u8 *)sp14)));
        }
        goto loop_20;
    }
    if (fn_8007C680((u8 **)((u8*)&sp10), (u8 *)(&lbl_804D8B8C), (u16)(1)) != 1) {
        var_r0 = -1;
    } else {
        var_r0 = (s16) lbl_804D8B8C;
    }
    if (var_r0 == -1) {
        return -1;
    }
    goto loop_15;
}

s32 fn_8007B8C4(u8 *arg0, u8 *arg1, s32 arg2) {
    u8 sp14[0x4];
    s32 sp10;
    s16 temp_r3_2;
    s16 temp_r3_3;
    s16 var_r28;
    s16 var_r29;
    s32 temp_r4;
    u8 *temp_r30;
    u8 *temp_r31;
    u8 *temp_r3;

    var_r28 = 0;
    sp10 = arg2;
    temp_r3 = FIELD_B(arg0, u8 **, 0x30);
    var_r29 = FIELD_B(arg1, s16 *, 2);
    temp_r31 = temp_r3;
    temp_r30 = temp_r3;
    if ((u8) FIELD_B(arg1, u8 *, 1) != (u8) FIELD_B(arg0, u8 *, 1)) {
        return -1;
    }
loop_19:
    if ((var_r29 <= 0) || (fn_800793B0(sp14, &sp10) == -1)) {
        return 0;
    }
    var_r29 -= (*(u8 *)(sp14 + 0x1));
    if (var_r29 < 0) {
        return -1;
    }
    if ((*(u8 *)sp14) <= 8U) {
        if (((s32) (*(u8 *)sp14) < var_r28) || !(FIELD_B(temp_r31, s16 *, 0x1C) & (1 << (*(u8 *)sp14)))) {
            temp_r3_2 = FIELD_B(temp_r31, s16 *, 0x1C);
            temp_r4 = 1 << (*(u8 *)sp14);
            if (temp_r3_2 & temp_r4) {
                return -1;
            }
            FIELD_B(temp_r31, s16 *, 0x1C) = (s16) (temp_r3_2 | temp_r4);
            var_r28 = 9;
            goto block_12;
        }
        var_r28 = (s16) (*(u8 *)sp14);
        goto block_12;
    }
block_12:
    temp_r3_3 = fn_8007BDA8((s32)((u8*)&sp10), (u8 *)(temp_r31), (u8 *)(temp_r30), (u8 *)((u8*)sp14), (s16)(0));
    if (temp_r3_3 == -1) {
        return -1;
    }
    if ((temp_r3_3 == 4) && ((*(u8 *)sp14) <= 8U) && (((*(u8 *)sp14) != 3) || !(FIELD_B(temp_r31, s16 *, 0x1C) & (1 << (*(u8 *)sp14))))) {
        FIELD_B(temp_r31, s16 *, 0x1C) = (s16) (FIELD_B(temp_r31, s16 *, 0x1C) & ~(1 << (*(u8 *)sp14)));
    }
    goto loop_19;
}

s32 fn_8007BA38(u8 *arg0, u8 *arg1, u32 arg2) {
    u8 * sp1C;
    u8 * sp18;
    u32 sp10;
    s16 temp_r25;
    s16 var_r0;
    s16 var_r0_2;
    s16 var_r27;
    s16 var_r31;
    u8 * var_r29;
    u8 *var_r26;
    u8 *temp_r28;

    var_r31 = 0;
    sp10 = arg2;
    if ((u8) FIELD(arg1, u8 *, 1) != (u8) FIELD(arg0, u8 *, 1)) {
        return -1;
    }
    temp_r28 = FIELD(arg0, u8 **, 0x30);
    var_r29 = 0U;
    sp18 = 0U;
    sp18 = fn_8007C79C((u16)(0));
    if (sp18 == 0U) {

    } else {
        temp_r25 = FIELD(temp_r28, s16 *, 0x1C);
        var_r27 = 1;
        var_r26 = lbl_800F5468 + 1;
loop_8:
        if (var_r27 <= 8) {
            if (temp_r25 & (1 << var_r27)) {
                fn_8007C28C((u8 **)((u8*)&sp18), (u8 *)(temp_r28 + 0x1C), (u8) var_r27, (u8)(*var_r26), (s32)(0));
            }
            var_r26 += 1;
            var_r27 += 1;
            goto loop_8;
        }
        var_r29 = sp18;
    }
    sp1C = var_r29;
    if ((s16) FIELD(arg1, s16 *, 2) != (s32) fn_8007C794((u8 *)(sp1C))) {
        var_r31 = 1;
    } else {
loop_18:
        if (fn_8007C680((u8 **)((u8*)&sp1C), (u8 *)(&lbl_804D8B8C), (u16)(1)) != 1) {
            var_r0 = -1;
        } else {
            var_r0 = (s16) lbl_804D8B8C;
        }
        if (var_r0 != -1) {
            if (fn_8007C680((u8 **)((u8*)&sp10), (u8 *)(&lbl_804D8B8C), (u16)(1)) != 1) {
                var_r0_2 = -1;
            } else {
                var_r0_2 = (s16) lbl_804D8B8C;
            }
            if ((var_r0_2 == -1) || (var_r0_2 != var_r0)) {
                var_r31 = 1;
            } else {
                goto loop_18;
            }
        }
    }
    if (var_r31 != 0) {
        return -1;
    }
    return 0;
}

s16 fn_8007BBBC(u8 *arg0, u8 *arg1, s32 arg2) {
    u8 * sp18;
    u8 sp14[0x4];
    s32 sp10;
    s16 temp_r24;
    s16 temp_r3;
    s16 var_r26;
    s16 var_r29;
    s16 var_r30;
    u8 *var_r25;
    u8 *temp_r31;

    var_r29 = 2;
    sp10 = arg2;
    temp_r31 = FIELD(arg0, u8 **, 0x30);
    var_r30 = FIELD(arg1, s16 *, 2);
    sp18 = 0;
    FIELD(temp_r31, s16 *, 0x50) = 0;
    sp18 = fn_8007C79C((u16)(1));
    if ((u8) FIELD(temp_r31, u8 *, 0x4D) != 0) {
        FIELD(temp_r31, s16 *, 0x58) = 0;
        FIELD(temp_r31, s16 *, 0x50) = (s16) (FIELD(temp_r31, s16 *, 0x50) | 8);
    }
loop_13:
    if ((var_r30 <= 0) || (fn_800793B0(sp14, &sp10) == -1)) {
        if (var_r29 == 3) {
            if ((u8) FIELD(arg0, u8 *, 6) != 0) {
                var_r26 = 1;
                var_r25 = lbl_800F5468 + 1;
                temp_r24 = FIELD(temp_r31, s16 *, 0x38) & ~FIELD(temp_r31, s16 *, 0x50);
loop_21:
                if (var_r26 <= 8) {
                    if (temp_r24 & (1 << var_r26)) {
                        fn_8007C28C((u8 **)((u8*)&sp18), (u8 *)(temp_r31 + 0x50), (u8) var_r26, (u8)(*var_r25), (s32)(NULL));
                    }
                    var_r25 += 1;
                    var_r26 += 1;
                    goto loop_21;
                }
                FIELD(arg0, u8 *, 6) = (u8) (FIELD(arg0, u8 *, 6) - 1);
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
    temp_r3 = fn_8007BDA8((s32)((u8*)&sp10), (u8 *)(temp_r31), (u8 *)(temp_r31 + 0x34), (u8 *)((u8*)sp14), (s16)(1));
    if (temp_r3 == -1) {
        return -1;
    }
    if (temp_r3 >= var_r29) {
        if (temp_r3 > var_r29) {
            sp18 = 0;
            var_r29 = temp_r3;
        }
        if ((temp_r3 != 4) && ((*(u8 *)sp14) <= 8U)) {
            FIELD(temp_r31, s16 *, 0x50) = (s16) (FIELD(temp_r31, s16 *, 0x50) | (1 << (*(u8 *)sp14)));
        }
        fn_8007C28C((u8 **) &sp18, temp_r31 + 0x50, (*(u8 *)sp14), (*(u8 *)(sp14 + 0x1)), (s32) &sp10);
    }
    goto loop_13;
}

s32 fn_8007BDA8(s32 arg0, u8 *arg1, u8 *arg2, u8 *arg3, s16 arg4) {
    s32 sp1C;
    s16 temp_r0_2;
    s16 temp_r3;
    s16 var_r0_2;
    s16 var_r0_4;
    s16 var_r0_5;
    s16 var_r31;
    s32 temp_cr0_gt;
    s32 var_r30;
    u16 temp_r0_4;
    u16 temp_r3_3;
    u16 temp_r4_2;
    u16 var_r0;
    u16 var_r0_3;
    u32 temp_r0_3;
    u32 temp_r3_2;
    u32 var_r3;
    u32 var_r3_2;
    u8 temp_r0;
    u8 temp_r4;

    var_r30 = 2;
    temp_r0 = FIELD(arg3, u8 *, 0);
    var_r31 = FIELD(arg3, u8 *, 1) - 2;
    switch (temp_r0) {
    case 1:
        if (fn_8007C680((u8 **)(arg0), (u8 *)(&lbl_804D8B88), (u16)(2)) != 2) {
            var_r0 = -1U;
        } else {
            var_r0 = fn_8007D590(&lbl_804D8B88);
        }
        FIELD(arg2, s16 *, 0x1E) = (s16) var_r0;
        var_r31 -= 2;
        temp_r0_2 = FIELD(arg2, s16 *, 0x1E);
        if (temp_r0_2 < 0x80) {
            FIELD(arg2, s16 *, 0x1E) = 0x80;
            var_r30 = 3;
        } else if (temp_r0_2 > 0x1000) {
            FIELD(arg2, s16 *, 0x1E) = 0x1000;
            var_r30 = 3;
        }
        if ((arg4 != 0) && (FIELD(arg2, s16 *, 4) & 2)) {
            temp_r3 = FIELD(arg2, s16 *, 6);
            if ((s16) FIELD(arg2, s16 *, 0x1E) > temp_r3) {
                FIELD(arg2, s16 *, 0x1E) = temp_r3;
                var_r30 = 3;
            }
        }
block_61:
        temp_r4 = FIELD(arg3, u8 *, 0);
        if ((temp_r4 > 8U) || !(FIELD(arg2, s16 *, 0) & (1 << temp_r4))) {
            var_r30 = 4;
        }
        if (var_r31 < 0) {
            return -1;
        }
        if ((arg4 == 0) && (var_r31 > 0)) {
loop_74:
            temp_cr0_gt = var_r31 > 0;
            var_r31 -= 1;
            if (temp_cr0_gt == 0) {
                goto block_75;
            }
            if (fn_8007C680((u8 **)(arg0), (u8 *)(&lbl_804D8B8C), (u16)(1)) != 1) {
                var_r0_2 = -1;
            } else {
                var_r0_2 = (s16) lbl_804D8B8C;
            }
            if (var_r0_2 == -1) {
                return -1;
            }
            goto loop_74;
        }
block_75:
        return var_r30;
    case 2:
        if (fn_8007C680((u8 **)(arg0), (u8 *)(&lbl_804D8B88), (u16)(4)) != 4) {
            var_r3 = 0;
        } else {
            var_r3 = fn_8007D5B0(&lbl_804D8B88);
        }
        FIELD(arg2, u32 *, 0x20) = var_r3;
        var_r31 -= 4;
        if ((s16) lbl_804D8B50 != 0) {
            var_r30 = 4;
        } else if ((arg4 == 0) || (FIELD(arg2, s16 *, 4) & 4)) {
            temp_r3_2 = FIELD(arg2, u32 *, 0x20);
            temp_r0_3 = temp_r3_2 | FIELD(arg2, s32 *, 8);
            if (temp_r3_2 != temp_r0_3) {
                FIELD(arg2, u32 *, 0x20) = temp_r0_3;
                var_r30 = 3;
            }
        }
        goto block_61;
    case 3:
        if (fn_8007C680((u8 **)(arg0), (u8 *)(&lbl_804D8B88), (u16)(2)) != 2) {
            var_r0_3 = -1U;
        } else {
            var_r0_3 = fn_8007D590(&lbl_804D8B88);
        }
        FIELD(arg2, u16 *, 0x24) = var_r0_3;
        var_r31 -= 2;
        if ((u16) FIELD(arg2, u16 *, 0x24) == -0x3DDDU) {
            if (fn_8007C680((u8 **)(arg0), (u8 *)(&lbl_804D8B8C), (u16)(1)) != 1) {
                var_r0_4 = -1;
            } else {
                var_r0_4 = (s16) lbl_804D8B8C;
            }
            FIELD(arg2, s8 *, 0x30) = (s8) var_r0_4;
            var_r31 -= 1;
        }
        if ((u8) FIELD(arg2, u8 *, 0x19) != 0) {
            temp_r3_3 = FIELD(arg2, u16 *, 0x24);
            if ((temp_r3_3 == -0x3FDDU) || ((temp_r3_3 == -0x3DDDU) && ((s32) (u8) FIELD(arg2, s8 *, 0x30) == 5))) {
                FIELD(arg2, u16 *, 0xC) = temp_r3_3;
                FIELD(arg2, u8 *, 0x18) = (u8) FIELD(arg2, s8 *, 0x30);
                goto block_61;
            }
            FIELD(arg2, u16 *, 0x24) = 0xC023U;
            FIELD(arg2, s8 *, 0x30) = 0;
            var_r30 = 3;
            FIELD(arg3, u8 *, 1) = 4U;
loop_41:
            if (var_r31 <= 0) {
                goto block_61;
            }
            var_r31 -= 1;
            if (fn_8007C680((u8 **)(arg0), (u8 *)(&lbl_804D8B8C), (u16)(1)) != 1) {
                var_r0_5 = -1;
            } else {
                var_r0_5 = (s16) lbl_804D8B8C;
            }
            if (var_r0_5 == -1) {
                return -1;
            }
            goto loop_41;
        }
        temp_r0_4 = FIELD(arg2, u16 *, 0x24);
        temp_r4_2 = FIELD(arg2, u16 *, 0xC);
        if ((temp_r0_4 != temp_r4_2) || ((temp_r0_4 == -0x3DDDU) && ((s8) (u8) FIELD(arg2, s8 *, 0x30) != (s8) FIELD(arg2, u8 *, 0x18)))) {
            FIELD(arg2, u16 *, 0x24) = temp_r4_2;
            var_r30 = 3;
            FIELD(arg2, s8 *, 0x30) = (s8) FIELD(arg2, u8 *, 0x18);
        }
        goto block_61;
    case 5:
        if (fn_8007C680((u8 **)(arg0), (u8 *)(&lbl_804D8B88), (u16)(4)) != 4) {
            var_r3_2 = 0;
        } else {
            var_r3_2 = fn_8007D5B0(&lbl_804D8B88);
        }
        FIELD(arg2, u32 *, 0x28) = var_r3_2;
        var_r31 -= 4;
        if (((u32) FIELD(arg2, u32 *, 0x28) == 0) || ((u32) FIELD(arg1, u32 *, 0x5C) == (u32) FIELD(arg1, u32 *, 0x28))) {
            fn_80073DF8(&sp1C);
            var_r30 = 3;
            FIELD(arg2, u32 *, 0x28) = (u32) (FIELD(arg2, u32 *, 0x28) + sp1C);
        }
        goto block_61;
    case 7:
        if (!(FIELD(arg2, s16 *, 0) & 0x80)) {
            var_r30 = 4;
        }
        goto block_61;
    case 8:
        if ((s16) lbl_804D8B50 != 0) {
            var_r30 = 4;
        } else if (!(FIELD(arg2, s16 *, 0) & 0x100)) {
            var_r30 = 4;
        }
        goto block_61;
    case 0:
        var_r30 = 4;
        goto block_61;
    default:
        var_r30 = 4;
        goto block_61;
    }
}

u32 fn_8007C1E0(u8 *arg0) {
    u8 * sp10;
    s16 temp_r28;
    s16 var_r30;
    u8 *var_r29;
    u8 *temp_r27;

    temp_r27 = FIELD(arg0, u8 **, 0x30);
    sp10 = 0U;
    sp10 = fn_8007C79C((u16)(0));
    if (sp10 == 0U) {
        return 0U;
    }
    temp_r28 = FIELD(temp_r27, s16 *, 0x1C);
    var_r30 = 1;
    var_r29 = lbl_800F5468 + 1;
loop_6:
    if (var_r30 <= 8) {
        if (temp_r28 & (1 << var_r30)) {
            fn_8007C28C((u8 **)((u8*)&sp10), (u8 *)(temp_r27 + 0x1C), (u8) var_r30, (u8)(*var_r29), (s32)(0));
        }
        var_r29 += 1;
        var_r30 += 1;
        goto loop_6;
    }
    return (s32) sp10;
}

void fn_8007C28C(u8 **arg0, u8 *arg1, u8 arg2, u8 arg3, s32 arg4) {
    s16 var_r0;
    s16 var_r30;
    s32 temp_cr0_gt;
    u8 *var_r27;
    u8 var_r28;
    u8 *temp_r27;
    u8 *temp_r31;

    var_r28 = arg3;
    var_r30 = arg3 - 2;
    if (((void *) *arg0 != NULL) || (*arg0 = fn_8007C79C(1), (((void *) *arg0 == NULL) == 0))) {
        temp_r31 = *arg0;
        temp_r27 = (u8 *) (FIELD(temp_r31, s32 *, 0) + FIELD(temp_r31, u16 *, 4));
        FIELD(temp_r27, u8 *, 0) = arg2;
        FIELD(temp_r27, u8 *, 1) = var_r28;
        var_r27 = temp_r27 + 1 + 1;
        switch ((s32) arg2) {                       /* irregular */
        case 4:
            break;
        case 1:
            var_r27 = fn_8007D5DC(var_r27, FIELD(arg1, u16 *, 2));
            var_r30 -= 2;
            break;
        case 2:
            var_r27 = fn_8007D5F0(var_r27, FIELD(arg1, s32 *, 4));
            var_r30 -= 4;
            break;
        case 3:
            var_r27 = fn_8007D5DC(var_r27, FIELD(arg1, u16 *, 8));
            var_r30 -= 2;
            if ((u16) FIELD(arg1, u16 *, 8) == -0x3DDDU) {
                FIELD(temp_r27, u8 *, 1) = 5U;
                *var_r27 = FIELD(arg1, u8 *, 0x14);
                var_r27 += 1;
                if (var_r28 == 4) {
                    var_r28 += 1;
                }
                var_r30 = 0;
            }
            if ((u16) FIELD(arg1, u16 *, 8) == -0x3FDDU) {
                FIELD(temp_r27, u8 *, 1) = 4U;
                if (var_r28 == 5) {
                    var_r28 -= 1;
                }
                var_r30 = 0;
            }
            break;
        case 5:
            var_r27 = fn_8007D5F0(var_r27, FIELD(arg1, s32 *, 0xC));
            var_r30 -= 4;
            break;
        }
loop_26:
        temp_cr0_gt = var_r30 > 0;
        var_r30 -= 1;
        if (temp_cr0_gt != 0) {
            if (fn_8007C680((u8 **)(arg4), (u8 *)(&lbl_804D8B8C), (u16)(1)) != 1) {
                var_r0 = -1;
            } else {
                var_r0 = (s16) lbl_804D8B8C;
            }
            *var_r27 = (u8) var_r0;
            var_r27 += 1;
            goto loop_26;
        }
        FIELD(temp_r31, u16 *, 4) = (u16) (FIELD(temp_r31, u16 *, 4) + var_r28);
    }
}

s32 fn_8007C45C(u8 *arg0, s16 arg1) {
    switch (arg1) {                                 /* irregular */
    case 0:
        FIELD(arg0, s16 *, 4) = (s16) (FIELD(arg0, s16 *, 4) | 8);
        FIELD(arg0, s16 *, 0xC) = 0xC023;
        return 0;
    case 1:
        FIELD(arg0, s16 *, 4) = (s16) (FIELD(arg0, s16 *, 4) & 0xFFFFFFF7);
        FIELD(arg0, s8 *, 0x19) = 0;
        /* Duplicate return node #9. Try simplifying control flow for better match */
        return 0;
    case 2:
        FIELD(arg0, s16 *, 4) = (s16) (FIELD(arg0, s16 *, 4) | 8);
        FIELD(arg0, s16 *, 0xC) = 0xC223;
        FIELD(arg0, s8 *, 0x18) = 5;
        FIELD(arg0, s8 *, 0x19) = 0;
        /* Duplicate return node #9. Try simplifying control flow for better match */
        return 0;
    case 4:
        FIELD(arg0, s16 *, 4) = (s16) (FIELD(arg0, s16 *, 4) | 8);
        FIELD(arg0, s16 *, 0xC) = 0xC223;
        FIELD(arg0, s8 *, 0x18) = 5;
        FIELD(arg0, s8 *, 0x19) = 1;
        /* Duplicate return node #9. Try simplifying control flow for better match */
        return 0;
    default:
        return 1;
    }
}

void fn_8007C51C(void) {
    fn_800722BC(lbl_804A0C90);
}

s32 fn_8007C544(void) {
    fn_800722C0(lbl_804A0C90);
    return 0;
}

s16 fn_8007C570(u8 *arg0, s32 arg1, u16 arg2) {
    u16 var_r4;

    if (arg1 == 0) {
        return 0;
    }
    var_r4 = FIELD(arg0, u16 *, 4);
    if (var_r4 < arg2) {

    } else {
        var_r4 = arg2;
    }
    fn_80074960((void*)(arg1), (const void*)(FIELD(arg0, s32 *, 0)), (u32)((s16) var_r4));
    return (s16) var_r4;
}

s32 *fn_8007C5D4(s32 arg0, u16 arg1) {
    s32 *temp_r31;

    FIELD(FIELD(lbl_804A0C90, s32 **, 0xC), s32 *, 0) = (s32) ((u8 *) FIELD(lbl_804A0C90, s32 **, 0xC) + ((FIELD(lbl_804A0C90, s32 *, 0) + 0x83) & 0xFFFFFFFC));
    temp_r31 = FIELD(lbl_804A0C90, s32 **, 0xC);
    fn_80074960((void *) FIELD(temp_r31, s32 *, 0), (const void *) arg0, arg1);
    FIELD(temp_r31, u16 *, 4) = arg1;
    return temp_r31;
}

u8 *fn_8007C640(u8 *arg0, s16 arg1) {
    u32 temp_r6;

    if (arg0 != NULL) {
        temp_r6 = FIELD(arg0, s32 *, 0);
        if ((s32) (temp_r6 - (u32) (arg0 + 8)) >= arg1) {
            FIELD(arg0, s32 *, 0) = (s32) (temp_r6 - arg1);
            FIELD(arg0, u16 *, 4) = (u16) (FIELD(arg0, u16 *, 4) + arg1);
            return arg0;
        }
    }
    return NULL;
}

s32 fn_8007C680(u8 **arg0, u8 *arg1, u16 arg2) {
    s32 var_r31;
    u16 var_r27;
    u16 var_r30;
    u8 *var_r29;
    u8 *temp_r26;

    var_r29 = arg1;
    var_r30 = arg2;
    var_r31 = 0;
    if (arg0 == NULL) {
        return 0;
    }
loop_13:
    if (var_r30 != 0) {
        temp_r26 = *arg0;
        if (temp_r26 != NULL) {
            var_r27 = FIELD(temp_r26, u16 *, 4);
            if (var_r30 < var_r27) {
                var_r27 = var_r30;
            }
            if (var_r29 != NULL) {
                if ((s16) var_r27 == 1) {
                    *var_r29 = *FIELD(temp_r26, u8 **, 0);
                } else if ((s16) var_r27 > 1) {
                    fn_80074960(var_r29, FIELD(temp_r26, u8 **, 0), arg2 /* arity */);
                }
                var_r29 = &var_r29[(s16) var_r27];
            }
            var_r31 += var_r27;
            FIELD(temp_r26, u8 **, 0) = &FIELD(temp_r26, u8 **, 0)[(s16) var_r27];
            var_r30 -= var_r27;
            FIELD(temp_r26, u16 *, 4) = (u16) (FIELD(temp_r26, u16 *, 4) - var_r27);
            if ((u16) FIELD(temp_r26, u16 *, 4) == 0) {
                var_r30 = 0;
            }
            goto loop_13;
        }
    }
    return var_r31;
}

void fn_8007C760(u8 **arg0, u16 arg1) {
    u8 *temp_r5;

    if (arg0 != NULL) {
        temp_r5 = *arg0;
        if (temp_r5 == NULL) {
            return;
        }
        if ((arg1 != 0) && ((u16) FIELD(temp_r5, u16 *, 4) >= arg1)) {
            FIELD(temp_r5, u16 *, 4) = arg1;
        }
    }
}

u16 fn_8007C794(u8 *arg0) {
    return FIELD(arg0, u16 *, 4);
}

u8 *fn_8007C79C(u16 arg0) {
    u8 *temp_r5;

    temp_r5 = (u8 *) (FIELD(lbl_804A0C90, s32 *, 4) + (arg0 * FIELD(lbl_804A0C90, s16 *, 0xA) * 4));
    FIELD(temp_r5, s32 *, 0) = (s32) (temp_r5 + ((FIELD(lbl_804A0C90, s32 *, 0) + 0x83) & 0xFFFFFFFC));
    FIELD(temp_r5, s16 *, 4) = 0;
    return temp_r5;
}

void fn_8007C7E0(u8 *arg0, u8 *arg1) {
    s8 sp17;
    u8 sp16;
    u8 sp15;
    s8 sp14;
    s8 sp13;
    u8 sp12;
    u8 sp11;
    s8 sp10;
    s32 var_r0;
    u32 temp_r0;

    sp10 = (s8) FIELD(arg1, u32 *, 0x10);
    sp11 = (u8) ((u32) FIELD(arg1, u32 *, 0x10) >> 8U);
    sp12 = (u8) ((u32) FIELD(arg1, u32 *, 0x10) >> 0x10U);
    sp13 = (s8) ((u32) FIELD(arg1, u32 *, 0x10) >> 0x18U);
    sp14 = (s8) FIELD(arg1, u32 *, 0x14);
    sp15 = (u8) ((u32) FIELD(arg1, u32 *, 0x14) >> 8U);
    sp16 = (u8) ((u32) FIELD(arg1, u32 *, 0x14) >> 0x10U);
    sp17 = (s8) ((u32) FIELD(arg1, u32 *, 0x14) >> 0x18U);
    temp_r0 = ((u32) FIELD(arg1, u32 *, 0x10) >> 3U) & 0x3F;
    if (temp_r0 < 0x38U) {
        var_r0 = 0x38 - temp_r0;
    } else {
        var_r0 = 0x78 - temp_r0;
    }
    fn_8007C96C((u8 *)(arg1), (s32)(lbl_800F5478), (u32)(var_r0));
    fn_8007C96C((u8 *)(arg1), (s32)((u8*)&sp10), (u32)(8));
    FIELD(arg0, s8 *, 0) = (s8) FIELD(arg1, u32 *, 0);
    FIELD(arg0, u8 *, 1) = (u8) ((u32) FIELD(arg1, u32 *, 0) >> 8U);
    FIELD(arg0, u8 *, 2) = (u8) ((u32) FIELD(arg1, u32 *, 0) >> 0x10U);
    FIELD(arg0, s8 *, 3) = (s8) ((u32) FIELD(arg1, u32 *, 0) >> 0x18U);
    FIELD(arg0, s8 *, 4) = (s8) FIELD(arg1, u32 *, 4);
    FIELD(arg0, u8 *, 5) = (u8) ((u32) FIELD(arg1, u32 *, 4) >> 8U);
    FIELD(arg0, u8 *, 6) = (u8) ((u32) FIELD(arg1, u32 *, 4) >> 0x10U);
    FIELD(arg0, s8 *, 7) = (s8) ((u32) FIELD(arg1, u32 *, 4) >> 0x18U);
    FIELD(arg0, s8 *, 8) = (s8) FIELD(arg1, u32 *, 8);
    FIELD(arg0, u8 *, 9) = (u8) ((u32) FIELD(arg1, u32 *, 8) >> 8U);
    FIELD(arg0, u8 *, 0xA) = (u8) ((u32) FIELD(arg1, u32 *, 8) >> 0x10U);
    FIELD(arg0, s8 *, 0xB) = (s8) ((u32) FIELD(arg1, u32 *, 8) >> 0x18U);
    FIELD(arg0, s8 *, 0xC) = (s8) FIELD(arg1, u32 *, 0xC);
    FIELD(arg0, u8 *, 0xD) = (u8) ((u32) FIELD(arg1, u32 *, 0xC) >> 8U);
    FIELD(arg0, u8 *, 0xE) = (u8) ((u32) FIELD(arg1, u32 *, 0xC) >> 0x10U);
    FIELD(arg0, s8 *, 0xF) = (s8) ((u32) FIELD(arg1, u32 *, 0xC) >> 0x18U);
    fn_80074940(arg1, 0, 0x58);
}

void fn_8007C96C(u8 *arg0, s32 arg1, u32 arg2) {
    s32 var_r5;
    u32 temp_r0;
    u32 temp_r3;
    u32 temp_r4;
    u32 temp_r5;
    u32 var_r31;

    temp_r5 = arg2 * 8;
    temp_r3 = FIELD(arg0, u32 *, 0x10);
    temp_r0 = temp_r3 + temp_r5;
    FIELD(arg0, u32 *, 0x10) = temp_r0;
    var_r5 = (temp_r3 >> 3U) & 0x3F;
    if (temp_r0 < temp_r5) {
        FIELD(arg0, s32 *, 0x14) = (s32) (FIELD(arg0, s32 *, 0x14) + 1);
    }
    temp_r4 = 0x40 - var_r5;
    FIELD(arg0, s32 *, 0x14) = (s32) (FIELD(arg0, s32 *, 0x14) + (arg2 >> 0x1DU));
    var_r31 = temp_r4;
    if (arg2 >= temp_r4) {
        fn_80074960((void*)(arg0 + (var_r5 + 0x18)), (const void*)(arg1), (u32)(var_r31));
        fn_8007CA9C((u8 *)(arg0), (s32)(arg0 + 0x18));
loop_5:
        if ((u32) (var_r31 + 0x3F) < arg2) {
            fn_8007CA9C(arg0, arg1 + var_r31);
            var_r31 += 0x40;
            goto loop_5;
        }
        var_r5 = 0;
    } else {
        var_r31 = 0U;
    }
    fn_80074960((void*)(arg0 + (var_r5 + 0x18)), (const void*)(arg1 + var_r31), (u32)(arg2 - var_r31));
}

void fn_8007CA5C(u8 *arg0) {
    FIELD(arg0, s32 *, 0x14) = 0;
    FIELD(arg0, s32 *, 0x10) = 0;
    FIELD(arg0, s32 *, 0) = 0x67452301;
    FIELD(arg0, s32 *, 4) = 0xEFCDAB89;
    FIELD(arg0, s32 *, 8) = 0x98BADCFE;
    FIELD(arg0, s32 *, 0xC) = 0x10325476;
}

void fn_8007CA9C(u8 *arg0, s32 arg1) {
    u8 sp10[0x3E];
    s32 *var_r18;
    s32 temp_r0_2;
    s32 temp_r0_4;
    s32 temp_r0_6;
    s32 temp_r10;
    s32 temp_r11;
    s32 temp_r12;
    s32 temp_r12_2;
    s32 temp_r12_3;
    s32 temp_r19_5;
    s32 temp_r19_6;
    s32 temp_r20;
    s32 temp_r20_11;
    s32 temp_r20_13;
    s32 temp_r20_15;
    s32 temp_r20_3;
    s32 temp_r20_5;
    s32 temp_r20_7;
    s32 temp_r20_9;
    s32 temp_r21;
    s32 temp_r21_11;
    s32 temp_r21_13;
    s32 temp_r21_15;
    s32 temp_r21_17;
    s32 temp_r21_3;
    s32 temp_r21_5;
    s32 temp_r21_7;
    s32 temp_r21_9;
    s32 temp_r22;
    s32 temp_r22_11;
    s32 temp_r22_13;
    s32 temp_r22_15;
    s32 temp_r22_3;
    s32 temp_r22_5;
    s32 temp_r22_7;
    s32 temp_r22_9;
    s32 temp_r23;
    s32 temp_r23_11;
    s32 temp_r23_13;
    s32 temp_r23_3;
    s32 temp_r23_5;
    s32 temp_r23_7;
    s32 temp_r23_9;
    s32 temp_r24;
    s32 temp_r24_11;
    s32 temp_r24_13;
    s32 temp_r24_3;
    s32 temp_r24_5;
    s32 temp_r24_7;
    s32 temp_r24_9;
    s32 temp_r25;
    s32 temp_r25_2;
    s32 temp_r25_4;
    s32 temp_r25_6;
    s32 temp_r25_8;
    s32 temp_r4;
    s32 temp_r4_3;
    s32 temp_r4_5;
    s32 temp_r5;
    s32 temp_r5_3;
    s32 temp_r5_5;
    s32 temp_r6;
    s32 temp_r6_3;
    s32 temp_r6_5;
    s32 temp_r7;
    s32 temp_r7_3;
    s32 temp_r7_5;
    s32 temp_r8;
    s32 temp_r8_3;
    s32 temp_r8_5;
    s32 temp_r9;
    s32 temp_r9_3;
    s32 var_ctr;
    s32 var_r12;
    u32 temp_r0;
    u32 temp_r0_3;
    u32 temp_r0_5;
    u32 temp_r0_7;
    u32 temp_r10_2;
    u32 temp_r11_2;
    u32 temp_r19_7;
    u32 temp_r20_10;
    u32 temp_r20_12;
    u32 temp_r20_14;
    u32 temp_r20_16;
    u32 temp_r20_2;
    u32 temp_r20_4;
    u32 temp_r20_6;
    u32 temp_r20_8;
    u32 temp_r21_10;
    u32 temp_r21_12;
    u32 temp_r21_14;
    u32 temp_r21_16;
    u32 temp_r21_18;
    u32 temp_r21_2;
    u32 temp_r21_4;
    u32 temp_r21_6;
    u32 temp_r21_8;
    u32 temp_r22_10;
    u32 temp_r22_12;
    u32 temp_r22_14;
    u32 temp_r22_16;
    u32 temp_r22_2;
    u32 temp_r22_4;
    u32 temp_r22_6;
    u32 temp_r22_8;
    u32 temp_r23_10;
    u32 temp_r23_12;
    u32 temp_r23_14;
    u32 temp_r23_2;
    u32 temp_r23_4;
    u32 temp_r23_6;
    u32 temp_r23_8;
    u32 temp_r24_10;
    u32 temp_r24_12;
    u32 temp_r24_14;
    u32 temp_r24_2;
    u32 temp_r24_4;
    u32 temp_r24_6;
    u32 temp_r24_8;
    u32 temp_r25_3;
    u32 temp_r25_5;
    u32 temp_r25_7;
    u32 temp_r25_9;
    u32 temp_r4_2;
    u32 temp_r4_4;
    u32 temp_r4_6;
    u32 temp_r5_2;
    u32 temp_r5_4;
    u32 temp_r5_6;
    u32 temp_r6_2;
    u32 temp_r6_4;
    u32 temp_r6_6;
    u32 temp_r7_2;
    u32 temp_r7_4;
    u32 temp_r8_2;
    u32 temp_r8_4;
    u32 temp_r9_2;
    u8 *temp_r19;
    u8 *temp_r19_2;
    u8 *temp_r19_3;
    u8 *temp_r19_4;

    var_ctr = 4;
    var_r12 = 0;
    var_r18 = (s32 *) sp10;
    temp_r11 = FIELD(arg0, s32 *, 4);
    temp_r5 = FIELD(arg0, s32 *, 8);
    temp_r6 = FIELD(arg0, s32 *, 0xC);
    do {
        temp_r19 = (u8 *) (arg1 + var_r12);
        temp_r12 = var_r12 + 4;
        temp_r19_2 = (u8 *) (arg1 + temp_r12);
        FIELD(var_r18, s32 *, 0) = (((((FIELD(temp_r19, u8 *, 0) & ~0xFF00) | ((FIELD(temp_r19, u8 *, 1) << 8) & 0xFF00)) & ~0xFF0000) | ((FIELD(temp_r19, u8 *, 2) << 0x10) & 0xFF0000)) & ~0xFF000000) | (FIELD(temp_r19, u8 *, 3) << 0x18);
        temp_r12_2 = temp_r12 + 4;
        temp_r19_3 = (u8 *) (arg1 + temp_r12_2);
        FIELD(var_r18, s32 *, 4) = (s32) ((((((FIELD(temp_r19_2, u8 *, 0) & ~0xFF00) | ((FIELD(temp_r19_2, u8 *, 1) << 8) & 0xFF00)) & ~0xFF0000) | ((FIELD(temp_r19_2, u8 *, 2) << 0x10) & 0xFF0000)) & ~0xFF000000) | (FIELD(temp_r19_2, u8 *, 3) << 0x18));
        temp_r12_3 = temp_r12_2 + 4;
        temp_r19_4 = (u8 *) (arg1 + temp_r12_3);
        FIELD(var_r18, s32 *, 8) = (s32) ((((((FIELD(temp_r19_3, u8 *, 0) & ~0xFF00) | ((FIELD(temp_r19_3, u8 *, 1) << 8) & 0xFF00)) & ~0xFF0000) | ((FIELD(temp_r19_3, u8 *, 2) << 0x10) & 0xFF0000)) & ~0xFF000000) | (FIELD(temp_r19_3, u8 *, 3) << 0x18));
        var_r12 = temp_r12_3 + 4;
        FIELD(var_r18, s32 *, 0xC) = (s32) ((((((FIELD(temp_r19_4, u8 *, 0) & ~0xFF00) | ((FIELD(temp_r19_4, u8 *, 1) << 8) & 0xFF00)) & ~0xFF0000) | ((FIELD(temp_r19_4, u8 *, 2) << 0x10) & 0xFF0000)) & ~0xFF000000) | (FIELD(temp_r19_4, u8 *, 3) << 0x18));
        var_r18 += 0x10;
        var_ctr -= 1;
    } while (var_ctr != 0);
    temp_r0 = (*(s32 *)sp10) + (((temp_r11 & temp_r5) | (temp_r6 & ~temp_r11)) + 0xD76AA478 + FIELD(arg0, s32 *, 0));
    temp_r4 = (((temp_r0 >> 0x19U) & ~0xFFFFFF80) | (temp_r0 << 7)) + temp_r11;
    temp_r6_2 = (*(u16 *)(sp10 + 0x4)) + (((temp_r4 & temp_r11) | (temp_r5 & ~temp_r4)) + 0xE8C7B756 + temp_r6);
    temp_r9 = (((temp_r6_2 >> 0x14U) & ~0xFFFFF000) | (temp_r6_2 << 0xC)) + temp_r4;
    temp_r5_2 = (*(u16 *)(sp10 + 0x8)) + (((temp_r9 & temp_r4) | (temp_r11 & ~temp_r9)) + 0x242070DB + temp_r5);
    temp_r6_3 = (((temp_r5_2 >> 0xFU) & ~0xFFFE0000) | (temp_r5_2 << 0x11)) + temp_r9;
    temp_r11_2 = (*(u16 *)(sp10 + 0xC)) + (((temp_r6_3 & temp_r9) | (temp_r4 & ~temp_r6_3)) + 0xC1BDCEEE + temp_r11);
    temp_r5_3 = (((temp_r11_2 >> 0xAU) & ~0xFFC00000) | (temp_r11_2 << 0x16)) + temp_r6_3;
    temp_r4_2 = (*(u16 *)(sp10 + 0x10)) + (((temp_r5_3 & temp_r6_3) | (temp_r9 & ~temp_r5_3)) + 0xF57C0FAF + temp_r4);
    temp_r0_2 = (((temp_r4_2 >> 0x19U) & ~0xFFFFFF80) | (temp_r4_2 << 7)) + temp_r5_3;
    temp_r9_2 = (*(u16 *)(sp10 + 0x14)) + (((temp_r0_2 & temp_r5_3) | (temp_r6_3 & ~temp_r0_2)) + 0x4787C62A + temp_r9);
    temp_r21 = (((temp_r9_2 >> 0x14U) & ~0xFFFFF000) | (temp_r9_2 << 0xC)) + temp_r0_2;
    temp_r6_4 = (*(u16 *)(sp10 + 0x18)) + (((temp_r21 & temp_r0_2) | (temp_r5_3 & ~temp_r21)) + 0xA8304613 + temp_r6_3);
    temp_r20 = (((temp_r6_4 >> 0xFU) & ~0xFFFE0000) | (temp_r6_4 << 0x11)) + temp_r21;
    temp_r5_4 = (*(u16 *)(sp10 + 0x1C)) + (((temp_r20 & temp_r21) | (temp_r0_2 & ~temp_r20)) + 0xFD469501 + temp_r5_3);
    temp_r22 = (((temp_r5_4 >> 0xAU) & ~0xFFC00000) | (temp_r5_4 << 0x16)) + temp_r20;
    temp_r0_3 = (*(u16 *)(sp10 + 0x20)) + (((temp_r22 & temp_r20) | (temp_r21 & ~temp_r22)) + 0x698098D8 + temp_r0_2);
    temp_r24 = (((temp_r0_3 >> 0x19U) & ~0xFFFFFF80) | (temp_r0_3 << 7)) + temp_r22;
    temp_r21_2 = (*(u16 *)(sp10 + 0x24)) + (((temp_r24 & temp_r22) | (temp_r20 & ~temp_r24)) + 0x8B44F7AF + temp_r21);
    temp_r23 = (((temp_r21_2 >> 0x14U) & ~0xFFFFF000) | (temp_r21_2 << 0xC)) + temp_r24;
    temp_r20_2 = (*(u16 *)(sp10 + 0x28)) + (((temp_r23 & temp_r24) | (temp_r22 & ~temp_r23)) + 0xFFFF5BB1 + temp_r20);
    temp_r21_3 = (((temp_r20_2 >> 0xFU) & ~0xFFFE0000) | (temp_r20_2 << 0x11)) + temp_r23;
    temp_r22_2 = (*(u16 *)(sp10 + 0x2C)) + (((temp_r21_3 & temp_r23) | (temp_r24 & ~temp_r21_3)) + 0x895CD7BE + temp_r22);
    temp_r20_3 = (((temp_r22_2 >> 0xAU) & ~0xFFC00000) | (temp_r22_2 << 0x16)) + temp_r21_3;
    temp_r24_2 = (*(u16 *)(sp10 + 0x30)) + (((temp_r20_3 & temp_r21_3) | (temp_r23 & ~temp_r20_3)) + 0x6B901122 + temp_r24);
    temp_r22_3 = (((temp_r24_2 >> 0x19U) & ~0xFFFFFF80) | (temp_r24_2 << 7)) + temp_r20_3;
    temp_r23_2 = (*(u16 *)(sp10 + 0x34)) + (((temp_r22_3 & temp_r20_3) | (temp_r21_3 & ~temp_r22_3)) + 0xFD987193 + temp_r23);
    temp_r24_3 = (((temp_r23_2 >> 0x14U) & ~0xFFFFF000) | (temp_r23_2 << 0xC)) + temp_r22_3;
    temp_r25 = ~(temp_r24_3 | temp_r24_3);
    temp_r21_4 = (*(u16 *)(sp10 + 0x38)) + (((temp_r24_3 & temp_r22_3) | (temp_r25 & temp_r20_3)) + 0xA679438E + temp_r21_3);
    temp_r23_3 = (((temp_r21_4 >> 0xFU) & ~0xFFFE0000) | (temp_r21_4 << 0x11)) + temp_r24_3;
    temp_r19_5 = ~(temp_r23_3 | temp_r23_3);
    temp_r20_4 = (*(u16 *)(sp10 + 0x3C)) + (((temp_r23_3 & temp_r24_3) | (temp_r19_5 & temp_r22_3)) + 0x49B40821 + temp_r20_3);
    temp_r21_5 = (((temp_r20_4 >> 0xAU) & ~0xFFC00000) | (temp_r20_4 << 0x16)) + temp_r23_3;
    temp_r22_4 = (*(u16 *)(sp10 + 0x4)) + (((temp_r21_5 & temp_r24_3) | (temp_r23_3 & temp_r25)) + 0xF61E2562 + temp_r22_3);
    temp_r20_5 = (((temp_r22_4 >> 0x1BU) & ~0xFFFFFFE0) | (temp_r22_4 << 5)) + temp_r21_5;
    temp_r24_4 = (*(u16 *)(sp10 + 0x18)) + (((temp_r20_5 & temp_r23_3) | (temp_r21_5 & temp_r19_5)) + 0xC040B340 + temp_r24_3);
    temp_r22_5 = (((temp_r24_4 >> 0x17U) & ~0xFFFFFE00) | (temp_r24_4 << 9)) + temp_r20_5;
    temp_r23_4 = (*(u16 *)(sp10 + 0x2C)) + (((temp_r22_5 & temp_r21_5) | (temp_r20_5 & ~temp_r21_5)) + 0x265E5A51 + temp_r23_3);
    temp_r24_5 = (((temp_r23_4 >> 0x12U) & ~0xFFFFC000) | (temp_r23_4 << 0xE)) + temp_r22_5;
    temp_r21_6 = (*(s32 *)sp10) + (((temp_r24_5 & temp_r20_5) | (temp_r22_5 & ~temp_r20_5)) + 0xE9B6C7AA + temp_r21_5);
    temp_r23_5 = (((temp_r21_6 >> 0xCU) & ~0xFFF00000) | (temp_r21_6 << 0x14)) + temp_r24_5;
    temp_r20_6 = (*(u16 *)(sp10 + 0x14)) + (((temp_r23_5 & temp_r22_5) | (temp_r24_5 & ~temp_r22_5)) + 0xD62F105D + temp_r20_5);
    temp_r21_7 = (((temp_r20_6 >> 0x1BU) & ~0xFFFFFFE0) | (temp_r20_6 << 5)) + temp_r23_5;
    temp_r22_6 = (*(u16 *)(sp10 + 0x28)) + (((temp_r21_7 & temp_r24_5) | (temp_r23_5 & ~temp_r24_5)) + 0x02441453 + temp_r22_5);
    temp_r20_7 = (((temp_r22_6 >> 0x17U) & ~0xFFFFFE00) | (temp_r22_6 << 9)) + temp_r21_7;
    temp_r24_6 = (*(u16 *)(sp10 + 0x3C)) + (((temp_r20_7 & temp_r23_5) | (temp_r21_7 & ~temp_r23_5)) + 0xD8A1E681 + temp_r24_5);
    temp_r22_7 = (((temp_r24_6 >> 0x12U) & ~0xFFFFC000) | (temp_r24_6 << 0xE)) + temp_r20_7;
    temp_r23_6 = (*(u16 *)(sp10 + 0x10)) + (((temp_r22_7 & temp_r21_7) | (temp_r20_7 & ~temp_r21_7)) + 0xE7D3FBC8 + temp_r23_5);
    temp_r24_7 = (((temp_r23_6 >> 0xCU) & ~0xFFF00000) | (temp_r23_6 << 0x14)) + temp_r22_7;
    temp_r21_8 = (*(u16 *)(sp10 + 0x24)) + (((temp_r24_7 & temp_r20_7) | (temp_r22_7 & ~temp_r20_7)) + 0x21E1CDE6 + temp_r21_7);
    temp_r23_7 = (((temp_r21_8 >> 0x1BU) & ~0xFFFFFFE0) | (temp_r21_8 << 5)) + temp_r24_7;
    temp_r20_8 = (*(u16 *)(sp10 + 0x38)) + (((temp_r23_7 & temp_r22_7) | (temp_r24_7 & ~temp_r22_7)) + 0xC33707D6 + temp_r20_7);
    temp_r25_2 = (((temp_r20_8 >> 0x17U) & ~0xFFFFFE00) | (temp_r20_8 << 9)) + temp_r23_7;
    temp_r22_8 = (*(u16 *)(sp10 + 0xC)) + (((temp_r25_2 & temp_r24_7) | (temp_r23_7 & ~temp_r24_7)) + 0xF4D50D87 + temp_r22_7);
    temp_r21_9 = (((temp_r22_8 >> 0x12U) & ~0xFFFFC000) | (temp_r22_8 << 0xE)) + temp_r25_2;
    temp_r24_8 = (*(u16 *)(sp10 + 0x20)) + (((temp_r21_9 & temp_r23_7) | (temp_r25_2 & ~temp_r23_7)) + 0x455A14ED + temp_r24_7);
    temp_r22_9 = (((temp_r24_8 >> 0xCU) & ~0xFFF00000) | (temp_r24_8 << 0x14)) + temp_r21_9;
    temp_r23_8 = (*(u16 *)(sp10 + 0x34)) + (((temp_r22_9 & temp_r25_2) | (temp_r21_9 & ~temp_r25_2)) + 0xA9E3E905 + temp_r23_7);
    temp_r24_9 = (((temp_r23_8 >> 0x1BU) & ~0xFFFFFFE0) | (temp_r23_8 << 5)) + temp_r22_9;
    temp_r25_3 = (*(u16 *)(sp10 + 0x8)) + (((temp_r24_9 & temp_r21_9) | (temp_r22_9 & ~temp_r21_9)) + 0xFCEFA3F8 + temp_r25_2);
    temp_r20_9 = (((temp_r25_3 >> 0x17U) & ~0xFFFFFE00) | (temp_r25_3 << 9)) + temp_r24_9;
    temp_r21_10 = (*(u16 *)(sp10 + 0x1C)) + (((temp_r20_9 & temp_r22_9) | (temp_r24_9 & ~temp_r22_9)) + 0x676F02D9 + temp_r21_9);
    temp_r23_9 = (((temp_r21_10 >> 0x12U) & ~0xFFFFC000) | (temp_r21_10 << 0xE)) + temp_r20_9;
    temp_r22_10 = (*(u16 *)(sp10 + 0x30)) + (((temp_r23_9 & temp_r24_9) | (temp_r20_9 & ~temp_r24_9)) + 0x8D2A4C8A + temp_r22_9);
    temp_r25_4 = (((temp_r22_10 >> 0xCU) & ~0xFFF00000) | (temp_r22_10 << 0x14)) + temp_r23_9;
    temp_r24_10 = (*(u16 *)(sp10 + 0x14)) + ((temp_r20_9 ^ (temp_r25_4 ^ temp_r23_9)) + 0xFFFA3942 + temp_r24_9);
    temp_r21_11 = (((temp_r24_10 >> 0x1CU) & ~0xFFFFFFF0) | (temp_r24_10 << 4)) + temp_r25_4;
    temp_r20_10 = (*(u16 *)(sp10 + 0x20)) + ((temp_r23_9 ^ (temp_r21_11 ^ temp_r25_4)) + 0x8771F681 + temp_r20_9);
    temp_r22_11 = (((temp_r20_10 >> 0x15U) & ~0xFFFFF800) | (temp_r20_10 << 0xB)) + temp_r21_11;
    temp_r23_10 = (*(u16 *)(sp10 + 0x2C)) + ((temp_r25_4 ^ (temp_r22_11 ^ temp_r21_11)) + 0x6D9D6122 + temp_r23_9);
    temp_r20_11 = (((temp_r23_10 >> 0x10U) & ~0xFFFF0000) | (temp_r23_10 << 0x10)) + temp_r22_11;
    temp_r25_5 = (*(u16 *)(sp10 + 0x38)) + ((temp_r21_11 ^ (temp_r20_11 ^ temp_r22_11)) + 0xFDE5380C + temp_r25_4);
    temp_r24_11 = (((temp_r25_5 >> 9U) & ~0xFF800000) | (temp_r25_5 << 0x17)) + temp_r20_11;
    temp_r21_12 = (*(u16 *)(sp10 + 0x4)) + ((temp_r22_11 ^ (temp_r24_11 ^ temp_r20_11)) + 0xA4BEEA44 + temp_r21_11);
    temp_r23_11 = (((temp_r21_12 >> 0x1CU) & ~0xFFFFFFF0) | (temp_r21_12 << 4)) + temp_r24_11;
    temp_r22_12 = (*(u16 *)(sp10 + 0x10)) + ((temp_r20_11 ^ (temp_r23_11 ^ temp_r24_11)) + 0x4BDECFA9 + temp_r22_11);
    temp_r25_6 = (((temp_r22_12 >> 0x15U) & ~0xFFFFF800) | (temp_r22_12 << 0xB)) + temp_r23_11;
    temp_r20_12 = (*(u16 *)(sp10 + 0x1C)) + ((temp_r24_11 ^ (temp_r25_6 ^ temp_r23_11)) + 0xF6BB4B60 + temp_r20_11);
    temp_r21_13 = (((temp_r20_12 >> 0x10U) & ~0xFFFF0000) | (temp_r20_12 << 0x10)) + temp_r25_6;
    temp_r24_12 = (*(u16 *)(sp10 + 0x28)) + ((temp_r23_11 ^ (temp_r21_13 ^ temp_r25_6)) + 0xBEBFBC70 + temp_r24_11);
    temp_r22_13 = (((temp_r24_12 >> 9U) & ~0xFF800000) | (temp_r24_12 << 0x17)) + temp_r21_13;
    temp_r23_12 = (*(u16 *)(sp10 + 0x34)) + ((temp_r25_6 ^ (temp_r22_13 ^ temp_r21_13)) + 0x289B7EC6 + temp_r23_11);
    temp_r20_13 = (((temp_r23_12 >> 0x1CU) & ~0xFFFFFFF0) | (temp_r23_12 << 4)) + temp_r22_13;
    temp_r25_7 = (*(s32 *)sp10) + ((temp_r21_13 ^ (temp_r20_13 ^ temp_r22_13)) + 0xEAA127FA + temp_r25_6);
    temp_r24_13 = (((temp_r25_7 >> 0x15U) & ~0xFFFFF800) | (temp_r25_7 << 0xB)) + temp_r20_13;
    temp_r21_14 = (*(u16 *)(sp10 + 0xC)) + ((temp_r22_13 ^ (temp_r24_13 ^ temp_r20_13)) + 0xD4EF3085 + temp_r21_13);
    temp_r23_13 = (((temp_r21_14 >> 0x10U) & ~0xFFFF0000) | (temp_r21_14 << 0x10)) + temp_r24_13;
    temp_r22_14 = (*(u16 *)(sp10 + 0x18)) + ((temp_r20_13 ^ (temp_r23_13 ^ temp_r24_13)) + 0x04881D05 + temp_r22_13);
    temp_r25_8 = (((temp_r22_14 >> 9U) & ~0xFF800000) | (temp_r22_14 << 0x17)) + temp_r23_13;
    temp_r20_14 = (*(u16 *)(sp10 + 0x24)) + ((temp_r24_13 ^ (temp_r25_8 ^ temp_r23_13)) + 0xD9D4D039 + temp_r20_13);
    temp_r21_15 = (((temp_r20_14 >> 0x1CU) & ~0xFFFFFFF0) | (temp_r20_14 << 4)) + temp_r25_8;
    temp_r24_14 = (*(u16 *)(sp10 + 0x30)) + ((temp_r23_13 ^ (temp_r21_15 ^ temp_r25_8)) + 0xE6DB99E5 + temp_r24_13);
    temp_r22_15 = (((temp_r24_14 >> 0x15U) & ~0xFFFFF800) | (temp_r24_14 << 0xB)) + temp_r21_15;
    temp_r23_14 = (*(u16 *)(sp10 + 0x3C)) + ((temp_r25_8 ^ (temp_r22_15 ^ temp_r21_15)) + 0x1FA27CF8 + temp_r23_13);
    temp_r20_15 = (((temp_r23_14 >> 0x10U) & ~0xFFFF0000) | (temp_r23_14 << 0x10)) + temp_r22_15;
    temp_r25_9 = (*(u16 *)(sp10 + 0x8)) + ((temp_r21_15 ^ (temp_r20_15 ^ temp_r22_15)) + 0xC4AC5665 + temp_r25_8);
    temp_r19_6 = (((temp_r25_9 >> 9U) & ~0xFF800000) | (temp_r25_9 << 0x17)) + temp_r20_15;
    temp_r21_16 = (*(s32 *)sp10) + ((temp_r20_15 ^ (temp_r19_6 | ~temp_r22_15)) + 0xF4292244 + temp_r21_15);
    temp_r7 = (((temp_r21_16 >> 0x1AU) & ~0xFFFFFFC0) | (temp_r21_16 << 6)) + temp_r19_6;
    temp_r22_16 = (*(u16 *)(sp10 + 0x1C)) + ((temp_r19_6 ^ (temp_r7 | ~temp_r20_15)) + 0x432AFF97 + temp_r22_15);
    temp_r21_17 = (((temp_r22_16 >> 0x16U) & ~0xFFFFFC00) | (temp_r22_16 << 0xA)) + temp_r7;
    temp_r20_16 = (*(u16 *)(sp10 + 0x38)) + ((temp_r7 ^ (temp_r21_17 | ~temp_r19_6)) + 0xAB9423A7 + temp_r20_15);
    temp_r8 = (((temp_r20_16 >> 0x11U) & ~0xFFFF8000) | (temp_r20_16 << 0xF)) + temp_r21_17;
    temp_r19_7 = (*(u16 *)(sp10 + 0x14)) + ((temp_r21_17 ^ (temp_r8 | ~temp_r7)) + 0xFC93A039 + temp_r19_6);
    temp_r0_4 = (((temp_r19_7 >> 0xBU) & ~0xFFE00000) | (temp_r19_7 << 0x15)) + temp_r8;
    temp_r7_2 = (*(u16 *)(sp10 + 0x30)) + ((temp_r8 ^ (temp_r0_4 | ~temp_r21_17)) + 0x655B59C3 + temp_r7);
    temp_r4_3 = (((temp_r7_2 >> 0x1AU) & ~0xFFFFFFC0) | (temp_r7_2 << 6)) + temp_r0_4;
    temp_r21_18 = (*(u16 *)(sp10 + 0xC)) + ((temp_r0_4 ^ (temp_r4_3 | ~temp_r8)) + 0x8F0CCC92 + temp_r21_17);
    temp_r10 = (((temp_r21_18 >> 0x16U) & ~0xFFFFFC00) | (temp_r21_18 << 0xA)) + temp_r4_3;
    temp_r8_2 = (*(u16 *)(sp10 + 0x28)) + ((temp_r4_3 ^ (temp_r10 | ~temp_r0_4)) + 0xFFEFF47D + temp_r8);
    temp_r7_3 = (((temp_r8_2 >> 0x11U) & ~0xFFFF8000) | (temp_r8_2 << 0xF)) + temp_r10;
    temp_r0_5 = (*(u16 *)(sp10 + 0x4)) + ((temp_r10 ^ (temp_r7_3 | ~temp_r4_3)) + 0x85845DD1 + temp_r0_4);
    temp_r5_5 = (((temp_r0_5 >> 0xBU) & ~0xFFE00000) | (temp_r0_5 << 0x15)) + temp_r7_3;
    temp_r4_4 = (*(u16 *)(sp10 + 0x20)) + ((temp_r7_3 ^ (temp_r5_5 | ~temp_r10)) + 0x6FA87E4F + temp_r4_3);
    temp_r0_6 = (((temp_r4_4 >> 0x1AU) & ~0xFFFFFFC0) | (temp_r4_4 << 6)) + temp_r5_5;
    temp_r10_2 = (*(u16 *)(sp10 + 0x3C)) + ((temp_r5_5 ^ (temp_r0_6 | ~temp_r7_3)) + 0xFE2CE6E0 + temp_r10);
    temp_r8_3 = (((temp_r10_2 >> 0x16U) & ~0xFFFFFC00) | (temp_r10_2 << 0xA)) + temp_r0_6;
    temp_r7_4 = (*(u16 *)(sp10 + 0x18)) + ((temp_r0_6 ^ (temp_r8_3 | ~temp_r5_5)) + 0xA3014314 + temp_r7_3);
    temp_r6_5 = (((temp_r7_4 >> 0x11U) & ~0xFFFF8000) | (temp_r7_4 << 0xF)) + temp_r8_3;
    temp_r5_6 = (*(u16 *)(sp10 + 0x34)) + ((temp_r8_3 ^ (temp_r6_5 | ~temp_r0_6)) + 0x4E0811A1 + temp_r5_5);
    temp_r4_5 = (((temp_r5_6 >> 0xBU) & ~0xFFE00000) | (temp_r5_6 << 0x15)) + temp_r6_5;
    temp_r0_7 = (*(u16 *)(sp10 + 0x10)) + ((temp_r6_5 ^ (temp_r4_5 | ~temp_r8_3)) + 0xF7537E82 + temp_r0_6);
    temp_r7_5 = (((temp_r0_7 >> 0x1AU) & ~0xFFFFFFC0) | (temp_r0_7 << 6)) + temp_r4_5;
    temp_r8_4 = (*(u16 *)(sp10 + 0x2C)) + ((temp_r4_5 ^ (temp_r7_5 | ~temp_r6_5)) + 0xBD3AF235 + temp_r8_3);
    temp_r9_3 = (((temp_r8_4 >> 0x16U) & ~0xFFFFFC00) | (temp_r8_4 << 0xA)) + temp_r7_5;
    temp_r6_6 = (*(u16 *)(sp10 + 0x8)) + ((temp_r7_5 ^ (temp_r9_3 | ~temp_r4_5)) + 0x2AD7D2BB + temp_r6_5);
    temp_r8_5 = (((temp_r6_6 >> 0x11U) & ~0xFFFF8000) | (temp_r6_6 << 0xF)) + temp_r9_3;
    FIELD(arg0, s32 *, 0) = (s32) (FIELD(arg0, s32 *, 0) + temp_r7_5);
    temp_r4_6 = (*(u16 *)(sp10 + 0x24)) + ((temp_r9_3 ^ (temp_r8_5 | ~temp_r7_5)) + 0xEB86D391 + temp_r4_5);
    FIELD(arg0, s32 *, 4) = (s32) (FIELD(arg0, s32 *, 4) + ((((temp_r4_6 >> 0xBU) & ~0xFFE00000) | (temp_r4_6 << 0x15)) + temp_r8_5));
    FIELD(arg0, s32 *, 8) = (s32) (FIELD(arg0, s32 *, 8) + temp_r8_5);
    FIELD(arg0, s32 *, 0xC) = (s32) (FIELD(arg0, s32 *, 0xC) + temp_r9_3);
    fn_80074940(sp10, 0, 0x40, temp_r6_6, temp_r7_5, temp_r8_5, temp_r9_3, temp_r10_2);
}

/* Big-endian 16-bit read (each byte shifted into place one at a time). */
s32 fn_8007D590(u8 *p) {
    u16 v = *p++;
    v <<= 8;
    return v | *p;
}

/* Big-endian 32-bit read. */
s32 fn_8007D5B0(u8 *p) {
    u32 v = *p++;
    v <<= 8;
    v |= *p++;
    v <<= 8;
    v |= *p++;
    v <<= 8;
    return v | *p;
}

u8 *fn_8007D5DC(u8 *p, u16 v) {
    *p++ = v >> 8;
    *p++ = v;
    return p;
}

u8 *fn_8007D5F0(u8 *p, u32 v) {
    *p++ = v >> 24;
    *p++ = v >> 16;
    *p++ = v >> 8;
    *p++ = v;
    return p;
}
