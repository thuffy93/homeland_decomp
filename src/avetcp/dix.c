/* AVE-TCP: dix (m2c draft; see docs/avetcp.md). Names are placeholders.
 * NONMATCHING: m2c draft. */
#include "avetcp/avetcp.h"

/* still largely m2c output: fields are reached by offset */
#define FIELD(expr, type_ptr, offset) (((type_ptr)(expr))[(offset) / sizeof(*(type_ptr)0)])
#define FIELD_B(expr, type_ptr, offset) (*(type_ptr)((s8*)(expr) + (offset)))

/* The DIX (Ethernet II) layer's state and its protocol entries. */
typedef struct DixEntry {
    /* 0x0 */ s16 mUsed;
    /* 0x2 */ s16 mIf;
    /* 0x4 */ s16 m4;
    /* 0x6 */ u8 unk6[0xA];
} DixEntry;

typedef struct DixState {
    /* 0x0 */ s16 mCount;
    /* 0x2 */ s16 m2;
    /* 0x4 */ s16 m4;
    /* 0x6 */ s16 m6;
    /* 0x8 */ u8* m8;
    /* 0xC */ DixEntry* mEntries;
} DixState;
extern u8 lbl_804A2220[];


s32 OSDisableInterrupts();
s32 OSRestoreInterrupts();
s32 fn_800735B0();
s32 fn_800735E0();
s32 fn_8007368C();
s16 fn_800736B4();
s32 fn_80074940();
s32 fn_80081C8C();
s32 fn_80082254();
s32 fn_80082274();
s32 fn_80082294();
s32 fn_80082344();
s16 fn_80082364();
s32 fn_80084800();
s16 fn_8008489C();
s32 fn_800848F0();
s32 fn_8008499C();
s16 fn_80084A24();
s32 fn_800A1790();
s8 * fn_800A19BC();

s32 dix_term(void);
s16 dix_init(void);
u8 *fn_8008398C(s16 arg0, s16 arg1, s16 arg2, s32 arg3);
s32 fn_80083C08(s16 arg0, s16 arg1, u8 *arg2, s32 arg3);
s32 fn_80083E78(s16 arg0);
s32 fn_80083F0C(s16 arg0, s32 arg1);
s32 fn_80083FB8(s16 arg0, s16 arg1, u8 *arg2);
s32 fn_80084110(s16 arg0, s16 arg1, s32 arg2);
s32 fn_800841EC(s16 arg0, s32 arg1);
s32 fn_800842DC(s16 arg0);
s32 fn_8008437C(s16 arg0);
s32 fn_800843CC(s16 arg0);
s16 fn_80084498(s16 arg0, u16 arg1, s32 arg2, s32 arg3);
s32 fn_800846F4(s16 arg0, u8 *arg1);



s32 dix_term(void) {
    DixState* st;
    s16 n;
    s16 i;
    DixEntry* e;

    st = (DixState*)lbl_804A2220;
    i = 0;
    n = st->mCount;
    e = st->mEntries;
    for (; i < n; i++, e++) {
        if (e->mUsed != 0) {
            fn_8008499C(e->mIf);
            e->mUsed = 0;
            e->mIf = 0;
            e->m4 = 0;
        }
    }
    st->m2 = 0;
    st->m4 = 0;
    st->m6 = 0;
    fn_800735B0(st);
    return 0;
}

