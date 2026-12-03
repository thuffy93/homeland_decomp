// m2c drafts for this unit (tools/codegen/m2cdrive.py); only functions
// that match are kept. Placeholder names (alone address).
#ifndef M2C_FIELD
#define M2C_FIELD(expr, type_ptr, offset) (*(type_ptr)((s8*)(expr) + (offset)))
#endif
#ifndef M2C_BITWISE
#define M2C_BITWISE(type, expr) ((type)(expr))
#endif
#ifndef M2C_UNK
#define M2C_UNK int
#endif
#ifndef NULL
#define NULL 0
#endif




void Zone1352D0(int arg0) {
#ifdef MODULE_SERVER
    if (arg0 == (s32) M2C_FIELD(((void*)SBC_11AA58()), s32 *, 0x104)) {
loop_1:
        goto loop_1;
    }
    SBC_1091D4((int)(arg0), (int)(0), (int)(0), (int)(3));

#else
    if (arg0 == (s32) M2C_FIELD(((void*)SBC_11AA58()), s32 *, 0xC0)) {
loop_1:
        goto loop_1;
    }
    SBC_1091D4((int)(arg0), (int)(0), (int)(0), (int)(3));

#endif
}

#ifdef MODULE_SERVER
#include "game/ScriptStreamV.h"
#endif

void Zone136640(int arg0, u32 arg1) {
    if (arg0 < 0) {
loop_1:
        goto loop_1;
    }
    SBC_A341C((int)(((void*)SBC_11AA58())));
    if (((u8)SBC_A35EC((int)(0x2BD))) != 0) {
#ifdef MODULE_SERVER
        WSTREAM->W32(arg1);
        WSTREAM->S16(arg0);
#else
        SBC_80018ACC((int)((*(void**)&SBD_4ACB8)), (int)(arg1));
        SBC_80018A94((int)((*(void**)&SBD_4ACB8)), (s16)((s16) arg0));
#endif
        SBC_A3668();
    }
}

void Zone1341F0(s16 arg0) {
#ifdef MODULE_SERVER
    M2C_FIELD(((void*)SBC_11AA58()), s16 *, 0x54C) = arg0;

#else
    M2C_FIELD(((void*)SBC_11AA58()), s16 *, 0x50C) = arg0;

#endif
}

void Zone134358(s16 arg0) {
    u32 temp_r6;

    if ((u32) arg0 >= 0x146U) {
loop_1:
        goto loop_1;
    }
    temp_r6 = (u32) arg0 >> 3U;
    ((u8*)&SBD_57B4C)[temp_r6] = ((u8*)&SBD_57B4C)[temp_r6] & ~(1 << (arg0 & 7));
}

void Zone1343C8(s16 arg0) {
    u32 temp_r6;

    if ((u32) arg0 >= 0x146U) {
loop_1:
        goto loop_1;
    }
    temp_r6 = (u32) arg0 >> 3U;
    ((u8*)&SBD_57B20)[temp_r6] = ((u8*)&SBD_57B20)[temp_r6] & ~(1 << (arg0 & 7));
}

void Zone135CC4(int arg0, int arg1, f32 farg0) {
    if (!(farg0 > 0.0f)) {
loop_1:
        goto loop_1;
    }
    SBC_1050CC(SBC_11AA58(), (int)(arg0), (int)(arg1), (f32)(farg0));
}

void Zone136310(int arg0, int arg1, u32 arg2, u8 arg3, int arg4, f32 farg0, f32 farg1, f32 farg2, f32 farg3, int arg_sp0) {
    if (arg0 < 0) {
loop_1:
        goto loop_1;
    }
    if (arg1 < 0) {
loop_3:
        goto loop_3;
    }
    SBC_A341C((int)(((void*)SBC_11AA58())));
    if (((u8)SBC_A35EC((int)(0x2BA))) != 0) {
#ifdef MODULE_SERVER
        WSTREAM->W32(arg2);
        WSTREAM->S16(arg0);
        WSTREAM->S16(arg1);
        WSTREAM->F32(farg0);
        WSTREAM->F32(farg1);
        WSTREAM->F32(farg2);
        WSTREAM->F32(farg3);
        WSTREAM->U8((u8)(s8)arg3);
        WSTREAM->S8(arg4);
#else
        SBC_80018ACC((int)((*(void**)&SBD_4ACB8)), (int)(arg2));
        SBC_80018A94((int)((*(void**)&SBD_4ACB8)), (s16)((s16) arg0));
        SBC_80018A94((int)((*(void**)&SBD_4ACB8)), (s16)(arg1));
        SBC_80018B2C((int)((*(void**)&SBD_4ACB8)), (f32)(farg0));
        SBC_80018B2C((int)((*(void**)&SBD_4ACB8)), (f32)(farg1));
        SBC_80018B2C((int)((*(void**)&SBD_4ACB8)), (f32)(farg2));
        SBC_80018B2C((int)((*(void**)&SBD_4ACB8)), (f32)(farg3));
        SBC_80018A7C((int)((*(void**)&SBD_4ACB8)), (u8)(arg3));
        SBC_80018A64((void*)((*(void**)&SBD_4ACB8)), (s8)(arg4));
#endif
        SBC_A3668();
    }
}

void Zone136584(int arg0, int arg1, u32 arg2, u8 arg3, int arg_sp0) {
    if (arg0 < 0) {
loop_1:
        goto loop_1;
    }
    if (arg1 < 0) {
loop_3:
        goto loop_3;
    }
    SBC_A341C((int)(((void*)SBC_11AA58())));
    if (((u8)SBC_A35EC((int)(0x2BC))) != 0) {
#ifdef MODULE_SERVER
        WSTREAM->W32(arg2);
        WSTREAM->S16(arg0);
        WSTREAM->S16(arg1);
        WSTREAM->U8((u8)(s8)arg3);
#else
        SBC_80018ACC((int)((*(void**)&SBD_4ACB8)), (int)(arg2));
        SBC_80018A94((int)((*(void**)&SBD_4ACB8)), (s16)((s16) arg0));
        SBC_80018A94((int)((*(void**)&SBD_4ACB8)), (s16)(arg1));
        SBC_80018A7C((int)((*(void**)&SBD_4ACB8)), (u8)(arg3));
#endif
        SBC_A3668();
    }
}

void Zone1338B8() {
    (*(s16*)&SBD_A9622) = 0;
}
