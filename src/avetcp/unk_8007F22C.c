/* AVE-TCP: unk_8007F22C (m2c draft; see docs/avetcp.md). Names are placeholders.
 * NONMATCHING: m2c draft. */
#include "avetcp/avetcp.h"

/* still largely m2c output: fields are reached by offset */
#define FIELD(expr, type_ptr, offset) (((type_ptr)(expr))[(offset) / sizeof(*(type_ptr)0)])
#define FIELD_B(expr, type_ptr, offset) (*(type_ptr)((s8*)(expr) + (offset)))

extern s16 lbl_804D8B5A;
extern s16 lbl_804D8B5C;
extern s16 lbl_804D8B5E;
extern s32 lbl_804D8BA0;
extern u8 lbl_804A0E20[];
extern u8 lbl_804A1FE8[];

s32 fn_800722AC();
s32 fn_800722B0();
s32 fn_80073DF8();
s32 fn_80074188();
s32 fn_800741A8();
s32 fn_800743CC();
s32 fn_80074920();
s32 fn_800761B8();
s32 fn_800762BC();
u16 fn_80079494();
s32 fn_800795E8();
s8 ** fn_8007975C();
s8 ** fn_8007C640();
u16 fn_8007C680();
u16 fn_8007C794();
u8 * fn_8007D5DC();
s32 fn_80080034();

s32 fn_8007F22C(u8 *arg0, s8 ***arg1, s16 arg2);
void fn_8007F944(u32 arg0);
s32 *fn_8007F94C(s16 arg0, s16 arg1);
void fn_8007FA20(void);
s32 fn_8007FA48(void);
s32 fn_8007FA74(void);
void fn_8007FA84(void);
void fn_8007FB00(void);
void fn_8007FBCC(u8 *arg0, s32 arg1);
void fn_8007FC38(u8 *arg0);
void fn_8007FC5C(u8 *arg0);
u32 fn_8007FCEC(u8 *arg0, u8 *arg1);
u16 **fn_8007FE90(u8 *arg0, s32 arg1, u8 *arg2);