s16 dix_init(void) {
    s32 (*sp30)();
    s32 (*sp2C)();
    s32 (*sp28)();
    s32 (*sp24)();
    s32 (*sp20)();
    s32 (*sp1C)();
    s32 (*sp18)();
    s32 (*sp14)();
    s32 (*sp10)();
    s32 (*spC)();
    s32 (*sp8)();
    s16 (**var_r31)(s16);
    s16 (*temp_r12)(s16);
    s16 temp_r28;
    s16 temp_r3;
    s16 temp_r3_2;
    s16 var_r27;
    s16 var_r29;
    u8 *var_r26;

    if (fn_800736B4(2) != 0) {
        return -9;
    }
    fn_800735E0(lbl_804A2220);
    fn_80074940(FIELD(lbl_804A2220, u8 **, 0xC), 0, FIELD(lbl_804A2220, s16 *, 2) * 0x10);
    fn_80074940(FIELD(lbl_804A2220, u8 **, 0x10), 0, FIELD(lbl_804A2220, s16 *, 4) * 0x10);
    fn_80074940(FIELD(lbl_804A2220, u8 **, 0x14), 0, FIELD(lbl_804A2220, s16 *, 6) * 0x5F8);
    sp8 = (void *)fn_800846F4;
    spC = (void *)fn_80084498;
    sp10 = (void *)fn_800843CC;
    sp14 = (void *)fn_8008437C;
    sp18 = (void *)fn_800842DC;
    sp1C = (void *)fn_800841EC;
    sp20 = (void *)fn_80084110;
    sp24 = (void *)fn_80083FB8;
    sp28 = (void *)fn_80083F0C;
    sp2C = (void *)fn_80083E78;
    sp30 = (void *)fn_80083C08;
    var_r29 = -1;
    var_r27 = 0;
    temp_r28 = FIELD(lbl_804A2220, s16 *, 0);
    var_r31 = FIELD(lbl_804A2220, s16 (***)(s16), 8);
    var_r26 = FIELD(lbl_804A2220, u8 **, 0xC);
loop_12:
    if (var_r27 >= temp_r28) {
        return var_r29;
    }
    temp_r12 = *var_r31;
    if (temp_r12 != NULL) {
        temp_r3_2 = temp_r12(var_r27);
        if (temp_r3_2 < 0) {
            fn_8007368C(2, 0);
            return temp_r3_2;
        }
        temp_r3 = fn_80084A24(&sp8, 0x7C);
        if (temp_r3 < 0) {
            fn_8007368C(2, 0);
            return temp_r3;
        }
        if (var_r29 < 0) {
            var_r29 = temp_r3;
        }
        FIELD(var_r26, s16 *, 0) = 1;
        var_r31 += 0x1C;
        FIELD(var_r26, s16 *, 2) = temp_r3;
        FIELD(var_r26, s16 *, 4) = var_r27;
        var_r27 += 1;
        var_r26 += 0x10;
        goto loop_12;
    }
    fn_8007368C(2, 0);
    return -0x111;
}

