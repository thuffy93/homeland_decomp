/* AVE-TCP: unk_800909E8 (m2c draft; see docs/avetcp.md). Names are placeholders.
 * NONMATCHING: m2c draft. */
#include "avetcp/avetcp.h"

/* still largely m2c output: fields are reached by offset */
#define FIELD(expr, type_ptr, offset) (((type_ptr)(expr))[(offset) / sizeof(*(type_ptr)0)])
#define FIELD_B(expr, type_ptr, offset) (*(type_ptr)((s8*)(expr) + (offset)))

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
s32 fn_80094C80(void (*task)(void));
s32 fn_80094D08();

void fn_800909E8(void);
s32 fn_80090A34(void);
void fn_80090BE4(void);
s16 fn_80090C08(u8 *arg0, s32 arg1, s32 arg2, s16 arg3);
s16 fn_80090F04(s32 arg0, s32 arg1);
s32 fn_80090FB8(s32 arg0);
void fn_80091058(void);
void fn_800911A0(void);
s16 fn_80091404(u8 *arg0, u8 *arg1, s32 arg2, s32 arg3);
s16 fn_80091574(s32 arg0, s32 arg1, s32 arg2, s32 arg3, u8 *arg4, s32 arg5);
s16 fn_800916C4(u8 *arg0, s32 arg1, u8 *arg2, s32 arg3);
s16 fn_800917D0(u8 *p, s32 len, u8 **opt, s16 *optlen);
s32 fn_80091890(u8 *arg0, u8 *arg1, s16 arg2, s32 arg3, u8 *arg4, s32 arg5);
s16 fn_80091D60(u8 *arg0, s32 arg1, s32 arg2, s32 arg3);
s16 fn_80091E54(s32 arg0, s32 arg1, s32 arg2, s32 arg3);
s16 fn_80091F24(s32 arg0, s32 arg1, s32 arg2, s32 arg3);
s16 fn_800920B8(u8 *arg0, s32 arg1, s32 arg2, s32 arg3);
s16 fn_80092190(s32 arg0, s32 len, u8 *src, s32 ifn);
s16 fn_80092390(); /* K&R */
s16 fn_8009269C(u8 *arg0, s32 arg1, s32 arg2, s32 arg3);
s16 fn_80092764(u8 *p, s32 len, u8 *addr, s32 arg3);
s16 fn_800928A0(u8 *arg0, u8 *arg1, u8 arg2, u8 *arg3, s16 arg4);
s16 fn_80092C18(u8 *arg0);
s16 fn_80092D5C(u8 *arg0);
s16 fn_80092EA4(u8 *arg0, s32 arg1, u8 *arg2, s32 arg3, s32 arg4);
s32 fn_80093054(u8 *arg0, u8 *arg1, s32 arg2);
u8 *fn_800931D8(); /* K&R: callers pass the interface unconverted */
u8 *fn_800933D8(s32 arg0, s32 arg1, s16 arg2);
u8 *fn_8009356C(s32 arg0);
s32 fn_80093630(s32 arg0, u8 *arg1, s16 arg2);
u8 *fn_800937E0(void);
void fn_800938A8(u8 *arg0);

