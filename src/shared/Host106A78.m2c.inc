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


void Host106D88(void* arg0) {
    void* temp_r3;

    temp_r3 = M2C_FIELD(arg0, void**, 0xC);
    if (temp_r3 != NULL) {
        SBC_11CE28((void*)(temp_r3));
    }
}

void Host106AE8(void* arg0) {
    M2C_FIELD(arg0, int*, 4) = 0;
    M2C_FIELD(arg0, int*, 8) = 0;
    M2C_FIELD(arg0, int*, 0xC) = 0;
    M2C_FIELD(arg0, int*, 0x14) = 0;
    M2C_FIELD(arg0, s8*, 0x10) = 0;
}
