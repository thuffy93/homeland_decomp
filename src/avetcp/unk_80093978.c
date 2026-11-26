/* AVE-TCP: the IP and TCP core (unk_80093978; see docs/avetcp.md). IP
 * fragment reassembly (entries tagged "FPK", pieces "FRG"), the IP input
 * thread and its message handlers, the checksum, the timer tasks, then the
 * TCP connection machinery: input (fn_80096910), output and
 * retransmission (fn_80095930), the connection table and the per-call
 * entry points. Names are placeholders.
 * NONMATCHING: m2c draft, partly cleaned up. */
#include "avetcp/avetcp.h"

/* This file is still largely m2c output: fields are reached by offset. */
#define FIELD(expr, type_ptr, offset) (*(type_ptr)((s8*)(expr) + (offset)))

/* the draft passes raw addresses to the typed helpers */
#define fn_8008190C(a, b, c) fn_8008190C((BufCursor*)(a), (BufCursor*)(b), (c))
#define fn_800817EC(a, b) fn_800817EC((BufCursor*)(a), (b))
#define fn_80074960(a, b, c) fn_80074960((void*)(a), (const void*)(b), (c))

extern u8 lbl_804A2360[];
extern u8 lbl_804A2378[];

s32 fn_80073274();
s32 fn_80073278();
s32 fn_80073480();
s32 fn_80073484();
s32 fn_80073924();
s32 fn_800739C0();
s32 fn_80073DF8();
s32 fn_80073E4C();
s32 fn_80073E7C();
s32 fn_80073F28();
s32 fn_80074084();
s16 fn_800740D4();
s32 fn_80074188();
s32 fn_800741A8();
s32 fn_800741C8();
s16 fn_80074290();
s32 fn_8007439C();
s32 fn_800743CC();
s32 fn_80074508();
s32 fn_8007456C();
s32 fn_800745A8();
s32 fn_800745C8();
s16 fn_80074614();
s32 fn_80074940();
s32 fn_800814A0();
u32 fn_80081840();
s32 fn_800818DC();
s32 fn_800818FC();
s32 fn_80081BF8();
u8 * fn_80081C44();
s32 fn_80084C44();
s32 fn_8008801C();
s32 fn_800886D4();
s16 fn_80088A30();
s16 fn_80088AB4();
s16 fn_80088B20();
s16 fn_80088C18();
s16 fn_80088C80();
s16 fn_80088CF8();
s16 fn_80088D58();
s16 fn_80088DC0();
s16 fn_80088E50();
s32 fn_80090698();
s16 fn_80090850();
s32 fn_8009A4D0();
s32 fn_8009A860();
s32 fn_8009A948();
s32 fn_8009B058();
s32 fn_8009B73C();
s32 fn_8009BB54();
s32 fn_8009C314();
s32 fn_8009DFD8();
s32 fn_8009E410();
s32 fn_8009EB78();
s32 fn_8009F018();

s32 fn_80093978(void);
s32 fn_800939C8(void);
s32 fn_80093AD4(u8 *arg0);
u8 *fn_80093B3C(u8 *arg0, u16 arg1, u16 arg2, s32 arg3, u32 arg4, s32 arg5, u16 arg6, u8 arg7, s16 arg_sp8);
u8 *fn_80093C78(u8 *arg0, u8 *arg1, u16 arg2, u16 arg3, u16 arg4, u8 arg5, s16 arg6);
void fn_80094154(void);
s32 fn_80094270(u8 *arg0);
s32 fn_8009436C(s32 arg0, u32 arg1);
u8 *fn_80094458(s32 arg0, s32 arg1, s8 arg2);
s32 fn_800945E8(u8 *arg0);
s32 fn_80094698(void);
u16 fn_80094760(u16* w, s16 n);
void fn_800948FC(void);
void fn_80094930(void);
s32 fn_80094978(void);
s32 fn_80094A00(void);
void fn_80094B04(void);
void fn_80094B68(void);
s32 fn_80094C80(void (*arg0)());
s32 fn_80094D08(s32 arg0, s16 arg1, void (*arg2)());
void fn_80094E5C(s32 arg0, s16 arg1, s16 arg2, s16 arg3, s16 arg4);
void fn_80094EA4(void);
s32 fn_80094F64(u16 arg0);
s32 fn_80094FD4(u16 arg0, u32 arg1);
s32 fn_8009507C(void);
s32 fn_800950D4(void);
void fn_80095270(void);
void fn_8009541C(u8 *arg0, s16 arg1);
void fn_80095538(void);
s32 fn_80095628(u8 *arg0, s16 arg1);
void fn_80095918(u8 *arg0);
s16 fn_80095930(u8 *arg0);
s32 fn_80096358(u8 *arg0, u8 *arg1, s16 arg2, s16 arg3, s32 arg4, s32 arg5, s8 arg6);
u8 *fn_80096544(u8 *arg0);
s16 fn_800966A8(u8 *arg0);
u8 *fn_800966F8(u8 *arg0, u16 *arg1, u8 *arg2, u8 *arg3);
/* A TCP header as copied out of a segment (0x14 bytes). */
typedef struct TcpHdr {
    /* 0x00 */ u16 mSrcPort;
    /* 0x02 */ u16 mDstPort;
    /* 0x04 */ u32 mSeq;
    /* 0x08 */ u32 mAck;
    /* 0x0C */ u8 mOffset;  /* the header length in words, << 4 */
    /* 0x0D */ u8 mFlags;   /* FIN 1, SYN 2, RST 4, PSH 8, ACK 0x10, URG 0x20 */
    /* 0x0E */ u16 mWindow;
    /* 0x10 */ u16 mSum;
    /* 0x12 */ u16 mUrgent;
} TcpHdr;

s32 fn_80096910(u8 *arg0, u8 *arg1, u8 *arg2);
s32 fn_80098064(u8 *arg0, u8 *arg1, s16 arg2, u8 *arg3);
void fn_80098254(u8 *arg0, s16 arg1, s32 arg2, s32 arg3);
s32 fn_80098304(u8 *arg0);
void fn_80098320(u8 *arg0);
void fn_80098334(u8 *arg0, s32 arg1, s32 arg2);
s32 fn_800983FC(u8 *arg0, s32 *arg1, s32 *arg2);
s32 fn_800984C0(u8 *arg0, s32 arg1);
void fn_80098520(u8 *arg0, u8 *arg1, u8 *arg2, s16 arg3);
s16 fn_80098AF4(s16 arg0);
s32 fn_80098B70(s16 arg0, u16 arg1);
s32 fn_80098CC4(s16 arg0, s32 arg1, s32 arg2, s32 arg3);
s32 fn_80098DE0(s16 arg0, u8 *arg1, u8 arg3);
s32 fn_80098F0C(s16 arg0, s16 arg1, u32 *arg2);
s32 fn_8009919C(s16 arg0, s16 arg1, s32 *arg2);
s32 fn_800993A4(s16 arg0, s16 *arg1, s16 *arg2, s32 *arg3, s32 *arg4);
s32 fn_800994B4(s16 arg0, s32 arg1, s32 arg2, u16 *arg3, u16 *arg4);
s32 fn_800995A0(s16 arg0);
s32 fn_8009964C(s16 arg0);
s32 fn_8009976C(s16 arg0);
void fn_80099818(s16 arg0, u8 *arg1, u8 *arg2);
s32 fn_80099878(s16 arg0, u8 *arg1, s16 arg2, s16 arg3);
s16 fn_80099968(s16 arg0, s32 arg1, s16 arg2);
s32 fn_80099BAC(s16 arg0);
s32 fn_80099C00(s16 arg0, s32 arg1, s32 arg2);
s32 fn_80099D1C(s16 arg0, u8 *arg1, u16 arg2);
s16 fn_80099EB8(void);
void fn_80099FE0(s16 arg0);
u16 fn_8009A158(void);
s32 fn_8009A268(s16 arg0);
s32 fn_8009A2B8(u8 *arg0);
s32 fn_8009A308(u8 *arg0);
s32 fn_8009A358(u8 *arg0);
s32 fn_8009A3E8(u8 *arg0);
s32 fn_8009A468(u8 *arg0);
s32 fn_8009A470(u8 *arg0);
s32 fn_8009A478(u8 *arg0);
s32 fn_8009A49C(u8 *arg0);
s32 fn_8009A4AC(u8 *arg0);

s32 fn_80093978(void) {
    fn_80094C80(fn_80094154);
    fn_80073480(lbl_804A2360);
    FIELD(lbl_804A2360, s16 *, 0) = 0;
    FIELD(lbl_804A2360, s16 *, 2) = 0;
    return 0;
}

s32 fn_800939C8(void) {
    s16 var_r26;
    s16 var_r26_2;
    s8 temp_r0;
    s8 temp_r0_2;
    u8 *var_r25;
    u8 *var_r25_2;

    fn_80073484(lbl_804A2360);
    FIELD(lbl_804A2360, s32 *, 0x14) = 0;
    var_r26 = 0;
    FIELD(lbl_804A2360, s32 *, 0x10) = 0;
    var_r25 = FIELD(lbl_804A2360, u8 **, 8);
loop_2:
    if (var_r26 < (s16) FIELD(lbl_804A2360, s16 *, 0)) {
        fn_80074940(var_r25, 0, 0x34);
        FIELD(var_r25, s8 *, 0) = 0x46;
        temp_r0 = (s8) var_r26;
        var_r26 += 1;
        FIELD(var_r25, s8 *, 1) = 0x50;
        FIELD(var_r25, s8 *, 2) = 0x4B;
        FIELD(var_r25, s8 *, 3) = temp_r0;
        FIELD(var_r25, s16 *, 4) = 0;
        var_r25 += 0x34;
        goto loop_2;
    }
    var_r26_2 = 0;
    var_r25_2 = FIELD(lbl_804A2360, u8 **, 0xC);
loop_5:
    if (var_r26_2 < (s16) FIELD(lbl_804A2360, s16 *, 2)) {
        fn_80074940(var_r25_2, 0, 0x18);
        FIELD(var_r25_2, s8 *, 0) = 0x46;
        temp_r0_2 = (s8) var_r26_2;
        var_r26_2 += 1;
        FIELD(var_r25_2, s8 *, 1) = 0x52;
        FIELD(var_r25_2, s8 *, 2) = 0x47;
        FIELD(var_r25_2, s8 *, 3) = temp_r0_2;
        FIELD(var_r25_2, s16 *, 4) = 0;
        var_r25_2 += 0x18;
        goto loop_5;
    }
    fn_80094D08(0x3E8, 1, fn_80094154);
    return 0;
}

s32 fn_80093AD4(u8 *arg0) {
    u8 * var_r31;
    u32 var_r30;

    var_r30 = 0U;
    var_r31 = arg0 + (0 * 0xC);
loop_2:
    if (var_r30 < (u32) FIELD(arg0, u32 *, 4)) {
        fn_800814A0(var_r31 + 0x10);
        var_r31 += 0xC;
        var_r30 += 1;
        goto loop_2;
    }
    return 0;
}

u8 *fn_80093B3C(u8 *arg0, u16 arg1, u16 arg2, s32 arg3, u32 arg4, s32 arg5, u16 arg6, u8 arg7, s16 arg_sp8) {
    s16 var_r30;
    u8 * temp_r3;
    u8 * temp_r3_2;
    u8 *var_r29;

    var_r30 = 0;
    var_r29 = FIELD(lbl_804A2360, u8 **, 0x10);
loop_7:
    if ((var_r29 == NULL) || (var_r30 >= (s16) FIELD(lbl_804A2360, s16 *, 0))) {
        var_r29 = (u8 *) fn_80094458(arg5, arg4, arg3);
        if (var_r29 == 0) {
            return 0;
        }
        temp_r3_2 = fn_80093C78(var_r29, arg0, arg1, arg6, arg2, arg7, arg_sp8);
        if (temp_r3_2 == 0) {
            return 0;
        }
        fn_8009436C(arg5, arg4);
        return temp_r3_2;
    }
    if ((fn_80088DC0(var_r29 + 8, arg5) == 0) && ((u32) FIELD(var_r29, u32 *, 0x1C) == arg4)) {
        temp_r3 = fn_80093C78(var_r29, arg0, arg1, arg6, arg2, arg7, arg_sp8);
        if (temp_r3 == 0) {
            return 0;
        }
        fn_8009436C(arg5, arg4);
        return temp_r3;
    }
    var_r29 = FIELD(var_r29, u8 **, 0x28);
    var_r30 += 1;
    goto loop_7;
}

u8 *fn_80093C78(u8 *arg0, u8 *arg1, u16 arg2, u16 arg3, u16 arg4, u8 arg5, s16 arg6) {
    s32 sp1C;
    s16 temp_r23;
    s16 var_r0;
    s16 var_r25;
    s16 var_r27_2;
    s16 var_r28;
    s16 var_r4;
    s16 var_r4_2;
    s16 var_r4_4;
    s16 var_r5;
    s16 var_r7;
    u8 *var_r22;
    u16 temp_r0_2;
    u16 temp_r3_3;
    u16 temp_r5;
    u16 var_r6_2;
    u8 *temp_r0;
    u8 *temp_r26;
    u8 *temp_r3;
    u8 *temp_r3_2;
    u8 *temp_r3_4;
    u8 *var_r27;
    u8 *var_r29;
    u8 *var_r3;
    u8 *var_r3_2;
    u8 *var_r4_3;
    u8 *var_r6;
    u8 *var_r7_2;

    var_r22 = arg1;
    if (arg3 == 0) {
        FIELD(arg0, u16 *, 0x20) = arg2;
        FIELD(arg0, s16 *, 0x24) = arg6;
    } else {
        var_r22 += arg2;
    }
    var_r3 = FIELD(lbl_804A2360, u8 **, 0xC);
    var_r4 = 0;
loop_7:
    if (var_r4 >= (s16) FIELD(lbl_804A2360, s16 *, 2)) {
        var_r3 = NULL;
    } else if ((s16) FIELD(var_r3, s16 *, 4) == 0) {
        FIELD(var_r3, s16 *, 4) = 1;
        FIELD(var_r3, s16 *, 0x10) = 0;
        FIELD(var_r3, s16 *, 0x12) = 0;
        FIELD(var_r3, s32 *, 0x14) = 0;
    } else {
        var_r3 += 0x18;
        var_r4 += 1;
        goto loop_7;
    }
    var_r27 = var_r3;
    if (var_r27 == NULL) {
        fn_800945E8(arg0);
        var_r3_2 = FIELD(lbl_804A2360, u8 **, 0xC);
        var_r4_2 = 0;
loop_14:
        if (var_r4_2 >= (s16) FIELD(lbl_804A2360, s16 *, 2)) {
            var_r3_2 = NULL;
        } else if ((s16) FIELD(var_r3_2, s16 *, 4) == 0) {
            FIELD(var_r3_2, s16 *, 4) = 1;
            FIELD(var_r3_2, s16 *, 0x10) = 0;
            FIELD(var_r3_2, s16 *, 0x12) = 0;
            FIELD(var_r3_2, s32 *, 0x14) = 0;
        } else {
            var_r3_2 += 0x18;
            var_r4_2 += 1;
            goto loop_14;
        }
        var_r27 = var_r3_2;
        if (var_r27 == NULL) {
            return NULL;
        }
        goto block_18;
    }
block_18:
    FIELD(var_r27, u16 *, 0x10) = arg3;
    FIELD(var_r27, u16 *, 0x12) = arg4;
    fn_800818FC(&sp1C, var_r22);
    if (arg3 == 0) {
        temp_r23 = arg4 + arg2;
        if (fn_80090850(var_r27 + 8, temp_r23, 2) < 0) {
            fn_800945E8(arg0);
            if (fn_80090850(var_r27 + 8, temp_r23, 2) < 0) {
                FIELD(var_r27, s16 *, 4) = 0;
                FIELD(var_r27, u8 **, 0x14) = NULL;
                return NULL;
            }
        }
        fn_8008190C(var_r27 + 8, &sp1C, temp_r23);
        goto block_27;
    }
    if (fn_80090850(var_r27 + 8, (s16) arg4, 2) < 0) {
        fn_800945E8(arg0);
        if (fn_80090850(var_r27 + 8, (s16) arg4, 2) < 0) {
            FIELD(var_r27, s16 *, 4) = 0;
            FIELD(var_r27, u8 **, 0x14) = NULL;
            return NULL;
        }
    }
    fn_8008190C(var_r27 + 8, &sp1C, (s16) arg4);
block_27:
    FIELD(var_r27, u8 **, 0x14) = NULL;
    var_r4_3 = FIELD(arg0, u8 **, 0x2C);
    if (var_r4_3 == NULL) {
        FIELD(arg0, u8 **, 0x30) = var_r27;
        FIELD(arg0, u8 **, 0x2C) = var_r27;
        goto block_44;
    }
    temp_r3_2 = FIELD(arg0, u8 **, 0x30);
    temp_r5 = FIELD(var_r27, u16 *, 0x10);
    if (temp_r5 > (u16) FIELD(temp_r3_2, u16 *, 0x10)) {
        FIELD(temp_r3_2, u8 **, 0x14) = var_r27;
        FIELD(arg0, u8 **, 0x30) = var_r27;
        goto block_44;
    }
    if (temp_r5 < (u16) FIELD(var_r4_3, u16 *, 0x10)) {
        FIELD(var_r27, u8 **, 0x14) = var_r4_3;
        FIELD(arg0, u8 **, 0x2C) = var_r27;
        goto block_44;
    }
    temp_r0 = FIELD(var_r4_3, u8 **, 0x14);
    var_r7 = FIELD(lbl_804A2360, s16 *, 2);
    var_r6 = temp_r0;
    if (temp_r0 == NULL) {
        fn_800814A0(var_r27 + 8);
        FIELD(var_r27, s16 *, 4) = 0;
        FIELD(var_r27, u8 **, 0x14) = NULL;
        return NULL;
    }
loop_42:
    if ((var_r6 != NULL) && (var_r7 > 0)) {
        temp_r3_3 = FIELD(var_r4_3, u16 *, 0x10);
        if ((temp_r5 > temp_r3_3) && (temp_r5 < (u16) FIELD(var_r6, u16 *, 0x10))) {
            FIELD(var_r27, u8 **, 0x14) = var_r6;
            FIELD(var_r4_3, u8 **, 0x14) = var_r27;
        } else if (temp_r5 == temp_r3_3) {
            fn_800814A0(var_r27 + 8);
            FIELD(var_r27, s16 *, 4) = 0;
            FIELD(var_r27, u8 **, 0x14) = NULL;
        } else {
            var_r4_3 = FIELD(var_r4_3, u8 **, 0x14);
            var_r7 -= 1;
            var_r6 = FIELD(var_r6, u8 **, 0x14);
            goto loop_42;
        }
    }
block_44:
    if ((u8) FIELD(arg0, u8 *, 0x23) == 0) {
        if (arg5 != 0) {
            return NULL;
        }
        FIELD(arg0, u8 *, 0x23) = 1U;
        goto block_48;
    }
block_48:
    var_r6_2 = 0;
    var_r7_2 = FIELD(arg0, u8 **, 0x2C);
    var_r4_4 = FIELD(lbl_804A2360, s16 *, 2);
    var_r5 = 0;
loop_54:
    if ((var_r7_2 == NULL) || (var_r4_4 <= 0)) {
        var_r0 = 0;
    } else if ((u16) FIELD(var_r7_2, u16 *, 0x10) != var_r6_2) {
        var_r0 = -1;
    } else {
        var_r5 += 1;
        if (var_r5 > (s16) FIELD(lbl_804A2360, s16 *, 4)) {
            var_r0 = -1;
        } else {
            temp_r0_2 = FIELD(var_r7_2, u16 *, 0x12);
            var_r4_4 -= 1;
            var_r7_2 = FIELD(var_r7_2, u8 **, 0x14);
            var_r6_2 += (s32) temp_r0_2 / 8;
            goto loop_54;
        }
    }
    if (var_r0 < 0) {
        return NULL;
    }
    temp_r3 = fn_80081C44();
    if (temp_r3 == NULL) {
        fn_80094698();
        return NULL;
    }
    FIELD(temp_r3, s32 *, 4) = 0;
    temp_r26 = temp_r3 + 0x18;
    var_r25 = 0;
    FIELD(temp_r3, s32 *, 8) = 0;
    var_r27_2 = 0;
    var_r29 = FIELD(arg0, u8 **, 0x2C);
    var_r28 = FIELD(lbl_804A2360, s16 *, 2);
loop_66:
    if ((var_r29 != NULL) && (var_r28 > 0)) {
        if (var_r27_2 == 0) {
            fn_80074960(temp_r3 + 0x10, var_r29 + 8, 8);
            FIELD(temp_r3, s32 *, 4) = 1;
            var_r27_2 += 1;
            FIELD(temp_r3, s32 *, 8) = (s32) FIELD(arg0, u16 *, 0x20);
            FIELD(temp_r3, s16 *, 0xC) = (s16) FIELD(arg0, u16 *, 0x20);
            fn_80074960(temp_r26 + 4, var_r29 + 8, 8);
            var_r25 = 2;
            FIELD(temp_r3, s32 *, 4) = (s32) (FIELD(temp_r3, s32 *, 4) + 1);
            FIELD(temp_r3, s32 *, 8) = (s32) (FIELD(temp_r3, s32 *, 8) + FIELD(var_r29, u16 *, 0x12));
            FIELD(temp_r3, s16 *, 0x18) = (s16) FIELD(var_r29, u16 *, 0x12);
            fn_800817EC(temp_r26 + 4, FIELD(arg0, u16 *, 0x20));
        } else {
            fn_80074960(temp_r3 + ((var_r25 * 0xC) + 0x10), var_r29 + 8, 8);
            FIELD(temp_r3, s32 *, 4) = (s32) (FIELD(temp_r3, s32 *, 4) + 1);
            var_r25 += 1;
            FIELD(temp_r3, s32 *, 8) = (s32) (FIELD(temp_r3, s32 *, 8) + FIELD(var_r29, u16 *, 0x12));
            *(temp_r3 + ((var_r27_2 * 0xC) + 0xC)) = (s16) FIELD(var_r29, u16 *, 0x12);
        }
        temp_r3_4 = var_r29;
        var_r29 = FIELD(var_r29, u8 **, 0x14);
        FIELD(temp_r3_4, s16 *, 4) = 0;
        var_r28 -= 1;
        var_r27_2 += 1;
        FIELD(temp_r3_4, s32 *, 0x14) = 0;
        goto loop_66;
    }
    return temp_r3;
}

void fn_80094154(void) {
    s16 var_r24;
    s16 var_r25;
    u8 temp_r3;
    u8 *temp_r22;
    u8 *temp_r3_2;
    u8 *var_r23;
    u8 *var_r30;
    u8 *var_r31;

    var_r30 = NULL;
    var_r25 = 0;
    var_r31 = FIELD(lbl_804A2360, u8 **, 0x10);
loop_16:
    if ((var_r31 != NULL) && (var_r25 < (s16) FIELD(lbl_804A2360, s16 *, 0))) {
        temp_r3 = FIELD(var_r31, u8 *, 0x22);
        if (temp_r3 != 0) {
            FIELD(var_r31, u8 *, 0x22) = (u8) (temp_r3 - 1);
        }
        if ((u8) FIELD(var_r31, u8 *, 0x22) != 0) {
            var_r30 = var_r31;
            var_r31 = FIELD(var_r31, u8 **, 0x28);
        } else {
            fn_80094270(var_r31);
            var_r23 = FIELD(var_r31, u8 **, 0x2C);
            var_r24 = 0;
loop_7:
            if ((var_r23 != NULL) && (var_r24 < (s16) FIELD(lbl_804A2360, s16 *, 2))) {
                temp_r22 = var_r23;
                var_r23 = FIELD(var_r23, u8 **, 0x14);
                fn_800814A0(temp_r22 + 8);
                FIELD(temp_r22, s16 *, 4) = 0;
                var_r24 += 1;
                FIELD(temp_r22, s32 *, 0x14) = 0;
                goto loop_7;
            }
            if (var_r30 != NULL) {
                FIELD(var_r30, u8 **, 0x28) = (u8 *) FIELD(var_r31, u8 **, 0x28);
            } else {
                FIELD(lbl_804A2360, u8 **, 0x10) = (u8 *) FIELD(var_r31, u8 **, 0x28);
            }
            if ((u8 *) FIELD(lbl_804A2360, u8 **, 0x14) == var_r31) {
                FIELD(lbl_804A2360, u8 **, 0x14) = var_r30;
            }
            temp_r3_2 = var_r31;
            var_r31 = FIELD(var_r31, u8 **, 0x28);
            FIELD(temp_r3_2, s16 *, 4) = 0;
            FIELD(temp_r3_2, s32 *, 0x28) = 0;
            FIELD(temp_r3_2, s16 *, 0x24) = 0;
        }
        var_r25 += 1;
        goto loop_16;
    }
}

s32 fn_80094270(u8 *arg0) {
    s32 sp18;
    s8 sp15;
    s8 sp14;
    s32 sp10;
    s8 spD;
    s8 spC;
    s32 temp_r0;
    u32 temp_r3;
    u8 *temp_r3_2;

    temp_r3_2 = FIELD(arg0, u8 **, 0x2C);
    if (temp_r3_2 == NULL) {
        return 0;
    }
    if ((u16) FIELD(temp_r3_2, u16 *, 0x10) != 0) {
        return 0;
    }
    temp_r3 = fn_80081840(temp_r3_2 + 8);
    if (temp_r3 == 0U) {
        return -1;
    }
    temp_r0 = FIELD(arg0, s32 *, 8);
    switch (temp_r0) {                              /* irregular */
    case 4:
        sp14 = 0xB;
        sp15 = 1;
        sp18 = 0;
        return fn_8008801C(&sp14, temp_r3, FIELD(arg0, s16 *, 0x24));
    case 6:
        spC = 3;
        spD = 1;
        sp10 = 0;
        return fn_800886D4(&spC, temp_r3, FIELD(arg0, s16 *, 0x24));
    case 5:
        /* fallthrough */
    default:
        return -1;
    }
}