void fn_800909E8(void) {
    u8 *st = lbl_804A2330;

    fn_80094C80(fn_80090BE4);
    fn_800733C0(st);
    FIELD(st, s16 *, 2) = 0;
    FIELD(st, s16 *, 4) = 0;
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

/* Drops a neighbour entry's pending packet and reports the address. */
static inline void NdDrop(u8 *e) {
    u8 *q;
    u8 *r;
    u8 *one[1];
    u8 *two[2];

    if ((q = *(u8 **)(e + 0x10)) != 0) {
        q[3] = 0;
        *(u8 **)(e + 0x10) = 0;
    }
    if (e[0xC] & 0x80) {
        if ((r = fn_8009356C((s32)(e + 0x16))) == 0) {
            one[0] = e + 0x16;
            fn_8008CAB4(*(s16 *)(e + 8), 6, one);
        } else {
            two[0] = e + 0x16;
            two[1] = r + 0x14;
            fn_8008CAB4(*(s16 *)(e + 8), 7, two);
        }
    }
}

/* Sends a packet to an IPv6 neighbour, resolving its link address first. */
s16 fn_80090C08(u8 *arg0, s32 arg1, s32 arg2, s16 arg3) {
    s32 unused0; /* frame filler */
    u8 *g;
    u8 *e;
    s32 v;
    u8 *p;
    s16 len;
    u32 n;
    u8 *q;
    u8 cur[8];

    g = lbl_804A2330;
    if (fn_8008FEA0(arg1) != 0) {
        return -2;
    }
    if ((e = fn_800933D8(arg1, 0, 0)) == 0) {
        return -0x10E;
    }
    switch (*(s16 *)(e + 6)) {
    case 2:
        switch (*(s16 *)(e + 4)) {
        case 2:
            *(s16 *)(e + 8) = arg3;
            *(s16 *)(e + 4) = 3;
            *(s16 *)(e + 0xA) = *(s16 *)(g + 0x2C);
        case 1:
        case 3:
        case 4:
            return fn_8008C058(arg0, arg2, arg3, e + 0x28);
        case 0:
            break;
        }
        break;
    case 0:
    case 1:
    case 3:
        NdDrop(e);
        v = 0;
        e[3] = v;
        *(s16 *)(e + 0x26) = v;
        e[3] = 1;
        *(s16 *)(e + 8) = arg3;
        fn_80074960(e + 0x16, (void *)arg1, 0x10);
        *(s16 *)(e + 4) = v;
        break;
    default:
        return -0x10E;
    }
    if (*(u8 **)(e + 0x10) == 0) {
        *(u8 **)(e + 0x10) = fn_800937E0();
    }
    q = *(u8 **)(e + 0x10);
    n = *(u32 *)(arg0 + 4);
    v = *(s32 *)(q + 0x34);
    *(s16 *)(q + 0x30) = 0;
    p = arg0 + n * 0xC;
    while (n != 0) {
        len = *(s16 *)p;
        *(s16 *)(q + 0x30) += len;
        if (*(s16 *)(q + 0x30) > *(s16 *)(g + 0x14)) {
            v = -0x10E;
            goto done;
        }
        fn_800818FC(cur, v);
        fn_8008190C((BufCursor *)cur, (BufCursor *)(arg0 + (n - 1) * 0xC + 0x10), len);
        v += len;
        p -= 0xC;
        n--;
    }
    v = 0;
done:
    if ((s16)v < 0) {
        NdDrop(e);
        e[3] = 0;
        *(s16 *)(e + 0x26) = 0;
        return v;
    }
    fn_80074960(*(u8 **)(e + 0x10) + 8, (void *)arg2, 0x28);
    *(s16 *)(e + 0xA) = *(s16 *)(g + 0x2A);
    *(s16 *)(*(u8 **)(e + 0x10) + 4) = *(s16 *)(e + 0xA);
    *(s16 *)(e + 0x14) = 0;
    return fn_80092C18(e);
}

s16 fn_80090F04(s32 arg0, s32 arg1) {
    u8 sp20[0x18];
    u8 sp10[0x10];
    s16 temp_r31;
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
    fn_80074940(sp10, 0, 0x10);
    fn_8008FC14(sp20, arg0);
    temp_r31 = fn_80092EA4((u8 *)(temp_r3), (s32)(arg0), (u8 *)((u8*)&sp10), (s32)(arg1), (s32)(0));
    fn_80081BF8(temp_r3);
    return temp_r31;
}

s32 fn_80090FB8(s32 arg0) {
    u8 pad[0x18]; /* unused (the original's frame has it) */
    s32 sp1C;
    u8 spC[0x10];
    s32 temp_r31;
    u8 *temp_r3;

    temp_r3 = fn_80081C44();
    if (temp_r3 == NULL) {
        return -0x10E;
    }
    FIELD(temp_r3, s32 *, 4) = 0;
    FIELD(temp_r3, s32 *, 8) = 0;
    fn_8008FC78(&sp1C, 2);
    if (fn_8008FA84(spC, arg0) < 0) {
        fn_80074940(spC, 0, 0x10);
    }
    temp_r31 = fn_80093054((u8 *)(temp_r3), spC, (s32)(arg0));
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
            FIELD(var_r29, u8 *, 0xC) &= 0xFFFFFF7F;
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
                    FIELD(temp_r4, s16 *, 4) -= 1;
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

s16 fn_80091404(u8 *arg0, u8 *arg1, s32 arg2, s32 arg3) {
    u8 *e;
    u8 *src;
    u8 *tgt;
    u32 len;
    u8 *cur;
    s16 r;
    u32 sub[2];
    u8 srcbuf[0x10];
    u8 tgtbuf[0x10];
    u32 hdr[2];
    u8 opts[0x38];
    s16 optlen;
    struct {
        u8 *mSrc;
        s16 mLen;
        u8 *mLink;
        u8 *mTgt;
    } ev;

    cur = arg0 + 0x18;
    optlen = 0x38;
    len = *(s16 *)(arg0 + 0x18);
    if (len < 0x28U) {
        return -1;
    }
    if (fn_8008FD20(arg1) == 0) {
        return -1;
    }
    fn_800818FC(sub, hdr);
    fn_8008190C((BufCursor *)sub, (BufCursor *)(cur + 4), 0x28);
    src = srcbuf;
    if (fn_8008FEA0(src) != 0) {
        return -1;
    }
    tgt = tgtbuf;
    if (fn_8008FD20(tgt) == 0 && fn_80074920(tgt, src, 0x10) != 0) {
        return -1;
    }
    e = fn_8008E714(src, arg1);
    if (e == NULL || fn_80074920(e + 0x18, arg1, 0x10) != 0) {
        return -1;
    }
    len -= 0x28;
    if (len >= 8U) {
        fn_800817EC((BufCursor *)(cur + 4), 0x28);
        r = fn_80091574((s32)cur, len, (s32)hdr, (s32)opts, (u8 *)&optlen, arg3);
        if (r < 0) {
            return r;
        }
    }
    ev.mSrc = src;
    ev.mLen = *(s16 *)(e + 0x28);
    ev.mLink = e + 0x18;
    ev.mTgt = tgt;
    fn_8008CAB4(arg3, 0xA, &ev);
    return 0;
}

s16 fn_80091574(s32 arg0, s32 arg1, s32 arg2, s32 arg3, u8 *arg4, s32 arg5) {
    u8 *opt;
    s16 len;
    u8 *e;
    u32 sub[2];

    while (arg1 >= 8) {
        opt = fn_80081840(arg0 + 4);
        if (opt[1] == 0) {
            return -0x10E;
        }
        len = opt[1] * 8;
        if ((arg1 -= len) < 0) {
            return -0x10E;
        }
        switch ((s32)opt[0]) {
        default:
        case 3:
        case 5:
        case 1:
            fn_800817EC((BufCursor *)(arg0 + 4), len);
            break;
        case 4:
            *(s16 *)arg4 = *(s16 *)arg4 < len ? *(s16 *)arg4 : len;
            fn_800818FC(sub, arg3);
            fn_8008190C((BufCursor *)sub, (BufCursor *)(arg0 + 4), *(s16 *)arg4);
            fn_800817EC((BufCursor *)(arg0 + 4), len);
            break;
        case 2:
            e = fn_800931D8(arg2 + 8, (u32)(opt + 2), len - 2, arg5);
            if (e != NULL && fn_80074920(arg2 + 8, arg2 + 0x18, 0x10) != 0) {
                e[0xC] |= 0x80;
            }
            fn_800817EC((BufCursor *)(arg0 + 4), len);
            break;
        }
    }
    return 0;
}

s16 fn_800916C4(u8 *arg0, s32 arg1, u8 *arg2, s32 arg3) {
    s16 optlen;
    BufCursor cur;
    u8 hdr[0x18];
    u8 *opt;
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
        if ((s32)o[0] != 2) {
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
            FIELD(var_r30, u8 *, 0xC) |= 0x80;
            sp34 = arg0 + 8;
            fn_8008CAB4(arg5, 8, &sp34);
        } else {
            var_r23 = NULL;
            FIELD(var_r30, u8 *, 0xC) |= 0xFF7F;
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
                        FIELD(temp_r3, s32 *, 4) += 1;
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
    u32 sp30[1];
    u32 sp20[4];
    u32 sp18[2];
    s16 temp_r31;
    s16 temp_r3;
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
        temp_r3 = fn_80091E54((s32)(temp_r30), (s32)(temp_r31_2), (s32)(arg1), (s32)(arg3));
        if (temp_r3 < 0) {
            return temp_r3;
        }
    }
    return fn_80091F24((s32)((u8*)&sp18), (s32)(arg1), (s32)(arg2), (s32)(arg3));
}

s16 fn_80091E54(s32 arg0, s32 arg1, s32 arg2, s32 arg3) {
    u8 *opt;
    s16 len;

    while (arg1 >= 8) {
        opt = fn_80081840(arg0 + 4);
        if (opt[1] == 0) {
            return -0x10E;
        }
        len = opt[1] * 8;
        if ((arg1 -= len) < 0) {
            return -0x10E;
        }
        if ((s32)opt[0] != 1) {
            fn_800817EC((BufCursor *)(arg0 + 4), len);
            continue;
        }
        if (fn_8008FEBC(arg2) != 0) {
            return -0x10E;
        }
        {
            extern u8 *fn_800931D8(u32, u32, s16, s16);
            fn_800931D8(arg2, (u32)(opt + 2), (s16)(len - 2), arg3);
        }
        fn_800817EC((BufCursor *)(arg0 + 4), len);
    }
    return 0;
}

s16 fn_80091F24(s32 arg0, s32 arg1, s32 arg2, s32 arg3) {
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
            FIELD(temp_r3, s32 *, 8) += temp_r5;
            FIELD((temp_r3 + (FIELD(temp_r3, s32 *, 4) * 0xC)), s16 *, 0xC) = temp_r5;
            fn_800818FC(temp_r3 + ((FIELD(temp_r3, s32 *, 4) * 0xC) + 0x10), &sp48, temp_r5);
            var_r30 = 0x20;
            FIELD(temp_r3, s32 *, 4) += 1;
        }
    }
    temp_r28 = (u8 *) (fn_800928A0((u8 *)(temp_r3), (u8 *)(arg0 + 8), (u8)(var_r30), (u8 *)((u8*)&sp20), (s16)(arg3)));
    fn_80081BF8(temp_r3);
    return (s32) temp_r28;
}