u8 *fn_8008398C(s16 arg0, s16 arg1, s16 arg2, s32 arg3) {
    u16 sp20;
    u16 sp1A;
    u16 sp14;
    s16 temp_r4;
    s16 var_r5;
    s16 var_r5_2;
    s16 var_r5_3;
    u8 *temp_r31;
    u8 *var_r3;
    u8 *var_r4;
    u8 *var_r4_2;

    fn_80074960((void*)((u8*)&sp14), (const void*)(arg3), (u32)(6));
    fn_80074960((void*)((u8*)&sp1A), (const void*)(arg3 + 6), (u32)(6));
    fn_80074960((void*)((u8*)&sp20), (const void*)(arg3 + 0xC), (u32)(2));
    switch (arg1) {                                 /* irregular */
    case 0:
        if (arg2 > 0x5EA) {
            return NULL;
        }
        var_r5 = FIELD(lbl_804A2220, s16 *, 4);
        var_r4 = FIELD(lbl_804A2220, u8 **, 0x10);
loop_9:
        if (var_r5 <= 0) {
            var_r4 = NULL;
        } else if (((s16) FIELD(var_r4, s16 *, 0) != 0) && ((s16) FIELD(var_r4, s16 *, 4) == arg0) && ((u16) FIELD(var_r4, u16 *, 6) == sp20)) {

        } else {
            var_r5 -= 1;
            var_r4 += 0x10;
            goto loop_9;
        }
        if (var_r4 == NULL) {
            return NULL;
        }
        FIELD(var_r4, u8 **, 0xC) = NULL;
        var_r5_2 = FIELD(lbl_804A2220, s16 *, 6);
        var_r3 = FIELD(lbl_804A2220, u8 **, 0x14);
loop_17:
        if (var_r5_2 <= 0) {
            var_r3 = NULL;
        } else if ((s16) FIELD(var_r3, s16 *, 0) == 0) {
            FIELD(var_r3, s16 *, 0) = 1;
            FIELD(var_r3, s16 *, 2) = arg0;
            FIELD(var_r3, s16 *, 4) = (s16) ((s32) (var_r4 - FIELD(lbl_804A2220, u8 **, 0x10)) / 16);
            FIELD(var_r3, s16 *, 6) = (s16) FIELD(var_r4, s16 *, 2);
            FIELD(var_r3, s16 *, 8) = arg2;
        } else {
            var_r5_2 -= 1;
            var_r3 += 0x5F8;
            goto loop_17;
        }
        if (var_r3 == NULL) {
            return NULL;
        }
        FIELD(var_r4, u8 **, 0xC) = var_r3;
        return var_r3 + 0xA;
    case 1:
        var_r5_3 = FIELD(lbl_804A2220, s16 *, 4);
        var_r4_2 = FIELD(lbl_804A2220, u8 **, 0x10);
loop_29:
        if (var_r5_3 <= 0) {
            var_r4_2 = NULL;
        } else if (((s16) FIELD(var_r4_2, s16 *, 0) != 0) && ((s16) FIELD(var_r4_2, s16 *, 4) == arg0) && ((u16) FIELD(var_r4_2, u16 *, 6) == sp20)) {

        } else {
            var_r5_3 -= 1;
            var_r4_2 += 0x10;
            goto loop_29;
        }
        if (var_r4_2 == NULL) {
            return NULL;
        }
        temp_r31 = FIELD(var_r4_2, u8 **, 0xC);
        if (temp_r31 == NULL) {
            return NULL;
        }
        if (((s16) FIELD(temp_r31, s16 *, 2) != arg0) || ((s16) FIELD(temp_r31, s16 *, 4) != (s16) ((s32) (var_r4_2 - FIELD(lbl_804A2220, u8 **, 0x10)) / 16)) || ((s16) FIELD(temp_r31, s16 *, 6) != (s16) FIELD(var_r4_2, s16 *, 2)) || (temp_r4 = FIELD(temp_r31, s16 *, 8), ((temp_r4 == arg2) == 0))) {
            OSDisableInterrupts();
            FIELD(temp_r31, s16 *, 0) = 0;
            FIELD(temp_r31, s16 *, 2) = 0;
            FIELD(temp_r31, s16 *, 4) = 0;
            FIELD(temp_r31, s16 *, 6) = 0;
            FIELD(temp_r31, s16 *, 8) = 0;
            OSRestoreInterrupts();
            return NULL;
        }
        fn_80084800(temp_r31 + 0x18, temp_r4 - 0xE);
        return NULL;
    default:
        return NULL;
    }
}