s32 fn_8009436C(s32 arg0, u32 arg1) {
    s16 var_r29;
    u8 *var_r27;
    u8 *var_r28;

    if ((u8 *) FIELD(lbl_804A2360, u8 **, 0x10) == NULL) {
        return -1;
    }
    var_r28 = FIELD(lbl_804A2360, u8 **, 0x10);
    var_r27 = NULL;
    var_r29 = 0;
loop_12:
    if ((var_r28 == NULL) || (var_r29 >= (s16) FIELD(lbl_804A2360, s16 *, 0))) {
        return -1;
    }
    if ((fn_80088DC0(var_r28 + 8, arg0) == 0) && ((u32) FIELD(var_r28, u32 *, 0x1C) == arg1)) {
        if (var_r27 != NULL) {
            FIELD(var_r27, u8 **, 0x28) = (u8 *) FIELD(var_r28, u8 **, 0x28);
        } else {
            FIELD(lbl_804A2360, u8 **, 0x10) = (u8 *) FIELD(var_r28, u8 **, 0x28);
        }
        if ((u8 *) FIELD(lbl_804A2360, u8 **, 0x14) == var_r28) {
            FIELD(lbl_804A2360, u8 **, 0x14) = var_r27;
        }
        FIELD(var_r28, s16 *, 4) = 0;
        FIELD(var_r28, u8 **, 0x28) = NULL;
        FIELD(var_r28, s16 *, 0x24) = 0;
        return 0;
    }
    var_r27 = var_r28;
    var_r28 = FIELD(var_r28, u8 **, 0x28);
    var_r29 += 1;
    goto loop_12;
}

u8 *fn_80094458(s32 arg0, s32 arg1, s8 arg2) {
    s16 var_r3;
    s16 var_r3_2;
    u8 *var_r26;

    var_r3 = 0;
    var_r26 = FIELD(lbl_804A2360, u8 **, 8);
loop_4:
    if (var_r3 >= (s16) FIELD(lbl_804A2360, s16 *, 0)) {
        var_r26 = NULL;
    } else if ((s16) FIELD(var_r26, s16 *, 4) == 0) {
        FIELD(var_r26, s16 *, 4) = 1;
        FIELD(var_r26, s16 *, 0x20) = 0;
        FIELD(var_r26, s32 *, 0x1C) = 0;
        fn_80074940(var_r26 + 8, 0, 0x14);
        FIELD(var_r26, s8 *, 0x22) = 0;
        FIELD(var_r26, s8 *, 0x23) = 0;
        FIELD(var_r26, s32 *, 0x28) = 0;
        FIELD(var_r26, s32 *, 0x30) = 0;
        FIELD(var_r26, s32 *, 0x2C) = 0;
    } else {
        var_r3 += 1;
        var_r26 += 0x34;
        goto loop_4;
    }
    if (var_r26 == NULL) {
        fn_80094698();
        var_r26 = FIELD(lbl_804A2360, u8 **, 8);
        var_r3_2 = 0;
loop_11:
        if (var_r3_2 >= (s16) FIELD(lbl_804A2360, s16 *, 0)) {
            var_r26 = NULL;
        } else if ((s16) FIELD(var_r26, s16 *, 4) == 0) {
            FIELD(var_r26, s16 *, 4) = 1;
            FIELD(var_r26, s16 *, 0x20) = 0;
            FIELD(var_r26, s32 *, 0x1C) = 0;
            fn_80074940(var_r26 + 8, 0, 0x14);
            FIELD(var_r26, s8 *, 0x22) = 0;
            FIELD(var_r26, s8 *, 0x23) = 0;
            FIELD(var_r26, s32 *, 0x28) = 0;
            FIELD(var_r26, s32 *, 0x30) = 0;
            FIELD(var_r26, s32 *, 0x2C) = 0;
        } else {
            var_r3_2 += 1;
            var_r26 += 0x34;
            goto loop_11;
        }
        if (var_r26 == NULL) {
            return NULL;
        }
        goto block_15;
    }
block_15:
    if ((u8 *) FIELD(lbl_804A2360, u8 **, 0x10) == NULL) {
        FIELD(lbl_804A2360, u8 **, 0x14) = var_r26;
        FIELD(lbl_804A2360, u8 **, 0x10) = var_r26;
    } else {
        FIELD(FIELD(lbl_804A2360, u8 **, 0x14), u8 **, 0x28) = var_r26;
        FIELD(lbl_804A2360, u8 **, 0x14) = var_r26;
    }
    fn_80074960(var_r26 + 8, arg0, 0x14);
    FIELD(var_r26, s32 *, 0x1C) = arg1;
    FIELD(var_r26, s8 *, 0x23) = 0;
    FIELD(var_r26, s8 *, 0x22) = arg2;
    FIELD(var_r26, s32 *, 0x28) = 0;
    FIELD(var_r26, s32 *, 0x30) = 0;
    FIELD(var_r26, s32 *, 0x2C) = 0;
    return var_r26;
}

s32 fn_800945E8(u8 *arg0) {
    s16 var_r26;
    u8 *temp_r28;
    u8 *var_r27;
    u8 *var_r29;

    var_r26 = FIELD(lbl_804A2360, s16 *, 0);
    var_r27 = FIELD(lbl_804A2360, u8 **, 8);
loop_8:
    if (var_r26 > 0) {
        if (((s16) FIELD(var_r27, s16 *, 4) == 1) && (var_r27 != arg0)) {
            var_r29 = FIELD(var_r27, u8 **, 0x2C);
loop_5:
            if (var_r29 != NULL) {
                temp_r28 = var_r29;
                var_r29 = FIELD(var_r29, u8 **, 0x14);
                fn_800814A0(temp_r28 + 8);
                FIELD(temp_r28, s16 *, 4) = 0;
                FIELD(temp_r28, s32 *, 0x14) = 0;
                goto loop_5;
            }
            FIELD(var_r27, s16 *, 4) = 0;
            FIELD(var_r27, s32 *, 0x28) = 0;
            FIELD(var_r27, s16 *, 0x24) = 0;
        }
        var_r26 -= 1;
        var_r27 += 0x34;
        goto loop_8;
    }
    FIELD(arg0, s32 *, 0x28) = 0;
    FIELD(lbl_804A2360, u8 **, 0x10) = arg0;
    FIELD(lbl_804A2360, u8 **, 0x14) = arg0;
    return 0;
}

s32 fn_80094698(void) {
    s16 var_r29;
    s16 var_r5;
    u8 *var_r28;
    u8 *var_r4;

    var_r5 = FIELD(lbl_804A2360, s16 *, 0);
    var_r4 = FIELD(lbl_804A2360, u8 **, 8);
loop_4:
    if (var_r5 > 0) {
        if ((s16) FIELD(var_r4, s16 *, 4) == 1) {
            FIELD(var_r4, s16 *, 4) = 0;
            FIELD(var_r4, s32 *, 0x28) = 0;
            FIELD(var_r4, s16 *, 0x24) = 0;
        }
        var_r5 -= 1;
        var_r4 += 0x34;
        goto loop_4;
    }
    var_r29 = FIELD(lbl_804A2360, s16 *, 2);
    var_r28 = FIELD(lbl_804A2360, u8 **, 0xC);
loop_9:
    if (var_r29 > 0) {
        if ((s16) FIELD(var_r28, s16 *, 4) == 1) {
            fn_800814A0(var_r28 + 8);
            FIELD(var_r28, s16 *, 4) = 0;
            FIELD(var_r28, s32 *, 0x14) = 0;
        }
        var_r29 -= 1;
        var_r28 += 0x18;
        goto loop_9;
    }
    FIELD(lbl_804A2360, s32 *, 0x10) = 0;
    FIELD(lbl_804A2360, s32 *, 0x14) = 0;
    return 0;
}

/* The ones' complement sum of n 16-bit words (BSD in_cksum style; an odd
 * leading byte is folded in through a byte union). */
u16 fn_80094760(u16* w, s16 n) {
    union {
        u8 c[2];
        u16 s;
    } u;
    u32 odd;
    u32 sum;

    if (n <= 0) {
        return 0;
    }
    u.s = 0;
    odd = 0;
    sum = 0;
    if ((u32)w & 1) {
        u.c[1] = *(u8*)w;
        w = (u16*)((u8*)w + 1);
        n--;
        odd = 1;
    }
    while (n > 0) {
        if (((u32)w & 0xF) == 0 && n >= 8) {
            break;
        }
        sum += *w++;
        n--;
    }
    if (n > 8) {
        sum += *w;
        n--;
        while (n > 8) {
            n -= 8;
            sum += w[1] + w[2] + w[3] + w[4] + w[5] + w[6] + w[7] + w[8];
            w += 8;
        }
        w++;
    }
    while (n >= 8) {
        n -= 8;
        sum += w[0] + w[1] + w[2] + w[3] + w[4] + w[5] + w[6] + w[7];
        w += 8;
    }
    while (n > 0) {
        sum += *w++;
        n--;
    }
    if (odd) {
        u.c[0] = *(u8*)w;
        sum += u.s;
        sum = (sum << 8) | (sum >> 24);
    }
    sum = (sum >> 16) + (sum & 0xFFFF);
    sum += sum >> 16;
    return sum;
}

void fn_800948FC(void) {
    fn_80074940(lbl_804A2378, 0, 0x108);
    fn_80073924();
}

void fn_80094930(void) {
    fn_80074940(lbl_804A2378, 0, 0x108);
    FIELD(lbl_804A2378, s32 *, 0x10) = 0x14;
    fn_800739C0();
}

s32 fn_80094978(void) {
    fn_800741A8(FIELD(lbl_804A2378, s32 *, 0));
    fn_8007456C(FIELD(lbl_804A2378, s32 *, 0xC));
    fn_8007456C(FIELD(lbl_804A2378, s32 *, 8));
    fn_800745C8(FIELD(lbl_804A2378, s32 *, 0xC));
    fn_800745C8(FIELD(lbl_804A2378, s32 *, 8));
    fn_80074084(FIELD(lbl_804A2378, s32 *, 4));
    fn_80074188(FIELD(lbl_804A2378, s32 *, 0));
    fn_800741C8(FIELD(lbl_804A2378, s32 *, 0));
    return 0;
}

s32 fn_80094A00(void) {
    if (fn_800740D4(lbl_804A2378 + 4) < 0) {
        return -0x100;
    }
    if (fn_80074290(lbl_804A2378) < 0) {
        fn_80074084(FIELD(lbl_804A2378, s32 *, 4));
        return -0x100;
    }
    if (fn_80074614(fn_80094EA4, lbl_804A2378 + 8) < 0) {
        fn_80074084(FIELD(lbl_804A2378, s32 *, 4));
        fn_800741C8(FIELD(lbl_804A2378, s32 *, 0));
        return -0x100;
    }
    if (fn_80074614(fn_80094B68, lbl_804A2378 + 0xC) < 0) {
        fn_800745C8(FIELD(lbl_804A2378, s32 *, 8));
        fn_80074084(FIELD(lbl_804A2378, s32 *, 4));
        fn_800741C8(FIELD(lbl_804A2378, s32 *, 0));
        return -0x100;
    }
    fn_800745A8(FIELD(lbl_804A2378, s32 *, 8));
    fn_800745A8(FIELD(lbl_804A2378, s32 *, 0xC));
    return 0;
}

void fn_80094B04(void) {
    u32 sp8;

    fn_8007439C(&sp8);
    if ((sp8 != (u32) FIELD(lbl_804A2378, u32 *, 8)) && (sp8 != (u32) FIELD(lbl_804A2378, u32 *, 0xC))) {
        fn_80074188(FIELD(lbl_804A2378, s32 *, 0));
        fn_80074508();
        fn_800741A8(FIELD(lbl_804A2378, s32 *, 0));
    }
}

void fn_80094B68(void) {
    u32 sp8;
    u8 * var_r29;
    s16 var_r31;
    s16 var_r5;
    s32 temp_r4;
    u32 temp_r0;
    u32 temp_r3;
    u32 temp_r3_2;
    u32 var_r0;

loop_1:
    fn_800743CC(FIELD(lbl_804A2378, s32 *, 0x10));
    var_r29 = lbl_804A2378;
    var_r31 = 0;
loop_20:
    if (var_r31 < 0xB) {
        if (((s16) FIELD(var_r29, s16 *, 0x2C) != 0) && (((s32 (*)()) FIELD(var_r29, s32 (**)(), 0x3C)) != NULL)) {
            fn_80073DF8(&sp8);
            temp_r3 = FIELD(var_r29, u32 *, 0x34);
            var_r5 = 0;
            temp_r0 = FIELD(var_r29, u32 *, 0x38);
            if (temp_r3 < temp_r0) {
                if ((temp_r0 <= sp8) || (sp8 < temp_r3)) {
                    var_r5 = 1;
                }
            } else if ((temp_r0 <= sp8) && (sp8 < temp_r3)) {
                var_r5 = 1;
            }
            if (var_r5 != 0) {
                if ((s16) FIELD(var_r29, s16 *, 0x2E) != 0) {
                    fn_800741A8(FIELD(lbl_804A2378, s32 *, 0));
                }
                FIELD(var_r29, s32 (**)(), 0x3C)();
                if ((s16) FIELD(var_r29, s16 *, 0x2E) != 0) {
                    fn_80074188(FIELD(lbl_804A2378, s32 *, 0));
                }
                temp_r4 = FIELD(var_r29, s32 *, 0x30);
                temp_r3_2 = FIELD(var_r29, u32 *, 0x38) + temp_r4;
                var_r0 = temp_r3_2;
                if ((temp_r3_2 - sp8) <= 0) {
                    var_r0 = sp8 + temp_r4;
                }
                FIELD(var_r29, u32 *, 0x34) = sp8;
                FIELD(var_r29, u32 *, 0x38) = var_r0;
            }
        }
        var_r29 += 0x14;
        var_r31 += 1;
        goto loop_20;
    }
    goto loop_1;
}

s32 fn_80094C80(void (*arg0)()) {
    u8 * var_r5;
    s16 var_r6;
    u8 *temp_r4;

    if (arg0 == 0U) {
        return -0x100;
    }
    var_r5 = lbl_804A2378;
    var_r6 = 0;
loop_7:
    if (var_r6 >= 0xB) {
        return -0x100;
    }
    if (((s16) FIELD(var_r5, s16 *, 0x2C) != 0) && ((u32) FIELD(var_r5, u32 *, 0x3C) == (u32) arg0)) {
        temp_r4 = lbl_804A2378 + (var_r6 * 0x14);
        FIELD(temp_r4, s16 *, 0x2C) = 0;
        FIELD(temp_r4, s32 *, 0x3C) = 0;
        FIELD(temp_r4, s16 *, 0x2E) = 0;
        FIELD(temp_r4, s32 *, 0x30) = 0;
        FIELD(temp_r4, s32 *, 0x34) = 0;
        FIELD(temp_r4, s32 *, 0x38) = 0;
        return 0;
    }
    var_r5 += 0x14;
    var_r6 += 1;
    goto loop_7;
}

s32 fn_80094D08(s32 arg0, s16 arg1, void (*arg2)()) {
    s32 sp14;
    u8 * var_r3;
    u8 * var_r3_2;
    s16 var_r30;
    s16 var_r4;
    s16 var_r6;
    s32 var_r27;
    u32 var_r7;
    u8 *temp_r4;

    var_r27 = arg0;
    if (arg2 == 0U) {
        return -0x100;
    }
    if (var_r27 < (s32) FIELD(lbl_804A2378, s32 *, 0x10)) {
        var_r27 = FIELD(lbl_804A2378, s32 *, 0x10);
    }
    var_r3 = lbl_804A2378;
    var_r30 = -1;
    var_r4 = 0;
loop_11:
    if (var_r4 >= 0xB) {
        if ((var_r30 < 0) || (var_r30 >= 0xB)) {
            return -0x100;
        }
        fn_80073DF8(&sp14);
        var_r7 = sp14 + var_r27;
        if (var_r27 > (s32) FIELD(lbl_804A2378, s32 *, 0x10)) {
            var_r3_2 = lbl_804A2378;
            var_r6 = 0;
loop_22:
            if (var_r6 < 0xB) {
                if (((s16) FIELD(var_r3_2, s16 *, 0x2C) != 0) && ((u32) FIELD(var_r3_2, u32 *, 0x38) == var_r7) && ((s32) FIELD(var_r3_2, s32 *, 0x30) > (s32) FIELD(lbl_804A2378, s32 *, 0x10))) {
                    var_r7 += FIELD(lbl_804A2378, s32 *, 0x10);
                }
                var_r3_2 += 0x14;
                var_r6 += 1;
                goto loop_22;
            }
        }
        temp_r4 = lbl_804A2378 + (var_r30 * 0x14);
        FIELD(temp_r4, s32 *, 0x30) = var_r27;
        FIELD(temp_r4, s32 *, 0x34) = sp14;
        FIELD(temp_r4, u32 *, 0x38) = var_r7;
        FIELD(temp_r4, s16 *, 0x2E) = arg1;
        FIELD(temp_r4, u32 *, 0x3C) = (u32) arg2;
        FIELD(temp_r4, s16 *, 0x2C) = 1;
        return 0;
    }
    if ((s16) FIELD(var_r3, s16 *, 0x2C) != 0) {
        if ((u32) FIELD(var_r3, u32 *, 0x3C) == (u32) arg2) {
            return -0x100;
        }
        goto block_10;
    }
    if (var_r30 < 0) {
        var_r30 = var_r4;
    }
block_10:
    var_r3 += 0x14;
    var_r4 += 1;
    goto loop_11;
}

/* A message to the IP input thread (12 bytes). */
typedef struct IpMsg {
    /* 0x0 */ s16 m0;
    /* 0x2 */ s16 m2;
    /* 0x4 */ s16 mType;
    /* 0x6 */ s16 m6;
    /* 0x8 */ s32 m8;
} IpMsg;

typedef void (*IpMsgHandler)(s32 a, s16 b, s16 c, s16 d);

/* The handlers by message type (3 of 8 bytes at lbl_804A2378 + 0x14). */
typedef struct IpMsgSlot {
    /* 0x0 */ s16 mUsed;
    /* 0x2 */ u16 mType;
    /* 0x4 */ IpMsgHandler mFunc;
} IpMsgSlot;

void fn_80094E5C(s32 arg0, s16 arg1, s16 arg2, s16 arg3, s16 arg4) {
    IpMsg m;

    m.m0 = arg2;
    m.m2 = arg3;
    m.mType = arg4;
    m.m6 = arg1;
    m.m8 = arg0;
    fn_80073F28(FIELD(lbl_804A2378, s32 *, 4), &m, 0xC, lbl_804A2378);
}

void fn_80094EA4(void) {
    IpMsg m;
    IpMsgSlot* slot;
    s16 i;

    for (;;) {
        fn_80073E7C(FIELD(lbl_804A2378, s32 *, 4), &m, 0xC);
        fn_800741A8(FIELD(lbl_804A2378, s32 *, 0));
        slot = (IpMsgSlot*)(lbl_804A2378 + 0x14);
        for (i = 0; i < 3; i++, slot++) {
            if (slot->mUsed != 0 && slot->mType == (u16)m.mType) {
                if (((IpMsgSlot*)(lbl_804A2378 + 0x14))[i].mFunc != 0) {
                    ((IpMsgSlot*)(lbl_804A2378 + 0x14))[i].mFunc(m.m8, m.m6, m.m0, m.m2);
                }
                break;
            }
        }
        fn_80074188(FIELD(lbl_804A2378, s32 *, 0));
        fn_80084C44(m.m0, m.m2, m.m8);
        fn_80074508();
    }
}

s32 fn_80094F64(u16 arg0) {
    u8 * var_r5;
    s16 var_r6;
    u8 *temp_r4;

    var_r5 = lbl_804A2378;
    var_r6 = 0;
loop_5:
    if (var_r6 >= 3) {
        return -0x100;
    }
    if (((s16) FIELD(var_r5, s16 *, 0x14) != 0) && ((u16) FIELD(var_r5, u16 *, 0x16) == arg0)) {
        temp_r4 = lbl_804A2378 + (var_r6 * 8);
        FIELD(temp_r4, s16 *, 0x14) = 0;
        FIELD(temp_r4, s16 *, 0x16) = 0;
        FIELD(temp_r4, s32 *, 0x18) = 0;
        return 0;
    }
    var_r5 += 8;
    var_r6 += 1;
    goto loop_5;
}

s32 fn_80094FD4(u16 arg0, u32 arg1) {
    u8 * var_r7;
    s16 var_r8;
    s16 var_r9;
    u8 *temp_r5;

    if (arg1 == 0U) {
        return -0x100;
    }
    var_r7 = lbl_804A2378;
    var_r9 = -1;
    var_r8 = 0;
loop_9:
    if (var_r8 >= 3) {
        if ((var_r9 < 0) || (var_r9 >= 3)) {
            return -0x100;
        }
        temp_r5 = lbl_804A2378 + (var_r9 * 8);
        FIELD(temp_r5, s16 *, 0x14) = 1;
        FIELD(temp_r5, u16 *, 0x16) = arg0;
        FIELD(temp_r5, u32 *, 0x18) = arg1;
        return 0;
    }
    if ((s16) FIELD(var_r7, s16 *, 0x14) != 0) {
        if ((u16) FIELD(var_r7, u16 *, 0x16) == arg0) {
            return -0x100;
        }
        goto block_8;
    }
    if (var_r9 < 0) {
        var_r9 = var_r8;
    }
block_8:
    var_r7 += 8;
    var_r8 += 1;
    goto loop_9;
}

s32 fn_8009507C(void) {
    fn_80094C80(fn_80095538);
    fn_80094C80(fn_80095270);
    fn_80073274(((u8*)&lbl_804A2480));
    FIELD(&lbl_804A2480, s16 *, 4) = 0;
    return 0;
}

s32 fn_800950D4(void) {
    s16 var_r9;
    u8 temp_r0;
    u8 *var_r10;

    fn_80073278(((u8*)&lbl_804A2480));
    var_r10 = ((u8*)gTcbTable);
    var_r9 = 0;
loop_2:
    if (var_r9 < (s16) FIELD(&lbl_804A2480, s16 *, 4)) {
        FIELD(var_r10, s16 *, 8) = -1;
        temp_r0 = (u8) var_r9;
        var_r9 += 1;
        FIELD(var_r10, s16 *, 4) = 0;
        FIELD(var_r10, s8 *, 0) = 0x54;
        FIELD(var_r10, s8 *, 1) = 0x43;
        FIELD(var_r10, s8 *, 2) = 0x42;
        FIELD(var_r10, u8 *, 3) = temp_r0;
        var_r10 += 0x55C;
        goto loop_2;
    }
    FIELD(&lbl_804A2480, s16 *, 6) = (s16) FIELD(&lbl_804A2480, s16 *, 4);
    FIELD(&lbl_804A2480, s16 *, 0x10) = 0;
    fn_80073E4C(((u8*)&lbl_804A2480) + 0x18);
    FIELD(&lbl_804A2480, s16 *, 0x14) = 0x7FF;
    FIELD(&lbl_804A2480, s16 *, 0x12) = 0x400;
    FIELD(&lbl_804A2480, s16 *, 0x22) = 0x3840;
    FIELD(&lbl_804A2480, s16 *, 0x20) = 0x96;
    FIELD(&lbl_804A2480, s16 *, 0x1E) = 3;
    FIELD(&lbl_804A2480, u8 *, 0x50) = 0U;
    FIELD(&lbl_804A2480, u8 *, 0x50) = (u8) (FIELD(&lbl_804A2480, u8 *, 0x50) | 1);
    FIELD(&lbl_804A2480, s8 *, 0xA2) = 2;
    FIELD(&lbl_804A2480, s8 *, 0x51) = 0x14;
    FIELD(&lbl_804A2480, s8 *, 0x52) = 0;
    FIELD(&lbl_804A2480, s8 *, 0x53) = 2;
    FIELD(&lbl_804A2480, s8 *, 0x54) = 0x12;
    FIELD(&lbl_804A2480, s8 *, 0x55) = 0x10;
    FIELD(&lbl_804A2480, s8 *, 0x56) = 0x10;
    FIELD(&lbl_804A2480, s8 *, 0x57) = 0x11;
    FIELD(&lbl_804A2480, s8 *, 0x58) = 0x11;
    FIELD(&lbl_804A2480, s8 *, 0x59) = 0x11;
    FIELD(&lbl_804A2480, s8 *, 0x5A) = 0x10;
    FIELD(&lbl_804A2480, s8 *, 0x5B) = 0x10;
    FIELD(&lbl_804A2480, s16 *, 0x5C) = 1;
    FIELD(&lbl_804A2480, s16 *, 0x5E) = 2;
    FIELD(&lbl_804A2480, s16 *, 0x60) = 4;
    FIELD(&lbl_804A2480, s16 *, 0x62) = 8;
    FIELD(&lbl_804A2480, s16 *, 0x64) = 0x10;
    FIELD(&lbl_804A2480, s16 *, 0x66) = 0x20;
    FIELD(&lbl_804A2480, s16 *, 0x68) = 0x40;
    FIELD(&lbl_804A2480, s16 *, 0x6A) = 0x40;
    FIELD(&lbl_804A2480, s16 *, 0x6C) = 0x40;
    FIELD(&lbl_804A2480, s16 *, 0x6E) = 0x40;
    FIELD(&lbl_804A2480, s16 *, 0x70) = 0x40;
    FIELD(&lbl_804A2480, s16 *, 0x72) = 0x40;
    FIELD(&lbl_804A2480, s16 *, 0x74) = 0x40;
    fn_80094D08(0x1F4, 1, fn_80095538);
    fn_80094D08(0x64, 1, fn_80095270);
    return 0;
}