s16 fn_800920B8(u8 *arg0, s32 arg1, s32 arg2, s32 arg3) {
    u32 sp28[2];
    u32 sp18[4];
    s16 temp_r31;
    s16 temp_r3;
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
        temp_r3 = fn_80092190((s32)(temp_r30), (s32)(temp_r31_2), (u8 *)(arg1), arg3);
        if (temp_r3 < 0) {
            return temp_r3;
        }
    }
    return fn_80092390((u8 *)sp18, (s32)(arg1), arg3);
}

/* Runs a router advertisement's options: the source link-layer address,
 * the prefixes and the MTU; without a link-layer address, the router's
 * neighbour entry is marked as one too. */
s16 fn_80092190(s32 arg0, s32 len, u8 *src, s32 ifn) {
    BufCursor c;
    u8 pre[0x20];
    struct {
        u8 *mAddr;
        u16 mLen;
        u32 mValid;
        u32 mPref;
    } pi;
    u8 mtu[8];
    struct {
        u8 *mSrc;
        u32 mMtu;
    } mi;
    u8 *pkt = (u8 *)arg0;
    s16 olen;
    u8 *o;
    u8 *lla;
    s16 n;
    u8 *e;

    lla = 0;
    while (len >= 8) {
        o = fn_80081840(pkt + 4);
        if (o[1] == 0) {
            return -0x10E;
        }
        olen = o[1] << 3;
        if ((len -= olen) < 0) {
            return -0x10E;
        }
        switch (o[0]) {
        default:
            fn_800817EC((BufCursor *)(pkt + 4), olen);
            break;
        case 1:
            lla = o + 2;
            fn_800931D8((u32)src, (u32)lla, olen - 2, ifn)[0xC] |= 0x80;
            fn_800817EC((BufCursor *)(pkt + 4), olen);
            break;
        case 3:
            if (olen == sizeof(pre)) {
                fn_800818FC(&c, pre);
                fn_8008190C(&c, (BufCursor *)(pkt + 4), 0x20);
                pi.mAddr = pre + 0x10;
                pi.mLen = pre[2];
                pi.mValid = *(u32 *)(pre + 8);
                pi.mPref = *(u32 *)(pre + 4);
                fn_8008CAB4(ifn, 2, &pi);
            }
            fn_800817EC((BufCursor *)(pkt + 4), olen);
            break;
        case 5:
            if (olen == sizeof(mtu)) {
                fn_800818FC(&c, mtu);
                fn_8008190C(&c, (BufCursor *)(pkt + 4), 8);
                mi.mSrc = src;
                mi.mMtu = *(u32 *)(mtu + 4);
                fn_8008CAB4(ifn, 4, &mi);
            }
            fn_800817EC((BufCursor *)(pkt + 4), olen);
            break;
        }
    }
    if (lla == 0) {
        n = *(s16 *)(lbl_804A2330 + 2);
        e = *(u8 **)(lbl_804A2330 + 0xC);
        while (n > 0) {
            if (e[3] == 1 && fn_80074920(e + 0x16, src, 0x10) == 0) {
                goto found;
            }
            n--;
            e += 0x48;
        }
        e = 0;
    found:
        if (e != 0) {
            e[0xC] |= 0x80;
        }
    }
    return 0;
}

