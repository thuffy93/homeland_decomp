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

void Host10DD30(void* arg0, s16 arg1, u16 arg2, s16 arg3) {
    M2C_FIELD(arg0, s16*, 4) = arg1;
    M2C_FIELD(arg0, u16*, 6) = arg2;
    M2C_FIELD(arg0, s16*, 8) = arg3;
    M2C_FIELD(arg0, int*, 0xC) = (s32) (M2C_FIELD(arg0, u16*, 6) * 0x1E);
}

void Host10DD80(void* arg0) {
    if ((u16) M2C_FIELD(arg0, u16*, 0xA) < (u16) M2C_FIELD(arg0, u16*, 8)) {
        SBC_10DEAC();
    }
}

void Host10E0B0(void* arg0) {
    u16 temp_r4;

    temp_r4 = M2C_FIELD(arg0, u16*, 0xA);
    if (temp_r4 != 0) {
        M2C_FIELD(arg0, u16*, 0xA) = (u16) (temp_r4 - 1);
    }
}