void fn_80095270(void) {
    s16 temp_r3;
    s16 var_r29;
    u32 temp_r3_2;
    u32 temp_r3_3;
    u32 temp_r3_4;
    u8 *var_r28;

    var_r29 = 0;
    var_r28 = ((u8*)gTcbTable);
loop_18:
    if (var_r29 < (s16) FIELD(&lbl_804A2480, s16 *, 4)) {
        if ((u16) FIELD(var_r28, u16 *, 4) != 0) {
            temp_r3 = FIELD(var_r28, s16 *, 0x538);
            if (temp_r3 != 0) {
                FIELD(var_r28, s16 *, 0x538) = (s16) (temp_r3 - 1);
                if ((s16) FIELD(var_r28, s16 *, 0x538) == 0) {
                    FIELD(var_r28, s16 *, 0x538) = (s16) (FIELD(&lbl_804A2480, s16 *, 0xA0) / 100);
                    FIELD(var_r28, u8 *, 0xB) = (u8) (FIELD(var_r28, u8 *, 0xB) | 1);
                    fn_80095930(var_r28);
                }
            }
            temp_r3_2 = FIELD(var_r28, u32 *, 0x550);
            if ((temp_r3_2 != 0U) && (FIELD(var_r28, u8 *, 0x2A4) & 1)) {
                FIELD(var_r28, u32 *, 0x550) = (u32) (temp_r3_2 - 1);
                if ((u32) FIELD(var_r28, u32 *, 0x550) == 0U) {
                    fn_80098B70((s16) ((var_r28 - ((u8*)gTcbTable)) / 1372), 2);
                }
            }
            temp_r3_3 = FIELD(var_r28, u32 *, 0x554);
            if ((temp_r3_3 != 0U) && (FIELD(var_r28, u8 *, 0x2B4) & 1)) {
                FIELD(var_r28, u32 *, 0x554) = (u32) (temp_r3_3 - 1);
                if ((u32) FIELD(var_r28, u32 *, 0x554) == 0U) {
                    fn_80098B70((s16) ((var_r28 - ((u8*)gTcbTable)) / 1372), 1);
                }
            }
            temp_r3_4 = FIELD(var_r28, u32 *, 0x558);
            if ((temp_r3_4 != 0U) && (FIELD(var_r28, u8 *, 0x2BC) & 1)) {
                FIELD(var_r28, u32 *, 0x558) = (u32) (temp_r3_4 - 1);
                if ((u32) FIELD(var_r28, u32 *, 0x558) == 0U) {
                    fn_80098B70((s16) ((var_r28 - ((u8*)gTcbTable)) / 1372), 4);
                }
            }
        }
        var_r28 += 0x55C;
        var_r29 += 1;
        goto loop_18;
    }
}

void fn_8009541C(u8 *arg0, s16 arg1) {
    s16 temp_r31;

    temp_r31 = (s16) ((arg0 - ((u8*)gTcbTable)) / 1372);
    if ((s16) FIELD(arg0, s16 *, 6) >= 3) {
        FIELD(arg0, s16 *, 6) = 0;
        fn_80095930(arg0);
    }
    FIELD(arg0, s8 *, 0xE) = (s8) arg1;
    if (arg1 != 4) {
        fn_8009E410(temp_r31, FIELD(arg0, s32 *, 0x1FC), -5);
        fn_8009DFD8(temp_r31, FIELD(arg0, s32 *, 0x200), -5);
        fn_8009F018(temp_r31, FIELD(arg0, s32 *, 0x2D0), 3, 0xA);
    } else {
        fn_8009E410(temp_r31, FIELD(arg0, s32 *, 0x1FC), -8);
        fn_8009DFD8(temp_r31, FIELD(arg0, s32 *, 0x200), -8);
        fn_8009F018(temp_r31, FIELD(arg0, s32 *, 0x2D0), 3, 0xB);
    }
    if (fn_80096544(arg0) != 0U) {
        FIELD(arg0, s16 *, 6) = -1;
    }
}

void fn_80095538(void) {
    s16 temp_r3;
    s16 temp_r3_2;
    s16 var_r27;
    s16 var_r28;
    u16 temp_r0;
    u8 *var_r29;
    u8 *var_r30;

    var_r28 = 0;
    FIELD(&lbl_804A2480, s16 *, 0x24) = (s16) (FIELD(&lbl_804A2480, s16 *, 0x20) * 8);
    var_r29 = ((u8*)gTcbTable);
loop_12:
    if (var_r28 < (s16) FIELD(&lbl_804A2480, s16 *, 4)) {
        temp_r0 = FIELD(var_r29, u16 *, 4);
        if ((temp_r0 != 0) && (temp_r0 == 1)) {
            var_r30 = var_r29;
            var_r27 = 0;
loop_8:
            if (var_r27 < 4) {
                temp_r3 = FIELD(var_r30, s16 *, 0x25C);
                if (temp_r3 > 0) {
                    FIELD(var_r30, s16 *, 0x25C) = (s16) (temp_r3 - 1);
                    if ((s16) FIELD(var_r30, s16 *, 0x25C) == 0) {
                        fn_80095628(var_r29, var_r27);
                    }
                }
                var_r30 += 2;
                var_r27 += 1;
                goto loop_8;
            }
            FIELD(var_r29, s16 *, 0x244) = (s16) (FIELD(var_r29, s16 *, 0x244) + 1);
            temp_r3_2 = FIELD(var_r29, s16 *, 0x246);
            if (temp_r3_2 != 0) {
                FIELD(var_r29, s16 *, 0x246) = (s16) (temp_r3_2 + 1);
            }
        }
        var_r29 += 0x55C;
        var_r28 += 1;
        goto loop_12;
    }
    FIELD(&lbl_804A2480, s32 *, 0x18) = (s32) (FIELD(&lbl_804A2480, s32 *, 0x18) + 0xFA00);
}

s32 fn_80095628(u8 *arg0, s16 arg1) {
    s16 temp_r0_3;
    s16 temp_r3_4;
    s16 temp_r3_5;
    s16 temp_r3_6;
    s16 temp_r4;
    s16 var_r0_2;
    s16 var_r0_3;
    u16 temp_r0_2;
    u16 temp_r3_2;
    u32 temp_r0;
    u32 temp_r3;
    u32 temp_r3_3;
    u32 var_r0;
    u32 var_r4;

    switch (arg1) {                                 /* irregular */
    case 3:
        if (((s16) FIELD(arg0, s16 *, 6) != 0xA) && ((s16) FIELD(arg0, s16 *, 0x244) <= (s16) FIELD(&lbl_804A2480, s16 *, 0x24))) {
            FIELD(arg0, s16 *, 0x262) = (s16) FIELD(&lbl_804A2480, s16 *, 0x20);
        } else {
            fn_80096544(arg0);
        }
        break;
    case 0:
        FIELD(arg0, u32 *, 0x258) = (u32) (FIELD(arg0, u32 *, 0x258) + 1);
        temp_r0 = FIELD(arg0, u32 *, 0x258);
        if (temp_r0 > 0xCU) {
            FIELD(arg0, u32 *, 0x258) = 0xCU;
            fn_8009541C(arg0, 4);
        } else {
            FIELD(arg0, u16 *, 0x254) = (u16) ((((s16) FIELD(arg0, s16 *, 0x24C) >> 3) + FIELD(arg0, s16 *, 0x24E)) * FIELD((((u8*)&lbl_804A2480) + (temp_r0 * 2)), s16 *, 0x5C));
            temp_r0_2 = FIELD(arg0, u16 *, 0x254);
            if (temp_r0_2 < 2U) {
                FIELD(arg0, u16 *, 0x254) = 2U;
            } else if (temp_r0_2 > 0x80U) {
                FIELD(arg0, u16 *, 0x254) = 0x80U;
            }
            FIELD(arg0, s16 *, 0x25C) = (s16) FIELD(arg0, u16 *, 0x254);
            if ((u32) FIELD(arg0, u32 *, 0x258) > 3U) {
                FIELD(arg0, s16 *, 0x24E) = (s16) (FIELD(arg0, s16 *, 0x24E) + ((s16) FIELD(arg0, s16 *, 0x24C) >> 3));
                FIELD(arg0, s16 *, 0x24C) = 0;
            }
            fn_80098320(arg0);
            FIELD(arg0, s32 *, 0x2EC) = 0;
            FIELD(arg0, s32 *, 0x2F0) = 0;
            FIELD(arg0, s32 *, 0x2F4) = (s32) FIELD(arg0, s32 *, 0x208);
            FIELD(arg0, s32 *, 0x20C) = (s32) FIELD(arg0, s32 *, 0x208);
            FIELD(arg0, s16 *, 0x246) = 0;
            var_r0 = FIELD(arg0, u32 *, 0x220);
            temp_r3 = FIELD(arg0, u32 *, 0x23C);
            if (var_r0 < temp_r3) {

            } else {
                var_r0 = temp_r3;
            }
            temp_r3_2 = FIELD(arg0, u16 *, 0x264);
            var_r4 = (u32) (var_r0 >> 1U) / temp_r3_2;
            if ((s32) var_r4 < 2) {
                var_r4 = 2;
            }
            FIELD(arg0, u32 *, 0x23C) = (u32) temp_r3_2;
            FIELD(arg0, s32 *, 0x240) = (s32) (var_r4 * FIELD(arg0, u16 *, 0x264));
            fn_80095930(arg0);
        }
        break;
    case 1:
        FIELD(arg0, s16 *, 0x25E) = (s16) (((s32) (((s16) FIELD(arg0, s16 *, 0x24C) >> 2) + FIELD(arg0, s16 *, 0x24E)) >> 1) * FIELD((((u8*)&lbl_804A2480) + (FIELD(arg0, u32 *, 0x258) * 2)), s16 *, 0x5C));
        temp_r0_3 = FIELD(arg0, s16 *, 0x25E);
        if (temp_r0_3 < 0xA) {
            FIELD(arg0, s16 *, 0x25E) = 0xA;
        } else if (temp_r0_3 > 0x78) {
            FIELD(arg0, s16 *, 0x25E) = 0x78;
        }
        temp_r3_3 = FIELD(arg0, u32 *, 0x258);
        if (temp_r3_3 < 0xCU) {
            FIELD(arg0, u32 *, 0x258) = (u32) (temp_r3_3 + 1);
        }
        FIELD(arg0, s8 *, 0xC) = 1;
        fn_80095930(arg0);
        FIELD(arg0, s8 *, 0xC) = 0;
        break;
    case 2:
        temp_r3_4 = FIELD(arg0, s16 *, 6);
        if (temp_r3_4 >= 4) {
            temp_r4 = FIELD(arg0, s16 *, 0x2D4);
            if ((temp_r4 != 0) && (temp_r3_4 <= 5)) {
                var_r0_2 = FIELD(&lbl_804A2480, s16 *, 0x24);
                temp_r3_5 = temp_r4 * 8;
                if (var_r0_2 < temp_r3_5) {

                } else {
                    var_r0_2 = temp_r3_5;
                }
                if ((s16) FIELD(arg0, s16 *, 0x244) < (s32) (temp_r4 + var_r0_2)) {
                    fn_80096358(arg0 + 0x27C, arg0 + 0x290, FIELD(arg0, u16 *, 0x268), FIELD(arg0, u16 *, 0x26A), FIELD(arg0, s32 *, 0x208) - 1, FIELD(arg0, s32 *, 0x228), 0x10);
                    var_r0_3 = FIELD(&lbl_804A2480, s16 *, 0x20);
                    temp_r3_6 = FIELD(arg0, s16 *, 0x2D4);
                    if (var_r0_3 < temp_r3_6) {

                    } else {
                        var_r0_3 = temp_r3_6;
                    }
                    FIELD(arg0, s16 *, 0x260) = var_r0_3;
                } else {
                    goto block_45;
                }
            } else if (temp_r4 != 0) {
                FIELD(arg0, s16 *, 0x260) = temp_r4;
            } else {
                FIELD(arg0, s16 *, 0x260) = (s16) FIELD(&lbl_804A2480, s16 *, 0x22);
            }
        } else {
block_45:
            fn_8009541C(arg0, 4);
        }
        break;
    }
    return 0;
}

void fn_80095918(u8 *arg0) {
    FIELD(arg0, s16 *, 0x25C) = 0;
    FIELD(arg0, s16 *, 0x25E) = 0;
    FIELD(arg0, s16 *, 0x260) = 0;
    FIELD(arg0, s16 *, 0x262) = 0;
}

s16 fn_80095930(u8 *arg0) {
    s32 sp24;
    s32 sp20;
    s16 sp1C;
    u32 sp18;
    u32 sp14;
    s16 temp_r0_4;
    s16 temp_r0_6;
    s16 temp_r16;
    s16 var_r0;
    s16 var_r25;
    s32 temp_r0;
    s32 temp_r0_5;
    s32 temp_r0_8;
    s32 temp_r21;
    s32 temp_r4_4;
    s32 var_r0_2;
    s32 var_r0_3;
    s32 var_r16;
    s32 var_r16_2;
    s32 var_r24;
    s32 var_r27;
    s32 var_r28;
    s32 var_r3;
    s32 var_r3_3;
    s32 var_r4;
    s8 var_r16_3;
    u16 temp_r0_2;
    u16 temp_r19;
    u16 temp_r19_2;
    u16 temp_r3_3;
    u16 temp_r5;
    u16 var_r17;
    u16 var_r19;
    u32 temp_r0_3;
    u32 temp_r0_7;
    u32 temp_r16_2;
    u32 temp_r3;
    u32 temp_r3_2;
    u32 temp_r3_4;
    u32 temp_r3_5;
    u32 temp_r3_7;
    u32 temp_r3_8;
    u32 temp_r4;
    u32 temp_r4_2;
    u32 temp_r4_3;
    u32 temp_r5_2;
    u32 var_r0_4;
    u32 var_r3_2;
    u32 var_r3_4;
    u8 var_r26;
    u8 *temp_r29;
    u8 *temp_r30;
    u8 *temp_r3_6;
    u8 *var_r20;
    u8 *var_r21;

    temp_r29 = arg0 + 0x268;
    if ((s16) FIELD(arg0, s16 *, 6) < 0) {
        return -1;
    }
    if (fn_80088C18(arg0 + 0x27C, arg0 + 0x290) == 0) {
        fn_8009F018((s16) ((arg0 - ((u8*)gTcbTable)) / 1372), FIELD(arg0, s32 *, 0x2D0), 3, 0xC);
        return -6;
    }
    temp_r5 = FIELD(arg0, u16 *, 0x264);
    var_r0 = fn_80088E50(arg0 + 0x27C, arg0 + 0x290);
    if ((s32) temp_r5 < var_r0) {
        var_r0 = (s16) temp_r5;
    }
    if (var_r0 < 0) {
        return var_r0;
    }
    temp_r4 = FIELD(arg0, u32 *, 0x238);
    temp_r3 = FIELD(arg0, u32 *, 0x208);
    if ((temp_r4 == temp_r3) && ((s16) FIELD(arg0, s16 *, 0x244) >= (s32) FIELD(arg0, u16 *, 0x254))) {
        temp_r0 = FIELD(arg0, s32 *, 0x540);
        switch (temp_r0) {                          /* irregular */
        case 1:
            FIELD(arg0, s32 *, 0x23C) = (s32) temp_r5;
            break;
        case 2:
            FIELD(arg0, s32 *, 0x23C) = (s32) (temp_r5 * 2);
            break;
        case 3:
            var_r3 = temp_r5 * 2;
            if (var_r3 > 0x111C) {
                var_r0_2 = var_r3;
            } else {
                var_r0_2 = 0x111C;
            }
            var_r4 = temp_r5 * 4;
            if (var_r4 < var_r0_2) {

            } else {
                if (var_r3 > 0x111C) {

                } else {
                    var_r3 = 0x111C;
                }
                var_r4 = var_r3;
            }
            FIELD(arg0, s32 *, 0x23C) = var_r4;
            break;
        default:
            FIELD(arg0, s32 *, 0x23C) = fn_8009A4AC(arg0);
            break;
        }
    }
    temp_r30 = ((u8*)&lbl_804A2480) + 0x28;
loop_30:
    var_r24 = 0;
    temp_r3_2 = FIELD(arg0, u32 *, 0x208);
    var_r28 = 0;
    if ((u32) FIELD(arg0, u32 *, 0x2F4) != temp_r3_2) {
        var_r28 = fn_800983FC(arg0, &sp24, &sp20);
        if (var_r28 != 0) {
            var_r24 = 1;
            var_r27 = sp24 - FIELD(arg0, u32 *, 0x208);
        } else {
            var_r27 = FIELD(arg0, u32 *, 0x20C) - FIELD(arg0, u32 *, 0x208);
        }
    } else {
        var_r27 = FIELD(arg0, u32 *, 0x20C) - temp_r3_2;
    }
    var_r16 = FIELD(arg0, s32 *, 0x220);
    var_r26 = *(((u8*)&lbl_804A2480) + (FIELD(arg0, s16 *, 6) + 0x51));
    if ((u8) FIELD(arg0, u8 *, 0xC) != 0) {
        if (var_r16 == 0) {
            var_r16 = 1;
        } else {
            FIELD(arg0, s16 *, 0x25E) = 0;
            FIELD(arg0, u32 *, 0x258) = 0U;
        }
    }
    if (var_r28 == 0) {
        if (fn_8009A478(arg0) < (u32) var_r16) {
            var_r3_2 = fn_8009A478(arg0);
        } else {
            var_r3_2 = (u32) var_r16;
        }
        var_r28 = var_r3_2 - var_r27;
    }
    temp_r5_2 = FIELD(arg0, u32 *, 0x208);
    var_r3_3 = FIELD(arg0, s32 *, 0x23C) - FIELD(arg0, s32 *, 0x2F0);
    if ((u32) FIELD(arg0, u32 *, 0x2F4) == temp_r5_2) {
        var_r3_3 -= FIELD(arg0, u32 *, 0x20C) - temp_r5_2;
    }
    if (var_r3_3 < 0) {
        var_r3_3 = 0;
    }
    if (var_r28 > var_r3_3) {
        var_r28 = var_r3_3;
        var_r24 = 0;
    }
    if ((s32) (var_r27 + var_r28) < fn_8009A478(arg0)) {
        var_r26 &= 0xFFFFFFFE;
    }
    if (var_r28 < 0) {
        var_r28 = 0;
        if (var_r16 == 0) {
            FIELD(arg0, s16 *, 0x25C) = 0;
            FIELD(arg0, u32 *, 0x20C) = (u32) FIELD(arg0, u32 *, 0x208);
        }
    }
    temp_r0_2 = FIELD(arg0, u16 *, 0x264);
    if ((u32) var_r28 > temp_r0_2) {
        var_r28 = (s32) temp_r0_2;
        var_r24 = 1;
    }
    if (((FIELD(arg0, u32 *, 0x20C) + var_r28) - (FIELD(arg0, u32 *, 0x208) + fn_8009A478(arg0))) < 0) {
        var_r26 &= 0xFFFFFFFE;
    }
    temp_r21 = var_r26 & 1;
    var_r25 = fn_8009A49C(arg0);
    if (((temp_r21 == 0) || ((FIELD(arg0, u8 *, 0xB) & 0x10) && ((u32) FIELD(arg0, u32 *, 0x20C) != (u32) FIELD(arg0, u32 *, 0x208)))) && !(FIELD(arg0, u8 *, 0xB) & 1) && !(var_r26 & 6) && ((FIELD(arg0, u32 *, 0x210) - FIELD(arg0, u32 *, 0x208)) <= 0)) {
        if (var_r28 != 0) {
            if (((u32) var_r28 != (u16) FIELD(arg0, u16 *, 0x264)) && (var_r24 == 0)) {
                if ((u32) (((u8) FIELD(arg0, u8 *, 0x204) >> 7U) & 1) == 1) {
                    var_r3_4 = fn_8009A478(arg0);
                } else {
                    temp_r0_3 = FIELD(arg0, u32 *, 0x530);
                    if (fn_8009A478(arg0) < temp_r0_3) {
                        var_r3_4 = fn_8009A478(arg0);
                    } else {
                        var_r3_4 = temp_r0_3;
                    }
                }
                if (((((s32) (temp_r4 == temp_r3) == 0) && !(FIELD(arg0, u8 *, 0xB) & 4)) || ((s32) (var_r28 + var_r27) < (s32) var_r3_4)) && ((u8) FIELD(arg0, u8 *, 0xC) == 0) && ((u32) var_r28 < (u32) ((u32) FIELD(arg0, u32 *, 0x250) >> 1U)) && ((FIELD(arg0, u32 *, 0x20C) - FIELD(arg0, u32 *, 0x238)) >= 0)) {
                    goto block_79;
                }
                goto block_97;
            }
            goto block_97;
        }
block_79:
        if (var_r25 > 0) {
            var_r16_2 = var_r25 - (FIELD(arg0, s32 *, 0x234) - FIELD(arg0, s32 *, 0x228));
            if (var_r16_2 < 0) {
                var_r16_2 = -var_r16_2;
            }
            temp_r3_3 = FIELD(arg0, u16 *, 0x264);
            if (temp_r3_3 > 0x28U) {
                var_r0_3 = temp_r3_3 - 0x28;
            } else {
                var_r0_3 = 1;
            }
            if (((u32) var_r16_2 < (u32) (var_r0_3 * 2)) && ((s32) (var_r16_2 * 2) < fn_8009A468(arg0))) {
                goto block_87;
            }
            goto block_97;
        }
block_87:
        if ((fn_8009A478(arg0) != 0U) && ((s16) FIELD(arg0, s16 *, 0x25C) == 0) && ((s16) FIELD(arg0, s16 *, 0x25E) == 0)) {
            FIELD(arg0, u32 *, 0x258) = 0U;
            FIELD(arg0, s16 *, 0x25E) = (s16) (((s32) (((s16) FIELD(arg0, s16 *, 0x24C) >> 2) + FIELD(arg0, s16 *, 0x24E)) >> 1) * FIELD((((u8*)&lbl_804A2480) + (FIELD(arg0, u32 *, 0x258) * 2)), s16 *, 0x5C));
            temp_r0_4 = FIELD(arg0, s16 *, 0x25E);
            if (temp_r0_4 < 0xA) {
                FIELD(arg0, s16 *, 0x25E) = 0xA;
            } else if (temp_r0_4 > 0x78) {
                FIELD(arg0, s16 *, 0x25E) = 0x78;
            }
            temp_r3_4 = FIELD(arg0, u32 *, 0x258);
            if (temp_r3_4 < 0xCU) {
                FIELD(arg0, u32 *, 0x258) = (u32) (temp_r3_4 + 1);
            }
        }
        return 0;
    }
block_97:
    if ((temp_r21 != 0) && (FIELD(arg0, u8 *, 0xB) & 0x10)) {
        temp_r3_5 = FIELD(arg0, u32 *, 0x20C);
        if (temp_r3_5 == (u32) FIELD(arg0, u32 *, 0x238)) {
            FIELD(arg0, u32 *, 0x20C) = (u32) (temp_r3_5 - 1);
            var_r27 -= 1;
        }
    }
    var_r20 = NULL;
    FIELD(temp_r29, s32 *, 4) = (s32) (FIELD(arg0, u32 *, 0x208) + var_r27);
    var_r19 = 0;
    FIELD(temp_r29, s32 *, 8) = (s32) FIELD(arg0, s32 *, 0x228);
    if (var_r26 & 2) {
        FIELD(arg0, s32 *, 0x2EC) = 0;
        fn_80098320(arg0);
        FIELD(&lbl_804A2480, s8 *, 0x28) = 2;
        var_r20 = temp_r30;
        FIELD(temp_r30, s8 *, 1) = 4;
        var_r0_4 = FIELD(arg0, u32 *, 0x534);
        if (var_r0_4 < (u32) var_r0) {

        } else {
            var_r0_4 = (u32) var_r0;
        }
        sp1C = (s16) var_r0_4;
        fn_80074960(var_r20 + 2, &sp1C, 2);
        var_r19 = 4;
        if (FIELD(arg0, u8 *, 0x2E8) & 1) {
            FIELD(temp_r30, s8 *, 4) = 4;
            FIELD(temp_r30, s8 *, 5) = 2;
            var_r19 = 8;
            FIELD(temp_r30, s8 *, 6) = 1;
            FIELD(temp_r30, s8 *, 7) = 1;
        }
    }
    if ((FIELD(arg0, u8 *, 0x2E8) & 2) && ((u32) FIELD(arg0, u32 *, 0x2F8) != (u32) FIELD(arg0, u32 *, 0x2FC))) {
        temp_r19 = var_r19 + 1;
        *(temp_r30 + var_r19) = 1;
        temp_r19_2 = temp_r19 + 1;
        *(temp_r30 + temp_r19) = 1;
        *(temp_r30 + temp_r19_2) = 5;
        var_r20 = temp_r30;
        var_r21 = arg0;
        var_r16_3 = 2;
        var_r17 = 0;
        var_r19 = temp_r19_2 + 2;
loop_111:
        if (var_r17 < 5U) {
            temp_r4_2 = FIELD(var_r21, u32 *, 0x2F8);
            if ((temp_r4_2 != (u32) FIELD(var_r21, u32 *, 0x2FC)) && ((s32) (var_r19 + 8) <= 0x28)) {
                sp18 = temp_r4_2;
                sp14 = FIELD(var_r21, u32 *, 0x2FC);
                fn_80074960(var_r20 + var_r19, (s16 *) &sp18, 4);
                fn_80074960(var_r20 + (u16) (var_r19 + 4), (s16 *) &sp14, 4);
                var_r19 += 8;
                var_r16_3 += 8;
                var_r21 += 8;
                var_r17 += 1;
                goto loop_111;
            }
        }
        *(temp_r30 + (u16) (temp_r19_2 + 1)) = var_r16_3;
    }
loop_117:
    if ((var_r19 % 4) != 0) {
        *(var_r20 + var_r19) = 1;
        var_r19 += 1;
        goto loop_117;
    }
    temp_r0_5 = FIELD(arg0, u16 *, 0x264) - var_r19;
    if (var_r28 > temp_r0_5) {
        var_r28 = temp_r0_5;
        var_r26 &= 0xFFFFFFFE;
        var_r24 = 1;
    }
    FIELD(temp_r29, u8 *, 0xD) = var_r26;
    if (((u32) var_r25 < (u32) (fn_8009A468(arg0) >> 2U)) && ((u32) var_r25 < (u16) FIELD(arg0, u16 *, 0x264))) {
        var_r25 = 0;
    }
    temp_r0_6 = FIELD(arg0, s32 *, 0x234) - FIELD(arg0, s32 *, 0x228);
    if (var_r25 < temp_r0_6) {
        var_r25 = temp_r0_6;
    }
    temp_r0_7 = FIELD(arg0, u32 *, 0x534);
    if ((u32) var_r25 > temp_r0_7) {
        var_r25 = (s16) temp_r0_7;
    }
    FIELD(temp_r29, s16 *, 0xE) = var_r25;
    temp_r0_8 = FIELD(arg0, u32 *, 0x210) - FIELD(arg0, u32 *, 0x20C);
    if (temp_r0_8 > 0) {
        FIELD(temp_r29, s16 *, 0x12) = (s16) temp_r0_8;
        var_r26 |= 0x20;
    } else {
        FIELD(arg0, u32 *, 0x210) = (u32) FIELD(arg0, u32 *, 0x208);
    }
    if ((var_r28 != 0) && ((s32) (var_r27 + var_r28) == fn_8009A478(arg0))) {
        var_r26 |= 8;
    }
    FIELD(temp_r29, s16 *, 0x10) = 0;
    FIELD(temp_r29, u8 *, 0xD) = var_r26;
    FIELD(temp_r29, s8 *, 0xC) = (s8) ((((s32) (var_r19 + 0x14) >> 2) * 0x10) & 0xF0);
    temp_r3_6 = fn_80081C44();
    if (temp_r3_6 == NULL) {
        return -0x101;
    }
    FIELD(temp_r3_6, s32 *, 4) = 0;
    FIELD(temp_r3_6, s32 *, 8) = 0;
    if (fn_8009BB54(var_r27, var_r28, temp_r3_6, arg0) < 0) {
        FIELD(temp_r3_6, s32 *, 4) = 0;
        FIELD(temp_r3_6, s32 *, 8) = 0;
    }
    if (var_r19 != 0) {
        FIELD(temp_r3_6, s32 *, 8) = (s32) (FIELD(temp_r3_6, s32 *, 8) + var_r19);
        *(temp_r3_6 + ((FIELD(temp_r3_6, s32 *, 4) * 0xC) + 0xC)) = var_r19;
        fn_800818FC(temp_r3_6 + ((FIELD(temp_r3_6, s32 *, 4) * 0xC) + 0x10), var_r20);
        FIELD(temp_r3_6, s32 *, 4) = (s32) (FIELD(temp_r3_6, s32 *, 4) + 1);
    }
    FIELD(temp_r3_6, s32 *, 8) = (s32) (FIELD(temp_r3_6, s32 *, 8) + 0x14);
    *(temp_r3_6 + ((FIELD(temp_r3_6, s32 *, 4) * 0xC) + 0xC)) = 0x14;
    fn_800818FC(temp_r3_6 + ((FIELD(temp_r3_6, s32 *, 4) * 0xC) + 0x10), temp_r29, 0x14);
    FIELD(temp_r3_6, s32 *, 4) = (s32) (FIELD(temp_r3_6, s32 *, 4) + 1);
    FIELD(temp_r29, s16 *, 0x10) = fn_80088AB4(arg0 + 0x290, arg0 + 0x27C, 6, temp_r3_6, 1);
    if (((u8) FIELD(arg0, u8 *, 0xC) == 0) || ((s16) FIELD(arg0, s16 *, 0x25E) == 0)) {
        temp_r16_2 = FIELD(arg0, u32 *, 0x20C);
        if (var_r26 & 2) {
            FIELD(arg0, u32 *, 0x20C) = (u32) (temp_r16_2 + 1);
        }
        if (var_r26 & 1) {
            FIELD(arg0, u32 *, 0x20C) = (u32) (FIELD(arg0, u32 *, 0x20C) + 1);
            FIELD(arg0, u8 *, 0xB) = (u8) (FIELD(arg0, u8 *, 0xB) | 0x10);
        }
        if ((u32) FIELD(arg0, u32 *, 0x208) != (u32) FIELD(arg0, u32 *, 0x2F4)) {
            FIELD(arg0, s32 *, 0x2F0) = (s32) (FIELD(arg0, s32 *, 0x2F0) + var_r28);
        }
        if (var_r28 > 0) {
            temp_r3_7 = FIELD(arg0, u32 *, 0x20C);
            if (((var_r28 + (FIELD(arg0, u32 *, 0x208) + var_r27)) - temp_r3_7) > 0) {
                FIELD(arg0, u32 *, 0x20C) = (u32) (temp_r3_7 + var_r28);
            } else {
                fn_80098334(arg0, 0, 0); /* TODO: r4/r5 come from before the branch */
            }
        }
        temp_r3_8 = FIELD(arg0, u32 *, 0x20C);
        if ((temp_r3_8 - FIELD(arg0, u32 *, 0x238)) > 0) {
            FIELD(arg0, u32 *, 0x238) = temp_r3_8;
            if ((s16) FIELD(arg0, s16 *, 0x246) == 0) {
                FIELD(arg0, s16 *, 0x246) = 1;
                FIELD(arg0, u32 *, 0x248) = temp_r16_2;
            }
        }
        if (((s16) FIELD(arg0, s16 *, 0x25C) == 0) && ((u32) FIELD(arg0, u32 *, 0x20C) != (u32) FIELD(arg0, u32 *, 0x208))) {
            FIELD(arg0, s16 *, 0x25C) = (s16) FIELD(arg0, u16 *, 0x254);
            if ((s16) FIELD(arg0, s16 *, 0x25E) != 0) {
                FIELD(arg0, s16 *, 0x25E) = 0;
                FIELD(arg0, u32 *, 0x258) = 0U;
            }
        }
    } else {
        temp_r4_3 = FIELD(arg0, u32 *, 0x20C) + var_r28;
        if ((temp_r4_3 - FIELD(arg0, u32 *, 0x238)) > 0) {
            FIELD(arg0, u32 *, 0x238) = temp_r4_3;
        }
    }
    temp_r16 = fn_80088A30(temp_r3_6, arg0 + 0x27C, arg0 + 0x290, arg0 + 0x2D6, arg0 + 0x2DC, 6);
    fn_80081BF8(temp_r3_6);
    if (temp_r16 < 0) {
        return temp_r16;
    }
    if (var_r25 > 0) {
        temp_r4_4 = FIELD(arg0, s32 *, 0x228) + var_r25;
        if ((temp_r4_4 - FIELD(arg0, s32 *, 0x234)) > 0) {
            FIELD(arg0, s32 *, 0x234) = temp_r4_4;
        }
    }
    FIELD(arg0, u8 *, 0xB) = (u8) (FIELD(arg0, u8 *, 0xB) & 0xFFFFFFFE);
    FIELD(arg0, s16 *, 0x538) = 0;
    if (var_r24 != 0) {
        fn_80094B04();
        goto loop_30;
    }
    return 0;
}