s32 fn_8007F22C(u8 *arg0, s8 ***arg1, s16 arg2) {
    s32 sp84;
    u8 sp68[0x1C];
    u8 sp60[0x8];
    u8 sp40[0x20];
    u8 sp28[0x18];
    s16 temp_r22_2;
    s16 temp_r24_2;
    s16 var_r28;
    s32 temp_r24;
    s8 **temp_r3_2;
    s8 **temp_r3_4;
    s8 *temp_r3_3;
    s8 *temp_r3_5;
    u8 * var_r25;
    u8 * var_r3;
    u8 * var_r3_2;
    u8 * var_r3_3;
    u8 * var_r3_4;
    u8 * var_r3_5;
    s8 *var_r3_6;
    u16 temp_r22;
    u16 temp_r26_3;
    u16 temp_r3;
    u16 temp_r4;
    u16 temp_r4_2;
    u8 *temp_r26;
    u8 *temp_r26_2;
    u8 *temp_r5;
    u8 *temp_r6;
    u8 *var_r22;
    u8 *var_r31;

    var_r25 = lbl_804A0E20 + 0x11B8;
    var_r28 = 0;
    temp_r26 = (u8 *) (FIELD(arg0, s32 *, 0) + (FIELD(arg0, u8 *, 0xA) * 0x8C));
    var_r31 = FIELD(temp_r26, u8 **, 4);
    var_r22 = temp_r26;
    temp_r24 = fn_800795E8(sp28, lbl_804A0E20);
    if (((*(u8 *)(sp28 + 0x16)) != 6) || ((*(u16 *)(sp28 + 0xC)) != 0) || ((*(u8 *)(sp28 + 0x12)) != 0)) {
        if ((*(u8 *)(sp28 + 0x16)) != 6) {
            FIELD(arg0, s32 *, 0x10) = (s32) (FIELD(arg0, s32 *, 0x10) + 1);
        } else {
            FIELD(arg0, s32 *, 0x14) = (s32) (FIELD(arg0, s32 *, 0x14) + 1);
        }
        *arg1 = fn_8007975C(sp28, *arg1, 1);
        return 0x40;
    }
    temp_r24_2 = temp_r24 + fn_8007FCEC((u8 *)((u8*)sp68), (u8 *)(arg1));
    if (((*(u8 *)(sp68 + 0x19)) != 0) || ((*(u8 *)(sp68 + 0x1A)) != 0) || ((*(u8 *)(sp68 + 0x18)) != 0) || ((*(u8 *)(sp68 + 0x16)) == 0)) {
        FIELD(arg0, s32 *, 0x14) = (s32) (FIELD(arg0, s32 *, 0x14) + 1);
        *arg1 = (s8 **)fn_8007FE90((u8 *)((u8*)sp68), (s32)(*arg1), (u8 *)(0));
        *arg1 = fn_8007975C(sp28, *arg1, 1);
        return 0x40;
    }
loop_12:
    if (((*(u32 *)sp28) != (u32) FIELD(var_r31, u32 *, 8)) || ((*(u32 *)(sp28 + 0x4)) != (u32) FIELD(var_r31, u32 *, 0xC)) || ((*(u16 *)sp68) != (u16) FIELD(var_r31, u16 *, 0x48)) || ((*(u16 *)(sp68 + 0x2)) != (u16) FIELD(var_r31, u16 *, 0x4A))) {
        if (var_r31 != temp_r26) {
            var_r22 = (u8 *) (var_r31);
            var_r31 = FIELD(var_r31, u8 **, 4);
            FIELD(arg0, s32 *, 0x20) = (s32) (FIELD(arg0, s32 *, 0x20) + 1);
            goto loop_12;
        }
        FIELD(arg0, s32 *, 0x24) = (s32) (FIELD(arg0, s32 *, 0x24) + 1);
        FIELD(arg0, u8 *, 0xA) = (u8) FIELD(var_r22, u8 *, 0);
        goto block_83;
    }
    if (var_r22 != temp_r26) {
        if (var_r31 == temp_r26) {
            FIELD(arg0, u8 *, 0xA) = (u8) FIELD(var_r22, u8 *, 0);
        } else {
            FIELD(var_r22, u8 **, 4) = (void *) FIELD(var_r31, u8 **, 4);
            FIELD(var_r31, u8 **, 4) = (void *) FIELD(temp_r26, u8 **, 4);
            FIELD(temp_r26, u8 **, 4) = var_r31;
        }
    }
    temp_r26_2 = (u8 *) (var_r31 + 0x48);
    if (((*(u8 *)(sp28 + 0x13)) == (u8) FIELD(var_r31, u8 *, 0x1B)) && ((*(u8 *)(sp28 + 0x17)) == (u8) FIELD(var_r31, u8 *, 0x1F)) && ((*(u16 *)(sp28 + 0x14)) == (u8) FIELD(var_r31, u8 *, 0x1C)) && ((*(u8 *)(sp28 + 0x11)) == (u8) FIELD(var_r31, u8 *, 0x19)) && ((*(u8 *)(sp28 + 0x15)) == (u8) FIELD(var_r31, u8 *, 0x1D)) && ((*(u8 *)(sp68 + 0x1B)) == (u8) FIELD(var_r31, u8 *, 0x63)) && (((*(u8 *)(sp28 + 0x17)) == 0) || (fn_80074920(sp40, var_r31 + 0x20) == 0)) && (((*(u8 *)(sp68 + 0x1B)) == 0) || (fn_80074920(&sp84, var_r31 + 0x64) == 0))) {
        if ((*(u8 *)(sp68 + 0x15)) != 0) {
            if (((*(u16 *)(sp68 + 0x10)) >= 0x100U) || ((*(u16 *)(sp68 + 0x10)) == 0)) {
                FIELD(lbl_804A0E20, s8 *, 0x11B8) = 0;
                var_r3 = fn_8007D5DC(var_r25 + 1);
            } else {
                FIELD(lbl_804A0E20, s8 *, 0x11B8) = (s8) (*(u16 *)(sp68 + 0x10));
                var_r3 = var_r25 + 1;
            }
            var_r25 = var_r3;
            var_r28 = 1;
            goto block_40;
        }
        if ((*(u16 *)(sp68 + 0x10)) == (u16) FIELD(temp_r26_2, u16 *, 0x10)) {
block_40:
            temp_r4 = (*(u16 *)(sp68 + 0xC)) - FIELD(temp_r26_2, u16 *, 0xC);
            if (temp_r4 != 0) {
                if ((temp_r4 >= 0x100U) || (temp_r4 == 0)) {
                    *var_r25 = 0;
                    var_r3_2 = fn_8007D5DC(var_r25 + 1, temp_r4);
                } else {
                    *var_r25 = (s8) temp_r4;
                    var_r3_2 = var_r25 + 1;
                }
                var_r25 = var_r3_2;
                var_r28 |= 2;
            }
            temp_r22 = (*(u16 *)(sp68 + 0x8)) - FIELD(temp_r26_2, s32 *, 8);
            if (temp_r22 != 0) {
                if (temp_r22 <= -1U) {
                    if ((temp_r22 >= 0x100U) || (temp_r22 == 0)) {
                        *var_r25 = 0;
                        var_r3_3 = fn_8007D5DC(var_r25 + 1, temp_r22);
                    } else {
                        *var_r25 = (s8) temp_r22;
                        var_r3_3 = var_r25 + 1;
                    }
                    var_r25 = var_r3_3;
                    var_r28 |= 4;
                    goto block_53;
                }
                goto block_83;
            }
block_53:
            temp_r26_3 = (*(u16 *)(sp68 + 0x4)) - FIELD(temp_r26_2, s32 *, 4);
            if (temp_r26_3 != 0) {
                if (temp_r26_3 <= -1U) {
                    if ((temp_r26_3 >= 0x100U) || (temp_r26_3 == 0)) {
                        *var_r25 = 0;
                        var_r3_4 = fn_8007D5DC(var_r25 + 1, temp_r26_3);
                    } else {
                        *var_r25 = (s8) temp_r26_3;
                        var_r3_4 = var_r25 + 1;
                    }
                    var_r25 = var_r3_4;
                    var_r28 |= 8;
                    goto block_60;
                }
                goto block_83;
            }
block_60:
            if ((u32) var_r28 <= 0xFU) {
                switch (var_r28) {
                case 1: case 2: case 3: case 4: case 5: case 6: case 7: case 9: case 10: case 13: case 14:
                    goto block_70;
                case 11: case 15:
                    goto block_83;
                case 0:
                    temp_r3 = FIELD(var_r31, u16 *, 0x10);
                    if ((*(u16 *)(sp28 + 0x8)) != temp_r3) {
                        if ((s32) temp_r3 != temp_r24_2) {
                            goto block_83;
                        }
                        goto block_70;
                    }
                    goto block_83;
                case 12:
                    if ((temp_r26_3 == temp_r22) && (temp_r26_3 == (u32) (FIELD(var_r31, u16 *, 0x10) - temp_r24_2))) {
                        var_r25 = lbl_804A0E20 + 0x11B8;
                        var_r28 = 0xB;
                    }
                    goto block_70;
                case 8:
                    if (temp_r26_3 == (u32) (FIELD(var_r31, u16 *, 0x10) - temp_r24_2)) {
                        var_r28 = 0xF;
                        var_r25 = lbl_804A0E20 + 0x11B8;
                    }
                    goto block_70;
                }
            } else {
block_70:
                temp_r4_2 = (*(u16 *)(sp28 + 0xA)) - FIELD(var_r31, u16 *, 0x12);
                if (temp_r4_2 != 1) {
                    if ((temp_r4_2 >= 0x100U) || (temp_r4_2 == 0)) {
                        *var_r25 = 0;
                        var_r3_5 = fn_8007D5DC(var_r25 + 1, temp_r4_2);
                    } else {
                        *var_r25 = (s8) temp_r4_2;
                        var_r3_5 = var_r25 + 1;
                    }
                    var_r25 = var_r3_5;
                    var_r28 |= 0x20;
                }
                if ((*(u8 *)(sp68 + 0x17)) != 0) {
                    var_r28 |= 0x10;
                }
                temp_r5 = (u8 *) (var_r31 + 0x40);
                FIELD(var_r31, u32 *, 8) = (*(u32 *)sp28);
                FIELD(var_r31, u32 *, 0xC) = (*(u32 *)(sp28 + 0x4));
                FIELD(var_r31, u16 *, 0x10) = (s32) (*(u16 *)(sp28 + 0x8));
                FIELD(var_r31, s32 *, 0x14) = (s32) (*(u16 *)(sp28 + 0xC));
                FIELD(var_r31, s32 *, 0x18) = (s32) (*(u16 *)(sp28 + 0x10));
                FIELD(var_r31, u8 *, 0x1C) = (s32) (*(u16 *)(sp28 + 0x14));
                FIELD(var_r31, s32 *, 0x20) = (*(s32 *)sp40);
                FIELD(var_r31, s32 *, 0x24) = (*(s32 *)(sp40 + 0x4));
                FIELD(var_r31, s32 *, 0x28) = (*(s32 *)(sp40 + 0x8));
                FIELD(var_r31, s32 *, 0x2C) = (*(s32 *)(sp40 + 0xC));
                FIELD(var_r31, s32 *, 0x30) = (*(s32 *)(sp40 + 0x10));
                FIELD(var_r31, s32 *, 0x34) = (*(s32 *)(sp40 + 0x14));
                FIELD(var_r31, s32 *, 0x38) = (*(s32 *)(sp40 + 0x18));
                FIELD(var_r31, s32 *, 0x3C) = (*(s32 *)(sp40 + 0x1C));
                FIELD(var_r31, s32 *, 0x40) = (*(s32 *)sp60);
                FIELD(var_r31, s32 *, 0x44) = (*(s32 *)(sp60 + 0x4));
                M2C_STRUCT_COPY((s32) temp_r5 + 8, (s32) sp60 + 8, 0x40);
                FIELD((temp_r5 + 0x40), s32 *, 8) = (s32) FIELD((sp60 + 0x40), s32 *, 8);
                temp_r22_2 = var_r25 - (lbl_804A0E20 + 0x11B8);
                if ((arg2 == 0) || ((u8) FIELD(arg0, u8 *, 0xB) != (u8) FIELD(var_r31, u8 *, 0))) {
                    temp_r3_2 = fn_8007C640(*arg1, temp_r22_2 + 4);
                    *arg1 = temp_r3_2;
                    temp_r3_3 = *temp_r3_2;
                    FIELD(temp_r3_3, s8 *, 0) = var_r28 | 0x40;
                    FIELD(temp_r3_3, u8 *, 1) = (u8) FIELD(var_r31, u8 *, 0);
                    var_r3_6 = temp_r3_3 + 2;
                    FIELD(arg0, u8 *, 0xB) = (u8) FIELD(var_r31, u8 *, 0);
                } else {
                    temp_r3_4 = fn_8007C640(*arg1, temp_r22_2 + 3);
                    *arg1 = temp_r3_4;
                    temp_r3_5 = *temp_r3_4;
                    *temp_r3_5 = (s8) var_r28;
                    var_r3_6 = temp_r3_5 + 1;
                }
                fn_8007D5DC(var_r3_6, (*(u16 *)(sp68 + 0xE)));
                fn_80074960(var_r3_6, lbl_804A0E20 + 0x11B8, temp_r22_2);
                FIELD(arg0, s32 *, 0x1C) = (s32) (FIELD(arg0, s32 *, 0x1C) + 1);
                return 0x80;
            }
        } else {
            goto block_83;
        }
    } else {
block_83:
        temp_r6 = (u8 *) (var_r31 + 0x40);
        (*(u8 *)(sp28 + 0x16)) = FIELD(var_r31, u8 *, 0);
        FIELD(var_r31, u32 *, 8) = (*(u32 *)sp28);
        FIELD(var_r31, u32 *, 0xC) = (*(u32 *)(sp28 + 0x4));
        FIELD(var_r31, u16 *, 0x10) = (s32) (*(u16 *)(sp28 + 0x8));
        FIELD(var_r31, s32 *, 0x14) = (s32) (*(u16 *)(sp28 + 0xC));
        FIELD(var_r31, s32 *, 0x18) = (s32) (*(u16 *)(sp28 + 0x10));
        FIELD(var_r31, u8 *, 0x1C) = (s32) (*(u16 *)(sp28 + 0x14));
        FIELD(var_r31, s32 *, 0x20) = (*(s32 *)sp40);
        FIELD(var_r31, s32 *, 0x24) = (*(s32 *)(sp40 + 0x4));
        FIELD(var_r31, s32 *, 0x28) = (*(s32 *)(sp40 + 0x8));
        FIELD(var_r31, s32 *, 0x2C) = (*(s32 *)(sp40 + 0xC));
        FIELD(var_r31, s32 *, 0x30) = (*(s32 *)(sp40 + 0x10));
        FIELD(var_r31, s32 *, 0x34) = (*(s32 *)(sp40 + 0x14));
        FIELD(var_r31, s32 *, 0x38) = (*(s32 *)(sp40 + 0x18));
        FIELD(var_r31, s32 *, 0x3C) = (*(s32 *)(sp40 + 0x1C));
        FIELD(var_r31, s32 *, 0x40) = (*(s32 *)sp60);
        FIELD(var_r31, s32 *, 0x44) = (*(s32 *)(sp60 + 0x4));
        M2C_STRUCT_COPY((s32) temp_r6 + 8, (s32) sp60 + 8, 0x40);
        FIELD((temp_r6 + 0x40), s32 *, 8) = (s32) FIELD((sp60 + 0x40), s32 *, 8);
        FIELD(arg0, u8 *, 0xB) = (u8) FIELD(var_r31, u8 *, 0);
        FIELD(arg0, s32 *, 0x18) = (s32) (FIELD(arg0, s32 *, 0x18) + 1);
        *arg1 = (s8 **)fn_8007FE90((u8 *)((u8*)sp68), (s32)(*arg1), (u8 *)(0));
        *arg1 = fn_8007975C(sp28, *arg1, 1);
        return 0x70;
    }
}

