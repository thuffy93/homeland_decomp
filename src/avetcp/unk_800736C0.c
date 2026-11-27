/* AVE-TCP: unk_800736C0 (m2c draft; see docs/avetcp.md). Names are placeholders.
 * NONMATCHING: m2c draft. */
#include "avetcp/avetcp.h"

/* still largely m2c output: fields are reached by offset */
#define FIELD(expr, type_ptr, offset) (*(type_ptr)((s8*)(expr) + (offset)))

extern s16 lbl_804D6AE0;
extern s32 lbl_804D6AD8;
extern u16 lbl_804D8B38;
extern u16 lbl_804D8B40;
extern u32 lbl_804D8D00;
extern u32 lbl_804D8D20;
extern u8 * lbl_804D8B3C;
extern u8 * lbl_804D8B44;
extern u8 * lbl_804D8CF8;
extern u8 * lbl_804D8CFC;
extern u8 * lbl_804D8D1C;
extern u8 fn_80074D74[];
extern u8 fn_80074F00[];
extern u8 fn_800750C0[];
extern u8 fn_8007520C[];
extern u8 fn_80075638[];
extern u8 lbl_80175F68[];
extern u8 lbl_8049F250[];
extern u8 lbl_8049FE50[];
extern u8 lbl_8049FF50[];
extern u8 lbl_804A06A0[];
extern u8 lbl_804D9F08[];

s32 OSCancelAlarm();
s32 OSCancelThread();
s32 OSCreateAlarm();
s32 OSCreateThread();
s32 OSDisableInterrupts();
s32 OSGetCurrentThread();
s32 OSGetTick();
s32 OSGetTime();
s32 OSInitMessageQueue();
s32 OSInitMutex();
s32 OSIsThreadTerminated();
s32 OSLockMutex();
s32 OSReceiveMessage();
s32 OSRestoreInterrupts();
s32 OSResumeThread();
s32 OSSendMessage();
s32 OSSetAlarm();
s32 OSSuspendThread();
s32 OSUnlockMutex();
s32 OSYieldThread();
u64 __div2i();
s32 fn_8007614C();
s32 fn_800781F4();
s32 fn_8007FC38();
s32 fn_800A1C18();
s16 fn_800A1C1C();
s32 fn_800A4730();
s16 fn_800A4738();
s32 fn_800A589C();
s16 fn_800A58C0();
s32 islower();
s32 memcmp(const void* a, const void* b, u32 n);
void* memcpy(void* dst, const void* src, u32 n);
s32 memmove();
void* memset(void* dst, s32 c, u32 n);
s32 strcat();
s32 strcmp();
s32 strcpy();
s32 strlen();
s32 strncmp();
s32 toupper();

u8 *fn_800736C0(u8 *arg0, u8 *arg1, u8 *arg2);
s32 fn_80073840(u8 *arg0);
void fn_800738A0(u32 arg0);
s32 fn_800738D8(s32 arg0);
s32 fn_80073924(void);
s32 fn_800739C0(void);
void fn_80073DB4(u8 *arg0);
void fn_80073DF8(u8 *arg0);
void fn_80073E4C(u8 *arg0);
void fn_80073E7C(u32 arg0, s32 arg1, s32 arg2);
void fn_80073F28(u32 arg0);
void fn_80074084(u32 arg0);
s32 fn_800740D4(u8 *arg0);
void fn_80074188(void);
void fn_800741A8(void);
void fn_800741C8(u32 arg0);
s32 fn_80074290(u8 *arg0);
void fn_8007439C(u8 *arg0);
void fn_800743CC(s32 arg0);
void fn_800744C0(u8 *arg0);
void fn_80074508(void);
void fn_80074528(void);
void fn_80074548(void);
void fn_8007456C(s32 arg0);
void fn_800745A8(void);
void fn_800745C8(u32 arg0);
s32 fn_80074614(s32 arg0, u8 *arg1);
s32 fn_800746F8(void);
void fn_80074774(void);
s32 fn_80074794(u8 *arg0, u8 *arg1, u32 arg2);
void fn_80074880(void);
void fn_800748A0(void);
void fn_800748C0(void);
void fn_800748E0(void);
void fn_80074900(void);
s32 fn_80074920(const void* a, const void* b, u32 n);
void fn_80074940(void* dst, s32 c, u32 n);
s32 fn_80074980(u8 *arg0);
void fn_80074A08(u8 *arg0);
s32 fn_80074BAC(u8 *arg1);
s32 fn_80074BD8(u8 *arg0, s32 arg1);
void fn_80074C90(void);
void fn_80074C94(u8 *arg0);
void fn_80074CA4(u8 *arg0);
void fn_80074CDC(void);
void fn_80074CE0(s32 arg0);
void fn_80074D04(u8 *arg0);