s16 fn_80092390(arg0, arg1, arg2)
    u8 *arg0;
    s32 arg1;
    s16 arg2;
{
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
                FIELD(var_r24_2, u8 *, 0xC) &= 0xFFFFFF7F;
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
            FIELD(var_r24_3, u8 *, 0xC) &= 0xFFFFFF7F;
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

s16 fn_8009269C(u8 *arg0, s32 arg1, s32 arg2, s32 arg3) {
    u32 sp28[2];
    u32 sp20[2];
    s32 sp18[2];
    s16 temp_r31;
    s16 temp_r3;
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
        temp_r3 = fn_80092764((u8 *)(temp_r30), (s32)(temp_r31_2), (u8 *)(arg1), (s32)(arg3));
        if (temp_r3 < 0) {
            return temp_r3;
        }
    }
    sp18[0] = arg1;
    fn_8008CAB4(arg3, 0xC, sp18);
    return 0;
}

/* The neighbour entry for addr (0: none). */
static inline u8 *Nd6FindByAddr(u8 *addr) {
    s16 n;
    u8 *o;

    n = *(s16 *)(lbl_804A2330 + 2);
    o = *(u8 **)(lbl_804A2330 + 0xC);
    for (; n > 0; n--, o += 0x48) {
        if (o[3] == 1 && fn_80074920(o + 0x16, addr, 0x10) == 0) {
            return o;
        }
    }
    return 0;
}