s32 fn_80096358(u8 *arg0, u8 *arg1, s16 arg2, s16 arg3, s32 arg4, s32 arg5, s8 arg6) {
    s16 sp56;
    s16 sp54;
    s16 sp52;
    s8 sp51;
    s8 sp50;
    s32 sp4C;
    s32 sp48;
    s16 sp46;
    s16 sp44;
    s32 sp42;
    s32 sp40;
    s32 sp3E;
    s32 sp3D;
    s32 sp3C;
    s32 sp38;
    s32 sp34;
    s32 sp32;
    s32 sp30;
    s32 sp24;
    s32 sp20;
    u8 *temp_r3;

    fn_80074940(&sp20, 0, 0x10);
    if (fn_80088C18(arg0, arg1) == 0) {
        return -1;
    }
    sp44 = arg2;
    sp46 = arg3;
    sp48 = arg4;
    sp4C = arg5;
    sp50 = 0x50;
    sp51 = arg6;
    sp56 = 0;
    sp54 = 0;
    sp52 = 0;
    temp_r3 = fn_80081C44(0x50);
    if (temp_r3 == NULL) {
        return -0x101;
    }
    FIELD(temp_r3, s32 *, 4) = 1;
    FIELD(temp_r3, s32 *, 8) = 0x14;
    FIELD(temp_r3, s16 *, 0xC) = 0x14;
    fn_80074960(&sp30, &sp44, 2);
    fn_80074960(&sp32, &sp46, 2);
    fn_80074960(&sp34, (s16 *) &sp48, 4);
    fn_80074960(&sp38, (s16 *) &sp4C, 4);
    fn_80074960(&sp3C, (s16 *) &sp50, 1);
    fn_80074960(&sp3D, (s16 *) &sp51, 1);
    fn_80074960(&sp3E, &sp52, 2);
    fn_80074960(&sp40, &sp54, 2);
    fn_80074960(&sp42, &sp56, 2);
    fn_800818FC(temp_r3 + 0x10, &sp30);
    sp54 = fn_80088AB4(arg1, arg0, 6, temp_r3, 1);
    fn_80074960(&sp40, &sp54, 2);
    if (fn_80088A30(temp_r3, arg0, arg1, &sp24, &sp24, 6) < 0) {
        fn_80081BF8(temp_r3);
        return -1;
    }
    fn_80081BF8(temp_r3);
    return 0;
}

u8 *fn_80096544(u8 *arg0) {
    s16 temp_r3_2;
    u8 temp_r3;
    u8 *temp_r4;

    if (arg0 == NULL) {
        return NULL;
    }
    temp_r3 = FIELD(arg0, u8 *, 0xB);
    if (temp_r3 & 0x80) {
        if (!(temp_r3 & 0x20)) {
            fn_8009F018((s16) ((arg0 - ((u8*)gTcbTable)) / 1372), FIELD(arg0, s32 *, 0x2D0), 3, 3);
            FIELD(arg0, u8 *, 0xB) = (u8) (FIELD(arg0, u8 *, 0xB) | 0x20);
        }
        fn_8009A308(arg0);
        fn_8009A2B8(arg0);
        temp_r3_2 = FIELD(arg0, s16 *, 8);
        if ((u32) temp_r3_2 != -1U) {
            temp_r4 = ((u8*)&gTcbTable[temp_r3_2]);
            if ((u16) FIELD(temp_r4, u16 *, 4) == 1) {
                FIELD(temp_r4, s16 *, 0x2C6) = (s16) (FIELD(temp_r4, s16 *, 0x2C6) - 1);
            }
        }
        fn_8009F018((s16) ((arg0 - ((u8*)gTcbTable)) / 1372), FIELD(arg0, s32 *, 0x2D0), 3, 0xFF);
        FIELD(arg0, s16 *, 4) = 0;
        FIELD(&lbl_804A2480, s16 *, 6) = (s16) ((arg0 - ((u8*)gTcbTable)) / 1372);
        return NULL;
    }
    FIELD(arg0, s16 *, 6) = 0;
    FIELD(arg0, s16 *, 0x25C) = 0;
    FIELD(arg0, s16 *, 0x25E) = 0;
    FIELD(arg0, s16 *, 0x260) = 0;
    FIELD(arg0, s16 *, 0x262) = 0;
    return arg0;
}

s16 fn_800966A8(u8 *arg0) {
    s16 temp_r3;
    u16 var_r0;

    temp_r3 = fn_80088E50(arg0 + 0x27C, arg0 + 0x290);
    var_r0 = FIELD(arg0, u16 *, 0x264);
    if ((s32) var_r0 < temp_r3) {

    } else {
        var_r0 = (u16) temp_r3;
    }
    return (s16) var_r0;
}

u8 *fn_800966F8(u8 *arg0, u16 *arg1, u8 *arg2, u8 *arg3) {
    s16 temp_r3;
    s16 temp_r3_2;
    u16 temp_r0;
    u16 var_r0;
    u8 *temp_r31;

    if ((s16) FIELD(arg0, s16 *, 0x2C4) <= (s16) FIELD(arg0, s16 *, 0x2C6)) {
        return NULL;
    }
    temp_r3 = fn_80099EB8();
    if (temp_r3 < 0) {
        return NULL;
    }
    temp_r31 = ((u8*)&gTcbTable[temp_r3]);
    FIELD(temp_r31, u16 *, 0x268) = (u16) FIELD(arg0, u16 *, 0x268);
    temp_r0 = FIELD(arg0, u16 *, 0x26A);
    if (temp_r0 == 0) {
        FIELD(temp_r31, u16 *, 0x26A) = (u16) *arg1;
    } else {
        FIELD(temp_r31, u16 *, 0x26A) = temp_r0;
    }
    if (fn_80088D58(arg0 + 0x27C) != 0) {
        fn_80074960(temp_r31 + 0x27C, arg2, 0x14);
    } else {
        fn_80074960(temp_r31 + 0x27C, arg0 + 0x27C, 0x14);
    }
    fn_80074960(temp_r31 + 0x290, arg3, 0x14);
    fn_80074960(temp_r31 + 0x2D6, arg0 + 0x2D6, 3);
    fn_80074960(temp_r31 + 0x2DC, arg0 + 0x2DC, 0xC);
    temp_r3_2 = fn_80088E50(temp_r31 + 0x27C, temp_r31 + 0x290);
    var_r0 = FIELD(temp_r31, u16 *, 0x264);
    if ((s32) var_r0 < temp_r3_2) {

    } else {
        var_r0 = (u16) temp_r3_2;
    }
    if ((s16) var_r0 < 0) {
        FIELD(temp_r31, s16 *, 4) = 0;
        return NULL;
    }
    FIELD(temp_r31, s32 *, 0x530) = (s32) FIELD(arg0, s32 *, 0x530);
    FIELD(temp_r31, s32 *, 0x534) = (s32) FIELD(arg0, s32 *, 0x534);
    if (fn_8009A3E8(temp_r31) < 0) {
        FIELD(temp_r31, s16 *, 4) = 0;
        return NULL;
    }
    if (fn_8009A358(temp_r31) < 0) {
        fn_8009A308(temp_r31);
        FIELD(temp_r31, s16 *, 4) = 0;
        return NULL;
    }
    FIELD(temp_r31, s32 *, 0x2D0) = (s32) FIELD(arg0, s32 *, 0x2D0);
    FIELD(temp_r31, s16 *, 8) = (s16) ((arg0 - ((u8*)gTcbTable)) / 1372);
    FIELD(arg0, s16 *, 0x2C6) = (s16) (FIELD(arg0, s16 *, 0x2C6) + 1);
    FIELD(temp_r31, u8 *, 0x2E8) = (u8) FIELD(arg0, u8 *, 0x2E8);
    FIELD(temp_r31, s32 *, 0x53C) = (s32) FIELD(arg0, s32 *, 0x53C);
    FIELD(temp_r31, s32 *, 0x540) = (s32) FIELD(arg0, s32 *, 0x540);
    FIELD(temp_r31, u8 *, 0xB) = (u8) FIELD(arg0, u8 *, 0xB);
    FIELD(temp_r31, u16 *, 0x264) = (u16) FIELD(arg0, u16 *, 0x264);
    FIELD(temp_r31, s32 *, 0x544) = (s32) FIELD(arg0, s32 *, 0x544);
    FIELD(temp_r31, s32 *, 0x548) = (s32) FIELD(arg0, s32 *, 0x548);
    FIELD(temp_r31, s32 *, 0x54C) = (s32) FIELD(arg0, s32 *, 0x54C);
    return temp_r31;
}