s32 fn_80083C08(s16 arg0, s16 arg1, u8 *arg2, s32 arg3) {
    u16 sp20;
    s8 sp1A;
    u8 sp19;
    u8 sp18;
    u8 sp17;
    u8 sp16;
    s8 sp15;
    s8 sp14;
    s32 (*temp_r12)(s16, s8 *, s16);
    s16 temp_r27;
    s16 var_r3;
    s16 var_r3_2;
    u16 temp_r0;
    u8 *temp_r29;
    u8 *var_r30;

    if ((arg0 < 0) || (arg0 >= (s16) FIELD(lbl_804A2220, s16 *, 4))) {
        return -0x111;
    }
    temp_r29 = (u8 *) (FIELD(lbl_804A2220, s32 *, 0x10) + (arg0 * 0x10));
    if ((s16) FIELD(temp_r29, s16 *, 0) == 0) {
        return -2;
    }
    var_r30 = FIELD(lbl_804A2220, u8 **, 0xC);
    var_r3 = FIELD(lbl_804A2220, s16 *, 2);
loop_10:
    if (var_r3 <= 0) {
        var_r30 = NULL;
    } else if (((s16) FIELD(var_r30, s16 *, 0) != 0) && ((s16) FIELD(var_r30, s16 *, 2) == (s16) FIELD(temp_r29, s16 *, 2))) {

    } else {
        var_r3 -= 1;
        var_r30 += 0x10;
        goto loop_10;
    }
    if (var_r30 == NULL) {
        return -2;
    }
    switch (arg1) {                                 /* switch 1; irregular */
    case 0:                                         /* switch 1 */
        fn_80074960(&sp14, arg2, 6);
block_28:
        var_r3_2 = fn_8008489C(arg3);
        if (var_r3_2 > 0x5DC) {
            return -2;
        }
        if ((s32) (var_r3_2 + 0xE) < 0x3C) {
            var_r3_2 = 0x2E;
        }
        temp_r27 = var_r3_2 + 0xE;
        FIELD(var_r30, s8 **, 0xC) = fn_800A19BC(temp_r27);
        if ((s8 *) FIELD(var_r30, s8 **, 0xC) == NULL) {
            return 0;
        }
        fn_80074960(&sp1A, var_r30 + 6, 6);
        sp20 = FIELD(temp_r29, u16 *, 6);
        fn_80074960(FIELD(var_r30, s8 **, 0xC), &sp14, 0xE);
        fn_800848F0(FIELD(var_r30, s8 **, 0xC) + 0xE, arg3);
        temp_r12 = FIELD((FIELD(lbl_804A2220, s32 *, 8) + (FIELD(temp_r29, s16 *, 4) * 0x1C)), s32 (**)(s16, s8 *, s16), 0x18);
        if (temp_r12 != NULL) {
            temp_r12(FIELD(var_r30, s16 *, 4), FIELD(var_r30, s8 **, 0xC), temp_r27);
            return 0;
        }
        fn_800A1790(FIELD(var_r30, s8 **, 0xC));
        return -0x111;
    case 1:                                         /* switch 1 */
        fn_80074940(&sp14, 0xFF, 6);
        goto block_28;
    case 2:                                         /* switch 1 */
        temp_r0 = FIELD(temp_r29, u16 *, 6);
        switch (temp_r0) {                          /* switch 2; irregular */
        case 2048:                                  /* switch 2 */
            sp14 = 1;
            sp15 = 0;
            sp16 = 5;
            sp17 = FIELD(arg2, u8 *, 1) & 0x7F;
            sp18 = FIELD(arg2, u8 *, 2);
            sp19 = FIELD(arg2, u8 *, 3);
            goto block_28;
        case -31011:                                /* switch 2 */
            sp14 = 0x33;
            sp15 = 0x33;
            sp16 = FIELD(arg2, u8 *, 0xC);
            sp17 = FIELD(arg2, u8 *, 0xD);
            sp18 = FIELD(arg2, u8 *, 0xE);
            sp19 = FIELD(arg2, u8 *, 0xF);
            goto block_28;
        default:                                    /* switch 2 */
            return -2;
        }
        break;
    default:                                        /* switch 1 */
        return -2;
    }
}

s32 fn_80083E78(s16 arg0) {
    u8 *temp_r6;

    if ((arg0 < 0) || (arg0 >= (s16) FIELD(lbl_804A2220, s16 *, 4))) {
        return -0x111;
    }
    temp_r6 = (u8 *) (FIELD(lbl_804A2220, s32 *, 0x10) + (arg0 * 0x10));
    if ((s16) FIELD(temp_r6, s16 *, 0) == 0) {
        return -2;
    }
    if ((s32) FIELD(temp_r6, u16 *, 6) != 0x800) {
        return -2;
    }
    if ((s16) FIELD(temp_r6, s16 *, 8) >= 0) {
        return fn_80082344();
    }
    return -2;
}