void fn_8007F944(u32 arg0) {

}

/* VJ compression state (RFC 1144's struct slcompress). */
typedef struct VjCstate {
    /* 0x00 */ u8 mId;
    /* 0x04 */ struct VjCstate* mNext;
    /* 0x08 */ u8 unk8[0x84];
} VjCstate;

typedef struct VjComp {
    /* 0x000 */ VjCstate* mTstate; /* the send states (a ring) */
    /* 0x004 */ VjCstate* mRstate; /* the receive states */
    /* 0x008 */ u8 mTslotLimit;
    /* 0x009 */ u8 mRslotLimit;
    /* 0x00A */ u8 mLastRecv;
    /* 0x00B */ u8 mLastXmit;
    /* 0x00C */ u8 mFlags;
    /* 0x00D */ u8 unkD[0x2B];
    /* 0x038 */ VjCstate mRstates[16];
    /* 0x8F8 */ VjCstate mTstates[16];
} VjComp;

s32 *fn_8007F94C(s16 arg0, s16 arg1) {
    VjComp* comp = (VjComp*)lbl_804A0E20;
    VjCstate* tstate;
    s16 i;

    if (arg0 > 0 && arg0 <= 16) {
        comp->mRstate = comp->mRstates;
        comp->mRslotLimit = arg0 - 1;
    }
    if (arg1 > 0 && arg1 <= 16) {
        comp->mTstate = comp->mTstates;
        comp->mTslotLimit = arg1 - 1;
    }
    comp->mLastRecv = 0;
    comp->mLastXmit = 0xFF;
    comp->mFlags = 0xFF;
    if (arg1 > 0) {
        tstate = comp->mTstate;
        for (i = comp->mTslotLimit; i > 0; i--) {
            tstate[i].mId = i;
            tstate[i].mNext = &tstate[i - 1];
        }
        tstate[0].mNext = &tstate[comp->mTslotLimit];
        tstate[0].mId = 0;
    }
    return (s32 *)comp;
}