s32 fn_80096910(u8 *arg0, u8 *arg1, u8 *arg2) {
    s16 sp2C;
    u8 sp28;
    TcpHdr hdr;
    s16 temp_r0_15;
    s16 temp_r0_16;
    s16 temp_r0_25;
    s16 temp_r0_2;
    s16 temp_r0_3;
    s16 temp_r0_4;
    s16 temp_r0_5;
    s16 temp_r0_9;
    s16 temp_r3_11;
    s16 temp_r3_12;
    s16 temp_r3_8;
    s16 temp_r4_12;
    s16 temp_r4_13;
    s16 temp_r4_14;
    s16 temp_r6;
    s16 var_r0_6;
    s16 var_r29;
    s16 var_r29_2;
    s32 temp_r0;
    s32 temp_r0_12;
    s32 temp_r0_14;
    s32 temp_r0_17;
    s32 temp_r0_19;
    s32 temp_r0_23;
    s32 temp_r0_6;
    u8 * temp_r22;
    s32 temp_r22_2;
    s32 temp_r22_4;
    s32 temp_r3_5;
    s32 temp_r3_9;
    s32 temp_r4_10;
    s32 temp_r4_8;
    s32 var_r0;
    s32 var_r0_2;
    s32 var_r0_3;
    s32 var_r0_7;
    s32 var_r14;
    s32 var_r20;
    s32 var_r22_3;
    s32 var_r23_2;
    s32 var_r26_2;
    s32 var_r3;
    s32 var_r3_2;
    s32 var_r3_3;
    s32 var_r3_4;
    s32 var_r4;
    s32 var_r4_2;
    s32 var_r4_3;
    u16 temp_r0_13;
    u16 temp_r0_22;
    u16 temp_r22_3;
    u16 temp_r3_2;
    u16 temp_r4;
    u16 temp_r4_11;
    u16 temp_r4_3;
    u16 temp_r4_4;
    u16 temp_r5_4;
    u16 temp_r6_2;
    u16 var_r25;
    u16 var_r4_4;
    u32 temp_r0_10;
    u32 temp_r0_11;
    u32 temp_r0_20;
    u32 temp_r0_24;
    u32 temp_r0_7;
    u32 temp_r0_8;
    u32 temp_r23;
    u32 temp_r3_10;
    u32 temp_r3_4;
    u32 temp_r3_6;
    u32 temp_r3_7;
    u32 temp_r4_2;
    u32 temp_r4_5;
    u32 temp_r4_6;
    u32 temp_r4_7;
    u32 temp_r4_9;
    u32 temp_r5;
    u32 temp_r5_2;
    u32 temp_r5_3;
    u32 temp_r7;
    u32 var_r0_4;
    u32 var_r0_5;
    u8 *var_r22;
    u32 var_r22_2;
    u32 var_r23;
    u32 var_r3_5;
    u32 var_r3_6;
    u8 *temp_r3;
    u8 temp_r0_18;
    u8 temp_r0_21;
    u8 var_r26;
    u8 * temp_r3_3;
    u8 *var_r30;
    u8 *var_r30_2;
    u8 *var_r31;

    temp_r22 = arg0 + 0x18;
    var_r14 = 0;
    var_r23 = 0U;
    var_r20 = 0;
    temp_r6 = FIELD(arg0, s16 *, 0xC);
    FIELD(arg0, u32 *, 8) = (u32) (FIELD(arg0, u32 *, 8) - temp_r6);
    FIELD(arg0, s16 *, 0xC) = 0;
    temp_r3 = (u8 *) (fn_80081840(temp_r22 + 4, temp_r6));
    fn_80074960(&hdr, temp_r3, 2);
    fn_80074960(&hdr.mDstPort, temp_r3 + 2, 2);
    fn_80074960(&hdr.mSeq, temp_r3 + 4, 4);
    fn_80074960(&hdr.mAck, temp_r3 + 8, 4);
    fn_80074960(&hdr.mOffset, temp_r3 + 0xC, 1);
    fn_80074960(&hdr.mFlags, temp_r3 + 0xD, 1);
    fn_80074960(&hdr.mWindow, temp_r3 + 0xE, 2);
    fn_80074960(&hdr.mSum, temp_r3 + 0x10, 2);
    fn_80074960(&hdr.mUrgent, temp_r3 + 0x12, 2);
    var_r26 = hdr.mFlags;
    sp2C = (s16) var_r26;
    temp_r0 = (s32) hdr.mOffset >> 2;
    if ((u32) FIELD(arg0, u32 *, 8) < 0x14U) {
        return -1;
    }
    if (fn_80088AB4(arg1, arg2, 6, arg0, 0) == 0) {
        temp_r0_2 = (u16) temp_r0 - 0x14;
        if (temp_r0_2 != 0) {
            var_r22 = (u8 *) (fn_80081840(temp_r22 + 4) + 0x14);
        } else {
            var_r22 = 0U;
        }
        if (((u16) temp_r0 >= 0x14U) && ((u16) FIELD(arg0, u32 *, 8) >= (u16) temp_r0)) {
            fn_80074960(&sp28, &hdr + 4, 4);
            fn_80074960(&hdr + 4, &sp28, 4);
            fn_80074960(&sp28, &hdr + 8, 4);
            fn_80074960(&hdr + 8, &sp28, 4);
            var_r25 = FIELD(arg0, u32 *, 8) - (u16) temp_r0;
loop_9:
            var_r30 = ((u8*)gTcbTable);
            var_r31 = NULL;
            var_r29 = 0;
loop_18:
            if (var_r29 < (s16) FIELD(&lbl_804A2480, s16 *, 4)) {
                if (((u16) FIELD(var_r30, u16 *, 4) != 0) && (temp_r0_3 = FIELD(var_r30, s16 *, 6), ((temp_r0_3 == 1) == 0)) && (temp_r0_3 != -1) && (fn_80088DC0(var_r30 + 0x27C, arg1) == 0) && ((u16) FIELD(var_r30, u16 *, 0x26A) == (u16) hdr.mSrcPort) && ((u16) FIELD(var_r30, u16 *, 0x268) == (u16) hdr.mDstPort)) {
                    var_r31 = var_r30;
                } else {
                    var_r30 += 0x55C;
                    var_r29 += 1;
                    goto loop_18;
                }
            }
            if (var_r31 == NULL) {
                var_r30_2 = ((u8*)gTcbTable);
                var_r29_2 = 0;
loop_30:
                if (var_r29_2 < (s16) FIELD(&lbl_804A2480, s16 *, 4)) {
                    if (((u16) FIELD(var_r30_2, u16 *, 4) != 0) && ((s16) FIELD(var_r30_2, s16 *, 6) == 1) && ((u16) FIELD(var_r30_2, u16 *, 0x268) == (u16) hdr.mDstPort) && ((fn_80088DC0(var_r30_2 + 0x27C, arg1) == 0) || (fn_80088D58(var_r30_2 + 0x27C) != 0)) && ((temp_r3_2 = FIELD(var_r30_2, u16 *, 0x26A), ((temp_r3_2 == (u16) hdr.mSrcPort) != 0)) || (temp_r3_2 == 0))) {
                        var_r31 = var_r30_2;
                    } else {
                        var_r30_2 += 0x55C;
                        var_r29_2 += 1;
                        goto loop_30;
                    }
                }
            }
            if (var_r31 != NULL) {
                temp_r0_4 = FIELD(var_r31, s16 *, 6);
                if ((temp_r0_4 != 0) || (!(FIELD(var_r31, u8 *, 0xB) & 0x80) && !(FIELD(var_r31, u8 *, 0xA) & 4))) {
                    if (temp_r0_4 != 1) {
                        FIELD(var_r31, s16 *, 0x244) = 0;
                        FIELD(var_r31, s16 *, 0x260) = (s16) FIELD(var_r31, s16 *, 0x2D4);
                    }
                    if ((var_r22 != 0U) && ((s16) FIELD(var_r31, s16 *, 6) != 1)) {
                        fn_80098064(var_r31, var_r22, temp_r0_2, (u8 *) &hdr);
                    }
                    FIELD(var_r31, u32 *, 0x224) = (u32) (u16) (FIELD(var_r31, u32 *, 0x234) - FIELD(var_r31, u32 *, 0x228));
                    temp_r0_5 = FIELD(var_r31, s16 *, 6);
                    switch (temp_r0_5) {            /* switch 1; irregular */
                    case 1:                         /* switch 1 */
                        if ((s16) var_r26 & 4) {
                            fn_8009F018((s16) ((var_r31 - ((u8*)gTcbTable)) / 1372), FIELD(var_r31, s32 *, 0x2D0), 3, 0xA);
                            goto block_355;
                        }
                        if (!((s16) var_r26 & 0x10)) {
                            if (((s16) var_r26 & 2) && (fn_80088CF8(arg2, 0) != 1)) {
                                temp_r3_3 = fn_800966F8(var_r31, (u16 *) &hdr, arg1, arg2);
                                if (temp_r3_3 != NULL) {
                                    if (var_r22 != 0U) {
                                        fn_80098064(temp_r3_3, var_r22, temp_r0_2, (u8 *) &hdr);
                                    }
                                    if (var_r23 != 0U) {
                                        FIELD(temp_r3_3, u32 *, 0x21C) = var_r23;
                                    } else {
                                        FIELD(temp_r3_3, u32 *, 0x21C) = (u32) FIELD(&lbl_804A2480, u32 *, 0x18);
                                    }
                                    FIELD(&lbl_804A2480, u32 *, 0x18) = (u32) (FIELD(&lbl_804A2480, u32 *, 0x18) + 0xFA00);
                                    FIELD(temp_r3_3, s32 *, 0x230) = (s32) hdr.mSeq;
                                    temp_r3_4 = FIELD(temp_r3_3, u32 *, 0x21C);
                                    FIELD(temp_r3_3, u32 *, 0x324) = temp_r3_4;
                                    FIELD(temp_r3_3, u32 *, 0x2F4) = temp_r3_4;
                                    FIELD(temp_r3_3, u32 *, 0x210) = temp_r3_4;
                                    FIELD(temp_r3_3, u32 *, 0x238) = temp_r3_4;
                                    FIELD(temp_r3_3, u32 *, 0x20C) = temp_r3_4;
                                    FIELD(temp_r3_3, u32 *, 0x208) = temp_r3_4;
                                    temp_r3_5 = FIELD(temp_r3_3, s32 *, 0x230) + 1;
                                    FIELD(temp_r3_3, s32 *, 0x228) = temp_r3_5;
                                    FIELD(temp_r3_3, s32 *, 0x234) = temp_r3_5;
                                    FIELD(temp_r3_3, u8 *, 0xB) = (u8) (FIELD(temp_r3_3, u8 *, 0xB) | 1);
                                    FIELD(temp_r3_3, s16 *, 6) = 3;
                                    FIELD(temp_r3_3, s16 *, 0x260) = 0x96;
                                    temp_r0_6 = FIELD(temp_r3_3, s32 *, 0x540);
                                    switch (temp_r0_6) { /* switch 2; irregular */
                                    case 1:         /* switch 2 */
                                        FIELD(temp_r3_3, s32 *, 0x23C) = (s32) FIELD(temp_r3_3, u16 *, 0x264);
                                        break;
                                    case 2:         /* switch 2 */
                                        FIELD(temp_r3_3, s32 *, 0x23C) = (s32) (FIELD(temp_r3_3, u16 *, 0x264) * 2);
                                        break;
                                    case 3:         /* switch 2 */
                                        temp_r4 = FIELD(temp_r3_3, u16 *, 0x264);
                                        var_r3 = temp_r4 * 2;
                                        if (var_r3 > 0x111C) {
                                            var_r0 = var_r3;
                                        } else {
                                            var_r0 = 0x111C;
                                        }
                                        var_r4 = temp_r4 * 4;
                                        if (var_r4 < var_r0) {

                                        } else {
                                            if (var_r3 > 0x111C) {

                                            } else {
                                                var_r3 = 0x111C;
                                            }
                                            var_r4 = var_r3;
                                        }
                                        FIELD(temp_r3_3, s32 *, 0x23C) = var_r4;
                                        break;
                                    default:        /* switch 2 */
                                        FIELD(temp_r3_3, s32 *, 0x23C) = fn_8009A4AC(temp_r3_3);
                                        break;
                                    }
                                    FIELD(temp_r3_3, s32 *, 0x2D0) = (s32) FIELD(var_r31, s32 *, 0x2CC);
                                    FIELD(var_r31, s32 *, 0x2CC) = 0;
                                    fn_8009EB78((s16) ((var_r31 - ((u8*)gTcbTable)) / 1372), FIELD(var_r31, s32 *, 0x2C8), (s16) ((temp_r3_3 - ((u8*)gTcbTable)) / 1372), temp_r3_3 + 0x27C, FIELD(temp_r3_3, u16 *, 0x268), FIELD(temp_r3_3, u16 *, 0x26A), (u32) ((temp_r3_3 - ((u8*)gTcbTable)) / 1372) >> 0x1FU);
                                    var_r31 = temp_r3_3;
block_114:
                                    hdr.mSeq += 1;
                                    temp_r3_6 = FIELD(var_r31, u32 *, 0x224);
                                    if (var_r25 > temp_r3_6) {
                                        var_r25 = (u16) temp_r3_6;
                                        var_r26 &= 0xFFFFFFFE;
                                    }
                                    FIELD(var_r31, s32 *, 0x214) = (s32) (hdr.mSeq - 1);
                                    FIELD(var_r31, u32 *, 0x22C) = hdr.mSeq;
block_285:
                                    if (((s16) var_r26 & 0x10) && ((temp_r5 = FIELD(var_r31, u32 *, 0x214), (((temp_r5 - hdr.mSeq) < 0) != 0)) || ((temp_r5 == hdr.mSeq) && ((temp_r5_2 = FIELD(var_r31, u32 *, 0x218), (((temp_r5_2 - (u32) hdr.mAck) < 0) != 0)) || ((temp_r5_2 == (u32) hdr.mAck) && ((u16) hdr.mWindow > (u32) FIELD(var_r31, u32 *, 0x220))))))) {
                                        FIELD(var_r31, u32 *, 0x220) = (u32) (u16) hdr.mWindow;
                                        FIELD(var_r31, u32 *, 0x214) = hdr.mSeq;
                                        FIELD(var_r31, u32 *, 0x218) = (u32) hdr.mAck;
                                        temp_r4_2 = FIELD(var_r31, u32 *, 0x220);
                                        if (temp_r4_2 > (u32) FIELD(var_r31, u32 *, 0x250)) {
                                            FIELD(var_r31, u32 *, 0x250) = temp_r4_2;
                                        }
                                        var_r14 = 1;
                                    }
                                    if (((s16) var_r26 & 0x20) && (hdr.mUrgent != 0) && !(FIELD(var_r31, u8 *, 0xB) & 8)) {
                                        if ((u32) (hdr.mUrgent + fn_8009A49C(var_r31)) > 0x10000U) {
                                            hdr.mUrgent = 0;
                                            var_r26 &= 0xFFFFFFDF;
                                        } else {
                                            temp_r0_7 = hdr.mSeq + hdr.mUrgent;
                                            if ((temp_r0_7 - FIELD(var_r31, u32 *, 0x22C)) > 0) {
                                                FIELD(var_r31, u32 *, 0x22C) = temp_r0_7;
                                            }
                                        }
                                    } else {
                                        temp_r3_7 = FIELD(var_r31, u32 *, 0x228);
                                        if (temp_r3_7 != (u32) FIELD(var_r31, u32 *, 0x22C)) {
                                            FIELD(var_r31, u32 *, 0x22C) = temp_r3_7;
                                        }
                                    }
                                    if (((var_r25 != 0) || (var_r26 & 1)) && !(FIELD(var_r31, u8 *, 0xB) & 8)) {
                                        temp_r0_8 = FIELD(var_r31, u32 *, 0x228);
                                        if ((hdr.mSeq == temp_r0_8) && (((s16) FIELD(var_r31, s16 *, 6) == 4) || (FIELD(var_r31, u8 *, 0xA) & 0xC))) {
                                            var_r26_2 = sp2C & 1;
                                            FIELD(var_r31, u32 *, 0x228) = (u32) (FIELD(var_r31, u32 *, 0x228) + var_r25);
                                            if (!(FIELD(var_r31, u8 *, 0xA) & 4)) {
                                                fn_8009A948(arg0, (u16) ((u16) temp_r0 + var_r20), var_r31);
                                            }
                                            if ((u32) FIELD(var_r31, u32 *, 0x53C) == 0U) {
                                                if ((s16) FIELD(var_r31, s16 *, 0x538) == 0) {
                                                    FIELD(var_r31, s16 *, 0x538) = (s16) (FIELD(&lbl_804A2480, s16 *, 0xA0) / 100);
                                                }
                                            } else {
                                                FIELD(var_r31, u8 *, 0xB) = (u8) (FIELD(var_r31, u8 *, 0xB) | 1);
                                            }
                                        } else {
                                            if ((hdr.mSeq - temp_r0_8) > 0) {
                                                fn_8009B058(arg0, (u16) ((u16) temp_r0 + var_r20), var_r31, &hdr);
                                            }
                                            var_r26_2 = var_r26 & 0xFFFFFFFE;
                                            FIELD(var_r31, u8 *, 0xB) = (u8) (FIELD(var_r31, u8 *, 0xB) | 1);
                                        }
                                    } else {
                                        var_r26_2 = var_r26 & 0xFFFFFFFE;
                                    }
                                    if (var_r26_2 & 1) {
                                        fn_8009F018((s16) ((var_r31 - ((u8*)gTcbTable)) / 1372), FIELD(var_r31, s32 *, 0x2D0), 3, 2);
                                        if (!(FIELD(var_r31, u8 *, 0xB) & 8)) {
                                            fn_8009A860(var_r31);
                                            FIELD(var_r31, u8 *, 0xB) = (u8) (FIELD(var_r31, u8 *, 0xB) | 1);
                                            FIELD(var_r31, u32 *, 0x228) = (u32) (FIELD(var_r31, u32 *, 0x228) + 1);
                                        }
                                        FIELD(var_r31, u8 *, 0xB) = (u8) (FIELD(var_r31, u8 *, 0xB) | 8);
                                        temp_r0_9 = FIELD(var_r31, s16 *, 6);
                                        switch (temp_r0_9) { /* switch 7; irregular */
                                        default:    /* switch 7 */
                                            FIELD(var_r31, s16 *, 6) = 5;
                                            break;
                                        case 6:     /* switch 7 */
                                            FIELD(var_r31, s16 *, 6) = 7;
                                            break;
                                        case 9:     /* switch 7 */
                                            FIELD(var_r31, s16 *, 6) = 0xA;
                                            if (fn_8009A478(var_r31) == 0U) {
                                                fn_8009A308(var_r31);
                                            }
                                            if (fn_8009A470(var_r31) == 0U) {
                                                fn_8009A2B8(var_r31);
                                            }
                                            fn_80095918(var_r31);
                                            FIELD(var_r31, s16 *, 0x262) = 0x78;
                                            break;
                                        case 10:    /* switch 7 */
                                            FIELD(var_r31, s16 *, 0x262) = 0x78;
                                            break;
                                        }
                                    }
                                    if ((var_r14 != 0) || (FIELD(var_r31, u8 *, 0xB) & 1)) {
                                        fn_80095930(var_r31);
                                    }
                                    return 0;
                                }
                            }
                            goto block_355;
                        }
                        goto block_345;
                    case 2:                         /* switch 1 */
                        temp_r22_2 = (s16) var_r26 & 0x10;
                        if (((temp_r22_2 != 0) && (((s32) hdr.mAck - FIELD(var_r31, s32 *, 0x21C)) <= 0)) || (((u32) hdr.mAck - FIELD(var_r31, u32 *, 0x238)) > 0)) {
                            fn_8009F018((s16) ((var_r31 - ((u8*)gTcbTable)) / 1372), FIELD(var_r31, s32 *, 0x2D0), 3, 0xE);
                            goto block_345;
                        }
                        if ((s16) var_r26 & 4) {
                            fn_8009F018((s16) ((var_r31 - ((u8*)gTcbTable)) / 1372), FIELD(var_r31, s32 *, 0x2D0), 3, 0xA);
                            if (temp_r22_2 != 0) {
                                fn_8009541C(var_r31, 1);
                            }
                            goto block_355;
                        }
                        if ((s16) var_r26 & 2) {
                            if (temp_r22_2 != 0) {
                                FIELD(var_r31, u32 *, 0x208) = (u32) hdr.mAck;
                                FIELD(var_r31, u32 *, 0x2F4) = (u32) hdr.mAck;
                                temp_r0_10 = FIELD(var_r31, u32 *, 0x208);
                                if ((FIELD(var_r31, u32 *, 0x20C) - temp_r0_10) < 0) {
                                    FIELD(var_r31, u32 *, 0x20C) = temp_r0_10;
                                }
                            }
                            FIELD(var_r31, s16 *, 0x25C) = 0;
                            FIELD(var_r31, u32 *, 0x230) = hdr.mSeq;
                            temp_r0_11 = FIELD(var_r31, u32 *, 0x230) + 1;
                            FIELD(var_r31, u32 *, 0x228) = temp_r0_11;
                            FIELD(var_r31, u32 *, 0x234) = temp_r0_11;
                            FIELD(var_r31, u8 *, 0xB) = (u8) (FIELD(var_r31, u8 *, 0xB) | 1);
                            if ((temp_r22_2 != 0) && ((FIELD(var_r31, u32 *, 0x208) - FIELD(var_r31, s32 *, 0x21C)) > 0)) {
                                fn_8009F018((s16) ((var_r31 - ((u8*)gTcbTable)) / 1372), FIELD(var_r31, s32 *, 0x2D0), 3, 1);
                                FIELD(var_r31, s16 *, 6) = 4;
                                FIELD(var_r31, u16 *, 0x264) = fn_800966A8(var_r31);
                                temp_r0_12 = FIELD(var_r31, s32 *, 0x540);
                                switch (temp_r0_12) { /* switch 3; irregular */
                                case 1:             /* switch 3 */
                                    FIELD(var_r31, s32 *, 0x23C) = (s32) FIELD(var_r31, u16 *, 0x264);
                                    break;
                                case 2:             /* switch 3 */
                                    FIELD(var_r31, s32 *, 0x23C) = (s32) (FIELD(var_r31, u16 *, 0x264) * 2);
                                    break;
                                case 3:             /* switch 3 */
                                    temp_r4_3 = FIELD(var_r31, u16 *, 0x264);
                                    var_r3_2 = temp_r4_3 * 2;
                                    if (var_r3_2 > 0x111C) {
                                        var_r0_2 = var_r3_2;
                                    } else {
                                        var_r0_2 = 0x111C;
                                    }
                                    var_r4_2 = temp_r4_3 * 4;
                                    if (var_r4_2 < var_r0_2) {

                                    } else {
                                        if (var_r3_2 > 0x111C) {

                                        } else {
                                            var_r3_2 = 0x111C;
                                        }
                                        var_r4_2 = var_r3_2;
                                    }
                                    FIELD(var_r31, s32 *, 0x23C) = var_r4_2;
                                    break;
                                default:            /* switch 3 */
                                    FIELD(var_r31, s32 *, 0x23C) = fn_8009A4AC(var_r31);
                                    break;
                                }
                                temp_r3_8 = FIELD(var_r31, s16 *, 0x246);
                                if (temp_r3_8 != 0) {
                                    FIELD(var_r31, s16 *, 0x24C) = (s16) (temp_r3_8 * 8);
                                    FIELD(var_r31, s16 *, 0x24E) = (s16) (FIELD(var_r31, s16 *, 0x246) * 2);
                                    FIELD(var_r31, u16 *, 0x254) = (u16) (((s16) FIELD(var_r31, s16 *, 0x24C) >> 3) + FIELD(var_r31, s16 *, 0x24E));
                                    temp_r0_13 = FIELD(var_r31, u16 *, 0x254);
                                    if (temp_r0_13 < 2U) {
                                        FIELD(var_r31, u16 *, 0x254) = 2U;
                                    } else if (temp_r0_13 > 0x80U) {
                                        FIELD(var_r31, u16 *, 0x254) = 0x80U;
                                    }
                                    FIELD(var_r31, s16 *, 0x246) = 0;
                                }
                            } else {
                                FIELD(var_r31, s16 *, 6) = 3;
                            }
                            goto block_114;
                        }
                        goto block_355;
                    default:                        /* switch 1 */
                        var_r3_3 = FIELD(var_r31, u32 *, 0x228) - (s32) hdr.mSeq;
                        if (var_r3_3 > 0) {
                            if (var_r26 & 2) {
                                hdr.mSeq = (s32) hdr.mSeq + 1;
                                var_r26 &= 0xFFFFFFFD;
                                if ((u16) hdr.mUrgent > 1U) {
                                    hdr.mUrgent = (u16) hdr.mUrgent - 1;
                                } else {
                                    var_r26 &= 0xFFFFFFDF;
                                }
                                var_r3_3 -= 1;
                            }
                            if ((var_r3_3 > (s32) var_r25) || ((var_r3_3 == (s32) var_r25) && !(var_r26 & 1))) {
                                if ((var_r26 & 1) && (var_r3_3 == (s32) (var_r25 + 1))) {
                                    var_r3_3 = (s32) var_r25;
                                    var_r26 &= 0xFFFFFFFE;
                                    FIELD(var_r31, u8 *, 0xB) = (u8) (FIELD(var_r31, u8 *, 0xB) | 1);
                                    goto block_129;
                                }
                                goto block_343;
                            }
block_129:
                            var_r20 += var_r3_3;
                            hdr.mSeq = (s32) hdr.mSeq + var_r3_3;
                            var_r25 -= (u16) var_r3_3;
                            if ((u16) hdr.mUrgent > (u16) var_r3_3) {
                                hdr.mUrgent = (u16) hdr.mUrgent - (u16) var_r3_3;
                            } else {
                                hdr.mUrgent = 0;
                                var_r26 &= 0xFFFFFFDF;
                            }
                            goto block_132;
                        }
block_132:
                        temp_r5_3 = FIELD(var_r31, u32 *, 0x228);
                        temp_r7 = FIELD(var_r31, u32 *, 0x224);
                        temp_r0_14 = (hdr.mSeq + var_r25) - (temp_r5_3 + temp_r7);
                        if (temp_r0_14 > 0) {
                            if (temp_r0_14 >= (s32) var_r25) {
                                if ((var_r26 & 2) && ((s16) FIELD(var_r31, s16 *, 6) == 0xA) && ((u32) FIELD(var_r31, u32 *, 0xD8) == 0U) && ((hdr.mSeq - temp_r5_3) > 0)) {
                                    var_r23 = temp_r5_3 + 0x1F400;
                                    fn_8009F018((s16) ((var_r31 - ((u8*)gTcbTable)) / 1372), FIELD(var_r31, s32 *, 0x2D0), 3, 4);
                                    FIELD(var_r31, u8 *, 0xB) = (u8) (FIELD(var_r31, u8 *, 0xB) | 0x80);
                                    fn_80096544(var_r31);
                                    goto loop_9;
                                }
                                if ((temp_r7 == 0U) && (hdr.mSeq == temp_r5_3)) {
                                    FIELD(var_r31, u8 *, 0xB) = (u8) (FIELD(var_r31, u8 *, 0xB) | 1);
                                    goto block_142;
                                }
                                goto block_343;
                            }
block_142:
                            var_r25 -= (u16) temp_r0_14;
                            var_r26 &= ~9;
                            goto block_143;
                        }
block_143:
                        if ((s16) var_r26 & 4) {
                            fn_8009F018((s16) ((var_r31 - ((u8*)gTcbTable)) / 1372), FIELD(var_r31, s32 *, 0x2D0), 3, 0xA);
                            temp_r0_15 = FIELD(var_r31, s16 *, 6);
                            switch (temp_r0_15) {   /* switch 4; irregular */
                            default:                /* switch 4 */
                            case 9:                 /* switch 4 */
                                FIELD(var_r31, s16 *, 6) = 0;
                                fn_8009F018((s16) ((var_r31 - ((u8*)gTcbTable)) / 1372), FIELD(var_r31, s32 *, 0x2D0), 3, 4);
                                fn_8009E410((s16) ((var_r31 - ((u8*)gTcbTable)) / 1372), FIELD(var_r31, s32 *, 0x1FC), -5);
                                fn_8009DFD8((s16) ((var_r31 - ((u8*)gTcbTable)) / 1372), FIELD(var_r31, s32 *, 0x200), -5);
                                if (fn_80096544(var_r31) != 0U) {
                                    FIELD(var_r31, s16 *, 6) = -1;
                                }
                                goto block_355;
                            case 10:                /* switch 4 */
                                fn_8009F018((s16) ((var_r31 - ((u8*)gTcbTable)) / 1372), FIELD(var_r31, s32 *, 0x2D0), 3, 4);
                                FIELD(var_r31, u8 *, 0xB) = (u8) (FIELD(var_r31, u8 *, 0xB) | 0x80);
                                fn_80096544(var_r31);
                                goto block_355;
                            }
                        } else if (!((s16) var_r26 & 2)) {
                            if ((s16) var_r26 & 0x10) {
                                temp_r0_16 = FIELD(var_r31, s16 *, 6);
                                if (temp_r0_16 != 3) {
                                    if ((temp_r0_16 >= 3) && (temp_r0_16 < 0xB)) {
                                        goto block_182;
                                    }
                                    goto block_285;
                                }
                                if (((FIELD(var_r31, u32 *, 0x208) - (s32) hdr.mAck) <= 0) && (((s32) hdr.mAck - FIELD(var_r31, u32 *, 0x238)) <= 0)) {
                                    fn_8009F018((s16) ((var_r31 - ((u8*)gTcbTable)) / 1372), FIELD(var_r31, s32 *, 0x2D0), 3, 1);
                                    FIELD(var_r31, s16 *, 6) = 4;
                                    FIELD(var_r31, u16 *, 0x264) = fn_800966A8(var_r31);
                                    temp_r0_17 = FIELD(var_r31, s32 *, 0x540);
                                    switch (temp_r0_17) { /* switch 5; irregular */
                                    case 1:         /* switch 5 */
                                        FIELD(var_r31, s32 *, 0x23C) = (s32) FIELD(var_r31, u16 *, 0x264);
                                        break;
                                    case 2:         /* switch 5 */
                                        FIELD(var_r31, s32 *, 0x23C) = (s32) (FIELD(var_r31, u16 *, 0x264) * 2);
                                        break;
                                    case 3:         /* switch 5 */
                                        temp_r4_4 = FIELD(var_r31, u16 *, 0x264);
                                        var_r3_4 = temp_r4_4 * 2;
                                        if (var_r3_4 > 0x111C) {
                                            var_r0_3 = var_r3_4;
                                        } else {
                                            var_r0_3 = 0x111C;
                                        }
                                        var_r4_3 = temp_r4_4 * 4;
                                        if (var_r4_3 < var_r0_3) {

                                        } else {
                                            if (var_r3_4 > 0x111C) {

                                            } else {
                                                var_r3_4 = 0x111C;
                                            }
                                            var_r4_3 = var_r3_4;
                                        }
                                        FIELD(var_r31, s32 *, 0x23C) = var_r4_3;
                                        break;
                                    default:        /* switch 5 */
                                        FIELD(var_r31, s32 *, 0x23C) = fn_8009A4AC(var_r31);
                                        break;
                                    }
                                    FIELD(var_r31, s32 *, 0x23C) = (s32) (FIELD(var_r31, s32 *, 0x23C) - FIELD(var_r31, u16 *, 0x264));
                                    FIELD(var_r31, s32 *, 0x214) = (s32) (hdr.mSeq - 1);
block_182:
                                    temp_r4_5 = FIELD(var_r31, u32 *, 0x208);
                                    if ((((u32) hdr.mAck - temp_r4_5) <= 0) && (temp_r4_5 == (u32) FIELD(var_r31, u32 *, 0x2F4))) {
                                        if ((var_r25 == 0) && ((u16) hdr.mWindow == (u32) FIELD(var_r31, u32 *, 0x220))) {
                                            if (((s16) FIELD(var_r31, s16 *, 0x25C) == 0) || ((u32) hdr.mAck != temp_r4_5)) {
                                                FIELD(var_r31, u8 *, 0xD) = 0U;
                                                goto block_285;
                                            }
                                            temp_r0_18 = FIELD(var_r31, u8 *, 0xD) + 1;
                                            FIELD(var_r31, u8 *, 0xD) = temp_r0_18;
                                            if (temp_r0_18 == (u8) FIELD(&lbl_804A2480, s16 *, 0x1E)) {
                                                var_r3_5 = FIELD(var_r31, u32 *, 0x220);
                                                temp_r0_19 = FIELD(var_r31, s32 *, 0x23C);
                                                temp_r23 = FIELD(var_r31, u32 *, 0x20C);
                                                if (var_r3_5 < (u32) temp_r0_19) {

                                                } else {
                                                    var_r3_5 = (u32) temp_r0_19;
                                                }
                                                temp_r4_6 = var_r3_5 >> 1U;
                                                var_r22_2 = temp_r4_6 / (u16) FIELD(var_r31, u16 *, 0x264);
                                                if (fn_80098304(var_r31) == 0) {
                                                    FIELD(var_r31, u32 *, 0x2F4) = (u32) FIELD(var_r31, u32 *, 0x20C);
                                                    FIELD(var_r31, u8 *, 0xD) = (u8) (FIELD(var_r31, u8 *, 0xD) - 1);
                                                    goto block_202;
                                                }
                                                if (var_r22_2 < 2U) {
                                                    var_r22_2 = 2;
                                                }
                                                temp_r4_7 = var_r22_2 * FIELD(var_r31, u16 *, 0x264);
                                                FIELD(var_r31, u32 *, 0x240) = temp_r4_7;
                                                FIELD(var_r31, s16 *, 0x25C) = 0;
                                                FIELD(var_r31, s16 *, 0x246) = 0;
                                                FIELD(var_r31, u32 *, 0x20C) = (u32) hdr.mAck;
                                                FIELD(var_r31, s32 *, 0x23C) = (s32) FIELD(var_r31, u16 *, 0x264);
                                                fn_80095930(var_r31);
                                                FIELD(var_r31, s32 *, 0x23C) = (s32) (FIELD(var_r31, u32 *, 0x240) + (FIELD(var_r31, u16 *, 0x264) * FIELD(var_r31, u8 *, 0xD)));
                                                if ((temp_r23 - FIELD(var_r31, u32 *, 0x20C)) > 0) {
                                                    FIELD(var_r31, u32 *, 0x20C) = temp_r23;
                                                }
                                                goto block_355;
                                            }
                                            if ((u8) FIELD(var_r31, u8 *, 0xD) > (u8) FIELD(&lbl_804A2480, s16 *, 0x1E)) {
                                                temp_r4_8 = FIELD(var_r31, s32 *, 0x23C);
                                                FIELD(var_r31, s32 *, 0x23C) = (s32) (temp_r4_8 + FIELD(var_r31, u16 *, 0x264));
                                                fn_80095930(var_r31);
                                                goto block_355;
                                            }
                                            goto block_285;
                                        }
                                        FIELD(var_r31, u8 *, 0xD) = 0U;
                                        goto block_285;
                                    }
block_202:
                                    temp_r0_20 = FIELD(var_r31, u32 *, 0x2F4);
                                    temp_r4_9 = FIELD(var_r31, u32 *, 0x208);
                                    if (((temp_r4_9 - temp_r0_20) < 0) && (((u32) hdr.mAck - temp_r0_20) < 0)) {
                                        if ((var_r25 == 0) && ((u16) hdr.mWindow <= (u32) FIELD(var_r31, u32 *, 0x220))) {
                                            if ((u32) hdr.mAck != temp_r4_9) {
                                                temp_r22_3 = (u32) hdr.mAck - temp_r4_9;
                                                fn_8009B73C(temp_r22_3, var_r31);
                                                FIELD(var_r31, u32 *, 0x220) = (u32) (FIELD(var_r31, u32 *, 0x220) - temp_r22_3);
                                                if ((u16) hdr.mWindow > (u32) FIELD(var_r31, u32 *, 0x220)) {
                                                    FIELD(var_r31, u32 *, 0x220) = (u32) (u16) hdr.mWindow;
                                                }
                                                FIELD(var_r31, u32 *, 0x208) = (u32) hdr.mAck;
                                            }
                                            temp_r0_21 = FIELD(var_r31, u8 *, 0xD) + 1;
                                            FIELD(var_r31, u8 *, 0xD) = temp_r0_21;
                                            if (temp_r0_21 == (u8) FIELD(&lbl_804A2480, s16 *, 0x1E)) {
                                                var_r0_4 = FIELD(var_r31, u32 *, 0x220);
                                                temp_r3_9 = FIELD(var_r31, s32 *, 0x23C);
                                                if (var_r0_4 < (u32) temp_r3_9) {

                                                } else {
                                                    var_r0_4 = (u32) temp_r3_9;
                                                }
                                                temp_r6_2 = FIELD(var_r31, u16 *, 0x264);
                                                var_r0_5 = (u32) (var_r0_4 >> 1U) / temp_r6_2;
                                                FIELD(var_r31, s32 *, 0x2F0) = (s32) (((FIELD(var_r31, u32 *, 0x20C) - FIELD(var_r31, u32 *, 0x208)) - (temp_r6_2 * FIELD(var_r31, u8 *, 0xD))) - temp_r6_2);
                                                if ((s32) FIELD(var_r31, s32 *, 0x2F0) < 0) {
                                                    FIELD(var_r31, s32 *, 0x2F0) = 0;
                                                }
                                                if (var_r0_5 < 2U) {
                                                    var_r0_5 = 2;
                                                }
                                                temp_r5_4 = FIELD(var_r31, u16 *, 0x264);
                                                FIELD(var_r31, u32 *, 0x240) = (u32) (var_r0_5 * temp_r5_4);
                                                FIELD(var_r31, s16 *, 0x25C) = 0;
                                                FIELD(var_r31, s16 *, 0x246) = 0;
                                                temp_r4_10 = FIELD(var_r31, s32 *, 0x2F0);
                                                FIELD(var_r31, s32 *, 0x23C) = (s32) (temp_r4_10 + FIELD(var_r31, u16 *, 0x264));
                                                fn_80095930(var_r31);
                                                FIELD(var_r31, s32 *, 0x23C) = (s32) FIELD(var_r31, u32 *, 0x240);
                                                goto block_355;
                                            }
                                            if ((u8) FIELD(var_r31, u8 *, 0xD) > (u8) FIELD(&lbl_804A2480, s16 *, 0x1E)) {
                                                temp_r4_11 = FIELD(var_r31, u16 *, 0x264);
                                                FIELD(var_r31, s32 *, 0x2F0) = (s32) (FIELD(var_r31, s32 *, 0x2F0) - temp_r4_11);
                                                fn_80095930(var_r31);
                                                goto block_355;
                                            }
                                            goto block_285;
                                        }
                                        if ((u16) hdr.mWindow > (u32) FIELD(var_r31, u32 *, 0x220)) {
                                            FIELD(var_r31, u32 *, 0x220) = (u32) (u16) hdr.mWindow;
                                        } else {
                                            FIELD(var_r31, u8 *, 0xD) = 0U;
                                        }
                                        goto block_285;
                                    }
                                    fn_80098320(var_r31);
                                    FIELD(var_r31, s32 *, 0x2F0) = 0;
                                    FIELD(var_r31, u32 *, 0x2F4) = (u32) hdr.mAck;
                                    if ((s32) FIELD(var_r31, u8 *, 0xD) > (s16) FIELD(&lbl_804A2480, s16 *, 0x1E)) {
                                        temp_r3_10 = FIELD(var_r31, u32 *, 0x240);
                                        if ((u32) FIELD(var_r31, s32 *, 0x23C) > temp_r3_10) {
                                            FIELD(var_r31, s32 *, 0x23C) = (s32) temp_r3_10;
                                        }
                                    }
                                    FIELD(var_r31, u8 *, 0xD) = 0U;
                                    if (((s32) hdr.mAck - FIELD(var_r31, u32 *, 0x238)) <= 0) {
                                        temp_r3_11 = FIELD(var_r31, s16 *, 0x246);
                                        temp_r22_4 = (s32) hdr.mAck - FIELD(var_r31, u32 *, 0x208);
                                        if ((temp_r3_11 != 0) && (((s32) hdr.mAck - FIELD(var_r31, s32 *, 0x248)) > 0)) {
                                            temp_r4_12 = FIELD(var_r31, s16 *, 0x24C);
                                            if (temp_r4_12 != 0) {
                                                var_r0_6 = (temp_r3_11 - 1) - (temp_r4_12 >> 3);
                                                temp_r4_13 = temp_r4_12 + var_r0_6;
                                                FIELD(var_r31, s16 *, 0x24C) = temp_r4_13;
                                                if (temp_r4_13 <= 0) {
                                                    FIELD(var_r31, s16 *, 0x24C) = 1;
                                                }
                                                if (var_r0_6 < 0) {
                                                    var_r0_6 = -var_r0_6;
                                                }
                                                temp_r4_14 = FIELD(var_r31, s16 *, 0x24E);
                                                temp_r3_12 = temp_r4_14 + (var_r0_6 - (temp_r4_14 >> 2));
                                                FIELD(var_r31, s16 *, 0x24E) = temp_r3_12;
                                                if (temp_r3_12 <= 0) {
                                                    FIELD(var_r31, s16 *, 0x24E) = 1;
                                                }
                                            } else {
                                                FIELD(var_r31, s16 *, 0x24C) = (s16) (temp_r3_11 * 8);
                                                FIELD(var_r31, s16 *, 0x24E) = (s16) (FIELD(var_r31, s16 *, 0x246) * 2);
                                            }
                                            FIELD(var_r31, s16 *, 0x246) = 0;
                                        }
                                        if ((temp_r22_4 > 0) && ((u32) FIELD(var_r31, u32 *, 0x258) != 0U)) {
                                            FIELD(var_r31, u32 *, 0x258) = 0U;
                                            FIELD(var_r31, u16 *, 0x254) = (u16) (((s16) FIELD(var_r31, s16 *, 0x24C) >> 3) + FIELD(var_r31, s16 *, 0x24E));
                                            temp_r0_22 = FIELD(var_r31, u16 *, 0x254);
                                            if (temp_r0_22 < 2U) {
                                                FIELD(var_r31, u16 *, 0x254) = 2U;
                                            } else if (temp_r0_22 > 0x80U) {
                                                FIELD(var_r31, u16 *, 0x254) = 0x80U;
                                            }
                                        }
                                        if ((u32) hdr.mAck == (u32) FIELD(var_r31, u32 *, 0x238)) {
                                            if ((s16) FIELD(var_r31, s16 *, 0x25C) != 0) {
                                                FIELD(var_r31, s16 *, 0x25C) = 0;
                                                FIELD(var_r31, u32 *, 0x258) = 0U;
                                            }
                                            var_r14 = 1;
                                        } else if ((s16) FIELD(var_r31, s16 *, 0x25E) == 0) {
                                            FIELD(var_r31, s16 *, 0x25C) = (s16) FIELD(var_r31, u16 *, 0x254);
                                        }
                                        if (temp_r22_4 != 0) {
                                            temp_r0_23 = FIELD(var_r31, s32 *, 0x23C);
                                            var_r4_4 = FIELD(var_r31, u16 *, 0x264);
                                            if ((u32) temp_r0_23 > (u32) FIELD(var_r31, u32 *, 0x240)) {
                                                var_r3_6 = (u32) (var_r4_4 * var_r4_4) / (u32) temp_r0_23;
                                                if (var_r3_6 > 1U) {

                                                } else {
                                                    var_r3_6 = 1;
                                                }
                                                var_r4_4 = (u16) var_r3_6;
                                            }
                                            var_r0_7 = temp_r0_23 + var_r4_4;
                                            if (var_r0_7 < 0xFFFF) {

                                            } else {
                                                var_r0_7 = 0xFFFF;
                                            }
                                            FIELD(var_r31, s32 *, 0x23C) = (s32) (u16) var_r0_7;
                                            var_r23_2 = fn_8009A478(var_r31);
                                            if (temp_r22_4 > var_r23_2) {
                                                var_r22_3 = 1;
                                            } else {
                                                var_r23_2 = temp_r22_4;
                                                var_r22_3 = 0;
                                            }
                                            fn_8009B73C((u16) var_r23_2, var_r31);
                                            FIELD(var_r31, u32 *, 0x220) = (u32) (FIELD(var_r31, u32 *, 0x220) - (u16) var_r23_2);
                                            FIELD(var_r31, u32 *, 0x208) = (u32) hdr.mAck;
                                            temp_r0_24 = FIELD(var_r31, u32 *, 0x208);
                                            if ((FIELD(var_r31, u32 *, 0x20C) - temp_r0_24) < 0) {
                                                FIELD(var_r31, u32 *, 0x20C) = temp_r0_24;
                                            }
                                            temp_r0_25 = FIELD(var_r31, s16 *, 6);
                                            switch (temp_r0_25) { /* switch 6; irregular */
                                            case 6: /* switch 6 */
                                                if (var_r22_3 != 0) {
                                                    if (FIELD(var_r31, u8 *, 0xA) & 4) {
                                                        FIELD(var_r31, s16 *, 0x262) = (s16) FIELD(&lbl_804A2480, s16 *, 0x24);
                                                    }
                                                    FIELD(var_r31, s16 *, 6) = 9;
                                                }
                                                goto block_285;
                                            case 7: /* switch 6 */
                                                if (var_r22_3 != 0) {
                                                    FIELD(var_r31, s16 *, 6) = 0xA;
                                                    if (fn_8009A478(var_r31) == 0U) {
                                                        fn_8009A308(var_r31);
                                                    }
                                                    if (fn_8009A470(var_r31) == 0U) {
                                                        fn_8009A2B8(var_r31);
                                                    }
                                                    fn_80095918(var_r31);
                                                    FIELD(var_r31, s16 *, 0x262) = 0x78;
                                                }
                                                goto block_285;
                                            case 8: /* switch 6 */
                                                if (var_r22_3 != 0) {
                                                    fn_8009F018((s16) ((var_r31 - ((u8*)gTcbTable)) / 1372), FIELD(var_r31, s32 *, 0x2D0), 3, 4);
                                                    fn_80096544(var_r31);
                                                    goto block_355;
                                                }
                                                goto block_285;
                                            case 10: /* switch 6 */
                                                FIELD(var_r31, s16 *, 0x262) = 0x78;
                                                goto block_343;
                                            }
                                        } else {
                                            goto block_285;
                                        }
                                    } else {
                                        goto block_343;
                                    }
                                } else {
                                    goto block_345;
                                }
                            } else {
                                goto block_355;
                            }
                        } else {
block_343:
                            if (!(var_r26 & 4)) {
                                FIELD(var_r31, u8 *, 0xB) = (u8) (FIELD(var_r31, u8 *, 0xB) | 1);
                                fn_80095930(var_r31);
                                return 0;
                            }
                            goto block_355;
                        }
                        break;
                    }
                } else {
                    goto block_355;
                }
            } else {
block_345:
                if (!((s16) var_r26 & 4) && (fn_80088CF8(arg2, 0) != 1)) {
                    if ((s16) var_r26 & 0x10) {
                        if (fn_80096358(arg1, arg2, (u16) hdr.mDstPort, (u16) hdr.mSrcPort, (s32) hdr.mAck, 0, 4) < 0) {
                            return -1;
                        }
                        goto block_354;
                    }
                    if ((s16) var_r26 & 2) {
                        var_r25 += 1;
                    }
                    if (fn_80096358(arg1, arg2, (u16) hdr.mDstPort, (u16) hdr.mSrcPort, 0, var_r25 + hdr.mSeq, 0x14) < 0) {
                        return -1;
                    }
block_354:
                    return 0;
                }
                goto block_355;
            }
        } else {
            goto block_355;
        }
    } else {
block_355:
        return 0;
    }
}

