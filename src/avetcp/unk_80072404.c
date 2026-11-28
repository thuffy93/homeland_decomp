/* AVE-TCP: unk_80072404 (m2c draft; see docs/avetcp.md). Names are placeholders.
 * NONMATCHING: m2c draft. */
#include "avetcp/avetcp.h"

/* still largely m2c output: fields are reached by offset */
#define FIELD(expr, type_ptr, offset) (((type_ptr)(expr))[(offset) / sizeof(*(type_ptr)0)])
#define FIELD_B(expr, type_ptr, offset) (*(type_ptr)((s8*)(expr) + (offset)))

extern s16 lbl_804D6AB0;
extern s16 lbl_804D8B14;
extern s32 lbl_804D8AE8;
extern s32 lbl_804D8AEC;
extern s32 lbl_804D8AF0;
extern s32 lbl_804D8AF4;
extern s32 lbl_804D8AF8;
extern s32 lbl_804D8AFC;
extern s32 lbl_804D8B00;
extern s32 lbl_804D8B04;
extern s32 lbl_804D8B10;
extern u8 lbl_8048E4F8[];
extern void *lbl_804A1FE8[]; /* the PPP lock */
extern s32 lbl_804D8B08[2];
extern const char lbl_804D9F00[3];

s32 OSInitMessageQueue();
s32 OSIsThreadSuspended();
s32 OSReceiveMessage();
s32 OSSendMessage();
s32 fn_80074188();
s32 fn_800741A8();
s32 fn_800741C8();
s16 fn_80074290();
s32 fn_800743CC();
s32 fn_80074508();
s32 fn_80074528();
s32 fn_80074548();
s32 fn_8007456C();
s32 fn_800745A8();
s32 fn_800745C8();
s16 fn_80074614();
u32 fn_800748E0();
s32 fn_80074940();
s16 fn_800A40AC(s16 n);
s16 fn_800A40E0();
s16 fn_800A4114();
s16 fn_800A4318(s16 n, u8 *frame, s16 len);
s32 fn_800A4464(s16 n);
s16 fn_800A45AC();
s32 fn_800A6920();
s32 fn_800A6F1C();
s32 fn_800A7084();
s32 fn_800A7260();
s32 fn_800A77F0();
s32 fn_800A7C04();
s32 fn_800A7DA0();
s32 fn_800A7F20();
s32 fn_800A8014();
s32 fn_800A80C0();
s32 fn_800A815C();
s32 fn_800A8200();
s32 fn_800A8250();

s32 fn_80072404(void);
void fn_800724A8(void);
s32 *fn_80072544(void);
u16 fn_8007261C(s32 arg0, s32 arg1);
void fn_80072724(s32 arg0);
void fn_8007272C(s32 arg0);
s32 fn_8007275C(void);
s32 fn_800727C8(s16 arg1);
s32 fn_80072840(s32 arg0, s32 arg1, s32 arg2, s32 arg3, s32 arg4);
s32 fn_80072A34(s32 arg0);
void fn_80072A7C(void);
s32 fn_80072A80(void);
s32 fn_80072B0C(u8 *arg0);
s32 fn_80072B1C(s32 arg0, s32 arg1, u16 *arg2);
s32 fn_80072BB4(u16 arg0, s32 arg1);
void fn_80072C28(void);
s32 fn_80072D04(u8 *arg0);
u32 fn_80072ECC(u8 *arg0, s32 arg1, u32 arg2);

s32 fn_80072404(void) {
    s16 temp_r3;

    if ((s16) lbl_804D8B14 == 0) {
        return -1;
    }
    if (lbl_804D6AB0 < 0) {
        return -1;
    }
    temp_r3 = fn_800A40AC(lbl_804D6AB0);
    switch (temp_r3) {
    case 1:
        return 0xE;
    case 2:
        return 0xF;
    case 3:
        return 0x10;
    case 4:
        return 0x11;
    case 5:
        return 0x12;
    default:
        return 0;
    }
}

typedef struct AveSend {
    s32 mDev;
    s32 mLeft;
} AveSend;

void fn_800724A8(void) {
    s32 spC;
    s32 fill; /* stack filler: spC sits at 0xC in the original */
    AveSend *t;

loop_1:
    t = (AveSend *) fn_80072544();
    if (t == NULL) {
        fn_80074548();
        goto loop_1;
    }
loop_3:
    if (fn_800A7C04() != 0) {
        goto retry;
    }
    if (fn_800A77F0(t->mDev, t->mLeft, fn_8007272C) == 1) {
        goto receive;
    }
retry:
    fn_80074508();
    goto loop_3;
receive:
    do {
        OSReceiveMessage(lbl_8048E4F8, &spC, 1);
        t->mLeft -= spC;
    } while (t->mLeft > 0);
    fn_80074508();
    goto loop_1;
}