u8 *fn_800736C0(u8 *arg0, u8 *arg1, u8 *arg2) {
    u16 var_ctr;
    u16 var_ctr_2;
    u32 temp_r0;
    u32 temp_r0_2;
    u8 *temp_r7;
    u8 *var_r4;
    u8 *var_r6;
    u8 *var_r7;
    u8 *var_r7_2;

    lbl_804D8B40 = 2;
    lbl_804D8B38 = (FIELD(arg0, u16 *, 6) * 2) & 0xFFFE;
    if ((s16) FIELD(arg0, s16 *, 0) != 0) {
        lbl_804D8B40 += 1;
    }
    if ((s16) FIELD(arg0, s16 *, 2) != 0) {
        lbl_804D8B40 += 2;
    }
    lbl_804D8B3C = arg1;
    var_r7_2 = arg1 + (lbl_804D8B38 * 0xC);
    if (var_r7_2 > arg2) {
        return NULL;
    }
    var_ctr = lbl_804D8B38;
    var_r6 = lbl_804D8B3C;
    if ((s32) lbl_804D8B38 > 0) {
loop_7:
        FIELD(var_r6, s32 *, 0) = 0;
        FIELD(var_r6, s32 *, 4) = (s32) FIELD(arg0, s32 *, 8);
        FIELD(var_r6, u8 **, 8) = var_r7_2;
        var_r7_2 += FIELD(arg0, s32 *, 8);
        if (var_r7_2 > arg2) {
            return NULL;
        }
        var_r6 += 0xC;
        var_ctr -= 1;
        if (var_ctr == 0) {
            goto block_10;
        }
        goto loop_7;
    }
block_10:
    lbl_804D8B44 = var_r7_2;
    var_r7 = var_r7_2 + (lbl_804D8B40 * 0x330);
    if (var_r7 > arg2) {
        return NULL;
    }
    var_ctr_2 = lbl_804D8B40;
    var_r4 = lbl_804D8B44;
    if ((s32) lbl_804D8B40 > 0) {
loop_13:
        FIELD(var_r4, s32 *, 0x324) = (s32) FIELD(arg0, s32 *, 0xC);
        FIELD(var_r4, u8 **, 0x328) = var_r7;
        var_r7 += FIELD(arg0, s32 *, 0xC);
        if (var_r7 > arg2) {
            return NULL;
        }
        var_r4 += 0x330;
        var_ctr_2 -= 1;
        if (var_ctr_2 == 0) {
            goto block_16;
        }
        goto loop_13;
    }
block_16:
    if ((u32) FIELD(arg0, u32 *, 0x14) != 0U) {
        lbl_804D8CF8 = var_r7;
        temp_r7 = var_r7 + FIELD(arg0, u32 *, 0x14);
        if (temp_r7 > arg2) {
            return NULL;
        }
        lbl_804D8CFC = temp_r7;
        temp_r0 = FIELD(arg0, u32 *, 0x14);
        var_r7 = temp_r7 + temp_r0;
        if (var_r7 > arg2) {
            return NULL;
        }
        lbl_804D8D00 = temp_r0;
        goto block_22;
    }
block_22:
    if ((u32) FIELD(arg0, u32 *, 0x18) != 0U) {
        lbl_804D8D1C = var_r7;
        temp_r0_2 = FIELD(arg0, u32 *, 0x18);
        var_r7 += temp_r0_2;
        if (var_r7 > arg2) {
            return NULL;
        }
        lbl_804D8D20 = temp_r0_2;
        /* Duplicate return node #26. Try simplifying control flow for better match */
        return var_r7;
    }
    return var_r7;
}

s32 fn_80073840(u8 *arg0) {
    s32 var_r7;

    var_r7 = 2;
    if ((s16) FIELD(arg0, s16 *, 0) != 0) {
        var_r7 = 3;
    }
    if ((s16) FIELD(arg0, s16 *, 2) != 0) {
        var_r7 += 2;
    }
    return ((FIELD(arg0, s32 *, 0xC) + 0x330) * var_r7) + ((FIELD(arg0, s32 *, 8) + 0xC) * FIELD(arg0, u16 *, 6) * 2) + (FIELD(arg0, s32 *, 0x14) * 2) + FIELD(arg0, s32 *, 0x18);
}

void fn_800738A0(u32 arg0) {
    u16 var_ctr;
    u8 *var_r4;

    var_r4 = lbl_804D8B3C;
    var_ctr = lbl_804D8B38;
    if ((s32) lbl_804D8B38 > 0) {
loop_1:
        if ((u32) FIELD(var_r4, u32 *, 8) == arg0) {
            FIELD(var_r4, s32 *, 0) = 0;
            return;
        }
        var_r4 += 0xC;
        var_ctr -= 1;
        if (var_ctr == 0) {
            return;
        }
        goto loop_1;
    }
}

s32 fn_800738D8(s32 arg0) {
    s32 var_r5;
    u16 var_ctr;
    u8 *var_r4;

    var_r5 = 0;
    var_r4 = lbl_804D8B3C;
    var_ctr = lbl_804D8B38;
    if ((s32) lbl_804D8B38 > 0) {
loop_1:
        if (((s32) FIELD(var_r4, s32 *, 0) == 0) && ((s32) FIELD(var_r4, s32 *, 4) >= arg0)) {
            FIELD(var_r4, s32 *, 0) = arg0;
            var_r5 = FIELD(var_r4, s32 *, 8);
        } else {
            var_r4 += 0xC;
            var_ctr -= 1;
            if (var_ctr != 0) {
                goto loop_1;
            }
        }
    }
    return var_r5;
}

s32 fn_80073924(void) {
    u8 * var_r31;
    s32 temp_r29;
    s32 var_r30;

    var_r31 = lbl_8049F250;
    temp_r29 = OSDisableInterrupts();
    var_r30 = 0;
    do {
        if ((s32) FIELD(var_r31, s32 *, 0x2C) != 0) {
            OSCancelAlarm(var_r31);
            if (OSIsThreadTerminated(FIELD(var_r31, s32 *, 0x28)) == 0) {
                OSResumeThread(FIELD(var_r31, s32 *, 0x28));
            }
        }
        var_r30 += 1;
        var_r31 += 0x30;
    } while (var_r30 < 0x40);
    OSRestoreInterrupts(temp_r29);
    fn_800A4730();
    fn_800A1C18();
    fn_800A589C();
    return 0;
}

