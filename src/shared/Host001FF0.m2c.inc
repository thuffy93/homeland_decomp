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

void Host1FF0(void* arg0) {
    M2C_FIELD(arg0, int*, 0) = 0;
    M2C_FIELD(arg0, s8*, 4) = 0;
    M2C_FIELD(arg0, s8*, 5) = 0;
}

void Host2004(void* arg0, int arg1, s8 arg2) {
    M2C_FIELD(arg0, int*, 0) = arg1;
    M2C_FIELD(arg0, s8*, 4) = arg2;
    SBC_202C();
}