s32 fn_80098064(u8 *arg0, u8 *arg1, s16 arg2, u8 *arg3) {
    u16 sp1C;
    u16 sp18;
    s16 var_r27;
    s16 var_r29;
    s32 temp_r30;
    s32 temp_r3_2;
    s32 var_r26;
    u16 var_r4;
    u8 temp_r0;
    u8 temp_r3;
    u8 var_r28;
    u8 *temp_r31;
    u8 *var_r20;
    u8 *var_r23;
    u8 *var_r25;

    temp_r31 = ((u8*)&lbl_804A2480) + 0x78;
    var_r23 = arg1;
    var_r29 = 0;
loop_27:
    if (var_r29 < arg2) {
        temp_r0 = FIELD(var_r23, u8 *, 0);
        if (temp_r0 != 0) {
            if (temp_r0 == 1) {
                var_r28 = 1;
            } else {
                var_r28 = FIELD(var_r23, u8 *, 1);
                switch ((s32) temp_r0) {            /* irregular */
                case 2:
                    if ((var_r28 == 4) && (FIELD(arg3, u8 *, 0xD) & 2)) {
                        fn_80074960(&sp1C, var_r23 + 2, 2);
                        FIELD(arg0, u16 *, 0x266) = sp1C;
                    }
                    break;
                case 4:
                    if (var_r28 == 2) {
                        temp_r3 = FIELD(arg0, u8 *, 0x2E8);
                        if (temp_r3 & 1) {
                            FIELD(arg0, u8 *, 0x2E8) = (u8) (temp_r3 | 2);
                        }
                    }
                    break;
                case 5:
                    var_r26 = FIELD(arg0, s32 *, 0x208);
                    if ((((var_r28 - 2) % 8) == 0) && (var_r28 <= 0x22U) && (var_r28 >= 0xAU)) {
                        var_r20 = temp_r31;
                        var_r25 = var_r23 + 2;
                        temp_r30 = (s32) (var_r28 - 2) / 8;
                        var_r27 = 0;
loop_23:
                        if (var_r27 < temp_r30) {
                            fn_80074960(&sp18, var_r25, 4);
                            FIELD(var_r20, s32 *, 0) = (s32) sp18;
                            fn_80074960(&sp18, var_r25 + 4, 4);
                            var_r25 += 8;
                            FIELD(var_r20, s32 *, 4) = (s32) sp18;
                            temp_r3_2 = FIELD(var_r20, s32 *, 4);
                            if ((temp_r3_2 - var_r26) > 0) {
                                var_r26 = temp_r3_2;
                            }
                            var_r20 += 8;
                            var_r27 += 1;
                            goto loop_23;
                        }
                        fn_80098520(arg0, arg3, temp_r31, (s16) temp_r30);
                        if (fn_800984C0(arg0, var_r26) != 0) {
                            FIELD(arg0, s32 *, 0x328) = (s32) FIELD(arg0, s32 *, 0x208);
                        }
                    }
                    break;
                }
            }
            var_r29 += var_r28;
            var_r23 += var_r28;
            goto loop_27;
        }
    }
    var_r4 = FIELD(arg0, u16 *, 0x266);
    if ((s32) var_r4 < fn_800966A8(arg0)) {

    } else {
        var_r4 = (u16) fn_800966A8(arg0);
    }
    FIELD(arg0, u16 *, 0x264) = var_r4;
    return 0;
}

void fn_80098254(u8 *arg0, s16 arg1, s32 arg2, s32 arg3) {
    s16 temp_r8;
    s16 var_r10;
    s32 temp_r4;
    s32 temp_r7;
    u8 *temp_r4_2;
    u8 *var_r8;
    u8 *var_r9;

    if (arg1 >= 0) {
        temp_r8 = FIELD(arg0, s16 *, 0x320);
        if ((arg1 <= (s32) (temp_r8 + 1)) && (arg1 <= 0x1F)) {
            if (temp_r8 >= 0x1F) {
                FIELD(arg0, s16 *, 0x320) = 0x1E;
            }
            var_r10 = FIELD(arg0, s16 *, 0x320);
            var_r8 = arg0 + (var_r10 * 0x10);
            var_r9 = var_r8;
loop_7:
            if (var_r10 >= arg1) {
                var_r10 -= 1;
                FIELD(var_r9, s32 *, 0x340) = (s32) FIELD(var_r8, s32 *, 0x330);
                FIELD(var_r9, s32 *, 0x344) = (s32) FIELD(var_r8, s32 *, 0x334);
                temp_r7 = FIELD(var_r8, s32 *, 0x338);
                temp_r4 = FIELD(var_r8, s32 *, 0x33C);
                var_r8 -= 0x10;
                FIELD(var_r9, s32 *, 0x348) = temp_r7;
                FIELD(var_r9, s32 *, 0x34C) = temp_r4;
                var_r9 -= 0x10;
                goto loop_7;
            }
            temp_r4_2 = arg0 + (arg1 * 0x10);
            FIELD(temp_r4_2, s32 *, 0x330) = arg2;
            FIELD(temp_r4_2, s32 *, 0x334) = arg3;
            FIELD(temp_r4_2, s32 *, 0x338) = arg3;
            FIELD(temp_r4_2, s32 *, 0x33C) = (s32) FIELD(arg0, s32 *, 0x238);
            FIELD(arg0, s16 *, 0x320) = (s16) (FIELD(arg0, s16 *, 0x320) + 1);
        }
    }
}

s32 fn_80098304(u8 *arg0) {
    if ((s16) FIELD(arg0, s16 *, 0x320) == -1) {
        return 1;
    }
    return 0;
}

void fn_80098320(u8 *arg0) {
    FIELD(arg0, s16 *, 0x320) = -1;
    FIELD(arg0, s32 *, 0x328) = (s32) FIELD(arg0, s32 *, 0x324);
}

void fn_80098334(u8 *arg0, s32 arg1, s32 arg2) {
    s16 var_r9;
    s32 temp_r6;
    s32 temp_r6_2;
    u8 *temp_r4;
    u8 *var_r7;
    u8 *var_r8;

    var_r7 = arg0;
    FIELD(arg0, s32 *, 0x2EC) = (s32) (FIELD(arg0, s32 *, 0x2EC) + (arg2 - arg1));
    var_r8 = arg0;
    var_r9 = 0;
loop_12:
    if (var_r9 > (s16) FIELD(arg0, s16 *, 0x320)) {
        return;
    }
    temp_r6 = FIELD(var_r7, s32 *, 0x330);
    if ((arg1 - temp_r6) < 0) {
        if (var_r9 == 0) {
            if ((arg2 - temp_r6) <= 0) {
                if ((arg2 - FIELD(arg0, s32 *, 0x328)) >= 0) {
                    FIELD(arg0, s32 *, 0x328) = arg2;
                    FIELD(arg0, s32 *, 0x32C) = (s32) FIELD(arg0, s32 *, 0x238);
                }
            } else {
                FIELD(arg0, s32 *, 0x328) = temp_r6;
                FIELD(arg0, s32 *, 0x32C) = (s32) FIELD(arg0, s32 *, 0x238);
                goto block_11;
            }
        } else {
            if ((arg2 - temp_r6) <= 0) {
                temp_r6_2 = var_r9 * 0x10;
                temp_r4 = arg0 + temp_r6_2;
                if ((arg2 - FIELD(temp_r4, s32 *, 0x328)) >= 0) {
                    FIELD(temp_r4, s32 *, 0x328) = arg2;
                    FIELD((arg0 + temp_r6_2), s32 *, 0x32C) = (s32) FIELD(arg0, s32 *, 0x238);
                    return;
                }
                return;
            }
            FIELD(var_r8, s32 *, 0x328) = temp_r6;
            FIELD(var_r8, s32 *, 0x32C) = (s32) FIELD(arg0, s32 *, 0x238);
            goto block_11;
        }
    } else {
block_11:
        var_r7 += 0x10;
        var_r8 += 0x10;
        var_r9 += 1;
        goto loop_12;
    }
}

s32 fn_800983FC(u8 *arg0, s32 *arg1, s32 *arg2) {
    s16 temp_r9;
    s16 var_r10;
    s32 temp_r6;
    u8 *temp_r3;
    u8 *var_r7;
    u8 *var_r8;

    temp_r9 = FIELD(arg0, s16 *, 0x320);
    if (temp_r9 == -1) {
        *arg2 = 0;
        *arg1 = 0;
        return 0;
    }
    temp_r6 = FIELD(arg0, s32 *, 0x328);
    if ((temp_r6 - FIELD(arg0, s32 *, 0x330)) < 0) {
        *arg1 = temp_r6;
        *arg2 = FIELD(arg0, s32 *, 0x330);
        return *arg2 - *arg1;
    }
    var_r7 = arg0;
    var_r8 = arg0;
    var_r10 = 0;
loop_8:
    if (var_r10 >= temp_r9) {
        *arg2 = 0;
        *arg1 = 0;
        return 0;
    }
    if ((FIELD(var_r8, s32 *, 0x338) - FIELD(var_r7, s32 *, 0x340)) < 0) {
        temp_r3 = arg0 + (var_r10 * 0x10);
        *arg1 = FIELD(temp_r3, s32 *, 0x338);
        *arg2 = FIELD(temp_r3, s32 *, 0x340);
        return *arg2 - *arg1;
    }
    var_r7 += 0x10;
    var_r8 += 0x10;
    var_r10 += 1;
    goto loop_8;
}

s32 fn_800984C0(u8 *arg0, s32 arg1) {
    s16 temp_r5;
    s16 var_r6;
    u8 *var_r3;

    var_r3 = arg0;
    temp_r5 = FIELD(var_r3, s16 *, 0x320);
    if (temp_r5 == -1) {
        return 0;
    }
    if ((FIELD(var_r3, s32 *, 0x32C) - arg1) < 0) {
        return 1;
    }
    var_r6 = 0;
loop_8:
    if (var_r6 >= temp_r5) {
        return 0;
    }
    if ((FIELD(var_r3, s32 *, 0x33C) - arg1) < 0) {
        return 1;
    }
    var_r3 += 0x10;
    var_r6 += 1;
    goto loop_8;
}