s32 fn_800739C0(void) {
    s32 temp_r6;
    s32 temp_r6_2;
    s32 temp_r6_3;
    s32 temp_r6_4;
    s32 temp_r6_5;
    s32 temp_r6_6;
    s32 temp_r6_7;
    s32 temp_r8;
    s32 temp_r8_2;
    s32 temp_r8_3;
    s32 temp_r8_4;
    s32 temp_r8_5;
    s32 temp_r8_6;
    s32 temp_r8_7;
    s32 var_r6;
    s32 var_r8;
    u16 var_ctr_2;
    u16 var_ctr_4;
    u16 var_r3;
    u16 var_r3_2;
    u32 temp_r0;
    u32 temp_r0_2;
    u32 var_ctr;
    u32 var_ctr_3;
    u8 *temp_r4;
    u8 *temp_r4_2;
    u8 *temp_r4_3;
    u8 *temp_r4_4;
    u8 *temp_r4_5;
    u8 *temp_r4_6;
    u8 *temp_r4_7;
    u8 *temp_r4_8;
    u8 *temp_r4_9;

    if (((u32) lbl_804D8B44 == 0U) || ((u32) lbl_804D8B3C == 0U)) {
        return -1;
    }
    var_r3 = lbl_804D8B40;
    var_r6 = 0;
    if ((s32) var_r3 > 0) {
        temp_r0 = var_r3 >> 3U;
        var_ctr = temp_r0;
        if (temp_r0 != 0) {
            do {
                *(lbl_804D8B44 + var_r6) = 0;
                temp_r4 = lbl_804D8B44 + var_r6;
                FIELD(temp_r4, s32 *, 4) = (s32) (temp_r4 + 8);
                temp_r6 = var_r6 + 0x330;
                *(lbl_804D8B44 + temp_r6) = 0;
                temp_r4_2 = lbl_804D8B44 + temp_r6;
                FIELD(temp_r4_2, s32 *, 4) = (s32) (temp_r4_2 + 8);
                temp_r6_2 = temp_r6 + 0x330;
                *(lbl_804D8B44 + temp_r6_2) = 0;
                temp_r4_3 = lbl_804D8B44 + temp_r6_2;
                FIELD(temp_r4_3, s32 *, 4) = (s32) (temp_r4_3 + 8);
                temp_r6_3 = temp_r6_2 + 0x330;
                *(lbl_804D8B44 + temp_r6_3) = 0;
                temp_r4_4 = lbl_804D8B44 + temp_r6_3;
                FIELD(temp_r4_4, s32 *, 4) = (s32) (temp_r4_4 + 8);
                temp_r6_4 = temp_r6_3 + 0x330;
                *(lbl_804D8B44 + temp_r6_4) = 0;
                temp_r4_5 = lbl_804D8B44 + temp_r6_4;
                FIELD(temp_r4_5, s32 *, 4) = (s32) (temp_r4_5 + 8);
                temp_r6_5 = temp_r6_4 + 0x330;
                *(lbl_804D8B44 + temp_r6_5) = 0;
                temp_r4_6 = lbl_804D8B44 + temp_r6_5;
                FIELD(temp_r4_6, s32 *, 4) = (s32) (temp_r4_6 + 8);
                temp_r6_6 = temp_r6_5 + 0x330;
                *(lbl_804D8B44 + temp_r6_6) = 0;
                temp_r4_7 = lbl_804D8B44 + temp_r6_6;
                FIELD(temp_r4_7, s32 *, 4) = (s32) (temp_r4_7 + 8);
                temp_r6_7 = temp_r6_6 + 0x330;
                *(lbl_804D8B44 + temp_r6_7) = 0;
                temp_r4_8 = lbl_804D8B44 + temp_r6_7;
                FIELD(temp_r4_8, s32 *, 4) = (s32) (temp_r4_8 + 8);
                var_r6 = temp_r6_7 + 0x330;
                var_ctr -= 1;
            } while (var_ctr != 0);
            var_r3 &= 7;
            if (var_r3 != 0) {
                goto block_7;
            }
        } else {
block_7:
            var_ctr_2 = var_r3;
            do {
                *(lbl_804D8B44 + var_r6) = 0;
                temp_r4_9 = lbl_804D8B44 + var_r6;
                FIELD(temp_r4_9, s32 *, 4) = (s32) (temp_r4_9 + 8);
                var_r6 += 0x330;
                var_ctr_2 -= 1;
            } while (var_ctr_2 != 0);
        }
    }
    FIELD(lbl_8049F250, s32 *, 0x2C) = 0;
    FIELD(lbl_8049F250, s32 *, 0x5C) = 0;
    FIELD(lbl_8049F250, s32 *, 0x8C) = 0;
    FIELD(lbl_8049F250, s32 *, 0xBC) = 0;
    FIELD(lbl_8049F250, s32 *, 0xEC) = 0;
    FIELD(lbl_8049F250, s32 *, 0x11C) = 0;
    FIELD(lbl_8049F250, s32 *, 0x14C) = 0;
    FIELD(lbl_8049F250, s32 *, 0x17C) = 0;
    FIELD(lbl_8049F250, s32 *, 0x1AC) = 0;
    FIELD(lbl_8049F250, s32 *, 0x1DC) = 0;
    FIELD(lbl_8049F250, s32 *, 0x20C) = 0;
    FIELD(lbl_8049F250, s32 *, 0x23C) = 0;
    FIELD(lbl_8049F250, s32 *, 0x26C) = 0;
    FIELD(lbl_8049F250, s32 *, 0x29C) = 0;
    FIELD(lbl_8049F250, s32 *, 0x2CC) = 0;
    FIELD(lbl_8049F250, s32 *, 0x2FC) = 0;
    FIELD(lbl_8049F250, s32 *, 0x32C) = 0;
    FIELD(lbl_8049F250, s32 *, 0x35C) = 0;
    FIELD(lbl_8049F250, s32 *, 0x38C) = 0;
    FIELD(lbl_8049F250, s32 *, 0x3BC) = 0;
    FIELD(lbl_8049F250, s32 *, 0x3EC) = 0;
    FIELD(lbl_8049F250, s32 *, 0x41C) = 0;
    FIELD(lbl_8049F250, s32 *, 0x44C) = 0;
    FIELD(lbl_8049F250, s32 *, 0x47C) = 0;
    FIELD(lbl_8049F250, s32 *, 0x4AC) = 0;
    FIELD(lbl_8049F250, s32 *, 0x4DC) = 0;
    FIELD(lbl_8049F250, s32 *, 0x50C) = 0;
    FIELD(lbl_8049F250, s32 *, 0x53C) = 0;
    FIELD(lbl_8049F250, s32 *, 0x56C) = 0;
    FIELD(lbl_8049F250, s32 *, 0x59C) = 0;
    FIELD(lbl_8049F250, s32 *, 0x5CC) = 0;
    FIELD(lbl_8049F250, s32 *, 0x5FC) = 0;
    FIELD(lbl_8049F250, s32 *, 0x62C) = 0;
    FIELD(lbl_8049F250, s32 *, 0x65C) = 0;
    FIELD(lbl_8049F250, s32 *, 0x68C) = 0;
    FIELD(lbl_8049F250, s32 *, 0x6BC) = 0;
    FIELD(lbl_8049F250, s32 *, 0x6EC) = 0;
    FIELD(lbl_8049F250, s32 *, 0x71C) = 0;
    FIELD(lbl_8049F250, s32 *, 0x74C) = 0;
    FIELD(lbl_8049F250, s32 *, 0x77C) = 0;
    FIELD(lbl_8049F250, s32 *, 0x7AC) = 0;
    FIELD(lbl_8049F250, s32 *, 0x7DC) = 0;
    FIELD(lbl_8049F250, s32 *, 0x80C) = 0;
    FIELD(lbl_8049F250, s32 *, 0x83C) = 0;
    FIELD(lbl_8049F250, s32 *, 0x86C) = 0;
    FIELD(lbl_8049F250, s32 *, 0x89C) = 0;
    FIELD(lbl_8049F250, s32 *, 0x8CC) = 0;
    FIELD(lbl_8049F250, s32 *, 0x8FC) = 0;
    FIELD(lbl_8049F250, s32 *, 0x92C) = 0;
    FIELD(lbl_8049F250, s32 *, 0x95C) = 0;
    FIELD(lbl_8049F250, s32 *, 0x98C) = 0;
    FIELD(lbl_8049F250, s32 *, 0x9BC) = 0;
    FIELD(lbl_8049F250, s32 *, 0x9EC) = 0;
    FIELD(lbl_8049F250, s32 *, 0xA1C) = 0;
    FIELD(lbl_8049F250, s32 *, 0xA4C) = 0;
    FIELD(lbl_8049F250, s32 *, 0xA7C) = 0;
    FIELD(lbl_8049F250, s32 *, 0xAAC) = 0;
    FIELD(lbl_8049F250, s32 *, 0xADC) = 0;
    FIELD(lbl_8049F250, s32 *, 0xB0C) = 0;
    FIELD(lbl_8049F250, s32 *, 0xB3C) = 0;
    FIELD(lbl_8049F250, s32 *, 0xB6C) = 0;
    FIELD(lbl_8049F250, s32 *, 0xB9C) = 0;
    FIELD(lbl_8049F250, s32 *, 0xBCC) = 0;
    FIELD(lbl_8049F250, s32 *, 0xBFC) = 0;
    FIELD(lbl_8049F250, s32 *, 0xC00) = 0;
    FIELD(lbl_8049F250, u8 **, 0xC04) = (void *) (lbl_8049F250 + 0xC00 + 8);
    FIELD(lbl_8049F250, s32 *, 0xC20) = 0;
    FIELD(lbl_8049F250, u8 **, 0xC24) = (void *) (lbl_8049F250 + 0xC20 + 8);
    FIELD(lbl_8049F250, s32 *, 0xC40) = 0;
    FIELD(lbl_8049F250, u8 **, 0xC44) = (void *) (lbl_8049F250 + 0xC40 + 8);
    FIELD(lbl_8049F250, s32 *, 0xC60) = 0;
    var_r8 = 0;
    FIELD(lbl_8049F250, u8 **, 0xC64) = (void *) (lbl_8049F250 + 0xC60 + 8);
    FIELD(lbl_8049F250, s32 *, 0xC80) = 0;
    FIELD(lbl_8049F250, u8 **, 0xC84) = (void *) (lbl_8049F250 + 0xC88);
    FIELD(lbl_8049F250, s32 *, 0xCA0) = 0;
    FIELD(lbl_8049F250, u8 **, 0xCA4) = (void *) (lbl_8049F250 + 0xCA8);
    FIELD(lbl_8049F250, s32 *, 0xCC0) = 0;
    FIELD(lbl_8049F250, u8 **, 0xCC4) = (void *) (lbl_8049F250 + 0xCC8);
    FIELD(lbl_8049F250, s32 *, 0xCE0) = 0;
    FIELD(lbl_8049F250, u8 **, 0xCE4) = (void *) (lbl_8049F250 + 0xCE8);
    FIELD(lbl_8049F250, s32 *, 0xD00) = 0;
    FIELD(lbl_8049F250, u8 **, 0xD04) = (void *) (lbl_8049F250 + 0xD08);
    FIELD(lbl_8049F250, s32 *, 0x10A8) = 0;
    FIELD(lbl_8049F250, u8 **, 0x10AC) = (void *) (lbl_8049F250 + 0x10B0);
    var_r3_2 = lbl_804D8B38;
    if ((s32) lbl_804D8B38 > 0) {
        temp_r0_2 = var_r3_2 >> 3U;
        var_ctr_3 = temp_r0_2;
        if (temp_r0_2 != 0) {
            do {
                *(lbl_804D8B3C + var_r8) = 0;
                temp_r8 = var_r8 + 0xC;
                *(lbl_804D8B3C + temp_r8) = 0;
                temp_r8_2 = temp_r8 + 0xC;
                *(lbl_804D8B3C + temp_r8_2) = 0;
                temp_r8_3 = temp_r8_2 + 0xC;
                *(lbl_804D8B3C + temp_r8_3) = 0;
                temp_r8_4 = temp_r8_3 + 0xC;
                *(lbl_804D8B3C + temp_r8_4) = 0;
                temp_r8_5 = temp_r8_4 + 0xC;
                *(lbl_804D8B3C + temp_r8_5) = 0;
                temp_r8_6 = temp_r8_5 + 0xC;
                *(lbl_804D8B3C + temp_r8_6) = 0;
                temp_r8_7 = temp_r8_6 + 0xC;
                *(lbl_804D8B3C + temp_r8_7) = 0;
                var_r8 = temp_r8_7 + 0xC;
                var_ctr_3 -= 1;
            } while (var_ctr_3 != 0);
            var_r3_2 &= 7;
            if (var_r3_2 != 0) {
                goto block_13;
            }
        } else {
block_13:
            var_ctr_4 = var_r3_2;
            do {
                *(lbl_804D8B3C + var_r8) = 0;
                var_r8 += 0xC;
                var_ctr_4 -= 1;
            } while (var_ctr_4 != 0);
        }
    }
    if (fn_800A58C0() < 0) {
        return -1;
    }
    if (fn_800A1C1C() < 0) {
        return -1;
    }
    if (fn_800A4738(0) < 0) {
        return -1;
    }
    return 0;
}