s16 fn_80092764(u8 *p, s32 len, u8 *addr, s32 arg3) {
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
        if ((len -= n) < 0) {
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
        o = Nd6FindByAddr(addr);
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
    FIELD(arg3, u8 *, 0x26) = 0xFF;
    FIELD(arg0, s32 *, 8) = (s32) (FIELD(arg0, s32 *, 8) + 0x18);
    FIELD((arg0 + (FIELD(arg0, u32 *, 4) * 0xC)), s16 *, 0xC) = 0x18;
    fn_800818FC(arg0 + ((FIELD(arg0, u32 *, 4) * 0xC) + 0x10), &sp34, 0x18);
    FIELD(arg0, u32 *, 4) += 1;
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
            FIELD(temp_r25, s16 *, 0x30) += temp_r23;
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

/* A neighbour cache entry (0x48 bytes; only the fields used here). */
typedef struct Nd6Neigh {
    /* 0x00 */ u8 unk0[3];
    /* 0x03 */ u8 mUsed;
    /* 0x04 */ s16 mState;
    /* 0x06 */ s16 mHow;
    /* 0x08 */ s16 mIf;
    /* 0x0A */ s16 mTime;
    /* 0x0C */ u8 mFlags; /* 0x80: a router */
    /* 0x0D */ u8 unkD[3];
    /* 0x10 */ u8 *mPending;
    /* 0x14 */ u8 unk14[2];
    /* 0x16 */ u8 mAddr[0x10];
    /* 0x26 */ s16 mLinkLen;
    /* 0x28 */ u8 mLink[0x20];
} Nd6Neigh;

s16 fn_80092C18(u8 *arg0) {
    s16 ret;
    Nd6Neigh *e;
    u8 *r;
    u8 *q;
    s32 pad[3];
    u8 dst[0x10];
    u8 src[0x10];
    u8 *two[2];
    s16 sfill0;
    u8 *one[1];

    e = (Nd6Neigh *)arg0;
    q = fn_80081C44();
    if (q == NULL) {
        if (e->mPending != NULL) {
            e->mPending[3] = 0;
            e->mPending = NULL;
        }
        if (e->mFlags & 0x80) {
            r = fn_8009356C((s32)e->mAddr);
            if (r == NULL) {
                one[0] = e->mAddr;
                fn_8008CAB4(e->mIf, 6, one);
            } else {
                two[1] = r + 0x14;
                two[0] = e->mAddr;
                fn_8008CAB4(e->mIf, 7, two);
            }
        }
        e->mUsed = 0;
        e->mLinkLen = 0;
        return -0x10E;
    }
    *(s32 *)(q + 4) = 0;
    *(s32 *)(q + 8) = 0;
    if (e->mPending != NULL && fn_8008ECAC(e->mPending + 8, e->mIf) != 0) {
        fn_80074960(src, e->mPending + 8, 0x10);
    } else {
        fn_8008FA84(src, e->mIf);
    }
    fn_8008FC14(dst, e->mAddr);
    ret = fn_80092EA4(q, (s32)e->mAddr, src, e->mIf, 0);
    fn_80081BF8(q);
    return ret;
}

s16 fn_80092D5C(u8 *arg0) {
    s16 ret;
    Nd6Neigh *e;
    u8 *r;
    u8 *q;
    s32 pad[3];
    u8 dst[0x10];
    u8 src[0x10];
    u8 *two[2];
    s16 sfill0;
    u8 *one[1];

    e = (Nd6Neigh *)arg0;
    q = fn_80081C44();
    if (q == NULL) {
        if (e->mPending != NULL) {
            e->mPending[3] = 0;
            e->mPending = NULL;
        }
        if (e->mFlags & 0x80) {
            r = fn_8009356C((s32)e->mAddr);
            if (r == NULL) {
                one[0] = e->mAddr;
                fn_8008CAB4(e->mIf, 6, one);
            } else {
                two[1] = r + 0x14;
                two[0] = e->mAddr;
                fn_8008CAB4(e->mIf, 7, two);
            }
        }
        e->mUsed = 0;
        e->mLinkLen = 0;
        return -0x10E;
    }
    *(s32 *)(q + 4) = 0;
    *(s32 *)(q + 8) = 0;
    if (e->mPending != NULL && fn_8008ECAC(e->mPending + 8, e->mIf) != 0) {
        fn_80074960(src, e->mPending + 8, 0x10);
    } else {
        fn_8008FA84(src, e->mIf);
    }
    fn_80074960(dst, e->mAddr, 0x10);
    ret = fn_80092EA4(q, (s32)e->mAddr, src, e->mIf, (s32)e->mLink);
    fn_80081BF8(q);
    return ret;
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
            FIELD(arg0, s32 *, 8) += temp_r5;
            FIELD((arg0 + (FIELD(arg0, s32 *, 4) * 0xC)), s16 *, 0xC) = temp_r5;
            fn_800818FC(arg0 + ((FIELD(arg0, s32 *, 4) * 0xC) + 0x10), &sp1C, temp_r5);
            FIELD(arg0, s32 *, 4) += 1;
        }
        goto block_9;
    }
block_9:
    FIELD(arg2, s16 *, 0x24) = 0;
    FIELD(arg2, s32 *, 0x20) = 0;
    FIELD(arg2, u8 *, 0x27) = 0x3AU;
    FIELD(arg2, u8 *, 0x26) = 0xFF;
    FIELD(arg0, s32 *, 8) = (s32) (FIELD(arg0, s32 *, 8) + 0x18);
    FIELD((arg0 + (FIELD(arg0, s32 *, 4) * 0xC)), s16 *, 0xC) = 0x18;
    fn_800818FC(arg0 + ((FIELD(arg0, s32 *, 4) * 0xC) + 0x10), &sp40, 0x18);
    FIELD(arg0, s32 *, 4) += 1;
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
            FIELD(arg0, s32 *, 8) += temp_r5;
            FIELD((arg0 + (FIELD(arg0, s32 *, 4) * 0xC)), s16 *, 0xC) = temp_r5;
            fn_800818FC(arg0 + ((FIELD(arg0, s32 *, 4) * 0xC) + 0x10), &sp14, temp_r5);
            FIELD(arg0, s32 *, 4) += 1;
        }
    }
    FIELD(arg1, s16 *, 0x24) = 0;
    FIELD(arg1, s32 *, 0x20) = 0;
    FIELD(arg1, u8 *, 0x27) = 0x3AU;
    FIELD(arg1, u8 *, 0x26) = 0xFF;
    FIELD(arg0, s32 *, 8) = (s32) (FIELD(arg0, s32 *, 8) + 8);
    FIELD((arg0 + (FIELD(arg0, s32 *, 4) * 0xC)), s16 *, 0xC) = 8;
    fn_800818FC(arg0 + ((FIELD(arg0, s32 *, 4) * 0xC) + 0x10), &sp38, 8);
    FIELD(arg0, s32 *, 4) += 1;
    sp38 = 0x85;
    sp39 = 0;
    sp3C = 0;
    sp3A = 0;
    sp3A = fn_8008C4F0(arg1, arg1 + 0x10, FIELD(arg1, u8 *, 0x27), arg0, 1);
    return fn_8008C058(arg0, arg1, arg2, 0);
}