s32 *fn_80072544(void) {
    s32 temp_r4;

    fn_800741A8(lbl_804D8AEC);
    lbl_804D8B00 -= lbl_804D8B04;
    if ((s32) lbl_804D8B00 <= 0) {
        lbl_804D8B00 = 0;
        lbl_804D8B04 = 0;
        fn_80074188(lbl_804D8AEC);
        return NULL;
    }
    temp_r4 = lbl_804D8AFC;
    if ((s32) (temp_r4 + lbl_804D8B00) >= (s32) lbl_804D8AF4) {
        lbl_804D8B04 = lbl_804D8AF4 - temp_r4;
    } else {
        lbl_804D8B04 = lbl_804D8B00;
    }
    if ((s32) lbl_804D8B04 > 0x200) {
        lbl_804D8B04 = 0x200;
    }
    lbl_804D8AFC += lbl_804D8B04;
    if ((s32) lbl_804D8AFC >= (s32) lbl_804D8AF4) {
        lbl_804D8AFC = 0;
    }
    lbl_804D8B08[0] = (s32) (lbl_804D8AF0 + temp_r4);
    lbl_804D8B08[1] = (s32) lbl_804D8B04;
    fn_80074188(lbl_804D8AEC);
    return lbl_804D8B08;
}

u16 fn_8007261C(s32 arg0, s32 arg1) {
    s32 unused0; /* frame filler */
    s32 temp_r0;
    s32 temp_r31;
    s32 temp_r30;
    s32 temp_r29;

    temp_r29 = lbl_804D8AE8;
    fn_800741A8(lbl_804D8AEC);
    if ((s32) (lbl_804D8AF4 - lbl_804D8B00) < arg1) {
        fn_80074188(lbl_804D8AEC);
        if (OSIsThreadSuspended(temp_r29) == 1) {
            fn_80074528(lbl_804D8AE8);
        }
        return 0;
    }
    temp_r0 = lbl_804D8AF8 + arg1;
    if (temp_r0 >= (s32) lbl_804D8AF4) {
        temp_r30 = temp_r0 - lbl_804D8AF4;
        temp_r31 = arg1 - temp_r30;
        fn_80074960((void*)(lbl_804D8AF0 + lbl_804D8AF8), (const void*)(arg0), (u32)(temp_r31));
        fn_80074960((void*)(lbl_804D8AF0), (const void*)(arg0 + temp_r31), (u32)(temp_r30));
        lbl_804D8AF8 = temp_r30;
    } else {
        fn_80074960((void*)(lbl_804D8AF0 + lbl_804D8AF8), (const void*)(arg0), (u32)(arg1));
        lbl_804D8AF8 += arg1;
    }
    lbl_804D8B00 += arg1;
    fn_80074188(lbl_804D8AEC);
    if (OSIsThreadSuspended(temp_r29) == 1) {
        fn_80074528(lbl_804D8AE8);
    }
    return 1;
}

void fn_80072724(s32 arg0) {
    lbl_804D8B10 = arg0;
}

void fn_8007272C(s32 arg0) {
    OSSendMessage(lbl_8048E4F8, arg0, 0);
}

s32 fn_8007275C(void) {
    switch (lbl_804D8B10) {
    case 3:
        return 0;
    case 2:
        return 2;
    case 0:
        return 3;
    case 4:
        return -1;
    case 1:
        return 8;
    case 5:
        return 9;
    case 6:
        return 0xA;
    case 7:
        return 0xB;
    default:
        return 1;
    }
}

s32 fn_800727C8(s16 arg1) {
    s32 var_r4;

    switch (arg1) {                                 /* irregular */
    case 0:
        var_r4 = 1;
block_7:
        lbl_804D8B10 = 4;
        if (fn_800A7DA0(var_r4, fn_80072724) != 1) {
            return -1;
        }
        return 0;
    case 1:
        var_r4 = 2;
        goto block_7;
    default:
        return -1;
    }
}