void fn_80073DB4(u8 *arg0) {
    OSGetTime();
    *arg0 = (u32) __div2i(0, (u32) *(u32 *)0x800000F8 >> 2U);
}

void fn_80073DF8(u8 *arg0) {
    OSGetTime();
    *arg0 = (u32) __div2i(0, *(u32 *)0x800000F8 / 4000);
}

void fn_80073E4C(u8 *arg0) {
    *arg0 = OSGetTick();
}

void fn_80073E7C(u32 arg0, s32 arg1, s32 arg2) {
    s32 *sp14;
    s32 var_r5;

    var_r5 = 0;
    if (arg0 != (u32) FIELD(lbl_8049FF50, u32 *, 4)) {
        var_r5 = 1;
        if (arg0 != (u32) FIELD(lbl_8049FF50, u32 *, 0x3AC)) {
            var_r5 = 2;
        }
    }
    if (var_r5 < 2) {
        OSReceiveMessage(lbl_8049FF50 + (var_r5 * 0x3A8) + 8, &sp14, 1);
        fn_80074960((void*)(arg1), (const void*)(sp14 + 4), (u32)(arg2));
        *sp14 = 0;
    }
}

void fn_80073F28(u32 arg0) {
    s32 temp_r3_7;
    s32 temp_r7;
    s32 var_ctr;
    s32 var_r8;
    s32 var_r8_2;
    u8 *temp_r30;
    u8 *temp_r31;
    u8 *temp_r3;
    u8 *temp_r3_2;
    u8 *temp_r3_3;
    u8 *temp_r3_4;
    u8 *temp_r3_5;
    u8 *temp_r3_6;
    u8 *var_r3;

    var_r8 = 0;
    if (arg0 != (u32) FIELD(lbl_8049F250, u32 *, 0xD04)) {
        var_r8 = 1;
        if (arg0 != (u32) FIELD((lbl_8049F250 + 0xD00), u32 *, 0x3AC)) {
            var_r8 = 2;
        }
    }
    if (var_r8 < 2) {
        temp_r7 = var_r8 * 0x3A8;
        temp_r31 = lbl_8049F250 + temp_r7 + 0xD00;
        var_ctr = 4;
        var_r3 = temp_r31;
        var_r8_2 = 0;
loop_5:
        if ((s32) FIELD(var_r3, s32 *, 0x28) != 0) {
            temp_r3 = var_r3 + 0x18;
            var_r8_2 += 1;
            if ((s32) FIELD(var_r3, s32 *, 0x40) != 0) {
                temp_r3_2 = temp_r3 + 0x18;
                var_r8_2 += 1;
                if ((s32) FIELD(temp_r3, s32 *, 0x40) != 0) {
                    temp_r3_3 = temp_r3_2 + 0x18;
                    var_r8_2 += 1;
                    if ((s32) FIELD(temp_r3_2, s32 *, 0x40) != 0) {
                        temp_r3_4 = temp_r3_3 + 0x18;
                        var_r8_2 += 1;
                        if ((s32) FIELD(temp_r3_3, s32 *, 0x40) != 0) {
                            temp_r3_5 = temp_r3_4 + 0x18;
                            var_r8_2 += 1;
                            if ((s32) FIELD(temp_r3_4, s32 *, 0x40) != 0) {
                                temp_r3_6 = temp_r3_5 + 0x18;
                                var_r8_2 += 1;
                                if ((s32) FIELD(temp_r3_5, s32 *, 0x40) != 0) {
                                    var_r8_2 += 1;
                                    if ((s32) FIELD(temp_r3_6, s32 *, 0x40) != 0) {
                                        var_r3 = temp_r3_6 + 0x18 + 0x18;
                                        var_r8_2 += 1;
                                        var_ctr -= 1;
                                        if (var_ctr != 0) {
                                            goto loop_5;
                                        }
                                    }
                                }
                            }
                        }
                    }
                }
            }
        }
        if (var_r8_2 < 0x20) {
            temp_r3_7 = var_r8_2 * 0x18;
            temp_r30 = temp_r31 + temp_r3_7;
            FIELD((lbl_8049F250 + temp_r7 + temp_r3_7), s32 *, 0xD28) = 1;
            fn_80074960(temp_r30 + 0x2C, 0, 0 /* arity */);
            OSSendMessage(temp_r31 + 8, temp_r30 + 0x28, 0);
        }
    }
}