/* A queued-packet list (fn_80081C44). */
typedef struct Nd6Queue {
    /* 0x00 */ u8 unk0[4];
    /* 0x04 */ s32 mCount;
    /* 0x08 */ s32 mLen;
    /* 0x0C */ struct {
        /* 0x0 */ s16 mLen;
        /* 0x2 */ u8 unk2[2];
        /* 0x4 */ u8 mData[8];
    } mEnt[1];
} Nd6Queue;

/* Sends the packet held for neighbour e now that its address is known. */
static inline void Nd6FlushQueued(u8 *e) {
    Nd6Queue *q;

    if ((q = fn_80081C44()) == NULL) {
        return;
    }
    q->mCount = 0;
    q->mLen = *(s16 *)(*(u8 **)(e + 0x10) + 0x30);
    q->mEnt[q->mCount].mLen = *(s16 *)(*(u8 **)(e + 0x10) + 0x30);
    fn_800818FC(q->mEnt[q->mCount].mData, *(s32 *)(*(u8 **)(e + 0x10) + 0x34));
    q->mCount += 1;
    fn_8008C058(q, *(u8 **)(e + 0x10) + 8, *(s16 *)(e + 8), e + 0x28);
    fn_80081BF8(q);
}

u8 *fn_800931D8(arg0, arg1, arg2, arg3)
    u32 arg0;
    u32 arg1;
    s16 arg2;
    s16 arg3;
{
    u8 *e;
    s32 len;

    if (arg0 == 0U) {
        return NULL;
    }
    if (arg2 == 0 || arg1 == 0U) {
        return NULL;
    }
    if ((e = fn_800933D8(arg0, arg1, arg2)) == NULL) {
        return NULL;
    }
    switch (*(s16 *)(e + 6)) {
    case 0:
        e[3] = 1;
    case 1:
        fn_80074960(e + 0x16, (void *)arg0, 0x10);
        len = arg2;
        if ((u32)len > 0x20U) {
            len = 0x20;
        }
        *(s16 *)(e + 0x26) = (s16)len;
        fn_80074960(e + 0x28, (void *)arg1, *(s16 *)(e + 0x26));
        *(s16 *)(e + 4) = 2;
        *(s16 *)(e + 0xA) = *(s16 *)(lbl_804A2330 + 0x24);
        *(s16 *)(e + 8) = arg3;
        break;
    case 2:
        len = arg2;
        if ((u32)len > 0x20U) {
            len = 0x20;
        }
        *(s16 *)(e + 0x26) = (s16)len;
        fn_80074960(e + 0x28, (void *)arg1, *(s16 *)(e + 0x26));
        if (*(s16 *)(e + 4) == 0 && *(u8 **)(e + 0x10) != NULL) {
            Nd6FlushQueued(e);
            (*(u8 **)(e + 0x10))[3] = 0;
            *(u8 **)(e + 0x10) = NULL;
        }
        *(s16 *)(e + 4) = 2;
        *(s16 *)(e + 0xA) = *(s16 *)(lbl_804A2330 + 0x24);
        *(s16 *)(e + 8) = arg3;
        break;
    case 3:
        *(s16 *)(e + 8) = arg3;
        break;
    }
    return e;
}