void fn_8007FA20(void) {
    fn_800722AC(lbl_804A1FE8);
}

s32 fn_8007FA48(void) {
    fn_800722B0(lbl_804A1FE8);
    return 0;
}

s32 fn_8007FA74(void) {
    lbl_804D8BA0 = 0;
    return 0;
}

void fn_8007FA84(void) {
loop_1:
    if ((s16) lbl_804D8B5C != 0) {
        fn_800741A8(FIELD(lbl_804A1FE8, s32 *, 0));
        fn_800761B8();
        fn_80074188(FIELD(lbl_804A1FE8, s32 *, 0));
        goto loop_1;
    }
    if ((s16) lbl_804D8B5E != 0) {
        fn_800741A8(FIELD(lbl_804A1FE8, s32 *, 0));
        fn_800762BC();
        fn_80074188(FIELD(lbl_804A1FE8, s32 *, 0));
        goto loop_1;
    }
    fn_800743CC(FIELD(lbl_804A1FE8, s16 *, 8));
    if ((s16) lbl_804D8B5A == 0) {
        goto loop_1;
    }
    fn_8007FB00();
    goto loop_1;
}

void fn_8007FB00(void) {
    s32 sp8;
    u8 temp_r5;
    u8 *var_r31;

    fn_800741A8(lbl_804A1FE8);
    fn_80080034();
    fn_80073DF8(&sp8);
    var_r31 = (u8 *) (lbl_804D8BA0);
loop_9:
    if (var_r31 != NULL) {
        temp_r5 = FIELD(var_r31, u8 *, 0x18);
        if ((temp_r5 == 1) && ((u32) (sp8 - FIELD(var_r31, s32 *, 0xC)) > (u32) FIELD(var_r31, u32 *, 8))) {
            if ((var_r31 != NULL) && (temp_r5 == 1)) {
                FIELD(var_r31, u8 *, 0x18) = 0U;
            }
            FIELD(var_r31, u8 *, 0x18) = 2U;
            if (((s32 (*)(s32)) FIELD(var_r31, s32 (**)(s32), 0x10)) != NULL) {
                FIELD(var_r31, u8 *, 0x18) = 0U;
                FIELD(var_r31, s32 (**)(s32), 0x10)(FIELD(var_r31, s32 *, 0x14));
            }
        }
        var_r31 = FIELD(var_r31, u8 **, 0);
        goto loop_9;
    }
    fn_80074188(lbl_804A1FE8);
}