void fn_80074084(u32 arg0) {
    s32 var_r5;

    var_r5 = 0;
    if (arg0 != (u32) FIELD(lbl_8049FF50, u32 *, 4)) {
        var_r5 = 1;
        if (arg0 != (u32) FIELD(lbl_8049FF50, u32 *, 0x3AC)) {
            var_r5 = 2;
        }
    }
    if (var_r5 < 2) {
        *(lbl_8049FF50 + (var_r5 * 0x3A8)) = 0;
    }
}

s32 fn_800740D4(u8 *arg0) {
    s32 temp_r29;
    s32 var_r3;
    u8 *temp_r30;

    var_r3 = 0;
    if ((s32) FIELD(lbl_8049F250, s32 *, 0xD00) != 0) {
        var_r3 = 1;
        if ((s32) FIELD((lbl_8049F250 + 0xD00), s32 *, 0x3A8) != 0) {
            var_r3 = 2;
        }
    }
    if (var_r3 >= 2) {
        return -1;
    }
    temp_r29 = var_r3 * 0x3A8;
    temp_r30 = lbl_8049F250 + temp_r29;
    OSInitMessageQueue(temp_r30 + 0xD08, temp_r30 + 0x1028, 0x20);
    FIELD(temp_r30, s32 *, 0xD00) = 1;
    *arg0 = FIELD((lbl_8049F250 + temp_r29), s32 *, 0xD04);
    return 0;
}

void fn_80074188(void) {
    OSUnlockMutex();
}

void fn_800741A8(void) {
    OSLockMutex();
}

void fn_800741C8(u32 arg0) {
    s32 var_r5;
    u8 *temp_r4;
    u8 *temp_r4_2;
    u8 *temp_r4_3;
    u8 *temp_r4_4;
    u8 *temp_r4_5;

    var_r5 = 0;
    if (arg0 != (u32) FIELD(lbl_8049FE50, u32 *, 4)) {
        temp_r4 = lbl_8049FE50 + 0x20;
        var_r5 = 1;
        if (arg0 != (u32) FIELD(temp_r4, u32 *, 4)) {
            var_r5 = 2;
            temp_r4_2 = temp_r4 + 0x20;
            if (arg0 != (u32) FIELD(temp_r4, u32 *, 0x24)) {
                var_r5 = 3;
                temp_r4_3 = temp_r4_2 + 0x20;
                if (arg0 != (u32) FIELD(temp_r4_2, u32 *, 0x24)) {
                    var_r5 = 4;
                    temp_r4_4 = temp_r4_3 + 0x20;
                    if (arg0 != (u32) FIELD(temp_r4_3, u32 *, 0x24)) {
                        var_r5 = 5;
                        temp_r4_5 = temp_r4_4 + 0x20;
                        if (arg0 != (u32) FIELD(temp_r4_4, u32 *, 0x24)) {
                            var_r5 = 6;
                            if (arg0 != (u32) FIELD(temp_r4_5, u32 *, 0x24)) {
                                var_r5 = 7;
                                if (arg0 != (u32) FIELD((temp_r4_5 + 0x20), u32 *, 0x24)) {
                                    var_r5 = 8;
                                }
                            }
                        }
                    }
                }
            }
        }
    }
    if (var_r5 < 8) {
        *(lbl_8049FE50 + (var_r5 << 5)) = 0;
    }
}