u8 *fn_800933D8(s32 arg0, s32 arg1, s16 arg2) {
    u8 *e;
    s16 n;
    u8 *best1;
    u8 *best2;
    u8 *free;
    s16 min1;
    s16 min2;
    s16 init;

    best2 = NULL;
    free = NULL;
    init = FIELD(lbl_804A2330, s16 *, 0x24);
    min1 = init;
    min2 = init;
    if (arg0 == 0) {
        return NULL;
    }
    n = FIELD(lbl_804A2330, s16 *, 2);
    e = FIELD(lbl_804A2330, u8 **, 0xC);
    for (; n > 0; n--, e += 0x48) {
        if (e[3] != 1) {
            if (free == NULL) {
                free = e;
            }
            continue;
        }
        if (fn_80074920(e + 0x16, arg0, 0x10) == 0) {
            if (arg2 == 0) {
                if (*(s16 *)(e + 0x26) != 0) {
                    *(s16 *)(e + 6) = 2;
                } else {
                    *(s16 *)(e + 6) = 3;
                }
            } else if (*(s16 *)(e + 0x26) != arg2 || fn_80074920(e + 0x28, arg1, arg2) != 0) {
                *(s16 *)(e + 6) = 2;
            } else {
                *(s16 *)(e + 6) = 3;
            }
            return e;
        }
        switch (*(s16 *)(e + 4)) {
        case 2:
            if (*(s16 *)(e + 0xA) < min2) {
                best2 = e;
                min2 = *(s16 *)(e + 0xA);
            }
            break;
        default:
            if (*(s16 *)(e + 0xA) < min1) {
                best1 = e;
                min1 = *(s16 *)(e + 0xA);
            }
            break;
        }
    }
    if (free != NULL) {
        *(s16 *)(free + 6) = 0;
        return free;
    }
    if (best2 != NULL) {
        *(s16 *)(best2 + 6) = 1;
        return best2;
    }
    *(s16 *)(best1 + 6) = 1;
    return best1;
}

u8 *fn_8009356C(s32 arg0) {
    s16 n;
    u8 *e;
    u8 *match;
    u8 *best;

    match = NULL;
    best = NULL;
    n = FIELD(lbl_804A2330, s16 *, 4);
    e = FIELD(lbl_804A2330, u8 **, 0x10);
    for (; n > 0; n--, e += 0x24) {
        if (e[3] == 1) {
            if (fn_80074920(e + 0x14, arg0, 0x10) == 0) {
                match = e;
                *(s16 *)(e + 6) += 1;
            } else if (best == NULL) {
                best = e;
            } else if (*(s16 *)(e + 6) <= *(s16 *)(best + 6)) {
                best = e;
            }
        }
    }
    if (best == NULL) {
        return match;
    }
    return best;
}

/* A default router (0x24 bytes). */
typedef struct Nd6Router {
    /* 0x00 */ u8 unk0[3];
    /* 0x03 */ u8 mUsed;
    /* 0x04 */ s16 mLife;
    /* 0x06 */ u8 unk6[2];
    /* 0x08 */ s16 mPref;
    /* 0x0A */ u8 unkA[2];
    /* 0x0C */ s32 mReachable;
    /* 0x10 */ s32 mRetrans;
    /* 0x14 */ u8 mAddr[0x10];
} Nd6Router;

/* The parts of a router advertisement used here. */
typedef struct Nd6Ra {
    /* 0x0 */ u8 unk0[6];
    /* 0x6 */ s16 mPref;
    /* 0x8 */ u32 mReachable;
    /* 0xC */ u32 mRetrans;
} Nd6Ra;

/* The neighbour-discovery state (lbl_804A2330) as used here. */
typedef struct Nd6Glob {
    /* 0x00 */ u8 unk0[4];
    /* 0x04 */ s16 mRouterMax;
    /* 0x06 */ u8 unk6[0xA];
    /* 0x10 */ Nd6Router *mRouters;
    /* 0x14 */ u8 unk14[0x10];
    /* 0x24 */ s16 mPrefLimit;
    /* 0x26 */ s16 mReachableSec;
    /* 0x28 */ s16 mRetransSec;
    /* 0x2A */ s16 mRetransSec1;
} Nd6Glob;