s32 fn_80083F0C(s16 arg0, s32 arg1) {
    s16 var_r5;
    u8 *var_r31;

    if ((arg0 < 0) || (arg0 >= (s16) FIELD(lbl_804A2220, s16 *, 4))) {
        return -0x111;
    }
    var_r31 = FIELD(lbl_804A2220, u8 **, 0x14);
    var_r5 = 0;
loop_7:
    if (var_r5 >= (s16) FIELD(lbl_804A2220, s16 *, 6)) {
        return -2;
    }
    if ((u32) (var_r31 + 0xA) == (u32) (arg1 - 0xE)) {
        OSDisableInterrupts();
        FIELD(var_r31, s16 *, 0) = 0;
        FIELD(var_r31, s16 *, 2) = 0;
        FIELD(var_r31, s16 *, 4) = 0;
        FIELD(var_r31, s16 *, 6) = 0;
        FIELD(var_r31, s16 *, 8) = 0;
        OSRestoreInterrupts();
        return 0;
    }
    var_r5 += 1;
    var_r31 += 0x5F8;
    goto loop_7;
}

s32 fn_80083FB8(s16 arg0, s16 arg1, u8 *arg2) {
    u8 sp15;
    u8 sp14;
    u8 sp13;
    u8 sp12;
    s8 sp11;
    s8 sp10;
    u16 temp_r3;
    u8 *temp_r6;
    u8 *temp_r7;

    if ((arg0 < 0) || (arg0 >= (s16) FIELD(lbl_804A2220, s16 *, 4))) {
        return -0x111;
    }
    temp_r7 = (u8 *) (FIELD(lbl_804A2220, s32 *, 0x10) + (arg0 * 0x10));
    if ((s16) FIELD(temp_r7, s16 *, 0) == 0) {
        return -2;
    }
    temp_r3 = FIELD(temp_r7, u16 *, 6);
    if ((temp_r3 == 0x800) || (temp_r3 == -0x7923U)) {
        temp_r6 = (u8 *) (FIELD(lbl_804A2220, s32 *, 8) + (FIELD(temp_r7, s16 *, 4) * 0x1C));
        if (((s32 (*)(s16, s8 *)) FIELD(temp_r6, s32 (**)(s16, s8 *), 0xC)) == NULL) {
            return -0x111;
        }
        if (temp_r3 == 0x800) {
            sp10 = 1;
            sp11 = 0;
            sp12 = 5;
            sp13 = FIELD(arg2, u8 *, 1) & 0x7F;
            sp14 = FIELD(arg2, u8 *, 2);
            sp15 = FIELD(arg2, u8 *, 3);
        } else {
            sp10 = 0x33;
            sp11 = 0x33;
            sp12 = FIELD(arg2, u8 *, 0xC);
            sp13 = FIELD(arg2, u8 *, 0xD);
            sp14 = FIELD(arg2, u8 *, 0xE);
            sp15 = FIELD(arg2, u8 *, 0xF);
        }
        switch (arg1) {                             /* irregular */
        case 1:
            return FIELD(temp_r6, s32 (**)(s16, s8 *), 0xC)(FIELD(temp_r7, s16 *, 4), &sp10);
        case 2:
            return FIELD(temp_r6, s32 (**)(s16, s8 *), 0x10)(FIELD(temp_r7, s16 *, 4), &sp10);
        default:
            return -2;
        }
    } else {
        return -2;
    }
}