s32 fn_80074290(u8 *arg0) {
    s32 temp_r29;
    s32 var_r3;
    u8 *temp_r30;
    u8 *temp_r4;
    u8 *temp_r4_2;
    u8 *temp_r4_3;
    u8 *temp_r4_4;
    u8 *temp_r4_5;
    u8 *temp_r4_6;

    temp_r4 = lbl_8049F250 + 0xC00;
    var_r3 = 0;
    if ((s32) FIELD(lbl_8049F250, s32 *, 0xC00) != 0) {
        temp_r4_2 = temp_r4 + 0x20;
        var_r3 = 1;
        if ((s32) FIELD(temp_r4, s32 *, 0x20) != 0) {
            temp_r4_3 = temp_r4_2 + 0x20;
            var_r3 = 2;
            if ((s32) FIELD(temp_r4_2, s32 *, 0x20) != 0) {
                temp_r4_4 = temp_r4_3 + 0x20;
                var_r3 = 3;
                if ((s32) FIELD(temp_r4_3, s32 *, 0x20) != 0) {
                    temp_r4_5 = temp_r4_4 + 0x20;
                    var_r3 = 4;
                    if ((s32) FIELD(temp_r4_4, s32 *, 0x20) != 0) {
                        temp_r4_6 = temp_r4_5 + 0x20;
                        var_r3 = 5;
                        if ((s32) FIELD(temp_r4_5, s32 *, 0x20) != 0) {
                            var_r3 = 6;
                            if ((s32) FIELD(temp_r4_6, s32 *, 0x20) != 0) {
                                var_r3 = 7;
                                if ((s32) FIELD((temp_r4_6 + 0x20), s32 *, 0x20) != 0) {
                                    var_r3 = 8;
                                }
                            }
                        }
                    }
                }
            }
        }
    }
    if (var_r3 >= 8) {
        return -1;
    }
    temp_r29 = var_r3 << 5;
    temp_r30 = lbl_8049F250 + temp_r29;
    OSInitMutex(temp_r30 + 0xC08);
    FIELD(temp_r30, s32 *, 0xC00) = 1;
    *arg0 = FIELD((lbl_8049F250 + temp_r29), s32 *, 0xC04);
    return 0;
}

void fn_8007439C(u8 *arg0) {
    *arg0 = OSGetCurrentThread();
}

void fn_800743CC(s32 arg0) {
    u8 * var_r4;
    s32 temp_r30;
    s32 var_ctr;
    s32 var_r5;
    u8 *var_r31;

    var_r31 = 0 /* saved_reg_r31 */;
    var_ctr = 0x40;
    var_r4 = lbl_8049F250;
    temp_r30 = OSDisableInterrupts();
    var_r5 = 0;
loop_1:
    if ((s32) FIELD(var_r4, s32 *, 0x2C) == 0) {
        var_r31 = lbl_8049F250 + (var_r5 * 0x30);
    } else {
        var_r4 += 0x30;
        var_r5 += 1;
        var_ctr -= 1;
        if (var_ctr != 0) {
            goto loop_1;
        }
    }
    if (var_r5 >= 0x40) {
        OSRestoreInterrupts(temp_r30);
        return;
    }
    FIELD(var_r31, s32 *, 0x2C) = 1;
    FIELD(var_r31, s32 *, 0x28) = OSGetCurrentThread();
    OSCreateAlarm(var_r31);
    OSSetAlarm(var_r31, 0x10624DD3, 0, arg0 * (*(u32 *)0x800000F8 / 4000), fn_800744C0);
    OSSuspendThread(FIELD(var_r31, s32 *, 0x28));
    OSRestoreInterrupts(temp_r30);
}

void fn_800744C0(u8 *arg0) {
    if (OSIsThreadTerminated(FIELD(arg0, s32 *, 0x28)) == 0) {
        OSResumeThread(FIELD(arg0, s32 *, 0x28));
    }
    FIELD(arg0, s32 *, 0x2C) = 0;
}

void fn_80074508(void) {
    OSYieldThread();
}

void fn_80074528(void) {
    OSResumeThread();
}

void fn_80074548(void) {
    OSGetCurrentThread();
    OSSuspendThread();
}

void fn_8007456C(s32 arg0) {
    if (OSIsThreadTerminated() == 0) {
        OSCancelThread(arg0);
    }
}

void fn_800745A8(void) {
    OSResumeThread();
}

void fn_800745C8(u32 arg0) {
    s32 var_r7;
    u16 var_ctr;
    u8 *var_r4;

    var_r7 = 0;
    var_ctr = lbl_804D8B40;
    var_r4 = lbl_804D8B44;
    if ((s32) lbl_804D8B40 > 0) {
loop_1:
        if (arg0 != (u32) FIELD(var_r4, u32 *, 4)) {
            var_r4 += 0x330;
            var_r7 += 1;
            var_ctr -= 1;
            if (var_ctr != 0) {
                goto loop_1;
            }
        }
    }
    if (var_r7 < (s32) lbl_804D8B40) {
        *(lbl_804D8B44 + (var_r7 * 0x330)) = 0;
    }
}