/* Adds or refreshes the default router addr from advertisement ra: a free
 * slot, else the entry with the lowest preference. */
s32 fn_80093630(s32 addr, u8 *arg1, s16 life) {
    Nd6Glob *g = (Nd6Glob *)lbl_804A2330;
    Nd6Ra *ra = (Nd6Ra *)arg1;
    s16 n;
    Nd6Router *e;
    Nd6Router *lo;
    Nd6Router *fr;
    s16 best;

    fr = 0;
    best = g->mPrefLimit;
    n = g->mRouterMax;
    e = g->mRouters;
    for (; n > 0; n--, e++) {
        if (e->mUsed != 1) {
            if (fr == 0) {
                fr = e;
            }
            continue;
        }
        if (fn_80074920(e->mAddr, addr, 0x10) == 0) {
            e->mLife = life;
            e->mPref = ra->mPref;
            if (ra->mReachable != 0) {
                e->mReachable = ra->mReachable;
            }
            if (ra->mRetrans != 0) {
                e->mRetrans = ra->mRetrans;
            }
            return 0;
        }
        if (e->mPref < best) {
            lo = e;
            best = e->mPref;
        }
    }
    if (fr != 0) {
        fr->mUsed = 1;
        e = fr;
    } else if (lo != 0) {
        e = lo;
    } else {
        return -0x10E;
    }
    fn_80074960(e->mAddr, (void *)addr, 0x10);
    e->mLife = life;
    e->mPref = ra->mPref;
    if (ra->mReachable != 0) {
        e->mReachable = ra->mReachable;
        g->mReachableSec = e->mReachable / 1000;
    }
    if (ra->mRetrans != 0) {
        e->mRetrans = ra->mRetrans;
        g->mRetransSec = e->mRetrans / 1000;
        g->mRetransSec1 = e->mRetrans / 1000 + 1;
    }
    return 0;
}

/* The neighbour entry whose router is r (0: none). */
static inline u8 *Nd6FindByRouter(u8 *st, u8 *r) {
    u8 *e;
    s16 n;

    n = *(s16 *)(st + 2);
    e = *(u8 **)(st + 0xC);
    for (; n > 0; n--, e += 0x48) {
        if (e[3] == 1 && *(u8 **)(e + 0x10) == r) {
            return e;
        }
    }
    return 0;
}

u8 *fn_800937E0(void) {
    u8 *st;
    u8 *free;
    s16 n;
    u8 *e;
    u8 *best;
    s16 min;

    st = lbl_804A2330;
    min = *(s16 *)(st + 0x24);
    free = NULL;
    n = *(s16 *)(st + 0);
    e = *(u8 **)(st + 8);
    for (; n > 0; n--, e += 0x38) {
        if (e[3] != 1) {
            if (free == NULL) {
                free = e;
            }
        } else if (*(s16 *)(e + 4) < min) {
            best = e;
            min = *(s16 *)(e + 4);
        }
    }
    if (free != NULL) {
        free[3] = 1;
        return free;
    }
    e = Nd6FindByRouter(st, best);
    if (e != NULL) {
        *(u8 **)(e + 0x10) = 0;
    }
    return best;
}

/* The IPv6 interface settings fn_800938A8 defaults (only the fields set here). */
typedef struct Nd6Params {
    /* 0x00 */ u8 unk0[0x14];
    /* 0x14 */ s16 mMtu;
    /* 0x16 */ u8 unk16[6];
    /* 0x1C */ s16 m1C;
    /* 0x1E */ s16 m1E;
    /* 0x20 */ s16 m20;
    /* 0x22 */ s16 m22;
    /* 0x24 */ s16 m24;
    /* 0x26 */ s16 m26;
    /* 0x28 */ s16 m28;
    /* 0x2A */ s16 m2A;
    /* 0x2C */ s16 m2C;
} Nd6Params;

void fn_800938A8(u8 *arg0) {
    Nd6Params *p = (Nd6Params *)arg0;

    if (p->mMtu == 0) {
        p->mMtu = 0x5DC;
    }
    if (p->m1C == 0) {
        p->m1C = 3;
    }
    if (p->m1E == 0) {
        p->m1E = 3;
    }
    if (p->m20 == 0) {
        p->m20 = 1;
    }
    if (p->m22 == 0) {
        p->m22 = 3;
    }
    if (p->m24 == 0) {
        p->m24 = 0x1900;
    }
    if (p->m26 == 0) {
        p->m26 = 0x1E;
    }
    if (p->m28 == 0) {
        p->m28 = 1;
    }
    if (p->m2A == 0) {
        p->m2A = p->m28 + 1;
    }
    if (p->m2C == 0) {
        p->m2C = 6;
    }
}