s32 fn_80084110(s16 arg0, s16 arg1, s32 arg2) {
    u16 temp_r6;
    u8 *temp_r7;

    if ((arg0 < 0) || (arg0 >= (s16) FIELD(lbl_804A2220, s16 *, 4))) {
        return -0x111;
    }
    temp_r7 = (u8 *) (FIELD(lbl_804A2220, s32 *, 0x10) + (arg0 * 0x10));
    if ((s16) FIELD(temp_r7, s16 *, 0) == 0) {
        return -2;
    }
    temp_r6 = FIELD(temp_r7, u16 *, 6);
    switch ((s32) temp_r6) {                        /* switch 1; irregular */
    case 0x800:                                     /* switch 1 */
        if ((s16) FIELD(temp_r7, s16 *, 8) < 0) {
            return -2;
        }
        switch (arg1) {                             /* switch 2; irregular */
        case 1:                                     /* switch 2 */
            return fn_80082274(arg2);
        case 2:                                     /* switch 2 */
            return fn_80082254(arg2);
        default:                                    /* switch 2 */
            return -2;
        }
        break;
    case 0x86DD:                                    /* switch 1 */
        return 0;
    default:                                        /* switch 1 */
        return -2;
    }
}

s32 fn_800841EC(s16 arg0, s32 arg1) {
    s16 var_r3;
    u8 *temp_r8;
    u8 *var_r6;

    if ((arg0 < 0) || (arg0 >= (s16) FIELD(lbl_804A2220, s16 *, 4))) {
        return -0x111;
    }
    temp_r8 = (u8 *) (FIELD(lbl_804A2220, s32 *, 0x10) + (arg0 * 0x10));
    if ((s16) FIELD(temp_r8, s16 *, 0) == 0) {
        return -2;
    }
    var_r6 = FIELD(lbl_804A2220, u8 **, 0xC);
    var_r3 = FIELD(lbl_804A2220, s16 *, 2);
loop_10:
    if (var_r3 <= 0) {
        var_r6 = NULL;
    } else if (((s16) FIELD(var_r6, s16 *, 0) != 0) && ((s16) FIELD(var_r6, s16 *, 2) == (s16) FIELD(temp_r8, s16 *, 2))) {

    } else {
        var_r3 -= 1;
        var_r6 += 0x10;
        goto loop_10;
    }
    if (var_r6 == NULL) {
        return -2;
    }
    if ((u32) FIELD((FIELD(lbl_804A2220, s32 *, 8) + (FIELD(temp_r8, s16 *, 4) * 0x1C)), u32 *, 0x14) != 0U) {
        fn_80074960((void*)(arg1), (const void*)(var_r6 + 6), (u32)(6));
        return 0;
    }
    return -0x111;
}

s32 fn_800842DC(s16 arg0) {
    s16 var_r4;
    u8 *temp_r5;
    u8 *var_r3;

    if ((arg0 < 0) || (arg0 >= (s16) FIELD(lbl_804A2220, s16 *, 4))) {
        return -0x111;
    }
    temp_r5 = (u8 *) (FIELD(lbl_804A2220, s32 *, 0x10) + (arg0 * 0x10));
    if ((s16) FIELD(temp_r5, s16 *, 0) == 0) {
        return -2;
    }
    var_r3 = FIELD(lbl_804A2220, u8 **, 0xC);
    var_r4 = FIELD(lbl_804A2220, s16 *, 2);
loop_10:
    if (var_r4 <= 0) {
        var_r3 = NULL;
    } else if (((s16) FIELD(var_r3, s16 *, 0) != 0) && ((s16) FIELD(var_r3, s16 *, 2) == (s16) FIELD(temp_r5, s16 *, 2))) {

    } else {
        var_r4 -= 1;
        var_r3 += 0x10;
        goto loop_10;
    }
    if (var_r3 == NULL) {
        return -2;
    }
    return 6;
}