s32 fn_80074614(s32 arg0, u8 *arg1) {
    u8 * var_r4;
    s32 temp_r30;
    s32 temp_r7;
    s32 var_r7;
    u16 var_ctr;
    u8 *temp_r5;

    var_r7 = 0;
    var_ctr = lbl_804D8B40;
    var_r4 = lbl_804D8B44;
    if ((s32) lbl_804D8B40 > 0) {
loop_1:
        if ((s32) *var_r4 != 0) {
            var_r4 += 0x330;
            var_r7 += 1;
            var_ctr -= 1;
            if (var_ctr != 0) {
                goto loop_1;
            }
        }
    }
    if (var_r7 >= (s32) lbl_804D8B40) {
        return -1;
    }
    temp_r30 = var_r7 * 0x330;
    FIELD((lbl_804D8B44 + temp_r30), s32 *, 0x320) = arg0;
    temp_r5 = lbl_804D8B44 + temp_r30;
    temp_r7 = FIELD(temp_r5, s32 *, 0x324);
    if (OSCreateThread(lbl_804D8B44 + (temp_r30 + 8), fn_800746F8, 0, FIELD(temp_r5, s32 *, 0x328) + temp_r7, temp_r7, lbl_804D6AD8, 1) == 1) {
        *(lbl_804D8B44 + temp_r30) = 1;
        *arg1 = FIELD((lbl_804D8B44 + temp_r30), s32 *, 4);
        return 0;
    }
    return -1;
}

s32 fn_800746F8(void) {
    s32 var_r7;
    u16 var_ctr;
    u32 temp_r3;
    u8 *temp_r3_2;
    u8 *var_r4;

    temp_r3 = OSGetCurrentThread();
    var_r7 = 0;
    var_ctr = lbl_804D8B40;
    var_r4 = lbl_804D8B44;
    if ((s32) lbl_804D8B40 > 0) {
loop_1:
        if (temp_r3 != (u32) FIELD(var_r4, u32 *, 4)) {
            var_r4 += 0x330;
            var_r7 += 1;
            var_ctr -= 1;
            if (var_ctr != 0) {
                goto loop_1;
            }
        }
    }
    if (var_r7 >= (s32) lbl_804D8B40) {
        return 0;
    }
    temp_r3_2 = lbl_804D8B44 + (var_r7 * 0x330);
    FIELD(temp_r3_2, s32 (**)(void *), 0x320)(temp_r3_2);
    return 0;
}

void fn_80074774(void) {
    strcat();
}

s32 fn_80074794(u8 *arg0, u8 *arg1, u32 arg2) {
    s16 var_r31;
    u8 *var_r26;
    u8 *var_r27;
    u8 temp_r0;
    u8 temp_r3;
    u8 var_r29;
    u8 var_r30;

    var_r26 = arg0;
    var_r27 = arg1;
    var_r31 = 0;
loop_8:
    if (((u32) var_r31 >= arg2) || (temp_r0 = *var_r26, ((temp_r0 == 0) != 0)) || (temp_r3 = *var_r27, ((temp_r3 == 0) != 0))) {
        if (((u8) *var_r26 == 0) && ((u8) *var_r27 == 0)) {
            return 0;
        }
        if ((u32) var_r31 == arg2) {
            return 0;
        }
        return 1;
    }
    var_r30 = temp_r0;
    var_r29 = temp_r3;
    if (islower(var_r30) != 0) {
        var_r30 = toupper(var_r30);
    }
    if (islower(var_r29) != 0) {
        var_r29 = toupper(var_r29);
    }
    if ((s32) var_r30 != (s32) var_r29) {
        return var_r30 - var_r29;
    }
    var_r31 += 1;
    var_r26 += 1;
    var_r27 += 1;
    goto loop_8;
}

void fn_80074880(void) {
    strncmp();
}

void fn_800748A0(void) {
    strcmp();
}

void fn_800748C0(void) {
    strcpy();
}

void fn_800748E0(void) {
    strlen();
}

void fn_80074900(void) {
    memmove();
}

s32 fn_80074920(const void* a, const void* b, u32 n) {
    return memcmp(a, b, n);
}

void fn_80074940(void* dst, s32 c, u32 n) {
    memset(dst, c, n);
}


void fn_80074960(void* dst, const void* src, u32 size) {
    memcpy(dst, src, size);
}

s32 fn_80074980(u8 *arg0) {
    u8 *temp_r31;

    temp_r31 = FIELD(arg0, u8 **, 0xC);
    if ((fn_8007614C() != 0) || ((u8) *temp_r31 == 4)) {
        FIELD(arg0, s16 *, 8) = 0;
        return -1;
    }
    if ((s16) FIELD(arg0, s16 *, 8) != 0) {
        return -2;
    }
    if ((u8) FIELD(arg0, u8 *, 0) != 5) {
        return 1;
    }
    return 0;
}