/* A free-list node (the next pointer first, a busy flag at 0x18). */
typedef struct VjNode {
    /* 0x00 */ struct VjNode* mNext;
    /* 0x04 */ s32 m4;
    /* 0x08 */ u8 unk8[0x10];
    /* 0x18 */ u8 mBusy;
} VjNode;

void fn_8007FBCC(u8 *arg0, s32 arg1) {
    VjNode* n = (VjNode*)arg0;
    VjNode* p;

    if (n == NULL) {
        return;
    }
    n->m4 = arg1;
    if (*(VjNode**)&lbl_804D8BA0 == NULL) {
        *(VjNode**)&lbl_804D8BA0 = n;
        n->mNext = NULL;
    } else {
        for (p = *(VjNode**)&lbl_804D8BA0; p->mNext != NULL; p = p->mNext) {
            if (p == n) {
                n->mBusy = 0;
                return;
            }
        }
        p->mNext = n;
        n->mNext = NULL;
    }
    n->mBusy = 0;
}

void fn_8007FC38(u8 *arg0) {
    if (arg0 != NULL) {
        if ((u8) FIELD(arg0, u8 *, 0x18) != 1) {
            return;
        }
        FIELD(arg0, u8 *, 0x18) = 0U;
    }
}

void fn_8007FC5C(u8 *arg0) {
    u32 temp_r0_2;
    u8 temp_r0;

    if (arg0 != NULL) {
        temp_r0 = FIELD(arg0, u8 *, 0x18);
        if ((temp_r0 == 1) && (arg0 != NULL) && (temp_r0 == 1)) {
            FIELD(arg0, u8 *, 0x18) = 0U;
        }
        temp_r0_2 = FIELD(arg0, u32 *, 4);
        if (temp_r0_2 != 0U) {
            FIELD(arg0, u32 *, 8) = temp_r0_2;
            if ((u32) FIELD(arg0, u32 *, 8) == 0U) {
                FIELD(arg0, u32 *, 8) = 1U;
            }
            fn_80073DF8(arg0 + 0xC);
            if ((u32) FIELD(arg0, u32 *, 0x10) != 0U) {
                FIELD(arg0, u8 *, 0x18) = 1U;
            }
        }
    }
}