s32 fn_8008437C(s16 arg0) {
    if ((arg0 < 0) || (arg0 >= (s16) FIELD(lbl_804A2220, s16 *, 4))) {
        return -0x111;
    }
    if (FIELD((u8 *)FIELD(lbl_804A2220, s32 *, 0x10) + (arg0 * 0x10), s16 *, 0) == 0) {
        return -2;
    }
    return 0x5DC;
}

s32 fn_800843CC(s16 arg0) {
    s32 (*temp_r12)(u16);
    u8 *temp_r30;

    if ((arg0 < 0) || (arg0 >= (s16) FIELD(lbl_804A2220, s16 *, 4))) {
        return -0x111;
    }
    temp_r30 = (u8 *) (FIELD(lbl_804A2220, s32 *, 0x10) + (arg0 * 0x10));
    if ((s16) FIELD(temp_r30, s16 *, 0) == 0) {
        return -2;
    }
    if ((s16) FIELD(temp_r30, s16 *, 8) >= 0) {
        fn_80082294();
    }
    temp_r12 = FIELD((FIELD(lbl_804A2220, s32 *, 8) + (FIELD(temp_r30, s16 *, 4) * 0x1C)), s32 (**)(u16), 8);
    if (temp_r12 != NULL) {
        temp_r12(FIELD(temp_r30, u16 *, 6));
    }
    FIELD(temp_r30, s16 *, 0) = 0;
    FIELD(temp_r30, s16 *, 2) = 0;
    FIELD(temp_r30, s16 *, 4) = 0;
    FIELD(temp_r30, u16 *, 6) = 0U;
    FIELD(temp_r30, s16 *, 8) = 0;
    FIELD(temp_r30, s32 *, 0xC) = 0;
    return 0;
}

s16 fn_80084498(s16 arg0, u16 arg1, s32 arg2, s32 arg3) {
    s16 (*temp_r12)(u16);
    s16 (*temp_r12_2)(s16, void *);
    s16 *var_r26;
    s16 *var_r4;
    s16 temp_r25;
    s16 var_r3;
    s16 var_r5;
    s16 var_r8;
    s16 var_r8_2;
    u8 *temp_r24;
    u8 *var_r27;

    var_r27 = FIELD_B(lbl_804A2220, u8 **, 0xC);
    var_r8 = FIELD_B(lbl_804A2220, s16 *, 2);
loop_5:
    if (var_r8 <= 0) {
        var_r27 = NULL;
    } else if (((s16) FIELD_B(var_r27, s16 *, 0) != 0) && ((s16) FIELD_B(var_r27, s16 *, 2) == arg0)) {

    } else {
        var_r8 -= 1;
        var_r27 += 0x10;
        goto loop_5;
    }
    if (var_r27 == NULL) {
        return -0x111;
    }
    if ((arg1 != 0x800) && (arg1 != -0x7923U) && (arg1 != 0x806)) {
        return -2;
    }
    var_r8_2 = FIELD_B(lbl_804A2220, s16 *, 4);
    var_r26 = FIELD_B(lbl_804A2220, s16 **, 0x10);
    var_r5 = var_r8_2;
    var_r4 = var_r26;
loop_19:
    if (var_r5 <= 0) {
        var_r4 = NULL;
    } else if (((s16) FIELD_B(var_r4, s16 *, 0) != 0) && ((s16) FIELD_B(var_r4, s16 *, 4) == (s16) FIELD_B(var_r27, s16 *, 4)) && ((u16) FIELD_B(var_r4, u16 *, 6) == arg1)) {

    } else {
        var_r5 -= 1;
        var_r4 += 0x10;
        goto loop_19;
    }
    if (var_r4 != NULL) {
        return -2;
    }
loop_27:
    if (var_r8_2 <= 0) {
        var_r26 = NULL;
    } else if ((s16) *var_r26 == 0) {

    } else {
        var_r8_2 -= 1;
        var_r26 += 0x10;
        goto loop_27;
    }
    if (var_r26 == NULL) {
        return -0x111;
    }
    FIELD_B(var_r26, s16 *, 0) = 1;
    FIELD_B(var_r26, u16 *, 6) = arg1;
    FIELD_B(var_r26, s16 *, 2) = arg0;
    FIELD_B(var_r26, s16 *, 4) = (s16) FIELD_B(var_r27, s16 *, 4);
    temp_r24 = (u8 *) (FIELD_B(lbl_804A2220, s32 *, 8) + (FIELD_B(var_r27, s16 *, 4) * 0x1C));
    temp_r12 = FIELD_B(temp_r24, s16 (**)(u16), 4);
    temp_r25 = (s16) ((s32) (var_r26 - FIELD_B(lbl_804A2220, s16 **, 0x10)) / 16);
    if (temp_r12 != NULL) {
        var_r3 = temp_r12(arg1);
        if (var_r3 < 0) {
            goto block_46;
        }
        temp_r12_2 = FIELD_B(temp_r24, s16 (**)(s16, void *), 0x14);
        if (temp_r12_2 != NULL) {
            var_r3 = temp_r12_2(FIELD_B(var_r27, s16 *, 4), var_r27 + 6);
            if (var_r3 == 6) {
                if ((s32) arg1 != 0x800) {
                    FIELD_B(var_r26, s16 *, 8) = -1;
                    goto block_45;
                }
                fn_80081C8C(arg0);
                var_r3 = fn_80082364(arg0, temp_r25, 1, arg1, 6, var_r27 + 6, arg2, arg3);
                if (var_r3 < 0) {
                    goto block_46;
                }
                FIELD_B(var_r26, s16 *, 8) = var_r3;
block_45:
                return temp_r25;
            }
            goto block_46;
        }
        var_r3 = -0x111;
        goto block_46;
    }
    var_r3 = -0x111;
block_46:
    FIELD_B(var_r26, s16 *, 0) = 0;
    FIELD_B(var_r26, u16 *, 6) = 0U;
    return var_r3;
}