s32 fn_80072840(s32 arg0, s32 arg1, s32 arg2, s32 arg3, s32 arg4) {
    s32 var_r31;
    s32 temp_r3_2;
    s32 var_r0;
    s32 var_r0_2;
    s32 var_r0_3;
    s32 var_r30;
    s32 var_r29;
    u32 temp_r3;

    var_r31 = 0 /* saved_reg_r31 */;
    var_r0 = 1;
    var_r29 = arg3;
    var_r30 = arg4;
    switch (arg0) {                                 /* switch 1; irregular */
    case 1:                                         /* switch 1 */
        var_r31 = 1;
        break;
    case 2:                                         /* switch 1 */
        var_r31 = 2;
        break;
    case 3:                                         /* switch 1 */
        var_r31 = 3;
        break;
    case 4:                                         /* switch 1 */
        var_r31 = 4;
        break;
    case 5:                                         /* switch 1 */
        var_r31 = 5;
        break;
    case 0:                                         /* switch 1 */
        var_r31 = 2;
        break;
    default:                                        /* switch 1 */
        var_r0 = 0;
        break;
    }
    if ((var_r0 != 0) && (fn_800A8014(var_r31) != 1)) {
        return -1;
    }
    var_r0_2 = 1;
    switch (arg1) {                                 /* switch 2; irregular */
    case 1:                                         /* switch 2 */
        var_r31 = 1;
        break;
    case 2:                                         /* switch 2 */
        var_r31 = 2;
        break;
    case 3:                                         /* switch 2 */
        var_r31 = 3;
        break;
    default:                                        /* switch 2 */
    case 0:                                         /* switch 2 */
        var_r0_2 = 0;
        break;
    }
    if ((var_r0_2 != 0) && (fn_800A80C0(var_r31) != 1)) {
        return -1;
    }
    var_r0_3 = 1;
    switch (arg2) {                                 /* switch 3; irregular */
    case 1:                                         /* switch 3 */
        var_r31 = 1;
        break;
    case 2:                                         /* switch 3 */
        var_r31 = 2;
        break;
    case 3:                                         /* switch 3 */
        var_r31 = 3;
        break;
    case 4:                                         /* switch 3 */
        var_r31 = 4;
        break;
    default:                                        /* switch 3 */
        var_r0_3 = 0;
        break;
    }
    if ((var_r0_3 != 0) && (fn_800A815C(var_r31) != 1)) {
        return -1;
    }
loop_56:
    if (var_r29 == 0) {
        return 0;
    }
    temp_r3 = fn_800748E0(var_r30);
    if (temp_r3 > 0x3FU) {
        return -1;
    }
    temp_r3_2 = fn_800A6F1C(var_r30);
    if ((temp_r3_2 != 1) && (temp_r3_2 != -8)) {
        return -1;
    }
    var_r30 = temp_r3 + var_r30;
    var_r30 += 1;
    var_r29 -= 1;
    goto loop_56;
}

s32 fn_80072A34(s32 arg0) {
    s32 var_r3;

    if (arg0 == 0) {
        var_r3 = 1;
    } else {
        var_r3 = 2;
    }
    if (fn_800A8250(var_r3) == 1) {
        return 0;
    }
    return -1;
}

void fn_80072A7C(void) {

}

s32 fn_80072A80(void) {
    s32 sp8[7]; /* the link status block fn_800A8200 fills */

    if ((s16) lbl_804D8B14 != 0) {
        if (lbl_804D6AB0 < 0) {
            return 0;
        }
        fn_800A4114(0, 0, 0);
        if (fn_800A40E0(lbl_804D6AB0) == 4) {
            return 1;
        }
        return 0;
    }
    if (fn_800A8200(sp8) == 3) {
        return 1;
    }
    return 0;
}

s32 fn_80072B0C(u8 *arg0) {
    *(u16 *)arg0 = 0;
    return 0;
}

s32 fn_80072B1C(s32 arg0, s32 arg1, u16 *arg2) {
    s32 temp_r3;

    if ((s16) lbl_804D8B14 != 0) {
        if (lbl_804D6AB0 < 0) {
            return 6;
        }
        temp_r3 = fn_800A4114(arg1, arg0, arg2);
        if (temp_r3 != lbl_804D6AB0) {
            return 6;
        }
        goto block_8;
    }
    temp_r3 = fn_800A7260(arg1);
    if (temp_r3 < 0) {
        *arg2 = 0;
    } else {
        *arg2 = temp_r3;
    }
block_8:
    return 0;
}