u32 fn_8007FCEC(u8 *arg0, u8 *arg1) {
    u8 sp14[0x14];
    s32 temp_cr0_lt;
    u32 temp_r31;
    u8 temp_r0;
    u8 temp_r3;
    u8 var_r5;
    u8 var_r6;
    u8 *var_r4;

    temp_cr0_lt = fn_8007C680(arg1, sp14, 0x14) < 0x14U;
    FIELD(arg0, u16 *, 0) = (*(u16 *)sp14);
    FIELD(arg0, u16 *, 2) = (*(u16 *)(sp14 + 0x2));
    FIELD(arg0, s32 *, 4) = (*(s32 *)(sp14 + 0x4));
    FIELD(arg0, s32 *, 8) = (*(s32 *)(sp14 + 0x8));
    FIELD(arg0, s8 *, 0x15) = (s8) ((*(u8 *)(sp14 + 0xD)) & 0x20);
    temp_r31 = ((*(u16 *)(sp14 + 0xC)) >> 2U) & 0x3C;
    FIELD(arg0, s8 *, 0x16) = (s8) ((*(u8 *)(sp14 + 0xD)) & 0x10);
    FIELD(arg0, s8 *, 0x17) = (s8) ((*(u8 *)(sp14 + 0xD)) & 8);
    FIELD(arg0, s8 *, 0x18) = (s8) ((*(u8 *)(sp14 + 0xD)) & 4);
    FIELD(arg0, s8 *, 0x19) = (s8) ((*(u8 *)(sp14 + 0xD)) & 2);
    FIELD(arg0, s8 *, 0x1A) = (s8) ((*(u8 *)(sp14 + 0xD)) & 1);
    FIELD(arg0, u16 *, 0xC) = (*(u16 *)(sp14 + 0xE));
    FIELD(arg0, u16 *, 0xE) = (*(u16 *)(sp14 + 0x10));
    FIELD(arg0, u16 *, 0x10) = (*(u16 *)(sp14 + 0x12));
    FIELD(arg0, s16 *, 0x12) = 0;
    FIELD(arg0, u8 *, 0x1B) = (u8) (temp_r31 - 0x14);
    if ((temp_cr0_lt != 0) || (temp_r31 < 0x14U)) {
        return 0U;
    }
    if ((u8) FIELD(arg0, u8 *, 0x1B) == 0) {
        return temp_r31;
    }
    if ((s32) FIELD(arg0, u8 *, 0x1B) > (s32) fn_8007C794(*arg1)) {
        return 0U;
    }
    fn_8007C680(arg1, arg0 + 0x1C);
    var_r6 = FIELD(arg0, u8 *, 0x1B);
    var_r4 = arg0 + 0x1C;
loop_17:
    if ((u16) var_r6 != 0) {
        temp_r0 = FIELD(var_r4, u8 *, 0);
        if (temp_r0 != 0) {
            if (temp_r0 == 1) {
                var_r5 = 1;
                goto block_12;
            }
            temp_r3 = FIELD(var_r4, u8 *, 1);
            var_r5 = temp_r3;
            if (temp_r3 != 0) {
block_12:
                if ((s32) temp_r0 != 2) {

                } else if ((u16) var_r5 == 4) {
                    FIELD(arg0, s16 *, 0x12) = (s16) ((FIELD(var_r4, u8 *, 3) & ~0xFF00) | ((FIELD(var_r4, u8 *, 2) << 8) & 0xFF00));
                }
                var_r6 -= var_r5;
                var_r4 += (u16) var_r5;
                goto loop_17;
            }
        }
    }
    return temp_r31;
}