s32 fn_800846F4(s16 arg0, u8 *arg1) {
    u8 sp10[0x6];
    s16 (*temp_r12)(u8 *);
    s16 var_r4;
    u8 *var_r6;

    var_r6 = FIELD(lbl_804A2220, u8 **, 0xC);
    var_r4 = FIELD(lbl_804A2220, s16 *, 2);
loop_5:
    if (var_r4 <= 0) {
        var_r6 = NULL;
    } else if (((s16) FIELD(var_r6, s16 *, 0) != 0) && ((s16) FIELD(var_r6, s16 *, 2) == arg0)) {

    } else {
        var_r4 -= 1;
        var_r6 += 0x10;
        goto loop_5;
    }
    if (var_r6 == NULL) {
        return -0x111;
    }
    temp_r12 = FIELD((FIELD(lbl_804A2220, s32 *, 8) + (FIELD(var_r6, s16 *, 4) * 0x1C)), s16 (**)(u8 *), 0x14);
    if (temp_r12 != NULL) {
        if (temp_r12(sp10) != 6) {
            return -0x111;
        }
        FIELD(arg1, s8 *, 0) = (s8) ((*(u8 *)sp10) | 2);
        FIELD(arg1, u8 *, 1) = (*(u8 *)(sp10 + 0x1));
        FIELD(arg1, u8 *, 2) = (*(u8 *)(sp10 + 0x2));
        FIELD(arg1, s8 *, 3) = 0xFF;
        FIELD(arg1, s8 *, 4) = 0xFE;
        FIELD(arg1, u8 *, 5) = (*(u8 *)(sp10 + 0x3));
        FIELD(arg1, u8 *, 6) = (*(u8 *)(sp10 + 0x4));
        FIELD(arg1, u8 *, 7) = (*(u8 *)(sp10 + 0x5));
        return 0;
    }
    return -0x111;
}