void fn_80074A08(u8 *arg0) {
    u8 *temp_r5;
    u8 *temp_r9;

    FIELD(lbl_804A06A0, void **, 0) = (void *)lbl_804D9F08;
    FIELD(lbl_804A06A0, s16 *, 4) = 0x8057;
    FIELD(lbl_804A06A0, s16 *, 6) = 0xFE;
    FIELD(lbl_804A06A0, s8 *, 8) = 4;
    FIELD(lbl_804A06A0, s8 *, 9) = 5;
    FIELD(lbl_804A06A0, s8 *, 0xA) = 5;
    FIELD(lbl_804A06A0, s8 *, 0xB) = 5;
    FIELD(lbl_804A06A0, s32 *, 0xC) = 0xBB8;
    FIELD(lbl_804A06A0, void **, 0x10) = (void *)fn_80074C90;
    FIELD(lbl_804A06A0, void **, 0x14) = (void *)fn_80074D04;
    FIELD(lbl_804A06A0, void **, 0x18) = (void *)fn_80074C94;
    FIELD(lbl_804A06A0, void **, 0x1C) = (void *)fn_80074CA4;
    FIELD(lbl_804A06A0, void **, 0x20) = (void *)fn_80074CDC;
    FIELD(lbl_804A06A0, void **, 0x24) = (void *)fn_80074CE0;
    temp_r9 = arg0 + 0xD4;
    FIELD(lbl_804A06A0, void **, 0x28) = (void *)fn_80075638;
    temp_r5 = lbl_804A06A0 + 0x3C;
    FIELD(lbl_804A06A0, void **, 0x2C) = (void *)fn_8007520C;
    FIELD(lbl_804A06A0, void **, 0x30) = (void *)fn_800750C0;
    FIELD(lbl_804A06A0, void **, 0x34) = (void *)fn_80074F00;
    FIELD(lbl_804A06A0, void **, 0x38) = (void *)fn_80074D74;
    FIELD(arg0, u8 **, 0xE0) = arg0;
    FIELD(temp_r9, void **, 0x2C) = (void *)lbl_804A06A0;
    FIELD(temp_r9, u8 **, 0x30) = temp_r5;
    FIELD(temp_r5, s32 *, 4) = (s32) FIELD(lbl_80175F68, s32 *, 0);
    FIELD(temp_r5, s32 *, 8) = (s32) FIELD(lbl_80175F68, s32 *, 4);
    FIELD(temp_r5, s32 *, 0xC) = (s32) FIELD(lbl_80175F68, s32 *, 8);
    FIELD(temp_r5, s32 *, 0x10) = (s32) FIELD(lbl_80175F68, s32 *, 0xC);
    FIELD(temp_r5, s32 *, 0x14) = (s32) FIELD(lbl_80175F68, s32 *, 0x10);
    FIELD(temp_r5, s32 *, 0x18) = (s32) FIELD(lbl_80175F68, s32 *, 0x14);
    FIELD(lbl_804A06A0, s16 *, 0x3C) = (s16) lbl_804D6AE0;
    FIELD(temp_r5, s32 *, 0x38) = (s32) FIELD(lbl_80175F68, s32 *, 0);
    FIELD(temp_r5, s32 *, 0x3C) = (s32) FIELD(lbl_80175F68, s32 *, 4);
    FIELD(temp_r5, s32 *, 0x40) = (s32) FIELD(lbl_80175F68, s32 *, 8);
    FIELD(temp_r5, s32 *, 0x44) = (s32) FIELD(lbl_80175F68, s32 *, 0xC);
    FIELD(temp_r5, s32 *, 0x48) = (s32) FIELD(lbl_80175F68, s32 *, 0x10);
    FIELD(temp_r5, s32 *, 0x4C) = (s32) FIELD(lbl_80175F68, s32 *, 0x14);
    FIELD(temp_r5, s32 *, 0x50) = (s32) FIELD(lbl_80175F68, s32 *, 0);
    FIELD(temp_r5, s32 *, 0x54) = (s32) FIELD(lbl_80175F68, s32 *, 4);
    FIELD(temp_r5, s32 *, 0x58) = (s32) FIELD(lbl_80175F68, s32 *, 8);
    FIELD(temp_r5, s32 *, 0x5C) = (s32) FIELD(lbl_80175F68, s32 *, 0xC);
    FIELD(temp_r5, s32 *, 0x60) = (s32) FIELD(lbl_80175F68, s32 *, 0x10);
    FIELD(temp_r5, s32 *, 0x64) = (s32) FIELD(lbl_80175F68, s32 *, 0x14);
    FIELD(temp_r5, s16 *, 0x34) = (s16) lbl_804D6AE0;
    fn_800781F4(temp_r9, FIELD(lbl_80175F68, s32 *, 0x10), temp_r5, fn_80074F00, fn_800750C0, lbl_80175F68, temp_r9, fn_80074CE0);
}

s32 fn_80074BAC(u8 *arg1) {
    FIELD(arg1, s16 *, 4) = (s16) (FIELD(arg1, s16 *, 4) & 0xFFFFFFFB);
    FIELD(arg1, s16 *, 0) = (s16) (FIELD(arg1, s16 *, 0) & 0xFFFFFFFB);
    FIELD(arg1, s16 *, 0x1C) = (s16) (FIELD(arg1, s16 *, 0x1C) & 0xFFFFFFFB);
    return 0;
}

s32 fn_80074BD8(u8 *arg0, s32 arg1) {
    s32 sp18;
    s32 sp14;
    s32 sp10;

    fn_80074940(&sp18, 0xFF, 8);
    if (fn_80074920((void *) arg1, &sp18, 8) != 0) {
        fn_80074960((void*)((u8*)&sp14), (const void*)(arg1), (u32)(4));
        fn_80074960((void*)((u8*)&sp10), (const void*)(arg1 + 4), (u32)(4));
        FIELD(arg0, s32 *, 8) = sp14;
        FIELD(arg0, s32 *, 0xC) = sp10;
        FIELD(arg0, s16 *, 4) = (s16) (FIELD(arg0, s16 *, 4) | 2);
    } else {
        FIELD(arg0, s32 *, 8) = 0;
        FIELD(arg0, s32 *, 0xC) = 0;
        FIELD(arg0, s16 *, 4) = (s16) (FIELD(arg0, s16 *, 4) & 0xFFFFFFFD);
    }
    return 0;
}

void fn_80074C90(void) {

}

void fn_80074C94(u8 *arg0) {
    FIELD(arg0, s8 *, 0xA) = 0;
    FIELD(arg0, s8 *, 0xB) = 0;
}

void fn_80074CA4(u8 *arg0) {
    fn_8007FC38(arg0 + 0x10);
    *arg0 = 5;
}

void fn_80074CDC(void) {

}

void fn_80074CE0(s32 arg0) {
    fn_8007FC38(arg0 + 0x10);
}

void fn_80074D04(u8 *arg0) {
    u8 *temp_r5;

    temp_r5 = FIELD(arg0, u8 **, 0x30);
    FIELD(temp_r5, s32 *, 0x1C) = (s32) FIELD(temp_r5, s32 *, 4);
    FIELD(temp_r5, s32 *, 0x20) = (s32) FIELD(temp_r5, s32 *, 8);
    FIELD(temp_r5, s32 *, 0x24) = (s32) FIELD(temp_r5, s32 *, 0xC);
    FIELD(temp_r5, s32 *, 0x28) = (s32) FIELD(temp_r5, s32 *, 0x10);
    FIELD(temp_r5, s32 *, 0x2C) = (s32) FIELD(temp_r5, s32 *, 0x14);
    FIELD(temp_r5, s32 *, 0x30) = (s32) FIELD(temp_r5, s32 *, 0x18);
    FIELD(temp_r5, s32 *, 0x28) = (s32) FIELD(temp_r5, s32 *, 0x3C);
    FIELD(temp_r5, s32 *, 0x2C) = (s32) FIELD(temp_r5, s32 *, 0x40);
    FIELD(temp_r5, s16 *, 0) = (s16) (FIELD(temp_r5, s16 *, 0) | (s16) FIELD(temp_r5, s32 *, 4));
    FIELD(temp_r5, s16 *, 0x50) = 0;
    FIELD(temp_r5, s16 *, 0x34) = (s16) (FIELD(temp_r5, s16 *, 0x34) | FIELD(temp_r5, s16 *, 0x38));
}