u16 **fn_8007FE90(u8 *arg0, s32 arg1, u8 *arg2) {
    u16 sp26;
    u16 sp24;
    u16 sp22;
    s8 sp21;
    s8 sp20;
    s32 sp1C;
    s32 sp18;
    u16 sp16;
    u16 sp14;
    s8 var_r4;
    u16 **temp_r3;
    u16 *temp_r28;
    u16 temp_r26;
    u8 temp_r0;
    u8 var_r31;

    var_r31 = 0;
    temp_r0 = FIELD(arg0, u8 *, 0x1B);
    if ((temp_r0 != 0) && (temp_r0 <= 0x28U)) {
        var_r31 = temp_r0;
    } else if ((u16) FIELD(arg0, u16 *, 0x12) != 0) {
        var_r31 = 4;
    }
    temp_r3 = (void *)fn_8007C640(arg1, var_r31 + 0x14);
    if (temp_r3 == NULL) {
        return NULL;
    }
    temp_r28 = *temp_r3;
    sp14 = FIELD(arg0, u16 *, 0);
    var_r4 = 0;
    sp16 = FIELD(arg0, u16 *, 2);
    sp18 = FIELD(arg0, s32 *, 4);
    sp1C = FIELD(arg0, s32 *, 8);
    sp20 = ((var_r31 + 0x14) * 4) & 0xFC;
    if ((u8) FIELD(arg0, u8 *, 0x15) != 0) {
        var_r4 = 0x20;
    }
    if ((u8) FIELD(arg0, u8 *, 0x16) != 0) {
        var_r4 |= 0x10;
    }
    if ((u8) FIELD(arg0, u8 *, 0x17) != 0) {
        var_r4 |= 8;
    }
    if ((u8) FIELD(arg0, u8 *, 0x18) != 0) {
        var_r4 |= 4;
    }
    if ((u8) FIELD(arg0, u8 *, 0x19) != 0) {
        var_r4 |= 2;
    }
    if ((u8) FIELD(arg0, u8 *, 0x1A) != 0) {
        var_r4 |= 1;
    }
    sp21 = var_r4;
    sp22 = FIELD(arg0, u16 *, 0xC);
    if (arg2 == NULL) {
        sp24 = FIELD(arg0, u16 *, 0xE);
    } else {
        sp24 = 0;
    }
    sp26 = FIELD(arg0, u16 *, 0x10);
    if ((u16) var_r31 > 0U) {
        fn_80074960(&sp14 + 0x14, arg0 + 0x1C, FIELD(arg0, u8 *, 0x1B));
    }
    temp_r26 = var_r31 + 0x14;
    fn_80074960(temp_r28, &sp14, (u8) temp_r26);
    if (arg2 != NULL) {
        sp24 = fn_80079494(arg2, temp_r3, FIELD(arg2, u16 *, 0xA));
    }
    fn_80074960(temp_r28, &sp14, (u8) temp_r26);
    return temp_r3;
}