void fn_80098520(u8 *arg0, u8 *arg1, u8 *arg2, s16 arg3) {
    s16 temp_r3_2;
    s16 temp_r3_3;
    s16 temp_r5_2;
    s16 temp_r6_3;
    s16 temp_r6_5;
    s16 temp_r6_7;
    s16 temp_r7_2;
    s16 temp_r7_4;
    s16 temp_r7_6;
    s16 temp_r7_8;
    s16 var_r29;
    s16 var_r30;
    s16 var_r4;
    s16 var_r9;
    s16 var_r9_2;
    s16 var_r9_3;
    u8 * temp_r4_3;
    s32 temp_r0;
    s32 temp_r10;
    s32 temp_r11;
    s32 temp_r3;
    s32 temp_r3_4;
    s32 temp_r3_5;
    s32 temp_r3_6;
    s32 temp_r3_7;
    s32 temp_r4;
    s32 temp_r5;
    s32 temp_r6;
    s32 temp_r6_2;
    s32 temp_r6_4;
    s32 temp_r6_6;
    s32 temp_r6_8;
    s32 temp_r7;
    s32 temp_r7_3;
    s32 temp_r7_5;
    s32 temp_r7_7;
    s32 temp_r7_9;
    s32 temp_r8;
    s32 temp_r8_2;
    s32 temp_r9;
    s32 temp_r9_2;
    u8 *temp_r4_2;
    u8 *temp_r4_4;
    u8 *var_r10;
    u8 *var_r10_2;
    u8 *var_r10_3;
    u8 *var_r11;
    u8 *var_r11_2;
    u8 *var_r11_3;
    u8 *var_r31;
    u8 *var_r3;
    u8 *var_r4_2;
    u8 *var_r7;
    u8 *var_r8;

    if ((FIELD(arg1, s32 *, 8) - FIELD(arg0, s32 *, 0x324)) > 0) {
loop_1:
        if ((s16) FIELD(arg0, s16 *, 0x320) >= 0) {
            temp_r4 = FIELD(arg0, s32 *, 0x328);
            temp_r7 = FIELD(arg1, s32 *, 8);
            if ((temp_r7 - temp_r4) > 0) {
                FIELD(arg0, s32 *, 0x2EC) = (s32) (FIELD(arg0, s32 *, 0x2EC) - (temp_r4 - FIELD(arg0, s32 *, 0x324)));
                FIELD(arg0, s32 *, 0x328) = (s32) FIELD(arg1, s32 *, 8);
                if ((s32) FIELD(arg0, s32 *, 0x2EC) < 0) {
                    FIELD(arg0, s32 *, 0x2EC) = 0;
                }
            } else {
                FIELD(arg0, s32 *, 0x2EC) = (s32) (FIELD(arg0, s32 *, 0x2EC) - (temp_r7 - FIELD(arg0, s32 *, 0x324)));
                if ((s32) FIELD(arg0, s32 *, 0x2EC) < 0) {
                    FIELD(arg0, s32 *, 0x2EC) = 0;
                }
            }
            temp_r3 = FIELD(arg1, s32 *, 8);
            if ((temp_r3 - FIELD(arg0, s32 *, 0x334)) >= 0) {
                FIELD(arg0, s32 *, 0x328) = (s32) FIELD(arg0, s32 *, 0x338);
                FIELD(arg0, s32 *, 0x32C) = (s32) FIELD(arg0, s32 *, 0x33C);
                FIELD(arg0, s32 *, 0x324) = (s32) FIELD(arg0, s32 *, 0x334);
                temp_r3_2 = FIELD(arg0, s16 *, 0x320);
                if ((temp_r3_2 >= 0) && (temp_r3_2 >= 0)) {
                    var_r7 = arg0;
                    var_r8 = arg0;
                    var_r4 = 0;
loop_12:
                    temp_r3_3 = FIELD(arg0, s16 *, 0x320);
                    if (var_r4 < temp_r3_3) {
                        var_r4 += 1;
                        FIELD(var_r8, s32 *, 0x330) = (s32) FIELD(var_r7, s32 *, 0x340);
                        FIELD(var_r8, s32 *, 0x334) = (s32) FIELD(var_r7, s32 *, 0x344);
                        temp_r3_4 = FIELD(var_r7, s32 *, 0x348);
                        temp_r0 = FIELD(var_r7, s32 *, 0x34C);
                        var_r7 += 0x10;
                        FIELD(var_r8, s32 *, 0x338) = temp_r3_4;
                        FIELD(var_r8, s32 *, 0x33C) = temp_r0;
                        var_r8 += 0x10;
                        goto loop_12;
                    }
                    FIELD(arg0, s16 *, 0x320) = (s16) (temp_r3_3 - 1);
                }
                goto loop_1;
            }
            if ((temp_r3 - FIELD(arg0, s32 *, 0x330)) >= 0) {
                FIELD(arg0, s16 *, 0x320) = -1;
                FIELD(arg0, s32 *, 0x328) = (s32) FIELD(arg0, s32 *, 0x324);
            }
        }
        FIELD(arg0, s32 *, 0x324) = (s32) FIELD(arg1, s32 *, 8);
    }
    var_r31 = arg2;
    var_r30 = 0;
loop_78:
    if (var_r30 < arg3) {
        temp_r5 = FIELD(var_r31, s32 *, 4);
        temp_r6 = FIELD(var_r31, s32 *, 0);
        if ((temp_r6 - temp_r5) < 0) {
            temp_r7_2 = FIELD(arg0, s16 *, 0x320);
            if (temp_r7_2 == -1) {
                FIELD(arg0, s32 *, 0x328) = (s32) FIELD(arg1, s32 *, 8);
                FIELD(arg0, s32 *, 0x32C) = (s32) FIELD(arg0, s32 *, 0x238);
                fn_80098254(arg0, 0, FIELD(var_r31, s32 *, 0), FIELD(var_r31, s32 *, 4));
            } else {
                temp_r3_5 = FIELD(arg0, s32 *, 0x324);
                if ((temp_r5 - temp_r3_5) > 0) {
                    if ((temp_r6 - temp_r3_5) <= 0) {
                        FIELD(arg0, s16 *, 0x320) = -1;
                        FIELD(arg0, s32 *, 0x328) = (s32) FIELD(arg0, s32 *, 0x324);
                    } else {
                        if ((temp_r6 - FIELD(arg0, s32 *, 0x330)) <= 0) {
                            temp_r3_6 = FIELD(arg0, s32 *, 0x328);
                            if ((temp_r6 - temp_r3_6) < 0) {
                                FIELD(arg0, s32 *, 0x2EC) = (s32) (FIELD(arg0, s32 *, 0x2EC) - (temp_r3_6 - temp_r6));
                                FIELD(arg0, s32 *, 0x328) = (s32) FIELD(var_r31, s32 *, 0);
                                if ((s32) FIELD(arg0, s32 *, 0x2EC) < 0) {
                                    FIELD(arg0, s32 *, 0x2EC) = 0;
                                }
                            }
                            fn_80098254(arg0, 0, FIELD(var_r31, s32 *, 0), FIELD(var_r31, s32 *, 4));
                            var_r29 = 0;
                            goto block_47;
                        }
                        var_r3 = arg0 + 0x10;
                        var_r4_2 = var_r3;
                        var_r29 = 1;
loop_44:
                        if (var_r29 <= temp_r7_2) {
                            temp_r8 = FIELD(var_r31, s32 *, 0);
                            if ((temp_r8 - FIELD(var_r3, s32 *, 0x330)) <= 0) {
                                temp_r9 = FIELD(var_r4_2, s32 *, 0x324);
                                if ((temp_r8 - temp_r9) < 0) {
                                    if ((FIELD(var_r31, s32 *, 4) - temp_r9) >= 0) {
                                        temp_r4_2 = arg0 + (var_r29 * 0x10);
                                        temp_r6_2 = FIELD(temp_r4_2, s32 *, 0x328);
                                        if ((temp_r5 - temp_r6_2) > 0) {
                                            FIELD(arg0, s32 *, 0x2EC) = (s32) (FIELD(arg0, s32 *, 0x2EC) - (temp_r6_2 - FIELD(temp_r4_2, s32 *, 0x324)));
                                            FIELD(temp_r4_2, s32 *, 0x324) = (s32) FIELD(var_r31, s32 *, 4);
                                            FIELD(temp_r4_2, s32 *, 0x328) = (s32) FIELD(var_r31, s32 *, 4);
                                            if ((s32) FIELD(arg0, s32 *, 0x2EC) < 0) {
                                                FIELD(arg0, s32 *, 0x2EC) = 0;
                                            }
                                        } else {
                                            FIELD(arg0, s32 *, 0x2EC) = (s32) (FIELD(arg0, s32 *, 0x2EC) - (temp_r5 - FIELD(temp_r4_2, s32 *, 0x324)));
                                            FIELD(temp_r4_2, s32 *, 0x324) = (s32) FIELD(var_r31, s32 *, 4);
                                            if ((s32) FIELD(arg0, s32 *, 0x2EC) < 0) {
                                                FIELD(arg0, s32 *, 0x2EC) = 0;
                                            }
                                        }
                                        var_r29 = var_r29 - 1;
                                    } else {
                                        goto block_43;
                                    }
                                } else {
                                    temp_r4_3 = arg0 + ((var_r29 * 0x10) + 0x328);
                                    temp_r3_7 = *temp_r4_3;
                                    if ((temp_r6 - temp_r3_7) < 0) {
                                        FIELD(arg0, s32 *, 0x2EC) = (s32) (FIELD(arg0, s32 *, 0x2EC) - (temp_r3_7 - temp_r6));
                                        *temp_r4_3 = FIELD(var_r31, s32 *, 0);
                                        if ((s32) FIELD(arg0, s32 *, 0x2EC) < 0) {
                                            FIELD(arg0, s32 *, 0x2EC) = 0;
                                        }
                                    }
                                    fn_80098254(arg0, var_r29, FIELD(var_r31, s32 *, 0), FIELD(var_r31, s32 *, 4));
                                }
                            } else {
block_43:
                                var_r3 += 0x10;
                                var_r4_2 += 0x10;
                                var_r29 += 1;
                                goto loop_44;
                            }
                        }
                        if (var_r29 == (s32) (FIELD(arg0, s16 *, 0x320) + 1)) {
                            fn_80098254(arg0, var_r29, FIELD(var_r31, s32 *, 0), FIELD(var_r31, s32 *, 4));
                        } else {
block_47:
                            temp_r5_2 = var_r29 + 1;
                            temp_r4_4 = arg0 + (var_r29 * 0x10);
                            temp_r8_2 = temp_r5_2 * 0x10;
loop_75:
                            if (temp_r5_2 <= (s16) FIELD(arg0, s16 *, 0x320)) {
                                temp_r7_3 = FIELD(temp_r4_4, s32 *, 0x334);
                                if ((temp_r7_3 - FIELD(temp_r4_4, s32 *, 0x340)) >= 0) {
                                    temp_r10 = FIELD(temp_r4_4, s32 *, 0x344);
                                    temp_r9_2 = temp_r7_3 - temp_r10;
                                    if (temp_r9_2 >= 0) {
                                        temp_r11 = FIELD(temp_r4_4, s32 *, 0x348);
                                        if ((temp_r11 - temp_r7_3) > 0) {
                                            FIELD(arg0, s32 *, 0x2EC) = (s32) (FIELD(arg0, s32 *, 0x2EC) - temp_r9_2);
                                            FIELD(temp_r4_4, s32 *, 0x338) = (s32) FIELD(temp_r4_4, s32 *, 0x348);
                                            temp_r7_4 = FIELD(arg0, s16 *, 0x320);
                                            if ((temp_r7_4 >= 0) && (temp_r5_2 >= 0) && (temp_r5_2 <= temp_r7_4)) {
                                                var_r10 = arg0 + temp_r8_2;
                                                var_r9 = temp_r5_2;
                                                var_r11 = var_r10;
loop_55:
                                                temp_r6_3 = FIELD(arg0, s16 *, 0x320);
                                                if (var_r9 < temp_r6_3) {
                                                    var_r9 += 1;
                                                    FIELD(var_r11, s32 *, 0x330) = (s32) FIELD(var_r10, s32 *, 0x340);
                                                    FIELD(var_r11, s32 *, 0x334) = (s32) FIELD(var_r10, s32 *, 0x344);
                                                    temp_r7_5 = FIELD(var_r10, s32 *, 0x348);
                                                    temp_r6_4 = FIELD(var_r10, s32 *, 0x34C);
                                                    var_r10 += 0x10;
                                                    FIELD(var_r11, s32 *, 0x338) = temp_r7_5;
                                                    FIELD(var_r11, s32 *, 0x33C) = temp_r6_4;
                                                    var_r11 += 0x10;
                                                    goto loop_55;
                                                }
                                                FIELD(arg0, s16 *, 0x320) = (s16) (temp_r6_3 - 1);
                                            }
                                            if ((s32) FIELD(arg0, s32 *, 0x2EC) < 0) {
                                                FIELD(arg0, s32 *, 0x2EC) = 0;
                                            }
                                        } else {
                                            FIELD(arg0, s32 *, 0x2EC) = (s32) (FIELD(arg0, s32 *, 0x2EC) - (temp_r11 - temp_r10));
                                            temp_r7_6 = FIELD(arg0, s16 *, 0x320);
                                            if ((temp_r7_6 >= 0) && (temp_r5_2 >= 0) && (temp_r5_2 <= temp_r7_6)) {
                                                var_r10_2 = arg0 + temp_r8_2;
                                                var_r9_2 = temp_r5_2;
                                                var_r11_2 = var_r10_2;
loop_64:
                                                temp_r6_5 = FIELD(arg0, s16 *, 0x320);
                                                if (var_r9_2 < temp_r6_5) {
                                                    var_r9_2 += 1;
                                                    FIELD(var_r11_2, s32 *, 0x330) = (s32) FIELD(var_r10_2, s32 *, 0x340);
                                                    FIELD(var_r11_2, s32 *, 0x334) = (s32) FIELD(var_r10_2, s32 *, 0x344);
                                                    temp_r7_7 = FIELD(var_r10_2, s32 *, 0x348);
                                                    temp_r6_6 = FIELD(var_r10_2, s32 *, 0x34C);
                                                    var_r10_2 += 0x10;
                                                    FIELD(var_r11_2, s32 *, 0x338) = temp_r7_7;
                                                    FIELD(var_r11_2, s32 *, 0x33C) = temp_r6_6;
                                                    var_r11_2 += 0x10;
                                                    goto loop_64;
                                                }
                                                FIELD(arg0, s16 *, 0x320) = (s16) (temp_r6_5 - 1);
                                            }
                                            if ((s32) FIELD(arg0, s32 *, 0x2EC) < 0) {
                                                FIELD(arg0, s32 *, 0x2EC) = 0;
                                            }
                                        }
                                    } else {
                                        FIELD(temp_r4_4, s32 *, 0x334) = temp_r10;
                                        FIELD(temp_r4_4, s32 *, 0x338) = (s32) FIELD(temp_r4_4, s32 *, 0x348);
                                        temp_r7_8 = FIELD(arg0, s16 *, 0x320);
                                        if ((temp_r7_8 >= 0) && (temp_r5_2 >= 0) && (temp_r5_2 <= temp_r7_8)) {
                                            var_r10_3 = arg0 + temp_r8_2;
                                            var_r9_3 = temp_r5_2;
                                            var_r11_3 = var_r10_3;
loop_73:
                                            temp_r6_7 = FIELD(arg0, s16 *, 0x320);
                                            if (var_r9_3 < temp_r6_7) {
                                                var_r9_3 += 1;
                                                FIELD(var_r11_3, s32 *, 0x330) = (s32) FIELD(var_r10_3, s32 *, 0x340);
                                                FIELD(var_r11_3, s32 *, 0x334) = (s32) FIELD(var_r10_3, s32 *, 0x344);
                                                temp_r7_9 = FIELD(var_r10_3, s32 *, 0x348);
                                                temp_r6_8 = FIELD(var_r10_3, s32 *, 0x34C);
                                                var_r10_3 += 0x10;
                                                FIELD(var_r11_3, s32 *, 0x338) = temp_r7_9;
                                                FIELD(var_r11_3, s32 *, 0x33C) = temp_r6_8;
                                                var_r11_3 += 0x10;
                                                goto loop_73;
                                            }
                                            FIELD(arg0, s16 *, 0x320) = (s16) (temp_r6_7 - 1);
                                        }
                                    }
                                    goto loop_75;
                                }
                            }
                        }
                    }
                }
            }
        }
        var_r31 += 8;
        var_r30 += 1;
        goto loop_78;
    }
}

s16 fn_80098AF4(s16 arg0) {
    s16 var_r0;

    if ((arg0 < 0) || (arg0 >= (s16) FIELD(&lbl_804A2480, s16 *, 4))) {
        var_r0 = -4;
    } else if (gTcbTable[arg0].mUsed != 1) {
        var_r0 = -4;
    } else {
        var_r0 = 0;
    }
    if (var_r0 < 0) {
        return -4;
    }
    return gTcbTable[arg0].mState;
}

s32 fn_80098B70(s16 arg0, u16 arg1) {
    s32 spC;
    s16 var_r0;
    u8 *temp_r29;

    if ((arg0 < 0) || (arg0 >= (s16) FIELD(&lbl_804A2480, s16 *, 4))) {
        var_r0 = -4;
    } else if (gTcbTable[arg0].mUsed != 1) {
        var_r0 = -4;
    } else {
        var_r0 = 0;
    }
    if (var_r0 < 0) {
        return -4;
    }
    temp_r29 = ((u8*)&gTcbTable[arg0]);
    if (arg1 & 0xFFF8) {
        return -2;
    }
    if ((s16) FIELD(temp_r29, s16 *, 6) == 1) {
        if (arg1 & 4) {
            fn_80074940(&spC, 0, 0x14);
            fn_8009EB78(arg0, FIELD(temp_r29, s32 *, 0x2C8), -0xA, &spC, 0, 0);
        }
    } else {
        if (arg1 & 1) {
            fn_80074940(temp_r29 + 0x2C, 0, 0x9C);
            fn_8009E410(arg0, FIELD(temp_r29, s32 *, 0x1FC), -0xA);
        }
        if (arg1 & 2) {
            fn_80074940(temp_r29 + 0xE4, 0, 8);
            fn_8009DFD8(arg0, FIELD(temp_r29, s32 *, 0x200), -0xA);
        }
    }
    return 0;
}

s32 fn_80098CC4(s16 arg0, s32 arg1, s32 arg2, s32 arg3) {
    s16 temp_r0;
    s16 var_r0;
    u8 *temp_r28;

    if ((arg0 < 0) || (arg0 >= (s16) FIELD(&lbl_804A2480, s16 *, 4))) {
        var_r0 = -4;
    } else if (gTcbTable[arg0].mUsed != 1) {
        var_r0 = -4;
    } else {
        var_r0 = 0;
    }
    if (var_r0 < 0) {
        return -4;
    }
    temp_r28 = ((u8*)&gTcbTable[arg0]);
    temp_r0 = FIELD(temp_r28, s16 *, 6);
    if (temp_r0 < 4) {
        if (temp_r0 != 0) {
            goto block_16;
        }
        goto block_12;
    }
    if (temp_r0 < 0xB) {
block_12:
        if ((FIELD(temp_r28, u8 *, 0xA) & 4) && (((u8) FIELD(temp_r28, u8 *, 0xCC) == 0) || (fn_8009A470(temp_r28) == 0U))) {
            return -4;
        }
        goto block_16;
    }
block_16:
    return fn_8009A4D0(temp_r28, arg1, arg2, arg3);
}

s32 fn_80098DE0(s16 arg0, u8 *arg1, u8 arg3) {
    s16 temp_r0;
    s16 var_r0;
    s32 temp_r30;
    u8 *temp_r29;

    if ((arg0 < 0) || (arg0 >= (s16) FIELD(&lbl_804A2480, s16 *, 4))) {
        var_r0 = -4;
    } else if (gTcbTable[arg0].mUsed != 1) {
        var_r0 = -4;
    } else {
        var_r0 = 0;
    }
    if (var_r0 < 0) {
        return -4;
    }
    temp_r29 = ((u8*)&gTcbTable[arg0]);
    temp_r0 = FIELD(temp_r29, s16 *, 6);
    if (temp_r0 <= 1) {
        return -4;
    }
    if (temp_r0 < 4) {
        return -4;
    }
    if ((temp_r0 > 5) && (FIELD(temp_r29, u8 *, 0xA) & 8)) {
        return -4;
    }
    fn_8009C314(arg1, temp_r29);
    if (arg3 != 0) {
        FIELD(temp_r29, s32 *, 0x210) = (s32) (FIELD(temp_r29, s32 *, 0x20C) + FIELD(arg1, s32 *, 8));
    }
    temp_r30 = fn_80095930(temp_r29);
    fn_8009B73C(0, temp_r29);
    return temp_r30;
}

s32 fn_80098F0C(s16 arg0, s16 arg1, u32 *arg2) {
    s16 var_r0;
    u32 temp_r0;
    u32 temp_r0_2;
    u32 temp_r4;
    u32 temp_r4_2;
    u8 *temp_r3;

    if ((arg0 < 0) || (arg0 >= (s16) FIELD(&lbl_804A2480, s16 *, 4))) {
        var_r0 = -4;
    } else if (gTcbTable[arg0].mUsed != 1) {
        var_r0 = -4;
    } else {
        var_r0 = 0;
    }
    if (var_r0 < 0) {
        return -4;
    }
    temp_r3 = ((u8*)&gTcbTable[arg0]);
    switch (arg1) {                                 /* irregular */
    case 0x8:
        FIELD(temp_r3, s16 *, 0x2D4) = (s16) (*arg2 * 2);
        FIELD(temp_r3, s16 *, 0x260) = (s16) FIELD(temp_r3, s16 *, 0x2D4);
        FIELD(temp_r3, s16 *, 0x244) = 0;
        return 0;
    case 0x1001:
        temp_r4 = *arg2;
        if (temp_r4 > (u32) FIELD(&lbl_804A2480, u32 *, 8)) {
            return -2;
        }
        FIELD(temp_r3, u32 *, 0x530) = temp_r4;
        /* Duplicate return node #62. Try simplifying control flow for better match */
        return 0;
    case 0x1002:
        temp_r4_2 = *arg2;
        if (temp_r4_2 > (u32) FIELD(&lbl_804A2480, u32 *, 0xC)) {
            return -2;
        }
        FIELD(temp_r3, u32 *, 0x534) = temp_r4_2;
        /* Duplicate return node #62. Try simplifying control flow for better match */
        return 0;
    case 0x2001:
        if ((u32) *arg2 != 0) {
            FIELD(temp_r3, s32 *, 0x53C) = 1;
        } else {
            FIELD(temp_r3, s32 *, 0x53C) = 0;
        }
        /* Duplicate return node #62. Try simplifying control flow for better match */
        return 0;
    case 0x2002:
        if ((u32) *arg2 != 0) {
            FIELD(temp_r3, u8 *, 0x2E8) = (u8) (FIELD(temp_r3, u8 *, 0x2E8) | 1);
        } else {
            FIELD(temp_r3, u8 *, 0x2E8) = (u8) (FIELD(temp_r3, u8 *, 0x2E8) & 0xFFFFFFFE);
        }
        /* Duplicate return node #62. Try simplifying control flow for better match */
        return 0;
    case 0x2004:
        temp_r0 = *arg2;
        if (temp_r0 > 3U) {
            return -2;
        }
        FIELD(temp_r3, u32 *, 0x540) = temp_r0;
        /* Duplicate return node #62. Try simplifying control flow for better match */
        return 0;
    case 0x2008:
        if ((u32) *arg2 != 0) {
            FIELD(temp_r3, u8 *, 0xB) = (u8) (FIELD(temp_r3, u8 *, 0xB) | 4);
        } else {
            FIELD(temp_r3, u8 *, 0xB) = (u8) (FIELD(temp_r3, u8 *, 0xB) & 0xFFFFFFFB);
        }
        /* Duplicate return node #62. Try simplifying control flow for better match */
        return 0;
    case 0x2010:
        temp_r0_2 = *arg2;
        if (((u16) temp_r0_2 < 0x28U) || ((u16) temp_r0_2 > (u16) FIELD(temp_r3, u16 *, 0x264))) {
            return -2;
        }
        FIELD(temp_r3, u16 *, 0x264) = (u16) temp_r0_2;
        /* Duplicate return node #62. Try simplifying control flow for better match */
        return 0;
    case 0x2020:
        if ((u32) *arg2 != 0) {
            FIELD(temp_r3, u8 *, 0xB) = (u8) (FIELD(temp_r3, u8 *, 0xB) | 0x40);
        } else {
            FIELD(temp_r3, u8 *, 0xB) = (u8) (FIELD(temp_r3, u8 *, 0xB) & 0xFFFFFFBF);
        }
        /* Duplicate return node #62. Try simplifying control flow for better match */
        return 0;
    case 0x2040:
        FIELD(temp_r3, u32 *, 0x544) = (u32) *arg2;
        /* Duplicate return node #62. Try simplifying control flow for better match */
        return 0;
    case 0x2080:
        FIELD(temp_r3, u32 *, 0x548) = (u32) *arg2;
        /* Duplicate return node #62. Try simplifying control flow for better match */
        return 0;
    case 0x2100:
        FIELD(temp_r3, u32 *, 0x54C) = (u32) *arg2;
        /* Duplicate return node #62. Try simplifying control flow for better match */
        return 0;
    default:
        return -2;
    }
}

s32 fn_8009919C(s16 arg0, s16 arg1, s32 *arg2) {
    s16 var_r0;
    u8 *temp_r4;

    if ((arg0 < 0) || (arg0 >= (s16) FIELD(&lbl_804A2480, s16 *, 4))) {
        var_r0 = -4;
    } else if (gTcbTable[arg0].mUsed != 1) {
        var_r0 = -4;
    } else {
        var_r0 = 0;
    }
    if (var_r0 < 0) {
        return -4;
    }
    temp_r4 = ((u8*)&gTcbTable[arg0]);
    switch (arg1) {                                 /* irregular */
    case 0x8:
        *arg2 = (s16) FIELD(temp_r4, s16 *, 0x2D4) >> 1;
        return 0;
    case 0x1001:
        *arg2 = FIELD(temp_r4, s32 *, 0x530);
        /* Duplicate return node #53. Try simplifying control flow for better match */
        return 0;
    case 0x1002:
        *arg2 = FIELD(temp_r4, s32 *, 0x534);
        /* Duplicate return node #53. Try simplifying control flow for better match */
        return 0;
    case 0x2001:
        if ((u32) FIELD(temp_r4, u32 *, 0x53C) != 0U) {
            *arg2 = 1;
        } else {
            *arg2 = 0;
        }
        /* Duplicate return node #53. Try simplifying control flow for better match */
        return 0;
    case 0x2002:
        if (FIELD(temp_r4, u8 *, 0x2E8) & 1) {
            *arg2 = 1;
        } else {
            *arg2 = 0;
        }
        /* Duplicate return node #53. Try simplifying control flow for better match */
        return 0;
    case 0x2004:
        *arg2 = FIELD(temp_r4, s32 *, 0x540);
        /* Duplicate return node #53. Try simplifying control flow for better match */
        return 0;
    case 0x2008:
        if (FIELD(temp_r4, u8 *, 0xB) & 4) {
            *arg2 = 1;
        } else {
            *arg2 = 0;
        }
        /* Duplicate return node #53. Try simplifying control flow for better match */
        return 0;
    case 0x2010:
        *arg2 = (s32) FIELD(temp_r4, u16 *, 0x264);
        /* Duplicate return node #53. Try simplifying control flow for better match */
        return 0;
    case 0x2020:
        if (FIELD(temp_r4, u8 *, 0xB) & 0x40) {
            *arg2 = 1;
        } else {
            *arg2 = 0;
        }
        /* Duplicate return node #53. Try simplifying control flow for better match */
        return 0;
    case 0x2040:
        *arg2 = FIELD(temp_r4, s32 *, 0x544);
        /* Duplicate return node #53. Try simplifying control flow for better match */
        return 0;
    case 0x2080:
        *arg2 = FIELD(temp_r4, s32 *, 0x548);
        /* Duplicate return node #53. Try simplifying control flow for better match */
        return 0;
    case 0x2100:
        *arg2 = FIELD(temp_r4, s32 *, 0x54C);
        /* Duplicate return node #53. Try simplifying control flow for better match */
        return 0;
    default:
        return -2;
    }
}