s32 fn_80072BB4(u16 arg0, s32 arg1) {
    if ((s16) lbl_804D8B14 != 0) {
        if (lbl_804D6AB0 < 0) {
            return 5;
        }
        if (fn_800A4318(lbl_804D6AB0, (u8 *) arg1, arg0) < 0) {
            return 5;
        }
        goto block_7;
    }
    if (fn_8007261C(arg1, arg0) == 0) {
        return 5;
    }
block_7:
    return 0;
}

void fn_80072C28(void) {
    s32 var_r31;

    if ((s16) lbl_804D8B14 != 0) {
        if (lbl_804D6AB0 >= 0) {
            fn_800A4464(lbl_804D6AB0);
            var_r31 = 0;
loop_3:
            fn_800743CC(0xA);
            if ((fn_800A4114(0, 0, 0) >= 0) && (fn_800A40E0(lbl_804D6AB0) != -1)) {
                var_r31 += 1;
                if (var_r31 < 0x12C) {
                    goto loop_3;
                }
            }
            if (fn_800A40E0(lbl_804D6AB0) != -1) {
                fn_800A4464(lbl_804D6AB0);
            }
            lbl_804D6AB0 = -1;
            goto block_10;
        }
    } else {
        fn_8007456C(lbl_804D8AE8);
        fn_800745C8(lbl_804D8AE8);
        fn_800741C8(lbl_804D8AEC);
block_10:
        if ((u32) (fn_800A8200(0) - 2) <= 1U) {
            fn_800A7084();
        }
    }
}

/* Empties the receive ring (0: done, -1: no ring). */
static inline s16 RingReset(void) {
    if (((u32) lbl_804D8AF0 == 0U) || ((s32) lbl_804D8AF4 == 0)) {
        return -1;
    }
    lbl_804D8AF8 = 0;
    lbl_804D8AFC = 0;
    lbl_804D8B00 = 0;
    lbl_804D8B04 = 0;
    return 0;
}

typedef struct PppoeCfgArg { u8 unk0[0x1A]; s16 m1A; s32 *m1C; u32 m20; u32 m24; } PppoeCfgArg;

s32 fn_80072D04(u8 *arg0) {
    PppoeCfgArg *c = (PppoeCfgArg *) arg0;
    u8 *gb;
    s32 *temp_r0;
    u8 * var_r31;
    s16 var_r3;
    s32 temp_r31;

    gb = lbl_8048E4F8;
    if ((u32) lbl_804D8AF0 == 0U) {
        return 2;
    }
    if ((s16) c->m1A != 0) {
        lbl_804D8B14 = 1;
        fn_80074940(gb + 0x48, 0, 0x200);
        if ((u32) c->m20 != 0U) {
            fn_80074960((void*)(gb + 0x48), (const void*)(c->m20), (u32)(fn_800748E0(c->m20)));
        }
        if ((u32) c->m24 != 0U) {
            fn_80074960((void*)(gb + 0x148), (const void*)(c->m24), (u32)(fn_800748E0(c->m24)));
        }
        lbl_804D6AB0 = fn_800A45AC(gb + 0x48);
        if (lbl_804D6AB0 < 0) {
            return 2;
        }
        goto block_25;
    }
    lbl_804D8B14 = 0;
    if (RingReset() < 0) {
        return 2;
    }
    temp_r0 = c->m1C;
    if (temp_r0 != NULL) {
        var_r31 = (u8 *)temp_r0;
    } else {
        var_r31 = (u8 *) lbl_804D9F00;
    }
    fn_80074188(lbl_804A1FE8[0]);
    temp_r31 = fn_800A6920(var_r31);
    fn_800741A8(lbl_804A1FE8[0]);
    if (temp_r31 == 1) {
        fn_800A7F20(5);
        OSInitMessageQueue(gb, gb + 0x20, 0xA);
        if (fn_80074290(&lbl_804D8AEC) < 0) {
            return 2;
        }
        if (fn_80074614(fn_800724A8, &lbl_804D8AE8) < 0) {
            return 2;
        }
        fn_800745A8(lbl_804D8AE8);
block_25:
        return 0;
    }
    return 2;
}

u32 fn_80072ECC(u8 *arg0, s32 arg1, u32 arg2) {
    u32 temp_r3;

    lbl_804D8AF0 = arg1;
    lbl_804D8AF4 = FIELD(arg0, s32 *, 0x10);
    temp_r3 = arg1;
    temp_r3 += lbl_804D8AF4;
    if (temp_r3 > arg2) {
        lbl_804D8AF0 = 0;
        lbl_804D8AF4 = 0;
        return 0U;
    }
    return temp_r3;
}