s32 fn_800993A4(s16 arg0, s16 *arg1, s16 *arg2, s32 *arg3, s32 *arg4) {
    s16 var_r0;
    u8 *temp_r29;

    if ((arg0 < 0) || (arg0 >= (s16) FIELD(&lbl_804A2480, s16 *, 4))) {
        var_r0 = -4;
    } else if (gTcbTable[arg0].mUsed != 1) {
        var_r0 = -4;
    } else {
        var_r0 = 0;
    }
    if (var_r0 < 0) {
        return -4;
    }
    temp_r29 = ((u8*)&gTcbTable[arg0]);
    if (arg1 != NULL) {
        *arg1 = FIELD(temp_r29, s16 *, 6);
    }
    if (arg2 != NULL) {
        if ((s16) FIELD(temp_r29, s16 *, 6) == 1) {
            *arg2 = FIELD(temp_r29, s16 *, 0x2C6);
        } else {
            *arg2 = 0;
        }
    }
    if (arg3 != NULL) {
        *arg3 = fn_8009A4AC(temp_r29);
    }
    if (arg4 != NULL) {
        *arg4 = fn_8009A470(temp_r29);
    }
    return 0;
}

s32 fn_800994B4(s16 arg0, s32 arg1, s32 arg2, u16 *arg3, u16 *arg4) {
    s16 var_r0;
    u8 *temp_r31;

    if ((arg0 < 0) || (arg0 >= (s16) FIELD(&lbl_804A2480, s16 *, 4))) {
        var_r0 = -4;
    } else if (gTcbTable[arg0].mUsed != 1) {
        var_r0 = -4;
    } else {
        var_r0 = 0;
    }
    if (var_r0 < 0) {
        return -4;
    }
    temp_r31 = ((u8*)&gTcbTable[arg0]);
    fn_80074960(arg1, temp_r31 + 0x290, 0x14);
    fn_80074960(arg2, temp_r31 + 0x27C, 0x14);
    *arg3 = FIELD(temp_r31, u16 *, 0x268);
    *arg4 = FIELD(temp_r31, u16 *, 0x26A);
    return 0;
}

s32 fn_800995A0(s16 arg0) {
    s16 var_r0;
    u8 *temp_r3;

    if ((arg0 < 0) || (arg0 >= (s16) FIELD(&lbl_804A2480, s16 *, 4))) {
        var_r0 = -4;
    } else if (gTcbTable[arg0].mUsed != 1) {
        var_r0 = -4;
    } else {
        var_r0 = 0;
    }
    if (var_r0 < 0) {
        return -4;
    }
    temp_r3 = ((u8*)&gTcbTable[arg0]);
    FIELD(temp_r3, s16 *, 6) = 0;
    FIELD(temp_r3, u8 *, 0xB) = (u8) (FIELD(temp_r3, u8 *, 0xB) | 0x80);
    fn_80096544(temp_r3);
    return 0;
}

s32 fn_8009964C(s16 arg0) {
    s16 temp_r0;
    s16 var_r27;
    u8 *temp_r29;
    u8 *var_r28;

    temp_r29 = ((u8*)&gTcbTable[arg0]);
    temp_r0 = FIELD(temp_r29, s16 *, 6);
    if (temp_r0 != 1) {
        if (temp_r0 < 1) {
            if (temp_r0 != -1) {
                if (temp_r0 < -1) {
                    goto block_19;
                }
                goto block_15;
            }
            FIELD(temp_r29, s16 *, 6) = 0;
            FIELD(temp_r29, u8 *, 0xB) = (u8) (FIELD(temp_r29, u8 *, 0xB) | 0x80);
            fn_80096544(temp_r29);
            return 0;
        }
        switch (temp_r0) {                          /* irregular */
        case 4:
            FIELD(temp_r29, s16 *, 6) = 6;
block_19:
            return fn_80095930(temp_r29);
        case 5:
            FIELD(temp_r29, s16 *, 6) = 8;
            goto block_19;
        }
    } else {
        var_r28 = ((u8*)gTcbTable);
        var_r27 = 0;
loop_14:
        if (var_r27 < (s16) FIELD(&lbl_804A2480, s16 *, 4)) {
            if (((u16) FIELD(var_r28, u16 *, 4) != 0) && (arg0 == (s16) FIELD(var_r28, s16 *, 8))) {
                FIELD(var_r28, u8 *, 0xB) = (u8) (FIELD(var_r28, u8 *, 0xB) | 0x80);
                fn_80096544(var_r28);
            }
            var_r28 += 0x55C;
            var_r27 += 1;
            goto loop_14;
        }
block_15:
        FIELD(temp_r29, s16 *, 6) = 0;
        fn_80096544(temp_r29);
        return 0;
    }
}

s32 fn_8009976C(s16 arg0) {
    s16 var_r0;
    u8 *temp_r4;

    if ((arg0 < 0) || (arg0 >= (s16) FIELD(&lbl_804A2480, s16 *, 4))) {
        var_r0 = -4;
    } else if (gTcbTable[arg0].mUsed != 1) {
        var_r0 = -4;
    } else {
        var_r0 = 0;
    }
    if (var_r0 < 0) {
        return -4;
    }
    temp_r4 = ((u8*)&gTcbTable[arg0]);
    FIELD(temp_r4, u8 *, 0xB) = (u8) (FIELD(temp_r4, u8 *, 0xB) | 0x80);
    FIELD(temp_r4, u8 *, 0xA) = (u8) (FIELD(temp_r4, u8 *, 0xA) | 0xC);
    return fn_8009964C(arg0);
}

void fn_80099818(s16 arg0, u8 *arg1, u8 *arg2) {
    u8 * temp_r31;

    temp_r31 = ((u8*)&gTcbTable[arg0]);
    fn_80074960(temp_r31 + 0x2D6, arg1, 3);
    fn_80074960(temp_r31 + 0x2DC, arg2, 0xC);
}

s32 fn_80099878(s16 arg0, u8 *arg1, s16 arg2, s16 arg3) {
    s16 var_r0;
    u8 *temp_r29;

    if ((arg0 < 0) || (arg0 >= (s16) FIELD(&lbl_804A2480, s16 *, 4))) {
        var_r0 = -4;
    } else if (gTcbTable[arg0].mUsed != 1) {
        var_r0 = -4;
    } else {
        var_r0 = 0;
    }
    if (var_r0 < 0) {
        return -4;
    }
    temp_r29 = ((u8*)&gTcbTable[arg0]);
    if ((s16) FIELD(temp_r29, s16 *, 6) >= 1) {
        return -4;
    }
    if (arg3 <= 0) {
        return -2;
    }
    fn_80074960(temp_r29 + 0x27C, arg1, 0x14);
    FIELD(temp_r29, s16 *, 0x26A) = arg2;
    FIELD(temp_r29, s16 *, 6) = 1;
    FIELD(temp_r29, s16 *, 0x2C4) = arg3;
    return 0;
}

s16 fn_80099968(s16 arg0, s32 arg1, s16 arg2) {
    s16 temp_r3;
    s16 temp_r3_2;
    s16 var_r0;
    s32 temp_r4;
    u8 *temp_r31;

    if ((arg0 < 0) || (arg0 >= (s16) FIELD(&lbl_804A2480, s16 *, 4))) {
        var_r0 = -4;
    } else if (gTcbTable[arg0].mUsed != 1) {
        var_r0 = -4;
    } else {
        var_r0 = 0;
    }
    if (var_r0 < 0) {
        return -4;
    }
    temp_r31 = ((u8*)&gTcbTable[arg0]);
    if (fn_80088C18(arg1, temp_r31 + 0x290) == 0) {
        fn_8009F018((s16) ((temp_r31 - ((u8*)gTcbTable)) / 1372), FIELD(temp_r31, s32 *, 0x2D0), 3, 0xC);
        return -6;
    }
    if ((fn_80088D58(temp_r31 + 0x290) != 0) && (fn_80088B20(temp_r31 + 0x290, arg1) < 0)) {
        fn_8009F018((s16) ((temp_r31 - ((u8*)gTcbTable)) / 1372), FIELD(temp_r31, s32 *, 0x2D0), 3, 0xC);
        return -6;
    }
    if ((u16) FIELD(temp_r31, u16 *, 0x268) == 0) {
        FIELD(temp_r31, u16 *, 0x268) = fn_8009A158();
    }
    fn_80074960(temp_r31 + 0x27C, arg1, 0x14);
    FIELD(temp_r31, s16 *, 0x26A) = arg2;
    if (fn_800966A8(temp_r31) < 0) {
        return -6;
    }
    temp_r3_2 = fn_8009A3E8(temp_r31);
    if (temp_r3_2 < 0) {
        return temp_r3_2;
    }
    temp_r3 = fn_8009A358(temp_r31);
    if (temp_r3 < 0) {
        fn_8009A308(temp_r31);
        return temp_r3;
    }
    FIELD(temp_r31, s32 *, 0x23C) = (s32) fn_8009A4AC(temp_r31);
    FIELD(temp_r31, s16 *, 6) = 2;
    FIELD(temp_r31, s16 *, 0x260) = 0x96;
    FIELD(temp_r31, s32 *, 0x21C) = (s32) FIELD(&lbl_804A2480, s32 *, 0x18);
    FIELD(temp_r31, s32 *, 0x324) = (s32) FIELD(&lbl_804A2480, s32 *, 0x18);
    FIELD(temp_r31, s32 *, 0x2F4) = (s32) FIELD(&lbl_804A2480, s32 *, 0x18);
    FIELD(temp_r31, s32 *, 0x210) = (s32) FIELD(&lbl_804A2480, s32 *, 0x18);
    FIELD(temp_r31, s32 *, 0x238) = (s32) FIELD(&lbl_804A2480, s32 *, 0x18);
    FIELD(temp_r31, s32 *, 0x20C) = (s32) FIELD(&lbl_804A2480, s32 *, 0x18);
    FIELD(temp_r31, s32 *, 0x208) = (s32) FIELD(&lbl_804A2480, s32 *, 0x18);
    temp_r4 = FIELD(&lbl_804A2480, s32 *, 0x18) + 0x10000;
    FIELD(&lbl_804A2480, s32 *, 0x18) = (s32) (FIELD(&lbl_804A2480, s32 *, 0x18) + 0xFA00);
    return fn_80095930(temp_r31);
}

s32 fn_80099BAC(s16 arg0) {
    s16 temp_r4;
    u8 *temp_r4_2;
    u8 *temp_r5;

    temp_r5 = ((u8*)&gTcbTable[arg0]);
    temp_r4 = FIELD(temp_r5, s16 *, 8);
    if (temp_r4 >= 0) {
        temp_r4_2 = ((u8*)&gTcbTable[temp_r4]);
        if ((u16) FIELD(temp_r4_2, u16 *, 4) == 1) {
            FIELD(temp_r4_2, s16 *, 0x2C6) = (s16) (FIELD(temp_r4_2, s16 *, 0x2C6) - 1);
        }
    }
    FIELD(temp_r5, s16 *, 8) = -1;
    return 0;
}

s32 fn_80099C00(s16 arg0, s32 arg1, s32 arg2) {
    s16 var_r0;
    s16 var_r5;
    u8 *temp_r8;
    u8 *var_r30;

    if ((arg0 < 0) || (arg0 >= (s16) FIELD(&lbl_804A2480, s16 *, 4))) {
        var_r0 = -4;
    } else if (gTcbTable[arg0].mUsed != 1) {
        var_r0 = -4;
    } else {
        var_r0 = 0;
    }
    if (var_r0 < 0) {
        return -4;
    }
    temp_r8 = ((u8*)&gTcbTable[arg0]);
    if ((s16) FIELD(temp_r8, s16 *, 6) != 1) {
        return -4;
    }
    var_r30 = ((u8*)gTcbTable);
    var_r5 = 0;
loop_15:
    if (var_r5 >= (s16) FIELD(&lbl_804A2480, s16 *, 4)) {
        FIELD(temp_r8, s32 *, 0x2C8) = arg1;
        FIELD(temp_r8, s32 *, 0x2CC) = arg2;
        return 0;
    }
    if (((u16) FIELD(var_r30, u16 *, 4) != 0) && ((s16) FIELD(var_r30, s16 *, 8) == (s32) (u16) arg0)) {
        fn_8009EB78(var_r30 + 0x27C, FIELD(var_r30, u16 *, 0x268), FIELD(var_r30, u16 *, 0x26A));
        FIELD(var_r30, s32 *, 0x2D0) = arg2;
        return 0;
    }
    var_r30 += 0x55C;
    var_r5 += 1;
    goto loop_15;
}

s32 fn_80099D1C(s16 arg0, u8 *arg1, u16 arg2) {
    s16 var_r0;
    s16 var_r26;
    u8 *temp_r30;
    u8 *var_r25;

    if ((arg0 < 0) || (arg0 >= (s16) FIELD(&lbl_804A2480, s16 *, 4))) {
        var_r0 = -4;
    } else if (gTcbTable[arg0].mUsed != 1) {
        var_r0 = -4;
    } else {
        var_r0 = 0;
    }
    if (var_r0 < 0) {
        return -4;
    }
    temp_r30 = ((u8*)&gTcbTable[arg0]);
    if ((u16) FIELD(temp_r30, u16 *, 0x268) != 0) {
        return -3;
    }
    if (fn_80088C80(arg1) < 0) {
        return -6;
    }
    if (arg2 == 0) {
        FIELD(temp_r30, u16 *, 0x268) = fn_8009A158();
        goto block_28;
    }
    var_r25 = ((u8*)gTcbTable);
    var_r26 = 0;
loop_26:
    if (var_r26 >= (s16) FIELD(&lbl_804A2480, s16 *, 4)) {
        FIELD(temp_r30, u16 *, 0x268) = arg2;
block_28:
        fn_80074960(temp_r30 + 0x290, arg1, 0x14);
        return 0;
    }
    if (((u16) FIELD(var_r25, u16 *, 4) != 0) && (var_r25 != temp_r30) && ((u16) FIELD(var_r25, u16 *, 0x268) == arg2) && ((fn_80088D58(arg1) != 0) || (fn_80088D58(var_r25 + 0x290) != 0) || (fn_80088DC0(var_r25 + 0x290, arg1) == 0))) {
        if (((s16) FIELD(var_r25, s16 *, 6) == 0xA) && (FIELD(var_r25, u8 *, 0xB) & 0x80)) {
            fn_80096544(var_r25);
            goto block_25;
        }
        return -3;
    }
block_25:
    var_r25 += 0x55C;
    var_r26 += 1;
    goto loop_26;
}

s16 fn_80099EB8(void) {
    s16 var_r29;
    s16 var_r31;
    s16 var_r7;
    u8 *temp_r3;
    u8 *var_r30;

    var_r7 = 0;
    var_r31 = 0;
    var_r30 = NULL;
    var_r29 = FIELD(&lbl_804A2480, s16 *, 6);
loop_12:
    if (var_r7 >= (s16) FIELD(&lbl_804A2480, s16 *, 4)) {
        if (var_r30 != NULL) {
            fn_80096544(var_r30);
            fn_80074940(var_r30, 0, 0x55C);
            fn_80099FE0(var_r31);
            return var_r31;
        }
        return -0x103;
    }
    var_r29 += 1;
    if ((s16) FIELD(&lbl_804A2480, s16 *, 4) <= var_r29) {
        var_r29 = 0;
    }
    temp_r3 = ((u8*)&gTcbTable[var_r29]);
    if ((u16) FIELD(temp_r3, u16 *, 4) == 0) {
        fn_80074940(NULL, 0x55C);
        fn_80099FE0(var_r29);
        return var_r29;
    }
    if (((s16) FIELD(temp_r3, s16 *, 6) == 0xA) && (FIELD(temp_r3, u8 *, 0xB) & 0x80)) {
        if (var_r30 != NULL) {
            if ((s16) FIELD(temp_r3, s16 *, 0x262) < (s16) FIELD(var_r30, s16 *, 0x262)) {
                var_r30 = temp_r3;
                var_r31 = var_r29;
            }
        } else {
            var_r30 = temp_r3;
            var_r31 = var_r29;
        }
    }
    var_r7 += 1;
    goto loop_12;
}

void fn_80099FE0(s16 arg0) {
    s16 var_r5;
    u16 temp_r0;
    u8 *temp_r31;
    u8 *var_r4;

    temp_r31 = ((u8*)&gTcbTable[arg0]);
    FIELD(temp_r31, s8 *, 0) = 0x54;
    FIELD(temp_r31, s8 *, 1) = 0x43;
    FIELD(temp_r31, s8 *, 2) = 0x42;
    FIELD(temp_r31, s8 *, 3) = (s8) arg0;
    FIELD(temp_r31, s16 *, 4) = 1;
    FIELD(temp_r31, s16 *, 6) = 0;
    FIELD(temp_r31, s16 *, 0x264) = 0x7FFF;
    FIELD(temp_r31, s16 *, 0x266) = 0x218;
    FIELD(temp_r31, s8 *, 0xB) = 0;
    FIELD(temp_r31, s8 *, 0xA) = 0;
    FIELD(temp_r31, s16 *, 0x24C) = 0;
    FIELD(temp_r31, s16 *, 0x24E) = 0x18;
    FIELD(temp_r31, u16 *, 0x254) = 0xCU;
    temp_r0 = FIELD(temp_r31, u16 *, 0x254);
    if (temp_r0 < 2U) {
        FIELD(temp_r31, u16 *, 0x254) = 2U;
    } else if (temp_r0 > 0x80U) {
        FIELD(temp_r31, u16 *, 0x254) = 0x80U;
    }
    FIELD(temp_r31, s32 *, 0x240) = 0xFFFF;
    FIELD(temp_r31, s16 *, 8) = -1;
    fn_80095918(temp_r31);
    fn_80074940(temp_r31 + 0x2D6, 0, 3);
    fn_80074940(temp_r31 + 0x2DC, 0, 0xC);
    var_r4 = temp_r31 + 0x2F8;
    var_r5 = 0;
    FIELD(temp_r31, u8 *, 0x2E8) = (u8) FIELD(&lbl_804A2480, u8 *, 0x50);
loop_6:
    if (var_r5 < 5) {
        FIELD(var_r4, s32 *, 4) = 0;
        var_r5 += 1;
        FIELD(var_r4, s32 *, 0) = 0;
        var_r4 += 8;
        goto loop_6;
    }
    FIELD(temp_r31, s16 *, 0x320) = -1;
    FIELD(temp_r31, s32 *, 0x530) = (s32) FIELD(&lbl_804A2480, s32 *, 8);
    FIELD(temp_r31, s32 *, 0x534) = (s32) FIELD(&lbl_804A2480, s32 *, 0xC);
    FIELD(temp_r31, s32 *, 0x2D0) = 0;
    FIELD(temp_r31, s32 *, 0x53C) = (s32) FIELD(&lbl_804A2480, s16 *, 0x26);
    FIELD(temp_r31, s16 *, 0x538) = 0;
    FIELD(temp_r31, s32 *, 0x540) = (s32) FIELD(&lbl_804A2480, u8 *, 0xA2);
    FIELD(temp_r31, s32 *, 0x544) = 0;
    FIELD(temp_r31, s32 *, 0x548) = 0;
    FIELD(temp_r31, s32 *, 0x54C) = 0;
}

u16 fn_8009A158(void) {
    s32 sp8;
    s16 var_r0;
    s16 var_r6;
    u8 *var_r5;

    if ((u16) FIELD(&lbl_804A2480, u16 *, 0x10) == 0) {
        fn_80073E4C(&sp8);
        FIELD(&lbl_804A2480, u16 *, 0x10) = (u16) FIELD(&lbl_804A2480, u16 *, 0x12);
        FIELD(&lbl_804A2480, u16 *, 0x10) = (u16) (FIELD(&lbl_804A2480, u16 *, 0x10) | (sp8 & 0x3FF));
    } else if ((u16) FIELD(&lbl_804A2480, u16 *, 0x10) < (u16) FIELD(&lbl_804A2480, u16 *, 0x14)) {
        FIELD(&lbl_804A2480, u16 *, 0x10) = (u16) (FIELD(&lbl_804A2480, u16 *, 0x10) + 1);
    } else {
        FIELD(&lbl_804A2480, u16 *, 0x10) = (u16) FIELD(&lbl_804A2480, u16 *, 0x12);
    }
loop_9:
    var_r6 = 0;
    var_r5 = ((u8*)gTcbTable);
loop_14:
    if (var_r6 >= (s16) FIELD(&lbl_804A2480, s16 *, 4)) {
        var_r0 = 0;
    } else if (((u16) FIELD(var_r5, u16 *, 4) == 1) && ((u16) FIELD(&lbl_804A2480, u16 *, 0x10) == (u16) FIELD(var_r5, u16 *, 0x268))) {
        var_r0 = 1;
    } else {
        var_r6 += 1;
        var_r5 += 0x55C;
        goto loop_14;
    }
    if (var_r0 != 0) {
        if ((u16) FIELD(&lbl_804A2480, u16 *, 0x10) < (u16) FIELD(&lbl_804A2480, u16 *, 0x14)) {
            FIELD(&lbl_804A2480, u16 *, 0x10) = (u16) (FIELD(&lbl_804A2480, u16 *, 0x10) + 1);
        } else {
            FIELD(&lbl_804A2480, u16 *, 0x10) = (u16) FIELD(&lbl_804A2480, u16 *, 0x12);
        }
        goto loop_9;
    }
}

s32 fn_8009A268(s16 arg0) {
    if ((arg0 < 0) || (arg0 >= (s16) FIELD(&lbl_804A2480, s16 *, 4))) {
        return -4;
    }
    if (gTcbTable[arg0].mUsed != 1) {
        return -4;
    }
    return 0;
}

s32 fn_8009A2B8(u8 *arg0) {
    if ((u8) FIELD(arg0, u8 *, 0xCC) == 0) {
        return -1;
    }
    fn_80090698(arg0 + 0xD0);
    FIELD(arg0, u8 *, 0xCC) = 0U;
    return 0;
}

s32 fn_8009A308(u8 *arg0) {
    if ((u8) FIELD(arg0, u8 *, 0x14) == 0) {
        return -1;
    }
    fn_80090698(arg0 + 0x18);
    FIELD(arg0, u8 *, 0x14) = 0U;
    return 0;
}

s32 fn_8009A358(u8 *arg0) {
    s32 spC;

    if ((u8) FIELD(arg0, u8 *, 0xCC) == 0) {
        if (fn_80090850(&spC, FIELD(arg0, s32 *, 0x534), 1) < 0) {
            return -0x102;
        }
        fn_800818DC(arg0 + 0xD0, spC);
        fn_800818FC(arg0 + 0xC8, spC);
        goto block_4;
    }
block_4:
    FIELD(arg0, s32 *, 0xD8) = 0;
    FIELD(arg0, s32 *, 0xDC) = 0;
    FIELD(arg0, s32 *, 0xE0) = 0;
    FIELD(arg0, s32 *, 0xF4) = 0;
    FIELD(arg0, s16 *, 0xF8) = -1;
    FIELD(arg0, s16 *, 0xFA) = -1;
    return 0;
}

s32 fn_8009A3E8(u8 *arg0) {
    s32 spC;

    if ((u8) FIELD(arg0, u8 *, 0x14) == 0) {
        if (fn_80090850(&spC, FIELD(arg0, s32 *, 0x530), 1) < 0) {
            return -0x102;
        }
        fn_800818DC(arg0 + 0x18, spC);
        fn_800818FC(arg0 + 0x10, spC);
        goto block_4;
    }
block_4:
    FIELD(arg0, s32 *, 0x20) = 0;
    FIELD(arg0, s32 *, 0x24) = 0;
    FIELD(arg0, s32 *, 0x28) = 0;
    return 0;
}

s32 fn_8009A468(u8 *arg0) {
    return FIELD(arg0, s32 *, 0x534);
}

s32 fn_8009A470(u8 *arg0) {
    return FIELD(arg0, s32 *, 0xD8);
}

s32 fn_8009A478(u8 *arg0) {
    if (((u8) FIELD(arg0, u8 *, 0x204) >> 7U) & 1) {
        return FIELD(arg0, s32 *, 0x34);
    }
    return FIELD(arg0, s32 *, 0x20) + FIELD(arg0, s32 *, 0x34);
}

s32 fn_8009A49C(u8 *arg0) {
    return FIELD(arg0, s32 *, 0x534) - FIELD(arg0, s32 *, 0xD8);
}

s32 fn_8009A4AC(u8 *arg0) {
    if (((u8) FIELD(arg0, u8 *, 0x204) >> 7U) & 1) {
        return FIELD(arg0, s32 *, 0x530);
    }
    return FIELD(arg0, s32 *, 0x530) - FIELD(arg0, s32 *, 0x20);
}
